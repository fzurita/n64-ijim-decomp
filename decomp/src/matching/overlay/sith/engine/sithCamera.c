/* MATCHING TIER-1 GROUP TU (31 fns): sithCamera_Startup + sithCamera_Update + sithCollision_FindSectorInRadius + sithCamera_RenderScene + sithCamera_ResetAllCameras + sithCamera_SetCurrentCamera + sithCamera_RestoreExtCamera + sithCamera_SetLookTarget + sithCamera_SetExtCameraLookOffset + sithCamera_InitExternalCameraSlot + sithCamera_EnterFirstPerson + sithCamera_ApplyLookPosAndFOV + sithCamera_SelectFollowOffset + sithCamera_UpdateFollowMode + sithCamera_UpdateFollowPath + sithCamera_TestCandidateOffset + sithCamera_UpdateFollowAnchorMetrics + sithCamera_FindClearPathPoint + sithCamera_NewEntry + sithCamera_SetCameraFocus + sithCamera_UpdateCameraSector + sithCamera_SetLookTargetAndResetLerp + sithCamera_SetPOVShake + sithCamera_SetExtCameraOffset + sithCamera_SetCameraPosition + sithCamera_EnsureCameraInitialized + sithCamera_SetPitchDeg + sithCamera_GetTargetYawDeg + sithCamera_BuildForwardVector + sithCamera_CheckLineOfSight + sithCamera_RestoreDefaultCamera
   union 0x41043c80..0x41048c9c (20508 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_ai_types.h"
#include "f5_fpu_intrinsics.h"
#include "sith_types.h"
#include "f5_ovl_types.h"
#include "types.h"

/* --- member 0 (head): sithCamera_Startup --- */


extern void matrix_identity_init(void *);
extern void mem_zero_dcache(void *, s32);
extern void sithCamera_NewEntry(void *pCamera, s32 cameraUnknown1Arg, s32 cameraTypeArg, f32 initField8Arg, f32 fovFloat, s32 pCanvasArg, s32 primaryFocusThingArg, s32 secondaryFocusThingArg);
extern s32 sithCamera_bExtCameraLookMode;
extern u8 sithCamera_bUpdateCameraOffset;
extern F5Vec3f sithCamera_vecExtCameraDefaultOffset;
extern F5Vec3f sithCamera_vecOffsetCamType40;
extern s32 sithCamera_pFollowAnchorSector;
extern F5Vec3f sithCamera_vecFollowAnchor;
extern u8 sithCamera_bTargetLockActive;
extern u8 sithCamera_bResetLerp;
extern u8 sithCamera_bUnderwater;
extern u8 sithCamera_bTargetLockMode;
extern F5Vec3f sithCamera_vecTargetForward;
extern f32 sithCamera_targetFollowDist;
extern s32 sithCamera_followOffsetMode;
extern f32 sithCamera_targetYawDeg;
extern f32 sithCamera_targetPitchDeg;
extern F5Vec3f camera_cinematic_current_point_vec3;
extern F5Vec3f sithCamera_vecSmoothFocusPos;
extern s32 sithCamera_raycastClipResult;
extern f32 region_dist_f;
extern f32 sithCamera_recenterDelayTimer;
extern u8 sithCamera_bRecenterPending;
extern s32 region_rec_ptr_w;
extern F5Vec3f camera_home_point_vec3;
extern F5Vec3f camera_cinematic_path_points_first[16];
extern F5Vec3f camera_cinematic_target_point_vec3;
extern s32 camera_cinematic_cmd_handle_array[];
extern s32 camera_cinematic_current_cmd_code;
extern f32 camera_look_lerp_rate;
extern f32 lerp_factor_f;
extern s32 submit_record_append_table[];
extern s32 sithCamera_numPathPoints;
extern s32 region_rec_index_w;
extern s32 ctrl_state_word_dst_buffer;
extern f32 sithCamera_secLookOffsetTranslateDelta;
extern F5Vec3f sithCamera_vecExtCameraPrevLookOffset;
extern s32 player_ctrl_ptr;
extern F5Vec3f sithCamera_camSpot;
extern F5Vec3f sithCamera_camLookSpot;
extern u8 sith_camera_startup_flag;
extern SithCameraCtrlSlot camera_control_slot_table[];
extern SithLogoOrientBasis sithCamera_camInfo;

extern f32 math_scalar_util(f32);
extern f32 math_scalar_util_1(f32, f32);
extern f32 vec3_length();
extern f32 vec3_normalize();
extern void c_memcpy();
extern void math_scalar_util_3();
extern void math_scalar_util_4(void *a, rdVector3 *b, rdVector3 *c);
extern int input_held_buttons();
extern f32 sine_curve_range_norm_f64(f32 t, f32 a, f32 b);
extern void track_idx_stream_acquire_gate(s32 a, f32 b);
extern void rot_matrix_to_euler_extract(rdMatrix34 *m, rdVector3 *out);
extern void matrix_build_from_origin_target(rdMatrix34 *dst, rdVector3 *origin, rdVector3 *target, s32 zero);
extern f32 rs3d_forward_then_store_trio(rdMatrix34 *m, rdVector3 *euler, rdVector3 *pos);
extern void rs3d_forward_then_zero_trio();
extern void matrix34_orthonormalize(rdMatrix34 *m);
extern F5_RET_ABI(void *, s32) sithCollision_FindSectorInRadius(s32 startSectorWord, F5Vec3f *pStartPos, F5Vec3f *pEndPos, f32 unusedRadiusArg, s32 collisionFlagsWord);
extern void sithCamera_SetLookTarget(f32 *lookVecFloats, u32 modeValueWord);
extern void sithCamera_ApplyLookPosAndFOV();
extern void sithCamera_SelectFollowOffset();
extern void sithCamera_UpdateFollowMode();
extern void sithCamera_UpdateFollowPath();
extern void sithCamera_SetPitchDeg(SithPlayerControlBlock *cam, f32 field_value);
extern f32 sithCamera_GetTargetYawDeg();
extern s32 sithCollision_CheckPathClear(s32, void *, void *, f32, s32);
extern void *sithCollision_FindSectorAtThing(void *hdl, rdVector3 *from, rdVector3 *to, f32 radius);
extern F5Vec3f sithCamera_vecExtCameraLookOffset;
extern F5Vec3f sithCamera_vecExtCameraDefaultLookOffset;
extern f32 frame_dt;
extern u8 sithCollision_bFoundHit;
extern f32 sithCamera_playerSpeedRatio;
extern f32 sithCamera_focusFadeAlpha;
extern f32 g_sithCamera_focusZoomScale;
extern F5Vec3f sithCamera_vecExtCameraOffset;
extern f32 sithCamera_presetLookPitchSin;
extern f32 sithCamera_crawlStartDist;
extern s32 sithTime_curFrame;
extern F5_PTR_CELL(F5_PTR_CELL(SithAiPlayerCtrlActor)) cur_actor_ptr;
extern f32 sithPlayerControls_stickTiltMag;
extern F5Ptr32 sithPlayerControls_pStickyTargetThing;
extern u32 target_sticky_lock_pp;
extern f32 sithCollision_SearchForCollisions(s32, s32, void *, void *, f32, f32, s32);
extern void *sithCollision_PopStack(void);
extern F5_PTR_CELL(s8) wp_ctx_ptr;
extern s32 rs3d_draw_slot_idx;
extern void mtx_inverse_3x3_rebuild(void *, void *);
extern f32 coldtbl_ratio_scale_f32(f32);
extern void sine_osc_anim_step(void *, void *);
extern void rig_pose_update_chain(void *, void *);
extern void matrix_axis_permute_scale(void *, void *, void *);
extern void sithRender_Draw(void *);
extern u8 g_sithCamera_bUseRigCamera;
extern u8 sithCamera_bCutsceneCamActive;
extern F5Ptr32 sithCamera_pCutsceneCameraState;
extern u32 g_sithRender_pTexCtx;
extern void sithCamera_SetCurrentCamera();
extern void sithCamera_SetCameraFocus();
typedef union SithPlayerCtrlRecord {
    SithPlayerControlBlock b;
    u32 raw[sizeof(SithPlayerControlBlock) / 4];
} SithPlayerCtrlRecord;
extern SithPlayerCtrlRecord player_camera_records_base;
extern void sithCamera_RestoreDefaultCamera();
extern u8 ctrl_state_active_latch_b;
extern F5Vec3f camera_default_look_target_vec3;
extern SithCameraCtrlSlot * sithCamera_InitExternalCameraSlot();
extern F5Vec3f def_plane_org_x;
extern void sithCamera_UpdateFollowAnchorMetrics();
extern F5Vec3f camera_look_pos_mode_vec3[];
extern F5Vec3f sithCamera_vecCamOffsetTargetLockFar;
extern F5Vec3f sithCamera_vecCameraOffsetWeaponDrawn;
extern F5Vec3f sithCamera_vecCamOffsetUnderwater;
extern F5Vec3f sithCamera_vecCameraOffsetJeep;
extern F5Vec3f camera_follow_offset_select_vec3;
extern F5Vec3f camera_follow_offset_select_vec3_first;
extern F5Vec3f sithCamera_vecCameraOffsetClimbDown;
extern F5Vec3f camera_follow_offset_select_vec3_second;
extern F5Vec3f sithCamera_vecCamOffsetCrawl;
extern F5Vec3f camera_follow_offset_select_vec3_third;
extern F5Vec3f camera_follow_offset_select_vec3_fourth;
extern F5Vec3f camera_follow_offset_select_vec3_fifth;
extern s32 g_sithPlayerControls_climbProbeState;
extern s32 sithCamera_TestCandidateOffset(f32 pitchDegArg, f32 yawDegArg, f32 stepDistFArg, F5Vec3f *outTargetPosPtr);
extern s32 sithCamera_FindClearPathPoint();
extern s32 sithCamera_CheckLineOfSight();
extern f32 g_sithCollision_lastProbeDist;
extern f32 sithCamera_pathMoveSpeed;
extern F5Vec3f camera_cinematic_path_points[];
extern void sithCamera_BuildForwardVector(void *outVecPtr, f32 pitchDeg, f32 yawDeg);
extern u8 sithCollision_bRaycastHit;
extern void cam_rec_triple_zero12(void *);
extern s32 is_rec_one_of_two_strided_bases();
extern s32 sithCollision_IsPointInSector(s32 arg0, void *arg1);
extern s32 sithIntersect_IsSphereInSector(void *arg0, u16 arg1);
extern int sithSector_GetSectorIndex(int addr);
extern u32 world_ptr;
extern F5Vec3f sithPlayerControls_vecCameraFwdXY;
extern f32 __cosf(f32 arg0);
extern f32 math_sin(f32 arg0);

void sithCamera_Startup(void)
{
  s32 i;
  player_ctrl_ptr = 0;
  mem_zero_dcache(&sithCamera_camInfo, 0x2C);
  mem_zero_dcache(camera_control_slot_table, 0x2AA0);
  sithCamera_bExtCameraLookMode = 0;
  sithCamera_bUpdateCameraOffset = 0;
  sith_camera_startup_flag = 0;
  sithCamera_bTargetLockActive = 0;
  sithCamera_bUnderwater = 0;
  sithCamera_bTargetLockMode = 0;
  sithCamera_followOffsetMode = 0;
  sithCamera_pFollowAnchorSector = 0;
  sithCamera_raycastClipResult = 0;
  sithCamera_bResetLerp = 0;
  {
    f32 z = 0.0f;
    sithCamera_camSpot.z = z;
    sithCamera_camSpot.y = z;
    sithCamera_camSpot.x = z;
    sithCamera_camLookSpot.z = z;
    sithCamera_camLookSpot.y = z;
    sithCamera_camLookSpot.x = z;
    sithCamera_vecTargetForward.z = z;
    sithCamera_vecTargetForward.y = z;
    sithCamera_vecTargetForward.x = z;
    sithCamera_targetFollowDist = z;
    sithCamera_targetYawDeg = z;
    sithCamera_targetPitchDeg = z;
    sithCamera_vecFollowAnchor.z = z;
    sithCamera_vecFollowAnchor.y = z;
    sithCamera_vecFollowAnchor.x = z;
    camera_cinematic_current_point_vec3.z = z;
    camera_cinematic_current_point_vec3.y = z;
    camera_cinematic_current_point_vec3.x = z;
    sithCamera_vecSmoothFocusPos.z = z;
    sithCamera_vecSmoothFocusPos.y = z;
    sithCamera_vecSmoothFocusPos.x = z;
    region_dist_f = z;
    sithCamera_recenterDelayTimer = z;
    sithCamera_bRecenterPending = 0;
    camera_home_point_vec3.z = z;
    camera_home_point_vec3.y = z;
    camera_home_point_vec3.x = z;
  }
  for (i = 0; i < 16; i++)
  {
    f32 z2 = 0.0f;
    camera_cinematic_path_points_first[i].z = z2;
    camera_cinematic_path_points_first[i].y = z2;
    camera_cinematic_path_points_first[i].x = z2;
    camera_cinematic_cmd_handle_array[i] = 0;
    submit_record_append_table[i] = 0;
  }
  {
    f32 z3 = 0.0f;
    camera_cinematic_current_cmd_code = 0;
    sithCamera_numPathPoints = 0;
    region_rec_index_w = 0;
    camera_cinematic_target_point_vec3.z = z3;
    camera_cinematic_target_point_vec3.y = z3;
    camera_cinematic_target_point_vec3.x = z3;
    camera_look_lerp_rate = z3;
    lerp_factor_f = z3;
    matrix_identity_init(&ctrl_state_word_dst_buffer);
    sithCamera_secLookOffsetTranslateDelta = z3;
    sithCamera_vecExtCameraPrevLookOffset.z = z3;
    sithCamera_vecExtCameraPrevLookOffset.y = z3;
    sithCamera_vecExtCameraPrevLookOffset.x = z3;
    sithCamera_NewEntry(&camera_control_slot_table[0], 0, 1, 90.0f, 1.0f, 0, 0, 0);
    z3 = 0;
    sithCamera_NewEntry(&camera_control_slot_table[1], z3, 4, 90.0f, 1.0f, z3, z3, z3);
    camera_control_slot_table[1].p_camera_f5_vec3f.x = sithCamera_vecExtCameraDefaultOffset.x;
    camera_control_slot_table[1].p_camera_f5_vec3f.y = sithCamera_vecExtCameraDefaultOffset.y;
    camera_control_slot_table[1].p_camera_f5_vec3f.z = sithCamera_vecExtCameraDefaultOffset.z;
    camera_control_slot_table[1].slot_float_val = 0.4f;
    sithCamera_NewEntry(&camera_control_slot_table[2], z3, 8, 90.0f, 1.0f, z3, z3, z3);
    camera_control_slot_table[2].slot_float_val = 1.0f;
    sithCamera_NewEntry(&camera_control_slot_table[4], z3, 0x20, 90.0f, 1.0f, z3, z3, z3);
    sithCamera_NewEntry(&camera_control_slot_table[5], z3, 0x40, 90.0f, 1.0f, z3, z3, z3);
    sithCamera_NewEntry(&camera_control_slot_table[7], z3, 0x200, 90.0f, 1.0f, z3, z3, z3);
    sithCamera_bResetLerp = z3;
    player_ctrl_ptr = z3;
    sithCamera_secLookOffsetTranslateDelta = z3;
    camera_control_slot_table[7].slot_float_val = 0.01f;
    camera_control_slot_table[7].p_camera_f5_vec3f.x = sithCamera_vecOffsetCamType40.x;
    camera_control_slot_table[7].p_camera_f5_vec3f.y = sithCamera_vecOffsetCamType40.y;
    camera_control_slot_table[7].p_camera_f5_vec3f.z = sithCamera_vecOffsetCamType40.z;
    region_rec_ptr_w = z3;
  }
}
/* --- member 1: sithCamera_Update --- */


#define FABS_M(x) (((x) < 0.0f) ? -(x) : (x))
#define MIN_M(a, b) (((a) < (b)) ? (a) : (b))
#define MAX_M(a, b) (((a) > (b)) ? (a) : (b))

