#!/usr/bin/env python3
"""ipl3acq1 RUNG-C — Python ports of the two acquired N64 boot checksum algorithms.

1. rom_header_checksum(): the IPL3-computed ROM checksum (header 0x10..0x17),
   ported from the acquired decompals/N64-IPL ipl3.s `checksum_loop`
   (non-X103 branch == 6102/7101 family, ROM_CHECKSUM_MAGIC 0x5D588B65).
   IPL3 remaps the cart window through the PI DOM1 bias registers (0xa4600000)
   so the entry PC (KSEG0 0x80000400 for IJIM) reads ROM file offset 0x400;
   the loop then covers 1 MiB from there.

2. pif_ipl3_checksum(): the PIF/IPL2 checksum over the 4 KiB bootcode span
   (file 0x40..0x1000, 1008 words), ported from jago85/PifChecksum.c (MIT).
   Result is what the CIC chip must hold for the given seed.

Both are pure re-implementations from acquired SOURCE TEXT (network law: nothing
acquired was ever executed).  C shifts are emulated with x86 mod-32 semantics
(rotl/rotr helpers) since the C source shifts by (32 - shift).

Verification target: retail IJIM USA header
0x10=0xaf9dcc15 0x14=0x1a723d88, CIC seed 0x3f3f (6102 family).
"""
import sys

M = 0xFFFFFFFF
ROM_MAGIC = 0x5D588B65          # non-X103 ROM_CHECKSUM_MAGIC (ipl3.s L10)
PIF_MAGIC = 0x6C078965          # MAGIC_NUMBER (PifChecksum.c L30)


def rotl(x, s):
    s &= 31
    return ((x << s) | (x >> (32 - s))) & M if s else x


def rotr(x, s):
    s &= 31
    return ((x >> s) | (x << (32 - s))) & M if s else x


