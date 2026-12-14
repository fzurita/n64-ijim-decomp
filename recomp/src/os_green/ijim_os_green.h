/* ijim_v2 — L2 OS_GREEN: frozen-host continuations at ROM-authored switch
 * boundaries (lane schedRedispS3). [srd]
 *
 * WHY (docs/schedRedispS3_status_2026-11-21.md): with the jal-link fidelity
 * corpus transform (jal_link_fidelity.py in the exec tooling lane dir) every
 * parked/blocked thread's guest
 * resume word [TCB+0x11C] now holds its TRUE continuation address (measured:
 * 0x40040E10 inside os_set_thread_pri; 0x40040944 inside sync_acquire). Those
 * addresses are mid-function instruction-stream positions for which NO
 * registry function start exists — this compiled substrate has no
 * instruction-granular entry, so re-entering "at context.pc" is impossible by
 * construction (FRONTIER rc=42). On hardware the CPU itself preserves each
 * thread's live position; the faithful host analogue is to preserve the LIVE
 * HOST CONTINUATION of a switched-out call tree exactly where the machine
 * would have stopped it — at the ERET boundary that ends __osDispatchThread —
 * and to restore THAT instead of any body head. This module is pure
 * mechanism: an identity-keyed table of suspended ucontexts plus one register-
 * file copy each. It authors no scheduling decision: the app driver calls it
 * only after guest code itself republished __osRunningThread and executed the
 * ROM's own restore-island + MI-mask epilogue up to recomp_cp0_eret.
 *
 * DECLARED DIVERGENCES (documented, deliberate):
 *  D-GREEN-FREEZE: freeze happens AFTER the island clobbered shared ctx->rN
 *    with incoming-thread TCB words — identical to what hardware does to the
 *    outgoing thread's registers (the DISPATCH/RESUME path saves no GPRs --
 *    zero save sites along that route; but NOTE corrected 2026-11-23 per
 *    tcbSlotAuditS211: the __osException island at guest 0x4003C7A4..0x4003C838
 *    DOES full-context-save sp/ra/EPC+, so never cite this line as a
 *    corpus-wide no-GPR claim), except C-stack locals survive here.
 *  D-GREEN-REGS: on resume the slot's captured register-file copy travels with
 *    the thread (hardware would later reload garbage-but-ROM-visible words);
 *    chosen because the missing save makes literal-hardware register truth
 *    un-runnable in this model. Guest RAM remains the sole selection authority.
 *    AMENDED 2026-11-25 by lane greenRegfileGD321 (docs/e10AccountingGC320_impl
 *    defect chain steps 5-8): the transplant is now PROVENANCE-GATED (LAW-GD-C
 *    below) so a frozen snapshot may never clobber a live register file that
 *    already carries the woken thread's OWN fresher guest-authored restore. The
 *    divergence stays (stale-but-own snapshots still travel), but cross-epoch
 *    identity theft (wearing another epoch's face) is eliminated at :375.
 *  The host NEVER writes a T_CONTEXT: same law as the legacy escape path.
 */
#ifndef IJIM_V2_OS_GREEN_H
#define IJIM_V2_OS_GREEN_H

#include <stddef.h>
#include <stdint.h>

#include "exec_core/ijim_recomp_contract.h"

typedef void (*ijim_green_fn_t)(uint8_t *rdram, recomp_context *ctx);

/* Driver-facing slice outcomes (what ended the green slice). */
#define IJIM_GREEN_SLICE_FROZEN 0 /* tree reached eret; continuation kept      */
#define IJIM_GREEN_SLICE_RETURN 1 /* top fn returned normally (thread quiesced)*/

int   ijim_os_green_available(void);            /* 1 = ucontext usable         */

/* True while a green slice's tree owns the C stack (used to gate observers). */
int   ijim_os_green_slice_active(void);

/* [cy289 A2/N3] Bytes of the EXECUTING slice's own host stack still below the
 * current frame (stacks grow down; measures from a local probe to the slot's
 * mmap base). 0 when no slice is executing. Host mechanism only: zero guest-
 * visible state; consumed solely by anchor-admission headroom flooring.      */
unsigned long ijim_os_green_stack_free(void);

