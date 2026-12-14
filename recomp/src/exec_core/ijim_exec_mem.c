/* ijim_v2 — Phase-1b EXECUTION CORE: MEM_* data path implementation (G2).
 * See ijim_exec_mem.h for the proxy-slot design law and refusal law.
 *
 * EVERY guest memory touch in this file goes through the ijim_mem_readNN /
 * ijim_mem_writeNN accessors
 * from l2_substrate/mem.c — the single translation chokepoint (mem.c ->
 * ijim_tlb_translate). There is no second path (gap G2 "PURELY OUR SIDE").
 *
 * DEV-HOOK-SEAM (installed by lane v2DevHookSeamW2, shape per
 * docs/v2DevWindowW2_impl_2026-11-20.md §4): an address that the ONE
 * normalizer + the cited ares bus decode (src/dev_window/ijim_devwin.h
 * window law) classifies into a DEVICE WINDOW is routed to the existing
 * single devwin dispatch instead of dying at slot_raise. RDRAM (window NONE)
 * continues through ijim_mem_readNN/writeNN exactly as before — the bus
 * CLASSIFICATION happens before either consumer, so this is the SAME single
 * translation path, never a second one (devwin itself REFUSES RDRAM as
 * DENY-NOT-DEVICE; verified by tests/dev_hook_seam). Device refusals raise
 * the NAMED devwin code (DENY-MISSING-INPUT, DENY-UNMAPPED, DENY-WIDTH, ...)
 * — never a zero, never silent.
 *
 * LINK-TIME ACTIVATION (disclosed, deterministic): the devwin entry points
 * are referenced WEAKLY. A binary that links src/dev_window/ijim_devwin.c
 * (every CMake consumer of the device world does, and must, since arming it
 * requires calling ijim_devwin_init) binds the dispatch; a binary that does
 * not link the model (the standalone src/exec_core/Makefile suites, the
 * entry suites) resolves the weak refs to NULL and behaves EXACTLY as before
 * this patch — device addresses keep the pre-existing loud slot_raise
 * refusal. No getenv, no runtime mode switch: resolution is at link time.
 * Additionally the dispatch requires ijim_devwin_is_armed(): a linked-but-
 * never-initialized model (zeroed statics = the forbidden "plausible zero")
 * never serves; accesses take the legacy loud refusal.
 */
#include "exec_core/ijim_exec_mem.h"

#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_cp0.h"
#include "exec_core/ijim_exec_funcs.h"   /* [evRT-P1] note-block seam decls    */
#include "exec_core/ijim_exec_ctx.h"     /* [scmp734PC] bound ctx for $ra quote */

#include "l2_substrate/mem.h"
#include "l2_substrate/mem_fast.h"   /* [kkAccessorInline330] C1: always_inline
                                     * width-accessor impls (reads). */
#include "l2_substrate/tlb.h"   /* [fetchPagingBK250] THE single residency truth */
#include "exec_core/ijim_exec_tlb.h" /* [fetchGateFN254] mirror getters ONLY    */

#include "dev_window/ijim_devwin.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------------
 * [perfAccessorInlineKKC330] C1 — THE WIDTH-ACCESSOR FOLD, BOUND INTO THIS TU.
 *
 * Every guest memory touch in this file still goes through the
 * ijim_mem_readNN / ijim_mem_writeNN chokepoint: the law is unchanged and so
 * is the SOURCE TEXT at all 12 call sites. What changes is only what those
 * names MEAN inside this one translation unit — they are bound here to the
 * `always_inline` `*_impl` bodies in l2_substrate/mem_fast.h, which are
 * byte-for-byte the same bodies mem.c wraps for every other consumer.
 *
 * WHY A TU-LOCAL MACRO RATHER THAN CALLING `*_impl` DIRECTLY:
 * the dev-hook-seam compliance battery (tests/dev_hook_seam/dhs_battery.c,
 * scan_guard_file) audits THIS file by looking for the literal accessor call
 * tokens and requiring every enclosing function body to be window-guarded
 * (`seam_devwin_live` / `is_dev`). Renaming the call sites to `*_impl` makes
 * that audit vacuous — it reported funcs=0 and correctly FAILED, because
 * "accessor calls vanished from the seam file" is precisely the signal that
 * battery exists to raise. Binding the names here keeps the audited text (and
 * the guard requirement) exactly as strong as before while still removing the
 * -O0 call/prologue/marshalling boundary around a body that wave B had already
 * inlined down to a bounds check plus a load.
 *
 * Scope and safety:
 *   - The public external symbols are untouched (mem.c thin wrappers), so
 *     every other TU, test and previously-linked consumer is unaffected.
 *   - Each macro takes exactly the real signature's argument count.
 *   - No call site in this file uses any of these names as a VALUE (verified
 *     tree-wide: zero address-of uses), so there is no function-pointer shape
 *     for the macro to corrupt.
 *   - The failure mode of the underlying always_inline contract is link-time
 *     loud, never a silent runtime difference (see mem_fast.h).
 * ---------------------------------------------------------------------- */
#define ijim_mem_read8(m, vaddr, out)    ijim_mem_read8_impl((m), (vaddr), (out))
#define ijim_mem_read16(m, vaddr, out)   ijim_mem_read16_impl((m), (vaddr), (out))
#define ijim_mem_read32(m, vaddr, out)   ijim_mem_read32_impl((m), (vaddr), (out))
#define ijim_mem_write8(m, vaddr, v)     ijim_mem_write8_impl((m), (vaddr), (v))
#define ijim_mem_write16(m, vaddr, v)    ijim_mem_write16_impl((m), (vaddr), (v))
#define ijim_mem_write32(m, vaddr, v)    ijim_mem_write32_impl((m), (vaddr), (v))

/* --- DEV-HOOK-SEAM weak bindings (link-time optionality, see header note) --
 * The strong declarations live in dev_window/ijim_devwin.h (single source of
 * truth for the enums); the weak re-declarations below make the CALLS in
 * this TU bind iff the model TU is present in the link. */
__attribute__((weak)) extern ijim_devw_window_t
    ijim_devwin_window_of(uint32_t);
__attribute__((weak)) extern int
    ijim_devwin_is_armed(void);
__attribute__((weak)) extern ijim_devwin_rc_t
    ijim_devwin_read(uint32_t, unsigned, uint32_t *);
__attribute__((weak)) extern ijim_devwin_rc_t
    ijim_devwin_read32(uint32_t, uint32_t *);

/* --- CART-READTHROUGH weak binding (lane fullRomExecS1) -------------------
 * l2_substrate/pi.c provides these; the seam engages ONLY when the PI module
 * was explicitly opted-in via ijim_pi_enable_readthrough() by the composition
 * root. A translation-refused LOAD in window-class NONE space below device
 * range gets the cartridge A[23:0] answer (see law comment in pi.h). Binaries
 * that never opt in — every pre-existing suite — keep the exact loud
 * MEM-TRANSLATE refusal unchanged. Stores NEVER consult this path. */
__attribute__((weak)) extern int
    ijim_pi_rom_passthrough(uint32_t, unsigned, uint32_t *);
__attribute__((weak)) extern ijim_devwin_rc_t
    ijim_devwin_write32(uint32_t, uint32_t);
__attribute__((weak)) extern const char *
    ijim_devwin_rc_name(ijim_devwin_rc_t);

/* Predicate: the device model is LINKED and POWERED ON (cited power-on state
 * installed). NULL weak refs (model not in the link) or an un-armed model
 * keep every pre-existing refusal path byte-for-byte unchanged. */
static int seam_devwin_live(void) {
    return ijim_devwin_window_of != NULL &&
           ijim_devwin_is_armed != NULL &&
           ijim_devwin_is_armed() != 0;
}

/* ---- contPreserveEretS26 [cp26] RSPEXEC link-time takeover ----------------
 * Mirror of this file's own DEV-HOOK-SEAM activation law: WEAK references,
 * resolution at link time, plus the executor's own armed latch (a linked-but-
 * never-initialized module never serves — no "plausible zero"). When the
 * composition root has ARMED src/rsp_exec (init'd against the live clock),
 * RSP window traffic (DMEM/IMEM, SP_* IO, SP_PC status port) enters the
 * rsp_exec FACADE instead of taking DENY-RSP-EXEC-REQUIRED. That facade is by
 * its header contract "the ONLY entry for SP-window traffic once armed" and
 * itself routes classification/witness/latching back through the SAME single
 * ijim_devwin dispatch (src/rsp_exec/ijim_rspexec_core.c window_write32 step
 * 1) — there is still exactly ONE bus decode, now one level up. Binaries that
 * do not link rsp_exec, or never arm it (every standalone suite, every
 * historical boot), resolve the weak refs to NULL / unarmed and keep their
 * refusal paths byte-for-byte identical. G-KNOB-ZERO: no getenv, no mode. */
__attribute__((weak)) extern int ijim_rspexec_is_armed(void);
__attribute__((weak)) extern int /* ijim_rspexec_rc_t (int-repr enum) */
    ijim_rspexec_window_read32(uint32_t, uint32_t *, int);
__attribute__((weak)) extern int /* ijim_rspexec_rc_t */
    ijim_rspexec_window_write32(uint32_t, uint32_t, int);
__attribute__((weak)) extern const char *ijim_rspexec_rc_name(int);

static int seam_rspexec_takeover(uint32_t addr32) {
    if (!ijim_rspexec_is_armed || !ijim_rspexec_window_read32 ||
        !ijim_rspexec_window_write32 || !seam_devwin_live()) return 0;
    if (!ijim_rspexec_is_armed()) return 0;
    switch (ijim_devwin_window_of(addr32)) {
    case IJIM_DEVW_WIN_RSP_MEM:
    case IJIM_DEVW_WIN_RSP_IO:
    case IJIM_DEVW_WIN_RSP_STATUS:
        return 1;
    default:
        return 0;
    }
}

/* ---- rspExecFrontS48 [rs48] DEVICE-PROGRESS BOUNDARY ----------------------
 * Mirror of this file's DEV-HOOK-SEAM / RSPEXEC takeover activation law: one
 * WEAK extern, strong definition lives in the composition root (app/main.c),
 * which alone owns clock + pumps. When present, it is invoked for every CPU-
 * origin W32 READ of a *status-register* window BEFORE the read answers, so
 * the model may retire device work whose completion tick is already derived
 * from latched register fields (device timelines run concurrently with a
 * spinning fetch stream on hardware — ares n64/cpu/cpu.cpp stepCount retires
 * devices between instructions regardless of what the CPU is executing, and
 * VI/PI raises are unconditional on thread scheduling per n64/mi/mi.cpp
 * poll()). SAFE-BOUNDARY RULE: a completed load through this seam is an
 * instruction-granularity post-retire point (ares interpreter executes ONE
 * instruction then re-evaluates pending work each stepCount iteration); the
 * warp itself takes NO exceptions, delivers NO interrupts and writes no
 * guest-visible CP0 state — those stay exclusively on the existing scheduler
 * boundary path (sync_mi_lines -> try_interrupt_delivery total order).
 * Amount advanced depends ONLY on device deadlines, NEVER on retired-CPU-
 * instruction counts (not proportional charging). Binaries that never define
 * the symbol (every standalone suite, every historical boot shape) resolve it
 * to NULL and behave byte-for-byte unchanged. G-KNOB-ZERO.               */
__attribute__((weak)) extern void ijim_app_device_progress_boundary(
    unsigned win);

static void seam_device_progress(ijim_devw_window_t win) {
    if (!ijim_app_device_progress_boundary) return;
    switch (win) {                        /* status windows with modeled busy */
    case IJIM_DEVW_WIN_PI:                /* PI_STATUS busy polls             */
    case IJIM_DEVW_WIN_RSP_IO:            /* SP_STATUS bits2/3 DMA spins      */
    case IJIM_DEVW_WIN_RSP_STATUS:        /* SP_PC port same episode class    */
        ijim_app_device_progress_boundary((unsigned)win);
        break;
    default:
        break;                            /* zero effect everywhere else      */
    }
}

/* ---- [fetchPagingBK250] FETCH-CLASS RESIDENCY SEAM (F1) --------------------
 * Law comment lives in ijim_exec_mem.h beside the setter declaration; the
 * fork it repairs is BJ249 suspect_b ("NO INSTRUCTION-FETCH TRANSLATION
 * EXISTS AT ALL") and its first-dead edge hop6→hop7 (`jal 0x410006B0` @
 * 0x80001000 inside engine_game_main executes host-native where silicon took
 * a TLBL into the ROM-head demand pager). The residency predicate IS the
 * single measured TLB table (l2_substrate/tlb.c via ijim_tlb_translate): an
 * architecture-faithful miss test on the fetch VA, consulted BEFORE any grant
 * — no second map, no authored residency state (BJ S1/S2 stay ROM-authored:
 * they become real through the island's own stores + tl* ops once summoned).
 * Window class (canonical low-28 of ijim_ptr_normalize): [0x01000000,
 * 0x01C00000) covers the rs3d page archive as BI248 §3 documents it (pool
 * spans ≈ file 0x4DC30..0x56C30 ∪ 0xE1C30..0x10BC30 under single base
 * 0x4DC30 ⇒ VA pages 0x41000000..0x41BE0000+0xFFF; matches THIS world's own
 * loader geometry: ELF-SEG v=0x41000000 filesz=0xB49B0 + 0x410B49B0 filesz=
 * 0x9CB0 per boot banner), strictly above the 8 MiB identity fast path so
 * nothing < 0x01000000 can ever be checked here. Exhaustive corpus receipt
 * (this tree, gen/recomp/ijim_game.c): 130,200 charge anchors carry PCs in
 * [0x41000000,0x410B5000], ZERO anchors anywhere else in 0x4_______ outside
 * that span — nothing beyond the documented archive can reach this check.
 * NOTE deliberately UNTOUCHED (SINGLE-VARIABLE LAW, BJ TOP_RISK #2 / brief
 * F2-F3 ban): slot_fill/ld32/st32 cart-readthrough ordering, g_ijim_tlb_
 * refill_hook data-path entry points, and the ijim_mem_translate identity
 * fast path all keep their exact current shape. Placement ABOVE the charge
 * site below is declaration order only, zero behavioural content. */
/* [perfRealtime] Fast-path state exported to generated recomp shards (contract.h).
 * Defaults OFF (g_fastmem_enabled=0, rdram=NULL, slow_flags=1) until app main
 * opts in via ijim_exec_fastmem_enable(1), keeping all standalone exec_core
 * unit tests on the exact proxy-slot path. */
ijim_fastmem_t g_ijim_fastmem;
ijim_blkfast_t g_ijim_blkfast = { 0ull, 16ull, 0ull, 1u, 0u };
static int      g_fastmem_enabled;
static uint8_t *g_fastmem_eligible_base;
static uint32_t g_fastmem_eligible_watch_pa = 0xFFFFFFFFu;
static int      g_store_watch_single_ok;
static uint32_t g_store_watch_single_pa = 0xFFFFFFFFu;
static int      g_blk_any_obs;
static int      g_blk_evrt_flag;
static void blk_obs_refresh(void);

static int (*g_ijim_fetch_refill_hook)(uint32_t fetch_vaddr) = NULL;
void ijim_exec_mem_set_fetch_refill_hook(int (*hook)(uint32_t)) {
    g_ijim_fetch_refill_hook = hook;
    ijim_exec_fastmem_refresh();
}

/* ---- [invalidClassBP256] TLB-INVALID-CLASS FETCH DOOR ----------------------
 * BO255 V-a cure spec: silicon distinguishes two fetch fault classes through
 * DIFFERENT doors. A MISS (no entry matches) enters at cell[0x000] (Ares
 * exceptions.cpp trigger(code,cop,tlbMiss=1): tlbMiss && EXL==0 && bits==32 ->
 * offset 0x0000); an INVALID hit (a committed entry MATCHES but the faulting
 * half carries Valid(bit1)=0) raises tlbLoadInvalid — same Cause.ExcCode 2 but
 * tlbMiss=false, so vectorOffset stays at the GENERAL door 0x0180 REGARDLESS
 * of EXL (~/git_repos/ares/ares/n64/cpu/exceptions.cpp:10-17,:35). FN254's
 * covering gate folded both into suppression ("covered"), which swallowed
 * precisely the stage-(ii) events retail used to drive its demand pager full
 * pass (docs/descriptorHuntBO255_impl_2026-11-24.md §4). This second seam
 * delivers class-(c) knocks to the general door; the composition root installs
 * BOTH hooks under the same sentinel, so unarmed legs stay byte-inert by the
 * same call-site guard as the refill seam. */
static int (*g_ijim_fetch_invalid_hook)(uint32_t fetch_vaddr) = NULL;
void ijim_exec_mem_set_fetch_invalid_hook(int (*hook)(uint32_t)) {
    g_ijim_fetch_invalid_hook = hook;
}

#define IJIM_RS3D_FETCH_WIN_LO 0x01000000u   /* canonical low-28 window bounds */
#define IJIM_RS3D_FETCH_WIN_HI 0x01C00000u

#define g_fchk_queries (g_ijim_blkfast.fchk_queries)
static uint64_t g_fchk_misses, g_fchk_served, g_fchk_noserve;
static uint64_t g_fchk_covered;             /* [fetchGateFN254] valid-half suppr. */
static uint64_t g_fchk_invalid;             /* [invalidClassBP256] invalid-class   */
                                            /* deliveries (were FN "covered")     */
uint64_t ijim_exec_mem_fetchcheck_queries(void) { return g_fchk_queries; }
uint64_t ijim_exec_mem_fetchcheck_misses(void)  { return g_fchk_misses; }
uint64_t ijim_exec_mem_fetchcheck_served(void)  { return g_fchk_served; }
uint64_t ijim_exec_mem_fetchcheck_noserve(void) { return g_fchk_noserve; }
uint64_t ijim_exec_mem_fetchcheck_covered(void) { return g_fchk_covered; }
uint64_t ijim_exec_mem_fetchcheck_invalid(void) { return g_fchk_invalid; }

