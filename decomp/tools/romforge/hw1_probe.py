#!/usr/bin/env python3
"""hw1_probe — HOLDOUTSWAT1 hypothesis-test harness (committed BEFORE first sweep).

Target: the 86 DEFLATE holdout members (1,606,316 B, 4.79% of image) whose
header class cm=8/wbits=15/fdict=0/flevel=3 is identical to the reproducible
664 yet exhaust the 405-combo whole-buffer python-zlib grid
(docs/romforgev2a_impl_2026-10-25.md F1).

Instruments (hypothesis ladder, cheap-first):

  H1  FLUSH-PARTITIONED COMPRESSION.  Z_SYNC/PARTIAL/FULL flushes always
      emit the 5-byte marker 00 00 ff ff — a whole-fleet marker scan kills
      or keeps them instantly.  The marker-free surviving species is
      Z_TREES-style block splitting: chunked compressobj with
      co.compress(chunk); co.flush(Z_TREES) at periodic boundaries,
      Z_FINISH at EOF.  Swept over chunk sizes x levels x strategies.

  H2  SOURCE-NE-ISSUE.  Logically constrained: the retail stream inflates
      to EXACTLY the declared raw (asserted fleet-wide), so any recompress
      of a *variant* source (trailing-zero-stripped, padded-to-declared)
      can only match if variant == raw.  Tested anyway as exhibits.

  H3  LEGACY-LIB QUIRKS.  Emulated as (level, memLevel, strategy) triples
      under H1's flush regimes (joint sweep on the representative only);
      a true pre-1.1.x library cannot be built here (no downloads, no
      builds) — priced in the exhaustion analysis instead.

  H4  TRUNCATED/DUAL-STREAM CONTAINERS.  Scan the declared-minus-actual
      slack past the zlib end-of-stream for a second valid zlib stream.

  TOKEN DIFF (the naming instrument): pure-python deflate parser recovers
  the full block structure (BTYPE, sizes, bit lengths) and token stream
  (literals, (len,dist) matches) of BOTH the retail stream and our
  zlib-recomputed stream for the same raw.  Aligned by raw output offset,
  the diff names the exact behavioral delta: block-boundary placement,
  match-length/distance choices, literal-vs-match decisions.  This is what
  converts "unknown compressor" into a named parameter-space-left answer.

Read-only discipline: retail opened 'rb'; stdlib + zlib only.
"""
import argparse
import hashlib
import json
import os
import re
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lvlfs_toc  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DEFAULT_ROM = os.path.join(
    REPO, "Indiana Jones and the Infernal Machine (USA).z64")
RUNS = os.path.join(REPO, "build", "hw1_runs")
V2_PROOFS = os.path.join(REPO, "build", "v2_member_proofs.jsonl")
RETAIL_MD5 = "70de1eab508596b6bbefd168b5d07194"

# ---------------------------------------------------------------- bit reader

class BitError(Exception):
    pass


class BitReader:
    """LSB-first bit reader over a bytes object (deflate order)."""

    def __init__(self, buf, pos=0):
        self.buf = buf
        self.pos = pos      # byte index
        self.bit = 0       # bits consumed in current byte

    def bits(self, n):
        v = 0
        for i in range(n):
            if self.pos >= len(self.buf):
                raise BitError("ran off end")
            v |= ((self.buf[self.pos] >> self.bit) & 1) << i
            self.bit += 1
            if self.bit == 8:
                self.bit = 0
                self.pos += 1
        return v

    def align(self):
        if self.bit:
            self.bit = 0
            self.pos += 1

    @property
    def bitpos(self):
        return self.pos * 8 + self.bit


# ------------------------------------------------- canonical huffman (puff)

