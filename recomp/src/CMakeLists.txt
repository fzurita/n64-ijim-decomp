# ijim_v2 — L1 + L2 substrate + gate harness (static library) + gate runner.
#
# The fixtures under tests/fixtures are intentionally NOT listed here (never built).

add_library(ijim_substrate STATIC
    l1_loader/guest_image.c
    l1_loader/rom_image.c
    l2_substrate/mem.c
    l2_substrate/ijim_memwatch.c
    l2_substrate/tlb.c
    l2_substrate/clock.c
    l2_substrate/threads.c
    l2_substrate/mesgq.c
    l2_substrate/pi.c
    l2_substrate/si.c
    l2_substrate/vi.c
    l2_substrate/ai.c
    l2_substrate/rsp_intf.c
    l2_substrate/rdp_intf.c
    gates/gates.c
    # [ownerMenuUiOUM829] host-config law impl (cfg dir, storage.cfg/bindings.cfg
    # round-trip, default map). Lives in front_end/ with its pure header; compiled
    # into the substrate so the REAL backend, the STUB mirror, the interactive
    # front-end and the ctest leaf all link ONE implementation.
    ${CMAKE_SOURCE_DIR}/front_end/ijim_gamedata_law_impl.c
)
target_include_directories(ijim_substrate PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
# [oum829] front_end headers (ijim_gamedata_law.h + ijim_menu_ui_law.h) are
# consumed by the backend TU and the front-end; PUBLIC so every consumer sees
# the same law headers.
target_include_directories(ijim_substrate PUBLIC ${CMAKE_SOURCE_DIR}/front_end)
# [rh148] ringHoldS148 retention tallies live in l2_substrate/vi.c; PUBLIC so
# the L2 TU, the composition root, tests and the rdp_backend consumers all see
# one macro state (same structural-parity law as [sp140]/[vi146] on the backend
# target). Flag OFF => zero statements compiled anywhere.
if(IJIM_RHS148_RETENTION)
    target_compile_definitions(ijim_substrate PUBLIC IJIM_RHS148_RETENTION=1)
endif()

# Shadow-first gate runner (report-only; exit 0).
add_executable(gate_runner gates/gate_runner.c)
target_link_libraries(gate_runner PRIVATE ijim_substrate)

# --- Phase-1b EXEC CORE integration (lane v2ExecCoreW1 report §8 handed this
# exact deferred line to lane v2EntryWireW1; their Makefile remains the
# authoritative suite runner — this wires the TARGET into the ONE project
# file so everything builds through root cmake):
add_subdirectory(exec_core)

# --- Phase-1b ENTRY module (lane v2EntryWireW1: boot model + entry-
# granularity transfer contract + measured-TLB fixture replay + witness).
add_subdirectory(entry)
