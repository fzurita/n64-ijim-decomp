/* ijim_v2 — Phase-1b EXECUTION CORE: CP0 TLB ops implementation. See header
 * for the cited sources of every formula below. */
#include "exec_core/ijim_exec_tlb.h"

#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_cp0.h"
#include "exec_core/ijim_exec_mem.h"

#include "l2_substrate/mem.h"    /* ijim_ptr_normalize (single normalizer)   */
#include "l2_substrate/tlb.h"    /* THE translation chokepoint table          */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EC_TLB_ENTRIES 32   /* MIPS R4300 has 32 TLB entries (tlb.c:8 agrees) */

typedef struct {
    int      loaded;        /* ever committed since reset                      */
    uint32_t entry_hi;      /* staged raw (masked) EntryHi word                */
    uint32_t lo0;           /* staged raw EntryLo0                             */
    uint32_t lo1;           /* staged raw EntryLo1                             */
    uint32_t page_mask;     /* staged raw PageMask bits13-24                   */
} ec_mirror_t;

static ec_mirror_t g_mirror[EC_TLB_ENTRIES];
static uint64_t    g_op_counts[4];
static uint64_t    g_commits;
static uint32_t    g_last_index, g_last_va, g_last_palo, g_last_pahi, g_last_maskhi;

/* ---- [tlb64] _DBG forensic arm (`IJIM_DBG_TLBWIT`; zero product knobs) -----
 * Mission-A instrument: one stderr line per CP0 TLB op with the FULL staged
 * cop0 view + our derived match math + the host return address of the emitted
 * corpus body that executed it (the contract ctx has no live guest pc —
 * ijim_recomp_contract.h:346-359 — so attribution is offline via nm on the
 * printed anchor). Writes NOTHING: unarmed cost is one cached getenv plus two
 * inert counters, so stdout/stderr stay byte-identical when disarmed (proven by
 * twin legs in docs/tlbOverlayS64_impl_2026-11-22.md). Output goes to STDERR so
 * even an ARMED leg leaves NORMSHA (stdout-derived) untouched.
 * Bounded by construction: first TLBWIT_CAP ops print, then only a single
 * cap-reached notice plus one line per NEW distinct tlbp-miss vpn (<=16). */
#define TLBWIT_CAP 600
#define TLBWIT_NEWVPN_MAX 16
static int      g_tlbwit_armed = -1;          /* -1 unknown, 0 off, 1 armed    */
static void    *g_tlbwit_caller;              /* note_caller() latch           */
static uint64_t g_tlbwit_seq;                 /* total ops seen                */
static uint64_t g_tlbwit_printed;
static uint32_t g_tlbwit_miss_vpn[TLBWIT_NEWVPN_MAX];
static unsigned g_tlbwit_miss_n;

static int tlbwit_on(void) {
    if (g_tlbwit_armed < 0) g_tlbwit_armed = getenv("IJIM_DBG_TLBWIT") ? 1 : 0;
    return g_tlbwit_armed;
}

void ijim_exec_tlb_note_caller(void *ra) {
    /* Unarmed cost: one store. Never read unless a witness prints. */
    g_tlbwit_caller = ra;
}

static const char *tlbwit_opname(int op) {
    switch (op) {
        case IJIM_TLB_OP_TLBP:  return "tlbp";
        case IJIM_TLB_OP_TLBR:  return "tlbr";
        case IJIM_TLB_OP_TLBWI: return "tlbwi";
        case IJIM_TLB_OP_TLBWR: return "tlbwr";
        default:                return "bogus";
    }
}

