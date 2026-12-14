# prdp_patches — paraLLEl-RDP pinned-dependency staging (lane rdpLinkS21 [rl21])

Pinned inputs (verified by digest at prepare time):

| Component | Source | Pinned commit |
|---|---|---|
| parallel-rdp top level | `https://github.com/Themaister/parallel-rdp.git` (READ-ONLY ref) | `1cecd042b2619bc505c12bfdc713808386f2b54d` |
| Granite submodule | fetched from https://github.com/Themaister/Granite | `cf71dee71fb00110749a9a3fcbd87b0297e49b6a` (= upstream `.gitmodules` gitlink) |
| Granite submodules | via `git submodule update --init --recursive --depth 1` inside the Granite checkout | as recorded by Granite cf71dee |

The read-only upstream checkout ships with **uninitialized submodule directories**
(`Granite/` and `angrylion-rdp-plus/` are empty; `git submodule status` shows `-`
prefixes), so it cannot compile as-is. Per the lane write-fence we do NOT edit
upstream in place. Instead `prepare_pinned_sources.sh` materializes a complete,
patched source tree OUTSIDE VCS under `third_party/prdp_src/` (gitignored):

1. copy the upstream tracked files (minus `.git`) verbatim,
2. clone Granite at exactly the pinned gitlink + its recursive submodules,
3. apply every `*.patch` in this directory to the copy (`patch -p1`).

## Patch inventory

*none yet.* No upstream edit has been required so far (build-verification status
of this claim is stated honestly in the lane status doc); if any future build
requires an upstream change, it lands here as a numbered patch + one row below
stating what it changes upstream and why:

