/* MATCHING TIER-1 GROUP TU (53 fns): paged_res_ctx_construct + tex_atlas_level_textures_load + tex_atlas_refcount_update + atlas_tex_slot_acquire_load + atlas_tex_slot_release + free_extent_insert_coalesce + atlas_tex_reload_pending_mask_slots + atlas_tmem_run_alloc_compact_and_dl_reemit + anim_frame_pump + instrec_timed_bits_advance_and_reemit_dl + tex_atlas_reset_init + tex_atlas_reload_pump + anim_task_register + tex_atlas_ctx_teardown + atlas_free_timer_tick + tex_inst_rec_ptr_by_entry_get + wp_entry_tex_frame_count_get + anim_task_pause_frame_set + tex_atlas_tail_addr_calc + atlas_run_record_slot_insert + free_extent_first_fit_alloc + texture_res_load_upload + paged_tex_record_load + archive_row_toff_fetch + hud_ctx_create + hud_frame_update + hud_value_text_render + pickup_item_spin_render + hud_expired_slots_clear_bind + hud_icon_texture_bind + hud_texdesc_scale_init + hud_health_endurance_update + hud_endurance_bar_nodes_render + hud_health_bar_nodes_render + hud_bar_palette_build + pickup_count_text_render + intro_card_timed_fade + hud_action_mode_set + hud_pickup_anim_start + hud_treasure_count_anim_start + hud_icons_dim_flag_set_bind + hud_quick_slot_assign + hud_slot_item_set + hud_slot_item_get + hud_primary_slot_is_item_flag_get + hud_quick_slot_find_item + hud_slot_dim_flag_set + hud_quick_slot_first_dimmed_get + hud_slot_value_store_bind + hud_quick_slot_dim_by_item + hud_quick_slot_undim_by_item + hud_bars_vertical_layout_set + stage_caption_overlay_setup
   union 0x41017800..0x4101d1ec (23020 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "types.h"
#include "sith_types.h"

typedef enum PickupPopupState {
    PICKUP_POPUP_ICON_FADE_IN    = 0,
    PICKUP_POPUP_TEXT_FLOAT_FADE = 1
} PickupPopupState;

/* --- member 0 (head): paged_res_ctx_construct --- */


extern void * heap_alloc(u32, u16);
extern s32 drive_ring_post_open(s32, s32, void *, u32);
extern s32 engine_mutex_create(void);
extern void instance_notify_ctx_ptr_store();
extern void mem_zero_dcache();
extern void mem_fill_byte_fast();
extern s32 sprintf(char *, const char *, ...);
extern void tex_atlas_level_textures_load(Rs3dLoPagedResConsumerArg *pConsumerCtx, Rs3dLoPagedCtx *pPagedCtx, u8 archiveIdxByte);
extern void tex_atlas_refcount_update();
extern s32 texture_res_load_upload(s32 texDestHandleArg, s32 resNamePtrArg, u8 uploadFlagArg);
extern s32 drive_ring_active_slot;
extern u8 g_sith_mempakExpansionEnabled;
extern u32 mode_desc_tbl_pp;
extern u32 level_geo_block_pp;
extern s32 g_hud_tex_atlas_notify_ctx[2];
extern s32 g_level_text_res_name;
extern s32 g_level_toff_res_name;
extern s32 g_backdrop_aqua_path_fmt;

