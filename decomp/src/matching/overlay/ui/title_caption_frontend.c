/* MATCHING TIER-1 GROUP TU (39 fns): present_title_artwork_menu + title_menu_page_build + title_menu_labels_layout + collect_menu_strings_by_tag + title_menu_items_animate + title_menu_header_crossfade_step + dispatch_title_menu_entry_labels + title_letter_wheel_create + title_letter_wheel_alpha_set + title_letter_wheel_char_scale_set + title_name_letter_wheel_step + title_tile_streamer + title_save_slots_grids_create + title_save_slots_labels_update + title_menu_state_step + title_save_slots_carousel_render + title_save_slot_backdrops_update + title_logo_artwork_create + title_artwork_intro_anim_step + title_caption_pools_init + layer_pool_handle_get + title_menu_select_sound_play + title_menu_confirm_prompt_open + title_letter_wheel_pose_set + title_volume_slider_register + dual_layer_box_alloc_init + title_volume_slider_render + title_save_slots_ctx_reset + title_save_slot_backdrop_set + title_save_slot_backdrop_is_idle + title_tile_streamer_start + tile_worker_teardown + title_stream_key_rebind + title_asset_matches + stage_pair_ctx_construct + timer_accum_predicate + dl_container_pending_pump_flush + dl_container_present_kick_copy + title_artwork_intro_timers_reset
   union 0x4109a480..0x410a0cc0 (26688 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef enum TitleMainState {
    TITLE_MAIN_STATE_BROWSE           = 0,
    TITLE_MAIN_STATE_PAGE_FADE_OUT    = 1,
    TITLE_MAIN_STATE_PAGE_TRANSITION  = 2,
    TITLE_MAIN_STATE_SAVE_SLOTS       = 3,
    TITLE_MAIN_STATE_VOLUME_SLIDER    = 4,
    TITLE_MAIN_STATE_DEFAULTS_CONFIRM = 5,
    TITLE_MAIN_STATE_PASSCODE_WHEEL   = 6,
    TITLE_MAIN_STATE_PASSCODE_EXIT    = 7
} TitleMainState;

typedef enum TitleDefaultsResetOp {
    TITLE_DEFAULTS_GAME_OPTIONS   = 0,
    TITLE_DEFAULTS_SOUND_SETTINGS = 1
} TitleDefaultsResetOp;

typedef enum SaveCarouselStepResult {
    SAVE_CAROUSEL_RET_ACTIVE       = 0,
    SAVE_CAROUSEL_RET_FADING_OUT   = 1,
    SAVE_CAROUSEL_RET_BACK_TO_MAIN = 2,
    SAVE_CAROUSEL_RET_START_GAME   = 3
} SaveCarouselStepResult;

typedef enum TitleDefaultsConfirmStep {
    TITLE_CONFIRM_FADE_OUT_PARENT = 0,
    TITLE_CONFIRM_FADE_IN_PROMPT  = 1,
    TITLE_CONFIRM_PROMPT_ACTIVE   = 2,
    TITLE_CONFIRM_FADE_OUT_PROMPT = 3,
    TITLE_CONFIRM_FADE_IN_PARENT  = 4
} TitleDefaultsConfirmStep;

typedef enum TitleVolumeSliderPhase {
    TITLE_SLIDER_INIT     = 0,
    TITLE_SLIDER_FADE_IN  = 1,
    TITLE_SLIDER_ADJUST   = 2,
    TITLE_SLIDER_FADE_OUT = 3
} TitleVolumeSliderPhase;

typedef enum TitleTileStreamMsgType {
    TITLE_STREAM_MSG_INIT                 = 0,
    TITLE_STREAM_MSG_BACKDROP_INCREMENTAL = 2,
    TITLE_STREAM_MSG_SUBMAP_IMMEDIATE     = 3
} TitleTileStreamMsgType;

typedef enum SaveCarouselState {
    SAVE_CAROUSEL_ENTER_FADE_IN    = 0,
    SAVE_CAROUSEL_EXIT_FADE_OUT    = 1,
    SAVE_CAROUSEL_ROTATE           = 2,
    SAVE_CAROUSEL_BROWSE           = 3,
    SAVE_CAROUSEL_NAME_WHEEL_IN    = 4,
    SAVE_CAROUSEL_RESTORE_FADE_IN  = 5,
    SAVE_CAROUSEL_NAME_ENTRY       = 6,
    SAVE_CAROUSEL_NAME_WHEEL_OUT   = 7,
    SAVE_CAROUSEL_NAME_CANCEL_OUT  = 8,
    SAVE_CAROUSEL_NAME_CONFIRM     = 9,
    SAVE_CAROUSEL_ERASE_PROMPT_IN  = 10,
    SAVE_CAROUSEL_ERASE_PROMPT_OUT = 11,
    SAVE_CAROUSEL_ERASE_CONFIRM    = 12
} SaveCarouselState;

typedef enum SaveCarouselSubCmd {
    SAVE_CAROUSEL_CMD_NONE        = 0,
    SAVE_CAROUSEL_CMD_NEW_GAME    = 1,
    SAVE_CAROUSEL_CMD_LOAD_GAME   = 2,
    SAVE_CAROUSEL_CMD_CONFIRM_YES = 3,
    SAVE_CAROUSEL_CMD_CONFIRM_NO  = 4,
    SAVE_CAROUSEL_CMD_ERASE_SLOT  = 5
} SaveCarouselSubCmd;

typedef enum SaveSlotBackdropState {
    SAVE_BACKDROP_IDLE        = 0,
    SAVE_BACKDROP_WAIT_STREAM = 1,
    SAVE_BACKDROP_FADE_IN     = 2,
    SAVE_BACKDROP_FADE_OUT    = 3
} SaveSlotBackdropState;

/* --- member 0 (head): present_title_artwork_menu --- */
/* wave76b: dist=98.53% dw=236 exact=6780/7676B | gcc295_fpfix_o2_r4k_asn64_fnoalias | rodata=0x410bc580:356 */


extern void no_controller_overlay_prepend(void *arg0, f32 arg1);
extern f32 get_frame_delta_time(void);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8 arg0);
extern void dl_segment_begin(void *arg0);
extern void dc0_retry_wait(void);
extern void color_rgb_bytes_store(s8 arg0, s8 arg1, s8 arg2);
extern f32 matrix_identity_init();
extern s32 rand_next(void);
extern void c_memcpy();
extern s32 sndFXStartEx(s32, s32, s32, s32);
extern s32 sndStreamAlloc(u32 arg0, u32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7);
extern u32 sndStreamCheck(s32 arg0);
extern s32 sprintf(char *, const char *, ...);
extern void pad_edge_filter_per_channel(void);
extern int input_held_buttons();
extern s32 input_pressed_buttons();
extern void pad_buttons_clear_mask(u32, u32, u8);
extern void *zero_arg_heap_free_leaker(s32 arg0, s32 arg1);
extern void menu_flags_bits_set_b(void);
extern void gain_scale_defaults_reset(void);
extern void eeprom_settings_sync_save(void);
extern s32 total_treasure_points_calc(void);
extern u32 str_table_get();
extern f32 math_ease_in_out_quad(f32);
extern void audio_master_volumes_apply(void);
extern u8 audio_voice_volume_scale(s32 arg0);
extern void audio_seq_preload(void *arg0, s32 arg1);
extern void audio_seq_play(void *arg0, s32 arg1, s32 arg2);
extern void audio_seq_fade_volume(void *, s32, s32, f32);
extern void frontend_canvas_init(s32 arg0, void *arg1);
extern void scene_teardown_sync(void *arg0);
extern TitleMenuCfgScratch * title_menu_page_build(u8 parentIdByte);
extern void title_menu_labels_layout(TitleMenuCfgScratch *pCaptionProg, u32 channelMaskWord, u8 readDescFlagByte);
extern void title_menu_items_animate(MenuCtx *pMenuCtx, f32 fadeProgressFloat, u8 writeAlphaFlagByte, u8 applyEaseOffsetFlagByte);
extern void title_menu_header_crossfade_step();
extern void dispatch_title_menu_entry_labels();
extern void * title_letter_wheel_create();
extern u8 title_name_letter_wheel_step(F5_PTR_CELL(void) *ppPrevSlotObj, TitleLetterWheelCtx *pWheelCtx, f32 alphaFloat, u8 startFlagByte, u8 spinFlagByte, s32 utilCtxWord);
extern FontGridCtx * title_save_slots_grids_create();
extern void title_save_slots_labels_update();
extern u32 title_menu_state_step();
extern void title_save_slots_carousel_render();
extern TitleLogoTexPair * title_logo_artwork_create();
extern void title_artwork_intro_anim_step(TitleAnimCtx *pChan4, CanvasState *pElemList, u8 modeFlagByte, f32 alphaFloat, TitleArtworkEffectCfg *pEffectCfg);
extern void title_caption_pools_init();
extern void link_thresh_status_sweep(s32 arg0, s32 arg1, void *arg2, f32 arg3, s32 arg4, s32 arg5);
extern void * dispatch_caption_records(u16, s32, u16, f32, f32);
extern void read_desc_caption_records();

extern u8 g_ui_highlight_color_rgba[];
extern F5ColorRGBA tween_target_red_b;
extern TblSlotEntry title_menu_entry_labels_entries[];
extern u32 g_title_letter_wheel_charset;
extern u16 title_artwork_menu_table[];
extern u32 g_caption_ctx_table[];
extern u32 chan4_driver_ctx_ptr;
extern f32 frame_dt;
extern f32 time_accum_f;
extern u8 title_timeout_flag;
extern EngineGameState g_engine_game_state;
extern u32 ctx_queue_slot_ptr;
extern s32 layer_pool_handle;
extern F5Ptr32 dl_container_mirror_ptr;
extern s32 g_title_thresh_profile_idx;
extern f32 dt_accum_val_f;
extern f32 title_progress_echo_f;
extern u32 g_title_letter_wheel_handle;
extern TitleSaveNameBuf data9_block;

