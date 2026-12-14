/* ijim_v2 — L2 DEVICE WINDOW (MMIO) register dispatch — header.
 *
 * Lane v2DevWindowW2. This module models the *register latch / timing / status*
 * semantics of the device windows the authentic boot walk actually touches, and
 * nothing else. It is the substrate answer to "what would the hardware return",
 * which docs/LAYERING.md lists as legitimate substrate; it NEVER answers
 * "what would the coprocessor have computed", which is the fabrication line.
 *
 * ── THE FENCE (read this before adding a register) ──────────────────────────
 *   ALLOWED  : power-on register values (cited), write latches, read-back
 *              composition, read-only-ness, busy bits with tick-derived
 *              expiry, bus-latch interlocks, and LOUD refusal for anything the
 *              model does not possess.
 *   FORBIDDEN: inventing a coprocessor result — faking an RSP/RDP "task
 *              complete", an already-finished flag, a display-list output, an
 *              interrupt that made a spin loop exit, or bytes of the PIF boot
 *              ROM. Those paths REFUSE with a named code (IJIM_DEVWIN_DENY_*)
 *              and are recorded in the access witness so the next leg can see
 *              the exact request that was refused.
 *   No register in this file has a value that came from anywhere other than a
 *   cited reference implementation, the simulated tick clock, or a previous
 *   guest write that the same cited reference would have latched.
 *
 * ── WINDOW OWNERSHIP (hardware truth, cited) ────────────────────────────────
 * Physical decode of the device space, quoted range-for-range from
 * ~/git_repos/ares/ares/n64/memory/bus.hpp:5-19 (read) and :26-40 (write):
 *   phys <= 0x03FF_FFFF              RDRAM            (the MEMORY layer owns
 *                                                     this: see the chokepoint
 *                                                     rule below)
 *   <= 0x0407_FFFF  rsp              RSP DMEM/IMEM + SP_* I/O
 *                                    (n64/rsp/rsp.hpp:1-2 boundary: address
 *                                     <= 0x0403_FFFF is DMEM/IMEM, above that
 *                                     ioRead with index (addr & 0x1F) >> 2)
 *   <= 0x040B_FFFF  rsp.status       SP_PC_REG / SP_IBIST alias
 *   <= 0x040F_FFFF  freezeUnmapped   (bus.hpp:11) -> nothing lives here
 *   <= 0x041F_FFFF  rdp              display-list regs
 *   <= 0x042F_FFFF  rdp.io           DPC_START / DPC_END / DPC_STATUS
 *   <= 0x043F_FFFF  mi               MI_INIT_MODE / MASK / INTR
 *   <= 0x044F_FFFF  vi               (n64/vi/io.cpp)      MODELLED
 *   <= 0x045F_FFFF  ai               AI
 *   <= 0x046F_FFFF  pi               PI regs (n64/pi/io.cpp) MODELLED
 *   <= 0x047F_FFFF  ri               RI
 *   <= 0x048F_FFFF  si               SI regs (n64/si/io.cpp) MODELLED
 *   <= 0x04FF_FFFF  freezeUnmapped   (bus.hpp:16)
 *   <= 0x1FBF_FFFF  pi               cart window
 *   <= 0x1FCF_FFFF  si -> PIF        PIF ROM + RAM (n64/pif/io.cpp:1-17)
 *                                                     MODELLED (RAM) /
 *                                                     MISSING-INPUT (ROM)
 *   <= 0x7FFF_FFFF  pi               cart window
 *
 * ── CHOKEPOINT RULE (no second translation path) ───────────────────────────
 * Addresses arrive as 32-bit guest addresses in ANY alias view and are
 * canonicalized by the ONE normalizer, ijim_ptr_normalize
 * (src/l2_substrate/mem.h:62), then masked to the 29-bit physical form. This
 * module has NO region-tag logic of its own and REFUSES to serve any address
 * the memory layer owns (IJIM_DEVWIN_DENY_NOT_DEVICE): RDRAM stays reachable
 * exclusively through ijim_mem_readNN / ijim_mem_writeNN (mem.c ->
 * ijim_tlb_translate).
 *
 * ── SIMULATED-CLOCK LAW ─────────────────────────────────────────────────────
 * Every busy bit expires on the simulated tick clock (l2_substrate/clock.h)
 * only. There is no host time-of-day or host-monotonic read anywhere in this
 * module (G-CLOCK-PURE scans src/).
 *
 * ── WHAT IS NOT WIRED (declared, not hidden) ────────────────────────────────
 *  - WIRED as of lane v2DevHookSeamW2 (DEV-HOOK-SEAM installed): the *guest*
 *    data path in src/exec_core/ijim_exec_mem.c (slot_fill / ref / ld32 /
 *    st32 / slot_commit) dispatches window-classified addresses HERE. Binding
 *    is link-time (weak references resolved by ld): a binary that links this
 *    module AND has called ijim_devwin_init (see ijim_devwin_is_armed) serves
 *    device windows natively; every other link keeps the pre-existing
 *    TLB-miss-class loud refusal unchanged (nothing silently permissive).
 *  - MI interrupt-line effects (mi.raise/lower) are NOT modeled: this module
 *    only clears the owning device's own interrupt-visible bit, as the cited
 *    reference does on its status write, and declares the MI line UNKNOWN.
 *  - VI vertical timing (VI_V_CURRENT_LINE) is UNKNOWN here: it needs the VI
 *    vertical counter, already declared TODO(VI-vertical-regs) in
 *    src/l2_substrate/vi.h:37. It REFUSES rather than inventing a scanline.
 */
#ifndef IJIM_V2_DEV_WINDOW_H
#define IJIM_V2_DEV_WINDOW_H

#include <stddef.h>
#include <stdint.h>

#include "l2_substrate/clock.h"
#include "l2_substrate/mem.h"

