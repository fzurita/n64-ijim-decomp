/* ijim_v2 — Phase-1b EXECUTION CORE: MEM_* data path (gap G2).
 *
 * The generated bodies use the upstream MEM_W/MEM_H/MEM_B/MEM_HU/MEM_BU/MEM_WU
 * macros BOTH as r-values (`ctx->r2 = MEM_BU(ctx->r3, 0X4);`) and as
 * assignable l-values (`MEM_B(-0X259B, ctx->r2) = ctx->r6;` — measured store
 * shape in out-ELF-forked/ijim_game.c). Upstream satisfies that contract with
 * raw `*(int32_t*)(rdram + ...)` host pointers. v2 cannot: our single memory
 * truth is l2_substrate/mem.c (XOR-swizzled backing, big-endian assembly, TLB
 * chokepoint). A raw host pointer would bypass the swizzle law and the
 * canonicalization from R1 §3.4 — gap G2 says this seam is OURS to redefine.
 *
 * THE DESIGN (deterministic write-back proxy slot):
 *   - Three slots, one per access width class (32/16/8 bits).
 *   - Each macro entry calls flush_all() FIRST (so slot contents a body may
 *     still be mutating are committed, oldest-use-first, before anything else
 *     observes memory), then loads the addressed guest word into the width's
 *     slot, then returns a host pointer INTO THE SLOT typed with the requested
 *     signedness. Reads see the loaded value; `MEM_X(...) = v` writes the slot;
 *     the slot's value is committed to the L2 chokepoint at the next
 *     flush_all() — i.e. at the start of every subsequent MEM_* operation and
 *     every runtime hook entry (see ijim_exec_flush_all_hooks()).
 *   - Within one straight-line window this is exactly equivalent to direct
 *     access; between windows nothing can observe guest memory except through
 *     our hooks, and every hook flushes first. Invariant is unit-tested.
 *   - A flush detects true stores by load-value comparison (counters below
 *     count CHANGED write-backs as stores; a store of an unchanged value is
 *     physically indistinguishable from a load — declared, not fabricated).
 *
 * Refusal law: translation failure (TLB miss / unmapped) or misalignment
 * records a partial architectural exception (BadVaddr, Context[22:4],
 * Cause.exceptionCode per ares memory.cpp:230-234 + exceptions.cpp:34-41; EPC
 * cannot be recorded — no guest-PC seam exists, gap G1) and then
 * raise-and-REPORTs. Never identity, never silent (mirrors mem.c/tlb.c law).
 *
 * DEV-HOOK-SEAM (installed lane v2DevHookSeamW2): slot_fill / ijim_exec_ref*
 * / ijim_exec_ld32 / ijim_exec_st32 route addresses that the ONE normalizer
 * + cited ares bus decode classify as DEVICE windows to the single
 * ijim_devwin dispatch; RDRAM (window NONE) keeps the ijim_mem_* chokepoint
 * path unchanged (no second translation path — the devwin module itself
 * refuses RDRAM as DENY-NOT-DEVICE). Device refusals raise by NAMED devwin
 * code without recording a CP0 exception (the cited references freeze the bus
 * or refuse the dispatch; they do not raise a CPU address error there —
 * declared in ijim_exec_mem.c devwin_raise). Device slot write-back follows
 * DEVWIN-STORE-COMMIT-LAW (docs/v2DevWindowW2_impl_2026-11-20.md §6): only
 * MODIFIED device slots commit (registers are write-sensitive; an unchanged
 * reload must not auto-store). Activation is link-time: the devwin entry
 * points are referenced weakly, so links WITHOUT src/dev_window/ijim_devwin.c
 * keep the pre-patch behavior exactly (device addresses keep the legacy loud
 * slot_raise refusal); links WITH it arm dispatch only after
 * ijim_devwin_init has installed the cited power-on state. No getenv, no
 * runtime mode switch anywhere in this law.
 *
 * Divergence declared: upstream would take a host segmentation fault on a
 * host-pointer overflow from
 * a 64-bit-corrupted address; we take the 32-bit guest view via (uint32_t)
 * truncation + ijim_ptr_normalize, matching the R1 §3.4 canonicalization
 * choice already implemented by mem.c.
 */
#ifndef IJIM_V2_EXEC_MEM_H
#define IJIM_V2_EXEC_MEM_H

#include <stddef.h>
#include "exec_core/ijim_recomp_contract.h"

/* NOTE: the macro-facing ref/ld/st accessors and ijim_exec_mem_flush_all()
 * are DECLARED IN ijim_recomp_contract.h (the MEM_*, LD and SD macro expansions
 * reference them), and IMPLEMENTED in ijim_exec_mem.c. */

/* Reset slots + counters (called by ijim_exec_init). */
void ijim_exec_mem_reset(void);

/* --- counters (deterministic observability) -------------------------------- */
/* [kkCleanFlush328] Diagnostic: how many width-proxy slots are live NOW.
 * Reachable values are 0 and 1 only (LIVE-SET-SIZE-<=1 LAW, see the
 * flush_all comment in ijim_exec_mem.c). Used by the registered ctest #36
 * dhs_walk (section 4c) to pin the invariant that makes the sort-free flush
 * order equivalent. */
int ijim_exec_mem_live_slots(void);

uint64_t ijim_exec_mem_loads(void);    /* loads materialized into slots      */
uint64_t ijim_exec_mem_stores(void);   /* write-backs that CHANGED a word    */
uint64_t ijim_exec_mem_flushes(void);  /* flush_all() calls that found slots */
uint64_t ijim_exec_mem_direct32(void); /* LD/SD path word ops                */
uint64_t ijim_exec_mem_dev_dispatches(void); /* accesses the DEV-HOOK-SEAM
                                              * routed to the devwin dispatch
                                              * (loads, direct stores, and
                                              * committed device write-backs) */

/* 1 iff the device dispatch is live: ijim_devwin linked into this binary AND
 * ijim_devwin_init has installed the cited power-on state. Proof instrument
 * for "the PRODUCTION path reaches the model natively" (tests/dev_hook_seam).
 */
int ijim_exec_mem_devwin_seam_live(void);

/* ---- OPTIONAL RAM STORE WATCH (lane fullRomExecS1) -----------------------
 * Install an observer of every committed 32-bit GUEST-RAM store (alias view as
 * presented). NULL = uninstalled, which is the default and the state of every
 * pre-existing binary/suite: zero behaviour change. Used by the FULL-ROM game
 * executable to notice the ROM's own scheduler republishing __osRunningThread
 * (`sw $v0, 0x7A00($at)` @0x4003CE54) so the step driver can re-enter at the new
 * thread's context.pc instead of continuing a body hardware left. Observation
 * only; device-window stores are NOT reported (devwin witnesses cover those).
 */
typedef void (*ijim_exec_store_watch_fn)(uint32_t addr32, uint32_t value);
void     ijim_exec_set_store_watch(ijim_exec_store_watch_fn fn);
/* [clCL275 wakeResumeFixCL275] OPT-IN sub-word companion: fires ONLY for
 * committed H16/B8 proxy slots (never W32 — that stays the sole property of
 * the watch above, so every pre-existing witness stream is byte-inert).
 * NULL (default): one static load + branch per committed subword store. */