/* ---- [fetchGateFN254 -> invalidClassBP256] TRI-STATE COVERING GATE ---------
 * BM252 TOP_RISK law: retail served its overlay fetches with ZERO TLB misses
 * at every VA already covered by an installed TLB entry; raising a TLBL-MISS
 * there is SYNTHETIC, and any faithful pager response to such a raise
 * necessarily cannibalizes a covering slot via tlbwr's Random-index collision
 * (BM control receipt: HIT idx=0 pmask_raw=0x7FE000 — the ROM 8 MiB identity
 * map). The ordered predicate was therefore residency AND NOT translate-hit
 * in the ENTRY-COVERAGE sense: raise iff NO committed table entry MATCHES the
 * fetch VA at all.
 * BO255 V-a REFINEMENT (this parcel): "match" is not one class. Hardware
 * answers a MATCH whose FAULTING HALF carries Valid(bit1)=0 with
 * tlbLoadInvalid — same Cause.ExcCode 2 but delivered through the GENERAL door
 * cell RAM[0x80000180], never the refill door (ares cpu/tlb.cpp:9-13 raises
 * inside the matching entry; exceptions.cpp trigger() keeps vectorOffset
 * 0x0180 because tlbMiss=false). FN swallowed those stage-(ii) events as
 * "covered" (=39 in the FN/BO armed worlds); the cure spec (§5 of
 * docs/descriptorHuntBO255_impl_2026-11-24.md) makes the gate TRI-STATE:
 *   (a) NO match            -> existing refill-class raise via cell[0x000];
 *   (b) match, faulting half VALID -> translate would have hit anyway
 *       (defensive suppression; FN gate honored, g_fchk_covered stands);
 *   (c) match, faulting half INVALID -> deliver the invalid-class event via
 *       the general-door hook (g_fchk_invalid counts deliveries honestly;
 *       the old blanket counter becomes dead-by-tristate for this class).
 * WHY A MIRROR SCAN AND NOT ijim_tlb_translate ALONE: BK-era translate() skips
 * entries whose halves are access-INVALID before matching (ares tlb.cpp:7
 * valid[lo] semantics), so pages the island has ALREADY answered once with
 * staged-but-invalid EntryLo content (BM armed witness lo=0x1D => Valid bit1=0
 * + PFN=0 — recharacterized by BO §2/§3 as the ROM's OWN unallocated-page
 * sentinel seeded by guest_proc2_8000036f38, read back faithfully) keep
 * re-raising page after page (#3..#8 all inside VPN 0x41004). FIRST-MATCH
 * CLASSIFICATION LAW: like ares TLB::load(), the first entry whose key matches
 * decides the class and no later entry is consulted (translate()'s continue-
 * past-invalid behavior downstream of this seam stays a declared data-path
 * divergence, unchanged here). Half-select mirrors l2_substrate/tlb.c:52
 * exactly: lo-half iff (canon & sel)==0 with sel from the SAME synchronized
 * PageMask math as commit_staged. Semantics replicate CPU::TLBP()'s probe
 * compare EXACTLY (ares interpreter-scc.cpp:329-340; mirror keys stay
 * GUEST-FORM per FIX-D3 law in ijim_exec_tlb.c:219-232), minus ASID-keyed
 * traffic which l2_substrate/tlb.c :43-49 already declares unobserved on this
 * title ("All observed traffic is global=1/ASID=0"): non-global entries never
 * count as covering here either. Reads ONLY (mirror getters); unarmed cost
 * zero (call site behind the hook guard like everything else above). */
static uint32_t fn254_sync_pm(uint32_t raw) {   /* ares cpu/tlb.cpp:95-96 pair  */
    uint32_t pm = raw & ((0xAAAu) << 13);
    return pm | (pm >> 1);
}

/* Tri-state verdict codes (public meaning documented beside the setter). */
#define FN254_CLASS_NO_MATCH        0   /* (a) refill-class door cell[0x000]   */
#define FN254_CLASS_COVERED_VALID   1   /* (b) suppress (FN gate stands)       */
#define FN254_CLASS_COVERED_INVALID 2   /* (c) general-door invalid-class knock */
static int fn254_fetch_class(uint32_t canon) {
    const uint32_t vpn2 = canon & 0xFFFFE000u;  /* EntryHi VPN2 field           */
    for (uint32_t i = 0; i < 32u; i++) {        /* R4300 has 32 entries         */
        uint32_t ehi = 0, lo0 = 0, lo1 = 0, pmask = 0;
        if (!ijim_exec_tlb_mirror_get((int)i, &ehi, &lo0, &lo1, &pmask))
            continue;                            /* slot never loaded           */
        /* [tlbRefillIslandTRH768] Eligibility twin of the faithful-match law
         * now shipped in ijim_tlb_translate (see its block comment). G bits are
         * normalized at commit to gbl = global[0]&&global[1] on BOTH halves
         * (ijim_exec_tlb.c:302-303), so `(lo0&lo1)&1` IS the entry's single
         * global flag here. A non-global pair stays matchable under the
         * title-wide declared ASID law (observed EntryHi ASID always 0, so the
         * mismatch arm never fires today — but the RULE ships so poison rows
         * can no longer be skipped whole-entry). The former blanket skip made a
         * covering poison entry ({V/G set | {V,G}=0} row words, measured loader
         * value 0x01000000) invisible to classification while hardware saw it
         * as THE owner of the VA, feeding exactly the BM252 TOP_RISK class
         * (refill-class MISS raised over a covered VA whose island answer
         * cannibalizes via Random-tlbwr). */
        const uint32_t trh_gbl = (lo0 & lo1) & 1u;   /* commit-normalized G     */
        if (!trh_gbl && (ehi & 0xFFu) != 0u) continue;/* non-global, other ASID */
        const uint32_t pm = fn254_sync_pm(pmask);
        const uint32_t mask = ~(pm | 0x1FFFu);
        if (((ehi & 0xFFFFE000u) & mask) != (vpn2 & mask)) continue;
        /* MATCH decides — first matching entry owns the class (ares tlb.cpp
         * raises inside load() before any further scan). Half-select per
         * l2_substrate/tlb.c:52 law; Valid = EntryLo bit1 per commit_staged
         * (ijim_exec_tlb.c:244-245). */
        const uint32_t sel = ((pm | 0x1FFFu) >> 1) + 1u;
        const int lo_half = ((canon & sel) == 0u);
        const uint32_t lo = lo_half ? lo0 : lo1;
        return (lo & 2u) ? FN254_CLASS_COVERED_VALID : FN254_CLASS_COVERED_INVALID;
    }
    return FN254_CLASS_NO_MATCH;
}

/* [tlbRefillIslandTRH768] DOOR-LOOP STALL VERDICT WITNESS (_DBG presence-sentinel
 * class riding this lane's IJIM_DBG_TRH760_PDTW; STDERR-only, zero stdout bytes;
 * unarmed cost one cached getenv + branch per refused round). Prints the tri-state
 * classification each door-loop round CONSUMES so stage-stall predicates are read
 * off the leg log instead of inferred from frozen census counters (dinv=12-freeze
 * ambiguity in witness1 was exactly such an inference). Observation only: changes
 * no verdict, no counter order, no grant accounting. Rows capped 256 shared with
 * D-STAGE rows; counter keeps counting past cap. */
static int trh_doorwitness_on(void) {
    static int s_cached = -1;
    if (s_cached < 0) s_cached = getenv("IJIM_DBG_TRH760_PDTW") ? 1 : 0;
    return s_cached;
}
static uint64_t g_trh_dw_rows;
#define TRH_DW_CAP 256u

/* One anchor: class-filter first (mask compare), then the architectural miss
 * test on the canonical fetch VA; raise only through the installed service
 * (composition root wires app_tlb_refill TLBL-class — the SAME recorder that
 * writes BadVAddr/Context/Cause per ares memory.cpp:230-234 BEFORE the ROM
 * vector body runs, decodes the door cell LIVE, and grants solely on verified
 * re-translation). A refusal keeps status-quo execution exactly.
 * [fetchGateFN254 -> invalidClassBP256] between translate-miss and raise sits
 * the TRI-STATE COVERING GATE above: a covering match with a VALID faulting
 * half stays suppressed (g_fchk_covered); a covering match whose FAULTING
 * HALF IS INVALID now delivers its TLB-invalid-class knock to the game's own
 * dispatcher through the general-door hook (g_fchk_invalid counts every such
 * delivery); only a NO-match anchor takes the refill-class door. Grant
 * accounting is UNCHANGED shape across both classes: served iff the faulting
 * VA verifiably translates after the ROM's own answer retires.
 * [eretRefetchBR258] ERET-REFETCH RETRY LAW (owner root-cause directive): the
 * single-pass shape above STRANDED cold pages. On real MIPS hardware (and in
 * Ares, our cited oracle), eret resumes at the SAME EPC — the faulting
 * instruction was never retired (ares n64/cpu/exceptions.cpp:19 latches
 * epc=self.ipu.pc and :29-30 reroutes the pipeline to the vector without
 * retiring; interpreter-scc.cpp:291-301 CPU::ERET() restores
 * pc=scc.epc) — so the fetch TRANSLATES AGAIN against the table the handler
 * just modified. After a stage-(i) refill installs the ROM's V=0 sentinel
 * entry (lo=0x1D), that same-PC refetch MATCHES the new entry and its
 * valid-half test raises tlbLoadInvalid INSIDE load() (ares cpu/tlb.cpp:7-13),
 * NOT another tlbLoadMiss (:36-41 are reached only when no entry matches at
 * all). Hardware therefore completes NO_MATCH -> refill(V=0 install) ->
 * re-fetch -> TLB-Invalid(general door) -> bd0 full allocator pass -> DMA +
 * upgrade -> re-fetch(VALID) for EVERY cold page inside its OWN first fault.
 * Our old code stopped after stage (i) and waited for some FUTURE fetch of
 * the same page to knock again — which the era #10 content-starved corpus
 * never delivers (BP TOP_RISK: anchors exhausted, queries frozen at 42).
 * The loop below keeps the BP tri-state doors and grant accounting EXACTLY,
 * but advances one bounded second stage per faulting anchor: max TWO door
 * deliveries per anchor (refill then invalid), advance ONLY on an observed
 * class transition or translate-hit after a refusal (no-transition means the
 * ROM's answer made no progress -> give-up-declare = the pre-BR terminal
 * state, self-fabricated raise loops impossible), zero unbounded recursion,
 * zero knobs. */
static void fetch_residency_check(uint32_t guest_pc) {
    const uint32_t canon = ijim_ptr_normalize(guest_pc);
    const uint32_t off = canon & 0x1FFFFFFFu;
    if (off < IJIM_RS3D_FETCH_WIN_LO || off >= IJIM_RS3D_FETCH_WIN_HI) return;
    g_fchk_queries++;                       /* armed legs only (see call site)*/
    {
        const uint32_t vpn = canon >> 12;
        if (__builtin_expect(g_ijim_fastmem.tlb_tag[vpn & 1023u] == vpn, 1))
            return;                         /* fast TLB cache hit: resident    */
    }
    uint32_t pa = 0;
    if (ijim_tlb_translate(canon, &pa) == 0) return;   /* resident: no fault  */
    int cls = fn254_fetch_class(canon);
    for (int eret_stage = 0; eret_stage < 2; eret_stage++) {  /* BOUND: 2     */
        int rc;
        if (cls == FN254_CLASS_COVERED_VALID) { g_fchk_covered++; return; }
        if (cls == FN254_CLASS_NO_MATCH) {          /* case (a): refill door  */
            g_fchk_misses++;
            if (!g_ijim_fetch_refill_hook) { g_fchk_noserve++; return; }
            rc = g_ijim_fetch_refill_hook(canon);
        } else {                                    /* case (c): general door */
            g_fchk_invalid++;                 /* delivered invalid-class event */
            if (!g_ijim_fetch_invalid_hook) { g_fchk_noserve++; return; }
            rc = g_ijim_fetch_invalid_hook(canon);
        }
        if (rc == 0) { g_fchk_served++; return; }   /* grant: VA now maps     */
        g_fchk_noserve++;                            /* honest refusal record  */
        /* eret -> SAME-EPC re-fetch (ares interpreter-scc.cpp:298 pc=scc.epc):
         * re-adjudicate against the table the handler just mutated. A refetch
         * that TRANSLATES is done (the upgrade landed). Otherwise advance ONLY
         * on an observed class TRANSITION — a same-class repeat means the
         * ROM's own answer made no progress here: give-up-declare exactly as
         * the pre-BR single-pass world did (noserve already counted). */
        uint32_t npa = 0;
        if (ijim_tlb_translate(canon, &npa) == 0) return;
        const int ncls = fn254_fetch_class(canon);
        if (trh_doorwitness_on()) {                /* [TRH768] stall verdict   */
            if (g_trh_dw_rows < TRH_DW_CAP)
                fprintf(stderr, "[trh760P] F-LOOP pc=0x%08X stage=%d rc=%d "
                                "cls=%d->ncls=%d%s\n", canon, eret_stage, rc,
                        cls, ncls, ncls == cls ? " STALL-SAMECLASS" : "");
            g_trh_dw_rows++;
        }
        if (ncls == cls) return;
        cls = ncls;
    }
}

/* ---- [eretRefetchBR258] DATA-PATH ERET-REFETCH SECOND STAGE -----------------
 * AUDIT VERDICT (owner order: audit honestly, do not force symmetry): the
 * data load/store TLB-miss seams in THIS file carry the SAME two-step-law
 * defect but are STRUCTURALLY DIFFERENT from the fetch seam in their FIRST
 * stage. Fetch seam (BK/FN/BP lineage): owns its tri-state classifier and
 * picks the door BEFORE raising. Data seams ([ovlf-2], overlayFeedO207): raw
 * translate-failure (ijim_mem_read and write calls returning rc != 0 through
 * l2_substrate/mem.c
 * :66-79 ijim_mem_translate -> ijim_tlb_translate), then hand EVERY failed
 * access to the ROM's own refill service (g_ijim_tlb_refill_hook, slot_fill
 * budget ovlf_retry<2; ld32/st32 one attempt each — st32 carries the
 * is_store=1 precedent) which filters by BadVAddr inside the island body and
 * grants only on verified re-translation. What NONE of them ever did: after a
 * refused refill round whose island run had installed a V=0 covering entry,
 * hardware's eret re-executes the SAME faulting LOAD/STORE — the second
 * lookup matches the fresh entry with valid[lo]=0 and raises tlbLoadInvalid /
 * tlbStoreInvalid INSIDE the match (ares cpu/tlb.cpp:7-13 load, :49-56 store;
 * exceptions.cpp:36,:38 trigger(2|3,0,tlbMiss=false) keeps vectorOffset at
 * the GENERAL door 0x0180) — the bd0 full allocator pass that arms the real
 * PI DMA + EntryLo upgrade. Our data path stopped at the named refusal
 * instead, so data reads from unpaged 0x41xxxxxx overlay rodata/tables would
 * strand exactly where the fetch path stranded. This helper delivers THAT
 * missing second stage, gated to the same rs3d page-archive window as the
 * fetch seam (measured-traffic law: zero out-of-window data misses <=f1800;
 * out-of-window accesses keep their status-quo named refusals untouched);
 * classification via the SAME fn254_fetch_class mirror scan, delivery via a
 * new composition-root hook running the general door with the recorder's
 * store/load ExcCode select intact. Bounded like the fetch loop: this stage
 * runs at most once per refused round and never loops into another refill. */
static int (*g_ijim_data_invalid_hook)(int is_store, uint32_t vaddr) = NULL;
void ijim_exec_mem_set_data_invalid_hook(int (*hook)(int, uint32_t)) {
    g_ijim_data_invalid_hook = hook;
}
static uint64_t g_dchk_deliveries, g_dchk_granted;   /* data-side census      */
uint64_t ijim_exec_mem_dchk_deliveries(void) { return g_dchk_deliveries; }
uint64_t ijim_exec_mem_dchk_granted(void)    { return g_dchk_granted; }

/* Returns 1 iff the refused-refill access should be RETRIED because the
 * invalid-class knock was delivered AND granted (faulting VA became
 * translateable through the ROM's own answer). Counts honestly. */
static int eret258_data_second_stage(int is_store, uint32_t addr32) {
    const uint32_t canon = ijim_ptr_normalize(addr32);
    const uint32_t off = canon & 0x1FFFFFFFu;
    if (off < IJIM_RS3D_FETCH_WIN_LO || off >= IJIM_RS3D_FETCH_WIN_HI)
        return 0;                               /* outside demand-paged span */
    const int trh_cls = fn254_fetch_class(canon);
    if (trh_doorwitness_on()) {                 /* [TRH768] class-gate verdict */
        if (g_trh_dw_rows < TRH_DW_CAP)
            fprintf(stderr, "[trh760P] D-STAGE vaddr=0x%08X cls=%d "
                            "(want %d) deliveries_so_far=%llu\n", canon,
                    trh_cls, FN254_CLASS_COVERED_INVALID,
                    (unsigned long long)g_dchk_deliveries);
        g_trh_dw_rows++;
    }
    if (trh_cls != FN254_CLASS_COVERED_INVALID)
        return 0;         /* no committed covering entry with an INVALID half*/
    g_dchk_deliveries++;
    const int trh_rc = g_ijim_data_invalid_hook
                     ? g_ijim_data_invalid_hook(is_store, canon) : -2;
    if (trh_doorwitness_on()) {             /* [TRH768] delivery outcome + live
                                             * CP0 view AFTER the ROM answered */
        if (g_trh_dw_rows < TRH_DW_CAP)
            fprintf(stderr, "[trh760P] D-RESULT vaddr=0x%08X rc=%d ctx=0x%08X "
                            "idx_raw=0x%08X ehi_staged=0x%08X lo0_staged=0x%08X "
                            "lo1_staged=0x%08X granted_total=%llu\n", canon,
                    trh_rc, ijim_exec_cp0_get(4), ijim_exec_cp0_get(0),
                    ijim_exec_cp0_staged_entry_hi(),
                    ijim_exec_cp0_staged_entry_lo0(),
                    ijim_exec_cp0_staged_entry_lo1(),
                    (unsigned long long)(g_dchk_granted + (trh_rc == 0 ? 1u : 0u)));
        g_trh_dw_rows++;
    }
    if (trh_rc == 0) {
        g_dchk_granted++;
        return 1;
    }
    return 0;
}

/* ---- [dataDoorTriStateTRH768] DATA-SIDE TRI-STATE DOOR SELECT --------------
 * The fetch seam has knocked its TWO doors by CLASS since FN254/BP256 (NO_MATCH
 * -> refill door cell[0x000]; COVERED_INVALID -> general door cell[0x0180];
 * COVERED_VALID -> suppressed). The data chains (slot_fill OVLF_RETRY_FILL and
 * the ld32/st32 twins in this file) instead ALWAYS knocked the ENTRY_LAW island
 * door first regardless of class — a legacy shape from before any poisoned or
 * sentinel cover could exist. With faithful-match classification shipped above
 * (ijim_tlb_translate twin), that legacy order became actively harmful on
 * COVERED_INVALID rounds: every access to a covered-but-invalid page raised a
 * REFILL-class exception over a genuinely COVERED VA — precisely the synthetic
 * raise BM252 TOP_RISK bans, whose island answer re-commits the same sentinel
 * via Random-tlbwr (advancing CP0 Random, perturbing victim selection, burning
 * ofl2 refills/fail census) before the honest general-door stage ever ran.
 * This helper is the single per-round predicate all three refusal sites consult
 * BEFORE choosing stage-1's door: -1 = out-of-window (status quo refusals stand,
 * same measured-traffic law as eret258_data_second_stage); otherwise the tri-
 * state class itself. Sites skip the entry-door knock iff class==COVERED_INVALID
 * and fall straight through to eret258_data_second_stage, which keeps its own
 * recomputed gate (defense-in-depth, deterministic double-read). Unarmed cost:
 * one extra fn254 mirror scan per ALREADY-refused round only (cold path). */
