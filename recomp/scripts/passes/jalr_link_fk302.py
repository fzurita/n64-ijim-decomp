#!/usr/bin/env python3
"""staleRaResumeFK302 disclosed generated-source transform [fkJ1]: MIPS JALR
link-register fidelity for indirect dynamic-dispatch calls.

MEASURED GAP (docs/staleRaResumeFK302_impl_2026-11-25.md): the [es6-jalink-v2]
pass (scripts/exec_lane/jal_link_fidelity.py) discloses in its own header that
"Indirect jalr / HLE-hook emissions are untouched". Measured consequence on
gen/recomp/ijim_game.c @ ed8aa146: ALL 236 emitted indirect-call sites
(`LOOKUP_FUNC(ctx->rN)(rdram, ctx);`, each preceded by a `// 0xPC: jalr $rs`
word comment; audit: 236/236 single-operand form => link register is ALWAYS
$ra) execute their callee WITHOUT ever writing $ra := PC+8. VR4300 semantics:
a single-operand jalr writes GPR[31] = address of the instruction AFTER THE
DELAY SLOT (= jalr_pc + 8) as part of jump execution, i.e. AFTER the delay
slot has run but BEFORE the target's first instruction. Ares ground truth:
n64/cpu/interpreter-ipu.cpp CPU::JR/JALR link path with pipeline.pc advanced
past the current word (same +8 law es6 v2 re-derived for jal).

WITNESSED CONSEQUENCE (armed leg fk_w1_armed, fullarmed set + IJIM_DBG_FK302,
$IJIM_RUNS/staleRaResumeFKRuns/fk_w1_armed/, rc=42 tick 18,829,403, xnorm
6673a755... == era#20 banked armed literal): yield_ready_wait @0x40032268
dispatches the audio completion callback through slot PA 0x4005BA9C via
`jalr $v1` @0x40032288 (decomp twin func_80032268.c `(*_DAT_4005ba9c)();`;
slot filled t=10,221,654 by FUN_80025680 to 0x40036CE4 =
aux_completion_gate_acquire_once head). Hardware would have entered that
callee carrying $ra=0x4003228C; our fold enters it with whatever stale value
the context-restored activation carried ($ra=0x40034128 per [fkFK302] CHG
fire rings), so the callee's prologue `sw $ra,...` banks the WRONG envelope
(CELL1 ring row t=18,828,083 val=0x40034128 written under charge-head
0x40036CE4/n=7) and the eventual jr-$ra/resume-word consumption lands on the
musyx_mixer_update MIDPOINT backdoor 0x40034128 (midpoint_copies n_exec=11 ==
aux-gate n_exec=11 one-for-one) instead of returning into yield_ready_wait —
the exact H2 resume-class chain that ends in the sentinel-0x40060000 frontier.

FIX: pure ISA semantics restoration, zero authored logic. For each emission
site whose word comment is `// 0xPC: jalr  $rs` (single operand) and whose
dynamic call statement `LOOKUP_FUNC(ctx->rN)(rdram, ctx);` follows before any
structural break, inject IMMEDIATELY BEFORE the call line:
    ctx->r31 = 0X(PC+8)u;   /*[fkFK302-jalrlink-v1]*/
Placement law: after any pre-call delay-slot statements (they run first, both
here and on hardware) and before the target executes (link wins over anything
the delay slot wrote to r31, exactly as jump-execution order dictates) — no
refusal class needed for r31-tainted delay slots because insertion point IS
hardware ordering. Idempotent. Refuses rc=2 on drift (zero sites, a jalr
comment without a reachable LOOKUP_FUNC call before structural breakage, or a
multi-operand/`jalr $rd,$rs` form appearing corpus-wide WITHOUT this file
being extended -- link-register choice must never be guessed).
Usage: jalr_link_fk302.py [path-to-ijim_game.c] [--dry]
"""
import hashlib
import re
import sys

MARK = "/*[fkFK302-jalrlink-v1]*/"
JALR = re.compile(r"^    // (0x([0-9A-F]{8})): jalr\s+\$[a-z][a-z0-9]*\s*$")
JALR_MULTI = re.compile(r"^    // 0x[0-9A-F]{8}: jalr\s+\$[a-z][a-z0-9]*,\s*\$")
CALL = re.compile(r"^    LOOKUP_FUNC\(ctx->r\d+\)\(rdram, ctx\);$")


def sha(p):
    h = hashlib.sha512()
    with open(p, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()[:16]


def main():
    args = sys.argv[1:]
    dry = "--dry" in args
    path = next((a for a in args if not a.startswith("--")),
                "gen/recomp/ijim_game.c")
    pre = sha(path)
    lines = open(path).read().splitlines(keepends=True)
    n = len(lines)
    if any(MARK in l for l in lines):
        print(f"[fkJ1] already applied ({MARK} present) — idempotent NO-OP")
        return 0
    multi = sum(1 for l in lines if JALR_MULTI.match(l))
    if multi:
        print(f"[fkJ1] REFUSE: {multi} multi-operand `jalr $rd,$rs` word "
              "comments found; link register is rd there, NOT $ra — extend "
              "this pass explicitly before applying (never guess).")
        return 2
    out = []
    inserted = 0
    i = 0
    while i < n:
        m = JALR.match(lines[i])
        if not m:
            out.append(lines[i]); i += 1; continue
        pc = int(m.group(2), 16)
        # Walk forward to the dynamic call statement. Intervening statements
        # are the emitted DELAY-SLOT body (es6 layout law: delay slot runs
        # first, so it precedes the folded call); insertion stays immediately
        # before the call line = post-delay-slot jump-execution ordering.
        # Structural breakage (closing brace / new function / a SECOND jalr
        # comment claiming the same call) is drift -> refuse loud.
        j = i + 1
        ok = False
        while j < n and j - i <= 12:
            if JALR.match(lines[j]) or JALR_MULTI.match(lines[j]):
                break                      # ambiguous binding -> refuse
            if CALL.match(lines[j]):
                ok = True
                break
            s = lines[j].strip()
            if s.startswith("}") or s.startswith("RECOMP_FUNC"):
                break
            j += 1
        if not ok:
            print(f"[fkJ1] REFUSE: jalr comment at line {i+1} "
                  f"(// 0x{pc:08X}) has no unambiguous LOOKUP_FUNC call "
                  "within 12 lines before structural breakage.")
            return 2
        out.extend(lines[i:j])
        out.append(f"    ctx->r31 = 0X{pc + 8:X}u; {MARK}\n")
        inserted += 1
        i = j  # call line itself appended by next iteration(s)
    if inserted == 0:
        print("[fkJ1] REFUSE: zero sites matched.")
        return 2
    post_expected = inserted
    text = "".join(out)
    if dry:
        print(f"[fkJ1] --dry: would insert {post_expected} links into {path}")
        return 0
    open(path, "w").write(text)
    chk = open(path).read().count(MARK)
    print(f"[fkJ1] applied: {chk}/{post_expected} jalr-link inserts into "
          f"{path} sha16 {pre} -> {sha(path)}")
    if chk != post_expected:
        print("[fkJ1] REFUSE: post-write count mismatch.")
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
