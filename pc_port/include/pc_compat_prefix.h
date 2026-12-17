/* pc_compat_prefix.h — force-included into every matched TU (CMake).
 *
 * The 252 unified retail TUs in rom_match/rom_build/src/matching/ are
 * already ILP32==LP64 layout-identical and include types.h directly.
 * This prefix declares only the two libm helpers (for TUs that call
 * fabsf/sqrtf without including f5_fpu_intrinsics.h) and the three
 * host-runtime HLE helpers used by the minimal compat overlays. */
#pragma once
#ifndef __ASSEMBLER__
float fabsf(float x);
float sqrtf(float x);
float powf(float x, float y);
/* Per-host-thread guest identity for os_running_thread reads (pc_hle_os.c). */
unsigned int pc_hle_running_thread(void);
/* Host-atomic queue lock (pc_hle_os.c). */
void pc_queue_lock(void);
void pc_queue_unlock(void);
/* Active simulation physics rate: 60 (default) or 30 (retail). */
int pc_physics_fps_mode(void);
/* Active render FPS cap (30..120). */
int pc_max_fps_cap(void);
/* Active widescreen state and horizontal frustum expansion scale (>= 1.0f). */
int pc_widescreen_enabled(void);
float pc_widescreen_aspect_scale(void);
/* Sideband Naboo matrix identity tag for RT64 high-FPS interpolation. */
void pc_gfx_tag_matrix(unsigned int phys, unsigned int matrix_id);
unsigned int pc_gfx_set_camera_segment(unsigned int cam_id, const float *view16, const float *proj16);
void pc_gfx_tag_matrix_split(unsigned int phys, unsigned int matrix_id, unsigned int cam_slot,
                             const float *model16, int is_world_offset);
#endif
