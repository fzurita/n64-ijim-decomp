/* pc_interactive.h — [pcInteractive] host interactive layer for pc_port_boot.
 *
 * Compiled ONLY under PC_PORT_INTERACTIVE=ON (default OFF: headless paths
 * are byte-identical, this header declares inert weak-declared seams the
 * boot harness calls under #ifdef PC_PORT_INTERACTIVE).
 *
 * Laws (AGENTS.md SS-L + shipped front_end laws mirrored, not copied):
 *  - Virtual time is guest-integral. Wall clock ONLY paces presentation
 *    and latches host input snapshots; sampled pad state is applied at
 *    SI service (pif_service_buffer) exactly like IJIM_PAD_SCRIPT.
 *  - Keyboard split unconditional: arrows = D-pad bits only; WASD +
 *    numpad 8426 = left stick only, magnitude 85 (IJIM_STICK_KBD_MAG),
 *    wire Y forward-positive. Letter actions via SDL scancodes
 *    (layout-independent), shipped defaults from ijim_bindings_default.
 *  - Stick merge precedence (ijim_pad_merge.h): demo/script > live
 *    gamepad (octagonal gate ijim_stick_map.h) > keyboard stick.
 *    Buttons: keyboard OR gamepad.
 *  - Audio sink is observe-only: copies at AI completion, never writes
 *    guest cells, never gates guest timing (play566_audio.h law).
 */
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* [ws2Window] Init SDL (video/gamepad/audio subsystems only — NO
 * window and NO ImGui context here: RT64's game window + inspector
 * context are the single window/context, see pc_interactive.cpp),
 * first gamepad, audio stream (lazily opens at first buffer).
 * Returns 1 armed, 0 refused (loud on stderr; caller continues
 * headless). Note boot_main calls this BEFORE pc_gfx_init, so the
 * RT64 window does not exist yet; window-dependent state (initial
 * fullscreen from IJIM_PC_FULLSCREEN) is applied on first poll. */
int  pc_interactive_init(void);
/* [ws2Window] MAIN-THREAD poll: SDL_PumpEvents() only (never
 * SDL_PollEvent-consume: RT64's SDL event filter owns consumption
 * into the inspector context), reconcile gamepad hotplug from state
 * APIs, apply pending fullscreen on this thread, latch a pad
 * snapshot (frozen to zero while the overlay reports UI capture).
 * This function NEVER touches ImGui: chrome widgets draw exclusively
 * inside pc_interactive_draw_overlay() on RT64's state thread.
 * Returns 1 if quit was requested (File>Quit / ESC via overlay,
 * RT64-window close via peek, or the
 * IJIM_PCINTERACTIVE_QUIT_AFTER_FIELDS=<vi> verification hook). */
int  pc_interactive_poll(uint64_t vi_fields, uint32_t gfx_submits);
/* Latest latched live pad state. *have=0 when never polled. */
void pc_interactive_pad_state(uint16_t *btn, int8_t *sx, int8_t *sy, int *have);
/* 1 while the Settings>Pause toggle is on (boot harness freezes virtual
 * advance; wall pause duration is added back to the pacing epoch). */
int  pc_interactive_paused(void);
/* AI completion feed: phys DRAM addr + byte len of the retired buffer,
 * guest DAC rate Hz (0 = unknown, stream keeps last/48000 default).
 * No-op when audio not armed (IJIM_AUDIO=0 or init refused). */
void pc_interactive_audio_feed(uint32_t dram_phys, uint32_t len, uint32_t rate_hz);
/* Flush queued SDL audio samples (called on save-state load). */
void pc_interactive_audio_clear(void);
void pc_interactive_shutdown(void);
/* 1 when this build+runtime armed interactive mode at all. */
int  pc_interactive_armed(void);
/* [ws2Window] Current fullscreen INTENT state (menu/F11/env), whether
 * or not the SDL call stuck (offscreen driver may refuse; the last
 * call result is logged at apply time). Toggles also write
 * IJIM_PC_FULLSCREEN=0/1 back to the environment as the WS5 config
 * persistence hook. */
int  pc_interactive_fullscreen(void);
/* [ws2Window] 1 while the overlay reports UI capture (any menu popup
 * open, menu-bar hover, Controls/About dialog open, or text input):
 * the pad latch is frozen to zero in that state. Written only by the
 * overlay draw thread; read by the poll thread. */
int  pc_interactive_ui_capture(void);
/* [ws2Window] Overlay frames drawn (Inspector::newFrame cadence);
 * 0 while RT64 present is suppressed (offscreen default). */
unsigned pc_interactive_overlay_frames(void);
/* [menuParity] Emulation speed multiplier for boot_main pacing:
 * 1, 2, 4 (fields per 60 Hz present), 0 = unlimited/turbo. */
int pc_interactive_speed(void);

#ifdef __cplusplus
}
#endif
