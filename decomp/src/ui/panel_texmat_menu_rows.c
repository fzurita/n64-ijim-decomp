/* MATCHING TIER-1 GROUP TU (7 fns): iq_shop_screen_run + iq_shop_ctx_create + iq_shop_items_render + iq_shop_menu_rows_update + iq_shop_carousel_item_render + iq_shop_purchases_commit + angle_sector_index_compute
   union 0x410a7220..0x410a9504 (8932 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_fpu_intrinsics.h"
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "types.h"

typedef enum TradingPostRow {
    TRADING_POST_ROW_RESET    = 0,
    TRADING_POST_ROW_CAROUSEL = 1,
    TRADING_POST_ROW_DONE     = 2
} TradingPostRow;

typedef enum TradingPostItemId {
    TRADING_POST_ITEM_MACHINE_PISTOL_AMMO = 0,
    TRADING_POST_ITEM_SUBMACHINE_GUN_AMMO = 1,
    TRADING_POST_ITEM_COMBAT_RIFLE_AMMO   = 2,
    TRADING_POST_ITEM_PISTOL_9MM_AMMO     = 3,
    TRADING_POST_ITEM_SHOTGUN_AMMO        = 4,
    TRADING_POST_ITEM_SATCHEL_CHARGE      = 5,
    TRADING_POST_ITEM_GRENADE             = 6,
    TRADING_POST_ITEM_BAZOOKA_AMMO        = 7,
    TRADING_POST_ITEM_MEDICINE            = 8,
    TRADING_POST_ITEM_FIRST_AID           = 9,
    TRADING_POST_ITEM_ANTI_VENOM_KIT      = 10,
    TRADING_POST_ITEM_HEALING_HERB        = 11,
    TRADING_POST_ITEM_MEDICINAL_SPRIG     = 12
} TradingPostItemId;

/* --- member 0 (head): iq_shop_screen_run --- */


extern u32 world_ptr;
extern u32 ctx_queue_slot_ptr;
extern f32 frame_dt;
extern u8 glyph_advance_deltas[];
extern MenuRowDesc menu_row_desc_table[];
extern F5ColorRGBA tween_target_red_b;

extern void frontend_canvas_init(s32, CanvasCtx *);
extern void world_ctx_level_change_init(void);
extern PanelCtxRec * iq_shop_ctx_create();
extern TextPageObj *text_page_record_assemble(const char *, s32, s16, s16, s16, s16);
extern TextPageObj *texture_loader_main(const char *, s32, s32, u8);
extern f32 vec3_normalize(f32 *);
extern void dl_ushort_table_ptr_set(RectCmd *);
extern void *heap_alloc(u32, u16);
extern s32 texmat_block_entries_instantiate(s32, void *);
extern void font_desc_constructor(s32, s32, s32);
extern u32 text_object_alloc_init(s32, u8, s32, s32);
extern void text_object_canvas_pos_set(void *, f32, f32);
extern u32 str_table_get(s32);
extern f32 text_string_layout_build(void *, f32, f32, s32, void *, s32);
extern void *font_loader(const char *, u8, s32);
extern void glyph_advance_deltas_apply(void *, void *);
extern void audio_seq_preload(void *, s32);
extern void audio_seq_play(void *, s32, s32);
extern f32 get_frame_delta_time(void);
extern void pad_records_pump(void);
extern void pad_edge_filter_per_channel(void);
extern s32 angle_sector_index_compute(PanelCtxRec *ctx, f32 *result_frac);
extern u32 sndFXStartEx(u16, u8, u8, u8);
extern u32 sndFXSurroundPanning(u32, u8);
extern u32 input_held_buttons(u32);
extern u32 input_pressed_buttons(s32);
extern void audio_seq_fade_volume(void *, s32, s32, f32);
extern void dc0_retry_wait(void);
extern void scene_mutex_lock(void);
extern void ring_cursor_zeroer(void);
extern void iq_shop_menu_rows_update(PanelCtxRec *ctx, CanvasCtx *parent, f32 fade);
extern s32 sprintf(char *, const char *, ...);
extern void iq_shop_items_render(PanelCtxRec *pPanelObj, GfxMatrixListNode *pListPair, f32 alphaFloat);
extern void dl_segment_begin(CanvasCtx *);
extern void dl_frame_seal(void);
extern void scene_mutex_unlock(void);
extern void frame_post_seal_gc(u32);
extern void iq_shop_purchases_commit();
extern void world_ctx_teardown(void);
extern void scene_teardown_sync(CanvasCtx *);

extern char g_iq_panel_bg_res_name[];
extern char g_iq_panel_fg_tex_name[];
extern char g_iq_panel_title_font_name[];
extern char g_iq_panel_body_font_name[];

