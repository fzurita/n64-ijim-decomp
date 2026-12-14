# `tools/` — Reusable N64 Decompilation & Matching Toolkit

Everything in `tools/` is 100% standalone and reusable across future Nintendo 64
matching decompilation, Factor 5 engine archaeology, and porting projects. See
[`docs/PLAYBOOK_NEW_ROM.md`](../docs/PLAYBOOK_NEW_ROM.md) for the full workflow.

## Contents

| Path | Purpose |
|---|---|
| `setup_toolchain.sh` | Automated installer that fetches and builds all three authentic retail compilers from public upstream sources with MD5 verification: FSF **GCC 2.95.1** (patched), **IDO 5.3** (`Emill/ido-static-recomp`), and **KMC GCC 2.7.2** (`decompals/mips-gcc-2.7.2`). |
| `requirements.txt` | Pinned Python dependencies (`rabbitizer`, `pyelftools`). |
| `compiler_patches/gcc2951_w32/` | **Active Factor 5 host-port patch:** 7-file, 149-line pure host-porting patch so unmodified FSF GCC 2.95.1 (`mips-elf`) compiles on modern Linux x86_64 (GCC 14) and emits **100% byte-identical MIPS assembly** to 32-bit Win32 `cc1.exe`. Includes `BUILD.md` documenting the critical `-fwrapv -fno-strict-aliasing` host build requirement. |
| `compiler_patches/fpfix/` | Historical GCC 2.95.2 LP64 floating-point constant-pool patch (retained for provenance/reference). |
| `m2c/` | `ijim_patches.patch` (7 curated commits over upstream `Matt-Kempster/m2c@c632946b` adding branch-likely delay splits, GCC 2.95 float/double bitcast patterns, autostruct, switch-label deferral, and `--detect-compiler`) + `setup_m2c.sh` installer. |
| `matching_kit/fingerprint_rom.py` | Standalone big-endian MIPS compiler & hand-ASM fingerprinter for **any** N64 `.z64` ROM or ELF (single-span or `--window` zone scan). |
| `matching_kit/compare_o.py` | Standalone MIPS `.o` vs. retail ROM (or reference `.o`) comparator computing `dw`, opcode match %, relocation masking, and side-by-side `rabbitizer` diff. |
| `matching_kit/decomp_audit.py` | Standalone C decompilation code-quality & switch-statement auditor (raw-int `case` labels, `undefined*`, `pad_XX`, `goto block_N`, untyped pointer casts, TBAA field casts, mid-file `extern`s). |

## Quick Examples

### Install the 3 N64 Compilers (Native Linux without Docker)

```bash
sudo apt-get install -y binutils-mips-linux-gnu bison build-essential curl flex patch python3-venv texinfo
bash tools/setup_toolchain.sh ./.toolchain 3
export IJIM_TOOLCHAIN_DIR="$PWD/.toolchain"
```

### Install Patched `m2c`

```bash
bash tools/m2c/setup_m2c.sh
# Ready in tools/m2c/src/
```

### Fingerprint Compiler Zones in Any N64 ROM

```bash
python3 tools/matching_kit/fingerprint_rom.py \
  --rom path/to/game.z64 --offset 0x1000 --size 0x44800 --window 0x8000
```

### Score a Candidate `.o` Against a Retail ROM Slice

```bash
python3 tools/matching_kit/compare_o.py \
  --rom path/to/game.z64 --offset 0x1000 --size 0x120 \
  --obj build/cand.o --section .main.text --mask-relocs --diff 20
```

### Audit C Decompilation Cleanliness & Switch Constants

```bash
python3 tools/matching_kit/decomp_audit.py decomp/src/matching
```
