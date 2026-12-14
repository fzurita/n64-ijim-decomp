# ijim_v2 — RSP EMBEDDED EXECUTION LAYER (static library; appended by lane
# rspVecFinishW1 following the src/os_vi precedent).
#
# AUTHORITATIVE runner stays the lane Makefile (src/rsp_exec/Makefile): the
# determinism twin loop and the planted-WRONG-FORMULA battery live there.
# This file only wires the library + suites into the ONE project file so
# `ctest` grows the mainline battery.

add_library(ijim_rspexec STATIC
    ijim_rspexec_core.c
    ijim_rspexec_dpc.c
    ijim_rspexec_ipu.c
    ijim_rspexec_jit.c
    ijim_rspexec_task.c
    ijim_rspexec_vec.c
    ijim_rspexec_vecops.c
)
target_include_directories(ijim_rspexec PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(ijim_rspexec PUBLIC ijim_substrate ijim_devwin m)