extern void * res_load_by_name();
extern u32 archive_row_toff_fetch();
extern void rom_block_read_wait(s32 handle, s32 off, s32 size, void *dst);
extern s32 tex_desc_relay(Rs3dLoTexHdr *hdr, TexDesc *desc);
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern const char g_level_trlc_path_fmt[];
extern s32 atlas_tex_slot_acquire_load();
extern void atlas_tex_slot_release();
extern s32 free_extent_first_fit_alloc();
extern void paged_tex_record_load();
extern u32 dl_timg_texture_load_commands_emit(u32, void *, s32, u32, u8, void *, void *, s32, void *);
extern u32 palette_table;
extern void free_extent_insert_coalesce();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern void c_memcpy();
extern void atlas_run_record_slot_insert();
extern void instrec_timed_bits_advance_and_reemit_dl();
extern void sithAnimate_FinishAnim();
extern f32 frame_dt;
extern f32 time_accum_f;
extern f32 instrec_timed_bits_reemit_timer_seconds;
extern f32 math_sin(f32);
extern f32 __cosf(f32);
extern f32 float_fmod_wrap(f32, f32);
extern s32 dl_advance_cursor_by_count_refilling(s32, s32 *, u32);
extern u16 inst_rec_count;
extern u32 world_ptr;
extern void heap_free();
extern int drive_ring_post_close();
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u8 *texture_upload_mip_levels_swizzled();
extern u8 drive_ring_post_read();
extern void codec_backref_decompress(void *, void *);
extern u8 g_hud_tex_decomp_scratch_buf;
extern ModeGfxCfg canvas_display_mode_cfg_block;
extern s32 mode_cell_ptr;
extern s32 tex_desc_load_register();
extern s32 hud_quick_slot_assign(InGameHudCtx *obj, s32 idx, u32 key, u8 *found_ptr, u8 do_commit);
extern void hud_slot_item_set();
extern void hud_texdesc_scale_init();
extern void * font_loader(void *, u8, s32);
extern void font_desc_constructor(void *arg0, s8 arg1, u8 arg2);
extern u32 text_object_alloc_init(s32, u8, s32, s32);
extern void text_object_canvas_pos_set(void *, f32, f32);
extern void stage_caption_overlay_setup();
extern f32 progress_gate_f;
extern s32 g_hud_intro_card_shown_flag;
extern u8 sithCamera_bLetterboxActive;
extern void coldtbl_gradient_range_set(f32 arg0, f32 arg1);
extern void hud_value_text_render();
extern void hud_health_endurance_update();
extern void pickup_item_spin_render();
extern void pickup_count_text_render();
extern void intro_card_timed_fade();
extern u32 hud_slot_item_get();
extern s16 sithInventory_GetInventory();
extern void track_idx_stream_acquire_gate(u32 arg0, f32 arg1);
extern u32 scene_mode_progress_latch;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern f32 text_string_layout_build(void *, f32, f32, s32, void *, s32);
extern void dl_clear_pass_enable_set(u8);
extern void dl_append_rect_arg_b_set(u8);
extern void dl_append_rect_arg_a_set(u8);
extern void dl_ushort_table_ptr_set(void *);
extern void matrix_identity_init(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern s32 level_treasures_found_count(s32);
extern f32 math_ease_in_out_quad(f32);
extern void ndc_rect_to_pixels(void *, f32, f32, f32, f32);
extern s32 mgr_instance_release(void *, void *);
extern void dl_instance_set_alpha(void *, s32);
extern void hud_treasure_count_anim_start();
extern void rs3d_forward_then_zero_trio(void *, void *);
extern s32 sithSoundMixer_PlaySound(s32, s32, s32, f32, f32, f32, f32, f32, s32);
extern PanelItemDef panel_texmat_menu_rows_wp_entry20_entries[];
extern void hud_icon_texture_bind();
extern s32 texmat_link_consumer_c(char *name, u16 idx, void *arg2);
extern u8 hud_icon_texture_bind_table[];
extern u8 g_hud_item_icon_y_offsets[];
extern u8 hud_icon_texture_bind_table_first[];
extern u8 hud_icon_texture_bind_table_second[];
extern f32 float_ramp_f;
extern void hud_health_bar_nodes_render(InGameHudCtx *pHudCtx, InGameHudCtx *pNodeList, s32 healthLevelWord, f32 barScaleFloat, SithThing *pHealthState);
extern void hud_endurance_bar_nodes_render(InGameHudCtx *pHudObj, InGameHudCtx *pBarNodeList, s32 enduranceValWord, f32 alphaScaleFloat, s32 paletteModeWord);
extern void hud_bar_palette_build(s32 unusedHudCtxPtrArg, s32 texIdWord, u32 fillLevelWord, u8 useCustomColorByte, u8 *pRgbBytes);
extern u16 *texmat_link_consumer_b(u16);
extern s32 total_treasure_points_calc(void);
extern void matrix_scale_init(u8 *, f32, f32, f32);
extern void * dl_instance_create(void *, void *, u16);
extern s32 g_game_options_flags;
extern s16 canvas_height_px;
extern u32 str_table_get();
extern void glyph_advance_deltas_apply();
extern s32 glyph_advance_deltas;
extern s32 g_hud_stage_caption_font_name;

AtlasCtx *paged_res_ctx_construct(s32 consumerWordA, s32 consumerWordB, s32 sizeBytesWord) {
    u8 path_buf[64];
    AtlasCtx *ctx;
    s32 mtx;
    u32 pages;
    u32 i;
    pages = (u32)(sizeBytesWord + 0xFF) >> 8;
    ctx = (AtlasCtx *)heap_alloc((pages << 8) + 0x3120, 0);
    mem_zero_dcache(ctx, 0x3120);
    ctx->tex_base = (u32)ctx->tex_data;
    level_geo_block_pp = (u32)ctx;
    ctx->page_total = (s16)pages;
    ctx->page_free = (s16)pages;
    ctx->slot_free = 0x180;
    ctx->rom_handle = drive_ring_post_open(0, drive_ring_active_slot, &g_level_text_res_name, 0);
    ctx->idx_handle = drive_ring_post_open(0, drive_ring_active_slot, &g_level_toff_res_name, 0);
    mtx = engine_mutex_create();
    ctx->mutex = mtx;
    g_hud_tex_atlas_notify_ctx[0] = (s32)tex_atlas_refcount_update;
    g_hud_tex_atlas_notify_ctx[1] = mtx;
    instance_notify_ctx_ptr_store(g_hud_tex_atlas_notify_ctx);
    mem_fill_byte_fast(((u8 *)ctx->mat_slots), 0xFF, 0xC48);
    mem_fill_byte_fast(((u8 *)ctx->slot_to_mat), 0xFF, 0x300);
    mem_fill_byte_fast(((u8 *)ctx->cell_words), 0xFF, 0x300);
    tex_atlas_level_textures_load(F5_PTR(void, consumerWordA), ctx, consumerWordB & 0xFF);
    ctx->ext_cnt = 1;
    ctx->extents[0] = (pages - 1) << 0xC;
    if (!(*(u16 *)&((TrigraphCodePair *)mode_desc_tbl_pp)->packed_hi & 2) || (g_sith_mempakExpansionEnabled != 0)) {
        F5_PTR_STORE(&ctx->upload_buf, u8, (u8 *)heap_alloc(0x8000, 0));
        for (i = 0; i < 0x10U; i++) {
            sprintf(path_buf, &g_backdrop_aqua_path_fmt, i);
            texture_res_load_upload(&((u8 *)ctx->upload_buf)[i << 0xB], path_buf, F5_U16_LO8(&((TrigraphCodePair *)mode_desc_tbl_pp)->packed_hi) & 1);
        }
    }
    return ctx;
}

/* --- member 1: tex_atlas_level_textures_load --- */


void tex_atlas_level_textures_load(Rs3dLoPagedResConsumerArg *pConsumerCtx, Rs3dLoPagedCtx *pPagedCtx, u8 archiveIdxByte) {
    u8 anim_frame;
    char path[0x40];
    TexDesc desc;
    Rs3dLoTexHdr hdr;
    u32 i;
    s32 anim_rem;
    u16 anim_idx;
    Rs3dLoReadBuf *buf;

    sprintf(path, g_level_trlc_path_fmt, archiveIdxByte);
    pPagedCtx->id_list = (u32)res_load_by_name(path);
    pConsumerCtx->id_map = (u32)(u16 *)heap_alloc((F5_PTR_LOAD(&pConsumerCtx->hdr, Rs3dLoResHdr))->max_id * 2, 0);
    anim_idx = 0xFF;
    mem_fill_byte_fast(F5_PTR(u16, pConsumerCtx->id_map), 0xFF, (F5_PTR_LOAD(&pConsumerCtx->hdr, Rs3dLoResHdr))->max_id * 2);
    mem_zero_dcache(&hdr, 0x14);
    mem_zero_dcache(&desc, 0x38);

    anim_rem = 0;
    anim_frame = 0xFF;
    buf = &pPagedCtx->buf;
    for (i = 0; i < (F5_PTR_LOAD(&pConsumerCtx->hdr, Rs3dLoResHdr))->tex_count; i++) {
        u16 row_id = F5_PTR(u16, pPagedCtx->id_list)[i];
        u32 w0;
        u16 w1_hi;
        u32 specFlags;
        u16 width;
        u16 height;
        u32 fmt;
        u32 mips;
        s32 relay_id;
        u16 mat_id;
        InstRec *inst;

        rom_block_read_wait(pPagedCtx->rom_handle, archive_row_toff_fetch(pPagedCtx, row_id), 0x4C, buf);
        F5_PTR(u16, pConsumerCtx->id_map)[row_id] = i;
        F5_COPY_TEX_HDR8(&F5_PTR(Rs3dLoTexEntry, pConsumerCtx->entries)[i], buf);

        w1_hi = (u16)buf->tex_hdr_word1_u32;
        w0 = buf->tex_hdr_word0_u32;
        specFlags = (u32)(w1_hi & 0xE00) >> 9;
        width = 1 << ((w0 >> 18) & 7);
        height = 1 << ((w0 >> 21) & 7);
        fmt = (w0 >> 15) & 7;
        mips = (w0 >> 24) & 7;

        if (((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags & 2) {
            if (g_sith_mempakExpansionEnabled == 0) {
                specFlags &= -((u32)(specFlags - 1) >= 2U);
            }
        }

        desc.tile_h = height;
        desc.name_ptr = (u32)hdr.name;
        desc.tile_w = width;
        if (fmt == 0) {
            F5_PTR_STORE(&desc.palette, void, buf->data);
        } else {
            F5_PTR_STORE(&desc.palette, void, NULL);
        }

        desc.mips = mips;
        desc.flags = fmt | 0x22180;
        desc.flags |= (w0 & 0x40) ? 0x40000000 : 0;
        (*(u32 *)&desc.flags) |= (w0 & 0x200) ? 0x80000000 : 0;
        desc.flags |= (w0 & 0x2000) ? 0x02000000 : 0;
        desc.flags |= (w0 & 0x4000) ? 0x01000000 : 0;
        desc.flags |= (w1_hi & 0x20) ? 0x1000 : 0;
        desc.flags |= (w1_hi & 0x40) ? 0x800 : 0;
        desc.flags |= (w0 & 0x80) ? 0x08000000 : 0;
        desc.flags |= (mips >= 2) ? 0x100000 : 0;
        (*(u32 *)&desc.flags) |= (w1_hi & 0x10) ? 0xA0000000 : 0;
        if (fmt == 4) {
            desc.flags |= 0x8000;
        }
        desc.flags |= (specFlags != 0) ? 0x10000000 : 0;
        desc.flags |= (specFlags >= 3) ? 0x20 : 0;
        desc.flags |= (w0 & 0x1000) ? 0x4000 : 0;
        desc.flags |= (w1_hi & 0x80) ? 0x400 : 0;
        if (((w0 >> 6) & 1) & (fmt == 0)) {
            desc.color = *(F5ColorRGBA *)F5_PTR(void, desc.palette);
        }
        if (fmt == 4) {
            u16 c = buf->tex_hdr_word1_u32 >> 16;
            desc.color.r = (c >> 11) << 3;
            desc.color.g = (c >> 5) << 2;
            desc.color.b = F5_U32_B1(&buf->tex_hdr_word1_u32) << 3;
        }

        sprintf(hdr.name, "w%03ld", i);
        relay_id = tex_desc_relay(&hdr, &desc);
        F5_PTR(Rs3dLoTexEntry, pConsumerCtx->entries)[i].tex_id = relay_id;
        mat_id = ((Rs3dLoTexMatRow *)texmat_table)[relay_id].mat_id;

        if (w0 & 0xF8000000) {
            anim_rem = (w0 >> 27) + 1;
            anim_idx = pPagedCtx->anim_count++;
            pPagedCtx->anim_mat[anim_idx] = mat_id;
            pPagedCtx->anim_len[anim_idx] = anim_rem;
            pPagedCtx->anim_base[anim_idx] = pPagedCtx->anim_frame_total;
            anim_frame = 0;
            pPagedCtx->anim_frame_total += anim_rem;
        }

        inst = &((InstRec *)inst_rec_tbl)[mat_id];
        inst->row_id = row_id;
        inst->anim_idx = anim_idx;
        inst->anim_frame = anim_frame;
        inst->n_mips = (w1_hi & 0xF) + 1;
        inst->fx_mode = specFlags;
        inst->refcnt = 0;

        if (anim_rem != 0) {
            anim_rem--;
            if (anim_rem == 0) {
                anim_idx = 0xFF;
                anim_frame = 0xFF;
            } else {
                anim_frame++;
            }
        }

        if (specFlags != 0) {
            pPagedCtx->spec_mat[pPagedCtx->spec_count++] = mat_id;
        }

        if (w1_hi & 0x100) {
            s32 flags = ((s32)inst->flags);
            s32 off = ((flags & 7) == 0) ? ((flags < 0) ? 0x48 : 0x38) : 8;
            inst->inst_word = *(u16 *)&((u8 *)&pPagedCtx->buf.tex_hdr_word0_u32)[off + 2];
        } else {
            inst->inst_word = 0;
        }
    }
}
/* --- member 2: tex_atlas_refcount_update --- */


void tex_atlas_refcount_update(Rs3dLoAtlasTexConsumerArg *pTexDesc, s32 releaseFlagWord)
{
  s32 acquiredTexWord;
  AtlasCtx *ctx;
  InstRec *rec;
  u16 idx;
  u32 i;
  u8 s1;
  u32 cnt;
  u16 m;

  ctx = (AtlasCtx *)level_geo_block_pp;
  idx = pTexDesc->inst_idx;
  rec = &((InstRec *)inst_rec_tbl)[idx];
  if (releaseFlagWord == 0)
  {
    if (!(rec->fx_mode & 8))
    {
      if (!(ctx->occ_mask[idx >> 5] & (1 << (idx & 0x1F))))
      {
        s1 = rec->anim_idx;
        if ((s1 != 0xFF) && (rec->anim_frame == 0))
        {
          cnt = ctx->max_frames[s1];
        }
        else
        {
          cnt = 1;
        }
        for (i = 0; i < cnt; i++)
        {
          atlas_tex_slot_acquire_load(ctx, idx + i, &acquiredTexWord);
          if (s1 != 0xFF)
          {
            ctx->frame_tex[ctx->frame_tex_base[s1] + i] = F5_U32_LO16(&acquiredTexWord);
          }
        }

        if (rec->anim_idx != 0xFF)
        {
          ((InstRec *)inst_rec_tbl)[ctx->anim_inst[rec->anim_idx]].refcnt++;
        }
      }
      return;
    }
    if ((rec->anim_idx != 0xFF) && (pTexDesc->id_u16 == 1))
    {
      m = ctx->anim_inst[rec->anim_idx];
      ((InstRec *)inst_rec_tbl)[m].refcnt++;
    }
  }
  else if (releaseFlagWord == 1)
  {
    pTexDesc->release_tag = 0x357;
    s1 = rec->anim_idx;
    if ((s1 != 0xFF) && (rec->anim_frame == 0))
    {
      cnt = ctx->max_frames[s1];
    }
    else
    {
      cnt = 1;
    }
    if (s1 != 0xFF)
    {
      m = ctx->anim_inst[s1];
      ((InstRec *)inst_rec_tbl)[m].refcnt--;
      if (((InstRec *)inst_rec_tbl)[m].refcnt != 0)
      {
        return;
      }
    }
    for (i = 0; i < cnt; i++)
    {
      atlas_tex_slot_release(ctx, idx + i);
    }
  }
}
/* --- member 3: atlas_tex_slot_acquire_load --- */


s32 atlas_tex_slot_acquire_load(AtlasCtx *pAtlasCtx, u32 texSlotIdxWord, s32 *pOutSlotIdxWord) {
    u16 tmem;
    s32 tex_off;
    u32 dl_end;
    InstRec *rec;
    u32 slot;
    u32 mask;
    s32 ret;
    u32 dl;
    u8 n_mips;
    s32 tex_idx;

    rec = &((InstRec *)inst_rec_tbl)[texSlotIdxWord];
    if ((rec->fx_mode & 8) && rec->anim_idx != 0xFF) {
        return 1;
    }

    mask = 0;
    for (slot = 0; slot < 0x180; slot++) {
        u32 bit = slot & 0x1F;
        if (bit == 0) {
            mask = pAtlasCtx->free_mask[slot >> 5];
            if (mask == (u32)-1) {
                slot += 0x1F;
                continue;
            }
        }
        if (!(mask & (1 << bit))) {
            break;
        }
    }

    if (slot == 0x180) {
    fallback:
        if (!(pAtlasCtx->occ_mask[texSlotIdxWord >> 5] & (1 << (texSlotIdxWord & 0x1F)))) {
            pAtlasCtx->occ_mask[texSlotIdxWord >> 5] |= 1 << (texSlotIdxWord & 0x1F);
            pAtlasCtx->rel_cnt++;
        }
        tex_off = (s32)pAtlasCtx->ctx_backup;
        ret = 0;
        if (pOutSlotIdxWord != NULL) {
            *pOutSlotIdxWord = 0xFFFF;
        }
    } else {
        n_mips = rec->n_mips;
        tex_idx = free_extent_first_fit_alloc(pAtlasCtx, n_mips);
        if (tex_idx == 0xFFFF) {
            goto fallback;
        } else {
            void *dst;
            rec->fx_mode |= 8;
            pAtlasCtx->mat_slots[texSlotIdxWord] = slot;
            pAtlasCtx->slot_to_mat[slot] = texSlotIdxWord;
            pAtlasCtx->free_mask[slot >> 5] |= 1 << (slot & 0x1F);
            pAtlasCtx->slot_free--;
            ret = 1;
            if (pOutSlotIdxWord != NULL) {
                *pOutSlotIdxWord = slot;
            }
            dst = F5_PTR(void, pAtlasCtx->tex_base) + (tex_idx << 8);
            tex_off = (s32)dst;
            paged_tex_record_load(pAtlasCtx, rec, dst);
            pAtlasCtx->cell_words[slot] = tex_idx | ((n_mips - 1) << 12);
            pAtlasCtx->page_free -= n_mips;
            rec->tex_off = tex_off;
        }
    }

    dl = F5_PTR(void, rec->dl_ptr);
    if (dl != 0) {
        s32 pal_addr;
        u32 dl2;
        dl_end = dl + 0xF8;
        tmem = 0;
        if (rec->pal_id != 0xFFFF) {
            pal_addr = ((s32 *)palette_table)[rec->pal_id];
        } else {
            pal_addr = 0;
        }
        dl2 = dl_timg_texture_load_commands_emit(dl, rec, 0, 0, 1, &tmem, &tex_off, pal_addr, &dl_end);
        if (rec->flags & 0x0C000000) {
            dl_timg_texture_load_commands_emit(dl2, rec, rec->mip, 1, 0, &tmem, &tex_off, 0, &dl_end);
        }
    }
    return ret;
}

/* --- member 4: atlas_tex_slot_release --- */


void atlas_tex_slot_release(AtlasCtx *ctx, u32 chunk_idx) {
    u32 occ_off = (chunk_idx >> 5) * 4;
    u32 *occ_arr = ctx->occ_mask;
    u32 *occ_ptr = &occ_arr[chunk_idx >> 5];
    u32 bit = 1 << (chunk_idx & 0x1F);
    u32 occ = *occ_ptr;
    if (occ & bit) {
        s32 cnt = ctx->rel_cnt - 1;
        *occ_ptr = occ & ~bit;
        ctx->rel_cnt = cnt;
        if ((cnt << 16) < 0) {
            ctx->rel_cnt = 0;
        }
    } else {
        u32 slot_off = chunk_idx * 2;
        u16 *mat_slots = ctx->mat_slots;
        u16 *slot_ptr = &mat_slots[chunk_idx];
        u16 mat_slot = *slot_ptr;
        u32 cell_off = mat_slot * 2;
        u16 *cell_words = ctx->cell_words;
        u16 *entry_ptr = &cell_words[mat_slot];
        u16 entry_word = *entry_ptr;
        s32 rel_cnt = (entry_word >> 0xC) + 1;
        u32 free_off;
        free_extent_insert_coalesce(ctx, entry_word & 0xFFF, rel_cnt);
        free_off = mat_slot >> 5;
        ctx->free_mask[free_off] &= ~(1 << (mat_slot & 0x1F));
        ctx->page_free = ctx->page_free + rel_cnt;
        *slot_ptr = 0xFFFF;
        *entry_ptr = 0xFFFF;
        ctx->slot_to_mat[mat_slot] = 0xFFFF;
        ctx->slot_free++;
        ((InstRec *)inst_rec_tbl)[chunk_idx].fx_mode &= ~8;
    }
}

/* --- member 5: free_extent_insert_coalesce --- */


void free_extent_insert_coalesce(AtlasCtx *extentPoolPtr, s32 extentStartWord, s32 extentLenWord) {
    u32 idx_next;
    u32 idx_prev;
    s32 start_prev;
    s32 len_next;
    s32 len_prev;
    u32 i;
    u16 cnt;

    if (extentLenWord != 0) {
        idx_next = 0xFFFF;
        idx_prev = 0xFFFF;
        start_prev = 0;
        len_next = 0;
        len_prev = 0;
        i = 0;
        while (1) {
            s32 len;
            s32 start;
            goto loop_test;
        loop_body:
            if (start == extentStartWord + extentLenWord) {
                idx_next = i;
                len_next = len;
                if (idx_prev != 0xFFFF) {
                    goto loop_done;
                }
            }
            i++;
        loop_test:
            if (i < (u32)(s16)((u16)extentPoolPtr->ext_cnt)) {
                u32 entry = extentPoolPtr->extents[i];
                len = (entry >> 12) + 1;
                start = entry & 0xFFF;
                if (start + len == extentStartWord) {
                    idx_prev = i;
                    len_prev = len;
                    start_prev = start;
                    if (idx_next != 0xFFFF) {
                        goto loop_done;
                    }
                }
                goto loop_body;
            }
        loop_done:
            break;
        }
        if ((idx_prev == 0xFFFF) && (idx_next == 0xFFFF)) {
            cnt = extentPoolPtr->ext_cnt++;
            extentPoolPtr->extents[(s16)cnt] = extentStartWord | ((extentLenWord - 1) << 12);
        } else if ((idx_prev == 0xFFFF) && (idx_next != 0xFFFF)) {
            extentPoolPtr->extents[idx_next] = extentStartWord | (((len_next + extentLenWord) - 1) << 12);
        } else if ((idx_prev != 0xFFFF) && (idx_next == 0xFFFF)) {
            extentPoolPtr->extents[idx_prev] = start_prev | (((len_prev + extentLenWord) - 1) << 12);
        } else {
            extentPoolPtr->extents[idx_prev] = start_prev | (((len_prev + len_next + extentLenWord) - 1) << 12);
            {
                s32 next_cnt = ((u16)extentPoolPtr->ext_cnt) - 1;
                extentPoolPtr->ext_cnt = next_cnt;
                extentPoolPtr->extents[idx_next] = extentPoolPtr->extents[(s16)next_cnt];
            }
        }
    }
}

/* --- member 6: atlas_tex_reload_pending_mask_slots --- */


void atlas_tex_reload_pending_mask_slots(AtlasCtx *atlasCtx) {
    u32 slotLoadResult;
    u32 i;
    u32 mask;

    if ((*(s16 *)&atlasCtx->rel_cnt) != 0) {
        osRecvMesg(F5_PTR(void, atlasCtx->mutex), 0, 1);
        mask = 0;
        i = 0;
        do {
            if ((i & 0x1F) == 0) {
                mask = atlasCtx->occ_mask[i >> 5];
                if (mask == 0) {
                    i += 0x1F;
                    continue;
                }
            }
            if ((mask & (1U << (i & 0x1F))) == 0) {
                continue;
            }
            {
                Rs3dLoAtlasPendingMaskSlot *p = (Rs3dLoAtlasPendingMaskSlot *)&slotLoadResult;
                s32 f1e;
                s32 f21;
                if (atlas_tex_slot_acquire_load(atlasCtx, i, p) == 0) {
                    break;
                }
                atlasCtx->occ_mask[i >> 5] &= ~(1U << (i & 0x1F));
                f1e = ((InstRec *)inst_rec_tbl)[i].anim_idx;
                f21 = ((InstRec *)inst_rec_tbl)[i].anim_frame;
                if (f1e != 0xFF) {
                    atlasCtx->frame_tex[atlasCtx->frame_tex_base[f1e] + f21] = F5_U32_LO16(&slotLoadResult);
                }
                if (--(*(s16 *)&atlasCtx->rel_cnt) == 0) {
                    break;
                }
            }
        } while (++i < 0x624U);
        osSendMesg(F5_PTR(void, atlasCtx->mutex), 0, 0);
    }
}
/* --- member 7: atlas_tmem_run_alloc_compact_and_dl_reemit --- */


void atlas_tmem_run_alloc_compact_and_dl_reemit(AtlasCtx *pTexAtlas) {
    s16 tmemAddrOutWord;
    s32 dstTexOff;
    s32 dlCursorBaseWord;
    u32 s1;

    pTexAtlas->tex_atlas = (((u16)pTexAtlas->slot_free) < 0x10U) || (pTexAtlas->page_free < 0x20U);
    if ((pTexAtlas->ext_cnt >= 6) && (pTexAtlas->active_timers < 0xC) && ((pTexAtlas->page_total >> 1) >= (s32)pTexAtlas->page_free)) {
        osRecvMesg(F5_PTR(void, pTexAtlas->mutex), 0, 1);
        {
            u32 s6;
            for (s6 = 0; s6 < (u32)pTexAtlas->ext_cnt; s6++) {
                u32 s5;
                u32 s2;
                s32 found;
                u32 val;
                u32 mask_word;
                u32 a3;
                u32 len;
                u32 pos;
                u32 end;
                s1 = 0;
                s5 = 0;
                s2 = 0;
                found = 0;
                val = pTexAtlas->extents[s6];
                mask_word = 0;
                len = (val >> 12) + 1;
                pos = val & 0xFFF;
                end = pos + len;
                for (a3 = 0; a3 < 0x180U; a3++) {
                    u32 bit = a3 & 0x1F;
                    if (bit == 0) {
                        mask_word = pTexAtlas->free_mask[a3 >> 5];
                        if (mask_word == 0) {
                            a3 += 0x1F;
                            continue;
                        }
                    }
                    if (mask_word & (1 << bit)) {
                        u16 entry = pTexAtlas->cell_words[a3];
                        u32 a2 = entry & 0xFFF;
                        u32 a1 = (entry >> 12) + 1;
                        if ((a2 >= end) && (a1 <= len) && (a1 >= s1) && (a2 >= s5)) {
                            s1 = a1;
                            s5 = a2;
                            s2 = a3;
                            found = 1;
                        }
                    }
                }
                if (found) {
                    s32 j;
                    InstRec *s0;
                    s32 call_a0;
                    dstTexOff = ((s32)pTexAtlas->tex_base) + (pos << 8);
                    c_memcpy(dstTexOff, ((s32)pTexAtlas->tex_base) + (s5 << 8), s1 << 8);
                    pTexAtlas->cell_words[s2] = ((s1 - 1) << 12) | pos;
                    for (j = 0; j < pTexAtlas->ext_cnt; j++) {
                        u32 cur = pTexAtlas->extents[j];
                        u32 cur_pos = cur & 0xFFF;
                        if (cur_pos == pos) {
                            u32 cur_len = (cur >> 12) + 1;
                            s32 rem = cur_len - s1;
                            if (rem > 0) {
                                pTexAtlas->extents[j] = (cur_pos + s1) | ((rem - 1) << 12);
                            } else {
                                pTexAtlas->ext_cnt--;
                                pTexAtlas->extents[j] = pTexAtlas->extents[pTexAtlas->ext_cnt];
                            }
                            break;
                        }
                    }
                    atlas_run_record_slot_insert(pTexAtlas, s5, s1);
                    {
                        u16 rec_idx = pTexAtlas->slot_to_mat[s2];
                        s0 = &((InstRec *)inst_rec_tbl)[rec_idx];
                    }
                    s0->tex_off = dstTexOff;
                    if (((s32)s0->dl_ptr) != 0) {
                        call_a0 = ((s32)s0->dl_ptr);
do_call:
                        dlCursorBaseWord = call_a0 + 0xF8;
                        tmemAddrOutWord = 0;
                        call_a0 = dl_timg_texture_load_commands_emit(call_a0, s0, 0, 0, 1, &tmemAddrOutWord, &dstTexOff, 0, &dlCursorBaseWord);
                        if (((s32)s0->flags) & 0x0C000000) {
                            dl_timg_texture_load_commands_emit(call_a0, s0, s0->mip, 1, 0, &tmemAddrOutWord, &dstTexOff, 0, &dlCursorBaseWord);
                        }
                    } else {
                        u8 idx = s0->anim_idx;
                        { u8 b = s0->anim_frame; if ((pTexAtlas->cur_frame[idx] == b) && (pTexAtlas->anim_bits[idx >> 5] & (1 << (idx & 0x1F)))) {
                            { InstRec *rec = &((InstRec *)inst_rec_tbl)[pTexAtlas->anim_inst[idx]]; call_a0 = ((s32)rec->dl_ptr); if (call_a0 != 0) { goto do_call; } }
                        }
                        }
                    }
                    pTexAtlas->count_u16++;
                    if (pTexAtlas->active_timers >= 0xC) {
                        break;
                    }
                }
            }
        }
        osSendMesg(F5_PTR(void, pTexAtlas->mutex), 0, 0);
    }
}
/* --- member 8: anim_frame_pump --- */


void anim_frame_pump(AtlasCtx *pAnimCtx) {
    u32 i;

    osRecvMesg(F5_PTR(void, pAnimCtx->mutex), (void *)0, 1);
    for (i = 0; i < pAnimCtx->anim_count; i++) {
        if ((pAnimCtx->anim_bits[i >> 5] & (1 << (i & 0x1F))) || (((struct Rs3dLoAtlasBitsView *)pAnimCtx)->bits[i >> 5] & (1 << (i & 0x1F)))) {
            u16 recIdx = pAnimCtx->anim_inst[i];
            InstRec *rec = &((InstRec *)inst_rec_tbl)[recIdx];
            u32 animIdx = rec->anim_idx;
            u32 frameIdx;
            u32 aBit = 1 << (animIdx & 0x1F);

            if (((struct Rs3dLoAtlasBitsView *)pAnimCtx)->bits[animIdx >> 5] & aBit) {
                frameIdx = pAnimCtx->cur_frame[animIdx];
                ((struct Rs3dLoAtlasBitsView *)pAnimCtx)->bits[animIdx >> 5] &= ~aBit;
            } else {
                f32 cur = pAnimCtx->anim_t[animIdx] + (frame_dt * pAnimCtx->anim_speed[animIdx]);
                u32 maxFrames;
                pAnimCtx->anim_t[animIdx] = cur;
                maxFrames = pAnimCtx->max_frames[animIdx];
                if (cur >= (f32)maxFrames) {
                    Rs3dLoTaskObj *task = F5_PTR(Rs3dLoTaskObj, pAnimCtx->anim_task[animIdx]);
                    u32 tflags = task->flags;
                    s32 done;

                    if (tflags & 1) {
                        cur -= (f32)maxFrames;
                        pAnimCtx->anim_t[animIdx] = cur;
                        if (tflags & 2) {
                            pAnimCtx->anim_t[animIdx] = cur + 1.0f;
                        } else if (tflags & 4) {
                            pAnimCtx->anim_t[animIdx] = cur + 2.0f;
                        }
                        done = 0;
                    } else {
                        if (tflags & 8) {
                            pAnimCtx->anim_t[animIdx] = 0.0f;
                        } else {
                            pAnimCtx->anim_t[animIdx] = (f32)((s32)maxFrames - 1);
                        }
                        done = 1;
                    }
                    if (done) {
                        task->flags &= ~0x10000;
                        sithAnimate_FinishAnim(task);
                        pAnimCtx->anim_task[animIdx] = (u32)(void *)0;
                        pAnimCtx->anim_bits[animIdx >> 5] &= ~(1 << (animIdx & 0x1F));
                    }
                }
                frameIdx = (u32)pAnimCtx->anim_t[animIdx];
                pAnimCtx->cur_frame[animIdx] = frameIdx;
            }

            if (F5_PTR(void, rec->dl_ptr) != 0) {
                u16 tmem;
                s32 texOff;
                u32 dlEnd;
                u16 texIdx = pAnimCtx->frame_tex[pAnimCtx->frame_tex_base[animIdx] + frameIdx];
                u16 palIdx;
                s32 palAddr;
                u32 dl;

                if (texIdx != 0xFFFF) {
                    texOff = (s32)pAnimCtx->tex_base + ((pAnimCtx->cell_words[texIdx] & 0xFFF) << 8);
                } else {
                    texOff = (s32)pAnimCtx->ctx_backup;
                }

                palIdx = ((InstRec *)inst_rec_tbl)[recIdx + frameIdx].pal_id;
                if (palIdx != 0xFFFF) {
                    palAddr = ((s32 *)palette_table)[palIdx];
                } else {
                    palAddr = 0;
                }

                dl = F5_PTR(void, rec->dl_ptr);
                tmem = 0;
                dlEnd = dl + 0xF8;
                dl = dl_timg_texture_load_commands_emit(dl, rec, 0, 0, 1, &tmem, &texOff, palAddr, &dlEnd);
                if (rec->flags & 0x0C000000) {
                    dl_timg_texture_load_commands_emit(dl, rec, rec->mip, 1, 0, &tmem, &texOff, 0, &dlEnd);
                }
            }
        }
    }
    instrec_timed_bits_advance_and_reemit_dl(pAnimCtx);
    osSendMesg(F5_PTR(void, pAnimCtx->mutex), 0, 0);
}

/* --- member 9: instrec_timed_bits_advance_and_reemit_dl --- */


void instrec_timed_bits_advance_and_reemit_dl(Rs3dLoInstTimedBitsArg *pInstCtx) {
    f32 s;
    f32 f20;
    f32 ftmp;
    u32 val;
    s32 s6;
    s32 s4;
    u32 s2;
    s16 tmemAddrOutWord;
    s32 dlEndAddr;
    s32 dlCursorBaseWord;

    s = math_sin(time_accum_f * 0.3f) * 31.0f;
    ftmp = time_accum_f * 10.0f;
    f20 = s + 32.0f;
    val = (u32)float_fmod_wrap(ftmp, 16.0f);
    if (pInstCtx->id_s32 != 0) {
        s6 = pInstCtx->id_s32 + (val << 11);
    } else {
        s6 = 0;
    }

    instrec_timed_bits_reemit_timer_seconds += frame_dt;
    s4 = 0;
    while (instrec_timed_bits_reemit_timer_seconds >= 0.06666667f) {
        instrec_timed_bits_reemit_timer_seconds -= 0.06666667f;
        s4 += 1;
    }

    math_sin(time_accum_f);
    __cosf(time_accum_f);

    for (s2 = 0; s2 < pInstCtx->count; s2++) {
        InstRec *rec = &((InstRec *)inst_rec_tbl)[pInstCtx->indices[s2]];
        if (((s32)rec->dl_ptr) != 0) {
            switch (rec->fx_mode & 7) {
                case TEX_FX_AQUA_SCROLL_U_WAVE_V:
                    F5_PTR(Rs3dLoRecBits, rec->bits)->mid += s4;
                    F5_PTR(Rs3dLoRecBits, rec->bits)->lo = (u32)f20;
                    goto do_emit;
                case TEX_FX_AQUA_WAVE_U_SCROLL_V:
                    F5_PTR(Rs3dLoRecBits, rec->bits)->mid = (u32)f20;
                    F5_PTR(Rs3dLoRecBits, rec->bits)->lo += s4 * 3;
                    goto do_emit;
                case TEX_FX_DUAL_TILE_OPPOSING_SCROLL:
#ifdef PC_PORT
                    {
                        extern s32 sithTime_curFrame;
                        if (pc_physics_fps_mode() < 60 || (sithTime_curFrame & 1) == 0) {
                            F5_PTR(Rs3dLoRecBits, rec->bits)->mid += 1;
                            F5_PTR(Rs3dLoRecBits, rec->bits)[4].mid -= 1;
                            F5_PTR(Rs3dLoRecBits, rec->bits)->lo += 2;
                            F5_PTR(Rs3dLoRecBits, rec->bits)[4].lo -= 2;
                        }
                    }
#else
                    F5_PTR(Rs3dLoRecBits, rec->bits)->mid += 1;
                    F5_PTR(Rs3dLoRecBits, rec->bits)[4].mid -= 1;
                    F5_PTR(Rs3dLoRecBits, rec->bits)->lo += 2;
                    F5_PTR(Rs3dLoRecBits, rec->bits)[4].lo -= 2;
#endif
                    continue;
                case TEX_FX_FIXED_UV_OFFSET:
                    F5_PTR(Rs3dLoRecBits, rec->bits)->mid = 0xF;
                    F5_PTR(Rs3dLoRecBits, rec->bits)->lo = 0xF;
                    continue;
                default:
                    continue;
            }
do_emit:
            if (s6 != 0) {
                dlCursorBaseWord = s6;
                dlEndAddr = ((s32)rec->dl_ptr) + 0xF8;
                dl_timg_texture_load_commands_emit(dl_advance_cursor_by_count_refilling(((s32)rec->dl_ptr), &dlEndAddr, 7U), rec, 0, 0, 0, &tmemAddrOutWord, &dlCursorBaseWord, 0, &dlEndAddr);
            }
        }
    }
}
/* --- member 10: tex_atlas_reset_init --- */
/* match_v102: prof=gcc295_fpfix_o2_r4k_asn64_givs */

s32 tex_atlas_reset_init(void *pTexAtlasCtx, s32 pageCountWord)
{
  s32 slotIdx;
  s32 timerCount;
  void **ppExtentCursor;
  u16 *pInstIdArray;
  u16 *unusedSlotPtr;
  unsigned int stepOrFreeCountWord;
  u16 *pUnusedPagesField;
  void *pInstRec;
  void *pAtlasCopyDst;
  int wordShiftWord;
  void *timerSlotPtr;
  osRecvMesg(((AtlasCtx *)pTexAtlasCtx)->mutex, 0, 1);
  ((AtlasCtx *)pTexAtlasCtx)->atlas_locked = 1;
  if ((((AtlasCtx *)pTexAtlasCtx)->active_timers) != 0)
  {
    AtlasTimerExtent *timerSlotPtr = (AtlasTimerExtent *)((AtlasCtx *)pTexAtlasCtx)->timer_extents;
    timerCount = 0xB;
    do
    {
      if (timerSlotPtr->active != 0)
      {
        free_extent_insert_coalesce(pTexAtlasCtx, timerSlotPtr->start, timerSlotPtr->len);
        timerSlotPtr->active = 0U;
        timerSlotPtr->age = 0;
      }
      timerCount -= 1;
      timerSlotPtr += 1;
    }
    while (timerCount >= 0);
    ((AtlasCtx *)pTexAtlasCtx)->active_timers = 0;
  }
  for (slotIdx = 0; slotIdx < 0x180; slotIdx++)
  {
    if ((((AtlasCtx *)pTexAtlasCtx)->free_mask[slotIdx >> 5]) & (1 << (slotIdx & 0x1F)))
    {
      pInstRec = inst_rec_tbl + (((AtlasCtx *)pTexAtlasCtx)->slot_to_mat[slotIdx] * 0x28);
      ((InstRec *)pInstRec)->fx_mode = (u8) (((((InstRec *)pInstRec)->fx_mode) | 0x10) & 0xF7);
    }
  }
  c_memcpy(((AtlasCtx *)pTexAtlasCtx)->ctx_backup, pTexAtlasCtx, 0xF40);
  pInstIdArray = ((AtlasCtx *)pTexAtlasCtx)->slot_to_mat;
  wordShiftWord = 4;
  ((AtlasCtx *)pTexAtlasCtx)->slot_free = 0x180;
  pUnusedPagesField = (u16 *)&((AtlasCtx *)pTexAtlasCtx)->page_total;
  ((AtlasCtx *)pTexAtlasCtx)->ext_cnt = 1;
  stepOrFreeCountWord = (*pUnusedPagesField) - ((((u32) (pageCountWord + 0xFF)) >> 2) >> 6);
  ((AtlasCtx *)pTexAtlasCtx)->page_total = (s16)stepOrFreeCountWord;
  ((AtlasCtx *)pTexAtlasCtx)->page_free = (u16)stepOrFreeCountWord;
  ((AtlasCtx *)pTexAtlasCtx)->extents[0] = (s32) ((((s32) (stepOrFreeCountWord << 0x10)) >> wordShiftWord) - 0x1000);
  mem_fill_byte_fast(((AtlasCtx *)pTexAtlasCtx)->mat_slots, 0xFF, 0xC48);
  mem_fill_byte_fast(pInstIdArray, 0xFF, 0x300);
  mem_fill_byte_fast(((AtlasCtx *)pTexAtlasCtx)->cell_words, 0xFF, 0x300);
  mem_zero_dcache(pTexAtlasCtx, 0x30);
  mem_zero_dcache(((AtlasCtx *)pTexAtlasCtx)->occ_mask, 0xC4);
  ((AtlasCtx *)pTexAtlasCtx)->rel_cnt = 0;
  osSendMesg(((AtlasCtx *)pTexAtlasCtx)->mutex, 0, 0);
  return (((AtlasCtx *)pTexAtlasCtx)->tex_base) + (((s16)(((AtlasCtx *)pTexAtlasCtx)->page_total)) << 8);
}
/* --- member 11: tex_atlas_reload_pump --- */


void tex_atlas_reload_pump(AtlasCtx *pAtlasCtx) {
    s16 emitFlagWord;
    void *texOffAddr;
    s32 dlEndOffsetWord;
    u16 i;
    s32 j;
    u16 *p636;
    u16 *p636_2;
    s32 f24;

    osRecvMesg(F5_PTR(void, pAtlasCtx->mutex), 0, 1);
    for (i = 0; i < inst_rec_count; i++) {
        InstRec *rec = &((InstRec *)inst_rec_tbl)[i];
        s32 w0 = ((s32)rec->flags);
        if (w0 & 0x80) {
            if (w0 != -1) {
                if (F5_U32_B3_MASK(&rec->tex_flags_byte_u8, 0x18) == 8) {
                    f24 = ((s32)rec->dl_ptr);
                    if (f24 != 0) {
                        dlEndOffsetWord = f24 + 0xF8;
                        emitFlagWord = 0;
                        texOffAddr = pAtlasCtx->ctx_backup;
                        f24 = dl_timg_texture_load_commands_emit(f24, rec, 0, 0, 1, &emitFlagWord, &texOffAddr, 0, &dlEndOffsetWord);
                        if (((s32)rec->flags) & 0x0C000000) {
                            dl_timg_texture_load_commands_emit(f24, rec, rec->mip, 1, 0, &emitFlagWord, &texOffAddr, 0, &dlEndOffsetWord);
                        }
                    }
                    rec->fx_mode ^= 8;
                }
            }
        }
    }
    c_memcpy(pAtlasCtx, pAtlasCtx->ctx_backup, 0xF40);
    mem_fill_byte_fast(pAtlasCtx->mat_slots, 0xFF, 0xC48);
    p636 = pAtlasCtx->slot_to_mat;
    {
        s32 k;
        for (k = 0; k < 0x180; k++) {
            if (p636[k] != 0xFFFF) {
                i = p636[k];
                pAtlasCtx->mat_slots[i] = k;
            }
        }
    }
    mem_zero_dcache(pAtlasCtx->ctx_backup, 0x1000);
    for (j = 0; j < 0x180; j++) {
        if (pAtlasCtx->free_mask[j >> 5] & (1 << (j & 0x1F))) {
            InstRec *rec;
            void *p;
            i = p636[j];
            rec = &((InstRec *)inst_rec_tbl)[i];
            p = F5_PTR(u8, pAtlasCtx->tex_base) + ((pAtlasCtx->cell_words[(j + j) >> 1] & 0xFFF) << 8);
            texOffAddr = p;
            paged_tex_record_load(pAtlasCtx, rec, p);
            if ((rec->fx_mode & 0x18) == 0x18) {
                if (((s32)rec->dl_ptr) != 0) {
                    f24 = ((s32)rec->dl_ptr);
                    dlEndOffsetWord = f24 + 0xF8;
                    emitFlagWord = 0;
                    f24 = dl_timg_texture_load_commands_emit(f24, rec, 0, 0, 1, &emitFlagWord, &texOffAddr, 0, &dlEndOffsetWord);
                    if (((s32)rec->flags) & 0x0C000000) {
                        dl_timg_texture_load_commands_emit(f24, rec, rec->mip, 1, 0, &emitFlagWord, &texOffAddr, 0, &dlEndOffsetWord);
                    }
                }
            }
            rec->fx_mode = (rec->fx_mode & 0xEF) | 8;
        }
    }
    pAtlasCtx->atlas_locked = 0;
    osSendMesg(F5_PTR(void, pAtlasCtx->mutex), 0, 0);
}
/* --- member 12: anim_task_register --- */


void anim_task_register(Rs3dLoTexAtlasAnimNode *animNodePtr, Rs3dLoAnimPauseTaskArg *taskHolderPtr, f32 delayFloat, s32 taskFlagsWord) {
    u8 idx = taskHolderPtr->idx;
    Rs3dLoAnimTaskWorldCtx *sub = F5_PTR(Rs3dLoAnimTaskWorldCtx, ((WorldCtx *)world_ptr)->atlas_ctx);
    u32 word_idx;
    osRecvMesg(F5_PTR(void, sub->mesg), 0, 1);
    if (delayFloat > 0.0f) {
        Rs3dLoTexAtlasAnimNode *old = F5_PTR(Rs3dLoTexAtlasAnimNode, sub->anim_tasks[idx]);
        if (old != 0) {
            old->flags &= ~0x10000U;
            sithAnimate_FinishAnim(old);
        }
        sub->anim_tasks[idx] = (F5Ptr32)(u32)animNodePtr;
        sub->anim_speed[idx] = delayFloat;
        word_idx = idx >> 5;
        sub->bits1CE4[word_idx] |= 1 << (idx & 0x1F);
        sub->cur_frame[idx] = taskFlagsWord;
        sub->anim_time[idx] = (f32)(taskFlagsWord & 0xFF);
        sub->bits1CEC[word_idx] &= ~(1 << (idx & 0x1F));
    } else {
        sub->anim_tasks[idx] = (F5Ptr32)0;
        sub->bits1CE4[idx >> 5] &= ~(1 << (idx & 0x1F));
    }
    osSendMesg(F5_PTR(void, sub->mesg), 0, 0);
}

/* --- member 13: tex_atlas_ctx_teardown --- */

void tex_atlas_ctx_teardown(AtlasCtx *ctx)
{
  instance_notify_ctx_ptr_store(0);
  heap_free(ctx->mutex);
  drive_ring_post_close(ctx->rom_handle);
  drive_ring_post_close(ctx->idx_handle);
}

/* --- member 14: atlas_free_timer_tick --- */


void atlas_free_timer_tick(Rs3dLoAtlasCtx *ctx) {
    s32 i;
    Rs3dLoAtlasTimerSlot *slot;

    if (ctx->active_timers != 0) {
        osRecvMesg(F5_PTR(void, ctx->mq), 0, 1);
        slot = ctx->timer_slots;
        i = 0;
        do {
            if (slot->active != 0) {
                if (--slot->timer == 0) {
                    free_extent_insert_coalesce(ctx, slot->extent_start, slot->extent_len);
                    slot->active = 0;
                    if (--ctx->active_timers == 0) {
                        break;
                    }
                }
            }
            i++;
            slot++;
        } while ((u32)i < 12U);
        osSendMesg(F5_PTR(void, ctx->mq), 0, 0);
    }
}

/* --- member 15: tex_inst_rec_ptr_by_entry_get --- */

InstRec *tex_inst_rec_ptr_by_entry_get(u32 entry_index)
{
  u16 tex_idx = F5_PTR(WpRenderEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries)[entry_index & 0xffff].tex_idx;
  u16 inst_idx = ((Rs3dLoTexMatEntry *)texmat_table)[tex_idx].inst_idx;
  return &((InstRec *)inst_rec_tbl)[inst_idx];
}

/* --- member 16: wp_entry_tex_frame_count_get --- */


u8 wp_entry_tex_frame_count_get(u16 idx) {
    InstRec *rec = &((InstRec *)inst_rec_tbl)[((Rs3dLoTexMatEntry *)texmat_table)[F5_PTR(WpRenderEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries)[idx].tex_idx].inst_idx];
    return (rec->anim_idx == 0xFF) ? 1 : ((AtlasCtx *)((WorldCtx *)world_ptr)->atlas_ctx)->max_frames[rec->anim_idx];
}

/* --- member 17: anim_task_pause_frame_set --- */


s32 anim_task_pause_frame_set(Rs3dLoAnimPauseTaskArg *animObjPtr, u32 frameValueArg) {
    WorldAnimTable *sub = ((WorldAnimTable *)((WorldCtx *)world_ptr)->atlas_ctx);
    u8 idx = animObjPtr->idx;
    if (frameValueArg < sub->limits[idx]) {
        u8 old;
        u32 bit;
        u32 word_idx;
        osRecvMesg((F5_PTR_LOAD(&(sub->mesg), void)), 0, 1);
        old = sub->task_vals_view.vals[idx];
        sub->task_ptrs_view.ptrs[idx] = 0;
        sub->task_vals_view.vals[idx] = frameValueArg;
        word_idx = idx >> 5;
        sub->bits1CE4[word_idx] &= ~(bit = 1 << (idx & 0x1F));
        sub->bits1CEC[word_idx] |= bit;
        osSendMesg((F5_PTR_LOAD(&(sub->mesg), void)), 0, 0);
        return old;
    }
    return -1;
}
/* --- member 18: tex_atlas_tail_addr_calc --- */

u32 tex_atlas_tail_addr_calc(AtlasCtx *ctx, u32 shift_val)
{
  return ctx->tex_base + ((s32)ctx->page_total - (shift_val >> 8)) * 0x100;
}

/* --- member 19: atlas_run_record_slot_insert --- */
void atlas_run_record_slot_insert(Rs3dLoAtlasCtx *ctx, s32 id_a, s32 id_b) {
    Rs3dLoAtlasTimerSlot *slots = ctx->timer_slots;
    u32 i;
    for (i = 0; i < 12; i++) {
        if (slots[i].active == 0) {
            slots[i].extent_start = id_a;
            slots[i].extent_len = id_b;
            slots[i].timer = 3;
            slots[i].active = 1;
            ctx->active_timers++;
            return;
        }
    }
    for (;;) {}
}

/* --- member 20: free_extent_first_fit_alloc --- */


s32 free_extent_first_fit_alloc(Rs3dLoPoolObj *free_pool, u32 need_words) {
    s32 scan_idx;
    for (scan_idx = 0; scan_idx < free_pool->count; scan_idx++) {
        u32 extent_word = free_pool->entries[scan_idx];
        u32 extent_len = (extent_word >> 12) + 1;
        if (extent_len >= need_words) {
            s32 rem_words = extent_len - need_words;
            s32 extent_off = extent_word & 0xFFF;
            if (rem_words > 0) {
                free_pool->entries[scan_idx] = (extent_off + need_words) | ((rem_words - 1) << 12);
            } else {
                free_pool->count--;
                free_pool->entries[scan_idx] = free_pool->entries[free_pool->count];
            }
            return extent_off;
        }
    }
    return 0xFFFF;
}

/* --- member 21: texture_res_load_upload --- */

s32 texture_res_load_upload(s32 texDestHandleArg, s32 resNamePtrArg, u8 uploadFlagArg) {
    u16 *texDataPtrVar;
    s32 uploadEndPtr;
    TexResHdr *resRec;
    u16 *pixelPtr;
    u32 pixelIdx;

    resRec = (TexResHdr *)res_load_by_name(resNamePtrArg);
    pixelPtr = (u16 *)(resRec + 1);
    texDataPtrVar = pixelPtr;
    if ((uploadFlagArg & 0xFF) && (resRec->fmt == 2)) {
        pixelIdx = 0;
        if ((resRec->w * resRec->h) != 0) {
            do {
#ifdef PC_PORT
                *pixelPtr++ ^= 0xFF7FU;
#else
                *pixelPtr++ ^= 0x7FFF;
#endif
                pixelIdx += 1;
            } while (pixelIdx < (u32)(resRec->w * resRec->h));
        }
    }
    uploadEndPtr = texture_upload_mip_levels_swizzled(texDestHandleArg, resRec->fmt, (s32)resRec->w, (s32)resRec->h, 1, (s32)&texDataPtrVar, 0);
    heap_free(resRec);
    return uploadEndPtr - texDestHandleArg;
}

/* --- member 22: paged_tex_record_load --- */


void paged_tex_record_load(AtlasCtx *ctx, Rs3dLoTexRec *rec, void *dst) {
    u16 idx = rec->entry_idx;
    u32 base;
    u32 offset;
    drive_ring_post_read(0, ctx->idx_handle, idx << 2, 4, ((u32 *)&ctx->read_offset));
    base = ((u32)ctx->read_offset);
    offset = base + 8;
    if ((rec->flags & 7) == 0) {
        offset = base + 0x38;
        if (rec->flags < 0) {
            offset = base + 0x48;
        }
    }
    if (rec->comp_size != 0) {
        drive_ring_post_read(0, ctx->rom_handle, offset + 4, (rec->comp_size + 3) & 0xFFFC, &g_hud_tex_decomp_scratch_buf);
        codec_backref_decompress(&g_hud_tex_decomp_scratch_buf, dst);
    } else {
        drive_ring_post_read(0, ctx->idx_handle, (idx + 1) << 2, 4, ((u32 *)&ctx->read_offset));
        drive_ring_post_read(0, ctx->rom_handle, offset, ((u32)ctx->read_offset) - offset, dst);
    }
}
/* --- member 23: archive_row_toff_fetch --- */

u32 archive_row_toff_fetch(AtlasCtx *ctx, s32 count)
{
  drive_ring_post_read(0, ctx->idx_handle, count << 2, 4, &ctx->read_offset);
  return (u32)ctx->read_offset;
}

/* --- member 24: hud_ctx_create --- */


Rs3dLoHudObj *hud_ctx_create(void)
{
  char buf[64];
  Rs3dLoHudObj *obj;
  u32 i;
  Rs3dLoSpriteTexBuildSlot *s;
  obj = heap_alloc(0x4390, 0);
  mem_zero_dcache(obj, 0x4390);
  obj->box_yellow_tex = tex_desc_load_register("b_yellow", "b_alpha", 0);
  obj->box_green_tex = tex_desc_load_register("b_green", "b_alpha", 0);
  for (i = 1; i < 15; i++)
  {
    sprintf(buf, "a_%ld", i);
    obj->active_icon_tex_ids[i] = tex_desc_load_register(buf, 0, 0x20020000);
  }

  for (i = 1; i < 19; i++)
  {
    sprintf(buf, "i_%02ld", i);
    obj->item_icon_tex_ids[i] = tex_desc_load_register(buf, 0, 0x20000);
  }

  s = &obj->c_memcpy_rs3d_lo_slot3_c_sprite_tex_obj_buil;
  obj->item_icon_tex_ids[0] = 0xFFFF;
  s->flags_u32 = 0x13;
  obj->active_icon_tex_ids[0] = 0xFFFF;
  s->w = 3;
  s->h = 1;
  s->tile_table = (u32)(&obj->quick0_box_tex);
  s->xy_table = (u32)(&obj->quick0_base_x);
  s->pos_x = ((f32) ((s16)canvas_display_mode_cfg_block.w)) * 0.31f;
  s->pos_y = ((f32) ((s16)canvas_display_mode_cfg_block.h)) * (-0.412f);
  s = &obj->primary_box_layer;
  c_memcpy(s, &obj->c_memcpy_rs3d_lo_slot3_c_sprite_tex_obj_buil, 0x3C);
  s->w = 1;
  s->tile_table = (u32)(&obj->primary_box_tex);
  s->xy_table = (u32)(&obj->primary_base_x);
  s->pos_x = ((f32) ((s16)canvas_display_mode_cfg_block.w)) * 0.207937f;
  s->pos_y = ((f32) ((s16)canvas_display_mode_cfg_block.h)) * (-0.360438f);
  s = &obj->quick_icons_layer;
  c_memcpy(s, &obj->c_memcpy_rs3d_lo_slot3_c_sprite_tex_obj_buil, 0x3C);
  s->w = 3;
  s->tile_table = (u32)(&obj->quick0_icon_tex);
  s->xy_table = (u32)obj->quick_slot_xy;
  s->flags_u32 |= 0xA80;
  s->shadow_dx = -8;
  s->shadow_dy = 8;
  s->alpha = 0x80;
  s->color_r = 0xFF;
  s->color_g = 0xFF;
  s->color_b = 0xFF;
  s->color_a = 0x5A;
  s = &obj->obj_build_rs3d_lo_slot3_c_sprite_tex_obj_bui;
  c_memcpy(s, &obj->primary_box_layer, 0x3C);
  s->tile_table = (u32)(&obj->primary_icon_tex);
  s->xy_table = (u32)obj->primary_slot_xy;
  s->flags_u32 |= 0x280;
  s->shadow_dx = -10;
  s->shadow_dy = 5;
  s->alpha = 0xB4;
  obj->quick0_base_y = -15;
  obj->quick0_base_x = -48;
  obj->quick1_base_x = -15;
  obj->quick1_base_y = 7;
  obj->quick2_base_x = 18;
  obj->primary_base_y = (obj->quick2_base_y = -15);
  obj->primary_base_x = -15;
  obj->quick2_box_tex = obj->box_yellow_tex;
  obj->quick1_box_tex = obj->box_yellow_tex;
  obj->quick0_box_tex = obj->box_yellow_tex;
  obj->primary_box_tex = obj->box_green_tex;
  obj->fade_alpha = 1.0f;
  obj->quick_slot_alpha = 1.0f;
  obj->primary_slot_alpha = 1.0f;
  obj->aux_slot_alpha = 1.0f;
  hud_quick_slot_assign(obj, 2, 0xD, 0, 1);
  hud_quick_slot_assign(obj, 3, 2, 0, 1);
  hud_quick_slot_assign(obj, 4, 3, 0, 1);
  hud_slot_item_set(obj, 1, 0);
  hud_texdesc_scale_init(obj);
  obj->glyph_ctx = (u32)font_loader("numbers", 9, 0);
  font_desc_constructor(F5_PTR(void, obj->glyph_ctx), -1, 0);
  obj->value_text_node = (u32)text_object_alloc_init(4, 1, 7, 7);
  text_object_canvas_pos_set(F5_PTR(void, obj->value_text_node), 0.8f, 0.7f);
  obj->pickup_text_node = (u32)text_object_alloc_init(6, 1, 7, 7);
  text_object_canvas_pos_set(F5_PTR(void, obj->pickup_text_node), 0.8f, 0.7f);
  if ((F5_PTR_LOAD((&mode_cell_ptr), void)) == 0)
  {
    stage_caption_overlay_setup(obj);
  }
  return obj;
}
/* --- member 25: hud_frame_update --- */


void hud_frame_update(InGameHudCtx *pFrameCtx) {
    InGameHudCtx *s1;
    LayerRec *s0;
    LayerRec *s3;
    LayerRec *s2;
    LayerRec *s4;
    s32 col;
    f32 dt;
    f32 fadeAlphaFloat;
    f32 alpha;
    f32 w;
    f32 h;
    u8 state;
    s32 i;

    *(s32 *)&pFrameCtx->hud_slots_view.slot_words[1] = 0;
    (*(s32 *)&pFrameCtx->hud_slots_view.slot_words[2]) = 0;
    pFrameCtx->fade_alpha = 0.0f;
    s1 = ((InGameHudCtx *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sprite_tex), void)));
    if (*((u8 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->color_ramp), void))) != 0) {
        coldtbl_gradient_range_set(100.0f, 120.0f);
    }
    s0 = ((LayerRec *)&s1->icon_tex_ids[76]);
    s3 = ((LayerRec *)&s1->icon_tex_ids[16]);
    s2 = ((LayerRec *)&s1->icon_tex_ids[46]);
    s4 = ((LayerRec *)&s1->icon_tex_ids[106]);
    col = (s32)((F5_PTR_LOAD((&wp_ctx_ptr), f32))[0x12B0 / 4] * 255.0f);
    s0->r = col;
    s0->g = col;
    s0->b = col;
    s0->r2 = col;
    s0->g2 = col;
    s0->color2_b = col;
    s3->r = col;
    s3->g = col;
    s3->b = col;
    s2->r = col;
    s2->g = col;
    s2->b = col;
    s4->r = col;
    s4->g = col;
    s4->b = col;

    {
    fadeAlphaFloat = s1->fade_alpha;
    dt = 2.0f * frame_dt;
    if (((s8 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->tex_rec_sub), void)))[0x844] != -1) {
        dt = -dt;
    }
    fadeAlphaFloat += dt;
    s1->fade_alpha = fadeAlphaFloat;
    if (fadeAlphaFloat < 0.0f) {
        alpha = 0.0f;
    } else {
        if (!(fadeAlphaFloat > 1.0f)) {
            alpha = fadeAlphaFloat;
        } else {
            alpha = 1.0f;
        }
    }
    s1->fade_alpha = alpha;

    s3->a = (u32)(s1->float_a * (1.0f - progress_gate_f) * 135.0f * alpha);
    s2->a = (u32)(s1->float_b * (1.0f - progress_gate_f) * 135.0f * s1->fade_alpha);
    s4->a = (u32)((1.0f - progress_gate_f) * 230.0f * s1->fade_alpha);
    s0->a = (u32)((1.0f - progress_gate_f) * 230.0f * s1->fade_alpha);

    w = (f32)((s16)canvas_display_mode_cfg_block.w) / 640.0f;
    s4->scale_x = w;
    h = (f32)((s16)canvas_display_mode_cfg_block.h) / 448.0f;
    s4->scale_y = h;
    s2->scale_x = w * 1.1f;
    s2->scale_y = h * 1.1f;
    s0->scale_x = w;
    s0->scale_y = h;
    s3->scale_x = w;
    s3->scale_y = h;

    state = s1->hud_pulse_state;
    if (state == 1) {
        alpha = (math_sin(time_accum_f * 13.5f) * 0.11f) + 1.0825f;
        s3->scale_x *= alpha;
        s3->scale_y *= alpha;
        s0->scale_x *= alpha;
        s0->scale_y *= alpha;
    } else if (state >= 2U) {
        alpha = (math_sin(time_accum_f * 13.5f) * 0.2f) + 1.15f;
        alpha *= 1.1f;
        s2->scale_x *= alpha;
        s2->scale_y *= alpha;
    }
    }
    if (s2->a != 0) {
        LayerRec *tmp = ((LayerRec *)pFrameCtx->hud_slots_view.s.node_head);
        F5_PTR_STORE(&pFrameCtx->hud_slots_view.s.node_head, LayerRec, s2);
        s2->next = (u32)tmp;
    }
    if (s3->a != 0) {
        LayerRec *tmp = ((LayerRec *)pFrameCtx->hud_slots_view.s.node_head);
        F5_PTR_STORE(&pFrameCtx->hud_slots_view.s.node_head, LayerRec, s3);
        s3->next = (u32)tmp;
    }
    if (s0->a != 0) {
        LayerRec *tmp = ((LayerRec *)pFrameCtx->hud_slots_view.s.node_head);
        F5_PTR_STORE(&pFrameCtx->hud_slots_view.s.node_head, LayerRec, s0);
        s0->next = (u32)tmp;
    }
    if ((s4->a != 0) && (*F5_PTR(u16, s4->tile_table) != 0xFFFF)) {
        LayerRec *tmp = ((LayerRec *)pFrameCtx->hud_slots_view.s.node_head);
        F5_PTR_STORE(&pFrameCtx->hud_slots_view.s.node_head, LayerRec, s4);
        s4->next = (u32)tmp;
    }

    hud_value_text_render(s1, pFrameCtx, s4->a);
    hud_health_endurance_update(s1, pFrameCtx);
    pickup_item_spin_render(s1, pFrameCtx);
    pickup_count_text_render(s1, pFrameCtx);

    if ((g_hud_intro_card_shown_flag == 0) && (time_accum_f < 6.0f)) {
        if (mode_cell_ptr == 0) {
            intro_card_timed_fade(s1, pFrameCtx);
        }
    }

    i = 0;
    do {
        u32 v = hud_slot_item_get(((InGameHudCtx *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sprite_tex), void))), 2);
        if ((v != 0) && (sithInventory_GetInventory(v) == 0)) {
            hud_quick_slot_assign(s1, i + 2, 0, 0, 1);
        }
        i++;
    } while (i < 3);

    if (sithCamera_bLetterboxActive == 0) {
        if (s1->hud_slots_view.slot_words[1] == 0xE) {
            if ((time_accum_f - (s1->idle_sound_stamp)) > 1.5f) {
                track_idx_stream_acquire_gate(0xCU, 1.0f);
                (s1->idle_sound_stamp) = time_accum_f;
            }
        } else {
            (s1->idle_sound_stamp) = time_accum_f;
        }
    }
}

