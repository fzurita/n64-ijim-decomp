/* ijim_v2 — Phase-1b ENTRY: measured TLB fixture loader / replay / witness
 * implementation (lane v2EntryWireW1). Derivation formulas are the SAME ones
 * cited in exec_core/ijim_exec_cp0.h and exec_core/ijim_exec_tlb.c (ares
 * interpreter-scc.cpp + tlb.cpp); nothing here re-authors semantics. */
#include "entry/ijim_entry_tlbload.h"

#include "exec_core/ijim_exec_core.h"      /* raise law for IO failures      */
#include "l2_substrate/mem.h"              /* ijim_ptr_normalize             */
#include "l2_substrate/tlb.h"              /* THE single translation path    */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- field derivations (fixture convention; cited in header) -------------- */
uint64_t ijim_entry_fx_virtual_addr_disp(uint32_t entry_hi) {
    return ((uint64_t)(int64_t)(int32_t)entry_hi) & 0xFFFFFFFFFFull;
}
uint32_t ijim_entry_fx_phys(uint32_t lo) {
    return ((lo >> 6) & 0x00FFFFFFu) << 12;  /* == exec_tlb pa_of_lo() */
}
static uint32_t fx_global(uint32_t lo)  { return lo & 1u; }
static uint32_t fx_valid(uint32_t lo)   { return (lo >> 1) & 1u; }

/* ---- CSV loading ---------------------------------------------------------- */
int ijim_entry_tlb_load_fixture(const char *csv_path,
                                ijim_entry_tlb_row_t *rows, uint32_t cap) {
    FILE *f = fopen(csv_path, "rb");
    if (!f) return -1;
    char line[1024];
    if (!fgets(line, sizeof(line), f)) { fclose(f); return -1; } /* header */
    uint32_t n = 0;
    int rc = 0;
    while (fgets(line, sizeof(line), f)) {
        /* strip CR/LF */
        size_t L = strlen(line);
        while (L && (line[L-1] == '\n' || line[L-1] == '\r')) line[--L] = 0;
        if (L == 0) continue;
        if (n >= cap) { rc = -1; break; }
        /* tokenize the 17 known columns positionally */
        char *toks[20];
        int nt = 0;
        char scratch[1024];
        snprintf(scratch, sizeof(scratch), "%s", line);
        char *save = NULL;
        for (char *t = strtok_r(scratch, ",", &save); t && nt < 20;
             t = strtok_r(NULL, ",", &save)) {
            toks[nt++] = t;
        }
        if (nt < 17) { rc = -1; break; }
        ijim_entry_tlb_row_t *r = &rows[n];
        memset(r, 0, sizeof(*r));
        r->seq             = (uint32_t)strtoul(toks[0], NULL, 10);
        r->entry_index     = (uint32_t)strtoul(toks[1], NULL, 10);
        r->iter            = (uint32_t)strtoul(toks[2], NULL, 10);
        r->global_lo       = (uint32_t)strtoul(toks[8],  NULL, 10);
        r->global_hi       = (uint32_t)strtoul(toks[9],  NULL, 10);
        r->valid_lo        = (uint32_t)strtoul(toks[10], NULL, 10);
        r->valid_hi        = (uint32_t)strtoul(toks[11], NULL, 10);
        r->phys_lo         = (uint32_t)strtoull(toks[12], NULL, 16);
        r->phys_hi         = (uint32_t)strtoull(toks[13], NULL, 16);
        r->page_mask_raw   = (uint32_t)strtoull(toks[14], NULL, 16);
        r->virtual_addr_disp = strtoull(toks[15], NULL, 16);
        r->asid            = (uint32_t)strtoull(toks[16], NULL, 16);
        n++;
    }
    fclose(f);
    return rc ? -1 : (int)n;
}

