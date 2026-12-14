#!/usr/bin/env python3
"""fingerprint_rom.py — Standalone MIPS N64 Compiler & Hand-ASM Fingerprinter.

Works on ANY big-endian Nintendo 64 ROM (.z64), raw MIPS binary, or ELF/object
section. Extracts 24 hardware/codegen instruction signatures (COP0/cache,
$k0/$k1, odd FPRs, MIPS III 64-bit, mtc1/mfc1 delay NOPs, trunc.w.s vs cfc1,
lwc1 constant pools, mfhi/mflo 2-NOP hazards, break 7,0 vs break 7, branch
likely, u32<->float idioms, JAL delay fill rate) and classifies the span into
a likely retail toolchain family (SGI IDO 5.3/7.1, GCC 2.95.x VR4300, KMC
GCC 2.7.2 + ASN64, or hand-written MIPS assembly).

Examples:
  python3 tools/matching_kit/fingerprint_rom.py --rom game.z64 --offset 0x1000 --size 0x44800
  python3 tools/matching_kit/fingerprint_rom.py --rom game.z64 --offset 0x3C000 --size 0x200 --json
  python3 tools/matching_kit/fingerprint_rom.py --elf decomp/build/ijim_game.elf --section .main.text
"""

import argparse
import json
import os
import struct
import subprocess
import sys
import tempfile


