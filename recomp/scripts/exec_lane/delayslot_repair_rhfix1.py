#!/usr/bin/env python3
"""[rhfix1-delayslot] delay-slot execution-coverage repair (recompHazardFix).

Proven by recompHazardAudit (FINDINGS.md §2.2, hazard1_delayslot_clobbers.csv):
18 bodies skip a guest delay slot on one (or both) paths, plus 1 c.nge.s site
whose emission (clt) diverges from Ares FC_NGE_S on NaN operands only.

  Class A (12 bodies): resume_site_* synthetic-split shells at EOF emit
    `if (cond) { IJIM_TAIL_EDGE_PC(tgt); } IJIM_TAIL_CONTIG(delay_pc,...); return;`
    with NO delay statement inside the if, so the taken edge (noreturn
    ijim_exec_tail_edge) never executes the delay instruction, while the
    fallthrough contig executes it as the next extent's entry. Fix: insert the
    delay STATEMENT (block-comment marked, no new `// 0xPC:` instruction
    comment, no block charge -> ax237 census invariant untouched) inside the
    if-block before IJIM_TAIL_EDGE_PC, mirroring the main-body emission shape
    (e.g. dl_chunk_pop gen L335359-335368 carries charge+ann+stmt copies).
  Class A' (1 of the 12): resume_site_40020C60 additionally lacks ANY
    fallthrough edge (function ends after the if). Fix adds
    IJIM_TAIL_CONTIG(0X40020C84u, resume_site_40020C84, 0x40020C60u); return;
    (resume_site_40020C84 is declared in gen/recomp/funcs.h and defined in
    ijim_game.c, verified by the shards compiling).
  Class B (6 bodies): terminal `jr $ra` immediately followed by `return;`
    with the delay slot materialized only in a continuation clone. Fix:
    insert the delay statement before `return;`. For the four cu17_anchor
    bodies the historical [bbn875-termjr-sp] two-line form is used (bbn875
    skips anchor bodies by law, so its --expect census is unchanged); for the
    two non-anchor bodies the [rhfix1-delayslot] marker is used (the bbn875
    marker there would trip bbn875's quad validator on --check).
  Class C (1 site): `c.nge.s` emission swapped clt_s -> cnge_s (contract
    helper ijim_cop1_cnge_s; Ares FC_NGE_S interpreter-fpu.cpp:571-574 +
    XORDERED :514-527).

Idempotent: a site already carrying its marker is a NO-OP. Fail-closed:
every site is located by (function name, exact instruction-comment line);
zero or multiple matches refuse rc=2 without writing. Seat: AFTER
terminal_jr_sp_restore_bbn875.py in regen_pipeline.sh (final corpus text).
--check recomputes all 19 sites and exits RED(1) on any missing/bare site.
"""
import argparse, re, sys

MARK = "[rhfix1-delayslot]"

