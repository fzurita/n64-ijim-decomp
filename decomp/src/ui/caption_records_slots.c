/* MATCHING TIER-1 GROUP TU (22 fns): caption_record_scale_centered + emit_caption_text + caption_dual_slot_emit_alloc + caption_slot_pair_toggle_dispatch + bank_slot_rate_advance + caption_ctx_table_reset + mint_handle_table_entries + caption_bank_enqueue_layers + dispatch_caption_records + caption_metrics_configure + store_measure_fnptr_from_arg + read_desc_caption_records + rgb_triple_subentry_stage + caption_bank_set_shadow_style + caption_glyph_width_advance_scaled + width_fold_helper_caller + particle_phase_init + particle_slot_lifetime_interpolate_tick + particle_table_zero_init + part_entry_append_load_textures + twelve_slot_table_slot_alloc + twelve_slot_table_find_by_id
   union 0x410ad390..0x410af6a8 (8984 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "f5_shared_types.h"

/* --- member 0 (head): caption_record_scale_centered --- */
/* @rodata_f32 0x461c4000=kRodata_caption_record_scale_centered_10000_f32 0xc61c4000=kRodata_caption_record_scale_centered_neg_10000_f32 0x3f000000=kRodata_caption_record_scale_centered_half_f32 0x3f800000=kRodata_caption_record_scale_centered_one_f32 */


extern u32 g_caption_ctx_table[];
extern s32 caption_advance_for_tile_id(s32, u16);

extern u16 g_caption_layout_flags;
extern s16 g_caption_line_extent_total;
extern s16 g_caption_max_width;
extern u32 g_caption_measure_fn;
extern s32 caption_advance_for_char(FontObj *, s32);
extern u16 caption_tile_id_for_char(FontObj *, u8);
extern void layer_record_dispatch(void *, s32, u8);
extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache(void *, s32);
extern void bank_slot_rate_advance(BankSlot *pBankSlot, f32 alphaScale, f32 rateScale);
extern void *font_loader(void *, u8, s32);
extern void font_desc_constructor(void *, s8, s8);
extern void glyph_advance_deltas_apply(void *, s32);
extern s32 glyph_advance_deltas;
extern void record_dl_handoff();
extern void particle_phase_init();
extern s32 rand_next(void);
extern void particle_slot_lifetime_interpolate_tick(s32 unusedArg0Word, ParticleInterpDesc *pParticleSrc, s32 unusedArg2Word, ParticleInterpSlot *pParticleSlot, u8 interpScaleWord);
extern f32 frame_dt;
extern void matrix_identity_init(void *);
extern s32 sprintf(char *, const char *, ...);
extern s16 tex_desc_load_register(char *, s32, s32);
extern const char g_part_tex_single_name_fmt[];
extern const char g_part_tex_indexed_name_fmt[];
extern void node_pending_pair_clear(void *);

f32 caption_record_scale_centered(u16 captionCtxIdxWord, u16 captionRecIdxWord, f32 scaleFloat) {
    f32 min_x = 10000.0f;
    f32 max_y = -10000.0f;
    s32 i = 0;
    CaptionCtx *ctx = F5_PTR(CaptionCtx, g_caption_ctx_table[captionCtxIdxWord]);
    CaptionRec *rec = &(F5_PTR_LOAD(&(ctx->recs), CaptionRec))[captionRecIdxWord];
    f32 min_y = 10000.0f;
    f32 max_x = -10000.0f;

    for (i = 0; i < rec->count; i++) {
        s32 adv = caption_advance_for_tile_id((F5_PTR_LOAD(&(F5_PTR(CaptionCtx, g_caption_ctx_table[captionCtxIdxWord])->font_obj_or_cap_entry_ptr), void)), F5_PTR(u16, rec->tiles)[i]);
        s32 cx = F5_PTR(CaptionPair, rec->coords)[i].x;
        s32 cy = F5_PTR(CaptionPair, rec->coords)[i].y;
        s32 line_h = F5_PTR(CaptionCtx, g_caption_ctx_table[captionCtxIdxWord])->line_h;
        f32 rx = (f32)(cx + adv);
        f32 ry = (f32)(cy + line_h);
        if (rx > max_x) {
            max_x = rx;
        }
        if ((f32)cx < min_x) {
            min_x = (f32)cx;
        }
        if (ry > max_y) {
            max_y = ry;
        }
        if ((f32)cy < min_y) {
            min_y = (f32)cy;
        }
    }

    {
        f32 mid_x = ((max_x - min_x) * 0.5f) + min_x;
        f32 span_y = max_y - min_y;
        f32 inv = 1.0f - scaleFloat;
        f32 dy;
        rec->sx = scaleFloat;
        rec->sy = scaleFloat;
        rec->x = (f32)(F5_PTR_LOAD(&(ctx->anchors), CaptionPair))[captionRecIdxWord].x + (inv * mid_x);
        dy = (inv * span_y) * 0.5f;
        rec->y = (f32)(F5_PTR_LOAD(&(ctx->anchors), CaptionPair))[captionRecIdxWord].y + dy;
        return dy;
    }
}
/* --- member 1: emit_caption_text --- */


