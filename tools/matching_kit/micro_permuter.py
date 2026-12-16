#!/usr/bin/env python3
"""micro_permuter.py — Standalone Guided C Micro-Permuter & Beam-Search Hill-Climber.

Applies 34 families of semantics-preserving C-level mutations (local declaration
reordering, temp splitting/inlining, ternary/branch inversion, loop rewrites,
float reassociation/commutation, SSA copy collapse, signed/unsigned cast flips,
8-byte frame nudges, diff-hotspot window targeting, and `PERM_BEGIN`/`PERM_END`
scoped permutations) to crack MIPS register-allocation and scheduling near-misses.

Works standalone on ANY N64 ROM slice, reference `.o`, or target `.s` assembly
using `decomp/tools/sn64_cc_wrap.py` (GCC 2.95.1, IDO 5.3, KMC 2.7.2, etc.).

Examples:
  # Hill-climb a candidate C file against a retail ROM slice:
  python3 tools/matching_kit/micro_permuter.py \
    --cand cand.c --rom game.z64 --offset 0x1000 --size 0x120 \
    --profile gcc2951_w32_o2_r4k_asn64 -I decomp/include \
    --hillclimb 3 --beam 2 --mask-relocs

  # Hill-climb against a reference compiled .o (e.g. from assembled target .s):
  python3 tools/matching_kit/micro_permuter.py \
    --cand cand.c --ref-obj target.o --section .text \
    --profile gcc2951_w32_o2_r4k_asn64 --hillclimb 4 --beam 2
"""

import argparse
import difflib
import os
import re
import struct
import subprocess
import sys
import tempfile
import time

_HERE = os.path.dirname(os.path.abspath(__file__))
_REPO_ROOT = os.path.normpath(os.path.join(_HERE, "..", ".."))
_DECOMP_TOOLS = os.path.join(_REPO_ROOT, "decomp", "tools")
if _DECOMP_TOOLS not in sys.path:
    sys.path.insert(0, _DECOMP_TOOLS)

from sn64_cc_wrap import (  # noqa: E402
    GAS,
    OBJCOPY,
    PROFILES,
    _tool_env,
    compile_c_with_profile,
    count_unreloc_diff_words,
    inspect_obj_text_fast,
    preproc_c_to_i,
)

# Pure-C Law hygiene check (rejects inline asm instructions / fences / asm reg pinning)
_HYGIENE_BANNED_RE = re.compile(
    r"\b(?:__asm__|__asm|asm)\s*(?:volatile\s*)?\(",
    re.MULTILINE,
)

def _split_hdr_and_fn(standalone_c: str):
    """Split standalone C TU into (header_lines_str, sig_str, decl_lines, stmt_lines)."""
    lines = standalone_c.splitlines()
    fn_start = -1
    in_comment = False
    struct_depth = 0
    for i, ln in enumerate(lines):
        s = ln.strip()
        if in_comment:
            if "*/" in s:
                in_comment = False
                s = s.split("*/", 1)[1].strip()
                if not s:
                    continue
            else:
                continue
        while "/*" in s:
            pre, rest = s.split("/*", 1)
            if "*/" in rest:
                s = (pre + " " + rest.split("*/", 1)[1]).strip()
            else:
                in_comment = True
                s = pre.strip()
                break
        if "//" in s:
            s = s.split("//", 1)[0].strip()
        if struct_depth > 0:
            struct_depth += s.count("{") - s.count("}")
            if struct_depth < 0:
                struct_depth = 0
            continue
        if (
            not s
            or s.startswith("typedef ")
            or s.startswith("extern ")
            or s.startswith("#")
            or (s.endswith(";") and "{" not in s)
            or ((s.startswith("struct ") or s.startswith("union ") or s.startswith("enum ")) and s.endswith("};"))
        ):
            continue
        if (s.startswith("struct ") or s.startswith("union ") or s.startswith("enum ")) and "(" not in s:
            struct_depth += s.count("{") - s.count("}")
            if struct_depth > 0 or not s.endswith("};"):
                continue
        fn_start = i
        break
    if fn_start == -1:
        return None

    hdr_str = "\n".join(lines[:fn_start]) + "\n"
    fn_txt = "\n".join(lines[fn_start:])
    b_open = fn_txt.find("{")
    b_close = fn_txt.rfind("}")
    if b_open == -1 or b_close == -1 or b_close <= b_open:
        return None

    sig_str = fn_txt[:b_open + 1]
    inner = fn_txt[b_open + 1:b_close].splitlines()
    decl_re = re.compile(r"^\s*(?:[A-Za-z_][A-Za-z0-9_]*\s+)+\**\s*([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*;$")

    decls = []
    stmts = []
    in_decls = True
    for ln in inner:
        if not ln.strip():
            if not in_decls:
                stmts.append(ln)
            continue
        if in_decls and decl_re.match(ln):
            decls.append(ln)
        else:
            in_decls = False
            stmts.append(ln)

    return hdr_str, sig_str, decls, stmts


def _reassemble(hdr_str: str, sig_str: str, decls: list, stmts: list) -> str:
    body_parts = []
    if decls:
        body_parts.extend(decls)
        body_parts.append("")
    body_parts.extend(stmts)
    return hdr_str + sig_str + "\n" + "\n".join(body_parts) + "\n}\n"


_EXT_FN_DECL_RE = re.compile(
    r"^([ \t]*extern\s+)(void\s*\*|void|s32|u32|int|uint|unsigned\s+int|undefined4|f32|f64|s16|u16|s8|u8|s64|u64)"
    r"(\s*\*?\s*)([A-Za-z_][A-Za-z0-9_]*)(\s*\([^;\n]*\)\s*;[ \t]*)$",
    flags=re.M,
)


def _rewrite_extern_fn_ret(hdr_str: str, fn_name: str, new_ret: str) -> str:
    """Rewrite `extern <old_ret> <fn_name>(...);` in `hdr_str` to `extern <new_ret> <fn_name>(...);`."""
    ret_sp = new_ret if new_ret.endswith("*") else f"{new_ret} "

    def _repl(m):
        if m.group(4) != fn_name:
            return m.group(0)
        return f"{m.group(1)}{ret_sp}{m.group(4)}{m.group(5)}"

    return _EXT_FN_DECL_RE.sub(_repl, hdr_str)


def _generate_extern_ret_mutations(
    hdr_str: str,
    sig_str: str,
    decls: list,
    stmts: list,
    btag: str,
    callee_sigs: dict,
) -> list:
    """Generate automated `void -> s32 / void*` and rom_callees.h extern-return-type mutations."""
    stmt_txt = "\n".join(stmts)
    void_callees = []
    int_callees = []
    for m in _EXT_FN_DECL_RE.finditer(hdr_str):
        base_ret = m.group(2).replace(" ", "")
        has_star = ("*" in m.group(2)) or ("*" in m.group(3))
        fnm = m.group(4)
        if not re.search(rf"\b{re.escape(fnm)}\s*\(", stmt_txt):
            continue
        if base_ret == "void" and not has_star:
            if fnm not in void_callees:
                void_callees.append(fnm)
        elif not has_star and base_ret in ("s32", "u32", "int", "uint", "unsignedint", "undefined4"):
            if fnm not in int_callees:
                int_callees.append(fnm)

    if not void_callees and not int_callees:
        return []

    out = []
    # 1. Combined rom_callees.h header alignment (highest priority)
    aligned_hdr = hdr_str
    for fnm in void_callees:
        rc = callee_sigs.get(fnm)
        if rc and rc.get("ret") and rc["ret"] != "void":
            aligned_hdr = _rewrite_extern_fn_ret(aligned_hdr, fnm, rc["ret"])
    for fnm in int_callees:
        rc = callee_sigs.get(fnm)
        if rc and rc.get("ret") in ("void *", "f32", "f64", "s64", "u64"):
            aligned_hdr = _rewrite_extern_fn_ret(aligned_hdr, fnm, rc["ret"])
    if aligned_hdr != hdr_str:
        out.append((f"{btag}_callees_hdr", _reassemble(aligned_hdr, sig_str, decls, stmts)))

    # 2. Prioritize `extern void` callees known non-void in rom_callees.h, then remaining called `extern void`
    prioritized_void = [
        fnm for fnm in void_callees if (callee_sigs.get(fnm) or {}).get("ret") not in (None, "void")
    ]
    other_void = [fnm for fnm in void_callees if fnm not in prioritized_void]
    ordered_void = prioritized_void[:8] + other_void[:8]

    for fnm in ordered_void:
        rc = callee_sigs.get(fnm)
        rc_ret = rc.get("ret") if rc else None
        if rc_ret and rc_ret not in ("void", "s32", "void *"):
            rtag = rc_ret.replace("*", "p").replace(" ", "")
            out.append((f"{btag}_ret_{rtag}_{fnm}", _reassemble(_rewrite_extern_fn_ret(hdr_str, fnm, rc_ret), sig_str, decls, stmts)))
        out.append((f"{btag}_void_to_s32_{fnm}", _reassemble(_rewrite_extern_fn_ret(hdr_str, fnm, "s32"), sig_str, decls, stmts)))
        out.append((f"{btag}_void_to_vptr_{fnm}", _reassemble(_rewrite_extern_fn_ret(hdr_str, fnm, "void *"), sig_str, decls, stmts)))

    if len(void_callees) >= 2:
        h_all_s32 = hdr_str
        h_all_vptr = hdr_str
        for fnm in void_callees:
            h_all_s32 = _rewrite_extern_fn_ret(h_all_s32, fnm, "s32")
            h_all_vptr = _rewrite_extern_fn_ret(h_all_vptr, fnm, "void *")
        out.append((f"{btag}_allvoid_s32", _reassemble(h_all_s32, sig_str, decls, stmts)))
        out.append((f"{btag}_allvoid_vptr", _reassemble(h_all_vptr, sig_str, decls, stmts)))

    # 3. `extern s32` -> `extern void *` for pointer-returning callees
    for fnm in int_callees[:6]:
        rc = callee_sigs.get(fnm)
        if rc and rc.get("ret") == "void *":
            out.append((f"{btag}_s32_to_vptr_{fnm}", _reassemble(_rewrite_extern_fn_ret(hdr_str, fnm, "void *"), sig_str, decls, stmts)))

    return out


_PERM_START_RE = re.compile(r"/\*\s*PERM_START\s*\*/")
_PERM_END_RE = re.compile(r"/\*\s*PERM_END\s*\*/")
_DECL_LINE_RE = re.compile(r"^\s*(?:[A-Za-z_][A-Za-z0-9_]*\s+)+\**\s*([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*;$")


def _find_perm_regions(code: str) -> list:
    """Return list of (start_match, end_match) pairs for /* PERM_START */ ... /* PERM_END */ blocks."""
    starts = list(_PERM_START_RE.finditer(code))
    ends = list(_PERM_END_RE.finditer(code))
    if not starts or not ends:
        return []
    regions = []
    e_idx = 0
    for sm in starts:
        while e_idx < len(ends) and ends[e_idx].start() < sm.end():
            e_idx += 1
        if e_idx < len(ends):
            regions.append((sm, ends[e_idx]))
            e_idx += 1
    return regions


def _is_subsequence(sub: list, seq: list) -> bool:
    it = iter(seq)
    return all(item in it for item in sub)


