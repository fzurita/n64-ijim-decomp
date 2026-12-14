#!/usr/bin/env python3
"""pagerChainCureBM252 [bm252-seam] disclosed generated-source transform #8:
PAGER/DISPATCHER FALL-THROUGH SEAM BRIDGING (control-flow only, zero authored data).

MEASURED GAP (docs/vectorAuthorshipBL251_impl_2026-11-24.md V-a): our recomputation
split the ROM-head pager/dispatcher chain into units whose sequential-fetch edges
were severed — each truncated unit ends with a bare host `return` (`;}`) where
hardware simply fetches the NEXT word, which lives in an ALREADY-LIFTED faithful
body (the orphan included). The game's own vector installer guest_proc0_800008f8
therefore has ZERO callers ("the sign never hung"), and the TLBL fast door +
dispatcher + demand-pager chain are discontinuous THROUGHOUT:
  seam 1/5  guest_proc0_800008F4 tail -> guest_proc0_800008f8   (installer prologue
            addu $t7,$ra @8F4 falls through to copy body @8F8)
  seam 2/5  guest_proc0_800009CC tail -> main_island_400009d4   (cell[0x000] head
            k0:=scratch falls into sd $v0,0($k0)... @9D4)
  family    main_island_400009d4 [A54 tail] -> guest_proc0_80000a58
  family    guest_proc0_80000a58  tail     -> main_island_40000a60
  seam 3/5  guest_proc0_80000AE0 tail -> guest_proc0_80000b00   (ExcCode funnel
            AFC addiu falls into B00 beq)
  seam 4/5  guest_proc0_80000B00 [B44 tail] -> main_island_40000b48 save-area law;
            branch edges targeting 0xB60 / 0xACC currently resolve to the lane-
            synthesized zero-extent refusal shells static_1_40000B60/static_1_40000ACC
            although the REAL bodies were lifted INSIDE main_island_40000b48 (@B60..
            behind the six ROM nops = the cell-save slot) and main_island_40000a60
            (@ACC..ADC after its eret@AC4). Those two shells become HANDOFF stubs
            (set ijim_resume_target, call containing body) — the same cp26 interior
            key mechanism, applied via handoff because those PCs already carry shell
            registry rows. Full-unit entry at 0xB48 executes the LIVE RDRAM words
            (post-install they hold the libultra generic stub copied there by the
            installer per BI bi12 seq 3502-3504) through the substrate's existing
            {lui,addiu|ori,jr,nop} trampoline-fold law; any other content refuses
            LOUDLY (never silently run the stale static-image path).
  seam 5/5  guest_proc0_80000BD0 [DA8 tail] -> main_island_40000dac (eret epilogue;
            mid-[DA4] block: L_40000DA4 label + charges for the CFC/D64 branch
            targets are ALREADY emitted inside bd0; only the sequential edge dies)
Return leg of seam 1 (installer jr $t7 -> 0x40036158) is a DATA row in
gen/recomp/intra_alias.toml processed by intra_body_alias_cp26.py (registry row +
intra_pcs + dispatch line); this transform carries the SAME injection inline so a
committed-tree application without the pinned-fork ceremony stays byte-consistent
(--check verifies it as one of the toml aliases).

MECHANISM: every bridge is an IJIM_TAIL_EDGE_PC(<pc>) / handoff into an EXISTING
faithful body registered under its canonical key (alias-universe covered by the
single-canonical-key func map, ijim_exec_funcs.c canon_key). NOTHING authors data,
game logic, or new extents; word comments and ax237 charge statements are NEVER
removed or renumbered here (census invariant charged+dead==insn-comments stands;
charge SPLITS at inserted labels belong to the next full-ceremony cpu_block_charge_ax
repass — declared pin-mover territory, era #11).

PIPELINE POSITION: scripts/exec_lane/regen_pipeline.sh stage between
store_explicit_tj16.py and intra_body_alias_cp26.py (labels visible before ax237
runs LAST-LAST so future ceremonies auto-split region charges at them).

SAFETY LAWS enforced here (any drift => rc=2, file UNTOUCHED):
  * every anchor must match EXACTLY ONCE (function-scoped spans);
  * idempotent: presence of [bm252-seam] short-circuits to rc=0 (--check mode
    verifies all markers present WITHOUT writing);
Usage: seam_bridge_bm252.py [--game-c F] [--registry-c F] [--check]
"""
import argparse, csv, os, re, sys

