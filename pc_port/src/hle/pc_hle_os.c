/* pc_hle_os.c — Phase 2a OS HLE: snake_case libultra scheduler/interrupt/
 * cache primitives whose ASM bodies live in
 * rom_match/rom_build/asm/nonmatchings/main/os_*.s. These names are the
 * campaign matched-C names (NOT Libultraship's CamelCase API).
 *
 * Functional: interrupt mask ops on the COP0 Status shadow, cache ops as
 * coherent no-ops, thread enqueue/pop transliterated word-for-word.
 * TODO-HLE2B: os_thread_suspend_park / os_dispatch_next_thread perform
 * the guest-visible state updates (saved SR, run-queue pop, running
 * thread, state=RUNNING, Status restore) but cannot perform the guest
 * context switch on the host stack — they warn once and return. Boot of
 * the scheduler is Phase 2b; no Phase-2a smoke exercises them. */
#include "pc_hle.h"
#include "pc_guestmem.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

/* Phase2r T101: host-atomic message-queue operations. Retail has one
 * CPU, so __osDisableInt critical sections in sync_acquire/sync_release
 * make queue field updates (validCount/first/mt/fullqueue) atomic.
 * On host threads os_disable_interrupts is a per-thread shadow no-op,
 * so concurrent recv/send on one queue double-grant mutex tokens:
 * heap_mutex double-grant double-bound a live heap block (drive dest
 * buffer aliased the MusyX stream mutex queue block; T53 byte-swap
 * then corrupted it -> sync_acquire crash, gdb-proven phase2r).
 * sync_acquire/sync_release (T101 bodies) take this recursive lock
 * around queue-field accesses and drop it across the park sleep. */
static pthread_mutex_t pc_queue_mutex;
static pthread_once_t pc_queue_once = PTHREAD_ONCE_INIT;
static void pc_queue_init(void)
{
    pthread_mutexattr_t at;
    pthread_mutexattr_init(&at);
    pthread_mutexattr_settype(&at, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&pc_queue_mutex, &at);
    pthread_mutexattr_destroy(&at);
}
/* [tick-token] weak token hooks (strong defs in pc_hle_thread.c,
 * linked only under PC_PORT_HLE_THREADS; NULL-guarded otherwise). */
extern int pc_hle_token_enabled(void) __attribute__((weak));
extern void pc_hle_token_maybe_quantum(void) __attribute__((weak));
extern int pc_hle_token_park(void *queue_head) __attribute__((weak));
extern void pc_hle_token_on_mesg_posted(void *mq, int is_send) __attribute__((weak));
extern void pc_hle_token_on_noblock_miss(void) __attribute__((weak));
extern int pc_hle_fiber_mode_active(void) __attribute__((weak));
void __attribute__((weak)) pc_hle_idle_forever(void) {
    for (;;)
        usleep(50000);
}
/* Per-thread pc_queue_lock depth: the token quantum may only yield
 * at depth 0 (never while holding the queue lock — a woken guest
 * would block on the lock while owning the token). */
static __thread int pc_queue_depth;
void pc_queue_lock(void)
{
    if (pc_queue_depth == 0 && pc_hle_token_maybe_quantum)
        pc_hle_token_maybe_quantum(); /* [tick-token] coarse quantum */
    if (pc_hle_fiber_mode_active && pc_hle_fiber_mode_active()) {
        pc_queue_depth++;
        return;
    }
    pthread_once(&pc_queue_once, pc_queue_init);
    pthread_mutex_lock(&pc_queue_mutex);
    pc_queue_depth++;
}
void pc_queue_unlock(void)
{
    pc_queue_depth--;
    if (pc_hle_fiber_mode_active && pc_hle_fiber_mode_active())
        return;
    pthread_mutex_unlock(&pc_queue_mutex);
}

