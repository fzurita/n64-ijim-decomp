# ijim_v2 — L2 DEVICE WINDOW (MMIO) module (lane v2DevWindowW2).
#
# Cited register latch/status model for the device windows the authentic boot
# walk touches (SI / PI / VI / RSP-DMEM/IMEM / SP_* / PIF-RAM), with named
# refusals for everything beyond the fabrication fence (see ijim_devwin.h).
# No RSP/DMA/PIF-firmware execution lives here; there is nothing to invent.
#
# Link interface: consumes the simulated clock (clock.h) and the ONE address
# normalizer (mem.h). ijim_substrate is PUBLIC so every consumer binds the same
# translation law this module asserts against.

add_library(ijim_devwin STATIC
    ijim_devwin.c
    ijim_fieldcap.c   # [captureHarnessAI228] env-gated dense per-field capture
)

target_include_directories(ijim_devwin PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(ijim_devwin PUBLIC ijim_substrate)
