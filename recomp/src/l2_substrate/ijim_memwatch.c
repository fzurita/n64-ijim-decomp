/* ijim_v2 — [musyxFamilyWriterSentinelMWS725 MWS725] sentinel implementation.
 * See ijim_memwatch.h for the law block. STDERR ONLY; observation ONLY;
 * inert by default (gate words zero); ticks from the engine clock pointer
 * bound at arm (SIMULATED-CLOCK LAW). Backtrace rows print raw PIE addresses
 * plus `anchor=` of THIS TU's file-static g_mws_anchor so the lane mine
 * derives load_bias = anchor - nm(ijim_wt...g_mws_anchor) and resolves every
 * frame offline against the leg binary (pwW568 pw_host_bt idiom, verbatim
 * discipline: no -rdynamic dependency, no in-boot symbolization cost).
 */
#include "l2_substrate/ijim_memwatch.h"
#include "l2_substrate/mem.h"          /* ijim_ptr_normalize                */

#include <execinfo.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================ configuration =============================== */
#define MWS_SPAN_LO 0x000C3480u          /* PA of audioPoolOnsetONSET569 span */
#define MWS_SPAN_HI 0x000C3A80u          /* exclusive                         */
#define MWS_SPAN_WORDS ((MWS_SPAN_HI - MWS_SPAN_LO) / 4u)     /* 384         */
#define MWS_CELLS 8
#define MWS_BT_N  8
#define MWS_CAP_ROWS 8192u
#define MWS_CELL_RECS 4u                 /* retained mutation records / cell  */
/* [SCMP734] arm-time override capacity (see header): the shadow buffer is
 * sized for the largest lane span we will ever arm (1 MiB of PA), the cell
 * table takes 8 banked + 8 lane cells, and the row-EMISSION cap becomes a
 * runtime value (defaults to MWS_CAP_ROWS => MWS725 legs unchanged). */
#define MWS_MAX_SPAN_WORDS 0x40000u      /* 262144 words = 1 MiB              */
#define MWS_MAX_CELLS (MWS_CELLS + 8)

/* The eight banked victim cells (main.c g_pw_victim, order preserved) and
 * their pre-death values from the poisonWriterWTR568 bank. */
static const uint32_t g_mws_cell_pa[MWS_CELLS] = {
    0x000C354Cu, 0x000C3594u, 0x000C35A8u, 0x000C35D0u,
    0x000C35F0u, 0x000C3650u, 0x000C3670u, 0x000C368Cu };
static const char *const g_mws_cell_kind[MWS_CELLS] = {
    "heap_residue", "tbl[1].next", "tbl[2].next", "tbl[6].next(POISON_CELL)",
    "tbl[7]_key_word", "head_node_buf_ptr", "slot12_region_ptr",
    "sample_buf_ptr" };
static const uint32_t g_mws_banked_lit[5] = {   /* WTR568/WDW713 literals     */
    0x39180DE0u, 0x281008E0u, 0x100502E0u, 0x482010E0u, 0x160A07E0u };

/* ============================ gate / state ================================ */
uint32_t ijim_mws_span_lo_w;            /* 0 while INERT (word idx)          */
uint32_t ijim_mws_span_len_w;           /* 0 == INERT (unsatisfiable test)   */
int      ijim_mws_armed;
/* [allocWitnessAG C1] cell-channel gates (header law): INERT posture =
 * empty range (lo > hi) so every bloom-bypass query fails closed. */
uint32_t ijim_mws_cell_lo = 0xFFFFFFFFu;
uint32_t ijim_mws_cell_hi = 0u;
uint8_t  ijim_mws_cell_bloom[256];

/* PIE backtrace anchor (nm this symbol offline; see header law comment). */
static volatile uint64_t g_mws_anchor;

static void mws_atexit_dump(void) { ijim_mws_dump("atexit"); }

static const uint8_t *g_mws_phys;               /* bound at arm               */
static uint64_t      *g_mws_tick;               /* &g_clock.tick (guest)      */
static uint64_t       g_mws_tlo;                /* print gate (default 0)     */
static uint32_t       g_mws_shadow[MWS_MAX_SPAN_WORDS];
/* [SCMP734] runtime tier-A cell table (8 banked + up to 8 lane-supplied) and
 * runtime emission cap; names for the lane cells are formatted at arm.    */