static int datafault_door_class(uint32_t addr32) {
    const uint32_t canon = ijim_ptr_normalize(addr32);
    const uint32_t off   = canon & 0x1FFFFFFFu;
    if (off < IJIM_RS3D_FETCH_WIN_LO || off >= IJIM_RS3D_FETCH_WIN_HI)
        return -1;                              /* outside demand-paged span */
    const int cls = fn254_fetch_class(canon);
    if (trh_doorwitness_on()) {                 /* [TRH768] final silence gap   */
        if (g_trh_dw_rows < TRH_DW_CAP)         /* closed: DOORSEL names the    */
            fprintf(stderr, "[trh760P] DOORSEL vaddr=0x%08X cls=%d door=%s\n",
                    canon, cls,
                    cls == FN254_CLASS_COVERED_INVALID ? "GENERAL" :
                    cls == FN254_CLASS_NO_MATCH      ? "ENTRY"   :
                    cls == FN254_CLASS_COVERED_VALID ? "NONE(valid)" : "?");
        g_trh_dw_rows++;
    }
    return cls;
}

/* ---- cpuBlockChargeAX237 [cpuBLKCHG] OWNER-AUTHORIZED OPTION O-b — PER-BASIC-BLOCK
 * STATIC MIPS INSTRUCTION TIME CHARGING (default-ON, zero knobs).
 * OWNER RULING 2026-11-24 verbatim core (docs/CANONICAL_BANK_substrate_2026-11-23.md
 * OWNER RULING paragraph): "I explicitly authorize Option O-b (per-basic-block static
 * MIPS instruction charging) + corpus regen + Era #10 rebank". This RETIRES the O-c
 * probe kernel this file previously carried behind IJIM_RSPEX_CPUCHARGE (wave brief
 * contract item C: sentinel + epoch-window gating REMOVED; concurrent-RSP epoch
 * machinery untouched; O-c lives on only in git history through d70b249).
 *
 * CHARGE DERIVATION (ZERO tuned constants — same domain identity AP235 §2 cited, now
 * applied to EVERY retired instruction instead of memory refs only):
 *   ares n64/n64.hpp:67-69 Thread::step(clocks){clock += clocks}; CPU retires charge
 *   step(1*2) each (ares n64/cpu/cpu.cpp:140,:148,:153); CP0 Count folds at >>1 =
 *   CPU/2 (cpu.cpp:68-73). Banked cpEpochL identity pins our sim tick == CP0 Count ==
 *   CPU/2 == 46'875'000 Hz => EXACTLY 2 CPU cycles per tick => one retired MIPS
 *   instruction costs 1 cycle = 0.5 ticks with an EXACT 1-bit carry (owner ruling:
 *   "1 CPU cycle/retired instruction = 0.5 ticks exact-carry per Ares cpu.cpp
 *   step(1*2), CP0 Count=CPU/2"). No CPI table, no compensation constant may ever be
 *   added atop it (ERA #9 general law).
 *
 * EMISSION SURFACE: scripts/exec_lane/cpu_block_charge_ax.py (disclosed transform #7
 * of scripts/exec_lane/regen_pipeline.sh) calls ijim_cpu_block_charge(N, pc) at every
 * region-entry anchor (function head / label / taken-branch body / post-branch and
 * post-switch continuation / case entries) with N = the STATIC count of emitted guest
 * instructions between that anchor and the region's terminator (is24_instrument.py
 * --icount precedent: duplicates live at distinct host positions and bill exactly when
 * their own copy executes; runs after goto/return/tail-edge are DEAD and never billed).
 * Dynamic total charged cycles therefore == retired MIPS instructions, ALU included —
 * the AN §O-a declared conservatism ("memory-ref-only billing cannot see non-memory
 * retirement") is what O-b exists to retire.
 *
 * FRACTIONAL-TICK ACCUMULATOR (determinism contract): g_blk_pending_cycles is a pure
 * pending-CYCLE sum. Settlement drains floor(pending/2) WHOLE ticks into the clock and
 * leaves ONLY the parity bit (pending &= 1): exact 1-bit carry across millions of
 * blocks, zero rounding drift, no floating point anywhere. Sub-tick residue can never
 * lose guest-visible time because the finest guest-readable resolution (CP0 Count) is
 * itself 2 cycles/tick. Reset only at power-on (ijim_exec_mem_reset).
 *
 * BOUNDED-QUANTUM SERVICING (wave brief item B; fixes AP235 §4.3 mid-span preemption
 * gap — "charging stretches guest author cadence directly instead of pre-empting
 * mid-span"): whenever accumulated charge reaches Q WHOLE TICKS inside a guest body,
 * settle + advance + service the pumps through the SAME weak service-after-advance
 * hook the rs48 warp loop uses (ijim_app_clock_service -> g_rs48_in_progress-guarded
 * bridges_poll in src/app/main.c). QUANTUM PROVENANCE (declared, from an EXISTING
 * contract constant, NOT tuned): Q = DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN = 8 ticks
 * (src/rsp_exec/ijim_rspexec_core.c:194-195 ":13 engine slots per :8 simulated
 * ticks"; budget math keeps its fixed-point carry across windows of DEN ticks,
 * core.c:934-942), i.e. one servicing quantum consumes EXACTLY one whole ratio window
 * (13 engine slots) with ZERO fractional residue in RX_RATIO_CARRY. Classified-device
 * MMIO reads/writes additionally drain-before-answer (AP ordering; ares answers SCC
 * traffic AFTER forceSynchronize, n64/rsp/io.cpp:48,:65 — we bill elapsed charged time
 * first rather than fast-forwarding the engine, AK §6 S3 rejected for A1 starvation).
 *
 * LAWS: SIMULATED-CLOCK-PURE (no host inputs; advances are pure functions of the guest
 * execution sequence + integer arithmetic). IDLE-COPROCESSOR-EARNS-NOTHING untouched
 * (this kernel buys CPU-side bus ownership; grants to idle engines still refund as
 * law says — spec R-REFUND). Scheduler W1-W3 1t step charges stay ADDITIVE. The clock
 * ALWAYS gains time as work executes — the A1 deadline-consumption starvation mode
 * remains structurally unreachable (charges approach deadlines by progress; they never
 * fast-forward completions out of the future). CP0 Count unfreeze DECLARED census item
 * (guest timers now move with charging — int_taken deltas expected and honest).
 * Non-app binaries that never link app main resolve the weak service hook to NULL and
 * keep pure clock accounting only (same link-time activation law as seam_* above). */
__attribute__((weak)) extern void ijim_app_clock_service(void);
/* [csCS283 interruptTakeCS283] ANCHOR take-hop probe (lane CS): optional
 * composition-root callback consulted at EVERY region-entry charge boundary so
 * a masked Cause.IP2 that went pending mid-body is delivered at the very next
 * architectural instruction boundary (ares cpu.cpp:136-144 sampling granularity)
 * instead of waiting for the resident body to unwind to the scheduler. The app
 * resolves this weak symbol to its real delivery machinery (interrupt_delivery_core
 * anchor mode + resident-context shadow-save keyed g_ctx_owner_tcb); binaries
 * that never link app main resolve it NULL and keep pure clock accounting only
 * (identical link-time activation law as ijim_app_clock_service directly above).
 * Placement is deliberately LAST in the charge site so guest-visible side
 * effects (retirement billing, TLB-miss/fetch-refill exception time) nest under
 * the SAME ordering they had before this lane; see the F1 placement law below. */
__attribute__((weak)) extern void ijim_app_anchor_take_probe(uint32_t guest_pc);

#define IJIM_CPU_CYCLES_PER_TICK   2u /* CPU 93'750'000 Hz / tick 46'875'000 Hz (cpEpochL) */
/* Quantum provenance: see block comment above — this MUST equal
 * DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN (rsp_exec core); dhs_battery B7 pins equality
 * through the public accessor so a silent ratio change trips the test, not physics. */
#define IJIM_BLKCHG_QUANTUM_TICKS  8u

#define g_blk_pending_cycles (g_ijim_blkfast.pending_cycles)
#define g_blk_events         (g_ijim_blkfast.blk_events)
#define g_blk_ticks_total    (g_ijim_blkfast.blk_ticks_total)

uint64_t ijim_exec_mem_blkchg_events(void) { return g_blk_events; }
uint64_t ijim_exec_mem_blkchg_ticks(void)  { return g_blk_ticks_total; }
uint64_t ijim_exec_mem_blkchg_quantum(void) { return IJIM_BLKCHG_QUANTUM_TICKS; }

/* Drain/settle. force=1 at classified device visits (advance ANY whole ticks before
 * answering); force=0 from block-entry charges (settle only once >= Q whole ticks have
 * accumulated — the bounded servicing quantum). Advances ONLY the sim clock, then runs
 * one pump-service pass per advance event (service-after-advance law twin to rs48). */
static void blkchg_settle(uint32_t where32, int force) {
    if (force)
        g_ijim_blkfast.settle_limit_cycles = 2ull * IJIM_BLKCHG_QUANTUM_TICKS;
    uint64_t whole = g_blk_pending_cycles >> 1;
    if (!whole || (!force && whole < IJIM_BLKCHG_QUANTUM_TICKS)) return;
    const ijim_clock_t *cst = ijim_exec_clock();
    if (!cst) return;                             /* unbound clock: hold pending          */
    g_blk_pending_cycles &= 1ull;                 /* leave ONLY the parity bit = carry    */
    uint64_t before = ijim_clock_now(cst);
    ijim_clock_advance((ijim_clock_t *)cst, whole);
    g_blk_events++; g_blk_ticks_total += whole;
    if (ijim_app_clock_service) {
        if (__builtin_expect(force || !g_ijim_blkfast.devwin_wseq_ptr ||
                             (before + whole) >= g_ijim_blkfast.svc_next_tick ||
                             *g_ijim_blkfast.devwin_wseq_ptr != g_ijim_blkfast.svc_last_wseq, 0))
            ijim_app_clock_service();
    }
    {   /* [_DBG sentinel IJIM_DBG_CPUBLK] stderr-only census (rate-law capped: first
         * 400 + 1/64 thereafter, hard cap 8192): settle cadence + supply-liveness join. */
        static int dbg = -1;
        static uint64_t prints;
        if (dbg < 0) dbg = getenv("IJIM_DBG_CPUBLK") ? 1 : 0;
        if (dbg && ((g_blk_events <= 400u) || ((g_blk_events & 63u) == 0))) {
            if (prints < 8192u) {
                prints++;
                fprintf(stderr, "[cpuBLK] #%llu +%llu t %llu->%llu pend=%llu @0x%08X\n",
                        (unsigned long long)g_blk_events, (unsigned long long)whole,
                        (unsigned long long)before,
                        (unsigned long long)ijim_clock_now(cst),
                        (unsigned long long)g_blk_pending_cycles, where32);
            } else if (prints == 8192u) {
                prints++;
                fprintf(stderr, "[cpuBLK] ... further lines suppressed (cap)\n");
            }
        }
    }
}

/* ---- [clCL275 wakeResumeFixCL275] READ-ONLY BLOCK-OBSERVER SEAM ------------
 * Header law in ijim_exec_mem.h. One optional read-only callback on the same
 * guest-PC-carrying chokepoint the evrt/residency observers already use.
 * Installed exclusively from the composition root under the _DBG sentinel
 * IJIM_DBG_CLWAKE; NULL everywhere else => one static load + branch. */
static void (*g_cl_blk_observer)(uint32_t guest_pc);
void ijim_exec_set_blk_observer(void (*obs)(uint32_t guest_pc)) {
    g_cl_blk_observer = obs;
    blk_obs_refresh();
}

/* ---- [fhFH299 poisonWriterFH299] companion slots (header law applies) -----
 * Independent fnptrs so a byte-store class-splitter leg coexists with any
 * A-slot holder. Both read-only, both NULL by default (one static load +
 * branch when unarmed), neither ever raises or writes guest/host state. */
static void (*g_fh_subword_watch_b)(uint32_t addr32, uint32_t value,
                                    unsigned width_bits);
void ijim_exec_set_subword_store_watch_b(
    void (*fn)(uint32_t addr32, uint32_t value, unsigned width_bits)) {
    g_fh_subword_watch_b = fn;
    ijim_exec_fastmem_refresh();
}
static void (*g_fh_charge_obs)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer(void (*obs)(uint32_t guest_pc,
                                                 uint32_t n_insns)) {
    g_fh_charge_obs = obs;
    blk_obs_refresh();
}
/* [fkFK302] independent companion C slot (header law): coexists with any
 * B-slot holder on the same leg; NULL-defaulted read-only observer.        */
static void (*g_fk_charge_obs_c)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_c(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_fk_charge_obs_c = obs;
    blk_obs_refresh();
}

/* [foFO306] independent companion D slot (header law, FK precedent):
 * coexists with any B/C-slot holder on the same leg; NULL-defaulted read-only
 * observer. mailChoreoFO306 poster-attribution anchors ride this seam.     */
static void (*g_fo_charge_obs_d)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_d(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_fo_charge_obs_d = obs;
    blk_obs_refresh();
}

/* [fpFP307] independent companion E slot (header law, FH/FK/FO precedent):
 * coexists with any B/C/D-slot holder on the same leg; NULL-defaulted read-only
 * observer. chapterEntryFP307 windowed anchor-hit census rides this seam.   */
static void (*g_fp_charge_obs_e)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_e(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_fp_charge_obs_e = obs;
    blk_obs_refresh();
}

/* [fqFQ308 engineBootstrapFQ308] independent companion G slot (header law,
 * FH A / FK C / FO D / FP E precedent): NULL-defaulted read-only observer on
 * the corpus-wide body-head charge chokepoint. This lane rides it for a
 * PER-THREAD execution band over the engine-bootstrap knot (AF2E8 post-wake
 * itinerary + thread_entry_loop_11 post-spawn fate). Never raises, never
 * writes state. Unarmed cost: ONE static load + branch.                   */
static void (*g_fq_charge_obs_g)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_g(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_fq_charge_obs_g = obs;
    blk_obs_refresh();
}

/* [frFR309 vanishedThreadFR309] independent companion H slot (header law,
 * FH/FK/FO/FP/FQ precedent): NULL-defaulted read-only observer on the
 * corpus-wide body-head charge chokepoint. This lane rides it to adjudicate
 * engineBootstrapFQ308 T2 — whether tcb 0x4004D3A0 executed ANYTHING after
 * issuing TASK-START #3 @10,220,856, which arm of the ROM's own osStartThread
 * priority-preempt predicate it took, and whether the guest-authored run-queue
 * ever carried it again. Never raises, never writes state. Unarmed cost:
 * ONE static load + branch.                                                 */
static void (*g_fr_charge_obs_h)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_h(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_fr_charge_obs_h = obs;
    blk_obs_refresh();
}

/* [fsFS310 levelLoadDriverFS310] independent companion I slot (header law,
 * FH/FK/FO/FP/FQ/FR precedent): NULL-defaulted read-only observer on the
 * corpus-wide body-head charge chokepoint. This lane rides it to name the
 * post-beat-7 progression owner per vanishedThreadFR309 §8 — who drives
 * level_load_core_dispatch after loop_11's ROM-legal successor-reap, via the
 * two overlay caller routes, plus the task#3 handler-dispatch inventory and
 * the task ladder past #3. Never raises, never writes state. Unarmed cost:
 * ONE static load + branch.                                                 */
static void (*g_fs_charge_obs_i)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_i(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_fs_charge_obs_i = obs;
    blk_obs_refresh();
}

/* [gbGB319 lapOneTraceGB319] INDEPENDENT J-SLOT (header law comment): lap-1
 * continuation PC-window trace feed for the AF2E8 convoy-freeze fix-
 * prerequisite census. Never raises, never writes state. Unarmed cost: ONE
 * static load + branch.                                                     */
static void (*g_gb_charge_obs_j)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_j(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_gb_charge_obs_j = obs;
    blk_obs_refresh();
}

/* [gcGC320 e10AccountingGC320] INDEPENDENT K-SLOT (header law comment): E10
 * wake-handoff accounting trial — libultra entry taps + charged-block
 * provenance + restore-island $k0 base capture. Never raises, never writes
 * state. Unarmed cost: ONE static load + branch.                            */
static void (*g_gc_charge_obs_k)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_k(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_gc_charge_obs_k = obs;
    blk_obs_refresh();
}

/* [musyxLockMC382 audioCounterCensusMC382] INDEPENDENT L-SLOT (header law
 * comment): read-only body-entry census for the MusyX pending-audio-DMA
 * lockout (daemon / ai-dma start / mixer update / drain spin / audio service
 * loop / vi_mode_reinit + drive_mount_load supply markers). Never raises,
 * never writes state. Unarmed cost: ONE static load + branch.               */
static void (*g_mc_charge_obs_l)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_l(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_mc_charge_obs_l = obs;
    blk_obs_refresh();
}

/* [readyPreemptRB392 readyPreemptRB_lane] INDEPENDENT M-SLOT (header law
 * comment): read-only interrupt-return preemption epilogue-chain census for
 * the ROM bodies __osException / exc-code table / priority compare /
 * runq prepend+enqueue / thread pop / dispatch-next / restore island /
 * MI-mask+ERET + os_event_message_post. Never raises, never writes state.
 * Unarmed cost: ONE static load + branch.                                  */
static void (*g_rb_charge_obs_m)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_m(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_rb_charge_obs_m = obs;
    blk_obs_refresh();
}

/* [callerCadenceLO452] INDEPENDENT N-SLOT (header law comment): read-only
 * finisher-caller cadence census over frame_post_seal_gc / dl_frame_seal /
 * overlay caller bodies / suspend-park queue identity / recv re-entry /
 * viMgrMain+claim samplers. Never raises, never writes state.                */
static void (*g_lo_charge_obs_n)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_n(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_lo_charge_obs_n = obs;
    blk_obs_refresh();
}

/* [lateWindowOY463] INDEPENDENT O-SLOT (header law comment, FH/FK/FO/FP/FQ/
 * FR/FS/GB/GC/MC/RB/LO precedent): read-only frontend-handoff census for the
 * post-mempak-episode late window — boot-presentation driver head entries
 * (present_lucasarts_logo et al.), loop-pass proxy anchors, claim-clock gate
 * cell samples and a tick-banded AF charge-district histogram. Never raises,
 * never writes state. Unarmed cost: ONE static load + branch.               */
static void (*g_oy_charge_obs_o)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_o(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_oy_charge_obs_o = obs;
    blk_obs_refresh();
}

/* [gfxFeedStarveVE496] INDEPENDENT Q-SLOT subword-store witness (header law
 * comment, FH B-slot precedent): read-only byte/H16 commit tap reserved for the
 * display-list FEED gate-chain census — the coldtbl arm/clear cell
 * (flag_63 @0x40050E93), its parity + msg-pending siblings, the DL parity-head
 * table, the seal spin cell and the VI slot ring count/status/slots. Own fnptr,
 * NULL by default, NEVER raises, NEVER writes guest/host state. Unarmed cost:
 * ONE static load + branch per subword commit. Kept separate from the FH B slot
 * so a VE leg coexists with FH/XN subword holders.                        */
