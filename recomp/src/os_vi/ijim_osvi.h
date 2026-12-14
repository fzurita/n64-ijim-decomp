/* ijim_v2 — L2 OS_VI (VI state SAMPLER) — header.  Lane viSamplerEmitW1.
 *
 * The first substrate-side EMITTER for the campaign readiness layer
 * (~/git_repos/indiana_jones/scripts/statediffready_lane/: sdr_schema.json,
 * sdr_fixtures.json, sdr_validator.py — READ-ONLY reference here; NOTHING is
 * vendored from it). It converts ALREADY-DELIVERED production VI refreshes
 * (src/l2_substrate/vi.c witness population, keyed by the engine's own tick
 * clock) into `vi_sample` records shaped EXACTLY per sdr_schema.json, and
 * nothing else. The sampler authors no register values: every wire field is
 * read through an existing production accessor, or is the engine's own
 * declared model state with a file:line citation. Where the device window
 * REFUSES a value (VI_V_CURRENT_LINE today), the sampler refuses or applies
 * the DECLARED frame-boundary law below — it never invents a scanline.
 *
 * ── THE WIRE SHAPE (sdr_schema.json record_types.vi_sample, schema v1) ────
 *   {"schema_version":1,"record_type":"vi_sample",
 *    "tick_key":{"kind":"vi_frame","value":<N>},
 *    "vi_frame":<N>,"origin_phys":<P>,"width_px":<W>,"vcount":<V>,"field":<F>}
 *   JSON Lines, LF-terminated, no timestamps, fixed key order (byte-stable
 *   emission; the campaign validator sorts by match_key so our delivery-order
 *   emission is order-independent semantics anyway — sdr_schema.json:9).
 *
 * ── FIELD PROVENANCE (every semantic claim cites) ──────────────────────────
 * vi_frame / tick_key.value:
 *     The Nth VI refresh DELIVERED by the engine's own pipeline, 1-based.
 *     Cadence law vi_frame = tick / IJIM_TICKS_PER_VI_FRAME
 *     (src/l2_substrate/clock.h:7,21; clock.c:20-23); delivery point is the
 *     latch loop in ijim_vi_advance() (src/l2_substrate/vi.c:50-79), whose
 *     witness entries carry the same 1-based frame (vi.c:64-71; the witness
 *     frame==1 for the first latch is asserted by tests/test_vi.c:109-110).
 *     capture() REFUSES any sample instant that is not a tick-derived frame
 *     boundary of that entry's frame (R2): a host wall-clock / PID / path key
 *     is STRUCTURALLY unable to satisfy `sample_tick % 1000 == 0 &&
 *     sample_tick / 1000 == w->frame` against the simulated clock
 *     (SIMULATED-CLOCK LAW clock.h:1-11; sdr_schema.json:15-22 R2).
 * origin_phys:
 *     The latched PHYSICAL framebuffer base of that refresh, taken from the
 *     production witness accessor ijim_vi_witness_get() — the value was
 *     resolved to physical ONLY through ijim_mem_translate() (the single
 *     chokepoint, vi.c:37-42,40; mem.h ijim_ptr_normalize mem.h:62-64), so it
 *     arrives post-mask. capture() applies NO masking (a silent mask would
 *     hide the sign-extension trap — SCHEMA_NOTES.md sec.2) and REFUSES
 *     (R3) anything outside 0x0..0xFFFFFF or not 8-byte aligned
 *     (sdr_schema.json:34).
 * width_px:
 *     The latched VI_WIDTH stride in PIXELS of that refresh, same witness
 *     accessor. Hardware bound n12 0..0xFFF cited via the model's own
 *     VI_H_WIDTH write-mask row (src/dev_window/ijim_devwin.c REG_TABLE
 *     "VI_H_WIDTH ... 0x00000FFF", cite "ares n64/vi/io.cpp:22-23,121-122";
 *     the reference readWord law ~/git_repos/ares/ares/n64/vi/io.cpp:22-25).
 *     No plausibility filter: the schema carries NO canvas-plausibility rule
 *     (sdr_schema.json:35; SCHEMA_NOTES.md sec.8) and the substrate lane
 *     declares plausibility the GATE's job (tests/test_vi.c:132-137).
 * vcount:
 *     PRIMARY path: ijim_devwin_read32(0xA4400010) (VI_V_CURRENT_LINE). If a
 *     later lane MODELS the vertical counter and the production dispatch
 *     answers, we decode {bit0 field, bits1-9 vcounter} exactly as cited at
 *     ~/git_repos/ares/ares/n64/vi/io.cpp:32-38 and devwin REG_TABLE row
 *     VI_V_CURRENT_LINE (src/dev_window/ijim_devwin.c:190-193).
 *     TODAY that read REFUSES IJIM_DEVWIN_DENY_UNMODELED_STATE
 *     (ijim_devwin.c:720; TODO(VI-vertical-regs) vi.h:37-39): the sampler then
 *     applies the DECLARED frame-boundary law — the sample instant IS a frame
 *     boundary (guaranteed above), the engine possesses no within-frame
 *     vertical state (TODO(DEVWIN-RCP-TIMING, ijim_devwin.c:31-35: no tick->
 *     cycle conversion may be treated as hardware timing), and the VI_V_CURRENT
 *     register-file word is permanently the cited power-on 0 (ares
 *     n64/vi/vi.cpp:228-234 io={} reset law quoted at devwin REG_TABLE:181;
 *     write mask 0 -> "stores nothing", devwin REG_TABLE:190-193, vi_write
 *     idx4 law ijim_devwin.c:729-731). vcount = 0 with vcount_src flagged
 *     IJIM_OSVI_VSRC_FRAMEZERO. Range law 0..524 (sdr_schema.json:36) is
 *     enforced by both capture() and line_check (L-VCOUNT-RANGE).
 *     DIVERGENCE DECLARED, never massaged: the Ares table samples a
 *     free-running within-frame counter (measured span 17..93,
 *     sdr_fixtures.json provenance rows; statediff.py:159-161 declares the
 *     cross-side divergence legit and UNSCORED), the campaign engine's
 *     odometer is VI_V_CURRENT == 2*frame (scripts/statediff_lane/
 *     statediff.py:147-160 "law = int(vc_o,16) == 2*O['frame']" — OUR OTHER
 *     engine's definition, explicitly NOT imposed by sdr_schema.json:36), and
 *     the ijim_v2 window's modeled vertical position at its only sample
 *     instant (frame boundary) is the odometer wrap = 0. Three engines, three
 *     conventions; the schema scores this field by RANGE only, so the
 *     divergence is disclosed truth, not a defect to hide.
 * field:
 *     Interlace flag 0=progressive / 1=interlaced. PRIMARY path: when the
 *     vertical-counter read answers, bit0 = io.field (ares vi/io.cpp:33).
 *     Under today's refusal: VI_CONTROL bit 6 = io.serrate, the register's
 *     OWN interlace control — cited ~/git_repos/ares/ares/n64/vi/vi.hpp:39
 *     ("n1 serrate;  //interlace"), readWord composition
 *     ~/git_repos/ares/ares/n64/vi/io.cpp:5-16 (data.bit(6)=io.serrate), and
 *     the effect law ~/git_repos/ares/ares/n64/vi/vi.cpp:166
 *     ("if(io.serrate == 1) screen->setInterlace(...)"). Read through the
 *     production MMIO accessor ijim_devwin_read32(0xA4400000); the model
 *     latches VI_CONTROL masked 0x0000FFFF (REG_TABLE row VI_CONTROL,
 *     devwin REG_TABLE:182-183), power-on 0 (ares vi/vi.cpp:228-234 io={}),
 *     so an unprogrammed window answers field=0 = progressive. SEMANTIC
 *     NOTE declared: serrate is the interlace CONFIGURATION; the toggling
 *     per-field "currently scanned field" bit (io.field) is unmodeled here
 *     (its carrier read refuses). We report the configuration and say so.
 *
 * ── SOURCE CONSISTENCY (L-VI-SOURCES-DIVERGE) ─────────────────────────────
 * Two VI state sources exist in the substrate today: the l2 latch pipeline
 * (witness log) and the guest MMIO register file (devwin VI.io[]). capture()
 * cross-checks the guest-programmed DRAM_ADDRESS/H_WIDTH words
 * (ijim_devwin_read32 0xA4400004 / 0xA4400008): if EITHER is non-zero (a
 * guest HAS programmed the panel) and disagrees with the latched witness,
 * capture REFUSES rather than pick a story. Both-zero (today's pre-game
 * truth) and agreement pass. This law only ADDS refusals; it never relaxes
 * a production answer.
 *
 * ── WHAT THIS MODULE IS NOT ───────────────────────────────────────────────
 *  - Not a gate: it never writes gate witness logs; gates/ tree is untouched.
 *    G-VI-PLAUSIBLE's production verdict is unchanged (N-A-NO-WITNESS in the
 *    gate_runner process); see the report's gate-honesty table.
 *  - Not a pixel/appearance claim: zero knowledge of image content.
 *  - Not a knob: zero getenv; output path arrives via argv ONLY (the
 *    pifBootRomAdoptW1 precedent, tests/CMakeLists.txt:255-259 G-KNOB-ZERO
 *    law). Zero signal handling; simulated clock advanced only by the
 *    caller's tick machinery (this module only OBSERVES ticks/registers).
 *  - ostask_submit and rdram_region_digest record types are OUT OF SCOPE
 *    (their fields are declared GAP / region-digester territory; emitting
 *    them here would be the R4 fabrication the schema refuses).
 */
