/* MATCHING TIER-1 GROUP TU (13 fns): text_page_record_formatter + texture_loader_main + text_grad_textures_build + frontend_init_step_b + set_texture_load_pending_from_callback_arg + text_page_record_assemble + build_text_page_tile_entries + destroy_text_page_tracking_ctx_cells + alloc_text_page_record + pack_rec_layer_fields_for_dl_handoff + text_page_update_layer_pair_transform + rec_fields_dl_handoff_pack + update_layer_pair_transform_and_dispatch
   union 0x41096ec0..0x41098018 (4440 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "types.h"
#include "f5_shared_types.h"

/* --- member 0 (head): text_page_record_formatter --- */
/* @rodata_f32 0x3f800000=kRodata_text_page_record_formatter_one_f32 */


extern void mem_zero_dcache(void *, s32);
extern s32 sprintf(char *, const char *, s32);
extern void * heap_alloc(u32, u16);

extern const char g_text_backdrop_path_fmt[];
extern const TextPageTagPrefix g_text_page_tag_prefix;

extern TextPageDim *res_load_by_name(char *);
extern void *name_table_entry_walk(char *, char *);
extern void c_memcpy(void *, void *, s32);
extern s32 tex_desc_relay();
extern void heap_free(void *);
extern const char g_text_tile_index_fmt[];
extern u8 g_text_page_next_id;
extern u32 texture_load_pending_w;
extern const u8 g_text_grad1_name_template[20];
extern const u8 g_text_grad2_name_template[20];
extern const TexDescGradReq g_text_grad1_horiz_tex_req;
extern const TexDescGradReq g_text_grad1_vert_tex_req;
extern s16 tex_desc_res_a;
extern s16 tex_desc_res_b;
extern f32 math_ease_in_out_quad(f32);
extern void build_text_page_tile_entries(void *owner_v, void *rec_v, u16 count);
extern void destroy_text_page_tracking_ctx_cells();
extern TextPageObj *alloc_text_page_record(s32 textPageSubKeyValue, s16 textPageHeaderS16First, s16 textPageHeaderS16Second);
extern void fmt_snprintf(char *, const char *, s32);
extern void rec_fields_dl_handoff_pack(s32 handoffChanArg, LayerAnimArg *box, void *boxField8PtrArg, u16 boxVal10Arg, u16 boxVal12Arg, f32 boxValCFArg, u8 handoffKeyByteArg);
extern void update_layer_pair_transform_and_dispatch(s32 lookupContextKeyWord, s32 dispatchContextWord, LayerAnimArg *pLayerPairParams, f32 layerPosOffsetFloat);
extern void record_dl_handoff(s32, LayerRec *, u8);
#ifdef PC_PORT
extern u8 keyed_entry_byte_lookup(s32, LayerRec *);
#else
extern s32 keyed_entry_byte_lookup(s32, LayerRec *);
#endif
extern void layer_record_dispatch(s32, LayerRec *, s32);

