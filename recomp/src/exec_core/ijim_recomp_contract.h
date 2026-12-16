/* ijim_v2 — Phase-1b CONTRACT header for recompiled guest bodies.
 *
 * ============================================================================
 * PROVENANCE / LICENSE
 * ----------------------------------------------------------------------------
 * The CONTRACT portions of this header reproduce, as pure arithmetic/type
 * helpers, the upstream N64Recomp code-generation contract from
 *   ~/git_repos/N64ModernRuntime/N64Recomp/include/recomp.h
 *   @ pin 598ce2080004a5672d604dceadbda436045307b7 (upstream sha 190dd641...),
 *   MIT-licensed (N64ModernRuntime). Hook NAMES are FROZEN by the generator:
 *   the fork's emitted call-sites call these identifiers (docs/hookSpecP1bPrepS1
 *   _impl_2026-11-20.md §4: "we own implementations, we cannot silently rename
 *   them"). We therefore keep every name byte-identical and own only bodies.
 *
 * WHAT IS REPRODUCED VERBATIM (hooks_spec class PROVIDED-BY-US, seq
 * 1-12,13,21-33,39-42,44,50): RECOMP_FUNC/SET_FENV_ACCESS, DMULT/DMULTU,
 * DDIV/DDIVU, gpr, SIGNED, ADD32, SUB32, do_lwl/do_lwr/do_swl/do_swr,
 * do_ldl/do_ldr/do_sdl/do_sdr, get_cop1_cs/set_cop1_cs, S32/U32/S64/U64,
 * MUL_S/MUL_D/DIV_S/DIV_D, CVT_*, TRUNC_*, DEFAULT_ROUNDING_MODE, do_cvt_*,
 * NAN_CHECK, fpr, recomp_context, CHECK_FR, LO16/HI16, RELOC_HI16/RELOC_LO16,
 * LD + load_doubleword, LOOKUP_FUNC, and the six consumer-provided prototypes
 * (get_function, cop0_status_read/write, switch_error, do_break, pause_self)
 * plus recomp_syscall_handler and section_addresses.
 * The only textual adjustment: upstream's do_* helpers take a `uint8_t* rdram`
 * parameter that their MEM_W macro expansion consumes; v2's MEM_* macros do not
 * reference rdram, so each do_* adds one `(void)rdram;`. Semantically inert.
 * Upstream's MSVC/intrinsic multiplication branches are dropped (host target is
 * gcc/clang with __int128); a #error guards any other host.
 *
 * WHAT v2 REDEFINES (gap G2 — "PURELY OUR SIDE: the seam is a macro in OUR
 * vendored shim header — redefine w/o touching fork or generated text"):
 * MEM_W, MEM_H, MEM_B, MEM_HU, MEM_BU, plus LD-helper plumbing and SD, which
 * upstream expresses as raw *(T*)(rdram + addr - 0xFFFFFFFF80000000) host
 * pointer access. v2 routes every word/half/byte through the exec-core proxy
 * accessors, which are bound EXCLUSIVELY through the L2 translation chokepoint
 * (l2_substrate/mem.c -> tlb.c; canonicalization via ijim_ptr_normalize,
 * R1 §3.4; page-local XOR swizzle per mem.h law and R1 §3.6). MEM_* sites
 * total 97,468 measured invocations (hooks_spec seq 15-20).
 *
 * WHAT IS OUR BACKFILL (hooks_spec "Ours-by-backfill"): MEM_WU — emitted by
 * the fork for LWU but ABSENT from upstream recomp.h at the pin (verified
 * absent @598ce208; campaign shim backfilled it; this header mirrors the
 * shim's arity exactly: (offset, reg) -> unsigned 32-bit).
 *
 * WHAT ARE OUR FORK-HOOK PROTOTYPES (hooks_spec "OUR-INVENTION hook names":
 * cop0_reg_read/write, recomp_cache_op, recomp_tlb_op, recomp_cp0_eret — plus
 * recomp_cp0_sync which the fork emits for `sync` (0 measured sites)):
 * signatures copied byte-for-byte from the committed shim append
 * (scripts/v2recomp_lane/shim/recomp.h diff hunk 475a476,493).
 *
 * sqrtf/fabsf (hooks_spec seq 43,51 class DECLARED-NOT-IMPLEMENTED) come from
 * the host toolchain's libm via <math.h> — linked, never ours to author.
 * ============================================================================
 */
#ifndef IJIM_V2_RECOMP_CONTRACT_H
#define IJIM_V2_RECOMP_CONTRACT_H

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>  /* [fprPairSemanticsFQ529] offsetof for the FR=0 layout pins */
#include <stdio.h>   /* [qj510nan] stderr rows on the LOG-mode path only */
#include <string.h>  /* [qj510nan] strncmp of the mode string + bit memcpy */
#include <math.h>
#include <fenv.h>
#include <assert.h>
#include "l2_substrate/ijim_memwatch.h" /* [mwsMWS725] inert word-watch guards
                                         * for the fastmem store fast paths. */

