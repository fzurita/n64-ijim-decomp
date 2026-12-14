/* ijim_v2 — L2 RSP EMBEDDED EXECUTION LAYER (lane v2RspExecW1).

 * Architecture B per docs/rspEmbeddedSemanticsP3_impl_2026-11-20.md (campaign
 * repo, token RSP-ROUTE-O2-VIABLE-EMBEDDED(2.1-3.5 KLoC, 9)): a real RSP
 * execution core driven by OUR cooperative scheduler (src/l2_substrate/
 * threads.c), with every register/memory access flowing THROUGH the existing
 * device-window chokepoint (src/dev_window/ijim_devwin.{h,c}) — this module
 * contains NO bus decode of its own (enforced by tests/rsp_exec static scan).
 *
 * ── WHAT THIS MODULE IS ─────────────────────────────────────────────────────
 *   The executor behind the exact bucket dev_window names
 *   IJIM_DEVWIN_DENY_RSP_EXEC ("would require RUNNING the RSP program",
 *   ijim_devwin.h:121). dev_window remains the single classifier/latch/witness
 *   for the SP windows; this module adds the executed-effects half it
 *   deliberately refuses to fabricate: the SP-DMA engine, the LIVE status
 *   composition (ares rsp/io.cpp:31-49 composes dma.busy/dma.full live; the
 *   frozen-latch view can never show them), instruction execution against the
 *   pinned interpreter semantics, and completion delivery into our own
 *   OS-event model.
 *
 * ── SEMANTIC AUTHORITY (zero-fabrication law) ───────────────────────────────
 *   Every hardware-semantics statement in this module cites the pinned
 *   byte-frozen interpreter copies (campaign repo
 *   scripts/rsproute_lane/falsify_replay/core/n64/rsp/ files at
 *   ares@9408cb43d4948fc3ea6e152a307a34348df3fe04, cmp-verified per that
 *   lane's README; those files are NEVER copied or edited here) or the
 *   measured fixtures (campaign scripts/arestrace_lane/tables_primary1800b +
 *   $IJIM_RUNS/rspruns4/p4/rspruns/caps/P4v2). Where a behavior is not
 *   established it stays labeled UNKNOWN with a gate TODO marker; nothing here
 *   invents a coprocessor result. Declared MODEL CONSTANTS (coarse cycle
 *   profile, DP drain granularity) are named in the provenance table with
 *   kind=DECLARED so the provenance scan can never mistake them for cited
 *   hardware truth.
 *
 * ── SIMULATED-CLOCK LAW ─────────────────────────────────────────────────────
 *   Every quantum, DMA duration, cycle count and busy expiry is derived from
 *   the simulated clock (l2_substrate/clock.h) or from executed-instruction
 *   counts. No host time API, no pthreads, no sleep anywhere (G-CLOCK-PURE +
 *   G-KNOB-ZERO + G-SIGNAL-ZERO stay green on src/rsp_exec/ files — proven by the
 *   suite battery).
 */
#ifndef IJIM_V2_RSP_EXEC_H
#define IJIM_V2_RSP_EXEC_H

#include <stddef.h>
#include <stdint.h>
#include <stddef.h>

#include "l2_substrate/clock.h"
#include "l2_substrate/mesgq.h"
#include "l2_substrate/rsp_intf.h"

/* ============================ refusal codes ==============================
 * Named refusals, same discipline as ijim_devwin: every non-OK outcome has a
 * name; a missing input REFUSES, it never answers a plausible zero. */
typedef enum {
    IJIM_RSPEXEC_OK = 0,
    IJIM_RSPEXEC_REFUSE_NOT_ARMED,      /* core never initialized: refuse     */
    IJIM_RSPEXEC_REFUSE_MISSING_INPUT,  /* fixture/payload bytes we lack      */
    IJIM_RSPEXEC_REFUSE_WINDOW,         /* addr not an RSP window (devwin said)*/
    IJIM_RSPEXEC_REFUSE_READONLY,       /* devwin named it read-only          */
    IJIM_RSPEXEC_REFUSE_ALIGN,          /* devwin named the alignment failure */
    IJIM_RSPEXEC_REFUSE_WIDTH,          /* devwin named the width failure     */
    IJIM_RSPEXEC_REFUSE_UNKNOWN_REG,    /* devwin named the index             */
    IJIM_RSPEXEC_REFUSE_UNMODELED_STATE,/* pinned answer is random() (PC read
                                         * while running, io.cpp:171-177):
                                         * refused, never guessed             */
    IJIM_RSPEXEC_REFUSE_VECTOR_OP,      /* vector-unit slot NOT implemented:
                                         * refused loudly naming the opcode
                                         * mnemonic (lane rspVecExecW1 keeps
                                         * this bucket for any slot whose
                                         * status is UNIMPLEMENTED — since
                                         * the vec port it must never fire on
                                         * the captured epochs; a refusal here
                                         * is a coverage hole, not a frontier)*/
    IJIM_RSPEXEC_REFUSE_OPCODE,         /* instruction the pinned decoder maps
                                         * to INVALID where executing matters;
                                         * refused by name, never guessed     */
    IJIM_RSPEXEC_REFUSE_BUDGET,         /* step budget exhausted mid-scan     */
    IJIM_RSPEXEC_REFUSE_INSTRUCTION_CAP,/* runaway guard fired (named stop)   */
    IJIM_RSPEXEC_REFUSE_STEP_CAP,       /* [dr71] drain hit its hard slot
                                         * budget: NAMED token "RSP-STEP-CAP"
                                         * (contract §7/§8), latched like every
                                         * other refusal, partial state
                                         * disclosed, NEVER silent truncation  */
    IJIM_RSPEXEC_REFUSE_ISSUE_LOCUS,    /* [dr71] second advancement locus:
                                         * someone asked ijim_rspexec_step() to
                                         * ISSUE INSTRUCTIONS while the sync
                                         * drain owns this epoch. Named refusal,
                                         * never double execution             */
    IJIM_RSPEXEC_RC_COUNT
} ijim_rspexec_rc_t;

