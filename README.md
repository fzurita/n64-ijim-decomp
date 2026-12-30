# Ziggurat64 (`n64-ijim-decomp`)

An unofficial, open-source 100% byte-exact C decompilation, native source-level
PC port (**Ziggurat64**, `pc_port/` + `launcher/`), static recompilation runtime
(`recomp/`), and reusable N64 matching/porting toolkit compatible with the
Nintendo 64 (USA) release of *Indiana Jones and the Infernal Machine*.

> **Legal & Trademark Notice:** Ziggurat64 is an unofficial, non-commercial,
> open-source fan project and is **not** affiliated with, endorsed by, or
> sponsored by Lucasfilm Ltd., The Walt Disney Company, Factor 5, or Nintendo.
> All trademarks, trade names, game titles, and copyrights belong to their
> respective owners and are referenced solely to describe ROM compatibility.
>
> This repository and its releases contain **zero** copyrighted retail ROM
> bytes, game assets, CIC-NUS-6102 IPL3 binaries, RSP microcode binaries, raw
> ROM data tables, or retail hand-written assembly dumps. Every build and
> runtime loads ROM data directly from your own legally obtained retail `.z64`
> copy (`MD5: 70de1eab508596b6bbefd168b5d07194`).

---

## Project Pillars

| Directory | What it provides | Verified Output |
|---|---|---|
| [`decomp/`](decomp/README.md) | **100% matching N64 C decompilation:** all **2,439 / 2,439** C functions consolidated 1:1 into **252 unified retail `.o` translation units** (`0` raw-integer switch cases, real named structs/unions, `0` asm-hygiene violations). | `ijim.z64` (`MD5 70de1eab508596b6bbefd168b5d07194`, `0` diff bytes) + `ijim_game.elf` (`7,191` symbols) |
| [`pc_port/`](pc_port/README.md) | **Source-level native PC port:** compiles the 252 retail C TUs directly to x86_64 (4 minimal compatibility overlays), sparse 32-bit guest VA mirror, HLE OS/threads/MusyX audio/COG VM, **60 FPS physics / up to 120 FPS rendering**, **true widescreen**, and **RT64** (Factor 5 Naboo GBI HLE + SDL3 + Dear ImGui). | Linux stub (~670× RT), Linux RT64 offline (125/125 PNGs) & interactive, Windows `pc_port_boot.exe` (MinGW cross-build, Vulkan+D3D12) |
| [`recomp/`](recomp/README.md) | **Static recompilation port:** patched **N64Recomp** + deterministic post-pass pipeline (`recomp/scripts/`), custom C substrate, **paraLLEl-RDP** + Granite renderer, and SDL3 + Dear ImGui front-end. Generates the C corpus from the user's ROM + `decomp` ELF at build time. | `N64Recomp`, regenerated 6,855-body `ijim_game.c`, `ijim_v2_exec` (stub & paraLLEl-RDP+ImGui), 10/10 host `ctest` |
| [`tools/`](tools/README.md) | **Reusable N64 matching toolkit:** pure 7-file Factor 5 **GCC 2.95.1** x86_64 host-porting patch, automated toolchain installer (`setup_toolchain.sh` + `Dockerfile`), 7-commit MIPS `m2c` patch set, and standalone ROM-agnostic tools (`fingerprint_rom.py`, `compare_o.py`, `decomp_audit.py`). | Standalone & reusable on any N64 ROM |
| [`docs/`](docs/PLAYBOOK_NEW_ROM.md) | Complete **New-ROM Playbook**, **AI-Agent Workflow Guide**, and deep dives on architecture, Factor 5 compiler forensics, LP64 porting, N64-vs-PC Sith differences, and static recompilation. | Blueprint for future N64 projects |

---

## PC Port Showcase & Features

The native source-level PC port (`pc_port/`) compiles the matched C decompilation directly to x86_64 and enhances the game with modern high-frame-rate, widescreen, renderer, input, and quality-of-life features while keeping `decomp/` 100% byte-exact.

![PC Port running in-game Canyonlands at 120 FPS in 16:9 widescreen with RT64 and Dear ImGui GUI](docs/images/pc_port_120fps_widescreen.png)
*In-game Canyonlands running natively in 16:9 widescreen at 120 FPS (`SIM 60.0`, `VI/s 60.0`, `1280x720`) with the Dear ImGui menu bar and live status bar.*

| Frame Rate, Aspect Ratio & Settings Menu | Controls & Gamepad Remapping |
| :---: | :---: |
| ![PC Port Frame Rate and Game Settings GUI](docs/images/pc_port_gui_framerate.png) | ![PC Port Controls and Gamepad Dialog](docs/images/pc_port_gui_controls.png) |

### Key `pc_port` Features

