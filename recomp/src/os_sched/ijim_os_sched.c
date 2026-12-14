/* ijim_v2 — L2 OS_SCHED implementation (lane v2ThreadSpawnW1).
 * See ijim_os_sched.h for the rule provenance; the machine-readable twin of
 * every constant cited here is src/os_sched/os_sched_rules.json, enforced by
 * tests/os_sched/os_provenance_scan.py (ctest `os_provenance`).
 *
 * Determinism: single simulation instance per process (matches exec_core /
 * threads.c). No host time, no host order dependence: every decision reads
 * guest RAM through the production exec_core LD/SD path or the L2 mem
 * chokepoint; nothing in this file iterates host pointers or ASLR-derived
 * values.
 */
#include "os_sched/ijim_os_sched.h"

#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_cp0.h"   /* miIntDeliverS1: field-lawed SR load */
#include "exec_core/ijim_exec_funcs.h"
#include "exec_core/ijim_exec_mem.h"
#include "exec_core/ijim_recomp_contract.h"
#include "l2_substrate/clock.h"
#include "l2_substrate/mem.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* The retail ROM digest ground fact (rom_image.h header banner + guest_image.h;
 * same constant the L1 MD5 gate uses). Re-stated here so the seeder refuses a
 * handle that was not opened through the gate, belt-and-suspenders. */
#define IJIM_OS_RETAIL_MD5 "70de1eab508596b6bbefd168b5d07194"

/* --------------------------------------------------------------------------
 * Witness accumulator (consumed-record digest; printed only on request).
 * ------------------------------------------------------------------------ */
#define OS_WITNESS_MAX 256
static char      g_witness[OS_WITNESS_MAX][128];
static unsigned  g_witness_n;
static uint64_t  g_witness_digest; /* FNV-1a 64 over all witness lines */

static void witness_add(const char *line)
{
    if (g_witness_n < OS_WITNESS_MAX) {
        snprintf(g_witness[g_witness_n], sizeof(g_witness[0]), "%s", line);
        g_witness_n++;
    }
    /* hash the line unconditionally: a dropped line must NOT hide from the
     * digest (a truncated log never becomes silently more digestible). */
    for (const char *p = line; *p; p++) {
        g_witness_digest ^= (uint64_t)(unsigned char)*p;
        g_witness_digest *= 0x100000001B3u;
    }
    /* the newline is part of the record */
    g_witness_digest ^= 0x0Au;
    g_witness_digest *= 0x100000001B3u;
}

static void witness_line(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
static void witness_line(const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    witness_add(buf);
}

uint64_t ijim_os_witness_digest(void) { return g_witness_digest; }

void ijim_os_print_witnesses(void);
void ijim_os_print_witnesses(void)
{
    for (unsigned i = 0; i < g_witness_n; i++)
        printf("  %s\n", g_witness[i]);
    printf("  os-sched witness digest: fnv1a=%016llX rows=%u\n",
           (unsigned long long)g_witness_digest, g_witness_n);
}

/* --------------------------------------------------------------------------
 * Module state (process-global single simulation, by design).
 * ------------------------------------------------------------------------ */
static ijim_os_census_t g_census;
static uint32_t g_sentinel;          /* discovered __osThreadTail VA    */
static char     g_frontier[256];
static ijim_clock_t *g_clock;        /* bound simulated clock (step charge) */
static int      g_walker_emitted;    /* one-shot WALKER-NONCANONICAL-REFUSE
                                      * stdout line per module reset */

ijim_os_result_t ijim_os_sched_bind_clock(ijim_clock_t *clock)
{
    if (!clock) return IJIM_OS_REFUSE_ARG;
    g_clock = clock;
    return IJIM_OS_OK;
}

/* Guest->host GPR move map: the DECLARATION ORDER of the matched struct
 * (rom_build/src/matching/libultra/os/thread.c:32-36: at,v0,v1,a0,a1,a2,a3,
 * t0..t7,s0..s7,t8,t9,gp,sp,s8,ra) paired with the host recomp_context r-
 * indices (ijim_recomp_contract.h:347-350). k0/k1 (r26/r27) are kernel
 * temporaries NEVER present in the retail context layout; r0 is hardwired. */
static const struct { uint32_t off; int host; } g_gpr_map[] = {
    { 0x20u, 1 }, { 0x28u, 2 }, { 0x30u, 3 }, { 0x38u, 4 }, { 0x40u, 5 },
    { 0x48u, 6 }, { 0x50u, 7 }, { 0x58u, 8 }, { 0x60u, 9 }, { 0x68u, 10 },
    { 0x70u, 11 }, { 0x78u, 12 }, { 0x80u, 13 }, { 0x88u, 14 }, { 0x90u, 15 },
    { 0x98u, 16 }, { 0xA0u, 17 }, { 0xA8u, 18 }, { 0xB0u, 19 }, { 0xB8u, 20 },
    { 0xC0u, 21 }, { 0xC8u, 22 }, { 0xD0u, 23 }, { 0xD8u, 24 }, { 0xE0u, 25 },
    { 0xE8u, 28 }, { 0xF0u, 29 }, { 0xF8u, 30 }, { 0x100u, 31 },
};

void ijim_os_sched_reset(void);
void ijim_os_sched_reset(void)
{
    memset(&g_census, 0, sizeof(g_census));
    memset(g_frontier, 0, sizeof(g_frontier));
    g_walker_emitted = 0;         /* named-halt print latch re-arms per world */
    /* witness log + digest persist across a reset: they record what ROM
     * BYTES were consumed this process; ijim_os_sched_reset is about the
     * scheduler census, not the ingestion ledger. */
}

const ijim_os_census_t *ijim_os_sched_census(void) { return &g_census; }
const char *ijim_os_last_frontier(void) { return g_frontier; }

const char *ijim_os_result_name(ijim_os_result_t r)
{
    switch (r) {
    case IJIM_OS_OK:                  return "OS-OK";
    case IJIM_OS_STEP_IDLE:           return "OS-IDLE";
    case IJIM_OS_STEP_ENTERED:        return "OS-ENTERED";
    case IJIM_OS_STEP_FRONTIER:       return "OS-FRONTIER";
    case IJIM_OS_REFUSE_NOT_ACTIVE:   return "OS-REFUSE-NOT-ACTIVE";
    case IJIM_OS_REFUSE_SEED:         return "OS-REFUSE-SEED";
    case IJIM_OS_REFUSE_ARG:          return "OS-REFUSE-ARG";
    }
    return "OS-UNKNOWN-KIND";
}

/* --------------------------------------------------------------------------
 * guest word helpers — the ONE production data path.
 * Host-side inspection uses ijim_exec_ld32/ijim_exec_st32 (LD/SD path: the
 * same production accessors the dev-hook seam patched; alias five-form
 * identity comes for free via ijim_ptr_normalize inside).
 * ------------------------------------------------------------------------ */
static inline uint32_t osg_ld(uint32_t va) {
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
    uint8_t *base = g_ijim_fastmem.rdram;
    if (__builtin_expect(base != NULL, 1)) {
        uint32_t off = va & 0x1FFFFFFFu;
        if (__builtin_expect((off < 0x00800000u) & ((off & 3u) == 0u), 1)) {
            uint32_t v;
            memcpy(&v, base + off, 4u);
            return v;
        }
    }
#endif
    return ijim_exec_ld32((gpr)va);
}
static void     osg_st(uint32_t va, uint32_t v) { ijim_exec_st32((gpr)va, v); }

uint32_t ijim_os_running_thread(void)  { return osg_ld(IJIM_OSG_RUNNING); }
uint32_t ijim_os_active_queue_head(void) { return osg_ld(IJIM_OSG_ACTIVEQUEUE); }
uint32_t ijim_os_runqueue_sentinel_addr(void) { return g_sentinel; }

/* --------------------------------------------------------------------------
 * ROM-author data seeding.
 * ------------------------------------------------------------------------ */
static int rom_word(const ijim_rom_t *rom, uint32_t guest_va, uint32_t *out,
                    uint32_t *file_off_out)
{
    /* DUALSPAN main mapping: console (KSEG0) VA of a canonical 0x4_______
     * address is 0x80000000 | (va & 0x1FFFFFFF); file_off = ram - 0x7FFFF400
     * (rom_image.h DUALSPAN LAW; the same helper L1's PI model uses). */
    uint32_t ram = 0x80000000u | (guest_va & 0x1FFFFFFFu);
    uint32_t off = ijim_dualspan_main_file_off(ram);
    uint8_t b[4];
    if (off + 4u > (uint32_t)rom->size) return -1;
    if (ijim_rom_read(rom, off, b, 4) != 0) return -2;
    *out = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) |
           ((uint32_t)b[2] << 8) | (uint32_t)b[3];
    if (file_off_out) *file_off_out = off;
    return 0;
}