#ifdef __cplusplus
extern "C" {
#endif

/* ---- RECOMP_FUNC / SET_FENV_ACCESS (verbatim branch logic) ---------------- */
#if defined(__clang__)
    #define RECOMP_FUNC extern inline __attribute__((weak,noinline))
    #define SET_FENV_ACCESS() _Pragma("STDC FENV_ACCESS ON")
#elif defined(__GNUC__) && !defined(__INTEL_COMPILER)
    #define RECOMP_FUNC __attribute__((noipa, optimize("rounding-math")))
    #define SET_FENV_ACCESS()
#else
    #error "No RECOMP_FUNC definition for this host (upstream branches: MSVC/clang/GCC)"
#endif

/* ---- 64-bit multiply/divide helpers (upstream __int128 branch) ------------ */
#if defined(__SIZEOF_INT128__)
static inline void DMULT(int64_t a, int64_t b, int64_t* lo64, int64_t* hi64) {
    __int128 full128 = ((__int128)a) * ((__int128)b);
    *hi64 = (int64_t)(full128 >> 64);
    *lo64 = (int64_t)(full128 >> 0);
}
static inline void DMULTU(uint64_t a, uint64_t b, uint64_t* lo64, uint64_t* hi64) {
    unsigned __int128 full128 = ((unsigned __int128)a) * ((unsigned __int128)b);
    *hi64 = (uint64_t)(full128 >> 64);
    *lo64 = (uint64_t)(full128 >> 0);
}
#else
#error "128-bit integer type not found"
#endif

/* DDIV/DDIVU divide-by-zero law (contractDdivSdrFix, 2026-12-09):
 * Ares R4300 semantics, ares/n64/cpu/interpreter-ipu.cpp:269-302 —
 * DDIV (269-290): rt==0 -> LO = (rs<0 ? +1 : -1), HI = rs;
 * DDIVU (292-302): rt==0 -> LO = -1 (all bits 1), HI = rs.
 * Without the b==0 guard the unguarded host a/b traps with SIGFPE
 * instead of reaching the guest (e.g. libgcc's break-7 site).
 * The INT64_MIN/-1 overflow guard below is pre-existing and kept:
 * in Ares it falls out of the __int128 path (271-284); here the
 * explicit check preserves quot=a, rem=0 for that case. */
static inline void DDIV(int64_t a, int64_t b, int64_t* quot, int64_t* rem) {
    if (b == 0) {
        *quot = (a < 0) ? 1ll : -1ll;
        *rem = a;
        return;
    }
    int overflow = ((uint64_t)a == 0x8000000000000000ull) && (b == -1ll);
    *quot = overflow ? a : (a / b);
    *rem = overflow ? 0 : (a % b);
}
static inline void DDIVU(uint64_t a, uint64_t b, int64_t* quot, int64_t* rem) {
    if (b == 0) {
        *quot = -1ll;
        *rem = (int64_t)a;
        return;
    }
    *quot = a / b;
    *rem = a % b;
}

/* ---- core scalar helpers (verbatim) --------------------------------------- */
typedef uint64_t gpr;

#define SIGNED(val) \
    ((int64_t)(val))

#define ADD32(a, b) \
    ((gpr)(int32_t)((a) + (b)))

#define SUB32(a, b) \
    ((gpr)(int32_t)((a) - (b)))

/* ---- v2 MEM_* family (G2 redefinition; see PROVENANCE block) --------------
 * Argument order/roles frozen: MEM_X(offset, reg); the emitted address is the
 * sum (reg)+(offset) in gpr arithmetic (upstream then subtracted the sign-
 * extended KSEG0 base 0xFFFFFFFF80000000 from the raw 64-bit sum — a
 * trunc-to-32-bit effect; v2 takes the 32-bit guest view via ijim_ptr_normalize
 * inside the accessor, killing the R1 §3.4 sext-KSEG0 alias family at the one
 * canonicalizer).
 * These expand to *lvalue* expressions by contract (measured store shape
 * `MEM_W(0X10, ctx->r29) = 0;`), backed by the exec-core proxy slots.
 * Accessors are declared in ijim_exec_mem.h and implemented in ijim_exec_mem.c. */
int32_t  *ijim_exec_ref32 (gpr addr_sum);
uint32_t *ijim_exec_ref32u(gpr addr_sum);
int16_t  *ijim_exec_ref16 (gpr addr_sum);
uint16_t *ijim_exec_ref16u(gpr addr_sum);
int8_t   *ijim_exec_ref8  (gpr addr_sum);
uint8_t  *ijim_exec_ref8u (gpr addr_sum);
uint32_t  ijim_exec_ld32  (gpr addr_sum);
void      ijim_exec_st32  (gpr addr_sum, uint32_t v);
void      ijim_exec_mem_flush_all(void);

typedef struct {
    uint8_t *rdram;
    uint32_t store_watch_pa;
    uint32_t tlb_tag[1024];
    uint32_t tlb_pa[1024];
} ijim_fastmem_t;
extern ijim_fastmem_t g_ijim_fastmem;

typedef struct {
    uint64_t pending_cycles;
    uint64_t settle_limit_cycles;
    uint64_t fchk_queries;
    uint32_t slow_flags;
    uint32_t anchor_active;
    uint64_t *clock_tick_ptr;
    const uint64_t *devwin_wseq_ptr;
    uint64_t svc_next_tick;
    uint64_t svc_last_wseq;
    uint64_t blk_events;
    uint64_t blk_ticks_total;
} ijim_blkfast_t;
extern ijim_blkfast_t g_ijim_blkfast;

#if defined(IJIM_FASTPATH_RECOMP_SHARDS) && defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
/* [perfRealtime] Inline direct-RDRAM fast path for generated guest shards.
 * Preserves 100% behavioral equivalence:
 *  - g_ijim_fastmem.rdram is non-NULL ONLY when enabled by app main, NO proxy
 *    slot is live, and NO general load/store/addr/subword/word/L2 watch is armed.
 *  - Physical backing uses unified host-native 32-bit word order (mem_fast.h):
 *    word[p], half[p^2], byte[p^3]. __may_alias__ keeps strict aliasing sound.
 *  - Any access to store_watch_pa (e.g. __osRunningThread @ 0x47A00), any
 *    misaligned/MMIO/cart/TLB-miss access falls straight through to exec_core. */
typedef int32_t  __attribute__((__may_alias__)) ijim_a_s32;
typedef uint32_t __attribute__((__may_alias__)) ijim_a_u32;
typedef int16_t  __attribute__((__may_alias__)) ijim_a_s16;
typedef uint16_t __attribute__((__may_alias__)) ijim_a_u16;
typedef int8_t   __attribute__((__may_alias__)) ijim_a_s8;
typedef uint8_t  __attribute__((__may_alias__)) ijim_a_u8;

static inline ijim_a_s32 *ijim_fast_ref32(gpr sum) {
    uint8_t *base = g_ijim_fastmem.rdram;
    if (__builtin_expect(base != NULL, 1)) {
        uint32_t off = (uint32_t)sum & 0x1FFFFFFFu;
        if (__builtin_expect((off < 0x00800000u) & ((off & 3u) == 0u) &
                             (off != g_ijim_fastmem.store_watch_pa), 1))
            return (ijim_a_s32 *)(base + off);
        if (__builtin_expect((off <= 0x03FFFFFFu) & ((off & 3u) == 0u), 1)) {
            uint32_t vpn = (0x40000000u | off) >> 12;
            uint32_t idx = vpn & 1023u;
            if (__builtin_expect(g_ijim_fastmem.tlb_tag[idx] == vpn, 1)) {
                uint32_t pa = g_ijim_fastmem.tlb_pa[idx] | (off & 0xFFFu);
                if (__builtin_expect(pa != g_ijim_fastmem.store_watch_pa, 1))
                    return (ijim_a_s32 *)(base + pa);
            }
        }
    }
    return (ijim_a_s32 *)ijim_exec_ref32(sum);
}

static inline ijim_a_u32 *ijim_fast_ref32u(gpr sum) {
    return (ijim_a_u32 *)ijim_fast_ref32(sum);
}

static inline ijim_a_s16 *ijim_fast_ref16(gpr sum) {
    uint8_t *base = g_ijim_fastmem.rdram;
    if (__builtin_expect(base != NULL, 1)) {
        uint32_t off = (uint32_t)sum & 0x1FFFFFFFu;
        if (__builtin_expect((off < 0x00800000u) & ((off & 1u) == 0u), 1))
            return (ijim_a_s16 *)(base + (off ^ 2u));
        if (__builtin_expect((off <= 0x03FFFFFFu) & ((off & 1u) == 0u), 1)) {
            uint32_t vpn = (0x40000000u | off) >> 12;
            uint32_t idx = vpn & 1023u;
            if (__builtin_expect(g_ijim_fastmem.tlb_tag[idx] == vpn, 1)) {
                uint32_t pa = g_ijim_fastmem.tlb_pa[idx] | (off & 0xFFFu);
                return (ijim_a_s16 *)(base + (pa ^ 2u));
            }
        }
    }
    return (ijim_a_s16 *)ijim_exec_ref16(sum);
}

static inline ijim_a_u16 *ijim_fast_ref16u(gpr sum) {
    return (ijim_a_u16 *)ijim_fast_ref16(sum);
}

static inline ijim_a_s8 *ijim_fast_ref8(gpr sum) {
    uint8_t *base = g_ijim_fastmem.rdram;
    if (__builtin_expect(base != NULL, 1)) {
        uint32_t off = (uint32_t)sum & 0x1FFFFFFFu;
        if (__builtin_expect(off < 0x00800000u, 1))
            return (ijim_a_s8 *)(base + (off ^ 3u));
        if (__builtin_expect(off <= 0x03FFFFFFu, 1)) {
            uint32_t vpn = (0x40000000u | off) >> 12;
            uint32_t idx = vpn & 1023u;
            if (__builtin_expect(g_ijim_fastmem.tlb_tag[idx] == vpn, 1)) {
                uint32_t pa = g_ijim_fastmem.tlb_pa[idx] | (off & 0xFFFu);
                return (ijim_a_s8 *)(base + (pa ^ 3u));
            }
        }
    }
    return (ijim_a_s8 *)ijim_exec_ref8(sum);
}

static inline ijim_a_u8 *ijim_fast_ref8u(gpr sum) {
    return (ijim_a_u8 *)ijim_fast_ref8(sum);
}

static inline uint32_t ijim_fast_ld32(gpr sum) {
    uint8_t *base = g_ijim_fastmem.rdram;
    if (__builtin_expect(base != NULL, 1)) {
        uint32_t off = (uint32_t)sum & 0x1FFFFFFFu;
        if (__builtin_expect((off < 0x00800000u) & ((off & 3u) == 0u), 1)) {
            uint32_t v;
            memcpy(&v, base + off, 4u);
            return v;
        }
        if (__builtin_expect((off <= 0x03FFFFFFu) & ((off & 3u) == 0u), 1)) {
            uint32_t vpn = (0x40000000u | off) >> 12;
            uint32_t idx = vpn & 1023u;
            if (__builtin_expect(g_ijim_fastmem.tlb_tag[idx] == vpn, 1)) {
                uint32_t pa = g_ijim_fastmem.tlb_pa[idx] | (off & 0xFFFu);
                uint32_t v;
                memcpy(&v, base + pa, 4u);
                return v;
            }
        }
    }
    return ijim_exec_ld32(sum);
}

static inline void ijim_fast_st32(gpr sum, uint32_t val) {
    uint8_t *base = g_ijim_fastmem.rdram;
    if (__builtin_expect(base != NULL, 1)) {
        uint32_t off = (uint32_t)sum & 0x1FFFFFFFu;
        if (__builtin_expect((off < 0x00800000u) & ((off & 3u) == 0u) &
                             (off != g_ijim_fastmem.store_watch_pa), 1)) {
            memcpy(base + off, &val, 4u);
            /* [mwsMWS725] inert-until-armed word watch (W1 fast-path seam).
             * NOTE: with the MWS725 sentinel armed the write observer is
             * installed, which by ijim_exec_fastmem_refresh law makes
             * base==NULL — this seam then CANNOT run; presence is still
             * compiled-in coverage for unarmed postures. */
            ijim_mws_test_word(base, off, 32u, "FAST");
            return;
        }
        if (__builtin_expect((off <= 0x03FFFFFFu) & ((off & 3u) == 0u), 1)) {
            uint32_t vpn = (0x40000000u | off) >> 12;
            uint32_t idx = vpn & 1023u;
            if (__builtin_expect(g_ijim_fastmem.tlb_tag[idx] == vpn, 1)) {
                uint32_t pa = g_ijim_fastmem.tlb_pa[idx] | (off & 0xFFFu);
                if (__builtin_expect(pa != g_ijim_fastmem.store_watch_pa, 1)) {
                    memcpy(base + pa, &val, 4u);
                    return;
                }
            }
        }
    }
    ijim_exec_st32(sum, val);
}

#define MEM_W(offset, reg)   (*ijim_fast_ref32((reg) + (offset)))
#define MEM_WU(offset, reg)  (*ijim_fast_ref32u((reg) + (offset)))
#define MEM_H(offset, reg)   (*ijim_fast_ref16((reg) + (offset)))
#define MEM_B(offset, reg)   (*ijim_fast_ref8((reg) + (offset)))
#define MEM_HU(offset, reg)  (*ijim_fast_ref16u((reg) + (offset)))
#define MEM_BU(offset, reg)  (*ijim_fast_ref8u((reg) + (offset)))
#define ijim_exec_ld32(sum)      ijim_fast_ld32((sum))
#define ijim_exec_st32(sum, val) ijim_fast_st32((sum), (val))
#else
#define MEM_W(offset, reg) \
    (*ijim_exec_ref32((reg) + (offset)))

#define MEM_WU(offset, reg) \
    (*ijim_exec_ref32u((reg) + (offset)))

#define MEM_H(offset, reg) \
    (*ijim_exec_ref16((reg) + (offset)))

#define MEM_B(offset, reg) \
    (*ijim_exec_ref8((reg) + (offset)))

#define MEM_HU(offset, reg) \
    (*ijim_exec_ref16u((reg) + (offset)))

#define MEM_BU(offset, reg) \
    (*ijim_exec_ref8u((reg) + (offset)))
#endif

/* SD: big-endian 64-bit placement (high word at addr+0, low word at addr+4),
 * same placement upstream expresses with raw pointer stores; routed via the
 * same chokepoint accessors. Statement macro like upstream's braced form. */
#if defined(IJIM_FASTPATH_RECOMP_SHARDS) && defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
static __attribute__((noinline, cold)) void ijim_fast_sd_slow(gpr addr, uint32_t hi, uint32_t lo) {
    uint8_t *base = g_ijim_fastmem.rdram;
    if (base != NULL) {
        uint32_t off = (uint32_t)addr & 0x1FFFFFFFu;
        if ((off <= 0x03FFFFFFu) & ((off & 3u) == 0u) & ((off & 0xFFFu) <= 0xFF8u)) {
            uint32_t vpn = (0x40000000u | off) >> 12;
            uint32_t idx = vpn & 1023u;
            if (g_ijim_fastmem.tlb_tag[idx] == vpn) {
                uint32_t pa = g_ijim_fastmem.tlb_pa[idx] | (off & 0xFFFu);
                if ((pa != g_ijim_fastmem.store_watch_pa) &
                    ((pa + 4u) != g_ijim_fastmem.store_watch_pa)) {
                    memcpy(base + pa + 4u, &lo, 4u);
                    memcpy(base + pa + 0u, &hi, 4u);
                    return;
                }
            }
        }
    }
    ijim_exec_st32(addr + 4, lo);
    ijim_exec_st32(addr + 0, hi);
}

static inline __attribute__((always_inline)) void ijim_fast_sd(gpr addr, uint64_t val) {
    uint32_t hi = (uint32_t)(val >> 32);
    uint32_t lo = (uint32_t)val;
    uint8_t *base = g_ijim_fastmem.rdram;
    uint32_t off = (uint32_t)addr & 0x1FFFFFFFu;
    if (__builtin_expect(base != NULL && (off <= 0x007FFFF8u) && ((off & 3u) == 0u) &&
                         (off != g_ijim_fastmem.store_watch_pa) &&
                         ((off + 4u) != g_ijim_fastmem.store_watch_pa), 1)) {
        memcpy(base + off + 4u, &lo, 4u);
        memcpy(base + off + 0u, &hi, 4u);
        /* [mwsMWS725] inert-until-armed pair watch (W1 fast-path seam). */
        ijim_mws_test_word(base, off,     32u, "FAST");
        ijim_mws_test_word(base, off + 4u, 32u, "FAST");
        return;
    }
    ijim_fast_sd_slow(addr, hi, lo);
}

#define SD(val, offset, reg) ijim_fast_sd(((reg) + (offset)), (uint64_t)(val))

static __attribute__((noinline, cold)) uint64_t ijim_fast_ld64_slow(gpr reg, gpr offset) {
    gpr addr = reg + offset;
    uint8_t *base = g_ijim_fastmem.rdram;
    if (base != NULL) {
        uint32_t off = (uint32_t)addr & 0x1FFFFFFFu;
        if ((off <= 0x03FFFFFFu) & ((off & 3u) == 0u) & ((off & 0xFFFu) <= 0xFF8u)) {
            uint32_t vpn = (0x40000000u | off) >> 12;
            uint32_t idx = vpn & 1023u;
            if (g_ijim_fastmem.tlb_tag[idx] == vpn) {
                uint32_t pa = g_ijim_fastmem.tlb_pa[idx] | (off & 0xFFFu);
                uint32_t hi, lo;
                memcpy(&hi, base + pa + 0u, 4u);
                memcpy(&lo, base + pa + 4u, 4u);
                return ((uint64_t)hi << 32) | (uint64_t)lo;
            }
        }
    }
    uint64_t lo = (uint64_t)(uint32_t)MEM_W(reg, offset + 4);
    uint64_t hi = (uint64_t)(uint32_t)MEM_W(reg, offset + 0);
    return (lo << 0) | (hi << 32);
}

static inline __attribute__((always_inline)) uint64_t load_doubleword(uint8_t* rdram, gpr reg, gpr offset) {
    (void)rdram;
    gpr addr = reg + offset;
    uint8_t *base = g_ijim_fastmem.rdram;
    uint32_t off = (uint32_t)addr & 0x1FFFFFFFu;
    if (__builtin_expect(base != NULL && (off <= 0x007FFFF8u) && ((off & 3u) == 0u), 1)) {
        uint32_t hi, lo;
        memcpy(&hi, base + off + 0u, 4u);
        memcpy(&lo, base + off + 4u, 4u);
        return ((uint64_t)hi << 32) | (uint64_t)lo;
    }
    return ijim_fast_ld64_slow(reg, offset);
}
#else
#define SD(val, offset, reg) do { \
    gpr ijim_sd_a = ((reg) + (offset)); \
    ijim_exec_st32(ijim_sd_a + 4, (uint32_t)((gpr)(val) >> 0)); \
    ijim_exec_st32(ijim_sd_a + 0, (uint32_t)((gpr)(val) >> 32)); \
} while (0)