static void (*g_ve496_subword_watch_q)(uint32_t addr32, uint32_t value,
                                       unsigned width_bits);
void ijim_exec_set_subword_store_watch_q(
    void (*fn)(uint32_t addr32, uint32_t value, unsigned width_bits)) {
    g_ve496_subword_watch_q = fn;
    ijim_exec_fastmem_refresh();
}

/* [gfxFeedStarveVE496] INDEPENDENT Q-SLOT charge observer (header law,
 * LO N-slot / OY O-slot / DR P-slot precedent chain): read-only chain-anchor
 * census over the display-list FEED gate chain (dl_frame_seal,
 * frame_post_seal_gc, vi_slot_claim_dispatch, viMgrMain). Never raises,
 * never writes state. Unarmed cost: ONE static load + branch.             */
static void (*g_ve496_charge_obs_q)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_q(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_ve496_charge_obs_q = obs;
    blk_obs_refresh();
}

/* [feedGateHeadsVG501] INDEPENDENT R-SLOT committed-word witness (header
 * law): fires for every committed 32-bit store inside the arm-time inclusive
 * range [g_vg501_wlo, g_vg501_whi], carrying the pre-store word value and
 * the emitted-call-site HOST return address.  Own fnptr (VE Q-slot / FH
 * B-slot precedent) so this leg never displaces the A-slot app_store_watch
 * or any sibling holder.  NULL by default; never raises; never writes state.
 * Unarmed cost: ONE static load + branch per committed word store.        */
static ijim_exec_committed_word_fn g_vg501_word_watch_r;
static uint32_t g_vg501_wlo, g_vg501_whi;
void ijim_exec_set_committed_word_watch_r(ijim_exec_committed_word_fn fn,
                                        uint32_t lo, uint32_t hi) {
    /* Fail-closed on a silly range: a wide window would put a bus read in
     * front of every direct store in the address space, which is not what
     * the seam was bought for.  64 bytes covers the 3-cell head/watermark
     * window with room and is far below any hot-path risk. */
    if (fn == NULL || hi < lo || (hi - lo) >= 64u) {
        g_vg501_word_watch_r = NULL;
        g_vg501_wlo = g_vg501_whi = 0u;
        ijim_exec_fastmem_refresh();
        return;
    }
    g_vg501_wlo = lo & ~3u;
    g_vg501_whi = hi & ~3u;
    g_vg501_word_watch_r = fn;
    ijim_exec_fastmem_refresh();
}

/* [feedGateHeadsVG501] INDEPENDENT R-SLOT charge observer (header law):
 * heartbeat + anchor census driver for the head-cell lifeline witness.
 * Never raises, never writes state.  Unarmed cost: ONE static load +
 * branch per charge site.                                                */
static void (*g_vg501_charge_obs_r)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_r(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_vg501_charge_obs_r = obs;
    blk_obs_refresh();
}

/* [sealDriverReentryZJ504] INDEPENDENT S-SLOT (header law comment): read-only
 * anchor census over the boot-presentation seal-driver re-entry contract and
 * the drive-mount completion-wait park chain. Never raises, never writes
 * state. Unarmed cost: ONE static load + branch.                            */
static void (*g_zj504_charge_obs_s)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_s(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_zj504_charge_obs_s = obs;
    blk_obs_refresh();
}

/* [mgStarvedRecordOriginMG507] INDEPENDENT T-SLOT committed-word witness
 * (header law): byte-for-byte the R-slot contract applied to a RUNTIME-
 * ALLOCATED span instead of three static cells — fires for every committed
 * 32-bit store inside the arm-time inclusive range [g_mg507_wlo,g_mg507_whi],
 * carrying the pre-store word value and the emitted-call-site HOST return
 * address, so an anonymous heap record's authoring instruction is identified
 * at instruction grade by addr2line on the caller_ra.  Own fnptr (VG R-slot /
 * VE Q-slot / FH B-slot precedent) so this leg never displaces the A-slot
 * app_store_watch or any sibling holder.  NULL by default; never raises;
 * never writes state.  Unarmed cost: ONE static load + branch per committed
 * word store.                                                              */
static ijim_exec_committed_word_fn_t g_mg507_word_watch_t;
static uint32_t g_mg507_wlo, g_mg507_whi;
void ijim_exec_set_committed_word_watch_t(ijim_exec_committed_word_fn_t fn,
                                          uint32_t lo, uint32_t hi) {
    /* Fail-closed on a silly range, exactly as the R-slot setter does: a wide
     * window would put a bus read in front of every direct store. */
    if (fn == NULL || hi < lo || (hi - lo) >= 64u) {
        g_mg507_word_watch_t = NULL;
        g_mg507_wlo = g_mg507_whi = 0u;
        ijim_exec_fastmem_refresh();
        return;
    }
    g_mg507_wlo = lo & ~3u;
    g_mg507_whi = hi & ~3u;
    g_mg507_word_watch_t = fn;
    ijim_exec_fastmem_refresh();
}

/* [mgStarvedRecordOriginMG507] INDEPENDENT T-SLOT charge observer (header
 * law): anchor census over the matrix-consumer chain body heads. Never
 * raises, never writes state.  Unarmed cost: ONE static load + branch.     */
static void (*g_mg507_charge_obs_t)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_t(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_mg507_charge_obs_t = obs;
    blk_obs_refresh();
}

/* [instRecProducerIP556] INDEPENDENT W-SLOT committed-word witness (header
 * law): byte-for-byte the MG T-slot contract applied to the inst_rec instance
 * RECORD-BLOCK span instead of a starved-matrix span — fires for every
 * committed 32-bit store inside the arm-time inclusive range
 * [g_ip556_wlo, g_ip556_whi], carrying the pre-store word value and the
 * emitted-call-site HOST return address, so the record-field authoring
 * instruction is identified at instruction grade.  Own fnptr (MG T-slot /
 * VG R-slot / VE Q-slot / FH B-slot precedent) so this leg never displaces
 * the A-slot app_store_watch nor any sibling holder.  NULL by default; never
 * raises; never writes state.  Unarmed cost: ONE static load + branch per
 * committed word store.                                                     */
static ijim_exec_committed_word_fn_t g_ip556_word_watch_w;
static uint32_t g_ip556_wlo, g_ip556_whi;
void ijim_exec_set_committed_word_watch_w(ijim_exec_committed_word_fn_t fn,
                                          uint32_t lo, uint32_t hi) {
    /* Fail-closed on a silly range, exactly as the R/T-slot setters do: a wide
     * window would put a bus read in front of every direct store. */
    if (fn == NULL || hi < lo || (hi - lo) >= 64u) {
        g_ip556_word_watch_w = NULL;
        g_ip556_wlo = g_ip556_whi = 0u;
        ijim_exec_fastmem_refresh();
        return;
    }
    g_ip556_wlo = lo & ~3u;
    g_ip556_whi = hi & ~3u;
    g_ip556_word_watch_w = fn;
    ijim_exec_fastmem_refresh();
}

/* [instRecProducerIP556] INDEPENDENT BB-SLOT charge observer (header law):
 * anchor census over the inst_rec record-author read sites + the record-block
 * producer heads.  Never raises, never writes state.  Unarmed cost: ONE static
 * load + branch per charge site.                                             */
static void (*g_ip556_charge_obs_bb)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_bb(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns)) {
    g_ip556_charge_obs_bb = obs;
    blk_obs_refresh();
}

/* [driveSlotReleaseArgWitnessDSRA748] INDEPENDENT AC-SLOT charge observer
 * (header law comment, FH/FK/.../DR P / AV AA / DS AB precedent chain):
 * drive mount/release ARGUMENT-WITNESS tap — body-head entries of
 * drive_mount_load @0x40004620, drive_mount_release @0x400047A4, paired
 * dispatcher guest_raw1_80001588 head @0x40001588, handle allocator
 * guest_proc1_80003d08 head @0x40003D08. The app callback reads registers
 * through the bound machine context ONLY. Never raises, never writes state.
 * Unarmed cost: ONE static load + branch per charge site.                   */
static void (*g_dsra748_charge_obs_ac)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_ac(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns)) {
    g_dsra748_charge_obs_ac = obs;
    blk_obs_refresh();
}

/* [titleMenuPadPumpCureTMP811] INDEPENDENT AD-SLOT (header law): mq/wake/
 * pad-pump per-event witness on the libultra entry taps + resume-site heads.
 * Never raises, never writes state. Unarmed cost: ONE static load + branch. */
static void (*g_tmp811_charge_obs_ad)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_ad(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns)) {
    g_tmp811_charge_obs_ad = obs;
    blk_obs_refresh();
}
/* [titleDispatchPumpCureTDP818] INDEPENDENT AE-SLOT charge observer:
 * title_tile_streamer flood-loop range census. Never raises, never writes
 * state. Unarmed cost: one NULL load + branch. */
static void (*g_tdp818_charge_obs_ae)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_ae(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns)) {
    g_tdp818_charge_obs_ae = obs;
    blk_obs_refresh();
}

/* [taskHostDispatchCureTHD819] independent AF-slot PTAM pump-lap segment
 * census tap (NULL when unarmed): head-arrival rows for the title-artwork
 * pump loop + dc0 token heads. Observation only; never raises/writes.     */
static void (*g_thd819_charge_obs_af)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_af(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns)) {
    g_thd819_charge_obs_af = obs;
    blk_obs_refresh();
}

/* ---- [allocWitnessAW AW1] INDEPENDENT AG-SLOT charge tap ------------------
 * Law lives in src/app/main.c (allocwit_* block): env-gated (_DBG class,
 * IJIM_ALLOCWIT) allocator-lifetime + inflate-destination witness keyed on
 * body-head entries at lane-supplied guest PCs. NULL-defaulted read-only
 * observer; when unset this slot adds ONE predicted load+branch to the
 * already-guarded observer block (and the whole block stays behind
 * g_blk_any_obs==0 when nothing whatsoever is armed => zero cost posture). */
static void (*g_awit_charge_obs_ag)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_ag(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns)) {
    g_awit_charge_obs_ag = obs;
    blk_obs_refresh();
}

/* [degenerateComposeOriginRH511] INDEPENDENT U-SLOT charge observer (header
 * law): compose-operand provenance anchors. Never raises, never writes
 * state.  Unarmed cost: ONE static load + branch.                           */
static void (*g_rh511_charge_obs_u)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_u(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_rh511_charge_obs_u = obs;
    blk_obs_refresh();
}

/* [scaleZeroOriginSZ521] V-slot committed-word watch (see header for the
 * law: post-commit fire, canonical-form range test, arm-time fail-closed
 * window).  Zero-initialised = unarmed; the setter validates BEFORE
 * publishing so a bad arm can never widen the hot-path window. */
static ijim_exec_committed_word_fn_v g_sz521_word_watch_v;
static uint32_t g_sz521_wlo, g_sz521_whi;
void ijim_exec_set_committed_word_watch_v(ijim_exec_committed_word_fn_v fn,
                                         uint32_t lo, uint32_t hi) {
    if (!fn) {
        g_sz521_word_watch_v = NULL;
        g_sz521_wlo = g_sz521_whi = 0u;
        ijim_exec_fastmem_refresh();
        return;
    }
    /* Fail-closed arm validation: an inverted or oversized window is
     * refused rather than trusted.  64 bytes is this lane's ceiling (it
     * needs 12); asking for more is almost certainly a mis-arm, and a
     * runaway window on a live corpus is how this class of instrument
     * becomes the slowdown instead of the answer. */
    if (hi < lo || (hi - lo) >= 64u) {
        g_sz521_word_watch_v = NULL;
        ijim_exec_fastmem_refresh();
        return;
    }
    g_sz521_wlo = lo;
    g_sz521_whi = hi;
    g_sz521_word_watch_v = fn;
    ijim_exec_fastmem_refresh();
}
/* [scaleZeroOriginSZ521] V-slot charge-anchor census observer (same
 * precedent chain as the U-slot above): read-only arrival counting at the
 * corpus-wide block-charge heads of the SCALE producer chain
 * (get_frame_delta_time / pad_records_pump / sample_frame_time_ratios /
 * vi_time_ratio_sample / vi_count_timing_ratio_delta) and the consumer
 * builder heads.  Never raises, never writes guest state.  Unarmed cost:
 * ONE static load + branch per charge site.                             */
static void (*g_sz521_charge_obs_v)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_v(void (*obs)(uint32_t guest_pc,
                                                  uint32_t n_insns)) {
    g_sz521_charge_obs_v = obs;
    blk_obs_refresh();
}

/* [canvasReturnCC536] INDEPENDENT W-SLOT (header law comment): read-only
 * logo-loop gate-conjunct evaluation census + canvas-init entry/exit pair
 * arrivals.  Never raises, never writes guest state.  Unarmed cost: ONE
 * static load + branch per charge site.                                    */
static void (*g_cc536_charge_obs_w)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_w(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_cc536_charge_obs_w = obs;
    blk_obs_refresh();
}

/* [skipFlagMarchSF538] INDEPENDENT X-SLOT (header law comment): read-only
 * exact-{pc,n_insns}-keyed gate-conjunction progress ladder.  Never raises,
 * never writes guest-visible state.  Unarmed cost: ONE static load + branch
 * per charge site.                                                          */
static void (*g_sf538_charge_obs_x)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_x(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_sf538_charge_obs_x = obs;
    blk_obs_refresh();
}

/* [attractSyncAM541] INDEPENDENT Y-SLOT (header law comment, FH/FK/FO/FP/FQ/
 * FR/FS/GB/GC/MC/RB/LO/OY/DR/VE/VG/ZJ/MG/RH/SZ/CC/SF precedent chain):
 * read-only presentation-thread body-head spin-locus census.  The AM541 lane uses
 * it to answer "which body-head does the VI-woken presentation thread (tcb
 * 0x800AF2E8) re-enter each field when it submits zero work" — the observer
 * itself lives in src/app/main.c and filters on the running-thread getter.
 * NULL by default; unarmed cost: ONE static load + branch per charge site;
 * never raises; never writes guest-visible state.                          */
static void (*g_am541_charge_obs_y)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_y(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_am541_charge_obs_y = obs;
    blk_obs_refresh();
}

/* [taskTeardownTT544] INDEPENDENT Z-SLOT (header law comment): read-only
 * osDestroyThread decision-tree anatomy census + internal-walk spin counters.
 * Never raises, never writes guest state. Unarmed cost: ONE static load +
 * branch per charge site.                                                   */
static void (*g_tt544_charge_obs_z)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_z(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_tt544_charge_obs_z = obs;
    blk_obs_refresh();
}

/* [aiVoicePumpAV545] INDEPENDENT AA-SLOT (header law comment): read-only
 * MusyX voice-completion pump anatomy census — poller-pair/mixer/daemon/
 * aiSetNextBuffer keys + OSMesgQueue send/receive per-queue watch. Never
 * raises, never writes guest state. Unarmed cost: ONE static load + branch
 * per charge site.                                                           */
static void (*g_av545_charge_obs_aa)(uint32_t guest_pc, uint32_t n_insns);
static int g_blk_obs_aa_armed;
void ijim_exec_set_charge_n_observer_aa(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns)) {
    g_av545_charge_obs_aa = obs;
    g_blk_obs_aa_armed = (obs != NULL);
    blk_obs_refresh();
}

/* [driveSlotZeroAuditDS554] INDEPENDENT AB-SLOT (header law comment, FH/FK/
 * FO/FP/FQ/FR/FS/GB/GC/MC/RB/LO/OY/DR/AV precedent chain): read-only
 * heap/slot/caller provenance tap for the garbage drive-DMA root-cause.
 * Never raises, never writes state. Unarmed cost: ONE static load + branch. */
static void (*g_ds554_charge_obs_ab)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_ab(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns)) {
    g_ds554_charge_obs_ab = obs;
    blk_obs_refresh();
}

/* [driveSlotTableDR475] INDEPENDENT P-SLOT (header law comment, FH/FK/FO/FP/
 * FQ/FR/FS/GB/GC/MC/RB/LO/OY precedent chain): read-only drive/mount DMA
 * issuance-and-completion census — the ROM-side drive slot table
 * (0x40054DF0..0x40055100), the eight-slot request/staging arrays, the two
 * per-slot OSMesgQueues (reply ring + completion ring), the libultra
 * osRecvMesg/osSendMesg/osJamMesg park-and-release seam and the
 * __osPiRawStartDma GO site. Never raises, never writes state.
 * Unarmed cost: ONE static load + branch.                                  */
static void (*g_dr475_charge_obs_p)(uint32_t guest_pc, uint32_t n_insns);
void ijim_exec_set_charge_n_observer_p(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns)) {
    g_dr475_charge_obs_p = obs;
    blk_obs_refresh();
}

/* ==== [guestProgressGPI896] CUMULATIVE GUEST-INSTRUCTION CENSUS ============
 * Lane ieEdgeAttributionIEW896. A read-only running total of guest
 * instructions billed at the corpus charge site, so that the S2a / S2b
 * species pair becomes separable.
 *
 * WHY THIS EXISTS. The DW393 anchor census counts anchor-probe visits, and
 * the anchor tap (ijim_app_anchor_take_probe, reached at the charge site
 * below) fires at REGION-HEAD granularity -- the same granularity as
 * [fre] ENTER. A body spinning in an inner loop that never re-enters a
 * region head therefore produces ZERO anchor hits whether or not it is
 * executing. "anchors frozen" cannot distinguish:
 *     S2a  the body is not executing at all (host-parked / never dispatched)
 *     S2b  the body IS executing, below region-head granularity
 * This census is the missing quantity: it counts instructions, not entries.
 *
 * SENTINEL: IJIM_DBG_GPI896 -- deliberately its OWN name.
 *   NOT IJIM_DBG_SR      : proven non-neutral (hashed-stdout INT-CENSUS rows
 *                         + a suppressed fast exit; xnorm moves to 91c58821...).
 *   NOT IJIM_DBG_DWDW393 : that sentinel COUPLES INTO THE LIVE ADMISSION
 *                         PREDICATE via set_anchor_active(... || dw393_on()) at
 *                         five sites (main.c:24720/24901/24998/25099/34399).
 *                         Reusing it would entangle a passive counter with a
 *                         behaviour-changing arm.
 *   NOT IJIM_DBG_IEEDGE  : different instrument, different question.
 *
 * PLACEMENT LAW (load-bearing). Accumulation sits BEFORE the
 * `if (__builtin_expect(g_blk_any_obs != 0, 0))` observer block. Inside
 * that block the total would accrue only while some UNRELATED observer
 * happened to be armed, making the census a function of other lanes' arming
 * state instead of of guest execution. Unarmed cost: one cached static load
 * + branch, the same discipline as ijim_evrt_active below.
 *
 * READ-ONLY CONTRACT. Touches no guest RAM, no CP0 register, no clock, no
 * queue, no device. Two process-local uint64 counters. No new behavioural
 * knob: nothing in the engine branches on these values. Era/carrier pins and
 * the emission surface are otherwise untouched.
 */
