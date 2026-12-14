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
/* Per-host-thread guest identity for os_running_thread reads (pc_hle_os.c). */
unsigned int pc_hle_running_thread(void);
/* Host-atomic queue lock (pc_hle_os.c). */
void pc_queue_lock(void);
void pc_queue_unlock(void);
#endif