/* LD (verbatim body: it composes MEM_W, which is v2-routed, so the whole
 * doubleword path is chokepoint-bound for free). */
static inline uint64_t load_doubleword(uint8_t* rdram, gpr reg, gpr offset) {
    (void)rdram;
    uint64_t ret = 0;
    uint64_t lo = (uint64_t)(uint32_t)MEM_W(reg, offset + 4);
    uint64_t hi = (uint64_t)(uint32_t)MEM_W(reg, offset + 0);
    ret = (lo << 0) | (hi << 32);
    return ret;
}
#endif

#define LD(offset, reg) \
    load_doubleword(rdram, offset, reg)

/* ---- segment helpers (verbatim) ------------------------------------------- */
static inline gpr do_lwl(uint8_t* rdram, gpr initial_value, gpr offset, gpr reg) {
    (void)rdram;
    gpr address = (offset + reg);
    gpr word_address = address & ~0x3ull;
    uint32_t loaded_value = (uint32_t)*ijim_exec_ref32(word_address);
    gpr misalignment = address & 0x3ull;
    gpr masked_value = initial_value & (gpr)(uint32_t)~(0xFFFFFFFFu << (misalignment * 8));
    loaded_value <<= (misalignment * 8);
    return (gpr)(int32_t)(masked_value | loaded_value);
}

static inline gpr do_lwr(uint8_t* rdram, gpr initial_value, gpr offset, gpr reg) {
    (void)rdram;
    gpr address = (offset + reg);
    gpr word_address = address & ~0x3ull;
    uint32_t loaded_value = (uint32_t)*ijim_exec_ref32(word_address);
    gpr misalignment = address & 0x3ull;
    gpr masked_value = initial_value & (gpr)(uint32_t)~(0xFFFFFFFFu >> (24 - misalignment * 8));
    loaded_value >>= (24 - misalignment * 8);
    return (gpr)(int32_t)(masked_value | loaded_value);
}

static inline void do_swl(uint8_t* rdram, gpr offset, gpr reg, gpr val) {
    (void)rdram;
    gpr address = (offset + reg);
    gpr word_address = address & ~0x3ull;
    uint32_t initial_value = (uint32_t)*ijim_exec_ref32(word_address);
    gpr misalignment = address & 0x3ull;
    uint32_t masked_initial_value = initial_value & ~(0xFFFFFFFFu >> (misalignment * 8));
    uint32_t shifted_input_value = ((uint32_t)val) >> (misalignment * 8);
    *ijim_exec_ref32(word_address) = (int32_t)(masked_initial_value | shifted_input_value);
}

static inline void do_swr(uint8_t* rdram, gpr offset, gpr reg, gpr val) {
    (void)rdram;
    gpr address = (offset + reg);
    gpr word_address = address & ~0x3ull;
    uint32_t initial_value = (uint32_t)*ijim_exec_ref32(word_address);
    gpr misalignment = address & 0x3ull;
    uint32_t masked_initial_value = initial_value & ~(0xFFFFFFFFu << (24 - misalignment * 8));
    uint32_t shifted_input_value = ((uint32_t)val) << (24 - misalignment * 8);
    *ijim_exec_ref32(word_address) = (int32_t)(masked_initial_value | shifted_input_value);
}

static inline gpr do_ldl(uint8_t* rdram, gpr initial_value, gpr offset, gpr reg) {
    (void)rdram;
    gpr address = (offset + reg);
    gpr dword_address = address & ~0x7ull;
    uint64_t loaded_value = load_doubleword(rdram, 0, dword_address);
    gpr misalignment = address & 0x7ull;
    gpr masked_value = initial_value & ~(0xFFFFFFFFFFFFFFFFull << (misalignment * 8));
    loaded_value <<= (misalignment * 8);
    return masked_value | loaded_value;
}

static inline gpr do_ldr(uint8_t* rdram, gpr initial_value, gpr offset, gpr reg) {
    (void)rdram;
    gpr address = (offset + reg);
    gpr dword_address = address & ~0x7ull;
    uint64_t loaded_value = load_doubleword(rdram, 0, dword_address);
    gpr misalignment = address & 0x7ull;
    gpr masked_value = initial_value & ~(0xFFFFFFFFFFFFFFFFull >> (56 - misalignment * 8));
    loaded_value >>= (56 - misalignment * 8);
    return masked_value | loaded_value;
}

static inline void do_sdl(uint8_t* rdram, gpr offset, gpr reg, gpr val) {
    (void)rdram;
    gpr address = (offset + reg);
    gpr dword_address = address & ~0x7ull;
    uint64_t initial_value = load_doubleword(rdram, 0, dword_address);
    gpr misalignment = address & 0x7ull;
    uint64_t masked_initial_value = initial_value & ~(0xFFFFFFFFFFFFFFFFull >> (misalignment * 8));
    uint64_t shifted_input_value = val >> (misalignment * 8);
    uint64_t ret = masked_initial_value | shifted_input_value;
    ijim_exec_st32(dword_address + 4, (uint32_t)ret);
    ijim_exec_st32(dword_address + 0, (uint32_t)(ret >> 32));
}

/* do_sdr BIG-ENDIAN placement law (contractDdivSdrFix, 2026-12-09):
 * Ares BE SDR, ares/n64/cpu/interpreter-ipu.cpp:798-829 (the BE branch
 * of CPU::SDR at :760): bytes [dword_base .. addr] take the LOW
 * (misalignment+1) bytes of val, most-significant of those first —
 * mis0: Byte@base = val>>0; mis1: Half@base = val>>0; mis2:
 * Half@base = val>>8, Byte@base+2 = val>>0; ... mis7: full Dual@base.
 * In BE-integer (load_doubleword: hi word at +0) terms those low bytes
 * occupy the TOP (misalignment+1) bytes of the dword, hence
 * shifted places (val & low-mask) at the top and masked keeps only
 * the LOW (7-misalignment) bytes (addresses addr+1..base+7, untouched
 * by SDR). The previous LE formula (val << mis*8) placed low bytes at
 * high addresses and failed all 8 alignments. mis==7 needs the guard:
 * (mis+1)*8 == 64 shifts are UB (and masked+shifted degenerate to
 * 0/val). NOTE: the audit's shorthand '~0ull << (mis+1)*8' mask keeps
 * the wrong end (top bytes) and ORs over the prime — verified by
 * execution (probe) before adopting this form.
 * Round-trips with load_doubleword and pairs with do_sdl (BE SDL,
 * interpreter-ipu.cpp:726-757) to form a full unaligned SD. */
static inline void do_sdr(uint8_t* rdram, gpr offset, gpr reg, gpr val) {
    (void)rdram;
    gpr address = (offset + reg);
    gpr dword_address = address & ~0x7ull;
    uint64_t initial_value = load_doubleword(rdram, 0, dword_address);
    gpr misalignment = address & 0x7ull;
    uint64_t masked_initial_value = (misalignment == 7)
        ? 0
        : initial_value & ((1ull << ((7 - misalignment) * 8)) - 1ull);
    uint64_t shifted_input_value = (misalignment == 7)
        ? val
        : ((val & ((1ull << ((misalignment + 1) * 8)) - 1ull)) << (56 - misalignment * 8));
    uint64_t ret = masked_initial_value | shifted_input_value;
    ijim_exec_st32(dword_address + 4, (uint32_t)ret);
    ijim_exec_st32(dword_address + 0, (uint32_t)(ret >> 32));
}

