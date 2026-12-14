#!/usr/bin/env python3
"""fallthroughPassBN253 [bn253-fallthrough] disclosed generated-source transform:
GENERAL ROM-ADJACENCY FALL-THROUGH BRIDGING (control-flow only, zero authored data).

THE CLASS (docs/vectorAuthorshipBL251_impl_2026-11-24.md V-a; owner standing order:
"add a general fall-through pass ... so the rest of that asm walk-off class is
eliminated in one shot rather than discovered one crash at a time"): unit splitting
severs ROM-adjacency fall-through seams — an emitted body ends where hardware simply
FETCHES THE NEXT WORD, which lives in another already-lifted region. BM hand-cured
FIVE instances (+family A54/A5C +BD0 tail) via seam_bridge_bm252.py; this tool makes
the cure GENERAL over the whole corpus with MEASURED inputs ONLY.

INPUTS (MEASURED OR LOUD ABORT — cp26 containment-MEASURED precedent "containment-
MEASURED here or the stage aborts loudly"): candidate sites come from the IN-TREE
census grammar scripts/exec_lane/bare_return_census.py re-implemented EXACTLY
(classes BARE_RETURN / EMPTY_TAKEN / FALLTHRU_SEQ per direct branch site + WALK-OFF
bodies whose final decoded-word cluster carries no transfer token), then adjudicated
by STRICT terminator recognition (return;/goto/IJIM_TAIL_EDGE*/LOOKUP_FUNC/
recomp_cp0_eret/ijim_exec_raise/do_break) so post-tj16/post-bm252 shapes are never
miscounted as severed ("recognize both pre- and post-cure forms"). Edges join
gen/recomp/symbols.csv region extents + ROM adjacency law: source-region last-decoded
address + 4 == target-region first address AND both handles on the same span side
(handles share bit layout with rams, so same-side adjacency <=> file_off =
ram - 0x7FFFF400 words consecutive). MAIN SPAN ONLY: any overlay-side successor is
DECLINED as a named deferred family — overlays DMA-load into shared runtime windows,
so linked-image adjacency is not fetch-stream residency proof (and symbols.csv
carries no per-overlay provenance to measure it); cross main/overlay candidates are
declined too (different file spans). Targets must resolve to FAITHFUL lifted bodies
(>= 1 decoded word comment, not IJIM_V2_SHELL_REFUSALS_APPLIED, not a bm252 handoff
stub). NO faithful body => NEVER link: reported SHELL_BLOCKED for a future lift wave.

APPEND SAFETY LAWS (any violation => site DECLINED with named reason, never linked):
  * FALLOUT edges fire only when the LAST decoded word is NOT a control transfer
    (census' own beyond-extent definition): branches/jr/eret/break materialize
    their own successors, maxpc+4 is not a fetch continuation.
  * Branch-site lost taken edges are repaired ONLY when the cluster reaches BODY
    END (unit truncated AT the branch) AND the mnemonic is unconditional j/b; a
    conditional at truncation has dual successors -> declined (single appended
    transfer cannot express both without re-decoding the condition = Rung-3).
    Mid-unit clean clusters are declined too (an append would destroy the live
    not-taken arm that continues in-body).
  * ERET/BREAK WINDOW LAW: walk-off windows whose last two decoded clusters
    contain recomp_cp0_eret/do_break are hardware exception-exit paths (src/
    exec_core/ijim_exec_hooks.c seq 48: the sink OWNS the transfer completely;
    else raise) — declined, never linked.
  * IDEMPOTENCE vs BM (design constraint 3): edges seam_bridge_bm252.py owns are
    DETECTED-AND-SKIPPED, never double-linked. Pre-cure form: (fn,successor) in
    BM_OWNED_EDGES below (its stage runs LATER inside regen_pipeline.sh, so
    mid-pipeline those tails still look severed); post-cure form: window carries
    strict tokens / [bm252-seam] markers. Both counted skipped-already-restored.
    Own-marker presence makes reruns idempotent NO-OPs.

TRANSFORM SHAPE (jal_link_fidelity / tail_transfer_tj16 / seam_bridge_bm252 family):
one appended statement before the body's terminating `;}` line —
    IJIM_TAIL_EDGE_PC(0X<successor>u); /*[bn253-fallthrough] <site> -> 0x... : why*/
handing the successor PC to the trampoline driver (src/exec_core/ijim_exec_tramp.c:
that IS "PC := next fetch"). [cr517-contig] returnTailFixCR517 (owner ruling
2026-11-27 PART A): ROM-adjacent walk-off edges onto statically-known contiguous
islands are authored instead as
    IJIM_TAIL_CONTIG(0X<successor>u, <island_fn>, 0x<caller_head>u); /*...*/
    return;
— the DIRECT host C call + return keeping the host C call stack intact (runtime
law + Part B active-C-caller fast return: src/exec_core/ijim_exec_tramp.c;
already-materialized corpora convert via the safe twin
scripts/exec_lane/contig_tail_cr517.py). Pure insertion: zero word comments
touched or removed, zero registry/intra_pcs rows (targets already carry
canonical registry keys), zero new extents, zero authored data; ax237 census
invariant (charged+dead == insn comments) untouched because no word-comment is
added. cpu_block_charge_ax stays LAST-LAST.

PIPELINE POSITION: scripts/exec_lane/regen_pipeline.sh disclosed transform between
tail_transfer_tj16.py (#4) and store_explicit_tj16.py (#5), following cp26 APPEND-ONLY
(store_explicit rewrites only stores; bm252 anchors at heads/mid-body/islands; cp26
appends dispatch + tables; all line-disjoint from these tail inserts).

Usage: fallthrough_bridge_bn253.py [--game-c F] [--symbols CSV] [--pipeline]
                                   [--check | --dry] [--report report.json]
--check: deterministic SELF-CHECK (tj16/cp26/bm252 precedent): recomputes the whole
census over CURRENT text and requires ZERO linkable candidates left; rc=1 on miss.
--dry:   same analysis without the presence requirement. --pipeline additionally
classifies pre-cure BM-owned edges as skipped and REFUSES a zero-link result
(fresh emit must present the family — drift signal, tj16 precedent).
Exit: 0 ok / 1 check-miss / 2 REFUSE (unmeasurable candidate, anchor drift); file
UNTOUCHED on refusal.
"""
import argparse, csv, json, os, re, sys

