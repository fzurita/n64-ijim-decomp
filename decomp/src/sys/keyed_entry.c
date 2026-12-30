/* MATCHING TIER-1 GROUP TU (10 fns): record_dl_handoff + zero_arg_heap_free_leaker + fade_record_create + keyed_entry_byte_lookup + layer_record_dispatch + tex_ctx_construct + object_event_layer_dispatch + radial_wheel_stick_update + object_layer_clone_scaled + append_event_triple_to_fixed8_table
   union 0x41002040..0x410038e8 (6312 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_types.h"

extern void * heap_alloc(u32, u16);
extern void heap_free(void *ptr);
extern u32 g_ui_texname_menu_circle;
extern u32 g_ui_texname_menu_rectangle;
extern F5ColorRGBA caption_default_color_rgba;
extern F5ColorRGBA g_ui_highlight_color_rgba;
extern u32 g_caption_ctx_table[];
extern void mem_zero_dcache();
extern s32 tex_desc_load_register(void *a0, s32 a1, u32 a2);
extern void mint_handle_table_entries(void *a0, u16 a1, u16 a2, s32 a3);
extern void caption_bank_enqueue_layers(u16 a0, s32 a1);
extern f32 matrix_identity_init();
extern void node_pending_pair_clear(void *a0);
extern void matrix_scale_init(void *a0, f32 a1, f32 a2, f32 a3);
extern void vec3_add_inplace(void *a0, f32 a1, f32 a2, f32 a3);
extern void object_event_layer_dispatch(Rs3dTexEventLayerCtx *ctx, u8 layer_id);
extern f32 __cosf(f32);
extern f32 math_sin(f32);
extern s32 append_event_triple_to_fixed8_table(Rs3dTexEventLayerCtx *eventTablePtrWord, s32 eventWordAValue, u8 eventByteValue, s32 eventWordCValue);
extern s32 caption_advance_for_tile_id(s32, u16);
extern f32 caption_record_scale_centered(u8, u8, f32);
extern void *dispatch_caption_records(u8, s32, u8, f32, f32);
extern void caption_metrics_configure(s32, s32, s32);
extern void read_desc_caption_records(u8, u8, s32);
extern u8 caption_text_color_rgb[3];
extern char object_event_layer_buffer[];
extern char g_debug_menu_lbl_change_level[];
extern char g_debug_menu_lbl_reset[];
extern char g_debug_menu_lbl_debug_camera[];
extern char g_debug_menu_lbl_kill_indy[];
extern char g_debug_menu_lbl_treasure_warp1[];
extern char g_debug_menu_lbl_treasure_warp2[];
extern char g_debug_menu_lbl_res_320_by_240[];
extern char g_debug_menu_lbl_res_416_by_240[];
extern char object_event_layer_buffer_ninth[];
extern char object_event_layer_buffer_tenth[];
extern char object_event_layer_buffer_eleventh[];
extern char object_event_layer_buffer_twelfth[];
extern char g_debug_menu_lbl_res_512_by_480[];
extern char g_debug_menu_lbl_res_640_by_480[];
extern char g_debug_menu_lbl_chapter_1[];
extern char g_debug_menu_lbl_chapter_2[];
extern char g_debug_menu_lbl_chapter_3[];
extern char g_debug_menu_lbl_lvl00_canyonlands[];
extern char g_debug_menu_lbl_lvl01_babylon[];
extern char g_debug_menu_lbl_lvl02_tian_shian[];
extern char g_debug_menu_lbl_lvl03_shambala[];
extern char g_debug_menu_lbl_lvl04_lagoon[];
extern char g_debug_menu_lbl_lvl05_volcano[];
extern char g_debug_menu_lbl_lvl06_temple[];
extern char g_debug_menu_lbl_lvl07_jeep[];
extern char g_debug_menu_lbl_lvl08_teotihuacan[];
extern char g_debug_menu_lbl_lvl09_olmec[];
extern char g_debug_menu_lbl_lvl10_pudovkin[];
extern char g_debug_menu_lbl_lvl11_meroe[];
extern char g_debug_menu_lbl_lvl12_solomon[];
extern char g_debug_menu_lbl_lvl13_nub[];
extern char g_debug_menu_lbl_lvl14_infernal[];
extern char g_debug_menu_lbl_lvl15_aetherium[];
extern char g_debug_menu_lbl_lvl16_peru[];
extern char g_debug_menu_lbl_treasure_1[];
extern char g_debug_menu_lbl_treasure_2[];
extern char g_debug_menu_lbl_treasure_3[];
extern char g_debug_menu_lbl_treasure_4[];
extern char g_debug_menu_lbl_treasure_5[];
extern char g_debug_menu_lbl_treasure_6[];
extern char g_debug_menu_lbl_treasure_7[];
extern char g_debug_menu_lbl_treasure_8[];
extern char g_debug_menu_lbl_treasure_9[];
extern char g_debug_menu_lbl_treasure_10[];
extern f32 math_acos_via_asin_complement(f32);
extern f32 vec3_length(SithVec3Padded *);
extern f32 vec3_normalize(SithVec3Padded *);
extern void math_scalar_util_6(SithVec3Padded *, SithVec3Padded *, SithVec3Padded *);
extern s32 input_pressed_buttons(s32);
extern f32 pad_stick_x_get(s32);
extern f32 pad_stick_y_get(s32);
extern F5ColorRGBA f5_color_rgba_color;
extern Rs3dStickRet g_debug_wheel_selection_ret;
extern f32 coldtbl_ratio_scale_f32(f32);
extern void dl_segment_begin(void *);
extern void frame_counter_reset(void);

/* --- member 0 (head): record_dl_handoff --- */


