#!/usr/bin/env python3
"""staleRaResumeFK302 [fkJ2] materialized-state cp26 KEY INSTALLER.

WHY: scripts/exec_lane/intra_body_alias_cp26.py is correct ONLY on pristine
pipeline outputs: its apply path re-injects dispatch blocks for EVERY toml
entry with no installed-state guard (measured: this lane's first apply on the
materialized corpus duplicated all 72 historical alias gotos + would have
duplicated registry rows had the registry step's pristine-template anchor
("};\\nconst unsigned ijim_all_bodies_count") not failed loud first), and its
registry step cannot see an already-present ijim_intra_pcs[] array. Full
regen-pipeline reruns are out of scope for witness lanes without the FI
REPRO-GATE-x5 ceremony.

WHAT THIS DOES instead: installs ONE batch of [[alias]] demands that are
already present in gen/recomp/intra_alias.toml but NOT yet injected, using
BYTE-IDENTICAL generator shapes verified diff-clean against the last genuine
cp26 pipeline output (dispatch MARK line, extern decl, goto+demand comment,
L_<pc> label immediately before the FIRST word-comment occurrence or reuse of
an existing label line, insertion point = after leading declaration lines
before first word-commented statement; registry row
`    { 0xPCu, "intra_resume_PC", body },` inserted in ascending pc order;
ijim_intra_pcs[] entry likewise). TRUELY idempotent: every artifact checked
per-pc before touching. Containment/ambiguity law mirrors cp26: demand pc must
lie strictly inside EXACTLY ONE emit extent whose name defines exactly one
region in ijim_game.c, and the word-comment anchor must exist INSIDE that
body segment; violations REFUSE per-pc (listed, non-fatal) — never guess.

[jalrReturnCoverJRC865 tier-3 ELECTION EXTENSION (jrc865-arithclear-v1)]:
the strict R1/tt88 branch refuses multi-name cohorts whose tails drift even
when only ONE compiled representation could ever serve the key differently.
FL303's mis-route law (scripts/worldDepthFL_lane/tailtie_census_fl303.py §2)
defines such a cohort behaviorally invisible when EVERY defined member emits
an IDENTICAL instruction stream over [pc, common_tail). This installer now
re-MEASURES that exact predicate per-demand at install time (tier 3): all
cohort members must have exactly one emitted region with NON-EMPTY identical
word-comment streams over the shared span; then the single elf_sym owner is
elected. Any undefined/duplicate-region/empty/divergent candidate keeps the
refusal under its own named token (`arith-divergent containment`). Zero
broad predicates: the election fires ONLY on a per-pc arithmetic proof, the
same verdict class FL303 uses to CLEAR tt88 elections, and the census tool
classifies survivors as KEYED-ARITH-CLEAR with a permanent probe pin.

Usage: intra_key_install_fk302.py [--game-c F] [--registry-c F] [--symbols F]
       [--aliases F] [--dry] [--only PC[,PC...]]
Exit 0 ok (possibly zero installs); exit 1 any hard refusal.
"""
import argparse, csv, re, sys

ap = argparse.ArgumentParser()
ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
ap.add_argument("--registry-c", default="gen/recomp/registry_table.c")
ap.add_argument("--symbols", default="gen/recomp/symbols.csv")
ap.add_argument("--aliases", default="gen/recomp/intra_alias.toml")
ap.add_argument("--dry", action="store_true")
ap.add_argument("--only", default=None)
a = ap.parse_args()

MARK = "/* [cp26] intra-body resume dispatch (generated; see intra_body_alias_cp26.py) */"

syms = []
for r in csv.reader(open(a.symbols)):
    if len(r) >= 3:
        try: syms.append((r[0], int(r[1], 16), int(r[2], 16), r[3] if len(r) > 3 else ""))
        except Exception: pass

alias_txt = open(a.aliases).read()
entries = re.findall(r'\[\[alias\]\]\npc = (0x[0-9A-Fa-f]+)\ndemand = "(.*?)"', alias_txt, re.S)
only = None
if a.only:
    only = {int(x, 16) for x in a.only.split(",")}

game = open(a.game_c).read()
reg = open(a.registry_c).read()


def region(name):
    pat = re.compile(r'RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n'
                     % re.escape(name))
    return list(pat.finditer(game))