/* --- member 26: hud_value_text_render --- */


void hud_value_text_render(InGameHudCtx *pHudCtx, InGameHudCtx *pNodeList, s32 alphaWord) {
    Rs3dLoHudSlotBarWorld *sub = F5_PTR(Rs3dLoHudSlotBarWorld, ((WorldCtx *)world_ptr)->tex_rec_sub);
    s32 id;
    f32 x, y;
    s32 alpha = alphaWord;
    if (scene_mode_progress_latch == 0) {
        s32 v = pHudCtx->hud_slots_view.slot_words[1];
        if (!(v & 0x8000)) {
            return;
        }
        id = v & 0x7FFF;
        x = 0.681f;
        y = 0.028f;
    } else {
        s32 idx = sub->cur_row;
        if (sub->row_scroll_off[idx] != 0.0f) {
            return;
        }
        if (scene_mode_progress_latch != 2 || sub->mode_idx != -1) {
            return;
        }
        x = 0.334f;
        y = 0.974f;
        id = F5_PTR(Rs3dLoSlotPair, sub->msg_slots)[sub->bar_slots[idx].slot_idx].slot_id;
        alpha = (s32)(sub->health_scale * 230.0f);
    }
    switch (id) {
    case SITHWEAPON_WHIP:
        if (!((F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->flags2U.flags2 & 0x40000000)) {
            break;
        }
    case SITHWEAPON_TOKAREV:
    case SITHWEAPON_MAUSER:
    case SITHWEAPON_SIMONOV:
    case SITHWEAPON_SUBMACHINE:
    case SITHWEAPON_SHOTGUN:
    case SITHWEAPON_BAZOOKA:
    case SITHWEAPON_GRENADE:
    case SITHWEAPON_SATCHEL:
        {
            char buf[64];
            s32 raw = sithInventory_GetInventory(id);
            s32 val;
            Rs3dLoStrNode *node;
            if (raw >= 0) {
                val = raw;
                if (val >= 100) {
                    val = 99;
                }
            } else {
                val = 0;
            }
            sprintf(buf, "%ld", val);
            text_string_layout_build(buf, x, y, pHudCtx->glyph_ctx, F5_PTR(Rs3dLoStrNode, pHudCtx->str_node), 1);
            node = F5_PTR(Rs3dLoStrNode, pHudCtx->str_node);
            node->a = alpha;
            if (alpha & 0xFF) {
                s32 c = (s32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 255.0f);
                Rs3dLoStrNode *prev;
                node->r = c;
                node->g = c;
                node->b = c;
                prev = F5_PTR(Rs3dLoStrNode, pNodeList->hud_slots_view.slot_words[1]);
                pNodeList->hud_slots_view.slot_words[1] = node;
                node->next = prev;
            }
        }
        break;
    }
}
/* --- member 27: pickup_item_spin_render --- */


void pickup_item_spin_render(InGameHudCtx *ctx, InGameHudCtx *view) {
    if (ctx->done != 0) {
        PropInstHeader *inst = F5_PTR(PropInstHeader, ctx->inst);
        WorldMeshMgr *sub68 = ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr);
        u16 id = ((u16)inst->id);
        if (sub68->bits_b[id >> 5] & (1 << (id & 0x1F))) {
            return;
        }
        if (mgr_instance_release(sub68, inst) != 0) {
            ctx->inst = (u32)(PropInstHeader *)0;
            ctx->done = 0;
            if ((u32)(ctx->item_id - 0x1B) < 0xCU) {
                if (level_treasures_found_count(mode_cell_ptr) == 10) {
                    sithSoundMixer_PlaySound(0x416, 0, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 8);
                }
                hud_treasure_count_anim_start(ctx);
            }
            return;
        }
    }

    {
        PropInstHeader *inst = F5_PTR(PropInstHeader, ctx->inst);
        if (inst != (PropInstHeader *)0 && ctx->done == 0) {
            F5Vec3fPadded buf;
            s32 item_id = ctx->item_id;
            void *mat = F5_PTR(Rs3dLoNode, inst->node84_or_entry84_array_ptr)->mat;
            PanelItemDef *tbl;
            PanelItemDef *ent;
            f32 scale;
            f32 t;
            f32 lo;
            f32 hi;
            CapLayerSlot *sub;
            Rs3dLoNode *node;

            ctx->timer += frame_dt;
            matrix_identity_init(((u8 *)&view->float_b));
            tbl = panel_texmat_menu_rows_wp_entry20_entries;
            view->flags18_u.bar_val_f32 = 40.0f;
            ent = &tbl[item_id];
            buf.x = (f32)((s16)ent->buf_x);
            buf.y = (f32)((s16)ent->buf_y);
            buf.z = (f32)((s16)ent->tex_idx);
            rs3d_forward_then_zero_trio(mat, &buf);

            scale = ent->scale * 0.4f;
            t = (ctx->timer < 0.0f) ? 0.0f : (ctx->timer * 2.0f);
            if ((ctx->played_sfx == 0) & (t > 0.0f)) {
                sithSoundMixer_PlaySound(0x16F, 0, 0, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 8);
                ctx->played_sfx = 1;
            }
            if (t > 1.0f) {
                t = 1.0f;
                ctx->done = 1;
            }
            t = math_ease_in_out_quad(1.0f - t);
            dl_instance_set_alpha(inst, (u32)(t * 255.0f));
            t = (t * 2.0f - 1.0f) * 0.475f;
            matrix_scale_mul(mat, scale, scale, scale);
            sincos_rotate_buffer_scaled(mat, 90.0f);
            rot_matrix_angle_neg_call(mat, time_accum_f * 350.0f);
            vec3_add_inplace(mat, t, 0.35f, 1.5f);

            node = F5_PTR(Rs3dLoNode, inst->node84_or_entry84_array_ptr);
            node->next = (u32)(F5_PTR_LOAD(&view->fade_alpha, Rs3dLoNode));
            F5_PTR_STORE(&view->fade_alpha, Rs3dLoNode, node);
            sub = ((CapLayerSlot *)&ctx->cap_slot[0]);
            sub->rgba[3] = 0x81;
            lo = t - 0.35f;
            hi = t + 0.35f;
            ndc_rect_to_pixels(
                sub,
                (lo < -1.0f) ? -1.0f : lo,
                0.4f,
                (hi > 1.0f) ? 1.0f : hi,
                0.9f
            );
            dl_append_rect_arg_a_set(0);
            dl_append_rect_arg_b_set(1);
            dl_clear_pass_enable_set(1);
            dl_ushort_table_ptr_set(sub);
        }
    }
}
/* --- member 28: hud_expired_slots_clear_bind --- */


