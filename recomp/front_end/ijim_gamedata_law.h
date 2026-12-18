/* ijim_gamedata_law.h — [ownerMenuUiOUM829] PURE HOST-CONFIG LAW.
 *
 * Header-only + stdlib-only (same discipline as front_end/ijim_pad_merge.h and
 * src/l2_substrate/rdp_backend/sbp806_strip_law.h): compiles into the C++
 * Vulkan backend TU, the C front-end, main.c's boot seed, and the ctest leaf
 * tests/test_owner_menu_ui_oum829.c — ONE source of truth for every value the
 * owner-facing Game menu reads or writes. Zero Vulkan, zero SDL/X11, zero
 * guest state.
 *
 * OWNER FEATURE (dispatch 2026-12-04, verbatim): title bar = game title ONLY;
 * Game menu with Gamepad settings / Storage settings / Emulation speed
 * (1x,2x,4x,unlimited) / Enable full screen (F11) / Exit.
 *
 * SIMULATED-CLOCK LAW: the speed multiplier changes ONLY the host wall-clock
 * pacing target between VI fields (the declared INTERACTIVE exception); zero
 * guest-visible cell derives from it. Guest determinism per step-budget is
 * untouched: 2x/4x advance N fields per present, unlimited rides the
 * existing [turboHotkeyTHK789] NOPACE+NOVSYNC machinery. */
#ifndef IJIM_GAMEDATA_LAW_H
#define IJIM_GAMEDATA_LAW_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- (1) TITLE-BAR LAW --------------------------------------------------
 * The window title is EXACTLY this string on every platform surface
 * (X11 WM_NAME + _NET_WM_NAME, SDL_SetWindowTitle). The [vtb783] rate/frame
 * decoration is RETIRED by owner directive 2026-12-04: "update it so it only
 * has the game title". The unit cell asserts this exact bytes. */
#define IJIM_WINDOW_TITLE_EXACT "Indiana Jones and the Infernal Machine"

/* ---- (3) EMULATION SPEED MAPPING TABLE ---------------------------------
 * One enum carries the menu selection; the mapping to pacing is pure:
 *   1x  = 60 fields/s wall (the historical vsync-paced posture)
 *   2x  = 120 fields/s wall (2 fields per 60 Hz present)
 *   4x  = 240 fields/s wall (4 fields per 60 Hz present)
 *   unl = unlimited == TURBO (NOPACE+NOVSYNC equivalents, THK789)
 * UNLIMITED is enum 0 so a zero-initialized global means "unlimited-capable
 * but 1x-selected"? NO — see IJIM_SPEED_1X: zero-init lands on 1x because
 * the enum value for 1x is 1 and the UI/global default is 1. */
enum ijim_speed {
	IJIM_SPEED_UNLIMITED = 0,   /* turbo: no grid nap, vsync unlocked      */
	IJIM_SPEED_1X        = 1,   /* 60 fields/s  (default)                  */
	IJIM_SPEED_2X        = 2,   /* 120 fields/s                            */
	IJIM_SPEED_4X        = 4    /* 240 fields/s                            */
};

/* Wall-clock period per field for a multiplier (0 => no nap / turbo). */
static inline uint64_t ijim_speed_pace_per_ns(int mult)
{
	if (mult == IJIM_SPEED_UNLIMITED)
		return 0ull;
	if (mult != IJIM_SPEED_1X && mult != IJIM_SPEED_2X && mult != IJIM_SPEED_4X)
		mult = IJIM_SPEED_1X;                 /* honest clamp: unknown => 1x */
	return 1000000000ull / (60ull * (uint64_t)mult);
}

/* Does this selection ride the turbo machinery? */
static inline int ijim_speed_is_turbo(int mult)
{
	return mult == IJIM_SPEED_UNLIMITED ? 1 : 0;
}

static inline const char *ijim_speed_label(int mult)
{
	switch (mult)
	{
	case IJIM_SPEED_UNLIMITED: return "unlimited";
	case IJIM_SPEED_2X:        return "2x";
	case IJIM_SPEED_4X:        return "4x";
	default:                   return "1x";
	}
}