static uint64_t       g_mws_cap_rows = MWS_CAP_ROWS;
static uint32_t       g_mws_cell_pa_rt[MWS_MAX_CELLS];
static const char    *g_mws_cell_kind_rt[MWS_MAX_CELLS];
static unsigned       g_mws_cell_n = MWS_CELLS;
static char           g_mws_cell_name_extra[8][40];
static uint64_t       g_mws_seq;                /* monotonic event sequence   */
static uint64_t       g_mws_rows, g_mws_dropped;
static uint64_t       g_mws_hits_in_window;     /* CPU-seam hits since last bnd*/
static uint64_t       g_mws_hit_events, g_mws_hit_changed;
static uint64_t       g_mws_obs_events;
static uint64_t       g_mws_bnd_events, g_mws_bnd_diffs, g_mws_bnd_none;
static uint64_t       g_mws_rng_events, g_mws_rng_diffs;
static uint64_t       g_mws_fam_lit_rows, g_mws_fam_e0_rows;
/* per-seam counters, small closed set (index by first char bucket) */
#define MWS_SEAM_BUCKETS 12
static const char *const g_mws_seam_names[MWS_SEAM_BUCKETS] = {
    "WR32", "WR16", "WR8", "OBS", "PIB", "SIP", "SIF", "FAST",
    "QUES", "ENQS", "SCAN", "NONE" };
static uint64_t g_mws_seam_ct[MWS_SEAM_BUCKETS];

struct mws_rec {
    uint64_t seq, tick;
    const char *seam;
    uint32_t oldw, neww;
    uint32_t ra, tcb;
};
static struct mws_rec g_mws_cell_recs[MWS_MAX_CELLS][MWS_CELL_RECS];
static unsigned       g_mws_cell_nrec[MWS_MAX_CELLS];
/* [allocWitnessAG C1] per-cell shadow words: the diff anchor for cells that
 * live OUTSIDE the runtime span (in-span cells keep diffing against the span
 * shadow as always; their value here simply mirrors and stays unused). */
static uint32_t       g_mws_cell_shadow[MWS_MAX_CELLS];

/* Weak: main.c supplies guest-context identity when linked; standalone
 * self-tests resolve NULL and print na values instead of crashing. */
__attribute__((weak)) extern void ijim_mws_guest_probe(uint32_t *ra_out,
                                                       uint32_t *tcb_out);

/* ============================ helpers ===================================== */
static inline uint64_t mws_tick(void) {
    return g_mws_tick ? *g_mws_tick : 0u;
}
static inline uint32_t mws_word_at(uint32_t byte_pa) {   /* host-native word  */
    uint32_t v = 0u;
    if (g_mws_phys) memcpy(&v, g_mws_phys + (byte_pa & ~3u), 4u);
    return v;
}
static inline int mws_cell_slot(uint32_t byte_pa) {
    for (unsigned i = 0; i < g_mws_cell_n; i++)
        if ((g_mws_cell_pa_rt[i] & ~3u) == (byte_pa & ~3u)) return (int)i;
    return -1;
}
static const char *mws_lit_flag(uint32_t neww, int *fam_lit, int *fam_e0) {
    *fam_lit = 0; *fam_e0 = 0;
    for (unsigned i = 0; i < 5u; i++)
        if (neww == g_mws_banked_lit[i]) { *fam_lit = 1; break; }
    *fam_e0 = ((neww & 0xFFu) == 0xE0u);
    return "";
}
static void mws_seam_bump(const char *seam) {
    for (unsigned i = 0; i < MWS_SEAM_BUCKETS; i++)
        if (strncmp(g_mws_seam_names[i], seam, 4) == 0) {
            g_mws_seam_ct[i]++;
            return;
        }
}
static void mws_backtrace(void) {
    void *bt[MWS_BT_N];
    int n = backtrace(bt, MWS_BT_N);
    fprintf(stderr, "[mws725M] BT anchor=%p", (void *)&g_mws_anchor);
    for (int k = 1; k < n; k++) fprintf(stderr, " f%d=%p", k, bt[k]);
    fprintf(stderr, "\n");
}
static void mws_guest_ctx(uint32_t *ra, uint32_t *tcb) {
    *ra = 0xDEADDEADu; *tcb = 0xDEADDEADu;
    if (ijim_mws_guest_probe) ijim_mws_guest_probe(ra, tcb);
}