ap = argparse.ArgumentParser()
ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
ap.add_argument("--symbols", default=None, help="symbols.csv (default: alongside game-c)")
ap.add_argument("--pipeline", action="store_true",
                help="regen-pipeline mode: skip BM_OWNED_EDGES in pre-cure shape "
                     "(stage #8 seam_bridge_bm252.py restores them downstream) and "
                     "refuse a zero-link result.")
ap.add_argument("--check", action="store_true")
ap.add_argument("--dry", action="store_true")
ap.add_argument("--report", default=None)
a = ap.parse_args()

MARK = "[bn253-fallthrough]"

# seam_bridge_bm252.py SEAMS exactly as committed at base 869be82 (source lines
# 107-115 of scripts/pagerChainBM_lane/seam_bridge_bm252.py). Its handoff/fold/
# dispatch specials are not walk-off grammar matches and can never collide here.
BM_OWNED_EDGES = {
    ("guest_proc0_800008f4", 0x400008F8),
    ("guest_proc0_800009cc", 0x400009D4),
    ("main_island_400009d4", 0x40000A58),
    ("guest_proc0_80000a58", 0x40000A60),
    ("guest_proc0_80000ae0", 0x40000B00),
    ("guest_proc0_80000b00", 0x40000B48),
    ("guest_proc0_80000bd0", 0x40000DAC),
}

FUNC = re.compile(r"^RECOMP_FUNC void ([A-Za-z_][A-Za-z0-9_]*)\(uint8_t\* rdram")
INSTR = re.compile(r"^\s*//\s*0x([0-9A-Fa-f]{8}):\s+(\S+)\s*(.*)$")
DIRBR = {"b", "j", "beq", "bne", "blez", "bgtz", "bltz", "bgeuz", "beql", "bnel",
         "bc1t", "bc1f", "bc1tl", "bc1fl"}
TRANSFER_MNEMS = DIRBR | {"jr", "jalr", "eret", "break", "syscall", "trap"}
STRICT_TERM = re.compile(
    r"(^|[\s;}])(return;|goto\s+[A-Za-z_0-9]+;|IJIM_TAIL_EDGE(_PC)?\(|"
    r"LOOKUP_FUNC\(|recomp_cp0_eret\(|ijim_exec_raise\(|do_break\()")
ERET_BREAK = re.compile(r"recomp_cp0_eret\(|do_break\(")
SHELL_MARK = "IJIM_V2_SHELL_REFUSALS_APPLIED"