/* ---- which window claims an address -------------------------------------- */
typedef enum {
    IJIM_DEVW_WIN_NONE = 0,      /* RDRAM or below 0x0400_0000: memory layer   */
    IJIM_DEVW_WIN_RSP_MEM,       /* 0x0400_0000..0x0403_FFFF DMEM/IMEM         */
    IJIM_DEVW_WIN_RSP_IO,        /* 0x0404_0000..0x0407_FFFF SP_* registers    */
    IJIM_DEVW_WIN_RSP_STATUS,    /* 0x0408_0000..0x040B_FFFF SP_PC/SP_IBIST    */
    IJIM_DEVW_WIN_UNMAPPED_40C,  /* 0x040C_0000..0x040F_FFFF (ares freeze)     */
    IJIM_DEVW_WIN_RDP,           /* 0x0410_0000..0x041F_FFFF                   */
    IJIM_DEVW_WIN_RDP_IO,        /* 0x0420_0000..0x042F_FFFF (DPC)             */
    IJIM_DEVW_WIN_MI,            /* 0x0430_0000..0x043F_FFFF                   */
    IJIM_DEVW_WIN_VI,            /* 0x0440_0000..0x044F_FFFF   MODELLED        */
    IJIM_DEVW_WIN_AI,            /* 0x0450_0000..0x045F_FFFF                   */
    IJIM_DEVW_WIN_PI,            /* 0x0460_0000..0x046F_FFFF   MODELLED        */
    IJIM_DEVW_WIN_RI,            /* 0x0470_0000..0x047F_FFFF                   */
    IJIM_DEVW_WIN_SI,            /* 0x0480_0000..0x048F_FFFF   MODELLED        */
    IJIM_DEVW_WIN_UNMAPPED_490,  /* 0x0490_0000..0x04FF_FFFF (ares freeze)     */
    IJIM_DEVW_WIN_CART,          /* 0x0500_0000..0x1FBF_FFFF, 0x1FD0_0000..    */
    IJIM_DEVW_WIN_PIF_ROM,       /* 0x1FC0_0000..0x1FC0_07BF   MISSING INPUT   */
    IJIM_DEVW_WIN_PIF_RAM,       /* 0x1FC0_07C0..0x1FC0_07FF   MODELLED latch  */
    IJIM_DEVW_WIN_COUNT
} ijim_devw_window_t;

/* ---- refusal codes (every non-OK outcome is named) ------------------------ */
typedef enum {
    IJIM_DEVWIN_OK = 0,
    IJIM_DEVWIN_DENY_NOT_DEVICE,   /* memory layer owns it: refuse, no 2nd path */
    IJIM_DEVWIN_DENY_UNMAPPED,     /* no device lives there (ares freezeUnmapped)*/
    IJIM_DEVWIN_DENY_WINDOW_UNMODELED, /* window classified, no model authored   */
    IJIM_DEVWIN_DENY_OUT_OF_RANGE, /* inside a window, past its own last register*/
    IJIM_DEVWIN_DENY_ALIGN,        /* address not 4-aligned                      */
    IJIM_DEVWIN_DENY_WIDTH,        /* sub-word access: byte lanes are UNKNOWN    */
    IJIM_DEVWIN_DENY_READONLY,     /* write to a read-only register              */
    IJIM_DEVWIN_DENY_MISSING_INPUT,/* contents we do not possess (PIF boot ROM)  */
    IJIM_DEVWIN_DENY_RSP_EXEC,     /* would require RUNNING the RSP program      */
    IJIM_DEVWIN_DENY_UNMODELED_STATE, /* needs device-internal state we do not
                                       * model (VI scanline; SP_PC while running,
                                       * which the cited reference itself answers
                                       * with random())                          */
    IJIM_DEVWIN_DENY_UNMODELED_EFFECT, /* side effect needs firmware/HLE answer  */
    IJIM_DEVWIN_DENY_UNKNOWN_REG,  /* register index the cited model has no case */
    IJIM_DEVWIN_RC_COUNT
} ijim_devwin_rc_t;

const char *ijim_devwin_rc_name(ijim_devwin_rc_t rc);
const char *ijim_devwin_window_name(ijim_devw_window_t w);

/* ---- cited power-on register table (anti-coincidence anchor) -------------- */
typedef struct {
    const char *window;    /* "SI" / "PI" / "VI" / "SP" / "PIF_RAM"            */
    const char *reg;       /* register name as the cited reference names it     */
    uint32_t    offset;    /* offset inside the window's register block         */
    uint32_t    reset;     /* power-on value from the citation below            */
    uint32_t    mask;      /* bits the model stores (write mask)                */
    const char *cite;      /* file:line of the power-on / write-mask truth      */
} ijim_devwin_regrow_t;

/* Terminator: window == NULL. Printed verbatim by the test suite and the
 * report; the suite asserts the LIVE model agrees with every row. */
const ijim_devwin_regrow_t *ijim_devwin_reg_table(void);

/* ---- access witness (diagnostics for gates + the next leg) ---------------- */
typedef struct {
    uint64_t tick;         /* simulated tick at the time of the access          */
    uint32_t guest_addr;   /* as presented (any alias view)                     */
    uint32_t phys;         /* canonical physical (29-bit)                       */
    uint32_t value;        /* value read, or value written                      */
    int      is_write;
    int      rc;           /* ijim_devwin_rc_t                                  */
    int      window;       /* ijim_devw_window_t                                */
} ijim_devwin_access_t;

#define IJIM_DEVWIN_WITNESS_CAP 1024

/* ---- [dp125D] VI-window post-saturation SPOOL (transport fix, zero device
 * semantics) ---------------------------------------------------------------
 * The WIT ring above stores only the FIRST IJIM_DEVWIN_WITNESS_CAP accesses
 * boot-wide (later ones are counted, never stored). The composition-root
 * bridges_poll consumes WIT as the FUNCTIONAL feed for the l2 VI shadow,
 * BRIDGE-VI swap_buffer commits and the scanout latch, so past-cap VI-window
 * records — the guest's REAL per-retrace VI register pushes from
 * fb_vi_flip_latch — starved that feed (measured dp125d probe leg: devwin
 * VI.io[] holds origin=0x62D000/0x669000, ctrl=0x3206, h_video=0x006C02EC
 * while the shadow froze at the boot 0x280/0x311E set). The spool re-homes
 * exactly the records WIT DROPS (append is exclusive on the same bound test,
 * so accepted VI writes still reach bridge_vi_write EXACTLY ONCE), restricted
 * to the VI window. Fixed-size wrap ring, monotone serial, consumer drains
 * every pump pass; VI_SPOOL_DROPPED counts any lost-unread entry (loud, not
 * silent). No new sentinels, no knobs, device state untouched. */