class Huff:
    """Canonical Huffman decoder built from a length->symbol count table."""

    def __init__(self, lengths):
        maxb = max(lengths) if lengths else 1
        bl_count = [0] * (maxb + 1)
        for l in lengths:
            bl_count[l] += 1
        bl_count[0] = 0
        next_code = [0] * (maxb + 1)
        code = 0
        for b in range(1, maxb + 1):
            code = (code + bl_count[b - 1]) << 1
            next_code[b] = code
        self.count = bl_count
        self.maxb = maxb
        # symbol table sorted by (length, code)
        self.symbol = [0] * (len(lengths))
        idx = 0
        for b in range(1, maxb + 1):
            for sym, l in enumerate(lengths):
                if l == b:
                    self.symbol[idx] = sym
                    idx += 1

    def decode(self, br):
        code = 0
        first = 0
        index = 0
        for b in range(1, self.maxb + 1):
            code |= br.bits(1)
            count = self.count[b]
            if code - count < first:
                return self.symbol[index + (code - first)]
            index += count
            first += count
            first <<= 1
            code <<= 1
        raise BitError("bad code")


LEXT_BASE = [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
             35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258]
LEXT_EXTRA = [0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3,
              4, 4, 4, 4, 5, 5, 5, 5, 0]
DEXT_BASE = [1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
             257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145,
             8193, 12289, 16385, 24577]
DEXT_EXTRA = [0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8,
              9, 9, 10, 10, 11, 11, 12, 12, 13, 13]
CLEN_ORDER = [16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14,
              1, 15]

FIXED_LL = ([8] * 144 + [9] * 112 + [7] * 24 + [8] * 8)
FIXED_D = [5] * 32


def parse_deflate(stream):
    """Parse a zlib stream into blocks + tokens WITHOUT trusting any length.

    Returns (raw_len, blocks).  Each block:
      {btype, raw_start, raw_end, bit_start, bit_end, ntok, nlit, nmatch,
       match_len_hist}
    Tokens are recorded as (raw_pos, 'lit', byte) / (raw_pos, 'match', len,
    dist) inside block['tokens'].
    """
    if len(stream) < 2:
        raise BitError("short stream")
    cmf, flg = stream[0], stream[1]
    if (cmf & 0xF) != 8 or ((cmf << 8 | flg) % 31) != 0 or ((flg >> 5) & 1):
        raise BitError("not a plain zlib deflate stream")
    br = BitReader(stream, 2)
    raw = 0
    blocks = []
    while True:
        bfinal = br.bits(1)
        btype = br.bits(2)
        b = {"btype": btype, "raw_start": raw, "bit_start": br.bitpos - 3,
             "tokens": []}
        if btype == 0:
            br.align()
            data_start = br.pos
            ln = br.buf[data_start] | (br.buf[data_start + 1] << 8)
            br.pos += 2
            nlen = br.buf[br.pos] | (br.buf[br.pos + 1] << 8)
            br.pos += 2
            if (ln ^ 0xFFFF) != nlen:
                raise BitError("bad stored block nlen")
            for i in range(ln):
                b["tokens"].append((raw + i, "lit",
                                   br.buf[data_start + 4 + i]))
            raw += ln
            br.pos = data_start + 4 + ln
        elif btype in (1, 2):
            if btype == 1:
                ll = Huff(FIXED_LL)
                dl = Huff(FIXED_D)
            else:
                hlit = br.bits(5) + 257
                hdist = br.bits(5) + 1
                hclen = br.bits(4) + 4
                clen = [0] * 19
                for i in range(hclen):
                    clen[CLEN_ORDER[i]] = br.bits(3)
                clh = Huff(clen)
                lengths = []
                while len(lengths) < hlit + hdist:
                    s = clh.decode(br)
                    if s < 16:
                        lengths.append(s)
                    elif s == 16:
                        if not lengths:
                            raise BitError("clen 16 with no prev")
                        lengths += [lengths[-1]] * (3 + br.bits(2))
                    elif s == 17:
                        lengths += [0] * (3 + br.bits(3))
                    else:
                        lengths += [0] * (11 + br.bits(7))
                if len(lengths) != hlit + hdist:
                    raise BitError("length count mismatch")
                ll = Huff(lengths[:hlit])
                dl = Huff(lengths[hlit:])
            hist = {}
            while True:
                sym = ll.decode(br)
                if sym == 256:
                    break
                if sym < 256:
                    b["tokens"].append((raw, "lit", sym))
                    raw += 1
                else:
                    li = sym - 257
                    mlen = LEXT_BASE[li] + br.bits(LEXT_EXTRA[li])
                    dsym = dl.decode(br)
                    dist = (DEXT_BASE[dsym]
                           + br.bits(DEXT_EXTRA[dsym]))
                    if dist > raw:
                        raise BitError("distance beyond output")
                    b["tokens"].append((raw, "match", mlen, dist))
                    hist[mlen] = hist.get(mlen, 0) + 1
                    raw += mlen
            b["match_len_hist"] = hist
        else:
            raise BitError("reserved btype 3")
        b["raw_end"] = raw
        b["bit_end"] = br.bitpos
        b["ntok"] = len(b["tokens"])
        b["nlit"] = sum(1 for t in b["tokens"] if t[1] == "lit")
        b["nmatch"] = sum(1 for t in b["tokens"] if t[1] == "match")
        blocks.append(b)
        if bfinal:
            break
    # verify our parse reproduces the same raw length as zlib
    ref = len(zlib.decompress(stream))
    if raw != ref:
        raise BitError(f"parser raw {raw} != zlib {ref}")
    return raw, blocks


