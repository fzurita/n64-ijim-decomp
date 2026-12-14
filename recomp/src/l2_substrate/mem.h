/* ijim_v2 — L2 memory model: XOR-swizzled RDRAM + four alias views.
 *
 * N64 RDRAM is physically interleaved; the ISA-exact access pattern (as used by
 * the recomp generation contract, recompV2FeasibilityP0 §3b) is an XOR swizzle:
 *     byte access at physical p  -> backing index p ^ 3
 *     half  access at physical p -> backing index p ^ 2
 *     word  access at physical p -> backing index p      (unswizzled)
 * This is why the legacy load-time bulk byteswap (im_byteswap32) is both wrong
 * and unnecessary: the swizzle is an involution and width-consistent.
 *
 * The four N64 alias views (AGENTS.md alias-universe) resolve to ONE physical
 * range: KUSEG 0x00000000 / HANDLE 0x40000000 / CACHED 0x80000000 /
 * UNCACHED 0xA0000000. Stripping the 3-bit region tag (& 0x1FFFFFFF) maps all
 * four bases to 0, so the four views of base offset p all agree on physical p.
 *
 * The 0x41______ overlay window does NOT resolve by the base mask (it lands at
 * 16 MiB, outside the 8 MiB store) and is routed through the single TLB
 * translation interface in tlb.h — MEASURED-MODEL, R1 published (see
 * docs/RISK_REGISTER.md §R1).
 */
#ifndef IJIM_V2_MEM_H
#define IJIM_V2_MEM_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
/* [rl21] linkage guard ONLY (added for the C++ RDP backend consumers); zero
 * semantic change for every pre-existing all-C consumer. */