#define IJIM_DEVWIN_VI_SPOOL_CAP 256u
uint64_t ijim_devwin_vi_spool_total(void);
const ijim_devwin_access_t *ijim_devwin_vi_spool_at(uint64_t serial);
uint64_t ijim_devwin_vi_spool_dropped(void);

/* [rs126] Generalized post-saturation spool: same dp125D mechanism for the
 * full functional-window set {VI, PI, SI} (declaration law at spool_for in
 * ijim_devwin.c). Non-spool windows read empty; their past-cap records are
 * counted LOUD by the WIT-STARVE census below instead. */
uint64_t ijim_devwin_spool_total(ijim_devw_window_t w);
const ijim_devwin_access_t *ijim_devwin_spool_at(ijim_devw_window_t w,
                                                 uint64_t serial);
uint64_t ijim_devwin_spool_dropped(ijim_devw_window_t w);

/* [rs126] WIT-STARVE census (declaration law at the counters in
 * ijim_devwin.c): per-window witnessed-access totals (budget consumption)
 * and the count of ACCEPTED WRITES the 1024-bound test dropped — the
 * functional-loss class the ACCEPTED-ONLY WITNESS LAW arms would have
 * consumed. Observability only; readout is capseam-gated in the root. */
uint64_t ijim_devwin_window_access_total(ijim_devw_window_t w);
uint64_t ijim_devwin_window_wit_starved_okwrites(ijim_devw_window_t w);

/* ---- [ic15] intrCadenceS15 census telemetry (observability only) ----------
 * One record per MI raise()/lower() CALL SITE HIT and one per window access.
 * Counters distinguish CALLS from state-EFFECTIVE transitions, which is how a
 * census tells an edge-tied assert apart from a level re-assert of an already
 * held line. These never influence device or CP0 state. */
typedef struct {
    uint64_t tick;         /* simulated tick of the call                      */
    unsigned src;          /* IJIM_DEVWIN_MI_* line index                     */
    int      raising;      /* 1 = raise(), 0 = lower()                        */
    int      effective;    /* did MI.line actually change as a result         */
} ijim_devwin_mi_edge_t;

typedef struct {
    uint64_t tick;
    uint32_t phys;         /* canonical physical address of the access        */
    uint32_t value;        /* value read or written                           */
    int      is_write;
    int      rc;           /* ijim_devwin_rc_t                                */
    int      window;       /* ijim_devw_window_t                              */
} ijim_devwin_acc_t;

void     ijim_devwin_mi_line_counters(uint64_t raises[6], uint64_t raise_eff[6],
                                      uint64_t lowers[6], uint64_t lower_eff[6]);
uint64_t ijim_devwin_mi_edge_total(void);
/* newest-first copy of the recent edge ring; returns number copied            */
unsigned ijim_devwin_mi_edges_recent(ijim_devwin_mi_edge_t *out, unsigned want);
/* newest-first copy of the recent access ring; returns number copied           */
unsigned ijim_devwin_accesses_recent(ijim_devwin_acc_t *out, unsigned want);
uint64_t ijim_devwin_access_total(void);

typedef struct {
    uint32_t guest_addr;   /* address that was refused                          */
    uint32_t phys;
    int      rc;           /* ijim_devwin_rc_t                                  */
    int      window;
    unsigned width;        /* access width in bits                              */
    int      is_write;
} ijim_devwin_refusal_t;

/* ---- lifecycle ------------------------------------------------------------ */
/* Bind the simulated clock (may be NULL for pure-latch testing: then busy bits
 * never expire and every write that would start a bus transfer still latches).
 * Also installs the cited power-on state and clears the witness. */
void ijim_devwin_init(const ijim_clock_t *clock);

/* Re-install the cited power-on state; keeps the witness log (so a test can
 * prove reset itself). */
void ijim_devwin_reset(void);

/* ---- OPT-IN VI vertical counter (lane fullRomExecS1) ---------------------
 * Default OFF: VI_V_CURRENT_LINE READs keep refusing DENY-UNMODELED_STATE for
 * every pre-existing binary/suite. The FULL-ROM game composition root calls
 * ijim_devwin_enable_vi_counter() to engage a tick-domain transcription of the
 * ares scanline machine (n64/vi/vi.cpp:78-90, io.cpp:34-38) whose timing
 * fields come EXCLUSIVELY from guest-authored VI_V_SYNC / VI_H_SYNC latches in
 * THIS model's own shadow; while those are unprogrammed the refusal stands.
 * Each modeled read charges DEVWIN_MMIO_TIME_CHARGE_TICKS to the BOUND
 * SIMULATED clock so a guest vertical-blank poll can terminate (ares charges
 * bus traffic to its Thread clock; no host wall clock is ever consulted).
 */
void     ijim_devwin_enable_vi_counter(void);
int      ijim_devwin_vi_counter_enabled(void);
uint64_t ijim_devwin_vi_counter_reads(void);   /* charged reads served        */
/* [capWindowsNF347] Public read of the per-charged-read time charge
 * (DEVWIN_MMIO_TIME_CHARGE_TICKS) so the tick-cap overshoot-bound test can
 * derive the W2 window bound from the SAME constant the read path bills
 * (accessor precedent: ijim_exec_mem_blkchg_quantum). */