/* One staged-view witness line. `extra` carries the op-specific answer. */
static void tlbwit_line(int op, uint32_t pm_raw, uint32_t index_or_probe,
                        const char *answer, const char *extra) {
    g_tlbwit_seq++;
    if (g_tlbwit_printed >= TLBWIT_CAP) {
        if (g_tlbwit_printed == TLBWIT_CAP) {
            fprintf(stderr, "[tlb64] TLBWIT CAP reached at #%llu (further ops"
                            " counted only)\n",
                    (unsigned long long)g_tlbwit_seq);
            g_tlbwit_printed++;               /* print the notice exactly once */
        }
        return;
    }
    g_tlbwit_printed++;
    if (g_tlbwit_seq == 1ull) {   /* offline-symbolization anchor (nm slide)  */
        fprintf(stderr, "[tlb64] TLBWIT armed (_DBG sentinel IJIM_DBG_TLBWIT;"
                        " anchor &ijim_exec_tlb_op=%p cap=%u)\n",
                (void *)&ijim_exec_tlb_op, TLBWIT_CAP);
        fflush(stderr);
    }
    fprintf(stderr,
        "[tlb64] TLBWIT #%llu op=%s tick=%llu ehi=0x%08X lo0=0x%08X lo1=0x%08X"
        " pmask_raw=0x%08X idx/probe=0x%08X loaded_slots=%u %s%s caller=%p\n",
        (unsigned long long)g_tlbwit_seq, tlbwit_opname(op),
        (unsigned long long)(ijim_exec_clock()
            ? ijim_clock_now(ijim_exec_clock()) : 0ull),
        ijim_exec_cp0_staged_entry_hi(), ijim_exec_cp0_staged_entry_lo0(),
        ijim_exec_cp0_staged_entry_lo1(), pm_raw, index_or_probe,
        (unsigned)ijim_exec_tlb_mirror_valid_count(),
        answer, extra ? extra : "", g_tlbwit_caller);
    fflush(stderr);
}

/* Derived-math companion line for a commit (what the entry ACTUALLY becomes). */
static void tlbwit_derived(uint32_t index, uint32_t pm_raw, uint32_t pm_sync,
                           uint32_t mask_hi, uint32_t vkey, uint32_t sel) {
    if (g_tlbwit_printed > TLBWIT_CAP || !tlbwit_on()) return;
    fprintf(stderr, "[tlb64] TLBENTRY e[%u] pmask_raw=0x%08X pmask_sync=0x%08X"
                    " mask_hi=0x%08X vkey=0x%08X sel=0x%08X\n",
            index, pm_raw, pm_sync, mask_hi, vkey, sel);
    fflush(stderr);
}

/* Track distinct tlbp MISS vpns so the census survives the print cap. */
static void tlbwit_miss_vpn(uint32_t vpn) {
    for (unsigned i = 0; i < g_tlbwit_miss_n; i++)
        if (g_tlbwit_miss_vpn[i] == vpn) return;
    if (g_tlbwit_miss_n >= TLBWIT_NEWVPN_MAX) return;
    g_tlbwit_miss_vpn[g_tlbwit_miss_n++] = vpn;
    fprintf(stderr, "[tlb64] TLBMISS-NEW vpn=0x%08X (distinct #%u seen)\n",
            vpn, g_tlbwit_miss_n);
    fflush(stderr);
}


/* ---- cited ares tlb.cpp:95-100 Entry::synchronize() pieces (32-bit view) -- */
/* [tlb64] FIX-A (defect class ii). The keep-mask literal is the reference's
 * `0b101010101010 << 13` — that binary literal is 0xAAA, NOT 0xAA0. The value
 * previously compiled here, (0xAA0u)<<13 = bits{18,20,22,24}, silently DELETED
 * raw PageMask bits 13 and 15 before the pair-expansion, so every page larger
 * than 8 KiB collapsed to a NON-CONTIGUOUS mask. Measured consequence on this
 * title's only multi-page entry (ROM boot map, TLBWIT #32 @tick 9842: staged
 * EntryHi=0x40000000, EntryLo0=0x1F, EntryLo1=0x0001001F, PageMask=0x7FE000):
 *   ours(before) pmask_sync=0x7E0000 mask_hi=0xFF81E000 sel=0x3F1000
 *   ares         pmask_sync=0x7FE000 mask_hi=0xFF800000 sel=0x400000
 * which turned libultra's own tlbp probe of vpn 0x4003_6000 (inside the ROM's
 * 8 MiB identity window) into a MISS -> __osVirtualToPhysical returned -1/-8
 * poison -> SP_DRAM_ADDR latched 0xFFFFFFF8 -> `[rsp-ram-io] REFUSE-OOR read
 * phys=0xFFFFF8`. With the correct constant the expansion reproduces the
 * published-measured row exactly (tests/fixtures/tlb_measured.h entry 0:
 * mask_hi 0xFF800000, sel 0x400000, VA 0x40000000/0x40400000 -> PA
 * 0x0/0x400000), i.e. span = [0x40000000,0x407FFFFF], no over-reach into the
 * 0x41______ overlay window. */