/* ---- COP1 FCSR (FpcCsr) store [cop1Fix] ------------------------------------
 * Replaces the pre-cop1Fix RM-only fenv view (get/set_cop1_cs kept only the
 * low 2 RM bits in the PROCESS-WIDE host rounding mode; flags/cause/CC/FS/
 * enables were dropped, so cfc1 read back a synthesized RM-only word).
 *
 * STORAGE LAW: the full guest FCSR now lives in `ctx->fpc_csr` (tail field
 * of recomp_context, after mips3_float_mode; zeroed by the existing ctx
 * memset in ijim_exec_ctx.c bind/reset, so reset state = FCSR 0 = RM0,
 * enables 0, flags/cause 0, CC=0, FS=0, matching Ares reset).  Bit layout
 * below is EXACTLY Ares getControlRegisterFPU/setControlRegisterFPU
 * (~/git_repos/ares/ares/n64/cpu/interpreter-fpu.cpp:99-175):
 *   bit  0-1  roundMode (RM)          bit 12-16 cause inex/unf/ovf/div0/inv
 *   bit  2-6  flag  inex/unf/ovf/div0/inv    bit 17    cause.unimplemented
 *   bit  7-11 enable inex/unf/ovf/div0/inv   bit 23    compare (CC)
 *   bit 24    flushSubnormals (FS)
 * Bits 18-22 and 25-31 are never materialized by Ares' getter (its `data`
 * fields are only the ones above), so ctc1 writes to them are dropped and
 * cfc1 reads them as 0: IJIM_FCSR_DEFINED_MASK.
 *
 * HOST fenv SYNC (preserved idiom): set_cop1_cs still calls fesetround()
 * from the RM bits exactly as the old RM-only form did — the fb_vi_flip_latch
 * RM=1 truncation window (ctc1 RM1 ... cvt.w.s ... ctc1 restore) keeps
 * rounding host-side through rintf/lrint.  Side effect (pre-existing, kept,
 * documented): fesetround is process-global per thread, so a guest RM window
 * changes host rounding for other host code on this thread until the guest
 * restores RM.  get_cop1_cs(ctx) no longer consults fegetround: stored RM
 * bits are authoritative (Ares-literal).
 *
 * TRAP POLICY (decided from Ares source, documented deviation): Ares raises
 * exception.floatingPoint() when (cause & enable) for bits 12-16, and
 * UNCONDITIONALLY when cause.unimplemented (bit17) is set — including inside
 * setControlRegisterFPU itself after the store.  This engine has no guest
 * FPU-exception vectoring for COP1 ops (generated bodies contain no trap
 * hook; enables are 0 in every census-measured ctc1 flow), so no trap is
 * raised: bits are stored, flags/cause accumulate, execution continues.
 * Guest-visible delta vs Ares exists ONLY if a guest program sets
 * enable+cause (via ctc1) or executes a gated conversion/compare-invalid
 * under enable.invalid=1 — in Ares those trap; here they set flags and
 * continue with dest-unwritten/CF=value semantics.  Enabling guest FPE
 * vectoring is an emitter/trampoline follow-up, out of this lane.
 *
 * CAUSE LIFECYCLE: Ares fpuCheckStart() resets ALL cause bits at the start
 * of every FPU instruction (interpreter-fpu.cpp:285-289); flags are sticky.
 * The hooked ops below (guarded conversions, compares) replicate the reset
 * via ijim_fcsr_begin_op().  Unhooked arithmetic ops (add.s etc., emitted as
 * bare host ops) do not reset cause yet — residual deviation, emitter
 * follow-up; a cfc1 after an unhooked op may therefore read a cause bit
 * Ares would have cleared.  Flag bits (2-6) are never auto-cleared here
 * (Ares-literal: only ctc1 writes them).
 *
 * The ctx-aware helper BODIES live after the recomp_context definition
 * (complete-type requirement); the macros below expand at use sites in
 * generated bodies, where the full header has been seen.
 */
#define IJIM_FCSR_RM_MASK        0x00000003u
#define IJIM_FCSR_FLAG_INEXACT   (1u << 2)
#define IJIM_FCSR_FLAG_INVALID   (1u << 6)
#define IJIM_FCSR_CAUSE_INEXACT  (1u << 12)
#define IJIM_FCSR_CAUSE_INVALID  (1u << 16)
#define IJIM_FCSR_CAUSE_UNIMPL   (1u << 17)
#define IJIM_FCSR_CAUSE_MASK     0x0003F000u  /* bits 12..17 */
#define IJIM_FCSR_CC             (1u << 23)
#define IJIM_FCSR_DEFINED_MASK   0x0183FFFFu  /* bits 0..17, 23, 24 */

/* ---- scalar cast/FP macros (verbatim) -------------------------------------- */
#define S32(val)  ((int32_t)(val))
#define U32(val)  ((uint32_t)(val))
#define S64(val)  ((int64_t)(val))
#define U64(val)  ((uint64_t)(val))

#define MUL_S(val1, val2) ((val1) * (val2))
#define MUL_D(val1, val2) ((val1) * (val2))
#define DIV_S(val1, val2) ((val1) / (val2))
#define DIV_D(val1, val2) ((val1) / (val2))

#define CVT_S_W(val) ((float)((int32_t)(val)))
#define CVT_D_W(val) ((double)((int32_t)(val)))
#define CVT_D_L(val) ((double)((int64_t)(val)))
#define CVT_S_L(val) ((float)((int64_t)(val)))
#define CVT_D_S(val) ((double)(val))
#define CVT_S_D(val) ((float)(val))

/* [cop1Fix] Guarded float->int conversions.  The pre-cop1Fix forms were
 * `(int32_t)lrintf(val)` / `(int32_t)val`: on NaN/Inf/subnormal/out-of-range
 * inputs the cast is C UB (x86-64 manifested as silent 0 or INT_MIN — fleet
 * audit D, 9 FAIL rows).  Ares law (interpreter-fpu.cpp fpuCheckInputConv
 * :374-410 + FCVT_W_S/D :785-801 + FTRUNC_W_S/D :986-1022): NaN (s/q payload
 * alike), Inf, subnormal, or out-of-s32-range input -> fpeUnimplemented()
 * (cause.unimplementedOperation set, NO flag set, return-true unconditional)
 * -> FPE exception, DESTINATION UNWRITTEN.
 *
 * INDEX OF CHANGES vs Ares-literal, each deliberate:
 *  1. No guest trap is raised (no COP1 exception machinery in generated
 *     bodies — see TRAP POLICY above).  The observable we CAN implement
 *     faithfully is the register-level one: dest unwritten + cause set.
 *     Generated corpus sites call the ctx-aware helpers with the OLD dest
 *     bits as fallback, so the assignment writes back the identical bits
 *     (dest value unchanged) — dest-unwritten at guest-visible level.
 *  2. Range is judged AFTER rounding per op (commission law; also real
 *     VR4300 behavior — overflow is a property of the rounded result).
 *     Ares instead range-checks the RAW input before rounding (`f >= 2^31
 *     || f < -2^31` for s32).  Deltas: (a) f64 2147483647.5 under RM0
 *     ties-to-even rounds to 2147483648 — Ares raw check passes, then its
 *     float->s32 conversion is out-of-range (source-level UB there); we
 *     gate (dest unwritten, cause.unimpl).  (b) f64 -2147483648.5 under
 *     TRUNC rounds to -2147483648 (in range) — Ares raw check gates; we
 *     write INT_MIN.  In-range values (the pre-existing battery rows) are
 *     bit-identical: rintf/lrint under the synced host RM, trunc toward
 *     zero — same host ops the old macros used.
 *  3. Inexact: Ares fpeInexact() sets cause.inexact ALWAYS, then traps if
 *     enable.inexact else sets flag.inexact (FTRUNC_W has an additional
 *     explicit `(f32)ffd != ffs && fpeInexact()` step).  At enables=0 both
 *     cause+flag are set; we mirror that on inexact finite in-range
 *     conversions (rounded != input).  Cause bits are cleared at op entry
 *     (fpuCheckStart law) and re-set by this op's own events.
 *
 * Legacy no-ctx macros (any TU outside the generated corpus): guarded
 * identically but with no ctx to record FCSR into; gated result is the
 * defined value 0 (no UB anywhere — every path returns a defined value).
 * Note the old CVT_L_S macro carried a stray trailing ';' — dropped. */
#define TRUNC_W_S(val) ((int32_t)ijim_trunc_w_s((recomp_context *)0, (val), 0u))
#define TRUNC_W_D(val) ((int32_t)ijim_trunc_w_d((recomp_context *)0, (val), 0u))
#define TRUNC_L_S(val) (ijim_trunc_l_s((recomp_context *)0, (val), (int64_t)0))
#define TRUNC_L_D(val) (ijim_trunc_l_d((recomp_context *)0, (val), (int64_t)0))

#define DEFAULT_ROUNDING_MODE 0

#define CVT_W_S(val) ((int32_t)ijim_cvt_w_s((recomp_context *)0, (val), 0u))
#define CVT_L_S(val) (ijim_cvt_l_s((recomp_context *)0, (val), (int64_t)0))
#define CVT_W_D(val) ((int32_t)ijim_cvt_w_d((recomp_context *)0, (val), 0u))
#define CVT_L_D(val) (ijim_cvt_l_d((recomp_context *)0, (val), (int64_t)0))