const char *ijim_rspexec_rc_name(ijim_rspexec_rc_t rc);

/* ======================= provenance table kinds ==========================
 * Every bit, constant and semantic law this module stores or answers gets a
 * row. kind: CITED = pinned-code citation; MEASURED = captured bytes;
 * DECLARED = this lane's coarse model constant (never presented as hardware
 * truth). The provenance scan fails if code names a status bit / register
 * semantic with no row, or if a DECLARED row is cited like a CITED one. */
typedef enum {
    IJIM_RSPPROV_CITED = 0,   /* file:line in the pinned interpreter copies   */
    IJIM_RSPPROV_MEASURED,    /* value/layout observed in capture artifacts   */
    IJIM_RSPPROV_DECLARED     /* lane-authored coarse-model constant          */
} ijim_rspprov_kind_t;

typedef struct {
    const char *name;      /* state/law identifier this module uses          */
    int         kind;      /* ijim_rspprov_kind_t                            */
    const char *cite;      /* CITED/MEASURED: file:line or artifact + field.
                            * DECLARED: the declaring document section.      */
    const char *note;      /* one-line what-it-governs                       */
} ijim_rspprov_row_t;

const ijim_rspprov_row_t *ijim_rspexec_provenance_table(int *count_out);

/* Kind tag as its literal governance word ("CITED"/"MEASURED"/"DECLARED");
 * the provenance scan compares against these exact strings. */
const char *ijim_rspexec_prov_kind_name(ijim_rspprov_kind_t kind);

/* ============================ live status view ===========================
 * The LIVE SP_STATUS composition (ares rsp/io.cpp:31-49 read layout; write
 * pair-law io.cpp:120-148). Owned HERE because dev_window's frozen-latch view
 * cannot compose the live dma.busy/dma.full bits (io.cpp:35-36 read them from
 * the engine). Power-on values cited ares rsp/rsp.cpp:129-137.
 * RSP-side writes reach the same law via mtc0 $4 (interpreter-scc.cpp:8-11 ->
 * ioWrite((rd&7)<<2)); CPU-side writes reach it via the devwin-classified
 * facade below. Both origins share ONE status object, exactly as the pinned
 * bus.hpp->RSP::writeWord design does (P3 §2 "Sole setter mechanism ...
 * reachable from BOTH origins"). */
typedef struct {
    uint32_t halted;             /* rsp.cpp:132 power-on 1                   */
    uint32_t broken;             /* rsp.cpp:134 power-on 0                   */
    uint32_t full;               /* rsp.cpp:133 power-on 0                   */
    uint32_t single_step;        /* rsp.cpp:135                              */
    uint32_t interrupt_on_break; /* rsp.cpp:136                              */
    uint32_t semaphore;          /* rsp.cpp:130                              */
    uint32_t signal[8];          /* rsp.cpp:137 for(auto& s: signal) s = 0   */
    uint32_t pc;                 /* rsp.cpp:138 ipu.pc = 0                   */
} ijim_rspexec_status_t;

/* Read-side bit composition per io.cpp:31-49 (bit2/bit3 come from the engine,
 * NOT stored here). */
uint32_t ijim_rspexec_compose_status(void);

/* ============================== engine ================================ */
/* SP-DMA pending/current per io.cpp:84-118 latch laws (pbus bits3-11 +
 * region bit12, dram bits3-23, length bits3-11, count bits12-19, skip
 * bits23->3). Duration model dma.cpp:20 (length+8)/8*3 clocks per batch,
 * count-chained batches per dma.cpp:64-68. */
typedef struct {
    uint32_t pbus_addr;      /* bits 3-11 latched                */
    uint32_t pbus_region;    /* bit 12: 1 = IMEM region          */
    uint32_t dram_addr;      /* bits 3-23                        */
    uint32_t length;         /* bits 3-11                        */
    uint32_t count;          /* bits 12-19                       */
    uint32_t skip;           /* bits 3-11 (from data bits 23-31) */
} ijim_spdma_regs_t;

/* One logged engine/bus event (mirrors the capture instrument's vocabulary
 * so streams are directly comparable; direction: 0 => read, 1 <= write). */
typedef struct {
    uint64_t seq;            /* monotonic within this run                    */
    uint64_t tick;           /* simulated clock at the event                 */
    uint32_t cycle;          /* accumulated rsp cycles at the event          */
    int      reg_idx;        /* SP window index 0..7 (io.cpp) or DPC index   */
    int      is_write;
    uint32_t value;
    int      origin_cpu;     /* 1 CPU MMIO origin, 0 RSP-side mtc0 (pinned
                              * origin tag: io.cpp:100 `&thread != this`)    */
    char     space[8];       /* "SP" / "DPC" / "MEM" / "OS"                  */
} ijim_rspexec_event_t;

#define IJIM_RSPEXEC_EVENT_CAP 8192
#define IJIM_RSPEXEC_EXECLOG_CAP 64

/* Executor lifecycle states (park semantics per P3 §4 row "Cooperative
 * scheduler handshake"). */
