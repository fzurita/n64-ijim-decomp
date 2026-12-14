/* ijim_v2 — L2 OS_SCHED: the MINIMUM cooperative-scheduler surface honoring the
 * thread-spawn bodies adopted from scripts/threadspawn_lane/pending_v2_adoption/
 * (lane v2ThreadSpawnW1).
 *
 * WHAT THIS IS: the host-side "wiring" that lets the ROM's OWN thread-spawn
 * code (osCreateThread/osStartThread/__osEnqueueThread/__osPopThread/
 * __osDispatchThread/__osEnqueueAndYield recompiled bodies) run to completion
 * under a cooperative, tick-deterministic host driver, and that continues from
 * the guest-state checkpoint the bodies left behind. Every scheduling DECISION
 * below is delegated to guest state the ROM bodies themselves maintain
 * (__osRunQueue / __osRunningThread / __osActiveQueue in guest RAM); this
 * module NEVER authors an OS-level selection, preemption, or state rule of its
 * own. Machine-readable rule provenance: src/os_sched/os_sched_rules.json
 * (scanned by tests/os_sched/os_provenance_scan.py in ctest `os_provenance`).
 *
 * WHAT IS NOT MODUELED (declared UNKNOWN, never defaulted plausibly):
 *   - No time-slice preemption: the matched corpus contains NO tick-based
 *     preemption rule (only priority comparison at enqueue points,
 *     startthread.c:583-585). This scheduler therefore does NOT preempt on
 *     tick expiry. The per-step tick quantum is a HARNESS CADENCE constant
 *     (precedent: IJIM_EXEC_PAUSE_TICKS, hooks_spec seq 46), never an OS
 *     policy claim.
 *   - No guest PC register seam exists (exec_core gap G1): a thread's
 *     context.pc is materialized as the NEXT function-map target, and an
 *     unmapped target is the NAMED frontier (never an invented stub body).
 *   - Thread-entry bodies and __osCleanupThread are NOT in the adopted set:
 *     entering them REFUSES BY NAME (extract-absent frontier), per the
 *     frontier law; this module never continues past a callee it does not
 *     possess.
 *   - Membership truth is LAYERED per docs/retailSurviveV_status.md v2
 *     (dispatchSemW189): dispatch identity (__osRunningThread + own state
 *     word), then the __osRunQueue NEXT-family walk, then the GATED cold
 *     __osActiveQueue chain. A block NONE of these authorities proves is
 *     refused (OS-REFUSE-NOT-ACTIVE): fabricated thread-state blobs are
 *     never stepped, and unlinked/stale tlnext debris is never dereferenced
 *     on the hot dispatch path (retail reads that list ONLY cold — destroy).
 *
 * Host hygiene (gates G-CLOCK-PURE / G-KNOB-ZERO / G-SIGNAL-ZERO): no host
 * time APIs, no getenv, no signal handling; simulated clock advances ONLY by
 * the declared per-step quantum via l2_substrate/clock.h.
 */
#ifndef IJIM_V2_OS_SCHED_H
#define IJIM_V2_OS_SCHED_H

#include <stddef.h>
#include <stdint.h>

#include "l1_loader/rom_image.h"
#include "exec_core/ijim_exec_ctx.h"
#include "exec_core/ijim_recomp_contract.h"
#include "l2_substrate/clock.h"

/* --------------------------------------------------------------------------
 * OSThread guest layout (offsets in bytes). GROUND TRUTH: the matched retail
 * struct __OSThreadContext + OSThread_s in
 * rom_build/src/matching/libultra/os/thread.c:31-59, cross-checked against
 * every offset the adopted recompiled bodies themselves use (os_create_thread
 * 0x4003C484/490/4A0/4AC/4C0/4C4/4E8/4EC/500/504/51C/520/534/544/550/554/558/57C
 * and os_dispatch_next_thread 0x4003CE5C/CE68). u64 context fields are stored
 * big-endian: HI word at OFF, LO word at OFF+4.
 * ------------------------------------------------------------------------ */