/* Core diff: word-granular compare of one watched word against the shadow;
 * on change, emit the record, retain per-cell first mutations, resync the
 * shadow, and credit the CPU seam (hits_in_window). Returns 1 if changed. */
static int mws_diff_word(uint32_t byte_pa, uint32_t cur, const char *seam,
                         int with_bt) {
    const uint32_t wi = (byte_pa >> 2) - ijim_mws_span_lo_w;
    /* [allocWitnessAG C1] membership order REVERSED vs the SCMP734-era shape:
     * the tier-A CELL lookup now runs BEFORE any span-window rejection, so an
     * out-of-span registered cell diffs against its dedicated shadow and
     * produces the identical HIT/MUT row schema (tier=A + kind name). A word
     * neither in-span nor a member still returns 0 before touching counters
     * (slow-path cost only; hot-path pre-filter lives in the header law). */
    const int cs = mws_cell_slot(byte_pa);
    const int in_span = (wi < ijim_mws_span_len_w);
    if (!in_span && cs < 0) return 0;   /* neither span nor cell: not ours   */
    uint32_t prev;
    if (in_span) {
        prev = g_mws_shadow[wi];
        if (prev == cur) return 0;
        g_mws_shadow[wi] = cur;
    } else {
        prev = g_mws_cell_shadow[cs];
        if (prev == cur) return 0;
        g_mws_cell_shadow[cs] = cur;
    }
    g_mws_hit_changed++;
    g_mws_hits_in_window++;
    int fam_lit = 0, fam_e0 = 0;
    mws_lit_flag(cur, &fam_lit, &fam_e0);
    if (fam_lit) g_mws_fam_lit_rows++;
    if (fam_e0)  g_mws_fam_e0_rows++;
    const int pr = (mws_tick() >= g_mws_tlo);
    uint32_t ra, tcb; mws_guest_ctx(&ra, &tcb);
    if (pr && ++g_mws_rows <= g_mws_cap_rows) {
        fprintf(stderr,
            "[mws725M] HIT seq=%" PRIu64 " t=%" PRIu64 " pa=0x%06X wi=0x%05X"
            " word=0x%08X->0x%08X seam=%s w=%u tier=%s%s%s ra=0x%08X"
            " tcb=0x%08X\n",
            g_mws_seq, mws_tick(), byte_pa & ~3u,
            (byte_pa >> 2), prev, cur, seam, 0u,
            cs >= 0 ? "A" : "B", cs >= 0 ? " " : "",
            cs >= 0 ? g_mws_cell_kind_rt[cs] : "",
            ra, tcb);
        if (with_bt) mws_backtrace();
        if (cs >= 0) {
            unsigned k = g_mws_cell_nrec[cs];
            if (k < MWS_CELL_RECS) {
                g_mws_cell_nrec[cs]++;
                struct mws_rec *r = &g_mws_cell_recs[cs][k];
                r->seq = g_mws_seq; r->tick = mws_tick(); r->seam = seam;
                r->oldw = prev; r->neww = cur; r->ra = ra; r->tcb = tcb;
            }
        }
        (void)mws_lit_flag; /* flags already counted; shape inline above     */
    } else g_mws_dropped++;
    return 1;
}

/* ============================ public entry points ========================= */
void ijim_mws_hit(const uint8_t *phys, uint32_t byte_pa, unsigned width_bits,
                  const char *seam) {
    if (!ijim_mws_armed) return;
    g_mws_seq++;
    g_mws_hit_events++;
    mws_seam_bump(seam);
    const uint32_t cur = phys ? mws_word_at(byte_pa) : 0u;
    (void)width_bits;               /* word-granular diff covers all widths  */
    (void)phys;                     /* g_mws_phys is the arm-bound base      */
    (void)mws_diff_word(byte_pa, cur, seam, 1);
}