typedef enum {
    IJIM_RSPEX_ST_UNARMED,
    IJIM_RSPEX_ST_HALTED,      /* parked on status.halted; 128-cycle quanta
                                * keep the DMA engine moving (rsp.cpp:37-39) */
    IJIM_RSPEX_ST_RUNNING,
    IJIM_RSPEX_ST_BROKEN,      /* BREAK-halt (interpreter-ipu.cpp:54-58);
                                * exits per next-epoch start-go handshake    */
    IJIM_RSPEX_ST_REFUSED      /* named refusal latched; requires driver     */
} ijim_rspexec_state_t;

/* The ucode-payload tap: bytes actually moved into IMEM by OUR SP-DMA model,
 * big-endian composed in capture order (§6 witness definition). */
typedef struct {
    uint8_t  bytes[4096];
    size_t   count;             /* bytes landed                             */
    char     sha_hex[65];       /* ijim_sha256_hex over bytes[0..count)     */
    int      complete;          /* count == 4096 (boot image size measured
                                 * 0x1000 per pi_dma fixtures + record
                                 * ucode_boot_size field)                   */
} ijim_rspexec_ucode_tap_t;

/* ---- lifecycle ---------------------------------------------------------- */
/* Arm the executor against the armed dev_window model + the simulated clock.
 * The devwin model MUST be initialized (ijim_devwin_is_armed) — this module
 * refuses to exist without the chokepoint (REFUSE_NOT_ARMED). Returns
 * IJIM_RSPEXEC_OK or a named refusal. event_log/exec_log go to caller-owned
 * buffers (caps above). retq receives OS_EVENT_SP messages (delivered via
 * ijim_mq_send from our cooperative scheduler only — event delivery into
 * guest-visible queues per P3 §4: completion -> OS_EVENT_SP to retQueue). */
ijim_rspexec_rc_t ijim_rspexec_init(const ijim_clock_t *clock,
                                    ijim_mq *retq);
void              ijim_rspexec_reset_runtime(void); /* re-power engine only  */
int               ijim_rspexec_is_armed(void);
ijim_rspexec_state_t ijim_rspexec_state(void);
/* [cpuBlockChargeAX237] ijim_rspexec_epoch_running() (the O-c charging gate behind
 * IJIM_RSPEX_CPUCHARGE) RETIRED with default-ON option O-b; see core.c note. */

/* ---- the chokepoint facade (the ONLY entry for SP-window traffic) --------
 * Classification and witness are dev_window's; we service exactly the bucket
 * devwin names RSP-EXEC-REQUIRED and mirror the pure-latch writes. Addresses
 * arrive as 32-bit guest addresses in any alias view (devwin normalizes). */
ijim_rspexec_rc_t ijim_rspexec_window_read32(uint32_t guest_addr,
                                             uint32_t *out, int origin_cpu);
ijim_rspexec_rc_t ijim_rspexec_window_write32(uint32_t guest_addr,
                                              uint32_t value, int origin_cpu);

/* ---- stepping (cooperative scheduler handshake) --------------------------
 * Run at most `cycle_budget` simulated rsp cycles. Halted state advances the
 * clock in 128-cycle quanta per rsp.cpp:37-39 and pumps the DMA engine;
 * running state issues instructions (coarse 1 cycle/slot profile, DECLARED).
 * Returns cycles consumed (>=0) or a negative named refusal. */
int64_t ijim_rspexec_step(int64_t cycle_budget);

/* =================== EPOCH ADVANCEMENT POLICY [dr71] =====================
 * ONE locus advances the instruction stream. Which locus that is is decided
 * once, in-process, by the composition root (NO env knob, NO product switch):
 *
 *  IJIM_RSPEX_EPOCH_LEGACY_PUMP (default, = published behaviour of this
 *      module's own suites: tests/rsp_exec drives RUNNING issue through
 *      ijim_rspexec_step() quanta against captured streams). Instruction
 *      issue lives ONLY in ijim_rspexec_step(); no synchronous drain runs.
 *
 *  IJIM_RSPEX_EPOCH_SYNC_DRAIN (docs/ri70_execution_contract.md §8 form as
 *      selected by src/app/main.c THROUGH era #8 — RETIRED FOR THE DEFAULT
 *      BUILD by OWNER RULING 2026-11-24; kept so tests/rsp_exec can still
 *      drive its published contracts and so era #5-#8 literals keep their
 *      provenance): the halt-clear -> RUNNING
 *      service point (pair law io.cpp:122, applied in
 *      ijim_rspexec_window_write32 reg==4 / the STATUS port / cop0 $4 mtc0)
 *      drains the epoch SYNCHRONOUSLY inside that access via
 *      ijim_rspexec_drain(), charging ZERO SIMULATED TICKS to VI/scheduler
 *      time. In this policy ijim_rspexec_step() is a DEVICE-PARKING pump only
 *      (cited rsp.cpp:37-39 halted 128-cycle quanta + DMA engine progress):
 *      asking it to issue instructions is the named refusal
 *      RSP-STEP-ISSUE-FROM-PUMP-REFUSED, so two loci can never advance one
 *      epoch. Engine-internal RX_CYCLES still advances so DMA count-chains
 *      retire inside the drain (dma_step is driven off RX_CYCLES).
 *
 *  IJIM_RSPEX_EPOCH_CONCURRENT_HW (OWNER RULING 2026-11-24 banner of ri70 §8;
 *      what the composition root SELECTS NOW): the RSP runs CONCURRENTLY with
 *      the CPU in simulated time like real hardware (ares n64/rsp/rsp.cpp:34-45
 *      Thread scheduling model). Halt-clear arms RUNNING and executes NOTHING
 *      inside that access; the sole issue locus becomes ijim_rspexec_step(),
 *      fed by the composition root's device pump through
 *      ijim_rspexec_pump_budget_for_ticks() (cycle budgets derived from ELAPSED
 *      SIMULATED TICKS at the profiled clock ratio constants documented at
 *      core.c DEVWIN_RSP_MEASURED_SLOT_RATIO_*). DMA progress, DPC_CURRENT/
 *      DPC_STATUS mid-flight state, SP_STATUS busy bits and the BREAK/MI_SP
 *      completion become visible at the sim-time they actually happen; MFC0
 *      spin loops consume cycles naturally by stepping. Zero host wall-clock;
 *      budgets are pure functions of the tick sequence => determinism holds.
 *      IJIM_RSPUCODE_STEP_CAP stands as the per-epoch runaway guard (named
 *      RSP-STEP-CAP latch on exhaustion, §7/§8).                              */