void emit_caption_text(u16 bank, CaptionRec *rec, s32 unused, u8 *str, f32 x, f32 y) {
    CaptionCtx *ctx;
    s32 pen_x;
    u16 *tiles;
    s32 color_idx;
    CaptionPair *coords_base;
    s32 count;
    s32 line_y;
    u8 *p;
    CaptionPair *cur_coord;
    u8 ch;

    ctx = F5_PTR(CaptionCtx, g_caption_ctx_table[bank]);
    if (g_caption_layout_flags & 8) {
        pen_x = F5_CALL_CAPTION_MEASURE(g_caption_measure_fn, 0);
    } else {
        pen_x = 0;
    }

    tiles = F5_PTR(u16, rec->tiles);
    color_idx = 0;
    coords_base = F5_PTR(CaptionPair, rec->coords);
    line_y = 0;
    count = 0;
    p = str;
    cur_coord = coords_base;

    while (1) {
        ch = *p++;
        if (ch == ' ') {
            pen_x += caption_advance_for_char(F5_PTR(FontObj, ctx->font_obj_or_cap_entry_ptr), ' ') + F5_PTR(FontObj, ctx->font_obj_or_cap_entry_ptr)->char_spacing;
            continue;
        }
        if (ch == '~') {
            line_y += 1;
            if (g_caption_layout_flags & 8) {
                pen_x = F5_CALL_CAPTION_MEASURE(g_caption_measure_fn, (s16)line_y);
            } else {
                pen_x = 0;
            }
            continue;
        }
        if (ch == '\n') {
            line_y += ctx->line_h + F5_PTR(FontObj, ctx->font_obj_or_cap_entry_ptr)->line_spacing;
            if (g_caption_layout_flags & 8) {
                pen_x = F5_CALL_CAPTION_MEASURE(g_caption_measure_fn, (s16)line_y);
            } else {
                pen_x = 0;
            }
            continue;
        }
        if (ch == '\0') {
            break;
        }
        if ((u8)(ch - 1) < 4) {
            color_idx = ch - 1;
            continue;
        }

        {
            GlyphDesc *g;
            tiles[count] = caption_tile_id_for_char(F5_PTR(FontObj, ctx->font_obj_or_cap_entry_ptr), ch) | (color_idx << 14);
            g = &F5_PTR(GlyphDesc, F5_PTR(FontObj, ctx->font_obj_or_cap_entry_ptr)->glyphs)[ch];
            cur_coord->x = pen_x;
            cur_coord->y = line_y - g->advance;
        }
        pen_x += caption_advance_for_char(F5_PTR(FontObj, ctx->font_obj_or_cap_entry_ptr), ch) + F5_PTR(FontObj, ctx->font_obj_or_cap_entry_ptr)->char_spacing;
        count++;
        cur_coord++;

        if (g_caption_layout_flags & 4) {
            if (pen_x > g_caption_max_width) {
                p--;
                cur_coord--;
                count--;
                if (*p == ' ') {
                    *p = '\n';
                } else {
                    s32 limit;
                    u8 scan_ch;
                    do {
                        p--;
                        scan_ch = *p;
                        if (count) {
                            limit = ' ';
                        }
                        cur_coord--;
                        count--;
                    } while (scan_ch != limit);
                    *p = '\n';
                }
            }
        }
    }

    rec->count = count;
    rec->x = x;
    rec->y = y;

    if (g_caption_layout_flags & 0x12) {
        s32 line_idx = 0;
        if (count > 0) {
            do {
                s16 end = line_idx;
                s16 line_w;
                while (end < count) {
                    s16 prev = end;
                    end++;
                    if (prev < count - 1) {
                        if (coords_base[end].x <= coords_base[prev].x) {
                            break;
                        }
                    }
                }
                line_w = coords_base[end - 1].x + caption_advance_for_tile_id(F5_PTR(FontObj, F5_PTR(CaptionCtx, g_caption_ctx_table[bank])->font_obj_or_cap_entry_ptr), tiles[end - 1]);
                if ((s16)line_idx < end) {
                    s16 k;
                    s32 diff = g_caption_line_extent_total - line_w;
                    for (k = line_idx; k < end; k++) {
                        s32 xval = coords_base[k].x;
                        if (g_caption_layout_flags & 2) {
                            xval += (diff / 2);
                        } else {
                            xval += diff;
                        }
                        coords_base[k].x = xval;
                    }
                }
                line_idx = end;
            } while (line_idx < count);
        }
    }
}
/* --- member 2: caption_dual_slot_emit_alloc --- */


BankSlot *caption_dual_slot_emit_alloc(u16 ctxIdxWord, s32 emitParamWord, u16 bankFlagWord, u16 slotIdxWord, s16 xCoordS16, s16 yCoordS16) {
    CaptionCtx *ctx1 = F5_PTR(CaptionCtx, g_caption_ctx_table[ctxIdxWord]);
    CaptionRec *rec = &(F5_PTR_LOAD(&(ctx1->recs), CaptionRec))[slotIdxWord];
    f32 fx = (f32)xCoordS16;
    f32 fy = (f32)yCoordS16;
    u16 slot2;
    CaptionCtx *ctx2;
    BankSlot *res;

    ctx1->slot_mask |= 1 << slotIdxWord;
    F5_PTR_STORE(&rec->coords, void, (F5_PTR_LOAD(&ctx1->pool_u.coords_pool, u8)) + (ctx1->slot_cap * slotIdxWord) * 4);
    F5_PTR_STORE(&rec->tiles, void, (F5_PTR_LOAD(&ctx1->tile_pool, u8)) + (ctx1->slot_cap * slotIdxWord) * 2);
    emit_caption_text(ctxIdxWord, rec, ctx1->slot_cap, F5_PTR(void, emitParamWord), fx, fy);
    if (ctx1->layer_hdr != 0) {
        layer_record_dispatch(F5_PTR(void, ctx1->layer_hdr), &(F5_PTR_LOAD(&(ctx1->recs), CaptionRec))[slotIdxWord], rec->count != 0);
    }
    rec->flags |= 1;
    (F5_PTR_LOAD(&(ctx1->anchors), CaptionPair))[slotIdxWord].x = (s16)fx;
    (F5_PTR_LOAD(&(ctx1->anchors), CaptionPair))[slotIdxWord].y = (s16)fy;

    slot2 = (u16)(slotIdxWord + 1);
    ctx2 = F5_PTR(CaptionCtx, g_caption_ctx_table[ctxIdxWord]);
    {
        CaptionRec *rec2 = &(F5_PTR_LOAD(&(ctx2->recs), CaptionRec))[slot2];
        ctx2->slot_mask |= 1 << slot2;
        F5_PTR_STORE(&rec2->coords, void, (F5_PTR_LOAD(&ctx2->pool_u.coords_pool, u8)) + (ctx2->slot_cap * slot2) * 4);
        F5_PTR_STORE(&rec2->tiles, void, (F5_PTR_LOAD(&ctx2->tile_pool, u8)) + (ctx2->slot_cap * slot2) * 2);
        emit_caption_text(ctxIdxWord, rec2, ctx2->slot_cap, F5_PTR(void, emitParamWord), fx, fy);
        if (ctx2->layer_hdr != 0) {
            layer_record_dispatch(F5_PTR(void, ctx2->layer_hdr), &(F5_PTR_LOAD(&(ctx2->recs), CaptionRec))[slot2], rec2->count != 0);
        }
        rec2->flags |= 1;
        (F5_PTR_LOAD(&(ctx2->anchors), CaptionPair))[slot2].x = (s16)fx;
        (F5_PTR_LOAD(&(ctx2->anchors), CaptionPair))[slot2].y = (s16)fy;
    }

    res = heap_alloc(0x18U, 0);
    mem_zero_dcache(res, 0x18);
    res->ctx_idx = (u8)ctxIdxWord;
    res->slot_idx = (u8)slotIdxWord;
    res->rate = (u8)bankFlagWord;
    res->x = xCoordS16;
    res->y = yCoordS16;
    res->layer_hdr = ctx1->layer_hdr;
    res->emit_param = emitParamWord;
    bank_slot_rate_advance(res, 1.0f, 0);
    return res;
}