/* Menu cycle order 1x -> 2x -> 4x -> unlimited -> 1x. */
static inline int ijim_speed_next(int mult)
{
	switch (mult)
	{
	case IJIM_SPEED_1X: return IJIM_SPEED_2X;
	case IJIM_SPEED_2X: return IJIM_SPEED_4X;
	case IJIM_SPEED_4X: return IJIM_SPEED_UNLIMITED;
	default:            return IJIM_SPEED_1X;
	}
}

/* ---- fullscreen state machine ------------------------------------------
 * Pure: toggle consumes the CURRENT windowed geometry (to save) and reports
 * ENTER or EXIT; on EXIT the saved geometry comes back in saved_*. A toggle
 * with no prior save (exit-before-enter) honestly reports the saved zeros so
 * the caller can fall back to its creation size. */
typedef struct ijim_fs_state
{
	int fullscreen;                 /* 0 windowed, 1 fullscreen            */
	int saved_x, saved_y;           /* windowed origin to restore          */
	int saved_w, saved_h;           /* windowed size to restore            */
	int have_saved;                 /* 1 => saved_* valid                  */
} ijim_fs_state;

/* Returns 1 = ENTER fullscreen (geometry now saved), -1 = EXIT fullscreen
 * (restore from saved_*), 0 = no-op (should not happen). */
static inline int ijim_fs_toggle(ijim_fs_state *fs, int x, int y, int w, int h)
{
	if (!fs->fullscreen)
	{
		fs->saved_x = x; fs->saved_y = y;
		fs->saved_w = w; fs->saved_h = h;
		fs->have_saved = 1;
		fs->fullscreen = 1;
		return 1;
	}
	fs->fullscreen = 0;
	return -1;
}

/* ---- config home --------------------------------------------------------
 * ~/.config/ijim_play (XDG_CONFIG_HOME honored). bindings.cfg + storage.cfg
 * live there. mkdir -p semantics in ijim_cfg_ensure_dir. */
static inline void ijim_cfg_dir(char *buf, size_t len)
{
	const char *xdg = getenv("XDG_CONFIG_HOME");
	if (xdg && xdg[0])
		snprintf(buf, len, "%s/ijim_play", xdg);
	else
	{
#ifdef _WIN32
		const char *appdata = getenv("APPDATA");
		if (appdata && appdata[0])
		{
			snprintf(buf, len, "%s/ijim_play", appdata);
			return;
		}
		const char *home = getenv("USERPROFILE");
		if (!home || !home[0]) home = getenv("HOME");
#else
		const char *home = getenv("HOME");
#endif
		if (!home || !home[0]) home = ".";
		snprintf(buf, len, "%s/.config/ijim_play", home);
	}
}

/* mkdir -p for the config dir. 0 ok, -1 fail. */
int ijim_cfg_ensure_dir(const char *dir);

/* ---- (2a) STORAGE SETTINGS --------------------------------------------
 * Game-data location: the directory holding the EEPROM image (eeprom.bin,
 * the file IJIM_EEP_INITPATH seeds from at boot). storage.cfg persists it.
 * Boot law (main.c eep block): IJIM_EEP_INITPATH wins when set; otherwise
 * <data_dir>/eeprom.bin is used when it exists. Menu shows the CURRENT
 * effective path; edits persist and apply to the next save/load (next boot
 * seed; a future write-back lane rides the same path). */
typedef struct ijim_storage
{
	char data_dir[512];             /* empty => default dir                */
} ijim_storage;

