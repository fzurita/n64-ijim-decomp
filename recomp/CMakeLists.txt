# ijim_v2 — Phase-1a build spine (isolated authentic-code substrate)
#
# Configure cleanly with:   cmake -S . -B build
# Build with ONE core only (co-residency with aresRuntimeProbeW1):
#                           cmake --build build -j1
#
# This phase produces a CONFIGURING skeleton + pure-logic selftests. It does NOT
# build or boot any guest/emulator binary. See docs/LAYERING.md for what is real
# vs stub, and docs/PHASE1B_ENTRY.md for what unlocks after R1 lands.
cmake_minimum_required(VERSION 3.16)
project(ijim_v2 LANGUAGES C)

# [o2DefaultHN337] OWNER DIRECTIVE 2026-11-26: "-O2 is the house default."
# Every lane/cert/comparator configure of THIS repo now gets -O2 -g on host C TUs
# WITHOUT any per-lane flag. Exact semantics (declared, minimal-footprint form):
#   * If CMAKE_C_FLAGS already carries an explicit -O token (any position after
#     start-of-string or a space), NOTHING is appended: explicit per-tree
#     overrides (A/B baselines with -DCMAKE_C_FLAGS=-O0, deep-o2 preset -O2,
#     experimental -O3/-Os) always win, and the rule is IDEMPOTENT across
#     reconfigures of the same tree (no "-O2 -g -O2 -g" creep).
#   * Otherwise " -O2 -g" is appended to the CMAKE_C_FLAGS CACHE entry, so
#     every generator and every build tree inherits it.
#   * CMAKE_BUILD_TYPE semantics are UNTOUCHED: this is a CMAKE_C_FLAGS default
#     append, NOT a new/forced build type. Debug still adds its own -g (harmless
#     duplicate); Release/RelWithDebInfo still win their own -O3/-O2 because
#     per-config flags land AFTER CMAKE_C_FLAGS on the compile line; an EMPTY
#     build type (the historical house shape: empty BUILD_TYPE + empty C_FLAGS
#     => gcc-default -O0) is exactly the case this block upgrades to -O2 -g.
#   * -g is kept for debuggability (owner: "-O2 -g fine"). NO NDEBUG is added:
#     assert() semantics stay identical to the old Debug/default builds.
#   * C++ TUs (optional RDP backend) were deliberately NOT touched by THIS block:
#     the byte-identity proof envelope for this flip is the C host corpus exactly
#     as banked by speedF/deep-o2 (docs/speedF_status.md: XNORM byte-equal
#     o0==o2 at 4M and 48M horizons); widening to CXX was a separate decision.
#     That separate decision LANDED as [cxxWidenPM353] directly below the
#     enable_language(CXX) site: the C++ widening carries its OWN pixel-leg
#     byte-identity proof envelope (capture-audit + dense-oracle CONTENT-EQUAL
#     class, docs/cxxWidenPM353_impl_2026-11-26.md) and never rides the C-side
#     envelope.
#   * The generated corpus source-property -O2 lines (src/app/CMakeLists.txt
#     set_source_files_properties) are LEFT IN PLACE: redundant-but-harmless
#     under the new default, and they keep the corpus flavor pinned even if a
#     future default changes.
# Behavior-neutrality: optimization flags change host codegen ONLY; guest-visible
# world literals (XNORM/ticks/counters) are proven byte-identical per
# docs/o2DefaultHN337_impl_2026-11-26.md. This lane ships NO pin-movers.
if(CMAKE_C_FLAGS MATCHES "(^| )-O")
    message(STATUS "[o2DefaultHN337] CMAKE_C_FLAGS already carries an -O token ('${CMAKE_C_FLAGS}'); house default NOT appended (explicit override / persisted default honored)")
else()
    # CACHE FORCE (NOT string(APPEND)): string(APPEND CMAKE_C_FLAGS ...) mutates the
    # in-session variable only and leaves CMakeCache.txt EMPTY (verified empirically
    # on this box, cmake 3.31.6) -- generated rules carried -O2 but the cache lied.
    # The FORCE form persists the default so `grep CMAKE_C_FLAGS CMakeCache.txt`
    # audits truthfully, and the regex above keeps reconfigures creep-free.
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -g" CACHE STRING
        "Host C TU flags (house default -O2 -g appended by o2DefaultHN337 owner directive)" FORCE)
    message(STATUS "[o2DefaultHN337] house default applied: CMAKE_C_FLAGS := '${CMAKE_C_FLAGS}'")