# (func, branch_pc, delay_pc, delay_text, stmt)
COND_SITES = [
    ("resume_site_400063E0", 0x40006450, 0x40006454, "addu $v0, $s1, $zero",
     "ctx->r2 = ADD32(ctx->r17, 0);"),
    ("resume_site_40006408", 0x40006450, 0x40006454, "addu $v0, $s1, $zero",
     "ctx->r2 = ADD32(ctx->r17, 0);"),
    ("resume_site_400073F0", 0x40007584, 0x40007588, "sw $v1, 0x0($a1)",
     "ijim_exec_st32((ctx->r5) + (0X0), (ctx->r3));"),
    ("resume_site_400074C8", 0x40007584, 0x40007588, "sw $v1, 0x0($a1)",
     "ijim_exec_st32((ctx->r5) + (0X0), (ctx->r3));"),
    ("resume_site_400076C8", 0x40007EFC, 0x40007F00, "sw $a0, 0x5C($sp)",
     "ijim_exec_st32((ctx->r29) + (0X5C), (ctx->r4));"),
    ("resume_site_4000779C", 0x40007EFC, 0x40007F00, "sw $a0, 0x5C($sp)",
     "ijim_exec_st32((ctx->r29) + (0X5C), (ctx->r4));"),
    ("resume_site_40007884", 0x40007EFC, 0x40007F00, "sw $a0, 0x5C($sp)",
     "ijim_exec_st32((ctx->r29) + (0X5C), (ctx->r4));"),
    ("resume_site_40007944", 0x40007EFC, 0x40007F00, "sw $a0, 0x5C($sp)",
     "ijim_exec_st32((ctx->r29) + (0X5C), (ctx->r4));"),
    ("resume_site_40007A48", 0x40007EFC, 0x40007F00, "sw $a0, 0x5C($sp)",
     "ijim_exec_st32((ctx->r29) + (0X5C), (ctx->r4));"),
    ("resume_site_40009648", 0x40009994, 0x40009998, "sw $a0, 0x14($sp)",
     "ijim_exec_st32((ctx->r29) + (0X14), (ctx->r4));"),
    ("resume_site_4000AB84", 0x4000ABD0, 0x4000ABD4, "sh $zero, 0x2($v0)",
     "MEM_H(0X2, ctx->r2) = 0;"),
    ("resume_site_40020C60", 0x40020C80, 0x40020C84, "addiu $t0, $t0, 0x2",
     "ctx->r8 = ADD32(ctx->r8, 0X2);"),
]
FALLTHROUGH_SITE = ("resume_site_40020C60", 0x40020C84,
                    "IJIM_TAIL_CONTIG(0X40020C84u, resume_site_40020C84, 0x40020C60u); /*[rhfix1-fallthrough]*/")

# (func, jr_pc, delay_pc, delay_text, stmt, use_bbn875_form, imm_dec)
JR_SITES = [
    ("ovl_island_41092558", 0x4109259C, 0x410925A0, "addu $v0, $zero, $zero",
     "ctx->r2 = ADD32(0, 0);", False, 0),
    ("guest_raw1_81039198", 0x410391D8, 0x410391DC, "addu $v0, $zero, $zero",
     "ctx->r2 = ADD32(0, 0);", False, 0),
    ("cu17_anchor_410199EC", 0x41019AFC, 0x41019B00, "addiu $sp, $sp, 0x38",
     "ctx->r29 = ADD32(ctx->r29, 0X38);", True, 56),
    ("cu17_anchor_41019A2C", 0x41019AFC, 0x41019B00, "addiu $sp, $sp, 0x38",
     "ctx->r29 = ADD32(ctx->r29, 0X38);", True, 56),
    ("cu17_anchor_41019D28", 0x41019DAC, 0x41019DB0, "addiu $sp, $sp, 0x28",
     "ctx->r29 = ADD32(ctx->r29, 0X28);", True, 40),
    ("cu17_anchor_4101DA18", 0x4101DB38, 0x4101DB3C, "addiu $sp, $sp, 0x30",
     "ctx->r29 = ADD32(ctx->r29, 0X30);", True, 48),
]
CNGE_SITE = ("ovl_island_41029e84", 0x4102A288)

FUNC_RE = re.compile(r"^RECOMP_FUNC void (\w+)\(")


def func_range(lines, name):
    hits = [i for i, l in enumerate(lines) if FUNC_RE.match(l)
            and FUNC_RE.match(l).group(1) == name]
    if len(hits) != 1:
        return None, hits
    s = hits[0]
    e = next((i for i in range(s + 1, len(lines)) if FUNC_RE.match(lines[i])),
             len(lines))
    return (s, e), hits


def _head_vas_from_name(name):
    """Candidate head VAs embedded in a historical body name [regenNewElf]:
    trailing hex may already be a VA (ovl_island_41092558) or a guest VA in
    the 0x8....... band (guest_raw1_81039198 -> 0x41039198)."""
    m = re.search(r"_([0-9A-Fa-f]{8})$", name)
    if not m:
        return []
    v = int(m.group(1), 16)
    out = [v]
    if v >= 0x80000000:
        out.append(v - 0x40000000)
    return out


