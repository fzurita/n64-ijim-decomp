#!/usr/bin/env python3
"""shellLiftBS259 [bs259-handoff] disclosed generated-source transform #10:
SHELL-BLOCKED CONTINUATION LIFTS VIA CP26-KEY-LAW HANDOFFS (control-flow only,
zero authored data).

WHY: fallthroughPassBN253 (docs/fallthroughPassBN253_impl_2026-11-24.md §5)
reported 19 SHELL_BLOCKED walk-off edges whose continuation-owner PCs carry
ZERO-EXTENT refusal shells while their TRUE ROM bytes sit already faithfully
decoded INLINE inside another unit's emitted body (the B60 anatomy proven in
pagerChainCureBM252 §2: registry shell row vs inline-emitted interior words).
bn253 must NEVER link into a raise-shell; this stage converts each such door
into live wiring so BOTH sides of every seam become honest fetch continuations:

  * target side: the zero-extent refusal body is replaced by a HANDOFF STUB
    exactly per the bm252/cp26 interior-key law -- set ijim_resume_target and
    call the containing faithful body, whose head gains a deterministic resume
    dispatch line consuming ijim_resume_target and goto-ing the interior label
    L_<pc> (REUSED where the emitter already produced it; injected immediately
    before the emitter's own unique "// 0x<PC>:" word comment otherwise).
  * source side: each census-measured severed walk-off tail gets an appended
      IJIM_TAIL_EDGE_PC(0X<pc>u); /*[bs259-handoff] ...*/
    statement (identical shape to bn253/bm253 family appends), handing the
    successor PC to the trampoline driver, which dispatches via the registry
    key at <pc> -> now-live handoff stub -> container interior label.

MEASURED INPUTS ONLY, fail LOUD on any drift (cp26 containment precedent):
  * table below hardcodes {pc -> (shell_fn, container_fn, sources)} transcribed
    from docs/fallthroughPassBN253_census.json verdicts_before.shell_blocked
    (each entry carries its demand citation);
  * at apply time EVERY claim is re-measured against the current text +
    symbols.csv (+ emit-config extent overrides, cp26-consistent parsing):
      - symbols.csv row for pc exists with size==0 and origin
        tool_synthesized_static under EXACTLY the named shell_fn;
      - container extent (symbols size or config override) STRICTLY contains
        pc and container origin is elf_sym, UNIQUE among elf_sym containers
        (extentDriftS77 R1 provenance-priority class: nested manual anchors
        may also contain pc; a second elf_sym container = ambiguous = refuse);
      - the emitter's word comment "// 0x<PC>:" occurs EXACTLY ONCE inside the
        container body span (anchor for the interior label);
      - each source unit's LAST decoded instruction-comment word satisfies
        last_pc + 4 == pc (ROM adjacency law MEASURED on emitted text, same
        grammar as bare_return_census / bn253) and its final cluster carries
        NO transfer token (still severed) unless this stage's own marker is
        already present (idempotence).
  * shell bodies must match the committed shell_refusals.py zero-extent output
    shape EXACTLY once (count==1 anchor discipline); anything else = refuse.

PIPELINE POSITION: scripts/exec_lane/regen_pipeline.sh disclosed transform #10,
after intra_body_alias_cp26.py (#6 -- neither of our containers carries cp26
aliases; verified disjoint in gen/recomp/intra_alias.toml) and BEFORE
cpu_block_charge_ax.py (LAST-LAST instruments the FINAL text including these
insertions, exactly like bm252/cp26 shapes it already tolerates).

NOT touched by this stage (declared out-of-order members of the BN list):
  main_sub_40001700 = **LIFT_BLOCKED by pinned-tool mechanics** (attempted lift
  receipt docs/shellLiftBS259_impl_2026-11-24.md §4: its two real ROM words
  {j 0x40001064 ; addi $at,$zero,0xfc0} make the pinned emitter abort --
  nrecomp log verbatim: "Unhandled branch in main_sub_40001700 at 0x40001700
  to 0x44001064 / Error recompiling" -- the tool's own J-region arithmetic maps
  the jump outside any analyzed extent; extending the fork binary is corpus-law
  forbidden (pinned identity aba2e5a6... binds every REPRO-GATE lineage); no
  container unit decodes those words inline either, so NO handoff anatomy
  exists for it. This retro-explains its round-25 `stubs` entry.);
  static_1_40043CC0 (already a FAITHFUL body;
  its SHELL_BLOCKED verdict was a marker-attribution artifact fixed inside
  fallthrough_bridge_bn253.faithfulness(), after which transform #9 links the
  edge organically), ERET/BREAK-window declines {AE0->...,DDC...} and the five
  containment-law declines are NOT shells and remain untouched.

Usage: handoff_lift_bs259.py [--game-c F] [--symbols CSV] [--config TOML]
                             [--check | --dry] [--report OUT.json]
Exit: 0 ok / applied / idempotent no-op; 1 --check miss; 2 REFUSE (file UNTOUCHED).
"""
import argparse, csv, json, os, re, sys