typedef enum {
    IJIM_RSPEX_EPOCH_LEGACY_PUMP = 0,   /* step() owns issue (suite contract)*/
    IJIM_RSPEX_EPOCH_SYNC_DRAIN,        /* drain owns issue; step() parks     */
    IJIM_RSPEX_EPOCH_CONCURRENT_HW      /* [rspTimeRX223] OWNER RULING
                                         * 2026-11-24: pump issues at the
                                         * profiled clock ratio; halt-clear
                                         * arms RUNNING without executing;
                                         * completion/DMA/status/DPC edges land
                                         * at their real sim-time            */
} ijim_rspexec_epoch_policy_t;
void                  ijim_rspexec_set_epoch_policy(ijim_rspexec_epoch_policy_t p);
ijim_rspexec_epoch_policy_t ijim_rspexec_epoch_policy(void);

/* [rspTimeRX223] Composition-root TICK->CYCLE budget conversion for the
 * concurrent policy: accumulates elapsed SIMULATED ticks into the engine's
 * cycle domain through a deterministic integer carry (ai_lazy_retire carry
 * precedent; dev_window DEVWIN_AI_CYCLES_PER_TICK family naming/mechanics).
 * Pure function of the tick sequence (SIMULATED-CLOCK LAW); re-powered by
 * ijim_rspexec_init(). Returns whole rsp-cycles bought by delta_ticks (may be
 * 0 for tiny deltas until the carry crosses one cycle).                     */
int64_t ijim_rspexec_pump_budget_for_ticks(uint64_t delta_ticks);
/* [rspTimeRX223] Return cycles granted by pump_budget_for_ticks but NOT spent
 * (BREAK mid-slice, halted-quantum truncation, refused call). Makes the tick->
 * cycle ledger exactly conserving at the nominal ratio.                      */
void    ijim_rspexec_pump_refund(int64_t unused_cycles);

/* ---- the synchronous drain (Mission A) ----------------------------------
 * Run instruction slots until break/halt/refusal or until `insn_budget`
 * slots have retired. insn_budget <= 0 selects the DECLARED default cap
 * IJIM_RSPUCODE_STEP_CAP-equivalent (IJIM_RSPEXEC_DRAIN_CAP, docs/
 * ri70_execution_contract.md §8). Returns the number of slots issued.
 * Reentrancy: entering while a drain is already active (e.g. the ucode's own
 * mtc0 $4 halt-clear mid-epoch) yields the NAMED refusal token below and
 * executes NOTHING — never recursion, never undefined behaviour.            */
#define IJIM_RSPEXEC_DRAIN_CAP        (1u << 22) /* slots; same DECLARED value
                                     * as IJIM_RSPUCODE_STEP_CAP (cross-checked
                                     * equal by tests/rsp_exec/test_rx_drain.c)*/
#define IJIM_RSPEXEC_TOKEN_STEP_CAP   "RSP-STEP-CAP"
#define IJIM_RSPEXEC_TOKEN_REENTRY \
    "RSP-DRAIN-REENTRY-REFUSED"
#define IJIM_RSPEXEC_TOKEN_ISSUE_LOCUS \
    "RSP-STEP-ISSUE-FROM-PUMP-REFUSED"

int64_t ijim_rspexec_drain(int64_t insn_budget);

/* Why the last drain stopped (never guessed: STOP_NONE before any drain). */
typedef enum {
    IJIM_RSPDRAIN_STOP_NONE = 0,
    IJIM_RSPDRAIN_STOP_BREAK,      /* organic BREAK epilogue (halted+broken)  */
    IJIM_RSPDRAIN_STOP_HALT,       /* SP_STATUS halt set from inside the epoch*/
    IJIM_RSPDRAIN_STOP_REFUSAL,    /* engine named refusal latched mid-slot   */
    IJIM_RSPDRAIN_STOP_STEP_CAP    /* hard budget exhausted => RSP-STEP-CAP   */
} ijim_rspexec_drain_stop_t;
const char *ijim_rspexec_drain_stop_name(ijim_rspexec_drain_stop_t s);

/* Drain observability (all counters, no fabricated state anywhere).          */
uint64_t ijim_rspexec_drain_count(void);        /* drains entered            */
uint64_t ijim_rspexec_drain_slots_total(void);
uint64_t ijim_rspexec_drain_max_slots(void);    /* max single drain = sizing
                                     * evidence for the cap (report datum)     */
uint64_t ijim_rspexec_step_cap_firings(void);   /* RSP-STEP-CAP latch count  */
uint64_t ijim_rspexec_reentry_refusals(void);   /* REENTRY named refusals     */
uint64_t ijim_rspexec_locus_refusals(void);     /* ISSUE-LOCUS named refusals */
uint64_t ijim_rspexec_pump_issued_slots(void);  /* slots issued BY step():
                                     * invariant under SYNC policy == 0       */
