#!/usr/bin/env python3
"""fullRomExecS1: convert the emitter-skipped data-blob shells from SILENT
no-op returns into LOUD named refusals, in place, deterministically.

The pinned fork emits `[patches] stubs` names as EMPTY bodies (`{ locals; }`).
Direct call sites in the generated corpus reference those symbols statically,
so a no-op return would silently fabricate "the blob ran and succeeded".
Campaign law forbids that; each body becomes ijim_exec_raise(STIMULUS_UNSAFE)
naming the shell. Zero deletions, zero content edits elsewhere; the
pre-transform file hash is printed for the manifest. Idempotent; aborts if a
listed name does not match the expected empty shape EXACTLY once. Also
discloses (without touching) any OTHER empty-bodied function.
Usage: shell_refusals.py <ijim_game.c> [--elf guest.elf --toml emit.toml]
                                         [--bindings va_bindings.toml]
Exit: 0 ok / 2 shape mismatch

[recompFragile VA-keying] With --bindings + --elf + --toml, the SH name
set is RESOLVED from the VA-keyed [[stubs]] table in va_bindings.toml:
stub VA -> ELF FUNC name if a sized-FUNC head sits there, else the
[[input.manual_funcs]] name at that VA in the emit TOML (fresh-era names
either way; symbols.csv does not exist yet at this pipeline seat). A
corpus rename regenerates the names; an unresolvable VA aborts loud
(rc=2) before any body is touched. Without those flags the legacy
literal list below is used (back-compat for direct invocations; the
pipeline always passes the VA form).
"""
import sys, re, hashlib

LEGACY_SH = ["main_island_40001708","main_sub_40001700",
      "ovl_island_4102290c",
      "ovl_island_410b449c","ovl_island_410b4558","jt598_tick_display_commit"]