MARK = "[bs259-handoff]"

# pc -> (shell_fn, container_fn, [source_fns], demand citation)
HANDOFFS = {
    0x4100C968: ("static_9_4100C968", "ovl_island_4100c8b8",
                 ["cu17_anchor_4100C8E0"],
                 "BN253 census: cu17_anchor_4100C8E0 walk-off@0x4100C964"),
    0x4100CC54: ("static_9_4100CC54", "ovl_island_4100c8b8",
                 ["cu17_anchor_4100C950", "cu17_anchor_4100CA90",
                  "cu17_anchor_4100CAA4", "cu17_anchor_4100CB38",
                  "cu17_anchor_4100CB68", "cu17_anchor_4100CB8C",
                  "cu17_anchor_4100CBDC"],
                 "BN253 census: 7 cu17_anchor walk-offs end at 0x4100CC54"),
    0x4100CC88: ("static_9_4100CC88", "ovl_island_4100c8b8",
                 ["cu17_anchor_4100CC24", "cu17_anchor_4100CC3C",
                  "cu17_anchor_4100CC6C"],
                 "BN253 census: 3 cu17_anchor walk-offs end at 0x4100CC88"),
    0x4100CE3C: ("static_9_4100CE3C", "ovl_island_4100c8b8",
                 ["cu17_anchor_4100CCA4", "cu17_anchor_4100CCF0",
                  "cu17_anchor_4100CD80"],
                 "BN253 census: 3 cu17_anchor walk-offs end at 0x4100CE3C"),
    0x4100D228: ("static_9_4100D228", "ovl_island_4100c8b8",
                 ["cu17_anchor_4100D010", "cu17_anchor_4100D040"],
                 "BN253 census: 2 cu17_anchor walk-offs end at 0x4100D228"),
    0x4109F52C: ("static_9_4109F52C", "ovl_island_4109e594",
                 ["cu17_anchor_4109F214"],
                 "BN253 census: cu17_anchor_4109F214 walk-off@0x4109F528"),
}

STRICT_TERM = re.compile(
    r"(^|[\s;}])(return;|goto\s+[A-Za-z_0-9]+;|IJIM_TAIL_EDGE(_PC)?\(|"
    r"LOOKUP_FUNC\(|recomp_cp0_eret\(|ijim_exec_raise\(|do_break\()")
FUNC = re.compile(r"^RECOMP_FUNC void ([A-Za-z_][A-Za-z0-9_]*)\(uint8_t\* rdram")
INSTR = re.compile(r"^\s*//\s*0x([0-9A-Fa-f]{8}):\s+(\S+)\s*(.*)$")


def refuse(msg):
    sys.stderr.write(f"[bs259-handoff] REFUSE: {msg}\n")
    sys.exit(2)


ap = argparse.ArgumentParser()
ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
ap.add_argument("--symbols", default=None,
                help="symbols.csv (default: alongside game-c)")
ap.add_argument("--config", default=None,
                help="emit TOML for extent overrides (cp26-consistent)")
ap.add_argument("--check", action="store_true")
ap.add_argument("--dry", action="store_true")
ap.add_argument("--report", default=None)
a = ap.parse_args()

game_path = a.game_c
sym_path = a.symbols or os.path.join(
    os.path.dirname(os.path.abspath(game_path)), "symbols.csv")
src = open(game_path, encoding="utf-8").read()

# ---------------- extents (symbols + config overrides, cp26 grammar) ----------
regions, by_name = [], {}
for row in csv.DictReader(open(sym_path)):
    v = int(row["vram"], 16)
    szs = (row.get("size") or "").strip()
    sz = int(szs, 16) if szs else 0
    regions.append((row["name"], v, sz, row.get("origin", "")))
    by_name[row["name"]] = (v, sz, row.get("origin", ""))

