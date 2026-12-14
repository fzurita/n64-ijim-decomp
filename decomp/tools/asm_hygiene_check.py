#!/usr/bin/env python3
"""asm_hygiene_check.py -- AGENTS.md section K "Pure-C law" gate for the ROM-match stream.

A Tier-1 EQUAL-RAW match has to be plain C that stock cc1 compiles into the retail
bytes. This gate rejects C that reaches EQUAL-RAW by steering the compiler from inside
the source. Rule IDs:

  K1  instruction-bearing inline asm   asm/__asm__/__asm with a non-empty template
  K2  empty asm barrier                asm volatile("" ...) used as a scheduling or regalloc fence
  K3  register pinning                 `register T x __asm__("$f20")` / asm("2") etc.
  K4  volatile optimizer-defeat        inside a function body: a `volatile` local object, or a
                                       `(volatile T *)&x` cast of an address. File-scope `extern volatile`,
                                       volatile typedefs/struct fields and pointers to fixed MMIO are allowed.
  W1  permuter residue (warning only)  new_var*, perm_*, M2C_* identifiers
  W2  local intrinsic helper (warn)    an allowed K1-I helper defined in the file instead of
                                       #include "f5_fpu_intrinsics.h"

Exception K1-I (owner ruling 2026-12-09): the single-instruction FPU helpers in
include/f5_fpu_intrinsics.h are allowed. That means a static inline `sqrtf`/`fabsf` taking one
float whose whole asm is exactly
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));     or     __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
with no volatile, no clobbers and no other operands. Any other asm is still K1.

Exception K4-L (owner ruling 2026-12-10): upstream retail Nintendo `libultra` MMIO-status
polling local `volatile u32 pi_stat;` in `src/matching/libultra/io/leointerrupt.c`
(`WAIT_ON_IOBUSY` under IDO 5.3 `-O1`, verified load-bearing: removing `volatile` changes
compiled length 2168->2160 B). Any other `volatile` local or `(volatile T *)&x` cast in any
file (including game/Factor 5 code and other libultra locals) remains K4 FAIL.

Usage:
  asm_hygiene_check.py [FILES...]          # default: src/matching + wip_nonmatching under rom_build
  asm_hygiene_check.py --strict FILES...   # ignore the legacy baseline (use this for every new promotion)
  asm_hygiene_check.py --write-baseline    # owner-only: rewrite the grandfather list

Exit codes: 0 = clean (or only baselined/warning findings), 1 = un-baselined K-violations, 2 = usage error.
"""
import argparse
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROM_BUILD = os.path.dirname(HERE)
BASELINE = os.path.join(HERE, "asm_hygiene_legacy_baseline.txt")
DEFAULT_ROOTS = [os.path.join(ROM_BUILD, "src", "matching"), os.path.join(ROM_BUILD, "wip_nonmatching")]

ASM_KW = r"(?:__asm__|__asm|asm)"
RE_ASM_STMT = re.compile(ASM_KW + r"\s*(?:volatile|__volatile__|goto)?\s*\(\s*((?:\"(?:[^\"\\]|\\.)*\"\s*)+)")
RE_REG_PIN = re.compile(r"\bregister\b[^;{}()]*?\b" + ASM_KW + r"\s*\(")
RE_ASM_LABEL_PIN = re.compile(r"[A-Za-z_]\w*\s*\b" + ASM_KW + r"\s*\(\s*\"[^\"]*\"\s*\)\s*[;=,]")
RE_VOLATILE = re.compile(r"\bvolatile\b")
RE_RESIDUE = re.compile(r"\b(new_var\d*|perm_\w+|M2C_\w+)\b")
# K1-I: the only allowed asm (see include/f5_fpu_intrinsics.h)
RE_ALLOWED_INTRINSIC = re.compile(
    r"^" + ASM_KW + r"\s*\(\s*\"(sqrt|abs)\.s %0, ?%1\"\s*:\s*\"=f\"\s*\(\s*(\w+)\s*\)\s*:\s*\"f\"\s*\(\s*\w+\s*\)\s*\)\s*;$")
