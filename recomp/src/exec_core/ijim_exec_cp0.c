/* ijim_v2 — Phase-1b EXECUTION CORE: CP0 register file implementation.
 * Every mask cites ares interpreter-scc.cpp lines listed in ijim_exec_cp0.h. */
#include "exec_core/ijim_exec_cp0.h"

#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_ctx.h"
#include "exec_core/ijim_exec_tlb.h"   /* [randomSlotExclusionWE499] mirror readback */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>          /* [wbf899P1] readlink("/proc/self/exe") for EXE-BASE */

typedef struct {
    /* staged privileged registers (32-bit views; region bits always 0 for a
     * 32-bit guest — R1 measured only region-0 forms ≤f1800) */
    uint32_t index_tlbench;     /* Index bits0-5            */
    uint32_t index_probe;       /* Index bit31 (0/1)        */
    uint32_t entry_lo0;
    uint32_t entry_lo1;
    uint32_t context_ptebase;   /* Context bits23-31        */
    uint32_t page_mask;         /* PageMask bits13-24       */
    uint32_t bad_vaddr;         /* BadVaddr (RO to guest)   */
    uint32_t context_badshift;  /* BadVaddr>>13 fed to Context[22:4] */
    uint32_t entry_hi;
    uint32_t compare;
    uint32_t cause_code;        /* Cause bits2-6            */
    uint32_t cause_ip;          /* Cause bits8-15           */
    uint32_t cause_coperr;      /* Cause bits28-29          */
    uint32_t cause_bd;          /* Cause bit31              */
    uint32_t epc;
    /* Count is (base, tick-ref) derived — see header TIMING note. */
    uint32_t count_base;
    uint64_t count_tick_ref;
    /* [fetchGateFN254] retired per-commit random_counter: the Random seam now
     * samples the free-running Count view (see ijim_exec_cp0_random_index). */
    /* pending-interrupt seam (NEVER auto-delivered; governance item 39) */
    uint32_t pending_ip;
    /* [cp26] DEFECT-T Timer(Cause.IP7) witness counters (unsigned-total law:
     * saturating increments keep every < CAP comparison total). */
    uint64_t timer_raise_edges;   /* folds that newly latched bit 0x80        */
    uint64_t timer_ack_n;         /* Compare-write clears (ares scc :178-183) */
    uint64_t timer_held_streak;   /* consecutive folded boundaries with bit7
                                   * latched and NOT yet acknowledged          */
    uint32_t timer_last_count;    /* [cp26] fold sample point (count view)     */
    int      timer_synced;        /* [cp26] first-fold bind flag               */
    /* eret diagnostics */
    int      eret_observed;
    uint32_t eret_last_epc;
} ec_cp0_t;

static ec_cp0_t c;
uint32_t g_ijim_cp0_pending_ip;
uint64_t g_ijim_cp0_next_cmp_tick;

/* ---- [tw141] PACING-TIMER PARK ADJUDICATION: stamped timer-domain history --
 * The [cp26] counters (declared below, defined with their getters) answer "how
 * many"; adjudicating WHERE an OSTimer expiry went missing needs "WHAT value,
 * against WHICH Count, AT WHICH tick": the exact numbers this model handed the
 * ROM's own timer arithmetic (ares n64/cpu/cpu.cpp:68-75 stepCount() crossing
 * law + interpreter-scc.cpp:178-183 case-11 clear, both cited at the fold and
 * at put case 11). Stamped at the two places the architectural Compare/Timer
 * state actually changes:
 *   - put case 11 (guest mtc0 Compare: arms AND the ISR's mfc0/mtc0 ack RMW),
 *   - fold() raise edge (Count crossing -> Cause.IP7 latch).
 * Discipline: pure scalars + BOUNDED rings with UNCAPPED totals and LOUD
 * overflow counters (ring/spool law, docs/ringSpoolS126_impl_2026-11-22.md);
 * ZERO prints and ZERO control-flow change here, so DEFAULT boots stay
 * byte-identical (witnessed by the tw141 flag-OFF legs) and the only readout
 * is the app-layer IJIM_TW141_TIMERWIT variant. */
#define EC_CP0_TW141_RING 64u
typedef struct {
    uint32_t val;        /* Compare written / Compare that acked  */
    uint32_t count;      /* Count view at that instant            */
    uint32_t pending;    /* pending-IP seam BEFORE the event      */
    uint64_t tick;       /* simulated clock (never host time)     */
} ec_cp0_tw141_rec_t;
static ec_cp0_tw141_rec_t tw141_cmp[EC_CP0_TW141_RING];
static ec_cp0_tw141_rec_t tw141_rise[EC_CP0_TW141_RING];
static ec_cp0_tw141_rec_t tw141_ack[EC_CP0_TW141_RING];
static uint64_t tw141_cmp_n, tw141_rise_n, tw141_ack_n;   /* UNCAPPED totals   */
static uint64_t tw141_cmp_over, tw141_rise_over, tw141_ack_over; /* ring drops */

/* [ostimerRearmOTMR588] optional observer (contract + NULL-cost note in .h).
 * Fired ONLY after the existing stamp/counters complete, with already-read
 * scalars; a NULL slot is one test. Never consulted for control flow. */
static ijim_cp0_evt_cb g_cp0_evt_cb;
void ijim_exec_cp0_set_evt_cb(ijim_cp0_evt_cb cb) { g_cp0_evt_cb = cb; }

static void tw141_stamp(ec_cp0_tw141_rec_t *ring, uint64_t n, uint64_t *over,
                        uint32_t val, uint32_t pending)
{
    if (n < EC_CP0_TW141_RING) {
        ring[n].val     = val;
        ring[n].count   = ijim_exec_cp0_count_now32();
        ring[n].pending = pending;
        ring[n].tick    = ijim_exec_clock()
                            ? ijim_clock_now(ijim_exec_clock()) : 0ull;
    } else if (*over < UINT64_MAX) {
        (*over)++;                       /* LOUD: ring drop, total still grew */
    }
}

static recomp_context *bound_ctx(void) {
    ijim_exec_context_t *o = ijim_exec_context_bound();
    return o ? &o->ctx : NULL;
}

int ijim_exec_cp0_reg_is_routed(int reg) {
    switch (reg) {
        case 0: case 2: case 3: case 4: case 5: case 8:
        case 9: case 10: case 11: case 13: case 14:
            return 1;
        default:
            /* Status(12) travels on the dedicated cop0_status_read/write
             * contract pair (hooks_spec seq 36/37); everything else (Random,
             * Wired, Bad..., Watch, Tag...) has zero measured traffic. */
            return 0;
    }
}

void ijim_exec_cp0_reset(void) {
    memset(&c, 0, sizeof(c));
    g_ijim_cp0_pending_ip = 0u;
    g_ijim_cp0_next_cmp_tick = 0ull;
    ijim_exec_cp0_rl352_reset_counters();   /* [RL352-M1] Random<-31 reset law */
    /* [cpEpochL] COLD-BOOT COUNT EPOCH (see ijim_exec_cp0.h block): every
     * process init of this substrate models ONE power-on -> post-IPL3 ROM
     * entry, and on silicon CP0 Count is already ~=C0 (never 0) at that
     * instant because IPL3 does not clear it. Rebase the tick-derived view at
     * the current clock so Count(t=reset)==C0 exactly and it advances 1:1
     * thereafter (same pattern as put case 9's guest rebase). timer_synced
     * stays 0: the first fold binds its sample point AT C0 without raising
     * (staged Compare is 0 here, far OUTSIDE any forward advance window, so
     * no spurious IP7 edge is possible from the shifted origin). */
    c.count_base = IJIM_CP0_COUNT_EPOCH_C0;
    c.count_tick_ref = ijim_exec_clock() ? ijim_clock_now(ijim_exec_clock()) : 0ull;
    recomp_context *ctx = bound_ctx();
    if (ctx) ctx->status_reg = 0;   /* machine Status lives in ctx per contract */
}

uint32_t ijim_exec_cp0_coldboot_epoch(void) { return IJIM_CP0_COUNT_EPOCH_C0; }

uint32_t ijim_exec_cp0_count_now32(void) {
    const ijim_clock_t *clk = ijim_exec_clock();
    uint64_t now = clk ? ijim_clock_now(clk) : 0ull;
    uint64_t delta = now - c.count_tick_ref;          /* tick-derived only    */
    return (uint32_t)((uint64_t)c.count_base + delta); /* wraps mod 2^32      */
}