/* --- member 3: caption_slot_pair_toggle_dispatch --- */
/* @rodata_f32 0x437f0000=kCaptionSlotDispatch_Alpha255Scale,kRodata_caption_slot_pair_toggle_dispatch_255_f32 */


static inline CaptionRec *dispatch_cap(u16 captionCtxIdx, s32 captionStateWord, u16 slotIdxWord, f32 captionXWord, f32 captionYWord) {
    CaptionCtx *ctx = F5_PTR(CaptionCtx, g_caption_ctx_table[captionCtxIdx]);
    CaptionRec *rec = &(F5_PTR_LOAD(&(ctx->recs), CaptionRec))[slotIdxWord];

    ctx->slot_mask |= 1 << slotIdxWord;
    F5_PTR_STORE(&rec->coords, void, (F5_PTR_LOAD(&ctx->pool_u.coords_pool, u8)) + (ctx->slot_cap * slotIdxWord) * 4);
    F5_PTR_STORE(&rec->tiles, void, (F5_PTR_LOAD(&ctx->tile_pool, u8)) + (ctx->slot_cap * slotIdxWord) * 2);
    emit_caption_text(captionCtxIdx, rec, ctx->slot_cap, F5_PTR(void, captionStateWord), captionXWord, captionYWord);
    if (ctx->layer_hdr != 0) {
        layer_record_dispatch(F5_PTR(void, ctx->layer_hdr), &(F5_PTR_LOAD(&(ctx->recs), CaptionRec))[slotIdxWord], rec->count != 0);
    }
    rec->flags |= 1;
    (F5_PTR_LOAD(&(ctx->anchors), CaptionPair))[slotIdxWord].x = (s16)captionXWord;
    (F5_PTR_LOAD(&(ctx->anchors), CaptionPair))[slotIdxWord].y = (s16)captionYWord;
    return &(F5_PTR_LOAD(&(ctx->recs), CaptionRec))[slotIdxWord];
}

u8 caption_slot_pair_toggle_dispatch(CaptionDualSlotToggle *captionPairObj, s32 captionStateWord) {
    captionPairObj->pair_toggle = 1 - captionPairObj->pair_toggle;
    dispatch_cap(captionPairObj->chan_id_8, captionStateWord, captionPairObj->pair_toggle + captionPairObj->base_idx_9, (f32)captionPairObj->float_arg_a, (f32)captionPairObj->float_arg_c);
    dispatch_cap(captionPairObj->chan_id_8, captionPairObj->saved_state_word, captionPairObj->base_idx_9 + (1 - captionPairObj->pair_toggle), (f32)captionPairObj->float_arg_a, (f32)captionPairObj->float_arg_c);
    if (captionPairObj->pair_state != 0) {
        captionPairObj->alpha_f = (captionPairObj->pair_state != -1) ? 255.0f : 0.0f;
    }
    captionPairObj->pair_state = (captionPairObj->alpha_f == 255.0f) ? -1 : 1;
    captionPairObj->saved_state_word = captionStateWord;
    return captionPairObj->pair_toggle + captionPairObj->base_idx_9;
}

/* --- member 4: bank_slot_rate_advance --- */
/* @rodata_f32 0x41f00000=bank_slot_rate_scale_factor 0x437f0000=kRodata_bank_slot_rate_advance_255_f32,bank_slot_rate_scale_factor_first,bank_slot_rate_scale_factor_second 0x4f000000=kRodata_bank_slot_rate_advance_two31_f32,kRodata_bank_slot_rate_advance_two31_f32_b */


void bank_slot_rate_advance(BankSlot *pBankSlot, f32 alphaScale, f32 rateScale) {
    f32 val;
    u8 a;
    u8 idx;
    s32 slot;
    CaptionCtx *ctx;
    CaptionRec *rec;
    void *hdr;

    if (pBankSlot->dir != 0) {
        val = pBankSlot->alpha + ((f32)(pBankSlot->dir * pBankSlot->rate) * rateScale * 30.0f);
        pBankSlot->alpha = val;
        if (!(val < 0.0f)) {
            if (val > 255.0f) {
                goto clamp;
            }
        } else {
        clamp:
            pBankSlot->dir = 0;
            if (val < 0.0f) {
                pBankSlot->alpha = 0.0f;
            }
            if (pBankSlot->alpha > 255.0f) {
                pBankSlot->alpha = 255.0f;
            }
        }
    }

    idx = pBankSlot->ctx_idx;
    slot = pBankSlot->slot_idx;
    a = (u32)(alphaScale * (255.0f - pBankSlot->alpha));
    ctx = F5_PTR(CaptionCtx, g_caption_ctx_table[idx]);
    if (ctx->slot_mask & (1 << slot)) {
        rec = &F5_PTR(CaptionRec, ctx->recs)[slot];
        rec->a = a;
        hdr = F5_PTR(void, ctx->layer_hdr);
        if (hdr != NULL) {
            u8 st = 0;
            if (a != 0) {
                st = rec->count != 0;
            }
            layer_record_dispatch(hdr, (s32)rec, st);
        }
    }

    {
        u8 idx2;
        s32 slot2;
        u8 scale;
        CaptionCtx *ctx2;
        CaptionRec *rec2;
        void *hdr2;

        slot2 = pBankSlot->slot_idx + 1;
        idx2 = pBankSlot->ctx_idx;
        scale = (u32)(alphaScale * pBankSlot->alpha);
        ctx2 = F5_PTR(CaptionCtx, g_caption_ctx_table[idx2]);
        if (ctx2->slot_mask & (1 << slot2)) {
            rec2 = &F5_PTR(CaptionRec, ctx2->recs)[slot2];
            rec2->a = scale;
            hdr2 = F5_PTR(void, ctx2->layer_hdr);
            if (hdr2 != NULL) {
                layer_record_dispatch(hdr2, (s32)rec2, (scale != 0) ? (rec2->count != 0) : 0);
            }
        }
    }
}

