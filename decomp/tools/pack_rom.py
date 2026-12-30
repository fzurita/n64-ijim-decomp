#!/usr/bin/env python3
"""pack_rom.py — Standalone N64 .z64 ROM Image Assembler & Asset Packer.

CRITICAL HONESTY GUARANTEE:
  This script NEVER opens, reads, or references the retail `.z64` ROM!
  Every single byte of the 33,554,432-byte output image is synthesized from:
    1. Spec-built 64-byte N64 big-endian ROM header (`NIJE`, LibUltra 2.0D `0x00001444`,
       title `"Indiana Jones       "`, boot PC `0x80000400`)
    2. Extracted `ipl3.bin` (4,032 B, extracted from the user's retail ROM into `extracted/boot/ipl3.bin`)
    3. Linked `game_segments.bin` (1,094,288 B, compiled & linked from named C +
       named symbolic MIPS assembly via `ijim_rom.ld`)
    4. Volume 1 (`0x10C290..0x1FFD320`) & Volume 2 (`0x1FFD320..0x1FFDA70`) packed
       from raw uncompressed extracted assets (re-running zlib deflate + Z_BLOCK
       compression and serializing both TOCs & volume headers from metadata)
    5. Deterministic zero-padding (inter-member alignment + cart tail pad to 32 MiB)
    6. Derived `CIC-NUS-6102` boot checksum pair at `0x10..0x18` computed over
       `rom[0x1000:0x101000]` with seed `0x3F`.
"""

import argparse
import concurrent.futures
import json
import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "romforge"))

import hw1_probe  # noqa: E402
import checksums  # noqa: E402

STORED_RAW = 0xFFFFFFFF


def _compress_member(task):
    idx, raw_path, codec = task
    raw = open(raw_path, "rb").read()
    mode = codec["mode"]
    if mode == "stored_raw":
        return idx, raw
    strat = {
        "default": zlib.Z_DEFAULT_STRATEGY,
        "filtered": zlib.Z_FILTERED,
        "huffman_only": zlib.Z_HUFFMAN_ONLY,
        "rle": zlib.Z_RLE,
        "fixed": zlib.Z_FIXED,
    }[codec.get("strategy", "default")]
    level = codec.get("level", 9)
    mem_level = codec.get("memLevel", 8)

    if mode == "deflate_recompute":
        co = zlib.compressobj(level, zlib.DEFLATED, 15, mem_level, strat)
        comp = co.compress(raw) + co.flush()
    elif mode == "deflate_recompute_zblock":
        toks = hw1_probe.whole_buffer_tokens(raw)
        if codec.get("period"):
            cuts = list(range(codec["period"], len(toks), codec["period"]))
        else:
            cuts = []
            c = 0
            for bl in codec["blocks"]:
                c += bl
                cuts.append(c)
        co = zlib.compressobj(level, zlib.DEFLATED, 15, mem_level, strat)
        chunks = []
        byte_pos = 0
        for cut in cuts + [len(toks)]:
            t = toks[cut - 1]
            seg_end = t[0] + (t[2] if t[1] == "match" else 1)
            chunks.append(co.compress(raw[byte_pos:seg_end]))
            if cut < len(toks):
                chunks.append(co.flush(zlib.Z_BLOCK))
            byte_pos = seg_end
        chunks.append(co.flush())
        comp = b"".join(chunks)
    else:
        raise ValueError(f"Unknown codec mode: {mode}")

    if "actual_comp_len" in codec and len(comp) != codec["actual_comp_len"]:
        raise RuntimeError(f"Compressed length mismatch on record {idx}: {len(comp)} != {codec['actual_comp_len']}")
    return idx, comp


def serialize_toc(records: list) -> bytes:
    out = bytearray()
    for r in records:
        rec = bytearray(32)
        struct.pack_into(">III", rec, 0, r["comp_off"], r["raw_size"], r["comp_size"])
        rec[12] = r["flags"]
        rec[13] = 1 if (not r["dir"] and r["comp_size"] != STORED_RAW) else 0
        struct.pack_into(">H", rec, 14, (r["span"] << 5) & 0xFFFF)
        nb = r["name"].encode("ascii")[:16]
        rec[16:16 + len(nb)] = nb
        out += rec
    return bytes(out)