| patch | file(s) touched upstream | reason |
|---|---|---|
| `0001` | `Granite/third_party/shaderc/glslc/test/CMakeLists.txt` | shaderc registers two python-based ctest entries unconditionally even with `SHADERC_SKIP_TESTS=ON`, polluting the host project's suite count (83 → 85). Patch prepends an early `return()` under that already-forced flag. Tests were never ours to disable: this only suppresses THIRD-PARTY registration leakage. |
| `0003` | `parallel-rdp/rdp_renderer.cpp` (`Renderer::load_tile`, `Renderer::load_tile_iteration`) | DEFECT-1 FAMILY EXTENSION (texReadyAG225C): 0002 guarded only `UploadMode::Block`; the TILESIZE stores remained live for `UploadMode::Tile` and `UploadMode::TLUT` uploads (plus a second store site in `load_tile`'s multi-iteration chunking path), so a `DP_LOAD_TILE` band issued AFTER `DP_SET_TILE_SIZE` still overwrote the tile extents and `clamp_and_shift_coord` pinned sampling to the last band — same pathology as DEFECT-1, one command earlier. Hardware law (ares `render.cpp` authors `tileSize.*` ONLY in case 0x32; `load_.tile.*`/`tlut.*` are distinct fields in `rdp.hpp`): NO upload form writes TILESIZE. Both store sites removed outright. Acceptance: `tests/texReadyAG/` ctest cell `texReadyAG_e4_smoke` TILESIZE-law arm (two LoadTile bands after one SetTileSize; all rows pixel-exact). |
| `0004` | `Granite/CMakeLists.txt` (right after `project(Granite …)`) | [winGpuBackendWGB583] mingw cross-build marker. The substrate's Windows cross toolchain force-includes `winport/winport.h` into EVERY TU of the build tree; for foreign C++ that is structurally hostile — `<windows.h>` macro-poisons 24 uppercase identifiers (fatal first on glslang's token enum, which begins `CONST = 258`: 836 cascading errors in `MachineIndependent/Scan.cpp`), and our `#define free(q)` rewrites the identifier wherever it appears so any class with a member `free()` breaks (`util/arena_allocator.{hpp,cpp}`, `util/object_pool.hpp`, `std::free`). Under `if (MINGW)` we add the sentinel `IJIM_WINPORT_THIRD_PARTY_TU`, which directory-scopes to every target Granite adds below (including third_party/glslang, shaderc, SPIRV-Tools) and tells winport.h to contribute nothing but feature macros there. Zero effect on non-mingw builds. Receipt: docs/winGpuBackendWGB583_impl_2026-11-29.md §L1. |
| `0005` | `parallel-rdp/CMakeLists.txt` (top of file) | Same mingw winport-marker law as `0004`, applied to the parallel-rdp subtree so our adapter's own compiled copy of `rdp_command_builder.cpp` / `triangle_converter.cpp`'s include set behaves consistently. Receipt: same doc §L1. |
| `0002` | `parallel-rdp/rdp_renderer.cpp` (`Renderer::load_tile_iteration`) | DEFECT-1 (texPatchJ171): a `DP_LOAD_BLOCK` upload overwrote the tile's TILESIZE sampler bounds (`tiles[tile].size.slo/shi/tlo/thi`) with its own span args, so a LoadBlock issued after `DP_SET_TILE_SIZE` clobbered the extents and pinned T via `clamp_and_shift_coord` (texture.h), silently killing dtdy's per-scanline march — stacked-glyph atlases sampled one row forever. Hardware law: LOAD_BLOCK moves RAM→TMEM only; TILESIZE is written exclusively by SET_TILE_SIZE (ares `load_.block.*` vs `tileSize.*`, ares/n64/rdp/rdp.hpp). Fix guards the four stores with `info.mode != UploadMode::Block`. Acceptance: `tests/texPatchJ/` six-arm suite (verify rc=0); zero-dtdy/copy-pipe goldens bit-identical pre/post. Separate latent finding NOT fixed here: DEFECT-2, Block-upload TMEM bank-interleave aliases byte index ^4 on odd sampled rows (visible as ci=i^4 shear); pre-existed restored march, orthogonal to dtdy consumption, logged in `docs/texPatchJ_status.md`. |
| `0006` | `parallel-rdp/{rdp_renderer.cpp,command_ring.hpp,command_ring.cpp,rdp_device.cpp}` | `[prdpWslFast]` Eliminate WSL2 Mesa Dozen (`dzn`) 3D performance penalties: (1) add `VK_DRIVER_ID_MESA_DOZEN` (`23`) / `Direct3D12` to `Renderer::init_caps()` `allow_small_types = false` table (DXIL 8/16-bit integer emulation slowed `ubershader.comp` **109×**: `5.797 ms` → `0.053 ms` per pass; 662/662 PNGs SHA-256 bit-identical vs `SMALL_TYPES=1`), and (2) replace per-command `std::mutex`+`cond.notify_one()` in `CommandRing` with a lock-free SPSC atomic `write_count`/`read_count`/`completed_count` fast path + batch-drain consumer + `16 * 1024` ring capacity. Combined with `wslFastRealtime`, lifts `f0..f1,598` (`544k` 3D tris) to `136.2 VI/s` (`108.4 VI/s` in the 3D segment `f628..f1,598`). |
| `0007` | `parallel-rdp/{command_ring.hpp,command_ring.cpp,rdp_device.hpp,rdp_device.cpp,rdp_renderer.cpp}` | `[wsl3dUltra]` Add `CommandRing::enqueue_command_batch()` / `CommandProcessor::enqueue_command_batch()` (packed `memcpy` per DPC bracket, eliminating ~950k per-command ring calls) and remove eager `active_submissions == 0` flush in `Renderer::maintain_queues()` so small render passes coalesce up to `MaxPendingRenderPassesBeforeFlush` (`8`) per Vulkan submit. |
| `0008` | `parallel-rdp/{video_interface.hpp,rdp_device.hpp}` | `[gammaDitherFix]` Add `VideoInterface::set_frame_count()` / `CommandProcessor::set_vi_frame_count()` so the host backend can seed the VI gamma-dither noise phase (`vi_scale.frag` `reseed_noise(x, y, frame_count)`) with its absolute presented-field ordinal before each scanout; unset, upstream's own scanout()-call counting is unchanged. |
| `0009` | `parallel-rdp/CMakeLists.txt` (prdp_src-rooted, like `0004`/`0005`) | `[winRecompFix]` On `WIN32`, define `PARALLEL_RDP_SHADER_DIR="shaders"` (deploy-relative) instead of the absolute `${CMAKE_CURRENT_SOURCE_DIR}/shaders` build-machine path baked in at cross-compile time. The baked Linux path can never resolve on Windows, so every cold-cache `rdp://*.comp` source load failed and every draw was dropped (deployed-exe black screen, 41,675 shader-load errors in one session; strings-proven in the broken exe as a Linux build-host `.../prdp_src/parallel-rdp/shaders` path). Relative `shaders` resolves against the CWD (exe dir under `play_indy.bat`'s `cd /d "%~dp0"` and under a plain Explorer double-click); the adapter (`rdp_be_impl.cpp`, `[winRecompFix]` block) additionally pre-registers an exe-relative `<exe-dir>/shaders` `rdp` backend before `CommandProcessor` creation when that directory exists, covering launches from any other CWD. Non-WIN32 builds keep the absolute source path. |

## Windows (mingw cross) materialization — explicit steps

1. Materialize the pinned tree (network fetch of Granite + upstream copy):
   `bash third_party/prdp_patches/prepare_pinned_sources.sh` — produces
   `third_party/prdp_src/` (gitignored) with ALL patches 0001–0009 applied
   (the script tries repo-root paths first, then prdp_src-rooted paths).
   Offline shortcut used by the winRdpBuild/winRecompFix lanes: `cp -a
   ~/ijim_prdp_pinned/prdp_src third_party/prdp_src` (already carries
   0001–0005), then apply 0006/0007/0008 from the repo root and 0009 from
   the `prdp_src` root, verifying markers (see winRecompFix FINDINGS).
2. Cross-configure + build ONLY `ijim_v2_exec` per
   `scripts/winport_lane/wgb_cfg_real.sh` canonical flags (mingw toolchain,
   `IJIM_ENABLE_RDP_BACKEND=ON`, Vulkan hints, RelWithDebInfo `-O2 -g`
   overrides; pin `IJIM_ELF_PATH`/`IJIM_Z64_PATH` to the name-audit ELF).
3. Deploy layout next to the exe (e.g. `C:\Users\<user>\ijim_play\`):
   `ijim_v2_exec.exe`, `shaders/` (the parallel-rdp shader sources —
   required at runtime on Windows since 0009), `ijim_game.elf`, the `.z64`,
   `SDL3.dll`, and `play_indy.bat` (which `cd /d "%~dp0"`s and sets
   `GRANITE_DEFAULT_BUILTIN_DIRECTORY=%~dp0`).

## What is NOT here

* `angrylion-rdp-plus`: not fetched — only feeds `alp-core`/replayer-comparator
  targets that our substrate never references. Our glue adds only
  `Granite/` + `parallel-rdp/` subtrees, skipping upstream's top-level CMakeLists
  (which would also require angrylion for `rdp-utils`).
* No game data, no ROM-derived bytes. Display-list content used at runtime comes
  from upstream's own `RDP::CommandBuilder` packet generator compiled verbatim
  from `prdp_src/rdp_command_builder.cpp` (tool-integration smoke ONLY).