uint32_t ijim_exec_cp0_get(int reg) {
    switch (reg) {
        case 0:  return (c.index_tlbench & 0x3Fu) | (c.index_probe ? 0x80000000u : 0u);
        case 2:  return c.entry_lo0 & 0x3FFFFFFFu;    /* PFN bits6-29 max      */
        case 3:  return c.entry_lo1 & 0x3FFFFFFFu;
        case 4:  return ((c.context_badshift & 0x7FFFFu) << 4) |
                        (c.context_ptebase & 0xFF800000u);
        case 5:  return c.page_mask & (0x0FFFu << 13); /* ares bit(13,24) = 12 bits */
        case 8:  return c.bad_vaddr;
        case 9:  return ijim_exec_cp0_count_now32();
        case 10: return c.entry_hi & 0xFFFFE0FFu;     /* ASID b0-7, VPN2 b13-31 */
        case 11: return c.compare;
        case 13: return ((c.cause_code & 0x1Fu) << 2) |
                        (((c.cause_ip & 0x03u) |                    /* mtc0-writable IP0/IP1 (ares scc :219-220) */
                          (c.pending_ip & ~0x03u)) << 8) |          /* host/device-provided IP bits share the ONE
                                                                     * interruptPending field (ares interpreter-scc
                                                                     * :77 data.bit(8,15)=scc.cause.interruptPending)*/
                        ((c.cause_coperr & 0x3u) << 28) |
                        (c.cause_bd ? 0x80000000u : 0u);
        case 14: return c.epc;
        default:
            ijim_exec_raise(IJIM_EXEC_RAISE_COP0_BAD_REG,
                            "cop0_reg_read: register %d outside the measured routed set "
                            "{0,2,3,4,5,8,9,10,11,13,14} (Status rides cop0_status_read)",
                            reg);
    }
    return 0; /* not reached */
}

void ijim_exec_cp0_put(int reg, uint32_t v) {
    switch (reg) {
        case 0: /* setControlRegister case0: tlbEntry bits0-5, probeFailure bit31 */
            c.index_tlbench = v & 0x3Fu;
            c.index_probe   = (v >> 31) & 1u;
            return;
        case 2: c.entry_lo0 = v & 0x3FFFFFFFu; return;
        case 3: c.entry_lo1 = v & 0x3FFFFFFFu; return;
        case 4: c.context_ptebase = v & 0xFF800000u; return; /* bits23-63, 32-bit view */
        case 5: c.page_mask = v & (0x0FFFu << 13); return;
        case 8: /* BadVaddr: read-only hardware (ares setControlRegister :166-168) —
                 * guest write is IGNORED, per the cited model. */
            return;
        case 9: /* Count write rebases the tick-derived view (ares :170-172). */
            c.count_base = v;
            c.count_tick_ref = ijim_exec_clock() ? ijim_clock_now(ijim_exec_clock()) : 0ull;
            c.timer_last_count = v;        /* [cp26] keep fold sample synced  */
            g_ijim_cp0_next_cmp_tick = 0ull;
            return;
        case 10: c.entry_hi = v & 0xFFFFE0FFu; return; /* ASID b0-7 | VPN2 b13-31 */
        case 11: /* Compare: ares also clears Timer pending (:178-181); our Timer
                  * interrupt source is unmodeled, so the seam clear is the
                  * Timer bit (IP7 in MIPS numbering is machine supply — we
                  * clear bit 7 of the pending seam to mirror the intent). */
            if (c.pending_ip & 0x80u) {   /* [cp26] guest ACKs a raised Timer */
                c.timer_ack_n++;                    /* (ares scc :178-183)    */
                c.timer_held_streak = 0;
                /* [tw141] ack stamp: val = the Compare that was latched-against */
                tw141_stamp(tw141_ack, tw141_ack_n, &tw141_ack_over,
                            c.compare, c.pending_ip);
                if (tw141_ack_n < UINT64_MAX) tw141_ack_n++;
                if (g_cp0_evt_cb)                 /* [otmr588] observer kind 2 */
                    g_cp0_evt_cb(2u, c.compare, ijim_exec_cp0_count_now32(),
                                 c.pending_ip,
                                 ijim_exec_clock()
                                     ? ijim_clock_now(ijim_exec_clock()) : 0ull);
            }
            /* [tw141] every architectural Compare write is stamped BEFORE the
             * write lands (arms AND the ISR ack-RMW both come through here). */
            tw141_stamp(tw141_cmp, tw141_cmp_n, &tw141_cmp_over,
                        v, c.pending_ip);
            if (tw141_cmp_n < UINT64_MAX) tw141_cmp_n++;
            if (g_cp0_evt_cb)                 /* [otmr588] observer kind 0     */
                g_cp0_evt_cb(0u, v, ijim_exec_cp0_count_now32(), c.pending_ip,
                             ijim_exec_clock()
                                 ? ijim_clock_now(ijim_exec_clock()) : 0ull);
            {
                const ijim_clock_t *clk = ijim_exec_clock();
                uint64_t now_t = clk ? clk->tick : 0ull;
                if (c.timer_synced && now_t < g_ijim_cp0_next_cmp_tick)
                    c.timer_last_count = ijim_exec_cp0_count_now32();
                g_ijim_cp0_next_cmp_tick = 0ull;
            }
            c.compare = v;
            ijim_exec_cp0_clear_pending_interrupt(0x80u);
            return;
        case 13: /* Cause: ONLY IP0/IP1 writable (ares :281-283). */
            c.cause_ip = (c.cause_ip & ~0x03u) | ((v >> 8) & 0x03u);
            return;
        case 14: c.epc = v; return;
        default:
            ijim_exec_raise(IJIM_EXEC_RAISE_COP0_BAD_REG,
                            "cop0_reg_write: register %d outside the measured routed set "
                            "{0,2,3,4,5,8,9,10,11,13,14} (Status rides cop0_status_write)",
                            reg);
    }
}

/* ---- Status (dedicated contract pair) -------------------------------------
 * Status field write mask: ares setControlRegister case12 assigns every field
 * EXCEPT bit19/bit23 (never assigned), bit21 (explicitly read-only :199).
 * We implement: writable = ~(1<<19 | 1<<21 | 1<<23). */
static uint32_t status_writable_mask(void) {
    /* intrEnableS13 [ie13] J-A CORRECTION (reverts the miIntDeliverS1 over-
     * exclusion of bits 3..1). Cited law, verbatim semantics of
     * ~/git_repos/ares/ares/n64/cpu/interpreter-scc.cpp:185-208:
     *   :187 scc.status.interruptEnable = data.bit(0);
     *   :188 scc.status.exceptionLevel  = data.bit(1);   <-- mtc0 WRITES EXL
     *   :189 scc.status.errorLevel      = data.bit(2);
     *   :199 //scc.status.tlbShutdown   ... read-only    <-- ONLY bit21 RO
     * The only non-writable bits are 19/23 (never assigned by the case) and
     * 21. ROM-authored proof THIS corpus depends on it: os_thread_suspend_park
     * saves the outgoing SR as liveSR|2 (`ori $t0,$t0,0x2` @0x4003CCFC, then
     * `sw $t0,0x118($a1)` @0x4003CD00 — emitted gen/recomp/ijim_game.c), i.e.
     * libultra ENCODES "interrupt-enabled" into the EXL bit of the parked word
     * (measured TCB+0x118 values: fresh spawns 0x0000FF03, yielded/preempted
     * threads 0x0000FF02 with Cause=0x400 saved beside them). The dispatch
     * compose mtc0's that exact word back (@0x4003CE90) and RFEs; on silicon
     * RFE restores IE from the EXL carrier (MIPS R4300i family: exception
     * entry shifts oldIE into EXL and clears IE; RFE swaps back). Masking bit1
     * against mtc0 made that carrier UNLOADABLE: every context whose enabled
     * state was carried in EXL resumed permanently at IE=0 (the observed
     * 0xFF00 idle-spin starvation). Bits 19/21/23 stay excluded per ares. */
    return ~(0x00080000u | 0x00200000u | 0x00800000u);   /* bits 19,21,23 */
}

/* _DBG sentinel cache (IJIM_DBG_SR class; cf. miIntDeliverS1 precedent). */
static int sr_trace_enabled(void) {
    static int v = -1;
    if (v < 0) v = getenv("IJIM_DBG_SR") ? 1 : 0;
    return v;
}