RE_INTRINSIC_FN = re.compile(
    r"(?:static\s+(?:__inline__|inline)|(?:__inline__|inline)\s+static)\s+(?:f32|float)\s+(sqrtf|fabsf)\s*\(\s*(?:f32|float)\s+\w+\s*\)\s*\{[^{}]*$")
INTRINSIC_FOR = {"sqrt": "sqrtf", "abs": "fabsf"}
# K4-L (owner ruling 2026-12-10): upstream retail Nintendo libultra MMIO-status polling local
K4L_ALLOWED_REL = "src/matching/libultra/io/leointerrupt.c"
RE_K4L_MMIO_LOCAL = re.compile(r"^\s*u32\s+pi_stat\s*;")


def strip_comments(src: str) -> str:
    """Remove comments while keeping newlines and string literals, so line numbers stay valid."""
    out, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if src.startswith("/*", i):
            j = src.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r"[^\n]", " ", src[i:j]))
            i = j
        elif src.startswith("//", i):
            j = src.find("\n", i)
            j = n if j < 0 else j
            out.append(" " * (j - i))
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and src[j] != c:
                j += 2 if src[j] == "\\" else 1
            out.append(src[i:j + 1])
            i = j + 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


def lineno(text: str, pos: int) -> int:
    return text.count("\n", 0, pos) + 1


def function_body_map(text: str):
    """Return f(pos) -> True when pos lies inside a function body.

    A function body is a top-level '{' whose previous non-space char is ')'. Braces of
    file-scope structs, unions, enums and initializers are not function bodies."""
    flags, stack, in_str, q, esc = [], [], False, "", False
    for i, ch in enumerate(text):
        if in_str:
            if esc:
                esc = False
            elif ch == "\\":
                esc = True
            elif ch == q:
                in_str = False
        elif ch in "\"'":
            in_str, q = True, ch
        elif ch == "{":
            if stack:
                stack.append(stack[-1])
            else:
                j = i - 1
                while j >= 0 and text[j] in " \t\r\n":
                    j -= 1
                stack.append(j >= 0 and text[j] == ")")
        elif ch == "}":
            if stack:
                stack.pop()
        flags.append(bool(stack and stack[-1]))
    return lambda pos: flags[pos] if pos < len(flags) else False


def scan(path: str):
    raw = open(path, encoding="utf-8", errors="replace").read()
    text = strip_comments(raw)
    in_fn = function_body_map(text)
    findings = []
    pin_spans = []

    def stmt_end(pos: int) -> int:
        j = text.find(";", pos)
        return len(text) if j < 0 else j

    for m in RE_REG_PIN.finditer(text):
        findings.append(("K3", lineno(text, m.start()), "register pinning via asm(\"reg\")"))
        pin_spans.append((m.start(), stmt_end(m.end())))
    for m in RE_ASM_LABEL_PIN.finditer(text):
        if in_fn(m.start()) and not any(a <= m.start() <= b for a, b in pin_spans):
            findings.append(("K3", lineno(text, m.start()), "local asm(\"reg\") binding"))
            pin_spans.append((m.start(), m.end()))
    for m in RE_ASM_STMT.finditer(text):
        if any(a <= m.start() <= b for a, b in pin_spans):
            continue
        stmt = re.sub(r"\s+", " ", text[m.start():stmt_end(m.start()) + 1]).strip()
        am = RE_ALLOWED_INTRINSIC.match(stmt)
        if am:
            fn = RE_INTRINSIC_FN.search(text[max(0, m.start() - 300):m.start()])
            if fn and fn.group(1) == INTRINSIC_FOR[am.group(1)]:
                findings.append(("W2", lineno(text, m.start()),
                                 f"local {fn.group(1)} helper (allowed K1-I); prefer #include \"f5_fpu_intrinsics.h\""))
                continue
        tmpl = "".join(re.findall(r"\"((?:[^\"\\]|\\.)*)\"", m.group(1)))
        body = tmpl.replace("\\n", "\n").replace("\\t", " ").strip()
        if body == "":
            findings.append(("K2", lineno(text, m.start()), "empty asm barrier"))
        else:
            first = body.split()[0][:24]
            findings.append(("K1", lineno(text, m.start()), f"inline asm instruction(s): {first} ..."))
    for m in RE_VOLATILE.finditer(text):
        if not in_fn(m.start()):
            continue
        pre = text[max(0, m.start() - 16):m.start()]
        if re.search(ASM_KW + r"\s*$", pre):
            continue  # asm volatile -> already reported as K1/K2
        post = text[m.end():m.end() + 120]
        cast = re.match(r"\s*[\w\s]*?\*\s*\)\s*&", post)
        decl = re.match(r"\s*(?:const\s+|unsigned\s+|signed\s+|struct\s+|union\s+)*[A-Za-z_]\w*\s+(?:const\s+)?[A-Za-z_]\w*\s*(?:\[[^\]]*\])?\s*[;=,]", post)
        line_start = text.rfind("\n", 0, m.start()) + 1
        if text[line_start:m.start()].strip().startswith("typedef"):
            continue
        if cast:
            findings.append(("K4", lineno(text, m.start()), "(volatile T *)&x cast (optimizer defeat)"))
        elif decl:
            if rel(path) == K4L_ALLOWED_REL and RE_K4L_MMIO_LOCAL.match(post):
                continue  # K4-L: retail Nintendo libultra WAIT_ON_IOBUSY volatile u32 pi_stat
            findings.append(("K4", lineno(text, m.start()), "volatile local object"))
    for m in RE_RESIDUE.finditer(text):
        findings.append(("W1", lineno(text, m.start()), f"permuter residue `{m.group(1)}`"))
    return sorted(set(findings), key=lambda f: (f[1], f[0]))