extern void mem_zero_dcache();
extern s32 get_string_length();
extern u8 collect_menu_strings_by_tag(TitleAnimCtx *menuCtx, u8 tagValue, u8 outSlot);
extern u32 g_game_options_flags[];
extern TitleMenuCfgScratch g_title_menu_cfg_scratch;
extern TitleSaveNameBuf data9_block_first;
extern f32 caption_record_scale_centered(u16, u16, f32);
extern void sine_ramp_triple_compute(s32 *arg0, s32 *arg1, s32 *arg2, f32 arg3);
extern void layer_record_dispatch(void *, void *, u8);
extern void * heap_alloc(u32, u16);
extern void *scene_bundle_build();
extern u32 scene_bundle_arm_p;
extern u32 scene_seal_handle_p;
extern u16 caption_tile_id_for_char(void *arg0, s32 arg1);
extern void title_letter_wheel_char_scale_set(CapMixerBlock *pEmitter, u8 channelIdxByte, f32 quadScaleFloat);
extern void node_pending_pair_clear(int ctx_ptr);
extern void record_emit_driver(s32 arg0);
extern F5ColorRGBA caption_mixer_const_a_w;
extern F5ColorRGBA caption_mixer_const_b_w;
extern F5ColorRGBA caption_mixer_const_c_w;
extern s32 caption_mixer_block_construct_ptr_value;
extern s32 caption_advance_for_char(s32 caption_res_blk_ptr, u32 glyph_char_code);
extern f32 __cosf(f32 arg0);
extern f32 math_sin(f32);
extern f32 vec3_normalize(F5Vec3f *v);
extern void math_scalar_util_6(F5Vec3f *out, F5Vec3f *a, F5Vec3f *b);
extern float float_fmod_wrap(f32, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void rot_matrix_angle_fill_b(f32 *, f32);
extern void math_scalar_util_3(s32, void *, void *);
extern void math_scalar_util_4(void *, void *, void *);
extern Rs3dLoBlendVecSub rs3d_lo_sub50_block;
extern void record_dl_handoff();
extern void rec_fields_dl_handoff_pack(s32 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4, f32 arg5, s32 arg6);
extern u32 layer_x_rec_pp;
extern u16 tex_desc_load_register(const char *, s32, s32);
extern s32 engine_task_alloc_thunk();
extern void engine_task_start();
extern s32 msgq_heap_init();
extern void sync_release_pair_post();
extern void title_tile_streamer();
extern s32 title_artwork_caller_buffer;
extern s32 g_title_artwork_req_aux_buf;
extern TitleStreamLoadReq title_backdrop_load_request_block;
extern s32 tile_worker_obj;
extern s32 tile_stream_obj;
extern u32 blocking_acquire_wrapper(s32 sync_base);
extern void *status_checked_acquire_wrapper(s32 arg0);
extern char *name_table_entry_walk();
extern s32 w6_title_asset_global_a;
extern u8 tile_map_ready_latch;
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern u8 save_slot_unlocked_level_calc();
extern HobModel *grid_node_constructor(char *, char *, s32, s32, s32, s32, s32, void *);
extern void packed_three_char_code_decode(void *src, char *out);
extern TitleSaveSlotCode g_title_save_slot_codes[3];
extern void rot_matrix_angle_fill(void *, f32);
extern void save_slot_erase(s32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void rot_matrix_angle_scaled_call(void *, f32);
extern void mtx_inverse_3x3(void *, void *);
extern void title_save_slot_backdrops_update();
extern void set_texture_load_pending_from_callback_arg(u32);
extern TextPageObj *texture_loader_main(s32, s32, s32, u8);
extern s32 g_title_logo_strip_heights;
extern s32 render_state_operand_a_select_from_table();
extern s32 render_state_operand_b_select_from_table();
extern u32 *fade_record_create();
extern s32 text_grad_textures_build(f32);
extern s32 mint_handle_table_entries();
extern s32 caption_bank_enqueue_layers();
extern s32 caption_metrics_configure();
extern s32 caption_bank_set_shadow_style();
extern s32 sel_jt8_dispatch(u8 *arg0);
extern s32 caption_record_template_seed_dst_buffer;
extern void update_layer_pair_transform_and_dispatch(s32, s32, void *, f32);
extern F5_RET_ABI(u8, s32) save_active_slot_idx_get(void);
extern u32 save_slot_ptr_if_occupied(u8);
extern void heap_free();
extern void engine_task_destroy();
extern s32 string_compare_strlen_bound();
extern s32 title_stream_key_seed_w;
extern s32 title_stream_key_rebind_ptr_value;
extern void tier0_slot_pump();
extern void present_kick_record_copy();

static inline void title_menu_select_sound_play(u8 *arg0);
static inline s32 *title_menu_confirm_prompt_open(void *captionRecPtr);
static inline void title_letter_wheel_pose_set(HandleObj *rec_ptr, f32 field_11f8_value, f32 field_11fc_value);
static inline void title_volume_slider_register(s32 dlCtxWord, u8 layerIndexByte);
static inline DualLayerBox *dual_layer_box_alloc_init(s16 x, s16 y);
static inline void title_volume_slider_render(s32 layerChanArg, f32 alphaScaleFArg, f32 layerField18FArg, u8 layerByteArg);
static inline void title_save_slots_ctx_reset(TitleAnimCtx *fadeCtxPtr);
static inline void title_save_slot_backdrop_set(void *nameTableEntryPtr, const char *src);
static inline s32 title_save_slot_backdrop_is_idle(int rec_ptr);
static inline void title_tile_streamer_start(s32 taskKeyByteArg, s32 tblSlot34ValueArg);
static inline void tile_worker_teardown(void);
static inline s32 title_stream_key_rebind(s32 streamKey34ValueArg, s32 streamNamePtrArg);
static inline s32 title_asset_matches(int asset_match_candidate);
static inline s32 stage_pair_ctx_construct(s32 stageNameIdArg);
static inline s32 timer_accum_predicate(TimerAccum *t, f32 dt);
static inline void dl_container_pending_pump_flush(void);
static inline void dl_container_present_kick_copy(void);
static inline void title_artwork_intro_timers_reset(TitleAnimCtx *objConfigPtr);
void present_title_artwork_menu(u8 showNonzeroFlag) {
    TitleArtworkMenuFrame sf;
    s32 nonzero;
    s32 neg_mask;
    s32 exit_flag;
    s32 input_ready;
    s32 char_cursor;
    s32 prev_vol1;
    s32 prev_vol2;
    s32 stream_base;
    s32 sub5_op;
    s32 sub5_step;
    s32 sub4_chan;
    s32 sub4_phase;
    s32 asset_handle;
    s32 snd_ch;
    u32 pending_action;
    void *saved_ctx;
    TitleAnimCtx *tex_pair;
    s32 stream_idx;
    u8 color_slot;
    u32 main_state;
    TitleAnimCtx *font_ctx;
    TitleMenuSeedRecord *menu_ctx;
    f32 y_pos;
    f32 main_t;
    f32 fade_alpha;
    f32 ease_t;
    f32 sub5_t;
    f32 idle_t;
    f32 inv_t;
    f32 clamp_s;
    CaptionRec *rec;

    frontend_canvas_init(3, &sf.canvas_state);
    if (total_treasure_points_calc() == 0x7D0) {
        g_engine_game_state.opt_flags.w |= 0x30;
    }
    sf.canvas_state.near_z = 0.1953125f;
    sf.canvas_state.far_z = 125.0f;
    title_timeout_flag = 0;
    nonzero = (showNonzeroFlag != 0);
    neg_mask = -nonzero;
    color_rgb_bytes_store(0x60, 0x30, 0);
    title_caption_pools_init();
    stream_idx = neg_mask & 2;
    stream_base = 1;
    title_volume_slider_register(layer_pool_handle, 0xF);
    dl_container_mirror_ptr = (F5Ptr32)(u32)stage_pair_ctx_construct(stream_idx);
    g_title_letter_wheel_handle = (u32)title_letter_wheel_create();
    font_ctx = title_save_slots_grids_create();
    menu_ctx = title_menu_page_build(nonzero);
    tex_pair = title_logo_artwork_create();
    if (showNonzeroFlag != 0) {
        title_save_slots_ctx_reset(font_ctx);
        title_save_slots_labels_update(menu_ctx, font_ctx, font_ctx->sel_slot);
        (*(u8 *)&tex_pair->slot_ready) = (u8)stream_base;
    }
    title_tile_streamer_start(5, ((StagePairCtx *)dl_container_mirror_ptr)->sweep_arg_0);
    main_state = neg_mask & 3;
    color_slot = 0;
    fade_alpha = 0.0f;
    asset_handle = 0;
    sub4_phase = 0;
    sub4_chan = 0;
    char_cursor = 0;
    saved_ctx = NULL;
    sub5_op = 0;
    sub5_step = 0;
    pending_action = 0;
    exit_flag = 0;
    prev_vol1 = 0;
    prev_vol2 = 0;
    input_ready = 0;
    snd_ch = -1;
    ease_t = 0.0f;
    main_t = 0.0f;
    sub5_t = 0.0f;
    ((StagePairCtx *)dl_container_mirror_ptr)->stream_base_pending = (u8)stream_base;
    idle_t = 0.0f;
    dt_accum_val_f = 0.0f;
    title_progress_echo_f = 0.0f;
    g_title_thresh_profile_idx = 0;
    audio_seq_preload( (void *)ctx_queue_slot_ptr, 0x83);
    audio_seq_play( (void *)ctx_queue_slot_ptr, 0x83, 0x50);

    do {
        frame_dt = get_frame_delta_time();
        pad_records_pump();
        pad_edge_filter_per_channel();
        if (snd_ch != -1 && sndStreamCheck(snd_ch) == 0) {
            snd_ch = -1;
        }
        {
            s32 m4 = menu_ctx->menu_state;
            sf.canvas_state.sweep_out_word = NULL;
            sf.canvas_state.heap_free_bytes = 0;
            sf.canvas_state.caption_rec_ptr = 0;
            if (m4 == 0) {
                idle_t += frame_dt;
                if (idle_t >= 34.7653f) {
                    title_timeout_flag = 1;
                    g_engine_game_state.next_state = 4U;
                    audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 0x83, 0, 0.5f);
                }
            }
        }
        if (input_held_buttons(0) != 0) {
            idle_t = 0.0f;
        }
        if (g_engine_game_state.next_state >= 4U) {
            f32 next_dt = dt_accum_val_f - frame_dt;
            dt_accum_val_f = next_dt;
            if (next_dt < 0.0f) {
                dt_accum_val_f = 0.0f;
                exit_flag = 1;
            }
            title_progress_echo_f = dt_accum_val_f;
            title_menu_items_animate(menu_ctx, dt_accum_val_f, 1, 1);
        } else {
            f32 next_dt = dt_accum_val_f + (frame_dt * 3.0f);
            if (next_dt > 1.0f) {
                next_dt = 1.0f;
            }
            dt_accum_val_f = next_dt;
            switch (main_state) {
            case TITLE_MAIN_STATE_BROWSE:
            state_0_enter:
                main_t = title_progress_echo_f;
                {
                    f32 cur_t = main_t + frame_dt;
                    f32 *tp = &title_progress_echo_f;
                    title_progress_echo_f = cur_t;
                    if (cur_t < 0.0f) {
                        cur_t = 0.0f;
                    } else if (cur_t > 1.0f) {
                        cur_t = 1.0f;
                    }
                    *tp = cur_t;
                }
                if (title_progress_echo_f >= 1.0f && (*(u8 *)&tex_pair->slot_ready) != 0) {
                    u8 prev_sel;
                    input_ready = 1;
                    prev_sel = menu_ctx->sel_idx;
                    if ((input_pressed_buttons(0) & (F5_PAD_LEFT | F5_PAD_RIGHT)) && menu_ctx->slot_action_codes[menu_ctx->sel_idx] == 4) {
                        goto case_4_toggle;
                    }
                    if (input_pressed_buttons(0) & (F5_PAD_RIGHT | F5_PAD_DOWN)) {
                        do {
                            if (++menu_ctx->sel_idx == menu_ctx->sel_count) {
                                menu_ctx->sel_idx = 0;
                            }
                        } while (!(((s32)menu_ctx->slot_enable_mask >> menu_ctx->sel_idx) & 1) ||
                                 menu_ctx->slot_action_codes[menu_ctx->sel_idx] == 0 ||
                                 menu_ctx->slot_action_codes[menu_ctx->sel_idx] == 8);
                    }
                    if (input_pressed_buttons(0) & (F5_PAD_LEFT | F5_PAD_UP)) {
                        do {
                            if ((u8)(--menu_ctx->sel_idx) == 0xFF) {
                                menu_ctx->sel_idx = menu_ctx->sel_count - 1;
                            }
                        } while (!(((s32)menu_ctx->slot_enable_mask >> menu_ctx->sel_idx) & 1) ||
                                 menu_ctx->slot_action_codes[menu_ctx->sel_idx] == 0 ||
                                 menu_ctx->slot_action_codes[menu_ctx->sel_idx] == 8);
                    }
                    if (menu_ctx->sel_idx != prev_sel) {
                        sndFXStartEx(0x16C, 0x50, 0x40, 0);
                        menu_ctx->anim_timer_a = 0.0f;
                        menu_ctx->anim_timer_b = 0.5f;
                    }
                    if (input_pressed_buttons(0) & B_BUTTON) {
                        s32 back_action = menu_ctx->back_action_state;
                        if (back_action != menu_ctx->menu_state) {
                            pending_action = back_action;
                            if (back_action == 2) {
                                menu_ctx->dispatch_pending = 1;
                            }
                            sndFXStartEx(0x16A, 0x50, 0x40, 0);
                            goto apply_stream_rebind;
                        }
                    }
                    if (input_pressed_buttons(0) & (A_BUTTON | START_BUTTON)) {
                        switch (menu_ctx->slot_action_codes[menu_ctx->sel_idx]) {
                        case TITLE_ACT_OPEN_CREDITS:
                            sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                            g_engine_game_state.next_state = 5U;
                            audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 0x83, 0, 0.5f);
                            break;
                        case TITLE_ACT_OPEN_MUSEUM:
                            sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                            g_engine_game_state.next_state = 6U;
                            audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 0x83, 0, 0.5f);
                            break;
                        case TITLE_ACT_BACK:
                            sndFXStartEx(0x16A, 0x50, 0x40, 0);
                            pending_action = menu_ctx->back_action_state;
                            goto apply_stream_rebind;
                        case TITLE_ACT_OPEN_SUBPAGE:
                            menu_ctx->dispatch_pending = 1;
                        case TITLE_ACT_OPEN_PAGE:
                            sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                            pending_action = menu_ctx->slot_actions[menu_ctx->sel_idx];
                        apply_stream_rebind:
                            {
                                s32 next_stream = 2;
                                if (pending_action != 1) {
                                    next_stream = stream_base & -(pending_action != 0);
                                }
                                if (stream_idx != next_stream) {
                                    sprintf(sf.buf1, "backdrop/t_%02ld", next_stream);
                                    asset_handle = title_stream_key_rebind(((StagePairCtx *)dl_container_mirror_ptr)->stream_key_src_4, sf.buf1);
                                }
                                main_state = 1;
                                eeprom_settings_sync_save();
                            }
                            break;
                        case TITLE_ACT_TOGGLE_OPTION:
                        case_4_toggle:
                            {
                                u8 bit = title_menu_entry_labels_entries[menu_ctx->slot_actions[menu_ctx->sel_idx]].opt_bit;
                                g_engine_game_state.opt_flags.flags[bit >> 5] ^= 1 << (bit & 0x1F);
                                sndFXStartEx(0x1BE, 0x37, 0x40, 0);
                                dispatch_title_menu_entry_labels(menu_ctx);
                                menu_ctx->anim_timer_a = 4.99f;
                                audio_master_volumes_apply();
                            }
                            break;
                        case TITLE_ACT_SAVE_SLOT_SELECT:
                            if (font_ctx->sub_cmd == 0 && ((s32)font_ctx->state_code) == 3) {
                                if (font_ctx->pad_addr[font_ctx->sel_slot] == 0) {
                                    sndFXStartEx(0x2C6, 0x4B, 0x40, 0);
                                    font_ctx->sub_cmd = 1;
                                } else {
                                    font_ctx->sub_cmd = 2;
                                    sndFXStartEx(0x102, 0x4B, 0x40, 0);
                                }
                            }
                            break;
                        case TITLE_ACT_SAVE_CONFIRM_YES:
                            if (font_ctx->sub_cmd == 0) {
                                s32 fc = ((s32)font_ctx->state_code);
                                if (fc == 3 || fc == 6 || fc == 9) {
                                    goto c6_ok;
                                }
                                if (fc == 0xC) {
                                c6_ok:
                                    sndFXStartEx(0x102, 0x4B, 0x40, 0);
                                    font_ctx->sub_cmd = 3;
                                }
                            }
                            break;
                        case TITLE_ACT_SAVE_CONFIRM_NO:
                            if (font_ctx->sub_cmd == 0) {
                                s32 fc = ((s32)font_ctx->state_code);
                                if (fc == 3 || fc == 6 || fc == 9) {
                                    goto c7_ok;
                                }
                                if (fc == 0xC) {
                                c7_ok:
                                    sndFXStartEx(0x2F5, 0x50, 0x40, 0);
                                    font_ctx->sub_cmd = 4;
                                }
                            }
                            break;
                        case TITLE_ACT_SAVE_SLOT_ERASE:
                            if (((s32)font_ctx->state_code) == 3) {
                                if (font_ctx->pad_addr[font_ctx->sel_slot] != 0) {
                                    sndFXStartEx(0x1BE, 0x37, 0x40, 0);
                                    font_ctx->sub_cmd = 5;
                                } else {
                                    sndFXStartEx(0x2F5, 0x50, 0x40, 0);
                                }
                            }
                            break;
                        case TITLE_ACT_RESTORE_GAME_DEFAULTS:
                            sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                            sub5_op = 0;
                            sub5_step = 0;
                            color_slot = menu_ctx->sel_idx;
                            sub5_t = 0.0f;
                            {
                                CaptionCtx *drv = (CaptionCtx *)chan4_driver_ctx_ptr;
                                s32 off = color_slot * 0x3C;
                                rec = &F5_PTR(CaptionRec, drv->recs)[color_slot];
                                sf.col120 = (*(F5ColorRGBA *)&rec->r);
                            }
                            main_state = 5;
                            break;
                        case TITLE_ACT_RESTORE_SFX_DEFAULTS:
                            sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                            sub5_op = 1;
                            sub5_step = 0;
                            color_slot = menu_ctx->sel_idx;
                            sub5_t = 0.0f;
                            {
                                CaptionCtx *drv = (CaptionCtx *)chan4_driver_ctx_ptr;
                                s32 off = color_slot * 0x3C;
                                rec = &F5_PTR(CaptionRec, drv->recs)[color_slot];
                                sf.col120 = (*(F5ColorRGBA *)&rec->r);
                            }
                            main_state = 5;
                            break;
                        case TITLE_ACT_PASSCODE_SUBMIT:
                            title_menu_select_sound_play(F5_PTR(u8, menu_ctx->name_buf_ptr));
                            { static const TitleSaveNameBuf d9 = { "--------" }; data9_block = d9; }
                            title_menu_labels_layout(menu_ctx, 1U, 0);
                            char_cursor = 0;
                            if (g_engine_game_state.opt_flags.w & 0x400) {
                                g_engine_game_state.opt_flags.w &= ~0x400;
                                g_engine_game_state.next_state = 7U;
                            }
                            if (g_engine_game_state.opt_flags.w & 0x800) {
                                g_engine_game_state.opt_flags.w &= ~0x800;
                                g_engine_game_state.next_state = 5U;
                            }
                            break;
                        case TITLE_ACT_VOLUME_MUSIC:
                            sndFXStartEx(0x1BE, 0x37, 0x40, 0);
                            sub4_chan = 0;
                            main_state = 4;
                            sub4_phase = 0;
                            break;
                        case TITLE_ACT_VOLUME_SFX:
                            sndFXStartEx(0x1BE, 0x37, 0x40, 0);
                            sub4_chan = 1;
                            main_state = 4;
                            sub4_phase = 0;
                            break;
                        case TITLE_ACT_VOLUME_SPEECH:
                            sndFXStartEx(0x1BE, 0x37, 0x40, 0);
                            sub4_chan = 2;
                            main_state = 4;
                            sub4_phase = 0;
                            break;
                        case TITLE_ACT_DEFAULTS_CONFIRM_YES:
                            switch (sub5_op) {
                            case TITLE_DEFAULTS_GAME_OPTIONS:
                                menu_flags_bits_set_b();
                                eeprom_settings_sync_save();
                                break;
                            case TITLE_DEFAULTS_SOUND_SETTINGS:
                                gain_scale_defaults_reset();
                                eeprom_settings_sync_save();
                                break;
                            }
                            sndFXStartEx(0x102, 0x4B, 0x40, 0);
                            sub5_step = 3;
                            break;
                        case TITLE_ACT_DEFAULTS_CONFIRM_NO:
                            sndFXStartEx(0x2F5, 0x50, 0x40, 0);
                            sub5_step = 3;
                            break;
                        case TITLE_ACT_PASSCODE_BACK:
                            sndFXStartEx(0x16A, 0x50, 0x40, 0);
                            ease_t = 1.0f;
                            main_state = 7;
                            break;
                        }
                    }
                }
                {
                    s32 changed = 1;
                    if (title_progress_echo_f == main_t) {
                        changed = 0;
                    }
                    title_menu_items_animate(menu_ctx, title_progress_echo_f, changed, 1);
                }
                break;

            case TITLE_MAIN_STATE_PAGE_FADE_OUT:
                if (title_progress_echo_f > 0.0f) {
                    f32 next_t = title_progress_echo_f - frame_dt;
                    title_progress_echo_f = next_t;
                    if (next_t <= 0.0f) {
                        title_progress_echo_f = 0.0f;
                    }
                    title_menu_items_animate(menu_ctx, title_progress_echo_f, 1, 1);
                } else if (menu_ctx->dispatch_pending != 0) {
                    menu_ctx->dispatch_pending = 0;
                    goto dispatch_next_state;
                } else if (title_asset_matches(asset_handle) != 0) {
                    main_state = 2;
                }
                break;

            case TITLE_MAIN_STATE_PAGE_TRANSITION:
                if (timer_accum_predicate((StagePairCtx *)dl_container_mirror_ptr, frame_dt) != 0) {
                dispatch_next_state:
                    title_progress_echo_f = 0.0f;
                    title_menu_page_build((u8)pending_action);
                    switch (pending_action) {
                    case TITLE_PAGE_MAIN:
                        title_artwork_intro_timers_reset(tex_pair);
                        main_state = 0;
                        input_ready = 0;
                        break;
                    case TITLE_PAGE_SELECT_GAME:
                        title_save_slots_ctx_reset(font_ctx);
                        title_save_slots_labels_update(menu_ctx, font_ctx, font_ctx->sel_slot);
                        main_state = 3;
                        title_menu_items_animate(menu_ctx, 0.0f, 1, 1);
                        break;
                    case TITLE_PAGE_PASSCODES:
                        sndFXStartEx(0x2C6, 0x4B, 0x40, 0);
                        title_letter_wheel_pose_set((HandleObj *)g_title_letter_wheel_handle, 0.14f, -2.7f);
                        ease_t = 0.0f;
                        main_state = 6;
                        char_cursor = 0;
                        break;
                    default:
                        main_state = 0;
                        break;
                    }
                    g_title_thresh_profile_idx = (g_title_thresh_profile_idx + 1) & 3;
                }
                break;

            case TITLE_MAIN_STATE_SAVE_SLOTS:
                switch (title_menu_state_step(font_ctx, &sf.canvas_state, menu_ctx)) {
                case SAVE_CAROUSEL_RET_ACTIVE:
                    goto state_0_enter;
                case SAVE_CAROUSEL_RET_BACK_TO_MAIN:
                    title_progress_echo_f = 0.0f;
                    pending_action = 0;
                    goto apply_stream_rebind;
                case SAVE_CAROUSEL_RET_START_GAME:
                    exit_flag = 1;
                    break;
                case SAVE_CAROUSEL_RET_FADING_OUT:
                    break;
                }
                break;

            case TITLE_MAIN_STATE_PASSCODE_WHEEL:
                ease_t += frame_dt;
                if (ease_t > 1.0f) {
                    ease_t = 1.0f;
                }
                if (menu_ctx->sel_idx == 0) {
                    s32 char_sel = title_name_letter_wheel_step(&sf.canvas_state, (void *)g_title_letter_wheel_handle, math_ease_in_out_quad(ease_t), 1, 1, 0);
                    if (((TitleLetterWheelHandle *)g_title_letter_wheel_handle)->wheel_angle_vel == 0.0f) {
                        if (input_pressed_buttons(0) & (A_BUTTON | START_BUTTON)) {
                            if (char_cursor < 8U) {
                                s32 idx = char_cursor;
                                char_cursor = (idx + 1) & 0xFF;
                                F5_PTR(u8, menu_ctx->name_buf_ptr)[idx] =(u32)( ((u8 *)g_title_letter_wheel_charset)[char_sel]);
                                sndFXStartEx(0xC, 0x50, 0x40, 0);
                                title_menu_labels_layout(menu_ctx, 1U, 0);
                            } else {
                                sndFXStartEx(0x2F5, 0x50, 0x40, 0);
                            }
                        }
                        if (input_pressed_buttons(0) & B_BUTTON) {
                            if (char_cursor != 0) {
                                sndFXStartEx(0x208, 0x37, 0x40, 0);
                                char_cursor = (char_cursor - 1) & 0xFF;
                                F5_PTR(u8, menu_ctx->name_buf_ptr)[char_cursor] =(u32)( 0x2D);
                                title_menu_labels_layout(menu_ctx, 1U, 0);
                            } else {
                                sndFXStartEx(0x2F5, 0x50, 0x40, 0);
                            }
                        }
                    }
                    pad_buttons_clear_mask(0, 0xC04300, 0);
                } else {
                    pad_buttons_clear_mask(0, 0xC00300, 0);
                    title_name_letter_wheel_step(&sf.canvas_state, (void *)g_title_letter_wheel_handle, math_ease_in_out_quad(ease_t), 0, 0, 0);
                    ((TitleLetterWheelHandle *)g_title_letter_wheel_handle)->spin_timer = 0;
                }
                goto state_0_enter;

            case TITLE_MAIN_STATE_PASSCODE_EXIT:
                ease_t -= frame_dt;
                if (ease_t < 0.0f) {
                    ease_t = 0.0f;
                }
                title_name_letter_wheel_step(&sf.canvas_state, (void *)g_title_letter_wheel_handle, math_ease_in_out_quad(ease_t), 0, 0, 0);
                if (ease_t == 0.0f) {
                    pending_action = menu_ctx->back_action_state;
                    menu_ctx->dispatch_pending = 1;
                    goto apply_stream_rebind;
                }
                break;

            case TITLE_MAIN_STATE_DEFAULTS_CONFIRM:
                switch (sub5_step) {
                case TITLE_CONFIRM_FADE_OUT_PARENT:
                    sub5_t += frame_dt;
                    if (sub5_t > 1.0f) {
                        sub5_t = 1.0f;
                    }
                    {
                        f32 raw_s;
                        f32 off;
                        inv_t = 1.0f - sub5_t;
                        title_menu_items_animate(menu_ctx, inv_t, 1, 0);
                        sf.col1A0.r = (u8)(((f32)sf.col120.r * inv_t) + ((f32)tween_target_red_b.r * sub5_t));
                        sf.col1A0.g = (u8)(((f32)sf.col120.g * (1.0f - sub5_t)) + ((f32)tween_target_red_b.g * sub5_t));
                        sf.col1A0.b = (u8)(((f32)sf.col120.b * (1.0f - sub5_t)) + ((f32)tween_target_red_b.b * sub5_t));
                        sf.col1A0.a = (u8)(((f32)sf.col120.a * (1.0f - sub5_t)) + ((f32)tween_target_red_b.a * sub5_t));
                        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)[color_slot].r = sf.col1A0.r;
                        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)[color_slot].g = sf.col1A0.g;
                        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)[color_slot].b = sf.col1A0.b;
                        read_desc_caption_records(4, color_slot, sf.col1A0.a);
                        read_desc_caption_records(4, 8U, 0xFFU);
                        raw_s = sub5_t * 2.5f;
                        rec = &F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)[color_slot];
                        clamp_s = (raw_s > 1.0f) ? 1.0f : raw_s;
                        off = 12.0f - (clamp_s * 4.0f);
                        rec->shadow_dy = (s8)(s32)off;
                        rec->shadow_dx = (s8)(s32)-off;
                        if (sub5_t == 1.0f) {
                            saved_ctx = title_menu_confirm_prompt_open(menu_ctx);
                            menu_ctx->slot_action_codes[color_slot] = 0;
                            menu_ctx->slot_enable_mask |= (1 << color_slot);
                            sub5_step = 1;
                        }
                    }
                    break;
                case TITLE_CONFIRM_FADE_IN_PROMPT:
                    sub5_t -= frame_dt;
                    if (sub5_t < 0.0f) {
                        sub5_t = 0.0f;
                    }
                    title_menu_items_animate(menu_ctx, 1.0f - sub5_t, 1, 0);
                    read_desc_caption_records(4, color_slot, 0xFFU);
                    read_desc_caption_records(4, 8U, 0xFFU);
                    if (sub5_t == 0.0f) {
                        sub5_t = 0.0f;
                        sub5_step = 2;
                    }
                    break;
                case TITLE_CONFIRM_PROMPT_ACTIVE:
                    pad_buttons_clear_mask(0, 0x4000, 0);
                    goto state_0_enter;
                case TITLE_CONFIRM_FADE_OUT_PROMPT:
                    sub5_t += frame_dt;
                    if (sub5_t > 1.0f) {
                        sub5_t = 1.0f;
                    }
                    title_menu_items_animate(menu_ctx, 1.0f - sub5_t, 1, 0);
                    read_desc_caption_records(4, color_slot, 0xFFU);
                    read_desc_caption_records(4, 8U, 0xFFU);
                    if (sub5_t == 1.0f) {
                        c_memcpy(menu_ctx, saved_ctx, 0x118);
                        menu_ctx->anim_timer_b = 1.5f;
                        title_menu_labels_layout(menu_ctx, menu_ctx->slot_enable_mask, 0);
                        sub5_t = 0.0f;
                        sub5_step = 4;
                        dispatch_title_menu_entry_labels(menu_ctx);
                    }
                    break;
                case TITLE_CONFIRM_FADE_IN_PARENT:
                    sub5_t += frame_dt;
                    if (sub5_t > 1.0f) {
                        sub5_t = 1.0f;
                    }
                    title_menu_items_animate(menu_ctx, sub5_t, 1, 0);
                    read_desc_caption_records(4, color_slot, 0xFFU);
                    read_desc_caption_records(4, 8U, 0xFFU);
                    {
                        f32 raw_s = sub5_t * 2.5f;
                        f32 off;
                        rec = &F5_PTR(CaptionRec, ((CaptionCtx *)chan4_driver_ctx_ptr)->recs)[color_slot];
                        clamp_s = (raw_s > 1.0f) ? 1.0f : raw_s;
                        off = 12.0f - ((1.0f - clamp_s) * 4.0f);
                        rec->shadow_dy = (s8)(s32)off;
                        rec->shadow_dx = (s8)(s32)-off;
                        if (sub5_t == 1.0f) {
                            main_state = 0;
                        }
                    }
                    break;
                }
                break;

            case TITLE_MAIN_STATE_VOLUME_SLIDER:
                {
                    u8 *cfg = g_engine_game_state.gain_b;
                    u8 sel = menu_ctx->sel_idx;
                    y_pos = (f32)((((sel * 0x24) - (menu_ctx->sel_count * 0x12)) + menu_ctx->y_scroll_offset + menu_ctx->slot_y_offsets[sel].y) - 0x12);
                    switch (sub4_phase) {
                    case TITLE_SLIDER_INIT:
                        prev_vol1 = g_engine_game_state.gain_b[1];
                        prev_vol2 = g_engine_game_state.gain_b[2];
                        {
                            f32 row_y;
                            CaptionRec *r2;
                            dispatch_caption_records(5, str_table_get(0x39), 1, -340.0f, (row_y = y_pos + 11.0f));
                            dispatch_caption_records(5, str_table_get(0x3A), 2, -165.0f, row_y);
                            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[5])->recs)[1].r = g_ui_highlight_color_rgba[0];
                            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[5])->recs)[1].g = g_ui_highlight_color_rgba[1];
                            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[5])->recs)[1].b = g_ui_highlight_color_rgba[2];
                            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[5])->recs)[2].r = g_ui_highlight_color_rgba[0];
                            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[5])->recs)[2].g = g_ui_highlight_color_rgba[1];
                            F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[5])->recs)[2].b = g_ui_highlight_color_rgba[2];
                            rec = &F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[5])->recs)[1];
                            r2 = &F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[5])->recs)[2];
                            r2->shadow_dx = -8;
                            rec->shadow_dx = -8;
                            r2->shadow_dy = 0xB;
                            rec->shadow_dy = 0xB;
                            r2->alpha = 0x80;
                            rec->alpha = 0x80;
                            rec[0].flags |= 0x280;
                            fade_alpha = 0.0f;
                            sub4_phase = 1;
                            rec[1].flags |= 0x280;
                        }
                    case TITLE_SLIDER_FADE_IN:
                        fade_alpha += frame_dt * 3.0f;
                        if (fade_alpha > 1.0f) {
                            fade_alpha = 1.0f;
                        }
                        title_volume_slider_render(layer_pool_handle, fade_alpha, y_pos, cfg[sub4_chan]);
                        read_desc_caption_records(4, menu_ctx->sel_idx, (u8)((1.0f - fade_alpha) * 255.0f));
                        read_desc_caption_records(5, 1U, (u8)(fade_alpha * 255.0f));
                        read_desc_caption_records(5, 2U, (u8)(fade_alpha * 255.0f));
                        if (fade_alpha == 1.0f) {
                            sub4_phase = 2;
                        }
                        break;
                    case TITLE_SLIDER_ADJUST:
                        if (prev_vol1 != cfg[1] && !(input_held_buttons(0) & (F5_PAD_LEFT | F5_PAD_RIGHT))) {
                            sndFXStartEx((rand_next() & 3) | 0x1F0, 0x7F, 0x40, 0);
                            prev_vol1 = cfg[1];
                        }
                        if (prev_vol2 != cfg[2] && !(input_held_buttons(0) & (F5_PAD_LEFT | F5_PAD_RIGHT)) && snd_ch == -1) {
                            snd_ch = sndStreamAlloc(title_artwork_menu_table[(s16)(rand_next() % 3)], 0x2AF8, 0x80, audio_voice_volume_scale(0x50), 0x40, 0x40, 0, 0);
                            prev_vol2 = cfg[2];
                        }
                        if (input_held_buttons(0) & F5_PAD_LEFT) {
                            if (cfg[sub4_chan] != 0) {
                                cfg[sub4_chan]--;
                                audio_master_volumes_apply();
                            }
                        }
                        if (input_held_buttons(0) & F5_PAD_RIGHT) {
                            if (cfg[sub4_chan] < 0x7FU) {
                                cfg[sub4_chan]++;
                                audio_master_volumes_apply();
                            }
                        }
                        title_volume_slider_render(layer_pool_handle, fade_alpha, y_pos, cfg[sub4_chan]);
                        dispatch_title_menu_entry_labels(menu_ctx);
                        if (input_pressed_buttons(0) & (A_BUTTON | B_BUTTON | START_BUTTON)) {
                            sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                            fade_alpha = 0.0f;
                            sub4_phase = 3;
                        }
                        break;
                    case TITLE_SLIDER_FADE_OUT:
                        fade_alpha += frame_dt * 3.0f;
                        if (fade_alpha > 1.0f) {
                            fade_alpha = 1.0f;
                            main_state = 0;
                        }
                        title_volume_slider_render(layer_pool_handle, 1.0f - fade_alpha, y_pos, cfg[sub4_chan]);
                        read_desc_caption_records(4, menu_ctx->sel_idx, (u8)(fade_alpha * 255.0f));
                        read_desc_caption_records(5, 1U, (u8)((1.0f - fade_alpha) * 255.0f));
                        read_desc_caption_records(5, 2U, (u8)((1.0f - fade_alpha) * 255.0f));
                        break;
                    }
                    pad_buttons_clear_mask(0, 0xD000, 0);
                    pad_buttons_clear_mask(0, 0xC00300, 0);
                    pad_buttons_clear_mask(0, 0x300C00, 0);
                    goto state_0_enter;
                }
                break;
            }
        }
        if (((StagePairCtx *)dl_container_mirror_ptr)->stream_base_pending != 0) {
            u32 next_s;
            s32 mstate;
            stream_idx = (stream_idx + 1) & 0xFF;
            if (stream_idx != 0) {
                next_s = stream_idx;
                if (next_s >= 2U) {
                    next_s = 1;
                }
                next_s &= 0xFF;
            } else {
                next_s = 1;
            }
            mstate = menu_ctx->menu_state;
            stream_idx = next_s;
            stream_base = stream_idx;
            if (mstate == 0) {
                stream_idx = 2;
            }
            stream_idx &= -(mstate != 1);
            sprintf(sf.buf2, "backdrop/t_%02d", stream_idx);
            asset_handle = title_stream_key_rebind(((StagePairCtx *)dl_container_mirror_ptr)->stream_key_src_4, sf.buf2);
            ((StagePairCtx *)dl_container_mirror_ptr)->stream_base_pending = 0;
        }
        title_menu_header_crossfade_step(menu_ctx);
        if (time_accum_f > 0.2f && menu_ctx->menu_state == 0) {
            f32 eff_t = (input_ready != 0) ? title_progress_echo_f : 1.0f;
            title_artwork_intro_anim_step(tex_pair, &sf.canvas_state, 1, eff_t, menu_ctx);
        }
        dc0_retry_wait();
        ring_cursor_zeroer();
        ((StagePairCtx *)dl_container_mirror_ptr)->thresh_flag = 0;
        link_thresh_status_sweep(((StagePairCtx *)dl_container_mirror_ptr)->sweep_arg_0, ((StagePairCtx *)dl_container_mirror_ptr)->stream_key_src_4, &((StagePairCtx *)dl_container_mirror_ptr)->sweep_out_word, ((StagePairCtx *)dl_container_mirror_ptr)->sweep_arg_8, (s32)(dt_accum_val_f * 255.0f), g_title_thresh_profile_idx);
        ((StagePairCtx *)dl_container_mirror_ptr)->sweep_out_word = (s32)sf.canvas_state.sweep_out_word;
        sf.canvas_state.sweep_out_word = &((StagePairCtx *)dl_container_mirror_ptr)->sweep_out_word;
        if (main_state == 3) {
            title_save_slots_carousel_render(font_ctx, menu_ctx, &sf.canvas_state, ((StagePairCtx *)dl_container_mirror_ptr)->identity_mtx);
        } else {
            matrix_identity_init(sf.mat84);
            matrix_identity_init(((StagePairCtx *)dl_container_mirror_ptr)->identity_mtx);
        }
        no_controller_overlay_prepend(&sf.canvas_state, title_progress_echo_f);
        sf.canvas_state.heap_free_bytes = zero_arg_heap_free_leaker(layer_pool_handle, -1);
        dl_segment_begin(&sf.canvas_state);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    } while (exit_flag != 1);
    tile_worker_teardown();
    scene_teardown_sync(&sf.canvas_state);
}
/* --- member 1: title_menu_page_build --- */
typedef union TitleMenuStateUnion { int state_b8; float f; } TitleMenuStateUnion;
/* wave79: exact=1968/1968B (+1136B) op=1968/1968B dist=100.0% dw=0 | gcc295_fpfix_o2_r4k_asn64_fnoalias */