/* [allocWitnessAG C1] exact-overlap predicate over the registered cell table
 * (<= MWS_MAX_CELLS compares; consulted by the header's test_range guard on
 * belt events only). Half-open [byte_lo, byte_hi), membership on the word-
 * aligned PA like every other diff path. Also unit-testable standalone. */
int ijim_mws_cells_overlap(uint32_t byte_lo, uint32_t byte_hi) {
    if (!ijim_mws_armed || byte_hi <= byte_lo) return 0;
    const uint32_t lo = byte_lo & ~3u, hi = (byte_hi - 1u) & ~3u;
    for (unsigned c = 0; c < g_mws_cell_n; c++) {
        const uint32_t w = g_mws_cell_pa_rt[c];
        if (w >= lo && w <= hi) return 1;
    }
    return 0;
}

void ijim_mws_range(const uint8_t *phys, uint32_t byte_lo, uint32_t byte_hi,
                    const char *seam) {
    if (!ijim_mws_armed) return;
    /* [allocWitnessAG C1] out-of-span cells inside this belt range are diffed
     * FIRST against their dedicated shadows (raw, unclamped bounds). */
    {
        const uint32_t lo = byte_lo & ~3u, hi = (byte_hi - 1u) & ~3u;
        for (unsigned c = 0; c < g_mws_cell_n; c++) {
            const uint32_t w = g_mws_cell_pa_rt[c];
            if (w >= lo && w <= hi)
                mws_diff_word(w, mws_word_at(w), seam, 1);
        }
    }
    /* Belt call-sites (pi.c/si.c) are forbidden by the STATIC BYPASS SENTINEL
     * in tests/test_pi.c from naming ->phys in their own source; they pass
     * NULL and we use the arm-bound base (main.c binds g_mem.phys; pi/si are
     * init'd with the very same &g_mem — verified byte-identical base). */
    if (!phys) phys = g_mws_phys;
    if (!phys) return;
    g_mws_seq++;
    g_mws_rng_events++;
    mws_seam_bump(seam);
    uint32_t a = byte_lo >> 2, b = byte_hi >> 2;
    if (a < ijim_mws_span_lo_w) a = ijim_mws_span_lo_w;
    if (b > ijim_mws_span_lo_w + ijim_mws_span_len_w)
        b = ijim_mws_span_lo_w + ijim_mws_span_len_w;
    uint64_t d = 0;
    for (uint32_t w = a; w < b; w++)
        d += (uint64_t)mws_diff_word(w << 2, mws_word_at(w << 2), seam, 1);
    g_mws_rng_diffs += d;
}

