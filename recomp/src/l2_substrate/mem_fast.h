/* ijim_v2 — L2 memory model: THE HOT-PATH (always_inline) ACCESSOR LAYER.
 *
 * [perfAccessorInlineKKC330] C1. Lane KK-C rank-1 deliverable.
 *
 * WHY THIS FILE EXISTS
 * -------------------
 * Wave A (`perfBasementKK328`) found the era#25 throughput basement in the host
 * memory-access substrate, and wave B (`perfLeafChainKKB329`) killed the five-leaf
 * translation chain under it (`ijim_ptr_normalize` / `ijim_swizzle_*` /
 * `be{16,32}_at` / `put_be{16,32}`) with `always_inline` on the existing
 * definitions. What wave B deliberately did NOT do was cross the TU boundary:
 * its `ijim_mem_translate_impl` is `static inline always_inline` INSIDE
 * `mem.c`, so the fold stops at `mem.c`'s own width accessors. Every call from
 * `src/exec_core/ijim_exec_mem.c` (`slot_fill`, `ijim_exec_ld32`,
 * `ijim_exec_st32`, `slot_commit`) still paid a real out-of-line
 * `call`/`ret` plus argument marshalling around a body that is now itself fully
 * inlined. The wave-B post-fix ranking left exactly that residue as rank 1 for
 * this lane:
 *
 *   exec-core per-access dispatch above the leaves  ~14.8 %
 *     slot_fill 6.40 % + ijim_mem_read32 5.51 % + ijim_exec_ld32 2.84 %
 *
 * THE MECHANISM (identical to wave B's B2, one level up)
 * ----------------------------------------------------
 * The accessor BODY moves verbatim into a `static inline
 * __attribute__((always_inline))` function named `*_impl` in THIS header, and
 * the public symbol stays a thin wrapper in `mem.c`:
 *
 *     int ijim_mem_read32(...)  { return ijim_mem_read32_impl(...); }
 *
 * That keeps EVERY out-of-TU consumer working with zero source change:
 * `main.c`, `pi.c`, `si.c`, the RDP backend smoke/self-test TUs and the ctest
 * suites all still link and call the same external `ijim_mem_read32`. The hot
 * exec-core callers are the only ones retargeted to `*_impl`, and they are the
 * ones the attribute is for.
 *
 * TOOLCHAIN PROPERTIES RELIED ON (re-proven for this lane, see the impl doc;
 * the same three properties wave B proved before shipping B2):
 *   1. `static inline __attribute__((always_inline))` IS folded at `-O0` —
 *      the shipping flavor is `CMAKE_BUILD_TYPE=Debug` => `-g` only, i.e. gcc
 *      default `-O0`, where plain `inline` is a hint the compiler ignores;
 *   2. a non-static definition that CALLS an always_inline leaf still emits its
 *      own external symbol, so the chokepoint symbol survives the fold;
 *   3. no caller anywhere takes the ADDRESS of any of these functions
 *      (`rg '&ijim_mem_(read|write)(32|16|8)\b'` -> empty), which is the only
 *      shape that makes `always_inline` fail. The failure mode is therefore
 *      LINK-TIME LOUD (undefined symbol / attribute diagnostic), never a
 *      silent runtime difference.
 *
 * BEHAVIOR IDENTITY
 * -----------------
 * Every body in this file is byte-for-byte the pre-existing `mem.c` body. The
 * read accessors are pure (no observer, no counter, no side effect beyond
 * `*out`), so folding the call boundary cannot move a guest byte, a tick or a
 * wake order. The WRITE accessors are NOT included here: they dispatch the
 * optional RDRAM write observer `g_wobs`, a `mem.c` file-static that is the
 * tcbLinkPoisonS10 chokepoint contract. Inlining them would require exporting
 * that observer variable, i.e. widening the chokepoint's public surface — see
 * the C1 rejection receipt in `docs/perfAccessorInlineKKC330_impl_*.md`.
 */
#ifndef IJIM_V2_MEM_FAST_H
#define IJIM_V2_MEM_FAST_H