void sithCamera_Update(SithPlayerControlBlock *pPlayerCtrl) {
    SithCameraCtrlStackFrame _sf;
    f32 dt;
    f32 rot_step;
    f32 damp_step;
    f32 half_bc;
    f32 blend_time;
    SithAiPlayerCtrlActor *act;
    SithAiPlayerCtrlActor *tgt;
    s32 sp_s7 = 0;
    f32 blend_alpha;
    f32 blend_w;
    f32 blend_dx;
    f32 blend_dy;
    f32 blend_dz;

    dt = frame_dt;
    rot_step = dt * sithCamera_camInfo.scale28;
    blend_time = pPlayerCtrl->interpSpeed;
    damp_step = dt * sithCamera_camInfo.scale24;
    half_bc = blend_time * 0.5f;
    act = F5_PTR(SithThing, pPlayerCtrl->pPrimaryFocusThing);
    tgt = F5_PTR(SithThing, pPlayerCtrl->pSecondaryFocusThing);

    switch (pPlayerCtrl->mode) {
    case SITHCAMERA_INTERNAL:
#ifdef PC_PORT
        /* On N64 a detached camera (act == NULL) silently reads RDRAM physical 0; on x86-64 it faults. */
        if (act == NULL) {
            break;
        }
#endif
        c_memcpy(&pPlayerCtrl->orient, &act->mat40, 0x30);
        if (act->state5 == 2) {
            c_memcpy(&pPlayerCtrl->orient, &act->mat40, 0x30);
            pPlayerCtrl->orient.pos.x = act->pos70.x;
            pPlayerCtrl->orient.pos.y = act->pos70.y;
            pPlayerCtrl->orient.pos.z = act->pos70.z;
        } else {
            u8 st4 = act->state4;
            if ((st4 == 2) || (st4 == 0xA)) {
                _sf.newPYR.x = act->sp_x.x;
                _sf.newPYR.y = act->sp_x.y;
                _sf.newPYR.z = act->sp_x.z;
            } else {
                _sf.newPYR.x = _sf.newPYR.y = _sf.newPYR.z = 0.0f;
            }
            if (act->state5 == 1) {
                f32 dot5;
                _sf.scratchDirVec.x = act->mat40.r0[0];
                _sf.scratchDirVec.y = act->mat40.r1[0];
                _sf.scratchDirVec.z = act->mat40.r2[0];
                dot5 = ((_sf.scratchDirVec.x * act->velocity.x) + (_sf.scratchDirVec.y * act->velocity.y) + (_sf.scratchDirVec.z * act->velocity.z)) * 5.0f;
                _sf.newPYR.z = (dot5 < -8.0f) ? -8.0f : ((8.0f < dot5) ? 8.0f : dot5);
            }
            if (act == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithAiPlayerCtrlActor)), SithAiPlayerCtrlActor)) {
                _sf.newPYR.x += sithCamera_camInfo.vecAngleOffset.x;
                _sf.newPYR.y += sithCamera_camInfo.vecAngleOffset.y;
                _sf.newPYR.z += sithCamera_camInfo.vecAngleOffset.z;
            }
            rs3d_forward_then_zero_trio(&_sf.rotMtx, (rdVector3 *)&_sf.newPYR);
            math_scalar_util_3(&pPlayerCtrl->orient, &_sf.rotMtx, &pPlayerCtrl->orient);
            pPlayerCtrl->orient.pos.x += act->pos70.x;
            pPlayerCtrl->orient.pos.y += act->pos70.y;
            pPlayerCtrl->orient.pos.z += act->pos70.z;
            if ((act->state4 == 2) || (act->state4 == 0xA)) {
                rdVector3 *pos_p = &pPlayerCtrl->orient.pos;
                math_scalar_util_4(&pPlayerCtrl->orient, &act->util_4_rd_vector3, pos_p);
                if (act == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithAiPlayerCtrlActor)), SithAiPlayerCtrlActor)) {
                    math_scalar_util_4(&pPlayerCtrl->orient, &sithCamera_camInfo.vecPosOffset, pos_p);
                }
            }
            matrix34_orthonormalize(&pPlayerCtrl->orient);
        }
        pPlayerCtrl->pSector = ((act->pos70.x != pPlayerCtrl->orient.pos.x) || (act->pos70.y != pPlayerCtrl->orient.pos.y) || (act->pos70.z != pPlayerCtrl->orient.pos.z))
            ? sithCollision_FindSectorAtThing(F5_PTR(u32, act->pInSector), &act->pos70, &pPlayerCtrl->orient.pos, 0.02f)
            : F5_PTR(u32, act->pInSector);
        break;

    case SITHCAMERA_CLOSE_FOLLOW:
    case SITHCAMERA_FOLLOW:
    {
        s32 bFullFade;
        f32 inv_dist_w;
        f32 pitch_deg;

#ifdef PC_PORT
        /* On N64 a camera whose primary focus or its sector is NULL reads RDRAM physical 0;
         * on x86-64 dereferencing NULL faults. */
        if (act == NULL) {
            break;
        }
        if (act->pInSector != 0 && F5_BE_U32_HI16_MASK(*F5_PTR(u32, act->pInSector), 0x0102U)) {
#else
        if (F5_BE_U32_HI16_MASK(*F5_PTR(u32, act->pInSector), 0x0102U)) {
#endif
            sithCamera_bUnderwater = 1;
        } else {
            sithCamera_bUnderwater = 0;
        }
        sithCamera_SelectFollowOffset(pPlayerCtrl);
        {
            SithAiPlayerCtrlActor *lock_t = (SithAiPlayerCtrlActor *)target_sticky_lock_pp;
            if (lock_t == NULL) {
                lock_t = (SithAiPlayerCtrlActor *)sithPlayerControls_pStickyTargetThing;
            }
            if (lock_t != NULL) {
                _sf.camForwardVec.x = act->mat40.r0[0];
                _sf.camForwardVec.y = act->mat40.r1[0];
                _sf.camForwardVec.z = act->mat40.r2[0];
                _sf.probeOrigin.x = act->pos70.x + (_sf.camForwardVec.x * 0.03f);
                _sf.probeOrigin.y = act->pos70.y + (_sf.camForwardVec.y * 0.03f);
                _sf.probeOrigin.z = act->pos70.z + (_sf.camForwardVec.z * 0.03f) + 0.120000005f;
                _sf.followAnchorPos.x = _sf.probeOrigin.x;
                _sf.followAnchorPos.y = _sf.probeOrigin.y;
                _sf.followAnchorPos.z = _sf.probeOrigin.z;
                F5_PTR_STORE((&sithCamera_pFollowAnchorSector), void, sithCollision_FindSectorAtThing(F5_PTR(u32, act->pInSector), &act->pos70, (rdVector3 *)&_sf.followAnchorPos, 0.02f));
                _sf.focusTargetPos.x = lock_t->pos70.x;
                _sf.focusTargetPos.y = lock_t->pos70.y;
                _sf.focusTargetPos.z = lock_t->pos70.z;
                _sf.lockDirVec.x = lock_t->pos70.x - _sf.probeOrigin.x;
                _sf.lockDirVec.y = lock_t->pos70.y - _sf.probeOrigin.y;
                _sf.lockDirVec.z = lock_t->pos70.z - _sf.probeOrigin.z;
                vec3_normalize((rdVector3 *)&_sf.lockDirVec);
                if (((_sf.lockDirVec.x * _sf.lockDirVec.x) + (_sf.lockDirVec.y * _sf.lockDirVec.y) + (_sf.lockDirVec.z * _sf.lockDirVec.z)) < 0.000025f) {
                    _sf.lockDirVec.x = act->mat40.r0[1];
                    _sf.lockDirVec.y = act->mat40.r1[1];
                    _sf.lockDirVec.z = act->mat40.r2[1];
                    _sf.scratchDirVec.x = act->pos70.x + (_sf.lockDirVec.x * 0.005f);
                    _sf.scratchDirVec.y = act->pos70.y + (_sf.lockDirVec.y * 0.005f);
                    _sf.scratchDirVec.z = act->pos70.z + (_sf.lockDirVec.z * 0.005f);
                    _sf.scratchDirVec.z = lock_t->pos70.z;
                    _sf.lockDirVec.x = _sf.scratchDirVec.x - _sf.probeOrigin.x;
                    _sf.lockDirVec.y = _sf.scratchDirVec.y - _sf.probeOrigin.y;
                    _sf.lockDirVec.z = _sf.scratchDirVec.z - _sf.probeOrigin.z;
                }
                sithCamera_SetLookTarget((rdVector3 *)&_sf.lockDirVec, 8);
                sithCamera_bTargetLockActive = 1;
            } else {
                f32 e8_sub;
                f32 add_z;
                u8 thingType;
                f32 radius;
                if (sithCamera_bTargetLockActive != 0) {
                    pPlayerCtrl->followFlags &= ~(SITHCAMERA_FOLLOW_TARGETLOCK | SITHCAMERA_FOLLOW_CUSTOM_LOOK_ACTIVE);
                }
                sithCamera_bTargetLockActive = 0;
                e8_sub = pPlayerCtrl->focusDist - 0.07f;
                blend_alpha = MIN_M(((e8_sub > 0.0f) ? (e8_sub / 0.12f) : 0.0f), 1.0f);
                _sf.followAnchorPos.x = act->pos70.x;
                _sf.followAnchorPos.y = act->pos70.y;
                _sf.followAnchorPos.z = act->pos70.z;
                _sf.focusTargetPos.x = act->pos70.x;
                _sf.focusTargetPos.y = act->pos70.y;
                _sf.focusTargetPos.z = act->pos70.z;
                add_z = (1.0f - blend_alpha) * sithCamera_vecExtCameraOffset.z;
                if ((act->type7 != 9) && (act->type7 != 0x16)) {
                    if (act->type7 == 0x18) {
                    } else if (act->type7 == 0x19) {
                    } else if (act->type7 == 0x17) {
                    } else if (act->type7 == 6) {
                    } else {
                        _sf.followAnchorPos.z += sithCamera_vecExtCameraOffset.z;
                        sithCamera_vecExtCameraOffset.z = 0.0f;
                    }
                    if ((act->type7 != 9) && (act->type7 != 0x16) && (act->type7 != 0x18) && (act->type7 != 0x19) && (act->type7 != 0x17) && (act->type7 != 0x44) && (act->type7 != 0x1A) && (act->type7 != 0x45) && (act->type7 != 6)) {
                        _sf.focusTargetPos.z += add_z;
                    }
                }
                if ((act->type7 == 0x1A) || (act->type7 == 0x44) || (act->type7 == 0x45)) {
                    F5_PTR_STORE((&sithCamera_pFollowAnchorSector), void, sithCollision_FindSectorAtThing(F5_PTR(u32, act->pInSector), &act->pos70, (rdVector3 *)&_sf.followAnchorPos, 0.0f));
                } else {
                    F5_PTR_STORE((&sithCamera_pFollowAnchorSector), void, sithCollision_FindSectorAtThing(F5_PTR(u32, act->pInSector), &act->pos70, (rdVector3 *)&_sf.followAnchorPos, 0.02f));
                }
                if (sithCollision_bFoundHit != 0) {
                    sithCamera_UpdateFollowMode(pPlayerCtrl);
                }
            }
        }
        sithCamera_UpdateFollowMode(pPlayerCtrl);
        sithCamera_ApplyLookPosAndFOV(pPlayerCtrl);
        sithCamera_targetFollowDist = vec3_length(&sithCamera_vecExtCameraOffset);
        {
            u8 thingType = act->type7;
            if (((((thingType == 0xC) || (thingType == 0x1F) || (thingType == 0x52)) && (sithCamera_followOffsetMode == 0))) || (sithCamera_bTargetLockActive != 0)) {
                sithCamera_targetPitchDeg = math_scalar_util(sithCamera_presetLookPitchSin) * F5_RAD2DEG_F;
            } else {
                sithCamera_targetPitchDeg = (math_scalar_util_1(sithCamera_vecExtCameraOffset.z, sithCamera_vecExtCameraOffset.y) * F5_RAD2DEG_F) - 180.0f;
            }
        }
        sithCamera_targetYawDeg = sithCamera_GetTargetYawDeg(pPlayerCtrl);
        if (!(pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_INITIALIZED)) {
            pPlayerCtrl->curYaw = sithCamera_targetYawDeg;
            pPlayerCtrl->prevTargetYaw = sithCamera_targetYawDeg;
            pPlayerCtrl->yawVel = 0.0f;
            pPlayerCtrl->pitchVel = 0.0f;
            pPlayerCtrl->yawTrackState = 0;
            pPlayerCtrl->distBlendTime = 0.0f;
            pPlayerCtrl->lookAwayTimer = 0.0f;
            pPlayerCtrl->targetDist = sithCamera_targetFollowDist;
            pPlayerCtrl->smoothCamPos.x = _sf.followAnchorPos.x;
            pPlayerCtrl->smoothCamPos.y = _sf.followAnchorPos.y;
            pPlayerCtrl->smoothCamPos.z = _sf.followAnchorPos.z;
            pPlayerCtrl->smoothFocusPos.x = _sf.focusTargetPos.x;
            pPlayerCtrl->smoothFocusPos.y = _sf.focusTargetPos.y;
            pPlayerCtrl->smoothFocusPos.z = _sf.focusTargetPos.z;
            pPlayerCtrl->curPitch = sithCamera_targetPitchDeg;
            pPlayerCtrl->pitchDeg = 512.0f;
            pPlayerCtrl->yawSettleTimer = 3.0f;
            pPlayerCtrl->p_player_ctrl_flt = 1.0f;
            sithCamera_bRecenterPending = 1;
            sithCamera_recenterDelayTimer = 1.5f;
            pPlayerCtrl->lookPos.x = _sf.followAnchorPos.x;
            pPlayerCtrl->lookPos.y = _sf.followAnchorPos.y;
            pPlayerCtrl->lookPos.z = _sf.followAnchorPos.z;
            pPlayerCtrl->followFlags |= SITHCAMERA_FOLLOW_INITIALIZED;
            pPlayerCtrl->pSector = (F5_PTR_LOAD((&sithCamera_pFollowAnchorSector), void));
            pPlayerCtrl->hdlC8 = (u32)((F5_PTR_LOAD((&sithCamera_pFollowAnchorSector), void)));
            g_sithCamera_focusZoomScale = 1.0f;
        }
        {
            f32 timeVal;
            if ((pPlayerCtrl->smoothFocusPos.x != _sf.focusTargetPos.x) || (pPlayerCtrl->smoothFocusPos.y != _sf.focusTargetPos.y) || (pPlayerCtrl->smoothFocusPos.z != _sf.focusTargetPos.z)) {
                timeVal = (frame_dt < 0.25f) ? (frame_dt * 4.0f) : 1.0f;
                pPlayerCtrl->smoothFocusPos.x += (_sf.focusTargetPos.x - pPlayerCtrl->smoothFocusPos.x) * timeVal;
                pPlayerCtrl->smoothFocusPos.y += (_sf.focusTargetPos.y - pPlayerCtrl->smoothFocusPos.y) * timeVal;
                pPlayerCtrl->smoothFocusPos.z += (_sf.focusTargetPos.z - pPlayerCtrl->smoothFocusPos.z) * timeVal;
                if ((act->type7 == 0xE) && (pPlayerCtrl->smoothFocusPos.z < _sf.focusTargetPos.z)) {
                    pPlayerCtrl->smoothFocusPos.z = _sf.focusTargetPos.z;
                }
            }
            {
                f32 denom = ((pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_PATH_AVOID) || (act->attachFlags & SITH_ATTACH_THINGFACE)) ? 0.1f : 0.25f;
                f32 inv_d = 1.0f / denom;
            u8 thingType;
            timeVal = (frame_dt < denom) ? (frame_dt * inv_d) : (denom * inv_d);
            pPlayerCtrl->smoothCamPos.x += (_sf.followAnchorPos.x - pPlayerCtrl->smoothCamPos.x) * timeVal;
            pPlayerCtrl->smoothCamPos.y += (_sf.followAnchorPos.y - pPlayerCtrl->smoothCamPos.y) * timeVal;
            if ((act->type7 == 0x1F) || (act->type7 == 0x52)) {
            } else if (act->type7 == 0x1A) {
            } else if (act->type7 == 0x57) {
            } else if (act->type7 == 0x58) {
            } else if (act->type7 == 3) {
            } else if (act->type7 == 0x44) {
            } else if (act->type7 == 0x45) {
            } else {
                if (!(input_held_buttons(0) & Z_TRIG)) {
                    s32 fc0 = pPlayerCtrl->followFlags;
                    if (!(fc0 & 0x8000)) {
                        if (!(fc0 & 0x4400) && !(act->attachFlags & SITH_ATTACH_THINGFACE) && !(fc0 & 4)) {
                            f32 s = sithCamera_playerSpeedRatio - 0.34f;
                            f32 td;
                            if (!(s > 0.0f)) {
                                blend_alpha = 0.0f;
                            } else {
                                blend_alpha = s;
                            }
                            td = ((denom - 1.2f) * blend_alpha) + 1.2f;
                            timeVal = (frame_dt < td) ? (frame_dt / td) : (td / td);
                        }
                    }
                }
            }
                pPlayerCtrl->smoothCamPos.z += (_sf.followAnchorPos.z - pPlayerCtrl->smoothCamPos.z) * timeVal;
            }
        }
        sithCamera_vecFollowAnchor.x = pPlayerCtrl->smoothCamPos.x;
        sithCamera_vecFollowAnchor.y = pPlayerCtrl->smoothCamPos.y;
        sithCamera_vecFollowAnchor.z = pPlayerCtrl->smoothCamPos.z;
        F5_PTR_STORE((&sithCamera_pFollowAnchorSector), void, sithCollision_CheckPathClear((F5_PTR_LOAD((&sithCamera_pFollowAnchorSector), void)), (rdVector3 *)&_sf.followAnchorPos, &sithCamera_vecFollowAnchor, 0.02f, 0));
        pPlayerCtrl->followFlags &= ~SITHCAMERA_FOLLOW_RUNNING_TOWARD_CAM;
        if (pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_CUSTOM_LOOK_ACTIVE) {
            if (sithCamera_followOffsetMode == 0) {
                pPlayerCtrl->lookAwayTimer = 0.0f;
            }
        } else {
            f32 dot_dir;
            _sf.camForwardVec.z = 0.0f;
            _sf.camForwardVec.x = pPlayerCtrl->orient.r0[1];
            _sf.camForwardVec.y = pPlayerCtrl->orient.r1[1];
            vec3_normalize((rdVector3 *)&_sf.camForwardVec);
            _sf.scratchDirVec.z = 0.0f;
            _sf.scratchDirVec.x = sithCamera_vecTargetForward.x;
            _sf.scratchDirVec.y = sithCamera_vecTargetForward.y;
            vec3_normalize((rdVector3 *)&_sf.scratchDirVec);
            dot_dir = (_sf.camForwardVec.x * _sf.scratchDirVec.x) + (_sf.camForwardVec.y * _sf.scratchDirVec.y);
            if (dot_dir > 0.0f) {
                if (pPlayerCtrl->lookAwayTimer != 0.0f) {
                    f32 v = pPlayerCtrl->lookAwayTimer - frame_dt;
                    pPlayerCtrl->lookAwayTimer = v;
                    if (v <= 0.0f) {
                        pPlayerCtrl->lookAwayTimer = 0.0f;
                    }
                }
            }
            if (act->type7 == 2) {
                pPlayerCtrl->yawSettleTimer = 3.0f;
                if (dot_dir > 0.0f) {
                    pPlayerCtrl->p_player_ctrl_flt = 0.0f;
                    pPlayerCtrl->yawSpeedMax = 70.0f;
                    pPlayerCtrl->yawAccel = 3.5f;
                } else if (dot_dir < -0.9063078f) {
                    pPlayerCtrl->followFlags |= SITHCAMERA_FOLLOW_RUNNING_TOWARD_CAM;
                    if (sithPlayerControls_stickTiltMag > 0.7f) {
                        pPlayerCtrl->lookAwayTimer = 1.0f;
                    }
                    pPlayerCtrl->yawSpeedMax = 0.0f;
                } else {
                    pPlayerCtrl->p_player_ctrl_flt = 0.0f;
                    pPlayerCtrl->yawSpeedMax = 120.0f;
                    pPlayerCtrl->yawAccel = 6.0f;
                }
            } else {
                pPlayerCtrl->yawSpeedMax = 0.0f;
                pPlayerCtrl->yawAccel = 1.75f;
                if (act->type7 != 1) {
                    if (dot_dir > 0.9f) {
                        f32 u130 = pPlayerCtrl->yawVel;
                        if ((u130 < pPlayerCtrl->yawSpeedMax) ? (-u130 < 40.0f) : (u130 < 40.0f)) {
                            pPlayerCtrl->yawSpeedMax = 280.0f;
                        } else {
                            pPlayerCtrl->yawSpeedMax = 120.0f;
                        }
                        pPlayerCtrl->yawAccel = pPlayerCtrl->yawSpeedMax / 20.0f;
                    } else {
                        pPlayerCtrl->yawSpeedMax = 0.0f;
                        pPlayerCtrl->p_player_ctrl_flt = 3.0f;
                        if (pPlayerCtrl->prevTargetYaw == sithCamera_targetYawDeg) {
                            f32 v = pPlayerCtrl->yawSettleTimer - frame_dt;
                            pPlayerCtrl->yawSettleTimer = v;
                            if (v <= pPlayerCtrl->yawSpeedMax) {
                                pPlayerCtrl->yawSettleTimer = pPlayerCtrl->yawSpeedMax;
                                pPlayerCtrl->lookAwayTimer = pPlayerCtrl->yawSpeedMax;
                                pPlayerCtrl->yawSpeedMax = 40.0f;
                                pPlayerCtrl->yawAccel = 2.0f;
                            }
                        } else {
                            pPlayerCtrl->yawSettleTimer = 3.0f;
                        }
                    }
                }
            }
        }
        pPlayerCtrl->prevTargetYaw = sithCamera_targetYawDeg;
        if (pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_FREELOOK) {
            if (!(pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_FAST_DIST_BLEND)) {
                pPlayerCtrl->followFlags |= SITHCAMERA_FOLLOW_FAST_DIST_BLEND;
                sithCamera_crawlStartDist = pPlayerCtrl->focusDist;
            }
        }
        if (pPlayerCtrl->targetDist != sithCamera_targetFollowDist) {
            pPlayerCtrl->targetDist = sithCamera_targetFollowDist;
            pPlayerCtrl->prevDist = pPlayerCtrl->smoothDist;
            pPlayerCtrl->distBlendTime = 2.0f;
        }
        if (pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_FAST_DIST_BLEND) {
            pPlayerCtrl->distBlendTime -= frame_dt * 3.0f;
        } else {
            pPlayerCtrl->distBlendTime -= frame_dt;
        }
        if (pPlayerCtrl->distBlendTime < 0.0f) {
            if (!(pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_FREELOOK)) {
                pPlayerCtrl->followFlags &= ~SITHCAMERA_FOLLOW_FAST_DIST_BLEND;
            }
            pPlayerCtrl->distBlendTime = 0.0f;
            pPlayerCtrl->smoothDist = pPlayerCtrl->targetDist;
        } else {
            pPlayerCtrl->smoothDist = pPlayerCtrl->targetDist + ((pPlayerCtrl->prevDist - pPlayerCtrl->targetDist) * sine_curve_range_norm_f64(pPlayerCtrl->distBlendTime * 0.5f, 0.75f, 0.25f));
        }

        {
            f32 diff_yaw = sithCamera_targetYawDeg - pPlayerCtrl->curYaw;
            f32 step_y;
            f32 nyaw;
            if (diff_yaw >= 180.0f) {
                diff_yaw -= 360.0f;
            } else if (diff_yaw <= -180.0f) {
                diff_yaw += 360.0f;
            }
            if (FABS_M(diff_yaw) < 1.0f) {
                pPlayerCtrl->followFlags &= ~(SITHCAMERA_FOLLOW_TARGETLOCK | SITHCAMERA_FOLLOW_CUSTOM_LOOK_ACTIVE);
            }
            {
                f32 cur;
                f32 target_s;
                f32 res;
                if (diff_yaw >= 0.0f) {
                    cur = pPlayerCtrl->yawVel;
                    target_s = pPlayerCtrl->yawSpeedMax;
                    if (target_s < cur) {
                        goto decel_u130;
                    }
                    {
                        f32 n = cur + pPlayerCtrl->yawAccel;
                        res = (n < target_s) ? n : target_s;
                    }
                    pPlayerCtrl->yawVel = res;
                } else {
                    cur = pPlayerCtrl->yawVel;
                    target_s = -pPlayerCtrl->yawSpeedMax;
                    if (cur < target_s) {
                        f32 n = cur + pPlayerCtrl->yawAccel;
                        res = (n < target_s) ? n : target_s;
                        pPlayerCtrl->yawVel = res;
                    } else {
decel_u130:
                        {
                            f32 n = cur - pPlayerCtrl->yawAccel;
                            res = (target_s < n) ? n : target_s;
                        }
                        pPlayerCtrl->yawVel = res;
                    }
                }
            }
            if (FABS_M(diff_yaw) < 30.0f) {
                pPlayerCtrl->yawVel = (pPlayerCtrl->yawVel >= 0.0f)
                    ? MIN_M((pPlayerCtrl->yawSpeedMax * FABS_M(diff_yaw)) / 30.0f, pPlayerCtrl->yawVel)
                    : MAX_M((-pPlayerCtrl->yawSpeedMax * FABS_M(diff_yaw)) / 30.0f, pPlayerCtrl->yawVel);
            }
            step_y = pPlayerCtrl->yawVel * frame_dt;
            if (diff_yaw >= 0.0f) {
                if (diff_yaw < step_y) {
                    step_y = diff_yaw;
                }
            } else {
                if (step_y < diff_yaw) {
                    step_y = diff_yaw;
                }
            }
            nyaw = pPlayerCtrl->curYaw + step_y;
            pPlayerCtrl->curYaw = nyaw;
            {
                f32 w;
                if (nyaw >= 360.0f) {
                    w = nyaw - 360.0f;
                    goto st_12c;
                } else if (nyaw < 0.0f) {
                    w = nyaw + 360.0f;
                st_12c:
                    pPlayerCtrl->curYaw = w;
                }
            }
        }

        {
            f32 diff_p = sithCamera_targetPitchDeg - pPlayerCtrl->curPitch;
            if (diff_p >= 180.0f) {
                diff_p -= 360.0f;
            } else if (diff_p <= -180.0f) {
                diff_p += 360.0f;
            }
            if (FABS_M(diff_p) < 0.05f) {
                pPlayerCtrl->curPitch = sithCamera_targetPitchDeg;
            } else {
                f32 step45 = 4.5f;
                f32 step_p;
                f32 np;
                if (diff_p >= 0.0f) {
                    f32 cand = pPlayerCtrl->pitchVel + step45;
                    if (!(cand < 90.0f)) {
                        cand = 90.0f;
                    }
                    pPlayerCtrl->pitchVel = cand;
                } else {
                    f32 cand = pPlayerCtrl->pitchVel - step45;
                    if (!(-90.0f < cand)) {
                        cand = -90.0f;
                    }
                    pPlayerCtrl->pitchVel = cand;
                }
                if (FABS_M(diff_p) < 30.0f) {
                    pPlayerCtrl->pitchVel = (pPlayerCtrl->pitchVel >= 0.0f)
                        ? MIN_M((FABS_M(diff_p) * 90.0f) / 30.0f, pPlayerCtrl->pitchVel)
                        : MAX_M((FABS_M(diff_p) * -90.0f) / 30.0f, pPlayerCtrl->pitchVel);
                }
                step_p = pPlayerCtrl->pitchVel * frame_dt;
                if (diff_p >= 0.0f) {
                    if (diff_p < step_p) {
                        step_p = diff_p;
                    }
                } else {
                    if (step_p < diff_p) {
                        step_p = diff_p;
                    }
                }
                np = pPlayerCtrl->curPitch + step_p;
                pPlayerCtrl->curPitch = np;
                {
                    f32 w;
                    if (np >= 360.0f) {
                        w = np - 360.0f;
                        goto st_134;
                    } else if (np < 0.0f) {
                        w = np + 360.0f;
                    st_134:
                        pPlayerCtrl->curPitch = w;
                    }
                }
            }
        }

        sithCamera_UpdateFollowPath(pPlayerCtrl);
        sithCamera_vecSmoothFocusPos.x = pPlayerCtrl->smoothFocusPos.x;
        sithCamera_vecSmoothFocusPos.y = pPlayerCtrl->smoothFocusPos.y;
        sithCamera_vecSmoothFocusPos.z = pPlayerCtrl->smoothFocusPos.z;
        if (!(act->focus_flags_view.i & 0x100000) && (act->type7 == 0xC)) {
            _sf.probeOrigin.x = act->mat40.r0[1];
            _sf.probeOrigin.y = act->mat40.r1[1];
            _sf.probeOrigin.z = act->mat40.r2[1];
            sithCamera_vecSmoothFocusPos.x = act->pos70.x + (_sf.probeOrigin.x * 0.1f);
            sithCamera_vecSmoothFocusPos.y = act->pos70.y + (_sf.probeOrigin.y * 0.1f);
            sithCamera_vecSmoothFocusPos.z = act->pos70.z + (_sf.probeOrigin.z * 0.1f);
        }

        if ((sithCamera_bTargetLockActive != 0) || (((pPlayerCtrl->lookPos.z - _sf.followAnchorPos.z) > 0.085f) && !(input_held_buttons(0) & Z_TRIG) && !(pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_CUSTOM_LOOK_ACTIVE))) {
            bFullFade = 1;
            blend_alpha = 1.0f;
        } else {
            f32 s = pPlayerCtrl->focusDist - 0.07f;
            bFullFade = 0;
            blend_alpha = MIN_M(((s > 0.0f) ? (s / 0.12f) : 0.0f), 1.0f);
        }
        if (act->focus_flags_view.i & 0x100000) {
            blend_alpha = (blend_alpha > 0.6f) ? 0.6f : blend_alpha;
        } else if (act->type7 == 0xC) {
            blend_alpha = 1.0f;
        }
        if (pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_FREELOOK) {
            f32 d = pPlayerCtrl->focusDist - (sithCamera_crawlStartDist * 0.75f);
            if (!(d > 0.0f)) {
                d = 0.0f;
            }
            blend_alpha = d / (sithCamera_crawlStartDist * 0.25f);
        }

        {
            f32 dx;
            f32 dy;
            f32 dz = (pPlayerCtrl->lookPos.z - sithCamera_vecSmoothFocusPos.z) * blend_alpha;
            if (pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_FREELOOK) {
                dz += pPlayerCtrl->smoothedLookY / 50.0f;
            }
            dx = pPlayerCtrl->lookPos.x - sithCamera_vecSmoothFocusPos.x;
            dy = pPlayerCtrl->lookPos.y - sithCamera_vecSmoothFocusPos.y;
            inv_dist_w = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
            pitch_deg = (inv_dist_w != 0.0f) ? (math_scalar_util(dz / inv_dist_w) * -F5_RAD2DEG_F) : 0.0f;
        }
        {
            u8 thingType = act->type7;
            if ((thingType == 0x1F) || (thingType == 0x52)) {
                pitch_deg += 20.0f;
                pitch_deg = (pitch_deg < -30.0f) ? -30.0f : pitch_deg;
            }
        }
        if (pPlayerCtrl->pitchDeg == 512.0f) {
            pPlayerCtrl->pitchDeg = pitch_deg;
        } else {
            sithCamera_SetPitchDeg(pPlayerCtrl, pitch_deg);
        }
        _sf.followPYR.z = 0.0f;
        _sf.followPYR.x = pPlayerCtrl->pitchDeg;
        if (inv_dist_w != 0.0f) {
            _sf.followPYR.y = 180.0f - (math_scalar_util_1(pPlayerCtrl->lookPos.x - sithCamera_vecSmoothFocusPos.x, pPlayerCtrl->lookPos.y - sithCamera_vecSmoothFocusPos.y) * F5_RAD2DEG_F);
        } else {
            _sf.followPYR.y = -sithCamera_targetYawDeg;
        }
        rs3d_forward_then_store_trio(&pPlayerCtrl->orient, (rdVector3 *)&_sf.followPYR, &pPlayerCtrl->lookPos);
        if ((sithCamera_bUnderwater != 0) || (sithCamera_bTargetLockMode != 0)) {
            SithAiPlayerCtrlActor *a = F5_PTR(SithThing, pPlayerCtrl->pPrimaryFocusThing);
            f32 dx = pPlayerCtrl->lookPos.x - a->pos70.x;
            f32 dy = pPlayerCtrl->lookPos.y - a->pos70.y;
            f32 dz = pPlayerCtrl->lookPos.z - a->pos70.z;
            pPlayerCtrl->focusDist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        } else {
            SithAiPlayerCtrlActor *a = F5_PTR(SithThing, pPlayerCtrl->pPrimaryFocusThing);
            f32 dx = pPlayerCtrl->lookPos.x - a->pos70.x;
            f32 dy = pPlayerCtrl->lookPos.y - a->pos70.y;
            pPlayerCtrl->focusDist = sqrtf((dx * dx) + (dy * dy));
        }
        {
            if (sithCamera_bUnderwater == 0) {
                f32 d = pPlayerCtrl->focusDist - 0.02f;
                f32 *p = &sithCamera_focusFadeAlpha;
                f32 v = MIN_M(((d > 0.0f) ? (d / 0.054f) : 0.0f), 1.0f);
                *p = v;
            } else {
                f32 d = pPlayerCtrl->focusDist - 0.02f;
                f32 *p = &sithCamera_focusFadeAlpha;
                f32 v = MIN_M(((d > 0.01f) ? (d / 0.054f) : 0.18518518f), 1.0f);
                *p = v;
            }
        }
        if (bFullFade != 0) {
            sithCamera_focusFadeAlpha = 1.0f;
        } else {
            f32 mn = 0.4f;
            f32 cur = sithCamera_focusFadeAlpha;
            if (pPlayerCtrl->followFlags & SITHCAMERA_FOLLOW_FAST_DIST_BLEND) {
                mn = 0.0f;
            }
            if (mn < cur) {
                mn = cur;
            }
            sithCamera_focusFadeAlpha = mn;
        }
        _sf.probeOrigin.x = sithCamera_camInfo.vecPosOffset.x * 0.3f;
        _sf.probeOrigin.y = sithCamera_camInfo.vecPosOffset.y * 0.3f;
        _sf.probeOrigin.z = sithCamera_camInfo.vecPosOffset.z * 0.3f;
        math_scalar_util_4(&pPlayerCtrl->orient, (rdVector3 *)&_sf.probeOrigin, &pPlayerCtrl->orient.pos);
        _sf.probeOrigin.x = sithCamera_camInfo.vecAngleOffset.x * 0.3f;
        _sf.probeOrigin.y = sithCamera_camInfo.vecAngleOffset.y * 0.3f;
        _sf.probeOrigin.z = sithCamera_camInfo.vecAngleOffset.z * 0.3f;
        rs3d_forward_then_zero_trio(&_sf.followShakeMtx, (rdVector3 *)&_sf.probeOrigin);
        math_scalar_util_3(&_sf.followShakeMtx, &pPlayerCtrl->orient, &pPlayerCtrl->orient);
        sithCamera_camSpot.x = pPlayerCtrl->orient.pos.x;
        sithCamera_camSpot.y = pPlayerCtrl->orient.pos.y;
        sithCamera_camSpot.z = pPlayerCtrl->orient.pos.z;
        sithCamera_camLookSpot.x = sithCamera_vecSmoothFocusPos.x;
        sithCamera_camLookSpot.y = sithCamera_vecSmoothFocusPos.y;
        sithCamera_camLookSpot.z = sithCamera_vecSmoothFocusPos.z;
        break;
    }

    case SITHCAMERA_EXTERNAL:
    case SITHCAMERA_EXTERNAL_AIM:
    {
        rdVector3 *pos_p;
        void *h;
        _sf.prevLookPos.x = pPlayerCtrl->lookPos.x;
        _sf.prevLookPos.y = pPlayerCtrl->lookPos.y;
        _sf.prevLookPos.z = pPlayerCtrl->lookPos.z;
        {
            u8 st4 = act->state4;
            if ((st4 == 2) || (st4 == 0xA)) {
                _sf.newPYR.x = act->sp_x.x;
                _sf.newPYR.y = act->sp_x.y;
                _sf.newPYR.z = act->sp_x.z;
            } else {
                _sf.newPYR.x = _sf.newPYR.y = _sf.newPYR.z = 0.0f;
            }
        }
        if (act == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithAiPlayerCtrlActor)), SithAiPlayerCtrlActor)) {
            _sf.newPYR.x += sithCamera_camInfo.vecAngleOffset.x;
            _sf.newPYR.y += sithCamera_camInfo.vecAngleOffset.y;
            _sf.newPYR.z += sithCamera_camInfo.vecAngleOffset.z;
        }
        pPlayerCtrl->offset.x = sithCamera_vecExtCameraDefaultOffset.x;
        pPlayerCtrl->offset.y = sithCamera_vecExtCameraDefaultOffset.y;
        pPlayerCtrl->offset.z = sithCamera_vecExtCameraDefaultOffset.z;
        c_memcpy(&_sf.focusOrient, &act->mat40, 0x30);
        {
            if (pPlayerCtrl->focusInterpState == -1) {
                pPlayerCtrl->focusPos.x = act->pos70.x;
                pPlayerCtrl->focusPos.y = act->pos70.y;
                pPlayerCtrl->focusInterpState = 0;
                pPlayerCtrl->focusPos.z = act->pos70.z;
            } else if (pPlayerCtrl->focusInterpState == 0) {
                f32 z8 = pPlayerCtrl->focusPos.z;
                f32 dz = z8 - act->pos70.z;
                if (dz < 0.0f) {
                    dz = -dz;
                }
                if ((dz > 0.01f) && !(((f32)act->range_limit_u16 * F5_INV_FX12_F * 10.0f) < dz)) {
                    f32 px = act->pos70.x;
                    blend_w = half_bc - dt;
                    blend_w /= half_bc;
                    pPlayerCtrl->focusPos.x = px;
                    pPlayerCtrl->focusPos.y = act->pos70.y;
                    pPlayerCtrl->secFocusInterpDeltaTime = dt;
                    blend_dz = (act->pos70.z - z8) * blend_w;
                    pPlayerCtrl->focusPos.z = act->pos70.z - blend_dz;
                    pPlayerCtrl->focusInterpState = 1;
                } else {
                    pPlayerCtrl->focusPos.x = act->pos70.x;
                    pPlayerCtrl->focusPos.y = act->pos70.y;
                    pPlayerCtrl->focusPos.z = act->pos70.z;
                }
            } else if (pPlayerCtrl->focusInterpState == 1) {
                f32 t = pPlayerCtrl->secFocusInterpDeltaTime + dt;
                blend_w = half_bc - t;
                pPlayerCtrl->secFocusInterpDeltaTime = t;
                if (blend_w <= 0.0f) {
                    pPlayerCtrl->focusPos.x = act->pos70.x;
                    pPlayerCtrl->focusPos.y = act->pos70.y;
                    pPlayerCtrl->focusInterpState = 0;
                    pPlayerCtrl->focusPos.z = act->pos70.z;
                } else {
                    if (pPlayerCtrl->focusPos.z != act->pos70.z) {
                        pPlayerCtrl->secFocusInterpDeltaTime = dt;
                        pPlayerCtrl->focusPos.x = act->pos70.x;
                        blend_w = half_bc - dt;
                        pPlayerCtrl->focusPos.y = act->pos70.y;
                    }
                    blend_w /= half_bc;
                    blend_dz = (act->pos70.z - pPlayerCtrl->focusPos.z) * blend_w;
                    pPlayerCtrl->focusPos.z = act->pos70.z - blend_dz;
                }
            }
        }
        _sf.newPos.x = pPlayerCtrl->focusPos.x + (sithCamera_camInfo.vecPosOffset.x * 3.0f);
        _sf.newPos.y = pPlayerCtrl->focusPos.y + (sithCamera_camInfo.vecPosOffset.y * 3.0f);
        _sf.newPos.z = pPlayerCtrl->focusPos.z + (sithCamera_camInfo.vecPosOffset.z * 3.0f);
        rs3d_forward_then_zero_trio(&_sf.extShakeMtx, (rdVector3 *)&_sf.newPYR);
        math_scalar_util_3(&_sf.focusOrient, &_sf.extShakeMtx, &_sf.focusOrient);
        _sf.focusOrient.pos.x += _sf.newPos.x;
        _sf.focusOrient.pos.y += _sf.newPos.y;
        _sf.focusOrient.pos.z += _sf.newPos.z;
        c_memcpy(&pPlayerCtrl->orient, &_sf.focusOrient, 0x30);
        if (sithCamera_secLookOffsetTranslateDelta == 0.0f) {
            math_scalar_util_4(&_sf.focusOrient, &sithCamera_vecExtCameraLookOffset, &_sf.focusOrient.pos);
        } else {
            f32 t = sithCamera_secLookOffsetTranslateDelta - dt;
            f32 s = t;
            if (t > 0.0f) {
                s *= 2.0f;
            }
            sithCamera_secLookOffsetTranslateDelta = t;
            if (t < 0.0f) {
                math_scalar_util_4(&_sf.focusOrient, &sithCamera_vecExtCameraLookOffset, &_sf.focusOrient.pos);
                sithCamera_secLookOffsetTranslateDelta = 0.0f;
            } else {
                f32 dx = sithCamera_vecExtCameraLookOffset.x - sithCamera_vecExtCameraPrevLookOffset.x;
                f32 a = 1.0f - s;
                f32 dy = (sithCamera_vecExtCameraLookOffset.y - sithCamera_vecExtCameraPrevLookOffset.y) * a;
                f32 dz = (sithCamera_vecExtCameraLookOffset.z - sithCamera_vecExtCameraPrevLookOffset.z) * a;
                dx *= a;
                _sf.lookDeltaVec.x = dx;
                _sf.lookDeltaVec.y = dy;
                _sf.lookDeltaVec.z = dz;
                _sf.blendLookOffset.x = sithCamera_vecExtCameraPrevLookOffset.x + dx;
                _sf.blendLookOffset.y = sithCamera_vecExtCameraPrevLookOffset.y + dy;
                _sf.blendLookOffset.z = sithCamera_vecExtCameraPrevLookOffset.z + dz;
                math_scalar_util_4(&_sf.focusOrient, (rdVector3 *)&_sf.blendLookOffset, &_sf.focusOrient.pos);
            }
        }
        pos_p = &pPlayerCtrl->orient.pos;
        math_scalar_util_4(&pPlayerCtrl->orient, &pPlayerCtrl->offset, pos_p);
        pPlayerCtrl->pSector = sithCollision_FindSectorAtThing(F5_PTR(u32, act->pInSector), &act->pos70, &_sf.focusOrient.pos, 0.02f);
        if ((sithCamera_vecExtCameraLookOffset.x != sithCamera_vecExtCameraDefaultLookOffset.x) || (sithCamera_vecExtCameraLookOffset.y != sithCamera_vecExtCameraDefaultLookOffset.y) || (sithCamera_vecExtCameraLookOffset.z != sithCamera_vecExtCameraDefaultLookOffset.z)) {
            pPlayerCtrl->pSector = sithCollision_FindSectorAtThing(pPlayerCtrl->pSector, &_sf.focusOrient.pos, pos_p, 0.02f);
            sp_s7 = 1;
        } else {
            pPlayerCtrl->pSector = (void *)sithCollision_FindSectorInRadius(pPlayerCtrl->pSector, &_sf.focusOrient.pos, pos_p, 0.02f, 0x200);
        }
        {
            f32 px = pPlayerCtrl->orient.pos.x;
            f32 py = pPlayerCtrl->orient.pos.y;
            f32 pz = pPlayerCtrl->orient.pos.z;
            _sf.prevOrientPos.x = px;
            _sf.prevOrientPos.y = py;
            _sf.prevOrientPos.z = pz;
            if (pPlayerCtrl->posInterpState == -1) {
                pPlayerCtrl->pos.x = px;
                pPlayerCtrl->pos.y = py;
                pPlayerCtrl->pos.z = pz;
                _sf.newPos.x = px;
                _sf.newPos.y = py;
                _sf.newPos.z = pz;
                pPlayerCtrl->posInterpState = 0;
                pPlayerCtrl->secPosInterpDeltaTime = 0.0f;
            } else if (pPlayerCtrl->posInterpState == 1) {
                f32 t = pPlayerCtrl->secPosInterpDeltaTime + dt;
                blend_w = blend_time - t;
                _sf.newPos.x = px;
                _sf.newPos.y = py;
                _sf.newPos.z = pz;
                pPlayerCtrl->secPosInterpDeltaTime = t;
                if (blend_w <= 0.0f) {
                    pPlayerCtrl->pos.x = px;
                    pPlayerCtrl->pos.y = py;
                    pPlayerCtrl->pos.z = pz;
                    pPlayerCtrl->posInterpState = 0;
                } else {
                    if ((px != pPlayerCtrl->pos.x) || (py != pPlayerCtrl->pos.y) || (pz != pPlayerCtrl->pos.z)) {
                        blend_w = blend_time - dt;
                        pPlayerCtrl->secPosInterpDeltaTime = dt;
                        pPlayerCtrl->pos.x = _sf.prevLookPos.x;
                        pPlayerCtrl->pos.y = _sf.prevLookPos.y;
                        pPlayerCtrl->pos.z = _sf.prevLookPos.z;
                    }
                    blend_w /= blend_time;
                    blend_dx = (_sf.newPos.x - pPlayerCtrl->pos.x) * blend_w;
                    blend_dy = (_sf.newPos.y - pPlayerCtrl->pos.y) * blend_w;
                    blend_dz = (_sf.newPos.z - pPlayerCtrl->pos.z) * blend_w;
                    if (act->type7 != 0x1A) {
                        _sf.newPos.x -= blend_dx;
                        _sf.newPos.y -= blend_dy;
                    }
                    _sf.newPos.z -= blend_dz;
                }
            } else if (pPlayerCtrl->posInterpState == 0) {
                _sf.newPos.x = px;
                _sf.newPos.y = py;
                _sf.newPos.z = pz;
                if ((px != pPlayerCtrl->pos.x) || (py != pPlayerCtrl->pos.y) || (pz != pPlayerCtrl->pos.z)) {
                    blend_w = blend_time - dt;
                    blend_w /= blend_time;
                    blend_dx = (_sf.newPos.x - pPlayerCtrl->pos.x) * blend_w;
                    blend_dy = (_sf.newPos.y - pPlayerCtrl->pos.y) * blend_w;
                    pPlayerCtrl->posInterpState = 1;
                    blend_dz = (_sf.newPos.z - pPlayerCtrl->pos.z) * blend_w;
                    pPlayerCtrl->secPosInterpDeltaTime = dt;
                    if (act->type7 != 0x1A) {
                        _sf.newPos.x -= blend_dx;
                        _sf.newPos.y -= blend_dy;
                    }
                    _sf.newPos.z -= blend_dz;
                } else {
                    pPlayerCtrl->pos.x = px;
                    pPlayerCtrl->pos.y = py;
                    pPlayerCtrl->pos.z = pz;
                }
            }
        }
        _sf.probeOrigin.x = _sf.focusOrient.pos.x;
        _sf.probeOrigin.y = _sf.focusOrient.pos.y;
        _sf.probeOrigin.z = _sf.focusOrient.pos.z;
        pPlayerCtrl->pSector = sithCollision_FindSectorAtThing(pPlayerCtrl->pSector, pos_p, (rdVector3 *)&_sf.probeOrigin, 0.02f);
        F5_PTR_STORE(&pPlayerCtrl->pSector, void, (sp_s7 == 0)
            ? F5_PTR(void, sithCollision_FindSectorInRadius(pPlayerCtrl->pSector, (rdVector3 *)&_sf.probeOrigin, (rdVector3 *)&_sf.newPos, 0.02f, 0x200))
            : sithCollision_FindSectorAtThing(pPlayerCtrl->pSector, (rdVector3 *)&_sf.probeOrigin, (rdVector3 *)&_sf.newPos, 0.02f));
        matrix_build_from_origin_target(&pPlayerCtrl->orient, (rdVector3 *)&_sf.newPos, &_sf.focusOrient.pos, 0);
        sithCamera_camSpot.x = _sf.newPos.x;
        sithCamera_camSpot.y = _sf.newPos.y;
        sithCamera_camSpot.z = _sf.newPos.z;
        sithCamera_camLookSpot.x = _sf.probeOrigin.x;
        sithCamera_camLookSpot.y = _sf.probeOrigin.y;
        sithCamera_camLookSpot.z = _sf.probeOrigin.z;
        break;
    }

    case SITHCAMERA_CINEMATIC:
    {
        f32 px, py, pz;
#ifdef PC_PORT
        /* Cutscene COGs can set a cinematic camera with an invalid (-1 -> NULL) primary or
         * secondary focus thing; on N64 reading NULL reads RDRAM physical 0, on x86-64 it faults. */
        if (act == NULL || tgt == NULL) {
            break;
        }
#endif
        _sf.newPos.x = act->pos70.x;
        _sf.newPos.y = act->pos70.y;
        _sf.newPos.z = act->pos70.z;
        px = _sf.newPos.x + sithCamera_camInfo.vecPosOffset.x;
        py = _sf.newPos.y + sithCamera_camInfo.vecPosOffset.y;
        pz = _sf.newPos.z + sithCamera_camInfo.vecPosOffset.z;
        _sf.newPos.x = px;
        _sf.newPos.y = py;
        _sf.newPos.z = pz;
        _sf.lookTargetPos.x = tgt->pos70.x;
        _sf.lookTargetPos.y = tgt->pos70.y;
        _sf.lookTargetPos.z = tgt->pos70.z;
        if (pPlayerCtrl->bPosInterp != 0) {
            if (pPlayerCtrl->posInterpState == -1) {
                pPlayerCtrl->pos.x = px;
                pPlayerCtrl->pos.y = py;
                pPlayerCtrl->pos.z = pz;
                pPlayerCtrl->posInterpState = 0;
                pPlayerCtrl->secPosInterpDeltaTime = 0.0f;
            } else if (pPlayerCtrl->posInterpState == 1) {
                f32 t = pPlayerCtrl->secPosInterpDeltaTime + dt;
                blend_w = blend_time - t;
                pPlayerCtrl->secPosInterpDeltaTime = t;
                if (blend_w <= 0.0f) {
                    pPlayerCtrl->pos.x = px;
                    pPlayerCtrl->pos.y = py;
                    pPlayerCtrl->pos.z = pz;
                    pPlayerCtrl->posInterpState = 0;
                    pPlayerCtrl->secPosInterpDeltaTime = 0.0f;
                } else {
                    blend_w /= blend_time;
                    blend_dx = (px - pPlayerCtrl->pos.x) * blend_w;
                    blend_dy = (py - pPlayerCtrl->pos.y) * blend_w;
                    blend_dz = (pz - pPlayerCtrl->pos.z) * blend_w;
                    _sf.newPos.x = px - blend_dx;
                    _sf.newPos.y = py - blend_dy;
                    _sf.newPos.z = pz - blend_dz;
                }
            } else if (pPlayerCtrl->posInterpState == 0) {
                if ((px != pPlayerCtrl->pos.x) || (py != pPlayerCtrl->pos.y) || (pz != pPlayerCtrl->pos.z)) {
                    pPlayerCtrl->posInterpState = 1;
                    pPlayerCtrl->secPosInterpDeltaTime = 0.0f;
                    _sf.newPos.x = pPlayerCtrl->pos.x;
                    _sf.newPos.y = pPlayerCtrl->pos.y;
                    _sf.newPos.z = pPlayerCtrl->pos.z;
                } else {
                    pPlayerCtrl->pos.x = px;
                    pPlayerCtrl->pos.y = py;
                    pPlayerCtrl->pos.z = pz;
                    pPlayerCtrl->secPosInterpDeltaTime = 0.0f;
                }
            }
        } else {
            pPlayerCtrl->pos.x = px;
            pPlayerCtrl->pos.y = py;
            pPlayerCtrl->pos.z = pz;
        }

        {
            f32 vx, vy, vz;
            if (pPlayerCtrl->bLookInterp != 0) {
                if (pPlayerCtrl->lookInterpState == -1) {
                    pPlayerCtrl->lookInterpState = 0;
                    pPlayerCtrl->secLookInterpDeltaTime = 0.0f;
                    vx = _sf.lookTargetPos.x;
                    vy = _sf.lookTargetPos.y;
                    vz = _sf.lookTargetPos.z;
                    goto st80_v88;
                } else if (pPlayerCtrl->lookInterpState == 1) {
                    f32 t = pPlayerCtrl->secLookInterpDeltaTime + dt;
                    blend_w = blend_time - t;
                    pPlayerCtrl->secLookInterpDeltaTime = t;
                    if (blend_w <= 0.0f) {
                        pPlayerCtrl->lookInterpState = 0;
                        pPlayerCtrl->secLookInterpDeltaTime = 0.0f;
                        vx = _sf.lookTargetPos.x;
                        vy = _sf.lookTargetPos.y;
                        vz = _sf.lookTargetPos.z;
                        goto st80_v88;
                    } else {
                        blend_w /= blend_time;
                        vx = _sf.lookTargetPos.x - pPlayerCtrl->curLookInterp.x;
                        blend_dx = vx * blend_w;
                        blend_dy = (_sf.lookTargetPos.y - pPlayerCtrl->curLookInterp.y) * blend_w;
                        blend_dz = (_sf.lookTargetPos.z - pPlayerCtrl->curLookInterp.z) * blend_w;
                        _sf.lookTargetPos.x -= blend_dx;
                        _sf.lookTargetPos.y -= blend_dy;
                        _sf.lookTargetPos.z -= blend_dz;
                    }
                } else if (pPlayerCtrl->lookInterpState == 0) {
                    if ((_sf.lookTargetPos.x != pPlayerCtrl->curLookInterp.x) || (_sf.lookTargetPos.y != pPlayerCtrl->curLookInterp.y) || ((vy = _sf.lookTargetPos.z) != pPlayerCtrl->curLookInterp.z)) {
                        pPlayerCtrl->lookInterpState = 1;
                        pPlayerCtrl->secLookInterpDeltaTime = 0.0f;
                        _sf.lookTargetPos.x = pPlayerCtrl->curLookInterp.x;
                        _sf.lookTargetPos.y = pPlayerCtrl->curLookInterp.y;
                        _sf.lookTargetPos.z = pPlayerCtrl->curLookInterp.z;
                    } else {
                        pPlayerCtrl->curLookInterp.x = _sf.lookTargetPos.x;
                        pPlayerCtrl->curLookInterp.y = _sf.lookTargetPos.y;
                        pPlayerCtrl->curLookInterp.z = _sf.lookTargetPos.z;
                    }
                }
            } else {
                vx = _sf.lookTargetPos.x;
                vy = _sf.lookTargetPos.y;
                vz = _sf.lookTargetPos.z;
            st80_v88:
                pPlayerCtrl->curLookInterp.x = vx;
                pPlayerCtrl->curLookInterp.y = vy;
                pPlayerCtrl->curLookInterp.z = vz;
            }
        }

        matrix_build_from_origin_target(&pPlayerCtrl->orient, (rdVector3 *)&_sf.newPos, (rdVector3 *)&_sf.lookTargetPos, 0);
        rs3d_forward_then_zero_trio(&_sf.cutsceneShakeMtx, &sithCamera_camInfo.vecAngleOffset);
        math_scalar_util_3(&_sf.cutsceneShakeMtx, &pPlayerCtrl->orient, &pPlayerCtrl->orient);
        matrix34_orthonormalize(&pPlayerCtrl->orient);
        if ((act->pos70.x != pPlayerCtrl->orient.pos.x) || (act->pos70.y != pPlayerCtrl->orient.pos.y) || (act->pos70.z != pPlayerCtrl->orient.pos.z)) {
            pPlayerCtrl->pSector = (void *)sithCollision_FindSectorInRadius(F5_PTR(u32, act->pInSector), &act->pos70, &pPlayerCtrl->orient.pos, 0.02f, 0x2200);
        } else {
            pPlayerCtrl->pSector = F5_PTR(u32, act->pInSector);
        }
        pPlayerCtrl->focusPos.x = _sf.lookTargetPos.x;
        pPlayerCtrl->focusPos.y = _sf.lookTargetPos.y;
        pPlayerCtrl->focusPos.z = _sf.lookTargetPos.z;
        break;
    }

    case SITHCAMERA_UNUSED_2:
        break;
    default:
        break;
    }

    pPlayerCtrl->lookPos.x = pPlayerCtrl->orient.pos.x;
    pPlayerCtrl->lookPos.y = pPlayerCtrl->orient.pos.y;
    pPlayerCtrl->lookPos.z = pPlayerCtrl->orient.pos.z;
    rot_matrix_to_euler_extract(&pPlayerCtrl->orient, &pPlayerCtrl->lookPYR);
    pPlayerCtrl->hdlC8 = (u32)(pPlayerCtrl->pSector);