/* ==== [ieEdgeAttributionIEW896] IE-EDGE TRANSITION WITNESS ==================
 * WHY. The [sr-dbg] witness above answers "what did the last committed mtc0
 * Status write look like". It CANNOT answer "WHO authored this IE 1->0 edge",
 * for three independent reasons, each measured rather than assumed:
 *   1. SCOPE HOLE. Exception ENTRY composition (take_pending_exception below)
 *      assigns ctx->status_reg DIRECTLY and never passes through
 *      ijim_exec_cp0_status_write(), so every hardware-style entry shift
 *      (EXL<-oldIE, IE<-0) is invisible to [sr-dbg]. That is the exact hole
 *      that made the earlier compose-vs-return arithmetic invalid and retracted
 *      (adopted receipt WSA894 S7.4).
 *   2. DIRECTION BLINDNESS. ie_flip= is `(old^new)&1 ? 1 : 0`: it says IE
 *      CHANGED, not which way. "Who killed IE" is unanswerable from it.
 *   3. DERIVED POST-STATE. The ERET row prints only the PRE-return word; the
 *      post-state has to be re-derived from prose inside the row text.
 *
 * WHAT. One row per genuine bit0 transition, at ALL FOUR sites that can author
 * one, with the site named by the producer rather than inferred by the reader:
 *      a-guest-mtc0          committed guest write (status_write)
 *      b-entry-compose       hardware-style entry shift (take_pending_exception)
 *      c-eret-register-side  organic island return (eret_apply_register_side)
 *      d-host-relatch        host context latch (eret_restore_ie_from_exl)
 * A fifth live writer, ijim_exec_cp0_machine_exl(), is deliberately NOT
 * instrumented: it touches bit1 only (|0x2 / &~0x2) and so cannot author a
 * bit0 edge; the reset writer (line ~138, cold-boot Status:=0) is boot-era and
 * pre-first-frame. The two main.c sites that look like writers
 * (dw393_anchor_note's `gg.status_reg`, anchor_take_probe's `g.status_reg`)
 * are LOCAL gate-predicate copies, not the live machine register.
 *
 * GUEST LABELS. guest_ra=/guest_r29= are ctx->r31/ctx->r29, i.e. the GUEST
 * register file (recomp_context is the guest GPR array: gpr r0..r31, fpr
 * f0..f31, hi/lo, status_reg -- ijim_recomp_contract.h:759-773). The
 * producer comment at line ~294 and the BPQ890 analyzer header both call this
 * a HOST address; that is measurably wrong. Census of the archived
 * DIAG_SRGBEG window: 176,277/176,277 ra= values are exactly 8 hex digits
 * inside guest bands 0x40______ (175,743) and 0x41______ (534), with zero
 * x86-64 host addresses. Rows are labelled GUEST accordingly.
 *
 * NEUTRALITY CLAIM (D2 must confirm, not assume). This witness is stderr-only
 * and adds no decision input anywhere. It is deliberately a DIFFERENT sentinel
 * from IJIM_DBG_SR because that one is a proven non-neutral observer: it emits
 * INT-CENSUS rows into the HASHED stdout stream and suppresses a fast exit in
 * interrupt_delivery_core (xnorm moves to 91c58821... under it). Nothing here
 * reads IJIM_DBG_SR, writes stdout, or gates any control-flow decision.
 *
 * EMISSION POLICY. Rows are emitted ONLY where bit0 actually flips, in either
 * direction. Measured volume for that policy over the archived windows:
 * terminal-era 12.3 edges/Mtick, early-era 45.9 edges/Mtick, so a full press
 * leg is order 1e5 rows -- no truncation expected. A generous row cap plus a
 * loud periodic SUMMARY row (below) make any future truncation impossible to
 * miss, and keep per-site totals recoverable from the stream itself without an
 * atexit handler (deliberately avoided: no new exit-path coupling).
 * ========================================================================== */
#define IEEDGE_SITE_N     4u
#define IEEDGE_DIR_N      2u          /* 0 = 1->0, 1 = 0->1 */
#define IEEDGE_ROW_CAP    2000000ull /* 20x measured worst-case order of mag. */
#define IEEDGE_SUMMARY_EVERY 100000ull
/* [iew896F change 2] Time-driven summary cadence.
 * The count-based banner above is driven by EMITTED ROWS, so once the row cap
 * is reached -- or once a window filter suppresses rows -- it can never fire
 * again and the counters become UNOBSERVABLE even though they stay live.
 * MEASURED in IEW896_EDGE_ON: counters went dark at t=41,217,117 and never
 * printed again while continuing to accrue for another 4.33 Gtick.
 * This cadence is driven by the SIMULATED CLOCK from the app's per-tick attest
 * chain, so it prints REGARDLESS of row-cap or window state.
 * 100 Mtick -> ~44 summaries over a 4,424 Mtick leg (charter floor: 20). */
#define IEEDGE_TIME_SUMMARY_TICKS 100000000ull

static int ieedge_enabled(void) {
    static int v = -1;
    if (v < 0) v = getenv("IJIM_DBG_IEEDGE") ? 1 : 0;
    return v;
}

/* Cumulative per-site x per-direction edge counters. Counted for EVERY edge
 * regardless of row cap AND regardless of the emission window, so the SUMMARY
 * rows stay true even when rows are lost or suppressed. */
static uint64_t g_ieedge_n[IEEDGE_SITE_N][IEEDGE_DIR_N];
static uint64_t g_ieedge_rows;
static uint64_t g_ieedge_dropped;
/* [iew896F change 1] rows suppressed by the emission WINDOW. Kept DISTINCT
 * from cap drops so the two suppression causes are never conflated. */
static uint64_t g_ieedge_win_suppressed;
static int      g_ieedge_cap_loud;

/* ---- [iew896F change 1] WINDOW-SCOPED ROW EMISSION ----------------------
 * WHY. A row cap is a CUMULATIVE budget consumed CHRONOLOGICALLY from t=0.
 * Measured in IEW896_EDGE_ON: the healthy IE=1 BOOT era emits 62,833
 * edges/Mtick (99.77% of them osYieldThread+0x30/+0x10 interrupt masking),
 * which is 5,100x the 12.32 edges/Mtick of the IE=0 TERMINAL era we actually
 * came to observe. Sizing a leg-wide cap against the terminal rate capped the
 * census at t=41,217,117 -- 99.06% of the leg BEFORE the wall -- while still
 * looking like data. Reaching the wall with row-level emission from t=0 needs
 * ~274.8M rows (~35.3 GB). The cap cannot fix this; only a window can.
 *
 * CONTRACT (asserted by tests/test_ieedge_window_iew896f.c):
 *   * The window gates ROW EMISSION ONLY. Its predicate reads the tick and
 *     NOTHING else -- no counter, no machine state, no control input.
 *   * Counters (g_ieedge_n[][]) increment BEFORE and independently of the
 *     window test, so whole-leg per-site truth survives windowing.
 *   * No control flow is affected: ieedge_note returns void and no caller
 *     branches on it.
 *   * Unset LO => 0 (no lower bound). Unset HI => unbounded. Both unset
 *     reproduces pre-F behaviour exactly (emit everywhere).
 */
static uint64_t g_ieedge_win_lo, g_ieedge_win_hi;
static int      g_ieedge_win_parsed;
static int      g_ieedge_win_active;   /* set once any row passes the window */

static void ieedge_window_parse(void) {
    const char *lo, *hi;
    if (g_ieedge_win_parsed) return;
    g_ieedge_win_parsed = 1;
    lo = getenv("IJIM_IEEDGE_TICK_LO");
    hi = getenv("IJIM_IEEDGE_TICK_HI");
    g_ieedge_win_lo = lo ? strtoull(lo, NULL, 10) : 0ull;
    g_ieedge_win_hi = hi ? strtoull(hi, NULL, 10) : ~0ull;
    if (ieedge_enabled())
        fprintf(stderr,
            "[ieEdge896] WINDOW lo=%llu hi=%llu (%s) -- gates ROW EMISSION only;"
            " counters stay whole-leg unconditional\n",
            (unsigned long long)g_ieedge_win_lo,
            (unsigned long long)g_ieedge_win_hi,
            (lo && hi) ? "both set"
                       : (lo ? "LO only" : (hi ? "HI only" : "unset")));
}

/* PURE predicate over the tick. Touches no counter and no machine state. */
static int ieedge_in_window(uint64_t tick) {
    ieedge_window_parse();
    return (tick >= g_ieedge_win_lo) && (tick <= g_ieedge_win_hi);
}

static int ieedge_site_idx(const char *site) {
    if (site[0] == 'a') return 0;
    if (site[0] == 'b') return 1;
    if (site[0] == 'c') return 2;
    if (site[0] == 'd') return 3;
    return -1;
}

static void ieedge_summary(void) {
    static const char *nm[IEEDGE_SITE_N] = {
        "a-guest-mtc0", "b-entry-compose",
        "c-eret-register-side", "d-host-relatch"
    };
    fprintf(stderr,
        "[ieEdge896] SUMMARY rows=%llu dropped=%llu",
        (unsigned long long)g_ieedge_rows, (unsigned long long)g_ieedge_dropped);
    for (unsigned s = 0; s < IEEDGE_SITE_N; s++)
        fprintf(stderr, " | %s: 1to0=%llu 0to1=%llu", nm[s],
                (unsigned long long)g_ieedge_n[s][0],
                (unsigned long long)g_ieedge_n[s][1]);
    fputc('\n', stderr);
}

/* Emit one IE-edge row. Called at every authoring site with the pre- and
 * post-transition Status words. NO return value is consumed by any caller and
 * no caller branches on it: this function cannot alter control flow. */
