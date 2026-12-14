/* sbp806_strip_law.h — [statusBarPresentSBP806] PURE LAW HEADER for the thin
 * host-side STATUS STRIP presented beneath the rendered game inside the engine
 * window (owner comfort feature 2026-12-03: "a thin bottom row below the
 * rendered game with all the stats"). Header-only + stdlib-only (like
 * wdi791_weave_law.h / fpb786_bob_law.h): compiles into BOTH the C++ backend
 * and the C unit test tests/test_sbp806_strip_law.c. Zero Vulkan, zero SDL/X11,
 * zero guest state: gate truth table, rate rings, metric formatter, lane-
 * authored bitmap font, and CPU rasterizer only.
 *
 * HONESTY LAW (dispatch brief): every printed number must originate from a
 * real counter. Segment contract, each labeled WITH its units:
 *   HOST-FPS <n.n>      swapchain end_frame() completions per host wall second
 *                       (rolling trailing ~1 s ring). NOT labelled "GAME".
 *   VI/S     <n.n>      scanout_common display-feed entries per host second
 *                       (the SAME cadence source the [vtb783] title ticker's
 *                       VI/s segment estimates; coalesced fields count here
 *                       but not in HOST-FPS — that difference IS the truth
 *                       the owner asked to see next to each other).
 *   FIELD    f<N>       current field index (same operand play566/[vtb783]
 *                       print — never this strip's own tally).
 *   DEINT    {WEAVE|BOB|RAW|PROG} classification recorded at the LAST present
 *                       finalizer + running tallies W<n>/B<n>/P<n> read from
 *                       the [wdi802]-era atomics g_wdi791_weave_frames /
 *                       g_fpb786_frames / passthrough = serrate_presents -
 *                       weave - bob clamped at 0 (identical formula to the
 *                       Wdi802Tally exit witness).
 *   TURBO    {ON|OFF}   g_turbo_runtime ([turboHotkeyTHK789] F8 hotkey state).
 *   WIN      <WxH>      actual swapchain extent incl. the strip band (chrome
 *                       geometry disclosure; e.g. 640x502 with STRIP_PX=22).
 *
 * SIMULATED-CLOCK LAW: host wall-clock feeds THIS HOST CHROME TEXT ONLY, same
 * declared exception family as [vtb783]; no guest cell, pacing decision, or
 * simulation input observes any value computed here.
 * SYNTHETIC CLASS DECLARATION: the bitmap font below is lane-authored host UI
 * chrome (approved synthetic class); it renders NO fabricated values — glyph
 * shapes are static art, all digits/letters come from live counters via the
 * caller. */
#ifndef IJIM_SBP806_STRIP_LAW_H
#define IJIM_SBP806_STRIP_LAW_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- geometry ---------------------------------------------------------- */
#define SBP806_STRIP_PX        22u  /* band height inside window (brief ~18-24) */
#define SBP806_TEXT_X0         4u   /* left margin px at scale 1                */
#define SBP806_GLYPH_W         5u
#define SBP806_GLYPH_H         7u
#define SBP806_MAX_CHARS       96u
#define SBP806_RATE_MIN_SPAN_NS 1000000000ull /* trailing window target ~1 s    */
#define SBP806_REFRESH_MIN_NS   250000000ull  /* compose at most ~4 Hz          */
#define SBP806_RING_N           20u           /* (t,count) samples per ring     */

/* Deinterlacer classification recorded by the two present finalizers. */
enum sbp806_deint_kind {
	SBP806_DEINT_PROG = 0,   /* progressive frame: nothing to deinterlace      */
	SBP806_DEINT_WEAVE = 1,  /* wdi791 paired-weave program drew this present  */
	SBP806_DEINT_BOB = 2,    /* fpb786 bob program drew this present           */
	SBP806_DEINT_RAW = 3     /* effective-serrate present reached NEITHER      */
};
static inline const char *sbp806_deint_name(int k)
{
	switch (k)
	{
	case SBP806_DEINT_WEAVE: return "WEAVE";
	case SBP806_DEINT_BOB:   return "BOB";
	case SBP806_DEINT_RAW:   return "RAW";
	default:                 return "PROG";
	}
}