extern EngineGameState g_engine_game_state;
extern void mem_zero_dcache(void *, s32);
extern void *dl_instance_create(s32, F5S32Long, s32);
extern PanelItemDef panel_texmat_menu_rows_wp_entry20_entries[];
extern void iq_shop_carousel_item_render(PanelCtxRec *arg0, F5_PTR_CELL(s32) *arg1, s32 arg2, f32 arg3);
extern void rs3d_forward_then_zero_trio();
extern f32 math_sin(f32 arg0);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern f32 math_ease_in_out_quad(f32 arg0);
extern void rot_matrix_angle_scaled_call(void *arg0, f32 arg1);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void dl_instance_set_alpha();
extern void group_entry_nodes_val_set_all();
extern void obj_scaled_float_pair_store(LayerRec *arg0, f32 arg1, f32 arg2);
extern void sine_ramp_triple_compute(s32 *, s32 *, s32 *, f32);
extern f32 fabsf(f32);
extern f32 float_fmod_wrap(f32 arg0, f32 arg1);
extern void rot_matrix_angle_neg_call(s32 arg0, f32 arg1);
extern f32 __cosf(f32 arg0);
extern void dl_instance_set_tint(void *arg0, void *arg1);
extern f32 time_accum_f;

void iq_shop_screen_run(void) {
    char buf[0x80];
    RectCmd rects[5];
    CanvasCtx canvas;
    s32 fade_in;
    f32 fade_t;
    f32 alpha;
    HudCtx *hud;
    PanelCtxRec *ctx;
    LayerRec *bg_layer;
    LayerRec *fg_layer;
    LayerRec *title_layer;
    void *title_font;
    s32 i;
    PanelSlotRec *slot;

    frontend_canvas_init(7, &canvas);
    world_ctx_level_change_init();
    hud = ((HudCtx *)((WorldCtx *)world_ptr)->tex_rec_sub);
    ctx = iq_shop_ctx_create(hud);

    bg_layer = text_page_record_assemble(g_iq_panel_bg_res_name, 5, 0x28, 0x51, 0, 0)->layer;
    bg_layer->scale_x = 1.0666667f;
    bg_layer->scale_y = 1.3827161f;
    bg_layer->pos_x = -256.0f;
    bg_layer->pos_y = -224.0f;
    bg_layer->flags |= 2;

    ctx->lights[0].dir[0] = -1.0f;
    ctx->lights[0].dir[2] = -1.0f;
    vec3_normalize(ctx->lights[0].dir);
    ctx->lights[0].enabled = 1;
    ctx->lights[0].next = &ctx->lights[1];
    ctx->lights[0].col[0] = 0.9f;
    ctx->lights[0].col[1] = 0.8f;
    ctx->lights[0].col[2] = 0.7f;

    ctx->lights[1].dir[0] = 1.0f;
    ctx->lights[1].dir[2] = 1.0f;
    vec3_normalize(ctx->lights[1].dir);
    ctx->lights[1].enabled = 1;
    ctx->lights[1].col[0] = 1.0f;
    ctx->lights[1].col[1] = 0.7f;
    ctx->lights[1].col[2] = 0.3f;

    ctx->lights[2].dir[0] = 0.2f;
    ctx->lights[2].dir[1] = 0.2f;
    ctx->lights[2].dir[2] = -1.0f;
    vec3_normalize(ctx->lights[2].dir);
    ctx->lights[2].enabled = 1;
    ctx->lights[2].col[0] = 0.3f;
    ctx->lights[2].col[1] = 0.7f;
    ctx->lights[2].col[2] = 1.0f;

    ctx->lights[3].dir[0] = -0.5f;
    ctx->lights[3].dir[1] = -0.5f;
    ctx->lights[3].dir[2] = -1.0f;
    vec3_normalize(ctx->lights[3].dir);
    ctx->lights[3].enabled = 1;
    ctx->lights[3].col[0] = 1.0f;
    ctx->lights[3].col[1] = 0.9f;
    ctx->lights[3].col[2] = 0.8f;
    canvas.light_list = (s32)&ctx->lights[0];
    rects[0].flags = 1;
    rects[0].x0 = 0x14;
    rects[0].x1 = 0x1EB;
    rects[0].y0 = 0x8C;
    rects[0].y1 = 0x132;
    rects[1].flags = 0x81;
    rects[1].x0 = 0x2A;
    rects[1].x1 = 0x1C2;
    rects[1].y0 = 0x32;
    rects[1].y1 = 0x74;
    canvas.fov = 35.0f;
    canvas.near_z = 0.9765625f;
    canvas.far_z = 4.6875f;
    dl_ushort_table_ptr_set(rects);

    fg_layer = texture_loader_main(g_iq_panel_fg_tex_name, 0x80, 0x10, 0)->layer;
    fg_layer->scale_x = 0.825f;
    fg_layer->scale_y = 1.12625f;
    fg_layer->pos_x = -219.2f;
    fg_layer->pos_y = -156.0f;
    fg_layer->flags |= 0x1003;

    texmat_block_entries_instantiate(hud->layout_ctx, heap_alloc(0x4000, 0));
    font_desc_constructor(hud->layout_ctx, -1, -6);

    for (i = 0; i < 3; i++) {
        LayerRec *l = text_object_alloc_init(0x60, 1, -0xA, 0x12);
        F5_PTR_STORE(&(ctx->row_layers[i]), LayerRec, l);
        l->flags |= 2;
        text_object_canvas_pos_set(l, 0.5f, 0.6f);
    }

    text_string_layout_build(str_table_get(0x66), 0.1f, 1.175f, hud->layout_ctx, (F5_PTR_LOAD(&(ctx->row_layers[0]), LayerRec)), 1);
    text_string_layout_build(str_table_get(0x67), 0.5f, 1.175f, hud->layout_ctx, (F5_PTR_LOAD(&(ctx->row_layers[2]), LayerRec)), 1);

    F5_PTR_STORE(&(ctx->pts_layer), LayerRec, text_object_alloc_init(0x80, 1, -0xA, 0x12));
    (F5_PTR_LOAD(&(ctx->pts_layer), LayerRec))->flags |= 2;
    text_object_canvas_pos_set((F5_PTR_LOAD(&(ctx->pts_layer), LayerRec)), 0.5f, 0.6f);

    title_font = font_loader(g_iq_panel_title_font_name, 0x18, 0);
    glyph_advance_deltas_apply(title_font, glyph_advance_deltas);
    title_layer = text_object_alloc_init(0x40, 1, -0x10, 0x14);
    text_string_layout_build(str_table_get(0x65), 0.5f, -0.27f, (s32)title_font, title_layer, 1);

    ctx->font_b = font_loader(g_iq_panel_body_font_name, 8, 0);
    font_desc_constructor((s32)ctx->font_b, -1, 0);

    fade_t = 0.0f;
    fade_in = 1;
    audio_seq_preload((void *)ctx_queue_slot_ptr, 0x85);
    audio_seq_play((void *)ctx_queue_slot_ptr, 0x85, 0x41);

    do {
        frame_dt = get_frame_delta_time();
        pad_records_pump();
        pad_edge_filter_per_channel();
        if (fade_t != 1.0f) {
            if (fade_in != 0) {
                fade_t += frame_dt * 2.5f;
                if (fade_t > 1.0f) {
                    fade_t = 1.0f;
                    fade_in = 0;
                }
            } else {
                fade_t -= frame_dt * 2.5f;
                if (fade_t < -0.2f) {
                    break;
                }
                if (fade_t == 1.0f) {
                    fade_t = 0.999999f;
                }
            }
        }

        if (fade_t < 0.0f) {
            alpha = 0.0f;
        } else if (fade_t > 1.0f) {
            alpha = 1.0f;
        } else {
            alpha = fade_t;
        }

        ctx->angle += ctx->vel * frame_dt;
        if (ctx->angle < 0.0f) {
            ctx->angle += 360.0f;
        } else if (ctx->angle >= 360.0f) {
            ctx->angle -= 360.0f;
        }

        ctx->cur_idx = angle_sector_index_compute(ctx, &ctx->cursor_frac);
        if (ctx->cur_idx != ctx->prev_idx) {
            ctx->slots[ctx->cur_idx].delay_t = 1.5f;
            ctx->slots[ctx->prev_idx].delay_t = 0.0f;
            ctx->prev_idx = ctx->cur_idx;
            ctx->blink_t = 0.0f;
            sndFXStartEx(0x16C, 0x4B, 0x40, 0);
        }

        {
            s32 damp = 1;
            if (ctx->active_row == 1) {
                if ((input_held_buttons(0) & F5_PAD_LEFT) || ctx->hold_l != 0) {
                    if (ctx->vel == 0.0f) {
                        ctx->vel = -75.0f;
                    }
                    ctx->vel -= frame_dt * 260.0f;
                    if (ctx->vel < -225.0f) {
                        ctx->vel = -225.0f;
                    }
                    if (ctx->hold_l == 0) {
                        ctx->hold_l = 1;
                    }
                    damp = 0;
                } else if ((input_held_buttons(0) & F5_PAD_RIGHT) || ctx->hold_r != 0) {
                    if (ctx->vel == 0.0f) {
                        ctx->vel = 75.0f;
                    }
                    ctx->vel += frame_dt * 260.0f;
                    if (ctx->vel > 225.0f) {
                        ctx->vel = 225.0f;
                    }
                    if (ctx->hold_r == 0) {
                        ctx->hold_r = 1;
                    }
                    damp = 0;
                }
            } else if (input_pressed_buttons(0) & (F5_PAD_LEFT | F5_PAD_RIGHT)) {
                ctx->active_row = (ctx->active_row == 0) * 2;
                sndFXStartEx(0x16C, 0x4B, 0x40, 0);
            }

            if (ctx->vel != 0.0f && damp != 0) {
                f32 dir = 1.0f;
                f32 abs_frac = fabsf(ctx->cursor_frac);
                if (ctx->vel < 0.0f) {
                    dir = -1.0f;
                }
                ctx->vel -= (dir * frame_dt) * 475.0f;
                if (fabsf(ctx->vel) < 75.0f) {
                    if (abs_frac < 0.02f) {
                        ctx->vel = 0.0f;
                    } else {
                        f32 min_v = dir * 75.0f;
                        ctx->vel = min_v;
                        if (abs_frac < 0.5f && abs_frac < ctx->prev_frac) {
                            ctx->vel = min_v * (abs_frac + abs_frac);
                        }
                    }
                }
            }
        }

        ctx->prev_frac = fabsf(ctx->cursor_frac);
        if (ctx->hold_l != 0) {
            ctx->hold_l--;
        }
        if (ctx->hold_r != 0) {
            ctx->hold_r--;
        }

        if ((input_pressed_buttons(0) & F5_PAD_UP) && ctx->active_row != 1) {
            ctx->active_row = 1;
            sndFXStartEx(0x16C, 0x4B, 0x40, 0);
        }
        if ((input_pressed_buttons(0) & F5_PAD_DOWN) && ctx->active_row == 1) {
            ctx->active_row = 2;
            sndFXStartEx(0x16C, 0x4B, 0x40, 0);
        }

        if (input_pressed_buttons(0) & (A_BUTTON | START_BUTTON)) {
            switch (ctx->active_row) {
            case TRADING_POST_ROW_RESET:
                if (ctx->dirty != 0) {
                    for (i = 0; i < ctx->count; i++) {
                        slot = &ctx->slots[i];
                        if (slot->cur_val != slot->prev_val) {
                            slot->cur_val = slot->prev_val;
                            if (slot->phase == 0.0f) {
                                slot->phase = frame_dt;
                            }
                        }
                    }
                    ctx->dirty = 0;
                    ctx->points = ctx->max_points;
                    sndFXStartEx(0x16A, 0x5A, 0x40, 0);
                } else {
                    sndFXStartEx(0x2F5, 0x5A, 0x40, 0);
                }
                break;
            case TRADING_POST_ROW_CAROUSEL:
                if (ctx->vel == 0.0f) {
                    MenuRowDesc *desc;
                    slot = &ctx->slots[ctx->cur_idx];
                    desc = &menu_row_desc_table[slot->id];
                    if (ctx->points >= (u32)(desc->mult * 10) && (u32)(slot->cur_val + desc->inc) < 0xFB) {
                        slot->cur_val += desc->inc;
                        ctx->points -= menu_row_desc_table[slot->id].mult * 10;
                        if (slot->phase == 0.0f) {
                            slot->phase = frame_dt;
                        }
                        sndFXStartEx(0xEC, 0x5A, 0x40, 0);
                        ctx->dirty = 1;
                    } else {
                        sndFXStartEx(0x2F5, 0x5A, 0x40, 0);
                    }
                }
                break;
            case TRADING_POST_ROW_DONE:
                sndFXSurroundPanning(sndFXStartEx(0x137, 0x41, 0, 0), 0);
                sndFXSurroundPanning(sndFXStartEx(0x137, 0x41, 0x7F, 0), 0);
                sndFXSurroundPanning(sndFXStartEx(0x137, 0x46, 0, 0), 0x7F);
                sndFXSurroundPanning(sndFXStartEx(0x137, 0x46, 0x7F, 0), 0x7F);
                audio_seq_fade_volume((void *)ctx_queue_slot_ptr, 0x85, 0, 0.7f);
                fade_t = 2.0f;
                break;
            }
        }

        dc0_retry_wait();
        scene_mutex_lock();
        ring_cursor_zeroer();

        F5_PTR_STORE(&(canvas.draw_list_head), void, 0);
        canvas.layer_rec_ptr = 0;
        F5_PTR_STORE(&(canvas.layer_head), void, NULL);
        iq_shop_menu_rows_update(ctx, &canvas, alpha);

        {
            LayerRec *pts = (F5_PTR_LOAD(&(ctx->pts_layer), LayerRec));
            const char *bytePtr = str_table_get(0x68);
            sprintf(buf, "%s %ld %s", bytePtr, ctx->points, str_table_get(0x69));
            text_string_layout_build(buf, 0.5f, 1.037f, hud->layout_ctx, (F5_PTR_LOAD(&(ctx->pts_layer), LayerRec)), 1);
            pts->r = (u8)(u32)(alpha * 224.0f);
            pts->g = (u8)(u32)(alpha * 208.0f);
            pts->b = (u8)(u32)(alpha * 192.0f);
            pts->a = 0xFF;
            {
                LayerRec *prev = (F5_PTR_LOAD(&(canvas.layer_head), void));
                F5_PTR_STORE(&(canvas.layer_head), void, pts);
                F5_PTR_STORE(&pts->next, LayerRec, prev);
            }
        }

        title_layer->flags |= 2;
        title_layer->r = (u8)(u32)((f32)tween_target_red_b.r * alpha);
        title_layer->g = (u8)(u32)((f32)tween_target_red_b.g * alpha);
        title_layer->b = (u8)(u32)((f32)tween_target_red_b.b * alpha);
        title_layer->a = 0xFF;
        {
            LayerRec *prev = (F5_PTR_LOAD(&(canvas.layer_head), void));
            F5_PTR_STORE(&(canvas.layer_head), void, title_layer);
            F5_PTR_STORE(&title_layer->next, LayerRec, prev);
        }

        iq_shop_items_render(ctx, &canvas, alpha);

        fg_layer->r = (u8)(u32)(alpha * 95.0f);
        fg_layer->g = (u8)(u32)(alpha * 95.0f);
        fg_layer->b = (u8)(u32)(alpha * 95.0f);
        fg_layer->a = 0xA0;
        {
            LayerRec *prev = (F5_PTR_LOAD(&canvas.layer_rec_ptr, LayerRec));
            F5_PTR_STORE(&canvas.layer_rec_ptr, LayerRec, fg_layer);
            F5_PTR_STORE(&fg_layer->next, LayerRec, prev);
        }

        bg_layer->r = (u8)(u32)(alpha * 86.0f);
        bg_layer->g = (u8)(u32)(alpha * 60.0f);
        bg_layer->b = (u8)(u32)(alpha * 36.0f);
        {
            LayerRec *prev = (F5_PTR_LOAD(&canvas.layer_rec_ptr, LayerRec));
            F5_PTR_STORE(&canvas.layer_rec_ptr, LayerRec, bg_layer);
            F5_PTR_STORE(&bg_layer->next, LayerRec, prev);
        }

        dl_segment_begin(&canvas);
        dl_frame_seal();
        scene_mutex_unlock();
        frame_post_seal_gc(0xFF);
    } while (1);

    iq_shop_purchases_commit(ctx);
    world_ctx_teardown();
    scene_teardown_sync(&canvas);
}
/* --- member 1: iq_shop_ctx_create --- */