void text_page_record_formatter(TextPageObj *obj, TexDescReq *req, s32 pageNumWord) {
    char path[64];
    JpegOpenCfg cfg;
    u32 info_buf;
    JpegInfo *res;
    u32 i;
    LayerRec *layer;

    cfg.w = (u8)obj->tile_w;
    cfg.h = (u8)obj->tile_h;
    cfg.dim_w = (u8)obj->dim_w;
    cfg.dim_h_byte = (u8)obj->dim_h;
    cfg.color_fmt = F5_U32_B3(&F5_PTR(TextPageDim, obj->dim)->flags);
    cfg.flags_byte = 0;
    cfg.mode = 0x10;
    mem_zero_dcache(req, 0x58);
    if (obj->dim_w != 0 && obj->dim_h != 0) {
        cfg.mode |= 0x20;
    }
    sprintf(path, g_text_backdrop_path_fmt, pageNumWord);
    res = jpeg_open(path, &cfg, (u8 *)&info_buf);
    F5_PTR_STORE(&req->jpeg_info_ptr, void, res);
    if (F5_PTR(TextPageDim, obj->dim)->w == 0) {
        F5_PTR(TextPageDim, obj->dim)->w = (cfg.mode & 0x20) ? obj->dim_w : res->w;
        F5_PTR(TextPageDim, obj->dim)->h = (cfg.mode & 0x20) ? obj->dim_h : F5_PTR(JpegInfo, req->jpeg_info_ptr)->h;
        switch (((u32)F5_PTR(TextPageDim, obj->dim)->flags)) {
        case F5_TEX_FMT_RGBA16:
            obj->bpp = 4;
            break;
        case F5_TEX_FMT_RGBA32:
            obj->bpp = 8;
            break;
        case F5_TEX_FMT_I4:
            obj->bpp = 1;
            break;
        case F5_TEX_FMT_I8:
            obj->bpp = 2;
            break;
        }
        obj->tile_count = ((s32)(F5_PTR(TextPageDim, obj->dim)->w + obj->tile_w - 1) / (s32)obj->tile_w) *
                          ((s32)(F5_PTR(TextPageDim, obj->dim)->h + obj->tile_h - 1) / (s32)obj->tile_h);
        obj->tile_table = (u32)(u16 *)heap_alloc(obj->tile_count * 2, 0U);
        for (i = 0; i < obj->tile_count; i++) {
            F5_PTR(u16, obj->tile_table)[i] = 0xFFFF;
        }
        if (F5_PTR(LayerRec, obj->layer) == NULL) {
            F5_PTR_STORE(&obj->layer, LayerRec, (LayerRec *)heap_alloc(0x3C, 0U));
            mem_zero_dcache(F5_PTR(LayerRec, obj->layer), 0x3C);
        }
        layer = F5_PTR(LayerRec, obj->layer);
        F5_PTR_STORE(&(layer->tile_table), void, F5_PTR(u16, obj->tile_table));
        layer->w = (s16)(F5_PTR(TextPageDim, obj->dim)->w / obj->tile_w);
        layer->h = (s16)(F5_PTR(TextPageDim, obj->dim)->h / obj->tile_h);
        layer->r = 0xFF;
        layer->g = 0xFF;
        layer->b = 0xFF;
        layer->a = 0xFF;
        layer->scale_y = 1.0f;
        layer->scale_x = 1.0f;
    }
    __builtin_memcpy(&req->tag, &g_text_page_tag_prefix, 6);
    ((u8 *)&req->tag.tag_word0)[1] = obj->page_id + 0x41;
    req->tile_w = obj->tile_w;
    req->tile_h = obj->tile_h;
    req->mips = 1;
    F5_PTR_STORE(&req->name_ptr, void, &req->tag);
    req->flags = ((u32)F5_PTR(TextPageDim, obj->dim)->flags);
    F5_PTR_STORE(&req->pixel_buf_ptr, void, heap_alloc((s32)(obj->tile_w * obj->tile_h * obj->bpp) >> 1, 0U));
}
/* --- member 1: texture_loader_main --- */
/* @rodata_f32 0x3f800000=kRodata_texture_loader_main_one_f32 */