static __inline__ s32 hud_quick_slot_assign_inline(InGameHudCtx *hud, s32 idx, u32 key, u8 *found_ptr, u8 do_commit) {
    u32 slot_i;

    if ((hud->hud_slots_view.slot_words[idx] & 0x7FFF) == key) {
        if (found_ptr != NULL) {
            *found_ptr = 0;
        }
        return 0;
    }
    slot_i = 2;
    while (slot_i < 5) {
        if ((hud->hud_slots_view.slot_words[slot_i] & 0x7FFF) == key && key != 0) {
            break;
        }
        slot_i++;
    }
    if (found_ptr != NULL) {
        *found_ptr = 1;
    }
    if (slot_i < 5) {
        if (do_commit != 0) {
            hud->hud_slots_view.slot_words[slot_i] = hud->hud_slots_view.slot_words[idx];
        }
        if (found_ptr != NULL) {
            *found_ptr = 0;
        }
    }
    if (do_commit != 0) {
        hud->hud_slots_view.slot_words[idx] = key | 0x8000;
        hud_icon_texture_bind(hud);
    }
    return 1;
}

void hud_expired_slots_clear_bind(InGameHudCtx *hud) {
    s32 i;

    for (i = 0; i < 3; i++) {
        u32 idx = i + 2;
        if (sithInventory_GetInventory(hud->hud_slots_view.slot_words[idx] & 0x7FFF) == 0) {
            hud_quick_slot_assign_inline(hud, idx, 0, NULL, 1);
        }
    }
}
/* --- member 29: hud_icon_texture_bind --- */


