/* ijim_menu_ui_law.h — [ownerMenuUiOUM829] PURE MENU-BAR UI LAW.
 *
 * Header-only model + hit-test + CPU rasterizer for the owner-facing in-canvas
 * menu bar (mechanism (a) from the dispatch brief: works uniformly in the
 * Direct-VK WSI path — reserved top band + opaque dropdown overlay drawn like
 * the [statusBarPresentSBP806] strip — and in the SDL readback path, where
 * the same raster is CPU-composited into the staged RGBA before upload).
 * Zero Vulkan/SDL/X11: includes only the pure gamedata law + the sbp806
 * bitmap font/rasterizer. The ctest leaf drives the SAME hit-test and state
 * machine the live pumps run.
 *
 * MOUSE DISCIPLINE: mouse coordinates are HOST-ONLY. The guest pad reads
 * keyboard/pad state exclusively (XQueryKeymap / SDL keyboard / gamecontroller);
 * no mouse-derived value ever reaches ijim_pad_merge or the SI seam, so mouse
 * input CANNOT leak into guest pad state.
 *
 * ESC LAW: while any menu screen is open or a capture is armed, ESC is owned
 * by the menu (close/cancel) and the ESC-quit latch is suppressed until the
 * key is released — menu never steals the quit semantics when closed. */
#ifndef IJIM_MENU_UI_LAW_H
#define IJIM_MENU_UI_LAW_H

#include "ijim_gamedata_law.h"
#include "sbp806_strip_law.h"   /* font5x7 + draw_text/fill_bg primitives */
#include "ijim_window_layout_law.h" /* [our832] disjoint-band window layout law */

