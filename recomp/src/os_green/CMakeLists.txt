# ijim_v2 — L2 OS_GREEN (lane schedRedispS3): identity-keyed frozen-host
# continuations used at ROM-authored __osDispatchThread ERET boundaries.
# Pure mechanism; scheduling policy stays with the guest + app step driver.
# Appended here following the v2ThreadSpawnW1/miIntDeliverS2 precedent
# (root-level add_subdirectory, append-only). [srd]
add_library(ijim_os_green STATIC
    ijim_os_green.c
)
target_include_directories(ijim_os_green PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(ijim_os_green PUBLIC ijim_exec_core ijim_substrate)
