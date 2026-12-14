/* ijim_v2 — L2 VI (Video Interface) — register file + latching model.
 *
 * Real (Phase-1b) model of the VI origin/width latch pipeline:
 *   - ijim_vi_swap_buffer() PROGRAMS the next-frame framebuffer: the fb
 *     virtual address is resolved to a PHYSICAL origin EXCLUSIVELY through
 *     the single translation chokepoint ijim_mem_translate() (mem.c:60 ->
 *     ijim_tlb_translate for off-RDRAM), mirroring the hardware fact that
 *     VI_ORIGIN is a physical register.
 *   - ijim_vi_advance() commits next->current at each VI frame boundary
 *     derived from the simulated tick clock (clock.h: vi_frame = tick /
 *     IJIM_TICKS_PER_VI_FRAME) and posts IJIM_OS_EVENT_VI. Every latched
 *     frame is recorded in a witness log consumed by gate G-VI-PLAUSIBLE.
 *
 * DERIVED CONSTANTS (citations, not invented bounds):
 *   - Plausible width set {320, 448, 512, 640}: MEASURED in
 *     ~/git_repos/indiana_jones/scripts/arestrace_lane/tables_primary1800b/
 *     vi_frames.csv (1801 frames: 320x2, 448x1371, 512x59, 640x369) and
 *     published in summary.json g_vi_plausible_ground_truth.distinct_widths.
 *   - Origin bound [0, IJIM_RDRAM_SIZE): measured origins span 0x280 ..
 *     0x749a00 (vi_frames.csv), all inside the 8 MiB Expansion-Pak RDRAM
 *     (mem.h IJIM_RDRAM_SIZE = osMemSize 0x00800000 @ guest 0x80000318).
 *     Scratch-junk origins of the legacy 0x1a056 class cannot be latched at
 *     all: swap_buffer only accepts an fb address that TRANSLATES.
 *   - Sharp phase switch at frame 431 (640->448) is measured ground truth
 *     (vi_frames.csv; R1 §5) and is exercised as a fixture transition.
 *
 * WHAT THIS MODEL DELIBERATELY DOES *NOT* DO (doctrine, do not port):
 *   - NO VI filtering / dither / serration pass lives here. Per
 *     docs/PHASE1B_ENTRY.md §"PRIMARY VISUAL ACCEPTANCE" item 3, the legacy
 *     VI model (rebuild/shim/im_viregmodel.c:80-81,124-139) implements ONLY
 *     origin/width with NO VI dither pass — the measured source of the flat
 *     dither floor (W2 m0 0.418, ditherFrac 1.000). Under the v2 plan that
 *     filtering is supplied by REAL VI filtering in the RDP/VI scanout stage
 *     (lane parallelRdpFeasibilityP2 contract, rdp_intf.h), NOT ported from
 *     legacy. This is a known substrate requirement in G-VI-PLAUSIBLE
 *     territory, not a bug to carry over.
 *   - TODO(VI-vertical-regs): VSTART/VEND/vertical-size registers are NOT in
 *     the measured vi_frames.csv table; they are NOT invented here. The
 *     scanout handoff (Phase 2) must source them from a measured extension.
 */
#ifndef IJIM_V2_VI_H
#define IJIM_V2_VI_H

#include <stddef.h>
#include <stdint.h>
#include "l2_substrate/mem.h"
#include "l2_substrate/mesgq.h"

/* The three latched VI registers this model carries (origin is PHYSICAL,
 * resolved through the translation chokepoint). */
typedef struct {
    uint32_t origin;   /* VI_ORIGIN (framebuffer base, physical) */
    uint32_t width;    /* VI_WIDTH (stride in pixels) */
    uint32_t control;  /* VI_CONTROL (format bits) */
} ijim_vi_regs_t;

typedef struct {
    ijim_vi_regs_t cur;         /* latched: what scanout would see */
    ijim_vi_regs_t next;        /* programmed: latches at next frame boundary */
    uint64_t       last_latch_frame; /* VI frame of the last latch */
    int            has_pending; /* a swap_buffer is waiting for the boundary */
    /* contUnmappedS17 [cu17] guest-authored VI register shadow file.
     * EVERY word write the guest commits to the VI MMIO window lands here via
     * ijim_vi_note_reg() (dev_window access stream), so witnesses can report
     * the FULL latched set instead of only this model's three fields. Word
     * indices follow the cited hardware map (ares n64/vi/io.cpp:5-80):
     *   0 CONTROL(colorDepth bits0-1=:7) 1 DRAM_ADDRESS 2 H_WIDTH 3 V_INTR
     *   4 V_CURRENT_LINE 5 TIMING 6 V_SYNC(halfLinesPerField) 7 H_SYNC ...
     *   10 V_VIDEO(vend :74 / vstart :75). prog[] = most recent writes;
     *   lat[] = copy committed at the last latch boundary (retrace semantics);
     *   prog_seen bitmap bit i set iff word i was EVER written by the guest
     *   (distinguishes GEOMETRY_UNKNOWN "never programmed" from real zeros). */
    uint32_t prog[16];
    uint32_t lat[16];
    unsigned prog_seen;
} ijim_vi_state_t;

