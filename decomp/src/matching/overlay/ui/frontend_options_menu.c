/* MATCHING TIER-1 GROUP TU (30 fns): inv_menu_ctx_create + vi_frame_grayscale_dither_pack + inv_menu_open + inv_ring_rows_build + inv_menu_process + inv_ring_instances_release + inv_ring_row_rotate + inv_ring_item_render + inv_menu_item_label_render + inv_menu_item_activate + hud_quick_slots_input_update + inv_quick_slot_fly_anim_step + inv_treasures_panel_build + inv_treasures_panel_render + options_menu_state_tick_and_render + options_menu_rows_build + options_volume_slider_ctx_create + vi_grayscale_buf_size_calc + inv_menu_close + JonesHud_InventoryItemChanged + inv_item_index_by_id_find + inv_menu_close_sync_hud + options_mode_init + options_menu_close_and_save + inv_ring_item_is_available + options_first_selectable_row_select + options_volume_slider_render + basis_matrix_scaled_copy + matrix_scatter_copy_orthonormalize + basis_orthonormalize
   union 0x4100b270..0x410110ac (24124 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_ui_types.h"
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"
#include "types.h"
#include "sith_world_types.h"
#include "f5_shared_types.h"

typedef enum InvMenuLightIdx {
    INV_LIGHT_KEY       = 0,
    INV_LIGHT_RIM       = 1,
    INV_LIGHT_HIGHLIGHT = 2
} InvMenuLightIdx;

typedef enum InvRingState {
    INV_RING_STATE_EXPAND_COL   = 0,
    INV_RING_STATE_BROWSE       = 1,
    INV_RING_STATE_COLLAPSE_COL = 2,
    INV_RING_STATE_OPEN_ROWS    = 3,
    INV_RING_STATE_CLOSE_ROWS   = 4
} InvRingState;

typedef enum OptionsMenuState {
    OPTIONS_MENU_STATE_FADE_IN       = 1,
    OPTIONS_MENU_STATE_FADE_OUT      = 2,
    OPTIONS_MENU_STATE_ACTIVE        = 3,
    OPTIONS_MENU_STATE_SLIDER_ACTIVE = 4,
    OPTIONS_MENU_STATE_SLIDER_CLOSE  = 5
} OptionsMenuState;

typedef enum OptionsMenuRowId {
    OPT_ROW_STATIC_INFO        = 0,
    OPT_ROW_PROMPT_HEADER      = 1,
    OPT_ROW_CONTINUE_LEVEL     = 2,
    OPT_ROW_RESTART_LEVEL      = 3,
    OPT_ROW_ABORT_AND_SAVE     = 4,
    OPT_ROW_ABORT_GAME         = 5,
    OPT_ROW_GAME_SETTINGS      = 6,
    OPT_ROW_SOUND_SETTINGS     = 7,
    OPT_ROW_CONFIRM_YES        = 8,
    OPT_ROW_CONFIRM_NO_OR_BACK = 9,
    OPT_ROW_ACTION_CHANGE_PAGE = 10,
    OPT_ROW_CLOSE_MENU         = 11,
    OPT_ROW_SAVE_GAME          = 12,
    OPT_ROW_RESTORE_LAST_SAVE  = 13,
    OPT_ROW_TOGGLE_OPTION      = 14,
    OPT_ROW_VOLUME_SLIDER      = 15
} OptionsMenuRowId;

typedef enum OptionsMenuPage {
    OPTIONS_PAGE_NONE           = -1,
    OPTIONS_PAGE_DEATH_PAUSE    = 0,
    OPTIONS_PAGE_MAIN           = 1,
    OPTIONS_PAGE_CONFIRM        = 2,
    OPTIONS_PAGE_GAME_STATS     = 3,
    OPTIONS_PAGE_GAME_SETTINGS  = 4,
    OPTIONS_PAGE_SOUND_SETTINGS = 5
} OptionsMenuPage;

/* --- member 0 (head): inv_menu_ctx_create --- */
/* wave90: strip stale @rodata_f32 for native .rodata verification */


extern void * heap_alloc(u32, u16);
extern f32 vec3_normalize();
extern s16 tex_desc_relay(TexNameBuf *rec, Rs3dLoTexDescReq *req);
extern void texmat_link_consumer_a(u32 key, s32 val);
extern s32 vi_ready_slot_fetch();
extern void mem_zero_dcache();
extern s32 sprintf(char *, const char *, ...);
extern void *res_load_by_name(char *name);
extern s32 tex_desc_load_register();
extern void *font_loader(const char *name, s32 a, s32 b);
extern void font_desc_constructor(void *font, s32 a, s32 b);
extern void glyph_advance_deltas_apply(void *font, void *a);
extern u32 text_object_alloc_init(s32, u8, s32, s32);
extern void text_object_canvas_pos_set(void *, f32, f32);
extern Rs3dLoCaptionCtx * options_volume_slider_ctx_create();
extern int vi_grayscale_buf_size_calc();
extern s32 tex_atlas_tail_addr_calc(s32 a, s32 b);
extern char *str_table_get(s32);

extern F5ColorRGBA tween_target_red_b;
extern u32 world_ptr;
extern s32 tex_record_ptr_value;
extern s32 mode_cell_ptr;
extern s32 texel_rewind_cur;

