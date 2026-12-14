#!/usr/bin/env python3
"""normalize_zero_dest.py — OUR-SIDE normalization pass over generated text
(gap G8; orchestrator governance item 39: "fix upstream's four $0-destination
sites as an OUR-SIDE normalization pass over generated text, not another fork
edit").

The pinned N64Recomp fork, when a routed hook (e.g. cop0_reg_read) writes to
$0, emits the literal destination `0 = cop0_reg_read(...)` / `0 = ctx->rN ^ ...`
(4 sites in out-ELF-forked/ijim_game.c: lines 86876, 331200, 331781, 331204 —
hooks_spec meta zero_dest_assignment_sites). `0 = x;` is not valid C.

Semantics: a MIPS write to $0 is DISCARDED by hardware. The faithful transform
is to preserve the RHS evaluation (side effects must keep happening — the RHS
may call hooks / touch memory exactly as the guest instruction did) while
dropping the store. We keep the line-for-line correspondence and convert the
assignment into a void cast:

    0 = cop0_reg_read(ctx, 10);        ->  (void)(cop0_reg_read(ctx, 10));
    0 = ctx->r28 ^ 0X0;                ->  (void)((ctx->r28 ^ 0X0));

The pass is LINE-LENGTH-NEUTRAL (identical line count) so provenance line
ranges from the pinned artifact stay valid after normalization.

Modes:
  normalize <in> <out>       transform a file
  selftest <in>              assert the exact measured census: exactly 4
                             sites at the pinned line numbers, output has 0
                             `0 = ` destinations, line counts equal
"""
import re
import sys

SITE_RE = re.compile(r"^(\s*)0\s*=\s*(.*;)\s*$")
PINNED_SITES = [86876, 331200, 331204, 331781]


def normalize_lines(lines):
    """Return (out_lines, [one-based line numbers transformed])."""
    out, hits = [], []
    for i, line in enumerate(lines, 1):
        m = SITE_RE.match(line.rstrip("\n"))
        if m:
            indent, rhs = m.group(1), m.group(2)
            assert rhs.endswith(";"), rhs
            expr = rhs[:-1].strip()
            nl = "\n" if line.endswith("\n") else ""
            out.append(f"{indent}(void)({expr});{nl}")
            hits.append(i)
        else:
            out.append(line)
    return out, hits


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2
    mode, src = argv[1], argv[2]

    with open(src) as f:
        lines = f.readlines()
    out, hits = normalize_lines(lines)

    if mode == "normalize":
        if len(argv) != 4:
            print("normalize needs <in> <out>")
            return 2
        with open(argv[3], "w") as f:
            f.writelines(out)
        print(f"normalized {len(hits)} zero-destination sites: {hits}")
        return 0

    if mode == "selftest":
        ok = True
        if hits != PINNED_SITES:
            print(f"SELFTEST FAIL: sites {hits} != pinned {PINNED_SITES}")
            ok = False
        residual = [i for i, l in enumerate(out, 1) if SITE_RE.match(l.rstrip("\n"))]
        if residual:
            print(f"SELFTEST FAIL: residual zero-dest lines {residual}")
            ok = False
        if len(out) != len(lines):
            print("SELFTEST FAIL: line count changed")
            ok = False
        # RHS evaluation must be preserved verbatim inside the void cast:
        for ln in PINNED_SITES:
            m = SITE_RE.match(lines[ln - 1].rstrip("\n"))
            expr = m.group(2)[:-1].strip()
            if f"(void)({expr});" not in out[ln - 1]:
                print(f"SELFTEST FAIL: line {ln} lost RHS {expr!r}")
                ok = False
        print("SELFTEST PASS: exactly 4 $0-dest sites neutralized (G8), "
              "line-for-line, RHS-preserving" if ok else "SELFTEST FAILED")
        return 0 if ok else 1

    print(f"unknown mode {mode}")
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv))
