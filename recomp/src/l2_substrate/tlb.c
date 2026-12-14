/* ijim_v2 — L2 TLB translation implementation (MEASURED model, R1 published).
 *
 * Entry-table resolver replaying the measured TLBWI/TLBWR end-state. See tlb.h
 * for the rule and docs/RISK_REGISTER.md §R1 for provenance.
 */
#include "l2_substrate/tlb.h"

#define IJIM_TLB_ENTRIES 32   /* MIPS R4300 has 32 TLB entries */

/* [perfRealtime] Optional exec_core fast-TLB cache hooks (weak so standalone
 * L2 substrate tests without exec_core link untouched). */
__attribute__((weak)) extern void ijim_exec_fastmem_tlb_invalidate(void);
__attribute__((weak)) extern void ijim_exec_fastmem_tlb_fill(uint32_t canon, uint32_t pa);

static ijim_tlb_entry_t g_tlb[IJIM_TLB_ENTRIES];
static int              g_tlb_valid;

void ijim_tlb_reset(void) {
    for (int i = 0; i < IJIM_TLB_ENTRIES; i++) {
        g_tlb[i].lo_valid = 0;
        g_tlb[i].hi_valid = 0;
        g_tlb[i].index = (uint32_t)i;
    }
    g_tlb_valid = 0;
    if (ijim_exec_fastmem_tlb_invalidate) ijim_exec_fastmem_tlb_invalidate();
}

int ijim_tlb_commit(const ijim_tlb_entry_t *e) {
    if (!e) return -1;
    if (e->index >= IJIM_TLB_ENTRIES) return -2;
    /* TLBWI indexed write: install the entry at its index. */
    int was_valid = (g_tlb[e->index].lo_valid || g_tlb[e->index].hi_valid);
    g_tlb[e->index] = *e;
    g_tlb[e->index].index = e->index;
    int now_valid = (e->lo_valid || e->hi_valid);
    if (now_valid && !was_valid) g_tlb_valid++;
    if (ijim_exec_fastmem_tlb_invalidate) ijim_exec_fastmem_tlb_invalidate();
    return 0;
}

int ijim_tlb_translate(uint32_t vaddr, uint32_t *paddr_out) {
    if (!paddr_out) return -1;
    for (int i = 0; i < IJIM_TLB_ENTRIES; i++) {
        const ijim_tlb_entry_t *e = &g_tlb[i];
        /* [tlbRefillIslandTRH768] Slot-PRESENCE guard. The former guard here
         * required a VALID half, and worked together with the two conservative
         * skips that followed to hide key-matching entries whose halves were
         * staged-invalid or normalized-non-global from EVERY consumer of this
         * function. Hardware keeps such an entry eligible: ares n64/cpu/tlb.cpp
         * :7-13 (load) / :49-56 (store) decide page-validity INSIDE the
         * matching entry (page-invalid exception on the faulting half), and our
         * own TLBWI-probe twin already ships the rule (ijim_exec_tlb.c
         * :389-390: a non-global pair can still HIT under ASID equality).
         * Presence of a committed record is `sel != 0`: commit_staged always
         * stores a synced select >= 0x1000 (tlb.h:51); reset leaves slots zero.
         * Consequence of blindness here was capture-F-class death: loader-era
         * poison rows ({EntryLo0 V/G set | EntryLo1 word 0x01000000} pairs)
         * install covering entries invisible to translate AND to the fn254 gate,
         * so every access re-raised refill-class over a genuinely COVERED VA
         * (the BM252 TOP_RISK cannibalism class) and no general-door second
         * stage could ever fire -> named refusal at the demand-paging tail. */
        if (e->sel == 0u) continue;              /* slot never committed        */

        /* match: (VA & maskHi) == virtualAddress */
        if ((vaddr & e->mask_hi) != e->virtual_address) continue;

        /* global || ASID_match stays the eligibility test per tlb.h:17. The
         * ASID simplification below (a non-global entry matches iff its recorded
         * asid equals the modeled current ASID, which for every observed
         * EntryHi write in this title is 0 — declared law, header comment :26
         * and l2_substrate precedent) replaces the old blanket "non-global
         * never matches" skip, which contradicted both hardware and our own
         * probe twin above. TODO(R1b): real ASID-switching policy unchanged. */
        if (!e->global && e->asid != 0u) continue;   /* ASID-keyed: not ours   */

        /* FIRST-MATCH LAW (ares raises inside load() before any further scan —
         * cited by fn254_fetch_class in ijim_exec_mem.c): once key+eligibility
         * match, THIS entry owns the round. Faulting-half invalid means the
         * entry COVERS but cannot serve: refuse THIS round right here (grant
         * rechecks see -1 exactly as before; tri-state consumers classify the
         * event COVERED_INVALID and knock the GENERAL door, where the ROM's bd0
         * full pass allocates and upgrades THIS half via the descriptor store +
         * PI DMA). The former continue-past-invalid let later duplicate covers
         * answer and kept the owning slot invisible downstream. */
        const int lo = ((vaddr & e->sel) == 0u);
        if (!(lo ? e->lo_valid : e->hi_valid)) return -1;

        /* PA = physical[lo|hi] + (VA & maskLo); maskLo = sel - 1 */
        uint32_t mask_lo = e->sel - 1u;
        uint32_t base = lo ? e->pa_lo : e->pa_hi;
        uint32_t pa = base + (vaddr & mask_lo);
        *paddr_out = pa;
        if (ijim_exec_fastmem_tlb_fill &&
            e->sel >= 0x1000u && (base & 0xFFFu) == 0u &&
            ((pa & ~0xFFFu) + 0x1000u) <= 0x00800000u) {
            ijim_exec_fastmem_tlb_fill(vaddr, pa);
        }
        return 0;
    }
    /* TLB miss -> refill/exception path. TODO(R1b): exception behavior undetermined.
     * We refuse loudly (return -1) rather than return identity. */
    return -1;
}

int ijim_tlb_is_placeholder(void) {
    /* The placeholder is deleted; the model is the measured table. */
    return 0;
}

int ijim_tlb_valid_count(void) {
    return g_tlb_valid;
}

#include <string.h>

typedef struct {
    ijim_tlb_entry_t entries[IJIM_TLB_ENTRIES];
    int              valid;
} ijim_tlb_ckpt_t;

size_t ijim_tlb_ckpt_size(void) { return sizeof(ijim_tlb_ckpt_t); }

int ijim_tlb_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(ijim_tlb_ckpt_t)) return -1;
    ijim_tlb_ckpt_t snap;
    memset(&snap, 0, sizeof(snap));
    memcpy(snap.entries, g_tlb, sizeof(g_tlb));
    snap.valid = g_tlb_valid;
    memcpy(buf, &snap, sizeof(snap));
    return 0;
}

int ijim_tlb_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(ijim_tlb_ckpt_t)) return -1;
    ijim_tlb_ckpt_t snap;
    memcpy(&snap, buf, sizeof(snap));
    memcpy(g_tlb, snap.entries, sizeof(g_tlb));
    g_tlb_valid = snap.valid;
    if (ijim_exec_fastmem_tlb_invalidate) ijim_exec_fastmem_tlb_invalidate();
    return 0;
}
