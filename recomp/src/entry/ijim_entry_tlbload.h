/* ijim_v2 — Phase-1b ENTRY: measured TLB fixture loader, replay installer and
 * field-by-field witness comparator (lane v2EntryWireW1).
 *
 * FIXTURE PROVENANCE: scripts/arestrace_lane/tables_primary1800b/
 * tlb_writes.csv (campaign repo, READ-ONLY; faithful-emulation TEST STIMULUS
 * from the twin-boot deterministic Ares trace, f1800 title→attract, Expansion
 * Pak NTSC seed0 — legitimate as stimulus/comparator input, NEVER content
 * evidence; see docs/v2RiskR1TlbTraceS1_impl_2026-11-20.md).
 *
 * FIELD-EXTRACTION CONVENTIONS (match the fixture generator's published
 * columns; reverse-engineering is pinned by two-point checks in the witness
 * suite, and hardware semantics are cited from ares, not authored):
 *   global_lo  = EntryLo0 bit0   global_hi = EntryLo1 bit0
 *   valid_lo   = EntryLo0 bit1   valid_hi  = EntryLo1 bit1
 *     (ares interpreter-scc.cpp setControlRegister case2/3 field map as
 *      quoted in exec_core/ijim_exec_cp0.h lines 24-25)
 *   phys_lo/hi = ((lo >> 6) & 0xFFFFFF) << 12  (same cited map; identical to
 *     exec_core/ijim_exec_tlb.c pa_of_lo())
 *   page_mask_raw = raw PageMask register word (bits13-24 after the cited
 *     cp0 write mask; no synchronize() applied in this column)
 *   asid = EntryHi & 0xFF
 *   virtual_addr DISPLAY convention = 40-bit two's-complement view of
 *     (int32_t)EntryHi  — i.e. ((uint64_t)(int32_t)entry_hi) & 0xFFFFFFFFFF.
 *     Pinned by BOTH boot-commit rows: seq 1 (EntryHi 0x80000000 ->
 *     "0xff80000000") and seq 32 (EntryHi 0x40000000 -> "0x40000000").
 *     Declared as the FIXTURE'S display convention, not a hardware claim.
 */
#ifndef IJIM_V2_ENTRY_TLBLOAD_H
#define IJIM_V2_ENTRY_TLBLOAD_H

#include <stdint.h>
#include <stddef.h>

#define IJIM_ENTRY_TLB_MAX_ROWS 512

typedef struct {
    uint32_t seq;
    uint32_t entry_index;
    uint32_t iter;
    /* derived view fields (fixture convention above) */
    uint32_t global_lo, global_hi;
    uint32_t valid_lo,  valid_hi;
    uint32_t phys_lo,   phys_hi;
    uint32_t page_mask_raw;
    uint64_t virtual_addr_disp;   /* 40-bit display convention */
    uint32_t asid;
} ijim_entry_tlb_row_t;

/* Load tlb_writes.csv (fixture) into rows[]. Returns row count, or -1 on
 * parse/IO failure (loud, never silent). */
int ijim_entry_tlb_load_fixture(const char *csv_path,
                                ijim_entry_tlb_row_t *rows, uint32_t cap);

/* Replay-install rows[lo..hi] (seq window, inclusive) into the single L2
 * translation chokepoint through ijim_tlb_commit() — the SAME API authentic
 * TLBWI commits use (no second translation path). Rows whose halves are both
 * invalid still commit (they occupy the slot as invalid mappings, mirroring
 * the measured stream). LABEL: installed-measured fixture state, TEST
 * STIMULUS — not produced by guest execution. */
typedef struct {
    uint32_t rows_seen, rows_in_window, commits, refuses;
    uint32_t first_seq, last_seq;
    uint32_t last_rc;
} ijim_entry_replay_stats_t;
int ijim_entry_tlb_replay_measured(const ijim_entry_tlb_row_t *rows,
                                   uint32_t nrows,
                                   uint32_t seq_lo, uint32_t seq_hi,
                                   ijim_entry_replay_stats_t *stats_out);

/* ---- witness comparator ----------------------------------------------------
 * Compare one fixture row against one OBSERVED commit (raw staged words as
 * stored by the exec-core CP0-visible mirror; fetch via
 * ijim_exec_tlb_mirror_get()). Prints one deterministic line per field:
 *   "field <name>: measured=<x> commit=<y> MATCH|MISMATCH"
 * followed by a summary line. Returns number of MISMATCHED fields (0 = all
 * match). */
typedef struct {
    uint32_t entry_index;
    uint32_t entry_hi;   /* raw staged EntryHi word  */
    uint32_t lo0, lo1;   /* raw staged EntryLo words */
    uint32_t page_mask;  /* raw staged PageMask word */
} ijim_entry_commit_view_t;

int ijim_entry_witness_compare(const ijim_entry_tlb_row_t *fx,
                               const ijim_entry_commit_view_t *cm,
                               char *out, size_t cap);

/* Fixture-convention derivations from RAW commit words (exported so the
 * perturbation negative control can construct perturbed EXPECTED rows from
 * real commits). */
uint64_t ijim_entry_fx_virtual_addr_disp(uint32_t entry_hi);
uint32_t ijim_entry_fx_phys(uint32_t lo);

#endif /* IJIM_V2_ENTRY_TLBLOAD_H */