extern s32 coldtbl_wh_frame_size_bytes();
extern void c_memcpy();
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern EngineGameState g_engine_game_state;
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg();
extern void sithSoundMixer_StopAll(f32, f32);
extern void pad_controllers_reset_all(void);
extern void present_barrier_and_frame_record_drain(void);
extern void tertiary_heap_gate_flag_set_one(void);
extern s32 tex_atlas_reset_init(s32, s32);
extern u32 ctx_record_snapshot_clone(s32);
extern s32 texmat_link_consumer_c(void *, u16, s32);
extern s32 texmat_block_entries_instantiate(void *, s32);
extern void obj_flag1_set_inverted(void *, s32);
extern void inv_ring_rows_build();
extern s32 sithSoundMixer_IsChannelActive(s32);
extern void sithSoundMixer_FadeVolume(s32, f32, f32);
extern void options_mode_init();
extern void attract_state_word_set_a(u32);
extern SithCogStateFlags sith_lo_flag8_ca0_entries[];
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern s32 inv_ring_item_is_available();
extern void inv_ring_row_rotate();
extern void * dl_instance_create(s32, s32, u16);
extern s32 sithSoundMixer_PlaySound(s32, s32, s32, f32, f32, f32, f32, f32, s32);
extern u32 hud_quick_slot_first_dimmed_get(s32);
extern void hud_slot_dim_flag_set(s32, u32, u8);
extern void hud_bars_vertical_layout_set();
extern void dl_segment_begin(Rs3dLoCamSceneDrawNode *arg0);
extern void frame_counter_reset(void);
extern void dl_clear_pass_enable_set(s32 a0);
extern void dl_append_rect_arg_b_set(s32 a0);
extern void dl_append_rect_arg_a_set(s32 a0);
extern void dl_ushort_table_ptr_set(s32 a0);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern s32 matrix_scale_init(void *dst, f32 a, f32 b, f32 c);
extern int input_held_buttons();
extern s32 input_pressed_buttons();
extern void inv_ring_instances_release();
extern void inv_ring_item_render(CameraCtrlSlot *ctx, F5_PTR_CELL(Rs3dLoNodeObj) *head, s32 row, s32 col, f32 alpha_scale);
extern void inv_menu_item_label_render();
extern void inv_quick_slot_fly_anim_step();
extern s32 options_menu_state_tick_and_render();
extern void options_menu_close_and_save();
extern s32 mgr_instance_release();
extern void dl_instance_set_tint(Rs3dLoCamSceneMgrInst *inst, s8 *tint);
extern void dl_instance_set_alpha();
extern void group_entry_nodes_val_set_all();
extern u8 hud_action_mode_set();
extern s32 hud_quick_slot_assign(void *, s32, u32, void *, u8);
extern s32 sithSoundMixer_IsVoicePlaying(void);
extern s32 sithInventory_IsInventoryAvailable();
extern f32 frame_dt;
extern s32 g_game_options_flags;
extern PanelItemDef panel_texmat_menu_rows_wp_entry20_entries[];
extern void rs3d_forward_then_zero_trio(f32 *, f32 *);
extern f32 math_ease_in_out_quad(f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(f32 *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern s16 hud_msgcode_string_table[];
extern f32 hud_msgcode_string_float_table[];
extern F5_RET_ABI(s16, s32) sithInventory_GetInventory(s32);
extern s32 level_treasures_found_count(s32);
extern void name_table_entry_walk(void *, void *);
extern f32 text_string_layout_build(void *, f32, f32, void *, void *, u32);
extern s32 sithTime_curFrame;
extern u16 menu_slot_action_table_first[];
extern u16 menu_slot_action_table[];
extern void sithWeapon_SelectWeapon(SithThing *, s32);
extern void sithInventory_SetCurrentItem(s32);
extern SithSoundAttachSlot *sithInventory_GetType(s32);
extern void sithCog_SendMessageEx(s32, s32, s32, s32, s32, u32, s32, s32, s32, s32, s32);
extern s32 rand_next(void);
extern s32 sithVoice_PlayThingVoice(SithThing *, u16, f32);
extern s32 sithPlayerActions_Activate(SithThing *, s32);
extern s32 actor_state_gate_pred(SithThing *);
extern s32 sithWeapon_IsMountingWeapon(SithThing *);
extern u32 hud_quick_slot_find_item(s32, s32);
extern u32 hud_slot_item_get();
extern void sithWeapon_SaveDeselectedWeapon(SithThing *);
extern u32 inv_item_index_by_id_find();
extern void vec3_weighted_lerp(void *out, void *a, void *b, f32 t);
extern u32 level_treasure_is_found(s32 row, s32 col);
extern s32 total_treasure_points_calc(void);
extern u16 *texmat_link_consumer_b(u32 arg0);
extern ModeGfxCfg canvas_display_mode_cfg_block;
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern s32 sndFXStartEx(s32, s32, s32, s32);
extern s32 sndStreamAlloc(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sndStreamCheck(s32);
extern void sine_ramp_triple_compute(u32 *, u32 *, u32 *, f32);
extern void save_slot_load(s32);
extern void save_slot_write(s32);
extern void pak_packet_cells_reset(void);
extern void audio_master_volumes_apply(void);
extern s32 audio_voice_volume_scale(s32);
extern void options_menu_rows_build();
extern void options_first_selectable_row_select();
extern void options_volume_slider_render(Rs3dLoCamScaledLinkCtx *pCamCtx, WorldCtx *pCamList, f32 alphaFloat, f32 elemYFloat, u8 scaleByte);
extern Rs3dLoOptEntry rs3d_lo_opt_entry_entries[];
extern u16 menu_state_table[];
extern u8 g_audio_gain_volumes[];
extern u8 g_mempak_cur_slot_idx;
extern Rs3dLoPadSlot *save_slot_ptr_if_occupied(u8);
extern Rs3dLoRgba caption_mixer_const_a_w;
extern Rs3dLoRgba caption_mixer_const_c_w;
extern u8 g_sith_mempakExpansionEnabled;
extern void attract_state_word_set_b(u32);
extern void ctx_record_snapshot_adopt(s32, u32);
extern void tex_atlas_reload_pump(s32);
extern void inv_menu_close_sync_hud();
extern void sithSoundMixer_FlushPendingFades(f32);
extern s32 pad_record_flags_clear_by_channel(s32);
extern void hud_pickup_anim_start(void *, s32, s32);
extern void hud_slot_item_set();
extern s32 eeprom_settings_sync_save();
extern void basis_orthonormalize();
extern int math_scalar_util_6();

Rs3dLoTexRecCtx *inv_menu_ctx_create(void) {
    char path[0x40];
    Rs3dLoTexDescReq req;
    TexNameBuf rec;
    u16 scr_w;
    u16 scr_h;
    s32 slot;
    s32 i;

    s32 x, y;
    u16 rem;
    s32 saved_rewind;
    Rs3dLoSpriteRec *spr;
    Rs3dLoLightRec *l;
    Rs3dLoTexRecCtx *ctx;

    ctx = heap_alloc(0xADC, 0);
    mem_zero_dcache(ctx, 0xADC);

    ctx->font = (u32)font_loader("inv", 0xC, 1);
    ctx->title_text = (u32)text_object_alloc_init(0x40, 1, -9, 0xA);
    F5_PTR(Rs3dLoTextNode, ctx->title_text)->r = tween_target_red_b.r;
    F5_PTR(Rs3dLoTextNode, ctx->title_text)->g = tween_target_red_b.g;
    F5_PTR(Rs3dLoTextNode, ctx->title_text)->b = tween_target_red_b.b;
    F5_PTR(Rs3dLoTextNode, ctx->title_text)->a = 0xFF;
    glyph_advance_deltas_apply(F5_PTR(void, ctx->font), &tex_record_ptr_value);
    font_desc_constructor(F5_PTR(void, ctx->font), -1, 0);
    text_object_canvas_pos_set(F5_PTR(Rs3dLoTextNode, ctx->title_text), 0.5f, 0.6f);

    for (i = 1; i <= 8; i++) {
        ctx->slots[i - 1] = (u32)text_object_alloc_init(0x30, 1, -9, 0xA);
        text_object_canvas_pos_set(F5_PTR(Rs3dLoTextNode, ctx->slots[i - 1]), 0.65f, 0.75f);
    }

    vi_ready_slot_fetch(&slot, &scr_w, &scr_h);

    i = 0;
    rem = scr_w;
    while (rem != 0) {
        u8 *q = &ctx->tile_w[i];
        if (rem < 0x80) {
            *q = (u8)rem;
        } else {
            *q = 0x80;
        }
        rem -= *q;
        i++;
    }
    ctx->cols = (u8)i;

    i = 0;
    rem = scr_h;
    while (rem != 0) {
        u8 *q = &ctx->tile_h[i];
        if (rem < 0x40) {
            *q = (u8)rem;
        } else {
            *q = 0x40;
        }
        rem -= *q;
        i++;
    }
    ctx->rows = (u8)i;
    ctx->total_tiles = ctx->cols * (u8)i;

    mem_zero_dcache(&rec, 0x14);
    mem_zero_dcache(&req, 0x38);

    saved_rewind = texel_rewind_cur;
    slot = tex_atlas_tail_addr_calc(((s32)(F5_PTR_LOAD(&((WorldCtx *)world_ptr)->atlas_ctx, void))), vi_grayscale_buf_size_calc());
    ctx->tex_base = slot;

    i = 0;
    for (y = 0; y < ctx->rows; y++) {
        for (x = 0; x < ctx->cols; x++, i++) {
            sprintf(rec.name, "bgrnd_%02ld_%02ld", x, y);
            req.name = (u32)rec.name;
            req.tex_pool_ctx = ((s32)(F5_PTR_LOAD(&((WorldCtx *)world_ptr)->atlas_ctx, void))) + 0x20B0;
            req.w = ctx->tile_w[x];
            req.h = ctx->tile_h[y];
            req.pixel_fmt = 1;
            req.flags = 0x104;
            ctx->tile_ids[i] = tex_desc_relay(&rec, &req);
            texmat_link_consumer_a((u16)ctx->tile_ids[i], slot);
            slot += (ctx->tile_w[x] * ctx->tile_h[y]) >> 1;
            texel_rewind_cur = saved_rewind;
        }
    }

    spr = &ctx->spr;
    spr->tile_ids = (u32)ctx->tile_ids;
    spr->cols = ctx->cols;
    spr->rows = ctx->rows;
    spr->sy = 1.0f;
    spr->sx = 1.0f;
    spr->x = (f32)(-(s32)scr_w) * 0.5f;
    spr->y = (f32)(-(s32)scr_h) * 0.5f;
    spr->r = 0x80;
    spr->g = 0x5D;
    spr->b = 0x40;
    spr->a = 1;

    for (i = 0; i < 2; i++) {
        l = &ctx->lights[i];
        if (i != 1) {
            l->next = (u32)(&ctx->lights[i + 1]);
        } else {
            l->next = (u32)NULL;
        }
        switch (i) {
            case INV_LIGHT_KEY:
                l->active = 1;
                l->dir.x = -0.8f;
                l->dir.y = -0.8f;
                l->dir.z = -1.0f;
                l->color.x = 0.9f;
                l->color.y = 0.9f;
                l->color.z = 0.9f;
                vec3_normalize(&l->dir);
                break;
            case INV_LIGHT_RIM:
                l->active = 1;
                l->dir.x = 0.8f;
                l->dir.y = 0.8f;
                l->dir.z = 0.0f;
                l->color.x = 0.3f;
                l->color.y = 0.22500001f;
                l->color.z = 0.120000005f;
                vec3_normalize(&l->dir);
                break;
        }
    }

    l = &ctx->lights[2];
    l->active = 1;
    l->dir.x = 0.0f;
    l->dir.y = -1.0f;
    l->dir.z = -1.0f;
    vec3_normalize(&l->dir);
    l->color.x = 1.0f;
    l->color.y = 1.0f;
    l->color.z = 1.0f;

    sprintf(path, "level/l%02ld/invm", mode_cell_ptr);
    ctx->invm_res = res_load_by_name(path);
    ctx->mode_idx = -1;

    for (i = 0; i < 12; i++) {
        char icon_name[0x40];
        sprintf(icon_name, "tr_%02ld", i);
        ctx->icons[i] = tex_desc_load_register(icon_name, 0, 0x20000);
    }

    ctx->item1_tile = tex_desc_load_register("iq_gr", 0, 0);
    ctx->item2_tiles[0] = tex_desc_load_register("iq_g1", 0, 0);
    ctx->item2_tiles[1] = tex_desc_load_register("iq_g2", 0, 0);
    ctx->caption_ctx = options_volume_slider_ctx_create(ctx);
    ctx->snd_chan_handle = -1;
    return ctx;
}
/* --- member 1: vi_frame_grayscale_dither_pack --- */


u8 *vi_frame_grayscale_dither_pack(Rs3dLoTexRecCtx *pTileInfo, u8 *dst) {
    u16 w;
    u16 h;
    u16 *src;
    s32 tmp_s0;
    s32 ty;
    s32 tx;
    s32 y;
    s32 x;
    s32 x_off;
    s32 y_off;

    tmp_s0 = vi_ready_slot_fetch(&src, &w, &h);
    c_memcpy(tmp_s0, src, coldtbl_wh_frame_size_bytes());
    y_off = 0;
    for (ty = 0; ty < (s32)pTileInfo->rows; ty++) {
        x_off = 0;
        for (tx = 0; tx < (s32)pTileInfo->cols; tx++) {
            for (y = 0; y < (s32)pTileInfo->tile_h[ty]; y++) {
                s32 carry = 0;
                s32 row_xor = (y & 1) * 4;
                for (x = 0; x < (s32)pTileInfo->tile_w[tx]; x += 2) {
                    u16 *p = &src[x_off + (y_off + y) * w + x];
                    u16 c0 = p[0];
                    u16 c1 = p[1];
                    s32 b;
                    s32 g;
                    s32 r;
                    u16 v;
                    s32 n0;
                    s32 n1;

                    b = (c0 >> 1) & 0x1F;
                    g = (c0 >> 6) & 0x1F;
                    r = (c0 >> 11) & 0x1F;
                    v = ((b + g + r) / 3) + carry;
                    carry = v & 1;
                    n0 = (v < 0x20U) ? (v >> 1) : 0xF;

                    b = (c1 >> 1) & 0x1F;
                    g = (c1 >> 6) & 0x1F;
                    r = (c1 >> 11) & 0x1F;
                    v = ((b + g + r) / 3) + carry;
                    carry = v & 1;
                    n1 = (v < 0x20U) ? (v >> 1) : 0xF;

                    dst[(x >> 1) ^ row_xor] = (n0 << 4) | n1;
                }
                dst += x >> 1;
            }
            x_off += pTileInfo->tile_w[tx];
        }
        y_off += pTileInfo->tile_h[ty];
    }
    return dst;
}

/* --- member 2: inv_menu_open --- */


void inv_menu_open(Rs3dLoFrontendModeInitCtx *ctx, Rs3dCamRangeParams *swap, s32 mode_sel) {
    char buf[0x40];
    u32 raw;
    s32 seed;
    u32 i;

    osRecvMesg(F5_PTR(void, F5_PTR(WpAsyncTaskCtx, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx)->mesg), 0, 1);
    sithSoundMixer_StopAll(0.15f, 0.3f);
    pad_controllers_reset_all();
    present_barrier_and_frame_record_drain();
    tertiary_heap_gate_flag_set_one();
    raw = coldtbl_wh_frame_size_bytes();
    seed = tex_atlas_reset_init(((s32)((WorldCtx *)world_ptr)->atlas_ctx), (((raw >> 2) + 0xFF) & ~0xFF) + 0x7800);
    ctx->mesh_mgr_snapshot = ctx_record_snapshot_clone(((s32)((WorldCtx *)world_ptr)->mesh_mgr));
    seed = vi_frame_grayscale_dither_pack(ctx, ((u32)seed));
    for (i = 0; i < 0xC; i++) {
        sprintf(buf, "tr_%02ld", i);
        seed = texmat_link_consumer_c(buf, ctx->consumer_c_u16[i], seed);
    }
    texmat_block_entries_instantiate(F5_PTR(void, ctx->layout_ctx), seed);
    obj_flag1_set_inverted(F5_PTR(void, ((WorldCtx *)world_ptr)->color_ramp), 0);
    ctx->open_t = 0;
    ctx->menu_mode = mode_sel;
    switch (mode_sel) {
        case INGAME_MENU_MODE_INVENTORY:
            inv_ring_rows_build(ctx);
            if (ctx->snd_chan_handle != -1 && sithSoundMixer_IsChannelActive(ctx->snd_chan_handle) != 0) {
                sithSoundMixer_FadeVolume(ctx->snd_chan_handle, 0.35f, 1.5f);
            } else {
                ctx->snd_chan_handle = -1;
            }
            break;
        case INGAME_MENU_MODE_OPTIONS:
            options_mode_init(ctx, 0);
            ctx->exit_confirm_lock = mode_sel;
            break;
    }
    ctx->quit_selected = 0;
    ctx->load_selected = 0;
    ctx->save_and_resume = 0;
    ctx->saved_near_z = swap->cam_near_z;
    ctx->saved_far_z = swap->cam_far_z;
    swap->cam_near_z = 0.09765625f;
    swap->cam_far_z = 0.390625f;
    if (g_engine_game_state.alt_mode_flag == 0) {
        attract_state_word_set_a(4);
    }
    osSendMesg(F5_PTR(void, F5_PTR(WpAsyncTaskCtx, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx)->mesg), 0, 0);
}
/* --- member 3: inv_ring_rows_build --- */


void inv_ring_rows_build(Rs3dLoOvlCtx *ctx) {
    s32 i;
    s32 row;
    s32 j;
    s32 tbl;
    s32 key_idx;

    ctx->idx_u8[3] = 0;
    ctx->idx_u8[2] = 0;
    ctx->idx_u8[1] = 0;
    ctx->idx_u8[0] = 0;
    for (i = 0; i < 0x86; i++) {
        if (F5_PTR(Rs3dLoRecEntry, ctx->rec_entries_ptr)[i].id != -1 && inv_ring_item_is_available(ctx, i) != 0) {
                        if ((u32)i < 0xC) {
                row = 0;
            } else if ((u32)(i - 0x15) < 5 || i == 0x27) {
                row = 1;
            } else if ((u32)(i - 0x28) < 0x54) {
                row = 2;
            } else if ((u32)(i - 0x7D) < 9) {
                row = 3;
            } else {
                continue;
            }
            if (row == 2 && i >= 0x2F && sith_lo_flag8_ca0_entries[mode_cell_ptr].flags_u8 == 0xFF) {
                continue;
            }
            ctx->item_ids[row][ctx->idx_u8[row]++] = i;
        }
    }
    ctx->action_mode = 0;
    ctx->active_ring = 0;
    ctx->scale_quantize_state = 0;
    ctx->prev_slot_id = -2;
    ctx->preview_slot_id = -1;
    ctx->menu_state = 3;
    ctx->col_expand_t = 0;
    ctx->row_expand_t = 0;
    ctx->preview_inst = 0;
    ctx->preview_alpha = 0;
    ctx->assigned_slot_id = 0xFF;
    ctx->fly_anim_t = -1.0f;
    if ((*(F5_PTR_LOAD(&(F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(sSithAiModelTargetEntry)), sSithAiModelTargetEntry))->in_sector, u16)) & 2) != 0 && inv_ring_item_is_available(ctx, 6) != 0) {
        while (ctx->item_ids[0][0] != 6) {
            inv_ring_row_rotate(ctx, 1);
        }
    }
    for (row = 0; row < 4; row++) {
        key_idx = ctx->item_ids[row][0];
        ctx->item_dl_insts[row][0] = dl_instance_create(0, ((s32)((WorldCtx *)world_ptr)->mesh_mgr), (u16)F5_PTR(Rs3dLoRecEntry, ctx->rec_entries_ptr)[key_idx].id);
        if (row == 0) {
            for (j = 1; j < ctx->idx_u8[row]; j++) {
                key_idx = ctx->item_ids[row][j];
                ctx->item_dl_insts[row][j] = dl_instance_create(0, ((s32)((WorldCtx *)world_ptr)->mesh_mgr), (u16)F5_PTR(Rs3dLoRecEntry, ctx->rec_entries_ptr)[key_idx].id);
            }
        }
    }
    for (row = 0; row < 4; row++) {
        for (i = 0; i < ctx->idx_u8[row]; i++) {
            ctx->item_rot_angles[row][i] = ((f32)i * 180.0f) / (f32)ctx->idx_u8[row];
            ctx->item_spin_speeds[row][i] = 30.0f;
        }
    }
    sithSoundMixer_PlaySound(0x16C, 0, 0, 0.7f, 0, 0, 0, 0, 0);
    tbl = ((s32)((WorldCtx *)world_ptr)->sprite_tex);
    ctx->store_bind_u32 = hud_quick_slot_first_dimmed_get(tbl);
    if (ctx->store_bind_u32 != 0) {
        hud_slot_dim_flag_set(tbl, ctx->store_bind_u32, 0);
    }
    hud_bars_vertical_layout_set(tbl, 1);
}
/* --- member 4: inv_menu_process --- */
/* match_v103: prof=gcc295_fpfix_o2_r4k_asn64 rodata=0x410b5388:160 */


s32 inv_menu_process(Rs3dLoCamSceneDrawNode *pDrawNode, Rs3dLoCamSceneStepCtx *pCamCtx)
{
    static const Rs3dLoTint3 g_options_menu_dim_tint = { 0x10, 0x10, 0x10 };
  u8 match_out;
  s32 chan;
  WorldMeshMgr *sub68;
  s32 slot_id;
  s32 i;
  s32 j;
  s32 id;
  sub68 = ((WorldMeshMgr *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->mesh_mgr), void)));
  dl_clear_pass_enable_set(1);
  dl_append_rect_arg_a_set(0);
  dl_append_rect_arg_b_set(1);
  dl_ushort_table_ptr_set(0);
  matrix_scale_init(pDrawNode->store_3fields_u8, 0.1f, 0.1f, 0.1f);
  pDrawNode->fov = 2.0f;
  {
    f32 t = pCamCtx->bg_fade_t + (frame_dt * 1.5f);
    pDrawNode->p_cam_ctx = (u32)pCamCtx->cam_ctx_buf;
    pCamCtx->bg_fade_t = t;
    if (t > 1.0f)
    {
      pCamCtx->bg_fade_t = 1.0f;
    }
  }
  {
    f32 t = pCamCtx->bg_fade_t;
    Rs3dLoCamSceneSub *sub = &pCamCtx->bg_quad_sub;
    s32 a = (u32) ((t * t) * 255.0f);
    Rs3dLoCamSceneSub *old_head;
    sub->alpha = (s8) a;
    {
      s32 f = 0x400002;
      if ((a & 0xFF) != 0xFF)
      {
        f = 0x400402;
      }
      sub->flags = f;
    }
    old_head = (F5_PTR_LOAD(&(pDrawNode->scene_sub_head), F5_PTR_CELL(Rs3dLoCamSceneSub)));
    F5_PTR_STORE(&(pDrawNode->scene_sub_head), F5_PTR_CELL(Rs3dLoCamSceneSub), sub);
    sub->next = (u32)old_head;
    if ((F5_PTR_LOAD(&(pCamCtx->press_slot_ptr), F5_PTR_CELL(Rs3dLoCamPressStateSlot))) == 0)
    {
      if (pCamCtx->snd_chan_handle == (-1))
      {
        if (sithSoundMixer_IsVoicePlaying() == 0)
        {
          s32 ch = sithSoundMixer_PlaySound(0x472, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0x40);
          pCamCtx->snd_chan_handle = ch;
          sithSoundMixer_FadeVolume(ch, 0.35f, 1.5f);
        }
      }
    }
  }
  if (pCamCtx->mode_idx != (-1))
  {
    if (options_menu_state_tick_and_render(pCamCtx, pDrawNode) == (-2))
    {
      options_menu_close_and_save(pCamCtx);
      if (pCamCtx->flags_u32 & F5_BE_BYTES32(0xFFFFFF))
      {
        if ((*((u8 *) (&pCamCtx->flags_u32))) == 0)
        {
          inv_ring_instances_release(pCamCtx);
        }
        return -2;
      }
      sithSoundMixer_PlaySound(0x16C, 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    }
    if ((*((u8 *) (&pCamCtx->flags_u32))) != 0)
    {
      return -1;
    }
  }
  chan = pCamCtx->chan_idx;
  slot_id = pCamCtx->ids[chan][0];
  if ((pCamCtx->ring_scroll_vel[chan] == 0.0f) && (slot_id != pCamCtx->prev_action_slot_id))
  {
    s16 kind = F5_PTR(Rs3dLoRecEntry, pCamCtx->instance_release)[slot_id].kind;
    if ((chan == 3) | (slot_id == 0x27))
    {
      kind = -1;
    }
    if (kind != (-1))
    {
      if (sithInventory_IsInventoryAvailable(kind) == 0)
      {
        kind = -1;
      }
    }
    pCamCtx->mode_code_u8 = hud_action_mode_set(((f32 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sprite_tex), void))), kind & (-(chan != 3)), slot_id);
    pCamCtx->prev_action_slot_id = (s16) slot_id;
  }
  switch (pCamCtx->id_u32)
  {
    case INV_RING_STATE_OPEN_ROWS:
      if (sub68->count == 0)
    {
      if (sub68->busy == 0)
      {
        f32 t = pCamCtx->menu_fade_t + (frame_dt * 4.5f);
        pCamCtx->menu_fade_t = t;
        if (t > 1.0f)
        {
          pCamCtx->menu_fade_t = 1.0f;
          pCamCtx->id_u32 = 0;
          sithSoundMixer_PlaySound(0x16C, 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
          break;
        }
      }
    }
      break;

    case INV_RING_STATE_CLOSE_ROWS:
    {
      f32 t = pCamCtx->menu_fade_t - (frame_dt * 3.5f);
      pCamCtx->menu_fade_t = t;
      if (t < 0.0f)
      {
        pCamCtx->menu_fade_t = 0.0f;
        inv_ring_instances_release(pCamCtx);
        return -2;
      }
    }
      break;

    case INV_RING_STATE_EXPAND_COL:
      if (sub68->count == 0)
    {
      if (sub68->busy == 0)
      {
        f32 t = pCamCtx->ring_open_t + (frame_dt * 3.5f);
        pCamCtx->ring_open_t = t;
        if (t > 1.0f)
        {
          pCamCtx->ring_open_t = 1.0f;
          pCamCtx->id_u32 = 1;
        }
      }
    }
      break;

    case INV_RING_STATE_BROWSE:
      if ((pCamCtx->mode_idx == (-1)) && (pCamCtx->fly_anim_t == (-1.0f)))
    {
      if ((sub68->count == 0) && (sub68->busy == 0))
      {
        if (pCamCtx->scale_quantize_u8 == 0)
        {
          if (input_held_buttons(0) & F5_PAD_STICK_UP)
          {
            if (pCamCtx->counts[chan] == 1)
            {
              if (input_pressed_buttons(0) & F5_PAD_STICK_UP)
              {
                sithSoundMixer_PlaySound(0x2F6, 0, 0, 0.35f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
              }
              break;
            }
            if (pCamCtx->ring_scroll_vel[chan] == 0.0f)
            {
              pCamCtx->ring_scroll_vel[chan] = -3.5f;
            }
            pCamCtx->ring_scroll_vel[chan] -= frame_dt * 15.0f;
            if (pCamCtx->ring_scroll_vel[chan] < (-8.5f))
            {
              pCamCtx->ring_scroll_vel[chan] = -8.5f;
            }
          }
          else
            if (input_held_buttons(0) & F5_PAD_STICK_DOWN)
          {
            if (pCamCtx->counts[chan] == 1)
            {
              if (input_pressed_buttons(0) & F5_PAD_STICK_DOWN)
              {
                sithSoundMixer_PlaySound(0x2F6, 0, 0, 0.35f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
              }
              break;
            }
            if (pCamCtx->ring_scroll_vel[chan] == 0.0f)
            {
              pCamCtx->ring_scroll_vel[chan] = 3.5f;
            }
            pCamCtx->ring_scroll_vel[chan] += frame_dt * 15.0f;
            if (pCamCtx->ring_scroll_vel[chan] > 8.5f)
            {
              pCamCtx->ring_scroll_vel[chan] = 8.5f;
            }
          }
          else
          {
            f32 v = pCamCtx->ring_scroll_vel[chan];
            f32 dir;
            if (v != 0.0f)
            {
              dir = -1.0f;
              if (v > 0.0f)
              {
                dir = 1.0f;
              }
            }
            else
            {
              dir = 0.0f;
            }
            if (dir != 0.0f)
            {
              if (fabsf(pCamCtx->ring_scroll_vel[chan]) > 3.5f)
              {
                pCamCtx->ring_scroll_vel[chan] -= ((frame_dt * dir) * fabsf(pCamCtx->ring_scroll_vel[chan])) * 5.0f;
              }
              else
              {
                pCamCtx->ring_scroll_vel[chan] = dir * 3.5f;
              }
            }
          }
          pCamCtx->ring_scroll_pos[chan] += pCamCtx->ring_scroll_vel[chan] * frame_dt;
          if (pCamCtx->ring_scroll_pos[chan] >= 1.0f)
          {
            inv_ring_row_rotate(pCamCtx, -1);
            sithSoundMixer_PlaySound(0x16D, 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
            if ((!(input_held_buttons(0) & (F5_PAD_STICK_UP | F5_PAD_STICK_DOWN))) && (fabsf(pCamCtx->ring_scroll_vel[chan]) <= 4.5f))
            {
              pCamCtx->ring_scroll_pos[chan] = (pCamCtx->ring_scroll_vel[chan] = 0.0f);
            }
            else
            {
              pCamCtx->ring_scroll_pos[chan] -= 1.0f;
            }
          }
          else
            if (pCamCtx->ring_scroll_pos[chan] < 0.0f)
          {
            if ((!(input_held_buttons(0) & (F5_PAD_STICK_UP | F5_PAD_STICK_DOWN))) && (fabsf(pCamCtx->ring_scroll_vel[chan]) <= 4.5f))
            {
              pCamCtx->ring_scroll_pos[chan] = (pCamCtx->ring_scroll_vel[chan] = 0.0f);
            }
            else
            {
              inv_ring_row_rotate(pCamCtx, 1);
              sithSoundMixer_PlaySound(0x16D, 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
              pCamCtx->ring_scroll_pos[chan] += 1.0f;
            }
          }
          if (pCamCtx->ring_scroll_vel[chan] != 0.0f)
          {
            if (pCamCtx->preview_alpha != 0.0f)
            {
              pCamCtx->preview_alpha = 0.0f;
            }
          }
          if (pCamCtx->ring_scroll_vel[chan] == 0.0f)
          {
            if (((F5_PTR_LOAD(&(pCamCtx->press_slot_ptr), F5_PTR_CELL(Rs3dLoCamPressStateSlot))) == 0) && (input_pressed_buttons(0) & (START_BUTTON | L_TRIG)))
            {
              pCamCtx->scale_quantize_u8 = 1;
              goto enter_case2;
            }
            if ((input_pressed_buttons(0) & (A_BUTTON | B_BUTTON)) && (pCamCtx->mode_code_u8 == 2))
            {
              if (slot_id != 0x27)
              {
                pCamCtx->pending_equip_slot_id = slot_id;
                pCamCtx->scale_quantize_u8 = 1;
                pCamCtx->key_bind_timer = 0.0001f;
                goto enter_case2;
              }
            }
            if ((input_pressed_buttons(0) & (A_BUTTON | B_BUTTON)) && (pCamCtx->mode_code_u8 == 3))
            {
              switch (slot_id)
              {
                case JONESHUD_MENU_OPTIONS:
                  options_mode_init(pCamCtx, 1);
                  *((u8 *) (&pCamCtx->flags_u32)) = 0;
                  break;

                case JONESHUD_MENU_GAME_STATS:
                  options_mode_init(pCamCtx, 3);
                  *((u8 *) (&pCamCtx->flags_u32)) = 0;
                  break;

                case JONESHUD_MENU_SAVE_GAME:
                  options_mode_init(pCamCtx, 2);
                  *((u8 *) (&pCamCtx->flags_u32)) = 0;
                  pCamCtx->pending_menu_action = 0xC;
                  break;

              }

              break;
            }
            if ((input_pressed_buttons(0) & (D_CBUTTONS | L_CBUTTONS | R_CBUTTONS)) && (pCamCtx->mode_code_u8 == 1))
            {
              s32 mode;
              s16 kind;
              if (input_pressed_buttons(0) & L_CBUTTONS)
              {
                mode = 2;
              }
              else
                if (input_pressed_buttons(0) & D_CBUTTONS)
              {
                mode = 3;
              }
              else
              {
                mode = 4;
              }
              kind = F5_PTR(Rs3dLoRecEntry, pCamCtx->instance_release)[slot_id].kind;
              pCamCtx->active_item_slot_id = slot_id;
              if (hud_quick_slot_assign(((f32 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sprite_tex), void))), mode, kind, &match_out, 0) != 0)
              {
                sithSoundMixer_PlaySound(0xED, 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
              }
              if (match_out != 0)
              {
                Rs3dLoCamSceneMgrInst *inst = dl_instance_create(0, ((WorldMeshMgr *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->mesh_mgr), void))), (u16) F5_PTR(Rs3dLoRecEntry, pCamCtx->instance_release)[slot_id].id);
                pCamCtx->fly_anim_inst = (u32)inst;
                dl_instance_set_alpha(inst, 0xFF);
                group_entry_nodes_val_set_all(F5_PTR(Rs3dLoCamSceneMgrInst, pCamCtx->fly_anim_inst), pCamCtx->val_all_u8);
                pCamCtx->fly_anim_t = 0.0f;
                pCamCtx->fly_quick_slot = mode;
                pCamCtx->fly_item_kind = kind;
                pCamCtx->fly_anim_assigned = 0;
              }
              else
              {
                hud_quick_slot_assign(((f32 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sprite_tex), void))), mode, kind, (void *) 0, 1);
              }
              if (g_game_options_flags & 1)
              {
                pCamCtx->scale_quantize_u8 = 1;
              }
              break;
            }
            if (input_pressed_buttons(0) & (A_BUTTON | B_BUTTON | D_CBUTTONS | L_CBUTTONS | R_CBUTTONS))
            {
              sithSoundMixer_PlaySound(0x2F6, 0, 0, 0.35f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
              break;
            }
            if (input_held_buttons(0) & F5_PAD_STICK_LEFT)
            {
              pCamCtx->dir = -1;
              goto enter_case2;
            }
            else
              if (input_held_buttons(0) & F5_PAD_STICK_RIGHT)
            {
              pCamCtx->dir = 1;
              goto enter_case2;
            }
            break;
          }
          break;
        }
        else
        {
          enter_case2:
          pCamCtx->id_u32 = 2;

          hud_action_mode_set(((f32 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sprite_tex), void))), -1, -1);
          sithSoundMixer_PlaySound((pCamCtx->scale_quantize_u8 != 0) ? (0x16C) : (0x16B), 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
          break;
        }
      }
    }
      break;

    case INV_RING_STATE_COLLAPSE_COL:
    {
      f32 t = pCamCtx->ring_open_t - (frame_dt * 4.5f);
      pCamCtx->ring_open_t = t;
      if (t < 0.0f)
      {
        Rs3dLoCamSceneMgrInst *inst = F5_PTR(Rs3dLoCamSceneMgrInst, pCamCtx->preview_inst_ptr);
        pCamCtx->ring_open_t = 0.0f;
        if (inst != NULL)
        {
          mgr_instance_release(((WorldMeshMgr *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->mesh_mgr), void))), inst);
          pCamCtx->preview_inst_ptr = (u32)(void *) 0;
        }
        {
          s32 k;
          for (k = 1; k < ((s32) pCamCtx->counts[chan]); k++)
          {
            mgr_instance_release(((WorldMeshMgr *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->mesh_mgr), void))), (Rs3dLoCamSceneMgrInst *) F5_PTR(Rs3dLoSlotHandle, pCamCtx->slots[chan].handles[k]));
            pCamCtx->slots[chan].handles[k] = (u32)(void *) 0;
          }

        }
        sithSoundMixer_PlaySound(0x16C, 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        if (pCamCtx->scale_quantize_u8 != 0)
        {
          pCamCtx->id_u32 = 4;
        }
        else
        {
          chan = (pCamCtx->chan_idx + pCamCtx->dir) & 3;
          pCamCtx->chan_idx = (s8) chan;
          slot_id = pCamCtx->ids[chan][0];
          for (i = 1; i < ((s32) pCamCtx->counts[chan]); i++)
          {
            pCamCtx->slots[chan].handles[i] = (u32)(Rs3dLoSlotHandle *) dl_instance_create(0, ((WorldMeshMgr *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->mesh_mgr), void))), (u16) F5_PTR(Rs3dLoRecEntry, pCamCtx->instance_release)[pCamCtx->ids[chan][i]].id);
          }

          pCamCtx->id_u32 = 0;
        }
      }
    }
      break;

  }

  for (i = 0; i < 4; i++)
  {
    for (j = 0; j < ((s32) pCamCtx->counts[i]); j++)
    {
      if ((i == chan) && (j == 0))
      {
        if (pCamCtx->speeds[i][j] < 300.0f)
        {
          pCamCtx->speeds[i][j] += frame_dt * 3500.0f;
          if (pCamCtx->speeds[i][j] > 300.0f)
          {
            pCamCtx->speeds[i][j] = 300.0f;
          }
        }
      }
      else
        if (pCamCtx->speeds[i][j] > 30.0f)
      {
        pCamCtx->speeds[i][j] -= frame_dt * 250.0f;
        if (pCamCtx->speeds[i][j] < 30.0f)
        {
          pCamCtx->speeds[i][j] = 30.0f;
        }
      }
      pCamCtx->angles[i][j] += pCamCtx->speeds[i][j] * frame_dt;
    }

  }

  i = 0;
  if (pCamCtx->id_u32 == 1)
  {
    if ((pCamCtx->ring_scroll_vel[chan] == 0.0f) && (pCamCtx->preview_alpha < 1.0f))
    {
      pCamCtx->preview_alpha += 2.0f * frame_dt;
    }
    if (pCamCtx->preview_alpha > 1.0f)
    {
      pCamCtx->preview_alpha = 1.0f;
    }
    if (slot_id != pCamCtx->prev_preview_slot_id)
    {
      struct { Rs3dLoTint3 rgb; u8 pad[0x3D]; } tint_buf;
      Rs3dLoCamSceneMgrInst *old = F5_PTR(Rs3dLoCamSceneMgrInst, pCamCtx->preview_inst_ptr);
      WorldMeshMgr *mgr;
      tint_buf.rgb = g_options_menu_dim_tint;
      if (old != NULL)
      {
        mgr_instance_release(((WorldMeshMgr *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->mesh_mgr), void))), old);
      }
      id = F5_PTR(Rs3dLoRecEntry, pCamCtx->instance_release)[slot_id].id;
      mgr = ((WorldMeshMgr *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->mesh_mgr), void)));
      pCamCtx->prev_preview_slot_id = (s16) slot_id;
      pCamCtx->preview_inst_ptr = (u32)dl_instance_create(0, mgr, (u16) id);
      dl_instance_set_tint(F5_PTR(Rs3dLoCamSceneMgrInst, pCamCtx->preview_inst_ptr), ((s8 *)&tint_buf.rgb));
      pCamCtx->preview_alpha = 0.0f;
    }
    {
      Rs3dLoCamSceneDrawNode *inst = (Rs3dLoCamSceneDrawNode *) F5_PTR(Rs3dLoInstLinkNode, F5_PTR(Rs3dLoCamSceneMgrInst, pCamCtx->preview_inst_ptr)->node);
      u8 *dst = &F5_PTR(u8, inst->u8_array)[4];
      Rs3dLoCamSceneDrawNode *prev;
      c_memcpy(dst, &((u8 *) F5_PTR(void, F5_PTR(Rs3dLoSlotHandle, pCamCtx->slots[chan].handles[0])->c_memcpy_u32))[0x10], 0x30);
      vec3_add_inplace(dst, -0.0004500000213738531f, 0.0004500000213738531f, 0.009999999776482582f);
      dl_instance_set_alpha(F5_PTR(Rs3dLoCamSceneMgrInst, pCamCtx->preview_inst_ptr), (s32) ((pCamCtx->preview_alpha * 204.0f) * (*((f32 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sprite_tex), void))))));
      prev = F5_PTR(struct Rs3dLoCamSceneDrawNode, pDrawNode->next);
      pDrawNode->next = (u32)inst;
      inst->next = (u32)prev;
      dl_segment_begin(pDrawNode);
      i = 0;
      frame_counter_reset();
      F5_PTR_STORE(&(pDrawNode->scene_sub_head), F5_PTR_CELL(Rs3dLoCamSceneSub), (void *) 0);
      pDrawNode->u8_array = 0;
      pDrawNode->next = (u32)(void *) 0;
      dl_clear_pass_enable_set(0);
    }
  }
  do
  {
    s32 max_n = (i == 3) ? (3) : (4);
    s32 cnt = 1;
    if (i == chan)
    {
      cnt = pCamCtx->counts[i];
    }
    if (max_n < cnt)
    {
      cnt = max_n;
    }
    if (pCamCtx->id_u32 == 4)
    {
      cnt = 1;
    }
    for (j = 0; j < cnt; j++)
    {
      f32 valF = (i == chan) ? (pCamCtx->ring_scroll_pos[i]) : (0.0f);
      id = F5_PTR(Rs3dLoSlotHandle, pCamCtx->slots[i].handles[j])->instance_create;
      if ((sub68->bits_a[id >> 5] & (1 << (id & 0x1F))) != 0)
      {
        inv_ring_item_render(pCamCtx, pDrawNode, i, j, valF);
      }
    }

    i++;
  }
  while (i < 4);
  inv_quick_slot_fly_anim_step(pCamCtx, pDrawNode);
  inv_menu_item_label_render(pCamCtx, pDrawNode, slot_id);
  return -1;
}
/* --- member 5: inv_ring_instances_release --- */


