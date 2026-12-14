#!/usr/bin/env bash
# libultraResplitS14 [rs14]: canonical corpus regeneration driver.
# Reproduces gen/recomp/{ijim_game.c,funcs.h,symbols.csv,registry_table.{c,h},
# MANIFEST.json} from an emit TOML using the PINNED patched fork binary and the
# NUMBERED disclosed generated-source transforms IN ORDER:
#   pinned N64Recomp -> shell_refusals.py -> zero_store_normalizer.py ->
#   gen_manifest.py -> gen_registry.py -> jal_link_fidelity.py ->
#   tail_transfer_tj16.py [tj16] -> fallthrough_bridge_bn253.py [bn253-fallthrough]
#   (general ROM-adjacency fall-through bridges, transform #9) ->
#   store_explicit_tj16.py [tj16] ->
#   fpr_pair_odd_index_fq529.py [fq529-foddidx] + odd32_fr_view_so533.py
#   [so533-odd32fr] (transforms #11/#12; RELOCATED off the pre-gen_manifest seat by
#   regenWiringRG540 to immediately after store_explicit_tj16 — that matcher refuses
#   call-paren rvalues, and history replayed both cures LAST; see RELOCATION NOTICE
#   in-body for the measured 15-line hunk evidence and MANIFEST-sha trade-off) ->
#   seam_bridge_bm252.py [bm252-seam] (pager-chain fall-through bridges, --pipeline) ->
#   intra_body_alias_cp26.py [cp26] (interior resume dispatch + rows) ->
#   handoff_lift_bs259.py [bs259-handoff] (BN253 shell-blocked lift wave: handoff
#   stubs + interior dispatch + tail-edge appends, all re-measured fail-closed) ->
#   cpu_block_charge_ax.py [ax237] (THIRD-LAST: O-b per-basic-block charge
#   emission over the FINAL text incl cp26 islands; fail-closed census invariant
#   charged+dead == insn comments; see tool docstring) (needs fresh name set AND
#   jalink markers) ->
#   jalr_link_fk302.py [fkFK302-jalrlink-v1] (worldDepthFL303 anti-drift wiring of
#   staleRaResumeFK302 fkJ1: ISA-truth $ra:=PC+8 link injection before every
#   emitted single-operand-jalr LOOKUP_FUNC dispatch; runs AFTER ax237 because the
#   promoted corpus was built incrementally in exactly that order — pure insertion,
#   adds NO word-comment lines so the ax237 census is invariant either way;
#   idempotency guard = MARK-present short-circuit INSIDE the script, refusal
#   classes rc=2 on zero sites / ambiguous binding / multi-operand jalr forms) ->
#   intra_key_install_fk302.py [fkJ2 safe twin] (materialized-state-safe cp26 KEY
#   INSTALLER over gen/recomp/intra_alias.toml: installs ONLY [[alias]] demands not
#   yet injected, byte-identical generator shapes per FK302 §3a which discloses
#   that scripts/exec_lane/intra_body_alias_cp26.py's apply path is PRISTINE-ONLY
#   (no installed-state guard, registry step blind to an existing ijim_intra_pcs[]
#   array). Paired with the flFL303 PROVENANCE SPLIT at the cp26 stage above: the
#   97 staleRaResumeFK302-marked demands are installed HERE (ascending insertion
#   AFTER ax237 = the exact historical layering of commits 0092e92..35dd7a7), the
#   71 pre-FK demands stay cp26-native; reruns on installed state are true NO-OPs
#   via the per-pc guards, so materialized trees can never lose or duplicate keys.) ->
#   resume_cover_ll520.py [ll520-resumecover] TWO-WAVE HISTORY REPLAY (#13 without
#   ROM gate = commit c046e5bed, then #14 WITH --rom tail-tie gate = commit 961cd79ff;
#   wave order is load-bearing: wave 2 APPENDS A SECOND MARK BLOCK inside the single
#   already-covered body event_handler_thread_spawn_once instead of merging, which is
#   exactly how the promoted corpus reads), stage-closed by a --check DRIFT-ZERO
#   assertion over injections + generated tables — the CLOSE carries --rom too:
#   WITHOUT the gate the 6 tail-tie-elected cells drop out of the recomputed plan
#   and the closed census false-REDs against the 4967-row table (caught live by
#   ceremony run A, fixed before any promote). ->
#   delay_commit_cover_dc537.py [dc537-delaycommit] (#15; P1 single-site store-copy
#   injection requiring ax237 charge lines to exist; SELF-AUDITING --check --expect 1
#   pin fails RED on any count/drift) ->
#   backedge_rebind_cs562.py [cs562-backedge] (#16 LAST until JRC865 wiring:
#   misbound backward-edge label repair, --apply then --check --expect 17) ->
#   ovl_split_bridge.py [ovl-split-fallthrough/-switch] (#17, jalrReturnCoverJRC865
#   TASK-B WIRING of the transform promoted at 2dd42594d: repairs the two RS3D
#   overlay mid-function split seams guest_raw1_8109e438->ovl_island_4109e594 and
#   inv_menu_process->ovl_island_4100c8b8 (fall-through tails + truncated switch
#   cases 1..12 / 2..4 + island interior dispatch labels); seat = exactly where it
#   historically landed in the materialized corpus (AFTER ax237 charge lines exist,
#   AFTER ll520/dc537/cs562 touched their disjoint bodies), apply THEN check so a
#   future regen can never silently re-sever the press-era cure; idempotence =
#   ALREADY BRIDGED no-op / GREEN check per marker census) ->
#   intra_key_install_fk302.py BATCH D [fkJ5-jrc865] (jalrReturnCoverJRC865 wave:
#   27 $ra-driven jr-return keys over the era#21 unkeyed [fkFK302-jalrlink-v1]
#   cohort, docs/jalrReturnCoverJRC865_impl_2026-12-06.md; installed at the FINAL
#   corpus-writing seat because the MATERIALISED install ran after every other
#   stage - replaying it anywhere earlier would anchor against text states the
#   committed bytes never had (ll520 MARK blocks / ovl-split markers missing);
#   elections: 22 strict R1/tt88 tail-tie + 5 jrc865-arithclear-v1 tier-3) ->
#   terminal_jr_sp_restore_bbn875.py [bbn875-termjr-sp] (babylonFrontierCureBBN875
#   wave: NEW LAST seat AFTER BATCH D replay-fidelity law — materializes the
#   delay-slot `addiu $sp,$sp,+K` frame restore before 10 emitted terminal
#   `jr $ra` returns whose delay slot fell OUTSIDE the primary body extent
#   (symbol-split class; ELF-word ISA truth + alloc arithmetic, zero address
#   literals; 2 island fragments disclosed skip-noframe); self-auditing
#   --check --expect 10 pin; docs/babylonFrontierCureBBN875_impl_2026-12-06.md). #
#   direct_j_shell_owner_brg878.py [brg878-jshellseat] shadowed zero-extent shell owner reseat
#   (#20 LAST corpus-writing seat, AFTER bfu877-handlertable #19: exact-key tool_synthesized_static
#   shells seated over cells whose word-carrying extent owner lives under a DIFFERENT key lose the
#   slot to cp26 R1/tt88-elected carriers via bs259/bm252-shape WIRING trampolines + carrier resume
#   dispatch; registry rows and main.c's two printed counters NEVER move; guest-ELF ISA consumer
#   verification; §F abort both paths; SELF-AUDITING --check --expect 9;
#   docs/directJShellOwnerBRG878_impl_2026-12-06.md carries the enumerable whole-corpus census). #
#   Full ceremony ends DRIFT-ZERO against gen/recomp/** INCLUDING
#   resume_cell_cover_ll520.{c,h} under --compare-gen (regenWiringRG540).
#
# Usage: regen_pipeline.sh <emit.toml> <out-dir> --expect-era <frozen-pin-era|ground-truth> [--compare-gen] [--promote-emitter SHA256] [--rom PATH]
#   --compare-gen: after emitting into out-dir, diff vs gen/recomp/** (REPRO-GATE).
#   --rom: carrier ROM for the ll520 wave-2 tail-tie election; default campaign path,
#     ALWAYS md5-pinned (70de1eab…) BEFORE compute — the election is ROM-derived.
#   --promote-emitter: [emitterIdentityLU344] typed acknowledgment for legitimate future
#     emitter promotions only; frozen-pin-era ceremonies otherwise refuse a non-declared
#     emitter BEFORE compute. See scripts/exec_lane/emitter_identity.sh.
#   --expect-era: REQUIRED, no default. Names the guest-ELF naming era this ceremony
#     asserts, and is checked by scripts/exec_lane/elf_identity.sh BEFORE any compute.
#     There is deliberately NO permissive default and NO auto-derivation: the era is
#     NOT derivable from anything this script binds. The emit TOML carries an
#     `elf_path` — a mutable *location*, not an era *claim* — so deriving the
#     expectation from the same file under test is circular: it would agree with the
#     binding exactly when the binding is wrong (that is the hole: the file at
#     rom_build/build/ijim_game.elf changed naming era mid-cycle, 2026-11-22 12:12,
#     and XNORM is invariant to that difference, so no behavioral gate can see it).
#     Fail-closed beats convenience here.
# Exit non-zero on any step failure. Pinned binary identity is printed.
set -euo pipefail
usage_regen() {
  echo "Usage: ${0##*/} <emit.toml> <out-dir> --expect-era <frozen-pin-era|ground-truth> [--compare-gen] [--rom PATH]" >&2
}
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
TOML=""; OUT=""; MODE=""; EXPECT_ERA=""; PROMOTE_EMITTER=""
# [regenWiringRG540] RC527 tail-tie gate input: the retail ROM image whose bytes
# settle ELF-vs-anchor owner election for the ll520 wave-2 replay. Declared IDENTITY
# PIN below (md5 per docs/dmaReturnCoverRC527_impl_2026-11-27.md carrier line); an
# alternative path may be passed with --rom but MUST still satisfy the pin. This is a
# ceremony INPUT operand, not an env knob: without it the corpus cannot be reproduced.
ROM_DEFAULT="$ROOT/../Indiana Jones and the Infernal Machine (USA).z64"
ROM_MD5_PIN="70de1eab508596b6bbefd168b5d07194"
while [ $# -gt 0 ]; do
  case "$1" in
    --rom)
      [ $# -ge 2 ] || { echo "BAD-INPUT: --rom requires a path" >&2; usage_regen; exit 2; }
      ROM_OVERRIDE=$2; shift 2 ;;
    --rom=*) ROM_OVERRIDE=${1#--rom=}; shift ;;
    --expect-era)
      [ $# -ge 2 ] || { echo "BAD-INPUT: --expect-era requires a token" >&2; usage_regen; exit 2; }
      EXPECT_ERA=$2; shift 2 ;;
    --expect-era=*) EXPECT_ERA=${1#--expect-era=}; shift ;;
    --compare-gen)  MODE=--compare-gen; shift ;;
    --promote-emitter)
      # [emitterIdentityLU344] priced-one-line promotion escape: type the FULL sha256 of
      # the new emitter binary you are knowingly certifying with. Guard refuses unless
      # typed==actual; a promoted corpus must re-declare .emitter in its committed MANIFEST.
      [ $# -ge 2 ] || { echo "BAD-INPUT: --promote-emitter requires a sha256 literal" >&2; usage_regen; exit 2; }
      PROMOTE_EMITTER=$2; shift 2 ;;
    --promote-emitter=*) PROMOTE_EMITTER=${1#--promote-emitter=}; shift ;;
    -h|--help)      usage_regen; exit 2 ;;
    --*)            echo "BAD-INPUT: unrecognized flag '$1'" >&2; usage_regen; exit 2 ;;
    *)
      if [ -z "$TOML" ]; then TOML=$1
      elif [ -z "$OUT" ]; then OUT=$1
      else echo "BAD-INPUT: too many positional arguments ('$1')" >&2; usage_regen; exit 2; fi
      shift ;;
  esac
