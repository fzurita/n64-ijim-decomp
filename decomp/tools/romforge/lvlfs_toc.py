#!/usr/bin/env python3
"""lvlfs_toc — ROMFORGE-V1 independent offline parser for the IJ "data" volume.

Parses the level-filesystem container TOC WITHOUT the runtime shim: constants
and record layout were read from the engine's own law (rebuild/shim/im_levelfs.c
L166-254, docs/archive_codec_2026-10-11.md) but this file re-implements the
tree walk from scratch in python so GEN-DATA claims carry an independent
derivation path (mission ROMFORGE-V1 W1/W2).

Container facts (BE = big-endian):
  * archive volume base (file offset) : 0x10c290   ("data" volume)
  * TOC blob (file offset)           : 0x1ff4e20
  * TOC length                       : 0x8500 = 1064 records x 0x20
  * record layout (0x20 bytes):
      +0x00 u32 comp_off   (relative to archive base)
      +0x04 u32 raw_size   (uncompressed member size)
      +0x08 u32 comp_size  (0xFFFFFFFF => STORED-RAW, bytes stored verbatim)
      +0x0c u8  flags      (bit7 = directory)
      +0x0e u16 span_raw   (LF_SPAN = span_raw >> 5; entries incl. self)
      +0x10 char[16] name  (NUL-terminated, engine caps at 16)

Tree law (port of FUN_80003a78 descent): the TOC is a flat band; a directory
record owns the next (span-1) records as its subtree. Leaves are members.

Subcommands:
  census  [--rom PATH] [--json OUT]   full member census + ceiling math
  extract [--rom PATH] <member/path> <out_file>
                                    extract one member's STORED-RAW bytes
"""
import argparse
import json
import sys

ARCHIVE_BASE = 0x10C290
TOC_OFF = 0x1FF4E20
TOC_LEN = 0x8500
REC = 0x20
STORED_RAW = 0xFFFFFFFF
IMAGE_SIZE = 33554432


def be32(b, o):
    return (b[o] << 24) | (b[o + 1] << 16) | (b[o + 2] << 8) | b[o + 3]


def be16(b, o):
    return (b[o] << 8) | b[o + 1]


class TocError(Exception):
    pass


def load_toc(rom_bytes):
    if len(rom_bytes) < TOC_OFF + TOC_LEN:
        raise TocError("ROM too small to contain TOC")
    blob = rom_bytes[TOC_OFF:TOC_OFF + TOC_LEN]
    # sanity (mirrors lf_load_toc): record 0 = plaintext "fonts" dir, span > 1
    r0 = blob[0:REC]
    if not (r0[0x0C] & 0x80) or not r0[0x10:0x15] == b"fonts":
        raise TocError("TOC sanity failed: record 0 is not the 'fonts' directory")
    return blob