PanelCtxRec *iq_shop_ctx_create(HudCtx *pFillTemplateObj) {
    PanelCtxRec *ctx = heap_alloc(0x42C, 0);
    s32 count;
    s32 i;
    s32 r;

    mem_zero_dcache(ctx, 0x42C);
    count = 0;
    for (i = 0; i < 13; i++) {
        if (g_engine_game_state.slot_present[i] != 0 || i >= 8) {
            u8 idx;
            s32 val;
            ctx->slots[count].id = i;
            idx = menu_row_desc_table[i].tbl_id_byte;
            ctx->slots[count].entry_idx = idx;
            ctx->slots[count].msg_slot_id = (F5_PTR_LOAD(&(pFillTemplateObj->msg_slots), HudMsgSlot))[idx].slot_id;
            ctx->slots[count].dl_inst = (u32)dl_instance_create(0, (*(F5S32Long *)&((WorldCtx *)world_ptr)->mesh_mgr), (F5_PTR_LOAD(&(pFillTemplateObj->msg_slots), HudMsgSlot))[idx].dl_id);
            ctx->slots[count].alt_dl_inst = (u32)dl_instance_create(0, (*(F5S32Long *)&((WorldCtx *)world_ptr)->mesh_mgr), (F5_PTR_LOAD(&(pFillTemplateObj->msg_slots), HudMsgSlot))[idx].dl_id);
            ctx->slots[count].label = (LayerRec *)text_object_alloc_init(8, 1, -8, 6);
            switch (i) {
            case TRADING_POST_ITEM_MACHINE_PISTOL_AMMO:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_05;
                break;
            case TRADING_POST_ITEM_SUBMACHINE_GUN_AMMO:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_08;
                break;
            case TRADING_POST_ITEM_COMBAT_RIFLE_AMMO:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_06;
                break;
            case TRADING_POST_ITEM_PISTOL_9MM_AMMO:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_04;
                break;
            case TRADING_POST_ITEM_SHOTGUN_AMMO:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_09;
                break;
            case TRADING_POST_ITEM_SATCHEL_CHARGE:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_0c;
                break;
            case TRADING_POST_ITEM_GRENADE:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_0b;
                break;
            case TRADING_POST_ITEM_BAZOOKA_AMMO:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_0a;
                break;
            case TRADING_POST_ITEM_MEDICINE:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_31;
                break;
            case TRADING_POST_ITEM_FIRST_AID:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_30;
                break;
            case TRADING_POST_ITEM_ANTI_VENOM_KIT:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_2e;
                break;
            case TRADING_POST_ITEM_HEALING_HERB:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_26;
                break;
            case TRADING_POST_ITEM_MEDICINAL_SPRIG:
                val = (u8)g_engine_game_state.cfg_bytes_u.fields.cfg_slot_27;
                break;
            default:
                val = 0;
                break;
            }
            ctx->slots[count].prev_val = val;
            ctx->slots[count].cur_val = val;
            count++;
        }
    }
    ctx->count = count;
    r = angle_sector_index_compute(ctx, &ctx->cursor_frac);
    ctx->cur_idx = r;
    ctx->slots[r].delay_t = 3.0f;
    {
        EngineGameState *gs = &g_engine_game_state;
        ctx->points = ctx->max_points = (*(u16 *)&gs->cfg_bytes_u.fields.cfg_points);
    }
    ctx->blink_t = 0.0f;
    ctx->active_row = 1;
    for (i = 0; i < ctx->count; i++) {
        ctx->slots[i].spin_angle = ((f32)i * 360.0f) / (f32)ctx->count;
        ctx->slots[i].spin_vel = 25.0f;
    }
    return ctx;
}
/* --- member 2: iq_shop_items_render --- */