/* Witness log entry — raw material for gate G-VI-PLAUSIBLE.
 * [cu17 Mission B] extended with the full latched register set requested by the
 * owner brief (control/origin/width/height-source/intr) so a witness line can
 * honestly distinguish DISPLAY_DISABLED from GEOMETRY_UNKNOWN. Additive-only:
 * legacy consumers read {frame,origin,width} unchanged. */
typedef struct {
    uint64_t frame;     /* VI frame index (tick-derived) */
    uint32_t origin;    /* latched physical origin */
    uint32_t width;     /* latched width */
    uint32_t control;   /* latched VI_CONTROL word (colorDepth = bits 1:0) */
    uint32_t intr;      /* latched VI_V_INTR (scanline coincidence value) */
    uint32_t v_sync;    /* latched VI_V_SYNC (half-lines per field) */
    uint32_t v_video;   /* latched VI_V_VIDEO (vend/vstart packed, io.cpp:71-75) */
    unsigned seen_bits; /* prog_seen snapshot: which words were EVER written  */
    /* [of106-P0 GEOMETRY-HONESTY] Additive copies of THREE MORE COMMITTED
     * latch words so opt-in seams never need placeholder zeros:
     *   h_video = lat[9]  (VI_H_VIDEO: hend bit(0,9) / hstart bit(16,25),
     *                      ares n64/vi/io.cpp read at address==9 :65-70)
     *   x_scale = lat[12] (VI_X_SCALE: xscale bit(0,11)/xsubpixel bit(16,27),
     *                      io.cpp address==12 :83-87)
     *   y_scale = lat[13] (VI_Y_SCALE, io.cpp address==13 :89-93)
     * Same retrace-commit law as every other field here (lat[] copy at
     * vi.c advance()). Zero default-output change: printing stays opt-in. */
    uint32_t h_video;
    uint32_t x_scale;
    uint32_t y_scale;
} ijim_vi_witness_t;

#define IJIM_VI_WITNESS_CAP 4096

/* [rs126] Post-cap latch SPOOL: the dense ring above stores only the FIRST
 * IJIM_VI_WITNESS_CAP latches (later ones used to be dropped SILENTLY —
 * exactly the ring-starvation class this repo caught on devwin WIT). The
 * spool re-homes post-cap latches under a monotone serial (wrap, LOUD
 * overwrite counter) so deep-boot consumers — the armed organic scanout's
 * PANEL-CURRENT pick — read the newest committed latch, not a stale one.
 * Law comment at the append site (vi.c ijim_vi_advance). */
#define IJIM_VI_WITNESS_SPOOL_CAP 256u

void ijim_vi_init(ijim_vi_state_t *st);

/* Program the next-frame framebuffer. fb_vaddr is resolved to a physical
 * origin through ijim_mem_translate() ONLY (chokepoint). Returns 0 on
 * success, -1 bad args, -2 fb address does not translate (a non-resolvable
 * framebuffer is REFUSED, never latched). */
int ijim_vi_swap_buffer(ijim_vi_state_t *st, uint32_t fb_vaddr, uint32_t width);

/* Advance the VI pipeline to now_tick: at each new VI frame boundary,
 * commit next->current (re-latching the current buffer if nothing new was
 * programmed — the panel scans every frame), record the witness, and post
 * IJIM_OS_EVENT_VI to vi_mq (may be NULL). Returns the number of frame
 * latches performed (0 if still inside the same frame). */
int ijim_vi_advance(ijim_vi_state_t *st, uint64_t now_tick, ijim_mq *vi_mq);

/* [cu17] Record one guest-authored VI MMIO word write (word_index = byte off
 * >> 2 over the cited map). Pure bookkeeping for witness completeness: this
 * NEVER rewrites origin/width semantics and never invents values; unrecorded
 * reads stay unreported. NULL-safe, out-of-range indices ignored. */
void ijim_vi_note_reg(ijim_vi_state_t *st, unsigned word_index, uint32_t value);