/* --- member 5: caption_ctx_table_reset --- */


void caption_ctx_table_reset(void)

{
  int rec_ptr;
  int *walk_ptr_2;
  u32 loop_ctr;
  
  loop_ctr = 0;
  walk_ptr_2 = (int *)&g_caption_ctx_table[0];
  do {
    rec_ptr = *walk_ptr_2;
    walk_ptr_2 = walk_ptr_2 + 1;
    loop_ctr = loop_ctr + 1;
    F5_PTR(CaptionCtx, rec_ptr)->desc_bank_entry_ptr_byte = 0;
    F5_PTR(CaptionCtx, rec_ptr)->slot_mask = 0;
    F5_PTR(CaptionCtx, rec_ptr)->recs = 0;
    F5_PTR(CaptionCtx, rec_ptr)->pool_u.coords_pool = 0;
    F5_PTR(CaptionCtx, rec_ptr)->tile_pool = 0;
    F5_PTR(CaptionCtx, rec_ptr)->layer_hdr = 0;
  } while (loop_ctr < 6);
  g_caption_layout_flags = 1;
  g_caption_line_extent_total = 0x140;
  g_caption_max_width = 0x140;
  return;
}
/* --- member 6: mint_handle_table_entries --- */
/* @rodata_f32 0x3f800000=kRodata_mint_handle_table_entries_one_f32 */


void mint_handle_table_entries(s32 field18Word, u16 captionCtxIdx, u16 entryCountU16, u16 slotCountU16)
{
  s32 pairBytesWord;
  CaptionCtxInit *captionCtxAlias;
  CaptionCtxInit *ctx = F5_PTR(CaptionCtxInit, g_caption_ctx_table[captionCtxIdx]);
  u32 i;
  s32 rec_bytes;
  s32 pair_bytes;
  ctx->font_desc_ptr_u32 = (u32)(font_loader(F5_PTR(void, ctx->font_path_ptr_u32), ctx->font_kind_u8, 0));
  font_desc_constructor(F5_PTR(void, ctx->font_desc_ptr_u32), ctx->desc_arg_a_s8, ctx->desc_arg_b_s8);
  if (captionCtxIdx == 4)
  {
    glyph_advance_deltas_apply(F5_PTR(void, ctx->font_desc_ptr_u32), (s32) (&glyph_advance_deltas));
  }
  rec_bytes = entryCountU16 * 0x3C;
  ctx->caption_recs_ptr_u32 = (u32)(heap_alloc(rec_bytes, 0));
  pair_bytes = entryCountU16 * 4;
  ctx->pair_table_ptr_u32 = (u32)(heap_alloc(pair_bytes, 0));
  captionCtxAlias = ctx;
  pairBytesWord = pair_bytes;
  mem_zero_dcache(F5_PTR(CaptionRec, ctx->caption_recs_ptr_u32), rec_bytes);
  for (i = 0; i < entryCountU16; i++)
  {
    (F5_PTR_LOAD(&ctx->caption_recs_ptr_u32, CaptionRec))[i].count = 0;
    (F5_PTR_LOAD(&ctx->caption_recs_ptr_u32, CaptionRec))[i].h = 1;
    (F5_PTR_LOAD(&ctx->caption_recs_ptr_u32, CaptionRec))[i].sy = 1.0f;
    (F5_PTR_LOAD(&ctx->caption_recs_ptr_u32, CaptionRec))[i].sx = 1.0f;
    (F5_PTR_LOAD(&ctx->caption_recs_ptr_u32, CaptionRec))[i].flags = 0x13;
  }

  ctx->entry_count_u8 = (u8) entryCountU16;
  ctx->reserved_word_u32 = 0;
  ctx->ctx_word_s32 = field18Word;
  ctx->slot_count_u16 = slotCountU16;
  ctx->slot_pair_table_ptr_u32 = (u32)(heap_alloc(slotCountU16 * pairBytesWord, 0));
  captionCtxAlias->handle_table_buf = (u32)(heap_alloc((slotCountU16 * 2) * entryCountU16, 0));
}
/* --- member 7: caption_bank_enqueue_layers --- */

void caption_bank_enqueue_layers(u16 descBankIndex, u8 dlHandoffArgWord) {
    CaptionCtx *ctx;
    u32 entryIdx;

    ctx = F5_PTR(CaptionCtx, g_caption_ctx_table[descBankIndex]);
    if (ctx->layer_hdr != 0) {
        for (entryIdx = 0; entryIdx < ctx->desc_bank_entry_ptr_byte; entryIdx++) {
            record_dl_handoff(ctx->layer_hdr, &F5_PTR(CaptionRec, ctx->recs)[entryIdx], dlHandoffArgWord);
        }
    }
}
/* --- member 8: dispatch_caption_records --- */


CaptionRec *dispatch_caption_records(u16 captionCtxIdx, s32 emitTextPtrWord, u16 recIdxWord, f32 captionXFloat, f32 captionYFloat) {
    CaptionCtx *ctx = F5_PTR(CaptionCtx, g_caption_ctx_table[captionCtxIdx]);
    CaptionRec *rec = &(F5_PTR_LOAD(&(ctx->recs), CaptionRec))[recIdxWord];

    ctx->slot_mask |= 1 << recIdxWord;
    F5_PTR_STORE(&rec->coords, void, (F5_PTR_LOAD(&ctx->pool_u.coords_pool, u8)) + (ctx->slot_cap * recIdxWord) * 4);
    F5_PTR_STORE(&rec->tiles, void, (F5_PTR_LOAD(&ctx->tile_pool, u8)) + (ctx->slot_cap * recIdxWord) * 2);
    emit_caption_text(captionCtxIdx, rec, ctx->slot_cap, F5_PTR(void, emitTextPtrWord), captionXFloat, captionYFloat);
    if (ctx->layer_hdr != 0) {
        layer_record_dispatch(F5_PTR(void, ctx->layer_hdr), &(F5_PTR_LOAD(&(ctx->recs), CaptionRec))[recIdxWord], rec->count != 0);
    }
    rec->flags |= 1;
    (F5_PTR_LOAD(&(ctx->anchors), CaptionPair))[recIdxWord].x = (s16)captionXFloat;
    (F5_PTR_LOAD(&(ctx->anchors), CaptionPair))[recIdxWord].y = (s16)captionYFloat;
    return &(F5_PTR_LOAD(&(ctx->recs), CaptionRec))[recIdxWord];
}

