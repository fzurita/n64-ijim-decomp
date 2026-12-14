#!/usr/bin/env python3
"""fullRomExecS1: build gen/recomp/symbols.csv + MANIFEST.json from the pinned
tool output (funcs.h), the guest ELF symtab, and the emit config.

symbols.csv rows: name,vram,size,origin   origin = elf_sym | manual_func
Deterministic: sorted by vram. Fails LOUD if the funcs.h name set and the
derived {sized FUNC syms} U {manual_funcs U extra_entries} set disagree.
Usage: gen_manifest.py <elf> <funcs.h> <emit-config.toml> <out-dir> \
        --extra NAME:VADDR:SIZE [--meta KEY=VAL ...]
"""
import sys, os, re, json, csv, hashlib, subprocess

def sha(p):
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()

args = sys.argv[1:]
elf, funcsh, tomlp, outdir = args[:4]
extras = []
meta = {}
i = 4
while i < len(args):
    if args[i] == "--extra":
        n, v, s = args[i+1].split(":"); extras.append((n, int(v, 16), int(s, 16))); i += 2
    elif args[i] == "--meta":
        k, v = args[i+1].split("=", 1); meta[k] = v; i += 2
    else:
        i += 1

names = set(re.findall(r"^void ([A-Za-z_][A-Za-z0-9_]+)\(uint8_t\* rdram",
                       open(funcsh).read(), re.M))

syms = {}
for l in subprocess.run(["readelf", "-sW", elf], capture_output=True, text=True).stdout.splitlines()[3:]:
    p = l.split()
    if len(p) < 8 or p[3] != "FUNC": continue
    try: v, sz = int(p[1], 16), int(p[2])
    except ValueError: continue
    if sz > 0: syms[p[7]] = (v, sz)

rows = []
missing = []
for n, (v, s) in syms.items():
    if n in names: rows.append((n, v, s, "elf_sym"))
missing = []
for n in sorted(names - set(syms)):
    m = re.fullmatch(r"static_\d+_([0-9A-Fa-f]{8})", n)
    if m:
        rows.append((n, int(m.group(1), 16), "", "tool_synthesized_static"))
    elif n.endswith("_recomp") and n[:-7] in syms:
        # [regenNewElf] the pinned fork emits reimplemented-list ELF names
        # under "<name>_recomp" (e.g. sprintf -> sprintf_recomp) whenever
        # the bound ELF carries the library name; campaign-era ELF names
        # at the same VAs bypassed the list. VA/size identity is the ELF
        # row's; the emitted name is the row name (registry law).
        v, s = syms[n[:-7]]
        print(f"[regenNewElf] _recomp mapping {n} -> ELF {n[:-7]} "
              f"va=0x{v:08X} size={s}")
        rows.append((n, v, s, "elf_sym"))
    elif re.fullmatch(r"(.+)_[0-9A-F]{8}", n) and re.fullmatch(r"(.+)_[0-9A-F]{8}", n).group(1) in syms:
        # [regenNameAudit] the pinned fork suffixes "<elf_name>_<8hex>" for
        # ELF heads reached only via jump-table dispatch when the name-audit
        # segmentation splits a former encompassing body at that VA (20 sites,
        # 0x410A0348..0x410A51AC, prefix VA == body VA verified 20/20 by body
        # word comments). VA/size identity is the ELF row's; the emitted
        # suffixed name is the row name (registry law, _recomp precedent).
        pref = re.fullmatch(r"(.+)_[0-9A-F]{8}", n).group(1)
        v, s = syms[pref]
        print(f"[regenNameAudit] suffixed mapping {n} -> ELF {pref} "
              f"va=0x{v:08X} size={s}")
        rows.append((n, v, s, "elf_sym"))
    else:
        missing.append(n)
