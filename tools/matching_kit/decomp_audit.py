#!/usr/bin/env python3
"""decomp_audit.py — Standalone C Decompilation Code-Quality & Switch Auditor.

Scans any C source tree (e.g. `decomp/src/matching`) for common decompiler
artifacts that should be cleaned up after byte-exact matching:
  - Raw-integer `case` labels in `switch` statements (instead of enums/#defines)
  - Ghidra/m2c residue (`undefined*` types, `pad_XX` field accesses, `goto block_N`)
  - Untyped pointer-offset casts (`*(T *)(ptr + 0xNN)`), TBAA field casts (`*(T *)&s->f`)
  - Mid-file `extern` declarations inside function bodies

Examples:
  python3 tools/matching_kit/decomp_audit.py decomp/src/matching
  python3 tools/matching_kit/decomp_audit.py decomp/src/matching --json
"""

import argparse
import glob
import json
import os
import re


PATTERNS = {
    "undefined_types": re.compile(r"\bundefined[1248]?\b"),
    "pad_field_access": re.compile(r"(?:->|\.)pad_[0-9a-fA-F]+\b"),
    "goto_block_n": re.compile(r"\bgoto\s+block_\d+\b"),
    "untyped_ptr_index": re.compile(r"\*\s*\(\s*[A-Za-z_]\w*\s*\*\s*\)\s*\([^)]*\+\s*0x[0-9a-fA-F]+"),
    "tbaa_field_cast": re.compile(r"\*\s*\(\s*[A-Za-z_]\w*\s*\*\s*\)\s*&\s*[A-Za-z_]\w*(?:->|\.)[A-Za-z_]\w*"),
    "midfile_externs": re.compile(r"^[ \t]+extern\s+", re.M),
}

CASE_RE = re.compile(r"\bcase\s+([^:]+):")
RAW_INT_RE = re.compile(r"^\s*-?(?:0x[0-9a-fA-F]+|\d+)[uUlL]*\s*$")
CHAR_LIT_RE = re.compile(r"^\s*'(?:\\.|[^'\\])'\s*$")


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return text


def audit_tree(root: str) -> dict:
    c_files = sorted(glob.glob(os.path.join(root, "**", "*.c"), recursive=True))
    counts = {k: 0 for k in PATTERNS}
    switches = {"cases_total": 0, "cases_raw_int": 0, "cases_named": 0, "cases_char": 0}
    top_files = {k: {} for k in PATTERNS}

    for path in c_files:
        rel = os.path.relpath(path, root)
        clean = strip_comments(open(path, "r", errors="replace").read())
        for name, rx in PATTERNS.items():
            hits = len(rx.findall(clean))
            if hits:
                counts[name] += hits
                top_files[name][rel] = hits
        for m in CASE_RE.finditer(clean):
            expr = m.group(1).strip()
            switches["cases_total"] += 1
            if CHAR_LIT_RE.match(expr):
                switches["cases_char"] += 1
            elif RAW_INT_RE.match(expr):
                switches["cases_raw_int"] += 1
            else:
                switches["cases_named"] += 1

    return {
        "files_scanned": len(c_files),
        "patterns": counts,
        "switches": switches,
        "top_files": {k: sorted(v.items(), key=lambda x: -x[1])[:5] for k, v in top_files.items()},
    }


def main():
    ap = argparse.ArgumentParser(description="Standalone C decompilation code-quality & switch auditor")
    ap.add_argument("dir", help="Root directory of C sources to audit (e.g. decomp/src/matching)")
    ap.add_argument("--json", action="store_true", help="Print JSON summary")
    args = ap.parse_args()

    res = audit_tree(args.dir)
    if args.json:
        print(json.dumps(res, indent=2))
        return

    print(f"Scanned {res['files_scanned']} C files under {args.dir}:")
    print("  Switch cases :", res["switches"])
    for k, v in res["patterns"].items():
        print(f"  {k:20s}: {v}")


if __name__ == "__main__":
    main()