def block_sig(blocks):
    return [(b["btype"], b["raw_start"], b["raw_end"],
             b["bit_end"] - b["bit_start"]) for b in blocks]


# ------------------------------------------------------------- token diff

def token_map(blocks):
    """raw_pos -> token tuple, for positional alignment."""
    m = {}
    for b in blocks:
        for t in b["tokens"]:
            m[t[0]] = (b["btype"],) + t[1:]
    return m


def diff_tokens(retail_blocks, ours_blocks, max_report=12):
    """Align token streams by raw position; name the first divergences."""
    a = token_map(retail_blocks)
    b = token_map(ours_blocks)
    out = {"retail_ntok": sum(x["ntok"] for x in retail_blocks),
           "ours_ntok": sum(x["ntok"] for x in ours_blocks),
           "divergences": []}
    raw_len = max(max(a) + 1 if a else 0, max(b) + 1 if b else 0)
    pos = 0
    ndiff = 0
    while pos < raw_len:
        ta, tb = a.get(pos), b.get(pos)
        if ta != tb:
            ndiff += 1
            if len(out["divergences"]) < max_report:
                out["divergences"].append({
                    "raw_pos": pos, "retail": ta, "ours": tb})
            # skip forward past the longer of the two tokens
            step = 1
            for t in (ta, tb):
                if t and t[1] == "match":
                    step = max(step, t[2])
            pos += step
            continue
        step = 1
        if ta and ta[1] == "match":
            step = ta[2]
        pos += step
    out["total_divergent_positions"] = ndiff
    return out


# --------------------------------------------------------------- H1 sweep

FLUSHES = {"sync": zlib.Z_SYNC_FLUSH, "full": zlib.Z_FULL_FLUSH,
           "trees": zlib.Z_TREES}
STRATEGIES = [("default", zlib.Z_DEFAULT_STRATEGY),
              ("filtered", zlib.Z_FILTERED),
              ("huffman_only", zlib.Z_HUFFMAN_ONLY),
              ("rle", zlib.Z_RLE),
              ("fixed", zlib.Z_FIXED)]


def chunked_compress(raw, chunk, flush, level, mem, strategy):
    co = zlib.compressobj(level, zlib.DEFLATED, 15, mem, strategy)
    out = []
    for i in range(0, len(raw), chunk):
        out.append(co.compress(raw[i:i + chunk]))
        out.append(co.flush(flush))
    out.append(co.flush())
    return b"".join(out)