TitleMenuCfgScratch *title_menu_page_build(u8 parentIdByte) {
    u32 idx;
    s32 y_idx;
    CaptionMetrics *metrics;

    mem_zero_dcache(&g_title_menu_cfg_scratch, 0x118);
    g_title_menu_cfg_scratch.parent_id = parentIdByte;
    g_title_menu_cfg_scratch.id = parentIdByte;
    g_title_menu_cfg_scratch.base_y = 0x28;

    for (idx = 0; idx < 8U; idx++) {
        g_title_menu_cfg_scratch.scale[idx] = 1.0f;
    }

    idx = 0;
    switch (parentIdByte) {
    case TITLE_PAGE_MAIN:
        g_title_menu_cfg_scratch.title =(u32)( "");
        g_title_menu_cfg_scratch.base_y = 0xAF;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x2C));
        g_title_menu_cfg_scratch.action[idx] = 1;
        g_title_menu_cfg_scratch.param[idx] = 1;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x2D));
        g_title_menu_cfg_scratch.action[idx] = 1;
        g_title_menu_cfg_scratch.param[idx] = 2;
        idx++;
        g_title_menu_cfg_scratch.pos[0].x = 0xAE;
        g_title_menu_cfg_scratch.pos[1].x = 0x98;
        break;

    case TITLE_PAGE_SELECT_GAME:
        g_title_menu_cfg_scratch.title =(u32)( str_table_get(0x2F));
        g_title_menu_cfg_scratch.base_y = -0xF;
        g_title_menu_cfg_scratch.label[idx] =(u32)( "?");
        g_title_menu_cfg_scratch.action[idx] = 3;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( "?");
        g_title_menu_cfg_scratch.action[idx] = 8;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( "?");
        g_title_menu_cfg_scratch.action[idx] = 8;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( "?");
        g_title_menu_cfg_scratch.action[idx] = 8;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x31));
        g_title_menu_cfg_scratch.action[idx] = 5;
        idx++;
        g_title_menu_cfg_scratch.pos[2].x = -0x5A;
        g_title_menu_cfg_scratch.pos[3].x = 0x5A;
        g_title_menu_cfg_scratch.pos[0].y = 0x78;
        g_title_menu_cfg_scratch.pos[1].y = 0x63;
        g_title_menu_cfg_scratch.pos[2].y = 0xAA;
        g_title_menu_cfg_scratch.pos[3].y = 0x86;
        g_title_menu_cfg_scratch.pos[4].y = 0x9B;
        g_title_menu_cfg_scratch.scale[0] = 0.9f;
        g_title_menu_cfg_scratch.scale[1] = 0.6f;
        g_title_menu_cfg_scratch.scale[2] = 0.6f;
        g_title_menu_cfg_scratch.scale[3] = 0.6f;
        g_title_menu_cfg_scratch.scale[4] = 0.9f;
        break;

    case TITLE_PAGE_OPTIONS:
        g_title_menu_cfg_scratch.parent_id = 0;
        g_title_menu_cfg_scratch.title =(u32)( str_table_get(0x2D));
        g_title_menu_cfg_scratch.base_y = 0x28;
        g_title_menu_cfg_scratch.title_y = 0xF;
        idx = collect_menu_strings_by_tag(&g_title_menu_cfg_scratch, 2U, (u8) idx);
        y_idx = 4;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x34));
        g_title_menu_cfg_scratch.action[idx] = 2;
        g_title_menu_cfg_scratch.param[idx] = 3;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x28));
        g_title_menu_cfg_scratch.action[idx] = 2;
        g_title_menu_cfg_scratch.param[idx] = 4;
        idx++;
        if ((*(s32 *)g_game_options_flags) & 0x30) {
            g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x42));
            g_title_menu_cfg_scratch.action[idx] = 0x15;
            idx++;
            y_idx = 5;
        }
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x35));
        g_title_menu_cfg_scratch.action[idx] = 9;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x2E));
        g_title_menu_cfg_scratch.action[idx] = 0x13;
        idx++;
        g_title_menu_cfg_scratch.pos[y_idx].y = 0x11;
        g_title_menu_cfg_scratch.pos[y_idx + 1].y = 0x22;
        break;

    case TITLE_PAGE_SOUND_SETTINGS:
        g_title_menu_cfg_scratch.parent_id = 2;
        g_title_menu_cfg_scratch.title =(u32)( str_table_get(0x33));
        g_title_menu_cfg_scratch.base_y = 0x28;
        g_title_menu_cfg_scratch.title_y = 0xF;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x36));
        g_title_menu_cfg_scratch.action[idx] = 0x10;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x37));
        g_title_menu_cfg_scratch.action[idx] = 0x11;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x38));
        g_title_menu_cfg_scratch.action[idx] = 0x12;
        idx++;
        idx = collect_menu_strings_by_tag(&g_title_menu_cfg_scratch, 3U, (u8) idx);
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x35));
        g_title_menu_cfg_scratch.action[idx] = 0xA;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x2E));
        g_title_menu_cfg_scratch.action[idx] = 2;
        g_title_menu_cfg_scratch.param[idx] = 2;
        idx++;
        g_title_menu_cfg_scratch.pos[4].y = 0x11;
        g_title_menu_cfg_scratch.pos[5].y = 0x22;
        break;

    case TITLE_PAGE_PASSCODES:
        g_title_menu_cfg_scratch.parent_id = 2;
        g_title_menu_cfg_scratch.title =(u32)( str_table_get(0x29));
        g_title_menu_cfg_scratch.base_y = -0x19;
        __builtin_memcpy(&data9_block, &data9_block_first, 9);
        g_title_menu_cfg_scratch.label[idx] =(u32)( (char *)data9_block.raw);
        g_title_menu_cfg_scratch.action[idx] = 0xF;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( "");
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x3B));
        g_title_menu_cfg_scratch.action[idx] = 0xD;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x2E));
        g_title_menu_cfg_scratch.action[idx] = 0xE;
        idx++;
        g_title_menu_cfg_scratch.pos[0].y = 0x1E;
        g_title_menu_cfg_scratch.pos[2].y = 0x94;
        g_title_menu_cfg_scratch.pos[3].y = 0xA5;
        g_title_menu_cfg_scratch.scale[0] = 1.5f;
        break;

    case TITLE_PAGE_MUSEUM:
        g_title_menu_cfg_scratch.title =(u32)( str_table_get(0x41));
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x43));
        g_title_menu_cfg_scratch.action[idx] = 1;
        g_title_menu_cfg_scratch.param[idx] = 7;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x44));
        g_title_menu_cfg_scratch.action[idx] = 0x19;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( str_table_get(0x2E));
        g_title_menu_cfg_scratch.action[idx] = 0x13;
        idx++;
        g_title_menu_cfg_scratch.title_y = 0x11;
        g_title_menu_cfg_scratch.pos[2].y = 0x11;
        break;

    case TITLE_PAGE_CONCERT_HALL:
        g_title_menu_cfg_scratch.title =(u32)( "");
        g_title_menu_cfg_scratch.parent_id = 6;
        g_title_menu_cfg_scratch.label[idx] =(u32)( "prev");
        g_title_menu_cfg_scratch.action[idx] = 0x16;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( "song");
        g_title_menu_cfg_scratch.action[idx] = 0x17;
        idx++;
        g_title_menu_cfg_scratch.label[idx] =(u32)( "next");
        g_title_menu_cfg_scratch.action[idx] = 0x18;
        idx++;
        g_title_menu_cfg_scratch.pos[0].x = -0xD7;
        g_title_menu_cfg_scratch.pos[2].x = 0xD7;
        g_title_menu_cfg_scratch.pos[0].y = 0xC3;
        g_title_menu_cfg_scratch.pos[1].y = 0x9F;
        g_title_menu_cfg_scratch.pos[2].y = 0x7B;
        g_title_menu_cfg_scratch.sel = 2;
        break;
    }

    g_title_menu_cfg_scratch.count = idx;
    g_title_menu_cfg_scratch.mask = 0;
    for (idx = 0; idx < g_title_menu_cfg_scratch.count; idx++) {
        if (get_string_length(F5_PTR(char, g_title_menu_cfg_scratch.label[idx])) != 0) {
            g_title_menu_cfg_scratch.mask |= (1 << idx);
        }
    }

    while (!((g_title_menu_cfg_scratch.mask >> g_title_menu_cfg_scratch.sel) & 1) || g_title_menu_cfg_scratch.action[g_title_menu_cfg_scratch.sel] == 0) {
        g_title_menu_cfg_scratch.sel++;
    }

    title_menu_labels_layout(&g_title_menu_cfg_scratch, (1 << g_title_menu_cfg_scratch.count) - 1, 1U);
    dispatch_caption_records(
        4U,
        F5_PTR(char, g_title_menu_cfg_scratch.title),
        8U,
        (f32) (g_title_menu_cfg_scratch.title_x - 0x100),
        (f32) (g_title_menu_cfg_scratch.base_y + (-0x48 - g_title_menu_cfg_scratch.count * 0x12) + g_title_menu_cfg_scratch.title_y)
    );

    F5_PTR(TitleCaptionMetricsRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)->color[0] = tween_target_red_b.r;
    F5_PTR(TitleCaptionMetricsRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)->color[1] = tween_target_red_b.g;
    F5_PTR(TitleCaptionMetricsRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)->color[2] = tween_target_red_b.b;

    metrics = &F5_PTR(TitleCaptionMetricsRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)->metrics;
    g_title_menu_cfg_scratch.cur_x = metrics->pos_x;
    g_title_menu_cfg_scratch.cur_y = metrics->pos_y;
    ((TitleMenuStateUnion *)&g_title_menu_cfg_scratch.anim_state)->state_b8 = 0;

    return &g_title_menu_cfg_scratch;
}

