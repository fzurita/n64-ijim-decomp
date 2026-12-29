/* MATCHING TIER-1 GROUP TU (48 fns): sithPlayerControls_StartJumpVelocity + sithPlayerActions_ClimbToClimb + sithPlayerActions_ClimbToHang + sithPlayerActions_PullItem + sithPlayerActions_PushItem + sithPlayerActions_EnableJewelFlying + sithPlayerActions_DisableJewelFlying + sithPlayerControls_PuppetCallback + sithPlayerControls_Process + sithPlayerControls_ProcessGeneralMove + sithPlayerControls_ProcessJewelFlyMove + sithPlayerControls_ProcessJumpForwardMove + sithPlayerControls_ProcessHangMove + sithPlayerControls_CheckWaterLedge + sithPlayerControls_SearchForClimbSurface + sithPlayerControls_ProbeClimbSide + sithPlayerControls_TryBoardVehicle + sithPlayerControls_RotateAimJoints + sithPlayerControls_ProcessWeaponAim + sithPlayerControls_ProcessSwimMove + sithPlayerControls_FinishClimbMount + sithPlayerControls_DriveMoveThrust + sithPlayerControls_ProcessClimbTurn + sithPlayerControls_SnapToClimbSurfacePlane + sithPlayerControls_GetClimbSurfaceCenter + sithPlayerControls_SearchForCollisions + sithPlayerControls_BuildClimbEdgeProbeBits + sithPlayerControls_CheckClimbSurfaceAttach + sithPlayerControls_ProcessActivateAction + sithPlayerControls_GetPushPullMoveNorm + sithPlayerControls_ProcessClimbMove + sithPlayerControls_CheckClimbForwardClearance + sithPlayerControls_CheckDownwardFloorClearance + sithPlayerControls_AddAutoAimTarget + sithPlayerControls_SortFrontAutoAimTargets + sithPlayerControls_UpdateStickyAimTarget + sithPlayerControls_UpdateClimbShimmy + sithPlayerControls_UpdateStickSmoothing + sithPlayerControls_UpdateStickTurnAndThrust + sithPlayerControls_resetTargetAndSurfaceState + sithPlayerControls_CenterActorOrientation + sithPlayerControls_RemoveAutoAimTarget + sithPlayerControls_ExitWaterState + sithPlayerControls_CheckForwardPathClear + sithPlayerControls_InitAutoAimTargetPool + sithPlayerControls_DispatchClimbAction + sithPlayerControls_clearClaimedTarget + sithPlayerControls_ProbeClimbSurfaceByStick
   union 0x4105d770..0x410664fc (36236 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "sith_world_types.h"
#include "f5_ovl_types.h"
#include "f5_fpu_intrinsics.h"
#include "types.h"

/* --- member 0 (head): sithPlayerControls_StartJumpVelocity --- */


extern void math_scalar_util_5();
extern void sithPlayerActions_PlayFootstepSound(SithThing *);
extern void sithThing_DetachThing();

extern s8 sithPuppet_PlayMode(void *, s32, s32, f32);
extern void sithInventory_SetSwimmingInventory(void *, u8);
extern s32 sithSoundClass_PlayModeFirst();
extern void anim_entry_tick_flags_pushpull_climb_markers(s32, s32, f32);
extern void sithAnimate_PullItem();
extern void sithPuppet_StopForceMove(void *, u8);
extern void sithPuppet_RemoveAllTracks();
extern u8 sithCamera_bCutsceneDisabled;
extern void sithAnimate_PushItem();
extern s32 sithPlayerActions_StartJewelFlying();
extern s32 sithPlayer_pendingActionState;
extern u8 sithPlayerActions_bJewelFlying;
extern u32 jewel_fly_target_thing_ptr;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern s32 actor_probe_result_w;
extern s32 puppet_climb_move_code;
extern u8 sith_player_controls_puppet_ptr_value;
extern u32 sithCog_ThingSendMessageEx();
extern void sithCamera_RestoreExtCamera(void);
extern s32 sithPuppet_StopKey(void *, s32, f32);
extern void sithPuppet_DefaultCallback(SithThing *, s32, s32);
extern void sithPlayerActions_ClimbPullUp(SithThing *);
extern void sithPlayerActions_ClimbMove(void *, f32, s32);
extern void sithPuppet_SetArmedMode();
extern s32 sithSoundMixer_PlaySound(s32, s32, s32, f32, f32, f32, f32, f32, s32);
extern void sithWhip_DeactivateWhip(SithThing *);
extern s32 sithPuppet_PlayForceMoveMode(void *, s32, s32, f32);
extern f32 vec3_normalize();
extern int input_held_buttons();
extern void hud_slot_item_set(s32 a0, s32 a1, s32 a2);
extern void sithCamera_SetLookTarget();
extern void sithPlayerActions_UnmountWall();
extern s32 sithPlayerActions_SearchClimbSurface();
extern void sithPlayerControls_ProcessGeneralMove(SithThing *pThing, f32 secDeltaTime);
extern void sithPlayerControls_ProcessJewelFlyMove(SithThing *ent, f32 secDeltaTime);
extern void sithPlayerControls_ProcessJumpForwardMove(SithThing *pPlayerEnt, f32 secDeltaTime);
extern void sithPlayerControls_ProcessHangMove(u8 *pThing, f32 secDeltaTime);
extern void * sithPlayerControls_ProbeClimbSide();
extern void sithPlayerControls_ProcessWeaponAim();
extern void sithPlayerControls_ProcessSwimMove(SithThing *, f32);
extern void sithPlayerControls_FinishClimbMount();
extern void sithPlayerControls_SnapToClimbSurfacePlane();
extern s32 sithPlayerControls_ProcessActivateAction(u8 actionCodeByte);
extern void sithPlayerControls_ProcessClimbMove();
extern void sithPlayerControls_UpdateStickSmoothing();
extern void sithPlayerControls_DispatchClimbAction(s8 *pCurActorBytes, f32 secDeltaTime);
extern s32 sithWhip_ProcessWhipClimbMove(SithThing *a0, f32 a1);
extern s32 sithVehicleControls_TryExitJeep(SithThing *a0);
extern void sithVehicleControls_ProcessJeepPlayerMove(SithThing *a0, f32 a1);
extern void sithVehicleControls_ProcessRaftPlayerMove(SithThing *a0, f32 a1);
extern void sithVehicleControls_ProcessMineCarPlayerMove(SithThing *a0, f32 a1);
extern u32 world_ptr;
extern u32 sithPuppet_pClimbUpAnim;
extern f32 frame_dt;
extern f32 sithPuppet_climbAnimFrameRate;
extern s32 scene_mode_progress_latch;
extern u32 g_sithPlayerControls_pPushPullPuppetTrack;
extern F5_PTR_CELL(SithPlayerControlBlock) player_ctrl_ptr;
extern rdVector3 face_mirror_a_w;
extern rdVector3 sithPlayerControls_vecActorFwdXY;
extern f32 actor_flt_timer_f;
extern f32 actor_button_state_timer_seconds;
extern rdVector3 sithPlayerControls_vecCameraFwdXY;
extern f32 sithPlayerControls_stickMagnitude;
extern rdVector3 sithPlayerControls_vecStickInput;
extern u8 sithPlayerControls_bJumpPressed;
extern f32 sithPlayerControls_stickTiltMag;
extern rdVector3 cached_dot_vec_x_f;
extern u8 sithPlayerControls_bActionHeld;
extern u8 sithPlayerControls_bSlideProbeActive;
extern u8 sithPlayerControls_bUseActionUsed;
extern u32 claimed_actor_pp;
extern f32 vec3_length(rdVector3 *);
extern void matrix_build_from_origin_target(void *, void *, void *, f32);
extern void sithCamera_SetLookTargetAndResetLerp(void *, s32);
extern void sithPhysics_ResetThingMovement();
extern void sithPlayerActions_CanStandToCrawl(SithThing *);
extern s32 sithPlayerActions_Crawl2Stand(SithThing *);
extern s32 sithPlayerActions_CanClimbOn1m(SithThing *);
extern s32 sithPlayerActions_CanClimbOn2m(SithThing *);
extern s32 sithPlayerActions_HasActiveWeapon(SithThing *);
extern void sithPlayerActions_ClimbOn1m(SithThing *);
extern void sithPlayerActions_StartSlopeSlide(SithThing *);
extern void sithPlayerControls_DriveMoveThrust();
extern s32 sithPlayerControls_CheckClimbSurfaceAttach();
extern void sithPlayerControls_UpdateStickyAimTarget();
extern void sithPlayerControls_UpdateStickTurnAndThrust();
extern void sithSurface_GetFaceVertexAndNormal(u32, s32, SithVec3Padded *);
extern void sithThing_SetPos();
extern rdVector3 def_plane_org_x;
extern s32 g_sith_puppet_strafe_right_anim;
extern s32 sithPuppet_pWalkAnim;
extern s32 sithPlayerActions_climbProbeFlags;
extern u8 sithPlayerControls_bClimbHandToggle;
extern u8 ctrl_state_active_latch_b;
extern rdVector3 ground_plane_normal_w;
extern rdVector3 sithPlayerActions_vecClimbWallNormal;
extern s32 sithPuppet_pJogAnim;
extern f32 sithCollision_vecPendingThingPos;
extern s32 sithPuppet_pStrafeLeftAnim;
extern s32 sithPuppet_pWalkBackLeftAnim;
extern u32 sithPlayerActions_pCurClimbSurface;
extern s32 sithPuppet_pWalkBackRightAnim;
extern u32 g_sithPlayerControls_climbProbeState;
extern s32 sithPuppet_pRunAnim;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern s32 sithPlayerActions_pCurCollidedSurface;
extern s32 sithPlayerActions_pCurCollidedModel;
extern s32 sithPlayerActions_pCurCollidedModelFace;
extern f32 sithPlayerControls_stickyTargetDistSq;
extern s32 sithPlayerControls_pStickyTargetThing;
extern u8 sithPlayerControls_bClimbMissed;
extern f32 sithTime_invDeltaSeconds;
extern s32 sithWhip_pClimbTargetThing;
extern s32 sithWhip_pSwingTargetThing;
extern f32 sithCollision_SearchForCollisions(void *, void *, void *, void *, f32, f32, s32);
extern void * sithCollision_PopStack();
extern void rs3d_forward_then_zero_trio();
extern void sithCollision_RotateThing(SithThing *arg0, F5Mtx4x4Buf *arg1);
extern void sithWeapon_SaveDeselectedWeapon(SithThing *rec_ptr);
extern rdVector3 def_plane_nrm_x;
extern s32 rs3d_draw_slot_idx;
extern s32 sithPlayerActions_jewelFlyPuppetTrack;
extern f32 __cosf(f32);
extern f32 math_sin(f32);
extern f32 sithPlayerActions_SearchForCollision(SithThing *, rdVector3 *, void *, s32 *, s32 *);
extern void sithPlayerActions_ActorGrabLedge(SithThing *, f32, void *, s32, void *);
extern u8 sithPuppet_bPlayerLeapForward;
extern s32 sithPlayerControls_SearchForClimbSurface(SithThing *actor, F5_PTR_CELL(SithSurfRec) *out_surf, F5_PTR_CELL(u8) *out_item, f32 *out_pos, s32 dir_flag);
extern s32 sithPlayerActions_CanPullUp(u8 *);
extern void sithThing_AttachThingToClimbSurface();
extern void sithThing_AttachThingToThingFace(u8 *, s32, u8 *, u8);
extern u16 * link_word_tile_cell_lookup();
extern u32 sithCollision_FindSectorAtThing(s32, void *, void *, f32);
extern void sithThing_EnterSector();
extern void sithThing_ExitSector();
extern u8 sithCollision_bFoundHit;
extern s32 world_tag_record_find(s32);
extern void aux88_attach_table_lazy_alloc();
extern void sithCamera_SetCameraFocus(void *, SithThing *, s32);
extern void sithCog_SectorSendMessageEx(s32, SithThing *, s32, s32, s32, s32, s32);
extern void sithPhysics_FindFloor(void *, u8);
extern void sithPlayer_SetLocalPlayer(u32);
extern void sithPlayer_HidePlayer(u32);
extern void sithPlayer_ShowPlayer(u32);
extern void sithThing_AttachThingToThing(SithThing *, SithThing *);
extern s32 sithModel_GetMeshIndex(SithThing *, s32);
extern s32 sithWeapon_IsMountingWeapon();
extern void sithThing_SetPosAndOrient(SithThing *, f32 *, f32 *);
extern s32 sithThing_AddSwapEntry(SithThing *, s32, s32, s32);
extern void sithVehicleControls_PuppetCallback(void);
extern void sithVehicleControls_sendActivateMessage(SithThing *);
extern int sithInventory_GetCurrentWeapon();
extern s32 player_camera_records_base[];
extern u8 sithPlayer_curActorSlotIdx;
extern u8 sithPlayer_numPlayers;
extern u32 actor_rec_ptr_arr[];
extern F5Ptr32 g_sithPlayerControls_pBoardedVehicleThing;
extern void sithPlayerControls_CenterActorOrientation();
extern s32 sithThing_GetThingJointIndex();
extern void sithActor_SetHeadPYR();
extern u32 input_pressed_buttons(s32);
extern void rot_matrix_to_euler_extract(void *, SithVec3Padded *);
extern f32 wrap_angle_deg_to_signed_180(f32);
extern s32 sithCollision_CanMoveToPos(s32, SithVec3Padded *, rdVector3 *, f32);
extern s8 sithPlayerControls_SortFrontAutoAimTargets(SithThing *actorPtr, f32 maxDistance);
extern s32 sithPuppet_IsModeOnTrack(SithThing *, s32);
extern void sithWeapon_SendMessageAim(SithThing *, s32);
extern f32 sithWeapon_GetMountWait(void);
extern f32 sithWeapon_GetWeaponMaxAimDistance(s32);
extern u16 *sithInventory_GetType(s32);
extern u16 *sithInventory_GetTypeChecked(s32);
extern f32 time_accum_f;
extern s32 sithTime_curFrame;
extern u32 target_chain_base;
extern s32 face_table_count_cell;
extern s32 face_cursor_cell;
extern u32 target_sticky_lock_pp;
extern void sithPhysics_SetThingLook(void *, void *, f32);
extern void sithFX_CreateWaterRipple();
extern void sithPlayerControls_ExitWaterState();
extern void math_scalar_util_3(void *, void *, void *);
extern f32 math_scalar_util(f32);
extern s32 sithPlayerActions_ProbeClimbMove(SithThing *, SithVec3Padded *, s32 *);
extern s32 stick_climb_turn_sentinel_word;
extern void sithPlayerActions_ClimbOn2m(s8 *);
extern void sithPlayerActions_CommitClimbMove();
extern void * sithPlayerControls_SearchForCollisions();
extern SithFaceBboxCenter sithCollision_vecHitPos;
extern s32 g_sithPlayer_climbHitSector;
extern u32 actor_state7_w;
extern s32 slot_scale_stage_cell;
extern u8 *sithCollision_FindActivatedThing(u8 *, s32 *);
extern s32 puppet_track_record_ptr_by_key(s32);
extern s32 sithPuppet_PlayKey(u32, s32, s32, s32, s32, void *);
extern s32 sithPlayerActions_Activate(u8 *, s32);
extern s32 sithPlayerControls_GetPushPullMoveNorm(SithVec3Padded *outAxisVec, SithVec3Padded *stickVec, f32 dotThresh);
extern f32 sithPhysics_GetThingHeight(u8 *);
extern rdVector3 rdroid_xVector3;
extern rdVector3 rdroid_yVector3;
extern f32 cached_dot_vec_y_f;
extern u8 g_sithPlayerControls_bPullingObject;
extern s32 sithPlayerControls_CheckClimbForwardClearance();
extern void sithSoundClass_PlayModeRandomEx(SithThing *, s32);
extern s32 sithPlayerControls_CheckForwardPathClear(SithThing *srcThing, s32 probeDirVecPtrArg, f32 probeDistFArg);
extern s32 sithPlayerControls_CheckDownwardFloorClearance(SithThing *pThing, rdVector3 *pDirVec, f32 probeDistFloat, f32 probeRadFloat, u8 checkBandFlagByte);
extern s8 sithPlayerControls_targetChainHead;
extern s8 sithPlayerControls_targetChainFreeHead;
extern s32 sithPlayerControls_stickyTargetCount;
extern SithClimbShimmyPadSample pad_slot_hardware_records;
extern rdVector3 g_sithPlayerControls_stickMoveVec;
extern f32 math_scalar_util_1(f32, f32);
extern f32 sine_curve_range_norm_f64(f32, f32, f32);
extern f32 math_acos_via_asin_complement(f32 arg_1);
extern f32 sithPhysics_curMoveSpeed;
extern void sithPlayerControls_InitAutoAimTargetPool();
extern s32 g_sithPlayerControls_targetSearchState;
extern u8 sithCamera_bLetterboxActive;
extern s32 sithPuppet_StopMode(s32 arg0, s32 arg1, f32 arg2);
extern void *heap_alloc(u32, u16);
extern void sithPlayerControls_ProbeClimbSurfaceByStick();
extern u8 sithPlayerControls_bActorClaimed;

void sithPlayerControls_StartJumpVelocity(SithThing *pThing) {
    SithVec3Padded srcVecIn;
    SithVec3Padded velocityOutVec;
#ifdef PC_PORT
    /* On N64 MIPS O32 these uninitialized locals read the prior stack/rodata floats at
     * 0x410B881C/0x410B8820; on PC x86-64 uninitialized reads are UB, so load them explicitly. */
    f32 y = *F5_PTR(const f32, 0x410B881Cu);
    f32 z = *F5_PTR(const f32, 0x410B8820u);
#else
    f32 y, z;
#endif

    srcVecIn.x = 0.0f;
    srcVecIn.y = y;
    srcVecIn.z = z;
    math_scalar_util_5(((u8 *)&pThing->orient), &srcVecIn, &velocityOutVec);
    pThing->movesizeU.movesize = 0x147;
    pThing->physVelX = velocityOutVec.x;
    pThing->physVelY = velocityOutVec.y;
    pThing->physVelZ = velocityOutVec.z;
    if (pThing->attachFlags != 0) {
        sithPlayerActions_PlayFootstepSound(pThing);
    }
    sithThing_DetachThing(pThing);
}

/* --- member 1: sithPlayerActions_ClimbToClimb --- */


void sithPlayerActions_ClimbToClimb(SithThing *actorPtr, u8 useClimbVariantArg) {
    s32 idx;

    if (actorPtr->flags_u8 == 0) {
        actorPtr->flags_u8 = 1;
        actorPtr->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMB_DOWN_TO_MOUNT;
        actorPtr->movesizeU.movesize_s = 4;
        actorPtr->forceMoveStartPos.x = actorPtr->pos.x;
        actorPtr->forceMoveStartPos.y = actorPtr->pos.y;
        actorPtr->forceMoveStartPos.z = actorPtr->pos.z;
        sithThing_DetachThing(actorPtr);
        if (useClimbVariantArg != 0) {
            idx = sithPuppet_PlayMode(actorPtr, SITHPUPPETSUBMODE_GRABLEDGE, 0, 0.14f);
        } else {
            idx = sithPuppet_PlayMode(actorPtr, SITHPUPPETSUBMODE_CLIMBTOCLIMB, 0, 0.14f);
        }
        ((u8 *)F5_PTR(SithClimbMountTable, actorPtr->puppetEntriesU.pool7850_array)->items[idx].pClip)[3] = 0x28;
        sithInventory_SetSwimmingInventory(actorPtr, 0);
        sithSoundClass_PlayModeFirst(actorPtr, SITHSOUNDCLASS_CLIMBDOWNONTO);
    }
}
/* --- member 2: sithPlayerActions_ClimbToHang --- */

void sithPlayerActions_ClimbToHang(s32 thingPtrWord) {
    if (F5_PTR(SithThing, thingPtrWord)->flags_u8 == 0) {
        F5_PTR(SithThing, thingPtrWord)->flags_u8 = 1;
        F5_PTR(SithThing, thingPtrWord)->moveStatusU.moveStatus_s = SITHPLAYERMOVE_CLIMB_TO_HANG;
        F5_PTR(SithThing, thingPtrWord)->movesizeU.movesize_s = 4;
        F5_PTR(SithThing, thingPtrWord)->forceMoveStartPos.x = F5_PTR(SithThing, thingPtrWord)->pos.x;
        F5_PTR(SithThing, thingPtrWord)->forceMoveStartPos.y = F5_PTR(SithThing, thingPtrWord)->pos.y;
        F5_PTR(SithThing, thingPtrWord)->forceMoveStartPos.z = F5_PTR(SithThing, thingPtrWord)->pos.z;
        sithThing_DetachThing(thingPtrWord);
        sithPuppet_PlayMode(F5_PTR(void, thingPtrWord), SITHPUPPETSUBMODE_CLIMBTOHANG, 0, 0.14f);
        sithInventory_SetSwimmingInventory(F5_PTR(void, thingPtrWord), 0U);
        sithSoundClass_PlayModeFirst(thingPtrWord, SITHSOUNDCLASS_CLIMBDOWNONTO);
    }
}
/* --- member 3: sithPlayerActions_PullItem --- */

void sithPlayerActions_PullItem(s32 actorThingHandle, s32 itemThingHandle, s32 directionVecPtr, u8 attachFlagByteArg) {
    s32 attachFlagInt;
    s32 animTrackNum;

    attachFlagInt = attachFlagByteArg & 0xFF;
    if (attachFlagInt != 0) {
        sithPuppet_StopForceMove(F5_PTR(void, actorThingHandle), 1U);
        sithPuppet_RemoveAllTracks(actorThingHandle);
    }
    F5_PTR(SithThing, actorThingHandle)->moveStatusU.moveStatus = SITHPLAYERMOVE_PULLING;
    F5_PTR(SithThing, actorThingHandle)->movesizeU.movesize >>= 1;
    animTrackNum = sithPuppet_PlayMode(F5_PTR(void, actorThingHandle), SITHPUPPETSUBMODE_PULLITEM, 0, 0.0f);
    if (animTrackNum < 0) {
        if (animTrackNum == -1) {
            F5_PTR(SithThing, actorThingHandle)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            F5_PTR(SithThing, actorThingHandle)->movesizeU.movesize *= 2;
        }
    } else {
        if (attachFlagInt != 0) {
            anim_entry_tick_flags_pushpull_climb_markers(F5_PTR(SithThing, actorThingHandle)->puppetEntriesU.stop_key_s32, animTrackNum, 27.0f);
        }
        sithAnimate_PullItem(actorThingHandle, itemThingHandle, directionVecPtr, animTrackNum);
        sithCamera_bCutsceneDisabled = 1;
    }
}

/* --- member 4: sithPlayerActions_PushItem --- */

void sithPlayerActions_PushItem(s32 actorThingHandle, s32 itemThingHandle, s32 directionVecPtr, u8 attachFlagByteArg) {
    s32 attachFlagInt;
    s32 animTrackNum;

    attachFlagInt = attachFlagByteArg & 0xFF;
    if (attachFlagInt != 0) {
        sithPuppet_StopForceMove(F5_PTR(void, actorThingHandle), 1U);
        sithPuppet_RemoveAllTracks(actorThingHandle);
    }
    F5_PTR(SithThing, actorThingHandle)->moveStatusU.moveStatus = SITHPLAYERMOVE_PUSHING;
    F5_PTR(SithThing, actorThingHandle)->movesizeU.movesize >>= 1;
    animTrackNum = sithPuppet_PlayMode(F5_PTR(void, actorThingHandle), SITHPUPPETSUBMODE_PUSHITEM, 0, 0.0f);
    if (animTrackNum < 0) {
        if (animTrackNum == -1) {
            F5_PTR(SithThing, actorThingHandle)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            F5_PTR(SithThing, actorThingHandle)->movesizeU.movesize *= 2;
        }
    } else {
        if (attachFlagInt != 0) {
            anim_entry_tick_flags_pushpull_climb_markers(F5_PTR(SithThing, actorThingHandle)->puppetEntriesU.stop_key_s32, animTrackNum, 13.0f);
        }
        sithAnimate_PushItem(actorThingHandle, itemThingHandle, directionVecPtr, animTrackNum);
        sithCamera_bCutsceneDisabled = 1;
    }
}

/* --- member 5: sithPlayerActions_EnableJewelFlying --- */

void sithPlayerActions_EnableJewelFlying(s32 pFlyTargetThing) {
    jewel_fly_target_thing_ptr = pFlyTargetThing;
    sithPlayerActions_bJewelFlying = 1;
    if (sithPlayer_pendingActionState == 0x10) {
        sithPlayerActions_StartJewelFlying();
    }
}

/* --- member 6: sithPlayerActions_DisableJewelFlying --- */
void sithPlayerActions_DisableJewelFlying(void) {
    s8 *p = F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(s8)), s8);
    switch (((SithThing *)p)->moveStatusU.moveStatus) {
    case SITHPLAYERMOVE_CRAWL_STILL:
    case SITHPLAYERMOVE_CRAWL_MOVING:
    case SITHPLAYERMOVE_CRAWL_BACK:
    case SITHPLAYERMOVE_PUSHING:
    case SITHPLAYERMOVE_PULLING:
    case SITHPLAYERMOVE_STAND_TO_CRAWL:
    case SITHPLAYERMOVE_CRAWL_TO_STAND:
        break;
    default:
        ((SithThing *)p)->movesizeU.movesize_s = 0xA3;
        break;
    }
    if (jewel_fly_target_thing_ptr != 0) {
        *((u32 *)jewel_fly_target_thing_ptr) |= 0x80000;
    }
    jewel_fly_target_thing_ptr = 0;
    sithPlayerActions_bJewelFlying = 0;
}