static uint32_t sync_page_mask(uint32_t raw) {
    /* ~/git_repos/ares/ares/n64/cpu/tlb.cpp:95
     *     pageMask = pageMask & (0b101010101010 << 13);
     * ~/git_repos/ares/ares/n64/cpu/tlb.cpp:96
     *     pageMask |= pageMask >> 1;                                    */
    uint32_t pm = raw & ((0xAAAu) << 13);   /* == 0b101010101010 << 13   */
    pm |= pm >> 1;
    return pm;
}
static uint32_t sync_mask_hi(uint32_t pm_synced) { return ~(pm_synced | 0x1FFFu); }
static uint32_t sync_mask_lo(uint32_t pm_synced) { return (pm_synced | 0x1FFFu) >> 1; }
static uint32_t sync_select (uint32_t pm_synced) { return sync_mask_lo(pm_synced) + 1u; }

static uint32_t vpn2_of(uint32_t entry_hi) {   /* EntryHi ASID field excluded */
    return entry_hi & 0xFFFFE000u;
}
static uint32_t asid_of(uint32_t entry_hi)  { return entry_hi & 0xFFu; }
static uint32_t pa_of_lo(uint32_t lo) {
    /* ares setControlRegister case2: physicalAddress.bit(12,35) = data.bit(6,29)
     * -> PA = ((lo >> 6) & 0xFFFFFF) << 12 (32-bit view of the n40 field). */
    return ((lo >> 6) & 0x00FFFFFFu) << 12;
}

/* ---- [drawCensusTG360] RANDOM-DRAW CENSUS GATE (randomSeamRL352 §C rank-1 --
 * adopted by orchestrator at tip 21dc3ee) ------------------------------------
 * Under the declared-divergence clock-hash Random law every world past the
 * first mapper draw carries a TLB-layout lottery; the adjudication's answer is
 * NOT to pretend determinism but to make each leg CONFESS its draw. One stderr
 * row per Index/random COMMIT visible at THIS choke point carrying
 * {victim_index tick entryhi-class page-size-class last-tlbp-answer
 * evicted-slot-class running-draw-signature}, plus one done-phase DRAW-SIG
 * summary line (main() readout cluster calls the emitter below). Laws:
 *   - Rides the EXISTING _DBG arm class (tlbwit_on(), IJIM_DBG_TLBWIT): zero
 *     new getenv sentinels; unarmed cost stays the cached getenv alone. The
 *     fullarm_qk / rl352-era leg drivers already export that sentinel, so
 *     cert/armoured tiers inherit confession without any driver edit.
 *   - STDERR ONLY like [tlb64]: XNORM/NORMSHA are stdout-derived
 *     (run_cert_next.sh STREAM LAW), so armed legs keep banked literals.
 *   - Observation-only: reads staged CP0 + mirror state, writes NOTHING,
 *     consumes no draws, alters no order. CP0/Random semantics UNTOUCHED.
 *   - Print cap bounds ROWS only; counters and the draw signature accumulate
 *     UNCAPPED, so the last printed row of a capped or early-dead leg still
 *     carries the exact cumulative signature over everything it saw. */
#define TG360_CENSUS_CAP 2000u
#define TG360_FNV_BASIS  0xcbf29ce484222325ull   /* FNV-1a 64 offset basis */
#define TG360_FNV_PRIME  0x100000001b3ull        /* FNV-1a 64 prime        */
static uint64_t g_tg360_commits;              /* commits seen since reset     */
static uint64_t g_tg360_printed;              /* census rows emitted          */
static uint64_t g_tg360_draws;                /* tlbwr commits (Random fed)   */
static uint64_t g_tg360_dsig = TG360_FNV_BASIS; /* fold over draw sequence    */
static int      g_tg360_last_tlbp = -1;       /* -1 none-since-reset 0 MISS 1 HIT */