void inv_ring_instances_release(CameraCtrlSlot *ctx) {
    s32 mgr = F5_PTR(void, ((WorldCtx *)world_ptr)->mesh_mgr);
    s32 i;
    CamSlotSlice *slot;

    if (ctx->instance_release_s32 != 0) {
        mgr_instance_release(mgr, ctx->instance_release_s32);
        ctx->instance_release_s32 = 0;
    }
    slot = ctx->f3A8slice;
    for (i = 0; i < 4; i++) {
        mgr_instance_release(mgr, slot[i].handles[0]);
        slot[i].handles[0] = 0;
    }
    if (ctx->f3A8slice[ctx->cur_chan].handles[1] != 0) {
        for (i = 1; i < ctx->counts[ctx->cur_chan]; i++) {
            mgr_instance_release(mgr, ctx->f3A8slice[ctx->cur_chan].handles[i]);
            ctx->f3A8slice[ctx->cur_chan].handles[i] = 0;
        }
    }
}
/* --- member 6: inv_ring_row_rotate --- */


void inv_ring_row_rotate(CameraCtrlSlot *ctx, s32 direction) {
    s32 chan = ctx->cur_chan;
    u32 count = ctx->counts[chan];
    s32 save_w;
    s16 save_h;
    f32 save_f1;
    f32 save_f2;
    s32 i;

    if (direction < 0) {
        save_w = ctx->item_dl_insts[chan][count - 1];
        save_h = ctx->h[chan][count - 1];
        save_f1 = ctx->item_spin_speeds[chan][count - 1];
        save_f2 = ctx->item_rot_angles[chan][count - 1];
        for (i = count - 2; i >= 0; i--) {
            ctx->item_dl_insts[chan][i + 1] = ctx->item_dl_insts[chan][i];
            ctx->h[chan][i + 1] = ctx->h[chan][i];
            ctx->item_spin_speeds[chan][i + 1] = ctx->item_spin_speeds[chan][i];
            ctx->item_rot_angles[chan][i + 1] = ctx->item_rot_angles[chan][i];
        }
        ctx->item_dl_insts[chan][0] = save_w;
        ctx->h[chan][0] = save_h;
        ctx->item_spin_speeds[chan][0] = save_f1;
        ctx->item_rot_angles[chan][0] = save_f2;
    } else {
        save_w = ctx->item_dl_insts[chan][0];
        save_h = ctx->h[chan][0];
        save_f1 = ctx->item_spin_speeds[chan][0];
        save_f2 = ctx->item_rot_angles[chan][0];
        for (i = 0; i < (s32)count - 1; i++) {
            ctx->item_dl_insts[chan][i] = ctx->item_dl_insts[chan][i + 1];
            ctx->h[chan][i] = ctx->h[chan][i + 1];
            ctx->item_spin_speeds[chan][i] = ctx->item_spin_speeds[chan][i + 1];
            ctx->item_rot_angles[chan][i] = ctx->item_rot_angles[chan][i + 1];
        }
        ctx->item_dl_insts[chan][count - 1] = save_w;
        ctx->h[chan][count - 1] = save_h;
        ctx->item_spin_speeds[chan][count - 1] = save_f1;
        ctx->item_rot_angles[chan][count - 1] = save_f2;
    }
}
/* --- member 7: inv_ring_item_render --- */


