# ijim_v2 — Phase-1b ENTRY module (lane v2EntryWireW1).
#
# Boot model + entry-granularity transfer contract + measured-TLB fixture
# loader/replay + field-by-field witness comparator. Consumes (link-time
# only) the exec core and L2 substrate. See headers for the governance-45
# contract and the named seam that would break it.

add_library(ijim_entry STATIC
    ijim_entry_bootmodel.c
    ijim_entry_registry.c
    ijim_entry_tlbload.c
)

target_include_directories(ijim_entry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(ijim_entry PUBLIC ijim_exec_core ijim_substrate)
