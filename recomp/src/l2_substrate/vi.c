/* ijim_v2 — L2 VI register-file + latching model — implementation.
 *
 * Frame cadence comes exclusively from the simulated tick clock (clock.h);
 * no host time-of-day or host-monotonic read exists in this file.
 * Origin resolution goes exclusively through ijim_mem_translate().
 * NO filtering/dither is implemented here — see the doctrine comment in vi.h
 * (legacy's missing VI dither pass is NOT ported; the RDP/VI scanout stage
 * owns real VI filtering per docs/PHASE1B_ENTRY.md item 3).
 */
#include "l2_substrate/vi.h"
#include "l2_substrate/clock.h"
#include "l2_substrate/events.h"

#include <stddef.h>
#include <string.h>

/* MEASURED width set — citation: tables_primary1800b/vi_frames.csv
 * (320x2, 448x1371, 512x59, 640x369 over 1801 frames) and summary.json
 * g_vi_plausible_ground_truth.distinct_widths = [320, 448, 512, 640].
 * DERIVED from measurement; do not edit without re-measuring. */
static const uint32_t VI_MEASURED_WIDTHS[4] = { 320u, 448u, 512u, 640u };

/* Witness log (module-global: one VI per console; same style as pi.c). */
static ijim_vi_witness_t g_vi_witness[IJIM_VI_WITNESS_CAP];
static unsigned          g_vi_witness_n;   /* [cp26] UNSIGNED-COUNTER HARDENING
                                            * LAW: mirror of dev_window witness
                                            * law (signed ring counters make
                                            * `< CAP` guards partial over bit
                                            * patterns; unsigned total) */
/* [rs126] Post-cap latch spool (append-site law at ijim_vi_advance): keeps
 * the MOST RECENT IJIM_VI_WITNESS_SPOOL_CAP latches under a monotone
 * serial so the armed scanout's PANEL-CURRENT pick is truthful on deep
 * boots; overwritten-unread latches are counted, never silent. */
static ijim_vi_witness_t g_vi_wspool[IJIM_VI_WITNESS_SPOOL_CAP];
static uint64_t          g_vi_wspool_total, g_vi_wspool_dropped;

#ifdef IJIM_RHS148_RETENTION
/* [rh148] Uncapped producer-side retention tallies (law comment at the
 * declarations in vi.h): counted here at the append site as each witness is
 * COMMITTED, so eviction from ring/spool can never hide a real commit event
 * from the tally. Pure scalars — no prints, no device/guest state touched. */
static uint64_t             G_VI_TRANSITIONS_ALL;  /* whole-boot uncapped    */
static int                  G_VI_HAVE_PREV;
static uint32_t             G_VI_PREV_O, G_VI_PREV_W;
static ijim_vi_pair_first_t g_vi_pair_firsts[IJIM_VI_PAIR_FIRST_SLOTS];
static unsigned             G_VI_PAIR_N, G_VI_PAIR_OVERFLOW;
#endif

void ijim_vi_init(ijim_vi_state_t *st) {
    if (st) {
        st->cur.origin = 0; st->cur.width = 0; st->cur.control = 0;
        st->next.origin = 0; st->next.width = 0; st->next.control = 0;
        st->last_latch_frame = 0;
        st->has_pending = 0;
        for (unsigned i = 0; i < 16u; i++) { st->prog[i] = 0; st->lat[i] = 0; }
        st->prog_seen = 0u;
    }
}

/* [cu17] One guest-authored VI window word write (see vi.h shadow comment).
 * Hardware truth: writes land in a programming shadow that scanout adopts at
 * retrace; we mirror exactly that split via prog[] -> lat[] in advance(). */
void ijim_vi_note_reg(ijim_vi_state_t *st, unsigned word_index, uint32_t value) {
    if (!st || word_index >= 16u) return;
    st->prog[word_index] = value;
    st->prog_seen |= (1u << word_index);
}

