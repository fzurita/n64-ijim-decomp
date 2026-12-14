#!/usr/bin/env python3
"""shardSplitMG345 [mg345-split] BUILD-TIME corpus sharding splitter.

WHY THIS EXISTS (owner directive 2026-11-26): compiling gen/recomp/ijim_game.c
(109 MB / ~2.71M lines) as ONE translation unit at -O2 -g makes cc1 peak at
multi-GB RSS on this 7.9 GB host and thrashes swap. This tool splits the corpus
at TOP-LEVEL FUNCTION BOUNDARIES into exactly --shards fixed generated sources
(ijim_game_00.c .. ijim_game_<N-1>.c) that CMake compiles instead of the single
TU. The committed corpus itself stays BYTE-UNTOUCHED in git; every existing
transform/census/repro-gate reader that sees ijim_game.c as one file keeps
working bit-perfectly -- this is a BUILD-TIME-ONLY surface (src/app/CMakeLists.txt).

BOUNDARY CONVENTION (not invented): the emitter/census convention already used
by scripts/exec_lane/is24_instrument.py:31 --
    FUNC_RE = ^RECOMP_FUNC void ([A-Za-z_]\\w*)\\(uint8_t\\* rdram
Every body starts at a line matching FUNC_RE; measured on the era#26/#27 corpus
(c8a4c3e4eb5c...): preamble + 6770 such bodies, ZERO column-0 static/global/
macro definitions between them (the only other column-0 tokens are labels
L_xxx:, closing braces } or ;}, blank lines, and self-contained /* ... */
shell-refusal comment markers). The fail-closed audit below re-proves those
properties on EVERY run: if a future corpus ever grows real file-scope state,
this tool REFUSES rather than silently duplicating it per shard.

CONTENT-PRESERVING LAW: each shard's bytes == PREAMBLE + segment_i, where
PREAMBLE is the corpus's own header region (asserted to be ONLY whitespace plus
`#include "recomp.h"` / `#include "funcs.h"`) and segment_i runs from one
FUNC_RE match up to just before the next. Therefore
    input_bytes == PREAMBLE + concat(segment_0..segment_N-1)
holds byte-exactly by construction, and after writing, this tool RE-READS every
shard from disk, strips its PREAMBLE, re-concatenates in order and asserts the
sha256 equals sha256(concat(segments)) -- full byte-level reconstruction proof,
fail-closed rc!=0 with a loud tagged reason otherwise.

CONTENT-PRESERVING WRITES: an output file is rewritten ONLY when its new bytes
differ from what is already on disk (byte compare, not mtime), so ninja/make
see unchanged mtimes for untouched shards and skip their compile rules.

DETERMINISM: pure function of the input bytes + CLI args. stdlib only, no env
reads, no set/dict-order dependence, no clock. Same input => same shard bytes.

SHARDING SCHEME: contiguous occurrence ranges balanced by BYTES (cut j lands
on the body boundary nearest j*total/N cumulative size, strictly increasing).
Chosen over modulo-interleave because locality keeps edit blast-radius small:
adjacent-in-file bodies (promotion blobs, single-region cures like HM332's)
land in the SAME shard, so one localized edit dirties ONE shard object.

FAIL-CLOSED rc LADDER:
  0  SPLIT-GREEN (all audits passed, all shards verified on-disk byte-exact)
  1  AUDIT-REFUSE   corpus structure violated (file-scope state, bad boundary,
                    duplicate name, preamble carries content we cannot carry)
  2  VERIFY-REFUSE  post-write readback/reconstruction mismatch
  3  BAD-INPUT      bad arguments / missing input
"""
import argparse
import bisect
import hashlib
import os
import re
import sys

FUNC_RE = re.compile(r'^RECOMP_FUNC void ([A-Za-z_]\w*)\(uint8_t\* rdram')
LABEL_RE = re.compile(r'^L_[0-9A-Za-z_]+:\s*$')
ALLOWED_INCLUDES = {b'#include "recomp.h"', b'#include "funcs.h"'}