endif()

# [rl21] Early CXX enablement for the RDP renderer backend: late
# enable_language() inside a deep subdirectory leaves THIS box's cmake 3.31.6
# without CXX rule variables when a later directory (src/app) carries C++
# sources ("Missing variable: CMAKE_CXX_COMPILE_OBJECT" at --generate).
# Mirrors src/l2_substrate/rdp_backend/CMakeLists.txt detection exactly.
# [cs37] R2: default flipped ON->OFF. The real renderer pulls C++/Vulkan/
# paraLLEl-RDP sources into every ordinary build by accident otherwise; the
# honest default is the named-refusal STUB. Opt in explicitly with
# -DIJIM_ENABLE_RDP_BACKEND=ON (requires third_party/prdp_src materialized +
# Vulkan SDK; lane evidence legs are built that way).
option(IJIM_ENABLE_RDP_BACKEND "Link real paraLLEl-RDP into ijim_v2_exec" OFF)
# [sp140] scanoutProvS140: SCANOUT-ORIGIN / FALSE-NULL ELIMINATION witnesses.
# Adds (a) MEASURED device-writer byte-span reconciliation against the sampled
# framebuffer window (bytes actually written INTO the window we are about to
# publish), (b) a named refusal token whenever that window was never written
# (so a blank PNG can never masquerade as an absence measurement), and (c)
# honest per-candidate captures over every DISTINCT guest-committed VI origin
# instead of only the harness-time panel-current one. Default OFF compiles
# EVERY added statement out (pure #if defined() gating in rdp_be_impl.cpp +
# main.c): flag-off objects are byte-identical and default boots unchanged.
# See docs/scanoutProvS140_impl_2026-11-23.md. ZERO new getenv knobs.
option(IJIM_SP140_SCANOUTPROV "[sp140] scanout-origin/false-null elimination witnesses" OFF)
# [vi146] viTiedScanoutS146: guest-VI-tied frame emission (one capture attempt per
# ORIGIN-COMMIT EVENT among committed VI latches, temporal order, verbatim words,
# scheduled-clock tick stamp per capture) replacing the harness-time single pick's
# monopoly on selection under this flag. Composes ON TOP of IJIM_SP140_SCANOUTPROV
# (rides its measured-writer probe + candidacy ledger instead of cloning them);
# hard error if enabled alone. Default OFF compiles EVERY added statement out
# (#if defined() gating in rdp_be_impl.cpp + main.c; byte-inert default proven in
# docs/viSyncS146_impl_2026-11-23.md). ZERO new getenv knobs.
option(IJIM_VI146_TIEDSCANOUT "[vi146] guest-VI-tied scanout emission + latch tick stamps" OFF)
if(IJIM_VI146_TIEDSCANOUT AND NOT IJIM_SP140_SCANOUTPROV)
    message(FATAL_ERROR
        "[vi146] IJIM_VI146_TIEDSCANOUT requires IJIM_SP140_SCANOUTPROV=ON "
        "(measured-writer probe + candidacy ledger compose; enable both or neither)")
endif()
# [rh148] ringHoldS148: witness-RETENTION integrity at depth. The L2 VI-latch
# witness store is dense-ring(4096)+wrap-spool(256); on any boot deeper than
# ~4.09M ticks its evicted middle makes whole-boot origin-commit enumeration
# incomplete for EVERY consumer that walks it ([of92] seam pick, [sp140]
# candidate enum, [vi146] tied walk) — measured: 61 true guest swaps vs <=8
# enumerable events at 48,036,365 ticks (docs/ringHoldS148_impl_*.md). This
# option adds UNCAPPED producer-side commit-event tallies (L2 vi.c, pure and
# eviction-proof) + a RETENTION-CENSUS / RETENTION_LOST disclosure family that
# names the gap in every coverage-bearing leg, and stamps each backend
# CAPTURE_CLASS/FALSE_NULL_ELIMINATION row with its selection-store basis so
# downstream tools can REFUSE whole-boot absence claims instead of trusting a
# saturated store. Composes standalone AND with SP140/VI146. Default OFF
# compiles EVERY added statement out (#ifdef gating in l2_substrate/vi.{c,h} +
# src/app/main.c + rdp_backend/{ijim_rdp_be.h,rdp_be_impl.cpp,rdp_be_stub.c};
# flag-off objects byte-identical to base tip — proof in the lane doc).
# ZERO new getenv knobs.
option(IJIM_RHS148_RETENTION "[ringHoldS148] uncapped retention tallies + RETENTION_LOST disclosures on deep-leg coverage emissions" OFF)
set(IJIM_RDP_PRDP_SRC "${CMAKE_SOURCE_DIR}/third_party/prdp_src" CACHE PATH
    "Materialized pinned parallel-rdp@1cecd04 + Granite@cf71dee tree")
