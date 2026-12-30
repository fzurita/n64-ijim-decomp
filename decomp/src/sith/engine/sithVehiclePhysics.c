/* MATCHING TIER-1 GROUP TU (24 fns): sithPhysics_UpdateJeepWheelContact + sithPhysics_UpdateJeepWheels + sithPhysics_GetJeepChassisNormal + sithPhysics_UpdateTrackJeepFx + sithPhysics_CreateJeepUserBlock + sithPhysics_UpdateVehicleChassis + sithPhysics_UpdateExhaustFx + sithPhysics_CreateMineCarUserBlock + sithPhysics_UpdateJeepFx + sithPhysics_UpdateJeepPhysics + sithPhysics_UpdateMineCarPhysics + sithPhysics_ProcessMineCarTrackMove + sithPhysics_SolveTrackSegmentStep + sithPhysics_CheckForPointOnTrack + sithPhysics_UpdateMineCarFx + sithPhysics_UpdateTrackTruckFx + sithPhysics_GetWaterThrust + sithPhysics_GetWaterNormalAtPos + sithPhysics_UpdateRaftPhysics + sithVehicleControls_UpdateRaftPaddleSoundFx + sithVehicleControls_SearchWallSurface + sithVehicleControls_FindRaftExitSurfacePos + sithVehicleControls_PlayPuppetMode + sithPhysics_AdvanceAlongTrackSegment
   union 0x41077f70..0x41083000 (45200 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "sith_types.h"
#include "sith_ai_types.h"
#include "types.h"

/* --- member 0 (head): sithPhysics_UpdateJeepWheelContact --- */


extern u16 * link_word_tile_cell_lookup();
extern f32 sithCollision_SearchForCollisions(s32, s32, void *, void *, f32, f32, s32);
extern void * sithCollision_PopStack();
extern u32 sithCollision_FindSectorAtThing(s32, void *, void *, f32);
extern f32 depth_ref_height_cell;
extern f32 slot_depth_bound_cell;
extern f32 g_sithPhysics_jeepWheelMinFloorNormalZ;
extern u8 sithCollision_bFoundHit;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern s32 rs3d_draw_slot_idx;

extern f32 vec3_normalize();
extern void math_scalar_util_4();
extern s32 sithPuppet_PlayForceMoveMode(void *arg0, s32 arg1, s32 arg2, f32 arg3);
extern s32 sithSoundClass_PlayModeRandom();
extern rdVector3 def_plane_nrm_x;
extern rdVector3 def_plane_org_x;
extern f32 g_sithPhysics_jeepWheelDropSpeed;
extern f32 g_sithPhysics_jeepWheelPullSpeed;
extern f32 slip_response_gain_cell;
extern float slip_reference_height_cell;
extern f32 g_sithPhysics_jeepWheelImpactThresh;
extern f32 frame_dt;
extern f32 g_sithPhysics_jeepChassisEdgeVelScale;
extern f32 vec3_length();
extern f32 sithPhysics_truckMinSndPitch;
extern f32 sithPhysics_truckMaxSndPitch;
extern f32 sithPhysics_trackJeepMinVol;
extern f32 sithPhysics_trackJeepMaxVol;
extern f32 sithPhysics_trackJeepMaxSpeed;
extern s32 sithSoundClass_PlayModeFirstEx(void *, s32, f32);
extern void sithSoundClass_FadeModeVolume(void *, s32, f32, f32);
extern void sithSoundClass_SetModePitch(void *, s32, f32);
extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache();
extern f32 stdMath_NormalizeAngle(f32);
extern void aux88_attach_table_lazy_alloc();
extern f32 math_scalar_util_2();
extern s32 rand_next(void);
extern void sithAnimate_StartSpriteSizeAnim(SithThing *, SithVec3Padded *, SithVec3Padded *, f32);
extern SithThing *sithThing_CreateFromTemplate(SithThing *, s32, f32 *, s32, s32);
extern u32 sithTemplate_MasterFileGetTemplateByIndex(s32);
extern s32 sithThing_GetThingJointIndex();
extern const f32 sithPhysics_mineCarInitHeight;
extern s32 input_held_buttons(u32);
extern void sithSoundClass_StopMode();
extern s32 sithSoundClass_IsModeFadingVol();
extern f32 g_sithPhysics_jeepRollSndMinSpeed;
extern f32 sithPhysics_jeepWheelsLooseMinPitch;
extern f32 g_sithPhysics_jeepEngineInitialVolume;
extern f32 sithPhysics_jeepWheelsLooseMaxPitch;
extern f32 g_sithPhysics_jeepLooseWheelsPitchScale;
extern float sithPhysics_jeepEngineHighGearSpeed;
extern f32 g_sithPhysics_jeepEngineIdleMinVolume;
extern f32 g_sithPhysics_jeepEngineBoostMinVolume;
extern f32 g_sithPhysics_jeepEngineIdleMaxVolume;
extern f32 g_sithPhysics_jeepEngineBoostMaxVolume;
extern f32 g_sithPhysics_jeepEngineIdleMinPitch;
extern f32 g_sithPhysics_jeepEngineBoostMinPitch;
extern f32 g_sithPhysics_jeepEngineIdleMaxPitch;
extern f32 g_sithPhysics_jeepEngineBoostMaxPitch;
extern s32 g_sithPhysics_jeepEngineSndMode;
extern float g_sithPhysics_jeepTireRollBaseVolume;
extern f32 g_sithPhysics_jeepTireRollSpeedVolScale;
extern f32 g_sithPhysics_jeepSkidRollMaxDot;
extern float g_sithPhysics_jeepSkidRollMinDot;
extern f32 g_sithPhysics_jeepCoastTirePitch;
extern float sithPhysics_jeepGravelSndMinSpeed;
extern f32 g_sithPhysics_jeepSkidSfxChanceScale;
extern f32 g_sithPhysics_jeepWheelSkidCompThresh;
extern f32 g_sithPhysics_jeepSkidSfxBaseVolume;
extern f32 g_sithPhysics_jeepSkidSfxSpeedVolScale;
extern void math_scalar_util_5();
extern void rs3d_forward_then_zero_trio();
extern void matrix34_orthonormalize();
extern void sithActor_KillActor(void *, void *, s32);
extern void sithCollision_RotateThing();
extern void sithPhysics_ApplyDrag(void *, f32, f32, f32);
extern void sithPhysics_SetThingLook(void *, void *, f32);
extern f32 g_sithPhysics_jeepSkidAlignMinDot;
extern f32 g_sithPhysics_jeepSkidMinSpeed;
extern f32 g_sithPhysics_jeepFatalFallVelZ;
extern f32 g_sithPhysics_jeepRolloverSideDotThresh;
extern f32 g_sithPhysics_jeepRolloverMinUpZ;
extern f32 g_sithPhysics_jeepRolloverMoveSize;
extern f32 g_sithPhysics_jeepBoostMaxTurnRate;
extern f32 sithPhysics_jeepMidTurnRate;
extern f32 sithPhysics_jeepMaxTurnRate;
extern f32 sithPhysics_jeepTurnSpeedThresh;
extern f32 g_sithPhysics_jeepSlopeClimbScale;
extern f32 sithPhysics_jeepMaxSlopeBrakeAccel;
extern f32 g_sithPhysics_jeepSlopeGripBias;
extern f32 g_sithPhysics_jeepAirGravityScale;
extern f32 sithPhysics_jeepAirGravityFast;
extern void sithPhysics_GetAttachedSurfaceInfo();
extern void sithPhysics_ProcessMineCarTrackMove(SithThing *pThing, f32 secDeltaTime, rdVector3 *pOutMoveDelta);
extern void sithPhysics_UpdateMineCarFx();
extern void sithPhysics_UpdateTrackTruckFx(SithThing *actorPtr, f32 *fxState);
extern f32 g_sithPhysics_mineCarFlatDragDecelRate;
extern f32 g_sithPhysics_mineCarSlopeDragDecelRate;
extern f32 g_sithPhysics_mineCarFlatDragAccelRate;
extern f32 g_sithPhysics_mineCarSlopeDragAccelRate;
extern f32 g_sithPhysics_mineCarFlatSlopeThresh;
extern f32 g_sithPhysics_mineCarSlopeDragScale;
extern f32 dot_class_signed_result();
extern f32 sithPhysics_GetThingHeight();
extern s32 sithPhysics_SolveTrackSegmentStep(s32 sectorArgWord, SithWpNorm *pTile, rdVector3 *pUVec, rdVector3 *pVVec, rdVector3 *pPointVec, SithTrackSegmentSolver *pSolver);
extern s32 sithPhysics_CheckForPointOnTrack(SithThing *pActor, F5Vec3f *pBasePos, F5_PTR_CELL(u32) *pOutHit, u8 hitFlagByte, void *unused_tile);
extern void sithPhysics_AdvanceAlongTrackSegment(s32 unusedSender, void *pTrackSegmentRec, f32 *pRemainingAdvanceFloat, s32 unusedSenderArg3, void *pOutputPosFloats, f32 advanceScaleFloat);
extern s32 mode_cell_ptr;
extern void track_idx_stream_acquire_gate(s32, f32);
extern void sithAnimate_FinishAnim(s32);
extern void spawn_attached_fx_thing_at_offset(SithThing *, rdVector3 *);
extern void sithSoundClass_PlayMode(SithThing *, s32, f32);
extern f32 sithPhysics_mineCarMinPitch;
extern f32 sithPhysics_mineCarMaxPitch;
extern f32 g_sithPhysics_mineCarEngineBaseVol;
extern f32 g_sithPhysics_mineCarEngineSpeedVolScale;
extern f32 g_sithPhysics_mineCarSparksMinSpeed;
extern f32 g_sithPhysics_mineCarSparksMinAngVel;
extern f32 g_sithPhysics_mineCarSparksChanceScale;
extern f32 g_sithPhysics_mineCarRailClackMaxRate;
extern f32 g_sithPhysics_mineCarRailClackMinRate;
extern f32 g_sithPhysics_mineCarSparksBaseVolume;
extern f32 g_sithPhysics_mineCarSparksSpeedVolScale;
extern f32 g_sithPhysics_mineCarSparksSndFadeTime;
extern f32 sithPhysics_trackTruckMinPitch;
extern f32 sithPhysics_trackTruckMaxPitch;
extern f32 sithPhysics_trackTruckMinVol;
extern f32 sithPhysics_trackTruckMaxVol;
extern f32 sithPhysics_trackTruckMaxSpeed;
extern f32 g_sithPhysics_waterThrustProbeOffset;
extern f32 g_sithPhysics_waterNormalProbeSpeedScale;
extern f32 g_sithPhysics_waterNormalProbeHeightBias;
extern f32 sithPhysics_groundFloorMinNormalZ;
extern f32 sithPhysics_waterFloorMinNormalZ;
extern f32 math_scalar_util(f32 arg0);
extern f32 sithPhysics_raftCornerHalfLength;
extern f32 sithPhysics_raftCornerHalfWidth;
extern f32 sithPhysics_raftJointTiltScale;
extern f32 sithPhysics_raftWallBounceScale;
extern s32 sithVehicleControls_paddleSide;
extern s32 sithSoundClass_PlayModeFirst(SithThing *, s32);
extern f32 sithVehicleControls_raftExitMinUpZ;
extern f32 sithVehicleControls_raftExitMinFloorNormalZ;
extern f32 sithVehicleControls_raftExitProbeRadius;
extern u32 world_ptr;
extern F5_RET_ABI(s8, s32) sithPuppet_PlayMode(s32 arg0, s32 arg1, s32 arg2, f32 arg3);
extern void sithVehicleControls_PuppetCallback();
extern u8 g_sithVehicleControls_raftRowingActive;

void sithPhysics_UpdateJeepWheelContact(SithThing *pThing, SithJeepWheel *pContactOut, rdVector3 *pWheelPosVec)
{
  SithVec3Padded negOrientVec;
  SithVec3Padded wheelProbePosVec;
  SithVec3Padded upAxisVec;
  SithVec3Padded firstHitNorm;
  SithVec3Padded contactOffsetVec;
  SithVec3Padded surfPointVec;
  SithVec3Padded attachedNorm;
  f32 probeSpanFloat;
  s32 *pCurCollision;
  s32 *pNextHit;
  s32 sectorWord;
  f32 depthBoundFloat;
  s32 *pDrawSlot;
  s32 bFound;
  u16 *pTileIdxPtr;
  void *pSurfCellBase;
  probeSpanFloat = 2.0f * depth_ref_height_cell;
  pContactOut->wheelPos.x = pWheelPosVec->x;
  pContactOut->wheelPos.y = pWheelPosVec->y;
  pContactOut->wheelPos.z = pWheelPosVec->z;
  pContactOut->contactPos.x = pWheelPosVec->x;
  pContactOut->contactPos.y = pWheelPosVec->y;
  pContactOut->contactPos.z = pWheelPosVec->z;
  upAxisVec.x = pThing->orient.rvec.z;
  upAxisVec.y = pThing->orient.lvec.z;
  upAxisVec.z = pThing->orient.uvec.z;
  wheelProbePosVec.x = pWheelPosVec->x + (pThing->orient.rvec.z * depth_ref_height_cell);
  wheelProbePosVec.y = pWheelPosVec->y + (pThing->orient.lvec.z * depth_ref_height_cell);
  wheelProbePosVec.z = pWheelPosVec->z + (pThing->orient.uvec.z * depth_ref_height_cell);
  pContactOut->contactState = 0;
  bFound = 0;
  sectorWord = sithCollision_FindSectorAtThing((F5_PTR_LOAD(&pThing->inSector.pInSector, void)), ((rdVector3 *)&pThing->pos), &wheelProbePosVec, 0.001f);
  if (sithCollision_bFoundHit == 0)
  {
    pCurCollision = (void *) 0;
    pNextHit = (void *) 0;
    negOrientVec.x = -upAxisVec.x;
    negOrientVec.y = -upAxisVec.y;
    negOrientVec.z = -upAxisVec.z;
    sithCollision_SearchForCollisions(sectorWord, 0, &wheelProbePosVec, &negOrientVec, probeSpanFloat, pContactOut->wheelRadius, 0);
    while ((pDrawSlot = sithCollision_PopStack()) != NULL)
    {
      if (((*pDrawSlot) & F5_BE_BYTES32(0x06000000)) == F5_BE_BYTES32(0x06000000))
      {
        if (bFound == 0)
        {
          pCurCollision = pDrawSlot;
          bFound = 1;
        }
        else
        {
          pNextHit = pDrawSlot;
          break;
        }
      }
    }

    if ((bFound != 0) && ((firstHitNorm.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, ((SithCollSlot *) pCurCollision)->pSurfaceCollided)->norm_idx & SITH_SURF_NRM_IDX_MASK].x) * F5_INV_FX14_F, firstHitNorm.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, ((SithCollSlot *) pCurCollision)->pSurfaceCollided)->norm_idx & SITH_SURF_NRM_IDX_MASK].y) * F5_INV_FX14_F, firstHitNorm.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, ((SithCollSlot *) pCurCollision)->pSurfaceCollided)->norm_idx & SITH_SURF_NRM_IDX_MASK].z) * F5_INV_FX14_F, firstHitNorm.z >= 0.0f)))
    {
      f32 penetrationDepthFloat = (depth_ref_height_cell - ((SithCollSlot *) pCurCollision)->distance) - pContactOut->wheelRadius;
      f32 negPenetrationFloat = -penetrationDepthFloat;
      pContactOut->penetration = negPenetrationFloat;
      if (slot_depth_bound_cell < negPenetrationFloat)
      {
        pContactOut->contactState = 2;
      }
      else
        if (g_sithPhysics_jeepWheelMinFloorNormalZ <= firstHitNorm.z)
      {
        f32 orientXFloat = pThing->orient.rvec.z;
        f32 orientYFloat = pThing->orient.lvec.z;
        f32 orientZFloat = pThing->orient.uvec.z;
        pContactOut->contactNormal.x = firstHitNorm.x;
        pContactOut->contactNormal.y = firstHitNorm.y;
        pContactOut->contactNormal.z = firstHitNorm.z;
        contactOffsetVec.x = orientXFloat;
        contactOffsetVec.y = orientYFloat;
        contactOffsetVec.z = orientZFloat;
        pContactOut->contactPos.x += orientXFloat * penetrationDepthFloat;
        pContactOut->contactPos.y += orientYFloat * penetrationDepthFloat;
        depthBoundFloat = slot_depth_bound_cell;
        pContactOut->contactPos.z += orientZFloat * penetrationDepthFloat;
        pContactOut->contactState = ((negPenetrationFloat < 0.0f) ? (penetrationDepthFloat < depthBoundFloat) : (negPenetrationFloat < depthBoundFloat)) ? (1) : (3);
        pContactOut->contactNormal.x = firstHitNorm.x;
        pContactOut->contactNormal.y = firstHitNorm.y;
        pContactOut->contactNormal.z = firstHitNorm.z;
      }
      else
      {
        f32 orientXFloatB = pThing->orient.rvec.z;
        f32 orientYFloatB = pThing->orient.lvec.z;
        f32 orientZFloatB = pThing->orient.uvec.z;
        pContactOut->contactState = 4;
        pContactOut->contactNormal.x = firstHitNorm.x;
        pContactOut->contactNormal.y = firstHitNorm.y;
        pContactOut->contactNormal.z = firstHitNorm.z;
        contactOffsetVec.x = orientXFloatB;
        contactOffsetVec.y = orientYFloatB;
        contactOffsetVec.z = orientZFloatB;
        if (negPenetrationFloat < 0.0f)
        {
          pContactOut->contactPos.x += orientXFloatB * penetrationDepthFloat;
          pContactOut->contactPos.y += orientYFloatB * penetrationDepthFloat;
          pContactOut->contactPos.z += orientZFloatB * penetrationDepthFloat;
        }
        if (pNextHit != NULL)
        {
          pContactOut->maxImpulse = -((depth_ref_height_cell - ((SithCollSlot *) pNextHit)->distance) - pContactOut->wheelRadius);
        }
        else
          if (pThing->attachFlags & SITH_ATTACH_SURFACE)
        {
          pSurfCellBase = (void *) ((pThing->surfIdxU.surfIdx_s * 8) + ((u32) F5_PTR(u8, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)));
          attachedNorm.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[(((SithSurfRec *)pSurfCellBase)->norm_idx) & 0x3FFF].x) * F5_INV_FX14_F;
          attachedNorm.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[(((SithSurfRec *)pSurfCellBase)->norm_idx) & 0x3FFF].y) * F5_INV_FX14_F;
          attachedNorm.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[(((SithSurfRec *)pSurfCellBase)->norm_idx) & 0x3FFF].z) * F5_INV_FX14_F;
          pTileIdxPtr = link_word_tile_cell_lookup(pSurfCellBase);
          surfPointVec.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*pTileIdxPtr].x) * F5_INV_FX8_F;
          surfPointVec.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*pTileIdxPtr].y) * F5_INV_FX8_F;
          surfPointVec.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*pTileIdxPtr].z) * F5_INV_FX8_F;
          pContactOut->maxImpulse = (((attachedNorm.x * (pContactOut->contactPos.x - surfPointVec.x)) + (attachedNorm.y * (pContactOut->contactPos.y - surfPointVec.y))) + (attachedNorm.z * (pContactOut->contactPos.z - surfPointVec.z))) * 1.2f;
        }
        else
        {
          pContactOut->maxImpulse = 1e30f;
        }
      }
    }
    else
    {
      pContactOut->contactState = 2;
      pContactOut->penetration = 1e30f;
    }
    rs3d_draw_slot_idx -= 1;
  }
}
/* --- member 1: sithPhysics_UpdateJeepWheels --- */


