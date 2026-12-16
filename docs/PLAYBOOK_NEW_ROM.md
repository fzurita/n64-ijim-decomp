# Playbook: Decompiling & Porting a New N64 ROM End-to-End

This guide distills the complete, battle-tested methodology used to take
*Indiana Jones and the Infernal Machine* (N64) from a raw retail `.z64` to:
1. **100% byte-exact matching C** (2,439 / 2,439 functions, 252 unified retail `.o` TUs),
2. a **native 64-bit source-level PC port** (`pc_port`, ~670× RT stub + RT64 rendering), and
3. a **static recompilation port** (`recomp`, N64Recomp + paraLLEl-RDP).

Another developer or AI agent can follow these exact phases to repeat the
process on another Nintendo 64 ROM (especially Factor 5 titles like *Rogue
Squadron* or *Battle for Naboo*, or any IDO / GCC / KMC / SN64 N64 game).

---

## Phase 0: Ground-Truth Oracle & ROM Forensics (Before Writing Any Port Code)

Never debug a decompilation or PC port by guesswork. Set up two foundations first:

1. **External hardware-accurate oracle (Ares):**
   - Keep a read-only checkout of [Ares](https://github.com/ares-emulator/ares) and build an out-of-tree headless observer that dumps:
     - Presented VI frames (RGB24/PNG + checksums keyed by VI swap ordinal),
     - RDRAM snapshots at known boot/gameplay milestones, and
     - Deterministic recorded controller input scripts (`vi_frame -> buttons, stick_x, stick_y`).
   - Always key cross-emulator comparisons by **presented VI frame ordinal**, never raw CPU tick counts (pacing legitimately shifts when you cure scheduling bugs).
2. **ROM binary map & extraction layout:**
   - Verify your retail ROM's endianness (`.z64` big-endian) and pin its exact MD5/SHA-1.
   - Map the boot header (`0x00..0x40`), CIC IPL3 (`0x40..0x1000`), code/data/BSS segments (`EntryPoint`, main segment, any dynamic overlays), RSP microcode blobs, and game filesystem archives.
   - **Design for build-time extraction from Day 1:** Never commit retail IPL3, RSP microcodes, raw `.data`/`.rodata` dumps, retail hand-written ASM, or game assets to git. Store only pure-metadata JSON manifests (section offsets, symbol names, compression recipes) and slice everything out of the user's retail `.z64` during `make extract` (see `decomp/tools/extract_assets.py` and `decomp/config/rom_extract_manifest.json`).

---

## Phase 1: Compiler Archaeology FIRST (Saves Weeks of Wasted Matching)

**The #1 mistake in N64 decompilation is starting mass C matching before proving the exact retail compiler and assembler.** If your compiler's constant folding, scheduler, or assembler pseudo-instruction expansion differs even slightly from retail, you will waste weeks fighting "impossible" functions that are actually toolchain bugs.

### Step 1.1 — Fingerprint the ROM's compiler zones
Run the standalone fingerprinter across the code segments:

```bash
python3 tools/matching_kit/fingerprint_rom.py \
  --rom game.z64 --offset 0x1000 --size 0x100000 --window 0x8000
```

Look for these unmistakable retail hardware/codegen markers:
- **SGI IDO 5.3 / 7.1 (`libultra` & Nintendo-era games):** `mtc1; nop` / `mfc1; nop` delay patterns, MIPS III 64-bit instructions (`ld`/`sd`/`daddu`) inside `libultra`, `cfc1` rounding mode toggles around `cvt.w.s` (instead of `trunc.w.s`), `-Wab,-r4300_mul` mul-hazard NOPs.
- **GCC 2.95.x (`mips-elf`, Factor 5 games):** native `trunc.w.s` without `cfc1`, `lui $at` + `lwc1` constant pools, branch-likely (`beql`/`bnel`), `mul.s` hoisted before branch+`nop`, specific `u32 <-> float` conversion idioms (`bgez` + `cvt.d.w`; `c.le.s` + `trunc.w.s` + `lui 0x8000; or`).
- **KMC GCC 2.7.2 / SN64 (`zlib`, `gsm`, mid-era 3rd-party games):** `mfhi`/`mflo` followed by 2 NOPs, `break 7, 0` (`0x0007000D`) instead of GNU `gas` `break 7` (`0x000001CD`) on `divu`/`remu` divide-by-zero checks.
- **Hand-written MIPS ASM:** COP0 (`mfc0`/`mtc0`/`eret`), `CACHE` instructions, `$k0`/`$k1` usage, `bltzal`/`bgezal` links, odd single-precision FPRs, or non-standard stack frames (e.g., exception handlers, `bcopy`/`bzero`/`bcmp`, custom bytecode VMs).

### Step 1.2 — Verify host-porting fidelity of 1990s compilers on 64-bit Linux
When building 1990s 32-bit compilers (like GCC 2.95.1) natively on modern 64-bit Linux (GCC 14), **check these four traps immediately** (see `docs/FACTOR5_COMPILER.md` and `tools/compiler_patches/gcc2951_w32/`):
1. **32-bit `HOST_WIDE_INT`:** 32-bit Win32/Linux retail compilers folded RTL constants in 32 bits; an unpatched LP64 build widens `HOST_WIDE_INT` to 64 bits and diverges on bitmasks/shifts.
2. **Host `-fwrapv -fno-strict-aliasing`:** Modern GCC 14 miscompiles 1999 `gcc/cse.c:5884` (`-INTVAL(const_arg1) >= 0`) on `0x80000000`, turning `addu` into `subu` unless `cc1` itself is compiled with `-fwrapv -fno-strict-aliasing`!
3. **`-0.0f` constant pools:** LP64 `CONST_DOUBLE` extraction macros must not shadow `union real_extract u;` or `-0.0f` silently becomes `+0.0f`.
4. **Assembler post-processing (`decomp/tools/sn64_cc_wrap.py`):** Check whether retail used SN Systems `asn64` (`cop1` delay NOPs, `li.s`/`li.d` → `.rodata` constant pools, non-hoisted `divu`/`remu` macros).

**Validation rule:** Pick 20–30 diverse functions (float math, switches, loops, 64-bit ints, bitfields) and verify you hit `dw=0` across all of them with a single clean compiler profile *before* scaling up.

---

## Phase 2: Iterative Matching Loop & the Pure-C Law

### Step 2.1 — Two-tier build regime
Keep the ROM **100% byte-exact at every single commit**:
- **Tier 1 (Matched C):** Compiles to `dw=0` (`0` differing words + matching `.rodata` + `asm_hygiene_check.py --strict` PASS) and links directly into the built ROM.
- **Tier 2 (Unmatched / WIP):** Retail bytes extracted at build time stay linked into the ROM until a candidate reaches `dw=0`.

### Step 2.2 — Candidate generation workflow (most effective order)
1. **Recognize known libraries first:** `libultra`, `zlib`, `libjpeg`, `MusyX`, `newlib`/`libc` — match against clean open-source equivalents (`ultralib`, upstream `zlib`/`libjpeg`) to eliminate hundreds of functions rapidly and establish exact library compiler flags.
2. **Initial lift with patched `m2c`:** Install `bash tools/m2c/setup_m2c.sh` (includes 7 MIPS improvements: branch-likely delay splits, GCC 2.95 float bitcasts, autostruct, switch-label deferral).
3. **Compile & score with `sn64_cc_wrap.py` + `compare_o.py`:**
   ```bash
   python3 decomp/tools/sn64_cc_wrap.py --profile=gcc2951_w32_o2_r4k_asn64 -I include cand.c -o cand.o
   python3 tools/matching_kit/compare_o.py --rom game.z64 --offset 0x... --size 0x... --obj cand.o --mask-relocs
   ```
4. **Automated hill-climbing & `decomp-permuter` (for near-misses `dw=1..20`):**
   - Run the guided 34-family C micro-permuter & greedy beam-search hill-climber (`micro_permuter.py`, supporting `PERM_BEGIN`/`PERM_END` scoped blocks and automatic diff-hotspot window targeting):
     ```bash
     python3 tools/matching_kit/micro_permuter.py \
       --cand cand.c --rom game.z64 --offset 0x... --size 0x... \
       --profile gcc2951_w32_o2_r4k_asn64 -I decomp/include \
       --hillclimb 3 --beam 2 --mask-relocs
     ```
   - Sweep a backlog of WIPs in parallel with `tools/matching_kit/hill_climb_batch.py` (Stage 1 multi-profile sweep → Stage 2 `micro_permuter` hill-climb → optional Stage 3 `decomp-permuter`).
   - For stubborn register-allocation / scheduling puzzles, install pinned upstream `decomp-permuter` (`bash tools/permuter/setup_permuter.sh`) and stage/run any function in one command via `tools/matching_kit/setup_permuter.py --run --timeout 60 -j 3`.
   - Use `tools/matching_kit/regalloc_explain.py` to solve exact GCC 2.95 `refs` / `live_len` priority flip deltas (`pri = floor_log2(refs) * refs * 10000 // live_len`).
   - Manual steering levers when guiding the permuter:
     - Local variable declaration order (affects GCC `local-alloc` / `global` tie-breaks).
     - Expression nesting vs. explicit temp lifetimes (controls `refs` and `live_len`).
     - Struct field signedness (`u16` vs `s16`, `u8` vs `s8`) and array indexing vs. pointer increment (`p++` vs `p[i]`).
     - Delay-slot / branch-inversion shapes (`if (!cond)` vs `if (cond)`, `do { ... } while` vs `while`).
     - GCC 2.95 `-fstrict-aliasing` TBAA barriers (when retail reloads a field or emits `sw $zero` instead of `swc1`, a cast like `*(u32 *)&x = 0` matches the original alias class).
5. **Enforce the Pure-C Law (`decomp/tools/asm_hygiene_check.py --strict`):**
   - Ban inline asm instructions, scheduling fences (`__asm__("")`), `register` pinning, and fake `volatile` optimizer defeats inside function bodies.
   - Only allow genuine compiler-intrinsic inline wrappers (e.g., `decomp/include/f5_fpu_intrinsics.h` for bare `sqrt.s` / `abs.s` where GCC 2.95's `sqrtf()` emits an `errno` branch).

---

## Phase 3: Consolidation, Typing, Naming & Code Cleanup

Once functions match byte-identically, raw decompiler output is still ugly and fragile. Run these structured cleanup passes (verifying byte-exact `.o` hashes after EVERY file):

1. **Consolidate into 1:1 retail `.o` translation units:**
   - Group adjacent functions that share static helpers, `.rodata` pools, or compiler profiles into their true retail `.c` files — eliminate per-function slicing and `#undef` macro walls.
2. **Unify shared structs & real C89 unions:**
   - Replace per-function padded typedefs with canonical headers (`decomp/include/*_types.h`).
   - Eliminate all `undefined*` types, `pad_XX` accesses, `goto block_N` labels, mid-file `extern`s, and untyped `*(T *)(ptr + 0xNN)` casts.
   - Model overlapping variant payloads with named C89 `union`s (GCC 2.95.1 does not support C11 anonymous unions).
3. **Evidence-based naming ladder:**
   - Rank evidence strictly: (1) retail debug strings / symbol tables, (2) matched SDK/library headers (`libultra`, `zlib`, `libjpeg`, `MusyX`), (3) sibling PC/console ports or open-source engine references — **always verifying N64 behavior first** (see `docs/SITH_N64_VS_PC.md` for enums that differ on N64!), (4) dataflow/call-graph semantics.
   - Never leave placeholder `func_80XXXXXX` or `field_0xNN` names once behavior is known.
4. **Replace all raw-integer `switch` cases with named enums:**
   - Ground UI/menu/state switches directly against decoded retail string tables from the ROM's filesystem.
   - Track progress continuously with `python3 tools/matching_kit/decomp_audit.py <src_dir>`.

---

## Phase 4A: Native Source-Level PC Port (`pc_port` Architecture)

If you have high/100% C coverage, compiling the matched C directly to native 64-bit x86_64/ARM64 yields a fast, readable, maintainable native PC port:

1. **32-bit guest VA mirror + `F5_PTR` (do NOT inflate guest structs to 64-bit pointers!):**
   - Keep pointer fields inside guest structs as `u32` handles and dereference them through `F5_PTR(addr, T)` (see `docs/LP64_PORTING.md` and `decomp/include/types.h`).
   - Map a sparse physical memfd into KUSEG (`0x40000000`), KSEG0 (`0x80000000`), and KSEG1 (`0xA0000000`) (`pc_port/src/pc_guestmem.c`).
   - Convert big-endian ROM data segments to host-endian at load time (`pc_port/src/loader/pc_loader.c`) using ELF/DWARF struct layout metadata (`pc_port/tools/gen_data_layout.py`).
   - **Audit for LP64 sign-extension bugs:** Scan compiled host `.o` files with `objdump -d` for `movslq` / `cltq` on guest addresses (`0x80xxxxxx` sign-extended to `0xFFFFFFFF80xxxxxx` causes immediate crashes).
2. **Keep `decomp/` untouched via minimal tagged overlays (`pc_port/src/matched_compat/`):**
   - Compile matched TUs directly from `decomp/src/matching/` by default.
   - Only override the small subset of files needing host endianness/LP64/ABI adjustments, tagging every modified line (`[pc_port LP64]`, `[pc_port LE]`, `[pc_port ABI]`) so 3-way merges stay effortless.
3. **HLE OS, fiber threads & deterministic virtual-tick pacing:**
   - Replace hand-written ASM `libultra` OS threads with cooperative/fiber host threads (`pc_port/src/hle/pc_hle_thread.c`) driven by a **virtual tick clock** (no wall-clock sleeps during automated testing!).
   - Result: 140 virtual seconds execute in ~0.21s (~670× realtime), enabling 5-run determinism gates and 4 MiB / 8 MiB testing in under 2 seconds.
4. **Graphics via RT64 + custom microcode HLE:**
   - Vendor pinned upstream RT64 with clean numbered patches (`pc_port/tools/vendor_rt64.sh`).
   - For custom RSP microcodes (like Factor 5's `gspF5Indi_Naboo`), **verify every GBI command directly against disassembled retail IMEM/DMEM** (never trust emulator ports blindly!) and validate offline captured frames pixel-by-pixel against Ares gold captures.

---

## Phase 4B: Static Recompilation Port (`recomp` Architecture)

Static recompilation (via [N64Recomp](https://github.com/N64Recomp/N64Recomp) + `paraLLEl-RDP`) is ideal when:
- You want a playable/testable PC build *before* finishing 100% C matching, or
- You want an independent second execution oracle alongside `pc_port` and Ares.

Follow `recomp/` as a template:
1. Maintain a clean patch over pinned `N64Recomp` (fixing stacked branch labels `while` vs `if`, dual-region ELF loading, and NaN-accurate COP1 compares).
2. Build deterministic Python post-passes for symbol-split fall-throughs, `$ra` resume-cell coverage, zero-store normalization, and virtual cycle charging (`recomp/scripts/exec_lane/regen_pipeline.sh`).
3. **Never commit the generated `ijim_game.c`** — commit only the `.toml` configs, patches, post-pass scripts, and runtime substrate, regenerating the C corpus from the user's retail ROM + built ELF.

---

## Phase 5: Public Release Checklist

Before publishing any N64 decomp/port repo publicly on GitHub:
- [ ] **Zero copyrighted bytes in git:** No `.z64`, IPL3, RSP microcode, raw `.data`/`.rodata` dumps, retail hand-ASM `.s`, or generated recomp C (`>100 MiB` also violates GitHub limits).
- [ ] **Single-command reproducible toolchain:** `Dockerfile` + `tools/setup_toolchain.sh` fetching upstream compilers by verified MD5/SHA-256.
- [ ] **Clean git history:** Export a fresh public history (keeping full internal campaign archaeology in a private repo).
- [ ] **Zero host/privacy leaks:** Grep for `/home/`, private IPs, local scratch paths, and hardcoded `~/opt/`.
- [ ] **ROM-free CI (`.github/workflows/ci.yml`):** Run `asm_hygiene_check --strict`, leak/size checks, host runtime unit tests, ROM-free port compilation, and Docker image smoke tests on every push.
