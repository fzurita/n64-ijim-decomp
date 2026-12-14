/* ijim_v2 — L2 EXEC_CORE: anchor take-hop POLICY KERNEL (lane interruptTakeCS283).
 *
 * WHY (docs/completionProducerCO278_impl_2026-11-25.md §4/§5 + witness receipt
 * hardware MI witness logs): pinned-Ares delivers a masked MI
 * interrupt at the VERY NEXT instruction boundary after Cause.IP2 goes pending
 * (ares n64/cpu/cpu.cpp:136-144 -> n64/cpu/exceptions.cpp:1-33 trigger(0); the
 * forceSynchronize(jitClockTarget=0) at :64-66 exists precisely to guarantee
 * that one-boundary latency). This substrate sampled delivery ONLY between
 * frozen-tree bodies {scheduler top-of-loop, idle pump, fresh-entry window}, so
 * a long resident guest body deferred the vector by its whole remaining extent
 * (measured unit #7: line raised @3,256,888, taken @3,259,851 = +2,963 t late;
 * the ROM's single-outstanding ack-identity window closed => correct-wastebasket
 * drop => wall). The emitted corpus bills EVERY retired region through
 * ijim_cpu_block_charge(N, pc) at region-entry anchors, every anchor is an
 * architecturally COMPLETE position for the resident stream, and the witness
 * measured max 41-tick inter-anchor gaps inside the dead zone vs 2,963 ticks of
 * actual deferral: sampling Cause at those anchors reproduces Ares granularity
 * up to the corpus's own region bound.
 *
 * MEASURED RESUMPTION LAW (legs cs_FA_fixshallowA + cs_FB_v2shallowA): this
 * substrate's handler chains complete WITHOUT executing their terminal rfe
 * inside the nested call (INT-HANDLER-COMPLETED(noeret) is the shape of EVERY
 * AI/RSP delivery in healthy boots; INT-HANDLER-ERET total=0), because the
 * follow-on regions of the ISR chain are dispatched LATER by the step driver
 * under the vector-era identity ("frozen continuations own this resume path",
 * [cp26]). Two naive resumptions are measured DEAD ENDS:
 *   (a) continuing the interrupted C frame IN PLACE lets the ISR's late rfe
 *       fire app_eret_sink_persistent's legacy freeze against the VICTIM's
 *       slice while __osRunningThread names the vector ctx — zombie slot ->
 *       thread-list decay -> named refusal ~400K ticks later (cs_FA);
 *   (b) yielding to step-driver FRESH entry dies at the named frontier
 *       "thread-entry@EPC extract-absent" whenever EPC is not a registered
 *       corpus head — the scheduler refuses BY NAME and never invents a
 *       callee (cs_FB at pc 0x4003B044 inside ai_dma_start_if_idle).
 * THE SOUND ROUTE IS FREEZE-AT-THE-ANCHOR: restore the machine file from the
 * pre-delivery SHADOW (victim era, keyed by owner tcb), freeze the live host
 * continuation AT this architectural stop point ([ers]-legal: same position
 * class as every ERET-SWITCH retirement freeze), and let normal dispatch THAW
 * it when the guest republishes the owner thread — ijim_os_green_has_frozen()
 * outranks registry decode at selection time, so no mid-function entry point
 * ever needs to exist. hi/lo survive naturally: they are per-body C locals on
 * the frozen stack, and reconnaissance confirmed nested trees never alias them.
 * This preserves exactly what hardware preserves across exception entry: the
 * interrupted stream's full state, resumable where it stopped.
 *
 * THIS FILE IS THE PURE DECISION LAW only: admissibility predicate, the
 * shadow-save ledger keyed by owning OSThread identity, plus the three-row
 * outcome classification consulted by the composition-root glue
 * (src/app/main.c). It touches NO global scheduler state. Rejected alternatives
 * kept as evidence, not code: in-place continue (organic/shadow variants) and
 * fresh-entry handoff (see (a)/(b) above); dispatcher or policy changes were
 * never candidates.
 * [cw287 AMENDMENT] freeze-at-anchor was later measured DEAD too (CS §6(c));
 * shipped stage-law resumed mode-(ii) via fresh-edge on demand-census heads.
 * [cy289 A2-INPLACE AMENDMENT] docs/candidateLaw2DesignCW287 §2 + audit
 * docs/candidateLaw2CY289_audit.md: for mode-(ii) completions the resume is IN
 * PLACE (shadow restore + probe return ≡ silicon nesting exception work atop
 * the interrupted stream); the cs-era in-place death class is guarded by G1
 * served-term mask + G2 status-era restore + seam-table scoping (LAW-G below).
 * Organic RFE / thread-switch shapes keep the pad route verbatim.
 */