#ifndef IJIM_V2_OS_VI_H
#define IJIM_V2_OS_VI_H

#include <stddef.h>
#include <stdint.h>

#include "l2_substrate/vi.h"

#define IJIM_OSVI_SCHEMA_VERSION 1u   /* sdr_schema.json common_envelope.schema_version */
#define IJIM_OSVI_VCOUNT_MIN     0u   /* sdr_schema.json:36 range law 0..524 */
#define IJIM_OSVI_VCOUNT_MAX     524u /* NTSC total lines incl. blanking */
#define IJIM_OSVI_ORIGIN_MAX     0xFFFFFFull /* physical wire range (sdr_schema.json:34) */
#define IJIM_OSVI_WIDTH_MAX      0xFFFull    /* n12 (ares vi/io.cpp:22-23) */

/* Refusal vocabulary. R1..R6 mirror sdr_schema.json rejection_codes 78-84
 * EXACTLY (names + semantics); L-* are THIS LANE'S declared stricter local
 * laws, prefixed so they can never be confused with campaign codes. */
typedef enum {
    IJIM_OSVI_RC_OK = 0,
    IJIM_OSVI_REFUSE_R1_BULK_DUMP,             /* payload member present */
    IJIM_OSVI_REFUSE_R2_NON_TICK_KEY,          /* key not tick-derived / host member */
    IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM,      /* bit31/KSEG0/misaligned/n12 breach */
    IJIM_OSVI_REFUSE_R4_FABRICATED_NO_SOURCE,  /* GAP-field asserted, no source_ref (battery-side scorer) */
    IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE,         /* missing member, wrong type, enum breach */
    IJIM_OSVI_REFUSE_R6_NO_FIXTURE_COVERAGE,   /* declared for vocabulary parity; the
                                                * CAMPAIGN validator raises it per ledger;
                                                * capture/line_check never can. */
    IJIM_OSVI_REFUSE_L_KEY_IDENTITY,           /* vi_frame != tick_key.value */
    IJIM_OSVI_REFUSE_L_VCOUNT_RANGE,           /* vcount outside 0..524 */
    IJIM_OSVI_REFUSE_L_CHAIN,                  /* keys not strictly +1 consecutive */
    IJIM_OSVI_REFUSE_L_SOURCES_DIVERGE,        /* guest MMIO vs latch witness */
    IJIM_OSVI_REFUSE_L_UNMODELED_SOURCE        /* a production accessor we REQUIRE
                                                * refused unexpectedly (only the
                                                * DECLARED vcount refusal is
                                                * tolerated, see header). */
} ijim_osvi_rc_t;

