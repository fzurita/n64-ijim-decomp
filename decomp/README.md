# `decomp/` — 100% Byte-Exact N64 C Decompilation

This directory contains the complete matching C decompilation of *Indiana Jones
and the Infernal Machine* (USA, N64):

- **2,439 / 2,439** C functions matched **100% byte-exact** (0 unmatched C functions)
- Consolidated **1:1 into 252 unified retail `.o` translation units** (`0` sliced groups, `0` `#undef` isolation walls)
- **3 authentic retail compilers**, locked to **6 build profiles**:
  1. **FSF GCC 2.95.1 (`gcc2951_w32_o2_r4k_asn64`):** all 2,276 Factor 5 engine, Sith, MusyX, and `libjpeg` functions (unmodified FSF GCC 2.95.1 codegen, host-ported to x86_64 via `../tools/compiler_patches/gcc2951_w32/`).
  2. **SGI IDO 5.3 (`ido53_o1_mul`, `ido53_o1_m3`, `ido53_o2_mul`, `ido53_o3_mul`):** all 130 precompiled Nintendo `libultra` functions.
  3. **KMC GCC 2.7.2 (`kmc_o3_asn64`):** all 33 precompiled `zlib` and `gsm` functions.
- **0 raw-integer `case` labels** across all 246 `switch` statements (1,640 canonical enum/define constants + 26 char literals)
- **0 `asm_hygiene_check.py --strict` failures**
- **0 copyrighted retail bytes in git:** IPL3, RSP microcode (`gspF5Indi_Naboo`), raw `.data`/`.rodata` tables, retail hand-written ASM islands, and compressed Volume 1 & Volume 2 assets are all extracted at build time from the user's retail `.z64`.

## Build & Verify

```bash
# 1. Extract assets, IPL3, and symbolic ROM data/ASM modules from your retail .z64:
make extract ROM="/path/to/Indiana Jones and the Infernal Machine (USA).z64"

# 2. Compile all 252 matched C TUs + extracted modules, link ELF, pack 32 MiB ROM, verify MD5 & byte diff:
make -j3 verify ROM="/path/to/Indiana Jones and the Infernal Machine (USA).z64"

# 3. Verify strict C hygiene (no inline asm workarounds in matched C):
make hygiene

# 4. Optional: disassemble all 205 extracted hand-ASM modules with rabbitizer into extracted/disasm/:
make disasm ROM="/path/to/Indiana Jones and the Infernal Machine (USA).z64"
```

## Directory Layout

| Path | Description |
|---|---|
| `src/` | 252 unified retail C translation units organized by subsystem (`audio/`, `fx/`, `gfx/`, `io/`, `math/`, `sith/`, `sys/`, `ui/`, `world/`, `musyx/`, `libultra/`, `libjpeg/`, `zlib/`) |
| `include/` | Shared C89 struct, enum, and function headers (LP64-safe via `F5_PTR` macros in `types.h`) |
| `linker/` | `ijim_rom.ld` (Main `0x40000400` + RS3D Overlay `0x41000000`) and `symbol_addrs.ld` |
| `config/` | Pure-metadata build recipes (`rom_extract_manifest.json`, `asset_codecs.json`) — zero ROM bytes |
| `tools/` | `extract_assets.py`, `pack_rom.py`, `sn64_cc_wrap.py`, `asm_hygiene_check.py`, `romforge/` |
| `extracted/` | *(gitignored)* Populated by `make extract` from the user's retail `.z64` |
| `build/` | *(gitignored)* Built `.o` objects, `ijim_game.elf`, and verified 32 MiB `ijim.z64` |
