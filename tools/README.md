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
| `permuter/setup_permuter.sh` | Installer for pinned upstream `simonlindholm/decomp-permuter` (`860b6d95`) into `tools/permuter/src/`. |
| `matching_kit/fingerprint_rom.py` | Standalone big-endian MIPS compiler & hand-ASM fingerprinter for **any** N64 `.z64` ROM or ELF (single-span or `--window` zone scan). |
| `matching_kit/compare_o.py` | Standalone MIPS `.o` vs. retail ROM (or reference `.o`) comparator computing `dw`, opcode match %, relocation masking, and side-by-side `rabbitizer` diff. |
| `matching_kit/micro_permuter.py` | Standalone **guided C micro-permuter & greedy beam-search hill-climber** (34 semantics-preserving C mutation families: declaration-order swaps, temp split/inline, ternary/branch inversion, loop rewrites, FP reassociation, SSA collapse, 8-byte frame nudges, diff-hotspot targeting, and `PERM_BEGIN`/`PERM_END` scoped blocks). |
| `matching_kit/hill_climb_batch.py` | Parallel multi-worker batch driver running Stage 1 multi-profile sweeps, Stage 2 `micro_permuter.py` beam-search hill-climbing, and optional Stage 3 `decomp-permuter` AST search over a JSON manifest or `<name>.c`+`<name>.s/.o` directory. |
| `matching_kit/setup_permuter.py` | Standalone `decomp-permuter` workspace stager & runner (`base.c`, `target.o`, `compile.sh`, `settings.toml`) wired to `decomp/tools/sn64_cc_wrap.py` from any `.s`, `.o`, or `.z64` ROM slice. |
| `matching_kit/regalloc_explain.py` | GCC 2.95 `local-alloc.c` / `global.c` register-allocation priority (`floor_log2(refs)*refs*10000/live_len`) swap explainer and flip-delta calculator. |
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

### Hill-Climb a Near-Miss C Function with `micro_permuter.py`

```bash
python3 tools/matching_kit/micro_permuter.py \
  --cand cand.c --rom path/to/game.z64 --offset 0x1000 --size 0x120 \
  --profile gcc2951_w32_o2_r4k_asn64 -I decomp/include \
  --hillclimb 3 --beam 2 --mask-relocs
```

### Batch Hill-Climb a Directory or JSON Manifest of WIPs

```bash
python3 tools/matching_kit/hill_climb_batch.py \
  --dir ./wip_pairs --out-dir ./hc_out \
  --profiles gcc2951_w32_o2_r4k_asn64 -j 3 --rounds 3 --beam 2
```

### Install & Run `decomp-permuter` on Any Function

```bash
bash tools/permuter/setup_permuter.sh
python3 tools/matching_kit/setup_permuter.py \
  --cand cand.c --target-asm target.s --func my_func \
  --profile gcc2951_w32_o2_r4k_asn64 --work-dir ./perm_work/my_func \
  --run --timeout 60 -j 3 --out matched.c
```

### Solve GCC 2.95 Register-Allocation Priority Flip Deltas

```bash
python3 tools/matching_kit/regalloc_explain.py --calc --refs 4 --len 18 --target-pri 6250
```
