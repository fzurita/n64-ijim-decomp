/* pc_hle_thread.c — host-thread HLE for the guest OS scheduler.
 *
 * Built only when PC_PORT_HLE_THREADS=ON (the matched_store thread TUs
 * os_create_thread/os_start_thread/... are excluded then; their guest
 * context-switch bodies cannot run on a host stack). os_create_thread
 * records {entry,arg} in a side registry keyed by the OSThread host
 * pointer (== guest VA in the mirror); os_start_thread spawns a host
 * pthread running the entry with the recorded arg. Message-queue TUs
 * (msgq_init/os_queue_send/sync_acquire/sync_release) stay matched C:
 * they operate on memory only and work across host threads.
 * Priority/dequeue/stop/destroy are logged no-ops beyond state words
 * the guest code reads (state @+0x10 in the classic layout).
 *
 * [tick-token prototype, 2026-12-12] Cooperative execution token:
 * exactly one guest thread executes guest code at a time (retail =
 * one R4300). The token is released at natural blocking points only —
 * os_thread_suspend_park (mesg park, queue lock already dropped by
 * T101), os_thread_yield, thread create/destroy quantum checks, and
 * ONE coarse safety quantum: pc_hle_token_maybe_quantum() at the
 * pc_queue_lock/os_disable_interrupts entry points (pc_hle_os.c)
 * re-evaluates when the virtual VI field counter (advanced by the
 * device poller's VI post, boot_main.c) has moved since the grant.
 * No per-instruction/cycle ticking. Wakeup arbitration: libultra
 * priority (higher first), tie-break creation sequence. A parked
 * thread is pickable only when its queue condition holds (recv:
 * validCount>0; send: validCount<msgCount; derived in tok_park from
 * the __osEnqueueAndYield argument), with a 2-field safety valve so
 * a misderived condition cannot livelock. The device poller/door
 * host threads are NOT token participants in stage 1 (they run free
 * and post completions via sync_release; guest threads observe the
 * posts only at token boundaries, in poller order). Env
 * IJIM_TICK_TOKEN=0 restores the legacy free-running behaviour for
 * A/B measurement; unset defaults ON.
 * B30 destroy interaction: the destroyer holds the token, marks the
 * target destroyed and broadcasts; a target parked in tok_park /
 * waiting in tok_acquire observes destroyed on its <=500us timed
 * wait and pthread_exits WITHOUT the token, so the existing timed
 * join completes. A target cannot hold the token while its destroyer
 * runs (the destroyer reached os_destroy_thread only by holding it).
 * Deadlock audit (stage 1): every token wait is a timed cond wait
 * that re-checks destroyed + park condition + field valve — no
 * untimed wait exists on the token path; the token is never released
 * while pc_queue_lock is held (quantum checks gate on the caller's
 * queue depth in pc_hle_os.c, park runs with the lock dropped).
 * Pure guest spins that never reach a chokepoint are handled by
 * 8-field lease revocation in pc_hle_token_on_vi_field (see there).
 * See pc_port/TICKTOKEN_FINDINGS.md for evidence + wall-clock
 * inventory (W1 poller injection / W2 COP0 Count pending stage 2).
 *
 * [tick-stage2] Virtual injection + virtual Count (W1/W2/W6):
 * a virtual tick counter advances at token grants and at COP0
 * Count reads by the token owner (pc_cop0.c). One VI field =
 * IJIM_TICKS_PER_FIELD ticks (default 15625; 781250 counts/field
 * at 93.75 MHz/2/60 Hz = 50 counts/tick). Device service
 * (boot_main.c poller body) runs at virtual field boundaries in
 * fixed order PI->VI->SI->AI->SP->door->gate: normally inline in
 * tok_acquire_wait BEFORE the winning claimant's grant (so a
 * completion is always observed between guest slices, never
 * mid-slice), and from the poller driver thread only when the
 * token is quiescent (owner NULL and nobody pickable — all guest
 * threads parked on device completions) or stagnant (pure spin:
 * grants and tick both frozen >20 ms wall; host-time failsafe
 * class R-TT4, counters published in [virtsig]). B30 destroy join
 * waits on a virtual-tick budget (300 fields) with a 30 s wall
 * failsafe that logs loudly if it ever fires. IJIM_TICK_TOKEN=0
 * restores the stage-1 legacy paths exactly (wall poller, wall
 * Count, 5 s timedjoin). */
#define _GNU_SOURCE
#include "pc_guestmem.h"
#include "pc_config.h"

#include <errno.h>
#include <pthread.h>
#include <sched.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <unistd.h> /* [pcWinDeploy] mingw-w64 provides unistd.h (usleep) */
#else
#include <sys/mman.h>
#include <unistd.h>
#endif
#ifdef _WIN32
/* [pcWinDeploy] winpthreads has no pthread_timedjoin_np. Poll the
 * winpthreads _pthread_tryjoin (declared in the sysroot pthread.h)
 * at 1 ms until the CLOCK_REALTIME deadline; ETIMEDOUT on expiry —
 * the same contract the destroy path already handles. */
static int pc_win_timedjoin_np(pthread_t t, void **res, const struct timespec *abs_timeout)
{
    for (;;) {
        if (_pthread_tryjoin(t, res) == 0)
            return 0;
        struct timespec now;
        clock_gettime(CLOCK_REALTIME, &now);
        if (now.tv_sec > abs_timeout->tv_sec ||
            (now.tv_sec == abs_timeout->tv_sec &&
             now.tv_nsec >= abs_timeout->tv_nsec))
            return ETIMEDOUT;
        usleep(1000);
    }
}
#define pthread_timedjoin_np pc_win_timedjoin_np
#endif
/* [pcWinDeploy] winpthreads spells the recursive initializer without the
 * _NP suffix (probe-verified against the mingw-w64 sysroot pthread.h). */
#ifdef _WIN32
#ifndef PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP PTHREAD_RECURSIVE_MUTEX_INITIALIZER
#endif
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*pc_thread_entry_t)(void *);
typedef struct {
    void *thread;
    pc_thread_entry_t entry;
    void *arg;
    int pri;
    pthread_t host;
    int spawned;
    /* Phase3f (B30): destroyed flag polled at park/yield; set by
     * os_destroy_thread which then joins the host thread synchronously
     * so the guest block freed right after destroy cannot be reused
     * under a still-running zombie thread. destroyed/exited are read
     * lock-free by the owning thread (single-writer int, benign race). */
    volatile int destroyed;
    volatile int exited;
    /* [tick-token] arbitration fields (benign-raced reads under the
     * token mutex; append-only registry, single-writer per field). */
    volatile unsigned seq;       /* creation sequence (tie-break) */
    uint64_t ready_seq;          /* FIFO run-queue order within same priority */
    int idle_yielded;            /* 1 once a pri==0 thread calls os_thread_yield() */
    unsigned noblock_misses;     /* consecutive OS_MESG_NOBLOCK empty recv misses */
    pthread_cond_t tok_cv;       /* per-thread wakeup condvar (eliminates broadcast herd) */
    int tok_cv_init;
    volatile int tok_state;      /* 0=NEW 1=READY 2=RUNNING 3=PARKED 4=REVOKED */
    void *park_mq;               /* derived OSMesgQueue base or NULL */
    int park_kind;               /* 1=recv-wait 2=send-wait 0=generic */
    uint64_t park_field0;        /* VI field at park entry (safety valve) */
    uint64_t grant_field;        /* VI field at token grant (quantum) */
    /* [tickDefault trace] grant/release accounting (env IJIM_TOK_TRACE) */
    uint64_t tr_grants, tr_parks, tr_yields, tr_quantum_yields;
    uint64_t tr_runlen, tr_runlen_max; /* consecutive grants w/o park */
    int tr_last_release; /* 0=none 1=park 2=yield 3=quantum 4=revoke */
    uint64_t tr_park_fields_total;
    void *holder;        /* [tickDefault trace] last consumer of park_mq */
    int posted_yielded;      /* [tickDefault] posted-quantum fired this grant */
    /* [tickDefault] persistent FIFO wait ticket: survives valve
     * re-parks on the same queue (retail mtqueue order is enqueue
     * order, not last-park order). Cleared on consume/yield. */
    void *wait_mq;
    int wait_kind;
    uint64_t wait_ticket;
    uint64_t wait_field0;
    int acquire_ready; /* broke park loop (post/valve): stays pickable
                        * in tok_acquire_wait even if vc drops to 0
                        * (post stolen by a faster consumer) */
    long host_tid;     /* [tickStag] kernel tid captured by the owning
                        * thread (tok_self_reg); driver reads its
                        * /proc utime to tell a burning-CPU spinner
                        * from a merely descheduled owner. 0=unknown */
    void *low_stack_base; /* <2 GiB host stack mmap base (4 MiB + 4 KiB guard) */
    int low_stack_slot;   /* slot index in [0, PC_LOW_STACK_SLOTS), -1 if none */
    /* [tickBurst] tokenless-span trace (IJIM_TOKLESS_TRACE) */
    uint64_t revoke_field;
    unsigned long revoke_switches;
    int revoke_traced;
    /* [tickFlip] seq at last FIRSTGRANT census (registry slots are
     * reused per VA across lifetimes; tr_grants is cumulative) */
    unsigned fg_seq;
    /* [tickKick] 1 while this thread sits in os_destroy_thread's
     * virtual join loop (host usleep poll, guest-invisible): such an
     * owner reads non-burning by utime but is host-waiting, not
     * descheduled — driver-force deferral must exempt it or every
     * zombie join eats the defer bound (tickFlip du leg). */
    volatile int join_wait;
    /* [tickSnap] 1 from this thread's AI-queue (tab[6]) consuming-slice
     * claim until its next park (slice end). Sticky across mid-slice
     * quantum yields (park_mq is cleared there). Driver snap deferral
     * keys on it: a snap landing mid-slice poisons the park stamp
     * (fx3 kick3857: claim->park +31258 ticks vs +1 clean). */
    int ai_slice;
    uint64_t ai_slice_tick0;  /* virtual tick at slice claim */
    uint64_t ai_slice_wall0;  /* CLOCK_MONOTONIC ms at slice claim */
    uint64_t ai_slice_snap0;  /* [tickSnap] g_snap_jump_total at claim */
    /* [tickClaim] consumed-post due tick captured at claim (last AI
     * delivery due pushed by boot_main; ~0 = none captured) + daemon
     * grant counter at claim (pre-increment): stamp candidates that
     * are pure functions of virtual state only (due + daemon-own
     * slice grants) need both, recorded under g_tok_mu at claim. */
    uint64_t ai_slice_due;
    uint64_t ai_slice_grants0;
    /* [cpucharge] rdtsc slice stamp (0=unbilled) + sub-quantum carry */
    uint64_t cpu_t0;
    uint64_t cpu_carry;
    /* [pcPortPerf] Cooperative user-space fiber context.
     * SysV layout (8): rbx,rbp,r12,r13,r14,r15,rsp,rip.
     * [pcWinDeploy] Windows x64 ABI also preserves rdi/rsi, so the WIN32
     * layout is 10 slots: rbx,rbp,rdi,rsi,r12,r13,r14,r15,rsp,rip.
     * Slot indices go through PC_FIBER_IDX_* below (single definition). */
#ifdef _WIN32
    uint64_t fiber_ctx[32];
#else
    uint64_t fiber_ctx[8];
#endif
    uint32_t saved_sr;
} reg_t;

/* <2 GiB host stack pool [0x20000000, 0x30000000): 64 slots x 4 MiB.
 * Every guest pthread stack lives strictly below 0x40000000 so every
 * stack-local address (&reply, &name_buf, &desc) fits losslessly in u32
 * and s32 without truncation or sign-extension — retiring all ~15 stack-
 * heap-mirror compat transforms permanently. Bottom 4 KiB of each slot
 * is PROT_NONE for instant stack-overflow detection. */
#define PC_LOW_STACK_BASE   0x20000000u
#define PC_LOW_STACK_SIZE   0x00400000u /* 4 MiB per thread */
#define PC_LOW_STACK_GUARD  0x00001000u /* 4 KiB guard page */
#define PC_LOW_STACK_SLOTS  64
static uint8_t g_low_stack_used[PC_LOW_STACK_SLOTS];
static pthread_mutex_t g_low_stack_mu = PTHREAD_MUTEX_INITIALIZER;
#ifdef _WIN32
static uint8_t g_low_stack_reserved[PC_LOW_STACK_SLOTS];

/* Pre-reserve every free 4 MiB slot in [0x20000000, 0x30000000) during early
 * boot (before SDL3 / Vulkan / audio drivers initialize) so OS and GPU driver
 * allocations can never eat into the <2 GiB guest fiber stack pool. Per-slot
 * reservation tolerates any pre-existing Windows heap inside the range. */
void pc_hle_reserve_low_stack_pool(void)
{
    int count = 0;
    for (int i = 0; i < PC_LOW_STACK_SLOTS; i++) {
        if (g_low_stack_reserved[i]) {
            count++;
            continue;
        }
        uintptr_t addr = (uintptr_t)PC_LOW_STACK_BASE +
                         (uintptr_t)i * (uintptr_t)PC_LOW_STACK_SIZE;
        void *r = VirtualAlloc((LPVOID)addr, PC_LOW_STACK_SIZE,
                               MEM_RESERVE, PAGE_NOACCESS);
        if (r == (void *)addr) {
            g_low_stack_reserved[i] = 1;
            count++;
        }
    }
    if (pc_verbose())
        fprintf(stderr, "[pc_hle_thread] pre-reserved %d/%d <2 GiB stack slots\n",
                count, PC_LOW_STACK_SLOTS);
}
#endif