#include "l2_substrate/mem.h"
#include "l2_substrate/tlb.h"
#include "l2_substrate/ijim_memwatch.h" /* [mwsMWS725] inert word-watch guards */
#include <string.h>

/* [perfRealtime] UNIFIED HOST-WORD (XOR-3 / XOR-2) RDRAM LAYOUT (LE hosts):
 * Physical RDRAM `m->phys` (already 64 KiB-aligned) stores each 32-bit guest
 * word in host-native 32-bit order — matching paraLLEl-RDP's native RDRAM
 * layout and N64ModernRuntime verbatim:
 *   - 32-bit word at 4-aligned PA p:  *(uint32_t *)(phys + p)       (0 swaps)
 *   - 16-bit half at 2-aligned PA p:  *(uint16_t *)(phys + (p ^ 2)) (0 swaps)
 *   -  8-bit byte at PA p:            phys[p ^ 3]                   (0 swaps)
 * Cross-width MIPS big-endian linearity holds identically: storing 0x00040808
 * at aligned A places bytes {0x08,0x08,0x04,0x00} in LE memory so read8(A+0..3)
 * via (A+k)^3 returns {0x00,0x04,0x08,0x08} and read16(A+0/A+2) via (A+k)^2
 * returns {0x0004,0x0808}. And because m->phys IS already in paraLLEl-RDP's
 * native u32 word format, rdp_be_impl passes m->phys directly to
 * CommandProcessor with ZERO 8 MiB bswap mirror copies or writeback scans. */
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define IJIM_MEM_HOST_WORD_ORDER 1
#else
#define IJIM_MEM_HOST_WORD_ORDER 0
#endif

__attribute__((always_inline)) static inline uint8_t *ijim_mem_phys_fast_base(
        const ijim_mem_t *m) {
    return m ? m->phys : NULL;
}

__attribute__((always_inline)) static inline uint16_t ijim_mem_be16_at(const uint8_t *b) {
    return (uint16_t)(((uint16_t)b[0] << 8) | (uint16_t)b[1]);
}
__attribute__((always_inline)) static inline uint32_t ijim_mem_be32_at(const uint8_t *b) {
    return ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) |
           ((uint32_t)b[2] << 8)  | (uint32_t)b[3];
}
__attribute__((always_inline)) static inline void ijim_mem_put_be16(uint8_t *b, uint16_t v) {
    b[0] = (uint8_t)(v >> 8); b[1] = (uint8_t)(v & 0xFFu);
}
__attribute__((always_inline)) static inline void ijim_mem_put_be32(uint8_t *b, uint32_t v) {
    b[0] = (uint8_t)(v >> 24); b[1] = (uint8_t)(v >> 16);
    b[2] = (uint8_t)(v >> 8);  b[3] = (uint8_t)(v & 0xFFu);
}

__attribute__((always_inline)) static inline uint16_t ijim_mem_load16_raw(const uint8_t *base, uint32_t p) {
#if IJIM_MEM_HOST_WORD_ORDER
    uint16_t val;
    memcpy(&val, base + (p ^ 2u), 2u);
    return val;
#else
    return ijim_mem_be16_at(base + p);
#endif
}
__attribute__((always_inline)) static inline uint32_t ijim_mem_load32_raw(const uint8_t *base, uint32_t p) {
#if IJIM_MEM_HOST_WORD_ORDER
    uint32_t val;
    memcpy(&val, base + p, 4u);
    return val;
#else
    return ijim_mem_be32_at(base + p);
#endif
}
__attribute__((always_inline)) static inline void ijim_mem_store16_raw(uint8_t *base, uint32_t p, uint16_t v) {
#if IJIM_MEM_HOST_WORD_ORDER
    memcpy(base + (p ^ 2u), &v, 2u);
#else
    ijim_mem_put_be16(base + p, v);
#endif
}
__attribute__((always_inline)) static inline void ijim_mem_store32_raw(uint8_t *base, uint32_t p, uint32_t v) {
#if IJIM_MEM_HOST_WORD_ORDER
    memcpy(base + p, &v, 4u);
#else
    ijim_mem_put_be32(base + p, v);
#endif
}
__attribute__((always_inline)) static inline uint32_t ijim_mem_byte_off(uint32_t p) {
#if IJIM_MEM_HOST_WORD_ORDER
    return p ^ 3u;
#else
    return p;
#endif
}