def rom_header_checksum(rom, start_off, seed, magic=ROM_MAGIC):
    """IPL3 checksum_loop port (non-X103).  Returns (chk1, chk2)."""
    v0 = (seed * magic + 1) & M
    a3 = t2 = t3 = s0 = a2 = t4 = v0
    for i in range(0x100000 // 4):
        w = int.from_bytes(rom[start_off + i * 4:start_off + i * 4 + 4], "big")
        v1 = (a3 + w) & M
        if v1 < a3:                       # bgeu v1,a3,1f / addiu t2,+1
            t2 = (t2 + 1) & M
        sh = w & 0x1F
        rot = rotl(w, sh)                 # sllv|srlv about 32-sh
        a3 = v1
        t3 ^= w
        s0 = (s0 + rot) & M
        if a2 < w:                        # bgeu a2,v0,2f -> fallthrough path
            a2 = ((a3 ^ w) ^ a2) & M
        else:
            a2 = (a2 ^ rot) & M
        t4 = (t4 + (w ^ s0)) & M
    chk1 = ((a3 ^ t2) ^ t3) & M
    chk2 = ((s0 ^ a2) ^ t4) & M
    return chk1, chk2


def _cf(a0, a1, a2):
    """jago85 ChecksumFunction.  All args masked to uint32 (C call-site
    conversions, e.g. `1007 - loop` == 0xFFFFFFFF at loop=1008, must wrap
    BEFORE the 64-bit multiply)."""
    a0 &= M
    a1 &= M
    a2 &= M
    if a1 == 0:
        a1 = a2
    prod = a0 * a1
    diff = (((prod >> 32) & M) - (prod & M)) & M
    return a0 if diff == 0 else diff


def pif_ipl3_checksum(read, seed):
    """jago85 PifChecksum port.  read(off) -> u32 at byte-offset off from the
    bootcode start (file 0x40).  Returns (high, low) as jago prints them."""
    init = (PIF_MAGIC * (seed & 0xFF) + 1) & M
    init ^= read(0)
    buf = [init] * 16
    data_index = 0
    loop = 0
    data = read(0)
    while True:
        loop += 1
        data_last = data
        data = read(data_index)
        data_index += 4
        data_next = read(data_index)

        buf[0] = (buf[0] + _cf(1007 - loop, data, loop)) & M          # 120c
        buf[1] = _cf(buf[1], data, loop)                               # 1228
        buf[2] ^= data
        buf[3] = (buf[3] + _cf((data + 5) & M, PIF_MAGIC, loop)) & M  # 124c
        if data_last < data:                                           # 1260
            buf[9] = _cf(buf[9], data, loop)
        else:
            buf[9] = (buf[9] + data) & M

        sh = data_last & 0x1F                                          # 128c
        s5 = rotr(data, sh)
        buf[4] = (buf[4] + s5) & M
        buf[7] = _cf(buf[7], rotl(data, sh), loop)                     # 12bc

        if data < buf[6]:                                              # 12d0
            buf[6] = ((buf[3] + buf[6]) & M) ^ ((data + loop) & M)
        else:
            buf[6] = ((buf[4] + data) & M) ^ buf[6]

        sh2 = data_last >> 27                                          # 1300
        s2 = rotl(data, sh2)
        buf[5] = (buf[5] + s2) & M
        buf[8] = _cf(buf[8], rotr(data, sh2), loop)                    # 1330

        if loop == 1008:                                               # 133c
            break
        sum_ = _cf(buf[15], s2, loop)                                  # 134c
        sh3 = data >> 27
        buf[15] = _cf(sum_, rotl(data_next, sh3), loop)                # 136c
        sum_ = _cf(buf[14], s5, loop)                                  # 1380
        sh4 = data & 0x1F
        a3t = rotr(data, sh4)
        buf[14] = _cf(sum_, rotr(data_next, sh4), loop)                # 13a0
        sh5 = data_next & 0x1F                                         # 13a8+
        buf[13] = (buf[13] + a3t + rotr(data_next, sh5)) & M
        buf[10] = _cf((buf[10] + data) & M, data_next, loop)           # 13e8
        buf[11] = _cf(buf[11] ^ data, data_next, loop)                 # 1400
        buf[12] = (buf[12] + (buf[8] ^ data)) & M                      # 1408

    b = [buf[0]] * 4
    for loop in range(16):                                             # 144c..
        d = buf[loop]
        b[0] = (b[0] + rotr(d, d & 0x1F)) & M
        if d < b[0]:
            b[1] = (b[1] + d) & M
        else:
            b[1] = _cf(b[1], d, loop)
        t = (d & 0x02) >> 1
        s = d & 0x01
        if t == s:
            b[2] = (b[2] + d) & M
        else:
            b[2] = _cf(b[2], d, loop)
        if s == 1:
            b[3] ^= d
        else:
            b[3] = _cf(b[3], d, loop)
    sum_ = _cf(b[0], b[1], 16)                                        # 1510
    tmd = b[3] ^ b[2]
    checksum = ((sum_ << 32) | tmd) & 0xFFFFFFFFFFFF
    return (checksum >> 32) & M, checksum & M


def main():
    import hashlib
    rom_path = sys.argv[1] if len(sys.argv) > 1 else \
        "Indiana Jones and the Infernal Machine (USA).z64"
    rom = open(rom_path, "rb").read()
    hdr1 = int.from_bytes(rom[0x10:0x14], "big")
    hdr2 = int.from_bytes(rom[0x14:0x18], "big")
    entry = int.from_bytes(rom[0x08:0x0c], "big")
    # SEED-BYTE SPLIT (verified via Dragorn421/n64checksum notes + live match):
    # the 16-bit CIC seed 0x3F3F splits — HIGH byte (0x3F) seeds the IPL3->ROM
    # header checksum ($s6), LOW byte (0x3F) seeds the PIF/IPL3 checksum.
    seed = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x3F3F
    print(f"retail header: chk1={hdr1:08x} chk2={hdr2:08x} entry={entry:08x} "
          f"seed={seed:04x}")

    for start in (0x400, 0x1000):
        c1, c2 = rom_header_checksum(rom, start, (seed >> 8) & 0xFF)
        hit = "MATCH" if (c1 == hdr1 and c2 == hdr2) else "no"
        print(f"  rom_header_checksum(start=0x{start:04x}, seed_hi={(seed >> 8) & 0xFF:#04x}) = "
              f"{c1:08x} {c2:08x}  -> {hit}")

    ipl3 = rom[0x40:0x1000]
    rd = lambda off: int.from_bytes(ipl3[off:off + 4], "big") \
        if off + 4 <= len(ipl3) else 0
    hi, lo = pif_ipl3_checksum(rd, seed)
    print(f"  pif_ipl3_checksum(seed={seed:04x}) = 0x{hi:04X} {lo:08X} "
          f"(value the CIC must hold)")
    print(f"  ipl3 window md5 {hashlib.md5(ipl3).hexdigest()}")


if __name__ == "__main__":
    main()