/* --- member 7: sithPlayerControls_PuppetCallback --- */


void sithPlayerControls_PuppetCallback(SithThing *pThing, s32 trackNumWord, s32 markerTypeWord) {
    if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_PUSHPULL_READY && markerTypeWord == 0x11) {
        pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_LAND) {
        if (markerTypeWord == 0) {
            pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
        } else {
            sithPuppet_DefaultCallback(pThing, trackNumWord, markerTypeWord);
        }
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_ACTIVATING) {
        if (markerTypeWord == 0x13) {
            if (actor_probe_result_w != 0) {
                sithCog_ThingSendMessageEx(actor_probe_result_w, pThing, SITHCOG_MSG_TOUCHED, 0, 0, 0, 0);
            }
        } else if (markerTypeWord == 0x14) {
            sithCamera_RestoreExtCamera();
        } else if (markerTypeWord == 0) {
            pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
            (F5_PTR_LOAD(&pThing->puppetEntriesU.pool7850_array, SithPuppetEventTable))->items[trackNumWord].entry_flags_s32 = 0;
            sithPuppet_StopKey((F5_PTR_LOAD(&pThing->puppetEntriesU.pool7850_array, SithPuppetEventTable)), trackNumWord, 0.0f);
            pThing->moveStatusU.moveStatus = sith_player_controls_puppet_ptr_value;
            if (actor_probe_result_w != 0) {
                sithCog_ThingSendMessageEx((s32)pThing, pThing, SITHCOG_MSG_USER7, 0, 0, 0, 0);
            }
            actor_probe_result_w = 0;
            pThing->flags2U.flags2 &= ~SITH_AF_CONTROLSDISABLED;
        } else {
            sithPuppet_DefaultCallback(pThing, trackNumWord, markerTypeWord);
        }
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBIDLE) {
        pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_PULLINGUP_1M) {
        if (markerTypeWord == 0) {
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            if ((F5_PTR_LOAD(&pThing->pSubE0, SithPuppetCtrlSub))->moveMode != 0) {
                sithPuppet_SetArmedMode(pThing, 0);
            }
        } else {
            sithPuppet_DefaultCallback(pThing, trackNumWord, markerTypeWord);
        }
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JUMP_READY) {
        if (markerTypeWord == 0) {
            pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
            sithPuppet_DefaultCallback(pThing, trackNumWord, 0);
            if (puppet_climb_move_code == -1) {
                puppet_climb_move_code = 0;
            }
            if (puppet_climb_move_code == 0x63) {
                sithPlayerActions_ClimbPullUp(pThing);
            } else if (puppet_climb_move_code > 0) {
                sithPlayerActions_ClimbMove(pThing, 0.77f, puppet_climb_move_code);
            } else if (puppet_climb_move_code != 0) {
                pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                return;
            } else {
                sithPlayerActions_ClimbMove(pThing, 0.6f, 0);
            }
            puppet_climb_move_code = 0;
        } else {
            sithPuppet_DefaultCallback(pThing, trackNumWord, markerTypeWord);
        }
    } else if ((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNFORWARD) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNBACK)) {
        if (markerTypeWord == 0) {
            pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
            if ((F5_PTR_LOAD(&pThing->inSector.pInSector, SithPuppetSectorFlags)) != NULL && F5_BE_U32_HI16_MASK((F5_PTR_LOAD(&pThing->inSector.pInSector, SithPuppetSectorFlags))->sector_flags_u32, 0x0102U)) {
                pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_SWIMIDLE;
                if ((F5_PTR_LOAD(&pThing->pSubE0, SithPuppetCtrlSub))->moveMode != 1) {
                    sithPuppet_SetArmedMode(pThing, 1);
                }
            } else {
                pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                if ((F5_PTR_LOAD(&pThing->pSubE0, SithPuppetCtrlSub))->moveMode != 0) {
                    sithPuppet_SetArmedMode(pThing, 0);
                }
            }
        } else {
            sithPuppet_DefaultCallback(pThing, trackNumWord, markerTypeWord);
        }
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_WHIPSWINGING) {
        if (markerTypeWord == 3) {
            sithSoundMixer_PlaySound(0x138, 0, 0, 1.0f, 0, 0, 0.0f, 0.0f, 0);
        } else if (markerTypeWord == 4) {
            sithSoundMixer_PlaySound(0x137, 0, 0, 1.0f, 0, 0, 0.0f, 0.0f, 0);
        } else if (markerTypeWord == 0x14) {
            sithSoundMixer_PlaySound(0x6E, 0, 0, 1.0f, 0, 0, 0.0f, 0.0f, 0);
            sithCamera_RestoreExtCamera();
        } else if (markerTypeWord == 0) {
            pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
            sithWhip_DeactivateWhip(pThing);
        }
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MOUNTING_WALL) {
        pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBIDLE;
        sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_CLIMBWALLIDLE, 0, 1.0f);
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_HANGING) {
        pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
    } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_STILL) {
        pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
    }
}
/* --- member 8: sithPlayerControls_Process --- */


#define FABS_F(x) (((x) < 0.0f) ? -(x) : (x))

void sithPlayerControls_Process(SithThing *pActor, f32 secDeltaTimeFloat) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    u8 climbProbeOut;
    s32 *flags_ptr;
    s32 action;
    s32 flag;
    u8 state;
    u32 i;
    s32 found;
    s32 dir;
    f32 dot;

    if (actor_button_state_timer_seconds > 0.0f) {
        actor_button_state_timer_seconds -= frame_dt;
        if (actor_button_state_timer_seconds <= 0.0f) {
            actor_button_state_timer_seconds = 0.0f;
        }
    }
    sithPlayerControls_ProcessWeaponAim(pActor);
    if ((sithPlayerControls_bActionHeld != 0) && !(input_held_buttons(0) & B_BUTTON)) {
        sithPlayerControls_bActionHeld = 0;
    }
    F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->followFlags &= ~SITHCAMERA_FOLLOW_FREELOOK;
    if (input_held_buttons(0) & Z_TRIG) {
        vecBuf1.x = pActor->orient.rvec.y;
        vecBuf1.y = pActor->orient.lvec.y;
        vecBuf1.z = pActor->orient.uvec.y;
        if ((cached_dot_vec_x_f.x < -FABS_F(2.0f * cached_dot_vec_x_f.y)) ||
            (cached_dot_vec_x_f.x > FABS_F(2.0f * cached_dot_vec_x_f.y))) {
            sithCamera_SetLookTarget(&vecBuf1, 0x80);
        } else {
            sithCamera_SetLookTarget(&vecBuf1, 8);
        }
    }
    sithPlayerControls_UpdateStickSmoothing();
    sithPlayerControls_vecActorFwdXY.x = pActor->orient.rvec.y;
    sithPlayerControls_vecActorFwdXY.y = pActor->orient.lvec.y;
    sithPlayerControls_vecActorFwdXY.z = 0.0f;
    vec3_normalize(&sithPlayerControls_vecActorFwdXY);
    if (sithPlayerControls_stickTiltMag > 0.0f) {
        face_mirror_a_w.x = sithPlayerControls_vecCameraFwdXY.x;
        face_mirror_a_w.y = sithPlayerControls_vecCameraFwdXY.y;
        face_mirror_a_w.z = sithPlayerControls_vecCameraFwdXY.z;
    } else {
        face_mirror_a_w.x = sithPlayerControls_vecActorFwdXY.x;
        face_mirror_a_w.y = sithPlayerControls_vecActorFwdXY.y;
        face_mirror_a_w.z = sithPlayerControls_vecActorFwdXY.z;
    }
    flags_ptr = &pActor->flags3U.flags3_s;
    action = sithVehicleControls_TryExitJeep(pActor);
    if (action == 0) {
        if ((pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_HANGING) || (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBIDLE)) {
            action = 8;
        } else if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_UP) {
            action = 8;
        } else if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_DOWN) {
            action = 8;
        } else if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_LEFT) {
            action = 8;
        } else if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_RIGHT) {
            action = 8;
        } else if ((pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CRAWL_STILL) || (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_STILL) || (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_SWIMIDLE)) {
            flag = 0;
            if (input_held_buttons(0) & B_BUTTON) {
                flag = (sithPlayerControls_bActionHeld == 0);
            }
            action = sithPlayerControls_ProcessActivateAction(flag);
        }
        if (action == 0) {
            if (!(input_held_buttons(0) & A_BUTTON)) {
                action = (sithPlayerActions_SearchClimbSurface(pActor, &sithPlayerControls_vecActorFwdXY) != 0) ? 3 : 0;
            }
            if (action == 0) {
                state = ((u8)pActor->curWeaponID);
                if ((u32)(state - 1) < 0x12U) {
                    action = (s8)state | 0x8000;
                } else if (*flags_ptr & 0x100000) {
                    action = (*F5_PTR(u16, pActor->inSector.pInSector) & 2) ? 7 : 0;
                }
            }
        }
    }
    action = (scene_mode_progress_latch != 1) ? action : 0;
    hud_slot_item_set(((s32)((WorldCtx *)world_ptr)->sprite_tex), 1, action);
    if (pActor->flags2U.flags2_s & SITH_AF_CONTROLSDISABLED) {
        return;
    }
    sithPuppet_climbAnimFrameRate = 0.0f;
    sithPlayerControls_bSlideProbeActive = 0;
    sithPlayerControls_bUseActionUsed = 0;
    if (pActor->moveStatusU.moveStatus != SITHPLAYERMOVE_SWIMIDLE) {
        actor_flt_timer_f = 0.0f;
    } else {
        actor_flt_timer_f += secDeltaTimeFloat;
    }
    if (!(input_held_buttons(0) & A_BUTTON)) {
        sithPlayerControls_bJumpPressed = 0;
    }
    if (*flags_ptr & 0x04000000) {
        sithVehicleControls_ProcessJeepPlayerMove(pActor, secDeltaTimeFloat);
        return;
    }
    if (*flags_ptr & 0x02000000) {
        sithVehicleControls_ProcessRaftPlayerMove(pActor, secDeltaTimeFloat);
        return;
    }
    if (*flags_ptr & 0x01000000) {
        sithVehicleControls_ProcessMineCarPlayerMove(pActor, secDeltaTimeFloat);
        return;
    }
    switch (pActor->moveStatusU.moveStatus) {
    case SITHPLAYERMOVE_CLIMBING_UP:
    case SITHPLAYERMOVE_CLIMBING_DOWN:
    case SITHPLAYERMOVE_CLIMBING_LEFT:
    case SITHPLAYERMOVE_CLIMBING_RIGHT:
        if ((((input_held_buttons(0) & A_BUTTON) != 0) | ((input_held_buttons(0) & B_BUTTON) != 0)) &&
            (sithPlayerControls_bJumpPressed == 0)) {
            pActor->movesizeU.movesize_s = 0xA3;
            sithPuppet_StopForceMove(pActor, 1);
            sithPlayerActions_UnmountWall(pActor);
            sithPlayerControls_bJumpPressed = 1;
        } else {
            if ((pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_LEFT) || (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_RIGHT)) {
                if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_LEFT) {
                    dir = 4;
                    if (sithPlayerControls_vecStickInput.x < 0.0f) {
                        sithPuppet_climbAnimFrameRate = sithPlayerControls_stickMagnitude * 50.0f;
                    }
                } else {
                    dir = 3;
                    if (sithPlayerControls_vecStickInput.x > 0.0f) {
                        sithPuppet_climbAnimFrameRate = sithPlayerControls_stickMagnitude * 50.0f;
                    }
                }
                if (sithPlayerControls_ProbeClimbSide(pActor, dir, (s32 *)&climbProbeOut) == 0) {
                    sithPuppet_StopForceMove(pActor, 1);
                    pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBIDLE;
                    pActor->movesizeU.movesize_s = 0xA3;
                    sithPuppet_PlayForceMoveMode(pActor, SITHPUPPETSUBMODE_CLIMBWALLIDLE, 0, 0.25f);
                    sithPlayerControls_SnapToClimbSurfacePlane(0xF, 0);
                    return;
                }
            } else if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_UP) {
                SubSlot *slot = F5_PTR(SubSlotTable, pActor->puppetEntriesU.pool7850_array)->slots;
                found = 0;
                for (i = 0; i < 4; i++, slot++) {
                    if ((slot->id_s32 != 0) && (slot->anim_key_ptr == sithPuppet_pClimbUpAnim)) {
                        found = 1;
                    }
                }
                if (found != 0) {
                    sithPuppet_climbAnimFrameRate = sithPlayerControls_stickMagnitude * 40.0f;
                } else {
                    sithPuppet_climbAnimFrameRate = sithPlayerControls_stickMagnitude * 50.0f;
                }
            } else if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_DOWN) {
                sithPuppet_climbAnimFrameRate = sithPlayerControls_stickMagnitude * 50.0f;
            }
            if (sithPuppet_climbAnimFrameRate == 0.0f) {
                sithPuppet_climbAnimFrameRate = 30.0f;
            } else if (sithPuppet_climbAnimFrameRate < 12.0f) {
                sithPuppet_climbAnimFrameRate = 12.0f;
            }
        }
        break;
    case SITHPLAYERMOVE_STAND_TO_CRAWL:
        if (!(input_held_buttons(0) & R_TRIG)) {
            sithPlayerControls_FinishClimbMount(1);
        }
        break;
    case SITHPLAYERMOVE_CRAWL_TO_STAND:
        if (input_held_buttons(0) & R_TRIG) {
            sithPlayerControls_FinishClimbMount(0);
        }
        break;
    case SITHPLAYERMOVE_JUMP_READY:
        vecBuf0.x = pActor->orient.rvec.y;
        vecBuf0.y = pActor->orient.lvec.y;
        vecBuf0.z = pActor->orient.uvec.y;
        dot = (sithPlayerControls_vecCameraFwdXY.x * vecBuf0.x) + (sithPlayerControls_vecCameraFwdXY.y * vecBuf0.y) + (sithPlayerControls_vecCameraFwdXY.z * vecBuf0.z);
        if (dot > 0.2f) {
            puppet_climb_move_code = 1;
        } else if (dot < -0.2f) {
            puppet_climb_move_code = -1;
        } else {
            puppet_climb_move_code = 0;
        }
        break;
    case SITHPLAYERMOVE_PUSHPULL_READY:
        sithPlayerControls_ProcessClimbMove();
        break;
    {
        SithVec3Padded vecBuf2;
    case SITHPLAYERMOVE_PULLING:
        if (g_sithPlayerControls_pPushPullPuppetTrack != 0) {
            if (!(input_held_buttons(0) & B_BUTTON) || (cached_dot_vec_x_f.y > 0.0f)) {
                ((MultiObj *)g_sithPlayerControls_pPushPullPuppetTrack)->anim_flags = (((MultiObj *)g_sithPlayerControls_pPushPullPuppetTrack)->anim_flags & ~0x50) | 0x20;
                F5_PTR(sMultiSub, ((MultiObj *)g_sithPlayerControls_pPushPullPuppetTrack)->puppet_sub)->dir_code_u16 = 0xA8;
            } else if (cached_dot_vec_x_f.y < -0.0f) {
                g_sithPlayerControls_pPushPullPuppetTrack = 0;
                vecBuf2.x = -pActor->orient.rvec.y;
                vecBuf2.y = -pActor->orient.lvec.y;
                vecBuf2.z = -pActor->orient.uvec.y;
                sithPlayerActions_PullItem(pActor, claimed_actor_pp, &vecBuf2, 1);
            }
        }
        break;
    case SITHPLAYERMOVE_PUSHING:
        if (g_sithPlayerControls_pPushPullPuppetTrack != 0) {
            if (!(input_held_buttons(0) & B_BUTTON) || (cached_dot_vec_x_f.y < -0.0f)) {
                ((MultiObj *)g_sithPlayerControls_pPushPullPuppetTrack)->anim_flags = (((MultiObj *)g_sithPlayerControls_pPushPullPuppetTrack)->anim_flags & ~0x50) | 0x20;
                F5_PTR(sMultiSub, ((MultiObj *)g_sithPlayerControls_pPushPullPuppetTrack)->puppet_sub)->dir_code_u16 = 0x96;
            } else if (cached_dot_vec_x_f.y > 0.0f) {
                g_sithPlayerControls_pPushPullPuppetTrack = 0;
                vecBuf2.x = pActor->orient.rvec.y;
                vecBuf2.y = pActor->orient.lvec.y;
                vecBuf2.z = pActor->orient.uvec.y;
                sithPlayerActions_PushItem(pActor, claimed_actor_pp, &vecBuf2, 1);
            }
        }
        break;
    }
    case SITHPLAYERMOVE_STILL:
    case SITHPLAYERMOVE_WALKING:
    case SITHPLAYERMOVE_RUNNING:
    case SITHPLAYERMOVE_CRAWL_STILL:
    case SITHPLAYERMOVE_LAND:
    case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
    case SITHPLAYERMOVE_LEAPFWD:
        sithPlayerControls_ProcessGeneralMove(pActor, secDeltaTimeFloat);
        break;
    case SITHPLAYERMOVE_CLIMBIDLE:
        sithPlayerControls_DispatchClimbAction(pActor, secDeltaTimeFloat);
        break;
    case SITHPLAYERMOVE_JUMPFWD:
    case SITHPLAYERMOVE_JUMPUP:
    case SITHPLAYERMOVE_FALLING:
        sithPlayerControls_ProcessJumpForwardMove(pActor, secDeltaTimeFloat);
        break;
    case SITHPLAYERMOVE_SWIMIDLE:
        sithPlayerControls_ProcessSwimMove(pActor, secDeltaTimeFloat);
        break;
    case SITHPLAYERMOVE_HANGING:
        sithPlayerControls_ProcessHangMove(pActor, secDeltaTimeFloat);
        break;
    case SITHPLAYERMOVE_WHIPCLIMBIDLE:
    case SITHPLAYERMOVE_WHIP_CLIMB_START:
    case SITHPLAYERMOVE_WHIP_CLIMB_MOVING:
        sithWhip_ProcessWhipClimbMove(pActor, secDeltaTimeFloat);
        break;
    case SITHPLAYERMOVE_JEWELFLYING:
    case SITHPLAYERMOVE_JEWELFLYING_HOVER:
    case SITHPLAYERMOVE_JEWELFLYING_LANDING:
        sithPlayerControls_ProcessJewelFlyMove(pActor, secDeltaTimeFloat);
        break;
    }
}
/* --- member 9: sithPlayerControls_ProcessGeneralMove --- */