const char *ijim_osvi_rc_name(ijim_osvi_rc_t rc);

/* Field provenance flags (in-memory only; NOT wire members). */
#define IJIM_OSVI_VSRC_REGFILE     1 /* live VI_V_CURRENT decode (post-modeled era) */
#define IJIM_OSVI_VSRC_FRAMEZERO   2 /* declared frame-boundary law (see header)    */
#define IJIM_OSVI_FSRC_VFIELD      1 /* VI_V_CURRENT bit0 (io.field)                */
#define IJIM_OSVI_FSRC_SERRATE     2 /* VI_CONTROL bit6 (ares vi.hpp:39 //interlace)*/

/* One wire record == one delivered VI refresh. */
typedef struct {
    uint64_t tick_value;   /* tick_key.value (kind is always "vi_frame" here) */
    uint64_t vi_frame;
    uint64_t origin_phys;
    uint64_t width_px;
    uint64_t vcount;
    int      field;
    int      vcount_src;   /* IJIM_OSVI_VSRC_*  */
    int      field_src;    /* IJIM_OSVI_FSRC_*  */
} ijim_osvi_sample_t;

/* Sample ONE delivered refresh (witness entry `w`) at simulated instant
 * `sample_tick`. Reads ONLY through production accessors (see header).
 * Returns IJIM_OSVI_RC_OK or a refusal with a human-readable reason in why. */
ijim_osvi_rc_t ijim_osvi_capture(ijim_osvi_sample_t *out,
                                 const ijim_vi_witness_t *w,
                                 uint64_t sample_tick,
                                 char *why, size_t why_cap);

/* Serialize one record to a wire line (no newline). Returns byte length or -1
 * (cap too small). Key order fixed = byte-deterministic. */
int ijim_osvi_format(const ijim_osvi_sample_t *s, char *buf, size_t cap);

/* Serialize a chain (LF after every record line). Returns total bytes, or -1
 * (cap) or -2 (an internal line exceeded the per-line scratch). */
int ijim_osvi_serialize(const ijim_osvi_sample_t *recs, int n,
                        char *buf, size_t cap);

/* Strict structural + law validation of ONE wire line (mirrors
 * sdr_validator.py shape_check for vi_sample + this lane's declared L-* laws
 * and the R1/R2 member-name scans of sdr_validator.py:62-64,108-111). */
ijim_osvi_rc_t ijim_osvi_line_check(const char *line, char *why, size_t why_cap);

/* Keys must be exactly start, start+1, ..., start+n-1: one record per
 * delivered refresh, no duplicate key, no silent truncation/reorder. */
ijim_osvi_rc_t ijim_osvi_chain_check(const ijim_osvi_sample_t *recs, int n,
                                     uint64_t start_frame,
                                     char *why, size_t why_cap);

/* fnv1a-64 (the digest algorithm the schema itself names, sdr_schema.json:57
 * citing scripts/arestrace_lane/emit_tables.py:15) over arbitrary bytes. */
uint64_t ijim_osvi_fnv1a64(const void *p, size_t n);

#endif /* IJIM_V2_OS_VI_H */