static void *low_stack_alloc(int *slot_out)
{
    pthread_mutex_lock(&g_low_stack_mu);
    for (int i = 0; i < PC_LOW_STACK_SLOTS; i++) {
        if (g_low_stack_used[i])
            continue;
        uintptr_t addr = (uintptr_t)PC_LOW_STACK_BASE +
                         (uintptr_t)i * (uintptr_t)PC_LOW_STACK_SIZE;
#ifdef _WIN32
        void *p = NULL;
        if (g_low_stack_reserved[i]) {
            /* Commit above the 4 KiB guard page inside the pre-reserved slot. */
            void *c = VirtualAlloc((LPVOID)(addr + PC_LOW_STACK_GUARD),
                                   PC_LOW_STACK_SIZE - PC_LOW_STACK_GUARD,
                                   MEM_COMMIT, PAGE_READWRITE);
            if (!c)
                continue;
            p = (void *)addr;
        } else {
            /* Fallback: VirtualAlloc at a fixed hint fails cleanly when occupied. */
            p = VirtualAlloc((LPVOID)addr, PC_LOW_STACK_SIZE,
                             MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            if (!p || p != (LPVOID)addr)
                continue;
            DWORD old_prot = 0;
            if (!VirtualProtect(p, PC_LOW_STACK_GUARD, PAGE_NOACCESS, &old_prot)) {
                VirtualFree(p, 0, MEM_RELEASE);
                continue;
            }
        }
#else
        void *p = mmap((void *)addr, PC_LOW_STACK_SIZE,
                       PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
                       -1, 0);
        if (p == MAP_FAILED)
            continue;
        if (mprotect(p, PC_LOW_STACK_GUARD, PROT_NONE) != 0) {
            munmap(p, PC_LOW_STACK_SIZE);
            continue;
        }
#endif
        g_low_stack_used[i] = 1;
        pthread_mutex_unlock(&g_low_stack_mu);
        if (slot_out)
            *slot_out = i;
        return p;
    }
    pthread_mutex_unlock(&g_low_stack_mu);
    fprintf(stderr, "[pc_hle_thread] FATAL: exhausted <2 GiB host stack pool "
                    "[0x%08x, 0x%08x)\n",
            PC_LOW_STACK_BASE,
            PC_LOW_STACK_BASE + PC_LOW_STACK_SLOTS * PC_LOW_STACK_SIZE);
    abort();
}

static void low_stack_free(void *base, int slot)
{
    if (!base)
        return;
#ifdef _WIN32
    if (slot >= 0 && slot < PC_LOW_STACK_SLOTS && g_low_stack_reserved[slot]) {
        VirtualFree((char *)base + PC_LOW_STACK_GUARD,
                    PC_LOW_STACK_SIZE - PC_LOW_STACK_GUARD, MEM_DECOMMIT);
    } else {
        VirtualFree(base, 0, MEM_RELEASE);
    }
#else
    munmap(base, PC_LOW_STACK_SIZE);
#endif
    if (slot >= 0 && slot < PC_LOW_STACK_SLOTS) {
        pthread_mutex_lock(&g_low_stack_mu);
        g_low_stack_used[slot] = 0;
        pthread_mutex_unlock(&g_low_stack_mu);
    }
}

#ifndef _WIN32
static void *low_stack_trampoline(void *arg)
{
    void (*fn)(void) = (void (*)(void))arg;
    fn();
    return NULL;
}
#endif

extern void pc_fiber_switch(uint64_t *from_ctx, const uint64_t *to_ctx);
extern void pc_fiber_trampoline_asm(void);
extern void pc_fiber_run_on_stack_asm(void (*fn)(void), void *sp_top);
extern uint32_t pc_hle_status_get(void);
extern void pc_hle_status_set(uint32_t value);
int pc_hle_fiber_mode_active(void);

/* Run a synchronous boot/init function on a dedicated <2 GiB host stack so
 * even main-thread guest calls never leak 0x7fff... stack addresses.
 * On Win64 MinGW, winpthreads silently ignores pthread_attr_setstack(), so
 * always switch %rsp and TEB StackBase/StackLimit explicitly via assembly. */
int pc_hle_run_on_low_stack(void (*fn)(void))
{
    int slot = -1;
    void *base = low_stack_alloc(&slot);
#ifndef _WIN32
    if (pc_hle_fiber_mode_active())
#endif
    {
        uintptr_t sp_top = ((uintptr_t)base + PC_LOW_STACK_SIZE - 32u) & ~(uintptr_t)15u;
        pc_fiber_run_on_stack_asm(fn, (void *)sp_top);
        low_stack_free(base, slot);
        return 0;
    }
#ifndef _WIN32
    pthread_attr_t attr;
    pthread_t thr;
    pthread_attr_init(&attr);
    int rc = pthread_attr_setstack(&attr,
                                   (uint8_t *)base + PC_LOW_STACK_GUARD,
                                   PC_LOW_STACK_SIZE - PC_LOW_STACK_GUARD);
    if (rc != 0) {
        if (pc_verbose()) {
            fprintf(stderr, "[pc_hle_thread] pthread_attr_setstack failed: %d\n", rc);
        }
        pthread_attr_destroy(&attr);
        low_stack_free(base, slot);
        return -1;
    }
    rc = pthread_create(&thr, &attr, low_stack_trampoline, (void *)fn);
    pthread_attr_destroy(&attr);
    if (rc != 0) {
        if (pc_verbose()) {
            fprintf(stderr, "[pc_hle_thread] low-stack boot thread failed: %d\n", rc);
        }
        low_stack_free(base, slot);
        return -1;
    }
    pthread_join(thr, NULL);
    low_stack_free(base, slot);
    return 0;
#endif
}

extern unsigned pc_hle_thread_created_count;
extern unsigned pc_hle_thread_started_count;
extern void pc_hle_set_current_thread(void *t); /* pc_hle_os.c TLS */
extern void *pc_hle_current_thread_va(void); /* pc_hle_os.c TLS getter */
#define PC_MAX_THREADS 64
static reg_t g_reg[PC_MAX_THREADS];
static int g_nreg;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static unsigned g_created, g_started;

static reg_t *find_reg(void *t, int create);
/* [tick-token] global token state. Lock order: never take g_lock
 * while holding g_tok_mu (self lookups happen before tok_mu; the
 * arbitration scan reads append-only registry fields lock-free). */
/* [tickBurst] recursive: claimant service passes hold tok_mu across
 * the pass (delivery atomicity); pass bodies re-enter tok_mu via
 * maybe_quantum on the same thread. */
static pthread_mutex_t g_tok_mu = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
static pthread_cond_t g_tok_cv = PTHREAD_COND_INITIALIZER;
static reg_t *g_tok_owner;
static volatile uint64_t g_tok_field;
static unsigned g_tok_seqctr;
static uint64_t g_ready_seq_ctr;
static unsigned long g_tok_switches, g_tok_parks, g_tok_quantum,
                     g_tok_valve, g_tok_waits, g_tok_revoke;
static int g_tok_on_cache = -1;
static int g_virt_on_cache = -1;
static int g_fiber_on_cache = -1;
static int g_in_fiber_loop;
static uint64_t g_quantum_epoch = 1;
static uint64_t g_quantum_clean_epoch;
static uint64_t g_live_fiber_mask; /* bit i = g_reg[i] is spawned && !exited && !destroyed */
#ifdef _WIN32
static uint64_t g_sched_ctx[32];
static uint64_t g_dead_ctx[32];
#else
static uint64_t g_sched_ctx[8];
static uint64_t g_dead_ctx[8];
#endif
static void *g_dead_stack_base;
static int g_dead_stack_slot = -1;
static __thread reg_t *g_tls_self_reg;
#ifdef _WIN32
/* Saved OS-stack context for Win64 pthread fallback mode (IJIM_FIBERS=0 /
 * IJIM_VIRTUAL_INJECT=0). Switching back to g_tls_win_parent_ctx restores the
 * original Win64 OS stack and TEB StackBase/StackLimit before thread_main()
 * returns, avoiding RtlUnwindEx / STATUS_BAD_STACK inside winpthreads. */
static __thread uint64_t *g_tls_win_parent_ctx;
#endif

void pc_hle_pthread_exit(void)
{
#ifdef _WIN32
    if (!g_in_fiber_loop && g_tls_win_parent_ctx) {
        uint64_t *parent = g_tls_win_parent_ctx;
        uint64_t discard_ctx[32];
        g_tls_win_parent_ctx = NULL;
        pc_fiber_switch(discard_ctx, parent);
    }
#endif
    pthread_exit(NULL);
}

int pc_hle_token_enabled(void);
/* [tickBurst] driver-side service atomicity helpers (boot_main.c
 * takes tok_mu BEFORE g_svc_mu, matching the claimant lock order
 * tok_mu -> g_svc_mu; IJIM_TOK_HOLD_SVC=0 restores legacy). */
void pc_hle_token_lock(void)
{
    static int hold_svc = -1;
    if (hold_svc < 0) {
        const char *e = getenv("IJIM_TOK_HOLD_SVC");
        hold_svc = (e && e[0] == '0') ? 0 : 1;
    }
    if (hold_svc && pc_hle_token_enabled())
        pthread_mutex_lock(&g_tok_mu);
}
void pc_hle_token_unlock(void)
{
    static int hold_svc = -1;
    if (hold_svc < 0) {
        const char *e = getenv("IJIM_TOK_HOLD_SVC");
        hold_svc = (e && e[0] == '0') ? 0 : 1;
    }
    if (hold_svc && pc_hle_token_enabled())
        pthread_mutex_unlock(&g_tok_mu);
}

int pc_hle_token_enabled(void)
{
    if (g_tok_on_cache < 0) {
        const char *e = getenv("IJIM_TICK_TOKEN");
        g_tok_on_cache = (e && e[0] == '0') ? 0 : 1;
    }
    return g_tok_on_cache;
}

/* Discrete-event virtual tick mode is now the DEFAULT (fast & ±0
 * deterministic; IJIM_VIRTUAL_INJECT=0 or IJIM_TICK_TOKEN=0 restores
 * the legacy wall-poller path for A/B comparison). */
void pc_hle_set_virtual_inject(int enabled)
{
    g_virt_on_cache = enabled ? 1 : 0;
}

int pc_hle_virtual_inject_enabled(void)
{
    if (g_virt_on_cache < 0) {
        const char *e = getenv("IJIM_VIRTUAL_INJECT");
        g_virt_on_cache = (e && e[0] == '0') ? 0 : 1;
    }
    return g_virt_on_cache && pc_hle_token_enabled();
}

extern int pc_virtual_advance_next_event(void) __attribute__((weak));
extern int pc_virtual_target_reached(void) __attribute__((weak));
extern int pc_state_request_pending(void) __attribute__((weak));
extern void pc_state_service_pending(void) __attribute__((weak));

int pc_hle_fiber_mode_active(void)
{
    if (g_fiber_on_cache < 0) {
        const char *e = getenv("IJIM_FIBERS");
        g_fiber_on_cache = (e && e[0] == '0') ? 0 : 1;
    }
    return g_fiber_on_cache && pc_virtual_advance_next_event != NULL &&
           pc_hle_virtual_inject_enabled();
}

static int tok_trace_enabled(void)
{
    static int c = -1;
    if (c < 0) {
        const char *e = getenv("IJIM_TOK_TRACE");
        c = (e && e[0] == '1') ? 1 : 0;
    }
    return c;
}
static void tok_trace_dump(const char *tag, uint64_t field);
/* [tickDefault trace] last-consumer table per derived queue: the
 * holder of a depth-1 mutex queue is its last consumer until it
 * sends. Recorded at claim when vc>0 at grant. */
struct mq_cons {
    void *mq;
    reg_t *who;
    uint64_t field;
};
static struct mq_cons g_mq_cons[64];
static int g_mq_cons_next;
static void mq_cons_record(void *mq, reg_t *who, uint64_t f)
{
    for (int i = 0; i < 64; i++)
        if (g_mq_cons[i].mq == mq) {
            g_mq_cons[i].who = who;
            g_mq_cons[i].field = f;
            return;
        }
    g_mq_cons[g_mq_cons_next].mq = mq;
    g_mq_cons[g_mq_cons_next].who = who;
    g_mq_cons[g_mq_cons_next].field = f;
    g_mq_cons_next = (g_mq_cons_next + 1) & 63;
}
static reg_t *mq_cons_lookup(void *mq)
{
    for (int i = 0; i < 64; i++)
        if (g_mq_cons[i].mq == mq) {
            return g_mq_cons[i].who;
        }
    return NULL;
}
static uint64_t g_wait_ticket_ctr;

static reg_t *tok_self_reg(void)
{
    if (g_in_fiber_loop)
        return g_tok_owner;
    void *t = pc_hle_current_thread_va();
    reg_t *r;
    if (!t)
        return NULL;
    r = g_tls_self_reg;
    if (r && r->thread == t)
        return r;
    pthread_mutex_lock(&g_lock);
    r = find_reg(t, 0);
    pthread_mutex_unlock(&g_lock);
    if (r) {
        if (!r->host_tid) {
#ifdef _WIN32
            /* [pcWinDeploy] No SYS_gettid on Windows; host_tid stays 0
             * (unknown — the tickStag driver treats 0 as unknown). */
            r->host_tid = 0;
#else
            /* [tickStag] capture own kernel tid once (self-call only). */
            extern long syscall(long, ...);
            r->host_tid = syscall(186 /* SYS_gettid on x86-64 */);
#endif
        }
        g_tls_self_reg = r;
    }
    return r;
}

static int tok_mq_sane(const volatile uint32_t *mq)
{
    uint32_t vc, first, mc, msg;
    if (!mq)
        return 0;
    vc = mq[2];
    first = mq[3];
    mc = mq[4];
    msg = mq[5];
    /* msg may be a guest VA (mirror queues) or a host pointer
     * (host-arena shim queues, e.g. the DevMgr event queue at
     * 0x58dd20 — tok-dbg measured): require only nonzero. */
    return mc >= 1 && mc <= 1024 && vc <= mc && first < mc && msg != 0;
}

/* Priority-0 idle thread (boot_threads_spawn_then_yield_loop after its
 * initial boot spawns) loops os_thread_yield() forever when no active
 * thread is runnable. Treating it as quiescent lets the discrete-event
 * scheduler fast-forward directly to the next hardware deadline instead
 * of spinning 15,625 empty yields per VI field. */
static inline int tok_is_idle_thread(const reg_t *r)
{
    if (g_in_fiber_loop)
        return r->pri == 0 && r->idle_yielded;
    return pc_hle_virtual_inject_enabled() && r->pri == 0 && r->idle_yielded;
}

/* Park-condition: may this thread be picked? Called with g_tok_mu
 * held; queue word reads race benignly with the poller's posts
 * (single aligned u32 loads; the guest re-tests under pc_queue_lock
 * after reacquiring, so a stale read only costs a re-park). */
static inline int tok_ready(reg_t *r)
{
    const volatile uint32_t *mq;
    if (!r->spawned || r->exited || r->destroyed)
        return 0;
    if (r->tok_state == 3) { /* PARKED */
        if (r->park_kind == 3)
            return 0; /* permanent idle-forever wait (exits only on destroy) */
        if (r->park_kind == 0 || !r->park_mq) {
            /* Generic park: deterministic 1-field valve in virtual mode
             * (evaluated atomically under g_tok_mu — zero host race). */
            if (g_in_fiber_loop || pc_hle_virtual_inject_enabled())
                return (g_tok_field - r->park_field0) >= 1u;
            return 0;
        }
        if (!g_in_fiber_loop && r->acquire_ready && !pc_hle_virtual_inject_enabled())
            return 1;
        mq = (const volatile uint32_t *)r->park_mq;
        if (r->park_kind == 1)
            return (int32_t)mq[2] > 0;
        return (int32_t)mq[2] < (int32_t)mq[4];
    }
    return r->tok_state == 0 || r->tok_state == 1; /* NEW / READY */
}

static reg_t *tok_pick_locked_ex(const reg_t *skip_reg)
{
    reg_t *best = NULL;
    if (g_in_fiber_loop) {
        uint64_t m = g_live_fiber_mask;
        while (m) {
            int i = __builtin_ctzll(m);
            m &= m - 1;
            reg_t *r = &g_reg[i];
            if (r == g_tok_owner || r == skip_reg ||
                (r->pri == 0 && r->idle_yielded) || !tok_ready(r))
                continue;
            if (!best || r->pri > best->pri ||
                (r->pri == best->pri &&
                 (r->ready_seq < best->ready_seq ||
                  (r->ready_seq == best->ready_seq && r->seq < best->seq))))
                best = r;
        }
        return best;
    }
    for (int i = 0; i < g_nreg; i++) {
        reg_t *r = &g_reg[i];
        if (r == g_tok_owner || r == skip_reg || tok_is_idle_thread(r) ||
            !tok_ready(r))
            continue;
        if (!best || r->pri > best->pri ||
            (r->pri == best->pri &&
             (r->ready_seq < best->ready_seq ||
              (r->ready_seq == best->ready_seq && r->seq < best->seq))))
            best = r;
    }
    /* Strict N64 libultra priority arbitration (highest pri first; FIFO
     * ready_seq within equal priority; creation seq tie-break). Never let
     * a lower-priority thread preempt a READY higher-priority thread — e.g.
     * pri-10 hwExit preempting pri-117 hwMixerUpdate mid-hwYieldWait(). */
    return best;
}

static reg_t *tok_pick_locked(void)
{
    return tok_pick_locked_ex(NULL);
}

/* [tick-stage2] virtual tick counter. Writers: token grants
 * (tok_acquire_wait claim), COP0 Count reads by the owner
 * (pc_hle_virtual_tick_bump), driver force-field (quiescence /
 * stagnation failsafe). __sync_fetch_and_add keeps concurrent
 * bumps lossless enough (order among host threads is invisible:
 * only the total at field boundaries is guest-visible). */
static volatile uint64_t g_virt_tick;

uint64_t pc_hle_ticks_per_field(void)
{
    static uint64_t k;
    if (!k) {
        const char *e = getenv("IJIM_TICKS_PER_FIELD");
        long v = e ? atol(e) : 0;
        k = v > 0 ? (uint64_t)v : 15625ull;
    }
    return k;
}

uint64_t pc_hle_virtual_tick(void)
{
    if (g_in_fiber_loop)
        return g_virt_tick;
    return __sync_fetch_and_add((volatile uint64_t *)&g_virt_tick, 0ull);
}

void pc_hle_virtual_tick_bump(void)
{
    if (g_in_fiber_loop) {
        g_virt_tick++;
        return;
    }
    __sync_fetch_and_add((volatile uint64_t *)&g_virt_tick, 1ull);
}

/* [tickEpisode] bulk tick add for deadline-stepped forcing
 * (boot_main.c pc_virtual_force_step_field). Same single-writer class
 * as the force-field add below. */
void pc_hle_virtual_tick_add(uint64_t n)
{
    if (g_in_fiber_loop) {
        g_virt_tick += n;
        return;
    }
    __sync_fetch_and_add((volatile uint64_t *)&g_virt_tick, n);
}


/* Advance the tick to just past the next field boundary so the
 * next service pass performs exactly one more VI field. Called
 * by the boot_main driver only (quiescence / stagnation). */
void pc_hle_virtual_force_field(void)
{
    uint64_t k = pc_hle_ticks_per_field();
    /* [tickStag] IJIM_FORCE_PRESERVE=1: advance by exactly one field
     * preserving the intra-field tick fraction instead of snapping
     * to the next boundary (snap discards a load-dependent fraction
     * — measured avg ~1953 ticks at seq9 forces — shifting every
     * subsequent deadline phase). Fraction preservation makes the
     * guest tick timeline a pure function of grants + Count reads +
     * forced-episode count. Default (unset) = legacy snap.
     * [tickStag verdict] preserve measured: stub crosses the vi3800
     * wedge 3/3 and collapses vi3800-key variance to +-0 guest
     * counters, BUT the offline RT64 leg wedges under it (992
     * submits frozen, passes 11.7M@vi4200) while snap crosses
     * offline at 1380@vi7000 under the same load. NOT landed as
     * default; env experiment only (see TICKSTAG_FINDINGS). */
    static int preserve = -1;
    if (preserve < 0) {
        const char *e = getenv("IJIM_FORCE_PRESERVE");
        preserve = (e && e[0] == '1') ? 1 : 0;
    }
    if (preserve) {
        __sync_fetch_and_add((volatile uint64_t *)&g_virt_tick, k);
        return;
    }
    uint64_t t = pc_hle_virtual_tick();
    __sync_fetch_and_add((volatile uint64_t *)&g_virt_tick, k - (t % k));
}

int pc_hle_token_is_owner(void)
{
    if (g_in_fiber_loop)
        return g_tok_owner != NULL;
    reg_t *self = tok_self_reg();
    int own = 0;
    if (!self)
        return 0;
    pthread_mutex_lock(&g_tok_mu);
    own = (g_tok_owner == self);
    pthread_mutex_unlock(&g_tok_mu);
    return own;
}

/* Quiescent = token free and no thread pickable: every spawned
 * guest thread is parked on a condition only device service can
 * post (or revoked-spinning tokenless, stage-1 R-TT4 class). */
int pc_hle_token_quiescent(void)
{
    int q;
    pthread_mutex_lock(&g_tok_mu);
    q = (!g_tok_owner && tok_pick_locked() == NULL);
    pthread_mutex_unlock(&g_tok_mu);
    return q;
}

uint64_t pc_hle_token_grants(void)
{
    return (uint64_t)g_tok_switches;
}

/* [tickFlip] posted-waiter census for driver-force deferral: a
 * thread parked recv (kind1) whose queue condition already holds
 * (a previous pass posted its completion) but which has not yet
 * claimed the token to run the consuming slice. While such a
 * waiter exists, virtual progress is possible without a tick
 * snap (spinner owner exits its poll on the already-posted
 * condition, yields at its next chokepoint, waiter claims via
 * the posted-waiter pick rule) — the only unknown is host wake
 * latency. Forcing during that window snaps the tick and makes
 * the consumer's deadline-registering slice (e.g. MusyX daemon
 * AI_LEN kick) land a field late host-dependently (first
 * divergence ft pair @field4306: ai_off=3895 vs -1 at the 4305
 * force). Caller holds no locks; takes tok_mu briefly. */
/* [tickKick] owner host-wait census for driver-force deferral:
 * 1 iff the token owner is inside os_destroy_thread's join loop. */
int pc_hle_token_owner_join_wait(void)
{
    int jw = 0;
    pthread_mutex_lock(&g_tok_mu);
    jw = (g_tok_owner && g_tok_owner->join_wait) ? 1 : 0;
    pthread_mutex_unlock(&g_tok_mu);
    return jw;
}

/* [tickKick] AI kick registration stamp: written by the MusyX daemon
 * thread at its recv park (slice end, just after ai_dma_start_if_idle
 * stored AI_LEN), consumed by the boot_main service pass. Replaces
 * pass-observation tick stamping (due = observation_tick + k/4), whose
 * observation pass class (claimant SPPASS pass at write+~15 vs driver
 * boundary force) was host-scheduled — first field divergence of the
 * fix pair @kick3810 (fix_a drv=1 boundary vs fix_b drv=0 frac15).
 * Stamp tick = virtual tick at park entry (tok_mu held): guest slice
 * execution between claim and park advances tick only by the daemon's
 * own yield-grants (+1 each) and any driver snap during host
 * deschedule — measured park-tick spread across legs = 2 ticks. */
static volatile uint64_t g_ai_reg_tick;
static volatile int g_ai_reg_pending;
/* [ws1Audio] AI_LEN/AI_DRAM captured at stamp time (before *ailen is
 * consumed below): boot_main needs the exact buffer length to derive
 * the AI completion deadline from AI_DACRATE, and the interactive
 * sink needs addr+len at completion even when the stamp path (not
 * the poller REG observation) consumed the kick. */
static volatile uint32_t g_ai_reg_len, g_ai_reg_addr;
uint32_t pc_hle_ai_reg_last_len(void) {
    return g_ai_reg_len;
}
uint32_t pc_hle_ai_reg_last_addr(void) {
    return g_ai_reg_addr;
}
/* [tickClaim] last delivered AI post's due tick (boot_main pushes at
 * delivery, before clearing g_ai_due_tick); captured into the daemon
 * reg at its consuming-slice claim. Plus a pending-stamp accessor for
 * the driver's pending-stamp deferral arm. */
static volatile uint64_t g_ai_last_due;
void pc_hle_ai_last_due_set(uint64_t due)
{
    if (g_in_fiber_loop) {
        g_ai_last_due = due;
        return;
    }
    pthread_mutex_lock(&g_tok_mu);
    g_ai_last_due = due;
    pthread_mutex_unlock(&g_tok_mu);
}
int pc_hle_ai_reg_pending(void)
{
    if (g_in_fiber_loop) {
        return g_ai_reg_pending;
    }
    int p;
    pthread_mutex_lock(&g_tok_mu);
    p = g_ai_reg_pending;
    pthread_mutex_unlock(&g_tok_mu);
    return p;
}
int pc_hle_ai_reg_take(uint64_t *tick_out)
{
    if (g_in_fiber_loop) {
        if (!g_ai_reg_pending) {
            return 0;
        }
        if (tick_out) {
            *tick_out = g_ai_reg_tick;
        }
        g_ai_reg_pending = 0;
        return 1;
    }
    int took = 0;
    pthread_mutex_lock(&g_tok_mu);
    if (g_ai_reg_pending) {
        if (tick_out) {
            *tick_out = g_ai_reg_tick;
        }
        g_ai_reg_pending = 0;
        took = 1;
    }
    pthread_mutex_unlock(&g_tok_mu);
    return took;
}

/* [tickSnap] monotonic wall ms for AIKICK trace anatomy (host
 * deschedule vs host-blocking inside the daemon slice). */
static uint64_t aikick_wall_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ull + (uint64_t)ts.tv_nsec / 1000000ull;
}

/* [tickSnap] 1 iff an AI-daemon consuming slice is currently open
 * (claimed the tab[6] post, not yet parked). The slice crosses
 * quantum yields mid-slice (trace anatomy base_a150: at the snap
 * moments inside a +31258-tick slice the token owner was seq21,
 * then seq9 — the daemon had yielded and was descheduled in
 * re-acquire), so "open" must not require owner==daemon; the
 * driver's other predicates (owner not burning, not join-waiting,
 * AI window open, 500 ms failsafe) carry the deadlock discipline:
 * a burning third-party spinner still forces immediately, and a
 * slice that ever blocks on a pass-supplied completion without
 * parking is force-released by the bound. */