static uint64_t g_gpi896_insns;
static uint64_t g_gpi896_blocks;
static int      g_gpi896_on = -1;

static int gpi896_armed(void) {
    if (g_gpi896_on < 0) g_gpi896_on = getenv("IJIM_DBG_GPI896") ? 1 : 0;
    return g_gpi896_on == 1;
}

/* Corpus charge site (see EMISSION SURFACE above): bill N retired instructions and
 * service at the bounded quantum. Hot path is add+shift+compare until Q accrues. */
void ijim_cpu_block_charge(uint32_t n_insns, uint32_t guest_pc) {
    /* [guestProgressGPI896] cumulative census. First statement so no later
     * early-return can starve it; see the placement law above. */
    if (__builtin_expect(gpi896_armed(), 0)) {
        g_gpi896_insns += (uint64_t)n_insns;
        g_gpi896_blocks++;
    }
#ifdef IJIM_RL352_M1
    /* [randomSeamRL352 M1] retirement census feeding the VR4300 decrement
     * Random model (charged total == retired MIPS instructions per the O-b
     * charge law above). Region-entry granularity; declared phase skew. */
    ijim_exec_cp0_rl352_note_insns(n_insns);
#endif
    if (g_blk_pending_cycles != UINT64_MAX) {
        g_blk_pending_cycles += n_insns;
        if (g_blk_pending_cycles < n_insns) g_blk_pending_cycles = UINT64_MAX;  /* saturate */
    }
    blkchg_settle(guest_pc, 0);
    /* [evRT P-1] route-3 body-head census: corpus-wide chokepoint — every
     * emitted body-entry block bills HERE regardless of arrival path (static-
     * jal host recursion included), so this is the corrected instrument for
     * entry-watch-class absence verdicts. READ-only; inactive = one load+cmp. */
    if (ijim_evrt_active) ijim_evrt_note_block(guest_pc);
    /* ---- [fetchPagingBK250 F1] fetch-class residency check ----------------
     * Placement law: AFTER settle, i.e. the calling region's retirement has
     * been billed before the fetch-miss exception time nests on top (hardware
     * order: jump executes -> target fetch faults -> handler retires -> target
     * retires). Quantization declared: charge(n_target, pc_target) itself sits
     * at the target prologue and bills the cold page's own region n cycles
     * early relative to a strict pre-retire raise — bounded by the anchor's
     * static region size (<= a few hundred cycles per COLD page-entry only;
     * resident pages never re-enter the slow path). Unarmed cost: ONE static
     * load + branch (same discipline as ijim_evrt_active directly above). */
    if (g_ijim_fetch_refill_hook) fetch_residency_check(guest_pc);
    if (__builtin_expect(g_blk_any_obs != 0, 0)) {
    /* [clCL275] read-only window tracer / pair-census feed (never raises;
     * runs strictly AFTER settle so no clock/order coupling exists). */
    if (g_cl_blk_observer) g_cl_blk_observer(guest_pc);
    /* [fhFH299] read-only charge-(N,PC) companion (header law): sees the
     * n_insns argument the blk observer drops, which decodes WHICH compiled
     * body executed this region entry. Never raises. */
    if (g_fh_charge_obs) g_fh_charge_obs(guest_pc, n_insns);
    /* [fkFK302] independent C-slot census tap (NULL when unarmed). */
    if (g_fk_charge_obs_c) g_fk_charge_obs_c(guest_pc, n_insns);
    /* [foFO306] independent D-slot anchor tap (NULL when unarmed). */
    if (g_fo_charge_obs_d) g_fo_charge_obs_d(guest_pc, n_insns);
    /* [fpFP307] independent E-slot extent-census tap (NULL when unarmed):
     * windowed anchor-hit census over the frontend-chapter entry chain. */
    if (g_fp_charge_obs_e) g_fp_charge_obs_e(guest_pc, n_insns);
    /* [fqFQ308] independent G-slot per-thread band tap (NULL when unarmed):
     * engine-bootstrap itinerary witness for {AF2E8, loop_37-window, loop_11}. */
    if (g_fq_charge_obs_g) g_fq_charge_obs_g(guest_pc, n_insns);
    /* [frFR309] independent H-slot vanished-thread pin tap (NULL when
     * unarmed): D3A0 start-handoff anatomy + runq-membership adjudication.   */
    if (g_fr_charge_obs_h) g_fr_charge_obs_h(guest_pc, n_insns);
    /* [fsFS310] independent I-slot level-load-driver census tap (NULL when
     * unarmed): priced FR310 route/head/handler-jalr/task-ladder witness.   */
    if (g_fs_charge_obs_i) g_fs_charge_obs_i(guest_pc, n_insns);
    /* [gbGB319] independent J-slot lap-1 PC-window trace tap (NULL when
     * unarmed): authorized fix-prerequisite AF2E8 stream + gate counters.    */
    if (g_gb_charge_obs_j) g_gb_charge_obs_j(guest_pc, n_insns);
    /* [gcGC320] independent K-slot E10 wake-handoff tap (NULL when unarmed):
     * libultra entry taps + island-base capture + charged-pc provenance.      */
    if (g_gc_charge_obs_k) g_gc_charge_obs_k(guest_pc, n_insns);
    /* [mcMC382] independent L-slot audio-census tap (NULL when unarmed). */
    if (g_mc_charge_obs_l) g_mc_charge_obs_l(guest_pc, n_insns);
    /* [rbRB392] independent M-slot preempt-epilogue chain tap (NULL when
     * unarmed): how far each nested delivery reaches down the ROM's
     * compare->dispatch->island->ERET path. */
    if (g_rb_charge_obs_m) g_rb_charge_obs_m(guest_pc, n_insns);
    /* [loLO452] independent N-slot finisher-caller cadence tap (NULL when
     * unarmed): frame_post_seal_gc/seal/overlay-caller/park/reentry census. */
    if (g_lo_charge_obs_n) g_lo_charge_obs_n(guest_pc, n_insns);
    /* [lateWindowOY463] independent O-slot frontend-handoff tap (NULL when
     * unarmed): post-mempak-episode boot-presentation driver census. */
    if (g_oy_charge_obs_o) g_oy_charge_obs_o(guest_pc, n_insns);
    /* [driveSlotTableDR475] independent P-slot drive/mount DMA seam tap
     * (NULL when unarmed): slot-table + issue/completion/park census. */
    if (g_dr475_charge_obs_p) g_dr475_charge_obs_p(guest_pc, n_insns);
    /* [gfxFeedStarveVE496] independent Q-slot FEED gate-chain tap (NULL
     * when unarmed): dl_frame_seal / frame_post_seal_gc /
     * vi_slot_claim_dispatch / viMgrMain anchor census. */
    if (g_ve496_charge_obs_q) g_ve496_charge_obs_q(guest_pc, n_insns);
    /* [feedGateHeadsVG501] independent R-slot head-cell heartbeat tap (NULL
     * when unarmed): drives the DL parity-head lifeline witness so the
     * ABSENCE of head stores is reportable, not just their presence. */
    if (g_vg501_charge_obs_r) g_vg501_charge_obs_r(guest_pc, n_insns);
    /* [zjZJ504] independent S-slot seal-driver re-entry contract tap
     * (NULL when unarmed). */
    if (g_zj504_charge_obs_s) g_zj504_charge_obs_s(guest_pc, n_insns);
    /* ---- [mgStarvedRecordOriginMG507] INDEPENDENT T-SLOT anchor census ----
     * Matrix-consumer chain body heads (header law). Read-only. */
    if (g_mg507_charge_obs_t) g_mg507_charge_obs_t(guest_pc, n_insns);
    /* ---- [degenerateComposeOriginRH511] INDEPENDENT U-SLOT anchor census --
     * Compose-operand provenance chain (header law). Read-only. */
    if (g_rh511_charge_obs_u) g_rh511_charge_obs_u(guest_pc, n_insns);
    /* [scaleZeroOriginSZ521] V-slot charge-anchor census dispatch. */
    if (g_sz521_charge_obs_v) g_sz521_charge_obs_v(guest_pc, n_insns);
    /* [canvasReturnCC536] W-slot charge-anchor census dispatch (header law). */
    if (g_cc536_charge_obs_w) g_cc536_charge_obs_w(guest_pc, n_insns);
    /* [skipFlagMarchSF538] X-slot gate-conjunction ladder dispatch
     * (header law). */
    if (g_sf538_charge_obs_x) g_sf538_charge_obs_x(guest_pc, n_insns);
    /* [attractSyncAM541] Y-slot presentation-thread spin-locus census dispatch
     * (header law). */
    if (g_am541_charge_obs_y) g_am541_charge_obs_y(guest_pc, n_insns);
    /* [taskTeardownTT544] Z-slot osDestroyThread decision-tree anatomy tap
     * (header law). */
    if (g_tt544_charge_obs_z) g_tt544_charge_obs_z(guest_pc, n_insns);
    /* [aiVoicePumpAV545] AA-slot audio voice-completion pump census tap
     * (header law). */
    if (g_av545_charge_obs_aa) g_av545_charge_obs_aa(guest_pc, n_insns);
    /* [driveSlotZeroAuditDS554] independent AB-slot heap/slot/caller tap
     * (NULL when unarmed): garbage drive-DMA provenance one-shot + rings. */
    if (g_ds554_charge_obs_ab) g_ds554_charge_obs_ab(guest_pc, n_insns);
    /* [instRecProducerIP556] independent BB-slot inst_rec record-author read
     * site tap (NULL when unarmed): record/descriptor/dev/size one-shot dump. */
    if (g_ip556_charge_obs_bb) g_ip556_charge_obs_bb(guest_pc, n_insns);
    /* [driveSlotReleaseArgWitnessDSRA748] independent AC-slot drive mount/
     * release argument-witness tap (NULL when unarmed): $a0/$ra/tcb/count
     * entry rows for load/release/dispatcher/handle-allocator heads. */
    if (g_dsra748_charge_obs_ac) g_dsra748_charge_obs_ac(guest_pc, n_insns);
    /* [titleMenuPadPumpCureTMP811] independent AD-slot mq/wake/pad-pump
     * per-event witness tap (NULL when unarmed). */
    if (g_tmp811_charge_obs_ad) g_tmp811_charge_obs_ad(guest_pc, n_insns);
    /* [titleDispatchPumpCureTDP818] AE-slot streamer-loop range census. */
    if (g_tdp818_charge_obs_ae) g_tdp818_charge_obs_ae(guest_pc, n_insns);
    /* [taskHostDispatchCureTHD819] AF-slot PTAM pump-lap segment census. */
    if (g_thd819_charge_obs_af) g_thd819_charge_obs_af(guest_pc, n_insns);
    /* [allocWitnessAW AW1] AG-slot allocator/inflate destination witness. */
    if (g_awit_charge_obs_ag) g_awit_charge_obs_ag(guest_pc, n_insns);
    }
    /* ---- [cr517] returnTailFixCR517 ACTIVE-CALLER LEDGER tap --------------
     * Body-HEAD entries (registry-hitting charge pcs) push {pc, machine $ra,
     * driver-entry flag, body frame base} into the trampoline's active-caller
     * ledger — the ONLY corpus chokepoint seeing every body entry (charge is
     * the emitted first statement at every region head). Laws + guard set in
     * src/exec_core/ijim_exec_tramp.c. Inactive cost for NON-head anchors: one
     * O(1) bitset test; head entries additionally do a bounded array push. */
    if (ijim_exec_funcs_has_name_fast(guest_pc)) {
        ijim_exec_cr517_note_head(guest_pc, (char *)__builtin_frame_address(1));
    }
    /* ---- [csCS283] ANCHOR TAKE-HOP seam ------------------------------------
     * Fast-guarded on (g_ijim_cp0_pending_ip | g_ijim_blkfast.anchor_active):
     * when pending_ip==0 && g_cs_served==0 && !g_dw393_on, the probe is a pure
     * no-op (verified in src/app/main.c:21509-21545). */
    if (ijim_app_anchor_take_probe &&
        (g_ijim_cp0_pending_ip | g_ijim_blkfast.anchor_active) != 0u)
        ijim_app_anchor_take_probe(guest_pc);
}

/* [guestProgressGPI896] read-only getters. Exported for the attest row in
 * src/app/main.c and for the registered monotonicity law suite. Nothing in
 * the engine consumes these; they exist only to be printed and tested. */
uint64_t ijim_exec_gpi896_insn_total(void) { return g_gpi896_insns; }
uint64_t ijim_exec_gpi896_block_total(void) { return g_gpi896_blocks; }
int      ijim_exec_gpi896_armed(void) { return gpi896_armed(); }

/* Named refusal carrying the EXECUTOR's own name (never a devwin label the
 * executor did not say). Same declared divergence as devwin_raise: no CP0
 * address exception recorded. */
static void rspexec_raise(int is_store, int rrc, uint32_t addr32) {
    const char *nm = ijim_rspexec_rc_name ? ijim_rspexec_rc_name(rrc)
                                          : "RSPEXEC-DENY(unnamed)";
    ijim_exec_raise(IJIM_EXEC_RAISE_MEM_TRANSLATE,
                    "MEM DEVICE-WINDOW %s refused by armed rsp_exec: %s"
                    " width=32@addr32=0x%08x (facade named refusal; last_refusal"
                    " context in app SUMMARY)",
                    is_store ? "store" : "load", nm, addr32);
}

/* Named device refusal. Declared divergence from slot_raise: NO CP0 address
 * exception is recorded. The cited references answer device-window faults by
 * freezing the bus (ares memory/bus.hpp freezeUnmapped) or by REFUSING an
 * un-possessed dispatch (pif/hle.cpp), not by raising a CPU address error;
 * recording BadVaddr/Cause codes here would fabricate architectural state
 * the citations do not support (EPC has no seam anyway, gap G1). The devwin
 * refusal code travels by NAME in the raise message (mirrors the walk glue's
 * "[dw-frontier] REFUSE <name>" law; the raise kind is the memory kind
 * because ijim_exec_raise_kind_t lives outside this lane's write scope). */
/* ---- [resumeDenyWallRDW944 RDW] _DBG REFUSE-CONTEXT WITNESS --------------
 * (_DBG sentinel class: env IJIM_DBG_RDW944=1; STDERR rows ONLY, stdout XNORM
 * stream byte-inert; unarmed cost = one cached flag test.) Mission: name the
 * CONSUMER of the pad-world DENY-WINDOW-UNMODELED load @0x3C1A800C by quoting,
 * AT the instant of refusal, the innermost active ROM function head (cr517
 * ledger), machine $ra/$sp and the FULL GPR/FPR file, so "which register
 * carried the pointer value 0x3C1A8000" is MEASURED rather than inferred.
 * Observation only: writes nothing, mutates no counter, raises unchanged.   */
#define RDW_ROW_CAP 8u
static unsigned g_rdw_rows;
static void rdw_refuse_witness(int is_store, uint32_t addr32, unsigned width)
{
    static int s_on = -1;
    if (s_on < 0) s_on = getenv("IJIM_DBG_RDW944") ? 1 : 0;
    if (!s_on || g_rdw_rows >= RDW_ROW_CAP) return;
    g_rdw_rows++;
    const recomp_context *m = ijim_exec_cr517_cur_m();
    fprintf(stderr, "[rdw944R] REFUSE %s w=%u addr32=0x%08x head_pc=0x%08X",
            is_store ? "store" : "load", width, addr32,
            (unsigned)ijim_exec_cr517_ledger_top_pc());
    if (!m) { fprintf(stderr, " NOCTX\n"); return; }
    fprintf(stderr, " ra=0x%08X sp=0x%08X\n[rdw944R] gpr:",
            (uint32_t)m->r31, (uint32_t)m->r29);
    for (int i = 0; i < 32; i++)
        fprintf(stderr, "%s%d=0x%08X", i ? "," : "", i,
                (uint32_t)((const gpr *)m)[i]);
    fputc('\n', stderr);
    const fpr *fp = &m->f0;
    fprintf(stderr, "[rdw944R] fpr:");
    for (int i = 0; i < 32; i++)
        fprintf(stderr, "%sf%d=0x%08X", i ? "," : "", i, fp[i].u32l);
    fputc('\n', stderr);
}

static void devwin_raise(int is_store, ijim_devwin_rc_t drc,
                         uint32_t addr32, unsigned width) {
    rdw_refuse_witness(is_store, addr32, width); /* [rdw944R] observe then raise */
    const char *nm = ijim_devwin_rc_name
                       ? ijim_devwin_rc_name(drc)
                       : "DEVWIN-DENY(unnamed)";
    ijim_exec_raise(IJIM_EXEC_RAISE_MEM_TRANSLATE,
                    "MEM DEVICE-WINDOW %s refused: %s width=%u"
                    "@addr32=0x%08x (DEV-HOOK-SEAM named refusal; no value"
                    " fabricated, no second translation path)",
                    is_store ? "store" : "load", nm, width, addr32);
}

typedef enum { EC_W32 = 0, EC_W16 = 1, EC_W8 = 2, EC_WIDTH_COUNT = 3 } ec_width_t;

/* CART-READTHROUGH load seam (see weak-binding law comment above).
 * [readthroughWindowBV261] ARCHIVE-WINDOW SKIP LAW (owner point-4 direct-ship,
 * docs/memberFourDiffBT260_impl_2026-11-24.md §4/§7): silicon has NO cart
 * read-through answer for an unmapped demand-paged VA — an access to the rs3d
 * page-archive span raises DATA TLB MISS first (ares n64/cpu/tlb.cpp:36-41
 * tlbLoadMiss when nothing matches; cited again in eretRefetchBR258 §1) and a
 * bus response exists ONLY after the ROM pager installs its row and its own PI
 * DMA fills it. Our seam answering from the ROM file inside that window was
 * the earliest-divergence root cause {lwc1 f0,0x4F48(at) @0x41004ED0, VA
 * 0x410B4F48}: the refusal never happened, so neither the [ovlf-2] refill hook
 * nor BR's shipped eret258_data_second_stage below ever saw the access.
 * Skipping HERE (the ONE consumer wrapper of BOTH load-refusal sites —
 * slot_fill OVLF_RETRY_FILL and the ld32 twin — per the BO §5 fold-family
 * note "two call sites share one predicate") makes refused loads inside the
 * already-declared window class IJIM_RS3D_FETCH_WIN_LO/HI flow into THAT
 * SHIPPED machinery unchanged: zero new mechanism, zero authored data.
 * OUT-of-window refusals keep their status-quo readthrough byte-exact
 * (measured family today EXACTLY 3 passthrough reads, all in-window demand
 * loads, depth-invariant incl 48M per BT §3). Stores untouched by
 * construction: st32/slot stores never consult this seam (weak-binding law
 * above, stores-only-absent). */