/* [kbLeafChain329] B2: the translation leaf. Its hot callers are the six
 * width-aware accessors; `always_inline` folds the call into them at
 * -O0 while the external symbol is still emitted, so the out-of-TU consumers of
 * this chokepoint (os_sched walker admission, vi/ai origin resolution, tests)
 * keep calling the same external function with the same behavior. The body is
 * byte-for-byte the pre-existing one.
 * [kkAccessorInline330] C1: the impl itself now lives in this header so the
 * width-accessor impls below can fold it in exec_core's TU too. The public
 * `ijim_mem_translate` wrapper stays in mem.c. */
__attribute__((always_inline)) static inline int ijim_mem_translate_impl(
        uint32_t vaddr, uint32_t *paddr_out) {
    if (!paddr_out) return -1;
    /* Normalize to the canonical KUSEG 0x4_______ form first (R1 §3.4: the
     * sext-KSEG0 vs raw-32 forms disagree on the overlay; one normalizer kills
     * the alias). All four alias views collapse to the same canonical address. */
    uint32_t canon = ijim_ptr_normalize(vaddr);
    uint32_t off = canon & 0x1FFFFFFFu;
    if (off < IJIM_RDRAM_SIZE) {
        *paddr_out = off;
        return 0;
    }
    /* Outside base RDRAM (the 0x41______ overlay window): route through the
     * single TLB translation interface (measured table, R1 published). */
    return ijim_tlb_translate(canon, paddr_out);
}

/* --- C1: the width-aware READ accessors, bodies verbatim from mem.c --------
 * Public symbols `ijim_mem_read8/16/32` remain in mem.c as thin wrappers over
 * these, so every out-of-TU caller and every test is untouched. The exec-core
 * hot callers (slot_fill / ijim_exec_ld32) call the `*_impl` names directly,
 * which is what makes the attribute pay: at -O0 the call, the prologue/epilogue
 * and the argument marshalling all disappear into the caller. */

__attribute__((always_inline)) static inline int ijim_mem_read8_impl(
        const ijim_mem_t *m, uint32_t vaddr, uint8_t *out) {
    if (!m || !m->phys || !out) return -1;
    uint32_t p;
    if (ijim_mem_translate_impl(vaddr, &p) != 0) return -1;
    uint32_t idx = ijim_swizzle_byte(p);
    if (idx >= m->size) return -1;
    *out = m->phys[ijim_mem_byte_off(idx)];
    return 0;
}

__attribute__((always_inline)) static inline int ijim_mem_read16_impl(
        const ijim_mem_t *m, uint32_t vaddr, uint16_t *out) {
    if (!m || !m->phys || !out) return -1;
    if ((vaddr & 1u) != 0u) return -1;            /* half must be 2-aligned */
    uint32_t p;
    if (ijim_mem_translate_impl(vaddr, &p) != 0) return -1;
    uint32_t idx = ijim_swizzle_half(p);
    if (idx + 2u > m->size) return -1;
    *out = ijim_mem_load16_raw(m->phys, idx);
    return 0;
}

__attribute__((always_inline)) static inline int ijim_mem_read32_impl(
        const ijim_mem_t *m, uint32_t vaddr, uint32_t *out) {
    if (!m || !m->phys || !out) return -1;
    if ((vaddr & 3u) != 0u) return -1;            /* word must be 4-aligned */
    uint32_t p;
    if (ijim_mem_translate_impl(vaddr, &p) != 0) return -1;
    uint32_t idx = ijim_swizzle_word(p);
    if (idx + 4u > m->size) return -1;
    *out = ijim_mem_load32_raw(m->phys, idx);
    return 0;
}