def iter_files(paths):
    for p in paths:
        if os.path.isdir(p):
            for root, _, files in os.walk(p):
                for f in sorted(files):
                    if f.endswith(".c"):
                        yield os.path.join(root, f)
        elif p.endswith(".c"):
            yield p


def rel(p: str) -> str:
    return os.path.relpath(os.path.abspath(p), ROM_BUILD)


def load_baseline():
    if not os.path.exists(BASELINE):
        return set()
    return {ln.strip() for ln in open(BASELINE) if ln.strip() and not ln.startswith("#")}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="*")
    ap.add_argument("--strict", action="store_true", help="ignore legacy baseline (required for new promotions)")
    ap.add_argument("--write-baseline", action="store_true", help="owner-only: grandfather current violators")
    ap.add_argument("--exclude", action="append", default=[], help="paths to keep OUT of a written baseline")
    ap.add_argument("-q", "--quiet", action="store_true")
    a = ap.parse_args()

    files = list(iter_files(a.paths or DEFAULT_ROOTS))
    if not files:
        print("asm_hygiene_check: no .c files found", file=sys.stderr)
        return 2
    baseline = set() if a.strict else load_baseline()
    excl = {rel(x) for x in a.exclude}

    bad_files, legacy_files, new_violators = 0, 0, []
    for f in files:
        fs = scan(f)
        k = [x for x in fs if x[0].startswith("K")]
        w = [x for x in fs if x[0].startswith("W")]
        r = rel(f)
        if k:
            if r in baseline:
                legacy_files += 1
                tag = "LEGACY"
            else:
                bad_files += 1
                tag = "FAIL"
                new_violators.append(r)
        elif w:
            tag = "WARN"
        else:
            continue
        if not a.quiet or tag == "FAIL":
            print(f"[{tag}] {r}")
            for rid, ln, msg in (k + w):
                print(f"    {rid} L{ln}: {msg}")

    if a.write_baseline:
        keep = sorted(v for v in new_violators + sorted(baseline) if v not in excl)
        with open(BASELINE, "w") as fh:
            fh.write("# AGENTS.md section K legacy grandfather list: files that already contained K1-K4\n")
            fh.write("# constructs before the 2026-12-09 Pure-C law. Frozen pending owner ruling.\n")
            fh.write("# NEVER add files here to get a new promotion through.\n")
            fh.write("\n".join(sorted(set(keep))) + "\n")
        print(f"wrote {len(set(keep))} entries -> {BASELINE}")
        return 0

    print(f"asm_hygiene_check: scanned={len(files)} FAIL={bad_files} legacy-baselined={legacy_files}"
          f"{' (strict: baseline ignored)' if a.strict else ''}")
    return 1 if bad_files else 0


if __name__ == "__main__":
    sys.exit(main())