option(IJIM_PLAY566_SDL "Compile the PLAY566 interactive SDL3+ImGui front-end into ijim_v2_exec" OFF)
set(IJIM_IMGUI_DIR "" CACHE PATH
    "Path to Dear ImGui source tree (auto-detects third_party/imgui; run recomp/scripts/setup_imgui.sh)")
set(IJIM_PLAY566_SDL_INC_EXTRA "" CACHE STRING
    "extra include roots for a relocated SDL3 dev prefix (PLAY566 only)")
set(IJIM_PLAY566_SDL_LIB "" CACHE FILEPATH
    "explicit libSDL3 (.so/.a) to link instead of find_package(SDL3) (PLAY566 only)")
set(IJIM_PLAY566_SDL_INC "" CACHE STRING
    "explicit SDL3 include root for direct-link mode")

set(IJIM_ROOT_NEED_CXX OFF)
set(IJIM_ROOT_HAVE_VULKAN OFF)
if(IJIM_ENABLE_RDP_BACKEND
   AND EXISTS "${IJIM_RDP_PRDP_SRC}/parallel-rdp/CMakeLists.txt"
   AND EXISTS "${IJIM_RDP_PRDP_SRC}/Granite/CMakeLists.txt")
    find_package(Vulkan QUIET)
    if(Vulkan_FOUND)
        set(IJIM_ROOT_NEED_CXX ON)
        set(IJIM_ROOT_HAVE_VULKAN ON)
    endif()
endif()
if(IJIM_PLAY566_SDL)
    set(IJIM_ROOT_NEED_CXX ON)
    if(NOT IJIM_ROOT_HAVE_VULKAN)
        find_package(Vulkan QUIET)
        if(Vulkan_FOUND)
            set(IJIM_ROOT_HAVE_VULKAN ON)
        endif()
    endif()
endif()
if(IJIM_ROOT_NEED_CXX)
    enable_language(CXX)
    set(CMAKE_CXX_STANDARD 14)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    if(CMAKE_CXX_FLAGS MATCHES "(^| )-O")
        message(STATUS "[cxxWidenPM353] CMAKE_CXX_FLAGS already carries an -O token ('${CMAKE_CXX_FLAGS}'); CXX house default NOT appended (explicit override / persisted default honored)")
    else()
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -g" CACHE STRING
            "Host C++ TU flags (house default -O2 -g appended by cxxWidenPM353; mirrors o2DefaultHN337 C-side pattern)" FORCE)
        message(STATUS "[cxxWidenPM353] CXX house default applied: CMAKE_CXX_FLAGS := '${CMAKE_CXX_FLAGS}'")
    endif()
endif()

