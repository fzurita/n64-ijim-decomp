#ifndef IJIM_F5JPEG_TYPES_H
#define IJIM_F5JPEG_TYPES_H

/*
 * Authoritative unified struct layout, compile-time MIPS32 ABI assertions,
 * rodata survival map, and 21-function API for Factor 5's N64 IJG libjpeg v6a
 * + f5jpeg decoder TU (0x410942C0..0x41096EB4 / RAM 0x810942C0..0x81096EB4).
 *
 * All 21 matched CUs in rom_build/src/matching/libjpeg/ compile EQUAL-RAW
 * directly against this exact JpegParams / HuffTbl / CompInfo / JpegCtx layout.
 *
 * Host / 64-bit little-endian adoption notes:
 *  1) sizeof(JpegCtx) == 0x1FE0 (8160 B) assumes 32-bit pointers (MIPS32/N64 ABI
 *     or guest arena 32-bit offsets). On 64-bit native hosts, pointer fields
 *     are 8 bytes unless modeled as guest u32 handles; do not mix host sizeof()
 *     with guest heap_alloc(0x1FE0, 0) / mem_zero_dcache(..., 0x1FE0).
 *  2) CompInfo.downsampled_width (+0x08) is s32: get_sof stores s32 at +0x08,
 *     and get_sos reads (u16)ctx->comp[i].downsampled_width (which MIPS32
 *     big-endian compiles to `lhu +0x0A`, low 16 bits on BE). On little-endian
 *     hosts always read via (u16)c->downsampled_width, never raw offset +0x0A.
 *  3) HuffTbl.maxcode[18] (+0x14) and HuffTbl.valoffset[18] (+0x5C) are
 *     1-indexed (indices 1..16; sentinel maxcode[17] = 0xFFFFF). Note that on
 *     the standalone unit store, jpeg_make_d_derived_tbl_bounds.c previously
 *     shifted maxcode/valoffset by +4 via pad_14 so 0-based [l-1] landed at
 *     +0x18/+0x60; both views are unified here onto 1-based [l] indexing.
 *  4) Every retail marker/header length read in get_app0/get_sof/get_dqt/get_dht/
 *     jpeg_open uses big-endian byte reconstruction `(u16)(cur[0] << 8) | cur[1]`.
 *     Do NOT run host jd_prewalk() length byte-swaps when executing these bodies.
 *  5) jpeg_decode_tile() (out_fmt == 2, RGBA5551) intentionally preserves
 *     retail's stale-d_idx Floyd-Steinberg write on G and B (`ctx->dither[d_idx]`)
 *     for 100% pixel-exact retail fidelity.
 *  6) Rodata survival map (0x410BAC20..0x410BADDC, 444 B, verified byte-exact):
 *     - 0x410BAC20 (80 B) : g_jpeg_zigzag_order   u8[80] zigzag table (get_dqt, decode_mcu_block)
 *     - 0x410BAC70 (64 B) : g_jpeg_aan_idct_scales    double[8] AAN scale factors (get_dqt)
 *     - 0x410BACB0 (252 B): base_p_410bacb0    u32[63] jpeg_open marker jump table
 *                           (dissolves completely when executing jpeg_open.c's C switch!)
 *     - 0x410BADAC (4 B)  : cursor_b_410badac  {0xFF, 0xE0, 0x00, 0x00} APP0 sig (get_app0)
 *     - 0x410BADB0 (8 B)  : cursor_w_410badb0  "JFIF\0\0\0\0" APP0 sig (get_app0)
 *     - 0x410BADB8 (4 B)  : ro_flt_410badb8    1.847759065f (0x3FEC835E) IDCT twiddle (jpeg_idct_float)
 *     - 0x410BADBC (4 B)  : ro_flt_410badbc    1.082392200f (0x3F8A8BD4) IDCT twiddle (jpeg_idct_float)
 *     - 0x410BADC0 (4 B)  : ro_flt_410badc0   -2.613125930f (0xC0273D75) IDCT twiddle (jpeg_idct_float)
 *     - 0x410BADC4 (24 B) : ro_flt_410badc4..d8 6x f32 YCbCr constants (build_ycc_rgb_table)
 */