/* Guest scheduler structures (OSThread layout, createthread.c):
 *   +0x00 u32 next (guest VA), +0x04 s32 priority, +0x08 u32 queue,
 *   +0x10 u16 state, +0x118 u32 saved SR (context.sr). */
/* __os_global_int_mask is PROVIDE-only in the linker table and absent
 * from the generated data_symbols.S; bind it here at its guest VA. */
__asm__(".globl __os_global_int_mask\n\t.set __os_global_int_mask, 0x40047980\n");

#define COP0_SR_IE_BIT            0x00000001u
#define COP0_SR_EXL_BIT           0x00000002u
#define COP0_SR_IM_MASK           0x0000FF00u
#define COP0_SR_NON_IM_MASK       0xFFFF00FFu
#define OS_THREAD_OFF_STATE       0x10u
#define OS_THREAD_OFF_SAVED_SR    0x118u
#define OS_THREAD_STATE_RUNNING   4u
#define OS_THREAD_STATE_WAITING   8u
#define OS_MESG_NOBLOCK           0
#define OS_MESG_BLOCK             1
#define OS_RUN_QUEUE_VA           0x400479F8u
#define PC_HOST_STACK_POOL_BASE   0x1F800000u
#define PC_HOST_STACK_POOL_END    0x30000000u
#define PC_KUSEG_BASE_VA          0x40000000u
#define PC_KSEG0_BASE_VA          0x80000000u
#define PC_U8_MASK                0xFF

extern uint32_t os_run_queue;          /* data_symbols.S: 0x400479f8 */
extern uint32_t os_running_thread;     /* data_symbols.S: 0x40047a00 */
extern uint32_t __os_global_int_mask;  /* linker table:    0x40047980 */

/* os_disable_interrupts — os_disable_interrupts.s:3-9:
 * SR &= ~2 (clear IE), return old SR & 1. */
uint32_t os_disable_interrupts(void)
{
    /* [tick-token] second quantum chokepoint (sync bodies call this
     * before pc_queue_lock, at depth 0); depth-gated like pc_queue_lock. */
    if (pc_queue_depth == 0 && pc_hle_token_maybe_quantum)
        pc_hle_token_maybe_quantum();
    uint32_t old = pc_hle_status_get();
    pc_hle_status_set(old & ~COP0_SR_EXL_BIT);
    return old & COP0_SR_IE_BIT;
}

/* os_enable_interrupts — os_enable_interrupts.s:3-8: SR |= mask.
 * ASM leaves $v0 untouched (callers do not consume it); we return the
 * previous IE bit for symmetry with the disable path. */
uint32_t os_enable_interrupts(uint32_t mask)
{
    uint32_t old = pc_hle_status_get();
    pc_hle_status_set(old | mask);
    return old & COP0_SR_IE_BIT;
}

/* os_inval_dcache / os_writeback_dcache — os_inval_dcache.s /
 * os_writeback_dcache.s: line-walk cache ops over [addr, addr+len) with
 * a whole-cache path for len >= 0x2000. Host caches are coherent and
 * the guest mirror is host memory: no guest-visible effect. */
void os_inval_dcache(void *addr, int32_t len)
{
    (void)addr;
    (void)len;
}

void os_writeback_dcache(void *addr, int32_t len)
{
    (void)addr;
    (void)len;
}

/* os_thread_enqueue — os_thread_enqueue.s:3-18 word-for-word:
 * walk from list[0] while next.prio >= node.prio (ASM: insert before
 * first node with prio < node.prio... see loop), splice node after the
 * last walked link, node[2] = list. Lists are guest-VA u32 words. */