void ijim_mws_boundary(const uint8_t *phys, const char *seam,
                       uint64_t frame_hint) {
    if (!ijim_mws_armed) return;
    if (!phys) phys = g_mws_phys;
    if (!phys) return;
    g_mws_seq++;
    g_mws_bnd_events++;
    mws_seam_bump(seam);
    const uint64_t hits_before = g_mws_hits_in_window;
    uint64_t diffs = 0, first_pa = 0, first_prev = 0, first_cur = 0;
    int first_fam_lit = 0;
    for (uint32_t w = 0; w < ijim_mws_span_len_w; w++) {
        const uint32_t pa = (ijim_mws_span_lo_w + w) << 2;
        uint32_t cur;
        memcpy(&cur, phys + pa, 4u);
        const uint32_t prev = g_mws_shadow[w];
        if (prev == cur) continue;
        diffs++;
        if (diffs == 1u) {
            first_pa = pa; first_prev = prev; first_cur = cur;
            int fl, fe; mws_lit_flag(cur, &fl, &fe); first_fam_lit = fl;
        }
        g_mws_shadow[w] = cur;
        const int cs = mws_cell_slot(pa);
        const int pr = (mws_tick() >= g_mws_tlo);
        if (pr && ++g_mws_rows <= g_mws_cap_rows) {
            int fl, fe; mws_lit_flag(cur, &fl, &fe);
            fprintf(stderr,
                "[mws725M] BND seq=%" PRIu64 " t=%" PRIu64 " fr=%" PRIu64
                " pa=0x%06X wi=0x%05X word=0x%08X->0x%08X seam=%s tier=%s %s"
                " seam_attrib=%s%s\n",
                g_mws_seq, mws_tick(), frame_hint, pa, (ijim_mws_span_lo_w + w),
                prev, cur, seam, cs >= 0 ? "A" : "B",
                cs >= 0 ? g_mws_cell_kind_rt[cs] : " ",
                hits_before ? "CPU" : "NONE",
                fl ? " FAMLIT" : (fe ? " FAM0xE0" : ""));
        } else g_mws_dropped++;
    }
    g_mws_bnd_diffs += diffs;
    /* [allocWitnessAG C1] out-of-span registered cells participate in the
     * same boundary checkpoint: diffed against their dedicated shadows via
     * the standard HIT emitter (no BT: bounded per-boundary cost; NOT
     * credited into bnd_diffs so W3 device-verdict semantics stay frozen). */
    for (unsigned bc = 0; bc < g_mws_cell_n; bc++) {
        const uint32_t cw = g_mws_cell_pa_rt[bc];
        const uint32_t cwi = (cw >> 2) - ijim_mws_span_lo_w;
        if (cwi < ijim_mws_span_len_w) continue;   /* span scan owns it      */
        mws_diff_word(cw, mws_word_at(cw), seam, 0);
    }
    if (diffs && !hits_before) {
        g_mws_bnd_none++;
        if (++g_mws_rows <= g_mws_cap_rows)
            fprintf(stderr,
                "[mws725M] DEVWINDOW seq=%" PRIu64 " t=%" PRIu64
                " seam=%s diffs=%" PRIu64 " first_pa=0x%06X"
                " first_word=0x%08X->0x%08X%s AUTHOR=device-direct-candidate"
                " (zero CPU-seam span events in this window)\n",
                g_mws_seq, mws_tick(), seam, diffs, first_pa,
                first_prev, first_cur, first_fam_lit ? " FAMLIT" : "");
    }
    g_mws_hits_in_window = 0;       /* window closes: bracket moves forward  */
}

void ijim_mws_observer(uint32_t vaddr_view, unsigned width_bits,
                       uint32_t old_masked, uint32_t new_val) {
    if (!ijim_mws_armed) return;
    /* ijim_ptr_normalize returns the 0x4_______ HANDLE view (mem.h:91) — the
     * span test must run on the PA bits, not the view-tagged form.
     * [SCMP734] test is against the RUNTIME span gate words (arm default ==
     * the former compile-time MWS_SPAN_LO/HI, so MWS725 behaviour unchanged). */
    const uint32_t pa = ijim_ptr_normalize(vaddr_view) & 0x1FFFFFFFu;
    if ((pa >> 2) - ijim_mws_span_lo_w >= ijim_mws_span_len_w) return;
    if (mws_tick() < g_mws_tlo) return;   /* print gate (redundant path)     */
    g_mws_obs_events++;
    mws_seam_bump("OBS");
    if (++g_mws_rows <= g_mws_cap_rows) {
        uint32_t ra, tcb; mws_guest_ctx(&ra, &tcb);
        int fl, fe; mws_lit_flag(new_val, &fl, &fe);
        fprintf(stderr,
            "[mws725M] OBS seq=%" PRIu64 " t=%" PRIu64 " pa=0x%06X w=%u"
            " 0x%08X->0x%08X ra=0x%08X tcb=0x%08X%s%s\n",
            g_mws_seq, mws_tick(), pa, width_bits, old_masked, new_val,
            ra, tcb, fl ? " FAMLIT" : "", (!fl && fe) ? " FAM0xE0" : "");
    } else g_mws_dropped++;
}