uint64_t ijim_devwin_mmio_time_charge_ticks(void);
uint32_t ijim_devwin_vi_vcounter(void);        /* current modeled line count  */
/* [viFieldParityFeedVIF612] SIDE-EFFECT-FREE peek at the modeled device-owned
 * VI word 4 (VI_V_CURRENT_LINE) exactly as the guest READ path synthesizes it
 * (ares n64/vi/io.cpp:36-37: bit(0)=io.field, bit(1,9)=io.vcounter; our state
 * transcription vi_ctr_step_ex mirrors ares n64/vi/vi.cpp:80-84 incl. the
 * toggle law `io.field += !halfLinesPerField.bit(0)` shipped verbatim at the
 * single state site `g_vi_ctr_field`). Unlike vi_read() this charges NO clock
 * ticks, bumps NO read counter and steps NOTHING: composition roots use it to
 * feed LIVE simulated vertical field parity into RDP::VIRegister::VCurrentLine
 * so upstream serrate_select ALTERNATES across consecutive interlaced fields
 * (parallel-rdp@1cecd04 video_interface.cpp:184 &1 / :857-858 ==0 fold). The
 * value EMERGES from the substrate's scheduled scanline machine only — never a
 * host wall-clock, never an authored constant. Gate attestation on
 * ijim_devwin_vi_ctr_live(): when that is 0 the honest answer is "unmodeled"
 * and callers must pass have=0 (loud named refusal), never a guess. */
uint32_t ijim_devwin_vi_vcurrent_line_peek(void);
void     ijim_devwin_vi_timing(uint32_t *hlpf, uint32_t *qld, uint32_t *coincidence);

/* ---- [tj16] VI coincidence pump (replaces the retired tick-heartbeat MI::VI
 * raise in app sync_mi_lines) -----------------------------------------------
 * Advance the SAME guest-programmed vertical machine as the read path from the
 * simulated clock and assert MI::IRQ::VI ONLY on the cited scanline-compare
 * condition (ares n64/vi/vi.cpp:77-135; see implementation for the verbatim
 * law + citations). No-op while disabled/inactive/unprogrammed => a game that
 * has not programmed the display NEVER sees a VI interrupt. Call once per
 * composition-root step-loop boundary with the bound simulated tick. */
void     ijim_devwin_vi_pump(uint64_t now_tick);
/* [adp20] asyncDevicePumpS20 dry-run deadline query on the SAME stepping core:
 * earliest future raise boundary without touching machine/clock state.
 * Returns 0 (fills ticks/boundary), -1 not clocking or regs unprogrammed,
 * -2 compare condition unreachable inside 3 cited field spans. */
int      ijim_devwin_vi_ticks_to_coincide(uint64_t now, uint64_t *ticks_out,
                                          uint64_t *boundary_out);
uint64_t ijim_devwin_vi_coincide_events(void);     /* law-driven raises total */
uint64_t ijim_devwin_vi_last_coincide_tick(void);
uint64_t ijim_devwin_vi_next_line_tick(void);
uint64_t ijim_devwin_vi_next_coincide_tick_cached(uint64_t now);
uint8_t *ijim_devwin_rsp_dmem_ptr(void);  /* [perfRealtime] direct 4 KiB BE DMEM */
uint8_t *ijim_devwin_rsp_imem_ptr(void);  /* [perfRealtime] direct 4 KiB BE IMEM */
extern uint64_t g_ijim_devwin_write_seq;
int      ijim_devwin_vi_ctr_live(void);            /* active && programmed    */

/* ---- [cs75] CAPTURE-SEAM: raise-ordinal stop/capture trigger --------------
 * (capSeamS75). Configuration is the FORENSIC SENTINEL env var
 * IJIM_DBG_CS75_SEAM="<decimal ordinal>=1>" — read ONCE at the first raise
 * event, same sentinel class as IJIM_DBG_PIW / IJIM_DBG_SR. UNSET => the seam
 * is inert and default boots stay byte-identical (no extra output, no extra
 * state consulted).
 *
 * LAW: the VI raise ordinal counter here is ijim_devwin_vi_coincide_events()
 * (the law-driven coincidence raises of ijim_devwin_vi_pump), NOT the L2
 * IJIM_TICKS_PER_VI_FRAME heartbeat witness count, which is a 1000-tick latch
 * index and carries no field-ordinal meaning. When the pump's fire block
 * reaches the configured ordinal it records the anchor tick, snapshots the VI
 * io[] window, notifies the composition root's observer, and sets a
 * PUMP-TAIL flag; the root then stops the leg at that ordinal (exit code from
 * its own accepted set — the seam never picks one) rather than on a step
 * budget, which is what makes a capture ORDINAL_EXACT instead of
 * STEP_APPROXIMATE. Nothing here fabricates VI state or writes guest-visible
 * registers; an unreachable target is a NAMED refusal, never a substitution.
 *
 * TIMELINE (owner-timeline-law, verified here by tests/dev_window/
 * test_devwin_capseam.c): raise ordinal K corresponds to gold field K-1
 * (delta 0) and lands at tref + (K-1) * ijim_devwin_vi_field_period()
 * (within the +-1 tick/field Bresenham carry declared at vi_line_period_ticks
 * [viPeriodAH227]; the ceil grid is >= every realized field period), with
 * the two legitimate per-leg T_ref epochs 9845 and 9846 (they differ by one
 * extra 1-tick MMIO charge upstream of VI epoch-init). Anchor every claim on
 * the leg's OWN coincide_events=1 tick — absolute ticks are not quotable. */
void     ijim_devwin_capseam_set_observer(void (*cb)(uint64_t ordinal,
                                                    uint64_t tick));

/* ---- [captureHarnessAI228] dense per-field capture seam -------------------
 * A SECOND observer slot on the SAME law-driven coincidence raise that the
 * capseam rides (vi_ctr_step_ex fire block, ares n64/vi/vi.cpp:100-118).
 * Unlike the capseam (single target ordinal, leg-stop semantics), this fires
 * on EVERY raise with (ordinal, tick) — the field-boundary event stream a
 * dense per-VI-field capture needs. NO new guest-visible event is minted:
 * the callback observes the exact raise the MI::VI line already saw.
 * NULL (the default) => the call site is one predictable branch-false test:
 * default boots are byte-identical (zero prints, zero state consulted).
 * The observer is OBSERVATION-ONLY by contract: it must never write device
 * state, MI lines, or the clock (enforced by its consumer, see
 * src/dev_window/ijim_fieldcap.c law header). */
void ijim_devwin_set_vi_raise_observer(void (*cb)(uint64_t ordinal,
                                                 uint64_t tick));

