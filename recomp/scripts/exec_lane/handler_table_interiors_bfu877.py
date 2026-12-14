#!/usr/bin/env python3
"""funcUnmappedTileBodyBFU877 [bfu877-handlertable] HANDLER-TABLE INTERIOR SEATS.

WHY (the wall this cures): press-era legs stop at t=4,356,840,152 rc=47 with
  [exec-raise] FUNC-UNMAPPED-REFUSE get_function: no body at vram=0x4102a63c ...
The caller is guest_proc1_81029c94, the bytecode-interpreter fetch/dispatch
loop: its materialized stream contains `lui $t2,0x4004 / ori $t2,$t2,0xA3B0 /
addu/lw/jr $t0` (@0x41029D38..0x41029D4C, emitted as IJIM_TAIL_EDGE "jr via
reg"), i.e. it loads an opcode-handler pointer from a dword table resident in
main RAM and tail-jumps through it. The table slots point either onto keyed
body heads (resolve fine) or INTO THE INTERIOR of already-emitted bodies --
chiefly ovl_island_41029e84 (47 slots incl. tonight's 0x4102A63C) plus one
interior cell of guest_proc1_81029c94 itself, plus a second band over
ovl_island_4102a8e8. The CFG emitter has NO edge to those interior cells (the
edges exist only in ROM data consumed by lw+jr at runtime), so no label, no
key, no body was ever emitted there; every existing interior-seating layer
(cp26 witnessed-demand, hg324/hij327 curated proposal CSVs, fkJ jalr-link,
ll520 return-cell cover) keys on RETURN-CALL demand universes and none models
data-table-driven jr dispatch. Result: first execution of that opcode case
refuses G3.

LAW (zero authored addresses; zero knobs; compile-in always-on regen stage):
  1. Extents come from gen/recomp/symbols.csv + config_used.toml overrides with
     cp26/ed77/tt88 loader semantics VERBATIM (origins included).
  2. CONSUMER discovery scans the merged aligned-dword union of extent spans
     (i.e. exactly where materialized code lives) for MIPS lui followed within
     two words by ori/addiu on the SAME register; the pair materializes a base
     value B. Guest bytes are read through the banked DUALSPAN-ROM-LAWS
     (main foff = ram - 0x7FFFF400 ; overlay foff = ram - 0x81000000 + 0x4DC30).
  3. From B, walk maximal runs of aligned dwords whose canonical form is a
     registry key head OR strictly contained in >=1 extent. A run is ACCEPTED
     as a handler table iff its length >= MIN_RUN(=8).
  4. For each interior slot not already a registry key / intra_pcs member:
     elect the owner body with cp26 R1 provenance-priority + tt88 exact
     TAIL-TIE arbitration copied verbatim. SOLO/R1-tt88 wins get seated.
     tail-mismatch/ambiguous elections are DISCLOSED (non-fatal census; they
     stay walls until their own evidence arrives -- same discipline as
     BBN875's skip-noframe disclosure). Word-anchor uniqueness inside the
     elected single-region body is required or disclosed as anchor-drift.
     Any candidate inside the owner-reserved §F window 0x410B48A0..0x410B4910
     ABORTS this stage LOUDLY (reserved cells belong to the owner).
  5. Seat shape = cp26-established hardware truth for "PC := interior word
     with live register era": registry alias row {pc,"intra_resume_pc",body},
     ijim_intra_pcs membership (composition root mark_interior => unconditional
     arming at both chokepoints; registry-class beats ll520 cover gating per
     iarIAR860 classifier law), prologue dispatch line consuming
     ijim_resume_target and goto-ing L_<pc> (label reused if the emitter made
     one, else inserted before the unique `// 0x<PC>:` word comment).

MODE B [bhj879-laddergrid] (tileCellMaterializeBHJ879 generalization of THIS
law, NOT a new stage -- same consumer discovery, second acceptance mode): step 3
modeled ONLY pointer-dword tables, so a consumer whose base B is itself the
first cell of an arithmetic-entry stub GRID (MIPS switch-stub ladder: control
enters at B + index*(1<<k) computed by sll/addu then jr/jalr-via-reg; each grid
cell an unconditional j to one shared intra-body landing pad) walks zero table
dwords and falls below MIN_RUN. The wall this cures: press legs stop identically
at t=4,356,840,251 rc=47 FUNC-UNMAPPED-REFUSE vram=0x41029f74, entered via the
island-entry lui+ori@0x41029E8C/E90 pair materializing base 0x41029F74 plus
`sll $t2,$v1,3 / addu $t2,$t2,$a0 / jr $t2` @0x41029EFC..F04 (IJIM_TAIL_EDGE
jr-via-reg class; guest RAM holds NO dword pointing there -- arrival purely
arithmetic). Mode B accepts: maximal run from B over stride S in {4,8,16} where
every entry decodes as J-type (op 0x02 -- ISA encoding only) landing on ONE
common target T resolved inside the elected extent, run length >= the SAME
MIN_RUN(8); cells seat through step 4 election + step 5 shape untouched, tagged
[bhj879-laddergrid]. Grid reads use the DUALSPAN low-24 bank mapping (foff =
(canon & 0xFFFFFF) + bank delta); foff_of() stays VERBATIM for Mode A byte-compat
-- its bit-24-carrying lo was never exercised because every accepted Mode-A
table lives in the main-RAM image. Whole-corpus census: exactly 1 grid (base
0x41029F74, S=8, run 16, owner ovl_island_41029e84 SOLO), all 16 cells share
tonight's defect. docs/tileCellMaterializeBHJ879_impl_2026-12-06.md.

MODE C [bke881-tailinside] (tailMismatchElectionBKE881 generalization of THIS
law, third acceptance mode -- NOT a new stage): step 4 election copied tt88 TAIL-TIE
VERBATIM, which requires nested manual_func candidates to be CO-TERMINOUS with the
single elf_sym owner. The wall this cures: press legs stop identically at
t=4,356,917,032 rc=47 FUNC-UNMAPPED-REFUSE vram=0x4102aa98, one of seven table-cell
thunks (addu $fp,$ra / j|jal island-head / nop entry stubs) inside ovl_island_4102a8e8
whose elections were DECLINED in the #19 census as tail-mismatch: candidate sets =
exactly ONE guest-ELF symtab symbol (Tier-1, symbols.csv origin elf_sym) plus N
synthetic resume_site_*/cu17_anchor_* manual_func carrier windows that all clip EARLY
at the shared epilogue head (static_9 boundary), i.e. strictly INSIDE the ELF extent.
Guest ROM words prove each thunk is an independent CFG node entered ONLY through the
runtime lw+jr table dispatch; no synthetic window claims a byte outside the ELF body.
TAIL-TIE veto can only ever signal a genuine ownership dispute when a synthetic extent
reaches BEYOND its elf_sym parent; disagreement by strict shrinkage cannot contest
Tier-1 provenance. Mode C elects via R3-nested-inside: exactly one elf_sym candidate
covers pc AND every other containing extent is STRICTLY NESTED inside it -> seat under
that elf_sym (the co-terminal case stays Mode A's R1-tt88, untouched). Mode-A/B laws,
elections, tags and pinned counts are byte-frozen; declined cells move from disclosed
to seats_c only here. Cell gates (unique word anchor, §F guard, keyset/intra dedup,
seat shape step 5) apply unchanged, tagged [bke881-tailinside].
docs/tailMismatchElectionBKE881_impl_2026-12-06.md.

Placement: LAST corpus-writing regen transform (#19, after bbn875-termjr-sp):
every earlier stage's historical text state is untouched by us, and our own
apply sees the identical byte-state in materialization and fresh-regen worlds,
so hunks are byte-equal both sides. Idempotent (tagged lines + presence
checks make reruns true NO-OPs); SELF-AUDITING --check --expect N.

Usage: handler_table_interiors_bfu877.py [--rom ROM] [--game-c F]
       [--registry-c F] [--symbols F] [--config F] [--report OUT.json]
        [--apply | --check --expect N [--expect-grid M] [--expect-c K]]
Exit 0 ok/applied/check-green; exit 1 refusals that violate fail-loud law or
check mismatch. Census JSON carries accepted tables, accepted grids (Mode B),
seats, seats_grid, disclosed, disclosed_grid, seats_c, disclosed_c.
"""
import argparse, csv, json, os, re, struct, sys