#define IJIM_OST_NEXT        0x00u  /* struct OSThread_s *next       (ld:49)  */
#define IJIM_OST_PRIORITY    0x04u  /* OSPri priority                (ld:50)  */
#define IJIM_OST_QUEUE       0x08u  /* struct OSThread_s **queue     (ld:51)  */
#define IJIM_OST_TLNEXT      0x0Cu  /* struct OSThread_s *tlnext     (ld:52)  */
#define IJIM_OST_STATE       0x10u  /* u16 state                     (ld:53)  */
#define IJIM_OST_FLAGS       0x12u  /* u16 flags                     (ld:54)  */
#define IJIM_OST_ID          0x14u  /* OSId id                       (ld:55)  */
#define IJIM_OST_FP          0x18u  /* int fp                        (ld:56)  */
#define IJIM_OST_CTX         0x20u  /* __OSThreadContext context     (ld:58)  */
/* Context field offsets = IJIM_OST_CTX + (field index in thread.c:31-42). */
#define IJIM_OSC_A0          0x38u  /* u64 a0  (ctx+0x18)                    */
#define IJIM_OSC_SP          0xF0u  /* u64 sp  (ctx+0xD0)                    */
#define IJIM_OSC_RA          0x100u /* u64 ra  (ctx+0xE0)                    */
#define IJIM_OSC_LO          0x108u /* u64 lo  (ctx+0xE8)                    */
#define IJIM_OSC_HI          0x110u /* u64 hi  (ctx+0xF0)                    */
#define IJIM_OSC_SR          0x118u /* u32 sr                                */
#define IJIM_OSC_PC          0x11Cu /* u32 pc                                */
#define IJIM_OSC_CAUSE       0x120u /* u32 cause                             */
#define IJIM_OSC_BADVADDR    0x124u /* u32 badvaddr                          */
#define IJIM_OSC_RCP         0x128u /* u32 rcp                               */
#define IJIM_OSC_FPCSR       0x12Cu /* u32 fpcsr                             */
/* GPR index i (r1..r31) lives at IJIM_OSC_GPR + 8*i — the declaration order
 * at, v0, v1, a0..a3, t0..t7, s0..s7, t8, t9, gp, sp, s8, ra of the matched
 * struct (thread.c:32-36) maps onto host r1..r31 in that same order; the
 * loader below encodes the map explicitly. */
#define IJIM_OSC_GPR         0x20u  /* == IJIM_OST_CTX (at is first field)   */

/* --------------------------------------------------------------------------
 * Thread state values — matched-corpus literals (never renamed "plausibly"):
 * ------------------------------------------------------------------------ */
#define IJIM_OSS_STOPPED     1u  /* (1 << 0): createthread.c:576; stopthread.c:573 */
#define IJIM_OSS_RUNNABLE    2u  /* (1 << 1): startthread.c:567; yieldthread.c:560 */
#define IJIM_OSS_RUNNING     4u  /* (1 << 2): stopthread.c:562 case; adopted
                                  * os_dispatch_next_thread body @0x4003CE5C    */
#define IJIM_OSS_WAITING     8u  /* (1 << 3): recvmesg.c:568; sendmesg.c:566;
                                  * startthread.c:575                           */

/* --------------------------------------------------------------------------
 * OS data globals (guest VAs) — rom_build/linker/symbol_addrs.ld:1578,1590,
 * 1592-1594 cross-checked against the literal lui/addiu address pairs inside
 * the adopted bodies (os_create_thread @0x4003C56C/588; os_start_thread
 * @0x40041BC0/BD0/C80/CAC; os_dispatch_next_thread @0x4003CE48/CE64).
 * The sentinel at os_sched_runqueue_sentinel_addr() is NOT a hardcoded VA:
 * it is DISCOVERED from the ROM word at __osRunQueue itself (seed step below)
 * and measured to carry { next=0, priority=-1 } in the retail image.
 * ------------------------------------------------------------------------ */
#define IJIM_OSG_RUNQUEUE     0x400479F8u
#define IJIM_OSG_ACTIVEQUEUE  0x400479FCu
#define IJIM_OSG_RUNNING      0x40047A00u
#define IJIM_OSG_INTMASK      0x40047980u

/* ROM-authored initializer for __OSGlobalIntMask — matched twin
 * rom_build/src/matching/libultra/os/initialize.c:556
 * (`u32 __OSGlobalIntMask = 0x003fff01;`). The seeder VERIFIES the ROM word
 * equals this; a mismatch is a loud refusal, not an override. */