def extract_features(words: tuple) -> dict:
    """Extract structural MIPS/COP1/toolchain instruction features from big-endian u32 words."""
    n = len(words)
    mtc1 = 0
    mtc1_nop = 0
    mfc1_nop = 0
    trunc_ws = 0
    trunc_cfc1 = 0
    lwc1_at = 0
    lwc1_reg = 0
    has_fp = False
    odd_fpr_ops = 0
    branch_likely = 0
    bc1_likely = 0
    mfhilo_2nop = 0
    mips3_64bit = 0
    priv_or_cache = 0
    non_abi_kreg = 0
    bgez_cnt = 0
    cvt_dw_cnt = 0
    c_le_s_cnt = 0
    or_8000_cnt = 0
    jal_total = 0
    jal_nop = 0
    muls_delay_hoist = 0
    regimm_link = 0
    break_7_0 = 0
    break_7_gas = 0

    for i, w in enumerate(words):
        op = (w >> 26) & 0x3F
        rs = (w >> 21) & 0x1F
        rt = (w >> 16) & 0x1F
        rd = (w >> 11) & 0x1F
        sh = (w >> 6) & 0x1F
        fn = w & 0x3F

        if w == 0x0007000D:  # KMC / ASN64 `break 7, 0`
            break_7_0 += 1
        elif w == 0x000001CD:  # GNU gas `break 7`
            break_7_gas += 1

        if op == 0x01 and rt in (0x10, 0x11, 0x12, 0x13):  # bltzal/bgezal/likely
            regimm_link += 1

        if op == 0x10 or op == 0x2F:  # COP0 or CACHE
            priv_or_cache += 1

        if op == 0x00 and (rs in (26, 27) or rt in (26, 27) or rd in (26, 27)):
            non_abi_kreg += 1
        elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B):
            if rs in (26, 27) or rt in (26, 27):
                non_abi_kreg += 1

        if op in (0x18, 0x19, 0x37, 0x3F) or (
            op == 0x00 and fn in (0x14, 0x16, 0x17, 0x1C, 0x1D, 0x2C, 0x2D, 0x2E, 0x2F, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F)
        ):
            mips3_64bit += 1

        if op in (0x11, 0x31, 0x35, 0x39, 0x3D):
            has_fp = True
            if op in (0x31, 0x35):  # lwc1 / ldc1
                if (rt & 1) and op == 0x31:
                    odd_fpr_ops += 1
                if i > 0 and (words[i - 1] >> 26) == 0x0F and ((words[i - 1] >> 16) & 0x1F) == rs:
                    if rs == 1:
                        lwc1_at += 1
                    else:
                        lwc1_reg += 1
            elif op == 0x11:
                if rs == 4:  # mtc1
                    mtc1 += 1
                    if i + 1 < n and words[i + 1] == 0:
                        mtc1_nop += 1
                elif rs == 0:  # mfc1
                    if i + 1 < n and words[i + 1] == 0:
                        mfc1_nop += 1
                elif rs in (16, 17):
                    if rs == 16 and fn < 0x30 and ((sh & 1) or (rt & 1) or (rd & 1)):
                        odd_fpr_ops += 1
                    if fn == 2 and i + 2 < n and words[i + 2] == 0:
                        w1 = words[i + 1]
                        op1 = (w1 >> 26) & 0x3F
                        fn1 = w1 & 0x3F
                        if op1 in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17) or (
                            op1 == 0x00 and fn1 in (0x08, 0x09)
                        ):
                            muls_delay_hoist += 1
                    if rs == 16 and fn == 13:  # trunc.w.s
                        trunc_ws += 1
                        if i >= 2 and any(
                            (words[j] >> 26) == 0x11 and ((words[j] >> 21) & 0x1F) == 2
                            for j in range(max(0, i - 4), i)
                        ):
                            trunc_cfc1 += 1
                    if fn == 0x3E and rs == 16:  # c.le.s
                        c_le_s_cnt += 1
                elif rs == 20 and fn == 33:  # cvt.d.w
                    cvt_dw_cnt += 1
                elif rs == 8 and (rt & 2):  # bc1tl / bc1fl
                    bc1_likely += 1

        if op in (0x14, 0x15, 0x16, 0x17):
            branch_likely += 1
        elif op == 0x01 and rt == 1:
            bgez_cnt += 1
        elif op == 0x0F and rs == 0 and rt != 0 and (w & 0xFFFF) == 0x8000:
            if i + 1 < n and (words[i + 1] >> 26) == 0x00 and (words[i + 1] & 0x3F) == 0x25:
                or_8000_cnt += 1

        if op == 0x00 and fn in (0x10, 0x12):
            if i + 2 < n and words[i + 1] == 0 and words[i + 2] == 0:
                mfhilo_2nop += 1

        if op == 0x03:
            jal_total += 1
            if i + 1 < n and words[i + 1] == 0:
                jal_nop += 1

    return {
        "n_insns": n,
        "mtc1": mtc1,
        "mtc1_nop": mtc1_nop,
        "mfc1_nop": mfc1_nop,
        "trunc_ws": trunc_ws,
        "trunc_cfc1": trunc_cfc1,
        "lwc1_at": lwc1_at,
        "lwc1_reg": lwc1_reg,
        "has_fp": has_fp,
        "odd_fpr_ops": odd_fpr_ops,
        "branch_likely": branch_likely,
        "bc1_likely": bc1_likely,
        "mfhilo_2nop": mfhilo_2nop,
        "mips3_64bit": mips3_64bit,
        "priv_or_cache": priv_or_cache,
        "non_abi_kreg": non_abi_kreg,
        "has_u32_to_fp": has_fp and bgez_cnt > 0 and cvt_dw_cnt > 0,
        "has_fp_to_u32": has_fp and c_le_s_cnt > 0 and trunc_ws > 0 and or_8000_cnt > 0,
        "jal_total": jal_total,
        "jal_nop": jal_nop,
        "muls_delay_hoist": muls_delay_hoist,
        "regimm_link": regimm_link,
        "break_7_0": break_7_0,
        "break_7_gas": break_7_gas,
    }


