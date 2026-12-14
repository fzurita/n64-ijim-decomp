#!/usr/bin/env python3
"""contPreserveEretS26 [cp26] INTRA-BODY RESUME ALIAS transform (pipeline stage).

WHY: witnessed demand PCs that are loop-INTERIOR return targets of existing
bodies cannot become one-entry-key anchors (census backedge-below-entry class;
sizing-lane measurement: adding them as separate bodies breaks the enclosing
body's loop-carried CFG -- 874 truly_unrepresentable under one-body-per-entry).
Hardware semantics for such a resume is simply PC := interior word with the
live register era -- no new function exists on hardware either.

MECHANISM (all inputs measured; zero hand-typed extents):
  * gen/recomp/intra_alias.toml lists [[alias]] pc entries, each traceable to a
    WITNESSED demand (demand string required). The containing body and its
    extent come from symbols.csv sizes + config_used.toml overrides (the same
    emit-extent truth vectors used by extent_anchor_census.py).
  * Into each containing emitted body we inject, directly after the opening
    brace, a deterministic dispatch block consuming ijim_resume_target (set at
    exactly two host chokepoints: exec_core/ijim_exec_tramp.c successor drain
    and app fre_body_enter) and goto-ing an L_<pc> label placed immediately
    before the emitter's own `// 0xPC:` comment for that word. If the emitter
    already produced that label (branch target), it is REUSED (no duplicate).
    Entry at the label executes the identical statement sequence hardware
    would run from that word onward within the SAME body and registers.
  * registry_table.c gains alias rows (same fn pointer, distinct key) plus the
    uint32 table ijim_intra_pcs[] consumed by the composition root to mark the
    slots interior; registry_table.h gains the extern decls. Count is sizeof-
    based so nothing else shifts. Deterministic text -> REPRO-GATE byte-repro
    over repeated pipeline runs must be re-proved after wiring (two-run diff).

Semantics guards baked into this tool (fail LOUD, never silently skip):
  - every alias pc MUST lie strictly inside one emit extent whose name has
    exactly ONE region in ijim_game.c (containment MEASURED);
  - the word-comment anchor `// 0x<PC>:` MUST exist in that region;
  - out-of-extent or ambiguous demands abort the stage (a failed gate beats a
    fabricated entry point any day -- see retracted 0x4007A658 postmortem);
  - [tt88] an R1 multi-containment demand binds ONLY on an exact cohort
    TAIL-TIE; nested-but-tail-drifting cohorts refuse under the distinct
    token `tail-mismatch containment` (rc and REJECT-line shape unchanged;
    genuine ambiguity keeps its byte-identical `ambiguous containment` line).

Usage: intra_body_alias_cp26.py [--game-c F] [--registry-c F] [--registry-h F]
       [--symbols F] [--config F] [--aliases F] [--report OUT.json] [--check]
Exit 0 ok / applied; exit 1 refusal(s); --check verifies injections present.
"""
import argparse, csv, json, re, sys

ap = argparse.ArgumentParser()
ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
ap.add_argument("--registry-c", default="gen/recomp/registry_table.c")
ap.add_argument("--registry-h", default="gen/recomp/registry_table.h")
ap.add_argument("--symbols", default="gen/recomp/symbols.csv")
ap.add_argument("--config", default="gen/recomp/config_used.toml")
ap.add_argument("--aliases", default="gen/recomp/intra_alias.toml")
ap.add_argument("--report", default=None)
ap.add_argument("--check", action="store_true")
a = ap.parse_args()

# ---- alias input ----------------------------------------------------------
alias_txt = open(a.aliases).read()
entries = re.findall(
    r'\[\[alias\]\]\s*\npc\s*=\s*(0x[0-9A-Fa-f]+)\s*\ndemand\s*=\s*"([^"]+)"',
    alias_txt)
if not entries and '[[' in alias_txt:
    sys.exit("intra_alias.toml parse failure: expected [[alias]] pc=.. demand=..")
pcs = sorted({int(p, 16) for p, _d in entries})
demand_of = {int(p, 16): d for p, d in entries}