done
[ -n "$TOML" ] || { echo "BAD-INPUT: <emit.toml> is required" >&2; usage_regen; exit 2; }
[ -n "$OUT" ]  || { echo "BAD-INPUT: <out-dir> is required" >&2; usage_regen; exit 2; }
if [ -z "$EXPECT_ERA" ]; then
  echo "BAD-INPUT: --expect-era is REQUIRED (no permissive default, no auto-derivation)." >&2
  echo "BAD-INPUT: a wrong-era guest ELF is invisible to XNORM and to every behavioral" >&2
  echo "BAD-INPUT: gate, so the era must be asserted explicitly by the caller." >&2
  echo "BAD-INPUT: guard: scripts/exec_lane/elf_identity.sh" >&2
  usage_regen; exit 2
fi
TOML=$(realpath "$TOML"); OUT=$(realpath "$OUT")
# [regenWiringRG540] ROM identity assertion AFTER TOML binding and BEFORE any compute
# (elf_identity/emitter_identity class): the ll520 wave-2 tail-tie election is a pure
# function of these bytes; a wrong carrier silently re-elects owners and the ceremony
# drifts against the promoted corpus instead of reproducing it. Fail-closed.
RG_ROM=${ROM_OVERRIDE:-$ROM_DEFAULT}
if ! [ -r "$RG_ROM" ]; then
    echo "BAD-INPUT: ROM image unreadable: $RG_ROM (--rom PATH overrides path, NEVER the pin)" >&2
    exit 2
fi
RG_ROM_MD5=$(md5sum "$RG_ROM" | cut -d' ' -f1)
if [ "$RG_ROM_MD5" != "$ROM_MD5_PIN" ]; then
    echo "BAD-INPUT: ROM md5 $RG_ROM_MD5 != declared pin $ROM_MD5_PIN ($RG_ROM)" >&2
    echo "BAD-INPUT: ll520 wave-2 [rc527-tailtie] election is ROM-derived; a different" >&2
    echo "BAD-INPUT: carrier cannot reproduce the shipped corpus. Refusing before compute." >&2
    exit 2
fi
echo "== ROM identity OK md5=$RG_ROM_MD5 path=$RG_ROM"
# [fiFI300] IJIM_NREC_PIN: declared alternative emitter binary for GENERATOR-repair
# waves (docs/bindingRepairFI300_impl_2026-11-25.md). DEFAULT remains the shared
# pinned binary byte-for-byte; an override is honored only when explicitly exported,
# its identity is always printed next, so no ceremony can silently swap tools.
PIN=${IJIM_NREC_PIN:-$ROOT/third_party/N64Recomp/build/N64Recomp}
mkdir -p "$OUT"
# Bind output_func_path to THIS out-dir (the pinned tool reads it from the TOML;
# prior lanes edited it in-place per regen — we materialize an equivalent copy).
EMIT_TOML="$OUT/emit_config_used.toml"
sed -E "s|^output_func_path = .*|output_func_path = \"$OUT\"|" "$TOML" > "$EMIT_TOML"
# [elfIdentity] S151 — guest-ELF identity assertion, AFTER TOML binding and BEFORE
# the pinned emitter, so a wrong-era binding aborts at second zero instead of after
# the ~16-min emit. WHY HERE AND WHY EXPLICIT: the emitter reads the guest ELF named
# by `elf_path` in $EMIT_TOML; XNORM is invariant to naming era
# (docs/CANONICAL_BANK_substrate_2026-11-23.md), so this explicit assertion is the
# only thing that can catch a wrong-era ceremony. PIPE_ELF is resolved from the SAME
# TOML the emitter reads (single source of truth) and is reused for the manifest
# name-set law below, replacing the hardcoded unversioned literal that used to sit at
# the gen_manifest.py argument — that literal was the exposure (it silently followed
# whatever the mutable file had become, and could diverge from the emitter's own
# elf_path, mixing eras between emitted bodies and manifest symbols).
PIPE_ELF=$(sed -nE 's/^[[:space:]]*elf_path[[:space:]]*=[[:space:]]*"([^"]*)".*/\1/p' "$EMIT_TOML" | head -1)
bash "$ROOT/scripts/exec_lane/elf_identity.sh" --elf "$PIPE_ELF" --era "$EXPECT_ERA"
# [regenNewElf-fsretarget] VA-keyed function_sizes retarget (era-generic):
# config function_sizes entries are name-keyed extents grown beyond the ELF
# symtab; a naming-era rename at the same head VA silently orphaned them
# (guest_proc1_8002dd8c/guest_raw1_81039198/ovl_island_41092558 in the
# rom-match-20261211 era). For each entry whose name is ABSENT from the
# bound ELF's sized-FUNC universe, resolve the historical name to its head
# VA via the tree's committed symbols.csv, retarget to the ELF name seated
# at that VA, and grow the size to max(config_size, ELF_size) (the config
# growth law is monotone; a newer ELF extent already larger wins). Names
# present in the ELF pass through byte-identical (frozen era untouched);
# unmappable names are DISCLOSED and kept verbatim (tool behavior
# unchanged). Bidirectional: the reverse era retargets back the same way.
python3 - "$EMIT_TOML" "$PIPE_ELF" "$ROOT/gen/recomp/symbols.csv" <<'PYEOF'
import csv, re, subprocess, sys
toml_path, elf_path, sym_path = sys.argv[1:4]
txt = open(toml_path).read()
out = subprocess.check_output(["readelf", "-sW", elf_path], text=True)
by_name, by_va = {}, {}
for line in out.splitlines():
    p = line.split()
    if len(p) >= 8 and p[3] == "FUNC":
        try:
            va, sz = int(p[1], 16), int(p[2])
        except ValueError:
            continue
        if sz > 0 and p[6] != "ABS":
            nm = p[7].split("@")[0]
            by_name[nm] = (va, sz)
            by_va.setdefault(va, (nm, sz))