static int seed_one(const ijim_rom_t *rom, uint32_t va)
{
    uint32_t v, off;
    if (rom_word(rom, va, &v, &off) != 0) return -1;
    osg_st(va, v);
    witness_line("os-seed: va=0x%08X file_off=0x%06X val=0x%08X",
                 va, off, v);
    return 1;
}

int ijim_os_seed_rom_globals(const ijim_rom_t *rom)
{
    if (!rom) return -(int)IJIM_OS_REFUSE_ARG;
    if (ijim_exec_mem() == 0 || ijim_exec_context_bound() == 0)
        return -(int)IJIM_OS_REFUSE_SEED;

    /* The caller MUST present an MD5-GATED image; ijim_rom_open is the only
     * supported opener and enforces the retail digest. We re-state the gate
     * here so a hand-built handle can never slip through. */
    if (strcmp(rom->md5_hex, IJIM_OS_RETAIL_MD5) != 0) {
        witness_line("os-seed: REFUSE image MD5 %s is not the retail image",
                     rom->md5_hex);
        return -(int)IJIM_OS_REFUSE_SEED;
    }

    int n = 0;
    /* The OS globals block the adopted bodies READ before any ROM code wrote
     * them (body sites: os_create_thread 0x4003C56C; os_start_thread
     * 0x40041BC0/C80/CAC read runq+running; os_dispatch_next_thread
     * 0x4003CE64 reads __OSGlobalIntMask). Seeding exactly these VAs. */
    const uint32_t block_va = 0x400479F0u;   /* sentinel + runq + actq + running */
    for (uint32_t o = 0; o < 0x14u; o += 4u) {
        int r = seed_one(rom, block_va + o);
        if (r < 0) return -(int)IJIM_OS_REFUSE_SEED;
        n += r;
    }
    int r = seed_one(rom, IJIM_OSG_INTMASK);
    if (r < 0) return -(int)IJIM_OS_REFUSE_SEED;
    n += r;

    /* Verify — do not assume — the two measured invariants. */
    uint32_t mask = osg_ld(IJIM_OSG_INTMASK);
    if (mask != IJIM_OSG_INTMASK_INIT) {
        witness_line("os-seed: REFUSE intmask ROM word 0x%08X != matched "
                     "initialize.c:556 initializer 0x%08X", mask,
                     IJIM_OSG_INTMASK_INIT);
        return -(int)IJIM_OS_REFUSE_SEED;
    }

    /* Discover the run-queue sentinel FROM THE ROM POINTER WORD (not a
     * hardcoded VA) and verify its measured identity, then seed the 8 bytes
     * it points at (already in the block for this image — the follow is
     * generic: it also chains the active-queue head if it differs). */
    uint32_t heads[2] = { osg_ld(IJIM_OSG_RUNQUEUE),
                          osg_ld(IJIM_OSG_ACTIVEQUEUE) };
    for (unsigned i = 0; i < 2; i++) {
        uint32_t h = heads[i];
        if (h == 0) continue;
        uint32_t nx = 0, pr = 0, o1 = 0, o2 = 0;
        if (rom_word(rom, h + IJIM_OST_NEXT, &nx, &o1) != 0 ||
            rom_word(rom, h + IJIM_OST_PRIORITY, &pr, &o2) != 0)
            return -(int)IJIM_OS_REFUSE_SEED;
        osg_st(h + IJIM_OST_NEXT, nx);
        osg_st(h + IJIM_OST_PRIORITY, pr);
        witness_line("os-seed: queue-head 0x%08X sentinel next=0x%08X "
                     "prio=0x%08X", h, nx, pr);
        n += 2;
        if (i == 0) {
            g_sentinel = h;
            if (nx != 0 || (int32_t)pr >= 0) {
                witness_line("os-seed: REFUSE sentinel 0x%08X identity "
                             "next=0x%08X prio=%d (expected next=0, prio<0)",
                             h, nx, (int32_t)pr);
                g_sentinel = 0;
                return -(int)IJIM_OS_REFUSE_SEED;
            }
            witness_line("os-seed: sentinel verified at 0x%08X prio=%d "
                         "(ROM-authored; enqueue-walk terminator)", h,
                         (int32_t)pr);
        }
    }
    return n;
}

/* --------------------------------------------------------------------------
 * Named frontier halt class (walkerFixR184): WALKER-NONCANONICAL-REFUSE.
 * Raised INSTEAD of a blind dereference when the active-chain walker is about
 * to hop onto a link value that fails canonical-node-class admission. Prints
 * ONE self-describing line per module-reset carrying the poisoned link CELL
 * address, its value, the expected anchor/sentinel context and the traversed
 * chain, then records the same event in the last-frontier text, the witness
 * ledger and the census. Refusal semantics are preserved: the caller receives
 * "membership UNPROVEN" and routes OS-REFUSE-NOT-ACTIVE exactly as before;
 * nothing here ever continues silently or writes guest state (cure spec c).
 * ------------------------------------------------------------------------ */