#include "types.h"

/* Standard IJG libjpeg v6a marker byte values (jdmarker.c) */
typedef enum JpegMarker {
    M_SOF0  = 0xC0,
    M_SOF1  = 0xC1,
    M_SOF2  = 0xC2,
    M_SOF3  = 0xC3,
    M_DHT   = 0xC4,
    M_SOF5  = 0xC5,
    M_SOF6  = 0xC6,
    M_SOF7  = 0xC7,
    M_JPG   = 0xC8,
    M_SOF9  = 0xC9,
    M_SOF10 = 0xCA,
    M_SOF11 = 0xCB,
    M_SOF13 = 0xCD,
    M_SOF14 = 0xCE,
    M_SOF15 = 0xCF,
    M_SOI   = 0xD8,
    M_EOI   = 0xD9,
    M_SOS   = 0xDA,
    M_DQT   = 0xDB,
    M_COM   = 0xFE
} JpegMarker;

typedef struct JpegParams {
    /* 0x000 */ u8 param_w;
    /* 0x001 */ u8 param_h;
    /* 0x002 */ u8 flags;          /* 0x01/0x02/0x04 bright R/G/B, 0x08 custom ycc_coeffs, 0x10 skip SOF0 div check, 0x20 tile scale */
    /* 0x003 */ u8 out_fmt;        /* 2 = RGBA5551 + Floyd-Steinberg, 4 = CI4, 5 = CI8/I8 */
    /* 0x004 */ u8 div_w;
    /* 0x005 */ u8 div_h;
    /* 0x006 */ u8 alloc_flags;    /* 0 or 4 */
    /* 0x007 */ u8 pad_007;
    /* 0x008 */ s16 bright_r;
    /* 0x00A */ s16 bright_g;
    /* 0x00C */ s16 bright_b;
    /* 0x00E */ u16 pad_00e;
    /* 0x010 */ float ycc_coeffs[4];
} JpegParams; /* sizeof == 0x20 (32 B) */

typedef struct HuffTbl {
    /* 0x00 */ u32 bits; /* HANDLE of u8* bits (Wave25-W12) */
    /* 0x04 */ F5Ptr32 huffsize; /* 4B HANDLE of s8* huffsize */
    /* 0x08 */ u32 huffcode; /* HANDLE of s32* huffcode (Wave25-W12) */
    /* 0x0C */ u16 num_syms;
    /* 0x0E */ u16 pad_0e;
    /* 0x10 */ u32 huffval; /* HANDLE of u8* huffval (Wave25-W12) */
    /* 0x14 */ s32 maxcode[18];    /* 1-indexed [1..16], sentinel maxcode[17] = 0xFFFFF */
    /* 0x5C */ s32 valoffset[18];  /* 1-indexed [1..16] */
    /* 0xA4 */ u32 lastk;
} HuffTbl; /* sizeof == 0xA8 (168 B) */

typedef struct CompInfo {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 h_samp;
    /* 0x02 */ u8 v_samp;
    /* 0x03 */ u8 quant_idx;
    /* 0x04 */ u8 dc_tbl;
    /* 0x05 */ u8 ac_tbl;
    /* 0x06 */ s16 last_dc;
    /* 0x08 */ s32 downsampled_width;
    /* 0x0C */ s32 downsampled_height;
    /* 0x10 */ u32 buf; /* HANDLE of u8* buf (Wave25-W12) */
    /* 0x14 */ s32 mcu_w;
    /* 0x18 */ s32 mcu_h;
    /* 0x1C */ s32 mcu_blocks;
    /* 0x20 */ s32 mcu_sample_w;
    /* 0x24 */ s32 height_in_blocks;
    /* 0x28 */ s32 width_in_blocks;
} CompInfo; /* sizeof == 0x2C (44 B) */