/* --- member 2: title_menu_labels_layout --- */


void title_menu_labels_layout(TitleMenuCfgScratch *pCaptionProg, u32 channelMaskWord, u8 readDescFlagByte) {
    u32 i = 0;

    if (i < pCaptionProg->count) {
        F5_PTR_CELL(CaptionCtx) *tbl = (F5_PTR_CELL(CaptionCtx) *)g_caption_ctx_table;
        s32 off3c = 0;
        u32 y = 0;

        do {
            if (channelMaskWord & (1 << i)) {
                f32 px = (f32)(pCaptionProg->pos[i].x - 0x100);
                f32 py = ((f32)y - (f32)(pCaptionProg->count * 0x24) * 0.5f) + (f32)pCaptionProg->base_y + (f32)pCaptionProg->pos[i].y;
                CaptionRec *rec;
                dispatch_caption_records(4U, F5_PTR(char, pCaptionProg->label[i]), (u16)i, px, py);
                caption_record_scale_centered(4U, (u16)i, pCaptionProg->scale[i]);
                if (readDescFlagByte != 0) {
                    read_desc_caption_records(4, (u16)i, 0);
                }
                rec = (CaptionRec *)&F5_PTR(u8, (F5_PTR_GET(tbl[4], CaptionCtx))->recs)[off3c];
                if (pCaptionProg->id == 4 && i == 0) {
                    rec->y = py;
                }
                pCaptionProg->scratch_u.scratch.scratch_xs[i] = rec->x;
                pCaptionProg->scratch_u.scratch.scratch_ys[i] = rec->y;
            }
            off3c += 0x3C;
            i++;
            y += 0x24;
        } while (i < pCaptionProg->count);
    }
}

/* --- member 3: collect_menu_strings_by_tag --- */


u8 collect_menu_strings_by_tag(TitleAnimCtx *menuCtx, u8 tagValue, u8 outSlot) {
    u32 entryIdx = 0;
    u32 *flags = g_game_options_flags;
    TblSlotEntry *entryPtr = title_menu_entry_labels_entries;
    while (entryIdx < 3U) {
        if (entryPtr->entry_ptr_byte == tagValue) {
            u32 str_id;
            u32 bit = entryPtr->opt_bit;
            s32 val;
            if (flags[bit >> 5] & (1 << (bit & 0x1F))) {
                str_id = entryPtr->on_str_idx;
            } else {
                str_id = entryPtr->off_str_idx;
            }
            val = str_table_get(str_id);
            menuCtx->menu_scratch_view.menu_strs[outSlot] = val;
            menuCtx->entry_idx[outSlot] = entryIdx;
            menuCtx->tags[outSlot++] = 4;
        }
        entryIdx++;
        entryPtr++;
    }
    return outSlot;
}
/* --- member 4: title_menu_items_animate --- */


void title_menu_items_animate(MenuCtx *pMenuCtx, f32 fadeProgressFloat, u8 writeAlphaFlagByte, u8 applyEaseOffsetFlagByte) {
    u8 menuCmdByteArr[0x40];
    s32 sineOutWordA;
    s32 sineOutWordB;
    s32 sineOutWordC;
    s32 alphaByte;
    f32 easeOffset;
    s32 alpha;
    s32 altSign;
    s32 i;
    CaptionRec *rec;

    pMenuCtx->sine_phase_t += frame_dt;
    sine_ramp_triple_compute(&sineOutWordA, &sineOutWordB, &sineOutWordC, pMenuCtx->sine_phase_t);
    menuCmdByteArr[0] = (u8)sineOutWordA;
    menuCmdByteArr[1] = (u8)sineOutWordB;
    menuCmdByteArr[2] = (u8)sineOutWordC;

    alpha = (s32)(math_ease_in_out_quad(fadeProgressFloat) * 255.0f);
    easeOffset = 250.0f;
    altSign = 0;

    if (applyEaseOffsetFlagByte != 0) {
        rec = &F5_PTR(CaptionRec, ((CaptionCtx *)chan4_driver_ctx_ptr)->recs)[8];
        rec->x = pMenuCtx->title_cur_x + math_ease_in_out_quad(1.0f - fadeProgressFloat) * easeOffset;
        easeOffset = 300.0f;
        altSign = 1;
    }

    alphaByte = alpha & 0xFF;
    for (i = 0; i < (s32)pMenuCtx->sel_count; i++) {
        if (((s32)pMenuCtx->slot_enable_mask >> i) & 1) {
            u8 sel = pMenuCtx->sel_idx;
            u8 *color = (u8 *)&tween_target_red_b;

            if (i == sel) {
                color = menuCmdByteArr;
            }
            if (pMenuCtx->slot_actions[i] == 0) {
                color = (u8 *)&tween_target_red_b;
            }
            if (pMenuCtx->menu_id == 1) {
                if (sel == 0 && i == 1) {
                    color = menuCmdByteArr;
                }
            }

            rec = &F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[4])->recs)[i];
            rec->r = color[0];
            rec->g = color[1];
            rec->b = color[2];

            if (i == pMenuCtx->sel_idx) {
                rec->shadow_dx = (s8)(s32)(-pMenuCtx->shadow_t * 4.0f);
                rec->shadow_dy = (s8)(s32)(pMenuCtx->shadow_t * 4.0f);
            } else {
                rec->shadow_dx = -8;
                rec->shadow_dy = 8;
            }

            if (writeAlphaFlagByte != 0) {
                rec->a = (u8)alpha;
                if (applyEaseOffsetFlagByte != 0) {
                    f32 ease = math_ease_in_out_quad(1.0f - fadeProgressFloat);
                    rec->x = pMenuCtx->slot_x_bases[i] + ((altSign != 0) ? -ease : ease) * easeOffset;
                    altSign ^= 1;
                    easeOffset += 50.0f;
                }
            }
            layer_record_dispatch(((u32)layer_pool_handle), rec, rec->a != 0);
        }
    }

    if ((pMenuCtx->shadow_t < 3.0f) | (fadeProgressFloat < 1.0f)) {
        pMenuCtx->shadow_t += frame_dt * 14.0f;
        if (pMenuCtx->shadow_t >= 3.0f) {
            pMenuCtx->shadow_t = 3.0f;
        }
    }

    read_desc_caption_records(4, 8, alphaByte);
}

/* --- member 5: title_menu_header_crossfade_step --- */


void title_menu_header_crossfade_step(TitleAnimCtx *actor) {
    if (actor->pad_addr[1] != 0 && actor->cross_t == 0.0f) {
        dispatch_caption_records(4U, actor->pad_addr[1], 9U, -256.0f, F5_PTR(LayerRec, ((CaptionCtx *)g_caption_ctx_table[4])->recs)[8].pos_y);
        caption_record_scale_centered(4U, 9U, 1.0f);
        F5_PTR(LayerRec, ((CaptionCtx *)g_caption_ctx_table[4])->recs)[9].r = tween_target_red_b.r;
        F5_PTR(LayerRec, ((CaptionCtx *)g_caption_ctx_table[4])->recs)[9].g = tween_target_red_b.g;
        F5_PTR(LayerRec, ((CaptionCtx *)g_caption_ctx_table[4])->recs)[9].b = tween_target_red_b.b;
        actor->cross_t = 1.0f;
    }
    if (actor->cross_t > 0.0f) {
        actor->cross_t -= frame_dt;
        if (actor->cross_t < 0.0f) {
            actor->cross_t = 0.0f;
        }
        read_desc_caption_records(4U, 8U, (u32)(actor->cross_t * 255.0f) & 0xFF);
        read_desc_caption_records(4U, 9U, (u32)((1.0f - actor->cross_t) * 255.0f) & 0xFF);
        if (actor->cross_t == 0.0f) {
            dispatch_caption_records(4U, actor->pad_addr[1], 8U, -256.0f, ((CaptionRec *)((CaptionCtx *)chan4_driver_ctx_ptr)->recs)[8].y);
            read_desc_caption_records(4U, 8U, 0xFF);
            read_desc_caption_records(4U, 9U, 0);
            actor->pad_addr[1] = 0;
        }
    }
}

/* --- member 34: stage_pair_ctx_construct --- */

static inline s32 stage_pair_ctx_construct(s32 stageNameIdArg) {
    u8 path_buf[64];
    StagePairCtx *ctx;

    ctx = (StagePairCtx *)heap_alloc(0x54, 0U);
    mem_zero_dcache(ctx, 0x54);
    sprintf(path_buf, "backdrop/t_%02ld", stageNameIdArg);
    ctx->sweep_arg_0 = (s32)scene_bundle_build((s32)path_buf, (s32)"backdrop/title_back", 0x1E0U, 0x144U, 0x28, 0x24, 1, 0x400000);
    ctx->stream_key_src_4 = (s32)scene_bundle_build((s32)"backdrop/t_01", (s32)"backdrop/title_back", 0x1E0U, 0x144U, 0x28, 0x24, 0, 0x400000);
    scene_bundle_arm_p = (u32)&dl_container_pending_pump_flush;
    scene_seal_handle_p = (u32)&dl_container_present_kick_copy;
    ctx->render_head_ptr = (u32)&ctx->render_head;
    matrix_identity_init(ctx->identity_mtx);
    return (s32)ctx;
}

/* --- member 6: dispatch_title_menu_entry_labels --- */
/* match_v100: prof=gcc295_fpfix_o2_r4k_asn64 */


void dispatch_title_menu_entry_labels(TitleAnimCtx *pMenuObj) {
    s32 menuEntryIdx;

    for (menuEntryIdx = 0; menuEntryIdx < 8; menuEntryIdx++) {
        if (pMenuObj->tags[menuEntryIdx] == 4) {
            s32 idx = ((s32)pMenuObj->entry_idx[menuEntryIdx]);
            u8 flag = title_menu_entry_labels_entries[idx].opt_bit;
            u16 str_idx;
            s32 str_val;

            if (g_game_options_flags[flag >> 5] & (1 << (flag & 0x1F))) {
                str_idx = title_menu_entry_labels_entries[idx].on_str_idx;
            } else {
                str_idx = title_menu_entry_labels_entries[idx].off_str_idx;
            }
            str_val = str_table_get(str_idx);
            pMenuObj->menu_scratch_view.menu_strs[menuEntryIdx] = str_val;
            dispatch_caption_records(4, str_val, (u16)menuEntryIdx, -256.0f, (f32)(((menuEntryIdx * 0x24) - (pMenuObj->caption_records_u8 * 0x12)) + (*(s16 *)&pMenuObj->y_base_offset)));
        }
    }
}
/* --- member 7: title_letter_wheel_create --- */


         /* size 0x38 */


