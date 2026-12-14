#!/usr/bin/env python3
"""logoLoopGapLL520 [ll520-resumecover] RESUME-CELL COVERAGE wave (mechanism layer).

WHY (owner ruling doctrine, 2026-11-27): "Do NOT play whack-a-mole across the
resume-site return cells - fix WHY it needed a key at all." The wall family is
the es6-jalink-v2 RETURN CELL demand class: `$ra-driven jr-return target has no
compiled body (extract-absent)` FRONTIER rc=42 deaths (witnessed: 0x4000B024 ->
installed; its caller-link successor 0x410A1E68 = THIS lane's CR-C-named wall;
historically the same species fired one level per install: nf89 died inside
dc0_retry_wait at 0x40017178, whose cp26 alias merely MOVED the demand up to
present_lucasarts_logo's link value for the next call frame). Hardware never
needs a "key" for such a fetch: it simply continues at machine $ra with the live
register era. The substrate's faithful analogue already EXISTS (cp26 interior
resume protocol: chokepoints set ijim_resume_target iff the resolved slot may
consume it; the containing body's injected prologue dispatch routes control to
the interior label and executes the identical statement sequence hardware runs
from that word onward). What was missing was COVERAGE: cp26 rows are installed
ONE-BY-WITNESSED-DEMAND, so every fresh demand dies first.

MECHANISM (this transform): statically derive the ENTIRE demand universe from
committed corpus facts - every `ctx->r31 = 0X<PC>u; /*[es6-jalink-v2]*/` link
value is by construction a pc execution returns to - and pre-cover EVERY such
cell that (a) lies strictly interior to an emit extent under the SAME extent
law as scripts/exec_lane/intra_body_alias_cp26.py (symbols.csv sizes x
config_used.toml overrides x manual anchors), (b) survives the SAME owner
arbitration (solo containment, or R1 provenance priority with the [tt88] exact
TAIL-TIE guard; tail-drift/ambiguity/multiELF REFUSE under named tokens), and
(c) carries a usable continuation in the elected owner's emitted region (an
existing L_<pc>: label reused, else inserted immediately before the emitter's
own `// 0x<PC>:` word comment exactly like cp26).

ZERO LEDGER ROWS. Unlike cp26 this wave adds NOTHING to intra_alias.toml,
NOTHING to registry_table.c's ijim_all_bodies[] / ijim_intra_pcs[], and prints
NO new banner: the counts behind `REGISTRY functions registered=` and
`INTRA-BODY aliases marked=` are UNMOVED, which is what keeps the era#11 stream
byte-inert below cap. Resolution instead rides a SEPARATE generated table
(gen/recomp/resume_cell_cover_ll520.{c,h}) consumed ONLY by the exec_core
func-map LOOKUP FALLBACK + interior-mark extension (see
src/exec_core/ijim_exec_funcs.[ch]); bodies gain only inert prologue compares
(tagged [ll520-resumecover]) gated behind the same total set/clear discipline
as cp26 keys. Below-cap inertness proof: the fallback route can fire ONLY where
an unkeyed return-cell demand exists, and every such demand in a surviving
world previously meant rc=42 death at that instant - zero FRONTIER rows exist
below the era cap in any banked stream.

Usage: resume_cover_ll520.py [--game-c F] [--registry-c F] [--symbols F]
       [--config F] [--cover-c OUT.c] [--cover-h OUT.h] [--report OUT.json]
       (--dry | --check | --apply | --self-test)
Exit 0 ok; --check fails RED on drift; refusals never abort the wave - they are
counted and reported per class (they were NEVER on an executed path; see
docs/returnCellCoverageTQ513_impl_2026-11-27.md D2 arithmetic).
"""
import argparse, csv, json, os, re, subprocess, sys, tempfile

ap = argparse.ArgumentParser()
ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
ap.add_argument("--registry-c", default="gen/recomp/registry_table.c")
ap.add_argument("--symbols", default="gen/recomp/symbols.csv")
ap.add_argument("--config", default="gen/recomp/config_used.toml")
ap.add_argument("--cover-c", default="gen/recomp/resume_cell_cover_ll520.c")
ap.add_argument("--cover-h", default="gen/recomp/resume_cell_cover_ll520.h")
ap.add_argument("--report", default=None)
ap.add_argument("--aliases", default=None,
                help="intra_alias.toml whose declared demands are owned by the "
                     "cp26/fkJ2 registry installers (excluded from cover plan); "
                     "default: intra_alias.toml beside --symbols, else none")
# [rc527-tailtie] dmaReturnCoverRC527: ROM ground-truth path enabling the
# tail-tie OVERRIDE gate. When supplied, a tail-mismatch cell whose ROM control
# flow provably reaches the ELF body's own `jr $ra` at/past the max synthetic
# anchor tail (i.e. the anchor TRUNCATES the return) is ELECTED to the ELF body
# instead of refused. Absent --rom the gate is inert and the historical
# tail-mismatch refusal is preserved verbatim (self-test / ROM-less runs).
ap.add_argument("--rom", default=None)
mode = ap.add_mutually_exclusive_group(required=True)
mode.add_argument("--dry", action="store_true")
mode.add_argument("--check", action="store_true")
mode.add_argument("--apply", action="store_true")
mode.add_argument("--self-test", action="store_true")
a = ap.parse_args()

TAG = "[ll520-resumecover]"
MARK = ("/* [ll520] resume-cell coverage dispatch (generated; see scripts/"
        "logoLoopGapLL520tools/resume_cover_ll520.py) */")
HDR_RE = re.compile(r'RECOMP_FUNC void ([A-Za-z0-9_]+)\(uint8_t\* rdram, '
                    r'recomp_context\* ctx\) \{\n')