void sithPlayerControls_ProcessGeneralMove(SithThing *pThing, f32 secDeltaTime)
{
  SithVec3Padded vecBuf0;
  SithVec3Padded vecBuf1;
  SithVec3Padded vecBuf2;
  AnimTbl tblD0;
  AnimTbl tbl110;
  SithVec3Padded vecBuf3;
  SithPhysicsInfo *phys;
  SithActorCombatState *sub;
  s32 turnMode;
  phys = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
  sub = ((SithActorCombatState *)&pThing->flags2U.flags2);
  if (((phys->thrust.x != 0.0f) || (phys->thrust.y != 0.0f)) || (phys->thrust.z != 0.0f))
  {
    phys->thrust.x = (phys->thrust.y = (phys->thrust.z = 0.0f));
  }
  phys->angularVelocity.y = 0.0f;
  sithPlayerControls_bSlideProbeActive = 0;
  sithPlayerControls_bClimbMissed = 0;
  sithPlayerActions_pCurCollidedModelFace = 0;
  sithPlayerActions_pCurCollidedModel = 0;
  sithPlayerActions_pCurCollidedSurface = 0;
  if (pThing->flags2U.flags2 & SITH_AF_IMMOBILE)
  {
    sithPlayerControls_UpdateStickTurnAndThrust();
    return;
  }
  if ((sithPlayerControls_stickTiltMag > 0.95f) && (!(input_held_buttons(0) & Z_TRIG)))
  {
    sithPlayerControls_bUseActionUsed = 1;
  }
  switch ((s32) pThing->moveStatusU.moveStatus)
  {
    case SITHPLAYERMOVE_STILL:

    case SITHPLAYERMOVE_WALKING:

    case SITHPLAYERMOVE_RUNNING:
      if (input_held_buttons(0) & U_CBUTTONS)
    {
      f32 cur;
      f32 diff;
      f32 step;
      vecBuf0.x = pThing->orient.rvec.y;
      vecBuf0.y = pThing->orient.lvec.y;
      vecBuf0.z = pThing->orient.uvec.y;
      sithCamera_SetLookTarget(&vecBuf0, 4);
      pThing->physAngVel.y = cached_dot_vec_x_f.x * (-80.0f);
      cur = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->smoothedLookY;
      diff = cur - cached_dot_vec_x_f.y;
      step = secDeltaTime * 2.1f;
      if (diff < 0.0f)
      {
        if ((-step) < diff)
        {
          F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->smoothedLookY = cur - diff;
        }
        else
        {
          F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->smoothedLookY = cur + step;
        }
      }
      else
        if (diff > 0.0f)
      {
        if (diff < step)
        {
          F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->smoothedLookY = cur - diff;
        }
        else
        {
          F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->smoothedLookY = cur - step;
        }
      }
      return;
    }
      if (g_sithPlayerControls_climbProbeState == 0)
    {
      if ((sithPlayerControls_bUseActionUsed != 0) || (input_held_buttons(0) & B_BUTTON))
      {
        s32 pr = sithPlayerActions_SearchClimbSurface(pThing, &face_mirror_a_w);
        g_sithPlayerControls_climbProbeState = pr;
        if (pr != 0)
        {
          if ((pr != 2) || (input_held_buttons(0) & B_BUTTON))
          {
            f32 px;
            f32 py;
            f32 pz;
            vecBuf1.x = -ground_plane_normal_w.x;
            vecBuf1.y = -ground_plane_normal_w.y;
            vecBuf1.z = -ground_plane_normal_w.z;
            px = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r0[1];
            vecBuf2.x = px;
            py = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r1[1];
            vecBuf2.y = py;
            pz = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r2[1];
            vecBuf2.z = pz;
            if ((((ground_plane_normal_w.x * px) + (ground_plane_normal_w.y * py)) + (ground_plane_normal_w.z * pz)) < (-0.7f))
            {
              sithCamera_SetLookTarget(&vecBuf1, 0x80);
            }
            else
            {
              sithCamera_SetLookTargetAndResetLerp(&vecBuf1, 0x80);
            }
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            sithPhysics_ResetThingMovement(pThing);
            sithThing_SetPos(pThing, &sithCollision_vecPendingThingPos);
          }
          else
          {
            g_sithPlayerControls_climbProbeState = 0;
          }
        }
        else
          if (sithPlayerControls_bUseActionUsed != 0)
        {
          if (sithPlayerControls_CheckClimbSurfaceAttach(pThing, &sithPlayerControls_vecCameraFwdXY) != 0)
          {
            sithPhysics_ResetThingMovement(pThing);
            sithPuppet_RemoveAllTracks(pThing);
            g_sithPlayerControls_climbProbeState = 4;
          }
        }
      }
    }
      if (g_sithPlayerControls_climbProbeState != 0)
    {
      f32 dot = (sithPlayerControls_vecActorFwdXY.x * sithPlayerActions_vecClimbWallNormal.x) + (sithPlayerControls_vecActorFwdXY.y * sithPlayerActions_vecClimbWallNormal.y);
      if (dot < 0.95f)
      {
        f32 rate;
        f32 negX;
        phys->angularVelocity.y = sithTime_invDeltaSeconds;
        rate = sithTime_invDeltaSeconds + ((sub->turnRate * (1.0f - dot)) * 10.0f);
        phys->angularVelocity.y = rate;
        negX = -sithPlayerControls_vecActorFwdXY.x;
        vecBuf0.x = sithPlayerControls_vecActorFwdXY.y;
        vecBuf0.y = negX;
        if (((sithPlayerControls_vecActorFwdXY.y * sithPlayerActions_vecClimbWallNormal.x) + (negX * sithPlayerActions_vecClimbWallNormal.y)) > 0.0f)
        {
          phys->angularVelocity.y = -rate;
        }
      }
      else
      {
        vecBuf0.z = 0.0f;
        vecBuf0.x = sithPlayerActions_vecClimbWallNormal.x;
        vecBuf0.y = sithPlayerActions_vecClimbWallNormal.y;
        matrix_build_from_origin_target(&pThing->orient.rvec.x, &def_plane_org_x, &vecBuf0, 0.0f);
        switch (g_sithPlayerControls_climbProbeState)
        {
          case SITH_CLIMB_PROBE_WALL_DOWN:
            sithPlayerActions_ClimbToClimb(pThing, 0);
            break;

          case SITH_CLIMB_PROBE_LEDGE_HANG:
            sithPlayerActions_ClimbToHang(pThing);
            break;

          case SITH_CLIMB_PROBE_SLOPE_WALL_DOWN:
            sithPlayerActions_ClimbToClimb(pThing, 1);
            break;

          case SITH_CLIMB_PROBE_WALL_MOUNT:
            sithPlayerControls_SnapToClimbSurfacePlane(0x2A, sithPlayerActions_pCurClimbSurface);
            if (((sithPlayerControls_stickTiltMag != 0.0f) && (sithPlayerActions_climbProbeFlags & 4)) && ((((ground_plane_normal_w.x * sithPlayerControls_vecCameraFwdXY.x) + (ground_plane_normal_w.y * sithPlayerControls_vecCameraFwdXY.y)) + (ground_plane_normal_w.z * sithPlayerControls_vecCameraFwdXY.z)) < (-0.85f)))
          {
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBING_UP;
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_CLIMBWALLUP, sithPuppet_pClimbUpAnim, -0.25f);
          }
          else
          {
            pThing->puppet_mode_view.p_thing_sbyte = 1;
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_MOUNTING_WALL;
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_MOUNTWALL, (s32) (&sithPlayerControls_PuppetCallback), 0.25f);
          }
            sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_CLIMBONTO);
            pThing->flags3U.flags3_s &= ~SITH_PF_FLOORSTICK;
            sithInventory_SetSwimmingInventory(pThing, 0);
            break;

        }

        sithPlayerControls_bClimbHandToggle = 1;
        g_sithPlayerControls_climbProbeState = 0;
      }
      break;
    }

    case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
      if (((input_held_buttons(0) & R_TRIG) && (pThing->flags_u8 == 0)) && (sithPlayerActions_HasActiveWeapon(pThing) == 0))
    {
      s32 canClimb = 0;
      if (pThing->attachFlags != 0)
      {
        if (F5_BE_U32_HI16_MASK(*((u32 *) (&pThing->attachFlags)), 6))
        {
          SithThing *other = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[F5_U32_HI16(&pThing->surfIdxU.surfIdx) & 0xFFF];
          if (other != NULL)
          {
            switch (other->state_5)
            {
              case SITH_MT_NONE:
                canClimb = 1;
                break;

              case SITH_MT_PHYSICS:
                if (((other->physVelX != 0.0f) || (other->physVelY != 0.0f)) || (other->physVelZ != 0.0f))
                {
                  canClimb = 0;
                }
                else
                {
                  canClimb = 1;
                }
                break;

              case SITH_MT_PATH:
                if (other->motionFlags & 1)
                {
                  canClimb = 0;
                }
                else
                {
                  canClimb = 1;
                }
                break;

            }

            if (canClimb != 0)
            {
              sithSurface_GetFaceVertexAndNormal(pThing->surfIdxU.surfIdx, 0, &vecBuf2);
              if (((vecBuf2.z < 0.0f) ? (-vecBuf2.z) : (vecBuf2.z)) < 0.98f)
              {
                canClimb = 0;
              }
              else
              {
                canClimb = 1;
              }
            }
          }
        }
        else
          if (pThing->attachFlags & SITH_ATTACH_SURFACE)
        {
          SurfEntry *surf = (SurfEntry *) ((pThing->surfIdxU.surfIdx * 8) + ((u32) F5_PTR(SurfEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)));
          if (!(surf->flags & 0x60000))
          {
            SithWpNorm *n = (SithWpNorm *) (((surf->normIdx & 0x3FFF) * 6) + ((u32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)));
            vecBuf2.x = ((f32) n->x) * F5_INV_FX14_F;
            vecBuf2.y = ((f32) n->y) * F5_INV_FX14_F;
            vecBuf2.z = ((f32) n->z) * F5_INV_FX14_F;
            canClimb = (vecBuf2.z < 0.98f) ? (0) : (1);
          }
        }
      }
      if (canClimb == 1)
      {
        sithPlayerActions_CanStandToCrawl(pThing);
        return;
      }
    }

    case SITHPLAYERMOVE_LAND:
      if (!(input_held_buttons(0) & Z_TRIG))
    {
      s32 flag = 0;
      sithPlayerControls_pStickyTargetThing = 0;
      if ((ctrl_state_active_latch_b != 0) && ((sithWhip_pSwingTargetThing != 0) || (sithWhip_pClimbTargetThing != 0)))
      {
        flag = 1;
      }
      turnMode = flag;
    }
      else
    {
      turnMode = 0;
    }
      if ((input_held_buttons(0) & Z_TRIG) || (turnMode != 0))
    {
      f32 dy2;
      sithPlayerControls_UpdateStickyAimTarget();
      phys->thrust.x = (phys->thrust.y = (phys->thrust.z = 0.0f));
      dy2 = 2.0f * cached_dot_vec_x_f.y;
      if ((cached_dot_vec_x_f.x < 0.0f) ? ((-cached_dot_vec_x_f.x) < dy2) : (cached_dot_vec_x_f.x < dy2))
      {
        if ((sithPlayerControls_pStickyTargetThing == 0) || (sithPlayerControls_stickyTargetDistSq > 0.0025000002f))
        {
          sithPlayerControls_bSlideProbeActive = 1;
        }
      }
      else
      {
        f32 dy2b = 2.0f * cached_dot_vec_x_f.y;
        if ((cached_dot_vec_x_f.x < 0.0f) ? (dy2b < cached_dot_vec_x_f.x) : (dy2b < (-cached_dot_vec_x_f.x)))
        {
          s32 pr;
          vecBuf2.x = -pThing->orient.rvec.y;
          vecBuf2.y = -pThing->orient.lvec.y;
          vecBuf2.z = -pThing->orient.uvec.y;
          pr = sithPlayerActions_SearchClimbSurface(pThing, &vecBuf2);
          g_sithPlayerControls_climbProbeState = pr;
          if (pr != 0)
          {
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            sithPhysics_ResetThingMovement(pThing);
            sithThing_SetPos(pThing, &sithCollision_vecPendingThingPos);
            return;
          }
          sithPlayerControls_bClimbMissed = 1;
        }
      }
      if (turnMode == 0)
      {
        phys->thrust.x = sithPlayerControls_vecStickInput.x * 0.5f;
        phys->thrust.y = sithPlayerControls_vecStickInput.y * 0.5f;
        phys->thrust.z = sithPlayerControls_vecStickInput.z * 0.5f;
        if (vec3_length(((rdVector3 *)&phys->thrust)) > 0.001f)
        {
          s32 foundAnim = 0;
          u32 count = 0;
          u32 i;
          AnimSlot *slot = (AnimSlot *)&F5_PTR(SithPuppetAnimTrack, pThing->puppetEntriesU.pool7850_array)[0].flags_u32_field_4;
          pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
          for (i = 0; i < 4U; i++, slot++)
          {
            if (slot->active != 0)
            {
              s32 aid = slot->animId;
              if (((((((aid == sithPuppet_pWalkBackRightAnim) || (aid == sithPuppet_pWalkBackLeftAnim)) || (aid == sithPuppet_pStrafeLeftAnim)) || (aid == g_sith_puppet_strafe_right_anim)) || (aid == sithPuppet_pWalkAnim)) || (aid == sithPuppet_pJogAnim)) || (aid == sithPuppet_pRunAnim))
              {
                count++;
                foundAnim = aid;
              }
            }
          }

          if (count < 2U)
          {
            s32 idx;
            tbl110.a[0] = sithPuppet_pWalkBackLeftAnim;
            tbl110.a[1] = sithPuppet_pWalkBackRightAnim;
            tbl110.a[2] = 0;
            tbl110.a[3] = 0;
            tbl110.a[4] = sithPuppet_pStrafeLeftAnim;
            tbl110.a[5] = g_sith_puppet_strafe_right_anim;
            tbl110.a[6] = sithPuppet_pStrafeLeftAnim;
            tbl110.a[7] = g_sith_puppet_strafe_right_anim;
            tblD0.a[0] = sithPuppet_pWalkBackLeftAnim;
            tblD0.a[1] = sithPuppet_pWalkBackRightAnim;
            tblD0.a[2] = 0;
            tblD0.a[3] = 0;
            tblD0.a[4] = sithPuppet_pStrafeLeftAnim;
            tblD0.a[5] = g_sith_puppet_strafe_right_anim;
            tblD0.a[6] = sithPuppet_pStrafeLeftAnim;
            tblD0.a[7] = g_sith_puppet_strafe_right_anim;
            idx = (phys->thrust.x > 0.0f) ? (1) : (0);
            if (phys->thrust.y > 0.0f)
            {
              idx |= 2;
            }
            if (((phys->thrust.x < 0.0f) ? (-phys->thrust.x) : (phys->thrust.x)) > ((phys->thrust.y < 0.0f) ? (-phys->thrust.y) : (phys->thrust.y)))
            {
              idx |= 4;
            }
            if ((tblD0.a[idx] != 0) && (tblD0.a[idx] != foundAnim))
            {
              sithPuppet_StopKey(F5_PTR(u8, pThing->puppetEntriesU.pool7850_array), F5_PTR(SithPuppetSubSlot, pThing->pSubE0)->cur_track_slot, 0.25f);
              sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_WALK, tblD0.a[idx], -0.25f);
            }
          }
        }
      }
      else
      {
        phys->angularVelocity.y = ((sub->turnRate * 8.0f) * sithPlayerControls_vecStickInput.x) * (-0.2f);
        sithPlayerControls_DriveMoveThrust(pThing);
      }
      if (input_held_buttons(0) & A_BUTTON)
      {
        if (sithPlayerControls_bJumpPressed == 0)
        {
          sithPlayerControls_bJumpPressed = 1;
          if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_WALKING)
          {
            sithPlayerActions_ClimbMove(pThing, 0.77f, 1);
            return;
          }
          if (pThing->attachFlags != 0)
          {
            if (pThing->attachFlags & SITH_ATTACH_SURFACE)
            {
              SithWpNorm *n = (SithWpNorm *) (((F5_PTR(SurfEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx].normIdx & 0x3FFF) * 6) + ((u32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)));
              vecBuf3.x = ((f32) n->x) * F5_INV_FX14_F;
              vecBuf3.y = ((f32) n->y) * F5_INV_FX14_F;
              vecBuf3.z = ((f32) n->z) * F5_INV_FX14_F;
              if ((vecBuf3.z > 0.7f) && (vecBuf3.z < 0.75f))
              {
                return;
              }
            }
            sithPlayerActions_StartSlopeSlide(pThing);
          }
        }
        return;
      }
      return;
    }

    case SITHPLAYERMOVE_LEAPFWD:
    {
      if (sithPlayerControls_stickTiltMag != 0.0f)
      {
        sithPlayerControls_UpdateStickTurnAndThrust();
      }
      if (((((((sithPlayerControls_bSlideProbeActive != 0) && (input_held_buttons(0) & A_BUTTON)) && (sithPlayerControls_stickTiltMag > 0.99f)) && (pThing->moveStatusU.moveStatus < 3U)) && (sithPlayerActions_HasActiveWeapon(pThing) == 0)) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_LEAPFWD)) && (sithPlayerActions_CanClimbOn1m(pThing) == 1))
      {
        sithPuppet_RemoveAllTracks(pThing);
        sithPhysics_ResetThingMovement(pThing);
        sithPlayerActions_ClimbOn1m(pThing);
        sithCamera_SetLookTarget(&ground_plane_normal_w, 0x20);
        return;
      }
      if ((input_held_buttons(0) & A_BUTTON) && (sithPlayerControls_bJumpPressed == 0))
      {
        sithPlayerControls_bJumpPressed = 1;
        if ((sithPlayerActions_HasActiveWeapon(pThing) == 0) && (sithPlayerActions_CanClimbOn2m(pThing) == 1))
        {
          f32 px;
          f32 py;
          f32 pz;
          sithPuppet_RemoveAllTracks(pThing);
          sithPhysics_ResetThingMovement(pThing);
          sithPlayerActions_ClimbPullUp(pThing);
          px = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r0[1];
          vecBuf3.x = px;
          py = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r1[1];
          vecBuf3.y = py;
          pz = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r2[1];
          vecBuf3.z = pz;
          if ((((ground_plane_normal_w.x * px) + (ground_plane_normal_w.y * py)) + (ground_plane_normal_w.z * pz)) > 0.0f)
          {
            sithCamera_SetLookTarget(&ground_plane_normal_w, 0x40);
          }
          else
          {
            sithCamera_SetLookTargetAndResetLerp(&ground_plane_normal_w, 0x40);
          }
          return;
        }
        if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_WALKING)
        {
          sithPlayerActions_ClimbMove(pThing, 0.77f, 1);
          return;
        }
        if ((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RUNNING) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNFORWARD))
        {
          sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_LEAPLEFT, 0, 0.0f);
          pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_LEAPFWD;
          return;
        }
        if (pThing->attachFlags != 0)
        {
          if (pThing->attachFlags & SITH_ATTACH_SURFACE)
          {
            SithWpNorm *n = (SithWpNorm *) (((F5_PTR(SurfEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx].normIdx & 0x3FFF) * 6) + ((u32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)));
            vecBuf3.x = ((f32) n->x) * F5_INV_FX14_F;
            vecBuf3.y = ((f32) n->y) * F5_INV_FX14_F;
            vecBuf3.z = ((f32) n->z) * F5_INV_FX14_F;
            if ((vecBuf3.z > 0.7f) && (vecBuf3.z < 0.75f))
            {
              return;
            }
          }
          sithPlayerActions_StartSlopeSlide(pThing);
        }
        return;
      }
      if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNFORWARD)
      {
        return;
      }
      break;
    }

  }

  switch ((s32) pThing->moveStatusU.moveStatus)
  {
    case SITHPLAYERMOVE_STILL:

    case SITHPLAYERMOVE_WALKING:

    case SITHPLAYERMOVE_RUNNING:

    case SITHPLAYERMOVE_LAND:

    case SITHPLAYERMOVE_LEAPFWD:
      sithPlayerControls_DriveMoveThrust(pThing);
      break;

    case SITHPLAYERMOVE_CRAWL_STILL:
      if ((pThing->attachFlags != 0) && (pThing->attachFlags & SITH_ATTACH_SURFACE))
    {
      if (F5_PTR(SurfEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx].flags & 0x60000)
      {
        sithPlayerActions_Crawl2Stand(pThing);
        return;
      }
    }
      if (pThing->flags_u8 == 0)
    {
      if ((input_held_buttons(0) & R_TRIG) || (sithPlayerActions_Crawl2Stand(pThing) == 0))
      {
        f32 dy2 = 2.0f * cached_dot_vec_x_f.y;
        if ((cached_dot_vec_x_f.x < 0.0f) ? ((-cached_dot_vec_x_f.x) < dy2) : (cached_dot_vec_x_f.x < dy2))
        {
          phys->thrust.y = secDeltaTime + (sub->pos.z * 0.7f);
        }
        else
        {
          f32 dy2b = 2.0f * cached_dot_vec_x_f.y;
          if ((cached_dot_vec_x_f.x < 0.0f) ? (dy2b < cached_dot_vec_x_f.x) : (dy2b < (-cached_dot_vec_x_f.x)))
          {
            phys->thrust.y = -(secDeltaTime + (sub->pos.z * 0.7f));
          }
          else
          {
            phys->thrust.y = 0.0f;
          }
        }
        if (sithPlayerControls_vecStickInput.x != 0.0f)
        {
          phys->angularVelocity.y = (sithTime_invDeltaSeconds + sub->turnRate) * (-sithPlayerControls_vecStickInput.x);
        }
        else
        {
          phys->angularVelocity.y = 0.0f;
        }
      }
    }
      break;

  }

}
/* --- member 10: sithPlayerControls_ProcessJewelFlyMove --- */


#define FABS(x) ((x) < 0.0f ? -(x) : (x))

void sithPlayerControls_ProcessJewelFlyMove(SithThing *ent, f32 secDeltaTime) {
    SithVec3Padded vec1;
    SithVec3Padded vec2;
    F5Mtx4x4Buf mtx;
    s32 can_down = 1;
    s32 can_up = 1;
    SithPlayerMotionSub *sub = ((SithPlayerMotionSub *)&ent->flags3U.flags3);
    u8 *slot;

    if (ent->puppet_mode_view.mode_code_u8_field_155 == 1) {
        return;
    }

    ent->finished_anim = SITH_COLLIDE_SPHERE;
    if (!(sub->motionFlags & 0x2000) || ent->attachFlags != 0) {
        if (ent->attachFlags != 0) {
            ent->moveStatusU.moveStatus_s = SITHPLAYERMOVE_STILL;
        } else {
            ent->moveStatusU.moveStatus_s = SITHPLAYERMOVE_FALLING;
        }
        if (sithPlayerActions_jewelFlyPuppetTrack >= 0) {
            sithPuppet_StopKey(F5_PTR(void, ent->puppetEntriesU.stop_key_s32), sithPlayerActions_jewelFlyPuppetTrack, 0.0f);
        }
        sithPlayerActions_jewelFlyPuppetTrack = -1;
        sithPlayerActions_DisableJewelFlying();
        return;
    }

    sub->thrustY = sub->thrustX = 0.0f;
    sithCollision_SearchForCollisions((F5_PTR_LOAD(&ent->inSector.pInSector, void)), ent, ((u8 *)&ent->pos), &def_plane_nrm_x, 0.09f, 0.05f, 0xA00);
    for (;;) {
        slot = sithCollision_PopStack();
        if (slot == NULL) {
            break;
        }
        if (*slot & 2) {
            can_up = 0;
            break;
        }
        if (*slot & 1) {
            can_up = 0;
            break;
        }
    }
    rs3d_draw_slot_idx--;

    vec1.x = -def_plane_nrm_x.x;
    vec1.y = -def_plane_nrm_x.y;
    vec1.z = -def_plane_nrm_x.z;
    sithCollision_SearchForCollisions((F5_PTR_LOAD(&ent->inSector.pInSector, void)), ent, ((u8 *)&ent->pos), &vec1, 0.1f, 0.05f, 0x200);
    for (;;) {
        slot = sithCollision_PopStack();
        if (slot == NULL) {
            break;
        }
        if (*slot & 2) {
            can_down = 0;
            break;
        }
        if (*slot & 1) {
            can_down = 0;
            break;
        }
    }
    rs3d_draw_slot_idx--;

    if (FABS(cached_dot_vec_x_f.x) < cached_dot_vec_x_f.y * 0.5f) {
        if (can_up != 0) {
            sub->sec_delta_time_flt = secDeltaTime * 4.0f;
        } else {
            sithPhysics_ResetThingMovement(ent);
        }
    } else if (-FABS(cached_dot_vec_x_f.x) > cached_dot_vec_x_f.y * 0.5f) {
        if (can_down != 0) {
            sub->sec_delta_time_flt = secDeltaTime * -4.0f;
        } else {
            sithPhysics_ResetThingMovement(ent);
        }
    } else {
        sub->sec_delta_time_flt = 0.0f;
        if (can_up == 0) {
            sub->velocity.z = 0.0f;
            sithPhysics_ResetThingMovement(ent);
        }
        if (can_down == 0) {
            sub->velocity.z = 0.0f;
            sithPhysics_ResetThingMovement(ent);
        }
    }

    if (sithPlayerControls_vecStickInput.x > 0.0f || sithPlayerControls_vecStickInput.x < -0.0f) {
        f32 dy = sithPlayerControls_vecStickInput.x * -80.0f * secDeltaTime;
        vec2.z = 0.0f;
        vec2.x = 0.0f;
        vec2.y = dy;
        if (dy != 0.0f) {
            rs3d_forward_then_zero_trio(&mtx, &vec2);
            sithCollision_RotateThing(ent, &mtx);
            vec2.x = ent->orient.rvec.y;
            vec2.y = ent->orient.lvec.y;
            vec2.z = ent->orient.uvec.y;
            sithCamera_SetLookTarget(&vec2, 0x100);
        }
    }

    if (input_held_buttons(0) & B_BUTTON) {
        vec2.x = 0.0f;
        vec2.y = 0.5f;
        vec2.z = 0.0f;
        math_scalar_util_5(((u8 *)&ent->orient), &vec2, &vec2);
        sub->velocity.x = vec2.x;
        sub->velocity.y = vec2.y;
        sub->velocity.z = vec2.z;
        ent->moveStatusU.moveStatus_s = SITHPLAYERMOVE_FALLING;
        sithPuppet_PlayMode(ent, SITHPUPPETSUBMODE_FALL, 0, 0.14f);
        if (sithPlayerActions_jewelFlyPuppetTrack >= 0) {
            sithPuppet_StopKey(F5_PTR(void, ent->puppetEntriesU.stop_key_s32), sithPlayerActions_jewelFlyPuppetTrack, 0.0f);
        }
        sithPlayerActions_jewelFlyPuppetTrack = -1;
        sithPlayer_pendingActionState = -1;
        sub->motionFlags = (sub->motionFlags & ~0x2000) | 1;
        sithWeapon_SaveDeselectedWeapon(ent);
        sithPlayerActions_DisableJewelFlying();
        sithInventory_SetSwimmingInventory(ent, 1);
    }
}
/* --- member 11: sithPlayerControls_ProcessJumpForwardMove --- */


void sithPlayerControls_ProcessJumpForwardMove(SithThing *pPlayerEnt, f32 secDeltaTime) {
    F5Vec3fPadded vec;
    u8 buf[0x40];
    F5Vec3fPadded vec2;
    F5Vec3fPadded spD8_s;
    s32 grabDistWord;
    s32 hitSectorEntry;
    SithPlayerMotionSub *playerMotionSub = ((SithPlayerMotionSub *)&pPlayerEnt->flags3U.flags3);
    SithActorCombatState *actorState = ((SithPlayerTurnThrustSub *)&pPlayerEnt->flags2U.flags2);

    if (pPlayerEnt->attachFlags != 0 && pPlayerEnt->moveStatusU.moveStatus == SITHPLAYERMOVE_FALLING) {
        pPlayerEnt->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
        sithPuppet_RemoveAllTracks(pPlayerEnt);
        return;
    }
    vec3_length(&playerMotionSub->velocity);
    if (playerMotionSub->velocity.z > -1.1f && playerMotionSub->velocity.z < 0.0f) {
        f32 tmpFlt;
        spD8_s.x = pPlayerEnt->orient.rvec.y;
        spD8_s.y = pPlayerEnt->orient.lvec.y;
        spD8_s.z = pPlayerEnt->orient.uvec.y;
        if (sithPuppet_bPlayerLeapForward != 0) {
            tmpFlt = -1.0f;
        } else {
            tmpFlt = sithPlayerActions_SearchForCollision(pPlayerEnt, ((rdVector3 *)&spD8_s.x), buf, &grabDistWord, &hitSectorEntry);
        }
        if (tmpFlt >= 0.0f) {
            if (input_held_buttons(0) & A_BUTTON) {
                sithPlayerControls_bJumpPressed = 1;
            }
            if (pPlayerEnt->flags_u8 == 1) {
                sithPuppet_StopForceMove(pPlayerEnt, 1);
            }
            sithPlayerActions_ActorGrabLedge(pPlayerEnt, tmpFlt, buf, grabDistWord, F5_PTR(void, hitSectorEntry));
            sithPlayerControls_bJumpPressed = 1;
            sithPhysics_ResetThingMovement(pPlayerEnt);
            return;
        }
    }
    {
    f32 zero = 0.0f;
    rdVector2 *cfgp;
    f32 sx;
    f32 sy;
    f32 c1;
    f32 c0;
    playerMotionSub->sec_delta_time_flt = zero;
    playerMotionSub->thrustY = zero;
    playerMotionSub->thrustX = zero;
    playerMotionSub->angVelZ = zero;
    playerMotionSub->turn_rate_deg = zero;
    playerMotionSub->zero_flt = zero;
    vec2.z = zero;
    vec2.x = pPlayerEnt->orient.rvec.y;
    vec2.y = pPlayerEnt->orient.lvec.y;
    vec3_normalize(((rdVector3 *)&vec2.x));
    cfgp = &sithPlayerControls_vecCameraFwdXY;
    sx = vec2.x;
    sy = vec2.y;
    c0 = cfgp->x;
    c1 = cfgp->y;
    if (sithPlayerControls_stickTiltMag != zero) {
        f32 ang;
        f32 c;
        f32 s;
        f32 x;
        f32 y;
        rdVector3 *vp;
        vec.x = sy;
        vec.y = -sx;
        if ((vec.x * c0 + (vec.y * c1)) > zero) {
            ang = frame_dt * -0.2f * F5_DEG2RAD_F;
            playerMotionSub->turn_rate_deg = -actorState->turnRate * 1.5f * frame_dt;
        } else {
            ang = frame_dt * 0.2f * F5_DEG2RAD_F;
            playerMotionSub->turn_rate_deg = actorState->turnRate * 1.5f * frame_dt;
        }
        c = __cosf(ang);
        s = math_sin(ang);
        vp = ((rdVector3 *)&pPlayerEnt->physVelX);
        x = vp->x;
        y = vp->y;
        vp->x = (c * x) + (s * y);
        vp->y = (s * x) + (c * y);
    } else {
        playerMotionSub->turn_rate_deg = zero;
    }
    }
}
/* --- member 12: sithPlayerControls_ProcessHangMove --- */