/* ---- measured-fixture replay installer (TEST STIMULUS state) -------------- */
int ijim_entry_tlb_replay_measured(const ijim_entry_tlb_row_t *rows,
                                   uint32_t nrows,
                                   uint32_t seq_lo, uint32_t seq_hi,
                                   ijim_entry_replay_stats_t *st) {
    ijim_entry_replay_stats_t s;
    memset(&s, 0, sizeof(s));
    for (uint32_t i = 0; i < nrows; i++) {
        const ijim_entry_tlb_row_t *r = &rows[i];
        s.rows_seen++;
        if (r->seq < seq_lo || r->seq > seq_hi) continue;
        s.rows_in_window++;
        if (s.commits == 0) s.first_seq = r->seq;
        s.last_seq = r->seq;

        /* Cited synchronize() math — ares tlb.cpp:95-99 QUOTED DIRECTLY
         * (pageMask &= 0b101010101010<<13 [0xAAA, NOT 0xAA0]; pm |= pm>>1).
         * NOTE: src/exec_core/ijim_exec_tlb.c:31 mirrors this as (0xAA0u<<13),
         * which drops PM bits 14/16 — recorded substrate deviation DEV-TLBPM-1
         * in docs/v2EntryWireW1_impl_2026-11-20.md. The measured seq 33..44
         * rows replayed here all carry raw PageMask 0x0, where the two
         * constants coincide, so this window is unaffected either way. */
        uint32_t pm = r->page_mask_raw & (0xAAAu << 13);
        pm |= pm >> 1;
        uint32_t mhi = ~(pm | 0x1FFFu);
        uint32_t sel = ((pm | 0x1FFFu) >> 1) + 1u;

        ijim_tlb_entry_t e;
        memset(&e, 0, sizeof(e));
        e.index           = r->entry_index;
        e.lo_valid        = (int)r->valid_lo;
        e.hi_valid        = (int)r->valid_hi;
        e.virtual_address = ijim_ptr_normalize(
                                (uint32_t)r->virtual_addr_disp & 0xFFFFE000u) & mhi;
        e.mask_hi         = mhi;
        e.pa_lo           = r->phys_lo;
        e.pa_hi           = r->phys_hi;
        e.sel             = sel;
        e.global          = r->global_lo && r->global_hi;   /* ares: g0 && g1 */
        e.asid            = r->asid;
        int rc = ijim_tlb_commit(&e);                        /* single path  */
        if (rc == 0) s.commits++;
        else { s.refuses++; s.last_rc = (uint32_t)rc; }
    }
    if (st) *st = s;
    return (int)s.commits;
}

/* ---- field-by-field witness comparator ------------------------------------ */
#define W(fmt, ...)                                                            \
    do { if (cap_off + 1 < cap) cap_off += (size_t)snprintf(out + cap_off,     \
            cap - cap_off, fmt "\n", __VA_ARGS__);                            \
          else trunc = 1; } while (0)

int ijim_entry_witness_compare(const ijim_entry_tlb_row_t *fx,
                               const ijim_entry_commit_view_t *cm,
                               char *out, size_t cap) {
    size_t cap_off = 0; int trunc = 0, mism = 0;
    W("witness seq=%u entry_index=%u", fx->seq, cm->entry_index);

    /* one macro per field keeps the 10-field table honest */
#define F(name, a, b)                                                          \
    do {                                                                       \
        int m = ((a) != (b)); mism += m;                                        \
        W("field %s: measured=0x%llx commit=0x%llx %s", #name,                  \
          (unsigned long long)(a), (unsigned long long)(b), m ? "MISMATCH" : "MATCH"); \
    } while (0)

    F(entry_index,  fx->entry_index, cm->entry_index);
    F(global_lo,    fx->global_lo,   fx_global(cm->lo0));
    F(global_hi,    fx->global_hi,   fx_global(cm->lo1));
    F(valid_lo,     fx->valid_lo,    fx_valid(cm->lo0));
    F(valid_hi,     fx->valid_hi,    fx_valid(cm->lo1));
    F(phys_lo,      fx->phys_lo,     ijim_entry_fx_phys(cm->lo0));
    F(phys_hi,      fx->phys_hi,     ijim_entry_fx_phys(cm->lo1));
    F(page_mask_raw,fx->page_mask_raw, cm->page_mask);
    F(virtual_addr, fx->virtual_addr_disp,
      ijim_entry_fx_virtual_addr_disp(cm->entry_hi));
    F(asid,         fx->asid,        cm->entry_hi & 0xFFu);
#undef F

    W("witness seq=%u summary: %s (%d mismatched field(s))",
      fx->seq, mism == 0 ? "MATCH" : "MISMATCH", mism);
    (void)trunc;
    return mism;
}