void *title_letter_wheel_create(void) {
    CapMixerBlock *blk;
    CapEntry *b;
    CapEntry *a;
    s32 i;

    blk = heap_alloc(0x1204, 0);
    mem_zero_dcache((s32)blk, 0x1204);
    matrix_identity_init((s32)blk->mtx_a);
    matrix_identity_init((s32)blk->mtx_b);

    blk->rec_a_link =(u32)( &blk->rec_a_ptr);
    blk->rec_b_link =(u32)( &blk->rec_b_ptr);
    blk->rec_a_ptr =(u32)( blk->emit_rec_a);
    blk->rec_b_ptr =(u32)( &blk->emit_rec_b);
    blk->rec_copy_ptr_a =(u32)( blk->rec_copy_src_a);
    blk->norms_ptr_a =(u32)( blk->quad_norms);
    blk->chan_dirs_ptr =(u32)( blk->chan_dirs);
    blk->mesh_a_flags = 0x06C60182;
    blk->mesh_a_light_list =(u32)( &caption_mixer_block_construct_ptr_value);
    blk->rec_copy_ptr_b =(u32)( blk->rec_copy_src_b);
    blk->norms_ptr_b =(u32)( blk->quad_norms);
    blk->mesh_b_flags = 0x06D60080;
    blk->entries_a_ptr =(u32)( blk->entries_a);
    blk->entries_a_count = 0x1D;
    blk->entries_b_ptr =(u32)( blk->entries_b);
    blk->entries_b_count = 0x1D;

    for (i = 0; i < 0x1D; i++) {
        CapEntry *a = &blk->entries_a[i];
        CapEntry *b = &blk->entries_b[i];
        u16 tile;

        HmtEntry *_hw = F5_PTR(HmtEntry, g_caption_ctx_table[4]);
        a->cmd_len = 0x5E;
        a->cmd_word = 0x0E0C9345;
        a->tile_word = 0;
        b->cmd_len = 0x5E;
        b->cmd_word = 0x0E0C9345;
        b->tile_word = 0;

        tile = caption_tile_id_for_char(_hw->name_ptr, ((u8 *)g_title_letter_wheel_charset)[i]);

        b->vtx_idx_1 = i * 4 + 1;
        a->vtx_idx_3 = i * 4 + 1;
        b->vtx_idx_3 = i * 4 + 2;
        a->vtx_idx_1 = i * 4 + 2;
        b->vtx_idx_2 = i * 4 + 3;
        a->vtx_idx_2 = i * 4 + 3;

        b->tile_word = F5_PACK_MAT_ONLY(tile);
        a->tile_word = F5_PACK_MAT_ONLY(tile);
        b->vtx_idx_0 = i * 4;
        a->vtx_idx_0 = i * 4;
        b->char_idx = i;
        a->char_idx = i;

        a->color[3] = caption_mixer_const_c_w;
        a->color[0] = a->color[3];
        a->color[2] = caption_mixer_const_b_w;
        a->color[1] = a->color[2];

        b->color[3] = caption_mixer_const_a_w;
        b->color[2] = b->color[3];
        b->color[1] = b->color[2];
        b->color[0] = b->color[1];

        b->uv1_s = 0x1000;
        b->uv2_t = 0x1000;
        b->uv2_s = 0x1000;
        b->uv3_t = 0x1000;
        a->uv3_s = 0x1000;
        a->uv2_t = 0x1000;
        a->uv2_s = 0x1000;
        a->uv1_t = 0x1000;

        title_letter_wheel_char_scale_set(blk, (u8)i, 1.0f);
    }

    title_letter_wheel_pose_set(blk, 0.65f, -14.0f);
    node_pending_pair_clear((s32)blk->emit_rec_a);
    node_pending_pair_clear((s32)&blk->emit_rec_b);
    record_emit_driver((s32)blk->emit_rec_a);
    record_emit_driver((s32)&blk->emit_rec_b);
    return blk;
}

/* --- member 8: title_letter_wheel_alpha_set --- */


void title_letter_wheel_alpha_set(TitleAnimCtx *grp, f32 alpha) {
    s32 captionSlotIndex;
    if (alpha < 1.0f) {
        f32 scaled = alpha * 255.0f;
        for (captionSlotIndex = 0; captionSlotIndex < 2; captionSlotIndex++) {
            u8 *pCaptionSlotRgbaBytes;
            grp->cap_slots[captionSlotIndex].flags |= 0x11;
            pCaptionSlotRgbaBytes = grp->cap_slots[captionSlotIndex].rgba;
            pCaptionSlotRgbaBytes[0] = 0xFF;
            pCaptionSlotRgbaBytes[1] = 0xFF;
            pCaptionSlotRgbaBytes[2] = 0xFF;
            pCaptionSlotRgbaBytes[3] = (u8)(u32)scaled;
        }
        return;
    }
    for (captionSlotIndex = 0; captionSlotIndex < 2; captionSlotIndex++) {
        grp->cap_slots[captionSlotIndex].flags &= ~0x11;
    }
}

/* --- member 9: title_letter_wheel_char_scale_set --- */


void title_letter_wheel_char_scale_set(CapMixerBlock *pEmitter, u8 channelIdxByte, f32 quadScaleFloat)
{
  F5Vec3fPadded vec;
  F5Vec3fPadded v2;
  F5Vec3fPadded v3;
  f32 angle;
  f32 dirZFloat;
  f32 adv;
  f32 vx;
  f32 vz;
  f32 scale;
  s32 i;
  s32 j;
  s32 idx;
  angle = ((((f32) channelIdxByte) * F5_TWO_PI_F) / 29.0f) - 0.108330786f;
  adv = (f32) caption_advance_for_char(((s32)((CaptionCtx *)chan4_driver_ctx_ptr)->font_obj_or_cap_entry_ptr), ((u8 *)g_title_letter_wheel_charset)[channelIdxByte]);
  vx = __cosf(angle) * 2.5f;
  vz = math_sin(angle) * 2.5f;
  v2.x = 0.0f;
  v2.z = 0.0f;
  vec.y = 0.0f;
  v2.y = 1.0f;
  vec.x = vx;
  vec.z = vz;
  vec3_normalize((F5Vec3f *) (&vec));
  math_scalar_util_6((F5Vec3f *) (&v3), (F5Vec3f *) (&vec), (F5Vec3f *) (&v2));
  scale = (adv * 0.0125f) * 0.8f;
  v3.x *= scale;
  v3.y *= scale;
  v3.z *= scale;
  idx = channelIdxByte * 4;
  for (i = 0; i < 2; i++)
  {
    for (j = 0; j < 2; j++)
    {
      f32 dz;
      pEmitter->quad_norms[idx].x = (s16) ((s32) ((vx + ((j == 0) ? ((-v3.x) * quadScaleFloat) : (v3.x * quadScaleFloat))) * 256.0f));
      pEmitter->quad_norms[idx].y = (s16) ((s32) ((((((f32) i) + (-0.5f)) * 0.5f) * quadScaleFloat) * 256.0f));
      dirZFloat = (dz = v3.z);
      pEmitter->quad_norms[idx].z = (s16) ((s32) ((vz + (((j == 0) ? (-dirZFloat) : (dz = v3.z)) * quadScaleFloat)) * 256.0f));
      idx++;
    }

  }

  pEmitter->chan_dirs[channelIdxByte].x = -vx;
  pEmitter->chan_dirs[channelIdxByte].y = 0.0f;
  pEmitter->chan_dirs[channelIdxByte].z = -vz;
  vec3_normalize(&pEmitter->chan_dirs[channelIdxByte]);
}
/* --- member 10: title_name_letter_wheel_step --- */
/* match_v103: prof=gcc295_fpfix_o2_r4k_asn64 rodata=0x410bc7e0:140 */


u8 title_name_letter_wheel_step(F5_PTR_CELL(void) *ppPrevSlotObj, TitleLetterWheelCtx *pWheelCtx, f32 alphaFloat, u8 startFlagByte, u8 spinFlagByte, s32 utilCtxWord) {
    f32 identityMatArr[16];
    f32 rotMatArr[16];
    f32 angleRemainderFloat;
    f32 angleCopyFloat;
    f32 fadeInvFloat;
    f32 nextAngleFloat;
    f32 angleVelFloat;
    f32 snapTargetAngleFloat;
    f32 unusedF0;
    f32 charScale;
    f32 unusedF2;
    s32 startFlagWord;
    s32 unusedCondBit1;
    s32 unusedCondBit2;
    u8 charIdx;
    void *pWheelMatBuf;
    void *savedObjWord;
    startFlagWord = startFlagByte;
    if (startFlagWord != 0) {
        if (input_held_buttons(0) & F5_PAD_RIGHT) {
            pWheelCtx->wheel_angle_vel += 7.5f;
            if (pWheelCtx->wheel_angle_vel > 150.0f) {
                pWheelCtx->wheel_angle_vel = 150.0f;
            }
        } else if (input_held_buttons(0) & F5_PAD_LEFT) {
            pWheelCtx->wheel_angle_vel -= 7.5f;
            if (pWheelCtx->wheel_angle_vel < -150.0f) {
                pWheelCtx->wheel_angle_vel = -150.0f;
            }
        } else {
            goto decelerate;
        }
    } else {
decelerate:
        angleVelFloat = pWheelCtx->wheel_angle_vel;
        if (angleVelFloat != 0.0f) {
            if (angleVelFloat < 0.0f) {
                pWheelCtx->wheel_angle_vel = angleVelFloat + (fabsf(angleVelFloat) * 5.0f * 0.04f);
                if (pWheelCtx->wheel_angle_vel > -20.0f) {
                    pWheelCtx->wheel_angle_vel = -20.0f;
                }
            } else if (angleVelFloat > 0.0f) {
                pWheelCtx->wheel_angle_vel = angleVelFloat - (fabsf(angleVelFloat) * 5.0f * 0.04f);
                if (pWheelCtx->wheel_angle_vel < 20.0f) {
                    pWheelCtx->wheel_angle_vel = 20.0f;
                }
            }
            angleRemainderFloat = float_fmod_wrap(pWheelCtx->wheel_angle, 12.413794f);
            snapTargetAngleFloat = (pWheelCtx->wheel_angle - angleRemainderFloat) + 10.0f;
            if (fabsf(pWheelCtx->wheel_angle_vel) < 25.0f) {
                if (pWheelCtx->wheel_angle < snapTargetAngleFloat) {
                    if ((snapTargetAngleFloat - pWheelCtx->wheel_angle) < 0.5f) {
                        goto snap_angle;
                    }
                } else if ((pWheelCtx->wheel_angle - snapTargetAngleFloat) < 0.5f) {
snap_angle:
                    pWheelCtx->wheel_angle = snapTargetAngleFloat;
                    pWheelCtx->wheel_angle_vel = 0.0f;
                }
            }
        }
    }
    nextAngleFloat = pWheelCtx->wheel_angle + (frame_dt * pWheelCtx->wheel_angle_vel);
    pWheelCtx->wheel_angle = nextAngleFloat;
    if (nextAngleFloat < 0.0f) {
        pWheelCtx->wheel_angle = (f32) (nextAngleFloat + 360.0f);
    }
    angleCopyFloat = pWheelCtx->wheel_angle;
    if (angleCopyFloat >= 360.0f) {
        pWheelCtx->wheel_angle = (f32) (angleCopyFloat - 360.0f);
    }
    pWheelMatBuf = pWheelCtx->wheel_mtx_a;
    if (alphaFloat > 0.05f) {
        matrix_scale_init(pWheelMatBuf, 0.37f, 0.37f, 0.37f);
        fadeInvFloat = 1.0f - alphaFloat;
        rot_matrix_angle_neg_call(pWheelMatBuf, pWheelCtx->wheel_angle + (fadeInvFloat * 69.69f));
        sincos_rotate_buffer_scaled(pWheelMatBuf, pWheelCtx->buffer_scale);
        vec3_add_inplace(pWheelMatBuf, 0.0f, pWheelCtx->wheel_y_offset, 2.41421f - (fadeInvFloat * 0.8172f));
        if (utilCtxWord != 0) {
            math_scalar_util_3(utilCtxWord, pWheelMatBuf, pWheelMatBuf);
        }
        c_memcpy(pWheelCtx->wheel_mtx_b, pWheelMatBuf, 0x30);
        identityMatArr[0] = 1.0f;
        identityMatArr[1] = 0.0f;
        identityMatArr[2] = 0.0f;
        rot_matrix_angle_fill_b(rotMatArr, time_accum_f * 85.0f);
        math_scalar_util_4(rotMatArr, identityMatArr, identityMatArr);
        rs3d_lo_sub50_block.identity_mat_arr = *(F5Vec3f *)identityMatArr;
        title_letter_wheel_alpha_set(pWheelCtx, alphaFloat);
        savedObjWord = F5_PTR(void, *F5_PTR(s32, ppPrevSlotObj));
        pWheelCtx->list_next_ptr_u32 =(u32)( (void *) ((&pWheelCtx->list_prev_word_u32)));
        (*(s32 *)ppPrevSlotObj) = pWheelCtx;
        pWheelCtx->list_prev_word_u32 =(u32)( savedObjWord);
    } else {
        pWheelCtx->prev_char_idx_u8 = 0xFFU;
        pWheelCtx->spin_timer = 0.0f;
    }
    charIdx = (u32) (((float_fmod_wrap(pWheelCtx->wheel_angle + 270.0f + 0.04027778f, 360.0f) / 360.0f) * 29.0f) + 0.75f) & 0xFF;
    if (charIdx >= 0x1DU) {
        charIdx = (charIdx - 0x1D) & 0xFF;
    }
    if (charIdx != pWheelCtx->prev_char_idx_u8) {
        if (pWheelCtx->prev_char_idx_u8 != 0xFF) {
            title_letter_wheel_char_scale_set(pWheelCtx, pWheelCtx->prev_char_idx_u8, 1.0f);
            sndFXStartEx(0x2E, 0x50, 0x40, 0);
        }
        pWheelCtx->prev_char_idx_u8 = charIdx;
        pWheelCtx->spin_timer = 0.0f;
    }
    if (spinFlagByte != 0) {
        charScale = (((math_sin(pWheelCtx->spin_timer * 6.2f) * 0.2f) + 0.1f) * alphaFloat) + 1.0f;
    } else {
        charScale = 1.0f;
    }
    title_letter_wheel_char_scale_set(pWheelCtx, charIdx, charScale);
    pWheelCtx->spin_timer = (f32) (pWheelCtx->spin_timer + frame_dt);
    return charIdx;
}
/* --- member 24: title_volume_slider_register --- */
static inline void title_volume_slider_register(s32 dlCtxWord, u8 layerIndexByte) {
    s32 layerIndexLocal;
    s32 dualLayerBoxPtr;

    layerIndexLocal = layerIndexByte;
    dualLayerBoxPtr = dual_layer_box_alloc_init(-0x40, 0x50);
    layer_x_rec_pp = dualLayerBoxPtr;
    record_dl_handoff(dlCtxWord, dualLayerBoxPtr, (layerIndexLocal - 1) & 0xFF);
    record_dl_handoff(dlCtxWord, layer_x_rec_pp + 0x3C, layerIndexLocal);
    rec_fields_dl_handoff_pack(dlCtxWord, layer_x_rec_pp + 0x78, layer_x_rec_pp + 0x3C, 0x80, 0x10, 5.0f, layerIndexLocal);
    ((DualLayerBox *)layer_x_rec_pp)->active_flag = 0;
}

/* --- member 25: dual_layer_box_alloc_init --- */


static inline DualLayerBox *dual_layer_box_alloc_init(s16 x, s16 y) {
    DualLayerBox *box;
    LayerRec *b;
    f32 fx;
    f32 fy;
    u16 *tex_ptr;

    box = heap_alloc(0x90, 0U);
    mem_zero_dcache(box, 0x90);
    box->tex_id = tex_desc_load_register("slider_rectangle", 0, 0);
    box->a.flags |= 3;
    fx = (f32)x;
    fy = (f32)y;
    b = &box->b;
    tex_ptr = &box->tex_id;
    b->pos_x = fx;
    box->a.pos_x = fx;
    b->pos_y = fy;
    box->a.pos_y = fy;
    F5_PTR_STORE(&(b->tile_table), void, tex_ptr);
    F5_PTR_STORE(&(box->a.tile_table), u16, tex_ptr);
    b->w = 1;
    box->a.w = 1;
    b->h = 1;
    box->a.h = 1;
    b->scale_x = 1.0f;
    box->a.scale_x = 1.0f;
    b->scale_y = 1.0f;
    box->a.scale_y = 1.0f;
    b->flags |= 3;
    box->a.color = caption_mixer_const_c_w;
    (*(F5ColorRGBA *)&b->r) = caption_mixer_const_a_w;
    return box;
}

/* --- member 30: title_tile_streamer_start --- */

static inline void title_tile_streamer_start(s32 taskKeyByteArg, s32 tblSlot34ValueArg) {
    s32 allocTaskHandle;

    mem_zero_dcache(&title_artwork_caller_buffer, 0x3C);
    mem_zero_dcache(&g_title_artwork_req_aux_buf, 0x3C);
    mem_zero_dcache(&title_backdrop_load_request_block, 0x3C);
    tile_stream_obj = msgq_heap_init(0x10);
    allocTaskHandle = engine_task_alloc_thunk(4, 0x1000, taskKeyByteArg & 0xFF, &title_tile_streamer, "TIT");
    tile_worker_obj = allocTaskHandle;
    engine_task_start(allocTaskHandle);
    ((TitleStreamLoadReq *)&title_artwork_caller_buffer)->req_kind_3 = 0;
    ((TitleStreamLoadReq *)&title_artwork_caller_buffer)->tile_map_ptr = tblSlot34ValueArg;
    sync_release_pair_post(tile_stream_obj, &title_artwork_caller_buffer);
}

/* --- member 11: title_tile_streamer --- */
/* imp_v107: prof=gcc295_fpfix_o2_r4k_asn64 size=676/676 ex=668/676 dw=2 */
/* imp_v106_cpu: prof=gcc295_fpfix_o2_r4k_asn64 size=676/676 ex=616/676 dw=15 */