void sithPlayerControls_ProcessHangMove(u8 *pThing, f32 secDeltaTime) {
    SithVec3Padded normMove;
    u8 climbSurfPos[0x40];
    s32 outSurfIdx;
    s32 outItemIdx;
    u8 *attachedThing;
    u8 attachKeyCode;
    s32 climbDir;
    SithPhysicsInfo *physPtr;

    u32 buttonWord1, buttonWord2, rightBtnHeld, leftBtnHeld;

    attachedThing = (u8 *)F5_PTR(SithPuppetSubSlot, ((SithThing *)pThing)->pSubE0);
    attachKeyCode = ((SithPuppetSubSlot *)attachedThing)->event_slot_id_word;
    climbDir = -1;
    physPtr = ((SithPhysicsInfo *)&((SithThing *)pThing)->flags3U.flags3);
    if ((u8)(attachKeyCode - 0x1F) < 2) {
        if ((s8)attachKeyCode == 0x20) {
            if (sithPlayerControls_vecStickInput.x > 0.0f) {
                climbDir = 1;
            }
        } else {
            if (sithPlayerControls_vecStickInput.x < 0.0f) {
                climbDir = 0;
            }
        }
        if (climbDir >= 0 && sithPlayerControls_SearchForClimbSurface(pThing, &outSurfIdx, &outItemIdx, climbSurfPos, climbDir) != 0) {
            sithPuppet_climbAnimFrameRate = sithPlayerControls_stickMagnitude * 10.0f + 20.0f;
            return;
        }
        sithPuppet_StopForceMove(pThing, 1);
        return;
    }

    if (((SithThing *)pThing)->type != SITH_THING_PLAYER) {
        return;
    }

    if (cached_dot_vec_x_f.y * 0.5f > ((cached_dot_vec_x_f.x < 0.0f) ? (-cached_dot_vec_x_f.x + 0.3f) : (cached_dot_vec_x_f.x + 0.3f))) {
        if (sithPlayerActions_CanPullUp(pThing) != 0) {
            ((SithThing *)pThing)->forceMoveStartPos.x = ((SithThing *)pThing)->pos.x;
            ((SithThing *)pThing)->forceMoveStartPos.y = ((SithThing *)pThing)->pos.y;
            ((SithThing *)pThing)->forceMoveStartPos.z = ((SithThing *)pThing)->pos.z;
            ((SithThing *)pThing)->movesizeU.movesize = 4;
            ((SithThing *)pThing)->finished_anim = SITH_COLLIDE_NONE;
            ((SithThing *)pThing)->moveStatusU.moveStatus = SITHPLAYERMOVE_PULLINGUP;
            ((SithThing *)pThing)->flags3U.flags3 = (((SithThing *)pThing)->flags3U.flags3 & ~SITH_PF_ALIGNED) | 0x40U;
            sithThing_DetachThing(pThing);
            sithPuppet_RemoveAllTracks(pThing);
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_MOUNTLEDGE, 0, 0.14f);
            sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_CLIMBONTO);
        }
        return;
    }

    if (cached_dot_vec_x_f.y * 0.5f < -((cached_dot_vec_x_f.x < 0.0f) ? (-cached_dot_vec_x_f.x + 0.3f) : (cached_dot_vec_x_f.x + 0.3f))) {
        goto do_jump;
    }
    buttonWord1 = input_held_buttons(0);
    buttonWord2 = input_held_buttons(0);
    rightBtnHeld = (buttonWord1 >> 15) & 1;
    leftBtnHeld = (buttonWord2 >> 14) & 1;
    if (rightBtnHeld | leftBtnHeld) {
do_jump:
        if (sithPlayerControls_bJumpPressed == 0) {
            sithPlayerActions_UnmountWall(pThing);
            sithPlayerControls_bJumpPressed = 1;
            return;
        }
    }

    if ((cached_dot_vec_x_f.y * 0.5f < 0.0f ? -(cached_dot_vec_x_f.y * 0.5f) : (cached_dot_vec_x_f.y * 0.5f)) < cached_dot_vec_x_f.x) {
        normMove.x = ((SithThing *)pThing)->orient.rvec.x;
        normMove.y = ((SithThing *)pThing)->orient.lvec.x;
        normMove.z = ((SithThing *)pThing)->orient.uvec.x;
        if (sithPlayerControls_SearchForClimbSurface(pThing, &outSurfIdx, &outItemIdx, climbSurfPos, 1) == 0) {
            return;
        }
        sithPuppet_RemoveAllTracks(pThing);
        ((SithThing *)pThing)->movesizeU.movesize = 0;
        ((SithThing *)pThing)->forceMoveStartPos.x = ((SithThing *)pThing)->pos.x;
        ((SithThing *)pThing)->forceMoveStartPos.y = ((SithThing *)pThing)->pos.y;
        ((SithThing *)pThing)->forceMoveStartPos.z = ((SithThing *)pThing)->pos.z;
        sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_HANGSHIMRIGHT, 0, 0.14f);
        sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_CLIMBHANDRIGHT);
        sithPlayerActions_pCurCollidedSurface = outSurfIdx;
        if (outItemIdx != 0) {
            sithThing_AttachThingToThingFace(pThing, sithPlayerActions_pCurCollidedSurface, climbSurfPos, 0);
        } else {
            sithThing_AttachThingToClimbSurface(pThing, sithPlayerActions_pCurCollidedSurface, 0);
        }
        return;
    }

    {
        f32 v = cached_dot_vec_x_f.y * 0.5f;
        f32 vx = cached_dot_vec_x_f.x;
        if (v < 0.0f) {
            if (vx < v) {
                goto do_left;
            }
            *(u32 *)&physPtr->thrust.x = 0;
        } else {
            if (vx < -v) {
do_left:
            normMove.x = -((SithThing *)pThing)->orient.rvec.x;
            normMove.y = -((SithThing *)pThing)->orient.lvec.x;
            normMove.z = -((SithThing *)pThing)->orient.uvec.x;
            if (sithPlayerControls_SearchForClimbSurface(pThing, &outSurfIdx, &outItemIdx, climbSurfPos, 0) == 0) {
                return;
            }
            sithPuppet_RemoveAllTracks(pThing);
            ((SithThing *)pThing)->movesizeU.movesize = 0;
            ((SithThing *)pThing)->forceMoveStartPos.x = ((SithThing *)pThing)->pos.x;
            ((SithThing *)pThing)->forceMoveStartPos.y = ((SithThing *)pThing)->pos.y;
            ((SithThing *)pThing)->forceMoveStartPos.z = ((SithThing *)pThing)->pos.z;
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_HANGSHIMLEFT, 0, 0.14f);
            sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_CLIMBHANDLEFT);
            sithPlayerActions_pCurCollidedSurface = outSurfIdx;
            if (outItemIdx != 0) {
                sithThing_AttachThingToThingFace(pThing, sithPlayerActions_pCurCollidedSurface, climbSurfPos, 0);
            } else {
                sithThing_AttachThingToClimbSurface(pThing, sithPlayerActions_pCurCollidedSurface, 0);
            }
        } else {
            *(u32 *)&physPtr->thrust.x = 0;
        }
    }
    }
}
/* --- member 13: sithPlayerControls_CheckWaterLedge --- */


s32 sithPlayerControls_CheckWaterLedge(SithThing *pThing) {
    SithVec3Padded thingPosVec;
    SithVec3Padded thingOrientVec;
    SithVec3Padded negOrientVec;
    SithVec3Padded surfNormalVec;
    SithVec3Padded correctedPosVec;
    f32 orientZFloat;
    f32 surfNormalXFloat;
    f32 posZFloat;
    f32 orientXFloat;
    f32 hitNormalXFloat;
    f32 orientYFloat;
    f32 surfNormalYFloat;
    f32 hitNormalZFloat;
    f32 surfNormalZFloat;
    f32 hitNormalYFloat;
    f32 normalDot;
    s16 vertZWord;
    s16 maxVertZRaw;
    s32 hitWordF4;
    s32 sectorWordA;
    s32 sectorWordB;
    s32 sectorWordC;
    s32 snapResult;
    u16 *vertIndices;
    u16 vertWordA;
    SithSurfaceItemRec *pWpItemRec;
    SithSurfRec *pHitNode;
    SithDrawHitMerged *hit;
    WaterSurfVecS16 *pSurfNormalRec;
    s32 flg;
    f32 c_b;
    f32 c_a;
    snapResult = 0;
    if (!(pThing->flags3U.flags3_s & SITH_PF_ONWATERSURFACE)) {
        return 0;
    }
    thingPosVec.x = pThing->pos.x;
    thingPosVec.y = pThing->pos.y;
    posZFloat = pThing->pos.z;
    thingPosVec.z = posZFloat;
    orientXFloat = pThing->orient.rvec.y;
    orientZFloat = pThing->orient.uvec.y;
    orientYFloat = pThing->orient.lvec.y;
    thingOrientVec.x = orientXFloat;
    thingOrientVec.y = orientYFloat;
    thingOrientVec.z = orientZFloat;
    negOrientVec.x = -orientXFloat;
    negOrientVec.y = -orientYFloat;
    negOrientVec.z = -orientZFloat;
    if (orientZFloat != 0.0f) {
        return 0;
    }
    c_b = 0.051f;
    c_a = 0.019f;
    thingPosVec.z = posZFloat + 0.07f;
    sectorWordA = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, &pThing->pos.x, &thingPosVec, 0.0f);
    flg = 0x801;
    if (sectorWordA == 0) {
        return 0;
    }
    sithCollision_SearchForCollisions(((u32)sectorWordA), pThing, &thingPosVec, &thingOrientVec, c_a, c_b, flg);
    while ((hit = sithCollision_PopStack()) != NULL) {
        if (hit->flags & 2) {
            pHitNode = F5_PTR(void, hit->hit_target_ptr);
            if ((pHitNode != NULL) && (pHitNode->flags & SITH_SURFACE_WATERLEDGE)) {
                u32 idx = pHitNode->norm_idx & SITH_SURF_NRM_IDX_MASK;
                WaterSurfVecS16 *norms = F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals);
                pSurfNormalRec = (WaterSurfVecS16 *)((idx * 6) + (s32)norms);
                surfNormalXFloat = (f32) (s32) pSurfNormalRec->x * F5_INV_FX14_F;
                surfNormalVec.x = surfNormalXFloat;
                surfNormalYFloat = (f32) (s32) pSurfNormalRec->y * F5_INV_FX14_F;
                surfNormalVec.y = surfNormalYFloat;
                surfNormalZFloat = (f32) (s32) pSurfNormalRec->z * F5_INV_FX14_F;
                surfNormalVec.z = surfNormalZFloat;
                if (((negOrientVec.x * surfNormalXFloat) + (negOrientVec.y * surfNormalYFloat) + (negOrientVec.z * surfNormalZFloat)) > 0.87f) {
                    maxVertZRaw = -0x8000;
                    vertIndices = link_word_tile_cell_lookup(pHitNode);
                    do {
                        vertWordA = *vertIndices;
                        vertZWord = F5_PTR(WaterSurfVecS16, ((vertWordA & 0x7FFF) * 6) + (s32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts))->z;
                        vertIndices += 1;
                        if (maxVertZRaw < vertZWord) {
                            maxVertZRaw = vertZWord;
                        }
                    } while (!(vertWordA & 0x8000));
                    correctedPosVec.x = pThing->pos.x;
                    correctedPosVec.y = pThing->pos.y;
                    correctedPosVec.z = ((f32) (s32) maxVertZRaw * F5_INV_FX8_F) - 0.095f;
                    sectorWordB = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, &pThing->pos.x, &correctedPosVec, 0.0f);
                    if (sectorWordB == 0) {
                        return 0;
                    }
                    pThing->pos.x = correctedPosVec.x;
                    pThing->pos.y = correctedPosVec.y;
                    pThing->pos.z = correctedPosVec.z;
                    if (sectorWordB != pThing->inSector.sectorIndex) {
                        sithThing_ExitSector(pThing);
                        sithThing_EnterSector(pThing, sectorWordB, 1, 0);
                    }
                    snapResult = 1;
                    break;
                }
            }
        }
    }
    rs3d_draw_slot_idx -= 1;
    if (snapResult == 0) {
        c_b = 0.05f;
        c_a = 0.1f;
        thingPosVec.x = pThing->pos.x;
        thingPosVec.y = pThing->pos.y;
        thingPosVec.z = pThing->pos.z + 0.02f;
        sectorWordC = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, &pThing->pos.x, &thingPosVec, 0.0f);
        if (sectorWordC != 0) {
            sithCollision_SearchForCollisions(((u32)sectorWordC), pThing, &thingPosVec, &thingOrientVec, c_a, c_b, flg);
            while ((hit = sithCollision_PopStack()) != NULL) {
                if ((hit->flags & 0x20) && (hitWordF4 = hit->flags_s32, pWpItemRec = F5_PTR(SithSurfaceItemRec, ((hitWordF4 & 0xFFFF) * 2) + (s32)F5_PTR(SithSurfaceItemRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals)), ((pWpItemRec->flags_u8 & 4) != 0))) {
                    WaterSurfVecS16 *norms = F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals);
                    hitNormalXFloat = (f32) (s32) norms[pWpItemRec->norms_idx].x * F5_INV_FX14_F;
                    correctedPosVec.x = hitNormalXFloat;
                    hitNormalYFloat = (f32) (s32) norms[pWpItemRec->norms_idx].y * F5_INV_FX14_F;
                    correctedPosVec.y = hitNormalYFloat;
                    hitNormalZFloat = (f32) (s32) norms[pWpItemRec->norms_idx].z * F5_INV_FX14_F;
                    correctedPosVec.z = hitNormalZFloat;
                    normalDot = (negOrientVec.x * hitNormalXFloat) + (negOrientVec.y * hitNormalYFloat) + (negOrientVec.z * hitNormalZFloat);
                    if (hitWordF4 & 0x40000000) {
                        normalDot = -normalDot;
                    }
                    if (normalDot > 0.87f) {
                        snapResult = 2;
                        break;
                    }
                }
            }
            rs3d_draw_slot_idx -= 1;
        }
    }
    return snapResult;
}
/* --- member 14: sithPlayerControls_SearchForClimbSurface --- */


s32 sithPlayerControls_SearchForClimbSurface(SithThing *actor, F5_PTR_CELL(SithSurfRec) *out_surf, F5_PTR_CELL(u8) *out_item, f32 *out_pos, s32 dir_flag) {
    SithVec3Padded norm_surf;
    SithVec3Padded probe_pos;
    SithVec3Padded fwd_dir;
    SithVec3Padded side_dir;
    SithVec3Padded norm_actor;
    s32 found;
    s32 blocked;
    s32 sector;
    s32 flags;
    SithDrawHitMerged *hit;

    fwd_dir.x = actor->orient.rvec.y;
    fwd_dir.y = actor->orient.lvec.y;
    fwd_dir.z = actor->orient.uvec.y;
    side_dir.x = actor->orient.rvec.x;
    side_dir.y = actor->orient.lvec.x;
    side_dir.z = actor->orient.uvec.x;
    found = 0;
    if (dir_flag == 0) {
        side_dir.x = -side_dir.x;
        side_dir.y = -side_dir.y;
        side_dir.z = -side_dir.z;
    }

    probe_pos.x = actor->pos.x + (side_dir.x * 0.03f);
    probe_pos.y = actor->pos.y + (side_dir.y * 0.03f);
    probe_pos.z = actor->pos.z + (side_dir.z * 0.03f) + 0.12f;

    sector = sithCollision_FindSectorAtThing(actor->inSector.sectorIndex, &actor->pos, &probe_pos, 0);
    if (sithCollision_bFoundHit != 0) {
        return 0;
    }

    flags = 0xA00;
    sithCollision_SearchForCollisions(((u32)sector), actor, &probe_pos, &fwd_dir, 0.1f, 0.005f, flags);
    while ((hit = sithCollision_PopStack()) != NULL) {
        if (hit->flags & 2) {
            SithSurfRec *surf = F5_PTR(SithSurfRec, hit->hit_target_ptr);
            if ((surf != NULL) && (surf->flags & 0x01000000)) {
                SithWpNorm *n2;

                norm_surf.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[surf->norm_idx & SITH_SURF_NRM_IDX_MASK].x * F5_INV_FX14_F;
                norm_surf.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[surf->norm_idx & SITH_SURF_NRM_IDX_MASK].y * F5_INV_FX14_F;
                norm_surf.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[surf->norm_idx & SITH_SURF_NRM_IDX_MASK].z * F5_INV_FX14_F;

                n2 = F5_PTR(SithWpNorm, ((F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[actor->surfIdxU.surfIdx].norm_idx & 0x3FFF) * 6) + (s32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals));
                norm_actor.x = (f32)n2->x * F5_INV_FX14_F;
                norm_actor.y = (f32)n2->y * F5_INV_FX14_F;
                norm_actor.z = (f32)n2->z * F5_INV_FX14_F;

                if (!((norm_surf.x * norm_actor.x + norm_surf.y * norm_actor.y + norm_surf.z * norm_actor.z) < 0.9f)) {
                    out_pos[0] = hit->hit_pos.x;
                    out_pos[1] = hit->hit_pos.y;
                    out_pos[2] = hit->hit_pos.z;
                    found = 1;
                    F5_PTR_STORE(out_surf, SithSurfRec, surf);
                    F5_PTR_STORE(out_item, u8, NULL);
                    break;
                }
            }
        } else if ((hit->flags & 1) && (actor->attachFlags & SITH_ATTACH_THINGFACE)) {
            u32 val = hit->climbSurfMeta;
            if ((val >> 16) == (actor->surfIdxU.surfIdx >> 16)) {
                if (val & 0x4000) {
                    out_pos[0] = hit->hit_pos.x;
                    out_pos[1] = hit->hit_pos.y;
                    out_pos[2] = hit->hit_pos.z;
                    found = 1;
                    F5_PTR_STORE(out_surf, SithSurfRec, (SithSurfRec *)val);
                    F5_PTR_STORE(out_item, u8, F5_PTR(u8, ((WorldCtx *)world_ptr)->things) + (((val & 0x0FFF0000) >> 16) * 0x1FC));
                    break;
                }
            }
        }
    }

    rs3d_draw_slot_idx--;
    if (found != 0) {
        blocked = 0;
        flags = 0xA00;
        sithCollision_SearchForCollisions(actor->inSector.pInSector, actor, &actor->pos, &side_dir, 0.06f, (f32)actor->movesizeU.movesize * F5_INV_FX13_F, flags);
        while ((hit = sithCollision_PopStack()) != NULL) {
            if (hit->flags & 2) {
                blocked = 1;
                break;
            } else if ((hit->flags & 1) && (hit->id_s32 != 0) && (actor->attachFlags & SITH_ATTACH_THINGFACE)) {
                blocked = 1;
                break;
            }
        }
        rs3d_draw_slot_idx--;
        if (blocked != 0) {
            return 0;
        }
    }
    return found;
}
/* --- member 15: sithPlayerControls_ProbeClimbSide --- */
/* profile: gcc295_fpfix_o2_r4k_asn64 | rodata: 0x410b8af0:36 */


void *sithPlayerControls_ProbeClimbSide(SithThing *pActor, s32 probeModeWord, u8 *pSideOutByte) {
    SithVec3Padded p_base;
    SithVec3Padded v_dir;
    SithVec3Padded v_side;
    SithVec3Padded p_probe;
    SithVec3Padded p_other;
    SithVec3Padded v_fwd;
    SithVec3Padded v_up;
    SithVec3Padded v_right;
    SithSurfRec *found;
    f32 dist_a;
    f32 dist_b;
    void *sector;
    s32 i;
    Rs3dDrawSlot *hit;
    s32 flags;

    found = NULL;
    dist_a = 0.0f;
    dist_b = 0.0f;

    v_fwd.x = pActor->orient.rvec.z;
    v_fwd.y = pActor->orient.lvec.z;
    v_fwd.z = pActor->orient.uvec.z;

    v_up.x = pActor->orient.rvec.y;
    v_up.y = pActor->orient.lvec.y;
    v_up.z = pActor->orient.uvec.y;

    v_right.x = pActor->orient.rvec.x;
    v_right.y = pActor->orient.lvec.x;
    v_right.z = pActor->orient.uvec.x;

    switch (probeModeWord) {
    case SITH_CLIMB_DIR_UP:
    case SITH_CLIMB_DIR_DOWN:
        if (sithPlayerControls_bClimbHandToggle != 0) {
            dist_a = 0.12f;
            dist_b = 0.04f;
            v_dir.x = v_fwd.x;
            v_dir.y = v_fwd.y;
            v_dir.z = v_fwd.z;
            v_side.x = v_right.x;
            v_side.y = v_right.y;
            v_side.z = v_right.z;
        } else {
            *pSideOutByte = 0;
            return F5_PTR(void, ((s32)((WorldCtx *)world_ptr)->head_base) + pActor->surfIdxU.surfIdx_s * 8);
        }
        break;
    case SITH_CLIMB_DIR_RIGHT:
    case SITH_CLIMB_DIR_LEFT:
        dist_a = 0.06f;
        v_dir.x = v_right.x;
        v_dir.y = v_right.y;
        v_dir.z = v_right.z;
        if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_LEFT || pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_RIGHT) {
            dist_a = 0.044f;
        }
        dist_b = 0.09f;
        v_side.x = v_fwd.x;
        v_side.y = v_fwd.y;
        v_side.z = v_fwd.z;
        break;
    }

    p_base.x = pActor->pos.x + v_fwd.x * 0.01f;
    p_base.y = pActor->pos.y + v_fwd.y * 0.01f;
    p_base.z = pActor->pos.z + v_fwd.z * 0.01f;

    sector = F5_PTR(void, sithCollision_FindSectorAtThing(F5_PTR(void, pActor->inSector.pInSector), ((F5Vec3f *)&pActor->pos), &p_base, 0.0f));
    if (sithCollision_bFoundHit != 0) {
        *pSideOutByte = 1;
        return NULL;
    }

    if ((probeModeWord & 1) == 0) {
        v_dir.x = -v_dir.x;
        v_dir.y = -v_dir.y;
        v_dir.z = -v_dir.z;
    }

    {
        f32 cx = p_base.x + v_dir.x * dist_a;
        f32 cy = p_base.y + v_dir.y * dist_a;
        f32 cz = p_base.z + v_dir.z * dist_a;

        v_side.x *= dist_b;
        v_side.y *= dist_b;
        v_side.z *= dist_b;

        p_other.x = cx - v_side.x;
        p_other.y = cy - v_side.y;
        p_other.z = cz - v_side.z;

        p_probe.x = cx + v_side.x;
        p_probe.y = cy + v_side.y;
        p_probe.z = cz + v_side.z;
    }

    flags = 0x203;
    for (i = 0; i < 2; i++) {
        void *s;

        *pSideOutByte = 0;
        s = F5_PTR(void, sithCollision_FindSectorAtThing(sector, (F5Vec3f *)&p_base, &p_probe, 0.0f));
        found = NULL;
        if (sithCollision_bFoundHit != 0) {
            *pSideOutByte = 1;
            break;
        }
        sithCollision_SearchForCollisions(s, pActor, &p_probe, &v_up, 0.064f, 0.002f, flags);
        while ((hit = sithCollision_PopStack()) != NULL) {
            if (hit->hit_kind_view.kind & 2) {
                if (((SithSurfRec *)hit->hit_surf_view.surf) != NULL && (((SithSurfRec *)hit->hit_surf_view.surf)->flags & SITH_SURFACE_CLIMBABLE)) {
                    found = ((SithSurfRec *)hit->hit_surf_view.surf);
                    *pSideOutByte = 0;
                    break;
                }
                *pSideOutByte = 1;
            }
        }
        rs3d_draw_slot_idx--;
        if (found == NULL) {
            break;
        }
        p_probe.x = p_other.x;
        p_probe.y = p_other.y;
        p_probe.z = p_other.z;
    }

    if (probeModeWord == 2) {
        flags = 0xA00;
        *pSideOutByte = 0;
        sithCollision_SearchForCollisions(F5_PTR(void, pActor->inSector.pInSector), pActor, &p_base, &v_dir, dist_a, 0.02f, flags);
        while ((hit = sithCollision_PopStack()) != NULL) {
            if (hit->hit_kind_view.kind & 2) {
                if (((SithSurfRec *)hit->hit_surf_view.surf) != NULL && (((SithSurfRec *)hit->hit_surf_view.surf)->flags & SITH_SURFACE_ISFLOOR)) {
                    sithPlayerControls_bJumpPressed = 1;
                    rs3d_draw_slot_idx--;
                    *pSideOutByte = 1;
                    return NULL;
                }
                if (((SithSurfRec *)hit->hit_surf_view.surf) != found) {
                    *pSideOutByte = 1;
                    break;
                }
            } else if (hit->hit_kind_view.kind & 1) {
                *pSideOutByte = 1;
                break;
            }
        }
        rs3d_draw_slot_idx--;
        if (*pSideOutByte != 0) {
            found = NULL;
        }
    }

    return found;
}
/* --- member 16: sithPlayerControls_TryBoardVehicle --- */


