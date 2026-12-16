#!/usr/bin/env python3
"""hill_climb_batch.py — Parallel Batch Profile-Sweep, Hill-Climbing & Permuter Runner.

Standalone, ROM-agnostic batch driver distilled from the IJIM matching campaign's
`sweep_wips_cpu.py` and `cpu_wave_runner.py`. Runs up to three stages across a
queue of unmatched / near-miss functions in parallel (`-j N`):

  Stage 1: Multi-profile compiler sweep (test every candidate across the chosen
           `sn64_cc_wrap.py` profiles and keep the best baseline).
  Stage 2: `micro_permuter.py` greedy beam-search hill-climbing (34 C-level
           mutation families + diff-hotspot targeting, Pure-C hygiene gated).
  Stage 3 (optional, `--permuter-timeout > 0`): Stage remaining near-misses
           (dw <= `--permuter-max-dw`) and run `decomp-permuter` AST search.

Input modes (pick one):
  1. `--manifest targets.json`: JSON array of objects, each containing:
       {"name": "...", "cand": "path/to/fn.c",
        "rom": "game.z64", "offset": "0x1000", "size": "0x120",  # or "ref_obj" / "target_asm"
        "profile": "gcc2951_w32_o2_r4k_asn64", "section": ".text"}
  2. `--dir <work_dir>`: auto-discovers every `<name>.c` paired with `<name>.s`
     or `<name>.o` inside `<work_dir>`.

Examples:
  python3 tools/matching_kit/hill_climb_batch.py \\
    --manifest wip_targets.json --out-dir ./hc_out \\
    --profiles gcc2951_w32_o2_r4k_asn64,ido53_o2 -j 3 --rounds 3 --beam 2

  python3 tools/matching_kit/hill_climb_batch.py \\
    --dir ./wip_pairs --out-dir ./hc_out \\
    --profiles gcc2951_w32_o2_r4k_asn64 -j 3 --rounds 2
"""

import argparse
import concurrent.futures
import json
import os
import shutil
import sys
import tempfile
import time

_HERE = os.path.dirname(os.path.abspath(__file__))
if _HERE not in sys.path:
    sys.path.insert(0, _HERE)

from micro_permuter import (  # noqa: E402
    PROFILES,
    _assemble_target_s,
    _extract_obj_section,
    hillclimb_candidate,
)
from setup_permuter import (  # noqa: E402
    _default_permuter_py,
    run_permuter,
    stage_workspace,
)


def _parse_int(val, default=0):
    if val is None:
        return default
    if isinstance(val, int):
        return val
    return int(str(val), 0)


def _load_target_bytes(entry: dict, default_rom: str = None) -> tuple:
    """Return (target_bytes, mask_relocs_default, target_kind, target_path)."""
    sec = entry.get("section", ".text")
    if entry.get("ref_obj"):
        return _extract_obj_section(entry["ref_obj"], sec), False, "ref_obj", entry["ref_obj"]
    if entry.get("target_asm"):
        return _assemble_target_s(entry["target_asm"], sec), False, "target_asm", entry["target_asm"]
    rom_path = entry.get("rom") or default_rom
    if rom_path:
        off = _parse_int(entry.get("offset"), 0)
        sz = _parse_int(entry.get("size"), 0)
        if sz <= 0:
            raise ValueError(f"{entry['name']}: ROM target requires positive 'size'")
        with open(rom_path, "rb") as rf:
            rf.seek(off)
            raw = rf.read(sz)
        return raw, True, "rom", rom_path
    raise ValueError(f"{entry['name']}: must specify 'rom'+'offset'+'size', 'ref_obj', or 'target_asm'")


