#!/usr/bin/env python3
"""[singleWriteOddFamilySO533] FR-dependent 32-bit FPR view cure (transform #12).

WHY
  Transform #11 (fpr_pair_odd_index_fq529.py) routed every odd-register
  32-bit access to the FR=0 pair-high-half cell:

      ctx->f_odd[(n - 1) * 2 + 1]   ==   f(n-1).u32h

  That is the correct cell ONLY while Status.FR == 0.  The ROM toggles FR
  itself: five FPU-heavy bodies (math_scalar_util_3/4/5, mtx_inverse_3x3,
  guest_raw4_8102237c) open with

      mfc0 $at,Status ; lui $t0,0x400 ; or $at,$at,$t0 ; mtc0 $at,Status

  (0x04000000 = SR bit 26 = FR) and close with `nor/and/mtc0`, running their
  entire body in FR=1 FULL mode -- 32 INDEPENDENT 64-bit registers, no pair.
  Under FR=1 the 32-bit view of odd n is the register's OWN low half
  (ares fgr_t<u32>: `floatingPointMode ? f.r[n].s32 : ...`), so #11's
  form leaves `lwc1 $f1` writing f0.u32h while `mul.s $f25,$f1,$f12` reads
  `ctx->f1.fl` == f1.u32l: the loaded value never reaches its consumer, and
  it silently clobbers an unrelated even register's high half.  The reverse
  direction is broken the same way (`div.s $f3` writes f3.u32l, `swc1 $f3`
  read f2.u32h) -- the residual FQ529 §7 disclosed.

WHAT THIS DOES
  Replaces the baked FR=0 index with a dispatch on the runtime FR bit:

      ctx->f_odd[(n - 1) * 2 + 1]   ->   IJIM_F32_VIEW(ctx, n)

  with, in src/exec_core/ijim_recomp_contract.h:

      IJIM_F32_VIEW(ctx,n) = ctx->mips3_float_mode ? ctx->f{n}.u32l
                                                   : ctx->f_odd[IJIM_FODD_IDX(n)]

  FR=0 keeps FQ529's pair-high-half law byte-for-byte (the MA526-proven
  __cosf/__sinf region is UNCHANGED); FR=1 uses the register's own low half,
  which connects both the load->arithmetic chain and the
  single-write->store chain.  Pure addressing: it moves WHERE bits live, never
  what the guest computes.  Zero authored data, zero env knobs.

SAFETY LAWS (drift => rc=2, file untouched)
  * Only the exact #11-cured form `f_odd[(N - 1) * 2 + 1]` is recognised.
    ANY other `f_odd[` shape => REFUSE.
  * N must be ODD and in 1..31; an even N here means the emitter routed an
    even register through the odd path => REFUSE.
  * Mixed state (some converted, some not) => REFUSE (all-or-nothing).
  * Idempotent: a file with zero remaining #11-form sites and only
    IJIM_F32_VIEW forms short-circuits rc=0.
  * Post-write self-audit re-parses the produced text; any residual, any
    count mismatch, aborts rc=2 before the write is kept.
  * --expect N refuses unless the site count is exactly N (pin for ceremonies).

Usage: odd32_fr_view_so533.py <path> [<path> ...] [--dry] [--check] [--expect N]
  --dry    report the census, write nothing
  --check  verify-only: rc=0 iff every site is already converted
"""
import os
import re
import sys

MARK_DONE = re.compile(r"IJIM_F32_VIEW\(\s*ctx\s*,\s*(\d+)\s*\)")
# the FULL emitted reference, `ctx->` prefix included: replacing only the
# bracketed index would leave `ctx->IJIM_F32_VIEW(ctx, n)` behind, which is
# why the prefix is part of the matched form.
MARK_FQ = re.compile(r"ctx->f_odd\[\((\d+) - 1\) \* 2 \+ 1\]")
ANY_FODD = re.compile(r"f_odd\[")
MAX_N = 31


