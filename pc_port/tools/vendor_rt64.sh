#!/bin/bash
# vendor_rt64.sh — regenerate pc_port/third_party/rt64 at the pinned
# upstream SHA with the IJIM SDL3 port applied.
#
# Upstream RT64 has no SDL3 backend (main == probe-verified
# d9817c68ffd7328cd0af383af124971489366e18, SDL2-only; checked
# 2026-12-11 via git ls-remote). This script:
#   1. clones rt64/rt64 @ RT64_SHA --recurse-submodules (complete),
#   2. strips every .git,
#   3. prunes non-Linux payloads (win32-deps, dxc windows/macos/arm64
#      binaries, examples/tests dirs, premake binaries) — the pruned
#      paths are listed in pc_port/third_party/RT64_UPSTREAM.txt,
#   4. applies pc_port/patches/rt64_sdl3.patch (SDL3 window/input,
#      plume surface calls, imgui_impl_sdl3, IJIM inspector overlay,
#      programmatic developerMode) and deletes the SDL2 custom backend.
# Usage: bash pc_port/tools/vendor_rt64.sh [dest-dir]
set -euo pipefail

RT64_SHA=d9817c68ffd7328cd0af383af124971489366e18
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEST="${1:-$ROOT/third_party/rt64}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

git clone --recurse-submodules "https://github.com/rt64/rt64.git" "$TMP/rt64"
git -C "$TMP/rt64" checkout "$RT64_SHA"
git -C "$TMP/rt64" submodule update --init --recursive

rm -rf "$DEST"
mkdir -p "$DEST"
cp -a "$TMP/rt64/." "$DEST/"
find "$DEST" -name .git -exec rm -rf {} + 2>/dev/null || true
rm -f "$DEST/.gitmodules"

# Prune non-Linux / non-build payloads (documented in RT64_UPSTREAM.txt).
rm -rf "$DEST/src/contrib/mupen64plus-win32-deps" \
       "$DEST/src/contrib/dxc/bin/arm64" \
       "$DEST/src/contrib/dxc/lib/arm64" \
       "$DEST/src/contrib/plume/examples" \
       "$DEST/src/contrib/imgui/examples" \
       "$DEST/src/contrib/mupen64plus-core/tests" \
       "$DEST/src/contrib/spirv-cross/tests" \
       "$DEST/src/contrib/zstd/tests" \
       "$DEST/src/contrib/zstd/programs" \
       "$DEST/src/contrib/zstd/examples"
# Keep dxcompiler.dll and dxil.dll so Windows / MinGW cross-builds can stage
# them alongside pc_port_boot.exe automatically (RT64 D3D12 runtime dep).
rm -f "$DEST/src/contrib/dxc/bin/x64/dxc.exe" \
      "$DEST/src/contrib/dxc/bin/x64/dxc-macos" \
      "$DEST/src/contrib/dxc/lib/x64/libdxcompiler.dylib"
find "$DEST/src/contrib" \( -name premake5 -o -name premake5.exe \) -delete