void title_tile_streamer(void)
{
  char *nameSuffixPtr;
  char name[0x40];
  JpegOpenCfg cfg;
  s32 ctxOutSlotWord;
  s32 titleAssetWord;
  TileMap *map;
  void *ctx;
  StreamMsg *msg;
  s32 x;
  s32 y;
  int cfgHeightWord;
  u16 idx;
  s32 off;
  InstRec *rec;
  mem_zero_dcache(&cfg, 0x20);
  titleAssetWord = 0;
  map = F5_PTR_LOAD((((u8 *) blocking_acquire_wrapper(tile_stream_obj)) + 0x34), TileMap);
  cfg.w = F5_U16_LO8(&((u16 *)&map->hdr_type)[0]);
  cfg.h = F5_U16_LO8(&((u16 *)&map->hdr_type)[1]);
  cfg.color_fmt = 2;
  cfg.flags_byte = 0;
  cfg.mode = 0x10;
  nameSuffixPtr = name + 4;
  __builtin_memcpy(name, "<NONE>", 7);
  cfgHeightWord = 0x20;
  x = 0;
  y = 0;
  ctx = 0;
  for (;;)
  {
    msg = (StreamMsg *) status_checked_acquire_wrapper(tile_stream_obj);
    if (msg != 0)
    {
      switch (msg->type)
      {
        case TITLE_STREAM_MSG_BACKDROP_INCREMENTAL:
          if (ctx != 0)
          {
            jpeg_destroy_context(ctx);
          }
          name_table_entry_walk(name, (char *) msg->name);
          cfg.w = F5_U16_LO8(&((u16 *)&map->hdr_type)[0]);
          cfg.h = F5_U16_LO8(&((u16 *)&map->hdr_type)[1]);
          ctx = jpeg_open(name, &cfg, &ctxOutSlotWord);
          y = 0;
          map = (TileMap *) F5_PTR(TileCfgHeader, msg->cfg_hdr);
          titleAssetWord = msg->title_asset_word;
          x = 0;
          break;

        case TITLE_STREAM_MSG_SUBMAP_IMMEDIATE:
          cfg.w = 0x20;
          cfg.h = cfgHeightWord;
        {
          void *sub_ctx = jpeg_open(msg->name, &cfg, &ctxOutSlotWord);
          for (y = 0; y < F5_PTR(TileSubMap, msg->sub_map)->h; y++)
          {
            for (x = 0; x < F5_PTR(TileSubMap, msg->sub_map)->w; x++)
            {
              idx = ((TexMat *)texmat_table)[F5_PTR(u16, F5_PTR(TileSubMap, msg->sub_map)->tiles)[x + (y * F5_PTR(TileSubMap, msg->sub_map)->w)]].idx;
              off = idx * 0x28;
              rec = &((InstRec *)inst_rec_tbl)[idx];
              jpeg_decode_tile(sub_ctx, rec->tex_off, 1);
            }
          }

          jpeg_destroy_context(sub_ctx);
        }
          tile_map_ready_latch = 1;
          break;
      }
    }
    if (ctx != 0)
    {
      idx = ((TexMat *)texmat_table)[map->tiles[x + (y * map->w)]].idx;
      off = idx * 0x28;
      rec = &((InstRec *)inst_rec_tbl)[idx];
      jpeg_decode_tile(ctx, rec->tex_off, 1);
      x++;
      if (x == map->w)
      {
        y++;
        x = 0;
        if (y == map->h)
        {
          jpeg_destroy_context(ctx);
          ctx = 0;
          w6_title_asset_global_a = titleAssetWord;
        }
      }
    }
  }

}
/* --- member 12: title_save_slots_grids_create --- */


FontGridCtx *title_save_slots_grids_create(void) {
    FontGridCtx *ctx;
    s32 i;
    char tex_name[64];
    char grid_name[64];

    ctx = heap_alloc(0xD4, 0U);
    mem_zero_dcache(ctx, 0xD4);
    title_save_slots_ctx_reset(ctx);
    for (i = 0; i < 3; i++) {
        if (ctx->slot_ids[i] != 0) {
            sprintf(tex_name, "backdrop/l_%02ld", save_slot_unlocked_level_calc(ctx->slot_ids[i]));
        } else {
            __builtin_memcpy(tex_name, "backdrop/l_blank", 0x11);
        }
        sprintf(grid_name, "backdrop/a_%02ld", i);
        ctx->nodes[i] =(u32)( grid_node_constructor(tex_name, grid_name, 0x08000000, 0xC0, 0x80, 0x20, 0x20, 0));
    }
    ctx->tail = (u32)(ctx->slot_nodes_buf);
    ctx->node_list_head =(u32)( &F5_PTR(FontGridNode, ctx->nodes[0])->next);
    F5_PTR_STORE(&F5_PTR(FontGridNode, ctx->nodes[0])->next, void, &F5_PTR(FontGridNode, ctx->nodes[1])->next);
    F5_PTR_STORE(&F5_PTR(FontGridNode, ctx->nodes[1])->next, void, &F5_PTR(FontGridNode, ctx->nodes[2])->next);
    return ctx;
}

/* --- member 13: title_save_slots_labels_update --- */
/* match_v105: prof=gcc295_w32_o2_r4k_asn64 */


void title_save_slots_labels_update(UiArg0Ctx *captionCtx, TitleSaveSlotSrcCtx *textSlotSrcCtx, u32 baseSlotIdx) {
    TripleIdx idxs = { { 0, 3, 2 } };
    
    s32 i;
    s32 slot_val;
    s32 val;

    for (i = 0; i < 3; i++) {
        u32 idx = (baseSlotIdx + i) % 3;
        void *src = F5_PTR(void, textSlotSrcCtx->slot_src_ptrs[idx]);
        captionCtx->stage_word_slot[idxs.vals[i]] =(u32)( g_title_save_slot_codes[i].s);
        if (src != NULL) {
            packed_three_char_code_decode(src, g_title_save_slot_codes[i].s);
        } else {
            { static const TitleSaveSlotCode d4 = { "---" }; g_title_save_slot_codes[i] = d4; }
        }
    }
    slot_val = textSlotSrcCtx->slot_src_ptrs[baseSlotIdx];
    if (slot_val != 0) {
        val = str_table_get(save_slot_unlocked_level_calc(slot_val));
    } else {
        val = (s32)"";
    }
    captionCtx->level_name_str = val;
    title_menu_labels_layout(captionCtx, 0xF, 0);
}

/* --- member 14: title_menu_state_step --- */


u32 title_menu_state_step(TitleAnimCtx *pMenuCtx, s32 captionHandleWord, TitleMenuCaptionCtx *pCaptionCtx)
{
  f32 letterRotMtx[16];
  int nextStateCode;
  f32 t;
  u32 alpha;
  s32 done = 1;
  rot_matrix_angle_fill(letterRotMtx, pMenuCtx->angle);
  vec3_add_inplace(letterRotMtx, 0.0f, 0.0f, 14.5f);
  t = pMenuCtx->anim_t;
  if (t > 0.5f)
  {
    t = (1.0f - t) * 2.0f;
  }
  else
  {
    t = t * 2.0f;
  }
  alpha = (u32) ((1.0f - math_ease_in_out_quad(t)) * 255.0f);
  pMenuCtx->alpha_slot0 = alpha;
  pMenuCtx->alpha_slot1 = alpha;
  pMenuCtx->alpha_slot2 = alpha;
  switch (pMenuCtx->state_code)
  {
    case SAVE_CAROUSEL_ENTER_FADE_IN:
      pMenuCtx->fade_t += frame_dt * 0.65f;
      if (pMenuCtx->fade_t >= 1.0f)
    {
      pMenuCtx->fade_t = 1.0f;
      pMenuCtx->state_code = 3;
    }
      pMenuCtx->fade_alpha = (u32) (pMenuCtx->fade_t * 255.0f);
      break;

    case SAVE_CAROUSEL_EXIT_FADE_OUT:
      if ((pMenuCtx->sel_slot != 0) && (pMenuCtx->exit_code != 3))
    {
      f32 dir = (pMenuCtx->sel_slot == 2) ? (1.0f) : (-1.0f);
      pMenuCtx->anim_t += frame_dt;
      if (pMenuCtx->anim_t > 1.0f)
      {
        pMenuCtx->anim_t = 1.0f;
      }
      pMenuCtx->angle = (((f32) pMenuCtx->sel_slot) + (dir * math_ease_in_out_quad(pMenuCtx->anim_t))) * 120.0f;
    }
    else
    {
      pMenuCtx->anim_t = 1.0f;
    }
      if (pMenuCtx->anim_t > 0.45f)
    {
      if (pMenuCtx->exit_code != 3)
      {
        pMenuCtx->fade_t -= frame_dt * 0.65f;
        if (pMenuCtx->fade_t <= 0.0f)
        {
          pMenuCtx->fade_t = 0.0f;
        }
        title_menu_items_animate(pCaptionCtx, pMenuCtx->fade_t, 1, 1);
        pMenuCtx->fade_alpha = (u32) (pMenuCtx->fade_t * 255.0f);
        return (pMenuCtx->fade_t == 0.0f) ? (pMenuCtx->exit_code) : (1);
      }
      else
      {
        pMenuCtx->exit_t -= frame_dt * 1.25f;
        if (pMenuCtx->exit_t < 0.0f)
        {
          pMenuCtx->exit_t = 0.0f;
        }
        dt_accum_val_f = pMenuCtx->exit_t;
        title_menu_items_animate(pCaptionCtx, pMenuCtx->exit_t, 1, 0);
        pMenuCtx->fade_alpha = dt_accum_val_f * 255.0f;
        return (dt_accum_val_f == 0.0f) ? (pMenuCtx->exit_code) : (1);
      }
    }

    case SAVE_CAROUSEL_ROTATE:
      pMenuCtx->anim_t += frame_dt;
      if (pMenuCtx->anim_t >= 1.0f)
    {
      pMenuCtx->sel_slot = (s32) (((f32) pMenuCtx->sel_slot) + pMenuCtx->dir_or_holder.slot_dir);
      if (pMenuCtx->sel_slot < 0)
      {
        pMenuCtx->sel_slot += 3;
      }
      if (pMenuCtx->sel_slot >= 3)
      {
        pMenuCtx->sel_slot -= 3;
      }
      pMenuCtx->anim_t = 0.0f;
      pMenuCtx->state_code = 3;
    }
      pMenuCtx->angle = (((f32) pMenuCtx->sel_slot) + (pMenuCtx->dir_or_holder.slot_dir * math_ease_in_out_quad(pMenuCtx->anim_t))) * 120.0f;
      break;

    case SAVE_CAROUSEL_BROWSE:
      if (input_pressed_buttons(0) & F5_PAD_LEFT)
    {
      pMenuCtx->anim_t = 0.0f;
      pMenuCtx->pend_or_phase.pend_flag = 1;
      pMenuCtx->state_code = 2;
      pMenuCtx->dir_or_holder.slot_dir = -1.0f;
      sndFXStartEx(0x16E, 0x41, 0x40, 0);
    }
      if (input_pressed_buttons(0) & F5_PAD_RIGHT)
    {
      pMenuCtx->anim_t = 0.0f;
      pMenuCtx->pend_or_phase.pend_flag = 1;
      pMenuCtx->state_code = 2;
      pMenuCtx->dir_or_holder.slot_dir = 1.0f;
      sndFXStartEx(0x16E, 0x41, 0x40, 0);
    }
      if (input_pressed_buttons(0) & B_BUTTON)
    {
      pMenuCtx->anim_t = 0.0f;
      pMenuCtx->state_code = 1;
      sndFXStartEx(0x16A, 0x50, 0x40, 0);
    }
      switch (pMenuCtx->sub_cmd)
    {
      case SAVE_CAROUSEL_CMD_NEW_GAME:
        if (title_save_slot_backdrop_is_idle(pMenuCtx) != 0)
      {
        void *s;
        {
          HandleObj *h = (HandleObj *)g_title_letter_wheel_handle;
          f32 a = -0.8f;
          f32 b = -10.0f;
          h->stored_default_f = 86.8997f;
          h->wheel_angle_vel = 0.0f;
          h->wheel_y_offset = a;
          h->wheel_tilt_angle = b;
        }
        s = str_table_get(0x32);
        if (pCaptionCtx->str_delay_t == 0.0f)
        {
          F5_PTR_STORE(&pCaptionCtx->pending_str_ptr, void, s);
        }
        title_save_slot_backdrop_set(pMenuCtx, "l_00");
        pMenuCtx->sub_cmd = 0;
        pMenuCtx->sub_t = 0.0f;
        pMenuCtx->state_code = 4;
        F5_PTR_STORE(&pCaptionCtx->str10, void, str_table_get(0));
        title_menu_labels_layout(pCaptionCtx, 2, 0);
        pMenuCtx->alpha_slot1 = 0;
      }
        break;

      case SAVE_CAROUSEL_CMD_LOAD_GAME:
      {
        s32 slot;
        pMenuCtx->exit_code = 3;
        nextStateCode = 1;
        pMenuCtx->exit_t = 1.0f;
        slot = pMenuCtx->sel_slot;
        pMenuCtx->state_code = nextStateCode;
        g_engine_game_state.next_state = nextStateCode;
        g_engine_game_state.sel_pad = pMenuCtx->pad_idx[slot];
        audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 0x83, 0, 0.5f);
        break;
      }

      case SAVE_CAROUSEL_CMD_ERASE_SLOT:
      {
        void *s = str_table_get(0x30);
        if (pCaptionCtx->str_delay_t == 0.0f)
        {
          F5_PTR_STORE(&pCaptionCtx->pending_str_ptr, void, s);
        }
        pMenuCtx->del_step = -1;
        pMenuCtx->sub_cmd = 0;
        pMenuCtx->state_code = 11;
        pMenuCtx->sub_t = 1.0f;
        break;
      }

    }

      break;

    case SAVE_CAROUSEL_NAME_WHEEL_IN:
    {
      u32 v;
      pMenuCtx->sub_t += frame_dt;
      if (pMenuCtx->sub_t >= 1.0f)
      {
        pMenuCtx->sub_cmd = 0;
        pMenuCtx->name_len = 0;
        pMenuCtx->sub_t = 1.0f;
        pMenuCtx->state_code = 6;
      }
      pMenuCtx->alpha_slot1 = (u32) (pMenuCtx->sub_t * 255.0f);
      v = (u32) ((1.0f - pMenuCtx->sub_t) * 255.0f);
      pMenuCtx->alpha_slot4 = v;
      pMenuCtx->alpha_sub = v;
      pMenuCtx->alpha_slot2 = v;
      title_name_letter_wheel_step(F5_PTR(void, captionHandleWord), (void *)g_title_letter_wheel_handle, math_ease_in_out_quad(pMenuCtx->sub_t), 0, 0, letterRotMtx);
      break;
    }

    case SAVE_CAROUSEL_NAME_ENTRY:
    {
      s32 ch;
      u8 len;
      pMenuCtx->alpha_slot4 = 0;
      pMenuCtx->alpha_sub = 0;
      pMenuCtx->alpha_slot2 = 0;
      ch = title_name_letter_wheel_step(F5_PTR(void, captionHandleWord), (void *)g_title_letter_wheel_handle, 1.0f, 1, 1, letterRotMtx);
      if (((HandleObj *)g_title_letter_wheel_handle)->wheel_angle_vel == 0.0f)
      {
        if (input_pressed_buttons(0) & (A_BUTTON | START_BUTTON))
        {
          if (pMenuCtx->name_len < 3)
          {
            F5_PTR(char, pCaptionCtx->name_buf)[pMenuCtx->name_len++] = ((u8 *)g_title_letter_wheel_charset)[ch];
            sndFXStartEx(0xC, 0x50, 0x40, 0);
            title_menu_labels_layout(pCaptionCtx, 1, 0);
          }
          else
          {
            sndFXStartEx(0x2F5, 0x50, 0x40, 0);
          }
        }
        if (input_pressed_buttons(0) & B_BUTTON)
        {
          if (pMenuCtx->name_len != 0)
          {
            sndFXStartEx(0x208, 0x37, 0x40, 0);
            F5_PTR(char, pCaptionCtx->name_buf)[--pMenuCtx->name_len] = '-';
            title_menu_labels_layout(pCaptionCtx, 1, 0);
          }
          else
          {
            sndFXStartEx(0x2F5, 0x50, 0x40, 0);
          }
        }
        len = pMenuCtx->name_len;
        if (len == 3)
        {
          void *s;
          F5_PTR_STORE(&pCaptionCtx->str14, void, str_table_get(0x3C));
          F5_PTR_STORE(&pCaptionCtx->str18, void, str_table_get(0x3E));
          F5_PTR_STORE(&pCaptionCtx->str1c, void, str_table_get(0x3F));
          pCaptionCtx->action_slot0 = 8;
          pCaptionCtx->action_slot2 = 0;
          pCaptionCtx->action_slot3 = 6;
          pCaptionCtx->action_slot4 = 7;
          pCaptionCtx->chan0_pos_x = 0;
          pCaptionCtx->chan1_pos_x = -0x34;
          pCaptionCtx->chan2_pos_x = 0x34;
          pCaptionCtx->chan0_pos_y = 0x98;
          pCaptionCtx->chan1_pos_y = 0xA2;
          pCaptionCtx->chan2_pos_y = 0x7E;
          pCaptionCtx->name_len = len;
          pCaptionCtx->chan_scale_0 = 1.0f;
          pCaptionCtx->chan_scale_1 = 0.8f;
          pCaptionCtx->chan_scale_2 = 0.8f;
          pCaptionCtx->chan_enable_mask |= 0x1C;
          title_menu_labels_layout(pCaptionCtx, 0x1C, 0);
          pCaptionCtx->anim_t = 0.0f;
          s = str_table_get(0x2F);
          if (pCaptionCtx->str_delay_t == 0.0f)
          {
            F5_PTR_STORE(&pCaptionCtx->pending_str_ptr, void, s);
          }
          pMenuCtx->sub_t = 0.0f;
          pMenuCtx->state_code = 7;
        }
      }
      break;
    }

    case SAVE_CAROUSEL_NAME_WHEEL_OUT:
    {
      u32 v;
      pMenuCtx->sub_t += frame_dt;
      if (pMenuCtx->sub_t >= 1.0f)
      {
        pMenuCtx->sub_cmd = 0;
        pMenuCtx->sub_t = 1.0f;
        pMenuCtx->state_code = 9;
      }
      v = (u32) (pMenuCtx->sub_t * 255.0f);
      pMenuCtx->alpha_slot4 = v;
      pMenuCtx->alpha_slot2 = v;
      title_name_letter_wheel_step(F5_PTR(void, captionHandleWord), (void *)g_title_letter_wheel_handle, math_ease_in_out_quad(1.0f - pMenuCtx->sub_t), 0, 0, letterRotMtx);
      break;
    }

    case SAVE_CAROUSEL_NAME_CONFIRM:
    {
      s32 slot = pMenuCtx->sel_slot;
      if (((s32)pMenuCtx->slot_ready[slot]) == 0)
      {
        switch (pMenuCtx->sub_cmd)
        {
          case SAVE_CAROUSEL_CMD_CONFIRM_YES:
            pMenuCtx->state_code = 1;
            pMenuCtx->exit_code = 3;
            g_engine_game_state.next_state = 2;
            pMenuCtx->exit_t = 1.0f;
            g_engine_game_state.sel_pad = pMenuCtx->pad_idx[slot];
            name_table_entry_walk(((char *)g_engine_game_state.name_code), F5_PTR(char, pCaptionCtx->name_buf));
            audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 0x83, 0, 0.5f);
            break;

          case SAVE_CAROUSEL_CMD_CONFIRM_NO:
          {
            char *p = F5_PTR(char, pCaptionCtx->name_buf);
            p[2] = '-';
            p[1] = '-';
            p[0] = '-';
            title_menu_labels_layout(pCaptionCtx, 1, 0);
            title_save_slot_backdrop_set(pMenuCtx, "l_blank");
            pMenuCtx->sub_cmd = 0;
            pMenuCtx->state_code = 8;
            pMenuCtx->sub_t = 1.0f;
            break;
          }

        }

      }
      break;
    }

    case SAVE_CAROUSEL_NAME_CANCEL_OUT:
    {
      u32 v;
      pMenuCtx->sub_t -= frame_dt;
      if (pMenuCtx->sub_t <= 0.0f)
      {
        F5_PTR_STORE(&pCaptionCtx->str1c, void, str_table_get(0x31));
        title_save_slots_labels_update(pCaptionCtx, pMenuCtx, pMenuCtx->sel_slot);
        pCaptionCtx->action_slot0 = 3;
        pCaptionCtx->action_slot2 = 0;
        pCaptionCtx->action_slot3 = 0;
        pCaptionCtx->action_slot4 = 5;
        pCaptionCtx->chan0_pos_x = -0x5A;
        pCaptionCtx->chan1_pos_x = 0x5A;
        pCaptionCtx->chan2_pos_x = 0;
        pCaptionCtx->chan0_pos_y = 0xAA;
        pCaptionCtx->chan1_pos_y = 0x86;
        pCaptionCtx->chan2_pos_y = 0x9B;
        pCaptionCtx->name_len = 0;
        pCaptionCtx->chan_scale_1 = 0.6f;
        pCaptionCtx->chan_scale_0 = 0.6f;
        pCaptionCtx->chan_scale_2 = 0.9f;
        title_menu_labels_layout(pCaptionCtx, 0x1F, 0);
        pCaptionCtx->anim_t = 0.0f;
        pMenuCtx->sub_t = 0.0f;
        pMenuCtx->state_code = 5;
      }
      v = (u32) (pMenuCtx->sub_t * 255.0f);
      pMenuCtx->alpha_slot4 = v;
      pMenuCtx->alpha_slot2 = v;
      pMenuCtx->alpha_slot1 = v;
      break;
    }

    case SAVE_CAROUSEL_RESTORE_FADE_IN:
    {
      u32 v;
      pMenuCtx->sub_t += frame_dt;
      if (pMenuCtx->sub_t >= 1.0f)
      {
        pMenuCtx->sub_t = 1.0f;
        pMenuCtx->state_code = 3;
      }
      v = (u32) (pMenuCtx->sub_t * 255.0f);
      pMenuCtx->alpha_slot4 = v;
      pMenuCtx->alpha_sub = v;
      pMenuCtx->alpha_slot2 = v;
      break;
    }

    case SAVE_CAROUSEL_ERASE_PROMPT_IN:
    {
      u32 v;
      pMenuCtx->sub_t += frame_dt * 1.3f;
      if (pMenuCtx->sub_t >= 1.0f)
      {
        pMenuCtx->sub_cmd = 0;
        pMenuCtx->sub_t = 1.0f;
        pMenuCtx->state_code = 12;
      }
      v = (u32) (pMenuCtx->sub_t * 255.0f);
      pMenuCtx->alpha_slot4 = v;
      pMenuCtx->alpha_slot2 = v;
      break;
    }

    case SAVE_CAROUSEL_ERASE_CONFIRM:
      switch (pMenuCtx->sub_cmd)
    {
      case SAVE_CAROUSEL_CMD_CONFIRM_YES:
        pMenuCtx->del_step++;
        if (pMenuCtx->del_step == 1)
      {
        void *s;
        save_slot_erase(pMenuCtx->pad_idx[pMenuCtx->sel_slot]);
        title_save_slot_backdrop_set(pMenuCtx, "l_blank");
        F5_PTR_STORE(&pCaptionCtx->str10, void, "");
        pMenuCtx->pad_addr[pMenuCtx->sel_slot] = 0;
        title_menu_labels_layout(pCaptionCtx, 2, 0);
        s = str_table_get(0x2F);
        if (pCaptionCtx->str_delay_t == 0.0f)
        {
          F5_PTR_STORE(&pCaptionCtx->pending_str_ptr, void, s);
        }
      }
        pMenuCtx->sub_cmd = 0;
        pMenuCtx->state_code = 11;
        break;

      case SAVE_CAROUSEL_CMD_CONFIRM_NO:
      {
        void *s = str_table_get(0x2F);
        if (pCaptionCtx->str_delay_t == 0.0f)
        {
          F5_PTR_STORE(&pCaptionCtx->pending_str_ptr, void, s);
        }
        pMenuCtx->sub_cmd = 0;
        pMenuCtx->del_step = 1;
        pMenuCtx->state_code = 11;
        break;
      }

    }

      break;

    case SAVE_CAROUSEL_ERASE_PROMPT_OUT:
    {
      u32 v;
      pMenuCtx->sub_t -= frame_dt * 1.3f;
      if (pMenuCtx->sub_t <= 0.0f)
      {
        pMenuCtx->sub_t = 0.0f;
        if (pMenuCtx->del_step == (-1))
        {
          F5_PTR_STORE(&pCaptionCtx->str14, void, str_table_get(0x3C));
          F5_PTR_STORE(&pCaptionCtx->str18, void, str_table_get(0x3E));
          F5_PTR_STORE(&pCaptionCtx->str1c, void, str_table_get(0x3F));
          pCaptionCtx->action_slot0 = 8;
          pCaptionCtx->action_slot2 = 0;
          pCaptionCtx->action_slot3 = 6;
          pCaptionCtx->action_slot4 = 7;
          pCaptionCtx->chan0_pos_x = 0;
          pCaptionCtx->chan1_pos_x = -0x34;
          pCaptionCtx->chan2_pos_x = 0x34;
          pCaptionCtx->chan0_pos_y = 0x98;
          pCaptionCtx->chan1_pos_y = 0xA2;
          pCaptionCtx->chan2_pos_y = 0x7E;
          pCaptionCtx->name_len = 3;
          pCaptionCtx->chan_scale_0 = 1.0f;
          pCaptionCtx->chan_scale_1 = 0.8f;
          pCaptionCtx->chan_scale_2 = 0.8f;
          pCaptionCtx->chan_enable_mask |= 0x1C;
          title_menu_labels_layout(pCaptionCtx, 0x1C, 0);
          pCaptionCtx->anim_t = 0.0f;
          pMenuCtx->state_code = 10;
        }
        else
          if (pMenuCtx->del_step == 0)
        {
          F5_PTR_STORE(&pCaptionCtx->str14, void, str_table_get(0x3D));
          pCaptionCtx->chan_scale_0 = 1.1f;
          title_menu_labels_layout(pCaptionCtx, 4, 0);
          pMenuCtx->state_code = 10;
        }
        else
        {
          F5_PTR_STORE(&pCaptionCtx->str1c, void, str_table_get(0x31));
          title_save_slots_labels_update(pCaptionCtx, pMenuCtx, pMenuCtx->sel_slot);
          pCaptionCtx->action_slot0 = 3;
          pCaptionCtx->action_slot2 = 0;
          pCaptionCtx->action_slot3 = 0;
          pCaptionCtx->action_slot4 = 5;
          pCaptionCtx->chan0_pos_x = -0x5A;
          pCaptionCtx->chan1_pos_x = 0x5A;
          pCaptionCtx->chan2_pos_x = 0;
          pCaptionCtx->chan0_pos_y = 0xAA;
          pCaptionCtx->chan1_pos_y = 0x86;
          pCaptionCtx->chan2_pos_y = 0x9B;
          pCaptionCtx->name_len = 0;
          pCaptionCtx->chan_scale_1 = 0.6f;
          pCaptionCtx->chan_scale_0 = 0.6f;
          pCaptionCtx->chan_scale_2 = 0.9f;
          title_menu_labels_layout(pCaptionCtx, 0x1F, 0);
          pCaptionCtx->anim_t = 0.0f;
          pMenuCtx->state_code = 5;
        }
      }
      v = (u32) (pMenuCtx->sub_t * 255.0f);
      pMenuCtx->alpha_slot4 = v;
      pMenuCtx->alpha_slot2 = v;
      if (pMenuCtx->alpha_sub != 0)
      {
        pMenuCtx->alpha_sub = (u32) (pMenuCtx->sub_t * 255.0f);
      }
      break;
    }

  }

  if ((pMenuCtx->state_code != 9) && (pMenuCtx->state_code != 12))
  {
    pad_buttons_clear_mask(0, 0xC04300, 0);
  }
  return !done;
}
/* --- member 15: title_save_slots_carousel_render --- */