cfg_txt = open(a.config).read() if a.config and os.path.exists(a.config) \
    else (open("gen/recomp/config_used.toml").read()
          if os.path.exists("gen/recomp/config_used.toml") else "")
cfg_sizes = {m.group(1): int(m.group(2), 16)
             for m in re.finditer(r'\{ name = "([^"]+)", size = (0x[0-9A-Fa-f]+) \}', cfg_txt)}
manuals = {}
for m in re.finditer(r'\[\[input\.manual_funcs\]\][^\[]*?name = "([^"]+)"'
                     r'[^\[]*?vram = (0x[0-9A-Fa-f]+)\s*\nsize = (0x[0-9A-Fa-f]+)',
                     cfg_txt, re.S):
    manuals[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))


def extent(name):
    """(lo, hi) with config/manual overrides applied; None if no row at all."""
    if name not in by_name:
        return None
    v, s, o = by_name[name]
    if name in manuals:
        mv, msz = manuals[name]
        if mv != v:
            refuse(f"{name}: manual_func vram 0x{mv:X} != symbols vram 0x{v:X}")
        s = max(s, msz)
    s = max(s, cfg_sizes.get(name, 0))
    return (v, v + s, o)


# ---------------- body segmentation -------------------------------------------
lines = src.split("\n")
fn_idx = [k for k, l in enumerate(lines) if FUNC.match(l)]
bounds = list(zip(fn_idx, fn_idx[1:] + [len(lines)]))
span_of, body_of = {}, {}
for st, en in bounds:
    nm = FUNC.match(lines[st]).group(1)
    if nm in span_of:
        refuse(f"duplicate function emission {nm} (anchor drift)")
    span_of[nm] = (st, en)
    body_of[nm] = "\n".join(lines[st:en])


def shell_refusal_shape(fn):
    """EXACT committed shell_refusals.py zero-extent output text for `fn`."""
    return (
        "/* IJIM_V2_SHELL_REFUSALS_APPLIED: zero-extent synthesized static -> loud named refusal. */\n"
        "RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {\n"
        "    (void)rdram; (void)ctx;\n"
        "    ijim_exec_raise(IJIM_EXEC_RAISE_STIMULUS_UNSAFE,\n"
        '        "zero-extent synthesized static shell %s entered: guest control reached a "\n'
        '        "region the pinned fork resolved to NO compiled words");\n'
        "}" % (fn, fn))


def handoff_body(pc, shell_fn, container, sources):
    srcl = ", ".join(sources) if len(sources) <= 4 else \
        "%s (+%d more)" % (", ".join(sources[:3]), len(sources) - 3)
    return (
        "    /* %s shellLiftBS259: zero-extent refusal replaced by WIRING into the faithful body:\n"
        "     * PC 0x%08X lies strictly inside %s's declared extent and its true ROM words were\n"
        "     * emitted INLINE in that body. Registry key 0x%08X now hands off per cp26 interior-key law\n"
        "     * (dispatch line injected below consumes ijim_resume_target at the containing body's head).\n"
        "     * Demand: fallthroughPassBN253 SHELL_BLOCKED edge(s) from %s. */\n"
        "    extern uint32_t ijim_resume_target;\n"
        "    ijim_resume_target = 0x%08Xu;\n"
        "    %s(rdram, ctx);\n"
        "    return;\n"
        "}" % (MARK, pc, container, pc, srcl, pc, container))


def last_decoded_pc(name):
    st, en = span_of[name]
    pcs = [int(INSTR.match(l.strip()).group(1), 16)
           for l in lines[st:en] if INSTR.match(l)]
    if not pcs:
        refuse(f"{name}: no decoded instruction comments (unmeasurable tail)")
    return max(pcs)


def final_cluster(name):
    """Text between the FIRST occurrence of the max-pc comment and the closing
    closer, instruction comments removed (bn253 FALLOUT window grammar)."""
    st, en = span_of[name]
    mx = last_decoded_pc(name)
    li = min(k for k in range(st, en)
             if INSTR.match(lines[k]) and
             int(INSTR.match(lines[k].strip()).group(1), 16) == mx)
    tb = "\n".join(l.strip() for l in lines[li + 1:en] if INSTR.match(l) is None)
    return mx, tb


report = {"handoffs": [], "tail_edges": [], "labels_reused": [], "labels_injected": []}