int      ijim_rspexec_drain_active(void);
ijim_rspexec_drain_stop_t ijim_rspexec_last_drain_stop(void);
/* SIMULATED-CLOCK proof for the drain: ticks charged to the clock across the
 * LAST drain. Must be 0 always (a leg that charges time makes this non-zero
 * and the unit suite fails by name).                                        */
int64_t  ijim_rspexec_last_drain_ticks_charged(void);

/* ---- dispatch-trap monitor (Mission B, OBSERVER ONLY) -------------------
 * The pinned ucode's dispatcher consumes its DMEM-resident vector table with
 * two `jr $v0` sites at IMEM 0x1054 / 0x105C (MEASURED words 0x00400008 at
 * region file 0x37E04 / 0x37E0C, blob_off 0x54 / 0x5C — [sa66] C3 mechanism
 * proof). Every retirement of one of those two slots is classified against
 * the audited handler-coordinate set and WITNESSED as a named token. The
 * monitor READS engine state only: it mutates NO device register, NO DMEM/
 * IMEM byte and NO ucode-visible counter, and emits NO event into the stream
 * the capture-diff suites compare. Enforcement (refusing/parking a slot)
 * stays where it lives today; this is eyes, not brakes.                     */
enum {
    IJIM_RSPEX_TRAP_B6_UNRESOLVED = 0,
    IJIM_RSPEX_TRAP_B7_UNRESOLVED,
    IJIM_RSPEX_TRAP_BB_UNRESOLVED,
    IJIM_RSPEX_TRAP_GEOMGEN_OFFMODE,
    IJIM_RSPEX_TRAP_BE_NEVER_EMITT,
    IJIM_RSPEX_TRAP_TAG_OUTSIDE,
    IJIM_RSPEX_TRAP_COUNT           /* == IJIM_RSPUCODE_TRAP_TOKEN_COUNT (6),
                                     * asserted cross-module by test_rx_trapmon*/
};
const char *ijim_rspexec_trap_token_name(int which);   /* NULL bad index     */
uint64_t    ijim_rspexec_trap_hits(int which);         /* 0 if never seen    */
uint64_t    ijim_rspexec_dispatch_jr_seen(void);       /* jr-$v0 retirements */
const char *ijim_rspexec_trap_last_token(void);        /* "" before any hit  */
uint32_t    ijim_rspexec_trap_last_target(void);
/* GEOMETRY_GEN mode witness. The MODE DECODING LAW IS UNESTABLISHED in our
 * own audit ([sa66] C5 names the implemented SET {15,18,24,27} but no
 * extraction formula), so nothing here decodes anything: a caller that has
 * ALREADY witnessed a decoded mode supplies it and the monitor classifies it
 * against the audited set. Observer-only; supplying a value fabricates none
 * of our own. Returns 1 when the OFFMODE token fired.                       */
int ijim_rspexec_note_geomgen_mode(uint32_t already_decoded_mode);

/* Audited dispatch-coordinate set the observer keys on (read-backs so tests
 * and later lanes can assert ONE source of truth against the pinned table in
 * src/rsp_ucode instead of copying it twice by accident). Coordinates are
 * U12 engine PCs == pinned blob halfword values minus 0x1000.               */
int         ijim_rspexec_audited_coord_count(void);
uint32_t    ijim_rspexec_audited_coord(int i);        /* U12 target          */
int         ijim_rspexec_audited_coord_token(int i);  /* trap idx or -1      */
const char *ijim_rspexec_audited_coord_slot(int i);   /* slot label          */

/* ---- observability ------------------------------------------------------- */
int  ijim_rspexec_event_count(void);
/* [rs126] monotone count of events that found the IJIM_RSPEXEC_EVENT_CAP
 * ring full (they overwrite the last slot; see RX_EVENTS_PAST_CAP law in
 * ijim_rspexec_core.c). event_count() saturates AT the cap — deep-horizon
 * legs must quote both or the ring silently under-reports. */
uint64_t ijim_rspexec_events_past_cap(void);
const ijim_rspexec_event_t *ijim_rspexec_event_get(int i);
const char *ijim_rspexec_event_regname(int space, int reg_idx);

int  ijim_rspexec_exec_log_count(void);
const char *ijim_rspexec_exec_log_get(int i);

uint64_t ijim_rspexec_cycle_count(void);   /* accumulated simulated cycles   */
uint32_t ijim_rspexec_pc(void);
uint32_t ijim_rspexec_gpr(int i);          /* 0..31 IPU registers            */
void ijim_rspexec_get_status(ijim_rspexec_status_t *out);
const ijim_rspexec_ucode_tap_t *ijim_rspexec_ucode_tap(void);
uint32_t ijim_rspexec_dma_busy(void);      /* engine-side dma.busy.any()     */
uint32_t ijim_rspexec_dma_full(void);      /* engine-side dma.full.any()     */
/* [rspGoM205] READ-ONLY live views for the dev_window standalone decode
 * (provenance row rsp.view.live_dma_state). Words arrive in the exact
 * SP_PBUS_ADDRESS / SP_DRAM_ADDRESS / SP_READ(WRITE)_LENGTH read layouts
 * (io.cpp:14-30). Zero side effects; idempotent under repeated calls. */
void     ijim_rspexec_dma_current_triplet(uint32_t *w_pbus, uint32_t *w_dram,
                                          uint32_t *w_len);
uint32_t ijim_rspexec_status_full(void);   /* status.full (io.cpp:37 bit4)   */
/* [rs48 rspExecFrontS48] READ-ONLY dry-run twin: remaining SIMULATED CYCLES
 * until busy|full all clear (0 = idle now). Same batch-cost core as the live
 * drain; mutates nothing; idempotent under repeated calls. Used by the
 * composition root's device-progress boundary to size clock warps for
 * observed device-busy spinners (never proportional to retired CPU
 * instructions — sized exclusively by latched DMA register fields). */
