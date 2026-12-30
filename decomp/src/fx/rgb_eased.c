/* MATCHING TIER-1 GROUP TU (2 fns): rgb_tex_quad_sum_sample + tex_rgb_expand_copy
   union 0x41006800..0x41006edc (1756 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"

extern void *heap_alloc(u32, u16);
extern void c_memcpy(u8 *, u8 *, s32);
extern void heap_free(u8 *);

/* --- member 0 (head): rgb_tex_quad_sum_sample --- */

void rgb_tex_quad_sum_sample(s32 *out, u8 *tex, s32 stride, f32 x, f32 y) {
    s32 ix0 = (s32)x;
    s32 iy0 = (s32)y;
    s32 ix1 = (s32)(x + 0.5f);
    s32 iy1 = (s32)(y + 0.5f);
    u8 *p0 = tex + (ix0 + iy0 * stride) * 3;
    u8 *p1;
    u8 *p2;
    u8 *p3;

    out[0] = p0[0];
    out[1] = p0[1];
    out[2] = p0[2];
    p1 = tex + (ix1 + iy0 * stride) * 3;
    out[0] += p1[0];
    out[1] += p1[1];
    out[2] += p1[2];
    p2 = tex + (ix0 + iy1 * stride) * 3;
    out[0] += p2[0];
    out[1] += p2[1];
    out[2] += p2[2];
    p3 = tex + (ix1 + iy1 * stride) * 3;
    out[0] += p3[0];
    out[1] += p3[1];
    out[2] += p3[2];
    out[0] = (out[0] + 2) >> 2;
    out[1] = (out[1] + 2) >> 2;
    out[2] = (out[2] + 2) >> 2;
}

/* --- member 1: tex_rgb_expand_copy --- */


#define STORE_CLAMP(dst, idx, out) \
    (dst)[(idx)++] = ((out)[0] < 0x100) ? (out)[0] : 0xFF; \
    (dst)[(idx)++] = ((out)[1] < 0x100) ? (out)[1] : 0xFF; \
    (dst)[(idx)++] = ((out)[2] < 0x100) ? (out)[2] : 0xFF;

void tex_rgb_expand_copy(TexDesc *t) {
    s32 out[16];
    u8 *src_copy;
    u8 *dst;
    s32 w;
    s32 h;
    s32 hw;
    s32 hh;
    s32 sz;
    s32 step_y;
    f32 step_x;
    s32 idx;
    s32 x_s;
    s32 y_s;
    s32 x_out;
    s32 y_out;

    w = (s16)t->tile_w;
    h = (s16)t->tile_h;
    if (w >= 3 || h >= 3) {
        if (((u32)t->flags & 7) == 3) {
            sz = w * h * 3;
            hw = (s16)t->tile_w >> 1;
            hh = (s16)t->tile_h >> 1;
            dst = F5_PTR(u8, t->pixels);
            src_copy = heap_alloc(sz, 0);
            c_memcpy(src_copy, dst, sz);
            {
                f32 sy = (f32)(h - 2) / (f32)(hh - 2);
                step_x = (f32)(w - 2) / (f32)(hw - 2);
                step_y = (s32)sy;
            }
            rgb_tex_quad_sum_sample(out, src_copy, w, 0.0f, 0.0f);
            dst[0] = out[0];
            dst[1] = out[1];
            dst[2] = out[2];
            idx = 3;
            x_s = 1;
            for (x_out = 1; x_out < hw - 1; x_out++) {
                f32 xf = (f32)x_s;
                rgb_tex_quad_sum_sample(out, src_copy, w, xf, 0.0f);
                STORE_CLAMP(dst, idx, out);
                x_s = (s32)(xf + step_x);
            }
            rgb_tex_quad_sum_sample(out, src_copy, w, (f32)(w - 1), 0.0f);
            dst[idx++] = out[0];
            dst[idx++] = out[1];
            dst[idx++] = out[2];
            y_s = 1;
            for (y_out = 1; y_out < hh - 1; y_out++) {
                rgb_tex_quad_sum_sample(out, src_copy, w, 0.0f, (f32)y_s);
                STORE_CLAMP(dst, idx, out);
                x_s = 1;
                for (x_out = 1; x_out < hw - 1; x_out++) {
                    f32 xf = (f32)x_s;
                    rgb_tex_quad_sum_sample(out, src_copy, w, xf, (f32)y_s);
                    STORE_CLAMP(dst, idx, out);
                    x_s = (s32)(xf + step_x);
                }
                rgb_tex_quad_sum_sample(out, src_copy, w, (f32)w - 1.0f, (f32)y_s);
                y_s += step_y;
                STORE_CLAMP(dst, idx, out);
            }
            rgb_tex_quad_sum_sample(out, src_copy, w, 0.0f, (f32)(h - 1));
            dst[idx++] = out[0];
            dst[idx++] = out[1];
            dst[idx++] = out[2];
            x_s = 1;
            for (x_out = 1; x_out < hw - 1; x_out++) {
                f32 xf = (f32)x_s;
                rgb_tex_quad_sum_sample(out, src_copy, w, xf, (f32)(h - 1));
                STORE_CLAMP(dst, idx, out);
                x_s = (s32)(xf + step_x);
            }
            rgb_tex_quad_sum_sample(out, src_copy, w, (f32)(w - 1), (f32)(h - 1));
            dst[idx++] = out[0];
            dst[idx++] = out[1];
            dst[idx] = out[2];
            heap_free(src_copy);
            t->tile_w = hw;
            t->tile_h = hh;
        }
    }
}