def _generate_scoped_region_mutations(
    btag: str,
    bcode: str,
    retail_bases: list,
    sym_to_vma: dict,
    vma_to_sym: dict,
    callee_sigs: dict,
) -> list:
    """Apply micro-permuter transforms strictly inside /* PERM_START */ ... /* PERM_END */ regions."""
    regions = _find_perm_regions(bcode)
    if not regions:
        return []

    parsed_outer = _split_hdr_and_fn(bcode)
    if not parsed_outer:
        return [(btag, bcode)]
    orig_hdr, orig_sig, outer_decls_all, _ = parsed_outer

    out = [(btag, bcode)]
    seen = {bcode}

    for r_idx, (sm, em) in enumerate(regions):
        before_region = bcode[:sm.end()]
        region_txt = bcode[sm.end():em.start()]
        after_region = bcode[em.start():]

        lead_nl = "\n" if region_txt.startswith("\n") else ""
        trail_ws_m = re.search(r"(\n[ \t]*)$", region_txt)
        trail_ws = trail_ws_m.group(1) if trail_ws_m else ("\n" if region_txt.endswith("\n") else "")
        core_region = region_txt[len(lead_nl) : (len(region_txt) - len(trail_ws)) if trail_ws else len(region_txt)]
        core_lines = core_region.splitlines()

        region_decls = []
        region_stmts = []
        in_rdecls = True
        for ln in core_lines:
            if not ln.strip():
                if not in_rdecls:
                    region_stmts.append(ln)
                continue
            if in_rdecls and _DECL_LINE_RE.match(ln):
                region_decls.append(ln)
            else:
                in_rdecls = False
                region_stmts.append(ln)

        # If region_decls are part of outer_decls_all (PERM_START right after `{`), avoid double-counting.
        outer_prefix_decls = list(outer_decls_all)
        if region_decls and len(outer_prefix_decls) >= len(region_decls) and outer_prefix_decls[-len(region_decls):] == region_decls:
            outer_prefix_decls = outer_prefix_decls[:len(outer_prefix_decls) - len(region_decls)]
        elif region_decls:
            for rd in region_decls:
                if rd in outer_prefix_decls:
                    outer_prefix_decls.remove(rd)

        orig_decls = outer_prefix_decls + region_decls
        synth_tu = _reassemble(orig_hdr, orig_sig, orig_decls, region_stmts)
        raw_vars = _generate_mutations_unscoped(
            btag if len(regions) == 1 else f"{btag}_r{r_idx}",
            synth_tu,
            [],
            retail_bases=retail_bases,
            sym_to_vma=sym_to_vma,
            vma_to_sym=vma_to_sym,
            callee_sigs=callee_sigs,
        )

        # Check brace balance & absence of top-level switch case/default labels for safe `{ ... }` wrapping
        no_str_cmt = re.sub(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", " ", core_region, flags=re.S)
        bal = 0
        balanced_braces = True
        for ch in no_str_cmt:
            if ch == "{":
                bal += 1
            elif ch == "}":
                bal -= 1
                if bal < 0:
                    balanced_braces = False
                    break
        if bal != 0:
            balanced_braces = False
        has_case_lbl = bool(re.search(r"^\s*(?:case\b|default\s*:)", no_str_cmt, flags=re.M))

        for vtag, vcode in raw_vars[1:]:
            vp = _split_hdr_and_fn(vcode)
            if not vp:
                continue
            vhdr, vsig, vdecls, vstmts = vp
            if vsig != orig_sig:
                continue

            hdr_extra = ""
            if vhdr != orig_hdr:
                if not vhdr.startswith(orig_hdr):
                    continue
                hdr_extra = vhdr[len(orig_hdr):].strip()
                if hdr_extra:
                    # Only allow newly synthesized helper structs or externs inside scoped `{ ... }`
                    extra_lines = [ln.strip() for ln in hdr_extra.splitlines() if ln.strip()]
                    if not all(ln.startswith(("struct ", "extern ")) and ln.endswith(";") for ln in extra_lines):
                        continue

            if not _is_subsequence(outer_prefix_decls, vdecls):
                continue

            outer_set = set(outer_prefix_decls)
            rem_decls = list(vdecls)
            for od in outer_prefix_decls:
                rem_decls.remove(od)
            added_decls = [d for d in rem_decls if d not in region_decls]
            kept_rdecls = [d for d in rem_decls if d in region_decls]
            if not outer_set and region_decls:
                # Region itself began with local decls: reorder/inline in place if no hdr_extra
                pass

            if not hdr_extra and not added_decls and kept_rdecls == region_decls:
                mut_core = "\n".join(vstmts)
            elif not hdr_extra and not added_decls and region_decls:
                parts = list(rem_decls)
                if parts and vstmts:
                    parts.append("")
                parts.extend(vstmts)
                mut_core = "\n".join(parts)
            elif balanced_braces and not has_case_lbl:
                blk_lines = ["    {"]
                if hdr_extra:
                    for hl in hdr_extra.splitlines():
                        if hl.strip():
                            blk_lines.append(f"    {hl.strip()}")
                for ad in added_decls:
                    blk_lines.append(f"    {ad.strip()}")
                if not outer_prefix_decls and region_decls:
                    for kd in kept_rdecls:
                        blk_lines.append(f"    {kd.strip()}")
                blk_lines.extend(vstmts)
                blk_lines.append("    }")
                mut_core = "\n".join(blk_lines)
            else:
                continue

            scoped_c = before_region + lead_nl + mut_core + trail_ws + after_region
            if scoped_c not in seen:
                seen.add(scoped_c)
                out.append((vtag, scoped_c))

    return out


def generate_mutations(
    nm_entry: dict,
    all_cand_tus: list,
    retail_bases: list = None,
    sym_to_vma: dict = None,
    vma_to_sym: dict = None,
    callee_sigs: dict = None,
) -> list:
    """Generate distinct C TU variants for a near-miss or region-marked function."""
    if callee_sigs is None:
        callee_sigs = {}

    base_code = nm_entry["standalone_c"]
    if _find_perm_regions(base_code):
        scoped = _generate_scoped_region_mutations(
            nm_entry["src_tag"],
            base_code,
            retail_bases=retail_bases,
            sym_to_vma=sym_to_vma,
            vma_to_sym=vma_to_sym,
            callee_sigs=callee_sigs,
        )
        return scoped[:384]

    return _generate_mutations_unscoped(
        nm_entry["src_tag"],
        base_code,
        all_cand_tus,
        retail_bases=retail_bases,
        sym_to_vma=sym_to_vma,
        vma_to_sym=vma_to_sym,
        callee_sigs=callee_sigs,
    )


def _find_matching_brace(stmts: list, open_idx: int) -> int:
    """Return index in `stmts` of the closing `}` balancing the first `{` on `stmts[open_idx]`."""
    depth = 0
    started = False
    for idx in range(open_idx, len(stmts)):
        ln = re.sub(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", " ", stmts[idx])
        for ch in ln:
            if ch == "{":
                depth += 1
                started = True
            elif ch == "}":
                depth -= 1
                if started and depth == 0:
                    return idx
    return -1


def _is_balanced_delims(expr: str) -> bool:
    """Verify balanced parentheses and square brackets across `expr`."""
    p_d = 0
    b_d = 0
    for ch in expr:
        if ch == "(":
            p_d += 1
        elif ch == ")":
            p_d -= 1
            if p_d < 0:
                return False
        elif ch == "[":
            b_d += 1
        elif ch == "]":
            b_d -= 1
            if b_d < 0:
                return False
    return p_d == 0 and b_d == 0


def _split_for_clauses(header: str):
    """Split a `for (init; cond; step)` header into 3 clauses at parenthesis depth 0."""
    parts = []
    cur = []
    depth = 0
    for ch in header:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == ";" and depth == 0:
            parts.append("".join(cur).strip())
            cur = []
            continue
        cur.append(ch)
    parts.append("".join(cur).strip())
    return tuple(parts) if len(parts) == 3 else None


def _is_buffer_decl(dln: str) -> bool:
    """Return True if a local declaration reserves stack buffer/aggregate space."""
    scalar_base_types = {
        "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64",
        "int", "uint", "short", "ushort", "char", "uchar", "long", "ulong",
        "float", "double", "byte", "sbyte", "word", "dword",
        "undefined", "undefined1", "undefined2", "undefined4", "undefined8",
    }
    if "[" in dln:
        return True
    if "*" not in dln:
        m_bt = re.match(r"^\s*(?:struct\s+\w+|([A-Za-z_][A-Za-z0-9_]*))\s+[A-Za-z_]", dln)
        if m_bt and (m_bt.group(1) is None or m_bt.group(1) not in scalar_base_types):
            return True
    return False


def _w66_decl_order_variants(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_w66) -> None:
    """Emit move-to-front and type-grouped local declaration orderings for up to 48 locals."""
    if not (2 <= len(decls) <= 48):
        return
    buf_mask = [_is_buffer_decl(d) for d in decls]
    scalar_idxs = [di for di, is_b in enumerate(buf_mask) if not is_b]

    emitted_front = 0
    for di in scalar_idxs:
        if di < 2:
            continue
        reordered = [decls[di]] + decls[:di] + decls[di + 1 :]
        add_w66(f"{btag}_decl_front{emitted_front}", _reassemble(hdr_str, sig_str, reordered, stmts))
        emitted_front += 1
        if emitted_front >= 8:
            break

    fp_decls, ptr_decls, int_decls, buf_decls = [], [], [], []
    for dln, is_b in zip(decls, buf_mask):
        if is_b:
            buf_decls.append(dln)
        elif re.match(r"^\s*(?:f32|f64|float|double)\b", dln):
            fp_decls.append(dln)
        elif "*" in dln:
            ptr_decls.append(dln)
        else:
            int_decls.append(dln)
    if (fp_decls and (ptr_decls or int_decls)) or (ptr_decls and int_decls):
        for gtag, ordered in (
            ("decl_grp_fp", fp_decls + ptr_decls + int_decls + buf_decls),
            ("decl_grp_ptr", ptr_decls + int_decls + fp_decls + buf_decls),
            ("decl_grp_int", int_decls + fp_decls + ptr_decls + buf_decls),
        ):
            if ordered != decls:
                add_w66(f"{btag}_{gtag}", _reassemble(hdr_str, sig_str, ordered, stmts))


def _w66_temp_split_variants(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_w66) -> None:
    """Break GCC 2.95 LREG `qty` coalescing by splitting reassigned locals and product subexpressions."""
    if not decls or len(stmts) < 2:
        return
    full_txt = hdr_str + "\n" + sig_str + "\n" + "\n".join(decls) + "\n" + "\n".join(stmts)
    stmt_txt = "\n".join(stmts)

    # (a) Split a reassigned non-addressed local into a fresh variable at a later top-level write.
    loc_decls = {}
    for dln in decls:
        ms = re.match(r"^\s*((?:f32|f64|float|double|s32|u32|int|uint|s16|u16|s8|u8|void\s*\*|[A-Za-z_][A-Za-z0-9_]*\s*\*+))\s*([A-Za-z_][A-Za-z0-9_]*)\s*;\s*$", dln)
        if ms and "[" not in dln:
            t_str, vnm = ms.group(1).strip(), ms.group(2)
            if not re.search(rf"&\s*{re.escape(vnm)}\b", stmt_txt):
                loc_decls[vnm] = t_str

    has_labels = any(re.match(r"^\s*[A-Za-z_][A-Za-z0-9_]*:\s*$", ln) for ln in stmts) or bool(re.search(r"\bgoto\b", stmt_txt))
    if loc_decls and not has_labels:
        top_assigns = {}
        depth = 0
        for idx, ln in enumerate(stmts):
            cleaned = re.sub(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", " ", ln)
            if depth == 0:
                ma = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^=].*);$", ln)
                if ma and ma.group(1) in loc_decls:
                    vnm, rhs = ma.group(1), ma.group(2)
                    top_assigns.setdefault(vnm, []).append((idx, rhs))
            depth += cleaned.count("{") - cleaned.count("}")

        split_idx = 0
        for vnm, writes in top_assigns.items():
            if len(writes) < 2:
                continue
            second_i, second_rhs = writes[1]
            # Require vnm not read on its own reassignment RHS so split stays equivalent.
            if re.search(rf"(?<!\.)(?<!->)\b{re.escape(vnm)}\b", second_rhs):
                continue
            while re.search(rf"\bval_s{split_idx}\b", full_txt):
                split_idx += 1
            new_nm = f"val_s{split_idx}"
            split_idx += 1
            t_str = loc_decls[vnm]
            d_pfx = f"    {t_str}" if t_str.endswith("*") else f"    {t_str} "
            new_decls = list(decls) + [f"{d_pfx}{new_nm};"]
            pat_var = re.compile(rf"(?<!\.)(?<!->)\b{re.escape(vnm)}\b")
            new_stmts = list(stmts[:second_i]) + [pat_var.sub(new_nm, s) for s in stmts[second_i:]]
            add_w66(f"{btag}_split_redef{split_idx - 1}", _reassemble(hdr_str, sig_str, new_decls, new_stmts))
            if split_idx >= 6:
                break

    # (b) Extract nested `a * b` subexpression before `+`/`-` into a scalar temp.
    atom_re = r"(?:[A-Za-z_0-9]+(?:\.[0-9]+f?|->[A-Za-z_][A-Za-z0-9_]*|\.[A-Za-z_][A-Za-z0-9_]*)?)"
    prod_re = re.compile(rf"^([ \t]*)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^=?\n,;]*?)(\(?\s*{atom_re}\s*\*\s*{atom_re}\s*\)?)([^=?\n,;]*);\s*$")
    tmp_cnt = 0
    for si, ln in enumerate(stmts):
        mp = prod_re.match(ln)
        if not mp:
            continue
        ind, lhs, pre, prod_e, post = mp.groups()
        if lhs not in loc_decls or not (pre.strip() or post.strip()):
            continue
        if pre.strip() and not re.search(r"[+-]\s*$", pre):
            continue
        if re.search(r"[A-Za-z_][A-Za-z0-9_]*\s*\(", pre + prod_e + post):
            continue
        t_str = loc_decls[lhs]
        if "*" in t_str:
            continue
        # Only split around additive/bitwise outer context (skip `/` division precedence traps).
        if "/" in pre or "/" in post or not (re.search(r"[+-]\s*$", pre) or re.match(r"^\s*[+-]", post)):
            continue
        while re.search(rf"\btmp_prod_{tmp_cnt}\b", full_txt):
            tmp_cnt += 1
        tnm = f"tmp_prod_{tmp_cnt}"
        tmp_cnt += 1
        prod_clean = prod_e.strip()
        if prod_clean.startswith("(") and prod_clean.endswith(")") and _is_balanced_delims(prod_clean[1:-1]):
            prod_clean = prod_clean[1:-1].strip()
        new_stmts = list(stmts)
        new_stmts[si] = f"{ind}{tnm} = {prod_clean};\n{ind}{lhs} = {pre}{tnm}{post};"
        new_decls = list(decls) + [f"    {t_str} {tnm};"]
        add_w66(f"{btag}_tmp_prod{tmp_cnt - 1}", _reassemble(hdr_str, sig_str, new_decls, new_stmts))
        if tmp_cnt >= 6:
            break


def _w66_ternary_variants(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_w66) -> None:
    """Convert simple single-assignment/return `if/else` blocks to/from `?:` expressions in linear O(N) time."""
    # Line-anchored single-line `if (cond) { ... } else { ... }` regex (no cross-line backtracking)
    sl_assign_re = re.compile(
        r"^([ \t]*)if[ \t]*\(([^\n{}]+)\)[ \t]*\{[ \t]*([A-Za-z_][A-Za-z0-9_.>\[\]]*)[ \t]*=[ \t]*([^;{}\n]+);[ \t]*\}"
        r"[ \t]*else[ \t]*\{[ \t]*\3[ \t]*=[ \t]*([^;{}\n]+);[ \t]*\}[ \t]*$"
    )
    sl_ret_re = re.compile(
        r"^([ \t]*)if[ \t]*\(([^\n{}]+)\)[ \t]*\{[ \t]*return[ \t]+([^;{}\n]+);[ \t]*\}"
        r"[ \t]*else[ \t]*\{[ \t]*return[ \t]+([^;{}\n]+);[ \t]*\}[ \t]*$"
    )
    if_hdr_re = re.compile(r"^([ \t]*)if[ \t]*\(([^\n{}]+)\)[ \t]*\{[ \t]*$")
    assign_ln_re = re.compile(r"^[ \t]*([A-Za-z_][A-Za-z0-9_.>\[\]]*)[ \t]*=[ \t]*([^;{}\n]+);[ \t]*$")
    ret_ln_re = re.compile(r"^[ \t]*return[ \t]+([^;{}\n]+);[ \t]*$")
    else_mid_re = re.compile(r"^[ \t]*\}[ \t]*else[ \t]*\{[ \t]*$")
    close_ln_re = re.compile(r"^[ \t]*\}[ \t]*$")

    cnt = 0
    n_stmts = len(stmts)
    for si in range(n_stmts):
        if cnt >= 6:
            break
        ln = stmts[si]
        prev_ne = next((stmts[pi].strip() for pi in range(si - 1, -1, -1) if stmts[pi].strip()), "")
        if prev_ne.endswith("else"):
            continue
        ms = sl_assign_re.match(ln)
        if ms and cnt < 4:
            ind, cond_s, lhs, a_s, b_s = ms.groups()
            cond_s, a_s, b_s = cond_s.strip(), a_s.strip(), b_s.strip()
            if _is_balanced_delims(cond_s) and _is_balanced_delims(a_s) and _is_balanced_delims(b_s):
                nstmts = list(stmts)
                nstmts[si] = f"{ind}{lhs} = ({cond_s}) ? ({a_s}) : ({b_s});"
                add_w66(f"{btag}_iftotern{cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                cnt += 1
                continue
        mr = sl_ret_re.match(ln)
        if mr:
            ind, cond_s, a_s, b_s = mr.groups()
            cond_s, a_s, b_s = cond_s.strip(), a_s.strip(), b_s.strip()
            if _is_balanced_delims(cond_s) and _is_balanced_delims(a_s) and _is_balanced_delims(b_s):
                nstmts = list(stmts)
                nstmts[si] = f"{ind}return ({cond_s}) ? ({a_s}) : ({b_s});"
                add_w66(f"{btag}_iftotern{cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                cnt += 1
                continue
        if si + 4 >= n_stmts:
            continue
        mh = if_hdr_re.match(ln)
        if not mh or not else_mid_re.match(stmts[si + 2]) or not close_ln_re.match(stmts[si + 4]):
            continue
        ind, cond_s = mh.group(1), mh.group(2).strip()
        if not _is_balanced_delims(cond_s):
            continue
        ma1 = assign_ln_re.match(stmts[si + 1])
        ma2 = assign_ln_re.match(stmts[si + 3])
        if ma1 and ma2 and ma1.group(1) == ma2.group(1) and cnt < 4:
            lhs, a_s, b_s = ma1.group(1), ma1.group(2).strip(), ma2.group(2).strip()
            if _is_balanced_delims(a_s) and _is_balanced_delims(b_s):
                nstmts = list(stmts[:si]) + [f"{ind}{lhs} = ({cond_s}) ? ({a_s}) : ({b_s});"] + list(stmts[si + 5 :])
                add_w66(f"{btag}_iftotern{cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                cnt += 1
                continue
        mr1 = ret_ln_re.match(stmts[si + 1])
        mr2 = ret_ln_re.match(stmts[si + 3])
        if mr1 and mr2:
            a_s, b_s = mr1.group(1).strip(), mr2.group(1).strip()
            if _is_balanced_delims(a_s) and _is_balanced_delims(b_s):
                nstmts = list(stmts[:si]) + [f"{ind}return ({cond_s}) ? ({a_s}) : ({b_s});"] + list(stmts[si + 5 :])
                add_w66(f"{btag}_iftotern{cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                cnt += 1

    # (b) `lhs = cond ? A : B;` / `return cond ? A : B;` -> `if (cond) { ... } else { ... }`
    tern_line_re = re.compile(
        r"^([ \t]*)([A-Za-z_][A-Za-z0-9_.>\[\]]*\s*=\s*|return\s+)([^;?\n'\"]+)\?([^;?\n:'\"]+):([^;?\n:'\"]+);\s*$"
    )
    tcnt = 0
    for si, ln in enumerate(stmts):
        mt = tern_line_re.match(ln)
        if not mt:
            continue
        ind, pfx, cond_s, a_s, b_s = mt.groups()
        cond_s, a_s, b_s = cond_s.strip(), a_s.strip(), b_s.strip()
        if not (_is_balanced_delims(cond_s) and _is_balanced_delims(a_s) and _is_balanced_delims(b_s)):
            continue
        prev_ne = next((stmts[pi].strip() for pi in range(si - 1, -1, -1) if stmts[pi].strip()), "")
        if prev_ne.endswith(")") or prev_ne == "else":
            continue
        cond_clean = cond_s[1:-1].strip() if (cond_s.startswith("(") and cond_s.endswith(")") and _is_balanced_delims(cond_s[1:-1])) else cond_s
        new_stmts = list(stmts)
        new_stmts[si] = f"{ind}if ({cond_clean}) {{\n{ind}    {pfx}{a_s};\n{ind}}} else {{\n{ind}    {pfx}{b_s};\n{ind}}}"
        add_w66(f"{btag}_terntoif{tcnt}", _reassemble(hdr_str, sig_str, decls, new_stmts))
        tcnt += 1
        if tcnt >= 6:
            break


def _w66_loop_variants(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_w66) -> None:
    """Convert braced `for (...)` loops <-> `while (...)` loops when free of `continue;`."""
    for_cnt = 0
    while_cnt = 0
    for si, ln in enumerate(stmts):
        mf = re.match(r"^([ \t]*)for\s*\((.*)\)\s*\{\s*$", ln)
        if mf and for_cnt < 4:
            ind, hdr_in = mf.groups()
            clauses = _split_for_clauses(hdr_in)
            close_i = _find_matching_brace(stmts, si)
            if clauses and close_i > si:
                init_s, cond_s, step_s = clauses
                body = stmts[si + 1 : close_i]
                prev_ne = next((stmts[pi].strip() for pi in range(si - 1, -1, -1) if stmts[pi].strip()), "")
                can_prepend_init = not init_s or not (prev_ne.endswith(")") or prev_ne == "else")
                if can_prepend_init and not any(re.search(r"\bcontinue\s*;", bl) for bl in body):
                    new_blk = []
                    if init_s:
                        new_blk.append(f"{ind}{init_s};")
                    new_blk.append(f"{ind}while ({cond_s or '1'}) {{")
                    new_blk.extend(body)
                    if step_s:
                        new_blk.append(f"{ind}    {step_s};")
                    new_blk.append(f"{ind}}}")
                    nstmts = list(stmts[:si]) + new_blk + list(stmts[close_i + 1 :])
                    add_w66(f"{btag}_fortowhile{for_cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                    for_cnt += 1

        mw = re.match(r"^([ \t]*)while\s*\((.+)\)\s*\{\s*$", ln)
        if mw and while_cnt < 4:
            ind, cond_s = mw.groups()
            close_i = _find_matching_brace(stmts, si)
            if close_i > si + 1 and _is_balanced_delims(cond_s.strip()):
                body = stmts[si + 1 : close_i]
                if not any(re.search(r"\bcontinue\s*;", bl) for bl in body):
                    last_bi = next((bi for bi in range(len(body) - 1, -1, -1) if body[bi].strip()), -1)
                    if last_bi != -1 and all(not b.strip() for b in body[last_bi + 1 :]):
                        step_ln = body[last_bi].strip()
                        m_step = re.match(
                            r"^(?:([A-Za-z_][A-Za-z0-9_]*)\s*(?:\+\+|--)"
                            r"|(?:\+\+|--)\s*([A-Za-z_][A-Za-z0-9_]*)"
                            r"|([A-Za-z_][A-Za-z0-9_]*)\s*(?:\+=|-=)\s*[^;{}]+"
                            r"|([A-Za-z_][A-Za-z0-9_]*)\s*=\s*\4\s*(?:[+-]\s*[^;{}]+|->[A-Za-z_][A-Za-z0-9_]*))\s*;$",
                            step_ln,
                        )
                        if m_step:
                            step_expr = step_ln[:-1].strip()
                            step_var = next(g for g in m_step.groups() if g is not None)
                            trimmed_body = body[:last_bi]
                            nstmts_bare = list(stmts[:si]) + [f"{ind}for (; {cond_s.strip()}; {step_expr}) {{"] + trimmed_body + list(stmts[close_i:])
                            add_w66(f"{btag}_whiletofor{while_cnt}", _reassemble(hdr_str, sig_str, decls, nstmts_bare))
                            prev_idx = next((pi for pi in range(si - 1, -1, -1) if stmts[pi].strip()), -1)
                            if prev_idx != -1:
                                m_init = re.match(rf"^{re.escape(ind)}({re.escape(step_var)}\s*=\s*[^;=]+);\s*$", stmts[prev_idx])
                                prev2 = next((stmts[pi].strip() for pi in range(prev_idx - 1, -1, -1) if stmts[pi].strip()), "")
                                if m_init and not (prev2.endswith(")") or prev2 == "else"):
                                    nstmts_init = (
                                        list(stmts[:prev_idx])
                                        + [f"{ind}for ({m_init.group(1).strip()}; {cond_s.strip()}; {step_expr}) {{"]
                                        + trimmed_body
                                        + list(stmts[close_i:])
                                    )
                                    add_w66(f"{btag}_whiletofor_init{while_cnt}", _reassemble(hdr_str, sig_str, decls, nstmts_init))
                            while_cnt += 1


def _w66_float_reassoc_variants(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_w66) -> None:
    """Emit associative regrouping and safe commutative swaps on float expressions."""
    stmt_txt = "\n".join(stmts)
    fp_vars = set(re.findall(r"\b(?:f32|f64|float|double)\s+([A-Za-z_][A-Za-z0-9_]*)\b", sig_str + "\n" + "\n".join(decls)))
    if not fp_vars and not re.search(r"\d+\.\d*f", stmt_txt):
        return

    def _has_fp(expr: str) -> bool:
        if re.search(r"\d+\.\d*f", expr):
            return True
        return any(tok in fp_vars for tok in re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", expr))

    atom = r"(?:[A-Za-z_][A-Za-z0-9_]*(?:->[A-Za-z_][A-Za-z0-9_]*|\.[A-Za-z_][A-Za-z0-9_]*|\[[^\]]+\])*|\d+(?:\.\d*)?f?)"
    paren_or_atom = rf"(?:\([^();]+\)|{atom})"

    reassoc_cnt = 0
    comm_cnt = 0
    for si, ln in enumerate(stmts):
        ma = re.match(r"^([ \t]*(?:return\s+|[A-Za-z_][A-Za-z0-9_.>\[\]*]*\s*=\s*))([^;]+);\s*$", ln)
        if not ma:
            continue
        pfx, rhs = ma.groups()
        if not _has_fp(rhs):
            continue

        # (a) 3-term same-operator parenthesized reassociation: `((A) op (B)) op (C)` <-> `(A) op ((B) op (C))`
        if reassoc_cnt < 6:
            m_left = re.search(rf"\(\s*({paren_or_atom})\s*(\+|\*)\s*({paren_or_atom})\s*\)\s*(\2)\s*({paren_or_atom})", rhs)
            if m_left and (m_left.group(2) == "+" or (rhs[m_left.end() : m_left.end() + 1] != "/")) and rhs[: m_left.start()].rstrip()[-1:] not in ("-", "/"):
                a_e, op_s, b_e, _, c_e = m_left.groups()
                if m_left.group(2) == "*" or (rhs[m_left.end() :].lstrip()[:1] not in ("*", "/") and rhs[: m_left.start()].rstrip()[-1:] not in ("*", "/", "-")):
                    for tag_r, rep_r in (
                        ("freassoc_r", f"({a_e} {op_s} ({b_e} {op_s} {c_e}))"),
                        ("freassoc_sw", f"(({a_e} {op_s} {c_e}) {op_s} {b_e})"),
                    ):
                        if reassoc_cnt >= 6:
                            break
                        new_rhs = rhs[: m_left.start()] + rep_r + rhs[m_left.end() :]
                        nstmts = list(stmts)
                        nstmts[si] = f"{pfx}{new_rhs};"
                        add_w66(f"{btag}_{tag_r}{reassoc_cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                        reassoc_cnt += 1

            m_right = re.search(rf"({paren_or_atom})\s*(\+|\*)\s*\(\s*({paren_or_atom})\s*(\2)\s*({paren_or_atom})\s*\)", rhs)
            if reassoc_cnt < 6 and m_right and rhs[: m_right.start()].rstrip()[-1:] not in ("-", "/"):
                a_e, op_s, b_e, _, c_e = m_right.groups()
                if m_right.group(2) == "*" or (rhs[m_right.end() :].lstrip()[:1] not in ("*", "/") and rhs[: m_right.start()].rstrip()[-1:] not in ("*", "/", "-")):
                    new_rhs = rhs[: m_right.start()] + f"(({a_e} {op_s} {b_e}) {op_s} {c_e})" + rhs[m_right.end() :]
                    nstmts = list(stmts)
                    nstmts[si] = f"{pfx}{new_rhs};"
                    add_w66(f"{btag}_freassoc_l{reassoc_cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                    reassoc_cnt += 1

            m_flat = re.fullmatch(rf"\s*({atom})\s*(\+|\*)\s*({atom})\s*(\2)\s*({atom})\s*", rhs)
            if reassoc_cnt < 6 and m_flat:
                a_e, op_s, b_e, _, c_e = m_flat.groups()
                for rep_r in (f"{a_e} {op_s} ({b_e} {op_s} {c_e})", f"({a_e} {op_s} {c_e}) {op_s} {b_e}"):
                    if reassoc_cnt >= 6:
                        break
                    nstmts = list(stmts)
                    nstmts[si] = f"{pfx}{rep_r};"
                    add_w66(f"{btag}_freassoc_f{reassoc_cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                    reassoc_cnt += 1

        # (b) Safe commutative swap of `E1 * E2` or `(E1) + (E2)`
        if comm_cnt < 6:
            for m_mul in re.finditer(rf"({atom})\s*\*\s*({atom})", rhs):
                e1, e2 = m_mul.group(1), m_mul.group(2)
                if e1 == e2 or not (_has_fp(e1) or _has_fp(e2)):
                    continue
                if rhs[: m_mul.start()].rstrip()[-1:] == "/" or rhs[m_mul.end() :].lstrip()[:1] == "/":
                    continue
                new_rhs = rhs[: m_mul.start()] + f"{e2} * {e1}" + rhs[m_mul.end() :]
                nstmts = list(stmts)
                nstmts[si] = f"{pfx}{new_rhs};"
                add_w66(f"{btag}_fcomm_mul{comm_cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                comm_cnt += 1
                break
        if comm_cnt < 6:
            m_add = re.search(rf"\(\s*([^()]+)\s*\)\s*\+\s*\(\s*([^()]+)\s*\)", rhs)
            if m_add:
                e1, e2 = m_add.group(1).strip(), m_add.group(2).strip()
                if e1 != e2 and (_has_fp(e1) or _has_fp(e2)):
                    pre_ch = rhs[: m_add.start()].rstrip()[-1:]
                    post_ch = rhs[m_add.end() :].lstrip()[:1]
                    if pre_ch not in ("*", "/", "-") and post_ch not in ("*", "/"):
                        new_rhs = rhs[: m_add.start()] + f"({e2}) + ({e1})" + rhs[m_add.end() :]
                        nstmts = list(stmts)
                        nstmts[si] = f"{pfx}{new_rhs};"
                        add_w66(f"{btag}_fcomm_add{comm_cnt}", _reassemble(hdr_str, sig_str, decls, nstmts))
                        comm_cnt += 1


def _w75_ssa_copy_collapse(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_fn, lo: int = 0, hi: int = None) -> None:
    """Collapse two-use `temp_*/phi_*/var_*` copy chains (`t = expr; dest = t;`) into `dest = expr;` in O(N)."""
    if not stmts or len(stmts) < 2:
        return
    hi = len(stmts) if hi is None else min(len(stmts), hi)
    lo = max(0, lo)
    full_stmt_txt = "\n".join(stmts)
    m_sig_p = re.search(r"\(([^)]*)\)", sig_str)
    sig_idents = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", m_sig_p.group(1))) if m_sig_p else set()
    assign_re = re.compile(r"^([ \t]*)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^;={}]+);\s*$")
    copy_re = re.compile(r"^([ \t]*)([A-Za-z_*][A-Za-z0-9_.*>\-\[\]() ]*?)\s*=\s*([A-Za-z_][A-Za-z0-9_]*)\s*;\s*$")

    emitted = 0
    for si in range(lo, min(hi, len(stmts) - 1)):
        if emitted >= 6:
            break
        m1 = assign_re.match(stmts[si])
        if not m1:
            continue
        _, tmp_nm, rhs = m1.groups()
        if not tmp_nm.startswith(("temp_", "phi_", "var_")) or tmp_nm in sig_idents:
            continue
        nxt = si + 1
        if nxt < len(stmts) and not stmts[nxt].strip() and nxt + 1 < len(stmts):
            nxt += 1
        if nxt >= hi:
            continue
        m2 = copy_re.match(stmts[nxt])
        if not m2 or m2.group(3) != tmp_nm:
            continue
        dest = m2.group(2).strip()
        if (
            not dest
            or dest == tmp_nm
            or "=" in dest
            or "," in dest
            or dest.startswith(("return ", "case "))
            or not _is_balanced_delims(dest)
            or re.search(rf"\b{re.escape(tmp_nm)}\b", dest)
        ):
            continue
        if len(re.findall(rf"\b{re.escape(tmp_nm)}\b", full_stmt_txt)) != 2:
            continue
        prev_ne = next((stmts[pi].strip() for pi in range(si - 1, -1, -1) if stmts[pi].strip()), "")
        if prev_ne.endswith(")") or prev_ne == "else":
            continue
        nstmts = list(stmts[:si]) + [f"{m2.group(1)}{dest} = {rhs.strip()};"] + list(stmts[nxt + 1 :])
        ndecls = [
            d for d in decls
            if not re.match(rf"^\s*(?:[A-Za-z_][A-Za-z0-9_]*\s+)+\**\s*{re.escape(tmp_nm)}\s*;\s*$", d)
        ]
        add_fn(f"{btag}_ssacopy{emitted}", _reassemble(hdr_str, sig_str, ndecls, nstmts))
        emitted += 1


def _w75_int_to_float_split(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_fn, lo: int = 0, hi: int = None) -> None:
    """Hoist embedded `(f32)expr` conversions in compound statements into `f32 _cf_k;` temps in O(N)."""
    if not stmts:
        return
    hi = len(stmts) if hi is None else min(len(stmts), hi)
    lo = max(0, lo)
    used_txt = hdr_str + "\n" + sig_str + "\n" + "\n".join(decls) + "\n" + "\n".join(stmts)
    fp_ty = "f32" if re.search(r"\bf32\b", hdr_str + "\n" + sig_str + "\n" + "\n".join(decls)) else "float"
    cast_re = re.compile(r"\(\s*f32\s*\)\s*(?:([A-Za-z_][A-Za-z0-9_]*(?:->[A-Za-z_][A-Za-z0-9_]*|\.[A-Za-z_][A-Za-z0-9_]*)?)|\(([^(){};]+)\))")
    cf_idx = 0
    emitted = 0
    for si in range(lo, hi):
        if emitted >= 6:
            break
        ln = stmts[si]
        s = ln.strip()
        if not s or s.startswith(("if ", "if(", "while ", "while(", "for ", "for(", "else ", "else{", "switch ", "case ", "default:")):
            continue
        if re.match(r"^[A-Za-z_][A-Za-z0-9_]*\s*=\s*\(\s*f32\s*\)\s*[A-Za-z_0-9().>\-]+;\s*$", s):
            continue
        mc = cast_re.search(ln)
        if not mc:
            continue
        prev_ne = next((stmts[pi].strip() for pi in range(si - 1, -1, -1) if stmts[pi].strip()), "")
        if prev_ne.endswith(")") or prev_ne == "else":
            continue
        inner = mc.group(1) if mc.group(1) is not None else f"({mc.group(2).strip()})"
        while re.search(rf"\b_cf_{cf_idx}\b", used_txt):
            cf_idx += 1
        tnm = f"_cf_{cf_idx}"
        cf_idx += 1
        ind = re.match(r"^([ \t]*)", ln).group(1)
        new_ln = ln[:mc.start()] + tnm + ln[mc.end():]
        nstmts = list(stmts[:si]) + [f"{ind}{tnm} = (f32){inner};", new_ln] + list(stmts[si + 1 :])
        ndecls = list(decls) + [f"    {fp_ty} {tnm};"]
        add_fn(f"{btag}_itofsplit{emitted}", _reassemble(hdr_str, sig_str, ndecls, nstmts))
        emitted += 1


def _w75_goto_loop_variants(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_fn, lo: int = 0, hi: int = None) -> None:
    """Convert single-back-edge `block_X: ... if (cond) { goto block_X; }` loops to `do { ... } while (cond);` in O(N)."""
    if not stmts or len(stmts) < 3:
        return
    hi = len(stmts) if hi is None else min(len(stmts), hi)
    lo = max(0, lo)
    full_txt = "\n".join(stmts)
    lbl_re = re.compile(r"^[ \t]*(block_[A-Za-z0-9_]+)\s*:\s*$")
    emitted = 0
    for si in range(lo, hi):
        if emitted >= 4:
            break
        ml = lbl_re.match(stmts[si])
        if not ml:
            continue
        lbl = ml.group(1)
        if len(re.findall(rf"\b{re.escape(lbl)}\b", full_txt)) != 2:
            continue
        sl_re = re.compile(rf"^([ \t]*)if[ \t]*\(([^\n{{}}]+)\)[ \t]*\{{[ \t]*goto[ \t]+{re.escape(lbl)}[ \t]*;[ \t]*\}}[ \t]*$")
        hdr_if_re = re.compile(r"^([ \t]*)if[ \t]*\(([^\n{}]+)\)[ \t]*\{[ \t]*$")
        goto_ln_re = re.compile(rf"^[ \t]*goto[ \t]+{re.escape(lbl)}[ \t]*;[ \t]*$")
        close_re = re.compile(r"^[ \t]*\}[ \t]*$")
        scan_end = min(len(stmts), si + 80)
        for mj in range(si + 1, scan_end):
            ind_b, cond_s, if_end = None, None, -1
            ms = sl_re.match(stmts[mj])
            if ms:
                ind_b, cond_s, if_end = ms.group(1), ms.group(2).strip(), mj
            elif mj + 2 < scan_end:
                mh = hdr_if_re.match(stmts[mj])
                if mh and goto_ln_re.match(stmts[mj + 1]) and close_re.match(stmts[mj + 2]):
                    ind_b, cond_s, if_end = mh.group(1), mh.group(2).strip(), mj + 2
            if if_end == -1 or not _is_balanced_delims(cond_s):
                continue
            body = stmts[si + 1 : mj]
            if not body:
                break
            depth = 0
            safe_body = True
            for bl in body:
                bs = bl.strip()
                if re.match(r"^(?:case\b|default\s*:)", bs):
                    safe_body = False
                    break
                depth += bl.count("{") - bl.count("}")
                if depth < 0:
                    safe_body = False
                    break
            if not safe_body or depth != 0:
                break
            new_loop = [f"{ind_b}do {{"] + body + [f"{ind_b}}} while ({cond_s});"]
            nstmts = list(stmts[:si]) + new_loop + list(stmts[if_end + 1 :])
            add_fn(f"{btag}_gotodowhile{emitted}", _reassemble(hdr_str, sig_str, decls, nstmts))
            emitted += 1
            break


def _analyze_diff_mode(target_lines: list, cand_lines: list) -> dict:
    """Detect prologue $sp frame-size delta (cand_fs - target_fs) and pure-swap hotspot stats."""
    t_insns = [ln.strip() for ln in (target_lines or ()) if ln.strip() and not ln.strip().endswith(":")]
    c_insns = [ln.strip() for ln in (cand_lines or ()) if ln.strip() and not ln.strip().endswith(":")]
    sp_re = re.compile(r"addiu\s+\$sp,\s*\$sp,\s*(-?(?:0x[0-9a-fA-F]+|\d+))")
    t_fs = next((-int(m.group(1), 0) for ln in t_insns[:12] if (m := sp_re.search(ln))), 0)
    c_fs = next((-int(m.group(1), 0) for ln in c_insns[:12] if (m := sp_re.search(ln))), 0)
    return {"target_fs": t_fs, "cand_fs": c_fs, "frame_delta": c_fs - t_fs}


def _w76_inline_single_use_temp(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_fn, lo: int, hi: int) -> None:
    """Inline single-use `temp_(f|v|t|a)* = rhs;` in [lo, hi) read once cleanly within 5 statements."""
    if not stmts or len(stmts) < 2:
        return
    hi = min(len(stmts), hi)
    lo = max(0, lo)
    tok_counts = {}
    for ln in stmts:
        for tok in re.findall(r"\btemp_(?:f|v|t|a)[A-Za-z0-9_]*\b", ln):
            tok_counts[tok] = tok_counts.get(tok, 0) + 1
    assign_re = re.compile(r"^([ \t]*)(temp_(?:f|v|t|a)[A-Za-z0-9_]*)\s*=\s*([^;{}\n]+);\s*$")
    barrier_re = re.compile(r"\b(?:if|else|for|while|do|switch|case|default|goto|return)\b|[{}]|^[ \t]*[A-Za-z_][A-Za-z0-9_]*\s*:\s*$")
    emitted = 0
    for si in range(lo, hi):
        if emitted >= 12:
            break
        ma = assign_re.match(stmts[si])
        if not ma:
            continue
        tmp, rhs = ma.group(2), ma.group(3).strip()
        if tok_counts.get(tmp, 0) != 2 or not rhs or len(rhs) > 96:
            continue
        if re.search(r"\b[A-Za-z_][A-Za-z0-9_]*\s*\(", rhs) or "++" in rhs or "--" in rhs or "=" in rhs:
            continue
        rhs_vars = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", rhs)) - {tmp}
        rhs_reads_mem = bool("*" in rhs or "->" in rhs or "[" in rhs)
        use_idx = -1
        for sj in range(si + 1, min(len(stmts), si + 6)):
            lnj = stmts[sj]
            if re.search(rf"\b{re.escape(tmp)}\b", lnj):
                # Do not inline into address-of or LHS assignment to tmp
                if not re.search(rf"&\s*\b{re.escape(tmp)}\b", lnj) and not re.match(rf"^[ \t]*{re.escape(tmp)}\s*(?:[+\-*/%&|^]?=|<<=|>>=|\+\+|--)", lnj):
                    if len(re.findall(rf"\b{re.escape(tmp)}\b", lnj)) == 1:
                        use_idx = sj
                break
            if barrier_re.search(lnj):
                break
            if rhs_vars and any(re.search(rf"\b{re.escape(rv)}\s*(?:[+\-*/%&|^]?=|<<=|>>=|\+\+|--)", lnj) or re.search(rf"(?:\+\+|--)\s*{re.escape(rv)}\b", lnj) for rv in rhs_vars):
                break
            if rhs_reads_mem and ("=" in lnj or "++" in lnj or "--" in lnj or re.search(r"\b[A-Za-z_][A-Za-z0-9_]*\s*\(", lnj)):
                break
        if use_idx == -1:
            continue
        wrapped = rhs if (re.fullmatch(r"[A-Za-z0-9_.>-]+", rhs) or (rhs.startswith("(") and rhs.endswith(")") and _is_balanced_delims(rhs[1:-1]))) else f"({rhs})"
        nstmts = list(stmts)
        nstmts[use_idx] = re.sub(rf"\b{re.escape(tmp)}\b", lambda _m: wrapped, nstmts[use_idx], count=1)
        nstmts.pop(si)
        add_fn(f"{btag}_w76inlt_{emitted}", _reassemble(hdr_str, sig_str, decls, nstmts))
        emitted += 1


def _w76_extract_fp_subexpr(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_fn, lo: int, hi: int) -> None:
    """Split compound FP expressions (`a * b + c`) inside [lo, hi) into a local `f32` temp."""
    if not stmts:
        return
    hi = min(len(stmts), hi)
    lo = max(0, lo)
    used_txt = "\n".join(decls) + "\n" + "\n".join(stmts)
    tidx = 0
    while re.search(rf"\b_w76_ft{tidx}\b", used_txt):
        tidx += 1
    tnm = f"_w76_ft{tidx}"
    fp_vars = set(re.findall(r"\b(?:f32|f64)\s+([A-Za-z_][A-Za-z0-9_]*)\b", sig_str + "\n" + "\n".join(decls)))
    mul_re = re.compile(
        r"(?<![A-Za-z0-9_.>/])"
        r"([A-Za-z_][A-Za-z0-9_]*(?:(?:->|\.)[A-Za-z_][A-Za-z0-9_]*)*|\d+\.\d+[fF]?)"
        r"\s*\*\s*"
        r"([A-Za-z_][A-Za-z0-9_]*(?:(?:->|\.)[A-Za-z_][A-Za-z0-9_]*)*|\d+\.\d+[fF]?)"
        r"(?![A-Za-z0-9_.>*/\[])"
    )
    emitted = 0
    for si in range(lo, hi):
        if emitted >= 8:
            break
        ln = stmts[si]
        s = ln.strip()
        if not s or "=" not in s or not s.endswith(";") or any(k in s for k in ("if ", "if(", "for ", "for(", "while ", "while(", "return ", "{", "}")):
            continue
        if "+" not in s and "-" not in s:
            continue
        lhs_tok = s.split("=", 1)[0].strip()
        if lhs_tok not in fp_vars and not any(tok in s for tok in (".", "(f32)", "temp_f", "var_f")):
            continue
        # Ensure previous statement isn't a one-line unbraced condition
        prev_ne = next((stmts[pi].strip() for pi in range(si - 1, -1, -1) if stmts[pi].strip()), "")
        if prev_ne.endswith(")") or prev_ne == "else":
            continue
        _, rhs_part = s.split("=", 1)
        eq_pos = ln.find("=")
        mm = mul_re.search(ln, eq_pos + 1)
        if not mm:
            continue
        # Require another arithmetic op (`+`/`-`/`*`) outside matched mul so splitting changes schedule/CSE
        rest_rhs = ln[eq_pos + 1 : mm.start()] + ln[mm.end() :]
        if "+" not in rest_rhs and "-" not in rest_rhs:
            continue
        ind = re.match(r"^([ \t]*)", ln).group(1)
        expr_m = f"{mm.group(1)} * {mm.group(2)}"
        new_ln = ln[: mm.start()] + tnm + ln[mm.end() :]
        nstmts = list(stmts[:si]) + [f"{ind}{tnm} = {expr_m};", new_ln] + list(stmts[si + 1 :])
        ndecls = [f"    f32 {tnm};"] + list(decls)
        add_fn(f"{btag}_w76exfp_{emitted}", _reassemble(hdr_str, sig_str, ndecls, nstmts))
        emitted += 1


def _w76_fp_comm_and_decl_swap(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, add_fn, lo: int, hi: int) -> None:
    """Member/field commutative `+`/`*` swaps in [lo, hi) + adjacent active local decl swaps."""
    hi = min(len(stmts), hi)
    lo = max(0, lo)
    term_p = r"(?:[A-Za-z_][A-Za-z0-9_]*(?:(?:->|\.)[A-Za-z_][A-Za-z0-9_]*|\[[A-Za-z0-9_]+\])*|\d+\.\d+[fF]?)"
    comm_re = re.compile(rf"(?<![A-Za-z0-9_.>*/\-+])({term_p})\s*(\+|\*)\s*({term_p})(?![A-Za-z0-9_.>*/\[])")
    em_c = 0
    for si in range(lo, hi):
        if em_c >= 10:
            break
        ln = stmts[si]
        s = ln.strip()
        if not s or s.startswith(("#", "//", "/*")) or "->" not in s and "." not in s and "[" not in s:
            continue
        for mm in comm_re.finditer(ln):
            if em_c >= 10:
                break
            a_t, op_t, b_t = mm.groups()
            if a_t == b_t:
                continue
            pre_ctx = ln[: mm.start()].rstrip()
            post_ctx = ln[mm.end() :].lstrip()
            if op_t == "+" and (pre_ctx.endswith(("-", "*", "/")) or post_ctx.startswith(("*", "/"))):
                continue
            if op_t == "*" and (pre_ctx.endswith(("/", "%")) or post_ctx.startswith(("/", "%"))):
                continue
            if "." not in a_t and "->" not in a_t and "[" not in a_t and "." not in b_t and "->" not in b_t and "[" not in b_t:
                continue
            sw = ln[: mm.start()] + f"{b_t} {op_t} {a_t}" + ln[mm.end() :]
            nstmts = list(stmts)
            nstmts[si] = sw
            add_fn(f"{btag}_w76comm_{em_c}", _reassemble(hdr_str, sig_str, decls, nstmts))
            em_c += 1

    if decls and len(decls) >= 2:
        win_txt = "\n".join(stmts[lo:hi])
        scalar_re = re.compile(r"^[ \t]*(?:register\s+)?(?:f32|f64|s32|u32|s16|u16|s8|u8|void)\s*\*?\s*([A-Za-z_][A-Za-z0-9_]*)\s*;\s*$")
        em_d = 0
        for di in range(len(decls) - 1):
            if em_d >= 8:
                break
            m1 = scalar_re.match(decls[di])
            m2 = scalar_re.match(decls[di + 1])
            if not m1 or not m2:
                continue
            n1, n2 = m1.group(1), m2.group(1)
            if re.search(rf"\b{re.escape(n1)}\b", win_txt) and re.search(rf"\b{re.escape(n2)}\b", win_txt):
                nd = list(decls)
                nd[di], nd[di + 1] = nd[di + 1], nd[di]
                add_fn(f"{btag}_w76dsw_{em_d}", _reassemble(hdr_str, sig_str, nd, stmts))
                em_d += 1


def _w76_frame_8b_nudge(btag: str, hdr_str: str, sig_str: str, decls: list, stmts: list, frame_delta: int, add_fn, lo: int, hi: int) -> None:
    """When abs(cand_fs - target_fs) in (8, 16), nudge 1-2 active scalars with `register` or `volatile`."""
    if abs(frame_delta) not in (8, 16) or not decls:
        return
    hi = min(len(stmts), hi)
    lo = max(0, lo)
    full_txt = "\n".join(stmts)
    win_txt = "\n".join(stmts[lo:hi])
    decl_re = re.compile(r"^([ \t]*)(u8|s8|u16|s16|u32|s32|f32|f64|void)\s*(\**)\s*([A-Za-z_][A-Za-z0-9_]*)\s*;\s*$")
    cands = []
    for di, dln in enumerate(decls):
        md = decl_re.match(dln)
        if not md:
            continue
        ind, bt, ptrs, nm = md.groups()
        if frame_delta > 0 and bt in ("f32", "f64") and not ptrs:
            continue
        if re.search(rf"&\s*\b{re.escape(nm)}\b", full_txt):
            continue
        wcnt = len(re.findall(rf"\b{re.escape(nm)}\b", win_txt))
        fcnt = len(re.findall(rf"\b{re.escape(nm)}\b", full_txt))
        if fcnt >= 2:
            cands.append((wcnt, fcnt, di, ind, bt, ptrs, nm))
    cands.sort(key=lambda x: (-x[0], -x[1], x[2]))
    qual = "register" if frame_delta > 0 else "volatile"
    em = 0
    for _, _, di, ind, bt, ptrs, nm in cands[:4]:
        nd = list(decls)
        nd[di] = f"{ind}{qual} {bt} {ptrs}{nm};"
        add_fn(f"{btag}_w76nud_{qual[:3]}{em}", _reassemble(hdr_str, sig_str, nd, stmts))
        em += 1
    if len(cands) >= 2:
        nd2 = list(decls)
        for _, _, di, ind, bt, ptrs, nm in cands[:2]:
            nd2[di] = f"{ind}{qual} {bt} {ptrs}{nm};"
        add_fn(f"{btag}_w76nud_{qual[:3]}_pair", _reassemble(hdr_str, sig_str, nd2, stmts))


def _locate_diff_hotspot_windows(stmts: list, target_lines: list, cand_lines: list, win_radius: int = 14) -> list:
    """Locate up to 2 C statement windows `[w_lo, w_hi)` centered at the first and densest ASM divergence."""
    if not stmts or not target_lines or not cand_lines:
        return []
    t_insns = [ln.strip() for ln in target_lines if ln.strip() and not ln.strip().endswith(":")]
    g_insns = [ln.strip() for ln in cand_lines if ln.strip() and not ln.strip().endswith(":")]
    if not t_insns or not g_insns:
        return []

    t_mnems = [ln.split(None, 1)[0] for ln in t_insns]
    g_mnems = [ln.split(None, 1)[0] for ln in g_insns]
    sm = difflib.SequenceMatcher(None, t_mnems, g_mnems, autojunk=False)
    mismatch_pts = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            mismatch_pts.append((i1, max(1, i2 - i1)))
        else:
            for k in range(i2 - i1):
                if t_insns[i1 + k] != g_insns[j1 + k]:
                    mismatch_pts.append((i1 + k, 1))
    if not mismatch_pts:
        return []

    first_asm = mismatch_pts[0][0]
    chosen_asm = [first_asm]
    # Also pick densest trailing/secondary mismatch cluster at least 20% further down the function
    min_sep = max(6, len(t_insns) // 5)
    bucket_scores = {}
    bkt_sz = max(8, len(t_insns) // 10)
    for idx_a, wt in mismatch_pts:
        if idx_a >= first_asm + min_sep:
            b = idx_a // bkt_sz
            bucket_scores[b] = bucket_scores.get(b, 0) + wt
    if bucket_scores:
        best_b = max(bucket_scores.items(), key=lambda kv: (kv[1], -kv[0]))[0]
        dense_asm = min(len(t_insns) - 1, best_b * bkt_sz + bkt_sz // 2)
        chosen_asm.append(dense_asm)

    callee_lines = {}
    for s_idx, ln in enumerate(stmts):
        for mc in re.finditer(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(", ln):
            callee_lines.setdefault(mc.group(1), []).append(s_idx)

    windows = []
    for asm_i in chosen_asm:
        prop_s = int(len(stmts) * asm_i / max(1, len(t_insns)))
        best_s = prop_s
        best_dist = 10**9
        for k in range(max(0, asm_i - 8), min(len(t_insns), asm_i + 9)):
            mj = re.search(r"\bjal\s+([A-Za-z_][A-Za-z0-9_]*)\b", t_insns[k])
            if mj and mj.group(1) in callee_lines:
                for cand_s in callee_lines[mj.group(1)]:
                    d = abs(cand_s - prop_s)
                    if d < best_dist and d <= max(20, len(stmts) // 3):
                        best_dist = d
                        best_s = cand_s
        w_lo = max(0, best_s - win_radius)
        w_hi = min(len(stmts), best_s + win_radius + 1)
        if not any(w_lo < o_hi and w_hi > o_lo for o_lo, o_hi in windows):
            windows.append((w_lo, w_hi))
    return windows


def _generate_hotspot_window_mutations(
    btag: str,
    hdr_str: str,
    sig_str: str,
    decls: list,
    stmts: list,
    windows: list,
    add_pri,
    target_lines: list = None,
    cand_lines: list = None,
) -> None:
    """Emit surgical priority mutations targeted specifically at diff hotspot statement windows."""
    if not windows or not stmts:
        return
    assign_re = re.compile(r"^\s*[^=;{}/]+=\s*[^;{}]+;\s*$")
    narrow_cast_re = re.compile(r"\*(\s*)\(\s*(u8|s8|uchar|byte|sbyte|u16|s16|ushort|word|short)\s*\*\s*\)")
    narrow_flip = {"u8": "s8", "uchar": "s8", "byte": "s8", "s8": "u8", "sbyte": "u8", "u16": "s16", "ushort": "s16", "word": "s16", "s16": "u16", "short": "u16"}
    relop_inv = {"==": "!=", "!=": "==", "<": ">=", "<=": ">", ">": "<=", ">=": "<"}
    ifop_re = re.compile(r"([ \t]*)if\s*\(\s*([^;{}()&|\n]+?)\s*(==|!=|<=|>=|<|>)\s*([^;{}()&|\n]+?)\s*\)\s*\{([^{}]*)\}\s*else\s*\{([^{}]*)\}", flags=re.S)
    dmode = _analyze_diff_mode(target_lines, cand_lines) if (target_lines and cand_lines) else {"frame_delta": 0}
    w0_lo, w0_hi = windows[0]
    _w76_frame_8b_nudge(btag, hdr_str, sig_str, decls, stmts, dmode["frame_delta"], add_pri, w0_lo, w0_hi)

    for w_i, (w_lo, w_hi) in enumerate(windows[:2]):
        wt = f"{btag}_hs{w_i}"
        # 0. Wave 76 O(N) first-divergence regalloc / FPR-swap mutators in hotspot window
        _w76_inline_single_use_temp(wt, hdr_str, sig_str, decls, stmts, add_pri, w_lo, w_hi)
        _w76_extract_fp_subexpr(wt, hdr_str, sig_str, decls, stmts, add_pri, w_lo, w_hi)
        _w76_fp_comm_and_decl_swap(wt, hdr_str, sig_str, decls, stmts, add_pri, w_lo, w_hi)

        # 1. Adjacent assignment swaps inside hotspot window (up to 20)
        swaps = 0
        for si in range(w_lo, min(w_hi, len(stmts) - 1)):
            s1, s2 = stmts[si], stmts[si + 1]
            if not (assign_re.match(s1) and assign_re.match(s2)):
                continue
            if any(k in s1 or k in s2 for k in ("return ", "if ", "for ", "while ", "goto ", "switch ")):
                continue
            l1, r1 = s1.split("=", 1)
            l2, r2 = s2.split("=", 1)
            t1_l = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", l1))
            t1_r = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", r1))
            t2_l = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", l2))
            t2_r = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", r2))
            is_ptr1 = "*" in l1 or "->" in l1 or bool(re.search(r"\[\s*(?:0x[0-9a-fA-F]+|\d+)\s*\]", l1))
            is_ptr2 = "*" in l2 or "->" in l2 or bool(re.search(r"\[\s*(?:0x[0-9a-fA-F]+|\d+)\s*\]", l2))
            if (is_ptr1 and is_ptr2 and l1.strip() != l2.strip() and not (t1_l & t2_r) and not (t2_l & t1_r)) or (
                not (t1_l & (t2_l | t2_r)) and not (t2_l & (t1_l | t1_r))
            ):
                sw = list(stmts)
                sw[si], sw[si + 1] = s2, s1
                add_pri(f"{wt}_sw{si}", _reassemble(hdr_str, sig_str, decls, sw))
                swaps += 1
                if swaps >= 20:
                    break

        # 2. Narrow cast flips, relop/if-else flips, commutative swaps strictly in window slice
        win_txt = "\n".join(stmts[w_lo:w_hi])
        pre_lines = stmts[:w_lo]
        post_lines = stmts[w_hi:]
        for fk, m_io in enumerate(ifop_re.finditer(win_txt)):
            if fk >= 6:
                break
            ind, lhs_e, op_e, rhs_e, blk_a, blk_b = m_io.groups()
            fl = win_txt[:m_io.start()] + f"{ind}if ({lhs_e.strip()} {relop_inv[op_e]} {rhs_e.strip()}) {{{blk_b}}} else {{{blk_a}}}" + win_txt[m_io.end():]
            add_pri(f"{wt}_ifop{fk}", _reassemble(hdr_str, sig_str, decls, pre_lines + fl.splitlines() + post_lines))
        for ck, mc in enumerate(narrow_cast_re.finditer(win_txt)):
            if ck >= 8:
                break
            rep = narrow_flip.get(mc.group(2))
            if rep:
                nc = win_txt[:mc.start()] + f"*({rep} *)" + win_txt[mc.end():]
                add_pri(f"{wt}_cflip{ck}", _reassemble(hdr_str, sig_str, decls, pre_lines + nc.splitlines() + post_lines))
        for mk, mm in enumerate(re.finditer(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*(\+|\*)\s*([A-Za-z_][A-Za-z0-9_]*)\b", win_txt)):
            if mk >= 6:
                break
            a_v, op_v, b_v = mm.groups()
            if a_v != b_v:
                sw = win_txt[:mm.start()] + f"{b_v} {op_v} {a_v}" + win_txt[mm.end():]
                add_pri(f"{wt}_comm{mk}", _reassemble(hdr_str, sig_str, decls, pre_lines + sw.splitlines() + post_lines))

        # 3. `register` hint & decl-front move for top-3 scalar locals active inside window
        if decls:
            full_stmt_txt = "\n".join(stmts)
            win_tok_counts = {}
            for di, dln in enumerate(decls):
                md_r = re.match(r"^([ \t]*)(u8|s8|u16|s16|u32|s32|f32|void)\s*(\**)\s*([A-Za-z_][A-Za-z0-9_]*)\s*;\s*$", dln)
                if not md_r:
                    continue
                ind_r, bt_r, pt_r, v_nm = md_r.groups()
                wcnt = len(re.findall(rf"\b{re.escape(v_nm)}\b", win_txt))
                if wcnt >= 1:
                    win_tok_counts[di] = (wcnt, ind_r, bt_r, pt_r, v_nm)
            for rk, (di, (wcnt, ind_r, bt_r, pt_r, v_nm)) in enumerate(sorted(win_tok_counts.items(), key=lambda kv: -kv[1][0])[:3]):
                if bt_r != "f32" and not re.search(rf"&\s*\b{re.escape(v_nm)}\b", full_stmt_txt):
                    nd_reg = list(decls)
                    nd_reg[di] = f"{ind_r}register {bt_r} {pt_r}{v_nm};"
                    add_pri(f"{wt}_reg{rk}", _reassemble(hdr_str, sig_str, nd_reg, stmts))
                if di >= 2:
                    nd_front = [decls[di]] + decls[:di] + decls[di + 1 :]
                    add_pri(f"{wt}_dfront{rk}", _reassemble(hdr_str, sig_str, nd_front, stmts))

        # 4. Window-scoped m2c SSA/float-cast/goto-loop cleanups
        _w75_ssa_copy_collapse(wt, hdr_str, sig_str, decls, stmts, add_pri, lo=w_lo, hi=w_hi)
        _w75_int_to_float_split(wt, hdr_str, sig_str, decls, stmts, add_pri, lo=w_lo, hi=w_hi)
        _w75_goto_loop_variants(wt, hdr_str, sig_str, decls, stmts, add_pri, lo=w_lo, hi=w_hi)


def _generate_mutations_unscoped(
    src_tag: str,
    standalone_c: str,
    all_cand_tus: list,
    retail_bases: list = None,
    sym_to_vma: dict = None,
    vma_to_sym: dict = None,
    callee_sigs: dict = None,
) -> list:
    """Generate distinct C TU variants across an entire standalone C TU."""
    if callee_sigs is None:
        callee_sigs = {}

    seen = set()
    priority_variants = []
    w66_variants = []
    variants = []

    def add_pri(tag: str, code: str):
        if code not in seen:
            seen.add(code)
            priority_variants.append((tag, code))

    def add_w66(tag: str, code: str):
        if code not in seen:
            seen.add(code)
            w66_variants.append((tag, code))

    def add_var(tag: str, code: str):
        if code not in seen:
            seen.add(code)
            variants.append((tag, code))

    base_sources = [(src_tag, standalone_c)] + list(all_cand_tus)
    for btag, bcode in base_sources:
        add_pri(btag, bcode)
        parsed = _split_hdr_and_fn(bcode)
        if not parsed:
            continue
        hdr_str, sig_str, decls, stmts = parsed
        stmt_txt = "\n".join(stmts)

        # 0. Automated `void -> s32 / void*` & rom_callees.h extern-return-type mutations (high priority, never starved)
        for mtag, mcode in _generate_extern_ret_mutations(hdr_str, sig_str, decls, stmts, btag, callee_sigs):
            add_pri(mtag, mcode)

        # 1. Local variable declaration order permutations (controls pseudo-reg numbering!)
        if 2 <= len(decls) <= 48:
            # Reverse order
            add_var(f"{btag}_decl_rev", _reassemble(hdr_str, sig_str, list(reversed(decls)), stmts))
            # Rotations & adjacent swaps
            for k in range(1, min(len(decls), 8)):
                rot = decls[k:] + decls[:k]
                add_var(f"{btag}_decl_rot{k}", _reassemble(hdr_str, sig_str, rot, stmts))
            for k in range(min(len(decls) - 1, 8)):
                sw = list(decls)
                sw[k], sw[k + 1] = sw[k + 1], sw[k]
                add_var(f"{btag}_decl_sw{k}", _reassemble(hdr_str, sig_str, sw, stmts))
            buf_idxs = [di for di, dln in enumerate(decls) if _is_buffer_decl(dln)]
            if len(buf_idxs) >= 2:
                buf_rev = list(decls)
                for a_i, b_i in zip(buf_idxs, reversed(buf_idxs)):
                    buf_rev[a_i] = decls[b_i]
                add_var(f"{btag}_decl_bufrev", _reassemble(hdr_str, sig_str, buf_rev, stmts))
            _w66_decl_order_variants(btag, hdr_str, sig_str, decls, stmts, add_w66)

        # Wave 66 GCC 2.95 tie-breaker families (temp split, ternary, loops, float reassociation)
        _w66_temp_split_variants(btag, hdr_str, sig_str, decls, stmts, add_w66)
        _w66_ternary_variants(btag, hdr_str, sig_str, decls, stmts, add_w66)
        _w66_loop_variants(btag, hdr_str, sig_str, decls, stmts, add_w66)
        _w66_float_reassoc_variants(btag, hdr_str, sig_str, decls, stmts, add_w66)

        # 2. Inline single-use temp assignments across 1 or 2 lines (`v = expr; ... use(v);`)
        if decls and len(stmts) >= 2:
            new_stmts = list(stmts)
            new_decls = list(decls)
            inlined_any = False
            i = 0
            while i + 1 < len(new_stmts):
                m1 = re.match(r"^(\s*)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^;()]+);$", new_stmts[i])
                if m1:
                    indent, vnm, rhs = m1.groups()
                    total_uses = len(re.findall(rf"\b{re.escape(vnm)}\b", "\n".join(new_stmts)))
                    popped_this = False
                    if total_uses == 2:
                        for step in (1, 2):
                            if i + step < len(new_stmts) and re.search(rf"\b{re.escape(vnm)}\b", new_stmts[i + step]):
                                new_stmts[i + step] = re.sub(rf"\b{re.escape(vnm)}\b", lambda m, _r=f"({rhs.strip()})": _r, new_stmts[i + step], count=1)
                                new_stmts.pop(i)
                                new_decls = [d for d in new_decls if not re.search(rf"\b{re.escape(vnm)}\b\s*;", d)]
                                inlined_any = True
                                popped_this = True
                                break
                        # BUGFIX cmatch_v2-exec 2026-11-14: gate on THIS iteration's pop,
                        # not the sticky inlined_any — otherwise after one success any later
                        # non-inlinable assignment statement skips i+=1 forever (wedged scan).
                        if popped_this:
                            continue
                i += 1
            if inlined_any:
                add_var(f"{btag}_inline_tmp", _reassemble(hdr_str, sig_str, new_decls, new_stmts))

        # 2b. Ghidra `(&sym +/- byte_offset)` where `extern s32/u32/... sym;` scaled pointer arith by 2/4
        u8addr_syms = []
        for hm_u8 in re.finditer(
            r"^extern\s+(?:s32|u32|int|uint|f32|s16|u16|short|ushort|undefined4|undefined2)\s+([A-Za-z_][A-Za-z0-9_]*)\s*;",
            hdr_str,
            flags=re.M,
        ):
            sym_nm = hm_u8.group(1)
            if re.search(rf"&\s*{re.escape(sym_nm)}\s*[+-]", stmt_txt):
                u8addr_syms.append(sym_nm)
        if u8addr_syms:
            u8_hdr = hdr_str
            for sym_nm in u8addr_syms:
                u8_hdr = re.sub(
                    rf"^extern\s+(?:s32|u32|int|uint|f32|s16|u16|short|ushort|undefined4|undefined2)\s+{re.escape(sym_nm)}\s*;",
                    f"extern u8 {sym_nm};",
                    u8_hdr,
                    flags=re.M,
                )
            add_var(f"{btag}_u8addr", _reassemble(u8_hdr, sig_str, decls, stmts))
            if re.search(r"\bchar\s+", sig_str):
                u8_sig = re.sub(r"\bchar\s+", "u8 ", sig_str)
                add_var(f"{btag}_u8addr_u8arg", _reassemble(u8_hdr, u8_sig, decls, stmts))

        # 3. Parameter mask narrowing / widening
        #    (a) s32 argN + `(argN & 0xFFFF)` -> `u16 argN`
        for mask_hex, c_narrow in (("0xFFFF", "u16"), ("0xffff", "u16"), ("0xFF", "u8"), ("0xff", "u8")):
            for pm in re.finditer(r"\b(?:int|s32|u32|uint|undefined4)\s+([A-Za-z_][A-Za-z0-9_]*)\b", sig_str):
                pnm = pm.group(1)
                pat_mask = re.compile(rf"\(?\b{re.escape(pnm)}\s*&\s*{mask_hex}U?\)?")
                if pat_mask.search(stmt_txt):
                    nsig = re.sub(rf"\b(?:int|s32|u32|uint|undefined4)(\s+{re.escape(pnm)}\b)", rf"{c_narrow}\1", sig_str)
                    nstmt = pat_mask.sub(pnm, stmt_txt).splitlines()
                    add_var(f"{btag}_narrow_{pnm}", _reassemble(hdr_str, nsig, decls, nstmt))

        #    (b) narrow param `u16/undefined2/ushort pnm` -> `s32 pnm` masked at use sites
        for c_narrow_re, mask_str in ((r"\b(?:u16|ushort|undefined2|word)", "0xFFFF"), (r"\b(?:u8|uchar|byte|undefined1)", "0xFF")):
            for pm in re.finditer(rf"{c_narrow_re}\s+([A-Za-z_][A-Za-z0-9_]*)\b", sig_str):
                pnm = pm.group(1)
                nsig = re.sub(rf"{c_narrow_re}(\s+{re.escape(pnm)}\b)", r"s32\1", sig_str)
                nstmt = re.sub(rf"\b{re.escape(pnm)}\b", f"({pnm} & {mask_str})", stmt_txt).splitlines()
                add_var(f"{btag}_widen_{pnm}", _reassemble(hdr_str, nsig, decls, nstmt))
                # Also extract masked param into a local at top of function!
                tmp_nm = f"masked_{pnm}"
                ndecls = [f"  s32 {tmp_nm};"] + list(decls)
                nstmt2 = [f"  {tmp_nm} = {pnm} & {mask_str};"] + re.sub(rf"\b{re.escape(pnm)}\b", tmp_nm, stmt_txt).splitlines()
                add_var(f"{btag}_widen_tmp_{pnm}", _reassemble(hdr_str, nsig, ndecls, nstmt2))

        # 4. Universal MEM_IN_STRUCT_P struct-member wrapping (both m2c and Ghidra forms, incl. offset 0!)
        struct_defs = []
        seen_st = {}

        def _make_st(vtype: str, off_v: int) -> str:
            key = (vtype, off_v)
            if key not in seen_st:
                st_nm = f"_st_{vtype.replace('*', 'p').replace(' ', '')}_{off_v:x}"
                seen_st[key] = st_nm
                if off_v == 0:
                    struct_defs.append(f"struct {st_nm} {{ {vtype} fld; }};")
                else:
                    struct_defs.append(f"struct {st_nm} {{ u8 _pad[{off_v}]; {vtype} fld; }};")
            return seen_st[key]

        nstmt_s = stmt_txt
        # 4a. m2c non-zero offset: `(*(T *)((s8 *)(P) + (OFF)))`
        off_cast_re = re.compile(r"\(\*\(\s*([A-Za-z0-9_*\s]+?)\s*\*\)\(\(s8\s*\*\)\(([^()]+)\)\s*\+\s*\((0x[0-9a-fA-F]+|\d+)\)\)\)")
        nstmt_s = off_cast_re.sub(
            lambda m: f"((struct {_make_st(m.group(1).strip(), int(m.group(3), 0))} *)({m.group(2)}))->fld"
            if 0 <= int(m.group(3), 0) <= 0x4000 else m.group(0),
            nstmt_s,
        )
        # 4b. m2c zero offset: `(*(T *)(P))`
        zero_cast_re = re.compile(r"\(\*\(\s*([A-Za-z0-9_*\s]+?)\s*\*\)\(([A-Za-z_][A-Za-z0-9_]*)\)\)")
        nstmt_s = zero_cast_re.sub(
            lambda m: f"((struct {_make_st(m.group(1).strip(), 0)} *)({m.group(2)}))->fld",
            nstmt_s,
        )
        # 4c. Ghidra integer-base offset: `*(T *)(ident + OFF)`
        gh_off_re = re.compile(r"\*\(\s*([A-Za-z0-9_*\s]+?)\s*\*\)\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)")
        # Only apply when ident is an int/s32/u32 scalar variable/global (byte offset), not typed pointer!
        ptr_idents = set(re.findall(r"\*\s*([A-Za-z_][A-Za-z0-9_]*)\b", sig_str + "\n" + "\n".join(decls)))
        nstmt_s = gh_off_re.sub(
            lambda m: f"((struct {_make_st(m.group(1).strip(), int(m.group(3), 0))} *)({m.group(2)}))->fld"
            if (m.group(2) not in ptr_idents and 0 < int(m.group(3), 0) <= 0x4000) else m.group(0),
            nstmt_s,
        )
        # 4d. Direct pointer dereference `*p` at offset 0 for pointer params/locals `T *p`
        for p_m in re.finditer(r"\b([A-Za-z_][A-Za-z0-9_]*(?:\s+\*+)?)\s*\*\s*([A-Za-z_][A-Za-z0-9_]*)\b", sig_str + "\n" + "\n".join(decls)):
            pt_base, pv_nm = p_m.group(1).strip(), p_m.group(2).strip()
            if pt_base == "void":
                continue
            if re.search(rf"(?<![A-Za-z0-9_*])\*\s*{re.escape(pv_nm)}\b", nstmt_s):
                st0 = _make_st(pt_base, 0)
                nstmt_s = re.sub(rf"(?<![A-Za-z0-9_*])\*\s*{re.escape(pv_nm)}\b", f"((struct {st0} *)({pv_nm}))->fld", nstmt_s)

        if struct_defs and nstmt_s != stmt_txt:
            nhdr = hdr_str + "\n".join(struct_defs) + "\n"
            add_var(f"{btag}_memstruct", _reassemble(nhdr, sig_str, decls, nstmt_s.splitlines()))

        # 5. Volatile global qualifier variant (prevents global load/store CSE or reordering)
        if "extern " in hdr_str:
            vhdr = re.sub(r"^extern\s+(?!volatile\b)([A-Za-z0-9_*\s]+?\s+[A-Za-z_][A-Za-z0-9_]*\s*;)$",
                          r"extern volatile \1", hdr_str, flags=re.M)
            if vhdr != hdr_str:
                add_var(f"{btag}_volglob", _reassemble(vhdr, sig_str, decls, stmts))

        # 6. Void -> return value recovery on small helpers (e.g. `*p = **p;` -> `ret = *p; *p = *ret; return ret;`)
        if sig_str.lstrip().startswith("void "):
            m_deref2 = re.search(r"^\s*\*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*\*\*\1\s*;\s*$", stmt_txt, flags=re.M)
            if m_deref2:
                pnm = m_deref2.group(1)
                nsig = re.sub(r"^\s*void\b", "void *", sig_str, count=1)
                add_var(
                    f"{btag}_ret_pop",
                    _reassemble(hdr_str, nsig, ["  void **ret_node;"], [f"  ret_node = (void **)*{pnm};", f"  *{pnm} = (s32)*ret_node;", "  return ret_node;"]),
                )

        # 7. Commutative addition operand swap & scale-offset temp extraction (`s32 scale_off = idx * K;`)
        idx_scale_re = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*\s*(?:\*\s*(?:0x[0-9a-fA-F]+|\d+)|<<\s*\d+))")
        m_sc = idx_scale_re.search(stmt_txt)
        if m_sc and "+" in stmt_txt:
            sc_expr = m_sc.group(1)
            sc_decls = list(decls) + ["  s32 scale_off;"]
            sc_stmts = [f"  scale_off = {sc_expr};"] + stmt_txt.replace(sc_expr, "scale_off", 1).splitlines()
            add_var(f"{btag}_scaletmp", _reassemble(hdr_str, sig_str, sc_decls, sc_stmts))
            if re.match(r"^\s*(?:undefined4|u32|s32|int|uint)\b", sig_str) and "return *(undefined4 *)" in stmt_txt:
                fsig = re.sub(r"^\s*(?:undefined4|u32|s32|int|uint)\b", "f32", sig_str, count=1)
                sc_stmts_f = [s.replace("return *(undefined4 *)", "return *(f32 *)") for s in sc_stmts]
                add_var(f"{btag}_scaletmp_f32", _reassemble(hdr_str, fsig, sc_decls, sc_stmts_f))

        scale_add_re = re.compile(r"(\*\([A-Za-z0-9_*\s]+\)\([^()]+\)|\b[A-Za-z_][A-Za-z0-9_]*\b)\s*\+\s*(\b[A-Za-z_][A-Za-z0-9_]*\s*(?:\*\s*(?:0x[0-9a-fA-F]+|\d+)|<<\s*\d+))")
        if scale_add_re.search(stmt_txt):
            sw_scale = scale_add_re.sub(r"\2 + \1", stmt_txt)
            add_var(f"{btag}_commscale", _reassemble(hdr_str, sig_str, decls, sw_scale.splitlines()))
            if re.match(r"^\s*(?:undefined4|u32|s32|int|uint)\b", sig_str) and "return *(undefined4 *)" in sw_scale:
                fsig = re.sub(r"^\s*(?:undefined4|u32|s32|int|uint)\b", "f32", sig_str, count=1)
                add_var(f"{btag}_commscale_f32", _reassemble(hdr_str, fsig, decls, sw_scale.replace("return *(undefined4 *)", "return *(f32 *)").splitlines()))

        comm_matches = list(re.finditer(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\+\s*([A-Za-z_][A-Za-z0-9_]*)\b", stmt_txt))
        for cm_idx, cm in enumerate(comm_matches[:4]):
            lhs_v, rhs_v = cm.group(1), cm.group(2)
            if lhs_v != rhs_v:
                swapped_txt = stmt_txt[:cm.start()] + f"{rhs_v} + {lhs_v}" + stmt_txt[cm.end():]
                add_var(f"{btag}_commadd{cm_idx}", _reassemble(hdr_str, sig_str, decls, swapped_txt.splitlines()))

        # 8. Signed -1 immediate vs 0xff (`addiu $2,$0,-1` vs `addiu $2,$0,0xff` on byte stores / returns)
        if re.search(r"\b0x[fF][fF]U?\b", stmt_txt):
            neg1_txt = re.sub(r"\b0x[fF][fF]U?\b", "(-1)", stmt_txt)
            nsig_s8 = re.sub(r"^\s*(?:byte|u8|uchar|undefined1)\b", "s8", sig_str, count=1)
            nhdr_s8 = re.sub(r"\bextern\s+(?:u8|byte|uchar|undefined1)\b", "extern s8", hdr_str)
            add_var(f"{btag}_neg1", _reassemble(nhdr_s8, nsig_s8, decls, neg1_txt.splitlines()))

        # 9. Float return recovery (`undefined4/int/s32 fn(...)` -> `f32 fn(...)` when returning `*(undefined4 *)(...)`)
        if re.match(r"^\s*(?:undefined4|u32|s32|int|uint)\b", sig_str) and "return *(undefined4 *)" in stmt_txt:
            fsig = re.sub(r"^\s*(?:undefined4|u32|s32|int|uint)\b", "f32", sig_str, count=1)
            fstmt = stmt_txt.replace("return *(undefined4 *)", "return *(f32 *)")
            add_var(f"{btag}_ret_f32", _reassemble(hdr_str, fsig, decls, fstmt.splitlines()))

        # 10. Local s32 <-> u32 and s16 <-> u16 signedness flips (all-at-once + per-local)
        if decls:
            if any(re.match(r"^\s*s32\s+", d) for d in decls):
                decls_u = [re.sub(r"^(\s*)s32\b", r"\1u32", d, count=1) for d in decls]
                add_var(f"{btag}_loc_u32", _reassemble(hdr_str, sig_str, decls_u, stmts))
            if any(re.match(r"^\s*u32\s+", d) for d in decls):
                decls_s = [re.sub(r"^(\s*)u32\b", r"\1s32", d, count=1) for d in decls]
                add_var(f"{btag}_loc_s32", _reassemble(hdr_str, sig_str, decls_s, stmts))
            flip_pairs = {"s32": "u32", "u32": "s32", "s16": "u16", "u16": "s16"}
            loc_flips = 0
            for di, dln in enumerate(decls):
                ml_f = re.match(r"^(\s*)(s32|u32|s16|u16)(\s+[A-Za-z_][A-Za-z0-9_]*\s*;.*)$", dln)
                if not ml_f:
                    continue
                d_one = list(decls)
                d_one[di] = f"{ml_f.group(1)}{flip_pairs[ml_f.group(2)]}{ml_f.group(3)}"
                add_var(f"{btag}_locflip_{loc_flips}", _reassemble(hdr_str, sig_str, d_one, stmts))
                loc_flips += 1
                if loc_flips >= 16:
                    break

        # 11. `extern f32/f64 sym;` -> `extern const f32/f64 sym;`
        if "extern f32 " in hdr_str or "extern f64 " in hdr_str:
            chdr = re.sub(r"^extern\s+(?!const\b)(f32|f64)\s+", r"extern const \1 ", hdr_str, flags=re.M)
            if chdr != hdr_str:
                add_var(f"{btag}_constfp", _reassemble(chdr, sig_str, decls, stmts))

        # 12. Compound-assign expansion / contraction (`a += b;` <-> `a = a + b;`)
        comp_expand = re.sub(
            r"^(\s*)([A-Za-z_][A-Za-z0-9_]*)\s*(\+|-|\||&)=\s*([^;]+);",
            lambda m: f"{m.group(1)}{m.group(2)} = {m.group(2)} {m.group(3)} ({m.group(4).strip()});",
            stmt_txt,
            flags=re.M,
        )
        if comp_expand != stmt_txt:
            add_var(f"{btag}_expassign", _reassemble(hdr_str, sig_str, decls, comp_expand.splitlines()))
        comp_contract = re.sub(
            r"^(\s*)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*\2\s*(\+|-|\||&)\s*([^;]+);",
            lambda m: f"{m.group(1)}{m.group(2)} {m.group(3)}= {m.group(4).strip()};",
            stmt_txt,
            flags=re.M,
        )
        if comp_contract != stmt_txt:
            add_var(f"{btag}_ctractassign", _reassemble(hdr_str, sig_str, decls, comp_contract.splitlines()))

        # 13. Commutative `&` / `|` operand swap
        bit_matches = list(re.finditer(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*(&|\|)\s*([A-Za-z_][A-Za-z0-9_]*)\b", stmt_txt))
        for bm_idx, bm in enumerate(bit_matches[:3]):
            lhs_v, op_b, rhs_v = bm.group(1), bm.group(2), bm.group(3)
            if lhs_v != rhs_v:
                swapped_b = stmt_txt[:bm.start()] + f"{rhs_v} {op_b} {lhs_v}" + stmt_txt[bm.end():]
                add_var(f"{btag}_commbit{bm_idx}", _reassemble(hdr_str, sig_str, decls, swapped_b.splitlines()))

        # 14. `if (!cond) { A } else { B }` <-> `if (cond) { B } else { A }` + simple relop polarity flips
        ifflip_re = re.compile(
            r"([ \t]*)if\s*\(\s*!\s*([A-Za-z0-9_().->\[\]]+)\s*\)\s*\{([^{}]*)\}\s*else\s*\{([^{}]*)\}",
            flags=re.S,
        )
        for fk, m_if in enumerate(ifflip_re.finditer(stmt_txt)):
            if fk >= 6:
                break
            ind, cond_e, blk_a, blk_b = m_if.groups()
            flipped = (
                stmt_txt[:m_if.start()]
                + f"{ind}if ({cond_e}) {{{blk_b}}} else {{{blk_a}}}"
                + stmt_txt[m_if.end():]
            )
            ftag = f"{btag}_ifflip" if fk == 0 else f"{btag}_ifflip{fk}"
            add_var(ftag, _reassemble(hdr_str, sig_str, decls, flipped.splitlines()))

        relop_inv = {"==": "!=", "!=": "==", "<": ">=", "<=": ">", ">": "<=", ">=": "<"}
        ifop_re = re.compile(
            r"([ \t]*)if\s*\(\s*([^;{}()&|\n]+?)\s*(==|!=|<=|>=|<|>)\s*([^;{}()&|\n]+?)\s*\)\s*\{([^{}]*)\}\s*else\s*\{([^{}]*)\}",
            flags=re.S,
        )
        for fk, m_io in enumerate(ifop_re.finditer(stmt_txt)):
            if fk >= 6:
                break
            ind, lhs_e, op_e, rhs_e, blk_a, blk_b = m_io.groups()
            flipped = (
                stmt_txt[:m_io.start()]
                + f"{ind}if ({lhs_e.strip()} {relop_inv[op_e]} {rhs_e.strip()}) {{{blk_b}}} else {{{blk_a}}}"
                + stmt_txt[m_io.end():]
            )
            add_var(f"{btag}_ifopflip{fk}", _reassemble(hdr_str, sig_str, decls, flipped.splitlines()))

        # --- WAVE-G1 families (cmatch-waveG 2026-11-14): Step-D proven cast-signatures
        # promoted from hand fixes into automated mutation families. ---

        # 15. Narrow-deref cast signedness flips (lh<->lhu / lb<->lbu; the single
        #     most productive dw=1 signature class in Steps A/D). Only DEREFERENCE
        #     casts (`*(T *)(`) flip — bare arithmetic `(s8 *)(p) + off` scaffolding
        #     is codegen-neutral and deliberately untouched.
        CAST_U8 = ("undefined1", "unsigned char", "u8", "uchar", "byte")
        CAST_S8 = ("signed char", "int8_t", "s8", "sbyte")
        CAST_U16 = ("unsigned short", "undefined2", "uint16_t", "u16", "ushort", "word")
        CAST_S16 = ("sword", "int16_t", "short", "s16")
        narrow_cast_re = re.compile(
            r"\*(\s*)\(\s*((?:"
            + "|".join(sorted(CAST_U8 + CAST_S8 + CAST_U16 + CAST_S16, key=len, reverse=True))
            + r"))\s*\*\s*\)"
        )
        def _cast_flip_tok(tok: str):
            t = tok.strip().lower()
            if t in CAST_U8:
                return "s8"
            if t in CAST_S8:
                return "u8"
            if t in CAST_U16:
                return "s16"
            if t in CAST_S16:
                return "u16"
            return None

        ncast_matches = list(narrow_cast_re.finditer(stmt_txt))
        if ncast_matches:
            flip_spans = [(m.start(), m.end(), _cast_flip_tok(m.group(2))) for m in ncast_matches]
            flip_spans = [fs for fs in flip_spans if fs[2]]
            if flip_spans:
                def _apply_flips(picked_idx):
                    out = []
                    prev = 0
                    for k, (st, en, rep) in enumerate(flip_spans):
                        if k in picked_idx:
                            out.append(stmt_txt[prev:st])
                            out.append("*(" + rep + " *)")
                            prev = en
                    out.append(stmt_txt[prev:])
                    return "".join(out)

                all_idx = set(range(len(flip_spans)))
                add_var(f"{btag}_castflip_all", _reassemble(hdr_str, sig_str, decls, _apply_flips(all_idx).splitlines()))
                for k in range(min(len(flip_spans), 10)):
                    add_var(f"{btag}_castflip{k}", _reassemble(hdr_str, sig_str, decls, _apply_flips({k}).splitlines()))

        # 16. Full-word return materialization (`return EXPR;` -> `ret_w = EXPR;
        #     return ret_w;` with s32 local; proven on ovl_sub_4108cbbc where it
        #     killed gcc's return-truncation andi) + return-type signedness flips.
        ret_line_re = re.compile(r"^(\s*)return\s+([^;()]+(?:\([^()]*\))?[^;()]*);\s*$")
        ret_hits = [(j, ret_line_re.match(s)) for j, s in enumerate(stmts)]
        ret_hits = [(j, mm) for j, mm in ret_hits if mm and not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*|-?\d+|0x[0-9a-fA-F]+", mm.group(2).strip())]
        for r_i, (r_j, r_mm) in enumerate(ret_hits[:2]):
            ind_r, expr_r = r_mm.groups()
            rn = f"ret_w{'' if r_i == 0 else str(r_i)}"
            new_stmts = list(stmts)
            new_stmts[r_j] = f"{ind_r}{rn} = {expr_r.strip()};\n{ind_r}return {rn};"
            add_var(f"{btag}_retmat{r_i}", _reassemble(hdr_str, sig_str, [f"    s32 {rn};"] + decls, new_stmts))
            wrap_stmts = list(stmts)
            wrap_stmts[r_j] = f"{ind_r}return (s32){expr_r.strip()};"
            add_var(f"{btag}_retwrap{r_i}", _reassemble(hdr_str, sig_str, decls, wrap_stmts))
        rt_u = re.match(r"^(\s*)(?:undefined4|u32|uint)\b", sig_str)
        rt_s = re.match(r"^(\s*)(?:s32|int)\b", sig_str)
        if rt_u:
            add_var(f"{btag}_rt_s32", _reassemble(hdr_str, re.sub(r"^( *)(?:undefined4|u32|uint)\b", r"\1s32", sig_str, count=1), decls, stmts))
        elif rt_s:
            add_var(f"{btag}_rt_u32", _reassemble(hdr_str, re.sub(r"^( *)(?:s32|int)\b", r"\1u32", sig_str, count=1), decls, stmts))

        # 17. Power-of-two mul/div <-> shift spelling swaps (same value, different
        #     instruction mnemonic preference across era compilers).
        POW2 = {2: 1, 4: 2, 8: 3, 16: 4, 32: 5, 64: 6, 128: 7, 256: 8, 512: 9, 1024: 10, 2048: 11, 4096: 12}
        pow_alt = "|".join(str(k) for k in sorted(POW2))
        mul_re = re.compile(rf"(?<![\w.])([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*({pow_alt})(?![\w.])")
        div_re = re.compile(rf"(?<![\w.])([A-Za-z_][A-Za-z0-9_]*)\s*/\s*({pow_alt})(?![\w.])")
        shl_re = re.compile(r"(?<![\w.])([A-Za-z_][A-Za-z0-9_]*)\s*<<\s*(\d+)(?!\w)")
        shr_re = re.compile(r"(?<![\w.])([A-Za-z_][A-Za-z0-9_]*)\s*>>\s*(\d+)(?!\w)")
        psx_families = (
            ("multo", mul_re, lambda g1, g2: f"({g1} << {POW2[int(g2)]})"),
            ("shlto", shl_re, lambda g1, g2: f"({g1} * {1 << int(g2)})" if int(g2) <= 12 else None),
            ("divto", div_re, lambda g1, g2: f"({g1} >> {POW2[int(g2)]})"),
            ("shrto", shr_re, lambda g1, g2: f"({g1} / {1 << int(g2)})" if int(g2) <= 12 else None),
        )
        for fam_tag, fam_re, fam_fn in psx_families:
            hits = [m for m in fam_re.finditer(stmt_txt) if fam_fn(m.group(1), m.group(2))]
            if not hits:
                continue

            def _apply_psx(hits_l, picked):
                out = []
                prev = 0
                for k, mm in enumerate(hits_l):
                    if k in picked:
                        out.append(stmt_txt[prev:mm.start()])
                        out.append(fam_fn(mm.group(1), mm.group(2)))
                        prev = mm.end()
                out.append(stmt_txt[prev:])
                return "".join(out)

            add_var(f"{btag}_{fam_tag}_all", _reassemble(hdr_str, sig_str, decls, _apply_psx(hits, set(range(len(hits)))).splitlines()))
            for k in range(min(len(hits), 6)):
                add_var(f"{btag}_{fam_tag}{k}", _reassemble(hdr_str, sig_str, decls, _apply_psx(hits, {k}).splitlines()))

        # 18. Commuted pointer/index step (`*(T *)((base) + idx * stride + off)` -> `char *p = (char *)(base); p += idx * stride; *(T *)(p + off)`)
        ptr_step_re = re.compile(
            r"return\s+\(\*\(\s*([A-Za-z0-9_*\s]+?)\s*\*\)\(\(\s*(?:\(s8\s*\*\)\()?([A-Za-z0-9_*()\s+>.-]+?)\s*\+\s*\(?([A-Za-z_][A-Za-z0-9_]*\s*\*\s*(?:0x[0-9a-fA-F]+|\d+))\)?\s*(?:\+\s*\(?(0x[0-9a-fA-F]+|\d+)\)?)?\s*\)\)\s*;"
        )
        m_ps = ptr_step_re.search(stmt_txt)
        if m_ps and len(stmts) <= 6:
            rtp, b_e, st_e, k_off = m_ps.groups()
            off_part = f" + {k_off}" if k_off else ""
            new_decl_p = ["    char *perm_ptr_b;"] + list(decls)
            pre_l = [
                f"    perm_ptr_b = (char *)({b_e.strip()});",
                f"    perm_ptr_b += {st_e.strip()};",
                f"    return *({rtp.strip()} *)(perm_ptr_b{off_part});",
            ]
            rep_blk = ptr_step_re.sub("\n".join(pre_l), stmt_txt, count=1).splitlines()
            add_var(f"{btag}_ptrstep", _reassemble(hdr_str, sig_str, new_decl_p, rep_blk))

        # 19. Adjacent independent store / assignment swap (cures delay-slot store ordering)
        assign_re = re.compile(r"^\s*[^=;{}/]+=\s*[^;{}]+;\s*$")
        swaps_emitted = 0
        for idx_s in range(len(stmts) - 1):
            s1, s2 = stmts[idx_s], stmts[idx_s + 1]
            if not (assign_re.match(s1) and assign_re.match(s2)):
                continue
            if any(k in s1 or k in s2 for k in ("return ", "if ", "for ", "while ", "goto ", "switch ")):
                continue
            l1, r1 = s1.split("=", 1)
            l2, r2 = s2.split("=", 1)
            # Reject if either RHS contains a non-cast function call or shares mutable identifiers with the other statement
            t1_l = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", l1))
            t1_r = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", r1))
            t2_l = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", l2))
            t2_r = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", r2))
            # Allow sharing read-only base pointer when writing to distinct dereference offsets or distinct literal indices!
            is_ptr1 = "*" in l1 or "->" in l1 or bool(re.search(r"\[\s*(?:0x[0-9a-fA-F]+|\d+)\s*\]", l1))
            is_ptr2 = "*" in l2 or "->" in l2 or bool(re.search(r"\[\s*(?:0x[0-9a-fA-F]+|\d+)\s*\]", l2))
            if (is_ptr1 and is_ptr2 and l1.strip() != l2.strip() and not (t1_l & t2_r) and not (t2_l & t1_r)) or (
                not (t1_l & (t2_l | t2_r)) and not (t2_l & (t1_l | t1_r))
            ):
                sw_stmts = list(stmts)
                sw_stmts[idx_s], sw_stmts[idx_s + 1] = s2, s1
                add_var(f"{btag}_swapst{idx_s}", _reassemble(hdr_str, sig_str, decls, sw_stmts))
                swaps_emitted += 1
                if swaps_emitted >= 32:
                    break

        # 20. do-while loop de-rotation (`if (G) { do { B } while (C); }` -> `while (C) { B }`) + `&` -> `&&` in `if`
        if "do" in stmt_txt and "while" in stmt_txt:
            guarded_do_re = re.compile(
                r"(?P<ind>[ \t]*)if\s*\((?P<guard>[^\n{}]+)\)\s*\{\s*\n"
                r"[ \t]*do\s*\{\s*\n(?P<body>.*?)\n[ \t]*\}\s*while\s*\((?P<cond>[^\n{}]+)\)\s*;\s*\n[ \t]*\}",
                flags=re.S,
            )
            if guarded_do_re.search(stmt_txt):
                w1 = guarded_do_re.sub(
                    lambda mm: f"{mm.group('ind')}while ({mm.group('cond').strip()}) {{\n{mm.group('body')}\n{mm.group('ind')}}}",
                    stmt_txt,
                    count=1,
                )
                add_var(f"{btag}_derot_g", _reassemble(hdr_str, sig_str, decls, w1.splitlines()))
            bare_do_re = re.compile(
                r"(?P<ind>[ \t]*)do\s*\{\s*\n(?P<body>.*?)\n[ \t]*\}\s*while\s*\((?P<cond>[^\n{}]+)\)\s*;",
                flags=re.S,
            )
            if bare_do_re.search(stmt_txt):
                w2 = bare_do_re.sub(
                    lambda mm: f"{mm.group('ind')}while ({mm.group('cond').strip()}) {{\n{mm.group('body')}\n{mm.group('ind')}}}",
                    stmt_txt,
                    count=1,
                )
                add_var(f"{btag}_derot_b", _reassemble(hdr_str, sig_str, decls, w2.splitlines()))

        # 20b. Balanced-paren `&` <-> `&&` and `|` <-> `||` on top-level `if (...)` binary conditions
        def _iter_if_top_binops(txt: str):
            for m_hdr in re.finditer(r"\bif\s*\(", txt):
                p0 = m_hdr.end() - 1
                depth = 0
                p_end = -1
                top_ops = []
                i_c = p0
                n_c = len(txt)
                while i_c < n_c:
                    ch = txt[i_c]
                    if ch == "(":
                        depth += 1
                    elif ch == ")":
                        depth -= 1
                        if depth == 0:
                            p_end = i_c
                            break
                    elif depth == 1:
                        two = txt[i_c:i_c + 2]
                        if two in ("&&", "||"):
                            top_ops.append((i_c, i_c + 2, two))
                            i_c += 2
                            continue
                        if ch in ("&", "|") and txt[i_c - 1:i_c] != ch and txt[i_c + 1:i_c + 2] != ch:
                            top_ops.append((i_c, i_c + 1, ch))
                    i_c += 1
                if p_end != -1 and len(top_ops) == 1:
                    op_s, op_e, op_tok = top_ops[0]
                    lhs_s = txt[p0 + 1:op_s].strip()
                    rhs_s = txt[op_e:p_end].strip()
                    if lhs_s and rhs_s and "\n" not in lhs_s and "\n" not in rhs_s:
                        yield p0, p_end, lhs_s, op_tok, rhs_s

        log_cnt = {"&&": 0, "||": 0}
        bit_cnt = {"&": 0, "|": 0}
        for p0, p_end, lhs_s, op_tok, rhs_s in _iter_if_top_binops(stmt_txt):
            if op_tok in ("&", "|"):
                lop = "&&" if op_tok == "&" else "||"
                if log_cnt[lop] >= 6:
                    continue
                lhs_w = lhs_s if (lhs_s.startswith("(") and lhs_s.endswith(")")) else f"({lhs_s})"
                rhs_w = rhs_s if (rhs_s.startswith("(") and rhs_s.endswith(")")) else f"({rhs_s})"
                s_log = stmt_txt[:p0] + f"({lhs_w} {lop} {rhs_w})" + stmt_txt[p_end + 1:]
                if op_tok == "&":
                    tname = f"{btag}_iflogand" if log_cnt[lop] == 0 else f"{btag}_iflogand{log_cnt[lop]}"
                else:
                    tname = f"{btag}_iflogor{log_cnt[lop]}"
                add_var(tname, _reassemble(hdr_str, sig_str, decls, s_log.splitlines()))
                log_cnt[lop] += 1
            elif op_tok in ("&&", "||"):
                bop = "&" if op_tok == "&&" else "|"
                if bit_cnt[bop] >= 6 or "(" in rhs_s:
                    continue
                lhs_w = lhs_s if (lhs_s.startswith("(") and lhs_s.endswith(")")) else f"({lhs_s})"
                rhs_w = rhs_s if (rhs_s.startswith("(") and rhs_s.endswith(")")) else f"({rhs_s})"
                s_bit = stmt_txt[:p0] + f"({lhs_w} {bop} {rhs_w})" + stmt_txt[p_end + 1:]
                tprefix = "ifbitand" if bop == "&" else "ifbitor"
                add_var(f"{btag}_{tprefix}{bit_cnt[bop]}", _reassemble(hdr_str, sig_str, decls, s_bit.splitlines()))
                bit_cnt[bop] += 1

        # 21. Narrow parameter homing (`int`/`s32`/`u32` -> `u8`/`s8`/`u16`/`s16`) & widening (`undefined2`/`s16` -> `s32`/`u32`)
        m_sig = re.match(r"^(.*?\()(.*)(\)\s*\{?\s*)$", sig_str, flags=re.S)
        if m_sig:
            sig_pre, sig_params, sig_post = m_sig.groups()
            p_raw = [p.strip() for p in sig_params.split(",")] if sig_params.strip() and sig_params.strip() != "void" else []
            for pi, pdecl in enumerate(p_raw[:4]):
                m_pt = re.match(r"^(?:int|s32|uint|u32|unsigned\s+int)\s+([A-Za-z_][A-Za-z0-9_]*)$", pdecl)
                if m_pt:
                    pnm = m_pt.group(1)
                    for ntype in ("u8", "s8", "u16", "s16"):
                        new_ps = list(p_raw)
                        new_ps[pi] = f"{ntype} {pnm}"
                        add_var(f"{btag}_p{pi}_{ntype}", _reassemble(hdr_str, f"{sig_pre}{', '.join(new_ps)}{sig_post}", decls, stmts))
                m_pn = re.match(
                    r"^(?:undefined1|undefined2|u8|s8|u16|s16|byte|sbyte|uchar|ushort|char|short|unsigned\s+char|unsigned\s+short)\s+([A-Za-z_][A-Za-z0-9_]*)$",
                    pdecl,
                )
                if m_pn:
                    pnm = m_pn.group(1)
                    for wtype in ("s32", "u32", "u8", "u16"):
                        new_ps = list(p_raw)
                        new_ps[pi] = f"{wtype} {pnm}"
                        add_var(f"{btag}_pw{pi}_{wtype}", _reassemble(hdr_str, f"{sig_pre}{', '.join(new_ps)}{sig_post}", decls, stmts))

        # 22. Commutative cast-| swap & signed->unsigned char/short pointer deref load
        m_or_rhs = re.search(r"(=\s*\((?:u8|u16|u32)\)\s*\()([^;\n|]+?)\s*\|\s*([^;\n|]+?)(\)\s*;)", stmt_txt)
        if m_or_rhs:
            lhs_a, lhs_b = m_or_rhs.group(2).strip(), m_or_rhs.group(3).strip()
            s_or_sw = stmt_txt[:m_or_rhs.start()] + f"{m_or_rhs.group(1)}{lhs_b} | {lhs_a}{m_or_rhs.group(4)}" + stmt_txt[m_or_rhs.end():]
            add_var(f"{btag}_orswap", _reassemble(hdr_str, sig_str, decls, s_or_sw.splitlines()))
        if "*(short *)(" in stmt_txt:
            add_var(f"{btag}_ushortd", _reassemble(hdr_str, sig_str, decls, stmt_txt.replace("*(short *)(", "*(ushort *)(").splitlines()))
        if "*(char *)(" in stmt_txt:
            add_var(f"{btag}_uchard", _reassemble(hdr_str, sig_str, decls, stmt_txt.replace("*(char *)(", "*(uchar *)(").splitlines()))

        # 23a. Raw Data/BSS Hex -> g_data_<hex8> Symbolization (direct cast + materialized base_p local)
        raw_addr_re = re.compile(r"\b0x(400[4-9a-fA-F][0-9a-fA-F]{4}|410[b-fB-F][0-9a-fA-F]{4}|411[0-9a-fA-F]{5})\b")
        hdr_no_rofp = "\n".join(ln for ln in hdr_str.splitlines() if "@rodata_f" not in ln)
        raw_addrs = []
        for m_ra in raw_addr_re.finditer(stmt_txt):
            va = int(m_ra.group(0), 16)
            if (0x40044C00 <= va <= 0x4009FFFF) or (0x410B49B0 <= va <= 0x411FFFFF):
                if m_ra.group(0) not in raw_addrs:
                    raw_addrs.append(m_ra.group(0))
        if 1 <= len(raw_addrs) <= 3:
            sym_hdr_add = []
            sym_stmts_dir = list(stmts)
            sym_stmts_mat = list(stmts)
            mat_decls = list(decls)
            for idx_ra, lit_s in enumerate(raw_addrs):
                gnm = f"g_data_{int(lit_s, 16):08x}"
                if not re.search(rf"\b{gnm}\b", hdr_no_rofp):
                    sym_hdr_add.append(f"extern u8 {gnm};")
                sym_stmts_dir = [ln.replace(lit_s, f"((s32)&{gnm})") for ln in sym_stmts_dir]
                bp_nm = "base_ptr_p" if idx_ra == 0 else f"base_ptr_p{idx_ra}"
                if not re.search(rf"\b{bp_nm}\b", sig_str + "\n" + "\n".join(mat_decls) + "\n" + stmt_txt):
                    first_i = next((j for j, ln in enumerate(sym_stmts_mat) if lit_s in ln), -1)
                    if first_i != -1:
                        mat_decls.append(f"    s32 {bp_nm};")
                        sym_stmts_mat = [
                            (ln.replace(lit_s, bp_nm) if j >= first_i else ln)
                            for j, ln in enumerate(sym_stmts_mat)
                        ]
                        indent_m = re.match(r"^(\s*)", sym_stmts_mat[first_i]).group(1)
                        sym_stmts_mat.insert(first_i, f"{indent_m}{bp_nm} = (s32)&{gnm};")
            nhdr_sym = hdr_str + ("\n".join(sym_hdr_add) + "\n" if sym_hdr_add else "")
            add_var(f"{btag}_symaddr_dir", _reassemble(nhdr_sym, sig_str, decls, sym_stmts_dir))
            if sym_stmts_mat != stmts:
                add_var(f"{btag}_symaddr_mat", _reassemble(nhdr_sym, sig_str, mat_decls, sym_stmts_mat))

        # 23b. Elided Single-Arg Call Recovery (`if (-1 < EXPR) { ... = fn(); }` -> `s16 call_arg = EXPR; if (call_arg >= 0) { ... = fn(call_arg); }`)
        if not re.search(r"\bcall_arg\b", sig_str + "\n" + "\n".join(decls) + "\n" + stmt_txt):
            for idx_s, ln in enumerate(stmts):
                m_if0 = re.match(r"^(\s*)if\s*\(", ln)
                if not m_if0 or idx_s + 2 >= len(stmts):
                    continue
                open_p = ln.find("(", m_if0.start())
                depth = 0
                close_p = -1
                for ci in range(open_p, len(ln)):
                    if ln[ci] == "(":
                        depth += 1
                    elif ln[ci] == ")":
                        depth -= 1
                        if depth == 0:
                            close_p = ci
                            break
                if close_p == -1 or ln[close_p + 1:].strip() != "{":
                    continue
                cond_s = ln[open_p + 1:close_p].strip()
                expr_s = None
                if cond_s.startswith("-1 < "):
                    expr_s = cond_s[5:].strip()
                elif cond_s.endswith(" >= 0"):
                    expr_s = cond_s[:-5].strip()
                if not expr_s or "()" in expr_s:
                    continue
                call_ln = stmts[idx_s + 1]
                m_call = re.match(r"^(\s*(?:[A-Za-z_][A-Za-z0-9_]*\s*=\s*)?)([A-Za-z_][A-Za-z0-9_]*)\(\)\s*;\s*$", call_ln)
                if not m_call or stmts[idx_s + 2].strip() != "}":
                    continue
                fn_nm = m_call.group(2)
                if not re.search(rf"^extern\s+(?:s32|u32|int|void)\s+{re.escape(fn_nm)}\s*\(\s*\)\s*;", hdr_str, flags=re.M):
                    continue
                ind_if = m_if0.group(1)
                cs_type = "s16" if ("*(short *)" in expr_s or "*(s16 *)" in expr_s) else "s32"
                nhdr_arg = re.sub(
                    rf"^extern\s+(s32|u32|int|void)\s+{re.escape(fn_nm)}\s*\(\s*\)\s*;",
                    rf"extern \1 {fn_nm}({cs_type});",
                    hdr_str,
                    flags=re.M,
                )
                nstmts_arg = list(stmts)
                nstmts_arg[idx_s] = f"{ind_if}call_arg = {expr_s};\n{ind_if}if (call_arg >= 0) {{"
                nstmts_arg[idx_s + 1] = f"{m_call.group(1)}{fn_nm}(call_arg);"
                add_var(f"{btag}_callarg_{fn_nm}", _reassemble(nhdr_arg, sig_str, [f"    {cs_type} call_arg;"] + list(decls), nstmts_arg))
                break

        # 24-25. Optional global struct synthesis hooks (if provided by caller)
        pass

        # 26. FP-compare polarity flip (`if (A <= B)` -> `if (!(B >= A))`, `A < B` -> `!(B >= A)` / `!(A >= B)`)
        fp_cmp_re = re.compile(r"\bif\s*\(\s*([^;\n&|()]+?)\s*(<=|<|>=|>)\s*([^;\n&|()]+?)\s*\)")
        if re.search(r"\b(?:f32|f64|var_f|temp_f|arg_f)\b|\d+\.\d*f?", hdr_str + sig_str + "\n".join(decls) + "\n" + stmt_txt):
            inv_map = {"<=": ">", "<": ">=", ">=": "<", ">": "<="}
            sw_map = {"<=": ">=", "<": ">", ">=": "<=", ">": "<"}
            for fk, m_fp in enumerate(fp_cmp_re.finditer(stmt_txt)):
                if fk >= 6:
                    break
                a_e, op_f, b_e = m_fp.group(1).strip(), m_fp.group(2), m_fp.group(3).strip()
                k_suf = "" if fk == 0 else str(fk)
                for tag_s, rep_expr in (
                    ("notinv", f"if (!({a_e} {inv_map[op_f]} {b_e}))"),
                    ("notsw", f"if (!({b_e} {sw_map[op_f]} {a_e}))"),
                ):
                    s_fp = stmt_txt[:m_fp.start()] + rep_expr + stmt_txt[m_fp.end():]
                    add_var(f"{btag}_fpcmp{k_suf}_{tag_s}", _reassemble(hdr_str, sig_str, decls, s_fp.splitlines()))

        # 27. Bit-shift mask temp (`if (X & (1 << Y))` -> `perm_mask = 1 << Y; if (X & perm_mask)`)
        if not re.search(r"\bperm_mask\b", sig_str + "\n" + "\n".join(decls) + "\n" + stmt_txt):
            sh_mask_re = re.compile(r"^(\s*)if\s*\(\s*(.+?)\s*&\s*\(\s*(1U?)\s*<<\s*([A-Za-z_0-9]+)\s*\)\s*\)(.*)$")
            for idx_m, ln in enumerate(stmts):
                m_mk = sh_mask_re.match(ln)
                if m_mk:
                    ind_mk, lhs_mk, one_tok, sh_v, rest_mk = m_mk.groups()
                    n_stmts = list(stmts)
                    n_stmts[idx_m] = f"{ind_mk}perm_mask = {one_tok} << {sh_v};\n{ind_mk}if ({lhs_mk} & perm_mask){rest_mk}"
                    add_var(f"{btag}_shmask{idx_m}", _reassemble(hdr_str, sig_str, ["    s32 perm_mask;"] + list(decls), n_stmts))
                    break

        # 28. Live $f0/$v0 return-value recovery (`void fn` assigning f32/s32/u32 local before exit)
        if sig_str.lstrip().startswith("void ") and not re.search(r"\breturn\s+[^;]+;", stmt_txt):
            loc_types = {}
            for dln in decls:
                ml = re.match(r"^\s*(f32|float|s32|u32|int|unsigned int)\s+([A-Za-z_][A-Za-z0-9_]*)\s*;$", dln)
                if ml:
                    loc_types[ml.group(2)] = ml.group(1)
            ret_cands = []
            tail_nonempty = [ln for ln in stmts if ln.strip() and ln.strip() not in ("{", "}", "return;")][-10:]
            for ln in reversed(tail_nonempty):
                ma = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*[^=].*;$", ln)
                if ma and ma.group(1) in loc_types and ma.group(1) not in ret_cands:
                    ret_cands.append(ma.group(1))
            ret_cands.sort(key=lambda vn: (0 if loc_types[vn] in ("f32", "float") else 1))
            for vn in ret_cands[:2]:
                ctype_ret = loc_types[vn]
                nsig_ret = re.sub(r"^(\s*)void\b", rf"\1{ctype_ret}", sig_str, count=1)
                nstmts_ret = [re.sub(r"\breturn\s*;", f"return {vn};", ln) for ln in stmts]
                last_ne = next((ln.strip() for ln in reversed(nstmts_ret) if ln.strip()), "")
                if not re.match(rf"^return\s+{re.escape(vn)}\s*;$", last_ne):
                    nstmts_ret.append(f"    return {vn};")
                add_var(f"{btag}_liveret_{vn}", _reassemble(hdr_str, nsig_ret, decls, nstmts_ret))

        # 29. Unsigned right-shift flip (`sra/srav` -> `srl/srlv` via `(u32)` cast)
        u32_idents = set(re.findall(r"\b(?:u32|unsigned\s+int|unsigned\s+long|uint|ulong)\s+([A-Za-z_][A-Za-z0-9_]*)\b", sig_str + "\n" + "\n".join(decls)))
        u32_tok = "u32" if re.search(r"\bu32\b", hdr_str) else "unsigned int"
        shr_re = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*>>\s*([A-Za-z0-9_]+|\([^;()\n]+\))")
        shr_hits = []
        for m_sh in shr_re.finditer(stmt_txt):
            lhs_s = m_sh.group(1)
            prefix_s = stmt_txt[max(0, m_sh.start() - 20):m_sh.start()]
            if lhs_s in u32_idents or re.search(r"\(\s*(?:u32|unsigned\s+int)\s*\)\s*$", prefix_s):
                continue
            shr_hits.append(m_sh)
        if shr_hits:
            m0 = shr_hits[0]
            s_one = stmt_txt[:m0.start()] + f"(({u32_tok}){m0.group(1)} >> {m0.group(2)})" + stmt_txt[m0.end():]
            add_var(f"{btag}_ushr_flip", _reassemble(hdr_str, sig_str, decls, s_one.splitlines()))
            if len(shr_hits) > 1:
                parts = []
                pos = 0
                for mh in shr_hits:
                    parts.append(stmt_txt[pos:mh.start()])
                    parts.append(f"(({u32_tok}){mh.group(1)} >> {mh.group(2)})")
                    pos = mh.end()
                parts.append(stmt_txt[pos:])
                add_var(f"{btag}_ushr_flip_all", _reassemble(hdr_str, sig_str, decls, "".join(parts).splitlines()))

        # 30. Global array/pointer hoist before loop (`extern T sym[];` -> `perm_gptr = sym;` before loop)
        if not re.search(r"\bperm_gptr\b", sig_str + "\n" + "\n".join(decls) + "\n" + stmt_txt):
            hoisted = 0
            ext_arr_re = re.compile(
                r"^extern\s+(?:const\s+|volatile\s+)*(.+?\*\s*|\S+(?:\s+\S+)*?\s+)([A-Za-z_][A-Za-z0-9_]*)\s*(\[[^\]]*\])?\s*;$",
                flags=re.M,
            )
            for hm_g in ext_arr_re.finditer(hdr_str):
                raw_t, gsym, garr = hm_g.groups()
                raw_t = raw_t.strip()
                gstar = "*" if raw_t.endswith("*") else ""
                gbtype = raw_t[:-1].strip() if gstar else raw_t
                if not gbtype or gbtype == "void" or not (gstar or garr) or "(" in raw_t:
                    continue
                if not re.search(rf"\b{re.escape(gsym)}\s*\[", stmt_txt):
                    continue
                idx_lp = None
                for li, ln_s in enumerate(stmts):
                    if re.match(r"^\s*(?:for|while)\s*\(|^\s*do\s*\{", ln_s):
                        if any(re.search(rf"\b{re.escape(gsym)}\s*\[", l2) for l2 in stmts[li:]):
                            prev_s = next((stmts[pi].strip() for pi in range(li - 1, -1, -1) if stmts[pi].strip()), "")
                            if not (prev_s.endswith(")") or prev_s == "else"):
                                idx_lp = li
                            break
                if idx_lp is not None:
                    ind_lp = re.match(r"^(\s*)", stmts[idx_lp]).group(1)
                    ptr_decl = f"    {gbtype.strip()} **perm_gptr;" if (gstar and garr) else f"    {gbtype.strip()} *perm_gptr;"
                    nstmts_h = list(stmts[:idx_lp]) + [f"{ind_lp}perm_gptr = {gsym};"] + [
                        re.sub(rf"\b{re.escape(gsym)}\s*\[", "perm_gptr[", l2) for l2 in stmts[idx_lp:]
                    ]
                    add_var(f"{btag}_hoist_{gsym}", _reassemble(hdr_str, sig_str, [ptr_decl] + list(decls), nstmts_h))
                    hoisted += 1
                    if hoisted >= 2:
                        break

        # 31. Repeated `f32` literal hoist & single-use `f32` literal inline
        flit_re = re.compile(r"(?<![A-Za-z0-9_.])(-?\d+\.\d+f)\b")
        flit_counts = {}
        for m_fl in flit_re.finditer(stmt_txt):
            lit = m_fl.group(1)
            flit_counts[lit] = flit_counts.get(lit, 0) + 1
        rep_flits = [lit for lit, cnt in flit_counts.items() if cnt >= 2][:4]
        if rep_flits and "f32" in (hdr_str + sig_str + "\n".join(decls)):
            used_names = sig_str + "\n" + "\n".join(decls) + "\n" + stmt_txt
            ins_idx = next((li for li, ln_s in enumerate(stmts) if ln_s.strip() and not ln_s.strip().endswith(":")), 0)
            ind_fl = re.match(r"^(\s*)", stmts[ins_idx]).group(1) if stmts else "    "
            for fk, lit in enumerate(rep_flits):
                vnm = f"perm_flit_{fk}"
                if re.search(rf"\b{vnm}\b", used_names):
                    continue
                lit_pat = re.compile(rf"(?<![A-Za-z0-9_.]){re.escape(lit)}\b")
                replaced_stmts = [lit_pat.sub(vnm, ln) for ln in stmts]
                replaced_stmts.insert(ins_idx, f"{ind_fl}{vnm} = {lit};")
                add_var(f"{btag}_fhoist{fk}", _reassemble(hdr_str, sig_str, list(decls) + [f"    f32 {vnm};"], replaced_stmts))

        if decls and len(stmts) >= 2:
            f32_loc_names = set()
            for dln in decls:
                mfd = re.match(r"^\s*(?:f32|float)\s+([A-Za-z_][A-Za-z0-9_]*)\s*;$", dln)
                if mfd:
                    f32_loc_names.add(mfd.group(1))
            if f32_loc_names:
                for si, ln_s in enumerate(stmts):
                    m_fa = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(-?\d+\.\d+f)\s*;\s*$", ln_s)
                    if not m_fa or m_fa.group(1) not in f32_loc_names:
                        continue
                    vnm, lit = m_fa.group(1), m_fa.group(2)
                    if re.search(rf"&\s*{re.escape(vnm)}\b", stmt_txt):
                        continue
                    uses = len(re.findall(rf"\b{re.escape(vnm)}\b", stmt_txt))
                    if 2 <= uses <= 3:
                        n_stmts = [ln for sj, ln in enumerate(stmts) if sj != si]
                        n_txt = re.sub(rf"\b{re.escape(vnm)}\b", lit, "\n".join(n_stmts))
                        n_decls = [d for d in decls if not re.match(rf"^\s*(?:f32|float)\s+{re.escape(vnm)}\s*;$", d)]
                        add_var(f"{btag}_finline_{vnm}", _reassemble(hdr_str, sig_str, n_decls, n_txt.splitlines()))

        # 32. Simple `if / else if` equality chain -> `switch`
        sw_chain_re = re.compile(
            r"(?P<ind>[ \t]*)if\s*\(\s*(?P<id>[A-Za-z_][A-Za-z0-9_]*)\s*==\s*(?P<v0>-?(?:0x[0-9a-fA-F]+|\d+))\s*\)\s*\{(?P<b0>[^{}]*)\}\s*"
            r"else\s+if\s*\(\s*(?P=id)\s*==\s*(?P<v1>-?(?:0x[0-9a-fA-F]+|\d+))\s*\)\s*\{(?P<b1>[^{}]*)\}"
            r"(?:\s*else\s+if\s*\(\s*(?P=id)\s*==\s*(?P<v2>-?(?:0x[0-9a-fA-F]+|\d+))\s*\)\s*\{(?P<b2>[^{}]*)\})?"
            r"(?:\s*else\s*\{(?P<belse>[^{}]*)\})?",
            flags=re.S,
        )
        m_sw = sw_chain_re.search(stmt_txt)
        if m_sw:
            ind_sw = m_sw.group("ind")
            id_sw = m_sw.group("id")
            arms = [(m_sw.group("v0"), m_sw.group("b0")), (m_sw.group("v1"), m_sw.group("b1"))]
            if m_sw.group("v2") is not None:
                arms.append((m_sw.group("v2"), m_sw.group("b2")))
            b_else = m_sw.group("belse")
            all_arm_txt = "".join(b for _, b in arms) + (b_else or "")
            if not re.search(r"\bbreak\s*;", all_arm_txt):
                sw_lines = [f"{ind_sw}switch ({id_sw}) {{"]
                for val_s, body_s in arms:
                    sw_lines.append(f"{ind_sw}    case {val_s}:")
                    for bl in body_s.strip("\n").splitlines():
                        if bl.strip():
                            sw_lines.append(f"{ind_sw}        {bl.strip()}")
                    sw_lines.append(f"{ind_sw}        break;")
                if b_else is not None:
                    sw_lines.append(f"{ind_sw}    default:")
                    for bl in b_else.strip("\n").splitlines():
                        if bl.strip():
                            sw_lines.append(f"{ind_sw}        {bl.strip()}")
                    sw_lines.append(f"{ind_sw}        break;")
                sw_lines.append(f"{ind_sw}}}")
                s_sw = stmt_txt[:m_sw.start()] + "\n".join(sw_lines) + stmt_txt[m_sw.end():]
                add_var(f"{btag}_iftoswitch", _reassemble(hdr_str, sig_str, decls, s_sw.splitlines()))

        # 33. Wave 74/75 pointer-struct synthesis (all-at-once + top per-var) & stack-pad / register-hint priority mutations
        if btag == src_tag:
            if decls:
                reg_hits = []
                for di, dln in enumerate(decls):
                    md_r = re.match(
                        r"^([ \t]*)(u8|s8|u16|s16|u32|s32|void)\s*(\**)\s*([A-Za-z_][A-Za-z0-9_]*)\s*;\s*$",
                        dln,
                    )
                    if not md_r:
                        continue
                    v_nm = md_r.group(4)
                    if re.search(rf"&\s*\b{re.escape(v_nm)}\b", stmt_txt):
                        continue
                    ucnt = len(re.findall(rf"\b{re.escape(v_nm)}\b", stmt_txt))
                    if ucnt >= 2:
                        reg_hits.append((ucnt, di, md_r.group(1), md_r.group(2), md_r.group(3), v_nm))
                reg_hits.sort(key=lambda x: -x[0])
                for rk, (_, di, ind_r, bt_r, pt_r, vnm_r) in enumerate(reg_hits[:3]):
                    nd = list(decls)
                    nd[di] = f"{ind_r}register {bt_r} {pt_r}{vnm_r};"
                    add_pri(f"{btag}_reg{rk}", _reassemble(hdr_str, sig_str, nd, stmts))

        # 34. Wave 75 linear O(N) m2c cleanup mutators (SSA copy collapse, (f32) cast split, goto->do-while)
        _w75_ssa_copy_collapse(btag, hdr_str, sig_str, decls, stmts, add_var)
        _w75_int_to_float_split(btag, hdr_str, sig_str, decls, stmts, add_var)
        _w75_goto_loop_variants(btag, hdr_str, sig_str, decls, stmts, add_var)

    return (priority_variants + w66_variants + variants)[:384]


# ---------------------------------------------------------------------------
# Standalone compilation, disassembly, scoring, and beam-search hill-climber
# ---------------------------------------------------------------------------


def _mask_reloc_word(w: int) -> int:
    """Zero J/JAL 26-bit target and 16-bit %hi/%lo immediates for unlinked .o vs ROM."""
    op = (w >> 26) & 0x3F
    if op in (0x02, 0x03):
        return w & 0xFC000000
    if op in (0x0F, 0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x31, 0x35, 0x39, 0x3D):
        return w & 0xFFFF0000
    return w


def _opcode_key(w: int) -> tuple:
    op = (w >> 26) & 0x3F
    if op == 0x00:
        return (op, w & 0x3F)
    if op == 0x01:
        return (op, (w >> 16) & 0x1F)
    if op == 0x11:
        rs = (w >> 21) & 0x1F
        return (op, rs, w & 0x3F if rs in (16, 17, 20, 21) else 0)
    return (op,)


def _disasm_bytes(raw: bytes, vma: int = 0) -> list:
    """Disassemble big-endian MIPS words into normalized lines for hotspot/alignment scoring."""
    n = len(raw) // 4
    if n == 0:
        return []
    words = struct.unpack(f">{n}I", raw[: n * 4])
    try:
        import rabbitizer

        out = []
        for i, w in enumerate(words):
            out.append(rabbitizer.Instruction(w, vram=vma + i * 4).disassemble())
        return out
    except ImportError:
        return [f"0x{w:08x}" for w in words]


def _extract_obj_section(obj_path: str, section: str) -> bytes:
    """Extract raw bytes of `section` from a compiled MIPS ELF .o."""
    raw, _, _ = inspect_obj_text_fast(obj_path, allowed_section=section, need_relocs=False)
    if raw:
        return raw
    for alt in (".text", ".main.text", ".ovl.text"):
        if alt != section:
            raw, _, _ = inspect_obj_text_fast(obj_path, allowed_section=alt, need_relocs=False)
            if raw:
                return raw
    with tempfile.TemporaryDirectory(prefix="mperm_sec_") as td:
        out_bin = os.path.join(td, "sec.bin")
        r = subprocess.run(
            [OBJCOPY, "-O", "binary", "--only-section", section, obj_path, out_bin],
            env=_tool_env(),
            capture_output=True,
        )
        if r.returncode == 0 and os.path.exists(out_bin):
            return open(out_bin, "rb").read()
    return b""


def _assemble_target_s(asm_path: str, section: str) -> bytes:
    """Assemble a MIPS .s target file and extract its text bytes."""
    with tempfile.TemporaryDirectory(prefix="mperm_asm_") as td:
        src_s = os.path.join(td, "target.s")
        obj_o = os.path.join(td, "target.o")
        raw_s = open(asm_path).read()
        if ".section" not in raw_s and ".text" not in raw_s:
            raw_s = f'.set noat\n.set noreorder\n.section {section}, "ax", @progbits\n' + raw_s
        open(src_s, "w").write(raw_s)
        subprocess.run(
            [GAS, "-EB", "-march=vr4300", "-mtune=vr4300", "-mabi=32", "-G", "0", "-o", obj_o, src_s],
            env=_tool_env(),
            check=True,
        )
        return _extract_obj_section(obj_o, section)


def _align_score(target_lines: list, cand_lines: list) -> dict:
    """Compute aligned instruction distance score (lower is better) and exact-line count."""
    if not target_lines:
        return {"score": 0, "exact_lines": 0, "percent": 100.0}
    sm = difflib.SequenceMatcher(None, target_lines, cand_lines, autojunk=False)
    exact = 0
    score = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            exact += i2 - i1
        elif tag == "replace":
            n_t = i2 - i1
            n_c = j2 - j1
            for k in range(min(n_t, n_c)):
                tl = target_lines[i1 + k].split()
                cl = cand_lines[j1 + k].split()
                if tl and cl and tl[0] == cl[0]:
                    score += 20  # same mnemonic, different register/imm
                else:
                    score += 60  # different instruction
            score += abs(n_t - n_c) * 100
        elif tag in ("delete", "insert"):
            score += ((i2 - i1) + (j2 - j1)) * 100
    pct = 100.0 * exact / max(len(target_lines), len(cand_lines), 1)
    return {"score": score, "exact_lines": exact, "percent": pct}


def score_candidate(
    code: str,
    target_bytes: bytes,
    target_lines: list,
    profile: str,
    section: str = ".text",
    include_dirs: list = None,
    mask_relocs: bool = True,
    vma: int = 0,
    td: str = None,
    hygiene: bool = True,
) -> dict:
    """Compile a single C variant with `profile` and score it against `target_bytes`."""
    if hygiene and _HYGIENE_BANNED_RE.search(code):
        return {"ok": False, "error": "hygiene: banned inline asm"}

    own_td = None
    if td is None:
        own_td = tempfile.TemporaryDirectory(prefix="mperm_sc_")
        td = own_td.name
    try:
        c_path = os.path.join(td, "cand.c")
        o_path = os.path.join(td, "cand.o")
        open(c_path, "w").write(code)
        ok, err = compile_c_with_profile(
            c_path,
            o_path,
            profile=profile,
            include_dirs=include_dirs or (),
            section_name=section,
        )
        if not ok or not os.path.exists(o_path):
            return {"ok": False, "error": (err or "compile failed").strip()[:200]}

        cand_bytes, _, reloc_words = inspect_obj_text_fast(o_path, allowed_section=section, need_relocs=mask_relocs)
        if not cand_bytes:
            return {"ok": False, "error": f"section {section!r} empty in compiled .o"}

        n_t = len(target_bytes) // 4
        n_c = len(cand_bytes) // 4
        n_min = min(n_t, n_c)
        t_words = struct.unpack(f">{n_t}I", target_bytes[: n_t * 4])
        c_words = struct.unpack(f">{n_c}I", cand_bytes[: n_c * 4])

        if mask_relocs:
            dw = count_unreloc_diff_words(cand_bytes, target_bytes, reloc_words)
        else:
            dw = abs(n_t - n_c) + sum(1 for i in range(n_min) if t_words[i] != c_words[i])

        op_match = sum(1 for i in range(n_min) if _opcode_key(t_words[i]) == _opcode_key(c_words[i]))
        equal_raw = dw == 0 and len(cand_bytes) == len(target_bytes)
        cand_lines = _disasm_bytes(cand_bytes, vma=vma)
        dist = _align_score(target_lines, cand_lines)
        return {
            "ok": True,
            "equal_raw": equal_raw,
            "dw": dw,
            "op_match_pct": 100.0 * op_match / max(n_t, n_c, 1),
            "got_size": len(cand_bytes),
            "retail_size": len(target_bytes),
            "profile": profile,
            "dist": dist,
            "cand_lines": cand_lines,
        }
    finally:
        if own_td is not None:
            own_td.cleanup()


def hillclimb_candidate(
    cand_c: str,
    target_bytes: bytes,
    profiles: list,
    section: str = ".text",
    include_dirs: list = None,
    mask_relocs: bool = True,
    vma: int = 0,
    rounds: int = 2,
    beam: int = 2,
    max_candidates: int = None,
    time_budget_s: float = None,
    objective: str = "dist",
    hygiene: bool = True,
) -> dict:
    """Run greedy beam-search micro-permutation hill-climbing on a standalone C TU."""
    rounds = max(1, int(rounds))
    beam = max(1, int(beam))
    inc_dirs = list(include_dirs or [])
    target_lines = _disasm_bytes(target_bytes, vma=vma)

    seen_pp = set()
    seen_codes = set()
    best = None
    baseline_res = None
    baseline_pct = 0.0
    failures = []
    tested_variants = 0
    generated_variants = 0
    has_perm_region = bool(_find_perm_regions(cand_c))
    t0 = time.monotonic()

    frontier = [("cand", cand_c, None, None)]
    rounds_run = 0

    with tempfile.TemporaryDirectory(prefix="mperm_hc_") as td:
        for rnd in range(rounds):
            if rnd > 0 and time_budget_s is not None and (time.monotonic() - t0) >= time_budget_s:
                break
            rounds_run = rnd + 1
            prev_best_key = best[0] if best is not None else None
            round_pool = []

            for f_idx, (ftag, fcode, fprof, f_cand_lines) in enumerate(frontier):
                if rnd > 0 and time_budget_s is not None and (time.monotonic() - t0) >= time_budget_s:
                    break
                variants = generate_mutations({"src_tag": ftag, "standalone_c": fcode}, [])

                def _build_hotspot_variants(clines):
                    hs_list = []
                    if not has_perm_region and clines:
                        parsed_hs = _split_hdr_and_fn(fcode)
                        if parsed_hs:
                            hs_wins = _locate_diff_hotspot_windows(parsed_hs[3], target_lines, clines)
                            if hs_wins:
                                hs_seen = {v_c for _, v_c in variants}

                                def _add_hs(htag, hcode):
                                    if hcode not in hs_seen:
                                        hs_seen.add(hcode)
                                        hs_list.append((htag, hcode))

                                _generate_hotspot_window_mutations(
                                    ftag,
                                    parsed_hs[0],
                                    parsed_hs[1],
                                    parsed_hs[2],
                                    parsed_hs[3],
                                    hs_wins,
                                    _add_hs,
                                    target_lines=target_lines,
                                    cand_lines=clines,
                                )
                    return hs_list[:48]

                if f_cand_lines:
                    hs_vars = _build_hotspot_variants(f_cand_lines)
                    if hs_vars:
                        variants = variants[:1] + hs_vars + variants[1:]

                eval_profs = list(profiles)
                if fprof and fprof in eval_profs and eval_profs[0] != fprof:
                    eval_profs = [fprof] + [p for p in eval_profs if p != fprof]

                parent_cap = max_candidates if max_candidates is not None else len(variants)
                generated_variants += min(len(variants), parent_cap)
                hs_injected_rnd0 = bool(f_cand_lines)
                v_idx = 0
                while v_idx < len(variants) and (max_candidates is None or v_idx < max_candidates):
                    vtag, vcode = variants[v_idx]
                    cur_vi = v_idx
                    v_idx += 1
                    if (rnd > 0 or cur_vi > 0) and time_budget_s is not None and (time.monotonic() - t0) >= time_budget_s:
                        break
                    if vcode in seen_codes and not (rnd == 0 and cur_vi == 0):
                        continue
                    seen_codes.add(vcode)

                    # Deduplicate identical preprocessed C outputs
                    cp = os.path.join(td, f"r{rnd}_f{f_idx}_v{cur_vi}.c")
                    ip = os.path.join(td, f"r{rnd}_f{f_idx}_v{cur_vi}.i")
                    open(cp, "w").write(vcode)
                    ok_cpp, _ = preproc_c_to_i(cp, ip, include_dirs=inc_dirs)
                    if ok_cpp and os.path.exists(ip):
                        pp_txt = open(ip).read()
                        ro_dirs = tuple(ln.strip() for ln in vcode.splitlines() if "@rodata_f" in ln)
                        pp_k = (ro_dirs, pp_txt)
                        if pp_k in seen_pp and not (rnd == 0 and cur_vi == 0):
                            continue
                        seen_pp.add(pp_k)

                    tested_variants += 1
                    cand_best = None
                    for prof in eval_profs:
                        res = score_candidate(
                            vcode,
                            target_bytes,
                            target_lines,
                            profile=prof,
                            section=section,
                            include_dirs=inc_dirs,
                            mask_relocs=mask_relocs,
                            vma=vma,
                            td=td,
                            hygiene=hygiene,
                        )
                        if not res["ok"]:
                            if len(failures) < 6:
                                failures.append((vtag, prof, res["error"]))
                            continue
                        cd = res["dist"]
                        if rnd == 0 and cur_vi == 0:
                            baseline_pct = max(baseline_pct, float(cd["percent"]))
                        elif objective == "exact_pareto" and not res["equal_raw"] and float(cd["percent"]) < baseline_pct - 2.0:
                            continue
                        neg_exact = -cd["exact_lines"] if objective == "exact_pareto" else 0
                        sz_diff_k = abs(res["got_size"] - res["retail_size"])
                        key = (
                            0 if res["equal_raw"] else 1,
                            neg_exact,
                            cd["score"],
                            res["dw"],
                            sz_diff_k,
                        )
                        if rnd == 0 and cur_vi == 0 and (baseline_res is None or key < baseline_res[0]):
                            baseline_res = (key, vtag, res)
                        if cand_best is None or key < cand_best[0]:
                            cand_best = (key, vtag, vcode, res)
                        if best is None or key < best[0]:
                            best = (key, vtag, vcode, res)
                        if res["equal_raw"]:
                            break

                    if cand_best is not None:
                        round_pool.append(cand_best)
                        if rnd == 0 and cur_vi == 0 and not hs_injected_rnd0 and not cand_best[3]["equal_raw"]:
                            hs_injected_rnd0 = True
                            hs_vars = _build_hotspot_variants(cand_best[3].get("cand_lines"))
                            if hs_vars:
                                variants = variants[:1] + hs_vars + variants[1:]
                                generated_variants += len(hs_vars)
                    if best is not None and best[3]["equal_raw"]:
                        break
                if best is not None and best[3]["equal_raw"]:
                    break

            if best is not None and best[3]["equal_raw"]:
                break
            if rnd > 0 and (best is None or prev_best_key is None or best[0] >= prev_best_key):
                break
            if not round_pool:
                break
            round_pool.sort(key=lambda item: item[0])
            next_frontier = []
            picked_codes = set()
            for item in round_pool:
                if item[2] in picked_codes:
                    continue
                picked_codes.add(item[2])
                next_frontier.append((item[1], item[2], item[3]["profile"], item[3].get("cand_lines")))
                if len(next_frontier) >= beam:
                    break
            if not next_frontier:
                break
            frontier = next_frontier

    return {
        "ok": best is not None,
        "best": best,
        "baseline": baseline_res,
        "tested_variants": tested_variants,
        "generated_variants": generated_variants,
        "failures": failures,
        "has_perm_region": has_perm_region,
        "rounds_run": rounds_run,
        "elapsed_s": time.monotonic() - t0,
    }


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Standalone Guided C Micro-Permuter & Beam-Search Hill-Climber for N64 MIPS matching."
    )
    ap.add_argument("--cand", required=True, help="Candidate C source file")
    tgt = ap.add_mutually_exclusive_group(required=True)
    tgt.add_argument("--rom", help="Retail big-endian .z64 ROM")
    tgt.add_argument("--ref-obj", help="Reference compiled MIPS .o file")
    tgt.add_argument("--target-asm", help="Target MIPS .s assembly file")
    ap.add_argument("--offset", type=lambda x: int(x, 0), default=0, help="Byte offset inside --rom")
    ap.add_argument("--size", type=lambda x: int(x, 0), default=0, help="Byte size inside --rom")
    ap.add_argument("--vma", type=lambda x: int(x, 0), default=0, help="Optional VRAM base for disassembly display")
    ap.add_argument("--section", default=".text", help="ELF section name (default: .text)")
    ap.add_argument(
        "--profile",
        default="gcc2951_w32_o2_r4k_asn64",
        help="Comma-separated compiler profile(s) from sn64_cc_wrap.py",
    )
    ap.add_argument("-I", "--include", action="append", default=[], help="Extra C include directory (repeatable)")
    ap.add_argument(
        "--mask-relocs",
        action="store_true",
        default=None,
        help="Mask J/JAL and %%hi/%%lo relocations (default: enabled for --rom, disabled for --ref-obj/--target-asm)",
    )
    ap.add_argument("--no-mask-relocs", dest="mask_relocs", action="store_false")
    ap.add_argument("--hillclimb", type=int, default=2, help="Greedy beam-search rounds (default: 2)")
    ap.add_argument("--beam", type=int, default=2, help="Beam width per round (default: 2)")
    ap.add_argument("--max-candidates", type=int, default=None, help="Max variants per frontier node")
    ap.add_argument("--time-budget", type=float, default=None, help="Wall-clock budget in seconds")
    ap.add_argument("--objective", choices=("dist", "exact_pareto"), default="dist")
    ap.add_argument("--out", default=None, help="Output path for improved/matched C (default: <cand>_best.c)")
    ap.add_argument("--no-hygiene", action="store_true", help="Disable Pure-C inline-asm ban during search")
    args = ap.parse_args()

    profiles = [p.strip() for p in args.profile.split(",") if p.strip()]
    for p in profiles:
        if p not in PROFILES:
            sys.stderr.write(f"Unknown compiler profile: {p!r}\n")
            return 2

    cand_c = open(args.cand).read()
    inc_dirs = list(args.include)
    cand_dir = os.path.dirname(os.path.abspath(args.cand))
    if cand_dir not in inc_dirs:
        inc_dirs.append(cand_dir)
    default_inc = os.path.join(_REPO_ROOT, "decomp", "include")
    if os.path.isdir(default_inc) and default_inc not in inc_dirs:
        inc_dirs.append(default_inc)

    if args.rom:
        rom = open(args.rom, "rb").read()
        if args.size <= 0:
            sys.stderr.write("--size is required with --rom\n")
            return 2
        target_bytes = rom[args.offset : args.offset + args.size]
        mask_relocs = True if args.mask_relocs is None else args.mask_relocs
    elif args.ref_obj:
        target_bytes = _extract_obj_section(args.ref_obj, args.section)
        mask_relocs = False if args.mask_relocs is None else args.mask_relocs
    else:
        target_bytes = _assemble_target_s(args.target_asm, args.section)
        mask_relocs = False if args.mask_relocs is None else args.mask_relocs

    if not target_bytes:
        sys.stderr.write("ERROR: target bytes empty!\n")
        return 2

    out = hillclimb_candidate(
        cand_c,
        target_bytes,
        profiles=profiles,
        section=args.section,
        include_dirs=inc_dirs,
        mask_relocs=mask_relocs,
        vma=args.vma,
        rounds=args.hillclimb,
        beam=args.beam,
        max_candidates=args.max_candidates,
        time_budget_s=args.time_budget,
        objective=args.objective,
        hygiene=not args.no_hygiene,
    )
    if not out["ok"]:
        sys.stderr.write(f"All {out['tested_variants']} variants failed to compile.\n")
        for vtag, prof, err in out["failures"][:4]:
            sys.stderr.write(f"  [{vtag} / {prof}] {err}\n")
        return 1

    best_key, best_tag, best_code, best_res = out["best"]
    base = out["baseline"]
    print(
        f"[micro_permuter] rounds={out['rounds_run']} tested={out['tested_variants']}/{out['generated_variants']} "
        f"elapsed={out['elapsed_s']:.1f}s perm_region={out['has_perm_region']}"
    )
    if base is not None:
        br = base[2]
        print(
            f"  baseline: profile={br['profile']} dw={br['dw']} "
            f"dist={br['dist']['percent']:.2f}% (score={br['dist']['score']}) "
            f"size={br['got_size']}/{br['retail_size']}B"
        )
    print(
        f"  best    : tag={best_tag} profile={best_res['profile']} "
        f"equal_raw={best_res['equal_raw']} dw={best_res['dw']} "
        f"dist={best_res['dist']['percent']:.2f}% (score={best_res['dist']['score']}) "
        f"op={best_res['op_match_pct']:.2f}% size={best_res['got_size']}/{best_res['retail_size']}B"
    )
    improved = base is None or best_key < base[0]
    if best_code != cand_c and (best_res["equal_raw"] or improved):
        best_path = args.out or (os.path.splitext(args.cand)[0] + "_best.c")
        open(best_path, "w").write(best_code)
        print(f"  saved_best: {best_path}")
    return 0 if best_res["equal_raw"] else 1


if __name__ == "__main__":
    sys.exit(main())
