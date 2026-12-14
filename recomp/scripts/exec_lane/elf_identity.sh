#!/usr/bin/env bash
# [elfIdentity] S151 — explicit guest-ELF naming-era IDENTITY GUARD.
#
# WHY THIS EXISTS (the hole it closes):
#   The behavioral bank tuple (XNORM) is provably INVARIANT to the guest-ELF naming-era
#   gap: the frozen pin-era ELF and the current ground-truth-era ELF both yield the same
#   XNORM (docs/CANONICAL_BANK_substrate_2026-11-23.md:96-98). Naming era is a
#   host-side label difference only. Therefore NO behavioral gate — boot tuple, XNORM,
#   frame pin, REPRO-GATE twin identity — can ever detect a ceremony that bound the
#   WRONG naming-era guest ELF. Only an explicit identity assertion can, and it has to
#   run BEFORE the ceremony spends its compute.
#
#   The exposure was live: scripts/exec_lane/regen_pipeline.sh hardcoded
#   <local-path> an
#   UNVERSIONED MUTABLE file that already changed naming era once mid-cycle
#   (2026-11-22 12:12, sha 9653f2cb... replacing 6bf06428...).
#
# INPUT MODES (exactly one required):
#   --elf PATH          production: check this ELF file directly (sha256 + symtab).
#   --toml PATH         production: resolve `elf_path = "..."` from an emit TOML and
#                     check THAT file — i.e. the file the pinned emitter will read.
#   --symtab-file FILE  offline: run the universe law over a cached `readelf -sW`
#                     capture (no ELF needed). sha gate is SKIPPED (see GREEN line).
#   --symbols-from FILE offline: universe is a plain newline-separated name list.
#                     sha gate is SKIPPED (see GREEN line).
# The offline modes exist so this logic is testable WITHOUT ever invoking corpus
# generation; their GREEN line always says `sha256=skipped mode=offline-*` so an
# offline pass can never be mistaken for a production identity assertion.
#
# ERA CLAIMS (--era, required; unknown token is a refusal, never a default):
#   frozen-pin-era   the corpus-era ELF frozen in <scratch-dir>
#   ground-truth     the current campaign-pipeline ELF
#   rom-match-20261211 / rom-match-20261213-nameaudit   rom_match campaign ELFs
#
# REFUSAL CONTRACT (house rc family, #996 law: silence over something unreadable or
# unrecognized is NEVER a pass; every refusal prints a tagged reason on stderr):
#   rc=0  ELF-IDENTITY-GREEN
#   rc=1  ELF-SHA-MISMATCH      era-pinned sha256 violated (convicting)
#   rc=1  ELF-ERA-MISMATCH      name-list violated; names the offending symbol AND
#                              which side tripped (missing-must-contain |
#                              forbidden-name-present)
#   rc=2  BAD-INPUT             unknown/unrecognized argument, missing --era, unknown
#                              era token, no input mode, two input modes, TOML with no
#                              elf_path, or an EMPTY/UNPARSEABLE symbol universe.
#                              (This is the case the inherited paste-ready predicate
#                              got WRONG: it accepted no arguments at all, so
#                              `--anything` ran the built-in self-test and exited 0.)
#   rc=3  MISSING-ANCHOR        the anchor file (ELF / TOML / capture) is absent or
#                              unreadable — never reads as PASS.
#
# SYMBOL UNIVERSE LAW — sized, non-ABS FUNC:
#   The assertion universe is { FUNC symbols with size > 0 and Ndx != ABS }, the SAME
#   universe gen_manifest.py's name-set law uses: docstring "derived {sized FUNC syms}
#   U {manual_funcs U extra_entries}" (scripts/exec_lane/gen_manifest.py:7) and the
#   filter itself (scripts/exec_lane/gen_manifest.py:37-42: p[3]=="FUNC", sz>0).
#   WHY the filter is load-bearing and not decoration: the LIVE ground-truth ELF still
#   carries one frozen-era invention as a size-0 SHN_ABS linker remnant —
#     live ELF   : ai_dma_busy_flag_test  FUNC  size=0   ndx=ABS   -> excluded
#     frozen ELF : ai_dma_busy_flag_test  FUNC  size=48  ndx=1    -> included
#   A naive "name appears anywhere in the symtab" scan therefore FALSE-REDS the
#   legitimate ground-truth era. Sized+non-ABS is both doctrine-consistent and the
#   discriminator that works (measured 2026-11-23; see test_decoy_abs_remnant_* in
#   scripts/exec_lane/test_elf_identity.sh).
#
# PINS (explicit, do not recompute-and-substitute; measured 2026-11-23):
#   frozen pin-era : sha256 6bf06428182eaaf0d34f24ecde06f4c7a0e1c9d9647d85faab0bced0659c24d9
#                    md5    b3ee8f86c5698c893ecc1e55a297f5d5  (<scratch-dir>)
#   ground-truth   : sha256 9653f2cbbfb02600331fd0f00b36ef396f2ea497c811a6f75e328447028ff996
#                    md5    b7094eec9703e6048e1ae3c94224df19  (rom_build/build/ijim_game.elf @ 2026-11-22 12:12)
#   rom-match-20261213-nameaudit : sha256 ca885ab0c8095b3f5e7de4959e3b08f00cd0a203d9b094c5041c7b7984a353cc
#                    (rom_match/rom_build/build/ijim_game.elf @master 6acd0cd26; name-audit merge
#                     7e8ae5ac3 renamed 957 sized-FUNC heads to real external source names;
#                     clean-rebuild VERIFY_ROM GREEN, md5 70de1eab508596b6bbefd168b5d07194;
#                     witnesses: get_thing_104_size_word_by_type -> sithCogFunctionThing_GetTypeFlags
#                     @0x41092558, sub_desc_tri_emit -> dl_mesh_prim_emit @0x4000D6AC)
#   The ground-truth sha pin is CEREMONY-SCOPED (the live file legitimately advances
#   with each campaign wave -> re-pin per window via the owner, NEVER widen silently).
#   The name lists are ERA-SCOPED and stable; they come from
#   $IJIM_RUNS/rebankPreflightRuns/{only_frozen.txt,only_campaign.txt}
#   (326 frozen-only vs 320 campaign-only names).
#
# Usage: elf_identity.sh --era <frozen-pin-era|ground-truth> (--elf P | --toml T | --symtab-file F | --symbols-from L)
# Test suite (run this, never the pipeline, to exercise the guard):
#   bash scripts/exec_lane/test_elf_identity.sh