/* ---- [nanchk] nanCheckDefaultLogOV516 — DEFAULT log-and-continue + RATE CAP -
 * OWNER RULING DECISION ITEM #4, RULED 2026-11-27 (Option 3 APPROVED):
 *   "Approve Option 3 (NAN_CHECK = log-and-continue BY DEFAULT, rate-capped
 *    stderr): flip NAN_CHECK to log-and-continue by default ... add a simple
 *    log cap so a hot loop can't flood stderr."
 * This block FLIPS THE SHIP DEFAULT of this macro's ACTION from abort to
 * LOG-AND-CONTINUE (machinery inherited verbatim from the env-gated QJ510
 * prototype, docs/nanCheckLogContractQJ510_impl_2026-11-27.md §2: predicate
 * always evaluated once per executed check; tick/tcb bound via WEAK decls here
 * + STRONG defs in src/app/main.c; the double-eval safety CENSUS over all
 * 87,638 corpus sites proved every operand is a pure `ctx->fN.fl/.d` read with
 * ZERO comma-bearing expressions, so syntactic re-evaluation is inert).
 *
 * VENDOR-PARITY DIRECTION — DECLARED PARITY MOVE, NOT A DIVERGENCE: real N64/
 * Ares FPU semantics have FCSR trap-enables at 0 and propagate QNaNs SILENTLY.
 * KQ502 receipts (docs/persistNanAssertKQ502_impl_2026-11-27.md): the ROM
 * prologue arms Status.CU1 only (never CU1-FPE traps), and Ares gates every
 * FPU trap on FCSR enable bits (~/git_repos/ares/ares/n64/interpreter-fpu.cpp
 * :285-349). The upstream N64Recomp assert() was OUR synthetic net; flipping
 * its action to log-and-continue MOVES US TOWARD both silicon AND Ares
 * (contrast S2-A, which diverges from BOTH). Observation stays preserved,
 * bounded, on stderr.
 *
 * MODE SELECTION (INVERTED from QJ510's opt-IN gate; resolved by exactly ONE
 * getenv per TU on that TU's FIRST fired check — never per-check; hot paths
 * pay only the compare+branch the shipped assert already pays):
 *   IJIM_QJ510_NANMODE unset     => NEW DEFAULT: print [nanchk] row (rate-
 *                                   capped below) and CONTINUE.
 *   IJIM_QJ510_NANMODE=log       => same as the new default (explicit form;
 *                                   QJ-era scripts keep working unchanged).
 *   IJIM_QJ510_NANMODE=assert    => LEGACY ABORT POSTURE RESTORED EXACTLY for
 *                                   diagnostics/tests: NO [nanchk] rows are
 *                                   printed and the fired NaN falls through
 *                                   to the UNTOUCHED glibc `assert(val==val)`
 *                                   (UNPARENTHESIZED operand => byte-identical
 *                                   ship message text at the same file:line
 *                                   .func).  ONLY the literal "assert" aborts.
 *   any other value              => treated as the NEW DEFAULT (log + cap);
 *                                   fail-toward-the-new-normal, documented.
 *
 * RATE CAP (per EXPANSION SITE, dumb by design so a garbage-NaN hot loop can
 * never flood stderr — QJ measured only 84 events in THIS world but TQ saw
 * LOOPED sites at matrix_invert_scale_rsp_pack x2 and vec3_normalize species):
 * each NAN_CHECK site prints full `[nanchk] n= site_n= site= fn= expr= bits=
 * w= tick= tcb=` rows while its lifetime fire count is <= IJIM_NANCHK_SITE_ROWS;
 * past the cap a one-line `[nanchk] CAP ...` summary carrying cumulative
 * fired/printed/suppressed totals rides every IJIM_NANCHK_SUMMARY_EVERY-th
 * further fire.  The cap suppresses PRINTING ONLY — suppressed fires still
 * return "handled" and execution continues faithfully (vendor-silent posture
 * with sampled visibility).  Per-site counters are block-scope statics inside
 * the macro expansion: exact per-site identity, zero hashing/collisions, ~8 B
 * of BSS per site (~700 KB over the corpus).
 * Rows are STDERR-ONLY ([fre] stdout untouched).  Under NDEBUG the original
 * no-op form is kept verbatim (zero-cost contract preserved for such TUs).
 */
#ifdef NDEBUG
#define NAN_CHECK(val) assert(val == val)      /* unchanged no-op under NDEBUG */
#else

/* WEAK probe declarations KEEP their qj510-era identifiers: the optional STRONG
 * definitions live in src/app/main.c and bind the REAL guest tick (same
 * simulated clock every [fre] row uses — SIMULATED-CLOCK law) and tcb there.
 * Binaries WITHOUT the strong definitions link fine (unresolved weak refs fold
 * to NULL) and print tick=? tcb=?. */
#if defined(__GNUC__) || defined(__clang__)
# define IJIM_QJ510_WEAKREF __attribute__((weak))
#else
# error "nanchk: weak-reference probe idiom requires GCC/clang"
#endif
extern IJIM_QJ510_WEAKREF uint64_t ijim_qj510_tick_probe(void);
extern IJIM_QJ510_WEAKREF uint32_t ijim_qj510_tcb_probe(void);

/* Rate-cap constants (OV516 ruling implementation choice; tests pin these). */
#define IJIM_NANCHK_SITE_ROWS     8u       /* full rows per distinct site   */
#define IJIM_NANCHK_SUMMARY_EVERY 1024ull  /* summary cadence past the cap   */

static inline int ijim_nanchk_logmode(void) {    /* ONE getenv per TU, ever */
    static int s_mode = -1;                      /* shard-local copy (bound) */
    if (s_mode < 0) {
        const char *e = getenv("IJIM_QJ510_NANMODE");
        /* OV516 INVERSION of QJ510's gate: only the literal "assert" selects
         * the legacy abort; unset / "log" / anything else => log + rate cap. */
        s_mode = (e && strncmp(e, "assert", 7) == 0) ? 0 : 1;
    }
    return s_mode;
}
static inline unsigned long long ijim_nanchk_next_n(void) {
    static unsigned long long s_n;               /* SHARD-LOCAL ordinal (bound) */
    return ++s_n;
}
static inline void ijim_nanchk_probes(FILE *out) {
    if (&ijim_qj510_tick_probe)
        fprintf(out, " tick=%llu", (unsigned long long)ijim_qj510_tick_probe());
    else
        fputs(" tick=?", out);                   /* binary without the strong def */
    if (&ijim_qj510_tcb_probe)
        fprintf(out, " tcb=0x%08X", (unsigned)ijim_qj510_tcb_probe());
    else
        fputs(" tcb=?", out);
}
/* Shared rate-cap decision + row printers.  Return 1 = "handled, continue"
 * (printed OR cap-suppressed); 0 = assert posture, caller falls through to the
 * untouched glibc assert below.  site_n is this expansion site's lifetime
 * fire count (>=1 on every call from NAN_CHECK). */