/* ---- [poisonCellAutopsyPOIC594] address-keyed readback witness seam -------
 * An INDEPENDENT fourth observer on the SAME law-driven coincidence raise.
 * Motivation: the dense-capture slot above is single-owner and held by the
 * fieldcap harness whenever a camera leg arms it; an address-keyed guest-RAM
 * cell-history sampler must still run on such legs, so it rides its own slot.
 * Identical semantics otherwise: fires on EVERY raise with (ordinal, tick),
 * NULL (default) => one predictable branch-false test (default boots byte-
 * identical), and the observer is OBSERVATION-ONLY by contract (never writes
 * device state, MI lines, the clock, or guest memory). */
void ijim_devwin_set_vi_readback_witness(void (*cb)(uint64_t ordinal,
                                                   uint64_t tick));

/* ---- [fixALiteTS388 FIX-A-lite] scanout-refresh observation seam --------
 * A THIRD observer slot on the SAME law-driven scanline machine, but fired at
 * the SCANOUT-REFRESH line rather than the coincidence-raise line. This closes
 * the divergence this file's own law declared ("the vstart scanout refresh
 * (ares n64/vi/vi.cpp:88-98) drives no state we expose"): the reference
 * corpus (gold headless + Ares) snapshots VI.io[] at THAT line, while the
 * raise seam snapshots ~17 half-lines earlier, so a raise-latched register
 * file describes field N-1 relative to the pixels field N shows
 * (docs/fieldPhaseQO385_impl_2026-11-26.md SS4 SPEC SS6 FIELD-PHASE
 * ATTACHMENT LAW).
 *
 * FIRES inside vi_ctr_step_ex() immediately after the increment/wrap block
 * (vi.cpp:80-84) when g_vi_ctr_vcounter == ((VI.io[10] >> 16) >> 1), i.e.
 * the vstart half-line where ares runs screen->frame() (vi.cpp:88-98). The
 * ordinal passed is the ALREADY-COUNTED g_vi_coincide_n (raise count so far),
 * so the consumer's field = ordinal-1 naming does NOT move: the refresh of the
 * cycle that began with raise #K is reported with ordinal K.
 *
 * PAIRING PRECONDITION (holds for this ROM): the coincidence line precedes the
 * refresh line within a cycle (VI_V_INTR>>1 = 1 <= vstart>>1 = 18), so the
 * raise of cycle K has already incremented the ordinal when the refresh of
 * cycle K fires. A ROM that programmed refresh-before-raise would report the
 * refresh under the previous cycle's ordinal; the consumer guards against a
 * wrong-field pairing by matching the refresh ordinal against the field it has
 * pending (see src/dev_window/ijim_fieldcap.c fc_on_refresh).
 *
 * GATED EXACTLY LIKE g_vi_raise_observer: the whole comparison sits behind
 * `if (g_vi_refresh_observer)`, and the fire additionally requires do_raise
 * (the capture pump's event stream) and !dry_run (the deadline probe must not
 * mint phantom refreshes). An UNARMED leg (NULL, the default) executes ONE
 * predictable branch-false test per simulated line and mints NO MI event, no
 * clock write, no state change, no print — default boots stay byte-identical.
 * The callback is OBSERVATION-ONLY by contract (reads VI.io[], never writes). */
void ijim_devwin_set_vi_refresh_observer(void (*cb)(uint64_t ordinal,
                                                   uint64_t tick));

/* Read-only view of the VI window's 14 latched MMIO words (VI.io[0..13],
 * word-index identity per the tri-source map cited in rdp_backend/ijim_rdp_be.h:
 * 0 CONTROL, 1 DRAM_ADDRESS, 2 H_WIDTH, 6 V_SYNC, 9 H_VIDEO, 10 V_VIDEO,
 * 12 X_SCALE, 13 Y_SCALE). Valid for process lifetime; NEVER write through it. */
const uint32_t *ijim_devwin_vi_io_view(void);

/* Accepted-write ever-mask: bit i set iff word i of the VI window received at
 * least one DISPATCH-AND-ACCEPTED (rc==IJIM_DEVWIN_OK) guest write this boot —
 * the same evidence class the backend's substrate_vi_write_bits() derives from
 * the WIT ring (refused stores prove nothing, [cs37b][F1] law). The mask is
 * monotone between resets and cleared by ijim_devwin_reset() with the rest of
 * the power-on reinstall. */
unsigned ijim_devwin_vi_io_written_mask(void);
uint64_t ijim_devwin_capseam_target(void);         /* 0 => seam UNARMED       */
int      ijim_devwin_capseam_config_refused(void); /* malformed sentinel only */
const char *ijim_devwin_capseam_config_raw(void);  /* bounded echo for report */
int      ijim_devwin_capseam_fired(void);          /* pump-tail stop request  */
uint64_t ijim_devwin_capseam_fire_ordinal(void);
uint64_t ijim_devwin_capseam_fire_tick(void);      /* anchored tick of raise  */
uint64_t ijim_devwin_capseam_tref_tick(void);      /* leg T_ref (raise #1)    */
const uint32_t *ijim_devwin_capseam_latch_io(void);/* VI io[] at raise, NULL  */
int      ijim_devwin_capseam_not_reached(void);    /* SEAM-NOT-REACHED pending*/
uint64_t ijim_devwin_vi_field_period(void);        /* tick-domain ceil law from
                                                  * io[], 0=NA [viPeriodAH227] */
uint64_t ijim_devwin_capseam_expected_tick(uint64_t tref, uint64_t ordinal);

/* ---- OPT-IN RI (RDRAM Interface) register model (lane bootStageSeedS8) ---
 * Default OFF: every RI access keeps refusing DENY-WINDOW-UNMODELED (asserted
 * by tests/dev_window/test_devwin_registers.c:216-220). The FULL-ROM
 * composition root calls ijim_devwin_enable_ri() to engage a store/load
 * round-trip transcription of ares n64/ri/io.cpp (readWord :1-51, writeWord
 * :53-99, decode index=(addr&0x1f)>>2) whose power-on truth io={} is CITED
 * from ri/ri.cpp:20-25. This window is the RDRAM config block the console
 * boot chain's sizing stage programs (decoded cart-blob writes at
 * file[0x94]/[0xAC]/[0xB4]/[0xB8]/[0xD4] and [0x380]: offsets +0x00/+0x04/
 * +0x08/+0x0C/+0x10); accepting these genuine hardware-boundary registers is
 * legitimate WINDOW MODELING with citation — never arbitrary-RAM widening.
 * Like MI, RI deliberately has NO reg_table rows (default-OFF cannot satisfy
 * the §1 read-back contract; citations live verbatim in the .c section). */