int pc_hle_token_ai_slice_active(void)
{
    int active = 0;
    pthread_mutex_lock(&g_tok_mu);
    for (int i = 0; i < g_nreg; i++) {
        reg_t *r = &g_reg[i];
        if (r->ai_slice && !r->destroyed) {
            active = 1;
            break;
        }
    }
    pthread_mutex_unlock(&g_tok_mu);
    return active;
}

/* [tickSnap] wall age (ms) of the open AI slice, -1 if none. The
 * driver slice-deferral arm bounds on this instead of frozen_ms /
 * owner utime: at snap moments the token owner is a third thread
 * (seq21/seq9) whose burst utime reads "burning" while the daemon
 * itself is the descheduled thread (fx_a150: arm never fired).
 * Clean slices complete in 0-2 ms wall; descheduled ones in
 * ~25-52 ms at loadavg ~9 (base_a150 anatomy). */
long pc_hle_token_ai_slice_age_ms(void)
{
    long age = -1;
    pthread_mutex_lock(&g_tok_mu);
    for (int i = 0; i < g_nreg; i++) {
        reg_t *r = &g_reg[i];
        if (r->ai_slice && !r->destroyed) {
            age = (long)(aikick_wall_ms() - r->ai_slice_wall0);
            break;
        }
    }
    pthread_mutex_unlock(&g_tok_mu);
    return age;
}

/* [tickSnap] cumulative driver snap-jump total (virtual ticks added
 * by pc_virtual_force_step_field across all force sites). Written by
 * the boot_main driver at each snap (serialized under g_tok_mu);
 * read at AI slice claim/park to de-snap the registration stamp:
 * a snap landing mid-slice (daemon host-descheduled, fx3 kick3857)
 * inflates park_tick and the predicted-pass tick by the same jump
 * total, so subtracting the slice-window delta restores the stamp
 * the clean leg produced. Env IJIM_AI_SLICE_SNAP=0 restores the
 * tickKick stamp. */
static uint64_t g_snap_jump_total;
void pc_hle_token_snap_add(uint64_t jump)
{
    if (!jump)
        return;
    pthread_mutex_lock(&g_tok_mu);
    g_snap_jump_total += jump;
    pthread_mutex_unlock(&g_tok_mu);
}

int pc_hle_token_posted_waiter_pending(void)
{
    int pending = 0;
    pthread_mutex_lock(&g_tok_mu);
    for (int i = 0; i < g_nreg; i++) {
        reg_t *r = &g_reg[i];
        if (r->tok_state == 3 && r->park_kind == 1 && tok_ready(r)) {
            pending = 1;
            break;
        }
    }
    pthread_mutex_unlock(&g_tok_mu);
    return pending;
}

/* [tickStag] driver snapshot for stagnation anatomy: owner identity/
 * state, whether anyone is pickable, and the per-thread grant totals
 * of the top grant-burners are the diagnostic. Guest-invisible. */
void pc_hle_token_driver_snapshot(int *owner_pri, int *owner_seq,
                                  int *owner_state, int *owner_grants,
                                  int *any_pickable, uint64_t *field_out,
                                  long *owner_tid_out)
{
    pthread_mutex_lock(&g_tok_mu);
    if (owner_pri) {
        *owner_pri = g_tok_owner ? g_tok_owner->pri : -1;
    }
    if (owner_seq) {
        *owner_seq = g_tok_owner ? (int)g_tok_owner->seq : -1;
    }
    if (owner_state) {
        *owner_state = g_tok_owner ? g_tok_owner->tok_state : -1;
    }
    if (owner_grants) {
        *owner_grants = g_tok_owner ? (int)g_tok_owner->tr_grants : -1;
    }
    if (owner_tid_out) {
        *owner_tid_out = g_tok_owner ? g_tok_owner->host_tid : 0;
    }
    if (any_pickable) {
        *any_pickable = tok_pick_locked() != NULL;
    }
    if (field_out) {
        *field_out = g_tok_field;
    }
    pthread_mutex_unlock(&g_tok_mu);
}

/* [tick-stage2] park census dump (SIGUSR2 / diagnostics): per-thread
 * token state, derived park queue + live queue counts, so a park
 * frontier names its missing completion without a debugger. */
void pc_hle_token_dump_census(const char *tag)
{
    pthread_mutex_lock(&g_tok_mu);
    reg_t *own = g_tok_owner;
    pthread_mutex_unlock(&g_tok_mu);
    fprintf(stderr, "[tok-census] %s tick=%llu field=%llu grants=%lu "
                    "owner=%p pri=%d\n",
            tag ? tag : "?", (unsigned long long)pc_hle_virtual_tick(),
            (unsigned long long)g_tok_field, g_tok_switches,
            own ? own->thread : NULL, own ? own->pri : -1);
    for (int i = 0; i < g_nreg; i++) {
        reg_t *r = &g_reg[i];
        const volatile uint32_t *mq = (const volatile uint32_t *)r->park_mq;
        int vc = -1, mc = -1;
        if (mq && r->park_kind) {
            vc = (int32_t)mq[2];
            mc = (int32_t)mq[4];
        }
        fprintf(stderr, "[tok-census] %p pri=%d seq=%u spawned=%d "
                        "tok_state=%d park_kind=%d park_mq=%p vc=%d mc=%d "
                        "destroyed=%d exited=%d\n",
                r->thread, r->pri, r->seq, r->spawned, r->tok_state,
                r->park_kind, r->park_mq, vc, mc, r->destroyed, r->exited);
    }
    fflush(stderr);
}

/* [tickDefault] grant-trace dump: per-thread grant/park/yield/runlen
 * accounting + live park queue words. Called every 200 fields when
 * IJIM_TOK_TRACE=1 (and from census paths). Guest-invisible. */
static void tok_trace_dump(const char *tag, uint64_t field)
{
    fprintf(stderr, "[tok-trace] %s field=%llu tick=%llu grants_total=%lu "
                    "parks=%lu quantum=%lu valve=%lu revoke=%lu\n",
            tag ? tag : "?", (unsigned long long)field,
            (unsigned long long)pc_hle_virtual_tick(),
            g_tok_switches, g_tok_parks, g_tok_quantum, g_tok_valve,
            g_tok_revoke);
    for (int i = 0; i < g_nreg; i++) {
        reg_t *r = &g_reg[i];
        const volatile uint32_t *mq = (const volatile uint32_t *)r->park_mq;
        int vc = -1, mc = -1;
        if (mq && r->park_kind) {
            vc = (int32_t)mq[2];
            mc = (int32_t)mq[4];
        }
        fprintf(stderr, "[tok-trace] %p pri=%d seq=%u state=%d grants=%llu "
                        "parks=%llu yields=%llu quanta=%llu runlen=%llu/%llu "
                        "lastrel=%d park_kind=%d park_mq=%p vc=%d mc=%d "
                        "park_age=%llu grant_age=%llu holder=%p\n",
                r->thread, r->pri, r->seq, (int)r->tok_state,
                (unsigned long long)r->tr_grants,
                (unsigned long long)r->tr_parks,
                (unsigned long long)r->tr_yields,
                (unsigned long long)r->tr_quantum_yields,
                (unsigned long long)r->tr_runlen,
                (unsigned long long)r->tr_runlen_max,
                r->tr_last_release, r->park_kind, r->park_mq, vc, mc,
                (unsigned long long)(field - r->park_field0),
                (unsigned long long)(field - r->grant_field), r->holder);
    }
    fflush(stderr);
}

/* [tick-stage2] device service hooks (boot_main.c; weak so
 * non-boot links keep the legacy free-running behaviour). */
extern int pc_virtual_service_due(void) __attribute__((weak));
extern void pc_virtual_service_if_due(void) __attribute__((weak));
extern int pc_virtual_advance_next_event(void) __attribute__((weak));

static void tok__timedwait500(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_nsec += 500000;
    if (ts.tv_nsec >= 1000000000L) {
        ts.tv_sec++;
        ts.tv_nsec -= 1000000000L;
    }
    pthread_cond_timedwait(&g_tok_cv, &g_tok_mu, &ts);
}

static void tok__timedwait_cv_ms(pthread_cond_t *cv, int ms)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += ms / 1000;
    ts.tv_nsec += (long)(ms % 1000) * 1000000L;
    if (ts.tv_nsec >= 1000000000L) {
        ts.tv_sec++;
        ts.tv_nsec -= 1000000000L;
    }
    pthread_cond_timedwait(cv, &g_tok_mu, &ts);
}

static void tok_wake_winner_locked(void)
{
    if (!pc_hle_virtual_inject_enabled()) {
        pthread_cond_broadcast(&g_tok_cv);
        return;
    }
    if (g_tok_owner)
        return;
    reg_t *w = tok_pick_locked();
    if (w && w->tok_cv_init)
        pthread_cond_signal(&w->tok_cv);
}

static void tok_wake_all_locked(void)
{
    pthread_cond_broadcast(&g_tok_cv);
    for (int i = 0; i < g_nreg; i++) {
        if (g_reg[i].tok_cv_init)
            pthread_cond_signal(&g_reg[i].tok_cv);
    }
}

/* [tick-stage2] set while this thread runs a claimant-side device
 * service pass or synchronous IO hook. Suppresses quantum/yield
 * re-arbitration re-entry into service from matched bodies the
 * pass invokes (sync_release's __osDisableInt quantum hook). */
static __thread int tok_tls_in_service;

void pc_hle_token_service_enter(void) {
    tok_tls_in_service++;
}

/* [spdmaTiming] Spin-door advancement: a guest fiber pure-spinning on
 * a device busy bit (e.g. __osSpDeviceBusy during osSpTaskLoad) never
 * parks, so the discrete-event driver never reaches quiescence and
 * virtual time freezes before the DMA due tick. Busy doors call this
 * to drive one advance step (same protocol as tok_acquire_wait). */
void pc_hle_token_spin_advance(void)
{
    if (!g_in_fiber_loop || tok_tls_in_service) {
        return;
    }
    tok_tls_in_service++;
    if (pc_virtual_advance_next_event)
        (void)pc_virtual_advance_next_event();
    tok_tls_in_service--;
}
void pc_hle_token_service_leave(void) {
    if (tok_tls_in_service > 0) {
        tok_tls_in_service--;
    }
}

/* [cpucharge] Boot-phase guest-CPU duration charge. rc bills
 * 1 tick per 2 retired guest instructions (exec_mem BLKCHG law:
 * 1 insn = 1 cycle @93.75MHz, sim tick 46.875MHz => 2 cycles/tick).
 * pc runs guest code natively, so retired-insn counts are
 * unobservable; we bill host slice cycles / K instead (K env
 * IJIM_CPUCHARGE_K, calibrated against rc milestones). Deferred:
 * accumulated at yield, flushed into the tick only at driver
 * quiescence (boot_main advance entry) — never bump tick inside a
 * fiber slice (park-stamp law, see boot_main [siTiming] incident).
 * Host cycles vary run-to-run, so charging is capped to the boot
 * phase (tick < IJIM_CPUCHARGE_CAP, default 9,000,000 ≈ field 576):
 * past the cap the timeline is exact again (loads at field 900+
 * stay byte-deterministic). IJIM_CPUCHARGE=0 disables. */
static uint64_t g_cpu_pending_ticks;
static int pc_cpucharge_on(void)
{
    /* Default OFF (measured 2026-12-15): host-cycle billing is
     * run-to-run noise (K-sweep firstnz 865-899, non-monotonic) and
     * did not move content lag or dropout windows; rc's exact
     * retired-insn billing needs deterministic block counting pc
     * does not have for natively compiled guest code. Opt-in only. */
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("IJIM_CPUCHARGE");
        v = (e && e[0] == '1') ? 1 : 0;
    }
    return v;
}
static uint64_t pc_cpucharge_k(void)
{
    static uint64_t k = 0;
    if (!k) {
        const char *e = getenv("IJIM_CPUCHARGE_K");
        uint64_t v = e ? strtoull(e, 0, 0) : 0;
        k = v ? v : 125;
    }
    return k;
}
static uint64_t pc_cpucharge_cap(void)
{
    static uint64_t c = 0;
    if (!c) {
        const char *e = getenv("IJIM_CPUCHARGE_CAP");
        c = e ? strtoull(e, 0, 0) : 9000000ull;
    }
    return c;
}
#if defined(__x86_64__) || defined(__i386__)
static inline uint64_t pc_rdtsc(void)
{
    unsigned lo, hi;
    __asm__ volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}
#else
static inline uint64_t pc_rdtsc(void) {
    return 0;
}
#endif
static void tok_cpu_begin(reg_t *self)
{
    if (pc_cpucharge_on() && g_in_fiber_loop) {
        self->cpu_t0 = pc_rdtsc();
    }
}
static void tok_cpu_end(reg_t *self)
{
    uint64_t t0 = self->cpu_t0;
    if (!t0) {
        return;
    }
    self->cpu_t0 = 0;
    if (!g_in_fiber_loop) {
        return;
    }
    if (pc_hle_virtual_tick() >= pc_cpucharge_cap()) {
        self->cpu_carry = 0;
        return;
    }
    uint64_t tot = self->cpu_carry + (pc_rdtsc() - t0);
    uint64_t k = pc_cpucharge_k();
    self->cpu_carry = tot % k;
    g_cpu_pending_ticks += tot / k;
}
void pc_hle_cpucharge_flush(void)
{
    uint64_t n = g_cpu_pending_ticks;
    g_cpu_pending_ticks = 0;
    if (n) {
        pc_hle_virtual_tick_add(n);
    }
}
/* [decompcharge] Deterministic guest-work charge accumulation
 * (asset decompress doors in pc_asset_endian.c): same deferred
 * pending counter as cpucharge, flushed at driver quiescence.
 * Charges are exact functions of guest input sizes, so the
 * timeline stays deterministic (unlike host-cycle billing). */
void pc_hle_charge_add(uint64_t ticks)
{
    if (!ticks) {
        return;
    }
    if (!pc_hle_virtual_inject_enabled()) {
        return;
    }
    g_cpu_pending_ticks += ticks;
}


void pc_hle_token_shutdown_wake(void)
{
    pthread_mutex_lock(&g_tok_mu);
    tok_wake_all_locked();
    pthread_mutex_unlock(&g_tok_mu);
}

/* Core discrete-event token acquire loop (caller MUST hold g_tok_mu).
 * In virtual mode: zero-sleep deterministic arbitration with per-thread
 * targeted wakeups (zero thundering herd) and immediate quiescence
 * fast-forward to the earliest hardware deadline. */
static int tok_acquire_locked(reg_t *self)
{
    int svc_tries = 0;
    const int virt = pc_hle_virtual_inject_enabled();
    for (;;) {
        if (self->destroyed)
            return 1;
        if (!g_tok_owner) {
            if (!tok_tls_in_service && pc_virtual_service_due &&
                pc_virtual_service_due() && svc_tries < 8) {
                svc_tries++;
                static int hold_svc = -1;
                if (hold_svc < 0) {
                    const char *e = getenv("IJIM_TOK_HOLD_SVC");
                    hold_svc = (e && e[0] == '0') ? 0 : 1;
                }
                if (!hold_svc)
                    pthread_mutex_unlock(&g_tok_mu);
                tok_tls_in_service++;
                pc_virtual_service_if_due();
                tok_tls_in_service--;
                if (!hold_svc)
                    pthread_mutex_lock(&g_tok_mu);
                continue;
            }
            reg_t *winner = tok_pick_locked();
            if (!winner) {
                /* Quiescent (all active non-idle threads parked): jump
                 * virtual clock straight to the earliest hardware deadline
                 * and fire it immediately with zero wall sleep! */
                if (virt && !tok_tls_in_service && pc_virtual_advance_next_event) {
                    tok_tls_in_service++;
                    int cont = pc_virtual_advance_next_event();
                    tok_tls_in_service--;
                    if (cont) {
                        svc_tries = 0;
                        continue;
                    }
                    /* Target VI reached or g_run==0: sleep quietly until exit. */
                    tok__timedwait_cv_ms(self->tok_cv_init ? &self->tok_cv : &g_tok_cv, 50);
                    continue;
                }
            }
            if (winner == self) {
                if (self->tok_state == 4) {
                    self->revoke_field = 0;
                }
                g_tok_owner = self;
                self->tok_state = 2;
                tok_cpu_begin(self); /* [cpucharge] slice stamp */
                self->acquire_ready = 0;
                self->posted_yielded = 0;
                self->grant_field = g_tok_field;
                if (self->park_kind == 1 && self->park_mq &&
                    (int32_t)((const volatile uint32_t *)self->park_mq)[2] > 0) {
                    mq_cons_record(self->park_mq, self, g_tok_field);
                    self->wait_mq = NULL;
                    self->wait_kind = 0;
                }
                if (virt) {
                    self->park_mq = NULL;
                    self->park_kind = 0;
                }
                *(volatile uint32_t *)(uintptr_t)0x40047a00u =
                    (uint32_t)(uintptr_t)self->thread;
                self->tr_grants++;
                if (self->tr_last_release == 1 || self->tr_last_release == 0)
                    self->tr_runlen = 1;
                else if (++self->tr_runlen > self->tr_runlen_max)
                    self->tr_runlen_max = self->tr_runlen;
                if (virt)
                    __sync_fetch_and_add((volatile uint64_t *)&g_virt_tick, 1ull);
                g_tok_switches++;
                return 0;
            }
            if (winner && virt && winner->tok_cv_init)
                pthread_cond_signal(&winner->tok_cv);
        }
        g_tok_waits++;
        svc_tries = 0;
        if (virt)
            tok__timedwait_cv_ms(self->tok_cv_init ? &self->tok_cv : &g_tok_cv, 50);
        else
            tok__timedwait500();
    }
}

static int tok_acquire_wait(reg_t *self)
{
    pthread_mutex_lock(&g_tok_mu);
    int dead = tok_acquire_locked(self);
    pthread_mutex_unlock(&g_tok_mu);
    return dead;
}

static void tok_release_locked(reg_t *self)
{
    if (g_tok_owner == self) {
        g_tok_owner = NULL;
        tok_wake_winner_locked();
    }
}

static void fiber_reap_dead_stack(void)
{
    if (g_dead_stack_base) {
        void *b = g_dead_stack_base;
        int sl = g_dead_stack_slot;
        g_dead_stack_base = NULL;
        g_dead_stack_slot = -1;
        low_stack_free(b, sl);
    }
}

/* [pcPortPerf] Single-OS-thread cooperative fiber dispatcher (zero locks,
 * zero futexes, ~4 ns per context switch). Preserves exact tok_acquire_locked
 * priority/FIFO arbitration and discrete-event service ordering. */