void     ijim_exec_set_subword_store_watch(
             void (*fn)(uint32_t addr32, uint32_t value, unsigned width_bits));

/* heapSeedWriterS7: symmetric OPTIONAL RAM LOAD WATCH (observation only;
 * NULL default = zero behaviour change; device/cart loads excluded — see the
 * law comment at the definition in ijim_exec_mem.c). */
typedef void (*ijim_exec_load_watch_fn)(uint32_t addr32, uint32_t value);
void     ijim_exec_set_load_watch(ijim_exec_load_watch_fn fn);
uint64_t ijim_exec_mem_watch_reports(void);   /* callback invocations          */

/* ---- OPTIONAL ADDRESS-MATERIALIZATION WITNESS (lane tcbLinkPoisonS10) -----
 * Every MEM_* lvalue materialization and every SD direct store passes an
 * address through this module BEFORE it commits (proxy-slot law). This
 * observer sees that materialization together with the CALLER RETURN ADDRESS
 * inside the emitted body that executed the macro — the only seam that can
 * attribute a committed word to the instruction stream that produced it (the
 * commit itself happens later, possibly under the next operation's stack or
 * after a green boundary). Default NULL = uninstalled, zero behaviour change;
 * observation ONLY. */
typedef void (*ijim_exec_addr_watch_fn)(uint32_t addr32, int width_bits,
                                        int is_direct_store, void *caller_ra);
void ijim_exec_set_addr_watch(ijim_exec_addr_watch_fn fn);

/* ---- [ovlf-2] TLB-REFILL SERVICE HOOK (overlayFeedO207) --------------------
 * Composition-root registration point for the SYNCHRONOUS TLB-refill service:
 * called at a translate-miss AFTER cart-read-through has declined and BEFORE
 * the named terminal refusal. Contract: return 0 iff vaddr became
 * translateable (the callee runs the ROM's own exception-vector island and
 * records the CP0 address-exception bookkeeping FIRST); any other value (or
 * NULL hook) preserves the pre-existing refusal path byte-for-byte. Callers
 * retry the faulting access exactly once per granted recovery (bounded).   */
#define IJIM_EC_EXC_TLB_LOAD_MISS 2u          /* TLBL (incl. inst fetch)      */
#define IJIM_EC_EXC_TLB_STORE_MISS 3u         /* TLBS                          */
void ijim_exec_mem_set_tlb_refill_hook(int (*hook)(int is_store, uint32_t vaddr));

/* ---- [fetchPagingBK250] FETCH-CLASS RESIDENCY SEAM (F1 of BJ fix_spec) -----
 * BJ249 §3 suspect_b named the fork: our executor performs NO instruction-
 * fetch translation at all — guest control transfers resolve statically to
 * host bodies (gen/recomp direct calls / get_function), so an entry into the
 * not-yet-paged RS3D renderer page archive can never raise TLBL and the ROM's
 * own demand pager (BI248: guest_proc0_80000bd0, retail arms {0x4DC30→dram
 * 0x807A5000 len 4096 | 0x50C30 | 0x51C30 | 0x101C30} at Δ+1.588M..+1.699M)
 * stays unreachable machinery. This seam restores the MISSING EDGE only:
 * at the one runtime chokepoint that carries a GUEST PC across every corpus
 * body-entry transfer (the cpuBlockChargeAX237 region-entry anchor inside
 * ijim_cpu_block_charge), if the anchor PC lies in the rs3d page-archive
 * window AND the faulting VA does NOT translate through the single measured
 * TLB table (l2_substrate/tlb.c — the SAME residency truth hardware's miss
 * tests, no second map), the installed service raises the TLBL class through
 * the already-compiled app_tlb_refill (vector 0x80000080 decode, island run
 * synchronously atop the faulting stack, CP0 BadVAddr/Context/Cause recorded
 * BEFORE the vector body, grant only after verified re-translation). Every
 * downstream side effect is then ORGANIC: PI trio + trigger via devwin/pi.c,
 * cache sweep via recomp_cache_op counters, tlbwr/tlbwi commits via
 * ijim_exec_tlb.c → THE single translation path, residency descriptor writes
 * as ordinary guest stores. ZERO synthetic content (Rung-1 shape): we knock,
 * the ROM answers. Contract: return 0 iff fetch_vaddr became translateable;
 * any other value keeps status-quo execution byte-for-byte (host body runs
 * anyway — declared divergence where hardware would crash-loop). NULL hook
 * (default, every pre-existing binary/suite/unarmed leg): ONE static load +
 * branch per charge site, zero behaviour change. vaddr arrives canonicalized
 * (ijim_ptr_normalize handle form 0x4_______ — BJ sign-extension law: the
 * pager computes PI_PBUS = ctl + (BadVAddr & 0xFFFFF000) − 0x41000000 and
 * MUST see the 0x41-class VA, never a sext-KSEG0 or wrong-source alias).
 * Install gate lives in src/app/main.c: [fetchRefillDefaultOnBQ257] inverted
 * the sentinel polarity OFF->ON after the BP ladder's full acceptance, and
 * [eretRefetchBR258] then DELETED the deprecated A/B override branch per that
 * lane's own removal schedule + owner KNOB LAW K4: the composition root now
 * arms UNCONDITIONALLY, plain world == armed tier, NO getenv call remains on
 * this seam at all. Full law: docs/fetchPagingBK250_impl_2026-11-24.md. */
void ijim_exec_mem_set_fetch_refill_hook(int (*hook)(uint32_t fetch_vaddr));

/* ---- [invalidClassBP256] TLB-INVALID-CLASS FETCH DOOR -----------------------
 * Cure spec §5 of docs/descriptorHuntBO255_impl_2026-11-24.md: the covering
 * gate above becomes TRI-STATE. A committed entry whose key MATCHES but whose
 * FAULTING HALF carries Valid(bit1)=0 is not "covered-suppressed" nor a refill
 * miss — hardware answers tlbLoadInvalid (Cause.ExcCode stays 2, tlbMiss=false)
 * through the GENERAL exception door cell RAM[0x80000180], which retail's game
 * installer overwrote with jmp guest_proc0_80000AE0 (BL251 install witness);
 * its dispatcher decode ((Cause>>2)&0xF)==2 @AF4 beq -> B60 head -> b48 save
 * area -> bn253-woken edge -> guest_proc0_80000bd0 FULL allocator pass is the
 * sole static path to the BI quad PCs (descriptorHuntBO255 §2/§4). Contract is
 * identical to the refill seam: same recorder first (BadVAddr/Context/Cause),
 * LIVE door-cell decode, synchronous island run, grant only on verified
 * re-translation; return 0 iff fetch_vaddr became translateable. The
 * composition root installs this hook under the SAME policy as the refill hook
 * ([eretRefetchBR258]: installed unconditionally, no env anywhere).
 * [eretRefetchBR258] ERET-REFETCH RETRY LAW (src/exec_core/ijim_exec_mem.c
 * fetch_residency_check): a refused stage-(i) refill whose island run INSTALLED
 * a covering V=0 entry is now immediately followed by this door inside the
 * SAME anchor check — hardware's eret re-executes the faulting fetch at the
 * same EPC and the second lookup takes tlbLoadInvalid INSIDE the matching
 * entry (ares cpu/tlb.cpp:7-13), not another miss (:36-41). The loop is
 * bounded at TWO door deliveries per anchor and advances only on an observed
 * class transition or translate-hit (no-transition = give-up-declare). */
