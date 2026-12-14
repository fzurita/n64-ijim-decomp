#!/usr/bin/env python3
"""compare_o.py — Standalone N64 MIPS Object vs. Retail ROM Comparator.

Compares a compiled MIPS big-endian `.o` section against a target byte slice
from any `.z64` ROM (or against a second reference `.o` file). Computes:
  - Exact differing words (`dw`, masking relocation immediates/targets if desired)
  - Opcode-only match percentage (ignoring register/immediate differences)
  - Optional side-by-side MIPS disassembly diff (uses `rabbitizer` if installed)

Examples:
  python3 tools/matching_kit/compare_o.py --rom game.z64 --offset 0x1000 --size 0x120 --obj cand.o --section .main.text
  python3 tools/matching_kit/compare_o.py --ref-obj ref.o --obj cand.o --section .text --mask-relocs --diff 25
"""

import argparse
import os
import struct
import subprocess
import sys
import tempfile


def _extract_section(obj_path: str, section: str) -> bytes:
    with tempfile.TemporaryDirectory(prefix="cmpo_") as tmpd:
        out_bin = os.path.join(tmpd, "sec.bin")
        subprocess.check_call(
            ["mips-linux-gnu-objcopy", "-O", "binary", "--only-section", section, obj_path, out_bin]
        )
        return open(out_bin, "rb").read()


def _opcode_key(w: int) -> tuple:
    op = (w >> 26) & 0x3F
    if op == 0x00:
        return (op, w & 0x3F)
    if op == 0x01:
        return (op, (w >> 16) & 0x1F)
    if op == 0x11:
        rs = (w >> 21) & 0x1F
        return (op, rs, w & 0x3F if rs in (16, 17, 20, 21) else 0)
    return (op,)


def _mask_reloc(w: int) -> int:
    """Zero out J/JAL 26-bit target or 16-bit immediate when comparing unlinked .o vs linked ROM."""
    op = (w >> 26) & 0x3F
    if op in (0x02, 0x03):  # j / jal
        return w & 0xFC000000
    if op in (0x0F, 0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x31, 0x35, 0x39, 0x3D):
        # lui / addiu / ori / load / store (mask low 16 bits for relocatable %hi/%lo)
        return w & 0xFFFF0000
    return w


def _disasm_word(w: int, vram: int) -> str:
    try:
        import rabbitizer
        return rabbitizer.Instruction(w, vram=vram).disassemble()
    except ImportError:
        return f"0x{w:08x}"


def main():
    ap = argparse.ArgumentParser(description="Standalone N64 MIPS .o vs ROM/reference comparator")
    ref = ap.add_mutually_exclusive_group(required=True)
    ref.add_argument("--rom", help="Retail big-endian .z64 ROM")
    ref.add_argument("--ref-obj", help="Reference .o file")
    ap.add_argument("--offset", type=lambda x: int(x, 0), default=0, help="Byte offset in --rom")
    ap.add_argument("--size", type=lambda x: int(x, 0), default=0, help="Byte size in --rom (0 = match --obj size)")
    ap.add_argument("--vma", type=lambda x: int(x, 0), default=0, help="Base VRAM for disassembly display")
    ap.add_argument("--obj", required=True, help="Candidate compiled .o file")
    ap.add_argument("--section", default=".text", help="ELF section to compare (default: .text)")
    ap.add_argument("--mask-relocs", action="store_true", help="Mask J/JAL targets and 16-bit immediates when comparing unlinked .o vs linked ROM")
    ap.add_argument("--diff", type=int, default=20, help="Max differing instructions to print (default: 20)")
    args = ap.parse_args()

    cand = _extract_section(args.obj, args.section)
    if args.rom:
        rom = open(args.rom, "rb").read()
        sz = args.size if args.size > 0 else len(cand)
        target = rom[args.offset : args.offset + sz]
    else:
        target = _extract_section(args.ref_obj, args.section)

    n_t = len(target) // 4
    n_c = len(cand) // 4
    n_min = min(n_t, n_c)
    t_words = struct.unpack(f">{n_t}I", target[: n_t * 4])
    c_words = struct.unpack(f">{n_c}I", cand[: n_c * 4])

    dw = abs(n_t - n_c)
    op_match = 0
    diffs = []
    for i in range(n_min):
        tw, cw = t_words[i], c_words[i]
        same = (_mask_reloc(tw) == _mask_reloc(cw)) if args.mask_relocs else (tw == cw)
        if not same:
            dw += 1
            if len(diffs) < args.diff:
                diffs.append((i * 4, tw, cw))
        if _opcode_key(tw) == _opcode_key(cw):
            op_match += 1

    n_max = max(n_t, n_c, 1)
    exact_pct = 100.0 * (n_max - dw) / n_max
    op_pct = 100.0 * op_match / n_max
    print(f"target={len(target)} B ({n_t} words)  cand={len(cand)} B ({n_c} words)")
    print(f"dw={dw}  exact={exact_pct:.2f}%  opcode={op_pct:.2f}%  mask_relocs={args.mask_relocs}")

    if diffs:
        print("\nFirst differing instructions:")
        for off, tw, cw in diffs:
            vram = args.vma + off
            print(f"  +0x{off:04x} ({vram:08x}): target=[{tw:08x}] {_disasm_word(tw, vram):32s} | cand=[{cw:08x}] {_disasm_word(cw, vram)}")
    elif dw == 0:
        print("MATCH: 100.00% (dw=0)")

    sys.exit(0 if dw == 0 else 1)


if __name__ == "__main__":
    main()