s32 sithPlayerControls_TryBoardVehicle(SithThing *pThing, u8 bBoardFlag, u8 extraFlagByte)
{
  f32 valF[16];
  f32 valF2[16];
  f32 v2[16];
  SithThing *picked = (void *) 0;
  s32 match_type = 0;
  SithThing *found;
  s32 *pCamRecPtr;
  SithActorHitSlot *hit;
  s32 ok;
  s32 id;
  if (sithInventory_GetCurrentWeapon(pThing) != 0)
  {
    return 0;
  }
  if (sithWeapon_IsMountingWeapon(pThing) != 0)
  {
    return 0;
  }
  found = (void *) 0;
  valF[0] = pThing->orient.rvec.y;
  valF[1] = pThing->orient.lvec.y;
  valF[2] = pThing->orient.uvec.y;
  sithCollision_SearchForCollisions(pThing->inSector.pInSector, pThing, &pThing->pos.x, valF, ((f32) pThing->movesizeU.movesize) * F5_INV_FX12_F, ((f32) pThing->movesizeU.movesize) * F5_INV_FX12_F, 0xA00);
  while (1)
  {
    hit = sithCollision_PopStack();
    if (hit == NULL)
    {
      break;
    }
    if (((hit->flags & 1) && (F5_PTR(SithThing, hit->actor) != pThing)) && ((F5_PTR(SithThing, hit->actor)->aux90U.aux90 & 7) == 1))
    {
      id = F5_PTR(ActorDef, F5_PTR(SithThing, hit->actor)->aux88U.aux88)->id & 0xFFF;
      if ((id == 0x469) | (id == 0x87))
      {
        found = F5_PTR(SithThing, hit->actor);
        match_type = 1;
        break;
      }
      else
        if (id == 0x6F2)
      {
        found = F5_PTR(SithThing, hit->actor);
        match_type = 3;
        break;
      }
    }
  }

  rs3d_draw_slot_idx--;
  if (match_type == 0)
  {
    return 0;
  }
  ok = 0;
  switch (match_type)
  {
    case SITH_BOARD_VEHICLE_JEEP:
    {
      f32 d;
      u32 idx;
      valF2[0] = pThing->orient.rvec.y;
      valF2[1] = pThing->orient.lvec.y;
      valF2[2] = pThing->orient.uvec.y;
      v2[0] = found->orient.rvec.x;
      v2[1] = found->orient.lvec.x;
      v2[2] = found->orient.uvec.x;
      if ((((valF2[0] * v2[0]) + (valF2[1] * v2[1])) + (valF2[2] * v2[2])) < F5_INV_SQRT2_F)
      {
        return 0;
      }
      v2[0] = found->orient.rvec.y;
      v2[1] = found->orient.lvec.y;
      v2[2] = found->orient.uvec.y;
      d = ((v2[0] * (pThing->pos.x - found->pos.x)) + (v2[1] * (pThing->pos.y - found->pos.y))) + (v2[2] * (pThing->pos.z - found->pos.z));
      if ((d < (-0.1f)) | (d > 0.07f))
      {
        return 0;
      }
      idx = 0;
      while (idx < sithPlayer_numPlayers)
      {
        id = F5_PTR(ActorDef, ((SithThing *)actor_rec_ptr_arr[idx])->aux88U.aux88p)->id & 0xFFF;
        if ((id == 0x198) || (id == 0x199))
        {
          picked = (SithThing *)actor_rec_ptr_arr[idx];
          ok = 1;
          break;
        }
        idx++;
      }

      if (!ok)
      {
        return 0;
      }
      if (!extraFlagByte)
      {
        return 5;
      }
      {
        s32 r0;
        s32 diff_room;
        sithPlayerControls_bActionHeld = 1;
        g_sithPlayerControls_pBoardedVehicleThing = (F5Ptr32)(u32)found;
        aux88_attach_table_lazy_alloc(((ActorDef **)&picked->aux88U.aux88p));
        sithCamera_RestoreExtCamera();
        r0 = pThing->inSector.sectorIndex;
        pThing->alpha = 0xFF;
        diff_room = r0 != found->inSector.sectorIndex;
        if (diff_room)
        {
          sithCog_SectorSendMessageEx(r0, pThing, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
        }
        sithPlayer_HidePlayer(sithPlayer_curActorSlotIdx);
        found->flagsU.flags_s |= SITH_TF_DISABLED;
        sithThing_ExitSector(picked);
        picked->health = pThing->health;
        sithPlayer_SetLocalPlayer(idx);
        sithPlayer_ShowPlayer(idx);
        sithThing_SetPosAndOrient(picked, &found->pos.x, &found->orient.rvec.x);
        sithThing_EnterSector(picked, found->inSector.sectorIndex, 1, !diff_room);
        while (F5_PTR(SithThing, found->pAttachedThing) != NULL)
        {
          SithThing *ch = F5_PTR(SithThing, found->pAttachedThing);
          u16 old = ch->attachFlags;
          sithThing_DetachThing(ch);
          sithThing_AttachThingToThing(ch, picked);
          old = (old >> 3) & 1;
          ch->attachFlags = old | ch->attachFlags;
        }

        sithPuppet_SetArmedMode(picked, 0);
        sithPhysics_FindFloor(picked, 1);
        sithCamera_SetCameraFocus(player_camera_records_base, picked, 0);
        sithCamera_SetCameraFocus(player_camera_records_base - 0x7FE, picked, 0);
        picked->moveStatusU.moveStatus_s = SITHPLAYERMOVE_JEEP_BOARDING;
        picked->alpha = 0xFF;
        sithPuppet_PlayMode(picked, SITHPUPPETSUBMODE_PUSHITEM, (void *) sithVehicleControls_PuppetCallback, 0.0f);
        picked->puppet_mode_view.p_thing_sbyte = 1;
        sithInventory_SetSwimmingInventory(picked, 0);
        sithCog_ThingSendMessageEx(picked, pThing, SITHCOG_MSG_BOARDED, 0, 0, 0, 0);
        sithCog_ThingSendMessageEx(found, picked, SITHCOG_MSG_BOARDED, 0, 0, 0, 0);
        if (found->entry_flags_word != (-1.0f))
        {
          s32 h = world_tag_record_find(((F5_PTR(ActorDef, found->aux88U.aux88p)->id & 0xFFF) == 0x87) ? (0x10A) : (0x10B));
          picked->entry_flags_word = (f32) sithThing_AddSwapEntry(picked, sithModel_GetMeshIndex(picked, 0xC), h, 0);
        }
        sithVehicleControls_sendActivateMessage(picked);
        if (pThing->flags2U.flags2_s & SITH_AF_INVULNERABLE)
        {
          picked->flags2U.flags2_s |= SITH_AF_INVULNERABLE;
        }
        else
        {
          picked->flags2U.flags2_s &= ~SITH_AF_INVULNERABLE;
        }
        if (pThing->flags2U.flags2_s & SITH_AF_POISONED)
        {
          picked->flags2U.flags2_s |= SITH_AF_POISONED;
        }
        else
        {
          picked->flags2U.flags2_s &= ~SITH_AF_POISONED;
        }
        return 1;
      }
    }

    case SITH_BOARD_VEHICLE_MINECAR:
    {
      f32 dot;
      f32 d;
      u32 idx;
      v2[0] = pThing->orient.rvec.y;
      v2[1] = pThing->orient.lvec.y;
      v2[2] = pThing->orient.uvec.y;
      valF2[0] = found->orient.rvec.x;
      valF2[1] = found->orient.lvec.x;
      valF2[2] = found->orient.uvec.x;
      dot = ((v2[0] * valF2[0]) + (v2[1] * valF2[1])) + (v2[2] * valF2[2]);
      if ((dot < 0.0f) ? ((-dot) < F5_INV_SQRT2_F) : (dot < F5_INV_SQRT2_F))
      {
        return 0;
      }
      v2[0] = found->orient.rvec.y;
      v2[1] = found->orient.lvec.y;
      v2[2] = found->orient.uvec.y;
      d = ((v2[0] * (pThing->pos.x - found->pos.x)) + (v2[1] * (pThing->pos.y - found->pos.y))) + (v2[2] * (pThing->pos.z - found->pos.z));
      if ((d < (-0.07f)) | (d > 0.07f))
      {
        return 0;
      }
      idx = 0;
      while (idx < sithPlayer_numPlayers)
      {
        if (((SithThing *)actor_rec_ptr_arr[idx])->mode_code_u8_field_9 == 0x10)
        {
          picked = (SithThing *)actor_rec_ptr_arr[idx];
          ok = 1;
          break;
        }
        idx++;
      }

      if (!ok)
      {
        return 0;
      }
      if (!extraFlagByte)
      {
        return 5;
      }
      {
        s32 r0;
        s32 diff_room;
        sithPlayerControls_bActionHeld = 1;
        g_sithPlayerControls_pBoardedVehicleThing = (F5Ptr32)(u32)found;
        aux88_attach_table_lazy_alloc(((ActorDef **)&picked->aux88U.aux88p));
        sithCamera_RestoreExtCamera();
        r0 = pThing->inSector.sectorIndex;
        pThing->alpha = 0xFF;
        diff_room = r0 != found->inSector.sectorIndex;
        if (diff_room)
        {
          sithCog_SectorSendMessageEx(r0, pThing, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
        }
        sithPlayer_HidePlayer(sithPlayer_curActorSlotIdx);
        found->flagsU.flags_s |= SITH_TF_DISABLED;
        sithThing_ExitSector(picked);
        picked->health = pThing->health;
        sithPlayer_SetLocalPlayer(idx);
        sithPlayer_ShowPlayer(idx);
        sithThing_SetPosAndOrient(picked, &found->pos.x, &found->orient.rvec.x);
        sithThing_EnterSector(picked, found->inSector.sectorIndex, 1, !diff_room);
        sithPuppet_SetArmedMode(picked, 0);
        sithPhysics_FindFloor(picked, 1);
        sithCamera_SetCameraFocus(player_camera_records_base, picked, 0);
        pCamRecPtr = player_camera_records_base - 0x7FE;
        sithCamera_SetCameraFocus(pCamRecPtr, picked, 0);
        (*picked).moveStatusU.moveStatus_s = SITHPLAYERMOVE_MINECAR_BOARDING;
        picked->alpha = 0xFF;
        if (bBoardFlag)
        {
          picked->moveStatusU.moveStatus_s = SITHPLAYERMOVE_MINECAR_IDLE;
        }
        else
        {
          if (dot > 0.0f)
          {
            sithPuppet_PlayMode(picked, SITHPUPPETSUBMODE_HOPLEFT, (void *) sithVehicleControls_PuppetCallback, 0.0f);
          }
          else
          {
            sithPuppet_PlayMode(picked, SITHPUPPETSUBMODE_HOPRIGHT, (void *) sithVehicleControls_PuppetCallback, 0.0f);
          }
          picked->puppet_mode_view.p_thing_sbyte = 1;
          sithVehicleControls_sendActivateMessage(picked);
        }
        sithInventory_SetSwimmingInventory(picked, 0);
        sithCog_ThingSendMessageEx(picked, pThing, SITHCOG_MSG_BOARDED, 0, 0, 0, 0);
        sithCog_ThingSendMessageEx(found, picked, SITHCOG_MSG_BOARDED, 0, 0, 0, 0);
        if (pThing->flags2U.flags2_s & SITH_AF_INVULNERABLE)
        {
          picked->flags2U.flags2_s |= SITH_AF_INVULNERABLE;
        }
        else
        {
          picked->flags2U.flags2_s &= ~SITH_AF_INVULNERABLE;
        }
        if (pThing->flags2U.flags2_s & SITH_AF_POISONED)
        {
          picked->flags2U.flags2_s |= SITH_AF_POISONED;
        }
        else
        {
          picked->flags2U.flags2_s &= ~SITH_AF_POISONED;
        }
        return 1;
      }
    }

  }

  return 0;
}
/* --- member 17: sithPlayerControls_RotateAimJoints --- */

void sithPlayerControls_RotateAimJoints(SithThing *pThing, f32 pitchFloat, f32 yawFloat) {
    s32 val;
    s32 idx;
    SithVec3Padded vec;

    val = sithInventory_GetCurrentWeapon(pThing);
    if ((pitchFloat == 0.0f) & (yawFloat == 0.0f)) {
        sithPlayerControls_CenterActorOrientation(pThing);
        return;
    }
    aux88_attach_table_lazy_alloc(&pThing->aux88U.aux88b);
    switch (val) {
        case SITHWEAPON_PISTOL:
        case SITHWEAPON_TOKAREV:
        case SITHWEAPON_MAUSER:
        case SITHWEAPON_COMTOKAREV:
        case SITHWEAPON_COMMAUSER:
            yawFloat += 3.0f;
            pitchFloat += -6.0f;
            idx = sithThing_GetThingJointIndex(pThing, 0xB);
            if (idx >= 0) {
                if (pitchFloat > 80.0f) {
                    pitchFloat = 80.0f;
                }
                if (pitchFloat < -80.0f) {
                    pitchFloat = -80.0f;
                }
                F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[idx].y = pitchFloat;
                F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[idx].z = pitchFloat * -0.5f;
            }
            idx = sithThing_GetThingJointIndex(pThing, 0xD);
            if (idx >= 0) {
                if (yawFloat > 45.0f) {
                    yawFloat = 45.0f;
                } else if (yawFloat < -45.0f) {
                    yawFloat = -45.0f;
                }
                F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[idx].y = yawFloat;
                F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[idx].x = 0.0f;
            }
            break;
        case SITHWEAPON_SUBMACHINE:
        case SITHWEAPON_SHOTGUN:
        case SITHWEAPON_BAZOOKA:
        case SITHWEAPON_COMSUBMACHINE:
        case SITHWEAPON_COMSHOTGUN:
            yawFloat += 1.0f;
        case SITHWEAPON_SIMONOV:
        case SITHWEAPON_COMSIMONOV:
        case SITHWEAPON_MIRROR:
            idx = sithThing_GetThingJointIndex(pThing, 0xD);
            if (idx >= 0) {
                if (pitchFloat > 45.0f) {
                    pitchFloat = 45.0f;
                }
                if (pitchFloat < -45.0f) {
                    pitchFloat = -45.0f;
                }
                if (yawFloat > 45.0f) {
                    yawFloat = 45.0f;
                }
                if (yawFloat < -45.0f) {
                    yawFloat = -45.0f;
                }
                F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[idx].x = pitchFloat;
                F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[idx].y = yawFloat;
                F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[idx].z = 0.0f;
            }
            break;
        default:
            sithPlayerControls_CenterActorOrientation(pThing);
            break;
    }
    if ((pitchFloat != 0.0f) | (yawFloat != 0.0f)) {
        vec.x = pitchFloat;
        vec.y = 0.0f;
        vec.z = 0.0f;
        sithActor_SetHeadPYR(pThing, &vec);
    }
}
/* --- member 18: sithPlayerControls_ProcessWeaponAim --- */


#define CLAMP(x, lo, hi) (((x) < (lo)) ? (lo) : (((x) > (hi)) ? (hi) : (x)))

static inline u8 sithPlayerControls_CheckTargetCone(SithThing *self, SithVec3Padded *origin, rdVector3 *targetPos, f32 maxDist, f32 minCone, f32 maxCone, f32 vertCone) {
    SithVec3Padded proj;
    SithVec3Padded delta;
    SithVec3Padded up;
    SithVec3Padded fwd;
    f32 dist;

    delta.x = targetPos->x - origin->x;
    delta.y = targetPos->y - origin->y;
    delta.z = targetPos->z - origin->z;
    dist = vec3_normalize(&delta);
    if (dist < maxDist) {
        f32 clamped;
        f32 thresh;
        f32 d;

        clamped = CLAMP(dist, 0.16f, 1.0f);
        clamped = (clamped - 0.16f) * 1.1904762f;
        thresh = minCone + (maxCone - minCone) * clamped;

        up.x = self->orient.rvec.z;
        up.y = self->orient.lvec.z;
        up.z = self->orient.uvec.z;

        d = -(delta.x * up.x + delta.y * up.y + delta.z * up.z);
        proj.x = delta.x + up.x * d;
        proj.y = delta.y + up.y * d;
        proj.z = delta.z + up.z * d;

        fwd.x = self->orient.rvec.y;
        fwd.y = self->orient.lvec.y;
        fwd.z = self->orient.uvec.y;
        vec3_normalize(&proj);

        if (proj.x * fwd.x + proj.y * fwd.y + proj.z * fwd.z >= thresh &&
            delta.x * proj.x + delta.y * proj.y + delta.z * proj.z >= vertCone) {
            return 1;
        }
    }
    return 0;
}

void sithPlayerControls_ProcessWeaponAim(SithThing *pThing) {
    SithVec3Padded origin;
    s32 validTarget = 0;
    s32 weap;
    s32 cullRes;
    f32 minCone;
    f32 narrowMaxCone;
    f32 narrowVertCone;
    f32 wideMaxCone;
    f32 wideVertCone;
    u16 *weapFlags;
    SithThing *target;

    if (pThing->type != SITH_THING_PLAYER) {
        if (pThing->type != SITH_THING_ACTOR) {
            return;
        }
        if (F5_PTR(AiInfo, pThing->pAIControl) == NULL) {
            return;
        }
        if (F5_PTR(AiInfo, pThing->pAIControl)->count_u32 >= 0x1FU && (u16)(pThing->idx % 30U) != (sithTime_curFrame % 30)) {
            return;
        }
        if ((sithTime_curFrame - pThing->last_update_frame) >= 0xB && F5_PTR(AiInfo, pThing->pAIControl)->count_u32 >= 0x29U) {
            F5_PTR(AiInfo, pThing->pAIControl)->flags |= 0x20001000;
            return;
        }
    }
    if ((pThing->type != SITH_THING_ACTOR) & (pThing->type != SITH_THING_PLAYER)) {
        return;
    }
    weap = sithInventory_GetCurrentWeapon(pThing);
    if (weap != 0x32) {
        narrowMaxCone = 0.8660254f;
        narrowVertCone = 0.052335955f;
        wideMaxCone = 0.8480481f;
        wideVertCone = 0.017452406f;
        minCone = 0.052335955f;
    } else {
        narrowMaxCone = 0.95105654f;
        minCone = 0.9396926f;
        wideMaxCone = 0.9396926f;
        narrowVertCone = 0.92718387f;
        wideVertCone = 0.9135454f;
    }
    weapFlags = NULL;
    target = NULL;
    if (pThing->type == SITH_THING_ACTOR && F5_PTR(AiInfo, pThing->pAIControl) != NULL) {
        weapFlags = sithInventory_GetType(weap);
        target = F5_PTR(struct SithThing, F5_PTR(AiInfo, pThing->pAIControl)->target);
    } else if (pThing->type == SITH_THING_PLAYER) {
        weapFlags = sithInventory_GetTypeChecked(weap);
        target = (SithThing *)target_sticky_lock_pp;
        if (time_accum_f < sithWeapon_GetMountWait()) {
            target_sticky_lock_pp = 0;
            sithPlayerControls_RotateAimJoints(pThing, 0.0f, 0.0f);
            sithWeapon_SendMessageAim(pThing, 0);
            return;
        }
        switch (pThing->moveStatusU.moveStatus) {
            case SITHPLAYERMOVE_JUMPROLLBACK:
            case SITHPLAYERMOVE_JUMPROLLFWD:
            case SITHPLAYERMOVE_JUMPLEFT:
            case SITHPLAYERMOVE_JUMPRIGHT:
                target_sticky_lock_pp = 0;
                sithPlayerControls_RotateAimJoints(pThing, 0.0f, 0.0f);
                sithWeapon_SendMessageAim(pThing, 0);
                return;
        }
    }
    if (pThing->curWeaponID != SITHWEAPON_NO_WEAPON || target != NULL) {
        origin.x = pThing->pos.x;
        origin.y = pThing->pos.y;
        origin.z = pThing->pos.z + 0.05f;
        cullRes = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &origin, 0.0f);
        if (cullRes == 0) {
            if (pThing->type == SITH_THING_PLAYER) {
                target_sticky_lock_pp = 0;
            }
            sithPlayerControls_RotateAimJoints(pThing, 0.0f, 0.0f);
            sithWeapon_SendMessageAim(pThing, 0);
            return;
        }
        if (weapFlags != NULL && (*weapFlags & 8)) {
            f32 range = sithWeapon_GetWeaponMaxAimDistance(weap);
            f32 maxDist = range + 0.1f;
            u32 btn;

            if (target != NULL) {
                if (target->type != SITH_THING_FREE && !(target->flagsU.flags_s & (SITH_TF_DESTROYED | SITH_TF_DYING)) && !(target->flags2U.flags2_s & SITH_AF_NOTARGET)) {
                    f32 useMaxCone = wideMaxCone;
                    f32 useVertCone = wideVertCone;
                    if (F5_PTR(AiInfo, pThing->pAIControl) != NULL && sithWeapon_IsMountingWeapon(pThing) == 0 && sithPuppet_IsModeOnTrack(pThing, SITHPUPPETSUBMODE_AIMWEAPON) == 0) {
                        maxDist = range;
                        useMaxCone = narrowMaxCone;
                        useVertCone = narrowVertCone;
                    }
                    if (sithPlayerControls_CheckTargetCone(pThing, &origin, ((rdVector3 *)&target->pos), maxDist, minCone, useMaxCone, useVertCone)) {
                        if (pThing->type == SITH_THING_PLAYER) {
                            validTarget = sithCollision_CanMoveToPos(cullRes, &origin, ((rdVector3 *)&target->pos), 0);
                        } else if (F5_PTR(AiInfo, pThing->pAIControl) != NULL) {
                            validTarget = (F5_PTR(AiInfo, pThing->pAIControl)->flags >> 0xA) & 1;
                        }
                    }
                }
                if (validTarget == 0) {
                    target = NULL;
                    if (pThing->type == SITH_THING_PLAYER) {
                        target_sticky_lock_pp = 0;
                    }
                }
            }

            btn = (input_pressed_buttons(0) >> 4) & 1;
            if (pThing->type == SITH_THING_PLAYER && ((target == NULL) | (btn != 0))) {
                if (btn == 0 && (sithTime_curFrame & 3)) {
                    return;
                }
                if (weap != 2) {
                    s8 head = sithPlayerControls_SortFrontAutoAimTargets(pThing, range);
                    if (head >= 0) {
                        SithThing *candList[16];
                        s32 count = 0;
                        s8 idx = head;
                        SithThing *cand;
                        while (idx >= 0 && count < 4) {
                            candList[count++] = F5_PTR(SithThing, ((TargetChainNode *)target_chain_base)[idx].actor);
                            idx = ((TargetChainNode *)target_chain_base)[idx].next;
                        }
                        if (btn != 0) {
                            s32 i;
                            if (count == face_table_count_cell) {
                                face_cursor_cell = (face_cursor_cell + 1) % count;
                            } else {
                                face_cursor_cell = 0;
                            }
                            for (i = 0; i < count; i++) {
                                cand = candList[face_cursor_cell];
                                if (sithPlayerControls_CheckTargetCone(pThing, &origin, ((rdVector3 *)&cand->pos), range, minCone, narrowMaxCone, narrowVertCone) &&
                                    sithCollision_CanMoveToPos(cullRes, &origin, ((rdVector3 *)&cand->pos), 0) != 0 &&
                                    (weap != 0x32 || cand->mode_code_u8_field_9 == 0xC)) {
                                    target_sticky_lock_pp = (u32)(cand);
                                    target = cand;
                                    break;
                                }
                                face_cursor_cell = (face_cursor_cell + 1) % count;
                            }
                        } else {
                            for (idx = head; idx >= 0; idx = ((TargetChainNode *)target_chain_base)[idx].next) {
                                cand = F5_PTR(SithThing, ((TargetChainNode *)target_chain_base)[idx].actor);
                                if (sithPlayerControls_CheckTargetCone(pThing, &origin, ((rdVector3 *)&cand->pos), range, minCone, narrowMaxCone, narrowVertCone) &&
                                    sithCollision_CanMoveToPos(cullRes, &origin, ((rdVector3 *)&cand->pos), 0) != 0 &&
                                    (weap != 0x32 || cand->mode_code_u8_field_9 == 0xC)) {
                                    target_sticky_lock_pp = (u32)(cand);
                                    target = cand;
                                    break;
                                }
                            }
                        }
                        face_table_count_cell = count;
                    }
                }
            }

            if (target != NULL) {
                SithVec3Padded mtx390;
                SithVec3Padded v3D0;
                SithVec3Padded vecBuf0;
                SithVec3Padded vecBuf1;
                f32 aimZ;

                if (pThing->type != SITH_THING_PLAYER) {
                    F5_PTR(AiInfo, pThing->pAIControl)->count_u32 = 0;
                }
                v3D0.x = target->pos.x;
                v3D0.y = target->pos.y;
                v3D0.z = target->pos.z;
                aimZ = target->eyeOffset.z;
                if (target->flags2U.flags2_s & SITH_AF_HUMAN) {
                    aimZ *= 0.25f;
                }
                v3D0.z += aimZ;
                {
                    f32 z0 = 0.0f;
                    matrix_build_from_origin_target(&mtx390, &origin, &v3D0, z0);
                }
                rot_matrix_to_euler_extract(&pThing->orient.rvec.x, &vecBuf1);
                rot_matrix_to_euler_extract(&mtx390, &vecBuf0);
                vecBuf0.x = wrap_angle_deg_to_signed_180(vecBuf1.x - vecBuf0.x);
                vecBuf0.y = wrap_angle_deg_to_signed_180(vecBuf1.y - vecBuf0.y);
                vecBuf0.x = CLAMP(vecBuf0.x, -80.0f, 80.0f);
                vecBuf0.y = CLAMP(vecBuf0.y, -70.0f, 70.0f);
                sithPlayerControls_RotateAimJoints(pThing, -vecBuf0.x, -vecBuf0.y);
                sithWeapon_SendMessageAim(pThing, 1);
            } else {
                if (pThing->type == SITH_THING_PLAYER) {
                    target_sticky_lock_pp = 0;
                }
                if (pThing->type != SITH_THING_PLAYER) {
                    F5_PTR(AiInfo, pThing->pAIControl)->count_u32++;
                }
                sithPlayerControls_RotateAimJoints(pThing, 0.0f, 0.0f);
                sithWeapon_SendMessageAim(pThing, 0);
            }
        } else {
            if (!(F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->followFlags & SITHCAMERA_FOLLOW_FREELOOK)) {
                sithPlayerControls_RotateAimJoints(pThing, 0.0f, 0.0f);
            }
            if (pThing->type == SITH_THING_PLAYER) {
                target_sticky_lock_pp = 0;
            }
        }
    }
}
/* --- member 19: sithPlayerControls_ProcessSwimMove --- */


void sithPlayerControls_ProcessSwimMove(SithThing *pThing, f32 dt) {
    f32 pyrVecArr[16];
    u8 orientMatBuf[0x40];
    f32 lookScaleFloat;
    f32 pitchAngleFloat;
    s32 waterSnapStateWord;
    SithPhysicsInfo *pPhysicsInfo;
    SithActorSub *pActorInfoSub;

    pPhysicsInfo = (SithPhysicsInfo *)&pThing->flags3U;
    pActorInfoSub = (SithActorSub *)&pThing->flags2U;
    if ((actor_flt_timer_f < 1.0f) && !(F5_PTR_LOAD(&pThing->inSector.pInSector, SithSectorRec)->flags & 0x100)) {
        pPhysicsInfo->thrust.x = 0.0f;
        lookScaleFloat = pPhysicsInfo->thrust.x;
        pPhysicsInfo->angularVelocity.z = lookScaleFloat;
        pPhysicsInfo->angularVelocity.y = lookScaleFloat;
        pPhysicsInfo->angularVelocity.x = lookScaleFloat;
        sithPhysics_SetThingLook(pThing, &def_plane_nrm_x.x, lookScaleFloat);
        return;
    }
    if (pThing->flagsU.flags_s & SITH_TF_SUBMERGED) {
        goto check_water_ledge;
    }
    if (!(F5_PTR_LOAD(&pThing->inSector.pInSector, SithSectorRec)->flags & 0x100)) {
        if (!(pThing->flags3U.flags3_s & SITH_PF_ONWATERSURFACE)) {
            sithPuppet_SetArmedMode(pThing, 0);
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            {
                f32 z0 = 0.0f;
                sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_FALL, 0, z0);
            }
            sithPhysics_ResetThingMovement(pThing);
            pThing->physThrustY = (f32)((f64)frame_dt * 30.0);
            sithPhysics_FindFloor(pThing, 0);
            return;
        }
        goto try_water_ledge;
    }
check_water_ledge:
    if (pThing->flags3U.flags3_s & SITH_PF_ONWATERSURFACE) {
try_water_ledge:
        if ((input_held_buttons(0) & A_BUTTON) && (sithPlayerControls_bJumpPressed == 0) && (sithInventory_GetCurrentWeapon(pThing) == 0) && (sithWeapon_IsMountingWeapon(pThing) == 0)) {
            waterSnapStateWord = sithPlayerControls_CheckWaterLedge(pThing);
            if (waterSnapStateWord != 0) {
                sithFX_CreateWaterRipple(pThing);
                pPhysicsInfo->flagsU.flags &= ~SITH_PF_NEAR_WATER_SURFACE;
                sithPhysics_ResetThingMovement(pThing);
                pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_PULLINGUP;
                pThing->movesizeU.movesize = (u16)(u32)((f32)(s32)pThing->movesizeU.movesize * 0.25f);
                sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_EXITWATER);
                sithFX_CreateWaterRipple(pThing);
                if (waterSnapStateWord == 1) {
                    {
                        f32 z0 = 0.0f;
                        sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_MOUNTFROMWATER, 0, z0);
                    }
                } else {
                    {
                        f32 z0 = 0.0f;
                        sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_MOUNT1MSTEP, 0, z0);
                    }
                }
                return;
            }
        }
        if ((input_held_buttons(0) & (Z_TRIG | R_TRIG)) ||
            ((input_held_buttons(0) & B_BUTTON) && (pThing->curWeaponID != SITHWEAPON_MACHETE))) {
            sithPlayerControls_ExitWaterState(pThing);
            return;
        }
        if (sithPlayerControls_vecStickInput.x != 0.0f) {
            pPhysicsInfo->angularVelocity.y = (sithTime_invDeltaSeconds + pActorInfoSub->maxRotVelocity) * -sithPlayerControls_vecStickInput.x;
        } else {
            pPhysicsInfo->angularVelocity.y = 0.0f;
        }
        if (sithPlayerControls_vecStickInput.y != 0.0f) {
            pPhysicsInfo->thrust.y = (pActorInfoSub->maxThrust + pActorInfoSub->extraThrust) * 0.9f * sithPlayerControls_vecStickInput.y;
        } else {
            pPhysicsInfo->thrust.y = 0.0f;
        }
        return;
    } else {
        if (sithPlayerControls_vecStickInput.x != 0.0f) {
            pyrVecArr[2] = 0.0f;
            pyrVecArr[0] = 0.0f;
            pyrVecArr[1] = frame_dt * 75.0f * -sithPlayerControls_vecStickInput.x;
            rs3d_forward_then_zero_trio(orientMatBuf, pyrVecArr);
            math_scalar_util_3(orientMatBuf, &pThing->orient, &pThing->orient);
        } else {
            pPhysicsInfo->angularVelocity.y = 0.0f;
        }
        if (sithPlayerControls_vecStickInput.y != 0.0f) {
            pyrVecArr[2] = 0.0f;
            pyrVecArr[1] = 0.0f;
            pyrVecArr[0] = frame_dt * 60.0f * -sithPlayerControls_vecStickInput.y;
            pitchAngleFloat = (math_scalar_util(pThing->orient.uvec.y) * F5_RAD2DEG_F) + pyrVecArr[0];
            if ((pitchAngleFloat < 75.0f) & (pitchAngleFloat > -75.0f)) {
                rs3d_forward_then_zero_trio(orientMatBuf, pyrVecArr);
                math_scalar_util_3(&pThing->orient, orientMatBuf, &pThing->orient);
            }
        }
        if (input_held_buttons(0) & A_BUTTON) {
            if (sithPlayerControls_bJumpPressed == 0) {
                sithPlayerControls_bJumpPressed = 1;
                pPhysicsInfo->thrust.y = (pActorInfoSub->maxThrust + pActorInfoSub->extraThrust) * 30.0f * 0.9f;
            } else {
                pPhysicsInfo->thrust.y = (pActorInfoSub->maxThrust + pActorInfoSub->extraThrust) * 0.9f * 0.9f;
            }
        } else {
            pPhysicsInfo->thrust.y = 0.0f;
        }
    }
}

