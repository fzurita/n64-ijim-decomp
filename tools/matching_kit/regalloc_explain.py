#!/usr/bin/env python3
"""regalloc_explain.py — GCC 2.95 Register-Allocation Priority & Swap Explainer.

Explains hard-register swaps in GCC 2.95 (`local-alloc.c` `qty_compare` and
`global.c` `allocno_compare`), which rank pseudos by:

    pri = floor_log2(refs) * refs * 10000 // live_len

Two modes:
  1. Log analysis (`--diag-log cc1_diag.log --diff asm.diff`): parses structured
     `LREG_ALLOC` / `GREG_ALLOC` / `LREG_TIE` records and a unified retail-vs-
     candidate asm diff, maps each swapped hard register back to its pseudo/
     quantity/allocno, and computes the exact `refs` or `live_len` delta needed
     to flip the allocation order.
  2. Quick priority calculator (`--calc --refs R --len L --target-pri P`):
     directly solves `pri(R, L)` and the exact `refs` / `live_len` delta needed
     to beat or tie `P`.

Examples:
  python3 tools/matching_kit/regalloc_explain.py --diag-log cc1_diag.log --diff fn_diff.txt
  python3 tools/matching_kit/regalloc_explain.py --calc --refs 4 --len 18 --target-pri 6250
"""

import argparse
import json
import re
import sys


def pri_of(refs: int, length: int) -> int:
    if refs <= 0 or length <= 0:
        return 0
    return (refs.bit_length() - 1) * refs * 10000 // length


def min_refs_to_beat(pri: int, length: int, strict_gt: bool = True) -> int:
    """Smallest refs' >= 1 s.t. pri_of(refs', length) > pri (or >= if not strict)."""
    r = 1
    while r < (1 << 22):
        p = pri_of(r, length)
        if (p > pri) if strict_gt else (p >= pri):
            return r
        r += 1
    return -1


def min_len_to_beat(pri: int, refs: int, strict_gt: bool = True):
    """Largest live_len >= 1 s.t. pri_of(refs, live_len) beats pri (or None)."""
    base = pri_of(refs, 1)
    if (base > pri) if strict_gt else (base >= pri):
        lo, hi = 1, 100000
        while lo < hi:
            mid = (lo + hi + 1) // 2
            p = pri_of(refs, mid)
            if (p > pri) if strict_gt else (p >= pri):
                lo = mid
            else:
                hi = mid - 1
        return lo
    return None


REG_TOKEN = re.compile(r"\$[a-z][a-z0-9]*|\$zero|\$sp|\$gp|\$fp|\$ra")

REG_NORM = {
    2: "$v0", 3: "$v1", 4: "$a0", 5: "$a1", 6: "$a2", 7: "$a3",
    8: "$t0", 9: "$t1", 10: "$t2", 11: "$t3", 12: "$t4", 13: "$t5",
    14: "$t6", 15: "$t7", 16: "$s0", 17: "$s1", 18: "$s2", 19: "$s3",
    20: "$s4", 21: "$s5", 22: "$s6", 23: "$s7", 24: "$t8", 25: "$t9",
    29: "$sp", 30: "$fp", 31: "$ra",
}


def norm_reg(r: str) -> str:
    m = re.fullmatch(r"\$(\d+)", r or "")
    if m:
        return REG_NORM.get(int(m.group(1)), r)
    return r


def parse_diff(diff_text: str):
    """Return list of (retail_line, cand_line) mismatched pairs from unified diff."""
    pairs = []
    hunks = re.split(r"^@@.*$", diff_text, flags=re.M)
    for hunk in hunks[1:]:
        mlines = [l for l in hunk.splitlines() if l[:1] in "+-" and not l.startswith(("---", "+++"))]
        minus = [l[1:].strip() for l in mlines if l.startswith("-")]
        plus = [l[1:].strip() for l in mlines if l.startswith("+")]
        for i in range(max(len(minus), len(plus))):
            r = minus[i] if i < len(minus) else ""
            c = plus[i] if i < len(plus) else ""
            if r.replace(" ", "") != c.replace(" ", ""):
                pairs.append((r, c))
    return pairs


LREG_RE = re.compile(
    r"bb=\s*(\d+)\s+rk=\s*(\d+)\s+q(\d+)\s+\[([^\]]*)\]\s+(\S+)\s+->\s+(\$\w+)"
    r".*?pri=\s*(\d+)\s+\[(\d+)\.\.(\d+)\]"
)
LREG_LOG_RE = re.compile(
    r"LREG_ALLOC\s+bb=(\d+)\s+rank=(\d+)\s+qty=(\d+)\s+regs=\[([^\]]*)\]\s+mode=(\S+)"
    r"\s+pri=(\d+)\s+refs=(\d+)\s+birth=(\d+)\s+death=(\d+).*?chosen=(\$\w+|SPILL\w*)"
    r"(?:\s+alts=\[([^\]]*)\])?"
)
GREG_RE = re.compile(
    r"GREG_ALLOC\s+rank=(\d+)\s+allocno=(\d+)\s+reg=(\d+)\s+mode=(\S+)\s+pri=(\d+)"
    r"\s+refs=(\d+)\s+len=(\d+)\s+calls=(\d+)\s+assigned=(\S+)"
)