/* Mechanical EntryHi class: top 12 bits of VPN2 — WHICH 4 MiB cell of the
 * guest view the entry keys (handle-window base 0x40000000 -> 0x400, overlay
 * ladder 0x41______ -> 0x41_, KSEG0 boot maps -> 0x8__/0xA_). Zero semantic
 * judgement here: suspicion rules live in docs/drawCensusTG360 report §WHERE
 * TO READ; values here are pure derived data. */
static unsigned tg360_ehiclass(uint32_t ehi) { return (vpn2_of(ehi) >> 20) & 0xFFFu; }

uint64_t ijim_exec_tlb_draw_signature(void) { return g_tg360_dsig; }

void ijim_exec_tlb_emit_draw_summary(void) {
    /* Done-phase roll-out (stderr ONLY, EVEN AT ZERO counts — an armed leg
     * that prints draws=0 has PROVEN no Random was consumed through its
     * whole stream; absence-proof doctrine). */
    if (!tlbwit_on()) return;
    fprintf(stderr, "[tg360] DRAW-SIG draws=%llu commits=%llu rows_printed=%llu%s"
                    " dsig=%016llX\n",
            (unsigned long long)g_tg360_draws,
            (unsigned long long)g_tg360_commits,
            (unsigned long long)(g_tg360_printed > TG360_CENSUS_CAP
                                     ? TG360_CENSUS_CAP : g_tg360_printed),
            g_tg360_printed > TG360_CENSUS_CAP ? " CAP-HIT" : "",
            (unsigned long long)g_tg360_dsig);
    fflush(stderr);
}

void ijim_exec_tlb_mirror_reset(void) {
    memset(g_mirror, 0, sizeof(g_mirror));
    memset(g_op_counts, 0, sizeof(g_op_counts));
    g_commits = 0;
    g_last_index = g_last_va = g_last_palo = g_last_pahi = g_last_maskhi = 0;
    g_tlbwit_seq = g_tlbwit_printed = 0;
    g_tlbwit_miss_n = 0;
    memset(g_tlbwit_miss_vpn, 0, sizeof(g_tlbwit_miss_vpn));
    /* [drawCensusTG360] census truth is RESET-SCOPED like the mirror itself:
     * a soft reset re-installs the boot map set, so the draw ledger restarts
     * (a mid-run reset would otherwise fold two lotteries into one sig). */
    g_tg360_commits = g_tg360_printed = g_tg360_draws = 0;
    g_tg360_dsig = TG360_FNV_BASIS;
    g_tg360_last_tlbp = -1;
}

/* Install one staged entry at `index` (TLBWI/TLBWR shared tail).
 *
 * [tlb64] FIX-B (defect class ii): what gets STORED is the SYNCHRONIZED entry,
 * not the raw staging. Cited law — ares writes the entry copy and THEN folds
 * it in place:
 *   ~/git_repos/ares/ares/n64/cpu/interpreter-scc.cpp:357-358 (TLBWI)
 *       tlb.entry[scc.index.tlbEntry] = scc.tlb;
 *       tlb.entry[scc.index.tlbEntry].synchronize();
 *   ~/git_repos/ares/ares/n64/cpu/interpreter-scc.cpp:369-370 (TLBWR) same pair
 *   ~/git_repos/ares/ares/n64/cpu/tlb.cpp:95-104 synchronize() assigns
 *       pageMask (expanded), globals = global[0] && global[1], then
 *       global[0] = global[1] = globals, virtualAddress &= addressMaskHi
 *   ~/git_repos/ares/ares/n64/cpu/interpreter-scc.cpp:348 (TLBR)
 *       scc.tlb = tlb.entry[scc.index.tlbEntry];   // copies the FOLDED entry
 * Consequence this locks down: after tlbr, `mfc0 PageMask` reads back the
 * EXPANDED mask (that is exactly what libultra's search helper consumes to size
 * the half-select bit and page offset — gen/recomp/ijim_game.c guest site
 * 0x40042894 `mfc0 $t3,PageMask; addi $t3,0x2000; srl $t3,1`), while `mfc0
 * PageMask` BEFORE any tlbr still returns the RAW written value because CP0
 * staging itself is never synchronized (setControlRegister case 5 stores
 * data.bit(13,24) verbatim: interpreter-scc.cpp:162-163). The asymmetry is
 * asserted by tests/exec_core/test_ec_tlb_cop0.c. */