def resolve_container(pc, hist):
    """[regenNewElf] VA-keyed container resolution: historical elf_sym
    container row first (frozen era byte-identical); if that head was
    absorbed into a grown parent extent in this naming era, bind to the
    SOLE elf_sym extent strictly containing pc (disclosed). Ambiguity
    still refuses via the caller's original-name path below."""
    if hist in by_name:
        return hist
    cands = sorted(nm for nm, v, s, o in regions
                   if o == "elf_sym" and v < pc < v + max(s, 4))
    if len(cands) == 1:
        print(f"[bs259-handoff] [regenNewElf] container {hist} absorbed; "
              f"pc 0x{pc:08X} binds to sole elf_sym container {cands[0]}")
        return cands[0]
    return hist

resolved_container = {}
# ---------------- measurement pass (all modes) --------------------------------
plan_shell, plan_tail, plan_label = [], [], []
frag_shells = set()   # [regenNewElf] shells in faithful-fragment state
for pc in sorted(HANDOFFS):
    shell_fn, container, sources, demand = HANDOFFS[pc]
    container = resolve_container(pc, container)
    resolved_container[pc] = container
    # -- registry witnesses ----------------------------------------------------
    row = by_name.get(shell_fn)
    if row is None or row[0] != pc or row[1] != 0 or \
            row[2] != "tool_synthesized_static":
        refuse(f"0x{pc:08X}: symbols.csv witness broken for {shell_fn}: {row}")
    ext = extent(container)
    if ext is None:
        refuse(f"0x{pc:08X}: container {container} has no symbols row")
    vlo, vhi, origin = ext
    if origin != "elf_sym":
        refuse(f"0x{pc:08X}: container {container} origin={origin} (need elf_sym provenance winner)")
    if not (vlo < pc < vhi):
        refuse(f"0x{pc:08X}: not strictly inside {container} [{vlo:#X},{vhi:#X})")
    others = [nm for nm, v, s, o in regions
              if o == "elf_sym" and nm != container and v < pc < v + max(s, 4)]
    if others:
        refuse(f"0x{pc:08X}: ambiguous containment, second elf_sym container {others}")
    nest = sorted(nm for nm, v, s, o in regions
                  if o != "elf_sym" and nm != shell_fn and v < pc < v + max(s, 4))
    # -- word-comment anchor ---------------------------------------------------
    cb = body_of.get(container)
    if cb is None:
        refuse(f"container {container} not emitted")
    com = f"// 0x{pc:08X}:"
    if cb.count(com) != 1:
        refuse(f"0x{pc:08X}: word comment occurs {cb.count(com)} times in {container} (need exactly 1)")
    label_exists = re.search(r"^L_%08X:$" % pc, cb, re.M) is not None
    (report["labels_reused"] if label_exists else report["labels_injected"]).append(
        "0x%08X@%s" % (pc, container))
    # -- source-side adjacency + severance --------------------------------------
    for sname in sources:
        if sname not in span_of:
            refuse(f"source unit {sname} not emitted")
        mx, tb = final_cluster(sname)
        stmt_probe = "IJIM_TAIL_EDGE_PC(0X%08Xu); /*%s" % (pc, MARK)
        already = stmt_probe in body_of[sname]
        if not already:
            if mx + 4 != pc:
                refuse(f"{sname}: last decoded word 0x{mx:08X}+4 != target 0x{pc:08X} "
                       "(adjacency law violated -- table drift?)")
            if STRICT_TERM.search(tb):
                refuse(f"{sname}: tail cluster already carries a transfer token but no "
                       f"[bs259-handoff] marker (unexpected cure by another stage?)")
        plan_tail.append((sname, pc, mx, already))
    # -- shell body state --------------------------------------------------------
    sb = body_of[shell_fn]
    shape = shell_refusal_shape(shell_fn)
    done = MARK in sb
    if done:
        if ("ijim_resume_target = 0x%08Xu;" % pc) not in sb or \
                ("%s(rdram, ctx);" % container) not in sb:
            refuse(f"{shell_fn}: contains {MARK} but not the expected handoff statements")
    elif src.count(shape) != 1:
        # [regenNewElf] faithful-fragment state: the emitter materialized
        # a short word run at pc instead of a zero-extent shell (create-
        # static probe era). Accept iff every decoded PC in the fragment
        # exists inline in the container body and the fragment head is pc
        # (same ROM words; wiring still required -- a truncated fragment
        # must never execute standalone). Fail-closed otherwise.
        st_, en_ = span_of[shell_fn]
        frag_pcs = [int(INSTR.match(l.strip()).group(1), 16)
                    for l in lines[st_:en_] if INSTR.match(l)]
        cst_, cen_ = span_of[container]
        cont_pcs = {int(INSTR.match(l.strip()).group(1), 16)
                    for l in lines[cst_:cen_] if INSTR.match(l)}
        if not frag_pcs or frag_pcs[0] != pc or not set(frag_pcs) <= cont_pcs:
            refuse(f"{shell_fn}: zero-extent refusal shape occurs {src.count(shape)} times (anchor drift)")
        frag_shells.add(shell_fn)
        print(f"[bs259-handoff] [regenNewElf] {shell_fn}: faithful fragment "
              f"({len(frag_pcs)} words from 0x{pc:08X}) accepted for wiring")
    plan_shell.append((shell_fn, pc, container, sources, done))