void inv_ring_item_render(CameraCtrlSlot *ctx, F5_PTR_CELL(Rs3dLoNodeObj) *head, s32 row, s32 col, f32 alpha_scale)
{
  f32 delta[16];
  f32 pos[16];
  f32 alpha;
  F5_PTR_CELL(Rs3dLoNodeObj) *dl_inst;
  Rs3dLoNodeObj *node;
  PanelItemDef *tbl;
  f32 *mtx;
  F5_PTR_CELL(Rs3dLoNodeObj) *pDlInstance;
  f32 s;
  f32 e2;
  if (((u32) (ctx->id_s32 - 3)) < 2)
  {
    alpha = (col == 0) ? (ctx->row_expand_t) : (0.0f);
  }
  else
    if ((ctx->id_s32 == 0) || (ctx->id_s32 == 2))
  {
    alpha = (col != 0) ? (ctx->col_expand_t) : (1.0f);
  }
  else
  {
    alpha = 1.0f;
  }
  if ((row != 3) && (sithInventory_IsInventoryAvailable(F5_PTR(Rs3dLoSplitscreenCellId, ctx->inv_items_ptr)[ctx->h[row][col]].cmd_id) == 0))
  {
    alpha *= 0.5f;
  }
  dl_inst = (F5_PTR_CELL(Rs3dLoNodeObj) *)(u32)ctx->item_dl_insts[row][col];
  node = F5_PTR_LOAD(dl_inst, Rs3dLoNodeObj);
  mtx = node->mtx;
  tbl = &panel_texmat_menu_rows_wp_entry20_entries[ctx->h[row][col]];
  pos[0] = (f32) ((s16)tbl->buf_x);
  pos[1] = (f32) ((s16)tbl->buf_y);
  pos[2] = (f32) ((s16)tbl->tex_idx);
  rs3d_forward_then_zero_trio(mtx, pos);
  s = (math_ease_in_out_quad((ctx->item_spin_speeds[row][col] - 30.0f) / 370.0f) * 0.4f) + 1.0f;
  s *= (tbl->scale * 0.01f) * 0.9f;
  matrix_scale_mul(mtx, s, s, s);
  sincos_rotate_buffer_scaled(mtx, 90.0f);
  rot_matrix_angle_neg_call(mtx, ctx->item_rot_angles[row][col]);
  s = (((f32) col) + alpha_scale) * math_ease_in_out_quad(ctx->col_expand_t);
  e2 = ((f32) row) * math_ease_in_out_quad(ctx->row_expand_t);
  delta[0] = e2;
  delta[0] = (delta[0] * 0.0088f) - 0.0104f;
  delta[1] = (s * (-0.006f)) + 0.0085f;
  delta[2] = 1.0f;
  pDlInstance = dl_inst;
  if (((row == ctx->cur_chan) & (col == 0)) && (ctx->cur_chan_flt[ctx->cur_chan] == 0.0f))
  {
    group_entry_nodes_val_set_all(pDlInstance, ctx->val_all_u8);
    delta[2] -= 0.01f;
  }
  else
  {
    group_entry_nodes_val_set_all(pDlInstance, 0);
  }
  vec3_add_inplace(mtx, delta[0], delta[1], delta[2]);
  {
    s32 last_col = (row != 3) ? 3 : 2;
    if ((col == last_col) || (col == (ctx->counts[ctx->cur_chan] - 1)))
    {
      if (alpha_scale > 0.0f)
      {
        alpha *= 1.0f - alpha_scale;
      }
    }
  }
  alpha *= F5_PTR(Rs3dLoHudMsgWorld, ((WorldCtx *)world_ptr)->sprite_tex)->alpha_scale;
  if (alpha > 0.0f)
  {
    dl_instance_set_alpha(pDlInstance, (s32) (math_ease_in_out_quad(alpha) * 255.0f));
    {
      Rs3dLoNodeObj *old = F5_PTR_LOAD(head, Rs3dLoNodeObj);
      F5_PTR_STORE(head, Rs3dLoNodeObj, node);
      node->next = (u32)old;
    }
  }
}
/* --- member 8: inv_menu_item_label_render --- */