TextPageObj *texture_loader_main(s32 resourceIdxWord, s32 tile_w, s32 tile_h, u8 flag_hi) {
    char tag[64];
    char path[64];
    TexDesc req;
    TexNameRecCanon name_rec;
    TexNameRecCanon *rec_ptr;
    TextPageObj *page;
    LayerRec *layer;
    s32 pal_cnt;
    s32 fmt;
    s32 i;
    u8 *src_pix;
    s32 pal_bytes;

    page = (TextPageObj *)heap_alloc(0x34, 0U);
    mem_zero_dcache(page, 0x34);
    sprintf(path, g_text_backdrop_path_fmt, resourceIdxWord);
    page->dim = (u32)res_load_by_name(path);
    page->tile_w = (u16)tile_w;
    page->tile_h = (u16)tile_h;
    page->page_id = g_text_page_next_id++;
    page->bpp = 2;
    pal_cnt = 0x100;
    if ((F5_PTR(TextPageDim, page->dim)->flags & 7) == 0 || (F5_PTR(TextPageDim, page->dim)->flags & 7) == 4) {
        page->bpp = 1;
        pal_cnt = 0x10;
    }
    if ((F5_PTR(TextPageDim, page->dim)->flags & 7) == 2) {
        page->bpp = 4;
    }
    if ((F5_PTR(TextPageDim, page->dim)->flags & 7) == 3) {
        page->bpp = 8;
    }
    page->tile_count = (F5_PTR(TextPageDim, page->dim)->w + page->tile_w - 1) / page->tile_w;
    page->tile_count *= (F5_PTR(TextPageDim, page->dim)->h + page->tile_h - 1) / page->tile_h;
    page->tile_table = (u32)(u16 *)heap_alloc(page->tile_count * 2, 0U);
    for (i = 0; (u32)i < page->tile_count; i++) {
        F5_PTR(u16, page->tile_table)[i] = 0xFFFF;
    }
    layer = (LayerRec *)heap_alloc(0x3C, 0U);
    page->layer = (u32)layer;
    mem_zero_dcache(layer, 0x3C);
    F5_PTR(LayerRec, page->layer)->tile_table = F5_PTR(u16, page->tile_table);
    __builtin_memcpy(tag, &g_text_page_tag_prefix, 6);
    tag[1] = (char)(page->page_id + 0x41);
    rec_ptr = &name_rec;
    mem_zero_dcache(rec_ptr, 0x14);
    mem_zero_dcache(&req, 0x38);
    name_table_entry_walk(name_rec.name, tag);
    req.tile_w = page->tile_w;
    req.tile_h = page->tile_h;
    req.mips = 1;
    req.flags = F5_PTR(TextPageDim, page->dim)->flags;
    F5_PTR_STORE(&(req.name_ptr), char, name_rec.name);
    if (flag_hi) {
        req.flags |= 0x20000000;
    }
    F5_PTR_STORE(&(req.palette), u8, &F5_PTR(u8, page->dim)[0x10]);
    F5_PTR_STORE(&(req.pixels), u8, (u8 *)heap_alloc((s32)(page->tile_w * page->tile_h * page->bpp) >> 1, 0U));
    src_pix = &F5_PTR(u8, page->dim)[0x10] + ((F5_PTR(TextPageDim, page->dim)->flags < 0) ? (pal_cnt * 4) : (pal_cnt * 3));
    if ((F5_PTR(TextPageDim, page->dim)->flags & 7) == 4 || (F5_PTR(TextPageDim, page->dim)->flags & 7) == 5 || (F5_PTR(TextPageDim, page->dim)->flags & 7) == 2 || (F5_PTR(TextPageDim, page->dim)->flags & 7) == 3) {
        src_pix = &F5_PTR(u8, page->dim)[0x10];
    }
    for (i = 0; (u32)i < page->tile_count; i++) {
        u16 cols;
        u32 off;
        u32 row;
        sprintf(name_rec.name + 2, g_text_tile_index_fmt, i);
        sprintf((F5_PTR_LOAD(&(req.name_ptr), char)) + 2, g_text_tile_index_fmt, i);
        off = (i % (F5_PTR(TextPageDim, page->dim)->w / page->tile_w)) * page->tile_w;
        off += (i / (F5_PTR(TextPageDim, page->dim)->w / page->tile_w)) * page->tile_h * F5_PTR(TextPageDim, page->dim)->w;
        off *= page->bpp;
        off >>= 1;
        for (row = 0; row < page->tile_h; row++) {
            c_memcpy((F5_PTR_LOAD(&(req.pixels), u8)) + ((row * page->tile_w * page->bpp) >> 1),
                     src_pix + (off + ((row * F5_PTR(TextPageDim, page->dim)->w * page->bpp) >> 1)),
                     (s32)(page->tile_w * page->bpp) / 2);
        }
        if (texture_load_pending_w != 0) {
            req.tile_h = ((u16 *)texture_load_pending_w)[i];
        }
        F5_PTR(u16, page->tile_table)[i] = tex_desc_relay(rec_ptr, &req);
    }
    heap_free((F5_PTR_LOAD(&(req.pixels), u8)));
    layer->w = (s16)(F5_PTR(TextPageDim, page->dim)->w / page->tile_w);
    layer->h = (s16)(F5_PTR(TextPageDim, page->dim)->h / page->tile_h);
    layer->r = 0xFF;
    layer->g = 0xFF;
    layer->b = 0xFF;
    layer->a = 0xFF;
    layer->scale_y = 1.0f;
    layer->scale_x = 1.0f;
    heap_free(F5_PTR(TextPageDim, page->dim));
    texture_load_pending_w = 0;
    return page;
}

