#!/usr/bin/env python3
"""setup_permuter.py — Standalone decomp-permuter workspace stager & runner.

Stages any candidate C file + target MIPS assembly / compiled `.o` / retail
`.z64` ROM slice into a ready-to-run `decomp-permuter` directory (`base.c`,
`target.o`, `compile.sh`, `settings.toml`) wired to `decomp/tools/sn64_cc_wrap.py`.

Optionally runs `permuter.py` immediately (`--run`) under a wall-clock timeout
and copies any `score=0` match out to `--out`.

Examples:
  # Stage a workspace from a candidate .c and target .s assembly:
  python3 tools/matching_kit/setup_permuter.py \\
    --cand cand.c --target-asm target.s --func my_func \\
    --profile gcc2951_w32_o2_r4k_asn64 --work-dir ./perm_work/my_func

  # Stage from a retail .z64 ROM slice and run decomp-permuter for 60s:
  python3 tools/matching_kit/setup_permuter.py \\
    --cand cand.c --rom game.z64 --offset 0x1000 --size 0x120 --func my_func \\
    --profile gcc2951_w32_o2_r4k_asn64 --work-dir ./perm_work/my_func \\
    --run --timeout 60 -j 3
"""

import argparse
import os
import re
import shlex
import shutil
import stat
import struct
import subprocess
import sys

_HERE = os.path.dirname(os.path.abspath(__file__))
_REPO_ROOT = os.path.normpath(os.path.join(_HERE, "..", ".."))
_DECOMP_TOOLS = os.path.join(_REPO_ROOT, "decomp", "tools")
if _DECOMP_TOOLS not in sys.path:
    sys.path.insert(0, _DECOMP_TOOLS)

from sn64_cc_wrap import GAS, PROFILES, _tool_env  # noqa: E402


def _default_permuter_py() -> str:
    env = os.environ.get("DECOMP_PERMUTER_PY")
    if env:
        return os.path.expanduser(env)
    local = os.path.join(_REPO_ROOT, "tools", "permuter", "src", "permuter.py")
    if os.path.exists(local):
        return local
    return local


def _rom_slice_to_asm(raw: bytes, func_name: str, section: str, vma: int = 0) -> str:
    """Emit an assemblable MIPS .s file from raw big-endian ROM bytes."""
    n = len(raw) // 4
    words = struct.unpack(f">{n}I", raw[: n * 4])
    lines = [
        ".set noat",
        ".set noreorder",
        ".set gp=64",
        f'.section {section}, "ax", @progbits',
        f".globl {func_name}",
        f".ent {func_name}",
        f"{func_name}:",
    ]
    for i, w in enumerate(words):
        lines.append(f"    .word 0x{w:08x}  /* +0x{i * 4:04x} */")
    lines.append(f".end {func_name}")
    lines.append("")
    return "\n".join(lines)


def _infer_func_name(cand_c: str, fallback: str) -> str:
    """Best-effort extraction of the first C function definition name."""
    for m in re.finditer(
        r"^[A-Za-z_][A-Za-z0-9_\s\*]*?\b([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{}]*\)\s*\{",
        cand_c,
        re.MULTILINE,
    ):
        nm = m.group(1)
        if nm not in ("if", "for", "while", "switch"):
            return nm
    return fallback


