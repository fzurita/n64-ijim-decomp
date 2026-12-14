#!/usr/bin/env bash
# [emitterIdentityLU344] LU2 — emitter-binding IDENTITY GUARD for gen/recomp/** ceremonies.
#
# WHY THIS EXISTS (the hole it closes — docs/reproDriftJT342_impl_2026-11-26.md):
#   The committed corpus @HEAD was promoted under Lane FI's repaired N64Recomp
#   (sha eeb45130…, label-address-exact bindings; docs/hotelBreachIJ327_impl §J2)
#   while every later "pristine replay" ran the DEFAULT shared binary (sha aba2e5a6…).
#   The two emitters differ in the FI300 label-slot repair, and ax237 amplifies the
#   upstream label-position deltas into charge-region re-election: 81 lines / 11 bodies
#   of PLAUSIBLE-BUT-WRONG bytes (game e309c857… vs committed c8a4c3e4…), 8 of 11 bodies
#   on measured hot paths (SEXTET-STARVE receipts). No behavioral ceremony convicts a
#   wrong-emitter refresh: DRIFT-ZERO×2 legs sharing ONE wrong pin are self-consistent.
#   Same shape as the S151 guest-ELF era hole (scripts/exec_lane/elf_identity.sh): only
#   an EXPLICIT identity assertion, run BEFORE the ceremony spends its compute, can see it.
#   ORCHESTRATOR ADJUDICATION (reproDriftJT342 §4 option 1): FREEZE-AND-DOCUMENT +
#   EMITTER-BINDING LAW. This script IS the law's enforcement point.
#
# BINDING RESOLUTION ORDER (for --era frozen-pin-era against THIS checkout's corpus):
#   1. MANIFEST-declared: gen/recomp/MANIFEST.json .emitter.sha256 — written AT EMIT TIME
#      by scripts/exec_lane/gen_manifest.py ([emitterBindLU344] LU1 field). Once a promoted
#      regen lands the field, the MANIFEST is authoritative and travels with the corpus.
#   2. GOVERNANCE-LITERAL fallback (field absent today): frozen-pin-era ->
#      eeb45130268eac08629646f83f2963820947ac445d740b2b5cb3f09b0a3387b0
#      (<scratch-dir> RUN-C certified rc=0
#      all-five-planes byte-identical, blkchg census {174518/658921/305307} exact).
#   Other era tokens (ground-truth) certify NO claim about the committed corpus today:
#   they print a NOT-ENFORCED disclosure and pass (blast-radius boundary, disclosed in
#   docs/emitterBindLU344_impl_2026-11-26.md). The readability preflight is UNCONDITIONAL.
#
# USAGE:
#   emitter_identity.sh --pin PATH --era TOKEN [--manifest PATH] [--allow-emitter-sha SHA256]
#   emitter_identity.sh --self-test        # offline fixtures, no real binaries, no compute
#
# LEGITIMATE FUTURE PROMOTIONS (priced-one-line): re-run the ceremony with
#   --promote-emitter <sha256-of-new-binary> (regen_pipeline.sh flag; forwarded here as
#   --allow-emitter-sha). You must type the new binary's FULL sha — typing it IS the
#   acknowledgment; a mismatch between typed and actual is itself a refusal (rc=2).
#   A promotion MUST be followed by a corpus commit whose regenerated MANIFEST carries
#   the new .emitter binding (then resolution step 1 takes over automatically).
#
# REFUSAL CONTRACT (house rc family per elf_identity.sh / #996 law — silence over an
# unreadable or unrecognized tool is NEVER a pass; every refusal prints a tagged reason):
#   rc=0  EMITTER-IDENTITY-GREEN | EMITTER-BIND-NOT-ENFORCED (disclosed era) | LOUD-OVERRIDE
#   rc=1  EMITTER-SHA-MISMATCH   declared vs actual differ; names BOTH full hashes, the
#                                binding source, pin path and IJIM_NREC_PIN env provenance
#   rc=2  BAD-INPUT              unknown/unpaired args, missing --pin/--era, non-hex or
#                                wrong-length --allow-emitter-sha, allow!=actual (typed-the-wrong-tool),
#                                malformed/non-object manifest JSON, self-test failure
#   rc=3  MISSING-ANCHOR         --pin absent/unreadable/not-a-file, explicit --manifest
#                                absent/unreadable (an ABSENT field inside a readable
#                                manifest is NOT an anchor error: fall-through to literal)
set -euo pipefail

