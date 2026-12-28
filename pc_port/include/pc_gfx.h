/* pc_gfx.h — graphics HLE surface (RT64 path).
 *
 * The game submits F3D display lists via RSP tasks (DPQ). This port does NOT
 * emulate the RSP/RDP in software: display lists are handed to RT64
 * (third_party/rt64, optional CMake component PC_PORT_RT64) which executes
 * them on Vulkan. Texture/geometry *data* still flows through the guest
 * memory mirror (pc_guestmem.h); RT64 consumes guest-physical buffers.
 *
 * Integration contract (phase 2, when PC_PORT_RT64=ON):
 *   - pc_gfx_init(): create the RT64 renderer + window (Phase 2a:
 *     vendored RT64 locally ported to SDL3; system SDL3 required).
 *   - pc_gfx_submit_dl(dram_addr, dram_len): execute one F3D display list
 *     rooted at a guest physical DMA address; RT64 reads RDram through the
 *     mirror. Frame completion swaps the VI framebuffer origin.
 * Until RT64 is wired, the stub in src/gfx/pc_gfx_stub.c counts submissions
 * and reads nothing — explicitly a placeholder, never a silent black screen
 * passed off as rendering.
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int pc_gfx_init(void);
void pc_gfx_submit_dl(uint32_t dram_phys, size_t dram_len);
unsigned pc_gfx_submitted_count(void);
void pc_gfx_shutdown(void);
/* Reset persistent RT64/Naboo sideband, DMEM, and GBI-selection caches on
 * shutdown, re-init, or savestate reload. */
void pc_gfx_reset_state(void);
/* Present one frame (RT64 updateScreen) and capture the window via an
 * X11 root grab to <prefix>_<seq>.png. Returns 0 on capture, -1 when the
 * backend cannot capture (stub). Screenshot evidence for boot milestones. */
int pc_gfx_capture_png(const char *prefix, unsigned seq);
/* [ws2Window] Single-window seams for the interactive overlay:
 * fullscreen applies to RT64's actual game window (the only SDL
 * window in interactive mode); window_id feeds synthetic test-event
 * targeting. Both return -1/0 loudly-logged when no RT64 window
 * exists (stub backend, pre-init, or offscreen refusal). */
int pc_gfx_set_fullscreen(int on);
uint32_t pc_gfx_window_id(void);
/* [ws5Pack] Host-window resize & position restore from user config. */
int pc_gfx_set_window_size(int w, int h);
int pc_gfx_set_window_pos(int x, int y);
/* On-demand GPU->RDRAM RGB5551 framebuffer readback (pause/inventory menu
 * sepia background capture via vi_ready_slot_fetch). Returns 1 if populated,
 * 0 if unavailable or stub backend. */
int pc_gfx_readback_fb_to_rdram(uint32_t fb_front_addr, uint32_t fb_back_addr, uint16_t w, uint16_t h);
/* [60fps/120fps] Inform RT64 of the active guest logical frame rate (30 or 60 Hz)
 * and user render FPS cap (30..120), and query actual presented frame count /
 * detected display refresh rate for the status bar. */
void pc_gfx_set_game_refresh_rate(unsigned hz);
void pc_gfx_apply_fps_config(int physics_fps, int max_fps);
/* [widescreen] Apply RT64 aspect ratio mode (0=Original 4:3, 1=Expand, 2=16:9)
 * and query live horizontal frustum expansion factor for IJIM's culler. */
void pc_gfx_apply_widescreen_config(int mode);
int pc_widescreen_enabled(void);
float pc_widescreen_aspect_scale(void);
uint64_t pc_gfx_presented_count(void);
unsigned pc_gfx_display_refresh_hz(void);
/* [60fps/120fps] Sideband matrix identity tagging for Naboo GBI interpolation:
 * maps an RDRAM physical matrix address to a stable per-(segment, bone/part)
 * RT64 TransformGroup matrixId without altering N64 DL bytes. */
void pc_gfx_tag_matrix(uint32_t phys, uint32_t matrix_id);
uint32_t pc_gfx_set_camera_segment(uint32_t cam_id, const float *view16, const float *proj16);
void pc_gfx_tag_matrix_split(uint32_t phys, uint32_t matrix_id, uint32_t cam_slot,
                             const float *model16, int is_world_offset);
/* [widescreen] Tag/untag a G_TEXRECT DL address for widescreen placement:
 * 0 = normal (4:3 centered), 1 = stretch (pause sepia backdrop),
 * 2 = left-anchored HUD, 3 = right-anchored HUD. */
#define PC_TEXRECT_MODE_NORMAL       0
#define PC_TEXRECT_MODE_STRETCH      1
#define PC_TEXRECT_MODE_ANCHOR_LEFT  2
#define PC_TEXRECT_MODE_ANCHOR_RIGHT 3
void pc_gfx_tag_texrect_stretch(uint32_t dl_phys, int mode);

#ifdef __cplusplus
}
#endif