def h1_sweep(raw, stream, chunks=None, levels=(9,), mems=(8,),
             flushes=("sync", "full", "trees"), strategies=("default",)):
    """Returns (matches, tried).  match = (chunk, flush, level, mem, strategy)."""
    if chunks is None:
        chunks = [1 << k for k in range(9, 19)]  # 512..262144
        # TOC raw_size factor splits
        for d in (2, 4, 8, 16):
            if len(raw) % d == 0:
                c = len(raw) // d
                if c not in chunks:
                    chunks.append(c)
    strat_map = dict(STRATEGIES)
    matches = []
    tried = 0
    for chunk in chunks:
        for lvl in levels:
            for mem in mems:
                for fname in flushes:
                    for sname in strategies:
                        tried += 1
                        if chunked_compress(raw, chunk, FLUSHES[fname],
                                           lvl, mem, strat_map[sname]) \
                                == stream:
                            matches.append((chunk, fname, lvl, mem, sname))
    return matches, tried


# ------------------------------------------------------- THE WINNING RECIPE

TOKEN_PERIOD = 4096  # retail producer flushes Z_BLOCK every 4096 deflate symbols


def whole_buffer_tokens(raw, level=9):
    """Tokenize raw via our own parse of the whole-buffer zlib stream."""
    _, blocks = parse_deflate(zlib.compress(raw, level))
    return [t for b in blocks for t in b["tokens"]]


def recipe_zblock(raw, period=TOKEN_PERIOD, level=9, mem=8,
                 strategy=zlib.Z_DEFAULT_STRATEGY, skip_short=False,
                 blocks=None):
    """GEN-RECIPE: compress `raw` with python zlib (level/mem/strategy),
    flushing Z_BLOCK every `period` deflate symbols of the whole-buffer
    tokenization.  Deterministic derivation from raw alone: the cut points
    are the ends of every period-th token of OUR OWN zlib stream, so no
    retail data is consulted.  Returns the compressed bytes.

    blocks: explicit list of non-final block token-lengths (overrides the
    uniform period) for members whose producer flush schedule is
    non-uniform (buffer-full 16383 overrides / flush-once-then-stop).
    skip_short: do not flush when fewer than `period` tokens would remain
    (NOT the producer's behavior; kept only for hypothesis testing)."""
    toks = whole_buffer_tokens(raw, level)
    if blocks is None:
        blocks = list(range(period, len(toks), period))
    co = zlib.compressobj(level, zlib.DEFLATED, 15, mem, strategy)
    out = []
    ti = 0
    byte_pos = 0
    for cut in list(blocks) + [len(toks)]:
        t = toks[cut - 1]
        seg_end = t[0] + (t[2] if t[1] == "match" else 1)
        out.append(co.compress(raw[byte_pos:seg_end]))
        if cut < len(toks):
            out.append(co.flush(zlib.Z_BLOCK))
        byte_pos = seg_end
        ti = cut
    out.append(co.flush())
    return b"".join(out)


# --------------------------------------------------------------- loaders

def load_holdouts():
    proofs = {}
    with open(V2_PROOFS) as f:
        for line in f:
            line = line.strip()
            if line:
                r = json.loads(line)
                proofs[r["path"]] = r
    return [r for r in proofs.values() if r["class"] == "COPIED"]


def member_stream(rom, r):
    buf = rom[r["abs_off"]:r["abs_off"] + r["win_len"] + 32]
    d = zlib.decompressobj()
    raw = d.decompress(buf)
    if len(raw) != r["raw_size"]:
        raise SystemExit(f"raw mismatch {r['path']}")
    actual = len(buf) - len(d.unused_data)
    if actual != r["win_len"]:
        raise SystemExit(f"actual != v2 win_len {r['path']}")
    return raw, buf[:actual]


# --------------------------------------------------------------- CLI