def _worker(task: tuple) -> dict:
    entry, cfg = task
    name = entry["name"]
    cand_path = entry["cand"]
    section = entry.get("section", cfg["section"])
    t0 = time.monotonic()

    try:
        cand_c = open(cand_path).read()
        target_bytes, default_mask, t_kind, t_path = _load_target_bytes(entry, default_rom=cfg["rom"])
    except Exception as exc:
        return {"name": name, "ok": False, "matched": False, "error": str(exc), "elapsed_s": time.monotonic() - t0}

    mask_relocs = default_mask if cfg["mask_relocs"] is None else cfg["mask_relocs"]
    profs = list(cfg["profiles"])
    if entry.get("profile") and entry["profile"] in PROFILES:
        p0 = entry["profile"]
        profs = [p0] + [p for p in profs if p != p0]

    inc_dirs = list(cfg["include_dirs"])
    cdir = os.path.dirname(os.path.abspath(cand_path))
    if cdir not in inc_dirs:
        inc_dirs.append(cdir)
    for extra_i in entry.get("include_dirs", []):
        if extra_i not in inc_dirs:
            inc_dirs.append(extra_i)

    hc = hillclimb_candidate(
        cand_c,
        target_bytes,
        profiles=profs,
        section=section,
        include_dirs=inc_dirs,
        mask_relocs=mask_relocs,
        vma=_parse_int(entry.get("vma"), 0),
        rounds=cfg["rounds"],
        beam=cfg["beam"],
        max_candidates=cfg["max_candidates"],
        time_budget_s=cfg["budget_per_fn"],
        objective=cfg["objective"],
        hygiene=not cfg["no_hygiene"],
    )
    if not hc["ok"]:
        return {
            "name": name,
            "ok": False,
            "matched": False,
            "error": hc["failures"][0][2] if hc["failures"] else "all variants failed",
            "tested": hc["tested_variants"],
            "elapsed_s": time.monotonic() - t0,
        }

    best_key, best_tag, best_code, best_res = hc["best"]
    base = hc["baseline"]
    base_dw = base[2]["dw"] if base is not None else None
    base_pct = round(base[2]["dist"]["percent"], 2) if base is not None else None
    improved = base is None or best_key < base[0]
    matched = bool(best_res["equal_raw"])
    saved_path = None

    if cfg["out_dir"] and (matched or (improved and best_code != cand_c)):
        os.makedirs(cfg["out_dir"], exist_ok=True)
        suffix = "_matched.c" if matched else "_best.c"
        saved_path = os.path.join(cfg["out_dir"], f"{name}{suffix}")
        open(saved_path, "w").write(best_code)

    perm_res = None
    if (
        not matched
        and cfg["permuter_timeout"] > 0
        and best_res["dw"] <= cfg["permuter_max_dw"]
        and os.path.exists(cfg["permuter_py"])
    ):
        with tempfile.TemporaryDirectory(prefix=f"hcb_perm_{name}_") as ptd:
            seed_c = os.path.join(ptd, f"{name}.c")
            open(seed_c, "w").write(best_code)
            wdir = os.path.join(ptd, "work")
            stage_workspace(
                cand_path=seed_c,
                work_dir=wdir,
                func_name=name,
                profile=best_res["profile"],
                section=section,
                include_dirs=inc_dirs,
                target_asm=t_path if t_kind == "target_asm" else None,
                ref_obj=t_path if t_kind == "ref_obj" else None,
                rom_path=t_path if t_kind == "rom" else None,
                rom_offset=_parse_int(entry.get("offset"), 0),
                rom_size=_parse_int(entry.get("size"), 0),
                vma=_parse_int(entry.get("vma"), 0),
            )
            perm_res = run_permuter(
                wdir,
                permuter_py=cfg["permuter_py"],
                jobs=1,
                timeout_s=cfg["permuter_timeout"],
            )
            if perm_res["matched"] and perm_res["best_source"]:
                matched = True
                best_tag = f"{best_tag}+decomp_permuter"
                if cfg["out_dir"]:
                    os.makedirs(cfg["out_dir"], exist_ok=True)
                    saved_path = os.path.join(cfg["out_dir"], f"{name}_matched.c")
                    shutil.copy2(perm_res["best_source"], saved_path)

    return {
        "name": name,
        "ok": True,
        "matched": matched,
        "improved": improved,
        "profile": best_res["profile"],
        "tag": best_tag,
        "base_dw": base_dw,
        "best_dw": 0 if matched else best_res["dw"],
        "base_pct": base_pct,
        "best_pct": 100.0 if matched else round(best_res["dist"]["percent"], 2),
        "rounds": hc["rounds_run"],
        "tested": hc["tested_variants"],
        "saved": saved_path,
        "permuter": None if perm_res is None else {
            "matched": perm_res["matched"],
            "best_score": perm_res["best_score"],
            "timed_out": perm_res["timed_out"],
        },
        "elapsed_s": round(time.monotonic() - t0, 2),
    }


def _discover_dir_targets(dir_path: str, section: str) -> list:
    targets = []
    for fn in sorted(os.listdir(dir_path)):
        if not fn.endswith(".c") or fn.endswith(("_best.c", "_matched.c")):
            continue
        stem = fn[:-2]
        c_path = os.path.join(dir_path, fn)
        s_path = os.path.join(dir_path, f"{stem}.s")
        o_path = os.path.join(dir_path, f"{stem}.o")
        if os.path.exists(o_path):
            targets.append({"name": stem, "cand": c_path, "ref_obj": o_path, "section": section})
        elif os.path.exists(s_path):
            targets.append({"name": stem, "cand": c_path, "target_asm": s_path, "section": section})
    return targets