set -u

PROG=${0##*/}

usage() {
  cat >&2 <<EOF
Usage: $PROG --era <frozen-pin-era|ground-truth|rom-match-20261211|rom-match-20261213-nameaudit> <input-mode>
  input modes (exactly one): --elf PATH | --toml EMIT.toml | --symtab-file readelf_sW.txt | --symbols-from names.txt
Refusals: rc=1 ELF-SHA-MISMATCH | rc=1 ELF-ERA-MISMATCH | rc=2 BAD-INPUT | rc=3 MISSING-ANCHOR
Tests:    bash scripts/exec_lane/test_elf_identity.sh   (this tool has NO --self-test flag)
EOF
}

die_input() { echo "BAD-INPUT: $*" >&2; usage; exit 2; }

ERA=""
MODE=""            # elf | toml | symtab | symbols
IN_PATH=""

# ---- argument parsing (the inherited predicate had NONE of this) ------------------
# Unknown flag => loud refusal, never a silent fallthrough into a passing self-test.
while [ $# -gt 0 ]; do
  case "$1" in
    --era)
      [ $# -ge 2 ] || die_input "--era requires a token"
      ERA=$2; shift 2 ;;
    --era=*)
      ERA=${1#--era=}; shift ;;
    --elf)
      [ $# -ge 2 ] || die_input "--elf requires a path"
      [ -z "$MODE" ] || die_input "input mode already set (--$MODE); --elf is exclusive"
      MODE=elf; IN_PATH=$2; shift 2 ;;
    --elf=*)
      [ -z "$MODE" ] || die_input "input mode already set (--$MODE); --elf is exclusive"
      MODE=elf; IN_PATH=${1#--elf=}; shift ;;
    --toml)
      [ $# -ge 2 ] || die_input "--toml requires a path"
      [ -z "$MODE" ] || die_input "input mode already set (--$MODE); --toml is exclusive"
      MODE=toml; IN_PATH=$2; shift 2 ;;
    --toml=*)
      [ -z "$MODE" ] || die_input "input mode already set (--$MODE); --toml is exclusive"
      MODE=toml; IN_PATH=${1#--toml=}; shift ;;
    --symtab-file)
      [ $# -ge 2 ] || die_input "--symtab-file requires a path"
      [ -z "$MODE" ] || die_input "input mode already set (--$MODE); --symtab-file is exclusive"
      MODE=symtab; IN_PATH=$2; shift 2 ;;
    --symtab-file=*)
      [ -z "$MODE" ] || die_input "input mode already set (--$MODE); --symtab-file is exclusive"
      MODE=symtab; IN_PATH=${1#--symtab-file=}; shift ;;
    --symbols-from)
      [ $# -ge 2 ] || die_input "--symbols-from requires a path"
      [ -z "$MODE" ] || die_input "input mode already set (--$MODE); --symbols-from is exclusive"
      MODE=symbols; IN_PATH=$2; shift 2 ;;
    --symbols-from=*)
      [ -z "$MODE" ] || die_input "input mode already set (--$MODE); --symbols-from is exclusive"
      MODE=symbols; IN_PATH=${1#--symbols-from=}; shift ;;
    -h|--help)
      usage; exit 2 ;;          # fail-closed: a 0 exit from this tool must always mean
                              # "identity asserted", never "you asked for help"
    --*)
      die_input "unrecognized argument '$1' (see usage above)" ;;
    *)
      die_input "unexpected positional argument '$1' (all inputs are flagged)" ;;
  esac