def refuse(msg):
    sys.stderr.write(f"[bn253-fallthrough] REFUSE: {msg}\n")
    sys.exit(2)


game_path = a.game_c
sym_path = a.symbols or os.path.join(os.path.dirname(os.path.abspath(game_path)), "symbols.csv")
src = open(game_path, encoding="utf-8").read()

# ---------------- symbols.csv region table ------------------------------------
regions, by_name, starts = [], {}, {}
for row in csv.DictReader(open(sym_path)):
    try:
        v = int(row["vram"], 16)
        szs = (row.get("size") or "").strip()
        sz = int(szs, 16) if szs else 0     # '' == declared ZERO EXTENT (shells)
    except (KeyError, ValueError):
        refuse(f"symbols.csv row not measurable: {row}")
    if row["name"] in by_name:
        refuse(f"duplicate symbol name row {row['name']}")
    regions.append((row["name"], v, sz))
    by_name[row["name"]] = (v, sz)
    starts.setdefault(v, []).append(row["name"])

# ---------------- body segmentation (census-identical FUNC grammar) -----------
lines = src.split("\n")
fn_idx = [k for k, l in enumerate(lines) if FUNC.match(l)]
bounds = list(zip(fn_idx, fn_idx[1:] + [len(lines)]))
body_of, span_of = {}, {}
for st, en in bounds:
    nm = FUNC.match(lines[st]).group(1)
    if nm in body_of:
        refuse(f"duplicate function emission {nm} (anchor drift)")
    body_of[nm] = "\n".join(lines[st:en])
    span_of[nm] = (st, en)


def faithfulness(fn):
    b = body_of.get(fn)
    if b is None:
        return "absent"
    # [bs259-span-hygiene] shell_refusals.py PREPENDS its disclosure marker to
    # the NEXT function's declaration line; under span segmentation that comment
    # textually sits in the PRECEDING body. Truncate at this body's own closing
    # closer before testing, else a faithful predecessor of a refusal shell is
    # misclassified as one itself (family-size attribution artifact; proven by
    # static_1_40043CC0 -- fully decoded 0x570-byte faithful body reported
    # "(refusal-shell)" in docs/fallthroughPassBN253_census.json).
    cut = b.rfind("\n;}")
    core = b[:cut + 3] if cut != -1 else b
    if SHELL_MARK in core and MARK not in core:
        return "refusal-shell"
    # [bs259-handoff] handoff stubs are live WIRING (cp26 interior-key law),
    # recognized for any synthesized-static prefix, both seam families.
    if ("[bm252-seam]" in core or "[bs259-handoff]" in core) \
            and "ijim_resume_target = 0x" in core \
            and re.match(r"static_[0-9]+_", fn):
        return "handoff-stub"
    if not any(INSTR.match(l) for l in core.split("\n")):
        return "zero-decode stub"
    return "faithful"


def contained_by_other(pc, exclude_names=()):
    """cp26-containment precedent: a third region strictly containing the successor
    address means our seam sits INSIDE someone else's declared extent -> ambiguous."""
    hits = [nm for nm, v, sz in regions
            if v < pc < v + sz and nm not in exclude_names]
    return sorted(hits)


def resolve_successor(fname, pc):
    """Verdict for a candidate successor PC. Returns (kind, payload)."""
    owners = sorted(starts.get(pc, []))
    regA = by_name.get(fname)
    if regA is None:
        refuse(f"{fname}: source unit has no symbols.csv row — unmeasurable extent")
    av, asz = regA
    cands = [(tn, by_name[tn][0], by_name[tn][1]) for tn in owners]
    faithful_c = [c for c in cands if faithfulness(c[0]) == "faithful"]
    if cands and not faithful_c:
        kinds = sorted({faithfulness(c[0]) for c in cands})
        return ("shell", f"{','.join(c[0] for c in cands)} ({'/'.join(kinds)})")
    same_side = [c for c in faithful_c if (av >= 0x41000000) == (c[1] >= 0x41000000)]
    if faithful_c and not same_side:
        return ("ambiguous", "cross main/overlay span boundary: file spans differ "
                             "(main file_off=ram-0x7FFFF400; overlay base differs)")
    # [ftfix1-fallthrough] fallthroughFix lane 2026-12-09: the blanket overlay
    # decline below is REMOVED for same-span overlay successors. Measured basis
    # (lane census_final): every same-span candidate's ELF extent is exactly
    # adjacent (entry+size==successor entry, symbols.csv) and the successor is
    # a faithful lifted body of the SAME overlay image (runtime window loads
    # the segment contiguously; the cr517 CONTIG direct call does not depend on
    # fetch residency beyond that). Cross-span pairs stay declined above.
    # Residual known class NOT covered here: conditional-branch-at-segment-end
    # (bne-tail) bodies whose not-taken arm falls off — covered on materialized
    # corpora by the ftfix1 safe twin (fallthrough_fix_apply.py).
    inside = contained_by_other(pc, exclude_names=tuple(owners))
    if inside:
        return ("ambiguous", f"successor PC lies strictly inside foreign extents: "
                             f"{inside} (containment-MEASURED law — declining)")
    if av + asz > pc:
        return ("ambiguous", f"source declared extent 0x{av:X}+0x{asz:X} overlaps "
                             f"the successor PC (extent contradiction)")
    if not same_side:
        return ("absent", "no symbols.csv region begins at the successor PC "
                          "(extent gap beyond declared corpus): future lift wave")
    tn, tv, tsz = sorted(same_side)[0]
    return ("link", (tn, tv, tsz))