old = {}
try:
    for row in csv.DictReader(open(sym_path)):
        old[row["name"]] = (int(row["vram"], 16),
                            int(row["size"], 16) if row["size"] else 0)
except FileNotFoundError:
    pass
# ELF sections (for synthesized manual_func section names): [Nr] Name Type
# Addr Off Size ... -- pick the PROGBITS section containing a VA.
sections = []
try:
    sout = subprocess.check_output(["readelf", "-SW", elf_path], text=True)
    for line in sout.splitlines():
        p = line.replace("[", " ").replace("]", " ").split()
        if len(p) >= 6 and p[0].isdigit() and p[2] == "PROGBITS":
            try:
                addr, size = int(p[3], 16), int(p[5], 16)
            except ValueError:
                continue
            if size:
                sections.append((addr, addr + size, p[1]))
except Exception:
    sections = []
def section_of(va):
    for lo, hi, nm in sections:
        if lo <= va < hi:
            return nm
    return ".ovl.text" if va >= 0x41000000 else ".main.text"
pat = re.compile(r'(\{\s*name = )"([^"]+)"(, size = )0x([0-9A-Fa-f]+)')
def repl(m):
    name, size = m.group(2), int(m.group(4), 16)
    if name in by_name:
        return m.group(0)
    va = old[name][0] if name in old else None
    if va is None:
        # [regenCorrectedElf] suffix-VA fallback: after a corpus promotion the
        # committed symbols.csv carries the NEW-era name, so the historical
        # name (guest_proc1_8002dd8c etc.) no longer resolves via `old`.
        # Era-generic synthetic names embed their head VA as a hex suffix
        # (0x8002DD8C -> runtime VA 0x4002DD8C; 0x81039198 -> 0x41039198).
        suf = re.search(r'_([0-9A-Fa-f]{8})$', name)
        if suf:
            v0 = int(suf.group(1), 16)
            for cand in (v0, v0 - 0x40000000):
                if cand in by_va:
                    va = cand
                    break
    if va is not None and va in by_va:
        newname, elfsize = by_va[va]
        newsize = max(size, elfsize)
        print(f"[regenNewElf-fsretarget] {name} -> {newname} va=0x{va:08X} "
              f"size 0x{size:X}->0x{newsize:X} (ELF size {elfsize})")
        return f'{m.group(1)}"{newname}"{m.group(3)}0x{newsize:X}'
    print(f"[regenNewElf-fsretarget] DISCLOSED: {name} absent from ELF and "
          f"unmapped by VA (kept verbatim)", file=sys.stderr)
    return m.group(0)
newtxt, n = pat.subn(repl, txt)
# --- stubs=[...] normalization + absorbed-stub segmentation restoration
# (same VA-keyed law; discovered live: emitter refuses "stubbed out ... but
# does not exist" for names absorbed into a grown ELF extent, and an
# uncapped grown extent swallows data-blob words the analysis rejects).
# Keep names present in the ELF universe or defined by
# [[input.manual_funcs]]; retarget a stub whose head VA now carries a
# renamed ELF head; for a stub merely INTERIOR to a grown extent, restore
# its frozen segmentation: synthesize a [[input.manual_funcs]] entry at
# the stub VA with its committed extent (section from the bound ELF),
# keep the stub entry, and cap the containing head via a synthesized
# function_sizes entry at (stub_va - head_va) UNLESS an existing
# function_sizes entry already spans past the stub VA (deliberate mega
# extent, e.g. present_title_artwork_menu). Era-generic: in the frozen
# era every stub name is present in the ELF, so nothing fires.
manual_names = set(re.findall(
    r'\[\[input\.manual_funcs\]\][^\[]*?name = "([^"]+)"', newtxt, re.S))
fs_sizes = {}
for mm in re.finditer(r'\{\s*name = "([^"]+)", size = (0x[0-9A-Fa-f]+)', newtxt):
    fs_sizes[mm.group(1)] = int(mm.group(2), 16)
synth_manuals = []   # (name, va, size)
synth_caps = {}      # head_name -> cap_size (min over absorbed stubs)
def stub_repl(m):
    names = re.findall(r'"([^"]+)"', m.group(2))
    kept = []
    for name in names:
        if name in by_name or name in manual_names:
            kept.append(name)
            continue
        if name not in old:
            print(f"[regenNewElf-fsretarget] stub DISCLOSED-KEPT {name} "
                  f"(absent from ELF, no committed VA mapping)", file=sys.stderr)
            kept.append(name)
            continue
        va, osize = old[name]
        if va in by_va:
            newname = by_va[va][0]
            print(f"[regenNewElf-fsretarget] stub {name} -> {newname} "
                  f"va=0x{va:08X} (head rename)")
            kept.append(newname)
            continue
        containing = [(hva, hnm, hsz) for hva, (hnm, hsz) in by_va.items()
                      if hva < va < hva + hsz]
        if containing:
            hva, hnm, hsz = containing[0]
            synth_manuals.append((name, va, osize))
            kept.append(name)
            cap = va - hva
            existing = fs_sizes.get(hnm)
            if existing is None and cap and synth_caps.get(hnm, 1 << 62) > cap:
                synth_caps[hnm] = cap
                print(f"[regenNewElf-fsretarget] stub ABSORBED {name} "
                      f"va=0x{va:08X} inside {hnm} (head 0x{hva:08X} "
                      f"elfsize {hsz}): manual_func synthesized, cap=0x{cap:X}")
            else:
                print(f"[regenNewElf-fsretarget] stub ABSORBED {name} "
                      f"va=0x{va:08X} inside {hnm}: manual_func synthesized, "
                      f"NO cap (existing function_sizes {existing})")
            continue
        print(f"[regenNewElf-fsretarget] stub DISCLOSED-KEPT {name} "
              f"va=0x{va:08X} (no ELF extent contains it)", file=sys.stderr)
        kept.append(name)
    return m.group(1) + ",".join(f'"{x}"' for x in kept) + m.group(3)
newtxt, ns = re.subn(r'(?m)^(stubs\s*=\s*\[)(.*?)(\])', stub_repl, newtxt, flags=re.S)
# [regenNewElf] NOTE: a generalized grown-head cap+synth pass was tried
# and REMOVED (measured: it broke cp26 R1/tt88 elections whose candidates
# changed origin elf_sym->manual_func; interior-target branches into
# grown extents are handled by the emitter create-static probe instead).
# Only the stub-absorbed cap above remains (data-blob analysis failure).
for hnm, cap in synth_caps.items():
    entry = (f'    {{ name = "{hnm}", size = 0x{cap:X} }},'
             f'  # [regenNewElf-absorbed-stub cap]\n')
    fm = re.search(r'(?m)^function_sizes\s*=\s*\[\n', newtxt)
    if not fm:
        print(f"[regenNewElf-fsretarget] REFUSE: no function_sizes list to cap {hnm}",
              file=sys.stderr); sys.exit(2)
    newtxt = newtxt[:fm.end()] + entry + newtxt[fm.end():]
    print(f"[regenNewElf-fsretarget] cap inserted {hnm} size=0x{cap:X}")
# [ckptQuiescenceBisect] jalr-reachable segmentation restoration (measured
# 2026-12-11): dispatch_expired_timer_callbacks reaches 0x4102C3A8 via
# jalr $v0 (guest function-pointer dispatch). In the rom-match-20261211 ELF
# the 3-insn island ovl_island_4102c3a8 (0xC, committed extent) is absent
# from the symtab and sithAIAwareness_Update @0x4102C3B4 is ABS-typed
# (size 0x23C incl. the island span), so neither enters the sized-FUNC
# universe and the emitter emits no body/registry head at either VA ->
# FUNC-UNMAPPED-REFUSE rc=47 on ckpt resumes (ck5g A/B proven: restoring
# the committed pair segmentation (island 0xC + Update 0x230, next head
# @0x4102C5E4) un-quiesces the leg to rc44). Era-generic guard: fires only
# when the VA has no sized-FUNC head in the bound ELF (frozen/ground-truth
# eras carry real heads there -> untouched).
# [regenNameAudit] the interior manual carries the seg label (config_used.toml):
# the name-audit ELF's sized FUNC sithAIAwareness_Update @0x4102C3A8 owns the
# plain name, so synthesizing a manual with that name would collide at emit.
for _nm, _va, _os in [("ovl_island_4102c3a8", 0x4102C3A8, 0xC),
                      ("sithAIAwareness_Update_seg", 0x4102C3B4, 0x230)]:
    if _va not in by_va and _nm not in manual_names:
        synth_manuals.append((_nm, _va, _os))
        print(f"[ckptQuiescenceBisect-fsretarget] jalr-reachable pair "
              f"restored {_nm} va=0x{_va:08X} size=0x{_os:X}")
