/* ijim_xwin_child_layout_law.h — [nativeX11MenusNXM834] PURE CHILD-WINDOW
 * LAYOUT LAW. The owner-facing top-level frame is a pure container hosting
 * THREE REAL X11 CHILD WINDOWS (owner directive 2026-12-04, verbatim: "We did
 * the menus wrong, we didn't use x windows to build the menus, they are still
 * rendered as part of the view port."):
 *
 *   top-level frame (container; NO Vulkan surface)
 *    ├── menu bar window   (real X11 Window, own XID, own expose/mouse events)
 *    ├── game window       (Vulkan swapchain surface lives HERE)
 *    └── stats bar window  (real X11 Window, own XID)
 *
 * The three child rects are derived from the SAME disjoint-band law as
 * ijim_window_layout_law.h (OUR832), so the geometry can never disagree with
 * the hit-test/present law:
 *   menu  rect = [bar band][dropdown band]   (dropdown INSETS the game, never
 *                                             covers it — the menu window
 *                                             grows downward when open)
 *   game  rect = game viewport band          (the swapchain extent)
 *   stats rect = strip band
 * DEGENERATE LAW (identical to ijim_layout_compute): if the chrome bands leave
 * no room for a game band, valid=0 and the chrome bows out — menu/stats become
 * zero-height and the game window fills the frame (pre-chrome posture).
 *
 * Zero X11/Vulkan/SDL: pure arithmetic. Pinned by
 * tests/test_xwin_child_layout_nxm834.c (disjointness + full-coverage +
 * degenerate bow-out). Host-only chrome: NO guest cell observes any value
 * here. */
#ifndef IJIM_XWIN_CHILD_LAYOUT_LAW_H
#define IJIM_XWIN_CHILD_LAYOUT_LAW_H

#include "ijim_window_layout_law.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One child window rect in TOP-LEVEL client space. */
typedef struct ijim_xwin_child_rect
{
	int x;
	int y;
	unsigned w;
	unsigned h;
} ijim_xwin_child_rect;

typedef struct ijim_xwin_child_layout
{
	unsigned valid;                  /* 0 => degenerate: chrome bows out      */
	ijim_xwin_child_rect menu;       /* menu bar (+ open dropdown) window     */
	ijim_xwin_child_rect game;       /* game window: the Vulkan surface       */
	ijim_xwin_child_rect stats;      /* stats bar window                      */
} ijim_xwin_child_layout;

/* Compute the three child rects for a top-level frame of win_w x win_h with
 * ACTIVE chrome band heights bar_h/drop_h/strip_h (0 => that band absent).
 * The menu window spans bar+drop rows (the dropdown lives INSIDE the menu
 * window — the brief's tree has exactly three children); the game window is
 * the layout's game band; the stats window is the strip band. DISJOINTNESS +
 * FULL COVERAGE hold by construction whenever valid==1:
 *   menu.y+menu.h == game.y  &&  game.y+game.h == stats.y  &&
 *   stats.y+stats.h == win_h. */
static inline ijim_xwin_child_layout
ijim_xwin_children_compute(unsigned win_w, unsigned win_h,
                           unsigned bar_h, unsigned drop_h, unsigned strip_h)
{
	ijim_xwin_child_layout C;
	const ijim_window_layout L =
	    ijim_layout_compute(win_w, win_h, bar_h, drop_h, strip_h);
	C.valid = L.valid;
	if (!L.valid)
	{
		/* Degenerate: chrome bows out; the game window fills the frame. */
		ijim_xwin_child_rect z = { 0, 0, win_w, 0u };
		C.menu = z;
		C.stats = z;
		C.game.x = 0;
		C.game.y = 0;
		C.game.w = win_w;
		C.game.h = win_h;
		return C;
	}
	C.menu.x = 0;
	C.menu.y = 0;
	C.menu.w = win_w;
	C.menu.h = L.bar.h + L.drop.h;
	C.game.x = 0;
	C.game.y = L.game.y;
	C.game.w = win_w;
	C.game.h = L.game.h;
	C.stats.x = 0;
	C.stats.y = L.strip.y;
	C.stats.w = win_w;
	C.stats.h = L.strip.h;
	return C;
}

#ifdef __cplusplus
}
#endif

#endif /* IJIM_XWIN_CHILD_LAYOUT_LAW_H */