/* Identity bookkeeping (identity == OSThread block VA published as running). */
int   ijim_os_green_has_frozen(uint32_t tcb);
int   ijim_os_green_frozen_ra_sp(uint32_t tcb, uint32_t *ra_out, uint32_t *sp_out);
unsigned ijim_os_green_frozen_count(void);
/* Mark a tree dead whose C stack was abandoned by a named-refusal unwind. */
void  ijim_os_green_abandon(uint32_t tcb);

/* Run ONE slice for `tcb`. mode=0: fresh entry calling fn on the green stack;
 * mode=1: resume the stored frozen continuation (fn ignored). `machine` is THE
 * live register file every body points at; freeze captures / resume transplants
 * a copy around the context swap (f_odd stays the shared global backing).
 * Returns IJIM_GREEN_SLICE_* ; on RETURN *ra_out gets ctx->r31 at return
 * (creation-seed law: cleanup chain then continues through normal registry
 * re-entry, which the ROM-authored guest state already points there).
 * Refuses (<0): -1 table full/mmap, -2 bad state, -3 slot busy/frozen. */
int   ijim_os_green_run(uint32_t tcb, int mode, ijim_green_fn_t fn,
                        uint8_t *rdram, recomp_context *machine,
                        uint32_t *ra_out);

/* Called from the app's persistent eret sink while a slice is executing:
 * freezes the CURRENT slice's continuation and returns control to the driver
 * call above ijim_os_green_run(). Nonzero = handled; 0 = not inside a slice
 * (caller must take its own legacy route). */
int   ijim_os_green_freeze_current(void);

/* [resumeFeedPhaseRFP842] Name the freeze DOOR for the save-census (_DBG class,
 * env IJIM_DBG_RFP842): each app call site tags its own route right before
 * ijim_os_green_freeze_current() so [rfp842S] SAVE rows carry provenance.
 * Disarmed cost: one store. Zero guest-visible effect.                    */
void  ijim_os_green_set_freeze_door(const char *tag);

/* ===== [greenRegfileGD321] GUEST-RESTORE PROVENANCE LEDGER ==================
 * Root-of-roots cure (e10AccountingGC320 verdict): when the step driver wakes a
 * thread whose tree sits FROZEN, run(mode=1) used to UNCONDITIONALLY transplant
 * s->saved over g_machine — clobbering the correct register file the ROM's OWN
 * dispatch context-restore tail had just loaded from the woken thread's TCB
 * cells with whatever snapshot the freeze happened to capture (possibly another
 * epoch's file, captured during a cross-label intra-slice dispatch epoch).
 * Laws implemented here (unit suite os_green_provenance):
 *   LAW-GD-A (event stamp): every guest-authored full-register-file restore
 *     completes at the corpus-unique mtc0-EPC chokepoint (ROM word 0x4003CF1C,
 *     three emitter copies; measured unique producer of cop0_reg_write reg 14).
 *     The composition root validates authorship ([owner+0x11C]==authored EPC
 *     word via production BE loader) and calls note_guest_restore() with the
 *     data-flow owner ($k0 := popped-thread pointer, same $v0 the ROM publishes
 *     into __osRunningThread) plus the live machine image it left behind. Each
 *     accepted event bumps a monotonic restore GENERATION counter. A rejected /
 *     unattributable event INVALIDATES any standing claim (fail-conservative).
 *   LAW-GD-B (freeze era record): ijim_os_green_freeze_current() stamps the
 *     slot with the generation current at capture time (slot_saved_gen()).
 *   LAW-GD-C (resume provenance test): mode==1 skips the stale-overwrite memcpy
 *     iff a claim is armed AND claim-owner == this slot key (both through the
 *     engine-wide canonicalizer) AND claim-generation > slot capture-generation
 *     AND the live register file still EQUALS the noted image on every witness
 *     leg (all GPRs except kernel scratch k0/k1 — the emitted epilogue between
 *     0x4003CF1C and the RFE writes ONLY r26/r27 + FP state — plus hi/lo).
 *     status_reg is EXCLUDED by measurement: the ROM's own RFE epilogue applies
 *     its architectural Status transform (EXL clear / IE restore,
 *     ijim_exec_cp0_eret_apply_register_side) after EVERY restore completes,
 *     so SR always drifts between stamp and decision while already carrying
 *     the woken thread's composed era ([TCB+0x118] -> mtc0 Status @0x4003CE90).
 *     Identity correctness, never outcome imposition: no value,
 *     queue, or selection datum participates in the decision.
 *   LAW-GD-D (consume-once): every entry INTO a body (fresh OR resumed) retires
 *     the standing claim, because that body mutates the shared file afterwards;
 *     a later resume may only skip on the strength of a NEWER restore event.
 * Zero guest-visible state authored; zero scheduling-order change; zero knobs
 * (compile-direct law; getters exist for forensics/unit tests only).          */
