/* ijim_v2 — [captureHarnessAI228] dense per-VI-field frame capture (impl).
 *
 * Law header lives in ijim_fieldcap.h. This file is the ONLY consumer wiring;
 * the composition root makes exactly one call (ijim_fieldcap_arm) at startup.
 *
 * FIELD INDEX LAW: the devwin raise ordinal K corresponds to gold field K-1
 * (delta 0) — the SAME timeline law the capseam declares (ijim_devwin.h
 * [cs75] TIMELINE block, verified by tests/dev_window/test_devwin_capseam.c).
 * We therefore name artifacts by field = ordinal - 1, so the oracle differ's
 * fNNNNN scan joins our field N against the oracle's field N directly.
 *
 * GEOMETRY MAPPING LAW: the ijim_rdp_be_vi_t is built VERBATIM from the
 * devwin VI.io[] latch words with have_* bits from the accepted-write mask —
 * the identical word-index identity (0 CONTROL / 1 DRAM_ADDRESS / 2 H_WIDTH /
 * 6 V_SYNC / 9 H_VIDEO / 10 V_VIDEO / 12 X_SCALE / 13 Y_SCALE) the organic
 * seam's [of92] map and sp140_vi_from_witness use. origin is masked
 * &0xFFFFFF exactly as the upstream framebuffer-address law (rdp_be_impl.cpp
 * [R9] disclosure); width is the H_WIDTH 12-bit field. NO value is invented:
 * an unwitnessed word keeps have_*=0 and the backend answers its own named
 * refusal (E_UNPROVEN_GEOMETRY) — recorded verbatim on our FIELD line.
 */
#include "dev_window/ijim_fieldcap.h"

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "dev_window/ijim_devwin.h"
#include "l2_substrate/rdp_backend/ijim_rdp_be.h"
/* [feedWallCF372 CF1] The capture harness is now ALSO the render FEED: it reads
 * the ROM's own DPC START->END bracket log (rsp_exec rs48 ring) and feeds each
 * newly-produced bracket through the SAME length-law walker the organic seam
 * uses (ijim_rdp_be_dpc_range) immediately before the per-field scanout, so a
 * capture leg films a framebuffer the modelled RDP has actually rasterized
 * instead of an unfed stage. Read-only against the ring; the only writes are the
 * renderer's own device-path framebuffer writes (faithful RDP bus-master). */
#include "rsp_exec/ijim_rspexec.h"

static char     g_fc_dir[512];
static uint64_t g_fc_max_field = ~0ull;
static int      g_fc_armed;
static uint64_t g_fc_captured, g_fc_refused;
/* [feedWallCF372] Feed cursor + cumulative census (process-lifetime). */
static ijim_mem_t *g_fc_mem;                 /* bound RDRAM (arm-time)        */
static uint64_t    g_fc_kick_fed;            /* last-fed kick seq (exclusive)  */
static uint64_t    g_fc_feed_brackets;       /* non-empty brackets fed         */
static uint64_t    g_fc_feed_cmds;          /* commands enqueued total        */
/* [bracketResumeBRK565] file-static delta basis for the stderr-only
 * BRK565-CENSUS line (file-static per the deep-chain witness law). */
static uint64_t    g_fc_brk565_tri_prev;
static uint64_t    g_fc_feed_empty;         /* empty brackets skipped         */
static uint64_t    g_fc_feed_evicted;       /* ring-evicted brackets missed   */
static uint64_t    g_fc_feed_err;           /* named-refusal feeds            */
/* [haltFieldKX399 KX1] Process-lifetime count of fed brackets whose walker
 * stopped BEFORE consuming the span (backend verdict
 * ijim_rdp_be_last_walk_stop().halted == 1). Mirrors the backend's own
 * process-lifetime halt ledger (g_walk_stop lives OUTSIDE BackendState in
 * rdp_be_impl.cpp precisely so re-arm cannot erase it); this is the
 * capture-seam's own view of the same fact. */
static uint64_t    g_fc_feed_halted;

/* ===== [frameGateFG553 BEGIN] ==============================================
 * [frameGateFG553 FG2/FG3] Per-field pixel CENSUS + pre-encode WRITE GATE.
 *
 * WHY (owner-directed cost fix 2026-11-28): every REAL-RDP camera deep leg
 * tonight wrote ~4.4k-4.6k PNG fields during boot and a post-boot
 * png_to_rgb24.py pass converted them ALL, yet JV classified nearly all of
 * them BLACK-FLOOR-NON-DISCRIMINATING (docs/titleArtLiftTL549_impl_2026-11-28.md
 * SS7; TL_deep_ladder_b4 global max channel == 1 across ALL 4,589 frames).
 * Bulk pixels for such fields buy zero scoring information; per-field
 * STATISTICS do (min/max/mean/sha256 over the exact rgb24 byte stream the
 * encoder would have written). This seam replaces bulk pixels with a
 * streaming census + a gated writer, entirely host-side: guest-INVISIBLE
 * (Rung-2 plumbing; frames never flow back into guest state; zero XNORM
 * exposure — every line printed here is STDERR and the plain stdout stream
 * literal is untouched; an unarmed leg registers NOTHING, exactly the
 * pre-FG553 law).
 *
 * WRITE RULE (saved iff ANY of; priority order):
 *   FORCED_MASK             field listed in fg553_forced_mask.txt, generated
 *                           OFFLINE from the golden corpora by
 *                           the FG553 lane tool dir: frameGateFG553_lane/gen_forced_mask_fg553.py
 *                           — every index the dense Ares oracle can join at
 *                           all (per-field golden nonblackness + the
 *                           coverage window under oracle_field_diff.py's own
 *                           window_for law). Pixels are kept UNCONDITIONALLY
 *                           wherever ground truth exists: this is what keeps
 *                           the f3..f57 EXACT byte-lock and the f58..f151
 *                           CONTENT-EQUAL / GEOMETRY-PENDING / first_divergence
 *                           evidence, plus per-field invert controls,
 *                           byte-identical on gated legs.
 *   DIMS_CHANGED            image dims differ from the last SAVED frame (VI
 *                           mode switch = a milestone event; bias-to-save).
 *   RUN_START_REPRESENTATIVE first max_channel>floor frame of the run.
 *   NONBLACK_CHANGED        max_channel above the dither floor AND changed
 *                           vs the last SAVED frame under the TOLERANCE
 *                           change metric (never sha-equality: TL_deep tail
 *                           sampled 50-of-50 DISTINCT md5s among frames all
 *                           at floor max==1 — dither flips are bitwise, and
 *                           sha-change as the test would defeat dedup):
 *                             changed := pixels_with_abs_channel_delta_gt_1
 *                                        / total >= FG_CHANGED_DIFF_FRAC_GT1
 *                                       OR max_abs_channel_delta >= FG_CHANGED_MAX_ABS_DELTA
 *                                       OR mae_vs_last_saved > FG_CHANGED_MAE_GUARD
 *                                       OR light/floor category flip
 *                                       OR all-zero category flip
 *                           Anchor family: jv_contract.json thresholds —
 *                           black_floor_max_channel=1, content_equal_max_mae
 *                           =1.0 (the MAE guard spends <= HALF that budget
 *                           per skipped frame so a representative can never
 *                           silently cross the CONTENT-EQUAL class line).
 *   CONTINUITY_K            every FG_CONTINUITY_K-th field index regardless
 *                           of content (timeline gaps stay auditable on the
 *                           census; gaps between keeps are reconstructable
 *                           from the census rows' sha/delta attestation).
 *   otherwise               SKIP (reason SKIP_BLACK_FLOOR | SKIP_UNCHANGED_LIT)
 *                           — census row still written: skipped pixels stay
 *                           fully evidenced statistically.
 *
 * CENSUS: <dir>/census.csv, one row per CONSULTED field (own FILE*, streamed
 * + flushed per row; host IO only — the WB flush law is untouched). Columns:
 *   field,ordinal,tick,width,height,min_channel,max_channel,mean_channel,
 *   sha256_rgb24,saved,reason,mae_vs_last_saved,diff_pixel_frac_gt1,
 *   diff_pixel_frac_any,max_abs_delta_vs_last_saved
 * sha256 is over the rgb24 (alpha-dropped) stream — the SAME byte stream the
 * post-pass writes — so census hashes join frame_sha256.txt and the oracle's
 * file_sha256 values directly (byte-lock claims survive a gate without
 * pixels; see the FG553 lane tool dir: frameGateFG553_lane/fg553_resolve_leg.py adapter).
 * ======================================================================== */

/* ---- thresholds: provenance-pinned (jv_contract.json litScorePrepJV466) -- */
#define FG_BLACK_FLOOR_MAX_CHANNEL   1u    /* black_floor_max_channel: 1      */
#define FG_CHANGED_DIFF_FRAC_GT1     0.001 /* 0.1% pixels moving >1 LSB       */
#define FG_CHANGED_MAX_ABS_DELTA     16u   /* hard-movement floor (see impl
                                            * doc SS3: >=1 LSB-flip bands the
                                            * dither-noise family; replay
                                            * fixtures pin the band gap)      */
#define FG_CHANGED_MAE_GUARD         0.5   /* half content_equal_max_mae=1.0  */
#define FG_CONTINUITY_K              60u   /* timeline audit keep cadence     */

/* ---- sha256 (FIPS 180-4; written from the published spec, stdlib-free) --- */
typedef struct {
    uint32_t h[8];
    uint64_t len_bits;
    uint8_t  blk[64];
    unsigned nblk;
} fg_sha256_t;