report = {"sites_examined": {}, "linked": [], "skipped_already_restored": [],
          "restored_by_transform": [], "artifact_tokened_shapes": [],
          "shell_blocked": [], "ambiguous_declined": []}
planned_links = {}


_bm_owned_resolved = None
def _resolve_bm_owned():
    # [regenCorrectedElf] VA-keyed resolution: in the corrected-ELF naming
    # era the guest_proc0_80000* heads carry campaign names
    # (exception_vector_install_entry, k0_load_80000020, ...); the frozen
    # (fn,pc) pairs must resolve through the emitted symbols' head VAs
    # (hex-suffix VA law) or bn253 would link BM-owned seams itself and
    # bm252 would double-seat them. Exact-name eras pass through untouched.
    global _bm_owned_resolved
    if _bm_owned_resolved is None:
        out = set()
        for fn, pc in BM_OWNED_EDGES:
            if fn in by_name:
                out.add((fn, pc)); continue
            suf = re.search(r'_([0-9A-Fa-f]{8})$', fn)
            if suf:
                v0 = int(suf.group(1), 16)
                for cand in (v0, v0 - 0x40000000):
                    for nm in starts.get(cand, []):
                        out.add((nm, pc))
            out.add((fn, pc))
        _bm_owned_resolved = out
    return _bm_owned_resolved


def owned_skip(fn, pc):
    return a.pipeline and (fn, pc) in _resolve_bm_owned()


def token_bucket(rec, joined):
    """Skips split honestly: edges materialized BY OUR TRANSFORM FAMILY vs shapes
    that were native lowerings all along (census grammar noise)."""
    if "IJIM_TAIL_EDGE" in joined or "IJIM_TAIL_CONTIG" in joined \
            or "[bm252-seam]" in joined or MARK in joined:
        report["restored_by_transform"].append(dict(
            rec, reason="edge already materialized by tj16/bm252/bn253 transform "
                        "family (post-cure form detected-and-skipped)"))
    else:
        report["artifact_tokened_shapes"].append(dict(
            rec, reason="cluster carries a native terminator (return/goto/LOOKUP/"
                        "raise): census-grammar artifact, edge satisfied as emitted"))