#define IJIM_OSG_INTMASK_INIT 0x003FFF01u

/* Harness cadence (NOT an OS policy — see header banner): every scheduler
 * STEP (a guest-body entry attempt or a named-frontier observation) charges
 * exactly this many simulated ticks. Selection never consults the clock.
 * Precedent: IJIM_EXEC_PAUSE_TICKS (ijim_exec_core.h, hooks_spec seq 46). */
#define IJIM_OS_STEP_TICKS    1u

/* Bound for the __osActiveQueue tlnext-chain walk (cycle guard; the chain is
 * terminated by the ROM sentinel, whose tlnext word aliases ROM data — a
 * BOUNDED walk is the honest bound, not an assumption). */
#define IJIM_OS_ACTIVE_WALK_MAX 64u

/* --------------------------------------------------------------------------
 * Refusal kinds (all NEW named classes; no existing refusal class is touched).
 * These are RETURNED as data (never abort): the scheduler's contract is to
 * report walls by name so fixtures can assert them.
 * ------------------------------------------------------------------------ */
typedef enum {
    IJIM_OS_OK = 0,
    IJIM_OS_STEP_IDLE,        /* __osRunningThread == 0: nothing runnable     */
    IJIM_OS_STEP_ENTERED,     /* thread's context.pc mapped; body entered     */
    IJIM_OS_STEP_FRONTIER,    /* context.pc unmapped -> NAMED frontier below  */
    IJIM_OS_REFUSE_NOT_ACTIVE,/* step targeted a thread block NO membership
                               * authority proved live (fabricated blob
                               * refused; see ijim_os_thread_is_active)      */
    IJIM_OS_REFUSE_SEED,      /* ROM-word seeding refused (digest gate or
                               * sentinel/intmask verification failed)        */
    IJIM_OS_REFUSE_ARG        /* NULL/zero argument to a scheduler API        */
} ijim_os_result_t;

const char *ijim_os_result_name(ijim_os_result_t r);

/* --------------------------------------------------------------------------
 * Census (observability ONLY; guest code never reads it). gate_runner.c
 * awaits a "picks>0 census from real execution" — picks counts every STEP in
 * which the scheduler carried a nonzero __osRunningThread toward its mapped
 * (or frontier) next body under tick control.
 * ------------------------------------------------------------------------ */
typedef struct {
    uint64_t steps;             /* total scheduler steps                */
    uint64_t enters;            /* steps that entered a mapped body     */
    uint64_t picks;             /* steps that carried a runnable thread */
    uint64_t frontier_hits;     /* steps that hit a named frontier      */
    uint64_t refuses_not_active;/* fabricated-blob refusals             */
    uint64_t walker_noncanonical_halts;
                                /* WALKER-NONCANONICAL-REFUSE gate fires (observability ONLY) */
} ijim_os_census_t;

void ijim_os_sched_reset(void);           /* zero census + module state     */
const ijim_os_census_t *ijim_os_sched_census(void);

/* Bind the simulated clock the step quantum is charged to (must be the SAME
 * stable object ijim_exec_init bound; process-global like the rest of the
 * substrate). Returns IJIM_OS_REFUSE_ARG on NULL, else IJIM_OS_OK. */
ijim_os_result_t ijim_os_sched_bind_clock(ijim_clock_t *clock);

/* ---- ROM-authored data seeding --------------------------------------------
 * Load ONLY the ROM-initialised .data words the adopted bodies read BEFORE
 * any ROM code wrote them (the OS globals block + the chain of queue-head
 * targets they point at). Bytes come from the MD5-GATED ijim_rom_t handle
 * (caller opened with retail md5 70de1eab508596b6bbefd168b5d07194) through
 * the L1 DUALSPAN main-image mapping; every word is printed as a witness
 * record and fed into the consumed-record digest. NOTHING is synthesized:
 * the sentinel identity {next=0, priority<0} and the int-mask initializer
 * are VERIFIED against measured/ROM values or this function refuses.
 * Returns count of words seeded (>=0), or the NEGATIVE refusal enum
 * (e.g. -(int)IJIM_OS_REFUSE_SEED). */