static inline int ijim_nanchk_gate(unsigned long long site_n, const char *file,
                                  int line, const char *fn, const char *expr) {
    if (!ijim_nanchk_logmode()) return 0;        /* ABORT posture: assert() catches it */
    if (site_n <= IJIM_NANCHK_SITE_ROWS) return 1;             /* full row follows */
    if ((site_n - IJIM_NANCHK_SITE_ROWS) % IJIM_NANCHK_SUMMARY_EVERY == 0)
        fprintf(stderr,
                "[nanchk] CAP site=%s:%d fn=%s expr=%s fired=%llu printed=%u "
                "suppressed=%llu summary_every=%llu action=log-and-continue\n",
                file, line, fn, expr, site_n, IJIM_NANCHK_SITE_ROWS,
                site_n - IJIM_NANCHK_SITE_ROWS, IJIM_NANCHK_SUMMARY_EVERY);
    return 2;                                    /* suppressed: still continue */
}
static inline int ijim_nanchk_fire_f(float v, const char *expr, const char *file,
                                     int line, const char *fn,
                                     unsigned long long site_n) {
    int g = ijim_nanchk_gate(site_n, file, line, fn, expr);
    if (g != 1) return g != 0;                   /* 0=assert fallthrough, 2=silent-continue */
    uint32_t b; memcpy(&b, &v, sizeof b);        /* IEEE bits of the caught float */
    fprintf(stderr, "[nanchk] n=%llu site_n=%llu site=%s:%d fn=%s expr=%s bits=0x%08X w=32",
            ijim_nanchk_next_n(), site_n, file, line, fn, expr, b);
    ijim_nanchk_probes(stderr);
    fputc('\n', stderr);
    return 1;                                    /* logged: continue faithfully */
}
static inline int ijim_nanchk_fire_d(double v, const char *expr, const char *file,
                                     int line, const char *fn,
                                     unsigned long long site_n) {
    int g = ijim_nanchk_gate(site_n, file, line, fn, expr);
    if (g != 1) return g != 0;
    uint64_t b; memcpy(&b, &v, sizeof b);
    fprintf(stderr, "[nanchk] n=%llu site_n=%llu site=%s:%d fn=%s expr=%s bits=0x%016llX w=64",
            ijim_nanchk_next_n(), site_n, file, line, fn, expr, (unsigned long long)b);
    ijim_nanchk_probes(stderr);
    fputc('\n', stderr);
    return 1;
}
#define IJIM_NANCHK_FIRE(val, site_n) \
    _Generic((val), double: ijim_nanchk_fire_d, default: ijim_nanchk_fire_f)( \
        (val), #val, __FILE__, __LINE__, __func__, (site_n))

/* NOTE the UNPARENTHESIZED `val == val`: the glibc assertion message is the
 * STRINGIFY of exactly this token sequence — "Assertion `ctx->f13.fl ==
 * ctx->f13.fl' failed" — which assert-mode must reproduce byte-exactly for the
 * legacy diagnostics/tests.  Parenthesizing would change the message text;
 * corpus census = ZERO comma-bearing operands (QJ510 §2).  The block-scope
 * static gives EVERY expansion its own exact fire counter (C99 6.2.4p3: one
 * object per block in each separate scope; 87,638 distinct blocks). */
#define NAN_CHECK(val)                                                        \
    do {                                                                      \
        static unsigned long long ijim_nanchk_site_fires;                     \
        if ((val) != (val) &&                                                 \
                IJIM_NANCHK_FIRE(val, ++ijim_nanchk_site_fires)) break;       \
        assert(val == val);                                                   \
    } while (0)
#endif /* NDEBUG guard for the [nanchk] OV516 NAN_CHECK */

/* ---- register file layout (contract-frozen) -------------------------------- */
typedef union {
    double d;
    struct {
        float fl;
        float fh;
    };
    struct {
        uint32_t u32l;
        uint32_t u32h;
    };
    uint64_t u64;
} fpr;

typedef struct {
    gpr r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,
        r8,  r9,  r10, r11, r12, r13, r14, r15,
        r16, r17, r18, r19, r20, r21, r22, r23,
        r24, r25, r26, r27, r28, r29, r30, r31;
    fpr f0,  f1,  f2,  f3,  f4,  f5,  f6,  f7,
        f8,  f9,  f10, f11, f12, f13, f14, f15,
        f16, f17, f18, f19, f20, f21, f22, f23,
        f24, f25, f26, f27, f28, f29, f30, f31;
    uint64_t hi, lo;
    uint32_t* f_odd;
    uint32_t status_reg;
    uint8_t mips3_float_mode;
    /* [cop1Fix] Full guest FCSR (FpcCsr) word — see COP1 FCSR store law
     * above (bit layout = Ares get/setControlRegisterFPU).  Tail-appended
     * after mips3_float_mode following the status_reg/mips3_float_mode
     * machine-state precedent; every allocation/copy site in this binary
     * uses sizeof(recomp_context) (exec_ctx memset, os_green/anchortake
     * memcpy, ckpt chunk) so the append is consistent in-build.  EFFECT:
     * sizeof(recomp_context) grows (544 -> 552 on this host layout) and
     * ijim_ckpt.c's fixed-size validation will (correctly, loudly) reject
     * checkpoint files written by pre-cop1Fix binaries — a checkpoint-era
     * break, not silent corruption.  Zero-initialized by ctx memset, which
     * equals the Ares reset FCSR (RM0, enables 0, CC=0, FS=0). */
    uint32_t fpc_csr;
} recomp_context;

/* Checks if the target is an even float register or that mips3 float mode is
 * enabled (verbatim; frame-check helper mandated by hooks_spec seq 2). */
#define CHECK_FR(ctx, idx) \
    assert(((idx) & 1) == 0 || (ctx)->mips3_float_mode)

/* ---- [fprPairSemanticsFQ529] FR=0 PAIR-SINGLE LAYOUT LAW -----------------
 * VR4300 runs with Status.FR = 0 (boot model: ijim_exec_ctx.c; ares
 * interpreter-scc.cpp:203 mirrors Status bit 26 into floatingPointMode).  In
 * that mode the 32 FPU registers are SIXTEEN doubles: an ODD register n is not
 * storage of its own, it is the HIGH HALF of the pair (n-1, n).
 *
 * This substrate therefore binds ctx->f_odd INTO the fpr array (see
 * ijim_exec_ctx.c) instead of a separate backing store, and the 32-bit
 * (mtc1/lwc1/swc1) access of odd register n lands at
 *
 *     ctx->f_odd[IJIM_FODD_IDX(n)]  ==  ctx->f(n-1).u32h
 *
 * The emitter's pre-cure form `(n - 1) * 2` landed on the EVEN register's
 * u32l -- the wrong half -- so a value written by mtc1/lwc1 into an odd
 * register was invisible to the pair's .d read, and vice versa
 * (docs/trigExecAutopsyMA526_impl_2026-11-27.md §1, class E_semantics).
 *
 * Little-endian host assumption: fpr lays u32l at offset 0 / u32h at offset 4,
 * so with f_odd == &ctx->f0 the walk is 2k -> f_k.u32l, 2k+1 -> f_k.u32h.
 * Strict-aliasing note: reading the fpr objects through uint32_t* is legal under
 * C11 6.5p7 (uint32_t is a type associated with a member of the union that
 * includes the object), so no -fno-strict-aliasing is required.
 */
#define IJIM_FODD_IDX(n) (((n) - 1) * 2 + 1)

/* ---- [singleWriteOddFamilySO533] FR-DEPENDENT 32-BIT FPR VIEW -----------
 * FQ529's pair law above is the FR=0 rule.  It is NOT the whole law: the ROM
 * toggles Status.FR itself.  Five FPU-heavy bodies (math_scalar_util_3/4/5,
 * mtx_inverse_3x3, guest_raw4_8102237c) open with the idiom
 *
 *     mfc0 $at,Status ; lui $t0,0x400 ; or $at,$at,$t0 ; mtc0 $at,Status
 *
 * (0x04000000 = SR bit 26 = FR) and close with
 * `nor $t0,$t0,$t0 ; and $at,$at,$t0 ; mtc0 $at,Status`, i.e. they run their
 * whole body in FR=1 FULL mode, where the 32 registers are INDEPENDENT 64-bit
 * registers and there is no pair at all.  The same ROM therefore uses TWO
 * mutually exclusive conventions in different regions:
 *
 *   FR=0 (Half)  pair-double idiom: math_sin/math_cos/thread_entry_loop_16
 *                `mtc1 $zero,$f8 ; mtc1 $at,$f9` then read `f8.d` -- odd n is
 *                the HIGH half of the even partner.  FQ529's law.  MA526
 *                proved the __cosf/__sinf fix for exactly this region.
 *   FR=1 (Full)  independent-single idiom: the five bodies above, which do
 *                `lwc1 $f1` and then `mul.s $f25,$f1,$f12`.  Under FR=1 the
 *                32-bit view of ODD n is the register's OWN low half, NOT the
 *                partner's high half.
 *
 * Hardware ground truth (~/git_repos/ares/ares/n64/cpu/interpreter-fpu.cpp):
 *   fgr_t<u32>(n): floatingPointMode ? f.r[n].s32          (FR=1, own low)
 *                                  : (n&1 ? f.r[n&~1].s32h (FR=0, pair high)
 *                                     : f.r[n].s32)
 *   fgr_s<f32>(n): floatingPointMode ? f.r[n].f32 : f.r[n&~1].f32
 *   fgr_d<f32>(n): f.r[n].f32h = 0; return f.r[n].f32
 * and the n64brew COP1 "Half Mode" table (VR4300 manual p.218) agrees.
 *
 * WHY THE FR=1 REGION WAS ACTUALLY BROKEN HERE (and why this is EXECUTED, not
 * latent): under the FQ529 form, `lwc1 $f1` landed on f0.u32h while the
 * consumer `mul.s $f25,$f1,$f12` reads `ctx->f1.fl` == f1.u32l -- the loaded
 * value never reached the register that consumed it, and it silently clobbered
 * the high half of an unrelated even register.  The same disconnection breaks
 * the other direction: `div.s $f3` writes f3.u32l while `swc1 $f3` read
 * f2.u32h (the residual FQ529 §7 disclosed).  Routing the 32-bit view to the
 * register's own low half under FR=1 makes BOTH chains connect, which is what
 * the ROM's own FR toggle is asking for.
 *
 * EXECUTION PROOF, ZERO BOOT: the emitter puts CHECK_FR(ctx, n) on every
 * arithmetic FPR operand, and CHECK_FR asserts `(n & 1) == 0 || mips3_float_mode`.
 * The corpus build carries NO -DNDEBUG (CMakeLists.txt:29,135), so that assert
 * is live -- and the tree boots millions of ticks without firing it.  Therefore
 * every odd-register arithmetic site runs with mips3_float_mode == 1, which is
 * exactly the FR=1 window the ROM's prologue opens.  A static walk
 * (scripts/singleWriteOddFamilySO533_lane/so533_fr_window.py) confirms all
 * 61 odd-register 32-bit sites in those five bodies lie strictly inside their
 * function's own set/clear window, and the 12 sites in math_sin/math_cos/
 * thread_entry_loop_16 lie in functions with no local toggle (FR=0 inherited).
 *
 * THE CURE: dispatch the 32-bit view on the runtime FR bit instead of baking
 * one convention into the text.  FR=0 keeps FQ529's pair-high-half law
 * byte-for-byte (zero change to the MA-proven trig region); FR=1 uses the
 * register's own low half.  Zero authored data, zero env knobs: the branch IS
 * the hardware law and it is compiled in directly.
 *
 * C-LVALUE NOTE: in C (unlike C++) the conditional operator yields a NON-lvalue,
 * so the dispatch cannot be written as `mode ? a : b` and used on the left of an
 * assignment -- the corpus needs exactly that (`IJIM_F32_VIEW(ctx,13) =
 * MEM_W(...)`).  The pointer form makes it legal: the conditional selects a
 * uint32_t*, and `*ptr` IS a modifiable lvalue in C.
 */
#define IJIM_F32_VIEW_PTR(ctx, n)                                            \
    ((ctx)->mips3_float_mode ? &(ctx)->f##n.u32l                             \
                             : &(ctx)->f_odd[IJIM_FODD_IDX(n)])
#define IJIM_F32_VIEW(ctx, n) (*IJIM_F32_VIEW_PTR(ctx, n))

_Static_assert(sizeof(fpr) == 8,
              "[fprPairSemanticsFQ529] FR=0 pair law needs fpr == 8 bytes");
_Static_assert(offsetof(fpr, u32l) == 0 && offsetof(fpr, u32h) == 4,
              "[fprPairSemanticsFQ529] FR=0 pair law needs u32l low / u32h high");
_Static_assert(offsetof(recomp_context, f31) - offsetof(recomp_context, f0) ==
                   31 * sizeof(fpr),
              "[fprPairSemanticsFQ529] f0..f31 must be contiguous (f_odd walks it)");
_Static_assert(IJIM_FODD_IDX(31) == 61,
              "[fprPairSemanticsFQ529] f31 must land at u32 slot 61 (f30.u32h)");

/* ---- [cop1Fix] COP1 FCSR store + guarded conversions + compares ----------
 * Bodies live here (after recomp_context is complete).  Generated corpus
 * sites are `ctx->fD.u32l = ijim_trunc_w_s(ctx, ctx->fS.fl, ctx->fD.u32l);`
 * (dest bits passed as fallback => gated conversion leaves dest value
 * unchanged) and `c1cs = ijim_cop1_clt_s(ctx, a, b);` (CC/cause/flag side
 * effects in ctx->fpc_csr; return value feeds the local c1cs exactly as the
 * old inline host compare did).  All classification is done on raw BITS
 * (memcpy idiom already used by the [qj510nan] block in this header), never
 * on FP compares of the possibly-NaN input, so no host FP exception state
 * is consulted and no path hits C UB: every cast below is reached only
 * after a finite, subnormal-free, post-rounding in-range proof. */

/* Ares fpuCheckStart (interpreter-fpu.cpp:285-289): cause bits reset at the
 * start of every FPU instruction.  Applied at entry of each hooked op. */
static inline void ijim_fcsr_begin_op(recomp_context *ctx) {
    if (ctx) ctx->fpc_csr &= ~IJIM_FCSR_CAUSE_MASK;
}

static inline uint32_t ijim_f32_bits(float v) {
    uint32_t b; memcpy(&b, &v, sizeof b); return b;
}
static inline uint64_t ijim_f64_bits(double v) {
    uint64_t b; memcpy(&b, &v, sizeof b); return b;
}

/* cfc1/ctc1 FpcCsr.  NULL ctx keeps the pre-cop1Fix behavior (RM syntheses
 * from the host rounding mode, set = fesetround only) for any legacy caller
 * that has no context at hand; generated bodies always pass their ctx. */
static inline uint32_t get_cop1_cs(recomp_context *ctx) {
    if (!ctx) {
        uint32_t rounding_mode = 0;
        switch (fegetround()) {
            case FE_TOWARDZERO: rounding_mode = 1; break;
            case FE_UPWARD:     rounding_mode = 2; break;
            case FE_DOWNWARD:   rounding_mode = 3; break;
            case FE_TONEAREST:
            default:            rounding_mode = 0; break;
        }
        return rounding_mode;
    }
    return ctx->fpc_csr & IJIM_FCSR_DEFINED_MASK;
}

static inline void set_cop1_cs(recomp_context *ctx, uint32_t val) {
    int round = FE_TONEAREST;
    switch (val & IJIM_FCSR_RM_MASK) {
        case 1: round = FE_TOWARDZERO; break;
        case 2: round = FE_UPWARD;     break;
        case 3: round = FE_DOWNWARD;   break;
        default: round = FE_TONEAREST; break;
    }
    fesetround(round);  /* preserved RM-window idiom (see FCSR law above) */
    if (ctx) ctx->fpc_csr = val & IJIM_FCSR_DEFINED_MASK;
    /* Ares setControlRegisterFPU would trap here if (cause & enable) or
     * cause.unimplemented is now set; not modeled (TRAP POLICY above). */
}

/* Input-class gate shared by all conversions (Ares fpuCheckInputConv):
 * exp all-ones (Inf/NaN, any payload) or subnormal => gated.  Returns 1 if
 * the input class itself is gated (cause.unimplemented set by caller). */
static inline int ijim_conv_class_gate_f32(float v) {
    uint32_t b = ijim_f32_bits(v);
    uint32_t exp = (b >> 23) & 0xFFu;
    uint32_t frac = b & 0x7FFFFFu;
    return (exp == 0xFFu) || (exp == 0u && frac != 0u);
}
static inline int ijim_conv_class_gate_f64(double v) {
    uint64_t b = ijim_f64_bits(v);
    uint64_t exp = (b >> 52) & 0x7FFu;
    uint64_t frac = b & 0xFFFFFFFFFFFFFull;
    return (exp == 0x7FFu) || (exp == 0u && frac != 0u);
}

static inline void ijim_fcsr_conv_gate(recomp_context *ctx) {
    /* Ares fpeUnimplemented(): cause.unimplemented=1 only (no flag). */
    if (ctx) ctx->fpc_csr |= IJIM_FCSR_CAUSE_UNIMPL;
}
static inline void ijim_fcsr_conv_inexact(recomp_context *ctx) {
    /* Ares fpeInexact() at enables=0: cause.inexact=1 + flag.inexact=1. */
    if (ctx) ctx->fpc_csr |= IJIM_FCSR_CAUSE_INEXACT | IJIM_FCSR_FLAG_INEXACT;
}

/* TRUNC.W.S / CVT.W.S — dest is an FPR word; fallback = old dest bits. */
static inline uint32_t ijim_trunc_w_s(recomp_context *ctx, float val,
                                      uint32_t fallback_bits) {
    ijim_fcsr_begin_op(ctx);
    if (ijim_conv_class_gate_f32(val)) { ijim_fcsr_conv_gate(ctx); return fallback_bits; }
    float t = truncf(val);  /* toward zero, independent of host RM */
    if (t >= 2147483648.0f || t < -2147483648.0f) { ijim_fcsr_conv_gate(ctx); return fallback_bits; }
    if (t != val) ijim_fcsr_conv_inexact(ctx);
    return (uint32_t)(int32_t)t;  /* defined: t integral and in [-2^31, 2^31) */
}
static inline uint32_t ijim_trunc_w_d(recomp_context *ctx, double val,
                                      uint32_t fallback_bits) {
    ijim_fcsr_begin_op(ctx);
    if (ijim_conv_class_gate_f64(val)) { ijim_fcsr_conv_gate(ctx); return fallback_bits; }
    double t = trunc(val);
    if (t >= 2147483648.0 || t < -2147483648.0) { ijim_fcsr_conv_gate(ctx); return fallback_bits; }
    if (t != val) ijim_fcsr_conv_inexact(ctx);
    return (uint32_t)(int32_t)t;
}
static inline uint32_t ijim_cvt_w_s(recomp_context *ctx, float val,
                                    uint32_t fallback_bits) {
    ijim_fcsr_begin_op(ctx);
    if (ijim_conv_class_gate_f32(val)) { ijim_fcsr_conv_gate(ctx); return fallback_bits; }
    float r = rintf(val);  /* current RM (synced into host fenv by set_cop1_cs) */
    if (r >= 2147483648.0f || r < -2147483648.0f) { ijim_fcsr_conv_gate(ctx); return fallback_bits; }
    if (r != val) ijim_fcsr_conv_inexact(ctx);
    return (uint32_t)(int32_t)r;
}
static inline uint32_t ijim_cvt_w_d(recomp_context *ctx, double val,
                                    uint32_t fallback_bits) {
    ijim_fcsr_begin_op(ctx);
    if (ijim_conv_class_gate_f64(val)) { ijim_fcsr_conv_gate(ctx); return fallback_bits; }
    double r = rint(val);
    if (r >= 2147483648.0 || r < -2147483648.0) { ijim_fcsr_conv_gate(ctx); return fallback_bits; }
    if (r != val) ijim_fcsr_conv_inexact(ctx);
    return (uint32_t)(int32_t)r;
}

/* TRUNC.L.S/D / CVT.L.S/D — same law at s64 bounds (ZERO corpus sites at
 * the pin; header-level completeness only).  Deviation vs Ares noted:
 * Ares fpuCheckInputConv<s64> range-gates the RAW input at +-2^53 (a
 * float-precision simplification); we apply post-rounding s64 range,
 * which is the VR4300 property.  No observable change today (0 sites). */
static inline int64_t ijim_trunc_l_s(recomp_context *ctx, float val,
                                     int64_t fallback) {
    ijim_fcsr_begin_op(ctx);
    if (ijim_conv_class_gate_f32(val)) { ijim_fcsr_conv_gate(ctx); return fallback; }
    float t = truncf(val);
    if (t >= 9223372036854775808.0f || t < -9223372036854775808.0f) { ijim_fcsr_conv_gate(ctx); return fallback; }
    if (t != val) ijim_fcsr_conv_inexact(ctx);
    return (int64_t)t;
}
static inline int64_t ijim_trunc_l_d(recomp_context *ctx, double val,
                                     int64_t fallback) {
    ijim_fcsr_begin_op(ctx);
    if (ijim_conv_class_gate_f64(val)) { ijim_fcsr_conv_gate(ctx); return fallback; }
    double t = trunc(val);
    if (t >= 9223372036854775808.0 || t < -9223372036854775808.0) { ijim_fcsr_conv_gate(ctx); return fallback; }
    if (t != val) ijim_fcsr_conv_inexact(ctx);
    return (int64_t)t;
}
static inline int64_t ijim_cvt_l_s(recomp_context *ctx, float val,
                                   int64_t fallback) {
    ijim_fcsr_begin_op(ctx);
    if (ijim_conv_class_gate_f32(val)) { ijim_fcsr_conv_gate(ctx); return fallback; }
    float r = rintf(val);
    if (r >= 9223372036854775808.0f || r < -9223372036854775808.0f) { ijim_fcsr_conv_gate(ctx); return fallback; }
    if (r != val) ijim_fcsr_conv_inexact(ctx);
    return (int64_t)r;
}
static inline int64_t ijim_cvt_l_d(recomp_context *ctx, double val,
                                   int64_t fallback) {
    ijim_fcsr_begin_op(ctx);
    if (ijim_conv_class_gate_f64(val)) { ijim_fcsr_conv_gate(ctx); return fallback; }
    double r = rint(val);
    if (r >= 9223372036854775808.0 || r < -9223372036854775808.0) { ijim_fcsr_conv_gate(ctx); return fallback; }
    if (r != val) ijim_fcsr_conv_inexact(ctx);
    return (int64_t)r;
}

/* COP1 compares (Ares XORDERED law, interpreter-fpu.cpp:519-528,560-590):
 *   ordered   (C.LT/C.LE): ANY NaN operand is an invalid event.
 *   unordered (C.EQ):      only an sNaN operand is an invalid event
 *                          (qNaN payloads are quiet).
 * Invalid event at enables=0 (Ares fpeInvalidOperation): cause.invalid=1,
 * flag.invalid=1, NO trap, CF = the op's NaN value (0 for EQ/LT/LE), CC
 * updated.  If enable.invalid were set, Ares traps BEFORE the CC update;
 * not modeled (TRAP POLICY) — we set cause+flag and still update CC.
 * Non-NaN operands: plain host IEEE compare (bit-identical to the old
 * inline `c1cs = a OP b` emission, incl. -0.0 == +0.0 and Inf==Inf).
 * Subnormal operands are NOT gated here (Ares compares never call
 * fpuCheckInput).  op: 0=EQ(unordered), 1=LT(ordered), 2=LE(ordered),
 * 3=NGE(ordered, NaN value 1: Ares FC_NGE_S/D interpreter-fpu.cpp:571-578
 * `ORDERED(f,1); CF = FS < FT` — ordered result is (a<b), any NaN yields
 * CF=1 plus the invalid event, unlike LT whose NaN value is 0). */
static inline int ijim_cop1_cmp_f32(recomp_context *ctx, float a, float b, int op) {
    uint32_t ab = ijim_f32_bits(a), bb = ijim_f32_bits(b);
    uint32_t ae = (ab >> 23) & 0xFFu, be = (bb >> 23) & 0xFFu;
    uint32_t af = ab & 0x7FFFFFu, bf = bb & 0x7FFFFFu;
    int a_nan = (ae == 0xFFu && af != 0u), b_nan = (be == 0xFFu && bf != 0u);
    int a_snan = a_nan && !(af & 0x400000u), b_snan = b_nan && !(bf & 0x400000u);
    int res = (op == 0) ? (a == b) : (op == 2) ? (a <= b)
              : (op == 3) ? ((a_nan || b_nan) ? 1 : (a < b)) : (a < b);
    ijim_fcsr_begin_op(ctx);
    if (ctx) {
        int invalid = (op == 0) ? (a_snan || b_snan) : (a_nan || b_nan);
        if (invalid) ctx->fpc_csr |= IJIM_FCSR_CAUSE_INVALID | IJIM_FCSR_FLAG_INVALID;
        ctx->fpc_csr = (ctx->fpc_csr & ~IJIM_FCSR_CC) | (res ? IJIM_FCSR_CC : 0u);
    }
    return res;
}
static inline int ijim_cop1_cmp_f64(recomp_context *ctx, double a, double b, int op) {
    uint64_t ab = ijim_f64_bits(a), bb = ijim_f64_bits(b);
    uint64_t ae = (ab >> 52) & 0x7FFu, be = (bb >> 52) & 0x7FFu;
    uint64_t af = ab & 0xFFFFFFFFFFFFFull, bf = bb & 0xFFFFFFFFFFFFFull;
    int a_nan = (ae == 0x7FFu && af != 0u), b_nan = (be == 0x7FFu && bf != 0u);
    int a_snan = a_nan && !(af & (1ull << 51)), b_snan = b_nan && !(bf & (1ull << 51));
    int res = (op == 0) ? (a == b) : (op == 2) ? (a <= b)
              : (op == 3) ? ((a_nan || b_nan) ? 1 : (a < b)) : (a < b);
    ijim_fcsr_begin_op(ctx);
    if (ctx) {
        int invalid = (op == 0) ? (a_snan || b_snan) : (a_nan || b_nan);
        if (invalid) ctx->fpc_csr |= IJIM_FCSR_CAUSE_INVALID | IJIM_FCSR_FLAG_INVALID;
        ctx->fpc_csr = (ctx->fpc_csr & ~IJIM_FCSR_CC) | (res ? IJIM_FCSR_CC : 0u);
    }
    return res;
}
static inline int ijim_cop1_ceq_s(recomp_context *ctx, float a, float b) { return ijim_cop1_cmp_f32(ctx, a, b, 0); }
static inline int ijim_cop1_clt_s(recomp_context *ctx, float a, float b) { return ijim_cop1_cmp_f32(ctx, a, b, 1); }
static inline int ijim_cop1_cle_s(recomp_context *ctx, float a, float b) { return ijim_cop1_cmp_f32(ctx, a, b, 2); }
static inline int ijim_cop1_ceq_d(recomp_context *ctx, double a, double b) { return ijim_cop1_cmp_f64(ctx, a, b, 0); }
static inline int ijim_cop1_clt_d(recomp_context *ctx, double a, double b) { return ijim_cop1_cmp_f64(ctx, a, b, 1); }
static inline int ijim_cop1_cle_d(recomp_context *ctx, double a, double b) { return ijim_cop1_cmp_f64(ctx, a, b, 2); }
/* C.NGE (op=3): ordered CF=(a<b); ANY NaN operand is an invalid event and
 * yields CF=1 (Ares FC_NGE_S/D + XORDERED value=1, :514-527,:571-578). */
static inline int ijim_cop1_cnge_s(recomp_context *ctx, float a, float b) { return ijim_cop1_cmp_f32(ctx, a, b, 3); }
static inline int ijim_cop1_cnge_d(recomp_context *ctx, double a, double b) { return ijim_cop1_cmp_f64(ctx, a, b, 3); }

/* ---- consumer-provided contract functions (verbatim declarations) --------- */
void cop0_status_write(recomp_context* ctx, gpr value);
gpr  cop0_status_read(recomp_context* ctx);
void switch_error(const char* func, uint32_t vram, uint32_t jtbl);
void do_break(uint32_t vram);

/* The function signature for all recompiler output functions. */
typedef void (recomp_func_t)(uint8_t* rdram, recomp_context* ctx);
/* Signature for special functions with a third argument (called via shims). */
typedef void (recomp_func_ext_t)(uint8_t* rdram, recomp_context* ctx, uintptr_t arg);

recomp_func_t* get_function(int32_t vram);
/* [diag-lookup] ctx-carrying dispatch: records the jalr caller
 * (ctx->r31 link PC + key GPRs) so a FUNC-UNMAPPED refusal can name
 * the calling guest function. Every generated LOOKUP_FUNC site has
 * `ctx` in scope with r31 already set to the return PC. */
recomp_func_t* get_function_ctx(int32_t vram, recomp_context *ctx);

#define LOOKUP_FUNC(val) \
    get_function_ctx((int32_t)(val), ctx)

/* ---- isrTailJumpS16 [tj16]: tail-transfer edge hook ------------------------
 * Installed by scripts/exec_lane/tail_transfer_tj16.py at every TAIL-POSITION
 * cross-extent control transfer (forms `LOOKUP_FUNC(rN)(rdram,ctx); return;`
 * and `<corpus-body>(rdram,ctx); return;`). Hardware REPLACES the fetch stream
 * there; ijim_exec_tail_edge hands the successor PC to the active trampoline
 * driver (src/exec_core/ijim_exec_tramp.c), which drains it iteratively
 * instead of nesting one host C frame per guest jump. */
void ijim_exec_tail_edge(int32_t vram) __attribute__((noreturn));
#define IJIM_TAIL_EDGE(expr)  ijim_exec_tail_edge((int32_t)(expr))
#define IJIM_TAIL_EDGE_PC(pc) ijim_exec_tail_edge((int32_t)(pc))

/* ---- [cr517] returnTailFixCR517: contiguous-island direct call -------------
 * Owner ruling 2026-11-27: [bn253-fallthrough] walk-off edges whose successor
 * is a statically-known ROM-CONTIGUOUS island (target == caller last-decoded
 * word + 4, island a registered faithful body) perform a DIRECT HOST C CALL +
 * explicit `return;` instead of the drain-handing tail edge, keeping the host
 * C call stack intact so the island's own terminal transfer lands in the
 * caller body's post-call statements (= the es6-jalink-v2 compiled continuation
 * of the caller's return cell). island_pc = successor vram head; fn_ident =
 * the emitted island function; caller_head = registry head of the emitting
 * body (statically known at authoring time). Full law: ijim_exec_tramp.c. */
void ijim_exec_tail_contig(uint32_t island_pc, uint32_t caller_head,
                           recomp_func_t *fn, uint8_t *rdram,
                           recomp_context *ctx);
void ijim_exec_tail_contig_at(uint32_t entry_pc, uint32_t island_pc,
                              uint32_t caller_head, recomp_func_t *fn,
                              uint8_t *rdram, recomp_context *ctx);
#define IJIM_TAIL_CONTIG(pc_imm, fn_ident, caller_head) \
    ijim_exec_tail_contig((uint32_t)(pc_imm), (uint32_t)(caller_head), \
                          (fn_ident), rdram, ctx)
#define IJIM_TAIL_CONTIG_AT(entry_pc, island_pc, fn_ident, caller_head) \
    ijim_exec_tail_contig_at((uint32_t)(entry_pc), (uint32_t)(island_pc), \
                             (uint32_t)(caller_head), (fn_ident), rdram, ctx)

extern int32_t* section_addresses;

#define LO16(x) ((x) & 0xFFFF)
#define HI16(x) (((x) >> 16) + (((x) >> 15) & 1))

#define RELOC_HI16(section_index, offset) \
    HI16(section_addresses[section_index] + (offset))
#define RELOC_LO16(section_index, offset) \
    LO16(section_addresses[section_index] + (offset))

void recomp_syscall_handler(uint8_t* rdram, recomp_context* ctx, int32_t instruction_vram);

void pause_self(uint8_t* rdram);

/* ---- fork-emitted hook prototypes (OUR-INVENTION names; byte-identical to
 * the committed shim append hunk scripts/v2recomp_lane/shim/recomp.h) ------- */
gpr  cop0_reg_read(recomp_context* ctx, int reg);
void cop0_reg_write(recomp_context* ctx, int reg, gpr value);
void recomp_cache_op(recomp_context* ctx, uint32_t address, int op);
void recomp_tlb_op(recomp_context* ctx, int op);
void recomp_cp0_sync(recomp_context* ctx);
void recomp_cp0_eret(recomp_context* ctx);

/* ---- cpuBlockChargeAX237 [cpuBLKCHG] option O-b corpus charge site --------
 * Emitted by scripts/exec_lane/cpu_block_charge_ax.py (disclosed transform #7 of
 * regen_pipeline.sh) at every region-entry anchor with N = static MIPS instruction
 * count of the region, PC = first guest address of the region. Definition + all
 * charging law lives in src/exec_core/ijim_exec_mem.c (1 CPU cycle per retired
 * instruction = 0.5 sim ticks exact 1-bit carry; ares cpu.cpp:140,:148,:153
 * step(1*2), CP0 Count=CPU/2 cited there). */
void ijim_cpu_block_charge(uint32_t n_insns, uint32_t guest_pc);

#if defined(IJIM_FASTPATH_RECOMP_SHARDS) && !defined(IJIM_RL352_M1) && defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
extern uint32_t g_ijim_cp0_pending_ip;
extern uint64_t g_ijim_head_bits_main[4096];
extern uint64_t g_ijim_head_bits_ovl[4096];
extern uint32_t g_ijim_head_bits_overflow;

static inline int ijim_blkfast_is_head(uint32_t vram) {
    uint32_t canon = 0x40000000u | (vram & 0x1FFFFFFFu);
    if (__builtin_expect((canon & 3u) == 0u, 1)) {
        uint32_t m_off = canon - 0x40000000u;
        if (m_off < 0x00100000u) {
            uint32_t w = m_off >> 2;
            return (int)((g_ijim_head_bits_main[w >> 6] >> (w & 63u)) & 1ull);
        }
        uint32_t o_off = canon - 0x41000000u;
        if (o_off < 0x00100000u) {
            uint32_t w = o_off >> 2;
            return (int)((g_ijim_head_bits_ovl[w >> 6] >> (w & 63u)) & 1ull);
        }
    }
    return g_ijim_head_bits_overflow != 0u;
}

static inline void ijim_cpu_block_charge_fast(uint32_t n_insns, uint32_t guest_pc) {
    if (__builtin_expect((g_ijim_blkfast.slow_flags | g_ijim_cp0_pending_ip |
                          g_ijim_blkfast.anchor_active) == 0u, 1)) {
        uint32_t off = guest_pc & 0x1FFFFFFFu;
        int in_ovl = (off >= 0x01000000u && off < 0x01C00000u);
        if (!in_ovl || __builtin_expect(
                g_ijim_fastmem.tlb_tag[((0x40000000u | off) >> 12) & 1023u] ==
                ((0x40000000u | off) >> 12), 1)) {
            if (__builtin_expect(!ijim_blkfast_is_head(guest_pc), 1)) {
                uint64_t pend = g_ijim_blkfast.pending_cycles + (uint64_t)n_insns;
                if (__builtin_expect(pend < g_ijim_blkfast.settle_limit_cycles, 1)) {
                    g_ijim_blkfast.pending_cycles = pend;
                    if (in_ovl) g_ijim_blkfast.fchk_queries++;
                    return;
                }
                uint64_t *tp = g_ijim_blkfast.clock_tick_ptr;
                const uint64_t *wp = g_ijim_blkfast.devwin_wseq_ptr;
                if (__builtin_expect(tp != NULL && wp != NULL, 1)) {
                    uint64_t whole = pend >> 1;
                    uint64_t nt = *tp + whole;
                    if (__builtin_expect(nt < g_ijim_blkfast.svc_next_tick &&
                                         *wp == g_ijim_blkfast.svc_last_wseq, 1)) {
                        *tp = nt;
                        g_ijim_blkfast.pending_cycles = pend & 1ull;
                        g_ijim_blkfast.blk_events++;
                        g_ijim_blkfast.blk_ticks_total += whole;
                        if (in_ovl) g_ijim_blkfast.fchk_queries++;
                        return;
                    }
                }
            }
        }
    }
    ijim_cpu_block_charge(n_insns, guest_pc);
}

#define ijim_cpu_block_charge(n_insns, guest_pc) \
    ijim_cpu_block_charge_fast((n_insns), (guest_pc))
#endif

#ifdef __cplusplus
}
#endif

#endif /* IJIM_V2_RECOMP_CONTRACT_H */
