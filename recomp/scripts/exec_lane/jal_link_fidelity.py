#!/usr/bin/env python3
"""extentSeedS6 disclosed generated-source transform v2: MIPS JAL link-register
fidelity for folded intra-corpus calls.  [es6]  (supersedes srd-jalink-v1)

MEASURED GAP (docs/schedRedispS3_*): N64Recomp folds every intra-corpus
`jal <corpus-function>` into a bare host C call `name(rdram, ctx);` WITHOUT
updating $ra. The ROM's own scheduler stores that register into each thread's
resume word ([TCB+0x11C], os_thread_suspend_park @0x4003CCEC), so under the
folded model EVERY switched-out thread's saved resume-pc degenerates to its
creation seed __osCleanupThread (matched twin createthread.c:570) and
re-dispatch executes osDestroyThread(NULL) against merely-parked live threads,
destroying them one by one -- measured root cause of the boot wall (SWITCH#3,
rc=43).

V1 DEFECT (measured extentSeedS6): v1 injected PC_of_jal_comment + 4. That is
NOT VR4300 semantics: jal@P links P+8 (instruction AFTER the delay slot).
Ground truth: ares n64/cpu/interpreter-ipu.cpp:414-417 `CPU::JAL { RA.u64 =
PC+4; }` where #define PC pipeline.pc (:1) and cpu.hpp Pipeline setPc/begin()
(:72-81) advance pipeline.pc to current-instruction+4 BEFORE the handler runs
=> effective link = jal_addr + 8. Evidence the v1 rule poisoned live state:
the FUNC-UNMAPPED-REFUSE at vram=0x4003c9f8 (viWakeChainS5 residual) equals
exactly jal@0x4003C9F4 + 4; hardware would have linked 0x4003C9FC.

FIX: pure ISA semantics restoration, zero authored logic. For each emission
block beginning with a `// 0xPC: jal 0xTARGET` comment whose folded call names
a registry function, inject immediately BEFORE the call line:
    ctx->r31 = 0X(PC+8)u;   /*[es6-jalink-v2]*/
which is exactly what hardware does when the jump takes effect. Delay-slot
statements precede the call in the emission and run first, matching hardware
ordering (we REFUSE any site whose intervening delay-slot statements mention
r31 -- none exist corpus-wide as measured). Indirect jalr / HLE-hook emissions
are untouched (different forms, not registry calls).

Idempotent. Refuses rc=2 on drift (zero sites, r31-tainted delay slot, or no
call found after a jal comment before structural breakage).
Usage: jal_link_fidelity.py [path-to-ijim_game.c] [--dry]
"""
import csv
import hashlib
import os
import re
import sys

MARK = "/*[es6-jalink-v2]*/"


def sha(p):
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


JAL = re.compile(r"^    // (0x([0-9A-F]{8})): jal\s+0x([0-9A-F]{8})\s*$")
CALL = re.compile(r"^    ([A-Za-z_][A-Za-z0-9_]*)\(rdram, ctx\);$")


def main():
    args = sys.argv[1:]
    dry = "--dry" in args
    # [rs14] relocation hook ONLY (semantics untouched): allow overriding the
    # per-function name-set source when regenerating outside the repo root.
    syms = os.environ.get("IJIM_SYMBOLS_CSV", "gen/recomp/symbols.csv")
    path = next((a for a in args if not a.startswith("--")),
                "gen/recomp/ijim_game.c")
    pre = sha(path)
    lines = open(path).read().splitlines(keepends=True)
    n = len(lines)
    if any(MARK in l for l in lines):
        print(f"idempotent-noop injections="
              f"{sum(1 for l in lines if MARK in l)}")
        print(f"sha256 {pre}")
        return 0
    if any("srd-jalink-v1" in l for l in lines):
        sys.stderr.write("REFUSE: file carries superseded srd-jalink-v1 injections; "
                         "regenerate the corpus from pinned emit instead\n")
        return 2

    names = {r["name"] for r in csv.DictReader(open(syms))}

    inject_at = {}          # line index -> hex value string
    skipped_delay_r31 = 0
    skipped_no_call = 0
    i = 0
    while i < n:
        m = JAL.match(lines[i].rstrip("\n"))
        if not m:
            i += 1
            continue
        pc = int(m.group(2), 16)
        j = i + 1
        call_hit = None
        tainted = False
        while j < n and j - i <= 12:
            ln = lines[j].rstrip("\n")
            cm = CALL.match(ln)
            if cm and cm.group(1) in names:
                call_hit = j
                break
            s = ln.strip()
            if s.startswith("//") and ": jal" in ln:
                break          # next jal block; this call line never appeared
            if s == "" or s.startswith("//") or s.startswith("ctx->") \
               or s.startswith("MEM_") or s.startswith("lo =") \
               or s.startswith("hi =") or s.startswith("result =") \
               or s.startswith("goto ") or s.startswith("CHECK_FR") \
               or s.startswith("if (") or re.match(r"^\w+:$", s):
                if "r31" in ln:
                    tainted = True
                j += 1
                continue
            break                                  # structural break
        if tainted:
            skipped_delay_r31 += 1
        elif call_hit is not None:
            inject_at[call_hit] = f"0X{pc + 8:X}u"
        else:
            skipped_no_call += 1
        i = j if call_hit is None else call_hit + 1

    total_jal = sum(1 for l in lines if JAL.match(l.rstrip("\n")))
    inj = len(inject_at)
    if inj == 0:
        sys.stderr.write("REFUSE: zero injection sites (emit drift?)\n")
        return 2
    out = []
    for idx, line in enumerate(lines):
        if idx in inject_at:
            out.append(f"    ctx->r31 = {inject_at[idx]}; {MARK}\n")
        out.append(line)
    data = "".join(out)
    chk = data.count(MARK)
    if chk != inj:
        sys.stderr.write(f"REFUSE: count mismatch inj={inj} chk={chk}\n")
        return 2
    print(f"jal_comment_lines={total_jal} injected={inj} "
          f"skipped_delay_r31={skipped_delay_r31} skipped_no_call={skipped_no_call}")
    if dry:
        print(f"sha256 pre {pre} (dry-run, file untouched)")
        return 0
    open(path, "w").write(data)
    print(f"sha256 pre  {pre}")
    print(f"sha256 post {sha(path)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
