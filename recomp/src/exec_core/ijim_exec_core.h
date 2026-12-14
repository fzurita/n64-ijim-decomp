/* ijim_v2 — Phase-1b EXECUTION CORE: shared substrate state + raise-and-report.
 *
 * Lane v2ExecCoreW1. This is the CPU-side execution substrate for authentic
 * recompiled guest bodies produced by the pinned N64Recomp fork
 * (N64Recomp-598ce208 + ijim_dualregion patch). It implements the runtime side
 * of scripts/v2hooks_lane/hooks_spec.jsonl (52 hooks, sha 4402670d...) for the
 * rows that need Phase-1b work, per the gap list G1..G10 in
 * docs/hookSpecP1bPrepS1_impl_2026-11-20.md.
 *
 * Scope law (orchestrator governance item 39 — SYNCHRONOUS-FIRST):
 *   - Every deliberate failure RAISES AND REPORTS (deterministic stderr line
 *     "[exec-raise] <KIND> ..." then abort()). No silent dismissal, no
 *     speculative async machinery. Async interrupt INJECTION is out of scope;
 *     a deterministic pending-interrupt seam is exposed but NEVER auto-delivered.
 *   - Every guest-visible quantity is tick-derived (SIMULATED-CLOCK LAW):
 *     this module and its siblings reference ijim_clock_t only; no host
 *     time-of-day or host-monotonic API appears anywhere (G-CLOCK-PURE).
 *   - All guest memory traffic is bound EXCLUSIVELY through the single L2
 *     translation chokepoint (l2_substrate/mem.c + tlb.c). No second path.
 *
 * Deterministic state is intentionally process-global (single simulation
 * instance per process), matching l2_substrate/threads.c.
 */
#ifndef IJIM_V2_EXEC_CORE_H
#define IJIM_V2_EXEC_CORE_H

#include <stdint.h>

#include "l2_substrate/clock.h"
#include "l2_substrate/mem.h"

/* Pause quantum: ticks charged to the simulated clock per pause_self() call
 * (compiled `j $zero` idle loops; hooks_spec seq 46). One tick per pause is the
 * minimal deterministic quantum; G7 (Count<->owner tick mapping) is undecided,
 * so this constant is the SINGLE place any remap would ever land. */
#define IJIM_EXEC_PAUSE_TICKS 1u

/* Raise kinds: every deliberate refusal is classified so fixtures can assert
 * the exact kind from the child's stderr signature. */
typedef enum {
    IJIM_EXEC_RAISE_MEM_TRANSLATE,     /* MEM_*: translation refused (TLB miss / unmapped) */
    IJIM_EXEC_RAISE_MEM_ALIGN,         /* MEM_*: misaligned width access                    */
    IJIM_EXEC_RAISE_FUNC_UNMAPPED,     /* get_function NULL policy -> refuse loudly (G3)    */
    IJIM_EXEC_RAISE_FUNC_MAP_FULL,     /* function map capacity exhausted                   */
    IJIM_EXEC_RAISE_FUNC_DUP,          /* conflicting duplicate registration                */
    IJIM_EXEC_RAISE_BREAK_TRAP,        /* do_break: REPORT trap policy (governance item 39)  */
    IJIM_EXEC_RAISE_SWITCH_ERROR,      /* switch_error: unmatched jump-table index          */
    IJIM_EXEC_RAISE_SYSCALL_UNIMPL,    /* recomp_syscall_handler: explicit named TODO seam   */
    IJIM_EXEC_RAISE_ERET_NO_PC_SEAM,   /* eret: register-side restore done, PC seam absent  */
    IJIM_EXEC_RAISE_SYNC_UNMODELED,    /* recomp_cp0_sync: 0 measured sites, unmodeled       */
    IJIM_EXEC_RAISE_TLB_BAD_OP,        /* recomp_tlb_op: op outside measured {0,1,2,3}       */
    IJIM_EXEC_RAISE_COP0_BAD_REG,      /* cop0_reg_read/write: register outside routed set   */
    IJIM_EXEC_RAISE_CTX_MISMATCH,      /* hook saw a context other than the bound one        */
    IJIM_EXEC_RAISE_STIMULUS_UNSAFE,   /* a TEST STIMULUS ONLY fake body was reached          */
    IJIM_EXEC_RAISE_TAIL_LIVELOCK,     /* [tj16] tail-transfer drain cycle guard fired         */
    IJIM_EXEC_RAISE_TAIL_NO_DRIVER     /* [tj16] tail edge / watermark w-o armed driver        */
} ijim_exec_raise_kind_t;