static const uint32_t fg_sha_k[64] = {
    0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,
    0x923f82a4u,0xab1c5ed5u,0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,
    0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,0xe49b69c1u,0xefbe4786u,
    0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
    0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,
    0x06ca6351u,0x14292967u,0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,
    0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,0xa2bfe8a1u,0xa81a664bu,
    0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
    0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,
    0x5b9cca4fu,0x682e6ff3u,0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,
    0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
};

static uint32_t fg_rotr32(uint32_t x, unsigned n) { return (x >> n) | (x << (32u - n)); }

static void fg_sha256_block(fg_sha256_t *s, const uint8_t *p)
{
    uint32_t w[64];
    for (unsigned i = 0; i < 16u; i++)
        w[i] = ((uint32_t)p[4*i] << 24) | ((uint32_t)p[4*i+1] << 16) |
               ((uint32_t)p[4*i+2] << 8) | (uint32_t)p[4*i+3];
    for (unsigned i = 16u; i < 64u; i++) {
        uint32_t s0 = fg_rotr32(w[i-15],7u) ^ fg_rotr32(w[i-15],18u) ^ (w[i-15] >> 3u);
        uint32_t s1 = fg_rotr32(w[i-2],17u) ^ fg_rotr32(w[i-2],19u) ^ (w[i-2] >> 10u);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    uint32_t a=s->h[0],b=s->h[1],c=s->h[2],d=s->h[3],e=s->h[4],f=s->h[5],
             g=s->h[6],h=s->h[7];
    for (unsigned i = 0; i < 64u; i++) {
        uint32_t S1 = fg_rotr32(e,6u) ^ fg_rotr32(e,11u) ^ fg_rotr32(e,25u);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + fg_sha_k[i] + w[i];
        uint32_t S0 = fg_rotr32(a,2u) ^ fg_rotr32(a,13u) ^ fg_rotr32(a,22u);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = S0 + maj;
        h=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
    }
    s->h[0]+=a; s->h[1]+=b; s->h[2]+=c; s->h[3]+=d;
    s->h[4]+=e; s->h[5]+=f; s->h[6]+=g; s->h[7]+=h;
}

static void fg_sha256_init(fg_sha256_t *s)
{
    s->h[0]=0x6a09e667u; s->h[1]=0xbb67ae85u; s->h[2]=0x3c6ef372u;
    s->h[3]=0xa54ff53au; s->h[4]=0x510e527fu; s->h[5]=0x9b05688cu;
    s->h[6]=0x1f83d9abu; s->h[7]=0x5be0cd19u;
    s->len_bits = 0; s->nblk = 0;
}

static void fg_sha256_update(fg_sha256_t *s, const uint8_t *p, size_t n)
{
    s->len_bits += (uint64_t)n * 8u;
    for (; n; p++, n--) {
        s->blk[s->nblk++] = *p;
        if (s->nblk == 64u) { fg_sha256_block(s, s->blk); s->nblk = 0; }
    }
}

static void fg_sha256_final(fg_sha256_t *s, uint8_t out[32])
{
    uint64_t bits = s->len_bits;
    uint8_t pad = 0x80u;
    fg_sha256_update(s, &pad, 1u);
    uint8_t z = 0u;
    while (s->nblk != 56u) fg_sha256_update(s, &z, 1u);
    for (int i = 7; i >= 0; i--) {
        uint8_t b = (uint8_t)(bits >> (8u * (unsigned)i));
        fg_sha256_update(s, &b, 1u);
    }
    for (unsigned i = 0; i < 8u; i++) {
        out[4*i]   = (uint8_t)(s->h[i] >> 24);
        out[4*i+1] = (uint8_t)(s->h[i] >> 16);
        out[4*i+2] = (uint8_t)(s->h[i] >> 8);
        out[4*i+3] = (uint8_t)(s->h[i]);
    }
}

/* ---- per-field scan stats + delta-vs-last-saved (ONE pass, FG2) --------- */
typedef struct {
    unsigned w, h;
    unsigned min_ch, max_ch;
    uint64_t sum_ch;            /* over 3 channels                     */
    uint8_t  sha[32];           /* rgb24 stream (alpha dropped)        */
    char     sha_hex[65];
} fg_stats_t;

typedef struct {
    int      have;              /* last-saved exists AND dims matched  */
    double   mae_vs_last;       /* rgb channel MAE vs last SAVED frame */
    double   frac_gt1;          /* pixels w/ max-channel |d| > 1       */
    double   frac_any;          /* pixels w/ any-bit channel delta     */
    unsigned max_abs;           /* max single-channel |delta|          */
} fg_delta_t;

typedef struct {
    int      enabled;           /* census+gate live (armed path only)  */
    FILE    *csv;
    char     csv_path[620];
    uint64_t mask_hi;           /* exclusive upper bound of mask bitmap */
    uint8_t *mask;              /* 1 bit / field index                  */
    int      mask_loaded;
    /* last SAVED frame representative (raw RGBA copy)                 */
    uint8_t *last_rgba;
    size_t   last_rgba_cap;
    unsigned last_w, last_h;
    unsigned last_max_ch, last_min_ch;
    int      last_valid;
    int      any_lit_saved;     /* a saved frame had max_ch > floor    */
    /* per-frame scratch                                                      */
    uint8_t *row3;              /* alpha-dropped row staging for sha   */
    unsigned row3_w;
    /* census bookkeeping (process-lifetime)                                 */
    uint64_t n_rows, n_saved, n_skipped;
    uint64_t cur_ord, cur_tick; /* stamped by fc_on_raise pre-scanout  */
    char     tok[224];          /* fg553={} token riding the FIELD line */
} fg553_t;

static fg553_t g_fg;

/* Load the offline forced-mask file. Format: '#'-comments + blank lines +
 * rows whose first token is the decimal field index (the gen script's class
 * columns ride along and are ignored here). Returns 1 loaded, 0 absent
 * (degraded: coverage-window frames would then depend on content rules —
 * disclosed LOUDLY, never silently). */
static int fg_mask_load(const char *dir)
{
    char path[620];
    snprintf(path, sizeof path, "%s/fg553_forced_mask.txt", dir);
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    uint64_t hi = 0;
    long *idxs = NULL; size_t n = 0, cap = 0;
    char line[256];
    while (fgets(line, sizeof line, f)) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') continue;
        char *end = NULL;
        long v = strtol(line, &end, 10);
        if (end == line || v < 0) continue;
        if ((uint64_t)v + 1 > hi) hi = (uint64_t)v + 1;
        if (n == cap) {
            cap = cap ? cap * 2 : 256;
            idxs = realloc(idxs, cap * sizeof *idxs);
        }
        idxs[n++] = v;
    }
    fclose(f);
    if (hi) {
        g_fg.mask = calloc((size_t)(hi / 8u + 1u), 1u);
        g_fg.mask_hi = hi;
        for (size_t i = 0; i < n; i++)
            g_fg.mask[idxs[i] / 8] |= (uint8_t)(1u << (idxs[i] % 8));
    }
    free(idxs);
    g_fg.mask_loaded = (hi != 0);
    return g_fg.mask_loaded;
}

static int fg_mask_has(uint64_t field)
{
    if (!g_fg.mask || field >= g_fg.mask_hi) return 0;
    return (g_fg.mask[field / 8] >> (field % 8)) & 1u;
}

/* Pure decision core (C-host-fixture testable): NO IO, NO state beyond the
 * planted inputs. Returns 1 save / 0 skip + writes the reason token. */
static int fg_decide(uint64_t field, unsigned max_ch, int dims_changed,
                     int have_last, unsigned last_max_ch, const fg_delta_t *d,
                     int any_lit_saved, int in_mask, char *reason, size_t cap)
{
    if (in_mask) { snprintf(reason, cap, "FORCED_MASK"); return 1; }
    if (have_last && dims_changed) { snprintf(reason, cap, "DIMS_CHANGED"); return 1; }
    if ((uint64_t)max_ch > FG_BLACK_FLOOR_MAX_CHANNEL) {
        if (!any_lit_saved) {
            snprintf(reason, cap, "RUN_START_REPRESENTATIVE");
            return 1;
        }
        int changed = !have_last;
        if (!changed) {
            if (last_max_ch <= FG_BLACK_FLOOR_MAX_CHANNEL) changed = 1;      /* floor->light */
            else if ((max_ch == 0u) != (last_max_ch == 0u)) changed = 1;     /* all-zero cat */
            else if (d && d->have &&
                     (d->frac_gt1 >= FG_CHANGED_DIFF_FRAC_GT1 ||
                      d->max_abs  >= FG_CHANGED_MAX_ABS_DELTA  ||
                      d->mae_vs_last > FG_CHANGED_MAE_GUARD))  changed = 1;
        }
        if (changed) { snprintf(reason, cap, "NONBLACK_CHANGED"); return 1; }
        if (field % FG_CONTINUITY_K == 0u) { snprintf(reason, cap, "CONTINUITY_K"); return 1; }
        snprintf(reason, cap, "SKIP_UNCHANGED_LIT");
        return 0;
    }
    /* black floor (max <= 1): the JV-non-discriminating family           */
    if (field % FG_CONTINUITY_K == 0u) { snprintf(reason, cap, "CONTINUITY_K"); return 1; }
    if (have_last && last_max_ch > FG_BLACK_FLOOR_MAX_CHANNEL) {
        /* light -> floor transition: the floor frame must become the new
         * representative, else a later skipped field would be resolved via
         * a LIGHT frame and lose its max-channel category (the adapter's
         * guarantee is category-faithful resolution — bias-to-save). */
        snprintf(reason, cap, "FLOOR_TRANSITION");
        return 1;
    }
    if (have_last && ((max_ch == 0u) != (last_max_ch == 0u))) {
        /* zero<->floor category flip at the floor: score_row's ALL-ZERO
         * branch keys on max==0, so a skipped frame may never be resolved
         * through a representative of the other category (bias-to-save). */
        snprintf(reason, cap, "ZERO_CAT_FLIP");
        return 1;
    }
    snprintf(reason, cap, "SKIP_BLACK_FLOOR");
    return 0;
}

