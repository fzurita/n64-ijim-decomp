# ijim_v2 — L2 OS_SCHED (lane v2ThreadSpawnW1): the MINIMUM cooperative-
# scheduler surface hosting the ADOPTED thread-spawn bodies
# (campaign scripts/threadspawn_lane/pending_v2_adoption, adopted via
# tests/os_sched/extract/os_adopt_bodies.py). Appended to the root
# CMakeLists.txt (append-only, existing lines untouched).
add_library(ijim_os_sched STATIC
    ijim_os_sched.c
)
target_include_directories(ijim_os_sched PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(ijim_os_sched PUBLIC ijim_exec_core ijim_substrate)
