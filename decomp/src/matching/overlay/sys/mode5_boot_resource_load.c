/* MATCHING TIER-1 GROUP TU (5 fns): poll_mode_progress + actor_state_gate_pred + arm_poll_timer + mode5_render_pump + scene_frame_step_seal_pred
   union 0x41000000..0x410006a4 (1700 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_rs3d_types.h"
#include "sith_types.h"
#ifdef PC_PORT
#include "pc_worldsnap.h"
#endif

/* --- member 0 (head): poll_mode_progress --- */


extern u8 mode_progress_state_byte;
extern EngineGameState g_engine_game_state;
extern u32 world_ptr;
extern f32 frame_dt;
extern u8 sithCamera_bCutsceneCamActive;
extern f32 poll_countdown_f;
extern f32 g_mode_progress_poll_timer;
extern f32 scene_entry_timer_f;
extern u32 scene_mode_progress_latch;
extern F5_PTR_CELL(F5_PTR_CELL(u32)) cur_actor_ptr;
extern u32 g_sithRender_pTexCtx;

extern void scene_boot_march(void *, u8, u8);
extern f32 get_frame_delta_time(void);
extern void pad_records_pump(void);
extern void pad_edge_filter_per_channel(void);
extern void arm_poll_timer(f32 pollIntervalFloat);
extern u32 input_pressed_buttons(u32);
extern s32 actor_state_gate_pred();
extern void inv_menu_open(Rs3dLoSceneStepCtx *, void *, s32);
extern void inv_menu_close(Rs3dLoSceneStepCtx *, void *);
extern void mode5_render_pump();
extern s32 scene_frame_step_seal_pred();
extern void world_ctx_teardown_all(void);

extern s32 coldtbl_record_bytes_total(void);
extern s32 mode_cell_ptr;
extern u8 g_sith_mempakExpansionEnabled;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u8 sithCamera_bCutsceneDisabled;
extern f32 progress_gate_f;
extern void sithSoundMixer_Pause(f32);
extern f32 screen_fade_rate_f;
extern void no_controller_overlay_prepend(s32 arg0, f32 arg1);
extern void ring_cursor_zeroer();
extern void dl_frame_seal();
extern void frame_post_seal_gc(u8);
extern void dl_segment_begin();
extern void dc0_retry_wait();
extern void frame_counter_reset();
extern void dl_clear_pass_enable_set(s32);
extern void dl_ushort_table_ptr_set();
extern void canvas_scale_word_store();
extern void object_layer_clone_scaled();
extern void lighting_pool_cursor_reset();
extern void anim_frame_pump();
extern void hud_frame_update();
extern void scene_mutex_lock();
extern void scene_mutex_unlock();
extern void sithMain_TickFrame();
extern void sithRender_RenderScene();
extern u16 canvas_height_px;
extern s32 g_sithRender_pActiveCameraCtx;
extern u8 g_no_controller_flag;
extern f32 rectsup_gate_f;
extern s32 inv_menu_process();
extern s32 sithSoundMixer_UpdateSectorAmbient();