int64_t ijim_rspexec_cycles_to_dma_idle(void);
uint64_t ijim_rspexec_instructions_issued(void);
uint64_t ijim_rspexec_devwin_rsp_exec_refusals_serviced(void);
uint64_t ijim_rspexec_refusal_count(void);

/* RDRAM endpoint hooks: the LEG DRIVER (test fixture) installs the guest
 * store of record. A SP-DMA whose endpoint hook is missing REFUSES loudly
 * (REFUSE-MISSING-INPUT) rather than inventing payload bytes. read_fn
 * returns a guest word at a physical address; write_fn receives guest words
 * (WR_LEN DMA). */
void ijim_rspexec_install_ram_io(uint32_t (*read_fn)(uint64_t phys),
                                 void (*write_fn)(uint64_t phys, uint32_t w));
/* [wslFastRealtime] Optional direct host-order RDRAM pointer for O(1) bulk
 * DPC kick capture and Sync_Full span scanning (100% bit-identical to
 * read_fn when in-bounds and word-aligned; falls back to read_fn otherwise). */
void ijim_rspexec_set_fast_rdram(const uint8_t *phys, uint32_t size);
/* [wsl3dUltra] Interactive-only fast overflow skip in rx_event() once the
 * 8192-entry ring has saturated (keeps RX_EVENTS_PAST_CAP exact; 0 effect in
 * headless/era/ctest runs). */
void ijim_rspexec_set_fast_interactive(int on);
/* [playableDrive] O(1) dirty sequence for rsp_epoch_witness() + pending-SP
 * fast-path check for mi_sp_line_fold(). Read-only observability. */
uint64_t ijim_rspexec_witness_seq(void);
int      ijim_rspexec_has_pending_sp(void);
/* [playableDrive] Interactive-only parallel RSP LLE worker fence + horizon:
 * no-op when g_rx_fast_interactive == 0 (all headless/era/ctest runs). */
/* Interactive-only async pure-LLE RSP worker hooks (installed by front_end/).
 * NULL by default: zero threads, zero overhead on headless/era/ctest builds. */
typedef struct {
    void     (*launch)(uint64_t start_tick);
    void     (*sync)(int cancel);
    int      (*is_active)(void);
    int      (*is_worker)(void);
    int      (*is_busy)(void);
    uint64_t (*done_tick)(void);
    uint64_t (*start_tick)(void);
    int      (*next_tick)(uint64_t now, uint64_t *out_tick);
} ijim_rspexec_async_hooks_t;

void     ijim_rspexec_install_async_hooks(const ijim_rspexec_async_hooks_t *hooks);
int64_t  ijim_rspexec_run_async_chunk(int64_t chunk_budget,
                                      const volatile int *cancel_flag,
                                      uint64_t *done_tick_out);
void     ijim_rspexec_async_sync(void);
int      ijim_rspexec_async_next_tick(uint64_t now, uint64_t *out_tick);

/* 1 once the executor's BREAK has posted its OS_EVENT_SP (see below). */
int ijim_rspexec_sp_event_posted(void);
/* [vp108-C] monotonic count of BREAK+interruptOnBreak epilogues that posted
 * OS_EVENT_SP (ares rsp/interpreter-ipu.cpp:54-58 locus). The composition
 * root (main.c sync_mi_lines) drives the MI SP line one raise per unit of
 * this counter — completion-time truth, pi.c ijim_pi_completions() pattern. */
uint64_t ijim_rspexec_sp_completions(void);
/* [spPairDeliveryFX315] Pure per-field SP-completion PAIR-COMPOSITION law
 * (CAPPROV family fx315-sp-pair-composition; derivation block beside
 * RSP_PAIR_LAW_MIN_ANSWER_GAP_TICKS in ijim_rspexec_core.c): returns the
 * COMMITTED visible-answer deadline for a newly armed completion edge given
 * the previous committed answer joint — successive answers never land closer
 * than the retail-witnessed intra-field pair floor (BI bi_sp_pairs Δ set via
 * CA ca_f12 exact reproduction, FT join slope). Never shortens an answer;
 * first-ever answer passes through. Shared VERBATIM by the arm site and
 * ctest rspexec_pairlaw. */
uint64_t ijim_rsp_pair_law(uint64_t proposed_dl, uint64_t prev_answer_tick,
                           int prev_valid);
#define IJIM_RSP_PAIR_LAW_MIN_ANSWER_GAP_TICKS 16744u /* mirror of core's    */
/*   RSP_PAIR_LAW_MIN_ANSWER_GAP_TICKS for law-level fixtures (pinned equal   */
/*   by LAW-A of test_rx_pairlaw; edit one, the suite goes red).               */
/* [rspLatencyY217] Catch-all lazy-retire for the measured SP completion
 * answer-latency law (DEVWIN_RSP_DONE_LATENCY_TICKS, derivation table
 * docs/rspLatencyY217_step0_2026-11-24.md): releases BREAK-armed visible
 * edges whose SIMULATED-clock deadline has passed. Consumed weak-guarded by
 * src/dev_window dispatch(); engine entries also flush inline. */
void ijim_rspexec_lazy_retire(void);
unsigned ijim_rspexec_pending_edges(void);   /* [rspLatencyY217] observe-only */
/* [completionProducerCO278] observe-only existence-explicit FIFO-head armed
 * deadline (tick at which the oldest unlanded completion edge becomes
 * landable): 1 + *out when armed, 0 otherwise (a plain uint cannot encode
 * "none" — tick-0 deadlines are legal). Feeds the idle pump's next-event
 * enumeration so an armed MI.SP edge can never be slept past. */
