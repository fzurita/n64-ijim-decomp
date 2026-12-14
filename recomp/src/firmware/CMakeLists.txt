# ijim_v2 — BOOT FIRMWARE POSSESSION layer (lane pifBootRomAdoptW1).
#
# Pure host-side loader/integrity code. It embeds NO firmware bytes (none may
# enter VCS): images are read at run time from the path carried by the
# build cache variable IJIM_PIF_FW_MANIFEST (manifest -> per-region paths).
# Linked only by host unit tests; nothing here runs on any guest path.
add_library(ijim_firmware STATIC ijim_firmware.c)
target_include_directories(ijim_firmware PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(ijim_firmware PUBLIC ijim_substrate)