static inline void ijim_storage_default_dir(char *buf, size_t len)
{
	const char *xdg = getenv("XDG_DATA_HOME");
	if (xdg && xdg[0])
		snprintf(buf, len, "%s/ijim", xdg);
	else
	{
#ifdef _WIN32
		const char *local = getenv("LOCALAPPDATA");
		if (local && local[0])
		{
			snprintf(buf, len, "%s/ijim", local);
			return;
		}
		const char *home = getenv("USERPROFILE");
		if (!home || !home[0]) home = getenv("HOME");
#else
		const char *home = getenv("HOME");
#endif
		if (!home || !home[0]) home = ".";
		snprintf(buf, len, "%s/.local/share/ijim", home);
	}
}

/* Effective data dir (configured or default). */
static inline void ijim_storage_dir_resolved(const ijim_storage *s,
                                            char *buf, size_t len)
{
	if (s && s->data_dir[0])
		snprintf(buf, len, "%s", s->data_dir);
	else
		ijim_storage_default_dir(buf, len);
}

/* Effective EEPROM image path for a storage config. */
static inline void ijim_storage_eep_path(const ijim_storage *s,
                                        char *buf, size_t len)
{
	char dir[512];
	ijim_storage_dir_resolved(s, dir, sizeof dir);
	snprintf(buf, len, "%s/eeprom.bin", dir);
}

/* True (1) when the CONFIGURED (or default) game-data dir holds an
 * eeprom.bin that exists on disk. Writes the checked path into buf. Used by
 * the boot seed when IJIM_EEP_INITPATH is unset (storage-menu parity). */
int ijim_storage_eep_exists(char *buf, size_t len);

/* [saveEepromAndStatesUi] save-state slot paths: <resolved_data_dir>/states
 * and <resolved_data_dir>/states/slot_<N>.ck (slot clamped 0..9). */
static inline void ijim_storage_states_dir(const ijim_storage *s,
                                           char *buf, size_t len)
{
	char dir[512];
	ijim_storage_dir_resolved(s, dir, sizeof dir);
	snprintf(buf, len, "%s/states", dir);
}

static inline void ijim_storage_slot_path(const ijim_storage *s, int slot,
                                          char *buf, size_t len)
{
	char dir[512];
	if (slot < 0) slot = 0;
	if (slot > 9) slot = 9;
	ijim_storage_states_dir(s, dir, sizeof dir);
	snprintf(buf, len, "%s/slot_%d.ck", dir, slot);
}

/* [saveEepromAndStatesUi] Pure atomic file write: ensure parent dir, write
 * <path>.tmp, fflush+fclose, atomically replace (MoveFileExA on _WIN32,
 * rename on POSIX). 0 ok / -1 fail (tmp cleaned up on error). */
int ijim_atomic_write_file(const char *path, const void *data, size_t len);

/* [saveEepromAndStatesUi] UI preferences persisted in <cfg_dir>/ui_prefs.cfg.
 * Defaults: show_stats=1, state_slot=0. state_slot clamped 0..9 on load/save. */
typedef struct ijim_ui_prefs
{
	int show_stats;
	int state_slot;
	/* [menuParity] pc_port Settings parity. volume -1 = unset (env/default
	 * law owns it); mute/widescreen default 0. Old ui_prefs.cfg files
	 * without these keys load with defaults (backward compatible). */
	int volume;      /* -1 unset, else 0..150 percent */
	int mute;        /* 0/1 */
	int widescreen;  /* 0/1 host-window 16:9 preference (next-arm size) */
	int win_w;       /* 0 unset, else saved windowed width in SDL coords */
	int win_h;       /* 0 unset, else saved windowed height in SDL coords */
} ijim_ui_prefs;

void ijim_ui_prefs_default(ijim_ui_prefs *o);
/* load: 0 ok / -1 no file (defaults installed) / -2 parse error (defaults). */
int ijim_ui_prefs_load(const char *path, ijim_ui_prefs *out);
/* save via ijim_atomic_write_file: 0 ok / -1 fail. */
int ijim_ui_prefs_save(const char *path, const ijim_ui_prefs *in);

/* <cfg_dir>/imgui.ini (Dear ImGui window-layout persistence home). */
static inline void ijim_cfg_imgui_ini_path(char *buf, size_t len)
{
	ijim_cfg_dir(buf, len);
	snprintf(buf + strlen(buf), len - strlen(buf), "/imgui.ini");
}

