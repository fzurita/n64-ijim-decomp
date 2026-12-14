#!/usr/bin/env python3
"""ws5Pack quiet-gate transform (one-shot, documented in WS5PACK_FINDINGS).

Wraps per-event fprintf/printf calls whose first string literal starts
with one of the given tags in `if (pc_verbose())`, EXCEPT error-class
lines (FATAL/REFUSED/FAILED/WATCHDOG/SEGV-BT) and [boot] periodic
summary lines (t=%us / t=%ds / DONE), which stay always-on.
Idempotent: lines already containing pc_verbose() are skipped.
"""
import re
import sys

KEEP_SUBSTR = ("FATAL", "REFUSED", "FAILED", "WATCHDOG", "SEGV-BT",
               "t=%us", "t=%ds", "DONE threads", "panic", "abort")

def gate_file(path, tags):
    lines = open(path).read().split("\n")
    pat = re.compile(r'^(\s*)(else\s+|if\s*\([^)]*\)\s*)?'
                     r'(fprintf\(stderr,|printf\()\s*"((?:\[[^\]]+\])[^"]*)"')
    out, n = [], 0
    tagpat = "(" + "|".join(re.escape(t) for t in tags) + ")"
    # pass 2: fprintf(stderr, EOL then "[tag]..." on next line
    for i in range(len(lines)-1):
        if re.search(r'(fprintf\(stderr,|printf\()\s*$', lines[i]) \
           and 'pc_verbose()' not in lines[i] \
           and re.match(r'\s*"', lines[i+1]) \
           and any(lines[i+1].lstrip().startswith('"'+t) for t in tags) \
           and not any(k in lines[i+1] for k in KEEP_SUBSTR):
            m2 = re.search(r'(fprintf\(stderr,|printf\()', lines[i])
            j = m2.start()
            lines[i] = lines[i][:j] + 'if (pc_verbose()) ' + lines[i][j:]
            n += 1
    for ln in lines:
        m = pat.match(ln)
        if m and (m.group(4).startswith(tuple(tags)) or
                  re.match(tagpat, m.group(4))):
            whole = ln
            if "pc_verbose()" not in ln and not any(
                    k in ln for k in KEEP_SUBSTR):
                indent, mid = m.group(1), m.group(2) or ""
                rest = ln[m.end(3):] if False else None
                # insert guard right before fprintf/printf token
                idx = ln.index(m.group(3))
                ln = ln[:idx] + "if (pc_verbose()) " + ln[idx:]
                n += 1
        out.append(ln)
    open(path, "w").write("\n".join(out))
    print(f"{path}: gated {n} sites")

if __name__ == "__main__":
    gate_file("pc_port/src/loader/pc_loader.c", ["[pc_loader]"])
    gate_file("pc_port/src/boot_main.c", ["[boot]", "[padpresent]"])
    gate_file("pc_port/src/hle/pc_hle_thread.c", ["[pc_hle_thread]"])
    gate_file("pc_port/src/hle/pc_hle_spdma.c", ["[spdma]"])