/* --- member 9: caption_metrics_configure --- */

void caption_metrics_configure(u8 layout_flags, s16 line_extent_total, s16 caption_max_width) {
    g_caption_layout_flags = layout_flags;
    g_caption_line_extent_total = line_extent_total;
    g_caption_max_width = caption_max_width;
}

/* --- member 10: store_measure_fnptr_from_arg --- */

void store_measure_fnptr_from_arg(s32 measure_fnptr_value) {
    g_caption_measure_fn = measure_fnptr_value;
}

/* --- member 11: read_desc_caption_records --- */

void read_desc_caption_records(s32 captionCtxIdx, s32 captionSlotIdx, s32 captionAlphaByte) {
    CaptionCtx *ctx;
    s32 captionLayerRecWord;
    s32 captionSlotIdxWord;
    s32 isVisible;
    s32 slotBit;
    u8 captionAlphaByteVal;
    CaptionRec *rec;

    ctx = F5_PTR(CaptionCtx, ((u32 *)&g_caption_ctx_table[0])[captionCtxIdx & 0xFFFF]);
    captionSlotIdxWord = captionSlotIdx & 0xFFFF;
    captionAlphaByteVal = captionAlphaByte & 0xFF;
    slotBit = 1 << captionSlotIdxWord;
    if (ctx->slot_mask & slotBit) {
        rec = &F5_PTR(CaptionRec, ctx->recs)[captionSlotIdxWord];
        rec->a = captionAlphaByteVal;
        captionLayerRecWord = ctx->layer_hdr;
        if (captionLayerRecWord != 0) {
            isVisible = 0;
            if (captionAlphaByteVal != 0) {
                isVisible = rec->count != 0;
            }
            layer_record_dispatch((u32)captionLayerRecWord, rec, isVisible);
        }
    }
}

/* --- member 12: rgb_triple_subentry_stage --- */

void rgb_triple_subentry_stage(u16 captionCtxIndexWord, u16 captionEntryIndexWord, u8 rgbSubIndexByte, u8 *rgbSrc)
{
  CaptionCtx *ctx = F5_PTR(CaptionCtx, g_caption_ctx_table[captionCtxIndexWord & 0xFFFF]);
  CaptionRec *entry = &F5_PTR(CaptionRec, ctx->recs)[captionEntryIndexWord & 0xFFFF];
  CaptionRec *subEntry = (CaptionRec *)(((rgbSubIndexByte & 0xFF) * (u32)sizeof(F5ColorRGBA)) + (u32)entry);
  F5ColorRGBA *dstColor;

  subEntry->r = rgbSrc[0];
  dstColor = (F5ColorRGBA *)&subEntry->r;
  dstColor->g = rgbSrc[1];
  dstColor->b = rgbSrc[2];
  dstColor->a = 0xFF;
  entry->flags = (entry->flags & ~2) | 0x40;
}

/* --- member 13: caption_bank_set_shadow_style --- */


void caption_bank_set_shadow_style(u16 captionCtxIndexWord, s8 entryByte38Value, s8 entryByte39Value, F5ColorRGBA *colorQuadPtr, u8 entryByte3aValue) {
    s32 i;
    CaptionCtx *ctx = F5_PTR(CaptionCtx, g_caption_ctx_table[captionCtxIndexWord]);
    for (i = 0; i < ctx->desc_bank_entry_ptr_byte; i++) {
        CaptionRec *entry = &F5_PTR(CaptionRec, ctx->recs)[i];
        entry->shadow_dx = entryByte38Value;
        entry->shadow_dy = entryByte39Value;
        entry->flags |= 0x280;
        entry->shadow_col = *colorQuadPtr;
        entry->alpha = entryByte3aValue;
    }
}
/* --- member 14: caption_glyph_width_advance_scaled --- */

s16 caption_glyph_width_advance_scaled(s32 captionCtxIndexWord, s32 captionEntryIndexWord) {
    CaptionCtx *ctx = F5_PTR(CaptionCtx, ((u32 *)&g_caption_ctx_table[0])[captionCtxIndexWord & 0xFFFF]);
    CaptionRec *entry = &F5_PTR(CaptionRec, ctx->recs)[captionEntryIndexWord & 0xFFFF];
    CaptionPair *coords = F5_PTR(CaptionPair, entry->coords);

    return (s16)(s32)((f32)(s16)(ctx->line_h + (coords[entry->count - 1].y - coords[0].y)) * entry->sy);
}

/* --- member 15: width_fold_helper_caller --- */
/* @rodata_f32 0x3f800000=kRodata_width_fold_helper_caller_one_f32 0x3f000000=kRodata_width_fold_helper_caller_half_f32 0x38000000=kRodata_width_fold_helper_caller_3p05176eneg_05_f32 */


 /* size 0x98 */


 /* size 0x9C */

 /* size 0x4C */