void os_thread_enqueue(void *list, void *node)
{
    uint32_t *L = (uint32_t *)list;
    uint32_t *N = (uint32_t *)node;
    uint32_t walk = L[0];
    uint32_t after = (uint32_t)(uintptr_t)list;
    int32_t prio = (int32_t)N[1];

    if ((int32_t)((uint32_t *)((uintptr_t)walk))[1] < prio)
        goto insert;
    for (;;) {
        after = walk;
        walk = ((uint32_t *)((uintptr_t)walk))[0];
        if ((int32_t)((uint32_t *)((uintptr_t)walk))[1] >= prio)
            continue;
        break;
    }
insert:
    N[0] = ((uint32_t *)((uintptr_t)after))[0];
    ((uint32_t *)((uintptr_t)after))[0] = (uint32_t)(uintptr_t)node;
    N[2] = (uint32_t)(uintptr_t)list;
}

/* os_thread_pop — os_thread_pop.s:3-6: pops list[0], returns it. */
void *os_thread_pop(void *list)
{
    uint32_t *L = (uint32_t *)list;
    uint32_t t = L[0];
    L[0] = ((uint32_t *)((uintptr_t)t))[0];
    return (void *)(uintptr_t)t;
}

static int g_sched_warned;

/* [pcPortPhase2f TEMP diagnostic] env-gated sampled park backtraces:
 * PC_PARKTRACE=1 enables; PC_PARKTRACE_N overrides sample modulus. */
#include <execinfo.h>
#include <stdlib.h>
void *pc_hle_current_thread_va(void); /* defined below (TLS identity) */
static unsigned long g_park_sample_ctr;
void pc_park_sample_maybe(const char *where)
{
    static int enabled = -1;
    static unsigned mod = 2000;
    if (enabled < 0) {
        const char *e = getenv("PC_PARKTRACE");
        enabled = (e && e[0] && e[0] != '0') ? 1 : 0;
        const char *n = getenv("PC_PARKTRACE_N");
        if (n) {
            unsigned v = (unsigned)atoi(n);
            if (v) {
                mod = v;
            }
        }
    }
    if (!enabled) {
        return;
    }
    /* separate counters: yield spins are ~100x more frequent than parks */
    static unsigned long ctr_yield;
    unsigned long c = (where[0] == 'y')
        ? __sync_add_and_fetch(&ctr_yield, 1)
        : __sync_add_and_fetch(&g_park_sample_ctr, 1);
    if (where[0] == 'y' && mod < 100000) {
        mod = 500000;
    }
    if (c % mod) {
        return;
    }
    void *bt[16];
    int nf = backtrace(bt, 16);
    fprintf(stderr, "[parktrace %s #%lu tid_guest=%p]\n", where, c,
            pc_hle_current_thread_va());
    backtrace_symbols_fd(bt, nf, 2);
    fflush(stderr);
}

extern void pc_hle_pthread_exit(void) __attribute__((weak));
extern void pc_audit_note_oob_material(const char *where, uint32_t idx, uint32_t limit) __attribute__((weak));

void pc_warn_oob_material(const char *where, uint32_t idx, uint32_t limit)
{
    static unsigned s_oob_mat_warns = 0;
    if (pc_audit_note_oob_material) {
        pc_audit_note_oob_material(where, idx, limit);
    }
    if (++s_oob_mat_warns <= 16) {
        fprintf(stderr,
                "[pc_port] WARN OOB material in %s: idx=%u (0x%x) >= limit=%u\n",
                where ? where : "?", idx, idx, limit);
    }
}

static void pc_os_thread_exit(void)
{
    if (pc_hle_pthread_exit) {
        pc_hle_pthread_exit();
    }
    pthread_exit(NULL);
}

/* os_thread_suspend_park (__osEnqueueAndYield) — os_thread_suspend_park.s:
 * running->saved_sr (+0x118) = Status | 2, then the yield tail switches
 * context (in __osEnqueueAndYield_save_regs). HLE2B: state saved, warn. */