static void fiber_dispatch_from(reg_t *from)
{
    int svc_tries = 0;
    /* Only reap a previously retired stack when switching AWAY from a still-live
     * fiber (`from != NULL`). When `from == NULL` (self-exit / self-destroy),
     * `g_dead_stack_base` IS the stack we are currently executing on; it must be
     * reaped AFTER `pc_fiber_switch` has moved to the destination stack. */
    if (from)
        fiber_reap_dead_stack();
    if (from)
        from->saved_sr = pc_hle_status_get();
    g_tok_owner = NULL;
    for (;;) {
        if (pc_virtual_target_reached && pc_virtual_target_reached()) {
            pc_fiber_switch(from ? from->fiber_ctx : g_dead_ctx, g_sched_ctx);
            fiber_reap_dead_stack();
            return;
        }
        if (!tok_tls_in_service && pc_state_request_pending &&
            pc_state_request_pending()) {
            pc_fiber_switch(from ? from->fiber_ctx : g_dead_ctx, g_sched_ctx);
            fiber_reap_dead_stack();
            return;
        }
        if (!tok_tls_in_service && pc_virtual_service_due &&
            pc_virtual_service_due() && svc_tries < 8) {
            svc_tries++;
            tok_tls_in_service++;
            pc_virtual_service_if_due();
            tok_tls_in_service--;
            continue;
        }
        reg_t *winner = tok_pick_locked();
        if (!winner) {
            if (!tok_tls_in_service && pc_virtual_advance_next_event) {
                tok_tls_in_service++;
                int cont = pc_virtual_advance_next_event();
                tok_tls_in_service--;
                if (cont) {
                    svc_tries = 0;
                    continue;
                }
            }
            pc_fiber_switch(from ? from->fiber_ctx : g_dead_ctx, g_sched_ctx);
            fiber_reap_dead_stack();
            return;
        }
        if (winner->tok_state == 4) {
            winner->revoke_field = 0;
        }
        g_tok_owner = winner;
        winner->tok_state = 2;
        tok_cpu_begin(winner); /* [cpucharge] fiber-slice stamp */
        winner->acquire_ready = 0;
        winner->posted_yielded = 0;
        winner->grant_field = g_tok_field;
        if (winner->park_kind == 1 && winner->park_mq &&
            (int32_t)((const volatile uint32_t *)winner->park_mq)[2] > 0) {
            mq_cons_record(winner->park_mq, winner, g_tok_field);
            winner->wait_mq = NULL;
            winner->wait_kind = 0;
        }
        winner->park_mq = NULL;
        winner->park_kind = 0;
        *(volatile uint32_t *)(uintptr_t)0x40047a00u =
            (uint32_t)(uintptr_t)winner->thread;
        winner->tr_grants++;
        if (winner->tr_last_release == 1 || winner->tr_last_release == 0)
            winner->tr_runlen = 1;
        else if (++winner->tr_runlen > winner->tr_runlen_max)
            winner->tr_runlen_max = winner->tr_runlen;
        g_virt_tick++;
        g_tok_switches++;
        g_quantum_epoch++;
        if (winner == from) {
            pc_hle_status_set(winner->saved_sr);
            return;
        }
        pc_hle_set_current_thread(winner->thread);
        g_tls_self_reg = winner;
        pc_hle_status_set(winner->saved_sr);
        pc_fiber_switch(from ? from->fiber_ctx : g_dead_ctx, winner->fiber_ctx);
        fiber_reap_dead_stack();
        return;
    }
}

static void fiber_exit_self(reg_t *r)
{
    fiber_reap_dead_stack();
    r->tok_state = 0;
    r->exited = 1;
    g_live_fiber_mask &= ~(1ull << (unsigned)(r - g_reg));
    g_tok_owner = NULL;
    g_dead_stack_base = r->low_stack_base;
    g_dead_stack_slot = r->low_stack_slot;
    r->low_stack_base = NULL;
    r->low_stack_slot = -1;
    fiber_dispatch_from(NULL);
}

void pc_fiber_entry_c(reg_t *r)
{
    volatile int sp_probe = 0;
#ifdef _WIN32
    if (!g_in_fiber_loop && g_tls_win_parent_ctx) {
        uint64_t *parent = g_tls_win_parent_ctx;
        if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] guest thread start(win-pthread) %p entry=%p arg=%p sp=%p\n",
                r->thread, (void *)r->entry, r->arg, (const void *)&sp_probe);
        r->entry(r->arg);
        g_tls_win_parent_ctx = NULL;
        pc_fiber_switch(r->fiber_ctx, parent);
        return;
    }
#endif
    fiber_reap_dead_stack();
    if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] guest thread start %p entry=%p arg=%p sp=%p\n",
            r->thread, (void *)r->entry, r->arg, (const void *)&sp_probe);
    r->entry(r->arg);
    if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] guest thread exit %p entry=%p\n",
            r->thread, (void *)r->entry);
    fiber_exit_self(r);
}

void pc_hle_fiber_run(void)
{
    g_in_fiber_loop = 1;
    /* Pick initial READY fiber and switch from g_sched_ctx into guest world. */
    int svc_tries = 0;
    for (;;) {
        if (pc_virtual_target_reached && pc_virtual_target_reached())
            break;
        if (pc_virtual_service_due && pc_virtual_service_due() && svc_tries < 8) {
            svc_tries++;
            tok_tls_in_service++;
            pc_virtual_service_if_due();
            tok_tls_in_service--;
            continue;
        }
        reg_t *winner = tok_pick_locked();
        if (!winner) {
            if (pc_virtual_advance_next_event) {
                tok_tls_in_service++;
                int cont = pc_virtual_advance_next_event();
                tok_tls_in_service--;
                if (cont) {
                    svc_tries = 0;
                    continue;
                }
            }
            break;
        }
        if (winner->tok_state == 4) {
            winner->revoke_field = 0;
        }
        g_tok_owner = winner;
        winner->tok_state = 2;
        tok_cpu_begin(winner); /* [cpucharge] fiber-slice stamp */
        winner->acquire_ready = 0;
        winner->posted_yielded = 0;
        winner->grant_field = g_tok_field;
        if (winner->park_kind == 1 && winner->park_mq &&
            (int32_t)((const volatile uint32_t *)winner->park_mq)[2] > 0) {
            mq_cons_record(winner->park_mq, winner, g_tok_field);
            winner->wait_mq = NULL;
            winner->wait_kind = 0;
        }
        winner->park_mq = NULL;
        winner->park_kind = 0;
        *(volatile uint32_t *)(uintptr_t)0x40047a00u =
            (uint32_t)(uintptr_t)winner->thread;
        winner->tr_grants++;
        if (winner->tr_last_release == 1 || winner->tr_last_release == 0)
            winner->tr_runlen = 1;
        else if (++winner->tr_runlen > winner->tr_runlen_max)
            winner->tr_runlen_max = winner->tr_runlen;
        g_virt_tick++;
        g_tok_switches++;
        g_quantum_epoch++;
        pc_hle_set_current_thread(winner->thread);
        g_tls_self_reg = winner;
        pc_hle_status_set(winner->saved_sr);
        pc_fiber_switch(g_sched_ctx, winner->fiber_ctx);
        if (pc_state_request_pending && pc_state_request_pending()) {
            fiber_reap_dead_stack();
            g_tok_owner = NULL;
            g_tls_self_reg = NULL;
            pc_hle_set_current_thread(NULL);
            if (pc_state_service_pending)
                pc_state_service_pending();
            svc_tries = 0;
            continue;
        }
        break; /* returned here when target VI reached or !g_run */
    }
    fiber_reap_dead_stack();
    g_tok_owner = NULL;
    g_tls_self_reg = NULL;
    pc_hle_set_current_thread(NULL);
    g_in_fiber_loop = 0;
}

/* Release the token (if held) and re-acquire as READY (yield). */
static void tok_yield_point(reg_t *self)
{
    if (tok_tls_in_service)
        return; /* mid-service: outer pass completes; no re-arbitration */
    tok_cpu_end(self); /* [cpucharge] bill slice host cycles */
    if (g_in_fiber_loop) {
        self->tok_state = 1;
        self->ready_seq = ++g_ready_seq_ctr;
        self->park_mq = NULL;
        self->park_kind = 0;
        self->wait_mq = NULL;
        self->wait_kind = 0;
        self->tr_yields++;
        if (!self->tr_last_release || self->tr_last_release == 1)
            self->tr_last_release = 2;
        fiber_dispatch_from(self);
        return;
    }
    pthread_mutex_lock(&g_tok_mu);
    self->tok_state = 1;
    self->ready_seq = ++g_ready_seq_ctr;
    self->park_mq = NULL;
    self->park_kind = 0;
    self->wait_mq = NULL;
    self->wait_kind = 0;
    self->tr_yields++;
    if (!self->tr_last_release || self->tr_last_release == 1)
        self->tr_last_release = 2;
    tok_release_locked(self);
    int dead = tok_acquire_locked(self);
    pthread_mutex_unlock(&g_tok_mu);
    if (dead)
        pc_hle_pthread_exit();
}

/* Cooperative wait step for bare-flag hardware-wait spin loops
 * (hwFrameDone / hwFreeVoiceTable): yields to any runnable active thread;
 * if no other active thread is runnable, advances virtual time directly
 * to the next scheduled hardware event (AI / SP / VI) instead of burning
 * 15,625 empty yields per field. */
void pc_hle_token_yield_for_event(void)
{
    if (!pc_hle_token_enabled()) {
        sched_yield();
        return;
    }
    reg_t *self = tok_self_reg();
    if (!self) {
        sched_yield();
        return;
    }
    if (self->destroyed) {
        if (g_in_fiber_loop) {
            fiber_exit_self(self);
            return;
        }
        pthread_mutex_lock(&g_tok_mu);
        tok_release_locked(self);
        pthread_mutex_unlock(&g_tok_mu);
        pc_hle_pthread_exit();
    }
    if (g_in_fiber_loop) {
        if (tok_tls_in_service)
            return;
        self->tok_state = 1;
        self->ready_seq = ++g_ready_seq_ctr;
        self->park_mq = NULL;
        self->park_kind = 0;
        self->wait_mq = NULL;
        self->wait_kind = 0;
        self->tr_yields++;
        reg_t *other = tok_pick_locked_ex(self);
        if ((!other || other->pri < self->pri) && pc_virtual_advance_next_event) {
            g_tok_owner = NULL;
            tok_tls_in_service++;
            pc_virtual_advance_next_event();
            tok_tls_in_service--;
        }
        fiber_dispatch_from(self);
        return;
    }
    if (!pc_hle_virtual_inject_enabled() || tok_tls_in_service) {
        tok_yield_point(self);
        return;
    }
    pthread_mutex_lock(&g_tok_mu);
    self->tok_state = 1;
    self->ready_seq = ++g_ready_seq_ctr;
    self->park_mq = NULL;
    self->park_kind = 0;
    self->wait_mq = NULL;
    self->wait_kind = 0;
    self->tr_yields++;
    tok_release_locked(self);
    {
        reg_t *other = tok_pick_locked_ex(self);
        if ((!other || other->pri < self->pri) && pc_virtual_advance_next_event) {
            tok_tls_in_service++;
            pc_virtual_advance_next_event();
            tok_tls_in_service--;
        }
    }
    int dead = tok_acquire_locked(self);
    pthread_mutex_unlock(&g_tok_mu);
    if (dead)
        pc_hle_pthread_exit();
}

/* Message-queue wakeup hook (pc_hle_os.c, called with pc_queue_depth==0):
 * wakes any parked waiter immediately (~1 us vs 500 us timedwait) and
 * enforces exact libultra preemption when a higher-priority waiter wakes. */
void pc_hle_token_on_mesg_posted(void *mq, int is_send)
{
    if (!mq || !pc_hle_token_enabled())
        return;
    reg_t *self = tok_self_reg();
    int want_kind = is_send ? 1 : 2;
    int any_waiter = 0;
    int max_pri = -1;
    if (g_in_fiber_loop) {
        if (is_send)
            g_quantum_epoch++;
        uint64_t m = g_live_fiber_mask;
        while (m) {
            int i = __builtin_ctzll(m);
            m &= m - 1;
            reg_t *r = &g_reg[i];
            if (r->tok_state == 3 && r->park_mq == mq && r->park_kind == want_kind) {
                any_waiter = 1;
                if (r->pri > max_pri)
                    max_pri = r->pri;
            }
        }
        if (any_waiter && self)
            self->noblock_misses = 0;
        if (any_waiter && !tok_tls_in_service && self && g_tok_owner == self &&
            max_pri > self->pri)
            tok_yield_point(self);
        return;
    }
    if (self)
        self->noblock_misses = 0;
    pthread_mutex_lock(&g_tok_mu);
    for (int i = 0; i < g_nreg; i++) {
        reg_t *r = &g_reg[i];
        if (r->destroyed || r->exited || !r->spawned)
            continue;
        if (r->tok_state == 3 && r->park_mq == mq && r->park_kind == want_kind) {
            any_waiter = 1;
            if (r->pri > max_pri)
                max_pri = r->pri;
        }
    }
    if (any_waiter)
        tok_wake_winner_locked();
    int do_preempt = any_waiter && pc_hle_virtual_inject_enabled() &&
                     !tok_tls_in_service && self && g_tok_owner == self &&
                     max_pri > self->pri;
    pthread_mutex_unlock(&g_tok_mu);
    if (do_preempt)
        tok_yield_point(self);
}

/* Non-blocking osRecvMesg(..., OS_MESG_NOBLOCK) empty-queue poll hook:
 * prevents low-priority non-blocking polling workers (e.g. title_tile_streamer
 * polling tile_stream_obj when ctx==0) from spinning with virtual tick frozen. */
void pc_hle_token_on_noblock_miss(void)
{
    if (!pc_hle_virtual_inject_enabled() || tok_tls_in_service)
        return;
    reg_t *self = tok_self_reg();
    if (!self)
        return;
    if (self->destroyed) {
        if (g_in_fiber_loop) {
            fiber_exit_self(self);
            return;
        }
        pthread_mutex_lock(&g_tok_mu);
        tok_release_locked(self);
        pthread_mutex_unlock(&g_tok_mu);
        pc_hle_pthread_exit();
    }
    if (g_in_fiber_loop) {
        g_virt_tick += 8ull;
        if (++self->noblock_misses >= 4 ||
            (pc_virtual_service_due && pc_virtual_service_due())) {
            self->noblock_misses = 0;
            pc_hle_token_yield_for_event();
        }
        return;
    }
    __sync_fetch_and_add((volatile uint64_t *)&g_virt_tick, 8ull);
    if (++self->noblock_misses >= 4 ||
        (pc_virtual_service_due && pc_virtual_service_due())) {
        self->noblock_misses = 0;
        pc_hle_token_yield_for_event();
    }
}

/* Cooperative host replacement for intentional `for(;;){}` / `loop: goto loop;`
 * idle-until-destroyed epilogues (F5_IDLE_FOREVER in types.h). Releases the
 * execution token immediately, fast-forwards quiescence if needed, and exits
 * cleanly the microsecond os_destroy_thread marks the thread destroyed. */
int pc_hle_self_destroyed(void);
void pc_hle_idle_forever(void)
{
    if (!pc_hle_token_enabled()) {
        while (!pc_hle_self_destroyed())
            usleep(500);
        pc_hle_pthread_exit();
    }
    reg_t *self = tok_self_reg();
    if (!self) {
        for (;;)
            usleep(50000);
    }
    if (g_in_fiber_loop) {
        self->tok_state = 3;
        self->park_mq = NULL;
        self->park_kind = 3;
        self->wait_mq = NULL;
        self->wait_kind = 0;
        self->tr_last_release = 1;
        fiber_dispatch_from(self);
        return;
    }
    pthread_mutex_lock(&g_tok_mu);
    self->tok_state = 3;
    self->park_mq = NULL;
    self->park_kind = 3;
    self->wait_mq = NULL;
    self->wait_kind = 0;
    self->tr_last_release = 1;
    tok_release_locked(self);
    while (!self->destroyed) {
        if (!g_tok_owner && tok_pick_locked() == NULL &&
            pc_hle_virtual_inject_enabled() && !tok_tls_in_service &&
            pc_virtual_advance_next_event) {
            tok_tls_in_service++;
            int cont = pc_virtual_advance_next_event();
            tok_tls_in_service--;
            tok_wake_winner_locked();
            if (cont)
                continue;
        }
        tok__timedwait_cv_ms(self->tok_cv_init ? &self->tok_cv : &g_tok_cv, 50);
    }
    pthread_mutex_unlock(&g_tok_mu);
    pc_hle_pthread_exit();
}

/* Coarse safety quantum: if a VI field boundary passed since the
 * grant, yield once (gated by caller on queue-depth==0 so the token
 * is never dropped under pc_queue_lock). No-op for non-guest
 * callers (poller/door/main-census threads have no TLS reg). */
void pc_hle_token_maybe_quantum(void)
{
    reg_t *self;
    if (g_in_fiber_loop) {
        if (tok_tls_in_service)
            return;
        self = g_tok_owner;
        if (!self)
            return;
        if (g_quantum_clean_epoch == g_quantum_epoch &&
            g_tok_field == self->grant_field)
            return;
        if (g_quantum_clean_epoch != g_quantum_epoch) {
            uint64_t m = g_live_fiber_mask;
            while (m) {
                int i = __builtin_ctzll(m);
                m &= m - 1;
                reg_t *r = &g_reg[i];
                if (r == self || r->tok_state != 3 || r->park_kind != 1 ||
                    r->pri < self->pri)
                    continue;
                if (tok_ready(r)) {
                    self->tr_quantum_yields++;
                    self->tr_last_release = 3;
                    g_tok_quantum++;
                    tok_yield_point(self);
                    return;
                }
            }
            g_quantum_clean_epoch = g_quantum_epoch;
        }
        if (g_tok_field == self->grant_field)
            return;
        reg_t *other = tok_pick_locked_ex(self);
        if (!other || other->pri < self->pri) {
            self->grant_field = g_tok_field;
            return;
        }
        self->tr_quantum_yields++;
        self->tr_last_release = 3;
        g_tok_quantum++;
        tok_yield_point(self);
        return;
    }
    if (!pc_hle_token_enabled())
        return;
    self = tok_self_reg();
    if (!self)
        return;
    pthread_mutex_lock(&g_tok_mu);
    if (g_tok_owner != self) {
        /* Revoked while spinning (lease expiry, on_vi_field): this
         * thread is executing tokenless; re-arbitrate properly
         * before proceeding (depth-0 callers only, so waiting here
         * cannot strand pc_queue_lock). */
        { /* [tickBurst] tokenless-span census (IJIM_TOKLESS_TRACE=1) */
            static int tl_tr = -1;
            if (tl_tr < 0) {
                const char *e = getenv("IJIM_TOKLESS_TRACE");
                tl_tr = (e && e[0] == '1') ? 1 : 0;
            }
            if (tl_tr && self->tok_state == 4 && !self->revoke_traced) {
                self->revoke_traced = 1;
                fprintf(stderr, "[tokless] CHOKEPOINT seq=%u pri=%d field=%llu tick=%llu revoke_field=%llu span_fields=%llu switches_since=%lu traced=%d\n",
                        self->seq, self->pri,
                        (unsigned long long)g_tok_field,
                        (unsigned long long)pc_hle_virtual_tick(),
                        (unsigned long long)self->revoke_field,
                        (unsigned long long)(g_tok_field - self->revoke_field),
                        g_tok_switches - self->revoke_switches,
                        self->revoke_traced);
            }
        }
        pthread_mutex_unlock(&g_tok_mu);
        tok_yield_point(self);
        return;
    }
    /* [tickDefault (d)] posted-waiter quantum (virtual only): this
     * chokepoint (queue-lock/disable entry) is exactly where a
     * holder re-acquires a mutex it just released within one slice
     * (mixer critsec cycle, joybus daemon pad-token cycle) without
     * any intervening park. If a posted waiter (condition holds on
     * its parked queue) exists, yield HERE so the pick can grant
     * the waiter before the holder consumes the post. Field-based
     * quantum alone never fires inside such a slice (tick/field
     * frozen while the holder runs) — gdb-proven mixer steal. */
    if (pc_hle_virtual_inject_enabled()) {
        int posted = 0;
        for (int i = 0; i < g_nreg; i++) {
            reg_t *r = &g_reg[i];
            if (r == self || r->tok_state != 3 || r->park_kind != 1 ||
                r->pri < self->pri)
                continue;
            if (tok_ready(r)) {
                posted = 1;
                break;
            }
        }
        /* [tickClaim] IJIM_AI_SLICE_TOKHOLD=1 experiment: daemon slice
         * runs token-held — quantum yields (posted-waiter here, field
         * arm below) suppressed while ai_slice open, so the slice is
         * guest-atomic (owner stays daemon; parks still park/release).
         * Revoked-owner re-arbitration above is NOT suppressed. */
        static int tokhold = -1;
        if (tokhold < 0) {
            const char *e = getenv("IJIM_AI_SLICE_TOKHOLD");
            tokhold = (e && e[0] == '1') ? 1 : 0;
        }
        if (posted && !(tokhold && self->ai_slice)) {
            self->tr_quantum_yields++;
            self->tr_last_release = 3;
            pthread_mutex_unlock(&g_tok_mu);
            g_tok_quantum++;
            tok_yield_point(self);
            return;
        }
        if (tokhold && self->ai_slice && posted) {
            pthread_mutex_unlock(&g_tok_mu);
            return;
        }
    }
    if (g_tok_field == self->grant_field) {
        pthread_mutex_unlock(&g_tok_mu);
        return;
    }
    if (pc_hle_virtual_inject_enabled()) {
        reg_t *other = tok_pick_locked_ex(self);
        if (!other || other->pri < self->pri) {
            self->grant_field = g_tok_field;
            pthread_mutex_unlock(&g_tok_mu);
            return;
        }
    }
    { /* [tickClaim] tokhold field arm (see posted arm above) */
        static int tokhold2 = -1;
        if (tokhold2 < 0) {
            const char *e = getenv("IJIM_AI_SLICE_TOKHOLD");
            tokhold2 = (e && e[0] == '1') ? 1 : 0;
        }
        if (tokhold2 && self->ai_slice) {
            pthread_mutex_unlock(&g_tok_mu);
            return;
        }
    }
    self->tr_quantum_yields++;
    self->tr_last_release = 3;
    pthread_mutex_unlock(&g_tok_mu);
    g_tok_quantum++;
    tok_yield_point(self);
}

