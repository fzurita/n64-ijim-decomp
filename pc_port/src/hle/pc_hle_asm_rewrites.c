/* pc_hle_asm_rewrites.c — Phase 2a link-closure C rewrites of ASM-only
 * bodies (rom_match/rom_build/asm/nonmatchings/). Each function cites
 * its ASM source file:line range. Semantics were transliterated from the
 * instruction streams; guest cache ops are no-ops on the host (coherent)
 * and COP0 Status/TLB sequences map onto the pc_hle shadow state.
 * See pc_port_phase2a FINDINGS for the per-symbol table + smoke vectors. */
#include "pc_hle.h"
#include "pc_guestmem.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

/* g_tlb_pager_lru_head is a DATA word (its .s is a 1080-byte NOP sled in
 * text), bound at its guest VA like the sibling g_tlb_pager_lru_tail.. cells
 * in data_symbols.S. The store TU level_load_buffers_zero_init assigns
 * it ((s32)0), so an absolute binding (not a function) is correct. */
__asm__(".globl g_tlb_pager_lru_head\n\t.set g_tlb_pager_lru_head, 0x40000454\n");

/* ------------------------------------------------------------------ */
/* c_memcpy — asm/nonmatchings/main/c_memcpy.s:3-45. Plain byte copy
 * with a 16-byte word path; guest-visible result is memcpy(dst,src,n)
 * (cache hint dropped). Return value unused by ASM ($v0 undefined). */
void c_memcpy(void *dst, const void *src, int32_t n)
{
    if (n > 0)
        memcpy(dst, src, (size_t)n);
}

/* mem_zero_dcache — asm/nonmatchings/main/mem_zero_dcache.s:3-40.
 * Zeroes n bytes at dst (byte/word paths + cache hints). */
void mem_zero_dcache(void *dst, int32_t n)
{
    if (n > 0)
        memset(dst, 0, (size_t)n);
}

/* math_scalar_util_3 — asm/nonmatchings/main/math_scalar_util_3.s.
 * Matrices are 12 floats: 3x3 rotation (indices 0..8, stride 3) +
 * translation vec3 (indices 9..11). out rotation = A3x3 * B3x3;
 * out_t = A3x3 * B_t + A_t.
 * Retail MIPS ASM loads all 12 floats of a and b into FP registers before
 * storing to out, and callers routinely alias out == b or out == a
 * (e.g. matrix_scale_mul, attract_logo_presentation). Buffer in tmp[12]. */
void math_scalar_util_3(const float *a, const float *b, float *out)
{
    float tmp[12];
    int r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++)
            tmp[r * 3 + c] = a[r * 3 + 0] * b[c] + a[r * 3 + 1] * b[3 + c] +
                             a[r * 3 + 2] * b[6 + c];
        tmp[9 + r] = a[r * 3 + 0] * b[9] + a[r * 3 + 1] * b[10] +
                     a[r * 3 + 2] * b[11] + a[9 + r];
    }
    memcpy(out, tmp, sizeof(tmp));
}

/* math_scalar_util_4 — .../math_scalar_util_4.s: out = A3x3 * v + A_t.
 * Alias-safe (callers pass out == v, e.g. attract_logo_presentation). */
void math_scalar_util_4(const float *a, const float *v, float *out)
{
    float tmp[3];
    int r;
    for (r = 0; r < 3; r++)
        tmp[r] = a[r * 3 + 0] * v[0] + a[r * 3 + 1] * v[1] +
                 a[r * 3 + 2] * v[2] + a[9 + r];
    memcpy(out, tmp, sizeof(tmp));
}

/* math_scalar_util_5 — .../math_scalar_util_5.s: out = A3x3 * v.
 * Alias-safe (callers may pass out == v). */
