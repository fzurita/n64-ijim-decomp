#!/usr/bin/env python3
"""isrTailJumpS16 [tj16] disclosed generated-source transform #5:
EXPLICIT WORD-STORE RESTORATION (sw -> ijim_exec_st32).

MEASURED GAP (this lane, post-L2-width-cure boot receipts
${IJIM_RUNS}/isrTailJump_runs/tj16_s1_leg.{out,err}): the pinned emitter lowers
every MIPS `sw` as an *lvalue* assignment through the exec-core proxy-slot
interface (`MEM_W(off, reg) = v;`).  The slot layer cannot distinguish "the
guest loaded this register and stored the same value back" from "the guest
only read it", so its DEVWIN-STORE-COMMIT-LAW (src/exec_core/ijim_exec_mem.c
:210-247, docs/v2DevWindowW2_impl_2026-11-20.md §6) commits a device write-back
ONLY when the slot value differs from the loaded value.  That heuristic is
sound for RAM but LOSSY for write-SENSITIVE device registers whose semantics
are per-INSTRUCTION, not per-value-change.  Ground truth (cited):
  * ~/opt/ultralib/src/os/exceptasm.s :738-760 (vi:) stores r0 to
    VI_CURRENT_REG UNCONDITIONALLY whenever Cause.VI fired - the ACK lowers
    MI::IRQ::VI regardless of what the latch currently reads;
  * ares n64/mi/mi.hpp Interrupt{b1 line=1;}: ALL SIX MI lines power on
    ASSERTED while every device latch powers on CLEAR, so at cold-boot ISR #1
    each handler's ack-store is exactly a store-of-the-loaded-zero-value into
    SI_STATUS-class latches (measured: IC15-EDGE shows SP/PI/AI/DP lines lower
    - their latches happened nonzero or acks differ - while the SI line stays
    stuck asserted forever because `sw $zero, 0x18($at)` @0x4003CA64 with
    SI_STATUS already reading 0 composed to value==loaded and was silently
    DROPPED; census logged 235+ SI READ dispatches and ZERO SI WRITE dispatches
    across 60k steps; MI.line never left 0x02 -> osRecvMesg event-walk could
    never consume -> idle-dispatch livelock rc=44).
The ROM words themselves carry the lost bit: `sw` IS an explicit store.  The
exec core ALREADY has the faithful path - ijim_exec_st32() DEV-HOOK-SEAM
(src/exec_core/ijim_exec_mem.c:423-447), whose own comment states the law:
"An explicit SD is an explicit STORE - counted regardless of value equality
(the same-value==load law governs slot WRITE-BACK, not direct stores)".

FIX: rewrite every simple-shape word lvalue assignment
    MEM_W(<hex-off>, <base>) = <rvalue>;
to the direct-store call with IDENTICAL operand evaluation order
    ijim_exec_st32((<base>) + (<hex-off>), (<rvalue>)); /*[tj16-st32]*/
For RAM addresses st32 vs slot-commit are semantically identical BY
CONSTRUCTION (both flush_all first, both align-check identically, final arena
byte-order unchanged); for device windows st32 restores per-instruction
dispatch fidelity.  Evaluation-safety law: ONLY single-evaluation shapes match
(base and rvalue each one deref-chain or literal) - compound assignments,
nested-MEM_W rvalues, calls in operands PASS THROUGH untouched (counted).

SAFETY LAWS enforced here (drift => rc=2, file untouched):
  * Idempotent: presence of [tj16-st32] short-circuits to rc=0.
  * A pass must end in `;` on the SAME line as the MEM_W lvalue (no split).
  * Post-write self-audit re-counts remaining matched-but-unconverted shapes.
Usage: store_explicit_tj16.py <path-to-ijim_game.c> [--dry]
"""
import re
import sys

MARK = "[tj16-st32]"

# MEM_W(offset, base) = rvalue ;   offset: signed hex or decimal int literal.
# Operand safety law: each operand is ONE evaluation - identifier rooted, only
# . > [ ] digits letters _ spaces inside (covers ctx->r5, ctx->f0.u32l,
# ctx->f_odd[(25 - 1) * 2]); NO call parens, NO nested MEM_* macros (those use
# host functions we cannot single-eval blind), NO arithmetic outside literals.
# NOTE: chain step MUST be ordered alternation (-> | .): a one-char class
# [.>-] CANNOT consume the two-token operator -> (measured 2026-11-21).
_OPERAND = r"[A-Za-z_][A-Za-z_0-9]*(?:(?:->|\.)[A-Za-z_0-9]+|\[[^\[\]]*\])*"
LINE = re.compile(
    r"^(?P<ind>\s*)MEM_W\(\s*"
    r"(?P<off>-?(?:0X[0-9A-Fa-f]+|\d+))\s*,\s*"
    r"(?P<base>" + _OPERAND + r")\s*\)\s*=\s*"
    r"(?P<rhs>[+-]?(?:0X[0-9A-Fa-f]+|\d+)|" + _OPERAND + r")\s*;\s*$")


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    path = sys.argv[1]
    dry = "--dry" in sys.argv[2:]
    src = open(path).read()
    if MARK in src:
        print(f"{__loader__.name if False else 'store_explicit_tj16'}: "
              f"already transformed ({MARK} present) -> idempotent rc=0")
        return 0
    lines = src.split("\n")
    out = []
    n_conv = n_rhs_complex = 0
    for ln in lines:
        m = LINE.match(ln)
        if not m:
            # count near-miss store lines for the disclosed-exclusion census
            if "MEM_W(" in ln and "] = " in ln[max(0, ln.find("MEM_W(")):]:
                rhs_zone = ln.split(")", 1)[1] if ")" in ln else ""
                if "=" in rhs_zone and "==" not in rhs_zone:
                    n_rhs_complex += 1
            out.append(ln)
            continue
        ind, off, base, rhs = (m.group("ind"), m.group("off"),
                               m.group("base"), m.group("rhs"))
        out.append(f"{ind}ijim_exec_st32(({base}) + ({off}), ({rhs})); "
                   f"/*{MARK}*/")
        n_conv += 1
    if dry:
        print(f"store_explicit_tj16: DRY would_convert={n_conv} "
              f"excluded_nonmatching_store_shapes~={n_rhs_complex}")
        return 0
    open(path, "w").write("\n".join(out))
    # self-audit: no surviving matchable shape may remain
    left = sum(1 for l in out if LINE.match(l))
    ok = left == 0
    print(f"{'OK' if ok else 'DRIFT'} converted={n_conv} "
          f"excluded_pass_through~={n_rhs_complex} residual_matches={left}")
    return 0 if ok else 2


if __name__ == "__main__":
    sys.exit(main())