# Apply the IJIM SDL3 port and drop the SDL2 custom ImGui backend.
patch -d "$DEST" -p1 < "$ROOT/patches/rt64_sdl3.patch" || true
# Apply the IJIM offline patch (headless swap chain, present-queue skip +
# final-image readback; see patches/rt64_offline.patch header/FINDINGS).
# Applied AFTER the SDL3 patch; failure here is loud (no || true).
if [ -f "$ROOT/patches/rt64_offline.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_offline.patch"
fi
# Apply the IJIM Naboo GBI patch (Factor5 Naboo hash-DB registration +
# dialect handlers; see patches/rt64_naboo.patch header/FINDINGS).
# Applied AFTER the offline patch; failure here is loud (no || true).
if [ -f "$ROOT/patches/rt64_naboo.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_naboo.patch"
fi
# Apply the IJIM descPool patch (shared multi-set descriptor pools in
# plume + fb-pair segment cap in State::fullSync + env-gated pool census;
# see DESCPOOL_FINDINGS.md). Applied AFTER the Naboo patch; failure loud.
if [ -f "$ROOT/patches/rt64_descpool.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_descpool.patch"
fi
# Apply the IJIM workSeg patch (workload-queue fb-pair segmentation +
# env-gated pair census; see WORKSEG_FINDINGS.md). Applied AFTER the
# descPool patch; failure loud.
if [ -f "$ROOT/patches/rt64_workseg.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_workseg.patch"
fi
# Apply the IJIM fbResize patch (R-FG1a3 pinpoint census + fix at the
# 640->448 transition in State::fullSync; see FBRESIZE_FINDINGS.md).
# Applied AFTER the workSeg patch; failure here is loud (no || true).
if [ -f "$ROOT/patches/rt64_fbresize.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_fbresize.patch"
fi
# Apply the IJIM texCache patch (TextureCache upload slicing + null guards,
# plume null-barrier skips, size-capped texture eviction, workload-queue
# per-chunk write-history reset; see TEXCACHE_FINDINGS.md).
# Applied AFTER the fbResize patch; failure here is loud (no || true).
if [ -f "$ROOT/patches/rt64_texcache.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_texcache.patch"
fi
# Apply the IJIM walkBound patch (per-walk dispatch/fb-pair bound in the
# RT64 interpreter + flush/reset recovery on trip; see WALK438_FINDINGS.md).
# Applied LAST (context is the fully-patched tree); failure here is loud.
if [ -f "$ROOT/patches/rt64_walkbound.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_walkbound.patch"
fi
# Apply the IJIM nabooGuard patch (bounds-guarded Naboo DMA copies in
# dmaDirect/dmaSegmented/rd32beRDRAM; see OFFLINEUNIFIED_FINDINGS.md).
# Applied LAST (context is the fully-patched tree); failure here is loud.
if [ -f "$ROOT/patches/rt64_nabooguard.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_nabooguard.patch"
fi
# Apply the IJIM fbPresent patch (live-VI width-keyed framebuffer
# selection in PresentQueue + env-gated presentation census; see
# FBPRESENT_FINDINGS.md, R-OU1). Applied LAST (context is the
# fully-patched tree); failure here is loud.
if [ -f "$ROOT/patches/rt64_fbpresent.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_fbpresent.patch"
fi
# Apply the IJIM dlTexture patch (env-gated TMEM/texture ground-truth
# dump enable + texrect/load censuses in TextureManager/RDP; see
# DLTEXTURE_FINDINGS.md, R-FP1). Applied LAST (context is the
# fully-patched tree); failure here is loud.
if [ -f "$ROOT/patches/rt64_dltexture.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_dltexture.patch"
fi
# Apply the IJIM fbLifecycle patch (env-gated FB-pair target
# provenance census in State::fullSync/FramebufferManager get +
# PresentQueue texRev + RDP rowsToSkip executed-instance census;
# see FBLIFECYCLE_FINDINGS.md, R-FP1). Applied LAST (context is the
# fully-patched tree); failure here is loud.
if [ -f "$ROOT/patches/rt64_fblifecycle.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_fblifecycle.patch"
fi
# Apply the IJIM rt64Render patch (full Factor5 Naboo 3D/2D HLE verified
# against retail IMEM/DMEM, chunk-chain walking, linear-BE TMEM loadWord,
# clip-Y flip, interlaced VI stride, workload-driven present, RSP swap fix).
# Applied LAST (context is the fully-patched tree); failure here is loud.
# [merge rt64-render] Supersedes rt64_naboosw.patch + rt64_segtrans.patch
# (both removed; their Naboo SW/segtrans fixes are subsumed by the render
# patch's full HLE, diffed --fuzz=0 after rt64_fblifecycle.patch).
if [ -f "$ROOT/patches/rt64_render.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_render.patch"
fi
# Apply the IJIM rt64Perf patch (on-demand offline capture blit/readback,
# condition-variable queue barriers, TextureCache age/batching fix, inline
# small BufferUploader transfers, vectorized loadWord, cached hot getenv,
# and fast renderToRAM / deferred WorkloadQueue upload + checkRDRAM fast path).
# Applied LAST (context is the fully-patched tree); failure here is loud.
if [ -f "$ROOT/patches/rt64_perf.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_perf.patch"
fi
# Apply the IJIM mingw-xbuild patch (pcWinDeploy: Linux-host MinGW
# cross-compile of the WIN32 RT64 flavour — dxc-linux shader compilation
# on the build host, EXISTS-guarded dxc runtime DLL copies, GNU-style
# delayimp/shcore link names). Build-system only; native Windows and
# Linux/Apple builds are unchanged by construction (host-system guard).
# Applied LAST (context is the fully-patched tree); failure here is loud.
if [ -f "$ROOT/patches/rt64_mingw_xbuild.patch" ]; then
  patch -d "$DEST" -p1 < "$ROOT/patches/rt64_mingw_xbuild.patch"
fi
# Apply the IJIM ws2Window patch (pc_port chrome overlay callback in
# Inspector::newFrame: single-window/single-context merge; replaces
# the Phase-2a placeholder from rt64_sdl3.patch. See
# WS2WINDOW_FINDINGS.md). Applied LAST (context is the fully-patched
# tree); failure here is loud.
if [ -f "$ROOT/patches/rt64_ws2window.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_ws2window.patch"
fi
# Apply the IJIM padLock patch (ImGui SDL3 backend in manual gamepad
# mode so Inspector::newFrame never takes SDL's joystick lock while
# holding inspectorMutex; fixes the stick-motion deadlock on Windows).
# Applied LAST; failure here is loud.
if [ -f "$ROOT/patches/rt64_padlock.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_padlock.patch"
fi
# Apply the IJIM texrect_subpixel patch (avoid full-scanline vFractionOffset
# skip in RDP::drawRect when uly has fractional 10.2 bits, which clipped
# row 0..1 of tight HUD action prompt sprites like backdrop/a_3 'HANG').
# Applied LAST; failure here is loud.
if [ -f "$ROOT/patches/rt64_texrect_subpixel.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_texrect_subpixel.patch"
fi
# Apply the IJIM hide_editor patch (gate RT64's built-in "Game editor" /
# "Inspector" windows behind pc_interactive_show_rt64_editor() so the
# collapsed editor bar does not cover the game viewport by default).
# Applied LAST; failure here is loud.
if [ -f "$ROOT/patches/rt64_hide_editor.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_hide_editor.patch"
fi
# Apply the IJIM fb_readback patch (on-demand GPU->RDRAM RGB5551 readback
# for pause/inventory menu sepia background capture with zero gameplay stall).
# Applied LAST; failure here is loud.
if [ -f "$ROOT/patches/rt64_fb_readback.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_fb_readback.patch"
fi
# Apply the IJIM highfps patch (Naboo 2-bone skinning scissorRect for
# interpolation/widescreen, axis-aligned matrixDecomposeViewProj fix,
# lock-free presentCount & detectedRefreshRate accessors).
# Applied LAST; failure here is loud.
if [ -f "$ROOT/patches/rt64_highfps.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_highfps.patch"
fi
# Apply the IJIM widescreen patch (anamorphic VI TV aspectRatioSource,
# full-FB adjustRatio + G_EX_ASPECT_ADJUST wide viewport for 400x448/448x448
# Hi-Res modes, Naboo G_EX_ASPECT_ADJUST + widescreen-wing billboard particles).
# Applied LAST; failure here is loud.
if [ -f "$ROOT/patches/rt64_widescreen.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_widescreen.patch"
fi
# Apply the IJIM sector Z-compare patch (DMEM 0x120 toggle forcing Z_CMP=1 on
# opaque world sectors when portal scissors are bypassed in widescreen/high-FPS).
# Applied LAST; failure here is loud.
if [ -f "$ROOT/patches/rt64_sector_zcmp.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_sector_zcmp.patch"
fi
# Apply the IJIM dpiFont patch (load scalable system TrueType font / vector
# fallback in Inspector::Inspector() for crisp Windows/Linux HiDPI UI text).
if [ -f "$ROOT/patches/rt64_dpi_font.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_dpi_font.patch"
fi
# Apply the IJIM widescreen VI aspect patch (align WorkloadQueue::aspectRatioSource
# with VIRenderer::getViewportAndScissor activeScanSize so cropped NTSC scanlines
# like 640x442 fill 16:9 displays edge-to-edge without top/bottom letterboxing).
if [ -f "$ROOT/patches/rt64_widescreen_vi_aspect.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_widescreen_vi_aspect.patch"
fi
# Apply the IJIM Naboo GBI constants/enums cleanup patch (named NABOO_DMEM_*
# addresses, NabooMoveMemSub / NabooGeomGenMode enums, and dmaSegmented locals).
if [ -f "$ROOT/patches/rt64_naboo_constants.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_constants.patch"
fi
# Apply the IJIM widescreen HUD corner-anchoring patch (per-slot 2-bit G_TEXRECT
# mode supporting G_EX_ORIGIN_LEFT / G_EX_ORIGIN_RIGHT corner anchors).
if [ -f "$ROOT/patches/rt64_widescreen_hud_anchor.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_widescreen_hud_anchor.patch"
fi
# Apply the IJIM widescreen billboard guardband & rectAspect patch (aspect-scaled
# horizontal guardband for 21:9/32:9 particles + G_EX_ASPECT_ADJUST rectAspect).
if [ -f "$ROOT/patches/rt64_widescreen_guardband.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_widescreen_guardband.patch"
fi
# Apply the IJIM loadVtx DMEM[0x170] writeback patch (retail ov_2d unpacks
# indexed 6B vertices back into DMEM[0x170 + i*8] for skinning/lights/envmap).
if [ -f "$ROOT/patches/rt64_naboo_loadvtx_writeback.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_loadvtx_writeback.patch"
fi
# Apply the IJIM indiTexrectGen DMEM[0x128..0x12C] vertex-offset & matrix sync
# patch (retail ov_24 calls adjustVtx before MVP transform).
if [ -f "$ROOT/patches/rt64_naboo_texrect_vtxoff.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_texrect_vtxoff.patch"
fi
# Apply the IJIM point-light attenuation saturation patch (matches retail
# ov_1b/ov_21 vsub/vadd/vmadh saturation so distant vertices never wrap to 0xFFFF).
if [ -f "$ROOT/patches/rt64_naboo_atten_clamp.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_atten_clamp.patch"
fi
# Apply the IJIM geometryGen 0x4F reset patch (handle w1 & 0x40 inside ov_0f
# instead of letting w1 & 0x3F make NABOO_GEN_RESET_STATE unreachable).
if [ -f "$ROOT/patches/rt64_naboo_geomgen_reset.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_geomgen_reset.patch"
fi
# Apply the IJIM inverse world-pose camera interpolation patch (interpolate
# C = V^-1 instead of view matrix V to eliminate chord-offset jitter on camera
# turns far from the origin).
if [ -f "$ROOT/patches/rt64_cam_interp.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_cam_interp.patch"
fi
# Apply the IJIM chunk-boundary >= and pushSubDl failure handling patch.
if [ -f "$ROOT/patches/rt64_naboo_chunk_and_subdl.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_chunk_and_subdl.patch"
fi
# Apply the IJIM sector Z_CMP fix (bit 2 is G_ZS_PRIM not CVG_X_ALPHA, and
# validate OtherModeL field==4 + rendermode bit range before setting Z_CMP).
if [ -f "$ROOT/patches/rt64_naboo_zcmp_fix.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_zcmp_fix.patch"
fi
# Apply the IJIM Naboo sideband synchronization and persistent state reset patch.
if [ -f "$ROOT/patches/rt64_naboo_state_sync_reset.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_state_sync_reset.patch"
fi
# Apply the IJIM minor correctness patch (calcST int64 math, signed particle age
# velocity + 16-bit wrap, retail fixed 0x170/0x480 bases, and bounded Naboo init).
if [ -f "$ROOT/patches/rt64_naboo_minor_fixes.patch" ]; then
  patch -d "$DEST" -p1 --fuzz=0 < "$ROOT/patches/rt64_naboo_minor_fixes.patch"
fi
rm -f "$DEST/src/imgui/imgui_impl_sdl2_custom.cpp" \
      "$DEST/src/imgui/imgui_impl_sdl2_custom.h"

echo "vendored RT64 @ $RT64_SHA (SDL3-patched) into $DEST"
du -sh "$DEST"