static int seam_cart_load(uint32_t addr32, ec_width_t w, uint32_t *out)
{
    if (!ijim_pi_rom_passthrough) return -1;
    const uint32_t canon = ijim_ptr_normalize(addr32);
    const uint32_t off = canon & 0x1FFFFFFFu;      /* same canonical low-28   */
    if (off >= IJIM_RS3D_FETCH_WIN_LO && off < IJIM_RS3D_FETCH_WIN_HI)
        return -1;      /* demand-paged archive span: hardware faults FIRST    */
    unsigned bits = (w == EC_W32) ? 32u : (w == EC_W16 ? 16u : 8u);
    return ijim_pi_rom_passthrough(addr32, bits, out);
}

/* [perfCurrencyKitKKF333 D3-2] Slot routing class. `is_dev` and `is_cart_ro`
 * were mutually exclusive (a slot addresses a DEVICE window, a CART read-through,
 * or plain RAM — never two at once), so the two int fields collapse into ONE kind
 * tag: one store per fill instead of two, and the commit-path branches read one
 * field. Values are chosen so the reset memset(0) yields SLOT_NORMAL, matching
 * the old both-zero init exactly. */
enum { SLOT_NORMAL = 0, SLOT_DEV = 1, SLOT_CART_RO = 2 };
typedef struct {
    int      live;        /* slot holds a loaded word                          */
    uint32_t addr32;      /* 32-bit guest address currently materialized       */
    uint32_t value;       /* current slot content (call sites may have stored) */
    uint32_t loaded;      /* value as last loaded (store detection)            */
    int      kind;        /* SLOT_NORMAL / SLOT_DEV / SLOT_CART_RO (see above)  */
} ec_slot_t;

static ec_slot_t  g_slots[EC_WIDTH_COUNT];
static uint64_t   g_loads, g_stores, g_flushes, g_direct32;
static uint64_t   g_dev_dispatch; /* accesses routed through the seam dispatch */

/* ---- OPTIONAL RAM STORE WATCH (lane fullRomExecS1) -----------------------
 * A caller may observe every committed 32-bit GUEST-RAM store (address exactly
 * as the guest presented it, alias view included). Default NULL: no callback,
 * no behaviour change for any pre-existing binary or suite. The FULL-ROM game
 * executable uses it to notice the instant the ROM's OWN scheduler republishes
 * __osRunningThread (measured instruction `sw $v0, 0x7A00($at)` inside
 * os_dispatch_next_thread @0x4003CE54), which on hardware ends the current
 * thread's execution by transferring control to another saved context — in this
 * cooperative host model that means unwinding out of the body being run so the
 * step driver can re-enter at the new thread's own context.pc. Observation
 * ONLY: nothing here alters memory. Device-window stores are NOT reported (the
 * device bridges already see those accesses through the devwin witness).
 */
typedef void (*ijim_exec_store_watch_fn)(uint32_t addr32, uint32_t value);
static ijim_exec_store_watch_fn g_store_watch;
void ijim_exec_set_store_watch(ijim_exec_store_watch_fn fn) { g_store_watch = fn; ijim_exec_fastmem_refresh(); }
/* [clCL275] see slot_commit witness law above: H16/B8 commits ONLY. */
static void (*g_subword_store_watch)(uint32_t addr32, uint32_t value,
                                     unsigned width_bits);
void ijim_exec_set_subword_store_watch(
    void (*fn)(uint32_t addr32, uint32_t value, unsigned width_bits)) {
    g_subword_store_watch = fn;
    ijim_exec_fastmem_refresh();
}
static uint64_t g_watch_reports;
uint64_t ijim_exec_mem_watch_reports(void) { return g_watch_reports; }

/* ---- OPTIONAL RAM LOAD WATCH (lane heapSeedWriterS7) ----------------------
 * Symmetric counterpart of the store watch above: a caller may observe every
 * committed 32-bit-class GUEST-RAM LOAD fill (address exactly as the guest
 * presented it, alias view included). Default NULL: no callback, no behaviour
 * change for any pre-existing binary or suite. The composition root uses it to
 * witness consumption of the boot-stage memory-size word at PA 0x318 without
 * touching generated bodies (gap G1 denies a per-PC seam; this is the only
 * production chokepoint that sees data addresses). Observation ONLY: nothing
 * here alters memory, counters, or ordering. Device-window and cart-readthrough
 * loads are NOT reported (devwin already witnesses those), matching the store
 * watch's declared exclusion. */
typedef void (*ijim_exec_load_watch_fn)(uint32_t addr32, uint32_t value);
static ijim_exec_load_watch_fn g_load_watch;
void ijim_exec_set_load_watch(ijim_exec_load_watch_fn fn) { g_load_watch = fn; ijim_exec_fastmem_refresh(); }

/* ---- OPTIONAL ADDRESS-MATERIALIZATION WITNESS (lane tcbLinkPoisonS10) -----
 * Law comment in ijim_exec_mem.h. Fires at every MEM_* lvalue materialization
 * (is_direct_store=0) and every SD direct store (1) with the caller return
 * address INSIDE the emitted body; pairs with the L2 chokepoint write observer
 * installed by the composition root to attribute each committed word to its
 * producing instruction stream. */
typedef void (*ijim_exec_addr_watch_fn)(uint32_t addr32, int width_bits,
                                        int is_direct_store, void *caller_ra);
static ijim_exec_addr_watch_fn g_addr_watch;
void ijim_exec_set_addr_watch(ijim_exec_addr_watch_fn fn) { g_addr_watch = fn; ijim_exec_fastmem_refresh(); }

/* ---- [instrTapQO426] NON-J-SLOT MEMORY-SITE TAP (law in the header) ------
 * Three fire sites, one slot: (1) the W32 proxy-slot fill answer, (2) the
 * direct LD32 answer, (3) the committed direct ST32. The load-fill site is
 * the one carrierPoisonMX420 could not reach: its J-slot co-ride sees the
 * charged region ENTRY only, so a value materialised by the 3rd of five
 * loads inside a region, or by a load in a region whose ENTRY tick fell
 * outside the armed window, left no row at all. Here every answered read
 * carries the HOST RETURN ADDRESS of the emitted `ctx->rN = MEM_W(...)`
 * call, which addr2line resolves to the generator's own
 * `// 0xXXXXXXXX: mnemonic` receipt line — exact guest-instruction identity,
 * immune to the host-recursion jal nesting that corrupts any in-region
 * ordinal. Read-only; NULL default; unarmed cost ONE static load + branch. */
typedef void (*ijim_exec_mem_site_fn)(uint32_t addr32, uint32_t value,
                                      int is_direct_store, void *caller_ra);
static ijim_exec_mem_site_fn g_mem_site_watch;
void ijim_exec_set_mem_site_watch(ijim_exec_mem_site_fn fn) {
    g_mem_site_watch = fn;
    ijim_exec_fastmem_refresh();
}

/* Cause.exceptionCode values per ~/git_repos/ares/ares/n64/cpu/exceptions.cpp
 * :36-41 (tlbLoadMiss=2, tlbStoreMiss=3, addressLoad=4, addressStore=5). */
#define EC_EXC_TLB_LOAD_MISS 2u
#define EC_EXC_TLB_STORE_MISS 3u
#define EC_EXC_ADDRESS_LOAD  4u
#define EC_EXC_ADDRESS_STORE 5u

/* ---- [stackCorruptMqPointerSCMP734 scmp734PC] ALIGN-REFUSE SITE WITNESS ---
 * The alignment refusal (f856 wall: misaligned 32-bit LOAD from the bogus
 * operand 0x40044cea; and the cfdrop f899 wall: lw $t2,0x8($t1) at
 * 0x4004094C with $t1=0x1843311B) carried NO issuing-PC witness: the emitted
 * C model has no guest-PC field (declared gap G1) and the refusal text was
 * operand-only, so feedWallCoverageFWC735 could not attribute the faulting
 * guest instruction at all (its "site PC of record" 0x40036da8 is provably
 * a self-jump and cannot issue a load). This seam follows THIS FILE'S OWN
 * observer law (link-time resolution, no getenv, no runtime mode switch,
 * NULL default costs one load + branch): the composition root may install a
 * witness that is called at EVERY align refusal BEFORE the raise, carrying
 * {is_store, width, addr32, site_ra}. `site_ra` is the HOST return address
 * of the emitted `ctx->rN = MEM_W(...)` call — the same identity channel
 * instrTapQO426 proved nesting-immune: offline, bias-subtract + addr2line
 * resolves it to the generator's own `// 0xXXXXXXXX: mnemonic` receipt line,
 * i.e. the EXACT guest PC of the faulting access. Observes only: never
 * changes the refusal, its text, its rc, or the CP0 bookkeeping.
 * (Typedef ijim_exec_align_site_fn is declared in ijim_exec_mem.h.) */
static ijim_exec_align_site_fn g_align_site_watch;
void ijim_exec_set_align_site_watch(ijim_exec_align_site_fn fn) {
    g_align_site_watch = fn;
}

static void slot_raise(int is_store, uint32_t addr32, uint64_t sum) {
    /* Record the partial architectural exception BEFORE refusing (BadVaddr,
     * Context[22:4], Cause code per ares memory.cpp:230-234; EPC cannot be
     * recorded — the emitted C model has no guest-PC field, gap G1). */
    ijim_exec_cp0_record_address_exception(
        addr32, is_store ? EC_EXC_TLB_STORE_MISS : EC_EXC_TLB_LOAD_MISS);
    ijim_exec_raise(IJIM_EXEC_RAISE_MEM_TRANSLATE,
                    "MEM translation refused: %s sum=0x%016llx addr32=0x%08x "
                    "(TLB-miss-class refusal; measured traffic had zero misses <=f1800)",
                    is_store ? "store" : "load",
                    (unsigned long long)sum, addr32);
}

/* [ovlf-2] TLB-REFILL SERVICE HOOK (overlayFeedO207). Hardware answers an
 * unmapped access with a SYNCHRONOUS TLB-refill exception delivered into the
 * ROM's own islands (vectors 0x80/0x100; this cart's game island programs a
 * real cart DMA and commits via tlbwi — retail trace trigger pc 0x80000CB0,
 * 62 events f2-f553). Until now this file answered such accesses ONLY with
 * the named terminal refusal above. The composition root may register a
 * service that RUNS the vector trampoline body synchronously and returns 0
 * iff the faulting VA became translateable afterwards; callers then RETRY
 * the access exactly once-per-recovery. Default NULL keeps EVERY existing
 * path byte-identical (no-knob law: registration itself is organic default
 * hardware semantics, not a diagnostic arm). */
int (*g_ijim_tlb_refill_hook)(int is_store, uint32_t vaddr) = NULL;
void ijim_exec_mem_set_tlb_refill_hook(int (*hook)(int, uint32_t)) {
    g_ijim_tlb_refill_hook = hook;
}


/* [scmp734PC] `site_ra` = HOST return address of the emitted guest access
 * (captured in the ref/ld/st public wrappers, i.e. of the generator's MEM_W
 * call site); NULL only if a caller cannot supply it. Witness fires BEFORE
 * the raise so the row survives the longjmp; the refusal text itself is
 * UNCHANGED (the amendment's PC rides the observer row, keeping every
 * stdout-domain pin, census parser and rc exactly as before). */
static void align_raise(int is_store, uint32_t addr32, unsigned width,
                        void *site_ra) {
    if (g_align_site_watch)
        g_align_site_watch(is_store, addr32, width, site_ra);
    ijim_exec_cp0_record_address_exception(
        addr32, is_store ? EC_EXC_ADDRESS_STORE : EC_EXC_ADDRESS_LOAD);
    ijim_exec_raise(IJIM_EXEC_RAISE_MEM_ALIGN,
                    "MEM %u-bit %s at misaligned addr32=0x%08x",
                    width, is_store ? "store" : "load", addr32);
}

void ijim_exec_mem_reset(void) {
    memset(g_slots, 0, sizeof(g_slots));
    g_loads = g_stores = g_flushes = g_direct32 = 0;
    g_dev_dispatch = 0;
    g_blk_pending_cycles = 0;             /* [cpuBLKCHG] per-power-on accounting */
    g_blk_events = g_blk_ticks_total = 0;
    g_ijim_blkfast.settle_limit_cycles = 2ull * IJIM_BLKCHG_QUANTUM_TICKS;
    ijim_exec_fastmem_tlb_invalidate();
    ijim_exec_fastmem_refresh();
}

/* Commit one slot if live: write back through the chokepoint. Store counting
 * uses load-value comparison (a same-value re-store is indistinguishable from
 * a load — declared in the header, not counted as a store). */
static void slot_commit(ec_slot_t *s) {
    if (!s->live) return;
    if (s->kind == SLOT_DEV) {
        /* DEVWIN-STORE-COMMIT-LAW (docs/v2DevWindowW2_impl_2026-11-20.md §6):
         * a DEVICE register is write-SENSIBLE (a PIF-window word store
         * dispatches intA+mainHLE, ares pif/io.cpp:26-28), so a load that was
         * never stored-to must NOT auto-store: only a MODIFIED slot is written
         * back. Same-value stores are indistinguishable from loads — this
         * file's own declared law — so nothing observable is lost. Device
         * slots are word-width by construction (sub-word device loads refuse
         * DENY-WIDTH at fill, see slot_fill). */
        if (s->value != s->loaded) {
            if (ijim_devwin_write32 == NULL) {
                s->live = 0;   /* [ers] retire-before-raise: see below */
                ijim_exec_raise(IJIM_EXEC_RAISE_MEM_TRANSLATE,
                                "MEM device write-back with unlinked model"
                                " addr32=0x%08x", s->addr32);
            }
            g_dev_dispatch++;
            /* eretResumeSeamS11 [ers] POISON-SLOT RETIRE-BEFORE-RAISE LAW:
             * a DENIED device effect (drc != OK) has NO modeled outcome and
             * its named refusal has been reported at origin. If the live bit
             * survived the refusal, EVERY later flush (including the reads of
             * the unwind forensic helpers themselves) would re-commit -> re-
             * refuse -> re-enter app_raise_unwind -> ... measured host-stack
             * overflow SIGSEGV rc=139 under gdb (slot_commit/app_raise_unwind
             * alternating frames). Retiring the slot first makes the denial
             * single-shot: effect refused, name printed, tree abandoned —
             * never retried behind the model's back. */
            s->live = 0;
            uint32_t v__ = s->value;
            blkchg_settle(s->addr32, 1);     /* [cpuBLKCHG] deferred device store: drain first */
            if (seam_rspexec_takeover(s->addr32)) {   /* [cp26] see law above */
                int rrc = ijim_rspexec_window_write32(s->addr32, v__, 1);
                if (rrc != 0) rspexec_raise(1, rrc, s->addr32);
            } else {
            ijim_devwin_rc_t drc =
                ijim_devwin_write32(s->addr32, v__);
            if (drc != IJIM_DEVWIN_OK)
                devwin_raise(1, drc, s->addr32, 32u);
            }
            g_stores++;
        } else {
            s->live = 0;
        }
        return;
    }
    if (s->kind == SLOT_CART_RO) {
        /* CART-READTHROUGH-COMMIT-LAW: a cart-window load has NO host-side
         * lvalue — ROM bytes are read-only. Same modified-slot test as the
         * device law above: an unmodified passthrough slot simply drops; a
         * MODIFIED one means guest code tried to STORE through the cartridge
         * window, which has no modeled write sink -> named refusal (never a
         * silent write into RDRAM at that alias). */
        if (s->value != s->loaded) {
            s->live = 0;   /* [ers] retire-before-raise (poison-slot law above) */
            ijim_exec_raise(IJIM_EXEC_RAISE_MEM_TRANSLATE,
                            "MEM store through cartridge read window refused "
                            "addr32=0x%08x value=0x%08x (no PI cart write sink "
                            "modeled for direct window stores)",
                            s->addr32, s->value);
        } else {
            s->live = 0;
        }
        return;
    }
    /* [perfSlotFillKKD331 D2] CLEAN-SLOT WRITE-BACK ELISION — RAM tier only.
     *
     * THE ASYMMETRY THIS EXPLOITS. A RAM proxy slot reaches this point CLEAN
     * (`s->value == s->loaded`) only by having been filled by a LOAD from
     * exactly `s->addr32` (slot_fill: `s->value = s->loaded = v` straight
     * off `ijim_mem_readNN`) and then NOT stored-through. Writing that same
     * value back to that same address is therefore a TAUTOLOGICAL store: it
     * cannot change any byte the load did not already read. The old shape paid
     * the full chokepoint round trip anyway — null check, alignment check,
     * TLB/identity translate, XOR swizzle, bounds check, the observer branch
     * and the big-endian store — on EVERY flush, and flush_all() runs at the
     * head of EVERY MEM_* / LD / SD access, so this was one of the hottest
     * no-ops in the boot.
     *
     * WHY ELIDING IS STRICTLY SAFER, NOT MERELY CHEAPER. The unconditional
     * store was not just wasted, it was the ONE way this file could write a
     * STALE word: if anything outside the proxy slots changed RDRAM at
     * `s->addr32` while the slot sat clean — a PI DMA staging through
     * `ijim_mem_write32` (pi.c:203), a direct SD-path store
     * (`ijim_exec_st32`, which bypasses slots entirely), or a write-back
     * from a DIFFERENT width proxy — the clean flush overwrote that newer
     * word with the value this slot loaded. Eliding removes that clobber
     * channel instead of relying on it never being reached.
     *
     * THE RAM-vs-DEVICE SPLIT IS PRESERVED EXACTLY (DEVWIN-STORE-COMMIT-LAW,
     * docs/v2DevWindowW2_impl_2026-11-20.md §6). Device and cart-read-through
     * slots are handled in their own branches ABOVE this point and are NOT
     * reached by this elision: a device read is side-effect-bearing and must
     * re-dispatch on every access, and its write-back stays modified-only.
     * Nothing about the seam, the dispatch counters, the store counting or
     * the `g_flushes` rule ("a pass that found no live slot does not count")
     * moves. `live = 0` still happens on every exit path, so the
     * LIVE-SET-SIZE-<=1 LAW wave A proved (kkCleanFlush328) is untouched.
     *
     * Rung-2 plumbing: no guest byte, no tick, no wake order, no fabricated
     * data — it deletes host work whose only effect was to re-store a value
     * the same slot had just read. */
    if (s->value == s->loaded) { s->live = 0; return; }
    ijim_mem_t *m = ijim_exec_mem();
    int rc;
    switch ((int)(s - g_slots)) {
        case EC_W32: rc = ijim_mem_write32(m, s->addr32, s->value); break;
        case EC_W16: rc = ijim_mem_write16(m, s->addr32, (uint16_t)(s->value & 0xFFFFu)); break;
        default:     rc = ijim_mem_write8(m, s->addr32, (uint8_t)(s->value & 0xFFu)); break;
    }
    if (rc != 0) {
        /* Should be structurally unreachable: every hook that could change the
         * address map flushes slots BEFORE mutating it. Defensive refuse. */
        ijim_exec_raise(IJIM_EXEC_RAISE_MEM_TRANSLATE,
                        "MEM write-back refused addr32=0x%08x (map changed under a live slot)",
                        s->addr32);
    }
    {
        /* dirty by construction: the clean case returned above */
        g_stores++;
        if ((int)(s - g_slots) == EC_W32 && g_store_watch) {
            g_watch_reports++;
            g_store_watch(s->addr32, s->value);   /* OPTIONAL observer (above) */
        }
        /* [clCL275 wakeResumeFixCL275] OPT-IN SUBWORD store witness: the W32
         * watch above is structurally blind to guest SB/SH placements (slot
         * widths are separate; declared sub-word blindness). One additional
         * NULL-defaulted fnptr makes dirty H16/B8 commits visible to _DBG
         * witnesses WITHOUT touching the pre-existing W32 stream any sibling
         * suite hashes. Unarmed cost: one static load + branch per committed
         * subword store. Read-only contract identical to g_store_watch;
         * fires ONLY for H16/B8 slot widths, never for W32. */
        if ((int)(s - g_slots) != EC_W32 && g_subword_store_watch) {
            g_subword_store_watch(
                s->addr32, s->value,
                (unsigned)((int)(s - g_slots) == EC_W16 ? 16 : 8));
        }
        /* [fhFH299] independent B-slot subword witness (header law): same
         * dirty H16/B8 commit point, own fnptr, coexists with any A-holder. */
        if ((int)(s - g_slots) != EC_W32 && g_fh_subword_watch_b) {
            g_fh_subword_watch_b(
                s->addr32, s->value,
                (unsigned)((int)(s - g_slots) == EC_W16 ? 16 : 8));
        }
        /* [gfxFeedStarveVE496] independent Q-slot subword tap (NULL when
         * unarmed): FEED gate-chain cell byte-commit edges. Read-only.       */
        if ((int)(s - g_slots) != EC_W32 && g_ve496_subword_watch_q) {
            g_ve496_subword_watch_q(
                s->addr32, s->value,
                (unsigned)((int)(s - g_slots) == EC_W16 ? 16 : 8));
        }
        /* [feedGateHeadsVG501] R-slot committed-word tap on the W32
         * write-back path (header law): the pre-image is the slot's own
         * `loaded` value, exact by construction.  This path carries NO
         * emitted-call-site host return address (the guest `sw` was folded
         * into a slot mutation), so caller_ra is NULL and the witness
         * labels such rows SLOTWB instead of pretending to instruction-
         * grade attribution.  Range-gated exactly as the direct-st32 fire. */
        if ((int)(s - g_slots) == EC_W32 && g_vg501_word_watch_r &&
            (ijim_ptr_normalize(s->addr32) - g_vg501_wlo) <=
            (g_vg501_whi - g_vg501_wlo)) {
            g_vg501_word_watch_r(s->addr32, s->loaded, s->value, NULL);
        }
        /* [mgStarvedRecordOriginMG507] T-slot committed-word tap on the W32
         * write-back path (R-slot precedent, header law): same SLOTWB
         * discipline — no emitted-call-site host return address exists here,
         * so caller_ra is NULL and the witness labels the row. */
        if ((int)(s - g_slots) == EC_W32 && g_mg507_word_watch_t &&
            (ijim_ptr_normalize(s->addr32) - g_mg507_wlo) <=
            (g_mg507_whi - g_mg507_wlo)) {
            g_mg507_word_watch_t(s->addr32, s->loaded, s->value, NULL);
        }
        /* [instRecProducerIP556] W-slot committed-word tap on the W32
         * write-back path (MG T-slot precedent, header law): same SLOTWB
         * discipline — no emitted-call-site host return address exists here. */
        if ((int)(s - g_slots) == EC_W32 && g_ip556_word_watch_w &&
            (ijim_ptr_normalize(s->addr32) - g_ip556_wlo) <=
            (g_ip556_whi - g_ip556_wlo)) {
            g_ip556_word_watch_w(s->addr32, s->loaded, s->value, NULL);
        }
    }
    s->live = 0;
}