/* [tickWatch] episode-count lease watchdog (virtual mode default;
 * IJIM_REVOKE_MODE=field restores per-VI-pass sampling above).
 * Anatomy (tickEpisode logs, rev64 legs): the field-sampled watchdog
 * samples g_tok_owner at every VI boundary inside poller_service_pass,
 * which runs from BOTH samplers: the driver force pass
 * (pc_virtual_service_if_due after a stagnation/quiescence force,
 * owner = frozen spinner seq9) and claimant passes (tok_acquire_wait
 * -> pc_virtual_service_if_due before a grant, owner = outgoing owner
 * or NULL mid-handover). A claimant pass crossing the boundary resets
 * the unchanged-owner streak (wd_since=f); whether one lands inside a
 * given field window is host-scheduling. In the vi4200 burst (new
 * threads 18->21, grant-flow heavy) the streak therefore reaches 64
 * driver samples in some legs (revokes @field4064/4128, ai 3634) and
 * not others (@4037/4101/4165, ai 3616; none until 4231, ai 3718/3726):
 * +-90 ai slip is exactly episode counted differently per leg.
 * Fix: single sampler. The boot_main driver calls
 * pc_hle_token_watchdog_at_force() at each force point (before the
 * tick snap + service, while the spinner owner is still frozen and
 * cannot have consumed the completion the force is about to fire);
 * the streak counts consecutive force samples naming the same owner
 * and revokes at IJIM_REVOKE_EPISODES (default 64, virtual only).
 * Claimant VI passes no longer touch the streak. Force counts per
 * seq9 episode are guest-determined (1/episode steady state, measured
 * tickStag), so the count is a pure function of virtual events. */
/* watchdog mode: 0=field (per-VI-pass sampling, legacy), 1=episode
 * (force-time sampling), 2=fieldnull (field sampling, NULL-tolerant
 * streak: claimant mid-handover NULL samples do not reset). */
int pc_hle_token_watchdog_episode_mode(void)
{
    static int ep_mode = -1;
    if (ep_mode < 0) {
        const char *e = getenv("IJIM_REVOKE_MODE");
        ep_mode = (e && strcmp(e, "episode") == 0) ? 1
                  : (e && strcmp(e, "fieldnull") == 0) ? 2
                  : (e && strcmp(e, "driverpass") == 0) ? 3
                  : (e && strcmp(e, "field") == 0) ? 0 : 4;
        if (!pc_hle_virtual_inject_enabled())
            ep_mode = 0; /* legacy/token-only path keeps field sampling */
    }
    return ep_mode;
}

static unsigned wd_episode_threshold(void)
{
    static unsigned thr;
    if (!thr) {
        const char *e = getenv("IJIM_REVOKE_EPISODES");
        if (!e) {
            e = getenv("IJIM_REVOKE_FIELDS");
        }
        long v = e ? atol(e) : 0;
        thr = v > 0 ? (unsigned)v : 64u;
    }
    return thr;
}

void pc_hle_token_watchdog_at_force(void)
{
    static reg_t *wd_ep_owner;
    static unsigned wd_ep_streak;
    if (!pc_hle_token_enabled() || pc_hle_token_watchdog_episode_mode() != 1)
        return;
    pthread_mutex_lock(&g_tok_mu);
    reg_t *o = g_tok_owner;
    uint64_t f = g_tok_field;
    pthread_mutex_unlock(&g_tok_mu);
    if (!o || o != wd_ep_owner) {
        wd_ep_owner = o;
        wd_ep_streak = o ? 1u : 0u;
        return;
    }
    /* Same owner at consecutive force points: count this episode.
     * IJIM_REVOKE_EXEMPT_PRI parity with the field watchdog (env-off
     * rejected experiment; default 0 = no exemption). */
    {
        static int revoke_exempt_pri = -1;
        if (revoke_exempt_pri < 0) {
            const char *e = getenv("IJIM_REVOKE_EXEMPT_PRI");
            revoke_exempt_pri = (e && pc_hle_virtual_inject_enabled()) ? atoi(e) : 0;
        }
        if (revoke_exempt_pri > 0 && o->pri >= revoke_exempt_pri &&
            !o->destroyed)
            return; /* exempt: do not count this episode */
    }
    if (++wd_ep_streak < wd_episode_threshold())
        return;
    pthread_mutex_lock(&g_tok_mu);
    if (g_tok_owner == o && tok_pick_locked() != NULL) {
        unsigned n = wd_ep_streak;
        g_tok_owner = NULL;
        o->tr_last_release = 4;
        o->tok_state = 4; /* REVOKED (same action as field watchdog) */
        o->revoke_field = g_tok_field;
        o->revoke_switches = g_tok_switches;
        o->revoke_traced = 0; /* [tickBurst] */
        g_tok_revoke++;
        tok_wake_winner_locked();
        fprintf(stderr, "[tick-token] LEASE REVOKED (episode) from %p "
                        "pri=%d seq=%u after %u force-episodes (pure "
                        "spin; re-acquires at next chokepoint) "
                        "field=%llu tick=%llu frac=%llu\n",
                o->thread, o->pri, o->seq, n,
                (unsigned long long)f,
                (unsigned long long)pc_hle_virtual_tick(),
                (unsigned long long)(pc_hle_virtual_tick() %
                    pc_hle_ticks_per_field()));
        wd_ep_streak = 0;
    }
    pthread_mutex_unlock(&g_tok_mu);
}

/* VI field advance (device poller post, boot_main.c). Broadcasts so
 * token waiters re-evaluate promptly; the 2-field valve in tok_park
 * is what consumes this on the waiter side. */
void pc_hle_token_on_vi_field(int driver_pass)
{
    if (g_in_fiber_loop) {
        g_tok_field++;
        if ((g_tok_field % 600u) == 0) {
            fprintf(stderr,
                    "[tick-token] field=%llu switches=%lu parks=%lu "
                    "quantum=%lu valve=%lu revoke=%lu waits=%lu\n",
                    (unsigned long long)g_tok_field, g_tok_switches,
                    g_tok_parks, g_tok_quantum, g_tok_valve, g_tok_revoke,
                    g_tok_waits);
        }
        return;
    }
    static reg_t *wd_owner;
    static uint64_t wd_since;
    static unsigned wd_fn_count; /* [tickWatch] fieldnull streak */
    static reg_t *wd_df_owner;   /* [tickWatch] driverfield streak */
    static uint64_t wd_df_since;
    if (!pc_hle_token_enabled())
        return;
    pthread_mutex_lock(&g_tok_mu);
    g_tok_field++;
    tok_wake_winner_locked();
    uint64_t f = g_tok_field;
    reg_t *o = g_tok_owner;
    pthread_mutex_unlock(&g_tok_mu);
    /* Slow-holder watchdog + lease revocation: a pure guest spin
     * that never reaches a chokepoint (measured: the boot-gate
     * thread spins forever after its one-shot work — baseline B30
     * zombie, destroy timedjoin rc110) would hold a purely
     * cooperative token forever. Retail preempts such spinners via
     * the timer interrupt. Stage-1 equivalent: if the sampled owner
     * is unchanged for >=8 fields AND another thread is pickable,
     * revoke the lease (owner=NULL, state=READY, broadcast). The
     * spinner keeps executing tokenless (bounded duplicate
     * execution, the spinner's host core stays busy exactly like
     * the baseline zombie) until its next chokepoint, where
     * maybe_quantum/park/yield re-arbitrate. Revocation never
     * fires when nobody else is pickable. */
    /* [tickEpisode] IJIM_REVOKE_FIELDS=N (virtual mode only): lease
     * revocation threshold experiment. Measured this lane: under the
     * snap force the driver samples seq9 (ai_done pure spin) as
     * unchanged owner at 8+ consecutive VI passes -> 407 revocations
     * by vi3800, each opening a host-parallel tokenless-execution
     * window for ai_done racing the token owner's slice (episode
     * slip source #1 under snap). Default 8 = legacy behavior. */
    static unsigned revoke_thr;
    if (!revoke_thr) {
        const char *e = getenv("IJIM_REVOKE_FIELDS");
        long v = (e && pc_hle_virtual_inject_enabled()) ? atol(e) : 0;
        /* [tickEpisode] virtual-mode default 8 -> 64 (landed
         * virtual-internal, env-overridable; legacy/token-only path
         * keeps 8 so stage-1 behavior is bit-identical): measured
         * stub crosses 3/3 (base snap wedges 1/3), +-0 guest counters
         * through vi4000 (base +-47/97/48 @vi3800), offline crosses
         * 1249 submits 0 DETECT. Residual: +-90 ai slip @vi4200 burst
         * window when seq9 sampling races to 64 consecutive driver
         * samples. Global virtual-default flip NOT landed (virtual
         * injection stays opt-in). See TICK EPISODE FINDINGS. */
        revoke_thr = v > 0 ? (unsigned)v
                           : (pc_hle_virtual_inject_enabled() ? 64u : 8u);
    }
    /* [tickEpisode] IJIM_REVOKE_EXEMPT_PRI=N (virtual mode): never
     * revoke owners with pri >= N (unless destroyed). Rationale
     * (measured): ai_done pri122 pure-spins on a device-service flag;
     * the boot_main driver force supplies that service within one
     * episode, so revocation never helps progress — it only opens a
     * host-parallel tokenless-execution window racing the new
     * owner's slice (rev64 legs: the one leg with extra seq9 revokes
     * in the vi4200 burst window is the +-90 ai outlier; legs
     * without them agree to +-8). Low-pri guest-flag spinners
     * (engine pri10 waiting ai_done) still revoke normally.
     * [tickEpisode verdict] REJECTED as designed (measured: exempt
     * pri>=120 froze boot at 0 submits — seq3/pri127 zombie spin is
     * guest-wait, not device-wait; pri alone cannot discriminate).
     * Env-off experiment only; do not default. */
    static int revoke_exempt_pri = -1;
    if (revoke_exempt_pri < 0) {
        const char *e = getenv("IJIM_REVOKE_EXEMPT_PRI");
        revoke_exempt_pri = (e && pc_hle_virtual_inject_enabled()) ? atoi(e) : 0;
    }
    if (o && revoke_exempt_pri > 0 && o->pri >= revoke_exempt_pri &&
        !o->destroyed) {
        wd_since = f; /* exempt: restart the unchanged-owner clock */
        wd_fn_count = 0;
    }
    /* [tickWatch] fieldnull (mode 2): streak counts boundary samples
     * naming the same non-NULL owner; NULL samples (claimant
     * mid-handover at a boundary-crossing claimant pass) neither count
     * nor reset — only a different non-NULL owner resets. Revoke when
     * the count hits a multiple of revoke_thr, rechecked under lock.
     * This removes the claimant-NULL-reset arm of the two-sampler race
     * while keeping sampling at the (virtual-deterministic) boundary. */
    if (pc_hle_token_watchdog_episode_mode() == 4) {
        /* [tickWatch] driverfield (mode 4): streak state (owner +
         * start field) is updated ONLY on driver-pass samples, but
         * revocation fires at the exact deadline FIELD (start+thr) on
         * whichever pass crosses it (every boundary is crossed exactly
         * once, f sequential), rechecking ownership under the token
         * lock. Measured precursor (mode 3, driverpass): revoke fields
         * drifted +-4 (4088 vs 4092) because driver-crossed counts to
         * 64 vary in grant-flow; their ai spread was already +-8 (vs
         * episode +-122, field +-90). Mode 4 makes the firing field a
         * pure function of the streak-start field. */
        /* [tickForce] IJIM_REVOKE_GRANTGATE=1: driverfield revoke only
         * fires if the streak owner made ZERO grants since streak
         * start (never reached a chokepoint = genuine zombie spinner
         * that device-service forces cannot satisfy). Cooperative
         * device spinners (seq9 ai_done: ~1959 grants/field of episode
         * work between spin waits; engine seq11) reach chokepoints
         * every field, so their streak restarts instead of revoking:
         * no host-parallel tokenless execution window ever opens for
         * them. Revoke incidence becomes a pure function of the
         * owner's grant count (virtual state), not wall sampling.
         * Baseline legs tr_a/tr_b (gate off): first kind-divergence
         * field 3983 (S-force vs G-claimant flip) with revokes
         * identical across legs — tokenless windows are the remaining
         * host-parallel execution source. Env-off = pre-fix A/B. */
        static int df_grantgate = -1;
        static uint64_t wd_df_grants;
        if (df_grantgate < 0) {
            const char *e = getenv("IJIM_REVOKE_GRANTGATE");
            df_grantgate = (e && e[0] == '0') ? 0 : 1; /* default ON in driverfield */
        }
        if (driver_pass && o != wd_df_owner) {
            wd_df_owner = o;
            wd_df_since = f;
            if (o) {
                pthread_mutex_lock(&g_tok_mu);
                wd_df_grants = o->tr_grants;
                pthread_mutex_unlock(&g_tok_mu);
            } else
                wd_df_grants = 0;
        }
        if (wd_df_owner && f - wd_df_since >= revoke_thr) {
            reg_t *o4 = wd_df_owner;
            pthread_mutex_lock(&g_tok_mu);
            if (df_grantgate && g_tok_owner == o4 &&
                o4->tr_grants != wd_df_grants) {
                /* Cooperative owner: reached chokepoints (claimed
                 * grants) since streak start. Restart streak. */
                wd_df_since = f;
                wd_df_grants = o4->tr_grants;
            } else if (g_tok_owner == o4 && tok_pick_locked() != NULL) {
                g_tok_owner = NULL;
                o4->tr_last_release = 4;
                o4->tok_state = 4;
                o4->revoke_field = f;
                o4->revoke_switches = g_tok_switches;
                o4->revoke_traced = 0; /* [tickBurst] */
                g_tok_revoke++;
                tok_wake_winner_locked();
                fprintf(stderr, "[tick-token] LEASE REVOKED (driverfield) "
                                "from %p pri=%d seq=%u after %llu fields "
                                "(pure spin; re-acquires at next chokepoint) "
                                "field=%llu tick=%llu frac=%llu\n",
                        o4->thread, o4->pri, o4->seq,
                        (unsigned long long)(f - wd_df_since),
                        (unsigned long long)f,
                        (unsigned long long)pc_hle_virtual_tick(),
                        (unsigned long long)(pc_hle_virtual_tick() %
                            pc_hle_ticks_per_field()));
                wd_df_owner = NULL;
                wd_df_since = f;
            }
            pthread_mutex_unlock(&g_tok_mu);
        }
    }
    else if (pc_hle_token_watchdog_episode_mode() == 3 && !driver_pass) {
        /* [tickWatch] driverpass (mode 3): claimant-side boundary
         * crossings do not sample at all (single defined pass class);
         * the streak persists across grant-flow fields. */
    }
    else if (pc_hle_token_watchdog_episode_mode() >= 2) {
        if (o && o != wd_owner) {
            wd_owner = o;
            wd_since = f;
            wd_fn_count = 1;
        }
        else if (o) wd_fn_count++;
        if (o && wd_fn_count >= revoke_thr &&
            (wd_fn_count % revoke_thr) == 0) {
            pthread_mutex_lock(&g_tok_mu);
            if (g_tok_owner == o && tok_pick_locked() != NULL) {
                g_tok_owner = NULL;
                o->tr_last_release = 4;
                o->tok_state = 4;
                g_tok_revoke++;
                tok_wake_winner_locked();
                fprintf(stderr, "[tick-token] LEASE REVOKED (fieldnull) "
                                "from %p pri=%d seq=%u after %u owner-samples "
                                "(pure spin; re-acquires at next chokepoint) "
                                "field=%llu tick=%llu frac=%llu\n",
                        o->thread, o->pri, o->seq, wd_fn_count,
                        (unsigned long long)f,
                        (unsigned long long)pc_hle_virtual_tick(),
                        (unsigned long long)(pc_hle_virtual_tick() %
                            pc_hle_ticks_per_field()));
                wd_since = f;
                wd_fn_count = 0;
            }
            pthread_mutex_unlock(&g_tok_mu);
        }
    }
    else if (o != wd_owner) {
        wd_owner = o;
        wd_since = f;
    }
    else if (o && !pc_hle_token_watchdog_episode_mode() &&
             f - wd_since >= revoke_thr &&
             ((f - wd_since) % revoke_thr) == 0) {
        pthread_mutex_lock(&g_tok_mu);
        if (g_tok_owner == o && g_tok_field - wd_since >= revoke_thr &&
            tok_pick_locked() != NULL) {
            g_tok_owner = NULL;
            o->tr_last_release = 4;
            o->tok_state = 4; /* REVOKED: NOT pickable until the spinner
                                 * re-arbitrates at a chokepoint (else
                                 * pick keeps returning the absent
                                 * spinner and nobody can claim) */
            o->revoke_field = g_tok_field;
            o->revoke_switches = g_tok_switches;
            o->revoke_traced = 0; /* [tickBurst] */
            g_tok_revoke++;
            tok_wake_winner_locked();
            fprintf(stderr, "[tick-token] LEASE REVOKED from %p pri=%d "
                            "seq=%u after %llu fields (pure spin; "
                            "re-acquires at next chokepoint) field=%llu tick=%llu frac=%llu\n",
                    o->thread, o->pri, o->seq,
                    (unsigned long long)(g_tok_field - wd_since),
                    (unsigned long long)g_tok_field,
                    (unsigned long long)pc_hle_virtual_tick(),
                    (unsigned long long)(pc_hle_virtual_tick() %
                        pc_hle_ticks_per_field()));
            wd_since = g_tok_field;
        }
        pthread_mutex_unlock(&g_tok_mu);
    }
    if (o && f - wd_since >= 300 && ((f - wd_since) % 300u) == 0)
        fprintf(stderr, "[tick-token] SLOW HOLDER %p pri=%d state=%d seq=%u "
                        "for %llu fields (pure spin? no chokepoint hit)\n",
                o->thread, o->pri, (int)o->tok_state, o->seq,
                (unsigned long long)(f - wd_since));
    if (tok_trace_enabled() && (f % 200u) == 0)
        tok_trace_dump("periodic", f);
    if ((f % 600u) == 0)
        fprintf(stderr, "[tick-token] field=%llu switches=%lu parks=%lu "
                        "quantum=%lu valve=%lu revoke=%lu waits=%lu\n",
                (unsigned long long)f, g_tok_switches, g_tok_parks,
                g_tok_quantum, g_tok_valve, g_tok_revoke, g_tok_waits);
}

/* Mesg-park token pass, called from os_thread_suspend_park with
 * pc_queue_lock dropped (T101). Derives the queue from the
 * __osEnqueueAndYield argument: &mq->mtqueue (recv, arg==base) or
 * &mq->fullqueue (send, arg==base+4); both-sane prefers recv.
 * Returns 1 iff destroyed while parked (caller pthread_exits). */
