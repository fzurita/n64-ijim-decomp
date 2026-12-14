/* fpb786_bob_law.h — [fieldPresentBobFPB786] PURE encoding of the parity-aware
 * BOB (bottom-of-field interlace conversion) presentation pass applied ONLY in
 * effective-SERRATE mode, before presentation. Owner-facing symptom cured:
 * interlaced-mode flicker/shimmer caused by presenting single-parity combs /
 * half-frame canvases whose opposite-parity rows carry blank or previous-field
 * content, so adjacent presented fields differ by a one-vertical-line offset.
 * Ares reference mechanism (READ-ONLY semantic sources): ares n64/vi/vi.cpp:165-166
 * labels every scanout setProgressive(0)/setInterlace(!io.field) and node/video/
 * screen.cpp:188 (_progressive=false,_interlace=true), letting the downstream
 * compositor BOB each parity-labeled field instead of presenting raw combs.
 * We perform the equivalent bob OURSELVES at presentation finalization because
 * our WSI presents untagged progressive frames.
 *
 * Fresh-parity anchor law (NO guessing — same input word upstream already uses):
 *   parallel-rdp@1cecd04 video_interface.cpp:184  reg.v_current_line = regs[VCurrentLine]&1
 *   video_interface.cpp:~857-858 serrate push stage:
 *       bool field_state = regs.v_current_line == 0;
 *       push.serrate_select = int(field_state);
 *   shaders/vi_scale.frag:98-100 discards raster lines where
 *       (coord.y & serrate_mask) != serrate_select
 *   coord.y is rebased by regs.v_start AFTER "regs.v_start *= 2" (:853), i.e. an
 *   EVEN shift => line parity in framebuffer/buffer-row space is preserved:
 *       painted(this field) buffer rows r  <=>  (r & 1) == serrate_select.
 * ijim_rdp_be_vi_t.v_current_line_reg bit(0) IS io.field per ares n64/vi/io.cpp
 * :33-38 read-synthesis, supplied LIVE from the substrate's own modeled scanline
 * machine (ijim_devwin_vi_vcurrent_line_peek, g_vi_ctr_field toggle law =
 * ares n64/vi/vi.cpp:81-91). Buffer row 0 == framebuffer y=0 == first stored
 * PNG row (upright captures proven across the golden corpus).
 *
 * Bob rule ("copies, never invents"): fresh-parity rows pass through UNTOUCHED;
 * every absent-parity row is replaced by a bitwise duplicate of its SAME-BLOCK
 * PARTNER raster line (the other slot of the 2-row content pair r^1), which is
 * always a fresh-parity row. All copy SOURCES are fresh-parity rows, which this
 * pass never writes, so in-place application is order-independent.
 * Progressive (non-serrate) presentation stays BIT-IDENTICAL untouched: callers
 * arm this ONLY under effective serrate with an attested word-4 value. */
#ifndef IJIM_FPB786_BOB_LAW_H
#define IJIM_FPB786_BOB_LAW_H

/* Fresh-painted buffer-row parity for one interlaced field, from VI MMIO word 4
 * (bit0 = io.field device state). Mirrors serrate_select exactly. */
static inline int ijim_fpb786_fresh_row_parity(unsigned v_current_line_word4)
{
    return ((v_current_line_word4 & 1u) == 0u) ? 1 : 0;
}

/* Source row to display at destination buffer row r on an h-row canvas whose
 * fresh parity is fresh_parity. Identity for fresh rows; otherwise duplicate
 * the PARTNER slot of this row's 2-row content block (r^1). Block choice is
 * not arbitrary: vi_scale.frag maps output row k to progressive line
 * floor((k-2*v_start)/2) AFTER "regs.v_start *= 2" (:853), so the two raster
 * lines belonging to one source line are ALWAYS the pair (even,odd). Filling
 * each absent row from its same-block partner therefore reconstructs the SAME
 * full-frame geometry whichever parity is fresh => static content is
 * phase-stable across consecutive fields. FPB786 measurement history: a
 * prefer-above variant passed the structure audit yet made the whole image
 * crawl +/-1 line per field as fresh parity alternated (flicker-energy MAE
 * 0.49->7.53, lag-0 share 588/594 -> 1/665); partner-fill is the anchored fix.
 * Callers must only invoke for 0 <= r < h with even h (both serrate canvases
 * 480/576 qualify), which keeps every src in range. */
static inline int ijim_fpb786_bob_src_row(int r, unsigned h, int fresh_parity)
{
    if (((unsigned)r & 1u) == (unsigned)(fresh_parity & 1))
        return r;                       /* real content line: untouched      */
    (void)h;                            /* even h => partner always in range */
    return r ^ 1;                       /* duplicate same-block fresh partner */
}

#endif /* IJIM_FPB786_BOB_LAW_H */
