/* MATCHING TIER-1 C FUNCTION: title_sequence_run @ 0x410984e0 (2152 B, profile=gcc2951_w32_o2_r4k_asn64) */
/* profile: gcc295_fpfix_o2_r4k_cop1_gas0 | rodata: 0x410baf70:152 */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#ifdef PC_PORT
#include "pc_worldsnap.h"
#endif

typedef enum ChapterMapIntroState {
    CHAPTER_MAP_UNFOLD_INTRO = 0,
    CHAPTER_MAP_ROUTE_HOLD   = 1,
    CHAPTER_MAP_IRIS_OUTRO   = 2
} ChapterMapIntroState;


extern s32 eeprom_level_is_unlocked(u32 query_value);
extern void frontend_canvas_init(s32 mode_idx, CanvasCtx *canvas);
extern void walk_hmt_member_records(char *path, u8 arg1, s32 arg2, s32 arg3);
extern void *font_loader(char *name, u8 lang, s32 flags);
extern LayerRec *text_object_alloc_init(s32 arg0, u8 arg1, s32 arg2, s32 arg3);
extern void glyph_advance_deltas_apply(void *arg0, void *arg1);
extern void font_desc_constructor(void *obj_ptr, s8 a, s8 b);
extern void text_object_canvas_pos_set(void *arg0, f32 arg1, f32 arg2);
extern void rgb_palette_triple_reader(void *obj_ptr, s8 *src_bytes);
extern u32 str_table_get(s32 str_idx);
extern void text_string_layout_build(s32 arg0, f32 arg1, f32 arg2, void *arg3, LayerRec *arg4, s32 arg5);
extern s32 sprintf(char *dst, char *fmt, ...);
extern void *scene_bundle_build(char *arg0, char *arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern void *rs3d_name_hash_lookup(char *arg0);
extern TexDescObj *scene_bundle_grad_quad_create(s32 arg0);
extern void audio_seq_preload(void *arg_1, s32 arg_2);
extern void audio_seq_play(void *ctx, s32 key, s32 ch);
extern void mem_zero_dcache(void *arg0, s32 arg1);
extern f32 matrix_identity_init(void *arg0);
extern TextPageObj *texture_loader_main(char *arg0, s32 tile_w, s32 tile_h, u8 flag_hi);
extern f32 get_frame_delta_time(void);
extern s32 pad_records_pump(void);
extern void pad_edge_filter_per_channel(void);
extern void audio_seq_fade_volume(void *ctx, s32 idx, s32 ch, f32 sec);
extern f32 math_ease_in_out_quad(f32 t);
extern s32 input_pressed_buttons(s32 arg0);
extern s32 sndFXStartEx(u16 key, u8 f2, u8 f3, u8 opt);
extern void dc0_retry_wait(void);
extern void ring_cursor_zeroer(void);
extern void dl_clear_pass_enable_set(u8 stored_byte);
extern void color_rgb_bytes_store(u8 arg0, u8 arg1, u8 arg2);
extern void hob_submesh_caller_d(CanvasCtx *arg0, void *arg1, u32 arg2);
extern void dl_segment_begin(CanvasCtx *arg0);
extern void frame_counter_reset(void);
extern void cast_walk_rec_init_triple(void *rec, f32 a, f32 b, f32 c);
extern void geom_splice_curve_blend(s32 arg0, SceneNode *arg1, f32 arg2, f32 arg3, s32 arg4);
extern s32 projection_zoom_interp_step(CanvasCtx *arg0, TexDescObj *arg1, f32 arg2);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8 mode);
extern void scene_teardown_sync(CanvasCtx *arg0);
extern void eeprom_max_level_unlock_save(u32 arg0);