/* Full gate: scan -> decide -> census row -> save/skip. */
/* IDS670 PROPOSED forward decl: fc_mkdir_p is defined further down this TU */
static int fc_mkdir_p(const char *path);

static int fg553_gate(const ijim_rdp_be_gate_img_t *img, void *user)
{
    (void)user;
    fg553_t *S = &g_fg;
    const unsigned w = img->w, h = img->h;
    const size_t px = (size_t)w * h;
    fg_stats_t st;
    memset(&st, 0, sizeof st);
    st.min_ch = 255u;
    fg_delta_t dl;
    memset(&dl, 0, sizeof dl);
    fg_sha256_t sha;
    fg_sha256_init(&sha);

    const int dims_match = S->last_valid && S->last_w == w && S->last_h == h;
    uint64_t gt1 = 0, any = 0;
    unsigned maxabs = 0;
    uint64_t dsum = 0;          /* sum |delta| over channels           */
    if (S->row3_w < w) {
        free(S->row3);
        /* RGB TRIPLES per pixel (row[3*x] stores, sha consumes w*3): the
         * buffer is 3 bytes/pixel, NOT w. (FG553 cam_new leg #1 heap-abort:
         * malloc(w) under `corrupted size vs. prev_size` after ~370 fields.)
         */
        S->row3 = malloc(3u * w);
        S->row3_w = S->row3 ? w : 0;
    }
    for (unsigned y = 0; y < h; y++) {
        const uint8_t *rp = img->rgba + (size_t)y * w * 4u;
        const uint8_t *lp = dims_match ? S->last_rgba + (size_t)y * w * 4u : NULL;
        uint8_t *row = S->row3;
        for (unsigned x = 0; x < w; x++) {
            const uint8_t *p = rp + 4u*x;
            unsigned r = p[0], g = p[1], b = p[2];
            if (row) { row[3u*x] = (uint8_t)r; row[3u*x+1] = (uint8_t)g; row[3u*x+2] = (uint8_t)b; }
            if (r < st.min_ch) st.min_ch = r;
            if (g < st.min_ch) st.min_ch = g;
            if (b < st.min_ch) st.min_ch = b;
            if (r > st.max_ch) st.max_ch = r;
            if (g > st.max_ch) st.max_ch = g;
            if (b > st.max_ch) st.max_ch = b;
            st.sum_ch += r + g + b;
            if (lp) {
                const uint8_t *q = lp + 4u*x;
                int dr = (int)r - q[0], dg = (int)g - q[1], db = (int)b - q[2];
                if (dr < 0) dr = -dr;
                if (dg < 0) dg = -dg;
                if (db < 0) db = -db;
                dsum += (uint64_t)(dr + dg + db);
                unsigned m = (unsigned)dr;
                if ((unsigned)dg > m) m = (unsigned)dg;
                if ((unsigned)db > m) m = (unsigned)db;
                if (m > maxabs) maxabs = m;
                if (m > 1u) gt1++;
                if (m > 0u) any++;
            }
        }
        if (row) fg_sha256_update(&sha, row, (size_t)w * 3u);
    }
    fg_sha256_final(&sha, st.sha);
    for (unsigned i = 0; i < 32u; i++)
        snprintf(st.sha_hex + 2u*i, 3u, "%02x", st.sha[i]);

    if (px) {
        dl.have = dims_match;
        dl.mae_vs_last = dims_match ? (double)dsum / ((double)px * 3.0) : 0.0;
        dl.frac_gt1 = dims_match ? (double)gt1 / (double)px : 0.0;
        dl.frac_any = dims_match ? (double)any / (double)px : 0.0;
        dl.max_abs = maxabs;
    }

    char reason[40];
    const int save = fg_decide(img->frame_index, st.max_ch,
                               S->last_valid && !dims_match, S->last_valid,
                               S->last_max_ch, &dl, S->any_lit_saved,
                               fg_mask_has(img->frame_index),
                               reason, sizeof reason);

    /* representative update on SAVE */
    if (save) {
        size_t need = px * 4u;
        if (S->last_rgba_cap < need) {
            free(S->last_rgba);
            S->last_rgba = malloc(need ? need : 1u);
            S->last_rgba_cap = S->last_rgba ? need : 0;
        }
        if (S->last_rgba && S->last_rgba_cap >= need) {
            memcpy(S->last_rgba, img->rgba, need);
            S->last_w = w; S->last_h = h;
            S->last_valid = 1;
        } else {
            S->last_valid = 0;   /* OOM: degrade to always-save? disclose: */
            S->last_w = S->last_h = 0;
        }
        S->last_max_ch = st.max_ch;
        S->last_min_ch = st.min_ch;
        if (st.max_ch > FG_BLACK_FLOOR_MAX_CHANNEL) S->any_lit_saved = 1;
    }

    /* census row (every consulted field, saved or skipped) */
    if (S->csv) {
        fprintf(S->csv, "%llu,%llu,%llu,%u,%u,%u,%u,%.6f,%s,%d,%s",
                (unsigned long long)img->frame_index,
                (unsigned long long)S->cur_ord, (unsigned long long)S->cur_tick,
                w, h, st.min_ch, st.max_ch,
                px ? (double)st.sum_ch / ((double)px * 3.0) : 0.0,
                st.sha_hex, save ? 1 : 0, reason);
        if (dl.have)
            fprintf(S->csv, ",%.6f,%.6f,%.6f,%u\n",
                    dl.mae_vs_last, dl.frac_gt1, dl.frac_any, dl.max_abs);
        else
            fprintf(S->csv, ",NA,NA,NA,NA\n");
        fflush(S->csv);
        S->n_rows++;
    }
    if (save) S->n_saved++; else S->n_skipped++;

    /* [instrumentDebtSweepIDS670 PROPOSED -- BELOW-FLOOR RETENTION CLASS]
     * A frame refused by SKIP_BLACK_FLOOR stays UNSCORED exactly as today
     * (census row, save decision, representative state, counters all untouched),
     * but with the diagnostic sentinel ON we keep a clearly-labeled copy in a
     * SEPARATE subdirectory (<capture_dir>/below_floor/bf_f_i228_NNNN.png) so
     * dark-band interior geometry becomes measurable instead of silently deleted.
     * Default OFF => zero behavior/artifact delta for every archived posture. */
    if (!save && strcmp(reason, "SKIP_BLACK_FLOOR") == 0) {
        static int bf_retain = -1;          /* lazy env read; -1 = unread   */
        static int bf_dir_ok = 0;
        if (bf_retain < 0) {
            const char *e = getenv("IJIM_FIELDCAPI228_BELOWFLOOR_RETAIN");
            bf_retain = (e && e[0] == '1') ? 1 : 0;
        }
        if (bf_retain) {
            char bfp[700];
            if (!bf_dir_ok) {
                snprintf(bfp, sizeof bfp, "%s/below_floor", g_fc_dir);
                bf_dir_ok = (fc_mkdir_p(bfp) == 0);
                fprintf(stderr, "[fieldcap] BELOW-FLOOR-CLASS dir='%s' ok=%d\n",
                        bfp, bf_dir_ok);
            }
            if (bf_dir_ok) {
                snprintf(bfp, sizeof bfp,
                         "%s/below_floor/bf_f_i228_%04llu.png",
                         g_fc_dir, (unsigned long long)img->frame_index);
                const int erc = ijim_rdp_be_encode_rgba_png_file(img->rgba, w, h, bfp);
                fprintf(stderr, "[fieldcap] BELOW-FLOOR-RETAIN n=%llu max_ch=%u "
                        "enc_rc=%d path='%s' class=UNSCORED census_unaffected=1\n",
                        (unsigned long long)img->frame_index, st.max_ch, erc, bfp);
            }
        }
    }

    snprintf(S->tok, sizeof S->tok,
             " fg553={saved=%d reason=%s min=%u max=%u sha=%.16s}",
             save, reason, st.min_ch, st.max_ch, st.sha_hex);
    return save;
}

static void fg553_arm(const char *dir)
{
    fg553_t *S = &g_fg;
    snprintf(S->csv_path, sizeof S->csv_path, "%s/census.csv", dir);
    (void)fg_mask_load(dir);
    S->csv = fopen(S->csv_path, "w");
    if (S->csv) {
        fprintf(S->csv, "%s",
                "field,ordinal,tick,width,height,min_channel,max_channel,mean_channel,sha256_rgb24,saved,reason,mae_vs_last_saved,diff_pixel_frac_gt1,diff_pixel_frac_any,max_abs_delta_vs_last_saved\n");
        fflush(S->csv);
    }
    fprintf(stderr, "[fieldcap] FG553 census='%s' forced_mask=%s(bitmap_hi=%llu) "
            "black_floor_max_channel=%u(jv_contract litScorePrepJV466) "
            "changed={frac_gt1>=%.3f OR max_abs>=%u OR mae_vs_saved>%.1f OR cat-flip} "
            "continuity_K=%u gate=pre-encode(backend ijim_rdp_be_set_write_gate)\n",
            S->csv_path, S->mask_loaded ? "LOADED" : "ABSENT(leg-driver-defect:coverage-window-frames-depend-on-content-rules)",
            (unsigned long long)(S->mask_loaded ? S->mask_hi : 0u),
            FG_BLACK_FLOOR_MAX_CHANNEL, FG_CHANGED_DIFF_FRAC_GT1,
            FG_CHANGED_MAX_ABS_DELTA, FG_CHANGED_MAE_GUARD, FG_CONTINUITY_K);
    if (!S->csv)
        fprintf(stderr, "[fieldcap] FG553 CENSUS-OPEN-FAILED path='%s' errno=%d — "
                "gating stays DISABLED (legacy unconditional writer; no evidence "
                "may be skipped without census)\n", S->csv_path, errno);
    if (S->csv) {
        ijim_rdp_be_set_write_gate(fg553_gate, NULL);
        S->enabled = 1;
    }
}
/* ===== [frameGateFG553 END] =============================================== */