void hud_icon_texture_bind(InGameHudCtx *pHudCtx) {
    char buf[0x40];
    u32 cnt;
    s32 idx;
    u16 *baseXyPtr;
    s16 *slotXyPtr;
    u16 *slotTexPtr;

    idx = 1;
    cnt = 4;
    baseXyPtr = pHudCtx->base_xy;
    slotXyPtr = pHudCtx->slot_xy;
    slotTexPtr = pHudCtx->slot_tex;
    do {
        s32 val = pHudCtx->hud_slots_view.slot_words[idx];
        if (val & 0x8000) {
            s32 n = val & 0x7FFF;
            u8 flag = pHudCtx->flags18_u.bytes[idx];
            s32 off;
            u16 *tbl;
            u16 *entry;
            u16 v;
            if ((pHudCtx->icon_bind_flag != 0) && (n != 7)) {
                flag = 1;
            }
            off = n << 1;
            tbl = pHudCtx->flagged_tex_ids;
            if (n != 0) {
                sprintf(buf, "i_%02d", n);
                texmat_link_consumer_c(buf, ((u16 *)((u8 *)tbl + off))[0], pHudCtx->icon_tex_bufs[cnt - 4]);
            }
            entry = &tbl[n];
            slotTexPtr[&((InGameHudCtx *)0)->slot_tex_raw[0] - &((InGameHudCtx *)0)->slot_tex[0]] = *entry;
            v = *entry;
            if (flag != 0) {
                v |= 0x4000;
            }
            ((u16 *)pHudCtx->slot_tex)[cnt - 4] = v;
            slotXyPtr[-1] = (s16)(baseXyPtr[-1] + (s8)hud_icon_texture_bind_table[off]);
            slotXyPtr[0] = (s16)(baseXyPtr[0] + (s8)g_hud_item_icon_y_offsets[off]);
        } else {
            s32 n = val & 0x7FFF;
            u16 *tbl = pHudCtx->icon_tex_ids;
            s32 off;
            u16 *entry;
            if (n != 0) {
                sprintf(buf, "a_%d", n);
                texmat_link_consumer_c(buf, ((u16 *)((u8 *)tbl + (n << 1)))[0], pHudCtx->icon_tex_bufs[cnt - 4]);
            }
            off = n << 1;
            entry = &tbl[n];
            slotTexPtr[&((InGameHudCtx *)0)->slot_tex_raw[0] - &((InGameHudCtx *)0)->slot_tex[0]] = *entry;
            *slotTexPtr = *entry;
            slotXyPtr[-1] = (s16)(baseXyPtr[-1] + (s8)hud_icon_texture_bind_table_first[off]);
            slotXyPtr[0] = (s16)(baseXyPtr[0] + (s8)hud_icon_texture_bind_table_second[off]);
        }
        slotXyPtr += 2;
        slotTexPtr += 1;
        cnt++;
        idx++;
        baseXyPtr += 2;
    } while (cnt < 8U);
}
/* --- member 30: hud_texdesc_scale_init --- */