#ifndef IJIM_EXEC_ANCHORTAKE_H
#define IJIM_EXEC_ANCHORTAKE_H

#include <stdint.h>
#include <string.h>

#include "exec_core/ijim_recomp_contract.h"

/* Cause.IP index of the RCP (MI) input — pending_ip words are stored UNSHIFTED
 * by IP index (ijim_exec_cp0.c c.pending_ip law), so bit 2 IS the IP2 term. */
#define IJIM_ATK_IP2_BIT 0x4u

typedef struct {
    uint32_t pending_ip;   /* cp0 pending word (bit N == IP-N asserted)       */
    uint32_t status_reg;   /* CP0 Status snapshot (IE=bit0 EXL=1 ERL=2 IM=8..) */
} ijim_atk_gate_t;

/* 1 iff the RCP term itself is pending (lane scope: the CO-named defect class
 * is the MI/RSP line -> Cause.IP2 hop; other IP terms keep the pre-existing
 * seam granularity — DECLARED narrowing, see impl doc residual row).          */
int ijim_atk_rcp_term_pending(uint32_t pending_ip);

/* Accept-gate mirror of ijim_exec_cp0_interrupt_acceptable() (ares cpu.cpp
 * :129-131,:137-138 operands) recomputed from pure scalars so the LAW can be
 * unit-pinned; glue cross-checks agreement with the live accessor.            */
int ijim_atk_gate_open(ijim_atk_gate_t g);

/* Full anchor-attempt predicate: gate AND RCP-term AND ownership-match (rs4:
 * running==owner!=0, regs homed on the resident stream) AND inside a green
 * slice AND not already inside another take/delivery. Every argument is a
 * plain bool-shaped int; nothing here reads globals.                          */
int ijim_atk_attempt_needed(ijim_atk_gate_t g, int owned, int slice_active,
                            int busy, int green_on);

/* [cw287] Explosion-control seam gate: binary search over the compile-time
 * sorted-unique demand-seam table (src/app/cs287_seam_law.h). Empty/NULL table
 * admits NOTHING (stage-OFF semantics).                                */
int ijim_atk_seam_present(const uint32_t *seams, unsigned n, uint32_t pc);

/* Full staged-attempt predicate: LAW-C conjunction AND seam membership.   */
int ijim_atk_attempt_admitted(ijim_atk_gate_t g, int owned, int slice_active,
                              int busy, int green_on,
                              const uint32_t *seams, unsigned n, uint32_t pc);

/* ---- [cy289 candidateLaw2CY289] A2-INPLACE policy surface (LAW-G) ----------
 * A2 resumes the interrupted owner IN PLACE (host C-stack nesting ≡ hardware
 * interrupt nesting; docs/candidateLaw2DesignCW287 §2-A2, admissibility audit
 * docs/candidateLaw2CY289_audit.md). Two divergences from silicon require PURE
 * sampling-window policy at this layer (zero guest-visible state):          */

/* G1 SERVED-TERM MASK. The healthy-boot handler chain defers its device ACK
 * past the nested return (CS impl §5: INT-HANDLER-COMPLETED(noeret) is the
 * shape of EVERY AI/RSP delivery), so a pending IP term can still be set when
 * the resumed owner re-samples an anchor. Silicon cannot observe a second take
 * for an in-service event because the CPU does not regain interruptible stream
 * until after the ack precedes the rfe; the served mask extends exactly that
 * window. Admit only terms NOT currently in service:                       */
int ijim_atk_term_fresh(uint32_t pending_ip, uint32_t served_mask);

/* One deterministic mask step: bits whose live pending word dropped them were
 * acked through the cp0 clear path and are RELEASED; delivered_terms become
 * masked. Compose order matters: release-before-mark.                       */