int pc_hle_token_park(void *queue_head)
{
    reg_t *self = tok_self_reg();
    const volatile uint32_t *mq = NULL;
    int kind = 0;
    if (!pc_hle_token_enabled() || !self)
        return 0;
    if (queue_head) {
        const volatile uint32_t *as_recv =
            (const volatile uint32_t *)queue_head;
        const volatile uint32_t *as_send = as_recv - 1;
        int sr = tok_mq_sane(as_recv);
        int ss = tok_mq_sane(as_send);
        if (sr) {
            mq = as_recv;
            kind = 1;
        }
        else if (ss) {
            mq = as_send;
            kind = 2;
        }
    }
    /* [tickKick] IJIM_AIKICK_TRACE: AI-daemon slice end (AI_LEN already
     * written by ai_dma_start_if_idle before this recv park). */
    {
        static int ak_trp = -1;
        if (ak_trp < 0) {
            const char *e = getenv("IJIM_AIKICK_TRACE");
            ak_trp = (e && e[0] == '1');
        }
        if (ak_trp && mq && kind == 1) {
            uint32_t aiq = *(const volatile uint32_t *)(uintptr_t)0x4006ace0u;
            uint32_t ail = *(const volatile uint32_t *)(uintptr_t)0xa4500004u;
            if (aiq && (uint32_t)(uintptr_t)mq == aiq)
                fprintf(stderr, "[aikick] DAEMON-PARK seq=%u pri=%d tick=%llu field=%llu ai_len=%08x wall=%llu slice_wall=%llu slice_tick0=%llu due=%llu dgrants=%llu\n",
                        self->seq, self->pri,
                        (unsigned long long)pc_hle_virtual_tick(),
                        (unsigned long long)g_tok_field, ail,
                        (unsigned long long)aikick_wall_ms(),
                        (unsigned long long)(aikick_wall_ms() - self->ai_slice_wall0),
                        (unsigned long long)self->ai_slice_tick0,
                        (unsigned long long)self->ai_slice_due,
                        (unsigned long long)(self->tr_grants - self->ai_slice_grants0));
        }
    }
    g_tok_parks++;
    {
        static int s_tok_dbg = -1;
        if (s_tok_dbg < 0) {
            s_tok_dbg = getenv("IJIM_TOK_DEBUG") ? 1 : 0;
        }
        if (s_tok_dbg && (g_tok_parks <= 20 || (g_tok_parks % 50000u) == 0)) {
            const volatile uint32_t *w = (const volatile uint32_t *)queue_head;
            fprintf(stderr, "[tok-dbg] park #%lu arg=%p kind=%d recvwords=%08x "
                            "%08x %08x %08x %08x | sendwords=%08x %08x %08x %08x %08x\n",
                    g_tok_parks, queue_head, kind,
                    w ? w[0] : 0, w ? w[1] : 0, w ? w[2] : 0, w ? w[3] : 0, w ? w[4] : 0,
                    w ? w[-1] : 0, w ? w[0] : 0, w ? w[1] : 0, w ? w[2] : 0, w ? w[3] : 0);
        }
    }
    if (!g_in_fiber_loop)
        pthread_mutex_lock(&g_tok_mu);
    self->tok_state = 3;
    self->ready_seq = ++g_ready_seq_ctr;
    self->park_mq = (void *)mq;
    self->park_kind = kind;
    self->park_field0 = g_tok_field;
    self->tr_parks++;
    int park_was_ai_slice = self->ai_slice; /* [tickSnap] slice-open validity for de-snap below (snap0 is stale when no claim armed it: first park) */
    self->ai_slice = 0; /* [tickSnap] any park ends the consuming slice */
    if (mq && kind && !(self->wait_mq == (void *)mq && self->wait_kind == kind)) {
        self->wait_mq = (void *)mq;
        self->wait_kind = kind;
        self->wait_ticket = ++g_wait_ticket_ctr;
        self->wait_field0 = g_tok_field;
    }
    self->holder = (kind == 1 && mq) ? (void *)mq_cons_lookup((void *)mq) : NULL;
    /* [tickKick] AI registration stamp (tok_mu held): daemon slice end
     * on the AI tab[6] queue with AI_LEN written and not yet consumed
     * by a pass (a mid-slice pass may already have consumed it — then
     * the cell reads 0 and no stamp is taken). Env IJIM_AI_REGSTAMP=0
     * restores pass-observation stamping (A/B control). */
    if (mq && kind == 1 && pc_hle_virtual_inject_enabled()) {
        static int regstamp_on = -1;
        if (regstamp_on < 0) {
            const char *e = getenv("IJIM_AI_REGSTAMP");
            regstamp_on = (e && e[0] == '0') ? 0 : 1;
        }
        if (regstamp_on) {
            uint32_t aiq = *(const volatile uint32_t *)(uintptr_t)0x4006ace0u;
            volatile uint32_t *ailen = (volatile uint32_t *)(uintptr_t)0xa4500004u;
            if (aiq && (uint32_t)(uintptr_t)mq == aiq && *ailen != 0 &&
                !g_ai_reg_pending) {
                /* [tickKick] stamp = predicted first-pass tick after
                 * park (baseline observation semantics, fixed at park):
                 * max(park_tick, next_pass_tick) when the prediction is
                 * within one field, else park_tick. (Claim-tick anchor
                 * measured REJECTED @fx4: next_pass@claim jitter breaks
                 * vi4000 keys. Residual snap-during-slice arm @kick3857
                 * itemized in TICKKICK_FINDINGS.) */
                extern uint64_t pc_ai_predict_pass_tick(void) __attribute__((weak));
                uint64_t pt = pc_hle_virtual_tick();
                uint64_t np = pc_ai_predict_pass_tick ? pc_ai_predict_pass_tick() : 0;
                /* [tickSnap] de-snap: subtract driver snap jumps that
                 * landed inside this slice (claim->park) from both
                 * park tick and predicted pass tick. Clean slices
                 * (delta=0) keep the tickKick stamp bit-identical;
                 * snapped slices stamp as the clean leg did.
                 * Slice-internal grant ticks (+1 per acquire by any
                 * thread) are NOT subtracted — they are guest-order
                 * execution, identical in clean legs. */
                {
                    /* [tickSnap verdict fx4] default OFF (env =1 opt-in):
                     * de-snap pair improved to ai +-1@vi4400 (master
                     * +-5) but (a) breaks +-0-vs-master @vi2600 (snapped
                     * slices exist pre-4200; changing their stamps
                     * changes the trajectory tickKick certified) and
                     * (b) does not cure the kick3830 claim-field arm
                     * (daemon claimed a field later — claim latency vs
                     * snap with a burning owner, de-snap anchors at
                     * claim). Not a default until both are resolved. */
                    static int snap_on = -1;
                    if (snap_on < 0) {
                        const char *e = getenv("IJIM_AI_SLICE_SNAP");
                        snap_on = (e && e[0] == '1') ? 1 : 0;
                    }
                    if (snap_on && park_was_ai_slice) {
                        uint64_t J = g_snap_jump_total - self->ai_slice_snap0;
                        if (J && J <= pt) {
                            pt -= J;
                            np = (np >= J) ? np - J : pt;
                        }
                    }
                }
                g_ai_reg_tick = (np > pt && np - pt <= pc_hle_ticks_per_field()) ? np : pt;
                /* [tickClaim] due-anchored stamp (env IJIM_AI_STAMP_DUE=1
                 * experiment): stamp = boundary(consumed_due)+15, a pure
                 * recurrence on the previous stamp (due = prev_stamp+k/4)
                 * — no park/np/snap input, so neither the claim-field
                 * (kick3830), the mid-slice snap (kick3857), nor the
                 * np-prediction Δ15 jitter (kick3744, pd4 pair first
                 * divergence) can enter. Calibration (pd_a, 4104 kicks):
                 * equals the park stamp in 86% (boundary fixed point);
                 * deviation classes priced in TICKCLAIM_FINDINGS §3.
                 * Falls back to the park stamp when no due was captured
                 * (pre-first-delivery) or this park did not end a
                 * claimed AI slice. */
                {
                    static int due_on = -1;
                    if (due_on < 0) {
                        const char *e = getenv("IJIM_AI_STAMP_DUE");
                        due_on = (e && e[0] == '1') ? 1 : 0;
                    }
                    if (due_on && park_was_ai_slice && self->ai_slice_due) {
                        uint64_t kk = pc_hle_ticks_per_field();
                        uint64_t due = self->ai_slice_due;
                        uint64_t bnd = (due % kk == 0) ? due : due + (kk - (due % kk));
                        g_ai_reg_tick = bnd + 15;
                    }
                }
                /* [tickDue] class-selective due anchor (env
                 * IJIM_AI_STAMP_DUESEL=1): stamp is a pure function of
                 * the consumed post's due (virtual state), class chosen
                 * by claim lag: lag0/quarter-field classes (claim at due,
                 * claim-due < K/2) -> due+15 (preserves the lag0 periods
                 * due-anchor v1 destroyed, early-boot wedge); boundary
                 * classes (claim at next boundary or later) ->
                 * boundary(due)+15 (the 86% calibration fixed point;
                 * removes the +-15 np-prediction quantum jitter, e.g.
                 * kick3744, and the multi-field snap-inflated stamps
                 * claim-due 27330/42939). No park/np/snap input. */
                {
                    static int duesel_on = -1;
                    if (duesel_on < 0) {
                        const char *e = getenv("IJIM_AI_STAMP_DUESEL");
                        duesel_on = (e && e[0] == '1') ? 1 : 0;
                    }
                    if (duesel_on && park_was_ai_slice && self->ai_slice_due) {
                        uint64_t kk = pc_hle_ticks_per_field();
                        uint64_t due = self->ai_slice_due;
                        uint64_t bnd = (due % kk == 0) ? due : due + (kk - (due % kk));
                        int64_t lag = (int64_t)self->ai_slice_tick0 - (int64_t)due;
                        g_ai_reg_tick = (lag >= 0 && (uint64_t)lag < kk / 2) ? due + 15 : bnd + 15;
                    }
                }
                /* [tickDue] stamp-site census (IJIM_AIKICK_TRACE=1):
                 * park tick pt (post de-snap), predicted pass np, the
                 * default stamp, due/claim captures — lets offline
                 * analysis score every candidate rule against the
                 * stamp the baseline actually took. */
                {
                    static int ak_tr2 = -1;
                    if (ak_tr2 < 0) {
                        const char *e = getenv("IJIM_AIKICK_TRACE");
                        ak_tr2 = (e && e[0] == '1');
                    }
                    if (ak_tr2)
                        fprintf(stderr, "[aikick] STAMPSITE pt=%llu np=%llu stamp=%llu due=%llu claim=%llu was_slice=%d dgrants=%llu\n",
                                (unsigned long long)pt, (unsigned long long)np,
                                (unsigned long long)g_ai_reg_tick,
                                (unsigned long long)self->ai_slice_due,
                                (unsigned long long)self->ai_slice_tick0,
                                park_was_ai_slice,
                                (unsigned long long)(self->tr_grants - self->ai_slice_grants0));
                }
                g_ai_reg_pending = 1;
                g_ai_reg_len = *ailen & ~3u; /* [ws1Audio] capture pre-consume */
                g_ai_reg_addr = *(volatile uint32_t *)(uintptr_t)0xa4500000u & 0x1FFFFFFFu;
                *ailen = 0; /* consume: pass must not re-stamp (F1) */
                *(volatile uint32_t *)(uintptr_t)0xa450000cu |= 0x80000000u; /* busy from DMA start */
            }
        }
    }
    self->acquire_ready = 0;
    self->tr_last_release = 1;
    if (g_in_fiber_loop) {
        fiber_dispatch_from(self);
        return self->destroyed ? 1 : 0;
    }
    tok_release_locked(self);
    if (pc_hle_virtual_inject_enabled()) {
        /* Discrete-event atomic park->acquire under g_tok_mu: zero unlock gap,
         * zero 500 us polling, immediate quiescence fast-forward if no active
         * thread is runnable, zero asynchronous 2-field valve race. */
        int dead = tok_acquire_locked(self);
        pthread_mutex_unlock(&g_tok_mu);
        return dead;
    }
    pthread_mutex_unlock(&g_tok_mu);
    /* Legacy wall-poller condition wait loop (IJIM_VIRTUAL_INJECT=0). */
    for (;;) {
        pthread_mutex_lock(&g_tok_mu);
        int ready = tok_ready(self);
        uint64_t waited_fields = g_tok_field - self->park_field0;
        pthread_mutex_unlock(&g_tok_mu);
        if (ready)
            break;
        /* Safety valve: generic parks gate on 1 field, derived
         * recv/send parks on 2 (poller posts land well within 1
         * field; the valve only fires on misderivation or a
         * condition owned by a thread that cannot run). */
        if (waited_fields >= (kind == 0 ? 1u : 2u)) {
            pthread_mutex_lock(&g_tok_mu);
            if (self->tok_state == 3) {
                self->tok_state = 1; /* READY: pickable via acquire */
                self->park_kind = 0;
                self->park_mq = NULL;
                g_tok_valve++;
            }
            pthread_mutex_unlock(&g_tok_mu);
            break;
        }
        if (self->destroyed)
            return 1;
        /* Sleep briefly; broadcasts (posts via os_start_thread,
         * field advances, releases) wake us sooner. */
        pthread_mutex_lock(&g_tok_mu);
        tok__timedwait500();
        pthread_mutex_unlock(&g_tok_mu);
    }
    self->acquire_ready = 1; /* [tickDefault] post/valve-woken */
    return tok_acquire_wait(self);
}

static void tok_broadcast(void)
{
    pthread_mutex_lock(&g_tok_mu);
    tok_wake_winner_locked();
    pthread_mutex_unlock(&g_tok_mu);
}

static reg_t *find_reg(void *t, int create)
{
    for (int i = 0; i < g_nreg; i++)
        if (g_reg[i].thread == t)
            return &g_reg[i];
    if (!create)
        return NULL;
    if (g_nreg < PC_MAX_THREADS) {
        reg_t *r = &g_reg[g_nreg++];
        memset(r, 0, sizeof(*r));
        r->thread = t;
        r->low_stack_slot = -1;
        pthread_cond_init(&r->tok_cv, NULL);
        r->tok_cv_init = 1;
        return r;
    }
    /* Reclaim a fully exited/destroyed slot (already reaped, stack freed) so
     * long sessions never exhaust PC_MAX_THREADS across level transitions. */
    for (int i = 0; i < g_nreg; i++) {
        reg_t *r = &g_reg[i];
        if ((r->exited || (!r->spawned && r->destroyed)) &&
            !r->low_stack_base && r->tok_state == 0 &&
            !(g_live_fiber_mask & (1ull << (unsigned)i))) {
            pthread_cond_t saved_cv = r->tok_cv;
            int saved_init = r->tok_cv_init;
            memset(r, 0, sizeof(*r));
            r->tok_cv = saved_cv;
            r->tok_cv_init = saved_init;
            r->thread = t;
            r->low_stack_slot = -1;
            return r;
        }
    }
    return NULL;
}

static void *thread_main(void *p)
{
    reg_t *r = (reg_t *)p;
    if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] guest thread start %p entry=%p arg=%p\n",
            r->thread, (void *)r->entry, r->arg);
    /* __osRunningThread mirror cell (0x40047a00): matched queue code
     * writes the running thread's state through it before yielding.
     * Host threads race on the single guest cell (the guest was
     * cooperative single-CPU); last-writer-wins is benign here. */
    *(volatile uint32_t *)(uintptr_t)0x40047a00u = (uint32_t)(uintptr_t)r->thread;
    /* Per-thread TLS identity for engine_task_self (phase2d T29):
     * the single guest cell above cannot name the caller once
     * several host threads exist. */
    pc_hle_set_current_thread(r->thread);
    g_tls_self_reg = r;
    if (pc_hle_token_enabled()) {
        /* [tick-token] first execution needs the token; a thread
         * destroyed before its first slice exits here (B30 join). */
        pthread_mutex_lock(&g_tok_mu);
        if (r->tok_state == 0) {
            r->tok_state = 1;
            r->ready_seq = ++g_ready_seq_ctr;
        }
        pthread_mutex_unlock(&g_tok_mu);
        if (tok_acquire_wait(r)) {
            r->exited = 1;
            g_tls_self_reg = NULL;
            if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] guest thread %p exited "
                            "before first slice (destroyed)\n", r->thread);
            return NULL;
        }
    }
#ifdef _WIN32
    /* MinGW winpthreads ignores pthread_attr_setstack() and spawns threads on
     * an arbitrary Win64 OS ASLR stack. Switch %rsp and TEB StackBase/StackLimit
     * explicitly onto r->low_stack_base in [0x20000000, 0x30000000) so stack-local
     * addresses never truncate/collide with KSEG0 or fall outside the SP DMA window. */
    {
        void *sbase = r->low_stack_base;
        uintptr_t sp_top = ((uintptr_t)sbase + PC_LOW_STACK_SIZE - 32u) & ~(uintptr_t)15u;
        uint64_t parent_ctx[32];
        memset(r->fiber_ctx, 0, sizeof(r->fiber_ctx));
        r->fiber_ctx[4]  = (uint64_t)(uintptr_t)r; /* r12 = reg_t * */
        r->fiber_ctx[8]  = (uint64_t)sp_top;       /* rsp (16B aligned) */
        r->fiber_ctx[9]  = (uint64_t)(uintptr_t)&pc_fiber_trampoline_asm;
        r->fiber_ctx[10] = (uint64_t)((uintptr_t)sbase + PC_LOW_STACK_SIZE);  /* TEB StackBase */
        r->fiber_ctx[11] = (uint64_t)((uintptr_t)sbase + PC_LOW_STACK_GUARD); /* TEB StackLimit */
        g_tls_win_parent_ctx = parent_ctx;
        pc_fiber_switch(parent_ctx, r->fiber_ctx);
        g_tls_win_parent_ctx = NULL;
    }
#else
    r->entry(r->arg);
#endif
    if (pc_hle_token_enabled()) {
        pthread_mutex_lock(&g_tok_mu);
        r->tok_state = 0;
        r->exited = 1;
        tok_release_locked(r);
        pthread_mutex_unlock(&g_tok_mu);
    } else {
        r->exited = 1;
    }
    g_tls_self_reg = NULL;
    if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] guest thread exit %p entry=%p\n",
            r->thread, (void *)r->entry);
    return NULL;
}

/* snake_case + CamelCase libultra thread HLE symbols. */
void os_create_thread(void *t, int id, pc_thread_entry_t entry, void *arg,
                      void *sp, int pri)
{
    (void)id;
    (void)sp;
    t = (void *)(uintptr_t)(uint32_t)(uintptr_t)t;
    entry = (pc_thread_entry_t)(uintptr_t)(uint32_t)(uintptr_t)entry;
    arg = (void *)(uintptr_t)(uint32_t)(uintptr_t)arg;
    pc_hle_token_maybe_quantum(); /* [tick-token] create is a switch point */
    pthread_t prev_host = 0;
    void *prev_stack = NULL;
    int prev_slot = -1;
    int need_join = 0;
    pthread_mutex_lock(&g_lock);
    reg_t *r = find_reg(t, 1);
    if (r) {
        /* If a previous thread at this VA exited cleanly without destroy,
         * join and reclaim its <2 GiB host stack before reusing the slot. */
        if (r->spawned && r->exited && r->low_stack_base) {
            prev_host = r->host;
            prev_stack = r->low_stack_base;
            prev_slot = r->low_stack_slot;
            r->low_stack_base = NULL;
            r->low_stack_slot = -1;
            need_join = 1;
        }
        r->entry = entry;
        r->arg = arg;
        r->pri = pri;
        /* Phase3f: a fresh create at a reused VA starts a new lifetime;
         * clear any prior destroyed/exited state from the old block. */
        r->destroyed = 0;
        r->exited = 0;
        r->spawned = 0;
        g_live_fiber_mask &= ~(1ull << (unsigned)(r - g_reg));
        r->host = 0;
        r->seq = ++g_tok_seqctr;
        r->tok_state = 0;
        r->park_mq = NULL;
        r->park_kind = 0;
    }
    pthread_mutex_unlock(&g_lock);
    if (need_join) {
        if (!pc_hle_fiber_mode_active())
            pthread_join(prev_host, NULL);
        low_stack_free(prev_stack, prev_slot);
    }
    g_created++;
    pc_hle_thread_created_count = g_created;
    if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_create_thread %p entry=%p arg=%p "
                    "pri=%d (total %u)\n", t, (void *)entry, arg, pri,
            g_created);
    { /* [tickFlip] create field stamp (IJIM_TOKLESS_TRACE) */
        static int tl_c = -1;
        if (tl_c < 0) {
            const char *e = getenv("IJIM_TOKLESS_TRACE");
            tl_c = (e && e[0] == '1') ? 1 : 0;
        }
        if (tl_c)
            fprintf(stderr, "[tokless] CREATE seq=%u pri=%d field=%llu tick=%llu\n",
                    r ? r->seq : 0, pri,
                    (unsigned long long)g_tok_field,
                    (unsigned long long)pc_hle_virtual_tick());
    }
}