void hud_texdesc_scale_init(InGameHudCtx *pHudObj) {
    Rs3dLoHudTexScaleSlot *s;
    Rs3dLoHudTexScaleSlot *s204;
    Rs3dLoHudTexScaleSlot *s240;

    pHudObj->tex_hr = tex_desc_load_register("h_r", "h_ra", 0);
    pHudObj->health_tex = tex_desc_load_register("h_w", 0, 0x20000000);
    pHudObj->tex_hs = tex_desc_load_register("h_s", 0, 0x20000000) | 0x4000;
    pHudObj->tex_hm = tex_desc_load_register("h_m", 0, 0);
    pHudObj->tex_hb = tex_desc_load_register("h_b", "h_ra2", 0);
    pHudObj->tex_ha = tex_desc_load_register("h_a", 0, 0);
    pHudObj->endur_tex = tex_desc_load_register("h_i", 0, 0x20000000);

    s = ((Rs3dLoHudTexScaleSlot *)&pHudObj->layers[0]);
    s->w = 2;
    s->h = 1;
    s->tex_ids = (u32)(&pHudObj->tex_hr);
    s->coords = (u32)(&pHudObj->layer_coords[0]);
    s->flags = 0x1851;
    s->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * -0.366f;
    s->scale_x = (f32)((s16)canvas_display_mode_cfg_block.w) / 640.0f;
    s->scale_y = (f32)((s16)canvas_display_mode_cfg_block.h) / 448.0f;
    s->r = 0x78;
    s->g = 0x64;
    s->b = 0x3C;
    s->a = 0xFF;
    s->r2 = 0xFF;
    s->g2 = 0xFF;
    s->b2 = 0xFF;
    s->a2 = 0xFF;

    s = ((Rs3dLoHudTexScaleSlot *)&pHudObj->layers[1]);
    s->h = 1;
    s->w = 1;
    s->tex_ids = (u32)(&pHudObj->tex_hm);
    s->coords = (u32)(&pHudObj->layer_coords[4]);
    s->flags = 0x1013;
    s->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * -0.366f;
    s->scale_x = ((f32)((s16)canvas_display_mode_cfg_block.w) / 640.0f) * 1.46f;
    s->scale_y = ((f32)((s16)canvas_display_mode_cfg_block.h) / 448.0f) * 1.46f;
    s->r = 0xFF;
    s->g = 0xFF;
    s->b = 0xFF;
    s->a = 0xFF;
    s204 = s;

    s = ((Rs3dLoHudTexScaleSlot *)&pHudObj->layers[2]);
    c_memcpy(s, s204, 0x3C);
    s->tex_ids = (u32)((s16 *)&pHudObj->health_tex);
#ifdef PC_PORT
    s->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * (-0.366f - (1.0f / 640.0f));
#else
    s->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * -0.3675f;
#endif
    s->scale_x = ((f32)((s16)canvas_display_mode_cfg_block.w) / 640.0f) * 1.35f;
    s->scale_y = ((f32)((s16)canvas_display_mode_cfg_block.h) / 448.0f) * 1.3475f;
    s240 = s;
    pHudObj->layers[0].pos_y = (f32)((s16)canvas_display_mode_cfg_block.h) * 0.367f * 0.995313f;
    s204->pos_y = (f32)((s16)canvas_display_mode_cfg_block.h) * 0.367f * 0.995313f;
#ifdef PC_PORT
    s240->pos_y = (f32)((s16)canvas_display_mode_cfg_block.h) * 0.367f * 0.995313f;
#else
    s240->pos_y = (f32)((s16)canvas_display_mode_cfg_block.h) * 0.364756f * 0.995313f;
#endif

    s = ((Rs3dLoHudTexScaleSlot *)&pHudObj->layers[3]);
    s->w = 1;
    s->h = 1;
    s->tex_ids = (u32)(&pHudObj->tex_hb);
    s->coords = (u32)(&pHudObj->layer_coords[6]);
    s->flags = 0x13;
    s->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * 0.366f;
    s->pos_y = (f32)((s16)canvas_display_mode_cfg_block.h) * 0.367f;
    s->scale_x = (f32)((s16)canvas_display_mode_cfg_block.w) / 640.0f;
    s->scale_y = (f32)((s16)canvas_display_mode_cfg_block.h) / 448.0f;

    s = ((Rs3dLoHudTexScaleSlot *)&pHudObj->layers[4]);
    c_memcpy(s, s240, 0x3C);
    s->flags = 0x13;
    s->tex_ids = (u32)((s16 *)&pHudObj->endur_tex);
#ifdef PC_PORT
    s->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * (0.366f - (1.0f / 640.0f));
    s->pos_y = (f32)((s16)canvas_display_mode_cfg_block.h) * 0.367f;
#else
    s->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * 0.3645f;
    s->pos_y = (f32)((s16)canvas_display_mode_cfg_block.h) * 0.3649f;
#endif
    s->scale_x = ((f32)((s16)canvas_display_mode_cfg_block.w) / 640.0f) * 1.45f;
    s->scale_y = ((f32)((s16)canvas_display_mode_cfg_block.h) / 448.0f) * 1.38f;

    s = ((Rs3dLoHudTexScaleSlot *)&pHudObj->layers[5]);
    c_memcpy(s, s204, 0x3C);
    s->flags = 0x13;
    s->tex_ids = (u32)(&pHudObj->tex_ha);
    s->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * 0.366f;

    pHudObj->layer_coords[0] = -0x21;
    pHudObj->layer_coords[1] = -0x20;
    pHudObj->layer_coords[2] = -0x14;
    pHudObj->layer_coords[3] = -0x10;
    pHudObj->layer_coords[4] = -0x10;
    pHudObj->layer_coords[5] = -0x10;
    pHudObj->layer_coords[6] = -0x21;
    pHudObj->layer_coords[7] = -0x20;
    pHudObj->prev_health = -1;
    pHudObj->prev_endur = -1;
    pHudObj->hp_timer = 5.0f;
}
/* --- member 31: hud_health_endurance_update --- */