void os_thread_suspend_park(void *queue_head)
{
    uint32_t rt = os_running_thread;
    if (rt != 0)
        *(volatile uint32_t *)(pc_guest_ptr(rt) + OS_THREAD_OFF_SAVED_SR) =
            pc_hle_status_get() | COP0_SR_EXL_BIT;
    if (!g_sched_warned) {
        g_sched_warned = 1;
        fprintf(stderr,
                "pc_hle_os: TODO-HLE2B os_thread_suspend_park: guest "
                "context switch not performed (state saved only)\n");
    }
    pc_park_sample_maybe("suspend_park");
    /* [tick-token] mesg park is THE blocking point: T101 dropped
     * pc_queue_lock before this call (sync_acquire/sync_release), so
     * releasing the execution token here is lock-safe. The token
     * park waits for the derived queue condition (or the 2-field
     * safety valve), then reacquires in priority order; the matched
     * recv/send loop re-tests under pc_queue_lock as before. */
    if (pc_hle_token_enabled && pc_hle_token_park &&
        pc_hle_token_enabled() && pc_hle_current_thread_va()) {
        if (pc_hle_token_park(queue_head))
            pc_os_thread_exit(); /* destroyed while parked (B30) */
        {
            extern int pc_hle_self_destroyed(void) __attribute__((weak));
            if (pc_hle_self_destroyed && pc_hle_self_destroyed())
                pc_os_thread_exit();
        }
        return;
    }
    /* Phase 2b: host threads have no guest context switch; poll-sleep
     * lets the matched recv-loop re-test validCount after a send. */
    usleep(500);
    /* Phase3f B30: a destroyed guest thread must actually stop here.
     * T101 drops pc_queue_lock across this park, so exiting now (via
     * the os_destroy_thread join handshake in pc_hle_thread.c) cannot
     * strand the queue lock. Without this the zombie kept consuming
     * its freed EngineTaskRec block after heap reuse. */
    {
        /* weak: pc_hle_thread.c is only linked under PC_PORT_HLE_THREADS */
        extern int pc_hle_self_destroyed(void) __attribute__((weak));
        if (pc_hle_self_destroyed && pc_hle_self_destroyed())
            pc_os_thread_exit();
    }
}

/* os_dispatch_next_thread (__osDispatchThread) — os_dispatch_next_thread.s:
 * pop run queue (0x400479f8), running = popped, *(u16*)(t+0x10) = 4,
 * Status = (saved_sr & 0xFFFF00FF) | (saved_sr & 0xFF00 & mask & 0xFF00),
 * then the restore tail switches context. HLE2B: state set, warn. */
void os_dispatch_next_thread(void)
{
    void *t = os_thread_pop(pc_guest_ptr(OS_RUN_QUEUE_VA));
    uint32_t sr;
    os_running_thread = (uint32_t)(uintptr_t)t;
    *(volatile uint16_t *)(pc_guest_ptr(os_running_thread) + OS_THREAD_OFF_STATE) = OS_THREAD_STATE_RUNNING;
    sr = *(volatile uint32_t *)(pc_guest_ptr(os_running_thread) + OS_THREAD_OFF_SAVED_SR);
    pc_hle_status_set((sr & COP0_SR_NON_IM_MASK) |
                      (sr & COP0_SR_IM_MASK & __os_global_int_mask & COP0_SR_IM_MASK));
    if (!g_sched_warned) {
        g_sched_warned = 1;
        fprintf(stderr,
                "pc_hle_os: TODO-HLE2B os_dispatch_next_thread: guest "
                "context switch not performed (state set only)\n");
    }
}

/* os_thread_cleanup (__osCleanupThread) — os_thread_cleanup.s:3-5 (+
 * fallthrough __osGetSR): osDestroyThread(0) in the delay slot, then
 * return Status. Thread bodies return here via ctx.ra
 * (os_create_thread.c). */
extern void os_destroy_thread(void *t);
uint32_t os_thread_cleanup(void)
{
    os_destroy_thread((void *)0);
    return pc_hle_status_get();
}

/* boot_bss_clear — boot_bss_clear.s: zero len bytes at dst in 16B lines
 * (cache-op + sd $zero body; host memset is the coherent equivalent).
 * Phase 2b: was bound at its guest VA by data_symbols.S (jump into the
 * mirror crashed the boot harness); the bind was removed. */
