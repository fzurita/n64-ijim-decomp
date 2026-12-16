#!/usr/bin/env bash
# setup_permuter.sh — Clone upstream simonlindholm/decomp-permuter at the pinned
# commit used during the IJIM matching campaign.
#
# Usage: bash tools/permuter/setup_permuter.sh [dest-dir]
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
DEST="${1:-$HERE/src}"
PERMUTER_COMMIT="860b6d95b5350c2677c89b0c195c7bf3bb6bad0b"

rm -rf "$DEST"
git clone https://github.com/simonlindholm/decomp-permuter.git "$DEST"
git -C "$DEST" checkout "$PERMUTER_COMMIT"
echo "decomp-permuter ready at $DEST (commit=$PERMUTER_COMMIT)"
echo "Run: python3 $DEST/permuter.py -j 3 <work_dir>"
