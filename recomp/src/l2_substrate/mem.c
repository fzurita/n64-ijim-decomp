/* ijim_v2 — L2 memory model implementation.
 *
 * Width-consistent big-endian RDRAM over a single 8 MiB backing range with
 * four alias views. Big-endian (MIPS) word/half assembly so the model matches
 * guest byte order; sub-word indices are IDENTITY relative to the linear-BE
 * word placement ([tj16] width-consistency cure — law comment at the swizzle
 * helpers in l2_substrate/mem.h).
 */
#include "l2_substrate/mem.h"
#include "l2_substrate/mem_fast.h"   /* [kkAccessorInline330] C1: the always_inline
                                     * impl layer this file wraps. */
#include "l2_substrate/tlb.h"

#include <stdlib.h>
#include <stdio.h>      /* [yra760Y] stderr witness rows only */
#include <string.h>

uint32_t ijim_view_base(ijim_view_t v) {
    switch (v) {
        case IJIM_VIEW_KUSEG:    return 0x00000000u;
        case IJIM_VIEW_HANDLE:   return 0x40000000u;
        case IJIM_VIEW_CACHED:   return 0x80000000u;
        case IJIM_VIEW_UNCACHED: return 0xA0000000u;
        default:                 return 0x00000000u;
    }
}

ijim_view_t ijim_view_of(uint32_t vaddr) {
    /* Top 3 bits select the region. 0x0/0x4 -> KUSEG/HANDLE, 0x8 -> CACHED,
     * 0xA/0xB -> UNCACHED. We map by the canonical base each view carries. */
    uint32_t top = (vaddr >> 29) & 0x7u;   /* bits 29..31 */
    switch (top) {
        case 0x0: return IJIM_VIEW_KUSEG;     /* 0x0_______ */
        case 0x2: return IJIM_VIEW_HANDLE;    /* 0x4_______ */
        case 0x4: return IJIM_VIEW_CACHED;    /* 0x8_______ */
        case 0x5: return IJIM_VIEW_UNCACHED;  /* 0xA_______ */
        default:  return IJIM_VIEW_KUSEG;     /* unmapped region: caller must range-check */
    }
}

int ijim_mem_init(ijim_mem_t *m) {
    if (!m) return -1;
    /* [of92] 64KiB-aligned zeroed store: the ONLY semantic change is the
     * alignment class of the single physical RDRAM buffer (contents stay
     * all-zero at init, free() accepts it identically). Rationale (cited
     * substrate law): the rdp_backend arms the REAL renderer over this
     * buffer via RDP::CommandProcessor, which imports it through
     * VK_EXT_external_memory_host (parallel-rdp @1cecd04
     * parallel-rdp/rdp_device.cpp:81-89); upstream's own contract is
     * integration_example.cpp:455-458: "The imported base pointer must be
     * sufficiently aligned to support external host memory. 64 KiB is good
     * enough" with Util::memalign_calloc(64 * 1024, size). glibc calloc of
     * 8 MiB yields mmap pages whose offset mod 64K was witness-stably
     * 0xB010 here (40/40 boots), so ijim_rdp_be_arm_png refused the organic
     * feed with IJIM_RDP_BE_E_ARGS (arm_common alignment law). Zero guest
     * visibility: no boot stdout line carries the base address; default
     * boots re-proven byte-identical. */
    m->phys = (uint8_t *)aligned_alloc(65536u, IJIM_RDRAM_SIZE);
    if (!m->phys) return -2;
    memset(m->phys, 0, IJIM_RDRAM_SIZE);        /* calloc-equivalent zeroing */
    m->size = IJIM_RDRAM_SIZE;
    return 0;
}

void ijim_mem_free(ijim_mem_t *m) {
    if (m && m->phys) { free(m->phys); m->phys = NULL; m->size = 0; }
}

/* [kbLeafChain329] B2: the translation leaf and the big-endian byte-placement
 * leaves used to live HERE as file-statics. [perfAccessorInlineKKC330] C1 moved
 * them VERBATIM into `l2_substrate/mem_fast.h` (renamed with the `ijim_mem_`
 * prefix so the header cannot collide with a consumer's own helpers) because the
 * width-accessor impls that fold them have to be visible in exec_core's TU, not
 * just this one. This file now includes that header and wraps it.
 *
 * The public chokepoint symbols are unchanged:
 *   ijim_mem_translate / ijim_mem_read8/16/32 / ijim_mem_write8/16/32
 * every out-of-TU caller (os_sched walker admission, vi/ai origin resolution,
 * pi/si DMA staging, the RDP backend smoke TUs, the ctest suites) still links
 * and behaves exactly as before. */

int ijim_mem_translate(uint32_t vaddr, uint32_t *paddr_out) {
    return ijim_mem_translate_impl(vaddr, paddr_out);
}

/* [kkAccessorInline330] C1: the READ bodies moved verbatim to
 * `ijim_mem_read{8,16,32}_impl` in mem_fast.h; these are the thin public
 * wrappers that preserve the external symbols. The read accessors are PURE
 * (no observer, no counter, no side effect beyond `*out`), which is exactly why
 * they are safe to fold into another TU. */

int ijim_mem_read8(const ijim_mem_t *m, uint32_t vaddr, uint8_t *out) {
    return ijim_mem_read8_impl(m, vaddr, out);
}