void inv_menu_item_label_render(HudCtx *ctx, GfxMatrixListNode *q, s32 msg_id) {
    char buf[0x80];
    s16 str_id;
    char *str;
    s16 slot_id;
    SithThing *act;
    s16 val;
    u8 alpha;

    str_id = hud_msgcode_string_table[msg_id];
    if (str_id == -1) {
        return;
    }
    str = str_table_get(str_id);
    slot_id = F5_PTR(HudMsgSlot, ctx->msg_slots)[msg_id].slot_id;
    act = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    val = sithInventory_GetInventory(slot_id);
    if (sithInventory_IsInventoryAvailable(slot_id) != 0 || msg_id == 0x27 || msg_id >= 0x7C) {
        switch (msg_id) {
        case JONESHUD_MENU_TREASURE_CHEST: {
            s32 cnt = level_treasures_found_count(mode_cell_ptr);
            sprintf(buf, "%s %s", str_table_get(cnt + 0x75), str_table_get(cnt == 1 ? 0x1B : 0x1C));
            break;
        }
        case JONESHUD_MENU_WEAP_WHIP:
            if (act->flags2U.flags2 & SITH_AF_ELECTRICWHIP) {
                sprintf(buf, "%s = %d", str, val);
            } else {
                sprintf(buf, "%s", str);
            }
            break;
        case JONESHUD_MENU_HEALTH_SMALL:
        case JONESHUD_MENU_HEALTH_BIG:
        case JONESHUD_MENU_HEALTH_HERBS_SMALL:
        case JONESHUD_MENU_HEALTH_HERBS_BIG:
        case JONESHUD_MENU_HEALTH_POISONKIT:
        case JONESHUD_MENU_INVITEM_PATCHKIT:
            if (val >= 0xA) {
                sprintf(buf, "%d %s", val, str);
            } else {
                sprintf(buf, "%s %s%c", str_table_get(val + 0x75), str, val >= 2 ? 0x73 : 0);
            }
            break;
        default:
            sprintf(buf, "%s", str);
            break;
        }
    } else {
        name_table_entry_walk(buf, str_table_get(0x80));
    }
    text_string_layout_build(buf, hud_msgcode_string_float_table[ctx->hud_msgcode_string_array_idx], 1.15f, F5_PTR(void, ctx->layout_ctx), F5_PTR(Rs3dLoHudMsgDrawNode, ctx->msg_draw_node_ptr), 1);
    {
        LayerRec *node = F5_PTR(Rs3dLoHudMsgDrawNode, ctx->msg_draw_node_ptr);
        if ((node->a = (u32)(ctx->alpha_scale_flt * 200.0f * ((Rs3dLoHudMsgWorld *)((WorldCtx *)world_ptr)->sprite_tex)->alpha_scale)) != 0) {
            LayerRec *old = F5_PTR(Rs3dLoHudMsgDrawNode, q->matrix_buf_or_pal_item_ptr);
            q->matrix_buf_or_pal_item_ptr = (u32)node;
            F5_PTR_STORE(&node->next, LayerRec, old);
        }
    }
}
/* --- member 9: inv_menu_item_activate --- */


void inv_menu_item_activate(HudCtx *ms, s32 slot) {
    SithThing *a;
    s32 cmd_id;
    Rs3dLoMenuSlotFlags *s104;

    if (slot == -1) {
        return;
    }
    a = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    cmd_id = F5_PTR(HudMsgSlot, ms->msg_slots)[slot].slot_id;
    s104 = ((Rs3dLoMenuSlotFlags *)&a->flags2U.flags2);
    if ((u32)slot < 0xC || slot == 0x77 || (u32)(slot - 0x28) < 7) {
        sithWeapon_SelectWeapon(a, cmd_id);
        return;
    }
    sithInventory_SetCurrentItem(cmd_id);
    if ((u32)(slot - 0x15) < 4 && (s104->health < s104->max_health || (a->flags2U.flags2 & SITH_AF_POISONED) != 0)) {
        SithSoundAttachSlot *obj = sithInventory_GetType(cmd_id);
        sithCog_SendMessageEx(((s32)obj->pCog), 0x1B, 1, cmd_id, 3, a->idx, 0, 0, 0, 0, 0);
        sithVoice_PlayThingVoice(a, (menu_slot_action_table_first[sithTime_curFrame & 3] + 1) | 0x800, 0.5f);
    } else if (slot == 0x19 && (s104->flags & 0x2000) != 0) {
        SithSoundAttachSlot *obj = sithInventory_GetType(cmd_id);
        sithCog_SendMessageEx(((s32)obj->pCog), 0x1B, 1, cmd_id, 3, a->idx, 0, 0, 0, 0, 0);
        sithVoice_PlayThingVoice(a, (menu_slot_action_table_first[rand_next() & 3] + 1) | 0x800, 0.5f);
    } else if (sithPlayerActions_Activate(a, 1) == 0 && (*F5_PTR(u16, a->inSector.pInSector) & 2) == 0) {
        s32 r;
        do {
            r = rand_next() & 3;
        } while (r == ms->last_fail_sfx_idx);
        ms->last_fail_sfx_idx = r;
        sithVoice_PlayThingVoice(a, (menu_slot_action_table[r] + 1) | 0x800, 1.0f);
    } else if (slot == 0x37) {
        sithSoundMixer_PlaySound(0x218, 0, 0, 1.0f, 0, 0, 0, 0, 0);
    }
    sithInventory_SetCurrentItem(0);
}
/* --- member 10: hud_quick_slots_input_update --- */