n_edges = len(plan_tail)
if a.report:
    json.dump(report, open(a.report, "w"), indent=1)

if a.check or a.dry:
    ok = True
    miss = []
    for shell_fn, pc, container, sources, done in plan_shell:
        if not done:
            miss.append(f"handoff stub missing: {shell_fn}")
        elif "ijim_exec_raise" in body_of[shell_fn]:
            miss.append(f"refusal statement survived inside lifted {shell_fn}")
    for cont in sorted({resolved_container[p] for p in HANDOFFS}):
        blk = body_of[cont]
        for p in sorted(HANDOFFS):
            if resolved_container[p] == cont:
                key = "if (ijim_resume_target == 0x%08Xu)" % p
                if key not in blk:
                    miss.append(f"dispatch line missing: {key}@{cont}")
    for sname, pc, mx, already in plan_tail:
        if not already:
            miss.append(f"tail edge missing: {sname} -> 0x{pc:08X}")
    for pc in sorted(HANDOFFS):
        cont = resolved_container[pc]
        if not re.search(r"^L_%08X:$" % pc, body_of[cont], re.M):
            miss.append(f"label missing: L_{pc:08X} in {cont}")
    print(json.dumps({"edges": n_edges, "handoffs_ready": all(d for *_ , d in plan_shell),
                      "labels_reused": len(report["labels_reused"]),
                      "labels_injected": len(report["labels_injected"])}))
    if miss and (a.check or a.dry):
        ok = False
        for m_ in miss:
            print("[bs259-handoff %s] MISS: %s" % ("--check" if a.check else "--dry", m_))
    print(f"[bs259-handoff {'--check' if a.check else '--dry'}] "
          f"handoffs={len(plan_shell)} edges={n_edges} misses={len(miss)}")
    sys.exit(0 if ok else 1)

# ---------------- apply -------------------------------------------------------
if all(d for *_, d in plan_shell) and all(t[3] for t in plan_tail):
    print("[bs259-handoff] applied: IDEMPOTENT NO-OP")
    sys.exit(0)

# fail-closed pre-checks BEFORE touching text (orphan-resistance)
for shell_fn, pc, container, sources, done in plan_shell:
    if done or shell_fn in frag_shells:
        continue
    if src.count(shell_refusal_shape(shell_fn)) != 1:
        refuse(f"{shell_fn}: refusal block anchor count drifted mid-session")

new_src = src
# 1. shell bodies -> handoff stubs (replace the COMPLETE committed
#    shell_refusals.py output block -- marker line + declaration + refusal body
#    -- so NO orphaned statements can survive; whole-text anchors, count==1)
for shell_fn, pc, container, sources, done in plan_shell:
    if done:
        continue
    decl = ("RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {"
            % shell_fn)
    newtext = decl + "\n" + handoff_body(pc, shell_fn, container, sources)
    if shell_fn in frag_shells:
        # [regenNewElf] replace the complete fragment body text (unique via
        # its header) measured in the measurement pass. Span ends at the
        # body's own closing brace line -- NOT at the next header, whose
        # preceding refusal-banner line belongs to the NEXT body.
        st_, en_ = span_of[shell_fn]
        close_ = max(k for k in range(st_, en_)
                     if lines[k].strip() in ("}", ";}"))
        frag_txt = "\n".join(lines[st_:close_ + 1])
        assert new_src.count(frag_txt) == 1, shell_fn
        new_src = new_src.replace(frag_txt, newtext)
        continue
    shape = shell_refusal_shape(shell_fn)
    assert new_src.count(shape) == 1
    new_src = new_src.replace(shape, newtext)
