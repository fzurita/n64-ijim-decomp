/* ijim_v2 — memory model selftest: width-consistency law + alias-view agreement.
 * Pure logic; runs no guest code. [tj16]: section 2/3 previously PINNED the
 * compensating XORs (byte p^3 / half p^2) that violated CROSS-WIDTH agreement
 * against the linear-BE word placement (guest lw(A)==W yet guest lbu(A)==LSB(W)
 * — root cause of the __osIntOffTable dispatch livelock; see the cure law at
 * l2_substrate/mem.h). The pinned expectations below encode the CURED law and
 * section 5b asserts cross-width agreement directly, which nothing pre-[tj16]
 * ever checked. */
#include "test_util.h"
#include "l2_substrate/mem.h"
#include "l2_substrate/tlb.h"

int main(void) {
    printf("[test_mem] width-consistency + four alias views\n");

    /* 1. Swizzle involutions: swizzle(swizzle(p)) == p for every width. */
    for (uint32_t p = 0; p < 256; p++) {
        CHECK(ijim_swizzle_byte(ijim_swizzle_byte(p)) == p, "byte swizzle involution");
        CHECK(ijim_swizzle_half(ijim_swizzle_half(p)) == p, "half swizzle involution");
        CHECK(ijim_swizzle_word(ijim_swizzle_word(p)) == p, "word swizzle identity");
    }

    /* 2. [tj16] WIDTH-CONSISTENCY LAW: word placement is linear big-endian,
     * so every sub-word index must be the IDENTITY (ares n64/rdram Word array
     * + ares/memory/writable.hpp:55 data[address & mask], no permutation). */
    CHECK(ijim_swizzle_byte(0x400u) == 0x400u, "byte index identity (0x400->0x400)");
    CHECK(ijim_swizzle_half(0x400u) == 0x400u, "half index identity (0x400->0x400)");
    CHECK(ijim_swizzle_word(0x400u) == 0x400u, "word index identity (0x400->0x400)");

    /* 3. Byte indices keep bytes inside their word-aligned 4-byte group and
     * are distinct across the group (identity trivially qualifies). */
    for (uint32_t base = 0; base < 64; base += 4) {
        int seen[4] = {0,0,0,0};
        int ok = 1;
        for (uint32_t k = 0; k < 4; k++) {
            uint32_t s = ijim_swizzle_byte(base + k);
            if (s < base || s >= base + 4) { ok = 0; break; }
            seen[s - base] = 1;
        }
        int perm = ok && seen[0] && seen[1] && seen[2] && seen[3];
        CHECK(perm, "byte swizzle is a permutation within each aligned word");
    }

    /* 4. Four alias views resolve to ONE physical range. */
    uint32_t off = 0x1234u;  /* arbitrary base-RDRAM offset < 8 MiB */
    uint32_t views[4];
    views[IJIM_VIEW_KUSEG]    = ijim_view_base(IJIM_VIEW_KUSEG)    + off;
    views[IJIM_VIEW_HANDLE]   = ijim_view_base(IJIM_VIEW_HANDLE)   + off;
    views[IJIM_VIEW_CACHED]   = ijim_view_base(IJIM_VIEW_CACHED)   + off;
    views[IJIM_VIEW_UNCACHED] = ijim_view_base(IJIM_VIEW_UNCACHED) + off;
    for (int i = 0; i < 4; i++) {
        uint32_t p = 0xDEAD;
        int rc = ijim_mem_translate(views[i], &p);
        CHECK(rc == 0 && p == off, "alias view translates to the same physical offset");
    }

    /* 5. Per-width round-trip through the backing store. */
    ijim_mem_t m;
    CHECK(ijim_mem_init(&m) == 0, "rdram init (8 MiB)");
    uint32_t a = 0x8000u;  /* 4-aligned base-RDRAM address */
    CHECK(ijim_mem_write8(&m, a, 0xA5u) == 0, "write8");
    uint8_t b8 = 0;
    CHECK(ijim_mem_read8(&m, a, &b8) == 0 && b8 == 0xA5u, "read8 round-trip");
    CHECK(ijim_mem_write16(&m, a, 0xBEEFu) == 0, "write16");
    uint16_t b16 = 0;
    CHECK(ijim_mem_read16(&m, a, &b16) == 0 && b16 == 0xBEEFu, "read16 round-trip");
    CHECK(ijim_mem_write32(&m, a, 0xDEADBEEFu) == 0, "write32");
    uint32_t b32 = 0;
    CHECK(ijim_mem_read32(&m, a, &b32) == 0 && b32 == 0xDEADBEEFu, "read32 round-trip");

    /* 5b. [tj16] CROSS-WIDTH AGREEMENT (the property NO pre-[tj16] test ever
     * asserted, which let the intra-word-reversed byte view survive): a word
     * store must be visible lane-by-lane through byte reads at A..A+3 in MIPS
     * big-endian order, and sub-word stores must recompose into the word
     * exactly as a MIPS guest observes. */
    CHECK(ijim_mem_write32(&m, a, 0x00040808u) == 0, "write32 xwidth seed");
    {
        static const uint8_t want[4] = { 0x00, 0x04, 0x08, 0x08 };
        int xw = 1;
        for (int k = 0; k < 4; k++) {
            uint8_t bv = 0xFF;
            if (ijim_mem_read8(&m, a + (uint32_t)k, &bv) != 0 || bv != want[k])
                xw = 0;
        }
        CHECK(xw, "lbu(A+k) sees MSB-first lanes of lw(A) (MIPS BE linearity)");
    }
    CHECK(ijim_mem_write8(&m, a + 1, 0xABu) == 0, "write8 xwidth poke");
    CHECK(ijim_mem_read32(&m, a, &b32) == 0 && b32 == 0x00AB0808u,
          "byte poke recomposes into the big-endian word");

    /* 6. Cross-view agreement on ONE physical byte/word.
     * Write a word via CACHED view, read it back via all four views. */
    uint32_t coff = 0x9000u;
    uint32_t va_cached = ijim_view_base(IJIM_VIEW_CACHED) + coff;
    CHECK(ijim_mem_write32(&m, va_cached, 0x01020304u) == 0, "write32 via CACHED view");
    for (int i = 0; i < 4; i++) {
        uint32_t v = ijim_view_base((ijim_view_t)i) + coff;
        uint32_t got = 0;
        int rc = ijim_mem_read32(&m, v, &got);
        CHECK(rc == 0 && got == 0x01020304u, "all four views read the same physical word");
    }

    /* 7. Overlay window is NOT resolved by the base mask: with no TLB table
     * loaded it must REFUSE (proving the base mask never fakes the overlay as
     * identity). The measured overlay resolution lives in test_tlb. */
    CHECK(ijim_tlb_is_placeholder() == 0, "TLB placeholder is deleted (measured model)");
    uint32_t pp = 0xDEADBEEF;
    int orc = ijim_mem_translate(0x41000000u, &pp);
    CHECK(orc != 0, "overlay VA without a loaded TLB table REFUSES (no identity)");

    ijim_mem_free(&m);
    TEST_RESULT();
}