def classify_words(words: tuple) -> dict:
    """Classify an arbitrary MIPS instruction sequence purely from codegen features."""
    feat = extract_features(words)
    signals = []

    if feat["priv_or_cache"] > 0 or feat["non_abi_kreg"] > 0 or feat["regimm_link"] > 0:
        for k in ("priv_or_cache", "non_abi_kreg", "regimm_link"):
            if feat[k]:
                signals.append(f"{k}={feat[k]}")
        return {"family": "hand_asm", "m2c_target": "mips-gcc-c", "confidence": "high", "signals": signals, "features": feat}

    if feat["mtc1_nop"] > 0 and feat["trunc_ws"] == 0:
        signals.append(f"mtc1_nop={feat['mtc1_nop']}")
        if feat["mips3_64bit"] > 0:
            signals.append(f"mips3_64bit={feat['mips3_64bit']}")
        return {"family": "ido53", "m2c_target": "mips-ido-c", "confidence": "high", "signals": signals, "features": feat}

    if feat["break_7_0"] > 0 or (feat["mfhilo_2nop"] >= 2 and feat["branch_likely"] == 0):
        for k in ("break_7_0", "mfhilo_2nop"):
            if feat[k]:
                signals.append(f"{k}={feat[k]}")
        return {"family": "kmc_or_sn64_asn64", "m2c_target": "mips-gcc-c", "confidence": "high", "signals": signals, "features": feat}

    if feat["trunc_ws"] > 0 or feat["lwc1_at"] > 0 or feat["branch_likely"] > 0 or feat["muls_delay_hoist"] > 0:
        for k in ("trunc_ws", "lwc1_at", "branch_likely", "muls_delay_hoist", "has_u32_to_fp", "has_fp_to_u32"):
            if feat[k]:
                signals.append(f"{k}={feat[k]}")
        return {"family": "gcc295_vr4300", "m2c_target": "mips-gcc-c", "confidence": "high", "signals": signals, "features": feat}

    if feat["mips3_64bit"] > 0:
        signals.append(f"mips3_64bit={feat['mips3_64bit']}")
        return {"family": "ido_mips3_or_asm", "m2c_target": "mips-ido-c", "confidence": "medium", "signals": signals, "features": feat}

    return {"family": "unknown_or_gcc", "m2c_target": "mips-gcc-c", "confidence": "low", "signals": signals, "features": feat}


def _read_elf_section(elf_path: str, section: str) -> bytes:
    with tempfile.TemporaryDirectory(prefix="fp_sec_") as tmpd:
        out_bin = os.path.join(tmpd, "sec.bin")
        subprocess.check_call(
            ["mips-linux-gnu-objcopy", "-O", "binary", "--only-section", section, elf_path, out_bin]
        )
        return open(out_bin, "rb").read()


def main():
    ap = argparse.ArgumentParser(description="Standalone N64 MIPS compiler & hand-ASM fingerprinter")
    src = ap.add_mutually_exclusive_group(required=True)
    src.add_argument("--rom", help="Big-endian .z64 ROM or raw binary file")
    src.add_argument("--elf", help="MIPS ELF or .o file")
    ap.add_argument("--offset", type=lambda x: int(x, 0), default=0, help="Byte offset into --rom (default: 0)")
    ap.add_argument("--size", type=lambda x: int(x, 0), default=0, help="Byte length to inspect (0 = to EOF)")
    ap.add_argument("--section", default=".text", help="ELF section name when using --elf (default: .text)")
    ap.add_argument("--window", type=lambda x: int(x, 0), default=0, help="Slide a window of SIZE bytes to map compiler zones across a segment")
    ap.add_argument("--json", action="store_true", help="Emit JSON output")
    args = ap.parse_args()

    if args.rom:
        data = open(args.rom, "rb").read()
        end = len(data) if args.size == 0 else args.offset + args.size
        blob = data[args.offset:end]
    else:
        blob = _read_elf_section(args.elf, args.section)

    blob = blob[: len(blob) & ~3]
    if args.window > 0:
        step = max(4, args.window & ~3)
        rows = []
        for off in range(0, len(blob), step):
            chunk = blob[off : off + step]
            if len(chunk) < 16:
                continue
            cw = struct.unpack(f">{len(chunk) // 4}I", chunk)
            r = classify_words(cw)
            rows.append({
                "offset": f"0x{args.offset + off:06x}",
                "size": f"0x{len(chunk):x}",
                "family": r["family"],
                "confidence": r["confidence"],
                "signals": r["signals"],
            })
        if args.json:
            print(json.dumps(rows, indent=2))
        else:
            for row in rows:
                print(f"  {row['offset']} (+{row['size']:>6s}): {row['family']:20s} [{row['confidence']:6s}] {', '.join(row['signals'])}")
        return

    words = struct.unpack(f">{len(blob) // 4}I", blob)
    res = classify_words(words)

    if args.json:
        print(json.dumps(res, indent=2))
    else:
        print(f"Family     : {res['family']} (confidence={res['confidence']}, m2c_target={res['m2c_target']})")
        print(f"Insns      : {res['features']['n_insns']} ({len(blob)} B)")
        print(f"Signals    : {', '.join(res['signals']) or '(none)'}")
        nz = {k: v for k, v in res["features"].items() if k != "n_insns" and v}
        print(f"Non-zero   : {nz}")


if __name__ == "__main__":
    main()