void width_fold_helper_caller(ParticleSys *sys, u8 tick_flag) {
    UiParticleSlot *tails[16];
    ParticleEmitter *e;
    s32 i;

    for (i = 0; i < 12; i++) {
        ParticleEmitter *em = &sys->emitters[i];
        if (em->active == 1) {
            if (em->stopped == 0) {
                em->timer_a -= frame_dt;
                if (em->timer_a < 0.0f) {
                    em->stopped = 1;
                } else {
                    ParticleDesc *desc = &sys->descs[em->desc_idx];
                    em->timer_b -= frame_dt;
                    if (em->timer_b < 0.0f) {
                        f32 rate = 1.0f - em->timer_a / em->duration;
                        rate = (desc->emit_rate_max - desc->emit_rate_min) * rate + desc->emit_rate_min;
                        while (em->timer_b < 0.0f) {
                            particle_phase_init(sys, desc, em);
                            em->timer_b += rate + desc->timer_jitter * 0.5f;
                        }
                        em->timer_b = rate + (f32)rand_next() * (1.0f / F5_FX15_SCALE_F) * desc->timer_jitter;
                    }
                }
            }
        }
    }

    for (i = 0; i < 300; i++) {
        UiParticleSlot *slot = &sys->slots[i];
        e = F5_PTR(ParticleEmitter, slot->emitter);
        if (e != NULL) {
            particle_slot_lifetime_interpolate_tick(sys, &sys->descs[e->desc_idx], e, slot, tick_flag);
        }
    }

    for (i = 0; i < 12; i++) {
        ParticleEmitter *em = &sys->emitters[i];
        em->particle_list_head = NULL;
        tails[i] = NULL;
    }

    for (i = 0; i < 300; i++) {
        UiParticleSlot *slot = &sys->slots[i];
        e = F5_PTR(ParticleEmitter, slot->emitter);
        if (e != NULL) {
            s32 idx = e - sys->emitters;
            if (tails[idx] == NULL) {
                tails[idx] = slot;
                e->particle_list_head = (u32)slot;
            } else {
                F5_PTR_STORE(&tails[idx]->next, UiParticleSlot, slot);
                tails[idx] = slot;
            }
            F5_PTR_STORE(&slot->next, UiParticleSlot, NULL);
        }
    }

    for (i = 0; i < 12; i++) {
        ParticleEmitter *em = &sys->emitters[i];
        if (em->active != 0 && tails[i] == NULL && em->stopped != 0) {
            em->active = 0;
            em->sound_handle = -1;
            if (F5_PTR(s32, em->cb_ptr) != NULL) {
                *F5_PTR(s32, em->cb_ptr) = 0;
            }
        }
    }
}
/* --- member 16: particle_phase_init --- */
/* @rodata_f32 0x38000000=kRodata_particle_phase_init_3p05176eneg_05_f32 0x3f800000=kParticlePhaseInit_UnityScale 0x38800000=kRodata_particle_phase_init_6p10352eneg_05_f32 */


void particle_phase_init(UiParticlePhaseSys *pParticleSys, UiParticlePhaseDesc *pParticleDesc, s32 initModeWord) {
    s32 i;
    ParticleSlot *slot = 0;
    s32 idx;

    for (i = 0; i < pParticleSys->count; i++) {
        slot = &pParticleSys->slots[i];
        if (((s32)slot->emitter) == 0) {
            break;
        }
    }
    if (i == 300) {
        return;
    }

    slot->emitter = initModeWord;
    slot->slot_flt = 0.0f;
    slot->particle_desc = pParticleDesc->lifetime_base + (f32)rand_next() * 3.0517578e-05f * pParticleDesc->lifetime_range;

    idx = pParticleDesc->tex_idx_base;
    if (pParticleDesc->desc_flags & 2) {
        idx += rand_next() % (s32)pParticleDesc->idx_modulus;
    }
    slot->slot_word = idx;
    slot->anim_timer = 0;
    slot->flags_u16 = 0x200;
    slot->flags_u16 |= ((u16)(pParticleDesc->desc_flags & 0x80) ? 0x300 : 0);
    slot->flags_u16 |= (pParticleDesc->desc_flags & 0x10) ? 1 : 0;
    if (!(pParticleDesc->desc_flags & 0x20)) {
        slot->scale_y = 1.0f;
        slot->flags_u.scale_x = 1.0f;
    }
    slot->pos_x256 = (s16)(pParticleDesc->base_pos_x + (f32)(rand_next() - 0x4000) * 6.1035156e-05f * pParticleDesc->rand_range_x);
    slot->pos_y256 = (s16)(pParticleDesc->base_pos_y + (f32)(rand_next() - 0x4000) * 6.1035156e-05f * pParticleDesc->rand_range_y);
    (*(s16 *)&slot->pos_z256) = (s16)(pParticleDesc->base_pos_z + (f32)(rand_next() - 0x4000) * 6.1035156e-05f * pParticleDesc->rand_range_z);
    slot->vel_x = pParticleDesc->vel_base_x + (f32)(rand_next() - 0x4000) * 6.1035156e-05f * pParticleDesc->vel_range_x;
    slot->vel_y = pParticleDesc->vel_base_y + (f32)(rand_next() - 0x4000) * 6.1035156e-05f * pParticleDesc->vel_range_y;
    slot->particle_desc_f3_c = pParticleDesc->vel_base_z + (f32)(rand_next() - 0x4000) * 6.1035156e-05f * pParticleDesc->vel_range_z;
    slot->vel_dt_scale = pParticleDesc->vel_scale_base + (f32)rand_next() * 3.0517578e-05f * pParticleDesc->vel_scale_range;
    slot->p_particle_desc_flt = (f32)rand_next() * 3.0517578e-05f * pParticleDesc->spin_rand_range;
}
/* --- member 17: particle_slot_lifetime_interpolate_tick --- */
/* @rodata_f32 0x4f000000=kRodata_particle_slot_lifetime_interpolate_tick_two31_f32_b,kParticleLifetimeTick_UintToFloatBiasA,kRodata_particle_slot_lifetime_interpolate_tick_two31_f32,kParticleLifetimeTick_UintToFloatBiasB,kRodata_particle_slot_lifetime_interpolate_tick_two31_f32_c,kRodata_particle_slot_lifetime_interpolate_tick_two31_f32_e,kRodata_particle_slot_lifetime_interpolate_tick_two31_f32_f,kRodata_particle_slot_lifetime_interpolate_tick_two31_f32_d 0x3f800000=kRodata_particle_slot_lifetime_interpolate_tick_one_f32_b,kRodata_particle_slot_lifetime_interpolate_tick_one_f32,kRodata_particle_slot_lifetime_interpolate_tick_one_f32_c,kRodata_particle_slot_lifetime_interpolate_tick_one_f32_d,kRodata_particle_slot_lifetime_interpolate_tick_one_f32_e,kRodata_particle_slot_lifetime_interpolate_tick_one_f32_f 0x3b800000=kRodata_particle_slot_lifetime_interpolate_tick_0p00390625_f32 0x38000000=kRodata_particle_slot_lifetime_interpolate_tick_3p05176eneg_05_f32 0x43800000=kRodata_particle_slot_lifetime_interpolate_tick_256_f32 */