if(IJIM_PLAY566_SDL)
    if(NOT IJIM_IMGUI_DIR)
        if(EXISTS "${CMAKE_SOURCE_DIR}/third_party/imgui/imgui.h")
            set(_ijim_imgui_root "${CMAKE_SOURCE_DIR}/third_party/imgui")
        else()
            message(FATAL_ERROR "[play566-imgui] Dear ImGui not found; run bash recomp/scripts/setup_imgui.sh or set -DIJIM_IMGUI_DIR=<path>")
        endif()
    else()
        set(_ijim_imgui_root "${IJIM_IMGUI_DIR}")
    endif()
    if(NOT EXISTS "${_ijim_imgui_root}/imgui.h"
       OR NOT EXISTS "${_ijim_imgui_root}/backends/imgui_impl_sdl3.cpp"
       OR NOT EXISTS "${_ijim_imgui_root}/backends/imgui_impl_sdlrenderer3.cpp")
        message(FATAL_ERROR "[play566-imgui] Invalid Dear ImGui tree at ${_ijim_imgui_root} (need imgui.h + SDL3 backends)")
    endif()
    if(IJIM_PLAY566_SDL_LIB)
        if(NOT EXISTS "${IJIM_PLAY566_SDL_LIB}")
            message(FATAL_ERROR "[play566] IJIM_PLAY566_SDL_LIB not found: ${IJIM_PLAY566_SDL_LIB}")
        endif()
        set(IJIM_SDL3_LINK_TARGET "${IJIM_PLAY566_SDL_LIB}")
    else()
        find_package(SDL3 REQUIRED)
        if(TARGET SDL3::SDL3)
            set(IJIM_SDL3_LINK_TARGET SDL3::SDL3)
        elseif(TARGET SDL3::SDL3-shared)
            set(IJIM_SDL3_LINK_TARGET SDL3::SDL3-shared)
        elseif(TARGET SDL3::SDL3-static)
            set(IJIM_SDL3_LINK_TARGET SDL3::SDL3-static)
        else()
            message(FATAL_ERROR "[play566] find_package(SDL3) succeeded but no SDL3 target exported")
        endif()
    endif()
    set(_ijim_imgui_srcs
        "${_ijim_imgui_root}/imgui.cpp"
        "${_ijim_imgui_root}/imgui_draw.cpp"
        "${_ijim_imgui_root}/imgui_tables.cpp"
        "${_ijim_imgui_root}/imgui_widgets.cpp"
        "${_ijim_imgui_root}/backends/imgui_impl_sdl3.cpp"
        "${_ijim_imgui_root}/backends/imgui_impl_sdlrenderer3.cpp"
        "${CMAKE_SOURCE_DIR}/front_end/play566_imgui.cpp"
    )
    if(IJIM_ROOT_HAVE_VULKAN AND EXISTS "${_ijim_imgui_root}/backends/imgui_impl_vulkan.cpp")
        list(APPEND _ijim_imgui_srcs "${_ijim_imgui_root}/backends/imgui_impl_vulkan.cpp")
    endif()
    add_library(ijim_play_imgui STATIC ${_ijim_imgui_srcs})
    target_include_directories(ijim_play_imgui PUBLIC
        "${CMAKE_SOURCE_DIR}/front_end"
        "${CMAKE_SOURCE_DIR}/src"
        "${CMAKE_SOURCE_DIR}/src/l2_substrate/rdp_backend"
        "${_ijim_imgui_root}"
        "${_ijim_imgui_root}/backends"
    )
    if(IJIM_PLAY566_SDL_INC)
        target_include_directories(ijim_play_imgui PUBLIC "${IJIM_PLAY566_SDL_INC}")
    endif()
    if(IJIM_PLAY566_SDL_INC_EXTRA)
        target_include_directories(ijim_play_imgui PUBLIC "${IJIM_PLAY566_SDL_INC_EXTRA}")
    endif()
    target_link_libraries(ijim_play_imgui PUBLIC ${IJIM_SDL3_LINK_TARGET})
    if(IJIM_ROOT_HAVE_VULKAN AND EXISTS "${_ijim_imgui_root}/backends/imgui_impl_vulkan.cpp")
        # Granite statically links libgranite-volk which defines vk* symbols in .bss;
        # IMGUI_IMPL_VULKAN_NO_PROTOTYPES routes every Vulkan call through
        # ImGui_ImplVulkan_LoadFunctions() + SDL_Vulkan_GetVkGetInstanceProcAddr().
        target_compile_definitions(ijim_play_imgui PUBLIC
            IJIM_IMGUI_HAVE_VULKAN=1
            IMGUI_IMPL_VULKAN_NO_PROTOTYPES=1)
        target_include_directories(ijim_play_imgui PUBLIC ${Vulkan_INCLUDE_DIRS})
    endif()
    if(WIN32)
        target_compile_definitions(ijim_play_imgui PRIVATE IJIM_WINPORT_THIRD_PARTY_TU=1)
    endif()
    target_compile_options(ijim_play_imgui PRIVATE -Wno-unused-parameter -Wno-missing-field-initializers)
    message(STATUS "[play566-imgui] SDL3=${IJIM_SDL3_LINK_TARGET} ImGui=${_ijim_imgui_root} Vulkan=${IJIM_ROOT_HAVE_VULKAN}")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Hard-rule compile guards (defense-in-depth for the doctrine):