MIN_RUN = 8
# DUALSPAN-ROM-LAW canonical bases (banked: docs/CANONICAL_BANK_substrate,
# objdiff_fold_2026-11-13 DUAL-SPAN-ROM-LAW; load-layout facts, not decisions).
MAIN_FOFF_DELTA = 0x7FFFF400
OVL_FILE_BASE   = 0x4DC30
# Owner reservation (§F tripwire range) - a LAW GUARD, not decision logic over
# ordinary guests: any collision aborts loudly instead of seating reserved cells.
RESERVED_LO, RESERVED_HI = 0x410B48A0, 0x410B4910
TAG = "[bfu877-handlertable]"
MARK = ("/* [bfu877-handlertable] handler-table interior resume dispatch "
        "(generated; see handler_table_interiors_bfu877.py) */")
# ---- MODE B [bhj879-laddergrid] naming (tileCellMaterializeBHJ879) ----------
TAG_B = "[bhj879-laddergrid]"
MARK_B = ("/* [bhj879-laddergrid] computed-entry stub-grid interior resume "
          "dispatch (generated; see handler_table_interiors_bfu877.py MODE B) */")
GRID_STRIDES = (4, 8, 16)   # sll index-scale classes log2(S) in {2,3,4}
# ---- MODE C [bke881-tailinside] naming (tailMismatchElectionBKE881) ----------
TAG_C = "[bke881-tailinside]"
MARK_C = ("/* [bke881-tailinside] nested-inside-elected handler-table thunk "
          "resume dispatch (generated; see handler_table_interiors_bfu877.py "
          "MODE C) */")

ap = argparse.ArgumentParser()
ap.add_argument("--rom", default="Indiana Jones and the Infernal Machine (USA).z64")
ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
ap.add_argument("--registry-c", default="gen/recomp/registry_table.c")
ap.add_argument("--symbols", default="gen/recomp/symbols.csv")
ap.add_argument("--config", default="gen/recomp/config_used.toml")
ap.add_argument("--report", default=None)
ap.add_argument("--apply", action="store_true")
ap.add_argument("--check", action="store_true")
ap.add_argument("--expect", type=int, default=None)
ap.add_argument("--expect-grid", type=int, default=None)
ap.add_argument("--expect-c", dest="expect_c", type=int, default=None)
a = ap.parse_args()


def canon(v):
    return 0x40000000 | (v & 0x1FFFFFFF)


# ---- extents (cp26 loader semantics verbatim, origins included) -----------
cfg_txt = open(a.config).read()
cfg_sizes = {m.group(1): int(m.group(2), 16)
             for m in re.finditer(r'\{ name = "([^"]+)", size = (0x[0-9A-Fa-f]+) \}', cfg_txt)}
