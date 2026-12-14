#!/usr/bin/env python3
"""fullRomExecS1: neutralize emitter artifacts of the form `0 = EXPR;`.

The pinned fork decodes instructions whose rt=$zero (encountered inside data
blobs that the symtab mis-symbols as islands; predecessor disclosure file
scripts/v2recomp_lane full_syntax_errs.txt class) and prints the write target
as the literal constant `0`, which is not valid C. MIPS semantics: a GPR write
to $zero DISCARDS the value. We rewrite each such statement to
`(void)(EXPR);`: the expression keeps every evaluation side-effect it had as
an emitted store (MEM_* reads included), and only the impossible register
assignment disappears. Lines whose RHS contains a CALL into ijim_exec_st*/SD/
store helpers would be a semantic question; we REFUSE (exit 2) if any RHS
contains a store-shaped call instead of silently transforming it.
Idempotent. Usage: zero_store_normalizer.py <ijim_game.c>
"""
import sys, re

path = sys.argv[1]
src = open(path).read()

pat = re.compile(r"^(\s*)0 = (.*?);\s*$", re.M)
hits = pat.findall(src)
bad = [h for h in hits if re.search(r"ijim_exec_st32|\bSD\(|do_sw|do_sd", h[1])]
if bad:
    print(f"REFUSE: {len(bad)} zero-target statements contain store-shaped calls", file=sys.stderr)
    for b in bad[:5]: print(" ", b[1][:120], file=sys.stderr)
    sys.exit(2)

out = pat.sub(lambda m: f"{m.group(1)}(void)({m.group(2)}); /* ijim_v2: $zero discard kept faithful */", src)
open(path, "w").write(out)
print(f"OK zero_store_sites={len(hits)}")