int ijim_vi_swap_buffer(ijim_vi_state_t *st, uint32_t fb_vaddr, uint32_t width) {
    if (!st || width == 0u) return -1;
    /* DESTINATION (framebuffer base): the single translation chokepoint.
     * A non-resolvable fb address is REFUSED — junk origins cannot enter. */
    uint32_t pa = 0;
    if (ijim_mem_translate(fb_vaddr, &pa) != 0) return -2;

    st->next.origin = pa;
    st->next.width  = width;
    /* control keeps its previously programmed value (format bits are set by a
     * separate register write path in a later phase; not invented here). */
    st->has_pending = 1;
    return 0;
}

int ijim_vi_advance(ijim_vi_state_t *st, uint64_t now_tick, ijim_mq *vi_mq) {
    if (!st) return 0;
    const ijim_clock_t clk = { .tick = now_tick };
    const uint64_t frame = ijim_vi_frame(&clk);

    int latched = 0;
    /* Latch once per frame boundary crossed since the last advance. */
    while (st->last_latch_frame < frame) {
        /* Commit programmed state (or re-latch current: the panel scans the
         * same buffer every frame when nothing new was swapped). */
        if (st->has_pending) {
            st->cur = st->next;
            st->has_pending = 0;
        }
        st->last_latch_frame++;

        /* [cu17] Retrace commit of the guest-authored programming shadow into
         * the latched file, then full-set witness. cur.control follows the
         * latched CONTROL word instead of staying forever zero. */
        for (unsigned i = 0; i < 16u; i++) st->lat[i] = st->prog[i];
        st->cur.control = st->lat[0];

        /* [rs126] Post-cap latch SPOOL (generalized dp125D pattern, third
         * instance): the dense ring above keeps the FIRST 4096 latches and
         * used to DROP everything later, silently. That made the armed
         * organic scanout's PANEL-CURRENT pick ("last committed
         * LIVE_GEOMETRY latch") read a STALE ring on any boot deeper than
         * ~4.09M ticks (measured: the [dp125D] S1 leg @4.4M steps latched
         * ~4414 frames > cap 4096), i.e. the pick would present seconds-old
         * geometry as "current" — another false-absent/stalled class.
         * Exclusive append at the SAME bound test; wrap ring with a LOUD
         * overwrite counter; the pick scans dense+spool. Pure witness
         * bookkeeping: device state and the vi_mq post below are unchanged. */
        ijim_vi_witness_t *w;
        int in_ring = (g_vi_witness_n < IJIM_VI_WITNESS_CAP);
        if (in_ring) w = &g_vi_witness[g_vi_witness_n++];
        else {
            unsigned slot = (unsigned)(g_vi_wspool_total %
                                       IJIM_VI_WITNESS_SPOOL_CAP);
            if (g_vi_wspool_total >= IJIM_VI_WITNESS_SPOOL_CAP)
                g_vi_wspool_dropped++;
            w = &g_vi_wspool[slot];
        }
        w->frame     = st->last_latch_frame;
        w->origin    = st->cur.origin;
        w->width     = st->cur.width;
        w->control   = st->lat[0];
        w->intr      = st->lat[3];
        w->v_sync    = st->lat[6];
        w->v_video   = st->lat[10];
        /* [of106-P0] committed H_VIDEO/X_SCALE/Y_SCALE (io.cpp:65-70,
         * :83-87, :89-93); additive fields, no print-site changes. */
        w->h_video   = st->lat[9];
        w->x_scale   = st->lat[12];
        w->y_scale   = st->lat[13];
        w->seen_bits = st->prog_seen;
        if (!in_ring) g_vi_wspool_total++;
#ifdef IJIM_RHS148_RETENTION
        /* [rh148] Append-site retention tallies (see vi.h law): evaluated on
         * the record JUST COMMITTED, whether it lands in ring or spool, so
         * later eviction cannot erase its trace from the counters. Consumer-
         * identical law: LIVE_GEOMETRY gate + masked 24-bit origin pair diff
         * vs previous committed LIVE record (non-LIVE records do not break
         * contiguity — mirrors main.c vit_visit / pick scans). */
        if (strcmp(ijim_vi_class_of(w), "LIVE_GEOMETRY") == 0) {
            const uint32_t rh_o = w->origin & 0xFFFFFFu;
            if (!G_VI_HAVE_PREV || rh_o != G_VI_PREV_O ||
                w->width != G_VI_PREV_W) {
                G_VI_HAVE_PREV = 1; G_VI_PREV_O = rh_o; G_VI_PREV_W = w->width;
                G_VI_TRANSITIONS_ALL++;
            }
            unsigned rp, rh_seen = 0u;
            for (rp = 0u; rp < G_VI_PAIR_N; rp++)
                if (g_vi_pair_firsts[rp].origin_masked == rh_o &&
                    g_vi_pair_firsts[rp].width == w->width) {
                    rh_seen = 1u; break;
                }
            if (!rh_seen) {
                if (G_VI_PAIR_N < IJIM_VI_PAIR_FIRST_SLOTS) {
                    g_vi_pair_firsts[G_VI_PAIR_N].origin_masked = rh_o;
                    g_vi_pair_firsts[G_VI_PAIR_N].width    = w->width;
                    g_vi_pair_firsts[G_VI_PAIR_N].first_latch = w->frame;
                    G_VI_PAIR_N++;
                } else G_VI_PAIR_OVERFLOW++;   /* LOUD bounded-table overflow  */
            }
        }
#endif
        if (vi_mq) {
            (void) ijim_mq_send(vi_mq, (void *)(uintptr_t)IJIM_OS_EVENT_VI,
                               IJIM_MESG_NOBLOCK);
        }
        latched++;
    }
    return latched;
}