void ijim_exec_mem_set_fetch_invalid_hook(int (*hook)(uint32_t fetch_vaddr));

/* ---- [eretRefetchBR258] DATA-PATH INVALID-CLASS SECOND STAGE ----------------
 * Same two-step law applied to the data load/store TLB-miss seams of
 * ijim_exec_mem.c (slot_fill / ld32 / st32, ovlf-2 lineage). When a refused
 * g_ijim_tlb_refill_hook round has left a committed covering entry whose
 * FAULTING HALF IS INVALID (fn254 mirror classification, rs3d window only),
 * the re-executed LOAD/STORE delivers tlbLoadInvalid/tlbStoreInvalid through
 * THIS service (is_store selects ExcCode 2|3; general door cell RAM[0x80000180],
 * ares exceptions.cpp:36,:38 + :10-17 with tlbMiss=false) so unpaged overlay
 * rodata/table reads page in via the ROM's own bd0 pass instead of stopping
 * at the named refusal. Contract identical: return 0 iff vaddr became
 * translateable; anything else keeps the status-quo named refusal byte-exact.
 * Installed unconditionally beside the other hooks; unarmed (NULL) cost one
 * static load behind the classify gate. */
void ijim_exec_mem_set_data_invalid_hook(int (*hook)(int is_store, uint32_t vaddr));

/* Read-only seam census (printed by the composition root when armed). */
uint64_t ijim_exec_mem_fetchcheck_queries(void);  /* in-window anchors seen   */
uint64_t ijim_exec_mem_fetchcheck_misses(void);   /* fetch VAs that missed    */
uint64_t ijim_exec_mem_fetchcheck_served(void);   /* refills granted remapped */
uint64_t ijim_exec_mem_fetchcheck_noserve(void);  /* refusals/cap/NOSERVE     */
/* [fetchGateFN254] BM TOP_RISK gate: translate-miss but COVERED by a committed
 * TLB entry match WITH A VALID faulting half -> raise SUPPRESSED here; those
 * are exactly the VAs hardware would have translated (defensive class; FN-era
 * blanket counter also counted today's invalid class, see next line).        */
uint64_t ijim_exec_mem_fetchcheck_covered(void);  /* valid-half suppressions  */
/* [invalidClassBP256] covering-match INVALID-half events DELIVERED through the
 * general door (the ~39 members FN folded into covered=; split reported live
 * in FETCHREFILL-SUMMARY as invalid=).                                       */
uint64_t ijim_exec_mem_fetchcheck_invalid(void);  /* invalid-class deliveries */
/* [eretRefetchBR258] data-path second-stage census (general-door deliveries
 * after refused refills / grants thereof, printed in FETCHREFILL-SUMMARY as
 * dinv=/dgrt=).                                                  */
uint64_t ijim_exec_mem_dchk_deliveries(void);     /* data invalid-knocks sent */
uint64_t ijim_exec_mem_dchk_granted(void);        /* ... and granted remapped */

/* ---- [clCL275 wakeResumeFixCL275] READ-ONLY BLOCK-OBSERVER SEAM ------------
 * One optional observer on the SAME runtime chokepoint the fetch-residency
 * check already uses: ijim_cpu_block_charge's region-entry anchor carries a
 * GUEST PC across every corpus body/block transfer. The composition root may
 * install ONE read-only callback receiving that anchor PC; it MUST NOT write
 * guest state, registers, T_CONTEXTs or queues (lane instrument law: same
 * class as the evrt P-1 census installed directly above the residency hook).
 * NULL (default, every pre-existing binary/suite/unarmed leg): ONE static
 * load + branch per charge site, zero behaviour change. Installed AFTER the
 * residency check so any fetch-refill exception nesting composes exactly as
 * before (the observer never raises). */
void ijim_exec_set_blk_observer(void (*obs)(uint32_t guest_pc));

/* ---- [fhFH299 poisonWriterFH299] COMPANION OBSERVATION SLOTS ---------------
 * Two NULL-defaulted read-only fnptrs, deliberately INDEPENDENT of the
 * single-owner slots governed by the csCS283 REFUSE-double-arm law, so a
 * byte-store class-splitter leg can coexist with any blk-observer/subword
 * holder without displacing its witness stream:
 *   (a) subword-store-watch B slot: fires at the SAME slot_commit point and
 *       under the same dirty-commit law as the clCL275 subword watcher (H16/B8
 *       widths ONLY), one extra independent fnptr check. This is the missing
 *       BYTE-STORE observation class named by eatenDispatchFG298 §4 locus 4:
 *       emitted bodies lower SB/SH as MEM_B/MEM_H lvalue assignments whose
 *       only chokepoint is this proxy-slot commit; before CL275 added the A
 *       slot they were structurally invisible to every W32 witness.
 *   (b) charge-(N,PC) observer: receives BOTH arguments of
 *       ijim_cpu_block_charge(n_insns, guest_pc). The existing blk observer
 *       drops n_insns, which makes registry-except entries into an internal
 *       body indistinguishable from main-body pass-throughs of the same PC
 *       (eatenDispatchFG298 §2 bucket trail blindness). Pure observation;
 *       NEVER raises. Unarmed cost: ONE static load + branch per site
 *       (same discipline as every sibling seam above). */
void ijim_exec_set_subword_store_watch_b(
    void (*fn)(uint32_t addr32, uint32_t value, unsigned width_bits));
void ijim_exec_set_charge_n_observer(void (*obs)(uint32_t guest_pc,
                                                 uint32_t n_insns));

/* ---- [fkFK302 staleRaResumeFK302] charge-(N,PC) companion C slot ----------
 * Independent fnptr (same FH-precedent pattern: read-only, NULL by default,
 * one static load + branch unarmed) so a MusyX resume-class census leg rides
 * the SAME corpus-wide body-head chokepoint while IJIM_DBG_FHPOISON holds the
 * B slot on the same armed leg. Never raises, never writes state.           */