int ijim_os_seed_rom_globals(const ijim_rom_t *rom);

/* The sentinel VA discovered during seeding (0 before a successful seed). */
uint32_t ijim_os_runqueue_sentinel_addr(void);

/* ---- guest-state reads (production exec_core LD path; alias-safe) --------- */
uint32_t ijim_os_running_thread(void);   /* __osRunningThread word   */
uint32_t ijim_os_active_queue_head(void);/* __osActiveQueue word     */

/* Is `t` a live ROM-authored thread? 1/0 via THREE faithful authorities,
 * cheapest first (dispatchSemW189; full provenance at the definition):
 *   RUNG 1 dispatch identity — t == __osRunningThread AND its OWN +0x10
 *     state half-word decodes to a corpus lifecycle value (the pair the ROM
 *     dispatch body writes together; routed on without list reads by the
 *     corpus itself at destroythread.c:565/:581);
 *   RUNG 2 reachability from __osRunQueue through the NEXT(+0)/priority(+4)
 *     family alone (the link family retail scheduler traffic actually uses:
 *     startthread.c:567-568 enqueue, thread.c:561-563 dequeue walk), NULL +
 *     seed-verified sentinel terminators, cycle/self-loop guards, bounded,
 *     canonical-class admission before every hop;
 *   COLD FALLBACK the walkerFixR184 gated __osActiveQueue tlnext walk —
 *     consulted ONLY when both fast rungs fail to prove membership, gates
 *     and the one-shot named halt WALKER-NONCANONICAL-REFUSE retained
 *     verbatim (termination laws NULL link + ROM tail-sentinel identity,
 *     circular-revisit stop, load-free mem-layer admission).
 * An unproven block returns 0 and callers keep OS-REFUSE-NOT-ACTIVE
 * semantics — never a blind dereference, never silent continuation, never a
 * guest-state write. */
int ijim_os_thread_is_active(uint32_t t);

/* ---- context move (guest OSThread context area <-> host recomp_context) ---
 * Pure plumbing: values travel exactly as the ROM bodies wrote them (see the
 * create/dispatch body offsets cited above). NO field is defaulted: whatever
 * the guest RAM holds (including the boot zero-loop's zeros for fields the
 * ROM never wrote before first dispatch) is what loads. A thread NOT on the
 * liveness is REFUSED (OS-REFUSE-NOT-ACTIVE) — fabricated blobs never
 * touch the machine context. */
ijim_os_result_t ijim_os_ctx_load(uint32_t t);   /* into bound ctx          */
ijim_os_result_t ijim_os_ctx_save(uint32_t t);   /* raw persist: ONLY correct
                                                  * when live Status already
                                                  * carries enabled state in
                                                  * EXL (handler-era shape) */
/* [ieContractJH398 r4300SavedSrCarrierLaw] OSIntEntry-twin persistence for a
 * thread saved because an ACCEPTED interrupt preempted it: persists T_CONTEXT.sr
 * under the MIPS R4300i exception-entry shape (carrier bit1 <- EXL-or-IE, IE
 * bit0 <- 0), matching what silicon's in-handler context save authors even when
 * this substrate's nested-delivery route has shadow-restored the pre-take
 * Status onto the live file first. Persisting the raw post-restore word there
 * loses the carrier and kills IE permanently through the compose+eret round
 * trip (@0x4003CE68/@0x4003CE90/@0x4003CFBC) — MEASURED as the wakeQuiesceDW393
 * §3.2 L2 terminal quench by this lane's leg jh_measA. Law body + citations:
 * src/os_sched/ijim_os_sched.c osc_sr_carrier_of(). */
ijim_os_result_t ijim_os_ctx_save_interrupted(uint32_t t);
uint32_t ijim_os_ctx_pc(uint32_t t);             /* context.pc (no write)   */