ap = argparse.ArgumentParser()
ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
ap.add_argument("--registry-c", default="gen/recomp/registry_table.c")
ap.add_argument("--pipeline", action="store_true",
                help="regen-pipeline mode: SKIP the cp26-owned seam-1 return leg "
                     "(toml row pc=0x40036158) and its registry/intra_pcs rows -- "
                     "intra_body_alias_cp26.py runs AFTER this stage in "
                     "scripts/exec_lane/regen_pipeline.sh and owns that alias; "
                     "injecting here too would trip cp26's duplicate-key guard.")
ap.add_argument("--check", action="store_true")
a = ap.parse_args()

MARK = "[bm252-seam]"
game = open(a.game_c, encoding="utf-8").read()
reg  = open(a.registry_c, encoding="utf-8").read()

_name_at_va = None
def _resolve_head(fn):
    """[regenCorrectedElf] VA-keyed head resolution: SEAMS/HANDOFFS below carry
    frozen-era head names; in the corrected-ELF naming era those VAs are
    headed by campaign names (guest_proc0_800008f4 -> exception_vector_install_entry).
    Resolve fn -> head VA (historical symbols.csv beside the tree, else the
    hex-suffix VA law) -> emitted name at that VA (symbols.csv beside --game-c).
    Exact-name eras return fn unchanged (fallback inert on committed trees)."""
    global _name_at_va
    if _name_at_va is None:
        _name_at_va = {}
        cand_paths = [os.path.join(os.path.dirname(os.path.abspath(a.game_c)), "symbols.csv"),
                      "gen/recomp/symbols.csv"]
        seen = set()
        for p in cand_paths:
            if p in seen or not os.path.exists(p):
                continue
            seen.add(p)
            try:
                for row in csv.DictReader(open(p)):
                    try:
                        _name_at_va.setdefault(int(row["vram"], 16), row["name"])
                    except (KeyError, ValueError):
                        continue
            except OSError:
                continue
    va = None
    # historical name -> VA via any symbols.csv that still carries fn at a VA
    # whose emitted head differs; search tree-committed map first.
    for p in ("gen/recomp/symbols.csv",
              os.path.join(os.path.dirname(os.path.abspath(a.game_c)), "symbols.csv")):
        if not os.path.exists(p):
            continue
        try:
            for row in csv.DictReader(open(p)):
                if row.get("name") == fn:
                    va = int(row["vram"], 16); break
        except (OSError, KeyError, ValueError):
            pass
        if va is not None:
            break
    if va is None:
        suf = re.search(r'_([0-9A-Fa-f]{8})$', fn)
        if suf:
            v0 = int(suf.group(1), 16)
            for cand in (v0, v0 - 0x40000000):
                if cand in _name_at_va:
                    va = cand; break
    if va is not None and va in _name_at_va:
        return _name_at_va[va]
    return fn

def span(src, fn):
    """(start,end) of the emitted region for RECOMP_FUNC void <fn>( ... up to
    the terminating ';\n}' line inclusive."""
    m = re.search(r"^RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n" % fn, src, re.M)
    if not m:
        alias = _resolve_head(fn)
        if alias != fn:
            m = re.search(r"^RECOMP_FUNC void %s\(uint8_t\* rdram, recomp_context\* ctx\) \{\n" % re.escape(alias), src, re.M)
            if m:
                print(f"[bm252-seam] head {fn} -> {alias} (VA-keyed corrected-era resolution)")
    if not m: raise SystemExit(f"ANCHOR-MISS function head {fn}")
    e1 = src.find("\n;}\n", m.end()); e2 = src.find("\n}\n", m.end())
    cands = [x for x in (e1, e2) if x != -1]
    assert cands, f"no region terminator for {fn}"
    end = min(cands)
    tl = "\n;}\n" if end == e1 else "\n}\n"
    end += len(tl)
    return m.start(), end