static void commit_staged(uint32_t index, int op) {
    ec_mirror_t *m = &g_mirror[index];
    const uint32_t staged_ehi = ijim_exec_cp0_staged_entry_hi();
    const uint32_t staged_lo0 = ijim_exec_cp0_staged_entry_lo0();
    const uint32_t staged_lo1 = ijim_exec_cp0_staged_entry_lo1();
    const uint32_t pm_raw     = ijim_exec_cp0_staged_page_mask();
    /* [drawCensusTG360] pre-mutation snapshot of the victim slot's PRIOR
     * occupancy — this is what makes "the draw ate the handle window" visible
     * IN-STREAM at first boot instead of by cascade-autopsy. */
    const int      tg_prev_loaded = m->loaded;
    const uint32_t tg_prev_ehi    = m->entry_hi;

    /* Derive the L2 chokepoint entry (tlb.h ijim_tlb_entry_t) using the same
     * cited synchronize() math. global/valid per ares field assignment. */
    uint32_t pm   = sync_page_mask(pm_raw);          /* tlb.cpp:95-96         */
    uint32_t mhi  = sync_mask_hi(pm);                /* tlb.cpp:98            */
    uint32_t gbl  = ((staged_lo0 & 1u) && (staged_lo1 & 1u)) ? 1u : 0u;
                                                        /* tlb.cpp:97 + :104  */
    /* Single-normalizer law: install the virtual key in canonical form, so
     * the (vaddr & maskHi) comparison in ijim_tlb_translate (which receives
     * ijim_ptr_normalize'd addresses from mem.c) matches. Measured entries
     * are already in the canonical 0x41 ladder (R1 §3.2) — normalize is a
     * no-op on the measured stream. */
    uint32_t vkey = ijim_ptr_normalize(vpn2_of(staged_ehi)) & mhi;

    /* [tlb64] FIX-D3: the MIRROR keeps the GUEST-FORM key instead. ares
     * compares `(entry.virtualAddress & mask) != (scc.tlb.virtualAddress &
     * mask)` on values that both came straight out of `mtc0 EntryHi`
     * (~/git_repos/ares/ares/n64/cpu/interpreter-scc.cpp:332 + :175-178), and
     * synchronize() only ever masks it (tlb.cpp:103) — it NEVER re-bases the
     * segment bits. Folding EntryHi through ijim_ptr_normalize here would have
     * stored the ROM's 32-entry invalidation sweep (witness #1..#32: staged
     * EntryHi=0x80000000, EntryLo=0x1 => V clear) under virtualAddress
     * 0x4000_0000, i.e. aliasing dead KSEG0-form entries onto live kuseg
     * probes. Zero witnesses today depend on either behaviour (index order
     * makes e[0]'s 8 MiB span answer first for every address involved), so
     * this is a latent-hazard removal locked down by unit test, not a
     * frontier mover. */
    uint32_t gkey = vpn2_of(staged_ehi) & mhi;        /* tlb.cpp:103 masking   */

    m->loaded    = 1;
    m->entry_hi  = gkey | asid_of(staged_ehi);       /* virtualAddress masked:  *
                                                     * tlb.cpp:103             */
    m->lo0       = (staged_lo0 & ~1u) | gbl;         /* global[0]=globals      */
    m->lo1       = (staged_lo1 & ~1u) | gbl;         /* global[1]=globals      */
    m->page_mask = pm;                               /* synchronized PageMask  */

    ijim_tlb_entry_t e;
    memset(&e, 0, sizeof(e));
    e.index           = index;
    e.lo_valid        = (m->lo0 >> 1) & 1u;   /* EntryLo0 bit1 = Valid, low half */
    e.hi_valid        = (m->lo1 >> 1) & 1u;   /* EntryLo1 bit1 = Valid, high half */
    e.virtual_address = vkey;
    e.mask_hi         = mhi;
    e.pa_lo           = pa_of_lo(m->lo0);
    e.pa_hi           = pa_of_lo(m->lo1);
    e.sel             = sync_select(pm);              /* tlb.cpp:100           */
    e.global          = (int)gbl;
    e.asid            = asid_of(staged_ehi);
    int rc = ijim_tlb_commit(&e);             /* THE single translation path  */
    if (tlbwit_on())
        tlbwit_derived(index, pm_raw, pm, mhi, vkey, e.sel);
    /* ---- [drawCensusTG360] one DRAW-CENSUS row per commit (see block above).
     * Signature folds ONLY random draws (tlbwr): Index-staged tlbwi commits
     * consume ZERO Random (randomSeamRL352 §A4 boot-installer law), so a
     * signature drift isolates a Random-law change from everything else. */
    if (tlbwit_on()) {
        g_tg360_commits++;
        if (op == IJIM_TLB_OP_TLBWR) {
            g_tg360_draws++;
            g_tg360_dsig ^= (uint64_t)index;
            g_tg360_dsig *= TG360_FNV_PRIME;
        }
        if (g_tg360_printed < TG360_CENSUS_CAP) {
            char evict[24];
            if (tg_prev_loaded)
                snprintf(evict, sizeof(evict), "0x%03X",
                         tg360_ehiclass(tg_prev_ehi));
            else
                snprintf(evict, sizeof(evict), "EMPTY");
            fprintf(stderr,
                "[tg360] DRAW-CENSUS #%llu op=%s idx=%u tick=%llu"
                " ehi=0x%08X ehi_cls=0x%03X pgsz_cls=0x%X last_tlbp=%-4s"
                " evict_cls=%-5s dsig_run=%016llX\n",
                (unsigned long long)g_tg360_printed + 1ull, tlbwit_opname(op),
                index,
                (unsigned long long)(ijim_exec_clock()
                    ? ijim_clock_now(ijim_exec_clock()) : 0ull),
                staged_ehi, tg360_ehiclass(staged_ehi), (~mhi) + 1u,
                g_tg360_last_tlbp < 0 ? "NONE"
                    : (g_tg360_last_tlbp ? "HIT" : "MISS"),
                evict, (unsigned long long)g_tg360_dsig);
            fflush(stderr);
            g_tg360_printed++;
        } else if (g_tg360_printed == TG360_CENSUS_CAP) {
            fprintf(stderr, "[tg360] DRAW-CENSUS CAP reached at %u commits"
                            " (further rows counted only; counters and dsig"
                            " stay EXACT)\n", TG360_CENSUS_CAP);
            fflush(stderr);
            g_tg360_printed++;
        }
    }
    if (rc != 0) {
        ijim_exec_raise(IJIM_EXEC_RAISE_TLB_BAD_OP,
                        "tlb commit refused at index=%u (ijim_tlb_commit rc=%d)",
                        index, rc);
    }
    g_commits++;
    g_last_index = index; g_last_va = vkey; g_last_palo = e.pa_lo;
    g_last_pahi = e.pa_hi; g_last_maskhi = mhi;
}