void iq_shop_items_render(PanelCtxRec *pPanelObj, GfxMatrixListNode *pListPair, f32 alphaFloat) {
    char buf[0x40];
    F5Vec3fPadded vecBuf0;
    F5Vec3fPadded vecBuf1;
    s32 i;

    for (i = 0; i < pPanelObj->count; i++) {
        PanelSpinSlotElem *elem = &pPanelObj->slots[i];
        PropInstHeader *inst;
        PanelSpinTransformNode *node;
        void *mat;
        PanelItemDef *tbl;
        f32 scale2;
        LayerRec *tobj;

        iq_shop_carousel_item_render(pPanelObj, pListPair, i, alphaFloat);
        inst = F5_PTR(PropInstHeader, elem->inst_record_ptr_u32);
        node = F5_PTR(PanelSpinTransformNode, inst->node84_or_entry84_array_ptr);
        mat = node->transform_mtx;
        tbl = &panel_texmat_menu_rows_wp_entry20_entries[pPanelObj->slots[i].entry_idx];

        vecBuf1.x = (f32)(s16)tbl->buf_x;
        vecBuf1.y = (f32)(s16)tbl->buf_y;
        vecBuf1.z = (f32)(s16)tbl->tex_idx;
        rs3d_forward_then_zero_trio(mat, &vecBuf1);

        scale2 = tbl->scale * 0.175f;
        if (elem->item_kind_u8 == 7) {
            scale2 *= 0.8f;
        }
        if (elem->item_kind_u8 >= 8) {
            scale2 *= 0.9f;
        }
        scale2 += math_sin(elem->spin_phase * F5_PI_F) * 0.15f;
        matrix_scale_mul(mat, scale2, scale2, scale2);

        if (0.0f < elem->spin_phase) {
            f32 v = elem->spin_phase + frame_dt * 1.2f;
            elem->spin_phase = v;
            if (1.0f < v) {
                elem->spin_phase = 0.0f;
            }
            rot_matrix_angle_scaled_call(mat, math_ease_in_out_quad(elem->spin_phase) * 360.0f);
        }

        sincos_rotate_buffer_scaled(mat, 97.5f);
        vecBuf0.x = ((f32)i * 0.11f - (f32)pPanelObj->count * 0.11f * 0.5f) + 0.02f;
        vecBuf0.y = -0.385f;
        vecBuf0.z = 2.0f;
        vec3_add_inplace(mat, vecBuf0.x, vecBuf0.y, vecBuf0.z);

        dl_instance_set_alpha(inst, (s32)(alphaFloat * 255.0f));
        group_entry_nodes_val_set_all(inst, ((u8 *)&pPanelObj->lights[3]));
        if (((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr)->bits_a[((u16)inst->id) >> 5] & (1 << (((u16)inst->id) & 0x1F))) {
            PanelSpinTransformNode *prev = ((PanelSpinTransformNode *)(F5_PTR_LOAD(&(pListPair->next), void)));
            F5_PTR_STORE(&(pListPair->next), void, node);
            node->prev_ptr = (u32)(prev);
        }

        sprintf(buf, "%ld", F5_PTR(void, elem->label_str_ptr_u32));
        text_string_layout_build(buf, 0.0f, 0.0f, pPanelObj->font_b, F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32), 0x11);
        obj_scaled_float_pair_store(F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32), (vecBuf0.x + 0.9f) * 0.555f, 0.015f);
        text_object_canvas_pos_set(F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32), 0.8f, 0.7f);

        if (F5_PTR(void, elem->label_str_ptr_u32) == F5_PTR(void, elem->alt_label_str_ptr_u32)) {
            F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32)->tint_byte_r_u8 = (u32)(alphaFloat * 224.0f);
            F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32)->tint_byte_g_u8 = (u32)(alphaFloat * 208.0f);
            F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32)->tint_byte_b_u8 = (u32)(alphaFloat * 192.0f);
        } else {
            F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32)->tint_byte_r_u8 = (u32)(alphaFloat * 96.0f);
            F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32)->tint_byte_g_u8 = (u32)(alphaFloat * 208.0f);
            F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32)->tint_byte_b_u8 = (u32)(alphaFloat * 64.0f);
        }

        tobj = F5_PTR(PanelSpinTextObj, elem->text_obj_ptr_u32);
        F5_PTR_STORE(&tobj->next, LayerRec, ((PanelSpinTextObj *)(F5_PTR_LOAD(&(pListPair->matrix_buf_or_pal_item_ptr), void))));
        F5_PTR_STORE(&(pListPair->matrix_buf_or_pal_item_ptr), void, tobj);
    }
}
/* --- member 3: iq_shop_menu_rows_update --- */


