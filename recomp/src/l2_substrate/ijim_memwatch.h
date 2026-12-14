/* ijim_v2 — [musyxFamilyWriterSentinelMWS725 MWS725] Word-granular SENTINEL
 * over the corrupt MusyX pool family (eight banked victim cells + their
 * 0x600-byte span), invoked from EVERY enumerated host-write helper.
 *
 * WHY (owner law, verbatim intent of the WDW713 next-lane spec): the lane
 * writebackDestinationWitnessWDW713 REFUTED the renderer-write-back
 * attribution of the 0x3918_0DE0 family: post-perfRealtime the identical
 * eight-cell corruption reproduces byte-for-byte at f856 while [pwW568]
 * RDWBTALLY hits=0 proves the echo path executed ZERO times. Surviving
 * territory: a guest-RAM writer that bypasses the hooked per-word store seam.
 * This ONE sentinel decides among the three sub-candidates:
 *   W1 fast-path block/bulk CPU stores into phys (mem_fast paths, recomp
 *      fastmem raw refs, contract st32 fast paths),
 *   W2 DMA-completion landings (PI word-commit loop, SI pad/PIF/ROMDMA),
 *   W3 device-direct writes into the imported unified RDRAM buffer
 *      (ext_host=1: the GPU rasterizer's FB/depth words land in
 *      g_src_mem->phys with ZERO CPU stores — undetectable at write time,
 *      detected here at the synchronous GPU-landing boundaries
 *      (rd_quiesce / SyncFull inline waits / scanout), bracketed between
 *      boundaries, and LOUD when a boundary diff has NO underlying CPU-seam
 *      hit in the same window (seam_attrib=NONE => device-direct author)).
 *
 * POSTURE (declared): arm() installs the L2 write observer (via the sanctioned
 * setter, called from main.c), which by ijim_exec_fastmem_refresh law KILLS
 * the fastmem direct-store posture — i.e. the armed boot runs the SAME
 * all-CPU-stores-observed posture in which WDW713 reproduced the corruption,
 * and every CPU-side store reaching the span is witnessed TWICE: once through
 * the inline helper hooks (post-store, word re-read) and once through the
 * pre-store observer row. A mutation visible only at a GPU-landing boundary
 * is therefore attributable to the device with a closed CPU-side coverage
 * argument. INERT BY DEFAULT: zero behaviour when IJIM_DBG_MWS725 is unset
 * (hot-path cost when inert: two uint32 loads + one compare per word write;
 * per-store observer is not installed at all; boundaries early-return on one
 * int load). Observation ONLY: never pokes guest memory, never orders, never
 * moves a tick. SIMULATED-CLOCK LAW honored: ticks come exclusively from the
 * engine's own g_clock via a pointer bound at arm.
 */
#ifndef IJIM_MEMWATCH_H
#define IJIM_MEMWATCH_H

#include <stdint.h>
#include <stdio.h>            /* FILE* for the cell-list arity reporter      */
#include <stdlib.h>           /* strtoul                                     */
#include <string.h>           /* snprintf                                    */