FROZEN_PIN_ERA_EMITTER="eeb45130268eac08629646f83f2963820947ac445d740b2b5cb3f09b0a3387b0"
# [regenPromote 2026-12-11] rom-match-20261211 era governance literal: the
# rebuilt FI+probes emitter (regenNewElf lane; patch archived at
# scripts/bindingRepairFI_lane/regenNewElf_emitter_probes.patch) promoted
# with the new-ELF corpus. MANIFEST .emitter.sha256 declares the same sha.
ROM_MATCH_20261211_ERA_EMITTER="ea408d04785d2cc9a309bc90327ee3ff25574a7427e3e4ffb538175db90eaa26"

usage() { echo "Usage: ${0##*/} --pin PATH --era TOKEN [--manifest PATH] [--allow-emitter-sha SHA256] | --self-test" >&2; }

PIN="" ERA="" MANIFEST="" ALLOW="" SELFTEST=0
while [ $# -gt 0 ]; do
  case "$1" in
    --pin)                [ $# -ge 2 ] || { echo "BAD-INPUT: --pin requires a path" >&2; usage; exit 2; }; PIN=$2; shift 2 ;;
    --pin=*)              PIN=${1#--pin=}; shift ;;
    --era)                [ $# -ge 2 ] || { echo "BAD-INPUT: --era requires a token" >&2; usage; exit 2; }; ERA=$2; shift 2 ;;
    --era=*)              ERA=${1#--era=}; shift ;;
    --manifest)           [ $# -ge 2 ] || { echo "BAD-INPUT: --manifest requires a path" >&2; usage; exit 2; }; MANIFEST=$2; shift 2 ;;
    --manifest=*)         MANIFEST=${1#--manifest=}; shift ;;
    --allow-emitter-sha|--promote-emitter)
                          [ $# -ge 2 ] || { echo "BAD-INPUT: $1 requires a sha256 literal" >&2; usage; exit 2; }; ALLOW=$2; shift 2 ;;
    --allow-emitter-sha=*|--promote-emitter=*) ALLOW=${1#*=}; shift ;;
    --self-test)          SELFTEST=1; shift ;;
    -h|--help)            usage; exit 2 ;;
    *)                    echo "BAD-INPUT: unrecognized argument '$1'" >&2; usage; exit 2 ;;
  esac
done

sha_of() { sha256sum "$1" | cut -d' ' -f1; }

# Reads .emitter.sha256 from a manifest JSON. Prints the hex on stdout and exits 0 when
# present+well-formed; prints nothing and exits 1 when the field is absent/empty (legal:
# pre-LU1 manifests); exits 2 on unreadable-by-python or malformed/non-object JSON — the
# CALLER maps that to rc=2 (fail-closed: we never treat an unparseable binding as absent).
read_manifest_emitter_sha() {
  python3 - "$1" <<'PYEOF'
import json, sys
try:
    man = json.load(open(sys.argv[1]))
except Exception as e:
    print(f"PARSE:{e}", file=sys.stderr); sys.exit(2)
if not isinstance(man, dict):
    sys.exit(2)
em = man.get("emitter")
sha = em.get("sha256") if isinstance(em, dict) else None
if isinstance(sha, str) and len(sha) == 64 and all(c in "0123456789abcdef" for c in sha.lower()):
    print(sha.lower()); sys.exit(0)
sys.exit(1)
PYEOF
}