#define DAMP_ZERO(field, step) { \
    if ((field) > 0.0f) { \
        f32 _v = (field) - (step); \
        if (!(_v > 0.0f)) _v = 0.0f; \
        (field) = _v; \
    } else if ((field) < 0.0f) { \
        f32 _v = (field) + (step); \
        if (!(_v < 0.0f)) _v = 0.0f; \
        (field) = _v; \
    } \
}

    {
        rdVector3 *v0 = &sithCamera_camInfo.vecPosOffset;
        rdVector3 *v1 = &sithCamera_camInfo.vecAngleOffset;
        DAMP_ZERO(v0->x, damp_step);
        DAMP_ZERO(v0->y, damp_step);
        DAMP_ZERO(v0->z, damp_step);
        DAMP_ZERO(v1->x, rot_step);
        DAMP_ZERO(v1->y, rot_step);
        DAMP_ZERO(v1->z, rot_step);
    }

    if ((sithCamera_camInfo.vecPosOffset.x != 0.0f) || (sithCamera_camInfo.vecPosOffset.y != 0.0f) || (sithCamera_camInfo.vecPosOffset.z != 0.0f) ||
        (sithCamera_camInfo.vecAngleOffset.x != 0.0f) || (sithCamera_camInfo.vecAngleOffset.y != 0.0f) || (sithCamera_camInfo.vecAngleOffset.z != 0.0f)) {
        if (sithTime_curFrame & 0xF) {
            track_idx_stream_acquire_gate(3, 1.0f);
        }
    }
}
/* --- member 2: sithCollision_FindSectorInRadius --- */

