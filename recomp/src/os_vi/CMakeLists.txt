# ijim_v2 — L2 OS_VI VI-state SAMPLER (lane viSamplerEmitW1): the first
# substrate-side EMITTER for the campaign readiness layer
# (indiana_jones/scripts/statediffready_lane/, consumed READ-ONLY — zero
# vendored sources). Appended to the root CMakeLists.txt (append-only,
# existing lines untouched).
add_library(ijim_osvi STATIC
    ijim_osvi.c
)
target_include_directories(ijim_osvi PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(ijim_osvi PUBLIC ijim_devwin ijim_substrate)