def func_range_va(lines, name):
    """VA-keyed fallback [regenNewElf]: when the historical name is absent
    (ELF naming-era rename at the same head VA), locate the body whose FIRST
    block-charge line names the head VA. Era-generic: on the old era the
    name path hits first and this never runs; on any era the charge-head
    identity is the guest-address truth. Fail-closed (None) unless exactly
    one body matches."""
    for head in _head_vas_from_name(name):
        hits = []
        for i, l in enumerate(lines):
            m = FUNC_RE.match(l)
            if not m:
                continue
            for j in range(i + 1, min(i + 41, len(lines))):
                if FUNC_RE.match(lines[j]):
                    break
                cm = re.search(
                    r"ijim_cpu_block_charge\(\d+u,\s*0x([0-9A-Fa-f]+)u\)",
                    lines[j])
                if cm:
                    if int(cm.group(1), 16) == head:
                        hits.append(i)
                    break
        if len(hits) == 1:
            s = hits[0]
            e = next((i for i in range(s + 1, len(lines))
                      if FUNC_RE.match(lines[i])), len(lines))
            return (s, e), hits
        if len(hits) > 1:
            return None, hits
    return None, []


def resolve_range(lines, name):
    rng, hits = func_range(lines, name)
    if rng is not None:
        return rng, hits
    if hits:
        return None, hits          # name present but ambiguous: fail-closed
    return func_range_va(lines, name)