SH = list(LEGACY_SH)
# winCrash47: manual_anchor_410B4878/491C/4934/4944 REMOVED from SH — lifted
# at true bounded extents ([4878,+0xA4)/[491C,+0x18)/[4934,+0x10)/[4944,+0x18),
# old 0x800 overran .ovl.text end) and removed from config stubs; real bodies,
# bal-called from gsm_subframe_synthesis_decode (capped 0x154). See TOML note.
# titleArtLiftTL549: "present_title_artwork_menu" REMOVED from SH — LIFTED at MEGA extent
# [0x4109A480,+0x1DFC) (= elf symtab truth PTAM 0x384 UNION jt598_tick_display_commit 0x1A78, tail =
# next FUNC head title_menu_page_build @0x4109C27C). The SL524 LIFT_BLOCK below was CLEARED by
# re-deriving the fork's failure mode BYTE-EXACT this lane: jr$a0@0x4109A7FC table base 0x410BC598 has
# FIRST ENTRY 0x4109A804 == the EXCLUSIVE symtab end bound (zero entries in range -> quoted refusal);
# under the mega span all three jr-tables resolve clean (tbl1 8 / tbl2 21 / tbl3 5 entries, float-word
# stops), single return site jr $ra@0x4109C274 serves BOTH halves (one machine function severed by the
# symtab split), and sole static entry jal@0x80001038 targets the HEAD. Zero authored instructions;
# verbatim pinned-fork emission. MF548 reached its stub head rc=47 @tick 1,608,737,731 (deepest guest
# control in lineage history) — that frontier is what this lift converts.
# titleArtLiftTL549: "jt598_tick_display_commit" ADDED to SH as a DEFENSIVE loud shell:
# its words are now INTERNAL to the present_title_artwork_menu mega body above;
# full-ROM-window direct-transfer scan found ZERO genuine external transfers targeting [0x4109A804,
# 0x4109C27C) (only phantom alias-bytes of the overlay itself per MD542 phantom-boundary class), so no
# organic flow can enter the separate unit any more; if one EVER does, silence would be a fabrication —
# it must raise STIMULUS_UNSAFE loudly instead. Its registry key pre-exists => mechanically inert row.
# shellBodyLiftSL524: "guest_proc1_8002dd8c" REMOVED from SH — extent [0x4002DD8C,+0x14F8) RE-MEASURED FROM
# CARRIER-ROM BYTES ONLY (md5 70de1eab..., laws main foff=ram-0x7FFFF400 verified vs z64+ELF dual reading;
# self-calibrated against 985,360 pinned-fork word bindings): REAL MIPS function (addiu $sp,$sp,-0x78 prologue,
# s0-s5/ra saves, jal sites incl 0x40025884/0x4002A448/0x4002A384/0x4002A340, jr-$a0 tail@0x4002E044, shared exit
# islands F18C..F264 strongly connected via beq@F18C->L_4002DFE8), NOT a data blob. FIRST-EVER EXECUTION WITNESS at the
# MD522 wall GREEN-FATAL kind=13 rc=47 tick 182,444,562 via jal@0x40026A58 ($ra=0x40026A60). Lifted through the
# PINNED fork (attempt-3 clean compile at amended claim 0x14F8 after quoted refusal receipt for round-25's 0x1400);
# registry key pre-exists at this pc => banner-neutral by construction. Zero authored instructions.
# NOTE: "present_title_artwork_menu" STAYS ARMED in SH (this line documents WHY): its bytes are also genuine CODE
# (addiu $sp,$sp,-0x278 + save block + 9 jals; sole static entry jal@0x40001038 per OY463 ROM laws) but it is
# LIFT_BLOCKED by pinned-tool mechanics exactly like main_sub_40001700 above: terminal jump-table dispatch
# jr$rd@0x4109A7FC reads its table base from .ovl.data cell 0x410BC598 and the pinned fork emits QUOTED RECEIPT
# "Failed to determine size of jump table at 0x410BC598 for instruction at 0x4109A7FC / Failed to analyze
# present_title_artwork_menu" (<scratch-dir> line ~83/tail);
# extending emitter eeb45130... is forbidden (RT407 law, binds REPRO-GATE lineage). Handoff packet in
# docs/shellBodyLiftSL524_impl_2026-11-27.md.
# relayLiftRT407: "manual_target_400475B0" REMOVED from SH — its bytes were re-measured as a real
# MIPS leaf function ([0x400475B0,+0x20): move/addiu/sltu/bne + CACHE-0xD delay slot/jr, carrier ROM
# md5 70de1eab..., words quoted in scripts/relayLiftRT_lane/emit_config_rt407.toml header). It now
# emits through the pinned fork with size 0x20 instead of a zero-extent shell, so the count==1
# empty-shape assertion below would (correctly, by this script's own law) abort on it.

path = sys.argv[1]
# [recompFragile] VA resolution of the SH set (see header): bindings VAs ->
# corpus names via bound ELF FUNC heads / emit-TOML manuals. Unresolvable
# VA = rc=2 before any body is touched (fail-closed; a stale literal would
# abort later with a shape mismatch after partial trust in the wrong set).
_elf_p = _toml_p = _bind_p = None
_i = 2
while _i < len(sys.argv):
    if sys.argv[_i] == "--elf" and _i + 1 < len(sys.argv):
        _elf_p = sys.argv[_i + 1]; _i += 2
    elif sys.argv[_i] == "--toml" and _i + 1 < len(sys.argv):
        _toml_p = sys.argv[_i + 1]; _i += 2
    elif sys.argv[_i] == "--bindings" and _i + 1 < len(sys.argv):
        _bind_p = sys.argv[_i + 1]; _i += 2
    else:
        print(f"BAD-ARG {sys.argv[_i]!r} (usage: shell_refusals.py <ijim_game.c> [--elf ELF --toml EMIT --bindings TOML])", file=sys.stderr)
        sys.exit(2)