/* mkdir-one-level-at-a-time over the path (no shell, no system()). */
static int fc_mkdir_p(const char *path)
{
    char tmp[512];
    size_t n = strlen(path);
    if (n == 0 || n >= sizeof tmp) return -1;
    memcpy(tmp, path, n + 1);
    for (size_t i = 1; i < n; i++) {
        if (tmp[i] != '/') continue;
        tmp[i] = '\0';
        if (mkdir(tmp, 0755) != 0 && errno != EEXIST) return -1;
        tmp[i] = '/';
    }
    if (mkdir(tmp, 0755) != 0 && errno != EEXIST) return -1;
    return 0;
}

/* [feedWallCF372 CF2] GBI opcode-byte -> name (CITED vocabulary, GLideN64
 * src/GBI.h:241-267 as transcribed in docs/dlStreamDecodeW1_impl_2026-11-21.md
 * §4; NO code copied). Returns NULL for bytes outside the transcribed set so the
 * census never invents a name. */
static const char *fc_gbi_name(unsigned tag)
{
    switch (tag) {
    case 0xFF: return "SETCIMG";
    case 0xFE: return "SETZIMG";
    case 0xFD: return "SETTIMG";
    case 0xFC: return "SETCOMBINE";
    case 0xFB: return "SETENVCOLOR";
    case 0xFA: return "SETPRIMCOLOR";
    case 0xF9: return "SETBLENDCOLOR";
    case 0xF8: return "SETFOGCOLOR";
    case 0xF7: return "SETFILLCOLOR";
    case 0xF6: return "FILLRECT";
    case 0xF5: return "SETTILE";
    case 0xF4: return "LOADTILE";
    case 0xF3: return "LOADBLOCK";
    case 0xF2: return "SETTILESIZE";
    case 0xF1: return "LOADTLUT";
    case 0xEF: return "RDPSETOTHERMODE";
    case 0xEE: return "SETPRIMDEPTH";
    case 0xED: return "SETSCISSOR";
    case 0xEC: return "SETCONVERT";
    case 0xEB: return "SETKEYR";
    case 0xEA: return "SETKEYGB";
    case 0xE9: return "RDPFULLSYNC";
    case 0xE8: return "RDPTILESYNC";
    case 0xE7: return "RDPPIPESYNC";
    case 0xE6: return "RDPLOADSYNC";
    case 0xE5: return "TEXRECTFLIP";
    case 0xE4: return "TEXRECT";
    /* [triangleSpaceTS564] RDP render-group triangle variants (op6 0x08-0x0f). */
    case 0xC8: return "TRI_UNSHADED";
    case 0xC9: return "TRI_UNSHADED_Z";
    case 0xCA: return "TRI_TEX";
    case 0xCB: return "TRI_TEX_Z";
    case 0xCC: return "TRI_SHADED";
    case 0xCD: return "TRI_SHADED_Z";
    case 0xCE: return "TRI_SHADED_TEX";
    case 0xCF: return "TRI_SHADED_TEX_Z";
    default:   return NULL;
    }
}

/* [feedWallCF372 CF2] Read-only census of one DPC bracket. Walks [ks,ke) with
 * the EXACT command-space length law the feed walker uses (rdp_be_impl.cpp
 * ijim_rdp_be_dpc_range: op6=(w0>>24)&0x3F; 4 words for 0x24/0x25 texrect,
 * 2 words for Nop+specials, honest stop otherwise) so the tally describes what
 * ijim_rdp_be_dpc_range ACTUALLY enqueued, not a different framing. Tracks the
 * current color-image (SETCIMG w1&0xFFFFFF), the last fill color (SETFILLCOLOR
 * w1) and every FILLRECT destination (cimg at fill time) — the exact
 * near-white-vs-displayed-bank evidence the brief asks to adjudicate. ZERO writes:
 * pure ijim_mem_read32 reads. out_* may be NULL. */
typedef struct {
    unsigned cmds;
    unsigned tag_hist[256];
    uint32_t last_cimg;
    uint32_t last_fill;
    /* up to 8 fill (color,dest) pairs recorded verbatim per bracket */
    uint32_t fill_color[8];
    uint32_t fill_dest[8];
    unsigned nfill;
    int      stopped_unknown;   /* walker would stop at an unframed op */
    uint32_t stop_tag;
    uint32_t stop_addr;
} fc_census_t;

static void fc_census_bracket(uint32_t ks, uint32_t ke, fc_census_t *c)
{
    memset(c, 0, sizeof *c);
    uint32_t cur = ks;
    for (;;) {
        uint32_t w0 = 0;
        if (ijim_mem_read32(g_fc_mem, cur, &w0) != 0) break;
        const unsigned op6 = (w0 >> 24) & 0x3Fu;
        const unsigned tag = (w0 >> 24) & 0xFFu;
        unsigned nwords;
        if (op6 == 0x24u || op6 == 0x25u) {
            nwords = 4u;
        } else if (op6 == 0x00u ||
                   (op6 >= 0x26u && op6 <= 0x3fu)) {
            nwords = 2u;
        } else if (op6 >= 0x08u && op6 <= 0x0fu) {
            /* [triangleSpaceTS564] Mirror the walker's render-group framing
             * EXACTLY (rdp_be_impl.cpp triangleSpaceTS564 block): the RSP-
             * converted triangle family now flows through the walker, so the
             * census must frame it too or it would falsely report a halt on a
             * bracket the walker actually enqueues. Lengths per ares render.cpp
             * fetch sequence (header+edge+shade+texture+zbuffer). */
            static const unsigned tri_words[8] = {8, 12, 24, 28, 24, 28, 40, 44};
            nwords = tri_words[op6 - 0x08u];
        } else {
            c->stopped_unknown = 1;
            c->stop_tag = tag;
            c->stop_addr = cur;
            break;
        }
        if (cur + nwords * 4u > ke) break;   /* truncated tail: refuse rest */
        uint32_t w1 = 0;
        if (ijim_mem_read32(g_fc_mem, cur + 4u, &w1) != 0) break;
        c->tag_hist[tag]++;
        c->cmds++;
        if (tag == 0xFFu) c->last_cimg = w1 & 0x00FFFFFFu;
        else if (tag == 0xF7u) c->last_fill = w1;
        else if (tag == 0xF6u) {
            if (c->nfill < 8u) {
                c->fill_color[c->nfill] = c->last_fill;
                c->fill_dest[c->nfill]  = c->last_cimg;
                c->nfill++;
            }
        }
        cur += nwords * 4u;
    }
}

/* Render the census tag histogram as a compact "NAME:count NAME:count" string
 * ordered by first appearance in the bracket (stable, human-readable). */
static void fc_census_hist_str(const fc_census_t *c, char *buf, size_t cap)
{
    size_t n = 0;
    buf[0] = '\0';
    /* Re-walk tag order by scanning the tag space in descending GBI order is not
     * meaningful; instead emit sorted-by-tag for determinism. */
    for (unsigned t = 0; t < 256u; t++) {
        if (!c->tag_hist[t]) continue;
        const char *nm = fc_gbi_name(t);
        int w = snprintf(buf + n, cap - n, "%s%s:0x%02X=%u",
                        n ? " " : "", nm ? nm : "UNK", t, c->tag_hist[t]);
        if (w < 0 || (size_t)w >= cap - n) break;
        n += (size_t)w;
    }
}

/* [haltFieldKX399 KX1] Per-field halt census + the pure token composer.
 *
 * Split out of fc_feed_new_kicks so the HALTED-FIELD GRAMMAR is testable
 * without a REAL renderer build: the census is what the feed loop accumulates
 * from the backend's per-walk verdict, and fc_halt_token() is the ONLY place
 * that turns a census into text. A host fixture can drive fc_halt_token() with
 * planted censuses (including halt classes no STUB build can ever produce) and
 * pin the exact bytes, while a source-pin proves fc_feed_new_kicks actually
 * fills the census from ijim_rdp_be_last_walk_stop() and actually calls this
 * composer -- so neither the wiring nor the grammar can be silently dropped.
 *
 * Discrimination is TWO-SIDED on purpose: the composer is pinned to emit
 * HALTED-AT-<cls> on a halted census AND NONE on a complete census, so a
 * mutant that hardcodes either answer fails one of the two legs. */
typedef struct {
    unsigned walked;                   /* brackets the walker actually walked */
    unsigned refused;                  /* named refusal before any walk       */
    unsigned halted;                   /* walks that stopped before span end  */
    char     cls[40];                  /* FIRST halt's stable class, or ""    */
    uint32_t stop_op6;                 /* FIRST halt's dispatch key          */
    uint32_t stop_va;                  /* FIRST halt's first-never-fed word  */
    unsigned long long unfed_words;    /* summed over this field's halts     */
    unsigned long long unfed_cmds_min; /* summed lower bound, same field     */
} fc_halt_census_t;