void record_dl_handoff(Rs3dDlList *dlListPtrArg, s32 entryValArgCls, u8 entryKeyByteArg) {
    u8 i;
    u8 j;
    for (i = 0; i < dlListPtrArg->count; i++) {
        if ((F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[i].val == entryValArgCls) {
            return;
        }
    }
    i = 0;
    while (i < dlListPtrArg->count && (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[i].key < entryKeyByteArg) {
        i++;
    }
    for (j = dlListPtrArg->count; j > i; j--) {
        (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[j].val = (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[j - 1].val;
        (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[j].key = (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[j - 1].key;
        (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[j].flag = (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[j - 1].flag;
    }
    (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[i].val = entryValArgCls;
    (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[i].key = entryKeyByteArg;
    (F5_PTR_LOAD(&dlListPtrArg->arr, Rs3dDlRec))[i].flag = 0;
    dlListPtrArg->count++;
}

/* --- member 1: zero_arg_heap_free_leaker --- */


LayerRec *zero_arg_heap_free_leaker(Rs3dDlList *pDlList, s32 alphaOverrideWord) {
    F5_PTR_CELL(LayerRec) *buf;
    LayerRec *obj;
    u8 i;
    u8 n;

    buf = heap_alloc(0x400, 0);
    n = 0;
    F5_PTR_SET(buf[0], LayerRec, NULL);
    for (i = 0; i < pDlList->count; i++) {
        if (F5_PTR(Rs3dDlRec, pDlList->arr)[i].flag != 0) {
            obj = F5_PTR(Rs3dDlRec, pDlList->arr)[i].val;
            if ((obj->flags & 1) && (obj->a == 0) && (alphaOverrideWord <= 0)) {
                continue;
            }
            if ((*(u16 *)&obj->w != 0) && (*(u16 *)&obj->h != 0)) {
                F5_PTR_SET(buf[n++], LayerRec, obj);
            }
        }
    }
    for (i = 0; i < n; i++) {
        (F5_PTR_GET(buf[i], LayerRec))->next = (i != n - 1) ? F5_PTR_GET(buf[i + 1], LayerRec) : NULL;
        if (alphaOverrideWord != -1) {
            (F5_PTR_GET(buf[i], LayerRec))->a = alphaOverrideWord;
        }
    }
    obj = F5_PTR_GET(buf[0], LayerRec);
    heap_free(buf);
    return obj;
}

/* --- member 2: fade_record_create --- */

Rs3dLayerTableHdr *fade_record_create(u16 capacity)
{
  Rs3dLayerTableHdr *hdr;
  u32 data_buf;

  hdr = (Rs3dLayerTableHdr *)heap_alloc(sizeof(Rs3dLayerTableHdr), 0);
  data_buf = (u32)heap_alloc((u32)capacity << 3, 0);
  hdr->capacity = capacity;
  hdr->entries = data_buf;
  hdr->count = 0;
  return hdr;
}

/* --- member 3: keyed_entry_byte_lookup --- */

u8 keyed_entry_byte_lookup(Rs3dLayerTableHdr *hdr, s32 search_key) {
    u8 i;
    for (i = 0; i < hdr->count; i++) {
        if (F5_PTR(Rs3dKeyEntry, hdr->entries)[i].key == search_key) {
            return F5_PTR(Rs3dKeyEntry, hdr->entries)[i].val;
        }
    }
    return 0;
}

/* --- member 4: layer_record_dispatch --- */


void layer_record_dispatch(Rs3dLayerTableHdr *hdr, s32 match_id, u8 state_val) {
    u8 i = 0;
    while (i < hdr->count) {
        if (F5_PTR(Rs3dLayerSortRec, hdr->entries)[i].id == match_id) {
            F5_PTR(Rs3dLayerSortRec, hdr->entries)[i].state = state_val;
            break;
        }
        i++;
    }
}

/* --- member 5: tex_ctx_construct --- */
/* @rodata_f32 0x3f800000=kRodata_tex_ctx_construct_one_f32 0x43870000=kRadialWheel_Sector0AngleDeg 0x43a44000=kRadialWheel_Sector1AngleDeg 0x41fc0000=kRadialWheel_Sector3AngleDeg 0x42b40000=kRodata_tex_ctx_construct_90_f32 0x43148000=kRadialWheel_Sector5AngleDeg 0x43340000=kRodata_tex_ctx_construct_180_f32 0x43538000=kRadialWheel_Sector7AngleDeg 0x3f000000=kRadialWheel_IconHalfScale 0x40e00000=kRodata_tex_ctx_construct_7_f32 0xc1800000=kRodata_tex_ctx_construct_neg_16_f32 0x3f800000=kRadialWheel_DefaultScale */


Rs3dTexEventLayerCtx *tex_ctx_construct(u8 texIdxByte) {
    Rs3dTexEventLayerCtx *p = (Rs3dTexEventLayerCtx *)heap_alloc(0x3C4, 0);
    u8 i;
    LayerRec *s;
    mem_zero_dcache(p, 0x3C4);
    p->count = 0;
    p->enabled = 0;
    p->circle_tex_id = tex_desc_load_register(&g_ui_texname_menu_circle, 0, F5_TEX_FLAG_XLU_INTENSITY);
    p->rect_tex_id = tex_desc_load_register(&g_ui_texname_menu_rectangle, 0, 0);
    p->cap_idx = texIdxByte;
    p->angles[2] = 0;
    p->angles[0] = 270.0f;
    p->angles[1] = 328.5f;
    p->angles[3] = 31.5f;
    p->angles[4] = 90.0f;
    p->angles[5] = 148.5f;
    p->angles[6] = 180.0f;
    p->angles[7] = 211.5f;
    p->caption_layer_hdr = (u32)fade_record_create(0x14);
    p->slot_layer_hdr = (u32)fade_record_create(0xA);
    mint_handle_table_entries(F5_PTR(void, p->caption_layer_hdr), texIdxByte, 0xB, 0x80);
    caption_bank_enqueue_layers(texIdxByte, 0x14);
    for (i = 0; i < 8; i++) {
        s = &p->dir_slots[i];
        s->flags |= 3;
        F5_PTR_STORE(&s->tile_table, void, (void *)&p->rect_tex_id);
        (*(F5ColorRGBA *)&s->r) = caption_default_color_rgba;
        s->h = 1;
        s->w = 1;
        s->scale_y = 1.0f;
        s->scale_x = 1.0f;
        record_dl_handoff(F5_PTR(void, p->slot_layer_hdr), s, 0xF);
        layer_record_dispatch(F5_PTR(void, p->slot_layer_hdr), s, 0);
    }
    {
        f32 w;
        f32 h;
        s = &p->caption_slot;
        s->flags |= 3;
        F5_PTR_STORE(&s->tile_table, void, (void *)&p->circle_tex_id);
        (*(F5ColorRGBA *)&p->caption_slot.r) = caption_default_color_rgba;
        s->h = 1;
        s->w = 1;
        w = (f32)F5_PTR(CaptionCtx, g_caption_ctx_table[p->cap_idx])->line_h * 0.5f / 7.0f;
        h = w * -16.0f;
        s->scale_y = w;
        s->scale_x = w;
        s->pos_y = h;
        s->pos_x = h;
        record_dl_handoff(F5_PTR(void, p->caption_layer_hdr), s, 0xF);
        layer_record_dispatch(F5_PTR(void, p->caption_layer_hdr), s, 1);
    }
    F5_PTR_STORE(&p->bg_node_list_ptr, void, (void *)&p->bg_node_head);
    matrix_identity_init((void *)p->bg_mtx);
    F5_PTR_STORE(&p->bg_node_head, void, (void *)p->bg_node_hdr);
    node_pending_pair_clear((void *)p->bg_node_hdr);
    F5_PTR_STORE(&p->bg_desc_ptr, void, (void *)p->bg_desc_hdr);
    F5_PTR_STORE(&p->bg_vtx_ptr, void, &p->quad35C[0]);
    p->bg_node_flags = 0x160001;
    F5_PTR_STORE(&p->bg_quad_ptr, void, (void *)p->bg_quads);
    p->bg_quad_count = 2;
    matrix_scale_init((void *)p->bg_mtx, 1.0f, 1.0f, 1.0f);
    vec3_add_inplace((void *)p->bg_mtx, 0.0f, 0.0f, 2.414210081100464f);
    {
        u8 j = 0;
        u32 f0val = 0x8A;
        for (; j < 2; j++) {
            Rs3dTexLayerQuadRec *q = &p->bg_quads[j];
            q->vtx_idx_0 = j * 4;
            q->layout_word = 0x060C5000;
            q->flags = f0val;
            q->texmat_word = 0;
            q->vtx_idx_1 = j * 4 + 1;
            q->vtx_idx_2 = j * 4 + 3;
            q->vtx_idx_3 = j * 4 + 2;
            if (j == 1) {
            q->color = caption_default_color_rgba;
        } else {
            q->color = g_ui_highlight_color_rgba;
            }
        }
    }
    p->bg_quads[1].color.a = 0x26;
    p->bg_quads[0].color.a = 0xA5;
    object_event_layer_dispatch(p, 0);
    return p;
}
/* --- member 6: object_event_layer_dispatch --- */
/* @rodata_f32 0x3c000000=kRodata_object_event_layer_dispatch_0p0078125_f32 0x3d000000=kRodata_object_event_layer_dispatch_0p03125_f32 0x3f000000=kRodata_object_event_layer_dispatch_half_f32 0x3f99999a=kRodata_object_event_layer_dispatch_1p2_f32 0x40400000=kRodata_object_event_layer_dispatch_3_f32 0x40490fdb=kRodata_object_event_layer_dispatch_pi_f32,kRodata_object_event_layer_dispatch_pi_f32_b 0x40c00000=kRodata_object_event_layer_dispatch_6_f32 0x41000000=kRodata_object_event_layer_dispatch_8_f32 0x420c0000=kRodata_object_event_layer_dispatch_35_f32 0x43b40000=kRodata_object_event_layer_dispatch_360_f32 */


void object_event_layer_dispatch(Rs3dTexEventLayerCtx *ctx, u8 layer_id) {
    u8 i;

    ctx->count = 0;
    for (i = 0; i < 8; i++) {
        layer_record_dispatch(F5_PTR(void, ctx->slot_layer_hdr), &ctx->dir_slots[i], 0);
        layer_record_dispatch(F5_PTR(void, ctx->caption_layer_hdr), &F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx])->recs)[i], 0);
    }

    switch (layer_id) {
    case DEBUG_MENU_PAGE_MAIN:
        append_event_triple_to_fixed8_table(ctx, object_event_layer_buffer, 1, 1);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_change_level, 1, 2);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_reset, 3, 0);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_debug_camera, 5, 0);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_kill_indy, 8, 0);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_warp1, 1, 6);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_warp2, 1, 7);
        break;
    case DEBUG_MENU_PAGE_RESOLUTION:
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_res_320_by_240, 2, 0);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_res_416_by_240, 2, 1);
        append_event_triple_to_fixed8_table(ctx, object_event_layer_buffer_ninth, 2, 2);
        append_event_triple_to_fixed8_table(ctx, object_event_layer_buffer_tenth, 2, 3);
        append_event_triple_to_fixed8_table(ctx, object_event_layer_buffer_eleventh, 2, 4);
        append_event_triple_to_fixed8_table(ctx, object_event_layer_buffer_twelfth, 2, 5);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_res_512_by_480, 2, 6);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_res_640_by_480, 2, 7);
        break;
    case DEBUG_MENU_PAGE_CHAPTERS:
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_chapter_1, 1, 3);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_chapter_2, 1, 4);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_chapter_3, 1, 5);
        break;
    case DEBUG_MENU_PAGE_CHAPTER1_LEVELS:
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl00_canyonlands, 4, 0);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl01_babylon, 4, 1);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl02_tian_shian, 4, 2);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl03_shambala, 4, 3);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl04_lagoon, 4, 4);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl05_volcano, 4, 5);
        break;
    case DEBUG_MENU_PAGE_CHAPTER2_LEVELS:
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl06_temple, 4, 6);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl07_jeep, 4, 7);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl08_teotihuacan, 4, 8);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl09_olmec, 4, 9);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl10_pudovkin, 4, 0xA);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl11_meroe, 4, 0xB);
        break;
    case DEBUG_MENU_PAGE_CHAPTER3_LEVELS:
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl12_solomon, 4, 0xC);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl13_nub, 4, 0xD);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl14_infernal, 4, 0xE);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl15_aetherium, 4, 0xF);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_lvl16_peru, 4, 0x10);
        break;
    case DEBUG_MENU_PAGE_TREASURE_WARP1:
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_1, 9, 0);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_2, 9, 1);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_3, 9, 2);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_4, 9, 3);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_5, 9, 4);
        break;
    case DEBUG_MENU_PAGE_TREASURE_WARP2:
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_6, 9, 5);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_7, 9, 6);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_8, 9, 7);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_9, 9, 8);
        append_event_triple_to_fixed8_table(ctx, g_debug_menu_lbl_treasure_10, 9, 9);
        break;
    }

    for (i = 0; i < ctx->count; i++) {
        caption_metrics_configure(1, 0x140, 0x140);
        dispatch_caption_records(ctx->cap_idx, ctx->items[i], i, 0.0f, 0.0f);
        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx])->recs)[i].r = caption_text_color_rgb[0];
        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx])->recs)[i].g = caption_text_color_rgb[1];
        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx])->recs)[i].b = caption_text_color_rgb[2];
        read_desc_caption_records(ctx->cap_idx, i, 0xFF);
        caption_record_scale_centered(ctx->cap_idx, i, 1.0f);
    }

    for (i = 0; i < ctx->count; i++) {
            CaptionCtx *cap = F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx]);
            LayerRec *slot = &F5_PTR(LayerRec, cap->recs)[i];
            u8 len = F5_U16_LO8(&slot->w);
            f32 width;
            f32 cosv;
            f32 rx;
            f32 sinv;
            f32 yval;
            LayerRec *rec2;
            width = (f32)(caption_advance_for_tile_id(((s32)cap->font_obj_or_cap_entry_ptr), F5_PTR(u16, slot->tile_table)[len - 1]) + F5_PTR(s16, slot->coords)[(len - 1) * 2]);
            slot = &ctx->dir_slots[i];
            cosv = __cosf((2.0f * ctx->angles[i] * F5_PI_F) / 360.0f);
            if (width > 35.0f) {
                rx = cosv * width;
            } else {
                rx = cosv * 35.0f;
            }
            sinv = math_sin((2.0f * ctx->angles[i] * F5_PI_F) / 360.0f) * 1.2f * 3.0f * ((f32)F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx])->line_h + 3.0f);
            slot->pos_x = (f32)(s32)(rx - width * 0.5f);
            yval = sinv - (f32)F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx])->line_h * 0.5f;
            slot->scale_x = (width + 6.0f) * 0.0078125f;
            slot->pos_y = (f32)(s32)yval;
            slot->scale_y = ((f32)F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx])->line_h + 3.0f) * 0.03125f;
            layer_record_dispatch(F5_PTR(void, ctx->slot_layer_hdr), slot, 1);
            rec2 = &F5_PTR(LayerRec, F5_PTR(CaptionCtx, g_caption_ctx_table[ctx->cap_idx])->recs)[i];
            rec2->pos_x = (f32)(s32)(slot->pos_x + 3.0f);
            rec2->pos_y = (f32)(s32)(slot->pos_y + 8.0f);
    }
}
/* --- member 7: radial_wheel_stick_update --- */
/* @rodata_f32 0x3fc00000=kRodata_radial_wheel_stick_update_1p5_f32 0x38d1b717=kRodata_radial_wheel_stick_update_0p0001_f32 0x3f800000=kStickMoveWheel_UnityThreshold 0x3be56042=kRodata_radial_wheel_stick_update_0p007_f32 0x3ca3d70a=kRodata_radial_wheel_stick_update_0p02_f32 0x3e19999a=kRodata_radial_wheel_stick_update_0p15_f32 0x43b40000=kRodata_radial_wheel_stick_update_360_f32,kRodata_radial_wheel_stick_update_360_f32_b,kRodata_radial_wheel_stick_update_360_f32_c,kRodata_radial_wheel_stick_update_360_f32_e,kRodata_radial_wheel_stick_update_360_f32_d 0x40c90fdb=kRodata_radial_wheel_stick_update_two_pi_f32,kRodata_radial_wheel_stick_update_two_pi_f32_b,kRodata_radial_wheel_stick_update_two_pi_f32_c,kRodata_radial_wheel_stick_update_two_pi_f32_d 0x43340000=kRodata_radial_wheel_stick_update_180_f32,kRodata_radial_wheel_stick_update_180_f32_b,kRodata_radial_wheel_stick_update_180_f32_c 0x43c80000=kRodata_radial_wheel_stick_update_400_f32 */