void title_save_slots_carousel_render(TitleAnimCtx *pAnimCtx, s32 slotIdxWord, CaptionRec *pOutRec, void *pOutTransformBuf) {
    F5Vec3fPadded slotLocalPosVec;
    F5Vec3fPadded xformedPosVec;
    u8 mtx90[0x40];
    s32 i;
    u32 tmp;
    u8 *dst;

    slotLocalPosVec.x = 0.0f;
    slotLocalPosVec.z = 0.0f;
    slotLocalPosVec.y = -3.0f;
    for (i = 0; i < 3; i++) {
        rot_matrix_angle_fill(mtx90, (f32)i * 120.0f);
        math_scalar_util_4(mtx90, &slotLocalPosVec, &xformedPosVec);
        matrix_scale_mul(mtx90, 0.65f, 0.65f, 0.65f);
        dst = &((u8 *)(pAnimCtx->chan4_ptrs_view.ptrs[i]))[0x24];
        c_memcpy(dst, mtx90, 0x30);
        vec3_add_inplace(dst, xformedPosVec.x, xformedPosVec.y, 21.625f);
    }

    dst = ((u8 *)&pAnimCtx->menu_scratch_view.mtx_scratch[0x10]);
    cast_walk_rec_init_triple(dst, 0.0f, 0.0f, -21.625f);
    rot_matrix_angle_scaled_call(dst, -pAnimCtx->angle);
    sincos_rotate_buffer_scaled(dst, -(math_sin(time_accum_f) * 1.5f + 20.0f) * pAnimCtx->fade_t);
    rot_matrix_angle_scaled_call(dst, pAnimCtx->angle);
    vec3_add_inplace(dst, 0.0f, 0.0f, 21.625f);
    c_memcpy(pOutTransformBuf, dst, 0x30);

    slotLocalPosVec.x = 0.0f;
    slotLocalPosVec.z = 0.0f;
    slotLocalPosVec.y = -1.5f;
    slotLocalPosVec.x *= math_ease_in_out_quad(pAnimCtx->fade_t);
    slotLocalPosVec.y *= math_ease_in_out_quad(pAnimCtx->fade_t);
    slotLocalPosVec.z *= math_ease_in_out_quad(pAnimCtx->fade_t);
    rot_matrix_angle_fill(mtx90, pAnimCtx->angle);
    math_scalar_util_4(mtx90, &slotLocalPosVec, &slotLocalPosVec);
    vec3_add_inplace(mtx90, slotLocalPosVec.x, slotLocalPosVec.y, math_ease_in_out_quad(pAnimCtx->fade_t) * 14.0f);
    mtx_inverse_3x3(((u8 *)&pOutRec->sy), mtx90);

    tmp = ((u32)pOutRec->next);
    {
        u32 mode = pAnimCtx->state_code;
        pOutRec->next = (u32)((u32 *)&pAnimCtx->menu_scratch_view.mtx_scratch[0]);
        pAnimCtx->menu_scratch_view.menu_strs[0] = tmp;

        if (mode >= 2) {
            read_desc_caption_records(4, 0, pAnimCtx->alpha_slot0);
            read_desc_caption_records(4, 1, pAnimCtx->alpha_slot1);
            read_desc_caption_records(4, 2, pAnimCtx->alpha_slot2);
            read_desc_caption_records(4, 3, pAnimCtx->alpha_slot2);
            read_desc_caption_records(4, 4, pAnimCtx->alpha_slot4);
        }
    }

    title_save_slot_backdrops_update((TitleAnimArgU *)pAnimCtx);
    if (pAnimCtx->pend_or_phase.pend_flag != 0) {
        if (pAnimCtx->anim_t >= 0.5f) {
            s32 r = (s32)((f32)pAnimCtx->sel_slot + pAnimCtx->dir_or_holder.slot_dir);
            if (r < 0) {
                r += 3;
            }
            if (r >= 3) {
                r -= 3;
            }
            title_save_slots_labels_update(F5_PTR(void, slotIdxWord), pAnimCtx, r);
            pAnimCtx->pend_or_phase.pend_flag = 0;
        }
    }
}
/* --- member 16: title_save_slot_backdrops_update --- */


void title_save_slot_backdrops_update(TitleAnimArgU *pAnimCtxU) {
    TitleBackdropAnimCtx *pAnimCtx = (TitleBackdropAnimCtx *)pAnimCtxU;
    s32 i;
    s32 slot;
    f32 val;
    TitleBackdropLayerRgba *layer;

    for (i = 0; i < 3; i++) {
        switch (pAnimCtx->layer_state_arr[i]) {
        case SAVE_BACKDROP_IDLE:
            if (get_string_length(pAnimCtx->backdrop_name_arr[i]) != 0) {
                pAnimCtx->layer_state_arr[i] = 3;
            }
            break;
        case SAVE_BACKDROP_WAIT_STREAM:
            if (tile_map_ready_latch == 1) {
                pAnimCtx->layer_state_arr[i] = 2;
                pAnimCtx->backdrop_name_arr[i][0] = 0;
                tile_map_ready_latch = 0;
            }
            break;
        case SAVE_BACKDROP_FADE_IN:
            pAnimCtx->layer_alpha_arr[i] += frame_dt;
            if (pAnimCtx->layer_alpha_arr[i] > 1.0f) {
                pAnimCtx->layer_alpha_arr[i] = 1.0f;
                pAnimCtx->layer_state_arr[i] = 0;
            }
            break;
        case SAVE_BACKDROP_FADE_OUT:
            pAnimCtx->layer_alpha_arr[i] -= frame_dt;
            if (pAnimCtx->layer_alpha_arr[i] < 0.0f) {
                s32 idx = pAnimCtx->backdrop_cursor_s32;
                title_backdrop_load_request_block.req_kind_3 = 3;
                title_backdrop_load_request_block.sub_map_ptr = pAnimCtx->backdrop_layer_arr[idx];
                sprintf(title_backdrop_load_request_block.stream_name, "backdrop/%s", pAnimCtx->backdrop_name_arr[idx]);
                sync_release_pair_post(tile_stream_obj, &title_backdrop_load_request_block);
                pAnimCtx->layer_alpha_arr[i] = 0.0f;
                pAnimCtx->layer_state_arr[i] = 1;
            }
            break;
        }
        slot = (pAnimCtx->backdrop_cursor_s32 + i) % 3;
        val = (f32)(i == 0 ? pAnimCtx->fade_alpha_a_byte : pAnimCtx->fade_alpha_b_byte);
        val *= (f32)pAnimCtx->alpha_scale_byte * F5_INV_FX8_F;
        val *= pAnimCtx->layer_alpha_arr[slot];
        layer = F5_PTR(TitleBackdropLayerRgba, pAnimCtx->backdrop_layer_arr[slot]);
        layer->color_r = 0xFF;
        layer->color_g = 0xFF;
        layer->color_b = 0xFF;
        layer->color_a = (u8)(u32)val;
    }
}
/* --- member 17: title_logo_artwork_create --- */