void ijim_exec_mem_flush_all(void) {
    /* [kkCleanFlush328] LIVE-SET-SIZE-<=1 LAW (proved in this file, pinned by
     * the REGISTERED ctest #36 dhs_walk section 4c): the three width-proxy
     * slots can never hold more than ONE live entry at a time.
     *   - `live = 1` is written at exactly ONE site: slot_fill() below, after
     *     it has already run this flush at its own entry;
     *   - slot_commit() above clears `live = 0` unconditionally on every exit
     *     path (including the retire-before-raise paths);
     *   - ijim_exec_mem_reset() memsets the whole array dead.
     * So a flush pass sees either zero or one live slot. The previous
     * selection sort over {W32,W16,W8} by use_seq could only ever permute a
     * set with a single member: it decided nothing, and at -O0 it cost about
     * three quarters of this function's EXECUTED host instructions. gprofng
     * HW-counter profile of the era#25 boot (leg kk_b2_prof) put
     * ijim_exec_mem_flush_all at 20.4 % of ALL instructions executed
     * (7.81 G of 38.36 G), called from every MEM_* / LD / SD access.
     *
     * Committing in natural width order (EC_W32=0, EC_W16=1, EC_W8=2 -- the
     * same order the old `order[]` initializer started in) is therefore
     * indistinguishable from the sorted order for every reachable state.
     * Dead slots are skipped instead of being call-and-returned-through;
     * slot_commit() had no other effect for them. The store stream, the
     * DEV-HOOK-SEAM routing, the store counting and the g_flushes rule
     * ("a pass that found no live slot does not count") are all unchanged.
     *
     * This is a Rung-2 plumbing cure: no guest byte, no tick, no wake order
     * moves -- it removes host work that had no observable consequence. */
    int any = 0;
    if (g_slots[EC_W32].live) { any = 1; slot_commit(&g_slots[EC_W32]); }
    if (g_slots[EC_W16].live) { any = 1; slot_commit(&g_slots[EC_W16]); }
    if (g_slots[EC_W8].live)  { any = 1; slot_commit(&g_slots[EC_W8]);  }
    if (any) {
        g_flushes++;
        /* All three width-proxy slots are now cleared (live == 0): restore
         * fastmem pointer in O(1) from the cached watch/enable state instead
         * of rescanning all 12 observer pointers on every slot flush. */
        g_ijim_fastmem.rdram          = g_fastmem_eligible_base;
        g_ijim_fastmem.store_watch_pa = g_fastmem_eligible_watch_pa;
    }
}

/* Common path: flush, then (re)load `width` bytes at addr32 into its slot and
 * return the slot value storage. `ra` is the CALLER's return address captured
 * in the public wrappers below (tcbLinkPoisonS10 witness identity channel). */
static uint32_t *slot_fill(ec_width_t w, gpr sum, int is_signed_unused, void *ra) {
    (void)is_signed_unused;
    /* [perfCurrencyKitKKF333 D3-3] Call-boundary fold. A flush pass that finds
     * no live slot is inert — it neither commits nor counts (g_flushes only moves
     * on a live pass) — so guarding the call with the live-set test is
     * byte-identical to the bare call while skipping the call/return/prologue on
     * the common post-D2 path where the previous commit already cleared live.
     * The live flags are file-static, so this fold is expressed only at the
     * in-file hot sites; the cross-file boundary sites are left as-is. */
    if (g_slots[EC_W32].live || g_slots[EC_W16].live || g_slots[EC_W8].live)
        ijim_exec_mem_flush_all();
    uint32_t addr32 = (uint32_t)sum;
    if (g_addr_watch)
        g_addr_watch(addr32, (w == EC_W32) ? 32 : (w == EC_W16 ? 16 : 8),
                     0, ra);                       /* BEFORE any refusal raise  */
    ijim_mem_t *m = ijim_exec_mem();
    if (!m) {
        ijim_exec_raise(IJIM_EXEC_RAISE_MEM_TRANSLATE,
                        "MEM access before ijim_exec_init (no bound memory) sum=0x%016llx",
                        (unsigned long long)sum);
    }
    ec_slot_t *s = &g_slots[w];
    /* Alignment law (UNCHANGED path; the two checks that previously sat as
     * the first statements of the W32/W16 switch cases are hoisted above the
     * window branch — no observable reordering: nothing between them has a
     * side effect). A misaligned DEVICE access keeps refusing here, with the
     * CP0 address exception recorded, exactly as a misaligned RAM access. */
    if (w == EC_W32 && (addr32 & 3u)) align_raise(0, addr32, 32, ra);
    if (w == EC_W16 && (addr32 & 1u)) align_raise(0, addr32, 16, ra);
    s->kind = SLOT_NORMAL;
    if (seam_devwin_live() &&
        ijim_devwin_window_of(addr32) != IJIM_DEVW_WIN_NONE) {
        /* DEV-HOOK-SEAM: a bus-classified device address goes to the ONE
         * devwin dispatch. Sub-word widths travel through the WIDTH-CARRYING
         * API so the model itself refuses them by name (DEVWIN-SUBWORD-LANES
         * declaration, ijim_devwin.h) rather than the harness inventing a
         * lane rule. Non-OK never falls through to RAM: it raises by name. */
        unsigned bits = (w == EC_W32) ? 32u : (w == EC_W16 ? 16u : 8u);
        uint32_t dv = 0;
        blkchg_settle(addr32, 1);           /* [cpuBLKCHG] drain pending BEFORE answering */
        if (bits == 32u)   /* [rs48] retire due device work before answering
                             * a W32 status-register observation (see
                             * seam_device_progress law above).           */
            seam_device_progress(ijim_devwin_window_of(addr32));
        if (w == EC_W32 && seam_rspexec_takeover(addr32)) {
            /* [cp26] armed-executor route (see seam_rspexec_takeover law). */
            int rrc = ijim_rspexec_window_read32(addr32, &dv, 1);
            if (rrc != 0) rspexec_raise(0, rrc, addr32);
        } else {
        ijim_devwin_rc_t drc = ijim_devwin_read(addr32, bits, &dv);
        if (drc != IJIM_DEVWIN_OK) devwin_raise(0, drc, addr32, bits);
        }
        s->value = s->loaded =
            (w == EC_W32) ? dv
                          : (w == EC_W16) ? (uint32_t)(dv & 0xFFFFu)
                                          : (uint32_t)(dv & 0xFFu);
        s->kind = SLOT_DEV;
        g_dev_dispatch++;
    } else {
        int rc = -1;
        int ovlf_retry = 0;                 /* [ovlf-2] refill-retry budget    */
      OVLF_RETRY_FILL:;                     /* label + empty stmt (C99-safe)   */
        ;
        switch (w) {
            case EC_W32: {
                /* [kkAccessorInline330] C1: `*_impl` is the always_inline fold of
                 * ijim_mem_read32 (body verbatim, public symbol kept in mem.c).
                 * At -O0 this removes the call + prologue/epilogue + argument
                 * marshalling around a body that wave B had already fully
                 * inlined down to a load and a bounds check. */
                uint32_t v = 0; rc = ijim_mem_read32(m, addr32, &v); s->value = s->loaded = v;
                break;
            }
            case EC_W16: {
                uint16_t v = 0; rc = ijim_mem_read16(m, addr32, &v); s->value = s->loaded = v;
                break;
            }
            default: {
                uint8_t v = 0; rc = ijim_mem_read8(m, addr32, &v); s->value = s->loaded = v;
                break;
            }
        }
        if (rc != 0) {
            /* CART-READTHROUGH: last chance before the named refusal (loads
             * only; see weak-binding comment above). */
            uint32_t cv = 0;
            if (seam_cart_load(addr32, w, &cv) == 0) {
                s->value = s->loaded = cv;
                s->kind = SLOT_CART_RO;        /* read-only: no write-back     */
                rc = 0;
            } else if (datafault_door_class(addr32) != FN254_CLASS_COVERED_INVALID &&
                       ovlf_retry < 2 && g_ijim_tlb_refill_hook &&
                       g_ijim_tlb_refill_hook(0, addr32) == 0) {
                /* [ovlf-2] island served the refill and the VA now maps:
                 * re-run the fill chain for THIS access. The hook records the
                 * CP0 address-exception bookkeeping itself BEFORE entering
                 * the ROM vector body. [dataDoorTriStateTRH768] skipped when a
                 * COVERED owner already exists — that round belongs to the
                 * general door below, not to a refill-class raise over a
                 * covered VA (BM252 TOP_RISK law on the data side at last). */
                ++ovlf_retry;
                goto OVLF_RETRY_FILL;
            } else if (eret258_data_second_stage(0, addr32)) {
                /* [eretRefetchBR258] eret-refetch law, load side: the refused
                 * refill left a V=0 covering entry; hardware's re-executed
                 * LOAD takes tlbLoadInvalid -> bd0 full pass -> DMA + upgrade;
                 * granted => re-run the fill chain for THIS access. */
                ++ovlf_retry;
                goto OVLF_RETRY_FILL;
            } else {
                s->live = 0; slot_raise(0, addr32, sum);
            }
        }
    }
    s->live = 1;
    g_ijim_fastmem.rdram = NULL; /* live proxy slot: next fast-path access flushes */
    s->addr32 = addr32;
    /* [perfCurrencyKitKKF333 D3-1] `s->use_seq = ++g_use_seq;` removed: the
     * field had exactly one writer, one reset and ZERO production readers (its
     * flush-ordering purpose died with wave A's selection-sort removal), so the
     * global-load + increment + 64-bit store was pure dead work on every fill. */
    g_loads++;
    if (g_load_watch && s->kind == SLOT_NORMAL)
        g_load_watch(s->addr32, s->loaded);   /* OPTIONAL observer (see above) */
    /* [instrTapQO426] non-J-slot load-site tap: fires on EVERY answered W32
     * read (fill or not — this module has no cached-hit early return, so the
     * value reported here is the value the emitted `ctx->rN = MEM_W(...)`
     * assigns), with the emitted call site's host return address. Unarmed:
     * one static load + branch. */
    if (g_mem_site_watch && w == EC_W32)
        g_mem_site_watch(addr32, s->loaded, 0, ra);
    return &s->value;
}

/* [perfRealtime] Sticky-slot recovery helper: when fastmem is enabled and a
 * prior MMIO/watched access left a proxy slot live (setting rdram=NULL),
 * flushing the live slot restores rdram!=NULL so a subsequent fast-RAM ref
 * returns a direct RDRAM pointer instead of creating another live proxy slot. */
static inline void *fastmem_try_after_flush(gpr a, ec_width_t w) {
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
    if (!g_fastmem_enabled) return NULL;
    if (g_slots[EC_W32].live || g_slots[EC_W16].live || g_slots[EC_W8].live)
        ijim_exec_mem_flush_all();
    uint8_t *base = g_ijim_fastmem.rdram;
    if (!base) return NULL;
    uint32_t off = (uint32_t)a & 0x1FFFFFFFu;
    uint32_t align_mask = (w == EC_W32) ? 3u : (w == EC_W16 ? 1u : 0u);
    if ((off & align_mask) != 0u) return NULL;
    uint32_t pa;
    if (off < 0x00800000u) {
        pa = off;
    } else if (off <= 0x03FFFFFFu) {
        uint32_t vpn = (0x40000000u | off) >> 12;
        uint32_t idx = vpn & 1023u;
        if (g_ijim_fastmem.tlb_tag[idx] != vpn) return NULL;
        pa = g_ijim_fastmem.tlb_pa[idx] | (off & 0xFFFu);
    } else {
        return NULL;
    }
    if (w == EC_W32) {
        if (pa == g_ijim_fastmem.store_watch_pa) return NULL;
        return (void *)(base + pa);
    }
    if (w == EC_W16) return (void *)(base + (pa ^ 2u));
    return (void *)(base + (pa ^ 3u));
#else
    (void)a; (void)w; return NULL;
#endif
}

int32_t  *ijim_exec_ref32 (gpr a) { void *p = fastmem_try_after_flush(a, EC_W32); return p ? (int32_t  *)p : (int32_t *)slot_fill(EC_W32, a, 1, __builtin_return_address(0)); }
uint32_t *ijim_exec_ref32u(gpr a) { void *p = fastmem_try_after_flush(a, EC_W32); return p ? (uint32_t *)p : (uint32_t*)slot_fill(EC_W32, a, 0, __builtin_return_address(0)); }
int16_t  *ijim_exec_ref16 (gpr a) { void *p = fastmem_try_after_flush(a, EC_W16); return p ? (int16_t  *)p : (int16_t *)slot_fill(EC_W16, a, 1, __builtin_return_address(0)); }
uint16_t *ijim_exec_ref16u(gpr a) { void *p = fastmem_try_after_flush(a, EC_W16); return p ? (uint16_t *)p : (uint16_t*)slot_fill(EC_W16, a, 0, __builtin_return_address(0)); }
int8_t   *ijim_exec_ref8  (gpr a) { void *p = fastmem_try_after_flush(a, EC_W8);  return p ? (int8_t   *)p : (int8_t  *)slot_fill(EC_W8,  a, 1, __builtin_return_address(0)); }
uint8_t  *ijim_exec_ref8u (gpr a) { void *p = fastmem_try_after_flush(a, EC_W8);  return p ? (uint8_t  *)p : (uint8_t *)slot_fill(EC_W8,  a, 0, __builtin_return_address(0)); }

uint32_t ijim_exec_ld32(gpr sum) {
    if (g_slots[EC_W32].live || g_slots[EC_W16].live || g_slots[EC_W8].live)  /* [D3-3] */
        ijim_exec_mem_flush_all();
    uint32_t addr32 = (uint32_t)sum;
    if (addr32 & 3u) align_raise(0, addr32, 32, __builtin_return_address(0));
    uint32_t v = 0;
    int from_ram = 0;
    if (seam_devwin_live() &&
        ijim_devwin_window_of(addr32) != IJIM_DEVW_WIN_NONE) {
        /* DEV-HOOK-SEAM: LD macro path device dispatch (patch shape §4). */
        blkchg_settle(addr32, 1);           /* [cpuBLKCHG] drain pending BEFORE answering */
        seam_device_progress(ijim_devwin_window_of(addr32)); /* [rs48] */
        ijim_devwin_rc_t drc = ijim_devwin_read32(addr32, &v);
        if (drc != IJIM_DEVWIN_OK) devwin_raise(0, drc, addr32, 32u);
        g_dev_dispatch++;
    } else if (ijim_mem_read32(ijim_exec_mem(), addr32, &v) != 0) {
        uint32_t cv = 0;                        /* CART-READTHROUGH (loads only)*/
        int served = 0;                                            /* [ovlf-2] */
        const int dcls = datafault_door_class(addr32); /* [dataDoorTriStateTRH768] */
        if (seam_cart_load(addr32, EC_W32, &cv) == 0) { v = cv; served = 1; }
        else if (dcls != FN254_CLASS_COVERED_INVALID &&       /* [TRH768] tri-  */
                 g_ijim_tlb_refill_hook && g_ijim_tlb_refill_hook(0, addr32) == 0 &&
                 ijim_mem_read32(ijim_exec_mem(), addr32, &v) == 0) served = 1;
        else if (eret258_data_second_stage(0, addr32) &&      /* [eretRefetchBR258] */
                 ijim_mem_read32(ijim_exec_mem(), addr32, &v) == 0) served = 1;
        if (!served) slot_raise(0, addr32, sum);
    } else {
        from_ram = 1;
    }
    if (from_ram && g_load_watch)
        g_load_watch(addr32, v);               /* OPTIONAL observer (see above) */
    /* [instrTapQO426] direct-LD32 fire site of the non-J-slot memory-site
     * tap. Reported for every answered read including cart-readthrough and
     * refill-served ones, which the fill-only load watch above skips when
     * from_ram==0; the is_direct_store=0 tag plus the emitted call site's
     * host return address is what makes the row attributable. */
    if (g_mem_site_watch)
        g_mem_site_watch(addr32, v, 0, __builtin_return_address(0));
    g_direct32++;
    return v;
}

