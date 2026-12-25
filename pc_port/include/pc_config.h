/* pc_config.h — [ws5Pack] persistent user config for pc_port_boot.
 *
 * File: `ijim_pc.cfg`, INI-style `key=value` lines (`#` comments).
 * Discovery (first existing wins):
 *   1. $IJIM_PC_CONFIG (explicit path; "off"/"none"/"0" disables config)
 *   2. <exe_dir>/ijim_pc.cfg            (portable deploy subdir)
 *   3. $XDG_CONFIG_HOME/ijim/ijim_pc.cfg else ~/.config/ijim/ijim_pc.cfg
 *      (Windows: %LOCALAPPDATA%\ijim\ijim_pc.cfg)
 * Absent file => built-in defaults, which preserve pre-ws5Pack behavior
 * exactly (headless determinism untouched; verified by virtsig legs).
 *
 * Precedence (highest first): environment variable > config file >
 * built-in default. Consumers check their env var first; pc_config
 * supplies the file tier via pc_config_get().
 *
 * Keys: window_width window_height window_x window_y fullscreen widescreen ram_mb(4|8)
 * audio_volume(0..150) audio_mute saves_enabled verbose
 * eeprom_path pak_path rom_path
 * key_<button> (SDL3 scancode ints) and pad_<button> (SDL_GamepadButton
 * ints) for buttons a b z start l r cu cd cl cr and stick
 * stick_up/down/left/right (keyboard only).
 * Save: pc_config_save() writes atomically (tmp sibling + rename) to
 * the loaded path, else <exe_dir>/ijim_pc.cfg.
 */
#ifndef PC_CONFIG_H
#define PC_CONFIG_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PC_BIND_A = 0, PC_BIND_B, PC_BIND_Z, PC_BIND_START, PC_BIND_L, PC_BIND_R,
    PC_BIND_DUP, PC_BIND_DDOWN, PC_BIND_DLEFT, PC_BIND_DRIGHT,
    PC_BIND_CU, PC_BIND_CD, PC_BIND_CL, PC_BIND_CR,
    PC_BIND_COUNT
};
/* Virtual gamepad input codes (above SDL_GAMEPAD_BUTTON_COUNT) for analog
 * triggers and right-stick directions (mirrors recomp ijim_gamedata_law.h). */
#define PC_PAD_LTRIGGER  100
#define PC_PAD_RTRIGGER  101
#define PC_PAD_RSTICK_U  102
#define PC_PAD_RSTICK_D  103
#define PC_PAD_RSTICK_L  104
#define PC_PAD_RSTICK_R  105

typedef struct {
    int width, height;        /* host window px; 0 = RT64 default */
    int pos_x, pos_y;         /* host window screen position (signed for multi-monitor) */
    int has_pos;              /* bitmask: 1=x set, 2=y set, 3=both valid */
    int fullscreen;           /* 0/1 intent (IJIM_PC_FULLSCREEN tier) */
    int widescreen;           /* 0/1 host-window 16:9 preference */
    int ram_mb;               /* 4 or 8 (PC_BOOT_MEMSIZE tier) */
    int volume;               /* 0..150 (IJIM_AUDIO_GAIN tier) */
    int mute;                 /* 0/1 */
    int saves_on;             /* IJIM_SAVES tier */
    int verbose;              /* IJIM_VERBOSE / --verbose tier */
    int show_stats;           /* [menuParity] status-bar visibility (default 1) */
    int device_mode;          /* [menuParity] 0=gamepad+keyboard, 1=keyboard only */
    int state_slot;           /* [menuParity] active quick save/load slot 0..9 */
    int physics_fps;          /* 60 (default) or 30 (retail cadence) */
    int max_fps;              /* variable render FPS cap: 30..120 (default 120) */
    char eeprom_path[512];    /* IJIM_EEPROM_PATH tier; "" = none */
    char pak_path[512];       /* IJIM_PAK_PATH tier; "" = none */
    char rom_path[512];       /* retail ROM override; "" = auto-discover */
    int bind[PC_BIND_COUNT];     /* SDL3 scancodes */
    int pad_bind[PC_BIND_COUNT]; /* SDL_GamepadButton or PC_PAD_* virtual codes */
    char path[1024];          /* resolved config path; "" if none loaded */
    int loaded;               /* 1 if a file was parsed */
    int disabled;             /* 1 if IJIM_PC_CONFIG=off */
} pc_config_t;

/* Lazy singleton (pthread_once). Safe from any thread. */
void pc_config_init_once(void);
const pc_config_t *pc_config_get(void);
pc_config_t *pc_config_mut(void);          /* for Settings edits pre-save */
int pc_config_save(void);                  /* 0 ok, -1 refused (no path) */
const char *pc_config_path(void);          /* loaded or save-target path */
/* 1 when verbose logging is on: IJIM_VERBOSE=1, config verbose=1, or
 * pc_config_set_verbose(1) was called (--verbose). */
int pc_verbose(void);
void pc_config_set_verbose(int on);
/* Directory containing the running executable ("" if unknown). */
void pc_config_exe_dir(char *out, unsigned out_sz);
/* [menuParity] Restore built-in default key/pad bindings (Controls
 * window "Reset Defaults"); does not save (caller persists). */
void pc_config_reset_bindings(void);

/* Active simulation physics rate (30 or 60) and variable render FPS cap (30..120).
 * Precedence: CLI / live menu override > env (IJIM_PHYSICS_FPS / IJIM_MAX_FPS) > config > default. */
int pc_physics_fps_mode(void);
void pc_set_physics_fps_mode(int fps);
int pc_max_fps_cap(void);
void pc_set_max_fps_cap(int fps);

#ifdef __cplusplus
}
#endif

#endif /* PC_CONFIG_H */