int ijim_vi_plausible(uint32_t width, uint32_t origin) {
    int width_ok = 0;
    for (int i = 0; i < (int)(sizeof(VI_MEASURED_WIDTHS) / sizeof(VI_MEASURED_WIDTHS[0])); i++)
        if (width == VI_MEASURED_WIDTHS[i]) { width_ok = 1; break; }
    if (!width_ok) return 0;
    /* Origin bound: inside the 8 MiB RDRAM (derived, see header citation). */
    if (origin >= IJIM_RDRAM_SIZE) return 0;
    return 1;
}

/* [cu17] See vi.h for the law behind each token. colorDepth extraction is the
 * cited VI_CONTROL field (ares n64/vi/io.cpp:7 data.bit(0,1)=io.colorDepth);
 * panel activity per ares n64/vi/vi.hpp:25 active()==colorDepth!=0. A latch
 * whose CONTROL was NEVER guest-written (seen bit 0 clear) reports zeros for a
 * different reason than an explicit black/off write, so it says UNPROGRAMMED
 * rather than flattering either reading. */
const char *ijim_vi_class_of(const ijim_vi_witness_t *w) {
    if (!w) return "NO-WITNESS";
    const unsigned colorDepth = w->control & 3u;      /* io.cpp:7 field */
    if (!(w->seen_bits & 1u)) return "UNPROGRAMMED";  /* no CONTROL write ever */
    if (colorDepth == 0u)     return "DISPLAY_DISABLED";
    if (ijim_vi_plausible(w->width, w->origin)) return "LIVE_GEOMETRY";
    return "GEOMETRY_UNKNOWN";
}

const uint32_t *ijim_vi_measured_widths(int *n_out) {
    if (n_out) *n_out = (int)(sizeof(VI_MEASURED_WIDTHS) / sizeof(VI_MEASURED_WIDTHS[0]));
    return VI_MEASURED_WIDTHS;
}

int ijim_vi_witness_count(void) { return g_vi_witness_n; }

const ijim_vi_witness_t *ijim_vi_witness_get(int i) {
    if (i < 0 || (unsigned)i >= g_vi_witness_n) return NULL;
    return &g_vi_witness[i];
}