extern "C" {
#endif

/* 8 MiB RDRAM (Expansion Pak; osMemSize = 0x00800000 at guest 0x80000318). */
#define IJIM_RDRAM_SIZE 0x00800000u

typedef enum {
    IJIM_VIEW_KUSEG    = 0,  /* base 0x00000000 */
    IJIM_VIEW_HANDLE   = 1,  /* base 0x40000000  (canonical engine pointer form) */
    IJIM_VIEW_CACHED   = 2,  /* base 0x80000000  (KSEG0) */
    IJIM_VIEW_UNCACHED = 3,  /* base 0xA0000000  (KSEG1) */
    IJIM_VIEW_COUNT    = 4
} ijim_view_t;

/* Base address of each alias view. */
uint32_t ijim_view_base(ijim_view_t v);

/* Which alias view a virtual address belongs to (by top 3 bits). */
ijim_view_t ijim_view_of(uint32_t vaddr);

/* CANONICAL POINTER NORMALIZATION — THE single engine-wide pointer normalizer.
 *
 * R1 §3.4 measured that the two natural host representations of a guest pointer
 * DISAGREE on exactly the overlay window: the sign-extended-KSEG0 form
 * (0xffffffff81000000) aliases onto low RDRAM (PA 0x000000) while the raw-32
 * form (0x81000000) gives PA 0x01000000 — and neither is the TLB-mapped overlay
 * location (0x7e5000). This is the legacy project's single biggest recurring
 * trap, now with a measured instance.
 *
 * v2's canonical form is the KUSEG 0x4_______ handle form, which reaches the
 * overlay ONLY through the TLB table. Every engine pointer MUST pass through this
 * function before translation; ad-hoc casts are forbidden.
 *
 *   canonical = 0x40000000 | (raw & 0x1FFFFFFF)
 *
 * This collapses KUSEG/HANDLE/KSEG0/KSEG1 (and a sign-extended 64-bit value
 * truncated to 32) onto the one canonical form, so the sext-KSEG0 alias hazard
 * cannot occur: 0xffffffff81000000 -> 0x41000000 -> TLB -> 0x7e5000. */
/* [kbLeafChain329] B2 mechanism: `always_inline` on the pure per-access leaves.
 *
 * These helpers are 1-8-line pure functions that sit on EVERY guest memory
 * access and, in the shipping build recipe (default configure: CMAKE_BUILD_TYPE
 * = Debug => `-g` only, i.e. gcc default -O0; only gen/recomp/ijim_game.c
 * carries an -O2 source property), were being emitted as real out-of-line calls
 * even though they are `static inline`. gprofng-era attribution put the chain
 * at ~24.4 % of all host instructions, essentially all of it call/return and
 * argument-marshalling overhead around bodies of one to eight instructions.
 *
 * `always_inline` is the minimal structural cure: it forces the inline the
 * `static inline` keyword already asked for, at -O0 as well as -O2. Verified
 * against this exact toolchain before shipping:
 *   - a `static inline __attribute__((always_inline))` leaf is inlined at -O0
 *     (no `call` survives in the caller);
 *   - a non-static definition carrying the attribute is inlined at its IN-TU
 *     call sites AND still emits the external symbol, so every out-of-TU caller
 *     (os_sched / vi / ai / tests) links and behaves exactly as before;
 *   - no caller anywhere takes the address of any of these functions (rg-
 *     verified), which is the only shape that would make always_inline fail.
 *
 * Observable behavior is identical by construction: the bodies are unchanged,
 * pure, and side-effect-free; only the call boundary moves. */
__attribute__((always_inline)) static inline uint32_t ijim_ptr_normalize(uint32_t raw) {
    return 0x40000000u | (raw & 0x1FFFFFFFu);
}

/* Single physical RDRAM backing range. */
typedef struct {
    uint8_t *phys;     /* IJIM_RDRAM_SIZE bytes; the ONE physical range */
    uint32_t size;
} ijim_mem_t;

int  ijim_mem_init(ijim_mem_t *m);
void ijim_mem_free(ijim_mem_t *m);

/* Width-consistency index map (cured by lane isrTailJumpS16 [tj16]).
 * HISTORICAL BUG this replaces: byte idx was p^3 and half idx p^2 while the
 * word path placed BIG-ENDIAN words LINEARLY (put_be32/be32_at at identity
 * indices). Under that composition, for an aligned word W the four byte views
 * returned the INTRA-WORD REVERSED lanes of W: guest lw(A) saw 0x00040808
 * while guest lbu(A) saw 0x08 (measured live: __osIntOffTable[16] dispatch
 * read 0x08 instead of its canonical 0x00 and livelocked the ROM dispatcher
 * through SW2 slot 0x4003CB30; receipts ${IJIM_RUNS}/isrTailJump_runs/
 * tj16_pitbl_leg2.{out,err} + tj16_bisect_leg.out). The MIPS guest ISA fixes
 * byte addressing as LINEAR inside big-endian word fetches, and ground-truth
 * ares models RDRAM exactly that way: n64/rdram/rdram.hpp declares a plain
 * Word array and ares/memory/writable.hpp:55 stores data[address & mask]
 * with NO lane permutation anywhere on the N64 memory path. A storage
 * permutation applied IDENTICALLY to reads+writes is invisible self-
 * consistency (which is why every pre-existing same-width round-trip test
 * passed); what must hold is CROSS-WIDTH agreement, and only the identity
 * satisfies it against linear-BE word placement. Involution property kept
 * trivially true; signatures unchanged so no caller churn.
 * [kbLeafChain329] B2: always_inline (see the mechanism note at
 * ijim_ptr_normalize above) — these are identity-shaped one-instruction leaves
 * on every width-aware access; the call was pure overhead. */
__attribute__((always_inline)) static inline uint32_t ijim_swizzle_byte(uint32_t paddr) { return paddr; }
__attribute__((always_inline)) static inline uint32_t ijim_swizzle_half(uint32_t paddr) { return paddr; }
__attribute__((always_inline)) static inline uint32_t ijim_swizzle_word(uint32_t paddr) { return paddr; }

/* Translate a guest virtual address (any of the 4 views) to a physical offset in
 * the 8 MiB store. Returns 0 on success, -1 if out of range.
 * Base RDRAM resolves directly via the region-tag mask; the 0x41______ overlay
 * window routes through ijim_tlb_translate() (measured table, R1 published). */
int ijim_mem_translate(uint32_t vaddr, uint32_t *paddr_out);

/* Whether a virtual address lies OUTSIDE base RDRAM and therefore requires the
 * TLB path (mem.c:60 -> ijim_tlb_translate) to resolve. Pure predicate.
 * The region-tag mask lives HERE, in the memory layer, by design: device
 * modules must never re-derive it themselves — that is the chokepoint rule
 * enforced by the static scan in tests/test_pi.c ("chokepoint bypass scan"). */
static inline int ijim_mem_needs_tlb(uint32_t vaddr) {
    return ((ijim_ptr_normalize(vaddr) & 0x1FFFFFFFu) >= IJIM_RDRAM_SIZE);
}

/* Whether a mem instance is attached and backed. Lives HERE (memory layer) so
 * device modules never touch the backing-store pointer themselves — the same
 * chokepoint discipline as ijim_mem_needs_tlb. */
static inline int ijim_mem_ready(const ijim_mem_t *m) { return (m != NULL) && (m->phys != NULL); }

/* Swizzled width-aware accessors. width is implied by the call.
 * Return 0 on success, -1 on translation failure / misalignment / OOB. */
int ijim_mem_read8 (const ijim_mem_t *m, uint32_t vaddr, uint8_t  *out);
int ijim_mem_read16(const ijim_mem_t *m, uint32_t vaddr, uint16_t *out);
int ijim_mem_read32(const ijim_mem_t *m, uint32_t vaddr, uint32_t *out);
int ijim_mem_write8 (ijim_mem_t *m, uint32_t vaddr, uint8_t  v);
int ijim_mem_write16(ijim_mem_t *m, uint32_t vaddr, uint16_t v);
int ijim_mem_write32(ijim_mem_t *m, uint32_t vaddr, uint32_t v);

/* ---- OPTIONAL WRITE OBSERVER (lane tcbLinkPoisonS10) ----------------------
 * This file is THE single RDRAM write chokepoint: every guest-stream commit
 * (exec_core proxy slots + direct SD stores), every cart DMA, and every
 * host-side seeding store lands here. A diagnostic caller may observe EVERY
 * successful write with old+new value at ALL widths — strictly more complete
 * than exec_core's word-only store watch, which structurally cannot see
 * sub-word commits or non-guest writers. Default NULL = uninstalled: zero
 * behaviour change for every pre-existing binary/suite. Observation ONLY:
 * nothing here alters memory, ordering, or counters. The reported addr is the
 * alias-view address exactly as presented; consumers normalize themselves. */
typedef void (*ijim_mem_write_obs_fn)(uint32_t vaddr_view, unsigned width_bits,
                                      uint32_t old_masked, uint32_t new_val);
void ijim_mem_set_write_observer(ijim_mem_write_obs_fn fn);

#ifdef __cplusplus
}
#endif

#endif /* IJIM_V2_MEM_H */
