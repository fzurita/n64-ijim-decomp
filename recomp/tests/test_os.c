/* ijim_v2 — deterministic OS skeleton logic tests (no pthreads, no guest code).
 * Proves: OSPri order respected, blocked recv wakes EXACTLY ONCE on send,
 * timer expiry fires at a deterministic tick. */
#include "test_util.h"
#include "l2_substrate/threads.h"
#include "l2_substrate/mesgq.h"
#include "l2_substrate/clock.h"

/* ---- priority-order test -------------------------------------------------- */
static int g_order[8];
static int g_norder;

static int pri_thread_fn(ijim_thread_t *self) {
    if (g_norder < 8) g_order[g_norder++] = self->id;
    return 0; /* finish in one step */
}

static void test_priority_order(void) {
    printf("[test_os] OSPri priority order\n");
    ijim_sched_init();
    g_norder = 0;

    ijim_thread_t lo = { .id = 10, .pri = 64,  .fn = pri_thread_fn };
    ijim_thread_t mid = { .id = 20, .pri = 128, .fn = pri_thread_fn };
    ijim_thread_t hi = { .id = 30, .pri = 255, .fn = pri_thread_fn };
    ijim_sched_add(&lo);
    ijim_sched_add(&mid);
    ijim_sched_add(&hi);

    int r1 = ijim_sched_step();
    int r2 = ijim_sched_step();
    int r3 = ijim_sched_step();
    int r4 = ijim_sched_step();

    CHECK(r1 == 30, "highest OSPri (255) runs first");
    CHECK(r2 == 20, "next OSPri (128) runs second");
    CHECK(r3 == 10, "lowest OSPri (64) runs third");
    CHECK(r4 == -1, "no runnable thread after all DONE");
}

/* ---- blocked-recv-wakes-once test ---------------------------------------- */
typedef struct {
    ijim_mq q;
    void   *got;
    int      blocked_observed;
    int      done;
} recv_ctx;

static int recv_thread_fn(ijim_thread_t *self) {
    recv_ctx *c = (recv_ctx *)self->arg;
    if (self->wake_count >= 1) {
        c->got = self->recv_msg;   /* delivered by the waking send */
        c->done = 1;
        return 0;
    }
    void *msg = NULL;
    int rc = ijim_mq_recv(&c->q, &msg, IJIM_MESG_BLOCK);
    if (rc == 1) { c->got = msg; c->done = 1; return 0; }
    c->blocked_observed = 1;       /* rc == 0: blocked on the queue */
    return 1;
}

static void test_blocked_recv_wakes_once(void) {
    printf("[test_os] blocked recv wakes exactly once on send\n");
    ijim_sched_init();

    recv_ctx ctx;
    ijim_mq_init(&ctx.q);
    ctx.got = NULL; ctx.blocked_observed = 0; ctx.done = 0;

    ijim_thread_t t = { .id = 7, .pri = 100, .fn = recv_thread_fn, .arg = &ctx };
    ijim_sched_add(&t);

    int r = ijim_sched_step();
    CHECK(r == 7, "recv thread stepped");
    CHECK(ctx.blocked_observed == 1, "recv on empty queue blocked the thread");
    CHECK(t.state == IJIM_TS_BLOCKED, "thread state is BLOCKED");
    CHECK(t.wake_count == 0, "not yet woken");

    /* Send one message with no running thread context: wakes the waiter. */
    int marker = 0xC0FFEE;
    int s = ijim_mq_send(&ctx.q, &marker, IJIM_MESG_BLOCK);
    CHECK(s == 1, "send delivered to the blocked waiter");
    CHECK(t.wake_count == 1, "waiter wake_count == 1 after send");
    CHECK(t.state == IJIM_TS_READY, "waiter is READY after send");

    int r2 = ijim_sched_step();
    CHECK(r2 == 7, "woken thread stepped again");
    CHECK(ctx.done == 1, "thread received the message and finished");
    CHECK(ctx.got == &marker, "received the exact message pointer");
    CHECK(t.wake_count == 1, "woken EXACTLY once (no double-wake)");
}

/* ---- deterministic timer test -------------------------------------------- */
static void test_timer_expiry_deterministic(void) {
    printf("[test_os] timer expiry fires at a deterministic tick\n");
    ijim_sched_init();
    ijim_timers_init();

    ijim_clock_t clk;
    ijim_clock_init(&clk);

    ijim_mq q;
    ijim_mq_init(&q);
    ijim_timer_t tmr;
    int payload = 42;
    uint64_t fire_at = 1000;
    ijim_timer_arm(&tmr, fire_at, &q, &payload);

    /* Before the fire tick: nothing fires. */
    ijim_clock_advance(&clk, 999);
    int fired_early = ijim_timers_poll(ijim_clock_now(&clk));
    CHECK(fired_early == 0, "timer does NOT fire before its tick (t=999)");
    CHECK(q.count == 0, "no message queued before fire tick");

    /* Advance to exactly the fire tick: fires once. */
    ijim_clock_advance(&clk, 1);
    int fired = ijim_timers_poll(ijim_clock_now(&clk));
    CHECK(fired == 1, "timer fires exactly at its tick (t=1000)");
    CHECK(q.count == 1, "timer message queued at fire tick");

    /* Poll again later: one-shot, does not re-fire. */
    ijim_clock_advance(&clk, 500);
    int fired_again = ijim_timers_poll(ijim_clock_now(&clk));
    CHECK(fired_again == 0, "one-shot timer does not re-fire after expiry");

    /* VI cadence derives from ticks, not host time. Total ticks = 999+1+500=1500. */
    CHECK(ijim_vi_frame(&clk) == 1500u / IJIM_TICKS_PER_VI_FRAME,
          "vi_frame derived from tick (1500 ticks -> frame 1)");
    double s = ijim_console_seconds(&clk);
    double expect = (double)(1500u / IJIM_TICKS_PER_VI_FRAME) / 60.0;
    CHECK(s > expect - 1e-9 && s < expect + 1e-9,
          "console_seconds == vi_frame/60 derived from ticks");
}

int main(void) {
    test_priority_order();
    test_blocked_recv_wakes_once();
    test_timer_expiry_deterministic();
    TEST_RESULT();
}