static void walker_noncanonical_halt(uint32_t from_node, uint32_t bad,
                                     uint32_t head, const uint32_t *seen,
                                     unsigned n, uint32_t probe)
{
    g_census.walker_noncanonical_halts++;
    if (!g_walker_emitted) {
        static char wline[768];     /* file-static: deep-chain host-stack law */
        const int cap = (int)sizeof(wline);
        int len = snprintf(wline, (size_t)cap,
                           "WALKER-NONCANONICAL-REFUSE rejected-node=0x%08X "
                           "poison-link-cell=0x%08X(node+0xC TLNEXT) "
                           "link-value=0x%08X "
                           "class-failed=RDRAM-or-TLB-backed-storage "
                           "anchor-head=0x%08X rom-sentinel=0x%08X "
                           "probe-tcb=0x%08X tick=%llu walk-len=%u chain=[",
                           bad, from_node + IJIM_OST_TLNEXT, bad, head,
                           g_sentinel, probe,
                           (unsigned long long)(g_clock ? ijim_clock_now(g_clock)
                                                        : 0), n);
        if (len < 0) len = 0;
        if (len >= cap - 1) len = cap - 2;
        for (unsigned j = 0; j < n && len <= cap - 16; j++) {
            int ad = snprintf(wline + len, (size_t)(cap - len), " 0x%08X",
                              seen[j]);
            if (ad <= 0 || ad >= cap - len) break;
            len += ad;
        }
        snprintf(wline + len, (size_t)(cap - len),
                 "] refusal-route=OS-REFUSE-NOT-ACTIVE");
        printf("%s\n", wline);
        fflush(stdout);             /* survives any later unwind of this step */
        g_walker_emitted = 1;
    }
    snprintf(g_frontier, sizeof(g_frontier),
             "WALKER-NONCANONICAL-REFUSE node=0x%08X cell=0x%08X value=0x%08X "
             "head=0x%08X sentinel=0x%08X",
             bad, from_node + IJIM_OST_TLNEXT, bad, head, g_sentinel);
    witness_line("os-walk: WALKER-NONCANONICAL-REFUSE cell=0x%08X val=0x%08X "
                 "(dereference refused; membership UNPROVEN)",
                 from_node + IJIM_OST_TLNEXT, bad);
}

/* --------------------------------------------------------------------------
 * Cold created-list chain authority (walks __osActiveQueue via tlnext).
 * Since dispatchSemW189 this walk runs ONLY as the COLD FALLBACK of the
 * three-rung membership law below — precisely where retail would still be
 * reading that list (the corpus's sole reader of tlnext after creation is
 * osDestroyThread, destroythread.c:569/573/575; see
 * docs/retailSurviveV_status.md v2 semantic diff). Its walkerFixR184
 * canonical-class gates and WALKER-NONCANONICAL-REFUSE report are retained
 * VERBATIM: validation was narrowed in WHERE it runs, never deleted.
 * TRANSPLANTED TERMINATION LAWS (MATCHED-CORPUS-FIRST provenance; campaign
 * matched twins under rom_build/src/matching/libultra/os/, read-only):
 *   - Chain shape: osCreateThread inserts at the HEAD without walking
 *     (`t->tlnext = __osActiveQueue; __osActiveQueue = t;` createthread.c:579-580).
 *   - NULL-link termination: list consumers stop on a zero link
 *     (`while (succ != 0)` — __osDequeueThread, thread.c:563).
 *   - Tail-sentinel termination: created-thread walks stop AT the ROM tail
 *     node identified by priority == -1 (`while (pred->priority != -1)` —
 *     destroythread.c:572; struct __osThreadTail { OSThread *next; OSPri
 *     priority; } externed in createthread.c:524-528). We terminate on the
 *     ADDRESS IDENTITY discovered and identity-VERIFIED at seed time rather
 *     than re-reading that word: +0xC does not exist inside the tail struct
 *     and following it aliases adjacent .bss data — the exact hazard declared
 *     by the ACTIVE_WALK_BOUND row of src/os_sched/os_sched_rules.json.
 * Circular-list law additions (declared HARNESS guards of the same class as
 * that bound row: a healthy chain NEVER revisits a node because the ROM
 * authors every link under disabled interrupts): revisit of ANY already-seen
 * node — including the anchor head — terminates the walk; self-loop links
 * terminate immediately. Substrate precedents copied verbatim in SHAPE:
 * src/app/main.c adp_all_blocked_signature() `static uint32_t seen[] ... dup
 * -> cycle: cannot prove anything` (~main.c:3802) and runq_probe's
 * sentinel+cycle law (main.c:1926-1933). The walk stays BOUNDED by
 * IJIM_OS_ACTIVE_WALK_MAX and returns NOT-proven at the bound (unchanged).
 *
 * CANONICAL-NODE-CLASS GATE (walkerFixR184 cure for the tick-34.19M wall per
 * docs/supplyTraceQ_status.md): BEFORE dereferencing any fresh link target,
 * the pointer VALUE must pass load-free admission through ijim_mem_translate
 * — the memory-layer chokepoint whose header law is "Every engine pointer
 * MUST pass through this function before translation" (src/l2_substrate/mem.h);
 * its path is provably side-effect-free (base-RDRAM hit resolves directly;
 * otherwise the read-only measured-TLB-table scan runs; the g_tlb_valid counter
 * rides commit edges only — src/l2_substrate/tlb.c), so a HEALTHY walk gains
 * zero guest loads and zero observable counters. A real OSThread block always
 * lives in RDRAM-backed storage (.data/.bss/heap/stack) or in a TLB-mapped
 * overlay window; a value resolving NEITHER is debris, not a thread. Measured
 * poison family (supplyTraceQ182 autopsy): a cell dual-aliased with a frame
 * return-address slot feeds a stamped resume word into tlnext each park
 * cycle; the old blind hop then re-interpreted ROM opcode 0xAFB20028 as a
 * pointer and died on a WIN_CART device-decode refusal at step 34,160,083 /
 * rc=47. Such a candidate now raises WALKER-NONCANONICAL-REFUSE instead and
 * membership reports UNPROVEN — never a blind dereference, never silent
 * continuation, never a patched/stale-written cell (cure spec c/d).
 * ------------------------------------------------------------------------ */
static int active_chain_contains_gated(uint32_t t)
{
    static uint32_t w_seen[IJIM_OS_ACTIVE_WALK_MAX]; /* zero host-stack delta */
    if (t == 0) return 0;
    const uint32_t head = osg_ld(IJIM_OSG_ACTIVEQUEUE);
    uint32_t p = head;
    unsigned n = 0;
    while (p != 0u && p != g_sentinel) {   /* NULL + tail-sentinel terminators */
        if (p == t) return 1;
        for (unsigned j = 0; j < n; j++)
            if (w_seen[j] == p) return 0;  /* circular/anchor revisit: end     */
        if (n >= IJIM_OS_ACTIVE_WALK_MAX) return 0; /* bound reached: NOT proven */
        w_seen[n++] = p;
        uint32_t nxt = osg_ld(p + IJIM_OST_TLNEXT);
        if (nxt == p) return 0;            /* self-loop guard (sentinel alias) */
        if (nxt != 0u && nxt != g_sentinel) {
            uint32_t phys;                 /* admission probe: NO guest load   */
            if (ijim_mem_translate(nxt, &phys) != 0) {
                walker_noncanonical_halt(p, nxt, head, w_seen, n, t);
                return 0;                  /* membership UNPROVEN             */
            }
        }
        p = nxt;
    }
    return 0;
}

