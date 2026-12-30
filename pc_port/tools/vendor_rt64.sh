#!/bin/bash
# vendor_rt64.sh — fetch the unified Factor 5 PC-port RT64 fork
# (https://github.com/fzurita/rt64, branch f5-pc-port) at a pinned commit SHA,
# apply its upstream submodule patches (patches/apply_submodules.sh), and
# prune unused contrib test/example payloads.
# Usage: bash pc_port/tools/vendor_rt64.sh [dest-dir]
set -euo pipefail

RT64_REPO="${RT64_REPO:-https://github.com/fzurita/rt64.git}"
RT64_BRANCH="${RT64_BRANCH:-f5-pc-port}"
RT64_SHA=af1ba0c212ea6a597630da3e462d27674c0ede7c
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEST="${1:-$ROOT/third_party/rt64}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

git clone --branch "$RT64_BRANCH" --recurse-submodules "$RT64_REPO" "$TMP/rt64"
git -C "$TMP/rt64" checkout "$RT64_SHA"
git -C "$TMP/rt64" submodule update --init --recursive
bash "$TMP/rt64/patches/apply_submodules.sh"

rm -rf "$DEST"
mkdir -p "$DEST"
cp -a "$TMP/rt64/." "$DEST/"
find "$DEST" -name .git -exec rm -rf {} + 2>/dev/null || true
rm -rf "$DEST/.gitmodules" "$DEST/patches"

# Prune non-build payloads (tests, examples, unused platform binaries).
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
# Keep dxcompiler.dll and dxil.dll for Windows / MinGW D3D12 cross-builds.
rm -f "$DEST/src/contrib/dxc/bin/x64/dxc.exe" \
      "$DEST/src/contrib/dxc/bin/x64/dxc-macos" \
      "$DEST/src/contrib/dxc/lib/x64/libdxcompiler.dylib" \
      "$DEST/src/imgui/imgui_impl_sdl2_custom.cpp" \
      "$DEST/src/imgui/imgui_impl_sdl2_custom.h"
find "$DEST/src/contrib" \( -name premake5 -o -name premake5.exe \) -delete

echo "vendored fzurita/rt64 @ $RT64_SHA into $DEST"
du -sh "$DEST"