def census(text):
    done = MARK_DONE.findall(text)
    fq = MARK_FQ.findall(text)
    # every f_odd[ occurrence must be explained by exactly one recognised form;
    # after this transform the only f_odd[ left is the one INSIDE the macro
    # definition, which lives in the contract header, not in the corpus.
    unexpected = len(ANY_FODD.findall(text)) - len(fq)
    return fq, done, unexpected


def check_shape(sites, what):
    for s in sites:
        n = int(s)
        if n % 2 == 0:
            print(f"[so533-odd32fr] REFUSE: {what}: even register n={n} in the "
                  f"odd-register emission form (emitter contract violation)",
                  file=sys.stderr)
            return False
        if not (1 <= n <= MAX_N):
            print(f"[so533-odd32fr] REFUSE: {what}: n={n} outside 1..{MAX_N}",
                  file=sys.stderr)
            return False
    return True


def process(path, dry, check_only, expect):
    try:
        text = open(path, encoding="utf-8").read()
    except OSError as exc:
        print(f"[so533-odd32fr] REFUSE: cannot read {path}: {exc}", file=sys.stderr)
        return 2

    fq, done, unexpected = census(text)
    if unexpected:
        print(f"[so533-odd32fr] REFUSE: {path}: {unexpected} f_odd[...] site(s) "
              f"do not match the transform-#11 form (unexpected shape)",
              file=sys.stderr)
        return 2
    if not check_shape(fq + done, path):
        return 2

    if expect is not None and len(fq) + len(done) != expect:
        print(f"[so533-odd32fr] REFUSE: {path}: site count "
              f"{len(fq) + len(done)} != expected {expect}", file=sys.stderr)
        return 2

    if not fq:
        print(f"[so533-odd32fr] {path}: already converted "
              f"(done={len(done)} pending=0) -> idempotent rc=0")
        return 0
    if done:
        print(f"[so533-odd32fr] REFUSE: {path}: MIXED state pending={len(fq)} "
              f"done={len(done)} (a transform pass is all-or-nothing)",
              file=sys.stderr)
        return 2

    if check_only:
        print(f"[so533-odd32fr] CHECK FAIL: {path}: {len(fq)} unconverted "
              f"odd-register 32-bit site(s)", file=sys.stderr)
        return 1

    new_text = MARK_FQ.sub(lambda m: f"IJIM_F32_VIEW(ctx, {m.group(1)})", text)

    a_fq, a_done, a_unexpected = census(new_text)
    if a_fq or a_unexpected or len(a_done) != len(fq):
        print(f"[so533-odd32fr] REFUSE: {path}: self-audit failed "
              f"(pending={a_fq} unexpected={a_unexpected} "
              f"done={len(a_done)} expected={len(fq)})", file=sys.stderr)
        return 2

    if dry:
        print(f"[so533-odd32fr] DRY: {path}: would convert {len(fq)} site(s) "
              f"(registers: {sorted(set(int(x) for x in fq))})")
        return 0

    with open(path, "w", encoding="utf-8") as fh:
        fh.write(new_text)
    print(f"[so533-odd32fr] {path}: converted {len(fq)} odd-register 32-bit "
          f"site(s) to IJIM_F32_VIEW; residual #11-form sites = 0")
    return 0