void sithPhysics_UpdateJeepWheels(SithThing *pThing, SithJeepState *pJeepState) {
    F5Vec3fPadded _sf[7];
    f32 negDrop_3;
    f32 negDrop_2;
    f32 negDrop_0b;
    f32 negDrop_3b;
    f32 stepScaleFloat;
    f32 corner0Field04Float;
    f32 remDist_1;
    f32 remDist_1b;
    f32 remDist_2b;
    f32 negHalfDimZFloat;
    f32 halfDimYFloat;
    f32 negHalfDimY;
    f32 pullStep;
    f32 halfDimXFloat;
    f32 negHalfDimXFloat;
    f32 upOrDot;
    f32 upZ_1;
    f32 upZ_1b;
    f32 upZ_2b;
    f32 upZ_2;
    f32 upZ_0b;
    f32 upZ_3b;
    f32 upZ_3;
    f32 corner3Field04Float;
    f32 remDist_2;
    f32 remDist_0b;
    f32 remDist_3b;
    f32 negDrop_0;
    f32 negDrop_1;
    f32 negDrop_1b;
    f32 negDrop_2b;
    f32 unusedF10_1;
    f32 unusedF10_2;
    f32 unusedF10_3;
    f32 unusedF10_4;
    f32 dropStep;
    f32 dropAmt_1b;
    f32 dropAmt_3b;
    f32 dropAmt_2b;
    f32 dropAmt_0;
    f32 dropAmt_2;
    f32 dropAmt_1;
    f32 dropAmt_0b;
    f32 minImpact;
    f32 zeroF;
    f32 nrm_x;
    f32 nrm_y;
    f32 nrm_z;
    f32 *pOrientMtxPtr;
    s32 cornerStateCode;
    s32 state_2_chk;
    s32 corner3StateCode;
    s32 state_0;
    s32 state_3;
    s32 state_0_chk;
    s32 state_1_chk;
    s32 numFree;
    s32 numContact;
    u32 wheelIdx;
    u8 bPrevWheelsLoose;
    SithPhysicsInfo *pWheelSubBlock;
    SithJeepWheel *pWheel;

    halfDimXFloat = pJeepState->wheelOffset.x * 0.5f;
    pOrientMtxPtr = &pThing->orient.rvec.x;
    pWheelSubBlock = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
    halfDimYFloat = pJeepState->wheelOffset.y * 0.5f;
    pJeepState->numTorqueWheels = 0;
    zeroF = 0.0f;
    pJeepState->torque.z = zeroF;
    pJeepState->torque.y = zeroF;
    negHalfDimXFloat = -halfDimXFloat;
    pJeepState->torque.x = zeroF;
    negHalfDimZFloat = -(pJeepState->wheelOffset.z * 0.5f);
    _sf[0].y = halfDimYFloat;
    _sf[0].x = negHalfDimXFloat;
    _sf[0].z = negHalfDimZFloat;
    math_scalar_util_4(pOrientMtxPtr, &_sf[0].x, &_sf[0].x);
    _sf[0].x += pThing->pos.x;
    _sf[0].y += pThing->pos.y;
    _sf[0].z += pThing->pos.z;
    sithPhysics_UpdateJeepWheelContact(pThing, &pJeepState->aWheels[0], &_sf[0].x);
    _sf[0].x = halfDimXFloat;
    _sf[0].y = halfDimYFloat;
    _sf[0].z = negHalfDimZFloat;
    math_scalar_util_4(pOrientMtxPtr, &_sf[0].x, &_sf[0].x);
    _sf[0].x += pThing->pos.x;
    _sf[0].y += pThing->pos.y;
    _sf[0].z += pThing->pos.z;
    sithPhysics_UpdateJeepWheelContact(pThing, &pJeepState->aWheels[3], &_sf[0].x);
    negHalfDimY = -halfDimYFloat;
    _sf[0].x = negHalfDimXFloat;
    _sf[0].z = negHalfDimZFloat;
    _sf[0].y = negHalfDimY;
    math_scalar_util_4(pOrientMtxPtr, &_sf[0].x, &_sf[0].x);
    _sf[0].x += pThing->pos.x;
    _sf[0].y += pThing->pos.y;
    _sf[0].z += pThing->pos.z;
    sithPhysics_UpdateJeepWheelContact(pThing, &pJeepState->aWheels[1], &_sf[0].x);
    _sf[0].x = halfDimXFloat;
    _sf[0].y = negHalfDimY;
    _sf[0].z = negHalfDimZFloat;
    math_scalar_util_4(pOrientMtxPtr, &_sf[0].x, &_sf[0].x);
    _sf[0].x += pThing->pos.x;
    _sf[0].y += pThing->pos.y;
    _sf[0].z += pThing->pos.z;
    sithPhysics_UpdateJeepWheelContact(pThing, &pJeepState->aWheels[2], &_sf[0].x);
    bPrevWheelsLoose = pJeepState->bWheelsLoose;
    numFree = 0;
    numContact = 0;
    for (wheelIdx = 0; wheelIdx < 4U; wheelIdx++) {
        cornerStateCode = pJeepState->aWheels[wheelIdx].contactState;
        if (cornerStateCode == 2) {
            numFree += 1;
        } else {
            numContact += cornerStateCode == 4;
        }
    }
    if ((numFree == 4) || ((numFree == 3) && (numContact == 1)) || ((numFree == 2) && (numContact == 2))) {
        pJeepState->bWheelsLoose = 1U;
    } else {
        pJeepState->bWheelsLoose = 0U;
    }
    if (bPrevWheelsLoose == 0) {
        if (pJeepState->bWheelsLoose != 0) {
            pJeepState->secWheelsLooseTime = 0.0f;
        }
    } else if (pJeepState->bWheelsLoose != 0) {
        pJeepState->secWheelsLooseTime = (f32) (pJeepState->secWheelsLooseTime + frame_dt);
    }
    stepScaleFloat = g_sithPhysics_jeepWheelDropSpeed * frame_dt;
    pullStep = g_sithPhysics_jeepWheelPullSpeed * frame_dt;
    pWheelSubBlock->thrust.z = 0.0f;
    if (pJeepState->bWheelsLoose == 0) {
        corner3StateCode = pJeepState->aWheels[3].contactState;
        minImpact = 1.0f;
        if (corner3StateCode != 2) {

        } else if (pJeepState->aWheels[0].contactState == corner3StateCode) {
            _sf[6].x = pThing->orient.rvec.z;
            _sf[6].y = pThing->orient.lvec.z;
            corner3Field04Float = pJeepState->aWheels[3].penetration;
            upZ_3 = pThing->orient.uvec.z;
            _sf[6].z = upZ_3;
            dropStep = (!(stepScaleFloat < corner3Field04Float)) ? corner3Field04Float : stepScaleFloat;
            if (upZ_3 < pWheelSubBlock->thrust.z) {
                dropStep *= -upZ_3;
            } else {
                dropStep *= upZ_3;
            }
            negDrop_3 = -dropStep;
            corner0Field04Float = pJeepState->aWheels[0].penetration;
            dropAmt_0 = stepScaleFloat;
            pJeepState->aWheels[3].contactPos.x = (f32) (pJeepState->aWheels[3].contactPos.x + (_sf[6].x * negDrop_3));
            pJeepState->aWheels[3].contactPos.y = (f32) (pJeepState->aWheels[3].contactPos.y + (_sf[6].y * negDrop_3));
            pJeepState->aWheels[3].contactPos.z = (f32) (pJeepState->aWheels[3].contactPos.z + (_sf[6].z * negDrop_3));
            pJeepState->aWheels[3].penetration = (f32) (pJeepState->aWheels[3].penetration - dropStep);
            if (!(stepScaleFloat < corner0Field04Float)) {
                dropAmt_0 = corner0Field04Float;
            }
            upOrDot = pThing->orient.uvec.z;
            if (upOrDot < 0.0f) {
                dropAmt_0 *= -upOrDot;
            } else {
                dropAmt_0 *= upOrDot;
            }
            negDrop_0 = -dropAmt_0;
            pJeepState->aWheels[0].contactPos.x = (f32) (pJeepState->aWheels[0].contactPos.x + (_sf[6].x * negDrop_0));
            pJeepState->aWheels[0].contactPos.y = (f32) (pJeepState->aWheels[0].contactPos.y + (_sf[6].y * negDrop_0));
            pJeepState->aWheels[0].contactPos.z = (f32) (pJeepState->aWheels[0].contactPos.z + (_sf[6].z * negDrop_0));
            pJeepState->aWheels[0].penetration = (f32) (pJeepState->aWheels[0].penetration - dropAmt_0);
        }
        if ((pJeepState->aWheels[2].contactState == 2) && (pJeepState->aWheels[1].contactState == pJeepState->aWheels[2].contactState)) {
            _sf[6].x = pThing->orient.rvec.z;
            _sf[6].y = pThing->orient.lvec.z;
            remDist_2 = pJeepState->aWheels[2].penetration;
            upZ_2 = pThing->orient.uvec.z;
            dropAmt_2 = stepScaleFloat;
            _sf[6].z = upZ_2;
            if (!(stepScaleFloat < remDist_2)) {
                dropAmt_2 = remDist_2;
            }
            if (upZ_2 < 0.0f) {
                dropAmt_2 *= -upZ_2;
            } else {
                dropAmt_2 *= upZ_2;
            }
            negDrop_2 = -dropAmt_2;
            remDist_1 = pJeepState->aWheels[1].penetration;
            dropAmt_1 = stepScaleFloat;
            pJeepState->aWheels[2].contactPos.x = (f32) (pJeepState->aWheels[2].contactPos.x + (_sf[6].x * negDrop_2));
            pJeepState->aWheels[2].contactPos.y = (f32) (pJeepState->aWheels[2].contactPos.y + (_sf[6].y * negDrop_2));
            pJeepState->aWheels[2].contactPos.z = (f32) (pJeepState->aWheels[2].contactPos.z + (_sf[6].z * negDrop_2));
            pJeepState->aWheels[2].penetration = (f32) (pJeepState->aWheels[2].penetration - dropAmt_2);
            if (!(stepScaleFloat < remDist_1)) {
                dropAmt_1 = remDist_1;
            }
            upZ_1 = pThing->orient.uvec.z;
            if (upZ_1 < 0.0f) {
                dropAmt_1 *= -upZ_1;
            } else {
                dropAmt_1 *= upZ_1;
            }
            negDrop_1 = -dropAmt_1;
            pJeepState->aWheels[1].contactPos.x = (f32) (pJeepState->aWheels[1].contactPos.x + (_sf[6].x * negDrop_1));
            pJeepState->aWheels[1].contactPos.y = (f32) (pJeepState->aWheels[1].contactPos.y + (_sf[6].y * negDrop_1));
            pJeepState->aWheels[1].contactPos.z = (f32) (pJeepState->aWheels[1].contactPos.z + (_sf[6].z * negDrop_1));
            pJeepState->aWheels[1].penetration = (f32) (pJeepState->aWheels[1].penetration - dropAmt_1);
        }
        state_0 = pJeepState->aWheels[0].contactState;
        if (state_0 != 2) {

        } else if (pJeepState->aWheels[1].contactState == state_0) {
            _sf[6].x = pThing->orient.rvec.z;
            _sf[6].y = pThing->orient.lvec.z;
            remDist_0b = pJeepState->aWheels[0].penetration;
            upZ_0b = pThing->orient.uvec.z;
            dropAmt_0b = stepScaleFloat;
            _sf[6].z = upZ_0b;
            if (!(stepScaleFloat < remDist_0b)) {
                dropAmt_0b = remDist_0b;
            }
            if (upZ_0b < 0.0f) {
                dropAmt_0b *= -upZ_0b;
            } else {
                dropAmt_0b *= upZ_0b;
            }
            negDrop_0b = -dropAmt_0b;
            remDist_1b = pJeepState->aWheels[1].penetration;
            dropAmt_1b = stepScaleFloat;
            pJeepState->aWheels[0].contactPos.x = (f32) (pJeepState->aWheels[0].contactPos.x + (_sf[6].x * negDrop_0b));
            pJeepState->aWheels[0].contactPos.y = (f32) (pJeepState->aWheels[0].contactPos.y + (_sf[6].y * negDrop_0b));
            pJeepState->aWheels[0].contactPos.z = (f32) (pJeepState->aWheels[0].contactPos.z + (_sf[6].z * negDrop_0b));
            pJeepState->aWheels[0].penetration = (f32) (pJeepState->aWheels[0].penetration - dropAmt_0b);
            if (!(stepScaleFloat < remDist_1b)) {
                dropAmt_1b = remDist_1b;
            }
            upZ_1b = pThing->orient.uvec.z;
            if (upZ_1b < 0.0f) {
                dropAmt_1b *= -upZ_1b;
            } else {
                dropAmt_1b *= upZ_1b;
            }
            negDrop_1b = -dropAmt_1b;
            pJeepState->aWheels[1].contactPos.x = (f32) (pJeepState->aWheels[1].contactPos.x + (_sf[6].x * negDrop_1b));
            pJeepState->aWheels[1].contactPos.y = (f32) (pJeepState->aWheels[1].contactPos.y + (_sf[6].y * negDrop_1b));
            pJeepState->aWheels[1].contactPos.z = (f32) (pJeepState->aWheels[1].contactPos.z + (_sf[6].z * negDrop_1b));
            pJeepState->aWheels[1].penetration = (f32) (pJeepState->aWheels[1].penetration - dropAmt_1b);
        }
        corner3StateCode = pJeepState->aWheels[3].contactState;
        if (corner3StateCode != 2) {

        } else if (pJeepState->aWheels[2].contactState == corner3StateCode) {
            _sf[6].x = pThing->orient.rvec.z;
            _sf[6].y = pThing->orient.lvec.z;
            remDist_3b = pJeepState->aWheels[3].penetration;
            upZ_3b = pThing->orient.uvec.z;
            dropAmt_3b = stepScaleFloat;
            _sf[6].z = upZ_3b;
            if (!(stepScaleFloat < remDist_3b)) {
                dropAmt_3b = remDist_3b;
            }
            if (upZ_3b < 0.0f) {
                dropAmt_3b *= -upZ_3b;
            } else {
                dropAmt_3b *= upZ_3b;
            }
            negDrop_3b = -dropAmt_3b;
            remDist_2b = pJeepState->aWheels[2].penetration;
            pJeepState->aWheels[3].contactPos.x = (f32) (pJeepState->aWheels[3].contactPos.x + (_sf[6].x * negDrop_3b));
            pJeepState->aWheels[3].contactPos.y = (f32) (pJeepState->aWheels[3].contactPos.y + (_sf[6].y * negDrop_3b));
            pJeepState->aWheels[3].contactPos.z = (f32) (pJeepState->aWheels[3].contactPos.z + (_sf[6].z * negDrop_3b));
            pJeepState->aWheels[3].penetration = (f32) (pJeepState->aWheels[3].penetration - dropAmt_3b);
            dropAmt_2b = (!(stepScaleFloat < remDist_2b)) ? remDist_2b : stepScaleFloat;
            upZ_2b = pThing->orient.uvec.z;
            if (upZ_2b < 0.0f) {
                dropAmt_2b *= -upZ_2b;
            } else {
                dropAmt_2b *= upZ_2b;
            }
            negDrop_2b = -dropAmt_2b;
            pJeepState->aWheels[2].contactPos.x = (f32) (pJeepState->aWheels[2].contactPos.x + (_sf[6].x * negDrop_2b));
            pJeepState->aWheels[2].contactPos.y = (f32) (pJeepState->aWheels[2].contactPos.y + (_sf[6].y * negDrop_2b));
            pJeepState->aWheels[2].contactPos.z = (f32) (pJeepState->aWheels[2].contactPos.z + (_sf[6].z * negDrop_2b));
            pJeepState->aWheels[2].penetration = (f32) (pJeepState->aWheels[2].penetration - dropAmt_2b);
            }
        pWheel = &pJeepState->aWheels[3];
        if (pJeepState->aWheels[3].contactState == 4) {
            _sf[6].x = pThing->orient.rvec.z;
            _sf[6].y = pThing->orient.lvec.z;
            _sf[6].z = pThing->orient.uvec.z;
            _sf[5].x = (def_plane_nrm_x.y * pWheel->contactNormal.z) - (def_plane_nrm_x.z * pWheel->contactNormal.y);
            _sf[5].y = (def_plane_nrm_x.z * pWheel->contactNormal.x) - (def_plane_nrm_x.x * pWheel->contactNormal.z);
            _sf[5].z = (def_plane_nrm_x.x * pWheel->contactNormal.y) - (def_plane_nrm_x.y * pWheel->contactNormal.x);
            _sf[4].x = (_sf[5].y * pWheel->contactNormal.z) - (_sf[5].z * pWheel->contactNormal.y);
            _sf[4].y = (_sf[5].z * pWheel->contactNormal.x) - (_sf[5].x * pWheel->contactNormal.z);
            _sf[4].z = (_sf[5].x * pWheel->contactNormal.y) - (_sf[5].y * pWheel->contactNormal.x);
            {
                dropStep = pullStep * -_sf[4].z;
                dropStep = (dropStep < pWheel->maxImpulse) ? dropStep : pWheel->maxImpulse;
                pWheel->contactPos.x += _sf[4].x * dropStep;
                pWheel->contactPos.y += _sf[4].y * dropStep;
                pWheel->contactPos.z += _sf[4].z * dropStep;
            }
            {
                f32 neg_dot;
                upOrDot = (_sf[6].x * (pWheel->contactNormal.x - def_plane_org_x.x)) + (_sf[6].y * (pWheel->contactNormal.y - def_plane_org_x.y)) + (_sf[6].z * (pWheel->contactNormal.z - def_plane_org_x.z));
                neg_dot = -upOrDot;
                _sf[1].x = pWheel->contactNormal.x + (_sf[6].x * neg_dot);
                _sf[1].y = pWheel->contactNormal.y + (_sf[6].y * neg_dot);
                _sf[1].z = pWheel->contactNormal.z + (_sf[6].z * neg_dot);
            }
            vec3_normalize(&_sf[1].x);
            {
                f32 dot = (_sf[1].x * pWheelSubBlock->velocity.x) + (_sf[1].y * pWheelSubBlock->velocity.y) + (_sf[1].z * pWheelSubBlock->velocity.z);
                if (dot < 0.0f) {
                    f32 neg;
                    dot *= (slip_reference_height_cell - pWheel->contactNormal.z);
                    dot *= slip_response_gain_cell;
                    neg = -dot;
                    pWheelSubBlock->velocity.x += _sf[1].x * neg;
                    pWheelSubBlock->velocity.y += _sf[1].y * neg;
                    pWheelSubBlock->velocity.z += _sf[1].z * neg;
                    if (dot < minImpact) {
                        minImpact = dot;
                    }
                }
            }
        }
        pWheel = &pJeepState->aWheels[0];
        if (pJeepState->aWheels[0].contactState == 4) {
            _sf[6].x = pThing->orient.rvec.z;
            _sf[6].y = pThing->orient.lvec.z;
            _sf[6].z = pThing->orient.uvec.z;
            _sf[5].x = (def_plane_nrm_x.y * pWheel->contactNormal.z) - (def_plane_nrm_x.z * pWheel->contactNormal.y);
            _sf[5].y = (def_plane_nrm_x.z * pWheel->contactNormal.x) - (def_plane_nrm_x.x * pWheel->contactNormal.z);
            _sf[5].z = (def_plane_nrm_x.x * pWheel->contactNormal.y) - (def_plane_nrm_x.y * pWheel->contactNormal.x);
            _sf[4].x = (_sf[5].y * pWheel->contactNormal.z) - (_sf[5].z * pWheel->contactNormal.y);
            _sf[4].y = (_sf[5].z * pWheel->contactNormal.x) - (_sf[5].x * pWheel->contactNormal.z);
            _sf[4].z = (_sf[5].x * pWheel->contactNormal.y) - (_sf[5].y * pWheel->contactNormal.x);
            {
                dropStep = pullStep * -_sf[4].z;
                dropStep = (dropStep < pWheel->maxImpulse) ? dropStep : pWheel->maxImpulse;
                pWheel->contactPos.x += _sf[4].x * dropStep;
                pWheel->contactPos.y += _sf[4].y * dropStep;
                pWheel->contactPos.z += _sf[4].z * dropStep;
            }
            {
                f32 neg_dot;
                upOrDot = (_sf[6].x * (pWheel->contactNormal.x - def_plane_org_x.x)) + (_sf[6].y * (pWheel->contactNormal.y - def_plane_org_x.y)) + (_sf[6].z * (pWheel->contactNormal.z - def_plane_org_x.z));
                neg_dot = -upOrDot;
                _sf[1].x = pWheel->contactNormal.x + (_sf[6].x * neg_dot);
                _sf[1].y = pWheel->contactNormal.y + (_sf[6].y * neg_dot);
                _sf[1].z = pWheel->contactNormal.z + (_sf[6].z * neg_dot);
            }
            vec3_normalize(&_sf[1].x);
            {
                f32 dot = (_sf[1].x * pWheelSubBlock->velocity.x) + (_sf[1].y * pWheelSubBlock->velocity.y) + (_sf[1].z * pWheelSubBlock->velocity.z);
                if (dot < 0.0f) {
                    f32 neg;
                    dot *= (slip_reference_height_cell - pWheel->contactNormal.z);
                    dot *= slip_response_gain_cell;
                    neg = -dot;
                    pWheelSubBlock->velocity.x += _sf[1].x * neg;
                    pWheelSubBlock->velocity.y += _sf[1].y * neg;
                    pWheelSubBlock->velocity.z += _sf[1].z * neg;
                    if (dot < minImpact) {
                        minImpact = dot;
                    }
                }
            }
        }
        pWheel = &pJeepState->aWheels[1];
        if (pJeepState->aWheels[1].contactState == 4) {
            _sf[5].x = (def_plane_nrm_x.y * pWheel->contactNormal.z) - (def_plane_nrm_x.z * pWheel->contactNormal.y);
            _sf[5].y = (def_plane_nrm_x.z * pWheel->contactNormal.x) - (def_plane_nrm_x.x * pWheel->contactNormal.z);
            _sf[5].z = (def_plane_nrm_x.x * pWheel->contactNormal.y) - (def_plane_nrm_x.y * pWheel->contactNormal.x);
            _sf[4].x = (_sf[5].y * pWheel->contactNormal.z) - (_sf[5].z * pWheel->contactNormal.y);
            _sf[4].y = (_sf[5].z * pWheel->contactNormal.x) - (_sf[5].x * pWheel->contactNormal.z);
            _sf[4].z = (_sf[5].x * pWheel->contactNormal.y) - (_sf[5].y * pWheel->contactNormal.x);
            {
                dropStep = pullStep * -_sf[4].z;
                dropStep = (dropStep < pWheel->maxImpulse) ? dropStep : pWheel->maxImpulse;
                pWheel->contactPos.x += _sf[4].x * dropStep;
                pWheel->contactPos.y += _sf[4].y * dropStep;
                pWheel->contactPos.z += _sf[4].z * dropStep;
            }
            _sf[6].x = pThing->orient.rvec.z;
            _sf[6].y = pThing->orient.lvec.z;
            _sf[6].z = pThing->orient.uvec.z;
            {
                f32 neg_dot;
                upOrDot = (_sf[6].x * (pWheel->contactNormal.x - def_plane_org_x.x)) + (_sf[6].y * (pWheel->contactNormal.y - def_plane_org_x.y)) + (_sf[6].z * (pWheel->contactNormal.z - def_plane_org_x.z));
                neg_dot = -upOrDot;
                _sf[1].x = pWheel->contactNormal.x + (_sf[6].x * neg_dot);
                _sf[1].y = pWheel->contactNormal.y + (_sf[6].y * neg_dot);
                _sf[1].z = pWheel->contactNormal.z + (_sf[6].z * neg_dot);
            }
            vec3_normalize(&_sf[1].x);
            {
                f32 dot = (_sf[1].x * pWheelSubBlock->velocity.x) + (_sf[1].y * pWheelSubBlock->velocity.y) + (_sf[1].z * pWheelSubBlock->velocity.z);
                if (dot < 0.0f) {
                    f32 neg;
                    dot *= (slip_reference_height_cell - pWheel->contactNormal.z);
                    dot *= slip_response_gain_cell;
                    neg = -dot;
                    pWheelSubBlock->velocity.x += _sf[1].x * neg;
                    pWheelSubBlock->velocity.y += _sf[1].y * neg;
                    pWheelSubBlock->velocity.z += _sf[1].z * neg;
                    if (dot < minImpact) {
                        minImpact = dot;
                    }
                }
            }
        }
        pWheel = &pJeepState->aWheels[2];
        if (pJeepState->aWheels[2].contactState == 4) {
            _sf[6].x = pThing->orient.rvec.z;
            _sf[6].y = pThing->orient.lvec.z;
            _sf[6].z = pThing->orient.uvec.z;
            _sf[5].x = (def_plane_nrm_x.y * pWheel->contactNormal.z) - (def_plane_nrm_x.z * pWheel->contactNormal.y);
            _sf[5].y = (def_plane_nrm_x.z * pWheel->contactNormal.x) - (def_plane_nrm_x.x * pWheel->contactNormal.z);
            _sf[5].z = (def_plane_nrm_x.x * pWheel->contactNormal.y) - (def_plane_nrm_x.y * pWheel->contactNormal.x);
            _sf[4].x = (_sf[5].y * pWheel->contactNormal.z) - (_sf[5].z * pWheel->contactNormal.y);
            _sf[4].y = (_sf[5].z * pWheel->contactNormal.x) - (_sf[5].x * pWheel->contactNormal.z);
            _sf[4].z = (_sf[5].x * pWheel->contactNormal.y) - (_sf[5].y * pWheel->contactNormal.x);
            {
                dropStep = pullStep * -_sf[4].z;
                dropStep = (dropStep < pWheel->maxImpulse) ? dropStep : pWheel->maxImpulse;
                pWheel->contactPos.x += _sf[4].x * dropStep;
                pWheel->contactPos.y += _sf[4].y * dropStep;
                pWheel->contactPos.z += _sf[4].z * dropStep;
            }
            {
                f32 neg_dot;
                upOrDot = (_sf[6].x * (pWheel->contactNormal.x - def_plane_org_x.x)) + (_sf[6].y * (pWheel->contactNormal.y - def_plane_org_x.y)) + (_sf[6].z * (pWheel->contactNormal.z - def_plane_org_x.z));
                neg_dot = -upOrDot;
                _sf[1].x = pWheel->contactNormal.x + (_sf[6].x * neg_dot);
                _sf[1].y = pWheel->contactNormal.y + (_sf[6].y * neg_dot);
                _sf[1].z = pWheel->contactNormal.z + (_sf[6].z * neg_dot);
            }
            vec3_normalize(&_sf[1].x);
            {
                f32 dot = (_sf[1].x * pWheelSubBlock->velocity.x) + (_sf[1].y * pWheelSubBlock->velocity.y) + (_sf[1].z * pWheelSubBlock->velocity.z);
                if (dot < 0.0f) {
                    f32 neg;
                    dot *= (slip_reference_height_cell - pWheel->contactNormal.z);
                    dot *= slip_response_gain_cell;
                    neg = -dot;
                    pWheelSubBlock->velocity.x += _sf[1].x * neg;
                    pWheelSubBlock->velocity.y += _sf[1].y * neg;
                    pWheelSubBlock->velocity.z += _sf[1].z * neg;
                    if (dot < minImpact) {
                        minImpact = dot;
                    }
                }
            }
        }
        if (minImpact < g_sithPhysics_jeepWheelImpactThresh) {
            sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_LANDHARD);
            sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_LAND, 0, 0.0f);
        }
    }
    state_3 = pJeepState->aWheels[3].contactState;
    {
        f32 sx = pJeepState->aWheels[3].contactPos.x + pJeepState->aWheels[0].contactPos.x;
        f32 sy = pJeepState->aWheels[3].contactPos.y + pJeepState->aWheels[0].contactPos.y;
        f32 sz = pJeepState->aWheels[3].contactPos.z + pJeepState->aWheels[0].contactPos.z;
        pJeepState->impulse.x = (sx + pJeepState->aWheels[1].contactPos.x + pJeepState->aWheels[2].contactPos.x) * 0.25f;
        pJeepState->impulse.y = (sy + pJeepState->aWheels[1].contactPos.y + pJeepState->aWheels[2].contactPos.y) * 0.25f;
        pJeepState->impulse.z = (sz + pJeepState->aWheels[1].contactPos.z + pJeepState->aWheels[2].contactPos.z) * 0.25f;
    }
    pWheel = &pJeepState->aWheels[3];
    if (((state_3 == 1) || (state_3 == 3)) != 0) {
        _sf[6].x = pThing->orient.rvec.y;
        _sf[6].y = pThing->orient.lvec.y;
        _sf[6].z = pThing->orient.uvec.y;
        _sf[3].x = (_sf[6].y * pWheel->contactNormal.z) - (_sf[6].z * pWheel->contactNormal.y);
        _sf[3].y = (_sf[6].z * pWheel->contactNormal.x) - (_sf[6].x * pWheel->contactNormal.z);
        _sf[3].z = (_sf[6].x * pWheel->contactNormal.y) - (_sf[6].y * pWheel->contactNormal.x);
        _sf[2].x = (pWheel->contactNormal.y * _sf[3].z) - (pWheel->contactNormal.z * _sf[3].y);
        _sf[2].y = (pWheel->contactNormal.z * _sf[3].x) - (pWheel->contactNormal.x * _sf[3].z);
        _sf[2].z = (pWheel->contactNormal.x * _sf[3].y) - (pWheel->contactNormal.y * _sf[3].x);
        pJeepState->torque.x += _sf[2].x;
        pJeepState->torque.y += _sf[2].y;
        pJeepState->torque.z += _sf[2].z;
        pJeepState->numTorqueWheels += 1;
    }
    state_0_chk = pJeepState->aWheels[0].contactState;
    pWheel = &pJeepState->aWheels[0];
    if (((state_0_chk == 1) || (state_0_chk == 3)) != 0) {
        _sf[6].x = pThing->orient.rvec.y;
        _sf[6].y = pThing->orient.lvec.y;
        _sf[6].z = pThing->orient.uvec.y;
        _sf[3].x = (_sf[6].y * pWheel->contactNormal.z) - (_sf[6].z * pWheel->contactNormal.y);
        _sf[3].y = (_sf[6].z * pWheel->contactNormal.x) - (_sf[6].x * pWheel->contactNormal.z);
        _sf[3].z = (_sf[6].x * pWheel->contactNormal.y) - (_sf[6].y * pWheel->contactNormal.x);
        _sf[2].x = (pWheel->contactNormal.y * _sf[3].z) - (pWheel->contactNormal.z * _sf[3].y);
        _sf[2].y = (pWheel->contactNormal.z * _sf[3].x) - (pWheel->contactNormal.x * _sf[3].z);
        _sf[2].z = (pWheel->contactNormal.x * _sf[3].y) - (pWheel->contactNormal.y * _sf[3].x);
        pJeepState->torque.x += _sf[2].x;
        pJeepState->torque.y += _sf[2].y;
        pJeepState->torque.z += _sf[2].z;
        pJeepState->numTorqueWheels += 1;
    }
    state_1_chk = pJeepState->aWheels[1].contactState;
    pWheel = &pJeepState->aWheels[1];
    if (((state_1_chk == 1) || (state_1_chk == 3)) != 0) {
        _sf[6].x = pThing->orient.rvec.y;
        _sf[6].y = pThing->orient.lvec.y;
        _sf[6].z = pThing->orient.uvec.y;
        _sf[3].x = (_sf[6].y * pWheel->contactNormal.z) - (_sf[6].z * pWheel->contactNormal.y);
        _sf[3].y = (_sf[6].z * pWheel->contactNormal.x) - (_sf[6].x * pWheel->contactNormal.z);
        _sf[3].z = (_sf[6].x * pWheel->contactNormal.y) - (_sf[6].y * pWheel->contactNormal.x);
        _sf[2].x = (pWheel->contactNormal.y * _sf[3].z) - (pWheel->contactNormal.z * _sf[3].y);
        _sf[2].y = (pWheel->contactNormal.z * _sf[3].x) - (pWheel->contactNormal.x * _sf[3].z);
        _sf[2].z = (pWheel->contactNormal.x * _sf[3].y) - (pWheel->contactNormal.y * _sf[3].x);
        pJeepState->torque.x += _sf[2].x;
        pJeepState->torque.y += _sf[2].y;
        pJeepState->torque.z += _sf[2].z;
        pJeepState->numTorqueWheels += 1;
    }
    state_2_chk = pJeepState->aWheels[2].contactState;
    pWheel = &pJeepState->aWheels[2];
    if (((state_2_chk == 1) || (state_2_chk == 3)) != 0) {
        _sf[6].x = pThing->orient.rvec.y;
        _sf[6].y = pThing->orient.lvec.y;
        _sf[6].z = pThing->orient.uvec.y;
        _sf[3].x = (_sf[6].y * pWheel->contactNormal.z) - (_sf[6].z * pWheel->contactNormal.y);
        _sf[3].y = (_sf[6].z * pWheel->contactNormal.x) - (_sf[6].x * pWheel->contactNormal.z);
        _sf[3].z = (_sf[6].x * pWheel->contactNormal.y) - (_sf[6].y * pWheel->contactNormal.x);
        _sf[2].x = (pWheel->contactNormal.y * _sf[3].z) - (pWheel->contactNormal.z * _sf[3].y);
        _sf[2].y = (pWheel->contactNormal.z * _sf[3].x) - (pWheel->contactNormal.x * _sf[3].z);
        _sf[2].z = (pWheel->contactNormal.x * _sf[3].y) - (pWheel->contactNormal.y * _sf[3].x);
        pJeepState->torque.x += _sf[2].x;
        pJeepState->torque.y += _sf[2].y;
        pJeepState->torque.z += _sf[2].z;
        pJeepState->numTorqueWheels += 1;
    }
    vec3_normalize(&pJeepState->torque);
}
/* --- member 2: sithPhysics_GetJeepChassisNormal --- */


#define ACCUM_CORNER(a, b, c) \
    if ((a).contactState != 0 && (b).contactState != 0 && (c).contactState != 0) { \
        ab.x = (b).contactPos.x - (a).contactPos.x; \
        ab.y = (b).contactPos.y - (a).contactPos.y; \
        ab.z = (b).contactPos.z - (a).contactPos.z; \
        bc.x = (c).contactPos.x - (b).contactPos.x; \
        bc.y = (c).contactPos.y - (b).contactPos.y; \
        bc.z = (c).contactPos.z - (b).contactPos.z; \
        cross.x = ab.y * bc.z - ab.z * bc.y; \
        cross.y = ab.z * bc.x - ab.x * bc.z; \
        cross.z = ab.x * bc.y - ab.y * bc.x; \
        vec3_normalize(&cross); \
        accum_vec->x += cross.x; \
        accum_vec->y += cross.y; \
        accum_vec->z += cross.z; \
    }

void sithPhysics_GetJeepChassisNormal(SithThing *body_ctx, SithJeepState *joint_ctx, rdVector3 *accum_vec) {
    SithVec3Padded ab;
    SithVec3Padded bc;
    SithVec3Padded cross;
    SithVec3Padded v_a;
    SithVec3Padded v_b;
    SithVec3Padded v_c;
    SithPhysicsInfo *bv;
    f32 scale;
    f32 dt_scale;
    f32 zero;

    zero = 0.0f;
    bv = ((SithPhysicsInfo *)&body_ctx->flags3U.flags3);
    accum_vec->z = zero;
    accum_vec->y = zero;
    accum_vec->x = zero;

    ACCUM_CORNER(joint_ctx->aWheels[3], joint_ctx->aWheels[0], joint_ctx->aWheels[1]);
    ACCUM_CORNER(joint_ctx->aWheels[0], joint_ctx->aWheels[1], joint_ctx->aWheels[2]);
    ACCUM_CORNER(joint_ctx->aWheels[1], joint_ctx->aWheels[2], joint_ctx->aWheels[3]);
    ACCUM_CORNER(joint_ctx->aWheels[2], joint_ctx->aWheels[3], joint_ctx->aWheels[0]);

    vec3_normalize(accum_vec);
    scale = joint_ctx->wheelOffset.z * 0.5f;
    joint_ctx->centerOfMass.x = joint_ctx->impulse.x + accum_vec->x * scale;
    joint_ctx->centerOfMass.y = joint_ctx->impulse.y + accum_vec->y * scale;
    joint_ctx->centerOfMass.z = joint_ctx->impulse.z + accum_vec->z * scale;

    dt_scale = g_sithPhysics_jeepChassisEdgeVelScale * frame_dt;
    if (joint_ctx->aWheels[3].contactState == 4 || joint_ctx->aWheels[0].contactState == 4 ||
        joint_ctx->aWheels[1].contactState == 4 || joint_ctx->aWheels[2].contactState == 4) {
        f32 dot;
        f32 w;
        v_b.x = joint_ctx->aWheels[3].contactPos.x - joint_ctx->aWheels[2].contactPos.x;
        v_b.y = joint_ctx->aWheels[3].contactPos.y - joint_ctx->aWheels[2].contactPos.y;
        v_b.z = joint_ctx->aWheels[3].contactPos.z - joint_ctx->aWheels[2].contactPos.z;
        v_a.x = body_ctx->orient.rvec.x;
        v_a.y = body_ctx->orient.lvec.x;
        v_a.z = body_ctx->orient.uvec.x;
        dot = v_b.x * v_a.x + v_b.y * v_a.y + v_b.z * v_a.z;
        if (joint_ctx->aWheels[3].contactState == 4 && joint_ctx->aWheels[2].contactState != 4) {
            w = joint_ctx->aWheels[3].contactNormal.z;
            goto apply_edge1;
        } else if (joint_ctx->aWheels[2].contactState == 4 && joint_ctx->aWheels[3].contactState != 4) {
            w = joint_ctx->aWheels[2].contactNormal.z;
apply_edge1:
            dot *= (2.0f - w);
            dot *= vec3_length(&bv->velocity);
            bv->angularVelocity.y -= dot * dt_scale;
        }
        v_c.x = joint_ctx->aWheels[0].contactPos.x - joint_ctx->aWheels[1].contactPos.x;
        v_c.y = joint_ctx->aWheels[0].contactPos.y - joint_ctx->aWheels[1].contactPos.y;
        v_c.z = joint_ctx->aWheels[0].contactPos.z - joint_ctx->aWheels[1].contactPos.z;
        dot = v_c.x * v_a.x + v_c.y * v_a.y + v_c.z * v_a.z;
        if (joint_ctx->aWheels[0].contactState == 4 && joint_ctx->aWheels[1].contactState != 4) {
            w = joint_ctx->aWheels[3].contactNormal.z;
            goto apply_edge2;
        } else if (joint_ctx->aWheels[1].contactState == 4 && joint_ctx->aWheels[0].contactState != 4) {
            w = joint_ctx->aWheels[0].contactNormal.z;
apply_edge2:
            dot *= (2.0f - w);
            dot *= vec3_length(&bv->velocity);
            bv->angularVelocity.y -= dot * dt_scale;
        }
    }

    if (joint_ctx->bWheelsLoose != 0 && body_ctx->attachFlags != 0) {
        f32 t;
        v_c.x = accum_vec->x;
        v_c.y = accum_vec->y;
        v_c.z = 0.0f;
        vec3_normalize(&v_c);
        v_b.x = v_c.y * accum_vec->z - v_c.z * accum_vec->y;
        v_b.y = v_c.z * accum_vec->x - v_c.x * accum_vec->z;
        v_b.z = v_c.x * accum_vec->y - v_c.y * accum_vec->x;
        v_a.x = accum_vec->y * v_b.z - accum_vec->z * v_b.y;
        v_a.y = accum_vec->z * v_b.x - accum_vec->x * v_b.z;
        v_a.z = accum_vec->x * v_b.y - accum_vec->y * v_b.x;
        vec3_normalize(&v_a);
        t = frame_dt * 0.1f;
        bv->velocity.x += v_a.x * t;
        bv->velocity.y += v_a.y * t;
        bv->velocity.z += v_a.z * t;
    }
}
/* --- member 3: sithPhysics_UpdateTrackJeepFx --- */