const char *ijim_exec_raise_kind_name(ijim_exec_raise_kind_t k);

/* Deterministic raise: prints "[exec-raise] <KIND> <detail>\n" to stderr and
 * abort()s. Message carries no PID/time so repeated runs are byte-identical. */
void ijim_exec_raise(ijim_exec_raise_kind_t kind, const char *fmt, ...)
    __attribute__((format(printf, 2, 3), noreturn));

/* --- lifecycle -------------------------------------------------------------
 * Bind the L2 memory + clock singletons and reset ALL execution-core state
 * (slots, CP0, TLB mirror + ijim_tlb table, function map, counters, seams) to a
 * deterministic start. Must be called before compiling-body execution.
 * The clock pointer must be a stable object: CP0 Count is derived from it. */
void ijim_exec_init(ijim_mem_t *mem, const ijim_clock_t *clock);

/* Accessors for the bound singletons (NULL before init). */
ijim_mem_t       *ijim_exec_mem(void);
const ijim_clock_t *ijim_exec_clock(void);

/* Observability counters (pure counts; used by unit assertions, never read by
 * guest code). */
uint64_t ijim_exec_pause_count(void);

/* Internal accounting used by the pause_self hook: bumps the pause counter and
 * returns the per-pause tick quantum actually charged to the clock. */
void     ijim_exec_note_pause(uint64_t *pause_counter_out);
uint64_t ijim_exec_pause_ticks_per_pause(void);

/* Pause attribution telemetry (set by pause_self when a scheduler thread is
 * current; read by tests). */
void     ijim_exec_pause_attr_note(int thread_id, uint64_t seq);
int      ijim_exec_pause_attr_thread(void);
uint64_t ijim_exec_pause_attr_seq(void);

/* --- miIntDeliverS1: composition-root ERET sink (see ijim_exec_hooks.c) -----
 * When non-NULL the recomp_cp0_eret hook applies its register side effects and
 * hands control to the sink INSTEAD of raise-and-abort; the app arms this only
 * around handler bodies delivered through the interrupt seam and MUST disarm
 * before any other body executes. Sink must not return (longjmps out). */
#include "exec_core/ijim_recomp_contract.h"
void ijim_exec_set_eret_sink(void (*sink)(recomp_context *, uint32_t));
/* schedRedispS3 [srd]: optional observer on every mtc0 of Status (value seen
 * by the machine after masking); NULL keeps all pre-existing behavior. */
void ijim_exec_set_status_observer(void (*obs)(uint32_t value));
/* [greenRegfileGD321] optional observer on every GUEST-authored CP0 register
 * write (emitted mtc0/ctc0 through this contract seam; host-internal cp0
 * staging bypasses it). Receives the BOUND machine file, register index, and
 * authored value. Used by the composition root to stamp guest-visible full
 * register-file restore provenance at the corpus-unique mtc0-EPC chokepoint
 * (three emitter copies of ROM word 0x4003CF1C; see ijim_exec_hooks.c law).
 * NULL default keeps every pre-existing binary byte-identical. */
void ijim_exec_set_cp0_write_observer(void (*obs)(recomp_context *, int, gpr));
/* schedRedispS3 [srd]: optional pre-abort hook on EVERY named exec refusal;
 * if it returns, the loud hard stop proceeds as before. */
void ijim_exec_set_raise_unwind(void (*fn)(int kind));

/* --- isrTailJumpS16 [tj16]: tail-transfer trampoline (see ijim_exec_tramp.c) --
 * Every guest body entered from host top level MUST go through
 * ijim_exec_tramp_run: transformed corpus tails ([tj16-tailxfer] sites) hand
 * their successor PC back to the ACTIVE driver instead of nesting host calls.
 * capture/restore are consulted by os_green at freeze-out/resume-in so each
 * live tree keeps its own driver instance across ucontext switches. */
int      ijim_exec_tramp_run(recomp_func_t *first, uint8_t *rdram,
                             recomp_context *m);