# ==== [rc527-tailtie] dmaReturnCoverRC527 ROM control-flow trace ============
# The [tt88] tail-tie guard refuses every nested synthetic-anchor cohort whose
# tail drifts from the ELF body tail, because the anchor MAY represent a
# different control-flow boundary. That is a CONSERVATISM, not a mechanism
# limit: for the LL520 lookup-FALLBACK the correct owner is whichever emitted
# body reproduces the ROM's ACTUAL control flow from the demand cell to its
# return. We settle it per-cell against the ROM bytes: trace straight-line +
# intra-elf branches + jal-past-delay-slot from the demand pc; if the first
# `jr $ra`/`jalr` reached lies INSIDE the ELF extent AND at/after the max
# anchor tail, the anchor truncates the return and the ELF body is the correct
# owner. If the trace leaves the ELF window, loops, or returns BEFORE the max
# anchor tail, the anchor may be the intended owner -> keep the refusal.
import struct as _struct

def rom_word(rom_bytes, ram):
    """Read a big-endian MIPS word at guest ram (0x4-form or 0x8-form) from the
    main-span ROM image. file_off = ram-0x3FFFF400 (0x4-form) / ram-0x7FFFF400."""
    if 0x40000000 <= ram < 0x80000000:
        foff = ram - 0x3FFFF400
    else:
        foff = ram - 0x7FFFF400
    if foff < 0 or foff + 4 > len(rom_bytes):
        return None
    return _struct.unpack_from(">I", rom_bytes, foff)[0]


def rom_trace_first_return(rom_bytes, start, lo, hi, limit=512):
    """Follow ROM control flow from `start`, only following jumps/branches that
    stay inside [lo,hi). Return (kind, addr):
      ('jr'|'jalr', pc)  first return instruction reached inside the window
      ('leaves', pc)      an unconditional jump left the window
      ('branch-leaves', pc) a conditional branch target left the window
      ('limit', pc)       step budget exhausted
      ('noimage', pc)     ROM word unreadable
    Conditional branches follow the FALL-THROUGH path but the taken target is
    still range-checked (a taken branch that leaves the elf is NOT elf-correct)."""
    seen = set()
    pc = start
    for _ in range(limit):
        if not (lo <= pc < hi):
            return ("leaves", pc)
        if pc in seen:
            return ("loop", pc)
        seen.add(pc)
        word = rom_word(rom_bytes, pc)
        if word is None:
            return ("noimage", pc)
        op = (word >> 26) & 0x3F
        rt = (word >> 16) & 0x1F
        imm = word & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0:                                   # SPECIAL
            f3 = word & 0x3F
            if f3 == 8:  return ("jr", pc)            # jr $rs
            if f3 == 9:  return ("jalr", pc)          # jalr $rd,$rs
            pc += 4; continue
        if op == 2:                                   # j
            tgt = (pc & 0xF0000000) | ((word & 0x03FFFFFF) << 2)
            if not (lo <= tgt < hi):
                return ("leaves", pc)
            pc = tgt; continue
        if op == 3:                                   # jal: continue past delay slot
            pc += 8; continue
        if op in (4, 5, 6, 7):                        # beq/bne/blez/bgtz
            tgt = pc + 4 + simm * 4
            if not (lo <= tgt < hi):
                return ("branch-leaves", pc)
            pc += 8; continue
        if op == 1:                                   # REGIMM bltz/bgez/…
            if rt in (0, 1, 16, 17):
                tgt = pc + 4 + simm * 4
                if not (lo <= tgt < hi):
                    return ("branch-leaves", pc)
                pc += 8; continue
            pc += 4; continue
        pc += 4
    return ("limit", pc)


def rom_tailtie_elf_correct(rom_bytes, pc, elf_lo, elf_hi, max_anchor_tail):
    """True iff the ROM return from `pc` is a jr/jalr inside the ELF extent at
    an address >= the max synthetic anchor tail (anchor truncates -> ELF wins)."""
    if rom_bytes is None:
        return False
    kind, ret = rom_trace_first_return(rom_bytes, pc, elf_lo, elf_hi)
    return kind in ("jr", "jalr") and ret >= max_anchor_tail


def rom_reaches_elf_jr(rom_bytes, pc, elf_lo, elf_hi):
    """[contCellCoverFix] True iff ROM control flow from `pc` reaches its
    first jr/jalr INSIDE the ELF window (any position). Used only together
    with the any-tied anchor condition in build_plan: a synthetic anchor
    whose tail ties the ELF tail exactly proves the ELF tail is the shared
    function boundary, so the historical `ret >= max_anchor_tail` test --
    unsatisfiable when max_anchor_tail == elf_hi (the jr sits at hi-8) --
    must not veto the election (owner rc=42 witness: 0x4001DCCC in
    coldtbl_instance_row_flush; tied cu17_anchor_4001DBEC hi=0x4001DD14
    plus truncated resume_site_4001DBE8 hi=0x4001DCF4; ROM jr@0x4001DD0C)."""
    if rom_bytes is None:
        return False
    kind, ret = rom_trace_first_return(rom_bytes, pc, elf_lo, elf_hi)
    return kind in ("jr", "jalr")



def index_bodies(text):
    """name -> (open_end, close_end) for uniquely-emitted bodies; names with
    multiple emissions are DROPPED (region-count refusal class). close_end is
    the NEXT header start: emitted closers vary (`\\n}\\n`, `;}\\n`), so the
    inter-header bound is the robust delimiter; segments then cover exactly one
    function each (C forbids nesting)."""
    hdrs = list(HDR_RE.finditer(text))
    spans = {}
    dup = set()
    for i, hm in enumerate(hdrs):
        nm = hm.group(1)
        end = hdrs[i + 1].start() if i + 1 < len(hdrs) else len(text)
        if nm in spans or nm in dup:
            dup.add(nm); continue
        spans[nm] = (hm.end(), end)
    for nm in dup:
        spans.pop(nm, None)
    return spans