#ifdef __cplusplus
extern "C" {
#endif

/* ---- [overlayPadRecordProducerOPR750] CELL-LIST ARITY GUARD --------------
 * INSTRUMENT HONESTY, NOT A CURE (observation only, zero behavioural change).
 * Defect class this closes: the SCMP734 arm path in app/main.c parsed
 * IJIM_DBG_SCMP734_CELLS into a fixed 8-slot array with `while (*p && n < 8)`
 * and NOTHING ELSE SAID SO. A lane requesting 12 cells silently got 8: the
 * four unwatched cells printed nothing all boot, and "no row for cell X" was
 * then reported as evidence that nobody writes X. That manufactures FALSE
 * NEGATIVES out of an instrument limit (titleMenuPressAttemptBTMP749 hit
 * exactly this and had to declare its own deeper census as bounded evidence).
 * LAW PINNED HERE: every requested witness cell is either armed or its
 * exclusion is LOUD on stderr with kept=/dropped= counts and the dropped PAs
 * named, and a list that halts mid-way on an unparsable token says so too
 * (a typo'd cell must never silently vanish from the watch set). Truncation
 * SEMANTICS ARE PRESERVED BYTE-FOR-BYTE: still the first `max` PAs in request
 * order; the sentinel's own hard refuse at >8 extras (arm_ex -3) is untouched.
 * The parse loop moved here verbatim so the shipped arm path and the ctest
 * leaf exercise the SAME source text. */
#define IJIM_MWS_MAX_EXTRA_CELLS   8u     /* == memwatch.c MWS_MAX_CELLS-8    */
#define IJIM_MWS_CELLS_SEEN_MAX   64u     /* reporting window for drop names  */

/* Parse `list` ("0x1234,0x5678,…", base-0, legacy-compatible stop-on-junk).
 * Fills out[0..min(n,max)-1] with the FIRST `max` PAs; returns how many were
 * KEPT (armed). When anything requested could not be armed, one LOUD line per
 * defect goes to `errstream` (NULL = stay silent); returns are always safe. */
static inline unsigned ijim_mws_parse_cells(const char *list, uint32_t *out,
                                            unsigned max, FILE *errstream) {
    uint32_t seen[IJIM_MWS_CELLS_SEEN_MAX];
    unsigned n = 0u, kept = 0u, halted = 0u;
    const char *p = list;

    if (!list || !out || max == 0u) return 0u;
    while (*p) {
        char *end = NULL;
        unsigned long v = strtoul(p, &end, 0);
        if (end == p) { halted = 1u; break; }          /* legacy stop        */
        if (n < max) out[n] = (uint32_t)v;
        if (n < IJIM_MWS_CELLS_SEEN_MAX) seen[n] = (uint32_t)v;
        n++;
        p = (*end == ',') ? end + 1 : end;
    }
    kept = (n < max) ? n : max;

    if (errstream && n > max) {                        /* arity truncation   */
        fprintf(errstream, "[mws725Cells] REFUSE/TRUNCATED cells=%s kept=%u"
                " dropped=%u (arity limit %u: armed the FIRST %u PAs [",
                list, kept, n - kept, max, kept);
        for (unsigned i = 0u; i < kept; i++)
            fprintf(errstream, "%s0x%X", i ? "," : "", (unsigned)out[i]);
        fprintf(errstream, "]; NOT witnessed [");
        for (unsigned i = kept; i < (n < IJIM_MWS_CELLS_SEEN_MAX ? n
                                                  : IJIM_MWS_CELLS_SEEN_MAX); i++)
            fprintf(errstream, "%s0x%X", i == kept ? "" : ",", (unsigned)seen[i]);
        fprintf(errstream, "] — absence of rows for these cells proves"
                " NOTHING; re-run with at most %u cells or widen"
                " IJIM_DBG_SCMP734_SPAN instead)\n", max);
    }
    if (errstream && halted) {                         /* silent-drop halt   */
        fprintf(errstream, "[mws725Cells] REFUSE/PARSEHALT cells=%s kept=%u"
                " unparsed_at=\"%s\" — every cell after this token was NOT"
                " armed; fix the list before trusting any zero\n",
                list, kept, p);
    }
    return kept;
}

/* ---- inert-by-default gate words (defined in ijim_memwatch.c) ------------
 * span_lo_w/span_len_w encode the watched SPAN in word indices into phys:
 * [0x00C3480, 0x00C3A80) => lo 0x30D20, len 0x180 (384 words). INERT iff
 * span_len_w == 0 (the range test below can never pass then, without any
 * extra branch: (wi - lo) < 0 is unsatisfiable for unsigned). */
extern uint32_t ijim_mws_span_lo_w;
extern uint32_t ijim_mws_span_len_w;
extern int      ijim_mws_armed;         /* boundary/range gate (0 = inert)   */

/* ---- [allocWitnessAG C1] CELL-channel independent gating -----------------
 * AMENDMENT (source-law retro-correction authored in branchXCullHunt
 * allocEventWitnessLegs Finding 1, owner-approved as instrument D1): until
 * this amendment a Tier-A cell OUTSIDE the runtime SPAN could never produce
 * HIT/MUT rows — both the inline hot guard and mws_diff_word short-circuited
 * on the span window before consulting the cell table, so "cells" were only
 * annotations for words already covered by the span (field-proved: every
 * LANE_CELL printed shadow=OUT-OF-SPAN / MUT=0 while its monitored word was
 * demonstrably written that very run). From now on cells fire independently:
 * these gates carry the inclusive byte-PA bounds of ALL registered cells plus
 * a presence bloom keyed by ((w>>2)*2654435761)>>24 & 255. INERTNESS LAW
 * UNCHANGED: when unarmed ijim_mws_cell_hi < ijim_mws_cell_lo (empty range =>
 * every query fails) and the pre-existing outer span_len_w==0 short-circuit
 * still dominates the hot path at zero added cost. Bloom false positives are
 * permitted and resolved against the exact membership table on the slow path
 * (ijim_mws_hit -> mws_diff_word), which is also where per-cell shadows live.
 * Cost when ARMED: one u32 compare pair + one byte-table probe per NON-span
 * store reaching any test_* helper (quantified honestly in the handoff). */
extern uint32_t ijim_mws_cell_lo;       /* inclusive min cell byte PA        */
extern uint32_t ijim_mws_cell_hi;       /* inclusive max cell byte PA        */
extern uint8_t  ijim_mws_cell_bloom[256];
int  ijim_mws_cells_overlap(uint32_t byte_lo, uint32_t byte_hi);

/* Slow paths — only ever called when the inline range test passed.
 * ijim_mws_hit: post-store, word-granular: re-reads the containing word of
 * byte_pa from phys, diffs against the internal shadow, logs (tier A = one
 * of the 8 named cells; tier B = any other word of the watched span) and
 * resyncs the shadow. `phys` may be NULL (self-test-less callers) — then the
 * row is logged with word state UNKNOWN. */
void ijim_mws_hit(const uint8_t *phys, uint32_t byte_pa, unsigned width_bits,
                  const char *seam);
/* Boundary scan: full-span shadow diff at a synchronous device-landing /
 * field boundary; seam_attrib=NONE rows are the W3 signature. frame_hint is
 * the scanout frame_index when the caller knows it, else 0. */
void ijim_mws_boundary(const uint8_t *phys, const char *seam,
                       uint64_t frame_hint);
/* Post-bulk-store range report (PI/SI landings): logs every watched word
 * whose content changed since the shadow (same diff machinery). */
void ijim_mws_range(const uint8_t *phys, uint32_t byte_lo, uint32_t byte_hi,
                    const char *seam);
/* Thin pre-store observer row (installed as the L2 write observer by main.c
 * when armed): prints the raw (vaddr,width,old,new) contract tuple verbatim.
 * Never touches shadow/word state — the post-store helper hooks own that. */
void ijim_mws_observer(uint32_t vaddr_view, unsigned width_bits,
                       uint32_t old_masked, uint32_t new_val);

/* Arm (main.c, after mem init): env value = optional tick floor. Binds the
 * phys base + &g_clock.tick, snapshots the shadow from current phys, sets
 * the gate words, prints the ARMED banner + anchor for offline PIE backtrace
 * resolution. Returns 0 armed, 1 inert (env unset), negative = refuse. */
int  ijim_mws_arm(const uint8_t *phys, uint64_t *tickptr, const char *envval);
/* [stackCorruptMqPointerSCMP734 SCMP734] DECLARED INSTRUMENT AMENDMENT
 * (arm-time lane override, same sentinel machinery, SAME row schema/miners):
 * re-points the ONE watched span at a lane-supplied PA range and adds up to
 * 8 extra tier-A named cells, so a second family question (the audio daemon's
 * message-queue frame word at PA 0x0B1880, ANDed with the ORIGINAL MusyX span
 * for the shared-author test) rides the identical shadow-diff/boundary/
 * seam_attrib coverage without a second watcher TU. Semantics are byte-for-
 * byte MWS725's for any word inside the supplied span; the 8 banked MusyX
 * cells remain in the table whenever the span still covers them. INERT-BY-
 * DEFAULT LAW UNCHANGED: this entry point is reachable ONLY through the same
 * IJIM_DBG_MWS725 gate (the override envs below select the span, not the arm).
 * span [span_lo, span_hi) in bytes, word-aligned, word-count bounded by the
 * internal shadow capacity; extra_cells = up to 8 extra tier-A PAs (may be 0);
 * cap_rows overrides the row-EMISSION cap (counters always keep counting).
 * 0 = armed, negative = refuse (bad span/cap). */
int  ijim_mws_arm_ex(const uint8_t *phys, uint64_t *tickptr, const char *envval,
                     uint32_t span_lo, uint32_t span_hi,
                     const uint32_t *extra_cells, unsigned n_extra,
                     uint64_t cap_rows);
/* Loud tally + per-cell first-mutation table (death-wall / leg end). */
void ijim_mws_dump(const char *why);

/* ---- inline hot guards for the write helpers (see law comment above) ---- */
static inline void ijim_mws_test_word(const uint8_t *phys, uint32_t byte_pa,
                                      unsigned width_bits, const char *seam) {
    if (__builtin_expect(ijim_mws_span_len_w != 0u, 0)) {
        uint32_t wi = byte_pa >> 2;
        if (wi - ijim_mws_span_lo_w < ijim_mws_span_len_w) {
            ijim_mws_hit(phys, byte_pa, width_bits, seam);
        } else {
            /* [allocWitnessAG C1] out-of-span Tier-A cell fast reject: two
             * compares + one bloom byte; true members fall through to the
             * SAME slow path (membership re-checked there exactly). */
            uint32_t w = byte_pa & ~3u;
            if (w >= ijim_mws_cell_lo && w <= ijim_mws_cell_hi &&
                ijim_mws_cell_bloom[((((w >> 2) * 2654435761u) >> 24)) & 255u])
                ijim_mws_hit(phys, byte_pa, width_bits, seam);
        }
    }
}
static inline void ijim_mws_test_range(const uint8_t *phys, uint32_t byte_lo,
                                       uint32_t byte_hi, const char *seam) {
    if (__builtin_expect(ijim_mws_span_len_w != 0u, 0)) {
        uint32_t slo = ijim_mws_span_lo_w << 2;
        uint32_t shi = slo + (ijim_mws_span_len_w << 2);
        /* [allocWitnessAG C1] belt events also sweep registered cells inside
         * [byte_lo,byte_hi) even when the SPAN misses (cells_overlap loops
         * <= MWS_MAX_CELLS entries; belt call sites are per-DMA, not hot). */
        if (byte_hi > slo && byte_lo < shi)
            ijim_mws_range(phys, byte_lo > slo ? byte_lo : slo,
                           byte_hi < shi ? byte_hi : shi, seam);
        else if (ijim_mws_cells_overlap(byte_lo, byte_hi))
            ijim_mws_range(phys, byte_lo, byte_hi, seam);
    }
}
static inline void ijim_mws_test_boundary(const uint8_t *phys,
                                          const char *seam,
                                          uint64_t frame_hint) {
    if (__builtin_expect(ijim_mws_armed != 0, 0))
        ijim_mws_boundary(phys, seam, frame_hint);
}

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IJIM_MEMWATCH_H */