void sithPhysics_UpdateTrackJeepFx(SithThing *actorPtr, f32 *fxState) {
    s32 timerExpired;
    f32 scaledValue;
    f32 velLen;

    if (actorPtr->flagsU.flags & SITH_TF_DYING) {
        return;
    }
    fxState[1] -= frame_dt;
    timerExpired = 0;
    if (fxState[1] < 0.0f) {
        timerExpired = 1;
        fxState[1] = fxState[0];
    }
    sithSoundClass_PlayModeFirstEx(actorPtr, SITHSOUNDCLASS_LWALKMETAL, sithPhysics_trackJeepMinVol);
    if (timerExpired != 0) {
        f32 scale = (sithPhysics_trackJeepMaxVol - sithPhysics_trackJeepMinVol) / sithPhysics_trackJeepMaxSpeed;
        velLen = vec3_length(&actorPtr->physVelX);
        scaledValue = velLen * scale + sithPhysics_trackJeepMinVol;
        if (scaledValue < sithPhysics_trackJeepMinVol) {
            scaledValue = sithPhysics_trackJeepMinVol;
        } else if (scaledValue > sithPhysics_trackJeepMaxVol) {
            scaledValue = sithPhysics_trackJeepMaxVol;
        }
        sithSoundClass_FadeModeVolume(actorPtr, SITHSOUNDCLASS_LWALKMETAL, scaledValue, 0.02f);
        scale = (sithPhysics_truckMaxSndPitch - sithPhysics_truckMinSndPitch) / sithPhysics_trackJeepMaxSpeed;
        sithSoundClass_SetModePitch(actorPtr, SITHSOUNDCLASS_LWALKMETAL, velLen * scale + sithPhysics_truckMinSndPitch);
    }
}

/* --- member 4: sithPhysics_CreateJeepUserBlock --- */


s32 sithPhysics_CreateJeepUserBlock(SithThing *pThing)
{
  if (((SithJeepUserBlock *)pThing->pUserBlock) == 0)
  {
    SithJeepUserBlock *p = heap_alloc(0x17C, 0);
    pThing->pUserBlock = p;
    if (p == 0)
    {
      return 0;
    }
    mem_zero_dcache(p, 0x17C);
    if (pThing->mode_code_u8_field_9 == 9)
    {
      u32 i;
      SithJeepUserBlock *q = ((SithJeepUserBlock *)pThing->pUserBlock);
      rdVector3 *v;
      p->type = 1;
      q->state.wheelOffset.x = 0.14f;
      v = &q->state.wheelOffset;
      v->y = 0.22f;
      v->z = 0.18f;
      for (i = 0; i < 4; i++)
      {
        q->state.aWheels[i].wheelRadius = 0.01f;
      }

      goto common_9a;
    }
    else
      if (pThing->mode_code_u8_field_9 == 0xA)
    {
      u32 i;
      SithJeepUserBlock *q = ((SithJeepUserBlock *)pThing->pUserBlock);
      rdVector3 *v;
      p->type = 1;
      q->state.wheelOffset.x = 0.14f;
      v = &q->state.wheelOffset;
      v->y = 0.22f;
      v->z = 0.18f;
      for (i = 0; i < 4; i++)
      {
        q->state.aWheels[i].wheelRadius = 0.01f;
      }

      common_9a:
      {
        SithJeepUserBlock *r = ((SithJeepUserBlock *)pThing->pUserBlock);
        SithVehicleExhaustInfo *sub;
        r->fxstate.secUpdateInterval = 0.05f;
        r->fxstate.secUpdateTimer = 0.0f;
        r->exhaustInfo.bEnabled = 0;
        sub = &r->exhaustInfo;
        sub->moveLength = 0.008f;
        sub->offsetY = -0.16f;
        sub->offsetZ = -0.034f;
        sub->offsetX = 0.02f;
        sub->velocity = 0.05f;
        sub->velScale = 0.02f;
        sub->smokeLifeScale = 0.2f;
        sub->startMinSize = 0.01f;
        sub->startMaxSize = 0.1f;
        sub->startSizeScale = 0.01f;
        sub->endMinSize = 0.15f;
        sub->endMaxSize = 0;
 do {
     sub->endSizeScale = 0.01f;
 } while (0);
        sub->scatterX = 0.1f;
        sub->scatterZ = 0.1f;
        sub->dirZ = 0;
        sub->dirX = -0.0f;
      }

    }
    else
    {
      u32 i;
      SithJeepUserBlock *q = ((SithJeepUserBlock *)pThing->pUserBlock);
      rdVector3 *v;
      p->type = 0;
      q->state.wheelOffset.x = 0.14f;
      v = &q->state.wheelOffset;
      v->y = 0.22f;
      v->z = 0.18f;
      for (i = 0; i < 4; i++)
      {
        q->state.aWheels[i].wheelRadius = 0.01f;
      }

      q = ((SithJeepUserBlock *)pThing->pUserBlock);
      q->fxstate.secUpdateInterval = 0.05f;
      q->fxstate.secUpdateTimer = 0.0f;
    }
  }
  return 1;
}
/* --- member 5: sithPhysics_UpdateVehicleChassis --- */


void sithPhysics_UpdateVehicleChassis(SithThing *thingPtr, SithVehicleChassisInfo *chassisInfo) {
    SithVec3Padded orientForwardVec;
    f32 circumference;
    f32 wheelAngle;
    SithPhysicsInfo *physPtr;
    u32 wheelIdx;

    physPtr = (SithPhysicsInfo *)&thingPtr->flags3U.flags3;
    if (chassisInfo->numNodes == 0) {
        return;
    }
    circumference = (chassisInfo->wheelRadius * 3.14159f) * 2.0f;
    if (physPtr->velocity.x == 0.0f && physPtr->velocity.y == 0.0f && physPtr->velocity.z == 0.0f) {
        return;
    }
    wheelAngle = stdMath_NormalizeAngle((vec3_length(&physPtr->velocity) / circumference) * 360.0f * frame_dt);
    orientForwardVec.x = thingPtr->orient.rvec.y;
    orientForwardVec.y = thingPtr->orient.lvec.y;
    orientForwardVec.z = thingPtr->orient.uvec.y;
    if ((physPtr->velocity.x * orientForwardVec.x + physPtr->velocity.y * orientForwardVec.y + physPtr->velocity.z * orientForwardVec.z) < 0.0f) {
        wheelAngle = -wheelAngle;
    }
    aux88_attach_table_lazy_alloc(((u8 *)&thingPtr->aux88U.aux88));
    for (wheelIdx = 0; wheelIdx < chassisInfo->numNodes; wheelIdx++) {
        if (chassisInfo->aWheelNodeNums[wheelIdx] != -1) {
            F5_PTR(rdVector3, thingPtr->quetz_v1_or_vec3_array_ptr)[chassisInfo->aWheelNodeNums[wheelIdx]].x -= wheelAngle;
        }
    }
}
/* --- member 6: sithPhysics_UpdateExhaustFx --- */

void sithPhysics_UpdateExhaustFx(SithThing *obj, SithVehicleExhaustInfo *cfg) {
    SithVec3Padded v_base;
    SithVec3Padded v_dir;
    SithVec3Padded v_up;
    SithVec3Padded v_fwd;
    SithVec3Padded v_right;
    SithVec3Padded v_s0;
    SithVec3Padded v_s1;
    SithVec3Padded v_vel;
    SithVec3Padded v_pos;
    SithPhysicsInfo *sub;
    s32 count;
    s32 i;
    s32 kind;
    f32 dt_step;
    f32 vel_len;

    if (cfg->bEnabled != 0) {
        sub = ((SithPhysicsInfo *)&obj->flags3U.flags3);
        if (obj->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_BOARDING && obj->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_UNBOARDING_RIGHT && obj->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_UNBOARDING_LEFT) {
            v_up.x = obj->orient.rvec.z;
            v_up.y = obj->orient.lvec.z;
            v_up.z = obj->orient.uvec.z;
            v_fwd.x = obj->orient.rvec.y;
            v_fwd.y = obj->orient.lvec.y;
            v_fwd.z = obj->orient.uvec.y;
            v_right.x = obj->orient.rvec.x;
            v_right.y = obj->orient.lvec.x;
            v_right.z = obj->orient.uvec.x;

            v_base.x = obj->pos.x + v_fwd.x * cfg->offsetY;
            v_base.y = obj->pos.y + v_fwd.y * cfg->offsetY;
            v_base.z = obj->pos.z + v_fwd.z * cfg->offsetY;

            v_base.x += v_up.x * cfg->offsetZ;
            v_base.y += v_up.y * cfg->offsetZ;
            v_base.z += v_up.z * cfg->offsetZ;

            v_base.x += v_right.x * cfg->offsetX;
            v_base.y += v_right.y * cfg->offsetX;
            v_base.z += v_right.z * cfg->offsetX;

            v_base.x += sub->disp.x;
            v_base.y += sub->disp.y;
            v_base.z += sub->disp.z;

            math_scalar_util_2(&v_dir, &sub->disp);

            if (v_fwd.x * sub->velocity.x + v_fwd.y * sub->velocity.y + v_fwd.z * sub->velocity.z < 0.0f) {
                v_dir.x *= -0.5f;
                v_dir.y *= -0.5f;
                v_dir.z *= -0.5f;
            }

            {
                f32 off_len = vec3_length(&sub->disp);
                s32 tmp;
                vel_len = vec3_length(&sub->velocity);
                tmp = (s32)(off_len / cfg->moveLength);
                if (tmp > 0) {
                    count = tmp;
                    if (count >= 5) {
                        count = 4;
                    }
                } else {
                    count = 1;
                }
            }

            dt_step = frame_dt / (f32)count;
            kind = sithTemplate_MasterFileGetTemplateByIndex(0x17);
            for (i = 0; i < count; i++) {
                f32 t = dt_step * (f32)i;
                f32 max_life = cfg->velocity + sub->maxForward * cfg->velScale;
                f32 spd_r;
                f32 spd_u;
                SithThing *p;

                spd_r = ((((f32)rand_next() * 0.00003051f) - 0.5f) * cfg->scatterX + cfg->dirX) * vel_len;
                v_vel.x = v_right.x * spd_r;
                v_vel.y = v_right.y * spd_r;
                v_vel.z = v_right.z * spd_r;

                spd_u = ((f32)rand_next() * 0.00003051f * (cfg->scatterZ - cfg->dirZ) + cfg->dirZ) * vel_len;
                spd_r *= t;
                v_vel.x += v_up.x * spd_u;
                v_vel.y += v_up.y * spd_u;
                v_vel.z += v_up.z * spd_u;
                spd_u *= t;

                v_base.x += v_dir.x * (-cfg->moveLength);
                v_base.y += v_dir.y * (-cfg->moveLength);
                v_base.z += v_dir.z * (-cfg->moveLength);

                v_pos.x = v_base.x + v_right.x * spd_r;
                v_pos.y = v_base.y + v_right.y * spd_r;
                v_pos.z = v_base.z + v_right.z * spd_r;
                v_pos.x += v_up.x * spd_u;
                v_pos.y += v_up.y * spd_u;
                v_pos.z += v_up.z * spd_u;

                p = sithThing_CreateFromTemplate(((u32)kind), &v_pos, &obj->orient.rvec.x, obj->inSector.sectorIndex, 0);
                if (p != NULL) {
                    f32 life = (cfg->velocity + vel_len * cfg->velScale) - t;
                    f32 life_var = life * cfg->smokeLifeScale;
                    f32 s0_xy;
                    f32 s0_y;
                    f32 s0_z;
                    f32 r3, r4;

                    life += life_var * (((f32)rand_next() * 0.00003051f) - 0.5f);
                    p->msecLifeLeft = (s32)(life * 1000.0f);
                    s0_xy = cfg->startMinSize + ((cfg->startMaxSize - cfg->startMinSize) / max_life) * t;
                    s0_z = cfg->endMinSize + ((cfg->endMaxSize - cfg->endMinSize) / max_life) * t;

                    s0_y = s0_xy;
                    s0_xy += (((f32)rand_next() * 0.00003051f) - 0.5f) * cfg->startSizeScale;
                    s0_y += (((f32)rand_next() * 0.00003051f) - 0.5f) * cfg->startSizeScale;
                    r3 = cfg->startMaxSize + (((f32)rand_next() * 0.00003051f) - 0.5f) * cfg->startSizeScale;
                    r4 = cfg->startMaxSize + (((f32)rand_next() * 0.00003051f) - 0.5f) * cfg->startSizeScale;
                    s0_z += (((f32)rand_next() * 0.00003051f) - 0.5f) * cfg->endSizeScale;

                    v_s0.x = s0_xy;
                    v_s0.y = s0_y;
                    v_s0.z = s0_z;
                    v_s1.x = r3;
                    v_s1.y = r4;
                    v_s1.z = cfg->endMaxSize;

                    sithAnimate_StartSpriteSizeAnim(p, &v_s0, &v_s1, life);
                    p->physVelX = v_vel.x;
                    p->physVelY = v_vel.y;
                    p->physVelZ = v_vel.z;
                }
            }
        }
    }
}
/* --- member 7: sithPhysics_CreateMineCarUserBlock --- */


inline static void sithPhysics_InitMineCarUserBlockA(SithMineCarState *s, SithThing *ent)
{
  s->moveState = 0;
  s->bOnAdjoinTrack = 0;
  s->surfDrag = ent->physDragCoeffs[1] + 1.0f;
  s->pEngineAnim = 0;
  s->bEngineAnim = 0;
  s->bUpdateRightSparks = 0;
  s->bUpdateLeftSparks = 0;
  s->secTimeRightSparks = 0.0f;
  s->secTimeLeftSparks = 0.0f;
}

inline static void sithPhysics_InitMineCarUserBlockB(SithMineCarState *s, SithThing *ent)
{
  s->moveState = 0;
  s->bOnAdjoinTrack = 0;
  s->surfDrag = ent->physDragCoeffs[1] + 1.0f;
  s->pEngineAnim = 0;
  s->bEngineAnim = 0;
  s->bUpdateRightSparks = 0;
  s->bUpdateLeftSparks = 0;
  s->secTimeRightSparks = 0.0f;
  s->secTimeLeftSparks = 0.0f;
}

