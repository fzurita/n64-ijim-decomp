#!/usr/bin/env python3
"""Repair overlay mid-function split seams in gen/recomp/ijim_game.c.

Why: Symbol splitting at ovl_island_* cut two RS3D overlay functions
(`guest_raw1_8109e438 -> ovl_island_4109e594` and
`inv_menu_process -> ovl_island_4100c8b8`) mid-body and mid-switch:
1. fallthrough_bridge_bn253.py skipped >=0x41000000 bodies, leaving `0x4109E590`
   and `0x4100C8B4` walking off the end of C functions without running their
   continuation or epilogue (`addiu $sp,$sp,0x78` / callee-saved restores).
2. The split switch tables (`0x4109E534` / `0x410BC900` and `0x4100C490` /
   `0x410B53A0`) only emitted cases whose targets stayed before the split PC,
   sending all remaining valid cases to `switch_error`.
"""
import argparse
import csv
import os
import re
import sys

MARK_FT = "[ovl-split-fallthrough]"
MARK_SW = "[ovl-split-switch]"

GR_SWITCH_CASES = [
    (1, 0x4109E5CC),
    (2, 0x4109E7E0),
    (3, 0x4109E884),
    (4, 0x4109EAB8),
    (5, 0x4109F0A0),
    (6, 0x4109EBA4),
    (7, 0x4109EDDC),
    (8, 0x4109EF88),
    (9, 0x4109EEA4),
    (10, 0x4109F12C),
    (11, 0x4109F2B8),
    (12, 0x4109F1C4),
]

SC_SPLIT_BODIES = [
    "inv_menu_process",
    "resume_site_4100C328",
    "cu17_anchor_4100C2F8",
    "cu17_anchor_4100C310",
    "cu17_anchor_4100C33C",
    "cu17_anchor_4100C368",
    "cu17_anchor_4100C398",
    "cu17_anchor_4100C464",
    "cu17_anchor_4100C53C",
    "cu17_anchor_4100C5F8",
    "cu17_anchor_4100C6A0",
]

FUNC_RE = re.compile(r"^RECOMP_FUNC void ([A-Za-z0-9_]+)\(uint8_t\* rdram")


def load_sym_heads(sym_path):
    heads = {}
    with open(sym_path, encoding="utf-8") as f:
        for row in csv.DictReader(f):
            heads[row["name"]] = int(row["vram"], 16)
    return heads


def load_sym_by_va(sym_path):
    """VA -> elf_sym name [regenNewElf VA-keyed resolution]: head-VA identity
    is era-invariant, ELF names are not. elf_sym rows preferred; any other
    origin only fills a VA with no elf_sym row. First row wins per VA within
    the preferred class (symbols.csv is emitted in deterministic order)."""
    by_va, loose = {}, {}
    with open(sym_path, encoding="utf-8") as f:
        for row in csv.DictReader(f):
            va = int(row["vram"], 16)
            if row.get("origin") == "elf_sym":
                by_va.setdefault(va, row["name"])
            else:
                loose.setdefault(va, row["name"])
    for va, nm in loose.items():
        by_va.setdefault(va, nm)
    return by_va


def has_ann(body_lines, pc):
    pat = re.compile(rf"^\s*//\s*0x{pc:08X}:", re.I)
    return any(pat.match(l) for l in body_lines)


def body_spans(lines):
    spans = {}
    starts = [(m.group(1), i) for i, l in enumerate(lines) if (m := FUNC_RE.match(l))]
    for idx, (nm, st) in enumerate(starts):
        lim = starts[idx + 1][1] if idx + 1 < len(starts) else len(lines)
        en = next((j for j in range(lim - 1, st, -1) if lines[j].rstrip() in (";}", "}")), None)
        if en is None:
            raise RuntimeError(f"missing closing brace for {nm}")
        spans[nm] = (st, en)
    return spans


def ensure_label(body_lines, pc):
    lbl = f"L_{pc:08X}:"
    if any(l.strip() == lbl for l in body_lines):
        return False
    pat = re.compile(rf"^\s*//\s*0x{pc:08X}:", re.I)
    for i, l in enumerate(body_lines):
        if pat.match(l):
            # Keep block-charge lines directly preceding the first comment if right above?
            # Never split `// 0xPC:` from its statement; inserting the label directly before
            # `// 0xPC:` is valid C anywhere inside a function body (not in a decl).
            body_lines.insert(i, lbl)
            return True
    raise RuntimeError(f"missing comment // 0x{pc:08X}: for label {lbl}")