static void ieedge_note(recomp_context *ctx, uint32_t old_w, uint32_t new_w,
                       const char *site) {
    if (!ieedge_enabled() || !ctx) return;
    if (((old_w ^ new_w) & 1u) == 0u) return;      /* bit0 unchanged: no row */
    {
        const int dir = (old_w & 1u) ? 0 : 1;      /* 1->0 : 0->1 */
        const int si = ieedge_site_idx(site);
        /* [iew896F] COUNTERS FIRST AND UNCONDITIONAL. Whole-leg per-site truth
         * must not depend on the emission window or on the row cap. This line
         * precedes every suppression test by construction. */
        if (si >= 0) g_ieedge_n[(unsigned)si][(unsigned)dir]++;
        /* Tick is read ONCE here and passed to the window predicate, so the
         * gate and the emitted row provably agree on the same value. */
        const uint64_t tick = ijim_exec_clock()
                                 ? ijim_clock_now(ijim_exec_clock()) : 0ull;
        /* [iew896F change 1] WINDOW GATE -- reads the tick and nothing else. */
        if (!ieedge_in_window(tick)) {
            g_ieedge_win_suppressed++;
            return;
        }
        g_ieedge_win_active = 1;
        if (g_ieedge_rows >= IEEDGE_ROW_CAP) {
            g_ieedge_dropped++;
            if (!g_ieedge_cap_loud) {
                g_ieedge_cap_loud = 1;
                fprintf(stderr,
                    "[ieEdge896] ROW CAP %llu REACHED -- further rows suppressed,"
                    " counters still live. NEVER read row absence as edge absence.\n",
                    (unsigned long long)IEEDGE_ROW_CAP);
            }
            return;
        }
        g_ieedge_rows++;
        fprintf(stderr,
            "[ieEdge896] dir=%s site=%s old=%08X new=%08X pend=%04X"
            " guest_ra=%08X guest_r29=%08X tick=%llu\n",
            dir == 0 ? "1to0" : "0to1", site, old_w, new_w, c.pending_ip,
            (uint32_t)ctx->r31, (uint32_t)ctx->r29,
            (unsigned long long)tick);
        if ((g_ieedge_rows % IEEDGE_SUMMARY_EVERY) == 0ull) ieedge_summary();
    }
}

/* ==== [wbf899P1] SITE-c HOST CALLER ATTRIBUTION (wallBisectFixWBF899) =====
 * WHY. LEG5/LEG6 proved two EQUAL-EPC returns consume ONE carrier at the
 * terminal instant, but could not NAME which instruction executed each return.
 * Static census (this lane, measured): the ROM carries exactly FOUR eret words,
 * emitted into SIX call sites across FIVE corpus bodies -- os_thread_suspend_
 * park / main_fn_4003cf78 / os_dispatch_next_thread each carry @0x4003CFBC;
 * main_island_40000a60 carries TWO LINEARLY-LAID-OUT erets (@0x40000AC4 then
 * @0x40000AD8; silicon executes #1 as an architectural branch so its text can
 * NEVER fall through to #2); main_island_40000dac carries @0x40000DD4. Only a
 * per-row host PC separates "two different island copies" from "one word
 * re-executed" from "in-island fall-through past the first eret".
 * HOW. hooks.c passes __builtin_return_address(0) taken AT hook entry; stored
 * here in one scratch slot; the site-c emitter appends eret_host_ra=. Resolve
 * offline: addr2line/nm against THIS exact binary hash minus EXE-BASE (banner
 * printed once). TCO asymmetry MEASURED via objdump on the step-0 binary: the
 * single-eret bodies reach recomp_cp0_eret through a TAIL JUMP (their rows show
 * the grandparent caller's continuation PC), while main_island_40000a60's FIRST
 * eret is a real CALL and its SECOND is a tail jump -- a row resolving INSIDE
 * main_island_40000a60 itself therefore names the second word directly and is
 * decisive evidence of in-island fall-through. Observer-only: setter gates on
 * ieedge_enabled(), zero decision input, stderr only.                        */
static uintptr_t g_ieedge_eret_ra;      /* level-0 host return address at hook entry */
static uintptr_t g_ieedge_eret_last_shown; /* exe-relative value actually emitted    */
void ijim_exec_cp0_eret_note_caller(uintptr_t ra) {
    if (!ieedge_enabled()) return;              /* unarmed => zero state touched  */
    g_ieedge_eret_ra = ra;
}

/* Executable-relative addressing keeps emitted PCs stable under ASLR: subtract
 * the lowest mapping start of our own ELF image (parsed ONCE from
 * /proc/self/maps; 0 => unresolved, field degrades to absolute). Prints a
 * one-time EXE-BASE banner so every resolved offset is unambiguous offline.   */
static uintptr_t ieedge_exe_base(void) {
#ifdef _WIN32
    return 0;
#else
    static uintptr_t base;
    static int parsed;
    if (parsed) return base;
    parsed = 1;
    char exe[4096];
    ssize_t n = readlink("/proc/self/exe", exe, sizeof exe - 1);
    if (n <= 0) return 0;
    exe[n] = '\0';
    FILE *f = fopen("/proc/self/maps", "r");
    if (!f) return 0;
    char line[8192];
    uintptr_t lo = ~(uintptr_t)0;
    while (fgets(line, sizeof line, f)) {
        uintptr_t s; char perm[8], path[4096];
        if (sscanf(line, "%lx-%*x %7s %*s %*s %*s %4095s", &s, perm, path) == 3 &&
            strcmp(path, exe) == 0 && s < lo) lo = s;
    }
    fclose(f);
    base = (lo == ~(uintptr_t)0) ? 0u : lo;
    fprintf(stderr, "[ieEdge896] EXE-BASE=0x%llx exe=%s"
            " (eret_host_ra fields are RELATIVE to this base when nonzero)\n",
            (unsigned long long)base, exe);
    fflush(stderr);
    return base;
#endif
}

/* ==== [iew896G] SITE-c PER-RETURN CP0 CONTEXT ============================
 * WHY. LEG5 established that BOTH transitions of the fatal terminal pair are
 * site c (organic island return) but could not say WHY two returns executed
 * against one carrier: the site-c row named the return PATH but carried no
 * per-return CP0 context. The discriminating question is whether the two
 * returns carry the SAME EPC (duplicate execution / replay-of-saved-context)
 * or DIFFERENT EPCs (two distinct exception contexts consumed back-to-back,
 * i.e. queue handling).
 *
 * FIELDS ADDED (all genuine CP0 reads at the hook, NOT counters):
 *   epc=       CP0 EPC (reg14) at this return -- the PC-restore target this
 *              return would have installed.
 *   cause=     the COMPOSED architecturally-visible Cause word (reg13) via
 *              ijim_exec_cp0_get(13). NOT the raw c.cause_ip field: the
 *              visible IP is (cause_ip & 0x03) | (pending_ip & ~0x03)
 *              shifted into bits8-15 (ares interpreter-scc :77,:219-220),
 *              so emitting the raw field would be a mis-scaled lie.
 *   cause_ip=  bits8-15 of that composed word.
 *   oldIE=/oldEXL=/newIE=  explicit bit decodes (the raw old=/new= words
 *              are still emitted unchanged).
 *
 * Sites a/b/d keep their ORIGINAL row format byte-identical: this is a
 * SEPARATE emitter, so no existing parser, and not the build-script witness
 * check, is disturbed. Counting/window/cap law is identical to ieedge_note:
 * counters first and unconditional, window reads the tick only, tick read
 * exactly once. */
static void ieedge_note_eret(recomp_context *ctx, uint32_t old_w, uint32_t new_w)
{
    if (!ieedge_enabled() || !ctx) return;
    if (((old_w ^ new_w) & 1u) == 0u) return;      /* bit0 unchanged: no row */
    {
        const int dir = (old_w & 1u) ? 0 : 1;      /* 1->0 : 0->1 */
        /* COUNTERS FIRST AND UNCONDITIONAL (same law as ieedge_note): the
         * whole-leg per-site truth must not depend on the window or the cap. */
        g_ieedge_n[2][(unsigned)dir]++;
        /* CP0 reads taken BEFORE any further mutation, at the return instant. */
        const uint32_t epc_v    = c.epc;
        const uint32_t cause_v  = ijim_exec_cp0_get(13);
        const uint32_t cause_ip = (cause_v >> 8) & 0xFFu;
        /* Tick read ONCE; gate and emitted row provably agree on it. */
        const uint64_t tick = ijim_exec_clock()
                                 ? ijim_clock_now(ijim_exec_clock()) : 0ull;
        /* WINDOW GATE -- reads the tick and nothing else. */
        if (!ieedge_in_window(tick)) {
            g_ieedge_win_suppressed++;
            return;
        }
        g_ieedge_win_active = 1;
        if (g_ieedge_rows >= IEEDGE_ROW_CAP) {
            g_ieedge_dropped++;
            if (!g_ieedge_cap_loud) {
                g_ieedge_cap_loud = 1;
                fprintf(stderr,
                    "[ieEdge896] ROW CAP %llu REACHED -- further rows suppressed,"
                    " counters still live. NEVER read row absence as edge absence.\n",
                    (unsigned long long)IEEDGE_ROW_CAP);
            }
            return;
        }
        g_ieedge_rows++;
        /* [wbf899P1] host caller attribution field (see block above). */
        { const uintptr_t wb = ieedge_exe_base();
          g_ieedge_eret_last_shown = (wb && g_ieedge_eret_ra >= wb)
              ? (g_ieedge_eret_ra - wb) : g_ieedge_eret_ra; }
        fprintf(stderr,
            "[ieEdge896] dir=%s site=c-eret-register-side old=%08X new=%08X"
            " pend=%04X guest_ra=%08X guest_r29=%08X tick=%llu"
            " epc=%08X cause=%08X cause_ip=%02X oldIE=%d oldEXL=%d newIE=%d"
            " eret_host_ra=%#llx\n",
            dir == 0 ? "1to0" : "0to1", old_w, new_w, c.pending_ip,
            (uint32_t)ctx->r31, (uint32_t)ctx->r29,
            (unsigned long long)tick,
            epc_v, cause_v, cause_ip,
            (int)(old_w & 1u), (int)((old_w >> 1) & 1u), (int)(new_w & 1u),
            (unsigned long long)g_ieedge_eret_last_shown);
        if ((g_ieedge_rows % IEEDGE_SUMMARY_EVERY) == 0ull) ieedge_summary();
    }
}

