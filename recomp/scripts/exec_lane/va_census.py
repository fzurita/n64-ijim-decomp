#!/usr/bin/env python3
"""va_census.py — VA-keyed fail-closed census gate for the recomp emitter
config (lane recompFragile). Runs BEFORE the pinned emitter in
regen_pipeline.sh; any violation is a build-time FAILURE (rc=2) naming the
VA/name — never a runtime rc47.

Source of truth: scripts/exec_lane/va_bindings.toml (VA+extent keyed).
The emitter is name-keyed (N64Recomp config.cpp); --write regenerates the
name fields of `stubs` and `function_sizes` FROM the VA table resolved
against the bound ELF, so a corpus rename wave changes generated names
only, never bindings.

Laws (all measured, positive-controlled on the current master corpus):
  M1 manual vram unique; M2 manual name unique.
  M3 manual extent inside the ELF PROGBITS section it declares
     (section name == ELF section containing vram; vram+size <= section end).
     [winCrash47 class: 0x800 manuals overrunning .ovl.text -> data-blob
      shell -> runtime rc47]
  M4 manual vram class: ELF sized-FUNC head (manual name MUST equal the ELF
     FUNC name there) XOR strictly inside a sized FUNC extent (interior
     label; name must not equal ANY ELF FUNC name) XOR declared
     [[manual_exceptions]] entry in va_bindings.toml.
  M5 manual name collides with no ELF FUNC name at a different VA.
     [regenNameAudit sithAIAwareness_Update collision class]
  S1 every va_bindings [[stubs]] VA resolves: ELF FUNC head (generated
     name = ELF name) or manual-at-VA (generated name = manual name).
  S2 emit-TOML stubs set == generated set (--write rewrites it; --check
     compares). Any TOML stub not generated from a bindings VA = FAIL.
  F1 every va_bindings [[function_sizes]] VA is an ELF sized-FUNC head;
     generated name = ELF name, size = bindings size.
  F2 emit-TOML function_sizes == bindings set resolved by VA (TOML names
     resolved to VAs via bound-ELF name index, falling back to the
     committed symbols.csv name->VA map for stale-era names). Entries the
     regenNewElf fsretarget synthesized (cap entries) are WARN-disclosed,
     not failed: they carry their own marker comment in the TOML.
  W1 every gen/recomp/intra_alias.toml [[alias]] pc (woven entries) lands
     inside a sized ELF FUNC extent or a manual extent.
  C1 every sized ELF FUNC VA is claimed by the committed corpus VA set
     (symbols.csv vram column) — the rename-robust form of "every FUNC is
     emitted": names may differ by era, VAs may not go unclaimed.
     Skipped (disclosed) only when --symbols is not given.

Usage:
  va_census.py --toml EMIT.toml --elf ELF --bindings va_bindings.toml
               [--symbols symbols.csv] [--intra intra_alias.toml]
               [--write] [--check] [--report OUT.json]
Default mode is --check. --write additionally rewrites the TOML stubs /
function_sizes name fields from the VA table (formatting of those two
blocks is canonicalized; nothing else in the file is touched).
Exit: 0 pass / 2 FAIL (each FAIL line names VA and name).
"""
import argparse, csv, json, re, subprocess, sys

def load_elf(path):
    out = subprocess.check_output(["readelf", "-sW", path], text=True)
    funcs, by_name = {}, {}
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 8 and p[3] == "FUNC":
            try: va, sz = int(p[1], 16), int(p[2])
            except ValueError: continue
            if sz > 0 and p[6] != "ABS":
                nm = p[7].split("@")[0]
                funcs.setdefault(va, (nm, sz))
                by_name.setdefault(nm, [])
                by_name[nm].append(va)
    secs = []
    sout = subprocess.check_output(["readelf", "-SW", path], text=True)
    for line in sout.splitlines():
        p = line.replace("[", " ").replace("]", " ").split()
        if len(p) >= 6 and p[0].isdigit() and p[2] == "PROGBITS":
            try: a, z = int(p[3], 16), int(p[5], 16)
            except ValueError: continue
            if z: secs.append((a, a + z, p[1]))
    return funcs, by_name, secs

def section_of(secs, va):
    for lo, hi, nm in secs:
        if lo <= va < hi: return (nm, lo, hi)
    return None