/* --------------------------------------------------------------------------
 * RUNG 2 — run-queue NEXT-family walk. __osRunQueue is the queue the ROM's
 * OWN scheduler traffic maintains and reads: osStartThread enqueues with
 * `__osEnqueueThread(&__osRunQueue, t)` immediately after authoring state=
 * RUNNABLE (`startthread.c:567-568`), and every dequeue/pop walks the SAME
 * next(+0)/priority(+4) family (`__osDequeueThread`: `pred = (OSThread*)
 * queue; succ = pred->next; while (succ != 0)` — thread.c:561-563). Termi-
 * nation laws transplanted verbatim from the cold authority above: NULL link
 * (thread.c:563), seed-VERIFIED tail-sentinel ADDRESS identity (the same
 * g_sentinel whose priority==-1 law is destroythread.c:572), cycle/anchor-
 * revisit visited-set + self-loop guards and the IJIM_OS_ACTIVE_WALK_MAX
 * bound (identical harness-guard class). Canonical-class admission via
 * ijim_mem_translate BEFORE any hop onto a fresh link value (walkerFixR184
 * mem.h chokepoint law, src/l2_substrate/mem.h): zero side effects on a
 * healthy walk. A non-canonical link or a guard trip means "NOT PROVEN FROM
 * THIS SOURCE" and FALLS THROUGH to the cold chain authority — never a
 * silent accept, and deliberately NO new named-halt class is invented for a
 * source the pre-cure code never consulted: the final refusal remains the
 * one named route (OS-REFUSE-NOT-ACTIVE).
 * ------------------------------------------------------------------------ */
static int runq_family_contains(uint32_t t)
{
    static uint32_t r_seen[IJIM_OS_ACTIVE_WALK_MAX]; /* zero host-stack delta */
    const uint32_t head = osg_ld(IJIM_OSG_RUNQUEUE);
    uint32_t p = head;
    unsigned n = 0;
    while (p != 0u && p != g_sentinel) {   /* NULL + tail-sentinel terminators */
        if (p == t) return 1;
        for (unsigned j = 0; j < n; j++)
            if (r_seen[j] == p) return 0;  /* circular/anchor revisit: no proof */
        if (n >= IJIM_OS_ACTIVE_WALK_MAX) return 0; /* bound: NOT proven here    */
        r_seen[n++] = p;
        uint32_t nxt = osg_ld(p + IJIM_OST_NEXT);   /* NEXT(+0) family ONLY      */
        if (nxt == p) return 0;                     /* self-loop guard           */
        if (nxt != 0u && nxt != g_sentinel) {
            uint32_t phys;                          /* admission: NO guest load  */
            if (ijim_mem_translate(nxt, &phys) != 0)
                return 0;              /* cold chain authority renders verdict   */
        }
        p = nxt;
    }
    return 0;
}

/* --------------------------------------------------------------------------
 * MEMBERSHIP LAW (dispatchSemW189 cure; spec = docs/retailSurviveV_status.md
 * v2 semantic diff, adopted by orchestrator 2026-11-23). WHY the old hot-
 * path chain walk is gone: the matched corpus touches `tlnext` at exactly
 * TWO sites — the create-push (`t->tlnext = __osActiveQueue;` createthread.
 * c:579) and the destroy-unlink loop (destroythread.c:569/573/575) — so in
 * retail law the created-thread list is a COLD structure that NO dispatch
 * decision ever reads (tlprev does not exist; all scheduler traffic rides
 * the next/prev family above). Our pre-cure is_active walked that chain on
 * EVERY membership query on the dispatch path (main.c consumers + the step/
 * ctx gates below); when one guest stack-depth excursion stamped a resume
 * word into one tlnext cell (docs/poisonWitS_status.md: single store tick
 * 34,186,508 val=0x40036DA8 into cell 0x400534BC), our HOT path died at
 * tick 34,186,512 on a link RETAIL NEVER READS THERE (verdict RETAIL_NEVER_
 * EXCURSIONS). Three faithful authorities, cheapest first; each cites its
 * own corpus law:
 *   RUNG 1 DISPATCH IDENTITY — t == __osRunningThread AND t's OWN state
 *     half-word decodes to a lifecycle value. The guest body pair writes
 *     are ONE atomic ROM act for every thread that ever runs: os_dispatch_
 *     next_thread @0x4003CE44-0x4003CE5C "sw $v0,0x7A00; sh 4,0x10" installs
 *     BOTH the running pointer AND state=RUNNING(1<<2) into the TCB itself
 *     (src/os_sched/os_sched_rules.json behavior rule "dispatch selects the
 *     run-queue HEAD"; stopthread.c:562 case twin of the same literal). The
 *     corpus routes decisions on exactly this pair WITHOUT any list consul-
 *     tation: `if (t == __osRunningThread)` decides control flow at
 *     destroythread.c:581; `else if (t->state != (1 << 0))` decides dequeue
 *     routing from the state field alone at destroythread.c:565. Lifecycle
 *     values are authored ONLY by matched bodies: STOPPED(1<<0) createinit
 *     createthread.c:576 / re-stop stopthread.c:568; RUNNABLE(1<<1) start-
 *     thread.c:567/572; RUNNING(1<<2) the dispatch body above; WAITING(1<<3)
 *     recvmesg.c:568 / startthread.c:575. A fabricated blob must forge BOTH
 *     halves (the guest-maintained global pointer AND the block's own +0x10
 *     decode) to pass; any other decode (zero/garbage/multi-bit) is NOT a
 *     refusal here — it falls through so the cold authority renders the
 *     named verdict (defense-in-depth should aliasing ever corrupt a state
 *     cell). The identity candidate passes load-free canonical-class admis-
 *     sion BEFORE its state word is read: no new raise vector exists here.
 *   RUNG 2 RUN-QUEUE FAMILY — see runq_family_contains() provenance above.
 *   COLD FALLBACK — the ENTIRE walkerFixR184 gated created-list walk verba-
 *     tim (canonical-class gate + WALKER-NONCANONICAL-REFUSE report intact),
 *     consulted ONLY when both fast rungs fail to prove membership. Cure
 *     spec clause (b): the chain's WHERE narrowed, validation not deleted.
 * REFUSAL DOCTRINE PRESERVED (clause c): unproven => return 0 and callers
 * route OS-REFUSE-NOT-ACTIVE exactly as before (fixtures B1/B3 pin the
 * fabricated-blob refusals); nothing writes a guest cell; the depth-excursion
 * ROOT cause stays owned by sister lane depthTraceX190 (clause d out-of-
 * scope) — this law only stops our scheduler from reading the collision.
 * ------------------------------------------------------------------------ */
int ijim_os_thread_is_active(uint32_t t)
{
    if (t == 0u) return 0;

    /* RUNG 1 — dispatch identity + own lifecycle state word. */
    if (t == osg_ld(IJIM_OSG_RUNNING)) {
        uint8_t *fast_ram = g_ijim_fastmem.rdram;
        uint32_t toff = t & 0x1FFFFFFFu;
        if (__builtin_expect(fast_ram != NULL && (toff + 0x130u) <= 0x00800000u && (toff & 3u) == 0u, 1)) {
            uint32_t sw;
            memcpy(&sw, fast_ram + toff + IJIM_OST_STATE, 4u);
            const uint32_t st = (sw >> 16) & 0xFFFFu;
            if (st == IJIM_OSS_STOPPED  || st == IJIM_OSS_RUNNABLE ||
                st == IJIM_OSS_RUNNING  || st == IJIM_OSS_WAITING)
                return 1;
        } else {
            uint32_t phys;                     /* admission probe: NO guest load   */
            if (ijim_mem_translate(t, &phys) == 0) {
                const uint32_t st = (osg_ld(t + IJIM_OST_STATE) >> 16) & 0xFFFFu;
                if (st == IJIM_OSS_STOPPED  || st == IJIM_OSS_RUNNABLE ||
                    st == IJIM_OSS_RUNNING  || st == IJIM_OSS_WAITING)
                    return 1;                  /* ROM-authored running+state pair  */
            }
        }
    }

    /* RUNG 2 — __osRunQueue NEXT-family walk (the family retail dispatch reads). */
    if (runq_family_contains(t)) return 1;

    /* COLD FALLBACK — gated created-chain authority (walkerFixR gates live). */
    return active_chain_contains_gated(t);
}