/* ==== [iew896F change 2] TIME-DRIVEN SUMMARY =============================
 * Called from the app's per-tick attest chain (main.c) so it fires even when
 * ZERO edges occur -- the case the count-based banner can NEVER cover, since
 * that banner is driven by emitted rows and goes permanently silent at the row
 * cap or under a window filter.
 *
 * Prints REGARDLESS of row-cap or window state, and reports BOTH suppression
 * causes separately, so the identity
 *     sum(site/dir counters) == rows + cap_dropped + win_suppressed
 * is checkable from the stream at any point in the leg.
 */
void ijim_exec_ieedge_time_summary(uint64_t now) {
    static const char *nm[IEEDGE_SITE_N] = {
        "a-guest-mtc0", "b-entry-compose",
        "c-eret-register-side", "d-host-relatch"
    };
    static uint64_t s_next;
    uint64_t total = 0ull;
    if (!ieedge_enabled()) return;
    if (now < s_next) return;
    s_next = now + IEEDGE_TIME_SUMMARY_TICKS;
    ieedge_window_parse();
    fprintf(stderr,
        "[ieEdge896] TSUM t=%llu rows=%llu cap_dropped=%llu win_suppressed=%llu"
        " window=%llu..%llu window_hit=%d",
        (unsigned long long)now,
        (unsigned long long)g_ieedge_rows,
        (unsigned long long)g_ieedge_dropped,
        (unsigned long long)g_ieedge_win_suppressed,
        (unsigned long long)g_ieedge_win_lo,
        (unsigned long long)g_ieedge_win_hi,
        g_ieedge_win_active);
    for (unsigned s = 0; s < IEEDGE_SITE_N; s++) {
        fprintf(stderr, " | %s: 1to0=%llu 0to1=%llu", nm[s],
                (unsigned long long)g_ieedge_n[s][0],
                (unsigned long long)g_ieedge_n[s][1]);
        total += g_ieedge_n[s][0] + g_ieedge_n[s][1];
    }
    fprintf(stderr, " | total_edges=%llu\n", (unsigned long long)total);
}

uint32_t ijim_exec_cp0_status_read(const recomp_context *ctx) {
    return ctx ? ctx->status_reg : 0u;
}

void ijim_exec_cp0_status_write(recomp_context *ctx, uint32_t value) {
    if (!ctx) return;
    uint32_t old = ctx->status_reg;
    /* miIntDeliverS1 diagnostic probe (_DBG sentinel per zero-knob policy):
     * IJIM_DBG_SR=1 logs every committed Status transition with tick + $ra.
     * [ie13] extended fields: simulated tick, pending-IP seam, and the two
     * law-relevant bits decoded (IE / EXL-carrier) for both sides of the
     * write — the full guest mtc0-Status history a stuck-interrupt audit
     * needs. Host $ra identifies the emitted body offline via nm/addr2line. */
    if (sr_trace_enabled() && old != (value & status_writable_mask())) {
        uint32_t nxt = (old & ~status_writable_mask()) |
                       (value & status_writable_mask());
        fprintf(stderr,
            "[sr-dbg] old=%08X(IE%d/EXL%d) in=%08X -> new=%08X(IE%d/EXL%d)"
            " ie_flip=%d ra=%08X r29=%08X pending=%04X tick=%llu\n",
            old, (int)(old & 1u), (int)((old >> 1) & 1u), value, nxt,
            (int)(nxt & 1u), (int)((nxt >> 1) & 1u),
            (int)(((old ^ nxt) & 1u) ? 1 : 0),
            (uint32_t)ctx->r31, (uint32_t)ctx->r29, c.pending_ip,
            (unsigned long long)(ijim_exec_clock()
                ? ijim_clock_now(ijim_exec_clock()) : 0ull));
    }
    ctx->status_reg = (old & ~status_writable_mask()) | (value & status_writable_mask());
    /* [ieEdgeAttributionIEW896] site (a): committed guest mtc0 Status write.
     * Reads the value JUST written instead of recomputing it, so this witness
     * cannot introduce a second, divergent copy of the mask law. */
    ieedge_note(ctx, old, ctx->status_reg, "a-guest-mtc0");
    /* ares :203-207: Status bit26 drives the FPU floating-point mode. Mirror
     * it into the contract's mips3_float_mode (CHECK_FR gate consumer). */
    ctx->mips3_float_mode = (uint8_t)((value >> 26) & 1u);
}

uint32_t ijim_exec_cp0_intmask(void) {
    recomp_context *ctx = bound_ctx();
    return (ijim_exec_cp0_status_read(ctx) >> 8) & 0xFFu;
}

int ijim_exec_cp0_interrupt_enable(void) {
    recomp_context *ctx = bound_ctx();
    return (int)(ijim_exec_cp0_status_read(ctx) & 1u);
}

int ijim_exec_cp0_exception_level(void) {
    recomp_context *ctx = bound_ctx();
    return (int)((ijim_exec_cp0_status_read(ctx) >> 1) & 1u);
}

/* miIntDeliverS1: machine-side (NOT mtc0) Status.EXL control — exception entry
 * sets it, eret clears it (ares cpu/exceptions.cpp trigger()/eret()). Guest
 * mtc0 cannot touch bit1 since the writable-mask correction above. */
void ijim_exec_cp0_machine_exl(int level) {
    recomp_context *ctx = bound_ctx();
    if (!ctx) return;
    ctx->status_reg = level ? (ctx->status_reg | 0x2u)
                            : (ctx->status_reg & ~0x2u);
}

/* ---- pending-interrupt seam (exposed, never delivered) -------------------- */
void ijim_exec_cp0_set_pending_interrupts(uint32_t ip_bits) { c.pending_ip = ip_bits & 0xFFFFu; g_ijim_cp0_pending_ip = c.pending_ip; }
void ijim_exec_cp0_add_pending_interrupt(uint32_t b)    { c.pending_ip |= (b & 0xFFFFu); g_ijim_cp0_pending_ip = c.pending_ip; }
void ijim_exec_cp0_clear_pending_interrupt(uint32_t b)  { c.pending_ip &= ~(b & 0xFFFFu); g_ijim_cp0_pending_ip = c.pending_ip; }
uint32_t ijim_exec_cp0_pending_interrupts(void)         { return c.pending_ip; }
uint32_t ijim_exec_cp0_pending_and_intmask(void)        { return c.pending_ip & ijim_exec_cp0_intmask(); }

/* ---- [cp26] DEFECT T seam: Compare-cross -> Cause.IP7 latch ---------------
 * ares n64/cpu/cpu.cpp:68-75 stepCount(): for every cycle quantum, raise
 * Interrupt::Timer (=cpu.hpp:421 Cause bit 7) EXACTLY when the advance
 * crosses Compare ((compare-count) nonzero and <= quantum) — an EDGE event
 * per crossing, latched until software writes Compare (interpreter-scc.cpp
 * :178-183 clear, mirrored at put case 11 above together with the ack count).
 * Because this substrate derives Count from the simulated clock lazily
 * (count_now32), we cannot observe each hardware cycle; sampling at every
 * device-boundary call and testing whether Compare lies in the traversed
 * half-open interval (last_count, last_count+delta] is the exact union of
 * ares' per-quantum tests over that window (any single hit would fall in it;
 * multiple 2^32-wrap hits are indistinguishable by design and latch once).
 * The pure predicate compare_reached() is NOT used here: its since-rebase
 * LEVEL semantics would re-latch forever after one unacked pass and cannot
 * express "cleared by Compare write, stays cleared while Count runs ahead".
 * Sample-sync law: first fold after reset binds last_count without raising;
 * a guest Count write rebases last_count alongside count_base (put case 9).
 * Fidelity note (declared): a Count write landing exactly ON Compare does not
 * itself raise (ares raises only on advances); libultra writes Count only via
 * __osSetCount before any OSTimer exists, so no waiter can depend on it. */
#define CP26_SATINC(x) do { if ((x) < UINT64_MAX) (x)++; } while (0)