def inject_prologue_dispatch(body_lines, entries):
    want_pcs = [pc for pc in entries if not any(f"ijim_resume_target == 0x{pc:08X}u" in l for l in body_lines)]
    if not want_pcs:
        return False
    # Place right before the first `ijim_cpu_block_charge` in the body.
    ins = next(i for i, l in enumerate(body_lines) if "ijim_cpu_block_charge(" in l)
    add = ["    extern uint32_t ijim_resume_target;"]
    for pc in want_pcs:
        add.append(
            f"    if (ijim_resume_target == 0x{pc:08X}u) {{ "
            f"ijim_resume_target = 0u; goto L_{pc:08X}; }}   /* {MARK_SW} */"
        )
    body_lines[ins:ins] = add
    return True


def patch_fallthrough(body_lines, last_pc, target_pc, target_fn, caller_head):
    if any(MARK_FT in l for l in body_lines):
        return False
    if not any(re.match(rf"^\s*//\s*0x{last_pc:08X}:", l, re.I) for l in body_lines[-8:]):
        raise RuntimeError(f"expected final insn 0x{last_pc:08X} near tail, got {body_lines[-5:]}")
    body_lines[-1:-1] = [
        f"    IJIM_TAIL_CONTIG(0X{target_pc:08X}u, {target_fn}, 0x{caller_head:08X}u); /*{MARK_FT}*/",
        "    return;",
    ]
    return True


def patch_switch(body_lines, switch_pc, tbl_pc, new_case_lines):
    sentinel = f"default: switch_error(__func__, 0x{switch_pc:08X}, 0x{tbl_pc:08X});"
    idx = next((i for i, l in enumerate(body_lines) if sentinel in l), None)
    if idx is None:
        return False
    if any(MARK_SW in l for l in body_lines[max(0, idx - 20):idx]):
        return False
    body_lines[idx:idx] = new_case_lines
    return True


