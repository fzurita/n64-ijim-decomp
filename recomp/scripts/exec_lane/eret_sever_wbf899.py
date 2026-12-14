#!/usr/bin/env python3
"""[wbf899-eretsever] ERET architectural-branch severance materializer.

DEFECT CLASS (ckptQuiescenceBisect, measured 2026-12-11): the OS interrupt
restore island main_island_40000a60 contains TWO `eret` words in its linear
emitted layout: Entry-A eret @0x40000AC4 (prologue-entry restore epilogue)
and the ACC..ADC mini-epilogue eret @0x40000AD8, which belongs EXCLUSIVELY
to Entry B (beqz@0x40000A50 handoff via static_1_40000ACC -> resume_target
prologue goto L_40000ACC). ERET is an architectural branch to CP0.EPC, not
a C call: when recomp_cp0_eret hook #1 returns normally (green sink path),
the host slides linearly into the ACC block and re-executes eret #2 against
the already-consumed Status carrier (IE-squash: FF01->FF00), starving every
subsequent interrupt delivery. On ck5g.ck resume this fired at the first
AF2E8 (0x800AF2E8) lap through the island (tick 5002131528, charged block
0x40000ACC n=5 present in new-corpus PC stream, absent master) and the leg
presented exactly one further VI frame before rc=51 VI-quiescence
(running_tcb=0x8020D768, ctrl 0x3246, fb 0x588320).

RULE (fail-closed, ELF-word gated): in body main_island_40000a60, the site
comment `// 0x40000AC4: eret` + `recomp_cp0_eret(ctx);` (hook #1, NOT the
ACC-block hook #2) must be followed by the severance mark + `return;`
before the `// 0x40000AC8: nop` line. ELF word @0x40000AC4 must decode as
eret (0x42000018) and @0x40000AD8 as eret, verified against PT_LOAD.
--apply inserts mark+return (idempotent: already-severed site = NO-OP,
counted). --check recomputes the census: GREEN iff severed-count ==
--expect (default 1) and no unsevered site remains; RED otherwise.
Pure insertion, zero instruction-comment lines, zero charge calls: the
ax237 census invariant is untouched. Entry-B reachability is unchanged
(prologue goto L_40000ACC enters upstream of the severed span).
Seat: after bbn875 in regen_pipeline.sh (final corpus text).
"""
import argparse, re, struct, sys

MARK = "[wbf899C1]"
ERET_WORD = 0x42000018
SITE_RE = re.compile(
    r"(?m)^(\s*// 0x40000AC4: eret\s*\n\s*recomp_cp0_eret\(ctx\);\n)"
    r"(\s*/\* \[wbf899C1\] ERET IS AN ARCHITECTURAL BRANCH[^\n]*\n\s*return;\n)?"
    r"(\s*// 0x40000AC8: nop\s*\n)")
SEVER = ("    /* [wbf899C1] ERET IS AN ARCHITECTURAL BRANCH, NOT A C CALL: sever "
         "Entry-A fallthrough into the ACC..ADC mini-epilogue (Entry-B-only via "
         "prologue goto L_40000ACC). Without this the host slides past eret#1 and "
         "re-executes eret#2 @0x40000AD8 against the consumed Status carrier "
         "(IE-squash) -- ckptQuiescenceBisect A/B proven. */\n"
         "    return;\n")


def elf_word(path, va):
    b = open(path, "rb").read()
    if b[:4] != b"\x7fELF" or b[4] != 1:
        sys.exit(f"REFUSE {MARK}: guest image not ELFCLASS32: {path}")
    e = ">" if b[5] == 2 else "<"
    fmt = e + "HHIIIIIHHHHHHI"
    fields = struct.unpack_from(fmt, b, 16)
    phoff, phentsize, phnum = fields[4], fields[8], fields[9]
    for i in range(phnum):
        off = phoff + i * phentsize
        p_type, p_offset, p_vaddr, _p, p_filesz, _m, _f, _a = \
            struct.unpack_from(e + "IIIIIIII", b, off)
        if p_type == 1 and p_vaddr <= va < p_vaddr + p_filesz:
            o = p_offset + (va - p_vaddr)
            return struct.unpack_from(e + "I", b, o)[0]
    sys.exit(f"REFUSE {MARK}: VA 0x{va:08X} not in any PT_LOAD of {path}")


def census(text):
    sites = list(SITE_RE.finditer(text))
    severed = [m for m in sites if m.group(2)]
    return sites, severed


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("game_c")
    ap.add_argument("--elf", required=True)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--expect", type=int, default=1)
    a = ap.parse_args()
    if a.apply == a.check:
        sys.exit(f"REFUSE {MARK}: pass exactly one of --apply/--check")
    for va in (0x40000AC4, 0x40000AD8):
        w = elf_word(a.elf, va)
        if w != ERET_WORD:
            sys.exit(f"REFUSE {MARK}: word@0x{va:08X}=0x{w:08X} != eret 0x{ERET_WORD:08X}")
    text = open(a.game_c).read()
    if MARK in text and "main_island_40000a60" not in text:
        sys.exit(f"REFUSE {MARK}: mark present but island body absent (corrupt text)")
    sites, severed = census(text)
    if len(sites) != 1:
        sys.exit(f"REFUSE {MARK}: eret#1 site count={len(sites)} (expect exactly 1 in main_island_40000a60)")
    if a.check:
        if len(severed) == a.expect and len(sites) == len(severed):
            print(f"{MARK} CHECK GREEN severed={len(severed)} sites={len(sites)}")
            return
        print(f"{MARK} CHECK RED severed={len(severed)} sites={len(sites)} expect={a.expect}")
        sys.exit(1)
    # --apply
    if severed:
        print(f"{MARK} APPLY NO-OP already severed (idempotent)")
        return
    m = sites[0]
    text = text[:m.start()] + m.group(1) + SEVER + m.group(3) + text[m.end():]
    open(a.game_c, "w").write(text)
    sites2, severed2 = census(open(a.game_c).read())
    if len(severed2) != 1:
        sys.exit(f"REFUSE {MARK}: post-apply census severed={len(severed2)}")
    print(f"{MARK} APPLY inserted severance after eret @0x40000AC4 (1 site)")


if __name__ == "__main__":
    main()
