/* ijim_v2 — Phase-1b EXECUTION CORE: CP0 TLB ops (gap G4, over L2 tlb.c).
 *
 * Implements recomp_tlb_op with the fork-measured op enum (fork patch
 * N64Recomp-598ce208_ijim_dualregion.patch, emission
 * `0=tlbp, 1=tlbr, 2=tlbwi, 3=tlbwr`; measured census tlbp×3 tlbr×1 tlbwi×6
 * tlbwr×1 — hooks_spec seq 49 + hookSpecP1bPrepS1 §5).
 *
 * Entry math is cited from ~/git_repos/ares/ares/n64/cpu/tlb.cpp:96-107
 * (Entry::synchronize):
 *     pageMask = (pageMask & (0b101010101010 << 13)); pageMask |= pageMask>>1;
 *     globals        = global[0] && global[1];
 *     addressMaskHi  = ~(pageMask | 0x1fff);
 *     addressMaskLo  = (pageMask | 0x1fff) >> 1;
 *     addressSelect  = addressMaskLo + 1;
 *     virtualAddress = virtualAddress & addressMaskHi;
 * and the op semantics from interpreter-scc.cpp:323-375 (TLBP/TLBR/TLBWI/
 * TLBWR, including ares' silent out-of-range Index guards at :348/:354/:365).
 *
 * TWO TABLES, ONE TRUTH PATH:
 *   - ijim_tlb (l2_substrate/tlb.c) remains THE translation chokepoint: every
 *     commit is installed via ijim_tlb_commit() so ijim_tlb_translate() (and
 *     therefore all MEM_*) sees exactly the committed stream (R1 §3.3 policy:
 *     "the only portable policy is to replay the ordered TLBWI/TLBWR stream").
 *   - this module keeps the CP0-visible MIRROR (what TLBR reads back and what
 *     TLBP probes), because l2 tlb.c exposes no entry readback API and both
 *     files are outside this lane's write set. The mirror is only written by
 *     these ops and reset together with the L2 table by ijim_exec_init(), and
 *     commit parity is unit-asserted (ijim_tlb_valid_count() vs mirror count).
 *
 * TLBWR Random selection: ares uses HOST random() (interpreter-scc.cpp:305-
 * 308). Determinism law forbids that; declared divergence = round-robin
 * counter (see ijim_exec_cp0_random_index). Wired=0 fixed (reg6 unrouted, zero
 * measured writes).
 */
#ifndef IJIM_V2_EXEC_TLB_H
#define IJIM_V2_EXEC_TLB_H

#include <stddef.h>
#include <stdint.h>

/* Fork-measured op codes for recomp_tlb_op(ctx, op). */
#define IJIM_TLB_OP_TLBP  0
#define IJIM_TLB_OP_TLBR  1
#define IJIM_TLB_OP_TLBWI 2
#define IJIM_TLB_OP_TLBWR 3

/* Reset the CP0-visible mirror. The L2 translation table itself is reset by
 * ijim_exec_init() via ijim_tlb_reset(). */
void ijim_exec_tlb_mirror_reset(void);

/* Execute one CP0 TLB op. Flushes MEM_* proxy slots FIRST (an entry commit
 * can change translations; no stale proxy window may straddle it). Raises on
 * op outside {0,1,2,3}. */
void ijim_exec_tlb_op(int op);

/* Observability: per-op counters + commit parity data. */
uint64_t ijim_exec_tlb_op_count(int op);
uint64_t ijim_exec_tlb_mirror_valid_count(void);
void     ijim_exec_tlb_last_commit(uint32_t *index_out, uint32_t *va_hi_out,
                                   uint32_t *pa_lo_out, uint32_t *pa_hi_out,
                                   uint32_t *mask_hi_out);

/* Read one mirror slot (for TLBR round-trip assertions). Returns 0 if the
 * slot was never committed since reset. */
int ijim_exec_tlb_mirror_get(int idx, uint32_t *entry_hi_out, uint32_t *lo0_out,
                             uint32_t *lo1_out, uint32_t *page_mask_out);

/* [tlb64] _DBG forensic attribution seam (IJIM_DBG_TLBWIT class ONLY): the
 * contract ctx carries NO live guest pc (ijim_recomp_contract.h:346-359), so
 * hooks records the HOST return address of the emitted corpus body that
 * executed the op. Offline symbolization via `nm` + the printed anchor gives
 * the exact ROM site (corpus bodies are named after their guest vaddr, e.g.
 * guest_proc4_80000f08 = the pager's tlbwi @0x40000F34). Pure observation:
 * the value is only consumed by witness prints; zero behavioural effect. */
void ijim_exec_tlb_note_caller(void *ra);

/* ---- [drawCensusTG360] RANDOM-DRAW CENSUS GATE (randomSeamRL352 §C rank-1) --
 * Observation-only ledger riding the SAME _DBG arm class as TLBWIT
 * (IJIM_DBG_TLBWIT; zero new sentinels). One stderr row per tlbwi/tlbwr COMMIT
 * at the commit choke point ({victim_index tick entryhi-class page-size-class
 * last-tlbp-answer evicted-slot-class running draw-signature}) plus a
 * done-phase one-line DRAW-SIG summary emitted from main()'s readout cluster.
 * Makes each world's TLB lottery a RECEIVED FACT in every era/cert ledger
 * instead of a hidden variable. Zero writes, zero stdout, zero behavior. */

/* Cumulative FNV-1a-64 over the SEQUENCE of random-draw (tlbwr) victim
 * indices since reset (offset basis if no draws yet). Order-sensitive; the
 * same value is echoed per-census-row as dsig_run and in the DRAW-SIG line.
 * Formalizes what caught RL's poison-default binaries: a build whose Random
 * law differs cannot reproduce the banked draw signature. */
uint64_t ijim_exec_tlb_draw_signature(void);

/* Done-phase one-liner (stderr ONLY, armed-class gated, EVEN AT ZERO counts —
 * absence-proof doctrine). No-op when disarmed. */
void     ijim_exec_tlb_emit_draw_summary(void);

/* Dev-only checkpoint serialization of the CP0 TLB mirror + counters. */
size_t   ijim_exec_tlb_ckpt_size(void);
int      ijim_exec_tlb_ckpt_save(void *buf, size_t cap);
int      ijim_exec_tlb_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_EXEC_TLB_H */