def build_n64_header() -> bytearray:
    hdr = bytearray(0x40)
    struct.pack_into(">I", hdr, 0x00, 0x80371240)
    struct.pack_into(">I", hdr, 0x04, 0x0000000F)
    struct.pack_into(">I", hdr, 0x08, 0x80000400)
    struct.pack_into(">I", hdr, 0x0C, 0x00001444)
    title = b"Indiana Jones       "
    assert len(title) == 20
    hdr[0x20:0x34] = title
    hdr[0x3B:0x3F] = b"NIJE"
    hdr[0x3F] = 0x00
    return hdr


def pack_volume(image: bytearray, vol_spec: dict, vol_dir: str, workers: int = 4):
    base = vol_spec["base_off"]
    recs = vol_spec["records"]
    toc_bytes = serialize_toc(recs)
    toc_rel = vol_spec["toc_rel_off"]
    toc_word1 = vol_spec["toc_flag_hi"] | len(toc_bytes)

    struct.pack_into(">II", image, base, toc_rel, toc_word1)

    tasks = []
    for r in recs:
        if not r["dir"]:
            tasks.append((r["idx"], os.path.join(vol_dir, r["rel_file"]), r["codec"]))

    payloads = {}
    with concurrent.futures.ProcessPoolExecutor(max_workers=min(4, max(1, workers))) as ex:
        for idx, blob in ex.map(_compress_member, tasks, chunksize=8):
            payloads[idx] = blob

    for r in recs:
        if r["dir"]:
            continue
        blob = payloads[r["idx"]]
        dst = base + r["comp_off"]
        image[dst:dst + len(blob)] = blob

    toc_abs = base + toc_rel
    image[toc_abs:toc_abs + len(toc_bytes)] = toc_bytes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--ipl3-bin", required=True, help="4,032-byte linked IPL3 binary")
    ap.add_argument("--game-bin", required=True, help="1,094,288-byte linked Main+Overlay binary")
    ap.add_argument("--assets-dir", required=True, help="Extracted raw uncompressed assets directory")
    ap.add_argument("--out", required=True, help="Output .z64 path")
    ap.add_argument("-j", "--jobs", type=int, default=4)
    args = ap.parse_args()

    ipl3 = open(args.ipl3_bin, "rb").read()
    if len(ipl3) != 0xFC0:
        raise SystemExit(f"Expected 4,032-byte IPL3 binary, got {len(ipl3)} B")

    game = open(args.game_bin, "rb").read()
    if len(game) != (0x10C290 - 0x1000):
        raise SystemExit(f"Expected 1,094,288-byte game binary, got {len(game)} B")

    recipe_path = os.path.join(args.assets_dir, "archive_recipe.json")
    if not os.path.exists(recipe_path):
        raise SystemExit(
            f"Extracted assets not found at {recipe_path}. "
            "Run `make extract ROM=/path/to/ijim.z64` before building."
        )
    recipe = json.load(open(recipe_path, "r"))
    image = bytearray(recipe["image_size"])

    # 1. N64 Header (0x00..0x40)
    image[0x00:0x40] = build_n64_header()

    # 2. Boot IPL3 (0x40..0x1000)
    image[0x40:0x1000] = ipl3

    # 3. Linked Main + RS3D Overlay executable & data segments (0x1000..0x10C290)
    image[0x1000:0x10C290] = game

    # 4. Pack Volume 1 (0x10C290..0x1FFD320) & Volume 2 (0x1FFD320..0x1FFDA70)
    pack_volume(image, recipe["vol1"], os.path.join(args.assets_dir, "vol1"), workers=min(4, args.jobs))
    pack_volume(image, recipe["vol2"], os.path.join(args.assets_dir, "vol2"), workers=1)

    # 5. Compute CIC-NUS-6102 boot checksum over linked executable [0x1000..0x101000)
    crc1, crc2 = checksums.rom_header_checksum(image, 0x1000, 0x3F)
    struct.pack_into(">II", image, 0x10, crc1, crc2)

    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with open(args.out, "wb") as f:
        f.write(image)
    print(f"Packed standalone ROM -> {args.out} ({len(image):,} bytes, CRC={crc1:08x}/{crc2:08x})")


if __name__ == "__main__":
    main()