uint32_t ijim_atk_served_advance(uint32_t served, uint32_t delivered_terms,
                                 uint32_t still_pending);

/* N3 HEADROOM FLOOR. Host analogue of the ROM sizing ONE fixed exception-stack
 * slot for its chain (audit I1): if the executing green slice's remaining stack
 * budget is below the compile-time floor, DEFER the take (level stays pending,
 * next anchor re-samples — observation-point deferral, never suppression).    */
int ijim_atk_headroom_ok(unsigned long avail_bytes, unsigned long floor_bytes);

/* Full A2 admission: attempt_admitted AND fresh-term AND headroom-floor.     */
int ijim_atk_a2_admitted(ijim_atk_gate_t g, int owned, int slice_active,
                         int busy, int green_on,
                         const uint32_t *seams, unsigned n, uint32_t pc,
                         uint32_t served_mask,
                         unsigned long stack_avail, unsigned long stack_floor);

/* Resume mode for a completed delivery (d > 0): the organic-RFE / thread-
 * switch shapes keep the MEASURED pad route (longjmp value 4 absorb + abandon,
 * CW machinery kept verbatim); a plain body return WITHOUT eret and WITHOUT a
 * switch is completion mode-(ii) — resume IN PLACE by shadow restore + probe
 * return. d <= 0 modes are ATK_RS_NONE (the caller funnels via classify).   */
typedef enum {
    IJIM_ATK_RS_NONE     = 0, /* nothing to resume here (classify owns it)    */
    IJIM_ATK_RS_PAD      = 1, /* organic RFE or guest THREAD-SWITCH consumed  */
                               /* the machine era: shipped pad absorption      */
    IJIM_ATK_RS_INPLACE  = 2  /* handler returned normally mid-nest: owner     */
                               /* resumes AT THE EXACT PC IT TOOK FROM          */
} ijim_atk_resume_mode_t;
ijim_atk_resume_mode_t ijim_atk_resume_mode(int d, int eret_done, int switched);

/* ---- shadow-save ledger keyed by the owning OSThread identity --------------
 * Single-deep per caller frame (reentrancy excluded by attempt_needed's busy
 * flag). save snapshots THE machine register file exactly as the resident
 * owner's architectural state at the anchor (ctx->rN materialized corpus law;
 * hi/lo ride the frozen C stack as body locals). restore REFUSES to transplant
 * onto a different identity (key mismatch => zero writes, returns 0): eras may
 * never mix.                                                                    */
typedef struct {
    uint32_t        key;         /* owner tcb captured at save (0 = empty)     */
    recomp_context  saved;       /* full register-file copy incl FPR/SR         */
    unsigned long   saves, restores, key_refusals;
} ijim_atk_shadow_t;

void ijim_atk_save(ijim_atk_shadow_t *s, uint32_t owner_tcb,
                   const recomp_context *machine);
int  ijim_atk_restore(const ijim_atk_shadow_t *s, uint32_t owner_tcb_now,
                      recomp_context *machine);

/* ---- outcome classification ------------------------------------------------
 * d = interrupt_delivery_core(anchor) return value: >0 handler chain ran to
 * completion in this nested call; 0 gate closed between predicate and take;
 * -1/-2 named refusals. A genuine organic RFE longjmps out of the core BEFORE
 * any return (exc_eret_sink law) and lands at the step-driver pad directly.  */
typedef enum {
    IJIM_ATK_OUT_NOTHING = 0, /* nothing delivered: level stays pending, the
                               * NEXT anchor re-samples it (ares cpu.cpp:129-134
                               * level-resample law; observation-point deferral,
                               * never suppression of a device event)         */
    IJIM_ATK_OUT_HANDOFF = 1, /* delivery completed: park the victim AT the
                               * anchor (shadow-restore + green freeze), the one
                               * resumption route measured LIVE in this engine
                               * (THAW outranks registry decode — [srd])       */
    IJIM_ATK_OUT_REFUSE = 2   /* named refusal: escalate through the frontier
                               * funnel loudly; never swallow, never reorder    */
} ijim_atk_outcome_t;

ijim_atk_outcome_t ijim_atk_classify(int d);

#endif /* IJIM_EXEC_ANCHORTAKE_H */