#  - implicit function declarations truncate 64-bit pointers -> error, not warn
#  - keep the substrate warning-clean so the gate harness output stays readable
# [rl21] genex-scoped: -Werror=implicit... is meaningless to C++ TUs (cc1plus
# warns); byte-identical effect for every pre-existing all-C target.
add_compile_options(-Wall -Wextra $<$<COMPILE_LANGUAGE:C>:-Werror=implicit-function-declaration>)

# No external/network dependencies are permitted in Phase 1a. The only libraries
# linked are the C standard library and our own static substrate.
add_subdirectory(src)

include(CTest)

# --- L2 DEVICE WINDOW (lane v2DevWindowW2): cited MMIO register latch model
# with named refusals. Appended here (not in src/CMakeLists.txt) to keep this
# lane's write-set bounded; target-name linking resolves across directories.
add_subdirectory(src/dev_window)

# --- BOOT FIRMWARE POSSESSION layer (lane pifBootRomAdoptW1): host-side
# loader/integrity code for the vendor PIF boot ROM images that live OUTSIDE
# VCS (manifest path via cache variable IJIM_PIF_FW_MANIFEST; see
# docs/FIRMWARE_PROVENANCE.md). Appended here to keep this lane's write-set
# bounded.
add_subdirectory(src/firmware)

# --- L2 OS_SCHED (lane v2ThreadSpawnW1): minimum cooperative scheduler
# hosting the ADOPTED thread-spawn bodies (campaign pending_v2_adoption).
# Appended here to keep this lane's write-set bounded.
add_subdirectory(src/os_sched)

# --- L2 OS_VI SAMPLER (lane viSamplerEmitW1): the first substrate-side
# EMITTER for the campaign readiness layer (indiana_jones/scripts/
# statediffready_lane/, consumed READ-ONLY; zero vendored sources). Turns
# delivered production VI refreshes into sdr_schema.json vi_sample records
# and validates them locally. Appended here to keep this lane's write-set
# bounded; target-name linking resolves across directories.
add_subdirectory(src/os_vi)

# --- RSP EMBEDDED EXECUTOR (lane rspVecFinishW1): hand-written embedded RSP
# execution layer + independent-oracle vector suites. Appended here to keep
# this lane's write-set bounded; the lane Makefile (src/rsp_exec/Makefile)
# remains the authoritative runner (determinism twins + plant battery).
add_subdirectory(src/rsp_exec)

# --- OS GREEN CONTINUATIONS (lane schedRedispS3): identity-keyed frozen-host
# continuations at ROM-authored dispatch ERET boundaries. Appended here per the
# established lane pattern (write-set bounds). [srd]
add_subdirectory(src/os_green)

# --- L2 RDP RENDERER BACKEND (lane rdpLinkS21 [rl21]): REAL paraLLEl-RDP
# (@1cecd04, pinned sources materialized out-of-band per
# third_party/prdp_patches/README.md) behind the rdp_intf seam; named-refusal
# stub when detection fails. Added BEFORE src/app so the exec target can see
# it. Appended here to keep this lane's write-set bounded.
add_subdirectory(src/l2_substrate/rdp_backend)

# --- [winGpuBackendWGB583] WINDOWS REAL-BACKEND SHADER-ROOT OVERRIDE ---------
# parallel-rdp bakes its compute-program root into the binary as
#   PARALLEL_RDP_SHADER_DIR="<absolute path of prdp_src/parallel-rdp/shaders>"
# (third_party/prdp_src/parallel-rdp/CMakeLists.txt last line, consumed at
# rdp_renderer.cpp:78 as the root of the "rdp://" Filesystem backend). On a
# Linux-hosted mingw CROSS build that baked string is a POSIX path which cannot
# exist on the Windows host, so every RDP pipeline compile would fail at frame
# time ("Failed to open file ..."). Rather than patching the pinned tree's path
# semantics, we append a second PUBLIC definition to the imported target from
# OUR side, purely additively and inert unless someone passes
#   -DIJIM_PRDP_SHADER_DIR_WINDOWS=<path visible to the Windows host>
# (we use the relative "shaders", resolved against the leg cwd, which the host
# runner sets to the stage directory holding a copy of the shader tree). GCC
# takes the LAST -D of a duplicated macro name (receipt: duplicate -D probe in
# docs/winGpuBackendWGB583_impl_2026-11-29.md §L4), and appending through
# target_compile_definitions adds AFTER upstream's own entry in the same
# property, so ours wins; the resulting binary is verified by reading the baked
# string back out of the object rather than trusting ordering reasoning.
# Linux builds: doubly inert (WIN32 false AND the variable defaults empty).
if(WIN32 AND NOT "${IJIM_PRDP_SHADER_DIR_WINDOWS}" STREQUAL "")
    if(TARGET parallel-rdp)
        target_compile_definitions(parallel-rdp PUBLIC
            PARALLEL_RDP_SHADER_DIR="${IJIM_PRDP_SHADER_DIR_WINDOWS}")
        message(STATUS "[wgb583] PARALLEL_RDP_SHADER_DIR overridden for the Windows host: '${IJIM_PRDP_SHADER_DIR_WINDOWS}' (leg cwd must contain it)")
    endif()