void boot_bss_clear(void *dst, int32_t len)
{
    if (len > 0)
        memset(dst, 0, (size_t)len);
}

/* Phase 2b boot-path HLE queue (ASM bodies in
 * rom_match/rom_build/asm/nonmatchings/main/<name>.s; surfaced by the
 * boot-exe link census once guest-text binds left data_symbols.S): */
uint32_t __osGetSR(void) {
    return pc_hle_status_get();
} /* mfc0 $2,$12 */
void __osSetSR(uint32_t status) {
    pc_hle_status_set(status);
} /* mtc0 $4,$12 */
void osInvalDCache(void *addr, int32_t len) {
    (void)addr;
    (void)len;
} /* cache ops: host coherent */
void osInvalICache(void *addr, int32_t len) {
    (void)addr;
    (void)len;
}
#ifndef PC_PORT_LUS
void osMapTLB(void *index, void *pm, void *vaddr, void *evenpaddr, void *oddpaddr, void *asid) {
    (void)index;
    (void)pm;
    (void)vaddr;
    (void)evenpaddr;
    (void)oddpaddr;
    (void)asid;
} /* host VM owns TLB; mirror is identity */
#endif
void osMapTLBRdb(void) {
}
int32_t __osProbeTLB(uint32_t vaddr)
{
    /* pcPortPhase2k (T64): the main/overlay segment lives in the
     * KUSEG window [0x40000000,0x80000000), which the guestmem
     * mirror maps identity (memfd offset == VA). Retail TLB probes
     * resolve such a VA to its RAM cell; returning that identity VA
     * here lets osVirtualToPhysical hand device doors (PI DRAM
     * addr) the cell the guest will read back. Previously -1 for
     * every KUSEG buffer: PI DMA into main-BSS buffers (e.g.
     * drive_dir_seg_count @0x4006c1d0) got dram=0xFFFFFFFF, the
     * poller copied to the mirror top, the follow-up size-0 read
     * became a 4 MiB copy wrapping into phys 0 -> heap overwrite
     * -> rc139 (gdb + PI trace proven). Outside the window the
     * mirror has no TLB model, keep -1. */
    if ((vaddr >= PC_HOST_STACK_POOL_BASE && vaddr < PC_HOST_STACK_POOL_END) ||
        (vaddr >= PC_KUSEG_BASE_VA && vaddr < PC_KSEG0_BASE_VA))
        return (int32_t)vaddr;
    return -1;
}
int32_t exception_vector_install_entry(void) {
    return 0;
} /* 1-insn island; host owns vectors */
void mem_fill_byte_fast(void *dst, int32_t byte, int32_t len)   /* memset16/32/64 ladder */
{
    if (len > 0)
        memset(dst, byte & PC_U8_MASK, (size_t)len);
}

/* Host-atomic, 4-byte-slot libultra message-queue HLE (replaces the 4
 * excluded libultra/os/{createmesgqueue,recvmesg,sendmesg,jammesg}.c TUs
 * and retires T27/T60/T101/T83 in queue code). Every OSMesg slot in guest
 * RAM is 4 bytes (u32), matching the N64 ABI; on LP64, writing 4 bytes
 * preserves adjacent guest fields and works identically for both KUSEG/
 * KSEG0 mirror queues and <2 GiB host stack locals (0x20xxxxxx). */
typedef struct {
    uint32_t mtqueue;
    uint32_t fullqueue;
    int32_t  validCount;
    int32_t  first;
    int32_t  msgCount;
    uint32_t msg;
} pc_os_mesg_queue_t;

extern uint32_t msgq_ptr_slot; /* guest __osThreadTail @ 0x400479F0 */
extern void os_start_thread(void *t) __attribute__((weak));
uint32_t pc_hle_running_thread(void);