def parse_diag(diag_text: str):
    lreg = []
    seen = set()
    for m in LREG_LOG_RE.finditer(diag_text):
        regs = tuple(int(x) for x in re.findall(r"r(\d+)", m.group(4)))
        key = (int(m.group(1)), int(m.group(3)), regs)
        if key in seen:
            continue
        seen.add(key)
        lreg.append({
            "kind": "lreg", "bb": int(m.group(1)), "rank": int(m.group(2)),
            "qty": int(m.group(3)), "regs": list(regs), "mode": m.group(5),
            "chosen": m.group(10), "pri": int(m.group(6)),
            "birth": int(m.group(8)), "death": int(m.group(9)),
            "len": int(m.group(9)) - int(m.group(8)),
            "refs": int(m.group(7)),
            "alts": [a.strip() for a in (m.group(11) or "").split(",") if a.strip()],
        })
    for m in LREG_RE.finditer(diag_text):
        regs = tuple(int(x) for x in re.findall(r"r(\d+)", m.group(4)))
        key = (int(m.group(1)), int(m.group(3)), regs)
        if key in seen:
            continue
        seen.add(key)
        lreg.append({
            "kind": "lreg", "bb": int(m.group(1)), "rank": int(m.group(2)),
            "qty": int(m.group(3)), "regs": list(regs), "mode": m.group(5),
            "chosen": m.group(6), "pri": int(m.group(7)),
            "birth": int(m.group(8)), "death": int(m.group(9)),
            "len": int(m.group(9)) - int(m.group(8)),
            "refs": None, "alts": [],
        })
    greg = []
    for m in GREG_RE.finditer(diag_text):
        greg.append({
            "kind": "greg", "rank": int(m.group(1)), "allocno": int(m.group(2)),
            "reg": int(m.group(3)), "mode": m.group(4), "pri": int(m.group(5)),
            "refs": int(m.group(6)), "len": int(m.group(7)), "calls": int(m.group(8)),
            "chosen": m.group(9),
        })
    return lreg, greg