done

[ -n "$ERA" ] || { echo "BAD-INPUT: --era is REQUIRED (no permissive default)" >&2; usage; exit 2; }
[ -n "$MODE" ] || { echo "BAD-INPUT: one input mode is required (--elf|--toml|--symtab-file|--symbols-from)" >&2; usage; exit 2; }
[ -n "$IN_PATH" ] || die_input "input mode --$MODE was given an empty path"

# ---- era registry --------------------------------------------------------------
# MUST-CONTAIN spans four independent ground-truth libraries (zlib, libultra, MusyX
# data, libm/libjpeg) so a partial rename cannot fake era membership.
# MUST-NOT-CONTAIN covers the three frozen-era invention clusters (AI, EEPROM,
# audio/channel); EEPROM is load-bearing because the EEPROM cure edits exactly that
# surface (CEREMONY_PLAN_2026-11-23.md P3).
case "$ERA" in
  frozen-pin-era)
    PIN_SHA="6bf06428182eaaf0d34f24ecde06f4c7a0e1c9d9647d85faab0bced0659c24d9"
    MUST_CONTAIN="ai_dma_busy_flag_test eeprom_txn_poll_cycle"
    MUST_NOT="adler32 __osViInit osContInit dataGetCurve viMgrMain build_ycc_rgb_table __cosf"
    ;;
  ground-truth)
    PIN_SHA="9653f2cbbfb02600331fd0f00b36ef396f2ea497c811a6f75e328447028ff996"
    MUST_CONTAIN="adler32 __osViInit osContInit dataGetCurve viMgrMain build_ycc_rgb_table __cosf"
    MUST_NOT="ai_dma_busy_flag_test ai_system_dma_set eeprom_command_transaction_poll_retry eeprom_txn_poll_cycle ai_vi_event_msg_bind_and_daemon_spawn channel_status_cmd_init_table_fill audio_stream_daemon_spawn_init"
    ;;
  rom-match-20261211)
    # [regenNewElf] NEW rom_match ELF era (2026-12-11): retail names from the
    # rom_match campaign (e.g. get_thing_104_size_word_by_type @0x41092558,
    # sithAIMove_AIGetMoveState @0x41039198). Ground-truth library surface must
    # hold AND the two measured retail renames must be present, so a partial
    # or frozen-era ELF cannot fake membership. Ceremony-scoped sha pin.
    # [regenCorrectedElf 2026-12-11] PIN SUPERSEDED in-place (same token):
    # 833738bb… was the BAD regen ELF (wrong-era renames DB; guest_* stub
    # names). Corrected ELF 6ab33515e17917ca9a6dabe4ea664c2851918a8bc76e699ffe67eefb1a114e7a
    # (md5 efd862f5…, VERIFY_ROM GREEN @master c79a8694a, campaign renames DB,
    # 2752 T symbols, ZERO guest_* sized FUNCs) is the same naming era with
    # corrected stub names; token kept so era-scoped census pins
    # (bfu877/brg878/emitter/harness, all keyed to this token string) carry.
    PIN_SHA="6ab33515e17917ca9a6dabe4ea664c2851918a8bc76e699ffe67eefb1a114e7a"
    MUST_CONTAIN="adler32 __osViInit osContInit dataGetCurve viMgrMain build_ycc_rgb_table __cosf get_thing_104_size_word_by_type sithAIMove_AIGetMoveState"
    MUST_NOT="ai_dma_busy_flag_test ai_system_dma_set eeprom_command_transaction_poll_retry eeprom_txn_poll_cycle ai_vi_event_msg_bind_and_daemon_spawn channel_status_cmd_init_table_fill audio_stream_daemon_spawn_init ovl_island_41092558 guest_raw1_81039198"
    ;;
  rom-match-20261213-nameaudit)
    # [regenNameAudit 2026-12-13] NEW name-audit ELF era: 957 sized-FUNC heads
    # renamed to real external source names (merge 7e8ae5ac3 @master 6acd0cd26).
    # Ground-truth library surface must hold AND the two measured name-audit
    # renames must be present (sithCogFunctionThing_GetTypeFlags @0x41092558,
    # successor of get_thing_104_size_word_by_type; dl_mesh_prim_emit @0x4000D6AC,
    # successor of sub_desc_tri_emit), so a pre-name-audit ELF cannot fake
    # membership. Ceremony-scoped sha pin (clean-rebuild reproduced).
    PIN_SHA="ca885ab0c8095b3f5e7de4959e3b08f00cd0a203d9b094c5041c7b7984a353cc"
    MUST_CONTAIN="adler32 __osViInit osContInit dataGetCurve viMgrMain build_ycc_rgb_table __cosf sithCogFunctionThing_GetTypeFlags dl_mesh_prim_emit sithAIAwareness_Update"
    MUST_NOT="ai_dma_busy_flag_test ai_system_dma_set eeprom_command_transaction_poll_retry eeprom_txn_poll_cycle ai_vi_event_msg_bind_and_daemon_spawn channel_status_cmd_init_table_fill audio_stream_daemon_spawn_init ovl_island_41092558 guest_raw1_81039198 get_thing_104_size_word_by_type sub_desc_tri_emit hob_builder_b2 sector_pvs_produce"
    ;;
  decomp-release)
    PIN_SHA=""
    MUST_CONTAIN="adler32 __osViInit osContInit dataGetCurve viMgrMain build_ycc_rgb_table __cosf sithCogFunctionThing_GetTypeFlags dl_mesh_prim_emit sithAIAwareness_Update"
    MUST_NOT="ai_dma_busy_flag_test ai_system_dma_set eeprom_command_transaction_poll_retry eeprom_txn_poll_cycle ai_vi_event_msg_bind_and_daemon_spawn channel_status_cmd_init_table_fill audio_stream_daemon_spawn_init ovl_island_41092558 guest_raw1_81039198 get_thing_104_size_word_by_type sub_desc_tri_emit hob_builder_b2 sector_pvs_produce"
    ;;
  *)
    echo "BAD-INPUT: unknown era '$ERA' (use decomp-release|frozen-pin-era|ground-truth|rom-match-20261211|rom-match-20261213-nameaudit)" >&2; usage; exit 2 ;;