#ifndef PC_PORT_LUS /* mergeLast8 LUS-link fix: Libultraship provides the CamelCase msgq surface in LUS mode; pc_hle_lus.c provides the snake_case guest-layout surface. Stub builds keep these guest-layout bodies. */
void osCreateMesgQueue(void *mq_in, void *msg_buf, int32_t msg_count)
{
    pc_os_mesg_queue_t *mq = (pc_os_mesg_queue_t *)(uintptr_t)(uint32_t)(uintptr_t)mq_in;
    uint32_t tail_va = (uint32_t)(uintptr_t)&msgq_ptr_slot;
    mq->mtqueue = tail_va;
    mq->fullqueue = tail_va;
    mq->validCount = 0;
    mq->first = 0;
    mq->msgCount = msg_count;
    mq->msg = (uint32_t)(uintptr_t)msg_buf;
}

int32_t osRecvMesg(void *mq_in, void *msg_out, int32_t flags)
{
    pc_os_mesg_queue_t *mq = (pc_os_mesg_queue_t *)(uintptr_t)(uint32_t)(uintptr_t)mq_in;
    void *msg = (void *)(uintptr_t)(uint32_t)(uintptr_t)msg_out;
    uint32_t saveMask = os_disable_interrupts();
    pc_queue_lock();
    while (mq->validCount == 0) {
        if (flags == OS_MESG_NOBLOCK) {
            pc_queue_unlock();
            os_enable_interrupts(saveMask);
            if (pc_queue_depth == 0 && pc_hle_token_on_noblock_miss)
                pc_hle_token_on_noblock_miss();
            return -1;
        }
        {
            uint32_t rt = pc_hle_running_thread();
            if (rt != 0)
                *(volatile uint16_t *)((uint8_t *)(uintptr_t)rt + OS_THREAD_OFF_STATE) = OS_THREAD_STATE_WAITING;
        }
        pc_queue_unlock();
        os_thread_suspend_park(&mq->mtqueue);
        pc_queue_lock();
    }
    if (msg != NULL) {
        uint32_t slot_val = ((volatile uint32_t *)(uintptr_t)mq->msg)[mq->first];
        uintptr_t maddr = (uintptr_t)msg;
        /* On LP64, 8-byte pointer locals on our <2 GiB host stacks (OSMesg*,
         * EngineMsgPacket**, OSIoMesg**, u8**) are 8-byte aligned and must get a
         * zero-extended 64-bit store so upper 32 bits never retain stale stack
         * residue; guest-mirror 32-bit struct fields (>=0x40000000) and 4-byte
         * stack locals (-4(%rbp) in __osPiGetAccess/__osSiGetAccess) get 32-bit
         * stores so adjacent fields / saved %rbp are never touched. */
        if (maddr >= PC_HOST_STACK_POOL_BASE && maddr < PC_HOST_STACK_POOL_END && (maddr & 7u) == 0u)
            *(volatile uint64_t *)msg = (uint64_t)slot_val;
        else
            *(volatile uint32_t *)msg = slot_val;
    }
    mq->first = (mq->first + 1) % mq->msgCount;
    mq->validCount--;
    if (mq->fullqueue != 0 &&
        *(volatile uint32_t *)(uintptr_t)mq->fullqueue != 0 &&
        os_start_thread) {
        os_start_thread(os_thread_pop(&mq->fullqueue));
    }
    pc_queue_unlock();
    os_enable_interrupts(saveMask);
    if (pc_queue_depth == 0 && pc_hle_token_on_mesg_posted)
        pc_hle_token_on_mesg_posted(mq, 0);
    return 0;
}