int ijim_rspexec_pending_deadline(uint64_t *deadline_out);
/* The task layer calls this when a genuinely BLOCKED retQueue consumer is
 * observed awake after the post (retQueue_woken witness field). */
void ijim_rspexec_note_retqueue_woken(void);

/* Refusal witness: the last named refusal with full context (NULL if none). */
typedef struct {
    int      rc;             /* ijim_rspexec_rc_t                            */
    uint32_t guest_addr;
    uint32_t value;          /* instruction word or register value          */
    uint32_t pc;             /* where it happened                           */
} ijim_rspexec_refusal_t;
const ijim_rspexec_refusal_t *ijim_rspexec_last_refusal(void);

/* ---- DPC upper-window adapter (mtc0 $8..$15 -> DPC_START.., cited
 * ~/git_repos/ares/ares/n64/rdp/io.cpp, see ijim_rspexec_dpc.h) ------------
 * Exposed here for the task layer's witness line. */
uint32_t ijim_rspexec_dpc_current(void);
int      ijim_rspexec_dpc_list_kicks(void);   /* completed END-kicks         */
int      ijim_rspexec_dpc_event_posted(void); /* OS_EVENT_DP actually sent   */
int      ijim_rspexec_dpc_busy(void);         /* [perfRealtime] DPC drain active */
void     ijim_rspexec_set_fast_mem(int on);   /* [perfRealtime] direct DMEM/IMEM */
void     ijim_rspexec_set_jit_enable(int on); /* [rspRecomp] x86-64 JIT toggle   */
int      ijim_rspexec_jit_enabled(void);      /* [rspRecomp] 1 if JIT armed      */
/* [dpcC dpcDoneC164] Monotone tally of Sync_Full command bodies retired
 * inside completed spans — the model's execution count OF THE ONE site that
 * carries mi.raise(MI::IRQ::DP) in the cited reference (ares
 * n64/rdp/render.cpp:617-623). MI_DP edge truth locus for the composition
 * root's real-completion-aware law (docs/dpcC_status.md). */
uint64_t ijim_rspexec_dpc_full_sync_completions(void);
/* [dpcC] SCC routes (same entry points tests/rsp_exec drive via
 * ijim_rspexec_internal.h; promoted here for the composition root's DPC MMIO
 * bridge — devwin WIN_RDP answers through THESE, never a second decoder). */
uint32_t ijim_rspexec_cop0_read(unsigned rd);
void     ijim_rspexec_cop0_write(unsigned rd, uint32_t value);
/* [rs48] Authoritative START->END bracket log (spec §A.6 boundary law):
 * monotone total + newest-64 ring fetcher for REAL ucode-authored ranges. */
uint64_t ijim_rspexec_dpc_kick_total(void);
/* [bracketResumeBRK565] The TRUE residence capacity of the KICKS ledger
 * (newest-N ring). Consumers MUST clamp their feed cursors to THIS value
 * and never to a mirrored literal: [brk565] grew the ledger to 1024
 * because one VI field legitimately carries >64 DPC window events in the
 * game's own streaming pattern (Ares trace max 669 END writes/frame), and
 * a consumer-side stale mirror silently EVICTS real brackets (measured
 * live: evicted=751/field at f852 with the producer at 1024). */
unsigned ijim_rspexec_dpc_kick_ring(void);
int ijim_rspexec_dpc_kick_get(uint64_t seq, uint32_t *start, uint32_t *end);
/* [bfc742] Fetch-immediacy capture view: the bracket's operand bytes AS OF the
 * DPC_END write that closed it (ares io.cpp:85 + vulkan/vulkan.cpp:94-109 law;
 * see rx_kick_capture block in ijim_rspexec_dpc.c). nwords==0 => UNCERTIFIED
 * (oversized/dmem-sourced): fall back to walk-time reads. Pointer valid until
 * the KICKS slot for this seq is reused. Census counters are boot-monotone. */
int ijim_rspexec_dpc_kick_get_captured(uint64_t seq, const uint32_t **words,
                                       unsigned *nwords);
void ijim_rspexec_dpc_capture_census(unsigned long long *ok,
                                     unsigned long long *big,
                                     unsigned long long *dmem);
/* [supplyGateLM401 LM1] INDEPENDENT wide-window kick witness (_DBG probe;
 * stderr-only, stdout/XNORM byte-inert). Own 512-slot tick-stamped ring at
 * THE PRODUCER SEAM (rx_dpc_write) plus uncapped all-register write counters
 * {START attempts incl latch-blocked, ENDs, pair-kicks, CURRENT-attempts,
 * XFCs} — deliberately sharing NO state with the rs48 newest-64 ring so the
 * LM1 "kicks==96 wall-vs-artifact" adjudication rests on an instrument
 * family of its own. Composition root owns the sentinel (IJIM_DBG_LM401);
 * this layer stores only a bit (ce_arm shape-twin, prov zero-env law). */