static void fc_halt_token(const fc_halt_census_t *h, char *buf, size_t cap)
{
    if (h->walked == 0u) {
        snprintf(buf, cap, "halted=NOTHING-FED refused=%u", h->refused);
    } else if (h->halted == 0u) {
        snprintf(buf, cap, "halted=NONE refused=%u", h->refused);
    } else {
        snprintf(buf, cap,
                 "halted=HALTED-AT-%s refused=%u halt_brackets=%u "
                 "stop_op6=0x%08X stop_va=0x%08X unfed_words=%llu "
                 "cmds_never_enqueued>=%llu",
                 h->cls[0] ? h->cls : "UNNAMED", h->refused, h->halted,
                 h->stop_op6, h->stop_va,
                 (unsigned long long)h->unfed_words,
                 (unsigned long long)h->unfed_cmds_min);
    }
}

/* [feedWallCF372 CF1] Feed every DPC bracket produced since the last field,
 * immediately before this field's scanout. Returns a short human summary already
 * formatted into `sum`. This is the live feed: the renderer consumes the ROM's
 * own display lists as they are produced, so the framebuffer the scanout reads
 * reflects real rasterization rather than an unfed stage.
 *
 * [haltFieldKX399 KX1] HALT VISIBILITY ADOPTION (zero-knob, additive).
 * The walker already KNEW when it stopped before consuming a bracket; Lane
 * stopLoudVH389 gave that knowledge a public outcome channel
 * (ijim_rdp_be_last_walk_stop / ijim_rdp_walk_stop_info_t, populated by
 * g_walk_stop in rdp_be_impl.cpp OUTSIDE BackendState so it survives re-arm),
 * and fixed the [of92] stdout FEED row to say COMPLETE vs HALTED-AT-<class>.
 * This seam -- the CAPTURE leg's own FEED{} summary -- was that lane's table
 * row S4: a truncated bracket was still counted in `new_brackets=`/`cmds=`
 * with no halted field at all, so a black captured frame could be read as
 * "nothing was drawn" when in truth our walker stopped mid-list.
 *
 * WHAT IS FED AND WHEN IS UNCHANGED: the dpc_range call-site, its arguments,
 * the bracket iteration order and the scanout that follows are byte-for-byte
 * the feedWallCF372 machinery. This only READS the verdict the walk already
 * produced and prints it. No getenv sentinel (Zero-Knob Direct: this reports a
 * condition the walker already knew).
 *
 * THREE-STATE TRUTHFUL DEFAULT (KX2) -- `halted=` is ALWAYS present on the
 * FEED{} line and takes exactly one of:
 *   NOTHING-FED      no bracket was consumed by the walker this field
 *                   (no new kick, or every new bracket was empty /
 *                    ring-evicted / refused before any walk)
 *   NONE             >=1 bracket was consumed and EVERY walk ran to the
 *                   span end -- the capture-seam analogue of the of92
 *                   row's COMPLETE
 *   HALTED-AT-<cls>  >=1 bracket's walk stopped BEFORE the span end; the
 *                   class is the backend's stable literal (TRIANGLE-SPACE,
 *                   INVALID-IN-DP, TAIL-TRUNCATION, UNREADABLE,
 *                   RECORD-OVERRUN, RECORD-UNREADABLE)
 * The reason the field cannot be printed only-when-halted: a bracket whose
 * FIRST word halts the walker enqueues ZERO commands, so it lands in the
 * n<=0 bucket and `new_brackets=0 cmds=0` would then be indistinguishable
 * from "no bracket was fed at all" -- the exact silent-success misread this
 * lane exists to close. `refused=` (also new, additive) names the
 * pre-walk-refusal count so NOTHING-FED is interpretable on sight.
 *
 * UNARMED BYTE-PURITY: fc_feed_new_kicks runs ONLY from fc_on_raise, which
 * is registered ONLY by ijim_fieldcap_arm() when IJIM_FIELDCAPI228_DIR is
 * set. A leg with the capture seam unarmed emits no FEED{} line and therefore
 * NO `halted` token anywhere, and this file writes STDERR only -- the plain
 * stdout stream literal is untouched. */
/* [bfc742] atexit target for the presence-gated capture census (C linkage:
 * no lambdas in this TU). */
static void bfc742_print_capture_census(void)
{
    unsigned long long ok = 0, big = 0, dmem = 0;
    ijim_rspexec_dpc_capture_census(&ok, &big, &dmem);
    fprintf(stderr, "[bfc742] CAPTURE-CENSUS certified=%llu oversized=%llu "
            "dmem=%llu\n", ok, big, dmem);
}

/* [bfc742] Presence-gated (_DBG class) one-shot registration of the capture
 * census disclosure. Kept OUT of fc_feed_new_kicks's body so the KXA13
 * zero-knob pin on the halt machinery stays honest: this gate registers a
 * stderr-only diagnostic; it gates NO production decision (the overlay is
 * adopted whenever certified bytes exist, knob or no knob). */
static void bfc742_maybe_arm_census_witness(void)
{
    static bool done = false;
    if (done || !getenv("IJIM_DBG_BFC742_CAPTURE")) return;
    done = true;
    atexit(bfc742_print_capture_census);
}

static void fc_feed_new_kicks(char *sum, size_t cap)
{
    bfc742_maybe_arm_census_witness();   /* [bfc742] stderr witness only */
#if defined(__GNUC__) && !defined(_WIN32)
    __attribute__((weak)) extern void ijim_rspexec_async_sync(void);
    if (ijim_rspexec_async_sync) ijim_rspexec_async_sync();
#endif
    const uint64_t kt = ijim_rspexec_dpc_kick_total();
    unsigned this_brackets = 0, this_cmds = 0, this_empty = 0, this_evicted = 0;
    fc_halt_census_t hc;
    char fills[256]; fills[0] = '\0';
    char hist[512];  hist[0]  = '\0';
    size_t fn = 0;

    memset(&hc, 0, sizeof hc);
    /* [saveLoadFreezeFix] Live-load cursor resync: ckpt restore rewinds the
     * producer total (rx_dpc_ckpt_load) and zeroes the ring, but this host
     * cursor is not checkpointed — kt < cursor would starve the feed for
     * the whole save->load span. Re-anchor like the eviction clamp. */
    if (kt < g_fc_kick_fed) {
        fprintf(stderr, "[saveLoadFreezeFix] KICKRESYNC site=fieldcap kt=%llu kick_fed=%llu\n",
                (unsigned long long)kt, (unsigned long long)g_fc_kick_fed);
        g_fc_kick_fed = kt;
    }
    if (kt > g_fc_kick_fed) {
        /* Guard: the ring holds the newest RING entries (ask the PRODUCER
         * for the true capacity — [bracketResumeBRK565]: a mirrored 64
         * literal here silently evicted 751 real streaming brackets per
         * field while the ledger itself held 1024). If the cursor lags by
         * more than that, the oldest unfed brackets are gone; count them
         * honestly. */
        const uint64_t ring = (uint64_t)ijim_rspexec_dpc_kick_ring();
        if (ring != 0u && kt - g_fc_kick_fed > ring) {
            this_evicted = (unsigned)(kt - g_fc_kick_fed - ring);
            g_fc_kick_fed = kt - ring;
        }
        ijim_rdp_be_dpc_batch_begin();
        for (uint64_t k = g_fc_kick_fed; k < kt; k++) {
            uint32_t ks = 0, ke = 0;
            if (ijim_rspexec_dpc_kick_get(k, &ks, &ke) != 0) {
                this_evicted++;
                g_fc_feed_evicted++;
                continue;
            }
            if (ke <= ks) { this_empty++; g_fc_feed_empty++; continue; }
            /* [bfc742] FETCH-IMMEDIACY: adopt the operand bytes the DPC model
             * latched at the instant this bracket's DPC_END write closed them
             * (ares io.cpp:85 flushCommands->render + vulkan/vulkan.cpp:94-109
             * fetch-at-END law). Uncertified brackets (nwords==0: oversized or
             * dmem-sourced) keep today's exact walk-time reads. */
            const uint32_t *kw = NULL; unsigned knw = 0;
            ijim_rspexec_dpc_kick_get_captured(k, &kw, &knw);
            ijim_rdp_be_span_overlay_t ov;
            ov.words = kw; ov.base_vaddr = ks; ov.nwords = knw;
            uint32_t dcur = 0;
            long n = kw ? ijim_rdp_be_dpc_range_ex(ks, ke, &dcur, &ov)
                        : ijim_rdp_be_dpc_range(ks, ke, &dcur);
            /* [bracketResumeBRK565] The walker may have RESUMED a previously
             * abandoned bracket: if this kick is a forward DPC_END extension
             * of a window whose walk halted mid-command, the walk actually
             * started at the refused command's BASE (below ks), not at ks.
             * The census must describe what the walker ENQUEUED (same law as
             * its own header: "so the tally describes what ijim_rdp_be_dpc_range
             * ACTUALLY enqueued"), so it runs on the ACTUAL walk base. The
             * census is pure ijim_mem_read32 reads and moved to AFTER the
             * walk; the haltFieldKX399 consult-immediately-after-walk law
             * below is untouched. */
            uint32_t walk_base = ks;
            uint32_t rb = ks; int rs = 0;
            ijim_rdp_be_last_walk_resume(&rb, &rs);
            if (rs) walk_base = rb;   /* trust the verdict ONLY when it fired */
            fc_census_t c;
            fc_census_bracket(walk_base, ke, &c);
            /* [haltFieldKX399 KX1] Read the verdict the walk ALREADY produced.
             * Consulted IMMEDIATELY after the walk and before any other walker
             * call: this seam issues exactly one dpc_range per bracket and no
             * other walker in between, so the per-call verdict cannot be
             * stolen by a later span. The backend resets g_walk_stop at ENTRY
             * of every walk (stopLoudVH389 fresh-verdict law), so a refusal
             * here cannot inherit a previous bracket's halt either. */
            ijim_rdp_walk_stop_info_t ws;
            ijim_rdp_be_last_walk_stop(&ws);
            if (n > 0 || ws.halted) {
                /* The walker actually walked this bracket: either commands went
                 * out, or it stopped before even one went out (a halt at the
                 * FIRST word enqueues zero and returns E_RANGE -- counting it
                 * as "refused before walking" would erase exactly the
                 * truncation this field exists to disclose). */
                hc.walked++;
                if (ws.halted) {
                    hc.halted++;
                    g_fc_feed_halted++;
                    hc.unfed_words    += ws.unfed_words;
                    hc.unfed_cmds_min += ws.unfed_cmds_min;
                    if (hc.cls[0] == '\0') {   /* first halt of this field */
                        snprintf(hc.cls, sizeof hc.cls, "%s",
                                 ws.cls ? ws.cls : "UNNAMED");
                        hc.stop_op6 = ws.stop_op6;
                        hc.stop_va  = ws.stop_va;
                    }
                }
            } else {
                hc.refused++;
            }
            if (n > 0) {
                this_brackets++;
                this_cmds += (unsigned)n;
                g_fc_feed_brackets++;
                g_fc_feed_cmds += (unsigned long long)n;
                /* Record fill (color->dest) pairs once per bracket for the
                 * bank-origin evidence (only the first bracket that has them). */
                for (unsigned f = 0; f < c.nfill && fn + 64 < sizeof fills; f++) {
                    int w = snprintf(fills + fn, sizeof fills - fn,
                                     "%s0x%08X->0x%06X",
                                     fn ? "," : "",
                                     c.fill_color[f], c.fill_dest[f]);
                    if (w < 0 || (size_t)w >= sizeof fills - fn) break;
                    fn += (size_t)w;
                }
                if (hist[0] == '\0') fc_census_hist_str(&c, hist, sizeof hist);
            } else {
                g_fc_feed_err++;
            }
        }
        ijim_rdp_be_dpc_batch_end();
        g_fc_kick_fed = kt;
    }
    /* [haltFieldKX399] The halted= token is APPENDED after the existing
     * tags{...} so the whole pre-existing FEED{} text stays a strict byte
     * prefix of the new line (the byte-identical-prefix audit property
     * fixALiteTS388 / latchCanonGZ396 preserved); only the closing brace
     * moves. No existing token is renamed, removed, or reordered. */
    char haltok[256];
    fc_halt_token(&hc, haltok, sizeof haltok);
    snprintf(sum, cap,
             "FEED{new_brackets=%u cmds=%u empty=%u evicted=%u "
             "cum_brackets=%llu cum_cmds=%llu fills=[%s] tags{%s} %s}",
             this_brackets, this_cmds, this_empty, this_evicted,
             (unsigned long long)g_fc_feed_brackets,
             (unsigned long long)g_fc_feed_cmds, fills, hist, haltok);
    /* [bracketResumeBRK565] EXACT content-throughput census, STDERR-ONLY and
     * strictly OUTSIDE the frozen FEED{} grammar (haltFieldKX399 pins that
     * grammar byte-for-byte; this line rides beside it, never inside it).
     * Printed only on fields where the walker actually enqueued triangles,
     * so a leg with zero triangle content adds ZERO bytes. The tags{} token
     * above describes only the field's FIRST bracket and under-counts in
     * retail's one-triangle-per-bracket streaming pattern; this census is
     * exact at the enqueue point (ijim_rdp_be_tri_enqueue_total). */
    {
        uint64_t te = ijim_rdp_be_tri_enqueue_total();
        if (te != g_fc_brk565_tri_prev) {
            fprintf(stderr, "[fieldcap] BRK565-CENSUS this_tri=%llu "
                    "cum_tri=%llu cum_brackets=%llu cum_resume=%llu\n",
                    (unsigned long long)(te - g_fc_brk565_tri_prev),
                    (unsigned long long)te,
                    (unsigned long long)g_fc_feed_brackets,
                    (unsigned long long)ijim_rdp_be_bracket_resume_total());
            g_fc_brk565_tri_prev = te;
        }
    }
}