for name, va, osize in synth_manuals:
    newtxt += (f'\n[[input.manual_funcs]]\nname = "{name}"\n'
               f'section = "{section_of(va)}"\nvram = 0x{va:08X}\n'
               f'size = 0x{osize:X}\n')
    print(f"[regenNewElf-fsretarget] manual_func synthesized {name} "
          f"vram=0x{va:08X} size=0x{osize:X} section={section_of(va)}")
if n or ns or synth_manuals or synth_caps:
    open(toml_path, "w").write(newtxt)
print(f"[regenNewElf-fsretarget] function_sizes scanned={n} stubs lists={ns} "
      f"synth_manuals={len(synth_manuals)} synth_caps={len(synth_caps)}")
PYEOF
# recompFragile [va-census] VA-keyed fail-closed census gate (BEFORE emit):
# validates the FINAL emit TOML the emitter will read — every manual
# (unique VA/name, extent inside its declared ELF section, ELF-head XOR
# interior XOR declared exception in va_bindings.toml, no ELF-FUNC name
# collision), every VA-bindings stub/function_sizes entry (names
# REGENERATED from bindings VAs via --write: a corpus rename changes
# generated names only), every woven intra_alias pc inside an extent, and
# every sized ELF FUNC VA claimed by the committed corpus VA set. Any
# violation exits 2 naming the VA/name and `set -e` aborts the ceremony
# HERE — never a silent emit that would die rc47 at first guest reach.
# Spec + laws: scripts/exec_lane/va_census.py; table: va_bindings.toml.
python3 "$ROOT/scripts/exec_lane/va_census.py" \
    --toml "$EMIT_TOML" --elf "$PIPE_ELF" \
    --bindings "$ROOT/scripts/exec_lane/va_bindings.toml" \
    --symbols "$ROOT/gen/recomp/symbols.csv" \
    --intra "$ROOT/gen/recomp/intra_alias.toml" \
    --write
# [emitterIdentityLU344] LU2 — emitter-binding assertion, second identity guard sitting
# between the era guard and the emit (both cheap asserts BEFORE any compute; docs/
# reproDriftJT342_impl_2026-11-26.md adjudication). Under --expect-era frozen-pin-era the
# ceremony's N64Recomp MUST equal the corpus's declared binding (MANIFEST .emitter.sha256
# once promoted; governance literal eeb45130… today), else REFUSE naming both hashes —
# closing the DRIFT-ZERO×2-shared-wrong-pin silent-certification class. Normal regens under
# other era tokens see only a disclosed NOT-ENFORCED note; legitimate promotions pass
# --promote-emitter <new-sha>. Resolution lives in scripts/exec_lane/emitter_identity.sh.
GUARD_ARGS=(--pin "$PIN" --era "$EXPECT_ERA")
if [ -f "$ROOT/gen/recomp/MANIFEST.json" ]; then
  GUARD_ARGS+=(--manifest "$ROOT/gen/recomp/MANIFEST.json")
fi
[ -z "${PROMOTE_EMITTER:-}" ] || GUARD_ARGS+=(--allow-emitter-sha "$PROMOTE_EMITTER")
bash "$ROOT/scripts/exec_lane/emitter_identity.sh" "${GUARD_ARGS[@]}"
# [emitterBindLU344] LU1 — capture emitter identity AT EMIT TIME into MANIFEST.json via
# gen_manifest.py (additive "emitter" key; existing fields untouched). Fail-closed on an
# unreadable binary was enforced by the guard above (rc=3 MISSING-ANCHOR).
IJIM_EMITTER_SHA256=$(sha256sum "$PIN" | cut -d' ' -f1); export IJIM_EMITTER_SHA256
IJIM_EMITTER_PATH=$PIN; export IJIM_EMITTER_PATH
IJIM_NREC_PIN_EXPORTED=$([ -n "${IJIM_NREC_PIN:-}" ] && echo yes || echo no); export IJIM_NREC_PIN_EXPORTED
echo "== emitter sha256:$([ -n "${IJIM_NREC_PIN:-}" ] && echo ' [IJIM_NREC-PIN OVERRIDE]'):"; sha256sum "$PIN"
( cd "$ROOT" && "$PIN" "$EMIT_TOML" > "$OUT/nrecomp_stdout.log" 2>&1 )
echo "== tool rc=$? emitted_bodies=$(grep -c '^void .*uint8_t\* rdram' "$OUT/funcs.h" || true)"
# manual_funcs extras parsed straight from the TOML for the manifest name-set law
# [regenNewElf] parse $EMIT_TOML (the file the emitter actually read, incl.
# VA-retarget/synthesized entries), not the caller's pre-stage $TOML --
# single-source-of-truth law, same fix class as PIPE_ELF above.
EXTRAS=$(python3 - "$EMIT_TOML" <<'EOF'
import re,sys
t=open(sys.argv[1]).read()
blocks=re.findall(r"\[\[input\.manual_funcs\]\]\s*\nname = \"([^\"]+)\"(?:[^\[]*)?vram = (0x[0-9A-Fa-f]+)\s*\nsize = (0x[0-9A-Fa-f]+)", t)
print(" ".join(f"--extra {n}:{v}:{s}" for n,v,s in blocks))
EOF
)
cd "$OUT"
python3 "$ROOT/scripts/exec_lane/shell_refusals.py"        ijim_game.c --elf "$PIPE_ELF" --toml "$EMIT_TOML" --bindings "$ROOT/scripts/exec_lane/va_bindings.toml"
python3 "$ROOT/scripts/exec_lane/zero_store_normalizer.py" ijim_game.c
# [regenWiringRG540 RELOCATION NOTICE — read before "restoring" transforms
# #11/#12 to their old pre-gen_manifest seats.] fq529 and so533 historically
# ran LAST-LAST over the materialized corpus (commits 00362b5ed / 50559359d,
# both AFTER every base stage incl store_explicit_tj16), but sat EARLY here
# since promotion. That early seat is INCOMPATIBLE with the shipped bytes:
# store_explicit_tj16's MEM_W matcher (scripts/exec_lane/store_explicit_tj16.py
# LINE regex; docstring: "NO call parens") refuses an `IJIM_F32_VIEW(ctx,n)`
# rvalue, so curing BEFORE it leaves exactly 15 float stores unconverted as
# plain `MEM_W(...) = IJIM_F32_VIEW(...)` while the promoted corpus carries
# them tagged `ijim_exec_st32(...) /*[tj16-st32]*/` (measured single-class
# 15-line hunk census in orchestrator regenA forensics
# upstream repro gate cross-checked by lane probeA replay). The pair
# now runs immediately AFTER store_explicit_tj16 below — true replay
# chronology. Trade-off disclosed: gen_manifest's ijim_game_c sha again attests
# PRE-cure text; that matches the SHIPPED MANIFEST.json itself (last written by
# ceremony at SL524 ea83bd22a, i.e. pre-fq529), no gate consumes that field
# (emitter_identity.sh reads only .emitter), and REPRO-GATE never compared
# MANIFEST.json. fq529's paren-free index form was individually compatible
# with the st32 matcher; the PAIR moves together because #12 must run
# immediately after #11 (their own wiring law) and split seats would create a
# partial-cure window no historical corpus state ever had.)
LANE_META=${LANE_META:-lane=regen}
DELTA_META=${DELTA_META:-delta=n/a}
CENSUS_META=${CENSUS_META:-census=n/a}
python3 "$ROOT/scripts/exec_lane/gen_manifest.py" \
    "$PIPE_ELF" \
    funcs.h "$EMIT_TOML" . $EXTRAS \
    --meta "$LANE_META" --meta "$DELTA_META" --meta "$CENSUS_META"
python3 "$ROOT/scripts/exec_lane/gen_registry.py" symbols.csv .
IJIM_SYMBOLS_CSV="$OUT/symbols.csv" python3 "$ROOT/scripts/exec_lane/jal_link_fidelity.py" ijim_game.c
# isrTailJumpS16 [tj16] disclosed transform #4 (LAST-LAST: must run AFTER
# jal_link_fidelity so its [es6-jalink-v2] markers are visible and genuine JAL
# sites are excluded from the tail-transfer rewrite; see script docstring).
IJIM_SYMBOLS_CSV="$OUT/symbols.csv" python3 "$ROOT/scripts/exec_lane/tail_transfer_tj16.py" ijim_game.c
# fallthroughPassBN253 [bn253-fallthrough] disclosed transform #9 (runs AFTER
# tail_transfer_tj16 so its rewritten tails are visible as SATISFIED edges and
# BEFORE store_explicit_tj16/bm252/cp26 whose anchors are head/mid-body/tables =
# line-disjoint from these `;}`-tail insertions). GENERAL walk-off cure: candidates
# measured by the bare_return_census grammar joined with symbols.csv extents +
# ROM adjacency law (last decoded word + 4 == next region start, main span only);
# links ONLY into already-lifted faithful bodies via IJIM_TAIL_EDGE_PC; shells are
# reported SHELL_BLOCKED never linked; every edge seam_bridge_bm252 owns is in the
# tool's BM_OWNED_EDGES skip set (pre-cure detection here, post-cure detection on
# committed trees — never double-linked); unmeasurable candidates abort loudly.
python3 "$ROOT/scripts/exec_lane/fallthrough_bridge_bn253.py" \
    --game-c ijim_game.c --symbols symbols.csv --pipeline \
    --report "$OUT/bn253_census.json"