def die(rc, tag, *lines):
    print(f"{tag}: " + " | ".join(lines), file=sys.stderr)
    sys.exit(rc)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--in", dest="src", required=True, help="corpus C file")
    ap.add_argument("--outdir", required=True, help="shard output directory")
    ap.add_argument("--shards", type=int, default=64)
    ap.add_argument("--prefix", default="ijim_game_")
    args = ap.parse_args()

    if args.shards < 1 or "/" in args.prefix:
        die(3, "BAD-INPUT", f"--shards={args.shards} --prefix={args.prefix!r}")
    if not os.path.isfile(args.src):
        die(3, "BAD-INPUT", f"input absent/not-a-file: {args.src}")

    with open(args.src, "rb") as f:
        data = f.read()

    # ---- pass 1: locate body-start lines --------------------------------------
    pieces = data.splitlines(keepends=True)
    offs = []
    o = 0
    for ln in pieces:
        offs.append(o)
        o += len(ln)
    starts, names = [], []
    start_set = set()
    for i, ln in enumerate(pieces):
        if ln[:1] in (b" ", b"\t"):
            continue
        try:
            line_txt = ln.decode("utf-8", "strict").rstrip("\r\n")
        except UnicodeDecodeError:
            line_txt = ""
        m = FUNC_RE.match(line_txt)
        if m is not None and line_txt.startswith("RECOMP_FUNC"):
            starts.append(offs[i])
            start_set.add(offs[i])
            names.append(m.group(1))
    if not starts:
        die(1, "AUDIT-REFUSE", "no RECOMP_FUNC body-start found at all")
    if len(names) != len(set(names)):
        seen, dupes = set(), []
        for n in names:
            if n in seen and n not in dupes:
                dupes.append(n)
            seen.add(n)
        die(1, "AUDIT-REFUSE",
            f"duplicate top-level definition names would collide across shards: "
            f"{dupes[:5]}")
    if len(starts) < args.shards:
        die(1, "AUDIT-REFUSE",
            f"only {len(starts)} bodies < {args.shards} requested shards")

    preamble = data[:starts[0]]
    body_region = data[starts[0]:]

    # ---- audit A: file-scope state (preamble side) -----------------------------
    # Preamble must carry ONLY whitespace + the two contract includes. Anything
    # else (globals/macros/typedefs/statics) cannot ride safely -> refuse loud.
    seen_includes = []
    for p in preamble.splitlines():
        s = p.strip()
        if not s:
            continue
        if s.startswith(b"#include"):
            if s not in ALLOWED_INCLUDES:
                die(1, "AUDIT-REFUSE",
                    f"preamble carries an include this lane has not vetted: {s!r}")
            seen_includes.append(s)
            continue
        die(1, "AUDIT-REFUSE",
            f"preamble carries non-include content: {p[:90]!r} — a future corpus "
            f"refresh grew real file-scope state between functions; per-shard "
            f"duplication could change semantics. STOP-and-declare per directive.")
    if sorted(seen_includes) != sorted(ALLOWED_INCLUDES):
        die(1, "AUDIT-REFUSE",
            f"preamble include set {seen_includes} != expected "
            f"{sorted(ALLOWED_INCLUDES)}")

    # Segment boundary sanity: every start is true line alignment.
    for k in range(1, len(starts)):
        if data[starts[k] - 1:starts[k]] != b"\n":
            die(1, "AUDIT-REFUSE", f"segment {k} start is not line-aligned")

    # ---- audit B: column-0 token law inside the body region --------------------
    # Only known-inert col-0 tokens may appear OUTSIDE function-start lines
    # (labels, closing braces, blanks, comment text). Anything else means
    # someone added top-level code between bodies -> refuse rather than guess.
    first_recomp_line_no = data[:starts[0]].count(b"\n") + 1
    lineno = first_recomp_line_no
    in_top_comment = False
    for i, ln in enumerate(pieces):
        if offs[i] < starts[0]:
            lineno += 1
            continue
        stripped = ln.rstrip(b"\r\n")
        if in_top_comment:
            if b"*/" in stripped:
                in_top_comment = False
            lineno += 1
            continue
        if offs[i] in start_set:
            lineno += 1
            continue
        if stripped[:1] in (b"", b" ", b"\t"):
            lineno += 1
            continue
        try:
            s = stripped.decode("utf-8", "strict")
        except UnicodeDecodeError:
            die(1, "AUDIT-REFUSE", f"line {lineno}: non-UTF8 bytes at column 0")
        if LABEL_RE.match(s) or s == "}" or s == ";}" or s.startswith("//"):
            lineno += 1
            continue
        if s.startswith("/*"):
            if "*/" not in s:
                in_top_comment = True
            lineno += 1
            continue
        die(1, "AUDIT-REFUSE",
            f"line {lineno}: unexpected column-0 token outside any body: "
            f"{s[:90]!r} — file-scope state between functions; per-shard "
            f"duplication could change semantics. STOP-and-declare.")

    # ---- segmentation ------------------------------------------------------------
    bounds = list(starts) + [len(data)]
    segments = [data[bounds[i]:bounds[i + 1]] for i in range(len(starts))]
    sizes = [len(s) for s in segments]
    total = sum(sizes)
    assert preamble + b"".join(segments) == data, "internal split law broken"

    # ---- contiguous byte-balanced packing into exactly N shards ------------------
    n_seg = len(segments)
    cum_at = [0] * (n_seg + 1)
    for i, sz in enumerate(sizes):
        cum_at[i + 1] = cum_at[i] + sz
    cuts = []
    lo = 0
    for j in range(1, args.shards):
        ideal = total * j / args.shards
        c_lo = lo + 1                       # strictly increasing, non-empty prev
        c_hi = n_seg - (args.shards - j)    # leave >=1 segment per later shard
        if c_lo > c_hi:
            die(1, "AUDIT-REFUSE",
                f"packing failed at cut {j}: empty legal window "
                f"[{c_lo},{c_hi}] with {n_seg} segments")
        c = bisect.bisect_left(cum_at, ideal, c_lo, c_hi + 1)
        best, bestd = None, None
        for cand in range(max(c_lo, c - 2), min(c_hi, c + 2) + 1):
            d = abs(cum_at[cand] - ideal)
            if bestd is None or d < bestd:
                best, bestd = cand, d
        cuts.append(best)
        lo = best
    group_bounds = [0] + cuts + [n_seg]
    groups = [(group_bounds[k], group_bounds[k + 1]) for k in range(args.shards)]
    assert all(e > s for s, e in groups) and group_bounds[-1] == n_seg

    # ---- render expected shard bytes ---------------------------------------------
    os.makedirs(args.outdir, exist_ok=True)
    shard_files, wrote, kept, sizes_out = [], 0, 0, []
    for k, (s_i, e_i) in enumerate(groups):
        name = f"{args.prefix}{k:02d}.c"
        path = os.path.join(args.outdir, name)
        blob = preamble + b"".join(segments[s_i:e_i])
        sizes_out.append((name, e_i - s_i, len(blob)))
        old = None
        if os.path.isfile(path):
            with open(path, "rb") as f:
                old = f.read()
        if old != blob:                      # CONTENT-PRESERVING WRITE
            tmp = path + ".mg345.tmp"
            with open(tmp, "wb") as f:
                f.write(blob)
            os.replace(tmp, path)
            wrote += 1
        else:
            kept += 1
        shard_files.append(path)

    # ---- post-write byte-level reconstruction verification -------------------------
    joined = bytearray()
    for path in shard_files:
        with open(path, "rb") as f:
            blob = f.read()
        if not blob.startswith(preamble):
            die(2, "VERIFY-REFUSE", f"{path}: on-disk prefix != corpus preamble")
        joined += blob[len(preamble):]
    want = hashlib.sha256(body_region).hexdigest()
    got = hashlib.sha256(bytes(joined)).hexdigest()
    if want != got:
        die(2, "VERIFY-REFUSE",
            f"reconstruction mismatch: body-region sha256 want={want} got={got}")

    sm = [b for _, _, b in sizes_out]
    print(f"SPLIT-GREEN src_sha256={hashlib.sha256(data).hexdigest()} "
          f"bodies={n_seg} shards={args.shards} total_bytes={total} "
          f"wrote={wrote} kept={kept}")
    print(f"SPLIT-GREEN spread min={min(sm)} max={max(sm)} "
          f"mean={total // args.shards} ratio={max(sm)/min(sm):.3f}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
