#!/usr/bin/env python3
"""create_release.py — Build, audit, and package a clean public release for
Ziggurat64 (Launcher + Native PC Port).

Builds both `ijim_launcher` (packaged as `Ziggurat64.exe`) and `pc_port_boot`
for Windows (MinGW-w64), strips the launcher executable while preserving
`pc_port_boot.exe`'s PE-COFF symtab, verifies that ZERO retail ROM bytes or
copyrighted assets are included, and emits `Ziggurat64-<ver>-win64.zip` +
`SHA256SUMS.txt` + `RELEASE_NOTES.md`.

Usage examples:
  python3 tools/create_release.py --version v0.1.0
  python3 tools/create_release.py --version v0.1.0 --copy-to <export-dir>
  python3 tools/create_release.py --version v0.1.0 --skip-build
"""
from __future__ import annotations

import argparse
import hashlib
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

FORBIDDEN_EXTS = {
    ".z64", ".n64", ".v64", ".rom",
    ".elf", ".ck", ".bin", ".mpk", ".eep", ".sra", ".fla", ".sav",
    ".cfg", ".ini", ".log", ".tmp", ".bat", ".ps1", ".pdb",
}

ALLOWED_SYSTEM_DLLS = {
    "advapi32.dll", "bcrypt.dll", "cfgmgr32.dll", "comctl32.dll",
    "comdlg32.dll", "crypt32.dll", "d3d12.dll", "d3dcompiler_47.dll",
    "dbghelp.dll", "dwmapi.dll", "dxgi.dll", "gdi32.dll", "imm32.dll",
    "kernel32.dll", "msvcrt.dll", "ntdll.dll", "ole32.dll", "oleaut32.dll",
    "opengl32.dll", "powrprof.dll", "propsys.dll", "psapi.dll",
    "rpcrt4.dll", "secur32.dll", "setupapi.dll", "shcore.dll",
    "shell32.dll", "shlwapi.dll", "ucrtbase.dll", "user32.dll",
    "userenv.dll", "uxtheme.dll", "version.dll", "vulkan-1.dll",
    "winmm.dll", "ws2_32.dll", "xinput1_4.dll", "xinput9_1_0.dll",
}


def run(cmd: list[str], cwd: Path | None = None) -> None:
    print(f"[release] $ {' '.join(cmd)}", flush=True)
    subprocess.run(cmd, cwd=cwd, check=True)