F5_RET_ABI(void *, s32) sithCollision_FindSectorInRadius(s32 startSectorWord, F5Vec3f *pStartPos, F5Vec3f *pEndPos, f32 unusedRadiusArg, s32 collisionFlagsWord) {
    F5Vec3f dirVec;
    
    s32 ret;
    SithCollHitResultSlot *slot;

    dirVec.x = pEndPos->x - pStartPos->x;
    dirVec.y = pEndPos->y - pStartPos->y;
    dirVec.z = pEndPos->z - pStartPos->z;
    sithCollision_SearchForCollisions(startSectorWord, 0, pStartPos, &dirVec, vec3_normalize(&dirVec), 0.014f, collisionFlagsWord | 0x800);
    ret = startSectorWord;
    while ((slot = (SithCollHitResultSlot *)sithCollision_PopStack()) != NULL) {
        u8 fl = (u8)slot->coll_kind_byte_arg;
        if (fl & 0x20) {
            ret = ((WpCtx *)F5_PTR_GET(wp_ctx_ptr, s8))->sectors + ((F5_U32_HI16(&slot->packed_sector_surf) & 0xFFF) << 6);
        } else if (fl & 1) {
            f32 t = slot->hit_dist_float;
            if (t != 0.0f) {
                SithThing *obj = F5_PTR_LOAD(&slot->pThingCollided, SithThing);
                u8 kind = obj->type;
                if (kind != 5) {
                    if (kind != 9) {
                        if (kind != 3) {
                            if ((void *)obj != F5_PTR_IDX_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(void)), 0, void)) {
                                pEndPos->x = pStartPos->x + dirVec.x * t;
                                pEndPos->y = pStartPos->y + dirVec.y * slot->hit_dist_float;
                                pEndPos->z = pStartPos->z + dirVec.z * slot->hit_dist_float;
                                sithCollision_bFoundHit = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    rs3d_draw_slot_idx -= 1;
    return F5_RET_ABI(F5_PTR(void, ret), ret);
}

/* --- member 3: sithCamera_RenderScene --- */
void sithCamera_RenderScene(void *camMatrixPtrArg) {
    u8 orient_mtx[64];
    void *pSrcOrient;
    f32 fovDeg;
    f32 r;
    WpCtx *wp;

    if (g_sithCamera_bUseRigCamera != 0) {
        if (((SithTexRenderCtx *)g_sithRender_pTexCtx)->b_skip_rig == 0 && sithCamera_bCutsceneCamActive == 0) {
            rig_pose_update_chain((SithCutsceneCamState *)sithCamera_pCutsceneCameraState, camMatrixPtrArg);
        }
        pSrcOrient = ((SithCutsceneCamState *)sithCamera_pCutsceneCameraState)->orient;
    } else {
        matrix_axis_permute_scale(camMatrixPtrArg, &F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock)->orient, orient_mtx);
        sine_osc_anim_step((u8 *)F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock) + 0x150, orient_mtx);
        pSrcOrient = orient_mtx;
    }
    mtx_inverse_3x3_rebuild(camMatrixPtrArg, pSrcOrient);
    if (g_sithCamera_bUseRigCamera == 0) {
        fovDeg = F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock)->fovDeg * 0.95555556f;
    } else {
        fovDeg = 86.0f;
    }
    r = coldtbl_ratio_scale_f32(fovDeg);
    wp = F5_PTR_LOAD((&wp_ctx_ptr), WpCtx);
    ((WpViewCtx *)camMatrixPtrArg)->aspect_ratio = r;
    ((WpViewCtx *)camMatrixPtrArg)->near_z = (3.5f / wp->v_z) * F5_INV_FX8_F;
    sithRender_Draw(wp);
}

/* --- member 4: sithCamera_ResetAllCameras --- */

void sithCamera_ResetAllCameras(void) {
    s32 *secondCameraRecordPtr;
    s32 curActorHandle;

    sithCamera_camInfo.active = 0;
    player_ctrl_ptr = 0;
    curActorHandle = *(F5_PTR_LOAD((&cur_actor_ptr), s32));
    sithCamera_camInfo.flags &= ~1;
    sithCamera_SetCameraFocus(&player_camera_records_base, curActorHandle, 0, (F5_PTR_LOAD((&cur_actor_ptr), s32)));
    secondCameraRecordPtr = (s32 *)&player_camera_records_base - 0x953;
    sithCamera_SetCameraFocus(secondCameraRecordPtr, curActorHandle, 0);
    sithCamera_SetCameraFocus((s32 *)&player_camera_records_base - 0x7FE, curActorHandle, 0);
    sithCamera_SetCameraFocus((s32 *)&player_camera_records_base - 0x6A9, curActorHandle, curActorHandle);
    sithCamera_SetCameraFocus((s32 *)&player_camera_records_base - 0x3FF, curActorHandle, curActorHandle);
    sithCamera_SetCameraFocus((s32 *)&player_camera_records_base - 0x2AA, curActorHandle, curActorHandle);
    sithCamera_SetCameraFocus((s32 *)&player_camera_records_base - 0x155, curActorHandle, curActorHandle);
    sithCamera_SetCurrentCamera(&player_camera_records_base);
    ((SithPlayerControlBlock *)(secondCameraRecordPtr + 0x953))->followFlags = 0;
}

/* --- member 5: sithCamera_SetCurrentCamera --- */


void sithCamera_SetCurrentCamera(SithPlayerControlBlock *pCtrlObj) {
    SithVec3Padded pushDirVecHolder;
    u8 rotMatBuf[0x40];

    switch (pCtrlObj->mode) {
    case SITHCAMERA_INTERNAL:
        break;
    case SITHCAMERA_IDLE:
#ifdef PC_PORT
        /* On N64 reading NULL pPrimaryFocusThing silently reads RDRAM physical 0; on x86-64 it faults. */
        if ((F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock))->pPrimaryFocusThing == 0) {
            break;
        }
#endif
        c_memcpy(((u8 *)(&ctrl_state_word_dst_buffer)), (u8 *)&F5_PTR(SithThing, (F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock))->pPrimaryFocusThing)->orient.rvec.x, 0x30);
        pushDirVecHolder.x = pushDirVecHolder.z = 0.0f;
        pushDirVecHolder.y = -45.0f;
        rs3d_forward_then_zero_trio(rotMatBuf, ((rdVector3 *)&pushDirVecHolder.x));
        math_scalar_util_3(rotMatBuf, ((u8 *)(&ctrl_state_word_dst_buffer)), ((u8 *)(&ctrl_state_word_dst_buffer)));
        break;
    case SITHCAMERA_CLOSE_FOLLOW:
        return;
    case SITHCAMERA_FOLLOW:
        if (ctrl_state_active_latch_b != 0) {
            sithCamera_RestoreDefaultCamera();
        }
        pCtrlObj->yawSettleTimer = 0;
        pCtrlObj->p_player_ctrl_flt = 0;
        pCtrlObj->p_ctrl_obj_flt = 0.078f;
        pCtrlObj->camDistScale = 1.0f;
        break;
    }

    {
        s32 modeAfter = pCtrlObj->mode;
        F5_PTR_STORE((&player_ctrl_ptr), SithPlayerControlBlock, pCtrlObj);
        sithCamera_camInfo.active = 1;
        if ((modeAfter != 0x200) && (ctrl_state_active_latch_b == 0)) {
            ctrl_state_active_latch_b = 1;
        }
    }
    sithCamera_Update(pCtrlObj);
}
/* --- member 6: sithCamera_RestoreExtCamera --- */