# isrTailJumpS16 [tj16] disclosed transform #5 (store-pass seat: line-disjoint
# from all others; restores explicit-store semantics for every sw - see
# docstring. [regenWiringRG540]: fq529/so533 now run AFTER this line because
# this matcher must see RAW emitted rvalues — see RELOCATION NOTICE above.)
python3 "$ROOT/scripts/exec_lane/store_explicit_tj16.py" ijim_game.c
# fprPairSemanticsFQ529 [fq529-foddidx] disclosed transform #11 + singleWriteOddFamilySO533
# [so533-odd32fr] disclosed transform #12 (RELOCATED here by regenWiringRG540;
# full relocation rationale in the NOTICE above zero_store_normalizer). Semantics
# UNTOUCHED — pure addressing cures, zero authored data, zero env knobs:
#   #11 f_odd[(n-1)*2] -> f_odd[(n-1)*2+1] (VR4300 FR=0 pair-single high-half law;
#       ctx.f_odd bound to &ctx.f0 in src/exec_core/ijim_exec_ctx.c, layout pins in
#       ijim_recomp_contract.h; fail-closed on even n / unexpected shape / mixed state);
#   #12 f_odd[(n-1)*2+1] -> IJIM_F32_VIEW(ctx, n) (runtime Status.FR dispatch so the
#       five ROM-side FR=1 bodies read odd n as its OWN register; FR=0 path keeps #11's
#       law byte-for-byte; ground truth ares interpreter-fpu.cpp + n64brew COP1 table;
#       docs/fprPairSemanticsFQ529_impl_2026-11-27.md class E_semantics,
#       docs/singleWriteOddFamilySO533_impl_2026-11-28.md). Both are idempotence-guarded
#       fail-closed on mixed cured/raw state, and both historically ran LAST over the
#       corpus (commits 00362b5ed 50559359d) — this seat is the replay-truth order.
python3 "$ROOT/scripts/exec_lane/fpr_pair_odd_index_fq529.py" ijim_game.c
python3 "$ROOT/scripts/exec_lane/odd32_fr_view_so533.py" ijim_game.c
# pagerChainCureBM252 [bm252-seam] disclosed transform #8 (runs AFTER tj16 so the
# tail-edge primitive + es6-jalink-v2 witnesses exist, BEFORE cp26 because cp26 owns
# the seam-1 RETURN LEG alias row pc=0x40036158 in gen/recomp/intra_alias.toml --
# hence --pipeline here skips exactly that leg; every other bridge is a pure
# control-flow insertion IJIM_TAIL_EDGE_PC(<pc>) joining already-lifted faithful
# bodies {8F4->8F8, 9CC->island@9D4, A54->A58, A5C->A60, AE0->B00, B44->island@B48
# + live-stub fold law, BD0(DA8)->island@DAC} plus shell-to-body handoffs at ACC/B60
# with interior dispatch labels; zero authored data; see script docstring).
python3 "$ROOT/scripts/passes/seam_bridge_bm252.py" \
    --game-c ijim_game.c --registry-c registry_table.c --pipeline
# contPreserveEretS26 [cp26] disclosed transform #6 (needs the FINAL
# emitted word-comment/label shape untouched by earlier stages, and appends
# ONLY: interior resume dispatch blocks, registry alias rows and the
# ijim_intra_pcs table; every demand key comes from gen/recomp/intra_alias.toml
# and is containment-MEASURED here or the stage aborts loudly -- see tool
# docstring). Alias input lives in-tree so a regen can never drift silently.
# [flFL303 provenance SPLIT]: the promoted corpus layers cp26-NATIVE installs
# first and staleRaResumeFK302 cohort keys LAST (fkJ2 ascending insertion AFTER
# ax237 — docs/staleRaResumeFK302_impl commits 0092e92..35dd7a7). cp26 APPENDS
# its rows/dispatch lines; replaying the FK-era demands through it would place
# them historically-early and reorder the artifacts (measured REPRO-GATE diff:
# ordering-only). So cp26 consumes a derived toml EXCLUDING the demands whose
# provenance string names staleRaResumeFK302/[fkJ*; those are installed by the
# fkJ2 safe-twin below at the historical position. Split is marker-derived
# (zero pc literals), counts printed both sides, fail-closed on empty either
# side of the split.
python3 - "$ROOT/gen/recomp/intra_alias.toml" "$OUT/intra_alias_cp26only.toml" <<'PYEOF'
import re, sys
src, dst = sys.argv[1], sys.argv[2]
txt = open(src).read()
parts = re.split(r"(?m)(?=^\[\[alias\]\])", txt)   # LINE-ANCHORED: never splits
# inside "#   [[alias]]" refusal-note comments (af73 block would become phantom demand)
head = parts[0]
keep, fk = [], []
for p in parts[1:]:
    m = re.search(r'demand = "(.*?)"', p, re.S)
    prov = m.group(1) if m else ""
    (fk if ("staleRaResumeFK302" in prov or "[fkJ" in prov) else keep).append(p)
if not keep or not fk:
    print(f"[flFL303] REFUSE: alias split degenerate cp26={len(keep)} fk={len(fk)}", file=sys.stderr)
    sys.exit(2)
open(dst, "w").write(head + "".join(keep))
print(f"[flFL303] alias split: cp26-native={len(keep)} -> {dst} | fkJ2-safe-twin={len(fk)}")
PYEOF
python3 "$ROOT/scripts/exec_lane/intra_body_alias_cp26.py" \
    --game-c ijim_game.c --registry-c registry_table.c --registry-h registry_table.h \
    --symbols symbols.csv --config "$EMIT_TOML" \
    --aliases "$OUT/intra_alias_cp26only.toml"
# shellLiftBS259 [bs259-handoff] disclosed transform #10 (runs AFTER cp26 whose alias
# pcs are verified disjoint from our containers' spans, BEFORE cpu_block_charge_ax so
# ax237 instruments the FINAL text including handoff stubs/dispatch/tail edges exactly
# like the bm252/cp26 shapes it already tolerates). Lift wave for BN253's 19
# SHELL_BLOCKED edges: six island-inline continuations get cp26-key-law HANDOFF stubs
# at their registry keys + interior resume dispatch in their elf_sym containers +
# IJIM_TAIL_EDGE_PC appends on the sixteen measured severed walk-off tails; every
# claim re-measured fail-closed at apply time (containment, adjacency last_pc+4==pc,
# count==1 anchors). docs/shellLiftBS259_impl_2026-11-24.md.
python3 "$ROOT/scripts/passes/handoff_lift_bs259.py" \
    --game-c ijim_game.c --symbols symbols.csv --config "$EMIT_TOML"
# cpuBlockChargeAX237 [ax237] disclosed transform #7 (LAST-LAST: instruments the
# FINAL emitted text including every cp26 island/tj16 rewrite; pure insertion, so
# all earlier stages' markers stay byte-intact; refuses to write on ANY invariant
# violation — see scripts/exec_lane/cpu_block_charge_ax.py docstring).
BLKCHG_CENSUS="$OUT/blkchg_census.json"
python3 "$ROOT/scripts/exec_lane/cpu_block_charge_ax.py" \
    ijim_game.c ijim_game.blkchg.tmp | tee "$BLKCHG_CENSUS"