/* --- member 2: text_grad_textures_build --- */
/* @rodata_f64 0x41f0000000000000=kRodata_text_grad_textures_build_two32_f64 */
/* @rodata_f32 0x3c800000=kRodata_text_grad_textures_build_0p015625_f32 0x44da4000=kRodata_text_grad_textures_build_1746_f32 0x4f000000=kRodata_text_grad_textures_build_two31_f32 0x4f000000=kRodata_text_grad_textures_build_two31_f32_b */


void text_grad_textures_build(f32 fadeClampMaxFloat) {
    u8 buf0[0x200];
    u8 buf1[0x200];
    u8 buf2[0x200];
    u8 name1[0x40];
    u8 name2[0x40];
    TexDescGradReq req1;
    TexDescGradReq req2;
    u32 y;
    u32 x;

    __builtin_memcpy(name1, g_text_grad1_name_template, 20);
    __builtin_memcpy(name2, g_text_grad2_name_template, 20);
    __builtin_memcpy(&req1, &g_text_grad1_horiz_tex_req, 0x38);
    __builtin_memcpy(&req2, &g_text_grad1_vert_tex_req, 0x38);

    for (y = 0; y < 64; y++) {
        for (x = 0; x < 8; x++) {
            f32 v;
            buf0[y * 8 + x] = 0xFF;
            v = math_ease_in_out_quad((f32)y * 0.015625f) * 1746.0f;
            if (v > fadeClampMaxFloat) {
                v = fadeClampMaxFloat;
            }
            buf1[y * 8 + x] = (u8)(u32)v;
            buf2[x * 64 + y] = (u8)(u32)v;
        }
    }

    req2.pixels =(u32)( buf0);
    req2.palette =(u32)( buf1);
    req1.pixels =(u32)( buf0);
    req1.palette =(u32)( buf2);
    tex_desc_res_a = tex_desc_relay(name1, &req1);
    tex_desc_res_b = tex_desc_relay(name2, &req2);
}

/* --- member 3: frontend_init_step_b --- */

void frontend_init_step_b(void)

{
  texture_load_pending_w = 0;
  return;
}

/* --- member 4: set_texture_load_pending_from_callback_arg --- */

void set_texture_load_pending_from_callback_arg(u32 stored_val)

{
  texture_load_pending_w = stored_val;
  return;
}

/* --- member 5: text_page_record_assemble --- */
/* @rodata_f32 0x3f800000=kRodata_text_page_record_assemble_one_f32 */


TextPageObj *text_page_record_assemble(s32 formatterCtxArg, s32 allocCtxArg, s16 pageDivWArg, s16 pageDivHArg, s16 objField4ValArg, s16 objField5ValArg) {
    u8 buf[128];
    TextPageObj *obj;
    TextPageDim *dim;
    LayerRec *layer;

    obj = alloc_text_page_record(allocCtxArg, pageDivWArg, pageDivHArg);
    if ((objField4ValArg != 0) & (objField5ValArg != 0)) {
        obj->dim_w = objField4ValArg;
        obj->dim_h = objField5ValArg;
    }
    text_page_record_formatter(obj, buf, formatterCtxArg);
    build_text_page_tile_entries(obj, buf, F5_U32_LO16(&obj->tile_count));
    dim = F5_PTR(TextPageDim, obj->dim);
    layer = F5_PTR(LayerRec, obj->layer);
    layer->w = (s16)((s32)dim->w / pageDivWArg);
    layer->h = (s16)((s32)dim->h / pageDivHArg);
    layer->r = 0xFF;
    layer->g = 0xFF;
    layer->b = 0xFF;
    layer->a = 0xFF;
    layer->scale_y = 1.0f;
    layer->scale_x = 1.0f;
    destroy_text_page_tracking_ctx_cells(buf);
    return obj;
}