void hud_health_endurance_update(InGameHudCtx *pHudCtx, void *pHudRenderCtx) {
    u8 color[0x40];
    SithThing *act = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    Rs3dLoHudHealthUpdateSub *sub = ((Rs3dLoHudHealthUpdateSub *)&act->flags2U.flags2);
    f32 hp = sub->health;
    s8 state = sub->cur_weapon_id;
    s32 val;
    s32 underwater;
    s32 special1;
    s32 special2;

    if (hp != pHudCtx->prev_hp) {
        pHudCtx->prev_hp = hp;
        pHudCtx->hp_timer = 5.0f;
    }
    if (pHudCtx->hp_timer > 0.0f) {
        pHudCtx->hp_timer -= frame_dt;
        if (pHudCtx->hp_timer < 0.0f) {
            pHudCtx->hp_timer = 0.0f;
        }
    }

    switch (scene_mode_progress_latch) {
        case SCENE_PAUSE_STATE_GAMEPLAY:
            if (pHudCtx->health_scale < 0.5f) {
                pHudCtx->health_scale += frame_dt;
            } else if (state != 0 || pHudCtx->hp_timer > 0.0f || (sub->flags_u32 & 0x2000)) {
                pHudCtx->health_scale += frame_dt;
                if (pHudCtx->health_scale > 0.975f) {
                    pHudCtx->health_scale = 0.975f;
                }
            } else {
                pHudCtx->health_scale -= frame_dt * 0.35f;
                if (pHudCtx->health_scale < 0.5f) {
                    pHudCtx->health_scale = 0.5f;
                }
            }
            break;
        case SCENE_PAUSE_STATE_ENTERING_MENU:
            pHudCtx->health_scale -= frame_dt * 6.5f;
            if (pHudCtx->health_scale < 0.0f) {
                pHudCtx->health_scale = 0.0f;
            }
            break;
        case SCENE_PAUSE_STATE_IN_MENU:
            pHudCtx->health_scale = ((HudCtx *)((WorldCtx *)world_ptr)->tex_rec_sub)->health_scale_flt * 0.975f;
            break;
    }

    pHudCtx->health_scale *= pHudCtx->fade_alpha;
    if (pHudCtx->health_scale > 0.0f) {
        if (sub->max_health <= 0.0f) {
            val = 0;
        } else {
            val = (s32)((sub->health * 1000.0f) / sub->max_health);
        }
        val = (val < 0) ? 0 : ((val > 1000) ? 1000 : val);
        hud_health_bar_nodes_render(pHudCtx, pHudRenderCtx, val, pHudCtx->health_scale, act);
    }

    underwater = 0;
    if (F5_PTR(u16, act->inSector.pInSector) != NULL && (*F5_PTR(u16, act->inSector.pInSector) & 2) && !(act->flagsU.flags & 0x200)) {
        underwater = 1;
    }
    special1 = 0;
    if ((act->flags3U.flags3 & 0x02000000) || act->moveStatusU.moveStatus == 0x46 || act->moveStatusU.moveStatus == 0x47 || act->moveStatusU.moveStatus == 0x48 || act->moveStatusU.moveStatus == 0x49) {
        special1 = 1;
    }
    special2 = 0;
    if (mode_cell_ptr == 0xF || (u32)(state - 0xE) < 5U) {
        special2 = 1;
    }

    switch (scene_mode_progress_latch) {
        case SCENE_PAUSE_STATE_GAMEPLAY:
            if (sithCamera_bLetterboxActive == 0) {
                if (underwater || special1 || special2) {
                    f32 cap = 0.75f;
                    pHudCtx->endur_scale += frame_dt;
                    if (special1 && sub->endurance == 0.0f) {
                        cap = 0.5f;
                    }
                    if (special2 && float_ramp_f <= 0.0f) {
                        cap = 0.5f;
                    }
                    if (pHudCtx->endur_scale > cap) {
                        pHudCtx->endur_scale = cap;
                    }
                } else {
                    pHudCtx->endur_scale -= frame_dt * 0.35f;
                    if (pHudCtx->endur_scale < 0.0f) {
                        pHudCtx->endur_scale = 0.0f;
                    }
                }
            }
            break;
        case SCENE_PAUSE_STATE_ENTERING_MENU:
            pHudCtx->endur_scale -= frame_dt * 6.5f;
            if (pHudCtx->endur_scale < 0.0f) {
                pHudCtx->endur_scale = 0.0f;
            }
            break;
    }

    pHudCtx->endur_scale *= pHudCtx->fade_alpha;
    if (pHudCtx->endur_scale > 0.0f) {
        val = 1000 - pHudCtx->prev_endur;
        if (underwater) {
            val = (s32)((sub->endurance * 1000.0f) / 60000.0f);
            color[0] = 0x60;
            color[1] = 0x80;
            color[2] = 0xFF;
        } else if (special1) {
            val = (s32)((sub->endurance * 1000.0f) / 100000.0f);
            color[0] = 0xF0;
            color[1] = 0x90;
            color[2] = 0x20;
        } else if (special2) {
            val = (s32)((float_ramp_f * 1000.0f) / 180.0f);
            color[0] = 0xF0;
            color[1] = 0x20;
            color[2] = 0x70;
        }
        val = (val < 0) ? 0 : ((val > 1000) ? 1000 : val);
        hud_endurance_bar_nodes_render(pHudCtx, pHudRenderCtx, 1000 - val, pHudCtx->endur_scale, color);
    }
}
/* --- member 32: hud_endurance_bar_nodes_render --- */


void hud_endurance_bar_nodes_render(InGameHudCtx *pHudObj, InGameHudCtx *pBarNodeList, s32 enduranceValWord, f32 alphaScaleFloat, s32 paletteModeWord) {
    s32 c = (s32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 255.0f);
    f32 a = alphaScaleFloat * (1.0f - progress_gate_f);
    Rs3dLoHudEnduranceNode *n;
    Rs3dLoHudEnduranceNode *prev;
    if (enduranceValWord != pHudObj->prev_endur) {
        hud_bar_palette_build(pHudObj, pHudObj->endur_tex, enduranceValWord, 1, F5_PTR(void, paletteModeWord));
        pHudObj->prev_endur = enduranceValWord;
    }
    n = ((Rs3dLoHudEnduranceNode *)&pHudObj->layers[4]);
    n->r = c;
    n->g = c;
    n->b = c;
    n->a = (u32)(a * 150.0f);
    prev = F5_PTR_IDX_LOAD(pBarNodeList, 2, Rs3dLoHudEnduranceNode);
    F5_PTR_IDX_STORE(pBarNodeList, 2, Rs3dLoHudEnduranceNode, n);
    n->next = (u32)prev;

    n = ((Rs3dLoHudEnduranceNode *)&pHudObj->layers[3]);
    n->r = (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 120.0f);
    n->g = (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 100.0f);
    n->b = (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 60.0f);
    n->a = (u32)(a * 235.0f);
    prev = F5_PTR_LOAD(&pBarNodeList->hud_slots_view.s.node_head, Rs3dLoHudEnduranceNode);
    F5_PTR_STORE(&pBarNodeList->hud_slots_view.s.node_head, Rs3dLoHudEnduranceNode, n);
    n->next = (u32)prev;

    n = ((Rs3dLoHudEnduranceNode *)&pHudObj->layers[5]);
    n->r = c;
    n->g = c;
    n->b = c;
    n->a = (u32)(a * 210.0f);
    prev = F5_PTR_LOAD(&pBarNodeList->hud_slots_view.s.node_head, Rs3dLoHudEnduranceNode);
    F5_PTR_STORE(&pBarNodeList->hud_slots_view.s.node_head, Rs3dLoHudEnduranceNode, n);
    n->next = (u32)prev;
}

/* --- member 33: hud_health_bar_nodes_render --- */


void hud_health_bar_nodes_render(InGameHudCtx *pHudCtx, InGameHudCtx *pNodeList, s32 healthLevelWord, f32 barScaleFloat, SithThing *pHealthState) {
    s32 c = (s32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 255.0f);
    f32 scale = barScaleFloat * (1.0f - progress_gate_f);
    Rs3dLoHudHealthNode *n;
    f32 f;
    f32 mul;

    n = ((Rs3dLoHudHealthNode *)&pHudCtx->layers[1]);
    n->r = c;
    n->g = c;
    n->b = c;
    n->a = (u8)(u32)(scale * 180.0f);
    {
        Rs3dLoHudHealthNode *prev = F5_PTR(Rs3dLoHudHealthNode, pNodeList->hud_slots_view.slot_words[2]);
        F5_PTR_STORE(&pNodeList->hud_slots_view.slot_words[2], Rs3dLoHudHealthNode, n);
        n->next = prev;
    }
    n = ((Rs3dLoHudHealthNode *)&pHudCtx->layers[2]);
    n->r = c;
    n->g = c;
    n->b = c;
    n->a = (u8)(u32)(scale * 130.0f);
    {
        Rs3dLoHudHealthNode *prev = F5_PTR(Rs3dLoHudHealthNode, pNodeList->hud_slots_view.slot_words[2]);
        F5_PTR_STORE(&pNodeList->hud_slots_view.slot_words[2], Rs3dLoHudHealthNode, n);
        n->next = prev;
    }
    if (healthLevelWord != pHudCtx->prev_health) {
        hud_bar_palette_build(pHudCtx, pHudCtx->health_tex, healthLevelWord, 0, 0);
        pHudCtx->prev_health = healthLevelWord;
    }
    n = ((Rs3dLoHudHealthNode *)&pHudCtx->layers[0]);
    if (pHealthState->flags2U.flags2 & 0x2000) {
        n->pulse_alpha = (u8)(u32)(((math_sin(time_accum_f * 5.0f) * 127.0f) + 128.0f) * scale);
        n->seg_count = 2;
    } else {
        n->seg_count = 1;
    }
    {
        f = pHudCtx->hp_timer - 4.2f;
        if (f > 0.0f) {
            mul = f * 0.5f + 1.0f;
        } else {
            mul = 1.0f;
        }
        f = mul * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale;
    }
    n->r = (u8)(u32)(f * 120.0f);
    n->g = (u8)(u32)(f * 100.0f);
    n->b = (u8)(u32)(f * 60.0f);
    n->a = (u8)(u32)(scale * 200.0f);
    {
        Rs3dLoHudHealthNode *prev = F5_PTR(Rs3dLoHudHealthNode, pNodeList->hud_slots_view.slot_words[2]);
        F5_PTR_STORE(&pNodeList->hud_slots_view.slot_words[2], Rs3dLoHudHealthNode, n);
        n->next = prev;
    }
}
/* --- member 34: hud_bar_palette_build --- */


void hud_bar_palette_build(s32 unusedHudCtxPtrArg, s32 texIdWord, u32 fillLevelWord, u8 useCustomColorByte, u8 *pRgbBytes) {
    u16 palPairArr[32];
    s32 r, g, b, r2, g2, b2;
    s32 thresh;
    s32 flag2;
    u16 *pal;
    s32 i;
    pal = texmat_link_consumer_b(texIdWord & 0xFFFF);
    flag2 = 1;
    if (useCustomColorByte != 0) {
        r = pRgbBytes[0];
        g = pRgbBytes[1];
        b = pRgbBytes[2];
        flag2 = 0;
        r2 = r;
        g2 = g;
        b2 = b;
        thresh = (s32)((f32)fillLevelWord * 0.255f);
    } else {
        f32 v = (f32)fillLevelWord * 0.766f;
        r = 0x10;
        if (v >= 511.0f) {
            g = 0xD0;
            b = 0x20;
            r2 = 0xFF;
            g2 = 0xC0;
            b2 = 0x10;
            thresh = (s32)(v - 510.0f);
        } else if (v >= 256.0f) {
            r = 0xFF;
            g = 0xC0;
            b = 0x10;
            r2 = 0xA0;
            g2 = 0x10;
            b2 = 0x10;
            thresh = (s32)(v - 255.0f);
        } else if (v >= 1.0f) {
            r = 0xA0;
            g = 0x10;
            b = 0x10;
            r2 = 0;
            g2 = 0;
            b2 = 0;
            thresh = (s32)v;
        } else {
            r = 0;
            g = 0;
            b = 0;
            r2 = 0;
            g2 = 0;
            b2 = 0;
            thresh = 0;
        }
    }
#ifdef PC_PORT
    palPairArr[0] = __builtin_bswap16((u16)(((r << 8) & ~0x7FF) | ((g * 8) & 0x7C0) | ((b >> 2) & 0x3E) | 1));
    palPairArr[1] = __builtin_bswap16((u16)(((r2 << 8) & ~0x7FF) | ((g2 * 8) & 0x7C0) | ((b2 >> 2) & 0x3E) | flag2));
    for (i = 1; i < 0x100; i++) {
        pal[i] = palPairArr[thresh < i];
    }
    pal[0] = __builtin_bswap16((u16)((((r >> 2) << 8) & 0x3800) | (((g >> 2) * 8) & 0x7C0) | ((b >> 4) & 0x3E)));
#else
    palPairArr[0] = ((r << 8) & ~0x7FF) | ((g * 8) & 0x7C0) | ((b >> 2) & 0x3E) | 1;
    palPairArr[1] = ((r2 << 8) & ~0x7FF) | ((g2 * 8) & 0x7C0) | ((b2 >> 2) & 0x3E) | flag2;
    for (i = 1; i < 0x100; i++) {
        pal[i] = palPairArr[thresh < i];
    }
    pal[0] = (((r >> 2) << 8) & 0x3800) | (((g >> 2) * 8) & 0x7C0) | ((b >> 4) & 0x3E);
#endif
}

/* --- member 35: pickup_count_text_render --- */


void pickup_count_text_render(InGameHudCtx *pPickupCtx, InGameHudCtx *pNodeList) {
    char buf[64];
    PropInstHeader *inst;

    if (pPickupCtx->pickup_done != 0) {
        PropInstHeader *f364 = F5_PTR(Rs3dLoPickupCountInst, pPickupCtx->pickup_inst);
        s32 idx = ((u16)f364->id);
        WorldMeshMgr *f68 = ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr);
        if (f68->bits_b[idx >> 5] & (1 << (idx & 0x1F))) {
            return;
        }
        if (mgr_instance_release((u8 *)f68, f364) != 0) {
            pPickupCtx->pickup_inst = 0;
            pPickupCtx->pickup_done = 0;
            return;
        }
    }
    inst = F5_PTR(Rs3dLoPickupCountInst, pPickupCtx->pickup_inst);
    if (inst != 0 && pPickupCtx->pickup_done == 0) {
        u16 f8 = ((u16)inst->id);
        if (((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr)->bits_a[f8 >> 5] & (1 << (f8 & 0x1F))) {
            u8 state = pPickupCtx->pickup_state;
            u8 *mat;
            f32 s;
            f32 sc;
            u8 *sub;

            pPickupCtx->elapsed_t += frame_dt;
            switch (state) {
            case PICKUP_POPUP_ICON_FADE_IN:
                {
                    f32 t = pPickupCtx->inst_t + frame_dt * 3.0f;
                    pPickupCtx->inst_t = t;
                    if (t > 1.0f) {
                        pPickupCtx->inst_t = 1.0f;
                        pPickupCtx->text_t = 0.0f;
                        pPickupCtx->pickup_state = 1;
                        sprintf(buf, "%ld", total_treasure_points_calc());
                        text_string_layout_build(buf, 0.0f, 0.0f, pPickupCtx->glyph_ctx, F5_PTR(Rs3dLoPickupCountNode, pPickupCtx->pickup_node), 1);
                    }
                }
                break;
            case PICKUP_POPUP_TEXT_FLOAT_FADE:
                {
                    f32 t = pPickupCtx->text_t + frame_dt * 1.75f;
                    s32 a;
                    LayerRec *node;
                    pPickupCtx->text_t = t;
                    if (t > 2.8f) {
                        f32 d = pPickupCtx->inst_t - frame_dt * 3.0f;
                        pPickupCtx->inst_t = d;
                        if (d < 0.0f) {
                            pPickupCtx->inst_t = 0.0f;
                            pPickupCtx->pickup_done = state;
                        }
                    }
                    if (pPickupCtx->text_t > 2.0f) {
                        s32 v = (s32)((1.0f - (pPickupCtx->text_t - 2.0f)) * 255.0f);
                        a = (v < 0) ? 0 : v;
                    } else {
                        a = 0xFF;
                    }
                    node = F5_PTR(Rs3dLoPickupCountNode, pPickupCtx->pickup_node);
                    node->pos_x = (f32)((s16)canvas_display_mode_cfg_block.w) * 0.268f;
                    node->pos_y = (f32)((s16)canvas_display_mode_cfg_block.h) * (0.723f - pPickupCtx->text_t * 0.04f);
                    node->r = (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 255.0f);
                    node->g = (u32)((f32)a * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale);
                    node->b = (u32)((f32)a * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale);
                    node->a = a;
                    {
                        LayerRec *prev = F5_PTR(LayerRec, pNodeList->hud_slots_view.slot_words[1]);
                        pNodeList->hud_slots_view.slot_words[1] = node;
                        F5_PTR_STORE(&node->next, LayerRec, prev);
                    }
                }
                break;
            }
            mat = &F5_PTR(u8, inst->node84_or_entry84_array_ptr)[0x10];
            s = math_sin(pPickupCtx->elapsed_t * 4.5f) * 0.05f + 0.3f;
            sc = s * (math_ease_in_out_quad(pPickupCtx->inst_t) * 0.75f + 0.25f);
            matrix_scale_init(mat, sc, sc, sc);
            sincos_rotate_buffer_scaled(mat, 90.0f);
            rot_matrix_angle_neg_call(mat, 180.0f);
            vec3_add_inplace(mat, -0.577f, 0.377f, 1.5f);
            dl_instance_set_alpha(inst, (s32)(pPickupCtx->inst_t * 255.0f));
            {
                F5_PTR_CELL(InGameHudCtx) *node = (F5_PTR_CELL(InGameHudCtx) *)F5_PTR(u8, inst->node84_or_entry84_array_ptr);
                F5_PTR_STORE(node, InGameHudCtx, (F5_PTR_LOAD(&pNodeList->fade_alpha, InGameHudCtx)));
                F5_PTR_STORE(&pNodeList->fade_alpha, InGameHudCtx, (InGameHudCtx *)node);
            }
            sub = pPickupCtx->cap_slot;
            sub[0xB] = 0x81;
            ndc_rect_to_pixels(sub, -0.875f, 0.6f, -0.625f, 0.85f);
            dl_append_rect_arg_a_set(0);
            dl_append_rect_arg_b_set(1);
            dl_clear_pass_enable_set(1);
            dl_ushort_table_ptr_set(sub);
            pNodeList->flags18_u.bar_val_f32 = 40.0f;
            matrix_identity_init(((u8 *)&pNodeList->float_b));
        }
    }
}
/* --- member 36: intro_card_timed_fade --- */
/* @rodata_f32 0x3f800000=fade_fade_level 0x40a00000=kRodata_intro_card_timed_fade_5_f32 0x43550000=kRodata_intro_card_timed_fade_213_f32 0x43650000=kRodata_intro_card_timed_fade_229_f32 0x43750000=kRodata_intro_card_timed_fade_245_f32 0x437f0000=kRodata_intro_card_timed_fade_255_f32 0x4f000000=kIntroCardTimedFade_UintToFloatBias,kRodata_intro_card_timed_fade_two31_f32,kRodata_intro_card_timed_fade_two31_f32_b,kRodata_intro_card_timed_fade_two31_f32_c */