void     ijim_exec_tail_edge(int32_t vram) __attribute__((noreturn));
void    *ijim_exec_tramp_suspend(void);   /* unbind active driver, return it   */
void     ijim_exec_tramp_resume(void *cookie);
void     ijim_exec_tramp_deactivate(void);/* drop any binding (escape pads)    */
uint64_t ijim_exec_tail_xfer_total(void);
uint64_t ijim_exec_tail_xfer_peak(void);
uint32_t ijim_exec_tail_refuse_pc(void);
uint64_t ijim_exec_tail_refuse_count(void);
/* [runtimeDispatchArmingRDA888] WALL #3: guest PC of the LAST body entered
 * through the tail-transfer drain during the most recent ijim_exec_tramp_run
 * leg, 0 when that leg drained nothing (=> callers must keep their pre-existing
 * initial-entry-PC rule). Lets the composition root tell a genuine jr-$ra self-
 * replay from a return into the cell a multi-hop tail chain was heading for. */
uint32_t ijim_exec_tramp_last_pc(void);

/* ---- [cr517] returnTailFixCR517: contig-island direct call + active-C-caller
 * fast return (owner ruling 2026-11-27; laws + guard set in ijim_exec_tramp.c).
 * ijim_exec_tail_contig is emitted by scripts/exec_lane/fallthrough_bridge_bn253
 * .py + contig_tail_cr517.py via the IJIM_TAIL_CONTIG contract macro in place of
 * [bn253-fallthrough] walk-off IJIM_TAIL_EDGE_PC lines whose successor is a
 * statically-known ROM-contiguous island. The ledger tap is fed from the
 * ijim_cpu_block_charge head-charge site (ijim_exec_mem.c). */
void     ijim_exec_tail_contig(uint32_t island_pc, uint32_t caller_head,
                               recomp_func_t *fn, uint8_t *rdram,
                               recomp_context *ctx);
void     ijim_exec_cr517_body_entry(uint32_t pc, uint32_t ra_at_entry,
                                    int driver_entry, char *frame);
void     ijim_exec_cr517_note_head(uint32_t pc, char *frame);
int      ijim_exec_cr517_take_driver_entry_flag(void);
const recomp_context *ijim_exec_cr517_cur_m(void);
uint32_t ijim_exec_cr517_ledger_top_pc(void);   /* 0 = ledger empty (witness) */
uint64_t ijim_cr517_a_total(void);              /* contig direct calls run    */
uint64_t ijim_cr517_b_total(void);              /* active-caller fast returns */

/* [fhFH299 poisonWriterFH299] READ-ONLY tail-arrival witness seam; law and
 * producer-PC semantics documented at the fnptr in ijim_exec_tramp.c. NULL
 * default = one static load + branch per drained successor. */
void ijim_exec_tail_set_arrival_observer(void (*obs)(uint32_t from_pc,
                                                     uint32_t to_pc));

/* [afAF461 trampledFrameAF461] READ-ONLY cp26 interior-ARM witness seam:
 * fires exactly where the production chokepoint #1 sets a NONZERO
 * ijim_resume_target (an activation about to enter an interior resume-alias
 * head = a parked-continuation REVIVAL). Receives (interior_pc, live context)
 * BEFORE the body call. Unarmed NULL default: one static load + branch per
 * drained successor. Observation only; never raises. Law lives at the sink
 * block in src/app/main.c ([trampledFrameAF461]).
 * [iarIAR860 armProvenanceIAR860] WITNESS EXTENSION (inert-when-unarmed):
 * site names the exact production chokepoint — 1u = cr517 PART-A contig
 * direct-call hop (ijim_exec_tail_contig), 2u = driver drain-loop tail-edge
 * successor arrival (ijim_exec_tramp_run); from_pc is that site's documented
 * producer PC (contig: emitting caller head; drain: previous drained
 * successor entry, 0 = armed driver's own first body). No behavior delta:
 * both values already exist at the seam; only the callback signature grew. */
void ijim_exec_set_interior_arm_observer(
    void (*obs)(uint32_t interior_pc, const recomp_context *m,
                unsigned site, uint32_t from_pc));

#endif /* IJIM_V2_EXEC_CORE_H */