endif()

# Same winport-marker law extended to OUR OWN adapter TUs, which is where leg
# wgb_real3 stopped: src/l2_substrate/rdp_backend/rdp_be_impl.cpp includes
# Granite's C++ headers (device.hpp/wsi.hpp -> util/object_pool.hpp,
# intrusive_hash_map.hpp, arena_allocator.hpp, temporary_hashmap.hpp,
# vulkan/memory_allocator.hpp), all of which declare member functions named
# free() and call std::free(). With winport's macro surface active those 24
# errors fire inside the fenced adapter file, which this lane may not edit — so
# the marker is applied from HERE instead, purely additively, WIN32-only, and
# scoped PRIVATE to that one target (the two selftest executables keep the full
# shim surface because they legitimately use aligned_alloc/free pairs).
# [winRealArmWRA596] IJIM_WGB583_SPIKE_POSIX_MEMALIGN RETIRED (2026-11-30).
# The spike allocator is deleted from winport/winport.h; the paired _WIN32
# allocator now lives in the adapter itself (rdp_be_impl.cpp hunk D:
# rd_alloc_aligned/_aligned_malloc under _WIN32, posix_memalign/std::free
# under POSIX). The option is kept DECLARED so an old script still gets a
# clear, loud refusal instead of a confusing "unknown option" or, worse, a
# silently-ignored flag that looks like it did something.
option(IJIM_WGB583_SPIKE_POSIX_MEMALIGN
       "[RETIRED by winRealArmWRA596 — must stay OFF] old WGB583 spike allocator; replaced by the paired _WIN32 allocator in rdp_be_impl.cpp hunk D" OFF)
if(WIN32 AND TARGET ijim_rdp_backend)
    target_compile_definitions(ijim_rdp_backend PRIVATE IJIM_WINPORT_THIRD_PARTY_TU=1)
    message(STATUS "[wgb583] ijim_rdp_backend TUs marked IJIM_WINPORT_THIRD_PARTY_TU (Granite C++ headers vs winport macros)")
    if(IJIM_WGB583_SPIKE_POSIX_MEMALIGN)
        message(FATAL_ERROR "[wra596] IJIM_WGB583_SPIKE_POSIX_MEMALIGN=ON is RETIRED: the spike's teardown was wrong by construction and the real paired allocator landed in rdp_be_impl.cpp hunk D. Drop the flag.")
    endif()
endif()

# --- FULL-ROM EXEC APP: whole-corpus lib + ijim_v2_exec executable.
# gen/recomp/ijim_game.c is generated from the user's retail ROM + decomp ELF
# (never committed to git). If absent, all host runtime libraries still build
# cleanly so CI and substrate development work without a ROM.
if(EXISTS "${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c")
    add_subdirectory(src/app)
else()
    message(STATUS "[recomp] gen/recomp/ijim_game.c not yet generated — building runtime libraries only.")
    message(STATUS "[recomp] To generate the game corpus from your retail ROM, run:")
    message(STATUS "[recomp]   bash recomp/scripts/build_n64recomp.sh && bash recomp/scripts/exec_lane/regen_all.sh --rom /path/to/ijim.z64 --promote")
endif()

# --- RSP UCODE EXECUTION CONTRACT SCAFFOLDING (lane rspInterpS70 [ri70]):
# compile-only pure-function lib (cop0 mirror + named TRAP tokens + pinned-
# ROM dispatch extractors). Linked ONLY by tests/rsp_ucode. Appended here per
# the established lane pattern (write-set bounds). [ri70]
add_subdirectory(src/rsp_ucode)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
