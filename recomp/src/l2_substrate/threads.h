/* ijim_v2 — L2 cooperative scheduler honoring OSPri.
 *
 * Deterministic, single-step-at-a-time cooperative scheduler. NO pthreads, NO
 * host scheduling. Each thread is a step function that runs until it yields or
 * blocks. The scheduler always picks the highest-priority READY thread (libultra
 * OSPri: higher number = higher priority). This is the tick-deterministic core
 * required by SIMULATED-CLOCK LAW and Ares state comparability (see LAYERING.md);
 * it is kept regardless of any future upstream-runtime adoption.
 */
#ifndef IJIM_V2_THREADS_H
#define IJIM_V2_THREADS_H

#include <stdint.h>

typedef enum {
    IJIM_TS_READY,
    IJIM_TS_BLOCKED,
    IJIM_TS_DONE
} ijim_tstate_t;

struct ijim_mq;

typedef struct ijim_thread {
    int               id;
    int               pri;        /* OSPri: higher = higher priority */
    ijim_tstate_t     state;
    /* Cooperative step: returns 1 if the thread is still alive, 0 if finished. */
    int             (*fn)(struct ijim_thread *self);
    void             *arg;
    struct ijim_mq   *blocked_on;
    void             *recv_msg;   /* last message handed to this thread */
    int               wake_count; /* times woken by a send (for liveness tests) */
    int               run_count;  /* times stepped */
} ijim_thread_t;

/* Deterministic timer (osSetTimer contract). Fires once when the simulated clock
 * reaches fire_tick, posting msg to mq. Tick-driven only — no host timer. */
typedef struct {
    int            active;
    uint64_t       fire_tick;
    struct ijim_mq *mq;
    void          *msg;
} ijim_timer_t;

#define IJIM_MAX_THREADS 64

void ijim_sched_init(void);
void ijim_sched_add(ijim_thread_t *t);

/* The thread currently being stepped (NULL between steps). Used by recv/send to
 * block the correct caller. */
ijim_thread_t *ijim_sched_current(void);

/* Run the single highest-priority READY thread exactly one step.
 * Returns that thread's id, or -1 if no thread is runnable. */
int ijim_sched_step(void);

/* Number of threads still not DONE. */
int ijim_sched_live_count(void);

/* --- deterministic timers (osSetTimer contract, tick-driven) --------------- */
void ijim_timers_init(void);
/* Arm a one-shot timer to post msg to mq when the simulated clock reaches
 * fire_tick. Tick-driven only; no host timer. */
void ijim_timer_arm(ijim_timer_t *t, uint64_t fire_tick, struct ijim_mq *mq, void *msg);
/* Fire all timers whose fire_tick <= now; returns the number fired. */
int  ijim_timers_poll(uint64_t now);

#endif /* IJIM_V2_THREADS_H */