manuals = {}
for m in re.finditer(r'\[\[input\.manual_funcs\]\][^\[]*?name = "([^"]+)"'
                     r'[^\[]*?vram = (0x[0-9A-Fa-f]+)\s*\nsize = (0x[0-9A-Fa-f]+)',
                     cfg_txt, re.S):
    manuals[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
sym_rows = list(csv.DictReader(open(a.symbols)))
sym_names = {r["name"] for r in sym_rows}
ext = []
for r in sym_rows:
    v = int(r["vram"], 16); s = int(r["size"], 16) if r["size"] else 0
    n = r["name"]; org = r.get("origin", "") or ""
    if n in cfg_sizes: s = max(s, cfg_sizes[n])
    if n in manuals:   v, s = manuals[n]
    if s > 0: ext.append((canon(v), canon(v) + s, n, org))
for nm, (v, s) in manuals.items():
    if nm not in sym_names and s > 0:
        ext.append((canon(v), canon(v) + s, nm, "manual_func"))
ext.sort()

rom = open(a.rom, "rb").read()

# registry keys as they exist at THIS pipeline position (heads + every alias
# row installed by earlier stages) and the interior-marked set.
reg_txt = open(a.registry_c).read()
row_re = re.compile(r'\{\s*0x([0-9A-Fa-f]{8})u?,\s*"([^"]+)",\s*([A-Za-z0-9_]+)\s*\},')
rows = [(int(m.group(1), 16), m.group(2), m.group(3)) for m in row_re.finditer(reg_txt)]
keyset = {k for k, _n, _f in rows}
# TRUE symbol-body heads (pre-alias universe): used to classify handler-table
# slots. Registry-key membership alone must NOT mask a slot, or an installed
# seat would hide itself from this very stage on replay.
SYM_HEADS = set()
for r in sym_rows:
    SYM_HEADS.add(canon(int(r["vram"], 16)))
for nm, (v, s) in manuals.items():
    if s > 0:
        SYM_HEADS.add(canon(v))
fn_of_name = {}
for k, n, f in rows:
    fn_of_name.setdefault(f, k)
arr_m = re.search(r'const uint32_t ijim_intra_pcs\[\] = \{(.*?)\};', reg_txt, re.S)
intra_set = {int(x, 16) for x in re.findall(r'0x([0-9A-Fa-f]{8})u', arr_m.group(1))}


def foff_of(c):
    """DUALSPAN-ROM-LAW canonical->file mapping; None outside both images."""
    lo = c & 0x1FFFFFFF
    f = (0x80000000 | lo) - MAIN_FOFF_DELTA
    if 0 <= f < len(rom) and (c >> 24) == 0x40:
        return f
    f = lo + OVL_FILE_BASE
    if 0 <= f < len(rom) and (c >> 24) == 0x41:
        return f
    return None


def foff_low24(c):
    """DUALSPAN low-24 bank map (MODE B grid-word reads ONLY). The correct
    overlay read is ram-0x81000000+delta == (canon & 0xFFFFFF)+OVL_FILE_BASE;
    the Mode-A reader above stays VERBATIM for byte-compat (it was never
    exercised at overlay addresses: all accepted pointer tables live in the
    main-RAM image)."""
    lo24 = c & 0xFFFFFF
    if (c >> 24) == 0x40:
        f = (0x80000000 | lo24) - MAIN_FOFF_DELTA
    elif (c >> 24) == 0x41:
        f = lo24 + OVL_FILE_BASE
    else:
        return None
    return f if 0 <= f <= len(rom) - 4 else None


def j_target(pc, w):
    """J-instruction decode law: op==2; target = imm26<<2|(pc & 0xF0000000)."""
    return ((w & 0x03FFFFFF) << 2) | (pc & 0xF0000000)


def contained_any(pc):
    return [e for e in ext if e[0] <= pc < e[1] - 3 and e[0] != pc]


def elect(cs):
    """cp26 ed77 R1 provenance-priority + tt88 TAIL-TIE arbitration verbatim."""
    names = sorted({c[2] for c in cs if c[2]})
    if not names:
        return None, "no-candidate"
    if len(names) == 1:
        return names[0], "SOLO"
    elf_c = {c[2]: c for c in cs if c[3] == "elf_sym"}
    syn_c = [c for c in cs if c[3] != "elf_sym"]
    if len(elf_c) == 1 and all(c[3] == "manual_func" for c in syn_c):
        e = next(iter(elf_c.values()))
        nested = all(e[0] <= m[0] and m[1] <= e[1] for m in syn_c)
        tied = all(m[1] == e[1] for m in syn_c)
        if nested and tied:
            return e[2], "R1-tt88"
        if nested:
            drift = sorted({m[1] for m in syn_c if m[1] != e[1]})
            return None, ("tail-mismatch containment %s (anchor tails %s vs %s"
                          " tail %08X)" % ([c[2] for c in cs],
                                           " ".join("%08X" % t for t in drift),
                                           e[2], e[1]))
    return None, "ambiguous containment %s" % names


def elect_c(cs):
    """R3-nested-inside arbitration (MODE C [bke881-tailinside]). Where elect()
    copied tt88 TAIL-TIE verbatim and declines nested-but-not-co-terminous
    elections, this law reads the SAME candidate set as a Tier-1 provenance
    statement: if EXACTLY ONE guest-ELF symtab extent (origin elf_sym) covers
    the pc and EVERY other containing extent is strictly nested inside it, that
    ELF symbol owns the cell -- synthetic windows clipped short of its tail
    cannot contest it (disagreement by shrinkage adds no external claim). The
    co-terminal case remains elect()'s R1-tt88; this mode fires only on the
    declined class. Zero address literals; pure interval algebra."""
    elf = [c for c in cs if c[3] == "elf_sym"]
    syn = [c for c in cs if c[3] != "elf_sym"]
    if len(elf) != 1:
        return None, ("R3 needs exactly one elf_sym cover, got %d %s"
                      % (len(elf), sorted({c[2] for c in elf})))
    e = elf[0]
    if not all(e[0] <= m[0] and m[1] <= e[1] for m in syn):
        return None, "synthetic extent not nested inside %s" % e[2]
    if not syn or not any(m[1] != e[1] for m in syn):
        # solo cover or fully co-terminal: Mode A's SOLO/R1-tt88 universe
        return None, "no strict-shrinkage disagreement (Mode A territory)"
    return e[2], "R3-nested-inside over %d synthetic carrier(s) %s" % (
        len(syn), sorted(m[2] for m in syn))

# ---- consumer discovery over materialized-code extent union ----------------
# Per-window DUALSPAN file deltas on canonical low-24 (main: lo+0xC00 ;
# overlay: lo+0x4DC30) -- identical placement laws used for table reads.
merged_by_win = {0x40: [], 0x41: []}
for b, e, _n, _o in ext:
    wb = b >> 24
    if wb not in merged_by_win:
        continue
    ml = merged_by_win[wb]
    if ml and b <= ml[-1][1]:
        ml[-1][1] = max(ml[-1][1], e)
    else:
        ml.append([b, e])

game = open(a.game_c).read()

def body_region(name):
    hits = list(re.finditer(r'RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n'
                            % re.escape(name), game))
    return hits

tables = {}          # foff_base -> dict(base, run, entries[(pc,kind,body_or_note)], consumers)
grids = {}           # MODE B: foff_low24(B) -> dict(base,stride,target,targets_distinct,entries,consumers)
for wb, runs_ in sorted(merged_by_win.items()):
    for cb, ce in runs_:
        base_f = ((cb & 0xFFFFFF) + (0xC00 if wb == 0x40 else OVL_FILE_BASE))
        span_len = ce - cb
        for k in range(0, span_len - 7, 4):
            i = base_f + k                      # FILE offset of consumer lui
            gp = cb + k                         # GUEST pc of consumer lui
            if i + 11 > len(rom):
                break
            w = struct.unpack_from(">I", rom, i)[0]
            if (w >> 26) != 0x0F:               # not lui
                continue
            rt = (w >> 16) & 31; hi = w & 0xFFFF
            for kk in (1, 2):                   # ori/addiu within two words
                j = i + 4 * kk
                w2 = struct.unpack_from(">I", rom, j)[0]
                op = w2 >> 26
                if op not in (0x0C, 0x0D):      # addiu / ori
                    continue
                rs = (w2 >> 21) & 31; rd = (w2 >> 16) & 31; lo = w2 & 0xFFFF
                if rs != rt or rd != rt:
                    continue
                if op == 0x0D:
                    val = ((hi << 16) | lo) & 0xFFFFFFFF
                else:
                    sv = lo - 0x10000 if lo >= 0x8000 else lo
                    val = ((hi << 16) + sv) & 0xFFFFFFFF
                base = canon(val)
                fb = foff_of(base)
                if fb is None or fb + 3 >= len(rom):
                    continue
                ents = []
                jj = fb
                while jj + 3 < len(rom):
                    v = struct.unpack_from(">I", rom, jj)[0]
                    if v & 3:
                        break
                    c = canon(v)
                    if c in SYM_HEADS:
                        ents.append((c, "head", None)); jj += 4; continue
                    cs = contained_any(c)
                    if not cs:
                        break
                    nm_, note = elect(cs)
                    ents.append((c, "int" if nm_ else "refuse",
                                 nm_ if nm_ else note)); jj += 4
                if len(ents) >= MIN_RUN and fb not in tables:
                    tables[fb] = dict(base=base, run=len(ents), entries=ents,
                                      consumers=[gp])
                elif len(ents) >= MIN_RUN:
                    tables[fb]["consumers"].append(gp)
                # ---- MODE B: interpret base B itself as a stub-grid head ----
                gb = foff_low24(base)
                if gb is None:
                    continue
                if gb in grids:
                    if gp not in grids[gb]["consumers"]:
                        grids[gb]["consumers"].append(gp)
                    continue
                best = None
                for S in GRID_STRIDES:
                    run = []
                    pc0 = base
                    while True:
                        f2 = foff_low24(pc0)
                        if f2 is None:
                            break
                        ww = struct.unpack_from(">I", rom, f2)[0]
                        if (ww >> 26) != 0x02:      # J-type opcode encoding only
                            break
                        run.append((pc0, j_target(pc0, ww)))
                        pc0 += S
                    if len(run) >= MIN_RUN and (best is None or len(run) > len(best[1])):
                        best = (S, run)
                if best:
                    S, run = best
                    tgs = sorted({t for _p, t in run})
                    grids[gb] = dict(base=base, stride=S, target=tgs[0],
                                     targets_distinct=len(tgs), entries=run,
                                     consumers=[gp])

# ---- seat plan --------------------------------------------------------------
plan = []          # dicts pc,name,base,idx,consumer,election
disclosed = []     # refusals / drifts (non-fatal census)
seen_pc = {}       # cross-table dedup: first table claims the seat
for fb in sorted(tables):
    t = tables[fb]
    for idx, (pc, kind, nb) in enumerate(t["entries"]):
        if kind == "head":
            continue
        ev = dict(pc="%08X" % pc, table_base="%08X" % t["base"], slot_idx=idx,
                  consumer="%08X" % t["consumers"][0])
        if kind == "refuse":
            disclosed.append(dict(ev, why=nb)); continue
        if pc in seen_pc:
            disclosed.append(dict(ev, why="duplicate slot already claimed by "
                                  "table %08X" % seen_pc[pc], body=nb)); continue
        if RESERVED_LO <= pc <= RESERVED_HI:
            sys.exit("[bfu877-handlertable] FATAL reserved-cell collision: "
                     "candidate 0x%08X inside owner-reserved §F window "
                     "0x%08X..0x%08X -- STOP per owner reservation." %
                     (pc, RESERVED_LO, RESERVED_HI))
        if pc in keyset or pc in intra_set:
            disclosed.append(dict(ev, why="already seated (key/intra member)",
                                  body=nb)); continue
        rs = body_region(nb)
        if len(rs) != 1:
            disclosed.append(dict(ev, why="body regions=%d (need exactly 1)"
                                  % len(rs), body=nb)); continue
        m = rs[0]
        # fk302 body-segment law: statements belonging to a body never live
        # past the next RECOMP_FUNC token (col-0 closers vary: "}\n" vs ";}\n";
        # searching "\n}\n" overshoots tail-call-closed functions).
        e = game.find("RECOMP_FUNC ", m.end())
        if e < 0:
            e = len(game)
        seg = game[m.end():e]
        wa = "// 0x%08X:" % pc
        if seg.count(wa) != 1:
            disclosed.append(dict(ev, why="anchor-drift word-comment count=%d"
                                  % seg.count(wa), body=nb)); continue
        plan.append(dict(pc=pc, name=nb, base=t["base"], idx=idx,
                         consumer=t["consumers"][0], election=None))
        seen_pc[pc] = fb

# election note (SOLO vs R1-tt88) recomputed for the demand string
for p in plan:
    cs = contained_any(p["pc"])
    _nm_, p["election"] = elect(cs)

# ---- MODE B [bhj879-laddergrid] seat plan ----------------------------------
grid_plan = []       # dicts pc,name,base,stride,idx,target,consumer,election
disclosed_grid = []  # non-fatal census for the grid class
seen_pc_b = dict(seen_pc)   # cross-class dedup: Mode-A claims stand first
for fb in sorted(grids):
    g = grids[fb]
    if g["targets_distinct"] != 1:
        disclosed_grid.append(dict(ladder_base="%08X" % g["base"],
                                   stride=g["stride"], run=len(g["entries"]),
                                   why="multi-target ladder (%d distinct)"
                                       % g["targets_distinct"]))
        continue
    T = g["target"]
    tcs = contained_any(T)
    tnm_, tnote = elect(tcs) if tcs else (None, "shared target not contained")
    if tnm_ is None:
        disclosed_grid.append(dict(ladder_base="%08X" % g["base"],
                                   stride=g["stride"], run=len(g["entries"]),
                                   why="shared target 0x%08X unresolved: %s"
                                       % (T, tnote)))
        continue
    for idx, (pc, _tg) in enumerate(g["entries"]):
        ev = dict(pc="%08X" % pc, entry_idx=idx, ladder_base="%08X" % g["base"],
                  stride=g["stride"], run=len(g["entries"]),
                  consumers=["%08X" % c for c in g["consumers"]])
        if RESERVED_LO <= pc <= RESERVED_HI:
            sys.exit("[bfu877-handlertable] FATAL reserved-cell collision: "
                     "candidate 0x%08X inside owner-reserved \u00a7F window "
                     "0x%08X..0x%08X -- STOP per owner reservation." %
                     (pc, RESERVED_LO, RESERVED_HI))
        if pc in keyset or pc in intra_set:
            disclosed_grid.append(dict(ev, why="already seated (key/intra member)"))
            continue
        if pc in seen_pc_b:
            disclosed_grid.append(dict(ev, why="cell already claimed by table %08X"
                                       % seen_pc_b[pc]))
            continue
        cs = contained_any(pc)
        nm_, note = elect(cs) if cs else (None, "not-contained")
        if nm_ is None:
            disclosed_grid.append(dict(ev, why=str(note)))
            continue
        if nm_ != tnm_:
            disclosed_grid.append(dict(ev, why="cell owner %s != shared-target "
                                       "owner %s" % (nm_, tnm_)))
            continue
        rs = body_region(nm_)
        if len(rs) != 1:
            disclosed_grid.append(dict(ev, why="body regions=%d (need exactly 1)"
                                       % len(rs), body=nm_))
            continue
        m = rs[0]
        e = game.find("RECOMP_FUNC ", m.end())
        if e < 0:
            e = len(game)
        seg = game[m.end():e]
        wa = "// 0x%08X:" % pc
        if seg.count(wa) != 1:
            disclosed_grid.append(dict(ev, why="anchor-drift word-comment count=%d"
                                       % seg.count(wa), body=nm_))
            continue
        grid_plan.append(dict(pc=pc, name=nm_, base=g["base"], stride=g["stride"],
                              idx=idx, target=T, consumer=g["consumers"][0],
                              election=None))
        seen_pc_b[pc] = fb

for p in grid_plan:
    cs = contained_any(p["pc"])
    _nm_, p["election"] = elect(cs)

# ---- MODE C [bke881-tailinside] seat plan ----------------------------------
# Same pointer-table interior slots Mode A walked; fires exactly on elections
# elect() DECLINED as nested-but-not-co-terminous, via R3-nested-inside above.
c_plan = []          # dicts pc,name,base,idx,consumer,election
disclosed_c = []     # non-fatal census for the R3 class
seen_pc_c = dict(seen_pc_b)   # cross-class dedup: Mode-A/B claims stand first
claimed_ab = {q["pc"] for q in plan} | {q["pc"] for q in grid_plan}
for fb in sorted(tables):
    t = tables[fb]
    for idx, (pc, kind, nb) in enumerate(t["entries"]):
        if kind == "head":
            continue
        ev = dict(pc="%08X" % pc, table_base="%08X" % t["base"], slot_idx=idx,
                  consumer="%08X" % t["consumers"][0])
        cs = contained_any(pc)
        nm_, note = elect_c(cs) if cs else (None, "not-contained")
        if nm_ is None:
            continue  # outside this law's class: A/B universes already spoke
        if pc in claimed_ab:
            disclosed_c.append(dict(ev, why="cell already claimed by Mode A/B "
                                    "seat", body=nm_))
            continue
        if RESERVED_LO <= pc <= RESERVED_HI:
            sys.exit("[bfu877-handlertable] FATAL reserved-cell collision: "
                     "candidate 0x%08X inside owner-reserved §F window "
                     "0x%08X..0x%08X -- STOP per owner reservation." %
                     (pc, RESERVED_LO, RESERVED_HI))
        if pc in keyset or pc in intra_set:
            disclosed_c.append(dict(ev, why="already seated (key/intra member)",
                                    body=nm_))
            continue
        if pc in seen_pc_c:
            disclosed_c.append(dict(ev, why="duplicate slot already claimed by "
                                    "table %08X [mode-c]" % seen_pc_c[pc],
                                    body=nm_))
            continue
        rs = body_region(nm_)
        if len(rs) != 1:
            disclosed_c.append(dict(ev, why="body regions=%d (need exactly 1)"
                                    % len(rs), body=nm_)); continue
        m = rs[0]
        e = game.find("RECOMP_FUNC ", m.end())
        if e < 0:
            e = len(game)
        seg = game[m.end():e]
        wa = "// 0x%08X:" % pc
        if seg.count(wa) != 1:
            disclosed_c.append(dict(ev, why="anchor-drift word-comment count=%d"
                                    % seg.count(wa), body=nm_)); continue
        c_plan.append(dict(pc=pc, name=nm_, base=t["base"], idx=idx,
                           consumer=t["consumers"][0], election=note))
        seen_pc_c[pc] = fb

if a.check:
    # SELF-AUDITING law census: recompute every electable interior slot from
    # ROM truth INDEPENDENTLY of current seating state, then require each one
    # to carry its full seat triple (tagged dispatch line in the elected body,
    # registry alias row, ijim_intra_pcs entry) and the corpus tag count to
    # equal --expect. A partial wipe of any side turns RED.
    tag_re = re.compile(r'/\* demand: \[bfu877-handlertable\] ')
    arr_now = re.search(r'const uint32_t ijim_intra_pcs\[\] = \{(.*?)\};',
                        reg_txt, re.S).group(1)
    now_set = {int(x, 16) for x in re.findall(r'0x([0-9A-Fa-f]{8})u', arr_now)}
    law_slots = []
    seen_chk = set()
    for fb in sorted(tables):
        t = tables[fb]
        for idx, (pc, kind, nb) in enumerate(t["entries"]):
            if kind != "int" or pc in seen_chk:
                continue
            if RESERVED_LO <= pc <= RESERVED_HI:
                sys.exit("[bfu877-handlertable] FATAL reserved-cell collision: "
                         "candidate 0x%08X inside owner-reserved §F window." % pc)
            rs = body_region(nb)
            if len(rs) != 1:
                continue
            m = rs[0]
            e_chk = game.find("RECOMP_FUNC ", m.end())
            if e_chk < 0:
                e_chk = len(game)
            seg = game[m.end():e_chk]
            if seg.count("// 0x%08X:" % pc) != 1:
                continue
            seen_chk.add(pc)
            law_slots.append((pc, nb))
    n_game = len(tag_re.findall(game))
    missing = []
    foreign = []
    n_mine = 0
    for pc, nb in sorted(law_slots):
        mine = ("goto L_%08X; }   /* demand: %s" % (pc, TAG)) in game
        if mine:
            n_mine += 1
            if not re.search(r'\{\s*0x%08Xu,\s*"intra_resume_%08X",\s*%s\s*\},'
                             % (pc, pc, re.escape(nb)), reg_txt):
                missing.append((pc, nb, "registry row"))
            elif pc not in now_set:
                missing.append((pc, nb, "ijim_intra_pcs entry"))
        elif (("if (ijim_resume_target == 0x%08Xu)" % pc) in game or
              (pc in now_set and
               re.search(r'\{\s*0x%08Xu,\s*"intra_resume_%08X",' % (pc, pc),
                         reg_txt))):
            # seated by some other lane's provenance (not our tag): tolerated,
            # disclosed informationally; expect-count below then must match
            # OUR tagged total, which it does only while our seats stand.
            foreign.append((pc, nb))
        else:
            missing.append((pc, nb, "dispatch line"))
    # MODE B [bhj879-laddergrid]: recompute the grid law from ROM words
    # INDEPENDENTLY of current seating state (§F guard mirrored on this path).
    tag_re_b = re.compile(r'/\* demand: \[bhj879-laddergrid\] ')
    law_slots_b = []
    seen_chk_b = set()
    for fb in sorted(grids):
        g = grids[fb]
        if g["targets_distinct"] != 1:
            continue
        T = g["target"]
        tcs = contained_any(T)
        tnm_, _tn = elect(tcs) if tcs else (None, None)
        if tnm_ is None:
            continue
        for idx, (pc, _tg) in enumerate(g["entries"]):
            if RESERVED_LO <= pc <= RESERVED_HI:
                sys.exit("[bfu877-handlertable] FATAL reserved-cell collision: "
                         "candidate 0x%08X inside owner-reserved \u00a7F window." % pc)
            if pc in seen_chk_b:
                continue
            cs = contained_any(pc)
            nm_, _note = elect(cs) if cs else (None, None)
            if nm_ is None or nm_ != tnm_:
                continue
            rs = body_region(nm_)
            if len(rs) != 1:
                continue
            m = rs[0]
            e_chk = game.find("RECOMP_FUNC ", m.end())
            if e_chk < 0:
                e_chk = len(game)
            seg = game[m.end():e_chk]
            if seg.count("// 0x%08X:" % pc) != 1:
                continue
            seen_chk_b.add(pc)
            law_slots_b.append((pc, nm_))
    n_game_b = len(tag_re_b.findall(game))
    missing_b = []
    foreign_b = []
    n_mine_b = 0
    for pc, nb in sorted(law_slots_b):
        mine = ("goto L_%08X; }   /* demand: %s" % (pc, TAG_B)) in game
        if mine:
            n_mine_b += 1
            if not re.search(r'\{\s*0x%08Xu,\s*"intra_resume_%08X",\s*%s\s*\},'
                             % (pc, pc, re.escape(nb)), reg_txt):
                missing_b.append((pc, nb, "registry row"))
            elif pc not in now_set:
                missing_b.append((pc, nb, "ijim_intra_pcs entry"))
        elif (("if (ijim_resume_target == 0x%08Xu)" % pc) in game or
              (pc in now_set and
               re.search(r'\{\s*0x%08Xu,\s*"intra_resume_%08X",' % (pc, pc),
                         reg_txt))):
            foreign_b.append((pc, nb))
        else:
            missing_b.append((pc, nb, "dispatch line"))
    # MODE C [bke881-tailinside]: recompute the R3 class from ROM+extent truth
    # INDEPENDENTLY of current seating state (§F guard mirrored on this path).
    tag_re_c = re.compile(r'/\* demand: \[bke881-tailinside\] ')
    law_slots_c = []
    seen_chk_c = set()
    ab_universe = {q for q, _n in law_slots} | {q for q, _n in law_slots_b}
    for fb in sorted(tables):
        t = tables[fb]
        for idx, (pc, kind, nb) in enumerate(t["entries"]):
            if kind == "head":
                continue
            cs = contained_any(pc)
            nm_, _note = elect_c(cs) if cs else (None, None)
            if nm_ is None or pc in ab_universe or pc in seen_chk_c:
                continue
            if RESERVED_LO <= pc <= RESERVED_HI:
                sys.exit("[bfu877-handlertable] FATAL reserved-cell collision: "
                         "candidate 0x%08X inside owner-reserved §F window." % pc)
            rs = body_region(nm_)
            if len(rs) != 1:
                continue
            m = rs[0]
            e_chk = game.find("RECOMP_FUNC ", m.end())
            if e_chk < 0:
                e_chk = len(game)
            seg = game[m.end():e_chk]
            if seg.count("// 0x%08X:" % pc) != 1:
                continue
            seen_chk_c.add(pc)
            law_slots_c.append((pc, nm_))
    n_game_c = len(tag_re_c.findall(game))
    missing_c = []
    foreign_c = []
    n_mine_c = 0
    for pc, nb in sorted(law_slots_c):
        mine = ("goto L_%08X; }   /* demand: %s" % (pc, TAG_C)) in game
        if mine:
            n_mine_c += 1
            if not re.search(r'\{\s*0x%08Xu,\s*"intra_resume_%08X",\s*%s\s*\},'
                             % (pc, pc, re.escape(nb)), reg_txt):
                missing_c.append((pc, nb, "registry row"))
            elif pc not in now_set:
                missing_c.append((pc, nb, "ijim_intra_pcs entry"))
        elif (("if (ijim_resume_target == 0x%08Xu)" % pc) in game or
              (pc in now_set and
               re.search(r'\{\s*0x%08Xu,\s*"intra_resume_%08X",' % (pc, pc),
                         reg_txt))):
            foreign_c.append((pc, nb))
        else:
            missing_c.append((pc, nb, "dispatch line"))
    exp_ok = (a.expect is None or n_game == a.expect)
    expb_ok = (a.expect_grid is None or n_game_b == a.expect_grid)
    expc_ok = (a.expect_c is None or n_game_c == a.expect_c)
    print("[bfu877-handlertable] --check: law_seats=%d ours=%d foreign=%d "
          "tagged=%d injected=%d missing=%d disclosed=%d tables=%d expect=%s -> %s"
          % (len(law_slots), n_mine, len(foreign), n_game,
             len(law_slots) - len(missing) - len(foreign),
             len(missing), len(disclosed), len(tables),
             "-" if a.expect is None else a.expect,
             "GREEN" if exp_ok and not missing else "RED"))
    print("[bhj879-laddergrid] --check: law_seats=%d ours=%d foreign=%d "
          "tagged=%d injected=%d missing=%d disclosed=%d grids=%d expect=%s -> %s"
          % (len(law_slots_b), n_mine_b, len(foreign_b), n_game_b,
             len(law_slots_b) - len(missing_b) - len(foreign_b),
             len(missing_b), len(disclosed_grid), len(grids),
             "-" if a.expect_grid is None else a.expect_grid,
             "GREEN" if expb_ok and not missing_b else "RED"))
    print("[bke881-tailinside] --check: law_seats=%d ours=%d foreign=%d "
          "tagged=%d injected=%d missing=%d disclosed=%d expect=%s -> %s"
          % (len(law_slots_c), n_mine_c, len(foreign_c), n_game_c,
             len(law_slots_c) - len(missing_c) - len(foreign_c),
             len(missing_c), len(disclosed_c),
             "-" if a.expect_c is None else a.expect_c,
             "GREEN" if expc_ok and not missing_c else "RED"))
    for pc, nb, what in missing[:60]:
        print("  MISSING 0x%08X %s %s" % (pc, nb, what))
    for pc, nb, what in missing_b[:60]:
        print("  MISSING 0x%08X %s %s [%s]" % (pc, nb, what, TAG_B))
    for pc, nb, what in missing_c[:60]:
        print("  MISSING 0x%08X %s %s [%s]" % (pc, nb, what, TAG_C))
    sys.exit(0 if exp_ok and expb_ok and expc_ok
             and not missing and not missing_b and not missing_c else 1)

def grids_report():
    return {"%08X" % grids[fb]["base"]:
            dict(stride=grids[fb]["stride"], run=len(grids[fb]["entries"]),
                 common_target="%08X" % grids[fb]["target"],
                 consumers=["%08X" % c for c in grids[fb]["consumers"]])
            for fb in grids}


if not plan and not grid_plan and not c_plan and not a.apply:
    print("[bfu877-handlertable] no seats planned (law found nothing new)")
    if a.report:
        json.dump(dict(tables={ "%08X" % tables[f]["base"]: dict(run=tables[f]["run"])
                                for f in tables}, seats=[], disclosed=disclosed,
                       grids=grids_report(), seats_grid=[],
                       disclosed_grid=disclosed_grid, seats_c=[],
                       disclosed_c=disclosed_c),
                  open(a.report, "w"), indent=1)
    sys.exit(0)

if not a.apply:
    print("[bfu877-handlertable] would seat %d cells (%d Mode A + %d Mode B + "
          "%d Mode C); use --apply" % (len(plan) + len(grid_plan) + len(c_plan),
                                       len(plan), len(grid_plan), len(c_plan)))
    sys.exit(0)

# ---- apply ------------------------------------------------------------------
def demand_str(p):
    return ("demand: %s ROM-content handler-table interior seat: consumer "
            "lui+ori@0x%08X materializes table base canon=0x%08X from ELF words "
            "(DUALSPAN laws); slot idx=%d -> this word, entered by the jr-$reg "
            "handler dispatch class; containment election %s over extent %s "
            "(single-region body, unique word-anchor measured live)"
             % (TAG, p["consumer"], p["base"], p["idx"], p["election"], p["name"]))


def demand_str_b(p):
    return ("demand: %s computed-entry stub-grid interior seat: consumer "
            "lui+ori@0x%08X materializes ladder base canon=0x%08X from ROM words "
            "(DUALSPAN low-24 laws); stride=%dB sll/addu/jr-via-reg entry class; "
            "entry idx=%d of maximal J-back run onto shared target 0x%08X inside "
            "the same elected body; containment election %s over extent %s "
            "(single-region body, unique word-anchor measured live)"
            % (TAG_B, p["consumer"], p["base"], p["stride"], p["idx"],
               p["target"], p["election"], p["name"]))


def demand_str_c(p):
    return ("demand: %s nested-inside-elected handler-table interior seat: "
            "consumer lui+ori@0x%08X materializes table base canon=0x%08X from "
            "ELF words (DUALSPAN laws); slot idx=%d -> this thunk word, entered "
            "by the jr-$reg handler dispatch class; R3-nested-inside election: "
            "%s; all synthetic carriers strictly inside the unique elf_sym owner "
            "extent %s (Tier-1 symtab provenance; tt88 TAIL-TIE decline was "
            "over-conservative for strict-shrinkage windows), single-region "
            "body, unique word-anchor measured live"
            % (TAG_C, p["consumer"], p["base"], p["idx"], p["election"],
               p["name"]))


newgame = game
by_body = {}
for p in plan:
    by_body.setdefault(p["name"], []).append(p["pc"])
applied = []
for name in sorted(by_body):
    m = re.search(r'RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n'
                  % re.escape(name), newgame)
    assert m, name
    # fk302 segment law (see planner): col-0 closers vary ("}" vs ";}"); the
    # next RECOMP_FUNC token is the only safe upper bound. Insertions stay
    # strictly inside this body; text past `end` is spliced back untouched.
    end = newgame.find("RECOMP_FUNC ", m.end())
    if end < 0:
        end = len(newgame)
    body = newgame[m.end():end]
    label_actions = {}
    for pc in sorted(by_body[name]):
        lab = "L_%08X" % pc
        wa = "// 0x%08X:" % pc
        lines = body.splitlines(keepends=True)
        idxs = [i for i, l in enumerate(lines) if wa in l]
        assert len(idxs) == 1, (name, pc, len(idxs))
        if re.search(r"(?m)^%s:\s*$" % lab, body):
            label_actions[pc] = "reused-existing-label"
        else:
            lines.insert(idxs[0], "%s:\n" % lab)
            body = "".join(lines)
            label_actions[pc] = "inserted-label"
    blines = body.splitlines(keepends=True)
    last_if = -1
    for i, l in enumerate(blines):
        if l.startswith("    if (ijim_resume_target == "):
            last_if = i
    disp = []
    if last_if < 0:
        # no chain yet: create MARK block after leading local declarations
        # (cp26 law: skip blanks + non-comment non-label lines so the dispatch
        # lands AFTER hi/lo/c1cs zero-init, BEFORE the first statement).
        k = 0
        while k < len(blines):
            s_ = blines[k].strip()
            if s_ == "" or (s_ and not s_.startswith("//") and not s_.endswith(":")):
                k += 1
            else:
                break
        disp.append("    %s\n" % MARK)
        insert_at_line = k
    else:
        insert_at_line = last_if + 1
    for pc in sorted(by_body[name]):
        p = next(q for q in plan if q["pc"] == pc)
        disp.append("    extern uint32_t ijim_resume_target;\n"
                    "    if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u;"
                    " goto L_%08X; }   /* %s */\n" % (pc, pc, demand_str(p)))
    blines[insert_at_line:insert_at_line] = disp
    body_final = "".join(blines)
    newgame = newgame[:m.end()] + body_final + newgame[end:]
    for pc in sorted(by_body[name]):
        applied.append(dict(pc="%08X" % pc, body=name, label=label_actions[pc]))

# MODE B [bhj879-laddergrid] seating APPENDS AFTER Mode-A output so the final
# bytes are identical whether both classes land in one fresh-regen pass or the
# grid class lands later on an already-materialized corpus (chain anchor =
# LAST resume-target if-line present at write time, which includes Mode-A's).
applied_b = []
by_body_b = {}
for p in grid_plan:
    by_body_b.setdefault(p["name"], []).append(p["pc"])
for name in sorted(by_body_b):
    m = re.search(r'RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n'
                  % re.escape(name), newgame)
    assert m, name
    end = newgame.find("RECOMP_FUNC ", m.end())
    if end < 0:
        end = len(newgame)
    body = newgame[m.end():end]
    label_actions_b = {}
    for pc in sorted(by_body_b[name]):
        lab = "L_%08X" % pc
        wa = "// 0x%08X:" % pc
        lines_ = body.splitlines(keepends=True)
        idxs = [i for i, l in enumerate(lines_) if wa in l]
        assert len(idxs) == 1, (name, pc, len(idxs))
        if re.search(r"(?m)^%s:\s*$" % lab, body):
            label_actions_b[pc] = "reused-existing-label"
        else:
            lines_.insert(idxs[0], "%s:\n" % lab)
            body = "".join(lines_)
            label_actions_b[pc] = "inserted-label"
    blines = body.splitlines(keepends=True)
    last_if = -1
    for i, l in enumerate(blines):
        if l.startswith("    if (ijim_resume_target == "):
            last_if = i
    disp = []
    if last_if < 0:
        k = 0
        while k < len(blines):
            s_ = blines[k].strip()
            if s_ == "" or (s_ and not s_.startswith("//") and not s_.endswith(":")):
                k += 1
            else:
                break
        disp.append("    %s\n" % MARK_B)
        insert_at_line = k
    else:
        insert_at_line = last_if + 1
    for pc in sorted(by_body_b[name]):
        p = next(q for q in grid_plan if q["pc"] == pc)
        disp.append("    extern uint32_t ijim_resume_target;\n"
                    "    if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u;"
                    " goto L_%08X; }   /* %s */\n" % (pc, pc, demand_str_b(p)))
    blines[insert_at_line:insert_at_line] = disp
    newgame = newgame[:m.end()] + "".join(blines) + newgame[end:]
    for pc in sorted(by_body_b[name]):
        applied_b.append(dict(pc="%08X" % pc, body=name, label=label_actions_b[pc]))

# MODE C [bke881-tailinside] seating APPENDS AFTER Mode-B output (same chain
# anchor law: LAST resume-target if-line present at write time).
applied_c = []
by_body_c = {}
for p in c_plan:
    by_body_c.setdefault(p["name"], []).append(p["pc"])
for name in sorted(by_body_c):
    m = re.search(r'RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n'
                  % re.escape(name), newgame)
    assert m, name
    end = newgame.find("RECOMP_FUNC ", m.end())
    if end < 0:
        end = len(newgame)
    body = newgame[m.end():end]
    label_actions_c = {}
    for pc in sorted(by_body_c[name]):
        lab = "L_%08X" % pc
        wa = "// 0x%08X:" % pc
        lines_ = body.splitlines(keepends=True)
        idxs = [i for i, l in enumerate(lines_) if wa in l]
        assert len(idxs) == 1, (name, pc, len(idxs))
        if re.search(r"(?m)^%s:\s*$" % lab, body):
            label_actions_c[pc] = "reused-existing-label"
        else:
            lines_.insert(idxs[0], "%s:\n" % lab)
            body = "".join(lines_)
            label_actions_c[pc] = "inserted-label"
    blines = body.splitlines(keepends=True)
    last_if = -1
    for i, l in enumerate(blines):
        if l.startswith("    if (ijim_resume_target == "):
            last_if = i
    disp = []
    if last_if < 0:
        k = 0
        while k < len(blines):
            s_ = blines[k].strip()
            if s_ == "" or (s_ and not s_.startswith("//") and not s_.endswith(":")):
                k += 1
            else:
                break
        disp.append("    %s\n" % MARK_C)
        insert_at_line = k
    else:
        insert_at_line = last_if + 1
    for pc in sorted(by_body_c[name]):
        p = next(q for q in c_plan if q["pc"] == pc)
        disp.append("    extern uint32_t ijim_resume_target;\n"
                    "    if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u;"
                    " goto L_%08X; }   /* %s */\n" % (pc, pc, demand_str_c(p)))
    blines[insert_at_line:insert_at_line] = disp
    newgame = newgame[:m.end()] + "".join(blines) + newgame[end:]
    for pc in sorted(by_body_c[name]):
        applied_c.append(dict(pc="%08X" % pc, body=name, label=label_actions_c[pc]))

open(a.game_c, "w").write(newgame)

# registry rows appended after the LAST existing bodies-array row (robust
# across pipeline positions: pre-cp26 text has the "};" seam, post-cp26 text
# does not -- the final-row anchor is identical in both worlds) and intra_pcs
# ascending insert.
reg = open(a.registry_c).read()
row_pos = None
for mm in re.finditer(r'(?m)^    \{ 0x[0-9A-Fa-f]{8}u?,\s*"[^"]+",\s*[A-Za-z0-9_]+\s*\},\n', reg):
    row_pos = mm.end()
assert row_pos is not None, "no bodies-array rows found"
close = row_pos
rows_txt = "".join("    { 0x%08Xu, \"intra_resume_%08X\", %s },\n"
                   % (p["pc"], p["pc"], p["name"])
                   for p in sorted(plan, key=lambda x: x["pc"])) + \
           "".join("    { 0x%08Xu, \"intra_resume_%08X\", %s },\n"
                   % (p["pc"], p["pc"], p["name"])
                   for p in sorted(grid_plan, key=lambda x: x["pc"])) + \
           "".join("    { 0x%08Xu, \"intra_resume_%08X\", %s },\n"
                   % (p["pc"], p["pc"], p["name"])
                   for p in sorted(c_plan, key=lambda x: x["pc"]))
assert '"intra_resume_' in reg[:close]  # cp26 seam exists post-transform-#6
reg = reg[:close] + rows_txt + reg[close:]

am = re.search(r'(const uint32_t ijim_intra_pcs\[\] = \{)(.*?)(\};)', reg, re.S)
head_s, arrbody, tail_s = am.span(1), am.span(2), am.span(3)
entries = [(int(x[:-1], 16), x) for x in re.findall(r"(0x[0-9A-Fa-f]{8}u)", reg[arrbody[0]:arrbody[1]])]
vals = [v for v, _t in entries]
newtxt = reg[:head_s[1]]
for pc in sorted([q["pc"] for q in plan] + [q["pc"] for q in grid_plan]
                 + [q["pc"] for q in c_plan]):
    pos = next((k for k, v in enumerate(vals) if v > pc), len(vals))
    vals.insert(pos, pc)
line_by_val = dict(entries)
arr_new = ""
seen = set()
for v in vals:
    tok = line_by_val.get(v, "0x%08Xu" % v)
    arr_new += "    %s,\n" % tok
newtxt = newtxt + "\n" + arr_new + reg[tail_s[0]:]
open(a.registry_c, "w").write(newtxt)

if a.report:
    rep = dict(min_run=MIN_RUN,
               tables={"%08X" % tables[f]["base"]:
                       dict(run=tables[f]["run"], consumers=["%08X" % c for c in tables[f]["consumers"]])
                       for f in tables},
               seats=applied, disclosed=disclosed)
    if grids or applied_b or disclosed_grid:
        rep["grids"] = grids_report()
        rep["seats_grid"] = applied_b
        rep["disclosed_grid"] = disclosed_grid
    if c_plan or applied_c or disclosed_c:
        rep["seats_c"] = applied_c
        rep["disclosed_c"] = disclosed_c
    else:
        rep["seats_c"] = []
        rep["disclosed_c"] = []
    json.dump(rep, open(a.report, "w"), indent=1)
print("[bfu877-handlertable] applied seats=%d into bodies=%d; disclosed=%d; "
      "accepted_tables=%d | [bhj879-laddergrid] seats=%d disclosed=%d "
      "accepted_grids=%d | [bke881-tailinside] seats=%d disclosed=%d"
      % (len(applied), len(by_body), len(disclosed),
         len(tables), len(applied_b), len(disclosed_grid),
         len(grids), len(applied_c), len(disclosed_c)))