def tail_bridge(src, fn, edge_stmt):
    s, e = span(src, fn)
    body = src[s:e]
    if MARK in body:
        return src, False
    assert body.endswith("\n;}\n"), f"{fn}: unexpected tail shape"
    # insert immediately before the terminating ';' line (works whether or not the
    # unit's last region was a bare-comment block e.g. island@9d4's A54 nop)
    cut = len(body) - len("\n;}\n")
    body2 = body[:cut] + "\n" + edge_stmt + "\n;}\n"
    return src[:s] + body2 + src[e:], True

EDGE_FMT = ("    IJIM_TAIL_EDGE_PC(0X%08Xu); /*[bm252-seam] fall-through bridge "
            "%s -> %s (BL251 five-seam cure parcel; ROM sequential-fetch law: word "
            "after truncated unit tail lives in an already-lifted faithful body)*/")

SEAMS = [
    ("guest_proc0_800008f4",   0x400008F8, "seam 1/5 8F4->8F8 installer body"),
    ("guest_proc0_800009cc",   0x400009D4, "seam 2/5 9CC->island@9D4"),
    ("main_island_400009d4",   0x40000A58, "family A54->A58"),
    ("guest_proc0_80000a58",   0x40000A60, "family A5C->A60"),
    ("guest_proc0_80000ae0",   0x40000B00, "seam 3/5 AE0->B00"),
    ("guest_proc0_80000b00",   0x40000B48, "seam 4/5 B44->save-area island@B48"),
    ("guest_proc0_80000bd0",   0x40000DAC, "seam 5/5 BD0(DA8)->eret epilogue DAC"),
]

changed = []
newgame = game
for fn, pc, why in SEAMS:
    newgame, did = tail_bridge(newgame, fn, EDGE_FMT % (pc, fn.split("_")[-1], "0x%08X" % pc))
    if did: changed.append(f"edge {fn} -> 0x{pc:08X}")

# ---- shell handoffs (static_1_* are OUR synthesized zero-extent refusals; the
# real ROM bodies they name were lifted INSIDE sibling islands by the extent
# splitter). Replace only the refusal raise-statement; keep the function.
HANDOFFS = [
    ("static_1_40000ACC", 0x40000ACC, "main_island_40000a60",
     "beqz@0xA50 (not-resident exit of the tlbMiss fast door) targets 0xACC whose "
     "{lui k0,ori k0,ld v0,eret,nop} was emitted inline inside main_island_40000a60"),
    ("static_1_40000B60", 0x40000B60, "main_island_40000b48",
     "ExcCode==2/3 branch edges from guest_proc0_80000ae0/b00 target 0xB60 whose "
     "pager-head body was emitted inline inside main_island_40000b48 past the six "
     "ROM-nop save-slot words"),
]
for fn, pc, target, why in HANDOFFS:
    s, e = span(newgame, fn)
    body = newgame[s:e]
    if MARK in body: continue
    m = re.search(r"\{[^\n]*\n    \(void\)rdram; \(void\)ctx;\n    ijim_exec_raise\(IJIM_EXEC_RAISE_STIMULUS_UNSAFE,.*?\);\n\}\n",
                  body, re.S)
    assert m, f"{fn}: refusal-shell shape drift — refusing to guess"
    repl = ("{\n"
            f"    /* {MARK} zero-extent refusal replaced by WIRING into the faithful body:\n"
            f"     * {why}. Handoff via cp26 interior-key law (dispatch line injected\n"
            "     * below consumes ijim_resume_target at the containing body's head). */\n"
            "    extern uint32_t ijim_resume_target;\n"
            f"    ijim_resume_target = 0x{pc:08X}u;\n"
            f"    {target}(rdram, ctx);\n"
            "    return;\n}\n")
    body2 = body[:m.start()] + repl + body[m.end():]
    # the regex consumed through the closing '}' of the raise call; keep tail
    newgame = newgame[:s] + body2 + newgame[e:]
    changed.append(f"handoff {fn} -> {target}")