/* [cu17] Honest per-latch classification token for witness printing:
 *   DISPLAY_DISABLED  colorDepth (VI_CONTROL bits 1:0, ares io.cpp:7) == 0 --
 *                     display not driven; per ares vi.hpp:25 active() the panel
 *                     only runs when colorDepth != 0 ("black"/off are zeros by
 *                     guest authorship, NOT lost geometry).
 *   LIVE_GEOMETRY     colorDepth != 0 AND ijim_vi_plausible(width,origin).
 *   GEOMETRY_UNKNOWN  colorDepth != 0 but plausible() fails (programmed enable
 *                     without resolvable extent -- would be a substrate defect).
 * Derived ONLY from fields already in the witness; no hidden state. */
const char *ijim_vi_class_of(const ijim_vi_witness_t *w);

/* Plausibility predicate over DERIVED constants (see header citations):
 * width must be one of the MEASURED set {320,448,512,640}; origin must be
 * inside [0, IJIM_RDRAM_SIZE). Returns 1 plausible, 0 implausible. */
int ijim_vi_plausible(uint32_t width, uint32_t origin);

/* The measured width set itself (exposed so tests assert the fixture set
 * equals the model's accepted set — no silent divergence). */
const uint32_t *ijim_vi_measured_widths(int *n_out);

/* --- witness log accessors (read by gates/gates.c G-VI-PLAUSIBLE) -------- */
int  ijim_vi_witness_count(void);
const ijim_vi_witness_t *ijim_vi_witness_get(int i);
void ijim_vi_witness_reset(void);

/* [rs126] spool accessors: serials in [0, spool_total); serials older than
 * the resident window read NULL (their loss is counted by _dropped). */
uint64_t ijim_vi_witness_spool_total(void);
uint64_t ijim_vi_witness_spool_dropped(void);
const ijim_vi_witness_t *ijim_vi_witness_spool_at(uint64_t serial);

/* ---- [rh148] ringHoldS148 UNCAPPED producer-side retention tallies --------
 * The dense ring + wrap spool above bound what ANY consumer walking them can
 * enumerate; on boots deeper than ~4.09M ticks the evicted middle silently
 * under-counts whole-boot origin-commit enumeration for every such consumer
 * ([of92]-seam pick, [sp140] candidate enum, [vi146] tied walk — measured 61
 * true guest swaps vs <=8 store-visible events at 48,036,365 ticks; see
 * docs/ringHoldS148_impl_2026-11-23.md). These counters are computed AT THE
 * APPEND SITE from each record AS IT IS COMMITTED, so they survive eviction:
 * they are ground truth for "how many commit transitions / distinct presented
 * pairs did this boot ACTUALLY have", independent of residency. Pure scalar
 * bookkeeping over values already latched — zero prints here, zero device or
 * guest state touched, no new caps on the counters themselves (uint64).
 * LAW MIRROR: class gate ijim_vi_class_of()==LIVE_GEOMETRY and masked origin
 * (&0xFFFFFF = the 24-bit VI_DRAM_ADDRESS field, ares n64/vi/io.cpp:122) are
 * EXACTLY the consumers' law (main.c vit_visit / sp140_note_candidate), so
 * uncapped-total minus window-walk-visible names the enumeration gap without
 * definitional drift. Distinct-pair FIRST table is bounded with a LOUD
 * overflow counter (observed corpus uses 4 of 16 slots). Compile option
 * IJIM_RHS148_RETENTION gates EVERY statement below plus its vi.c bodies;
 * default OFF compiles out (byte-inert default; ZERO new getenv knobs). */
#ifdef IJIM_RHS148_RETENTION
typedef struct {
    uint32_t origin_masked; /* (origin & 0xFFFFFF) as consumers see it       */
    uint32_t width;         /* raw latched width                             */
    uint64_t first_latch;   /* witness frame ordinal of the FIRST sighting   */
} ijim_vi_pair_first_t;
#define IJIM_VI_PAIR_FIRST_SLOTS 16u

/* Commit transitions over the WHOLE boot: LIVE records whose masked
 * (origin,width) pair differs from the previous committed LIVE record
 * (intervening non-LIVE records do not break contiguity — same law as the
 * consumers' walks). Never capped. */
uint64_t ijim_vi_commit_transitions_total(void);
/* Distinct LIVE (masked-origin,width) pairs ever PRESENTED + their first
 * latch ordinals (table valid while count() <= SLOTS; overflow counted). */
unsigned ijim_vi_pair_first_count(void);
const ijim_vi_pair_first_t *ijim_vi_pair_firsts(void);
uint64_t ijim_vi_pair_first_overflow(void);
#endif /* IJIM_RHS148_RETENTION */

/* Dev-only checkpoint serialization of VI latch state + retention tallies. */
size_t ijim_vi_ckpt_size(void);
int    ijim_vi_ckpt_save(const ijim_vi_state_t *st, void *buf, size_t cap);
int    ijim_vi_ckpt_load(ijim_vi_state_t *st, const void *buf, size_t len);

#endif /* IJIM_V2_VI_H */