/* [feedWallCF372 CF2] Direct framebuffer probe: after the scanout has flushed
 * the fed display lists and written its device-path writes back into the bound
 * RDRAM, read the DISPLAYED bank (the VI DRAM_ADDRESS origin) and report the
 * max byte + nonzero 32-bit word count over one frame's worth of bytes. This is
 * the ground-truth answer to "does ANY non-zero word land in the scanned
 * framebuffer after feeding" -- independent of the PNG sampler's content token.
 * Read-only against g_fc_mem->phys. */
static void fc_probe_displayed_bank(uint32_t origin, char *buf, size_t cap)
{
    if (!g_fc_mem || !g_fc_mem->phys) {
        snprintf(buf, cap, "FBPROBE{no_mem}");
        return;
    }
    const uint64_t base = origin & 0x00FFFFFFull;
    /* one frame's worth at 16bpp, width<=1024, height<=480 -> <= 0x1E0000;
     * clamp to the store size. */
    uint64_t span = 0x40000ull;   /* 256 KiB covers 512x256x2 with margin */
    if (base >= g_fc_mem->size) {
        snprintf(buf, cap, "FBPROBE{origin=0x%06llX beyond_store size=0x%llX}",
                 (unsigned long long)base, (unsigned long long)g_fc_mem->size);
        return;
    }
    if (span > g_fc_mem->size - base) span = g_fc_mem->size - base;
    const uint8_t *p = g_fc_mem->phys + base;
    unsigned maxb = 0;
    uint64_t nz_words = 0, words = span / 4u;
    uint32_t first[4] = {0,0,0,0};
    for (uint64_t i = 0; i < words; i++) {
        uint32_t w = 0u;
        memcpy(&w, p + 4u * i, 4u);
        if (w != 0u) nz_words++;
        for (int b = 0; b < 4; b++) if (p[4*i+b] > maxb) maxb = p[4*i+b];
        if (i < 4) first[i] = w;
    }
    snprintf(buf, cap,
             "FBPROBE{bank=0x%06llX span=0x%llX max_byte=%u nonzero_words=%llu/%llu "
             "w0=0x%08X w1=0x%08X w2=0x%08X w3=0x%08X}",
             (unsigned long long)base, (unsigned long long)span, maxb,
             (unsigned long long)nz_words, (unsigned long long)words,
             first[0], first[1], first[2], first[3]);
}

/* [fixALiteTS388 FIX-A-lite] Dual-latch capture seam.
 *
 * WHY: the raise observer (fc_on_raise) latches VI.io[] INSIDE the coincidence
 * raise (cycle line VI_V_INTR>>1 = 1 for this ROM), BEFORE the guest's
 * retrace-authored framebuffer flip that lands ~5 ticks later; the reference
 * corpus snapshots at Ares' scanout-refresh line (vstart>>1 = 18). So a
 * raise-latched register file describes field N-1 relative to the pixels field
 * N shows (docs/fieldPhaseQO385_impl_2026-11-26.md SS4/SS6). The fix is to
 * ALSO latch a SAME-FIELD copy at the refresh line and emit BOTH on the SAME
 * [fieldcap] FIELD line, so downstream joins stay stable and NO pixel/frame
 * artifact index moves (the PNG is still written by the scanout at the raise;
 * only the witness-line emission is deferred to the refresh, where both latches
 * are finally available for one field).
 *
 * The raise-time observation (feed + scanout + capture + FBPROBE) is kept
 * BIT-IDENTICAL to Lane feedWallCF372's just-banked machinery: fc_feed_new_kicks
 * then ijim_rdp_be_scanout then fc_probe_displayed_bank all still run at the
 * raise, with the same arguments. Only the fprintf is moved out of fc_on_raise
 * into fc_on_refresh (and the stale-pending flush), so WHAT is fed and WHEN
 * brackets are consumed is unchanged. The refresh observer only READS io[].
 *
 * EMISSION ORDERING / TAIL: each raise stashes its field; the refresh of the
 * SAME cycle (52,598 ticks later, still inside the field period) prints it. If a
 * refresh is ever skipped (vstart reprogrammed mid-cycle), the NEXT raise flushes
 * the stale pending with io_refresh=UNOBSERVED rather than dropping it. The only
 * field that can stay unprinted is the final one on a leg that stops inside the
 * 17-line window between its raise and its refresh; its PNG is still written at
 * the raise (frame truth is the rgb24 files, not the witness line), so no pixel
 * artifact is lost — disclosed honestly. */