int32_t osSendMesg(void *mq_in, void *msg_in, int32_t flags)
{
    pc_os_mesg_queue_t *mq = (pc_os_mesg_queue_t *)(uintptr_t)(uint32_t)(uintptr_t)mq_in;
    uint32_t msg_u32 = (uint32_t)(uintptr_t)msg_in;
    uint32_t saveMask = os_disable_interrupts();
    pc_queue_lock();
    while (mq->validCount >= mq->msgCount) {
        if (flags == OS_MESG_BLOCK) {
            uint32_t rt = pc_hle_running_thread();
            if (rt != 0)
                *(volatile uint16_t *)((uint8_t *)(uintptr_t)rt + OS_THREAD_OFF_STATE) = OS_THREAD_STATE_WAITING;
            pc_queue_unlock();
            os_thread_suspend_park(&mq->fullqueue);
            pc_queue_lock();
        } else {
            pc_queue_unlock();
            os_enable_interrupts(saveMask);
            return -1;
        }
    }
    {
        int32_t last = (mq->first + mq->validCount) % mq->msgCount;
        ((volatile uint32_t *)(uintptr_t)mq->msg)[last] = msg_u32;
    }
    mq->validCount++;
    if (mq->mtqueue != 0 &&
        *(volatile uint32_t *)(uintptr_t)mq->mtqueue != 0 &&
        os_start_thread) {
        os_start_thread(os_thread_pop(&mq->mtqueue));
    }
    pc_queue_unlock();
    os_enable_interrupts(saveMask);
    if (pc_queue_depth == 0 && pc_hle_token_on_mesg_posted)
        pc_hle_token_on_mesg_posted(mq, 1);
    return 0;
}

int32_t osJamMesg(void *mq_in, void *msg_in, int32_t flags)
{
    pc_os_mesg_queue_t *mq = (pc_os_mesg_queue_t *)(uintptr_t)(uint32_t)(uintptr_t)mq_in;
    uint32_t msg_u32 = (uint32_t)(uintptr_t)msg_in;
    uint32_t saveMask = os_disable_interrupts();
    pc_queue_lock();
    while (mq->validCount >= mq->msgCount) {
        if (flags == OS_MESG_BLOCK) {
            uint32_t rt = pc_hle_running_thread();
            if (rt != 0)
                *(volatile uint16_t *)((uint8_t *)(uintptr_t)rt + OS_THREAD_OFF_STATE) = OS_THREAD_STATE_WAITING;
            pc_queue_unlock();
            os_thread_suspend_park(&mq->fullqueue);
            pc_queue_lock();
        } else {
            pc_queue_unlock();
            os_enable_interrupts(saveMask);
            return -1;
        }
    }
    mq->first = (mq->first + mq->msgCount - 1) % mq->msgCount;
    ((volatile uint32_t *)(uintptr_t)mq->msg)[mq->first] = msg_u32;
    mq->validCount++;
    if (mq->mtqueue != 0 &&
        *(volatile uint32_t *)(uintptr_t)mq->mtqueue != 0 &&
        os_start_thread) {
        os_start_thread(os_thread_pop(&mq->mtqueue));
    }
    pc_queue_unlock();
    os_enable_interrupts(saveMask);
    if (pc_queue_depth == 0 && pc_hle_token_on_mesg_posted)
        pc_hle_token_on_mesg_posted(mq, 1);
    return 0;
}

#endif /* PC_PORT_LUS msgq bodies (mergeLast8) */

/* Clean host libc wrappers for excluded libultra/libc/{sprintf,string,xprintf}.c */
int32_t fmt_snprintf(char *dst, const char *fmt, ...)
{
    va_list ap;
    int r;
    dst = (char *)(uintptr_t)(uint32_t)(uintptr_t)dst;
    fmt = (const char *)(uintptr_t)(uint32_t)(uintptr_t)fmt;
    va_start(ap, fmt);
    r = vsprintf(dst, fmt, ap);
    va_end(ap);
    return (int32_t)r;
}

void *proutSprintf(void *dst, const char *buf, size_t len)
{
    return (char *)memcpy(dst, buf, len) + len;
}