Rs3dStickRet *radial_wheel_stick_update(Rs3dTexEventLayerCtx *pStickCtx) {
    SithVec3Padded deltaVec;
    SithVec3Padded zeroVec;
    SithVec3Padded moveDeltaVec;
    SithVec3Padded originVec;
    SithVec3Padded stickPosVec;
    f32 len;
    f32 angle;
    f32 best_err;
    f32 x;
    f32 y;
    u8 i;
    u8 sel;
    u8 val;
    F5Vec3f *q;

    mem_zero_dcache(&g_debug_wheel_selection_ret, 0xC);
    if (input_pressed_buttons(0) & D_JPAD) {
        pStickCtx->enabled = (pStickCtx->enabled == 0);
        if (pStickCtx->enabled != 0) {
            object_event_layer_dispatch(pStickCtx, 0);
        } else {
            return 0;
        }
    }
    if (pStickCtx->enabled != 0) {
        pStickCtx->stick_x = pad_stick_x_get(0) * 1.5f;
        pStickCtx->stick_y = -pad_stick_y_get(0) * 1.5f;
        originVec.x = 0.0f;
        originVec.y = 0.0f;
        originVec.z = 0.0f;
        stickPosVec.x = pStickCtx->stick_x;
        stickPosVec.y = pStickCtx->stick_y;
        stickPosVec.z = 0.0f;
        deltaVec.x = stickPosVec.x - originVec.x;
        deltaVec.y = stickPosVec.y - originVec.y;
        deltaVec.z = originVec.x;
        len = vec3_length(&deltaVec);
        if (len > 0.0001f) {
            vec3_normalize(&deltaVec);
        }
        zeroVec.x = 0.0f;
        zeroVec.y = 0.0f;
        zeroVec.z = 1.0f;
        math_scalar_util_6(&moveDeltaVec, &deltaVec, &zeroVec);
        moveDeltaVec.x *= 0.007f;
        moveDeltaVec.y *= 0.007f;
        moveDeltaVec.z *= 0.007f;
        q = pStickCtx->quad38C;
        q[0].x = originVec.x - moveDeltaVec.x;
        q[0].y = originVec.y - moveDeltaVec.y;
        q[1].x = originVec.x + moveDeltaVec.x;
        q[1].y = originVec.y + moveDeltaVec.y;
        q[2].x = stickPosVec.x - moveDeltaVec.x;
        q[2].y = stickPosVec.y - moveDeltaVec.y;
        q[3].x = stickPosVec.x + moveDeltaVec.x;
        q[3].y = stickPosVec.y + moveDeltaVec.y;
        q = pStickCtx->quad35C;
        q[0].x = stickPosVec.x - 0.02f;
        q[0].y = stickPosVec.y - 0.02f;
        q[1].x = stickPosVec.x + 0.02f;
        q[1].y = stickPosVec.y - 0.02f;
        q[2].x = stickPosVec.x - 0.02f;
        q[2].y = stickPosVec.y + 0.02f;
        q[3].x = stickPosVec.x + 0.02f;
        q[3].y = stickPosVec.y + 0.02f;

        for (i = 0; i < pStickCtx->count; i++) {
            {
                u32 off = (u32)i * sizeof(LayerRec);
                *(F5ColorRGBA *)((u8 *)pStickCtx + off + ((u8 *)&pStickCtx->dir_slots[0].r - (u8 *)pStickCtx)) = caption_default_color_rgba;
            }
            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[pStickCtx->cap_idx])->recs)[i].r = caption_text_color_rgb[0];
            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[pStickCtx->cap_idx])->recs)[i].g = caption_text_color_rgb[1];
            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[pStickCtx->cap_idx])->recs)[i].b = caption_text_color_rgb[2];
        }

        if (len > 0.15f) {
            x = pStickCtx->stick_x;
            y = -pStickCtx->stick_y;
            if ((x >= 0.0f) & (y >= 0.0f)) {
                angle = (math_acos_via_asin_complement(x / len) * 360.0f) / F5_TWO_PI_F;
            } else if ((x < 0.0f) & (y >= 0.0f)) {
                angle = 180.0f - (math_acos_via_asin_complement(-x / len) * 360.0f) / F5_TWO_PI_F;
            } else if ((x < 0.0f) & (y < 0.0f)) {
                angle = (math_acos_via_asin_complement(-x / len) * 360.0f) / F5_TWO_PI_F + 180.0f;
            } else if ((x >= 0.0f) & (y < 0.0f)) {
                angle = 360.0f - (math_acos_via_asin_complement(x / len) * 360.0f) / F5_TWO_PI_F;
            } else {
                angle = 0.0f;
            }
            best_err = 400.0f;
            for (i = 0; i < pStickCtx->count; i++) {
                f32 a = pStickCtx->angles[i];
                f32 err;
                if ((a != 0.0f) | !(angle < 180.0f)) {
                    f32 d = 360.0f - angle;
                    err = (d < a) ? (a - d) : (d - a);
                } else {
                    err = angle;
                }
                if (err < best_err) {
                    best_err = err;
                    pStickCtx->sel_idx = i;
                }
            }
        } else {
            pStickCtx->sel_idx = 0xFF;
        }

        sel = pStickCtx->sel_idx;
        if (sel != 0xFF) {
            {
                u32 off = (u32)sel * sizeof(LayerRec);
                *(F5ColorRGBA *)((u8 *)pStickCtx + off + ((u8 *)&pStickCtx->dir_slots[0].r - (u8 *)pStickCtx)) = f5_color_rgba_color;
            }
            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[pStickCtx->cap_idx])->recs)[sel].r = g_ui_highlight_color_rgba.r;
            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[pStickCtx->cap_idx])->recs)[sel].g = g_ui_highlight_color_rgba.g;
            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[pStickCtx->cap_idx])->recs)[sel].b = g_ui_highlight_color_rgba.b;
            if (input_pressed_buttons(0) & A_BUTTON) {
                pStickCtx->enabled = 0;
                val = pStickCtx->event_bytes[sel];
                if (val != 0) {
                    if (val == 1) {
                        object_event_layer_dispatch(pStickCtx, pStickCtx->event_words[sel] & 0xFF);
                        pStickCtx->enabled = val;
                    } else {
                        g_debug_wheel_selection_ret.action_code = val;
                        g_debug_wheel_selection_ret.stick_ctx = pStickCtx->event_words[sel];
                        return &g_debug_wheel_selection_ret;
                    }
                }
            }
        }
    }
    return 0;
}
/* --- member 8: object_layer_clone_scaled --- */
/* @rodata_f32 0x42a00000=object_layer_clone_scaled_scale_factor */
/* MATCHING TIER-1 C FUNCTION: object_layer_clone_scaled @ 0x41003698 (512 B, profile=gcc295_fpfix_o2_r4k_cop1_gas0) */