/* --------------------------------------------------------------------------
 * Context move. Big-endian u64: HI word at OFF, LO word at OFF+4 (measured
 * shape: adopted os_create_thread 0x4003C4C0/4C4 write the arg pair as
 * hi@0x38, lo@0x3C; 0x4003C4EC/4E8 write sp-16 as hi@0xF0, lo@0xF4).
 * ------------------------------------------------------------------------ */
static uint64_t osc_ld64(uint32_t base, uint32_t off)
{
    uint64_t hi = osg_ld(base + off);
    uint64_t lo = osg_ld(base + off + 4u);
    return (hi << 32) | lo;
}
static void osc_st64(uint32_t base, uint32_t off, uint64_t v)
{
    osg_st(base + off, (uint32_t)(v >> 32));
    osg_st(base + off + 4u, (uint32_t)(v & 0xFFFFFFFFu));
}

ijim_os_result_t ijim_os_ctx_load(uint32_t t)
{
    ijim_exec_context_t *bound = ijim_exec_context_bound();
    if (!bound) return IJIM_OS_REFUSE_ARG;
    if (!ijim_os_thread_is_active(t)) {
        witness_line("os-refuse: ctx_load of thread 0x%08X NOT on the "
                     "__osActiveQueue chain (fabricated blob refused)", t);
        g_census.refuses_not_active++;
        return IJIM_OS_REFUSE_NOT_ACTIVE;
    }
    recomp_context *ctx = &bound->ctx;
    uint8_t *fast_ram = g_ijim_fastmem.rdram;
    uint32_t toff = t & 0x1FFFFFFFu;
    if (__builtin_expect(fast_ram != NULL && (toff + 0x130u) <= 0x00800000u && (toff & 3u) == 0u, 1)) {
        const uint8_t *p = fast_ram + toff;
#define OS_LD64_FAST(off) ({ \
        uint32_t _hi, _lo; \
        memcpy(&_hi, p + (off), 4u); \
        memcpy(&_lo, p + (off) + 4u, 4u); \
        ((uint64_t)_hi << 32) | (uint64_t)_lo; })
        ctx->r1  = OS_LD64_FAST(0x20u); ctx->r2  = OS_LD64_FAST(0x28u);
        ctx->r3  = OS_LD64_FAST(0x30u); ctx->r4  = OS_LD64_FAST(0x38u);
        ctx->r5  = OS_LD64_FAST(0x40u); ctx->r6  = OS_LD64_FAST(0x48u);
        ctx->r7  = OS_LD64_FAST(0x50u); ctx->r8  = OS_LD64_FAST(0x58u);
        ctx->r9  = OS_LD64_FAST(0x60u); ctx->r10 = OS_LD64_FAST(0x68u);
        ctx->r11 = OS_LD64_FAST(0x70u); ctx->r12 = OS_LD64_FAST(0x78u);
        ctx->r13 = OS_LD64_FAST(0x80u); ctx->r14 = OS_LD64_FAST(0x88u);
        ctx->r15 = OS_LD64_FAST(0x90u); ctx->r16 = OS_LD64_FAST(0x98u);
        ctx->r17 = OS_LD64_FAST(0xA0u); ctx->r18 = OS_LD64_FAST(0xA8u);
        ctx->r19 = OS_LD64_FAST(0xB0u); ctx->r20 = OS_LD64_FAST(0xB8u);
        ctx->r21 = OS_LD64_FAST(0xC0u); ctx->r22 = OS_LD64_FAST(0xC8u);
        ctx->r23 = OS_LD64_FAST(0xD0u); ctx->r24 = OS_LD64_FAST(0xD8u);
        ctx->r25 = OS_LD64_FAST(0xE0u); ctx->r28 = OS_LD64_FAST(0xE8u);
        ctx->r29 = OS_LD64_FAST(0xF0u); ctx->r30 = OS_LD64_FAST(0xF8u);
        ctx->r31 = OS_LD64_FAST(0x100u);
        ctx->hi  = OS_LD64_FAST(IJIM_OSC_HI);
        ctx->lo  = OS_LD64_FAST(IJIM_OSC_LO);
#undef OS_LD64_FAST
        uint32_t sr_w;
        memcpy(&sr_w, p + IJIM_OSC_SR, 4u);
        ijim_exec_cp0_status_write(ctx, sr_w);
        ijim_exec_cp0_eret_restore_ie_from_exl();
        return IJIM_OS_OK;
    }
    for (unsigned i = 0; i < sizeof(g_gpr_map)/sizeof(g_gpr_map[0]); i++) {
        uint64_t v = osc_ld64(t, g_gpr_map[i].off);
        switch (g_gpr_map[i].host) {
#define OS_R(n) case n: ctx->r##n = v; break;
        OS_R(1)  OS_R(2)  OS_R(3)  OS_R(4)  OS_R(5)  OS_R(6)  OS_R(7)
        OS_R(8)  OS_R(9)  OS_R(10) OS_R(11) OS_R(12) OS_R(13) OS_R(14)
        OS_R(15) OS_R(16) OS_R(17) OS_R(18) OS_R(19) OS_R(20) OS_R(21)
        OS_R(22) OS_R(23) OS_R(24) OS_R(25) OS_R(28) OS_R(29) OS_R(30)
        OS_R(31)
#undef OS_R
        default: break; /* map above is exhaustive by construction */
        }
    }
    ctx->hi = osc_ld64(t, IJIM_OSC_HI);
    ctx->lo = osc_ld64(t, IJIM_OSC_LO);
    /* miIntDeliverS1: T_CONTEXT.sr -> machine Status must ride the SAME field
     * law as the ROM's own mtc0 (reserved bits keep their prior machine value).
     * [ie13] J-A follow-through: every context word this latch loads was
     * authored by an organic chain whose LAST act before the thread ran was the
     * guest-authored mtc0(@0x4003CE90)+recomp_cp0_eret(@0x4003CFBC) pair inside
     * dispatch. A host re-latch of the raw pre-RFE word would undo the RFE's
     * IE<-EXL-carrier restore (silicon never runs with the carrier left set),
     * so after the masked write we replay the exported RFE-restore half. The
     * pre-fix FF0x writers this guard replaced stay refused via the mask. */
    ijim_exec_cp0_status_write(ctx, osg_ld(t + IJIM_OSC_SR));
    ijim_exec_cp0_eret_restore_ie_from_exl();
    /* DECLARED NOT-MOVED: the FP register save area (thread.c:40-41 packs 16
     * __OSfp pairs) has no 1-1 contract twin for this substrate's f_odd
     * mechanism (declared UNKNOWN; the bodies executed on this surface —
     * verified by grep — touch NO float). mips3_float_mode is NOT re-derived
     * from context.fpcsr (that bit mapping is NOT established by any cited
     * source); it stays at the boot-model value. */
    (void)osg_ld(t + IJIM_OSC_FPCSR); /* read-only witness of the field      */
    return IJIM_OS_OK;
}