void intro_card_timed_fade(InGameHudCtx *pIntroCtx, void *pCardListHead) {
    f32 blueChannelFloat;
    f32 alphaByteFloat;
    f32 fadeAlpha;
    s32 blueByte;
    TextObjExt *pIntroCardRec;
    void *pDisplacedHead;

    if (pIntroCtx->intro_card_active != 0) {
        pIntroCardRec = F5_PTR_LOAD(&pIntroCtx->intro_card_rec, TextObjExt);
        pIntroCardRec->shadow_alpha = 0xE6;
        fadeAlpha = 1.0f;
        if (!(time_accum_f < 5.0f)) {
            fadeAlpha = 1.0f - (time_accum_f - 5.0f);
        }
        pIntroCardRec->r = (u8)(u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 245.0f);
        pIntroCardRec->g = (u8)(u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 229.0f);
        blueChannelFloat = F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 213.0f;
        blueByte = (u32)blueChannelFloat;
        alphaByteFloat = fadeAlpha * 255.0f;
        pIntroCardRec->b = (u8)blueByte;
        pIntroCardRec->a = (u8)(u32)alphaByteFloat;
        pDisplacedHead = F5_PTR_LOAD(((s8 *)(pCardListHead) + (8)), void);
        F5_PTR_STORE(((s8 *)(pCardListHead) + (8)), void, pIntroCardRec);
        F5_PTR_STORE(&pIntroCardRec->next, void, pDisplacedHead);
    }
}

/* --- member 37: hud_action_mode_set --- */


u8 hud_action_mode_set(InGameHudCtx *actionObjPtr, s32 actionCodeArg, s32 actionStateCodeArg)
{
  if (actionCodeArg == -1)
  {
    actionObjPtr->hud_pulse_state = 0;
    hud_slot_item_set(actionObjPtr, 1, 0);
    return 0;
  }
  if ((actionStateCodeArg == 0x84) || (actionStateCodeArg == 0x7D) || (actionStateCodeArg == 0x7F))
  {
    actionObjPtr->hud_pulse_state = 3;
    hud_slot_item_set(actionObjPtr, 1, 0xA);
  }
  else
  {
    actionObjPtr->hud_pulse_state = (((u32)(actionCodeArg - 1)) < 0x18U) ? 1 : 2;
    hud_slot_item_set(actionObjPtr, 1, (actionObjPtr->hud_pulse_state == 2) * 2);
  }
  return actionObjPtr->hud_pulse_state;
}

/* --- member 38: hud_pickup_anim_start --- */
/* @rodata_f32 0xbfc00000=kRodata_five_slot_ctx_instance_lazy_create_neg_1p5_f32 */


void hud_pickup_anim_start(void *fiveSlotCtxPtrWord, s32 ctxField1a8Value, s32 instanceKindWord) {
    if ((F5_PTR(void, ((InGameHudCtx *)(fiveSlotCtxPtrWord))->pickup_inst) == 0) && (F5_PTR(void, ((InGameHudCtx *)(fiveSlotCtxPtrWord))->inst) == 0)) {
        ((InGameHudCtx *)(fiveSlotCtxPtrWord))->played_sfx = 0;
        ((InGameHudCtx *)(fiveSlotCtxPtrWord))->done = 0;
        ((InGameHudCtx *)(fiveSlotCtxPtrWord))->item_id = ctxField1a8Value;
        ((InGameHudCtx *)(fiveSlotCtxPtrWord))->timer = (f32) (-1.5f);
        ((InGameHudCtx *)(fiveSlotCtxPtrWord))->inst = F5_PTR(void, dl_instance_create(0, F5_PTR(void, ((WorldCtx *)(world_ptr))->mesh_mgr), instanceKindWord & 0xFFFF));
    }
}

/* --- member 39: hud_treasure_count_anim_start --- */


void hud_treasure_count_anim_start(void *pickupCtxPtr) {
    if (((s32)((InGameHudCtx *)(pickupCtxPtr))->pickup_inst == 0) && ((s32)((InGameHudCtx *)(pickupCtxPtr))->inst == 0)) {
        f32 z;
        ((InGameHudCtx *)(pickupCtxPtr))->pickup_state = 0;
        ((InGameHudCtx *)(pickupCtxPtr))->pickup_done = 0;
        z = 0.0f;
        ((InGameHudCtx *)(pickupCtxPtr))->inst_t = z;
        ((InGameHudCtx *)(pickupCtxPtr))->elapsed_t = z;
        ((InGameHudCtx *)(pickupCtxPtr))->pickup_inst = F5_PTR(void, dl_instance_create(
            0,
            F5_PTR(void, ((WorldCtx *)(world_ptr))->mesh_mgr),
            F5_PTR(HudMsgSlot, ((HudCtx *)((WorldCtx *)(world_ptr))->tex_rec_sub)->msg_slots)[125].dl_id
        ));
    }
}

/* --- member 40: hud_icons_dim_flag_set_bind --- */

void hud_icons_dim_flag_set_bind(InGameHudCtx *obj_ptr,u8 byte_val)

{
  obj_ptr->icon_bind_flag = byte_val;
  hud_icon_texture_bind(obj_ptr);
  return;
}

/* --- member 41: hud_quick_slot_assign --- */

s32 hud_quick_slot_assign(InGameHudCtx *obj, s32 idx, u32 key, u8 *found_ptr, u8 do_commit) {
    u32 i;
    if ((obj->hud_slots_view.slot_words[idx] & 0x7FFF) == key) {
        if (found_ptr != NULL) {
            *found_ptr = 0;
        }
        return 0;
    }
    i = 2;
    while (i < 5) {
        if ((obj->hud_slots_view.slot_words[i] & 0x7FFF) == key && key != 0) {
            break;
        }
        i++;
    }
    if (found_ptr != NULL) {
        *found_ptr = 1;
    }
    if (i < 5) {
        if (do_commit != 0) {
            obj->hud_slots_view.slot_words[i] = obj->hud_slots_view.slot_words[idx];
        }
        if (found_ptr != NULL) {
            *found_ptr = 0;
        }
    }
    if (do_commit != 0) {
        obj->hud_slots_view.slot_words[idx] = key | 0x8000;
        hud_icon_texture_bind(obj);
    }
    return 1;
}
/* --- member 42: hud_slot_item_set --- */

void hud_slot_item_set(InGameHudCtx *obj, s32 idx, s32 val) {
    if ((u16)val == 0x8032) {
        val = 0;
    }
    if (obj->hud_slots_view.slot_words[idx] != val) {
        if ((g_game_options_flags & 2) && val != 0) {
            sithSoundMixer_PlaySound(0x16D, 0, 0, 0.2f, 0, 0, 0, 0, 0);
        }
        obj->hud_slots_view.slot_words[idx] = val;
        hud_icon_texture_bind(obj);
    }
}
/* --- member 43: hud_slot_item_get --- */

u32 hud_slot_item_get(InGameHudCtx *obj, s32 i_index)
{
  return (u32)obj->hud_slots_view.slot_words[i_index] & 0x7fff;
}

/* --- member 44: hud_primary_slot_is_item_flag_get --- */

typedef struct HudPrimarySlotFlags {
    u32 pad_00[2];
    u32 flags;
} HudPrimarySlotFlags;

s32 hud_primary_slot_is_item_flag_get(HudPrimarySlotFlags *rec_ptr) {
    return (rec_ptr->flags >> 0xF) & 1;
}

/* --- member 45: hud_quick_slot_find_item --- */

u32 hud_quick_slot_find_item(s32 slotTableBaseWord, s32 slotKeyWord) {
    s32 *slotWordPtr;
    u32 slotIdx;

    slotIdx = 2;
    slotWordPtr = F5_PTR(s32, slotTableBaseWord + 0xC);
loop_1:
    if ((*slotWordPtr & 0x7FFF) != slotKeyWord) {
        slotIdx += 1;
        slotWordPtr += 1;
        if (slotIdx >= 5U) {
            return 0U;
        }
        goto loop_1;
    }
    return slotIdx;
}

/* --- member 46: hud_slot_dim_flag_set --- */

void hud_slot_dim_flag_set(InGameHudCtx *obj_ptr,int byte_off,u8 stored_byte)

{
  obj_ptr->flags18_u.bytes[byte_off] = stored_byte;
  hud_icon_texture_bind(obj_ptr);
  return;
}

/* --- member 47: hud_quick_slot_first_dimmed_get --- */


u32 hud_quick_slot_first_dimmed_get(InGameHudCtx *obj) {
    u32 i;
    for (i = 2; i < 5; i++) {
        if (obj->flags18_u.bytes[i] != 0) {
            return i;
        }
    }
    return 0;
}

/* --- member 48: hud_slot_value_store_bind --- */


void hud_slot_value_store_bind(InGameHudCtx *obj, u32 idx, f32 val) {
    if (idx != 1) {
        if (idx != 0) {
            if (idx < 5) {
                obj->float_a = val;
            }
        }
    } else {
        obj->float_b = val;
    }
    hud_icon_texture_bind(obj);
}

/* --- member 49: hud_quick_slot_dim_by_item --- */


static __inline__ s32 find_slot(InGameHudCtx *obj, u32 key) {
    u32 i;
    for (i = 2; i < 5; i++) {
        if ((obj->hud_slots_view.slot_words[i] & 0x7FFF) == key) {
            return i;
        }
    }
    return 0;
}

void hud_quick_slot_dim_by_item(InGameHudCtx *obj, u32 key) {
    s32 idx;
    if (key != 0) {
        idx = find_slot(obj, key);
        if (idx != 0) {
            u8 one = 1;
            obj->flags18_u.bytes[idx] = one;
            hud_icon_texture_bind(obj);
        }
    }
}
/* --- member 50: hud_quick_slot_undim_by_item --- */


void hud_quick_slot_undim_by_item(InGameHudCtx *obj, u32 key) {
    s32 idx;
    if (key != 0) {
        idx = find_slot(obj, key);
        if (idx != 0) {
            obj->flags18_u.bytes[idx] = 0;
            hud_icon_texture_bind(obj);
        }
    }
}
/* --- member 51: hud_bars_vertical_layout_set --- */
/* @rodata_f32 0x3ebac14c=kRodata_projection_scale_fields_set_0p364756_f32 0x3ebbe76d=kRodata_projection_scale_fields_set_0p367_f32 0x3f401b11=kRodata_projection_scale_fields_set_0p750413_f32 0x3f7eccd5=kRodata_projection_scale_fields_set_0p995313_f32 */

void hud_bars_vertical_layout_set(InGameHudCtx *hud, s32 mode_sel)
{
  f32 scale_a;
  f32 scale_b;
  f32 base_scale = 0.995313f;

  if (mode_sel != 0) {
    base_scale = 0.750413f;
  }
  scale_b = (f32)(s32)canvas_height_px * 0.364756f;
  scale_a = (f32)(s32)canvas_height_px * 0.367f * base_scale;
  hud->layers[0].pos_y = scale_a;
  hud->layers[1].pos_y = scale_a;
#ifdef PC_PORT
  hud->layers[2].pos_y = scale_a;
#else
  hud->layers[2].pos_y = scale_b * base_scale;
#endif
}

/* --- member 52: stage_caption_overlay_setup --- */


void stage_caption_overlay_setup(Rs3dLoStageCaptionOverlayArg *captionStagePtr) {
    s32 fontHandle;
    s32 textObjHandle;

    fontHandle = font_loader(&g_hud_stage_caption_font_name, 0x18U, 0);
    captionStagePtr->font_handle = fontHandle;
    glyph_advance_deltas_apply(fontHandle, (s32) &glyph_advance_deltas);
    textObjHandle = text_object_alloc_init(0x80, 1U, -4, 4);
    captionStagePtr->text_obj_handle = textObjHandle;
    text_object_canvas_pos_set(((u32)textObjHandle), 0.46f, 0.62f);
    text_string_layout_build(str_table_get(0x9D), 0.5f, 1.01f, F5_PTR(void, captionStagePtr->font_handle), F5_PTR(void, captionStagePtr->text_obj_handle), 1);
}