def stage_workspace(
    cand_path: str,
    work_dir: str,
    func_name: str,
    profile: str,
    section: str = ".text",
    include_dirs: list = None,
    target_asm: str = None,
    ref_obj: str = None,
    rom_path: str = None,
    rom_offset: int = 0,
    rom_size: int = 0,
    vma: int = 0,
) -> dict:
    """Create base.c, target.o, compile.sh, and settings.toml in `work_dir`."""
    os.makedirs(work_dir, exist_ok=True)
    cand_abs = os.path.abspath(cand_path)
    cand_txt = open(cand_abs).read()
    base_c = os.path.join(work_dir, "base.c")
    open(base_c, "w").write(cand_txt)

    target_o = os.path.join(work_dir, "target.o")
    if ref_obj:
        shutil.copy2(ref_obj, target_o)
    else:
        target_s = os.path.join(work_dir, "target.s")
        if target_asm:
            s_raw = open(target_asm).read()
            if ".section" not in s_raw and ".text" not in s_raw:
                s_raw = (
                    ".set noat\n.set noreorder\n.set gp=64\n"
                    f'.section {section}, "ax", @progbits\n' + s_raw
                )
            open(target_s, "w").write(s_raw)
        elif rom_path:
            rom = open(rom_path, "rb").read()
            raw = rom[rom_offset : rom_offset + rom_size]
            open(target_s, "w").write(_rom_slice_to_asm(raw, func_name, section, vma=vma))
        else:
            raise ValueError("One of target_asm, ref_obj, or rom_path is required")
        subprocess.run(
            [GAS, "-EB", "-march=vr4300", "-mtune=vr4300", "-mabi=32", "-G", "0", "-o", target_o, target_s],
            env=_tool_env(),
            check=True,
        )

    inc_dirs = list(include_dirs or [])
    cand_dir = os.path.dirname(cand_abs)
    if cand_dir not in inc_dirs:
        inc_dirs.append(cand_dir)
    default_inc = os.path.join(_REPO_ROOT, "decomp", "include")
    if os.path.isdir(default_inc) and default_inc not in inc_dirs:
        inc_dirs.append(default_inc)

    inc_flags = " ".join(f"-I {shlex.quote(d)}" for d in inc_dirs)
    wrap_py = os.path.join(_DECOMP_TOOLS, "sn64_cc_wrap.py")
    py_bin = sys.executable or "python3"
    compile_sh = os.path.join(work_dir, "compile.sh")
    open(compile_sh, "w").write(
        "#!/usr/bin/env bash\n"
        "set -euo pipefail\n"
        f'exec {shlex.quote(py_bin)} {shlex.quote(wrap_py)} '
        f'--profile={shlex.quote(profile)} {inc_flags} '
        f'--section={shlex.quote(section)} "$1" -o "$3"\n'
    )
    os.chmod(
        compile_sh,
        os.stat(compile_sh).st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH,
    )

    ctype = "ido" if profile.startswith("ido") else "gcc"
    settings_toml = os.path.join(work_dir, "settings.toml")
    open(settings_toml, "w").write(
        f'func_name = "{func_name}"\ncompiler_type = "{ctype}"\n'
    )
    return {
        "work_dir": work_dir,
        "base_c": base_c,
        "target_o": target_o,
        "compile_sh": compile_sh,
        "settings_toml": settings_toml,
        "func_name": func_name,
        "profile": profile,
    }


def run_permuter(
    work_dir: str,
    permuter_py: str,
    jobs: int = 3,
    timeout_s: int = 60,
    stop_on_zero: bool = True,
) -> dict:
    """Invoke `decomp-permuter/permuter.py` on `work_dir` and return outcome."""
    if not os.path.exists(permuter_py):
        raise FileNotFoundError(
            f"decomp-permuter not found at {permuter_py}. "
            f"Install it with: bash tools/permuter/setup_permuter.sh"
        )
    cmd = [sys.executable or "python3", permuter_py, "-j", str(max(1, jobs))]
    if stop_on_zero:
        cmd.append("--stop-on-zero")
    cmd.append(work_dir)
    timed_out = False
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout_s)
        out = (r.stdout or "") + "\n" + (r.stderr or "")
        rc = r.returncode
    except subprocess.TimeoutExpired as exc:
        timed_out = True
        out = ((exc.stdout or b"").decode(errors="replace") if isinstance(exc.stdout, bytes) else (exc.stdout or "")) + "\n" + (
            (exc.stderr or b"").decode(errors="replace") if isinstance(exc.stderr, bytes) else (exc.stderr or "")
        )
        rc = 124

    best_score = None
    best_source = None
    for d in sorted(os.listdir(work_dir)):
        if d.startswith("output-"):
            try:
                sc = int(d.split("-")[1])
            except (IndexError, ValueError):
                continue
            sp = os.path.join(work_dir, d, "source.c")
            if os.path.exists(sp) and (best_score is None or sc < best_score):
                best_score = sc
                best_source = sp

    return {
        "rc": rc,
        "timed_out": timed_out,
        "best_score": best_score,
        "best_source": best_source,
        "matched": best_score == 0,
        "log_tail": "\n".join(out.splitlines()[-20:]),
    }