typedef struct {
    int          valid;
    uint64_t     field, ord, tick;
    int          rc;
    unsigned     w, h;
    char         png[640];
    uint32_t     io[14];
    unsigned     mask;
    /* [haltFieldKX399] widened 1024 -> 1536: the FEED{} summary now carries
     * the appended halted= token (up to ~256 bytes) on top of the pre-existing
     * fills[256]+tags[512] payload, and a truncated tail would cut off the
     * very halt truth this seam exists to disclose. Witness-line buffer only:
     * NO pixel/frame artifact index, name, or byte is affected. */
    char         feedsum[1536];
    char         fbprobe[256];
    /* [frameGateFG553] census/gate verdict token riding the FIELD line tail
     * (appended AFTER the refresh tokens — every pre-FG553 token stays a
     * strict byte prefix of the line, the fixALiteTS388 audit property). */
    char         fg553[224];
    /* [pacingParityPACE585 RS-E1] interlace-config witness appended LAST after
     * fg553 (same append-token precedent): the guest's VI_CONTROL bit6 SERRATE
     * value at this raise plus our composition field-phase class. WHY: the
     * reference oracle carries serrate per field while our line previously made
     * it observable ONLY as raw ctrl bit 0x40; rspExpandTruthRSPF579 measured
     * ours presenting a single phase always. The class name states OUR model
     * truth: no field-parity register participates in raise cadence or scanout
     * anywhere in this tree (raise fires at fixed cycle line VI_V_INTR>>1==1),
     * so with serrate configured the presentation is FIXED-SINGLE-PHASE; with
     * serrate clear the stream is progressive and parity does not apply.
     * STDERR-ONLY witness: stdout XNORM untouched by construction. */
    char         rs585[96];
    /* [viFieldParityFeedVIF612] VI-word-4 parity-feed witness appended LAST
     * after rs585 (same append-token precedent): the EXACT modeled
     * V_CURRENT_LINE word this field's scanout had installed, its bit(0)
     * raster-field parity, and the attestation class. Replaces rsE585's
     * FIXED-SINGLE-PHASE model-truth ONLY once the backend actually receives
     * live parity (fence-patched build); until then the line honestly prints
     * FENCE-PENDING and NOTHING is fed (rs585 stays true for that build).
     * STDERR-ONLY witness: stdout XNORM untouched by construction. */
    char         vcur612[128];
} fc_pending_t;

static fc_pending_t g_fc_pending;

/* Emit one [fieldcap] FIELD line. The prefix (everything through the FBPROBE
 * token) is byte-identical to the pre-FIX-A line; the io_refresh{...} +
 * latch + refresh_tick tokens are appended so existing token joins are
 * undisturbed. refresh_io==NULL prints io_refresh=UNOBSERVED (a field whose
 * refresh line never fired before it was flushed). */
static void fc_emit_line(const fc_pending_t *p, const uint32_t *refresh_io,
                        uint64_t refresh_tick)
{
    if (refresh_io) {
        fprintf(stderr,
            "[fieldcap] FIELD n=%llu ord=%llu tick=%llu scan_rc=%d dims=%ux%u "
            "out='%s' io={ctrl=0x%08X orig=0x%06X hwidth=%u vsync=0x%08X "
            "hvideo=0x%08X vvideo=0x%08X xs=0x%08X ys=0x%08X} wmask=0x%04X %s %s %s "
            "io_refresh={ctrl=0x%08X orig=0x%06X hwidth=%u vsync=0x%08X "
            "hvideo=0x%08X vvideo=0x%08X xs=0x%08X ys=0x%08X} "
            "latch=RAISE+REFRESH refresh_tick=%llu%s%s%s\n",
            (unsigned long long)p->field, (unsigned long long)p->ord,
            (unsigned long long)p->tick, p->rc, p->w, p->h, p->png,
            p->io[0], p->io[1] & 0xFFFFFFu, p->io[2] & 0xFFFu, p->io[6],
            p->io[9], p->io[10], p->io[12], p->io[13], p->mask,
            p->rc == IJIM_RDP_BE_OK ? "CAPTURED" : "REFUSED(named-by-backend)",
            p->feedsum, p->fbprobe,
            refresh_io[0], refresh_io[1] & 0xFFFFFFu, refresh_io[2] & 0xFFFu,
            refresh_io[6], refresh_io[9], refresh_io[10], refresh_io[12],
            refresh_io[13], (unsigned long long)refresh_tick, p->fg553,
            p->rs585, p->vcur612);
    } else {
        fprintf(stderr,
            "[fieldcap] FIELD n=%llu ord=%llu tick=%llu scan_rc=%d dims=%ux%u "
            "out='%s' io={ctrl=0x%08X orig=0x%06X hwidth=%u vsync=0x%08X "
            "hvideo=0x%08X vvideo=0x%08X xs=0x%08X ys=0x%08X} wmask=0x%04X %s %s %s "
            "io_refresh=UNOBSERVED latch=RAISE-ONLY refresh_tick=0%s%s%s\n",
            (unsigned long long)p->field, (unsigned long long)p->ord,
            (unsigned long long)p->tick, p->rc, p->w, p->h, p->png,
            p->io[0], p->io[1] & 0xFFFFFFu, p->io[2] & 0xFFFu, p->io[6],
            p->io[9], p->io[10], p->io[12], p->io[13], p->mask,
            p->rc == IJIM_RDP_BE_OK ? "CAPTURED" : "REFUSED(named-by-backend)",
            p->feedsum, p->fbprobe, p->fg553, p->rs585, p->vcur612);
    }
}

/* The raise observer: ONE capture attempt per field boundary. Observation-only
 * (see header law): reads the device latch + accepted-write mask, FEEDS the
 * ROM's own newly-produced display lists into the modelled RDP (feedWallCF372),
 * then asks the REAL scanout stage for the frame. [fixALiteTS388] the frame is
 * still captured HERE (PNG written at the raise, feed call-site bit-identical);
 * only the witness-line emission is deferred to fc_on_refresh so the SAME-FIELD
 * refresh latch can ride the same line. */
static void fc_on_raise(uint64_t ordinal, uint64_t tick)
{
    const uint64_t field = ordinal - 1u;      /* capseam timeline law K->K-1 */
    if (field > g_fc_max_field) return;

    const uint32_t *io   = ijim_devwin_vi_io_view();
    const unsigned  mask = ijim_devwin_vi_io_written_mask();

    ijim_rdp_be_vi_t vi;
    memset(&vi, 0, sizeof vi);
    vi.control      = io[0];
    vi.origin_bytes = io[1] & 0x00FFFFFFu;   /* upstream FB-address mask law */
    vi.width_px     = io[2] & 0x00000FFFu;   /* H_WIDTH 12-bit stride      */
    vi.v_sync       = io[6];
    vi.h_start_reg  = io[9];
    vi.v_start_reg  = io[10];
    vi.x_scale_reg  = io[12];
    vi.y_scale_reg  = io[13];
    vi.have_control = (mask >> 0)  & 1u;
    vi.have_origin  = (mask >> 1)  & 1u;
    vi.have_width   = (mask >> 2)  & 1u;
    vi.have_v_sync  = (mask >> 6)  & 1u;
    vi.have_h_start = (mask >> 9)  & 1u;
    vi.have_v_start = (mask >> 10) & 1u;
    vi.have_x_scale = (mask >> 12) & 1u;
    vi.have_y_scale = (mask >> 13) & 1u;
#if defined(IJIM_RDP_BE_VI_WORD4_FEED)
    /* [viFieldParityFeedVIF612] Feed the LIVE modeled vertical state into VI
     * MMIO word 4 (VI_V_CURRENT_LINE) so upstream pins nothing: parallel-rdp
     * folds regs.v_current_line&1 (:184) through `field_state = v_current_line
     * == 0` (:857) into push.serrate_select (:858), and vi_scale.frag:98-100
     * discards the raster parity != select. With the value EMERGING from this
     * substrate's own scheduled scanline machine (ijim_devwin_vi_
     * vcurrent_line_peek -> g_vi_ctr_field, toggle law = ares n64/vi/vi.cpp:81-91
     * transcribed at its single state site; SIMULATED-CLOCK-law compliant —
     * zero host wall-clock, zero authored constants, zero per-frame guessing),
     * consecutive interlaced fields alternate which raster parity they paint,
     * and blend_previous_frame (when posture-armed) weaves them exactly like
     * Ares feeds io.field (n64/vi/vi.cpp:91 -> n64/vulkan/vulkan.cpp:170).
     * Attestation honesty: have_=1 ONLY while the counter machine is live
     * (active && timing regs programmed); otherwise pass have=0 and let the
     * backend refuse word 4 loudly rather than receive a guess. TOKEN rides a
     * LOCAL and is stashed at the memcpy stage (a direct write to
     * g_fc_pending would clobber the PREVIOUS field's still-pending line if a
     * refresh was missed — same discipline as feedsum/fbprobe/fg553). */
    char vcur612[128];
    {
        const int      vlive = ijim_devwin_vi_ctr_live();
        const uint32_t w4    = ijim_devwin_vi_vcurrent_line_peek();
        vi.have_v_current_line = vlive ? 1 : 0;
        vi.v_current_line_reg  = w4;
        snprintf(vcur612, sizeof vcur612,
                 " vif612={w4=0x%08X parity=%u attest=%s src=devwin_scanline_machine"
                 " law=ares_n64_vi_vi.cpp:81-91}",
                 w4, w4 & 1u, vlive ? "LIVE_MODELED" : "UNMODELED_HAVE0_REFUSE");
    }
#else
    char vcur612[128]; vcur612[0] = '\0';
#endif

    char png[640] = "";
    unsigned w = 0, h = 0;
    /* [feedWallCF372 CF1] FEED BEFORE SCANOUT: push every display-list bracket
     * the ROM produced since the last field through the modelled RDP now, so the
     * framebuffer this scanout reads reflects real rasterization. Unconditional
     * on the armed capture path (no new knob); the renderer's only writes are
     * device-path framebuffer writes, never guest control state. */
    /* [haltFieldKX399] widened to match fc_pending_t.feedsum (1536): the
     * memcpy below copies sizeof(g_fc_pending.feedsum) bytes, so a narrower
     * local would be a stack over-read. */
    char feedsum[1536];
    fc_feed_new_kicks(feedsum, sizeof feedsum);
    /* [frameGateFG553] stamp the census identity BEFORE the scanout so the
     * pre-encode gate (called inside ijim_rdp_be_scanout on the PNG sink)
     * can bind its census row to THIS field's ordinal/tick. Observation
     * order (feed -> scanout -> probe) is byte-for-byte unchanged. The
     * default token covers the refused / gate-off cases; a consulted gate
     * overwrites it verbatim. */
    g_fg.cur_ord  = ordinal;
    g_fg.cur_tick = tick;
    snprintf(g_fg.tok, sizeof g_fg.tok,
             g_fg.enabled ? " fg553={not_consulted=scan_refused}"
                          : " fg553={gate=off(census_open_failed)}");
    const int rc = ijim_rdp_be_scanout((unsigned)field, &vi,
                                       png, sizeof png, &w, &h);
    if (rc == IJIM_RDP_BE_OK) g_fc_captured++;
    else                      g_fc_refused++;
    char fbprobe[256];
    fc_probe_displayed_bank(vi.origin_bytes, fbprobe, sizeof fbprobe);

    /* [fixALiteTS388] If a previous field's refresh never fired (skipped
     * refresh line), flush it now as RAISE-ONLY before stashing this one, so no
     * field witness is silently dropped mid-run. For this ROM the refresh of
     * cycle K always precedes the raise of cycle K+1, so this is defensive. */
    if (g_fc_pending.valid) {
        fc_emit_line(&g_fc_pending, NULL, 0u);
        g_fc_pending.valid = 0;
    }
    g_fc_pending.valid = 1;
    g_fc_pending.field = field;
    g_fc_pending.ord   = ordinal;
    g_fc_pending.tick  = tick;
    g_fc_pending.rc    = rc;
    g_fc_pending.w     = w;
    g_fc_pending.h     = h;
    memcpy(g_fc_pending.png, png, sizeof g_fc_pending.png);
    memcpy(g_fc_pending.io, io, sizeof g_fc_pending.io);
    g_fc_pending.mask = mask;
    memcpy(g_fc_pending.feedsum, feedsum, sizeof g_fc_pending.feedsum);
    memcpy(g_fc_pending.fbprobe, fbprobe, sizeof g_fc_pending.fbprobe);
    /* [frameGateFG553] census/gate verdict token for this field's FIELD line
     * (empty string when FG553 was never armed at all — never armed is
     * impossible on the armed path, but the token is copied unguarded). */
    memcpy(g_fc_pending.fg553, g_fg.tok, sizeof g_fc_pending.fg553);
    /* [pacingParityPACE585 RS-E1] interlace-config + field-phase-class witness
     * from THIS raise's VI_CONTROL latch (bit6 SERRATE; see fc_pending_t note).
     * Derived observation only: reads io[0], writes no state. */
    {
        const unsigned serr = (io[0] >> 6u) & 1u;
#if defined(IJIM_RDP_BE_VI_WORD4_FEED)
        /* Post-feed builds state the CURRENT model truth: with the word-4
         * parity installed from the live scanline machine, an interlaced
         * stream is no longer FIXED-SINGLE-PHASE (rsE585's pre-fix name for
         * this tree stays verbatim in the #else below and in every historical
         * log). */
        snprintf(g_fc_pending.rs585, sizeof g_fc_pending.rs585,
                 " rsE585={serr=%u fphase=%s}",
                 serr, serr ? "ALTERNATING-FIELD-PARITY" : "PROGRESSIVE-N-A");
#else
        snprintf(g_fc_pending.rs585, sizeof g_fc_pending.rs585,
                 " rsE585={serr=%u fphase=%s}",
                 serr, serr ? "FIXED-SINGLE-PHASE" : "PROGRESSIVE-N-A");
#endif
    }
    /* [viFieldParityFeedVIF612] stash AFTER the rs585 block (post stale-flush
     * point): see law at the computation site above. */
    memcpy(g_fc_pending.vcur612, vcur612, sizeof g_fc_pending.vcur612);
}

