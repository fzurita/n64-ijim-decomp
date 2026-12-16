#!/bin/bash
# ws5_patch_audit.sh — audit pc_port/patches/*.patch stack: fresh clone of
# rt64 @ pinned SHA, prune steps mirrored from vendor_rt64.sh, then apply
# every patch in vendor order with --fuzz=0 (dry-run first, then real).
# Usage: bash tools/ws5_patch_audit.sh <scratch-dest> [log]
set -u
DEST="${1:?scratch dest required}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
RT64_SHA=d9817c68ffd7328cd0af383af124971489366e18
mkdir -p "$(dirname "$DEST")"
rm -rf "$DEST"
git clone --recurse-submodules -q "https://github.com/rt64/rt64.git" "$DEST" || exit 1
git -C "$DEST" checkout -q "$RT64_SHA" || exit 1
rm -rf "$DEST/.git"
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
rm -f "$DEST/src/contrib/dxc/bin/x64/dxcompiler.dll" \
      "$DEST/src/contrib/dxc/bin/x64/dxil.dll" \
      "$DEST/src/contrib/dxc/bin/x64/dxc.exe" \
      "$DEST/src/contrib/dxc/bin/x64/dxc-macos" \
      "$DEST/src/contrib/dxc/lib/x64/libdxcompiler.dylib"
find "$DEST/src/contrib" \( -name premake5 -o -name premake5.exe \) -delete

# Vendor order (vendor_rt64.sh), purpose per patch header.
PATCHES="rt64_sdl3.patch rt64_offline.patch rt64_naboo.patch \
rt64_descpool.patch rt64_workseg.patch rt64_fbresize.patch \
rt64_texcache.patch rt64_walkbound.patch rt64_nabooguard.patch \
rt64_fbpresent.patch rt64_dltexture.patch rt64_fblifecycle.patch \
rt64_render.patch rt64_perf.patch rt64_mingw_xbuild.patch \
rt64_ws2window.patch rt64_padlock.patch rt64_texrect_subpixel.patch \
rt64_hide_editor.patch rt64_fb_readback.patch"
echo "patch,audit_rc,bytes,files"
for p in $PATCHES; do
  f="$ROOT/patches/$p"
  nfiles=$(grep -c '^+++ ' "$f" || true)
  # Real sequential apply at --fuzz=0 (NOT dry-run first: several
  # patches carry multiple diffs for the same file whose later hunks
  # context-match the earlier diffs' output — dry-run checks every
  # diff against the pristine file and false-fails).
  patch -d "$DEST" -p1 --fuzz=0 < "$f" >/dev/null 2>&1
  rc=$?
  if [ "$rc" != "0" ]; then
    # fall back to vendor-default fuzz so later patches see the
    # vendor-equivalent tree; verdict stays the fuzz0 rc.
    patch -d "$DEST" -p1 < "$f" >/dev/null 2>&1 || true
  fi
  echo "$p,$rc,$(stat -c%s "$f"),$nfiles"
done
rm -f "$DEST/src/imgui/imgui_impl_sdl2_custom.cpp" \
      "$DEST/src/imgui/imgui_impl_sdl2_custom.h"
echo "AUDIT-DONE"
