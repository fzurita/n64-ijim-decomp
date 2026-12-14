#!/usr/bin/env python3
"""asm_inventory.py — census of hand-written ASM bodies needing C rewrites.

Scans the vendored matching archive's asm dir
(rom_match/rom_build/asm/nonmatchings/**/*.s by default — the same tree
family the retail ELF was built from; older asm trees carrying
the stale guest_* naming generation are not used) and classifies each file:
  * NOP-STUB   — zero real instructions (pure `nop` linker placeholder; the
                 function is already matched C elsewhere). No rewrite owed.
  * REAL       — carries an instruction body. Instruction count = lines with
                 an opcode after stripping directives/comments/labels.

Output: CSV (name, path, insn_count, class) sorted by insn_count descending,
plus a summary line on stdout. Regenerate after every matching wave drops a
stub (a RETIRED row must disappear — that is the ratchet):

    python3 pc_port/tools/asm_inventory.py > pc_port/tools/asm_inventory.csv

Usage: asm_inventory.py [--asm-root DIR]
       (default rom_match/rom_build/asm relative to the repo root)
"""
import argparse
import csv
import os
import re
import sys

INSN_RE = re.compile(r"^\s*([A-Za-z][\w.]*)\b")
LABEL_RE = re.compile(r"^[A-Za-z_][\w]*:")
DIRECTIVES = (".", "#")


def count_insns(path):
    n = 0
    with open(path, errors="ignore") as f:
        for raw in f:
            line = raw.split("#", 1)[0].split("//", 1)[0].strip()
            if not line or line.startswith(DIRECTIVES):
                continue
            if LABEL_RE.match(line):
                line = line.split(":", 1)[1].strip()
                if not line:
                    continue
            m = INSN_RE.match(line)
            if m and m.group(1) != "nop":
                n += 1
    return n


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--asm-root",
                    default=os.path.join(os.path.dirname(__file__),
                                         "../../decomp/extracted/disasm"))
    ap.add_argument("--out", default=None)
    a = ap.parse_args()

    rows = []
    for dp, _dirs, files in os.walk(a.asm_root):
        for fn in files:
            if fn.endswith(".s"):
                p = os.path.join(dp, fn)
                n = count_insns(p)
                rows.append((fn[:-2], os.path.relpath(p, a.asm_root), n,
                             "REAL" if n > 0 else "NOP-STUB"))
    rows.sort(key=lambda r: -r[2])

    out = a.out and open(a.out, "w", newline="") or sys.stdout
    w = csv.writer(out)
    w.writerow(["name", "path", "insn_count", "class"])
    w.writerows(rows)
    if a.out:
        out.close()
    real = sum(1 for r in rows if r[3] == "REAL")
    print(f"asm inventory: total={len(rows)} real={real} "
          f"nop_stub={len(rows) - real} "
          f"real_insns={sum(r[2] for r in rows)}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