int ijim_mem_read16(const ijim_mem_t *m, uint32_t vaddr, uint16_t *out) {
    return ijim_mem_read16_impl(m, vaddr, out);
}

int ijim_mem_read32(const ijim_mem_t *m, uint32_t vaddr, uint32_t *out) {
    return ijim_mem_read32_impl(m, vaddr, out);
}

/* OPTIONAL WRITE OBSERVER (lane tcbLinkPoisonS10; law comment in mem.h).
 * One branch when uninstalled; the observer runs synchronously inside the
 * chokepoint so old/new are the exact before/after of THIS write.
 *
 * [kkAccessorInline330] C1b: the storage was `static ijim_mem_write_obs_fn
 * g_wobs` (file-static). The write bodies moved verbatim to
 * `ijim_mem_write{8,16,32}_impl` in mem_fast.h so exec_core can fold them, and
 * a fold needs the observer reachable from the folding TU — so the variable is
 * now ONE external definition named `ijim_mem_write_observer` (declared extern
 * in mem_fast.h). What is preserved exactly:
 *   - the ONLY sanctioned writer is still `ijim_mem_set_write_observer()`;
 *   - the observer call sits in the SAME position relative to the store
 *     (old value read -> observer(old,new) -> store), which is what the S10
 *     contract "observed synchronously inside the chokepoint, observation ONLY"
 *     actually rests on — not on the variable's linkage;
 *   - NULL default, so every binary/suite that never installs one is unchanged.
 * The widened surface is one read-only-by-convention global. It is called out in
 * the impl doc as the single non-zero public-surface delta of this wave. */
__attribute__((weak)) extern void ijim_exec_fastmem_refresh(void);

ijim_mem_write_obs_fn ijim_mem_write_observer;
void ijim_mem_set_write_observer(ijim_mem_write_obs_fn fn) {
    ijim_mem_write_observer = fn;
    if (ijim_exec_fastmem_refresh) ijim_exec_fastmem_refresh();
}

/* ---- [yra760Y] L2-model landing witness (lane yieldResumeAlignYRA760) -----
 * Every guest-RAM byte/half/word committed through the l2 write chokepoints —
 * PI staging tails (pi.c :367/:371), SI pad + PIF copies (si.c :262/:621),
 * EEPROM, audio drains — is INVISIBLE to the exec store-watch by construction
 * (different layer, no width routing). Ride #5 arms this via env when the
 * poison signature points at a subword splice (see impl report AMENDMENT-2:
 * ROM has ZERO aligned-word occurrences of 0x40044BCE but 212 of its low byte
 * pair, and the healthy cell keeps its upper halfword). Rows print normalized
 * PA + raw vaddr + value + host return address; resolve ra offline with the
 * anchor idiom: bias = <runtime anchor printed once below> - nm g_yra760y_anchor
 * in the artifact, then addr2line (ra - bias). Observation only; one memoized
 * getenv; span test is two compares on the hot path while armed, zero extra
 * work while unarmed (single memo load+branch); capped flood guard.          */
uint32_t g_yra760y_anchor;                        /* nm-visible identity word */
static int yra760y_armed(void)
{
    static int v = -1;
    if (__builtin_expect(v < 0, 0)) v = getenv("IJIM_DBG_YRA760_L2SPAN") ? 1 : 0;
    return v;
}
static uint64_t g_yra760y_n;
static void yra760y_note(const char *cls, uint32_t vaddr, uint32_t val,
                         unsigned wbits, const void *ra)
{
    const uint32_t pa = vaddr & 0x1FFFFFFFu;      /* belts target direct maps */
    if (pa < 0x00479E0u || pa >= 0x0047A20u) return;
    if (++g_yra760y_n == 1ull)
        fprintf(stderr, "[yra760Y] anchor=%p\n", (void *)&g_yra760y_anchor);
    if (g_yra760y_n > 500ull) {
        if (g_yra760y_n == 501ull)
            fprintf(stderr, "[yra760Y] SUPPRESSED beyond 500 rows\n");
        return;
    }
    fprintf(stderr, "[yra760Y] %s W%u pa=0x%08X vaddr=0x%08X val=0x%08X "
                    "ra=%p\n", cls, wbits, pa, vaddr, val, ra);
}

int ijim_mem_write8(ijim_mem_t *m, uint32_t vaddr, uint8_t v) {
    int rc = ijim_mem_write8_impl(m, vaddr, v);
    if (__builtin_expect(yra760y_armed(), 0) && rc == 0)
        yra760y_note("L2", vaddr, v, 8, __builtin_return_address(0));
    return rc;
}

int ijim_mem_write16(ijim_mem_t *m, uint32_t vaddr, uint16_t v) {
    int rc = ijim_mem_write16_impl(m, vaddr, v);
    if (__builtin_expect(yra760y_armed(), 0) && rc == 0)
        yra760y_note("L2", vaddr, v, 16, __builtin_return_address(0));
    return rc;
}

int ijim_mem_write32(ijim_mem_t *m, uint32_t vaddr, uint32_t v) {
    int rc = ijim_mem_write32_impl(m, vaddr, v);
    if (__builtin_expect(yra760y_armed(), 0) && rc == 0)
        yra760y_note("L2", vaddr, v, 32, __builtin_return_address(0));
    return rc;
}
