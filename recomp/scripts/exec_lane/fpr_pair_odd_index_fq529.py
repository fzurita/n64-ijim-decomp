#!/usr/bin/env python3
"""[fprPairSemanticsFQ529] FR=0 odd-register 32-bit index cure.

WHY
  VR4300 runs with Status.FR = 0: the 32 FPU registers are SIXTEEN doubles,
  and an ODD register n is not storage of its own -- it is the HIGH HALF of the
  pair (n-1, n).  The pinned emitter renders a 32-bit (mtc1/lwc1/swc1) access
  of an odd register as

      ctx->f_odd[(n - 1) * 2]

  which was correct only while f_odd pointed at a SEPARATE backing array.  This
  lane binds f_odd INTO the contract fpr array (ctx.f_odd = &ctx.f0), so the
  walk is 2k -> f_k.u32l and 2k+1 -> f_k.u32h, and the emitter's form lands on
  the EVEN register's LOW half -- the wrong half of the pair.  Consequence
  (measured in docs/trigExecAutopsyMA526_impl_2026-11-27.md, class
  E_semantics): a value written by mtc1/lwc1 into an odd register was invisible
  to that pair's .d read and vice versa, poisoning __cosf/__sinf callers with
  stale-high halves.

WHAT THIS DOES
  Rewrites every odd-register site to the high-half index:

      ctx->f_odd[(n - 1) * 2]   ->   ctx->f_odd[(n - 1) * 2 + 1]

  i.e. IJIM_FODD_IDX(n) as pinned in src/exec_core/ijim_recomp_contract.h.
  Pure addressing change: it moves WHERE bits live, never what the guest
  computes.  Zero fabricated data (Rung-1 semantics repair of the host
  substrate), zero new env knobs -- compiled in directly.

SAFETY LAWS (drift => rc=2, file untouched):
  * Only the exact emitted form `f_odd[(N - 1) * 2]` (optionally already
    carrying ` + 1`) is recognised.  ANY other f_odd[ form is unexpected shape
    => REFUSE.
  * N must be ODD and in 1..31.  An even N in this form would mean the emitter
    routed an even register through the odd path => REFUSE.
  * Idempotent: a file whose sites are ALL already ` + 1` short-circuits rc=0.
  * Mixed state (some cured, some not) => REFUSE (partial transform is drift).
  * Post-write self-audit re-reads the file and re-counts: any residual uncured
    or unexpected site aborts rc=2 before the write is kept.

Usage: fpr_pair_odd_index_fq529.py <path> [<path> ...] [--dry] [--check]
  --dry    report the census, write nothing
  --check  verify-only: rc=0 iff every site is already cured (no writes at all)
"""
import os
import re
import sys

MARK_CURED = re.compile(r"f_odd\[\((\d+) - 1\) \* 2 \+ 1\]")
MARK_RAW = re.compile(r"f_odd\[\((\d+) - 1\) \* 2\]")
ANY_ODD = re.compile(r"f_odd\[")

MAX_N = 31


def census(text):
    """Return (raw_sites, cured_sites, unexpected_forms) for one file's text."""
    raw = MARK_RAW.findall(text)
    cured = MARK_CURED.findall(text)
    # every f_odd[ occurrence must be explained by exactly one of the two forms
    total = len(ANY_ODD.findall(text))
    unexpected = total - len(raw) - len(cured)
    return raw, cured, unexpected


def check_shape(raw, cured, what):
    for n_str in list(raw) + list(cured):
        n = int(n_str)
        if n % 2 == 0:
            print(f"[fq529-foddidx] REFUSE: {what}: even register n={n} in the "
                  f"odd-register emission form (emitter contract violation)",
                  file=sys.stderr)
            return False
        if not (1 <= n <= MAX_N):
            print(f"[fq529-foddidx] REFUSE: {what}: n={n} outside 1..{MAX_N}",
                  file=sys.stderr)
            return False
    return True


