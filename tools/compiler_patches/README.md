# compiler_patches — patched compiler artifacts

The entire *Indiana Jones and the Infernal Machine* (USA) matching corpus
compiles with **three authentic retail toolchains** locked to **six build profiles**
(`ACTIVE_PROFILES` in `../rom_build/tools/sn64_cc_wrap.py`):

1. **GCC 2.95.1 (`gcc2951_w32_o2_r4k_asn64`):** All **2,272** Factor 5 game,
   engine, Sith, MusyX, and libjpeg functions (unmodified FSF GCC 2.95.1
   semantics, `-O2 -mips2 -mcpu=r4000 -mgas -msplit-addresses -mno-abicalls
   -fno-pic -fstrict-aliasing`, host-ported to Linux x86_64 via
   `gcc2951_w32/gcc-2.95.1-w32.patch`).
2. **SGI IDO 5.3 (`ido53_o1_mul`, `ido53_o1_m3`, `ido53_o2_mul`, `ido53_o3_mul`):**
   All **131** precompiled Nintendo `libultra` functions (stock static
   recompilation matching Nintendo's SDK build rules: 103 `-O1 -mips2`,
   10 `-O1 -mips3 -32`, 13 `-O2 -mips2`, 5 `-O3 -mips2`, all with
   `-Wab,-r4300_mul -Xcpluscomm`).
3. **KMC (`kmc_o3_asn64`):** All **36** precompiled `zlib` and `gsm`
   functions (`-O3 -mips2 -funsigned-char`, stock binary).

This folder holds the source-level host-porting patches (binaries are never
committed); the wrapper that drives the compilers (`sn64_cc_wrap.py`, profile
definitions, `cop1_nop` insertion, `li_fp_to_rodata` constant pools) lives in
`../rom_build/tools/`.

## Active patch: `gcc2951_w32/gcc-2.95.1-w32.patch`

Binaries are NOT shipped (owner ruling: patches only). Factor 5 used
**unmodified FSF GCC 2.95.1** targeting `mips-elf` on 32-bit Win32. To run
that exact compiler natively on modern Linux x86_64 (GCC 14) with 100%
byte-identical output to 32-bit Win32 `cc1.exe`, `gcc2951_w32/gcc-2.95.1-w32.patch`
applies a pure 7-file host-porting patch (32-bit `HOST_WIDE_INT`, LP64
`CONST_DOUBLE` extraction without shadowing `union real_extract u;` so `-0.0f`
is preserved, `& 0xffffffffUL` print masks, and GCC 14 `obstack.h` fixes)
built with `-fwrapv -fno-strict-aliasing` (preventing GCC 14 from miscompiling
`gcc/cse.c:5884` on `0x80000000` `addu`). See `gcc2951_w32/BUILD.md` for the
full verified build recipe. Pristine base: FSF `gcc-core-2.95.1.tar.gz`
(md5 in `MD5SUMS.txt`).

## Historical / retired patch: `fpfix/gcc-2.95.2-fpfix.patch`

Retained for historical provenance only. Earlier matching waves used a
GCC 2.95.2 LP64 patch (`fpfix/BUILD.md`) before archaeology established
unmodified FSF GCC 2.95.1 as Factor 5's true retail compiler and all 2,272
Factor 5 functions were migrated to `gcc2951_w32_o2_r4k_asn64` (0 GCC 2.95.2
functions remain).

## Other compiler variants (not copied — stock binaries)

Only stock `ido53` (Nintendo `libultra`) and `kmc` (`zlib`/`gsm`) remain active
alongside `gcc2951_w32`. Historical profiles for `gcc295` / `gcc295_fpfix` /
`gcc295_w32` / `egcs` / `gcc281` / `sn64` / `v3fz` / `ido71` are retained in
`sn64_cc_wrap.py` as `DISABLED_PROFILES` for search provenance. See
`n64_match_README.md` for public toolchain sources.

## Wrapper-level patches (in rom_build/tools/sn64_cc_wrap.py)

These are part of the copied toolchain and are where most "compiler
patching" actually lives day-to-day:

- **Profile definitions** (~50 `dict(kind="gcc"/"sn64"/"kmc"/"ido", ...)`
  entries): per-function flag sets (O-levels, `-mips2`, `-mcpu=r4000`,
  `-mgas`, `-msplit-addresses`, `-fstrict-aliasing`, gas `-O0`…).
- **asm-rot application**: instruction-scheduling window rotations per
  Makefile rules (omitting these mis-measures dw — see playbook §2).
- **cop1_nop**: NOP insertion around cop1 instructions for SN64-style
  scheduling.
- **li_fp_to_rodata**: FP literal materialization via rodata constants
  (matches retail `lwc1` from constant pools).
- **True 1:1 retail `.o` TUs (no `sliced` / `isolate_macros`):** All 2,439
  matching C functions now compile strictly 1:1 into **252 retail `.o`
  translation units** (176 `mode: "merged"` multi-function TUs + 76 solo `.o`
  TUs), with **0 `sliced` groups**, **0 `isolate_macros` `#undef` macro walls**,
  and **0 `--only-func=` slicing rules** in `rom_build/Makefile`.