def cmd_blocks(a):
    rom = open(a.rom, "rb").read()
    hold = {r["path"]: r for r in load_holdouts()}
    r = hold[a.member]
    raw, stream = member_stream(rom, r)
    _, blocks = parse_deflate(stream)
    print(f"{a.member}: raw={len(raw)} stream={len(stream)} "
          f"blocks={len(blocks)}")
    for i, b in enumerate(blocks):
        print(f"  blk{i}: btype={b['btype']} raw=[{b['raw_start']},"
              f"{b['raw_end']}) bits={b['bit_end'] - b['bit_start']} "
              f"ntok={b['ntok']} lit={b['nlit']} match={b['nmatch']}")
    return 0


def cmd_diff(a):
    rom = open(a.rom, "rb").read()
    hold = {r["path"]: r for r in load_holdouts()}
    r = hold[a.member]
    raw, stream = member_stream(rom, r)
    _, rb = parse_deflate(stream)
    ours = zlib.compress(raw, 9)
    _, ob = parse_deflate(ours)
    rep = {
        "member": a.member,
        "retail_blocks": block_sig(rb),
        "ours_blocks": block_sig(ob),
        "token_diff": diff_tokens(rb, ob),
    }
    print(json.dumps(rep, indent=1))
    return 0


def cmd_h1(a):
    rom = open(a.rom, "rb").read()
    hold = {r["path"]: r for r in load_holdouts()}
    r = hold[a.member]
    raw, stream = member_stream(rom, r)
    matches, tried = h1_sweep(
        raw, stream,
        levels=tuple(int(x) for x in a.levels.split(",")),
        mems=tuple(int(x) for x in a.mems.split(",")),
        flushes=tuple(a.flushes.split(",")),
        strategies=tuple(a.strategies.split(",")))
    print(f"H1 {a.member}: tried={tried} matches={matches}")
    return 0


def cmd_h4(a):
    rom = open(a.rom, "rb").read()
    n = 0
    for r in load_holdouts():
        slack = rom[r["abs_off"] + r["win_len"]:
                   r["abs_off"] + r["declared_comp_size"]]
        # any plausible zlib magic in the declared slack?
        magic = any(slack[i:i + 1] == b"\x78" for i in range(len(slack)))
        if magic:
            n += 1
            print(f"{r['path']}: slack={slack.hex()}")
    print(f"H4: {n}/{len(load_holdouts())} holdout slacks contain 0x78 "
          f"(candidate second-stream magic)")
    return 0


def cmd_fleet(a):
    """Test the Z_BLOCK 4096-token recipe on every holdout; resumable JSONL."""
    os.makedirs(RUNS, exist_ok=True)
    rom = open(a.rom, "rb").read()  # READ-ONLY
    if hashlib.md5(rom).hexdigest() != RETAIL_MD5:
        raise SystemExit("STOP: retail md5 mismatch vs pinned v1 value")
    out_path = os.path.join(RUNS, "hw1_fleet_results.jsonl")
    done = set()
    if os.path.exists(out_path):
        with open(out_path) as f:
            for line in f:
                line = line.strip()
                if line:
                    try:
                        done.add(json.loads(line)["path"])
                    except (json.JSONDecodeError, KeyError):
                        pass
    hold = [r for r in load_holdouts() if r["path"] not in done]
    print(f"holdouts to test: {len(hold)} (already done {len(done)})")
    nwin = nfail = 0
    with open(out_path, "a") as f:
        for r in hold:
            raw, stream = member_stream(rom, r)
            gen = recipe_zblock(raw)
            ok = gen == stream and len(gen) == r["win_len"]
            row = {"path": r["path"], "raw_size": r["raw_size"],
                   "win_len": r["win_len"], "gen_len": len(gen),
                   "match": ok}
            if not ok:
                # name the delta for the exhaustion ledger
                row["delta"] = len(gen) - r["win_len"]
                nfail += 1
            else:
                row["gen_md5"] = hashlib.md5(gen).hexdigest()
                nwin += 1
            f.write(json.dumps(row) + "\n")
            f.flush()
            os.fsync(f.fileno())
            print(f"  {r['path']:30s} {'WIN' if ok else 'FAIL'} "
                  f"gen={len(gen)} retail={r['win_len']}")
    print(f"FLEET: {nwin} win / {nfail} fail this pass")
    return 0