s32 sithPhysics_CreateMineCarUserBlock(SithThing *ent)
{
  int doOnceFlagWord;
  if ((F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock)) == NULL)
  {
    SithMineCarUserBlock *cfg = heap_alloc(0x9C, 0);
    ent->pUserBlock = (u32)cfg;
    mem_zero_dcache(cfg, 0x9C);
    if (ent->mode_code_u8_field_9 == 0x10)
    {
      SithVehicleExhaustInfo *exhaust;
      SithVehicleChassisInfo *s4c;
      SithMineCarFxState *s8c;
      cfg->type = 1;
      exhaust = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->exhaustInfo;
      exhaust->bEnabled = 1;
      exhaust->moveLength = 0.008f;
      exhaust->offsetY = -0.09f;
      exhaust->offsetZ = -0.034f;
      exhaust->offsetX = -0.02f;
      exhaust->velocity = 0.15f;
      exhaust->velScale = 0.2f;
      exhaust->smokeLifeScale = 0.2f;
      exhaust->startMinSize = 0.01f;
      exhaust->startMaxSize = 0.1f;
      exhaust->startSizeScale = 0.01f;
      exhaust->endMinSize = 0.2f;
      exhaust->endMaxSize = 0;
      exhaust->endSizeScale = 0.01f;
      exhaust->scatterX = 0.1f;
      exhaust->dirX = -0.1f;
      exhaust->scatterZ = 0.1f;
      exhaust->dirZ = 0;
      s4c = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->chassisInfo;
      s4c->numNodes = 2;
      s4c->aWheelNodeNums[0] = sithThing_GetThingJointIndex(ent, 0);
      s4c->aWheelNodeNums[1] = sithThing_GetThingJointIndex(ent, 4);
      s4c->wheelRadius = 0.015f;
      s8c = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->fxstate;
      s8c->engine.secUpdateInterval = 0.2f;
      s8c->engine.secUpdateTimer = 0;
      s8c->railClackDistance = 2.0f;
      s8c->railClackState = 2.0f;
      {
        SithMineCarState *mineCarCfg0 = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->state;
        sithPhysics_InitMineCarUserBlockA(mineCarCfg0, ent);
        mineCarCfg0->trackBlendSpan = 0.2f;
        mineCarCfg0->trackBlendMaxLen = 0.3f;
        mineCarCfg0->bUpdateSparks = 0;
      }
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->state.bEngineAnim = 1;
    }
    else
      if (ent->mode_code_u8_field_9 == 0xB)
    {
      SithVehicleExhaustInfo *exhaust;
      SithVehicleChassisInfo *s4c;
      const f32 *nzptr;
      f32 nzval;
      cfg->type = 3;
      exhaust = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->exhaustInfo;
      exhaust->bEnabled = 1;
      exhaust->moveLength = 0.008f;
      exhaust->offsetY = -0.3f;
      exhaust->offsetZ = -0.1f;
      exhaust->offsetX = 0.06f;
      exhaust->velocity = 0.1f;
      exhaust->velScale = 0.2f;
      exhaust->smokeLifeScale = 0.2f;
      exhaust->startMinSize = 0.01f;
      exhaust->startMaxSize = 0.1f;
      exhaust->startSizeScale = 0.01f;
      exhaust->endMinSize = 0.15f;
      nzptr = &sithPhysics_mineCarInitHeight;
      exhaust->endMaxSize = 0;
      exhaust->endSizeScale = 0.01f;
      exhaust->scatterX = 0.1f;
      nzval = *nzptr;
      exhaust->scatterZ = 0.1f;
      exhaust->dirZ = 0;
      exhaust->dirX = nzval;
      s4c = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->chassisInfo;
      s4c->numNodes = 2;
      s4c->aWheelNodeNums[0] = sithThing_GetThingJointIndex(ent, 0);
      s4c->aWheelNodeNums[1] = sithThing_GetThingJointIndex(ent, 4);
      s4c->wheelRadius = 0.0375f;
      {
        SithMineCarState *mineCarCfg0 = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->state;
        sithPhysics_InitMineCarUserBlockA(mineCarCfg0, ent);
        mineCarCfg0->trackBlendSpan = 0.6f;
        mineCarCfg0->trackBlendMaxLen = 0.8f;
        mineCarCfg0->bUpdateSparks = 0;
      }
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->fxstate.engine.secUpdateInterval = 0.05f;
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->fxstate.engine.secUpdateTimer = 0;
    }
    else
      if (ent->mode_code_u8_field_9 == 5)
    {
      SithVehicleExhaustInfo *exhaust;
      SithVehicleChassisInfo *s4c;
      const f32 *nzptr;
      f32 nzval;
      cfg->type = 6;
      exhaust = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->exhaustInfo;
      exhaust->bEnabled = 1;
      exhaust->moveLength = 0.008f;
      exhaust->offsetY = -0.3f;
      exhaust->offsetZ = -0.1f;
      exhaust->offsetX = 0.06f;
      exhaust->velocity = 0.1f;
      exhaust->velScale = 0.2f;
      exhaust->smokeLifeScale = 0.2f;
      exhaust->startMinSize = 0.01f;
      exhaust->startMaxSize = 0.1f;
      exhaust->startSizeScale = 0.01f;
      exhaust->endMinSize = 0.15f;
      if (1)
      {
        nzptr = &sithPhysics_mineCarInitHeight;
        exhaust->endMaxSize = 0;
        exhaust->endSizeScale = 0.01f;
        exhaust->scatterX = 0.1f;
        nzval = *nzptr;
        exhaust->scatterZ = 0.1f;
        exhaust->dirZ = 0;
        exhaust->dirX = nzval;
        s4c = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->chassisInfo;
        s4c->numNodes = 2;
        s4c->aWheelNodeNums[0] = sithThing_GetThingJointIndex(ent, 0);
        s4c->aWheelNodeNums[1] = sithThing_GetThingJointIndex(ent, 4);
        s4c->wheelRadius = 0.0375f;
        {
          SithMineCarState *mineCarCfg0 = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->state;
          sithPhysics_InitMineCarUserBlockA(mineCarCfg0, ent);
          mineCarCfg0->trackBlendSpan = 0.6f;
          mineCarCfg0->trackBlendMaxLen = 0.8f;
          mineCarCfg0->bUpdateSparks = 0;
        }
        (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->fxstate.engine.secUpdateInterval = 0.05f;
      }
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->fxstate.engine.secUpdateTimer = 0;
    }
    else
      if ((ent->mode_code_u8_field_9 == 7) || (ent->mode_code_u8_field_9 == 8))
    {
      SithVehicleExhaustInfo *exhaust;
      SithVehicleChassisInfo *s4c;
      cfg->type = 4;
      exhaust = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->exhaustInfo;
      exhaust->bEnabled = 0;
      exhaust->moveLength = 0.008f;
      exhaust->offsetY = -0.16f;
      exhaust->offsetZ = -0.034f;
      exhaust->offsetX = 0.02f;
      exhaust->velocity = 0.05f;
      exhaust->velScale = 0.02f;
      exhaust->smokeLifeScale = 0.2f;
      exhaust->startMinSize = 0.01f;
      exhaust->startMaxSize = 0.1f;
      exhaust->startSizeScale = 0.01f;
      exhaust->endMinSize = 0.15f;
      exhaust->endMaxSize = 0;
      doOnceFlagWord = 0;
      do
      {
        exhaust->endSizeScale = 0.01f;
      }
      while (doOnceFlagWord);
      exhaust->scatterX = 0.1f;
      exhaust->scatterZ = 0.1f;
      exhaust->dirZ = 0;
      exhaust->dirX = -0.0f;
      s4c = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->chassisInfo;
      s4c->numNodes = 4;
      s4c->aWheelNodeNums[0] = sithThing_GetThingJointIndex(ent, 2);
      s4c->aWheelNodeNums[1] = sithThing_GetThingJointIndex(ent, 3);
      s4c->aWheelNodeNums[2] = sithThing_GetThingJointIndex(ent, 1);
      s4c->aWheelNodeNums[3] = sithThing_GetThingJointIndex(ent, 4);
      s4c->wheelRadius = 0.0375f;
      {
        SithMineCarState *mineCarCfg0 = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->state;
        sithPhysics_InitMineCarUserBlockA(mineCarCfg0, ent);
        mineCarCfg0->trackBlendSpan = 0.2f;
        mineCarCfg0->trackBlendMaxLen = 0.3f;
        mineCarCfg0->bUpdateSparks = 0;
      }
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->fxstate.engine.secUpdateInterval = 0.05f;
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->fxstate.engine.secUpdateTimer = 0;
    }
    else
      if (ent->mode_code_u8_field_9 == 0xF)
    {
      SithVehicleExhaustInfo *exhaust;
      SithVehicleChassisInfo *s4c;
      SithMineCarFxState *s8c;
      cfg->type = 2;
      exhaust = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->exhaustInfo;
      exhaust->bEnabled = 1;
      exhaust->moveLength = 0.008f;
      exhaust->offsetY = -0.09f;
      exhaust->offsetZ = -0.034f;
      exhaust->offsetX = -0.02f;
      exhaust->velocity = 0.15f;
      exhaust->velScale = 0.2f;
      exhaust->smokeLifeScale = 0.2f;
      exhaust->startMinSize = 0.01f;
      exhaust->startMaxSize = 0.1f;
      exhaust->startSizeScale = 0.01f;
      exhaust->endMinSize = 0.2f;
      exhaust->endMaxSize = 0;
      exhaust->endSizeScale = 0.01f;
      exhaust->scatterX = 0.1f;
      exhaust->dirX = -0.1f;
      exhaust->scatterZ = 0.1f;
      exhaust->dirZ = 0;
      s4c = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->chassisInfo;
      s4c->numNodes = 2;
      s4c->aWheelNodeNums[0] = sithThing_GetThingJointIndex(ent, 0);
      s4c->aWheelNodeNums[1] = sithThing_GetThingJointIndex(ent, 4);
      s4c->wheelRadius = 0.015f;
      s8c = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->fxstate;
      s8c->engine.secUpdateInterval = 0.2f;
      s8c->engine.secUpdateTimer = 0;
      s8c->railClackDistance = 2.0f;
      s8c->railClackState = 2.0f;
      {
        SithMineCarState *mineCarCfg0 = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->state;
        sithPhysics_InitMineCarUserBlockB(mineCarCfg0, ent);
        mineCarCfg0->trackBlendSpan = 0.2f;
        mineCarCfg0->trackBlendMaxLen = 0.3f;
        mineCarCfg0->bUpdateSparks = 0;
      }
    }
    else
      if (ent->mode_code_u8_field_9 == 4)
    {
      cfg->type = 5;
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->exhaustInfo.bEnabled = 0;
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->chassisInfo.numNodes = 0;
      {
        SithMineCarState *mineCarCfg0 = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->state;
        sithPhysics_InitMineCarUserBlockB(mineCarCfg0, ent);
        mineCarCfg0->trackBlendSpan = 0.2f;
        mineCarCfg0->trackBlendMaxLen = 0.3f;
        mineCarCfg0->bUpdateSparks = 0;
      }
    }
    else
    {
      cfg->type = 0;
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->exhaustInfo.bEnabled = 0;
      (F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->chassisInfo.numNodes = 0;
      {
        SithMineCarState *mineCarCfg0 = &(F5_PTR_LOAD(&ent->pUserBlock, SithMineCarUserBlock))->state;
        sithPhysics_InitMineCarUserBlockB(mineCarCfg0, ent);
        mineCarCfg0->trackBlendSpan = 0.2f;
        mineCarCfg0->trackBlendMaxLen = 0.3f;
        mineCarCfg0->bUpdateSparks = 0;
      }
    }
  }
  return 1;
}
/* --- member 8: sithPhysics_UpdateJeepFx --- */


static inline f32 sithPhysics_ClampFloat(f32 v, f32 lo, f32 hi) {
    if (v < lo) {
        return lo;
    }
    if (hi < v) {
        return hi;
    }
    return v;
}

void sithPhysics_UpdateJeepFx(void *pJeepThing, void *pFxState) {
    SithVec3Padded utilDirVec;
    SithVec3Padded orientVec;
    f32 orientYFloat;
    f32 orientXFloat;
    f32 fxSpawnProbFloat;
    f32 soundVolFloat;
    f32 speedFloat;
    f32 fxTimerFloat;
    f32 velLengthFloat;
    f32 orientDotFloat;
    f32 orientZFloat;
    f32 clampedVol;
    f32 unusedVolA;
    f32 unusedVolB;
    f32 minPitch;
    f32 rollPitch;
    f32 speedRange;
    f32 maxPitch;
    f32 speedOffset;
    f32 rollVol;
    f32 minVol;
    f32 enginePitch;
    f32 maxVol;
    s32 fxActiveFlagWord;
    s32 engineMode;
    s32 wheelIdx;
    s32 hasCompressedWheel;
    s32 unusedCondBit;
    s32 bUpdate;
    u8 thingTypeByte;
    SithJeepState *pFxElem;
    s32 tmp_prod_3;

    if (!(((SithThing *)pJeepThing)->flagsU.flags_s & SITH_TF_DYING)) {
        pFxElem = &F5_PTR(SithJeepUserBlock, ((SithThing *)pJeepThing)->pUserBlock)->state;
        speedFloat = math_scalar_util_2(&utilDirVec, &((SithThing *)pJeepThing)->physVelX);
        velLengthFloat = vec3_length(&((SithThing *)pJeepThing)->physThrustX);
        fxTimerFloat = ((SithVehicleEngineFxState *)pFxState)->secUpdateTimer - frame_dt;
        bUpdate = 0;
        fxActiveFlagWord = pFxElem->bWheelsLoose != 0;
        ((SithVehicleEngineFxState *)pFxState)->secUpdateTimer = fxTimerFloat;
        if (fxTimerFloat < 0.0f) {
            bUpdate = 1;
            ((SithVehicleEngineFxState *)pFxState)->secUpdateTimer = ((SithVehicleEngineFxState *)pFxState)->secUpdateInterval;
        }
        thingTypeByte = ((SithThing *)pJeepThing)->moveStatusU.moveStatus;
        if ((thingTypeByte == 0x36) || (thingTypeByte == 0x55) || (thingTypeByte == 0x55)) {
            sithSoundClass_StopMode(pJeepThing, SITHSOUNDCLASS_LWALKMETAL);
        } else {
            sithSoundClass_PlayModeFirstEx(pJeepThing, SITHSOUNDCLASS_LWALKMETAL, g_sithPhysics_jeepEngineInitialVolume);
            if (bUpdate != 0) {
                if ((sithPhysics_jeepEngineHighGearSpeed <= speedFloat) && ((input_held_buttons(0) & A_BUTTON) != 0)) {
                    engineMode = 2;
                    minPitch = g_sithPhysics_jeepEngineBoostMinPitch;
                    maxPitch = g_sithPhysics_jeepEngineBoostMaxPitch;
                    speedOffset = speedFloat - sithPhysics_jeepEngineHighGearSpeed;
                    minVol = g_sithPhysics_jeepEngineBoostMinVolume;
                    maxVol = g_sithPhysics_jeepEngineBoostMaxVolume;
                    speedRange = 2.0f - sithPhysics_jeepEngineHighGearSpeed;
                } else {
                    engineMode = 1;
                    speedOffset = speedFloat;
                    speedRange = sithPhysics_jeepEngineHighGearSpeed;
                    minPitch = g_sithPhysics_jeepEngineIdleMinPitch;
                    maxPitch = g_sithPhysics_jeepEngineIdleMaxPitch;
                    minVol = g_sithPhysics_jeepEngineIdleMinVolume;
                    maxVol = g_sithPhysics_jeepEngineIdleMaxVolume;
                }
                if (g_sithPhysics_jeepEngineSndMode != engineMode) {
                    g_sithPhysics_jeepEngineSndMode = engineMode;
                }
                rollVol = speedOffset * ((maxVol - minVol) / speedRange);
                clampedVol = sithPhysics_ClampFloat(rollVol + minVol, minVol, maxVol);
                sithSoundClass_FadeModeVolume(pJeepThing, SITHSOUNDCLASS_LWALKMETAL, clampedVol, 0.02f);
                rollVol = speedOffset * ((maxPitch - minPitch) / speedRange);
                enginePitch = rollVol + minPitch;
                enginePitch = (enginePitch < minPitch) ? minPitch : ((maxPitch < enginePitch) ? maxPitch : enginePitch);
                if (pFxElem->bWheelsLoose != 0) {
                    enginePitch = enginePitch + (pFxElem->secWheelsLooseTime * g_sithPhysics_jeepLooseWheelsPitchScale);
                    if (enginePitch < sithPhysics_jeepWheelsLooseMinPitch) {
                        enginePitch = sithPhysics_jeepWheelsLooseMinPitch;
                    } else {
                        enginePitch = (sithPhysics_jeepWheelsLooseMaxPitch < enginePitch) ? sithPhysics_jeepWheelsLooseMaxPitch : enginePitch;
                    }
                }
                sithSoundClass_SetModePitch(pJeepThing, SITHSOUNDCLASS_LWALKMETAL, enginePitch);
            }
        }
        if ((fxActiveFlagWord == 0) && (g_sithPhysics_jeepRollSndMinSpeed < speedFloat)) {
            sithSoundClass_PlayModeFirstEx(pJeepThing, SITHSOUNDCLASS_RWALKMETAL, g_sithPhysics_jeepTireRollBaseVolume);
            if (bUpdate != 0) {
                orientXFloat = ((SithThing *)pJeepThing)->orient.rvec.y;
                orientYFloat = ((SithThing *)pJeepThing)->orient.lvec.y;
                orientZFloat = ((SithThing *)pJeepThing)->orient.uvec.y;
                rollPitch = 1.0f;
                orientVec.x = orientXFloat;
                orientVec.y = orientYFloat;
                orientVec.z = orientZFloat;
                orientDotFloat = (utilDirVec.x * orientXFloat) + (utilDirVec.y * orientYFloat) + (utilDirVec.z * orientZFloat);
                if (velLengthFloat == 0.0f) {
                    rollVol = 1.0f;
                    rollPitch = g_sithPhysics_jeepCoastTirePitch;
                } else if ((orientDotFloat <= g_sithPhysics_jeepSkidRollMaxDot) && (g_sithPhysics_jeepSkidRollMinDot <= orientDotFloat)) {
                    rollVol = (speedFloat * g_sithPhysics_jeepTireRollSpeedVolScale) + g_sithPhysics_jeepTireRollBaseVolume;
                    rollVol += (2.0f * (1.0f - orientDotFloat));
                } else {
                    rollVol = (speedFloat * g_sithPhysics_jeepTireRollSpeedVolScale) + g_sithPhysics_jeepTireRollBaseVolume;
                }
                sithSoundClass_FadeModeVolume(pJeepThing, SITHSOUNDCLASS_RWALKMETAL, rollVol, 0.02f);
                sithSoundClass_SetModePitch(pJeepThing, SITHSOUNDCLASS_RWALKMETAL, rollPitch);
            }
        } else if (sithSoundClass_IsModeFadingVol(pJeepThing, SITHSOUNDCLASS_RWALKMETAL) == 0) {
            sithSoundClass_FadeModeVolume(pJeepThing, SITHSOUNDCLASS_RWALKMETAL, 0.0f, 0.6f);
        }
        if (fxActiveFlagWord == 0) {
            hasCompressedWheel = 0;
            fxSpawnProbFloat = speedFloat * g_sithPhysics_jeepSkidSfxChanceScale;
            for (wheelIdx = 0; wheelIdx < 4; wheelIdx++) {
                if (pFxElem->aWheels[wheelIdx].penetration < g_sithPhysics_jeepWheelSkidCompThresh) {
                    hasCompressedWheel = 1;
                    break;
                }
            }
            if (hasCompressedWheel != 0) {
                if (sithPhysics_jeepGravelSndMinSpeed < speedFloat) {
                    if (((f32) rand_next() * 0.00003051f) < fxSpawnProbFloat) {
                        soundVolFloat = ((speedFloat - sithPhysics_jeepGravelSndMinSpeed) * g_sithPhysics_jeepSkidSfxSpeedVolScale) + g_sithPhysics_jeepSkidSfxBaseVolume;
                        sithSoundClass_PlayModeRandom(pJeepThing, SITHSOUNDCLASS_RWALKHARD);
                        sithSoundClass_FadeModeVolume(pJeepThing, SITHSOUNDCLASS_RWALKHARD, soundVolFloat, 0.02f);
                    }
                }
            }
        }
    }
}

/* --- member 9: sithPhysics_UpdateJeepPhysics --- */
/* native .rodata (0x410b9d30:264) */


void sithPhysics_UpdateJeepPhysics(SithThing *pThing)
{
  SithVec3Padded vecBuf0;
  SithVec3Padded vecBuf1;
  SithVec3Padded vecBuf2;
  SithVec3Padded vD0;
  SithVec3Padded vecBuf3;
  SithVec3Padded vecBuf4;
  SithVec3Padded m190;
  SithVec3Padded v1D0;
  SithVec3Padded vecBuf5;
  SithVec3Padded vecBuf6;
  SithPhysicsInfo *phys;
  SithJeepState *ctx;
  f32 grip;
  f32 align_scale;
  f32 drag_scale;
  f32 scale;
  grip = 1.0f;
  phys = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
  if ((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_BOARDING) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_UNBOARDING))
  {
    return;
  }
  if (!sithPhysics_CreateJeepUserBlock(pThing))
  {
    return;
  }
  {
    vecBuf1.x = (vecBuf1.y = (vecBuf1.z = 0.0f));
    ctx = &F5_PTR(SithJeepUserBlock, pThing->pUserBlock)->state;
    pThing->flags3U.flags3 &= ~SITH_PF_SURFACE_STEP_RESET;
    ctx->bSkidding = 0;
    align_scale = grip;
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_AIRBORNE)
      {
        if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH)
        {
          f32 dot;
          math_scalar_util_2(&vD0, ((rdVector3 *)&phys->velocity));
          vecBuf0.x = pThing->orient.rvec.z;
          vecBuf0.y = pThing->orient.lvec.z;
          vecBuf0.z = pThing->orient.uvec.z;
          dot = -(((vD0.x * vecBuf0.x) + (vD0.y * vecBuf0.y)) + (vD0.z * vecBuf0.z));
          vD0.x += vecBuf0.x * dot;
          vD0.y += vecBuf0.y * dot;
          vD0.z += vecBuf0.z * dot;
          vec3_normalize(&vD0);
          vecBuf0.x = pThing->orient.rvec.y;
          vecBuf0.y = pThing->orient.lvec.y;
          vecBuf0.z = pThing->orient.uvec.y;
          align_scale = ((vD0.x * vecBuf0.x) + (vD0.y * vecBuf0.y)) + (vD0.z * vecBuf0.z);
          if (align_scale < 0.0f)
          {
            align_scale = -align_scale;
          }
          align_scale = (align_scale < 0.5f) ? (0.5f) : ((align_scale > 1.0f) ? (1.0f) : (align_scale));
          if ((align_scale < g_sithPhysics_jeepSkidAlignMinDot) && (vec3_length(((rdVector3 *)&phys->velocity)) > g_sithPhysics_jeepSkidMinSpeed))
          {
            ctx->bSkidding = 1;
          }
        }
      }
    }
    if (((pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_FALL_DEATH)) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_IMPACT))
    {
      sithPhysics_UpdateJeepWheels(pThing, ctx);
      sithPhysics_GetJeepChassisNormal(pThing, ctx, &vecBuf2);
      if (ctx->bWheelsLoose != 0)
      {
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_AIRBORNE;
      }
      else
      {
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_STILL;
        if ((pThing->physVelZ < g_sithPhysics_jeepFatalFallVelZ) && (!(pThing->flags2U.flags2_s & SITH_AF_INVULNERABLE)))
        {
          pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_IMPACT;
          sithActor_KillActor(pThing, pThing, 1);
        }
      }
    }
    if (((vecBuf2.x == 0.0f) && (vecBuf2.y == 0.0f)) && (vecBuf2.z == 0.0f))
    {
      vecBuf2.x = def_plane_nrm_x.x;
      vecBuf2.y = def_plane_nrm_x.y;
      vecBuf2.z = def_plane_nrm_x.z;
    }
    if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_STILL)
    {
      sithPhysics_SetThingLook(pThing, &vecBuf2, phys->maxReverse * frame_dt);
    }
    else
      if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH)
    {
      f32 dt2 = 2.0f * frame_dt;
      f32 diff;
      vecBuf3.x = pThing->orient.rvec.z;
      vecBuf3.y = pThing->orient.lvec.z;
      vecBuf3.z = pThing->orient.uvec.z;
      phys->velocity.x += vecBuf3.x * dt2;
      phys->velocity.y += vecBuf3.y * dt2;
      phys->velocity.z += vecBuf3.z * dt2;
      vecBuf4.x = -def_plane_nrm_x.x;
      vecBuf4.y = -def_plane_nrm_x.y;
      vecBuf4.z = -def_plane_nrm_x.z;
      sithPhysics_SetThingLook(pThing, &vecBuf4, frame_dt * 0.3f);
      diff = 1.0f - (((vecBuf4.x * vecBuf3.x) + (vecBuf4.y * vecBuf3.y)) + (vecBuf4.z * vecBuf3.z));
      if (((diff < 0.0f) ? (-diff) : (diff)) < 0.005f)
      {
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_IMPACT;
        sithActor_KillActor(pThing, pThing, 1);
      }
    }
    if (((pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_FALL_DEATH)) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_IMPACT))
    {
      f32 dot;
      vecBuf0.x = pThing->orient.rvec.x;
      vecBuf0.y = pThing->orient.lvec.x;
      vecBuf0.z = pThing->orient.uvec.x;
      dot = ((vecBuf0.x * def_plane_nrm_x.x) + (vecBuf0.y * def_plane_nrm_x.y)) + (vecBuf0.z * def_plane_nrm_x.z);
      if (dot < 0.0f)
      {
        dot = -dot;
      }
      if (((dot > g_sithPhysics_jeepRolloverSideDotThresh) || (pThing->orient.uvec.z <= g_sithPhysics_jeepRolloverMinUpZ)) && (!(pThing->flags2U.flags2_s & SITH_AF_INVULNERABLE)))
      {
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH;
        pThing->movesizeU.movesize_s = (s16) ((u32) (g_sithPhysics_jeepRolloverMoveSize * 4096.0f));
        phys->thrust.x = (phys->thrust.y = (phys->thrust.z = (phys->rotThrust.x = (phys->rotThrust.y = (phys->rotThrust.z = 0.0f)))));
      }
    }
    if ((phys->flagsU.flags_u & 0x1000) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_AIRBORNE))
    {
      if (((phys->angularVelocity.x != 0.0f) || (phys->angularVelocity.y != 0.0f)) || (phys->angularVelocity.z != 0.0f))
      {
        sithPhysics_ApplyDrag(((rdVector3 *)&phys->angularVelocity), phys->speedScale, 0.0f, frame_dt);
      }
      phys->angularVelocity.y += phys->rotThrust.y * frame_dt;
      phys->angularVelocity.x = (phys->angularVelocity.x < (-phys->maxRotationVelocity)) ? (-phys->maxRotationVelocity) : ((phys->angularVelocity.x > phys->maxRotationVelocity) ? (phys->maxRotationVelocity) : (phys->angularVelocity.x));
      phys->angularVelocity.y = (phys->angularVelocity.y < (-phys->maxRotationVelocity)) ? (-phys->maxRotationVelocity) : ((phys->angularVelocity.y > phys->maxRotationVelocity) ? (phys->maxRotationVelocity) : (phys->angularVelocity.y));
      phys->angularVelocity.z = (phys->angularVelocity.z < (-phys->maxRotationVelocity)) ? (-phys->maxRotationVelocity) : ((phys->angularVelocity.z > phys->maxRotationVelocity) ? (phys->maxRotationVelocity) : (phys->angularVelocity.z));
      phys->angularVelocity.x = (((phys->angularVelocity.x < 0.0f) ? (-phys->angularVelocity.x) : (phys->angularVelocity.x)) > 0.00001f) ? (phys->angularVelocity.x) : (0.0f);
      phys->angularVelocity.y = (((phys->angularVelocity.y < 0.0f) ? (-phys->angularVelocity.y) : (phys->angularVelocity.y)) > 0.00001f) ? (phys->angularVelocity.y) : (0.0f);
      phys->angularVelocity.z = (((phys->angularVelocity.z < 0.0f) ? (-phys->angularVelocity.z) : (phys->angularVelocity.z)) > 0.00001f) ? (phys->angularVelocity.z) : (0.0f);
    }
    if (phys->angularVelocity.y != 0.0f)
    {
      vecBuf3.x = phys->angularVelocity.x * frame_dt;
      vecBuf3.y = phys->angularVelocity.y * frame_dt;
      vecBuf3.z = phys->angularVelocity.z * frame_dt;
      rs3d_forward_then_zero_trio(&m190, &vecBuf3);
      sithCollision_RotateThing(pThing, &m190);
      if ((ctx->bSkidding == 0) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_AIRBORNE))
      {
        if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH)
        {
          f32 curSpeed = vec3_length(((rdVector3 *)&phys->velocity));
          f32 turn_rate;
          if (curSpeed > sithPhysics_jeepTurnSpeedThresh)
          {
            f32 hi;
            f32 lo;
            f32 base;
            f32 span;
            f32 t;
            f32 diff;
            if (curSpeed > phys->maxForward)
            {
              hi = g_sithPhysics_jeepBoostMaxTurnRate;
              lo = sithPhysics_jeepMidTurnRate;
              base = phys->maxForward;
              span = 2.0f - base;
            }
            else
            {
              hi = sithPhysics_jeepMidTurnRate;
              lo = sithPhysics_jeepMaxTurnRate;
              base = 0.0f;
              span = phys->maxForward - sithPhysics_jeepTurnSpeedThresh;
            }
            diff = curSpeed - base;
            t = (diff < 0.0f) ? (0.0f) : ((diff > span) ? (span) : (diff));
            turn_rate = lo + (((hi - lo) / span) * t);
          }
          else
          {
            turn_rate = 2.0f * sithPhysics_jeepMaxTurnRate;
          }
          turn_rate *= frame_dt;
          vecBuf3.x = (vecBuf3.x < (-turn_rate)) ? (-turn_rate) : ((vecBuf3.x > turn_rate) ? (turn_rate) : (vecBuf3.x));
          vecBuf3.y = (vecBuf3.y < (-turn_rate)) ? (-turn_rate) : ((vecBuf3.y > turn_rate) ? (turn_rate) : (vecBuf3.y));
          vecBuf3.z = (vecBuf3.z < (-turn_rate)) ? (-turn_rate) : ((vecBuf3.z > turn_rate) ? (turn_rate) : (vecBuf3.z));
          rs3d_forward_then_zero_trio(&m190, &vecBuf3);
          math_scalar_util_5(&m190, ((rdVector3 *)&phys->velocity), ((rdVector3 *)&phys->velocity));
        }
      }
      matrix34_orthonormalize(&pThing->orient.rvec.x);
    }
    drag_scale = (grip < 0.25f) ? 0.25f : ((grip > 1.0f) ? 1.0f : grip);
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      if (phys->speedScale != 0.0f)
      {
        if (phys->flagsU.flags_u & 0x8000)
        {
          phys->flagsU.flags_u &= ~0x8000U;
        }
        else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_AIRBORNE)
        {
          sithPhysics_ApplyDrag(((rdVector3 *)&phys->velocity), drag_scale * 0.6f, 0.0f, frame_dt);
        }
        else if (((phys->thrust.x == 0.0f) && (phys->thrust.y == 0.0f)) && (phys->thrust.z == 0.0f))
        {
          sithPhysics_ApplyDrag(((rdVector3 *)&phys->velocity), phys->speedScale * drag_scale, phys->staticDrag * drag_scale, frame_dt);
        }
        else
        {
          sithPhysics_ApplyDrag(((rdVector3 *)&phys->velocity), phys->speedScale * drag_scale, 0.0f, frame_dt);
        }
      }
    }
    after_drag:
    if ((phys->flagsU.flags_u & 2) && (((phys->thrust.x != 0.0f) || (phys->thrust.y != 0.0f)) || (phys->thrust.z != 0.0f)))
    {
      if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_AIRBORNE)
      {
        if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH)
        {
          if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_FALL_DEATH)
          {
            if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_IMPACT)
            {
              v1D0.x = ctx->torque.x * phys->thrust.y;
              v1D0.y = ctx->torque.y * phys->thrust.y;
              scale = frame_dt * drag_scale;
              v1D0.z = ctx->torque.z * phys->thrust.y;
              vecBuf6.y = 0.0f;
              vecBuf6.x = phys->thrust.x;
              vecBuf6.z = phys->thrust.z;
              scale *= align_scale;
              if ((vecBuf6.x != vecBuf6.y) || (vecBuf6.z != vecBuf6.y))
              {
                math_scalar_util_5(&pThing->orient.rvec.x, &vecBuf6, &vecBuf6);
              }
              vecBuf5.x = v1D0.x + vecBuf6.x;
              vecBuf5.y = v1D0.y + vecBuf6.y;
              vecBuf5.z = v1D0.z + vecBuf6.z;
              vecBuf1.x = vecBuf5.x * scale;
              vecBuf1.y = vecBuf5.y * scale;
              vecBuf1.z = vecBuf5.z * scale;
              vecBuf1.x = (((vecBuf1.x < 0.0f) ? (-vecBuf1.x) : (vecBuf1.x)) > 0.00001f) ? (vecBuf1.x) : (0.0f);
              vecBuf1.y = (((vecBuf1.y < 0.0f) ? (-vecBuf1.y) : (vecBuf1.y)) > 0.00001f) ? (vecBuf1.y) : (0.0f);
              vecBuf1.z = (((vecBuf1.z < 0.0f) ? (-vecBuf1.z) : (vecBuf1.z)) > 0.00001f) ? (vecBuf1.z) : (0.0f);
            }
          }
        }
      }
    }

    if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_STILL)
    {
      grip = vecBuf2.z;
      if (grip < 0.927f)
      {
        f32 fwd_slope;
        f32 prod;
        f32 slope_acc;
        f32 slide_rate;
        f32 step;
        vecBuf5.x = (vecBuf2.y * def_plane_nrm_x.z) - (grip * def_plane_nrm_x.y);
        vecBuf5.y = (grip * def_plane_nrm_x.x) - (vecBuf2.x * def_plane_nrm_x.z);
        vecBuf5.z = (vecBuf2.x * def_plane_nrm_x.y) - (vecBuf2.y * def_plane_nrm_x.x);
        v1D0.x = (vecBuf2.y * vecBuf5.z) - (grip * vecBuf5.y);
        v1D0.y = (grip * vecBuf5.x) - (vecBuf2.x * vecBuf5.z);
        v1D0.z = (vecBuf2.x * vecBuf5.y) - (vecBuf2.y * vecBuf5.x);
        vec3_normalize(&v1D0);
        slope_acc = 0.0f;
        if (grip < 0.6946f)
        {
          f32 damp = ((0.6946f - grip) * (-3.5971224f)) + 0.7f;
          damp = (damp < 0.6f) ? 0.6f : ((damp > 1.0f) ? 1.0f : damp);
          vecBuf1.x *= damp;
          vecBuf1.y *= damp;
          vecBuf1.z *= damp;
          slide_rate = ((0.6946f - grip) * 2.0554986f) + 0.6f;
          slide_rate = (slide_rate < 0.6f) ? 0.6f : ((slide_rate > 1.0f) ? 1.0f : slide_rate);
          step = slide_rate * frame_dt;
          vecBuf1.x += v1D0.x * step;
          vecBuf1.y += v1D0.y * step;
          vecBuf1.z += v1D0.z * step;
        }
        vecBuf0.x = pThing->orient.rvec.y;
        vecBuf0.y = pThing->orient.lvec.y;
        vecBuf0.z = pThing->orient.uvec.y;
        scale = ((((((vecBuf0.x * phys->velocity.x) + (vecBuf0.y * phys->velocity.y)) + (vecBuf0.z * phys->velocity.z)) < 0.0f) ? (-(((vecBuf0.x * phys->velocity.x) + (vecBuf0.y * phys->velocity.y)) + (vecBuf0.z * phys->velocity.z))) : (((vecBuf0.x * phys->velocity.x) + (vecBuf0.y * phys->velocity.y)) + (vecBuf0.z * phys->velocity.z))) > 0.00001f) ? (((vecBuf0.x * phys->velocity.x) + (vecBuf0.y * phys->velocity.y)) + (vecBuf0.z * phys->velocity.z)) : (0.0f);
        fwd_slope = ((((((v1D0.x * vecBuf0.x) + (v1D0.y * vecBuf0.y)) + (v1D0.z * vecBuf0.z)) < 0.0f) ? (-(((v1D0.x * vecBuf0.x) + (v1D0.y * vecBuf0.y)) + (v1D0.z * vecBuf0.z))) : (((v1D0.x * vecBuf0.x) + (v1D0.y * vecBuf0.y)) + (v1D0.z * vecBuf0.z))) > 0.00001f) ? (((v1D0.x * vecBuf0.x) + (v1D0.y * vecBuf0.y)) + (v1D0.z * vecBuf0.z)) : (0.0f);
        prod = ((((scale * fwd_slope) < 0.0f) ? (-(scale * fwd_slope)) : (scale * fwd_slope)) > 0.00001f) ? (scale * fwd_slope) : (0.0f);
        if ((phys->thrust.y == 0.0f) || (prod == 0.0f))
        {
          slope_acc = 0.0f;
        }
        else
          if (prod > 0.0f)
        {
          slope_acc = g_sithPhysics_jeepSlopeClimbScale;
        }
        else
          if (prod < 0.0f)
        {
          f32 decel = (-prod) / frame_dt;
          slope_acc = (decel > sithPhysics_jeepMaxSlopeBrakeAccel) ? (sithPhysics_jeepMaxSlopeBrakeAccel) : (decel);
        }
        if (slope_acc != 0.0f)
        {
          slide_rate = ((g_sithPhysics_jeepSlopeGripBias - grip) * slope_acc) * frame_dt;
          step = slide_rate * fwd_slope;
          vecBuf1.x += vecBuf0.x * step;
          vecBuf1.y += vecBuf0.y * step;
          vecBuf1.z += vecBuf0.z * step;
        }
      }
    }
    phys->velocity.x += vecBuf1.x;
    phys->velocity.y += vecBuf1.y;
    phys->velocity.z += vecBuf1.z;
    phys->velocity.x = (((phys->velocity.x < 0.0f) ? (-phys->velocity.x) : (phys->velocity.x)) > 0.00001f) ? (phys->velocity.x) : (0.0f);
    phys->velocity.y = (((phys->velocity.y < 0.0f) ? (-phys->velocity.y) : (phys->velocity.y)) > 0.00001f) ? (phys->velocity.y) : (0.0f);
    phys->velocity.z = (((phys->velocity.z < 0.0f) ? (-phys->velocity.z) : (phys->velocity.z)) > 0.00001f) ? (phys->velocity.z) : (0.0f);
    if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_AIRBORNE)
    {
      f32 dz;
      if ((phys->velocity.z >= 0.0f) && (vec3_length(((rdVector3 *)&phys->velocity)) > (phys->maxForward * 0.95f)))
      {
        dz = sithPhysics_jeepAirGravityFast * frame_dt;
      }
      else
      {
        dz = g_sithPhysics_jeepAirGravityScale * frame_dt;
      }
      phys->velocity.z -= dz;
    }
    else
      if (((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_FALL_DEATH)) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_IMPACT))
    {
      phys->velocity.z -= frame_dt;
    }
    else
      if ((ctx->numTorqueWheels >= 3) && (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f)))
    {
      f32 vn = ((phys->velocity.x * vecBuf2.x) + (phys->velocity.y * vecBuf2.y)) + (phys->velocity.z * vecBuf2.z);
      vn = (((vn < 0.0f) ? (-vn) : (vn)) > 0.00001f) ? (vn) : (0.0f);
      if (vn < 0.0f)
      {
        f32 push = -vn;
        phys->velocity.x += vecBuf2.x * push;
        phys->velocity.y += vecBuf2.y * push;
        phys->velocity.z += vecBuf2.z * push;
      }
    }
    phys->velocity.x = (((phys->velocity.x < 0.0f) ? (-phys->velocity.x) : (phys->velocity.x)) > 0.00001f) ? (phys->velocity.x) : (0.0f);
    phys->velocity.y = (((phys->velocity.y < 0.0f) ? (-phys->velocity.y) : (phys->velocity.y)) > 0.00001f) ? (phys->velocity.y) : (0.0f);
    phys->velocity.z = (((phys->velocity.z < 0.0f) ? (-phys->velocity.z) : (phys->velocity.z)) > 0.00001f) ? (phys->velocity.z) : (0.0f);
    if ((vec3_length(((rdVector3 *)&phys->velocity)) < 0.005f) && (!(((phys->thrust.x != 0.0f) || (phys->thrust.y != 0.0f)) || (phys->thrust.z != 0.0f))))
    {
      phys->velocity.z = 0.0f;
      phys->velocity.y = 0.0f;
      phys->velocity.x = 0.0f;
    }
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      phys->disp.x = phys->velocity.x * frame_dt;
      phys->disp.y = phys->velocity.y * frame_dt;
      phys->disp.z = phys->velocity.z * frame_dt;
    }
    if (((pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_FALL_DEATH)) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_IMPACT))
    {
      vecBuf5.x = ctx->centerOfMass.x - pThing->pos.x;
      vecBuf5.y = ctx->centerOfMass.y - pThing->pos.y;
      vecBuf5.z = ctx->centerOfMass.z - pThing->pos.z;
      vecBuf5.x = (((vecBuf5.x < 0.0f) ? (-vecBuf5.x) : (vecBuf5.x)) > 0.00001f) ? (vecBuf5.x) : (0.0f);
      vecBuf5.y = (((vecBuf5.y < 0.0f) ? (-vecBuf5.y) : (vecBuf5.y)) > 0.00001f) ? (vecBuf5.y) : (0.0f);
      vecBuf5.z = (((vecBuf5.z < 0.0f) ? (-vecBuf5.z) : (vecBuf5.z)) > 0.00001f) ? (vecBuf5.z) : (0.0f);
      if (vec3_length(&vecBuf5) > 0.001f)
      {
        phys->disp.x += vecBuf5.x;
        phys->disp.y += vecBuf5.y;
        phys->disp.z += vecBuf5.z;
        if ((((ctx->numTorqueWheels >= 2) && (vecBuf5.z < 0.0f)) && (phys->velocity.z > 0.0f)) && (vec3_length(((rdVector3 *)&phys->velocity)) < (phys->maxForward * 0.95f)))
        {
          phys->velocity.z += (vecBuf5.z * 0.75f) / frame_dt;
        }
      }
    }
    sithPhysics_UpdateJeepFx(pThing, &F5_PTR(SithJeepUserBlock, pThing->pUserBlock)->fxstate);
    sithPhysics_UpdateExhaustFx(pThing, &F5_PTR(SithJeepUserBlock, pThing->pUserBlock)->exhaustInfo);
  }
}
/* --- member 10: sithPhysics_UpdateMineCarPhysics --- */