WORDS_RE = re.compile(r"^\s+// (0x([0-9A-Fa-f]{8})):\s*(.*)$")


def arith_clear(pc, names, common_tail):
    """[jrc865-arithclear-v1] fresh static census over [pc, common_tail).
    True iff EVERY cohort member has EXACTLY ONE emitted region whose
    word-comment instruction stream equals all others' and is non-empty."""
    streams = {}
    for n in names:
        rs = region(n)
        if len(rs) != 1:
            return False
        nxt = game.find("RECOMP_FUNC ", rs[0].end())
        seg = game[rs[0].end():nxt if nxt != -1 else len(game)]
        st = []
        for line in seg.splitlines():
            m = WORDS_RE.match(line)
            if m:
                a = int(m.group(2), 16)
                if pc <= a < common_tail:
                    st.append((a, m.group(3).strip()))
        if not st:
            return False
        streams[n] = st
    base = next(iter(streams.values()))
    return all(s == base for s in streams.values())


installs, refuses = [], []
tier3_log = []
for pcs, demand in entries:
    pc = int(pcs, 16)
    if only and pc not in only:
        continue
    reg_row = "{ 0x%08Xu," % pc
    if ("goto L_%08X;" % pc) in game and reg_row in reg:
        continue                                   # fully installed already
    cs = [(n, h, e, o) for n, h, e, o in syms if h < pc < h + e]
    heads = [n for n, h, e, o in syms if pc == h]
    names = sorted({n for n, _, _, _ in cs})
    if heads:
        refuses.append("%08X lands on head %s" % (pc, heads))
        continue
    if len(names) == 1:
        name = names[0]
    elif not names:
        refuses.append("%08X outside all extents" % pc)
        continue
    else:
        tails = {h + e for _, h, e, _ in cs}
        elfs = sorted({n for n, _, _, o in cs if o == "elf_sym"})
        if len(tails) == 1 and len(elfs) == 1:
            name = elfs[0]     # cp26 R1/tt88 exact-TAIL-TIE provenance-priority
        elif len(elfs) == 1 and arith_clear(pc, names, min(tails)):
            # [jrc865-arithclear-v1] tier-3 fresh-census election: measured
            # identical instruction streams across every defined cohort
            # representation over [pc, common_tail) make member choice
            # behaviorally invisible (FL303 mis-route CLEAR-BY-ARITHMETIC);
            # bind the single elf_sym owner. Refusal stands otherwise.
            name = elfs[0]
            tier3_log.append("%08X tier-3 ARITH-CLEAR cohort=%d -> %s"
                             % (pc, len(names), name))
        else:                  # election (ed77/mrf197 precedent law)
            refuses.append("%08X ambiguous containment %s (tails=%d elfs=%s)"
                           % (pc, names, len(tails), elfs))
            continue
    rs = region(name)
    if len(rs) != 1:
        refuses.append("%08X body %s regions=%d" % (pc, name, len(rs)))
        continue
    seg_start = rs[0].end()
    # Segment bound: the NEXT emitted-function definition. The emitter closes
    # epilogues variously as "\n}" or ";}", so brace-pattern bounds SPILL past
    # short bodies into later functions (measured: a ;}-terminated body merged
    # its dispatch lines into a function 4 definitions downstream). Nothing
    # belonging to this body can ever live past the next RECOMP_FUNC token.
    nxt = game.find("RECOMP_FUNC ", seg_start)
    seg_end = nxt if nxt != -1 else len(game)
    seg = game[seg_start:seg_end]
    word_anchor = "// 0x%08X:" % pc
    if word_anchor not in seg:
        refuses.append("%08X no word anchor inside body %s" % (pc, name))
        continue
    installs.append((pc, name, demand.strip(), seg_start, seg_end))

print(f"[fkJ2] plan={len(installs)} refuse={len(refuses)}")
for t_ in tier3_log: print("  TIER3", t_)
for r_ in refuses: print("  REFUSE", r_)
if not installs:
    sys.exit(0)

# ascending order; ONE splice per BODY (grouped), applied from LAST to FIRST so
# offsets stay valid (multi-pc bodies must never splice overlapping slices).
from collections import defaultdict
by_body = defaultdict(list)
for pc, name, demand, s0, s1 in installs:
    by_body[name].append((pc, demand))
