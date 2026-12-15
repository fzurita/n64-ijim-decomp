# `pc_port/` — Native Source-Level PC Port (Matched C + HLE + RT64)

A native 64-bit PC port that compiles the **252 unified retail C translation
units from `../decomp/src/matching/` directly to x86_64 host code**, using:

- **Sparse 32-bit guest VA mirror** (`src/pc_guestmem.c`): maps a physical-indexed memfd into KUSEG (`0x40000000`), KSEG0 (`0x80000000`), and KSEG1 (`0xA0000000`) so N64 virtual addresses and `F5_PTR` guest dereferences work natively on LP64 without touching game logic.
- **37 minimal compatibility overlays** (`src/matched_compat/`): small targeted host fixes (`[pc_port LP64/LE/ABI]` tagged) overlaid cleanly at CMake configure time while leaving `../decomp/` 100% byte-exact.
- **HLE OS, fiber threads, audio, COG VM, and ASM rewrites** (`src/hle/`): host-native replacements for retail hand-written MIPS assembly routines and `libultra` OS threads (`PC_PORT_HLE_THREADS=ON`).
- **RT64 renderer + Factor 5 Naboo GBI HLE** (`patches/rt64_*.patch` + `src/gfx/pc_gfx_rt64.cpp`): pinned upstream RT64 (`d9817c68`) patched with SDL3 windowing, offline headless capture, full Factor 5 Naboo 3D/2D microcode HLE, fast `renderToRAM`, MinGW cross-build support, and Dear ImGui chrome.
- **Embedded ELF metadata** (`tools/gen_embedded_elf.py`): embeds section ranges and function-pointer metadata from `../decomp/build/ijim_game.elf` at build time so runtime only needs the retail `.z64`.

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

# 4 MiB retail boot (140 virtual seconds in ~0.21s wall):
./pc_port/build_stub/pc_port_boot \
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64" --seconds=140

# 8 MiB Expansion Pak boot:
PC_BOOT_MEMSIZE=0x800000 ./pc_port/build_stub/pc_port_boot \
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64" --seconds=140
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
  --rom="/path/to/Indiana Jones and the Infernal Machine (USA).z64"
```

### 4. Windows x86_64 Cross-Build from Linux (MinGW)

Requires `sudo apt-get install -y mingw-w64`. No separate Windows SDL3 SDK is
needed — CMake automatically fetches and static-links SDL3 3.2.10 for Win32
(or pass `-DSDL3_DIR=/path/to/sdl3-win/lib/cmake/SDL3` to reuse a prebuilt prefix):

```bash
cmake -S pc_port -B pc_port/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE=pc_port/cmake/toolchain-mingw-pcport.cmake \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_win -j3 --target pc_port_boot
# Output: pc_port/build_win/pc_port_boot.exe + build_win/third_party/rt64/{dxcompiler.dll,dxil.dll}
```

Stage `pc_port_boot.exe`, `dxcompiler.dll`, and `dxil.dll` alongside `Indiana Jones and the Infernal Machine (USA).z64` (or pass `--rom=<path>`). MinGW cross-builds default RT64 to Vulkan (`re-spirv`, avoiding DXC version coupling with `dxc-linux`; set `IJIM_RT64_API=d3d12` to opt into D3D12).

## Maintainer Note on `src/matched_compat/`

`tools/make_compat_copies.py` documents the historical generator anchors, but the 37 overlays in `src/matched_compat/` also include hand-maintained LP64/LE/ABI fixes. Never overwrite `src/matched_compat/` blindly; test changes with `--out /tmp/preview` and 3-way merge when `decomp/` sources change.