def build_plan(game_path, reg_path, sym_path, cfg_path, rom_bytes=None,
               aliases_path=None):
    # ---- emit extents: EXACT intra_body_alias_cp26.py law ------------------
    cfg_txt = open(cfg_path).read()
    cfg_sizes = {m.group(1): int(m.group(2), 16)
                 for m in re.finditer(r'\{ name = "([^"]+)", size = (0x[0-9A-Fa-f]+) \}', cfg_txt)}
    # [PMC817 stub-owner-exclusion] A config `stubs=[...]` name is emitted by the
    # pinned fork as a REFUSAL SHELL (ijim_exec_raise "emitter-skipped data-blob
    # shell ... entered"), NOT a code body. When a later mega-extent lift (e.g.
    # titleArtLiftTL549 present_title_artwork_menu size 0x1DFC) ABSORBS the stub's
    # words, the stub's own symtab extent still lingers in symbols.csv and the
    # ELF-owner arbitration below saw TWO ELF owners for every interior return cell
    # in the overlap, refusing the whole family as `ambiguous` -> the real lifted
    # body's own words became extract-absent resume targets (witnessed rc=42
    # cont-unmapped pc=0x4109AB28, jr-$ra return from thread_raw4_8002fdc8 into
    # present_title_artwork_menu's absorbed span). A refusal shell can NEVER be a
    # valid resume owner, so drop stub extents from the owner universe entirely.
    stub_names = set()
    _sm = re.search(r'^stubs\s*=\s*\[(.*?)\]', cfg_txt, re.M)
    if _sm:
        stub_names = set(re.findall(r'"([^"]+)"', _sm.group(1)))
    manuals = {}
    for m in re.finditer(r'\[\[input\.manual_funcs\]\][^\[]*?name = "([^"]+)"'
                         r'[^\[]*?vram = (0x[0-9A-Fa-f]+)\s*\nsize = (0x[0-9A-Fa-f]+)',
                         cfg_txt, re.S):
        manuals[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    ext = []
    sym_rows = list(csv.DictReader(open(sym_path)))
    sym_names = {r["name"] for r in sym_rows}
    for r in sym_rows:
        v = int(r["vram"], 16); s = int(r["size"], 16) if r["size"] else 0
        n = r["name"]; org = r.get("origin", "") or ""
        if n in stub_names: continue            # [PMC817] refusal shell != owner
        if n in cfg_sizes: s = max(s, cfg_sizes[n])
        if n in manuals:   v, s = manuals[n]
        if s > 0: ext.append((v, v + s, n, org))
    for nm, (v, s) in manuals.items():
        if nm not in sym_names and s > 0 and nm not in stub_names:
            ext.append((v, v + s, nm, "manual_func"))
    ext.sort(key=lambda e: e[0])                # enable lo-break in the scan

    game = open(game_path).read()
    spans = index_bodies(game)

    # ---- today resolvable keys (heads AND installed cp26 alias rows) -------
    reg = open(reg_path).read()
    row_re = re.compile(r'\{\s*0x([0-9A-Fa-f]{8})u?,\s*"([^"]+)",\s*([A-Za-z0-9_]+)\s*\},')
    known_keys = {int(m.group(1), 16) for m in row_re.finditer(reg)}

    # ---- [regenPromoteAdj] declared-demand precedence -----------------------
    # pcs declared in intra_alias.toml are OWNED by the cp26/fkJ2 registry
    # installers (five-surface law pinned by intra_body_alias T13/T14). The
    # [fkJ5-jrc865] BATCH-D seat runs AFTER this generator in the pipeline, so
    # at plan time those pcs are not yet registry keys; covering them here made
    # ll520 emit a duplicate resume compare in the same body (8 sites measured
    # on era rom-match-20261211, rg540 C6) that the later installer then
    # re-emitted. Declared demands are therefore excluded from the cover plan
    # exactly like already-installed keys: if the designated installer later
    # refuses one, the pipeline exits RED there (no silent hole). The pipeline
    # passes the repo toml via --aliases (its scratch OUT dir holds only the
    # cp26only split, which EXCLUDES fk demands by construction); fallback is
    # intra_alias.toml beside symbols.csv; absent toml (hermetic fixtures,
    # no --aliases) -> empty set, fixtures stay byte-unchanged.
    declared_demands = set()
    _toml = aliases_path or os.path.join(
        os.path.dirname(os.path.abspath(sym_path)), "intra_alias.toml")
    if _toml and os.path.isfile(_toml):
        declared_demands = {int(m.group(1), 16) for m in re.finditer(
            r'(?m)^pc = (0x[0-9A-Fa-f]+)\s*$', open(_toml).read())}
        print(f"[ll520] [declared-demand precedence] excluding "
              f"{len(declared_demands)} intra_alias-declared demand pc(s) from "
              f"cover plan (owned by cp26/fkJ2 installers): {_toml}")

    # ---- demand universe: every es6-jalink link value (distinct pcs) ------
    cells = set(int(x, 16) for x in re.findall(
        r'ctx->r31 = 0X([0-9A-Fa-f]{8})u; /\*\[es6-jalink-v2\]\*/', game))
    # [contCellCoverFix] WIDENED DEMAND GRAMMAR (owner whole-corpus audit,
    # 2026-12-11): the es6-jalink-v2 setter only marks the `jal imm` sites
    # the emitter rewrote as direct calls. A $ra-continuation demand can
    # equally be authored by any other link-writing instruction whose site
    # the emitter did NOT tag that way (direct-call sites without the
    # setter, fk302 `jalr` links tagged [fkFK302-jalrlink-v1], and the
    # REGIMM link forms). The emitted word comments are the corpus-wide
    # ground truth for those sites: `// 0x<PC>: <mnem>` with mnem in
    # {jal, jalr, bltzal, bgezal, bal, jalx} writes $ra := PC+8 (delay
    # slot executes, continuation lands at PC+8), so PC+8 joins the
    # demand universe. Union with the setter set (never replaces it);
    # known_keys + owner arbitration + word-anchor checks below are
    # unchanged, so widening only ADDS electable cells -- every cell it
    # adds still has to survive solo/R1 ownership and carry its label in
    # the elected body. Whole-corpus census at introduction: 40,415
    # jal-family sites, 9,946 distinct return cells, of which 96 were
    # table-missing and electable (all 8 jalr + 6 bltzal + 8 bgezal
    # missing cells among them; bal/jalx: 0 sites in corpus).
    for m in re.finditer(r'(?m)^[ \t]*// 0x([0-9A-Fa-f]{8}):[ \t]+'
                         r'(jalr|bltzal|bgezal|jalx|jal|bal)\b', game):
        cells.add(int(m.group(1), 16) + 8)

    body_cache = {}
    def body_of(name):
        if name not in body_cache:
            st, en = spans[name]
            body_cache[name] = game[st:en]
        return body_cache[name]

    plan, refusals = [], {"no-extent": [], "ambiguous": [], "tail-mismatch": [],
                          "region-count": [], "no-word-anchor": []}
    tailtie_override = []   # [rc527-tailtie] cells elected to ELF via ROM trace
    for pc in sorted(cells):
        if pc in known_keys:
            continue                                   # resolvable TODAY
        if pc in declared_demands:
            continue                                   # owned by cp26/fkJ2 installer (above)
        cs = []
        for e in ext:                           # ext sorted by lo: break at lo>pc
            if e[0] > pc:
                break
            if e[0] <= pc < e[1] - 3 and e[0] != pc:
                cs.append(e)
        names = sorted({c[2] for c in cs if c[2]})
        if not cs or not names:
            refusals["no-extent"].append(pc); continue
        chosen = None
        if len(names) == 1:
            chosen = names[0]
        else:
            elf_c = {c[2]: c for c in cs if c[3] == "elf_sym"}
            syn_c = [c for c in cs if c[3] != "elf_sym"]
            if len(elf_c) == 1 and all(c[3] == "manual_func" for c in syn_c):
                e = next(iter(elf_c.values()))
                nested = all(e[0] <= m[0] and m[1] <= e[1] for m in syn_c)
                tied = all(m[1] == e[1] for m in syn_c)   # [tt88] TAIL-TIE
                if nested and tied:
                    chosen = e[2]
                elif nested:
                    # [rc527-tailtie] ROM-trace override: if the ROM's actual
                    # control flow from this demand cell reaches the ELF body's
                    # own jr $ra at/after the max anchor tail, the synthetic
                    # anchor TRUNCATES the return and the ELF is the correct
                    # resume owner. Elect it (falls through to the word-anchor
                    # + region checks below). Otherwise keep the tt88 refusal.
                    # [contCellCoverFix anytied-rom] AMENDMENT: when at least
                    # one nested synthetic anchor TIES the ELF tail exactly
                    # (hi == elf hi) while another truncates it, the tied
                    # anchor itself satisfies tt88's safety property -- the
                    # ELF tail is a proven shared boundary -- and the
                    # truncating anchor is a sub-extent split of the same
                    # function (e.g. resume_site_* handing off at its hi via
                    # a tail-contig edge), not a competing boundary. The
                    # rc527 test `ret >= max_anchor_tail` is then
                    # UNSATISFIABLE (max_tail == elf_hi, jr at hi-8), which
                    # is exactly how 0x4001DCCC (owner rc=42) was refused.
                    # Elect ELF iff some anchor ties AND the ROM trace
                    # reaches a jr/jalr inside the ELF window. ROM remains
                    # required (wave-2 replay seat unchanged); no-tied-anchor
                    # cohorts keep the historical refusal verbatim.
                    max_tail = max(m[1] for m in syn_c)
                    if rom_tailtie_elf_correct(rom_bytes, pc, e[0], e[1], max_tail):
                        chosen = e[2]
                        tailtie_override.append(pc)
                    elif (any(m[1] == e[1] for m in syn_c)
                            and rom_reaches_elf_jr(rom_bytes, pc, e[0], e[1])):
                        chosen = e[2]
                        tailtie_override.append(pc)
                    else:
                        refusals["tail-mismatch"].append(pc); continue
                else:
                    refusals["ambiguous"].append(pc); continue
            else:
                refusals["ambiguous"].append(pc); continue
        if chosen not in spans:
            refusals["region-count"].append(pc); continue
        body = body_of(chosen)
        if not re.search(r'(?m)^L_%08X:\s*$' % pc, body) \
           and ("// 0x%08X:" % pc) not in body:
            refusals["no-word-anchor"].append(pc); continue
        plan.append({"pc": pc, "name": chosen})
    return plan, refusals, tailtie_override


def inject_region(src, open_end, close_end, pcs):
    """Same injection shape as intra_body_alias_cp26.py inject_region, MY tag.
    Caller passes byte offsets delimiting the body interior (opening-brace line
    end .. closing "\n}\n") so a RIGHT-TO-LEFT sweep keeps every not-yet-
    processed span valid."""
    body = src[open_end:close_end]
    acts = {}
    for pc in sorted(pcs):
        lab = "L_%08X" % pc
        word_anchor = "// 0x%08X:" % pc
        lines = body.splitlines(keepends=True)
        idxs = [i for i, l in enumerate(lines) if word_anchor in l]
        assert idxs, hex(pc)
        if re.search(r'(?m)^%s:\s*$' % lab, body):
            acts[pc] = "reused-existing-label"
        else:
            lines.insert(idxs[0], "%s:\n" % lab)
            body = "".join(lines)
            acts[pc] = "inserted-label%s" % ("(dup-word-copies=%d)" % (len(idxs)-1)
                                             if len(idxs) > 1 else "")
    blines = body.splitlines(keepends=True)
    k = 0
    while k < len(blines):
        s_ = blines[k].strip()
        if s_ == "" or (s_ and not s_.startswith("//") and not s_.endswith(":")):
            k += 1
        else:
            break
    off = sum(len(x) for x in blines[:k])
    disp = ["    %s\n" % MARK]
    for pc in sorted(pcs):
        disp.append("    extern uint32_t ijim_resume_target;\n"
                    "    if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u;"
                    " goto L_%08X; }   /* %s es6-jalink-v2 return cell */\n"
                    % (pc, pc, TAG))
    body_final = body[:off] + "".join(disp) + body[off:]
    return src[:open_end] + body_final + src[close_end:], acts


def cover_text(plan):
    hh = """/* logoLoopGapLL520 [ll520-resumecover] RESUME-CELL COVERAGE table (generated).
 * NOT part of ijim_all_bodies[] / ijim_intra_pcs[]: these cells are NEVER
 * registered into the func map (banner census UNMOVED by design). Consumed
 * ONLY through ijim_exec_funcs_set_resume_cover() by the composition root;
 * exec_core resolves them as a LOOKUP FALLBACK with interior semantics. The
 * listed fn's emitted bodies carry the matching injected prologue dispatch
 * (tag %s). Regenerate with scripts/logoLoopGapLL520tools/resume_cover_ll520.py.
 */
#ifndef IJIM_V2_GEN_RESUME_CELL_COVER_LL520_H
#define IJIM_V2_GEN_RESUME_CELL_COVER_LL520_H
#include "exec_core/ijim_exec_funcs.h"
extern const ijim_exec_cover_ent_t ijim_resume_cover_ents[];
extern const unsigned ijim_resume_cover_ent_count;
#endif
""" % TAG
    c = ('#include "recomp.h"\n#include "funcs.h"\n'
         '#include "resume_cell_cover_ll520.h"\n\n'
         'const ijim_exec_cover_ent_t ijim_resume_cover_ents[] = {\n')
    for p in sorted(plan, key=lambda x: x["pc"]):
        c += ("    { 0x%08Xu, \"resume_cell_%08X\", %s },\n"
              % (p["pc"], p["pc"], p["name"]))
    c += ("};\nconst unsigned ijim_resume_cover_ent_count = "
          "sizeof(ijim_resume_cover_ents)/sizeof(ijim_resume_cover_ents[0]);\n")
    return c, hh


def main():
    if a.self_test:
        return self_test()

    rom_bytes = open(a.rom, "rb").read() if a.rom else None
    plan, refusals, tailtie_override = build_plan(
        a.game_c, a.registry_c, a.symbols, a.config, rom_bytes,
        aliases_path=a.aliases)
    tot_ref = sum(len(v) for v in refusals.values())
    print(f"[ll520] demand universe minus resolvable-today: planned={len(plan)} "
          f"refused={tot_ref} " + " ".join(f"{k}={len(v)}" for k, v in refusals.items()))
    if tailtie_override:
        print(f"[rc527-tailtie] ROM-trace tail-tie OVERRIDE elected {len(tailtie_override)} "
              f"cell(s) to their ELF owner (anchor truncates the return): "
              + " ".join("0x%08X" % q for q in tailtie_override))

    game = open(a.game_c).read()
    want_c, want_h = cover_text(plan)

    if a.check:
        spans = index_bodies(game)
        missing = []
        for p in plan:
            sp = spans.get(p["name"])
            if not sp:
                missing.append((p, "no-region")); continue
            seg = game[sp[0]:sp[1]]
            need = "goto L_%08X;" % p["pc"]
            if MARK not in seg or need not in seg:
                missing.append((p, "no-injection"))
        tab_ok = (os.path.exists(a.cover_c) and open(a.cover_c).read() == want_c
                  and os.path.exists(a.cover_h) and open(a.cover_h).read() == want_h)
        print(f"--check: coverable={len(plan)} injected={len(plan)-len(missing)} "
              f"table={'yes' if tab_ok else 'NO/DRIFT'}")
        for p, w in missing[:40]:
            print(f"  MISSING {w} pc=0x{p['pc']:08X} body={p['name']}")
        sys.exit(0 if not missing and tab_ok else 1)

    if a.dry:
        by_body = {}
        for p in plan: by_body.setdefault(p["name"], []).append(p["pc"])
        print(f"[ll520] dry: bodies_to_touch={len(by_body)} "
              f"injections={sum(len(v) for v in by_body.values())}")
        for p in sorted(plan, key=lambda x: x["pc"]):
            if 0x410A1E60 <= p["pc"] <= 0x410A2100:
                print(f"  LOGOBAND pc=0x{p['pc']:08X} -> {p['name']}")
        for k, v in refusals.items():
            for pc in v[:5]:
                print(f"  REFUSE[{k}] pc=0x{pc:08X}")
        return 0

    # --apply ----------------------------------------------------------------
    spans = index_bodies(game)
    by_body = {}
    for p in plan: by_body.setdefault(p["name"], []).append(p["pc"])
    newgame = game
    already = 0
    report = {"injections": [], "bodies_touched": len(by_body),
              "refusals": {k: ["%08X" % q for q in vv] for k, vv in refusals.items()}}
    ordered = []
    for name, pcs in by_body.items():
        st, en = spans[name]
        ordered.append((st, en, name, sorted(pcs)))
    ordered.sort(reverse=True)                    # RIGHT-TO-LEFT sweep
    for st, en, name, pcs in ordered:
        seg = newgame[st:en]
        # [PMC817 residue-fix] idempotence must key on the RESUME DISPATCH line
        # itself, not a bare `goto L_<pc>`: the emitter's OWN control flow already
        # contains `goto L_<pc>` for many interior words (e.g. 0x4109B324/A3A0/
        # BE00/BFF4 inside the PTAM mega-extent), so the old predicate marked such
        # cells "already present" and skipped the dispatch while still emitting the
        # cover-table row -> table-only residue (rg520 C3 RED: table promises a
        # resume cell the body cannot route to). Key on the tagged dispatch instead.
        have = [q for q in pcs
                if ("ijim_resume_target == 0x%08Xu" % q) in seg and TAG in seg]
        todo = [q for q in pcs if q not in have]
        already += len(have)
        if todo:
            newgame, acts = inject_region(newgame, st, en, todo)
            for q in todo:
                report["injections"].append({"pc": "%08X" % q, "body": name,
                                             "label": acts[q]})
    open(a.game_c, "w").write(newgame)
    c, h = cover_text(plan)
    open(a.cover_c, "w").write(c)
    open(a.cover_h, "w").write(h)
    if a.report:
        json.dump(report, open(a.report, "w"), indent=1)
    print(f"[ll520] applied: injections_new={len(report['injections'])} "
          f"idempotent-already-present={already} bodies={len(by_body)} "
          f"table_rows={len(plan)}")
    return 0


def self_test():
    """Hermetic synthetic-corpus test of the transform (zero boots)."""
    d = tempfile.mkdtemp(prefix="ll520st_", dir="/tmp/opencode")
    g = os.path.join(d, "ijim_game.c"); s = os.path.join(d, "symbols.csv")
    c = os.path.join(d, "config_used.toml"); r = os.path.join(d, "registry_table.c")
    open(g, "w").write('''RECOMP_FUNC void alpha_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ijim_cpu_block_charge(3u, 0x40000100u); /*[ax237-blkchg alpha_body]*/
    // 0x40000100: jal         0x40000200

    ctx->r31 = 0X40000108u; /*[es6-jalink-v2]*/
    beta_body(rdram, ctx);
        goto after_0;
    // 0x40000104: nop

    after_0:
    // 0x40000108: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
L_4000010C:
    // 0x4000010C: jr          $ra
    return;
;}
RECOMP_FUNC void beta_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ijim_cpu_block_charge(2u, 0x40000200u); /*[ax237-blkchg beta_body]*/
    // 0x40000200: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x40000204: jr          $ra
    return;
;}
''')
    open(s, "w").write("name,vram,size,origin\nalpha_body,0x40000100,0x10,elf_sym\n"
                       "beta_body,0x40000200,0x8,elf_sym\n")
    open(c, "w").write("# empty config\n")
    open(r, "w").write('''const ijim_entry_body_t ijim_all_bodies[] = {
    { 0x40000100u, "alpha_body", alpha_body },
    { 0x40000200u, "beta_body", beta_body },
};
const unsigned ijim_all_bodies_count = sizeof(ijim_all_bodies)/sizeof(ijim_all_bodies[0]);
''')
    cc = os.path.join(d, "cover.c"); ch = os.path.join(d, "cover.h")
    argv = ["--game-c", g, "--registry-c", r, "--symbols", s, "--config", c,
            "--cover-c", cc, "--cover-h", ch]
    def run(extra):
        cp = [sys.executable, __file__] + argv + extra
        p = subprocess.run(cp, capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr
    rc, out = run(["--dry"])
    # interior cell 0x40000108 (jal@0x40000100 + 8) of alpha is the only
    # coverable demand (es6 setter and widened word-comment grammar agree).
    assert rc == 0 and "planned=1" in out, f"dry failed:\n{out}"
    rc, out = run(["--apply"])
    assert rc == 0 and "injections_new=1" in out, f"apply failed:\n{out}"
    txt = open(g).read()
    assert MARK in txt and "goto L_40000108;" in txt, "injection missing"
    rc, out = run(["--check"]);          assert rc == 0, f"check after apply failed:\n{out}"
    rc, out = run(["--apply"])
    assert rc == 0 and "injections_new=0" in out and "idempotent-already-present=1" in out, \
        f"re-apply not idempotent:\n{out}"
    rc, out = run(["--check"]);          assert rc == 0, f"check after re-apply failed:\n{out}"
    # drift bite: strip one injected line -> --check must go RED
    t2 = txt.replace(" goto L_40000108;", " /*gone*/ ;")
    open(g, "w").write(t2)
    rc, out = run(["--check"]);          assert rc != 0, "drift NOT caught"

    # ==== [rc527-tailtie] ROM-trace tail-tie OVERRIDE gate test =============
    # Direct unit checks of the gate predicate against a synthetic ROM image.
    import struct as _st
    rom = bytearray(0x4000)
    # jr $ra (0x03E00008) at ram 0x40001114 -> foff 0x40001114-0x3FFFF400=0x1D14
    rom[0x1D14:0x1D18] = _st.pack(">I", 0x03E00008)
    rom = bytes(rom)
    # ELF-CORRECT: trace from 0x4000110C reaches jr@0x40001114 >= anchor tail 0x1110
    assert rom_tailtie_elf_correct(rom, 0x4000110C, 0x40001100, 0x40001120,
                                  0x40001110) is True, "gate should elect ELF"
    # NOT elf-correct: anchor tail 0x40001118 is PAST the jr -> anchor covers return
    assert rom_tailtie_elf_correct(rom, 0x4000110C, 0x40001100, 0x40001120,
                                  0x40001118) is False, "anchor covers return, keep refusal"
    # NOT elf-correct: no ROM image supplied -> gate inert
    assert rom_tailtie_elf_correct(None, 0x4000110C, 0x40001100, 0x40001120,
                                  0x40001110) is False, "no ROM must keep refusal"
    # leaves-window: jr sits OUTSIDE the elf extent -> trace leaves, refuse
    rom2 = bytearray(0x4000)
    rom2[0x1E14:0x1E18] = _st.pack(">I", 0x03E00008)   # jr at 0x40001214 (outside)
    assert rom_tailtie_elf_correct(bytes(rom2), 0x4000110C, 0x40001100,
                                 0x40001120, 0x40001110) is False, \
        "return outside elf window must not elect ELF"

    # Corpus round-trip: a tail-mismatch cohort that the ROM proves ELF-owned.
    d2 = tempfile.mkdtemp(prefix="ll520tt_", dir="/tmp/opencode")
    g2 = os.path.join(d2, "ijim_game.c"); s2 = os.path.join(d2, "symbols.csv")
    c2 = os.path.join(d2, "config_used.toml"); r2 = os.path.join(d2, "registry_table.c")
    rom2f = os.path.join(d2, "synth.z64")
    open(g2, "w").write('''RECOMP_FUNC void gamma_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ijim_cpu_block_charge(3u, 0x40001100u); /*[ax237-blkchg gamma_body]*/
    // 0x40001100: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x40001104: jal         0x40001200

    ctx->r31 = 0X4000110Cu; /*[es6-jalink-v2]*/
    helper_body(rdram, ctx);
        goto after_0;
    // 0x40001108: nop

    after_0:
L_4000110C:
    // 0x4000110C: nop
    // 0x40001110: nop
    // 0x40001114: jr          $ra
    return;
;}
RECOMP_FUNC void helper_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ijim_cpu_block_charge(2u, 0x40001200u); /*[ax237-blkchg helper_body]*/
    // 0x40001200: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x40001204: jr          $ra
    return;
;}
''')
    open(s2, "w").write("name,vram,size,origin\ngamma_body,0x40001100,0x20,elf_sym\n"
                         "helper_body,0x40001200,0x8,elf_sym\n")
    open(c2, "w").write('[[input.manual_funcs]]\nname = "anchor_fn"\n'
                       'section = ".main.text"\nvram = 0x40001108\nsize = 0x8\n')
    open(r2, "w").write('''const ijim_entry_body_t ijim_all_bodies[] = {
    { 0x40001100u, "gamma_body", gamma_body },
    { 0x40001200u, "helper_body", helper_body },
};
const unsigned ijim_all_bodies_count = sizeof(ijim_all_bodies)/sizeof(ijim_all_bodies[0]);
''')
    open(rom2f, "wb").write(rom)
    cc2 = os.path.join(d2, "cover.c"); ch2 = os.path.join(d2, "cover.h")
    argv2 = ["--game-c", g2, "--registry-c", r2, "--symbols", s2, "--config", c2,
             "--cover-c", cc2, "--cover-h", ch2]
    def run2(extra):
        cp = [sys.executable, __file__] + argv2 + extra
        p = subprocess.run(cp, capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr
    # WITHOUT --rom: 0x4000110C stays a tail-mismatch refusal (planned=0).
    rc, out = run2(["--dry"])
    assert rc == 0 and "planned=0" in out and "tail-mismatch=1" in out, \
        f"no-rom tail-tie should refuse:\n{out}"
    # WITH --rom: the gate elects gamma_body (planned=1, override named).
    rc, out = run2(["--dry", "--rom", rom2f])
    assert rc == 0 and "planned=1" in out and "tail-mismatch=0" in out \
        and "0x4000110C" in out, f"rom tail-tie should elect ELF:\n{out}"
    rc, out = run2(["--apply", "--rom", rom2f])
    assert rc == 0 and "injections_new=1" in out, f"tail-tie apply failed:\n{out}"
    txt2 = open(g2).read()
    assert "goto L_4000110C;" in txt2, "tail-tie injection missing"
    rc, out = run2(["--check", "--rom", rom2f])
    assert rc == 0, f"tail-tie check after apply failed:\n{out}"
    rc, out = run2(["--apply", "--rom", rom2f])
    assert rc == 0 and "injections_new=0" in out, "tail-tie re-apply not idempotent"

    # ==== [contCellCoverFix] widened demand + anytied-rom tests ==============
    # (A) Widened demand grammar: a jal-family word-comment site whose return
    # cell carries NO es6-jalink-v2 setter anywhere is still demanded
    # (return = site PC + 8) and planned/injected like a setter cell.
    d3 = tempfile.mkdtemp(prefix="ll520ccf_", dir="/tmp/opencode")
    g3 = os.path.join(d3, "ijim_game.c"); s3 = os.path.join(d3, "symbols.csv")
    c3 = os.path.join(d3, "config_used.toml"); r3 = os.path.join(d3, "registry_table.c")
    open(g3, "w").write('''RECOMP_FUNC void delta_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ijim_cpu_block_charge(3u, 0x40002100u); /*[ax237-blkchg delta_body]*/
    // 0x40002100: jal         0x40002200
    // 0x40002104: nop
    helper3_body(rdram, ctx);
        goto after_0;
    // 0x40002104: nop
    after_0:
    // 0x40002108: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x4000210C: jr          $ra
    return;
;}
RECOMP_FUNC void helper3_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ijim_cpu_block_charge(2u, 0x40002200u); /*[ax237-blkchg helper3_body]*/
    // 0x40002200: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x40002204: jr          $ra
    return;
;}
''')
    open(s3, "w").write("name,vram,size,origin\ndelta_body,0x40002100,0x10,elf_sym\n"
                       "helper3_body,0x40002200,0x8,elf_sym\n")
    open(c3, "w").write("# empty config\n")
    open(r3, "w").write('''const ijim_entry_body_t ijim_all_bodies[] = {
    { 0x40002100u, "delta_body", delta_body },
    { 0x40002200u, "helper3_body", helper3_body },
};
const unsigned ijim_all_bodies_count = sizeof(ijim_all_bodies)/sizeof(ijim_all_bodies[0]);
''')
    cc3 = os.path.join(d3, "cover.c"); ch3 = os.path.join(d3, "cover.h")
    argv3 = ["--game-c", g3, "--registry-c", r3, "--symbols", s3, "--config", c3,
             "--cover-c", cc3, "--cover-h", ch3]
    def run3(extra):
        cp = [sys.executable, __file__] + argv3 + extra
        p = subprocess.run(cp, capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr
    # No r31 setter for 0x40002108 anywhere: widened grammar alone must plan it.
    assert "ctx->r31 = 0X40002108u" not in open(g3).read()
    rc, out = run3(["--dry"])
    assert rc == 0 and "planned=1" in out, f"widened-demand dry failed:\n{out}"
    rc, out = run3(["--apply"])
    assert rc == 0 and "injections_new=1" in out, f"widened-demand apply failed:\n{out}"
    assert "goto L_40002108;" in open(g3).read(), "widened-demand injection missing"
    rc, out = run3(["--check"]); assert rc == 0, f"widened-demand check failed:\n{out}"

    # (B) anytied-rom amendment: ELF body + one TIED manual anchor (hi == ELF
    # hi) + one TRUNCATING manual anchor. Historical rc527 test can never
    # fire (max_tail == elf_hi > jr), so without the amendment the cell is
    # refused even WITH --rom; with it, ROM jr inside the ELF window elects.
    d4 = tempfile.mkdtemp(prefix="ll520ccf2_", dir="/tmp/opencode")
    g4 = os.path.join(d4, "ijim_game.c"); s4 = os.path.join(d4, "symbols.csv")
    c4 = os.path.join(d4, "config_used.toml"); r4 = os.path.join(d4, "registry_table.c")
    rom4f = os.path.join(d4, "synth.z64")
    open(g4, "w").write('''RECOMP_FUNC void gamma_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ijim_cpu_block_charge(3u, 0x40001100u); /*[ax237-blkchg gamma_body]*/
    // 0x40001100: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x40001104: jal         0x40001200

    ctx->r31 = 0X4000110Cu; /*[es6-jalink-v2]*/
    helper_body(rdram, ctx);
        goto after_0;
    // 0x40001108: nop

    after_0:
L_4000110C:
    // 0x4000110C: nop
    // 0x40001110: nop
    // 0x40001114: jr          $ra
    return;
;}
RECOMP_FUNC void helper_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ijim_cpu_block_charge(2u, 0x40001200u); /*[ax237-blkchg helper_body]*/
    // 0x40001200: addiu       $sp, $sp, -0X20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x40001204: jr          $ra
    return;
;}
''')
    open(s4, "w").write(open(s2).read())
    open(c4, "w").write('[[input.manual_funcs]]\nname = "anchor_fn"\n'
                        'section = ".main.text"\nvram = 0x40001108\nsize = 0x8\n'
                        '[[input.manual_funcs]]\nname = "anchor_tied"\n'
                        'section = ".main.text"\nvram = 0x40001104\nsize = 0x1C\n')
    open(r4, "w").write(open(r2).read())
    open(rom4f, "wb").write(rom)
    cc4 = os.path.join(d4, "cover.c"); ch4 = os.path.join(d4, "cover.h")
    argv4 = ["--game-c", g4, "--registry-c", r4, "--symbols", s4, "--config", c4,
             "--cover-c", cc4, "--cover-h", ch4]
    def run4(extra):
        cp = [sys.executable, __file__] + argv4 + extra
        p = subprocess.run(cp, capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr
    rc, out = run4(["--dry"])
    assert rc == 0 and "planned=0" in out and "tail-mismatch=1" in out, \
        f"anytied no-rom should refuse:\n{out}"
    rc, out = run4(["--dry", "--rom", rom4f])
    assert rc == 0 and "planned=1" in out and "tail-mismatch=0" in out \
        and "0x4000110C" in out, f"anytied-rom should elect ELF:\n{out}"
    rc, out = run4(["--apply", "--rom", rom4f])
    assert rc == 0 and "injections_new=1" in out, f"anytied apply failed:\n{out}"
    rc, out = run4(["--check", "--rom", rom4f])
    assert rc == 0, f"anytied check failed:\n{out}"
    print("[ll520] SELF-TEST PASS (plan/apply/idempotence/check/drift-bite "
          "+ rc527 tail-tie ROM-trace gate + contCellCoverFix widened-demand "
          "+ anytied-rom)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