int ijim_mws_arm_ex(const uint8_t *phys, uint64_t *tickptr, const char *envval,
                    uint32_t span_lo, uint32_t span_hi,
                    const uint32_t *extra_cells, unsigned n_extra,
                    uint64_t cap_rows) {
    if (!envval) return 1;                          /* INERT                 */
    if (!phys) { fprintf(stderr, "[mws725M] REFUSE arm: phys NULL\n"); return -1; }
    if (span_lo & 3u || span_hi & 3u || span_hi <= span_lo ||
        (span_hi - span_lo) / 4u > MWS_MAX_SPAN_WORDS) {
        fprintf(stderr, "[mws725M] REFUSE arm_ex: bad span [0x%X..0x%X)\n",
                span_lo, span_hi);
        return -2;
    }
    if (n_extra > 8u) { fprintf(stderr, "[mws725M] REFUSE arm_ex: n_extra %u > 8\n",
                                n_extra); return -3; }
    g_mws_tlo = 0u;
    if (*envval && strcmp(envval, "1") != 0) {
        unsigned long long tv = strtoull(envval, NULL, 0);
        if (tv) g_mws_tlo = (uint64_t)tv;
    }
    g_mws_phys = phys;
    g_mws_tick = tickptr;
    /* [SCMP734] build the RUNTIME cell table: the 8 banked MusyX cells are
     * always retained (DUMP rows for cells outside the span still print, with
     * shadow marked OUT-OF-SPAN); lane extras append as tier-A entries. */
    for (unsigned i = 0; i < MWS_CELLS; i++) {
        g_mws_cell_pa_rt[i]   = g_mws_cell_pa[i];
        g_mws_cell_kind_rt[i] = g_mws_cell_kind[i];
    }
    g_mws_cell_n = MWS_CELLS;
    for (unsigned i = 0; i < n_extra; i++) {
        snprintf(g_mws_cell_name_extra[i], sizeof(g_mws_cell_name_extra[i]),
                 "LANE_CELL_0x%06X", extra_cells[i] & ~3u);
        g_mws_cell_pa_rt[g_mws_cell_n]   = extra_cells[i] & ~3u;
        g_mws_cell_kind_rt[g_mws_cell_n] = g_mws_cell_name_extra[i];
        g_mws_cell_n++;
    }
    /* [allocWitnessAG C1] build the independent cell-channel gates: exact
     * bounds + presence bloom over ALL registered cells, and snapshot each
     * cell's baseline into its dedicated shadow (same boot-content baseline
     * law as the span buffer below). */
    memset(ijim_mws_cell_bloom, 0, sizeof(ijim_mws_cell_bloom));
    ijim_mws_cell_lo = 0xFFFFFFFFu;
    ijim_mws_cell_hi = 0u;
    for (unsigned c = 0; c < g_mws_cell_n; c++) {
        const uint32_t w = g_mws_cell_pa_rt[c] & ~3u;
        if (w < ijim_mws_cell_lo) ijim_mws_cell_lo = w;
        if (w > ijim_mws_cell_hi) ijim_mws_cell_hi = w;
        ijim_mws_cell_bloom[(((w >> 2) * 2654435761u) >> 24) & 255u] = 1u;
        memcpy(&g_mws_cell_shadow[c], phys + w, 4u);
    }
    g_mws_cap_rows = cap_rows ? cap_rows : MWS_CAP_ROWS;
    const uint32_t span_words = (span_hi - span_lo) / 4u;
    /* Shadow baseline = CURRENT content (boot-early: pool still zero; the
     * legitimate pool-init zero/sentinel-fill writes then surface as tier-A/B
     * HIT rows — they are this instrument's SELFTEST-IN-THE-FIELD control
     * rows, world-validity law: rows must be seen before "zero" is trusted). */
    for (uint32_t w = 0; w < span_words; w++)
        memcpy(&g_mws_shadow[w], phys + span_lo + (w * 4u), 4u);
    g_mws_anchor = 0u;                    /* only its ADDRESS matters        */
    ijim_mws_span_lo_w  = span_lo >> 2;
    ijim_mws_span_len_w = span_words;
    ijim_mws_armed = 1;
    atexit(mws_atexit_dump);   /* safety net: TALLY even on clean/stepped exits */
    fprintf(stderr,
        "[mws725M] ARMED (_DBG word-granular watch: %u cells + span"
        " [0x%06X..0x%06X) = %u words; seams WR32/WR16/WR8 + OBS + PIB/SI"
        " ranges + FAST contract-st32 + boundaries QUES/ENQS/SCAN(+DEATH at"
        " the exec-raise wall, SCMP734 amendment); print"
        " gate t>=%llu; row cap %llu; observer-posture => fastmem OFF by"
        " ijim_exec_fastmem_refresh law; observation only) anchor=%p\n",
        g_mws_cell_n, span_lo, span_hi, span_words,
        (unsigned long long)g_mws_tlo,
        (unsigned long long)g_mws_cap_rows, (void *)&g_mws_anchor);
    fflush(stderr);
    return 0;
}

