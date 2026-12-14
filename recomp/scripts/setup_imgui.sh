#!/usr/bin/env bash
# setup_imgui.sh — Clone Dear ImGui (docking branch) at the pinned commit
# into recomp/third_party/imgui for the interactive SDL3+ImGui front-end.
#
# Usage: bash recomp/scripts/setup_imgui.sh [dest-dir]
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
RECOMP_DIR="$(cd "$HERE/.." && pwd)"
DEST="${1:-$RECOMP_DIR/third_party/imgui}"
IMGUI_SHA="5635ee045a44345c42ab906d341018a3123568a6"

rm -rf "$DEST"
mkdir -p "$(dirname "$DEST")"
git clone https://github.com/ocornut/imgui.git "$DEST"
git -C "$DEST" checkout "$IMGUI_SHA"
echo "Dear ImGui ready at $DEST ($IMGUI_SHA)"