void sithPhysics_UpdateMineCarPhysics(SithThing *ent)
{
  Mtx4f surfProbePosVec;
  Mtx4f entMtxColVec;
  Mtx4f rotOutVec;
  s32 distance;
  f32 dragFactor;
  f32 dt;
  SithPhysicsInfo *phys;
  SithMineCarState *sub64;
  dt = frame_dt;
  phys = ((SithPhysicsInfo *)&ent->flags3U.flags3);
  if (dt > 0.1f)
  {
    dt = 0.1f;
  }
  if (sithPhysics_CreateMineCarUserBlock(ent) != 0)
  {
    f32 curSpeed;
    f32 dt_s;
    f32 delta;
    f32 ry0;
    SithMineCarUserBlock *cfg;
    ent->flags3U.flags3_s &= ~SITH_PF_SURFACE_STEP_RESET;
    sub64 = &((SithMineCarUserBlock *)ent->pUserBlock)->state;
    sithPhysics_GetAttachedSurfaceInfo(ent, &surfProbePosVec, &distance, &dragFactor);
    dragFactor = (dragFactor < 0.25f) ? (0.25f) : ((dragFactor > 1.0f) ? (1.0f) : (dragFactor));
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      if (phys->speedScale != 0.0f)
      {
        if (phys->flagsU.flags & 0x8000)
        {
          phys->flagsU.flags &= ~0x8000;
        }
        else
          if (((((phys->thrust.x == 0.0f) && (phys->thrust.y == 0.0f)) && (phys->thrust.z == 0.0f)) && (!((*F5_PTR(u16, ent->inSector.pInSector)) & 8))) && (dragFactor > 0.8f))
        {
          if (ent->flagsU.flags_s & SITH_TF_DYING)
          {
            sithPhysics_ApplyDrag(&phys->velocity, dragFactor * 3.0f, dragFactor * 0.3f, dt);
          }
          else
          {
            sithPhysics_ApplyDrag(&phys->velocity, phys->speedScale * dragFactor, phys->staticDrag * dragFactor, dt);
          }
        }
        else
        {
          f32 slope = ent->orient.uvec.y;
          f32 ry;
          f32 boost;
          f32 target;
          f32 cur;
          f32 diff;
          f32 rate;
          f32 step;
          if (phys->thrust.y < 0.0f)
          {
            slope = -slope;
          }
          boost = (slope * g_sithPhysics_mineCarSlopeDragScale) + 1.0f;
          if (boost < 0.0f)
          {
            boost = 0.0f;
          }
          target = phys->speedScale + boost;
          diff = target - sub64->surfDrag;
          if (((slope < 0.0f) ? (-slope) : (slope)) < g_sithPhysics_mineCarFlatSlopeThresh)
          {
            if (diff >= 0.0f)
            {
              rate = g_sithPhysics_mineCarFlatDragAccelRate;
            }
            else
            {
              rate = g_sithPhysics_mineCarFlatDragDecelRate;
            }
          }
          else
            if (diff >= 0.0f)
          {
            rate = g_sithPhysics_mineCarSlopeDragAccelRate;
          }
          else
          {
            rate = g_sithPhysics_mineCarSlopeDragDecelRate;
          }
          do
          {
            step = rate * dt;
          }
          while (0);
          if (step < ((diff < 0.0f) ? (-diff) : (diff)))
          {
            if (diff < 0.0f)
            {
              f32 neg_s = -step;
              target = sub64->surfDrag + neg_s;
            }
            else
            {
              target = sub64->surfDrag + step;
            }
          }
          sub64->surfDrag = target;
          sithPhysics_ApplyDrag(&phys->velocity, target * dragFactor, 0.0f, dt);
        }
      }
    }
    curSpeed = vec3_length(&phys->velocity);
    dt_s = dt * dragFactor;
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      f32 ay;
      entMtxColVec.m[0] = ent->orient.rvec.y;
      entMtxColVec.m[1] = ent->orient.lvec.y;
      entMtxColVec.m[2] = ent->orient.uvec.y;
      if ((((phys->velocity.x * ent->orient.rvec.y) + (phys->velocity.y * ent->orient.lvec.y)) + (phys->velocity.z * ent->orient.uvec.y)) > 0.0f)
      {
        ay = phys->thrust.y;
        if (ay >= 0.0f)
        {
          delta = ((ay < 0.0f) ? (-ay) : (ay)) * dt_s;
        }
        else
        {
          delta = ((ay < 0.0f) ? (ay) : (-ay)) * dt_s;
          if (curSpeed < ((delta < 0.0f) ? (-delta) : (delta)))
          {
            delta = phys->velocity.x = phys->velocity.y = phys->velocity.z = 0.0f;
          }
        }
      }
      else
      {
        ay = phys->thrust.y;
        if (ay < 0.0f)
        {
          delta = ((ay < 0.0f) ? (-ay) : (ay)) * dt_s;
        }
        else
        {
          delta = (-ay) * dt_s;
          if (curSpeed < ((delta < 0.0f) ? (-delta) : (delta)))
          {
            delta = phys->velocity.x = phys->velocity.y = phys->velocity.z = 0.0f;
          }
        }
      }
    }
    else
    {
      f32 ay = phys->thrust.y;
      delta = ((ay < 0.0f) ? (-ay) : (ay)) * dt_s;
    }
    delta = (((delta < 0.0f) ? (-delta) : (delta)) > 0.00001f) ? (delta) : (0.0f);
    curSpeed += delta;
    curSpeed = (((curSpeed < 0.0f) ? (-curSpeed) : (curSpeed)) > 0.00001f) ? (curSpeed) : (0.0f);
    if (curSpeed > 1.25f)
    {
      curSpeed = 1.25f;
    }
    sithPhysics_ProcessMineCarTrackMove(ent, curSpeed, &phys->disp);
    if (phys->angularVelocity.y != 0.0f || phys->angularVelocity.x != 0.0f)
    {
      entMtxColVec.m[0] = phys->angularVelocity.x * dt;
      entMtxColVec.m[1] = phys->angularVelocity.y * dt;
      entMtxColVec.m[2] = phys->angularVelocity.z * dt;
      rs3d_forward_then_zero_trio(&rotOutVec, (rdVector3 *) (&entMtxColVec));
      sithCollision_RotateThing(ent, &rotOutVec);
      matrix34_orthonormalize(((f32 *)&ent->orient));
    }
    if (sub64->bUpdateSparks == 0)
    {
      sithPhysics_UpdateVehicleChassis(ent, &((SithMineCarUserBlock *)ent->pUserBlock)->chassisInfo);
    }
    cfg = ((SithMineCarUserBlock *)ent->pUserBlock);
    switch (cfg->type)
    {
      case SITHMINECAR_PLAYER:

      case SITHMINECAR_DEFAULT:
        sithPhysics_UpdateMineCarFx(ent, &cfg->fxstate);
        break;

      case SITHMINECAR_JEEP_AI:
        sithPhysics_UpdateTrackTruckFx(ent, (f32 *)&cfg->fxstate);
        break;

      case SITHMINECAR_KILLTRUCK_AI:

      case SITHMINECAR_TRUCK_AI:
        sithPhysics_UpdateTrackJeepFx(ent, (f32 *)&cfg->fxstate);
        break;

    }

    sithPhysics_UpdateExhaustFx(ent, &((SithMineCarUserBlock *)ent->pUserBlock)->exhaustInfo);
  }
}
/* --- member 11: sithPhysics_ProcessMineCarTrackMove --- */

#define CLAMP_EPS(v) ((v) = (((v) < 0.0f ? (-(v) > 0.00001f) : ((v) > 0.00001f)) ? (v) : 0.0f))

void sithPhysics_ProcessMineCarTrackMove(SithThing *pThing, f32 secDeltaTime, rdVector3 *pOutMoveDelta) {
    SithTrackSegmentSolver res1;
    SithVec3Padded v1;
    SithVec3Padded v2;
    SithVec3Padded v3;
    SithVec3Padded v4;
    SithVec3Padded v5;
    SithVec3Padded v6;
    SithTrackSegmentSolver res2;
    SithVec3Padded v7;
    SithVec3Padded v8;
    SithVec3Padded v9;
    SithVec3Padded v10;
    SithVec3Padded v11;
    SithVec3Padded v12;
    SithVec3Padded v13;
    SithVec3Padded v14;
    f32 dt;
    F5_PTR_CELL(void) node1;
    F5_PTR_CELL(void) node2;
    SithPhysicsInfo *sub;
    SithMineCarState *aux;
    s32 rev;
    s32 done;
    s32 blend;
    f32 height_off;
    f32 dotA;
    f32 dotB;
    f32 seg_len;
    f32 t;
    f32 yaw;
    f32 len1;
    f32 len2;
    f32 pitch;

    rev = 0;
    sub = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
    aux = &((SithMineCarUserBlock *)pThing->pUserBlock)->state;
    if (pThing->surfIdxU.surfIdx_s != -1) {
        v3.x = pThing->pos.x;
        v3.y = pThing->pos.y;
        v3.z = pThing->pos.z;
        height_off = sithPhysics_GetThingHeight(pThing);
        v4.x = v3.x;
        v4.y = v3.y;
        dt = frame_dt;
        v1.x = pThing->orient.rvec.y;
        v1.y = pThing->orient.lvec.y;
        v1.z = pThing->orient.uvec.y;
        v2.x = pThing->orient.rvec.x;
        v2.y = pThing->orient.lvec.x;
        v2.z = pThing->orient.uvec.x;
        v3.z -= height_off;
        v4.z = v3.z;
        F5_PTR_SET(node1, void, (u8 *)&F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s]);
        if (sub->thrust.y < 0.0f) {
            rev = 1;
            v1.x = -v1.x;
            v1.y = -v1.y;
            v1.z = -v1.z;
            v2.x = -v2.x;
            v2.y = -v2.y;
            v2.z = -v2.z;
        }
        done = 0;
#ifdef PC_PORT
        /* N64 fixed-30Hz MIPS FP rounding always terminates mine-cart track stepping;
         * on PC at 60/120 Hz or x86-64 FP rounding edge cases, bound iterations to 64. */
        {
            s32 seg_guard = 0;
            while (!done && seg_guard++ < 64) {
#else
        while (!done) {
#endif
            if (!sithPhysics_SolveTrackSegmentStep(pThing, F5_PTR_GET(node1, void), &v1, &v2, &v4, &res1)) {
                goto fail;
            }
            sithPhysics_AdvanceAlongTrackSegment(pThing, &res1, &dt, &v4, &v5, secDeltaTime);
            if (dt == 0.0f) {
                done = 1;
            } else {
                sub->rotThrust.x = -res1.dir.x;
                sub->rotThrust.y = -res1.dir.y;
                sub->rotThrust.z = -res1.dir.z;
                {
                    f32 c = -1.0f;
                    if (rev) {
                        sub->grav = c;
                    }
                    else {
                        sub->grav = 1.0f;
                    }
                }
                v4.x = v5.x;
                v4.y = v5.y;
                v4.z = v5.z;
                v6.x = res1.dir.x * 0.01f;
                v6.y = res1.dir.y * 0.01f;
                v6.z = res1.dir.z * 0.01f;
                v5.x += v6.x;
                v5.y += v6.y;
                v5.z += v6.z;
                if (!sithPhysics_CheckForPointOnTrack(pThing, &v5, &node1, 1U, F5_PTR_GET(node1, void))) {
                    goto fail;
                }
                v1.x = res1.dir.x;
                v1.y = res1.dir.y;
                v1.z = res1.dir.z;
                v2.x = res1.side.x;
                v2.y = res1.side.y;
                v2.z = res1.side.z;
            }
#ifdef PC_PORT
        /* Close the PC_PORT seg_guard scope opened above (N64 fixed-30Hz MIPS uses an unbounded while). */
        }
#endif
        }

        v1.x = v5.x - v4.x;
        v1.y = v5.y - v4.y;
        v1.z = v5.z - v4.z;
        CLAMP_EPS(v1.x);
        CLAMP_EPS(v1.y);
        CLAMP_EPS(v1.z);
        vec3_normalize(&v1);

        pOutMoveDelta->x = v5.x - v3.x;
        pOutMoveDelta->y = v5.y - v3.y;
        pOutMoveDelta->z = v5.z - v3.z;
        CLAMP_EPS(pOutMoveDelta->x);
        CLAMP_EPS(pOutMoveDelta->y);
        CLAMP_EPS(pOutMoveDelta->z);

        blend = 1;
        sub->velocity.x = v1.x * secDeltaTime;
        sub->velocity.y = v1.y * secDeltaTime;
        sub->velocity.z = v1.z * secDeltaTime;
        dotA = -((res1.dir.x * (v5.x - res1.mid0.x)) + (res1.dir.y * (v5.y - res1.mid0.y)) + (res1.dir.z * (v5.z - res1.mid0.z)));
        if (dotA < 0.0f) {
            dotA = 0.0f;
        }
        dotB = (res1.dir.x * (v5.x - res1.mid1.x)) + (res1.dir.y * (v5.y - res1.mid1.y)) + (res1.dir.z * (v5.z - res1.mid1.z));
        if (dotB < 0.0f) {
            dotB = 0.0f;
        }
        seg_len = (res1.dir.x * (res1.mid0.x - res1.mid1.x)) + (res1.dir.y * (res1.mid0.y - res1.mid1.y)) + (res1.dir.z * (res1.mid0.z - res1.mid1.z));

        if (dotB < dotA) {
            if ((!rev || (sub->grav < 0.0f)) && (rev || (sub->grav > 0.0f))) {
                res2.dir.x = sub->rotThrust.x;
                res2.dir.y = sub->rotThrust.y;
                res2.dir.z = sub->rotThrust.z;
            } else {
                v10.x = -res1.dir.x;
                v10.y = -res1.dir.y;
                v10.z = -res1.dir.z;
                v11.x = -res1.side.x;
                v11.y = -res1.side.y;
                v11.z = -res1.side.z;
                v6.x = res1.mid1.x + (v10.x * 0.025f);
                v6.y = res1.mid1.y + (v10.y * 0.025f);
                v6.z = res1.mid1.z + (v10.z * 0.025f);
                if (!sithPhysics_CheckForPointOnTrack(pThing, &v6, &node2, 0U, F5_PTR_GET(node1, void))) {
                    goto fail;
                }
                if (!sithPhysics_SolveTrackSegmentStep(pThing, F5_PTR_GET(node2, void), &v10, &v11, &v6, &res2)) {
                    goto fail;
                }
            }
            if (aux->trackBlendMaxLen < seg_len) {
                if (dotB <= (aux->trackBlendSpan * 0.5f)) {
                    seg_len = aux->trackBlendSpan;
                } else {
                    blend = 0;
                }
            }
            if (blend) {
                t = 0.5f;
                t += dotB / seg_len;
                t = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);
                v8.x = res1.dir.x * t;
                v8.y = res1.dir.y * t;
                v8.z = res1.dir.z * t;
                v7.x = res2.dir.x * -(1.0f - t);
                v7.y = res2.dir.y * -(1.0f - t);
                v7.z = res2.dir.z * -(1.0f - t);
                v9.x = v8.x + v7.x;
                v9.y = v8.y + v7.y;
                v9.z = v8.z + v7.z;
                vec3_normalize(&v9);
            } else {
                v9.x = res1.dir.x;
                v9.y = res1.dir.y;
                v9.z = res1.dir.z;
            }
        } else {
            v6.x = res1.mid0.x + (res1.dir.x * 0.025f);
            v6.y = res1.mid0.y + (res1.dir.y * 0.025f);
            v6.z = res1.mid0.z + (res1.dir.z * 0.025f);
            if (!sithPhysics_CheckForPointOnTrack(pThing, &v6, &node2, 0U, F5_PTR_GET(node1, void))) {
                goto fail;
            }
            if (!sithPhysics_SolveTrackSegmentStep(pThing, F5_PTR_GET(node2, void), &res1.dir, &res1.side, &v6, &res2)) {
                goto fail;
            }
            if (aux->trackBlendMaxLen < seg_len) {
                if (dotA <= (aux->trackBlendSpan * 0.5f)) {
                    seg_len = aux->trackBlendSpan;
                } else {
                    blend = 0;
                }
            }
            if (blend) {
                t = 0.5f;
                t += dotA / seg_len;
                t = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);
                v8.x = res1.dir.x * t;
                v8.y = res1.dir.y * t;
                v8.z = res1.dir.z * t;
                v7.x = res2.dir.x * (1.0f - t);
                v7.y = res2.dir.y * (1.0f - t);
                v7.z = res2.dir.z * (1.0f - t);
                v9.x = v8.x + v7.x;
                v9.y = v8.y + v7.y;
                v9.z = v8.z + v7.z;
                vec3_normalize(&v9);
            } else {
                v9.x = res1.dir.x;
                v9.y = res1.dir.y;
                v9.z = res1.dir.z;
            }
        }

        if (rev) {
            v9.x = -v9.x;
            v9.y = -v9.y;
            v9.z = -v9.z;
        }
        v11.x = pThing->orient.rvec.y;
        v11.y = pThing->orient.lvec.y;
        v11.z = 0.0f;
        v10.x = v9.x;
        v10.y = v9.y;
        v10.z = 0.0f;
        vec3_normalize(&v10);
        vec3_normalize(&v11);
        yaw = dot_class_signed_result(&v11, &v10, &def_plane_nrm_x);
        len1 = vec3_length(&v11);
        len2 = vec3_length(&v10);
        v12.x = len1;
        v12.y = 0.0f;
        v12.z = pThing->orient.uvec.y;
        vec3_normalize(&v12);
        v13.x = len2;
        v13.y = 0.0f;
        v13.z = v9.z;
        vec3_normalize(&v13);
        v14.x = 0.0f;
        v14.y = 1.0f;
        v14.z = 0.0f;
        pitch = dot_class_signed_result(&v13, &v12, &v14);
        if (frame_dt > 0.0f) {
            sub->angularVelocity.y = yaw / frame_dt;
            sub->angularVelocity.x = pitch / frame_dt;
        } else {
            sub->angularVelocity.y = 0.0f;
            sub->angularVelocity.x = 0.0f;
        }
        switch (aux->moveState) {
        case SITHMINECAR_TURN_STRAIGHT:
            if (sub->angularVelocity.y > 20.0f) {
                aux->moveState = 1;
            } else if (sub->angularVelocity.y < -20.0f) {
                aux->moveState = 3;
            }
            break;
        case SITHMINECAR_TURN_LEFT_START:
            aux->moveState = 2;
            break;
        case SITHMINECAR_TURN_LEFT:
            if (sub->angularVelocity.y < 20.0f) {
                aux->moveState = 5;
            }
            break;
        case SITHMINECAR_TURN_RIGHT_START:
            aux->moveState = 4;
            break;
        case SITHMINECAR_TURN_RIGHT:
            if (sub->angularVelocity.y > -20.0f) {
                aux->moveState = 5;
            }
            break;
        case SITHMINECAR_TURN_END:
        default:
            aux->moveState = 0;
            break;
        }
        return;

fail:
        if (((pThing->aux90U.aux90 & 7) != 1) || ((F5_PTR(SithModelInfo, pThing->aux88U.aux88p)->id & 0xFFF) != 0x6F2)) {
            if (mode_cell_ptr != 1) {
                pOutMoveDelta->x = pOutMoveDelta->y = pOutMoveDelta->z = sub->velocity.x = sub->velocity.y = sub->velocity.z = sub->angularVelocity.x = sub->angularVelocity.y = sub->angularVelocity.z = sub->thrust.x = sub->thrust.y = sub->thrust.z = 0.0f;
            }
        }
    }
}
/* --- member 12: sithPhysics_SolveTrackSegmentStep --- */