void sithCamera_RestoreExtCamera(void) {
    if (ctrl_state_active_latch_b != 0) {
        if (sithCamera_bResetLerp == 0) {
            sithCamera_RestoreDefaultCamera();
            return;
        }
    }
    sithCamera_bUpdateCameraOffset = 0;
    sithCamera_vecExtCameraDefaultOffset.x = camera_default_look_target_vec3.x;
    sithCamera_vecExtCameraDefaultOffset.y = camera_default_look_target_vec3.y;
    sithCamera_vecExtCameraDefaultOffset.z = camera_default_look_target_vec3.z;
    sithCamera_vecExtCameraPrevLookOffset.x = sithCamera_vecExtCameraLookOffset.x;
    sithCamera_vecExtCameraPrevLookOffset.y = sithCamera_vecExtCameraLookOffset.y;
    sithCamera_vecExtCameraPrevLookOffset.z = sithCamera_vecExtCameraLookOffset.z;
    sithCamera_secLookOffsetTranslateDelta = 0.5f;
    sithCamera_vecExtCameraLookOffset.x = sithCamera_vecExtCameraDefaultLookOffset.x;
    sithCamera_vecExtCameraLookOffset.y = sithCamera_vecExtCameraDefaultLookOffset.y;
    sithCamera_vecExtCameraLookOffset.z = sithCamera_vecExtCameraDefaultLookOffset.z;
    if (sith_camera_startup_flag == 0) {
        sithCamera_bExtCameraLookMode = 0;
    }
}