for st, en in bounds:
    fname = FUNC.match(lines[st]).group(1)
    pcs, last_line_for_pc, sites = [], {}, []
    i = st
    while i < en:
        m = INSTR.match(lines[i])
        if not m:
            i += 1
            continue
        pc, mnem, rest = int(m.group(1), 16), m.group(2), m.group(3)
        pcs.append((pc, mnem))
        # [ftfix1-fallthrough] LAST occurrence wins (was setdefault/first):
        # shared-delay-slot PCs are annotated twice (jr-delay copy + label
        # copy, e.g. rle_zero_fill_writer 0x41009338); first-occurrence
        # anchoring read the jr cluster's `return;` as the body's tail and hid
        # the reachable label-segment fall-through at textual end.
        last_line_for_pc[pc] = i
        tm = re.search(r"L_([0-9A-Fa-f]{8})", rest)
        tgt = int(tm.group(1), 16) if tm else None
        j, cluster, hit_bodyend = i + 1, [], False
        bpc = "%08X" % (pc + 4)
        while j < en:
            if FUNC.match(lines[j]):
                break
            m2 = INSTR.match(lines[j])
            if m2:
                if m2.group(1).upper() == bpc or m2.group(2) == "nop":
                    j += 1
                    continue
                break
            s = lines[j].strip()
            if s.endswith(";}"):
                hit_bodyend = True
                cluster.append(s)
                break
            if s:
                cluster.append(s)
            j += 1
        bt = "\n".join(cluster)
        cls = None
        if "goto L_" in bt:
            cls = "GOTO"
        elif "LOOKUP_FUNC" in bt:
            cls = "LOOKUP"
        elif "switch (jr_addend" in bt or re.search(r"\nswitch \(", bt):
            cls = "SWITCH"
        elif "recomp_cp0_eret" in bt:
            cls = "ERET"
        elif re.search(r"[A-Za-z_][A-Za-z0-9_]*\(rdram(,\s*ctx)?\);", bt):
            cls = ("TAILCALL" if mnem in ("j", "jr") else "COND_TAILCALL")
        elif re.search(r"^\s*return;", bt, re.M):
            cls = "BARE_RETURN"
        elif hit_bodyend:
            cls = "EMPTY_TAKEN"
        else:
            cls = "FALLTHRU_SEQ"
        if mnem in DIRBR or (mnem == "jr" and "$ra" not in rest):
            if cls in ("BARE_RETURN", "EMPTY_TAKEN", "FALLTHRU_SEQ"):
                sites.append({"cls": cls, "pc": pc, "mnem": mnem, "tgt": tgt,
                              "cluster": cluster, "bodyend": hit_bodyend})
        i += 1

    # ---------------- branch-site adjudication --------------------------------
    truncated_branch_clean = False   # clean lost-edge cluster reaching body end
    for s in sites:
        report["sites_examined"][s["cls"]] = \
            report["sites_examined"].get(s["cls"], 0) + 1
        joined = "\n".join(s["cluster"])
        strict = bool(STRICT_TERM.search(joined))
        rec_base = {"class": s["cls"], "fn": fname, "pc": "0x%08X" % s["pc"]}
        if owned_skip(fname, s["tgt"] or -1):
            report["skipped_already_restored"].append(dict(
                rec_base, cont="0x%08X" % s["tgt"],
                reason="edge owned by later stage seam_bridge_bm252.py (#8): "
                       "detected-and-skipped pre-cure, never double-linked"))
            continue
        if strict:
            token_bucket(rec_base, joined)
            continue
        if s["mnem"] == "jr":
            report["ambiguous_declined"].append(dict(
                rec_base,
                reason="indirect register jump with unmaterialized taken edge: "
                       "successor PC is data-dependent, no static adjacency law "
                       "(LOOKUP/tj16 pattern-A territory)"))
            continue
        if s["cls"] == "BARE_RETURN":
            report["ambiguous_declined"].append(dict(
                rec_base, target=s["tgt"] and "0x%08X" % s["tgt"],
                reason="lost taken edge materialized as bare host return; RET-fold/"
                       "alias-ownership laws govern (never append over a live return)"))
            continue
        if not s["bodyend"]:
            report["ambiguous_declined"].append(dict(
                rec_base, target=s["tgt"] and "0x%08X" % s["tgt"],
                reason="mid-unit lost taken edge: an appended transfer would destroy "
                       "the live not-taken arm that continues inside the body"))
            continue
        truncated_branch_clean = True
        if s["mnem"] not in ("j", "b") or s["tgt"] is None:
            report["ambiguous_declined"].append(dict(
                rec_base, target=s["tgt"] and "0x%08X" % s["tgt"],
                reason="DUAL-SUCCESSOR conditional branch at unit truncation: one "
                       "appended transfer cannot express taken+fallthrough without "
                       "re-decoding the condition (Rung-3 forbidden)"))
            continue
        kind, payload = resolve_successor(fname, s["tgt"])
        if kind != "link":
            entry = dict(rec_base, target="0x%08X" % s["tgt"], reason=str(payload))
            (report["shell_blocked"] if kind == "shell" else
             report["ambiguous_declined"]).append(entry)
            continue
        tn, tv, tsz = payload
        planned_links.setdefault(fname, []).append(
            (s["tgt"], "%s@0x%08X" % (s["cls"], s["pc"]),
             "unconditional %s truncated at extent end -> %s owns 0x%08X "
             "(vram 0x%X size 0x%X)" % (s["mnem"], tn, tv, tsz)))

    # ---------------- FALLOUT / WALK-OFF body check ----------------------------
    # Family parity law: EXACTLY the bare_return_census WALK-OFF set — bodies whose
    # final-cluster carries none of the NAIVE token set {return;,goto ,LOOKUP_FUNC,
    # recomp_cp0_eret,(rdram[,ctx]);,raise}. Transform-inserted edges (IJIM_TAIL_EDGE)
    # are invisible to that naive set by design, so post-cure tails STAY in family
    # scope where strict-token recognition detects-and-skips them.
    CENSUS_NAIVE = re.compile(r"return;|goto |LOOKUP_FUNC|recomp_cp0_eret|"
                              r"\(rdram(,\s*ctx)?\);|raise")
    if pcs and not truncated_branch_clean:
        mx, mx_mnem = max(pcs)
        li = last_line_for_pc[mx]
        tb = "\n".join(l.strip() for l in lines[li + 1:en]
                       if INSTR.match(l) is None)
        prev = [k for k in range(st, en) if INSTR.match(lines[k]) and k < li]
        win_words = "\n".join(lines[(prev[-1] if prev else st):en])
        cont = mx + 4
        rec_f = {"class": "FALLOUT", "fn": fname, "cont": "0x%08X" % cont}
        if CENSUS_NAIVE.search(tb):
            pass   # outside the measured walk-off family (instrument parity)
        else:
            report["sites_examined"]["FALLOUT"] = \
                report["sites_examined"].get("FALLOUT", 0) + 1
            if mx_mnem in TRANSFER_MNEMS or STRICT_TERM.search(tb):
                token_bucket(rec_f, tb)  # transform-family edge or break/transfer tail
            elif ERET_BREAK.search(win_words):
                report["ambiguous_declined"].append(dict(
                    rec_f, reason="ERET/BREAK WINDOW LAW: final clusters contain an "
                                  "exception-return/trap word; hardware leaves via "
                                  "EPC/vector — hook contract owns the transfer"))
            else:
                if owned_skip(fname, cont):
                    report["skipped_already_restored"].append(dict(
                        rec_f, reason="edge owned by later stage seam_bridge_bm252.py "
                                      "(#8): detected-and-skipped pre-cure, never "
                                      "double-linked"))
                    continue
                kind, payload = resolve_successor(fname, cont)
                if kind == "shell":
                    report["shell_blocked"].append(dict(
                        rec_f, target=payload,
                        reason="continuation-PC owner has NO faithful body "
                               "(refusal-shell/handoff class): NEVER link into a "
                               "shell — reported for a future lift wave"))
                    continue
                if kind != "link":
                    report["ambiguous_declined"].append(dict(rec_f, reason=payload))
                    continue
                tn, tv, tsz = payload
                planned_links.setdefault(fname, []).append(
                    (cont, "FALLOUT@0x%08X" % mx,
                     "walk-off past truncated unit tail; ROM word 0x%08X lives in "
                     "%s (vram 0x%X size 0x%X)" % (cont, tn, tv, tsz), tn))