esac

# ---- universe law: sized, non-ABS FUNC (stdin symtab text -> names on stdout) ---
# Field layout of `readelf -sW`: Num: Value Size Type Bind Vis Ndx Name
# Mirrors gen_manifest.py:37-42 (p[3]=="FUNC", sz>0); we additionally drop Ndx==ABS
# because a zero-size ABS remnant must not be able to name an era (see header).
universe_from_symtab() {
  awk '$4=="FUNC" && $3+0>0 && $7!="ABS" { name=$8; sub(/@.*/,"",name); if (name != "") print name }'
}

# ---- resolve the anchor --------------------------------------------------------
SHA=""
SHA_LABEL="skipped"
SYMTAB_TEXT=""
ANCHOR=""

case "$MODE" in
  elf)
    ANCHOR=$IN_PATH
    ;;
  toml)
    TOML=$IN_PATH
    if [ ! -r "$TOML" ]; then
      echo "MISSING-ANCHOR: emit TOML absent/unreadable path=$TOML" >&2; exit 3
    fi
    ELF=$(sed -nE 's/^[[:space:]]*elf_path[[:space:]]*=[[:space:]]*"([^"]*)".*/\1/p' "$TOML" | head -1)
    if [ -z "$ELF" ]; then
      echo "BAD-INPUT: no elf_path binding in $TOML" >&2; exit 2
    fi
    ANCHOR=$ELF   # fall through into the shared live-anchor checks below (no re-exec:
                  # keeps the rules in one place and avoids $0/PATH resolution fragility)
    ;;
  symtab)
    CAP=$IN_PATH
    if [ ! -r "$CAP" ]; then
      echo "MISSING-ANCHOR: symtab capture absent/unreadable path=$CAP" >&2; exit 3
    fi
    SYMTAB_TEXT=$(cat "$CAP")
    ;;
  symbols)
    LIST=$IN_PATH
    if [ ! -r "$LIST" ]; then
      echo "MISSING-ANCHOR: symbol list absent/unreadable path=$LIST" >&2; exit 3
    fi
    SYMTAB_TEXT=""   # handled directly below
    ;;