def transform(lines, heads, check_only=False, by_va=None):
    spans = body_spans(lines)
    changed = False
    by_va = by_va or {}

    def resolve(hist_name, head_va):
        """Era-generic body resolution [regenNewElf]: historical name first
        (frozen era byte-identical path), else the symbols.csv name seated
        at the same head VA (new naming era), else None."""
        if hist_name in spans:
            return hist_name
        alt = by_va.get(head_va)
        if alt is not None and alt in spans:
            return alt
        return None

    def edit_body(fn, fn_edit):
        nonlocal lines, spans, changed
        if fn is None or fn not in spans:
            return
        st, en = spans[fn]
        bl = lines[st:en + 1]
        if fn_edit(bl):
            changed = True
            if not check_only:
                lines[st:en + 1] = bl
                spans = body_spans(lines)

    # 1. ovl_island_4109e594 labels + prologue dispatch for guest_raw1_8109e438 cases 1..12
    def edit_gr_island(bl):
        c = False
        for _, pc in GR_SWITCH_CASES:
            c |= ensure_label(bl, pc)
        c |= inject_prologue_dispatch(bl, [pc for _, pc in GR_SWITCH_CASES])
        return c

    # [regenNewElf] island existence + healed-seam law: in eras where the
    # parent ELF extent already covers the island head, no island body is
    # emitted and the seam is healed by construction — verified by the
    # island-head word ann living INSIDE the parent body. Missing island +
    # unhealed parent = loud refusal (never a silent skip).
    gr_island_name = resolve("ovl_island_4109e594", 0x4109E594)
    sc_island_name = resolve("ovl_island_4100c8b8", 0x4100C8B8)
    gr_parent_name = resolve("guest_raw1_8109e438", 0x4109E438)

    def healed(parent_name, island_head_pc):
        if parent_name is None or parent_name not in spans:
            return False
        st, en = spans[parent_name]
        return has_ann(lines[st:en + 1], island_head_pc)

    # 2. guest_raw1_8109e438 switch cases 1..12 + 0x4109E590 fallthrough
    def edit_gr(bl):
        head = heads.get(gr_parent_name, 0x4109E438)
        if gr_island_name is None:
            if not has_ann(bl, 0x4109E594):
                raise RuntimeError(
                    "GR seam unhealed: no ovl_island_4109e594 body and parent "
                    "body lacks // 0x4109E594: word (refusing silent skip)")
            return False   # healed: switch/fallthrough already in-parent
        cases = [
            f"        case {k}: IJIM_TAIL_CONTIG_AT(0X{pc:08X}u, 0X4109E594u, "
            f"{gr_island_name}, 0x{head:08X}u); return; /*{MARK_SW}*/"
            for k, pc in GR_SWITCH_CASES
        ]
        c = patch_switch(bl, 0x4109E534, 0x410BC900, cases)
        c |= patch_fallthrough(bl, 0x4109E590, 0x4109E594, gr_island_name, head)
        return c

    # 3. ovl_island_4100c8b8 label + prologue dispatch for inv_menu_process case 2 (0x4100CCAC)
    def edit_sc_island(bl):
        c = ensure_label(bl, 0x4100CCAC)
        c |= inject_prologue_dispatch(bl, [0x4100CCAC])
        return c

    if gr_island_name is not None:
        edit_body(gr_island_name, edit_gr_island)
    elif not healed(gr_parent_name, 0x4109E594):
        raise RuntimeError(
            "GR seam: island body absent and parent extent does not cover "
            "0x4109E594 (refusing silent skip)")
    edit_body(gr_parent_name, edit_gr)
    sc_parent_name = resolve("inv_menu_process", 0x4100C130)
    if sc_island_name is not None:
        edit_body(sc_island_name, edit_sc_island)
    elif not healed(sc_parent_name, 0x4100C8B8):
        raise RuntimeError(
            "SC seam: island body absent and inv_menu_process extent does "
            "not cover 0x4100C8B8 (refusing silent skip)")
    else:
        # [regenNewElf] healed parent receives the island's seam duties:
        # labels + prologue dispatch for the island head and case-2 target,
        # so truncated slice copies can contig into the parent body.
        def edit_sc_parent(bl):
            c = False
            for pc_ in (0x4100C8B8, 0x4100CCAC):
                if has_ann(bl, pc_):
                    c |= ensure_label(bl, pc_)
            c |= inject_prologue_dispatch(bl, [0x4100C8B8, 0x4100CCAC])
            return c
        edit_body(sc_parent_name, edit_sc_parent)

    # 4. inv_menu_process + slice aliases
    for fn in SC_SPLIT_BODIES:
        if fn not in spans:
            continue
        def edit_sc(bl, fname=fn):
            head = heads[fname]
            target_fn = sc_island_name
            if sc_island_name is None:
                # [regenNewElf] healed era: a copy carrying the 0x4100C8B8
                # word needs nothing; a truncated slice bridges into the
                # healed parent (labels+dispatch seated above).
                if has_ann(bl, 0x4100C8B8):
                    return False
                target_fn = sc_parent_name
                if target_fn is None:
                    raise RuntimeError(
                        f"SC seam unhealed in {fname}: no island body, no "
                        "parent body, copy lacks // 0x4100C8B8: word")
            c = patch_fallthrough(bl, 0x4100C8B4, 0x4100C8B8, target_fn, head)
            if any(f"switch_error(__func__, 0x4100C490, 0x410B53A0)" in l for l in bl):
                c |= ensure_label(bl, 0x4100C498)
                c |= ensure_label(bl, 0x4100C504)
                cases = [
                    f"        case 2: IJIM_TAIL_CONTIG_AT(0X4100CCACu, 0X4100C8B8u, "
                    f"{target_fn}, 0x{head:08X}u); return; /*{MARK_SW}*/",
                    f"        case 3: goto L_4100C498; break; /*{MARK_SW}*/",
                    f"        case 4: goto L_4100C504; break; /*{MARK_SW}*/",
                ]
                c |= patch_switch(bl, 0x4100C490, 0x410B53A0, cases)
            return c
        edit_body(fn, edit_sc)

    return changed


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
    ap.add_argument("--symbols", default=None)
    mode = ap.add_mutually_exclusive_group(required=True)
    mode.add_argument("--apply", action="store_true")
    mode.add_argument("--check", action="store_true")
    args = ap.parse_args()

    sym_path = args.symbols or os.path.join(os.path.dirname(os.path.abspath(args.game_c)), "symbols.csv")
    heads = load_sym_heads(sym_path)
    txt = open(args.game_c, encoding="utf-8").read()
    lines = txt.split("\n")

    needs = transform(lines, heads, check_only=args.check,
                      by_va=load_sym_by_va(sym_path))
    if args.check:
        if needs:
            print("[ovl-split-bridge --check] FAIL: unbridged overlay split seams remain", file=sys.stderr)
            return 1
        print("[ovl-split-bridge --check] GREEN")
        return 0
    if not needs:
        print("[ovl-split-bridge --apply] ALREADY BRIDGED (no-op)")
        return 0
    tmp = args.game_c + ".ovlsplit.tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    os.replace(tmp, args.game_c)
    print("[ovl-split-bridge --apply] APPLIED cleanly")
    return 0


if __name__ == "__main__":
    sys.exit(main())