def parse_records(blob):
    """Flat record list (dicts) for all 1064 records."""
    recs = []
    for i in range(len(blob) // REC):
        r = blob[i * REC:(i + 1) * REC]
        flags = r[0x0C]
        span = be16(r, 0x0E) >> 5
        name = r[0x10:0x20].split(b"\x00")[0].decode("ascii", "replace")
        recs.append({
            "idx": i,
            "name": name,
            "dir": bool(flags & 0x80),
            "flags": flags,
            "span": span,
            "comp_off": be32(r, 0x00),
            "raw_size": be32(r, 0x04),
            "comp_size": be32(r, 0x08),
        })
    return recs


def enumerate_tree(recs):
    """Assign full paths by descending the span tree. Returns (leaves, dirs).

    Validation: every directory span must fit inside its parent band; the root
    band must tile all 1064 records exactly (span-sum law)."""
    leaves, dirs = [], []

    def walk(start, n, prefix):
        i = 0
        while i < n:
            r = recs[start + i]
            path = prefix + r["name"]
            if r["dir"]:
                span = r["span"] if r["span"] else 1
                if span < 1 or i + span > n:
                    raise TocError(f"dir {path!r} span {span} overruns band at "
                                  f"idx {start + i} (band n={n})")
                dirs.append({"path": path, **{k: r[k] for k in
                          ("idx", "flags", "span")}})
                walk(start + i + 1, span - 1, path + "/")
                i += span
            else:
                kind = ("STORED-RAW" if r["comp_size"] == STORED_RAW
                       else "DEFLATE")
                stored_len = (r["raw_size"] if r["comp_size"] == STORED_RAW
                            else r["comp_size"])
                leaves.append({
                    "path": path, "idx": r["idx"], "kind": kind,
                    "comp_off": r["comp_off"], "raw_size": r["raw_size"],
                    "comp_size": r["comp_size"], "stored_len": stored_len,
                    "abs_off": ARCHIVE_BASE + r["comp_off"],
                })
                i += 1

    walk(0, len(recs), "")
    return leaves, dirs


def census(rom_bytes):
    blob = load_toc(rom_bytes)
    recs = parse_records(blob)
    leaves, dirs = enumerate_tree(recs)
    stored = [m for m in leaves if m["kind"] == "STORED-RAW"]
    defl = [m for m in leaves if m["kind"] == "DEFLATE"]
    stored_raw_bytes = sum(m["raw_size"] for m in stored)
    defl_raw_bytes = sum(m["raw_size"] for m in defl)
    defl_comp_bytes = sum(m["stored_len"] for m in defl)
    # archive volume extent actually owned by members
    if leaves:
        lo = min(m["abs_off"] for m in leaves)
        hi = max(m["abs_off"] + m["stored_len"] for m in leaves)
    else:
        lo = hi = ARCHIVE_BASE
    # contiguity: sort by abs_off, check tiling
    sm = sorted(leaves, key=lambda m: m["abs_off"])
    gaps, overlaps = [], []
    cur = sm[0]["abs_off"]
    for m in sm:
        if m["abs_off"] > cur:
            gaps.append({"at": cur, "len": m["abs_off"] - cur})
        elif m["abs_off"] < cur:
            overlaps.append({"at": m["abs_off"], "path": m["path"]})
        cur = max(cur, m["abs_off"] + m["stored_len"])
    # per top-level dir breakdown
    top = {}
    for m in leaves:
        t = m["path"].split("/")[0]
        d = top.setdefault(t, {"stored_members": 0, "stored_raw_bytes": 0,
                              "deflate_members": 0, "deflate_raw_bytes": 0,
                              "deflate_comp_bytes": 0})
        if m["kind"] == "STORED-RAW":
            d["stored_members"] += 1
            d["stored_raw_bytes"] += m["raw_size"]
        else:
            d["deflate_members"] += 1
            d["deflate_raw_bytes"] += m["raw_size"]
            d["deflate_comp_bytes"] += m["stored_len"]
    return {
        "toc": {"file_off": TOC_OFF, "len": TOC_LEN, "records": len(recs),
               "dirs": len(dirs), "members": len(leaves)},
        "archive": {"base": ARCHIVE_BASE, "member_lo": lo, "member_hi": hi,
                   "member_span": hi - lo,
                   "member_bytes": sum(m["stored_len"] for m in leaves),
                   "gaps": gaps, "overlaps": overlaps},
        "stored_raw": {"members": len(stored), "raw_bytes": stored_raw_bytes},
        "deflate": {"members": len(defl), "raw_bytes": defl_raw_bytes,
                   "comp_bytes": defl_comp_bytes},
        "ceiling": {
            "image_size": IMAGE_SIZE,
            "stored_raw_pct_of_image": 100.0 * stored_raw_bytes / IMAGE_SIZE,
            "stored_raw_plus_toc_pct_of_image":
                100.0 * (stored_raw_bytes + TOC_LEN) / IMAGE_SIZE,
            "deflate_repack_shift_risk_bytes_of_image":
                100.0 * defl_comp_bytes / IMAGE_SIZE,
        },
        "by_top_level": top,
        "members": leaves,
    }


def extract_member(rom_bytes, path):
    c = census(rom_bytes)
    for m in c["members"]:
        if m["path"] == path:
            if m["kind"] != "STORED-RAW":
                raise TocError(f"member {path!r} is {m['kind']}; only "
                              "STORED-RAW members regenerate byte-exactly "
                              "without layout shift")
            return rom_bytes[m["abs_off"]:m["abs_off"] + m["raw_size"]], m
    raise TocError(f"member {path!r} not found in TOC")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rom", default="Indiana Jones and the Infernal Machine "
                    "(USA).z64")
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("census")
    c.add_argument("--json", default=None)
    e = sub.add_parser("extract")
    e.add_argument("path")
    e.add_argument("out")
    a = ap.parse_args()
    rom = open(a.rom, "rb").read()  # READ-ONLY
    if a.cmd == "census":
        res = census(rom)
        if a.json:
            with open(a.json, "w") as f:
                json.dump(res, f, indent=1)
        t, s, d, ceil = (res["toc"], res["stored_raw"], res["deflate"],
                        res["ceiling"])
        print(f"TOC records={t['records']} dirs={t['dirs']} members={t['members']}")
        print(f"STORED-RAW: {s['members']} members, {s['raw_bytes']} raw bytes")
        print(f"DEFLATE   : {d['members']} members, {d['raw_bytes']} raw / "
              f"{d['comp_bytes']} comp bytes")
        print(f"archive member span: {res['archive']['member_lo']:#x}.."
              f"{res['archive']['member_hi']:#x} "
              f"({res['archive']['member_span']} B), gaps={len(res['archive']['gaps'])} "
              f"overlaps={len(res['archive']['overlaps'])}")
        print(f"CEILING (alignment-preserving GEN-DATA): "
              f"{ceil['stored_raw_pct_of_image']:.4f}% of image "
              f"(+TOC: {ceil['stored_raw_plus_toc_pct_of_image']:.4f}%)")
        print("top-level breakdown:")
        for k in sorted(res["by_top_level"]):
            v = res["by_top_level"][k]
            print(f"  {k:16s} stored={v['stored_members']:4d}/{v['stored_raw_bytes']:9d}B "
                  f"deflate={v['deflate_members']:4d}/{v['deflate_raw_bytes']:9d}B")
    elif a.cmd == "extract":
        data, m = extract_member(rom, a.path)
        with open(a.out, "wb") as f:
            f.write(data)
        print(f"extracted {a.path!r} kind={m['kind']} comp_off={m['comp_off']:#x} "
              f"abs={m['abs_off']:#x} raw={m['raw_size']} -> {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