void particle_slot_lifetime_interpolate_tick(s32 unusedArg0Word, ParticleInterpDesc *pParticleSrc, s32 unusedArg2Word, ParticleInterpSlot *pParticleSlot, u8 interpScaleWord) {
    F5Vec3fPadded vecBuf0;
    F5Vec3fPadded vecBuf1;
    f32 t;

    pParticleSlot->age_t += frame_dt;
    if (pParticleSlot->lifetime_t < pParticleSlot->age_t) {
        pParticleSlot->expired_flag = 0;
        return;
    }

    t = pParticleSlot->age_t / pParticleSlot->lifetime_t;

    if (pParticleSrc->desc_flags & 1) {
        f32 v = (f32)(u16)(u32)(t * pParticleSrc->span_total);
        u16 off;
        u16 base;
        if (pParticleSrc->span_total <= v) {
            off = (u32)(pParticleSrc->span_total - 1.0f);
        } else {
            off = (u32)v;
        }
        base = pParticleSrc->vec_idx_base;
        pParticleSlot->vec_idx_base = base + off;
    }

    if (pParticleSrc->desc_flags & 4) {
        f32 denom = (f32)(pParticleSrc->entry_count - 1);
        if (1.0f <= denom) {
            s32 idx = (s32)(t * denom);
            f32 frac;
            f32 inv;
            u8 *base;
            u8 *p0;
            u8 *p1;
            if (idx >= pParticleSrc->entry_count - 1) {
                idx = pParticleSrc->entry_count - 2;
            }
            frac = (t - (f32)idx * (1.0f / denom)) * denom;
            inv = 1.0f - frac;
            base = F5_PTR(u8, pParticleSrc->color_table_ptr);
            p0 = &base[idx * 4];
            p1 = &base[idx * 4 + 4];
            pParticleSlot->color_r = (s32)(((f32)p0[0] * inv + (f32)p1[0] * frac) * (f32)interpScaleWord) >> 8;
            pParticleSlot->color_g = (s32)(((f32)p0[1] * inv + (f32)p1[1] * frac) * (f32)interpScaleWord) >> 8;
            pParticleSlot->color_b = (s32)(((f32)p0[2] * inv + (f32)p1[2] * frac) * (f32)interpScaleWord) >> 8;
            pParticleSlot->color_a = (u32)((f32)p0[3] * inv + (f32)p1[3] * frac);
        } else {
            pParticleSlot->color_r = (F5_PTR(u8, pParticleSrc->color_table_ptr)[0] * interpScaleWord) >> 8;
            pParticleSlot->color_g = (F5_PTR(u8, pParticleSrc->color_table_ptr)[1] * interpScaleWord) >> 8;
            pParticleSlot->color_b = (F5_PTR(u8, pParticleSrc->color_table_ptr)[2] * interpScaleWord) >> 8;
            pParticleSlot->color_a = F5_PTR(u8, pParticleSrc->color_table_ptr)[3];
        }
    } else {
        pParticleSlot->color_r = interpScaleWord;
        pParticleSlot->color_g = interpScaleWord;
        pParticleSlot->color_b = interpScaleWord;
        pParticleSlot->color_a = 0xFF;
    }

    if (pParticleSrc->desc_flags & 8) {
        pParticleSlot->color_a = (u32)((f32)pParticleSlot->color_a * (1.0f - t));
    }

    if (pParticleSrc->desc_flags & 0x40) {
        pParticleSlot->color_r = (u32)((f32)pParticleSlot->color_r * (1.0f - t));
        pParticleSlot->color_g = (u32)((f32)pParticleSlot->color_g * (1.0f - t));
        pParticleSlot->color_b = (u32)((f32)pParticleSlot->color_b * (1.0f - t));
    }

    if (pParticleSrc->desc_flags & 0x10) {
        pParticleSlot->spin_angle = (pParticleSrc->range_hi - pParticleSrc->range_lo) * t + pParticleSrc->range_lo + pParticleSlot->spin_base;
    }

    if (pParticleSrc->desc_flags & 0x20) {
        f32 scale = (pParticleSrc->scale_hi - pParticleSrc->scale_lo) * t + pParticleSrc->scale_lo;
        pParticleSlot->scale_y = scale;
        pParticleSlot->scale_x = scale;
        if (F5_PTR(F5Vec3f, pParticleSrc->vec_table_ptr) != 0) {
            s32 idx = pParticleSlot->vec_idx_base - pParticleSrc->vec_idx_base;
            pParticleSlot->scale_x = scale * F5_PTR(F5Vec3f, pParticleSrc->vec_table_ptr)[idx].x;
            pParticleSlot->scale_y = scale * F5_PTR(F5Vec3f, pParticleSrc->vec_table_ptr)[idx].y;
        }
    }

    if (pParticleSrc->desc_flags & 0x100) {
        f32 dt_s = pParticleSlot->vel_dt_scale * frame_dt;
        vecBuf1.x = pParticleSlot->vel_x * dt_s;
        vecBuf1.y = pParticleSlot->vel_y * dt_s;
        vecBuf1.z = pParticleSlot->vel_z * dt_s;

        vecBuf0.x = (f32)pParticleSlot->pos_x256 * F5_INV_FX8_F + vecBuf1.x;
        vecBuf0.y = (f32)pParticleSlot->pos_y256 * F5_INV_FX8_F + vecBuf1.y;
        vecBuf0.z = (f32)pParticleSlot->pos_z256 * F5_INV_FX8_F + vecBuf1.z;

        if ((pParticleSrc->desc_flags & 0x200) && (pParticleSrc->pos_y_floor < vecBuf0.y)) {
            vecBuf0.y = pParticleSrc->pos_y_floor;
            pParticleSlot->vel_y = -pParticleSlot->vel_y * pParticleSrc->bounce_factor + ((f32)rand_next() * 3.0517578125e-05f) * pParticleSrc->kick_scale;
        }

        pParticleSlot->pos_x256 = (s32)(vecBuf0.x * 256.0f);
        pParticleSlot->pos_y256 = (s32)(vecBuf0.y * 256.0f);
        pParticleSlot->pos_z256 = (s32)(vecBuf0.z * 256.0f);

        vecBuf1.x = pParticleSrc->src_vel_x * frame_dt;
        vecBuf1.y = pParticleSrc->src_vel_y * frame_dt;
        vecBuf1.z = pParticleSrc->src_vel_z * frame_dt;

        pParticleSlot->vel_x += vecBuf1.x;
        pParticleSlot->vel_y += vecBuf1.y;
        pParticleSlot->vel_z += vecBuf1.z;
    }
}