/* --- member 20: sithPlayerControls_FinishClimbMount --- */


void sithPlayerControls_FinishClimbMount(s32 mountFlagWord) {
    SithThing *actor = F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(SithThing)), SithThing);
    s32 i = 0;
    SithClimbMountSlot *slot = (F5_PTR_LOAD(&actor->puppetEntriesU.puppetEntries, SithClimbMountPuppet))->slots;

    do {
        if (slot->flags_u32 & 0x400) {
            f32 frac = slot->cur_time / (f32)F5_PTR(SithClimbMountSlotSub, slot->ovl63_sub5_c_ptr)->climb_markers_u16;
            s32 idx;
            slot->pfCallback = 0;
            sithPuppet_StopKey((F5_PTR_LOAD(&actor->puppetEntriesU.puppetEntries, SithClimbMountPuppet)), i, 0);
            actor->pos.x = actor->forceMoveStartPos.x;
            actor->pos.y = actor->forceMoveStartPos.y;
            actor->pos.z = actor->forceMoveStartPos.z;
            if (mountFlagWord != 0) {
                sithInventory_SetSwimmingInventory(actor, 1);
                actor->movesizeU.movesize_s = 0xA3;
                actor->moveStatusU.moveStatus_s = SITHPLAYERMOVE_CRAWL_TO_STAND;
                actor->physHeight = 0.09f;
                actor->pos.z -= 0.045870002f;
                idx = sithPuppet_PlayMode(actor, SITHPUPPETSUBMODE_CRAWL2STAND, 0, 0.14f);
            } else {
                sithInventory_SetSwimmingInventory(actor, 0);
                actor->movesizeU.movesize_s = 0x51;
                actor->moveStatusU.moveStatus_s = SITHPLAYERMOVE_STAND_TO_CRAWL;
                actor->pos.z += 0.045870002f;
                sithPuppet_SetArmedMode(actor, 2);
                idx = sithPuppet_PlayMode(actor, SITHPUPPETSUBMODE_STAND2CRAWL, 0, 0.14f);
            }
            {
                s32 off = idx * 0x64;
                RdPuppet *rec = (F5_PTR_LOAD(&actor->puppetEntriesU.puppetEntries, SithClimbMountPuppet));
                slot = (SithClimbMountSlot *)&rec->tracks[idx];
                anim_entry_tick_flags_pushpull_climb_markers(rec, idx, (f32)F5_PTR(SithClimbMountSlotSub, slot->ovl63_sub5_c_ptr)->climb_markers_u16 * (1.0f - frac));
            }
            return;
        }
        i += 1;
        slot++;
    } while (i < 4);
}
/* --- member 21: sithPlayerControls_DriveMoveThrust --- */


void sithPlayerControls_DriveMoveThrust(SithThing *pActor) {
    SithVec3Padded thrustPosVec;
    SithVec3Padded thrustDirVec;
    s32 hitInfoArr;
    SithPlayerControlBlock *camCtrl = ((SithPlayerControlBlock *)&pActor->flags3U.flags3);
    SithActorCombatState *actorState = ((SithDriveThrustStepState *)&pActor->flags2U.flags2);

    switch (pActor->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_STILL:
        case SITHPLAYERMOVE_LAND:
            if (sithPlayerControls_bSlideProbeActive != 0) {
                thrustDirVec.x = pActor->orient.rvec.y;
                thrustDirVec.y = pActor->orient.lvec.y;
                thrustDirVec.z = pActor->orient.uvec.y;
                thrustPosVec.x = pActor->pos.x + pActor->orient.rvec.y * ((f32)pActor->movesizeU.movesize * F5_INV_FX12_F);
                thrustPosVec.y = pActor->pos.y + pActor->orient.lvec.y * ((f32)pActor->movesizeU.movesize * F5_INV_FX12_F);
                thrustPosVec.z = pActor->pos.z + pActor->orient.uvec.y * ((f32)pActor->movesizeU.movesize * F5_INV_FX12_F);
                if (sithPlayerControls_bUseActionUsed == 0 && sithPlayerActions_ProbeClimbMove(pActor, &thrustPosVec, &hitInfoArr) == 0) {
                    return;
                }
                camCtrl->offset.y = (actorState->pos.z + actorState->pos.y) * 50.0f * frame_dt * 30.0f;
                if (sithPlayerControls_bUseActionUsed != 0) {
                    pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_RUNNING;
                    sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_RUN, 0, 0.25f);
                } else {
                    pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
                    sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_WALK, 0, 0.25f);
                }
            } else if (sithPlayerControls_bClimbMissed != 0) {
                camCtrl->offset.y = (actorState->pos.z + actorState->pos.y) * -0.9f;
                pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
                sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_WALKBACK, 0, 0.25f);
            }
            break;
        case SITHPLAYERMOVE_WALKING:
            if (sithPlayerControls_bSlideProbeActive != 0) {
                camCtrl->offset.y = (actorState->pos.z + actorState->pos.y) * 50.0f * frame_dt * 30.0f;
                if (sithPlayerControls_bUseActionUsed != 0) {
                    pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_RUNNING;
                    sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_RUN, 0, 0.25f);
                }
            } else if (sithPlayerControls_bClimbMissed != 0) {
                camCtrl->offset.y = (actorState->pos.z + actorState->pos.y) * -0.9f;
                pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
                sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_WALKBACK, 0, 0.25f);
            }
            break;
        case SITHPLAYERMOVE_RUNNING:
            if (sithPlayerControls_bSlideProbeActive == 0) {
                camCtrl->offset.y = 0.0f;
                pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
                sithPhysics_ResetThingMovement(pActor);
                break;
            }
            if (sithPlayerControls_bUseActionUsed == 0) {
                pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
                sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_WALK, 0, 0.25f);
            }
        case SITHPLAYERMOVE_LEAPFWD:
            camCtrl->offset.y = (actorState->pos.z + actorState->pos.y) * 50.0f * frame_dt * 30.0f;
            break;
    }
}

/* --- member 22: sithPlayerControls_ProcessClimbTurn --- */


void sithPlayerControls_ProcessClimbTurn(void) {
    u8 flag;
    s8 *actor = F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(s8)), s8);
    s32 i;
    s32 *ptr = (s32 *)(F5_PTR_LOAD((actor + 0x8C), s8) + 4);

    for (i = 0; i < 4; i++, ptr += 0x19) {
        if (*ptr & 0x400) {
            return;
        }
    }
    if (cached_dot_vec_x_f.y > 0.0f) {
        s32 res = sithPlayerControls_ProbeClimbSide(actor, 1, &flag);
        if (flag == 0) {
            if (res != 0) {
                sithPlayerActions_CommitClimbMove(actor, res, 1);
                sithPlayerControls_bClimbHandToggle ^= 1;
            } else {
                sithPuppet_StopKey(F5_PTR(void, ((SithThing *)actor)->puppetEntriesU.puppetEntries), stick_climb_turn_sentinel_word, 0.0f);
                stick_climb_turn_sentinel_word = -1;
                sithPlayerActions_ClimbOn2m(actor);
            }
        }
    } else if (cached_dot_vec_x_f.y < 0.0f) {
        s32 res = sithPlayerControls_ProbeClimbSide(actor, 2, &flag);
        if (res != 0) {
            sithPlayerActions_CommitClimbMove(actor, res, 2);
            sithPlayerControls_bClimbHandToggle ^= 1;
        } else if (flag != 0 && cached_dot_vec_x_f.y < -0.95f) {
            ((SithThing *)actor)->movesizeU.movesize_s = 0xA3;
            sithPuppet_StopForceMove(actor, 1);
            sithPlayerActions_UnmountWall(actor);
        }
    }
}

/* --- member 23: sithPlayerControls_SnapToClimbSurfacePlane --- */


#define FMAX(a, b) ((a) > (b) ? (a) : (b))
#define FMIN(a, b) ((a) < (b) ? (a) : (b))