void os_start_thread(void *t)
{
    t = (void *)(uintptr_t)(uint32_t)(uintptr_t)t;
    pthread_mutex_lock(&g_lock);
    reg_t *r = find_reg(t, 0);
    pthread_mutex_unlock(&g_lock);
    if (!r || !r->entry) {
        if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_start_thread %p: NO ENTRY "
                        "recorded (create not called?) — no-op\n", t);
        return;
    }
    if (r->destroyed) {
        /* Phase3f: never resurrect a destroyed thread (a stale mtqueue
         * pop after os_destroy_thread must not restart the zombie). A
         * legitimate restart requires a fresh os_create_thread, which
         * clears destroyed above. */
        if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_start_thread %p: destroyed, "
                        "not respawned\n", t);
        return;
    }
    if (r->spawned && !r->exited)
        return;
    if (r->low_stack_base) {
        if (!pc_hle_fiber_mode_active())
            pthread_join(r->host, NULL);
        low_stack_free(r->low_stack_base, r->low_stack_slot);
        r->low_stack_base = NULL;
        r->low_stack_slot = -1;
    }
    int slot = -1;
    void *sbase = low_stack_alloc(&slot);
    if (pc_hle_fiber_mode_active()) {
        uintptr_t sp_top = ((uintptr_t)sbase + PC_LOW_STACK_SIZE - 32u) & ~(uintptr_t)15u;
        memset(r->fiber_ctx, 0, sizeof(r->fiber_ctx));
        /* [pcWinDeploy] ctx slot indices per ABI (see fiber_ctx layout). */
#ifdef _WIN32
        r->fiber_ctx[4]  = (uint64_t)(uintptr_t)r; /* r12 = reg_t * */
        r->fiber_ctx[8]  = (uint64_t)sp_top;       /* rsp (16B aligned) */
        r->fiber_ctx[9]  = (uint64_t)(uintptr_t)&pc_fiber_trampoline_asm;
        r->fiber_ctx[10] = (uint64_t)((uintptr_t)sbase + PC_LOW_STACK_SIZE);  /* TEB StackBase */
        r->fiber_ctx[11] = (uint64_t)((uintptr_t)sbase + PC_LOW_STACK_GUARD); /* TEB StackLimit */
#else
        r->fiber_ctx[2] = (uint64_t)(uintptr_t)r; /* %r12 = reg_t * */
        r->fiber_ctx[6] = (uint64_t)sp_top;       /* %rsp (16B aligned) */
        r->fiber_ctx[7] = (uint64_t)(uintptr_t)&pc_fiber_trampoline_asm;
#endif
        r->saved_sr = 0x10400001u;
        r->destroyed = 0;
        r->tok_state = 1;
        r->ready_seq = ++g_ready_seq_ctr;
        r->spawned = 1;
        g_live_fiber_mask |= (1ull << (unsigned)(r - g_reg));
        r->low_stack_base = sbase;
        r->low_stack_slot = slot;
        g_started++;
        pc_hle_thread_started_count = g_started;
        if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_start_thread %p fiber stack=%p (total %u)\n",
                t, sbase, g_started);
        if (g_in_fiber_loop && !tok_tls_in_service) {
            reg_t *caller = g_tok_owner;
            if (caller && r->pri > caller->pri)
                tok_yield_point(caller);
        }
        return;
    }
#ifndef _WIN32
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    if (pthread_attr_setstack(&attr,
                              (uint8_t *)sbase + PC_LOW_STACK_GUARD,
                              PC_LOW_STACK_SIZE - PC_LOW_STACK_GUARD) != 0) {
        if (pc_verbose()) {
            fprintf(stderr, "[pc_hle_thread] pthread_attr_setstack failed for %p\n", t);
        }
        pthread_attr_destroy(&attr);
        low_stack_free(sbase, slot);
        return;
    }
#endif
    if (pc_hle_virtual_inject_enabled()) {
        /* Make the newly started thread deterministically READY before
         * pthread_create so host thread-startup latency can never affect
         * token arbitration order. */
        pthread_mutex_lock(&g_tok_mu);
        r->destroyed = 0;
        r->tok_state = 1;
        r->ready_seq = ++g_ready_seq_ctr;
        r->spawned = 1;
        r->low_stack_base = sbase;
        r->low_stack_slot = slot;
        pthread_mutex_unlock(&g_tok_mu);
    } else {
        r->destroyed = 0;
        r->spawned = 1;
        r->low_stack_base = sbase;
        r->low_stack_slot = slot;
    }
#ifdef _WIN32
    /* MinGW winpthreads ignores pthread_attr_setstack(); thread_main() switches
     * onto r->low_stack_base explicitly via pc_fiber_switch(). */
    if (pthread_create(&r->host, NULL, thread_main, r) != 0) {
#else
    if (pthread_create(&r->host, &attr, thread_main, r) != 0) {
        pthread_attr_destroy(&attr);
#endif
        if (pc_verbose()) {
            fprintf(stderr, "[pc_hle_thread] pthread_create failed for %p\n", t);
        }
        pthread_mutex_lock(&g_tok_mu);
        r->spawned = 0;
        r->tok_state = 0;
        pthread_mutex_unlock(&g_tok_mu);
        r->low_stack_base = NULL;
        r->low_stack_slot = -1;
        low_stack_free(sbase, slot);
        return;
    }
#ifndef _WIN32
    pthread_attr_destroy(&attr);
#endif
    g_started++;
    pc_hle_thread_started_count = g_started;
    if (pc_hle_token_enabled())
        tok_broadcast(); /* [tick-token] new/woken thread is pickable */
    if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_start_thread %p spawned stack=%p (total %u)\n",
            t, sbase, g_started);
    if (pc_hle_virtual_inject_enabled() && !tok_tls_in_service) {
        /* Retail libultra osStartThread immediately preempts when the
         * started thread has higher priority than the caller. */
        reg_t *caller = tok_self_reg();
        if (caller && r->pri > caller->pri)
            tok_yield_point(caller);
    }
    { /* [tickFlip] start field stamp (IJIM_TOKLESS_TRACE) */
        static int tl_s = -1;
        if (tl_s < 0) {
            const char *e = getenv("IJIM_TOKLESS_TRACE");
            tl_s = (e && e[0] == '1') ? 1 : 0;
        }
        if (tl_s)
            fprintf(stderr, "[tokless] START seq=%u pri=%d field=%llu tick=%llu\n",
                    r->seq, r->pri,
                    (unsigned long long)g_tok_field,
                    (unsigned long long)pc_hle_virtual_tick());
    }
}

void os_stop_thread(void *t) {
    (void)t;
}

/* Phase3f B30 fix: cooperative self-check used by the park/yield polls.
 * Returns 1 if the calling host thread's guest thread was destroyed. */
int pc_hle_self_destroyed(void)
{
    void *t = pc_hle_current_thread_va();
    reg_t *r;
    if (!t)
        return 0;
    pthread_mutex_lock(&g_lock);
    r = find_reg(t, 0);
    pthread_mutex_unlock(&g_lock);
    return r && r->destroyed;
}

extern void pc_asset_endian_on_thread_destroy(void *thread_va) __attribute__((weak));

void os_destroy_thread(void *t)
{
    t = (void *)(uintptr_t)(uint32_t)(uintptr_t)t;
    if (pc_asset_endian_on_thread_destroy)
        pc_asset_endian_on_thread_destroy(t ? t : pc_hle_current_thread_va());
    pc_hle_token_maybe_quantum(); /* [tick-token] destroy is a switch point */
    reg_t *r;
    pthread_t host;
    int spawned;
    struct timespec ts;
    int rc;
    if (pc_hle_fiber_mode_active()) {
        if (!t) {
            r = g_in_fiber_loop ? g_tok_owner : find_reg(pc_hle_current_thread_va(), 0);
            if (r)
                r->destroyed = 1;
            return;
        }
        r = find_reg(t, 0);
        if (!r)
            return;
        r->destroyed = 1;
        r->tok_state = 0;
        r->park_mq = NULL;
        r->park_kind = 0;
        g_live_fiber_mask &= ~(1ull << (unsigned)(r - g_reg));
        if (!r->spawned || r->exited)
            return;
        r->exited = 1;
        if (g_in_fiber_loop && r == g_tok_owner) {
            fiber_exit_self(r);
            return;
        }
        void *sbase = r->low_stack_base;
        int sslot = r->low_stack_slot;
        r->low_stack_base = NULL;
        r->low_stack_slot = -1;
        low_stack_free(sbase, sslot);
        if (pc_verbose()) {
            fprintf(stderr, "[pc_hle_thread] os_destroy_thread %p: fiber reaped (destroyed)\n", t);
        }
        return;
    }
    if (!t) {
        /* os_thread_cleanup self-destroy at guest-thread epilogue: mark
         * self; thread_main returns right after the entry unwinds. */
        pthread_mutex_lock(&g_lock);
        r = find_reg(pc_hle_current_thread_va(), 0);
        if (r)
            r->destroyed = 1;
        pthread_mutex_unlock(&g_lock);
        return;
    }
    pthread_mutex_lock(&g_lock);
    r = find_reg(t, 0);
    if (!r) {
        pthread_mutex_unlock(&g_lock);
        return;
    }
    r->destroyed = 1;
    host = r->host;
    spawned = r->spawned;
    pthread_mutex_unlock(&g_lock);
    { /* [tickFlip] destroy entry stamp (IJIM_TOKLESS_TRACE): caller
       * token state at join entry — a tok_state==4 caller enters the
       * join loop tokenless by construction. */
        static int tl_d = -1;
        if (tl_d < 0) {
            const char *e = getenv("IJIM_TOKLESS_TRACE");
            tl_d = (e && e[0] == '1') ? 1 : 0;
        }
        if (tl_d) {
            reg_t *c = tok_self_reg();
            fprintf(stderr, "[tokless] DESTROY target_seq=%u target_pri=%d caller_seq=%u caller_pri=%d caller_state=%d field=%llu tick=%llu spawned=%d\n",
                    r->seq, r->pri, c ? c->seq : 0, c ? c->pri : -1,
                    c ? c->tok_state : -1,
                    (unsigned long long)g_tok_field,
                    (unsigned long long)pc_hle_virtual_tick(), spawned);
        }
    }
    if (pc_hle_token_enabled())
        tok_broadcast(); /* [tick-token] wake the target's timed wait so
                            the join below completes promptly */
    if (!spawned)
        return;
    if (pthread_equal(host, pthread_self()))
        pc_hle_pthread_exit();
    /* Synchronous stop (timed): retail destroy is immediate, and every
     * in-tree caller frees the thread's block right after (engine_task_destroy
     * heap_free). The target notices at its next park (500us poll) or
     * yield and pthread_exits there, with the T101 queue lock dropped
     * across the park. Timeout keeps a never-parking spinner from
     * hanging boot; that residue is logged, not silent.
     * [tick-stage2 W6] virtual-on path: guest-visible timeout is a
     * VIRTUAL budget of 300 fields of tick advance (the boot_main
     * driver force-advances fields while this join stagnates, so
     * the budget is consumed deterministically in virtual time —
     * a never-parking target times out after exactly 300 fields,
     * retail-timer-equivalent). The 500us poll sleep is host
     * transport only; the wall failsafe (30 s) exists solely so a
     * driver failure cannot hang boot forever — it logs loudly
     * and must never fire in practice. Token-off keeps the legacy
     * 5 s timedjoin for A/B. */
    if (pc_hle_token_enabled() && pc_hle_virtual_inject_enabled()) {
        /* Discrete-event join: the destroyer holds the execution token, so
         * the target is parked/waiting on g_tok_cv (or exiting). Broadcasting
         * g_tok_cv wakes it immediately (~20 us) to notice r->destroyed and
         * pthread_exit without advancing virtual time at all. */
        pthread_mutex_lock(&g_tok_mu);
        r->destroyed = 1;
        if (r->tok_cv_init)
            pthread_cond_signal(&r->tok_cv);
        pthread_cond_broadcast(&g_tok_cv);
        pthread_mutex_unlock(&g_tok_mu);
        clock_gettime(CLOCK_REALTIME, &ts);
        ts.tv_sec += 2;
        rc = pthread_timedjoin_np(host, NULL, &ts);
        if (rc == 0) {
            void *sbase = NULL;
            int sslot = -1;
            pthread_mutex_lock(&g_lock);
            r = find_reg(t, 0);
            if (r) {
                r->exited = 1;
                sbase = r->low_stack_base;
                sslot = r->low_stack_slot;
                r->low_stack_base = NULL;
                r->low_stack_slot = -1;
            }
            pthread_mutex_unlock(&g_lock);
            low_stack_free(sbase, sslot);
            if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_destroy_thread %p: host "
                            "thread joined (destroyed)\n", t);
        } else {
            if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_destroy_thread %p: virtual "
                            "timedjoin rc=%d after 2s (zombie residual)\n",
                    t, rc);
        }
        return;
    }
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += 5;
    rc = pthread_timedjoin_np(host, NULL, &ts);
    if (rc == 0) {
        void *sbase = NULL;
        int sslot = -1;
        pthread_mutex_lock(&g_lock);
        r = find_reg(t, 0);
        if (r) {
            r->exited = 1;
            sbase = r->low_stack_base;
            sslot = r->low_stack_slot;
            r->low_stack_base = NULL;
            r->low_stack_slot = -1;
        }
        pthread_mutex_unlock(&g_lock);
        low_stack_free(sbase, sslot);
        if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_destroy_thread %p: host "
                        "thread joined (destroyed)\n", t);
    } else {
        if (pc_verbose()) fprintf(stderr, "[pc_hle_thread] os_destroy_thread %p: timedjoin "
                        "rc=%d after 5s (thread did not park/yield; "
                        "zombie residual)\n", t, rc);
    }
}
extern void pc_park_sample_maybe(const char *where);
void os_thread_yield(void)
{
    /* [pcPortPhase2f TEMP] sampled yield backtraces share the park
     * sampler counter/modulus via PC_PARKTRACE_N (use a large N). */
    pc_park_sample_maybe("yield");
    if (pc_hle_token_enabled()) {
        reg_t *self = tok_self_reg();
        if (self) {
            if (self->destroyed) {
                if (g_in_fiber_loop) {
                    fiber_exit_self(self);
                    return;
                }
                /* Release before exit: never strand the token. */
                pthread_mutex_lock(&g_tok_mu);
                tok_release_locked(self);
                pthread_mutex_unlock(&g_tok_mu);
                pc_hle_pthread_exit();
            }
            if (self->pri == 0)
                self->idle_yielded = 1;
            tok_yield_point(self); /* exits itself if destroyed waiting */
            return;
        }
    }
    if (pc_hle_self_destroyed())
        pc_hle_pthread_exit();
    sched_yield();
}

int os_get_thread_pri(void *t)
{
    t = (void *)(uintptr_t)(uint32_t)(uintptr_t)t;
    if (!t)
        t = pc_hle_current_thread_va();
    if (g_in_fiber_loop) {
        reg_t *r = find_reg(t, 0);
        return r ? r->pri : 0;
    }
    pthread_mutex_lock(&g_lock);
    reg_t *r = find_reg(t, 0);
    int pri = r ? r->pri : 0;
    pthread_mutex_unlock(&g_lock);
    return pri;
}

void os_set_thread_pri(void *t, int pri)
{
    t = (void *)(uintptr_t)(uint32_t)(uintptr_t)t;
    if (!t)
        t = pc_hle_current_thread_va();
    if (g_in_fiber_loop) {
        reg_t *r = find_reg(t, 1);
        if (r)
            r->pri = pri;
        g_quantum_epoch++;
        if (!tok_tls_in_service && g_tok_owner) {
            reg_t *caller = g_tok_owner;
            reg_t *best = tok_pick_locked_ex(caller);
            if (best && best->pri > caller->pri)
                tok_yield_point(caller);
        }
        return;
    }
    pthread_mutex_lock(&g_lock);
    reg_t *r = find_reg(t, 1);
    if (r)
        r->pri = pri;
    pthread_mutex_unlock(&g_lock);
    if (pc_hle_token_enabled())
        tok_broadcast(); /* [tick-token] arbitration order may change */
    if (pc_hle_virtual_inject_enabled() && !tok_tls_in_service) {
        reg_t *caller = tok_self_reg();
        if (caller) {
            int preempt = 0;
            pthread_mutex_lock(&g_tok_mu);
            if (g_tok_owner == caller) {
                reg_t *best = tok_pick_locked_ex(caller);
                if (best && best->pri > caller->pri)
                    preempt = 1;
            }
            pthread_mutex_unlock(&g_tok_mu);
            if (preempt)
                tok_yield_point(caller);
        }
    }
}

void os_thread_dequeue(void *queue, void *t) {
    (void)queue;
    (void)t;
}

/* ---- [pcState] Cooperative fiber scheduler + stack pool save/restore ----- */

uint64_t pc_hle_fiber_code_anchor(void)
{
    return (uint64_t)(uintptr_t)&pc_fiber_switch;
}

