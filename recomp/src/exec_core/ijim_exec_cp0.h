/* ijim_v2 — Phase-1b EXECUTION CORE: CP0 register file (gaps G1-partial, G4, G7).
 *
 * Per orchestrator governance item 39 (SYNCHRONOUS-FIRST), Phase 1b implements
 * the FULL CP0 register file for the MEASURED ROUTED SET — the 11 registers
 * that the green generated output actually routes through cop0_reg_read/write
 * (docs/hookSpecP1bPrepS1_impl_2026-11-20.md §5): {0 Index, 2 EntryLo0,
 * 3 EntryLo1, 4 Context, 5 PageMask, 8 BadVaddr, 9 Count, 10 EntryHi,
 * 11 Compare, 13 Cause, 14 EPC} — plus the Status/interrupt-mask fields that
 * the dedicated cop0_status_read/write contract pair owns. Reads/writes of any
 * OTHER register (e.g. Random, Wired via the generic hook) REFUSE loudly:
 * zero measured traffic, zero invented behavior.
 *
 * ALL register write/read masks and field layouts are cited, not authored,
 * from ~/git_repos/ares/ares/n64/cpu/interpreter-scc.cpp:
 *   getControlRegister case0 Index   bits0-5 tlbEntry, bit31 probeFailure (:4-7)
 *   getControlRegister case2/3 Lo    G|V|D|C[2:0]|PFN bits6-29            (:11-24)
 *   getControlRegister case4 Context bits4-22 = BadVaddr>>13, bits23+ = PTEBase (:25-28)
 *   getControlRegister case5 PageMask bits13-24                            (:29-31)
 *   getControlRegister case8 BadVaddr full                                 (:35-37)
 *   getControlRegister case9 Count  = effectiveCount >> 1                  (:38-40)
 *   getControlRegister case10 EntryHi ASID b0-7, VPN2 b13-39, region b62-63(:44-48)
 *   getControlRegister case11 Compare                                      (:49-51)
 *   setControlRegister case0 Index    bits0-5 + bit31                      (:143-146)
 *   setControlRegister case2/3 Lo     bit0 G,1 V,2 D,3-5 C,6-29 PFN        (:148-159)
 *   setControlRegister case4 Context  PTEBase bits23-63                    (:160-162)
 *   setControlRegister case5 PageMask bits13-24                            (:163-165)
 *   setControlRegister case8 BadVaddr READ-ONLY                            (:166-168)
 *   setControlRegister case9 Count    count[0:31] (ares shifts <<1 internally)
 *   setControlRegister case10 EntryHi ASID b0-7, VPN2 b13-39, region       (:173-177)
 *   setControlRegister case11 Compare, clears Timer pending                (:178-181)
 *   setControlRegister case12 Status  field map, tlbShutdown RO            (:182-208)
 *   setControlRegister case13 Cause   IP0/IP1 only writable                (:281-284)
 *   setControlRegister case14 EPC     full write                           (:285-287)
 *   MFC0 result is sign-extended: rt.u64 = s32(getControlRegister(rd)) (:312)
 *
 * TIMING (gap G7 + SIMULATED-CLOCK LAW): Count is DERIVED from the bound
 * ijim_clock_t tick — Count(view) = written_base + (clock_now - ref_tick).
 * The tick->CPU-clock ratio is the UNDECIDED owner mapping (gap G7); our
 * single documented mapping is 1 tick = 1 Count unit (ares itself counts in
 * half-clock internal units and exposes >>1; cpu.cpp:70-79, cpu.hpp:43).
 * NO host time source participates anywhere. Compare is a plain staged value;
 * timer-interrupt FIRE/INJECTION is deliberately NOT implemented (governance
 * item 39: async injection out of scope until a measured stall funds it).
 *
 * pending_interrupts is an exposed DETERMINISTIC SEAM only: nothing in this
 * substrate ever transitions a pending bit into a delivered exception.
 */
#ifndef IJIM_V2_EXEC_CP0_H
#define IJIM_V2_EXEC_CP0_H

#include <stdint.h>

#include "exec_core/ijim_recomp_contract.h"