void sithPlayerControls_SnapToClimbSurfacePlane(s32 actorFlagsWord, SithSurfRec *pSurf) {
    SithVec3Padded projNormalVec;
    SithVec3Padded actorPosVec;
    SithVec3Padded posCenterDeltaVec;
    SithVec3Padded centerDelta;
    SithVec3Padded boundsMinVec;
    SithVec3Padded boundsMaxVec;
    SithVec3Padded boundsCenterVec;
    SithVec3Padded lookDir;
    SithVec3Padded faceNormalVec;
    SithThing *actor;
    SithSurfRec *surf;
    f32 tmp;

    surf = pSurf;
    actor = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    if (actorFlagsWord == 0) {
        return;
    }

    if (surf == NULL) {
        lookDir.x = actor->orient.rvec.y;
        lookDir.y = actor->orient.lvec.y;
        lookDir.z = actor->orient.uvec.y;
        surf = sithPlayerControls_SearchForCollisions(*(u32 *)&actor->inSector.pInSector, &actor->pos, &lookDir);
        if (surf == NULL) {
            return;
        }
    }

    {
        u16 *idx_ptr = link_word_tile_cell_lookup(surf);
        u16 idx_word;
        f32 sin_z;

        boundsMinVec.z = 1e30f;
        boundsMinVec.y = 1e30f;
        boundsMinVec.x = 1e30f;
        boundsMaxVec.z = -1e30f;
        boundsMaxVec.y = -1e30f;
        boundsMaxVec.x = -1e30f;

        do {
            s32 vidx;
            idx_word = *idx_ptr++;
            vidx = idx_word & 0x7FFF;

            boundsMaxVec.x = FMAX(boundsMaxVec.x, (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[vidx].x * F5_INV_FX8_F);
            boundsMinVec.x = FMIN(boundsMinVec.x, (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[vidx].x * F5_INV_FX8_F);

            boundsMaxVec.y = FMAX(boundsMaxVec.y, (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[vidx].y * F5_INV_FX8_F);
            boundsMinVec.y = FMIN(boundsMinVec.y, (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[vidx].y * F5_INV_FX8_F);

            boundsMaxVec.z = FMAX(boundsMaxVec.z, (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[vidx].z * F5_INV_FX8_F);
            boundsMinVec.z = FMIN(boundsMinVec.z, (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[vidx].z * F5_INV_FX8_F);
        } while (!(idx_word & 0x8000));

        boundsCenterVec.x = boundsMinVec.x + ((boundsMaxVec.x - boundsMinVec.x) * 0.5f);
        boundsCenterVec.y = boundsMinVec.y + ((boundsMaxVec.y - boundsMinVec.y) * 0.5f);
        boundsCenterVec.z = boundsMinVec.z + ((boundsMaxVec.z - boundsMinVec.z) * 0.5f);

        {
            s32 nidx = surf->norm_idx & SITH_SURF_NRM_IDX_MASK;
            faceNormalVec.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[nidx].x * F5_INV_FX14_F;
            faceNormalVec.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[nidx].y * F5_INV_FX14_F;
            faceNormalVec.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[nidx].z * F5_INV_FX14_F;
            projNormalVec.x = faceNormalVec.x;
            projNormalVec.y = faceNormalVec.y;
            projNormalVec.z = 0.0f;
            sin_z = sqrtf(1.0f - (faceNormalVec.z * faceNormalVec.z));
            vec3_normalize(&projNormalVec);
        }

        actorPosVec.x = actor->pos.x;
        actorPosVec.y = actor->pos.y;
        actorPosVec.z = actor->pos.z;

        posCenterDeltaVec.x = actorPosVec.x - boundsCenterVec.x;
        posCenterDeltaVec.y = actorPosVec.y - boundsCenterVec.y;
        posCenterDeltaVec.z = actorPosVec.z - boundsCenterVec.z;

        {
            tmp = (posCenterDeltaVec.x * faceNormalVec.x) + (posCenterDeltaVec.y * faceNormalVec.y) + (posCenterDeltaVec.z * faceNormalVec.z);
            if (!(actorFlagsWord & 0x20)) {
                actorPosVec.x += faceNormalVec.x * -tmp;
                actorPosVec.y += faceNormalVec.y * -tmp;
                actorPosVec.z += faceNormalVec.z * -tmp;
            } else {
                f32 denom = (projNormalVec.x * faceNormalVec.x) + (projNormalVec.y * faceNormalVec.y) + (projNormalVec.z * faceNormalVec.z);
                if (denom != 0.0f) {
                    denom = tmp / denom;
                }
                actorPosVec.x += projNormalVec.x * -denom;
                actorPosVec.y += projNormalVec.y * -denom;
                actorPosVec.z += projNormalVec.z * -denom;
            }
        }

        if (actorFlagsWord & 2) {
            if (actorFlagsWord & 0x40) {
                actorPosVec.z = boundsMinVec.z + (sin_z * 0.09f);
            } else {
                f32 base_z = boundsMinVec.z - ((sin_z * 0.2f) * 10.0f);
                f32 step_z = sin_z * 0.05f;
                tmp = (actorPosVec.z - base_z) + (step_z * 0.5f);
                tmp = (f32)(s32)(tmp / step_z) * step_z;
                actorPosVec.z = (base_z + tmp) - (sin_z * 0.01f);
            }
        }

        if (actorFlagsWord & 1) {
            posCenterDeltaVec.x = projNormalVec.y;
            posCenterDeltaVec.y = -projNormalVec.x;
            centerDelta.x = boundsCenterVec.x - actorPosVec.x;
            centerDelta.y = boundsCenterVec.y - actorPosVec.y;
            tmp = (centerDelta.x * posCenterDeltaVec.x) + (centerDelta.y * posCenterDeltaVec.y);
            if (tmp > 0.0f) {
                if ((sithPlayerActions_climbProbeFlags & 2) == 0) {
                    actorPosVec.x += posCenterDeltaVec.x * tmp;
                    actorPosVec.y += posCenterDeltaVec.y * tmp;
                }
            } else if (tmp < 0.0f) {
                if ((sithPlayerActions_climbProbeFlags & 1) == 0) {
                    actorPosVec.x += posCenterDeltaVec.x * tmp;
                    actorPosVec.y += posCenterDeltaVec.y * tmp;
                }
            }
        }

        actorPosVec.x += faceNormalVec.x * 0.05f;
        actorPosVec.y += faceNormalVec.y * 0.05f;
        actorPosVec.z += faceNormalVec.z * 0.05f;

        if (actorFlagsWord & 8) {
            sithThing_AttachThingToClimbSurface(actor, surf, 1);
        }
        if (actorFlagsWord & 7) {
            sithThing_SetPos(actor, &actorPosVec);
        }
    }
}

/* --- member 24: sithPlayerControls_GetClimbSurfaceCenter --- */


void sithPlayerControls_GetClimbSurfaceCenter(s32 unused_arg0) {
    SithVec3Padded max_v;
    SithVec3Padded min_v;
    f32 max_x, max_y, max_z;
    f32 min_x, min_y, min_z;
    u16 *ptr;
    u16 entry;
    WpCtx *wp;
    SithWpNorm *verts;

    min_v.z = 1e30f;
    min_v.y = 1e30f;
    min_v.x = 1e30f;
    max_v.z = -1e30f;
    max_v.y = -1e30f;
    max_v.x = -1e30f;
    ptr = link_word_tile_cell_lookup(unused_arg0);
    wp = F5_PTR_GET(wp_ctx_ptr, WpCtx);
    verts = F5_PTR(SithWpNorm, wp->verts);
    do {
        s32 idx;
        SithWpNorm *vtx;
        f32 vx, vy, vz;

        entry = *ptr++;
        idx = entry & 0x7FFF;
        vx = (f32)verts[idx].x * F5_INV_FX8_F;
        if (vx < max_v.x) {
            max_x = max_v.x;
        } else {
            max_x = vx;
        }
        max_v.x = max_x;

        vtx = (SithWpNorm *)(idx * 6 + (u32)F5_PTR(SithWpNorm, wp->verts));
        vx = (f32)vtx->x * F5_INV_FX8_F;
        if (min_v.x < vx) {
            min_x = min_v.x;
        } else {
            min_x = vx;
        }
        min_v.x = min_x;

        vy = (f32)vtx->y * F5_INV_FX8_F;
        if (vy < max_v.y) {
            max_y = max_v.y;
        } else {
            max_y = vy;
        }
        max_v.y = max_y;
        if (min_v.y < vy) {
            min_y = min_v.y;
        } else {
            min_y = vy;
        }
        min_v.y = min_y;

        vz = (f32)vtx->z * F5_INV_FX8_F;
        if (vz < max_v.z) {
            max_z = max_v.z;
        } else {
            max_z = vz;
        }
        max_v.z = max_z;
        if (min_v.z < vz) {
            min_z = min_v.z;
        } else {
            min_z = vz;
        }
        min_v.z = min_z;
    } while (!(entry & 0x8000));

    sithCollision_vecHitPos.max_z = max_z;
    sithCollision_vecHitPos.x = (min_x + max_x) * 0.5f;
    sithCollision_vecHitPos.y = (min_y + max_y) * 0.5f;
    sithCollision_vecHitPos.z = (min_z + max_z) * 0.5f;
}
/* --- member 25: sithPlayerControls_SearchForCollisions --- */
void *sithPlayerControls_SearchForCollisions(void *rayThingPtr, s32 rayOriginWord, s32 rayDirWord)
{
  Rs3dDrawSlot *slot;
  float negGroundNormalY;
  s32 hit = 0;
  sithCollision_SearchForCollisions(rayThingPtr, 0, F5_PTR(void, rayOriginWord), F5_PTR(void, rayDirWord), 0.07f, 0.004f, 0xA01);
  while ((slot = sithCollision_PopStack()) != 0)
  {
    if (slot->hit_kind_view.kind & 2)
    {
      SithSurfRec *p = ((SithSurfRec *)slot->hit_surf_view.surf);
      if ((p != 0) && (p->flags & 0x2000))
      {
        TriNorm *norms;
        TriNorm *tn;
        ((f32 *)(&ground_plane_normal_w))[0] = ((f32) (&F5_PTR(TriNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[p->norm_idx & SITH_SURF_NRM_IDX_MASK])->n[0]) * 6.1035156e-05f;
        ((f32 *)(&ground_plane_normal_w))[1] = ((f32) (&F5_PTR(TriNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[p->norm_idx & SITH_SURF_NRM_IDX_MASK])->n[1]) * 6.1035156e-05f;
        ((f32 *)(&ground_plane_normal_w))[2] = ((f32) (&F5_PTR(TriNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[p->norm_idx & SITH_SURF_NRM_IDX_MASK])->n[2]) * 6.1035156e-05f;
        ((f32 *)(&sithPlayerActions_vecClimbWallNormal))[0] = -((f32 *)(&ground_plane_normal_w))[0];
        negGroundNormalY = -((f32 *)(&ground_plane_normal_w))[1];
        ((f32 *)(&sithPlayerActions_vecClimbWallNormal))[1] = negGroundNormalY;
        ((f32 *)(&sithPlayerActions_vecClimbWallNormal))[2] = 0.0f;
        vec3_normalize(((f32 *)(&sithPlayerActions_vecClimbWallNormal)));
        g_sithPlayer_climbHitSector = slot->hit_id_view.id_0c;
        hit = 1;
        break;
      }
    }
  }

  rs3d_draw_slot_idx--;
  if (hit)
  {
    return ((SithSurfRec *)slot->hit_surf_view.surf);
  }
  return 0;
}
/* --- member 26: sithPlayerControls_BuildClimbEdgeProbeBits --- */


void sithPlayerControls_BuildClimbEdgeProbeBits(u8 useActorZFlagByte) {
    SithVec3Padded probeBaseVec;
    SithVec3Padded probeEndVec;
    SithVec3Padded negNormalVec;
    SithVec3Padded slopeUpVec;
    SithVec3Padded slopeSideVec;
    s32 val;
    s32 hit;

    sithPlayerControls_GetClimbSurfaceCenter(sithPlayerActions_pCurClimbSurface);
    slopeSideVec.x = ground_plane_normal_w.y;
    slopeSideVec.y = -ground_plane_normal_w.x;
    slopeSideVec.z = 0.0f;
    vec3_normalize(&slopeSideVec);

    negNormalVec.x = -ground_plane_normal_w.x;
    negNormalVec.y = -ground_plane_normal_w.y;
    negNormalVec.z = -ground_plane_normal_w.z;

    slopeUpVec.x = slopeSideVec.y * ground_plane_normal_w.z - slopeSideVec.z * ground_plane_normal_w.y;
    slopeUpVec.y = slopeSideVec.z * ground_plane_normal_w.x - slopeSideVec.x * ground_plane_normal_w.z;
    slopeUpVec.z = slopeSideVec.x * ground_plane_normal_w.y - slopeSideVec.y * ground_plane_normal_w.x;

    probeBaseVec.x = sithCollision_vecHitPos.x + ground_plane_normal_w.x * 0.03f;
    probeBaseVec.y = sithCollision_vecHitPos.y + ground_plane_normal_w.y * 0.03f;
    probeBaseVec.z = sithCollision_vecHitPos.z + ground_plane_normal_w.z * 0.03f;
    if (useActorZFlagByte != 0) {
        probeBaseVec.z = (F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->pos.z;
    }

    val = sithCollision_FindSectorAtThing(g_sithPlayer_climbHitSector, &sithCollision_vecHitPos, (SithVec3Padded *)&probeBaseVec, 0.0f);

    probeEndVec.x = probeBaseVec.x + slopeSideVec.x * 0.1f;
    probeEndVec.y = probeBaseVec.y + slopeSideVec.y * 0.1f;
    probeEndVec.z = probeBaseVec.z + slopeSideVec.z * 0.1f;
    hit = sithCollision_FindSectorAtThing(val, (rdVector3 *)&probeBaseVec, &probeEndVec, 0.0f);
    if (sithCollision_bFoundHit == 0 && sithPlayerControls_SearchForCollisions(((u32)hit), &probeEndVec, &negNormalVec) != 0) {
        sithPlayerActions_climbProbeFlags |= 1;
    }

    probeEndVec.x = probeBaseVec.x + slopeSideVec.x * -0.1f;
    probeEndVec.y = probeBaseVec.y + slopeSideVec.y * -0.1f;
    probeEndVec.z = probeBaseVec.z + slopeSideVec.z * -0.1f;
    hit = sithCollision_FindSectorAtThing(val, (rdVector3 *)&probeBaseVec, &probeEndVec, 0.0f);
    if (sithCollision_bFoundHit == 0 && sithPlayerControls_SearchForCollisions(((u32)hit), &probeEndVec, &negNormalVec) != 0) {
        sithPlayerActions_climbProbeFlags |= 2;
    }

    probeEndVec.x = probeBaseVec.x + slopeUpVec.x * 0.17f;
    probeEndVec.y = probeBaseVec.y + slopeUpVec.y * 0.17f;
    probeEndVec.z = probeBaseVec.z + slopeUpVec.z * 0.17f;
    hit = sithCollision_FindSectorAtThing(val, (rdVector3 *)&probeBaseVec, &probeEndVec, 0.0f);
    if (sithCollision_bFoundHit == 0 && sithPlayerControls_SearchForCollisions(((u32)hit), &probeEndVec, &negNormalVec) != 0) {
        sithPlayerActions_climbProbeFlags |= 4;
    }
}

/* --- member 27: sithPlayerControls_CheckClimbSurfaceAttach --- */
/* MATCHING TIER-1 C FUNCTION: sithPlayerControls_CheckClimbSurfaceAttach @ 0x41064258 (552 B, profile=gcc295_fpfix_o2_r4k_asn64) */


s32 sithPlayerControls_CheckClimbSurfaceAttach(SithThing *actorPtr, s32 surfaceArg) {
    SithVec3Padded probePos;
    SithVec3Padded slopePerp;
    s32 groundSurfPtr;

    if (sithInventory_GetCurrentWeapon(actorPtr) == 0 && sithWeapon_IsMountingWeapon(actorPtr) == 0) {
        sithPlayerActions_climbProbeFlags = 0;
        probePos.x = actorPtr->pos.x;
        probePos.y = actorPtr->pos.y;
        probePos.z = actorPtr->pos.z - 0.045f;
        groundSurfPtr = sithCollision_FindSectorAtThing(actorPtr->inSector.sectorIndex, &actorPtr->pos.x, &probePos, 0.04f);
        sithPlayerActions_pCurClimbSurface = (u32)(sithPlayerControls_SearchForCollisions(((u32)groundSurfPtr), &probePos, surfaceArg));
        if (sithPlayerActions_pCurClimbSurface != 0) {
            f32 dot;
            s32 val;
            sithPlayerControls_BuildClimbEdgeProbeBits(1);
            val = 0x56;
            slopePerp.z = 0.0f;
            slopePerp.x = ground_plane_normal_w.y;
            slopePerp.y = -ground_plane_normal_w.x;
            vec3_normalize(&slopePerp);
            probePos.x = actorPtr->pos.x - sithCollision_vecHitPos.x;
            probePos.y = actorPtr->pos.y - sithCollision_vecHitPos.y;
            probePos.z = actorPtr->pos.z - sithCollision_vecHitPos.z;
            dot = probePos.x * slopePerp.x + probePos.y * slopePerp.y;
            if ((sithPlayerActions_climbProbeFlags & 3) == 0) {
                if (dot < 0.0f) {
                    if (-dot > 0.026f) {
                        return 0;
                    }
                    val = 0x57;
                } else {
                    if (dot > 0.026f) {
                        return 0;
                    }
                    val = 0x57;
                }
            } else if (!(sithPlayerActions_climbProbeFlags & 2)) {
                if (dot < -0.026f) {
                    return 0;
                }
                if (dot < 0.0f) {
                    goto set57;
                }
            } else if (!(sithPlayerActions_climbProbeFlags & 1)) {
                if (dot > 0.026f) {
                    return 0;
                }
                if (dot > 0.0f) {
                    goto set57;
                }
            }
        usethr:
            sithPlayerControls_SnapToClimbSurfacePlane(val, sithPlayerActions_pCurClimbSurface);
            sithPhysics_ResetThingMovement(actorPtr);
            return 1;
        set57:
            val = 0x57;
            goto usethr;
        }
    }
    return 0;
}

/* --- member 28: sithPlayerControls_ProcessActivateAction --- */


s32 sithPlayerControls_ProcessActivateAction(u8 actionCodeByte)
{
  SithVec3Padded stickDirVec;
  SithVec3Padded actorDirVec;
  SithVec3Padded pushDeltaVec;
  s32 activateSide;
  u8 *actor = F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(u8)), u8);
  s32 kind = 2;
  u8 *hit;
  s32 res;
  s32 res2;
  if (actor[0x154] == 0)
  {
    if (actor[0x155] != 0)
    {
      return 0;
    }
    if (sithWeapon_IsMountingWeapon(actor) != 0)
    {
      return 0;
    }
    hit = sithCollision_FindActivatedThing(actor, &activateSide);
    if (hit != 0)
    {
      if (actionCodeByte == 0)
      {
        return 4;
      }
      ((struct SithThingFlagsView *) actor)->flags_u32 |= 0x200000U;
      actor_probe_result_w = (s32) hit;
      sithCog_ThingSendMessageEx(hit, actor, SITHCOG_MSG_ACTIVATE, 0, 0, 0, 0);
      sithPhysics_ResetThingMovement(actor);
      actor_state7_w = actor[7];
      actor[7] = 0x3B;
      actor[0x155] = 1;
      if (actor_state7_w == 3)
      {
        sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_ACTIVATE, &sithPlayerControls_PuppetCallback, 0.0f);
        return 0;
      }
      if (actor_state7_w == 0xC)
      {
        sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_PICKUP, &sithPlayerControls_PuppetCallback, 0.25f);
        return 0;
      }
      if (activateSide == 0)
      {
        if (sithInventory_GetCurrentWeapon(actor) == 0xD)
        {
          res = puppet_track_record_ptr_by_key(0x338);
          kind = 0x20;
        }
        else
        {
          res = puppet_track_record_ptr_by_key(0x33A);
        }
      }
      else
      {
        res = puppet_track_record_ptr_by_key(0x339);
      }
      if (res != 0)
      {
        slot_scale_stage_cell = 0;
        sithPuppet_PlayKey(((struct SithPuppetPlayKeySlotView *) actor)->play_key_u32, res, 5, 8, kind, &sithPlayerControls_PuppetCallback);
        return 0;
      }
      return 0;
    }
    res2 = sithPlayerActions_Activate(actor, actionCodeByte);
    if (res2 != 0)
    {
      if (actionCodeByte != 0)
      {
        return 0;
      }
      switch (res2)
      {
        case SITH_ACTIVATE_PROMPT_ICON_12:
          return 0xC;

        case SITH_ACTIVATE_PROMPT_ICON_13:
          return 0xD;

        case SITH_ACTIVATE_PROMPT_ICON_14:
          return 0xE;

        case SITH_ACTIVATE_PROMPT_ICON_2:
          return 2;

        case SITH_ACTIVATE_PROMPT_ICON_4:
          return 4;

      }

      return 0;
    }
    actorDirVec.x = ((struct SithThingDirXView *) actor)->actor_dir_vec_x;
    actorDirVec.y = ((struct SithThingDirYView *) actor)->actor_dir_vec_y;
    actorDirVec.z = ((struct SithThingDirZView *) actor)->actor_dir_vec_z;
    if ((((sithPlayerControls_GetPushPullMoveNorm(&stickDirVec, &actorDirVec, 0.7880108f) != 0) && (((struct SithThingIdView *) actor)->id_u16 != 0)) && (sithInventory_GetCurrentWeapon(actor) == 0)) && (sithWeapon_IsMountingWeapon(actor) == 0))
    {
      u8 *slot;
      kind = 0xA00;
      sithCollision_SearchForCollisions(((struct SithThingCmdTargetView *) actor)->cmd_submit_u32, actor, actor + 0x70, &stickDirVec, ((f32) ((struct SithThingCmdParamView *) actor)->cmd_submit_u16) * F5_INV_FX12_F, ((f32) ((struct SithThingCmdParamView *) actor)->cmd_submit_u16) * F5_INV_FX12_F, kind);
      while ((slot = sithCollision_PopStack()) != 0)
      {
        if (slot[0] & 1)
        {
          u8 *other = F5_PTR(u8, ((struct SithSlotOwnerPtrView *) slot)->other_thing);
          if (((other != actor) && ((*((u32 *) other)) & 0x40000000U)) && (((struct SithSlotActionDistView *) slot)->hitDist < 0.009f))
          {
            hit = other;
            break;
          }
        }
      }

      rs3d_draw_slot_idx--;
      if (hit != 0)
      {
        f32 z0 = sithPhysics_GetThingHeight(actor);
        u8 *p88 = F5_PTR(u8, ((struct SithHitSurfacePtrView *) hit)->model_aux);
        f32 z1 = ((f32) ((struct SithDisplayHeightView *) p88)->height) * F5_INV_FX8_F;
        if (((u32) ((((struct SithSurfaceTypeView *) p88)->flags_u16 & 0xFFF) - 0x7F9)) >= 4U)
        {
          f32 dz = (((struct SithThingPosZView *) actor)->sp_a_z - z0) - (((struct SithThingPosZView *) hit)->sp_a_z - z1);
          if (((dz < 0.0f) ? (-dz) : dz) > 0.01f)
          {
            return 0;
          }
        }
        pushDeltaVec.x = ((struct SithThingPosXView *) actor)->sp_a_x - ((struct SithThingPosXView *) hit)->sp_a_x;
        pushDeltaVec.y = ((struct SithThingPosYView *) actor)->sp_a_y - ((struct SithThingPosYView *) hit)->sp_a_y;
        pushDeltaVec.z = ((struct SithThingPosZView *) actor)->sp_a_z - ((struct SithThingPosZView *) hit)->sp_a_z;
        actorDirVec.x = stickDirVec.y;
        actorDirVec.y = -stickDirVec.x;
        actorDirVec.z = 0.0f;
        {
          f32 dot = (actorDirVec.x * pushDeltaVec.x) + (actorDirVec.y * pushDeltaVec.y);
          if ((dot < 0.0f) ? ((-dot) < 0.03f) : (dot < 0.03f))
          {
            if (actionCodeByte == 0)
            {
              return 6;
            }
            claimed_actor_pp = (u32)(hit);
            sithPhysics_ResetThingMovement(actor);
            ((struct SithThingDirXView *) actor)->actor_dir_vec_x = stickDirVec.x;
            ((struct SithThingDirYView *) actor)->actor_dir_vec_y = stickDirVec.y;
            ((struct SithThingDirZView *) actor)->actor_dir_vec_z = stickDirVec.z;
            ((struct SithThingRightXView *) actor)->actor_dir_vec_x = actorDirVec.x;
            ((struct SithThingRightYView *) actor)->actor_dir_vec_y = actorDirVec.y;
            ((struct SithThingRightZView *) actor)->actor_dir_vec_z = actorDirVec.z;
            ((struct SithThingLookXView *) actor)->def_plane_nrm_x_x = def_plane_nrm_x.x;
            ((struct SithThingLookYView *) actor)->def_plane_nrm_x_y = def_plane_nrm_x.y;
            ((struct SithThingLookZView *) actor)->def_plane_nrm_x_z = def_plane_nrm_x.z;
            actor[0x155] = 1;
            sithPuppet_PlayMode(actor, SITHPUPPETSUBMODE_PUSHPULLREADY, &sithPlayerControls_PuppetCallback, 0.0f);
            actor[7] = 0x13;
            sithPlayerControls_bActionHeld = 1;
            sithCamera_SetLookTarget(&stickDirVec, 0x100);
            return 0;
          }
          hit = 0;
        }
      }
    }
    if (hit != 0)
    {
      return 0;
    }
    ;
    if (sithPlayerControls_TryBoardVehicle(actor, 0, actionCodeByte) != 0)
    {
      return 5;
    }
  }
  return 0;
}
/* --- member 29: sithPlayerControls_GetPushPullMoveNorm --- */


s32 sithPlayerControls_GetPushPullMoveNorm(SithVec3Padded *outAxisVec, SithVec3Padded *stickVec, f32 dotThresh) {
    SithVec3Padded v;
    f32 d1;
    f32 d2;
    if (stickVec->x == 0.0f && stickVec->y == 0.0f) {
        return 0;
    }
    v.x = stickVec->x;
    v.y = stickVec->y;
    v.z = 0.0f;
    vec3_normalize(&v);
    d1 = v.x * rdroid_xVector3.x + v.y * rdroid_xVector3.y;
    if ((d1 < 0.0f ? -d1 : d1) > dotThresh) {
        if (d1 > 0.0f) {
            outAxisVec->x = rdroid_xVector3.x;
            outAxisVec->y = rdroid_xVector3.y;
            outAxisVec->z = rdroid_xVector3.z;
        } else {
            outAxisVec->x = -rdroid_xVector3.x;
            outAxisVec->y = -rdroid_xVector3.y;
            outAxisVec->z = -rdroid_xVector3.z;
        }
        return 1;
    }
    d2 = v.x * rdroid_yVector3.x + v.y * rdroid_yVector3.y;
    if ((d2 < 0.0f ? -d2 : d2) > dotThresh) {
        if (d2 > 0.0f) {
            outAxisVec->x = rdroid_yVector3.x;
            outAxisVec->y = rdroid_yVector3.y;
            outAxisVec->z = rdroid_yVector3.z;
        } else {
            outAxisVec->x = -rdroid_yVector3.x;
            outAxisVec->y = -rdroid_yVector3.y;
            outAxisVec->z = -rdroid_yVector3.z;
        }
        return 1;
    }
    return 0;
}

/* --- member 30: sithPlayerControls_ProcessClimbMove --- */


void sithPlayerControls_ProcessClimbMove(void)
{
  SithVec3Padded snapDirVec;
  SithVec3Padded orientVec;
  SithThing *cur = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
  if (!((*(s32 *)&cur->flags_u8) & F5_BE_BYTES32(0xFFFF0000)))
  {
    if ((input_held_buttons(0) & B_BUTTON) == 0)
    {
      sithPuppet_PlayMode(cur, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
      cur->moveStatusU.moveStatus_s = SITHPLAYERMOVE_STILL;
      claimed_actor_pp = 0;
    }
    else
      if (cached_dot_vec_y_f < (-0.0f))
    {
      g_sithPlayerControls_bPullingObject = 1;
    }
    else
      if (cached_dot_vec_y_f > 0.0f)
    {
      g_sithPlayerControls_bPullingObject = 0;
    }
    else
    {
      return;
    }
    if (claimed_actor_pp != 0)
    {
      orientVec.x = cur->orient.rvec.y;
      orientVec.y = cur->orient.lvec.y;
      orientVec.z = cur->orient.uvec.y;
      if (sithPlayerControls_GetPushPullMoveNorm(&snapDirVec, &orientVec, 0.9659258127212524f) != 0)
      {
        if (g_sithPlayerControls_bPullingObject != 0)
        {
          snapDirVec.x = -snapDirVec.x;
          snapDirVec.y = -snapDirVec.y;
          snapDirVec.z = -snapDirVec.z;
        }
        if (sithPlayerControls_CheckClimbForwardClearance(&snapDirVec) == 0)
        {
          if (actor_button_state_timer_seconds <= 0.0f)
          {
            if (g_sithPlayerControls_bPullingObject != 0)
            {
              sithSoundClass_PlayModeRandomEx(cur, SITHSOUNDCLASS_BOAST);
            }
            else
            {
              sithSoundClass_PlayModeRandomEx(cur, SITHSOUNDCLASS_ALERT);
            }
 do {
     actor_button_state_timer_seconds = 3.0f;
 } while (0);
          }
          sithPuppet_PlayMode(cur, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
          cur->moveStatusU.moveStatus_s = SITHPLAYERMOVE_STILL;
          claimed_actor_pp = 0;
        }
        else
        {
          g_sithPlayerControls_pPushPullPuppetTrack = 0;
          if (g_sithPlayerControls_bPullingObject != 0)
          {
            sithPlayerActions_PullItem(cur, (SithThing *)claimed_actor_pp, &snapDirVec, 0);
            g_sithPlayerControls_bPullingObject = 0;
            return;
          }
          sithPlayerActions_PushItem(cur, (SithThing *)claimed_actor_pp, &snapDirVec, 0);
        }
      }
      g_sithPlayerControls_bPullingObject = 0;
    }
  }
}
/* --- member 31: sithPlayerControls_CheckClimbForwardClearance --- */
/* MATCHING TIER-1 C FUNCTION: sithPlayerControls_CheckClimbForwardClearance @ 0x41064da0 (604 B, profile=gcc295_fpfix_o2_r4k_cop1_gas0) */


s32 sithPlayerControls_CheckClimbForwardClearance(SithVec3Padded *pForwardDirVec)
{
  SithThing *thing;
  f32 scale;
  rdVector3 *pForwardDirCopy;
  f32 valF;
  u32 t;
  u32 tm;
  SithVec3Padded vec;
  f32 dot;
  tm = F5_PTR(SithThingMeshHeader, ((SithThing *)claimed_actor_pp)->aux88U.aux88p)->masked_id_or_flag_word;
  scale = ((f32) ((SithThing *)claimed_actor_pp)->movesizeU.movesize) * F5_INV_FX12_F;
  t = tm & 0xFFF;
  thing = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
  if (scale >= 0.1f)
  {
    {
      u32 d = t - 0x7F9;
      if (d < 4U)
    {
      valF = 0.03f;
    }
    else
    {
      if (g_sithPlayerControls_bPullingObject != 0)
      {
        if ((thing->pos.z - ((SithThing *)claimed_actor_pp)->pos.z) > 0.02f)
        {
          return 0;
        }
      }
      valF = 0.093f;
    }
    }
  }
  else
  {
    valF = 0.05f;
  }
  if (sithPlayerControls_CheckForwardPathClear((SithThing *)claimed_actor_pp, pForwardDirVec, valF) == 0)
  {
    return 0;
  }
  if (g_sithPlayerControls_bPullingObject != 0)
  {
    if (sithPlayerControls_CheckForwardPathClear(thing, pForwardDirVec, 0.039f) == 0)
    {
      return 0;
    }
  }
  if (g_sithPlayerControls_bPullingObject == 0)
  {
    if (sithPlayerControls_CheckDownwardFloorClearance((SithThing *)claimed_actor_pp, pForwardDirVec, ((f32) F5_PTR(SithThingMeshHeader, ((SithThing *)claimed_actor_pp)->aux88U.aux88p)->insert_z_q8) * F5_INV_FX8_F, 0.005f, 0) == 0)
    {
      return 0;
    }
  }
  else
  {
    if (sithPlayerControls_CheckDownwardFloorClearance((SithThing *)claimed_actor_pp, pForwardDirVec, 0.17f, 0.04f, 0) == 0)
    {
      return 0;
    }
    if (sithPlayerControls_CheckDownwardFloorClearance(thing, pForwardDirVec, 0.083f, 0.02f, 1) == 0)
    {
      return 0;
    }
  }
  {
    SithThingMeshHeader *sub = F5_PTR(SithThingMeshHeader, ((SithThing *)claimed_actor_pp)->aux88U.aux88p);
    u16 raw2 = sub->masked_id_or_flag_word;
    u32 d2;
    t = raw2 & 0xFFF;
    d2 = t - 0x7F9;
    if (d2 >= 4U)
    {
      return 1;
    }
  }
  vec.x = ((SithThing *)claimed_actor_pp)->orient.rvec.y;
  vec.y = ((SithThing *)claimed_actor_pp)->orient.lvec.y;
  vec.z = ((SithThing *)claimed_actor_pp)->orient.uvec.y;
  pForwardDirCopy = pForwardDirVec;
  dot = ((vec.x * pForwardDirCopy->x) + (vec.y * pForwardDirCopy->y)) + (vec.z * pForwardDirVec->z);
  if ((dot < 0.0f) ? ((-dot) < 0.98f) : (dot < 0.98f))
  {
    return 0;
  }
  return 1;
}
/* --- member 32: sithPlayerControls_CheckDownwardFloorClearance --- */


s32 sithPlayerControls_CheckDownwardFloorClearance(SithThing *pThing, rdVector3 *pDirVec, f32 probeDistFloat, f32 probeRadFloat, u8 checkBandFlagByte) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vA0;
    SithVec3Padded vE0;
    SithVec3Padded vecBuf2;
    void *cull;
    s32 ret;
    Rs3dDrawSlot *slot;

    vecBuf1.x = pThing->pos.x + pDirVec->x * 0.2f;
    vecBuf1.y = pThing->pos.y + pDirVec->y * 0.2f;
    vecBuf1.z = pThing->pos.z + pDirVec->z * 0.2f;
    cull = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &vecBuf1, 0.0f);
    if (cull == NULL) {
        return 0;
    }
    ret = 0;
    vecBuf0.x = -def_plane_nrm_x.x;
    vecBuf0.y = -def_plane_nrm_x.y;
    vecBuf0.z = -def_plane_nrm_x.z;
    sithCollision_SearchForCollisions(cull, 0, &vecBuf1, &vecBuf0, probeDistFloat, probeRadFloat, 0xA00);

    while ((slot = sithCollision_PopStack()) != NULL) {
        if (slot->hit_kind_view.kind & 1) {
            if (((SithThing *)slot->hit_actor_view.actor) == pThing) {
                continue;
            }
            if (checkBandFlagByte && ((slot->dist + probeRadFloat) < 0.06f || (slot->dist + probeRadFloat) > 0.11f)) {
                ret = 0;
                break;
            }
            ret = 1;
            break;
        } else if (slot->hit_kind_view.kind & 2) {
            SithWpNorm *surf = ((SithWpNorm *)slot->hit_surf_view.surf);
            if (surf != NULL) {
                u16 id = F5_PTR(SithFloorClearanceFlags, pThing->aux88U.aux88p)->flags_u16 & 0xFFF;
                if (!g_sithPlayerControls_bPullingObject && (id < 0x7F9 || id > 0x7FC)) {
                    if ((probeDistFloat - (slot->dist + probeRadFloat)) > 0.01f) {
                        ret = 0;
                        break;
                    }
                }
                vA0.x = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[surf->z & 0x3FFF].x * F5_INV_FX14_F;
                vA0.y = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[surf->z & 0x3FFF].y * F5_INV_FX14_F;
                vA0.z = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[surf->z & 0x3FFF].z * F5_INV_FX14_F;
                if (vA0.z > 0.999f) {
                    if (pThing->attachFlags & SITH_ATTACH_SURFACE) {
                        u16 *idx1 = link_word_tile_cell_lookup(surf);
                        u16 *idx2;
                        f32 dz;
                        vE0.x = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idx1].x * F5_INV_FX8_F;
                        vE0.y = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idx1].y * F5_INV_FX8_F;
                        vE0.z = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idx1].z * F5_INV_FX8_F;
                        idx2 = link_word_tile_cell_lookup((u8 *)&F5_PTR(SurfEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s]);
                        vecBuf2.x = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idx2].x * F5_INV_FX8_F;
                        vecBuf2.y = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idx2].y * F5_INV_FX8_F;
                        vecBuf2.z = (f32)F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idx2].z * F5_INV_FX8_F;
                        dz = vE0.z - vecBuf2.z;
                        if ((dz < 0.0f ? -dz : dz) < 0.005f) {
                            ret = 1;
                        } else {
                            ret = 0;
                        }
                        break;
                    } else {
                        ret = 1;
                        break;
                    }
                }
            }
        }
    }
    rs3d_draw_slot_idx--;
    return ret;
}
/* --- member 33: sithPlayerControls_AddAutoAimTarget --- */


