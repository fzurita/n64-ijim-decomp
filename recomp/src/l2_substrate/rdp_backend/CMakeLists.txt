# ijim_v2 — L2 RDP RENDERER BACKEND (lane rdpLinkS21 [rl21]).
#
# REAL paraLLEl-RDP (@1cecd04) + Granite (@cf71dee) linked behind the
# rdp_intf seam. Pinned sources live OUTSIDE VCS under third_party/prdp_src/
# (materialize with third_party/prdp_patches/prepare_pinned_sources.sh); this
# glue adds ONLY the two subtrees our adapter links (upstream's top-level
# CMakeLists additionally requires the angrylion comparator submodule, which we
# never reference).
#
# CONFIGURE LAW: if the pinned tree or a Vulkan SDK is missing, the lane prints
# one loud WARNING and builds the named-refusal STUB instead — every consumer
# keeps compiling; armed calls then return IJIM_RDP_BE_E_DISARMED. Default
# runtime behavior is inert either way (arm happens only via explicit argv).

# NOTE: option(IJIM_ENABLE_RDP_BACKEND) + cache path IJIM_RDP_PRDP_SRC + early
# guarded enable_language(CXX) live in the ROOT CMakeLists (rule-variable
# ordering bug workaround for this box's cmake 3.31.6). Same detection here:
set(IJIM_RDP_BE_REAL OFF)
if(IJIM_ENABLE_RDP_BACKEND)
    if(NOT EXISTS "${IJIM_RDP_PRDP_SRC}/parallel-rdp/CMakeLists.txt")
        message(WARNING "[rl21] RDP backend DISABLED (named refusal): pinned tree missing at ${IJIM_RDP_PRDP_SRC} - run third_party/prdp_patches/prepare_pinned_sources.sh")
    elseif(NOT EXISTS "${IJIM_RDP_PRDP_SRC}/Granite/CMakeLists.txt")
        message(WARNING "[rl21] RDP backend DISABLED (named refusal): Granite@cf71dee not materialized under ${IJIM_RDP_PRDP_SRC}/Granite")
    else()
        find_package(Vulkan QUIET)
        if(NOT Vulkan_FOUND)
            message(WARNING "[rl21] RDP backend DISABLED (named refusal): no Vulkan SDK found (source ~/opt/vulkansdk/setup-env.sh before configure)")
        else()
            set(IJIM_RDP_BE_REAL ON)
        endif()
    endif()
endif()

# [lf110-A] STUB-vs-REAL VISIBILITY GUARD (landing lane landFeedS110): every
# configure states its build state in ONE explicit line. Before this, a missing
# SDK/pinned tree produced only the refusal WARNING above and legs could be
# misread as armed pixel evidence while actually DISARMED. Status-only: zero
# effect on what gets compiled or linked.
if(IJIM_RDP_BE_REAL)
    message(WARNING "[lf110] RDP_BACKEND_BUILD_STATE: REAL")
else()
    message(WARNING "[lf110] RDP_BACKEND_BUILD_STATE: STUB named_refusal=E_DISARMED -- any --rdp-* leg under this build runs DISARMED and is NOT pixel evidence")
endif()