def process(path, dry, check_only):
    try:
        text = open(path, encoding="utf-8").read()
    except OSError as exc:
        print(f"[fq529-foddidx] REFUSE: cannot read {path}: {exc}", file=sys.stderr)
        return 2

    raw, cured, unexpected = census(text)
    if unexpected:
        print(f"[fq529-foddidx] REFUSE: {path}: {unexpected} f_odd[...] site(s) "
              f"do not match the emitted form (unexpected shape)", file=sys.stderr)
        return 2
    if not check_shape(raw, cured, path):
        return 2

    if not raw:
        print(f"[fq529-foddidx] {path}: already cured "
              f"(cured={len(cured)} raw=0) -> idempotent rc=0")
        return 0
    if cured:
        print(f"[fq529-foddidx] REFUSE: {path}: MIXED state raw={len(raw)} "
              f"cured={len(cured)} (a transform pass is all-or-nothing)",
              file=sys.stderr)
        return 2

    if check_only:
        print(f"[fq529-foddidx] CHECK FAIL: {path}: {len(raw)} uncured "
              f"odd-register site(s)", file=sys.stderr)
        return 1

    new_text = MARK_RAW.sub(lambda m: f"f_odd[({m.group(1)} - 1) * 2 + 1]", text)

    # self-audit on the produced text BEFORE touching the file
    a_raw, a_cured, a_unexpected = census(new_text)
    if a_raw or a_unexpected or len(a_cured) != len(raw):
        print(f"[fq529-foddidx] REFUSE: {path}: self-audit failed "
              f"(raw={a_raw} unexpected={a_unexpected} "
              f"cured={len(a_cured)} expected={len(raw)})", file=sys.stderr)
        return 2

    if dry:
        print(f"[fq529-foddidx] DRY: {path}: would rewrite {len(raw)} site(s) "
              f"to the high-half index")
        return 0

    with open(path, "w", encoding="utf-8") as fh:
        fh.write(new_text)

    # post-write audit: re-read from disk
    disk_raw, disk_cured, disk_unexpected = census(open(path, encoding="utf-8").read())
    if disk_raw or disk_unexpected or len(disk_cured) != len(raw):
        print(f"[fq529-foddidx] REFUSE: {path}: post-write audit failed "
              f"(raw={disk_raw} unexpected={disk_unexpected} "
              f"cured={len(disk_cured)} expected={len(raw)})", file=sys.stderr)
        return 2

    regs = sorted({int(x) for x in raw})
    print(f"[fq529-foddidx] {path}: rewritten={len(raw)} "
          f"distinct_odd_regs={regs} -> IJIM_FODD_IDX(n) = (n-1)*2+1 "
          f"(f(n-1).u32h)")
    return 0


def self_test():
    """Hermetic synthetic-corpus self-test: rewrite, idempotence, check-mode and
    every fail-closed bite.  Touches NO real corpus."""
    import shutil
    import tempfile
    tmp = tempfile.mkdtemp(prefix="fq529_selftest_")
    fails = []

    def write(name, text):
        path = os.path.join(tmp, name)
        with open(path, "w", encoding="utf-8") as fh:
            fh.write(text)
        return path

    def expect(label, rc, want, needle=None, path=None):
        ok = (rc == want)
        if needle is not None and path is not None:
            ok = ok and (needle in open(path, encoding="utf-8").read())
        print(f"  [{'PASS' if ok else 'FAIL'}] {label}: rc={rc} want={want}")
        if not ok:
            fails.append(label)

    RAW = ("ctx->f_odd[(5 - 1) * 2] = MEM_W(ctx->r5, 0X14);\n"
           "x = (ctx->f_odd[(31 - 1) * 2]);\n")
    CURED = ("ctx->f_odd[(5 - 1) * 2 + 1] = MEM_W(ctx->r5, 0X14);\n"
             "x = (ctx->f_odd[(31 - 1) * 2 + 1]);\n")

    p = write("raw.c", RAW)
    expect("rewrite raw -> cured", process(p, False, False), 0,
           needle="f_odd[(31 - 1) * 2 + 1]", path=p)
    expect("idempotent re-run", process(p, False, False), 0)
    expect("check on cured", process(p, False, True), 0)
    expect("dry-run on cured", process(p, True, False), 0)

    expect("check on raw bites", process(write("raw2.c", RAW), False, True), 1)
    expect("even n refuses",
          process(write("even.c", "ctx->f_odd[(4 - 1) * 2] = 1;\n"),
                  False, False), 2)
    expect("unexpected shape refuses",
          process(write("shape.c", "ctx->f_odd[i] = 1;\n"), False, False), 2)
    expect("mixed cured/raw refuses",
          process(write("mixed.c",
                       "ctx->f_odd[(5 - 1) * 2 + 1];\nctx->f_odd[(7 - 1) * 2];\n"),
                  False, False), 2)
    expect("out-of-range n refuses",
          process(write("big.c", "ctx->f_odd[(33 - 1) * 2];\n"),
                  False, False), 2)
    expect("empty-of-f_odd file is a no-op",
          process(write("none.c", "int x = 0;\n"), False, False), 0)
    shutil.rmtree(tmp, ignore_errors=True)
    if fails:
        print(f"[fq529-foddidx] SELF-TEST FAILED: {fails}", file=sys.stderr)
        return 1
    print(f"[fq529-foddidx] SELF-TEST PASS ({10} cases)")
    return 0


def main(argv):
    if "--self-test" in argv:
        return self_test()
    dry = "--dry" in argv
    check_only = "--check" in argv
    paths = [a for a in argv if not a.startswith("--")]
    if not paths:
        print(__doc__)
        return 1
    rc = 0
    for p in paths:
        r = process(p, dry, check_only)
        if r != 0:
            return r
        rc = max(rc, r)
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