s32 poll_mode_progress(void) {
    u8 boot_ctx_buf[0xC0];
    Rs3dLoSceneStepCtx *scene_ctx;
    s32 step_sealed;

    scene_boot_march(boot_ctx_buf, mode_progress_state_byte, 0);
    g_engine_game_state.mode_advance_flag = 0;
    scene_ctx = F5_PTR(Rs3dLoSceneStepCtx, ((WorldCtx *)world_ptr)->tex_rec_sub);
    step_sealed = 0;
#ifdef PC_PORT
    pc_worldsnap_set_in_gameplay(1);
#endif

    while (1) {
#ifdef PC_PORT
        if (pc_worldsnap_poll_frame(scene_ctx, boot_ctx_buf)) {
            goto done;
        }
#endif
        frame_dt = get_frame_delta_time();
        pad_records_pump();
        pad_edge_filter_per_channel();
        if (sithCamera_bCutsceneCamActive != 0) {
            poll_countdown_f -= frame_dt;
            if (poll_countdown_f < 0.0f) {
                break;
            }
        }
        if (g_mode_progress_poll_timer > 0.0f) {
            g_mode_progress_poll_timer -= frame_dt;
            if (g_mode_progress_poll_timer <= 0.0f) {
                arm_poll_timer(0.6f);
                g_mode_progress_poll_timer = 0.0f;
            }
        }
        if (scene_entry_timer_f > 0.0f) {
            scene_entry_timer_f -= frame_dt;
            if (scene_entry_timer_f <= 0.0f) {
                scene_mode_progress_latch = 1;
                scene_entry_timer_f = -1.0f;
            }
        }
        switch (scene_mode_progress_latch) {
            case SCENE_PAUSE_STATE_GAMEPLAY:
                if ((input_pressed_buttons(0) & 0x1000) && actor_state_gate_pred() != 0) {
                    scene_ctx->menu_lock_flag = 0;
                    scene_mode_progress_latch = 1;
                }
                break;
            case SCENE_PAUSE_STATE_ENTERING_MENU:
                if (F5_PTR(Rs3dLoSceneFadeState, ((WorldCtx *)world_ptr)->sprite_tex)->endur_scale == 0.0f && ((Rs3dLoSceneFadeState *)((WorldCtx *)world_ptr)->sprite_tex)->health_scale == 0.0f) {
                    if ((*F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(u32)), u32)) & 0x202) {
                        inv_menu_open(scene_ctx, boot_ctx_buf, 1);
                    } else {
                        inv_menu_open(scene_ctx, boot_ctx_buf, 0);
                    }
                    scene_mode_progress_latch = 2;
                }
                break;
            case SCENE_PAUSE_STATE_IN_MENU:
                if (step_sealed != 0) {
                    if (scene_ctx->quit_flag || scene_ctx->exit_flag) {
                        goto done;
                    }
                    inv_menu_close(scene_ctx, boot_ctx_buf);
                    scene_mode_progress_latch = 0;
                }
                break;
        }

        switch (scene_mode_progress_latch) {
            case SCENE_PAUSE_STATE_GAMEPLAY:
            case SCENE_PAUSE_STATE_ENTERING_MENU:
                mode5_render_pump(boot_ctx_buf, (void *)g_sithRender_pTexCtx);
                break;
            case SCENE_PAUSE_STATE_IN_MENU:
                step_sealed = scene_frame_step_seal_pred(boot_ctx_buf, scene_ctx);
                break;
        }
    }
done:
#ifdef PC_PORT
    pc_worldsnap_set_in_gameplay(0);
#endif
    world_ctx_teardown_all();
    if (g_engine_game_state.mode_advance_flag != 0) {
        return 3;
    }
    if (scene_ctx->quit_flag != 0) {
        return 1;
    }
    return 2;
}
/* --- member 1: actor_state_gate_pred --- */
/* match_v102: prof=gcc295_fpfix_o2_mgas_cop1_gas0 */


s32 actor_state_gate_pred(void) {
    Rs3dLoActorGateWorld *sub;
    SithThing *actor;
    u8 type;

    sub = F5_PTR(Rs3dLoActorGateWorld, ((WorldCtx *)world_ptr)->sprite_tex);
    if (sub->id_s32 != 0) {
        return 0;
    }
    if (sub->pickup_inst != 0) {
        return 0;
    }
    if (coldtbl_record_bytes_total() < 0x6000U) {
        return 0;
    }
    if (sithCamera_bCutsceneDisabled != 0) {
        return 0;
    }
    if (F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale < 1.0f) {
        return 0;
    }
    if (progress_gate_f == 0.0f) {
        actor = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(u32)), u32);
        if (actor == NULL) {
            return 0;
        }
        if ((actor->flagsU.flags_s & 0x202) != 0) {
            return 0;
        }
        if ((mode_cell_ptr == 0xC) && (g_sith_mempakExpansionEnabled == 0)) {
            return 0;
        }
        type = actor->moveStatusU.moveStatus;
        if (type < 3 || type == 6 || type == 9 || type == 0xC ||
            type == 0x1E || type == 0x1F || type == 0x20 || type == 3 ||
            type == 0xF || type == 0x3E) {
            return 1;
        }
    }
    return 0;
}
/* --- member 2: arm_poll_timer --- */
/* @rodata_f32 0x3f666666=kRodata_arm_poll_timer_0p9_f32 0xbf800000=kRodata_arm_poll_timer_neg_one_f32 0x3e800000=kRodata_arm_poll_timer_quarter_f32 */