esac

if [ "$MODE" = "elf" ] || [ "$MODE" = "toml" ]; then
  if [ ! -e "$ANCHOR" ]; then
    echo "MISSING-ANCHOR: elf not found path=$ANCHOR (never reads as PASS)" >&2; exit 3
  fi
  if [ ! -f "$ANCHOR" ]; then
    echo "MISSING-ANCHOR: elf is not a regular file path=$ANCHOR" >&2; exit 3
  fi
  if [ ! -r "$ANCHOR" ]; then
    echo "MISSING-ANCHOR: elf unreadable path=$ANCHOR" >&2; exit 3
  fi
  SHA=$(sha256sum "$ANCHOR" | cut -d' ' -f1) || {
    echo "MISSING-ANCHOR: sha256sum failed path=$ANCHOR" >&2; exit 3; }
  SHA_LABEL=$SHA
  command -v readelf >/dev/null 2>&1 || {
    echo "BAD-INPUT: readelf not available; cannot compute the sized-FUNC universe" >&2; exit 2; }
  SYMTAB_TEXT=$(readelf -sW "$ANCHOR") || {
    echo "MISSING-ANCHOR: readelf -sW failed on path=$ANCHOR (not a readable ELF?)" >&2; exit 3; }
fi

DISPLAY_PATH=${ANCHOR:-$IN_PATH}   # live modes report the resolved ELF, not the TOML

# ---- build the name universe ---------------------------------------------------
if [ "$MODE" = "symbols" ]; then
  # plain name list: keep identifier-shaped lines, ignore blanks and # comments
  UNIVERSE=$(sed -e 's/#.*$//' -e 's/^[[:space:]]*//' -e 's/[[:space:]]*$//' "$IN_PATH" \
            | grep -E '^[A-Za-z_][A-Za-z0-9_]*$' || true)
else
  UNIVERSE=$(printf '%s\n' "$SYMTAB_TEXT" | universe_from_symtab)
fi

UCOUNT=$(printf '%s\n' "$UNIVERSE" | grep -c . || true)
if [ "${UCOUNT:-0}" = "0" ]; then
  echo "BAD-INPUT: EMPTY-UNIVERSE: no sized non-ABS FUNC names parsed from mode=$MODE path=${DISPLAY_PATH}" >&2
  echo "BAD-INPUT: a symbol universe of zero names can never satisfy an era claim; refusing rather than passing." >&2
  exit 2
fi

# ---- gate 1: sha pin (live modes only; offline modes print sha256=skipped) ------
if [ -n "$PIN_SHA" ] && [ -n "$SHA" ] && [ "$SHA" != "$PIN_SHA" ]; then
  echo "ELF-SHA-MISMATCH era=$ERA want=$PIN_SHA got=$SHA path=${DISPLAY_PATH}" >&2
  echo "ELF-SHA-MISMATCH: live file advanced or wrong copy; re-pin ceremony-scoped sha via owner, do NOT widen silently." >&2
  exit 1
fi

# ---- gate 2: era name profile --------------------------------------------------
for n in $MUST_CONTAIN; do
  if ! printf '%s\n' "$UNIVERSE" | grep -qx -- "$n"; then
    echo "ELF-ERA-MISMATCH side=missing-must-contain symbol=$n era=$ERA mode=$MODE path=${DISPLAY_PATH}" >&2
    exit 1
  fi
done
for n in $MUST_NOT; do
  if printf '%s\n' "$UNIVERSE" | grep -qx -- "$n"; then
    echo "ELF-ERA-MISMATCH side=forbidden-name-present symbol=$n era=$ERA mode=$MODE path=${DISPLAY_PATH}" >&2
    exit 1
  fi
done

echo "ELF-IDENTITY-GREEN era=$ERA mode=$MODE sha256=$SHA_LABEL universe=$UCOUNT names path=${DISPLAY_PATH}"
exit 0
