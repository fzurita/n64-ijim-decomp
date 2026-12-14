/* ijim_v2 — L2 OSMesgQueue: blocking / non-blocking message queue.
 *
 * Cooperative, single-threaded-at-a-time model (no pthreads). A queue holds a
 * ring of messages plus the list of threads blocked on it. Semantics mirror the
 * libultra contract conceptually (modeled on ultramodern's mesgqueue CONTRACT,
 * our own code — no copyleft import):
 *   - recv on empty queue  -> caller blocks (unless OS_MESG_NOBLOCK)
 *   - send into full queue -> sender blocks (unless OS_MESG_NOBLOCK)
 *   - send with a waiter  -> message handed directly to the highest-priority
 *                           waiter, which is woken EXACTLY ONCE.
 */
#ifndef IJIM_V2_MESGQ_H
#define IJIM_V2_MESGQ_H

#include "l2_substrate/threads.h"

#define IJIM_MESGQ_CAP 16

/* recv/send flags. */
#define IJIM_MESG_BLOCK   0   /* default: block */
#define IJIM_MESG_NOBLOCK 1   /* return immediately if not satisfiable */

typedef struct ijim_mq {
    void           *ring[IJIM_MESGQ_CAP];
    int             head;
    int             tail;
    int             count;
    ijim_thread_t  *waiters[IJIM_MESGQ_CAP];
    int             nwait;
} ijim_mq;

void ijim_mq_init(ijim_mq *q);

/* Receive. Returns:
 *    1  message received into *out
 *    0  caller (current thread) blocked on the queue
 *   -1  non-blocking and nothing available
 */
int ijim_mq_recv(ijim_mq *q, void **out, int flags);

/* Send. Returns:
 *    1  delivered to a waiter or enqueued
 *    0  sender blocked (queue full, blocking)
 *   -1  non-blocking and queue full
 */
int ijim_mq_send(ijim_mq *q, void *msg, int flags);

#endif /* IJIM_V2_MESGQ_H */