- **60 FPS Gameplay Physics & Up to 120 FPS Rendering:** Native dt-scaled **60 FPS** Sith physics, camera, player/vehicle controls, AI, animations, and HUD timing — switchable live between `60 FPS (Smooth)` and `30 FPS (Retail)` — paired with **RT64** frame interpolation up to **120 FPS** (30 / 60 / 90 / 120 FPS variable cap) using split per-object world transforms and shared camera transforms for flicker-free shadows.
- **True Native Widescreen & Ultrawide:** Live switching between `Original (4:3)`, `Widescreen (Expand)`, and `Widescreen (16:9)` (`--widescreen` / `--aspect=4:3|expand|16:9`), with widened CPU frustum/portal culling (no side pop-in), corrected anamorphic N64 VI scaling, wide-wing billboard particles, and properly anchored 3D + 2D HUD elements.
- **Modern RT64 Graphics (Vulkan & D3D12):** Custom Factor 5 **Naboo 3D/2D** microcode HLE ([`fzurita/rt64` `f5-pc-port` branch](https://github.com/fzurita/rt64/tree/f5-pc-port)), **8 MiB Expansion Pak Hi-Res mode enabled by default** (`--ram=4` for 4 MiB), subpixel-accurate HUD/text rendering, and GPU-to-RDRAM framebuffer readback for pause/inventory backgrounds.
- **Interactive SDL3 + Dear ImGui Front-End & Launcher (`Ziggurat64.exe`):** DPI-aware launcher with ROM picker, drag-and-drop, and MD5 verification; single-window in-game menu bar (`Game`, `States`, `Help`), live status bar (`FPS`, `SIM`, `VI/s`, frame counter, resolution, speed, renderer, input, audio), fullscreen (`F11`, hides menus & status bar), pause (`P`), emulation speed (`1x` / `2x` `F8` / `4x` / `Unlimited`), live audio volume (`0–150%`) & mute, and auto-persisted window size & settings (`ijim_pc.cfg`).
- **Full Keyboard + Gamepad Remapping:** Simultaneous keyboard and SDL3 controller support with an in-app **Controls & Gamepad** dialog covering all N64 buttons, analog left-stick, and C-button mapping to keyboard, gamepad buttons, triggers, or right analog stick.
- **Save States & EEPROM Persistence:** 10 quick-access save-state slots (`F5` save / `F7` load), arbitrary file save/load (`Ctrl+S` / `Ctrl+L`), slot manager, and persistent 4-Kbit EEPROM (`eeprom.bin`) stored independently from `recomp/`.
- **Native MusyX Audio HLE:** Real-time host stereo PCM playback via SDL3 with low-latency preroll buffering.
- **Cross-Platform:** Native Linux builds (interactive RT64, headless offline PNG capture, and ~670× realtime stub) plus self-contained Windows x86_64 MinGW cross-builds (`pc_port_boot.exe`).

---

## Prerequisites

You need your own legally obtained big-endian retail ROM:
`Indiana Jones and the Infernal Machine (USA).z64` (`33,554,432 B`, `MD5: 70de1eab508596b6bbefd168b5d07194`).

Choose **Option A (Docker — recommended, 100% reproducible)** or **Option B (Native Debian/Ubuntu Linux)**:

- **Option A — Docker:** Only `docker` is required on the host. The [`Dockerfile`](Dockerfile) builds patched FSF GCC 2.95.1, installs IDO 5.3, KMC GCC 2.7.2, `binutils-mips-linux-gnu`, Python (`rabbitizer`, `pyelftools`), CMake, Ninja, GCC 14, and Vulkan/X11/ALSA/DBus/GTK3 dev headers.
- **Option B — Native Debian/Ubuntu Linux:**
  ```bash
  sudo apt-get update && sudo apt-get install -y \
    bash binutils-mips-linux-gnu bison build-essential cmake curl flex git \
    libasound2-dev libdbus-1-dev libgtk-3-dev libvulkan-dev libx11-dev \
    libxext-dev libxrandr-dev ninja-build patch pkg-config python3-venv texinfo
  # Install the 3 authentic N64 compilers + Python deps:
  python3 -m venv .venv && .venv/bin/pip install -r tools/requirements.txt
  bash tools/setup_toolchain.sh ./.toolchain 3
  export IJIM_TOOLCHAIN_DIR="$PWD/.toolchain"
  export PATH="$PWD/.venv/bin:$PATH"
  ```
  *(For Linux → Windows x86_64 cross-builds of `pc_port`, also install `sudo apt-get install -y mingw-w64`.)*

---

## Quick Start

### 1. Build the Reproducible Toolchain Container (Option A)

```bash
docker build -t n64-ijim-decomp .
```

### 2. Extract ROM Assets & Build a 100% Byte-Exact N64 ROM

```bash
docker run --rm --user "$(id -u):$(id -g)" \
  -v "$PWD":/work \
  -v /path/to/roms:/roms:ro \
  n64-ijim-decomp \
  bash -lc '
    cd /work/decomp
    make extract ROM="/roms/Indiana Jones and the Infernal Machine (USA).z64"
    make -j3 verify ROM="/roms/Indiana Jones and the Infernal Machine (USA).z64"
    make hygiene
  '
```

*(On native Linux Option B, run the same `make` commands directly inside `decomp/`.)*

This produces:
- `decomp/build/ijim_game.elf` (linked MIPS ELF with all 7,191 retail symbols — consumed by `pc_port` and `recomp`)
- `decomp/build/ijim.z64` (`33,554,432 B`, `MD5 70de1eab508596b6bbefd168b5d07194`, `CRC af9dcc15/1a723d88`, `0 differing bytes`, `VERIFY_ROM: GREEN`)
- Optional readable disassembly of extracted hand-written retail ASM islands: `make -C decomp disasm ROM=...`

### 3. Build & Run the Source-Level PC Port (`pc_port`)

Requires `decomp/build/ijim_game.elf` from Step 2. All CMake builds below work either natively on Linux (Option B) or inside the Docker container (`docker run --rm --user "$(id -u):$(id -g)" -v "$PWD":/work n64-ijim-decomp ...`):

```bash
# A. Fast headless stub build (no GPU required, ~670x realtime):
cmake -S pc_port -B pc_port/build_stub -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON
cmake --build pc_port/build_stub -j3 --target pc_port_boot
./pc_port/build_stub/pc_port_boot \
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64" --seconds=140

# B. Interactive RT64 + SDL3 + Dear ImGui build (Linux):
bash pc_port/tools/vendor_rt64.sh
cmake -S pc_port -B pc_port/build_rt64 -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_rt64 -j3 --target pc_port_boot
./pc_port/build_rt64/pc_port_boot \
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64"

# C. Windows x86_64 cross-build from Linux (auto-fetches SDL3 3.2.10, needs mingw-w64):
cmake -S pc_port -B pc_port/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/pc_port/cmake/toolchain-mingw-pcport.cmake" \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_win -j3 --target pc_port_boot
# Output: pc_port/build_win/pc_port_boot.exe (self-contained PE executable, Vulkan + D3D12)
```

See [`pc_port/README.md`](pc_port/README.md) for all runtime CLI options (`--widescreen`, `--aspect=16:9`, `--physics-fps=60`, `--max-fps=120`, `--ram=4|8`), offline frame capture (`PC_PORT_RT64_OFFLINE=ON`), and GUI hotkeys. 8 MiB Expansion Pak Hi-Res mode is enabled by default.

### 4. Build the Static Recompilation Port (`recomp`)

```bash
# 1. Build patched N64Recomp from upstream commit 598ce208 + IJIM patch:
bash recomp/scripts/build_n64recomp.sh 3

# 2. Generate recomp/gen/recomp/ijim_game.c (~12 min, ~230 MiB disk):
bash recomp/scripts/exec_lane/regen_all.sh \
  --rom "/path/to/Indiana Jones and the Infernal Machine (USA).z64" \
  --skip-rombuild --promote

# 3. Materialize pinned paraLLEl-RDP + Granite + Dear ImGui:
bash recomp/third_party/prdp_patches/prepare_pinned_sources.sh
bash recomp/scripts/setup_imgui.sh

# 4. Configure, build, and run host unit tests:
cmake -S recomp -B recomp/build -G Ninja \
  -DIJIM_ENABLE_RDP_BACKEND=ON -DIJIM_PLAY566_SDL=ON
cmake --build recomp/build -j3
ctest --test-dir recomp/build --output-on-failure
```

See [`recomp/README.md`](recomp/README.md) for runtime CLI invocations.

---

## Documentation & Playbooks for Future N64 Projects

- **[`docs/PLAYBOOK_NEW_ROM.md`](docs/PLAYBOOK_NEW_ROM.md)** — Complete Phase 0–Phase 5 blueprint for taking *another* N64 ROM from raw `.z64` → 100% matching C → native source-level PC port & static recompilation
- **[`docs/AGENT_WORKFLOW.md`](docs/AGENT_WORKFLOW.md)** — Engineering discipline, verification gates, and cold-start prompt template for AI coding agents repeating this process on new ROMs
- [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) — How `decomp/`, `pc_port/`, and `recomp/` share one canonical ELF/ROM truth
- [`docs/FACTOR5_COMPILER.md`](docs/FACTOR5_COMPILER.md) — Proof of Factor 5's unmodified FSF GCC 2.95.1 Win32 compiler and modern host-porting traps (`-fwrapv`, `-0.0f`)
- [`docs/LP64_PORTING.md`](docs/LP64_PORTING.md) — Compiling 32-bit N64 matched C on 64-bit hosts (`F5_PTR`, guest VA mirror, GCC 2.95.1 TBAA barriers, minimal compatibility overlays)
- [`docs/SITH_N64_VS_PC.md`](docs/SITH_N64_VS_PC.md) — Verified enum and engine divergences between N64 *Infernal Machine* and PC *Jones3D*
- [`docs/RECOMP_NOTES.md`](docs/RECOMP_NOTES.md) — Static recompilation post-passes, label binding, and substrate design notes
- [`CONTRIBUTING.md`](CONTRIBUTING.md) — Guidelines for contributing and adapting this toolkit

## License

Original repository code is licensed under the [MIT License](LICENSE). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party upstream toolchains, patches, and libraries.