/* storage.cfg round-trip. save: 0 ok / -1 write fail.
 * load: 0 ok (out filled) / -1 no file (out zeroed) / -2 parse error. */
int ijim_storage_save(const char *path, const ijim_storage *s);
int ijim_storage_load(const char *path, ijim_storage *out);

/* ---- (2b) GAMEPAD / KEYBOARD BINDINGS ---------------------------------
 * Per-action binding rows. Each action carries up to TWO keyboard slots
 * (the shipped defaults bind two keys per action, e.g. A = SPACE or J) and
 * ONE gamepad button. Sentinel IJIM_BIND_NONE (-1) = unbound.
 *   key_x11  = X11 keysym (Xlib XQueryKeymap poll path)
 *   key_sdl  = SDL2 scancode (SDL-window path + capture round-trip)
 *   pad_btn  = SDL_GameController button index
 * Defaults are the CURRENT hardcoded maps (receipt: play566_interact.c
 * sample_input + gwpc825_read_pad + rdp_be_impl.cpp XlibPlatform::poll_pad)
 * so a fresh install behaves byte-identically to pre-menu builds. */
enum ijim_bind_action {
	IJIM_ACT_A = 0, IJIM_ACT_B, IJIM_ACT_Z, IJIM_ACT_START,
	IJIM_ACT_L, IJIM_ACT_R,
	IJIM_ACT_DUP, IJIM_ACT_DDOWN, IJIM_ACT_DLEFT, IJIM_ACT_DR,
	IJIM_ACT_CUP, IJIM_ACT_CDOWN, IJIM_ACT_CLEFT, IJIM_ACT_CRIGHT,
	IJIM_ACT_COUNT
};
#define IJIM_BIND_NONE (-1)

/* Virtual gamepad input codes (above SDL_GAMEPAD_BUTTON_COUNT) for analog
 * triggers and right-stick directions, usable anywhere pad_btn is stored. */
#define IJIM_PAD_LTRIGGER  100
#define IJIM_PAD_RTRIGGER  101
#define IJIM_PAD_RSTICK_U  102
#define IJIM_PAD_RSTICK_D  103
#define IJIM_PAD_RSTICK_L  104
#define IJIM_PAD_RSTICK_R  105

static inline const char *ijim_pad_virtual_name(int code)
{
	switch (code)
	{
	case IJIM_PAD_LTRIGGER: return "LT";
	case IJIM_PAD_RTRIGGER: return "RT";
	case IJIM_PAD_RSTICK_U: return "R-Stick Up";
	case IJIM_PAD_RSTICK_D: return "R-Stick Down";
	case IJIM_PAD_RSTICK_L: return "R-Stick Left";
	case IJIM_PAD_RSTICK_R: return "R-Stick Right";
	default:                return NULL;
	}
}

typedef struct ijim_binding
{
	int32_t key_x11[2];             /* X11 keysyms (or IJIM_BIND_NONE)   */
	int16_t key_sdl[2];             /* SDL scancodes (or IJIM_BIND_NONE) */
	int16_t pad_btn;                /* SDL controller button (or NONE)    */
} ijim_binding;

typedef struct ijim_bindings
{
	int device;                     /* 0 = keyboard, 1 = gamepad          */
	ijim_binding b[IJIM_ACT_COUNT];
} ijim_bindings;

enum ijim_bind_device { IJIM_DEV_KEYBOARD = 0, IJIM_DEV_GAMEPAD = 1 };

/* The shipped default map (current hardcoded behaviour). */
void ijim_bindings_default(ijim_bindings *o);

/* bindings.cfg round-trip. save: 0 ok / -1 write fail.
 * load: 0 ok / -1 no file (defaults installed) / -2 parse error (defaults
 * installed, honest). Round-trip cell: save(load(save(x))) == save(x). */
int ijim_bindings_save(const char *path, const ijim_bindings *b);
int ijim_bindings_load(const char *path, ijim_bindings *out);