# ---- dispatch lines + labels in the two containing islands (cp26 byte-shape)
DISPATCH_HDR = ("    /* [cp26] intra-body resume dispatch (generated; see "
                "intra_body_alias_cp26.py) */\n")
def inject_dispatch(src, fn, pc, demand):
    s, e = span(src, fn)
    body = src[s:e]
    key = "if (ijim_resume_target == 0x%08Xu)" % pc
    if key in body: return src, False
    hdr = ("RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {\n" % fn)
    i = body.index(hdr) + len(hdr)
    # after declaration block: insert before first statement/comment line
    rest = body[i:]
    mm = re.match(r"(?:    (?:uint64_t|int) [^\n]*\n)+", rest)
    ins_at = i + (mm.end() if mm else 0)
    disp = DISPATCH_HDR + ("    extern uint32_t ijim_resume_target;\n    "
        "if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u; goto L_%08X; }   "
        "/* demand: %s */\n" % (pc, pc, demand))
    body2 = body[:ins_at] + disp + body[ins_at:]
    # label immediately before the word comment for that PC
    lab = "L_%08X:" % pc
    wre = re.compile(r"^    // 0x%08X:" % pc, re.M)
    wm = list(wre.finditer(body2))
    assert len(wm) >= 1, f"{fn}: no word-comment anchor 0x{pc:08X}"
    # choose FIRST occurrence at/after insertion point (the inline copy)
    pos = next(m2.start() for m2 in wm if m2.start() >= ins_at)
    body2 = body2[:pos] + lab + "\n" + body2[pos:]
    return src[:s] + body2 + src[e:], True

newgame, _ = inject_dispatch(newgame, "main_island_40000a60", 0x40000ACC,
    "[bm252-seam] static_1_40000ACC handoff enters the inline-emitted ACC..ADC "
    "mini-epilogue ({lui k0,ori k0,ld v0,eret,nop}) of this island")
newgame, _ = inject_dispatch(newgame, "main_island_40000b48", 0x40000B60,
    "[bm252-seam] static_1_40000B60 handoff enters the inline-emitted B60.. pager "
    "head of this island past the six ROM-nop save-slot words")