# ---------------- dedupe + own-marker idempotence ------------------------------
final_links = {}
for fn, lst in sorted(planned_links.items()):
    keep = []
    seen = set()
    for pc, tag, why, tn in lst:
        if pc in seen:
            continue
        seen.add(pc)
        stmt_probe = "IJIM_TAIL_EDGE_PC(0X%08Xu); /*%s" % (pc, MARK)
        # [cr517-contig] returnTailFixCR517 (owner ruling 2026-11-27): ROM-
        # adjacent walk-off edges onto statically-known contiguous islands are
        # authored as DIRECT C CALL + return; the materialized-state safe twin
        # scripts/exec_lane/contig_tail_cr517.py converts legacy edge lines with
        # identical guards; recognize both shapes as already restored.
        contig_probe = "IJIM_TAIL_CONTIG(0X%08Xu," % pc
        if stmt_probe in body_of[fn] or contig_probe in body_of[fn]:
            report["skipped_already_restored"].append({
                "class": "APPLIED", "fn": fn, "cont": "0x%08X" % pc,
                "reason": "[bn253-fallthrough] edge already present as "
                          "IJIM_TAIL_EDGE_PC or [cr517-contig] direct-call form "
                          "(idempotent rerun)"})
            continue
        keep.append((pc, tag, why, tn))
    if keep:
        final_links[fn] = keep

