/* MATCHING TIER-1 GROUP TU (6 fns): free_table_range_check + ctrl_block_alloc_init + ctrl_block_store_init + heap_hdr_span_scan + free_extent_fits_any_test + max_shifted_key_plus1_over_table
   union 0x4100aea0..0x4100b264 (964 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_rs3d_types.h"
#include "f5_main_types.h"

extern void *heap_alloc();
extern s32 ctrl_block_store_init();

/* --- member 0 (head): free_table_range_check --- */


void free_table_range_check(FreeSpanTable *tbl, u32 spanOff, u32 spanCount) {
    s32 idx_lo;
    s32 idx_hi;
    u32 lo_off;
    u32 hi_cnt;
    u32 lo_cnt;
    s32 i;

    if (spanCount == 0) {
        return;
    }
    idx_hi = -1;
    idx_lo = -1;
    lo_off = 0;
    hi_cnt = 0;
    lo_cnt = 0;
    for (i = 0; (u32)i < (u32)tbl->count_s16; i++) {
        u32 entry = ((u32 *)(F5_PTR_LOAD(&(tbl->u32_array), void)))[i];
        u32 cnt = (entry >> tbl->count_shift) + 1;
        u32 off = entry & tbl->mask;
        if (off + cnt == spanOff) {
            idx_lo = i;
            lo_cnt = cnt;
            lo_off = off;
            if (idx_hi != -1) {
                break;
            }
        }
        if (off == spanOff + spanCount) {
            idx_hi = i;
            hi_cnt = cnt;
            if (idx_lo != -1) {
                break;
            }
        }
    }
    if (idx_lo == -1 && idx_hi == -1) {
        ((u32 *)(F5_PTR_LOAD(&(tbl->u32_array), void)))[tbl->count_s16++] = spanOff | ((spanCount - 1) << tbl->count_shift);
    } else if (idx_lo == -1 && idx_hi != -1) {
        ((u32 *)(F5_PTR_LOAD(&(tbl->u32_array), void)))[idx_hi] = spanOff | (((hi_cnt + spanCount) - 1) << tbl->count_shift);
    } else if (idx_lo != -1 && idx_hi == -1) {
        ((u32 *)(F5_PTR_LOAD(&(tbl->u32_array), void)))[idx_lo] = lo_off | (((lo_cnt + spanCount) - 1) << tbl->count_shift);
    } else {
        ((u32 *)(F5_PTR_LOAD(&(tbl->u32_array), void)))[idx_lo] = lo_off | (((lo_cnt + hi_cnt + spanCount) - 1) << tbl->count_shift);
        ((u32 *)(F5_PTR_LOAD(&(tbl->u32_array), void)))[idx_hi] = ((u32 *)(F5_PTR_LOAD(&(tbl->u32_array), void)))[--tbl->count_s16];
    }
    tbl->count_s32 += spanCount;
}
/* --- member 1: ctrl_block_alloc_init --- */

s32 ctrl_block_alloc_init(u8 blockKindByte, s32 sizeRequestWord, s32 entryCountOverride) {
    s32 blockKindLocal;
    s32 entryCount;
    void *ctrlBlockPtr;

    blockKindLocal = blockKindByte & 0xFF;
    if (entryCountOverride == -1) {
        entryCount = ((u32) sizeRequestWord >> 1) + 1;
    } else {
        entryCount = entryCountOverride;
    }
    ctrlBlockPtr = heap_alloc((entryCount * 4) + 0x18, 0U);
    ((CtrlBlockHdr *)ctrlBlockPtr)->entries_ptr = (u32) ((u8 *)ctrlBlockPtr + 0x18);
    ((CtrlBlockHdr *)ctrlBlockPtr)->entry_count_2 = (s16) entryCount;
    ((CtrlBlockHdr *)ctrlBlockPtr)->size_shift = blockKindLocal;
    ((CtrlBlockHdr *)ctrlBlockPtr)->offset_mask = (s32) ((1 << blockKindLocal) - 1);
    ctrl_block_store_init((s32) ctrlBlockPtr, sizeRequestWord);
    return (s32) ctrlBlockPtr;
}

/* --- member 2: ctrl_block_store_init --- */

s32 ctrl_block_store_init(s32 ctrlBlockAddrWord, s32 ctrlValueWord) {
    s32 *subBlockPtrWord;

    F5_PTR(CtrlBlockHdr, ctrlBlockAddrWord)->span_count = 1;
    subBlockPtrWord = (s32 *)F5_PTR(CtrlBlockHdr, ctrlBlockAddrWord)->entries_ptr;
    F5_PTR(CtrlBlockHdr, ctrlBlockAddrWord)->free_units = ctrlValueWord;
    F5_PTR(CtrlBlockHdr, ctrlBlockAddrWord)->ctrl_value_word = ctrlValueWord;
    *subBlockPtrWord = (ctrlValueWord - 1) << F5_PTR(CtrlBlockHdr, ctrlBlockAddrWord)->size_shift;
    return (s32) subBlockPtrWord;
}
/* --- member 3: heap_hdr_span_scan --- */


s32 heap_hdr_span_scan(FreeSpanTable *ctx, u32 req) {
    s32 i;
    if (ctx->count_s16 == 0) {
        return -1;
    }
    if (ctx->count_s32 >= req) {
        for (i = 0; i < ctx->count_s16; i++) {
            u32 w = ((u32 *)(F5_PTR_LOAD(&(ctx->u32_array), void)))[i];
            u32 shift = ctx->count_shift;
            s32 avail = (w >> shift) + 1;
            if ((u32)avail >= req) {
                s32 rem = avail - req;
                u32 base = w & ctx->mask;
                if (rem > 0) {
                    ((u32 *)(F5_PTR_LOAD(&(ctx->u32_array), void)))[i] = (base + req) | ((rem - 1) << shift);
                } else {
                    ctx->count_s16--;
                    ((u32 *)(F5_PTR_LOAD(&(ctx->u32_array), void)))[i] = ((u32 *)(F5_PTR_LOAD(&(ctx->u32_array), void)))[ctx->count_s16];
                }
                ctx->count_s32 -= req;
                return base;
            }
        }
    }
    return -1;
}
/* --- member 4: free_extent_fits_any_test --- */


s32 free_extent_fits_any_test(FreeSpanTable *ctx, u32 requestedFreeSizeWord) {
    s32 i;
    for (i = 0; i < ctx->count_s16; i++) {
        if (requestedFreeSizeWord <= (F5_PTR(u32, ctx->u32_array)[i] >> ((u32)ctx->count_shift)) + 1) {
            return 1;
        }
    }
    return 0;
}
/* --- member 5: max_shifted_key_plus1_over_table --- */


s32 max_shifted_key_plus1_over_table(FreeSpanTable *ctx) {
    s16 n = ctx->count_s16;
    s32 max = 0;

    if (n > 0) {
        u32 shift = ((u32)ctx->count_shift);
        u32 *p = F5_PTR(u32, ctx->u32_array);
        s32 i = n;
        do {
            s32 v = (*p >> shift) + 1;
            if (max < v) {
                max = v;
            }
            p++;
            i--;
        } while (i != 0);
    }
    return max;
}