/* --- member 7: sithCamera_SetLookTarget --- */
void sithCamera_SetLookTarget(f32 *lookVecFloats, u32 modeValueWord) {
    SithPlayerControlBlock *p = F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock);
    p->lookVec.x = lookVecFloats[0];
    p->lookVec.y = lookVecFloats[1];
    p->lookVec.z = lookVecFloats[2];
    p->followFlags |= SITHCAMERA_FOLLOW_CUSTOM_LOOK_ACTIVE | modeValueWord;
    switch (modeValueWord) {
    case SITHCAMERA_FOLLOW_PATH_AVOID:
        p->yawSpeedMax = 280.0f;
        break;
    case SITHCAMERA_FOLLOW_TARGETLOCK:
        p->yawSpeedMax = 460.0f;
        break;
    case SITHCAMERA_FOLLOW_FREELOOK:
        p->yawSpeedMax = 560.0f;
        break;
    case SITHCAMERA_FOLLOW_ACTOR_AUTO:
        p->yawSpeedMax = 90.0f;
        break;
    case SITHCAMERA_FOLLOW_CLIMB_1M:
        p->yawSpeedMax = 180.0f;
        break;
    case SITHCAMERA_FOLLOW_CLIMB_2M:
        p->yawSpeedMax = 60.0f;
        break;
    case SITHCAMERA_FOLLOW_CLIMB_ALIGN:
        p->yawSpeedMax = 120.0f;
        break;
    case SITHCAMERA_FOLLOW_TURN_ALIGN:
        p->yawSpeedMax = 180.0f;
        break;
    case SITHCAMERA_FOLLOW_PRESET_DIR:
        p->yawSpeedMax = 70.0f;
        break;
    }
    F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock)->yawAccel = F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock)->yawSpeedMax / 20.0f;
}

/* --- member 8: sithCamera_SetExtCameraLookOffset --- */
void sithCamera_SetExtCameraLookOffset(f32 *lookTargetPos) {
    s32 ctrl_state;
    s32 dispatch_tok;

    dispatch_tok = 0;
    ctrl_state = *(F5_PTR_LOAD((&player_ctrl_ptr), s32));
    if (ctrl_state == 0x200) {
        dispatch_tok = sithCamera_InitExternalCameraSlot();
        goto update_look_offset;
    }
    if (ctrl_state == 4) {
update_look_offset:
        if (sithCamera_vecExtCameraLookOffset.x == lookTargetPos[0]) {
            if (sithCamera_vecExtCameraLookOffset.y == lookTargetPos[1]) {
                if (sithCamera_vecExtCameraLookOffset.z != lookTargetPos[2]) {
                    goto apply_look_offset;
                }
            } else {
                goto apply_look_offset;
            }
        } else {
apply_look_offset:
            sithCamera_vecExtCameraPrevLookOffset.x = sithCamera_vecExtCameraLookOffset.x;
            sithCamera_vecExtCameraPrevLookOffset.y = sithCamera_vecExtCameraLookOffset.y;
            sithCamera_vecExtCameraPrevLookOffset.z = sithCamera_vecExtCameraLookOffset.z;
            sithCamera_secLookOffsetTranslateDelta = 0.5f;
            sithCamera_vecExtCameraLookOffset.x = lookTargetPos[0];
            sithCamera_vecExtCameraLookOffset.y = lookTargetPos[1];
            sithCamera_vecExtCameraLookOffset.z = lookTargetPos[2];
        }
        if (dispatch_tok != 0) {
            sithCamera_SetCurrentCamera(((u32)dispatch_tok));
        }
    }
}

/* --- member 9: sithCamera_InitExternalCameraSlot --- */


SithCameraCtrlSlot *sithCamera_InitExternalCameraSlot(void) {
    SithCameraCtrlSlot *cameraCtrlSlot = &camera_control_slot_table[1];
    SithThing *sub;

    cameraCtrlSlot->init_pos_vec.x = camera_control_slot_table[7].init_pos_vec.x;
    cameraCtrlSlot->init_pos_vec.y = camera_control_slot_table[7].init_pos_vec.y;
    cameraCtrlSlot->init_pos_vec.z = camera_control_slot_table[7].init_pos_vec.z;
    cameraCtrlSlot->camera_slot_base_ptr_f5_vec3f.x = cameraCtrlSlot->init_pos_vec.x;
    cameraCtrlSlot->camera_slot_base_ptr_f5_vec3f.y = cameraCtrlSlot->init_pos_vec.y;
    cameraCtrlSlot->camera_slot_base_ptr_f5_vec3f.z = cameraCtrlSlot->init_pos_vec.z;
    sub = F5_PTR(SithThing, (F5_PTR_LOAD((&player_ctrl_ptr), SithPlayerControlBlock))->pPrimaryFocusThing);
    cameraCtrlSlot->lat_w_40078da_x.x = sub->pos.x;
    cameraCtrlSlot->lat_w_40078da_x.y = sub->pos.y;
    cameraCtrlSlot->lat_w_40078da_x.z = sub->pos.z;
    cameraCtrlSlot->focus_interp_state = 0;
    cameraCtrlSlot->pos_interp_state = 0;
    sithCamera_vecExtCameraDefaultOffset.x = camera_default_look_target_vec3.x;
    sithCamera_vecExtCameraDefaultOffset.y = camera_default_look_target_vec3.y;
    sithCamera_vecExtCameraDefaultOffset.z = camera_default_look_target_vec3.z;
    sithCamera_vecExtCameraLookOffset.x = def_plane_org_x.x;
    sithCamera_vecExtCameraLookOffset.y = def_plane_org_x.y;
    sithCamera_vecExtCameraLookOffset.z = def_plane_org_x.z;
    sithCamera_secLookOffsetTranslateDelta = 0.0f;
    sithCamera_camSpot.x = cameraCtrlSlot->init_pos_vec.x;
    sithCamera_camSpot.y = cameraCtrlSlot->init_pos_vec.y;
    sithCamera_camSpot.z = cameraCtrlSlot->init_pos_vec.z;
    sithCamera_camLookSpot.x = cameraCtrlSlot->lat_w_40078da_x.x;
    sithCamera_camLookSpot.y = cameraCtrlSlot->lat_w_40078da_x.y;
    sithCamera_camLookSpot.z = cameraCtrlSlot->lat_w_40078da_x.z;
    ctrl_state_active_latch_b = 1;
    return cameraCtrlSlot;
}
/* --- member 10: sithCamera_EnterFirstPerson --- */
/* retail_fp_rodata constants (from retail ROM):
 *   f32 g_sithCamera_radToDeg @ 0x410b7ce0 = 57.29578f (0x42652ee1) [$at]
 *   f32 g_sithCamera_recenterDelayDefault @ 0x410b7ce4 = 1.5f (0x3fc00000) [$at]
 */

void sithCamera_EnterFirstPerson(void) {
    f32 yawRadValCls;
    SithPlayerControlBlock *playerCtrlPtrLocal;

    playerCtrlPtrLocal = F5_PTR(SithPlayerControlBlock, player_ctrl_ptr);
    if (playerCtrlPtrLocal != &player_camera_records_base.b) {
        player_camera_records_base.b.smoothCamPos.x = playerCtrlPtrLocal->focusPos.x;
        player_camera_records_base.b.smoothCamPos.y = playerCtrlPtrLocal->focusPos.y;
        player_camera_records_base.b.smoothCamPos.z = playerCtrlPtrLocal->focusPos.z;
        player_camera_records_base.b.smoothFocusPos.x = playerCtrlPtrLocal->focusPos.x;
        player_camera_records_base.b.smoothFocusPos.y = playerCtrlPtrLocal->focusPos.y;
        player_camera_records_base.b.smoothFocusPos.z = playerCtrlPtrLocal->focusPos.z;
        yawRadValCls = math_scalar_util(playerCtrlPtrLocal->orient.r2[1]);
        player_camera_records_base.b.pitchDeg = (f32) (yawRadValCls * F5_RAD2DEG_F);
        player_camera_records_base.b.yawTrackState = 0;
        sithCamera_vecFollowAnchor.x = player_camera_records_base.b.smoothCamPos.x;
        sithCamera_vecFollowAnchor.y = player_camera_records_base.b.smoothCamPos.y;
        sithCamera_vecFollowAnchor.z = player_camera_records_base.b.smoothCamPos.z;
        player_camera_records_base.b.lookPos.x = playerCtrlPtrLocal->pos.x;
        player_camera_records_base.b.lookPos.y = playerCtrlPtrLocal->pos.y;
        player_camera_records_base.b.lookPos.z = playerCtrlPtrLocal->pos.z;
        player_camera_records_base.b.followFlags |= 2;
        sithCamera_UpdateFollowAnchorMetrics(&player_camera_records_base.b.lookPos, &player_camera_records_base.b);
        player_camera_records_base.b.yawSettleTimer = 0;
        ctrl_state_active_latch_b = 0;
        sithCamera_SetCurrentCamera(&player_camera_records_base.b);
        sithCamera_recenterDelayTimer = 1.5f;
    }
    ctrl_state_active_latch_b = 0;
    sithCamera_bResetLerp = 0;
}
/* --- member 11: sithCamera_ApplyLookPosAndFOV --- */


void sithCamera_ApplyLookPosAndFOV(void *cameraCtrlPtr) {
    F5Vec3f lookVecLocal;
    
    s32 useActorLook;
    u8 ctrlModeByte;
    void *ctrlSubPtr;
    
    useActorLook = 0;
    ctrlSubPtr = F5_PTR(void, ((SithPlayerControlBlock *)cameraCtrlPtr)->pPrimaryFocusThing);
    if (sithCamera_followOffsetMode != 0) {
        if (sithCamera_followOffsetMode < 9) {
            lookVecLocal.x = camera_look_pos_mode_vec3[sithCamera_followOffsetMode - 1].x;
            lookVecLocal.y = camera_look_pos_mode_vec3[sithCamera_followOffsetMode - 1].y;
            lookVecLocal.z = camera_look_pos_mode_vec3[sithCamera_followOffsetMode - 1].z;
            sithCamera_SetLookTarget(&lookVecLocal, 0x200);
        } else {
            useActorLook = 1;
        }
    } else {
        ctrlModeByte = ((SithThing *)ctrlSubPtr)->moveStatusU.moveStatus;
        if (ctrlModeByte == 0x40 || ctrlModeByte == 3 || ctrlModeByte == 0xC || (((SithThing *)ctrlSubPtr)->flags3U.flags3_s & SITH_PF_VEHICLE_MASK)) {
            useActorLook = 1;
        }
    }
    if (useActorLook != 0) {
        lookVecLocal.x = ((SithThing *)ctrlSubPtr)->orient.rvec.y;
        lookVecLocal.y = ((SithThing *)ctrlSubPtr)->orient.lvec.y;
        lookVecLocal.z = ((SithThing *)ctrlSubPtr)->orient.uvec.y;
        sithCamera_SetLookTarget(&lookVecLocal, 0x10);
    }
}

/* --- member 12: sithCamera_SelectFollowOffset --- */


static __inline__ void sithCamera_CopyVec3(F5Vec3f *dst, F5Vec3f *src) {
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void sithCamera_SelectFollowOffset(SithPlayerControlBlock *thingPtr) {
    SithThing *actorSub;

    actorSub = F5_PTR(SithThing, thingPtr->pPrimaryFocusThing);
    if (sithCamera_bTargetLockMode != 0) {
        if (sithCamera_followOffsetMode >= 9) {
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecCamOffsetTargetLockFar);
        } else {
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecOffsetCamType40);
        }
    } else if (g_sithPlayerControls_climbProbeState != 0) {
        sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecCameraOffsetClimbDown);
    } else if (thingPtr->followFlags & SITHCAMERA_FOLLOW_FREELOOK) {
        sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecCamOffsetCrawl);
    } else if ((actorSub->moveStatusU.moveStatus == SITHPLAYERMOVE_SWIMIDLE) && (actorSub->flags3U.flags3_s & SITH_PF_ONWATERSURFACE)) {
        sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecCameraOffsetWeaponDrawn);
    } else if (sithCamera_bUnderwater != 0) {
        sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecCamOffsetUnderwater);
    } else if ((actorSub->flags3U.flags3_s & SITH_PF_JEEP) && (actorSub->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_BOARDING)) {
        sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecCameraOffsetJeep);
    } else {
        switch (actorSub->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_CRAWL_STILL:
        case SITHPLAYERMOVE_STAND_TO_CRAWL:
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &camera_follow_offset_select_vec3);
            break;
        case SITHPLAYERMOVE_CLIMBING_UP:
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &camera_follow_offset_select_vec3_first);
            break;
        case SITHPLAYERMOVE_CLIMBING_DOWN:
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecCameraOffsetClimbDown);
            break;
        case SITHPLAYERMOVE_CLIMBIDLE:
        case SITHPLAYERMOVE_CLIMBING_LEFT:
        case SITHPLAYERMOVE_CLIMBING_RIGHT:
        case SITHPLAYERMOVE_CLIMB_DOWN_TO_MOUNT:
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &camera_follow_offset_select_vec3_third);
            break;
        case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &camera_follow_offset_select_vec3_fourth);
            break;
        case SITHPLAYERMOVE_SLIDEDOWNBACK:
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &camera_follow_offset_select_vec3_fifth);
            break;
        case SITHPLAYERMOVE_JUMPROLLBACK:
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &camera_follow_offset_select_vec3_second);
            break;
        default:
            sithCamera_CopyVec3(&sithCamera_vecExtCameraOffset, &sithCamera_vecOffsetCamType40);
            break;
        }
    }
    if (thingPtr->lookAwayTimer != 0.0f) {
        sithCamera_vecExtCameraOffset.y *= 1.8f;
    }
}

/* --- member 13: sithCamera_UpdateFollowMode --- */
void sithCamera_UpdateFollowMode(void *followThingPtr) {
    u32 targetModeWord;
    void *targetThingPtr;
    s32 val;

    targetThingPtr = F5_PTR(void, ((SithPlayerControlBlock *)followThingPtr)->pPrimaryFocusThing);
    if (sithCamera_bUnderwater != 0 || (((SithPlayerControlBlock *)followThingPtr)->followFlags & (SITHCAMERA_FOLLOW_FREELOOK | SITHCAMERA_FOLLOW_TARGETLOCK))) {
        sithCamera_followOffsetMode = 0;
    } else if (((SithThing *)targetThingPtr)->attachFlags & (SITH_ATTACH_SURFACE | SITH_ATTACH_CLIMBSURFACE)) {
        targetModeWord = F5_PTR(WorldSurfaceRec, F5_PTR_LOAD((&wp_ctx_ptr), WpCtx)->surfaces)[((SithThing *)targetThingPtr)->surfIdxU.surfIdx].flags;
        sithCamera_followOffsetMode = ((u32)(targetModeWord & 0x60) >> 5) | ((targetModeWord >> 0x18) & 0xC);
    } else {
        sithCamera_followOffsetMode = ((SithPlayerControlBlock *)followThingPtr)->followOffsetMode;
    }
    val = sithCamera_followOffsetMode;
    ((SithPlayerControlBlock *)followThingPtr)->followOffsetMode = val;
    if (val != 0) {
        ((SithPlayerControlBlock *)followThingPtr)->lookAwayTimer = 1.0f;
    }
}

/* --- member 14: sithCamera_UpdateFollowPath --- */