/* ---- [cpEpochL] COLD-BOOT CP0 Count EPOCH ORIGIN (device power-on truth) ---
 * IJIM_CP0_COUNT_EPOCH_C0 = the MEASURED guest-visible CP0 Count at THIS
 * title's game-entry handoff (PC==0x80000400, IPL3->game — exactly the moment
 * our ELF-load semantically replaces). On silicon Count is a free-running
 * power-on counter that IPL3 never clears; this substrate loads post-IPL3, so
 * without an epoch origin our world starts Count≡0 while retail's already
 * burned ~0.39 s reaching the handoff. The matched __osTimerServicesInit pins
 * __osBaseCounter=0 (OSTime ≡ RAW Count), and the osContInit twin
 * ai_dma_handshake_once_service@0x4003BF80 compares that raw view against the
 * ABSOLUTE immediate 0x0165A0BC (=23,437,500 ticks = 500 ms @ 46.875 MHz;
 * gen/recomp/ijim_game.c sites 0x4003BFD0-D8 compare + 0x4003BFFC-C03C arm
 * arithmetic). Both worlds ARM the boot-delay countdown (retail's Count at
 * contInit entry measured 0x12D3D97 = 19,742,103 < T); the epoch decides WHERE
 * IN OUR ERA the coherent absolute expiry lands: armed remaining = T −
 * (C0+tick), Compare-cross fires at substrate tick == T − C0 EXACTLY. With
 * base 0 that was tick 23,437,500 — long AFTER the quiesce bracket STOPped
 * the parked daemon (stop#4 @13,031,945; lane padStartK172 class-b verdict:
 * expiry landed late onto an emptied queue). With the measured C0 the fire
 * tick is 5,183,507 — inside the boot-delay gate, matching the DIRECTLY
 * WITNESSED hardware raise at Count 0x165A55C = 23,437,916 (Cause.IP7, pc
 * 0x4003d33c), before any stranding era. Rung-2 device power-on state
 * modeling, same sanctioned family as port model A attach + eepDefaultAttachS153.
 *
 * *** MEASURED VALUE (Lane E c0probe, supersedes Round-A provisional
 * 23,718,750) *** — instruction-tracer reads of effectiveCount>>1 at
 * instructionPrologue over DETERMINISTIC x2 cold boots: c0probe receipts
 * caps/{c0run,c0run_r2}/events.jsonl under Lane E's oracle-E2 capture root
 * (full path recorded in docs/cpEpochL_impl_2026-11-23.md sec.8; kept out of
 * scanned suite sources per the CAPPROV capture-root discipline established
 * in Round A): game_boot_vector pc=0x80000400 guest_count_mfc0_9=0x11688A9
 * (=18,253,993); oscontinit_entry pc=0x4003bf80 (vi_frame=2) count=0x12D3D97
 * (=19,742,103); caps/c0run_ip7/events.jsonl ip7_timer_raise seq=1 at
 * 0x165A55C. Method + addendum: docs/oracleC0E174_impl_2026-11-23.md on
 * campaign branch oracleC0E174 (@65529f5f2). The Round-A "retail SKIPS the
 * arm" premise was OVER-DERIVED from the f00000@+0.506 s gold anchor (which
 * conflates IPL3-burn + gate-expiry + video bringup) and is REFUTED by these
 * receipts; the cure stands because it corrects the epoch ORIGIN so the
 * countdown magnitude and absolute fire point match silicon. All
 * relative-delta consumers (Compare arms are Count+remaining; every other
 * OSTime user in the corpus is a delta) are immune: shifting the origin
 * shifts both sides of every subtraction. */
#ifndef IJIM_CP0_COUNT_EPOCH_C0
#define IJIM_CP0_COUNT_EPOCH_C0 18253993u   /* 0x011688A9 MEASURED at PC==0x80000400 (oracleE2 c0probe x2 deterministic) */
#endif

/* Routed-set membership predicate for the generic cop0_reg_read/write hooks. */
int ijim_exec_cp0_reg_is_routed(int reg);

void ijim_exec_cp0_reset(void);

/* [cpEpochL] The configured cold-boot epoch constant above (readback for
 * tests/forensics; pure getter, zero behavioral surface). */
uint32_t ijim_exec_cp0_coldboot_epoch(void);

/* Raw 32-bit register views with the cited write masks. Reads of unmapped
 * registers, and writes to read-only registers, follow the refusal law:
 * unmapped REGISTER numbers raise; read-only register WRITES are IGNORED per
 * the cited hardware model (ares comments them read-only), not refused — the
 * distinction is the hardware's, not ours. */
