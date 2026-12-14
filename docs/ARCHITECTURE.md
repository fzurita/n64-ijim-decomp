# Architecture Overview

`n64-ijim-decomp` organizes all three native/matching workflows around a **single
canonical source of truth**: the 100% byte-exact N64 C decompilation in
`decomp/` and the user's legally obtained retail `.z64` ROM (`MD5:
70de1eab508596b6bbefd168b5d07194`).

```
  Retail .z64 (user-supplied, MD5 70de1eab508596b6bbefd168b5d07194)
        │
        ▼  make -C decomp extract
  decomp/extracted/  (assets, IPL3, symbolic data & hand-ASM slices — gitignored)
        │
        ▼  make -C decomp verify   (GCC 2.95.1 + IDO 5.3 + KMC 2.7.2 + MIPS ld)
  ├── decomp/build/ijim.z64        (32 MiB retail ROM — 0 differing bytes!)
  └── decomp/build/ijim_game.elf   (ELF32-BE with all 7,191 retail symbols)
        │
        ├──────────────────────────────┐
        ▼                              ▼
  pc_port/ (Source-Level Port)    recomp/ (Static Recompilation Port)
  • Compiles 252 decomp C TUs     • Patched N64Recomp + deterministic passes
    directly to native x86_64     • Generates recomp/gen/recomp/ijim_game.c
  • 37 minimal LP64 overlays      • Custom C substrate (CPU/RSP/PI/VI/SI/fibers)
  • Sparse 32-bit guest VA mirror • paraLLEl-RDP + Granite Vulkan renderer
  • HLE OS/threads/audio/COG VM   • SDL3 + Dear ImGui interactive front-end
  • RT64 + Factor 5 Naboo GBI HLE
```

## Retail Memory Map (`decomp/linker/ijim_rom.ld`)

| Segment | Guest VMA | ROM File Offset | Size | Contents |
|---|---|---|---|---|
| N64 Header | — | `0x000000` | `0x40` (64 B) | Big-endian header (`NIJE`, LibUltra 2.0D `0x00001444`, entry `0x80000400`) |
| CIC-6102 IPL3 | `0xA4000040` | `0x000040` | `0xFC0` (4,032 B) | Extracted at build time from user's ROM |
| `.main.text` | `0x40000400` | `0x001000` | `0x44800` (280,576 B) | Core Factor 5 engine, MusyX audio runtime, RSP microcode (`0x400371B0`), Nintendo `libultra` |
| `.main.data` | `0x40044C00` | `0x045800` | `0x8430` (33,840 B) | Main initialized data & rodata |
| `.ovl.text` | `0x41000000` | `0x04DC30` | `0xB49B0` (739,760 B) | RS3D overlay: Sith engine/AI/COG/world/gameplay, UI/frontend, `libjpeg`, `zlib`, GSM audio |
| `.ovl.data` | `0x410B49B0` | `0x1025E0` | `0x9CB0` (40,112 B) | Overlay initialized data & rodata |
| Volume 1 (`data`) | — | `0x10C290` | `0x1EF1090` (~32.4 MiB) | Factor 5 compressed level/texture/audio filesystem (recompressed from raw assets by `pack_rom.py`) |
| Volume 2 (`dbg_font`) | — | `0x1FFD320` | `0x750` (1,872 B) | Uncompressed debug font archive |

## Zero-Copyright-In-Git Design

Unlike older N64 decomp layouts that commit retail IPL3 assembly, raw `.data`
`.word` dumps, or disassembled retail hand-ASM blobs, `decomp/` stores only:
1. Human-authored C sources (`decomp/src/matching/**`) and headers (`decomp/include/`).
2. Pure-metadata extraction recipes (`decomp/config/rom_extract_manifest.json`
   and `decomp/config/asset_codecs.json`) containing **zero** ROM bytes, strings,
   or instructions.

`make -C decomp extract ROM=...` slices the exact IPL3, RSP microcode, raw data
sections, hand-written assembly islands, and uncompressed game assets out of the
user's retail `.z64` at build time, while preserving **7,191 / 7,191** ELF
symbols identically in `decomp/build/ijim_game.elf`.