void iq_shop_menu_rows_update(PanelCtxRec *ctx, CanvasCtx *parent, f32 fade) {
    char outer_buf[128];
    char inner_buf[128];
    s32 r;
    s32 g;
    s32 b;
    s32 i;
    u8 id;
    f32 alpha;
    LayerRec *layer;
    LayerRec *prev;

    id = ctx->slots[ctx->cur_idx].id;
    if (menu_row_desc_table[id].str_b != -1) {
        s32 s = str_table_get(menu_row_desc_table[id].str_a);
        sprintf(inner_buf, "%s %s", s, str_table_get(menu_row_desc_table[id].str_b));
    } else {
        sprintf(inner_buf, "%s", str_table_get(menu_row_desc_table[id].str_a));
    }
    {
        s32 s = str_table_get(0x6A);
        sprintf(outer_buf, "%s\n%s %d %s", inner_buf, s, menu_row_desc_table[id].mult * 10, str_table_get(0x69));
    }
    text_string_layout_build(outer_buf, 0.5f, 0.8f, ((HudCtx *)((WorldCtx *)world_ptr)->tex_rec_sub)->layout_ctx, F5_PTR(LayerRec, ctx->row_layers[1]), 1);
    for (i = 0; i < 3; i++) {
        layer = F5_PTR(LayerRec, ctx->row_layers[i]);
        if (i != 1) {
            alpha = 1.0f;
        } else {
            alpha = (1.0f - fabsf(ctx->cursor_frac)) + 0.05f;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
        }
        if (i == ctx->active_row) {
            ctx->blink_t += frame_dt;
            sine_ramp_triple_compute(&r, &g, &b, ctx->blink_t);
        } else {
            r = tween_target_red_b.r;
            g = tween_target_red_b.g;
            b = tween_target_red_b.b;
        }
        layer->r = (u8)(u32)((f32)r * fade);
        layer->g = (u8)(u32)((f32)g * fade);
        layer->b = (u8)(u32)((f32)b * fade);
        layer->a = (u8)(u32)(alpha * 255.0f);
        prev = F5_PTR(void, parent->layer_head);
        parent->layer_head = (u32)layer;
        layer->next = (u32)prev;
    }
}