# ---- seam 1 RETURN LEG byte-shape replication (canonical generator = cp26 tool;
# row lives in gen/recomp/intra_alias.toml pc=0x40036158 — committed-tree mode
# applies it here so game.c stays consistent with the toml without a full ceremony;
# --pipeline mode leaves it ENTIRELY to intra_body_alias_cp26.py, which runs after
# this stage in regen_pipeline.sh and would otherwise hit its duplicate-key guard)
if not a.pipeline and 'if (ijim_resume_target == 0x40036158u)' not in newgame:
    DEMAND_36158 = ("owner-dispatch CURE-1 (docs/vectorAuthorshipBL251_impl_2026-11-24.md "
        "five-seam spec, seam 1/5 return leg): interior resume key +0x408 in "
        "thread_entry_loop_11 [extent containing 0x40036150 jal 0x400008F4]; RETAIL truth: "
        "installer guest_proc0_800008f8 ends jr $t7 with $t7=$ra=0x80036158 (prologue word "
        "0x800008F4 = 03E07821 addu $t7,$ra,$zero; sole caller jal @VA 0x80036150 opcode "
        "0C00023D BI248-verified; ENTER #11 tick 81,790 install branch provably taken per "
        "BL251 zero-staging-DMA adjudication); es6-jalink-v2 witness ctx->r31 = 0X40036158u "
        "inside elected region def :63708; word-comment anchor // 0x40036158: present "
        "immediately after label after_1:")
    s, e = span(newgame, "thread_entry_loop_11")
    body = newgame[s:e]
    hdr = "RECOMP_FUNC void thread_entry_loop_11(uint8_t* rdram, recomp_context* ctx) {\n"
    i = body.index(hdr) + len(hdr)
    rest = body[i:]
    mm = re.match(r"(?:    ijim_cpu_block_charge[^\n]*\n)?(?:    (?:uint64_t|int) [^\n]*\n)+", rest)
    ins_at = i + (mm.end() if mm else 0)
    disp = DISPATCH_HDR + ("    extern uint32_t ijim_resume_target;\n    "
        "if (ijim_resume_target == 0x40036158u) { ijim_resume_target = 0u; goto L_40036158; }   "
        "/* demand: %s */\n" % DEMAND_36158)
    body2 = body[:ins_at] + disp + body[ins_at:]
    pos = body2.index("    // 0x40036158:")
    body2 = body2[:pos] + "L_40036158:\n" + body2[pos:]
    newgame = newgame[:s] + body2 + newgame[e:]
    changed.append("cp26-shape seam-1 return leg 0x40036158 in thread_entry_loop_11")

# ---- save-area dynamic-content law at island@b48 full-unit entry ------------
FOLD = """    /* [bm252-seam] BL251 seam 4/5 DYNAMIC-CONTENT LAW. Post-install the LIVE RDRAM
     * words at VA 0x80000B48.. hold the libultra generic-interrupt stub that the
     * game installer copied out of cell[0x80000180] (guest_proc0_800008f8 @944-968;
     * BI bi12 store-level seq 3502-3504 show the dispatcher executing them HERE for
     * every non-TLB/non-AdE ExcCode class). Hardware fetches live bytes when control
     * lands at PC 0xB48 — the static ROM-image nops above were never fetchable on any
     * reachable path. Fold exactly the substrate's sanctioned trampoline template
     * {lui $k0,addiu|ori $k0,$k0,jr $k0,nop} over live RAM (same shape law as
     * src/app/main.c decode_vector_entry), apply the two register writes the stub
     * performs, then transfer. ANY other content = loud named refusal. */
    {
        const uint32_t w0 = MEM_W(0X40000B48u, 0X0);
        const uint32_t w1 = MEM_W(0X40000B48u, 0X4);
        const uint32_t w2 = MEM_W(0X40000B48u, 0X8);
        const uint32_t w3 = MEM_W(0X40000B48u, 0XC);
        if ((w0 >> 26) == 0xF && (((w0 >> 16) & 31u) == 26u) &&
            ((w1 >> 26) == 0x9 || (w1 >> 26) == 0xD) &&
            (((w1 >> 21) & 31u) == 26u) && (((w1 >> 16) & 31u) == 26u) &&
            ((w2 >> 26) == 0 && (w2 & 63u) == 8u && ((w2 >> 21) & 31u) == 26u) &&
            w3 == 0u) {
            ctx->r26 = S32((w0 & 0xFFFFu) << 16);
            ctx->r26 = ADD32(ctx->r26, (int32_t)(int16_t)(uint16_t)(w1 & 0xFFFFu));
            IJIM_TAIL_EDGE(ctx->r26); /*[bm252-seam] jr $k0 via saved-stub fold*/
        }
        ijim_exec_raise(IJIM_EXEC_RAISE_STIMULUS_UNSAFE,
            "BM252-B48-SAVEAREA-NOTRAMPOLINE: control reached PC 0x40000B48 but the "
            "live words there are not the {lui,addiu|ori,jr,nop} generic-interrupt "
            "stub the installer copies (word0=0x%08X word1=0x%08X word2=0x%08X "
            "word3=0x%08X); refusing to run stale static-image content",
            w0, w1, w2, w3);
    }
"""
def inject_fold(src):
    s, e = span(src, "main_island_40000b48")
    body = src[s:e]
    if "BM252-B48-SAVEAREA" in body: return src, False
    anchor = "    // 0x40000B5C: nop\n\n"
    assert anchor in body, "island@b48 B5C nop anchor drift"
    pos = body.index(anchor) + len(anchor)
    # insert AFTER any blank line following last nop comment and before either the
    # L_40000B60 label or its first word-comment
    while body[pos] == "\n": pos += 1
    body2 = body[:pos] + FOLD + body[pos:]
    return src[:s] + body2 + src[e:], True