void object_layer_clone_scaled(CanvasCtx *dst, Rs3dTexEventLayerCtx *src)
{
  F5_PTR_CELL(EngineGameState) *caption_ctx_tbl;
  u8 i;
  Rs3dMtx3x4 tmp;
  
  dst->fov = coldtbl_ratio_scale_f32(80.0f);
  caption_ctx_tbl = (F5_PTR_CELL(EngineGameState) *)g_caption_ctx_table;
  for (i = 0; i < 8; i++)
  {
    layer_record_dispatch(F5_PTR(void, src->caption_layer_hdr), (F5_PTR_GET(caption_ctx_tbl[src->cap_idx], EngineGameState))->cog_state_word + (i * 0x3C), 0);
  }

  layer_record_dispatch(F5_PTR(void, src->caption_layer_hdr), &src->caption_slot, 0);
  if (src->enabled != 0)
  {
    src->draw_node_head = 0;
    F5_PTR_STORE(&(dst->draw_list_head), F5_PTR_CELL(void), &src->draw_node_head);
    dst->layer_head = (u32)zero_arg_heap_free_leaker(F5_PTR(void, src->slot_layer_hdr), -1);
    dst->layer_rec_ptr = 0;
    tmp = *(Rs3dMtx3x4 *)dst->mtx;
    matrix_identity_init(dst->mtx);
    dl_segment_begin(dst);
    frame_counter_reset();
    *(Rs3dMtx3x4 *)dst->mtx = tmp;
    for (i = 0; i < src->count; i++)
    {
      caption_ctx_tbl = (F5_PTR_CELL(EngineGameState) *)g_caption_ctx_table;
      layer_record_dispatch(F5_PTR(void, src->caption_layer_hdr), (F5_PTR_GET(caption_ctx_tbl[src->cap_idx], EngineGameState))->cog_state_word + (i * 0x3C), 1);
    }

    layer_record_dispatch(F5_PTR(void, src->caption_layer_hdr), &src->caption_slot, 1);
  }
  dst->layer_head = (u32)zero_arg_heap_free_leaker(F5_PTR(void, src->caption_layer_hdr), -1);
  dst->layer_rec_ptr = 0;
  F5_PTR_STORE(&(dst->draw_list_head), F5_PTR_CELL(void), 0);
}
/* --- member 9: append_event_triple_to_fixed8_table --- */


s32 append_event_triple_to_fixed8_table(Rs3dTexEventLayerCtx *eventTablePtrWord, s32 eventWordAValue, u8 eventByteValue, s32 eventWordCValue) {
    u8 idx;
    if (eventTablePtrWord->count < 8) {
        idx = eventTablePtrWord->count;
        eventTablePtrWord->items[idx] = eventWordAValue;
        eventTablePtrWord->event_bytes[idx] = eventByteValue;
        eventTablePtrWord->event_words[idx] = eventWordCValue;
        eventTablePtrWord->count++;
        return 1;
    }
    return 0;
}