/* --- member 4: iq_shop_carousel_item_render --- */


void iq_shop_carousel_item_render(PanelCtxRec *panelCtx, F5_PTR_CELL(s32) *outListHead, s32 slotIdx, f32 fadeAlpha)
{
    F5Vec3fPadded orbitOffset;
    F5Vec3fPadded initPos;
    s8 tintRgb[0x40];
    F5_PTR_CELL(s32) *instCell;
    s32 *instNode;
    s32 *prevHead;
    f32 nextDelay;
    f32 nextSpinT;
    f32 lightGreen;
    f32 nextSpinAngle;
    f32 orbitX;
    f32 orbitZ;
    f32 cursorWeight;
    f32 orbitRad;
    f32 curDelay;
    f32 itemScaleOrAngle;
    f32 wrappedAngle;
    s32 matAddr;
    s32 isFullAlpha;
    s32 hasDelay;
    u16 drawBitIdx;
    u32 tintByte;
    PanelItemDef *wpEntry;
    PanelSlotRec *slot;

    instCell = (F5_PTR_CELL(s32) *)(u32)panelCtx->slots[slotIdx].dl_inst;
    instNode = F5_PTR_LOAD(instCell, s32);
    matAddr = (s32)(instNode + 4);
    wpEntry = &panel_texmat_menu_rows_wp_entry20_entries[panelCtx->slots[slotIdx].entry_idx];
    slot = &panelCtx->slots[slotIdx];

    if (slotIdx == panelCtx->cur_idx)
    {
        if (panelCtx->vel == 0.0f)
        {
            curDelay = slot->delay_t;
            hasDelay = 1;
            if (!(curDelay > 0.0f))
            {
                hasDelay = 0;
            }
            isFullAlpha = 1;
            if (fadeAlpha != 1.0f)
            {
                isFullAlpha = 0;
            }
            if (hasDelay & isFullAlpha)
            {
                nextDelay = curDelay - frame_dt;
                slot->delay_t = nextDelay;
                if (nextDelay <= 0.0f)
                {
                    slot->delay_t = 0.0f;
                    slot->spin_t = 0.000001f;
                    sndFXStartEx(0x16E, 0x2D, 0x40, 0);
                }
            }
        }
    }

    if (((slot->spin_t > 0.0f) &&
         ((nextSpinT = slot->spin_t + (2.0f * frame_dt),
           slot->spin_t = nextSpinT,
           nextSpinT > 1.0f))) &&
        ((slot->spin_t = 0.0f, panelCtx->cur_idx == slotIdx)))
    {
        if (panelCtx->vel == 0.0f)
        {
            slot->delay_t = 6.5f;
        }
    }

    initPos.x = (f32)((s32)(s16)wpEntry->buf_x);
    initPos.y = (f32)((s32)(s16)wpEntry->buf_y);
    initPos.z = (f32)((s32)(s16)wpEntry->tex_idx);
    rs3d_forward_then_zero_trio(matAddr, &initPos);

    itemScaleOrAngle = wpEntry->scale * 0.35f;
    if (slotIdx == panelCtx->cur_idx)
    {
        cursorWeight = 1.0f - fabsf(panelCtx->cursor_frac);
        itemScaleOrAngle *= (cursorWeight * ((math_sin(time_accum_f * 7.0f) * 0.095f) + 0.19f)) + 1.0f;
        lightGreen = (math_sin(time_accum_f * 7.0f) * 0.4f) + 0.6f;
        panelCtx->lights[2].col[1] = lightGreen;
        panelCtx->lights[2].col[0] = (f32)(lightGreen * 0.8f);
        panelCtx->lights[2].col[2] = (f32)(lightGreen * 0.9f);
    }

    itemScaleOrAngle += math_sin(slot->spin_t * F5_PI_F) * 0.1f;
    matrix_scale_mul(((u32)matAddr), itemScaleOrAngle, itemScaleOrAngle, itemScaleOrAngle);
    sincos_rotate_buffer_scaled(((u32)matAddr), 90.0f);

    itemScaleOrAngle = panelCtx->angle + ((((f32)slotIdx) * 360.0f) / ((f32)panelCtx->count));
    if (slotIdx == panelCtx->cur_idx)
    {
        wrappedAngle = float_fmod_wrap(slot->spin_angle, 360.0f);
        if (wrappedAngle >= 180.0f)
        {
            wrappedAngle += (360.0f - wrappedAngle) * (1.0f - fabsf(panelCtx->cursor_frac));
        }
        else
        {
            wrappedAngle *= fabsf(panelCtx->cursor_frac);
        }
        rot_matrix_angle_neg_call(matAddr, wrappedAngle);
    }
    else
    {
        nextSpinAngle = slot->spin_angle + (slot->spin_vel * frame_dt);
        slot->spin_angle = nextSpinAngle;
        rot_matrix_angle_neg_call(matAddr, nextSpinAngle);
    }

    if (slot->spin_t > 0.0f)
    {
        rot_matrix_angle_neg_call(matAddr, math_ease_in_out_quad(slot->spin_t) * 360.0f);
    }

    orbitRad = (itemScaleOrAngle - 90.0f) * F5_DEG2RAD_F;
    orbitX = __cosf(orbitRad) * 0.7f;
    orbitOffset.y = 0.0f;
    orbitOffset.x = orbitX;
    orbitZ = math_sin(orbitRad) * 1.3f;
    orbitOffset.z = orbitZ;
    vec3_add_inplace(((u32)matAddr), orbitOffset.x, orbitOffset.y, orbitZ);
    sincos_rotate_buffer_scaled(((u32)matAddr), 4.271699905f);
    vec3_add_inplace(((u32)matAddr), 0.0f, -0.114999995f, 2.6f);
    group_entry_nodes_val_set_all(instCell, (-(slotIdx == panelCtx->cur_idx)) & ((s32)((u8 *)&panelCtx->lights[2])));
    dl_instance_set_alpha(instCell, 0xFF);
    tintByte = (u32)(fadeAlpha * 255.0f);
    tintRgb[2] = (s8)tintByte;
    tintRgb[1] = (s8)tintByte;
    tintRgb[0] = (s8)tintByte;
    dl_instance_set_tint(instCell, tintRgb);

    drawBitIdx = ((PropInstHeader *)instCell)->id;
    {
        u32 *tbl = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr)->bits_a;
        if (tbl[drawBitIdx >> 5] & (1 << (drawBitIdx & 0x1F)))
        {
            prevHead = F5_PTR_LOAD(outListHead, s32);
            F5_PTR_STORE(outListHead, s32, instNode);
            *instNode = prevHead;
        }
    }
}
/* --- member 5: iq_shop_purchases_commit --- */