void ijim_devwin_enable_ri(void);
int  ijim_devwin_ri_enabled(void);

/* ---- OPT-IN AI (Audio Interface) register model (lane intrEnableS13 [ie13])
 * DEFAULT-OFF keeps DENY-WINDOW-UNMODELED for 0x0450xxxx (pinned by
 * tests/dev_window/test_devwin_registers.c). Engaged by the FULL-ROM
 * composition root because os_interrupt_handler_entry's MI-line walk acks the
 * power-on-pending AI line through an AI_STATUS store (@0x4003CA40). Law
 * transcription of ares n64/ai/io.cpp with two cited side effects
 * (raise-on-enqueue :43-51, ack-lower :58-61). [aiDrainC195] CURE: the DMA
 * drain + slot-promotion edge (ares ai/ai.cpp:38-57) is now modelled lazily on
 * device-window traffic — register-visible consequences only (dmaLength[0]
 * countdown, count promotion, MI.AI raise), ZERO sample-byte contact; the DAC
 * OUTPUT STREAM stays declared-unmodelled (no host audio sink; see .c section).
 * [aiCadenceH199] cadence rides the MEASURED cycles->ticks ratio
 * (DEVWIN_AI_CYCLES_PER_TICK in .c; derivation docs/aiCadenceH_status.md STEP-0).
 * No reg_table rows, same rationale as MI/RI above. */
void ijim_devwin_enable_ai(void);
int  ijim_devwin_ai_enabled(void);
/* ---- [audioOutputSinkCureAOSC827] host PCM sink observer ------------------
 * A PURE OBSERVER on the AI drain FIFO: when slot0's bytes finish draining
 * (promotion or silicon end-of-transfer retire), the registered callback is
 * handed the ORIGINAL enqueue-latched (AI_DRAM_ADDRESS physical, full length)
 * so a HOST-side consumer can copy the played payload out of RDRAM. Zero
 * guest-visible effect by construction: called AFTER every timing/register
 * mutation of the retire step, never on any read-back path; an unregistered
 * (NULL) sink costs one branch. The callback MUST NOT touch guest memory or
 * device state (observe-only law) and must never block the guest thread —
 * fire-and-forget semantics live in the consumer. Registration itself writes
 * no register, latches nothing observable, prints nothing. */
typedef void (*ijim_devwin_ai_sink_fn)(uint32_t dram_paddr, uint32_t len);
void ijim_devwin_set_ai_sink_cb(ijim_devwin_ai_sink_fn cb);
/* Latched DACRATE-derived sample rate per the SAME law ai_dac_period_ticks()
 * uses (ares n64/ai/io.cpp:64-73): DEVWIN_AI_VIDEO_NTSC_HZ/(dacRate+1).
 * Read-only latch getter for the sink/WAV format header. */
uint32_t ijim_devwin_ai_sample_rate_hz(void);
/* [musyxLockMC382 _DBG AIMC] observe-only AI write ledger + state snapshot
 * (see ijim_devwin.c AI section law). */
void ijim_devwin_ai_ledger_enable(void);
uint64_t ijim_devwin_ai_ledger_rows(void);
int  ijim_devwin_ai_ledger_get(uint64_t i, uint64_t *tick,
                               uint32_t *idx, uint32_t *data);
void ijim_devwin_ai_snap(uint32_t *length0, uint32_t *length1, uint32_t *count,
                         uint32_t *enable, uint32_t *dac_rate, uint32_t *carry,
                         uint64_t *promotions, uint64_t *retires,
                         uint64_t *first_complete);
/* [aiDrainC195] read-only observability for AI DMA retirements (retired-slot
 * total; tick of first retirement, 0 = none yet; projected next slot0 expiry
 * tick or 0 = nothing in flight). Intended future consumer: adp_next_event()
 * wiring in the composition root (main.c untouched by this lane). */
/* [musyxLockMC382] advance the AI drain machine against the SIMULATED CLOCK
 * from a composition-root clock-advance service pass (bridges_poll). Idempotent
 * and self-gating (inert unless AI enabled+armed); the ares DAC-loop autonomy
 * law — see the definition comment. */
void ijim_devwin_ai_pump(void);
uint64_t ijim_devwin_ai_completions(void);
uint64_t ijim_devwin_ai_first_completion_tick(void);
uint64_t ijim_devwin_ai_next_completion_tick(uint64_t now);
/* [aiVoicePumpAV545] read-only census accessors (raise-site totals + FIFO
 * drain-state copy-out); zero behavior; see definitions in ijim_devwin.c. */
uint64_t ijim_devwin_ai_enq_arms(void);
uint64_t ijim_devwin_ai_len_stores(void);
uint64_t ijim_devwin_ai_lowers(void);
uint64_t ijim_devwin_ai_promotions(void);
uint64_t ijim_devwin_ai_retires_last(void);
void ijim_devwin_ai_state_snapshot(uint32_t *count, uint32_t *enable,
                                   uint32_t *len0, uint32_t *carry,
                                   uint64_t *drain_ref_tick);