def main() -> int:
    ap = argparse.ArgumentParser(description="GCC 2.95 register-allocation priority & swap explainer.")
    ap.add_argument("--diag-log", action="append", default=[], help="cc1_diag log file(s) with LREG_ALLOC/GREG_ALLOC rows")
    ap.add_argument("--diff", default=None, help="Unified retail-vs-candidate asm diff file")
    ap.add_argument("--calc", action="store_true", help="Standalone priority flip calculator mode")
    ap.add_argument("--refs", type=int, default=None, help="Candidate pseudo refs (for --calc)")
    ap.add_argument("--len", dest="live_len", type=int, default=None, help="Candidate pseudo live length (for --calc)")
    ap.add_argument("--target-pri", type=int, default=None, help="Competitor priority to beat/tie (for --calc)")
    ap.add_argument("--json", action="store_true", help="Emit JSON output")
    args = ap.parse_args()

    if args.calc:
        if args.refs is None or args.live_len is None:
            sys.stderr.write("--calc requires --refs and --len\n")
            return 2
        cur_pri = pri_of(args.refs, args.live_len)
        res = {"refs": args.refs, "len": args.live_len, "pri": cur_pri}
        if args.target_pri is not None:
            res["target_pri"] = args.target_pri
            res["refs_to_beat"] = min_refs_to_beat(args.target_pri, args.live_len, strict_gt=True)
            res["refs_to_tie"] = min_refs_to_beat(args.target_pri, args.live_len, strict_gt=False)
            res["max_len_to_beat"] = min_len_to_beat(args.target_pri, args.refs, strict_gt=True)
            res["max_len_to_tie"] = min_len_to_beat(args.target_pri, args.refs, strict_gt=False)
        if args.json:
            print(json.dumps(res, indent=2))
        else:
            print(f"pri(refs={args.refs}, len={args.live_len}) = {cur_pri}")
            if args.target_pri is not None:
                print(
                    f"  to beat pri={args.target_pri}: "
                    f"refs {args.refs}->{res['refs_to_beat']} (or {res['refs_to_tie']} to tie); "
                    f"or shorten len {args.live_len}->{res['max_len_to_beat']} "
                    f"(tie <= {res['max_len_to_tie']})"
                )
        return 0

    if not args.diag_log:
        sys.stderr.write("Provide --diag-log <file> (and optionally --diff <file>) or --calc\n")
        return 2

    diag_text = "\n".join(open(p).read() for p in args.diag_log)
    diff_text = open(args.diff).read() if args.diff else ""
    lreg, greg = parse_diag(diag_text)
    pairs = parse_diff(diff_text)

    uniq_pairs = []
    seen = set()
    for rline, cline in pairs:
        for rr, cr in zip(REG_TOKEN.findall(rline), REG_TOKEN.findall(cline)):
            if rr != cr and (rr, cr) not in seen:
                seen.add((rr, cr))
                uniq_pairs.append((rr, cr))

    def qty_for_reg(retail_reg, cand_reg):
        holder_cand = [q for q in lreg + greg if norm_reg(q["chosen"]) == norm_reg(cand_reg)]
        holder_retail = [q for q in lreg + greg if norm_reg(q["chosen"]) == norm_reg(retail_reg)]
        if not holder_retail:
            holder_retail = [q for q in lreg if norm_reg(retail_reg) in [norm_reg(a) for a in q.get("alts", [])]]
        return holder_cand, holder_retail

    report = {
        "n_lreg_qtys": len(lreg),
        "n_greg_allocnos": len(greg),
        "diff_pairs": len(pairs),
        "reg_swaps": [list(p) for p in uniq_pairs],
        "swaps": [],
    }
    lines = [
        f"regalloc_explain: lreg={len(lreg)} greg={len(greg)} diff_pairs={len(pairs)} swaps={len(uniq_pairs)}"
    ]
    bad = sum(1 for g in greg if g["refs"] and pri_of(g["refs"], g["len"]) != g["pri"])
    if greg:
        lines.append(
            f"  pri formula check (greg): {len(greg) - bad}/{len(greg)} rows reproduce floor_log2(refs)*refs*10000/len"
        )

    for rr, cr in uniq_pairs:
        hold_c, hold_r = qty_for_reg(rr, cr)
        entry = {"retail_reg": rr, "cand_reg": cr, "cand_holders": [], "retail_holders": []}
        lines.append(f"\nSWAP retail {rr} vs cand {cr}:")
        for tag, holders in (("cand", hold_c), ("retail-reg holder in cand", hold_r)):
            for q in holders:
                e = dict(q)
                entry["cand_holders" if tag == "cand" else "retail_holders"].append(e)
                if q["kind"] == "greg":
                    refs, ln, pri = q["refs"], q["len"], q["pri"]
                    who = f"allocno={q['allocno']} reg=r{q['reg']} rank={q['rank']}"
                else:
                    ln = max(q["len"], 1)
                    pri = q["pri"]
                    refs = q.get("refs")
                    if not refs:
                        for cand_refs in range(1, 512):
                            if pri_of(cand_refs, ln) == pri:
                                refs = cand_refs
                                break
                    who = f"bb={q['bb']} qty={q['qty']} regs={q['regs']} rank={q['rank']}"
                lines.append(
                    f"  [{tag}] {q['kind']} {who} mode={q['mode']} pri={pri} "
                    f"refs={refs} len={ln} chosen={q['chosen']}"
                )
                if refs:
                    e["refs_inferred"] = refs
        for q in entry["cand_holders"]:
            refs = q.get("refs_inferred", q.get("refs"))
            ln = q["len"] if q["kind"] == "greg" else max(q["len"], 1)
            if not refs:
                continue
            for h in entry["retail_holders"]:
                target_pri = h["pri"]
                need_refs = min_refs_to_beat(target_pri, ln, strict_gt=True)
                need_refs_eq = min_refs_to_beat(target_pri, ln, strict_gt=False)
                max_len = min_len_to_beat(target_pri, refs, strict_gt=True)
                lines.append(
                    f"  flip vs pri={target_pri} ({h['kind']} {h.get('allocno', h.get('qty'))}): "
                    f"refs {refs}->{need_refs} (>{target_pri}) or refs->{need_refs_eq} (==, tie by alloc order); "
                    f"or len {ln}->{max_len} (max len still beating)"
                )
                q["flip"] = {
                    "target_pri": target_pri,
                    "refs_to_beat": need_refs,
                    "refs_to_tie": need_refs_eq,
                    "max_len_to_beat": max_len,
                }
        report["swaps"].append(entry)

    ties = []
    seen_ties = set()
    for ln in diag_text.splitlines():
        if "LREG_TIE" in ln:
            key = re.sub(r"\s+", " ", ln.strip())
            key = re.sub(r"^->\s*", "", key)
            if key not in seen_ties:
                seen_ties.add(key)
                ties.append(ln.strip())
    if ties:
        lines.append(f"\nLREG ties ({len(ties)} unique):")
        lines += [f"  {t}" for t in ties[:12]]

    if args.json:
        print(json.dumps(report, indent=2))
    else:
        print("\n".join(lines))
    return 0


if __name__ == "__main__":
    sys.exit(main())