static void *low_stack_alloc_fixed(int slot)
{
    if (slot < 0 || slot >= PC_LOW_STACK_SLOTS)
        return NULL;
    uintptr_t addr = (uintptr_t)PC_LOW_STACK_BASE +
                     (uintptr_t)slot * (uintptr_t)PC_LOW_STACK_SIZE;
    pthread_mutex_lock(&g_low_stack_mu);
    if (g_low_stack_used[slot]) {
        pthread_mutex_unlock(&g_low_stack_mu);
        return (void *)addr;
    }
#ifdef _WIN32
    void *p = NULL;
    if (g_low_stack_reserved[slot]) {
        void *c = VirtualAlloc((LPVOID)(addr + PC_LOW_STACK_GUARD),
                               PC_LOW_STACK_SIZE - PC_LOW_STACK_GUARD,
                               MEM_COMMIT, PAGE_READWRITE);
        if (c) {
            p = (void *)addr;
        }
    } else {
        p = VirtualAlloc((LPVOID)addr, PC_LOW_STACK_SIZE,
                         MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        if (p && p == (LPVOID)addr) {
            DWORD old_prot = 0;
            if (!VirtualProtect(p, PC_LOW_STACK_GUARD, PAGE_NOACCESS, &old_prot)) {
                VirtualFree(p, 0, MEM_RELEASE);
                p = NULL;
            }
        } else if (p) {
            VirtualFree(p, 0, MEM_RELEASE);
            p = NULL;
        }
    }
#else
    void *p = mmap((void *)addr, PC_LOW_STACK_SIZE,
                   PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
                   -1, 0);
    if (p == MAP_FAILED) {
        p = NULL;
    } else if (mprotect(p, PC_LOW_STACK_GUARD, PROT_NONE) != 0) {
        munmap(p, PC_LOW_STACK_SIZE);
        p = NULL;
    }
#endif
    if (p)
        g_low_stack_used[slot] = 1;
    pthread_mutex_unlock(&g_low_stack_mu);
    return p;
}

typedef struct {
    uint64_t thread;
    uint64_t entry;
    uint64_t arg;
    int32_t  pri;
    int32_t  spawned;
    int32_t  destroyed;
    int32_t  exited;
    uint32_t seq;
    uint32_t noblock_misses;
    uint64_t ready_seq;
    int32_t  idle_yielded;
    int32_t  tok_state;
    uint64_t park_mq;
    int32_t  park_kind;
    int32_t  posted_yielded;
    uint64_t park_field0;
    uint64_t grant_field;
    uint64_t tr_grants, tr_parks, tr_yields, tr_quantum_yields;
    uint64_t tr_runlen, tr_runlen_max;
    int32_t  tr_last_release;
    int32_t  wait_kind;
    uint64_t tr_park_fields_total;
    uint64_t holder;
    uint64_t wait_mq;
    uint64_t wait_ticket;
    uint64_t wait_field0;
    int32_t  acquire_ready;
    int32_t  low_stack_slot;
    uint64_t low_stack_base;
    uint64_t revoke_field;
    uint64_t revoke_switches;
    int32_t  revoke_traced;
    uint32_t fg_seq;
    int32_t  ai_slice;
    uint32_t saved_sr;
    uint64_t ai_slice_tick0;
    uint64_t ai_slice_wall0;
    uint64_t ai_slice_snap0;
    uint64_t ai_slice_due;
    uint64_t ai_slice_grants0;
    uint64_t cpu_carry;
    uint32_t fiber_ctx_n;
    uint32_t pad0;
    uint64_t fiber_ctx[32];
} pc_reg_wire_t;

typedef struct {
    uint64_t mq;
    int32_t  who_idx;
    uint32_t pad0;
    uint64_t field;
} pc_mq_cons_wire_t;

typedef struct {
    uint32_t nreg;
    uint32_t created;
    uint32_t started;
    uint32_t tok_seqctr;
    uint32_t mq_cons_next;
    uint32_t hle_created;
    uint32_t hle_started;
    uint32_t stack_count;
    uint64_t tok_field;
    uint64_t ready_seq_ctr;
    uint64_t tok_switches, tok_parks, tok_quantum, tok_valve, tok_waits, tok_revoke;
    uint64_t quantum_epoch, quantum_clean_epoch;
    uint64_t live_fiber_mask;
    uint64_t virt_tick;
    uint64_t ai_last_due;
    uint64_t ai_reg_tick;
    uint64_t snap_jump_total;
    uint64_t cpu_pending_ticks;
    uint64_t wait_ticket_ctr;
    uint8_t  low_stack_used[PC_LOW_STACK_SLOTS];
    pc_mq_cons_wire_t mq_cons[64];
} pc_thread_hdr_wire_t;

typedef struct {
    uint32_t slot;
    uint32_t lo_off;
    uint32_t byte_len;
    uint32_t pad0;
} pc_stack_chunk_wire_t;

#ifdef _WIN32
#define PC_STATE_FIBER_CTX_N   32u
#define PC_STATE_FIBER_RSP_IDX 8u
#else
#define PC_STATE_FIBER_CTX_N   8u
#define PC_STATE_FIBER_RSP_IDX 6u
#endif

int pc_hle_thread_state_save(uint8_t **out_buf, size_t *out_len)
{
    if (!out_buf || !out_len || !g_in_fiber_loop)
        return -1;
    fiber_reap_dead_stack();

    pc_thread_hdr_wire_t hdr;
    memset(&hdr, 0, sizeof(hdr));
    hdr.nreg = (uint32_t)g_nreg;
    hdr.created = g_created;
    hdr.started = g_started;
    hdr.tok_seqctr = g_tok_seqctr;
    hdr.mq_cons_next = (uint32_t)g_mq_cons_next;
    hdr.hle_created = pc_hle_thread_created_count;
    hdr.hle_started = pc_hle_thread_started_count;
    hdr.tok_field = g_tok_field;
    hdr.ready_seq_ctr = g_ready_seq_ctr;
    hdr.tok_switches = g_tok_switches;
    hdr.tok_parks = g_tok_parks;
    hdr.tok_quantum = g_tok_quantum;
    hdr.tok_valve = g_tok_valve;
    hdr.tok_waits = g_tok_waits;
    hdr.tok_revoke = g_tok_revoke;
    hdr.quantum_epoch = g_quantum_epoch;
    hdr.quantum_clean_epoch = g_quantum_clean_epoch;
    hdr.live_fiber_mask = g_live_fiber_mask;
    hdr.virt_tick = g_virt_tick;
    hdr.ai_last_due = g_ai_last_due;
    hdr.ai_reg_tick = g_ai_reg_tick;
    hdr.snap_jump_total = g_snap_jump_total;
    hdr.cpu_pending_ticks = g_cpu_pending_ticks;
    hdr.wait_ticket_ctr = g_wait_ticket_ctr;
    memcpy(hdr.low_stack_used, g_low_stack_used, sizeof(hdr.low_stack_used));
    for (int i = 0; i < 64; i++) {
        hdr.mq_cons[i].mq = (uint64_t)(uintptr_t)g_mq_cons[i].mq;
        hdr.mq_cons[i].who_idx = g_mq_cons[i].who ? (int32_t)(g_mq_cons[i].who - g_reg) : -1;
        hdr.mq_cons[i].field = g_mq_cons[i].field;
    }

    pc_stack_chunk_wire_t chunks[PC_LOW_STACK_SLOTS];
    uint32_t nchunks = 0;
    size_t stack_bytes_total = 0;
    for (int s = 0; s < PC_LOW_STACK_SLOTS; s++) {
        if (!g_low_stack_used[s])
            continue;
        uintptr_t sbase = (uintptr_t)PC_LOW_STACK_BASE + (uintptr_t)s * (uintptr_t)PC_LOW_STACK_SIZE;
        uintptr_t stop = sbase + (uintptr_t)PC_LOW_STACK_SIZE;
        uintptr_t rsp = 0;
        for (int i = 0; i < g_nreg; i++) {
            if (g_reg[i].low_stack_slot == s && g_reg[i].low_stack_base == (void *)sbase &&
                !g_reg[i].exited && !g_reg[i].destroyed) {
                rsp = (uintptr_t)g_reg[i].fiber_ctx[PC_STATE_FIBER_RSP_IDX];
                break;
            }
        }
        uintptr_t lo;
        if (rsp > sbase + PC_LOW_STACK_GUARD && rsp <= stop) {
            lo = (rsp > sbase + PC_LOW_STACK_GUARD + 1024u)
               ? ((rsp - 1024u) & ~(uintptr_t)4095u)
               : (sbase + PC_LOW_STACK_GUARD);
            if (lo < sbase + PC_LOW_STACK_GUARD)
                lo = sbase + PC_LOW_STACK_GUARD;
        } else {
            lo = stop - 16384u;
        }
        uint32_t lo_off = (uint32_t)(lo - sbase);
        uint32_t blen = (uint32_t)(stop - lo);
        chunks[nchunks].slot = (uint32_t)s;
        chunks[nchunks].lo_off = lo_off;
        chunks[nchunks].byte_len = blen;
        chunks[nchunks].pad0 = 0;
        nchunks++;
        stack_bytes_total += blen;
    }
    hdr.stack_count = nchunks;

    size_t total = sizeof(hdr) + (size_t)g_nreg * sizeof(pc_reg_wire_t)
                 + (size_t)nchunks * sizeof(pc_stack_chunk_wire_t) + stack_bytes_total;
    uint8_t *buf = (uint8_t *)malloc(total);
    if (!buf)
        return -1;
    uint8_t *p = buf;
    memcpy(p, &hdr, sizeof(hdr));
    p += sizeof(hdr);

    for (int i = 0; i < g_nreg; i++) {
        const reg_t *r = &g_reg[i];
        pc_reg_wire_t w;
        memset(&w, 0, sizeof(w));
        w.thread = (uint64_t)(uintptr_t)r->thread;
        w.entry = (uint64_t)(uintptr_t)r->entry;
        w.arg = (uint64_t)(uintptr_t)r->arg;
        w.pri = r->pri;
        w.spawned = r->spawned;
        w.destroyed = r->destroyed;
        w.exited = r->exited;
        w.seq = r->seq;
        w.noblock_misses = r->noblock_misses;
        w.ready_seq = r->ready_seq;
        w.idle_yielded = r->idle_yielded;
        w.tok_state = r->tok_state;
        w.park_mq = (uint64_t)(uintptr_t)r->park_mq;
        w.park_kind = r->park_kind;
        w.posted_yielded = r->posted_yielded;
        w.park_field0 = r->park_field0;
        w.grant_field = r->grant_field;
        w.tr_grants = r->tr_grants;
        w.tr_parks = r->tr_parks;
        w.tr_yields = r->tr_yields;
        w.tr_quantum_yields = r->tr_quantum_yields;
        w.tr_runlen = r->tr_runlen;
        w.tr_runlen_max = r->tr_runlen_max;
        w.tr_last_release = r->tr_last_release;
        w.wait_kind = r->wait_kind;
        w.tr_park_fields_total = r->tr_park_fields_total;
        w.holder = (uint64_t)(uintptr_t)r->holder;
        w.wait_mq = (uint64_t)(uintptr_t)r->wait_mq;
        w.wait_ticket = r->wait_ticket;
        w.wait_field0 = r->wait_field0;
        w.acquire_ready = r->acquire_ready;
        w.low_stack_slot = r->low_stack_slot;
        w.low_stack_base = (uint64_t)(uintptr_t)r->low_stack_base;
        w.revoke_field = r->revoke_field;
        w.revoke_switches = r->revoke_switches;
        w.revoke_traced = r->revoke_traced;
        w.fg_seq = r->fg_seq;
        w.ai_slice = r->ai_slice;
        w.saved_sr = r->saved_sr;
        w.ai_slice_tick0 = r->ai_slice_tick0;
        w.ai_slice_wall0 = r->ai_slice_wall0;
        w.ai_slice_snap0 = r->ai_slice_snap0;
        w.ai_slice_due = r->ai_slice_due;
        w.ai_slice_grants0 = r->ai_slice_grants0;
        w.cpu_carry = r->cpu_carry;
        w.fiber_ctx_n = PC_STATE_FIBER_CTX_N;
        memcpy(w.fiber_ctx, r->fiber_ctx, PC_STATE_FIBER_CTX_N * sizeof(uint64_t));
        memcpy(p, &w, sizeof(w));
        p += sizeof(w);
    }

    for (uint32_t c = 0; c < nchunks; c++) {
        memcpy(p, &chunks[c], sizeof(chunks[c]));
        p += sizeof(chunks[c]);
        uintptr_t sbase = (uintptr_t)PC_LOW_STACK_BASE +
                          (uintptr_t)chunks[c].slot * (uintptr_t)PC_LOW_STACK_SIZE;
        memcpy(p, (const void *)(sbase + chunks[c].lo_off), chunks[c].byte_len);
        p += chunks[c].byte_len;
    }

    *out_buf = buf;
    *out_len = total;
    return 0;
}

int pc_hle_thread_state_load(const uint8_t *buf, size_t len)
{
    if (!buf || len < sizeof(pc_thread_hdr_wire_t) || !g_in_fiber_loop)
        return -1;
    pc_thread_hdr_wire_t hdr;
    memcpy(&hdr, buf, sizeof(hdr));
    if (hdr.nreg > PC_MAX_THREADS || hdr.stack_count > PC_LOW_STACK_SLOTS)
        return -1;
    size_t pos = sizeof(hdr) + (size_t)hdr.nreg * sizeof(pc_reg_wire_t);
    if (pos > len)
        return -1;

    /* Pass 1: validate all reg entries & stack chunks before mutating live state. */
    const uint8_t *reg_base = buf + sizeof(hdr);
    for (uint32_t i = 0; i < hdr.nreg; i++) {
        pc_reg_wire_t w;
        memcpy(&w, reg_base + (size_t)i * sizeof(w), sizeof(w));
        if (w.fiber_ctx_n != PC_STATE_FIBER_CTX_N)
            return -1;
        if (w.low_stack_slot < -1 || w.low_stack_slot >= PC_LOW_STACK_SLOTS)
            return -1;
    }
    pc_stack_chunk_wire_t chunks[PC_LOW_STACK_SLOTS];
    size_t chunk_data_off[PC_LOW_STACK_SLOTS];
    uint8_t want_slot[PC_LOW_STACK_SLOTS];
    memset(want_slot, 0, sizeof(want_slot));
    for (uint32_t c = 0; c < hdr.stack_count; c++) {
        if (pos + sizeof(pc_stack_chunk_wire_t) > len)
            return -1;
        memcpy(&chunks[c], buf + pos, sizeof(chunks[c]));
        pos += sizeof(chunks[c]);
        if (chunks[c].slot >= PC_LOW_STACK_SLOTS)
            return -1;
        if (chunks[c].lo_off < PC_LOW_STACK_GUARD ||
            (uint64_t)chunks[c].lo_off + chunks[c].byte_len > PC_LOW_STACK_SIZE)
            return -1;
        if (pos + chunks[c].byte_len > len)
            return -1;
        chunk_data_off[c] = pos;
        want_slot[chunks[c].slot] = 1;
        pos += chunks[c].byte_len;
    }

    /* Pass 2: ensure all required fiber stack slots are mapped at fixed VAs. */
    uint8_t newly_alloc[PC_LOW_STACK_SLOTS];
    memset(newly_alloc, 0, sizeof(newly_alloc));
    for (uint32_t c = 0; c < hdr.stack_count; c++) {
        int s = (int)chunks[c].slot;
        if (!g_low_stack_used[s]) {
            if (!low_stack_alloc_fixed(s)) {
                for (int k = 0; k < PC_LOW_STACK_SLOTS; k++) {
                    if (newly_alloc[k]) {
                        void *b = (void *)((uintptr_t)PC_LOW_STACK_BASE +
                                           (uintptr_t)k * (uintptr_t)PC_LOW_STACK_SIZE);
                        low_stack_free(b, k);
                    }
                }
                return -1;
            }
            newly_alloc[s] = 1;
        }
    }

    /* Pass 3: commit restore (cannot fail from here on). */
    fiber_reap_dead_stack();
    for (int s = 0; s < PC_LOW_STACK_SLOTS; s++) {
        if (g_low_stack_used[s] && !want_slot[s]) {
            void *b = (void *)((uintptr_t)PC_LOW_STACK_BASE +
                               (uintptr_t)s * (uintptr_t)PC_LOW_STACK_SIZE);
            low_stack_free(b, s);
        }
    }
    for (uint32_t c = 0; c < hdr.stack_count; c++) {
        uintptr_t sbase = (uintptr_t)PC_LOW_STACK_BASE +
                          (uintptr_t)chunks[c].slot * (uintptr_t)PC_LOW_STACK_SIZE;
        memcpy((void *)(sbase + chunks[c].lo_off),
               buf + chunk_data_off[c], chunks[c].byte_len);
    }

    g_nreg = (int)hdr.nreg;
    g_created = hdr.created;
    g_started = hdr.started;
    g_tok_seqctr = hdr.tok_seqctr;
    g_mq_cons_next = (int)(hdr.mq_cons_next & 63u);
    pc_hle_thread_created_count = hdr.hle_created;
    pc_hle_thread_started_count = hdr.hle_started;
    g_tok_field = hdr.tok_field;
    g_ready_seq_ctr = hdr.ready_seq_ctr;
    g_tok_switches = (unsigned long)hdr.tok_switches;
    g_tok_parks = (unsigned long)hdr.tok_parks;
    g_tok_quantum = (unsigned long)hdr.tok_quantum;
    g_tok_valve = (unsigned long)hdr.tok_valve;
    g_tok_waits = (unsigned long)hdr.tok_waits;
    g_tok_revoke = (unsigned long)hdr.tok_revoke;
    g_quantum_epoch = hdr.quantum_epoch;
    g_quantum_clean_epoch = hdr.quantum_clean_epoch;
    g_live_fiber_mask = hdr.live_fiber_mask;
    g_virt_tick = hdr.virt_tick;
    g_ai_last_due = hdr.ai_last_due;
    g_ai_reg_tick = hdr.ai_reg_tick;
    g_snap_jump_total = hdr.snap_jump_total;
    g_cpu_pending_ticks = hdr.cpu_pending_ticks;
    g_wait_ticket_ctr = hdr.wait_ticket_ctr;
    for (int i = 0; i < 64; i++) {
        g_mq_cons[i].mq = (void *)(uintptr_t)hdr.mq_cons[i].mq;
        g_mq_cons[i].who = (hdr.mq_cons[i].who_idx >= 0 && hdr.mq_cons[i].who_idx < PC_MAX_THREADS)
                         ? &g_reg[hdr.mq_cons[i].who_idx] : NULL;
        g_mq_cons[i].field = hdr.mq_cons[i].field;
    }

    for (uint32_t i = 0; i < hdr.nreg; i++) {
        reg_t *r = &g_reg[i];
        pc_reg_wire_t w;
        memcpy(&w, reg_base + (size_t)i * sizeof(w), sizeof(w));
        r->thread = (void *)(uintptr_t)w.thread;
        r->entry = (pc_thread_entry_t)(uintptr_t)w.entry;
        r->arg = (void *)(uintptr_t)w.arg;
        r->pri = w.pri;
        r->spawned = w.spawned;
        r->destroyed = w.destroyed;
        r->exited = w.exited;
        r->seq = w.seq;
        r->noblock_misses = w.noblock_misses;
        r->ready_seq = w.ready_seq;
        r->idle_yielded = w.idle_yielded;
        r->tok_state = w.tok_state;
        r->park_mq = (void *)(uintptr_t)w.park_mq;
        r->park_kind = w.park_kind;
        r->posted_yielded = w.posted_yielded;
        r->park_field0 = w.park_field0;
        r->grant_field = w.grant_field;
        r->tr_grants = w.tr_grants;
        r->tr_parks = w.tr_parks;
        r->tr_yields = w.tr_yields;
        r->tr_quantum_yields = w.tr_quantum_yields;
        r->tr_runlen = w.tr_runlen;
        r->tr_runlen_max = w.tr_runlen_max;
        r->tr_last_release = w.tr_last_release;
        r->wait_kind = w.wait_kind;
        r->tr_park_fields_total = w.tr_park_fields_total;
        r->holder = (void *)(uintptr_t)w.holder;
        r->wait_mq = (void *)(uintptr_t)w.wait_mq;
        r->wait_ticket = w.wait_ticket;
        r->wait_field0 = w.wait_field0;
        r->acquire_ready = w.acquire_ready;
        r->low_stack_slot = w.low_stack_slot;
        r->low_stack_base = (void *)(uintptr_t)w.low_stack_base;
        r->revoke_field = w.revoke_field;
        r->revoke_switches = (unsigned long)w.revoke_switches;
        r->revoke_traced = w.revoke_traced;
        r->fg_seq = w.fg_seq;
        r->ai_slice = w.ai_slice;
        r->saved_sr = w.saved_sr;
        r->ai_slice_tick0 = w.ai_slice_tick0;
        r->ai_slice_wall0 = w.ai_slice_wall0;
        r->ai_slice_snap0 = w.ai_slice_snap0;
        r->ai_slice_due = w.ai_slice_due;
        r->ai_slice_grants0 = w.ai_slice_grants0;
        r->cpu_t0 = 0;
        r->cpu_carry = w.cpu_carry;
        r->join_wait = 0;
        memcpy(r->fiber_ctx, w.fiber_ctx, PC_STATE_FIBER_CTX_N * sizeof(uint64_t));
    }
    for (int i = (int)hdr.nreg; i < PC_MAX_THREADS; i++) {
        reg_t *r = &g_reg[i];
        r->thread = NULL;
        r->entry = NULL;
        r->arg = NULL;
        r->spawned = 0;
        r->destroyed = 0;
        r->exited = 0;
        r->tok_state = 0;
        r->low_stack_slot = -1;
        r->low_stack_base = NULL;
    }

    g_tok_owner = NULL;
    g_tls_self_reg = NULL;
    pc_hle_set_current_thread(NULL);
    return 0;
}

/* CamelCase libultra aliases for the 252 unified retail TUs. */
void osCreateThread(void *t, int id, pc_thread_entry_t entry, void *arg,
                    void *sp, int pri) __attribute__((alias("os_create_thread")));
void osStartThread(void *t) __attribute__((alias("os_start_thread")));
void osStopThread(void *t) __attribute__((alias("os_stop_thread")));
void osDestroyThread(void *t) __attribute__((alias("os_destroy_thread")));
void osYieldThread(void) __attribute__((alias("os_thread_yield")));
int osGetThreadPri(void *t) __attribute__((alias("os_get_thread_pri")));
void osSetThreadPri(void *t, int pri) __attribute__((alias("os_set_thread_pri")));
void __osDequeueThread(void *queue, void *t) __attribute__((alias("os_thread_dequeue")));