extern u8 tex_record_ptr_value[];
extern rdVector2 rd_vector2_entries[];
extern u32 g_title_map_fade_level_mask;
extern f32 frame_dt;
extern u32 ctx_queue_slot_ptr;
extern RgbS8Triplet g_title_text_rgb_color;
extern char g_title_chapter_hmt_path[];
extern char g_title_font_name_inv[];
extern char g_title_map_backdrop_fmt[];
extern char g_title_map_back_path[];
extern char g_title_chapter_model_name[];
extern char g_title_medal_shadow_tex_name[];

void title_sequence_run(s32 sceneIdxWord) {
    char map_name[0x40];
    struct { RgbS8Triplet rgb; u8 pad[0x3D]; } pal;
    CanvasCtx canvas;
    SceneNode node;
    SceneSub sub;
    s32 pad_ok;
    void *model;
    s32 bundle;
    void *font;
    LayerRec *text_obj;
    TexDescObj *tex_desc;
    LayerRec *medal;
    u32 state;
    f32 intro_t;
    f32 hold_t;
    f32 fade_t;
    f32 alpha;
    u32 lum;

    pal.rgb = g_title_text_rgb_color;
    pad_ok = eeprom_level_is_unlocked(sceneIdxWord);
    frontend_canvas_init(0, &canvas);
    walk_hmt_member_records(g_title_chapter_hmt_path, 1, 0x110000, 0);
    font = font_loader(g_title_font_name_inv, 0xC, 0);
    text_obj = text_object_alloc_init(0x40, 1, 7, 0xA);
    glyph_advance_deltas_apply(font, tex_record_ptr_value);
    font_desc_constructor(font, -1, 0);

    text_object_canvas_pos_set(text_obj, 0.5f, 0.6f);
    rgb_palette_triple_reader(text_obj, ((s8 *)&pal.rgb));
    text_string_layout_build(str_table_get(sceneIdxWord), rd_vector2_entries[sceneIdxWord].x, rd_vector2_entries[sceneIdxWord].y, font, text_obj, 1);
    sprintf(map_name, g_title_map_backdrop_fmt, sceneIdxWord);
    bundle = scene_bundle_build(map_name, g_title_map_back_path, 0x1E0, 0x144, 0x28, 0x24, 1, 0x08400000);
    model = rs3d_name_hash_lookup(g_title_chapter_model_name);
    tex_desc = scene_bundle_grad_quad_create(sceneIdxWord);
    audio_seq_preload( (void *)ctx_queue_slot_ptr, 2);
    audio_seq_play( (void *)ctx_queue_slot_ptr, 2, 0x46);
    mem_zero_dcache(&node, 0xC);
    mem_zero_dcache(&sub, 0x34);
    node.sub =(u32)( &sub);
    matrix_identity_init(&sub.mtx);
    medal = texture_loader_main(g_title_medal_shadow_tex_name, 0x40, 0x40, 1)->layer;
    intro_t = 1.0f;
    state = 0;
    hold_t = 18.0f;
    fade_t = 0.0f;
    alpha = 1.0f;
    medal->r = 0;
    medal->g = 0;
    medal->b = 0;
    medal->a = 0xFF;
    medal->flags |= 0x02400003;

    while (1) {
        frame_dt = get_frame_delta_time();
        pad_records_pump();
        pad_edge_filter_per_channel();
#ifdef PC_PORT
        if (pc_worldsnap_load_pending()) {
            goto done;
        }
#endif

        switch (state) {
        case CHAPTER_MAP_UNFOLD_INTRO:
            intro_t -= frame_dt / 1.7f;
            if (intro_t < 0.0f) {
                intro_t = 0.0f;
                state = 1;
            }
            break;
        case CHAPTER_MAP_ROUTE_HOLD:
            if (g_title_map_fade_level_mask & (1 << sceneIdxWord)) {
                if ((hold_t >= 15.0f) & (hold_t <= 17.0f)) {
                    alpha -= frame_dt * 0.5f;
                } else if (hold_t < 4.2f) {
                    alpha += frame_dt * 0.5f;
                }
                alpha = (alpha < 0.0f) ? 0.0f : ((alpha > 1.0f) ? 1.0f : alpha);
            }
            hold_t -= frame_dt;
            if (hold_t < 0.0f) {
                alpha = 1.0f;
                state = 2;
                hold_t = 0.0f;
                audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 2, 0, 1.5f);
            }
            break;
        case CHAPTER_MAP_IRIS_OUTRO:
            {
                f32 sx, sy, clamped;
                alpha += frame_dt * 4.0f;
                if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
                fade_t += frame_dt * 0.35f;
                clamped = (fade_t < 0.0f) ? 0.0f : ((fade_t > 1.0f) ? 1.0f : fade_t);
                sx = math_ease_in_out_quad(clamped) * 4.0f;
                sy = sx * 1.3333334f;
                medal->scale_x = sx;
                medal->scale_y = sy;
                medal->pos_x = sx * -128.0f + tex_desc->dot_pos_x + 10.0f;
                medal->pos_y = sy * -128.0f + tex_desc->dot_pos_y + 12.0f;
                if (fade_t > 1.1f) {
                    goto done;
                }
            }
            break;
        }

        if (pad_ok != 0 && (input_pressed_buttons(0) & 0x9000) && ((state != 2) & (state != 0))) {
            audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 2, 0, 1.5f);
            state = 2;
            sndFXStartEx(0x2F6, 0x32, 0x40, 0);
        }

        lum = 0;
        dc0_retry_wait();
        ring_cursor_zeroer();
        canvas.draw_list_head = NULL;
        canvas.layer_rec_ptr = 0;
        canvas.layer_head = NULL;
        if (alpha < 1.0f) {
            lum = 0x40;
        }
        dl_clear_pass_enable_set(1);
        color_rgb_bytes_store((u8)((f32)lum * 1.1f), (u8)((f32)lum * 0.78f), (u8)((f32)lum * 0.48f));
        if (alpha < 1.0f) {
            hob_submesh_caller_d(&canvas, model, sceneIdxWord & 3);
        }
        matrix_identity_init(&canvas.mtx);
        dl_segment_begin(&canvas);
        frame_counter_reset();
        canvas.draw_list_head = NULL;
        canvas.layer_rec_ptr = 0;
        canvas.layer_head = NULL;
        node.draw_flags = 0;
        dl_clear_pass_enable_set(0);
        {
            f32 zt = intro_t - 0.75f;
            f32 ease_in = (zt < 0.0f) ? 0.0f : (zt * 4.0f);
            cast_walk_rec_init_triple(&canvas.mtx, 0.0f, 0.0f, math_ease_in_out_quad(ease_in) * 10.0f);
        }
        geom_splice_curve_blend(bundle, &node, intro_t, math_ease_in_out_quad(alpha) * 0.7f + 0.3f, 0);
        node.next =(u32)F5_PTR(void, canvas.draw_list_head);
        canvas.draw_list_head = (u32)&node;
        dl_segment_begin(&canvas);
        frame_counter_reset();
        canvas.draw_list_head = NULL;
        canvas.layer_rec_ptr = 0;
        canvas.layer_head = NULL;
        if (state != 0) {
            if (projection_zoom_interp_step(&canvas, tex_desc, ((18.0f - hold_t) / 18.0f) * 1.2f) != 0) {
                LayerRec *prev = F5_PTR(SithLogoOrientBasis, canvas.layer_head);
                canvas.layer_head = (u32)text_obj;
                F5_PTR_STORE(&text_obj->next, LayerRec, prev);
            }
        }
        if (fade_t > 0.05f) {
            LayerRec *prev = F5_PTR(SithLogoOrientBasis, canvas.layer_head);
            canvas.layer_head = (u32)medal;
            F5_PTR_STORE(&medal->next, LayerRec, prev);
        }
        dl_segment_begin(&canvas);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    }

done:
    scene_teardown_sync(&canvas);
    eeprom_max_level_unlock_save(sceneIdxWord);
}