/* ---- OPT-IN PI DMA engagement seam (lane piCartWriteS12 [pc12]) ----------
 * DEFAULT-OFF: the two length-register arms keep refusing
 * DENY-UNMODELED-EFFECT exactly as every pre-existing binary/suite saw. With
 * ijim_devwin_enable_pi_dma() the WR_LEN strobe (window offset 0x0C) applies
 * the cited pure law (ares n64/pi/io.cpp:113-118 latch+dmaBusy=1) and returns
 * OK: its armed window's completion tick is handed back by the OWNING engine
 * through ijim_devwin_pi_dma_arm(), and pi_lazy_retire() then applies ares
 * n64/pi/dma.cpp dmaFinished() (dmaBusy=0, interrupt=1). CRITICAL SEMANTICS
 * (from the cited reference, not plausibility): despite the inherited field
 * name, THIS strobe moves bytes DEVICE->RDRAM (ares dma.cpp dmaWrite():
 * busReadHalf()->rdram.ram.write(); cartridge RomDevice answers pbus
 * 0x10______ at file offset addr-0x1000_0000, cartridge.hpp:8-20), which is
 * what ALL 1976 measured organic boot DMAs do through trigger_pc=0x40040848
 * (__osPiRawStartDma write-length store; arestrace tables_primary1800b/
 * pi_dma_all.csv). The RD_LEN arm (offset 0x08 = RDRAM->device per ares
 * dmaRead()) stays refused regardless: no cart write sink exists and zero
 * such events were measured <=f1800. */
void     ijim_devwin_enable_pi_dma(void);
int      ijim_devwin_pi_dma_enabled(void);
void     ijim_devwin_pi_dma_arm(uint64_t expiry_tick); /* engine handoff     */
uint64_t ijim_devwin_pi_dma_pending_ticks(uint64_t now); /* 0 == none pending */

/* ---- [feFE296] _DBG device-access census (spinWindowFE296) ---------------
 * Observation-only witness per PIW/DEVWIT precedent: counts window-classified
 * bus visits by {window, register index, direction}. Default-off costs one
 * global load + branch per dispatch; armed ONLY by the composition root under
 * sentinel IJIM_DBG_SPINFE. Counters never gate or alter any answer.        */
extern int g_ijim_devwin_fe_on;
void     ijim_devwin_fe_arm(void);
uint64_t ijim_devwin_fe_count(unsigned win, unsigned idx, int wr);
/* [latchClearFF297] first(0)/last(1)-touch SIMULATED tick per class (0 = no
 * visit ever). Same observation-only contract as the counters above.          */
uint64_t ijim_devwin_fe_stamp(unsigned win, unsigned idx, int wr, int last);

/* ---- OPT-IN MI (MIPS Interface) register model (lane fullRomExecS1) ------
 * Default OFF: every MI access keeps refusing DENY-WINDOW-UNMODELED (asserted
 * by tests/dev_window/test_devwin_registers.c:216). The FULL-ROM composition
 * root opts in to a field-faithful transcription of ares n64/mi/io.cpp (MODE /
 * INTR / INTR_MASK latches with per-bit set-clear pairs) whose power-on truth is
 * CITED from mi.cpp:57-60 plus mi.hpp `Interrupt { b1 line = 1; b1 mask; }`:
 * all six interrupt LINES power on ASSERTED (0x3F), masks deasserted. MI_VERSION
 * stays DENY-MISSING-INPUT (no measured retail revision bytes exist in this
 * repo). Since lane miIntDeliverS1 the poll()->CPU-line OUTPUT and the cited
 * device raise()/lower() line transitions are exposed below for the
 * composition root's Cause.IP seam; devwin itself still never touches CP0.
 */
void     ijim_devwin_enable_mi(void);
int      ijim_devwin_mi_enabled(void);
uint32_t ijim_devwin_mi_line_mask(void);   /* live MI_INTR bits SP..DP        */
uint32_t ijim_devwin_mi_irq_mask(void);    /* live MI_INTR_MASK bits SP..DP   */
/* [rs14] 0xFF ("open") when the MI model is disengaged — see .c for law.      */
uint32_t ijim_devwin_mi_irq_mask_or_open(void);
/* [rs14]->[interruptLevelBX] optional POLL observer: called at EVERY cited
 * ares n64/mi/mi.cpp poll() completion site -- raise() (:21-32), lower()
 * (:34-44) and the MI_INTR_MASK writeWord branch (n64/mi/io.cpp:83, fired with
 * sentinel src 0xFFu) -- so the composition root recomputes its Cause.IP seam
 * from LIVE level&mask state at each mutating access, exactly as hardware does.
 * The callback MUST be pure over MI state (fold, never edge-consume).
 * NULL = inert (default; standalone devwin suites keep their link surface).   */
void ijim_devwin_set_mi_poll_observer(void (*cb)(unsigned src));
/* [ig21] optional MI_INTR_MASK WRITE observer (_DBG forensic class, NULL=inert):
 * called after every committed write-decode to the INTR_MASK register with the
 * pre-state, post-state and the RAW word stored (ares n64/mi/io.cpp:69-84 pair
 * decode input). Observation only; never alters MI state. */
void ijim_devwin_set_mi_mask_observer(void (*cb)(uint32_t oldmask,
                                                 uint32_t newmask,
                                                 uint32_t written));

/* miIntDeliverS1: the poll()/CPU-pending output of the MI register file.
 * ares n64/mi/mi.cpp MI::poll(): cpu.setInterruptPending(CPU::Interrupt::RCP,
 * OR over sources of (irq.<src>.line & irq.<src>.mask)); RCP = Cause.IP bit 2
 * (cpu.hpp enum Interrupt { ..., RCP = 2 }). Pure combinational read here;
 * composition root drives set/clear of Cause.IP via the exec-core seam. */
int      ijim_devwin_mi_cpu_interrupt(void); /* 1 == RCP interrupt line asserted */

/* Device-event line control mirroring the CITED ares raise()/lower() call
 * sites (vi/vi.cpp:102-116 vertical events; pi/dma.cpp:69 dmaFinished;
 * si/io.cpp writeFinished; ai/ai.cpp:55; rdp/render.cpp:619; rsp signal path).
 * src index = MI_IRQ source order SP=0 SI=1 AI=2 VI=3 PI=4 DP=5. */
#define IJIM_DEVWIN_MI_SP 0u
#define IJIM_DEVWIN_MI_SI 1u
#define IJIM_DEVWIN_MI_AI 2u
#define IJIM_DEVWIN_MI_VI 3u
#define IJIM_DEVWIN_MI_PI 4u
#define IJIM_DEVWIN_MI_DP 5u
void     ijim_devwin_mi_raise(unsigned src);  /* mi.cpp MI::raise(IRQ)          */
void     ijim_devwin_mi_lower(unsigned src);  /* mi.cpp MI::lower(IRQ)          */