void ijim_exec_st32(gpr sum, uint32_t val) {
    if (g_addr_watch)
        g_addr_watch((uint32_t)sum, 32, 1, __builtin_return_address(0));
    if (g_slots[EC_W32].live || g_slots[EC_W16].live || g_slots[EC_W8].live)  /* [D3-3] */
        ijim_exec_mem_flush_all();
    uint32_t addr32 = (uint32_t)sum;
    if (addr32 & 3u) align_raise(1, addr32, 32, __builtin_return_address(0));
    /* [feedGateHeadsVG501] R-slot committed-word PRE-IMAGE read (header
     * law).  Placed AFTER the pending-slot flush above, so a live W8/W16
     * proxy of this same word has already committed and the pre-image is the
     * true current value rather than a stale RAM image; and AFTER the
     * alignment refusal, so the bus read is never handed a misaligned word.
     * Range-gated by the arm-time window: unarmed pays one static load +
     * branch, armed pays the read ONLY for stores inside this lane's own
     * 3-cell head/watermark window.  A failed read (unmapped/refused) is
     * reported as the 0xDEADBEEF sentinel rather than a fabricated 0. */
    uint32_t vg_old = 0u;
    int vg_hit = 0;
    if (g_vg501_word_watch_r) {
        /* The range test runs on the CANONICAL form: the guest may present the
         * same cell through any of the four alias views (KUSEG / KSEG0 /
         * KSEG1 / sext-KSEG0), and ijim_ptr_normalize is the ONE engine-wide
         * canonicalizer (mem.h single-normalizer law).  Testing the raw view
         * would silently miss every aliased store to the head cells.  The
         * pre-image read itself uses the RAW address so it reads exactly the
         * location the store is about to write. */
        const uint32_t vg_canon = ijim_ptr_normalize(addr32);
        if ((vg_canon - g_vg501_wlo) <= (g_vg501_whi - g_vg501_wlo)) {
            vg_hit = 1;
            if (ijim_mem_read32(ijim_exec_mem(), addr32, &vg_old) != 0)
                vg_old = 0xDEADBEEFu;
        }
    }
    /* [mgStarvedRecordOriginMG507] T-slot committed-word PRE-IMAGE read:
     * identical placement + canonical-range discipline as the R-slot directly
     * above (header law).  Own window because this lane's target is a RUNTIME
     * heap span rather than three static cells. */
    uint32_t mg_old = 0u;
    int mg_hit = 0;
    if (g_mg507_word_watch_t) {
        const uint32_t mg_canon = ijim_ptr_normalize(addr32);
        if ((mg_canon - g_mg507_wlo) <= (g_mg507_whi - g_mg507_wlo)) {
            mg_hit = 1;
            if (ijim_mem_read32(ijim_exec_mem(), addr32, &mg_old) != 0)
                mg_old = 0xDEADBEEFu;
        }
    }
    /* [scaleZeroOriginSZ521] V-slot committed-word PRE-IMAGE read: same
     * placement + canonical-range discipline as the R/T slots above
     * (header law).  Own window over the SCALE cell and its neighbours. */
    uint32_t sz_old = 0u;
    int sz_hit = 0;
    if (g_sz521_word_watch_v) {
        const uint32_t sz_canon = ijim_ptr_normalize(addr32);
        if ((sz_canon - g_sz521_wlo) <= (g_sz521_whi - g_sz521_wlo)) {
            sz_hit = 1;
            if (ijim_mem_read32(ijim_exec_mem(), addr32, &sz_old) != 0)
                sz_old = 0xDEADBEEFu;
        }
    }
    /* [instRecProducerIP556] W-slot committed-word PRE-IMAGE read: same
     * placement + canonical-range discipline as the R/T/V slots above
     * (header law).  Own window over the inst_rec record-block span. */
    uint32_t ip_old = 0u;
    int ip_hit = 0;
    if (g_ip556_word_watch_w) {
        const uint32_t ip_canon = ijim_ptr_normalize(addr32);
        if ((ip_canon - g_ip556_wlo) <= (g_ip556_whi - g_ip556_wlo)) {
            ip_hit = 1;
            if (ijim_mem_read32(ijim_exec_mem(), addr32, &ip_old) != 0)
                ip_old = 0xDEADBEEFu;
        }
    }
    if (seam_devwin_live() &&
        ijim_devwin_window_of(addr32) != IJIM_DEVW_WIN_NONE) {
        blkchg_settle(addr32, 1);           /* [cpuBLKCHG] drain pending BEFORE the store lands */
        /* DEV-HOOK-SEAM: SD macro path device dispatch. An explicit SD is an
         * explicit STORE — counted regardless of value equality (the same-
         * value==load law governs slot WRITE-BACK, not direct stores; the
         * store-sensitive windows e.g. PIF still refuse MISSING-INPUT here
         * unless the write is a pure bus/ram latch the model cites). */
        if (seam_rspexec_takeover(addr32)) {   /* [cp26] see seam law above */
            int rrc = ijim_rspexec_window_write32(addr32, val, 1);
            if (rrc != 0) rspexec_raise(1, rrc, addr32);
        } else {
        ijim_devwin_rc_t drc = ijim_devwin_write32(addr32, val);
        if (drc != IJIM_DEVWIN_OK) devwin_raise(1, drc, addr32, 32u);
        }
        g_dev_dispatch++;
    } else if (ijim_mem_write32(ijim_exec_mem(), addr32, val) != 0) {
        /* [eretRefetchBR258] store side carries the SAME two-step law: refused
         * refill + V=0 covering entry -> hardware's re-executed STORE takes
         * tlbStoreInvalid (ares tlb.cpp:49-56, ExcCode 3 general door) -> bd0
         * full pass. Recovery paths keep the ovlf-2 declared shape (the direct
         * store-watch reporting stays on the plain fast path only). */
        int recovered =
            (datafault_door_class(addr32) != FN254_CLASS_COVERED_INVALID &&
                                                          /* [dataDoorTriStateTRH768] */
             g_ijim_tlb_refill_hook &&                     /* [ovlf-2]           */
             g_ijim_tlb_refill_hook(1, addr32) == 0 &&
             ijim_mem_write32(ijim_exec_mem(), addr32, val) == 0) ||
            (eret258_data_second_stage(1, addr32) &&
             ijim_mem_write32(ijim_exec_mem(), addr32, val) == 0);
        if (!recovered) slot_raise(1, addr32, sum);
    } else if (g_store_watch) {
        g_watch_reports++;
        g_store_watch(addr32, val);          /* OPTIONAL observer (see above) */
    }
    /* [instrTapQO426] committed-direct-store fire site of the non-J-slot
     * memory-site tap. Placed AFTER the commit chain on purpose: a refused
     * store raises above and never reaches this row, so a row here means the
     * word is actually in the bus/RAM image (unlike the addr-watch above,
     * which by its own law reports BEFORE any refusal). Device-window and
     * refill-recovered commits DO report, which is the honest "committed"
     * set. Unarmed: one static load + branch. */
    if (g_mem_site_watch)
        g_mem_site_watch(addr32, val, 1, __builtin_return_address(0));
    /* [feedGateHeadsVG501] R-slot committed-word fire (header law): same
     * placement discipline as the QO426 tap directly above — a refused
     * store raised and never reaches this row, so a row here means the word
     * is actually in the RAM image.  old_value is the pre-image captured
     * above; caller_ra is the emitted `ijim_exec_st32` call site, which
     * addr2line resolves to the generator's guest-instruction receipt. */
    if (g_vg501_word_watch_r && vg_hit)
        g_vg501_word_watch_r(addr32, vg_old, val,
                             __builtin_return_address(0));
    /* [mgStarvedRecordOriginMG507] T-slot committed-word fire (R-slot
     * precedent): same post-commit placement, own window/own fnptr. */
    if (g_mg507_word_watch_t && mg_hit)
        g_mg507_word_watch_t(addr32, mg_old, val,
                             __builtin_return_address(0));
    /* [scaleZeroOriginSZ521] V-slot committed-word fire (R/T precedent):
     * post-commit placement means a row here proves the word is in the RAM
     * image; sz_old is the pre-image captured above. */
    if (g_sz521_word_watch_v && sz_hit)
        g_sz521_word_watch_v(addr32, sz_old, val,
                             __builtin_return_address(0));
    /* [instRecProducerIP556] W-slot committed-word fire (R/T/V precedent):
     * post-commit placement; ip_old is the pre-image captured above. */
    if (g_ip556_word_watch_w && ip_hit)
        g_ip556_word_watch_w(addr32, ip_old, val,
                             __builtin_return_address(0));
    g_direct32++;
    g_stores++;
}

/* [kkCleanFlush328] Diagnostic read-back of the LIVE-SET-SIZE-<=1 LAW that
 * justifies the sort-free flush_all(): how many width-proxy slots are live
 * right now. Reachable values are 0 and 1 only; tests assert it never exceeds
 * 1 across interleaved W32/W16/W8 traffic. Read-only, no side effects. */
int ijim_exec_mem_live_slots(void) {
    int n = 0;
    for (int i = 0; i < EC_WIDTH_COUNT; i++)
        if (g_slots[i].live) n++;
    return n;
}

uint64_t ijim_exec_mem_loads(void)   { return g_loads; }
uint64_t ijim_exec_mem_stores(void)  { return g_stores; }
uint64_t ijim_exec_mem_flushes(void) { return g_flushes; }
uint64_t ijim_exec_mem_direct32(void){ return g_direct32; }
uint64_t ijim_exec_mem_dev_dispatches(void) { return g_dev_dispatch; }

/* Seam observability: 1 iff the device model is linked AND powered on (the
 * dispatch is live). Deterministic link-time + init-time property, never an
 * environment knob. */
int ijim_exec_mem_devwin_seam_live(void) { return seam_devwin_live(); }

/* ---- [perfRealtime] Fast-path refresh & TLB cache control -----------------
 * NOTE: uses ijim_mem_phys_fast_base() (mem_fast.h) — NEVER writes literal
 * field access on ijim_mem_t here (preserves dhs_battery B4 static audit). */
static void blk_obs_refresh(void) {
    g_blk_any_obs =
        (g_cl_blk_observer != NULL) || (g_fh_charge_obs != NULL) ||
        (g_fk_charge_obs_c != NULL) || (g_fo_charge_obs_d != NULL) ||
        (g_fp_charge_obs_e != NULL) || (g_fq_charge_obs_g != NULL) ||
        (g_fr_charge_obs_h != NULL) || (g_fs_charge_obs_i != NULL) ||
        (g_gb_charge_obs_j != NULL) || (g_gc_charge_obs_k != NULL) ||
        (g_mc_charge_obs_l != NULL) || (g_rb_charge_obs_m != NULL) ||
        (g_lo_charge_obs_n != NULL) || (g_oy_charge_obs_o != NULL) ||
        (g_dr475_charge_obs_p != NULL) || (g_ve496_charge_obs_q != NULL) ||
        (g_vg501_charge_obs_r != NULL) || (g_zj504_charge_obs_s != NULL) ||
        (g_mg507_charge_obs_t != NULL) || (g_rh511_charge_obs_u != NULL) ||
        (g_sz521_charge_obs_v != NULL) || (g_cc536_charge_obs_w != NULL) ||
        (g_sf538_charge_obs_x != NULL) || (g_am541_charge_obs_y != NULL) ||
        (g_tt544_charge_obs_z != NULL) || g_blk_obs_aa_armed ||
        (g_ds554_charge_obs_ab != NULL) || (g_ip556_charge_obs_bb != NULL) ||
        (g_dsra748_charge_obs_ac != NULL) || (g_tmp811_charge_obs_ad != NULL) ||
        (g_tdp818_charge_obs_ae != NULL) || (g_thd819_charge_obs_af != NULL) ||
        (g_awit_charge_obs_ag != NULL);
    ijim_exec_fastmem_refresh();
}

void ijim_exec_fastmem_tlb_invalidate(void) {
    memset(g_ijim_fastmem.tlb_tag, 0xFF, sizeof(g_ijim_fastmem.tlb_tag));
}

void ijim_exec_fastmem_tlb_fill(uint32_t canon, uint32_t pa) {
    uint32_t vpn = canon >> 12;
    uint32_t idx = vpn & 1023u;
    g_ijim_fastmem.tlb_tag[idx] = vpn;
    g_ijim_fastmem.tlb_pa[idx]  = pa & ~0xFFFu;
}

void ijim_exec_fastmem_refresh(void) {
    uint8_t *phys = ijim_mem_phys_fast_base(ijim_exec_mem());
    int any_live = (g_slots[EC_W32].live || g_slots[EC_W16].live || g_slots[EC_W8].live);
    int any_mem_watch =
        (ijim_mem_write_observer != NULL) ||
        (g_load_watch != NULL) || (g_addr_watch != NULL) ||
        (g_mem_site_watch != NULL) ||
        (g_subword_store_watch != NULL) || (g_fh_subword_watch_b != NULL) ||
        (g_ve496_subword_watch_q != NULL) ||
        (g_vg501_word_watch_r != NULL) || (g_mg507_word_watch_t != NULL) ||
        (g_sz521_word_watch_v != NULL) || (g_ip556_word_watch_w != NULL) ||
        (g_store_watch != NULL && !g_store_watch_single_ok);
    if (g_fastmem_enabled && phys != NULL && !any_mem_watch) {
        g_fastmem_eligible_base     = phys;
        g_fastmem_eligible_watch_pa = g_store_watch ? g_store_watch_single_pa : 0xFFFFFFFFu;
    } else {
        g_fastmem_eligible_base     = NULL;
        g_fastmem_eligible_watch_pa = 0xFFFFFFFFu;
    }
    if (!any_live) {
        g_ijim_fastmem.rdram          = g_fastmem_eligible_base;
        g_ijim_fastmem.store_watch_pa = g_fastmem_eligible_watch_pa;
    } else {
        g_ijim_fastmem.rdram          = NULL;
        g_ijim_fastmem.store_watch_pa = 0xFFFFFFFFu;
    }
    uint32_t sf = 0u;
    static int cpublk_dbg = -1;
    if (cpublk_dbg < 0) cpublk_dbg = getenv("IJIM_DBG_CPUBLK") ? 1 : 0;
    if (!g_fastmem_enabled) sf |= 1u;
    if (g_blk_any_obs) sf |= 2u;
    if (g_blk_evrt_flag || ijim_evrt_active) sf |= 4u;
    if (!g_ijim_fetch_refill_hook) sf |= 8u;
    if (cpublk_dbg) sf |= 16u;
    g_ijim_blkfast.slow_flags = sf;
    if (g_ijim_blkfast.settle_limit_cycles == 0u)
        g_ijim_blkfast.settle_limit_cycles = 2ull * IJIM_BLKCHG_QUANTUM_TICKS;
}

void ijim_exec_blkfast_set_clock_service_horizon(uint64_t *tick_ptr,
                                                 const uint64_t *wseq_ptr,
                                                 uint64_t next_tick,
                                                 uint64_t last_wseq) {
    g_ijim_blkfast.clock_tick_ptr  = tick_ptr;
    g_ijim_blkfast.devwin_wseq_ptr = wseq_ptr;
    g_ijim_blkfast.svc_next_tick   = next_tick;
    g_ijim_blkfast.svc_last_wseq   = last_wseq;
}

void ijim_exec_fastmem_enable(int on) {
    g_fastmem_enabled = on ? 1 : 0;
    ijim_exec_fastmem_tlb_invalidate();
    ijim_exec_fastmem_refresh();
}

void ijim_exec_fastmem_set_single_store_watch(uint32_t watch_pa, int single_only) {
    g_store_watch_single_ok = single_only ? 1 : 0;
    g_store_watch_single_pa = watch_pa & 0x1FFFFFFFu;
    ijim_exec_fastmem_refresh();
}

void ijim_exec_blkfast_set_anchor_active(int active) {
    g_ijim_blkfast.anchor_active = active ? 1u : 0u;
}

void ijim_exec_blkfast_set_evrt_active(int active) {
    g_blk_evrt_flag = active ? 1 : 0;
    ijim_exec_fastmem_refresh();
}

void ijim_exec_blkfast_set_horizon_ticks(uint64_t ticks) {
    if (ticks < IJIM_BLKCHG_QUANTUM_TICKS) ticks = IJIM_BLKCHG_QUANTUM_TICKS;
    if (ticks > 512ull) ticks = 512ull;
    g_ijim_blkfast.settle_limit_cycles = ticks * 2ull;
}

void ijim_exec_blkchg_flush_quantum(void) {
    blkchg_settle(0u, 0);
}

typedef struct {
    uint64_t pending_cycles;
    uint64_t blk_events;
    uint64_t blk_ticks_total;
} ec_mem_ckpt_t;

size_t ijim_exec_mem_ckpt_size(void) {
    return sizeof(ec_mem_ckpt_t);
}

int ijim_exec_mem_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(ec_mem_ckpt_t)) return -1;
    ijim_exec_mem_flush_all();
    ec_mem_ckpt_t s;
    memset(&s, 0, sizeof(s));
    s.pending_cycles  = g_blk_pending_cycles;
    s.blk_events      = g_blk_events;
    s.blk_ticks_total = g_blk_ticks_total;
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int ijim_exec_mem_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(ec_mem_ckpt_t)) return -1;
    ec_mem_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    memset(g_slots, 0, sizeof(g_slots));
    g_blk_pending_cycles  = s.pending_cycles;
    g_blk_events          = s.blk_events;
    g_blk_ticks_total     = s.blk_ticks_total;
    g_ijim_blkfast.settle_limit_cycles = 2ull * IJIM_BLKCHG_QUANTUM_TICKS;
    g_ijim_blkfast.svc_next_tick       = 0ull;
    g_ijim_blkfast.svc_last_wseq       = UINT64_MAX;
    ijim_exec_fastmem_tlb_invalidate();
    ijim_exec_fastmem_refresh();
    return 0;
}
