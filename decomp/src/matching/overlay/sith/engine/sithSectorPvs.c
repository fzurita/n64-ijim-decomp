/* MATCHING TIER-1 GROUP TU (3 fns): sithMain_TickFrame + sithRender_UpdateLoadingGate + sithRender_RenderScene
   union 0x410535c0..0x410538f4 (820 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithMain_TickFrame --- */

extern void instance_age_sweep_release(s32, s32 *);
extern void atlas_free_timer_tick(s32);
extern void sithAI_Process(void);
extern void sithAnimate_Update(void);
extern void sithCog_ProcessCogs(void);
extern void actor_input_poll_tick(void);
extern void sithRender_UpdateLoadingGate();
extern void sithFX_UpdateAnimMoveSequencer(s32);
extern void sithThing_Update(void);
extern void sithTime_Advance(void);
extern void sithThing_EvictMeshSwapPool(s32);
extern void sithSoundMixer_UpdateSectorAmbient(void);
extern void dispatch_expired_timer_callbacks(void);


extern u32 world_ptr;
extern u8 g_sithCamera_bUseRigCamera;
extern s32 motion_cull_ctx_pp;
extern s32 sithCamera_pCutsceneCameraState;
extern u8 sithPuppet_animMatrixFrameSeq;
extern s32 player_ctrl_ptr;
extern s32 sithTime_curFrame;
extern f32 rectsup_gate_f;

extern void sector_tiles_load_new(s32);
extern s32 sector_pending_bits_test();
extern s32 is_latch_cog_record_executed_byte_nonzero(void);
extern f32 frame_dt;
extern s8 sithCog_cutsceneSkipCountdown;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u8 sithCamera_bLetterboxActive;
extern f32 progress_gate_f;
extern F5Vec3f cull_pos_w0_f;
extern void *select_sector_resolution();
extern s32 sithCamera_Update();
extern void sithCamera_RenderScene();
extern void sithCamera_UpdateCameraSector();
extern s32 g_sithRender_pActiveCameraCtx;
extern s32 scene_boot_elapsed_seconds;

void sithMain_TickFrame(void) {
    s32 tmp;
    s32 *p;
    s32 val;

    sithTime_curFrame++;
    if (++sithPuppet_animMatrixFrameSeq == 0) {
        sithPuppet_animMatrixFrameSeq++;
    }
    sithRender_UpdateLoadingGate();
    p = &motion_cull_ctx_pp;
    val = (g_sithCamera_bUseRigCamera == 0) ? (player_ctrl_ptr + 0x64) : sithCamera_pCutsceneCameraState;
    tmp = ((s32)((WorldCtx *)world_ptr)->mesh_mgr);
    *p = val;
    instance_age_sweep_release(tmp, p);
    sithThing_EvictMeshSwapPool(((s32)((WorldCtx *)world_ptr)->ovl77_mgr));
    atlas_free_timer_tick(((s32)((WorldCtx *)world_ptr)->atlas_ctx));
    if (!(rectsup_gate_f > 0.0f)) {
        sithTime_Advance();
        dispatch_expired_timer_callbacks();
        sithSoundMixer_UpdateSectorAmbient();
        sithAI_Process();
        sithAnimate_Update();
        actor_input_poll_tick();
        sithThing_Update();
        sithCog_ProcessCogs();
        tmp = ((s32)((WorldCtx *)world_ptr)->slot_links);
        if (tmp != 0) {
            sithFX_UpdateAnimMoveSequencer(tmp);
        }
    }
}
/* --- member 1: sithRender_UpdateLoadingGate --- */


void sithRender_UpdateLoadingGate(void) {
    if (sithCog_cutsceneSkipCountdown == -1) {
        return;
    }
    if (sithCog_cutsceneSkipCountdown == 0) {
        WorldMeshMgr *sub = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
        if (sub->count != 0) {
            return;
        }
        if (sub->busy != 0) {
            return;
        }
        if (is_latch_cog_record_executed_byte_nonzero() != 0) {
            return;
        }
        if (sector_pending_bits_test() != 0) {
            return;
        }
        F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale += frame_dt;
        if (F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale >= 1.0f) {
            F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale = 1.0f;
            sithCog_cutsceneSkipCountdown = -1;
            cull_pos_w0_f = *(F5_PTR_LOAD((&motion_cull_ctx_pp), F5Vec3f));
        }
    } else {
        if (--sithCog_cutsceneSkipCountdown == 0) {
            sector_tiles_load_new(((s32)F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx));
            progress_gate_f = (sithCamera_bLetterboxActive != 0) ? 1.0f : 0.0f;
        }
    }
}
/* --- member 2: sithRender_RenderScene --- */
/* @rodata_f32 0x3f000000=kRodata_sector_pvs_produce_half_f32 */
void sithRender_RenderScene(SithAIControlBlock *pvsCtxPtr) {
    g_sithRender_pActiveCameraCtx = pvsCtxPtr;
    pvsCtxPtr->pOwner = 0;
    pvsCtxPtr->submodeU.submode_s = 0;
    pvsCtxPtr->modeU.mode_s = 0;
    if (rectsup_gate_f > 0.0f) {
        rectsup_gate_f += frame_dt;
        if ((sector_pending_bits_test() != 0) || (F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr)->count != 0)) {
            if (rectsup_gate_f < 0.5f) {
                select_sector_resolution(wp_ctx_ptr, g_sithRender_pActiveCameraCtx, motion_cull_ctx_pp);
                return;
            }
        }
        rectsup_gate_f = 0.0f;
        scene_boot_elapsed_seconds = 0.0f;
    }
    sithCamera_Update(player_ctrl_ptr);
    sithCamera_UpdateCameraSector(player_ctrl_ptr);
    sithCamera_RenderScene(pvsCtxPtr);
}