/* ---- [ieContractJH398 r4300SavedSrCarrierLaw] ----------------------------
 * THE SAVED-SR CARRIER CONTRACT (architectural law + corpus proof + MEASURED
 * poison evidence; ZERO-KNOB compiled-in):
 *
 * ARCHITECTURAL CONTRACT. On the MIPS R4300i family, exception ENTRY shifts
 * Status as EXL <- oldIE, IE <- 0, and RETURN (RFE/ERET) swaps back:
 * IE <- EXL-carrier, EXL <- 0. Consequently every context word a handler-era
 * save persists carries the thread's interrupt-ENABLE state in bit1 (the EXL
 * carrier), never in bit0 -- silicon has no other shape to offer inside an
 * accepted exception (entry gate proves oldIE==1, so the carrier lands SET).
 * This substrate already implements exactly that pair at its CPU seams:
 * ijim_exec_cp0_take_pending_exception() `(st & ~0x3u) | ((st & 0x1u) ? 0x2u
 * : 0u)` and rfe_restore_ie_from_exl() `(st & ~0x3u) | ((st >> 1) & 1u)`
 * (src/exec_core/ijim_exec_cp0.c, [ie13] J-A law block). ~/git_repos/ares
 * (READ-ONLY reference, code never copied) vendors cpu/exceptions.cpp trigger()
 * (:18-22 sets exceptionLevel WITHOUT shifting IE) and interpreter-scc.cpp
 * ERET (:295-303 clears exceptionLevel WITHOUT consuming the carrier): ares
 * models IE/EXL as INDEPENDENT fields and therefore neither authors nor
 * consumes carriers; it is NOT the authority for this contract. The authority
 * implemented here is the R4300i entry-shift/RFE round-trip itself -- which
 * THIS ROM demonstrably depends on:
 * CORPUS PROOF. rom_build/src/matching/libultra/os/thread.c:38 declares the
 * context word `u32 sr` (= T_CONTEXT+IJIM_OSC_SR 0x118, os_sched_rules.json
 * OSC_FIELD_SR). The ROM-authored park/save chain forces the carrier by hand
 * because it runs with interrupts masked: `mfc0 $t0,Status` @0x4003CCF4 ->
 * `ori $t0,$t0,0x2` @0x4003CCFC -> `sw $t0,0x118($a1)` @0x4003CD00 (emitted
 * gen/recomp/ijim_game.c); measured parked words are FF02/FF03-class. Every
 * wake composes that word BACK through lw $k1,[TCB+0x118] @0x4003CE68 ->
 * IMR-mask ANDs (@0x4003CE78-CE8C, bits0/1 pass through UNMASKED against
 * __OSGlobalIntMask 0x40047980) -> mtc0 Status @0x4003CE90 -> guest-authored
 * eret @0x4003CFBC swapping IE <- EXL. A saved word whose bit1 is CLEAR while
 * bit0 carries the enable therefore restores IE = 0 PERMANENTLY for any thread
 * that executes no further cp0 instruction.
 * MEASURED POISON (this lane, leg jh_measA, docs/ieContractJH398_impl_*.md):
 * the readyPreemptRB392 interrupt-return epilogue persists the victim's file
 * AFTER the cy289 A2-INPLACE shadow-era restore has ALREADY unwound the entry
 * shift from ctx->status_reg (live SR back to pre-take FF0{0,1}-class, EXL=0).
 * Persisting THAT raw value breaks the contract above. [jhIE398] evidence: a
 * STORE row FF02 -> 0xFF01(carrier-missing) stamped t=10,957,626 == INT-
 * MIDBODY-PREEMPT #1 tick byte-exactly; the terminal poison heartbeat-bisected
 * inside beats [119,000,497..120,000,502] around PREEMPT #4 (victim=0x800AF2E8,
 * tick=119,874,191 -- sole actor on cell 0xAF400 in-window); DECISION
 * t=119,874,630 samples word118=0x0000FF01(IE1/EXL0 carrier=0) with live
 * SR=0xFF00 -- and every subsequent sampled SR stays 0xFF00 with pend=0x0004
 * unadmittable forever (the [gdGD321]/wakeQuiesceDW393 §3.2 L2 signature).
 * THE CURE below re-applies the SAME entry-shift law at this persistence seam
 * when (and only when) saving an INTERRUPTED owner: the persisted word takes
 * the shape silicon's OSIntEntry-era save would author -- carrier(bit1) <-
 * (EXL or IE), IE(bit0) <- 0. Zero fabricated data: it is a pure bit-position
 * correction of real machine state under already-implemented CPU law; zero
 * guest-value pokes (the ONLY change is WHAT the host persister stores where
 * it already legitimately stored); zero scheduling input; zero new edges. */
static uint32_t osc_sr_carrier_of(uint32_t st)
{
    const uint32_t carrier = ((st >> 1) | st) & 0x1u;   /* enabled iff EXL|IE */
    return (st & ~0x3u) | (carrier ? 0x2u : 0u);        /* EXL<-carrier; IE<-0*/
}

