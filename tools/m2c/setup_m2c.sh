#!/usr/bin/env bash
# setup_m2c.sh — Clone upstream Matt-Kempster/m2c at the pinned base commit
# and apply the 7 IJIM MIPS decompiler enhancement commits (ijim_patches.patch).
#
# Usage: bash tools/m2c/setup_m2c.sh [dest-dir]
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
DEST="${1:-$HERE/src}"
M2C_BASE="c632946b8cfbe8fce442b522dba92dfa72f1f317"

rm -rf "$DEST"
git clone https://github.com/Matt-Kempster/m2c.git "$DEST"
git -C "$DEST" checkout "$M2C_BASE"
git -C "$DEST" apply "$HERE/ijim_patches.patch"
echo "m2c ready at $DEST (base=$M2C_BASE + ijim_patches.patch)"
