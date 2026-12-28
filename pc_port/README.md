# `pc_port/` — Native Source-Level PC Port (Matched C + HLE + RT64)

A native 64-bit PC port that compiles the **252 unified retail C translation
units from `../decomp/src/matching/` directly to x86_64 host code**, using:

- **Sparse 32-bit guest VA mirror** (`src/pc_guestmem.c`): maps a physical-indexed memfd (or Windows virtual mapping) into KUSEG (`0x40000000`), KSEG0 (`0x80000000`), and KSEG1 (`0xA0000000`) so N64 virtual addresses and `F5_PTR` guest dereferences work natively on LP64 without touching game logic.
- **4 compatibility overlays** (`src/matched_compat/`): only the 4 largest low-level host/runtime rewrites (`dl_renderer.c`, `heap.c`, `pimgr.c`, `vimgr.c`) are overlaid at CMake configure time; all smaller `LP64/LE/ABI`, 60 FPS, widescreen, and save-state hooks live directly in `../decomp/src/matching/` under `#ifdef PC_PORT` while leaving the N64 ROM 100% byte-exact.
- **HLE OS, fiber threads, MusyX audio, COG VM, and ASM rewrites** (`src/hle/`): host-native replacements for retail hand-written MIPS assembly routines and `libultra` OS threads (`PC_PORT_HLE_THREADS=ON`).
- **RT64 renderer + Factor 5 Naboo GBI HLE** ([`fzurita/rt64` `f5-pc-port`](https://github.com/fzurita/rt64/tree/f5-pc-port) + `src/gfx/pc_gfx_rt64.cpp`): unified Factor 5 RT64 fork fetched at a pinned SHA by `tools/vendor_rt64.sh` (no repo-local RT64 patches), providing SDL3 windowing, offline headless capture, full Factor 5 Naboo 3D/2D microcode HLE, high-FPS interpolation with split world/camera transforms, true widescreen viewport/particle expansion, GPU→RDRAM pause-screen readback, MinGW cross-build support, and Dear ImGui chrome.
- **Embedded ELF metadata** (`tools/gen_embedded_elf.py`): embeds section ranges and function-pointer metadata from `../decomp/build/ijim_game.elf` at build time so runtime only needs the retail `.z64`.

## Screenshots

![PC Port in-game Canyonlands at 120 FPS in 16:9 widescreen](../docs/images/pc_port_120fps_widescreen.png)
*In-game Canyonlands running at 120 FPS (`SIM 60.0`, `VI/s 60.0`) in 16:9 widescreen with RT64 and the Dear ImGui menu/status bar.*

| Frame Rate & Game Menu | Controls & Gamepad Dialog |
| :---: | :---: |
| ![Frame Rate and Game Settings GUI](../docs/images/pc_port_gui_framerate.png) | ![Controls and Gamepad Remapping GUI](../docs/images/pc_port_gui_controls.png) |

## Features

- **60 FPS Physics & Up to 120 FPS Variable Rendering**
  - Gameplay physics, player/vehicle controls, camera, AI, pathing, puppet animations, and HUD timing run natively at **60 FPS** (switchable live to retail **30 FPS** via `Game → Frame Rate` or `--physics-fps=30|60`).
  - RT64 frame interpolation renders smoothly up to **120 FPS** (`30`, `60`, `90`, `120` FPS presets via `Game → Frame Rate` or `--max-fps=N`, automatically capped to the monitor refresh rate).
  - Split per-object world transforms (`M_world`) and shared camera transforms (`V * P`) preserve exact SLERP interpolation and eliminate shadow flicker during camera motion.
- **True Native Widescreen & Ultrawide**
  - Live aspect-ratio modes under `Game → Aspect Ratio` (or `--widescreen`, `--aspect=4:3|expand|16:9`): `Original (4:3)`, `Widescreen (Expand)`, and `Widescreen (16:9)`.
  - Widened CPU sector/portal frustum culling prevents geometry pop-in at screen edges; anamorphic N64 VI modes (`400x448`, `448x448`, `512x448`) expand cleanly without distortion, with wide-wing billboard particles and properly anchored HUD elements.
- **8 MiB Expansion Pak Hi-Res by Default**
  - Boots in 8 MiB Expansion Pak mode automatically (toggle in `Game → 8 MiB RAM (next boot)` or pass `--ram=4` for 4 MiB retail mode).
- **Interactive Dear ImGui GUI & Live Settings**
  - Top menu bar (`Game`, `States`, `Help`) and toggleable bottom stats bar (`FPS`, `SIM`, `VI/s`, frame index, resolution, speed multiplier, renderer, input mode, audio).
  - Hotkeys: `F5` quick-save slot, `F7` quick-load slot, `Ctrl+S` / `Ctrl+L` save/load state file, `F8` toggle unlimited turbo, `F11` fullscreen, `P` pause, `ESC` exit.
  - Emulation speed presets (`1x`, `2x`, `4x`, `Unlimited`), live audio volume (`0–150%`) & mute, and automatic persistence to `ijim_pc.cfg`.
- **Keyboard + Gamepad Controls**
  - Simultaneous SDL3 gamepad + keyboard input with live rebinding under `Game → Controls / Gamepad...` for all N64 buttons, D-pad, and C-buttons (bindable to keyboard keys, gamepad buttons, triggers, or right analog stick).
- **Save States & EEPROM**
  - 10 save-state slots + arbitrary `.ck` file save/load (`States` menu) and persistent 4-Kbit EEPROM (`eeprom.bin`), stored in a dedicated `ijim_pc_port` user data folder separate from `recomp/`.
- **Native MusyX Audio HLE**
  - Stereo PCM synthesis played directly through SDL3 audio with smooth preroll buffering.

## Prerequisites

1. Build `../decomp/build/ijim_game.elf` first (`make -C decomp extract && make -C decomp -j3 verify`).
2. Host build packages (Debian/Ubuntu; already included in root `Dockerfile`):
   ```bash
   sudo apt-get install -y build-essential cmake ninja-build pkg-config python3 \
     libasound2-dev libdbus-1-dev libgtk-3-dev libvulkan-dev libx11-dev libxext-dev libxrandr-dev
   ```
   *(SDL3 3.2.10 is auto-fetched via CMake `FetchContent` if not installed on the system.)*
3. For RT64 builds (interactive, offline, or Windows), materialize and patch pinned upstream RT64 once:
   ```bash
   bash pc_port/tools/vendor_rt64.sh
   ```

## Build Configurations

### 1. Fast Headless Stub (No GPU, ~670× Realtime)

```bash
cmake -S pc_port -B pc_port/build_stub -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON
cmake --build pc_port/build_stub -j3 --target pc_port_boot

# 8 MiB Expansion Pak boot (default, 140 virtual seconds in ~0.21s wall):
./pc_port/build_stub/pc_port_boot \
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64" --seconds=140

# 4 MiB retail RAM boot:
./pc_port/build_stub/pc_port_boot \
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64" --ram=4 --seconds=140
```

*(Pass `-DPC_PORT_EMBED_ELF=OFF` to build without embedding `ijim_game.elf`, and supply `--elf=decomp/build/ijim_game.elf` at runtime.)*

### 2. RT64 Offline Headless Frame Capture

```bash
cmake -S pc_port -B pc_port/build_offline -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_RT64_OFFLINE=ON
cmake --build pc_port/build_offline -j3 --target pc_port_boot

mkdir -p pc_port/captures
./pc_port/build_offline/pc_port_boot \
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64" \
  --seconds=125 --shot=pc_port/captures/f
```

Expected checkpoints: `f_070.png` (title screen, `VI origin=0x0036f400 width=1024`, ~111k distinct colors) and `f_120.png` (in-game Canyonlands attract demo, `VI origin=0x0025e200 width=256`, ~62k distinct colors).

### 3. Interactive Windowed RT64 + SDL3 + Audio + ImGui (Linux)

```bash
cmake -S pc_port -B pc_port/build_interactive -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_interactive -j3 --target pc_port_boot

./pc_port/build_interactive/pc_port_boot \
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64" \
  --interactive --widescreen --physics-fps=60 --max-fps=120
```

### Runtime CLI Options

| Flag | Description |
|---|---|
| `--rom=<path>` | Path to big-endian retail `.z64` ROM (auto-detected if placed beside the executable) |
| `--interactive` | Launch windowed RT64 + SDL3 audio + Dear ImGui front-end |
| `--widescreen` / `--aspect=<mode>` | Aspect ratio mode: `4:3`, `expand` (`--widescreen`), or `16:9` |
| `--physics-fps=<30\|60>` | Gameplay simulation tick rate (default `60`) |
| `--max-fps=<30..120>` | Maximum RT64 render/interpolation frame rate (default `120`) |
| `--ram=<4\|8>` | Guest RDRAM size in MiB (default `8` — Expansion Pak Hi-Res) |
| `--config=<path>` | Custom `ijim_pc.cfg` settings path |
| `--seconds=<N>` / `--frames=<N>` | Virtual runtime cap (`--seconds=0` runs indefinitely in interactive mode) |
| `--realtime` | Pace simulation to 60 Hz wall clock without interactive window |
| `--save-state-at=<VI>:<path>` / `--load-state-at=<VI>:<path>` | Deterministic save/load state at a specific VI frame |
| `--shot=<prefix>` | Capture PNG frames at periodic intervals (offline RT64 builds) |
| `--elf=<path>` | Override embedded `ijim_game.elf` symbol table |
| `--verbose` | Enable detailed subsystem diagnostics on `stderr` |

### 4. Windows x86_64 Cross-Build from Linux (MinGW)

Requires `sudo apt-get install -y mingw-w64`. No separate Windows SDL3 SDK is
needed — CMake automatically fetches and static-links SDL3 3.2.10 for Win32
(or pass `-DSDL3_DIR=/path/to/sdl3-win/lib/cmake/SDL3` to reuse a prebuilt prefix):

```bash
cmake -S pc_port -B pc_port/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/pc_port/cmake/toolchain-mingw-pcport.cmake" \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_win -j3 --target pc_port_boot
# Output: pc_port/build_win/pc_port_boot.exe + build_win/third_party/rt64/{dxcompiler.dll,dxil.dll}
```

Stage `pc_port_boot.exe`, `dxcompiler.dll`, and `dxil.dll` alongside `Indiana Jones and the Infernal Machine (USA).z64` (or pass `--rom=<path>`). MinGW cross-builds default RT64 to Vulkan (`re-spirv`, avoiding DXC version coupling with `dxc-linux`; set `IJIM_RT64_API=d3d12` to opt into D3D12).

## Maintainer Note on `src/matched_compat/`

`tools/make_compat_copies.py` documents the historical generator anchors, but the 4 overlays remaining in `src/matched_compat/` (`dl_renderer.c`, `heap.c`, `pimgr.c`, `vimgr.c`) are hand-maintained. Never overwrite `src/matched_compat/` blindly; test changes with `--out /tmp/preview` and 3-way merge when `decomp/` sources change.