void ijim_exec_tlb_op(int op) {
    /* Address-map mutation hazard: commit live MEM_* proxy slots FIRST. */
    ijim_exec_mem_flush_all();

    switch (op) {
        case IJIM_TLB_OP_TLBP: {
            /* ares interpreter-scc.cpp:323-341: start with index=0,
             * probeFailure=1; first match wins. Region check omitted: both
             * sides region-0 in the 32-bit guest view (R1 §3.4 measured). */
            uint32_t staged_vpn = vpn2_of(ijim_exec_cp0_staged_entry_hi());
            uint32_t staged_asid = asid_of(ijim_exec_cp0_staged_entry_hi());
            uint32_t found = 0, found_index = 0;
            for (uint32_t i = 0; i < EC_TLB_ENTRIES; i++) {
                const ec_mirror_t *m = &g_mirror[i];
                if (!m->loaded) continue;
                uint32_t pm = sync_page_mask(m->page_mask);
                uint32_t mask = ~(pm | 0x1FFFu);
                if ((vpn2_of(m->entry_hi) & mask) != (staged_vpn & mask)) continue;
                if (!(m->lo0 & 1u) || !(m->lo1 & 1u)) {   /* !global both halves */
                    if (asid_of(m->entry_hi) != staged_asid) continue;
                }
                found = 1; found_index = i; break;
            }
            if (tlbwit_on()) {
                char ans[96];
                g_tg360_last_tlbp = found ? 1 : 0;   /* [drawCensusTG360] */
                if (found)
                    snprintf(ans, sizeof(ans), "answer=%s idx=%u asid=0x%02X",
                             "HIT", found_index, staged_asid);
                else
                    snprintf(ans, sizeof(ans), "answer=%s asid=0x%02X", "MISS",
                             staged_asid);
                tlbwit_line(IJIM_TLB_OP_TLBP,
                            ijim_exec_cp0_staged_page_mask(),
                            staged_vpn, ans, "");
                if (!found) tlbwit_miss_vpn(staged_vpn);
            }
            /* Publish into the Index register staging (bit0-5 entry, bit31 fail). */
#ifdef RS48_SPSTORE_DBG
            {   extern int printf(const char *, ...);
                unsigned nloaded = 0;
                for (uint32_t i = 0; i < EC_TLB_ENTRIES; i++)
                    if (g_mirror[i].loaded) nloaded++;
                printf("[rs48dbg] TLBP vpn=0x%08X asid=0x%02X -> %s "
                       "(mirror loaded=%u)\n",
                       staged_vpn, staged_asid, found ? "HIT" : "MISS",
                       nloaded);
                for (uint32_t i = 0; i < EC_TLB_ENTRIES; i++)
                    if (g_mirror[i].loaded) {
                        uint32_t pm = sync_page_mask(g_mirror[i].page_mask);
                        uint32_t mask = ~(pm | 0x1FFFu);
                        printf("  [rs48dbg] e[%u] vpn2=0x%08X asid=0x%02X "
                               "lo0v=%d lo1v=%d gbl=%d pm_raw=0x%08X "
                               "cmp(0x%08X vs 0x%08X)\n", i,
                               vpn2_of(g_mirror[i].entry_hi),
                               asid_of(g_mirror[i].entry_hi),
                               !!(g_mirror[i].lo0 & 2u),
                               !!(g_mirror[i].lo1 & 2u),
                               !!(g_mirror[i].lo0 & 1u),
                               g_mirror[i].page_mask,
                               vpn2_of(g_mirror[i].entry_hi) & mask,
                               staged_vpn & mask);
                    }
            }
#endif
            ijim_exec_cp0_put(0, found ? (found_index & 0x3Fu) : 0x80000000u);
            break;
        }
        case IJIM_TLB_OP_TLBR: {
            uint32_t idx = ijim_exec_cp0_staged_index();
            if (tlbwit_on()) {
                char an[64];
                snprintf(an, sizeof(an), "answer=readback idx=%u", idx);
                tlbwit_line(IJIM_TLB_OP_TLBR, ijim_exec_cp0_staged_page_mask(),
                            idx, an, "");
            }
            if (idx >= EC_TLB_ENTRIES) break;  /* ares :348 silent guard */
            const ec_mirror_t *m = &g_mirror[idx];
            /* ares TLBR copies the entry back to staged regs (unloaded slots
             * are zero-valued, matching ares' cleared-entry storage). */
            ijim_exec_cp0_load_staged_from_tlb(m->entry_hi, m->lo0, m->lo1,
                                               m->page_mask);
            break;
        }
        case IJIM_TLB_OP_TLBWI: {
            uint32_t idx = ijim_exec_cp0_staged_index();
            if (tlbwit_on()) {
                char an[64];
                snprintf(an, sizeof(an), "answer=commit idx=%u", idx);
                tlbwit_line(IJIM_TLB_OP_TLBWI, ijim_exec_cp0_staged_page_mask(),
                            idx, an, "");
            }
            if (idx >= EC_TLB_ENTRIES) break;  /* ares :354 silent guard */
            commit_staged(idx, IJIM_TLB_OP_TLBWI);
            break;
        }
        case IJIM_TLB_OP_TLBWR: {
            uint32_t idx = ijim_exec_cp0_random_index();
            if (tlbwit_on()) {
                char an[64];
                snprintf(an, sizeof(an), "answer=random_commit idx=%u", idx);
                tlbwit_line(IJIM_TLB_OP_TLBWR, ijim_exec_cp0_staged_page_mask(),
                            idx, an, "");
            }
            if (idx >= EC_TLB_ENTRIES) break;  /* parity with ares :365 guard */
            commit_staged(idx, IJIM_TLB_OP_TLBWR);
            break;
        }
        default:
            ijim_exec_raise(IJIM_EXEC_RAISE_TLB_BAD_OP,
                            "recomp_tlb_op: op=%d outside measured emission set {0,1,2,3}",
                            op);
    }
    if (op >= 0 && op <= 3) g_op_counts[op]++;
}