/* Human-readable name for an action row label. */
static inline const char *ijim_bind_action_name(int act)
{
	switch (act)
	{
	case IJIM_ACT_A:     return "A";
	case IJIM_ACT_B:     return "B";
	case IJIM_ACT_Z:     return "Z";
	case IJIM_ACT_START: return "START";
	case IJIM_ACT_L:     return "L";
	case IJIM_ACT_R:     return "R";
	case IJIM_ACT_DUP:    return "D-UP";
	case IJIM_ACT_DDOWN:  return "D-DOWN";
	case IJIM_ACT_DLEFT:  return "D-LEFT";
	case IJIM_ACT_DR:     return "D-RIGHT";
	case IJIM_ACT_CUP:    return "C-UP";
	case IJIM_ACT_CDOWN:  return "C-DOWN";
	case IJIM_ACT_CLEFT:  return "C-LEFT";
	case IJIM_ACT_CRIGHT: return "C-RIGHT";
	default:              return "?";
	}
}

/* ---- [kbdUncond] KEYBOARD D-PAD vs ANALOG SPLIT LAW (UNCONDITIONAL) ------
 * Owner directive: Arrow keys drive the D-pad bits ONLY, WASD + numpad
 * drive the analog stick ONLY. This law is UNCONDITIONAL — there is no
 * environment gate and no legacy escape; the former toggle is excised.
 * Semantics are exactly the former split-ON behaviour: WASD bound to a
 * D-action row contributes the stick only, never the D-pad bit; arrows
 * contribute D-pad bits only, never the stick (pollers below / in
 * play566_interact.c and rdp_be_impl.cpp hardwire that division).
 *
 * Skip scope: ONLY the four D-action rows (IJIM_ACT_DUP..IJIM_ACT_DR).
 * A WASD key bound to any OTHER action keeps firing that action (remap
 * preserved). Only WASD is skip-listed (owner enumeration): a numpad key
 * the owner explicitly binds to a D-action still fires it, and its
 * hardwired stick contribution is unaffected either way — numpad already
 * has no D-bit contribution unless so bound. Gamepad path untouched:
 * physical dpad vs stick are already separate there. */
static inline int ijim_kbd_is_d_action(int act)
{
	return act >= IJIM_ACT_DUP && act <= IJIM_ACT_DR;
}
/* SDL scancodes: W=26 A=4 S=22 D=7 (ijim_bindings_default key_sdl slots). */
static inline int ijim_kbd_dir_skip_sdl(int act, int scancode)
{
	return (ijim_kbd_is_d_action(act) &&
	        (scancode == 26 || scancode == 4 ||
	         scancode == 22 || scancode == 7)) ? 1 : 0;
}
/* X11 keysyms 'w'/'a'/'s'/'d' (ijim_bindings_default key_x11 slots). */
static inline int ijim_kbd_dir_skip_x11(int act, int32_t keysym)
{
	return (ijim_kbd_is_d_action(act) &&
	        (keysym == 'w' || keysym == 'a' ||
	         keysym == 's' || keysym == 'd')) ? 1 : 0;
}
/* Win32 virtual keys VK_W/VK_A/VK_S/VK_D are the ASCII codes themselves. */
static inline int ijim_kbd_dir_skip_vk(int act, int vk)
{
	return (ijim_kbd_is_d_action(act) &&
	        (vk == 'W' || vk == 'A' || vk == 'S' || vk == 'D')) ? 1 : 0;
}

/* Render one binding's current keys/pad into buf for the settings screen. */
void ijim_bind_describe(const ijim_binding *bd, char *buf, size_t len);

/* ---- impl block (shared by every consumer TU via this header's .c twin) --
 * The non-inline helpers live in front_end/ijim_gamedata_law_impl.c so the
 * ctest leaf, the front-end, and the backend link the SAME code. */

#ifdef __cplusplus
}
#endif

#endif /* IJIM_GAMEDATA_LAW_H */
