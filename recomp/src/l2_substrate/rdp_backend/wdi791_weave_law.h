/* wdi791_weave_law.h — [weaveDeinterlaceDefaultWDI791] PURE encoding of the
 * WEAVE (full-resolution temporal deinterlace) presentation policy applied in
 * effective-SERRATE mode, REPLACING the [fieldPresentBobFPB786] bob as the
 * shipped default by OWNER DIRECTIVE 2026-12-03 ("make weaveDeinterlacing=true
 * the default").
 *
 * Rule: on a PAIRED consecutive serrate present (same latched VI
 * CONTROL/WIDTH + flipped fresh parity — proven by the pairing gate below,
 * fed by the coalescer-grade guest state and the FPB parity carrier), the
 * display takes its-parity rows from THIS field's real painted content and
 * every opposite-parity row from the PRIOR PRESENTED FIELD's real painted
 * content at the IDENTICAL buffer-row coordinate (aligned serrate canvases:
 * identical CONTROL/WIDTH => identical vi_scale geometry, so row r spatially
 * denotes the same progressive line both fields; the framebuffer ORIGIN is
 * deliberately NOT consulted — see the gate law below). No row is ever
 * blanked and no content is ever invented: every source row was the FRESH
 * painted row of the field it comes from.
 * Unpaired frames (first serrate field after a scene/video-mode change,
 * parity non-flip) fall back to the FPB bob (same-block partner duplicate)
 * — never blank, never invented.
 *
 * Ares reference mechanism (READ-ONLY semantic sources, copied NOTHING):
 * ares n64/vulkan/vulkan.cpp scanoutAsync :181-182 sets
 *   options.blend_previous_frame = weaveDeinterlacing;
 *   options.upscale_deinterlacing = !weaveDeinterlacing;
 * and n64/system/system.cpp:33 names the option "Weave Deinterlacing" (their
 * default false; OURS becomes true by owner order). Ares' own per-field row
 * parity filter is n64/vi/vi.cpp:195,:213 `(dy & 1) == !io.field`. We perform
 * the equivalent weave OURSELVES at presentation finalization (our WSI presents
 * untagged progressive frames, per the FPB786 law-header law) using an
 * explicitly retained prior-field texture instead of trusting only the vendored
 * VI-stage alpha-0 carry (parallel-rdp@1cecd04 video_interface.cpp:920-993), so
 * pairing is proven by OUR state and the identical mechanics apply to the two
 * CPU readback finalizers.
 *
 * Progressive (non-serrate) presentation stays BIT-IDENTICAL untouched:
 * callers arm this ONLY under effective serrate with an attested VI word-4
 * value, exactly the FPB786 arming law (fpb786_bob_law.h). The fresh-parity
 * anchor is ijim_fpb786_fresh_row_parity(); this header NEVER re-derives it. */
#ifndef IJIM_WDI791_WEAVE_LAW_H
#define IJIM_WDI791_WEAVE_LAW_H

/* Presentation policy selector (env IJIM_DEINT_MODE; read site + knobs-style
 * documentation in rdp_be_impl.cpp :: wdi791_deint_mode()). WEAVE is the
 * compiled-in shipped default (Zero-Knob Direct Cure default: no env set =>
 * WEAVE). BOB selects the retired-as-default FPB786 posture. */
enum {
	WDI791_MODE_WEAVE = 0,
	WDI791_MODE_BOB   = 1
};

/* Parse the env literal. recognized (nullable) receives 0 iff v is a
 * NON-EMPTY unrecognized value; the returned mode is then still the shipped
 * default WEAVE (loud-at-read-site disclosure is the caller's job). */
static inline int wdi791_mode_parse(const char *v, int *recognized)
{
	if (recognized != 0)
		*recognized = 1;
	if (v == 0 || v[0] == '\0')
		return WDI791_MODE_WEAVE;          /* no env => shipped default       */
	if (v[0] == 'b' && v[1] == 'o' && v[2] == 'b' && v[3] == '\0')
		return WDI791_MODE_BOB;
	if (v[0] == 'w' && v[1] == 'e' && v[2] == 'a' && v[3] == 'v' &&
	    v[4] == 'e' && v[5] == '\0')
		return WDI791_MODE_WEAVE;
	if (recognized != 0)
		*recognized = 0;
	return WDI791_MODE_WEAVE;              /* unknown => shipped default      */
}

/* One retained serrate present, as the pairing gate remembers it. w/h are
 * AUDIT ONLY (0 = canvas dims not yet known at submit-time record sites); the
 * pixel-consuming sites enforce real canvas-dimension equality themselves. */
