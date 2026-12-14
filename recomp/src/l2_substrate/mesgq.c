/* ijim_v2 — L2 OSMesgQueue implementation (cooperative, no pthreads).
 *
 * Blocking is expressed by transitioning the CURRENT scheduler thread to
 * IJIM_TS_BLOCKED and recording it in the queue's waiter list; a later send
 * wakes exactly one (highest-priority) waiter.
 */
#include "l2_substrate/mesgq.h"

#include <stddef.h>

void ijim_mq_init(ijim_mq *q) {
    if (!q) return;
    q->head = q->tail = q->count = 0;
    q->nwait = 0;
    for (int i = 0; i < IJIM_MESGQ_CAP; i++) { q->ring[i] = NULL; q->waiters[i] = NULL; }
}

int ijim_mq_recv(ijim_mq *q, void **out, int flags) {
    if (!q || !out) return -2;

    if (q->count > 0) {
        *out = q->ring[q->head];
        q->ring[q->head] = NULL;
        q->head = (q->head + 1) % IJIM_MESGQ_CAP;
        q->count--;
        return 1;
    }
    if (flags == IJIM_MESG_NOBLOCK) return -1;

    /* Block the current thread on this queue. */
    ijim_thread_t *cur = ijim_sched_current();
    if (!cur) return -3; /* recv-with-block outside a stepped thread */
    cur->state      = IJIM_TS_BLOCKED;
    cur->blocked_on = q;
    if (q->nwait < IJIM_MESGQ_CAP) q->waiters[q->nwait++] = cur;
    return 0;
}

int ijim_mq_send(ijim_mq *q, void *msg, int flags) {
    if (!q) return -2;

    /* Hand directly to the highest-priority waiter, waking it EXACTLY ONCE. */
    if (q->nwait > 0) {
        int best = 0;
        for (int i = 1; i < q->nwait; i++)
            if (q->waiters[i]->pri > q->waiters[best]->pri) best = i;
        ijim_thread_t *w = q->waiters[best];
        /* compact the waiter array */
        for (int i = best; i < q->nwait - 1; i++) q->waiters[i] = q->waiters[i + 1];
        q->waiters[q->nwait - 1] = NULL;
        q->nwait--;

        w->recv_msg   = msg;
        w->wake_count++;
        w->blocked_on = NULL;
        w->state      = IJIM_TS_READY;
        return 1;
    }

    if (q->count < IJIM_MESGQ_CAP) {
        q->ring[q->tail] = msg;
        q->tail = (q->tail + 1) % IJIM_MESGQ_CAP;
        q->count++;
        return 1;
    }

    /* Queue full, no waiter. */
    if (flags == IJIM_MESG_NOBLOCK) return -1;
    /* Sender-side blocking wake is not exercised by the Phase-1a logic tests;
     * Phase 1b adds the send-waiter wake path. Report would-block honestly. */
    return 0;
}