add_library(ijim_rdp_backend STATIC rdp_be_capture.c)
target_include_directories(ijim_rdp_backend PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
# [sp140] One option, applied PUBLIC so BOTH the STUB mirror TU and the REAL
# impl TU AND every consumer (src/app/main.c via the existing
# if(TARGET ijim_rdp_backend) link below) see the same macro state -- parity of
# declaration/definition/call-site is then structurally guaranteed. Flag OFF =>
# zero statements compiled anywhere (byte-inert default; proof in
# docs/scanoutProvS140_impl_2026-11-23.md). Placed BEFORE the stub early-return
# so the named-refusal mirrors keep symbol parity in the stub config too.
if(IJIM_SP140_SCANOUTPROV)
    target_compile_definitions(ijim_rdp_backend PUBLIC IJIM_SP140_SCANOUTPROV=1)
endif()
# [vi146] Same PUBLIC-application law as [sp140] directly above: one option, macro
# visible to the STUB mirror TU, the REAL impl TU, and every consumer (src/app via
# the existing link), so declaration/definition/call-site parity is structural.
# Option + compose-guard live at ROOT CMakeLists next to the SP140 option (same
# ordering reason: src/app/CMakeLists.txt consumes the cache variable before this
# directory processes). Flag OFF => zero statements compiled anywhere.
if(IJIM_VI146_TIEDSCANOUT)
    target_compile_definitions(ijim_rdp_backend PUBLIC IJIM_VI146_TIEDSCANOUT=1)
endif()
# [rh148] Same PUBLIC-application law as [sp140]/[vi146]: one option, macro
# visible to the STUB mirror TU, the REAL impl TU and every consumer, so the
# set_selection_basis declaration/definition/call-site parity is structural.
# Option lives at ROOT CMakeLists; composes standalone AND with SP140/VI146.
# Also note ijim_rdp_backend links ijim_substrate PUBLIC, which already exports
# the same macro ([rh148] in src/CMakeLists.txt): belt-and-braces either way.
if(IJIM_RHS148_RETENTION)
    target_compile_definitions(ijim_rdp_backend PUBLIC IJIM_RHS148_RETENTION=1)
endif()
if(IJIM_RDP_BE_REAL)
    target_include_directories(ijim_rdp_backend PRIVATE ${IJIM_RDP_PRDP_SRC})
endif()
target_link_libraries(ijim_rdp_backend PUBLIC ijim_substrate ijim_devwin)

if(NOT IJIM_RDP_BE_REAL)
    target_sources(ijim_rdp_backend PRIVATE rdp_be_stub.c)
    set(IJIM_RDP_BE_HAS_CXX OFF CACHE INTERNAL "rl21: backend carries C++ objects")
    return()
endif()
set(IJIM_RDP_BE_HAS_CXX ON CACHE INTERNAL "rl21: backend carries C++ objects")
# [lf110-A] consumer-visible build-state marker; src/app/main.c front-loads a
# loud runtime banner from it when argv requests RDP features (see there).
target_compile_definitions(ijim_rdp_backend PUBLIC IJIM_RDP_BE_BUILT_REAL=1)

# ---- REAL path ------------------------------------------------------------
# enable_language(CXX) already ran at ROOT scope under identical detection.

# Replicate upstream top-level CMakeLists' Granite configuration block verbatim
# (vulkan-profile INTERFACE + forced option cache entries), trimmed for lane
# economy where a switch provably does not feed parallel-rdp (TOOLS).
# [pwlc727 CORRECTION 2026-12-01] The claim "FOSSILIZE provably does not feed
# parallel-rdp" was FALSE and cost us a ~1.9 s first-era field stall on the
# shipped default device (Mesa D3D12 'dzn', RTX 5090). Measurement receipts:
#   * orchestrator legs ${IJIM_RUNS}/orchPerfMergeVerify/stallhunt/t50000000.txt.err
#     show 8 synchronous inline compiles BETWEEN the FIELD f=2 and FIELD f=3
#     markers (largest 767,967 us compute d91f9e3b0bb4d3e1) plus a second cluster
#     (compute b60b3fe8964acda4, 726,803 us) between f=4 and f=5, i.e. INSIDE the
#     first five field spans -> LADDER max_ms=2065 while min_ms=6.09;
#   * those WARN rows are emitted by Granite/vulkan/command_buffer.cpp:1063
#     log_compile_time(), whose AsyncThread mode is reachable ONLY through
#     Device::begin_shader_caches()/init_pipeline_state() -- and that whole file
#     (device_fossilize.cpp) plus the CompileMode::AsyncThread plumbing is
#     compiled OUT unless GRANITE_VULKAN_FOSSILIZE is ON (Granite/vulkan/
#     CMakeLists.txt:48-51 gates the define, the TU and the `fossilize` link).
#     With it OFF, Device::begin_shader_caches() degrades to
#     init_shader_manager_cache() only (device.cpp:1020-1035), which loads
#     shader_cache.json = SPIRV-Cross REFLECTION metadata
#     (ShaderManager::load_shader_cache stores variant/spirv/source hashes +
#     ResourceLayout, NOT compiled code), so NO cross-launch pipeline binary DB
#     exists and every play session repays full DXIL compilation inside field
#     spans. On-disk receipt agrees: ~/.cache/ijim_v2_vk_cache/dzn/ held only
#     pipeline_cache.bin + shader_cache.json, never fossilize/db.foz.
# FOSSILIZE ON therefore feeds parallel-rdp indirectly but decisively: it is the
# ONLY upstream surface that (a) records the exact ubershader specialization set
# across launches (db.foz keyed by Granite's OWN deterministic pipeline hash --
# command_buffer.cpp registers create-infos under compile.hash, and replay calls
# Program::add_pipeline(hash) into the very slot flush_compute_pipeline()'s
# get_pipeline(pipeline_state.hash) reads) and (b) pre-creates them on Granite's
# async worker threads BEFORE the first VI raise. Vendored sources stay untouched.
add_library(granite-vulkan-profiles INTERFACE)
target_include_directories(granite-vulkan-profiles INTERFACE ${IJIM_RDP_PRDP_SRC}/vulkan-profile)
set(GRANITE_ISPC_TEXTURE_COMPRESSION OFF CACHE BOOL "" FORCE)
set(GRANITE_ASTC_ENCODER_COMPRESSION OFF CACHE BOOL "" FORCE)
set(GRANITE_VULKAN_PROFILES ON CACHE BOOL "" FORCE)
set(GRANITE_PLATFORM "headless" CACHE STRING "" FORCE) # ijim_rdp_backend supplies its own WSIPlatform; skip Granite's vendored SDL3
set(GRANITE_TOOLS OFF CACHE BOOL "" FORCE)
set(GRANITE_RENDERER OFF CACHE BOOL "" FORCE)     # parallel-rdp links vulkan+stb+global only (verified no renderer refs in RDP/**)
set(GRANITE_VULKAN_FOSSILIZE ON CACHE BOOL "" FORCE)   # [pwlc727] was OFF; see law block above
add_subdirectory(${IJIM_RDP_PRDP_SRC}/Granite ${CMAKE_CURRENT_BINARY_DIR}/granite EXCLUDE_FROM_ALL)
add_subdirectory(${IJIM_RDP_PRDP_SRC}/parallel-rdp ${CMAKE_CURRENT_BINARY_DIR}/prdp EXCLUDE_FROM_ALL)

target_sources(ijim_rdp_backend PRIVATE
    rdp_be_impl.cpp rdp_be_smoke.cpp
    # PNG writer = granite-stb's own stb_image_write implementation (already in
    # libgranite-stb; a second STB_IMAGE_WRITE_IMPLEMENTATION TU would collide).
    ${IJIM_RDP_PRDP_SRC}/rdp_command_builder.cpp
    ${IJIM_RDP_PRDP_SRC}/triangle_converter.cpp)

find_package(Threads REQUIRED)
target_link_libraries(ijim_rdp_backend PRIVATE
    parallel-rdp granite-vulkan granite-application granite-stb
    Vulkan::Vulkan ${CMAKE_DL_LIBS} Threads::Threads)   # Xlib via dlopen shim: NO link-time X11 dep
# Same warning flags upstream applies to these sources (PARALLEL_RDP_CXX_FLAGS);
# nothing is silenced beyond upstream's own documented set.
target_compile_options(ijim_rdp_backend PRIVATE
    -Wall -Wextra -Wno-missing-field-initializers -Wno-empty-body
    -ffast-math -Wno-unused-parameter -pthread -fwrapv)
set_source_files_properties(${IJIM_RDP_PRDP_SRC}/rdp_command_builder.cpp PROPERTIES
    COMPILE_OPTIONS "-Wall;-Wextra;-Wno-missing-field-initializers;-Wno-empty-body;-Wno-unused-parameter;-fwrapv")

# ---- [cs37] Mission-B causality ADAPTER SELFTEST driver ---------------------
# Standalone argv tool proving mechanical pixel response through the REAL
# staging path (ADAPTER_SELFTEST_NOT_GAME_CONTENT; zero game-content claims).
# Deliberately NOT registered with ctest: the suite-count law (83/83) stands.
add_executable(ijim_rdp_causal_selftest rdp_be_causal_selftest.cpp)
target_include_directories(ijim_rdp_causal_selftest PRIVATE ${IJIM_RDP_PRDP_SRC}
                           ${IJIM_RDP_PRDP_SRC}/parallel-rdp)
target_link_libraries(ijim_rdp_causal_selftest PRIVATE ijim_rdp_backend)

# [feedI BEGIN] feedLawsI170 — RAW-STREAM FEED-BOUNDARY CONFORMANCE SELFTEST
# (raw hardware-ordered data + capture-style DP words; inverted-regression
# legacy family; law-2/3 re-verification; dtdy report-only probes). Same
# non-ctest law as the cs37 selftest above (suite-count law stands); SMOKE-only,
# zero game-content claims. Bracket discipline: nothing outside this block.
add_executable(ijim_feedI_rawstream_selftest feedI_rawstream_selftest.cpp)
target_include_directories(ijim_feedI_rawstream_selftest PRIVATE ${IJIM_RDP_PRDP_SRC}
                           ${IJIM_RDP_PRDP_SRC}/parallel-rdp)
target_link_libraries(ijim_feedI_rawstream_selftest PRIVATE ijim_rdp_backend)
# [feedI END]

# ---- [turboHotkeyTHK789] TURBO hotkey seam leaf ----------------------------
# Headless table/state-machine conformance for the F8 owner-hotkey seams;
# registers WITH ctest (owner dispatch explicitly requested a unit-level test;
# modern suite practice per tests/CMakeLists.txt cells — the legacy cs37
# non-registration law governed those two adapter tools, not this cell).
add_executable(ijim_rdp_turbo_selftest rdp_be_turbo_selftest.cpp)
target_include_directories(ijim_rdp_turbo_selftest PRIVATE ${IJIM_RDP_PRDP_SRC}
                           ${IJIM_RDP_PRDP_SRC}/parallel-rdp)
target_link_libraries(ijim_rdp_turbo_selftest PRIVATE ijim_rdp_backend)
add_test(NAME turbo_hotkey_thk789 COMMAND ijim_rdp_turbo_selftest)

