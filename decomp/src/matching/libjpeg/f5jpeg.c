/* MATCHING TIER-1 GROUP TU (21 fns): jpeg_open + jpeg_reset_params + jpeg_destroy_context + get_app0 + get_sof + get_dqt + get_dht + get_sos + decompress_onepass + jpeg_idct_float + initial_setup + decode_mcu_block + jpeg_make_d_derived_tbl_size + jpeg_make_d_derived_tbl_code + jpeg_make_d_derived_tbl_bounds + jpeg_huff_decode + build_ycc_rgb_table + jpeg_decode_tile + jpeg_get_bits + prepare_range_limit_table + jpeg_alloc_row_pool
   union 0x410942c0..0x41096eb4 (11252 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
/* libjpeg v6a (Factor 5 N64 wrapper): f5jpeg.c (jpeg_open) */
#include "f5_ovl_ui_types.h"
#include "types.h"
#include "f5_shared_types.h"

/* --- member 0 (head): jpeg_open --- */
/* libjpeg v6a (Factor 5 N64 wrapper): f5jpeg.c (jpeg_open) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
extern void * heap_alloc(s32, u8);
extern void mem_zero_dcache(void *, s32);
extern u8 jpeg_reset_params();
extern u8 *res_load_by_name(void *);
extern void jpeg_alloc_row_pool();
extern u8 get_app0();
extern u8 get_sof();
extern u8 get_dqt();
extern u8 get_dht();
extern u8 get_sos();

extern void c_memcpy(void *, void *, s32);
extern void heap_free(void *);
extern void prepare_range_limit_table();
extern void build_ycc_rgb_table();
extern u8 g_jpeg_zigzag_order[80];
extern double g_jpeg_aan_idct_scales[8];
extern u8 jpeg_make_d_derived_tbl_size();
extern u8 jpeg_make_d_derived_tbl_code();
extern s32 jpeg_make_d_derived_tbl_bounds();
extern u8 initial_setup();
extern void decode_mcu_block(JpegCtx *ctx, u8 ci, s16 *block);
extern void jpeg_idct_float(JpegCtx *cinfo, u8 ci, s16 *coef_block, s32 out_x, s32 out_y);
extern u8 jpeg_huff_decode(JpegCtx *ctx, u8 idx);
extern s32 jpeg_get_bits(JpegCtx *ctx, u8 nbits);

JpegCtx *jpeg_open(void *filename, void *params, u8 *err_out) {
    JpegCtx *ctx;
    s32 done;
    u8 err;
    ctx = (JpegCtx *)heap_alloc(0x1FE0, 0);
    if (ctx == 0) {
        goto err6;
    }
    mem_zero_dcache(ctx, 0x1FE0);
    err = jpeg_reset_params(ctx, params);
    if (err != 0) {
        goto fail_err;
    }
    ctx->buf_start = (u32)res_load_by_name(filename);
    if (ctx->buf_start == 0) {
        goto err6;
    }
    jpeg_alloc_row_pool(ctx);
    done = 0;
    ctx->cur = ctx->buf_start;
    while (!done) {
        if (*F5_PTR_POSTINC_ADDR(&ctx->cur, u8) != 0xFF) {
            goto err3;
        }
        while (*F5_PTR(u8, ctx->cur) == 0xFF)
            ctx->cur++;
        err = *F5_PTR_POSTINC_ADDR(&ctx->cur, u8);
        switch (err) {
        case M_SOI:
            err = get_app0(ctx);
            goto chk;
        case M_SOF1:
        case M_SOF2:
        case M_SOF3:
        case M_SOF5:
        case M_SOF6:
        case M_SOF7:
        case M_JPG:
        case M_SOF9:
        case M_SOF10:
        case M_SOF11:
        case M_SOF13:
        case M_SOF14:
        case M_SOF15:
            *err_out = 5;
            return 0;
        case M_SOF0:
            err = get_sof(ctx);
            goto chk;
        case M_DQT:
            err = get_dqt(ctx);
            goto chk;
        case M_DHT:
            err = get_dht(ctx);
        chk:
            if (err != 0) {
                goto fail_err;
            }
            break;
        case M_SOS:
            err = get_sos(ctx);
            done = 1;
            if (err != 0) {
                goto fail_err;
            }
            ctx->stream_start = ctx->cur;
            break;
        case M_COM:
            {
            u32 len = (((u32)F5_PTR(u8, ctx->cur)[0] << 8) | F5_PTR(u8, ctx->cur)[1]) - 2;
            u32 i;
            ctx->cur += 2;
            for (i = 0; i < len; i++)
                ctx->cur++;
            break;
        }
        default:
            *err_out = 11;
            return 0;
        }
    }
    *err_out = 0;
    return ctx;
err6:
    *err_out = 6;
    return 0;
err3:
    *err_out = 3;
    return 0;
fail_err:
    *err_out = err;
    return 0;
}

/* --- member 1: jpeg_reset_params --- */
/* libjpeg v6a (Factor 5 N64 wrapper): f5jpeg.c (jpeg_reset_params) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
u8 jpeg_reset_params(JpegCtx *ctx, void *params) {
    c_memcpy(ctx, params, 0x20);
    if (ctx->flags & 1) {
        if (ctx->bright_r < -256 || ctx->bright_r > 256) {
            return 18;
        }
    }
    if (ctx->flags & 2) {
        if (ctx->bright_g < -256 || ctx->bright_g > 256) {
            return 18;
        }
    }
    if (ctx->flags & 4) {
        if (ctx->bright_b < -256 || ctx->bright_b > 256) {
            return 18;
        }
    }
    if (ctx->alloc_flags != 0 && ctx->alloc_flags != 4) {
        return 18;
    }
    if (ctx->range_limit != 0) {
        ctx->range_limit -= 0x100;
        heap_free(F5_PTR(u8, ctx->range_limit));
    }
    if (ctx->range_limit_5bit != 0) {
        ctx->range_limit_5bit -= 0x100;
        heap_free(F5_PTR(u8, ctx->range_limit_5bit));
    }
    prepare_range_limit_table(ctx);
    if (ctx->cr_r_tab != 0) {
        heap_free(F5_PTR(s32, ctx->cr_r_tab));
    }
    if (ctx->cb_b_tab != 0) {
        heap_free(F5_PTR(s32, ctx->cb_b_tab));
    }
    if (ctx->cr_g_tab != 0) {
        heap_free(F5_PTR(s32, ctx->cr_g_tab));
    }
    if (ctx->cb_g_tab != 0) {
        heap_free(F5_PTR(s32, ctx->cb_g_tab));
    }
    build_ycc_rgb_table(ctx);
    if (ctx->out_fmt != 2 && ctx->out_fmt != 4 && ctx->out_fmt != F5_TEX_FMT_I8) {
        return 22;
    }
    ctx->bit_cnt = 0;
    ctx->cur_y = 0;
    ctx->decoded_y = 0;
    ctx->mcu_row_idx = 0;
    ctx->tile_x = 0;
    ctx->tile_y = 0;
    ctx->eoi = 0;
    ctx->cur = ctx->stream_start;
    return 0;
}

/* --- member 2: jpeg_destroy_context --- */
/* libjpeg v6a (Factor 5 N64 wrapper): f5jpeg.c (jpeg_destroy_context) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
void jpeg_destroy_context(JpegCtx *ctx) {
    u8 i;
    if (ctx != 0) {
        for (i = 0; i < 4; i++) {
            if ((ctx->huff_mask >> i) & 1) {
                heap_free((void *)ctx->huff[i].huffsize);
                heap_free(F5_PTR(s32, ctx->huff[i].huffcode));
            }
        }
        for (i = 0; i < 3; i++) {
            if (ctx->comp[i].buf != 0) {
                heap_free(F5_PTR(u8, ctx->comp[i].buf));
            }
        }
        if (ctx->row_ptrs[0] != 0) {
            heap_free(F5_PTR(s16, ctx->row_ptrs[0]));
        }
        if (ctx->range_limit != 0) {
            ctx->range_limit -= 0x100;
            heap_free(F5_PTR(u8, ctx->range_limit));
        }
        if (ctx->range_limit_5bit != 0) {
            ctx->range_limit_5bit -= 0x100;
            heap_free(F5_PTR(u8, ctx->range_limit_5bit));
        }
        if (ctx->cr_r_tab != 0) {
            heap_free(F5_PTR(s32, ctx->cr_r_tab));
        }
        if (ctx->cb_b_tab != 0) {
            heap_free(F5_PTR(s32, ctx->cb_b_tab));
        }
        if (ctx->cr_g_tab != 0) {
            heap_free(F5_PTR(s32, ctx->cr_g_tab));
        }
        if (ctx->cb_g_tab != 0) {
            heap_free(F5_PTR(s32, ctx->cb_g_tab));
        }
        if (ctx->buf_start != 0) {
            heap_free(F5_PTR(u8, ctx->buf_start));
        }
    }
    heap_free(ctx);
}

/* --- member 3: get_app0 --- */
/* libjpeg v6a: jdmarker.c (get_app0) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */


u8 get_app0(JpegCtx *cinfo) {
    App0Sig app0 = { { 0xFF, 0xE0 } };
    JfifSig jfif = { { 'J', 'F', 'I', 'F', 0 } };
    u32 i;
    u16 len, ver;
    u8 xthumb, ythumb;
    for (i = 0; i < 2; i++)
        if (*F5_PTR_POSTINC_ADDR(&cinfo->cur, u8) != app0.app0_sig_bytes[i]) {
            return 3;
        }
    len = (u16)(F5_PTR(u8, cinfo->cur)[0] << 8) | F5_PTR(u8, cinfo->cur)[1];
    cinfo->cur += 2;
    for (i = 0; i < 5; i++)
        if (*F5_PTR_POSTINC_ADDR(&cinfo->cur, u8) != jfif.jfif_sig_bytes[i]) {
            return 3;
        }
    ver = (u16)(F5_PTR(u8, cinfo->cur)[0] << 8) | F5_PTR(u8, cinfo->cur)[1];
    cinfo->cur += 2;
    if (ver != 0x0101) {
        return 4;
    }
    for (i = 0; i < 5; i++)
        cinfo->cur++;
    xthumb = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    ythumb = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    if (xthumb != 0 || ythumb != 0) {
        return 7;
    }
    if ((u32)(cinfo->cur - cinfo->buf_start) != (u32)(len + 4)) {
        return 8;
    }
    return 0;
}