void     ijim_os_green_note_guest_restore(uint32_t owner_tcb,
                                          const recomp_context *machine);
void     ijim_os_green_invalidate_file_provenance(void);
uint64_t ijim_os_green_restore_events(void);   /* accepted LAW-GD-A events      */
unsigned ijim_os_green_provenance_armed(void); /* claim currently standing      */
uint64_t ijim_os_green_stale_skips(void);      /* LAW-GD-C memcpys skipped      */
uint64_t ijim_os_green_transplants(void);      /* LAW-GD-C memcpys applied      */
/* Forensics (insertion-order stable). */
unsigned ijim_os_green_slot_count(void);
uint32_t ijim_os_green_slot_key(unsigned i);
const char *ijim_os_green_slot_state(unsigned i);
/* [greenRegfileGD321] LAW-GD-C decision witness (rare: one call per mode==1
 * RESUME entry). The composition root may observe each provenance decision —
 * slot key, whether the overwrite was skipped, and why/why not expressed ONLY
 * as law inputs (claim armed, canonicalized owner, generation pair, count of
 * differing non-scratch GPR legs). Observation-only; NULL default costs one
 * branch per resume. */
typedef struct {
    uint32_t key;             /* normalized slot key being resumed             */
    unsigned skip;            /* 1 = stale frozen-file overwrite was skipped    */
    unsigned armed_in;        /* claim armed at decision time                   */
    uint32_t owner;           /* claim owner (normalized; 0 if none)            */
    uint64_t claim_gen;       /* claim generation                               */
    uint64_t snapshot_gen;    /* slot's captured generation                     */
    unsigned diff_gpr_legs;   /* #non-scratch GPR legs differing from image     */
    unsigned diff_hilo;       /* hi/lo leg drift at decision time               */
    unsigned diff_sr;         /* status_reg drift (EXCLUDED leg; reported so
                               * the documented wake-drift class stays MEASURED
                               * not assumed on every era)                      */
} green_prov_decision_t;
void ijim_os_green_set_decision_observer(
    void (*obs)(const green_prov_decision_t *d));
/* [greenRegfileGD321] LAW-GB witness: generation stamped into slot i's frozen
 * snapshot by its most recent freeze (LAW-GB test + census readout). */
uint64_t ijim_os_green_slot_saved_gen(unsigned i);

/* ===== [winDivForkDIV575] DV-B retire-identity forensic probe =============
 * Sentinel-gated (_DBG class, env IJIM_DIV575_PROBE) STDERR-ONLY observation of
 * the host register/shadow identity around an escape longjmp back to the step
 * driver. Disarmed cost: one cached getenv() branch. Zero guest-visible effect,
 * zero stdout output (stdout purity law keeps XNORM byte-pure). See
 * docs/winDivForkDIV575_impl_2026-11-29.md.                                 */
typedef struct {
    uint64_t rbx, rbp, r12, r13, r14, r15, rdi, rsi, rsp, rip;
} div575_regs_t;
int  ijim_div575_probe_on(void);
void ijim_div575_capture(div575_regs_t *o);   /* live nonvolatile regs at call */
void ijim_div575_dump_slots(uint32_t suspect);

/* Dev-only checkpoint serialization of green provenance ledger (host C stacks
 * are not serialized; load abandons any active/frozen slots cleanly). */
void   ijim_os_green_abandon_all(void);
size_t ijim_os_green_ckpt_size(void);
int    ijim_os_green_ckpt_save(void *buf, size_t cap);
int    ijim_os_green_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_OS_GREEN_H */