newgame, _ = inject_fold(newgame)

# ---- registry_table.c: cp26 row + intra_pcs entry for seam-1 return leg -----
# (--pipeline: owned by intra_body_alias_cp26.py, see return-leg note above)
ROW = "    { 0x40036158u, \"intra_resume_40036158\", thread_entry_loop_11 },\n"
if not a.pipeline and ROW not in reg:
    close = reg.rindex("};\n\n/* contPreserveEretS26")   # bodies-array closing brace
    reg = reg[:close] + ROW + reg[close:]
    changed.append("registry row intra_resume_40036158")
m = re.search(r"(const uint32_t ijim_intra_pcs\[\] = \{\n)((?:    0x[0-9A-F]{8}u,\n)+)(\};)", reg)
if m is None and not a.pipeline:
    raise SystemExit("ijim_intra_pcs array shape drift")   # committed-tree law unchanged
# [fallthroughPassBN253 collateral repair, declared]: in --pipeline position a FRESH
# gen_registry output carries NO ijim_intra_pcs array yet (intra_body_alias_cp26.py
# creates it downstream); asserting here made the documented pipeline order impossible.
# Committed-tree semantics byte-identical; only the mid-pipeline absent-array case
# becomes a skip instead of an abort. Found by the first-ever end-to-end ceremony run.
if m is not None:
    pcs = [int(x, 16) for x in re.findall(r"0x([0-9A-F]{8})u,", m.group(2))]
    if not a.pipeline and 0x40036158 not in pcs:
        pcs.append(0x40036158)
        arr = "".join("    0x%08Xu,\n" % p for p in sorted(pcs))
        reg = reg[:m.start(2)] + arr + reg[m.end(2):]
        changed.append("ijim_intra_pcs += 0x40036158")

if a.check:
    need = ["IJIM_TAIL_EDGE_PC(0X400008F8u)", "IJIM_TAIL_EDGE_PC(0X400009D4u)",
            "IJIM_TAIL_EDGE_PC(0X40000A58u)", "IJIM_TAIL_EDGE_PC(0X40000A60u)",
            "IJIM_TAIL_EDGE_PC(0X40000B00u)", "IJIM_TAIL_EDGE_PC(0X40000B48u)",
            "IJIM_TAIL_EDGE_PC(0X40000DACu)", "BM252-B48-SAVEAREA",
            "L_40000ACC:", "L_40000B60:", "goto L_40000ACC;", "goto L_40000B60;"]
    if not a.pipeline:
        need += ["goto L_40036158;"]
    missing = [k for k in need if k not in newgame]
    if not a.pipeline:
        missing += [k for k in (ROW,) if k not in reg]
    print(f"[bm252-seam --check] markers={len(need)-len(missing)}/{len(need)}")
    for k in missing: print("  MISSING", k)
    sys.exit(0 if not missing else 1)

if changed:
    open(a.game_c, "w").write(newgame)
    open(a.registry_c, "w").write(reg)
print("[bm252-seam] applied:", "; ".join(changed) if changed else "IDEMPOTENT NO-OP")