static ijim_os_result_t ctx_save_core(uint32_t t, int interrupted_owner)
{
    ijim_exec_context_t *bound = ijim_exec_context_bound();
    if (!bound) return IJIM_OS_REFUSE_ARG;
    if (!ijim_os_thread_is_active(t)) {
        g_census.refuses_not_active++;
        return IJIM_OS_REFUSE_NOT_ACTIVE;
    }
    const recomp_context *ctx = &bound->ctx;
    uint8_t *fast_ram = g_ijim_fastmem.rdram;
    uint32_t toff = t & 0x1FFFFFFFu;
    uint32_t swpa = g_ijim_fastmem.store_watch_pa;
    int watch_overlap = (swpa >= toff && swpa < toff + 0x130u);
    if (__builtin_expect(fast_ram != NULL && !watch_overlap &&
                         (toff + 0x130u) <= 0x00800000u && (toff & 3u) == 0u, 1)) {
        uint8_t *p = fast_ram + toff;
#define OS_ST64_FAST(off, val) do { \
        uint64_t _v = (val); \
        uint32_t _hi = (uint32_t)(_v >> 32); \
        uint32_t _lo = (uint32_t)_v; \
        memcpy(p + (off), &_hi, 4u); \
        memcpy(p + (off) + 4u, &_lo, 4u); \
    } while (0)
        OS_ST64_FAST(0x20u, ctx->r1);  OS_ST64_FAST(0x28u, ctx->r2);
        OS_ST64_FAST(0x30u, ctx->r3);  OS_ST64_FAST(0x38u, ctx->r4);
        OS_ST64_FAST(0x40u, ctx->r5);  OS_ST64_FAST(0x48u, ctx->r6);
        OS_ST64_FAST(0x50u, ctx->r7);  OS_ST64_FAST(0x58u, ctx->r8);
        OS_ST64_FAST(0x60u, ctx->r9);  OS_ST64_FAST(0x68u, ctx->r10);
        OS_ST64_FAST(0x70u, ctx->r11); OS_ST64_FAST(0x78u, ctx->r12);
        OS_ST64_FAST(0x80u, ctx->r13); OS_ST64_FAST(0x88u, ctx->r14);
        OS_ST64_FAST(0x90u, ctx->r15); OS_ST64_FAST(0x98u, ctx->r16);
        OS_ST64_FAST(0xA0u, ctx->r17); OS_ST64_FAST(0xA8u, ctx->r18);
        OS_ST64_FAST(0xB0u, ctx->r19); OS_ST64_FAST(0xB8u, ctx->r20);
        OS_ST64_FAST(0xC0u, ctx->r21); OS_ST64_FAST(0xC8u, ctx->r22);
        OS_ST64_FAST(0xD0u, ctx->r23); OS_ST64_FAST(0xD8u, ctx->r24);
        OS_ST64_FAST(0xE0u, ctx->r25); OS_ST64_FAST(0xE8u, ctx->r28);
        OS_ST64_FAST(0xF0u, ctx->r29); OS_ST64_FAST(0xF8u, ctx->r30);
        OS_ST64_FAST(0x100u, ctx->r31);
        OS_ST64_FAST(IJIM_OSC_HI, ctx->hi);
        OS_ST64_FAST(IJIM_OSC_LO, ctx->lo);
#undef OS_ST64_FAST
        uint32_t sr_w = interrupted_owner
                            ? osc_sr_carrier_of(ctx->status_reg)
                            : ctx->status_reg;
        memcpy(p + IJIM_OSC_SR, &sr_w, 4u);
        return IJIM_OS_OK;
    }
    for (unsigned i = 0; i < sizeof(g_gpr_map)/sizeof(g_gpr_map[0]); i++) {
        uint64_t v = 0;
        switch (g_gpr_map[i].host) {
#define OS_R(n) case n: v = ctx->r##n; break;
        OS_R(1)  OS_R(2)  OS_R(3)  OS_R(4)  OS_R(5)  OS_R(6)  OS_R(7)
        OS_R(8)  OS_R(9)  OS_R(10) OS_R(11) OS_R(12) OS_R(13) OS_R(14)
        OS_R(15) OS_R(16) OS_R(17) OS_R(18) OS_R(19) OS_R(20) OS_R(21)
        OS_R(22) OS_R(23) OS_R(24) OS_R(25) OS_R(28) OS_R(29) OS_R(30)
        OS_R(31)
#undef OS_R
        default: break;
        }
        osc_st64(t, g_gpr_map[i].off, v);
    }
    osc_st64(t, IJIM_OSC_HI, ctx->hi);
    osc_st64(t, IJIM_OSC_LO, ctx->lo);
    osg_st(t + IJIM_OSC_SR, interrupted_owner
           ? osc_sr_carrier_of(ctx->status_reg)          /* R4300i entry shape */
           : ctx->status_reg);                           /* raw handler-era era*/
    return IJIM_OS_OK;
}

/* Raw persist: correct ONLY when the live Status ALREADY carries the enabled
 * state in EXL (a genuine handler-era save). No caller on this tree may use it
 * for an INTERRUPTED owner -- see ijim_os_ctx_save_interrupted. */
ijim_os_result_t ijim_os_ctx_save(uint32_t t) { return ctx_save_core(t, 0); }

/* [ieContractJH398] The OSIntEntry-twin persistence seam for threads being
 * saved because an ACCEPTED interrupt preempted them (the accept gate proved
 * oldIE==1 at take time): persists under the R4300i exception-entry shape
 * EXL <- oldIE / IE <- 0 even where our nested-delivery route has already
 * shadow-restored the pre-take Status onto the live file. */
ijim_os_result_t ijim_os_ctx_save_interrupted(uint32_t t)
{ return ctx_save_core(t, 1); }

uint32_t ijim_os_ctx_pc(uint32_t t)
{
    if (!ijim_os_thread_is_active(t)) {
        g_census.refuses_not_active++;
        return 0u;
    }
    return osg_ld(t + IJIM_OSC_PC);
}

/* --------------------------------------------------------------------------
 * [readyPreemptRB392] HOST-MIRRORED INTERRUPT-RETURN PRIORITY PREEMPTION.
 * Owner sanction 2026-11-26 (header law comment): pure ROM priority preemption
 * at interrupt return. Store-for-store twin of THREE emitted ground-truth
 * bodies, composed in host C because this ROM carries the OSIntEntry/OSIntExit
 * halves only inside exception extents whose tails our nested-delivery route
 * never re-enters (measured readyPreemptRB392 rb_measA: CMP@0x4003CB70 /
 * ISLAND@0x4003CE94 / ERET-body@0x4003CF78 charge taps ZERO hits across a
 * full 121.5M-tick boot while mode-(ii) INPLACE resumptions kept returning
 * the pri-10 spinner over its READY pri-122 audio daemon on __osRunQueue):
 *   L_4003CB88            priority compare  (victim+4 vs head+4, signed)
 *   os_thread_enqueue     @0x4003CDEC  __osEnqueueThread(&__osRunQueue,victim)
 *   os_dispatch_next_thread @0x4003CE44 pop + sw __osRunningThread + sh
 *                           RUNNING(1<<2),0x10($v0)
 * The island-side context restore (@CE94.. mtc0 EPC<-TCB+0x11C, Status fold)
 * is DECLARED carried by the proven STEP-driver ctx_load law (miIntDeliverS1
 * masked Status write + RFE IE replay), exactly as every organic dispatch
 * handoff already resumes from guest-authored TCB words. NOT-ACTIVE victims
 * and any anomaly bail with ZERO writes BEFORE the first store.          */
static unsigned long long g_preempt_evals, g_preempt_runs;

void ijim_os_preempt_census(unsigned long long *evals, unsigned long long *runs)
{
    if (evals) *evals = g_preempt_evals;
    if (runs)  *runs  = g_preempt_runs;
}