s32 sithPhysics_SolveTrackSegmentStep(s32 sectorArgWord, SithWpNorm *pTile, rdVector3 *pUVec, rdVector3 *pVVec, rdVector3 *pPointVec, SithTrackSegmentSolver *pSolver)
{
  u32 idx_tr[16];
  u32 idx_tl[16];
  u32 idx_bl[16];
  u32 idx_br[16];
  SithVec3Padded vecBuf0;
  SithVec3Padded vecBuf1;
  SithVec3Padded vecBuf2;
  SithVec3Padded vecBuf3;
  SithVec3Padded vecBuf4;
  SithVec3Padded vecBuf5;
  SithVec3Padded vecBuf6;
  SithVec3Padded vecBuf7;
  SithVec3Padded vecBuf8;
  SithVec3Padded vecBuf9;
  s32 hit_out;
  u32 i;
  u16 *indices;
  s32 vert_i;
  s32 next_i;
  s32 next2_i;
  SithTrackSegmentSolver *pSolverWork;
  vecBuf4.x = pUVec->x;
  vecBuf4.y = pUVec->y;
  vecBuf4.z = pUVec->z;
  vecBuf5.x = pVVec->x;
  vecBuf5.y = pVVec->y;
  vecBuf5.z = pVVec->z;
  for (i = 0; i < 4U; i++)
  {
    pSolver->u[i] = 0.0f;
    pSolver->v[i] = 0.0f;
    pSolver->flags[i] = 0;
  }

  pSolver->n_pts = 0;
  pSolver->center.x = (pSolver->center.y = (pSolver->center.z = 0.0f));
  indices = link_word_tile_cell_lookup(pTile);
  vert_i = 0;
  do
  {
    u32 i0 = indices[vert_i];
    u32 i1;
    u32 i2;
    f32 angle;
    next_i = 0;
    if (i0 & 0x8000)
    {
      i0 &= 0xFFFF7FFF;
    }
    else
    {
      next_i = vert_i + 1;
    }
    i1 = indices[next_i];
    if (i1 & 0x8000)
    {
      i1 &= 0xFFFF7FFF;
      next2_i = 0;
    }
    else
    {
      next2_i = next_i + 1;
    }
    i2 = indices[next2_i] & 0x7FFF;
    vecBuf6.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i0].x) * F5_INV_FX8_F;
    vecBuf6.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i0].y) * F5_INV_FX8_F;
    vecBuf6.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i0].z) * F5_INV_FX8_F;
    vecBuf7.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i1].x) * F5_INV_FX8_F;
    vecBuf7.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i1].y) * F5_INV_FX8_F;
    vecBuf7.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i1].z) * F5_INV_FX8_F;
    vecBuf8.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i2].x) * F5_INV_FX8_F;
    vecBuf8.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i2].y) * F5_INV_FX8_F;
    vecBuf8.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[i2].z) * F5_INV_FX8_F;
    vecBuf2.x = vecBuf8.x - vecBuf7.x;
    vecBuf2.y = vecBuf8.y - vecBuf7.y;
    vecBuf2.z = vecBuf8.z - vecBuf7.z;
    vecBuf3.x = vecBuf7.x - vecBuf6.x;
    vecBuf3.y = vecBuf7.y - vecBuf6.y;
    vecBuf3.z = vecBuf7.z - vecBuf6.z;
    vec3_normalize((rdVector3 *) (&vecBuf2));
    vec3_normalize((rdVector3 *) (&vecBuf3));
    vecBuf9.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[pTile->z & 0x3FFF].x) * F5_INV_FX14_F;
    vecBuf9.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[pTile->z & 0x3FFF].y) * F5_INV_FX14_F;
    vecBuf9.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[pTile->z & 0x3FFF].z) * F5_INV_FX14_F;
    angle = stdMath_NormalizeAngle(dot_class_signed_result((rdVector3 *) (&vecBuf2), (rdVector3 *) (&vecBuf3), (rdVector3 *) (&vecBuf9)));
    if ((angle >= 15.0f) && (angle <= 345.0f))
    {
      u32 n = pSolver->n_pts;
      if (n >= 4U)
      {
        goto fail;
      }
      pSolver->pts[n].x = vecBuf7.x;
      pSolver->pts[n].y = vecBuf7.y;
      pSolver->pts[n].z = vecBuf7.z;
      pSolver->n_pts = n + 1;
      pSolver->center.x += vecBuf7.x;
      pSolver->center.y += vecBuf7.y;
      pSolver->center.z += vecBuf7.z;
    }
    vert_i++;
  }
  while (next_i != 0);
  {
    f32 inv_n = 0.25f;
    s32 cnt_tr;
    s32 cnt_tl;
    s32 cnt_bl;
    s32 cnt_br;
    if (pSolver->n_pts == 3)
    {
      inv_n = 0.333333f;
    }
    pSolver->center.x *= inv_n;
    pSolver->center.y *= inv_n;
    pSolver->center.z *= inv_n;
    if (pSolver->n_pts == 4)
    {
      for (i = 0; i < pSolver->n_pts; i++)
      {
        u32 nxt = (i + 1) % pSolver->n_pts;
        pSolver->edges[i].x = pSolver->pts[nxt].x - pSolver->pts[i].x;
        pSolver->edges[i].y = pSolver->pts[nxt].y - pSolver->pts[i].y;
        pSolver->edges[i].z = pSolver->pts[nxt].z - pSolver->pts[i].z;
        vec3_normalize(&pSolver->edges[i]);
        pSolver->dot_u[i] = ((pSolver->edges[i].x * pUVec->x) + (pSolver->edges[i].y * pUVec->y)) + (pSolver->edges[i].z * pUVec->z);
        pSolver->dot_v[i] = ((pSolver->edges[i].x * pVVec->x) + (pSolver->edges[i].y * pVVec->y)) + (pSolver->edges[i].z * pVVec->z);
      }

      vecBuf0.x = (vecBuf0.y = (vecBuf0.z = (vecBuf1.x = (vecBuf1.y = (vecBuf1.z = 0.0f)))));
      if (((pSolver->dot_u[0] < 0.0f) ? (-pSolver->dot_u[0]) : (pSolver->dot_u[0])) > ((pSolver->dot_u[1] < 0.0f) ? (-pSolver->dot_u[1]) : (pSolver->dot_u[1])))
      {
        {
            f32 _v = pSolver->edges[0].x; f32 _a = vecBuf1.x; f32 _r; if (pSolver->dot_u[0] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.x = _r;
        }
        {
            f32 _v = pSolver->edges[0].y; f32 _a = vecBuf1.y; f32 _r; if (pSolver->dot_u[0] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.y = _r;
        }
        {
            f32 _v = pSolver->edges[0].z; f32 _a = vecBuf1.z; f32 _r; if (pSolver->dot_u[0] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.z = _r;
        }
        {
            f32 _v = pSolver->edges[1].x; f32 _a = vecBuf0.x; f32 _r; if (pSolver->dot_v[1] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.x = _r;
        }
        {
            f32 _v = pSolver->edges[1].y; f32 _a = vecBuf0.y; f32 _r; if (pSolver->dot_v[1] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.y = _r;
        }
        {
            f32 _v = pSolver->edges[1].z; f32 _a = vecBuf0.z; f32 _r; if (pSolver->dot_v[1] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.z = _r;
        }
        {
            f32 _v = pSolver->edges[2].x; f32 _a = vecBuf1.x; f32 _r; if (pSolver->dot_u[2] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.x = _r;
        }
        {
            f32 _v = pSolver->edges[2].y; f32 _a = vecBuf1.y; f32 _r; if (pSolver->dot_u[2] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.y = _r;
        }
        {
            f32 _v = pSolver->edges[2].z; f32 _a = vecBuf1.z; f32 _r; if (pSolver->dot_u[2] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.z = _r;
        }
        {
            f32 _v = pSolver->edges[3].x; f32 _a = vecBuf0.x; f32 _r; if (pSolver->dot_v[3] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.x = _r;
        }
        {
            f32 _v = pSolver->edges[3].y; f32 _a = vecBuf0.y; f32 _r; if (pSolver->dot_v[3] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.y = _r;
        }
        {
            f32 _v = pSolver->edges[3].z; f32 _a = vecBuf0.z; f32 _r; if (pSolver->dot_v[3] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.z = _r;
        }
      }
      else
      {
        {
            f32 _v = pSolver->edges[0].x; f32 _a = vecBuf0.x; f32 _r; if (pSolver->dot_v[0] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.x = _r;
        }
        {
            f32 _v = pSolver->edges[0].y; f32 _a = vecBuf0.y; f32 _r; if (pSolver->dot_v[0] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.y = _r;
        }
        {
            f32 _v = pSolver->edges[0].z; f32 _a = vecBuf0.z; f32 _r; if (pSolver->dot_v[0] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.z = _r;
        }
        {
            f32 _v = pSolver->edges[1].x; f32 _a = vecBuf1.x; f32 _r; if (pSolver->dot_u[1] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.x = _r;
        }
        {
            f32 _v = pSolver->edges[1].y; f32 _a = vecBuf1.y; f32 _r; if (pSolver->dot_u[1] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.y = _r;
        }
        {
            f32 _v = pSolver->edges[1].z; f32 _a = vecBuf1.z; f32 _r; if (pSolver->dot_u[1] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.z = _r;
        }
        {
            f32 _v = pSolver->edges[2].x; f32 _a = vecBuf0.x; f32 _r; if (pSolver->dot_v[2] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.x = _r;
        }
        {
            f32 _v = pSolver->edges[2].y; f32 _a = vecBuf0.y; f32 _r; if (pSolver->dot_v[2] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.y = _r;
        }
        {
            f32 _v = pSolver->edges[2].z; f32 _a = vecBuf0.z; f32 _r; if (pSolver->dot_v[2] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf0.z = _r;
        }
        {
            f32 _v = pSolver->edges[3].x; f32 _a = vecBuf1.x; f32 _r; if (pSolver->dot_u[3] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.x = _r;
        }
        {
            f32 _v = pSolver->edges[3].y; f32 _a = vecBuf1.y; f32 _r; if (pSolver->dot_u[3] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.y = _r;
        }
        {
            f32 _v = pSolver->edges[3].z; f32 _a = vecBuf1.z; f32 _r; if (pSolver->dot_u[3] < 0.0f) {
                f32 _n = -_v;
                _r = _a + _n;
            }
            else {
                _r = _a + _v;
            }
            vecBuf1.z = _r;
        }
      }
      vec3_normalize((rdVector3 *) (&vecBuf1));
      vec3_normalize((rdVector3 *) (&vecBuf0));
      vecBuf4.x = (def_plane_nrm_x.y * vecBuf0.z) - (def_plane_nrm_x.z * vecBuf0.y);
      vecBuf4.y = (def_plane_nrm_x.z * vecBuf0.x) - (def_plane_nrm_x.x * vecBuf0.z);
      vecBuf4.z = (def_plane_nrm_x.x * vecBuf0.y) - (def_plane_nrm_x.y * vecBuf0.x);
      vecBuf5.x = (vecBuf1.y * def_plane_nrm_x.z) - (vecBuf1.z * def_plane_nrm_x.y);
      vecBuf5.y = (vecBuf1.z * def_plane_nrm_x.x) - (vecBuf1.x * def_plane_nrm_x.z);
      vecBuf5.z = (vecBuf1.x * def_plane_nrm_x.y) - (vecBuf1.y * def_plane_nrm_x.x);
    }
    for (i = 0; i < pSolver->n_pts; i++)
    {
      pSolver->u[i] = ((vecBuf4.x * (pSolver->pts[i].x - pSolver->center.x)) + (vecBuf4.y * (pSolver->pts[i].y - pSolver->center.y))) + (vecBuf4.z * (pSolver->pts[i].z - pSolver->center.z));
      pSolver->v[i] = ((vecBuf5.x * (pSolver->pts[i].x - pSolver->center.x)) + (vecBuf5.y * (pSolver->pts[i].y - pSolver->center.y))) + (vecBuf5.z * (pSolver->pts[i].z - pSolver->center.z));
    }

    for (i = 0; i < pSolver->n_pts; i++)
    {
      if (pSolver->v[i] <= 0.0f)
      {
        pSolver->flags[i] |= 1;
      }
      else
      {
        pSolver->flags[i] |= 2;
      }
      if (pSolver->u[i] <= 0.0f)
      {
        pSolver->flags[i] |= 8;
      }
      else
      {
        pSolver->flags[i] |= 4;
      }
    }

    cnt_tr = 0;
    cnt_bl = 0;
    cnt_br = 0;
    cnt_tl = 0;
    for (i = 0; i < pSolver->n_pts; i++)
    {
      if ((pSolver->flags[i] & 4) && (pSolver->flags[i] & 2))
      {
        idx_tr[cnt_tr++] = i;
      }
      else
        if ((pSolver->flags[i] & 4) && (pSolver->flags[i] & 1))
      {
        idx_tl[cnt_tl++] = i;
      }
      else
        if ((pSolver->flags[i] & 8) && (pSolver->flags[i] & 2))
      {
        idx_br[cnt_br++] = i;
      }
      else
        if ((pSolver->flags[i] & 8) && (pSolver->flags[i] & 1))
      {
        idx_bl[cnt_bl++] = i;
      }
    }

    if (cnt_tr == 2)
    {
      if (cnt_tl == 0)
      {
        if (((pSolver->v[idx_tr[0]] < 0.0f) ? (-pSolver->v[idx_tr[0]]) : (pSolver->v[idx_tr[0]])) < ((pSolver->v[idx_tr[1]] < 0.0f) ? (-pSolver->v[idx_tr[1]]) : (pSolver->v[idx_tr[1]])))
        {
          pSolver->flags[idx_tr[0]] = 5;
        }
        else
        {
          pSolver->flags[idx_tr[1]] = 5;
        }
        ;
      }
      else
        if (cnt_br == 0)
      {
        if (((pSolver->u[idx_tr[0]] < 0.0f) ? (-pSolver->u[idx_tr[0]]) : (pSolver->u[idx_tr[0]])) < ((pSolver->u[idx_tr[1]] < 0.0f) ? (-pSolver->u[idx_tr[1]]) : (pSolver->u[idx_tr[1]])))
        {
          pSolver->flags[idx_tr[0]] = 0xA;
        }
        else
        {
          pSolver->flags[idx_tr[1]] = 0xA;
        }
        ;
      }
    }
    else
      if (cnt_tl == 2)
    {
      if (cnt_tr == 0)
      {
        if (((pSolver->v[idx_tl[0]] < 0.0f) ? (-pSolver->v[idx_tl[0]]) : (pSolver->v[idx_tl[0]])) < ((pSolver->v[idx_tl[1]] < 0.0f) ? (-pSolver->v[idx_tl[1]]) : (pSolver->v[idx_tl[1]])))
        {
          pSolver->flags[idx_tl[0]] = 6;
        }
        else
        {
          pSolver->flags[idx_tl[1]] = 6;
        }
        ;
      }
      else
        if (cnt_bl == 0)
      {
        if (((pSolver->u[idx_tl[0]] < 0.0f) ? (-pSolver->u[idx_tl[0]]) : (pSolver->u[idx_tl[0]])) < ((pSolver->u[idx_tl[1]] < 0.0f) ? (-pSolver->u[idx_tl[1]]) : (pSolver->u[idx_tl[1]])))
        {
          pSolver->flags[idx_tl[0]] = 9;
        }
        else
        {
          pSolver->flags[idx_tl[1]] = 9;
        }
        ;
      }
    }
    if (cnt_br == 2)
    {
      if (cnt_bl == 0)
      {
        if (((pSolver->v[idx_br[0]] < 0.0f) ? (-pSolver->v[idx_br[0]]) : (pSolver->v[idx_br[0]])) < ((pSolver->v[idx_br[1]] < 0.0f) ? (-pSolver->v[idx_br[1]]) : (pSolver->v[idx_br[1]])))
        {
          pSolver->flags[idx_br[0]] = 9;
        }
        else
        {
          pSolver->flags[idx_br[1]] = 9;
        }
        ;
      }
      else
        if (cnt_tr == 0)
      {
        if (((pSolver->u[idx_br[0]] < 0.0f) ? (-pSolver->u[idx_br[0]]) : (pSolver->u[idx_br[0]])) < ((pSolver->u[idx_br[1]] < 0.0f) ? (-pSolver->u[idx_br[1]]) : (pSolver->u[idx_br[1]])))
        {
          pSolver->flags[idx_br[0]] = 6;
        }
        else
        {
          pSolver->flags[idx_br[1]] = 6;
        }
        ;
      }
    }
    else
      if (cnt_bl == 2)
    {
      if (cnt_br == 0)
      {
        if (((pSolver->v[idx_bl[0]] < 0.0f) ? (-pSolver->v[idx_bl[0]]) : (pSolver->v[idx_bl[0]])) < ((pSolver->v[idx_bl[1]] < 0.0f) ? (-pSolver->v[idx_bl[1]]) : (pSolver->v[idx_bl[1]])))
        {
          pSolver->flags[idx_bl[0]] = 0xA;
        }
        else
        {
          pSolver->flags[idx_bl[1]] = 0xA;
        }
        ;
      }
      else
        if (cnt_tl == 0)
      {
        if (((pSolver->u[idx_bl[0]] < 0.0f) ? (-pSolver->u[idx_bl[0]]) : (pSolver->u[idx_bl[0]])) < ((pSolver->u[idx_bl[1]] < 0.0f) ? (-pSolver->u[idx_bl[1]]) : (pSolver->u[idx_bl[1]])))
        {
          pSolver->flags[idx_bl[0]] = 5;
        }
        else
        {
          pSolver->flags[idx_bl[1]] = 5;
        }
        ;
      }
    }
    for (i = 0; i < pSolver->n_pts; i++)
    {
      if ((pSolver->flags[i] & 4) && (pSolver->flags[i] & 2))
      {
        pSolver->corners[1].x = pSolver->pts[i].x;
        pSolver->corners[1].y = pSolver->pts[i].y;
        pSolver->corners[1].z = pSolver->pts[i].z;
      }
      else
        if ((pSolver->flags[i] & 4) && (pSolver->flags[i] & 1))
      {
        pSolver->corners[0].x = pSolver->pts[i].x;
        pSolver->corners[0].y = pSolver->pts[i].y;
        pSolver->corners[0].z = pSolver->pts[i].z;
      }
      else
        if ((pSolver->flags[i] & 8) && (pSolver->flags[i] & 2))
      {
        pSolver->corners[3].x = pSolver->pts[i].x;
        pSolver->corners[3].y = pSolver->pts[i].y;
        pSolver->corners[3].z = pSolver->pts[i].z;
      }
      else
        if ((pSolver->flags[i] & 8) && (pSolver->flags[i] & 1))
      {
        pSolver->corners[2].x = pSolver->pts[i].x;
        pSolver->corners[2].y = pSolver->pts[i].y;
        pSolver->corners[2].z = pSolver->pts[i].z;
      }
    }

    if (pSolver->n_pts == 3)
    {
      if (cnt_bl == 0)
      {
        pSolver->corners[2].x = pSolver->corners[0].x;
        pSolver->corners[2].y = pSolver->corners[0].y;
        pSolver->corners[2].z = pSolver->corners[0].z;
      }
      else
        if (cnt_tl == 0)
      {
        pSolver->corners[0].x = pSolver->corners[2].x;
        pSolver->corners[0].y = pSolver->corners[2].y;
        pSolver->corners[0].z = pSolver->corners[2].z;
      }
      else
        if (cnt_br == 0)
      {
        pSolver->corners[3].x = pSolver->corners[1].x;
        pSolver->corners[3].y = pSolver->corners[1].y;
        pSolver->corners[3].z = pSolver->corners[1].z;
      }
      else
        if (cnt_tr == 0)
      {
        pSolver->corners[1].x = pSolver->corners[3].x;
        pSolver->corners[1].y = pSolver->corners[3].y;
        pSolver->corners[1].z = pSolver->corners[3].z;
      }
    }
    pSolver->mid1.x = (pSolver->corners[3].x + pSolver->corners[2].x) * 0.5f;
    pSolverWork = pSolver;
    pSolverWork->mid1.y = (pSolverWork->corners[3].y + pSolverWork->corners[2].y) * 0.5f;
    pSolverWork->mid1.z = (pSolverWork->corners[3].z + pSolver->corners[2].z) * 0.5f;
    pSolverWork->mid0.x = (pSolverWork->corners[1].x + pSolver->corners[0].x) * 0.5f;
    pSolver->mid0.y = (pSolverWork->corners[1].y + pSolver->corners[0].y) * 0.5f;
    pSolverWork->mid0.z = (pSolverWork->corners[1].z + pSolver->corners[0].z) * 0.5f;
    if (pSolver->n_pts == 3)
    {
      vecBuf8.x = pSolver->mid0.x - pSolverWork->mid1.x;
      vecBuf8.y = pSolverWork->mid0.y - pSolverWork->mid1.y;
      vecBuf8.z = pSolver->mid0.z - pSolverWork->mid1.z;
      vec3_normalize((rdVector3 *) (&vecBuf8));
      vecBuf8.x *= 0.025f;
      vecBuf8.y *= 0.025f;
      vecBuf8.z *= 0.025f;
      vecBuf7.x = vecBuf8.x + pSolver->mid0.x;
      vecBuf7.y = vecBuf8.y + pSolverWork->mid0.y;
      vecBuf7.z = vecBuf8.z + pSolverWork->mid0.z;
      if (sithPhysics_CheckForPointOnTrack(F5_PTR(void, sectorArgWord), (rdVector3 *) (&vecBuf7), &hit_out, 0, pTile) == 0)
      {
        vecBuf6.x = pSolver->corners[2].x - pSolverWork->corners[0].x;
        vecBuf6.y = pSolverWork->corners[2].y - pSolver->corners[0].y;
        vecBuf6.z = pSolverWork->corners[2].z - pSolver->corners[0].z;
        if (((vecBuf6.x == 0.0f) && (vecBuf6.y == 0.0f)) && (vecBuf6.z == 0.0f))
        {
          pSolverWork->mid0.x = (pSolverWork->corners[1].x + pSolver->corners[3].x) * 0.5f;
          pSolverWork->mid0.y = (pSolver->corners[1].y + pSolver->corners[3].y) * 0.5f;
          pSolverWork->mid0.z = (pSolver->corners[1].z + pSolverWork->corners[3].z) * 0.5f;
        }
        else
        {
          pSolver->mid0.x = (pSolverWork->corners[0].x + pSolver->corners[2].x) * 0.5f;
          pSolverWork->mid0.y = (pSolverWork->corners[0].y + pSolver->corners[2].y) * 0.5f;
          pSolver->mid0.z = (pSolverWork->corners[0].z + pSolverWork->corners[2].z) * 0.5f;
        }
      }
    }
    {
      f32 mx = pSolver->mid1.x + pSolverWork->mid0.x;
      f32 my = pSolverWork->mid1.y + pSolverWork->mid0.y;
      f32 mz = pSolverWork->mid1.z + pSolver->mid0.z;
      pSolverWork->mid_avg.x = mx * 0.5f;
      pSolverWork->mid_avg.y = my * 0.5f;
      pSolver->mid_avg.z = mz * 0.5f;
    }
    pSolver->dir.x = pSolver->mid0.x - pSolver->mid1.x;
    pSolverWork->dir.y = pSolverWork->mid0.y - pSolver->mid1.y;
    pSolver->dir.z = pSolverWork->mid0.z - pSolver->mid1.z;
    vec3_normalize(&pSolver->dir);
    pSolver->side.x = (pSolver->dir.y * def_plane_nrm_x.z) - (pSolver->dir.z * def_plane_nrm_x.y);
    pSolver->side.y = (pSolverWork->dir.z * def_plane_nrm_x.x) - (pSolver->dir.x * def_plane_nrm_x.z);
    pSolverWork->side.z = (pSolverWork->dir.x * def_plane_nrm_x.y) - (pSolverWork->dir.y * def_plane_nrm_x.x);
    vec3_normalize(&pSolverWork->side);
    pSolverWork->distToFront = -(((pSolver->dir.x * (pPointVec->x - pSolver->mid0.x)) + (pSolver->dir.y * (pPointVec->y - pSolverWork->mid0.y))) + (pSolver->dir.z * (pPointVec->z - pSolver->mid0.z)));
    pSolverWork->distFromBack = ((pSolverWork->dir.x * (pPointVec->x - pSolver->mid1.x)) + (pSolverWork->dir.y * (pPointVec->y - pSolverWork->mid1.y))) + (pSolverWork->dir.z * (pPointVec->z - pSolver->mid1.z));
    return 1;
  }
  fail:
  return 0;

}

/* --- member 13: sithPhysics_CheckForPointOnTrack --- */


s32 sithPhysics_CheckForPointOnTrack(SithThing *pActor, F5Vec3f *pBasePos, F5_PTR_CELL(u32) *pOutHit, u8 hitFlagByte, void *unused_tile) {
    SithVec3Padded pos;
    SithVec3Padded dir;
    s32 r;
    SithMineCarState *pMineCarState = &F5_PTR(SithMineCarUserBlock, pActor->pUserBlock)->state;

    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;
    pos.x = pBasePos->x + def_plane_nrm_x.x * 0.2f;
    pos.y = pBasePos->y + def_plane_nrm_x.y * 0.2f;
    pos.z = pBasePos->z + def_plane_nrm_x.z * 0.2f;
    r = sithCollision_FindSectorAtThing(pActor->inSector.sectorIndex, &pActor->pos.x, &pos, dir.x);
    if (r == 0) {
        return 0;
    }
    {
        u32 *hit = NULL;
        s32 found = 0;
        SithCollSlot *slot;
    sithCollision_SearchForCollisions(r, 0, &pos, &dir, 0.5f, 0.001f, 1);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if ((slot->hitType & 2) && ((u32 *)slot->pSurfaceCollided) != NULL && (*((u32 *)slot->pSurfaceCollided) & 0x4000)) {
            if (hitFlagByte != 0) {
                pMineCarState->bOnAdjoinTrack = 0;
            }
            found = 1;
            hit = ((u32 *)slot->pSurfaceCollided);
            break;
        }
    }
    rs3d_draw_slot_idx--;
    if (found && pOutHit != NULL) {
        F5_PTR_STORE(pOutHit, u32, hit);
    }
    return found;
    }
}
/* --- member 14: sithPhysics_UpdateMineCarFx --- */


#define FABSF(x) ((x) < 0.0f ? -(x) : (x))

void sithPhysics_UpdateMineCarFx(SithThing *ent, SithMineCarFxState *ctx) {
    Mtx4f fxOffsetVec;
    SithPhysicsInfo *phys = ((SithPhysicsInfo *)&ent->flags3U.flags3);
    SithMineCarState *sub = &((SithMineCarUserBlock *)ent->pUserBlock)->state;
    f32 spd = vec3_length(&phys->velocity);
    s32 tick = 0;

    ctx->engine.secUpdateTimer -= frame_dt;
    if (ctx->engine.secUpdateTimer < 0.0f) {
        tick = 1;
        ctx->engine.secUpdateTimer = ctx->engine.secUpdateInterval;
    }

    if (ent->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_BOARDING) {
        sithSoundClass_StopMode(ent, SITHSOUNDCLASS_LWALKMETAL);
        sub->pEngineAnim = 0;
    } else if (ent->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_UNBOARDING_LEFT || ent->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_UNBOARDING_RIGHT) {
        sithSoundClass_StopMode(ent, SITHSOUNDCLASS_LWALKMETAL);
        if (sub->pEngineAnim != 0 && sub->bEngineAnim != 0) {
            sithAnimate_FinishAnim(sub->pEngineAnim);
            sub->pEngineAnim = 0;
        }
    } else {
        sithSoundClass_PlayModeFirstEx(ent, SITHSOUNDCLASS_LWALKMETAL, g_sithPhysics_mineCarEngineBaseVol);
        if (tick != 0) {
            f32 pitch;
            sithSoundClass_FadeModeVolume(ent, SITHSOUNDCLASS_LWALKMETAL, spd * g_sithPhysics_mineCarEngineSpeedVolScale + g_sithPhysics_mineCarEngineBaseVol, 0.02f);
            pitch = spd * ((sithPhysics_mineCarMaxPitch - sithPhysics_mineCarMinPitch) / phys->maxForward) + sithPhysics_mineCarMinPitch;
            if (pitch < sithPhysics_mineCarMinPitch) {
                pitch = sithPhysics_mineCarMinPitch;
            } else if (pitch > sithPhysics_mineCarMaxPitch) {
                pitch = sithPhysics_mineCarMaxPitch;
            }
            sithSoundClass_SetModePitch(ent, SITHSOUNDCLASS_LWALKMETAL, pitch);
        }
    }

    if (spd != 0.0f) {
        sithSoundClass_PlayModeFirstEx(ent, SITHSOUNDCLASS_RWALKMETAL, 0.05f);
        if (tick != 0) {
            sithSoundClass_FadeModeVolume(ent, SITHSOUNDCLASS_RWALKMETAL, spd * 0.95f + 0.05f, 0.02f);
        }
    } else if (sithSoundClass_IsModeFadingVol(ent, SITHSOUNDCLASS_RWALKMETAL) == 0) {
        sithSoundClass_FadeModeVolume(ent, SITHSOUNDCLASS_RWALKMETAL, 0.0f, 0.6f);
    }

    {
        f32 prob = spd * g_sithPhysics_mineCarSparksChanceScale;
        if (sub->moveState == 3 || sub->moveState == 1) {
        if (FABSF(phys->angularVelocity.y) > g_sithPhysics_mineCarSparksMinAngVel && spd > g_sithPhysics_mineCarSparksMinSpeed &&
            (f32)rand_next() * 0.00003051f < prob) {
            f32 vol = (spd - g_sithPhysics_mineCarSparksMinSpeed) * g_sithPhysics_mineCarSparksSpeedVolScale + g_sithPhysics_mineCarSparksBaseVolume;
            sithSoundClass_PlayModeRandom(ent, SITHSOUNDCLASS_RWALKHARD);
            sithSoundClass_FadeModeVolume(ent, SITHSOUNDCLASS_RWALKHARD, vol, 0.02f);
            if (sub->moveState == 1) {
                sub->bUpdateRightSparks = 1;
                sub->secTimeRightSparks = 0.0f;
            } else if (sub->moveState == 3) {
                sub->bUpdateLeftSparks = 1;
                sub->secTimeLeftSparks = 0.0f;
            }
        }
        } else if (sub->moveState == 5) {
            sithSoundClass_FadeModeVolume(ent, SITHSOUNDCLASS_RWALKHARD, 0.0f, g_sithPhysics_mineCarSparksSndFadeTime);
            sub->bUpdateRightSparks = 0;
            sub->bUpdateLeftSparks = 0;
        }
    }

    if (sub->bUpdateSparks != 0) {
        if (sub->bUpdateRightSparks == 0) {
            sub->bUpdateRightSparks = 1;
            sub->secTimeRightSparks = 0.0f;
        }
        if (sub->bUpdateSparks != 0 && sub->bUpdateLeftSparks == 0) {
            sub->bUpdateLeftSparks = 1;
            sub->secTimeLeftSparks = 0.0f;
        }
    }

    if (sub->bUpdateRightSparks != 0) {
        sub->secTimeRightSparks -= frame_dt;
        if (sub->secTimeRightSparks <= 0.0f) {
            fxOffsetVec.m[0] = 0.05f;
            fxOffsetVec.m[1] = -0.04f;
            fxOffsetVec.m[2] = -0.09f;
            spawn_attached_fx_thing_at_offset(ent, (rdVector3 *)&fxOffsetVec);
            sub->secTimeRightSparks = 0.05f;
        }
    }

    if (sub->bUpdateLeftSparks != 0) {
        sub->secTimeLeftSparks -= frame_dt;
        if (sub->secTimeLeftSparks <= 0.0f) {
            fxOffsetVec.m[0] = -0.05f;
            fxOffsetVec.m[1] = -0.04f;
            fxOffsetVec.m[2] = -0.09f;
            spawn_attached_fx_thing_at_offset(ent, (rdVector3 *)&fxOffsetVec);
            sub->secTimeLeftSparks = 0.05f;
        }
    }

    if (sub->bOnAdjoinTrack != 0 && spd != 0.0f) {
        sithSoundClass_PlayModeFirstEx(ent, SITHSOUNDCLASS_LRUNMETAL, spd + 0.1f);
    } else if (sithSoundClass_IsModeFadingVol(ent, SITHSOUNDCLASS_LRUNMETAL) == 0) {
        sithSoundClass_FadeModeVolume(ent, SITHSOUNDCLASS_LRUNMETAL, 0.0f, 0.5f);
    }

    if (spd != 0.0f) {
        f32 prev = ctx->railClackState;
        f32 step = spd * ((g_sithPhysics_mineCarRailClackMaxRate - g_sithPhysics_mineCarRailClackMinRate) / phys->maxForward) + g_sithPhysics_mineCarRailClackMinRate;
        step *= frame_dt;
        if (prev > 0.0f) {
            ctx->railClackState = prev - step;
        } else {
            ctx->railClackState = prev + step;
        }
        if (((ctx->railClackState < 0.0f) ? -1.0f : 1.0f) != ((prev < 0.0f) ? -1.0f : 1.0f) || ctx->railClackState == 0.0f) {
            f32 base_pitch;
            f32 vol;
            f32 pitch;
            f32 next_t;
            sithSoundClass_PlayMode(ent, SITHSOUNDCLASS_LWALKHARD, (ctx->railClackState >= 0.0f) ? 1.0f : 0.0f);
            if (ent->type == SITH_THING_PLAYER) {
                track_idx_stream_acquire_gate(0xA, 1.0f);
            }
            base_pitch = spd * 0.05f + 1.0f;
            vol = spd + 0.1f;
            pitch = base_pitch + ((f32)rand_next() * 0.00003051f * 0.01f - 0.005f);
            sithSoundClass_FadeModeVolume(ent, SITHSOUNDCLASS_LWALKHARD, vol, 0.02f);
            sithSoundClass_SetModePitch(ent, SITHSOUNDCLASS_LWALKHARD, pitch);
            next_t = ctx->railClackDistance + (f32)rand_next() * 0.00003051f * 0.2f;
            ctx->railClackState = next_t;
            if (!(prev < 0.0f)) {
                ctx->railClackState = -next_t;
            }
        }
    } else {
        ctx->railClackState = ctx->railClackDistance;
    }
}
/* --- member 15: sithPhysics_UpdateTrackTruckFx --- */


void sithPhysics_UpdateTrackTruckFx(SithThing *actorPtr, f32 *fxState)
{
  s32 timerExpired;
  f32 scaledValue;
  f32 velLen;
  if (actorPtr->flagsU.flags & SITH_TF_DYING)
  {
    return;
  }
  fxState[1] -= frame_dt;
  timerExpired = 0;
  if (fxState[1] < 0.0f)
  {
    timerExpired = 1;
    fxState[1] = fxState[0];
  }
  sithSoundClass_PlayModeFirstEx(actorPtr, SITHSOUNDCLASS_LWALKMETAL, sithPhysics_trackTruckMinVol);
  if (timerExpired != 0)
  {
    f32 scale = (sithPhysics_trackTruckMaxVol - sithPhysics_trackTruckMinVol) / sithPhysics_trackTruckMaxSpeed;
    velLen = vec3_length(&actorPtr->physVelX);
    scaledValue = (velLen * scale) + sithPhysics_trackTruckMinVol;
    if (scaledValue < sithPhysics_trackTruckMinVol)
    {
      scaledValue = sithPhysics_trackTruckMinVol;
    }
    else
      if (scaledValue > sithPhysics_trackTruckMaxVol)
    {
      scaledValue = sithPhysics_trackTruckMaxVol;
    }
    sithSoundClass_FadeModeVolume(actorPtr, SITHSOUNDCLASS_LWALKMETAL, scaledValue, 0.02f);
    scale = (sithPhysics_trackTruckMaxPitch - sithPhysics_trackTruckMinPitch) / sithPhysics_trackTruckMaxSpeed;
    scaledValue = (velLen * scale) + sithPhysics_trackTruckMinPitch;
    if (scaledValue < sithPhysics_trackTruckMinPitch)
    {
      scaledValue = sithPhysics_trackTruckMinPitch;
    }
    else
      if (scaledValue > sithPhysics_trackTruckMaxPitch)
    {
      if (sithPhysics_trackTruckMaxPitch)
      {
        scaledValue = sithPhysics_trackTruckMaxPitch;
      }
      else
      {
        scaledValue = sithPhysics_trackTruckMaxPitch;
      }
    }
    sithSoundClass_SetModePitch(actorPtr, SITHSOUNDCLASS_LWALKMETAL, scaledValue);
  }
}

/* --- member 16: sithPhysics_GetWaterThrust --- */
/* MATCHING TIER-1 C FUNCTION: sithPhysics_GetWaterThrust @ 0x41080510 (736 B, profile=gcc295_fpfix_o2_r4k_asn64) */


void sithPhysics_GetWaterThrust(SithThing *pThing, f32 *pPlaneNormalVec, f32 *pOutThrustVec)
{
  SithVec3Padded negNormalVec;
  SithVec3Padded thrustVec;
  SithVec3Padded rawThrustVec;
  SithSectorRec *hit;
  SithCollSlot *slot;
  if (pThing->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING))
  {
    return;
  }
  hit = (void *) 0;
  {
    f32 dist = sithPhysics_GetThingHeight(pThing) + g_sithPhysics_waterThrustProbeOffset;
    negNormalVec.x = -def_plane_nrm_x.x;
    negNormalVec.y = -def_plane_nrm_x.y;
    negNormalVec.z = -def_plane_nrm_x.z;
    sithCollision_SearchForCollisions(pThing->inSector.sectorIndex, (void *) 0, &pThing->pos.x, &negNormalVec, dist, 0.001f, 1);
  }
  while ((slot = sithCollision_PopStack()) != NULL)
  {
    if (slot->hitType & 0x20)
    {
      hit = &F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[F5_U32_HI16(&slot->adjoinWord) & 0xFFF];
      if (hit->flags & 0xA)
      {
        break;
      }
    }
    else
      if (slot->hitType & 2)
    {
      if (((SithSurfRec *)slot->pSurfaceCollided)->flags & 0x20000)
      {
        if (!(F5_PTR(SithSectorRec, slot->collidedIdx)->flags & 2))
        {
          hit = F5_PTR(SithSectorRec, slot->collidedIdx);
          break;
        }
      }
    }
  }

  rs3d_draw_slot_idx--;
  if (hit == NULL)
  {
    return;
  }
  if (!(hit->flags & 8))
  {
    return;
  }
  rawThrustVec.x = ((f32) hit->thrustX) * F5_INV_FX8_F;

  rawThrustVec.y = ((f32) hit->thrustY) * F5_INV_FX8_F;
  rawThrustVec.z = ((f32) hit->thrustZ) * F5_INV_FX8_F;
{
    f32 den;
    f32 t;
    f32 n1;
    f32 n2;
    f32 n3;
    f32 num;
    n1 = pPlaneNormalVec[0] * (rawThrustVec.x - def_plane_org_x.x);
    n2 = pPlaneNormalVec[1] * (rawThrustVec.y - def_plane_org_x.y);
    n3 = pPlaneNormalVec[2] * (rawThrustVec.z - def_plane_org_x.z);
    num = n1;
    num += n2;
    num += n3;
    den = ((pPlaneNormalVec[0] * def_plane_nrm_x.x) + (pPlaneNormalVec[1] * def_plane_nrm_x.y)) + (pPlaneNormalVec[2] * def_plane_nrm_x.z);
    t = -(num / den);
    thrustVec.x = rawThrustVec.x + (def_plane_nrm_x.x * t);
    thrustVec.y = rawThrustVec.y + (def_plane_nrm_x.y * t);
    thrustVec.z = rawThrustVec.z + (def_plane_nrm_x.z * t);
  }
vec3_normalize(&thrustVec);
  thrustVec.x *= vec3_length(&rawThrustVec);
  thrustVec.y *= vec3_length(&rawThrustVec);
  thrustVec.z *= vec3_length(&rawThrustVec);
  pOutThrustVec[0] += thrustVec.x * frame_dt;
  pOutThrustVec[1] += thrustVec.y * frame_dt;
  pOutThrustVec[2] += thrustVec.z * frame_dt;
}
/* --- member 17: sithPhysics_GetWaterNormalAtPos --- */


s32 sithPhysics_GetWaterNormalAtPos(SithThing *pThing, f32 *pOutDistanceFloat, f32 *pOutNormalArr, rdVector3 *pPosVec)
{
  SithVec3Padded negPlaneNrmVec;
  SithVec3Padded probePosVec;
  f32 dist;
  s32 cmd;
  SithCollSlot *slot;
  s32 flag;
  flag = 1;
  dist = g_sithPhysics_waterNormalProbeSpeedScale * frame_dt;
  dist += sithPhysics_GetThingHeight(pThing);
  {
    f32 m = g_sithPhysics_waterNormalProbeHeightBias;
    probePosVec.x = pPosVec->x;
    probePosVec.y = pPosVec->y;
    probePosVec.z = pPosVec->z + m;
    negPlaneNrmVec.x = -def_plane_nrm_x.x;
    negPlaneNrmVec.y = -def_plane_nrm_x.y;
    negPlaneNrmVec.z = -def_plane_nrm_x.z;
    dist += m;
  }
  cmd = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, &pThing->pos.x, &probePosVec, 0.005f);
  if (cmd == 0)
  {
    return 0;
  }
  sithCollision_SearchForCollisions(cmd, 0, &probePosVec, &negPlaneNrmVec, dist, 0.001f, 1);
  while ((slot = sithCollision_PopStack()) != NULL)
  {
    u8 f0 = slot->hitType;
    if (f0 & 0x20)
    {
      u32 f4 = slot->adjoinWord;
      if (F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[(f4 >> 16) & 0xFFF].flags & 2)
      {
        u32 idx = f4 & 0xFFFF;
        pOutNormalArr[0] = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals)[idx + 1]].x) * F5_INV_FX14_F;
        pOutNormalArr[1] = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals)[idx + 1]].y) * F5_INV_FX14_F;
        pOutNormalArr[2] = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals)[idx + 1]].z) * F5_INV_FX14_F;
        *pOutDistanceFloat = (slot->distance - g_sithPhysics_waterNormalProbeHeightBias) + 0.001f;
        rs3d_draw_slot_idx -= 1;
        return 3;
      }
    }
    else
      if (f0 & 2)
    {
      if ((((SithSurfRec *) slot->pSurfaceCollided)->flags & 0x20000) && (!((*F5_PTR(u16, slot->collidedIdx)) & 2)))
      {
        u32 idx = ((SithSurfRec *) slot->pSurfaceCollided)->norm_idx & 0x3FFF;
        f32 z;
        pOutNormalArr[0] = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].x) * F5_INV_FX14_F;
        pOutNormalArr[1] = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].y) * F5_INV_FX14_F;
        z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].z) * F5_INV_FX14_F;
        pOutNormalArr[2] = z;
        if (z >= sithPhysics_waterFloorMinNormalZ)
        {
          *pOutDistanceFloat = (slot->distance - g_sithPhysics_waterNormalProbeHeightBias) + 0.001f;
          rs3d_draw_slot_idx -= 1;
          return 4;
        }
      }
      else
        if (flag != 0)
      {
        u32 idx = ((SithSurfRec *) slot->pSurfaceCollided)->norm_idx & 0x3FFF;
        f32 z;
        pOutNormalArr[0] = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].x) * F5_INV_FX14_F;
        pOutNormalArr[1] = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].y) * F5_INV_FX14_F;
        z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].z) * F5_INV_FX14_F;
        flag = 0;
        pOutNormalArr[2] = z;
        if (z >= sithPhysics_groundFloorMinNormalZ)
        {
          *pOutDistanceFloat = (slot->distance - g_sithPhysics_waterNormalProbeHeightBias) + 0.001f;
        }
        else
        {
          *pOutDistanceFloat = sithPhysics_GetThingHeight(pThing);
        }
      }
    }
  }

  rs3d_draw_slot_idx -= 1;
  if (flag == 1)
  {
    *pOutDistanceFloat = dist - g_sithPhysics_waterNormalProbeHeightBias;
    pOutNormalArr[0] = def_plane_nrm_x.x;
    pOutNormalArr[1] = def_plane_nrm_x.y;
    pOutNormalArr[2] = def_plane_nrm_x.z;
  }
  return flag;
}
/* --- member 18: sithPhysics_UpdateRaftPhysics --- */