#ifdef __cplusplus
extern "C" {
#endif

/* ---- geometry ---------------------------------------------------------- */
#define IJIM_MENU_BAR_H   20u
#define IJIM_MENU_ROW_H   16u
#define IJIM_MENU_PANEL_W 360u
#define IJIM_MENU_PAD     4u

/* Screens. */
enum ijim_menu_screen {
	IJIM_UI_CLOSED = 0,
	IJIM_UI_MAIN,
	IJIM_UI_GAMEPAD,
	IJIM_UI_STORAGE
};

/* Hit-test action codes returned by ijim_menu_hit(). */
enum ijim_menu_act {
	IJIM_UIACT_NONE = 0,
	IJIM_UIACT_TOGGLE_BAR,      /* clicked the "Game" label                */
	IJIM_UIACT_OPEN_GAMEPAD,
	IJIM_UIACT_OPEN_STORAGE,
	IJIM_UIACT_SPEED_1X,
	IJIM_UIACT_SPEED_2X,
	IJIM_UIACT_SPEED_4X,
	IJIM_UIACT_SPEED_UNL,
	IJIM_UIACT_FULLSCREEN,
	IJIM_UIACT_EXIT,
	IJIM_UIACT_DEV_KBD,
	IJIM_UIACT_DEV_PAD,
	IJIM_UIACT_CAPTURE_BASE = 100,  /* + action index (0..9) => arm capture */
	IJIM_UIACT_BACK = 200,
	IJIM_UIACT_PATH_FIELD = 201,
	IJIM_UIACT_ESCAPE_CLOSE = 202,  /* ESC while menu owns it: close/cancel  */
	/* [ownerUiRegressionFixOUR832] mouse dismissal: a click ANYWHERE outside
	 * the menu+dropdown bands (game viewport or stats band, or empty bar
	 * space) closes an open menu — the real window-menu-bar behavior the
	 * owner asked for ("behave like a real window menu bar"). Unlike
	 * ESCAPE_CLOSE this carries no release-gate: a mouse click has no
	 * physical hold semantics for the XQueryKeymap ESC-quit to confuse. */
	IJIM_UIACT_DISMISS = 203
};

typedef struct ijim_menu_ui
{
	int screen;                 /* enum ijim_menu_screen                    */
	int hover;                  /* hovered row in current screen, -1 none  */
	int capture_act;            /* >=0 => capture armed for that action    */
	char path_buf[512];         /* storage dir being typed                 */
	int path_edit;              /* 1 => storage field focused              */
	int esc_wait_release;       /* 1 => suppress ESC-quit until key up     */
} ijim_menu_ui;

static inline void ijim_menu_ui_init(ijim_menu_ui *u)
{
	memset(u, 0, sizeof *u);
	u->screen = IJIM_UI_CLOSED;
	u->hover = -1;
	u->capture_act = -1;
}

/* Rows per screen (dropdown body only, bar excluded). */
static inline int ijim_menu_rows(int screen)
{
	switch (screen)
	{
	case IJIM_UI_MAIN:    return 8;
	case IJIM_UI_GAMEPAD: return 2 + IJIM_ACT_COUNT + 1; /* 2 device + actions + back */
	case IJIM_UI_STORAGE: return 4;
	default:              return 0;
	}
}

static inline unsigned ijim_menu_panel_h(const ijim_menu_ui *u)
{
	const int rows = ijim_menu_rows(u->screen);
	if (rows <= 0)
		return 0u;
	return IJIM_MENU_PAD + (unsigned)rows * IJIM_MENU_ROW_H + IJIM_MENU_PAD
	     + (u->screen == IJIM_UI_GAMEPAD && u->capture_act >= 0 ? IJIM_MENU_ROW_H : 0);
}

/* The "Game" label hit box inside the bar (window coords). */
static inline int ijim_menu_in_bar_label(int x, int y)
{
	return y >= 0 && y < (int)IJIM_MENU_BAR_H && x >= 0 && x < 52;
}

/* Hit-test a window-coordinate click/motion. Returns enum ijim_menu_act.
 * win_w is the window width (bar spans it). Pure + table-driven. */
static inline int ijim_menu_hit(const ijim_menu_ui *u, int x, int y)
{
	if (u->screen == IJIM_UI_CLOSED)
		return ijim_menu_in_bar_label(x, y) ? IJIM_UIACT_TOGGLE_BAR
		                                   : IJIM_UIACT_NONE;
	if (y < (int)IJIM_MENU_BAR_H)
		return ijim_menu_in_bar_label(x, y) ? IJIM_UIACT_TOGGLE_BAR
		                                   : IJIM_UIACT_NONE;
	const int row = (y - (int)IJIM_MENU_BAR_H - (int)IJIM_MENU_PAD) / (int)IJIM_MENU_ROW_H;
	if (row < 0 || row >= ijim_menu_rows(u->screen) || x < 0 ||
	    x >= (int)IJIM_MENU_PANEL_W)
		return IJIM_UIACT_NONE;
	switch (u->screen)
	{
	case IJIM_UI_MAIN:
		switch (row)
		{
		case 0: return IJIM_UIACT_OPEN_GAMEPAD;
		case 1: return IJIM_UIACT_OPEN_STORAGE;
		case 2: return IJIM_UIACT_SPEED_1X;
		case 3: return IJIM_UIACT_SPEED_2X;
		case 4: return IJIM_UIACT_SPEED_4X;
		case 5: return IJIM_UIACT_SPEED_UNL;
		case 6: return IJIM_UIACT_FULLSCREEN;
		case 7: return IJIM_UIACT_EXIT;
		default: return IJIM_UIACT_NONE;
		}
	case IJIM_UI_GAMEPAD:
		if (row == 0) return IJIM_UIACT_DEV_KBD;
		if (row == 1) return IJIM_UIACT_DEV_PAD;
		if (row >= 2 && row < 2 + IJIM_ACT_COUNT)
			return IJIM_UIACT_CAPTURE_BASE + (row - 2);
		return IJIM_UIACT_BACK;
	case IJIM_UI_STORAGE:
		if (row == 1) return IJIM_UIACT_PATH_FIELD;
		if (row == 3) return IJIM_UIACT_BACK;
		return IJIM_UIACT_NONE;
	default:
		return IJIM_UIACT_NONE;
	}
}

/* [ownerUiRegressionFixOUR832] LAYOUT-AWARE hit-test — the single entry both
 * live pumps use (Xlib menu_handle_button, SDL drain_events). Coordinates are
 * COMPOSITOR/window-space rows in the same space ijim_layout_compute()
 * produced, so draw bands and hit bands can never disagree.
 *   bar band   [0, bar.h):        the "Game" label toggles; empty bar space
 *                                 dismisses an open menu (real menu-bar law).
 *   drop band  [bar.h, +drop.h):  dropdown rows (same row table as
 *                                 ijim_menu_hit); the panel's own empty space
 *                                 (pad rows / beyond PANEL_W) stays open.
 *   game/strip bands below:       a click DISMISSES an open menu (never acts
 *                                 on a menu row — those pixels are the game's
 *                                 and the stats bar's, never UI-covered);
 *                                 inert while closed.
 * Returns enum ijim_menu_act. Pure + table-driven, same as ijim_menu_hit. */
static inline int ijim_menu_hit_layout(const ijim_menu_ui *u, int x, int y,
                                       const ijim_window_layout *L)
{
	if (u == 0 || L == 0 || !L->valid || y < 0)
		return IJIM_UIACT_NONE;
	const int menu_bottom = L->bar.y + (int)L->bar.h + (int)L->drop.h;
	if (y >= menu_bottom)
		/* game viewport / stats band / below-window: dismiss-or-inert */
		return (u->screen != IJIM_UI_CLOSED) ? IJIM_UIACT_DISMISS
		                                     : IJIM_UIACT_NONE;
	if (y < (int)L->bar.h)
		/* menu bar band */
		return ijim_menu_in_bar_label(x, y)
		    ? IJIM_UIACT_TOGGLE_BAR
		    : ((u->screen != IJIM_UI_CLOSED) ? IJIM_UIACT_DISMISS
		                                     : IJIM_UIACT_NONE);
	/* dropdown band: row law identical to ijim_menu_hit's open-screen table */
	const int row = (y - (int)L->bar.h - (int)IJIM_MENU_PAD) / (int)IJIM_MENU_ROW_H;
	if (row < 0 || row >= ijim_menu_rows(u->screen) || x < 0 ||
	    x >= (int)IJIM_MENU_PANEL_W)
		return IJIM_UIACT_NONE;
	switch (u->screen)
	{
	case IJIM_UI_MAIN:
		switch (row)
		{
		case 0: return IJIM_UIACT_OPEN_GAMEPAD;
		case 1: return IJIM_UIACT_OPEN_STORAGE;
		case 2: return IJIM_UIACT_SPEED_1X;
		case 3: return IJIM_UIACT_SPEED_2X;
		case 4: return IJIM_UIACT_SPEED_4X;
		case 5: return IJIM_UIACT_SPEED_UNL;
		case 6: return IJIM_UIACT_FULLSCREEN;
		case 7: return IJIM_UIACT_EXIT;
		default: return IJIM_UIACT_NONE;
		}
	case IJIM_UI_GAMEPAD:
		if (row == 0) return IJIM_UIACT_DEV_KBD;
		if (row == 1) return IJIM_UIACT_DEV_PAD;
		if (row >= 2 && row < 2 + IJIM_ACT_COUNT)
			return IJIM_UIACT_CAPTURE_BASE + (row - 2);
		return IJIM_UIACT_BACK;
	case IJIM_UI_STORAGE:
		if (row == 1) return IJIM_UIACT_PATH_FIELD;
		if (row == 3) return IJIM_UIACT_BACK;
		return IJIM_UIACT_NONE;
	default:
		return IJIM_UIACT_NONE;
	}
}

/* [ownerUiRegressionFixOUR832] layout-aware hover: rows highlight ONLY inside
 * the dropdown band of the given layout; the bar band and the game/strip
 * bands never hover-highlight (the old law's hover could light a row under a
 * closed menu's reserved space). Pure. */
static inline int ijim_menu_hover_layout(const ijim_menu_ui *u, int x, int y,
                                         const ijim_window_layout *L)
{
	if (u == 0 || L == 0 || !L->valid || u->screen == IJIM_UI_CLOSED)
		return -1;
	if (y < L->bar.y + (int)L->bar.h ||
	    y >= L->bar.y + (int)L->bar.h + (int)L->drop.h)
		return -1;
	const int row = (y - (int)L->bar.h - (int)IJIM_MENU_PAD) / (int)IJIM_MENU_ROW_H;
	if (row < 0 || row >= ijim_menu_rows(u->screen) || x < 0 ||
	    x >= (int)IJIM_MENU_PANEL_W)
		return -1;
	return row;
}

/* Hover update from a motion event (pure: returns new hover index or -1). */
static inline int ijim_menu_hover_at(const ijim_menu_ui *u, int x, int y)
{
	if (u->screen == IJIM_UI_CLOSED || y < (int)IJIM_MENU_BAR_H + (int)IJIM_MENU_PAD)
		return -1;
	const int row = (y - (int)IJIM_MENU_BAR_H - (int)IJIM_MENU_PAD) / (int)IJIM_MENU_ROW_H;
	if (row < 0 || row >= ijim_menu_rows(u->screen) || x < 0 ||
	    x >= (int)IJIM_MENU_PANEL_W)
		return -1;
	return row;
}

/* ---- render context ----------------------------------------------------- */
typedef struct ijim_menu_render_ctx
{
	const ijim_bindings *bind;
	const char *eep_path;         /* current effective eeprom path          */
	int speed;                  /* enum ijim_speed                         */
	int fullscreen;
} ijim_menu_render_ctx;

/* Colors (menu chrome family, distinct from the status strip's dark bg). */
#define MENU_BG    0x14181eu
#define MENU_FG    0xd8dee4u
#define MENU_HL    0x2f5a8fu   /* hover row background                    */
#define MENU_SEL   0x7cc4ffu   /* selected marker / focus accent          */
#define MENU_WARN  0xffb000u

/* Draw a filled rect. */
static inline void ijim_menu_rect(uint8_t *rgba, unsigned bw, unsigned bh,
                                  unsigned x, unsigned y, unsigned w, unsigned h,
                                  uint32_t rgb)
{
	const uint8_t r = (uint8_t)(rgb >> 16), g = (uint8_t)(rgb >> 8), b = (uint8_t)rgb;
	/* [oum829 fix] w/h are EXTENTS from (x,y), not absolute bounds: the
	 * first draft compared the absolute cursor against the extent, which
	 * clipped the panel background and every hover highlight below row 0. */
	const unsigned x1 = x + w, y1 = y + h;
	for (unsigned yy = y; yy < y1 && yy < bh; yy++)
		for (unsigned xx = x; xx < x1 && xx < bw; xx++)
		{
			uint8_t *p = rgba + ((size_t)yy * bw + xx) * 4u;
			p[0] = r; p[1] = g; p[2] = b; p[3] = 255u;
		}
}

/* One dropdown row: highlight bar + text + optional leading marker. */
static inline void ijim_menu_row(uint8_t *rgba, unsigned bw, unsigned bh,
                                  unsigned y, const char *text, int hovered,
                                  const char *marker)
{
	if (hovered)
		ijim_menu_rect(rgba, bw, bh, 0, y, bw, IJIM_MENU_ROW_H, MENU_HL);
	char line[128];
	snprintf(line, sizeof line, "%s%s", marker ? marker : "   ", text);
	sbp806_draw_text(rgba, bw, bh, IJIM_MENU_PAD + 2u, y + 4u, line, 1u, MENU_FG);
}

/* Rasterize the full overlay region (bar + open panel) into rgba of size
 * w x h (h = BAR_H + panel_h). w >= panel width. Deterministic. */
static inline void ijim_menu_rasterize(const ijim_menu_ui *u,
                                       const ijim_menu_render_ctx *ctx,
                                       uint8_t *rgba, unsigned w, unsigned h)
{
	/* bar */
	ijim_menu_rect(rgba, w, h, 0, 0, w, IJIM_MENU_BAR_H, MENU_BG);
	sbp806_draw_text(rgba, w, h, 6u, 6u, "Game", 1u,
	                 u->screen != IJIM_UI_CLOSED ? MENU_SEL : MENU_FG);
	/* bottom hairline under the bar */
	ijim_menu_rect(rgba, w, h, 0, IJIM_MENU_BAR_H - 1u, w, 1u, 0x3a4250u);
	if (u->screen == IJIM_UI_CLOSED)
		return;

	const unsigned pw = IJIM_MENU_PANEL_W < w ? IJIM_MENU_PANEL_W : w;
	ijim_menu_rect(rgba, w, h, 0, IJIM_MENU_BAR_H, pw, h - IJIM_MENU_BAR_H, MENU_BG);
	unsigned y = IJIM_MENU_BAR_H + IJIM_MENU_PAD;
	char buf[160];

	if (u->screen == IJIM_UI_MAIN)
	{
		ijim_menu_row(rgba, w, h, y, "Gamepad settings...", u->hover == 0, NULL); y += IJIM_MENU_ROW_H;
		ijim_menu_row(rgba, w, h, y, "Storage settings...",  u->hover == 1, NULL); y += IJIM_MENU_ROW_H;
		for (int s = 0; s < 4; s++)
		{
			const int mult = (s == 0) ? IJIM_SPEED_1X : (s == 1) ? IJIM_SPEED_2X
			           : (s == 2) ? IJIM_SPEED_4X : IJIM_SPEED_UNLIMITED;
			snprintf(buf, sizeof buf, "Emulation speed: %s", ijim_speed_label(mult));
			ijim_menu_row(rgba, w, h, y, buf, u->hover == s + 2,
			              ctx->speed == mult ? "> " : "   ");
			y += IJIM_MENU_ROW_H;
		}
		ijim_menu_row(rgba, w, h, y,
		              ctx->fullscreen ? "Disable full screen (F11)"
		                              : "Enable full screen (F11)",
		              u->hover == 6, NULL); y += IJIM_MENU_ROW_H;
		ijim_menu_row(rgba, w, h, y, "Exit", u->hover == 7, NULL);
		return;
	}

	if (u->screen == IJIM_UI_GAMEPAD)
	{
		ijim_menu_row(rgba, w, h, y, "Device: Keyboard",
		              u->hover == 0,
		              ctx->bind && ctx->bind->device == IJIM_DEV_KEYBOARD ? "> " : "   ");
		y += IJIM_MENU_ROW_H;
		ijim_menu_row(rgba, w, h, y, "Device: Gamepad",
		              u->hover == 1,
		              ctx->bind && ctx->bind->device == IJIM_DEV_GAMEPAD ? "> " : "   ");
		y += IJIM_MENU_ROW_H;
		for (int a = 0; a < IJIM_ACT_COUNT; a++)
		{
			char row[128];
			char desc[64] = "--";
			if (ctx->bind)
				ijim_bind_describe(&ctx->bind->b[a], desc, sizeof desc);
			snprintf(row, sizeof row, "%-6s %s", ijim_bind_action_name(a), desc);
			ijim_menu_row(rgba, w, h, y, row, u->hover == a + 2,
			              u->capture_act == a ? "> " : "   ");
			y += IJIM_MENU_ROW_H;
		}
		if (u->capture_act >= 0)
		{
			snprintf(buf, sizeof buf, "PRESS KEY OR PAD BUTTON FOR %s (ESC CANCELS)",
			         ijim_bind_action_name(u->capture_act));
			sbp806_draw_text(rgba, w, h, IJIM_MENU_PAD + 2u, y + 4u, buf, 1u, MENU_WARN);
			y += IJIM_MENU_ROW_H;
		}
		ijim_menu_row(rgba, w, h, y, "< Back", u->hover == 2 + IJIM_ACT_COUNT, NULL);
		return;
	}

	/* IJIM_UI_STORAGE */
	{
		char cur[560];
		snprintf(cur, sizeof cur, "Current: %s",
		         ctx->eep_path && ctx->eep_path[0] ? ctx->eep_path : "(none)");
		ijim_menu_row(rgba, w, h, y, cur, 0, NULL); y += IJIM_MENU_ROW_H;
		char fld[560];
		snprintf(fld, sizeof fld, "New dir: %s%s",
		         u->path_buf[0] ? u->path_buf : "(type path)",
		         u->path_edit ? "_" : "");
		ijim_menu_row(rgba, w, h, y, fld, u->hover == 1,
		              u->path_edit ? "> " : "   "); y += IJIM_MENU_ROW_H;
		ijim_menu_row(rgba, w, h, y, "ENTER saves - applies next save/load",
		              u->hover == 2, NULL); y += IJIM_MENU_ROW_H;
		ijim_menu_row(rgba, w, h, y, "< Back", u->hover == 3, NULL);
	}
}

#ifdef __cplusplus
}
#endif

#endif /* IJIM_MENU_UI_LAW_H */