def main() -> int:
    ap = argparse.ArgumentParser(description="Parallel batch profile-sweep, hill-climb, and permuter driver.")
    src = ap.add_mutually_exclusive_group(required=True)
    src.add_argument("--manifest", help="JSON array describing target functions")
    src.add_argument("--dir", help="Directory containing paired <name>.c and <name>.s/.o files")
    ap.add_argument("--rom", default=None, help="Default retail .z64 ROM for manifest entries omitting 'rom'")
    ap.add_argument("--out-dir", required=True, help="Directory to save improved/matched C files and report.json")
    ap.add_argument(
        "--profiles",
        default="gcc2951_w32_o2_r4k_asn64",
        help="Comma-separated compiler profile(s) from sn64_cc_wrap.py",
    )
    ap.add_argument("--section", default=".text", help="Default ELF section name (default: .text)")
    ap.add_argument("-I", "--include", action="append", default=[], help="Extra include directory (repeatable)")
    ap.add_argument("--mask-relocs", action="store_true", default=None)
    ap.add_argument("--no-mask-relocs", dest="mask_relocs", action="store_false")
    ap.add_argument("--rounds", type=int, default=2, help="Hill-climb rounds per function (default: 2)")
    ap.add_argument("--beam", type=int, default=2, help="Beam width per round (default: 2)")
    ap.add_argument("--max-candidates", type=int, default=96, help="Max variants per frontier node (default: 96)")
    ap.add_argument("--budget-per-fn", type=float, default=30.0, help="Seconds per function for hill-climb (default: 30)")
    ap.add_argument("--objective", choices=("dist", "exact_pareto"), default="dist")
    ap.add_argument("--permuter-timeout", type=int, default=0, help="Stage 3 decomp-permuter timeout in seconds (0 = disabled)")
    ap.add_argument("--permuter-max-dw", type=int, default=12, help="Max dw eligible for Stage 3 decomp-permuter (default: 12)")
    ap.add_argument("--permuter", default=_default_permuter_py(), help="Path to decomp-permuter/permuter.py")
    ap.add_argument("-j", "--workers", type=int, default=3, help="Parallel worker processes (default: 3)")
    ap.add_argument("--no-hygiene", action="store_true", help="Disable Pure-C inline-asm ban")
    args = ap.parse_args()

    profiles = [p.strip() for p in args.profiles.split(",") if p.strip()]
    for p in profiles:
        if p not in PROFILES:
            sys.stderr.write(f"Unknown compiler profile: {p!r}\n")
            return 2

    if args.manifest:
        targets = json.load(open(args.manifest))
    else:
        targets = _discover_dir_targets(args.dir, args.section)

    if not targets:
        sys.stderr.write("No target functions found.\n")
        return 1

    os.makedirs(args.out_dir, exist_ok=True)
    cfg = {
        "rom": args.rom,
        "out_dir": os.path.abspath(args.out_dir),
        "profiles": profiles,
        "section": args.section,
        "include_dirs": list(args.include),
        "mask_relocs": args.mask_relocs,
        "rounds": args.rounds,
        "beam": args.beam,
        "max_candidates": args.max_candidates,
        "budget_per_fn": args.budget_per_fn,
        "objective": args.objective,
        "permuter_timeout": args.permuter_timeout,
        "permuter_max_dw": args.permuter_max_dw,
        "permuter_py": args.permuter,
        "no_hygiene": args.no_hygiene,
    }

    workers = max(1, min(args.workers, len(targets)))
    t0 = time.monotonic()
    print(f"[hill_climb_batch] {len(targets)} target(s), workers={workers}, profiles={profiles}, rounds={args.rounds}")

    results = []
    if workers == 1:
        for entry in targets:
            res = _worker((entry, cfg))
            results.append(res)
            status = "MATCH" if res.get("matched") else ("IMPROVED" if res.get("improved") else ("OK" if res.get("ok") else "FAIL"))
            print(
                f"  [{status:8s}] {res['name']}: dw {res.get('base_dw')}->{res.get('best_dw')} "
                f"({res.get('best_pct')}%) [{res.get('profile')}/{res.get('tag')}] ({res['elapsed_s']}s)",
                flush=True,
            )
    else:
        with concurrent.futures.ProcessPoolExecutor(max_workers=workers) as ex:
            for res in ex.map(_worker, [(e, cfg) for e in targets]):
                results.append(res)
                status = "MATCH" if res.get("matched") else ("IMPROVED" if res.get("improved") else ("OK" if res.get("ok") else "FAIL"))
                print(
                    f"  [{status:8s}] {res['name']}: dw {res.get('base_dw')}->{res.get('best_dw')} "
                    f"({res.get('best_pct')}%) [{res.get('profile')}/{res.get('tag')}] ({res['elapsed_s']}s)",
                    flush=True,
                )

    n_match = sum(1 for r in results if r.get("matched"))
    n_imp = sum(1 for r in results if r.get("improved") and not r.get("matched"))
    n_fail = sum(1 for r in results if not r.get("ok"))
    report = {
        "total": len(results),
        "matched": n_match,
        "improved": n_imp,
        "failed": n_fail,
        "elapsed_s": round(time.monotonic() - t0, 2),
        "results": results,
    }
    rep_path = os.path.join(args.out_dir, "report.json")
    open(rep_path, "w").write(json.dumps(report, indent=2) + "\n")
    print(
        f"[hill_climb_batch] DONE in {report['elapsed_s']}s: "
        f"matched={n_match}/{len(results)} improved={n_imp} failed={n_fail} -> {rep_path}"
    )
    return 0 if n_fail < len(results) else 1


if __name__ == "__main__":
    sys.exit(main())