void sithPhysics_UpdateRaftPhysics(SithThing *pThing)
{
  SithVec3Padded raftZeroVec;
  SithVec3Padded surfNormalVec;
  SithVec3Padded avgNormalVec;
  SithVec3Padded centerNormal;
  Vec3x4Pad aWaterNormalVecs;
  Vec3x4Pad aCornerPosVecs;
  Vec3x4Pad aCornerNormalVecs;
  S32x4Pad aCornerStatus;
  SithVec3Padded centerPosVec;
  SithVec3Padded edgeVec;
  SithVec3Padded centerMinusCornerVec;
  SithVec3Padded triNormal;
  SithVec3Padded projectedAvgNormalVec;
  SithVec3Padded projectedCornerNormalVec;
  SithVec3Padded crossNormalVec;
  SithVec3Padded rightAxis;
  Mtx4f rotMtx;
  f32 heightAboveSurfFloat;
  f32 dragScaleFloat;
  f32 surfaceDistFloat;
  f32 surfaceDot;
  s32 waterNormalStatus;
  SithPhysicsInfo *s7;
  s32 s2;
  s32 s3;
  f32 z;
  f32 t;
  f32 t2;
  f32 nz_g;
  f32 ny_g;
  f32 nx_g;
  f32 pz_g;
  f32 py_g;
  f32 px_g;
  rdVector3 *org_g;
  s7 = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
  z = 0.0f;
  raftZeroVec.z = z;
  raftZeroVec.y = z;
  raftZeroVec.x = z;
  pThing->flags3U.flags3 &= ~SITH_PF_SURFACE_STEP_RESET;
  sithPhysics_GetAttachedSurfaceInfo(pThing, (rdVector3 *) (&surfNormalVec), &heightAboveSurfFloat, &dragScaleFloat);
  surfaceDot = surfNormalVec.y;
  surfaceDot = ((def_plane_nrm_x.x * surfNormalVec.x) + (def_plane_nrm_x.y * surfaceDot)) + (def_plane_nrm_x.z * surfNormalVec.z);
  aCornerPosVecs.v[0].z = z;
  aCornerPosVecs.v[0].x = sithPhysics_raftCornerHalfWidth;
  aCornerPosVecs.v[0].y = sithPhysics_raftCornerHalfLength;
  math_scalar_util_4(&pThing->orient.rvec.x, &aCornerPosVecs.v[0], &aCornerPosVecs.v[0]);
  aCornerPosVecs.v[0].x += pThing->pos.x;
  aCornerPosVecs.v[0].y += pThing->pos.y;
  aCornerPosVecs.v[0].z += pThing->pos.z;
  aCornerStatus.v[0] = sithPhysics_GetWaterNormalAtPos(pThing, &surfaceDistFloat, &aWaterNormalVecs.v[0], &aCornerPosVecs.v[0]);
  aCornerPosVecs.v[0].z -= surfaceDistFloat;
  aCornerPosVecs.v[1].z = z;
  aCornerPosVecs.v[1].x = -sithPhysics_raftCornerHalfWidth;
  aCornerPosVecs.v[1].y = sithPhysics_raftCornerHalfLength;
  math_scalar_util_4(&pThing->orient.rvec.x, &aCornerPosVecs.v[1], &aCornerPosVecs.v[1]);
  aCornerPosVecs.v[1].x += pThing->pos.x;
  aCornerPosVecs.v[1].y += pThing->pos.y;
  aCornerPosVecs.v[1].z += pThing->pos.z;
  aCornerStatus.v[1] = sithPhysics_GetWaterNormalAtPos(pThing, &surfaceDistFloat, &aWaterNormalVecs.v[1], &aCornerPosVecs.v[1]);
  aCornerPosVecs.v[1].z -= surfaceDistFloat;
  aCornerPosVecs.v[2].z = z;
  aCornerPosVecs.v[2].x = -sithPhysics_raftCornerHalfWidth;
  aCornerPosVecs.v[2].y = -sithPhysics_raftCornerHalfLength;
  math_scalar_util_4(&pThing->orient.rvec.x, &aCornerPosVecs.v[2], &aCornerPosVecs.v[2]);
  aCornerPosVecs.v[2].x += pThing->pos.x;
  aCornerPosVecs.v[2].y += pThing->pos.y;
  aCornerPosVecs.v[2].z += pThing->pos.z;
  aCornerStatus.v[2] = sithPhysics_GetWaterNormalAtPos(pThing, &surfaceDistFloat, &aWaterNormalVecs.v[2], &aCornerPosVecs.v[2]);
  aCornerPosVecs.v[2].z -= surfaceDistFloat;
  aCornerPosVecs.v[3].z = z;
  aCornerPosVecs.v[3].x = sithPhysics_raftCornerHalfWidth;
  aCornerPosVecs.v[3].y = -sithPhysics_raftCornerHalfLength;
  math_scalar_util_4(&pThing->orient.rvec.x, &aCornerPosVecs.v[3], &aCornerPosVecs.v[3]);
  aCornerPosVecs.v[3].x += pThing->pos.x;
  aCornerPosVecs.v[3].y += pThing->pos.y;
  aCornerPosVecs.v[3].z += pThing->pos.z;
  aCornerStatus.v[3] = sithPhysics_GetWaterNormalAtPos(pThing, &surfaceDistFloat, &aWaterNormalVecs.v[3], &aCornerPosVecs.v[3]);
  aCornerPosVecs.v[3].z -= surfaceDistFloat;
  centerPosVec.x = pThing->pos.x;
  centerPosVec.y = pThing->pos.y;
  centerPosVec.z = pThing->pos.z;
  waterNormalStatus = sithPhysics_GetWaterNormalAtPos(pThing, &surfaceDistFloat, (rdVector3 *) (&centerNormal), (rdVector3 *) (&centerPosVec));
  pThing->entry_flags_word = (f32) waterNormalStatus;
  avgNormalVec.z = z;
  avgNormalVec.y = z;
  avgNormalVec.x = z;
  centerPosVec.z -= surfaceDistFloat;
  {
    f32 e_x = aCornerPosVecs.v[1].x - aCornerPosVecs.v[0].x;
    f32 e_y = aCornerPosVecs.v[1].y - aCornerPosVecs.v[0].y;
    f32 e_z = aCornerPosVecs.v[1].z - aCornerPosVecs.v[0].z;
    f32 c_x = centerPosVec.x - aCornerPosVecs.v[1].x;
    f32 c_y = centerPosVec.y - aCornerPosVecs.v[1].y;
    f32 c_z = centerPosVec.z - aCornerPosVecs.v[1].z;
    edgeVec.x = e_x;
    edgeVec.y = e_y;
    edgeVec.z = e_z;
    centerMinusCornerVec.x = c_x;
    centerMinusCornerVec.y = c_y;
    centerMinusCornerVec.z = c_z;
    triNormal.x = (e_y * c_z) - (e_z * c_y);
    triNormal.y = (e_z * c_x) - (e_x * c_z);
    triNormal.z = (e_x * c_y) - (e_y * c_x);
    vec3_normalize((rdVector3 *) (&triNormal));
  }
  {
    f32 e_x = aCornerPosVecs.v[2].x - aCornerPosVecs.v[1].x;
    f32 e_y = aCornerPosVecs.v[2].y - aCornerPosVecs.v[1].y;
    f32 e_z = aCornerPosVecs.v[2].z - aCornerPosVecs.v[1].z;
    f32 c_x = centerPosVec.x - aCornerPosVecs.v[2].x;
    f32 c_y = centerPosVec.y - aCornerPosVecs.v[2].y;
    f32 c_z = centerPosVec.z - aCornerPosVecs.v[2].z;
    aCornerNormalVecs.v[0].x = triNormal.x;
    aCornerNormalVecs.v[0].y = triNormal.y;
    aCornerNormalVecs.v[0].z = triNormal.z;
    avgNormalVec.x += triNormal.x;
    avgNormalVec.y += triNormal.y;
    avgNormalVec.z += triNormal.z;
    edgeVec.x = e_x;
    edgeVec.y = e_y;
    edgeVec.z = e_z;
    centerMinusCornerVec.x = c_x;
    centerMinusCornerVec.y = c_y;
    centerMinusCornerVec.z = c_z;
    triNormal.x = (e_y * c_z) - (e_z * c_y);
    triNormal.y = (e_z * c_x) - (e_x * c_z);
    triNormal.z = (e_x * c_y) - (e_y * c_x);
    vec3_normalize((rdVector3 *) (&triNormal));
  }
  {
    f32 e_x = aCornerPosVecs.v[3].x - aCornerPosVecs.v[2].x;
    f32 e_y = aCornerPosVecs.v[3].y - aCornerPosVecs.v[2].y;
    f32 e_z = aCornerPosVecs.v[3].z - aCornerPosVecs.v[2].z;
    f32 c_x = centerPosVec.x - aCornerPosVecs.v[3].x;
    f32 c_y = centerPosVec.y - aCornerPosVecs.v[3].y;
    f32 c_z = centerPosVec.z - aCornerPosVecs.v[3].z;
    aCornerNormalVecs.v[1].x = triNormal.x;
    aCornerNormalVecs.v[1].y = triNormal.y;
    aCornerNormalVecs.v[1].z = triNormal.z;
    avgNormalVec.x += triNormal.x;
    avgNormalVec.y += triNormal.y;
    avgNormalVec.z += triNormal.z;
    edgeVec.x = e_x;
    edgeVec.y = e_y;
    edgeVec.z = e_z;
    centerMinusCornerVec.x = c_x;
    centerMinusCornerVec.y = c_y;
    centerMinusCornerVec.z = c_z;
    triNormal.x = (e_y * c_z) - (e_z * c_y);
    triNormal.y = (e_z * c_x) - (e_x * c_z);
    triNormal.z = (e_x * c_y) - (e_y * c_x);
    vec3_normalize((rdVector3 *) (&triNormal));
  }
  {
    f32 e_x = aCornerPosVecs.v[0].x - aCornerPosVecs.v[3].x;
    f32 e_y = aCornerPosVecs.v[0].y - aCornerPosVecs.v[3].y;
    f32 e_z = aCornerPosVecs.v[0].z - aCornerPosVecs.v[3].z;
    f32 c_x = centerPosVec.x - aCornerPosVecs.v[0].x;
    f32 c_y = centerPosVec.y - aCornerPosVecs.v[0].y;
    f32 c_z = centerPosVec.z - aCornerPosVecs.v[0].z;
    aCornerNormalVecs.v[2].x = triNormal.x;
    aCornerNormalVecs.v[2].y = triNormal.y;
    aCornerNormalVecs.v[2].z = triNormal.z;
    avgNormalVec.x += triNormal.x;
    avgNormalVec.y += triNormal.y;
    avgNormalVec.z += triNormal.z;
    edgeVec.x = e_x;
    edgeVec.y = e_y;
    edgeVec.z = e_z;
    centerMinusCornerVec.x = c_x;
    centerMinusCornerVec.y = c_y;
    centerMinusCornerVec.z = c_z;
    triNormal.x = (e_y * c_z) - (e_z * c_y);
    triNormal.y = (e_z * c_x) - (e_x * c_z);
    triNormal.z = (e_x * c_y) - (e_y * c_x);
    vec3_normalize((rdVector3 *) (&triNormal));
  }
  aCornerNormalVecs.v[3].x = triNormal.x;
  aCornerNormalVecs.v[3].y = triNormal.y;
  aCornerNormalVecs.v[3].z = triNormal.z;
  avgNormalVec.x += triNormal.x;
  avgNormalVec.y += triNormal.y;
  avgNormalVec.z += triNormal.z;
  vec3_normalize((rdVector3 *) (&avgNormalVec));
  aux88_attach_table_lazy_alloc(((u32 *)&pThing->aux88U.aux88));
  s2 = sithThing_GetThingJointIndex(pThing, 0xA);
  s3 = sithThing_GetThingJointIndex(pThing, 9);
  {
    f32 nx = pThing->orient.rvec.x;
    f32 ny = pThing->orient.lvec.x;
    f32 nz = pThing->orient.uvec.x;
    t = -(((nx * (avgNormalVec.x - def_plane_org_x.x)) + (ny * (avgNormalVec.y - def_plane_org_x.y))) + (nz * (avgNormalVec.z - def_plane_org_x.z)));
    rightAxis.x = nx;
    rightAxis.y = ny;
    rightAxis.z = nz;
    projectedAvgNormalVec.x = avgNormalVec.x + (nx * t);
    projectedAvgNormalVec.y = avgNormalVec.y + (ny * t);
    projectedAvgNormalVec.z = avgNormalVec.z + (nz * t);
    vec3_normalize((rdVector3 *) (&projectedAvgNormalVec));
  }
  {
    crossNormalVec.x = (projectedAvgNormalVec.y * rightAxis.z) - (projectedAvgNormalVec.z * rightAxis.y);
    crossNormalVec.y = (projectedAvgNormalVec.z * rightAxis.x) - (projectedAvgNormalVec.x * rightAxis.z);
    crossNormalVec.z = (projectedAvgNormalVec.x * rightAxis.y) - (projectedAvgNormalVec.y * rightAxis.x);
    t2 = ((rightAxis.x * (aCornerNormalVecs.v[0].x - def_plane_org_x.x)) + (rightAxis.y * (aCornerNormalVecs.v[0].y - def_plane_org_x.y))) + (rightAxis.z * (aCornerNormalVecs.v[0].z - def_plane_org_x.z));
    t = -t2;
    projectedCornerNormalVec.x = aCornerNormalVecs.v[0].x + (rightAxis.x * t);
    projectedCornerNormalVec.y = aCornerNormalVecs.v[0].y + (rightAxis.y * t);
    projectedCornerNormalVec.z = aCornerNormalVecs.v[0].z + (rightAxis.z * t);
    vec3_normalize((rdVector3 *) (&projectedCornerNormalVec));
  }
  {
    f32 deg = math_scalar_util(((projectedCornerNormalVec.x * crossNormalVec.x) + (projectedCornerNormalVec.y * crossNormalVec.y)) + (projectedCornerNormalVec.z * crossNormalVec.z)) * F5_RAD2DEG_F;
    if (s2 != (-1))
    {
      F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[s2].x = deg * sithPhysics_raftJointTiltScale;
    }
  }
  {
    {
      f32 dx, dy, dz;
      px_g = aCornerNormalVecs.v[2].x;
      dx = px_g - def_plane_org_x.x;
      nx_g = rightAxis.x;
      py_g = aCornerNormalVecs.v[2].y;
      dy = py_g - def_plane_org_x.y;
      ny_g = rightAxis.y;
      pz_g = aCornerNormalVecs.v[2].z;
      dz = pz_g - def_plane_org_x.z;
      nz_g = rightAxis.z;
      t = (nx_g * dx) + (ny_g * dy);
      t2 = t + (nz_g * dz);
      t2 = -t2;
      nx_g = nx_g * t2;
      ny_g = ny_g * t2;
      px_g = px_g + nx_g;
      nz_g = nz_g * t2;
      py_g = py_g + ny_g;
      pz_g = pz_g + nz_g;
      projectedCornerNormalVec.x = px_g;
      projectedCornerNormalVec.y = py_g;
      projectedCornerNormalVec.z = pz_g;
    }
    vec3_normalize((rdVector3 *) (&projectedCornerNormalVec));
  }
  {
    f32 deg = math_scalar_util(((projectedCornerNormalVec.x * crossNormalVec.x) + (projectedCornerNormalVec.y * crossNormalVec.y)) + (projectedCornerNormalVec.z * crossNormalVec.z)) * F5_RAD2DEG_F;
    if (s3 != (-1))
    {
      F5_PTR(rdVector3, pThing->quetz_v1_or_vec3_array_ptr)[s3].x = deg * sithPhysics_raftJointTiltScale;
    }
  }
  sithPhysics_SetThingLook(pThing, &avgNormalVec, s7->maxReverse * frame_dt);
  if (pThing->flags3U.flags3 & SITH_PF_USEANGULARTHRUST)
  {
    if (((s7->angularVelocity.x != z) || (s7->angularVelocity.y != z)) || (s7->angularVelocity.z != z))
    {
      sithPhysics_ApplyDrag(((rdVector3 *)&s7->angularVelocity), s7->speedScale + 0.4f, 0.0f, frame_dt);
    }
    if (waterNormalStatus >= 3)
    {
      s7->angularVelocity.x = (s7->angularVelocity.x < (-s7->maxRotationVelocity)) ? (-s7->maxRotationVelocity) : ((s7->maxRotationVelocity < s7->angularVelocity.x) ? (s7->maxRotationVelocity) : (s7->angularVelocity.x));
      s7->angularVelocity.y = (s7->angularVelocity.y < (-s7->maxRotationVelocity)) ? (-s7->maxRotationVelocity) : ((s7->maxRotationVelocity < s7->angularVelocity.y) ? (s7->maxRotationVelocity) : (s7->angularVelocity.y));
      s7->angularVelocity.z = (s7->angularVelocity.z < (-s7->maxRotationVelocity)) ? (-s7->maxRotationVelocity) : ((s7->maxRotationVelocity < s7->angularVelocity.z) ? (s7->maxRotationVelocity) : (s7->angularVelocity.z));
    }
    s7->angularVelocity.y += s7->rotThrust.y * frame_dt;
    s7->angularVelocity.x = ((s7->angularVelocity.x < 0.0f) ? ((-s7->angularVelocity.x) > 0.00001f) : (s7->angularVelocity.x > 0.00001f)) ? (s7->angularVelocity.x) : (0.0f);
    s7->angularVelocity.y = ((s7->angularVelocity.y < 0.0f) ? ((-s7->angularVelocity.y) > 0.00001f) : (s7->angularVelocity.y > 0.00001f)) ? (s7->angularVelocity.y) : (0.0f);
    s7->angularVelocity.z = ((s7->angularVelocity.z < 0.0f) ? ((-s7->angularVelocity.z) > 0.00001f) : (s7->angularVelocity.z > 0.00001f)) ? (s7->angularVelocity.z) : (0.0f);
  }
  if (s7->angularVelocity.y != 0.0f)
  {
    rightAxis.x = s7->angularVelocity.x * frame_dt;
    rightAxis.y = s7->angularVelocity.y * frame_dt;
    rightAxis.z = s7->angularVelocity.z * frame_dt;
    rs3d_forward_then_zero_trio(&rotMtx, &rightAxis);
    sithCollision_RotateThing(pThing, &rotMtx);
    matrix34_orthonormalize(&pThing->orient.rvec.x);
  }
  {
    f32 clamped;
    if (dragScaleFloat < 0.25f)
    {
      clamped = 0.25f;
    }
    else
      if (1.0f < dragScaleFloat)
    {
      clamped = 1.0f;
    }
    else
    {
      clamped = dragScaleFloat;
    }
    dragScaleFloat = clamped;
  }
  if ((((s7->velocity.x != 0.0f) || (s7->velocity.y != 0.0f)) || (s7->velocity.z != 0.0f)) && (s7->speedScale != 0.0f))
  {
    if (s7->flagsU.flags_u & 0x8000)
    {
      s7->flagsU.flags_u &= ~0x8000;
    }
    else
      if (((((s7->thrust.x == 0.0f) && (s7->thrust.y == 0.0f)) && (s7->thrust.z == 0.0f)) && (!((*F5_PTR(u16, pThing->inSector.pInSector)) & 8))) && (0.8f < dragScaleFloat))
    {
      sithPhysics_ApplyDrag(((rdVector3 *)&s7->velocity), s7->speedScale * dragScaleFloat, s7->staticDrag * dragScaleFloat, frame_dt);
    }
    else
    {
      sithPhysics_ApplyDrag(((rdVector3 *)&s7->velocity), s7->speedScale * dragScaleFloat, 0.0f, frame_dt);
    }
  }
  if (s7->flagsU.flags_u & 2)
  {
    if (((s7->thrust.x != 0.0f) || (s7->thrust.y != 0.0f)) || (s7->thrust.z != 0.0f))
    {
      if (waterNormalStatus >= 3)
      {
        f32 s = frame_dt * dragScaleFloat;
        raftZeroVec.x = s7->thrust.x * s;
        raftZeroVec.y = s7->thrust.y * s;
        raftZeroVec.z = s7->thrust.z * s;
        raftZeroVec.x = ((raftZeroVec.x < 0.0f) ? ((-raftZeroVec.x) > 0.00001f) : (raftZeroVec.x > 0.00001f)) ? (raftZeroVec.x) : (0.0f);
        raftZeroVec.y = ((raftZeroVec.y < 0.0f) ? ((-raftZeroVec.y) > 0.00001f) : (raftZeroVec.y > 0.00001f)) ? (raftZeroVec.y) : (0.0f);
        raftZeroVec.z = ((raftZeroVec.z < 0.0f) ? ((-raftZeroVec.z) > 0.00001f) : (raftZeroVec.z > 0.00001f)) ? (raftZeroVec.z) : (0.0f);
        if (((raftZeroVec.x != 0.0f) || (raftZeroVec.y != 0.0f)) || (raftZeroVec.z != 0.0f))
        {
          math_scalar_util_5(&pThing->orient.rvec.x, &raftZeroVec, &raftZeroVec);
        }
      }
    }
  }
  if (surfaceDot < 1.0f)
  {
    f32 bx = (surfNormalVec.y * def_plane_nrm_x.z) - (surfNormalVec.z * def_plane_nrm_x.y);
    f32 by = (surfNormalVec.z * def_plane_nrm_x.x) - (surfNormalVec.x * def_plane_nrm_x.z);
    f32 bz = (surfNormalVec.x * def_plane_nrm_x.y) - (surfNormalVec.y * def_plane_nrm_x.x);
    f32 s;
    crossNormalVec.x = bx;
    crossNormalVec.y = by;
    crossNormalVec.z = bz;
    projectedCornerNormalVec.x = (surfNormalVec.y * bz) - (surfNormalVec.z * by);
    projectedCornerNormalVec.y = (surfNormalVec.z * bx) - (surfNormalVec.x * bz);
    projectedCornerNormalVec.z = (surfNormalVec.x * by) - (surfNormalVec.y * bx);
    vec3_normalize((rdVector3 *) (&projectedCornerNormalVec));
    s = ((1.0f - surfaceDot) * 0.3f) * frame_dt;
    raftZeroVec.x += projectedCornerNormalVec.x * s;
    raftZeroVec.y += projectedCornerNormalVec.y * s;
    raftZeroVec.z += projectedCornerNormalVec.z * s;
  }
  sithPhysics_GetWaterThrust(pThing, &surfNormalVec, &raftZeroVec);
  s7->velocity.x += raftZeroVec.x;
  s7->velocity.y += raftZeroVec.y;
  s7->velocity.z += raftZeroVec.z;
  pz_g = pThing->orient.rvec.z;
  projectedAvgNormalVec.x = pz_g;
  projectedAvgNormalVec.y = pThing->orient.lvec.z;
  projectedAvgNormalVec.z = pThing->orient.uvec.z;
  if (aCornerStatus.v[0] == 0)
  {
    f32 dot;
    t = (pz_g * (aWaterNormalVecs.v[0].x - def_plane_org_x.x)) + (projectedAvgNormalVec.y * (aWaterNormalVecs.v[0].y - def_plane_org_x.y));
    t2 = t + (projectedAvgNormalVec.z * (aWaterNormalVecs.v[0].z - def_plane_org_x.z));
    t2 = -t2;
    crossNormalVec.x = aWaterNormalVecs.v[0].x + (pz_g * t2);
    crossNormalVec.y = aWaterNormalVecs.v[0].y + (projectedAvgNormalVec.y * t2);
    crossNormalVec.z = aWaterNormalVecs.v[0].z + (projectedAvgNormalVec.z * t2);
    vec3_normalize((rdVector3 *) (&crossNormalVec));
    dot = ((crossNormalVec.x * s7->velocity.x) + (crossNormalVec.y * s7->velocity.y)) + (crossNormalVec.z * s7->velocity.z);
    if (dot < 0.0f)
    {
      f32 push;
      dot *= sithPhysics_raftWallBounceScale;
      push = -dot;
      s7->velocity.x += crossNormalVec.x * push;
      s7->velocity.y += crossNormalVec.y * push;
      s7->velocity.z += crossNormalVec.z * push;
    }
  }
  if (aCornerStatus.v[1] == 0)
  {
    f32 dot;
    {
      f32 dx, dy, dz;
      px_g = aWaterNormalVecs.v[1].x;
      dx = px_g - def_plane_org_x.x;
      org_g = &def_plane_org_x;
      py_g = aWaterNormalVecs.v[1].y;
      dy = py_g - org_g->y;
      nx_g = projectedAvgNormalVec.x;
      ny_g = projectedAvgNormalVec.y;
      pz_g = aWaterNormalVecs.v[1].z;
      dz = pz_g - org_g->z;
      nz_g = projectedAvgNormalVec.z;
      t = (nx_g * dx) + (ny_g * dy);
      t2 = t + (nz_g * dz);
      t2 = -t2;
      nx_g = nx_g * t2;
      ny_g = ny_g * t2;
      px_g = px_g + nx_g;
      nz_g = nz_g * t2;
      py_g = py_g + ny_g;
      pz_g = pz_g + nz_g;
      crossNormalVec.x = px_g;
      crossNormalVec.y = py_g;
      crossNormalVec.z = pz_g;
    }
    vec3_normalize((rdVector3 *) (&crossNormalVec));
    dot = ((crossNormalVec.x * s7->velocity.x) + (crossNormalVec.y * s7->velocity.y)) + (crossNormalVec.z * s7->velocity.z);
    if (dot < 0.0f)
    {
      f32 push;
      dot *= sithPhysics_raftWallBounceScale;
      push = -dot;
      s7->velocity.x += crossNormalVec.x * push;
      s7->velocity.y += crossNormalVec.y * push;
      s7->velocity.z += crossNormalVec.z * push;
    }
  }
  if (aCornerStatus.v[2] == 0)
  {
    f32 dot;
    {
      f32 dx, dy, dz;
      px_g = aWaterNormalVecs.v[2].x;
      dx = px_g - def_plane_org_x.x;
      org_g = &def_plane_org_x;
      py_g = aWaterNormalVecs.v[2].y;
      dy = py_g - org_g->y;
      nx_g = projectedAvgNormalVec.x;
      ny_g = projectedAvgNormalVec.y;
      pz_g = aWaterNormalVecs.v[2].z;
      dz = pz_g - org_g->z;
      nz_g = projectedAvgNormalVec.z;
      t = (nx_g * dx) + (ny_g * dy);
      t2 = t + (nz_g * dz);
      t2 = -t2;
      nx_g = nx_g * t2;
      ny_g = ny_g * t2;
      px_g = px_g + nx_g;
      nz_g = nz_g * t2;
      py_g = py_g + ny_g;
      pz_g = pz_g + nz_g;
      crossNormalVec.x = px_g;
      crossNormalVec.y = py_g;
      crossNormalVec.z = pz_g;
    }
    vec3_normalize((rdVector3 *) (&crossNormalVec));
    dot = ((crossNormalVec.x * s7->velocity.x) + (crossNormalVec.y * s7->velocity.y)) + (crossNormalVec.z * s7->velocity.z);
    if (dot < 0.0f)
    {
      f32 push;
      dot *= sithPhysics_raftWallBounceScale;
      push = -dot;
      s7->velocity.x += crossNormalVec.x * push;
      s7->velocity.y += crossNormalVec.y * push;
      s7->velocity.z += crossNormalVec.z * push;
    }
  }
  if (aCornerStatus.v[3] == 0)
  {
    f32 dot;
    {
      f32 dx, dy, dz;
      px_g = aWaterNormalVecs.v[3].x;
      dx = px_g - def_plane_org_x.x;
      org_g = &def_plane_org_x;
      py_g = aWaterNormalVecs.v[3].y;
      dy = py_g - org_g->y;
      nx_g = projectedAvgNormalVec.x;
      ny_g = projectedAvgNormalVec.y;
      pz_g = aWaterNormalVecs.v[3].z;
      dz = pz_g - org_g->z;
      nz_g = projectedAvgNormalVec.z;
      t = (nx_g * dx) + (ny_g * dy);
      t2 = t + (nz_g * dz);
      t2 = -t2;
      nx_g = nx_g * t2;
      ny_g = ny_g * t2;
      px_g = px_g + nx_g;
      nz_g = nz_g * t2;
      py_g = py_g + ny_g;
      pz_g = pz_g + nz_g;
      crossNormalVec.x = px_g;
      crossNormalVec.y = py_g;
      crossNormalVec.z = pz_g;
    }
    vec3_normalize((rdVector3 *) (&crossNormalVec));
    dot = ((crossNormalVec.x * s7->velocity.x) + (crossNormalVec.y * s7->velocity.y)) + (crossNormalVec.z * s7->velocity.z);
    if (dot < 0.0f)
    {
      f32 push;
      dot *= sithPhysics_raftWallBounceScale;
      push = -dot;
      s7->velocity.x += crossNormalVec.x * push;
      s7->velocity.y += crossNormalVec.y * push;
      s7->velocity.z += crossNormalVec.z * push;
    }
  }
  {
    f32 t;
    f32 num = (surfNormalVec.x * (s7->velocity.x - def_plane_org_x.x)) + (surfNormalVec.y * (s7->velocity.y - def_plane_org_x.y));
    f32 oz = def_plane_org_x.z;
    num += surfNormalVec.z * (s7->velocity.z - oz);
    t = -(num / (((surfNormalVec.x * def_plane_nrm_x.x) + (surfNormalVec.y * def_plane_nrm_x.y)) + (surfNormalVec.z * def_plane_nrm_x.z)));
    crossNormalVec.x = s7->velocity.x + (def_plane_nrm_x.x * t);
    crossNormalVec.y = s7->velocity.y + (def_plane_nrm_x.y * t);
    crossNormalVec.z = s7->velocity.z + (def_plane_nrm_x.z * t);
    vec3_normalize((rdVector3 *) (&crossNormalVec));
    crossNormalVec.x *= vec3_length(((rdVector3 *)&s7->velocity));
    crossNormalVec.y *= vec3_length(((rdVector3 *)&s7->velocity));
    crossNormalVec.z *= vec3_length(((rdVector3 *)&s7->velocity));
    s7->velocity.x = crossNormalVec.x;
    s7->velocity.y = crossNormalVec.y;
    s7->velocity.z = crossNormalVec.z;
  }
  if (((s7->velocity.x != 0.0f) || (s7->velocity.y != 0.0f)) || (s7->velocity.z != 0.0f))
  {
    f32 dot = ((s7->velocity.x * surfNormalVec.x) + (s7->velocity.y * surfNormalVec.y)) + (s7->velocity.z * surfNormalVec.z);
    dot = ((dot < 0.0f) ? ((-dot) > 0.00001f) : (dot > 0.00001f)) ? (dot) : (0.0f);
    if (dot < 0.0f)
    {
      f32 neg_dot = -dot;
      s7->velocity.x = s7->velocity.x + (surfNormalVec.x * neg_dot);
      s7->velocity.y += surfNormalVec.y * neg_dot;
      s7->velocity.z += surfNormalVec.z * neg_dot;
    }
  }
  s7->velocity.x = ((s7->velocity.x < 0.0f) ? ((-s7->velocity.x) > 0.00001f) : (s7->velocity.x > 0.00001f)) ? (s7->velocity.x) : (0.0f);
  s7->velocity.y = ((s7->velocity.y < 0.0f) ? ((-s7->velocity.y) > 0.00001f) : (s7->velocity.y > 0.00001f)) ? (s7->velocity.y) : (0.0f);
  s7->velocity.z = ((s7->velocity.z < 0.0f) ? ((-s7->velocity.z) > 0.00001f) : (s7->velocity.z > 0.00001f)) ? (s7->velocity.z) : (0.0f);
  if (((s7->velocity.x != 0.0f) || (s7->velocity.y != 0.0f)) || (s7->velocity.z != 0.0f))
  {
    s7->disp.x = s7->velocity.x * frame_dt;
    s7->disp.y = s7->velocity.y * frame_dt;
    s7->disp.z = s7->velocity.z * frame_dt;
  }
  heightAboveSurfFloat -= sithPhysics_GetThingHeight(pThing);
  heightAboveSurfFloat = ((heightAboveSurfFloat < 0.0f) ? ((-heightAboveSurfFloat) > 0.00001f) : (heightAboveSurfFloat > 0.00001f)) ? (heightAboveSurfFloat) : (0.0f);
  if (heightAboveSurfFloat != 0.0f)
  {
    f32 max_step = frame_dt * 0.05f;
    f32 clamped = (heightAboveSurfFloat < (-max_step)) ? (-max_step) : ((max_step < heightAboveSurfFloat) ? (max_step) : (heightAboveSurfFloat));
    heightAboveSurfFloat = clamped;
    {
      f32 neg_v = -clamped;
      s7->disp.x += surfNormalVec.x * neg_v;
      s7->disp.y += surfNormalVec.y * neg_v;
      s7->disp.z += surfNormalVec.z * neg_v;
    }
  }
}
/* --- member 19: sithVehicleControls_UpdateRaftPaddleSoundFx --- */