void sithPlayerControls_AddAutoAimTarget(s8 *actorBytesPtr) {
    ((SithThing *)actorBytesPtr)->mode_code_u8 = 0xFF;
    if ((((SithThing *)actorBytesPtr)->type == SITH_THING_ACTOR) && !(((SithThing *)actorBytesPtr)->flags2U.flags2 & SITH_AF_NOTARGET) && !(((SithThing *)actorBytesPtr)->flagsU.flags_s & ((1U << 31) | 8U))) {
        s8 idx = sithPlayerControls_targetChainFreeHead;
        sithPlayerControls_targetChainFreeHead = ((ChainNode *)target_chain_base)[idx].chain_next;
        ((ChainNode *)target_chain_base)[idx].chain_prev = -1;
        ((ChainNode *)target_chain_base)[idx].chain_next = sithPlayerControls_targetChainHead;
        ((ChainNode *)target_chain_base)[sithPlayerControls_targetChainHead].chain_prev = idx;
        sithPlayerControls_targetChainHead = idx;
        ((ChainNode *)target_chain_base)[idx].actor = (u32)(actorBytesPtr);
        ((SithThing *)actorBytesPtr)->mode_code_u8 = idx;
    }
}
/* --- member 34: sithPlayerControls_SortFrontAutoAimTargets --- */


s8 sithPlayerControls_SortFrontAutoAimTargets(SithThing *actorPtr, f32 maxDistance) {
    SithVec3Padded diff;
    SithVec3Padded fwd;
    s8 idx = sithPlayerControls_targetChainHead;
    s8 head = -1;
    f32 max_d2 = maxDistance * maxDistance;

    fwd.x = actorPtr->orient.rvec.y;
    fwd.y = actorPtr->orient.lvec.y;
    fwd.z = actorPtr->orient.uvec.y;
    if (idx >= 0) {
        do {
            SithThing *act = F5_PTR(SithThing, ((ChainNode *)target_chain_base)[idx].actor);
            if (act->type != SITH_THING_FREE && !(act->flagsU.flags_s & (SITH_TF_DESTROYED | SITH_TF_INVISIBLE | SITH_TF_DYING | SITH_TF_DISABLED)) && !(act->flags2U.flags2_s & SITH_AF_NOTARGET)) {
                f32 d2;
                diff.x = act->pos.x - actorPtr->pos.x;
                diff.y = act->pos.y - actorPtr->pos.y;
                diff.z = act->pos.z - actorPtr->pos.z;
                d2 = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                if (d2 < max_d2) {
                    if (diff.x * fwd.x + diff.y * fwd.y + diff.z * fwd.z > 0.0f) {
                        s8 prev = -1;
                        s8 cur = head;
                        while (cur >= 0) {
                            if (d2 < ((ChainNode *)target_chain_base)[cur].dist2) {
                                prev = ((ChainNode *)target_chain_base)[cur].prev;
                                ((ChainNode *)target_chain_base)[cur].prev = idx;
                                break;
                            }
                            prev = cur;
                            cur = ((ChainNode *)target_chain_base)[cur].next;
                        }
                        if (prev >= 0) {
                            ((ChainNode *)target_chain_base)[prev].next = idx;
                        } else {
                            head = idx;
                        }
                        ((ChainNode *)target_chain_base)[idx].prev = prev;
                        ((ChainNode *)target_chain_base)[idx].next = cur;
                        ((ChainNode *)target_chain_base)[idx].dist2 = d2;
                    }
                }
            }
            idx = ((ChainNode *)target_chain_base)[idx].chain_next;
        } while (idx >= 0);
    }
    return head;
}

/* --- member 35: sithPlayerControls_UpdateStickyAimTarget --- */


void sithPlayerControls_UpdateStickyAimTarget(void) {
    SithThing *cur = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    SithThing *tgt;

    if (target_sticky_lock_pp != 0) {
        sithPlayerControls_stickyTargetCount = 0;
        F5_PTR_STORE((&sithPlayerControls_pStickyTargetThing), SithThing, (SithThing *)target_sticky_lock_pp);
    } else {
        sithPlayerControls_stickyTargetCount++;
    }
    tgt = (F5_PTR_LOAD((&sithPlayerControls_pStickyTargetThing), SithThing));
    if (tgt != 0) {
        if (tgt->type == SITH_THING_FREE || (tgt->flagsU.flags_s & (SITH_TF_DESTROYED | SITH_TF_INVISIBLE | SITH_TF_DYING))) {
            F5_PTR_STORE((&sithPlayerControls_pStickyTargetThing), SithThing, 0);
        }
        if (sithPlayerControls_stickyTargetCount >= 5) {
            if (sithInventory_GetCurrentWeapon(cur) == 0x32) {
                F5_PTR_STORE((&sithPlayerControls_pStickyTargetThing), SithThing, 0);
            }
        }
        tgt = (F5_PTR_LOAD((&sithPlayerControls_pStickyTargetThing), SithThing));
        if (tgt != 0) {
            f32 dx = tgt->pos.x - cur->pos.x;
            f32 dy = tgt->pos.y - cur->pos.y;
            f32 dist2 = dx * dx + dy * dy;
            sithPlayerControls_stickyTargetDistSq = dist2;
            if (dist2 > 0.05f * 0.05f) {
                SithVec3Padded src;
                SithVec3Padded dst;
                src.x = cur->pos.x;
                src.y = cur->pos.y;
                dst.x = tgt->pos.x;
                dst.y = tgt->pos.y;
                src.z = 0.0f;
                dst.z = 0.0f;
                matrix_build_from_origin_target(((f32 *)&cur->orient), &src, &dst, src.z);
            }
        }
    }
}

/* --- member 36: sithPlayerControls_UpdateClimbShimmy --- */


s32 sithPlayerControls_UpdateClimbShimmy(s32 itemIndex)
{
  SithVec3Padded orientVec;
  SithThing *act;
  f32 offsetPosYHolder;
  SithVec3Padded offsetPos;
  SithThing *actorMirror;
  s32 probeOutPair;
  s32 dir;
  SithPuppetAnimTrack *item;
  dir = -1;
  act = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
  item = &F5_PTR(ItemWrap, act->puppetEntriesU.pool7850_array)->items[itemIndex];
  if (((u8) (act->moveStatusU.moveStatus - 0x16)) < 2)
  {
    f32 ay = cached_dot_vec_x_f.y;
    f32 ax;
    if (ay < 0.0f)
    {
      ay = -ay;
    }
    ax = cached_dot_vec_x_f.x;
    if (((ax < 0.0f) ? (-ax) : (ax)) < ay)
    {
      if (act->moveStatusU.moveStatus == SITHPLAYERMOVE_CLIMBING_UP)
      {
        if (cached_dot_vec_x_f.y > 0.0f)
        {
          dir = 1;
        }
      }
      else
        if (cached_dot_vec_x_f.y < 0.0f)
      {
        dir = 2;
      }
    }
  }
  if ((dir != (-1)) && (F5_PTR(SithClimbShimmyState, item->sub5_c_ptr) != (SithClimbShimmyState *)sithPuppet_pClimbUpAnim))
  {
    f32 scale;
    orientVec.x = act->orient.rvec.z;
    orientVec.y = act->orient.lvec.z;
    orientVec.z = act->orient.uvec.z;
    offsetPos.x = act->pos.x;
    offsetPos.y = act->pos.y;
 do {
     offsetPos.z = act->pos.z; scale = -0.1f; if (dir == 1) {
         scale = 0.1f;
     }
     act->pos.x = act->forceMoveStartPos.x + (orientVec.x * scale);
     offsetPosYHolder = act->forceMoveStartPos.y;
     act->pos.y = offsetPosYHolder + (orientVec.y * scale);
     act->pos.z = act->forceMoveStartPos.z + (orientVec.z * scale);
 } while (0);
    actorMirror = act;
    if (sithPlayerControls_ProbeClimbSide(act, dir, &probeOutPair) != 0)
    {
      act->forceMoveStartPos.x = act->pos.x;
      act->forceMoveStartPos.y = actorMirror->pos.y;
      act->forceMoveStartPos.z = act->pos.z;
      act->pos.x = offsetPos.x;
      act->pos.y = offsetPos.y;
      act->pos.z = offsetPos.z;
      F5_PTR(SithClimbShimmyState, item->sub5_c_ptr)->frameCount = 0x16;
      item->flags_u32 |= 0x1000;
      return 1;
    }
    act->pos.x = offsetPos.x;
    act->pos.y = offsetPos.y;
    act->pos.z = offsetPos.z;
  }
  return 0;
}
/* --- member 37: sithPlayerControls_UpdateStickSmoothing --- */


void sithPlayerControls_UpdateStickSmoothing(void) {
    SithVec3Padded firstStickVec;
    SithVec3Padded secondStickVec;
    f32 x = (f32)pad_slot_hardware_records.axis_x;
    f32 y = (f32)pad_slot_hardware_records.axis_y;
    f32 ang = math_scalar_util_1(y, x);
    f32 s = math_sin(ang);
    f32 c = __cosf(ang);
    f32 ax = c * 10.0f;
    f32 ay;
    f32 sx;
    f32 sy;
    f32 dot;
    SithPlayerControlBlock *pc;

    if (ax < 0.0f) {
        ax = -ax;
    }
    ay = s * 10.0f;
    if (ay < 0.0f) {
        ay = -ay;
    }

    if (x > 0.0f) {
        x -= ax;
        if (x < 0.0f) {
            x = 0.0f;
        }
    } else {
        x += ax;
        if (x > 0.0f) {
            x = 0.0f;
        }
    }

    if (y > 0.0f) {
        y -= ay;
        if (y < 0.0f) {
            y = 0.0f;
        }
    } else {
        y += ay;
        if (y > 0.0f) {
            y = 0.0f;
        }
    }

    sx = 1.0f / (76.0f - ax);
    sy = 1.0f / (76.0f - ay);
    x *= sx;
    y *= sy;
    if (x < -1.0f) {
        x = -1.0f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    if (y < -1.0f) {
        y = -1.0f;
    }
    if (y > 1.0f) {
        y = 1.0f;
    }

    cached_dot_vec_x_f.x = x;
    cached_dot_vec_x_f.y = y;
    cached_dot_vec_x_f.z = 0.0f;
    if (x * x + y * y > 1.0f) {
        vec3_normalize(&cached_dot_vec_x_f);
    }

    sithPlayerControls_vecStickInput.x = sine_curve_range_norm_f64(x, 0.75f, 1.0f);
    sithPlayerControls_vecStickInput.y = sine_curve_range_norm_f64(y, 0.75f, 1.0f);
    sithPlayerControls_vecStickInput.z = 0.0f;

    pc = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock);
    firstStickVec.x = pc->orient.r0[0];
    firstStickVec.y = pc->orient.r1[0];
    firstStickVec.z = pc->orient.r2[0];
    secondStickVec.x = pc->orient.r0[1];
    secondStickVec.y = pc->orient.r1[1];
    firstStickVec.z = 0.0f;
    secondStickVec.z = 0.0f;
    vec3_normalize((rdVector3 *)&firstStickVec);
    vec3_normalize((rdVector3 *)&secondStickVec);

    g_sithPlayerControls_stickMoveVec.z = 0.0f;
    sithPlayerControls_vecCameraFwdXY.z = g_sithPlayerControls_stickMoveVec.z;
    g_sithPlayerControls_stickMoveVec.x = cached_dot_vec_x_f.x * firstStickVec.x + cached_dot_vec_x_f.y * secondStickVec.x;
    g_sithPlayerControls_stickMoveVec.y = cached_dot_vec_x_f.x * firstStickVec.y + cached_dot_vec_x_f.y * secondStickVec.y;
    sithPlayerControls_vecCameraFwdXY.x = g_sithPlayerControls_stickMoveVec.x;
    sithPlayerControls_vecCameraFwdXY.y = g_sithPlayerControls_stickMoveVec.y;
    dot = vec3_normalize(&sithPlayerControls_vecCameraFwdXY);
    sithPlayerControls_stickTiltMag = dot;
    sithPlayerControls_stickMagnitude = sine_curve_range_norm_f64(dot, 0.75f, 1.0f);
}
/* --- member 38: sithPlayerControls_UpdateStickTurnAndThrust --- */


void sithPlayerControls_UpdateStickTurnAndThrust(void)
{
  SithVec3Padded perp;
  SithPlayerMotionSub *sub184;
  SithPlayerTurnThrustSub *sub104;
  f32 dot;
  f32 thrustScaleFactor;
  f32 turnThreshScaled;
  f32 turnRateDeg;
  f32 thrustValue;
  f32 one;
  sub184 = ((SithPlayerMotionSub *)&(F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->flags3U.flags3);
  sub104 = ((SithPlayerTurnThrustSub *)&(F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->flags2U.flags2);
  dot = (sithPlayerControls_vecActorFwdXY.x * sithPlayerControls_vecCameraFwdXY.x) + (sithPlayerControls_vecActorFwdXY.y * sithPlayerControls_vecCameraFwdXY.y);
  if (sithPhysics_curMoveSpeed > 0.35f)
  {
    turnThreshScaled = 0.35f;
  }
  else
  {
    turnThreshScaled = sithPhysics_curMoveSpeed;
  }
  turnThreshScaled *= 2.857143f;
  thrustScaleFactor = sithPlayerControls_stickMagnitude;
  one = 1.0f;
  if (dot > 0.9f)
  {
    thrustScaleFactor *= (one - dot) / 0.1f;
  }
  turnRateDeg = (math_acos_via_asin_complement(dot) * F5_RAD2DEG_F) / frame_dt;
  thrustValue = ((sub104->maxRotVelocity * 11.0f) * sithPlayerControls_stickMagnitude) * thrustScaleFactor;
  sub184->turn_rate_deg = thrustValue;
  if (turnRateDeg < thrustValue)
  {
    sub184->turn_rate_deg = turnRateDeg;
  }
  perp.x = sithPlayerControls_vecActorFwdXY.y;
  perp.y = -sithPlayerControls_vecActorFwdXY.x;
  if (((perp.x * sithPlayerControls_vecCameraFwdXY.x) + (perp.y * sithPlayerControls_vecCameraFwdXY.y)) > 0.0f)
  {
    sub184->turn_rate_deg = -sub184->turn_rate_deg;
  }
  if ((one - ((turnThreshScaled * 0.8f) + 0.2f)) < dot)
  {
    sithPlayerControls_bSlideProbeActive = 1;
  }
}
/* --- member 39: sithPlayerControls_resetTargetAndSurfaceState --- */

void sithPlayerControls_resetTargetAndSurfaceState(void)

{
  sithPlayerControls_bActionHeld = 0;
  sithCamera_bCutsceneDisabled = 0;
  sithCamera_bLetterboxActive = 0;
  target_sticky_lock_pp = 0;
  sithPlayerControls_pStickyTargetThing = 0;
  g_sithPlayerControls_pBoardedVehicleThing = 0;
  actor_probe_result_w = 0;
  claimed_actor_pp = 0;
  sithPlayerControls_bJumpPressed = 0;
  actor_state7_w = 0;
  puppet_climb_move_code = 0;
  sithPlayerControls_stickyTargetDistSq = 0;
  actor_button_state_timer_seconds = 0;
  actor_flt_timer_f = 0;
  g_sithPlayerControls_targetSearchState = 0;
  face_table_count_cell = 0;
  face_cursor_cell = 0;
  sithPlayerControls_InitAutoAimTargetPool();
  return;
}

/* --- member 40: sithPlayerControls_CenterActorOrientation --- */
void sithPlayerControls_CenterActorOrientation(s32 actorThingPtr)
{
  f32 *pyrFloatPtr;
  f32 zeroFloatValue;
  s32 slotIndexD;
  s32 attachTableBase2;
  f32 zero_f;
  s32 slotIndexB;
  s32 attachTableBase;
  rdVector3 *attachEntryPtrB;
  rdVector3 *attachEntryPtrD;
  SithThing *actorThing = F5_PTR(SithThing, actorThingPtr);
  zero_f = 0.0f;
  aux88_attach_table_lazy_alloc(&actorThing->aux88U);
  actorThing->head_pyr_vec_x.z = zero_f;
  actorThing->head_pyr_vec_x.y = zero_f;
  actorThing->head_pyr_vec_x.x = zero_f;
  slotIndexB = sithThing_GetThingJointIndex(actorThing, 0xB);
  attachTableBase = actorThing->quetz_v1_or_vec3_array_ptr;
  attachEntryPtrB = F5_PTR(rdVector3, (slotIndexB * 0xC) + attachTableBase);
  attachEntryPtrB->z = zero_f;
  pyrFloatPtr = &attachEntryPtrB->y;
  *pyrFloatPtr = zero_f;
  attachEntryPtrB->x = (zeroFloatValue = zero_f);
  slotIndexD = sithThing_GetThingJointIndex(actorThing, 0xD);
  attachTableBase2 = actorThing->quetz_v1_or_vec3_array_ptr;
  attachEntryPtrD = F5_PTR(rdVector3, (slotIndexD * 0xC) + attachTableBase2);
  attachTableBase = zero_f;
  attachEntryPtrD->z = zero_f;
  attachEntryPtrD->y = attachTableBase;
  attachEntryPtrD->x = zero_f;
  sithActor_SetHeadPYR(F5_PTR(void, actorThingPtr), ((f32 *)(&def_plane_org_x)));
}

/* --- member 41: sithPlayerControls_RemoveAutoAimTarget --- */


void sithPlayerControls_RemoveAutoAimTarget(s8 *actorPtr)
{
  s8 nextIndexLocal;
  u8 idx;
  s8 prev;
  s8 next;
  if (((SithThing *)actorPtr)->mode_code_u8 == 0xFF)
  {
    return;
  }
  idx = ((SithThing *)actorPtr)->mode_code_u8;
  prev = ((ChainNode *)target_chain_base)[idx].chain_prev;
  next = ((ChainNode *)target_chain_base)[idx].chain_next;
  if (prev >= 0)
  {
    ((ChainNode *)target_chain_base)[prev].chain_next = next;
  }
  else
  {
    sithPlayerControls_targetChainHead = next;
  }
  nextIndexLocal = next;
  if (nextIndexLocal >= 0)
  {
    ((ChainNode *)target_chain_base)[nextIndexLocal].chain_prev = prev;
  }
  ((ChainNode *)target_chain_base)[idx].chain_next = sithPlayerControls_targetChainFreeHead;
  sithPlayerControls_targetChainFreeHead = idx;
}
/* --- member 42: sithPlayerControls_ExitWaterState --- */

void sithPlayerControls_ExitWaterState(SithThing *actor)
{
  f32 zero_arg;

  sithPhysics_ResetThingMovement(actor);
  zero_arg = 0.0f;
  actor->flags3U.flags3 &= ~SITH_PF_ONWATERSURFACE;
  sithPuppet_StopMode(actor, SITHPUPPETSUBMODE_FIRE2, 0);
  sithFX_CreateWaterRipple(actor);
  sithPuppet_PlayMode(actor, SITHPUPPETSUBMODE_DIVEFROMSURFACE, 0, zero_arg);
  if (actor_button_state_timer_seconds <= zero_arg) {
    sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_EXITWATERSLOW);
    actor_button_state_timer_seconds = 3.0f;
  }
  sithFX_CreateWaterRipple(actor);
}

/* --- member 43: sithPlayerControls_CheckForwardPathClear --- */


s32 sithPlayerControls_CheckForwardPathClear(SithThing *srcThing, s32 probeDirVecPtrArg, f32 probeDistFArg) {
    s32 ret = 1;
    f32 f = 0.19f;
    u8 *slot;

    if (g_sithPlayerControls_bPullingObject != 0) {
        f = 0.229f;
    }
    sithCollision_SearchForCollisions(F5_PTR(void, srcThing->inSector.sectorIndex), srcThing, &srcThing->pos, F5_PTR(void, probeDirVecPtrArg), f, probeDistFArg, 0xA00);
    while ((slot = sithCollision_PopStack()) != 0) {
        u8 flags = *slot;
        if (flags & 1) {
            SithThing *obj = F5_PTR_LOAD((slot + 8), SithThing);
            if (obj->type != SITH_THING_WEAPON || !(((SithWeaponParams *)&obj->flags2U)->damageClassU.damageClass & 0x08000000)) {
                if (g_sithPlayerControls_bPullingObject == 0 || obj != F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(SithThing)), SithThing)) {
                    ret = 0;
                    break;
                }
            }
        } else if (flags & 2) {
            ret = 0;
            break;
        }
    }
    rs3d_draw_slot_idx -= 1;
    return ret;
}

/* --- member 44: sithPlayerControls_InitAutoAimTargetPool --- */


void sithPlayerControls_InitAutoAimTargetPool(void) {
    u32 chainNodeIdx;
    target_chain_base = (u32)heap_alloc(0x600, 0);
    for (chainNodeIdx = 0; chainNodeIdx < 0x7F; chainNodeIdx++) {
        ((ChainNode *)target_chain_base)[chainNodeIdx].chain_next = chainNodeIdx + 1;
    }
    ((ChainNode *)target_chain_base)[chainNodeIdx].chain_next = -1;
    sithPlayerControls_targetChainHead = -1;
    sithPlayerControls_targetChainFreeHead = 0;
}

/* --- member 45: sithPlayerControls_DispatchClimbAction --- */


void sithPlayerControls_DispatchClimbAction(s8 *pCurActorBytes, f32 secDeltaTime) {
    if (((SithThing *)pCurActorBytes)->puppet_mode_view.mode_code_u8_field_155 == 0 && ((SithThing *)pCurActorBytes)->flags_u8 != 1) {
        u8 t = ((SithThing *)pCurActorBytes)->type;
        if (((t == 2) | (t == 0xA)) != 0) {
            u32 b0;
            u32 b1;
            ((SithThing *)pCurActorBytes)->physVelX = 0;
            ((SithThing *)pCurActorBytes)->physVelY = 0;
            ((SithThing *)pCurActorBytes)->physVelZ = 0;
            b0 = input_held_buttons(0);
            b1 = input_held_buttons(0);
            if ((((b0 & A_BUTTON) != 0) | ((b1 & B_BUTTON) != 0)) && sithPlayerControls_bJumpPressed == 0 && ((SithThing *)pCurActorBytes)->flags_u8 == 0) {
                sithPlayerActions_UnmountWall(pCurActorBytes);
                sithPlayerControls_bJumpPressed = 1;
            } else {
                f32 ay = cached_dot_vec_x_f.y;
                f32 ax;
                if (ay < 0.0f) {
                    ay = -ay;
                }
                ax = cached_dot_vec_x_f.x;
                if (((ax < 0.0f) ? -ax : ax) < ay) {
                    sithPlayerControls_ProcessClimbTurn();
                } else {
                    sithPlayerControls_ProbeClimbSurfaceByStick();
                }
            }
        }
    }
}
/* --- member 46: sithPlayerControls_clearClaimedTarget --- */

void sithPlayerControls_clearClaimedTarget(void) {
    sithPlayerControls_bActorClaimed = 0;
    claimed_actor_pp = 0;
}

/* --- member 47: sithPlayerControls_ProbeClimbSurfaceByStick --- */

void sithPlayerControls_ProbeClimbSurfaceByStick(void) {
    s32 probeOutInt;
    s32 *pTrackFlags;
    s32 side3ProbeHit;
    s32 side4ProbeHit;
    s32 trackIdx;
    void *currentActorPtr;

    currentActorPtr = (void *)*(F5_PTR_LOAD((&cur_actor_ptr), u32));
    trackIdx = 0;
    pTrackFlags = F5_PTR(s32, (F5_PTR(SithThing, currentActorPtr)->puppetEntriesU.stop_key_s32) + 4);
loop_1:
    trackIdx += 1;
    if (!(*pTrackFlags & 0x400)) {
        pTrackFlags += 25;
        if (trackIdx >= 4) {
            if (cached_dot_vec_x_f.x > 0.0f) {
                side3ProbeHit = sithPlayerControls_ProbeClimbSide(currentActorPtr, 3, &probeOutInt);
                if (side3ProbeHit != 0) {
                    sithPlayerActions_CommitClimbMove(currentActorPtr, side3ProbeHit, 3);
                }
            } else if (cached_dot_vec_x_f.x < 0.0f) {
                side4ProbeHit = sithPlayerControls_ProbeClimbSide(currentActorPtr, 4, &probeOutInt);
                if (side4ProbeHit != 0) {
                    sithPlayerActions_CommitClimbMove(currentActorPtr, side4ProbeHit, 4);
                }
            }
        } else {
            goto loop_1;
        }
    }
}