run_selftest() {
  local T fail=0 tmp
  tmp=$(mktemp -d "${TMPDIR:-/tmp}/emitter_identity_selftest.XXXXXX")
  trap 'rm -rf "$tmp"' RETURN
  # Fixtures are FAKE binaries (content hashes of arbitrary bytes) so the self-test is
  # offline-deterministic and never depends on <scratch-dir> pin trees existing.
  head -c 97 /dev/urandom > "$tmp/pin_fi"   ; FI_SHA=$(sha_of "$tmp/pin_fi")
  head -c 97 /dev/urandom > "$tmp/pin_bad"  ; BAD_SHA=$(sha_of "$tmp/pin_bad")
  printf '{"lane":"fixture","emitter":{"sha256":"%s","path":"x","pin_env_exported":true}}\n' "$FI_SHA" > "$tmp/man_declared.json"
  printf '{"lane":"fixture"}\n'                                                        > "$tmp/man_bare.json"
  printf 'not json at all\n'                                                           > "$tmp/man_malformed.json"

  check() { # NAME EXPECT_RC WANT_GREP FILE -- ARGS...
    local name=$1 want=$2 wantre=$3 outfile=$4; shift 4; [ "$1" = "--" ] && shift
    got=0; "$@" >"$outfile" 2>&1 || got=$?
    if [ "$got" != "$want" ]; then echo "SELFTEST FAIL [$name]: rc=$got want=$want"; cat "$outfile"; fail=1; return; fi
    if ! grep -qE "$wantre" "$outfile"; then echo "SELFTEST FAIL [$name]: output lacks /$wantre/"; cat "$outfile"; fail=1; return; fi
    echo "SELFTEST ok [$name]"
  }

  # T1 governance-literal GREEN: era=frozen-pin-era, no manifest field, actual==literal?
  # The literal is a REAL historical sha our fake pins cannot equal — so T1 plants it via
  # a declared MANIFEST instead, and separately proves fall-through SOURCE NAMING with a
  # mismatch that must name GOVERNANCE-LITERAL as its binding source (T2).
  check T1_manifest_green 0 'EMITTER-IDENTITY-GREEN.*source=MANIFEST' "$tmp/t1.log" -- \
    bash "$0" --pin "$tmp/pin_fi" --era frozen-pin-era --manifest "$tmp/man_declared.json"
  check T2_literal_mismatch 1 'EMITTER-SHA-MISMATCH' "$tmp/t2.log" -- \
    bash "$0" --pin "$tmp/pin_bad" --era frozen-pin-era --manifest "$tmp/man_bare.json"
  grep -q 'GOVERNANCE-LITERAL' "$tmp/t2.log" \
    && echo "SELFTEST ok [T2b_binding_source_named]" || { echo "SELFTEST FAIL [T2b]: t2 lacks GOVERNANCE-LITERAL source"; fail=1; }
  # (original single-pattern guard kept for rc semantics)
  check T2c_actual_emitter_named 1 'actual-emitter *: *' "$tmp/t2b.log" -- \
    bash "$0" --pin "$tmp/pin_bad" --era frozen-pin-era --manifest "$tmp/man_bare.json"
  # T3 MANIFEST outranks the historical literal when both exist and agree with pin.
  check T3_manifest_outranks 0 'source=MANIFEST' "$tmp/t3.log" -- \
    bash "$0" --pin "$tmp/pin_fi" --era frozen-pin-era --manifest "$tmp/man_declared.json"
  # T4 unreadable anchor -> MISSING-ANCHOR.
  check T4_unreadable_pin 3 'MISSING-ANCHOR' "$tmp/t4.log" -- \
    bash "$0" --pin "$tmp/nonexistent_binary" --era frozen-pin-era
  # T5 typed promotion override: allow==actual -> LOUD-OVERRIDE green.
  check T5_override_ok 0 'EMITTER-BIND-LOUD-OVERRIDE' "$tmp/t5.log" -- \
    bash "$0" --pin "$tmp/pin_bad" --era frozen-pin-era --allow-emitter-sha "$BAD_SHA"
  # T6 override typed wrong -> BAD-INPUT (typing IS acknowledgment).
  check T6_override_wrong 2 'BAD-INPUT' "$tmp/t6.log" -- \
    bash "$0" --pin "$tmp/pin_bad" --era frozen-pin-era --allow-emitter-sha "$FI_SHA"
  # T7 non-corpus era -> disclosed NOT-ENFORCED pass (pin still readable-checked).
  check T7_groundtruth_notenforced 0 'EMITTER-BIND-NOT-ENFORCED' "$tmp/t7.log" -- \
    bash "$0" --pin "$tmp/pin_bad" --era ground-truth
  # T8 malformed manifest JSON -> fail-closed refusal, never "absent".
  check T8_malformed_manifest 2 'MANIFEST-PARSE-FAIL' "$tmp/t8.log" -- \
    bash "$0" --pin "$tmp/pin_fi" --era frozen-pin-era --manifest "$tmp/man_malformed.json"
  # T9 mismatch diagnostic names BOTH full hashes (the accident-class receipt shape).
  grep -q "$FROZEN_PIN_ERA_EMITTER" "$tmp/t2.log" && grep -q "$BAD_SHA" "$tmp/t2.log" \
    && echo "SELFTEST ok [T9_both_hashes_named]" || { echo "SELFTEST FAIL [T9]: t2 lacks one of the two full shas"; fail=1; }
  # T10 explicit-but-missing manifest -> MISSING-ANCHOR (vs fall-through when field absent).
  check T10_missing_explicit_manifest 3 'MISSING-ANCHOR' "$tmp/t10.log" -- \
    bash "$0" --pin "$tmp/pin_fi" --era frozen-pin-era --manifest "$tmp/no_such_manifest.json"

  if [ $fail -ne 0 ]; then echo "EMITTER-IDENTITY-SELFTEST: FAILED"; return 1; fi
  echo "EMITTER-IDENTITY-SELFTEST: GREEN (offline fixture matrix, zero corpus contact)"
}