int ijim_os_interrupt_return_preempt(uint32_t victim_tcb, uint32_t taken_pc)
{
    const uint32_t victim = victim_tcb;
    if (victim == 0u || victim == g_sentinel || g_sentinel == 0u) return 0;
    const uint32_t head = osg_ld(IJIM_OSG_RUNQUEUE);
    g_preempt_evals++;
    /* Empty run queue: the retail epilogue would self-dispatch the victim —
     * observably today's INPLACE resume. Declared-equivalent zero-write NO. */
    if (head == 0u || head == g_sentinel) return 0;

    /* ---- L_4003CB88 twin: SIGNED priority compare (retail slt semantics). */
    const int32_t hpri = (int32_t)osg_ld(head + IJIM_OST_PRIORITY);
    const int32_t vpri = (int32_t)osg_ld(victim + IJIM_OST_PRIORITY);
    if (!(hpri > vpri)) {
        /* Retail else-branch prepends the victim then dispatches that same
         * victim back out of the head cell: an identity-preserving round
         * trip. Declared equivalent to today's byte-exact INPLACE world. */
        return 0;
    }
    /* Strictly-better head queued READY by the GUEST's own wake bodies —
     * preempting it is hardware law, not fairness invention. */

    /* ---- OSIntEntry-twin save BEFORE any queue mutation (bails are still
     * zero-write): full machine file + context.pc <- the PC it took.
     * [ieContractJH398 r4300SavedSrCarrierLaw] the SR word persists through
     * the INTERRUPTED-owner entry: this epilogue runs AFTER the cy289 shadow-
     * era restore unwound the CPU entry shift off the live file, so the raw
     * persist measured FF01-carrier-missing poison (leg jh_measA STORE row at
     * PREEMPT #1 tick byte-exact; terminal poison at PREEMPT #4 -> compose at
     * PROV-DECISION 119,874,630 -> IE dead at 0xFF00). The interrupted twin
     * re-applies the R4300i entry shape EXL<-carrier / IE<-0 at persistence,
     * exactly what silicon's in-handler OSIntCtxSave authors.               */
    if (!ijim_os_thread_is_active(victim)) return 0;   /* RUNG-gate, no write */
    if (ijim_os_ctx_save_interrupted(victim) != IJIM_OS_OK) return 0;
    osg_st(victim + IJIM_OSC_PC, taken_pc);            /* mtc0 EPC twin word  */

    /* ---- __osEnqueueThread(&__osRunQueue, victim) verbatim (@0x4003CDEC):
     * walk while node.pri >= victim.pri (ties keep FIFO-after-equal), stop
     * at first strictly-lower-priority node / sentinel / NULL; insert.     */
    uint32_t prev_cell = IJIM_OSG_RUNQUEUE;
    uint32_t node = osg_ld(prev_cell);
    unsigned hops = 0u;
    while (node != 0u && node != g_sentinel && hops < 64u &&
           (int32_t)osg_ld(node + IJIM_OST_PRIORITY) >= vpri) {
        prev_cell = node;
        const uint32_t nx = osg_ld(node + IJIM_OST_NEXT);
        if (nx == node) return 0;          /* self-loop anomaly: never seen,
                                            * never authored a store yet     */
        node = nx;
        hops++;
    }
    if (hops >= 64u) return 0;             /* unbounded-chain anomaly guard  */
    osg_st(victim + IJIM_OST_NEXT, node);              /* sw t8,0($a1)       */
    osg_st(prev_cell, victim);                         /* sw $a1,0($t9)      */
    osg_st(victim + IJIM_OST_QUEUE, IJIM_OSG_RUNQUEUE);/* sw $a0,8($a1) delay*/

    /* ---- __osDispatchThread stores verbatim (@0x4003CE44..@0x4003CE5C).
     * The head can only be the pre-existing better candidate: the victim
     * was inserted AFTER every node with pri >= vpri and hpri > vpri.     */
    const uint32_t chosen = osg_ld(IJIM_OSG_RUNQUEUE);
    if (chosen == 0u || chosen == g_sentinel || chosen == victim) {
        /* Cannot happen after a successful insert above; if RAM disagrees
         * with the model mid-sequence, refuse rather than half-dispatch.   */
        return 0;
    }
    osg_st(IJIM_OSG_RUNQUEUE, osg_ld(chosen + IJIM_OST_NEXT)); /* sw t9,0(a0) */
    osg_st(IJIM_OSG_RUNNING, chosen);                     /* sw v0,7A00(at)   */
    /* sh t0(=1<<2),0x10(v0): big-endian halfword at +0x10 == u32-view
     * rewrite of the UPPER half only; the lower half keeps its bytes.     */
    osg_st(chosen + IJIM_OST_STATE,
           (osg_ld(chosen + IJIM_OST_STATE) & 0xFFFFu) |
           ((uint32_t)IJIM_OSS_RUNNING << 16u));
    g_preempt_runs++;
    return 1;
}

/* --------------------------------------------------------------------------
 * The cooperative step. Selection authority = guest RAM ONLY (the ROM bodies
 * maintain it); the host clock is charged a FIXED cadence quantum and is
 * NEVER consulted for a decision (SIMULATED-CLOCK LAW + "interleaving is
 * reproducible from tick state alone").
 * ------------------------------------------------------------------------ */
ijim_os_result_t ijim_os_step(void (**fn_out)(uint8_t *, recomp_context *),
                              uint32_t *pc_out, char *name_buf,
                              unsigned name_cap)
{
    if (fn_out) *fn_out = 0;
    if (pc_out) *pc_out = 0u;
    if (name_buf && name_cap) name_buf[0] = 0;
    memset(g_frontier, 0, sizeof(g_frontier));

    uint32_t t = ijim_os_running_thread();
    if (t == 0) return IJIM_OS_STEP_IDLE;      /* nothing runnable: NO tick */
    g_census.steps++;
    g_census.picks++;

    if (!ijim_os_thread_is_active(t)) {
        witness_line("os-refuse: step target 0x%08X not on __osActiveQueue",
                     t);
        g_census.refuses_not_active++;
        return IJIM_OS_REFUSE_NOT_ACTIVE;
    }

    uint32_t pc = osg_ld(t + IJIM_OSC_PC);
    recomp_func_t *fn = ijim_exec_func_lookup(pc);   /* quiet probe: NO raise */
    if (!fn) {
        if (pc_out) *pc_out = pc;
        snprintf(g_frontier, sizeof(g_frontier),
                 "FRONTIER thread-entry@0x%08X (extract-absent; guest "
                 "__osRunningThread 0x%08X context.pc — scheduler refuses "
                 "by NAME, never invents a callee)", pc, t);
        if (name_buf && name_cap) snprintf(name_buf, name_cap, "%s", g_frontier);
        g_census.frontier_hits++;
        if (g_clock) ijim_clock_advance(g_clock, IJIM_OS_STEP_TICKS);
        witness_line("os-step: frontier thread-entry@0x%08X for thread "
                     "0x%08X (tick charged %u)", pc, t, IJIM_OS_STEP_TICKS);
        return IJIM_OS_STEP_FRONTIER;
    }

    /* Enter: load the thread's ROM-authored context, then hand the mapped
     * body to the caller to invoke (keeps call/return control in the test). */
    if (ijim_os_ctx_load(t) != IJIM_OS_OK) {
        g_census.refuses_not_active++;
        return IJIM_OS_REFUSE_NOT_ACTIVE;
    }
    if (pc_out) *pc_out = pc;
    if (fn_out) *fn_out = fn;
    g_census.enters++;
    if (g_clock) ijim_clock_advance(g_clock, IJIM_OS_STEP_TICKS);
    return IJIM_OS_STEP_ENTERED;
}

typedef struct {
    uint32_t           sentinel;
    unsigned long long preempt_evals;
    unsigned long long preempt_runs;
} os_sched_ckpt_t;

size_t ijim_os_sched_ckpt_size(void) {
    return sizeof(os_sched_ckpt_t);
}

int ijim_os_sched_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(os_sched_ckpt_t)) return -1;
    os_sched_ckpt_t s;
    memset(&s, 0, sizeof(s));
    s.sentinel      = g_sentinel;
    s.preempt_evals = g_preempt_evals;
    s.preempt_runs  = g_preempt_runs;
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int ijim_os_sched_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(os_sched_ckpt_t)) return -1;
    os_sched_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    g_sentinel      = s.sentinel;
    g_preempt_evals = s.preempt_evals;
    g_preempt_runs  = s.preempt_runs;
    return 0;
}
