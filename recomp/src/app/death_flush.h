/* [termFlushAJ370] DEATH-PATH LEDGER FLUSH — pure decision law (ctest-pinned).
 *
 * WHY A HEADER OF PURE PARTS EXISTS (maxTicksHO338 precedent: src/app/
 * tick_cap.h): the risky half of a death-path flush is its DECISION MATH —
 * who may emit, how many times, what a wall-timeout notice turns into at
 * the next boundary. That half is pure integer/state logic and is pinned
 * here in milliseconds by tests/test_death_flush_aj370.c on every ctest
 * run. The half that genuinely needs a boot — WHICH ledgers really appear
 * on a walled/tick-capped leg, and whether stdout really stays a
 * byte-prefix — is proven by the lane's declared legs and is NOT claimed
 * by this file.
 *
 * THE ZERO-DISPOSITION LAW (G-SIGNAL-ZERO compliance, docs/GATE_SEMANTICS.md):
 * the substrate ratifies ZERO in-process signal dispositions — no signal(),
 * no sigaction, no crash-parking. This lane therefore catches NOTHING in
 * signal context. Wall-timeout NOTIFICATION instead rides a file channel:
 * the boot_leg.sh watchdog (and its TERM/INT forward traps) touch a
 * per-leg sentinel file NAMED TO THE CHILD VIA THE ENVIRONMENT before
 * entering the old TERM->5 s->KILL ladder, and the guest process POLLS
 * that file's existence at the SAME pre-existing post-service completion
 * edges the tick cap already uses. Detection means: flush what is already
 * computed (once, gated, stdout-pure) and then self-terminate with
 * raise(SIGTERM) under the DEFAULT disposition — so the death remains a
 * signal-15 death and the wrapper/cert rc stays EXACTLY 143, exactly as if
 * the wrapper had delivered the TERM itself. Disposition vocabulary is
 * never touched by the guest process at all; the wrapper ladder is
 * UNCHANGED as the fallback for binaries predating this instrument (or
 * for a world that reaches no covered edge inside the grace — that residue
 * is the documented, priced residual lossy class).
 *
 * CONTRACT (generalizes the ww18 law that flushed wcens_dump() beside the
 * RSP-out-of-range death exit: "flush what is already computed before the
 * process dies", applied to EVERY armed ledger at EVERY remaining death
 * vector except host-side crashes):
 *   * OBSERVATION ONLY. No guest state is written, no scheduler/wake-order
 *     decision is made, no simulated tick is consumed. The poll is one
 *     access() per THROTTLED edge and costs zero bytes; a capped or walled
 *     leg's stream law is untouched.
 *   * DEATH-CLASS TRUTHFULNESS: sentinel detection ends in
 *     raise(SIGTERM) under the DEFAULT disposition — never exit(N).
 *     exit(143) would be a LIE the boot_leg.sh watchdog cannot tell: its
 *     internal wall-fire path forwards the death but never sets GOT, so a
 *     voluntary exit code would propagate raw and a wall-killed era leg
 *     would masquerade as rc=0. The pure model below encodes the law as
 *     "self-terminate under default disposition", never as an exit code.
 *   * IDEMPOTENCE-ONCE: exactly one emitter run per process, whichever
 *     death vector arrives first (a tick cap and a wall notice racing the
 *     same boundary must not double-print any ledger).
 *   * UNARMED BYTE-PURITY: when NO ledger sentinel is armed the mechanism
 *     emits ZERO bytes on stderr and ZERO bytes on stdout — the death
 *     stream is byte-identical to a default-disposition death of the
 *     pre-change binary. stdout is NEVER appended to in any case: the dup2
 *     swap in main.c routes FRE-based ledger families into the STDERR log,
 *     so the XNORM-hashed stdout stream stays a byte-prefix law intact.
 */
#ifndef IJIM_DEATH_FLUSH_H
#define IJIM_DEATH_FLUSH_H

/* Idempotence-once guard: first claim wins, every later claim loses.
 * (Not resettable by design: a ledger that already rolled out on this
 * process must never roll out again, regardless of vector order.) */
typedef struct { int claimed; } ijim_death_guard_t;

static inline int ijim_death_guard_claim(ijim_death_guard_t *g)
{
    if (g->claimed) return 0;
    g->claimed = 1;
    return 1;
}

/* Boundary decision for the sentinel poll. `notice_present` is the verdict
 * of the throttled access(F_OK) probe (1 = the wrapper announced the wall).
 *   0 -> NOTHING: keep running (the announcement is not ours to pre-empt).
 *   1 -> FLUSH_AND_SELF_TERM: run the once-guarded emitter (whose own
 *        armed-gate decides the bytes), then end the process under the
 *        signal's DEFAULT disposition (rc truth law above).
 * `any_armed` deliberately does NOT gate the dying — it gates only the
 * EMISSION, so an unarmed leg dies byte-identically to the pre-change
 * binary. */
enum {
    IJIM_DEATH_ACT_NOTHING = 0,
    IJIM_DEATH_ACT_FLUSH_AND_SELF_TERM = 1
};

static inline int ijim_death_action_for(int notice_present)
{
    return notice_present ? IJIM_DEATH_ACT_FLUSH_AND_SELF_TERM
                          : IJIM_DEATH_ACT_NOTHING;
}

#endif /* IJIM_DEATH_FLUSH_H */