int ijim_exec_cp0_timer_ip_fold(void)
{
    uint32_t count = ijim_exec_cp0_count_now32();
    int raised_new = 0;
    if (!c.timer_synced) {                 /* bind sample point, no raise     */
        c.timer_last_count = count;
        c.timer_synced = 1;
    } else if (count != c.timer_last_count) {
        uint64_t delta = (uint32_t)(count - c.timer_last_count);   /* elapsed  */
        uint64_t e     = (uint32_t)(c.compare  - c.timer_last_count);
        int otmr_edge = 0;                     /* [otmr588] deferred notice    */
        if (e >= 1ull && e <= delta) {         /* Compare lay inside the advance  */
            if (!(c.pending_ip & 0x80u)) {     /* latch once per unacked crossing */
                /* [tw141] stamp the raise edge (pending BEFORE the latch);
                 * lateness of detection = (count - val) mod 2^32 downstream. */
                tw141_stamp(tw141_rise, tw141_rise_n, &tw141_rise_over,
                            c.compare, c.pending_ip);
                if (tw141_rise_n < UINT64_MAX) tw141_rise_n++;
                c.pending_ip |= 0x80u;
                g_ijim_cp0_pending_ip = c.pending_ip;
                raised_new = 1;
                otmr_edge = 1;
                CP26_SATINC(c.timer_raise_edges);
            }
        }
        c.timer_last_count = count;
        if (otmr_edge && g_cp0_evt_cb)      /* [otmr588] observer kind 1       */
            g_cp0_evt_cb(1u, c.compare, count,
                         c.pending_ip & ~0x80u, /* pending BEFORE this latch   */
                         ijim_exec_clock()
                             ? ijim_clock_now(ijim_exec_clock()) : 0ull);
    }
    if (c.pending_ip & 0x80u) CP26_SATINC(c.timer_held_streak);
    {
        const ijim_clock_t *clk = ijim_exec_clock();
        if (clk && c.timer_synced && !(c.pending_ip & 0x80u)) {
            uint32_t e = (uint32_t)(c.compare - count);
            g_ijim_cp0_next_cmp_tick = clk->tick + (e ? (uint64_t)e : 0x100000000ull);
        } else {
            g_ijim_cp0_next_cmp_tick = 0ull;
        }
    }
    return raised_new;
}

uint64_t ijim_exec_cp0_timer_raise_edges(void) { return c.timer_raise_edges; }
uint64_t ijim_exec_cp0_timer_ack_n(void)       { return c.timer_ack_n; }
uint64_t ijim_exec_cp0_timer_held_streak(void) { return c.timer_held_streak; }

/* [tw141] stamped-history getters (rings + statics live by the register file;
 * see the [tw141] block comment there for caps + discipline). */
uint64_t ijim_exec_cp0_tw141_compare_writes(void) { return tw141_cmp_n; }
uint64_t ijim_exec_cp0_tw141_raise_stamps(void)   { return tw141_rise_n; }
uint64_t ijim_exec_cp0_tw141_ack_stamps(void)     { return tw141_ack_n; }
uint64_t ijim_exec_cp0_tw141_overflow(void)
{
    return tw141_cmp_over + tw141_rise_over + tw141_ack_over;
}
int ijim_exec_cp0_tw141_get(unsigned kind, uint64_t i, uint32_t *val, uint32_t *count,
                            uint32_t *pending, uint64_t *tick)
{
    const ec_cp0_tw141_rec_t *ring; uint64_t n;
    switch (kind) {
        case 0: ring = tw141_cmp;  n = tw141_cmp_n;  break;
        case 1: ring = tw141_rise; n = tw141_rise_n; break;
        case 2: ring = tw141_ack;  n = tw141_ack_n;  break;
        default: return -1;
    }
    if (i >= n || i >= EC_CP0_TW141_RING) return -1;
    *val = ring[i].val; *count = ring[i].count;
    *pending = ring[i].pending; *tick = ring[i].tick;
    return 0;
}

/* ---- miIntDeliverS1: hardware interrupt-ACCEPT + exception ENTRY -----------
 * Accept predicate: ares n64/cpu/cpu.cpp CPU::instruction() top gate:
 *   (cause.interruptPending & scc.status.interruptMask) && status.interruptEnable
 *   && !status.exceptionLevel && !status.errorLevel
 * Entry semantics: cpu/exceptions.cpp Exception::trigger(code=0) with EXL==0:
 *   epc = <observed PC>; exceptionLevel = 1; cause.exceptionCode = 0;
 *   pc = vectorBase(BEV? 0xbfc0'0200+kinds : 0x8000'0000) + 0x0180.
 * [ie13] J-A: Status entry transition follows the MIPS R4300i family law --
 * EXL <- oldIE (carrier), IE <- 0 -- NOT ares' simplification of leaving IE
 * untouched (exceptions.cpp trigger() never assigns interruptEnable; that is
 * sound ONLY because ares also never consumes the carrier elsewhere, while
 * THIS ROM's libultra demonstrably authors carriers into T_CONTEXT.sr words
 * (measured 0xFF02/0xFF03 at +0x118) and expects RFE to restore IE from them.
 * With the pair law below (entry shifts, RFE restores) this substrate matches
 * silicon for every save/disable/restore/dispatch round-trip in the corpus.
 * Declared G1 closure: the emitted C corpus has
 * no per-instruction guest-PC, so CALLERS supply epc_observed as the LAST
 * OBSERVED dispatch-boundary PC (never synthesized here). */
int ijim_exec_cp0_interrupt_acceptable(void)
{
    recomp_context *ctx = bound_ctx();
    uint32_t st = ctx ? ctx->status_reg : 0u;
    if (!(c.pending_ip & ((st >> 8) & 0xFFu))) return 0;      /* IM gating      */
    if (!(st & 0x1u))                          return 0;      /* IE             */
    if (st & 0x2u)                             return 0;      /* EXL            */
    if (st & 0x4u)                             return 0;      /* ERL            */
    return 1;
}

int ijim_exec_cp0_take_pending_exception(uint32_t epc_observed, uint32_t *vector_pc_out)
{
    recomp_context *ctx = bound_ctx();
    if (!ctx || !ijim_exec_cp0_interrupt_acceptable()) return -1;
    uint32_t st = ctx->status_reg;
    if (st & 0x00400000u) return -2;   /* BEV=1 -> 0xBFC003xx span unpossessed  */
    c.epc = epc_observed;              /* trigger(): EXL was 0 (gate above)     */
    /* [ie13] R4300i entry shift: EXL <- oldIE (the gate above proves IE==1, so
     * the carrier lands set); IE <- 0. See header block above for why this
     * supersedes both `st | 0x2` (which left IE hot mid-handler) and ares'
     * leave-IE simplification. */
    ctx->status_reg = (st & ~0x3u) | ((st & 0x1u) ? 0x2u : 0u);
    /* [ieEdgeAttributionIEW896] site (b): exception ENTRY composition. This is
     * the transition [sr-dbg] structurally CANNOT see -- it bypasses
     * status_write entirely. The accept gate above proves IE==1 on every path
     * here, so this is a 1->0 edge by construction; its absence from all prior
     * accounting is exactly what made compose-vs-return tallies invalid. */
    ieedge_note(ctx, st, ctx->status_reg, "b-entry-compose");
    c.cause_code = 0u;                 /* interrupt exception code == 0         */
    if (vector_pc_out) *vector_pc_out = 0x80000180u;           /* +0x180 int vec*/
    return 0;
}

int ijim_exec_cp0_compare_reached(void) {
    /* Pure observation, unsigned forward crossing since Count rebase:
     * reached iff (count - compare) mod 2^32 <= (count - base) mod 2^32.
     * DELIVERY (Cause.IP7 + vector) is G1/async-injection scope and absent. */
    uint32_t count = ijim_exec_cp0_count_now32();
    uint32_t base  = c.count_base;
    return ((uint32_t)(count - c.compare) <= (uint32_t)(count - base)) ? 1 : 0;
}

void ijim_exec_cp0_record_address_exception(uint32_t vaddr, uint32_t code) {
    /* ares memory.cpp:230-234 (addressException): BadVaddr = vaddr;
     * Context.badVirtualAddress = vaddr >> 13 (also XContext — unmodeled).
     * Cause.exceptionCode = code (exceptions.cpp trigger, applied when EXL==0;
     * we record unconditionally as a DIAGNOSTIC, and we do NOT set EXL or EPC
     * — the emitted C model has no guest PC to record (gap G1), declared). */
    c.bad_vaddr = vaddr;
    c.context_badshift = (vaddr >> 13) & 0x7FFFFu;
    if (!ijim_exec_cp0_exception_level()) {
        c.cause_code = code & 0x1Fu;   /* exceptions.cpp:20-22 gate on EXL==0 */
    }
}

/* [ie13] Shared RFE Status restore core (non-error path). Silicon law for the
 * MIPS R4300i family (the pair inverse of the entry shift implemented in
 * take_pending_exception above): IE <- oldEXL-carrier; EXL <- 0. ares models
 * the two bits as independent fields and its CPU::ERET() (interpreter-scc.cpp
 * :291-306) clears exceptionLevel without consuming the carrier — sound there
 * because ares never shifts on entry either. THIS substrate shifted on entry
 * per silicon, so it MUST restore on return or every carried IE dies at the
 * first RFE (that asymmetry was the intrEnableS13 idle-starvation root cause).
 * ROM-side proof the corpus relies on the carrier round-trip:
 * os_thread_suspend_park saves liveSR|2 (@0x4003CCFC ori / @0x4003CD00 sw),
 * dispatch compose mtc0's parked words back (@0x4003CE90 through the mask-law
 * write which now admits bit1 per interpreter-scc.cpp:188), and every context
 * home ends with the guest-authored recomp_cp0_eret (@0x4003CFBC). */