/* [rs126] spool accessors (see declaration + append-site law): dense-ring
 * consumers keep their exact semantics; deep-boot consumers (armed
 * PANEL-CURRENT pick) additionally walk serials [floor, total). */
uint64_t ijim_vi_witness_spool_total(void)   { return g_vi_wspool_total; }
uint64_t ijim_vi_witness_spool_dropped(void) { return g_vi_wspool_dropped; }
const ijim_vi_witness_t *ijim_vi_witness_spool_at(uint64_t serial) {
    if (serial >= g_vi_wspool_total) return NULL;                  /* future */
    if (g_vi_wspool_total - serial > IJIM_VI_WITNESS_SPOOL_CAP)
        return NULL;                                   /* overwritten        */
    return &g_vi_wspool[(unsigned)(serial % IJIM_VI_WITNESS_SPOOL_CAP)];
}

void ijim_vi_witness_reset(void) {
    g_vi_witness_n = 0;
    g_vi_wspool_total = 0; g_vi_wspool_dropped = 0;   /* [rs126] */
#ifdef IJIM_RHS148_RETENTION
    G_VI_TRANSITIONS_ALL = 0;                          /* [rh148] */
    G_VI_HAVE_PREV = 0; G_VI_PREV_O = 0; G_VI_PREV_W = 0;
    memset(g_vi_pair_firsts, 0, sizeof g_vi_pair_firsts);
    G_VI_PAIR_N = 0u; G_VI_PAIR_OVERFLOW = 0u;
#endif
}

#ifdef IJIM_RHS148_RETENTION
/* [rh148] accessors — see vi.h law comments (whole-boot uncapped tallies;
 * valid from first latch to process exit, independent of store residency). */
uint64_t ijim_vi_commit_transitions_total(void) { return G_VI_TRANSITIONS_ALL; }
unsigned ijim_vi_pair_first_count(void)         { return G_VI_PAIR_N; }
const ijim_vi_pair_first_t *ijim_vi_pair_firsts(void) { return g_vi_pair_firsts; }
uint64_t ijim_vi_pair_first_overflow(void)      { return G_VI_PAIR_OVERFLOW; }
#endif

typedef struct {
    ijim_vi_state_t st;
    uint64_t        transitions_all;
    int             have_prev;
    uint32_t        prev_o;
    uint32_t        prev_w;
} vi_ckpt_t;

size_t ijim_vi_ckpt_size(void) {
    return sizeof(vi_ckpt_t);
}

int ijim_vi_ckpt_save(const ijim_vi_state_t *st, void *buf, size_t cap) {
    if (!st || !buf || cap < sizeof(vi_ckpt_t)) return -1;
    vi_ckpt_t s;
    memset(&s, 0, sizeof(s));
    s.st = *st;
#ifdef IJIM_RHS148_RETENTION
    s.transitions_all = G_VI_TRANSITIONS_ALL;
    s.have_prev       = G_VI_HAVE_PREV;
    s.prev_o          = G_VI_PREV_O;
    s.prev_w          = G_VI_PREV_W;
#endif
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int ijim_vi_ckpt_load(ijim_vi_state_t *st, const void *buf, size_t len) {
    if (!st || !buf || len != sizeof(vi_ckpt_t)) return -1;
    vi_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    *st = s.st;
    g_vi_witness_n      = 0u;
    g_vi_wspool_total   = 0ull;
    g_vi_wspool_dropped = 0ull;
#ifdef IJIM_RHS148_RETENTION
    G_VI_TRANSITIONS_ALL = s.transitions_all;
    G_VI_HAVE_PREV       = s.have_prev;
    G_VI_PREV_O          = s.prev_o;
    G_VI_PREV_W          = s.prev_w;
    memset(g_vi_pair_firsts, 0, sizeof g_vi_pair_firsts);
    G_VI_PAIR_N        = 0u;
    G_VI_PAIR_OVERFLOW = 0u;
#endif
    return 0;
}