def main() -> int:
    ap = argparse.ArgumentParser(description="Stage and optionally run decomp-permuter on any N64 function.")
    ap.add_argument("--cand", required=True, help="Candidate C file")
    tgt = ap.add_mutually_exclusive_group(required=True)
    tgt.add_argument("--target-asm", help="Target MIPS .s assembly file")
    tgt.add_argument("--ref-obj", help="Reference compiled MIPS .o file")
    tgt.add_argument("--rom", help="Retail big-endian .z64 ROM")
    ap.add_argument("--offset", type=lambda x: int(x, 0), default=0, help="Byte offset inside --rom")
    ap.add_argument("--size", type=lambda x: int(x, 0), default=0, help="Byte size inside --rom")
    ap.add_argument("--vma", type=lambda x: int(x, 0), default=0, help="Optional VRAM base")
    ap.add_argument("--func", default=None, help="Target function name (inferred from --cand if omitted)")
    ap.add_argument("--profile", default="gcc2951_w32_o2_r4k_asn64", help="Compiler profile from sn64_cc_wrap.py")
    ap.add_argument("--section", default=".text", help="ELF section name (default: .text)")
    ap.add_argument("-I", "--include", action="append", default=[], help="Extra include directory (repeatable)")
    ap.add_argument("--work-dir", required=True, help="Output directory for staged permuter workspace")
    ap.add_argument("--run", action="store_true", help="Run decomp-permuter immediately after staging")
    ap.add_argument("--permuter", default=_default_permuter_py(), help="Path to decomp-permuter/permuter.py")
    ap.add_argument("-j", "--jobs", type=int, default=3, help="Permuter worker threads (default: 3)")
    ap.add_argument("--timeout", type=int, default=60, help="Timeout in seconds for --run (default: 60)")
    ap.add_argument("--out", default=None, help="Copy best permuter source.c to this path")
    args = ap.parse_args()

    if args.profile not in PROFILES:
        sys.stderr.write(f"Unknown compiler profile: {args.profile!r}\n")
        return 2
    if args.rom and args.size <= 0:
        sys.stderr.write("--size is required with --rom\n")
        return 2

    cand_txt = open(args.cand).read()
    fallback_nm = os.path.splitext(os.path.basename(args.cand))[0]
    func_name = args.func or _infer_func_name(cand_txt, fallback_nm)

    info = stage_workspace(
        cand_path=args.cand,
        work_dir=os.path.abspath(args.work_dir),
        func_name=func_name,
        profile=args.profile,
        section=args.section,
        include_dirs=args.include,
        target_asm=args.target_asm,
        ref_obj=args.ref_obj,
        rom_path=args.rom,
        rom_offset=args.offset,
        rom_size=args.size,
        vma=args.vma,
    )
    print(f"Staged permuter workspace: {info['work_dir']} (func={func_name}, profile={args.profile})")
    if not args.run:
        print(f"Run: python3 {args.permuter} -j {args.jobs} --stop-on-zero {info['work_dir']}")
        return 0

    res = run_permuter(
        info["work_dir"],
        permuter_py=args.permuter,
        jobs=args.jobs,
        timeout_s=args.timeout,
    )
    print(
        f"[permuter] matched={res['matched']} best_score={res['best_score']} "
        f"timed_out={res['timed_out']} rc={res['rc']}"
    )
    if res["best_source"]:
        print(f"  best_source: {res['best_source']}")
        if args.out:
            shutil.copy2(res["best_source"], args.out)
            print(f"  saved_to   : {args.out}")
    return 0 if res["matched"] else 1


if __name__ == "__main__":
    sys.exit(main())