uint64_t ijim_exec_tlb_op_count(int op) {
    return (op >= 0 && op <= 3) ? g_op_counts[op] : 0;
}

uint64_t ijim_exec_tlb_mirror_valid_count(void) {
    uint64_t n = 0;
    for (int i = 0; i < EC_TLB_ENTRIES; i++) if (g_mirror[i].loaded) n++;
    return n;
}

void ijim_exec_tlb_last_commit(uint32_t *index_out, uint32_t *va_hi_out,
                               uint32_t *pa_lo_out, uint32_t *pa_hi_out,
                               uint32_t *mask_hi_out) {
    if (index_out) *index_out = g_last_index;
    if (va_hi_out) *va_hi_out = g_last_va;
    if (pa_lo_out) *pa_lo_out = g_last_palo;
    if (pa_hi_out) *pa_hi_out = g_last_pahi;
    if (mask_hi_out) *mask_hi_out = g_last_maskhi;
}

int ijim_exec_tlb_mirror_get(int idx, uint32_t *entry_hi_out, uint32_t *lo0_out,
                             uint32_t *lo1_out, uint32_t *page_mask_out) {
    if (idx < 0 || idx >= EC_TLB_ENTRIES) return 0;
    const ec_mirror_t *m = &g_mirror[idx];
    if (entry_hi_out) *entry_hi_out = m->entry_hi;
    if (lo0_out) *lo0_out = m->lo0;
    if (lo1_out) *lo1_out = m->lo1;
    if (page_mask_out) *page_mask_out = m->page_mask;
    return m->loaded;
}