# ---- emit extents (symbols + config overrides, census-consistent) ---------
cfg_txt = open(a.config).read()
cfg_sizes = {m.group(1): int(m.group(2), 16)
             for m in re.finditer(r'\{ name = "([^"]+)", size = (0x[0-9A-Fa-f]+) \}', cfg_txt)}
manuals = {}
for m in re.finditer(r'\[\[input\.manual_funcs\]\][^\[]*?name = "([^"]+)"'
                     r'[^\[]*?vram = (0x[0-9A-Fa-f]+)\s*\nsize = (0x[0-9A-Fa-f]+)',
                     cfg_txt, re.S):
    manuals[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
# [ed77] extents carry PROVENANCE now: (lo, hi, body_name, origin). Origin is
# the symbols.csv origin column (elf_sym | manual_func | tool_synthesized_static);
# config-only anchors never seen in symbols.csv are manual_func by definition.
sym_rows = list(csv.DictReader(open(a.symbols)))
sym_names = {r["name"] for r in sym_rows}
ext = []
for r in sym_rows:
    v = int(r["vram"], 16)
    s = int(r["size"], 16) if r["size"] else 0
    n = r["name"]
    org = r.get("origin", "") or ""
    if n in cfg_sizes: s = max(s, cfg_sizes[n])
    if n in manuals:   v, s = manuals[n]
    if s > 0: ext.append((v, v + s, n, org))
# [ed77 FIX] legacy lines 81-82 re-added EVERY config manual_func as a
# name=None candidate UNCONDITIONALLY, duplicating rows already added above.
# The duplicates could not flip any verdict (None was filtered out of `names`
# before the len!=1 test), but they polluted refusal diagnostics with phantom
# None candidates ("['a','b','c',None,None]"). Dedup honestly; keep the real
# intent (anchors ABSENT from symbols.csv pre-regen must still be candidates).
for nm, (v, s) in manuals.items():
    if nm not in sym_names and s > 0:
        ext.append((v, v + s, nm, "manual_func"))

def owner(pc):
    cands = [e for e in ext if e[0] <= pc < e[1] - 3 and e[0] != pc]
    return cands

game = open(a.game_c).read()
# [regenNewElf] corpus-wide word-anchor universe: a demand PC whose word
# comment appears in NO emitted body cannot be installed anywhere (its
# container is decl-only HLE/ignored or an ABS extent the emitter never
# materializes in this naming era); such demands are disclosed-skipped
# below instead of aborting the stage. A PC WITH an anchor somewhere but
# no electable emitted container still refuses fail-closed.
ann_pcs = {int(m.group(1), 16) for m in
           re.finditer(r'(?m)^\s*//\s*0x([0-9A-Fa-f]+):', game)}

def region(name):
    start_re = re.compile(r'RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n'
                          % re.escape(name))
    hits = list(start_re.finditer(game))
    return hits

plan = []      # dicts: pc,name,label_action
errors = []
skipped_hle = []   # [regenNewElf] demands obsoleted by decl-only containers
superseded = []    # [regenNewElf] demands that became real head keys (static extracts)
# [regenNewElf] pre-existing registry head keys (gen_registry ran before
# this stage): a demand PC that is now a real body head (e.g. a synthesized
# static extract at the alias VA) needs no interior alias -- the exact key
# already resolves. Disclosed skip; frozen era never collides.
try:
    _reg_txt = open(a.registry_c).read()
    reg_head_keys = {int(m.group(1), 16) for m in re.finditer(
        r'\{\s*0x([0-9A-Fa-f]{8})u?,\s*"([^"]+)",\s*[A-Za-z0-9_]+\s*\},', _reg_txt)
        if not m.group(2).startswith("intra_resume_")}
except FileNotFoundError:
    reg_head_keys = set()
for pc in pcs:
    if pc in reg_head_keys:
        superseded.append(pc); continue
    cs = owner(pc)
    names = sorted({c[2] for c in cs if c[2]})
    if not cs:
        if pc not in ann_pcs:
            skipped_hle.append(pc); continue
        errors.append(f"0x{pc:08X}: NOT interior to any emit extent"); continue
    chosen = None
    if len(names) == 1:
        chosen = names[0]
    else:
        # [ed77] RULING R1 PROVENANCE-PRIORITY ARBITRATION (extentDriftS77).
        # Multi-containment whose ONLY ground-truth extent is a single elf_sym
        # body, with every OTHER containing extent a prior-lane synthetic
        # manual_func anchor NESTED INSIDE that elf_sym extent, is not genuine
        # overlap: the anchors are derived artifacts snapped onto the real
        # function's span (measured class-wide by scripts/exec_lane/
        # containment_census_ed77.py; symtab-grounded two-elf overlaps are zero
        # at tip and stay REJECTed here regardless). The ELF-derived body wins
        # deterministically; nothing about the anchors themselves changes (they
        # keep their own registry keys and emitted bodies either way).
        # [tt88] rdpTailTieS88 AMENDMENT: the ruling's safety property TAIL-TIE
        # (every contained synthetic anchor ENDS exactly where the ELF body ends)
        # was class-wide OBSERVED but never gated; it is now ENFORCED here as a
        # binding precondition. Head-containment stays necessary too. A nested
        # cohort with any drifting tail REFUSES under its own named token below
        # instead of auto-binding silently (live counterexample: demand
        # 0x410A74E4, six cu17 anchors at tail 0x410A81F0 inside
        # iq_shop_screen_run ending 0x410A8248).
        elf_c = {c[2]: c for c in cs if c[3] == "elf_sym"}
        syn_c = [c for c in cs if c[3] != "elf_sym"]
        if (len(elf_c) == 1 and
                all(c[3] == "manual_func" for c in syn_c)):
            e = next(iter(elf_c.values()))
            nested = all(e[0] <= m[0] and m[1] <= e[1] for m in syn_c)
            tied = all(m[1] == e[1] for m in syn_c)   # [tt88] TAIL-TIE guard
            if nested and tied:
                chosen = e[2]
            elif nested:
                drift = sorted({m[1] for m in syn_c if m[1] != e[1]})
                errors.append(
                    f"0x{pc:08X}: tail-mismatch containment {[c[2] for c in cs]}"
                    " (anchor tails %s != %s tail %08X; R1 requires exact"
                    " TAIL-TIE)" % (" ".join("%08X" % t for t in drift),
                                    e[2], e[1]))
                continue
    if chosen is None and len(names) > 1 and not elf_c:
        # [regenNewElf] synthetic-cohort tail-tie election: no elf_sym
        # owner exists in this naming era (e.g. the elf head became an
        # ABS extent the emitter never materializes), but every
        # containing synthetic anchor ends at the SAME tail and decodes
        # the same ROM words from pc onward, so the register era at pc
        # is identical in every clone. Elect the earliest-head clone
        # deterministically (disclosed); inject_region still asserts the
        # word anchor in the elected body. Never fires when an elf_sym
        # candidate exists (R1 above governs), so frozen-era elections
        # are byte-unchanged.
        tails = {c[1] for c in cs}
        if len(tails) == 1 and all(c[3] == "manual_func" for c in cs):
            chosen = sorted(cs, key=lambda c: (c[0], c[2]))[0][2]
            print(f"[cp26] demand 0x{pc:08X}: synthetic cohort tail-tie "
                  f"0x{next(iter(tails)):08X} elect {chosen}")
    if chosen is None:
        errors.append(f"0x{pc:08X}: ambiguous containment {[c[2] for c in cs]}")
        continue
    name = chosen
    rs = region(name)
    if len(rs) != 1:
        # [regenNewElf] elected container may be decl-only (HLE/ignored
        # _recomp or ABS in this naming era): fall back to another
        # containing emitted body when one exists; if none exists and the
        # word anchor is absent corpus-wide, the demand is obsoleted by
        # the HLE binding (guest words never execute) -> disclosed skip.
        alt = [c[2] for c in cs if c[2] != name and len(region(c[2])) == 1]
        if alt:
            print(f"[cp26] demand 0x{pc:08X}: elected {name} has regions={len(rs)}; "
                  f"fallback container {sorted(alt)[0]}")
            name = sorted(alt)[0]
            rs = region(name)
        elif pc not in ann_pcs:
            skipped_hle.append(pc); continue
        else:
            errors.append(f"0x{pc:08X}: body {name} regions={len(rs)} (need exactly 1)")
            continue
    plan.append({"pc": pc, "name": name})

# ---- apply text edits -----------------------------------------------------
MARK = "/* [cp26] intra-body resume dispatch (generated; see intra_body_alias_cp26.py) */"

def inject_region(src, name, alias_pcs):
    m = re.search(r'RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n'
                  % re.escape(name), src)
    assert m, name
    end = src.index("\n}\n", m.end())
    body = src[m.end():end]          # between opening-brace line and "\n}\n"
    label_actions = {}
    for pc in sorted(alias_pcs):
        lab = f"L_{pc:08X}"
        word_anchor = "// 0x%08X:" % pc
        lines = body.splitlines(keepends=True)
        idxs = [i for i, l in enumerate(lines) if word_anchor in l]
        if not idxs:
            raise SystemExit(f"[cp26] FATAL demand 0x{pc:08X}: no `// 0x..:` word anchor "
                             f"in emitted body {name}")
        if re.search(r'(?m)^%s:\s*$' % lab, body):
            label_actions[pc] = "reused-existing-label"
        else:
            lines.insert(idxs[0], "%s:\n" % lab)
            body = "".join(lines)
            label_actions[pc] = ("inserted-label%s" %
                                 ("(dup-word-copies=%d)" % (len(idxs)-1) if len(idxs) > 1 else ""))
    # Insert dispatch AFTER the emitter's leading local declarations (`uint64_t
    # hi = 0 ...`, `int c1cs = 0;`): an interior goto skipping their zero-init
    # would leave hi/lo/c1cs uninitialised for statements further down.
    blines = body.splitlines(keepends=True)
    # Emitter law: every STATEMENT is preceded by its `// 0x...:` word comment;
    # leading local declarations never do. Skip blanks + non-comment lines so
    # the dispatch lands AFTER hi/lo/c1cs zero-init, BEFORE the first statement.
    k = 0
    while k < len(blines):
        s_ = blines[k].strip()
        if s_ == "" or (s_ and not s_.startswith("//") and not s_.endswith(":")):
            k += 1
        else:
            break
    off = sum(len(x) for x in blines[:k])
    disp = ["    %s\n" % MARK]
    for pc in sorted(alias_pcs):
        disp.append("    extern uint32_t ijim_resume_target;\n"
                    "    if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u;"
                    " goto L_%08X; }   /* demand: %s */\n"
                    % (pc, pc, demand_of.get(pc, "?")))
    pos_in_body = off
    body_final = body[:pos_in_body] + "".join(disp) + body[pos_in_body:]
    newsrc = src[:m.end()] + body_final + src[end:]
    return newsrc, label_actions
if a.check:
    missing = []
    for p in plan:
        rs = region(p["name"])
        seg_start = game.index(rs[0].group(0)) + len(rs[0].group(0))
        seg = game[seg_start:game.index("\n}\n", seg_start)]
        if MARK not in seg or ("goto L_%08X;" % p["pc"]) not in seg:
            missing.append(p)
    rc_reg = ("ijim_intra_pcs[]" in open(a.registry_c).read() and
              "ijim_intra_pcs[]" in open(a.registry_h).read())
    print(f"--check: aliases={len(plan)} injected={len(plan)-len(missing)} registry_arrays={'yes' if rc_reg else 'NO'}")
    for p in missing: print(f"  MISSING injection for 0x{p['pc']:08X} in {p['name']}")
    sys.exit(0 if not missing and rc_reg else 1)

if errors:
    print("[cp26] intra-body alias refusals:")
    for e in errors: print("  REJECT", e)
    sys.exit(1)

if skipped_hle:
    print(f"[cp26] [regenNewElf] HLE-obsoleted demands skipped (no emitted "
          f"container, word anchor absent corpus-wide): {len(skipped_hle)} "
          f"{[hex(p) for p in sorted(skipped_hle)]}")
if superseded:
    print(f"[cp26] [regenNewElf] demands superseded by real head keys: "
          f"{len(superseded)} {[hex(p) for p in sorted(superseded)]}")

by_body = {}
for p in plan: by_body.setdefault(p["name"], []).append(p["pc"])
report = {"aliases": [], "bodies_touched": len(by_body)}
newgame = game
for name in sorted(by_body):
    newgame, acts = inject_region(newgame, name, by_body[name])
    for pc in sorted(by_body[name]):
        report["aliases"].append({"pc": "%08X" % pc, "body": name,
                                  "label": acts[pc], "demand": demand_of.get(pc)})
open(a.game_c, "w").write(newgame)

# ---- registry rows + interior table ---------------------------------------
reg = open(a.registry_c).read()
row_re = re.compile(r'\{\s*0x([0-9A-Fa-f]{8})u?,\s*"([^"]+)",\s*([A-Za-z0-9_]+)\s*\},')
known_keys = {int(m.group(1), 16) for m in row_re.finditer(reg)}
fn_of = {int(m.group(1), 16): m.group(3) for m in row_re.finditer(reg)}
close = reg.rindex("};\nconst unsigned ijim_all_bodies_count")
rows = ""
for p in sorted(plan, key=lambda x: x["pc"]):
    assert p["pc"] not in known_keys, f"alias 0x{p['pc']:08X} already a real key"
    # resolve fn symbol via the body-name key registered by gen_registry
    body_pc = [k for k, v in fn_of.items() if v == p["name"]]
    assert len(body_pc) == 1, f"cannot find head row for body {p['name']}"
    rows += ("    { 0x%08Xu, \"intra_resume_%08X\", %s },\n"
             % (p["pc"], p["pc"], p["name"]))
arr = ("\n/* contPreserveEretS26 [cp26] intra-body resume alias keys (generated;"
       "\n * marked interior by the composition root; see intra_body_alias_cp26.py) */\n"
       "const uint32_t ijim_intra_pcs[] = {\n"
       + "".join("    0x%08Xu,\n" % q for q in sorted({p["pc"] for p in plan}))
       + "};\nconst unsigned ijim_intra_pcs_count = sizeof(ijim_intra_pcs)/sizeof(ijim_intra_pcs[0]);\n")
reg = reg[:close] + "};\n" + arr + reg[close + len("};\n"):]
# insert alias ROWS just before the bodies-array closing brace (pattern is the
# fresh "\n};\n"+arr seam created above)
reg_new = reg.replace("\n};\n" + arr, "\n" + rows + "};\n" + arr, 1)
open(a.registry_c, "w").write(reg_new)

h = open(a.registry_h).read()
if "ijim_intra_pcs" not in h:
    decls = ("extern const uint32_t ijim_intra_pcs[];\nextern const unsigned "
             "ijim_intra_pcs_count;\n")
    if "#endif /* IJIM_V2_GEN_REGISTRY_TABLE_H */" in h:
        h = h.replace("#endif /* IJIM_V2_GEN_REGISTRY_TABLE_H */",
                      decls + "#endif /* IJIM_V2_GEN_REGISTRY_TABLE_H */")
    elif "\n#endif\n" in h:
        h = h.replace("\n#endif\n", "\n" + decls + "#endif\n", 1)
    else:
        sys.exit("intra_body_alias_cp26: cannot find #endif sentinel in "
                 f"{a.registry_h} (header shape drift -- refuse to guess)")
    open(a.registry_h, "w").write(h)

if a.report:
    json.dump(report, open(a.report, "w"), indent=1)
print(f"[cp26] intra-body aliases applied: {len(plan)} into {len(by_body)} bodies "
      f"(registry rows appended: {len(plan)})")
