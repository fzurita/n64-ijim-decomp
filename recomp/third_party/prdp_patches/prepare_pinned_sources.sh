#!/usr/bin/env bash
# prepare_pinned_sources.sh — Materialize the pinned paraLLEl-RDP + Granite
# dependency tree under recomp/third_party/prdp_src/ and apply patches 0001..0009.
#
# Usage: bash recomp/third_party/prdp_patches/prepare_pinned_sources.sh
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
SRC="$HERE/../prdp_src"
PRDP_SHA="1cecd042b2619bc505c12bfdc713808386f2b54d"
GRANITE_SHA="cf71dee71fb00110749a9a3fcbd87b0297e49b6a"

rm -rf "$SRC"
mkdir -p "$SRC"

if [ -n "${PRDP_UPSTREAM_REF:-}" ] && [ -d "$PRDP_UPSTREAM_REF" ]; then
    tar -C "$PRDP_UPSTREAM_REF" -cf - --exclude=.git . | tar -C "$SRC" -xf -
else
    git init -q "$SRC"
    timeout 600 git -C "$SRC" fetch -q --depth 1 https://github.com/Themaister/parallel-rdp.git "$PRDP_SHA"
    git -C "$SRC" checkout -q FETCH_HEAD
    rm -rf "$SRC/.git"
fi

rm -rf "$SRC/Granite" "$SRC/angrylion-rdp-plus"
mkdir -p "$SRC/Granite"
(
    cd "$SRC/Granite"
    git init -q .
    timeout 600 git fetch -q --depth 1 https://github.com/Themaister/Granite.git "$GRANITE_SHA"
    git checkout -q FETCH_HEAD
    timeout 900 git submodule update --init --recursive --depth 1
)
test "$(git -C "$SRC/Granite" rev-parse HEAD)" = "$GRANITE_SHA"

shopt -s nullglob
ROOT="$SRC/../.."
for p in "$HERE"/*.patch; do
    echo "[prepare] applying $(basename "$p")"
    if ( cd "$ROOT" && patch -p1 --forward --dry-run < "$p" >/dev/null 2>&1 ); then
        ( cd "$ROOT" && patch -p1 --forward < "$p" )
    elif ( cd "$SRC" && patch -p1 --forward --dry-run < "$p" >/dev/null 2>&1 ); then
        ( cd "$SRC" && patch -p1 --forward < "$p" )
    else
        echo "[prepare] ERROR: patch $(basename "$p") failed to apply cleanly" >&2
        exit 1
    fi
done

echo "PREPARE-OK parallel-rdp=$PRDP_SHA granite=$GRANITE_SHA"