MAN_RE = re.compile(r'\[\[input\.manual_funcs\]\]\s*\nname = "([^"]+)"\s*\n'
                    r'section = "([^"]+)"\s*\nvram = (0x[0-9A-Fa-f]+)\s*\n'
                    r'size = (0x[0-9A-Fa-f]+)')

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--toml", required=True)
    ap.add_argument("--elf", required=True)
    ap.add_argument("--bindings", required=True)
    ap.add_argument("--symbols")
    ap.add_argument("--intra")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--report")
    a = ap.parse_args()
    fails, warns = [], []
    def fail(msg): fails.append(msg)
    def warn(msg): warns.append(msg)

    try:
        import tomllib
        bind = tomllib.load(open(a.bindings, "rb"))
    except Exception as e:
        print(f"[va-census] FAIL bindings unreadable: {e}", file=sys.stderr); return 2
    b_fsize = [(int(e["vram"]), int(e["size"])) for e in bind.get("function_sizes", [])]
    b_stubs = [int(e["vram"]) for e in bind.get("stubs", [])]
    b_exc = {int(e["vram"]) for e in bind.get("manual_exceptions", [])}

    funcs, by_name, secs = load_elf(a.elf)
    fvas = sorted(funcs)
    import bisect
    def containing(va):
        i = bisect.bisect_right(fvas, va) - 1
        if i >= 0 and fvas[i] < va < fvas[i] + funcs[fvas[i]][1]:
            return fvas[i]
        return None

    txt = open(a.toml).read()
    manuals = [(n, s, int(v, 16), int(z, 16)) for n, s, v, z in MAN_RE.findall(txt)]
    man_by_va, man_by_name = {}, {}
    nm = {"interior": 0, "head": 0, "exception": 0}
    for n, s, v, z in manuals:
        if v in man_by_va: fail(f"M1 dup manual vram=0x{v:08X} names {man_by_va[v]} vs {n}")
        if n in man_by_name: fail(f"M2 dup manual name {n} va=0x{v:08X} vs 0x{man_by_name[n]:08X}")
        man_by_va.setdefault(v, n); man_by_name.setdefault(n, v)
        so = section_of(secs, v)
        if so is None: fail(f"M3 manual {n} vram=0x{v:08X} in no ELF PROGBITS section")
        elif so[0] != s: fail(f"M3 manual {n} vram=0x{v:08X} declares section {s} != ELF {so[0]}")
        elif v + z > so[2]: fail(f"M3 manual {n} vram=0x{v:08X} size=0x{z:X} overruns {so[0]} end 0x{so[2]:08X} (winCrash47 shell class)")
        if v in funcs:
            nm["head"] += 1
            if funcs[v][0] != n:
                fail(f"M4 manual {n} vram=0x{v:08X} is ELF FUNC head {funcs[v][0]} but names differ (collision class)")
        elif containing(v) is not None:
            nm["interior"] += 1
            if n in by_name:
                fail(f"M5 interior manual {n} vram=0x{v:08X} name equals ELF FUNC name at {[hex(x) for x in by_name[n]]} (regenNameAudit collision class)")
        elif v in b_exc:
            nm["exception"] += 1
        else:
            fail(f"M4 manual {n} vram=0x{v:08X} neither ELF FUNC head, nor inside a sized FUNC extent, nor a declared exception")

    # committed symbols (stale-era name -> VA fallback; VA set for C1)
    sym_name2va = {}
    if a.symbols:
        try:
            for row in csv.DictReader(open(a.symbols)):
                if row.get("name") and row.get("vram"):
                    sym_name2va[row["name"]] = int(row["vram"], 16)
        except FileNotFoundError:
            warn(f"C1 symbols file absent: {a.symbols} (skipped)")
    # stubs: generate names from bindings VAs
    gen_stubs = []  # (va, name, kind)
    for v in b_stubs:
        if v in funcs: gen_stubs.append((v, funcs[v][0], "elf_head"))
        elif v in man_by_va: gen_stubs.append((v, man_by_va[v], "manual"))
        else: fail(f"S1 stub vram=0x{v:08X} resolves to no ELF FUNC head and no manual (binding broken)")
    gen_stub_names = [n for _, n, _ in gen_stubs]
    sm = re.search(r'(?m)^stubs\s*=\s*\[(.*?)\]', txt, re.S)
    toml_stubs = re.findall(r'"([^"]+)"', sm.group(1)) if sm else []
    corrections = []
    if sorted(toml_stubs) != sorted(gen_stub_names):
        # A TOML stub name that resolves (bound-ELF name index or committed
        # symbols.csv) to a bindings stub VA under a STALE name is a
        # rename-wave correction: --write regenerates it from the VA;
        # --check fails loud. A name resolving nowhere is always FAIL.
        stub_va_by_name = {}
        for n in toml_stubs:
            vas = by_name.get(n) or ([sym_name2va[n]] if n in sym_name2va else [])
            if len(vas) == 1: stub_va_by_name[n] = vas[0]
        gen_by_va_stub = {v: n for v, n, _ in gen_stubs}
        stale = [n for n in toml_stubs if stub_va_by_name.get(n) in gen_by_va_stub
                 and gen_by_va_stub[stub_va_by_name[n]] != n]
        unres = [n for n in toml_stubs if n not in stub_va_by_name and n not in gen_stub_names]
        missing = [n for n in gen_stub_names if n not in toml_stubs and
                   all(gen_by_va_stub.get(stub_va_by_name.get(x)) != n for x in toml_stubs)]
        for n in stale:
            v = stub_va_by_name[n]
            corrections.append(f"stub name {n} -> {gen_by_va_stub[v]} at vram=0x{v:08X} (rename-wave regeneration)")
        if a.write and not unres and not missing:
            for c in corrections: warn("S2-correction " + c)
        else:
            if stale and not a.write:
                for c in corrections: fail("S2-stale " + c + " [check mode: run --write to regenerate]")
            if unres: fail(f"S2 toml stubs unresolvable {unres} (no VA in bound ELF or committed symbols.csv; bindings VAs {[hex(v) for v in b_stubs]})")
            if missing: fail(f"S2 toml stubs missing VA-generated {missing}")
    # function_sizes
    gen_fsize = []  # (va, name, size)  (sym_name2va loaded above)
    for v, z in b_fsize:
        if v in funcs: gen_fsize.append((v, funcs[v][0], z))
        else: fail(f"F1 function_sizes vram=0x{v:08X} is not an ELF sized-FUNC head (binding broken)")
    toml_fs = {}
    for m in re.finditer(r'\{\s*name = "([^"]+)", size = (0x[0-9A-Fa-f]+)([^}]*)\}', txt):
        n, z, tail = m.group(1), int(m.group(2), 16), m.group(3)
        va = funcs and None
        vas = by_name.get(n) or ([sym_name2va[n]] if n in sym_name2va else [])
        toml_fs[n] = (vas[0] if len(vas) == 1 else None, z, tail)
    gen_by_va = {v: (n, z) for v, n, z in gen_fsize}
    for v, (gn, gz) in gen_by_va.items():
        hit = [n for n, (va, z, _) in toml_fs.items() if va == v]
        if not hit: fail(f"F2 function_sizes vram=0x{v:08X} ({gn}) absent from emit TOML")
        elif hit[0] != gn:
            if a.write: warn(f"F2-correction function_sizes name {hit[0]} -> {gn} at vram=0x{v:08X} (rename-wave regeneration)")
            else: fail(f"F2 function_sizes vram=0x{v:08X} toml name {hit[0]} != VA-generated {gn} [check mode: run --write to regenerate]")
        elif toml_fs[hit[0]][1] != gz: fail(f"F2 function_sizes {gn} vram=0x{v:08X} toml size 0x{toml_fs[hit[0]][1]:X} != bindings 0x{gz:X}")
    for n, (va, z, tail) in toml_fs.items():
        if va is None:
            fail(f"F2 function_sizes {n} resolves to no unique VA in bound ELF or committed symbols.csv")
        elif va not in gen_by_va:
            if "regenNewElf-absorbed-stub cap" in tail or "[regenNewElf-absorbed-stub cap]" in txt[max(0,txt.find(n)-200):txt.find(n)+50]:
                warn(f"F2-disclosed fsretarget-synthesized cap entry {n} vram=0x{va:08X} size=0x{z:X} (not in bindings; era-adaptation seat)")
            else:
                fail(f"F2 function_sizes {n} vram=0x{va:08X} present in TOML but absent from va_bindings (add VA binding or remove)")
    # woven / intra entries
    nwoven = 0; woven_miss = 0
    if a.intra:
        ia = open(a.intra).read()
        pcs = [int(x, 16) for x in re.findall(r'(?m)^pc = (0x[0-9A-Fa-f]+)', ia)]
        nwoven = len(pcs)
        extents = [(v, z) for v, (_, z) in funcs.items()] + [(v, z) for _, _, v, z in manuals]
        starts = sorted(e[0] for e in extents)
        by_start = {}
        for st, z in extents: by_start.setdefault(st, []).append(z)
        for pc in pcs:
            ok = False; i = bisect.bisect_right(starts, pc) - 1
            while i >= 0 and pc - starts[i] <= (1 << 20):
                if any(pc < starts[i] + z for z in by_start[starts[i]]): ok = True; break
                i -= 1
            if not ok:
                woven_miss += 1
                fail(f"W1 woven pc=0x{pc:08X} lands inside no sized ELF FUNC extent and no manual extent")
    # claimed FUNCs (rename-robust: VA set comparison)
    nunclaimed = 0
    if a.symbols and sym_name2va:
        symvas = set(sym_name2va.values())
        unclaimed = [v for v in funcs if v not in symvas]
        nunclaimed = len(unclaimed)
        for v in sorted(unclaimed)[:20]:
            fail(f"C1 ELF FUNC {funcs[v][0]} vram=0x{v:08X} unclaimed by committed corpus VA set")
    elif not a.symbols:
        warn("C1 skipped (--symbols not given)")

    counts = {"manuals": len(manuals), "manual_interior": nm["interior"], "manual_head": nm["head"],
              "manual_exception": nm["exception"], "stubs_generated": len(gen_stubs),
              "function_sizes_generated": len(gen_fsize), "woven_pcs": nwoven,
              "elf_funcs": len(funcs), "elf_funcs_unclaimed": nunclaimed,
              "warns": len(warns), "fails": len(fails)}
    print(f"[va-census] manuals={len(manuals)} (interior={nm['interior']} head={nm['head']} exception={nm['exception']}) "
          f"stubs={len(gen_stubs)} function_sizes={len(gen_fsize)} woven={nwoven} elf_funcs={len(funcs)} unclaimed={nunclaimed}")
    for w in warns: print(f"[va-census] WARN {w}")
    for f in fails: print(f"[va-census] FAIL {f}", file=sys.stderr)
    if a.report:
        json.dump({"counts": counts, "fails": fails, "warns": warns,
                   "gen_stubs": gen_stubs, "gen_function_sizes": gen_fsize},
                  open(a.report, "w"), indent=1, default=str)
    if fails:
        print(f"[va-census] REFUSE: {len(fails)} violation(s) — regen aborted before emit (fail-closed)", file=sys.stderr)
        return 2
    if a.write:
        new = txt
        stub_line = "stubs = [" + ",".join(f'"{n}"' for _, n, _ in gen_stubs) + "]"
        new, n1 = re.subn(r'(?m)^stubs\s*=\s*\[.*?\]', stub_line, new, count=1, flags=re.S)
        assert n1 == 1, "stubs line rewrite failed"
        # canonical function_sizes names: rewrite name fields in place per VA
        def fsrepl(m):
            n = m.group(2)
            vas = by_name.get(n) or ([sym_name2va[n]] if n in sym_name2va else [])
            if len(vas) == 1 and vas[0] in gen_by_va:
                return m.group(1) + f'"{gen_by_va[vas[0]][0]}"' + m.group(3) + m.group(4)
            return m.group(0)
        new, n2 = re.subn(r'(\{\s*name = )"([^"]+)"(, size = )(0x[0-9A-Fa-f]+)', fsrepl, new)
        if new != txt:
            open(a.toml, "w").write(new)
            print(f"[va-census] --write: stubs/function_sizes names regenerated from VA bindings (stubs rewritten)")
        else:
            print(f"[va-census] --write: names already VA-canonical (no-op)")
    print("[va-census] PASS")
    return 0

if __name__ == "__main__":
    sys.exit(main())