int ijim_mws_arm(const uint8_t *phys, uint64_t *tickptr, const char *envval) {
    /* MWS725 default: original span, no lane cells, original emission cap.  */
    return ijim_mws_arm_ex(phys, tickptr, envval, MWS_SPAN_LO, MWS_SPAN_HI,
                           NULL, 0u, MWS_CAP_ROWS);
}

void ijim_mws_dump(const char *why) {
    if (!ijim_mws_armed) return;
    fprintf(stderr,
        "[mws725M] TALLY why=%s t=%" PRIu64 " seq=%" PRIu64
        " hits=%" PRIu64 " changed=%" PRIu64 " obs=%" PRIu64
        " bnd=%" PRIu64 " bnd_diffs=%" PRIu64 " bnd_noseam=%" PRIu64
        " rng=%" PRIu64 " rng_diffs=%" PRIu64 " fam_lit_rows=%" PRIu64
        " fam_e0_rows=%" PRIu64 " rows=%" PRIu64 " dropped=%" PRIu64 "\n",
        why, mws_tick(), g_mws_seq, g_mws_hit_events, g_mws_hit_changed,
        g_mws_obs_events, g_mws_bnd_events, g_mws_bnd_diffs, g_mws_bnd_none,
        g_mws_rng_events, g_mws_rng_diffs, g_mws_fam_lit_rows,
        g_mws_fam_e0_rows, g_mws_rows, g_mws_dropped);
    for (unsigned i = 0; i < MWS_SEAM_BUCKETS; i++)
        if (g_mws_seam_ct[i])
            fprintf(stderr, "[mws725M] SEAM %s=%" PRIu64 "\n",
                    g_mws_seam_names[i], g_mws_seam_ct[i]);
    for (unsigned c = 0; c < g_mws_cell_n; c++) {
        const uint32_t pa = g_mws_cell_pa_rt[c];
        const uint32_t wi = (pa >> 2) - ijim_mws_span_lo_w;
        const int in_span = (wi < ijim_mws_span_len_w);
        uint32_t cur = 0u, shd = 0u;
        if (g_mws_phys) memcpy(&cur, g_mws_phys + (pa & ~3u), 4u);
        if (in_span) {
            shd = g_mws_shadow[wi];
            /* format byte-identical to MWS725 for in-span cells           */
            fprintf(stderr,
                "[mws725M] DUMP cell=0x%06X %-24s now=0x%08X shadow=0x%08X%s\n",
                pa, g_mws_cell_kind_rt[c], cur, shd,
                cur == shd ? " SYNCED" : " UNSYNCED");
        } else {
            /* [allocWitnessAG C1] out-of-span cells now carry LIVE shadows;
             * print them with the same SYNCED/UNSYNCED receipt as in-span. */
            fprintf(stderr,
                "[mws725M] DUMP cell=0x%06X %-24s now=0x%08X shadow=0x%08X%s"
                " OUT-OF-SPAN\n",
                pa, g_mws_cell_kind_rt[c], cur, g_mws_cell_shadow[c],
                cur == g_mws_cell_shadow[c] ? " SYNCED" : " UNSYNCED");
        }
        for (unsigned k = 0; k < g_mws_cell_nrec[c]; k++) {
            const struct mws_rec *r = &g_mws_cell_recs[c][k];
            fprintf(stderr,
                "[mws725M] MUT cell=0x%06X rec=%u seq=%" PRIu64
                " t=%" PRIu64 " seam=%s word=0x%08X->0x%08X ra=0x%08X"
                " tcb=0x%08X%s\n",
                pa, k, r->seq, r->tick, r->seam, r->oldw, r->neww,
                r->ra, r->tcb,
                (r->neww == 0x39180DE0u) ? " POISON_CELL_LANDING" : "");
        }
    }
    fflush(stderr);
}