typedef struct JpegCtx {
    /* 0x000 */ u8 param_w;
    /* 0x001 */ u8 param_h;
    /* 0x002 */ u8 flags;
    /* 0x003 */ u8 out_fmt;
    /* 0x004 */ u8 div_w;
    /* 0x005 */ u8 div_h;
    /* 0x006 */ u8 alloc_flags;
    /* 0x007 */ u8 pad_007;
    /* 0x008 */ s16 bright_r;
    /* 0x00A */ s16 bright_g;
    /* 0x00C */ s16 bright_b;
    /* 0x00E */ u16 pad_00e;
    /* 0x010 */ float ycc_coeffs[4];
    /* 0x020 */ u32 buf_start; /* HANDLE of u8* buf_start (Wave25-W7 incdec pilot) */
    /* 0x024 */ u32 cur; /* HANDLE of u8* cur (Wave25-W7 incdec pilot) */
    /* 0x028 */ u32 stream_start; /* HANDLE of u8* stream_start (Wave25-W7 incdec pilot) */
    /* 0x02C */ u16 width;
    /* 0x02E */ u16 height;
    /* 0x030 */ u16 tile_w;
    /* 0x032 */ u16 tile_h;
    /* 0x034 */ u16 bit_buf;
    /* 0x036 */ u16 bit_cnt;
    /* 0x038 */ u8 huff_mask;
    /* 0x039 */ u8 quant_mask;
    /* 0x03A */ u8 max_h_samp;
    /* 0x03B */ u8 max_v_samp;
    /* 0x03C */ u8 num_comps;
    /* 0x03D */ u8 eoi;
    /* 0x03E */ u16 pad_03e;
    /* 0x040 */ u32 range_limit;       /* HANDLE of u8* range_limit, biased +0x100; free(range_limit - 0x100) (Wave25-W7 incdec pilot) */
    /* 0x044 */ u32 range_limit_5bit;  /* HANDLE of u8* range_limit_5bit, biased +0x100; free(range_limit_5bit - 0x100) (Wave25-W7 incdec pilot) */
    /* 0x048 */ HuffTbl huff[4];
    /* 0x2E8 */ float quant_tbl[4][64];
    /* 0x6E8 */ CompInfo comp[3];
    /* 0x76C */ u32 row_ptrs[16]; /* HANDLEs of s16* row_ptrs[] (Wave25-W7 incdec pilot) */
    /* 0x7AC */ u8 mcu_membership[16];
    /* 0x7BC */ u16 mcus_per_row;
    /* 0x7BE */ u16 blocks_in_mcu;
    /* 0x7C0 */ u16 mcu_rows_in_scan;
    /* 0x7C2 */ u16 mcu_row_idx;
    /* 0x7C4 */ u16 mcu_h_px;
    /* 0x7C6 */ u16 pad_7c6;
    /* 0x7C8 */ u32 cr_r_tab; /* HANDLE of s32* cr_r_tab (Wave25-W7 incdec pilot) */
    /* 0x7CC */ u32 cb_b_tab; /* HANDLE of s32* cb_b_tab (Wave25-W7 incdec pilot) */
    /* 0x7D0 */ u32 cr_g_tab; /* HANDLE of s32* cr_g_tab (Wave25-W7 incdec pilot) */
    /* 0x7D4 */ u32 cb_g_tab; /* HANDLE of s32* cb_g_tab (Wave25-W7 incdec pilot) */
    /* 0x7D8 */ u16 tile_x;
    /* 0x7DA */ u16 tile_y;
    /* 0x7DC */ u16 cur_y;
    /* 0x7DE */ u16 decoded_y;
    /* 0x7E0 */ u8 dither[0x800][3];
} JpegCtx; /* sizeof == 0x1FE0 (8160 B) */

typedef struct { u8 app0_sig_bytes[2]; } App0Sig;
typedef struct { u8 jfif_sig_bytes[5]; } JfifSig;