# 2. per-container head dispatch + label injection (line-oriented on current text)
lines = new_src.split("\n")
fn_idx = [k for k, l in enumerate(lines) if FUNC.match(l)]
bounds = list(zip(fn_idx, fn_idx[1:] + [len(lines)]))
span_now = {FUNC.match(lines[k]).group(1): (k, e) for k, e in bounds}
insertions = []   # (line_index, text)
by_container = {}
for pc in sorted(HANDOFFS):
    by_container.setdefault(resolved_container[pc], []).append(pc)
for cont, pcs in sorted(by_container.items()):
    st, en = span_now[cont]
    body_txt = "\n".join(lines[st:en])
    # labels first (inject before word comment where absent)
    for p in pcs:
        if re.search(r"^L_%08X:$" % p, body_txt, re.M):
            continue
        com = "// 0x%08X:" % p
        ci = next(k for k in range(st, en) if lines[k].lstrip().startswith(com))
        insertions.append((ci, "L_%08X:" % p))
    # dispatch block after preamble anchor
    already_disp = all(("if (ijim_resume_target == 0x%08Xu)" % p) in body_txt
                       for p in pcs)
    if not already_disp:
        ai = None
        for k in range(st, en):
            if lines[k] == "    int c1cs = 0;":
                ai = k + 1
                break
        if ai is None:
            refuse(f"{cont}: preamble anchor 'int c1cs = 0;' not found (anchor drift)")
        hdr = ("    /* %s interior resume dispatch for bs259 shell-handoff keys "
               "(generated; see scripts/shellLiftBS_lane/handoff_lift_bs259.py) */\n"
               "    extern uint32_t ijim_resume_target;\n" % MARK)
        stmts = "".join(
            "    if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u; "
            "goto L_%08X; }   /* demand: %s handoff into %s */\n"
            % (p, p, HANDOFFS[p][0], cont) for p in pcs).rstrip("\n")
        insertions.append((ai, (hdr + stmts)))
# 3. source tail edges (bn253-identical closer scan on CURRENT text positions)
lines = new_src.split("\n")
fn_idx = [k for k, l in enumerate(lines) if FUNC.match(l)]
bounds = list(zip(fn_idx, fn_idx[1:] + [len(lines)]))
span_now = {FUNC.match(lines[k]).group(1): (k, e) for k, e in bounds}
for sname, pc, mx, already in sorted(plan_tail, key=lambda t: (t[0], t[1])):
    if already:
        continue
    st, en = span_now[sname]
    close_i = None
    for k in range(en - 1, st, -1):
        s = lines[k].strip()
        if s == "" or s.startswith("//") or s.startswith("/*") or s.startswith("*"):
            continue
        if s in (";}", "}"):
            close_i = k
        break
    if close_i is None:
        refuse(f"{sname}: cannot locate terminating ';}}' line (anchor drift)")
    why = ("walk-off past truncated unit tail; ROM word 0x%08X lives INLINE in %s; "
           "handoff door wired by this stage (%s)" % (pc, resolved_container[pc],
                                                      HANDOFFS[pc][3]))
    tag = "FALLOUT@0x%08X" % mx
    insertions.append((close_i, "    IJIM_TAIL_EDGE_PC(0X%08Xu); /*%s %s -> 0x%08X: %s*/"
                       % (pc, MARK, tag, pc, why)))

for ci, text in sorted(insertions, key=lambda t: -t[0]):
    lines.insert(ci, text)
out = "\n".join(lines)
# fail-closed pre-write verification: zero refusal statements may survive in any
# lifted shell body, and every lifted body must carry its wiring.
for shell_fn, pc, container, sources, _d in plan_shell:
    resid = ('"zero-extent synthesized static shell %s entered' % shell_fn) in out
    if resid:
        refuse(f"{shell_fn}: refusal statement survived lift (orphaned body) -- file UNTOUCHED")
    if ("ijim_resume_target = 0x%08Xu;" % pc) not in out:
        refuse(f"{shell_fn}: handoff assignment missing post-build -- file UNTOUCHED")
open(game_path, "w").write(out)
print("[bs259-handoff] applied handoffs=%d edges=%d labels_injected=%d containers=%d"
      % (sum(1 for *_ , d in plan_shell if not d),
         sum(1 for t in plan_tail if not t[3]),
         len([p for p in sorted(HANDOFFS)
              if not re.search(r"^L_%08X:$" % p, body_of[resolved_container[p]], re.M)]),
         len(by_container)))
print(json.dumps({"markers_in_file": out.count(MARK)}))