static void rfe_restore_ie_from_exl(recomp_context *ctx) {
    uint32_t st = ctx->status_reg;
    ctx->status_reg = (st & ~0x3u) | ((st >> 1) & 1u);   /* IE<-oldEXL; EXL<-0 */
}

void ijim_exec_cp0_eret_restore_ie_from_exl(void) {
    /* Exported seam for the host-side context latch (os_sched ctx_load): the
     * organic island pairs its masked mtc0 with an RFE; a host re-latch of the
     * SAME T_CONTEXT.sr word must reproduce the composed post-RFE value, not
     * the pre-RFE raw carrier (bit2 error-level eras are left untouched). */
    recomp_context *ctx = bound_ctx();
    if (!ctx || (ctx->status_reg & 0x4u)) return;
    const uint32_t ie_old_d = ctx->status_reg;   /* [ieEdgeAttributionIEW896] */
    rfe_restore_ie_from_exl(ctx);
    /* [ieEdgeAttributionIEW896] site (d): host re-latch of a T_CONTEXT.sr
     * word. This IE is authored by the HOST, not by a guest mtc0, so it must
     * be attributable separately from site (a). */
    ieedge_note(ctx, ie_old_d, ctx->status_reg, "d-host-relatch");
}

uint32_t ijim_exec_cp0_eret_apply_register_side(void) {
    /* ares interpreter-scc.cpp:291-303 (ERET):
     *   if ERLOP(bit2): PC=epcError; ERLOP=0
     *   else:           PC=epc;      EXL(bit1)=0  (+ [ie13] IE <- old EXL)
     *   llbit=0  (our substrate emits no LL/SC — scd-class body is stubbed;
     *             declared divergence, nothing to clear).
     * The PC transfer CANNOT be performed from this seam (no guest-PC in the
     * C model, hooks_spec seq 48 + governance item 39): we apply the register
     * side only and return the PC-restore target for the REPORT line. */
    recomp_context *ctx = bound_ctx();
    c.eret_observed = 1;
    const uint32_t ie_old_c = ctx ? ctx->status_reg : 0u; /* [ieEdgeAttributionIEW896] pre-state */
    if (sr_trace_enabled())
        fprintf(stderr, "[sr-dbg] ERET st=%08X -> %s epc=%08X pending=%04X tick=%llu\n",
                ctx ? ctx->status_reg : 0u,
                (ctx && (ctx->status_reg & 0x4u)) ? "erl-clear" : "IE<-EXL,EXL=0",
                c.epc, c.pending_ip,
                (unsigned long long)(ijim_exec_clock()
                    ? ijim_clock_now(ijim_exec_clock()) : 0ull));
    if (ctx && (ctx->status_reg & 0x4u)) {          /* ERLOP (error level) */
        /* epcError (reg30) is unmodeled (not routed, zero measured traffic):
         * declared -- we return 0 and clear bit2 only. The row still carries
         * the CP0 EPC REGISTER value (c.epc); the ERLOP case is separately
         * visible as bit2 set in the emitted old= word. */
        ctx->status_reg &= ~0x4u;
        ieedge_note_eret(ctx, ie_old_c, ctx->status_reg);   /* [iew896G] */
        c.eret_last_epc = 0u;
        return 0u;
    }
    if (ctx) rfe_restore_ie_from_exl(ctx);          /* [ie13] carrier restore */
    /* [ieEdgeAttributionIEW896] site (c): organic island return. A SECOND
     * return against one already-consumed carrier arrives here with EXL clear,
     * so IE <- oldEXL lands 0 and IE dies permanently. This row is the one
     * that distinguishes "our save/restore path killed IE" from "the guest
     * disabled it itself at site (a)".
     * [iew896G] emitted via ieedge_note_eret so the row carries this return's
     * EPC / composed Cause / Cause.IP / old IE+EXL. */
    ieedge_note_eret(ctx, ie_old_c, ctx->status_reg);
    c.eret_last_epc = c.epc;
    return c.epc;
}

int ijim_exec_cp0_eret_observed(void) { return c.eret_observed; }

/* ---- staging accessors for ijim_exec_tlb.c --------------------------------- */
uint32_t ijim_exec_cp0_staged_index(void)     { return c.index_tlbench & 0x3Fu; }
uint32_t ijim_exec_cp0_staged_entry_hi(void)  { return c.entry_hi; }
uint32_t ijim_exec_cp0_staged_entry_lo0(void) { return c.entry_lo0; }
uint32_t ijim_exec_cp0_staged_entry_lo1(void) { return c.entry_lo1; }
uint32_t ijim_exec_cp0_staged_page_mask(void) { return c.page_mask; }

void ijim_exec_cp0_load_staged_from_tlb(uint32_t entry_hi, uint32_t lo0,
                                        uint32_t lo1, uint32_t page_mask) {
    c.entry_hi  = entry_hi  & 0xFFFFE0FFu;
    c.entry_lo0 = lo0 & 0x3FFFFFFFu;
    c.entry_lo1 = lo1 & 0x3FFFFFFFu;
    c.page_mask = page_mask & (0x0FFFu << 13);
}

/* ---- [randomSeamRL352] CANDIDATE Random models (build-local experiment ----
 * flags, NEVER shipped knobs): -DIJIM_RL352_M1 (VR4300 datasheet shape) and
 * -DIJIM_RL352_M2 (ares getControlRandom law at deterministic seed 0). The
 * default branch (Knuth-hash of the Count view) is untouched when neither
 * flag is set; the era-battery adjudicates. See docs/randomSeamRL352 report.
 *
 * M1 HARDWARE TRUTH (NEC VR4300 U10504EJ7V0UM00 §"Random Register (1)" +
 * SGI R4300i datasheet Rev0.3 §"The Random register"): "This register
 * decrements on every instruction executed. The values range between a low
 * value determined by the TLB Wired register and an upper bound of
 * TLBENTRIES-1... Upon system reset, or when the Wired register is written,
 * this register will be set to the upper limit." => Random = 31 - (N mod 32)
 * for Wired=0, N = guest instructions retired since reset (our Wired is the
 * banked fixed-0 law; reg6 has zero measured writes). The instruction feed
 * is ijim_cpu_block_charge's static-region retirement census (charged total
 * == retired MIPS instructions per the O-b charge law); quantization: a
 * region's whole N is noted at its ENTRY charge anchor, so a Random read
 * inside region R sees R already decremented — bounded phase skew vs the
 * per-instruction silicon, declared.
 *
 * M2 REFERENCE LAW (ares): getControlRandom() (n64/cpu/interpreter-scc.cpp
 * :269-272) = engine.draw % (32 - wired) + wired over the shared N64 Random
 * PCG engine (ares/ares/random.hpp: LCG mult 6364136223846793005, xorshift-
 * rotate step; random() = step()<<32|step()). Default power() seeds it from
 * host clock() (n64/system/system.cpp:433-440) => NOT reproducible; the
 * "Deterministic Entropy" developer option seeds (0,0) — the mode the
 * campaign's own c0probe/BI248 reference probes banked ("deterministic
 * entropy seed 0"). M2 replays THAT mode: engine state initialized exactly
 * as Random::seed((n64)0) (state=0, increment=1, step, +=0, step), one
 * draw consumed per random_index() call (1:1 with ares TLBWR's single
 * getControlRandom; corpus has ZERO guest mfc0 $1 reads, verified; ares'
 * other engine consumers — rdram degrade, gamepak format, RSP PC-when-
 * halted reads — are out of the consumption model, declared divergence).
 * Signed C++ modulo semantics of getControlRandom are replicated verbatim:
 * a negative draw % 32 yields a negative remainder which TLBWR's (u8) cast
 * maps to >=225, tripping ares' `index >= TLB::Entries` SILENT-DROP guard
 * (tlbwr no-ops). That quirk is part of the reference law and is NOT
 * papered over. */
#ifdef IJIM_RL352_M1
static uint64_t g_rl352_retired_insns;   /* N since cold-boot reset        */
void ijim_exec_cp0_rl352_note_insns(uint32_t n) { g_rl352_retired_insns += n; }
#endif
#ifdef IJIM_RL352_M2
static uint64_t g_rl352_pcg_state, g_rl352_pcg_inc;
static int      g_rl352_pcg_init;
static int32_t rl352_pcg_step(void) {
    uint64_t st = g_rl352_pcg_state;
    g_rl352_pcg_state = st * 6364136223846793005ull + g_rl352_pcg_inc;
    uint32_t xs = (uint32_t)((st >> 18 ^ st) >> 27);
    uint32_t rot = (uint32_t)(st >> 59);
    return (int32_t)((int32_t)xs >> rot) |
           (int32_t)((uint32_t)xs << ((-(int32_t)rot) & 31));
}
static int64_t rl352_pcg_draw(void) {   /* ares random(): (n64)step()<<32 | step() */
    return ((int64_t)rl352_pcg_step() << 32) | (int64_t)rl352_pcg_step();
}
static void rl352_pcg_seed0(void) {     /* ares Random::seed((n64)0): seq=0 */
    g_rl352_pcg_state = 0; g_rl352_pcg_inc = 1;
    (void)rl352_pcg_step();
    g_rl352_pcg_state += 0;
    (void)rl352_pcg_step();
}
#endif

