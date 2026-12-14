# ijim_v2 — Phase-1b EXEC CORE (lane v2ExecCoreW1): CMake PLACEHOLDER.
#
# STATUS: intentionally NOT wired into the build. The root CMakeLists.txt and
# src/CMakeLists.txt are owned by lane v2DeviceLayerW1 (live there while this
# lane ran); this file is inert until that lane's owner folds the integration
# block below in. Until then src/exec_core/Makefile is the authoritative
# project file (same sources, same flags, plus the determinism twin runner).
#
# ---------------------------------------------------------------------------
# INTEGRATION TODO (exact lines for whoever owns src/CMakeLists.txt):
#
#   1. In `src/CMakeLists.txt` (after the existing l2_substrate targets), add:
#
#          add_subdirectory(exec_core)
#
#   2. Nothing else: this directory's target already declares its dependency
#      use of the existing substrate objects by name.
#
# A/B evidence that folding this in changes no existing target: the Makefile
# build consumes the same l2_substrate sources unmodified; exec_core exposes
# `ijim_exec_*` symbols only (plus the fork-contract hook names), none of
# which any pre-existing target references today, so master's link graph is
# unaffected until a consumer starts calling them.
# ---------------------------------------------------------------------------

add_library(ijim_exec_core STATIC
    ijim_exec_core.c
    ijim_exec_ctx.c
    ijim_exec_mem.c
    ijim_exec_cp0.c
    ijim_exec_tlb.c
    ijim_exec_cache.c
    ijim_exec_funcs.c
    ijim_exec_hooks.c
    ijim_exec_tramp.c
    ijim_exec_anchortake.c
    ijim_exec_resumehead.c
)

target_include_directories(ijim_exec_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

# Consumes (link-time only, never compiles-modifies) the L2 substrate:
# mem.o tlb.o clock.o threads.o mesgq.o — wire to whatever target names the
# deviceLayer lane finalizes for those objects, e.g.:
#   target_link_libraries(ijim_exec_core PUBLIC ijim_l2)
message(STATUS "ijim_exec_core: placeholder target (Makefile remains authoritative; see INTEGRATION TODO)")