mv -f ijim_game.blkchg.tmp ijim_game.c
# staleRaResumeFK302 [fkJ1] disclosed transform #11 (worldDepthFL303 wiring; see
# header). ISA-truth jalr link injection over the FINAL charged text; runs AFTER
# ax237 because that is the exact incremental order in which the promoted corpus
# was built (docs/staleRaResumeFK302_impl_2026-11-25.md commits 0092e92..35dd7a7),
# so a fresh regen lands byte-identical by construction of replay. Idempotency:
# MARK /*[fkFK302-jalrlink-v1]*/ present -> loud NO-OP exit 0 (rerun-safe).
python3 "$ROOT/scripts/passes/jalr_link_fk302.py" ijim_game.c
# winCrash47b [bk47b-ballink-v1] disclosed transform (see bal_link_47b.py
# header): REGIMM branch-and-link fidelity — BLTZAL/BGEZAL assign
# $ra := PC+8 UNCONDITIONALLY (Ares interpreter-ipu.cpp ground truth),
# the remaining member of the es6-jal / fk302-jalr link-omission class.
# GSM subframe/lpc/synthesis exploit the never-taken bltzal $zero as a
# pure link idiom ($t3/table-base := $ra+off == their own branch
# target, 6/6 arithmetic census); without it $t3 poisoned to stale
# $ra+off (0x410B3238 door misread, winCrash47 successor
# MEM-TRANSLATE @0x410B327C). Pure insertion after ax237 like fk302;
# idempotency guard = MARK-present short-circuit inside the script.
python3 "$ROOT/scripts/exec_lane/bal_link_47b.py" ijim_game.c
# staleRaResumeFK302 [fkJ2] safe-twin key installer (disclosed cp26 pristine-only
# hazard FK302 §3a: intra_body_alias_cp26.py re-apply on installed state DUPLICATES
# alias gotos — this lane never routes materialized trees through it). Reads the
# SAME committed gen/recomp/intra_alias.toml and installs only demands whose
# (goto L_PC + registry row) pair is absent; per-pc containment law mirrors cp26
# incl R1/tt88 exact-TAIL-TIE election, refusals listed non-fatal.
# HISTORY REPLAY LAW (flFL303): the promoted corpus accumulated these keys in
# THREE dated batches — 0092e92 yield-key, 8fee327 95-key STATIC-member cohort,
# 35dd7a7 witnessed wall — and the pre-FK registry contains historically
# NON-MONOTONIC segments, so anchor-scan insertion is batch-order sensitive
# (measured: one-pass 97 install differed from history in exactly 14 ordering
# lines). We therefore replay the installer once per batch, in commit order,
# batch membership derived ONLY from demand-string provenance markers computed
# from the committed toml at runtime (zero hardcoded pcs), fail-closed if any
# batch is empty or a member double-counts.
python3 - "$ROOT/gen/recomp/intra_alias.toml" <<'PYEOF' > "$OUT/fkj2_batches.txt"
import re, sys
txt = open(sys.argv[1]).read()
blocks = re.findall(r'(?m)^\[\[alias\]\]\npc = (0x[0-9A-Fa-f]+)\ndemand = "(.*?)"', txt, re.S)
A = [p for p, d in blocks if 'created by [fkJ1]' in d]                    # 0092e92
B = [p for p, d in blocks if 'STATIC member ([fkJ1]' in d]                # 8fee327
D = [p for p, d in blocks if 'jalrReturnCoverJRC865' in d]                # JRC865 wave
F = [p for p, d in blocks if 'staleRaResumeFK302' in d or '[fkJ' in d]    # all fk
C = [p for p in F if p not in set(A) | set(B) | set(D)]                   # 35dd7a7
if (len(A) != 1 or len(C) != 1 or len(D) != 27 or not B
        or len(set(A) | set(B) | set(C) | set(D)) != len(F)):
    print(f"[flFL303] REFUSE: fk batch derivation degenerate A={len(A)} B={len(B)} "
          f"C={len(C)} D={len(D)} F={len(F)}", file=sys.stderr)
    sys.exit(2)
print(",".join(x.removeprefix("0x") for x in A))
print(",".join(x.removeprefix("0x") for x in sorted(B)))
print(",".join(x.removeprefix("0x") for x in C))
print(",".join(x.removeprefix("0x") for x in sorted(D)))
PYEOF
# History-law execution order (flFL303): batch A FIRST (then its recorded
# surgical relocation, computed against the PRE-cohort table exactly as commit
# 0092e92 saw it), batch B ascending, batch C LAST. One installer process per
# dated batch; nothing else may sit between A and its relocation.
BATCH_A=$(sed -n '1p' "$OUT/fkj2_batches.txt")
BATCH_B=$(sed -n '2p' "$OUT/fkj2_batches.txt")
BATCH_C=$(sed -n '3p' "$OUT/fkj2_batches.txt")
BATCH_D=$(sed -n '4p' "$OUT/fkj2_batches.txt")   # jalrReturnCoverJRC865 (installed LAST, see below)
python3 "$ROOT/scripts/passes/intra_key_install_fk302.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --aliases "$ROOT/gen/recomp/intra_alias.toml" \
    --only "$BATCH_A"
# [flFL303 BATCH-A PLACEMENT LAW]: commit 0092e92 installed its single yield key
# BEFORE intra_key_install_fk302.py existed ("cp26 script re-run refused on
# materialized files by stale anchor — surgical equivalent applied", commit msg).
# The recorded surgical placement anchors the alias ROW before the next
# intra_resume_-NAMED row in ascending order (the resume-key table region), NOT
# at the installer's global first-larger-row scan point (which collides with a
# plain body-table neighbour, measured diff line 1430 vs 6911). Cohort/wall
# batches used the installer law natively and reproduce byte-exact untouched.
python3 - "$OUT/registry_table.c" "$(head -1 "$OUT/fkj2_batches.txt")" <<'PYEOF'
import re, sys
reg_path, pc_hex = sys.argv[1], int(sys.argv[2], 16)
txt = open(reg_path).read()
row_re = re.compile(r'^    \{ 0x([0-9A-F]{8})u?, "([^"]*)", ([A-Za-z0-9_]+) \},\n', re.M)
rows = list(row_re.finditer(txt))
mine = [m for m in rows if int(m.group(1), 16) == pc_hex and m.group(2) == "intra_resume_%08X" % pc_hex]
assert len(mine) == 1, f"[flFL303] REFUSE: batch-A row count {len(mine)} != 1"
m = mine[0]
cands = [c for c in rows if c.group(2).startswith("intra_resume_")
         and int(c.group(1), 16) > pc_hex and c.start() != m.start()]
if not cands:
    print("[flFL303] REFUSE: no intra_resume-named forward anchor", file=sys.stderr); sys.exit(2)
tgt = min(cands, key=lambda c: c.start())
row_txt = m.group(0)
if tgt.start() == m.end():   # already directly after? -> already surgical placement
    print("[flFL303] batch-A row already at surgical anchor — NO-OP")
else:
    insert_at = tgt.start() - (len(row_txt) if m.start() < tgt.start() else 0)
    txt = txt[:m.start()] + txt[m.end():]                      # remove from wrong table
    txt = txt[:insert_at] + row_txt + txt[insert_at:]          # re-insert before anchor
    open(reg_path, "w").write(txt)
    print(f"[flFL303] batch-A row relocated to resume-table anchor 0x{int(tgt.group(1),16):08X}")
PYEOF
python3 "$ROOT/scripts/passes/intra_key_install_fk302.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --aliases "$ROOT/gen/recomp/intra_alias.toml" \
    --only "$BATCH_B"
python3 "$ROOT/scripts/passes/intra_key_install_fk302.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --aliases "$ROOT/gen/recomp/intra_alias.toml" \
    --only "$BATCH_C"
# logoLoopGapLL520 [ll520-resumecover] disclosed transforms #13+#14 — resume-cell
# coverage wave as a TWO-WAVE HISTORY REPLAY LAW (flFL303 fkJ2-batch precedent):
# commit c046e5bed applied the generator WITHOUT the ROM gate (planned=4961), then
# commit 961cd79ff ([rc527-tailtie]) re-ran it WITH --rom, electing 6 tail-truncated
# cells (+6). The second wave APPENDS A SECOND MARK BLOCK to bodies already covered
# by the first (measured in the shipped corpus: exactly one double-MARK body,
# event_handler_thread_spawn_once; cover table rows are regenerated fully sorted
# every apply, so only the game-text block partition is wave-order sensitive).
# A single with-gate pass would MERGE those two blocks and differ from the promoted
# bytes; hence replay strictly in commit order. Idempotence contract per wave:
# per-body `MARK + goto L_pc` presence check -> counted NO-OP (`injections_new=0`
# on rerun); refusals are census-counted classes never on an executed path.
# The --check below closes the stage PORCELAIN-style: injected==planned AND both
# generated tables byte-match the plan (exit RED on any drift). Inputs are FINAL
# post-fkJ2 text + symbols.csv + emit TOML ([[input.manual_funcs]] extent law).
# [regenPromoteAdj] --aliases passes the FULL repo demand toml: declared
# demands are owned by the cp26/fkJ2 installers (BATCH-D runs AFTER ll520);
# covering them here duplicated 8 resume compares (rg540 C6). The scratch
# intra_alias_cp26only.toml must NOT be used (split excludes fk demands).
python3 "$ROOT/scripts/passes/resume_cover_ll520.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --config "$EMIT_TOML" \
    --aliases "$ROOT/gen/recomp/intra_alias.toml" \
    --cover-c resume_cell_cover_ll520.c --cover-h resume_cell_cover_ll520.h \
    --report "$OUT/ll520_wave1_report.json" --apply
