#!/usr/bin/env python3
"""isrTailJumpS16 [tj16] disclosed generated-source transform #4:
TAIL-TRANSFER ITERATIVIZATION for cross-extent control-flow edges.

MEASURED GAP (docs/intrCadenceS15_status_2026-11-21.md + this lane's repro at
HEAD 7aeb898): the pinned emitter lowers every guest control transfer that
crosses an emitted extent boundary and lands at TAIL position as a HOST CALL
followed by `return;`:

    LOOKUP_FUNC(ctx->rN)(rdram, ctx);      // jr $rN indirect tail jump
    return;

    some_body(rdram, ctx);                 // b/j edge whose target lives in
    return;                                // another emitted extent

Hardware REPLACES the fetch stream on such transfers (PC := target; machine
stack untouched -> a guest loop stays FLAT forever). As nested C calls each
guest iteration deepens the host stack; the ROM ISR event-walk cycle
(post-event -> resume_site_4003CB44 -> b 0x4003C8D0 -> ... -> os_event_message_post
jr $s2) exhausted it: rc=139 at ~tick 9843 with 261,904 cycles (gdb receipts in
the ic15 status doc). Raw-ROM adjudication (scripts/exec_lane/mipsdump_tj16.py):
jal@0x4003CB3C links 0x4003CB44 (=+8 law) and word 0x1000FF61 @0x4003CB48 is a
true backward branch to 0x4003C8D0 — the LINK VALUE IS CORRECT HARDWARE STATE;
only the host execution model was wrong.

FIX (mechanism: src/exec_core/ijim_exec_tramp.c): rewrite exactly those two
tail-position forms to
    IJIM_TAIL_EDGE(ctx->rN); /*[tj16-tailxfer jr ...]*/
    IJIM_TAIL_EDGE_PC(0x...u); /*[tj16-tailxfer edge NAME]*/
which hand the successor PC to the active trampoline driver instead of nesting
a host frame. Genuine JAL sites are UNTOUCHED: their emission always resumes
via `goto after_N;` (continuation exists), and any site preceded by an
[es6-jalink-v2] r31 write is refused-by-construction from matching anyway.

SAFETY LAWS enforced here (drift => rc=2, file untouched):
  * A match requires the call statement's NEXT executable line (comments and
    blanks skipped) to be EXACTLY `return;`.
  * Pattern B callee names must exist in symbols.csv (name -> vram); unknown
    names are counted as PASSES (left as ordinary calls, e.g. HLE stubs).
  * Idempotent: presence of [tj16-tailxfer] short-circuits to rc=0.
Usage: tail_transfer_tj16.py <path-to-ijim_game.c> [--dry]
Env:   IJIM_SYMBOLS_CSV=<symbols.csv> (default: alongside the input file)
"""
import csv
import os
import re
import sys

MARK = "[tj16-tailxfer]"

CALL_IND = re.compile(r"^(\s*)LOOKUP_FUNC\((ctx->r\d+)\)\(rdram, ctx\);\s*$")
CALL_DIR = re.compile(r"^(\s*)([A-Za-z_][A-Za-z0-9_]*)\(rdram, ctx\);\s*$")
RET      = re.compile(r"^\s*return;\s*$")
COMMENT  = re.compile(r"^\s*(//.*)?$")


def load_names(csv_path):
    m = {}
    with open(csv_path, newline="") as f:
        for row in csv.reader(f):
            if len(row) >= 2 and not row[0].startswith("#"):
                try:
                    v = int(row[1], 16)
                except ValueError:
                    continue
                m[row[0]] = v
    return m


def next_exec(lines, i):
    j = i + 1
    while j < len(lines) and COMMENT.match(lines[j]):
        j += 1
    return j


def main():
    args = [a for a in sys.argv[1:] if a != "--dry"]
    dry = "--dry" in sys.argv[1:]
    if not args:
        print(__doc__)
        return 2
    path = args[0]
    with open(path, "r") as f:
        lines = f.read().split("\n")
    if any(MARK in l for l in lines):
        print("tail_transfer_tj16: ALREADY TRANSFORMED (%d marker sites) — no-op"
              % sum(MARK in l for l in lines))
        return 0
    sym_csv = os.environ.get("IJIM_SYMBOLS_CSV") or \
        os.path.join(os.path.dirname(os.path.abspath(path)), "symbols.csv")
    names = load_names(sym_csv)

    out = []
    i = 0
    n_jr = n_edge = 0
    passes = []
    while i < len(lines):
        line = lines[i]
        m = CALL_IND.match(line)
        kind = None
        payload = None
        if m:
            kind, payload = "jr", m.group(2)
        else:
            m2 = CALL_DIR.match(line)
            if m2 and m2.group(2) in names:
                # refuse sites whose preceding executable line is an injected
                # JAL link write: those are genuine calls regardless of shape.
                k = i - 1
                while k >= 0 and COMMENT.match(lines[k]):
                    k -= 1
                if k >= 0 and "[es6-jalink-v2]" in lines[k]:
                    kind = None
                else:
                    kind, payload = "edge", (m2.group(2), names[m2.group(2)])
        if kind:
            nxt = next_exec(lines, i)
            if nxt < len(lines) and RET.match(lines[nxt]):
                indent = re.match(r"^(\s*)", line).group(1)
                if kind == "jr":
                    out.append("%sIJIM_TAIL_EDGE(%s); /*%s jr via reg*/"
                               % (indent, payload, MARK))
                    n_jr += 1
                else:
                    nm, vram = payload
                    out.append("%sIJIM_TAIL_EDGE_PC(0X%Xu); /*%s edge -> %s*/"
                               % (indent, vram, MARK, nm))
                    n_edge += 1
                i = nxt + 1
                continue
            passes.append((i + 1, line.strip()))
        out.append(line)
        i += 1

    print("tail_transfer_tj16: sites jr=%d static-edge=%d passed-through=%d"
          % (n_jr, n_edge, len(passes)))
    for ln, txt in passes[:8]:
        print("  PASS line %d: %s" % (ln, txt))
    if n_jr + n_edge == 0:
        print("DRIFT: zero tail-transfer sites found — refusing", file=sys.stderr)
        return 2
    if not dry:
        with open(path, "w") as f:
            f.write("\n".join(out))
    return 0


sys.exit(main())