void iq_shop_purchases_commit(PanelCtxRec *ctx) {
    s32 i;
    for (i = 0; i < ctx->count; i++) {
        PanelSlotRec *slot = ((PanelSlotRec *)&ctx->slots[i]);
        u8 kind = slot->id;
        s32 val = slot->cur_val;
        if (val != slot->prev_val) {
            switch (kind) {
            case TRADING_POST_ITEM_MACHINE_PISTOL_AMMO:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_05 = (s8)val;
                break;
            case TRADING_POST_ITEM_SUBMACHINE_GUN_AMMO:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_08 = (s8)val;
                break;
            case TRADING_POST_ITEM_COMBAT_RIFLE_AMMO:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_06 = (s8)val;
                break;
            case TRADING_POST_ITEM_PISTOL_9MM_AMMO:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_04 = (s8)val;
                break;
            case TRADING_POST_ITEM_SHOTGUN_AMMO:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_09 = (s8)val;
                break;
            case TRADING_POST_ITEM_SATCHEL_CHARGE:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_0c = (s8)val;
                break;
            case TRADING_POST_ITEM_GRENADE:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_0b = (s8)val;
                break;
            case TRADING_POST_ITEM_BAZOOKA_AMMO:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_0a = (s8)val;
                break;
            case TRADING_POST_ITEM_MEDICINE:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_31 = (s8)val;
                break;
            case TRADING_POST_ITEM_FIRST_AID:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_30 = (s8)val;
                break;
            case TRADING_POST_ITEM_ANTI_VENOM_KIT:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_2e = (s8)val;
                break;
            case TRADING_POST_ITEM_HEALING_HERB:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_26 = (s8)val;
                break;
            case TRADING_POST_ITEM_MEDICINAL_SPRIG:
                g_engine_game_state.cfg_bytes_u.fields.cfg_slot_27 = (s8)val;
                break;
            }
        }
    }
    g_engine_game_state.cfg_bytes_u.fields.cfg_points = (u16)ctx->points;
}

/* --- member 6: angle_sector_index_compute --- */


s32 angle_sector_index_compute(PanelCtxRec *ctx, f32 *result_frac) {
    s32 period;
    s32 cycles;
    s32 ret;
    f32 phase;
    f32 fperiod;
    f32 prod;
    f32 frac;

    period = ctx->count;
    fperiod = (f32)period;
    phase = ctx->angle;
    phase = phase - (180.0f / fperiod);
    if (phase < 0.0f) {
        phase += 360.0f;
    }
    if (phase >= 360.0f) {
        phase -= 360.0f;
    }
    prod = fperiod * phase;
    cycles = (s32)(prod / 360.0f);
    frac = ((prod / 180.0f) - ((f32)cycles + (f32)cycles)) - 1.0f;
    ret = (period - cycles) - 1;
    if (result_frac != (f32 *)0) {
        *result_frac = frac;
    }
    return ret;
}