python3 "$ROOT/scripts/passes/resume_cover_ll520.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --config "$EMIT_TOML" \
    --aliases "$ROOT/gen/recomp/intra_alias.toml" \
    --cover-c resume_cell_cover_ll520.c --cover-h resume_cell_cover_ll520.h \
    --report "$OUT/ll520_wave2_report.json" --rom "$RG_ROM" --apply
python3 "$ROOT/scripts/passes/resume_cover_ll520.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --config "$EMIT_TOML" \
    --aliases "$ROOT/gen/recomp/intra_alias.toml" \
    --cover-c resume_cell_cover_ll520.c --cover-h resume_cell_cover_ll520.h \
    --rom "$RG_ROM" --check
# delayCommitCoverDC537 [dc537-delaycommit] disclosed transform #15 — P1 delay-slot
# commit-cover at 0x410A18C0 (docs/delayCommitCoverDC537_impl_2026-11-28.md), LAST
# exactly as committed (72c8788ac is the youngest corpus touch): injects ONE verbatim
# copy of the hoisted es6-jalink-v2 delay store after cu17_anchor_410A18C0's ax237
# charge line, so it MUST run after cpu_block_charge_ax (#7) and after ll520 (its
# historical seat; anchor-positioning tolerates installed cover blocks). Idempotence
# contract: per-head `[dc537-delaycommit 0xPC]` tag -> already-injected heads skipped.
# SELF-AUDITING expect-pin: --check --expect 1 fails RED unless injected count == 1
# AND no drift (a silent partial/over-reach cannot pass; pin mirrors the ctest).
python3 "$ROOT/scripts/passes/delay_commit_cover_dc537.py" \
    --apply ijim_game.c
python3 "$ROOT/scripts/passes/delay_commit_cover_dc537.py" \
    --check --expect 1 ijim_game.c
# captionSkipCauseCS562 [cs562-backedge] disclosed transform #16 (LAST seat:
# needs the FINAL emitted shape for its region/label census). Repairs the
# FI300-family MISBOUND backward-edge labels of the present_mempak_boot_screen
# extent family: in the 17 MEASURED anchor copies whose extract starts above
# branch target 0x41098FE8, the recycled label L_41098FE8 sits on the copy head
# and the guest back-edge beq@0x410992AC silently elides the caption wait block
# (0x41098FE8..0x4109903C) from the loop cycle -- caption acc-pacing 407x vs
# Ares retail (1 step/field; wait block executed on 328 VI-fields). Each
# misbound `goto L_41098FE8;` becomes IJIM_TAIL_EDGE_PC(0X41098FE8u), joining
# the cp26 INTERIOR alias key installed from gen/recomp/intra_alias.toml row
# pc=0x41098FE8 (14-containment cohort, exact TAIL-TIE 0x41099304 -> ELF body
# present_mempak_boot_screen via R1/tt88 provenance priority; its cp26 prologue
# routes the armed resume target to the genuine wait-block label in the SAME
# register era). Zero authored data, zero guest pokes; fail-closed on any
# census drift; docs/captionSkipCauseCS562_impl_2026-11-29.md.
python3 "$ROOT/scripts/exec_lane/backedge_rebind_cs562.py" --apply ijim_game.c
python3 "$ROOT/scripts/exec_lane/backedge_rebind_cs562.py" --check --expect 17 ijim_game.c
# ovlSplitFallthroughSwitchCure [ovl-split-fallthrough/-switch] disclosed transform
# #17 (jalrReturnCoverJRC865 TASK-B wiring of the stage promoted at 2dd42594d):
# repairs the two RS3D overlay MID-FUNCTION split seams severed by symbol splitting
# (guest_raw1_8109e438 -> ovl_island_4109e594 walk-off @0x4109E590 + truncated
# switch cases 1..12 on table 0x410BC900; inv_menu_process -> ovl_island_4100c8b8
# walk-off @0x4100C8B4 across its 11 slice aliases + truncated switch cases 2..4 on
# 0x410B53A0) via faithful IJIM_TAIL_CONTIG(_AT) edges + island interior resume
# dispatch. fallthrough_bridge_bn253 SKIPS >=0x41000000 bodies BY LAW, so without
# THIS seat every regen silently re-severs the press-era cure (t=2,113,360,854 wall
# class). Seat = historical materialized position: AFTER ax237 charge lines exist
# (its prologue dispatch anchors on them) and AFTER ll520/dc537/cs562 touched their
# disjoint bodies. Idempotent apply (ALREADY BRIDGED no-op) + fail-closed --check.
python3 "$ROOT/scripts/exec_lane/ovl_split_bridge.py" \
    --game-c ijim_game.c --symbols symbols.csv --apply
python3 "$ROOT/scripts/exec_lane/ovl_split_bridge.py" \
    --game-c ijim_game.c --symbols symbols.csv --check
# jalrReturnCoverJRC865 [fkJ5-jrc865] BATCH D — LAST corpus-writing stage (see header).
# The 27 demands' MATERIALISED install ran against exactly this text state (every
# other transform already landed), so replay must sit here too: registry/intra-pcs
# ascending-insertion anchors and per-body MARK-block merge points are byte-equal to
# what the committed tree carries. Election law lives in the installer (R1/tt88 or
# jrc865-arithclear-v1 tier-3); per-pc guards make reruns true NO-OPs.
python3 "$ROOT/scripts/passes/intra_key_install_fk302.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --aliases "$ROOT/gen/recomp/intra_alias.toml" \
    --only "$BATCH_D"
# babylonFrontierCureBBN875 [bbn875-termjr-sp] terminal-jr $ra frame-restore
# materializer — LAST corpus-writing stage (sits AFTER fkJ5 BATCH D because BATCH D's
# materialized-install replay must see exactly its historical pre-this-stage text).
# Repairs the symbol-split defect class measured at frontier wall t=4,355,879,040
# (DENY-WINDOW width=32@0x2F000020): primary bodies whose declared extent ends AT a
# `jr $ra` emit `return;` WITHOUT the delay-slot `addiu $sp,$sp,+K` frame restore
# (that word is materialized only in the cu17/manual anchor or ovl-island clone that
# owns pc+4), so every ordinary host-C return leaks -K off ctx->r29 (hardware always
# executes jr-delay slots before fetch transfer). Rule = ELF-word ISA truth + body
# alloc-minus-restore arithmetic, ZERO address literals; 10 witnessed sites incl.
# link_word_tile_cell_lookup (+0x20 @0x4101D67C, tonight's live leak feeding the
# sithCollision_SearchForSurfaceCollisions spill-reload poison); 2 island fragments disclosed as
# skip-noframe census (frame allocated outside body, K not derivable in-body). Pure
# comment+statement insertion between an insn comment and `return;`: zero ax237
# instruction-comment lines added, charge census invariant untouched. Idempotent
# quad-marked apply; SELF-AUDITING --check --expect 10 pin (dc537 #15 / cs562 #16
# precedent); docs/babylonFrontierCureBBN875_impl_2026-12-06.md.
python3 "$ROOT/scripts/exec_lane/terminal_jr_sp_restore_bbn875.py" \
    --apply ijim_game.c --config "$EMIT_TOML"
python3 "$ROOT/scripts/exec_lane/terminal_jr_sp_restore_bbn875.py" \
    --check --expect 10 ijim_game.c --config "$EMIT_TOML"
# ckptQuiescenceBisect [wbf899-eretsever] ERET architectural-branch severance —
# AFTER bbn875 (final corpus text; pure marked insertion, ax237 untouched).
# main_island_40000a60 Entry-A eret @0x40000AC4 must not fall through in the
# host-linear layout into the Entry-B-only ACC..ADC mini-epilogue: the phantom
# second eret @0x40000AD8 re-composes Status against the consumed carrier
# (IE-squash) and starves interrupt delivery (ck5g rc51 VI-quiescence,
# measured first at charged block 0x40000ACC tick 5002131528). The wbf899 cure
# was materialized-only in the frozen corpus (never in any pipeline era);
# this stage pipeline-izes it, ELF-word gated (eret=0x42000018 @AC4/AD8),
# idempotent, --check --expect 1. See eret_sever_wbf899.py docstring.
python3 "$ROOT/scripts/exec_lane/eret_sever_wbf899.py" \
    --elf "$PIPE_ELF" --apply ijim_game.c
python3 "$ROOT/scripts/exec_lane/eret_sever_wbf899.py" \
    --elf "$PIPE_ELF" --check --expect 1 ijim_game.c