/* ---- [readyPreemptRB392] host-mirrored interrupt-return priority PREEMPT ---
 * OWNER SANCTION 2026-11-26 ("Fence lifted for authentic hardware/libultra
 * preemption ... Pure ROM priority preemption at interrupt return is Rung-1
 * hardware fidelity, not fabrication"): when a completed interrupt/event
 * delivery leaves a STRICTLY higher-priority thread queued at the head of
 * __osRunQueue, real N64 hardware + libultra NEVER resume the interrupted
 * lower-priority thread at its taken PC — the L_4003CB88 compare runs, the
 * victim is re-queued via __osEnqueueThread, and __osDispatchThread publishes
 * and erets into the run-queue HEAD (Ares exhibits exactly this). This is the
 * ONE named entry point authorized to perform those exact ROM-authored queue/
 * identity/state stores from the host side; every other path of this module
 * keeps the byte-purity doctrine untouched.
 *
 * Semantics are a store-for-store twin of the emitted bodies (gen/recomp):
 *   - PRIORITY COMPARE per L_4003CB88 (victim +0x4 vs run-queue-head +0x4,
 *     signed): NOT strictly-better => returns 0 with ZERO writes (today's
 *     INPLACE-resume world stays byte-identical: the retail else-branch
 *     prepends the victim then dispatches that same victim back — an
 *     observably identical self-resume, declared-equivalent no-op here);
 *   - branch TAKEN => OSIntEntry-twin save first (ijim_os_ctx_save(victim) +
 *     context.pc slot IJIM_OSC_PC <- taken_pc; island-side restore rides the
 *     proven STEP-driver ctx_load law incl. the miIntDeliverS1 Status fold),
 *     then __osEnqueueThread(&__osRunQueue, victim) verbatim (descending walk,
 *     ties FIFO-after-equal, +0 next / +8 qBack=&__osRunQueue word, sentinel
 *     terminator), then __osDispatchThread stores verbatim: pop head
 *     (sw next into the head cell), sw __osRunningThread<-head, sh
 *     RUNNING(1<<2) halfword at chosen+0x10 (BE u32-view (state<<16)|low).
 * Returns 1 iff the epilogue executed (identity republished to the head);
 * 0 iff nothing qualified (zero guest bytes written). NO synthetic wake edge,
 * NO fabricated queue entry, NO fairness invention: only a TCB ALREADY queued
 * READY by the guest's own wake bodies can ever be dispatched here.        */
int ijim_os_interrupt_return_preempt(uint32_t victim_tcb, uint32_t taken_pc);

/* Read-only census for witnesses: evaluations, preempts executed.          */
void ijim_os_preempt_census(unsigned long long *evals,
                            unsigned long long *preempts);

/* ---- cooperative step ------------------------------------------------------
 * One deterministic step, derived ENTIRELY from guest tick state + guest RAM:
 *   1. read __osRunningThread; 0 -> IJIM_OS_STEP_IDLE (no tick charged);
 *   2. active-chain gate (fabricated blob -> IJIM_OS_REFUSE_NOT_ACTIVE);
 *   3. context.pc -> quiet function-map probe:
 *        mapped   -> save nothing (caller owns contexts), load target thread
 *                    context, CHARGE IJIM_OS_STEP_TICKS, return
 *                    IJIM_OS_STEP_ENTERED with *fn_out set;
 *        unmapped -> CHARGE the quantum, record frontier name, return
 *                    IJIM_OS_STEP_FRONTIER. Never invents a callee.
 * The result NEVER depends on host insertion/registration order: selection
 * authority is the guest RAM the ROM bodies maintain (startthread.c:581-585,
 * adopted __osDispatchThread body @0x4003CE48-54). */
ijim_os_result_t ijim_os_step(void (**fn_out)(uint8_t *, recomp_context *),
                              uint32_t *pc_out, char *name_buf, unsigned name_cap);

/* Frontier name from the last STEP_FRONTIER ("" if none). Deterministic. */
const char *ijim_os_last_frontier(void);

/* Deterministic digest (FNV-1a 64 over the witness lines emitted so far,
 * incl. every ROM-seed word consumed). Printed by suites as the
 * consumed-record digest; two identical runs MUST print the same value. */
uint64_t ijim_os_witness_digest(void);
void     ijim_os_print_witnesses(void);   /* print consumed-record ledger    */

/* Dev-only checkpoint serialization of OS scheduler sentinel + preempt stats. */
size_t   ijim_os_sched_ckpt_size(void);
int      ijim_os_sched_ckpt_save(void *buf, size_t cap);
int      ijim_os_sched_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_OS_SCHED_H */