if [ "$SELFTEST" = 1 ]; then run_selftest; exit $?; fi

[ -n "$PIN" ] || { echo "BAD-INPUT: --pin is required (production mode has no default emitter path here — that resolution lives in regen_pipeline.sh so this guard can be tested against ANY binary)" >&2; usage; exit 2; }
[ -n "$ERA" ] || { echo "BAD-INPUT: --era is required (same law as regen_pipeline.sh --expect-era: an unasserted binding cannot convict itself)" >&2; usage; exit 2; }

# --- UNCONDITIONAL readability preflight (LU1 fail-closed-if-unreadable) ---------------
if [ ! -f "$PIN" ] || [ ! -r "$PIN" ]; then
  echo "EMITTER-BIND rc=3 MISSING-ANCHOR: emitter binary '$PIN' is absent or unreadable — no ceremony may proceed on an unnamed tool." >&2
  exit 3
fi
ACTUAL=$(sha_of "$PIN")
ENV_PROV=$([ -n "${IJIM_NREC_PIN:-}" ] && echo "exported($IJIM_NREC_PIN)" || echo "unset(pipeline-default)")

# --- promotion override (priced-one-line) ----------------------------------------------
if [ -n "$ALLOW" ]; then
  case "$ALLOW" in
    *[!0-9a-fA-F]*|'') echo "BAD-INPUT: --allow-emitter-sha must be a hex sha256 literal, got '$ALLOW'" >&2; exit 2 ;;
  esac
  if [ ${#ALLOW} -ne 64 ]; then echo "BAD-INPUT: --allow-emitter-sha must be exactly 64 hex chars, got '${#ALLOW}'" >&2; exit 2; fi
  ALLOW_LC=$(printf %s "$ALLOW" | tr 'A-Z' 'a-z')
  if [ "$ALLOW_LC" != "$ACTUAL" ]; then
    echo "EMITTER-BIND rc=2 BAD-INPUT: LOUD-OVERRIDE REFUSED — you typed allow-emitter-sha $ALLOW_LC but the binary at '$PIN' hashes to $ACTUAL. The promotion flag means 'I know exactly which new tool I am running'; typing-and-tool disagreement is itself a refusal." >&2
    exit 2
  fi
  echo "EMITTER-BIND rc=0 EMITTER-BIND-LOUD-OVERRIDE era=$ERA pin='$PIN' sha256=$ACTUAL env=$ENV_PROV — declared-binding check BYPASSED by typed promotion literal. This ceremony's output is NOT corpus-certified until a promoted MANIFEST.json re-declares .emitter.sha256 and the era table is amended by owner/arbiter."
  exit 0
fi

# --- binding resolution ------------------------------------------------------------------
DECLARED=""; SOURCE=""
if [ -n "$MANIFEST" ]; then
  if [ ! -f "$MANIFEST" ] || [ ! -r "$MANIFEST" ]; then
    echo "EMITTER-BIND rc=3 MISSING-ANCHOR: manifest '$MANIFEST' was explicitly named as the binding source but is absent/unreadable." >&2
    exit 3
  fi
  if DECLARED=$(read_manifest_emitter_sha "$MANIFEST" 2>/dev/null); then
    SOURCE="MANIFEST:$MANIFEST"
  else
    rc=$?
    if [ "$rc" = 2 ]; then
      echo "EMITTER-BIND rc=2 MANIFEST-PARSE-FAIL: '$MANIFEST' exists but its JSON/emitter block is malformed — fail-closed, never treated as 'absent'." >&2
      exit 2
    fi
    DECLARED=""   # rc=1: field legitimately absent (pre-LU1 manifest) -> fall through
  fi
fi
if [ -z "$DECLARED" ]; then
  case "$ERA" in
    frozen-pin-era)
      DECLARED="$FROZEN_PIN_ERA_EMITTER"
      SOURCE="GOVERNANCE-LITERAL(docs/reproDriftJT342_impl_2026-11-26.md RUN-C + docs/hotelBreachIJ327_impl_2026-11-25.md §J2)"
      ;;
    rom-match-20261211)
      DECLARED="$ROM_MATCH_20261211_ERA_EMITTER"
      SOURCE="GOVERNANCE-LITERAL[regenPromote]: FI+probes emitter ea408d04… promoted with rom-match-20261211 corpus (scripts/bindingRepairFI_lane/regenNewElf_emitter_probes.patch)"
      ;;
    rom-match-20261213-nameaudit)
      # [regenNameAudit 2026-12-13] same pinned FI+probes emitter promoted with
      # the name-audit corpus (sha256 ea408d04…; MANIFEST declares the same).
      DECLARED="$ROM_MATCH_20261211_ERA_EMITTER"
      SOURCE="GOVERNANCE-LITERAL[regenNameAudit]: FI+probes emitter ea408d04… promoted with rom-match-20261213-nameaudit corpus (scripts/bindingRepairFI_lane/regenNewElf_emitter_probes.patch)"
      ;;
    ground-truth)
      echo "EMITTER-BIND rc=0 EMITTER-BIND-NOT-ENFORCED: era token '$ERA' carries no committed-corpus emitter claim today; pin '$PIN' readable, identity recorded only in this run's provenance banner. If you are reproducing gen/recomp/** @HEAD you meant --era frozen-pin-era."
      exit 0
      ;;
    *)
      echo "EMITTER-BIND rc=2 BAD-INPUT: unknown era token '$ERA' with no MANIFEST-declared binding to fall back on (known tokens: frozen-pin-era, ground-truth, rom-match-20261211, rom-match-20261213-nameaudit)." >&2
      exit 2
      ;;
  esac