uint32_t ijim_exec_cp0_get(int reg);
void     ijim_exec_cp0_put(int reg, uint32_t value);

/* Count view at the current simulated tick (never host time). */
uint32_t ijim_exec_cp0_count_now32(void);

/* --- Status field view (lives in ctx->status_reg per contract layout) -------
 * cop0_status_read/write (hooks.c) route through these. Write mask from ares
 * setControlRegister case12: all fields writable EXCEPT bit21 (tlbShutdown,
 * RO per :199) and the untouched bits 19/23. Status bit26 (FP mode) mirrors
 * into ctx->mips3_float_mode (ares :203 + fpu.setFloatingPointMode :205-207). */
uint32_t ijim_exec_cp0_status_read(const recomp_context *ctx);
void     ijim_exec_cp0_status_write(recomp_context *ctx, uint32_t value);
/* [ie13] intrEnableS13: apply the RFE Status restore half (IE <- EXL carrier,
 * EXL <- 0; error-level eras untouched) WITHOUT the EPC report — for host-side
 * latches that mirror an organic island's mtc0+RFE pair (os_sched ctx_load). */
void     ijim_exec_cp0_eret_restore_ie_from_exl(void);
uint32_t ijim_exec_cp0_intmask(void);          /* Status bits8-15 view  */
int      ijim_exec_cp0_interrupt_enable(void); /* Status bit0 view      */

/* [iew896F change 2] Time-driven IE-edge census summary.
 * Called from the app's per-tick attest chain so the per-site x per-direction
 * edge counters stay OBSERVABLE even when the row cap has been reached or the
 * emission window suppresses every row -- the gap that made IEW896_EDGE_ON's
 * counters go permanently dark at t=41,217,117 while still accruing for
 * another 4.33 Gtick. Driven by the simulated clock, not by emitted rows.
 * No-ops unless IJIM_DBG_IEEDGE is set. Reports rows / cap_dropped /
 * win_suppressed separately so the identity
 *   sum(site/dir counters) == rows + cap_dropped + win_suppressed
 * is checkable from the stream at any point. */
void ijim_exec_ieedge_time_summary(uint64_t now);
int      ijim_exec_cp0_exception_level(void);  /* Status bit1 view      */

/* --- deterministic pending-interrupt seam (NEVER auto-delivered) ----------- */
void     ijim_exec_cp0_set_pending_interrupts(uint32_t ip_bits);

/* miIntDeliverS1: machine-side Status.EXL control (exception-entry sets,
 * eret clears; ares exceptions.cpp). Guest mtc0 CANNOT write EXL/ERL/NI:
 * status_writable_mask excludes bits 3..1 (VR4300i exception-controlled). */
void     ijim_exec_cp0_machine_exl(int level);
void     ijim_exec_cp0_add_pending_interrupt(uint32_t ip_bit);
void     ijim_exec_cp0_clear_pending_interrupt(uint32_t ip_bit);
uint32_t ijim_exec_cp0_pending_interrupts(void);
/* [perfRealtime] Fast read-only mirror of c.pending_ip (kept 100% synced at
 * every mutation site in ijim_exec_cp0.c) for hot-path zero-pending elision. */
extern uint32_t g_ijim_cp0_pending_ip;
extern uint64_t g_ijim_cp0_next_cmp_tick;
/* pending & IntMask (Status bits8-15); with bit0 (IE) as an extra report bit
 * via ijim_exec_cp0_interrupt_enable(). Pure query: no side effects. */
uint32_t ijim_exec_cp0_pending_and_intmask(void);

/* miIntDeliverS1 — hardware accept predicate (ares cpu.cpp instruction() gate:
 * pending&IM && IE && !EXL && !ERL) + exception entry (ares exceptions.cpp
 * trigger(code=0), vector base 0x80000000 + 0x180 when BEV==0).
 * take returns 0 and *vector_pc_out on accepted entry; -1 not acceptable;
 * -2 refused because Status.BEV points at the unpossessed 0xBFC0____ span.
 * epc_observed MUST be a genuinely observed guest PC (declared G1 closure). */
int      ijim_exec_cp0_interrupt_acceptable(void);
int      ijim_exec_cp0_take_pending_exception(uint32_t epc_observed,
                                              uint32_t *vector_pc_out);