void arm_poll_timer(f32 pollIntervalFloat) {
    f32 rate;
    sithSoundMixer_Pause(pollIntervalFloat * 0.9f);
    rate = -1.0f / pollIntervalFloat;
    poll_countdown_f = pollIntervalFloat + 0.25f;
    sithCamera_bCutsceneCamActive = 1;
    screen_fade_rate_f = rate;
}

/* --- member 3: mode5_render_pump --- */

void mode5_render_pump(s32 bootCtxWord, s32 moverCtxWord) {
    lighting_pool_cursor_reset(((WorldCtx *)world_ptr)->glow_sub);
    dc0_retry_wait();
    sithMain_TickFrame();
    ring_cursor_zeroer();
    sithRender_RenderScene(bootCtxWord);
    scene_mutex_lock();
    dl_segment_begin(bootCtxWord);
    frame_counter_reset();
    if (rectsup_gate_f > 0.0f) {
        canvas_scale_word_store((s32) ((u16) canvas_height_px << 0x10) >> 0x11);
    } else {
        dl_clear_pass_enable_set(0);
        dl_ushort_table_ptr_set(0);
        hud_frame_update(bootCtxWord);
        if (g_no_controller_flag != 0) {
            no_controller_overlay_prepend(g_sithRender_pActiveCameraCtx, ((WpCtx *)wp_ctx_ptr)->tint_scale);
        }
        dl_segment_begin(bootCtxWord);
        frame_counter_reset();
        if (moverCtxWord != 0) {
            dl_clear_pass_enable_set(0);
            dl_ushort_table_ptr_set(0);
            object_layer_clone_scaled(bootCtxWord, moverCtxWord);
            dl_segment_begin(bootCtxWord);
        }
    }
    dl_frame_seal();
    scene_mutex_unlock();
#ifdef PC_PORT
    /* [60fps] Gameplay runs at 60 FPS (1 VI field) when 60 FPS physics is enabled,
     * falling back to retail 30 FPS (2 VI fields) when physics_fps == 30. */
    frame_post_seal_gc(pc_physics_fps_mode() >= 60 ? 1U : 2U);
#else
    frame_post_seal_gc(2U);
#endif
    anim_frame_pump(((WorldCtx *)world_ptr)->atlas_ctx);
}

/* --- member 4: scene_frame_step_seal_pred --- */

s32 scene_frame_step_seal_pred(void *sceneFrameCtxPtr, s32 sceneStepArg1) {
    s32 cameraStepPredResult;

    dc0_retry_wait();
    scene_mutex_lock();
    ring_cursor_zeroer();
    ((Rs3dLoCamSceneStepCtx *)sceneFrameCtxPtr)->scene_state_b = 0;
    ((Rs3dLoCamSceneStepCtx *)sceneFrameCtxPtr)->scene_state_a = 0;
    (*(s32 *)(sceneFrameCtxPtr)) = 0;
    sithSoundMixer_UpdateSectorAmbient();
    cameraStepPredResult = ~inv_menu_process(sceneFrameCtxPtr, sceneStepArg1) != 0;
    dl_segment_begin(sceneFrameCtxPtr);
    frame_counter_reset();
    dl_clear_pass_enable_set(0);
    dl_ushort_table_ptr_set(0);
    hud_frame_update(sceneFrameCtxPtr);
    dl_segment_begin(sceneFrameCtxPtr);
    dl_frame_seal();
    scene_mutex_unlock();
    frame_post_seal_gc(1);
    return cameraStepPredResult;
}
