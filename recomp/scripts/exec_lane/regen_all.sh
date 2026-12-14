#!/usr/bin/env bash
# regen_all.sh — Generate the static recompilation C corpus (`recomp/gen/recomp/`)
# directly from the user's retail ROM and the decomp-built `ijim_game.elf`.
#
# Usage:
#   bash recomp/scripts/exec_lane/regen_all.sh --rom /path/to/ijim.z64 [options]
#
# Options:
#   --rom PATH              Retail ROM (USA .z64, MD5 70de1eab508596b6bbefd168b5d07194)
#   --elf PATH              Decomp-built guest ELF (default: ../decomp/build/ijim_game.elf)
#   --emitter-bin PATH      Patched N64Recomp binary (default: recomp/third_party/N64Recomp/build/N64Recomp)
#   --rombuild-dir DIR      Decomp directory (default: ../decomp)
#   --skip-rombuild         Skip rebuilding ../decomp (uses existing ELF)
#   --expect-era ERA        ELF symbol era (default: decomp-release)
#   --toml FILE             Base emit TOML (default: recomp/gen/recomp/config_used.toml)
#   --out-dir DIR           Staging output directory (default: recomp/build/regen_out)
#   --jobs N                Parallelism for decomp build (default: 3)
#   --promote               Install generated corpus into recomp/gen/recomp/ (default: ON unless --no-promote)
#   --no-promote            Stage in --out-dir only without installing into recomp/gen/recomp/
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
EXPECT_ERA="decomp-release"
ROMBUILD_DIR="$(cd "$ROOT/.." && pwd)/decomp"
SKIP_ROMBUILD=0
ELF=""
TOML_BASE="$ROOT/gen/recomp/config_used.toml"
OUT_DIR="$ROOT/build/regen_out"
EMITTER_BIN="$ROOT/third_party/N64Recomp/build/N64Recomp"
ROM=""
JOBS=3
PROMOTE=1

while [ $# -gt 0 ]; do
  case "$1" in
    --expect-era)    EXPECT_ERA="$2"; shift 2 ;;
    --rombuild-dir)  ROMBUILD_DIR="$2"; shift 2 ;;
    --skip-rombuild) SKIP_ROMBUILD=1; shift ;;
    --elf)           ELF="$2"; shift 2 ;;
    --toml)          TOML_BASE="$2"; shift 2 ;;
    --out-dir)       OUT_DIR="$2"; shift 2 ;;
    --emitter-bin)   EMITTER_BIN="$2"; shift 2 ;;
    --rom)           ROM="$2"; shift 2 ;;
    --jobs)          JOBS="$2"; shift 2 ;;
    --promote)       PROMOTE=1; shift ;;
    --no-promote)    PROMOTE=0; shift ;;
    --no-compare)    shift ;;
    -h|--help)       sed -n '2,20p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
    *) echo "BAD-INPUT: unknown argument: $1" >&2; exit 2 ;;
  esac
done

[ -f "$TOML_BASE" ] || { echo "BAD-INPUT: base emit TOML absent: $TOML_BASE" >&2; exit 2; }
mkdir -p "$OUT_DIR"

ROM_NAME="Indiana Jones and the Infernal Machine (USA).z64"
if [ -n "$ROM" ]; then
  ROM_SRC="$ROM"
elif [ -e "$ROMBUILD_DIR/build/ijim.z64" ]; then
  ROM_SRC="$ROMBUILD_DIR/build/ijim.z64"
elif [ -e "$ROOT/../$ROM_NAME" ]; then
  ROM_SRC="$ROOT/../$ROM_NAME"
else
  echo "BAD-INPUT: no retail ROM found; pass --rom /path/to/ijim.z64" >&2
  exit 2
fi
[ -e "$ROM_SRC" ] || { echo "BAD-INPUT: retail ROM absent: $ROM_SRC" >&2; exit 2; }

if [ ! -e "$ROOT/$ROM_NAME" ]; then
  ln -s "$(realpath "$ROM_SRC")" "$ROOT/$ROM_NAME"
fi

[ -n "$ELF" ] || ELF="$ROMBUILD_DIR/build/ijim_game.elf"
if [ "$SKIP_ROMBUILD" -eq 0 ] && [ ! -f "$ELF" ]; then
  echo "== building decomp ELF: make -C $ROMBUILD_DIR -j$JOBS verify ROM=$ROM_SRC"
  make -C "$ROMBUILD_DIR" -j"$JOBS" verify ROM="$ROM_SRC"
fi
[ -f "$ELF" ] || { echo "BAD-INPUT: guest ELF absent: $ELF (build decomp/ first or pass --elf)" >&2; exit 2; }
ELF_SHA="$(sha256sum "$ELF" | cut -d' ' -f1)"
echo "== guest ELF bound: $ELF sha256=$ELF_SHA"

[ -x "$EMITTER_BIN" ] || {
  echo "BAD-INPUT: patched N64Recomp binary absent: $EMITTER_BIN" >&2
  echo "  Run: bash $ROOT/scripts/build_n64recomp.sh" >&2
  exit 2
}

SCRATCH_TOML="$OUT_DIR/emit.toml"
python3 - "$TOML_BASE" "$SCRATCH_TOML" "$ELF" "$OUT_DIR" <<'PYEOF'
import re, sys
src, dst, elf, out = sys.argv[1:5]
txt = open(src).read()
txt2, n = re.subn(r'(?m)^output_func_path = "[^"]*"', f'output_func_path = "{out}"', txt, count=1)
assert n == 1, "output_func_path line not found in base TOML"
txt2, n = re.subn(r'(?m)^elf_path = "[^"]*"', f'elf_path = "{elf}"', txt2, count=1)
assert n == 1, "elf_path line not found in base TOML"
open(dst, "w").write(txt2)
PYEOF

export IJIM_NREC_PIN="$(realpath "$EMITTER_BIN")"
EMITTER_SHA="$(sha256sum "$EMITTER_BIN" | cut -d' ' -f1)"
echo "== emitter pin: $IJIM_NREC_PIN sha256=$EMITTER_SHA"

bash "$ROOT/scripts/exec_lane/regen_pipeline.sh" "$SCRATCH_TOML" "$OUT_DIR" \
  --expect-era "$EXPECT_ERA" \
  --promote-emitter "$EMITTER_SHA" \
  --rom "$ROM_SRC"

if [ "$PROMOTE" -eq 1 ]; then
  for f in ijim_game.c funcs.h symbols.csv registry_table.c registry_table.h \
           resume_cell_cover_ll520.c resume_cell_cover_ll520.h MANIFEST.json; do
    [ -f "$OUT_DIR/$f" ] || { echo "BAD-INPUT: expected artifact absent: $OUT_DIR/$f" >&2; exit 2; }
    cp -a "$OUT_DIR/$f" "$ROOT/gen/recomp/$f"
    echo "== installed recomp/gen/recomp/$f"
  done
fi

echo "REGEN-ALL GREEN out-dir=$OUT_DIR elf_sha256=$ELF_SHA promote=$PROMOTE"