def capture(cmd: list[str]) -> str:
    res = subprocess.run(cmd, check=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    return res.stdout


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        while True:
            chunk = f.read(1 << 20)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def read_pe_dll_imports(exe_path: Path) -> list[str]:
    out = capture(["x86_64-w64-mingw32-objdump", "-p", str(exe_path)])
    dlls: list[str] = []
    for line in out.splitlines():
        s = line.strip()
        if s.startswith("DLL Name:"):
            dlls.append(s.split(":", 1)[1].strip())
    return dlls


def audit_pc_port_no_retail_bytes(exe_path: Path, retail_rom: Path | None) -> None:
    # 1. Confirm legacy pc_embedded_blob symbol is absent.
    nm_out = capture(["x86_64-w64-mingw32-nm", str(exe_path)])
    for line in nm_out.splitlines():
        parts = line.split()
        if parts and parts[-1] == "pc_embedded_blob":
            raise RuntimeError(f"AUDIT FAILED: pc_embedded_blob symbol still present in {exe_path}")
    print(f"[audit] PASS: pc_embedded_blob absent from {exe_path.name}")

    # 2. If a local retail .z64 is available, verify zero 64-byte slices from
    #    ROM 0x1000..0x10c290 (.main/.ovl .text/.data) appear in the executable
    #    (checking raw BE, 16-bit byte-swapped, and 32-bit byte-swapped forms
    #    at a 256-byte stride so small retail LUTs like 512 B resample tables
    #    cannot slip through).
    if retail_rom and retail_rom.is_file():
        rom = retail_rom.read_bytes()
        exe = exe_path.read_bytes()
        checked = 0
        hits = 0
        for off in range(0x1000, min(0x10C290, len(rom)) - 64, 256):
            # Skip standard RFC 1951 DEFLATE cplens/cpdist tables in retail zlib
            # (ROM 0x4D900..0x4DC00), which identically appear in host zlib/RT64.
            if 0x4D900 <= off < 0x4DC00:
                continue
            chunk = rom[off:off + 64]
            if len(set(chunk)) < 8:
                continue
            checked += 1
            bs16 = b"".join(chunk[i:i + 2][::-1] for i in range(0, 64, 2))
            bs32 = b"".join(chunk[i:i + 4][::-1] for i in range(0, 64, 4))
            if chunk in exe or bs16 in exe or bs32 in exe:
                hits += 1
        if hits != 0:
            raise RuntimeError(
                f"AUDIT FAILED: {hits}/{checked} retail ROM 64-byte slices matched in {exe_path}"
            )
        print(f"[audit] PASS: 0/{checked} retail ROM slices (BE/LE16/LE32) matched in {exe_path.name}")
    else:
        print("[audit] INFO: no local retail ROM present; skipped raw-slice scan (symbol check passed)")


def audit_pe_imports(exe_path: Path, allowed_local: set[str]) -> None:
    dlls = read_pe_dll_imports(exe_path)
    bad = [d for d in dlls if d.lower() not in ALLOWED_SYSTEM_DLLS and d.lower() not in allowed_local]
    if bad:
        raise RuntimeError(f"AUDIT FAILED: {exe_path.name} imports unexpected DLLs: {bad}")
    print(f"[audit] PASS: {exe_path.name} imports only allowed DLLs ({len(dlls)} total)")


def audit_staging_tree(stage_root: Path) -> None:
    for p in stage_root.rglob("*"):
        if not p.is_file():
            continue
        if p.suffix.lower() in FORBIDDEN_EXTS:
            raise RuntimeError(f"AUDIT FAILED: forbidden file in release staging: {p.relative_to(stage_root)}")
    print(f"[audit] PASS: zero forbidden extensions in {stage_root.name}")


def render_quick_start_readme(version: str) -> str:
    return f"""Ziggurat64 ({version}) — Native PC Port
=======================================

LEGAL & TRADEMARK NOTICE
------------------------
Ziggurat64 is an unofficial, non-commercial, open-source PC port engine and is
NOT affiliated with, endorsed by, or sponsored by Lucasfilm Ltd., The Walt
Disney Company, Factor 5, or Nintendo. All trademarks, trade names, game
titles, and copyrights are the property of their respective owners and are
mentioned solely to identify ROM compatibility.

This package contains NO copyrighted game assets, textures, audio, or ROM data.
You must supply your own legally obtained big-endian Nintendo 64 ROM of
Indiana Jones and the Infernal Machine (USA):
  Format: Big-endian .z64
  Size:   33,554,432 bytes (32 MiB)
  MD5:    70de1eab508596b6bbefd168b5d07194

Quick Start
-----------
1. Extract this entire folder anywhere on your PC.
2. Run `Ziggurat64.exe`.
3. Click "Browse..." (or drag & drop your .z64 ROM onto the launcher window).
4. Once the ROM shows as verified, click "Play".

Requirements (Windows 64-bit)
-----------------------------
- Windows 10 / 11 (64-bit)
- Direct3D 12 or Vulkan 1.2 capable GPU (up-to-date graphics drivers)
- Optional: XInput / Xbox / PlayStation / Switch controller

Default Controls & Hotkeys
--------------------------
Gamepad (plug in anytime):
  Left Stick      Move             A / B / Y        A / B / Z
  Right Stick     C-Buttons        LB / RB          L / R
  D-Pad           D-Pad            Start            Start

Keyboard:
  WASD / Numpad   Analog Stick     Arrow Keys       D-Pad
  Space / J       A                K / Left Ctrl    B
  Left Shift / Z  Z                Enter            Start
  Q / E           L / R            ; . , /          C-Up / Down / Left / Right

Hotkeys:
  F5              Quick Save (current slot)
  F7 / F9         Quick Load (current slot)
  F6 / Shift+F6   Cycle Save Slot (0-9)
  Ctrl+0..9       Select Save Slot 0-9
  Ctrl+S / Ctrl+L Save / Load state file dialog
  F8              Toggle 2x Fast-Forward (120 Hz)
  F11             Toggle Fullscreen (hides menus & status bar)
  P               Pause / Resume
  ESC             Close open dialog or exit

All bindings, frame rate (60/120 FPS), and aspect ratio (4:3 / Widescreen)
can be customized in the Game menu.

Save Data Locations
-------------------
- EEPROM & Save States: %LOCALAPPDATA%\\ijim_pc_port\\
- Launcher Config:      %LOCALAPPDATA%\\ijim_launcher\\launcher.cfg

Source & Licenses
-----------------
See LICENSE and THIRD_PARTY_NOTICES.md in this folder.
Repository: https://github.com/fzurita/n64-ijim-decomp
"""


def render_release_notes(version: str, archive_name: str, archive_size_mb: float, checksums: str) -> str:
    return f"""## Ziggurat64 {version}

> **Legal & Trademark Notice:** Ziggurat64 is an unofficial, non-commercial, open-source project and is not affiliated with, endorsed by, or sponsored by Lucasfilm Ltd., The Walt Disney Company, Factor 5, or Nintendo. All trademarks and copyrights belong to their respective owners. This release contains **zero** copyrighted ROM bytes or game assets.

Bring your own legally obtained big-endian **USA `.z64` ROM** of *Indiana Jones and the Infernal Machine* (N64, 32 MiB, MD5 `70de1eab508596b6bbefd168b5d07194`). All game data is loaded directly from your ROM at runtime.

### Highlights (`{archive_name}`, {archive_size_mb:.1f} MiB)
- **GUI Launcher (`Ziggurat64.exe`)** — DPI-aware launcher with ROM file picker, drag-and-drop support, MD5 verification, and one-click Play.
- **Native PC Port (`pc_port/pc_port_boot.exe`)**
  - RT64 D3D12/Vulkan hardware renderer with widescreen support (Expand / 16:9) and crisp HD HUD text
  - Smooth 60 FPS physics with variable rendering up to 120 FPS (or retail 30 FPS mode)
  - Cross-version World Snapshot save states (10 quick slots + file dialogs) & live EEPROM saving
  - Customizable keyboard + gamepad bindings (including triggers & right-stick C-buttons)
  - DPI-scaled UI, fullscreen menu hiding (`F11`), automatic window-size persistence, and `F8` 2x fast-forward toggle

### Quick Start
1. Download and extract `{archive_name}`.
2. Run `Ziggurat64.exe`.
3. Select your compatible USA `.z64` ROM and click **Play**.

### SHA-256 Checksums
```text
{checksums.strip()}
```
"""


def build_win64(args: argparse.Namespace) -> tuple[Path, Path, Path, Path]:
    pc_build = Path(args.pc_win_build).expanduser().resolve()

    if args.verify_decomp:
        run(["make", "-C", str(REPO_ROOT / "decomp"), f"-j{args.jobs}", "verify"])

    if not args.skip_build:
        if not (pc_build / "CMakeCache.txt").is_file():
            run([
                "cmake", "-G", "Ninja",
                "-S", str(REPO_ROOT / "pc_port"),
                "-B", str(pc_build),
                f"-DCMAKE_TOOLCHAIN_FILE={REPO_ROOT / 'pc_port' / 'cmake' / 'toolchain-mingw-pcport.cmake'}",
                "-DCMAKE_BUILD_TYPE=Release",
                "-DPC_PORT_RT64=ON",
                "-DPC_PORT_INTERACTIVE=ON",
                "-DPC_PORT_MATCHED_SOURCES=ON",
                "-DPC_PORT_HLE_THREADS=ON",
                "-DPC_PORT_EMBED_ELF=ON",
            ])
        run([
            "cmake", "--build", str(pc_build),
            "--target", "pc_port_boot", "ijim_launcher",
            f"-j{args.jobs}",
        ])

    pc_exe = pc_build / "pc_port_boot.exe"
    launcher_exe = pc_build / "ijim_launcher.exe"
    dxc_dll = pc_build / "third_party" / "rt64" / "dxcompiler.dll"
    dxil_dll = pc_build / "third_party" / "rt64" / "dxil.dll"

    for label, p in [
        ("pc_port_boot.exe", pc_exe),
        ("ijim_launcher.exe", launcher_exe),
        ("dxcompiler.dll", dxc_dll),
        ("dxil.dll", dxil_dll),
    ]:
        if not p.is_file():
            raise RuntimeError(f"Missing required release artifact {label}: {p}")

    return pc_exe, launcher_exe, dxc_dll, dxil_dll


def package_win64(args: argparse.Namespace, out_dir: Path) -> Path:
    pc_exe, launcher_exe, dxc_dll, dxil_dll = build_win64(args)

    pkg_stem = f"Ziggurat64-{args.version}-win64"
    zip_path = out_dir / f"{pkg_stem}.zip"
    retail_rom = REPO_ROOT / "decomp" / "build" / "ijim.z64"

    out_dir.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix=".stage_", dir=str(out_dir)) as tmp:
        stage_root = Path(tmp) / pkg_stem
        pc_dir = stage_root / "pc_port"
        pc_dir.mkdir(parents=True)

        # Strip launcher executable (packaged as Ziggurat64.exe); keep
        # pc_port_boot.exe unstripped because pc_loader.c joins guest VAs
        # against its PE-COFF symbol table.
        staged_launcher = stage_root / "Ziggurat64.exe"
        staged_pc = pc_dir / "pc_port_boot.exe"

        run(["x86_64-w64-mingw32-strip", "-s", "-o", str(staged_launcher), str(launcher_exe)])
        shutil.copy2(pc_exe, staged_pc)
        shutil.copy2(dxc_dll, pc_dir / "dxcompiler.dll")
        shutil.copy2(dxil_dll, pc_dir / "dxil.dll")

        (stage_root / "README.txt").write_text(render_quick_start_readme(args.version), encoding="utf-8")
        for doc_name in ("LICENSE", "THIRD_PARTY_NOTICES.md"):
            doc_src = REPO_ROOT / doc_name
            if doc_src.is_file():
                shutil.copy2(doc_src, stage_root / doc_name)

        # Hard pre-zip audits
        audit_pc_port_no_retail_bytes(staged_pc, retail_rom if retail_rom.is_file() else None)
        audit_pe_imports(staged_launcher, set())
        audit_pe_imports(staged_pc, {"dxcompiler.dll", "dxil.dll"})
        audit_staging_tree(stage_root)

        files = sorted(p for p in stage_root.rglob("*") if p.is_file())
        print(f"[release] Packing {len(files)} files -> {zip_path}", flush=True)
        with zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
            for f in files:
                arcname = f.relative_to(stage_root.parent).as_posix()
                zf.write(f, arcname)

    return zip_path