# recompHazardFix [rhfix1-delayslot] delay-slot execution-coverage repair —
# AFTER bbn875 (final corpus text; cu17 anchor bodies are bbn875-skipped by
# law and repaired here in bbn875 two-line form, bbn875 census unchanged).
# 12 resume_site_* shells skipped the delay on the taken TAIL_EDGE path
# (resume_site_40020C60 also lacked its fallthrough contig), 6 terminal
# `jr $ra` bodies returned without their delay slot, and the sole c.nge.s
# site emitted clt (wrong only on NaN; Ares FC_NGE_S). Pure marked
# statement insertion: zero new `// 0xPC:` lines, zero block charges, so
# the ax237 census invariant is untouched. Idempotent; FAIL-CLOSED.
# Census: 20 site entries (12 cond + 1 fallthrough + 6 jr + 1 cnge).
python3 "$ROOT/scripts/exec_lane/delayslot_repair_rhfix1.py" \
    --apply ijim_game.c
python3 "$ROOT/scripts/exec_lane/delayslot_repair_rhfix1.py" \
    --check --expect 20 ijim_game.c
# funcUnmappedTileBodyBFU877 [bfu877-handlertable] handler-table interior seats —
# LAST corpus-writing stage (transform #19; zero interaction with every earlier
# stage's anchors: pure prologue-line appends, label inserts before unique word
# comments, appended alias rows, intra_pcs ascending inserts). Cures the wall
# t=4,356,840,152 rc=47 FUNC-UNMAPPED-REFUSE vram=0x4102a63c: the bytecode
# interpreter guest_proc1_81029c94 dispatches through an opcode-handler dword
# table in main RAM (lui+ori materializes its base from ELF words); slots point
# INTO emitted bodies (ovl_island_41029e84 x47 incl. tonight's cell,
# ovl_island_4102a8e8 x3, one interior of guest_proc1 itself) where static CFG
# has no edge, so no key/label/body was ever emitted there and every prior
# interior layer models only return-cell demand. Law = consumer-word discovery
# over extent spans + DUALSPAN table reads + MIN_RUN>=8 resolvable runs + cp26
# R1/tt88 election verbatim; ZERO address literals in decision logic; §F-window
# collision aborts loudly; tail-mismatch elections DISCLOSED (7 cells, island
# _4102a8e8 band vs resume_site_* anchor tails) exactly as BBN875 disclosed its
# skip-noframe twins. Seat shape is the cp26-established hardware truth for
# "PC := interior word with live register era". docs/bfu877 docs carry census.
python3 "$ROOT/scripts/exec_lane/handler_table_interiors_bfu877.py" \
    --rom "$ROOT/Indiana Jones and the Infernal Machine (USA).z64" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --config "$EMIT_TOML" --apply
# tileCellMaterializeBHJ879 [bhj879-laddergrid]: transform #19 GENERALIZED IN PLACE
# (still ONE stage, no #21) — MODE B accepts computed-entry stub grids: same consumer
# lui+ori discovery, but base B itself is a stride-{4,8,16} ladder of J-type entries onto
# one shared intra-body target (MIPS switch-stub class; guest RAM holds NO pointer dword
# to them, arrival is sll/addu/jr-via-reg arithmetic). Cures press wall t=4,356,840,251
# rc=47 FUNC-UNMAPPED-REFUSE vram=0x41029f74 (owner ovl_island_41029e84 SOLO, consumer
# @0x41029E8C). Whole-corpus census: exactly 1 accepted grid, 16 cells, all seated here.
# Mode-A bytes untouched; grid hunks append AFTER Mode-A output at identical anchors in
# both worlds; §F guard mirrored on apply AND check; docs/tileCellMaterializeBHJ879_impl_2026-12-06.md.
# tailMismatchElectionBKE881 [bke881-tailinside]: transform #19 EXTENDED IN PLACE
# AGAIN (still ONE stage, no #21) — MODE C accepts R3-nested-inside elections over the
# SAME pointer-table interior slots: exactly one guest-ELF symtab extent covers the cell
# AND every synthetic carrier window strictly nests inside it (clipped early at a shared
# epilogue head), so tt88 TAIL-TIE's co-termination veto was over-conservative for strict
# shrinkage and cannot contest Tier-1 provenance. Cures press wall t=4,356,917,032 rc=47
# FUNC-UNMAPPED-REFUSE vram=0x4102aa98 (one of SEVEN thunk cells in ovl_island_4102a8e8
# declined by the #19 census as tail-mismatch; all seven seat here, zero latent walls
# remain from that disclosed class). Mode-A/B laws/tags/pinned counts byte-frozen; new
# tag owns its own pin --expect-c 7; §F guard mirrored on apply AND check.
# docs/tailMismatchElectionBKE881_impl_2026-12-06.md.
# [regenNewElf] Mode-A census pin is era-scoped (like the ELF sha pin):
# rom-match-20261211 seats 55 (handler slots 2..5 newly electable under
# the grown ovl_island_41029dd0 carrier extent; law==ours==tagged==55,
# foreign=0, missing=0 measured). Frozen/ground-truth eras keep 51.
BFU877_EXPECT_A=51
if [ "$EXPECT_ERA" = "rom-match-20261211" ] || [ "$EXPECT_ERA" = "rom-match-20261213-nameaudit" ] || [ "$EXPECT_ERA" = "decomp-release" ]; then BFU877_EXPECT_A=55; fi
python3 "$ROOT/scripts/exec_lane/handler_table_interiors_bfu877.py" \
    --rom "$ROOT/Indiana Jones and the Infernal Machine (USA).z64" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --config "$EMIT_TOML" --check --expect "$BFU877_EXPECT_A" --expect-grid 16 --expect-c 7
# directJShellOwnerBRG878 [brg878-jshellseat] shadowed zero-extent shell owner
# reseat — LAST corpus-writing stage (transform #20, AFTER bfu877-handlertable: we only rewrite
# shell_refusals(#1) zero-extent refusal bodies and APPEND resume-dispatch lines onto promoted
# chains, so every earlier stage's anchors are byte-invariant under our hunks). Cures the wall
# t=4,356,840,168 rc=47 STIMULUS-FAKE-REACHED-REFUSE static_9_41029D0C: for out-of-range direct
# j/branch targets the pinned fork synthesizes ZERO-EXTENT tool_synthesized_static placeholders
# named static_<n>_<pc>, gen_registry seats them at their exact embedded key, and exec_core
# resolves pc->body by EXACT canonical key ONLY (declared extents participate nowhere), so a
# shadowless shell OUTRANKS the word-carrying extent owner whenever the placeholder key lies
# strictly inside an already-lifted faithful body carrying the cell's real compiled words.
# Law = cp26 R1/tt88 election verbatim + unique-word-anchor carrier proof + guest-ELF ISA
# consumer verification (zero address literals; opcode encodings and name-hexes only); seat
# shape = the bs259/bm252-promoted WIRING trampoline + carrier interior resume dispatch, so
# registry rows and BOTH counters main.c prints never move. §F-window collisions abort loudly on
# BOTH apply and check paths; idempotent replay NO-OPs; SELF-AUDITING --check --expect 10 pin
# (whole-corpus census: 10 live shadow slots -> 9 fresh-seated + 1 attribution-MIGRATION of a
# pre-attribution-era unattributed bare wiring at 0x4109A670 [same control flow, rule-owned text],
# 1 disclosed 0x410B4560 with no carrier words; docs/directJShellOwnerBRG878_impl_2026-12-06.md
# carries the enumerable JSON).
python3 "$ROOT/scripts/exec_lane/direct_j_shell_owner_brg878.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --config "$EMIT_TOML" --apply
# [regenNewElf] era-scoped census pin: rom-match-20261211 law_seats=2
# (8 of the frozen 10 shadowed slots became bs259-attributed faithful
# fragments or disclosed tail-mismatch/no-candidate under the grown
# extents; law==ours==2, missing=0 measured). Frozen eras keep 10.
BRG878_EXPECT=10
if [ "$EXPECT_ERA" = "rom-match-20261211" ] || [ "$EXPECT_ERA" = "rom-match-20261213-nameaudit" ] || [ "$EXPECT_ERA" = "decomp-release" ]; then BRG878_EXPECT=2; fi
python3 "$ROOT/scripts/exec_lane/direct_j_shell_owner_brg878.py" \
    --game-c ijim_game.c --registry-c registry_table.c \
    --symbols symbols.csv --config "$EMIT_TOML" --check --expect "$BRG878_EXPECT"
sha256sum ijim_game.c funcs.h symbols.csv registry_table.c \
    resume_cell_cover_ll520.c resume_cell_cover_ll520.h | sed 's/^/  artifact: /'
if [ "$MODE" = "--compare-gen" ]; then
    fail=0
    for f in ijim_game.c funcs.h symbols.csv registry_table.c registry_table.h \
             resume_cell_cover_ll520.c resume_cell_cover_ll520.h; do
        if cmp -s "$OUT/$f" "$ROOT/gen/recomp/$f"; then echo "REPRO-GATE $f BYTE-IDENTICAL"; else
            echo "REPRO-GATE $f DIFFERS"; fail=1; fi
    done
    exit $fail
fi
