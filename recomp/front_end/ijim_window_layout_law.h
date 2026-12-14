/* ijim_window_layout_law.h — [ownerUiRegressionFixOUR832] PURE WINDOW-LAYOUT
 * LAW: the owner-facing window is THREE DISJOINT VERTICAL REGIONS, each band
 * owning its own pixels:
 *
 *   rows [0, bar)                 MENU BAR band      (menu raster, owner chrome)
 *   rows [bar, bar+drop)          DROPDOWN band      (open menu panel ONLY;
 *                                                     drop==0 while closed)
 *   rows [bar+drop, H-strip)      GAME viewport      (N64 image, deinterlaced)
 *   rows [H-strip, H)             STATS band         (SBP806 strip raster)
 *
 * OWNER DIRECTIVE 2026-12-04 (OUR832, verbatim): "I don't want it drawn as an
 * overlay, I want it as part of the window like a window menu" + "Same thing
 * for the stats, they shouldn't be an overlay, but a menu" + dispatch law
 * "three disjoint vertical regions that each own their own pixels: the game
 * image must NEVER be covered by UI pixels". This header REPLACES the
 * [ownerMenuUiOUM829] "reserved top band + OPAQUE dropdown drawn OVER the game
 * image rows" mechanism (owner-rejected): here the game viewport is INSET by
 * exactly the menu+dropdown band heights, so no UI pixel can ever land on a
 * game pixel, and the N64 image is fitted UNIFORM-SCALE (letterboxed) inside
 * its band so it is never squashed either.
 *
 * The live pumps (Xlib menu_handle_button/motion, SDL drain_events) and BOTH
 * WSI present finalizers (fast-interactive render worker + plain-WSI tail)
 * derive every band rect and the game blit rect from THIS header, so draw
 * geometry and hit-test geometry can never disagree (single source of truth).
 *
 * Zero Vulkan/SDL/X11: pure arithmetic. Pinned by
 * tests/test_owner_ui_layout_our832.c (disjoint-region invariant, owned-pixel
 * bands, letterbox aspect law, nearest-sampler law, click-to-open state
 * machine). Host-only chrome: NO guest cell observes any value here. */
#ifndef IJIM_WINDOW_LAYOUT_LAW_H
#define IJIM_WINDOW_LAYOUT_LAW_H

#ifdef __cplusplus
extern "C" {
#endif

/* One vertical band: [y, y+h) rows, full window width. h==0 => band absent. */
typedef struct ijim_layout_band
{
	int y;
	unsigned h;
} ijim_layout_band;

typedef struct ijim_window_layout
{
	unsigned valid;             /* 0 => degenerate: chrome bows out entirely   */
	unsigned win_w, win_h;      /* window / swapchain extent                   */
	ijim_layout_band bar;       /* menu bar band                               */
	ijim_layout_band drop;      /* dropdown band (h=0 while the menu is closed)*/
	ijim_layout_band game;      /* game viewport band — NEVER overlaps a UI band */
	ijim_layout_band strip;     /* status strip band (h=0 when the strip is off)*/
} ijim_window_layout;

/* Compute the layout. bar_h/drop_h/strip_h are the ACTIVE band heights (0 =>
 * that band is absent: menu inactive / dropdown closed / strip inactive).
 * DEGENERATE LAW: if the three chrome bands leave no room for a game band
 * (bar+drop+strip >= win_h), valid=0 and the caller bows out ALL chrome — the
 * game fills the whole window exactly as the pre-chrome era did (same honest
 * degradation idiom the OUM829/SBP806 sites already used for degenerate
 * extents). Otherwise the four bands are exactly as ordered above and the
 * disjointness invariant holds by construction:
 *   game.y >= bar.y+bar.h + drop.y+drop.h
 *   game.y+game.h <= strip.y  (strip.y == win_h when strip_h==0)
 */
static inline ijim_window_layout ijim_layout_compute(unsigned win_w,
                                                     unsigned win_h,
                                                     unsigned bar_h,
                                                     unsigned drop_h,
                                                     unsigned strip_h)
{
	ijim_window_layout L;
	L.win_w = win_w;
	L.win_h = win_h;
	const unsigned need = bar_h + drop_h + strip_h;
	if (win_w == 0u || win_h == 0u || need >= win_h)
	{
		L.valid = 0u;
		ijim_layout_band z = { 0, 0u };
		L.bar = z; L.drop = z; L.strip = z;
		L.game.y = 0;
		L.game.h = win_h;      /* full-window game: pre-chrome posture */
		return L;
	}
	L.valid = 1u;
	L.bar.y = 0;
	L.bar.h = bar_h;
	L.drop.y = (int)bar_h;
	L.drop.h = drop_h;
	L.game.y = (int)(bar_h + drop_h);
	L.game.h = win_h - need;
	L.strip.y = (int)(win_h - strip_h);
	L.strip.h = strip_h;
	return L;
}

/* UNIFORM-SCALE centered fit of a tw x th texture inside a vw x vh viewport
 * (the letterbox law): aspect is preserved exactly, so the N64 image is never
 * squashed; the destination rect is centered, leaving neutral (swapchain
 * clear-black) bars on the two fitted-out sides. Returns 1 and writes the dest
 * rect; returns 0 only for degenerate zero extents (caller skips the blit).
 * The common shipped case — viewport aspect == texture aspect (640x480 band,
 * 640x480 canvas) — yields the EXACT viewport rect (ox=oy=0, ow=vw, oh=vh):
 * byte-identical blit geometry to the pre-OUR832 sites. */
static inline int ijim_layout_fit(unsigned vw, unsigned vh,
                                  unsigned tw, unsigned th,
                                  int *ox, int *oy, unsigned *ow, unsigned *oh)
{
	if (vw == 0u || vh == 0u || tw == 0u || th == 0u)
		return 0;
	const double sx = (double)vw / (double)tw;
	const double sy = (double)vh / (double)th;
	const double s = (sx < sy) ? sx : sy;
	unsigned w = (unsigned)((double)tw * s + 0.5);
	unsigned h = (unsigned)((double)th * s + 0.5);
	if (w > vw) w = vw;             /* fp-epsilon clamps: never exceed viewport */
	if (h > vh) h = vh;
	if (w == 0u) w = 1u;
	if (h == 0u) h = 1u;
	if (ox) *ox = (int)((vw - w) / 2u);
	if (oy) *oy = (int)((vh - h) / 2u);
	if (ow) *ow = w;
	if (oh) *oh = h;
	return 1;
}

/* SAMPLER LAW for the game blit. The FPB/WDI deinterlace fragment programs are
 * ROW-EXACT compositors (each dest row samples one named source row at an
 * exact texel-center coordinate): under an exact 1:1 blit LinearClamp and
 * NearestClamp agree to fp epsilon (the shipped Linear posture stays), but
 * under ANY non-1:1 (letterbox/resize) fit bilinear filtering would smear
 * neighboring parity rows into the woven result. So: deinterlace blob active
 * AND the fitted blit rect differs from the texture => NearestClamp; otherwise
 * the shipped sampler posture is untouched. */
static inline int ijim_layout_need_nearest(int deint_blob_active,
                                           unsigned ow, unsigned oh,
                                           unsigned tw, unsigned th)
{
	return deint_blob_active != 0 && ow != 0u &&
	       (ow != tw || oh != th);
}

#ifdef __cplusplus
}
#endif

#endif /* IJIM_WINDOW_LAYOUT_LAW_H */