typedef struct {
	int      valid;
	int      parity;            /* fresh-row parity of THAT field (FPB carrier) */
	unsigned w, h;              /* presented canvas dims (audit; 0 = unknown)  */
	unsigned origin;            /* latched VI_ORIGIN bytes                     */
	unsigned control;           /* latched VI_CONTROL word                     */
	unsigned width;             /* latched VI_WIDTH px                         */
	unsigned origin2;           /* origin TWO presents back (audit only)       */
	int      valid2;            /* origin2 refers to a real recorded present   */
} wdi791_prev_field_t;

/* PAIRING GATE [interlaceGateFix 2026-12-09, owner-approved fix 1]:
 * weave is permitted when the previous serrate field carries flipped fresh
 * parity AND identical latched CONTROL/WIDTH (identical vi_scale
 * row-to-source mapping, so row r denotes the same progressive line in both
 * fields). The framebuffer ORIGIN is NOT consulted: ares' weave posture
 * (n64/vulkan/vulkan.cpp:181-182, blend_previous_frame =
 * weaveDeinterlacing) never consults origins either, and the pre-fix origin
 * clauses (equality / +/- one row_bytes pitch / proven A/B cycle) were
 * measured to flap weave<->bob on essentially every field in rotating-origin
 * regimes (interlace hunt: 453 of 460 simulated bobs were origin-change
 * failures, predominantly length-1 dwells; presented tally bob=743/3260 =
 * 22.8% on the owner's session). The `origin` and `row_bytes` parameters are
 * retained for signature compatibility with existing callers and are
 * deliberately unused; prev->origin/origin2 remain audit records only.
 * Parity non-flip, video-mode (CONTROL/WIDTH) change, or absence of a
 * previous armed field => 0 (caller bob-falls-back; first field correctly
 * bobs: there is nothing to weave with). */
static inline int wdi791_pair_gate(const wdi791_prev_field_t *prev,
                                   int fresh_parity, unsigned origin,
                                   unsigned control, unsigned width,
                                   unsigned row_bytes)
{
	(void)origin;                            /* audit only: never consulted   */
	(void)row_bytes;                         /* audit only: never consulted   */
	if (prev == 0 || !prev->valid)
		return 0;                            /* first serrate field: no pair   */
	if (prev->parity == fresh_parity)
		return 0;                            /* parity must flip               */
	if (prev->control != control || prev->width != width)
		return 0;                            /* video mode must be identical   */
	return 1;                                /* flipped parity + same mode     */
}

/* Final policy bit: WEAVE posture only when the selected mode is WEAVE and the
 * pairing gate proved this field pairs with its retained predecessor.
 * 0 => caller applies the FPB bob row map (structural fallback). */
static inline int wdi791_use_weave(int mode, int paired)
{
	return mode == WDI791_MODE_WEAVE && paired != 0;
}

/* WEAVE row map, prior-field texture side.
 * [wsiFieldPhaseAlignmentFPW805] PHASE CORRECTION (was identity). The two
 * serrate fields of the live content class are displayed HALF A LINE out of
 * phase: consecutive fields' VI v_start differs by 2 units = one doubled
 * raster row (retail witness: copyright era vstart 35/37, title-menu era
 * 51/53, both delta 2). In the doubled-vstart vi_scale convention that half-
 * line means the PRIOR field's buffer row r denotes the progressive line the
 * CURRENT field shows at row r^1 -- NOT row r. The pre-fix identity map
 * therefore placed the temporal partner one row off, producing the owner-
 * visible odd/even scanline horizontal zigzag (measured: pre-fix woven
 * frame == golden with every even/odd row pair swapped, SAD 0.00 vs 32.58
 * identity). The phase-matched prior row is r ^ 1.
 * Callers must only invoke for 0 <= r < h with even h (both serrate canvases
 * 480/576 qualify). */
static inline int wdi791_weave_prev_row(int r, unsigned h)
{
	(void)h;
	return r ^ 1;                       /* half-line phase: partner is r^1  */
}

/* Side bit of the composite: nonzero => this display row comes from the PRIOR
 * field's texture (sampled at wdi791_weave_prev_row(r)=r^1); zero => from
 * THIS field's texture (also sampled at row r^1, its own fresh partner row).
 * [wsiFieldPhaseAlignmentFPW805] INVERTED vs the pre-fix split: with the
 * half-line phase, the CURRENT field's own-parity dest rows are filled from
 * the PRIOR field's fresh row r^1, and the other-parity dest rows from THIS
 * field's own fresh row r^1. Both consumed rows are FRESH rows of their
 * source field (dest own-parity r reads prior[r^1] whose parity == the prior
 * field's fresh parity; dest other-parity r reads cur[r^1] whose parity ==
 * this field's fresh parity), so no discarded row is ever consumed. */
static inline int wdi791_weave_from_prev(int r, int fresh_parity)
{
	return ((unsigned)r & 1u) == (unsigned)(fresh_parity & 1);
}

#endif /* IJIM_WDI791_WEAVE_LAW_H */
