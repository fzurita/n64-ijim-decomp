/* ijim_v2 — Dear ImGui + SDL3 host UI layer (menu bar, settings dialogs,
 * bottom live stats bar) for both Direct-VK WSI and SDL3 Renderer paths.
 *
 * Replaces the legacy custom 5x7 CPU-rasterized menu and status-bar overlay
 * renderers on SDL/WSI with native Dear ImGui widgets while keeping all
 * non-interactive / headless / capture paths 100% inert.
 */
#ifndef IJIM_PLAY566_IMGUI_H
#define IJIM_PLAY566_IMGUI_H

#include <stdint.h>
#include <SDL3/SDL.h>
#include "l2_substrate/rdp_backend/ijim_rdp_be.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    unsigned    game_w, game_h;
    uint64_t    fields_raised;
    uint64_t    frames_presented;
    int         direct_vk;        /* 1 = Direct-VK WSI, 0 = SDL3 Renderer    */
    int         fullscreen;
    int         turbo_on;
    int         speed_mult;       /* enum ijim_speed                         */
    int         paused;           /* [menuParity] 1 while guest paused       */
    int         volume;           /* [menuParity] 0..150 percent             */
    int         mute;             /* [menuParity] 0/1                        */
    int         widescreen;       /* [menuParity] 0/1 host-window 16:9       */
    const char *pad_name;         /* NULL when no gamepad connected          */
    const char *device_name;      /* GPU / renderer name                     */
} play566_imgui_frame_info_t;

typedef struct {
    int request_quit;
    int request_toggle_fullscreen;
    int request_set_speed;        /* -1 = unchanged, else enum ijim_speed    */
    int request_pause;            /* [menuParity] 1 = flip pause state       */
    int request_widescreen;       /* [menuParity] -1 unchanged, else 0/1     */
    int request_volume;           /* [menuParity] -1 unchanged, else 0..150  */
    int request_mute;             /* [menuParity] -1 unchanged, else 0/1     */
    int capture_active;           /* 1 = waiting for key/gamepad bind        */
    int want_capture_keyboard;    /* 1 = suppress guest keyboard input       */
    int modal_open;               /* 1 = a settings window is open           */
} play566_imgui_actions_t;

/* Initialize ImGui with SDL3 + SDL_Renderer3 backend. Returns 1 on success. */
int  play566_imgui_init_sdlrenderer(SDL_Window *win, SDL_Renderer *ren);

/* Initialize ImGui platform backend for SDL3 + Vulkan (Vulkan renderer side
 * initializes lazily on first render-thread pre_render callback). Returns 1. */
int  play566_imgui_init_vulkan(SDL_Window *win);

/* Shut down ImGui context and active platform/renderer backends. */
void play566_imgui_shutdown(void);

/* Forward one SDL3 event to ImGui. */
void play566_imgui_process_event(const SDL_Event *ev);

/* Returns 1 if ESC was consumed by ImGui (cancels key capture or closes an
 * open settings window); returns 0 if the caller should quit. */
int  play566_imgui_handle_escape(void);

/* Feed a keydown scancode while rebinding is armed. Returns 1 if consumed. */
int  play566_imgui_handle_key_capture(SDL_Scancode sc);

/* Feed a gamepad button index while rebinding is armed. Returns 1 if consumed. */
int  play566_imgui_handle_pad_capture(int gamepad_btn);

/* Build one ImGui UI frame on the main thread (menu bar + dialogs + stats bar). */
void play566_imgui_build_frame(const play566_imgui_frame_info_t *info,
                               play566_imgui_actions_t *out_actions);

/* Render the built ImGui draw data onto an SDL_Renderer (SDL3 Renderer path). */
void play566_imgui_render_sdlrenderer(SDL_Renderer *ren);

/* Direct-VK render-thread callbacks (called by ExternalWsiPlatform). */
void play566_imgui_vk_pre_render(const ijim_rdp_be_ext_vk_t *vk);
void play566_imgui_vk_render(const ijim_rdp_be_ext_vk_t *vk);
void play566_imgui_vk_shutdown(void);

/* Pixel heights of the top menu bar and bottom stats bar (for disjoint game
 * viewport letterboxing so bars never cover game pixels). */
void play566_imgui_get_insets(unsigned *top_px, unsigned *bottom_px);

/* Non-zero when ImGui wants prompt redraws (menu/dialog open or pointer active). */
int  play566_imgui_needs_present(void);

/* Non-zero when keyboard input should go to ImGui (text input or key capture). */
int  play566_imgui_want_capture_keyboard(void);

/* [saveEepromAndStatesUi] Floating toast (3 s, top-right under menu bar). */
void play566_imgui_notify(const char *msg, int is_error);

/* [saveEepromAndStatesUi] Native SDL3 file dialogs defaulted to the live
 * <data_dir>/states/ folder (.ck filter). Results post state requests. */
void play566_imgui_open_save_dialog(void);
void play566_imgui_open_load_dialog(void);
void play566_imgui_open_folder_dialog(void);

/* Notify SDL-renderer path that a new VI field or host present occurred (feeds
 * the local rolling VI/s + Host FPS rings when Direct-VK counters aren't active). */
void play566_imgui_note_sdl_vi(uint64_t fields_raised);
void play566_imgui_note_sdl_present(uint64_t frames_presented);

#ifdef __cplusplus
}
#endif

#endif /* IJIM_PLAY566_IMGUI_H */