/* Compare/Count crossing observation (pure predicate; DELIVERY is G1-scope):
 * returns 1 iff Count has reached Compare in the unsigned forward sense since
 * the Count rebase, i.e. ((count - compare) & ~0x7fffffff... declared below. */
int      ijim_exec_cp0_compare_reached(void);

/* ---- contPreserveEretS26 [cp26] DEFECT T: Compare -> Cause.IP7 raise ------
 * Cited hardware law (read-only references): ares n64/cpu/cpu.cpp:68-75
 * stepCount() sets Interrupt::Timer when a cycle advance crosses Compare
 * (ares n64/cpu/cpu.hpp:421 numbers Timer = 7 == Cause bit 7), and the latch
 * stays raised until software writes Compare (ares n64/cpu/interpreter-scc.
 * cpp:178-183 setControlRegister case 11 clear — mirrored at our put case 11).
 * Because Count here is simulated-clock derived and sampled lazily, the fold
 * tests whether Compare lies inside the traversed interval since its previous
 * sample (the exact union of ares' per-quantum crossing tests); one latch per
 * unacked crossing, held until a guest Compare write clears it (put case 11),
 * never auto-cleared by mere passage of time. ACK ownership stays ORGANIC:
 * this ROM's ISR-walk IP7 leg @L_4003C920 performs mfc0/mtc0 Compare RMW
 * (__osSetCompare twin guest_proc1_80042270) which clears the latch via put
 * case 11 and counts one ack here. Witness counters are total over arbitrary
 * interleavings (unsigned-counter hardening law). Held-streak feeds an
 * app-layer storm cap so raise-without-ack can never loop unbounded across
 * boundaries. */
int      ijim_exec_cp0_timer_ip_fold(void);   /* 1 iff newly raised this call */
uint64_t ijim_exec_cp0_timer_raise_edges(void);
uint64_t ijim_exec_cp0_timer_ack_n(void);
uint64_t ijim_exec_cp0_timer_held_streak(void);

/* ---- [tw141] pacing-timer park adjudication: stamped Compare/Timer history.
 * Observation-only scalars (no prints, no control flow) so DEFAULT boots stay
 * byte-identical; the ONLY reader is the app-layer IJIM_TW141_TIMERWIT readout.
 * kind: 0 = every architectural Compare write (guest mtc0 reg11: arms AND the
 * ISR's mfc0/mtc0 ack-RMW), 1 = every Cause.IP7 raise edge (Count crossing),
 * 2 = every ack (a Compare write landing while IP7 was latched). get() returns
 * 0 and fills val/count/pending/tick for index i, -1 out of range; totals are
 * UNCAPPED, ring capacity is EC_CP0_TW141_RING=64 per kind and overflow is
 * reported LOUD through ijim_exec_cp0_tw141_overflow(). */
uint64_t ijim_exec_cp0_tw141_compare_writes(void);
uint64_t ijim_exec_cp0_tw141_raise_stamps(void);
uint64_t ijim_exec_cp0_tw141_ack_stamps(void);
uint64_t ijim_exec_cp0_tw141_overflow(void);
int      ijim_exec_cp0_tw141_get(unsigned kind, uint64_t i, uint32_t *val,
                                 uint32_t *count, uint32_t *pending,
                                 uint64_t *tick);

/* --- partial architectural exception record (raise-and-REPORT support) -----
 * Sets BadVaddr = vaddr, Context[22:4] = vaddr>>13, Cause.exceptionCode = code
 * (ares memory.cpp:230-234 + exceptions.cpp trigger codes). EPC/EXL are NOT
 * set: the emitted model has no guest-PC to record (gap G1) — declared. */
void ijim_exec_cp0_record_address_exception(uint32_t vaddr, uint32_t code);

/* --- ERET register-side effects (control-flow restore is IMPOSSIBLE here) --
 * Applies the cited model's register-side effects (ares interpreter-scc.cpp
 * :291-303: ERLOP path clears bit2, else clears EXL bit1; llbit clear — our
 * substrate emits no LL/SC so there is nothing to clear, declared) and returns
 * the EPC whose PC-restore cannot happen. Caller then raise-and-REPORTs. */