def cmd_recipes(a):
    """Emit a GEN-RECIPE row per holdout member: uniform period when the
    producer's flush grid is uniform, else the explicit block-length list
    parsed from the member's own deflate block structure.  Verifies the
    recipe reproduces the retail stream byte-exact before emitting."""
    os.makedirs(RUNS, exist_ok=True)
    rom = open(a.rom, "rb").read()  # READ-ONLY
    if hashlib.md5(rom).hexdigest() != RETAIL_MD5:
        raise SystemExit("STOP: retail md5 mismatch vs pinned v1 value")
    out_path = os.path.join(RUNS, "hw1_recipes.jsonl")
    done = set()
    if os.path.exists(out_path):
        with open(out_path) as f:
            for line in f:
                line = line.strip()
                if line:
                    try:
                        done.add(json.loads(line)["path"])
                    except (json.JSONDecodeError, KeyError):
                        pass
    hold = [r for r in load_holdouts() if r["path"] not in done]
    print(f"holdouts to recipe: {len(hold)} (already done {len(done)})")
    nunif = nnon = 0
    with open(out_path, "a") as f:
        for r in hold:
            raw, stream = member_stream(rom, r)
            _, rb = parse_deflate(stream)
            blocks = [b["ntok"] for b in rb[:-1]]  # non-final block lens
            # cumulative cut positions (token indices) for the recipe
            cuts = []
            c = 0
            for bl in blocks:
                c += bl
                cuts.append(c)
            # A member is "uniform" only if the uniform-period recipe (flush
            # every P tokens to the end) actually reproduces it; members
            # that flush-once-then-stop have equal non-final blocks but a
            # non-uniform schedule, so they fall through to explicit cuts.
            period = blocks[0] if blocks else None
            uniform = bool(blocks) and period is not None and \
                recipe_zblock(raw, period=period) == stream
            if uniform:
                gen = recipe_zblock(raw, period=period)
                rec = {"path": r["path"], "kind": "uniform", "period": period,
                       "blocks": blocks}
            else:
                gen = recipe_zblock(raw, blocks=cuts)
                rec = {"path": r["path"], "kind": "explicit", "period": None,
                       "blocks": blocks}
            ok = gen == stream and len(gen) == r["win_len"]
            if not ok:
                raise SystemExit(f"RECIPE NON-REPLAY {r['path']} — abort")
            rec["gen_md5"] = hashlib.md5(gen).hexdigest()
            rec["win_len"] = r["win_len"]
            rec["raw_size"] = r["raw_size"]
            nunif += 1 if uniform else 0
            nnon += 0 if uniform else 1
            f.write(json.dumps(rec) + "\n")
            f.flush()
            os.fsync(f.fileno())
    print(f"recipes: {nunif} uniform / {nnon} explicit -> {out_path}")
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rom", default=DEFAULT_ROM)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("blocks")
    p.add_argument("member")
    p.set_defaults(fn=cmd_blocks)
    p = sub.add_parser("diff")
    p.add_argument("member")
    p.set_defaults(fn=cmd_diff)
    p = sub.add_parser("h1")
    p.add_argument("member")
    p.add_argument("--levels", default="9")
    p.add_argument("--mems", default="8")
    p.add_argument("--flushes", default="sync,full,trees")
    p.add_argument("--strategies", default="default")
    p.set_defaults(fn=cmd_h1)
    p = sub.add_parser("h4")
    p.set_defaults(fn=cmd_h4)
    p = sub.add_parser("fleet")
    p.set_defaults(fn=cmd_fleet)
    p = sub.add_parser("recipes")
    p.set_defaults(fn=cmd_recipes)
    a = ap.parse_args()
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main())