#ifdef __mips__
/* Compile-time MIPS32 ABI layout verification (all 38 checks) */
#define F5J_OFF_(T, f) ((u32)&(((T *)0)->f))
#define F5J_CHK_(name, cond) extern char f5j_chk_##name[(cond) ? 1 : -1]
F5J_CHK_(sz_params, sizeof(JpegParams) == 0x20);
F5J_CHK_(sz_huff, sizeof(HuffTbl) == 0xA8);
F5J_CHK_(sz_comp, sizeof(CompInfo) == 0x2C);
F5J_CHK_(sz_ctx, sizeof(JpegCtx) == 0x1FE0);
F5J_CHK_(huff_bits, F5J_OFF_(HuffTbl, bits) == 0x00);
F5J_CHK_(huff_huffsize, F5J_OFF_(HuffTbl, huffsize) == 0x04);
F5J_CHK_(huff_huffcode, F5J_OFF_(HuffTbl, huffcode) == 0x08);
F5J_CHK_(huff_num_syms, F5J_OFF_(HuffTbl, num_syms) == 0x0C);
F5J_CHK_(huff_huffval, F5J_OFF_(HuffTbl, huffval) == 0x10);
F5J_CHK_(huff_maxcode, F5J_OFF_(HuffTbl, maxcode) == 0x14);
F5J_CHK_(huff_valoffset, F5J_OFF_(HuffTbl, valoffset) == 0x5C);
F5J_CHK_(huff_lastk, F5J_OFF_(HuffTbl, lastk) == 0xA4);
F5J_CHK_(comp_id, F5J_OFF_(CompInfo, id) == 0x00);
F5J_CHK_(comp_dc, F5J_OFF_(CompInfo, dc_tbl) == 0x04);
F5J_CHK_(comp_ac, F5J_OFF_(CompInfo, ac_tbl) == 0x05);
F5J_CHK_(comp_last_dc, F5J_OFF_(CompInfo, last_dc) == 0x06);
F5J_CHK_(comp_dw, F5J_OFF_(CompInfo, downsampled_width) == 0x08);
F5J_CHK_(comp_dh, F5J_OFF_(CompInfo, downsampled_height) == 0x0C);
F5J_CHK_(comp_buf, F5J_OFF_(CompInfo, buf) == 0x10);
F5J_CHK_(comp_mcu_w, F5J_OFF_(CompInfo, mcu_w) == 0x14);
F5J_CHK_(comp_wib, F5J_OFF_(CompInfo, width_in_blocks) == 0x28);
F5J_CHK_(ctx_ycc, F5J_OFF_(JpegCtx, ycc_coeffs) == 0x10);
F5J_CHK_(ctx_buf_start, F5J_OFF_(JpegCtx, buf_start) == 0x20);
F5J_CHK_(ctx_cur, F5J_OFF_(JpegCtx, cur) == 0x24);
F5J_CHK_(ctx_stream_start, F5J_OFF_(JpegCtx, stream_start) == 0x28);
F5J_CHK_(ctx_width, F5J_OFF_(JpegCtx, width) == 0x2C);
F5J_CHK_(ctx_tile_w, F5J_OFF_(JpegCtx, tile_w) == 0x30);
F5J_CHK_(ctx_bit_buf, F5J_OFF_(JpegCtx, bit_buf) == 0x34);
F5J_CHK_(ctx_huff_mask, F5J_OFF_(JpegCtx, huff_mask) == 0x38);
F5J_CHK_(ctx_eoi, F5J_OFF_(JpegCtx, eoi) == 0x3D);
F5J_CHK_(ctx_range_limit, F5J_OFF_(JpegCtx, range_limit) == 0x40);
F5J_CHK_(ctx_huff, F5J_OFF_(JpegCtx, huff) == 0x48);
F5J_CHK_(ctx_quant_tbl, F5J_OFF_(JpegCtx, quant_tbl) == 0x2E8);
F5J_CHK_(ctx_comp, F5J_OFF_(JpegCtx, comp) == 0x6E8);
F5J_CHK_(ctx_row_ptrs, F5J_OFF_(JpegCtx, row_ptrs) == 0x76C);
F5J_CHK_(ctx_mcu_mem, F5J_OFF_(JpegCtx, mcu_membership) == 0x7AC);
F5J_CHK_(ctx_mcus_per_row, F5J_OFF_(JpegCtx, mcus_per_row) == 0x7BC);
F5J_CHK_(ctx_mcu_h_px, F5J_OFF_(JpegCtx, mcu_h_px) == 0x7C4);
F5J_CHK_(ctx_cr_r, F5J_OFF_(JpegCtx, cr_r_tab) == 0x7C8);
F5J_CHK_(ctx_tile_x, F5J_OFF_(JpegCtx, tile_x) == 0x7D8);
F5J_CHK_(ctx_dither, F5J_OFF_(JpegCtx, dither) == 0x7E0);
#undef F5J_OFF_
#undef F5J_CHK_
#endif