void ijim_exec_set_charge_n_observer_c(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [foFO306 mailChoreoFO306] charge-(N,PC) companion D slot -------------
 * Third independent fnptr on the corpus-wide body-head chokepoint (FK C-slot
 * precedent, same NULL-defaulted read-only law): mailChoreoFO306 rides it for
 * poster-attribution anchors INSIDE sync_release/sync_acquire/os_event_
 * message_post/os_set_event_mesg/vi-mode/engine-task bodies — PCs OUTSIDE the
 * committed fe_blk_obs range guard, so they cannot ride the FE bucket switch.
 * Never raises, never writes state. Unarmed cost: ONE static load+branch.  */
void ijim_exec_set_charge_n_observer_d(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [fpFP307 chapterEntryFP307] charge-(N,PC) companion E slot ----------
 * Fourth independent fnptr on the corpus-wide body-head chokepoint (FH A /
 * FK C / FO D precedent, identical NULL-defaulted read-only law): this lane
 * rides it for a WINDOWED ANCHOR-HIT CENSUS over the frontend-chapter entry
 * chain (engine_game_main -> present_mempak_boot_screen -> frontend_canvas_
 * init -> level_load_core_dispatch -> vi_mode_reinit_with_coldtbl) plus its
 * loader and spawner neighbours. WHY the anchor chokepoint and not a routing-
 * seam entry watch: mountChainEB293's NESTED-ENTRY BLIND SPOT law says plain-
 * jal nesting inside one green slice is invisible to scheduler-entry censuses,
 * while EVERY emitted region of every compiled body — main-text AND overlay-
 * archive bodies AND their cu17 alias copies — bills here by construction
 * ([ax237-blkchg]). That makes an extent-wide anchor census EXECUTION-GRADE
 * absence proof (declared grade: execution, not memory-write), which is what
 * mailChoreoFO306 §6 TOP_RISK asked for over [0x40016F78..0x40017144].
 * Never raises, never writes state. Unarmed cost: ONE static load + branch. */
void ijim_exec_set_charge_n_observer_e(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [fqFQ308 engineBootstrapFQ308] charge-(N,PC) companion G slot -------
 * Fifth independent fnptr on the corpus-wide body-head chokepoint (FH A /
 * FK C / FO D / FP E precedent, identical NULL-defaulted read-only law):
 * this lane rides it for per-thread execution bands answering the
 * engine-bootstrap knot — WHAT regions AF2E8 executed between its single
 * engine_game_main prologue arrival and its terminal park, and whether
 * thread_entry_loop_11 ever executed again after spawning task #3
 * (chapterEntryFP307 §7 residual-detail question, mountChainEB293 frame-
 * ladder attribution upgrade to execution grade). Never raises, never
 * writes state. Unarmed cost: ONE static load + branch.                    */
void ijim_exec_set_charge_n_observer_g(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [frFR309 vanishedThreadFR309] charge-(N,PC) companion H slot ---------
 * Sixth independent fnptr on the corpus-wide body-head chokepoint (FH A /
 * FK C / FO D / FP E / FQ G precedent, identical NULL-defaulted read-only
 * law): this lane rides it for the priced runq-walk adjudication of the
 * VANISHED thread_entry_loop_11 (tcb 0x4004D3A0) at its own osStartThread
 * handoff (engineBootstrapFQ308 §6 PRICED RECIPE): tick-pinned block witness
 * over [10,218,600..10,222,000], start-thread preempt-arm decision capture,
 * and per-dispatch __osRunQueue chain membership rows. Never raises, never
 * writes state. Unarmed cost: ONE static load + branch.                     */
void ijim_exec_set_charge_n_observer_h(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [fsFS310 levelLoadDriverFS310] charge-(N,PC) companion I slot --------
 * Seventh independent fnptr on the corpus-wide body-head charge chokepoint
 * (FH A / FK C / FO D / FP E / FQ G / FR H precedent, identical NULL-defaulted
 * read-only law): this lane rides it for the vanishedThreadFR309 §8 PRICED
 * RECIPE — name the post-beat-7 PROGRESSION OWNER that must drive
 * level_load_core_dispatch through the task#3 chain: head-charge census on
 * level_load_core_dispatch (0x400363CC), both priced overlay caller routes
 * (scene_boot_march region-head 0x41000B80 owning jal@0x41000B94 — carrier
 * re-derived from THIS tree's charge inventory per FP region-granularity law;
 * frontend_canvas_init carrier 0x4109815C == its own jal site), the task#3
 * handler-table jalr multiset @L_40036E40 (three alias emitters share the
 * head; the tap bills the semantic retirement once), and the
 * engine_task_alloc/start ladder past #3 with TCB identities. Never raises,
 * never writes state. Unarmed cost: ONE static load + branch.               */
void ijim_exec_set_charge_n_observer_i(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [gbGB319 lapOneTraceGB319] AF2E8 LAP-1 PC-WINDOW TRACE SLOT -----------
 * Independent J-slot (FH A / FK C / FO D / FP E / FQ G / FR H / FS I precedent
 * verbatim): NULL-defaulted read-only observer on the corpus-wide body-head
 * charge chokepoint, never raises, never writes state. This lane rides it as
 * the ORCHESTRATOR-AUTHORIZED fix-prerequisite single narrow diagnostic family
 * (gfxRelaunchGA318 §7 T1 tier) to capture presentation-thread 0x800AF2E8's
 * ordered executed-block stream inside a tick window plus alias-immune extent
 * censuses over the dl_frame_seal district and task-server bodies. Unarmed
 * cost: ONE static load + branch.                                            */
void ijim_exec_set_charge_n_observer_j(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [gcGC320 e10AccountingGC320] charge-(N,PC) companion K slot ---------
 * Eighth independent fnptr on the corpus-wide body-head charge chokepoint
 * (FH A / FK C / FO D / FP E / FQ G / FR H / FS I / GB J precedent chain
 * verbatim, identical NULL-defaulted read-only law): this lane rides it for
 * the E10 wake-handoff accounting trial — libultra entry taps (sync_acquire/
 * sync_release/suspend_park/enqueue-yield/dispatch/restore-island/osStartThread
 * heads with live a0/a1/k0 attribution), charged-block provenance for store/
 * load row joins, and the island's INCOMING-TCB base ($k0 at 0x4003CE94).
 * Never raises, never writes state. Unarmed cost: ONE static load + branch. */
void ijim_exec_set_charge_n_observer_k(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));
/* [musyxLockMC382] INDEPENDENT L-SLOT (see ijim_exec_mem.c law comment):
 * read-only audio/lockout body-entry census; NULL when unarmed.            */
void ijim_exec_set_charge_n_observer_l(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));
/* [readyPreemptRB392] INDEPENDENT M-SLOT (see ijim_exec_mem.c law comment):
 * read-only interrupt-return preemption epilogue-chain census (interrupt
 * service -> priority compare -> enqueue/prepend -> dispatch -> restore
 * island -> ERET bodies); NULL when unarmed, one static load + branch.   */
void ijim_exec_set_charge_n_observer_m(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [callerCadenceLO452] INDEPENDENT N-SLOT ------------------------------
 * Ninth independent read-only fnptr on the corpus-wide body-head charge
 * chokepoint (FH A / FK C / FO D / FP E / .. / RB M precedent chain, identical
 * NULL-defaulted law): callerCadenceLO452 rides it for the finisher-caller
 * cadence census — frame_post_seal_gc entry (0x4000AAB4) with $ra caller
 * attribution, dl_frame_seal entry, the twelve overlay-space caller bodies
 * named by lo_caller_census.py (overlay-archive bills here per FP307/ax237
 * law), os_thread_suspend_park (0x4003CCEC) queue identity ($a0) for the
 * presentation tcb, recv wake-reentry (0x40040948), viMgrMain ticket body and
 * vi_slot_claim_dispatch samplers. Never raises, never writes state.
 * Unarmed cost: ONE static load + branch per charge site.                    */
void ijim_exec_set_charge_n_observer_n(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [lateWindowOY463] INDEPENDENT O-SLOT ---------------------------------
 * Tenth independent read-only fnptr on the corpus-wide body-head charge
 * chokepoint (FH A / FK C / FO D / FP E / FQ G / FR H / FS I / GB J / GC K /
 * MC L / RB M / LO N precedent chain, identical NULL-defaulted law):
 * lateWindowOY463 rides it for the frontend mode-transition handoff census —
 * boot-presentation driver heads past the mempak-screen episode
 * (present_lucasarts_logo 0x410A1860, present_title_artwork_menu 0x4109A480,
 * attract/intro/fade case bodies of the engine_game_main jump table at
 * RAM-staged 0x40044C08), loop-pass proxy anchors (dc0_retry_wait,
 * get_frame_delta_time, pad_records_pump, sprintf, heap_free, texture
 * loader), claim-clock gate-cell samples, and a tick-banded AF charge-
 * district histogram with periodic flushes (wall-death-safe). Never raises,
 * never writes state. Unarmed cost: ONE static load + branch per charge site. */
void ijim_exec_set_charge_n_observer_o(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [driveSlotTableDR475] INDEPENDENT P-SLOT ---------------------------
 * Eleventh independent read-only fnptr on the corpus-wide body-head charge
 * chokepoint (FH A / FK C / FO D / FP E / FQ G / FR H / FS I / GB J / GC K /
 * MC L / RB M / LO N / OY O precedent chain, identical NULL-defaulted law):
 * driveSlotTableDR475 rides it for the drive/mount DMA issuance-and-
 * completion adjudication — the ROM drive slot table (g_data_40054DF0 reply
 * ring + g_data_40054ED0 completion ring, eight OSMesgQueues each), the
 * staging arrays (tbl_slot_w_40054FC0 / 40054FE0 / 40055000 / 40055020 /
 * 40055040 / 40055060), the allocator semaphore ro_w_40054FA0, the
 * libultra osRecvMesg(0x400408E0)/osSendMesg(0x40040A80)/osJamMesg
 * (0x4003D480) park-and-release seam, the __osPiRawStartDma GO site
 * (0x400407A0) and the drive worker bodies that pair them. Never raises,
 * never writes state. Unarmed cost: ONE static load + branch per charge
 * site. Rows STDERR ONLY; stdout XNORM byte-inert.                        */
void ijim_exec_set_charge_n_observer_p(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [gfxFeedStarveVE496] INDEPENDENT Q-SLOT SUBWORD-STORE WITNESS ------
 * FH B-slot precedent (see ijim_exec_set_subword_store_watch_b): a second,
 * independent fnptr on the SAME dirty H16/B8 slot_commit point, NULL by
 * default, read-only, never raises. Reserved for the display-list FEED
 * gate-chain census so this leg never contends with an FH/XN B-slot holder.
 * Unarmed cost: ONE static load + branch per subword commit.              */
void ijim_exec_set_subword_store_watch_q(
    void (*fn)(uint32_t addr32, uint32_t value, unsigned width_bits));

/* ---- [gfxFeedStarveVE496] INDEPENDENT Q-SLOT CHARGE OBSERVER ------------
 * LO N-slot / OY O-slot / DR P-slot precedent chain: read-only anchor
 * census over the display-list FEED gate chain. NULL by default, never
 * raises, never writes state. Unarmed cost: ONE static load + branch.     */
void ijim_exec_set_charge_n_observer_q(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [feedGateHeadsVG501] INDEPENDENT R-SLOT COMMITTED-WORD WITNESS -----
 * VE Q-slot subword precedent (ijim_exec_set_subword_store_watch_q) crossed
 * with the instrTapQO426 host-return-address identity channel, specialised
 * for the DL PARITY-HEAD WORD cells (dl_parity_head_tbl_w_4004d588[0]/[1])
 * and the adjacent dl_capacity_watermark.  The VE lane proved the FEED stops
 * at gate G-B1 (`head[coldtbl.parity] == 0`) but disclosed (§6.4) that the
 * head words themselves were NEVER WRITE-WATCHED, so "never inserted" vs
 * "zeroed after insert" stayed unresolved.  This seam answers it at byte-
 * commit grade: it fires at EVERY committed 32-bit store whose address falls
 * inside a caller-declared inclusive range and carries
 *   old_value  = the word as it stood IMMEDIATELY BEFORE the store landed,
 *   new_value  = the word as it stands immediately after,
 *   caller_ra  = the HOST return address of the emitted
 *                `ijim_exec_st32(...)` call site, addr2line-resolvable to
 *                the generator's own `// 0xXXXXXXXX: mnemonic` receipt line
 *                (the exact guest instruction), exactly as QO426 uses it.
 *
 * WHY old_value NEEDS A READ AND CANNOT BE A SHADOW.  The W32 slot path does
 * carry its pre-image (`s->loaded`), but the DIRECT st32 path — which is the
 * path EVERY corpus `sw` takes (gen/recomp emits
 * `ijim_exec_st32((ctx->rN)+(off), ctx->rM)`) — commits straight to the
 * bus with no pre-image at all.  A witness-side shadow would be stale after
 * any write this seam does not see (subword store, DMA landing).  So the
 * pre-image is taken by a real bus read, gated by the arm-time range so the
 * unarmed hot path pays NOTHING beyond the one static load + branch, and the
 * armed hot path pays one read only for stores inside the lane's own window.
 * The read is placed AFTER the pending-slot flush, so a live W8/W16 proxy of
 * the same word has already committed and the pre-image is the true current
 * value rather than a stale RAM image.
 *
 * Contract: read-only, never raises, never writes guest state, never moves a
 * tick or a wake order.  NULL default = uninstalled.  The range is supplied
 * at arm time so no lane-specific address constant is baked into exec_core;
 * `hi - lo` is capped at 64 bytes by the setter (fail-closed: a wider
 * request installs NOTHING rather than silently widening the hot path). */
typedef void (*ijim_exec_committed_word_fn)(uint32_t addr32, uint32_t old_value,
                                          uint32_t new_value, void *caller_ra);
void ijim_exec_set_committed_word_watch_r(ijim_exec_committed_word_fn fn,
                                        uint32_t lo, uint32_t hi);

/* ---- [feedGateHeadsVG501] INDEPENDENT R-SLOT CHARGE OBSERVER ------------
 * LO N-slot / OY O-slot / DR P-slot / VE Q-slot precedent chain: read-only
 * anchor census that drives the head-cell witness heartbeat (a witness woken
 * only by head stores cannot report the ABSENCE of head stores, which is
 * precisely one of the two answers this lane must be able to give).  NULL by
 * default, never raises, never writes state.  Unarmed cost: ONE static load
 * + branch per charge site.                                               */
void ijim_exec_set_charge_n_observer_r(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [sealDriverReentryZJ504] INDEPENDENT S-SLOT CHARGE OBSERVER ---------
 * VG R-slot / VE Q-slot / LO N-slot precedent chain: read-only anchor census
 * over the BOOT-PRESENTATION SEAL-DRIVER re-entry contract — engine_game_main
 * driver sequence, the twelve seal-pump caller bodies, the LucasArts-logo
 * frame-loop head, and the drive-mount completion-wait park chain
 * (drive_mount_load -> drive_sync_wait_result -> sync_acquire ->
 * os_thread_suspend_park). NULL by default, never raises, never writes state.
 * Unarmed cost: ONE static load + branch per charge site.                   */
void ijim_exec_set_charge_n_observer_s(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [mgStarvedRecordOriginMG507] INDEPENDENT T-SLOT PAIR -----------------
 * ZJ S-slot / VG R-slot precedent chain, bought for ONE question: WHO authors
 * a dynamic heap record that a scene-graph transform consumer reads. The R-slot
 * geometry (three STATIC global cells) cannot be reused because this lane's
 * target is RUNTIME-ALLOCATED memory whose identity only exists live, so the
 * lane needs (a) the same committed-word grade over an arm-time-declared
 * dynamic span and (b) an anchor census over the consumer chain bodies.
 *
 * ijim_exec_set_committed_word_watch_t: identical contract to the R-slot above
 *   (fires per COMMITTED 32-bit store inside the inclusive [lo,hi] window with
 *   old_value pre-image and the emitted-call-site HOST return address; the W32
 *   proxy write-back path fires with caller_ra == NULL and is labelled SLOTWB
 *   by the witness; read-only, never raises, never writes state; setter is
 *   fail-closed on a silly range, `hi - lo` capped at 64 bytes).  Own fnptr so
 *   this leg never displaces the A-slot app_store_watch nor the R slot.
 * Unarmed cost: ONE static load + branch per committed word store.
 * ijim_exec_set_charge_n_observer_t: anchor census over the matrix-consumer
 *   chain body heads (thread_entry_loop_4 / its node-visit region /
 *   matrix_invert_scale_rsp_pack / mtx_inverse_3x3 / math_scalar_util_3 /
 *   dl_segment_begin).  NULL default, never raises, never writes state.
 * Unarmed cost: ONE static load + branch per charge site.                   */
typedef void (*ijim_exec_committed_word_fn_t)(uint32_t addr32,
                                              uint32_t old_value,
                                              uint32_t new_value,
                                              void *caller_ra);
void ijim_exec_set_committed_word_watch_t(ijim_exec_committed_word_fn_t fn,
                                          uint32_t lo, uint32_t hi);
void ijim_exec_set_charge_n_observer_t(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [instRecProducerIP556] INDEPENDENT W-SLOT + BB-SLOT ----------------
 * MG T-slot / VG R-slot / SZ V-slot precedent chain, bought for ONE question:
 * WHO writes the inst_rec instance-record header_offset field that the drive
 * worker later dequeues as 0x1752A0 (compressed-data midstream), and with what
 * value + host call-site.  W-slot = committed-word watch over the record-block
 * offset-field span (read-only, fail-closed 64-byte cap, canonical alias view
 * via ijim_ptr_normalize so all four guest views are covered).  BB-slot =
 * charge observer over the inst_rec record-author read sites (jal@0x40003FDC /
 * jal@0x400042E4) to dump {record, descriptor, dev, size} at the read.
 * NULL default, never raises, never writes state.  Unarmed cost: ONE static
 * load + branch per committed word store / per charge site.                  */
void ijim_exec_set_committed_word_watch_w(ijim_exec_committed_word_fn_t fn,
                                          uint32_t lo, uint32_t hi);
void ijim_exec_set_charge_n_observer_bb(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns));

/* ---- [degenerateComposeOriginRH511] INDEPENDENT U-SLOT -------------------
 * MG T-slot / ZJ S-slot / VG R-slot precedent chain, bought for ONE question:
 * WHY was the $sp+0xD0 compose operand of the scene-builder body
 * (attract_gear_logo_update / lifted duplicate resume_site_410A2798) degenerate
 * at the frame whose part transform died in mtx_inverse_3x3.  The observer
 * fires at the corpus's own block-charge heads of the BUILD path
 * (0x410A27A4 build-entry, 0x410A2864 post-fill_b, 0x410A2B10 post-build),
 * the per-slot COMPOSE (0x410A2ECC, where $a0=A/$a1=B are already final), the
 * slot-loop tail (0x410A2F14), and the dl_segment_begin TE4-gate join
 * (0x4000BD84) + DLSEG/TE4 body heads.  Read-only; NULL default, never
 * raises, never writes state.  Unarmed cost: ONE static load + branch per
 * charge site.                                                              */
void ijim_exec_set_charge_n_observer_u(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [scaleZeroOriginSZ521] INDEPENDENT V-SLOT --------------------------
 * MG T-slot / ZJ S-slot / VG R-slot / RH U-slot precedent chain, bought
 * for ONE question: WHO LAST WROTE guest global SCALE (0x4004D044, the
 * float the scene builder multiplies by BD8 to form the part-transform
 * scale) with 0.0f, and when, on the path where retail instead holds
 * 1/60 = 0x3C888889?  A committed-word watch over the 3-word window
 * 0x4004D040..0x4004D048 (SCALE plus its two neighbours, so a wider
 * store that swallows the cell cannot hide) with the PRE-IMAGE carried in
 * the row, exactly per the R-slot law:
 *
 *   void (*cb)(uint32_t addr, uint32_t old_value, uint32_t new_value,
 *              uint32_t caller_ra)
 *
 * WHY A COMMITTED-WATCH AND NOT A PRE-COMMIT / RAW STORE WATCH: the lane's
 * verdict is "the value IS in the RAM image at time T", so the row must
 * be emitted only AFTER the commit chain (a refused store raises and never
 * reports), and the old_value must be read AFTER any pending W8/W16 proxy
 * flush so it is the true current word, not a stale image.  Placement is
 * therefore byte-for-byte the R/T precedent: pre-image read after the
 * flush + alignment refusal, fire after the QO426 tap.
 *
 * RANGE TEST RUNS ON THE CANONICAL FORM (ijim_ptr_normalize), because the
 * guest presents the same cell through any of the four alias views; the
 * pre-image READ uses the RAW address so it reads exactly what the store
 * writes.  Window is arm-time validated: hi >= lo and (hi - lo) < 64
 * bytes, else the arm is REFUSED (fail-closed) — a runaway window over a
 * live corpus is the classic way this instrument becomes the slowdown.
 *
 * Unarmed cost: ONE static load + branch per direct 32-bit store.
 * NULL detaches.  This slot owns no state beyond its own window.
 */
typedef void (*ijim_exec_committed_word_fn_v)(uint32_t addr32,
                                             uint32_t old_value,
                                             uint32_t new_value,
                                             void *caller_ra);
void ijim_exec_set_committed_word_watch_v(ijim_exec_committed_word_fn_v fn,
                                         uint32_t lo, uint32_t hi);
/* [scaleZeroOriginSZ521] V-slot charge-anchor census observer (U-slot
 * precedent): read-only arrivals at the SCALE producer/consumer chain
 * heads.  NULL detaches. */
void ijim_exec_set_charge_n_observer_v(void (*obs)(uint32_t guest_pc,
                                                  uint32_t n_insns));

/* ---- [canvasReturnCC536] INDEPENDENT W-SLOT ------------------------------
 * Twelfth+ independent read-only fnptr on the corpus-wide body-head charge
 * chokepoint (FH A / FK C / FO D / FP E / FQ G / FR H / FS I / GB J / GC K /
 * MC L / RB M / LO N / OY O … SZ V precedent chain, identical NULL-defaulted
 * read-only law): canvasReturnCC536 rides it for the logo-loop skip-flag
 * CONJUNCT evaluation-time census — present_lucasarts_logo gate anchors
 * (0x410A1D78 pre-input-call per-iteration census carrying the live stack
 * slot [sp+0x2A8] value, 0x410A1D88 conjunct-1-pass path, 0x410A1D90
 * conjuncts-1+2-pass path, 0x410A1DB0 every-iteration join with skip-flag
 * transition sampling) plus the frontend_canvas_init ENTRY/EXIT pair heads
 * (0x41098020 body head, 0x410A18C0 caller re-entry holding raw $v0).
 * Never raises, never writes state. Unarmed cost: ONE static load + branch
 * per charge site.                                                          */
void ijim_exec_set_charge_n_observer_w(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [skipFlagMarchSF538] INDEPENDENT X-SLOT -----------------------------
 * Thirteenth independent read-only fnptr on the corpus-wide body-head charge
 * chokepoint (FH A / FK C / FO D / FP E / FQ G / FR H / FS I / GB J / GC K /
 * MC L / RB M / LO N / OY O / SZ V / CC W precedent chain, identical
 * NULL-defaulted read-only law): skipFlagMarchSF538 rides it for the logo-loop
 * skip-gate CONJUNCTION-PROGRESS ladder — exact-{pc,n_insns}-keyed counters at
 * the gate's three fallthrough points (C1-pass reach 0x410A1D88 n=2, C2-pass
 * reach 0x410A1D90 n=6, SKIP-WRITE block 0x410A1DA8 n=2 whose emitted body IS
 * `addiu $a0,1 ; sw $a0,0x2A0($sp)`) plus their continuation-replay fail-side
 * twins (same pcs with n=1), so a PRESSED leg can distinguish "press satisfied
 * C1" from replay noise that a pc-only key would conflate. Never raises,
 * never writes state. Unarmed cost: ONE static load + branch per charge
 * site.                                                                    */
void ijim_exec_set_charge_n_observer_x(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [attractSyncAM541] Y-SLOT presentation-thread spin-locus tap --------
 * Independent read-only fnptr on the corpus-wide body-head charge chokepoint
 * (SF538 X-slot / CC536 W-slot precedent chain).  Fires once per charged
 * region entry with (guest_pc, n_insns); the AM541 observer in src/app/main.c
 * filters on the running-thread getter to record which body-heads the VI-woken
 * presentation thread (tcb 0x800AF2E8) re-enters while it submits zero work.
 * NULL by default; never raises; never writes guest-visible state.  Unarmed
 * cost: ONE static load + branch per charge site.                          */
void ijim_exec_set_charge_n_observer_y(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [taskTeardownTT544] INDEPENDENT Z-SLOT ------------------------------
 * Twelfth independent read-only fnptr on the corpus-wide body-head charge
 * chokepoint (FH A / FK C / FO D / FP E / FQ G / FR H / FS I / GB J / GC K /
 * MC L / RB M / LO N / OY O / DR P / VE Q / SZ V / CC W / SF X / AM Y
 * precedent chain verbatim, identical NULL-defaulted law): taskTeardownTT544
 * rides it for the osDestroyThread(0x4003C5B0) decision-tree anatomy census —
 * {pc,n_insns}-keyed entries at the destroy-thread head (full target/state/
 * queue/self-target snapshot + host-pure ROM-leaf prediction), the two
 * internal walk loops (actq tlnext unlink head 0x4003C648; __osDequeueThread
 * next-family heads 0x40041E44/0x40041E58) as per-iteration SPIN detectors,
 * the branch-decision blocks (state-gate both sides, self-vs-not-self gate,
 * splice-found vs head-fast paths), dispatch-body entries, the restore-ints
 * completion block, and engine_task_destroy's post-jal continuation
 * (destroy-RETURNED proof). Never raises, never writes state. Unarmed cost:
 * ONE static load + branch per charge site.                                 */
void ijim_exec_set_charge_n_observer_z(void (*obs)(uint32_t guest_pc,
                                                   uint32_t n_insns));

/* ---- [aiVoicePumpAV545] INDEPENDENT AA-SLOT ------------------------------
 * Thirteenth independent read-only fnptr on the corpus-wide body-head charge
 * chokepoint (FH A / ... / SF X / AM Y / TT544 Z precedent chain verbatim,
 * identical NULL-defaulted law): aiVoicePumpAuditAV545 rides it for the
 * MusyX voice-completion pump anatomy census — {pc,n_insns}-keyed entries at
 * the era-dtor voice-idle poller pair (0x4002FD2C round head / 0x400256CC
 * per-slot predicate), musyx_mixer_update entry (0x40033E28 sole decrementer
 * liveness), audio daemon recv-loop head (0x400306E0 event-consumption
 * counter), osAiSetNextBuffer-family twin entry (0x4003AFB0 guest-side arm
 * ATTEMPT witness with $a0/$a1 capture) and the OSMesgQueue send/receive
 * twins (0x40040A80/0x400408E0 per-queue post/watch histogram with $a0 queue
 * identity). Never raises, never writes state. Unarmed cost: ONE static load
 * + branch per charge site.                                                 */
void ijim_exec_set_charge_n_observer_aa(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns));

/* ---- [driveSlotZeroAuditDS554] INDEPENDENT AB-SLOT charge-(N,PC) tap -----
 * Companion fnptr on the corpus-wide body-head charge chokepoint (FH A /
 * FK C / ... / DR P / AV AA precedent chain): NULL-defaulted read-only
 * observer. DS554 rides it for the heap/slot/caller provenance one-shot at
 * the garbage drive DMA plus heap_alloc/heap_free/drive_mount_load rings.
 * Never raises, never writes state. Unarmed cost: ONE static load + branch. */
void ijim_exec_set_charge_n_observer_ab(void (*obs)(uint32_t guest_pc,
                                                     uint32_t n_insns));

/* ---- [driveSlotReleaseArgWitnessDSRA748] INDEPENDENT AC-SLOT tap ---------
 * Companion fnptr on the corpus-wide body-head charge chokepoint (FH A /
 * FK C / ... / DR P / AV AA / DS AB precedent chain): NULL-defaulted
 * read-only observer. DSRA748 rides it for the drive mount/release
 * ARGUMENT witness: body heads of drive_mount_load @0x40004620,
 * drive_mount_release @0x400047A4 (the $a0 slot-index operand MWS725's
 * change-only rows cannot see), paired dispatcher guest_raw1_80001588 head
 * @0x40001588 and handle allocator guest_proc1_80003d08 head @0x40003D08.
 * Never raises, never writes state. Unarmed cost: ONE static load + branch. */
void ijim_exec_set_charge_n_observer_ac(void (*obs)(uint32_t guest_pc,
                                                     uint32_t n_insns));

/* ---- [titleMenuPadPumpCureTMP811] INDEPENDENT AD-SLOT tap -----------------
 * mq/wake/pad-pump per-event witness: libultra entry taps {sync_release
 * 0x40040A80, sync_acquire 0x400408E0, os_start_thread 0x40041B80,
 * osContStartReadData 0x4003BD60, osContGetReadData 0x4003BDEC,
 * osContStartQuery 0x4003BCB0, __osContGetInitData 0x4003C0F0, osViSetEvent
 * 0x40042900} + resume-site heads {loop_7 gate 0x40020E24, viMgr event
 * 0x40042634, musyx daemon 0x400306F0}. READ-ONLY: never raises, never
 * writes state, never wakes. Unarmed cost: ONE static load + branch.        */
void ijim_exec_set_charge_n_observer_ad(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns));
/* [titleDispatchPumpCureTDP818] AE-slot (tile-streamer flood-loop census). */
void ijim_exec_set_charge_n_observer_ae(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns));

/* [taskHostDispatchCureTHD819] INDEPENDENT AF-SLOT charge observer (header
 * law): PTAM pump-lap segment + dc0-token-head census. Observation only.  */
void ijim_exec_set_charge_n_observer_af(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns));

/* [allocWitnessAW AW1] INDEPENDENT AG-SLOT charge observer (law at the
 * allocwit_* block in src/app/main.c): env-gated (_DBG IJIM_ALLOCWIT) heap
 * allocator lifetime + inflate_flush destination witness keyed on body-head
 * entries. NULL-defaulted read-only tap; zero cost when unset. */
void ijim_exec_set_charge_n_observer_ag(void (*obs)(uint32_t guest_pc,
                                                    uint32_t n_insns));

/* ---- [instrTapQO426] NON-J-SLOT MEMORY-SITE TAP --------------------------
 * WHY THIS IS NOT ANOTHER CHARGE-N SLOT. Every slot above (A..M) is bound to
 * the corpus-wide body-head CHARGE chokepoint: it fires ONCE per charged
 * region, AT the region entry, with (guest_pc, n_insns). That geometry is
 * structurally blind to three things carrierPoisonMX420 needed and did not
 * get (its TOP_RISK: "zero cblift-interior rows despite 23 charge sites"):
 *   (i)  WHICH of the N memory reads inside a region produced a register
 *        value — the charge row predates all of them;
 *   (ii) any region whose ENTRY tick fell outside an armed window while its
 *        interior accesses are the events of interest;
 *   (iii) the interior of a callee reached through a host-recursion jal,
 *        where the parent region's charge is long spent.
 * The ONLY channel that sees the instant a word enters the guest register
 * file is the memory accessor itself. This seam fires at EVERY 32-bit load
 * answered by this module (proxy-slot fill AND the direct LD path) and at
 * EVERY committed 32-bit direct store, and carries the HOST RETURN ADDRESS
 * of the emitted call site — the same identity channel
 * ijim_exec_addr_watch_fn already uses for stores, now extended to loads.
 * The consumer resolves host_ra -> emitted source line -> the generator's
 * own `// 0xXXXXXXXX: mnemonic` receipt line, which is the exact guest
 * instruction. Register-only return laws (cblift's `addu $v0,$t0,$zero`)
 * then become PROVABLE by ABSENCE: if no load in the preceding region
 * returned the value, the transfer was pure register law.
 * Contract: read-only, never raises, never writes guest state, never changes
 * a tick or a wake order. NULL default = uninstalled. Unarmed cost: ONE
 * static load + branch at each of the three sites (load-fill, direct LD,
 * direct ST32) — identical discipline to the load watch above.            */
typedef void (*ijim_exec_mem_site_fn)(uint32_t addr32, uint32_t value,
                                      int is_direct_store, void *caller_ra);
void ijim_exec_set_mem_site_watch(ijim_exec_mem_site_fn fn);

/* [stackCorruptMqPointerSCMP734 scmp734PC] ALIGN-REFUSE SITE WITNESS (law in
 * ijim_exec_mem.c): fired at every alignment refusal BEFORE the raise with
 * the HOST return address of the emitted guest access; offline addr2line
 * resolves it to the generator's `// 0xXXXXXXXX:` receipt = the exact guest
 * PC of the faulting access. NULL default = uninstalled; refusal text, rc
 * and CP0 bookkeeping are UNCHANGED by this seam. */
typedef void (*ijim_exec_align_site_fn)(int is_store, uint32_t addr32,
                                        unsigned width, void *site_ra);
void ijim_exec_set_align_site_watch(ijim_exec_align_site_fn fn);

/* [perfRealtime] Fast-path control (opt-in from app composition root; defaults
 * OFF so all standalone exec_core / dev_hook_seam unit tests observe the exact
 * proxy-slot counters). */
void ijim_exec_fastmem_enable(int on);
void ijim_exec_fastmem_set_single_store_watch(uint32_t watch_pa, int single_only);
void ijim_exec_fastmem_refresh(void);
void ijim_exec_fastmem_tlb_invalidate(void);
void ijim_exec_fastmem_tlb_fill(uint32_t canon, uint32_t pa);
void ijim_exec_blkfast_set_anchor_active(int active);

/* ==== [guestProgressGPI896] read-only guest-progress census ================
 * Cumulative guest instructions / region-head blocks billed at
 * ijim_cpu_block_charge, armed by the dedicated sentinel IJIM_DBG_GPI896.
 * Read-only: no engine consumer, no behavioural knob. Exists so the DW393
 * anchor census's region-head blind spot (S2a "not executing" vs S2b
 * "executing below region-head granularity") becomes separable.
 * See the placement + read-only law at the definition site. */
uint64_t ijim_exec_gpi896_insn_total(void);
uint64_t ijim_exec_gpi896_block_total(void);
int      ijim_exec_gpi896_armed(void);
void ijim_exec_blkfast_set_evrt_active(int active);
void ijim_exec_blkfast_set_horizon_ticks(uint64_t ticks);
void ijim_exec_blkfast_set_clock_service_horizon(uint64_t *tick_ptr,
                                                 const uint64_t *wseq_ptr,
                                                 uint64_t next_tick,
                                                 uint64_t last_wseq);
void ijim_exec_blkchg_flush_quantum(void);

/* Dev-only checkpoint serialization of block-charge fractional tick carry +
 * fastmem/slot invariants. */
size_t ijim_exec_mem_ckpt_size(void);
int    ijim_exec_mem_ckpt_save(void *buf, size_t cap);
int    ijim_exec_mem_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_EXEC_MEM_H */