char *str_char_search(const char *str, int ch)
{
    return strchr((const char *)(uintptr_t)(uint32_t)(uintptr_t)str, ch);
}

uint32_t get_string_length(const char *str)
{
    return (uint32_t)strlen((const char *)(uintptr_t)(uint32_t)(uintptr_t)str);
}

/* Snake_case / CamelCase aliases for unified libultra + game callers. */
#ifndef PC_PORT_LUS /* mergeLast8 LUS-link fix: snake_case msgq surface from pc_hle_lus.c in LUS mode */
void msgq_init(void *mq, void *buf, int32_t cnt) __attribute__((alias("osCreateMesgQueue")));
int32_t sync_acquire(void *mq, void *msg, int32_t flags) __attribute__((alias("osRecvMesg")));
int32_t os_recv_mesg(void *mq, void *msg, int32_t flags) __attribute__((alias("osRecvMesg")));
int32_t sync_release(void *mq, void *msg, int32_t flags) __attribute__((alias("osSendMesg")));
int32_t os_send_mesg(void *mq, void *msg, int32_t flags) __attribute__((alias("osSendMesg")));
int32_t os_jam_mesg(void *mq, void *msg, int32_t flags) __attribute__((alias("osJamMesg")));
int32_t os_queue_send(void *mq, void *msg, int32_t flags) __attribute__((alias("osJamMesg")));
#endif /* PC_PORT_LUS msgq aliases (mergeLast8) */
void *memcpy_tail_wrapper_return_copy_end(void *dst, const char *buf, size_t n)
    __attribute__((alias("proutSprintf")));
uint32_t __osDisableInt(void) __attribute__((alias("os_disable_interrupts")));
uint32_t __osRestoreInt(uint32_t mask) __attribute__((alias("os_enable_interrupts")));
void osWritebackDCache(void *addr, int32_t len) __attribute__((alias("os_writeback_dcache")));
void __osEnqueueThread(void *list, void *node) __attribute__((alias("os_thread_enqueue")));
void *__osPopThread(void *list) __attribute__((alias("os_thread_pop")));
void __osEnqueueAndYield(void *queue_head) __attribute__((alias("os_thread_suspend_park")));
void __osDispatchThread(void) __attribute__((alias("os_dispatch_next_thread")));
uint32_t __osCleanupThread(void) __attribute__((alias("os_thread_cleanup")));

/* Per-host-thread guest identity (pcPortPhase2d, T29): retail has one
 * CPU so the os_running_thread cell always names the caller; host
 * threads need a TLS identity for engine_task_self's roster match.
 * Set by pc_hle_thread.c thread_main; NULL on the main thread and in
 * non-HLE-thread builds (fallback to the guest cell there). */
static __thread void *pc_tls_cur_thread;
void pc_hle_set_current_thread(void *thread) {
    pc_tls_cur_thread = thread;
}
void *pc_hle_current_thread_va(void) {
    return pc_tls_cur_thread;
}

/* Per-thread os_running_thread value for guest reads (phase2m T83):
 * the guest cell keeps the last starter's VA on host threads, so
 * direct cell reads misidentify the caller (dl_chunk_pop's mutex
 * owner check always passed -> concurrent freelist pops raced to
 * NULL). Return this host thread's guest VA, falling back to the
 * cell on the main thread / non-HLE-thread builds. */
uint32_t pc_hle_running_thread(void) {
    void *t = pc_tls_cur_thread;
    return t ? (uint32_t)(uintptr_t)t : os_running_thread;
}

/* Thread census counters (always defined so pc_port_boot links with
 * PC_PORT_HLE_THREADS=OFF; pc_hle_thread.c updates them when ON). */
unsigned pc_hle_thread_created_count;
unsigned pc_hle_thread_started_count;
unsigned pc_hle_threads_created(void) {
    return pc_hle_thread_created_count;
}
unsigned pc_hle_threads_started(void) {
    return pc_hle_thread_started_count;
}
