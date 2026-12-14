#!/usr/bin/env bash
# build_n64recomp.sh — Clone upstream N64Recomp at the pinned base commit
# (598ce208), apply the unified IJIM patch (label binding, COP1 helpers,
# dual-region ELF support), and build recomp/third_party/N64Recomp/build/N64Recomp.
#
# Usage: bash recomp/scripts/build_n64recomp.sh [jobs]
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
RECOMP_DIR="$(cd "$HERE/.." && pwd)"
JOBS="${1:-3}"
N64RECOMP_SHA="598ce2080004a5672d604dceadbda436045307b7"
SRC="$RECOMP_DIR/third_party/N64Recomp"
BUILD="$SRC/build"

if [ ! -d "$SRC/.git" ]; then
    rm -rf "$SRC"
    mkdir -p "$(dirname "$SRC")"
    git clone --recurse-submodules https://github.com/N64Recomp/N64Recomp.git "$SRC"
    git -C "$SRC" checkout "$N64RECOMP_SHA"
    git -C "$SRC" submodule update --init --recursive
    echo "[build_n64recomp] applying ijim_n64recomp_598ce208.patch"
    git -C "$SRC" apply "$RECOMP_DIR/patches/n64recomp/ijim_n64recomp_598ce208.patch"
fi

cmake -S "$SRC" -B "$BUILD" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD" -j"$JOBS" --target N64RecompCLI
echo "N64Recomp ready: $BUILD/N64Recomp"
sha256sum "$BUILD/N64Recomp"
