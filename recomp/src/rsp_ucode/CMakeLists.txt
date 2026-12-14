# ijim_v2 — lane rspInterpS70 [ri70]: RSP ucode execution-contract scaffolding.
# COMPILE-ONLY static library: pure functions + const identity/policy tables.
# Linked ONLY by tests/rsp_ucode suites; production targets untouched.
add_library(ijim_rspucode STATIC ijim_rspucode.c)
target_include_directories(ijim_rspucode PUBLIC ${CMAKE_SOURCE_DIR}/src)