fi

# --- the assertion itself ------------------------------------------------------------------
if [ "$ACTUAL" = "$DECLARED" ]; then
  echo "EMITTER-IDENTITY-GREEN sha256=$ACTUAL source=$SOURCE era=$ERA pin='$PIN' env=$ENV_PROV"
  exit 0
fi
echo "EMITTER-BIND rc=1 EMITTER-SHA-MISMATCH: ceremony refused BEFORE compute (wrong-tool certification is now mechanically impossible, not merely unlucky — reproDriftJT342 TOP_RISK closure)." >&2
echo "  declared-binding : $DECLARED" >&2
echo "  binding-source   : $SOURCE" >&2
echo "  actual-emitter   : $ACTUAL" >&2
echo "  pin-path         : $PIN" >&2
echo "  env-provenance   : IJIM_NREC_PIN=$ENV_PROV" >&2
echo "  meaning          : this emitter would re-bake a DIFFERENT corpus than the one certified here. For the frozen-pin-era corpus that is the FI300 label-slot cascade family (81L/11-body plausible-but-wrong refresh over 8 hot/witnessed bodies). Corrective: export IJIM_NREC_PIN=<declared tool>; legitimate promotion: rerun with --promote-emitter <new-sha> and follow with a corpus commit + rebank ceremony." >&2
exit 1