/* --- member 4: get_sof --- */
/* libjpeg v6a: jdmarker.c (get_sof) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
#define MAX(a, b) ((a) > (b) ? (a) : (b))
static __inline__ s32 jdiv_round_up(s32 a, s32 b) {
    s32 t = a - 1;
    return (t + b) / b;
}
u8 get_sof(JpegCtx *cinfo) {
    u8 ci;
    u8 c;
    CompInfo *compptr;
    cinfo->cur += 2;
    c = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    if (c != 8) {
        return 10;
    }
    cinfo->height = (u16)(F5_PTR(u8, cinfo->cur)[0] << 8) | F5_PTR(u8, cinfo->cur)[1];
    cinfo->cur += 2;
    cinfo->width = (u16)(F5_PTR(u8, cinfo->cur)[0] << 8) | F5_PTR(u8, cinfo->cur)[1];
    cinfo->cur += 2;
    if (!(cinfo->flags & 0x10)) {
        if ((cinfo->width % cinfo->param_w) != 0 || (cinfo->height % cinfo->param_h) != 0) {
            return 21;
        }
    }
    cinfo->num_comps = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    if (cinfo->num_comps != 3 && cinfo->num_comps != 1) {
        return 12;
    }
    for (ci = 0; ci < cinfo->num_comps; ci++) {
        cinfo->comp[ci].id = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
        if (cinfo->comp[ci].id != ci + 1) {
            return 19;
        }
        c = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
        cinfo->comp[ci].h_samp = c >> 4;
        cinfo->comp[ci].v_samp = c & 0xF;
        cinfo->comp[ci].quant_idx = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    }
    cinfo->max_h_samp = 1;
    cinfo->max_v_samp = 1;
    for (ci = 0; ci < cinfo->num_comps; ci++) {
        compptr = &cinfo->comp[ci];
        cinfo->max_h_samp = MAX(cinfo->max_h_samp, compptr->h_samp);
        cinfo->max_v_samp = MAX(cinfo->max_v_samp, compptr->v_samp);
    }
    {
        s32 h = cinfo->height - 1;
        s32 d = cinfo->max_v_samp << 3;
        cinfo->mcu_h_px = (h + (h + d) / d) / ((h + d) / d);
    }
    for (ci = 0; ci < cinfo->num_comps; ci++) {
        compptr = &cinfo->comp[ci];
        compptr->downsampled_width = jdiv_round_up(cinfo->width * compptr->h_samp, cinfo->max_h_samp);
        compptr->downsampled_height = jdiv_round_up(cinfo->height * compptr->v_samp, cinfo->max_v_samp);
    }
    return 0;
}

/* --- member 5: get_dqt --- */
/* libjpeg v6a: jdmarker.c (get_dqt) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
u8 get_dqt(JpegCtx *cinfo) {
    float tmp[64];
    u16 len;
    u8 id;
    u16 quantIdx, rowIdx, colIdx;
    len = (u16)(F5_PTR(u8, cinfo->cur)[0] << 8) | F5_PTR(u8, cinfo->cur)[1];
    cinfo->cur += 2;
    len -= 2;
    do {
        id = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
        if (id >= 4) {
            return 9;
        }
        for (quantIdx = 0; quantIdx < 64; quantIdx++)
            tmp[g_jpeg_zigzag_order[quantIdx]] = (float)(*F5_PTR_POSTINC_ADDR(&cinfo->cur, u8));
        cinfo->quant_mask |= (1 << id);
        quantIdx = 0;
        for (rowIdx = 0; rowIdx < 8; rowIdx++) {
            for (colIdx = 0; colIdx < 8; colIdx++) {
                cinfo->quant_tbl[id][quantIdx] = (float)((double)tmp[quantIdx] * g_jpeg_aan_idct_scales[rowIdx] * g_jpeg_aan_idct_scales[colIdx]);
                quantIdx++;
            }
        }
        len -= 65;
    } while (len != 0);
    return 0;
}

/* --- member 6: get_dht --- */
/* libjpeg v6a: jdmarker.c (get_dht) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
u8 get_dht(JpegCtx *cinfo) {
    u16 len = (u16)(F5_PTR(u8, cinfo->cur)[0] << 8) | F5_PTR(u8, cinfo->cur)[1];
    cinfo->cur += 2;
    len -= 2;
    do {
        u8 *bits;
        u8 th, tc;
        s32 index;
        u16 count;
        u8 countIdx;
        u8 err;
        tc = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
        bits = F5_PTR(u8, cinfo->cur);
        th = tc & 0xF;
        tc >>= 4;
        if (tc >= 2 || th >= 2) {
            return 13;
        }
        index = tc + (th << 1);
        count = 0;
        for (countIdx = 0; countIdx < 16; countIdx++)
            count += *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
        cinfo->huff[index].bits = (u32)bits;
        cinfo->huff[index].num_syms = count;
        cinfo->huff[index].huffval = cinfo->cur;
        for (countIdx = 0; countIdx < count; countIdx++)
            cinfo->cur++;
        err = jpeg_make_d_derived_tbl_size(cinfo, index, bits);
        if (err != 0) {
            return err;
        }
        err = jpeg_make_d_derived_tbl_code(cinfo, index);
        if (err != 0) {
            return err;
        }
        jpeg_make_d_derived_tbl_bounds(cinfo, index);
        len = (u16)(len - 17) - count;
        cinfo->huff_mask |= (1 << index);
    } while (len != 0);
    return 0;
}

/* --- member 7: get_sos --- */
/* libjpeg v6a: jdmarker.c (get_sos) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
u8 get_sos(JpegCtx *cinfo) {
    u8 n;
    u8 i;
    u8 c;
    u8 ss, se, ahal;
    cinfo->cur += 2;
    n = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    if (n != cinfo->num_comps) {
        return 12;
    }
    for (i = 0; i < n; i++) {
        u16 w;
        s32 rows;
        s32 r2;
        if (*F5_PTR_POSTINC_ADDR(&cinfo->cur, u8) != i + 1) {
            return 14;
        }
        c = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
        cinfo->comp[i].dc_tbl = c >> 4;
        cinfo->comp[i].ac_tbl = c & 0xF;
        if (!((cinfo->huff_mask >> (c >> 4)) & 1)) {
            return 15;
        }
        if (!((cinfo->huff_mask >> ((c & 0xF) + 1)) & 1)) {
            return 15;
        }
        cinfo->tile_w = cinfo->param_w;
        cinfo->tile_h = cinfo->param_h;
        if (cinfo->flags & 0x20) {
            cinfo->tile_w = (cinfo->width * cinfo->param_w) / cinfo->div_w;
            cinfo->tile_h = (cinfo->height * cinfo->param_h) / cinfo->div_h;
        }
        w = (u16)cinfo->comp[i].downsampled_width;
        rows = (u16)jdiv_round_up(cinfo->tile_h, cinfo->mcu_h_px);
        r2 = (cinfo->tile_h % cinfo->mcu_h_px) ? (u16)(rows + 1) : (u16)rows;
        rows = (u16)(cinfo->mcu_h_px * (u16)r2);
        rows = (u16)(rows >> (cinfo->max_v_samp - cinfo->comp[i].v_samp));
        cinfo->comp[i].buf = (u32)heap_alloc(w * rows, cinfo->alloc_flags);
    }
    ss = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    se = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    ahal = *F5_PTR_POSTINC_ADDR(&cinfo->cur, u8);
    if (ss != 0 || se != 63 || ahal != 0) {
        return 14;
    }
    return initial_setup(cinfo);
}

/* --- member 8: decompress_onepass --- */
/* libjpeg v6a: jdcoefct.c (decompress_onepass) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
s32 decompress_onepass(JpegCtx *cinfo) {
    u8 mcu;
    for (mcu = 0; mcu < cinfo->mcus_per_row; mcu++) {
        u8 bi, ci, blk_idx;
        for (bi = 0; bi < cinfo->blocks_in_mcu; bi++) {
            decode_mcu_block(cinfo, cinfo->mcu_membership[bi], F5_PTR(s16, cinfo->row_ptrs[bi]));
        }
        blk_idx = 0;
        for (ci = 0; ci < cinfo->num_comps; ci++) {
            CompInfo *c = &cinfo->comp[ci];
            s32 out_y = cinfo->cur_y >> (cinfo->max_v_samp - c->v_samp);
            u8 y;
            for (y = 0; y < c->mcu_h; y++) {
                s32 out_x = mcu * c->mcu_sample_w;
                u8 x;
                for (x = 0; x < c->mcu_w; x++) {
                    jpeg_idct_float(cinfo, ci, F5_PTR(s16, cinfo->row_ptrs[blk_idx + x]), out_x, out_y);
                    out_x += 8;
                }
                out_y += 8;
                blk_idx += c->mcu_w;
            }
        }
    }
    cinfo->mcu_row_idx++;
    cinfo->cur_y += cinfo->mcu_h_px;
    return cinfo->mcu_row_idx >= cinfo->mcu_rows_in_scan;
}

/* --- member 9: jpeg_idct_float --- */
/* libjpeg v6a: jidctflt.c (jpeg_idct_float) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
#define DEQUANTIZE(coef, quantval) (((float)(coef)) * (quantval))
#define RANGE_MASK 0x3FF
#define IDESCALE(x, n) (((s32)(x) + (1 << ((n) - 1))) >> (n))
void jpeg_idct_float(JpegCtx *cinfo, u8 ci, s16 *coef_block, s32 out_x, s32 out_y) {
    float tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    float tmp10, tmp11, tmp12, tmp13;
    float z5, z10, z11, z12, z13;
    float *quantptr;
    float *wsptr;
    u8 *outptr;
    u8 *range_limit;
    u32 ctr;
    float workspace[64];

    quantptr = cinfo->quant_tbl[cinfo->comp[ci].quant_idx];
    wsptr = workspace;
    range_limit = &F5_PTR(u8, cinfo->range_limit)[128];
    for (ctr = 8; ctr > 0; ctr--) {
        if (coef_block[8 * 1] == 0 && coef_block[8 * 2] == 0 &&
            coef_block[8 * 3] == 0 && coef_block[8 * 4] == 0 &&
            coef_block[8 * 5] == 0 && coef_block[8 * 6] == 0 &&
            coef_block[8 * 7] == 0) {
            float dcval = DEQUANTIZE(coef_block[8 * 0], quantptr[8 * 0]);
            wsptr[8 * 0] = wsptr[8 * 1] = wsptr[8 * 2] = wsptr[8 * 3] =
            wsptr[8 * 4] = wsptr[8 * 5] = wsptr[8 * 6] = wsptr[8 * 7] = dcval;
            coef_block++;
            quantptr++;
            wsptr++;
            continue;
        }
        tmp0 = DEQUANTIZE(coef_block[8 * 0], quantptr[8 * 0]);
        tmp1 = DEQUANTIZE(coef_block[8 * 2], quantptr[8 * 2]);
        tmp2 = DEQUANTIZE(coef_block[8 * 4], quantptr[8 * 4]);
        tmp3 = DEQUANTIZE(coef_block[8 * 6], quantptr[8 * 6]);
        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;
        tmp13 = tmp1 + tmp3;
        tmp12 = (tmp1 - tmp3) * 1.414213562f - tmp13;
        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;
        tmp4 = DEQUANTIZE(coef_block[8 * 1], quantptr[8 * 1]);
        tmp5 = DEQUANTIZE(coef_block[8 * 3], quantptr[8 * 3]);
        tmp6 = DEQUANTIZE(coef_block[8 * 5], quantptr[8 * 5]);
        tmp7 = DEQUANTIZE(coef_block[8 * 7], quantptr[8 * 7]);
        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;
        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.414213562f;
        z5 = (z10 + z12) * 1.847759065f;
        tmp10 = 1.082392200f * z12 - z5;
        tmp12 = -2.613125930f * z10 + z5;
        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;
        wsptr[8 * 0] = tmp0 + tmp7;
        wsptr[8 * 7] = tmp0 - tmp7;
        wsptr[8 * 1] = tmp1 + tmp6;
        wsptr[8 * 6] = tmp1 - tmp6;
        wsptr[8 * 2] = tmp2 + tmp5;
        wsptr[8 * 5] = tmp2 - tmp5;
        wsptr[8 * 4] = tmp3 + tmp4;
        wsptr[8 * 3] = tmp3 - tmp4;
        coef_block++;
        quantptr++;
        wsptr++;
    }

    wsptr = workspace;
    for (ctr = 0; ctr < 8; ctr++) {
        {
            s32 off = out_x + (out_y + ctr) * cinfo->comp[ci].downsampled_width;
            outptr = &F5_PTR(u8, cinfo->comp[ci].buf)[off];
        }

        tmp10 = wsptr[0] + wsptr[4];
        tmp11 = wsptr[0] - wsptr[4];
        tmp13 = wsptr[2] + wsptr[6];
        tmp12 = (wsptr[2] - wsptr[6]) * 1.414213562f - tmp13;
        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;
        z13 = wsptr[5] + wsptr[3];
        z10 = wsptr[5] - wsptr[3];
        z11 = wsptr[1] + wsptr[7];
        z12 = wsptr[1] - wsptr[7];
        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.414213562f;
        z5 = (z10 + z12) * 1.847759065f;
        tmp10 = 1.082392200f * z12 - z5;
        tmp12 = -2.613125930f * z10 + z5;
        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;
        outptr[0] = range_limit[IDESCALE(tmp0 + tmp7, 3) & RANGE_MASK];
        outptr[7] = range_limit[IDESCALE(tmp0 - tmp7, 3) & RANGE_MASK];
        outptr[1] = range_limit[IDESCALE(tmp1 + tmp6, 3) & RANGE_MASK];
        outptr[6] = range_limit[IDESCALE(tmp1 - tmp6, 3) & RANGE_MASK];
        outptr[2] = range_limit[IDESCALE(tmp2 + tmp5, 3) & RANGE_MASK];
        outptr[5] = range_limit[IDESCALE(tmp2 - tmp5, 3) & RANGE_MASK];
        outptr[4] = range_limit[IDESCALE(tmp3 + tmp4, 3) & RANGE_MASK];
        outptr[3] = range_limit[IDESCALE(tmp3 - tmp4, 3) & RANGE_MASK];
        wsptr += 8;
    }
}

/* --- member 10: initial_setup --- */
/* libjpeg v6a: jdinput.c (initial_setup) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
static __inline__ s32 jdiv_up(s32 a, s32 b) {
    s32 t = a - 1;
    return (t + b) / b;
}
u8 initial_setup(JpegCtx *cinfo) {
    u32 ci;
    {
        s32 w = cinfo->width - 1;
        s32 b = cinfo->max_h_samp << 3;
        cinfo->mcus_per_row = (w + b) / b;
    }
    {
        s32 h = cinfo->height - 1;
        s32 b = cinfo->max_v_samp << 3;
        cinfo->mcu_rows_in_scan = (h + b) / b;
    }
    cinfo->blocks_in_mcu = 0;
    for (ci = 0; ci < cinfo->num_comps; ci++) {
        CompInfo *compptr = &cinfo->comp[ci];
        s32 blocks;
        compptr->width_in_blocks = jdiv_up(cinfo->width * compptr->h_samp, cinfo->max_h_samp << 3);
        compptr->height_in_blocks = jdiv_up(cinfo->height * compptr->v_samp, cinfo->max_v_samp << 3);
        compptr->mcu_w = compptr->h_samp;
        compptr->mcu_h = compptr->v_samp;
        compptr->mcu_blocks = compptr->mcu_w * compptr->mcu_h;
        compptr->mcu_sample_w = compptr->mcu_w << 3;
        blocks = compptr->mcu_blocks;
        if (cinfo->blocks_in_mcu + blocks > 16) {
            return 17;
        }
        while (blocks-- > 0)
            cinfo->mcu_membership[cinfo->blocks_in_mcu++] = ci;
        compptr->last_dc = 0;
    }
    return 0;
}

/* --- member 11: decode_mcu_block --- */
/* libjpeg v6a: jdhuff.c (decode_mcu_block) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
static __inline__ s32 huff_extend(s32 x, s32 s) {
    return (x < (1 << (s - 1))) ? (x + ((-1 << s) + 1)) : x;
}
void decode_mcu_block(JpegCtx *ctx, u8 ci, s16 *block) {
    s32 s, r, k;
    s16 diff;
    u8 dc_idx, ac_idx;
    mem_zero_dcache(block, 0x80);
    diff = 0;
    dc_idx = ctx->comp[ci].dc_tbl << 1;
    ac_idx = (ctx->comp[ci].ac_tbl << 1) + 1;
    s = jpeg_huff_decode(ctx, dc_idx);
    if (s != 0) {
        diff = jpeg_get_bits(ctx, (u8)s);
        diff = (diff < (1 << (s - 1))) ? (s16)(diff + (s16)((-1 << s) + 1)) : diff;
    }
    {
        s16 v = diff + ctx->comp[ci].last_dc;
        ctx->comp[ci].last_dc = v;
        block[0] = v;
    }
    for (k = 1; k < 64; k++) {
        s = jpeg_huff_decode(ctx, ac_idx);
        r = s >> 4;
        s &= 15;
        if (s != 0) {
            k += r;
            r = jpeg_get_bits(ctx, (u8)s);
            block[g_jpeg_zigzag_order[k]] = huff_extend(r, s);
        } else {
            if (r != 15) {
                break;
            }
            k += 15;
        }
    }
}

/* --- member 12: jpeg_make_d_derived_tbl_size --- */
/* libjpeg v6a: jdhuff.c (jpeg_make_d_derived_tbl_size) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
u8 jpeg_make_d_derived_tbl_size(JpegCtx *ctx, s32 idx_in, u8 *bits) {
    u8 idx = (u8)idx_in;
    s32 symbolCount = 0;
    s32 codeLen, lenCount;
    for (codeLen = 1; codeLen <= 16; codeLen++) {
        lenCount = (s32)bits[codeLen - 1];
        if (lenCount < 0 || symbolCount + lenCount > 256) {
            return 16;
        }
        while (lenCount--) {
            symbolCount++;
        }
    }
    ctx->huff[idx].huffsize = (F5Ptr32)(u32)heap_alloc(symbolCount + 1, ctx->alloc_flags);
    if (ctx->huff[idx].huffsize == 0) {
        return 6;
    }
    symbolCount = 0;
    for (codeLen = 1; codeLen <= 16; codeLen++) {
        lenCount = (s32)bits[codeLen - 1];
        while (lenCount--) {
            ((s8 *)ctx->huff[idx].huffsize)[symbolCount++] = (s8)codeLen;
        }
    }
    ((s8 *)ctx->huff[idx].huffsize)[symbolCount] = 0;
    ctx->huff[idx].lastk = symbolCount;
    return 0;
}

/* --- member 13: jpeg_make_d_derived_tbl_code --- */
/* libjpeg v6a: jdhuff.c (jpeg_make_d_derived_tbl_code) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
u8 jpeg_make_d_derived_tbl_code(JpegCtx *ctx, s32 idx_in) {
    u8 idx = (u8)idx_in;
    s32 k = 0;
    s32 code = 0;
    s32 si = *F5_PTR(s8, ctx->huff[idx].huffsize);
    while (((s8 *)ctx->huff[idx].huffsize)[k] != 0) {
        while (((s8 *)ctx->huff[idx].huffsize)[k] == si) {
            k++;
            code++;
        }
        if (code >= (1 << si)) {
            return 16;
        }
        code <<= 1;
        si++;
    }
    ctx->huff[idx].huffcode = (u32)heap_alloc(k * 4, ctx->alloc_flags);
    if (ctx->huff[idx].huffcode == 0) {
        return 6;
    }
    k = 0;
    code = 0;
    si = F5_PTR(s8, ctx->huff[idx].huffsize)[0];
    while (F5_PTR(s8, ctx->huff[idx].huffsize)[k] != 0) {
        while (F5_PTR(s8, ctx->huff[idx].huffsize)[k] == si) {
            F5_PTR(s32, ctx->huff[idx].huffcode)[k] = code;
            code++;
            k++;
        }
        code <<= 1;
        si++;
    }
    return 0;
}

/* --- member 14: jpeg_make_d_derived_tbl_bounds --- */
/* libjpeg v6a: jdhuff.c (jpeg_make_d_derived_tbl_bounds) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
s32 jpeg_make_d_derived_tbl_bounds(JpegCtx *ctx, s32 huffTblIndex_in) {
    u8 huffTblIndex = (u8)huffTblIndex_in;
    HuffTbl *ht = &ctx->huff[huffTblIndex];
    s32 codeCountRunning = 0;
    s32 codeLengthIndex;
    for (codeLengthIndex = 1; codeLengthIndex <= 16; codeLengthIndex++) {
        if ((F5_PTR_LOAD(&ht->bits, u8))[codeLengthIndex - 1] != 0) {
            ht->valoffset[codeLengthIndex] = codeCountRunning - (F5_PTR_LOAD(&ht->huffcode, s32))[codeCountRunning];
            codeCountRunning += (F5_PTR_LOAD(&ht->bits, u8))[codeLengthIndex - 1];
            ht->maxcode[codeLengthIndex] = (F5_PTR_LOAD(&ht->huffcode, s32))[codeCountRunning - 1];
        } else {
            ht->maxcode[codeLengthIndex] = -1;
            ht->valoffset[codeLengthIndex] = -1;
        }
    }
    ht->maxcode[17] = 0xFFFFF;
    if (!(huffTblIndex & 1)) {
        u32 i;
        for (i = 0; i <= ht->lastk; i++) {
            if ((F5_PTR_LOAD(&ht->huffval, u8))[i] >= 16) {
                return 0x10;
            }
        }
    }
    return 0;
}

/* --- member 15: jpeg_huff_decode --- */
/* libjpeg v6a: jdhuff.c (jpeg_huff_decode) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
u8 jpeg_huff_decode(JpegCtx *ctx, u8 idx) {
    s32 l = 1;
    s32 code;
    HuffTbl *ht = &ctx->huff[idx];
    if (ctx->bit_cnt == 0) {
        u8 b;
        ctx->bit_cnt = 8;
        b = (!ctx->eoi) ? *F5_PTR_POSTINC_ADDR(&ctx->cur, u8) : 0;
        ctx->bit_buf = b;
        if (b == 0xFF) {
            if (*F5_PTR_POSTINC_ADDR(&ctx->cur, u8) == 0xD9) {
                ctx->eoi = 1;
            }
        }
        ctx->bit_cnt--;
        code = (ctx->bit_buf >> 7) & 1;
        ctx->bit_buf <<= 1;
    } else {
        ctx->bit_cnt--;
        ctx->bit_buf <<= 1;
        code = (ctx->bit_buf >> 8) & 1;
    }
    while (code > ht->maxcode[l]) {
        code <<= 1;
        if (ctx->bit_cnt == 0) {
            u8 b;
            ctx->bit_cnt = 8;
            b = (!ctx->eoi) ? *F5_PTR_POSTINC_ADDR(&ctx->cur, u8) : 0;
            ctx->bit_buf = b;
            if (b == 0xFF) {
                if (*F5_PTR_POSTINC_ADDR(&ctx->cur, u8) == 0xD9) {
                    ctx->eoi = 1;
                }
            }
            ctx->bit_cnt--;
            code |= (ctx->bit_buf >> 7) & 1;
            ctx->bit_buf <<= 1;
        } else {
            ctx->bit_cnt--;
            ctx->bit_buf <<= 1;
            code |= (ctx->bit_buf >> 8) & 1;
        }
        l++;
    }
    if (l >= 17) {
        code = 0;
        l = 1;
    }
    return F5_PTR(u8, ht->huffval)[code + ht->valoffset[l]];
}

/* --- member 16: build_ycc_rgb_table --- */
/* libjpeg v6a: jdcolor.c (build_ycc_rgb_table) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
void build_ycc_rgb_table(JpegCtx *cinfo) {
    float coeffs[16];
    s32 normIndex, yccValue;
    if (cinfo->flags & 8) {
        for (normIndex = 0; normIndex < 4; normIndex++)
            coeffs[normIndex] = cinfo->ycc_coeffs[normIndex];
    } else {
        coeffs[0] = 1.402f;
        coeffs[1] = 1.772f;
        coeffs[2] = 0.71414f;
        coeffs[3] = 0.34414f;
    }
    cinfo->cr_r_tab = (u32)heap_alloc(0x400, cinfo->alloc_flags);
    cinfo->cb_b_tab = (u32)heap_alloc(0x400, cinfo->alloc_flags);
    cinfo->cr_g_tab = (u32)heap_alloc(0x400, cinfo->alloc_flags);
    cinfo->cb_g_tab = (u32)heap_alloc(0x400, cinfo->alloc_flags);
    for (normIndex = 0, yccValue = -128; normIndex <= 255; normIndex++, yccValue++) {
        (F5_PTR_LOAD(&cinfo->cr_r_tab, s32))[normIndex] = ((s32)(coeffs[0] * 65536.0f + 0.5f) * yccValue + 0x8000) >> 16;
        (F5_PTR_LOAD(&cinfo->cb_b_tab, s32))[normIndex] = ((s32)(coeffs[1] * 65536.0f + 0.5f) * yccValue + 0x8000) >> 16;
        (F5_PTR_LOAD(&cinfo->cr_g_tab, s32))[normIndex] = -((s32)(coeffs[2] * 65536.0f + 0.5f)) * yccValue;
        (F5_PTR_LOAD(&cinfo->cb_g_tab, s32))[normIndex] = -((s32)(coeffs[3] * 65536.0f + 0.5f)) * yccValue + 0x8000;
    }
}

/* --- member 17: jpeg_decode_tile --- */
/* libjpeg v6a (Factor 5 N64 wrapper): f5jpeg.c (jpeg_decode_tile) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
s32 jpeg_decode_tile(JpegCtx *ctx, u8 *dst, u8 swizzle) {
    u8 *lim_r;
    u8 *lim_g;
    u8 *lim_b;
    s32 out_idx;
    s32 y_stride;
    u16 y, x;
    u8 px;
    s32 row_swiz;
    u16 sx, sy;
    if (*(u32 *)&ctx->tile_x == *(u32 *)&ctx->width) {
        return 0;
    }
    if ((s32)ctx->decoded_y < (s32)(ctx->tile_y + ctx->tile_h)) {
        s16 remain = ctx->decoded_y - ctx->tile_y;
        if (remain > 0) {
            s16 ci;
            for (ci = 0; ci < ctx->num_comps; ci++) {
                c_memcpy(F5_PTR(u8, ctx->comp[ci].buf), &F5_PTR(u8, ctx->comp[ci].buf)[ctx->comp[ci].downsampled_width * ctx->tile_h], remain * ctx->comp[ci].downsampled_width);
            }
            ctx->cur_y = remain;
        } else {
            ctx->cur_y = 0;
        }
        while ((s32)ctx->decoded_y < (s32)(ctx->tile_y + ctx->tile_h)) {
            decompress_onepass(ctx);
            ctx->decoded_y += ctx->mcu_h_px;
        }
    }
    lim_r = F5_PTR(u8, ctx->range_limit);
    if (ctx->flags & 1) {
        lim_r += ctx->bright_r;
    }
    lim_g = F5_PTR(u8, ctx->range_limit);
    if (ctx->flags & 2) {
        lim_g += ctx->bright_g;
    }
    lim_b = F5_PTR(u8, ctx->range_limit);
    if (ctx->flags & 4) {
        lim_b += ctx->bright_b;
    }
    out_idx = 0;
    y_stride = ctx->comp[0].downsampled_width;
    if (ctx->out_fmt == F5_TEX_FMT_I4) {
        for (y = 0; y < ctx->param_h; y++) {
            row_swiz = (y & 1) * 4;
            for (x = ctx->tile_x; x < ctx->tile_x + ctx->param_w; x++) {
                px = F5_PTR(u8, ctx->comp[0].buf)[x + y * y_stride];
                if (!swizzle) {
                    if (x & 1) {
                        dst[out_idx++] |= px & 0xF0;
                    }
                    else {
                        dst[out_idx] = px >> 4;
                    }
                } else {
                    if (x & 1) {
                        dst[out_idx++ ^ row_swiz] |= px >> 4;
                    }
                    else {
                        dst[out_idx ^ row_swiz] = px & 0xF0;
                    }
                }
            }
        }
    } else if (ctx->out_fmt == F5_TEX_FMT_I8) {
        for (y = 0; y < ctx->param_h; y++) {
            row_swiz = (y & 1) * 4;
            for (x = ctx->tile_x; x < ctx->tile_x + ctx->param_w; x++) {
                if (ctx->flags & 0x20) {
                    sx = ctx->tile_x + (x * ctx->width) / ctx->div_w;
                    sy = (y * ctx->height) / ctx->div_h;
                    px = F5_PTR(u8, ctx->comp[0].buf)[sx + sy * y_stride];
                } else {
                    px = F5_PTR(u8, ctx->comp[0].buf)[x + y * y_stride];
                }
                if (!swizzle) {
                    dst[out_idx++] = px;
                }
                else {
                    dst[out_idx++ ^ row_swiz] = px;
                }
            }
        }
    } else if (ctx->out_fmt == F5_TEX_FMT_RGBA16) {
        u8 h_shift, v_shift;
        s16 dy;
        s32 w_param, c_stride;
        w_param = ctx->param_w;
        c_stride = ctx->comp[1].downsampled_width;
        h_shift = ctx->max_h_samp - ctx->comp[1].h_samp;
        v_shift = ctx->max_v_samp - ctx->comp[1].v_samp;
        mem_zero_dcache(ctx->dither, 0x1800);
        for (y = 0; y < ctx->param_h; y++) {
            dy = (y != 0 && y != ctx->param_h - 1) ? ((y & 1) ? 1 : -1) : 0;
            row_swiz = (y & 1) * 2;
            for (x = 0; x < ctx->param_w; x++) {
                s32 c_off, dx;
                u32 cb, cr;
                s16 r, g, b;
                s32 d_idx;
                if (ctx->flags & 0x20) {
                    sx = ctx->tile_x + (x * ctx->width) / ctx->div_w;
                    sy = (y * ctx->height) / ctx->div_h;
                    px = F5_PTR(u8, ctx->comp[0].buf)[sx + sy * y_stride];
                    c_off = (sx >> h_shift) + (sy >> v_shift) * c_stride;
                } else {
                    sx = x + ctx->tile_x;
                    px = F5_PTR(u8, ctx->comp[0].buf)[sx + y * y_stride];
                    c_off = (sx >> h_shift) + (y >> v_shift) * c_stride;
                }
                dx = 0;
                if (sx != 0 && sx < ctx->width - 1) {
                    dx = (x & 1) ? 1 : -1;
                }
                {
                    u32 cb0 = F5_PTR(u8, ctx->comp[1].buf)[c_off] * 10, cr0 = F5_PTR(u8, ctx->comp[2].buf)[c_off] * 10;
                    c_off += dx;
                    cb0 += F5_PTR(u8, ctx->comp[1].buf)[c_off] * 3;
                    cr0 += F5_PTR(u8, ctx->comp[2].buf)[c_off] * 3;
                    c_off += dy * c_stride;
                    cb = (cb0 + F5_PTR(u8, ctx->comp[1].buf)[c_off] * 3) >> 4;
                    cr = (cr0 + F5_PTR(u8, ctx->comp[2].buf)[c_off] * 3) >> 4;
                }
                r = lim_r[px + F5_PTR(s32, ctx->cr_r_tab)[cr]];
                g = lim_g[px + ((F5_PTR(s32, ctx->cb_g_tab)[cb] + F5_PTR(s32, ctx->cr_g_tab)[cr]) >> 16)];
                b = lim_b[px + F5_PTR(s32, ctx->cb_b_tab)[cb]];
                d_idx = x + y * w_param;
                r = lim_r[ctx->dither[d_idx][0] + r];
                g = lim_g[ctx->dither[d_idx][1] + g];
                b = lim_b[ctx->dither[d_idx][2] + b];
                if (!swizzle) {
                    ((u16 *)dst)[out_idx++] = (b >> 3) | ((g >> 3) << 5) | ((r >> 3) << 10);
                }
                else {
                    ((u16 *)dst)[out_idx++ ^ row_swiz] = ((b >> 3) << 1) | ((g >> 3) << 6) | ((r >> 3) << 11);
                }
                r &= 7;
                g &= 7;
                b &= 7;
                if (x != ctx->param_w - 1) {
                    d_idx = (x + 1) + y * w_param;
                    ctx->dither[d_idx][0] += r >> 1;
                    ctx->dither[d_idx][1] += g >> 1;
                    ctx->dither[d_idx][2] += b >> 1;
                }
                if (x != 0) {
                    if (y != ctx->param_h - 1) {
                        ctx->dither[(x - 1) + (y + 1) * w_param][0] += (r * 3) >> 4;
                        ctx->dither[d_idx][1] += (g * 3) >> 4;
                        ctx->dither[d_idx][2] += (b * 3) >> 4;
                    }
                }
                if (y != ctx->param_h - 1) {
                    d_idx = x + (y + 1) * w_param;
                    ctx->dither[d_idx][0] += (r * 5) >> 4;
                    ctx->dither[d_idx][1] += (g * 5) >> 4;
                    ctx->dither[d_idx][2] += (b * 5) >> 4;
                }
            }
        }
    }
    ctx->tile_x += ctx->tile_w;
    if (ctx->tile_x == ctx->width) {
        ctx->tile_x = 0;
        ctx->tile_y += ctx->tile_h;
    }
    return 1;
}

/* --- member 18: jpeg_get_bits --- */
/* libjpeg v6a: jdhuff.c (jpeg_get_bits) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
s32 jpeg_get_bits(JpegCtx *ctx, u8 nbits) {
    u8 i;
    s32 val = 0;
    for (i = 0; i < nbits; i++) {
        val <<= 1;
        if (ctx->bit_cnt == 0) {
            u8 b;
            ctx->bit_cnt = 8;
            b = (!ctx->eoi) ? *F5_PTR_POSTINC_ADDR(&ctx->cur, u8) : 0;
            ctx->bit_buf = b;
            if (b == 0xFF) {
                if (*F5_PTR_POSTINC_ADDR(&ctx->cur, u8) == 0xD9) {
                    ctx->eoi = 1;
                }
            }
            ctx->bit_cnt--;
            val += (ctx->bit_buf >> 7) & 1;
            ctx->bit_buf <<= 1;
        } else {
            ctx->bit_cnt--;
            ctx->bit_buf <<= 1;
            val += (ctx->bit_buf >> 8) & 1;
        }
    }
    return val;
}

/* --- member 19: prepare_range_limit_table --- */
/* libjpeg v6a: jdmaster.c (prepare_range_limit_table) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
void prepare_range_limit_table(JpegCtx *cinfo) {
    u8 *rangeBuf = heap_alloc(0x580, cinfo->alloc_flags);
    u8 *rangeLimitPtr;
    s32 byteIdx;
    mem_zero_dcache(rangeBuf, 0x580);
    rangeLimitPtr = rangeBuf + 0x100;
    cinfo->range_limit = (u32)rangeLimitPtr;
    for (byteIdx = 0; byteIdx < 0x100; byteIdx++) {
        F5_PTR(u8, cinfo->range_limit)[byteIdx] = byteIdx;
    }
    rangeLimitPtr += 0x80;
    for (byteIdx = 0x80; byteIdx < 0x200; byteIdx++) {
        rangeLimitPtr[byteIdx] = 0xFF;
    }
    c_memcpy(rangeLimitPtr + 0x380, F5_PTR(u8, cinfo->range_limit), 0x80);
    cinfo->range_limit_5bit = (u32)heap_alloc(0x580, cinfo->alloc_flags);
    c_memcpy(F5_PTR(u8, cinfo->range_limit_5bit), rangeBuf, 0x580);
    for (byteIdx = 0; byteIdx < 0x580; byteIdx++) {
        F5_PTR(u8, cinfo->range_limit_5bit)[byteIdx] >>= 3;
    }
    cinfo->range_limit_5bit += 0x100;
}

/* --- member 20: jpeg_alloc_row_pool --- */
/* libjpeg v6a (Factor 5 N64 wrapper): f5jpeg.c (jpeg_alloc_row_pool) */
     
 /* sizeof == 0x20 */
 /* sizeof == 0xA8 */
 /* sizeof == 0x2C */
 /* sizeof == 0x1FE0 */
void jpeg_alloc_row_pool(JpegCtx *ctx) {
    u8 *base = heap_alloc(0x800, ctx->alloc_flags);
    u8 i;
    for (i = 0; i < 16; i++) {
        ctx->row_ptrs[i] = (u32)(base + (i << 7));
    }
}