/* --- member 18: particle_table_zero_init --- */


void *particle_table_zero_init(s32 init_arg)
{
  u8 *blk_base;
  s32 loop_ctr;
  ParticleSlotInitRec *slots;
  ParticleEmitterInitRec *objs;
  blk_base = (u8 *) heap_alloc(0x652c, 0);
  mem_zero_dcache(blk_base, 0x652c);
  ((UiParticlePhaseSys *)blk_base)->count = init_arg;
  slots = (ParticleSlotInitRec *) (blk_base + 0xc18);
  for (loop_ctr = 0; loop_ctr < 300; loop_ctr++)
  {
    slots[loop_ctr].flags = 0x201;
    slots[loop_ctr].color_r = 0xff;
    slots[loop_ctr].color_g = 0xff;
    slots[loop_ctr].color_b = 0xff;
    slots[loop_ctr].color_a = 0xff;
  }
  objs = (ParticleEmitterInitRec *) (blk_base + 0x4c8);
  for (loop_ctr = 0; loop_ctr < 12; loop_ctr++)
  {
    objs[loop_ctr].serial_id = -1;
    objs[loop_ctr].self_link_ptr = &objs[loop_ctr].sub_node_ptr;
    objs[loop_ctr].sub_node_ptr = objs[loop_ctr].hob_node_buf;
    matrix_identity_init(objs[loop_ctr].identity_mtx_ptr);
  }
  ((ParticleSys *)blk_base)->sys_size_bytes = 0x1fc74;
  return blk_base;
}

/* --- member 19: part_entry_append_load_textures --- */


s32 part_entry_append_load_textures(ParticleTexTableCtx *partCtx, ParticleTexEntry *srcPartEntry) {
    char stk_buf[64];
    s32 idx;
    s32 i;
    ParticleTexEntry *entry;

    idx = partCtx->count;
    partCtx->count = idx + 1;
    partCtx->entries[idx] = *srcPartEntry;
    entry = &partCtx->entries[idx];
    for (i = 0; (f32)i < entry->entry_count_f; i++) {
        s16 ret;
        if (i == 0) {
            sprintf(stk_buf, g_part_tex_single_name_fmt, entry->entry_name_id);
        } else {
            sprintf(stk_buf, g_part_tex_indexed_name_fmt, entry->entry_name_id, i);
        }
        ret = tex_desc_load_register(stk_buf, 0, entry->use_flag_c != 0 ? F5_TEX_FLAG_XLU_INTENSITY : 0);
        if (i == 0) {
            entry->tex_id_first = ret;
        }
    }
    return idx;
}

/* --- member 20: twelve_slot_table_slot_alloc --- */


s32 twelve_slot_table_slot_alloc(FxTableCtx *tableCtxPtr, s32 subIdxArg, f32 slotFloatArg, F5_PTR_CELL(void) *outAllocPtrPtr) {
    s32 slotIdx;
    u8 *inUsePtr;
    RenderNode *subBlock;
    FxTableSlot *allocSlotPtr;
    ModeGfxCfg *sub;
    s32 prevSerialVal;
    s32 nextSerialVal;
    s32 val;

    slotIdx = 0;
    if (tableCtxPtr->slots[0].in_use_flag != 0) {
        inUsePtr = (u8 *)&tableCtxPtr->slots[0].in_use_flag;
        do {
            slotIdx += 1;
            inUsePtr += 0x9C;
            if (slotIdx >= 0xC) {
                break;
            }
        } while (*inUsePtr != 0);
    }
    if (slotIdx == 0xC) {
        return -1;
    }
    allocSlotPtr = &tableCtxPtr->slots[slotIdx];
    allocSlotPtr->sub_idx = subIdxArg;
    allocSlotPtr->in_use_flag = 1;
    allocSlotPtr->clear_flag_1 = 0;
    allocSlotPtr->float_arg_8 = slotFloatArg;
    allocSlotPtr->float_arg_4 = slotFloatArg;
    allocSlotPtr->serial_no = tableCtxPtr->next_serial_no;
    allocSlotPtr->zero_word_c = 0;
    allocSlotPtr->out_ptr_slot = (u32)(outAllocPtrPtr);
    if (outAllocPtrPtr != NULL) {
        F5_PTR_STORE(outAllocPtrPtr, void, allocSlotPtr->mtx_buf);
    }
    subBlock = (RenderNode *)allocSlotPtr->sub_block_ptr;
    sub = &tableCtxPtr->subs[subIdxArg];
    mem_zero_dcache(subBlock, sizeof(RenderNode));
    node_pending_pair_clear(subBlock);
    val = sub->snd_freq;
    subBlock->owner = 0;
    subBlock->dl_cmd = val | 0x40000000;
    prevSerialVal = tableCtxPtr->next_serial_no;
    nextSerialVal = prevSerialVal + 1;
    tableCtxPtr->next_serial_no = nextSerialVal;
    if (nextSerialVal == -1) {
        tableCtxPtr->next_serial_no = prevSerialVal + 2;
    }
    return allocSlotPtr->serial_no;
}
/* --- member 21: twelve_slot_table_find_by_id --- */

u32 twelve_slot_table_find_by_id(int table_base,int target_id)

{
  int slot_addr;
  int *id_cell;
  int walk_pos;
  
  walk_pos = 0;
  if (target_id != -1) {
    slot_addr = table_base + 0x4d8;
    id_cell = F5_PTR(int, table_base + 0x560);
    do {
      if (*id_cell == target_id) {
        return slot_addr;
      }
      slot_addr = slot_addr + 0x9c;
      walk_pos = walk_pos + 1;
      id_cell = id_cell + 0x27;
    } while (walk_pos < 0xc);
  }
  return 0;
}