/* ---- enable gate truth table -------------------------------------------
 * ACTIVE iff ALL hold: env IJIM_STATUSBAR != "0" (default ON), capture posture
 * NOT armed (IJIM_FIELDCAPI228_DIR unset/empty — presented-window pixels are
 * sibling lanes' acceptance evidence; strip never contaminates a capturable
 * content run), and the interactive SHIP POSTURE is requested. MEASURED
 * ORDERING FACT 2026-12-03 (tickcap leg): RDP arm_wsi runs BEFORE
 * play566_arm_if_requested inside main(), so the caller feeds the SAME
 * pre-window env predicate that arms play566 (IJIM_PLAY566_INTERACTIVE
 * non-empty/non-"0", play566_interact.c:795) OR an already-set
 * st.fast_interactive; windowless/verification legs never export it =>
 * byte-identical to pre-lane by construction. Window height provisioning and
 * all draw behaviour flow from this ONE verdict, so they can never disagree.
 * Note play566 itself REFUSES arming under IJIM_FIELDCAPI228_DIR, making the
 * capture bit defence-in-depth against future combined postures. Escape-family: diagnostic-class
 * dbg_noguard=1 (env IJIM_DBG_SBP806_NOGUARD, D-class probe ONLY): bypasses
 * THE CAPTURE GUARD ALONE, for the positive-control leg that must prove the
 * guard does real work. Never bypassable together with STATUSBAR=0.        */
enum sbp806_inert_reason {
	SBP806_ACTIVE            = 0,
	SBP806_INERT_OPTOUT      = 1 << 0, /* IJIM_STATUSBAR=0                   */
	SBP806_INERT_CAPTURE     = 1 << 1, /* fieldcap posture armed             */
	SBP806_INERT_NOT_SHIP    = 1 << 2  /* not the fast_interactive ship path */
};
static inline int sbp806_gate_decide(int statusbar_says_off, int capture_armed,
                                     int fast_interactive, int dbg_noguard)
{
	int r = SBP806_ACTIVE;
	if (statusbar_says_off)
		r |= SBP806_INERT_OPTOUT;
	if (capture_armed && !dbg_noguard)
		r |= SBP806_INERT_CAPTURE;
	if (!fast_interactive)
		r |= SBP806_INERT_NOT_SHIP;
	return r;
}

/* ---- rolling rate ring (host wall-clock ns + monotonic counter) --------
 * Pure C, deterministic. push() appends; rate_trailing() picks the oldest
 * sample whose span reaches >= MIN_SPAN when possible (else the oldest held)
 * and returns count/sec over [oldest, newest]. Fewer than 2 samples => 0.  */
typedef struct sbp806_rate_ring
{
	uint64_t t_ns[SBP806_RING_N];
	uint64_t c[SBP806_RING_N];
	unsigned n;       /* total pushes (wrapping index derived)               */
} sbp806_rate_ring;

static inline void sbp806_ring_push(sbp806_rate_ring *r, uint64_t t_ns, uint64_t c)
{
	unsigned i = r->n % SBP806_RING_N;
	r->t_ns[i] = t_ns;
	r->c[i] = c;
	r->n++;
}

static inline double sbp806_ring_rate(const sbp806_rate_ring *r)
{
	const unsigned held = r->n < SBP806_RING_N ? r->n : SBP806_RING_N;
	if (held < 2u)
		return 0.0;
	const unsigned newest_i = (r->n - 1u) % SBP806_RING_N;
	const uint64_t tn = r->t_ns[newest_i], cn = r->c[newest_i];
	/* Smallest trailing window whose span reaches the ~1 s target; if the
	 * whole held history is still short of it, honestly use all of it. */
	unsigned pick_i = (r->n - held) % SBP806_RING_N;      /* fallback: all    */
	for (unsigned k = 2u; k <= held; k++)                 /* newest-pairward  */
	{
		const unsigned i = (r->n - k) % SBP806_RING_N;
		if (tn - r->t_ns[i] >= SBP806_RATE_MIN_SPAN_NS)
		{
			pick_i = i;                                   /* smallest fit     */
			break;
		}
	}
	const uint64_t dt = tn - r->t_ns[pick_i];
	if (dt == 0ull)
		return 0.0;
	const uint64_t dc = cn >= r->c[pick_i] ? cn - r->c[pick_i] : 0ull;
	return (double)dc * 1e9 / (double)dt;
}

/* ---- lane-authored bitmap font: printable ASCII 5x7, bit4=leftmost ------
 * Authored by this lane for host UI chrome (no upstream/retail provenance).
 * Lowercase letters index to their uppercase glyphs (dashboard small-caps). */