/* ---- [dpcC dpcDoneC164] OPT-IN DPC/DPS window model ----------------------
 * DEFAULT OFF keeps both RDP windows at DENY-WINDOW-UNMODELED (asserted by
 * tests/dev_window/test_devwin_registers.c). Engaged by the FULL-ROM
 * composition root with a BRIDGE into the single authoritative DPC register
 * file (rsp_exec rx_dpc_*, reached today by the organic COP0 $8-$F traffic),
 * so the MMIO path can never alias-diverge from the COP0 path: BOTH answer
 * from ONE state machine. Window decode transcribes the cited hardware map —
 * ares n64/memory/bus.hpp:10 routes phys <= 0x041F_FFFF to RDP::readWord/
 * writeWord (DPC_START..TMEM_BUSY via index=(addr&0x1f)>>2, io.cpp:1-124;
 * NOTE this corrects the loose "display-list regs" label in the window table
 * above: real-hardware DPC IO sits at 0xA410_0000-class addresses and ares
 * decodes it exactly there), and bus.hpp:11 routes <= 0x042F_FFFF to
 * RDP::IO (DPS_TBIST / DPS_TEST_MODE / DPS_BUFTEST_ADDR / DPS_BUFTEST_DATA,
 * io.cpp:126-193), which IS self-contained latch state modeled HERE verbatim
 * (power-on {} per rdp.cpp:47-53 `command={}; io.bist={}; io.test={}`).
 * Out-of-case indices answer the cited default-zero word / no-op instead of a
 * refusal because the cited reference answers them (n32 data defaults). */
void ijim_devwin_enable_dpc(int (*bridge_rd)(unsigned idx, uint32_t *out),
                            int (*bridge_wr)(unsigned idx, uint32_t value));
int  ijim_devwin_dpc_enabled(void);
/* DPS sub-window latch readback for suites (idx = (addr & 0xfffff) >> 2): */
uint32_t ijim_devwin_dps_read(unsigned idx);

/* POWERED-ON-TRUTH predicate (lane v2DevHookSeamW2, DEV-HOOK-SEAM install):
 * 1 once ijim_devwin_init has installed the CITED power-on register state.
 * The production memory seam (src/exec_core/ijim_exec_mem.c) dispatches
 * device-window accesses ONLY while this predicate is 1: an un-initialized
 * model holds zeroed static storage, and answering from it would be exactly
 * the "plausible zero" the refusal law forbids. A linked-but-never-armed
 * model therefore never serves a value; accesses take the pre-existing
 * loud slot_raise refusal instead. */
int ijim_devwin_is_armed(void);

/* Retire tick-expired busy bits explicitly (reads also retire them lazily). */
void ijim_devwin_poll(uint64_t now_tick);

/* ---- addressing helpers (pure) -------------------------------------------- */
uint32_t            ijim_devwin_phys(uint32_t guest_addr);
ijim_devw_window_t  ijim_devwin_window_of(uint32_t guest_addr);
/* 1 when a MODELLED window claims the address (a dispatch may answer it). */
int                 ijim_devwin_is_modelled(uint32_t guest_addr);

/* ---- the dispatch ---------------------------------------------------------
 * Only 32-bit accesses are modeled: the cited references decode RCP registers
 * through word read/write paths only (si/io.cpp:1-9, pi/io.cpp:1-83,
 * rsp/io.cpp:1-70), and no cited truth exists for RCP byte/half lane
 * behaviour, so sub-word widths REFUSE (IJIM_DEVWIN_DENY_WIDTH) instead of
 * inventing a lane rule. Declared UNKNOWN: DEVWIN-SUBWORD-LANES. */
ijim_devwin_rc_t ijim_devwin_read32 (uint32_t guest_addr, uint32_t *out);
/* [haltClearCF269] SNAPSHOT-ONLY RSP array view (bypasses witness() ledger so
 * debug image dumps cannot pollute the IC15-MMIO ring; same bytes as
 * rsp_mem_read). Returns 0 on success, -1 on bad offset/args. */
int ijim_devwin_snapshot_word(unsigned is_imem, uint32_t off12, uint32_t *out);
ijim_devwin_rc_t ijim_devwin_write32(uint32_t guest_addr, uint32_t value);
ijim_devwin_rc_t ijim_devwin_read   (uint32_t guest_addr, unsigned width, uint32_t *out);
ijim_devwin_rc_t ijim_devwin_write  (uint32_t guest_addr, unsigned width, uint32_t value);

/* ---- observability -------------------------------------------------------- */
int  ijim_devwin_access_count(void);
const ijim_devwin_access_t *ijim_devwin_access_get(int i);
void ijim_devwin_witness_reset(void);
const ijim_devwin_refusal_t *ijim_devwin_last_refusal(void); /* NULL if none yet */

/* Counters for the named boundaries (each is evidence that the fence held). */
uint64_t ijim_devwin_rsp_exec_refusals(void);     /* RSP-EXEC-REQUIRED stops    */
uint64_t ijim_devwin_missing_input_refusals(void);/* MISSING-INPUT (firmware)   */

/* ---- [dp125] PIF ROMDMA support (law comments at ijim_devwin.c exports) -- */
uint8_t *ijim_devwin_pif_ram_view(void);
void ijim_devwin_si_latches(uint32_t *dram, uint32_t *rd, uint32_t *wr);
void ijim_devwin_si_note_pif_dma_complete(void);
uint64_t ijim_devwin_pif_command_latches(void);   /* PIF RAM ctrl words latched */
uint64_t ijim_devwin_pif_command_value(void);     /* last latched ctrl word     */
uint64_t ijim_devwin_unmodeled_effect_refusals(void);

/* Dev-only checkpoint serialization of all devwin device registers/memory
 * (SI/PI/VI/MI/RI/AI/RSP DMEM+IMEM/PIF RAM/DPS + VI/AI timing scalars). */
size_t ijim_devwin_ckpt_size(void);
int    ijim_devwin_ckpt_save(void *buf, size_t cap);
int    ijim_devwin_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_DEV_WINDOW_H */