/* --- member 6: build_text_page_tile_entries --- */
typedef struct TextPageStoreOwner {
    u8 pad0[0x14];
    F5Ptr32 table;
} TextPageStoreOwner;
typedef struct TextPageTileRec {
    s32 idx;
    u8 header_bytes[6];
    char name[0xE];
    u32 tile_buf;
    u8 pad1c[0x34];
    u32 jpeg_ctx;
} TextPageTileRec;

void build_text_page_tile_entries(void *owner_v, void *rec_v, u16 count) {
    TextPageStoreOwner *owner = (TextPageStoreOwner *)owner_v;
    TextPageTileRec *rec = (TextPageTileRec *)rec_v;
    u32 i;
    for (i = 0; i < count; i++) {
        u16 val;
        fmt_snprintf(rec->name, g_text_tile_index_fmt, rec->idx);
        jpeg_decode_tile(rec->jpeg_ctx, rec->tile_buf, 0);
        val = tex_desc_relay(&rec->header_bytes, &rec->tile_buf);
        F5_PTR(u16, owner->table)[rec->idx] = val;
        rec->idx++;
    }
}

/* --- member 7: destroy_text_page_tracking_ctx_cells --- */

void destroy_text_page_tracking_ctx_cells(TextPageTrackCtx *ctx)
{
  heap_free(ctx->work_buf);
  jpeg_destroy_context(ctx->jpeg_ctx);
}

/* --- member 8: alloc_text_page_record --- */

TextPageObj *alloc_text_page_record(s32 textPageSubKeyValue, s16 textPageHeaderS16First, s16 textPageHeaderS16Second) {
    TextPageObj *page;
    TextPageDim *dim;
    u8 latchedSeqByteValue;

    page = (TextPageObj *)heap_alloc(sizeof(TextPageObj), 0);
    mem_zero_dcache(page, sizeof(TextPageObj));
    dim = (TextPageDim *)heap_alloc(0x14, 0);
    page->dim = (u32)dim;
    mem_zero_dcache(dim, 0x14);
    page->tile_w = (u16)textPageHeaderS16First;
    page->tile_h = (u16)textPageHeaderS16Second;
    F5_PTR(TextPageDim, page->dim)->flags = textPageSubKeyValue;
    latchedSeqByteValue = g_text_page_next_id;
    g_text_page_next_id = latchedSeqByteValue + 1;
    page->page_id = latchedSeqByteValue;
    return page;
}

/* --- member 9: pack_rec_layer_fields_for_dl_handoff --- */

void pack_rec_layer_fields_for_dl_handoff(u32 ctx_arg, TextPageObj *page, f32 forwarded_arg, u8 forwarded_byte)
{
  TextPageDim *dim = F5_PTR(TextPageDim, page->dim);
  rec_fields_dl_handoff_pack(ctx_arg, (LayerAnimArg *)((u8 *)page + 0x1c), F5_PTR(void, page->layer),
               dim->w, dim->h, forwarded_arg, forwarded_byte);
}

/* --- member 10: text_page_update_layer_pair_transform --- */

void text_page_update_layer_pair_transform(u32 ctx_a, u32 ctx_b, int buf_ptr, f32 arg_a3)

{update_layer_pair_transform_and_dispatch(ctx_a,ctx_b,F5_PTR(void, buf_ptr + 0x1c),arg_a3);
  return;
}

/* --- member 11: rec_fields_dl_handoff_pack --- */