def self_test():
    """In-process proof of the recognition/rewrite/refusal classes (ctest hook)."""
    import tempfile
    ok = True

    def expect(label, want_rc, path, **kw):
        got = process(path, dry=kw.get("dry", False),
                     check_only=kw.get("check_only", False),
                     expect=kw.get("expect", None))
        if got != want_rc:
            print(f"[so533-odd32fr] SELFTEST FAIL: {label}: rc={got} want {want_rc}",
                  file=sys.stderr)
            return False
        print(f"[so533-odd32fr] selftest ok: {label} (rc={got})")
        return ok

    with tempfile.TemporaryDirectory(prefix="so533-selftest-") as d:
        # 1. happy path: two cured-#11 sites convert to the dispatch macro
        p = os.path.join(d, "corpus_ok.c")
        with open(p, "w") as fh:
            fh.write("    ctx->f_odd[(1 - 1) * 2 + 1] = MEM_W(ctx->r4, 0X4);\n"
                    "    ijim_exec_st32((ctx->r6) + (0X4), "
                    "(ctx->f_odd[(25 - 1) * 2 + 1]));\n")
        ok &= expect("convert", 0, p, expect=2)
        txt = open(p).read()
        if "ctx->f_odd[" in txt or "IJIM_F32_VIEW(ctx, 1)" not in txt \
                or "IJIM_F32_VIEW(ctx, 25)" not in txt:
            print("[so533-odd32fr] SELFTEST FAIL: rewrite left residue or "
                  "kept the ctx-> prefix", file=sys.stderr)
            ok = False
        else:
            print("[so533-odd32fr] selftest ok: no residue, no stray ctx->")

        # 2. idempotence: re-running is a no-op
        ok &= expect("idempotent", 0, p)
        ok &= expect("check-after-convert", 0, p, check_only=True)

        # 3. uncured #11-raw form (no ` + 1`) is NOT this transform's input
        p = os.path.join(d, "corpus_raw.c")
        with open(p, "w") as fh:
            fh.write("    ctx->f_odd[(3 - 1) * 2] = 1;\n")
        ok &= expect("unexpected-shape-raw-index", 2, p)

        # 4. even register in the odd form => emitter contract violation
        p = os.path.join(d, "corpus_even.c")
        with open(p, "w") as fh:
            fh.write("    ctx->f_odd[(4 - 1) * 2 + 1] = 1;\n")
        ok &= expect("even-register-refusal", 2, p)

        # 5. out-of-range register
        p = os.path.join(d, "corpus_range.c")
        with open(p, "w") as fh:
            fh.write("    ctx->f_odd[(33 - 1) * 2 + 1] = 1;\n")
        ok &= expect("range-refusal", 2, p)

        # 6. mixed converted/pending state => all-or-nothing refusal
        p = os.path.join(d, "corpus_mixed.c")
        with open(p, "w") as fh:
            fh.write("    IJIM_F32_VIEW(ctx, 3) = 1;\n"
                    "    ctx->f_odd[(5 - 1) * 2 + 1] = 2;\n")
        ok &= expect("mixed-state-refusal", 2, p)

        # 7. census-count pin mismatch
        p = os.path.join(d, "corpus_count.c")
        with open(p, "w") as fh:
            fh.write("    ctx->f_odd[(7 - 1) * 2 + 1] = 1;\n")
        ok &= expect("count-pin-refusal", 2, p, expect=99)

    print("[so533-odd32fr] SELFTEST " + ("PASS" if ok else "FAIL"))
    return 0 if ok else 1


def main(argv):
    if "--self-test" in argv:
        return self_test()
    dry = "--dry" in argv
    check_only = "--check" in argv
    expect = None
    paths = []
    it = iter(range(1, len(argv)))
    i = 1
    while i < len(argv):
        a = argv[i]
        if a == "--expect":
            if i + 1 >= len(argv):
                print("[so533-odd32fr] REFUSE: --expect requires a count",
                      file=sys.stderr)
                return 2
            expect = int(argv[i + 1])
            i += 2
            continue
        if a.startswith("--expect="):
            expect = int(a.split("=", 1)[1])
            i += 1
            continue
        if a in ("--dry", "--check"):
            i += 1
            continue
        paths.append(a)
        i += 1
    if not paths:
        print(__doc__, file=sys.stderr)
        return 2
    rc = 0
    for p in paths:
        r = process(p, dry, check_only, expect)
        if r != 0:
            return r
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv))
