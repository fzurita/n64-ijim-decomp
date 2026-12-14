#!/usr/bin/env python3
"""winCrash47b disclosed generated-source transform [bk47b-ballink-v1]:
MIPS REGIMM branch-and-link (BLTZAL/BGEZAL) link-register fidelity for
folded bal emissions.

MEASURED GAP (winCrash47b, successor to winCrash47): the pinned emitter
folds `bgezal $zero, packer` / `bltzal $zero, variant` into a conditional
host-C call that NEVER writes $ra. VR4300/Ares ground truth
(ares/n64/cpu/interpreter-ipu.cpp CPU::BGEZAL/BLTZAL, read-only reference):
both forms assign RA unconditionally (effective guest VA = bal_pc + 8,
pipeline.pc already advanced past the branch word, cpu.hpp Pipeline) —
BLTZAL sets RA before the branch decision, BGEZAL after it; NEITHER is
conditional on the branch being taken. The GSM codec exploits exactly
this: `bltzal $zero, 0x410B491C` is never taken, but links
$ra := 0x410B478C, and the next instruction computes
$t3 := $ra + 0x190 = 0x410B491C (the packer sra-variant entry).
Arithmetic census over all 6 corpus bltzal sites closes 6/6:
pc+8+offset == branch target (491C/4934/4944/495C variants and the
449C/4558 coefficient-table bases). Without the link, $t3 poisoned to
stale-$ra+offset (0x410B3238 gsm_decode interior), the packer jalr $t3
ran the full gsm_decode tail per callback, and boot died
MEM-TRANSLATE-REFUSE @0x410B327C (tick 3592608981, boot_leg2 of
winCrash47) with a3=7 garbage. Same omission class as es6-jalink-v2
(jal) and fkFK302-jalrlink-v1 (jalr); the bal family was the untouched
remaining member (census: 14 sites corpus-wide, all $zero, all GSM).

FIX: pure ISA semantics restoration, zero authored logic. For each
emission site whose word comment is `// 0xPC: bgezal|bltzal $zero, L`
followed by the emitter's conditional-call shape, inject
    ctx->r31 = 0X(PC+8)u;   /*[bk47b-ballink-v1]*/
at BOTH hardware-live points: immediately before the taken-path call
(after delay-slot statements, jump-execution ordering — same placement
law as es6/fk302) and immediately before the fallthrough `after_N:`
label (after the fallthrough delay-slot copy). The link is
unconditional, so both paths carry it; the dead path's copy never
executes. Refuses rc=2 on drift: zero sites, a non-$zero bal register
form (link semantics for other forms must be extended explicitly,
never guessed), a delay slot mentioning r31, or missing call/label
shape. Idempotent (MARK-present no-op).
Usage: bal_link_47b.py [path-to-ijim_game.c] [--dry]
"""
import hashlib
import re
import sys

MARK = "/*[bk47b-ballink-v1]*/"
BAL_ZERO = re.compile(
    r"^    // (0x([0-9A-F]{8})): (?:bgezal|bltzal)\s+\$zero, \S+\s*$")
BAL_ANY = re.compile(
    r"^    // 0x[0-9A-F]{8}: (?:bgezal|bltzal)\s+\$([a-z][a-z0-9]*),")
CALL = re.compile(r"^    [A-Za-z_][A-Za-z0-9_]*\(rdram, ctx\);$")
LABEL = re.compile(r"^    (after_\d+):\s*$")
GOTO = re.compile(r"^\s+goto (after_\d+);\s*$")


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
    if any(MARK in l for l in lines):
        print(f"[bk47b] already applied ({MARK} present) — idempotent NO-OP")
        return 0
    # Refuse any non-$zero bal form corpus-wide (never guess semantics).
    bad = [m.group(1) for l in lines for m in [BAL_ANY.match(l)]
           if m and m.group(1) != "zero"]
    if bad:
        print(f"[bk47b] REFUSE: {len(bad)} non-$zero bal site(s) {bad[:4]}; "
              "extend this pass explicitly before applying.")
        return 2
    insert_at = {}   # line index -> assignment text (before that line)
    sites = 0
    i = 0
    n = len(lines)
    while i < n:
        m = BAL_ZERO.match(lines[i].rstrip("\n"))
        if not m:
            i += 1
            continue
        pc = int(m.group(2), 16)
        assign = f"    ctx->r31 = 0X{pc + 8:X}u; {MARK}\n"
        # Scan the emitter shape: if-block with call+goto, closing brace,
        # fallthrough delay copy, then the after_N: label.
        call_idx = None
        goto_name = None
        label_idx = None
        label_name = None
        tainted = False
        j = i + 1
        while j < n and j - i <= 30:
            ln = lines[j].rstrip("\n")
            if call_idx is None and CALL.match(ln):
                call_idx = j
            gm = GOTO.match(ln)
            if gm:
                goto_name = gm.group(1)
            lm = LABEL.match(ln)
            if lm:
                label_idx = j
                label_name = lm.group(1)
                break
            if "r31" in ln and MARK not in ln:
                # delay-slot (or other intervening) statement touches r31:
                # placement law would be ambiguous -> refuse loud.
                tainted = True
            if ln.startswith("RECOMP_FUNC"):
                break
            j += 1
        if tainted:
            print(f"[bk47b] REFUSE: r31-tainted delay/intervening statement "
                  f"at bal site // 0x{pc:08X} (line {i+1}).")
            return 2
        if call_idx is None or label_idx is None or goto_name is None \
                or goto_name != label_name:
            print(f"[bk47b] REFUSE: bal site // 0x{pc:08X} (line {i+1}) "
                  "lacks unambiguous call/goto/label shape "
                  f"(call={call_idx} goto={goto_name} label={label_name}).")
            return 2
        insert_at.setdefault(call_idx, assign)
        insert_at.setdefault(label_idx, assign)
        sites += 1
        i = label_idx + 1
    if sites == 0:
        print("[bk47b] REFUSE: zero bal sites matched.")
        return 2
    out = []
    for idx, line in enumerate(lines):
        if idx in insert_at:
            out.append(insert_at[idx])
        out.append(line)
    text = "".join(out)
    expected = len(insert_at)
    if dry:
        print(f"[bk47b] --dry: would insert {expected} links "
              f"({sites} sites) into {path}")
        return 0
    open(path, "w").write(text)
    chk = open(path).read().count(MARK)
    print(f"[bk47b] applied: {chk}/{expected} bal-link inserts "
          f"({sites} sites) into {path} sha16 {pre} -> {sha(path)}")
    if chk != expected:
        print("[bk47b] REFUSE: post-write count mismatch.")
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