/* [fixALiteTS388 FIX-A-lite] The scanout-refresh observer: fires at the
 * vstart half-line (ares vi.cpp:88-98) with the SAME ordinal the cycle's raise
 * used. Reads VI.io[] NOW — after the guest's retrace flip has landed — so the
 * latched words describe the field this refresh actually presents (same-field
 * truth), and emits the deferred FIELD line carrying BOTH the raise latch and
 * the refresh latch. AUTHORITATIVE for same-field register joins is the
 * io_refresh copy (it matches Ares' scanout-refresh attribution); the io={}
 * raise copy is retained for the declared minus-one backward-compat convention. */
static void fc_on_refresh(uint64_t ordinal, uint64_t tick)
{
    if (!g_fc_pending.valid) return;            /* refresh before any raise    */
    if (g_fc_pending.ord != ordinal) {          /* pairing precondition broken */
        fc_emit_line(&g_fc_pending, NULL, 0u);  /* flush stale, never mislabel */
        g_fc_pending.valid = 0;
        return;
    }
    const uint32_t *io = ijim_devwin_vi_io_view();
    fc_emit_line(&g_fc_pending, io, tick);
    g_fc_pending.valid = 0;
}


int ijim_fieldcap_arm(ijim_mem_t *mem)
{
    const char *dir = getenv("IJIM_FIELDCAPI228_DIR");
    if (dir == NULL || dir[0] == '\0') {
        fprintf(stderr, "[fieldcap] INERT (IJIM_FIELDCAPI228_DIR unset): "
                "no observer, no backend arm, zero capture this leg\n");
        return 0;
    }
    if (strlen(dir) >= sizeof g_fc_dir) {
        fprintf(stderr, "[fieldcap] ARM-REFUSED reason=DIR_TOO_LONG(len=%zu)\n",
                strlen(dir));
        return -1;
    }
    const char *maxs = getenv("IJIM_FIELDCAPI228_MAX");
    if (maxs && maxs[0] != '\0') {
        char *end = NULL;
        unsigned long long v = strtoull(maxs, &end, 10);
        if (end == maxs || (end && *end != '\0')) {
            fprintf(stderr, "[fieldcap] ARM-REFUSED reason=MAX_NOT_DECIMAL(raw='%s')\n",
                    maxs);
            return -1;
        }
        g_fc_max_field = v;
    }
    if (fc_mkdir_p(dir) != 0) {
        fprintf(stderr, "[fieldcap] ARM-REFUSED reason=MKDIR_FAILED(dir='%s' errno=%d)\n",
                dir, errno);
        return -1;
    }
    snprintf(g_fc_dir, sizeof g_fc_dir, "%s", dir);

    /* [feedWallCF372] Bind the RDRAM the census walk reads and reset the feed
     * cursor so the first field feeds from kick seq 0. */
    g_fc_mem = mem;
    g_fc_kick_fed = 0;

    /* Backend: arm the PNG sink unless a previous seam already armed it
     * (never double-arm; never fight an existing sink). */
    if (!ijim_rdp_be_armed()) {
        ijim_rdp_be_set_rdram_source(mem);
        const int arc = ijim_rdp_be_arm_png(g_fc_dir);
        if (arc != IJIM_RDP_BE_OK) {
            fprintf(stderr, "[fieldcap] ARM-REFUSED reason=BACKEND_ARM_FAILED"
                    "(rc=%d note='%s') — stub build or Vulkan unavailable; "
                    "capture NOT registered\n", arc, ijim_rdp_be_last_note());
            return -1;
        }
    }
    /* Artifact naming: f_i228_NNN.png (NNN = field index; <=210 fits %03u).
     * Provenance lands verbatim on the backend's FILENAME-PROVENANCE line. */
    (void)ijim_rdp_be_set_frame_name_prefix("f_i228",
        "[captureHarnessAI228] per-VI-field dense capture at the law-driven "
        "coincidence raise; role=FIELD_BOUNDARY_SCANOUT (field = raise ordinal-1 "
        "per capseam timeline law)");

    /* [frameGateFG553] census + pre-encode write gate (owner cost fix
     * 2026-11-28). Opens <dir>/census.csv, loads <dir>/fg553_forced_mask.txt
     * if the leg driver installed one, and registers the backend gate.
     * Census-open failure degrades LOUDLY to the legacy unconditional writer
     * (no pixel may be skipped without its census row). Host-side only: no
     * guest byte is read or written here that the scanout does not already
     * see, no stdout byte is produced. */
    fg553_arm(g_fc_dir);

    ijim_devwin_set_vi_raise_observer(fc_on_raise);
    /* [fixALiteTS388 FIX-A-lite] second latch: the scanout-refresh observer
     * fires at the vstart half-line and emits the deferred FIELD line with the
     * SAME-FIELD io_refresh copy. Registered together with the raise observer so
     * the dual latch is atomic; an unarmed leg (env unset) registers NEITHER. */
    ijim_devwin_set_vi_refresh_observer(fc_on_refresh);
    g_fc_armed = 1;
    fprintf(stderr, "[fieldcap] ARMED dir='%s' max_field=%s sink='%s' "
            "device='%s' trigger=devwin_vi_coincide_raise observer=fc_on_raise "
            "feed=live_dpc_range[feedWallCF372] (feeds ROM DPC brackets before "
            "each field scanout) "
            "latch=dual[fixALiteTS388] refresh_observer=fc_on_refresh "
            "(same-field io_refresh latched at vstart scanout-refresh line)\n",
            g_fc_dir,
            g_fc_max_field == ~0ull ? "none" : "",
            ijim_rdp_be_sink_name(), ijim_rdp_be_device_name());
    if (g_fc_max_field != ~0ull)
        fprintf(stderr, "[fieldcap] max_field=%llu\n",
                (unsigned long long)g_fc_max_field);
    (void)g_fc_armed;
    return 1;
}