static const uint8_t sbp806_font5x7[95][SBP806_GLYPH_H] = {
	{0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* ' ' */
	{0x04,0x04,0x04,0x04,0x04,0x00,0x04}, /* '!' */
	{0x0A,0x0A,0x0A,0x00,0x00,0x00,0x00}, /* '"' */
	{0x0A,0x0A,0x1F,0x0A,0x1F,0x0A,0x0A}, /* '#' */
	{0x04,0x0F,0x14,0x0C,0x02,0x1E,0x04}, /* '$' */
	{0x18,0x19,0x02,0x04,0x08,0x13,0x03}, /* '%' */
	{0x0C,0x12,0x14,0x08,0x15,0x12,0x0D}, /* '&' */
	{0x04,0x04,0x00,0x00,0x00,0x00,0x00}, /* '\''*/
	{0x02,0x04,0x08,0x08,0x08,0x04,0x02}, /* '(' */
	{0x08,0x04,0x02,0x02,0x02,0x04,0x08}, /* ')' */
	{0x00,0x04,0x15,0x0E,0x15,0x04,0x00}, /* '*' */
	{0x00,0x04,0x04,0x1F,0x04,0x04,0x00}, /* '+' */
	{0x00,0x00,0x00,0x00,0x00,0x04,0x08}, /* ',' */
	{0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, /* '-' */
	{0x00,0x00,0x00,0x00,0x00,0x00,0x04}, /* '.' */
	{0x01,0x01,0x02,0x04,0x08,0x10,0x10}, /* '/' */
	{0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, /* '0' */
	{0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, /* '1' */
	{0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}, /* '2' */
	{0x1F,0x02,0x04,0x02,0x01,0x11,0x0E}, /* '3' */
	{0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, /* '4' */
	{0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, /* '5' */
	{0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, /* '6' */
	{0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, /* '7' */
	{0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, /* '8' */
	{0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}, /* '9' */
	{0x00,0x04,0x00,0x00,0x04,0x00,0x00}, /* ':' */
	{0x00,0x04,0x00,0x00,0x04,0x04,0x08}, /* ';' */
	{0x02,0x04,0x08,0x10,0x08,0x04,0x02}, /* '<' */
	{0x00,0x00,0x1F,0x00,0x1F,0x00,0x00}, /* '=' */
	{0x08,0x04,0x02,0x01,0x02,0x04,0x08}, /* '>' */
	{0x0E,0x11,0x01,0x02,0x04,0x00,0x04}, /* '?' */
	{0x0E,0x11,0x15,0x15,0x17,0x10,0x0E}, /* '@' */
	{0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, /* 'A' */
	{0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, /* 'B' */
	{0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, /* 'C' */
	{0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}, /* 'D' */
	{0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, /* 'E' */
	{0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, /* 'F' */
	{0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, /* 'G' */
	{0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, /* 'H' */
	{0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, /* 'I' */
	{0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, /* 'J' */
	{0x11,0x12,0x14,0x18,0x14,0x12,0x11}, /* 'K' */
	{0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, /* 'L' */
	{0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, /* 'M' */
	{0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* 'N' */
	{0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, /* 'O' */
	{0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, /* 'P' */
	{0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, /* 'Q' */
	{0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, /* 'R' */
	{0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, /* 'S' */
	{0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, /* 'T' */
	{0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, /* 'U' */
	{0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, /* 'V' */
	{0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, /* 'W' */
	{0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, /* 'X' */
	{0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, /* 'Y' */
	{0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, /* 'Z' */
	{0x0E,0x08,0x08,0x08,0x08,0x08,0x0E}, /* '[' */
	{0x10,0x10,0x08,0x04,0x02,0x01,0x01}, /* '\\'*/
	{0x0E,0x02,0x02,0x02,0x02,0x02,0x0E}, /* ']' */
	{0x04,0x0A,0x11,0x00,0x00,0x00,0x00}, /* '^' */
	{0x00,0x00,0x00,0x00,0x00,0x00,0x1F}, /* '_' */
	{0x08,0x04,0x02,0x00,0x00,0x00,0x00}, /* '`' */
	{0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, /* 'a'->A */
	{0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, /* 'b'->B */
	{0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, /* 'c'->C */
	{0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}, /* 'd'->D */
	{0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, /* 'e'->E */
	{0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, /* 'f'->F */
	{0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, /* 'g'->G */
	{0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, /* 'h'->H */
	{0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, /* 'i'->I */
	{0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, /* 'j'->J */
	{0x11,0x12,0x14,0x18,0x14,0x12,0x11}, /* 'k'->K */
	{0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, /* 'l'->L */
	{0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, /* 'm'->M */
	{0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* 'n'->N */
	{0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, /* 'o'->O */
	{0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, /* 'p'->P */
	{0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, /* 'q'->Q */
	{0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, /* 'r'->R */
	{0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, /* 's'->S */
	{0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, /* 't'->T */
	{0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, /* 'u'->U */
	{0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, /* 'v'->V */
	{0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, /* 'w'->W */
	{0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, /* 'x'->X */
	{0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, /* 'y'->Y */
	{0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, /* 'z'->Z */
	{0x06,0x04,0x04,0x08,0x04,0x04,0x06}, /* '{' */
	{0x04,0x04,0x04,0x04,0x04,0x04,0x04}, /* '|' */
	{0x0C,0x04,0x04,0x02,0x04,0x04,0x0C}, /* '}' */
	{0x00,0x00,0x08,0x15,0x02,0x00,0x00}  /* '~' */
};

/* Map a byte to its font row index; unsupported bytes render as '-'. */
static inline int sbp806_glyph_index(unsigned char ch)
{
	if (ch >= 'a' && ch <= 'z')
		ch = (unsigned char)(ch - ('a' - 'A'));
	if (ch < 0x20u || ch > 0x7Eu)
		return '-' - 0x20;
	return (int)ch - 0x20;
}

/* ---- metric snapshot + formatter --------------------------------------- */
typedef struct sbp806_metrics
{
	double host_fps;        /* ring-computed presents/sec                    */
	double vi_rate;         /* ring-computed feed entries/sec                */
	uint32_t field;         /* current field index                           */
	int deint_kind;         /* enum sbp806_deint_kind of LAST present        */
	uint64_t weave_presents;/* g_wdi791_weave_frames                         */
	uint64_t bob_presents;  /* g_fpb786_frames                               */
	uint64_t raw_presents;  /* serrate_presents - weave - bob (clamped >=0)  */
	int turbo_on;           /* g_turbo_runtime                               */
	unsigned win_w, win_h;  /* live swapchain extent incl. strip             */
} sbp806_metrics;

/* Format the single dashboard line into buf (NUL-terminated, truncated-safe).
 * Returns total chars written before truncation clamp (capped at len-1).     */
static inline unsigned sbp806_format_line(const sbp806_metrics *m, char *buf, size_t len)
{
	char seg[SBP806_MAX_CHARS + 16];
	const int n = snprintf(seg, sizeof seg,
	    "HOST-FPS %5.1f  VI/S %5.1f  FIELD f%llu  DEINT %s W%llu/B%llu/P%llu  TURBO %s  WIN %ux%u",
	    m->host_fps, m->vi_rate,
	    (unsigned long long)m->field,
	    sbp806_deint_name(m->deint_kind),
	    (unsigned long long)m->weave_presents,
	    (unsigned long long)m->bob_presents,
	    (unsigned long long)m->raw_presents,
	    m->turbo_on ? "ON" : "OFF",
	    m->win_w, m->win_h);
	if (n < 0)
	{
		if (len) buf[0] = '\0';
		return 0;
	}
	size_t got = (size_t)n;
	if (got > SBP806_MAX_CHARS)
		got = SBP806_MAX_CHARS;
	if (len == 0)
		return 0;
	memcpy(buf, seg, got < len - 1 ? got : len - 1);
	buf[got < len - 1 ? got : len - 1] = '\0';
	return (unsigned)(got < len - 1 ? got : len - 1);
}

/* Largest glyph scale in {2,1} whose monospace run of text_len chars fits
 * width w with margins: cell=(GLYPH_W+1)*s, side margins=2*s+2 each.       */
static inline unsigned sbp806_pick_scale(unsigned text_len, unsigned w)
{
	for (unsigned s = 2u; s >= 1u; s--)
	{
		const unsigned cell = (SBP806_GLYPH_W + 1u) * s;
		const unsigned margin = 2u * s + 2u;
		if (text_len <= 0xFFFFFFFFu / (cell + 1u) &&
		    text_len * cell + 2u * margin <= w)
			return s;
		if (s == 1u)
			break;
	}
	return 1u; /* honest overflow: line just clips at the band edge           */
}

/* ---- CPU rasterizer -----------------------------------------------------
 * Band pixel order: row-major, RGBA8, row 0 lands at the TOP of the on-screen
 * band (same orientation law as every scanout image already flowing through
 * the passthrough blit). Colors are packed R,G,B,A byte order.             */
#define SBP806_COL_BG_R 16u
#define SBP806_COL_BG_G 20u
#define SBP806_COL_BG_B 26u
#define SBP806_COL_FG_R 216u
#define SBP806_COL_FG_G 222u
#define SBP806_COL_FG_B 228u
#define SBP806_COL_HI_R 255u  /* TURBO ON accent                             */
#define SBP806_COL_HI_G 176u
#define SBP806_COL_HI_B 0u

static inline void sbp806_fill_bg(uint8_t *rgba, unsigned w, unsigned h, uint32_t rgb)
{
	const size_t n = (size_t)w * h;
	const uint8_t r = (uint8_t)((rgb >> 16) & 0xFFu), g = (uint8_t)((rgb >> 8) & 0xFFu),
	              b = (uint8_t)(rgb & 0xFFu);
	for (size_t i = 0; i < n; i++)
	{
		rgba[i * 4 + 0] = r; rgba[i * 4 + 1] = g;
		rgba[i * 4 + 2] = b; rgba[i * 4 + 3] = 255u;
	}
}

/* Blit one glyph with nearest upscaling by scale s at (x,y) top-left. */
static inline void sbp806_draw_glyph(uint8_t *rgba, unsigned bw, unsigned bh,
                                     unsigned x, unsigned y, int gi, unsigned s,
                                     uint32_t fg_rgb)
{
	const uint8_t fr = (uint8_t)((fg_rgb >> 16) & 0xFFu),
	              fgc = (uint8_t)((fg_rgb >> 8) & 0xFFu),
	              fb = (uint8_t)(fg_rgb & 0xFFu);
	for (unsigned gy = 0; gy < SBP806_GLYPH_H; gy++)
	{
		const uint8_t rowbits = sbp806_font5x7[gi][gy];
		if (!rowbits)
			continue;
		for (unsigned gx = 0; gx < SBP806_GLYPH_W; gx++)
		{
			if (!((rowbits >> (SBP806_GLYPH_W - 1u - gx)) & 1u))
				continue;
			for (unsigned dy = 0; dy < s; dy++)
			{
				const unsigned py = y + gy * s + dy;
				if (py >= bh)
					continue;
				for (unsigned dx = 0; dx < s; dx++)
				{
					const unsigned px = x + gx * s + dx;
					if (px >= bw)
						continue;
					uint8_t *p = rgba + ((size_t)py * bw + px) * 4u;
					p[0] = fr; p[1] = fgc; p[2] = fb; p[3] = 255u;
				}
			}
		}
	}
}

/* Render text horizontally starting at x0 (already margin-adjusted). Clipped. */
static inline void sbp806_draw_text(uint8_t *rgba, unsigned bw, unsigned bh,
                                    unsigned x0, unsigned y0, const char *text,
                                    unsigned s, uint32_t fg_rgb)
{
	const unsigned cell = (SBP806_GLYPH_W + 1u) * s;
	unsigned x = x0;
	for (; *text; text++)
	{
		if (x >= bw)
			break;
		sbp806_draw_glyph(rgba, bw, bh, x, y0, sbp806_glyph_index((unsigned char)*text), s, fg_rgb);
		x += cell;
	}
}

/* Compose a whole band: bg fill + centered dashboard line + amber re-strike
 * over the "TURBO ON" run when turbo is live. Purely deterministic given m. */
static inline void sbp806_compose_band(uint8_t *rgba, unsigned w, unsigned h,
                                       const sbp806_metrics *m)
{
	char line[SBP806_MAX_CHARS + 1];
	const unsigned len = sbp806_format_line(m, line, sizeof line);
	const unsigned s = sbp806_pick_scale(len ? len : 1u, w);
	sbp806_fill_bg(rgba, w, h, (SBP806_COL_BG_R << 16) | (SBP806_COL_BG_G << 8) | SBP806_COL_BG_B);
	const unsigned th = SBP806_GLYPH_H * s;
	const unsigned y0 = h > th ? (h - th) / 2u : 0u;
	const unsigned margin = 2u * s + 2u;
	sbp806_draw_text(rgba, w, h, margin, y0, line, s,
	                 (SBP806_COL_FG_R << 16) | (SBP806_COL_FG_G << 8) | SBP806_COL_FG_B);
	if (m->turbo_on)
	{
		const char *hit = strstr(line, "TURBO ON");
		if (hit)
		{
			const unsigned idx = (unsigned)(hit - line);
			const unsigned cell = (SBP806_GLYPH_W + 1u) * s;
			sbp806_draw_text(rgba, w, h, margin + idx * cell, y0, hit, s,
			                 (SBP806_COL_HI_R << 16) | (SBP806_COL_HI_G << 8) | SBP806_COL_HI_B);
		}
	}
}

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IJIM_SBP806_STRIP_LAW_H */
