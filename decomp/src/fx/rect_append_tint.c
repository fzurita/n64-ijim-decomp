/* MATCHING TIER-1 GROUP TU (5 fns): screen_tint_flash_render + screen_tint_state_alloc + plain_rect_entry_append + colored_rect_entry_append + ndc_rect_to_pixels
   union 0x4100a8a0..0x4100ae98 (1528 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "f5_ovl_rs3d_types.h"
#include "sith_world_types.h"

/* --- member 0 (head): screen_tint_flash_render --- */
/* @rodata_f32 0x432b0000=kRodata_screen_tint_flash_render_171_f32 0x4f000000=kRodata_screen_tint_flash_render_two31_f32 0x43620000=kRodata_screen_tint_flash_render_226_f32 0x4f000000=kRodata_screen_tint_flash_render_two31_f32_b 0x43790000=kRodata_screen_tint_flash_render_249_f32 0x4f000000=kRodata_screen_tint_flash_render_two31_f32_c 0x437f0000=kRodata_screen_tint_flash_render_255_f32 0x4f000000=kRodata_screen_tint_flash_render_two31_f32_d 0x43310000=kRodata_screen_tint_flash_render_177_f32 0x4f000000=kRodata_screen_tint_flash_render_two31_f32_e 0x42d20000=kRodata_screen_tint_flash_render_105_f32 0x4f000000=kRodata_screen_tint_flash_render_two31_f32_f 0xbf800000=kRodata_screen_tint_flash_render_neg_one_f32 0x3f800000=kRodata_screen_tint_flash_render_one_f32 */


extern s32 mode_cell_ptr;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern void color_rgb_bytes_store(u8 r, u8 g, u8 b);
extern void dl_ushort_table_ptr_set(void *a0);
extern void dl_clear_pass_enable_set(u8 a0);
extern void dl_append_rect_arg_a_set(u8 a0);
extern void dl_append_rect_arg_b_set(u8 a0);
extern void ndc_rect_to_pixels(void *outRectS16Ptr, f32 ndcX0Float, f32 ndcY0Float, f32 ndcX1Float, f32 ndcY1Float);

extern void *heap_alloc();
extern int mem_zero_dcache();
extern s32 canvas_display_mode_cfg_block;

void screen_tint_flash_render(Rs3dScreenTintFlashObj *pScreenTintObj) {
    if (pScreenTintObj->mode_code_u8 != 0) {
        if (mode_cell_ptr == 7) {
            color_rgb_bytes_store((u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 171.0f),
                (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 226.0f),
                (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 249.0f)
            );
        }
        if (mode_cell_ptr == 0xF) {
            color_rgb_bytes_store((u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 255.0f),
                (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 177.0f),
                (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 105.0f)
            );
        }
        dl_ushort_table_ptr_set(0);
        dl_clear_pass_enable_set(1);
        dl_append_rect_arg_a_set(1);
        dl_append_rect_arg_b_set(1);
    } else {
        dl_append_rect_arg_a_set(1);
        dl_append_rect_arg_b_set(1);
        if (pScreenTintObj->entry_count != 0) {
            SithActorCountdownSub *p = pScreenTintObj->entries;
            if (pScreenTintObj->entry_count == 0x10) {
                pScreenTintObj->entry_count = 1;
                ndc_rect_to_pixels(p, -1.0f, -1.0f, 1.0f, 1.0f);
                p->countdown = 3;
            }
            {
                s32 idx = pScreenTintObj->entry_count - 1;
                SithActorCountdownSub *e = &((SithActorCountdownSub *)pScreenTintObj)[idx];
                ((Rs3dScreenTintFlashObj *)e)->entries[0].countdown |= 0x80;
            }
            dl_ushort_table_ptr_set(p);
            dl_clear_pass_enable_set(1);
        } else {
            dl_ushort_table_ptr_set(0);
            dl_clear_pass_enable_set(0);
        }
    }
}
/* --- member 1: screen_tint_state_alloc --- */

u32 screen_tint_state_alloc(void)

{
  u32 alloc_block_ptr;
  
  alloc_block_ptr = heap_alloc(0xc4,0);
  mem_zero_dcache(alloc_block_ptr,0xc4);
  return alloc_block_ptr;
}

/* --- member 2: plain_rect_entry_append --- */


void plain_rect_entry_append(Rs3dRectTintSlotTable *ctx, f32 a, f32 b, f32 c, f32 d) {
    s32 idx = ctx->count;
    if ((u16)idx != 0x10) {
        CapLayerSlot *e;
        ctx->count = idx + 1;
        e = &ctx->entries[(u16)idx];
        ndc_rect_to_pixels(e, a, b, c, d);
        e->rgba[3] = 1;
    }
}

/* --- member 3: colored_rect_entry_append --- */


void colored_rect_entry_append(ColoredRectBatchCtx *ctx, f32 ndcX0, f32 ndcY0, f32 ndcX1, f32 ndcY1, u8 *rgb) {
    Rs3dColoredRectEntry *e;
    if (ctx->count == 0x10) {
        return;
    }
    e = &ctx->entries[ctx->count++];
    ndc_rect_to_pixels(e, ndcX0, ndcY0, ndcX1, ndcY1);
    e->tag = 7;
    e->r = (u32)(rgb[0] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale);
    e->g = (u32)(rgb[1] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale);
    e->b = (u32)(rgb[2] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale);
}

/* --- member 4: ndc_rect_to_pixels --- */
/* @rodata_f32 0x3f000000=kRodata_ndc_rect_to_pixels_half_f32 0x3f800000=kRodata_ndc_rect_to_pixels_one_f32 */


void ndc_rect_to_pixels(void *outRectS16Ptr, f32 ndcX0Float, f32 ndcY0Float, f32 ndcX1Float, f32 ndcY1Float) {
    ((struct Rs3dRectS16X0View *)(outRectS16Ptr))->x0 = (s16) (s32) ((ndcX0Float + 1.0f) * (f32) (s32) (s16)((ModeGfxCfg *)&canvas_display_mode_cfg_block)->w * 0.5f);
    ((struct Rs3dRectS16Y0View *)(outRectS16Ptr))->y0 = (s16) (s32) ((ndcY0Float + 1.0f) * (f32) (s32) ((struct SithDisplayHeightView *)(&canvas_display_mode_cfg_block))->height * 0.5f);
    ((struct Rs3dRectS16X1View *)(outRectS16Ptr))->x1 = (s16) (s32) ((ndcX1Float + 1.0f) * (f32) (s32) (s16)((ModeGfxCfg *)&canvas_display_mode_cfg_block)->w * 0.5f);
    ((struct Rs3dRectS16Y1View *)(outRectS16Ptr))->y1 = (s16) (s32) ((ndcY1Float + 1.0f) * (f32) (s32) ((struct SithDisplayHeightView *)(&canvas_display_mode_cfg_block))->height * 0.5f);
}