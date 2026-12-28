# Third-Party Notices & Attributions

This repository does **not** contain any retail Nintendo 64 ROM images,
compressed/uncompressed game assets, CIC-NUS-6102 IPL3 binaries, raw retail
data tables, or proprietary SDK binaries. Users must supply their own legally
obtained retail copy of *Indiana Jones and the Infernal Machine* (USA, N64).

External tools, upstream dependencies, and patches referenced or downloaded by
the build scripts retain their respective licenses:

| Component | Upstream / Provenance | License | How Used |
|---|---|---|---|
| **GCC 2.95.1** & `gcc-2.95.1-w32.patch` | FSF GNU Compiler Collection (`ftp.gnu.org/gnu/gcc/gcc-2.95.1/`) | GPL-2.0 | Downloaded and built from source with a pure 7-file host-porting patch (in `tools/compiler_patches/`) so modern Linux x86_64 matches 32-bit Win32 GCC 2.95.1 output. |
| **KMC GCC 2.7.2** | `decompals/mips-gcc-2.7.2` | GPL-2.0 | Downloaded by `setup_toolchain.sh` / `Dockerfile` for compiling `zlib`/`gsm` translation units. |
| **IDO 5.3 Static Recomp** | `Emill/ido-static-recomp` / `decompals/ido-static-recomp` | Upstream release license | Downloaded by `setup_toolchain.sh` / `Dockerfile` for compiling Nintendo `libultra` translation units. |
| **GNU Binutils (MIPS)** | Debian `binutils-mips-linux-gnu` | GPL-3.0 | Standard system MIPS assembler, linker, and objcopy. |
| **m2c** & `ijim_patches.patch` | `matt-kempster/m2c` | MIT | Optional MIPS-to-C decompiler enhancements provided as a patch in `tools/m2c/`. |
| **rabbitizer** | `Decompollaborate/rabbitizer` | MIT | Python MIPS disassembler used by optional `make disasm` and matching tools. |
| **RT64** | `rt64/rt64` (`d9817c68`) / `fzurita/rt64` (`f5-pc-port`) | MIT (with third-party contribs) | Unified Factor 5 PC-port fork fetched at a pinned SHA by `pc_port/tools/vendor_rt64.sh` for the source-level PC port renderer. |
| **SDL3** | `libsdl-org/SDL` (`release-3.2.10`) | zlib License | Windowing, input, and audio for `pc_port` and `recomp`. |
| **Dear ImGui** | `ocornut/imgui` (`docking`) | MIT | Front-end UI overlay for `pc_port` and `recomp`. |
| **N64Recomp** & `recomp/patches/n64recomp/` | `N64Recomp/N64Recomp` (`598ce208`) | MIT | Cloned and patched by `recomp/scripts/build_n64recomp.sh` to generate the static recompilation corpus from the user's ROM + built ELF. |
| **paraLLEl-RDP & Granite** & `recomp/patches/prdp/` | `Themaister/parallel-rdp` (`1cecd042`), `Themaister/Granite` (`cf71dee7`) | MIT | Cloned and patched by `recomp/scripts/prepare_prdp.sh` for the static recompilation RDP backend. |
| **zlib** (decompiled retail copy) | Jean-loup Gailly & Mark Adler | zlib License | Matched retail C in `decomp/src/matching/zlib/`. |
| **IJG libjpeg** (decompiled retail copy) | Independent JPEG Group | IJG License | Matched retail C in `decomp/src/matching/libjpeg/`. |
| **Jones3D / Sith canonical naming reference** | `infernal-machine-decomp-public` | Public reference | Used solely for canonical engine/enum identifier naming cross-checks (no code copied). |
