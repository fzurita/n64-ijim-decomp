/* ijim_v2 — L2 TLB translation: THE single address-translation interface.
 *
 * ============================================================================
 * R1 STATUS: PUBLISHED-MEASURED (lane v2RiskR1TlbTraceS1, tip c28e72c8f).
 * See docs/RISK_REGISTER.md §R1 and
 * ~/git_repos/indiana_jones/docs/v2RiskR1TlbTraceS1_impl_2026-11-20.md §3.
 *
 * The placeholder linear map that lived here is DELETED. The measured policy is a
 * DYNAMIC per-4KiB guest TLB windowing engine replayed via CP0 TLBWI/TLBWR
 * commits. The dossier's six static 128 KiB (pageMask 0x1e000) maps DO NOT EXIST
 * in observed boot, and physical==virtual identity is REFUTED (overlay
 * 0x41000000 lands at PA 0x7e5000, not 0x01000000).
 *
 * Closed-form resolver rule (quoted from the R1 report §3.3):
 *   match(entry, VA): (VA & maskHi) == entry.virtualAddress
 *                     && region_matches
 *                     && (entry.global || ASID_match)
 *   half(VA):         lo = ((VA & sel) == 0)        # sel=0x1000 for 4KiB
 *   PA:               entry.physical[lo|hi] + (VA & maskLo)   # maskLo=0xFFF
 *   miss              -> TLB-refill exception path
 *
 * This file is the single chokepoint: every overlay-window access in v2 MUST go
 * through ijim_tlb_translate() so the measured table is the one source of truth.
 *
 * TODO(R1b): ASID-switching policy and TLB-miss exception behavior are NOT yet
 * determined (all observed entries are global=1/ASID=0; no miss fault was seen
 * <=f1800). Whether mid-run remaps can target already-executing code is being
 * checked by lane recompDryRunP1 from tlb_writes.csv. Do not silently choose.
 * ============================================================================
 */
#ifndef IJIM_V2_TLB_H
#define IJIM_V2_TLB_H

#include <stdint.h>

/* The TLB-mapped overlay window (KUSEG form). Canonical definition for the L2
 * address-translation layer; L1's guest_image.h carries the same values for its
 * is_overlay classification (no translation unit includes both). */
#define IJIM_OVERLAY_WINDOW_LO 0x41000000u
#define IJIM_OVERLAY_WINDOW_HI 0x41100000u

/* One TLB entry: a matched virtual page with two physical halves selected by `sel`. */
typedef struct {
    uint32_t index;            /* TLB entry index (TLBWI target) */
    int      lo_valid;         /* low half present */
    int      hi_valid;         /* high half present */
    uint32_t virtual_address;  /* pre-masked match key (VA & maskHi) */
    uint32_t mask_hi;          /* entry match mask */
    uint32_t pa_lo;            /* physical base, low half  */
    uint32_t pa_hi;            /* physical base, high half */
    uint32_t sel;              /* select bit: 0x1000 (4KiB) / 0x400000 (4MiB) */
    int      global;           /* global mapping (no ASID key) */
    uint32_t asid;             /* address space id (0 in all observed traffic) */
} ijim_tlb_entry_t;

/* Reset the table to empty (all entries invalid). */
void ijim_tlb_reset(void);

/* Commit one entry at its index (TLBWI-style indexed write). Returns 0 on success. */
int ijim_tlb_commit(const ijim_tlb_entry_t *e);

/* Translate a canonical KUSEG virtual address to a physical offset in the store.
 * Returns 0 on hit, -1 on TLB miss (refill/exception path — TODO(R1b)).
 * Honors the measured resolver rule above. */
int ijim_tlb_translate(uint32_t vaddr, uint32_t *paddr_out);

/* Reports whether the table is still the (deleted) placeholder. Now always 0:
 * the model is the measured entry table. Kept so any stale consumer can assert. */
int ijim_tlb_is_placeholder(void);

/* Number of valid entries currently committed. */
int ijim_tlb_valid_count(void);

/* [devCheckpointSaveLoad] POD state snapshot for dev inner-loop checkpoints. */
#include <stddef.h>
size_t ijim_tlb_ckpt_size(void);
int    ijim_tlb_ckpt_save(void *buf, size_t cap);
int    ijim_tlb_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_TLB_H */