def main() -> int:
    ap = argparse.ArgumentParser(description="Build, audit, and package a clean IJIM PC Port release archive.")
    ap.add_argument("--version", default="v0.1.0", help="Release version tag (default: v0.1.0)")
    ap.add_argument("--jobs", type=int, default=3, help="Parallel build jobs (default: 3)")
    ap.add_argument("--out-dir", default="", help="Output directory (default: <repo>/release/<version>)")
    ap.add_argument("--copy-to", default="", help="Optional secondary directory to copy release files into")
    ap.add_argument("--skip-build", action="store_true", help="Skip cmake builds and package existing binaries")
    ap.add_argument("--verify-decomp", action="store_true", help="Run `make -C decomp verify` before building")
    ap.add_argument("--pc-win-build", default=str(REPO_ROOT / "pc_port" / "build_win"))
    args = ap.parse_args()

    out_dir = Path(args.out_dir).expanduser().resolve() if args.out_dir else (REPO_ROOT / "release" / args.version)
    out_dir.mkdir(parents=True, exist_ok=True)

    zip_path = package_win64(args, out_dir)
    zip_sha = sha256_file(zip_path)
    zip_mb = zip_path.stat().st_size / (1024.0 * 1024.0)

    checksums_text = f"{zip_sha}  {zip_path.name}\n"
    checksums_path = out_dir / "SHA256SUMS.txt"
    checksums_path.write_text(checksums_text, encoding="utf-8")

    notes_path = out_dir / "RELEASE_NOTES.md"
    notes_path.write_text(
        render_release_notes(args.version, zip_path.name, zip_mb, checksums_text),
        encoding="utf-8",
    )

    if args.copy_to:
        dst_dir = Path(args.copy_to).expanduser().resolve()
        dst_dir.mkdir(parents=True, exist_ok=True)
        for src in (zip_path, checksums_path, notes_path):
            shutil.copy2(src, dst_dir / src.name)
        print(f"[release] Copied release artifacts to {dst_dir}")

    print("\n=== RELEASE READY ===")
    print(f"  Archive:   {zip_path} ({zip_mb:.2f} MiB)")
    print(f"  SHA-256:   {zip_sha}")
    print(f"  Checksums: {checksums_path}")
    print(f"  Notes:     {notes_path}")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        print(f"[release] ERROR: {exc}", file=sys.stderr)
        sys.exit(1)