/* --- C1b: the width-aware WRITE accessors ----------------------------------
 * [perfAccessorInlineKKC330] The write bodies move verbatim here too. The one
 * structural difference from the reads is the OPTIONAL RDRAM write observer
 * (lane tcbLinkPoisonS10): the body dispatches `g_wobs`, which used to be a
 * `mem.c` file-static. To fold a write into another TU the observer has to be
 * reachable, so the storage moves to a single external definition
 * `ijim_mem_write_observer` (mem.c) with the SAME setter and the SAME call
 * site, in the SAME position relative to the store:
 *
 *   old value read -> observer(old,new) -> store
 *
 * The S10 observation contract ("every successful write observed with old+new
 * at ALL widths, synchronously inside the chokepoint, observation ONLY") is
 * carried by that ordering, not by the variable's linkage. The setter
 * `ijim_mem_set_write_observer()` remains the ONLY sanctioned writer; the
 * extern exists so the fold can read it. NULL default = uninstalled = every
 * pre-existing binary/suite unchanged. */
extern ijim_mem_write_obs_fn ijim_mem_write_observer;

/* [mwsMWS725] musyxFamilyWriterSentinelMWS725: POST-STORE word-granular
 * guards on the three chokepoint write impls. Inert cost when unarmed: two
 * uint32 loads + one unsatisfiable compare per store (gate words in
 * ijim_memwatch.h). Every helper that lands bytes in m->phys calls one of
 * these or the range/boundary API — the enumeration law block lives there. */

__attribute__((always_inline)) static inline int ijim_mem_write8_impl(
        ijim_mem_t *m, uint32_t vaddr, uint8_t v) {
    if (!m || !m->phys) return -1;
    uint32_t p;
    if (ijim_mem_translate_impl(vaddr, &p) != 0) return -1;
    uint32_t idx = ijim_swizzle_byte(p);
    if (idx >= m->size) return -1;
    uint32_t boff = ijim_mem_byte_off(idx);
    if (ijim_mem_write_observer)
        ijim_mem_write_observer(vaddr, 8u, m->phys[boff], v);
    m->phys[boff] = v;
    ijim_mws_test_word(m->phys, p, 8u, "WR8");    /* [mwsMWS725] post-store  */
    return 0;
}

__attribute__((always_inline)) static inline int ijim_mem_write16_impl(
        ijim_mem_t *m, uint32_t vaddr, uint16_t v) {
    if (!m || !m->phys) return -1;
    if ((vaddr & 1u) != 0u) return -1;
    uint32_t p;
    if (ijim_mem_translate_impl(vaddr, &p) != 0) return -1;
    uint32_t idx = ijim_swizzle_half(p);
    if (idx + 2u > m->size) return -1;
    if (ijim_mem_write_observer)
        ijim_mem_write_observer(vaddr, 16u, ijim_mem_load16_raw(m->phys, idx), v);
    ijim_mem_store16_raw(m->phys, idx, v);
    ijim_mws_test_word(m->phys, p, 16u, "WR16");  /* [mwsMWS725] post-store  */
    return 0;
}

__attribute__((always_inline)) static inline int ijim_mem_write32_impl(
        ijim_mem_t *m, uint32_t vaddr, uint32_t v) {
    if (!m || !m->phys) return -1;
    if ((vaddr & 3u) != 0u) return -1;
    uint32_t p;
    if (ijim_mem_translate_impl(vaddr, &p) != 0) return -1;
    uint32_t idx = ijim_swizzle_word(p);
    if (idx + 4u > m->size) return -1;
    if (ijim_mem_write_observer)
        ijim_mem_write_observer(vaddr, 32u, ijim_mem_load32_raw(m->phys, idx), v);
    ijim_mem_store32_raw(m->phys, idx, v);
    ijim_mws_test_word(m->phys, p, 32u, "WR32");  /* [mwsMWS725] post-store  */
    return 0;
}

#endif /* IJIM_V2_MEM_FAST_H */
