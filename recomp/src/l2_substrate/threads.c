/* ijim_v2 — L2 cooperative scheduler + deterministic timers (implementation).
 *
 * Global scheduler state is intentionally process-global (single simulation
 * instance per process), matching the single-VM model. No host threads are used.
 */
#include "l2_substrate/threads.h"
#include "l2_substrate/mesgq.h"

#include <stddef.h>

static ijim_thread_t *g_threads[IJIM_MAX_THREADS];
static int            g_nthreads;
static ijim_thread_t *g_current;

void ijim_sched_init(void) {
    for (int i = 0; i < IJIM_MAX_THREADS; i++) g_threads[i] = NULL;
    g_nthreads = 0;
    g_current  = NULL;
}

void ijim_sched_add(ijim_thread_t *t) {
    if (!t) return;
    if (g_nthreads >= IJIM_MAX_THREADS) return;
    t->state = IJIM_TS_READY;
    t->blocked_on = NULL;
    t->wake_count = 0;
    t->run_count  = 0;
    g_threads[g_nthreads++] = t;
}

ijim_thread_t *ijim_sched_current(void) { return g_current; }

int ijim_sched_live_count(void) {
    int n = 0;
    for (int i = 0; i < g_nthreads; i++)
        if (g_threads[i] && g_threads[i]->state != IJIM_TS_DONE) n++;
    return n;
}

int ijim_sched_step(void) {
    /* Pick the highest-priority READY thread (ties broken by insertion order). */
    ijim_thread_t *best = NULL;
    for (int i = 0; i < g_nthreads; i++) {
        ijim_thread_t *t = g_threads[i];
        if (!t || t->state != IJIM_TS_READY) continue;
        if (!best || t->pri > best->pri) best = t;
    }
    if (!best) return -1;

    g_current = best;
    best->run_count++;
    int alive = best->fn ? best->fn(best) : 0;
    /* fn may have blocked itself (state set to BLOCKED by a recv/send). */
    if (best->state != IJIM_TS_BLOCKED) {
        best->state = alive ? IJIM_TS_READY : IJIM_TS_DONE;
    }
    g_current = NULL;
    return best->id;
}

/* ---- deterministic timers (osSetTimer contract, tick-driven) ---------------- */

#define IJIM_MAX_TIMERS 16
static ijim_timer_t g_timers[IJIM_MAX_TIMERS];
static int          g_ntimers;

void ijim_timers_init(void) {
    for (int i = 0; i < IJIM_MAX_TIMERS; i++) g_timers[i].active = 0;
    g_ntimers = 0;
}

void ijim_timer_arm(ijim_timer_t *t, uint64_t fire_tick, ijim_mq *mq, void *msg) {
    if (!t || !mq) return;
    t->active    = 1;
    t->fire_tick = fire_tick;
    t->mq        = mq;
    t->msg       = msg;
    /* Register in the global timer set if not already present. */
    int present = 0;
    for (int i = 0; i < g_ntimers; i++) if (g_timers[i].active && &g_timers[i] == t) present = 1;
    if (!present && g_ntimers < IJIM_MAX_TIMERS) g_timers[g_ntimers++] = *t;
}

int ijim_timers_poll(uint64_t now) {
    int fired = 0;
    for (int i = 0; i < g_ntimers; i++) {
        ijim_timer_t *t = &g_timers[i];
        if (t->active && now >= t->fire_tick) {
            /* Post the timer message; wake any receiver. One-shot for the test. */
            ijim_mq_send(t->mq, t->msg, IJIM_MESG_NOBLOCK);
            t->active = 0;
            fired++;
        }
    }
    return fired;
}