void sithVehicleControls_UpdateRaftPaddleSoundFx(SithThing *pThing)
{
  SithVec3Padded forwardVecCheck;
  SithVec3Padded velocityNorm;
  SithVec3Padded forwardVec;
  s32 bPlayForwardSound = 1;
  f32 dotThreshold;
  f32 velocityLen;
  forwardVec.x = pThing->orient.rvec.y;
  forwardVec.y = pThing->orient.lvec.y;
  forwardVec.z = pThing->orient.uvec.y;
  if ((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT))
  {
    forwardVecCheck.x = forwardVec.x;
    forwardVecCheck.y = forwardVec.y;
    forwardVecCheck.z = forwardVec.z;
  }
  else
  {
    forwardVecCheck.x = -forwardVec.x;
    forwardVecCheck.y = -forwardVec.y;
    forwardVecCheck.z = -forwardVec.z;
  }
  velocityLen = math_scalar_util_2(&velocityNorm, &pThing->physVelX);
  if ((((velocityNorm.x * forwardVec.x) + (velocityNorm.y * forwardVec.y)) + (velocityNorm.z * forwardVec.z)) >= 0.0f)
  {
    dotThreshold = 0.175f;
  }
  else
  {
    dotThreshold = 0.1f;
  }
  if ((velocityLen > dotThreshold) && ((((velocityNorm.x * forwardVecCheck.x) + (velocityNorm.y * forwardVecCheck.y)) + (velocityNorm.z * forwardVecCheck.z)) > dotThreshold))
  {
    bPlayForwardSound = 0;
  }
  if (sithVehicleControls_paddleSide > 0)
  {
    if (bPlayForwardSound != 0)
    {
      sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_LWALKWATER);
    }
    else
    {
      sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_LWALKPUDDLE);
    }
  }
  else
    if (bPlayForwardSound != 0)
  {
    sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_RWALKWATER);
  }
  else
  {
    sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_RWALKPUDDLE);
  }
  sithVehicleControls_paddleSide = -sithVehicleControls_paddleSide;
}

/* --- member 20: sithVehicleControls_SearchWallSurface --- */


void sithVehicleControls_SearchWallSurface(SithThing *pThing, SithRaftWallProbeResult *pSearch, f32 moveDist)
{
  SithCollSlot *slot;
  pSearch->pSurface = (u32)0;
  sithCollision_SearchForCollisions(pThing->inSector.sectorIndex, pThing, &pThing->pos.x, &pSearch->dir.x, moveDist, 0.001f, 2);
  slot = sithCollision_PopStack();
  if (slot != NULL)
  {
    if (F5_BE_U32_B0_MASK(*(u32 *)slot, 0x06U) == F5_BE_U32_B0_CONST(0x06U))
    {
      SithSurfRec *ht = ((SithSurfRec *)slot->pSurfaceCollided);
      if (!(ht->flags & SITH_SURFACE_ISFLOOR))
      {
        WpCtx *ctx = F5_PTR_GET(wp_ctx_ptr, WpCtx);
        u32 idx = ht->norm_idx & SITH_SURF_NRM_IDX_MASK;
        SithWpNorm *tbl = F5_PTR(SithWpNorm, ctx->normals);
        SithWpNorm *tri = &tbl[idx];
        SithVec3Padded faceNormalVec;
        faceNormalVec.x = ((f32) (&tbl[idx])->x) * 6.1035156e-05f;
        faceNormalVec.y = ((f32) (&tbl[idx])->y) * 6.1035156e-05f;
        faceNormalVec.z = ((f32) (&tbl[idx])->z) * 6.1035156e-05f;
        if (faceNormalVec.z <= 0.04f)
        {
          f32 dot = ((faceNormalVec.x * pSearch->dir.x) + (faceNormalVec.y * pSearch->dir.y)) + (faceNormalVec.z * pSearch->dir.z);
          if (dot < (-0.906f))
          {
            pSearch->dot = dot;
            pSearch->pSurface = (u32)(ht);
            pSearch->distance = slot->distance;
            pSearch->faceNormal.x = faceNormalVec.x;
            pSearch->faceNormal.y = faceNormalVec.y;
            pSearch->faceNormal.z = faceNormalVec.z;
          }
        }
      }
    }
  }
  rs3d_draw_slot_idx--;
}
/* --- member 21: sithVehicleControls_FindRaftExitSurfacePos --- */
/* MATCHING TIER-1 C FUNCTION: sithVehicleControls_FindRaftExitSurfacePos @ 0x410827fc (1808 B, profile=gcc295_fpfix_o2_r4k_asn64) */


u32 sithVehicleControls_FindRaftExitSurfacePos(u8 *actor, f32 scalar_arg_2, f32 *arg_base_3, f32 *arg_base_4)
{
  SithRaftWallProbeResult probes[7];
  SithVec3Padded vecBuf0;
  SithVec3Padded vecBuf1;
  SithVec3Padded vecBuf2;
  SithVec3Padded vecBuf3;
  SithVec3Padded vecBuf4;
  SithVec3Padded vecBuf5;
  SithVec3Padded vecBuf6;
  int attemptIdxWord;
  s32 result;
  result = 8;
  if ((((SithThing *)actor)->orient.uvec.z) < sithVehicleControls_raftExitMinUpZ)
  {
    return result;
  }
  {
    s32 flag_2;
    s32 best_idx;
    vecBuf0.x = (((SithThing *)actor)->orient.rvec.y);
    vecBuf0.y = (((SithThing *)actor)->orient.lvec.y);
    vecBuf0.z = (((SithThing *)actor)->orient.uvec.y);
    vecBuf1.x = (((SithThing *)actor)->orient.rvec.x);
    vecBuf1.y = (((SithThing *)actor)->orient.lvec.x);
    vecBuf1.z = (((SithThing *)actor)->orient.uvec.x);
    *((s32 *) (&probes[6].dir.z)) = 0;
    probes[6].dir.x = vecBuf0.x;
    probes[6].dir.y = vecBuf0.y;
    vec3_normalize(&probes[6].dir);
    sithVehicleControls_SearchWallSurface(actor, &probes[6], scalar_arg_2);
    *((s32 *) (&probes[2].dir.z)) = 0;
    probes[2].dir.x = (-vecBuf1.x) + vecBuf0.x;
    probes[2].dir.y = (-vecBuf1.y) + vecBuf0.y;
    vec3_normalize(&probes[2].dir);
    sithVehicleControls_SearchWallSurface(actor, &probes[2], scalar_arg_2);
    *((s32 *) (&probes[3].dir.z)) = 0;
    probes[3].dir.x = vecBuf1.x + vecBuf0.x;
    probes[3].dir.y = vecBuf1.y + vecBuf0.y;
    vec3_normalize(&probes[3].dir);
    sithVehicleControls_SearchWallSurface(actor, &probes[3], scalar_arg_2);
    *((s32 *) (&probes[0].dir.z)) = 0;
    probes[0].dir.x = -vecBuf1.x;
    probes[0].dir.y = -vecBuf1.y;
    vec3_normalize(&probes[0].dir);
    sithVehicleControls_SearchWallSurface(actor, &probes[0], scalar_arg_2);
    *((s32 *) (&probes[1].dir.z)) = 0;
    probes[1].dir.x = vecBuf1.x;
    probes[1].dir.y = vecBuf1.y;
    vec3_normalize(&probes[1].dir);
    sithVehicleControls_SearchWallSurface(actor, &probes[1], scalar_arg_2);
    {
      f32 ax = -vecBuf1.x;
      f32 bx = -vecBuf0.x;
      f32 ay = -vecBuf1.y;
      f32 by = -vecBuf0.y;
      *((s32 *) (&probes[4].dir.z)) = 0;
      probes[4].dir.x = ax + bx;
      probes[4].dir.y = ay + by;
    }
    vec3_normalize(&probes[4].dir);
    sithVehicleControls_SearchWallSurface(actor, &probes[4], scalar_arg_2);
    flag_2 = 0;
    {
      f32 bx = -vecBuf0.x;
      f32 by = -vecBuf0.y;
      *((s32 *) (&probes[5].dir.z)) = 0;
      probes[5].dir.x = vecBuf1.x + bx;
      probes[5].dir.y = vecBuf1.y + by;
    }
    vec3_normalize(&probes[5].dir);
    sithVehicleControls_SearchWallSurface(actor, &probes[5], scalar_arg_2);
    attemptIdxWord = 0;
    while (1)
    {
      f32 best_dist;
      s32 i;
      s32 sec;
      best_idx = -1;
      best_dist = 1.0f;
      for (i = 0; i < 7; i++)
      {
        if ((probes[i].pSurface != 0) && (((f64) (best_dist - probes[i].dot)) > 0.1))
        {
          best_idx = i;
          best_dist = probes[i].dot;
        }
      }

      if (best_idx == (-1))
      {
        break;
      }
      {
        f32 h = sithPhysics_GetThingHeight(actor);
        f32 r = sithVehicleControls_raftExitProbeRadius;
        f32 dz = ((-h) + r) + 0.06f;
        f32 eps = 0.001f;
        vecBuf4.x = (((SithThing *)actor)->pos.x);
        vecBuf4.y = (((SithThing *)actor)->pos.y);
        vecBuf4.z = (((SithThing *)actor)->pos.z) + dz;
        sec = sithCollision_FindSectorAtThing((((SithThing *)actor)->inSector.sectorIndex), (u8 *)&((SithThing *)actor)->pos, &vecBuf4, eps);
        if (sec != 0)
        {
          f32 d = scalar_arg_2 + 0.05f;
          s32 sec2;
          vecBuf5.x = -probes[best_idx].faceNormal.x;
          vecBuf5.y = -probes[best_idx].faceNormal.y;
          vecBuf5.z = -probes[best_idx].faceNormal.z;
          vecBuf3.x = vecBuf4.x + (vecBuf5.x * d);
          vecBuf3.y = vecBuf4.y + (vecBuf5.y * d);
          vecBuf3.z = vecBuf4.z + (vecBuf5.z * d);
          sec2 = sithCollision_FindSectorAtThing(sec, &vecBuf4, &vecBuf3, sithVehicleControls_raftExitProbeRadius);
          if (sec2 != 0)
          {
            u32 *slot;
            vecBuf2.x = -def_plane_nrm_x.x;
            vecBuf2.y = -def_plane_nrm_x.y;
            vecBuf2.z = -def_plane_nrm_x.z;
            sithCollision_SearchForCollisions(sec2, actor, &vecBuf3, &vecBuf2, sithVehicleControls_raftExitProbeRadius + 0.03f, eps, 2);
            while ((slot = (u32 *) sithCollision_PopStack()) != 0)
            {
              if ((slot[0] & 0x6000000) == 0x6000000)
              {
                slot = (u32 *) slot[4];
                if ((slot != 0) && ((slot[0] & 1) != 0))
                {
                  WpCtx *ctx = F5_PTR_GET(wp_ctx_ptr, WpCtx);
                  u32 idx = ((SithSurfRec *)slot)->norm_idx & SITH_SURF_NRM_IDX_MASK;
                  u32 base = (u32)ctx->normals;
                  WpVertS16 *nrm = F5_PTR(WpVertS16, (idx * sizeof(WpVertS16)) + base);
                  f32 sc = 6.1035156e-05f;
                  vecBuf6.x = ((f32) nrm->x) * sc;
                  vecBuf6.y = ((f32) nrm->y) * sc;
                  vecBuf6.z = ((f32) nrm->z) * sc;
                  if (vecBuf6.z >= sithVehicleControls_raftExitMinFloorNormalZ)
                  {
                    flag_2 = 1;
                    break;
                  }
                }
              }
            }

            rs3d_draw_slot_idx--;
          }
        }
      }
      if (flag_2)
      {
        break;
      }
      probes[best_idx].pSurface = 0;
    }

    if (flag_2)
    {
      f32 dot;
      u32 cnt;
      u16 *walk;
      f32 sc;
      dot = ((probes[best_idx].faceNormal.x * vecBuf1.x) + (probes[best_idx].faceNormal.y * vecBuf1.y)) + (probes[best_idx].faceNormal.z * vecBuf1.z);
      result = 0;
      if (dot <= 0.0f)
      {
        result = 1;
      }
      arg_base_4[0] = probes[best_idx].faceNormal.x;
      arg_base_4[1] = probes[best_idx].faceNormal.y;
      arg_base_4[2] = probes[best_idx].faceNormal.z;
      arg_base_3[2] = 0.0f;
      arg_base_3[1] = 0.0f;
      arg_base_3[0] = 0.0f;
      cnt = attemptIdxWord;
      walk = link_word_tile_cell_lookup(probes[best_idx].pSurface);
      {
        u16 w;
        do
        {
          u32 idx;
          w = walk[cnt];
          idx = w & 0x7FFF;
          arg_base_3[0] += ((f32) F5_PTR(WpVertS16, ((WorldCtx *)world_ptr)->fx_vec3s)[idx].x) * F5_INV_FX8_F;
          arg_base_3[1] += ((f32) F5_PTR(WpVertS16, ((WorldCtx *)world_ptr)->fx_vec3s)[idx].y) * F5_INV_FX8_F;
          arg_base_3[2] += ((f32) F5_PTR(WpVertS16, ((WorldCtx *)world_ptr)->fx_vec3s)[idx].z) * F5_INV_FX8_F;
          cnt++;
        }
        while ((w & 0x8000) == 0);
      }
      arg_base_3[0] *= 1.0f / ((f32) cnt);
      arg_base_3[1] *= 1.0f / ((f32) cnt);
      arg_base_3[2] *= 1.0f / ((f32) cnt);
      arg_base_3[0] += arg_base_4[0] * 0.05f;
      arg_base_3[1] += arg_base_4[1] * 0.05f;
      arg_base_3[2] += arg_base_4[2] * 0.05f;
    }
  }
  return result;
}

/* --- member 22: sithVehicleControls_PlayPuppetMode --- */

void sithVehicleControls_PlayPuppetMode(s32 pActorAddr, s32 puppetMode)
{
  SithActorSub *pActorSub104;
  pActorSub104 = (SithActorSub *)&F5_PTR(SithThing, pActorAddr)->flags2U;
  sithPuppet_PlayMode(pActorAddr, puppetMode, (s32) sithVehicleControls_PuppetCallback, 0.0f);
  if (!(puppetMode == 1))
  {
    pActorSub104->puppetModeFlag = 1;
  }
  else
  {
    pActorSub104->puppetModeFlag = 0;
  }
  g_sithVehicleControls_raftRowingActive = 0;
}

/* --- member 23: sithPhysics_AdvanceAlongTrackSegment --- */

void sithPhysics_AdvanceAlongTrackSegment(s32 unusedSender, void *pTrackSegmentRec, f32 *pRemainingAdvanceFloat, s32 unusedSenderArg3, void *pOutputPosFloats, f32 advanceScaleFloat) {
    f32 remainingAdvanceBeforeStepFloat;
    f32 segmentRemainingAfterLenFloat;
    f32 scaledRemainingAdvanceFloat;

    scaledRemainingAdvanceFloat = advanceScaleFloat * *pRemainingAdvanceFloat;
    segmentRemainingAfterLenFloat = scaledRemainingAdvanceFloat - ((SithTrackSegmentSolver *)pTrackSegmentRec)->distToFront;
#ifdef PC_PORT
    /* N64 fixed-30Hz MIPS stepping never lands a stopped cart past a track seam; on PC guard
     * divide-by-zero when advanceScaleFloat == 0 and segLen < 0 so dt cannot become inf/NaN. */
    if (segmentRemainingAfterLenFloat <= 0.0f || !(scaledRemainingAdvanceFloat > 0.0f)) {
#else
    if (segmentRemainingAfterLenFloat <= 0.0f) {
#endif
        ((rdVector3 *)pOutputPosFloats)->x = (f32) (((SithTrackSegmentSolver *)pTrackSegmentRec)->mid0.x + (((SithTrackSegmentSolver *)pTrackSegmentRec)->dir.x * segmentRemainingAfterLenFloat));
        ((rdVector3 *)pOutputPosFloats)->y = (f32) (((SithTrackSegmentSolver *)pTrackSegmentRec)->mid0.y + (((SithTrackSegmentSolver *)pTrackSegmentRec)->dir.y * segmentRemainingAfterLenFloat));
        ((rdVector3 *)pOutputPosFloats)->z = (f32) (((SithTrackSegmentSolver *)pTrackSegmentRec)->mid0.z + (((SithTrackSegmentSolver *)pTrackSegmentRec)->dir.z * segmentRemainingAfterLenFloat));
        *pRemainingAdvanceFloat = 0.0f;
        return;
    }
    ((rdVector3 *)pOutputPosFloats)->x = (f32) ((SithTrackSegmentSolver *)pTrackSegmentRec)->mid0.x;
    ((rdVector3 *)pOutputPosFloats)->y = (f32) ((SithTrackSegmentSolver *)pTrackSegmentRec)->mid0.y;
    ((rdVector3 *)pOutputPosFloats)->z = (f32) ((SithTrackSegmentSolver *)pTrackSegmentRec)->mid0.z;
    remainingAdvanceBeforeStepFloat = *pRemainingAdvanceFloat;
    *pRemainingAdvanceFloat = remainingAdvanceBeforeStepFloat - ((((SithTrackSegmentSolver *)pTrackSegmentRec)->distToFront / scaledRemainingAdvanceFloat) * remainingAdvanceBeforeStepFloat);
}