uint32_t ijim_exec_cp0_eret_apply_register_side(void);
/* [wbf899P1 wallBisectFixWBF899] site-c HOST CALLER ATTRIBUTION (_DBG class):
 * hooks.c passes __builtin_return_address(0) taken AT hook entry; stored only
 * when IJIM_DBG_IEEDGE is armed and appended to site-c rows as eret_host_ra=
 * (executable-relative; see ieedge_exe_base banner). Observer-only, zero
 * decision input. See full rationale block in ijim_exec_cp0.c.               */
void ijim_exec_cp0_eret_note_caller(uintptr_t ra);
/* 1 once eret has been observed (diagnostics). */
int ijim_exec_cp0_eret_observed(void);

/* --- TLB operand staging accessors (for ijim_exec_tlb.c) -------------------
 * Raw staged register words (masked on write per the cited set-control masks).
 */
uint32_t ijim_exec_cp0_staged_index(void);      /* Index  bits0-5 (+bit31)   */
uint32_t ijim_exec_cp0_staged_entry_hi(void);   /* EntryHi raw              */
uint32_t ijim_exec_cp0_staged_entry_lo0(void);  /* EntryLo0 raw             */
uint32_t ijim_exec_cp0_staged_entry_lo1(void);  /* EntryLo1 raw             */
uint32_t ijim_exec_cp0_staged_page_mask(void);  /* PageMask bits13-24 raw   */
/* TLBR loads an entry back into the staging registers (cited TLBR :343-349). */
void ijim_exec_cp0_load_staged_from_tlb(uint32_t entry_hi, uint32_t lo0,
                                        uint32_t lo1, uint32_t page_mask);

/* --- deterministic Random seam (TLBWR selection) ----------------------------
 * ares getControlRandom (:305-308, called by TLBWR interpreter-scc.cpp:366)
 * uses HOST random() over [wired,32); a deterministic substrate cannot.
 * Declared divergence [fetchGateFN254]: sample of the free-running Count view
 * (sim tick == CP0 Count, cpEpochL pin) folded through Knuth's multiplicative
 * hash — hardware EntryRandom changes with CYCLES, not with commit count, and
 * the retired per-commit round-robin-from-0 shape deterministically collided
 * with libultra's slot-0 ROM identity map on the first organic pager tlbwr
 * (BM252 TOP_RISK; anatomy + formula provenance in ijim_exec_cp0.c). Wired
 * (reg6) is not in the routed set and has zero measured writes, so it is
 * fixed at 0 here (unchanged law). */
uint32_t ijim_exec_cp0_random_index(void);

/* [randomSeamRL352] candidate-model feed (definitions exist only under
 * -DIJIM_RL352_M1; calls at the charge site are ifdef-guarded the same way).
 * note_insns: region-entry retirement census for the VR4300 decrement model;
 * reset_counters: Random<-31 reset law applied at ijim_exec_cp0_reset. */
void ijim_exec_cp0_rl352_note_insns(uint32_t n);
void ijim_exec_cp0_rl352_reset_counters(void);

/* --- [ostimerRearmOTMR588] optional timer-domain event observer -------------
 * FORENSIC hook (stderr-witness class): when an app-layer callback is
 * installed, the CP0 seam notifies it at exactly the three sites where the
 * architectural Timer state changes -- the SAME sites the [tw141] rings stamp:
 *   kind 0: guest mtc0 Compare write lands (val = value written)
 *   kind 1: fold() latches a NEW Cause.IP7 edge     (val = Compare crossed)
 *   kind 2: Compare-write clears a raised IP7 (ack RMW) (val = old Compare)
 * NULL (the default) costs one pointer test on those paths; installing a
 * callback changes no control flow, latches nothing, invents no timing: the
 * callback receives pure scalars copied from values the model already
 * computed. Observation-only per ring/spool law. */
typedef void (*ijim_cp0_evt_cb)(unsigned kind, uint32_t val, uint32_t count_at,
                                uint32_t pending_before, uint64_t tick);
void ijim_exec_cp0_set_evt_cb(ijim_cp0_evt_cb cb);

/* [devCheckpointSaveLoad] POD state snapshot for dev inner-loop checkpoints. */
#include <stddef.h>
size_t ijim_exec_cp0_ckpt_size(void);
int    ijim_exec_cp0_ckpt_save(void *buf, size_t cap);
int    ijim_exec_cp0_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_EXEC_CP0_H */