void hud_quick_slots_input_update(SithThing *actor) {
    WorldCtx *w;
    HudCtx *ms;
    s8 sel;
    s32 tbl;

    if (actor_state_gate_pred(actor) == 0) {
        return;
    }
    if (sithWeapon_IsMountingWeapon(actor) != 0) {
        return;
    }
    if ((actor->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING)) != 0) {
        return;
    }
    w = (WorldCtx *)world_ptr;
    ms = ((HudCtx *)w->tex_rec_sub);
    sel = actor->curWeaponID;
    tbl = ((s32)w->sprite_tex);
    if (ms->slot_timer > 0.0f) {
        ms->slot_timer -= frame_dt;
        if (ms->slot_timer <= 0.0f) {
            inv_menu_item_activate(ms, ms->pending_slot);
        }
        return;
    }
    if (ms->key_timer > 0.0f) {
        ms->key_timer -= frame_dt;
        if (ms->key_timer <= 0.0f) {
            u32 slot = hud_quick_slot_find_item(tbl, ms->slot_key);
            if (slot == 0) {
                slot = hud_quick_slot_find_item(tbl, 0);
                if (slot == 0) {
                    return;
                }
            }
            if (hud_quick_slot_find_item(tbl, 3) == 0) {
                hud_quick_slot_assign(((u32)tbl), slot, 3, 0, 1);
                sithSoundMixer_PlaySound(0xED, 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
            } else {
                hud_quick_slot_assign(((u32)tbl), slot, 0, 0, 1);
                sithSoundMixer_PlaySound(0xEC, 0, 0, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
            }
        }
        return;
    }
    if ((input_pressed_buttons(0) & L_TRIG) != 0 && sel != 0) {
        sithWeapon_SaveDeselectedWeapon(actor);
        return;
    }
    {
        s32 idx;
        if ((input_pressed_buttons(0) & L_CBUTTONS) != 0) {
            idx = 2;
        } else if ((input_pressed_buttons(0) & D_CBUTTONS) != 0) {
            idx = 3;
        } else {
            idx = (input_pressed_buttons(0) & R_CBUTTONS) << 2;
        }
        if (idx != 0) {
            s32 next = hud_slot_item_get(tbl, idx);
            if (sel == next || next == 0) {
                sithWeapon_SaveDeselectedWeapon(actor);
            } else {
                inv_menu_item_activate(ms, inv_item_index_by_id_find(ms, next));
            }
        }
    }
}

/* --- member 11: inv_quick_slot_fly_anim_step --- */

void inv_quick_slot_fly_anim_step(u8 *raw_arg0, F5_PTR_CELL(GfxMatrixListNode) *head_ptr) {
    Rs3dLoCamDissolveCtx *pCamShotState = (Rs3dLoCamDissolveCtx *)raw_arg0;
    GfxMatrixListNode *inst;
    u8 *src;
    Rs3dQuadPosView *dst;
    SithVec3Padded v18;
    SithVec3Padded v58;
    f32 eased;
    s32 idx;

    if (pCamShotState->dissolve_t == -1.0f) {
        return;
    }
    pCamShotState->dissolve_t += frame_dt * 2.0f;
    if (pCamShotState->dissolve_t > 1.0f) {
        mgr_instance_release(((WorldCtx *)world_ptr)->mesh_mgr, F5_PTR(Rs3dLoCamDissolveMgrInst, pCamShotState->rs3d_lo_mgr_inst_camera_shot_dissolve_lerp_s));
        pCamShotState->dissolve_t = -1.0f;
        return;
    }

    inst = F5_PTR(GfxMatrixListNode, F5_PTR(Rs3dLoCamDissolveMgrInst, pCamShotState->rs3d_lo_mgr_inst_camera_shot_dissolve_lerp_s)->node);
    idx = ((Rs3dLoHudSlotBarWorld *)raw_arg0)->cur_row;
    src = &((u8 *)(F5_PTR_LOAD((u32)pCamShotState->slots[idx].ptr, void)))[0x10];
    dst = (Rs3dQuadPosView *)&F5_PTR(u8, inst->matrix_buf_or_pal_item_ptr)[4];
    c_memcpy(dst, src, 0x30);

    switch (pCamShotState->mode) {
    case HUD_SLOT_C_LEFT:
        v58.x = 0.012688f;
        v58.y = -0.014581f;
        v58.z = 0.0f;
        break;
    case HUD_SLOT_C_DOWN:
        v58.x = 0.015109f;
        v58.y = -0.012785f;
        v58.z = 0.0f;
        break;
    case HUD_SLOT_C_RIGHT:
        v58.x = 0.017766f;
        v58.y = -0.014425f;
        v58.z = 0.0f;
        break;
    }

    eased = math_ease_in_out_quad(pCamShotState->dissolve_t);
    vec3_weighted_lerp(&v18, src + 0x24, &v58, eased);
    {
        f32 cutoff = 0.7f;
        if (eased > cutoff) {
            if ((pCamShotState->slot_committed == 0) & (eased > 0.935f)) {
                hud_quick_slot_assign(((WorldCtx *)world_ptr)->sprite_tex, pCamShotState->mode, pCamShotState->match_scan_u32, 0, 1);
                pCamShotState->slot_committed = 1;
            }
            dl_instance_set_alpha(F5_PTR(Rs3dLoCamDissolveMgrInst, pCamShotState->rs3d_lo_mgr_inst_camera_shot_dissolve_lerp_s), (s32)(math_ease_in_out_quad(1.0f - (eased - cutoff) * 3.33f) * 255.0f));
        }
    }

    rot_matrix_angle_neg_call(dst, -pCamShotState->slots2[((Rs3dLoHudSlotBarWorld *)raw_arg0)->cur_row].val);
    eased = pCamShotState->dissolve_t;
    if (eased > 0.5f) {
        eased = 1.0f - (eased - 0.5f) * 0.95f;
        matrix_scale_mul(dst, eased, eased, eased);
    }
    {
        GfxMatrixListNode *prev = F5_PTR_LOAD(head_ptr, GfxMatrixListNode);
        dst->v_x = v18.x;
        dst->v_y = v18.y;
        F5_PTR_STORE(head_ptr, GfxMatrixListNode, inst);
        inst->next = (u32)prev;
        dst->v_z = 0.99f;
    }
}
/* --- member 12: inv_treasures_panel_build --- */
/* match_v105: prof=gcc295_fpfix_o2_r4k_asn64 */


void inv_treasures_panel_build(HudCtx *pCamCtx) {
    Rs3dLoHudItem *item;
    s32 i;
    s16 x;
    s32 total;
    u16 *ptr;
    s32 limit;

    item = ((Rs3dLoHudItem *)&pCamCtx->item0);
    item->w = 10;
    item->h = 1;
    item->flags = 0xA93;
    item->p_cam_ctx = (u32)pCamCtx->item0_tiles;
    item->p_cam_ctx_f0_c = (u32)pCamCtx->item0_coords;
    item->shadow_dx = -0xE;
    item->shadow_dy = 0x12;
    item->shadow_alpha = 0x80;
    item->scale_x = ((f32)((s16)canvas_display_mode_cfg_block.w) * 0.9f) / 416.0f;
    item->scale_y = ((f32)((s16)canvas_display_mode_cfg_block.h) * 0.8f) / 224.0f;
    item->pos_x = 0.0f;
    item->pos_y = item->scale_y * -50.0f;

    x = 0;
    for (i = 0; i < 10; i++) {
        u16 val = pCamCtx->texmat_ids[(F5_PTR_LOAD(F5_PTR_LOAD((&wp_ctx_ptr), F5_PTR_CELL(WpInner)), WpInner))->texmat_ids_idx[i]];
        InstRec *tbl;
        InstRec *rec;
        u8 w;
        u8 h;
        s32 next_x;
        u32 off;
        pCamCtx->item0_tiles[i] = val;
        if (level_treasure_is_found(mode_cell_ptr, i) == 0) {
            pCamCtx->item0_tiles[i] |= 0x4000;
        }
        tbl = (InstRec *)inst_rec_tbl;
        off = ((OptionsTexMatEntry *)texmat_table)[val].texmat_table_word * sizeof(InstRec);
        rec = (InstRec *)(off + (u32)tbl);
        w = rec->w;
        h = rec->h;
        pCamCtx->item0_coords[i].x = x;
        next_x = x + 4;
        x = w + next_x;
        pCamCtx->item0_coords[i].y = -h;
    }

    for (i = 0; i < 10; i++) {
        pCamCtx->item0_coords[i].x -= x >> 1;
    }

    item = ((Rs3dLoHudItem *)&pCamCtx->item1);
    item->p_cam_ctx = (u32)(&pCamCtx->item1_tile);
    item->h = 1;
    item->w = 1;
    item->scale_x = ((f32)((s16)canvas_display_mode_cfg_block.w) * 1.3f) / 416.0f;
    item->scale_y = ((f32)((s16)canvas_display_mode_cfg_block.h) * 0.8f) / 224.0f;
    item->pos_x = item->scale_x * -64.0f;
    item->pos_y = item->scale_y * -10.0f;
    item->flags = 3;
    pCamCtx->item2_coords[1].x = 0x40;

    item = ((Rs3dLoHudItem *)&pCamCtx->item2);
    item->p_cam_ctx = (u32)pCamCtx->item2_tiles;
    item->p_cam_ctx_f0_c = (u32)pCamCtx->item2_coords;
    item->w = 2;
    item->h = 1;
    item->scale_x = ((f32)((s16)canvas_display_mode_cfg_block.w) * 1.3f) / 416.0f;
    item->scale_y = ((f32)((s16)canvas_display_mode_cfg_block.h) * 0.8f) / 224.0f;
    item->pos_x = item->scale_x * -64.0f;
    item->pos_y = item->scale_y * -10.0f;
    item->shadow_dx = -0x18;
    item->shadow_dy = 0x18;
    item->shadow_alpha = 0x80;
    item->flags = 0x293;

    total = total_treasure_points_calc();
    ptr = texmat_link_consumer_b(pCamCtx->item1_tile);
    limit = (s32)((f32)total / 7.87f);
    for (i = 1; i < 0x100; i++) {
        if (i < limit) {
            ptr[i] |= F5_BE16(1);
        } else {
            ptr[i] &= ~F5_BE16(1);
        }
    }
}
/* --- member 13: inv_treasures_panel_render --- */


void inv_treasures_panel_render(HudCtx *ctx, GfxMatrixListNode *q, f32 alpha) {
    Rs3dLoPalItem *p;
    Rs3dLoPalItem *old;

    p = ((Rs3dLoPalItem *)&ctx->item0);
    p->r = 0xFF;
    p->g = 0xF8;
    p->b = 0xF0;
    p->a = (u32)(alpha * 255.0f);
    p->r2 = 0x30;
    p->g2 = 0x30;
    p->shadow_b = 0x30;
    p->shadow_a = (u32)(alpha * 160.0f);
    old = F5_PTR(Rs3dLoPalItem, q->matrix_buf_or_pal_item_ptr);
    q->matrix_buf_or_pal_item_ptr = (u32)p;
    p->next = (u32)old;

    p = ((Rs3dLoPalItem *)&ctx->item1);
    p->r = 0xE0;
    p->g = 0xD0;
    p->b = 0xC0;
    p->a = (u32)(alpha * 208.0f);
    old = F5_PTR(Rs3dLoPalItem, q->matrix_buf_or_pal_item_ptr);
    q->matrix_buf_or_pal_item_ptr = (u32)p;
    p->next = (u32)old;

    p = ((Rs3dLoPalItem *)&ctx->item2);
    p->r = 0xFF;
    p->g = 0xFF;
    p->b = 0xFF;
    p->a = (u32)(alpha * 224.0f);
    old = F5_PTR(Rs3dLoPalItem, q->matrix_buf_or_pal_item_ptr);
    q->matrix_buf_or_pal_item_ptr = (u32)p;
    p->next = (u32)old;
}
/* --- member 14: options_menu_state_tick_and_render --- */
/* wave78: exact=3192/3340B (+1804B) op=3320/3340B dist=99.06% dw=41 | gcc295_fpfix_o2_r4k_asn64 */


s32 options_menu_state_tick_and_render(HudCtx *ctx, WorldCtx *rctx) {
    u32 cr;
    u32 cg;
    u32 cb;
    s32 i;
    s8 prev;
    s8 cur;
    Rs3dLoMenuItem *item;
    u8 *vol = g_audio_gain_volumes;

    switch (((s8)ctx->state)) {
    case OPTIONS_MENU_STATE_FADE_IN:
        ctx->fade_t += frame_dt * 2.5f;
        if (ctx->fade_t >= 1.0f) {
            ctx->fade_t = 1.0f;
            ctx->state = 3;
        }
        break;

    case OPTIONS_MENU_STATE_FADE_OUT: {
        f32 rate;
        if (ctx->exit_action == 11 && ctx->exit_confirm_lock != 0) {
            f32 f;
            rate = 1.0f;
            item = ((Rs3dLoMenuItem *)&ctx->banner[0]);
            f = (ctx->fade_t < 0.0f) ? 0.0f : ctx->fade_t;
            item->r = (u8)(u32)(f * 128.0f);
            item->g = (u8)(u32)(f * 93.0f);
            item->b = (u8)(u32)(f * 64.0f);
        } else {
            rate = 2.5f;
        }
        ctx->fade_t -= frame_dt * rate;
        if (ctx->fade_t <= -0.5f) {
            ctx->fade_t = 0.0f;
            ctx->state = 3;
            if (ctx->exit_action != 10) {
                if (ctx->exit_action == 11) {
                    return -2;
                }
            } else {
                options_menu_rows_build(ctx, ctx->next_mode);
                options_first_selectable_row_select(ctx);
                sithSoundMixer_PlaySound(0x16C, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                ctx->state = 1;
            }
        }
        break;
    }

    case OPTIONS_MENU_STATE_ACTIVE:
        if (input_pressed_buttons(0) & F5_PAD_STICK_UP) {
            prev = ctx->cur_row;
            do {
                ctx->cur_row--;
                if (ctx->cur_row < 0) {
                    ctx->cur_row = ((s8)ctx->row_count) - 1;
                }
                cur = ctx->cur_row;
            } while (((u8)ctx->row_ids[cur]) < 2);
            if (prev != cur) {
                ctx->pulse_t = 0.0f;
                sithSoundMixer_PlaySound(0x16D, 0, 0, 0.7f, 0, 0, 0, 0, 0);
            }
        } else if (input_pressed_buttons(0) & F5_PAD_STICK_DOWN) {
            prev = ctx->cur_row;
            do {
                ctx->cur_row++;
                if (ctx->cur_row >= ((s8)ctx->row_count)) {
                    ctx->cur_row = 0;
                }
                cur = ctx->cur_row;
            } while (((u8)ctx->row_ids[cur]) < 2);
            if (prev != cur) {
                ctx->pulse_t = 0.0f;
                sithSoundMixer_PlaySound(0x16D, 0, 0, 0.7f, 0, 0, 0, 0, 0);
            }
        } else if (ctx->exit_confirm_lock == 0 && (input_pressed_buttons(0) & L_TRIG)) {
            goto exit_menu;
        } else if (input_pressed_buttons(0) & (A_BUTTON | B_BUTTON | START_BUTTON)) {
            switch (((u8)ctx->row_ids[ctx->cur_row])) {
            case OPT_ROW_SAVE_GAME:
                sithSoundMixer_PlaySound(0x16E, 0, 0, 1.0f, 0, 0, 0, 0, 0);
            case OPT_ROW_CLOSE_MENU:
            exit_menu:
                ctx->exit_action = 11;
                ctx->state = 2;
                sithSoundMixer_PlaySound(0x16D, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                break;

            case OPT_ROW_RESTART_LEVEL:
            case OPT_ROW_ABORT_AND_SAVE:
            case OPT_ROW_ABORT_GAME:
            case OPT_ROW_RESTORE_LAST_SAVE:
                ctx->pending_row = ((u8)ctx->row_ids[ctx->cur_row]);
                ctx->prev_mode = ctx->mode_idx;
                ctx->exit_action = 10;
                ctx->next_mode = 2;
                ctx->state = 2;
                sithSoundMixer_PlaySound(0x16D, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                break;

            case OPT_ROW_CONTINUE_LEVEL:
                ctx->load_selected = 1;
                ctx->exit_action = 11;
                ctx->state = 2;
                sithSoundMixer_PlaySound(0x16D, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                break;

            case OPT_ROW_CONFIRM_NO_OR_BACK:
                if (ctx->prev_mode != -1) {
                    ctx->exit_action = 10;
                    ctx->next_mode = ctx->prev_mode;
                    ctx->state = 2;
                    ctx->prev_mode = -1;
                    sithSoundMixer_PlaySound(0x16D, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                } else {
                    goto exit_menu;
                }
                break;

            case OPT_ROW_GAME_SETTINGS:
                ctx->next_mode = 4;
                ctx->state = 2;
                ctx->exit_action = 10;
                ctx->prev_mode = ctx->mode_idx;
                sithSoundMixer_PlaySound(0x16D, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                break;

            case OPT_ROW_SOUND_SETTINGS:
                ctx->next_mode = 5;
                ctx->state = 2;
                ctx->exit_action = 10;
                ctx->prev_mode = ctx->mode_idx;
                sithSoundMixer_PlaySound(0x16D, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                break;

            case OPT_ROW_CONFIRM_YES:
                switch (((s8)ctx->pending_row)) {
                case OPT_ROW_RESTART_LEVEL:
                    pak_packet_cells_reset();
                    ctx->load_selected = 1;
                    ctx->exit_action = 11;
                    ctx->state = 2;
                    ctx->exit_confirm_lock = 1;
                    sithSoundMixer_PlaySound(0x16D, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                    break;

                case OPT_ROW_RESTORE_LAST_SAVE:
                    save_slot_load(g_mempak_cur_slot_idx);
                    ctx->load_selected = 1;
                    ctx->exit_action = 11;
                    ctx->state = 2;
                    ctx->exit_confirm_lock = 1;
                    break;

                case OPT_ROW_ABORT_AND_SAVE:
                    sithSoundMixer_PlaySound(0x16E, 0, 0, 0.7f, 0, 0, 0, 0, 0);
                    save_slot_write(g_mempak_cur_slot_idx);
                case OPT_ROW_ABORT_GAME:
                    ctx->quit_selected = 1;
                    ctx->exit_action = 11;
                    ctx->state = 2;
                    ctx->exit_confirm_lock = 1;
                    sithSoundMixer_PlaySound(0x16D, 0, 0, 1.0f, 0, 0, 0, 0, 0);
                    break;

                case OPT_ROW_SAVE_GAME:
                    sithSoundMixer_PlaySound(0x16E, 0, 0, 0.7f, 0, 0, 0, 0, 0);
                    save_slot_write(g_mempak_cur_slot_idx);
                    ctx->save_and_resume = 1;
                    goto exit_menu;
                }
                break;

            case OPT_ROW_TOGGLE_OPTION: {
                u8 bit = (((u8)ctx->row_sub[ctx->cur_row]))[rs3d_lo_opt_entry_entries].bit;
                g_engine_game_state.opt_flags.flags[bit >> 5] ^= 1 << (bit & 0x1F);
                audio_master_volumes_apply();
                options_menu_rows_build(ctx, ctx->mode_idx);
                sndFXStartEx(0x1BE, 0x37, 0x40, 0);
                break;
            }

            case OPT_ROW_VOLUME_SLIDER:
                ctx->prev_vol_2 = g_engine_game_state.gain_b[2];
                ctx->prev_vol_1 = g_engine_game_state.gain_b[1];
                ctx->voice_handle = -1;
                ctx->slider_idx = ctx->cur_row;
                ctx->state = 4;
                sndFXStartEx(0x1BE, 0x37, 0x40, 0);
                break;

            default:
                sithSoundMixer_PlaySound(0x2F6, 0, 0, 0.35f, 0, 0, 0, 0, 0);
                break;
            }
        }
        break;

    case OPTIONS_MENU_STATE_SLIDER_ACTIVE:
        ctx->slider_t += 2.0f * frame_dt;
        if (ctx->slider_t > 1.0f) {
            ctx->slider_t = 1.0f;
        }
        if (ctx->voice_handle != -1 && sndStreamCheck(ctx->voice_handle) == 0) {
            ctx->voice_handle = -1;
        }
        if (input_pressed_buttons(0) & (A_BUTTON | B_BUTTON | START_BUTTON)) {
            sndFXStartEx(0x1AA, 0x41, 0x40, 0);
            ctx->state = 5;
        }
        if (ctx->prev_vol_1 != vol[1] && !(input_held_buttons(0) & (F5_PAD_LEFT | F5_PAD_RIGHT))) {
            sndFXStartEx((rand_next() & 3) | 0x1F0, 0x7F, 0x40, 0);
            ctx->prev_vol_1 = vol[1];
        }
        if (ctx->prev_vol_2 != vol[2] && !(input_held_buttons(0) & (F5_PAD_LEFT | F5_PAD_RIGHT)) && ctx->voice_handle == -1) {
            u16 snd = menu_state_table[(s16)(rand_next() % 3)];
            ctx->voice_handle = sndStreamAlloc(snd, 0x2AF8, 0x80, audio_voice_volume_scale(0x50), 0x40, 0x40, 0, 0);
            ctx->prev_vol_2 = vol[2];
        }
        if (input_held_buttons(0) & F5_PAD_LEFT) {
            if (vol[ctx->slider_idx] != 0) {
                vol[ctx->slider_idx]--;
                audio_master_volumes_apply();
            }
        }
        if (input_held_buttons(0) & F5_PAD_RIGHT) {
            if (vol[ctx->slider_idx] < 0x7F) {
                vol[ctx->slider_idx]++;
                audio_master_volumes_apply();
            }
        }
        break;

    case OPTIONS_MENU_STATE_SLIDER_CLOSE:
        ctx->slider_t -= 2.0f * frame_dt;
        if (ctx->slider_t < 0.0f) {
            ctx->slider_t = 0.0f;
            ctx->state = 3;
        }
        break;
    }

    for (i = 0; i < ((s8)ctx->row_count); i++) {
        f32 fade = ctx->fade_t;
        f32 w;
        f32 e;
        f32 fi;
        item = F5_PTR(Rs3dLoMenuItem, ctx->row_objs[i]);

        {
            u32 a;
            if (fade < 0.0f) {
                a = 0;
            } else {
                a = (u32)(fade * 255.0f);
            }
            item->a = (u8)a;
        }

        if (ctx->mode_idx == 5 && i == ctx->slider_idx && ctx->slider_t > 0.0f) {
            item->a = (u8)(u32)((f32)item->a * (1.0f - ctx->slider_t));
        }

        if (i == ctx->cur_row) {
            ctx->pulse_t += frame_dt;
            sine_ramp_triple_compute(&cr, &cg, &cb, ctx->pulse_t);
            item->r = (u8)cr;
            item->g = (u8)cg;
            item->b = (u8)cb;
        } else if (((u8)ctx->row_ids[i]) == 0) {
            item->r = 0xE0;
            item->g = 0xD0;
            item->b = 0xC0;
        } else {
            item->r = tween_target_red_b.r;
            item->g = tween_target_red_b.g;
            item->b = tween_target_red_b.b;
        }

        w = (f32)((s16)canvas_display_mode_cfg_block.w);
        e = math_ease_in_out_quad(1.0f - ctx->open_t);
        fi = (f32)(i + 1);
        item->x_off = ((i & 1) ? (-w * e) : (w * e)) * fi * 0.07f;

        if (item->a != 0) {
            Rs3dLoMenuItem *prev = rctx->head_base;
            rctx->head_base = item;
            item->next = (u32)prev;
        }
    }

    if (ctx->mode_idx == 3) {
        inv_treasures_panel_render(ctx, rctx, (ctx->fade_t < 0.0f) ? 0.0f : ctx->fade_t);
    }

    if (ctx->slider_t != 0.0f) {
        u8 idx = ctx->slider_idx;
        Rs3dLoMenuItem *item = F5_PTR(Rs3dLoMenuItem, ctx->row_objs[idx]);
        options_volume_slider_render(ctx, rctx, ctx->slider_t, ((f32)F5_PTR(Rs3dLoItemMetric, item->metric)->h * item->scale) + 1.0f, g_audio_gain_volumes[idx]);
    }

    return -1;
}

/* --- member 15: options_menu_rows_build --- */


static __inline__ void add_row(HudCtx *ctx, s32 str, f32 y, s8 id) {
    s8 idx = ctx->row_count++;
    text_string_layout_build(F5_PTR(void, str), 0.5f, y, F5_PTR(void, ctx->layout_ctx), F5_PTR(void, ctx->row_objs[idx]), 1);
    ctx->row_ids[idx] = id;
}

static __inline__ s32 test_opt_flag(u8 b) {
    return g_engine_game_state.opt_flags.flags[b >> 5] & (1 << (b & 0x1F));
}
static __inline__ s32 get_opt_str(s32 idx) {
    Rs3dLoOptionsToggleEntry *opt = &((Rs3dLoOptionsToggleEntry *)rs3d_lo_opt_entry_entries)[idx];
    s32 str_id;
    if (test_opt_flag(opt->bit)) {
        str_id = opt->on_str;
    } else {
        str_id = ((Rs3dLoOptionsToggleEntry *)rs3d_lo_opt_entry_entries)[idx].off_str;
    }
    return str_table_get(str_id);
}

static __inline__ void add_opt_row(HudCtx *ctx, s32 idx, f32 y) {
    s32 str = get_opt_str(idx);
    s8 row = ctx->row_count++;
    text_string_layout_build(((u32)str), 0.5f, y, F5_PTR(void, ctx->layout_ctx), F5_PTR(void, ctx->row_objs[row]), 1);
    ctx->row_ids[row] = 0xE;
    ctx->row_sub[(s8)ctx->row_count - 1] = idx;
}

void options_menu_rows_build(HudCtx *ctx, u32 mode_idx) {
    Rs3dLoPadSlot *slot;
    s32 has_pad;
    s32 str1, str2, str3;
    s32 val;
    u8 opt_slot;
    u8 *buf;
    (void)&opt_slot;

    ctx->row_count = 0;
    ctx->mode_idx = (s8)mode_idx;
    slot = save_slot_ptr_if_occupied(g_engine_game_state.cur_pad);
    if (slot != NULL) {
        s32 tmp = 0;
        if ((slot->flags >> 3) == mode_cell_ptr) {
            s32 id = slot->active_id;
            tmp = (id != 0);
        }
        has_pad = tmp;
    } else {
        has_pad = 0;
    }

    switch (mode_idx) {
    case OPTIONS_PAGE_DEATH_PAUSE:
        if (has_pad != 0) {
            add_row(ctx, str_table_get(0x81), 0.3f, 2);
            add_row(ctx, str_table_get(0x84), 0.4f, 3);
            add_row(ctx, str_table_get(0x8B), 0.5f, 0xD);
            add_row(ctx, str_table_get(0x85), 0.6f, 4);
            add_row(ctx, str_table_get(0x86), 0.7f, 5);
        } else {
            add_row(ctx, str_table_get(0x81), 0.35f, 2);
            add_row(ctx, str_table_get(0x84), 0.45f, 3);
            add_row(ctx, str_table_get(0x85), 0.55f, 4);
            add_row(ctx, str_table_get(0x86), 0.65f, 5);
        }
        break;
    case OPTIONS_PAGE_MAIN:
        if (has_pad != 0) {
            add_row(ctx, str_table_get(0x84), 0.15f, 3);
            add_row(ctx, str_table_get(0x8B), 0.25f, 0xD);
            add_row(ctx, str_table_get(0x85), 0.35f, 4);
            add_row(ctx, str_table_get(0x86), 0.45f, 5);
            add_row(ctx, str_table_get(0x83), 0.6f, 6);
            add_row(ctx, str_table_get(0x82), 0.7f, 7);
            add_row(ctx, str_table_get(0x87), 0.85f, 0xB);
        } else {
            add_row(ctx, str_table_get(0x84), 0.19999999f, 3);
            add_row(ctx, str_table_get(0x85), 0.3f, 4);
            add_row(ctx, str_table_get(0x86), 0.4f, 5);
            add_row(ctx, str_table_get(0x83), 0.55f, 6);
            add_row(ctx, str_table_get(0x82), 0.65f, 7);
            add_row(ctx, str_table_get(0x87), 0.8f, 0xB);
        }
        break;
    case OPTIONS_PAGE_CONFIRM:
        add_row(ctx, str_table_get(0x88), 0.375f, 1);
        add_row(ctx, str_table_get(0x89), 0.525f, 8);
        add_row(ctx, str_table_get(0x8A), 0.625f, 9);
        break;
    case OPTIONS_PAGE_GAME_STATS:
        val = level_treasures_found_count(mode_cell_ptr);
        buf = ctx->buf_a;
        str1 = str_table_get(val + 0x75);
        str2 = str_table_get(val < 2 ? 0x1B : 0x1C);
        str3 = str_table_get(0x8C);
        sprintf(buf, "%s %s %s%c", str1, str2, str3, (val == 10) ? 0x21 : 0);
        val = total_treasure_points_calc();
        buf = ctx->buf_b;
        if (val == 0x7D0) {
            sprintf(buf, "%s %s!", str_table_get(0x7F), str_table_get(0x8D));
        } else if (val == 0) {
            sprintf(buf, "%s %s", str_table_get(0x75), str_table_get(0x8D));
        } else {
            sprintf(buf, "%s %ld %s", str_table_get(0x8E), val, str_table_get(0x8D));
        }
        val = sithInventory_GetInventory(0x24);
        buf = ctx->buf_c;
        sprintf(buf, "%s: %ld", str_table_get(0x8F), val);
        add_row(ctx, (s32)ctx->buf_a, 0.35f, 0);
        add_row(ctx, (s32)ctx->buf_b, 0.61f, 0);
        add_row(ctx, (s32)ctx->buf_c, 0.775f, 0);
        add_row(ctx, str_table_get(0x87), 0.975f, 0xB);
        inv_treasures_panel_build(ctx);
        break;
    case OPTIONS_PAGE_GAME_SETTINGS:
        add_opt_row(ctx, 0, 0.375f);
        add_opt_row(ctx, 1, 0.475f);
        add_row(ctx, str_table_get(0x87), 0.625f, 9);
        break;
    case OPTIONS_PAGE_SOUND_SETTINGS:
        add_row(ctx, str_table_get(0x98), 0.27499998f, 0xF);
        add_row(ctx, str_table_get(0x99), 0.375f, 0xF);
        add_row(ctx, str_table_get(0x9A), 0.475f, 0xF);
        add_opt_row(ctx, 2, 0.575f);
        add_row(ctx, str_table_get(0x87), 0.725f, 9);
        break;
    }
}

/* --- member 16: options_volume_slider_ctx_create --- */

Rs3dLoCaptionCtx *options_volume_slider_ctx_create(HudCtx *pCaptionSrcCtx) {
    Rs3dLoCaptionCtx *ctx = (Rs3dLoCaptionCtx *)heap_alloc(0x84, 0);
    LayerRec *layer;
    LayerRec *s40;
    f32 sx, sy, ox;
    mem_zero_dcache(ctx, 0x84);
    ctx->slider_tex_id = tex_desc_load_register("slider_rectangle", 0, 0);
    sx = ((f32)((s16)canvas_display_mode_cfg_block.w) * 0.9f) / 416.0f;
    layer = &ctx->bar_layer;
    s40 = &ctx->track_layer;
    layer->scale_x = sx;
    s40->scale_x = sx;
    sy = ((f32)((s16)canvas_display_mode_cfg_block.h) * 1.3f) / 448.0f;
    s40->flags |= 3;
    F5_PTR_STORE(&(layer->tile_table), void, &ctx->slider_tex_id);
    F5_PTR_STORE(&(s40->tile_table), void, &ctx->slider_tex_id);
    layer->scale_y = sy;
    layer->w = 1;
    s40->w = 1;
    ox = s40->scale_x * -64.0f;
    layer->h = 1;
    s40->h = 1;
    layer->flags |= 0x283;
    s40->scale_y = sy;
    layer->pos_x = ox;
    s40->pos_x = ox;
    layer->shadow_dx = 0x1B;
    layer->shadow_dy = 0x18;
    layer->alpha = 0x80;
    *(Rs3dLoRgba *)&ctx->track_layer.r = caption_mixer_const_c_w;
    *(Rs3dLoRgba *)&ctx->bar_layer.r = caption_mixer_const_a_w;
    ctx->off_label_node = (u32)text_object_alloc_init(4, 1, -0xA, 0xA);
    F5_PTR_STORE(&(ctx->max_label_node), F5_PTR_CELL(Rs3dLoTextNode), text_object_alloc_init(4, 1, -0xA, 0xA));
    text_string_layout_build("Off", 0.0f, 0.0f, F5_PTR(void, pCaptionSrcCtx->layout_ctx), F5_PTR(Rs3dLoTextNode, ctx->off_label_node), 0x11);
    text_string_layout_build("Max", 0.0f, 0.0f, F5_PTR(void, pCaptionSrcCtx->layout_ctx), F5_PTR(Rs3dLoTextNode, ctx->max_label_node), 0x11);
    text_object_canvas_pos_set(F5_PTR(Rs3dLoTextNode, ctx->off_label_node), 0.5f, 0.6f);
    text_object_canvas_pos_set(F5_PTR(Rs3dLoTextNode, ctx->max_label_node), 0.5f, 0.6f);
    F5_PTR(Rs3dLoTextNode, ctx->off_label_node)->r = tween_target_red_b.r;
    F5_PTR(Rs3dLoTextNode, ctx->off_label_node)->g = tween_target_red_b.g;
    F5_PTR(Rs3dLoTextNode, ctx->off_label_node)->b = tween_target_red_b.b;
    F5_PTR(Rs3dLoTextNode, ctx->max_label_node)->r = tween_target_red_b.r;
    F5_PTR(Rs3dLoTextNode, ctx->max_label_node)->g = tween_target_red_b.g;
    F5_PTR(Rs3dLoTextNode, ctx->max_label_node)->b = tween_target_red_b.b;
    return ctx;
}
/* --- member 17: vi_grayscale_buf_size_calc --- */

int vi_grayscale_buf_size_calc(void)

{
  u32 raw_counter;
  
  raw_counter = coldtbl_wh_frame_size_bytes();
  return ((raw_counter >> 2) + 0xff & 0xffffff00) + 0x7800;
}

/* --- member 18: inv_menu_close --- */

void inv_menu_close(Rs3dLoSceneBuildArg *pSceneCtx, Rs3dCamRangeParams *pBootCtx) {
    osRecvMesg(F5_PTR(void, F5_PTR(WpAsyncTaskCtx, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx)->mesg), 0, 1);
    present_barrier_and_frame_record_drain();
    if (g_sith_mempakExpansionEnabled == 0) {
        attract_state_word_set_b(4);
    }
    obj_flag1_set_inverted(F5_PTR(void, ((WorldCtx *)world_ptr)->color_ramp), 1);
    ctx_record_snapshot_adopt(((s32)((WorldCtx *)world_ptr)->mesh_mgr), pSceneCtx->snapshot_adopt_u32);
    tex_atlas_reload_pump(((s32)((WorldCtx *)world_ptr)->atlas_ctx));
    hud_action_mode_set(((s32)((WorldCtx *)world_ptr)->sprite_tex), -1, -1);
    switch (pSceneCtx->menu_mode) {
    case INGAME_MENU_MODE_INVENTORY:
        inv_menu_close_sync_hud(pSceneCtx);
        break;
    case INGAME_MENU_MODE_OPTIONS:
        options_menu_close_and_save(pSceneCtx);
        break;
    }
    osSendMesg(F5_PTR(void, F5_PTR(WpAsyncTaskCtx, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx)->mesg), 0, 0);
    pBootCtx->cam_near_z = pSceneCtx->saved_near_z;
    pBootCtx->cam_far_z = pSceneCtx->saved_far_z;
    sithSoundMixer_FlushPendingFades(0.3f);
    sithSoundMixer_FadeVolume(pSceneCtx->snd_chan_handle, 0.0f, 3.0f);
    pad_record_flags_clear_by_channel(0);
}
/* --- member 19: JonesHud_InventoryItemChanged --- */


void JonesHud_InventoryItemChanged(s32 menuEntryIdArgCls) {
    HudCtx *sub = ((HudCtx *)((WorldCtx *)world_ptr)->tex_rec_sub);
    s32 idx = inv_item_index_by_id_find(sub, menuEntryIdArgCls);
    s32 sound_id;
    if (sithInventory_GetInventory(menuEntryIdArgCls) != 0) {
        switch (idx) {
        case JONESHUD_MENU_WEAP_MAUSER:
            idx = 0xC;
            break;
        case JONESHUD_MENU_WEAP_SUBMACHINE:
            idx = 0xD;
            break;
        case JONESHUD_MENU_WEAP_SIMONOV:
            idx = 0xE;
            break;
        case JONESHUD_MENU_WEAP_TOKAREV:
            idx = 0xF;
            break;
        case JONESHUD_MENU_WEAP_SHOTGUN:
            idx = 0x10;
            break;
        case JONESHUD_MENU_WEAP_BAZOOKA:
            idx = 0x11;
            break;
        }
    }
    sound_id = 0x2FB;
    if ((u32)(idx - 0x1B) < 0xCU) {
        sound_id = 0x170;
    }
    sithSoundMixer_PlaySound(sound_id, 0, 0, 1.4f, 0, 0, 0.0f, 0.0f, 8);
    hud_pickup_anim_start(((WorldCtx *)world_ptr)->sprite_tex, idx, (s32)(s16)F5_PTR(HudMsgSlot, sub->msg_slots)[idx].dl_id);
}

/* --- member 20: inv_item_index_by_id_find --- */

u32 inv_item_index_by_id_find(void *menu_ctx, s32 want_id) {
    u32 entry_idx;
    void *entry_ptr;

    entry_idx = 0;
    entry_ptr = F5_PTR(void, ((HudCtx *)menu_ctx)->msg_slots);
loop_1:
    if ((((HudMsgSlot *)entry_ptr)->slot_id) != want_id) {
        entry_idx += 1;
        entry_ptr += 4;
        if (entry_idx >= 0x86U) {
            return -1U;
        }
        goto loop_1;
    }
    return entry_idx;
}

/* --- member 21: inv_menu_close_sync_hud --- */

void inv_menu_close_sync_hud(s32 menuActorAddr) {
    s32 menuActionIdWord;
    s32 worldActionIdWord;
    s32 worldCtxAddr;
    s32 tableActionWord;
    s8 curActorModeByte;

    curActorModeByte = (F5_PTR(SithThing, *(F5_PTR_LOAD((&cur_actor_ptr), s32)))->curWeaponID);
    worldCtxAddr = ((WorldCtx *)world_ptr)->sprite_tex;
    if (curActorModeByte == 0) {
        menuActionIdWord = F5_PTR(HudCtx, menuActorAddr)->saved_action_id;
        if ((menuActionIdWord != 0xFF) && (g_game_options_flags & 1)) {
            inv_menu_item_activate(F5_PTR(void, menuActorAddr), menuActionIdWord);
        } else {
            hud_slot_item_set(worldCtxAddr, 1, 0);
        }
    } else {
        hud_slot_item_set(worldCtxAddr, 1, curActorModeByte | 0x8000);
        worldActionIdWord = F5_PTR(HudCtx, menuActorAddr)->active_slot_idx;
        if (worldActionIdWord != 0) {
            hud_slot_dim_flag_set(worldCtxAddr, worldActionIdWord, 1);
            tableActionWord = hud_slot_item_get(worldCtxAddr, F5_PTR(HudCtx, menuActorAddr)->active_slot_idx);
            if (tableActionWord != curActorModeByte) {
                inv_menu_item_activate(F5_PTR(void, menuActorAddr), inv_item_index_by_id_find(F5_PTR(void, menuActorAddr), tableActionWord));
            }
        }
    }
    hud_bars_vertical_layout_set(worldCtxAddr, 0);
}

/* --- member 22: options_mode_init --- */

void options_mode_init(HudCtx *optionsCtx, s32 optionsModeValue) {
    options_menu_rows_build(optionsCtx, optionsModeValue);
    options_first_selectable_row_select(optionsCtx);
    optionsCtx->fade_t = 0.0f;
    optionsCtx->state = 1;
    sithSoundMixer_PlaySound(0x16C, 0, 0, 1.0f, 0, 0, 0.0f, 0.0f, 0);
    optionsCtx->prev_mode = -1;
}

/* --- member 23: options_menu_close_and_save --- */

void options_menu_close_and_save(void *pad_rec_ptr) {
    (((HudCtx *)pad_rec_ptr)->mode_idx) = -1;
    eeprom_settings_sync_save();
}

/* --- member 24: inv_ring_item_is_available --- */


s32 inv_ring_item_is_available(HudCtx *keymapObjPtr, s32 keyCode) {
    s32 keyCodeCopy;
    s32 ret;
    if ((keyCode == 0x85) | (keyCode == 0x7E)) {
        ret = 0;
        goto out;
    }
    keyCodeCopy = keyCode;
    if ((keyCodeCopy == 0x80) | (keyCode == 0x29)) {
        ret = 0;
        goto out;
    }
    if ((keyCode == 0x82) | (keyCodeCopy == 0x83)) {
        ret = 0;
        goto out;
    }
    if (keyCodeCopy == 0x81) {
        ret = 0;
out:
        return ret;
    }
    if ((keyCodeCopy >= 0x7C) | (keyCodeCopy == 0x27)) {
        return 1;
    }
    return sithInventory_GetInventory(F5_PTR(HudMsgSlot, keymapObjPtr->msg_slots)[keyCodeCopy].slot_id) > 0;
}

/* --- member 25: options_first_selectable_row_select --- */


void options_first_selectable_row_select(Rs3dLoOptionsGe2SelectCtx *optionsCtxPtr) {
    optionsCtxPtr->idx = 0;
    while (optionsCtxPtr->arr[optionsCtxPtr->idx] < 2) {
        optionsCtxPtr->idx++;
    }
}

/* --- member 26: options_volume_slider_render --- */


void options_volume_slider_render(Rs3dLoCamScaledLinkCtx *pCamCtx, WorldCtx *pCamList, f32 alphaFloat, f32 elemYFloat, u8 scaleByte) {
    if (alphaFloat > 0.0f) {
        Rs3dLoCamHud *hud = F5_PTR(Rs3dLoCamHud, pCamCtx->hud);
        Rs3dLoCamElem *e1 = &hud->elem1;
        Rs3dLoCamElem *e0 = &hud->elem0;
        u32 a;
        Rs3dLoCamElem *prev;
        Rs3dLoCamElem *e3;
        Rs3dLoCamElem *e2;
        u8 alpha2;
        Rs3dLoCamElem *camElem;
        Rs3dLoCamElem *camElem2;
        f32 y2;

        e1->scale = (((((f32)scaleByte / 127.0f) * 0.9f) * (f32)((s16)canvas_display_mode_cfg_block.w)) / 416.0f);
        a = (u32)(alphaFloat * 255.0f);
        e0->alpha = a;
        e1->alpha = a;
        prev = F5_PTR(Rs3dLoCamElem, pCamList->head_base);
        e0->y = elemYFloat;
        e1->y = elemYFloat;
        F5_PTR_STORE(&pCamList->head_base, Rs3dLoCamElem, e0);
        e0->next = (u32)prev;
        if (e1->scale > 0.001f) {
            e1->next = (u32)e0;
            F5_PTR_STORE(&pCamList->head_base, Rs3dLoCamElem, e1);
        }
        e3 = F5_PTR(Rs3dLoCamElem, hud->elem3);
        alpha2 = e1->alpha;
        e2 = F5_PTR(Rs3dLoCamElem, hud->elem2);
        e3->alpha = alpha2;
        e2->alpha = alpha2;
        e2->x = ((f32)((s16)canvas_display_mode_cfg_block.w) * -76.0f) / 400.0f;
        e3->x = ((f32)((s16)canvas_display_mode_cfg_block.w) * 82.0f) / 400.0f;
        y2 = elemYFloat + (((f32)((s16)canvas_display_mode_cfg_block.h) * 17.0f) / 448.0f);
        {
            Rs3dLoCamElem *prev2;
            camElem = F5_PTR(Rs3dLoCamElem, hud->elem2);
            prev2 = F5_PTR(Rs3dLoCamElem, pCamList->head_base);
            camElem2 = F5_PTR(Rs3dLoCamElem, hud->elem3);
            camElem->next = (u32)prev2;
            camElem2->next = (u32)camElem;
            F5_PTR_STORE(&pCamList->head_base, Rs3dLoCamElem, camElem2);
        }
        e3->y = y2;
        e2->y = y2;
    }
}

/* --- member 27: basis_matrix_scaled_copy --- */


void basis_matrix_scaled_copy(rdMatrix34 *pOutMtx, rdMatrix34 *pInMtx, f32 scaleFloat, s32 handednessWord) {
    if (handednessWord == 1) {
        pOutMtx->rvec.y = pInMtx->lvec.x * scaleFloat;
        pOutMtx->lvec.y = pInMtx->lvec.y * scaleFloat;
        pOutMtx->uvec.y = pInMtx->lvec.z * scaleFloat;
        pOutMtx->rvec.z = pInMtx->uvec.x * scaleFloat;
        pOutMtx->lvec.z = pInMtx->uvec.y * scaleFloat;
        pOutMtx->uvec.z = pInMtx->uvec.z * scaleFloat;
        pOutMtx->rvec.x = (pInMtx->uvec.y * pInMtx->lvec.z - pInMtx->uvec.z * pInMtx->lvec.y) * scaleFloat;
        pOutMtx->lvec.x = (pInMtx->uvec.z * pInMtx->lvec.x - pInMtx->uvec.x * pInMtx->lvec.z) * scaleFloat;
        pOutMtx->uvec.x = (pInMtx->uvec.x * pInMtx->lvec.y - pInMtx->uvec.y * pInMtx->lvec.x) * scaleFloat;
    } else {
        pOutMtx->rvec.z = pInMtx->lvec.x * scaleFloat;
        pOutMtx->lvec.z = pInMtx->lvec.y * scaleFloat;
        pOutMtx->uvec.z = pInMtx->lvec.z * scaleFloat;
        pOutMtx->rvec.y = -pInMtx->uvec.x * scaleFloat;
        pOutMtx->lvec.y = -pInMtx->uvec.y * scaleFloat;
        pOutMtx->uvec.y = -pInMtx->uvec.z * scaleFloat;
        pOutMtx->rvec.x = (pInMtx->uvec.z * pInMtx->lvec.y - pInMtx->uvec.y * pInMtx->lvec.z) * scaleFloat;
        pOutMtx->lvec.x = (pInMtx->uvec.x * pInMtx->lvec.z - pInMtx->uvec.z * pInMtx->lvec.x) * scaleFloat;
        pOutMtx->uvec.x = (pInMtx->uvec.y * pInMtx->lvec.x - pInMtx->uvec.x * pInMtx->lvec.y) * scaleFloat;
    }
    pOutMtx->dvec.x = pInMtx->rvec.x;
    pOutMtx->dvec.y = pInMtx->rvec.y;
    pOutMtx->dvec.z = pInMtx->rvec.z;
}

/* --- member 28: matrix_scatter_copy_orthonormalize --- */

void matrix_scatter_copy_orthonormalize(rdMatrix34 *destMatrix, rdMatrix34 *srcMatrix) {
    destMatrix->rvec.x = srcMatrix->dvec.x;
    destMatrix->rvec.y = srcMatrix->dvec.y;
    destMatrix->rvec.z = srcMatrix->dvec.z;
    destMatrix->lvec.x = srcMatrix->rvec.y;
    destMatrix->lvec.y = srcMatrix->lvec.y;
    destMatrix->lvec.z = srcMatrix->uvec.y;
    destMatrix->uvec.x = srcMatrix->rvec.z;
    destMatrix->uvec.y = srcMatrix->lvec.z;
    destMatrix->uvec.z = srcMatrix->uvec.z;
    basis_orthonormalize((s32)destMatrix);
}

/* --- member 29: basis_orthonormalize --- */

void basis_orthonormalize(int orth_basis_rec_ptr)

{
  int copy_val_1;
  u8 swap_tmp_buf [64];
  
  copy_val_1 = orth_basis_rec_ptr + 0xc;
  vec3_normalize(copy_val_1);
  math_scalar_util_6(swap_tmp_buf,orth_basis_rec_ptr + 0x18,copy_val_1);
  vec3_normalize(swap_tmp_buf);
  math_scalar_util_6(orth_basis_rec_ptr + 0x18,copy_val_1,swap_tmp_buf);
  return;
}