if _elf_p or _toml_p or _bind_p:
    if not (_elf_p and _toml_p and _bind_p):
        print("BAD-ARG: --elf, --toml and --bindings must be given together", file=sys.stderr); sys.exit(2)
    import tomllib, subprocess as _sp
    _elfname = {}
    for _line in _sp.check_output(["readelf", "-sW", _elf_p], text=True).splitlines():
        _p = _line.split()
        if len(_p) >= 8 and _p[3] == "FUNC":
            try: _va, _sz = int(_p[1], 16), int(_p[2])
            except ValueError: continue
            if _sz > 0 and _p[6] != "ABS":
                _elfname.setdefault(_va, _p[7].split("@")[0])
    _manname = {}
    for _n, _s, _v, _z in re.findall(r'\[\[input\.manual_funcs\]\]\s*\nname = "([^"]+)"\s*\nsection = "([^"]+)"\s*\nvram = (0x[0-9A-Fa-f]+)\s*\nsize = (0x[0-9A-Fa-f]+)', open(_toml_p).read()):
        _manname[int(_v, 16)] = _n
    _bind = tomllib.load(open(_bind_p, "rb"))
    SH = []
    for _e in _bind.get("stubs", []):
        _va = int(_e["vram"])
        _nm = _elfname.get(_va) or _manname.get(_va)
        if _nm is None:
            print(f"UNRESOLVED stub vram=0x{_va:08X}: no ELF FUNC head and no manual at VA (VA binding broken)", file=sys.stderr)
            sys.exit(2)
        SH.append(_nm)
    print(f"[va-census] shell_refusals SH resolved from VA bindings: {SH}")
src = open(path).read()
pre_sha = hashlib.sha256(src.encode()).hexdigest()

applied = "IJIM_V2_SHELL_REFUSALS_APPLIED" in src
changed = 0
if not applied:
    for n in SH:
        old = ("RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {\n"
               "    uint64_t hi = 0, lo = 0, result = 0;\n"
               "    int c1cs = 0;\n;}") % n
        new_lines = [
            "/* IJIM_V2_SHELL_REFUSALS_APPLIED: emitter-skipped data-blob shell -> loud named refusal. */",
            "RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {" % n,
            "    (void)rdram; (void)ctx;",
            "    ijim_exec_raise(IJIM_EXEC_RAISE_STIMULUS_UNSAFE,",
            '        "emitter-skipped data-blob shell %s entered: guest control reached a "' % n,
            '        "non-code extent the pinned fork refuses to analyze (config stubs list)");',
            "}",
        ]
        new = "\n".join(new_lines)
        cnt = src.count(old)
        if cnt != 1:
            print(f"MISMATCH {n}: empty-form occurrences={cnt}", file=sys.stderr)
            sys.exit(2)
        src = src.replace(old, new)
        changed += 1

# Phase 2: EVERY other strictly-empty body (tool_synthesized_static blobs whose
# extent resolved to zero compiled words) gets the identical loud refusal.
def strict_empty_names(text):
    return [m.group(1) for m in re.finditer(
        r"^RECOMP_FUNC void ([A-Za-z0-9_]+)\(uint8_t\* rdram, recomp_context\* ctx\) \{\n"
        r"    uint64_t hi = 0, lo = 0, result = 0;\n"
        r"    int c1cs = 0;\n;\}", text, re.M)]

extra = strict_empty_names(src)
for n in extra:
    old = ("RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {\n"
           "    uint64_t hi = 0, lo = 0, result = 0;\n"
           "    int c1cs = 0;\n;}") % n
    new_lines = [
        "/* IJIM_V2_SHELL_REFUSALS_APPLIED: zero-extent synthesized static -> loud named refusal. */",
        "RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {" % n,
        "    (void)rdram; (void)ctx;",
        "    ijim_exec_raise(IJIM_EXEC_RAISE_STIMULUS_UNSAFE,",
        '        "zero-extent synthesized static shell %s entered: guest control reached a "' % n,
        '        "region the pinned fork resolved to NO compiled words");',
        "}",
    ]
    assert src.count(old) == 1
    src = src.replace(old, "\n".join(new_lines))

open(path, "w").write(src)
print(f"OK transformed_stubs={changed} transformed_zero_extent={len(extra)} pre_transform_sha256={pre_sha}")
print("remaining_strict_empty:", len(strict_empty_names(src)))