void math_scalar_util_5(const float *a, const float *v, float *out)
{
    float tmp[3];
    int r;
    for (r = 0; r < 3; r++)
        tmp[r] = a[r * 3 + 0] * v[0] + a[r * 3 + 1] * v[1] +
                 a[r * 3 + 2] * v[2];
    memcpy(out, tmp, sizeof(tmp));
}

/* math_scalar_util_6 — .../math_scalar_util_6.s: out = b x c (cross).
 * Alias-safe (retail ASM loads b[0..2] and c[0..2] before storing out). */
void math_scalar_util_6(float *out, const float *b, const float *c)
{
    float x = b[1] * c[2] - b[2] * c[1];
    float y = b[2] * c[0] - b[0] * c[2];
    float z = b[0] * c[1] - b[1] * c[0];
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* mtx_inverse_3x3 — .../mtx_inverse_3x3.s: inverts top-left 3x3 of the
 * 3x4 input, translation row = -(t . inv rows). Reciprocal constant is
 * the float at guest 0x40021A80 = 1.0f (retail bytes 3f800000, verified
 * against the ROM image in the phase-2a lane). Alias-safe when out == in:
 * retail ASM loads in[9..11] before storing out[9..11]. */
void mtx_inverse_3x3(float *out, const float *in)
{
    float a00 = in[0], a01 = in[1], a02 = in[2];
    float a10 = in[3], a11 = in[4], a12 = in[5];
    float a20 = in[6], a21 = in[7], a22 = in[8];
    float tx = in[9], ty = in[10], tz = in[11];
    float c00 = a11 * a22 - a21 * a12;
    float d_a = a10 * a21 - a20 * a11;
    float d_b = a20 * a12 - a10 * a22;
    float det = a00 * c00 + a01 * d_b + a02 * d_a;
    float s = 1.0f / det;
    float tmp[12];

    tmp[0] = c00 * s;
    tmp[1] = (a21 * a02 - a01 * a22) * s;
    tmp[2] = (a01 * a12 - a11 * a02) * s;
    tmp[3] = d_b * s;
    tmp[4] = (a00 * a22 - a20 * a02) * s;
    tmp[5] = (a10 * a02 - a00 * a12) * s;
    tmp[6] = d_a * s;
    tmp[7] = (a20 * a01 - a00 * a21) * s;
    tmp[8] = (a00 * a11 - a10 * a01) * s;
    tmp[9] = -(tx * tmp[0] + ty * tmp[1] + tz * tmp[2]);
    tmp[10] = -(tx * tmp[3] + ty * tmp[4] + tz * tmp[5]);
    tmp[11] = -(tx * tmp[6] + ty * tmp[7] + tz * tmp[8]);
    memcpy(out, tmp, sizeof(tmp));
}

/* rand_next — .../rand_next.s:3-13. state at guest VA 0x40046740
 * (multi_w_40046740, also bound as a data symbol): state *= 0xA8351D63
 * (32-bit), return (state >> 6) & 0x7FFF. */
extern uint32_t multi_w_40046740; /* data_symbols.S absolute binding */
uint32_t rand_next(void)
{
    uint32_t s = *(volatile uint32_t *)pc_guest_cptr(0x40046740u);
    s *= 0xA8351D63u;
    *(volatile uint32_t *)pc_guest_ptr(0x40046740u) = s;
    return (s >> 6) & 0x7FFFu;
}

/* rand_seed_set — .../rand_seed_set.s:3-5: stores the
 * argument word to the same 0x40046740 state cell (seed setter). */
void rand_seed_set(uint32_t v)
{
    *(volatile uint32_t *)pc_guest_ptr(0x40046740u) = v;
}

/* sixteen_cell_yield_sweep — asm/nonmatchings/overlay/
 * sixteen_cell_yield_sweep.s:3-12: zero 16 words at guest VA
 * 0x4004A4C0 (lui 0x4004 / ori 0xA4C0, 16 x sw $zero stepping +4). */
void sixteen_cell_yield_sweep(void)
{
    uint32_t *p = (uint32_t *)pc_guest_ptr(0x4004A4C0u);
    int i;
    for (i = 0; i < 16; i++)
        p[i] = 0;
}

/* entry_point_init_pass — .../main/entry_point_init_pass.s:3-22:
 * 31x COP0 TLB invalidate (mtc0 idx/ctx/entryhi/entrylo + tlbwi).
 * Host VM owns translation: guest-visible effect is nil in the mirror
 * model, so this is a deliberate no-op (TODO never: TLB is host-side). */
void entry_point_init_pass(void)
{
}

/* sithPlayerActions_JumpForward — asm/nonmatchings/overlay/sithPlayerActions_JumpForward.s:
 * 1-8 (module ovl_mod_062 spans exactly 0x4105d760..0x4105d770): loads
 * f0 = flt@0x410B881C, f2 = flt@0x410B8820 then falls through. No store
 * exists in the island; the matched caller (sithPuppet_DefaultCallback)
 * treats it as void(void*). HLE: perform the loads (observable only via
 * the FP regs the fallthrough would consume — not reproducible in C),
 * no side effects. TODO-HLE2B if a boot path ever depends on the
 * continuation at 0x4105d770. */
/* sithPlayerActions_JumpForward — retail MIPS 0x4105d760 loads
 * $f0 = *(f32*)0x410B881C (0.4f) and $f2 = *(f32*)0x410B8820 (0.75f)
 * and falls straight through into sithPlayerControls_StartJumpVelocity
 * (0x4105d770). Delegate directly to the compat C body which loads the
 * same two guest-memory constants. */
extern void sithPlayerControls_StartJumpVelocity(void *pThing);
void sithPlayerActions_JumpForward(void *arg)
{
    sithPlayerControls_StartJumpVelocity(arg);
}

/* rsp_matrix_pack — asm/nonmatchings/main/rsp_matrix_pack.s:3-11 plus
 * its continuation island main_island_40021aa0.s:1-58 (the 28-byte entry
 * does cache writeback of dst[0..0x40) then falls into the island; the
 * island calls its own tail at 0x40021ad4 three times). Per group
 * j=0..3 (src column j: elements src[j], src[j+4], src[j+8], src[j+12]):
 *   j = 0, 1, 2 (basis cols X/Y/Z): bits(e) += 0x08000000 (lui 0x800, * 2^16)
 *   j = 3       (translation col):  bits(e) += 0x0C000000 (lui 0xC00, * 2^24)
 *   c = (s32)(float)bits [cvt.w.s]
 *   ints  block words[2j..2j+1]  @ dst+8j:  ((c>>16) pairs)
 *   fracs block words[8+2j..]    @ dst+32+8j: (c & 0xFFFF pairs)
 * Host u32 stores follow the port convention (matched DL emitters write
 * host-order words into the mirror). */
static uint32_t pack_convert(float f, uint32_t exp_add)
{
    uint32_t bits;
    float g;
    memcpy(&bits, &f, 4);
    bits += exp_add;
    memcpy(&g, &bits, 4);
    /* Retail MIPS 0x40021af4 uses cvt.w.s (round-to-nearest-even), not trunc.w.s. */
    return (uint32_t)(int32_t)lrintf(g);
}

void rsp_matrix_pack(void *dst, const float *src)
{
    uint32_t w[16];
    int j;
    for (j = 0; j < 4; j++) {
        uint32_t exp_add = (j < 3) ? 0x08000000u : 0x0C000000u;
        uint32_t c0 = pack_convert(src[j], exp_add);
        uint32_t c1 = pack_convert(src[j + 4], exp_add);
        uint32_t c2 = pack_convert(src[j + 8], exp_add);
        uint32_t c3 = pack_convert(src[j + 12], exp_add);
        w[2 * j + 0] = (((c0 >> 16) & 0xFFFFu) << 16) | ((c1 >> 16) & 0xFFFFu);
        w[2 * j + 1] = (((c2 >> 16) & 0xFFFFu) << 16) | ((c3 >> 16) & 0xFFFFu);
        w[8 + 2 * j + 0] = (((c0 & 0xFFFFu)) << 16) | (c1 & 0xFFFFu);
        w[8 + 2 * j + 1] = (((c2 & 0xFFFFu)) << 16) | (c3 & 0xFFFFu);
    }
    memcpy(dst, w, sizeof(w));
}

/* codec_backref_decompress — asm/nonmatchings/overlay/
 * codec_backref_decompress.s (module ovl_mod_013 NON_MATCHING body at
 * rom_build/src/overlay/ovl_mod_013.c:57-130). Raw BE header (4 B):
 *   hdr = (src[0]<<24)|(src[1]<<16)|(src[2]<<8)|src[3]
 *   dst_end = dst + (hdr >> 8); mode16 = (hdr & 0xFF) != 0.
 * Token != 0 mode: literal run (ctrl<0x80): (ctrl&0x7F)+1 bytes;
 * backref: off=BE16 next2, len=(ctrl&0x7F)+4 copies from dst-off
 * (byte-wise, first byte at dst-off-1+1... see asm copy loop).
 * Mode 0: backref len=((ctrl&0x7F)>>3)+3, off=byte|((ctrl&7)<<8). */
void codec_backref_decompress(const uint8_t *src, uint8_t *dst)
{
    uint32_t hdr;
    uint8_t *dst_end;
    const uint8_t *p;
    uint32_t ctrl;
    int mode16;

    hdr = ((uint32_t)src[0] << 24) | ((uint32_t)src[1] << 16) |
          ((uint32_t)src[2] << 8)  | (uint32_t)src[3];
    p = src + 4;
    dst_end = dst + (hdr >> 8);
    mode16 = (hdr & 0xFFu) != 0;

    ctrl = *p; /* first token byte already fetched by ASM head */
    while (dst < dst_end) {
        if ((ctrl & 0x80u) == 0) {
            uint32_t lit = (ctrl & 0x7Fu) + 1;
            p++;
            while (lit-- > 0)
                *dst++ = *p++;
        } else if (mode16) {
            uint32_t off = ((uint32_t)p[1] << 8) | p[2];
            uint32_t len = (ctrl & 0x7Fu) + 4;
            const uint8_t *s;
            p += 3;
            s = dst - off - 1; /* ASM loads -1($10) first: off is dist-1 */
            while (len-- > 0)
                *dst++ = *s++;
        } else {
            uint32_t off = (uint32_t)p[1] | ((ctrl & 7u) << 8);
            uint32_t len = ((ctrl & 0x7Fu) >> 3) + 3;
            const uint8_t *s;
            p += 2;
            s = dst - off - 1;
            while (len-- > 0)
                *dst++ = *s++;
        }
        if (dst >= dst_end)
            break;
        ctrl = *p;
    }
}

/* rle_zero_fill_writer — asm/nonmatchings/overlay/
 * rle_zero_fill_writer.s + NON_MATCHING body ovl_mod_013.c:11-46.
 * Signed ctrl byte: >=0 zero-fill run of ctrl+3; <0 literal run of
 * ctrl+0x81 bytes copied from src. Stops when dst reaches dst_end
 * (checked after each run when the next ctrl is fetched). */
void rle_zero_fill_writer(const int8_t *src, uint8_t *dst, const uint8_t *dst_end)
{
    int32_t ctrl = *src++;
    for (;;) {
        if (ctrl >= 0) {
            int32_t n = ctrl + 3;
            while (n-- > 0)
                *dst++ = 0;
        } else {
            int32_t n = ctrl + 0x81;
            while (n-- > 0)
                *dst++ = (uint8_t)*src++;
        }
        if (dst >= dst_end)
            return;
        ctrl = *src++;
    }
}
