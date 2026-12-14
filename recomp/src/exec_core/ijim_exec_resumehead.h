/* ijim_v2 — L2 EXEC_CORE: STARVED-HEAD ADMISSION REDIRECT POLICY KERNEL
 * (lane poisonWriterFH299, boot evidence boot witness logs).
 *
 * THE DEFECT THIS CLOSES (measured on branch base b872167 + this lane's
 * byte-store class-splitter leg FH_s1_fullarmed rc=44 xnorm==e2b75f8a.. EXACT
 * vs the FF/FG banked armed literal — pollution-proved observation-only):
 * guest thread_entry_loop_37's recv band is compiled into five registry heads
 * {0x40021164,68,6C,70,78}. The TRUE instruction stream is
 *     0x40021164: lui   $v0, 0x4005          ; $v0 producer (const load)
 *     0x40021168: lw    $a1, 0x14($sp)       ; $a1 SOLE producer (reload of
 *                                              ;  cell PA 0x40053A44, provably
 *                                              ;  constant 0x40053A40 since
 *                                              ;  boot init @t=9,392,668)
 *     0x4002116C: addiu $a0, $v0, -0x8       ; consumes live-in $v0
 *     0x40021170: jal   sync_acquire         ; consumes live-in $a1 ($ra arm =
 *                                              ;  0x40021178 per es6-jalink-v2)
 * EVERY corpus edge INTO the consumer node executes its own delay-slot reload
 * (`lw $a1,0x14($sp)` at 0x400211B4/0x400211C4 before goto/TAIL_EDGE_PC), and
 * the bne loop-back lands ON the reload head itself. Verified exhaustively in
 * gen/recomp/ijim_game.c regions 7327+/2605362/2605877/2606390/2606901 by this
 * lane; ZERO static call sites exist for any resume_site_* symbol. Therefore
 * an activation that BEGINS at 0x4002116C is the ONLY way $a1 can reach the
 * jal without passing its producer — a named-entry admission carrying whatever
 * volatile era the single shared machine register file held (regSeedS4 law).
 * MEASURED: exactly THREE such activations in the whole leg, ticks
 * {12,532,127 / 12,540,981 / 12,558,788} = the three cluster epochs; each files
 * $a1 = 0x04001000 (PI/RSP staging address from the interleaved PI/DMA helper
 * eras) into the callee sextet slot instead of 0x40053A40; BODYLOAD then reads
 * a stale kind word, the busygate skips dispatch, and the E92 latch never
 * clears (beat-7 wall lead). Byte-store bypass EXCLUDED outright: full-leg B8/
 * H16 commit census over PA 0x40053A00..4C returned ZERO hits (first-ever byte-
 * class watch over this band), and post-init W32 writes to the reload cell ≠
 * its constant = ZERO. Class = C-ii interior-hop control flow, NOT C-i.
 *
 * THE LAW (hardware-fidelity argument):
 * A hardware fetch stream NEVER begins mid-band with foreign live-ins — every
 * PC it reaches was produced by a jump/fallthrough that carried the operands
 * the guest compiler guaranteed on that path. Our substrate's named-entry
 * admissions key on a stored $ra whose value 0x4002116C is NEVER written by
 * ANY jal site in the ROM (the only link covering this band is 0x40021170 ->
 * 0x40021178): the value exists solely because a save/restore keyed on a
 * HALF-ERA strand placed PC and registers from different moments. The lawful
 * repair recomputes the starved operand from ITS OWN unique side-effect-free
 * producer instead of trusting the stranded volatile: enter at 0x40021168
 * (the reload head) instead of 0x4002116C. Value-exactness for EVERY possible
 * arrival era: the redirected prologue executes exactly `lw $a1,0x14($sp)`
 * against the provably-constant cell [loop_sp+0x14] = 0x40053A40, i.e. the
 * identical value every healthy corpus edge carries; $v0/$a0 are untouched by
 * the added instruction (its own charge tuple shifts by +1 unit @0x40021168 —
 * declared uniform tick move, ERA#20 banking input, no silent rebank here).
 * Observation channels keep seeing the REDIRECTED pc (one consistent world
 * view); registry identity/name/interior-marking of both heads stay intact.
 *
 * Zero knobs: compile-time table, unconditional when armed-by-construction.
 * Pure logic: no globals, no I/O, no clock reads — exhaustively unit-testable
 * (tests/exec_core/test_ec_resumehead.c pins every row of the table below). */
#ifndef IJIM_EXEC_RESUMEHEAD_H
#define IJIM_EXEC_RESUMEHEAD_H

#include <stdint.h>

/* Returns the lawful activation head for a requested body-entry/successor PC,
 * or 0 when the pc admits as-is (identity law). Call sites MUST treat nonzero
 * as "re-resolve the body under the returned pc and continue" — never as an
 * error. Hot-path cost unarmed-by-table-miss: one integer compare chain.     */
uint32_t ijim_rh_lawful_head(uint32_t entry_pc);

#endif /* IJIM_EXEC_RESUMEHEAD_H */