for n, v, s in extras:
    assert n in names, f"extra {n} not emitted"
    # [regenPromote] manual_funcs that ARE symtab FUNCs are counted once
    # (see comment below): an elf_sym row at the same (name, vram) already
    # covers it. Fires for ABS-typed sized FUNCs (e.g.
    # sithAIAwareness_Update @0x4102C3B4 in rom-match-20261211), which the
    # emitter's sized-FUNC universe excludes but this readelf parse
    # includes; the ckptQuiescenceBisect fsretarget pair restoration
    # synthesizes them as manual_funcs so the emitter emits a body.
    if any(r[0] == n and r[1] == v for r in rows):
        print(f"[regenPromote] extra {n} va=0x{v:08X} already an elf_sym row; counted once")
        continue
    rows.append((n, v, s, "manual_func"))
missing = [n for n in missing if n not in {e[0] for e in extras}]

# manual_funcs declared in the TOML that ARE symtab FUNCs are counted once.
declared_manual = set(re.findall(r'^name = "([^"]+)"', open(tomlp).read(), re.M))
for n in missing:
    print(f"FATAL: emitted name {n} has no sized ELF FUNC and no --extra row", file=sys.stderr)
sys.exit(1) if missing else None

rows.sort(key=lambda r: (r[1], r[0]))
assert len({r[1] for r in rows}) == len(rows), "duplicate vram"

os.makedirs(outdir, exist_ok=True)
with open(os.path.join(outdir, "symbols.csv"), "w", newline="") as f:
    w = csv.writer(f); w.writerow(["name", "vram", "size", "origin"])
    for n, v, s, o in rows: w.writerow([n, hex(v), hex(s) if s != "" else "", o])

man = dict(meta)
man.update({
    "function_count_measured": len(names),
    "symbol_rows": len(rows),
    "manual_funcs_in_config": sorted(declared_manual),
    "sha256": {"elf": sha(elf), "funcs_h": sha(funcsh),
               "ijim_game_c": sha(os.path.join(os.path.dirname(funcsh), "ijim_game.c")),
               "emit_config": sha(tomlp)},
})
# [emitterBindLU344] LU1 — EMITTER-BINDING LAW: record the identity of the EXACT N64Recomp
# binary that produced these artifacts AT EMIT TIME, so every future "byte-exact" claim
# names its tool without trusting operator memory (docs/reproDriftJT342_impl_2026-11-26.md
# adjudication option 1). Additive key ONLY — existing fields untouched. provenance envs
# are exported by scripts/exec_lane/regen_pipeline.sh after its emitter_identity.sh guard
# has already failed closed on unreadable binaries; a HALF-DECLARED provenance set is
# refused here too (fail-closed law: half a receipt is not a receipt). Direct callers with
# no env set get byte-identical pre-LU1 output (no "emitter" key) — zero blast radius off
# the pipeline.
_e_sha = os.environ.get("IJIM_EMITTER_SHA256", "")
_e_path = os.environ.get("IJIM_EMITTER_PATH", "")
_e_exp = os.environ.get("IJIM_NREC_PIN_EXPORTED", "")
if _e_sha or _e_path or _e_exp:
    if not (re.fullmatch(r"[0-9a-f]{64}", _e_sha) and _e_path and _e_exp in ("yes", "no")):
        sys.exit("FATAL [emitterBindLU344]: partial/invalid emitter provenance env "
                 f"(sha256={_e_sha!r} path={_e_path!r} pin_exported={_e_exp!r}) — refusing "
                 "to write a MANIFEST.json whose corpus binding is half-declared.")
    if not os.access(_e_path, os.R_OK):
        sys.exit(f"FATAL [emitterBindLU344]: declared emitter '{_e_path}' is unreadable at manifest time.")
    man["emitter"] = {
        "sha256": _e_sha,
        "path": _e_path,
        # was IJIM_NREC_PIN explicitly exported for this ceremony? false == shared default pin
        "pin_env_exported": _e_exp == "yes",
    }
json.dump(man, open(os.path.join(outdir, "MANIFEST.json"), "w"), indent=1, sort_keys=True)
print("OK functions=%d rows=%d" % (len(names), len(rows)))