typedef struct {
    ec_mirror_t mirror[EC_TLB_ENTRIES];
    uint64_t    op_counts[4];
    uint64_t    commits;
    uint32_t    last_index, last_va, last_palo, last_pahi, last_maskhi;
} ec_tlb_ckpt_t;

size_t ijim_exec_tlb_ckpt_size(void) {
    return sizeof(ec_tlb_ckpt_t);
}

int ijim_exec_tlb_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(ec_tlb_ckpt_t)) return -1;
    ec_tlb_ckpt_t s;
    memset(&s, 0, sizeof(s));
    memcpy(s.mirror, g_mirror, sizeof(g_mirror));
    memcpy(s.op_counts, g_op_counts, sizeof(g_op_counts));
    s.commits     = g_commits;
    s.last_index  = g_last_index;
    s.last_va     = g_last_va;
    s.last_palo   = g_last_palo;
    s.last_pahi   = g_last_pahi;
    s.last_maskhi = g_last_maskhi;
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int ijim_exec_tlb_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(ec_tlb_ckpt_t)) return -1;
    ec_tlb_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    memcpy(g_mirror, s.mirror, sizeof(g_mirror));
    memcpy(g_op_counts, s.op_counts, sizeof(g_op_counts));
    g_commits     = s.commits;
    g_last_index  = s.last_index;
    g_last_va     = s.last_va;
    g_last_palo   = s.last_palo;
    g_last_pahi   = s.last_pahi;
    g_last_maskhi = s.last_maskhi;
    return 0;
}