void sithCamera_UpdateFollowPath(SithPlayerControlBlock *pCamCtrl)
{
  f32 pathStepMtx[16];
  s32 val;
  f32 dist;
  f32 dx;
  f32 dy;
  void *a0p;
  u32 flags;
  val = 0;
  sithCamera_recenterDelayTimer -= frame_dt;
  if (sithCamera_recenterDelayTimer < 0.0f)
  {
    sithCamera_recenterDelayTimer = 0.0f;
  }
  if (((pCamCtrl->lookPos.z - pCamCtrl->smoothCamPos.z) < 0.085f) && ((pCamCtrl->smoothCamPos.z - pCamCtrl->lookPos.z) < 0.085f))
  {
    pCamCtrl->followFlags &= ~SITHCAMERA_FOLLOW_FORCE_DIST_UPDATE;
  }
  if ((((SithThing *)*(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(u8))))->curWeaponID) != 0)
  {
    pCamCtrl->followFlags |= SITHCAMERA_FOLLOW_FORCE_DIST_UPDATE;
  }
  dx = pCamCtrl->smoothCamPos.x - pCamCtrl->lookPos.x;
  dy = pCamCtrl->smoothCamPos.y - pCamCtrl->lookPos.y;
  if (sqrtf((dx * dx) + (dy * dy)) > 0.5f)
  {
    pCamCtrl->followFlags |= SITHCAMERA_FOLLOW_FORCE_DIST_UPDATE;
  }
  a0p = F5_PTR(void, pCamCtrl->pPrimaryFocusThing);
  if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 3)
  {
    sithCamera_recenterDelayTimer = 1.5f;
  }
  if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 0xC)
  {
    sithCamera_recenterDelayTimer = 1.5f;
  }
  if (((u32)pCamCtrl->followFlags) & 0x4000)
  {
    pCamCtrl->followFlags |= SITHCAMERA_FOLLOW_FORCE_DIST_UPDATE;
    pCamCtrl->p_player_ctrl_flt = 0;
    pCamCtrl->yawSettleTimer = 3.0f;
    if ((sithCamera_CheckLineOfSight(sithCamera_pFollowAnchorSector, &sithCamera_vecFollowAnchor, &camera_cinematic_path_points[sithCamera_numPathPoints]) == 0) && (sithCamera_FindClearPathPoint(pCamCtrl) == 0))
    {
      sithCamera_TestCandidateOffset(pCamCtrl->curPitch, pCamCtrl->curYaw, pCamCtrl->smoothDist, pathStepMtx);
      pCamCtrl->followFlags &= ~SITHCAMERA_FOLLOW_PATH_AVOID;
    }
    if (((u32)pCamCtrl->followFlags) & 0x4000)
    {
      sithCamera_pathMoveSpeed += frame_dt * 1.4f;
      if (sithCamera_pathMoveSpeed > 0.75f)
      {
        sithCamera_pathMoveSpeed = 0.75f;
      }
      lerp_factor_f += (frame_dt * sithCamera_pathMoveSpeed) * camera_look_lerp_rate;
      while (lerp_factor_f > 1.0f)
      {
        lerp_factor_f -= 1.0f;
        if (((u32) region_rec_index_w) < ((u32) (sithCamera_numPathPoints - 1)))
        {
          F5Vec3f *bc0 = &camera_home_point_vec3;
          s32 idx = region_rec_index_w;
          f32 cx = camera_cinematic_path_points_first[idx].x;
          s32 nxt = idx + 1;
          f32 vx = cx - camera_cinematic_path_points_first[nxt].x;
          f32 cy = camera_cinematic_path_points_first[idx].y;
          f32 vy = cy - camera_cinematic_path_points_first[nxt].y;
          f32 cz = camera_cinematic_path_points_first[idx].z;
          f32 vz = cz - camera_cinematic_path_points_first[nxt].z;
          f32 inv = 1.0f / sqrtf(((vx * vx) + (vy * vy)) + (vz * vz));
          region_rec_index_w = nxt;
          bc0->x = cx;
          bc0->y = cy;
          bc0->z = cz;
          camera_look_lerp_rate = inv;
        }
        else
        {
          sithCamera_numPathPoints = 0;
          pCamCtrl->followFlags &= ~SITHCAMERA_FOLLOW_PATH_AVOID;
          sithCamera_UpdateFollowAnchorMetrics(&camera_cinematic_current_point_vec3, pCamCtrl);
          lerp_factor_f = 1.0f;
        }
      }

      {
        s32 idx = region_rec_index_w;
        camera_cinematic_current_point_vec3.x = camera_home_point_vec3.x + ((camera_cinematic_path_points_first[idx].x - camera_home_point_vec3.x) * lerp_factor_f);
        camera_cinematic_current_point_vec3.y = camera_home_point_vec3.y + ((camera_cinematic_path_points_first[idx].y - camera_home_point_vec3.y) * lerp_factor_f);
        camera_cinematic_current_point_vec3.z = camera_home_point_vec3.z + ((camera_cinematic_path_points_first[idx].z - camera_home_point_vec3.z) * lerp_factor_f);
        sithCamera_raycastClipResult = sithCollision_CheckPathClear(camera_cinematic_cmd_handle_array[idx], &camera_cinematic_path_points_first[idx], &camera_cinematic_current_point_vec3, 0.0f, 0);
      }
      if (sithCamera_CheckLineOfSight(sithCamera_pFollowAnchorSector, &sithCamera_vecFollowAnchor, &camera_cinematic_current_point_vec3) != 0)
      {
        sithCamera_numPathPoints = 0;
        pCamCtrl->followFlags &= ~SITHCAMERA_FOLLOW_PATH_AVOID;
        sithCamera_UpdateFollowAnchorMetrics(&camera_cinematic_current_point_vec3, pCamCtrl);
      }
      sithCamera_vecSmoothFocusPos.x = pCamCtrl->smoothCamPos.x;
      sithCamera_vecSmoothFocusPos.y = pCamCtrl->smoothCamPos.y;
      sithCamera_vecSmoothFocusPos.z = pCamCtrl->smoothCamPos.z;
    }
  }
  else
  {
    s32 step_ok = sithCamera_TestCandidateOffset(pCamCtrl->curPitch, pCamCtrl->curYaw, pCamCtrl->smoothDist, pathStepMtx);
    dist = g_sithCollision_lastProbeDist;
    if ((step_ok == 0) && (!(input_held_buttons(0) & Z_TRIG)))
    {
      flags = ((u32)pCamCtrl->followFlags);
      if (((!(flags & 0x8000)) && (sithCamera_bTargetLockActive == 0)) && (!(flags & 2)))
      {
        flags |= 0x400;
        pCamCtrl->followFlags = flags;
        if (F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(SithThing)), SithThing)->attachFlags & SITH_ATTACH_THINGFACE)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        a0p = F5_PTR(void, pCamCtrl->pPrimaryFocusThing);
        if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 0x1A)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 0x16)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 0x17)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 0x18)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 0x19)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 9)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        if ((((SithThing *)a0p)->moveStatusU.moveStatus) == 0xF)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        if ((*((s32 *) a0p)) & 0x202)
        {
          sithCamera_recenterDelayTimer = 1.5f;
        }
        if (flags & 0x800)
        {
          sithCamera_recenterDelayTimer = 0.1f;
        }
        if (sithCamera_recenterDelayTimer == 0.0f)
        {
          sithCamera_bRecenterPending = 0;
          if (sithCamera_CheckLineOfSight(sithCamera_pFollowAnchorSector, &sithCamera_vecFollowAnchor, ((rdVector3 *)&pCamCtrl->lookPos)) == 0)
          {
            f32 x0;
            f32 y0;
            f32 z0;
            f32 x1;
            f32 y1;
            f32 z1;
            f32 ddx;
            f32 ddy;
            f32 ddz;
            f32 inv;
            f32 spd;
            f32 t;
            sithCamera_numPathPoints = 0;
            region_rec_index_w = 0;
            pCamCtrl->followFlags |= SITHCAMERA_FOLLOW_PATH_AVOID;
            sithCamera_FindClearPathPoint(pCamCtrl);
            x0 = pCamCtrl->lookPos.x;
            x1 = camera_cinematic_path_points_first[region_rec_index_w].x;
            camera_home_point_vec3.x = x0;
            ddx = x0 - x1;
            y0 = pCamCtrl->lookPos.y;
            y1 = camera_cinematic_path_points_first[region_rec_index_w].y;
            camera_home_point_vec3.y = y0;
            ddy = y0 - y1;
            z0 = pCamCtrl->lookPos.z;
            z1 = camera_cinematic_path_points_first[region_rec_index_w].z;
            ddz = z0 - z1;
            inv = 1.0f / sqrtf(((ddx * ddx) + (ddy * ddy)) + (ddz * ddz));
            spd = frame_dt * 1.4f;
            t = (frame_dt * spd) * inv;
            camera_home_point_vec3.z = z0;
            sithCamera_pathMoveSpeed = spd;
            camera_look_lerp_rate = inv;
            lerp_factor_f = t;
            if (t >= 1.0f)
            {
              camera_cinematic_current_point_vec3.x = x1;
              camera_cinematic_current_point_vec3.y = y1;
              camera_cinematic_current_point_vec3.z = z1;
              sithCamera_numPathPoints = 0;
              pCamCtrl->followFlags &= ~SITHCAMERA_FOLLOW_PATH_AVOID;
              sithCamera_UpdateFollowAnchorMetrics(&camera_cinematic_current_point_vec3, pCamCtrl);
            }
            else
            {
              camera_cinematic_current_point_vec3.x = x0 + ((x1 - x0) * t);
              camera_cinematic_current_point_vec3.y = y0 + ((y1 - y0) * t);
              camera_cinematic_current_point_vec3.z = z0 + ((z1 - z0) * t);
            }
            sithCamera_raycastClipResult = sithCollision_CheckPathClear(camera_cinematic_cmd_handle_array[region_rec_index_w], &camera_cinematic_path_points_first[region_rec_index_w], &camera_cinematic_current_point_vec3, 0.02f, 0);
          }
          else
            if (!(((u32)pCamCtrl->followFlags) & 0x2000))
          {
            if (dist < region_dist_f)
            {
              camera_cinematic_current_point_vec3.x = pCamCtrl->lookPos.x;
              camera_cinematic_current_point_vec3.y = pCamCtrl->lookPos.y;
              camera_cinematic_current_point_vec3.z = pCamCtrl->lookPos.z;
              val = 1;
              dist = region_dist_f;
              sithCamera_raycastClipResult = ((s32)pCamCtrl->hdlC8);
            }
          }
          else
          {
            val = 1;
          }
        }
        else
        {
          if (sithCamera_bRecenterPending != 0)
          {
            val = 1;
          }
          sithCamera_bRecenterPending = 1;
        }
      }
    }
    region_dist_f = dist;
    pCamCtrl->followFlags &= ~SITHCAMERA_FOLLOW_RESTORE_SNAP;
    if ((((u32)pCamCtrl->followFlags) & 0x400) && (val == 0))
    {
      camera_cinematic_current_point_vec3.x = pCamCtrl->lookPos.x;
      camera_cinematic_current_point_vec3.y = pCamCtrl->lookPos.y;
      camera_cinematic_current_point_vec3.z = pCamCtrl->lookPos.z;
      sithCamera_raycastClipResult = ((s32)pCamCtrl->hdlC8);
      sithCamera_UpdateFollowAnchorMetrics(&camera_cinematic_current_point_vec3, pCamCtrl);
      pCamCtrl->followFlags &= ~SITHCAMERA_FOLLOW_OBSTRUCTED;
    }
    sithCamera_vecSmoothFocusPos.x = pCamCtrl->smoothCamPos.x;

    sithCamera_vecSmoothFocusPos.y = pCamCtrl->smoothCamPos.y;
    sithCamera_vecSmoothFocusPos.z = pCamCtrl->smoothCamPos.z;
  }
  pCamCtrl->lookPos.x = camera_cinematic_current_point_vec3.x;
  pCamCtrl->lookPos.y = camera_cinematic_current_point_vec3.y;
  pCamCtrl->lookPos.z = camera_cinematic_current_point_vec3.z;
  pCamCtrl->pSector = sithCamera_raycastClipResult;
  camera_cinematic_target_point_vec3.x = sithCamera_vecFollowAnchor.x;
  camera_cinematic_target_point_vec3.y = sithCamera_vecFollowAnchor.y;
  camera_cinematic_target_point_vec3.z = sithCamera_vecFollowAnchor.z;
  camera_cinematic_current_cmd_code = sithCamera_pFollowAnchorSector;
}
/* --- member 15: sithCamera_TestCandidateOffset --- */


s32 sithCamera_TestCandidateOffset(f32 pitchDegArg, f32 yawDegArg, f32 stepDistFArg, F5Vec3f *outTargetPosPtr) {
    f32 fwdVecArr[16];
    f32 neg2;
    f32 x, y, z;

    sithCamera_BuildForwardVector(fwdVecArr, pitchDegArg, -yawDegArg);
    neg2 = -stepDistFArg;
    x = sithCamera_vecFollowAnchor.x + fwdVecArr[0] * neg2;
    outTargetPosPtr->x = x;
    outTargetPosPtr->y = sithCamera_vecFollowAnchor.y + fwdVecArr[1] * neg2;
    outTargetPosPtr->z = sithCamera_vecFollowAnchor.z + fwdVecArr[2] * neg2;
    camera_cinematic_current_point_vec3.x = x;
    y = outTargetPosPtr->y;
    camera_cinematic_current_point_vec3.y = y;
    z = outTargetPosPtr->z;
    camera_cinematic_current_point_vec3.z = z;
    if (sithCamera_vecFollowAnchor.x != x || sithCamera_vecFollowAnchor.y != y || sithCamera_vecFollowAnchor.z != z) {
        sithCamera_raycastClipResult = sithCollision_CheckPathClear(sithCamera_pFollowAnchorSector, &sithCamera_vecFollowAnchor, &camera_cinematic_current_point_vec3, 0.02f, 0);
        return sithCollision_bFoundHit == 0;
    } else {
        sithCamera_raycastClipResult = sithCamera_pFollowAnchorSector;
        return 1;
    }
}

/* --- member 16: sithCamera_UpdateFollowAnchorMetrics --- */


void sithCamera_UpdateFollowAnchorMetrics(F5Vec3f *pPathPointVec, SithPlayerControlBlock *pCamPathPointObj) {
    f32 deltaFromRefVec[16];
    f32 len;
    f32 z;

    deltaFromRefVec[0] = pPathPointVec->x - sithCamera_vecFollowAnchor.x;
    deltaFromRefVec[1] = pPathPointVec->y - sithCamera_vecFollowAnchor.y;
    deltaFromRefVec[2] = pPathPointVec->z - sithCamera_vecFollowAnchor.z;
    len = vec3_length(deltaFromRefVec);
    pCamPathPointObj->prevDist = len;
    pCamPathPointObj->smoothDist = len;
    pCamPathPointObj->curYaw = math_scalar_util_1(deltaFromRefVec[0], deltaFromRefVec[1]) * F5_RAD2DEG_F + 180.0f;
    z = pCamPathPointObj->smoothCamPos.z + deltaFromRefVec[2];
    pCamPathPointObj->curPitch = 0;
    pCamPathPointObj->distBlendTime = 2.0f;
    pCamPathPointObj->smoothCamPos.z = z;
    if (sithCamera_bUnderwater != 0) {
        f32 dx = pPathPointVec->x - pCamPathPointObj->smoothCamPos.x;
        f32 dy = pPathPointVec->y - pCamPathPointObj->smoothCamPos.y;
        f32 dz = pPathPointVec->z - z;
        pCamPathPointObj->focusDist = sqrtf(dx * dx + dy * dy + dz * dz);
    } else {
        f32 dx = pPathPointVec->x - pCamPathPointObj->smoothCamPos.x;
        f32 dy = pPathPointVec->y - pCamPathPointObj->smoothCamPos.y;
        pCamPathPointObj->focusDist = sqrtf(dx * dx + dy * dy);
    }
}

/* --- member 17: sithCamera_FindClearPathPoint --- */
/* MATCHING TIER-1 C FUNCTION: sithCamera_FindClearPathPoint @ 0x41048434 (472 B, profile=gcc295_fpfix_o2_r4k_asn64) */

