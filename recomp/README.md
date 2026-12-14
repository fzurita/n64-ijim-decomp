# `recomp/` — Static Recompilation Port (N64Recomp + paraLLEl-RDP)

A native PC port built by **statically recompiling the retail MIPS instructions
to C** via a patched fork of `N64Recomp` + deterministic post-pass transforms,
running on a custom C substrate (CPU/RSP executor, PI/VI/SI devices, green
threads, checkpointing), rendered by **paraLLEl-RDP** + Granite, with an
interactive **SDL3 + Dear ImGui** front-end.

To keep this repository clean, compact, and free of copyrighted retail code,
`gen/recomp/ijim_game.c` (~110 MiB) is **not committed** — it is generated
deterministically at build time from your retail `.z64` and `../decomp/build/ijim_game.elf`.

## Prerequisites (Debian/Ubuntu)

```bash
sudo apt-get install -y build-essential cmake ninja-build git python3 \
  libvulkan-dev libsdl3-dev libx11-dev libxext-dev libasound2-dev pkg-config
```

## Step-by-Step Build

### 1. Build the Patched `N64Recomp` Binary

Clones upstream `N64Recomp/N64Recomp` at `598ce208` and applies the unified IJIM patch (`patches/n64recomp/ijim_n64recomp_598ce208.patch`):

```bash
bash recomp/scripts/build_n64recomp.sh 3
```

### 2. Generate `recomp/gen/recomp/` from Your Retail ROM + `decomp` ELF

Ensure `../decomp/build/ijim_game.elf` is built (`make -C decomp verify`), then run:

```bash
bash recomp/scripts/exec_lane/regen_all.sh \
  --rom "/path/to/Indiana Jones and the Infernal Machine (USA).z64" \
  --skip-rombuild --promote
```

> **Note:** Expect ~12 minutes (single-threaded Python post-passes across 991k MIPS instruction lines) and ~230 MiB of temporary disk space (`recomp/build/regen_out/` + `recomp/gen/recomp/`).

This runs `N64Recomp` + all numbered post-passes (`scripts/exec_lane/` and `scripts/passes/`) and installs the generated corpus (`ijim_game.c`, `funcs.h`, `registry_table.c`, `resume_cell_cover_ll520.c`, `symbols.csv`, `MANIFEST.json`) into `recomp/gen/recomp/`.

### 3. Materialize Optional Renderer & UI Dependencies

```bash
# Pinned paraLLEl-RDP (1cecd042) + Granite (cf71dee7) + patches 0001..0009:
bash recomp/third_party/prdp_patches/prepare_pinned_sources.sh

# Pinned Dear ImGui (docking @ 5635ee04):
bash recomp/scripts/setup_imgui.sh
```

### 4. Configure, Build, and Run Host Unit Tests

```bash
# Full interactive build (paraLLEl-RDP + SDL3 + Dear ImGui):
cmake -S recomp -B recomp/build -G Ninja \
  -DIJIM_ENABLE_RDP_BACKEND=ON -DIJIM_PLAY566_SDL=ON
cmake --build recomp/build -j3
ctest --test-dir recomp/build --output-on-failure
```

*(Even without generating `gen/recomp/ijim_game.c`, running `cmake -S recomp -B recomp/build -G Ninja && cmake --build recomp/build -j3 && ctest --test-dir recomp/build` compiles all host runtime libraries and executes all 10 pure-substrate unit tests.)*

## Running `ijim_v2_exec`

```bash
ROM="/path/to/Indiana Jones and the Infernal Machine (USA).z64"
ELF="decomp/build/ijim_game.elf"

# Quick headless substrate boot smoke (stops cleanly at 2M simulated ticks, rc=50):
./recomp/build/src/app/ijim_v2_exec "$ROM" "$ELF" --max-ticks=2000000

# Interactive Vulkan WSI window (requires IJIM_ENABLE_RDP_BACKEND=ON):
./recomp/build/src/app/ijim_v2_exec "$ROM" "$ELF" --rdp-smoke=wsi

# Offline PNG frame capture (requires IJIM_ENABLE_RDP_BACKEND=ON):
./recomp/build/src/app/ijim_v2_exec "$ROM" "$ELF" --rdp-smoke=png --rdp-capture --max-ticks=50000000
```

## Layout

| Path | Description |
|---|---|
| `src/exec_core/` | Recompiled instruction runtime contract (`ijim_recomp_contract.h`), function map, trampolines/resume |
| `src/l2_substrate/` | Memory, TLB, PI/VI/SI/AI devices, and paraLLEl-RDP backend adapter (`rdp_backend/`) |
| `src/os_green/`, `src/os_sched/`, `src/os_vi/` | Preemptive green-thread fiber scheduler and VI timing |
| `src/rsp_exec/`, `src/rsp_ucode/` | RSP execution engine and microcode scaffolding |
| `src/app/` | Main driver (`main.c`), checkpoints (`ijim_ckpt.c`), synthetic pad triggers |
| `front_end/` | Interactive SDL3 + Dear ImGui menu, input bindings, save states |
| `gen/recomp/` | Static emit configs (`config_used.toml`, `intra_alias.toml`) + forwarding headers; generated `.c` files land here (gitignored) |
| `patches/n64recomp/` | Unified patch over upstream `N64Recomp@598ce208` |
| `third_party/prdp_patches/` | Patches `0001`–`0009` over upstream `parallel-rdp@1cecd042` + `Granite@cf71dee7` |
| `scripts/` | `build_n64recomp.sh`, `setup_imgui.sh`, `exec_lane/` & `passes/` regeneration pipeline |
| `tests/` | Self-contained host substrate unit tests (no retail ROM required) |