report["linked"] = [{"fn": fn, "target": "0x%08X" % pc, "site": tag}
                    for fn, lst in sorted(final_links.items())
                    for pc, tag, _w, _tn in lst]
n_linked = len(report["linked"])
report["counts"] = {
    "sites_examined_by_class": dict(sorted(report["sites_examined"].items())),
    "linked": n_linked,
    "bodies_touched": len(final_links),
    "skipped_already_restored": len(report["skipped_already_restored"]),
    "restored_by_transform": len(report["restored_by_transform"]),
    "artifact_tokened_shapes": len(report["artifact_tokened_shapes"]),
    "shell_blocked": len(report["shell_blocked"]),
    "ambiguous_declined": len(report["ambiguous_declined"]),
}


def dump_report():
    if a.report:
        json.dump(report, open(a.report, "w"), indent=1)


if a.check or a.dry:
    ok = True
    if a.check and n_linked != 0:
        print("[bn253-fallthrough --check] FAIL: %d linkable edges remain:\n%s"
              % (n_linked, json.dumps(report["linked"], indent=1)))
        ok = False
    dump_report()
    print(json.dumps(report["counts"]))
    print(f"[bn253-fallthrough {'--check' if a.check else '--dry'}] sites="
          f"{sum(report['sites_examined'].values())} would_link={n_linked} "
          f"restored={len(report['skipped_already_restored'])} "
          f"shell_blocked={len(report['shell_blocked'])} declined="
          f"{len(report['ambiguous_declined'])}")
    sys.exit(0 if ok else 1)

# ---------------- apply ---------------------------------------------------------
out_lines = list(lines)
insertions = []
for fn, lst in sorted(final_links.items()):
    st, en = span_of[fn]
    close_i = None
    for k in range(en - 1, st, -1):
        s = lines[k].strip()
        if s == "" or s.startswith("//") or s.startswith("/*") or s.startswith("*"):
            continue          # inter-function disclosure banners / blank padding
        if s in (";}", "}"):
            close_i = k
        break                 # first structural line decides: closer or anchor drift
    if close_i is None:
        refuse(f"{fn}: cannot locate terminating ';}}'/'}}' line (anchor drift)")
    # [cr517] returnTailFixCR517 owner ruling 2026-11-27 PART A: walk-off
    # edges onto STATICALLY-KNOWN ROM-CONTIGUOUS islands (target == source
    # extent end == last fetched word + 4; FALLOUT sites are adjacency by
    # construction) are authored as a DIRECT HOST C CALL + return; keeping
    # the host C call stack intact (runtime law: src/exec_core/ijim_exec_tramp.c
    # ijim_exec_tail_contig). Branch-site (non-adjacent) edges keep the
    # drain-handing IJIM_TAIL_EDGE_PC form. The visible return; keeps every
    # downstream terminator recognizer green (identical to a native tail).
    av = by_name[fn][0]
    # body last decoded word for the adjacency guard (measured, not assumed)
    body_pcs = [int(m.group(1), 16) for l in body_of[fn].split("\n")
                for m in [INSTR.match(l)] if m]
    stmts = []
    for pc, tag, why, tn in lst:
        if body_pcs and pc == max(body_pcs) + 4:
            stmts.append("    IJIM_TAIL_CONTIG(0X%08Xu, %s, 0x%08Xu); /*%s %s -> "
                         "0x%08X: %s [cr517-contig]*/\n    return;"
                         % (pc, tn, av, MARK, tag, pc, why))
        else:
            stmts.append("    IJIM_TAIL_EDGE_PC(0X%08Xu); /*%s %s -> 0x%08X: %s*/"
                         % (pc, MARK, tag, pc, why))
    insertions.append((close_i, "\n".join(stmts)))
if not insertions:
    if a.pipeline:
        refuse("zero linkable candidates from fresh emit — census family vanished "
               "(emit/grammar drift signal, tj16 precedent)")
    print("[bn253-fallthrough] applied: IDEMPOTENT NO-OP")
else:
    for ci, text in sorted(insertions, reverse=True):
        out_lines.insert(ci, text)
    new = "\n".join(out_lines)
    open(game_path, "w").write(new)
    print(f"[bn253-fallthrough] applied bodies={len(insertions)} edges={n_linked} "
          f"markers_now_in_file={new.count(MARK)}")
dump_report()
print(json.dumps(report["counts"]))