static __inline__ void sithCamera_CopyVec3Direct(F5Vec3f *dst, F5Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
s32 sithCamera_FindClearPathPoint(SithPlayerControlBlock *pPlayerCtrl)
{
  F5Vec3fPadded targetPos;
  F5Vec3fPadded lookPosCopy;
  F5Vec3f *v;
  f32 tmp;
  f32 tz;
  if (sithCamera_numPathPoints >= 0x10U)
  {
    return 0;
  }
  sithCamera_TestCandidateOffset(sithCamera_targetPitchDeg, sithCamera_targetYawDeg, pPlayerCtrl->smoothDist, ((F5Vec3f *)&targetPos));
  if ((sithCollision_bRaycastHit == 0) || ((tz = g_sithCollision_lastProbeDist) > 0.1f))
  {
    sithCamera_CopyVec3Direct(((F5Vec3f *)&lookPosCopy), ((F5Vec3f *)&pPlayerCtrl->lookPos));
    sithCollision_CheckPathClear(sithCamera_raycastClipResult, &camera_cinematic_current_point_vec3, ((F5Vec3f *)&lookPosCopy), 0.02f, 0);
    if (sithCollision_bRaycastHit == 0)
    {
      camera_cinematic_path_points_first[sithCamera_numPathPoints].x = camera_cinematic_current_point_vec3.x;
      camera_cinematic_path_points_first[sithCamera_numPathPoints].y = camera_cinematic_current_point_vec3.y;
      camera_cinematic_path_points_first[sithCamera_numPathPoints].z = camera_cinematic_current_point_vec3.z;
      camera_cinematic_cmd_handle_array[sithCamera_numPathPoints] = sithCamera_raycastClipResult;
      submit_record_append_table[sithCamera_numPathPoints] = 2;
      goto done;
    }
  }
  camera_cinematic_path_points_first[sithCamera_numPathPoints].x = camera_cinematic_target_point_vec3.x;
  camera_cinematic_path_points_first[sithCamera_numPathPoints].y = camera_cinematic_target_point_vec3.y;
  camera_cinematic_path_points_first[sithCamera_numPathPoints].z = camera_cinematic_target_point_vec3.z;
  camera_cinematic_cmd_handle_array[sithCamera_numPathPoints] = camera_cinematic_current_cmd_code;
  submit_record_append_table[sithCamera_numPathPoints] = 1;
  done:
  sithCamera_numPathPoints += 1;

  return 1;
}

/* --- member 18: sithCamera_NewEntry --- */


void sithCamera_NewEntry(void *pCamera, s32 cameraUnknown1Arg, s32 cameraTypeArg, f32 initField8Arg, f32 fovFloat, s32 pCanvasArg, s32 primaryFocusThingArg, s32 secondaryFocusThingArg) {
    f32 z = 0.0f;
    ((SithCameraCtrlSlot *)pCamera)->camera_flags = cameraUnknown1Arg;
    ((SithCameraCtrlSlot *)pCamera)->camera_type = cameraTypeArg;
    ((SithCameraCtrlSlot *)pCamera)->init_field_8 = initField8Arg;
    ((SithCameraCtrlSlot *)pCamera)->cur_target_id = -1;
    ((SithCameraCtrlSlot *)pCamera)->pos_interp_state = -1;
    ((SithCameraCtrlSlot *)pCamera)->b_look_interp = 0;
    ((SithCameraCtrlSlot *)pCamera)->b_pos_interp = 0;
    ((SithCameraCtrlSlot *)pCamera)->init_pos_vec.z = z;
    ((SithCameraCtrlSlot *)pCamera)->init_pos_vec.y = z;
    ((SithCameraCtrlSlot *)pCamera)->init_pos_vec.x = z;
    ((SithCameraCtrlSlot *)pCamera)->look_offset.z = z;
    ((SithCameraCtrlSlot *)pCamera)->look_offset.y = z;
    ((SithCameraCtrlSlot *)pCamera)->look_offset.x = z;
    ((SithCameraCtrlSlot *)pCamera)->p_camera_f5_vec3f.z = z;
    ((SithCameraCtrlSlot *)pCamera)->p_camera_f5_vec3f.y = z;
    ((SithCameraCtrlSlot *)pCamera)->p_camera_f5_vec3f.x = z;
    ((SithCameraCtrlSlot *)pCamera)->pos_offset.z = z;
    ((SithCameraCtrlSlot *)pCamera)->pos_offset.y = z;
    ((SithCameraCtrlSlot *)pCamera)->pos_offset.x = z;
    ((SithCameraCtrlSlot *)pCamera)->fov = fovFloat;
    ((SithCameraCtrlSlot *)pCamera)->primary_focus_thing = primaryFocusThingArg;
    ((SithCameraCtrlSlot *)pCamera)->secondary_focus_thing = secondaryFocusThingArg;
    mem_zero_dcache((s8 *)((SithCameraCtrlSlot *)pCamera)->orient_mtx, 0x30);
    ((SithCameraCtrlSlot *)pCamera)->orient_mtx[8] = 1.0f;
    ((SithCameraCtrlSlot *)pCamera)->orient_mtx[4] = 1.0f;
    ((SithCameraCtrlSlot *)pCamera)->orient_mtx[0] = 1.0f;
    cam_rec_triple_zero12((s8 *)&((SithCameraCtrlSlot *)pCamera)->cam_tail_vec);
}
/* --- member 19: sithCamera_SetCameraFocus --- */

void sithCamera_SetCameraFocus(int dest_block_rec_ptr,int src_block_a_ptr,int src_block_b_ptr)

{
  int validate_result;
  
  if (src_block_a_ptr != 0) {
    validate_result = is_rec_one_of_two_strided_bases(src_block_a_ptr);
    if (validate_result != 0) {
      c_memcpy(dest_block_rec_ptr + 0x15c,src_block_a_ptr,0x1fc);
      src_block_a_ptr = dest_block_rec_ptr + 0x15c;
    }
    F5_PTR(SithPlayerControlBlock, dest_block_rec_ptr)->pPrimaryFocusThing = src_block_a_ptr;
  }
  if (src_block_b_ptr != 0) {
    validate_result = is_rec_one_of_two_strided_bases(src_block_b_ptr);
    if (validate_result != 0) {
      c_memcpy(dest_block_rec_ptr + 0x358, src_block_b_ptr, 0x1fc);
      src_block_b_ptr = dest_block_rec_ptr + 0x358;
    }
    F5_PTR(SithPlayerControlBlock, dest_block_rec_ptr)->pSecondaryFocusThing = src_block_b_ptr;
  }
  return;
}

/* --- member 20: sithCamera_UpdateCameraSector --- */


void sithCamera_UpdateCameraSector(void *searchCtxPtr) {
    s32 candidateSectorRecPtr;
    u32 sectorIdx;
    void *searchPointPtr;

    searchPointPtr = &(((SithPlayerControlBlock *)searchCtxPtr)->lookPos);
    if (sithCollision_IsPointInSector(((s32)(((SithPlayerControlBlock *)searchCtxPtr)->pSector)), searchPointPtr) != 0) {
        if ((region_rec_ptr_w != 0) &&
            (sithIntersect_IsSphereInSector(searchPointPtr, sithSector_GetSectorIndex(region_rec_ptr_w) & 0xFFFF) != 0)) {
            ((SithPlayerControlBlock *)searchCtxPtr)->pSector = region_rec_ptr_w;
            return;
        }
        sectorIdx = 0;
        while (sectorIdx < *(u16 *)&(F5_PTR(WpCtx, *(F5_PTR_LOAD((&wp_ctx_ptr), s32)))->portals) &&
               (sithIntersect_IsSphereInSector(searchPointPtr, sectorIdx & 0xFFFF) == 0 ||
                (candidateSectorRecPtr = ((s32)(F5_PTR(WorldCtx, world_ptr)->cells)) + (sectorIdx << 6),
                 region_rec_ptr_w = candidateSectorRecPtr,
                 ((SithPlayerControlBlock *)searchCtxPtr)->pSector = candidateSectorRecPtr,
                 0))) {
            sectorIdx++;
        }
    } else {
        region_rec_ptr_w = ((s32)(((SithPlayerControlBlock *)searchCtxPtr)->pSector));
    }
}

/* --- member 21: sithCamera_SetLookTargetAndResetLerp --- */

void sithCamera_SetLookTargetAndResetLerp(f32 *lookVecFloats, u32 modeValueWord)
{
  sithCamera_SetLookTarget(lookVecFloats, modeValueWord);
  F5_PTR(SithPlayerControlBlock, player_ctrl_ptr)->followFlags &= ~SITHCAMERA_FOLLOW_INITIALIZED;
}

/* --- member 22: sithCamera_SetPOVShake --- */


void sithCamera_SetPOVShake(f32 *pScaledVec03, f32 *pVerbatimVec, f32 halfScaledScalarA, f32 halfScaledScalarB) {
    sithCamera_camInfo.vecPosOffset.x = pScaledVec03[0] * 0.3f;
    sithCamera_camInfo.vecPosOffset.y = pScaledVec03[1] * 0.3f;
    sithCamera_camInfo.vecPosOffset.z = pScaledVec03[2] * 0.3f;
    sithCamera_camInfo.vecAngleOffset.x = pVerbatimVec[0];
    sithCamera_camInfo.vecAngleOffset.y = pVerbatimVec[1];
    sithCamera_camInfo.vecAngleOffset.z = pVerbatimVec[2];
    sithCamera_camInfo.scale24 = halfScaledScalarA * 0.5f;
    sithCamera_camInfo.scale28 = halfScaledScalarB * 0.5f;
}

/* --- member 23: sithCamera_SetExtCameraOffset --- */


void sithCamera_SetExtCameraOffset(F5Vec3f *pos) {
    s32 dispatch_tok = 0;
    s32 ctrl_state = *(F5_PTR_LOAD((&player_ctrl_ptr), s32));
    if (ctrl_state == 0x200) {
        dispatch_tok = sithCamera_InitExternalCameraSlot();
    } else if (ctrl_state != 4) {
        return;
    }
    sithCamera_vecExtCameraDefaultOffset.x = pos->x;
    sithCamera_vecExtCameraDefaultOffset.y = pos->y;
    sithCamera_vecExtCameraDefaultOffset.z = pos->z;
    sithCamera_bUpdateCameraOffset = 1;
    if (dispatch_tok != 0) {
        sithCamera_SetCurrentCamera(((u32)dispatch_tok));
    }
}

/* --- member 24: sithCamera_SetCameraPosition --- */


void sithCamera_SetCameraPosition(void *dstCtrlSlotPtr, void *srcVec3Ptr) {
    ((SithCameraCtrlSlot *)dstCtrlSlotPtr)->camera_slot_base_ptr_f5_vec3f.x = ((F5Vec3f *)srcVec3Ptr)->x;
    ((SithCameraCtrlSlot *)dstCtrlSlotPtr)->camera_slot_base_ptr_f5_vec3f.y = ((F5Vec3f *)srcVec3Ptr)->y;
    ((SithCameraCtrlSlot *)dstCtrlSlotPtr)->focus_interp_state = 0;
    ((SithCameraCtrlSlot *)dstCtrlSlotPtr)->pos_interp_state = 0;
    ((SithCameraCtrlSlot *)dstCtrlSlotPtr)->camera_slot_base_ptr_f5_vec3f.z = ((F5Vec3f *)srcVec3Ptr)->z;
}
/* --- member 25: sithCamera_EnsureCameraInitialized --- */

void sithCamera_EnsureCameraInitialized(void)

{
  u32 init_handle;
  
  if (ctrl_state_active_latch_b == 0) {
    ctrl_state_active_latch_b = 1;
    init_handle = sithCamera_InitExternalCameraSlot();
    sithCamera_SetCurrentCamera(init_handle);
  }
  sithCamera_bResetLerp = 1;
  return;
}

/* --- member 26: sithCamera_SetPitchDeg --- */

void sithCamera_SetPitchDeg(SithPlayerControlBlock *cam, f32 field_value)
{
  cam->pitchDeg = field_value;
}

/* --- member 27: sithCamera_GetTargetYawDeg --- */


f32 sithCamera_GetTargetYawDeg(SithPlayerControlBlock *cameraCtxPtr)
{
  SithThing *thing = F5_PTR(SithThing, cameraCtxPtr->pPrimaryFocusThing);
  u8 camModeByte;
  camModeByte = thing->moveStatusU.moveStatus;
  if (cameraCtxPtr->followFlags & SITHCAMERA_FOLLOW_CUSTOM_LOOK_ACTIVE)
  {
    sithCamera_vecTargetForward.x = cameraCtxPtr->lookVec.x;
    sithCamera_vecTargetForward.y = cameraCtxPtr->lookVec.y;
    sithCamera_vecTargetForward.z = cameraCtxPtr->lookVec.z;
  }
  else
    if ((sithPlayerControls_stickTiltMag != 0.0f) && ((camModeByte == 1) || (camModeByte == 2)))
  {
    sithCamera_vecTargetForward.x = sithPlayerControls_vecCameraFwdXY.x;
    sithCamera_vecTargetForward.y = sithPlayerControls_vecCameraFwdXY.y;
    sithCamera_vecTargetForward.z = sithPlayerControls_vecCameraFwdXY.z;
  }
  else
  {
    sithCamera_vecTargetForward.x = thing->orient.rvec.y;
    sithCamera_vecTargetForward.y = thing->orient.lvec.y;
    sithCamera_vecTargetForward.z = thing->orient.uvec.y;
  }
  return math_scalar_util_1(sithCamera_vecTargetForward.x, sithCamera_vecTargetForward.y) * F5_RAD2DEG_F;
}

/* --- member 28: sithCamera_BuildForwardVector --- */
void sithCamera_BuildForwardVector(void *outVecPtr, f32 pitchDeg, f32 yawDeg) {
    f32 cosYawPitchProd;
    f32 sinYawVal;
    f32 yawRad;
    f32 pitchRad;
    f32 cosPitchVal;
    f32 sinPitchVal;

    pitchRad = pitchDeg * F5_DEG2RAD_F;
    sinPitchVal = math_sin(pitchRad);
    yawRad = yawDeg * F5_DEG2RAD_F;
    sinYawVal = math_sin(yawRad);
    cosPitchVal = __cosf(pitchRad);
    cosYawPitchProd = __cosf(yawRad) * cosPitchVal;
    (((F5Vec3f *)outVecPtr)->z) = sinPitchVal;
    (((F5Vec3f *)outVecPtr)->y) = cosYawPitchProd;
    (*(f32 *)(outVecPtr)) = (f32) (-sinYawVal * cosPitchVal);
}

/* --- member 29: sithCamera_CheckLineOfSight --- */


s32 sithCamera_CheckLineOfSight(s32 raycastSubjectArg, s32 raycastSearchFlagsArg, F5Vec3f *pRayOriginVec) {
    f32 rayOriginVec3Buf[15];
    rayOriginVec3Buf[0] = pRayOriginVec->x;
    rayOriginVec3Buf[1] = pRayOriginVec->y;
    rayOriginVec3Buf[2] = pRayOriginVec->z;
    sithCollision_CheckPathClear(raycastSubjectArg, F5_PTR(void, raycastSearchFlagsArg), rayOriginVec3Buf, 0.02f, 0);
    return sithCollision_bFoundHit == 0;
}

/* --- member 30: sithCamera_RestoreDefaultCamera --- */

void sithCamera_RestoreDefaultCamera(void) {
    f32 yawRadFloat;
    SithPlayerControlBlock *playerCtrl;

    playerCtrl = F5_PTR(SithPlayerControlBlock, player_ctrl_ptr);
    if (playerCtrl != &player_camera_records_base.b) {
        player_camera_records_base.b.smoothCamPos.x = playerCtrl->focusPos.x;
        player_camera_records_base.b.smoothCamPos.y = playerCtrl->focusPos.y;
        player_camera_records_base.b.smoothCamPos.z = playerCtrl->focusPos.z;
        player_camera_records_base.b.smoothFocusPos.x = playerCtrl->focusPos.x;
        player_camera_records_base.b.smoothFocusPos.y = playerCtrl->focusPos.y;
        player_camera_records_base.b.smoothFocusPos.z = playerCtrl->focusPos.z;
        yawRadFloat = math_scalar_util(playerCtrl->orient.r2[1]);
        player_camera_records_base.b.pitchDeg = yawRadFloat * F5_RAD2DEG_F;
        player_camera_records_base.b.yawTrackState = 0;
        sithCamera_vecFollowAnchor.x = player_camera_records_base.b.smoothCamPos.x;
        sithCamera_vecFollowAnchor.y = player_camera_records_base.b.smoothCamPos.y;
        sithCamera_vecFollowAnchor.z = player_camera_records_base.b.smoothCamPos.z;
        player_camera_records_base.b.lookPos.x = playerCtrl->pos.x;
        player_camera_records_base.b.lookPos.y = playerCtrl->pos.y;
        player_camera_records_base.b.lookPos.z = playerCtrl->pos.z;
        player_camera_records_base.b.followFlags |= 2;
        sithCamera_UpdateFollowAnchorMetrics(&player_camera_records_base.b.lookPos, &player_camera_records_base.b);
        player_camera_records_base.b.yawSettleTimer = 0;
        ctrl_state_active_latch_b = 0;
        sithCamera_SetCurrentCamera(&player_camera_records_base.b);
        sithCamera_recenterDelayTimer = 1.5f;
    }
}