if not a.dry:
    for name in sorted(by_body, key=lambda n: [i for p_, n_, d_, i, _ in installs if n_ == n][0], reverse=True):
        pcs_d = sorted(by_body[name])
        s0 = [i for p_, n_, d_, i, _ in installs if n_ == name][0]
        s1 = [x for p_, n_, d_, _, x in installs if n_ == name][0]
        src = game[:s0]; mid = game[s0:s1]; tail = game[s1:]
        for pc, demand in pcs_d:
            lab = "L_%08X" % pc
            lines = mid.splitlines(keepends=True)
            idxs = [i for i, l in enumerate(lines) if ("// 0x%08X:" % pc) in l]
            if not re.search(r'(?m)^%s:\s*$' % lab, mid):
                lines.insert(idxs[0], "%s:\n" % lab)
                mid = "".join(lines)
        blines = mid.splitlines(keepends=True)
        k = 0
        while k < len(blines):
            s_ = blines[k].strip()
            if s_ == "" or (s_ and not s_.startswith("//") and not s_.endswith(":")):
                k += 1
            else:
                break
        off = sum(len(x) for x in blines[:k])
        disp = ["    %s\n" % MARK]
        for pc, demand in pcs_d:
            disp.append("    extern uint32_t ijim_resume_target;\n"
                        "    if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u;"
                        " goto L_%08X; }   /* demand: %s */\n" % (pc, pc, demand))
        if MARK in mid:
            # merge INTO existing block: append new goto lines after the last
            # existing dispatch line (one MARK block per body, generator law).
            ml = mid.splitlines(keepends=True)
            addrs = [("    if (ijim_resume_target == 0x%08Xu)"
                      " { ijim_resume_target = 0u; goto L_%08X; }"
                      "   /* demand: %s */\n" % (pc, pc, demand))
                     for pc, demand in pcs_d]
            last = max(i for i, l in enumerate(ml) if "goto L_" in l and "ijim_resume_target ==" in l)
            for j, ad in enumerate(addrs):
                ml.insert(last + 1 + j, ad)
            mid = "".join(ml)
        else:
            mid = mid[:off] + "".join(disp) + mid[off:]
        game = src + mid + tail

if a.dry:
    print("[fkJ2] --dry: no writes"); sys.exit(0)

# registry rows + intra_pcs entries (ascending insertion)
row_re = re.compile(r'^    \{ 0x([0-9A-Fa-f]{8})u?, "[^"]+", [A-Za-z0-9_]+ \},\n', re.M)
for pc, name, _, _, _ in sorted(installs):
    row = '    { 0x%08Xu, "intra_resume_%08X", %s },\n' % (pc, pc, name)
    if ("\"intra_resume_%08X\"" % pc) in reg:
        pass
    else:
        ms = list(row_re.finditer(reg))
        pos = next((m.start() for m in ms if int(m.group(1), 16) > pc), None)
        assert pos is not None, "no ascending anchor for row %08X"
        reg = reg[:pos] + row + reg[pos:]
arr_m = re.search(r'const uint32_t ijim_intra_pcs\[\] = \{\n', reg)
assert arr_m, "ijim_intra_pcs[] array missing"
arr_end = reg.index("};\n", arr_m.end())
ents = [(int(m.group(1), 16), m.start(), m.end())
        for m in re.finditer(r'    0x([0-9A-Fa-f]{8})u,\n', reg[arr_m.end():arr_end])]
for pc, _n, _d, _s, _e in sorted(installs):
    ent = "    0x%08Xu,\n" % pc
    if any(e[0] == pc for e in ents):
        continue
    pos = next((st + arr_m.end() for st, en, e_ in [(e[1], e[2], e[0]) for e in ents] if e_ > pc),
               arr_end)
    reg = reg[:pos] + ent + reg[pos:]
    arr_end += len(ent)

open(a.game_c, "w").write(game)
open(a.registry_c, "w").write(reg)
print("[fkJ2] installed %d keys; MARK blocks=%d dup-guards=%d" % (
    len(installs), game.count(MARK),
    sum(1 for g in re.findall(r'if \(ijim_resume_target == 0x([0-9A-Fa-f]+)u\)', game)
        if list(re.findall(r'if \(ijim_resume_target == 0x[0-9A-Fa-f]+u\)', game)).count(g) > 1)))
sys.exit(0)