/* Complete 21-function libjpeg v6a + f5jpeg TU prototypes (0x410942C0..0x41096EB4, 11,252 B) */
extern JpegCtx *jpeg_open(void *filename, void *params, u8 *err_out);              /* 0x410942C0 ( 524 B) legacy: title_ctx_field_store */
extern u8 jpeg_reset_params(JpegCtx *ctx, void *params);                           /* 0x410944CC ( 408 B) legacy: title_parser_block_init */
extern void jpeg_destroy_context(JpegCtx *ctx);                                    /* 0x41094664 ( 412 B) legacy: tile_ctx_chunk_cell_release */
extern u8 get_app0(JpegCtx *ctx);                                                  /* 0x41094800 ( 340 B) legacy: stream_cmd_header_parse */
extern u8 get_sof(JpegCtx *ctx);                                                   /* 0x41094954 ( 744 B) legacy: ovl_sub_41094954 */
extern u8 get_dqt(JpegCtx *ctx);                                                   /* 0x41094C3C ( 340 B) legacy: get_dqt */
extern u8 get_dht(JpegCtx *ctx);                                                   /* 0x41094D90 ( 384 B) legacy: get_dht */
extern u8 get_sos(JpegCtx *ctx);                                                   /* 0x41094F10 ( 604 B) legacy: get_sos */
extern s32 decompress_onepass(JpegCtx *ctx);                                       /* 0x4109516C ( 512 B) legacy: decompress_onepass */
extern void jpeg_idct_float(JpegCtx *ctx, u8 ci, s16 *inptr, s32 out_x, s32 out_y);/* 0x4109536C (1304 B) legacy: jpeg_idct_float */
extern u8 initial_setup(JpegCtx *ctx);                                             /* 0x41095884 ( 380 B) legacy: initial_setup */
extern void decode_mcu_block(JpegCtx *ctx, u8 ci, s16 *block);                     /* 0x41095A00 ( 468 B) legacy: decode_mcu */
extern u8 jpeg_make_d_derived_tbl_size(JpegCtx *ctx, s32 idx, u8 *bits);           /* 0x41095BD4 ( 336 B) legacy: jpeg_make_d_derived_tbl_size */
extern u8 jpeg_make_d_derived_tbl_code(JpegCtx *ctx, s32 idx);                     /* 0x41095D24 ( 436 B) legacy: jpeg_make_d_derived_tbl_code */
extern s32 jpeg_make_d_derived_tbl_bounds(JpegCtx *ctx, s32 idx);                  /* 0x41095ED8 ( 220 B) legacy: jpeg_make_d_derived_tbl_bounds */
extern u8 jpeg_huff_decode(JpegCtx *ctx, u8 idx);                                  /* 0x41095FB4 ( 464 B) legacy: jpeg_huff_symbol_decode */
extern void build_ycc_rgb_table(JpegCtx *ctx);                                     /* 0x41096184 ( 420 B) legacy: build_ycc_rgb_table */
extern s32 jpeg_decode_tile(JpegCtx *ctx, u8 *dst, u8 swizzle);                    /* 0x41096328 (2404 B) legacy: tile_pixel_decode_writer */
extern s32 jpeg_get_bits(JpegCtx *ctx, u8 nbits);                                  /* 0x41096C8C ( 216 B) legacy: thread_int2_81096c8c */
extern void prepare_range_limit_table(JpegCtx *ctx);                               /* 0x41096D64 ( 240 B) legacy: prepare_range_limit_table */
extern void jpeg_alloc_row_pool(JpegCtx *ctx);                                     /* 0x41096E54 (  96 B) legacy: parser_row_pool_alloc_init */

#endif /* IJIM_F5JPEG_TYPES_H */