def find_ann(lines, rng, pc):
    pat = re.compile(r"(?:^\s*|;\s*)//\s*0x%X:" % pc)
    return [i for i in range(rng[0], rng[1]) if pat.search(lines[i])]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("game_c")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--expect", type=int, default=None)
    a = ap.parse_args()
    if a.apply == a.check:
        sys.exit(f"REFUSE {MARK}: exactly one of --apply/--check required")

    lines = open(a.game_c, errors="replace").read().split("\n")
    inserts = []   # (idx, [new lines], label)
    done, missing, refuses = [], [], []

    for func, bpc, dpc, dtext, stmt in COND_SITES:
        rng, hits = resolve_range(lines, func)
        if rng is None:
            refuses.append(f"{func}: func hits={len(hits)}"); continue
        anns = find_ann(lines, rng, bpc)
        if len(anns) != 1:
            refuses.append(f"{func}: branch ann hits={len(anns)} @0x{bpc:X}"); continue
        i = anns[0]
        window = "\n".join(lines[i:i + 7])
        if MARK in window and f"0x{dpc:X}:" in window:
            done.append(f"{func} cond@0x{bpc:X}"); continue
        if not re.search(r"^\s*if\s*\(", lines[i + 1]) \
                or "IJIM_TAIL_EDGE_PC" not in lines[i + 2] \
                or lines[i + 3].strip() != "}":
            refuses.append(f"{func}: unexpected shell shape after ann"); continue
        new = ("        /* [rhfix1-delayslot] 0x%X: %s */ %s"
               % (dpc, dtext, stmt))
        inserts.append((i + 2, [new], f"{func} cond@0x{bpc:X}"))
        done.append(f"{func} cond@0x{bpc:X} (insert)")

    func, dpc, contig = FALLTHROUGH_SITE
    rng, hits = resolve_range(lines, func)
    if rng is None:
        refuses.append(f"{func}: fallthrough func hits={len(hits)}")
    else:
        anns = find_ann(lines, rng, dpc - 4)
        joined = "\n".join(lines[rng[0]:rng[1]])
        if "[rhfix1-fallthrough]" in joined:
            done.append(f"{func} fallthrough")
        elif len(anns) != 1:
            refuses.append(f"{func}: fallthrough ann hits={len(anns)}")
        else:
            i = anns[0]
            # shape: ann, if{, (rhfix stmt), TAIL_EDGE, } -> insert after }
            j = i + 1
            while j < rng[1] and lines[j].strip() != "}":
                j += 1
            if j >= rng[1] or lines[j + 1].strip() != ";}":
                refuses.append(f"{func}: fallthrough close shape unexpected")
            else:
                inserts.append((j + 1, ["    " + contig, "    return;"],
                                f"{func} fallthrough"))
                done.append(f"{func} fallthrough (insert)")

    for func, jpc, dpc, dtext, stmt, bbn, imm in JR_SITES:
        rng, hits = resolve_range(lines, func)
        if rng is None:
            refuses.append(f"{func}: jr func hits={len(hits)}"); continue
        anns = find_ann(lines, rng, jpc)
        if len(anns) != 1:
            refuses.append(f"{func}: jr ann hits={len(anns)} @0x{jpc:X}"); continue
        i = anns[0]
        window = "\n".join(lines[i:i + 5])
        if MARK in window or ("[bbn875-termjr-sp]" in window and bbn):
            done.append(f"{func} jr@0x{jpc:X}"); continue
        # [regenNewElf] inline-satisfied form: era extents grew over the
        # delay word, so the emitter materialized the delay statement
        # inline (jr comment, delay comment, stmt, return;) -- the delay
        # already executes before the return. Verified by exact stmt text.
        if (lines[i + 1].strip().startswith("//")
                and lines[i + 2].strip() == stmt
                and lines[i + 3].strip() == "return;"):
            done.append(f"{func} jr@0x{jpc:X} (inline)"); continue
        if lines[i + 1].strip() != "return;":
            refuses.append(f"{func}: jr not bare-terminal"); continue
        if bbn:
            new = ["    /* [bbn875-termjr-sp] guest @0x%08X `jr $ra` delay slot"
                   " (@0x%08X addiu $sp,$sp,%d) executes before fetch transfer;"
                   " primary fragment owns the frame restore. */" % (jpc, dpc, imm),
                   "    " + stmt]
        else:
            new = ["    /* [rhfix1-delayslot] 0x%X: %s */ %s" % (dpc, dtext, stmt)]
        inserts.append((i + 1, new, f"{func} jr@0x{jpc:X}"))
        done.append(f"{func} jr@0x{jpc:X} (insert)")

    func, pc = CNGE_SITE
    rng, hits = resolve_range(lines, func)
    if rng is None and not hits:
        # [regenNewElf] absorbed-island fallback: the island fragment head
        # (0x41029E84) may no longer be a body head in a grown parent extent.
        # The c.nge.s site is identified by its own guest PC; accept the
        # enclosing body iff the ann is globally unique (fail-closed else).
        all_anns = find_ann(lines, (0, len(lines)), pc)
        if len(all_anns) == 1:
            ai = all_anns[0]
            hs = [i for i in range(ai + 1)
                  if FUNC_RE.match(lines[i])]
            if hs:
                s = hs[-1]
                e = next((i for i in range(s + 1, len(lines))
                          if FUNC_RE.match(lines[i])), len(lines))
                rng = (s, e)
                func = FUNC_RE.match(lines[s]).group(1)
    if rng is None:
        refuses.append(f"{func}: cnge func hits={len(hits)}")
    else:
        anns = find_ann(lines, rng, pc)
        if len(anns) != 1:
            refuses.append(f"{func}: cnge ann hits={len(anns)}")
        else:
            i = anns[0]
            seg = lines[i:i + 6]
            if any("ijim_cop1_cnge_s" in l for l in seg):
                done.append(f"{func} cnge@0x{pc:X}")
            else:
                for k in range(i, min(i + 6, rng[1])):
                    if "ijim_cop1_clt_s" in lines[k]:
                        lines[k] = lines[k].replace("ijim_cop1_clt_s",
                                                    "ijim_cop1_cnge_s")
                        done.append(f"{func} cnge@0x{pc:X} (swap)")
                        break
                else:
                    refuses.append(f"{func}: cnge clt line not found")

    for r in refuses:
        print(f"{MARK} REFUSE {r}", file=sys.stderr)
    if refuses:
        sys.exit(2)

    n_insert_sites = len(inserts)
    if a.check:
        ok = n_insert_sites == 0 and (a.expect is None or len(done) == a.expect)
        print(f"{MARK} CHECK sites_ok={len(done)} pending_inserts={n_insert_sites}"
              f" expect={a.expect} -> {'GREEN' if ok else 'RED'}")
        sys.exit(0 if ok else 1)

    for idx, new, label in sorted(inserts, reverse=True):
        lines[idx:idx] = new
    open(a.game_c, "w").write("\n".join(lines))
    print(f"{MARK} APPLIED sites={len(done)} inserted_lines={sum(len(n) for _, n, _ in inserts)}"
          f" insert_sites={n_insert_sites}")
    for d in done:
        print(f"  site {d}")


if __name__ == "__main__":
    main()