TitleLogoTexPair *title_logo_artwork_create(void) {
    TitleLogoTexPair *pair;
    TextPageObj *textPage;
    TextPageObj *textPage2;
    LayerRec *layer;

    pair = heap_alloc(0xBCU, 0);
    mem_zero_dcache(pair, 0xBC);
    set_texture_load_pending_from_callback_arg((u32)&g_title_logo_strip_heights);

    textPage = texture_loader_main((s32)"logo", 0x10, 0x50, 0);
    layer = F5_PTR(LayerRec, textPage->layer);
    F5_PTR_STORE(&pair->obj0, void, textPage);
    layer->scale_y = 1.5f;
    layer->scale_x = 1.5f;
    layer->pos_x = -217.5f;
    layer->pos_y = -202.5f;
    layer->shadow_dx = -0x14;
    layer->shadow_dy = 0x14;
    layer->alpha = 0x5A;
    layer->flags |= 0x1003;

    textPage2 = texture_loader_main((s32)"logo_text", 0x40, 0x28, 0);
    {
        f32 py = -135.0f;
        layer = F5_PTR(LayerRec, textPage2->layer);
        F5_PTR_STORE(&pair->obj1, void, textPage2);
        layer->scale_y = 1.0f;
        layer->scale_x = 1.0f;
        layer->pos_x = 40.0f;
        layer->pos_y = py;
    }
    layer->shadow_dx = -0x14;
    layer->shadow_dy = 0x14;
    layer->alpha = 0x5A;
    layer->flags |= 0x1283;
    (*(F5ColorRGBA *)&layer->r) = tween_target_red_b;

    title_artwork_intro_timers_reset(pair);
    return pair;
}

/* --- member 18: title_artwork_intro_anim_step --- */


void title_artwork_intro_anim_step(TitleAnimCtx *pChan4, CanvasState *pElemList, u8 modeFlagByte, f32 alphaFloat, TitleArtworkEffectCfg *pEffectCfg)
{
  CaptionRec *p17;
  CaptionRec *pCurElem;
  pChan4->anim_t += frame_dt * pChan4->anim_rate[0];
  if (1.0f < pChan4->anim_t)
  {
    pChan4->anim_t = 1.0f;
  }
  pChan4->anim_rate[0] += frame_dt * 3.0f;
  pChan4->exit_t += frame_dt * 1.75f;
  if (1.0f < pChan4->exit_t)
  {
    pChan4->exit_t = 1.0f;
  }
  pChan4->pend_or_phase.phase_t += frame_dt * 1.75f;
  if (1.0f < pChan4->pend_or_phase.phase_t)
  {
    pChan4->pend_or_phase.phase_t = 1.0f;
  }
  pChan4->sub_t += frame_dt * 1.75f;
  if (1.0f < pChan4->sub_t)
  {
    pChan4->sub_t = 1.0f;
  }
  if (pChan4->pend_or_phase.phase_t < 1.0f)
  {
    p17 = F5_PTR(CaptionRec, ((CaptionCtx *)chan4_driver_ctx_ptr)->recs);
    if (0.0f <= pChan4->pend_or_phase.phase_t)
    {
      p17->x = pEffectCfg->chan_phase_x_base + ((1.0f - math_ease_in_out_quad((pChan4->pend_or_phase.phase_t * 0.5f) + 0.5f)) * 190.0f);
    }
    else
    {
      p17->x = 500.0f;
    }
  }
  if (pChan4->sub_t < 1.0f)
  {
    p17 = &F5_PTR(CaptionRec, ((CaptionCtx *)chan4_driver_ctx_ptr)->recs)[1];
    if ((0.0f <= pChan4->sub_t) && (pChan4->sub_t < 1.0f))
    {
      p17->x = pEffectCfg->chan_sub_x_base + ((1.0f - math_ease_in_out_quad((pChan4->sub_t * 0.5f) + 0.5f)) * 290.0f);
    }
    else
    {
      p17->x = 500.0f;
    }
  }
  else
  {
    (*(u8 *)&pChan4->slot_ready[0]) = 1;
  }
  p17 = F5_PTR(CaptionRec, ((Holder *)pChan4->chan4_ptrs_view.ptrs[0])->caption_rec);
  p17->count = (u16) ((u32) (pChan4->anim_t * 18.0f));
  p17->a = (u8) ((u32) (alphaFloat * 255.0f));
  if (modeFlagByte != 0)
  {
    if ((p17->count != 0) & (0.0f < alphaFloat))
    {
      CaptionRec *prev;
      prev = F5_PTR(CaptionRec, pElemList->caption_rec_ptr);
      F5_PTR_STORE(&pElemList->caption_rec_ptr, CaptionRec, p17);
      p17->next = (u32)prev;
      c_memcpy(((CaptionRec *)&pChan4->shadow_cap_next), p17, 0x3C);
      pChan4->p_chan4_byte = 0;
      pChan4->cap_g = 0;
      pChan4->cap_b = 0;
      pChan4->cap_a = (((s32) p17->a) * 90) / 255;
      pChan4->p_chan4_flt -= 5.0f;
      pChan4->cap_y += 5.0f;
      pCurElem = F5_PTR(CaptionRec, pElemList->caption_rec_ptr);
      prev = pCurElem;
      F5_PTR_STORE(&pElemList->caption_rec_ptr, CaptionRec, ((CaptionRec *)&pChan4->shadow_cap_next));
      pChan4->shadow_cap_next = prev;
    }
  }
  if ((0.0f < pChan4->anim_t) && (pChan4->anim_t < 1.0f))
  {
    f32 valF = float_fmod_wrap(pChan4->anim_t * 18.0f, 1.0f);
    CaptionRec *s18 = ((CaptionRec *)&pChan4->chan4_ptrs_view.s.p_chan4_sword32);
    CaptionRec *prev;
    s32 i;
    u32 v;
    c_memcpy(s18, p17, 0x3C);
    c_memcpy(((u16 *)&pChan4->tags[5]), F5_PTR(u16, p17->tiles), 0x24);
    p17 = s18;
    p17->tiles = (u32)((u16 *)&pChan4->tags[5]);
    for (i = 0; i < ((s32) p17->count); i++)
    {
      ((u16 *)&pChan4->tags[5])[i] = 0xFFFF;
    }

    s18->count++;
    s18->r = (u8) ((u32) ((math_ease_in_out_quad(valF) * 127.0f) + 128.0f));
    v = (u32) (math_ease_in_out_quad(valF) * 255.0f);
    s18->b = v;
    s18->g = v;
    s18->a = (u8) ((u32) (valF * 255.0f));
    prev = F5_PTR(CaptionRec, pElemList->caption_rec_ptr);
    F5_PTR_STORE(&pElemList->caption_rec_ptr, CaptionRec, s18);
    s18->next = (u32)prev;
  }
  p17 = F5_PTR(CaptionRec, ((Holder *)pChan4->dir_or_holder.holder)->caption_rec);
  p17->a = (u8) ((u32) (alphaFloat * 255.0f));
  if (0.0f < pChan4->exit_t)
  {
    p17->x = ((1.0f - math_ease_in_out_quad((pChan4->exit_t * 0.5f) + 0.5f)) * 300.0f) + 40.0f;
    if ((modeFlagByte != 0) & (0.0f < alphaFloat))
    {
      CaptionRec *prev = F5_PTR(CaptionRec, pElemList->caption_rec_ptr);
      F5_PTR_STORE(&pElemList->caption_rec_ptr, CaptionRec, p17);
      p17->next = (u32)prev;
    }
  }
}
/* --- member 19: title_caption_pools_init --- */

void title_caption_pools_init(void)

{
  render_state_operand_a_select_from_table(0);
  render_state_operand_b_select_from_table(0);
  layer_pool_handle = fade_record_create(0x40);
  mint_handle_table_entries(layer_pool_handle,4,10,0x20);
  mint_handle_table_entries(layer_pool_handle,5,3,0x10);
  caption_bank_set_shadow_style(4,0xfffffff8,8,((s32 *)(&caption_mixer_const_a_w)),0xf5);
  caption_bank_enqueue_layers(5,0x14);
  caption_bank_enqueue_layers(4,0x14);
  caption_metrics_configure(2,0x200,0);
  text_grad_textures_build(150.0f);
  return;
}

/* --- member 20: layer_pool_handle_get --- */

u32 layer_pool_handle_get(void)

{
  return layer_pool_handle;
}

/* --- member 21: title_menu_select_sound_play --- */

static inline void title_menu_select_sound_play(u8 *menuEntry) {
    if (sel_jt8_dispatch(menuEntry) != 0) {
        sndFXStartEx(0x16D, 0x50, 0x40, 0);
        return;
    }
    sndFXStartEx(0x15E, 0x50, 0x40, 0);
}

/* --- member 22: title_menu_confirm_prompt_open --- */
/* imp_v106_cpu: prof=gcc295_fpfix_o2_mgas size=228/228 ex=212/228 dw=4 */
static inline s32 *title_menu_confirm_prompt_open(void *captionRecPtr)
{
  c_memcpy(&caption_record_template_seed_dst_buffer, captionRecPtr, 0x118);
  ((TitleMenuSeedRecord *)captionRecPtr)->name_buf_ptr = (u32)str_table_get(0x3C);
  ((TitleMenuSeedRecord *)captionRecPtr)->title_str_a = (u32)str_table_get(0x3E);
  ((TitleMenuSeedRecord *)captionRecPtr)->title_str_b = (u32)str_table_get(0x3F);
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_action_codes[0] = 0;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_action_codes[1] = 0xB;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_action_codes[2] = 0xC;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_y_offsets[0].x = 0;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_y_offsets[1].x = -0x34;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_y_offsets[2].x = 0x34;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_y_offsets[0].y = 0x25;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_y_offsets[1].y = 0x2F;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_y_offsets[2].y = 0xB;
  ((TitleMenuSeedRecord *)captionRecPtr)->sel_idx = 2;
  ((TitleMenuSeedRecord *)captionRecPtr)->slot_enable_mask = 7;
  ((TitleMenuSeedRecord *)captionRecPtr)->color_r = 1.1f;
  ((TitleMenuSeedRecord *)captionRecPtr)->color_g = 0.9f;
  ((TitleMenuSeedRecord *)captionRecPtr)->color_b = 0.9f;
  title_menu_labels_layout(captionRecPtr, 7, 1);
  ((TitleMenuSeedRecord *)captionRecPtr)->anim_timer_a = 0;
  return &caption_record_template_seed_dst_buffer;
}

/* --- member 23: title_letter_wheel_pose_set --- */
static inline void title_letter_wheel_pose_set(HandleObj *rec_ptr, f32 field_11f8_value, f32 field_11fc_value) {
    ((s32 *)rec_ptr)[0x11ec/4] = 0;
    ((f32 *)rec_ptr)[0x11f8/4] = field_11f8_value;
    ((f32 *)rec_ptr)[0x11fc/4] = field_11fc_value;
    rec_ptr->stored_default_f = (f32) (86.8996964f);
}

/* --- member 26: title_volume_slider_render --- */


static inline void title_volume_slider_render(s32 layerChanArg, f32 alphaScaleFArg, f32 layerField18FArg, u8 layerByteArg) {
    LayerRec *r0 = (LayerRec *)layer_x_rec_pp;
    LayerRec *r1 = &r0[1];
    u32 alpha_byte;
    s32 en0;
    s32 en1;

    r0->scale_x = (f32)layerByteArg / 127.0f;
    alpha_byte = (u32)(alphaScaleFArg * 255.0f);
    r1->a = alpha_byte;
    r0->a = alpha_byte;
    r1->pos_y = layerField18FArg;
    r0->pos_y = layerField18FArg;
    en0 = 0;
    if (alphaScaleFArg != 0.0f && r0->scale_x != 0.0f) {
        en0 = 1;
    }
    layer_record_dispatch(F5_PTR(void, layerChanArg), r0, en0);
    en1 = 1;
    if (alphaScaleFArg == 0.0f) {
        en1 = 0;
    }
    layer_record_dispatch(F5_PTR(void, layerChanArg), r1, en1);
    update_layer_pair_transform_and_dispatch(layerChanArg, layerChanArg, &((LayerRec *)layer_x_rec_pp)[2], 0.0f);
}

/* --- member 27: title_save_slots_ctx_reset --- */


static inline void title_save_slots_ctx_reset(TitleAnimCtx *fadeCtxPtr) {
    s32 i;
    f32 zero;
    s32 base_pad;
    s32 *p_c4;
    u8 *p_d0;
    FadeSubSlot *p_94;

    zero = 0.0f;
    fadeCtxPtr->exit_code = 2;
    fadeCtxPtr->state_code = 0;
    fadeCtxPtr->sel_slot = 0;
    fadeCtxPtr->name_len = 0;
    fadeCtxPtr->alpha_slot4 = 0xFF;
    fadeCtxPtr->fade_ctx_ptr_byte = 0xFF;
    fadeCtxPtr->alpha_sub = 0xFF;
    fadeCtxPtr->fade_alpha = 0;
    fadeCtxPtr->anim_t = zero;
    fadeCtxPtr->angle = zero;
    fadeCtxPtr->fade_t = zero;
    base_pad = save_active_slot_idx_get();
    p_c4 = fadeCtxPtr->pad_addr;
    p_d0 = fadeCtxPtr->pad_idx;
    p_94 = ((FadeSubSlot *)fadeCtxPtr->fade_slots);
    for (i = 0; i < 3; i++) {
        p_c4[-0x12] = 0;
        ((f32 *)p_c4)[-0xF] = 1.0f;
        p_94->flag = 0;
        p_94++;
        *p_d0 = (base_pad + i) % 3;
        *p_c4 = save_slot_ptr_if_occupied(*p_d0++);
        p_c4++;
    }
}
/* --- member 28: title_save_slot_backdrop_set --- */

static inline void title_save_slot_backdrop_set(void *nameTableEntryPtr, const char *src) {
    name_table_entry_walk((u8 *)nameTableEntryPtr + ((((TitleAnimCtx *)nameTableEntryPtr)->sel_slot * 0x10) + 0x94), src);
    tile_map_ready_latch = 0;
}

/* --- member 29: title_save_slot_backdrop_is_idle --- */

static inline s32 title_save_slot_backdrop_is_idle(int rec_ptr)
{
  char *indexed_char_ptr;
  indexed_char_ptr = F5_PTR(char, (rec_ptr + ((*F5_PTR(int, rec_ptr + 0x58)) * 0x10)) + 0x94);
  return (*indexed_char_ptr) == ((unsigned int) '\0');
}

/* --- member 31: tile_worker_teardown --- */

static inline void tile_worker_teardown(void)
{
  engine_task_destroy(tile_worker_obj);
  heap_free(tile_stream_obj);
}

/* --- member 32: title_stream_key_rebind --- */

static inline s32 title_stream_key_rebind(s32 streamKey34ValueArg, s32 streamNamePtrArg) {
    void *tblSlotBasePtr;
    s32 streamKey;

    if (string_compare_strlen_bound(streamNamePtrArg, &title_stream_key_rebind_ptr_value) != 0) {
        streamKey = title_stream_key_seed_w;
        tblSlotBasePtr = (void *)((u8 *)&title_stream_key_rebind_ptr_value - 0x10);
        ((TitleStreamLoadReq *)tblSlotBasePtr)->req_kind_3 = 2;
        ((TitleStreamLoadReq *)tblSlotBasePtr)->tile_map_ptr = streamKey34ValueArg;
        ((TitleStreamLoadReq *)tblSlotBasePtr)->stream_key = streamKey;
        name_table_entry_walk(&title_stream_key_rebind_ptr_value, streamNamePtrArg);
        sync_release_pair_post(tile_stream_obj, tblSlotBasePtr);
        title_stream_key_seed_w += 1 + (rand_next() & 0x3F);
    } else {
        streamKey = ((TitleStreamLoadReq *)((u8 *)&title_stream_key_rebind_ptr_value - 0x10))->stream_key;
    }
    return streamKey;
}
/* --- member 33: title_asset_matches --- */

static inline s32 title_asset_matches(int asset_match_candidate)

{
  return w6_title_asset_global_a == asset_match_candidate;
}

/* --- member 35: timer_accum_predicate --- */


static inline s32 timer_accum_predicate(TimerAccum *t, f32 dt) {
    f32 rate;
    f32 accum;
    s32 ret;

    ret = 0;
    if (t->done != 0) {
        return 0;
    }
    rate = t->rate;
    accum = t->accum + (dt * rate);
    t->accum = accum;
    t->rate = rate + (dt * 3.15f);
    if (accum >= 1.0f) {
        t->accum = 0.0f;
        t->rate = 0.0f;
        t->done = 1;
        ret = 1;
    }
    return ret;
}

/* --- member 36: dl_container_pending_pump_flush --- */

static inline void dl_container_pending_pump_flush(void) {
    if (F5_PTR(StagePairCtx, dl_container_mirror_ptr)->mode_code_u8 != 0) {
        tier0_slot_pump(F5_PTR(StagePairCtx, dl_container_mirror_ptr)->sweep_arg_0, F5_PTR(StagePairCtx, dl_container_mirror_ptr)->stream_key_src_4);
        F5_PTR(StagePairCtx, dl_container_mirror_ptr)->mode_code_u8 = 0U;
        F5_PTR(StagePairCtx, dl_container_mirror_ptr)->stream_base_pending = 1;
    }
}
/* --- member 37: dl_container_present_kick_copy --- */

static inline void dl_container_present_kick_copy(void)

{
  present_kick_record_copy(*(s32 *)dl_container_mirror_ptr);
  return;
}

/* --- member 38: title_artwork_intro_timers_reset --- */
static inline void title_artwork_intro_timers_reset(TitleAnimCtx *objConfigPtr) {
    objConfigPtr->anim_t = 0.0f;
    objConfigPtr->anim_rate[0] = (f32) (2.0f);
    objConfigPtr->exit_t = (f32) (-0.75f);
    objConfigPtr->pend_or_phase.phase_t = (f32) (-1.25f);
    objConfigPtr->sub_t = (f32) (-1.75f);
}