typedef struct { uint64_t t; uint32_t start, end; } lm_kick_rec_t;
typedef struct {
    uint64_t kicks, wr_start, wr_end, wr_current_attempt, wr_xfc;
    uint64_t start_latch_blocked;      /* START writes ignored while valid  */
    uint64_t first_kick_t, last_kick_t;/* sim ticks at pair-close instants   */
    uint64_t lines, print_dropped;     /* line-cap governance (counters stay live) */
    uint64_t resident_window_lo;       /* informational; recomputed by rec() */
} lm_kick_stats_t;
void ijim_rspexec_kicklog_arm(int on);
int  ijim_rspexec_kicklog_armed(void);
void ijim_rspexec_kicklog_stats(lm_kick_stats_t *out);
const lm_kick_rec_t *ijim_rspexec_kicklog_rec(uint64_t seq); /* NULL evicted */
/* [ceCensus completionEdgeV214] _DBG witness arm-setter: THE composition
 * root owns the env sentinel (IJIM_DBG_CE), this layer only stores a bit —
 * zero-knob law keeps every env name out of the rsp_exec tree (prov lint). */
void ijim_rspexec_ce_arm(int on);
/* [winRspLatchUP487] _DBG DEFAULT-OFF RSP-origin latch-store census twin arm
 * (rows [upUP487], stderr-only, observation-only; armed solely by the
 * composition root under sentinel IJIM_DBG_UP487 — see core.c law comment). */
void ijim_rspexec_up487_arm(int on);
/* [haltClearCF269] _DBG step-trace probe: stderr [ceSTEP] retire stream for
 * SIMULATED-tick window [lo..hi] + [ceSNAP] machine picture at every real
 * break while armed (hi==0 disarmed). Root owns IJIM_DBG_RSPSTEP; observer
 * only, stdout untouched. */
void ijim_rspexec_steptrace_arm(uint64_t lo, uint64_t hi);
/* [fairnessSpanFN305] arm/disarm the [fnFN305] SPAN witness rows (stderr-only,
 * observation-only; zero behavior change). Shape-twin of steptrace_arm so this
 * library stays env-lookup-free (rspexec_prov zero-knob law); the composition
 * root reads the sentinel. Default disarmed.                                */
void ijim_rspexec_fnsentinel_arm(int on);

/* ---- task layer (docs/RSP_EXEC_DESIGN.md §3) ----------------------------- */
/* Read the guest task record from OUR DMEM (window-routed) at the measured
 * address 0xFC0 (P3 §1/§6 + captured dmem_anchor0.bin layout). Raw words are
 * carried, never interpreted beyond the declared word0 label. Field-name
 * ambiguity stays a NAMED UNKNOWN (see ijim_rspexec_task.c header). */
typedef struct {
    uint32_t raw[12];        /* 12 words = 48 B as captured                 */
    uint32_t word0;          /* == raw[0]; the §6 "task type" field carrier  */
} ijim_rspexec_task_record_t;

int ijim_rspexec_task_record_read(ijim_rspexec_task_record_t *out);

/* Driver calls after a successful ijim_rsp_task_consume() (the §6 consumed
 * field); the submitted record's five fields are carried, never discarded. */
void ijim_rspexec_task_note_consumed(const ijim_ostask_t *rec);
int  ijim_rspexec_task_consumed(void);

/* §6 machine-checkable witness line (governance item 51 floor). Emitted by
 * the executor when a submitted task's epoch completes via BREAK; printed
 * verbatim into the executor log. The five fields are produced in-process:
 * word0 from the DMEM record our DMA landed, ucode_sha256 over the payload
 * our SP-DMA model moved into IMEM, consumed from the rsp_intf consume
 * return, retQueue_woken from a genuine post-BREAK OS_EVENT_SP delivery that
 * resumed a blocked guest thread, cycle_count from simulated-cycle quanta. */
#define IJIM_RSPEXEC_WITNESS_PREFIX "[rspexec][ostask-floor]"
int ijim_rspexec_format_witness(char out[256]);
/* 1 once the executor has posted its OS_EVENT_SP for the current epoch AND
 * a blocked retQueue consumer was observed awake afterwards. */
int ijim_rspexec_retqueue_woken(void);

/* ---- vector-unit observability (lane rspVecExecW1; suites only) ---------
 * Read-backs of the RX_VU register file / flags / divide-pair state and of
 * the census ledger. Values are engine-produced; nothing here fabricates. */
uint64_t ijim_rspexec_vec_slots_issued(void);   /* core-side instrument     */
int      ijim_rspexec_vec_class_count(void);    /* dispatch-slot class total */
const char *ijim_rspexec_vec_class_name(int cls);
uint64_t ijim_rspexec_vec_class_execs(int cls); /* per-class executed count  */
uint16_t ijim_rspexec_vec_reg_element(int vreg, int elem); /* v0..v31,e0..7  */
uint16_t ijim_rspexec_vec_acc_element(int which, int elem);/* 0=h 1=m 2=l    */
uint16_t ijim_rspexec_vec_flag(int which, int elem); /* 0=vcoh 1=vcol 2=vcch
                                                        3=vccl 4=vce         */
uint64_t ijim_rspexec_vec_refusals(void);           /* loud named refusals   */
/* Public view of ONE dispatch-classification slot (coverage accounting):
 * status ∈ {IJIM_RSPVEC_ST_IMPL, IJIM_RSPVEC_ST_PINNED_NOOP,
 * IJIM_RSPVEC_ST_UNIMPLEMENTED}. */
#define IJIM_RSPVEC_ST_IMPL            0
#define IJIM_RSPVEC_ST_PINNED_NOOP     1
#define IJIM_RSPVEC_ST_UNIMPLEMENTED   2
typedef struct { const char *name; int status; int space; int field; }
    ijim_rspvec_slot_t;
void ijim_rspexec_vec_class_describe(int cls, ijim_rspvec_slot_t *out);

/* Dev-only checkpoint serialization of RSP/VU/DPC execution state. */
size_t ijim_rspexec_ckpt_size(void);
int    ijim_rspexec_ckpt_save(void *buf, size_t cap);
int    ijim_rspexec_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_RSP_EXEC_H */