void rec_fields_dl_handoff_pack(s32 handoffChanArg, LayerAnimArg *box, void *boxField8PtrArg, u16 boxVal10Arg, u16 boxVal12Arg, f32 boxValCFArg, u8 handoffKeyByteArg) {
    LayerRec *la;
    LayerRec *lb;
    la = heap_alloc(0x3C, 0);
    F5_PTR_STORE(&(box->first), LayerRec, la);
    lb = heap_alloc(0x3C, 0);
    F5_PTR_STORE(&(box->second), LayerRec, lb);
    mem_zero_dcache(la, 0x3C);
    mem_zero_dcache(lb, 0x3C);
    F5_PTR_STORE(&(box->base), LayerRec, boxField8PtrArg);
    box->box_val10_arg = boxVal10Arg;
    box->box_val_cf_arg = boxValCFArg;
    box->box_val12_arg = boxVal12Arg;
    F5_PTR_STORE(&(la->tile_table), void, &tex_desc_res_a);
    F5_PTR_STORE(&(lb->tile_table), void, &tex_desc_res_b);
    lb->flags = 0x23;
    la->flags = 0x23;
    lb->h = 1;
    lb->w = 1;
    la->h = 1;
    la->w = 1;
    record_dl_handoff(handoffChanArg, la, handoffKeyByteArg);
    record_dl_handoff(handoffChanArg, lb, handoffKeyByteArg);
}
/* --- member 12: update_layer_pair_transform_and_dispatch --- */
/* @rodata_f32 0x3c800000=kTextPageLayerTransform_Inv64Scale 0x3e000000=kRodata_update_layer_pair_transform_and_dispatch_0p125_f32 0x3fa00000=kRodata_update_layer_pair_transform_and_dispatch_1p25_f32 0x3f000000=kRodata_update_layer_pair_transform_and_dispatch_half_f32 */


void update_layer_pair_transform_and_dispatch(s32 lookupContextKeyWord, s32 dispatchContextWord, LayerAnimArg *pLayerPairParams, f32 layerPosOffsetFloat) {
    LayerRec *pFirstLayerRec = F5_PTR(LayerRec, pLayerPairParams->first);
    LayerRec *pSecondLayerRec;
    LayerRec *pBaseScaleLayerRec;
    u8 baseLayerFlagByte;
    s32 dispatchKeyValue;

    pFirstLayerRec->scale_x = ((f32)pLayerPairParams->box_val10_arg + pLayerPairParams->box_val_cf_arg) * 0.015625f;
    pFirstLayerRec->scale_y = pLayerPairParams->box_val_cf_arg * 0.125f * 1.25f;
    pSecondLayerRec = F5_PTR(LayerRec, pLayerPairParams->second);
    pSecondLayerRec->scale_x = pLayerPairParams->box_val_cf_arg * 0.125f;
    pSecondLayerRec->scale_y = ((f32)pLayerPairParams->box_val12_arg + (pLayerPairParams->box_val_cf_arg * 0.0f) * 0.5f) * 0.015625f;
    pBaseScaleLayerRec = F5_PTR(LayerRec, pLayerPairParams->base);
    pFirstLayerRec->scale_x = pFirstLayerRec->scale_x * pBaseScaleLayerRec->scale_x;
    pSecondLayerRec->scale_x = pSecondLayerRec->scale_x * pBaseScaleLayerRec->scale_x;
    pFirstLayerRec->scale_y = pFirstLayerRec->scale_y * pBaseScaleLayerRec->scale_y;
    pSecondLayerRec->scale_y = pSecondLayerRec->scale_y * pBaseScaleLayerRec->scale_y;
    pFirstLayerRec->pos_x = pBaseScaleLayerRec->pos_x + layerPosOffsetFloat;
    pFirstLayerRec->pos_y = (pBaseScaleLayerRec->pos_y + layerPosOffsetFloat) + ((f32)pLayerPairParams->box_val12_arg * pBaseScaleLayerRec->scale_y);
    pSecondLayerRec->pos_x = (pBaseScaleLayerRec->pos_x + layerPosOffsetFloat) + ((f32)pLayerPairParams->box_val10_arg * pBaseScaleLayerRec->scale_x);
    pSecondLayerRec->pos_y = pBaseScaleLayerRec->pos_y + layerPosOffsetFloat;
    baseLayerFlagByte = pBaseScaleLayerRec->a;
    pSecondLayerRec->a = baseLayerFlagByte;
    pFirstLayerRec->a = baseLayerFlagByte;
    if (baseLayerFlagByte != 0) {
        dispatchKeyValue = keyed_entry_byte_lookup(lookupContextKeyWord, pBaseScaleLayerRec);
    } else {
        dispatchKeyValue = 0;
    }
    layer_record_dispatch(dispatchContextWord, pFirstLayerRec, dispatchKeyValue);
    layer_record_dispatch(dispatchContextWord, pSecondLayerRec, dispatchKeyValue);
}