uint32_t ijim_exec_cp0_random_index(void) {
#ifdef IJIM_RL352_M1
    /* VR4300-shape: reset value 31, decrement-per-retired-insn, wrap [0,31]. */
    return 31u - (uint32_t)(g_rl352_retired_insns % 32u);
#elif defined(IJIM_RL352_M2)
    /* ares-shape at deterministic seed 0 (see header block). Wired=0. */
    if (!g_rl352_pcg_init) { rl352_pcg_seed0(); g_rl352_pcg_init = 1; }
    int64_t r = rl352_pcg_draw() % (int64_t)(32u - 0u);   /* signed C++ % */
    return (uint32_t)(uint8_t)(int64_t)r;  /* ares (u8) cast: >=225 ⇒ the
                                            * TLBWR guard no-ops the commit,
                                            * faithful to interpreter-scc
                                            * :364-367. */
#else
    /* [fetchGateFN254] Declared divergence from ares host random() (see
     * header), RE-SHAPED per BM252 TOP_RISK measurement (docs/fetchPagingBK250
     * + pagerChainCureBM252 §4-R1 + this lane's A1 leg): hardware EntryRandom
     * is a free-running bit stream tied to the CLOCK, not to the number of
     * tlbwr commits (MIPS R4000/R4300 IDT; ares approximates it with a fresh
     * uniform draw at interpreter-scc.cpp:366 getControlRandom()). The old
     * per-commit round-robin starting at 0 was deterministic but adversarial:
     * libultra's own boot installer puts the ROM 8 MiB identity map in slot 0
     * (TLBWIT #32 @tick 33044, staged Index=0), so the FIRST organic demand-
     * pager tlbwr necessarily cannibalized it -> __osVirtualToPhysical -8
     * poison -> rc=3 @~1.65M (both BK/BM worlds and FN A1 reproduced it).
     * New shape samples the SIMULATED-CLOCK-PURE Count view (cpEpochL pin:
     * sim tick == CP0 Count) through Knuth's multiplicative hash (TAOCP
     * Vol.2 6.4(M), constant floor(2^32/phi)=2654435761, top 5 bits): zero
     * lane-tuned constants, guest-instruction-time-driven like silicon's
     * cycle-fed register, near-uniform over slots AND decorrelated across the
     * ~20-tick spacings between pager services (identity mod 32 would alias
     * those spacings into collisions). Wired stays fixed 0 (reg6 unrouted,
     * zero measured writes — unchanged law).
     *
     * [randomSlotExclusionWE499] TEMPORARY OWNER-SANCTIONED DECLARED
     * DIVERGENCE from silicon AND Ares vendor emulation (eligibility there is
     * [0..31]; real hardware self-heals via full-TLB refill on 0x40xxxxxx);
     * retire when S2-B alias-layer rebuild restores self-healing.
     * Ruling: docs/ownerDecisionBriefOD493_2026-11-27.md Q1 (approved
     * 2026-11-27), implemented by lane randomSlotExclusionWE499. Clause: the
     * RANDOM eligibility universe excludes every TLB slot whose CURRENT
     * content matches the boot-installed handle-window identity map
     * (EntryHi==0x40000000 && PageMask==0x007FE000) — matched BY ENTRY
     * CONTENT AT SELECTION TIME via the CP0-visible mirror, never by a
     * hardcoded slot number: if the map is legitimately overwritten or
     * re-installed elsewhere, the exclusion follows the content. Eligible
     * drawn slots pass through bit-for-bit (the clause REDIRECTS a hit on an
     * excluded slot forward to the next eligible slot with wrap-around; it
     * does not re-roll unrelated draws). Degenerate guard: if EVERY slot
     * carried the signature we fall back to the full [0..31] universe with a
     * one-time STDERR notice instead of looping forever. Storage note: the
     * mirror keeps the SYNCHRONIZED PageMask (commit_staged stores
     * sync_page_mask(raw)) and sync_page_mask(0x007FE000)==0x007FE000
     * (idempotent; receipt tests/exec_core/test_ec_tlb_cop0.c:179), so
     * comparing stored fields against the raw ruling constants is exact. The
     * RL352 M1/M2 experiment branches above stay byte-frozen (closed
     * experiments kept reproducible for their banked legs; neither compiles
     * into any shipped build, so this clause governs the sole shipped
     * model). */
    const ijim_clock_t *cst = ijim_exec_clock();
    const uint32_t cnt = cst ? (uint32_t)ijim_clock_now(cst) : 0u;
    uint32_t v = ((uint32_t)(cnt * 2654435761u)) >> 27;   /* 5-bit scatter */

    /* [randomSlotExclusionWE499] scan the live mirror for the window
     * signature (32 entries per MIPS R4300, ijim_exec_tlb.c:16 EC_TLB_ENTRIES;
     * scan cost trivial — sole consumer ijim_exec_tlb.c fires once per organic
     * tlbwr commit, 53 times across a 161M-tick era). */
    {
        int excl[32];
        int n_excl = 0;
        for (int i = 0; i < 32; i++) {
            uint32_t ehi = 0, pm = 0;
            const int loaded = ijim_exec_tlb_mirror_get(i, &ehi, NULL, NULL, &pm);
            excl[i] = (loaded && ehi == 0x40000000u && pm == 0x007FE000u);
            n_excl += excl[i];
        }
        if (n_excl >= 32) {           /* degenerate: nothing eligible       */
            static int warned;
            if (!warned) {
                warned = 1;
                fprintf(stderr, "[we499dbg] RANDOM exclusion DEGENERATE:"
                        " all 32 slots carry the handle-window signature;"
                        " falling back to full [0..31] universe (one-time)\n");
            }
            return v;                 /* declared fallback, never hang      */
        }
        while (excl[v]) v = (v + 1u) & 31u;  /* forward probe: REDIRECT, not
                                              * re-roll; terminates because
                                              * n_excl < 32 here             */
    }
    return v;
#endif
}

void ijim_exec_cp0_rl352_reset_counters(void) {
    /* VR4300 reset law: Random <- TLBENTRIES-1 (Wired <- 0) at cold AND soft
     * reset; model this by rewinding the M1 retirement counter at cp0 reset.
     * M2 keeps its engine state (ares power(reset=true) skips re-seeding;
     * our single process models ONE power-on anyway). No-op unless armed. */
#ifdef IJIM_RL352_M1
    g_rl352_retired_insns = 0;
#endif
}

typedef struct {
    ec_cp0_t c;
    uint32_t pending_ip_mirror;
    uint64_t next_cmp_tick;
    uint64_t rl352_retired_insns;
    uint64_t rl352_pcg_state;
    uint64_t rl352_pcg_inc;
    int      rl352_pcg_init;
} ec_cp0_ckpt_t;

size_t ijim_exec_cp0_ckpt_size(void) { return sizeof(ec_cp0_ckpt_t); }

int ijim_exec_cp0_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(ec_cp0_ckpt_t)) return -1;
    ec_cp0_ckpt_t snap;
    memset(&snap, 0, sizeof(snap));
    snap.c = c;
    snap.pending_ip_mirror = g_ijim_cp0_pending_ip;
    snap.next_cmp_tick = g_ijim_cp0_next_cmp_tick;
#ifdef IJIM_RL352_M1
    snap.rl352_retired_insns = g_rl352_retired_insns;
#endif
#ifdef IJIM_RL352_M2
    snap.rl352_pcg_state = g_rl352_pcg_state;
    snap.rl352_pcg_inc = g_rl352_pcg_inc;
    snap.rl352_pcg_init = g_rl352_pcg_init;
#endif
    memcpy(buf, &snap, sizeof(snap));
    return 0;
}

int ijim_exec_cp0_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(ec_cp0_ckpt_t)) return -1;
    ec_cp0_ckpt_t snap;
    memcpy(&snap, buf, sizeof(snap));
    c = snap.c;
    g_ijim_cp0_pending_ip = snap.pending_ip_mirror;
    g_ijim_cp0_next_cmp_tick = snap.next_cmp_tick;
#ifdef IJIM_RL352_M1
    g_rl352_retired_insns = snap.rl352_retired_insns;
#endif
#ifdef IJIM_RL352_M2
    g_rl352_pcg_state = snap.rl352_pcg_state;
    g_rl352_pcg_inc = snap.rl352_pcg_inc;
    g_rl352_pcg_init = snap.rl352_pcg_init;
#endif
    return 0;
}
