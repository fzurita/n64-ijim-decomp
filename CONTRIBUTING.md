# Contributing & Reusing This Project

Contributions are welcome across all four areas of the monorepo:

1. **`decomp/` (N64 Matching Decompilation):**
   - Improving readability, comments, struct typing, or matching any remaining hand-written retail assembly islands.
   - **Hard invariants:**
     - `make -C decomp verify` **must** remain `VERIFY_ROM: GREEN` (`MD5 70de1eab508596b6bbefd168b5d07194`, `0` differing bytes).
     - `make -C decomp hygiene` (`asm_hygiene_check.py --strict`) **must** pass with `FAIL=0`.
     - **Never** add raw host pointer fields to guest N64 structs (keep guest pointers as `u32` + `F5_PTR(...)` so LP64 `pc_port` stays 100% struct-layout-identical to 32-bit MIPS).
     - **Never** commit retail ROM images, extracted assets, IPL3 binaries, RSP microcode binaries, raw retail `.s` data dumps, or generated `recomp/gen/recomp/ijim_game.c`.

2. **`pc_port/` (Native Source-Level PC Port):**
   - Whenever you edit a matched C file in `decomp/src/matching/` that also has a minimal overlay in `pc_port/src/matched_compat/`, 3-way merge the change into the overlay while preserving all `[pc_port ...]` tagged lines.
   - Verify LP64 stub build (0 matched-TU warnings, bit-identical 4 MiB & 8 MiB boots) and RT64 offline capture (`seq=70` title + `seq=120` in-game).

3. **`recomp/` (Static Recompilation Port):**
   - Keep substrate code deterministic and host-portable; run `ctest` on `recomp/build` before submitting.
   - Do not hand-edit generated `recomp/gen/recomp/ijim_game.c` — update `recomp/patches/n64recomp/` or `recomp/scripts/` instead.

4. **`tools/` (Adapting for Other N64 Games):**
   - `tools/compiler_patches/gcc2951_w32/` is directly reusable for any Factor 5 or GCC 2.95.1 N64/MIPS project (e.g., *Rogue Squadron*, *Battle for Naboo*).
   - `tools/m2c/ijim_patches.patch` adds 7 general MIPS decompilation enhancements over upstream `matt-kempster/m2c` (branch-likely delay splits, GCC 2.95 float patterns, autostruct, switch-label deferral).
   - `decomp/tools/sn64_cc_wrap.py` and `tools/matching_kit/` provide multi-profile MIPS compiler driving, `objdiff` folding, and compiler fingerprinting.
