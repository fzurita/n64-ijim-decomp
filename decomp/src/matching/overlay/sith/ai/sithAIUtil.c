/* MATCHING TIER-1 GROUP TU (31 fns): sithAIUtil_AISetMode + sithAIUtil_AIClearMode + sithAIUtil_UpdateTargetSight + sithAIUtil_UpdateGoalSight + sithAIUtil_GetDistanceToTarget + sithAIUtil_GetDistanceToTargetPos + sithAIUtil_AIFire + sithAIUtil_CanWalk_ExplicitSector + sithAIUtil_MakeRandPoint + sithAIUtil_RetryMakeRandPoint + sithAIUtil_CheckPathToPos + sithAIUtil_SweepMoveToPathPos + sithAIUtil_IsLineOfFireClear + sithAIUtil_AIGetMovePos + sithAIUtil_GetXYHeadingVector + sithAIUtil_GetXYZHeadingVector + sithAIUtil_IsThingMoving + sithAIUtil_CanSeeTarget + sithAIUtil_CheckPathToPoint + sithAIUtil_MakeRoamPos + sithAIUtil_MakePathPos + sithAIUtil_CanWalk + sithAIUtil_CanWalk_return_tail + sithAIUtil_RandomRotate + sithAIUtil_ApplyForce + sithAIUtil_ApplyForce_return_tail + sithAIUtil_AIPauseMove + sithAIUtil_AIPlaySoundMode + sithAIUtil_AIPlaySoundMode_return_tail + sithAIUtil_SetWeaponFireFlags + sithAIUtil_SetWeaponFireFlags_return_tail
   union 0x4103a9a0..0x4103e958 (16312 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "sith_ai_types.h"
#include "f5_ovl_types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): sithAIUtil_AISetMode --- */

extern f32 def_plane_org_x[];
extern void sithActor_SetHeadPYR(void *, void *);

extern void sithAIUtil_ClearAIWaypoint(SithAIControlBlock *arg0);
extern u32 sithTime_curFrame;
extern f32 gate_thresh_f;
extern s32 sithWeapon_HasWeaponSelected();
extern f32 sithWeapon_GetWeaponCollideSize(s32);
extern void * sithTemplate_CacheLoadByIndex();
extern void math_scalar_util_5(u8 *, u8 *, u8 *);
extern s32 sithAIUtil_GetDistanceToTarget(SithThing *pViewer, rdVector3 *pStartPosVec, SithThing *pTarget, f32 fovFloat, f32 sightDistFloat, f32 collisionSizeWord, rdVector3 *pToTargetVec, f32 *pOutDistFloat);
extern s32 sithAIUtil_CanSeeTarget(SithAIControlBlock *pLocal, SithThing *pTarget, f32 distance);
extern s32 sithAIUtil_GetDistanceToTargetPos(SithThing *gate_ctx, f32 *src_pos, f32 *target_pos, f32 band_f, f32 max_dist, f32 unused_a5, f32 *delta_vec, f32 *gap_len);
extern f32 vec3_normalize();
extern u8 sithCollision_bFoundHit;
extern u32 sithCollision_FindSectorAtThing(s32, void *, void *, f32);
extern s32 sithCollision_CanMoveToPos(s32, void *, void *, f32);
extern f32 math_scalar_util_2(SithVec3Padded *, SithVec3Padded *);
extern s32 rand_next();
extern void sithAI_EmitEvent();
extern void sithAIMove_AIStop(SithAIControlBlock *);
extern void sithAIMove_StartQuetzStrike(F5_PTR_CELL(SithThing) *);
extern void sithAIUtil_RandomRotate(float *jitter_vec,float jitter_scale);
extern void sithCog_SendMessageEx(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sithCog_ThingSendMessageEx(SithThing *, s32, s32, s32, u32, s32, s32);
extern void sithPuppet_PlayForceMoveMode(SithThing *, s32, s32, f32);
#ifdef PC_PORT
/* On MIPS O32, arg 9 (f32 secDeltaTime) passes on the stack as 0x00000000 matching s32;
 * on Linux x86-64 SysV it passes in XMM1, so declaring s32 leaves XMM1 uninitialized. */
extern s32 sithWeapon_AIFireProjectile(SithThing *, SithAiWeaponInfo *, SithVec3Padded *, u8 *, s32, s32, f32, s32, f32);
#else
extern s32 sithWeapon_AIFireProjectile(SithThing *, SithAiWeaponInfo *, SithVec3Padded *, u8 *, s32, s32, f32, s32, s32);
#endif
extern s32 sithWeapon_IsAiming(SithThing *);
extern s32 sithWeapon_IsMountingWeapon(SithThing *);
extern s32 sithSoundClass_PlayModeRandom();
extern SithAiWeaponInfo *sithInventory_GetType(s32);
extern f32 sith_ai_util_ai_float_table[];
extern f32 sith_thing_scale_combat_float_table_first[];
extern u8 g_engine_game_state;
extern f32 def_plane_nrm_x[3];
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u32 world_ptr;
extern s32 rs3d_draw_slot_idx;
extern f32 sithPhysics_GetThingHeight(SithThing *);
extern f32 sithCollision_SearchForCollisions(s32, void *, s32, void *, f32, f32, s32);
extern void * sithCollision_PopStack();
extern void xform_euler_wrap_pair(SithVec3Padded *, SithVec3Padded *);
extern void xform_euler_wrap_trio();
extern s32 sithAIUtil_AIGetMovePos();
extern u32 sithAIUtil_mkPointCurFlags;
extern u32 sithAIUtil_pMkPointCurLocal;
extern rdVector3 sithAIUtil_randPointPYR;
extern rdVector3 sithAIUtil_randPointDir;
extern rdVector3 sithAIUtil_randPointLastDir;
extern void sithAIMove_StopAIMovement(s32 arg0);
extern void sithAIMove_AISetLookPosEyeLevel(void *arg0, f32 *arg1);
extern s32 sithAIMove_AISetMoveTargetPos(void *arg0, s32 arg1, f32 arg2);
extern u32 sithAI_apControlBlocks[];
extern s16 sithAI_lastUsedAIIndex;
extern f32 frame_dt;
extern void sithPhysics_ApplyForce();
extern s32 sithAI_HasInstinct();

void sithAIUtil_AISetMode(void *pLocal, u32 mode) {
    switch (mode) {
    case SITHAI_MODE_MOVING:
        ((SithAIControlBlock *)pLocal)->modeU.mode |= SITHAI_MODE_MOVING;
        ((SithAIControlBlock *)pLocal)->submodeU.submode |= 0x4000U;
        break;
    case SITHAI_MODE_SEARCHING:
        {
        u32 mode_bits = ((SithAIControlBlock *)pLocal)->modeU.mode | SITHAI_MODE_SEARCHING;
        mode_bits &= ~0x80200U;
        mode_bits &= ~0x4002U;
        mode_bits &= ~0x1000400U;
        mode_bits &= ~0x10000800U;
        mode_bits &= ~0x140U;
        ((SithAIControlBlock *)pLocal)->modeU.mode = mode_bits;
        sithActor_SetHeadPYR(F5_PTR(void, ((SithAIControlBlock *)pLocal)->pOwner), &def_plane_org_x);
        return;
    }
    case SITHAI_MODE_ATTACKING:
        {
        u32 mode_bits = ((SithAIControlBlock *)pLocal)->modeU.mode | (SITHAI_MODE_ATTACKING | SITHAI_MODE_ACTIVE);
        mode_bits &= ~0x80004U;
        mode_bits &= ~0x10000800U;
        mode_bits &= ~0x140U;
        ((SithAIControlBlock *)pLocal)->modeU.mode = mode_bits;
        break;
    }
    case SITHAI_MODE_HUNTING:
        {
        u32 mode_bits = ((SithAIControlBlock *)pLocal)->modeU.mode | mode;
        mode_bits &= ~0x10000800U;
        mode_bits &= ~0x140U;
        mode_bits &= ~0x1000U;
        ((SithAIControlBlock *)pLocal)->modeU.mode = mode_bits;
        break;
    }
    case SITHAI_MODE_FLEEINGTOWAYPOINT:
        {
        u32 mode_bits = ((SithAIControlBlock *)pLocal)->modeU.mode | SITHAI_MODE_FLEEING;
        mode_bits |= mode;
        mode_bits &= ~4U;
        mode_bits &= ~0x80200U;
        mode_bits &= ~0x4002U;
        mode_bits &= ~0x1000400U;
        mode_bits &= ~0x140U;
        mode_bits &= ~0x1000U;
        mode_bits &= ~0x800000U;
        ((SithAIControlBlock *)pLocal)->modeU.mode = mode_bits;
        break;
    }
    case SITHAI_MODE_FLEEING:
        {
        u32 mode_bits = ((SithAIControlBlock *)pLocal)->modeU.mode | SITHAI_MODE_FLEEING;
        mode_bits &= ~4U;
        mode_bits &= ~0x80200U;
        mode_bits &= ~0x4002U;
        mode_bits &= ~0x1000400U;
        mode_bits &= ~0x140U;
        mode_bits &= ~0x1000U;
        ((SithAIControlBlock *)pLocal)->modeU.mode = mode_bits;
        ((SithAIControlBlock *)pLocal)->submodeU.submode &= ~1U;
        break;
    }
    case SITHAI_MODE_BLOCK:
        {
        u32 mode_bits = ((SithAIControlBlock *)pLocal)->modeU.mode | (SITHAI_MODE_SEARCHING | SITHAI_MODE_NOCHECKFORCLIFF | SITHAI_MODE_BLOCK);
        mode_bits &= ~0x80200U;
        mode_bits &= ~0x4002U;
        mode_bits &= ~0x1000400U;
        ((SithAIControlBlock *)pLocal)->modeU.mode = mode_bits;
        break;
    }
    case SITHAI_MODE_WALLCRAWLING:
        ((SithAIControlBlock *)pLocal)->modeU.mode |= mode;
        ((SithAIControlBlock *)pLocal)->submodeU.submode |= SITHAI_SUBMODE_LOOK_AT_MOVEPOS;
        break;
    }
}

/* --- member 1: sithAIUtil_AIClearMode --- */


void sithAIUtil_AIClearMode(SithAIControlBlock *pLocal, u32 clearModeWord) {
    switch (clearModeWord) {
    case SITHAI_MODE_MOVING:
        pLocal->modeU.mode &= ~SITHAI_MODE_MOVING;
        pLocal->modeU.mode &= ~SITHAI_MODE_DODGING;
        pLocal->submodeU.submode &= ~0x3;
        pLocal->submodeU.submode &= ~0x4004;
        pLocal->submodeU.submode &= ~0x18;
        break;
    case SITHAI_MODE_TURNING:
        pLocal->modeU.mode &= ~SITHAI_MODE_TURNING;
        pLocal->modeU.mode &= ~SITHAI_MODE_LOOKING;
        pLocal->submodeU.submode &= ~SITHAI_SUBMODE_WAIT_ALIGN;
        break;
    case SITHAI_MODE_TRAVERSEWPNTS:
        pLocal->modeU.mode &= ~SITHAI_MODE_TRAVERSEWPNTS;
        pLocal->modeU.mode &= ~SITHAI_MODE_HUNTING;
        pLocal->modeU.mode &= ~SITHAI_MODE_FLEEINGTOWAYPOINT;
        pLocal->submodeU.submode &= ~SITHAI_SUBMODE_SEMICONTINUOUSWPNTMOTION;
        sithAIUtil_ClearAIWaypoint(pLocal);
        break;
    case SITHAI_MODE_HUNTING:
        pLocal->modeU.mode &= ~SITHAI_MODE_HUNTING;
        if (!(pLocal->submodeU.submode & SITHAI_SUBMODE_CONTINUOUSWPNTMOTION)) {
            pLocal->modeU.mode &= ~SITHAI_MODE_TRAVERSEWPNTS;
            pLocal->modeU.mode &= ~SITHAI_MODE_FLEEINGTOWAYPOINT;
            pLocal->submodeU.submode &= ~SITHAI_SUBMODE_SEMICONTINUOUSWPNTMOTION;
            sithAIUtil_ClearAIWaypoint(pLocal);
        }
        break;
    case SITHAI_MODE_WALLCRAWLING:
        pLocal->modeU.mode &= ~SITHAI_MODE_WALLCRAWLING;
        pLocal->submodeU.submode &= ~SITHAI_SUBMODE_LOOK_AT_MOVEPOS;
        break;
    }
}

/* --- member 2: sithAIUtil_UpdateTargetSight --- */


void sithAIUtil_UpdateTargetSight(u8 *pLocal, u32 sightFlagsWord) {
    SithVec3Padded targetPosVec;
    u32 f20C;
    u8 *obj;
    f32 valF;
    u8 *bytePtr;

    f20C = ((SithAIControlBlock *)pLocal)->targetSightState;
    valF = 0.0f;
    obj = (u8 *)((SithAIControlBlock *)pLocal)->pOwner;
    if ((sightFlagsWord & 0x32) == 0 && ((SithAIControlBlock *)pLocal)->lastSightFrame == sithTime_curFrame) {
        return;
    }
    ((SithAIControlBlock *)pLocal)->lastSightFrame = sithTime_curFrame;
    if (sithWeapon_HasWeaponSelected(obj) != 0) {
        valF = sithWeapon_GetWeaponCollideSize(((SithThing *)obj)->curWeaponID);
    } else {
        if ((u16)((SithThing *)obj)->slotId != 0) {
            SithThing *ent = (SithThing *)sithTemplate_CacheLoadByIndex((u16)((SithThing *)obj)->slotId - 1);
#ifdef PC_PORT
            /* On N64 a NULL template pointer silently reads RDRAM physical 0; on x86-64 it faults. */
            if (ent != NULL) {
                valF = (f32)ent->movesizeU.movesize * (1.0f / 4096.0f);
            }
#else
            valF = (f32)ent->movesizeU.movesize * (1.0f / 4096.0f);
#endif
        }
    }
    math_scalar_util_5(obj + 0x40, obj + 0x140, pLocal + 0x220);
    *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[0] += ((SithThing *)obj)->pos.x;
    *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[4] += ((SithThing *)obj)->pos.y;
    *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[8] += ((SithThing *)obj)->pos.z;
    targetPosVec.x = *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[0];
    targetPosVec.y = *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[4];
    targetPosVec.z = *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[8];
    if (((SithAIControlBlock *)pLocal)->submodeU.submode & SITHAI_SUBMODE_FIREADDEYEOFFSET) {
        if (((SithThing *)obj)->eyeOffset.x != 0.0f || ((SithThing *)obj)->eyeOffset.y != 0.0f || ((SithThing *)obj)->eyeOffset.z != 0.0f) {
            targetPosVec.z += ((SithThing *)obj)->eyeOffset.z * 0.5f;
        }
    }
    ((SithAIControlBlock *)pLocal)->modeU.mode &= ~SITHAI_MODE_TARGETVISIBLE;
    bytePtr = (u8 *)((SithAIControlBlock *)pLocal)->pTargetThing;
    if (bytePtr != 0) {
        u32 res;
        if (!(((SithThing *)((SithAIControlBlock *)pLocal)->pOwner)->flags2U.flags2 & SITH_AF_SEEINVISIBLE)) {
            u8 b4 = bytePtr[4];
            if ((b4 == 2 || b4 == 10) && (((SithThing *)bytePtr)->flags2U.flags2 & SITH_AF_INVISIBLE)) {
                f20C = 3;
            }
            if (((SithThing *)((SithAIControlBlock *)pLocal)->pOwner)->flags2U.flags2 & SITH_AF_BLIND) {
                f20C = 3;
            }
        }
        ((SithAIControlBlock *)pLocal)->lastSightPos.x = ((SithThing *)bytePtr)->pos.x;
        ((SithAIControlBlock *)pLocal)->lastSightPos.y = ((SithThing *)bytePtr)->pos.y;
        ((SithAIControlBlock *)pLocal)->lastSightPos.z = ((SithThing *)bytePtr)->pos.z;
        res = sithAIUtil_GetDistanceToTarget(obj, &targetPosVec, bytePtr, F5_PTR(SithAIClass, ((SithAIControlBlock *)pLocal)->ai_class_or_instinct_recs_ptr)->heardDistance,
            F5_PTR(SithAIClass, ((SithAIControlBlock *)pLocal)->ai_class_or_instinct_recs_ptr)->maxStep, valF, pLocal + 0x1FC, pLocal + 0x208);
        ((SithAIControlBlock *)pLocal)->targetSightState = res;
        if (res == 0) {
            if (f20C != 0) {
                if (sithAIUtil_CanSeeTarget(pLocal, bytePtr, ((SithAIControlBlock *)pLocal)->distance) == 0) {
                    ((SithAIControlBlock *)pLocal)->targetSightState = 3;
                    return;
                }
            }
            ((SithAIControlBlock *)pLocal)->combatLookPos.x = ((SithThing *)bytePtr)->pos.x;
            ((SithAIControlBlock *)pLocal)->combatLookPos.y = ((SithThing *)bytePtr)->pos.y;
            ((SithAIControlBlock *)pLocal)->combatLookPos.z = ((SithThing *)bytePtr)->pos.z;
            ((SithAIControlBlock *)pLocal)->msecAttackStart = (u32)gate_thresh_f;
            ((SithAIControlBlock *)pLocal)->modeU.mode |= SITHAI_MODE_TARGETVISIBLE;
        }
    } else {
        u32 res = sithAIUtil_GetDistanceToTargetPos(obj, &targetPosVec, pLocal + 0x1EC, F5_PTR(SithAIClass, ((SithAIControlBlock *)pLocal)->ai_class_or_instinct_recs_ptr)->heardDistance,
            F5_PTR(SithAIClass, ((SithAIControlBlock *)pLocal)->ai_class_or_instinct_recs_ptr)->maxStep, valF, pLocal + 0x1FC, pLocal + 0x208);
        ((SithAIControlBlock *)pLocal)->targetSightState = res;
        if (res == 0) {
            ((SithAIControlBlock *)pLocal)->combatLookPos.x = ((SithAIControlBlock *)pLocal)->lastSightPos.x;
            ((SithAIControlBlock *)pLocal)->combatLookPos.y = ((SithAIControlBlock *)pLocal)->lastSightPos.y;
            ((SithAIControlBlock *)pLocal)->combatLookPos.z = ((SithAIControlBlock *)pLocal)->lastSightPos.z;
            ((SithAIControlBlock *)pLocal)->msecAttackStart = (u32)gate_thresh_f;
            ((SithAIControlBlock *)pLocal)->modeU.mode |= SITHAI_MODE_TARGETVISIBLE;
        }
    }
    if (((SithAIControlBlock *)pLocal)->submodeU.submode & SITHAI_SUBMODE_FIREADDEYEOFFSET) {
        if (((SithThing *)obj)->eyeOffset.x != 0.0f || ((SithThing *)obj)->eyeOffset.y != 0.0f || ((SithThing *)obj)->eyeOffset.z != 0.0f) {
            ((SithAIControlBlock *)pLocal)->toTarget.x = ((SithAIControlBlock *)pLocal)->lastSightPos.x - *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[0];
            ((SithAIControlBlock *)pLocal)->toTarget.y = ((SithAIControlBlock *)pLocal)->lastSightPos.y - *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[4];
            ((SithAIControlBlock *)pLocal)->toTarget.z = ((SithAIControlBlock *)pLocal)->lastSightPos.z - *(f32 *)&((SithAIControlBlock *)pLocal)->weaponFirePos[8];
            if (bytePtr != 0) {
                ((SithAIControlBlock *)pLocal)->distance = vec3_normalize(pLocal + 0x1FC) - (f32)(((SithThing *)bytePtr)->collide_size_q12) * (1.0f / 4096.0f);
            } else {
                ((SithAIControlBlock *)pLocal)->distance = vec3_normalize(pLocal + 0x1FC);
            }
            ((SithAIControlBlock *)pLocal)->distance = (((SithAIControlBlock *)pLocal)->distance > 0.0f) ? ((SithAIControlBlock *)pLocal)->distance : 0.0f;
        }
    }
}
/* --- member 3: sithAIUtil_UpdateGoalSight --- */
void sithAIUtil_UpdateGoalSight(void *pLocal) {
    s32 sightResult;
    s32 sightResult2;
    s32 curSightState;
    u8 goalThingTypeByte;
    void *pOwner;
    void *pTargetThing;

    curSightState = ((SithAIControlBlock *)pLocal)->targetSightState2;
    pOwner = (void *)((SithAIControlBlock *)pLocal)->pOwner;
    if (((SithAIControlBlock *)pLocal)->goalFrameStamp != sithTime_curFrame) {
        pTargetThing = (void *)((SithAIControlBlock *)pLocal)->pGoalThing;
        ((SithAIControlBlock *)pLocal)->goalFrameStamp = sithTime_curFrame;
        if (pTargetThing != NULL) {
            if (!(((SithThing *)pOwner)->flags2U.flags2 & SITH_AF_SEEINVISIBLE)) {
                goalThingTypeByte = ((SithThing *)pTargetThing)->type;
                if ((goalThingTypeByte == 2 || goalThingTypeByte == 0xA) && (((SithThing *)pTargetThing)->flags2U.flags2 & SITH_AF_INVISIBLE)) {
                    curSightState = 3;
                }
                if (((SithThing *)pOwner)->flags2U.flags2 & SITH_AF_BLIND) {
                    curSightState = 3;
                }
            }
            sightResult = sithAIUtil_GetDistanceToTarget(pOwner, &((SithThing *)pOwner)->pos, pTargetThing, -1.0f, F5_PTR(SithAIClass, ((SithAIControlBlock *)pLocal)->ai_class_or_instinct_recs_ptr)->maxStep, 0, &((SithAIControlBlock *)pLocal)->targetPos, &((SithAIControlBlock *)pLocal)->targetDistance);
            ((SithAIControlBlock *)pLocal)->targetSightState2 = sightResult;
            if (sightResult == 0) {
                if (curSightState != 0 && sithAIUtil_CanSeeTarget(pLocal, pTargetThing, ((SithAIControlBlock *)pLocal)->targetDistance) == 0) {
                    ((SithAIControlBlock *)pLocal)->targetSightState2 = 3;
                    return;
                }
                ((SithAIControlBlock *)pLocal)->goalPos.x = ((SithThing *)pTargetThing)->pos.x;
                ((SithAIControlBlock *)pLocal)->goalPos.y = ((SithThing *)pTargetThing)->pos.y;
                ((SithAIControlBlock *)pLocal)->goalPos.z = ((SithThing *)pTargetThing)->pos.z;
            }
        } else {
            ((SithAIControlBlock *)pLocal)->targetPosSnap.x = ((SithAIControlBlock *)pLocal)->movePos.x;
            ((SithAIControlBlock *)pLocal)->targetPosSnap.y = ((SithAIControlBlock *)pLocal)->movePos.y;
            ((SithAIControlBlock *)pLocal)->targetPosSnap.z = ((SithAIControlBlock *)pLocal)->movePos.z;
            sightResult2 = sithAIUtil_GetDistanceToTargetPos(pOwner, &((SithThing *)pOwner)->pos, &((SithAIControlBlock *)pLocal)->targetPosSnap, -1.0f, F5_PTR(SithAIClass, ((SithAIControlBlock *)pLocal)->ai_class_or_instinct_recs_ptr)->maxStep, 0, &((SithAIControlBlock *)pLocal)->targetPos, &((SithAIControlBlock *)pLocal)->targetDistance);
            ((SithAIControlBlock *)pLocal)->targetSightState2 = sightResult2;
            if (sightResult2 == 0) {
                ((SithAIControlBlock *)pLocal)->goalPos.x = ((SithAIControlBlock *)pLocal)->targetPosSnap.x;
                ((SithAIControlBlock *)pLocal)->goalPos.y = ((SithAIControlBlock *)pLocal)->targetPosSnap.y;
                ((SithAIControlBlock *)pLocal)->goalPos.z = ((SithAIControlBlock *)pLocal)->targetPosSnap.z;
            }
        }
    }
}

/* --- member 4: sithAIUtil_GetDistanceToTarget --- */


s32 sithAIUtil_GetDistanceToTarget(SithThing *pViewer, rdVector3 *pStartPosVec, SithThing *pTarget, f32 fovFloat, f32 sightDistFloat, f32 collisionSizeWord, rdVector3 *pToTargetVec, f32 *pOutDistFloat)
{
  SithVec3Padded vecBuf0;
  SithVec3Padded vecBuf1;
  f32 len;
  pToTargetVec->x = pTarget->pos.x - pStartPosVec->x;
  pToTargetVec->y = pTarget->pos.y - pStartPosVec->y;
  pToTargetVec->z = pTarget->pos.z - pStartPosVec->z;
  *pOutDistFloat = vec3_normalize(pToTargetVec) - (((f32) pTarget->collide_size_q12) * F5_INV_FX12_F);
  *pOutDistFloat = (*pOutDistFloat > 0.0f) ? *pOutDistFloat : 0.0f;
  if (!(pViewer->flags2U.flags2 & SITH_AF_SEEINVISIBLE))
  {
    if ((pTarget->type == SITH_THING_ACTOR) || (pTarget->type == SITH_THING_PLAYER))
    {
      if (pTarget->flags2U.flags2 & SITH_AF_INVISIBLE)
      {
        return 3;
      }
    }
    if (pViewer->flags2U.flags2 & SITH_AF_BLIND)
    {
      return 3;
    }
  }
  if (!(pViewer->flagsU.flags & SITH_TF_SUBMERGED))
  {
    if (pTarget->flagsU.flags & SITH_TF_SUBMERGED)
    {
      if ((pTarget->state_5 != SITH_MT_PHYSICS) || (!(pTarget->flags3U.flags3 & SITH_PF_ONWATERSURFACE)))
      {
        return 3;
      }
    }
  }
  if (pViewer->flagsU.flags & SITH_TF_SUBMERGED)
  {
    if (!(pTarget->flagsU.flags & SITH_TF_SUBMERGED))
    {
      return 3;
    }
  }
  if (sightDistFloat < (*pOutDistFloat))
  {
    return 1;
  }
  if (fovFloat > (-1.0f))
  {
    f32 d1;
    f32 d2;
    vecBuf0.x = pViewer->orient.rvec.y;
    vecBuf0.y = pViewer->orient.lvec.y;
    vecBuf0.z = pViewer->orient.uvec.y;
    vecBuf1.x = pViewer->orient.rvec.x;
    vecBuf1.y = pViewer->orient.lvec.x;
    vecBuf1.z = pViewer->orient.uvec.x;
    d2 = ((pToTargetVec->x * vecBuf0.x) + (pToTargetVec->y * vecBuf0.y)) + (pToTargetVec->z * vecBuf0.z);
    d1 = ((pToTargetVec->x * vecBuf1.x) + (pToTargetVec->y * vecBuf1.y)) + (pToTargetVec->z * vecBuf1.z);
    if (d1 < 0.0f)
    {
      d1 = -d1;
    }
    if (fovFloat >= 0.0f)
    {
      if (d2 < 0.0f)
      {
        return 2;
      }
      if (d1 > (1.0f - fovFloat))
      {
        return 2;
      }
    }
    if ((fovFloat < 0.0f) & (d2 < 0.0f))
    {
      if (d1 < (fovFloat + 1.0f))
      {
        return 2;
      }
    }
  }
  if (pViewer->flags2U.flags2 & SITH_AF_SEEINVISIBLE)
  {
    return 0;
  }
  {
    s32 cmd;
    if ((pViewer->pos.x != pStartPosVec->x) || (pViewer->pos.y != pStartPosVec->y) || (pViewer->pos.z != pStartPosVec->z))
    {
      cmd = sithCollision_FindSectorAtThing(pViewer->inSector.sectorIndex, ((rdVector3 *)&pViewer->pos), pStartPosVec, 0.0f);
    }
    else
    {
      cmd = pViewer->inSector.sectorIndex;
    }
    if (sithCollision_bFoundHit == 0)
    {
      if (sithCollision_CanMoveToPos(cmd, pStartPosVec, &pTarget->pos, 0.0f) != 0)
      {
        return 0;
      }
    }
  }
  return 3;
}
/* --- member 5: sithAIUtil_GetDistanceToTargetPos --- */
s32 sithAIUtil_GetDistanceToTargetPos(SithThing *gate_ctx, f32 *src_pos, f32 *target_pos, f32 band_f, f32 max_dist, f32 unused_a5, f32 *delta_vec, f32 *gap_len)
{
  SithVec3Padded vecBuf0;
  SithVec3Padded vecBuf1;
  f32 len_f;
  u32 flag_word;
  s32 cell;
  delta_vec[0] = target_pos[0] - src_pos[0];
  delta_vec[1] = target_pos[1] - src_pos[1];
  delta_vec[2] = target_pos[2] - src_pos[2];
  {
    f32 d = vec3_normalize(delta_vec);
    *gap_len = d;
    if (max_dist < d)
    {
      return 1;
    }
  }
  if ((-1.0f) < band_f)
  {
    f32 proj_y;
    vecBuf0.x = ((f32 (*)[3])&gate_ctx->orient)[0][1];
    vecBuf0.y = ((f32 (*)[3])&gate_ctx->orient)[1][1];
    vecBuf0.z = ((f32 (*)[3])&gate_ctx->orient)[2][1];
    vecBuf1.x = ((f32 (*)[3])&gate_ctx->orient)[0][0];
    vecBuf1.y = ((f32 (*)[3])&gate_ctx->orient)[1][0];
    vecBuf1.z = ((f32 (*)[3])&gate_ctx->orient)[2][0];
    proj_y = ((delta_vec[0] * vecBuf0.x) + (delta_vec[1] * vecBuf0.y)) + (delta_vec[2] * vecBuf0.z);
    len_f = ((delta_vec[0] * vecBuf1.x) + (delta_vec[1] * vecBuf1.y)) + (delta_vec[2] * vecBuf1.z);
    if (len_f < 0.0f)
    {
      len_f = -len_f;
    }
    if (0.0f <= band_f)
    {
      if (proj_y < 0.0f)
      {
        return 2;
      }
      if ((1.0f - band_f) < len_f)
      {
        return 2;
      }
    }
    if ((band_f < 0.0f) & (proj_y < 0.0f))
    {
      if (len_f < (band_f + 1.0f))
      {
        return 2;
      }
    }
  }
  flag_word = gate_ctx->flags2U.flags2;
  if ((flag_word & 0x1000) != 0)
  {
    return 0;
  }
  if (((gate_ctx->pos.x != src_pos[0]) || (gate_ctx->pos.y != src_pos[1])) || (gate_ctx->pos.z != src_pos[2]))
  {
    cell = sithCollision_FindSectorAtThing(gate_ctx->inSector.sectorIndex, ((f32 *)&gate_ctx->pos), src_pos, 0);
  }
  else
  {
    cell = gate_ctx->inSector.sectorIndex;
  }
  if (((src_pos[0] != target_pos[0]) || (src_pos[1] != target_pos[1])) || (src_pos[2] != target_pos[2]))
  {
    s32 los = sithCollision_CanMoveToPos(cell, src_pos, target_pos, 0);
    if (los != 0)
    {
      return 0;
    }
    else
      if (band_f)
    {
      return 3;
    }
    else
    {
      return 3;
    }
  }
  return 0;
}

/* --- member 6: sithAIUtil_AIFire --- */


s32 sithAIUtil_AIFire(SithAIControlBlock *pLocal, f32 minDist, f32 maxDist, f32 fireDot, f32 aimError, s32 weaponNum, u32 fireFlags, s32 burstCount) {
    SithVec3Padded targetDir;
    SithVec3Padded predictVec;
    SithVec3Padded ownerLVec;
    s32 lobFactor;
    SithThing *thing;
    SithAiWeaponInfo *itemInfo;
    f32 valF;
    f32 valF2;
    s32 fp = 0;
    s32 val = 0;

    thing = F5_PTR(SithThing, pLocal->pOwner);
    lobFactor = 0;
    valF2 = 1.0f;

    if (!(thing->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING))) {
        if (F5_PTR(SithThing, pLocal->pTargetThing) == 0) {
            return 0;
        }
        if ((*F5_PTR(u16, thing->inSector.pInSector) & 2) && (thing->flags2U.flags2 & SITH_AF_NOUNDERWATERFIRE)) {
            return 0;
        }

        sithAI_EmitEvent(pLocal, 0x10000, fireFlags);
        if (((u16)thing->slotId) != 0) {
            itemInfo = sithTemplate_CacheLoadByIndex(((u16)thing->slotId) - 1);
        } else {
            itemInfo = 0;
        }

        {
            s32 b171 = thing->curWeaponID;
            if (itemInfo == 0) {
                if ((u32)b171 < 0x13U) {
                    goto out_20000;
                }
                if ((u32)b171 >= 0x19U) {
                    goto out_20000;
                }
                valF = 5.0f;
            } else {
                valF = itemInfo->projSpeed;
            }
        }

        sithAIUtil_UpdateTargetSight(pLocal, fireFlags);
        targetDir.x = pLocal->toTarget.x;
        targetDir.y = pLocal->toTarget.y;
        targetDir.z = pLocal->toTarget.z;

        if (!(fireFlags & 8)) {
            if (gate_thresh_f < (f32)pLocal->msecFireWaitTime) {
                goto out_20000;
            }
            if (pLocal->targetSightState != 0) {
                goto out_20000;
            }
            if (!(minDist <= pLocal->distance && pLocal->distance <= maxDist)) {
                goto out_20000;
            }
            if (!(pLocal->submodeU.submode & SITHAI_SUBMODE_SKIPCHECKFIREFOV)) {
                ownerLVec.x = thing->orient.rvec.y;
                ownerLVec.y = thing->orient.lvec.y;
                ownerLVec.z = thing->orient.uvec.y;
                if (targetDir.x * ownerLVec.x + targetDir.y * ownerLVec.y + targetDir.z * ownerLVec.z < fireDot) {
                    goto out_20000;
                }
            }
            if (fireFlags & 0x40) {
                val = 0x41;
            } else if (fireFlags & 0x80) {
                val = 0x42;
            } else if (fireFlags & 0x100) {
                val = 0x43;
            } else if (fireFlags & 0x200) {
                val = 0x44;
            }
            if (fireFlags & 0x400) {
                sithAIMove_AIStop(pLocal);
            }
        }

        if (weaponNum >= 0) {
            pLocal->fireDot = fireDot;
            pLocal->minFireDist = minDist;
            pLocal->maxFireDist = maxDist;
            if (!(fireFlags & 8) && (thing->flags2U.flags2 & SITH_AF_DELAYFIRE)) {
                pLocal->fireFlags = fireFlags | 8;
                pLocal->aimError = aimError;
                pLocal->fireWeaponNum = weaponNum;
                sithPuppet_PlayForceMoveMode(thing, val, 0, 0);
                sithAI_EmitEvent(pLocal, 0x4000, (u32)F5_PTR(SithThing, pLocal->pTargetThing));
                fp = 1;
                goto out_20000;
            }
        }

        if ((fireFlags & 1) && F5_PTR(SithThing, pLocal->pTargetThing)->state_5 == SITH_MT_PHYSICS) {
            if (F5_PTR(SithThing, pLocal->pTargetThing)->physVelX != 0.0f || F5_PTR(SithThing, pLocal->pTargetThing)->physVelY != 0.0f || F5_PTR(SithThing, pLocal->pTargetThing)->physVelZ != 0.0f) {
                f32 x = targetDir.x * valF;
                f32 y = targetDir.y * valF;
                f32 z = targetDir.z * valF;
                predictVec.x = x;
                predictVec.y = y;
                predictVec.z = z;
                predictVec.x += F5_PTR(SithThing, pLocal->pTargetThing)->physVelX;
                predictVec.y += F5_PTR(SithThing, pLocal->pTargetThing)->physVelY;
                predictVec.z += F5_PTR(SithThing, pLocal->pTargetThing)->physVelZ;
                vec3_normalize(&predictVec);
                if (predictVec.x * targetDir.x + predictVec.y * targetDir.y + predictVec.z * targetDir.z > 0.5f) {
                    targetDir.x = predictVec.x;
                    targetDir.y = predictVec.y;
                    targetDir.z = predictVec.z;
                }
            }
        }

        if (fireFlags & 2) {
            predictVec.x = pLocal->toTarget.x * valF;
            predictVec.y = pLocal->toTarget.y * valF;
            predictVec.z = (pLocal->toTarget.z * valF) + (2.0f * ((pLocal->distance / valF) * 0.5f));
            valF2 = math_scalar_util_2(&targetDir, &predictVec) / valF;
            lobFactor = 1;
        }

        {
            f32 thresh = F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->weakupDistance * sith_ai_util_ai_float_table[g_engine_game_state];
            if (aimError != 0.0f && pLocal->distance != 0.0f && thresh < (f32)rand_next() * 0.00003051f) {
                f32 f208 = pLocal->distance;
                if (f208 > 0.5f) {
                    aimError /= ((f208 - 0.5f) * 0.8f) + 1.0f;
                }
                aimError *= sith_thing_scale_combat_float_table_first[g_engine_game_state];
                sithAIUtil_RandomRotate(&targetDir, aimError);
            }
        }

        if (itemInfo != 0) {
            s32 res;
            if (F5_PTR(void, thing->pAttachedThing) != 0 && (F5_PTR(SithThing, thing->pAttachedThing)->attachFlags & SITH_ATTACH_TAIL)) {
                sithAIMove_StartQuetzStrike(pLocal);
            }
            if (weaponNum < 0) {
                weaponNum = 0;
            }
            sithSoundClass_PlayModeRandom(thing, weaponNum + 0x6A);
            thing->weaponVecX = targetDir.x;
            thing->weaponVecY = targetDir.y;
            thing->weaponVecZ = targetDir.z;
#ifdef PC_PORT
            /* Matches f32 arg 9 in sithWeapon_AIFireProjectile (XMM1 on Linux x86-64). */
            res = sithWeapon_AIFireProjectile(thing, itemInfo, &targetDir, pLocal->weaponFirePos, 0, val, valF2, lobFactor, 0.0f);
#else
            res = sithWeapon_AIFireProjectile(thing, itemInfo, &targetDir, pLocal->weaponFirePos, 0, val, valF2, lobFactor, 0);
#endif
            if (res == 0) {
                return 0;
            }
            sithCog_ThingSendMessageEx(thing, res, SITHCOG_MSG_FIRE, (s32)itemInfo->weaponDamage, itemInfo->message_ex_u32, weaponNum, 0);
        } else {
            itemInfo = sithInventory_GetType(thing->curWeaponID);
            if (itemInfo == 0 || F5_PTR(void, itemInfo->pCog) == 0) {
                goto out_20000;
            }
            thing->weaponVecX = targetDir.x - pLocal->toTarget.x;
            thing->weaponVecY = targetDir.y - pLocal->toTarget.y;
            thing->weaponVecZ = targetDir.z - pLocal->toTarget.z;
            if ((sithWeapon_HasWeaponSelected(thing) != 0 && sithWeapon_IsAiming(thing) == 0) || sithWeapon_IsMountingWeapon(thing) != 0) {
                goto out_20000;
            }
            sithCog_SendMessageEx(F5_PTR(void, itemInfo->pCog), SITHCOG_MSG_ACTIVATE, 0, 0, 3, thing->idx, 0, burstCount, 0, 0, 0);
        }

        if (!(fireFlags & 8)) {
            sithAI_EmitEvent(pLocal, 0x4000, (u32)F5_PTR(SithThing, pLocal->pTargetThing));
        }
        fp = 1;
        goto out_20000;
    } else {
        return 0;
    }

out_20000:
    sithAI_EmitEvent(pLocal, 0x20000, fireFlags);
    return fp;
}
/* --- member 7: sithAIUtil_CanWalk_ExplicitSector --- */


s32 sithAIUtil_CanWalk_ExplicitSector(SithAIControlBlock *pLocal, s32 startPosWord, s32 pStartSectorWord, s8 *pbNoCollisionByte) {
    SithVec3Padded surfNormalVec;
    SithVec3Padded vertPosVec;
    SithThing *thing = F5_PTR(SithThing, pLocal->pOwner);
    s32 val;
    SithAiWpDrawSlot *slot;
    f32 dist;
    f32 eps = 0.001f;

    surfNormalVec.x = thing->orient.rvec.z;
    val = 8;
    surfNormalVec.y = thing->orient.lvec.z;
    surfNormalVec.z = thing->orient.uvec.z;
    if (pLocal->modeU.mode & SITHAI_MODE_WALLCRAWLING) {
        surfNormalVec.x = -surfNormalVec.x;
        surfNormalVec.y = -surfNormalVec.y;
        surfNormalVec.z = -surfNormalVec.z;
    } else if (def_plane_nrm_x[0] * surfNormalVec.x + def_plane_nrm_x[1] * surfNormalVec.y + def_plane_nrm_x[2] * surfNormalVec.z > -F5_INV_SQRT2_F) {
        surfNormalVec.x = -def_plane_nrm_x[0];
        surfNormalVec.y = -def_plane_nrm_x[1];
        surfNormalVec.z = -def_plane_nrm_x[2];
    } else {
        surfNormalVec.x = def_plane_nrm_x[0];
        surfNormalVec.y = def_plane_nrm_x[1];
        surfNormalVec.z = def_plane_nrm_x[2];
    }

    dist = sithPhysics_GetThingHeight(thing) + F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->rank;
    sithCollision_SearchForCollisions(pStartSectorWord, thing, startPosWord, &surfNormalVec, dist, eps, 0);

    while ((slot = sithCollision_PopStack()) != 0) {
        if (slot->flags_u8 & 0x60) {
            u16 cflg = F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[slot->idx_u16 & 0xFFF].flags;
            if (cflg & 0x20) {
                val = 0;
                break;
            }
            if (!(*F5_PTR(u16, thing->inSector.pInSector) & 2) && (cflg & 2) && (thing->flagsU.flags & SITH_TF_WATERDESTROYED)) {
                val = 0;
                break;
            }
        }
        if (slot->flags_u8 & 2) {
            u32 tf = F5_PTR(SithAiWpTriRef, slot->pSurface)->flags;
            if ((tf & 8) || (pLocal->allowedSurfaceTypes != 0 ? !(tf & pLocal->allowedSurfaceTypes) : (tf & 0x200000))) {
                val = 0;
                break;
            }
            if (F5_PTR(SithAiWpTriRef, slot->pSurface)->flags & 1) {
                val = 1;
                if ((thing->flags3U.flags3 & SITH_PF_ALIGNUP) && (thing->attachFlags & SITH_ATTACH_SURFACE) && &F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[thing->surfIdxU.surfIdx_s] != F5_PTR(SithAiWpTriRef, slot->pSurface)) {
                    vertPosVec.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithAiWpTriRef, slot->pSurface)->v0 & 0x3FFF].x * 6.103515625e-05f;
                    vertPosVec.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithAiWpTriRef, slot->pSurface)->v0 & 0x3FFF].y * 6.103515625e-05f;
                    vertPosVec.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithAiWpTriRef, slot->pSurface)->v0 & 0x3FFF].z * 6.103515625e-05f;
                    if (vertPosVec.z < 0.788f) {
                        val = 2;
                    }
                }
            } else {
                val = 2;
            }
            if (pbNoCollisionByte != 0) {
                if ((thing->attachFlags & SITH_ATTACH_SURFACE) && &F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[thing->surfIdxU.surfIdx_s] == F5_PTR(SithAiWpTriRef, slot->pSurface)) {
                    *pbNoCollisionByte = 0;
                } else {
                    *pbNoCollisionByte = 1;
                }
            }
            break;
        }
        if (slot->flags_u8 & 1) {
            if (((F5_PTR(sSithAiModelTargetEntry, slot->s_sith_lo_model_ent3_c_ptr)->flags_u16 & 4) && &((SithThing *)((WorldCtx *)world_ptr)->things)[F5_PTR(sSithAiModelTargetEntry, slot->s_sith_lo_model_ent3_c_ptr)->surfIdx & 0xFFF] == thing) ||
                (F5_PTR(SithThing, thing->pAttachedThing) != 0 && (F5_PTR(SithThing, thing->pAttachedThing)->attachFlags & SITH_ATTACH_TAIL)) ||
                (F5_PTR(sSithAiModelTargetEntry, slot->s_sith_lo_model_ent3_c_ptr)->flags_u32 & 0x40) ||
                (F5_PTR(sSithAiModelTargetEntry, slot->s_sith_lo_model_ent3_c_ptr)->flags_u8 & 0xA)) {
                val = 1;
                if (pbNoCollisionByte != 0) {
                    if ((thing->attachFlags & SITH_ATTACH_THINGFACE) && &((SithThing *)((WorldCtx *)world_ptr)->things)[thing->surfIdxU.surfIdx_h & 0xFFF] == F5_PTR(sSithAiModelTargetEntry, slot->s_sith_lo_model_ent3_c_ptr)) {
                        *pbNoCollisionByte = 0;
                    } else {
                        *pbNoCollisionByte = val;
                    }
                }
            } else {
                val = 4;
            }
            break;
        }
    }
    rs3d_draw_slot_idx -= 1;
    return val;
}
/* --- member 8: sithAIUtil_MakeRandPoint --- */


s32 sithAIUtil_MakeRandPoint(SithAIControlBlock *pLocal, rdVector3 *pPos, u32 flagsWord, f32 angleFloat, f32 *pDownCos, rdVector3 *pDir, rdVector3 *pDestPoint) {
    SithVec3Padded randDirVec;
    SithVec3Padded toMovePosVec;
    SithVec3Padded angleEulerVec;
    SithVec3Padded toMovePos;
    s32 bHasRandDir;
    SithThing *thing;
    s32 flags;

    bHasRandDir = 0;
    thing = F5_PTR(SithThing, pLocal->pOwner);
    if (pPos == 0 || pDir == 0 || pDestPoint == 0) {
        return 0;
    }

    flags = flagsWord & 4;
    sithAIUtil_mkPointCurFlags = 0;
    sithAIUtil_pMkPointCurLocal = 0;
    if (flags == 0) {
        pDir->z = 0.0f;
        vec3_normalize(pDir);
    }

    if (flagsWord & 6) {
        f32 pitchAngle = 0.0f;
        f32 yawAngle;
        if (flags != 0) {
            pitchAngle = angleFloat;
        }
        yawAngle = 0.0f;
        if (flagsWord & 2) {
            yawAngle = angleFloat;
        }
        if (flagsWord & 0x4000) {
            if (pitchAngle != 0.0f) {
                pitchAngle *= (f32)rand_next() * 0.00003051f;
            }
            if (yawAngle != 0.0f) {
                yawAngle *= (f32)rand_next() * 0.00003051f;
            }
        }
        angleEulerVec.x = pitchAngle;
        angleEulerVec.y = yawAngle;
        angleEulerVec.z = 0.0f;
        if ((flagsWord & 0x8000) && ((f32)rand_next() * 0.00003051f > 0.5f)) {
            angleEulerVec.x = -angleEulerVec.x;
            angleEulerVec.y = -angleEulerVec.y;
            angleEulerVec.z = -angleEulerVec.z;
        }
        xform_euler_wrap_trio(&randDirVec, pDir, &angleEulerVec);
        bHasRandDir = 1;
    } else if (flagsWord & 1) {
        toMovePos.x = thing->orient.rvec.z;
        toMovePos.y = thing->orient.lvec.z;
        toMovePos.z = thing->orient.uvec.z;
        {
            f32 x = (toMovePos.y * pDir->z) - (toMovePos.z * pDir->y);
            f32 y = (toMovePos.z * pDir->x) - (toMovePos.x * pDir->z);
            f32 z = (toMovePos.x * pDir->y) - (toMovePos.y * pDir->x);
            f32 crossX = x, crossY = y, crossZ = z;
            randDirVec.x = x;
            randDirVec.y = y;
            randDirVec.z = z;
            if (flagsWord & 0x800) {
                if ((crossX * pLocal->moveDirection.x + crossY * pLocal->moveDirection.y + crossZ * pLocal->moveDirection.z) < 0.0f) {
                    randDirVec.x = -crossX;
                    randDirVec.y = -crossY;
                    randDirVec.z = -crossZ;
                }
            } else {
                if ((flagsWord & 0x8000) && ((f32)rand_next() * 0.00003051f > 0.5f)) {
                    randDirVec.x = -randDirVec.x;
                    randDirVec.y = -randDirVec.y;
                    randDirVec.z = -randDirVec.z;
                }
                if (flagsWord & 0x4000) {
                    angleEulerVec.x = 0.0f;
                    angleEulerVec.y = (f32)rand_next() * 0.00003051f * angleFloat;
                    angleEulerVec.z = 0.0f;
                    if ((f32)rand_next() * 0.00003051f > 0.5f) {
                        angleEulerVec.x = -angleEulerVec.x;
                        angleEulerVec.y = -angleEulerVec.y;
                        angleEulerVec.z = -angleEulerVec.z;
                    }
                    xform_euler_wrap_pair(&randDirVec, &angleEulerVec);
                }
            }
            bHasRandDir = 1;
        }
    }

    if (bHasRandDir != 0) {
        if (flagsWord & 0x101700) {
            s32 bTowardMovePos;
            sithAIUtil_AIGetMovePos(pLocal, flagsWord, &toMovePos);
            toMovePosVec.x = toMovePos.x - thing->pos.x;
            toMovePosVec.y = toMovePos.y - thing->pos.y;
            toMovePosVec.z = toMovePos.z - thing->pos.z;
            vec3_normalize((rdVector3 *)&toMovePosVec);
            bTowardMovePos = 1;
            if (!((randDirVec.x * toMovePosVec.x + randDirVec.y * toMovePosVec.y + randDirVec.z * toMovePosVec.z) > 0.0f)) {
                bTowardMovePos = 0;
            }
            if (((((flagsWord & 0x100500) != 0) & (bTowardMovePos == 0)) != 0) || ((((flagsWord & 0x1200) != 0) & (bTowardMovePos != 0)) != 0)) {
                if (flagsWord & 2) {
                    angleEulerVec.x = -angleEulerVec.x;
                    angleEulerVec.y = -angleEulerVec.y;
                    angleEulerVec.z = -angleEulerVec.z;
                    xform_euler_wrap_trio(&randDirVec, pDir, &angleEulerVec);
                } else {
                    randDirVec.x = -randDirVec.x;
                    randDirVec.y = -randDirVec.y;
                    randDirVec.z = -randDirVec.z;
                }
            }
            if (flagsWord & 0x10000) {
                *pDownCos = -((randDirVec.x * (pPos->x - toMovePos.x)) + (randDirVec.y * (pPos->y - toMovePos.y)) + (randDirVec.z * (pPos->z - toMovePos.z)));
            }
        }
        {
            f32 d = *pDownCos;
            if ((d < 0.0f) ? (-d > 0.00001f) : (d > 0.00001f)) {
                if (*pDownCos == 0.0f) {
                    bHasRandDir = 0;
                } else {
                    sithAIUtil_randPointDir.x = pDir->x;
                    sithAIUtil_randPointDir.y = pDir->y;
                    sithAIUtil_mkPointCurFlags = flagsWord;
                    sithAIUtil_pMkPointCurLocal = (u32)pLocal;
                    sithAIUtil_randPointDir.z = pDir->z;
                    if (flagsWord & 2) {
                        sithAIUtil_randPointPYR.x = angleEulerVec.x;
                        sithAIUtil_randPointPYR.y = angleEulerVec.y;
                        sithAIUtil_randPointPYR.z = angleEulerVec.z;
                    } else {
                        sithAIUtil_randPointLastDir.x = randDirVec.x;
                        sithAIUtil_randPointLastDir.y = randDirVec.y;
                        sithAIUtil_randPointLastDir.z = randDirVec.z;
                    }
                    pDestPoint->x = pPos->x + randDirVec.x * *pDownCos;
                    pDestPoint->y = pPos->y + randDirVec.y * *pDownCos;
                    pDestPoint->z = pPos->z + randDirVec.z * *pDownCos;
                    pDir->x = randDirVec.x;
                    pDir->y = randDirVec.y;
                    pDir->z = randDirVec.z;
                    {
                        f32 v = *pDownCos;
                        if (v < 0.0f) {
                            v = -v;
                        }
                        *pDownCos = v;
                    }
                }
            } else {
                bHasRandDir = 0;
            }
        }
    }
    return bHasRandDir;
}

/* --- member 9: sithAIUtil_RetryMakeRandPoint --- */

s32 sithAIUtil_RetryMakeRandPoint(s32 pLocal, rdVector3 *pPos, f32 moveDistFloat, rdVector3 *pDirection, rdVector3 *pDestPoint) {
    SithVec3Padded dirVec;

    if (sithAIUtil_mkPointCurFlags == 0 ||
        sithAIUtil_pMkPointCurLocal == 0 || pLocal == 0 ||
        pLocal != sithAIUtil_pMkPointCurLocal || pPos == NULL ||
        pDirection == NULL || pDestPoint == NULL) {
        return 0;
    }

    if (sithAIUtil_mkPointCurFlags & 0x10400) {
        sithAIUtil_mkPointCurFlags = 0;
        sithAIUtil_pMkPointCurLocal = 0;
        return 0;
    }

    if (sithAIUtil_mkPointCurFlags & 6) {
        sithAIUtil_randPointPYR.x = -sithAIUtil_randPointPYR.x;
        sithAIUtil_randPointPYR.y = -sithAIUtil_randPointPYR.y;
        sithAIUtil_randPointPYR.z = -sithAIUtil_randPointPYR.z;
        xform_euler_wrap_trio(&dirVec, &sithAIUtil_randPointDir, &sithAIUtil_randPointPYR);
        sithAIUtil_mkPointCurFlags &= ~6;
    } else {
        if (!(sithAIUtil_mkPointCurFlags & 1)) {
            sithAIUtil_mkPointCurFlags = 0;
            sithAIUtil_pMkPointCurLocal = 0;
            return 0;
        }
        dirVec.x = -sithAIUtil_randPointLastDir.x;
        dirVec.y = -sithAIUtil_randPointLastDir.y;
        dirVec.z = -sithAIUtil_randPointLastDir.z;
        sithAIUtil_mkPointCurFlags &= ~1;
    }

    pDestPoint->x = pPos->x + (dirVec.x * moveDistFloat);
    pDestPoint->y = pPos->y + (dirVec.y * moveDistFloat);
    pDestPoint->z = pPos->z + (dirVec.z * moveDistFloat);
    pDirection->x = dirVec.x;
    pDirection->y = dirVec.y;
    pDirection->z = dirVec.z;
    return 1;
}

/* --- member 10: sithAIUtil_CheckPathToPos --- */


s32 sithAIUtil_CheckPathToPos(SithAIControlBlock *pLocal, s32 startSectorWord, rdVector3 *pStartPos, s32 flagsWord, f32 minMoveDistFloat, f32 moveDistFloat, f32 radiusFloat, rdVector3 *pDirection, rdVector3 *pDestPos) {
    SithVec3Padded probePosVec;
    SithVec3Padded pathSideVec;
    SithAiIntPairPad aScores;
    SithAiIntPairPad aResults;
    SithAiVecPairPad sidePosPair;
    SithVec3Padded orientColVec;
    s32 hit_res;
    s32 done;
    SithThing *phys;
    s32 result;
    s32 side;
    Rs3dDrawSlot *slot;
    f32 t;
    f32 step;
    s32 i;
    SithThing *target;

    phys = F5_PTR(SithThing, pLocal->pOwner);
    if (pDirection == NULL) {
        return 0;
    }
    if (radiusFloat == 0.0f) {
        radiusFloat = (f32)phys->movesizeU.movesize * F5_INV_FX12_F;
    }
    if (flagsWord & 0x10) {
        result = 1;
        probePosVec.x = pStartPos->x + (pDirection->x * moveDistFloat);
        probePosVec.y = pStartPos->y + (pDirection->y * moveDistFloat);
        probePosVec.z = pStartPos->z + (pDirection->z * moveDistFloat);
        sithCollision_SearchForCollisions(startSectorWord, phys, pStartPos, (SithVec3Padded *)pDirection, moveDistFloat, radiusFloat, 0x102);
        while ((slot = sithCollision_PopStack()) != NULL) {
            if ((flagsWord & 0x20000) && (slot->hit_kind_view.kind & 1) && (((SithThing *)slot->hit_actor_view.actor)->type == SITH_THING_PLAYER)) {
                continue;
            }
            if ((flagsWord & 0x40000) && (slot->hit_kind_view.kind & 1)) {
                continue;
            }
            if ((flagsWord & 0x80000) && (slot->hit_kind_view.kind & 2) && (((SithSurfRec *)slot->hit_surf_view.surf)->flags & SITH_SURFACE_ISFLOOR)) {
                continue;
            }
            if (!(minMoveDistFloat <= slot->dist)) {
                result = 0;
                break;
            }
            probePosVec.x = pStartPos->x + (pDirection->x * slot->dist);
            probePosVec.y = pStartPos->y + (pDirection->y * slot->dist);
            probePosVec.z = pStartPos->z + (pDirection->z * slot->dist);
            if (slot->hit_kind_view.kind & 1) {
                result = 4;
                break;
            }
            if (slot->hit_kind_view.kind & 2) {
                result = 2;
                break;
            }
        }
        rs3d_draw_slot_idx -= 1;
        if (result != 0) {
            target = (flagsWord & 0x2000) ? F5_PTR(SithThing, pLocal->pGoalThing) : NULL;
            if ((flagsWord & 0x800000) && (F5_PTR(SithThing, pLocal->pTargetThing) != NULL)) {
                target = F5_PTR(SithThing, pLocal->pTargetThing);
            }
            if (target != NULL) {
                if (sithAIUtil_GetDistanceToTargetPos(target, ((rdVector3 *)&target->pos), &probePosVec, -1.0f, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->maxStep, 0, &pathSideVec, &hit_res) == 3) {
                    return 0;
                }
            }
            if (pDestPos != NULL) {
                pDestPos->x = probePosVec.x;
                pDestPos->y = probePosVec.y;
                pDestPos->z = probePosVec.z;
            }
        }
        return result;
    }

    if (flagsWord & 0x20) {
        side = 1;
        sidePosPair.v[0].x = sidePosPair.v[0].y = sidePosPair.v[0].z = sidePosPair.v[1].x = sidePosPair.v[1].y = sidePosPair.v[1].z = 1000.0f;
        probePosVec.x = phys->orient.rvec.z;
        probePosVec.y = phys->orient.lvec.z;
        probePosVec.z = phys->orient.uvec.z;
        pathSideVec.x = (probePosVec.y * pDirection->z) - (probePosVec.z * pDirection->y);
        pathSideVec.y = (probePosVec.z * pDirection->x) - (probePosVec.x * pDirection->z);
        pathSideVec.z = (probePosVec.x * pDirection->y) - (probePosVec.y * pDirection->x);
        done = 0;
        aScores.v[0] = aScores.v[1] = 0;
        aResults.v[0] = aResults.v[1] = 0;
        pathSideVec.x = ((pathSideVec.x < 0.0f) ? (-pathSideVec.x > 1e-05f) : (pathSideVec.x > 1e-05f)) ? pathSideVec.x : 0.0f;
        pathSideVec.y = ((pathSideVec.y < 0.0f) ? (-pathSideVec.y > 1e-05f) : (pathSideVec.y > 1e-05f)) ? pathSideVec.y : 0.0f;
        pathSideVec.z = ((pathSideVec.z < 0.0f) ? (-pathSideVec.z > 1e-05f) : (pathSideVec.z > 1e-05f)) ? pathSideVec.z : 0.0f;
        if (vec3_normalize(&pathSideVec) == 0.0f) {
            orientColVec.x = F5_PTR(SithThing, pLocal->pOwner)->orient.rvec.x;
            orientColVec.y = F5_PTR(SithThing, pLocal->pOwner)->orient.lvec.x;
            orientColVec.z = F5_PTR(SithThing, pLocal->pOwner)->orient.uvec.x;
            pathSideVec.x = (pDirection->y * orientColVec.z) - (pDirection->z * orientColVec.y);
            pathSideVec.y = (pDirection->z * orientColVec.x) - (pDirection->x * orientColVec.z);
            pathSideVec.z = (pDirection->x * orientColVec.y) - (pDirection->y * orientColVec.x);
            pathSideVec.x = ((pathSideVec.x < 0.0f) ? (-pathSideVec.x > 1e-05f) : (pathSideVec.x > 1e-05f)) ? pathSideVec.x : 0.0f;
            pathSideVec.y = ((pathSideVec.y < 0.0f) ? (-pathSideVec.y > 1e-05f) : (pathSideVec.y > 1e-05f)) ? pathSideVec.y : 0.0f;
            pathSideVec.z = ((pathSideVec.z < 0.0f) ? (-pathSideVec.z > 1e-05f) : (pathSideVec.z > 1e-05f)) ? pathSideVec.z : 0.0f;
            vec3_normalize(&pathSideVec);
        }

        step = 0.03f;
        t = minMoveDistFloat;
        while (side >= 0) {
            s32 sub_cull;
            if (done) {
                side--;
                if (side < 0) {
                    break;
                }
                pathSideVec.x = -pathSideVec.x;
                pathSideVec.y = -pathSideVec.y;
                pathSideVec.z = -pathSideVec.z;
                t = minMoveDistFloat;
                done = 0;
            }
            t += step;
            if (moveDistFloat < t) {
                return 0;
            }
            sidePosPair.v[side].x = pStartPos->x + (pathSideVec.x * t);
            sidePosPair.v[side].y = pStartPos->y + (pathSideVec.y * t);
            sidePosPair.v[side].z = pStartPos->z + (pathSideVec.z * t);
            sub_cull = sithCollision_FindSectorAtThing(startSectorWord, pStartPos, &sidePosPair.v[side], radiusFloat);
            if (sub_cull == 0) {
                done = 1;
            } else {
                sithCollision_SearchForCollisions(startSectorWord, phys, pStartPos, &pathSideVec, t, radiusFloat, 0x102);
                slot = sithCollision_PopStack();
                rs3d_draw_slot_idx -= 1;
                if (slot != NULL) {
                    sidePosPair.v[side].x = pStartPos->x + (pathSideVec.x * slot->dist);
                    sidePosPair.v[side].y = pStartPos->y + (pathSideVec.y * slot->dist);
                    sidePosPair.v[side].z = pStartPos->z + (pathSideVec.z * slot->dist);
                    if (slot->hit_kind_view.kind & 1) {
                        aResults.v[side] = 4;
                    } else if (slot->hit_kind_view.kind & 2) {
                        aResults.v[side] = 2;
                    }
                    done = 1;
                } else {
                    s32 rec = sithAIUtil_CheckPathToPos(pLocal, sub_cull, &sidePosPair.v[side], 0x80010, ((f32)phys->movesizeU.movesize * F5_INV_FX12_F) + 0.03f, radiusFloat, 0.0f, pDirection, NULL);
                    aResults.v[side] = rec;
                    if (rec == 1) {
                        done = 1;
                    }
                }
            }
        }

        if (F5_PTR(SithThing, pLocal->pGoalThing) != NULL) {
            for (i = 0; i < 2; i++) {
                s32 ok = (sithAIUtil_GetDistanceToTargetPos(F5_PTR(SithThing, pLocal->pGoalThing), ((rdVector3 *)&F5_PTR(SithThing, pLocal->pGoalThing)->pos), (SithVec3Padded *)&sidePosPair.v[i], -1.0f, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->maxStep, 0, (SithVec3Padded *)((rdVector3 *)&pLocal->targetPos), (s32 *)((rdVector3 *)&pLocal->targetDistance)) != 3);
                if (ok) {
                    aScores.v[i] += 1;
                } else if (flagsWord & 0x2000) {
                    aScores.v[i] -= 1;
                }
            }
            {
                f32 d0 = ((sidePosPair.v[0].x - F5_PTR(SithThing, pLocal->pGoalThing)->pos.x) * (sidePosPair.v[0].x - F5_PTR(SithThing, pLocal->pGoalThing)->pos.x)) +
                         ((sidePosPair.v[0].y - F5_PTR(SithThing, pLocal->pGoalThing)->pos.y) * (sidePosPair.v[0].y - F5_PTR(SithThing, pLocal->pGoalThing)->pos.y));
                f32 d1 = ((sidePosPair.v[1].x - F5_PTR(SithThing, pLocal->pGoalThing)->pos.x) * (sidePosPair.v[1].x - F5_PTR(SithThing, pLocal->pGoalThing)->pos.x)) +
                         ((sidePosPair.v[1].y - F5_PTR(SithThing, pLocal->pGoalThing)->pos.y) * (sidePosPair.v[1].y - F5_PTR(SithThing, pLocal->pGoalThing)->pos.y));
                if (sqrtf(d0) < sqrtf(d1)) {
                    if (flagsWord & 0x100) {
                        aScores.v[0] += 1;
                    } else if (flagsWord & 0x200) {
                        aScores.v[0] -= 1;
                    }
                } else {
                    if (flagsWord & 0x100) {
                        aScores.v[1] += 1;
                    } else if (flagsWord & 0x200) {
                        aScores.v[1] -= 1;
                    }
                }
            }
        }
        i = aScores.v[0] < aScores.v[1];
        if (pDestPos != NULL) {
            pDestPos->x = sidePosPair.v[i].x;
            pDestPos->y = sidePosPair.v[i].y;
            pDestPos->z = sidePosPair.v[i].z;
        }
        return aResults.v[i];
    }
    return 0;
}
/* --- member 11: sithAIUtil_SweepMoveToPathPos --- */


static inline s32 sithAIUtil_CheckSightLine(SithThing *sub, rdVector3 *target, f32 *out_dist, rdVector3 *out_pos, s32 mode) {
    SithVec3Padded dir;
    f32 scale;
    f32 dist;
    Rs3dDrawSlot *slot;
    s32 got = 0;

    dir.x = target->x - sub->pos.x;
    dir.y = target->y - sub->pos.y;
    dir.z = target->z - sub->pos.z;
    scale = (f32)*(u16 *)&sub->movesizeU.movesize * F5_INV_FX12_F;
    dist = vec3_normalize(&dir.x);
    *out_dist = dist;
    sithCollision_SearchForCollisions(*(u32 *)&sub->inSector.pInSector, sub, &sub->pos, ((rdVector3 *)&dir.x), dist, scale, mode);

    while ((slot = sithCollision_PopStack()) != NULL) {
        u8 flags = slot->hit_kind_view.kind;
        if (!(flags & 0x60) &&
            (!(flags & 2) || !(*((u32 *)slot->hit_surf_view.surf) & 0x8000)) &&
            (!((flags >> 1) & 1) || !(*((u32 *)slot->hit_surf_view.surf) & 1))) {
            *out_dist = slot->dist;
            out_pos->x = slot->hit_pos.x;
            out_pos->y = slot->hit_pos.y;
            out_pos->z = slot->hit_pos.z;
            got = 1;
            break;
        }
    }
    rs3d_draw_slot_idx -= 1;
    if (got) {
        return got;
    }
    return 0;
}

s32 sithAIUtil_SweepMoveToPathPos(SithAIControlBlock *pLocalAiBlock, rdVector3 *pTargetPosVec, f32 startAngleFloat, f32 maxAngleFloat, f32 angleStepFloat, u32 sweepFlagsWord) {
    SithVec3Padded toTargetVec;
    SithVec3Padded hit0;
    SithVec3Padded hit1;
    SithVec3Padded randDir;
    f32 dist0;
    f32 dist1;
    f32 angle;
    u32 mask;
    s32 found;

    toTargetVec.x = pTargetPosVec->x - F5_PTR(SithThing, pLocalAiBlock->pOwner)->pos.x;
    toTargetVec.y = pTargetPosVec->y - F5_PTR(SithThing, pLocalAiBlock->pOwner)->pos.y;
    toTargetVec.z = 0.0f;
    dist0 = vec3_normalize(&toTargetVec.x);

    sweepFlagsWord &= 0x0FFFFF00;
    mask = sweepFlagsWord | 0x8002;
    for (angle = startAngleFloat; angle <= maxAngleFloat; angle += angleStepFloat) {
        randDir.x = toTargetVec.x;
        randDir.y = toTargetVec.y;
        randDir.z = toTargetVec.z;
        if (sithAIUtil_MakeRandPoint(pLocalAiBlock, &F5_PTR(SithThing, pLocalAiBlock->pOwner)->pos, mask, angle, &dist0, ((rdVector3 *)&randDir.x), ((rdVector3 *)&hit0.x)) == 0) {
            return 0;
        }
    retry:
        found = sithAIUtil_CheckSightLine(F5_PTR(SithThing, pLocalAiBlock->pOwner), ((rdVector3 *)&hit0.x), &dist1, ((rdVector3 *)&hit1.x), 0x102);
        if (!found && angle != 0.0f && angle != 180.0f &&
            sithAIUtil_RetryMakeRandPoint(pLocalAiBlock, &F5_PTR(SithThing, pLocalAiBlock->pOwner)->pos, dist0, ((rdVector3 *)&toTargetVec.x), ((rdVector3 *)&hit0.x)) != 0) {
            goto retry;
        }

        if (found != 0) {
            sithAIMove_StopAIMovement((s32)pLocalAiBlock);
            sithAIMove_AISetLookPosEyeLevel(pLocalAiBlock, &hit0.x);
            sithAIMove_AISetMoveTargetPos(pLocalAiBlock, (s32)((rdVector3 *)&hit0.x), pLocalAiBlock->moveSpeed);
            return 1;
        }
    }
    return 0;
}
/* --- member 12: sithAIUtil_IsLineOfFireClear --- */

s32 sithAIUtil_IsLineOfFireClear(SithAIControlBlock *pLocal, rdVector3 *pPos) {
    f32 curdir[3];
    
    f32 dist;
    s32 idx;
    SithAIControlBlock *cur;
    void *pOwner;
    s8 *targetThingPtr;
    SithThing *otherOwnerThing;
    

    if (pLocal != NULL) {
        pOwner = F5_PTR(SithThing, pLocal->pOwner);
        if (pOwner != NULL && ((SithThing *)pOwner)->controlType == SITH_CT_AI && sithWeapon_HasWeaponSelected(pOwner) != 0) {
            targetThingPtr = F5_PTR(s8, pLocal->pTargetThing);
            if (targetThingPtr == NULL) {
                return 1;
            }
            curdir[0] = F5_PTR(SithThing, targetThingPtr)->pos.x - pPos->x;
            curdir[1] = F5_PTR(SithThing, targetThingPtr)->pos.y - pPos->y;
            curdir[2] = F5_PTR(SithThing, targetThingPtr)->pos.z - pPos->z;
            dist = vec3_normalize(curdir);
            for (idx = 0; idx <= sithAI_lastUsedAIIndex; idx++) {
                cur = (SithAIControlBlock *)sithAI_apControlBlocks[idx];
                if (cur == NULL) {
                    continue;
                }
                otherOwnerThing = F5_PTR(SithThing, cur->pOwner);
                if (otherOwnerThing == NULL) {
                    continue;
                }
                if (otherOwnerThing->controlType != SITH_CT_AI) {
                    continue;
                }
                if (!(otherOwnerThing->flags2U.flags2_s & SITH_AF_HUMAN)) {
                    continue;
                }
                if (!(cur->modeU.mode_s & SITHAI_MODE_TARGETVISIBLE)) {
                    continue;
                }
                if (cur == (SithAIControlBlock *)pLocal) {
                    continue;
                }
                if ((cur->toTarget.x * curdir[0] + cur->toTarget.y * curdir[1] + cur->toTarget.z * curdir[2]) >= 0.966f) {
                    if (cur->distance < dist) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

/* --- member 13: sithAIUtil_AIGetMovePos --- */

s32 sithAIUtil_AIGetMovePos(void *aiCtrlPtr, s32 movePosFlagsArg, F5Vec3f *pDestPosVec) {
    f32 posZ;
    f32 goalZ;
    void *fleeThingPtr;
    void *srcThingFirstFieldPtr;
    void *goalThingPtr;

    if (movePosFlagsArg & 0x100000) {
        srcThingFirstFieldPtr = F5_PTR(void, ((SithAIControlBlock *)aiCtrlPtr)->pOwner);
        pDestPosVec->x = (f32) (((SithThing *)srcThingFirstFieldPtr)->pos.x);
        pDestPosVec->y = (f32) (((SithThing *)srcThingFirstFieldPtr)->pos.y);
        posZ = (((SithThing *)srcThingFirstFieldPtr)->pos.z);
        
        pDestPosVec->z = posZ;
        return 1;
    }
    if (movePosFlagsArg & 0x400) {
        pDestPosVec->x = (f32) (((SithAIControlBlock *)aiCtrlPtr)->movePos.x);
        pDestPosVec->y = (f32) (((SithAIControlBlock *)aiCtrlPtr)->movePos.y);
        posZ = (((SithAIControlBlock *)aiCtrlPtr)->movePos.z);
        
        pDestPosVec->z = posZ;
        return 1;
    }
    if (movePosFlagsArg & 0x200000) {
        pDestPosVec->x = (f32) (((SithAIControlBlock *)aiCtrlPtr)->homePos.x);
        pDestPosVec->y = (f32) (((SithAIControlBlock *)aiCtrlPtr)->homePos.y);
        posZ = (((SithAIControlBlock *)aiCtrlPtr)->homePos.z);
        pDestPosVec->z = posZ;
        return 1;
    }
    if (movePosFlagsArg & 0x300) {
        goalThingPtr = F5_PTR(void, ((SithAIControlBlock *)aiCtrlPtr)->pGoalThing);
        if (goalThingPtr != NULL) {
            pDestPosVec->x = (f32) (((SithThing *)goalThingPtr)->pos.x);
            pDestPosVec->y = (f32) (((SithThing *)goalThingPtr)->pos.y);
            goalZ = (((SithThing *)goalThingPtr)->pos.z);
        } else {
            pDestPosVec->x = (f32) (((SithAIControlBlock *)aiCtrlPtr)->targetPosSnap.x);
            pDestPosVec->y = (f32) (((SithAIControlBlock *)aiCtrlPtr)->targetPosSnap.y);
            goalZ = (((SithAIControlBlock *)aiCtrlPtr)->targetPosSnap.z);
        }
        pDestPosVec->z = goalZ;
        return 1;
    }
    if (movePosFlagsArg & 0x1000) {
        fleeThingPtr = F5_PTR(void, ((SithAIControlBlock *)aiCtrlPtr)->pFleeFromThing);
        if (fleeThingPtr != NULL) {
            (*(f32 *)(pDestPosVec)) = (f32) ((((SithThing *)fleeThingPtr)->pos.x) + ((((SithThing *)fleeThingPtr)->physVelX) * frame_dt));
            pDestPosVec->y = (f32) ((((SithThing *)fleeThingPtr)->pos.y) + ((((SithThing *)fleeThingPtr)->physVelY) * frame_dt));
            pDestPosVec->z = (f32) ((((SithThing *)fleeThingPtr)->pos.z) + ((((SithThing *)fleeThingPtr)->physVelZ) * frame_dt));
        }
    }
    return 0;
}

/* --- member 14: sithAIUtil_GetXYHeadingVector --- */

void sithAIUtil_GetXYHeadingVector(void *pThing, F5Vec3f *pDest) {
    pDest->z = 0.0f;
    pDest->x = ((SithThing *)pThing)->physVelX;
    pDest->y = ((SithThing *)pThing)->physVelY;
    pDest->x = ((pDest->x < 0.0f ? -pDest->x > 1e-5f : pDest->x > 1e-5f) ? pDest->x : 0.0f);
    pDest->y = ((pDest->y < 0.0f ? -pDest->y > 1e-5f : pDest->y > 1e-5f) ? pDest->y : 0.0f);
    pDest->z = ((pDest->z < 0.0f ? -pDest->z > 1e-5f : pDest->z > 1e-5f) ? pDest->z : 0.0f);
    if (pDest->x == 0.0f && pDest->y == 0.0f && pDest->z == 0.0f) {
        pDest->x = ((SithThing *)pThing)->orient.rvec.y;
        pDest->y = ((SithThing *)pThing)->orient.lvec.y;
    }
    vec3_normalize(pDest);
}

/* --- member 15: sithAIUtil_GetXYZHeadingVector --- */

#define ABS_GT(v, t) (((v) < 0.0f ? -(v) : (v)) > (t))
void sithAIUtil_GetXYZHeadingVector(void *pThing, F5Vec3f *pDest) {
    if (((SithThing *)pThing)->physVelX != 0.0f ||
        ((SithThing *)pThing)->physVelY != 0.0f ||
        ((SithThing *)pThing)->physVelZ != 0.0f) {
        pDest->x = ((SithThing *)pThing)->physVelX;
        pDest->y = ((SithThing *)pThing)->physVelY;
        pDest->z = ((SithThing *)pThing)->physVelZ;
        pDest->x = ABS_GT(pDest->x, 1e-5f) ? pDest->x : 0.0f;
        pDest->y = ABS_GT(pDest->y, 1e-5f) ? pDest->y : 0.0f;
        pDest->z = ABS_GT(pDest->z, 1e-5f) ? pDest->z : 0.0f;
        vec3_normalize(pDest);
    } else {
        pDest->x = ((SithThing *)pThing)->orient.rvec.y;
        pDest->y = ((SithThing *)pThing)->orient.lvec.y;
        pDest->z = ((SithThing *)pThing)->orient.uvec.y;
    }
}

/* --- member 16: sithAIUtil_IsThingMoving --- */
s32 sithAIUtil_IsThingMoving(void *pThing) {
    s32 bMoving;
    s32 hasLinVel;
    u8 thingType;
    u8 byteVal;
    void *p;

    bMoving = 0;
    if (pThing == NULL) {
        return 0;
    }
    thingType = ((SithThing *)pThing)->type;
    if (thingType != 0) {
        if (thingType == 2) {
            p = F5_PTR(void, ((SithThing *)pThing)->pAIControl);
            if (p == NULL) {
                return 0;
            }
            bMoving = *(s32 *)&((SithActorCombatState *)p)->timer_color_view.flags_f32 & 1;
        } else {
            byteVal = ((SithThing *)pThing)->state_5;
            if (byteVal == 1) {
                hasLinVel = 0;
                if (((SithThing *)pThing)->physVelX != 0.0f || ((SithThing *)pThing)->physVelY != 0.0f || ((SithThing *)pThing)->physVelZ != 0.0f) {
                    hasLinVel = 1;
                }
                bMoving = hasLinVel | (((SithThing *)pThing)->physAngVel.x != 0.0f || ((SithThing *)pThing)->physAngVel.y != 0.0f || ((SithThing *)pThing)->physAngVel.z != 0.0f);
            } else if (byteVal == 2) {
                bMoving = ((SithThing *)pThing)->motionFlags & 1;
            }
        }
    }
    return bMoving;
}
/* --- member 17: sithAIUtil_CanSeeTarget --- */


s32 sithAIUtil_CanSeeTarget(SithAIControlBlock *pLocal, SithThing *pTarget, f32 distance) {
    f32 prob = 1.0f;
    SithThing *inner = F5_PTR(SithThing, pLocal->pOwner);
    u32 flags;
    f32 clamped;

    if (pTarget == 0 || (pTarget->type != SITH_THING_ACTOR && pTarget->type != SITH_THING_PLAYER)) {
        return 1;
    }
    if (!(distance < 2.0f)) {
        f32 distFactor;
        f32 clamp_t;
        f32 rgb;
        RgbTailRecord *pAmbientLight;

        if (!(pLocal->modeU.mode & SITHAI_MODE_ACTIVE)) {
            prob = 0.5f;
        }
        distFactor = (distance - 2.0f) * 0.1f;
        if (distFactor < 0.0f) {
            clamp_t = 0.0f;
        } else if (distFactor > 0.6f) {
            clamp_t = 0.6f;
        } else {
            clamp_t = distFactor;
        }
        prob *= (1.0f - clamp_t);
        pAmbientLight = pTarget->inSector.pInSector;
#ifdef PC_PORT
        /* On N64 a target outside any sector (pInSector == 0) reads RDRAM physical 0;
         * on x86-64 dereferencing NULL faults. */
        rgb = (pAmbientLight != NULL) ? ((f32)(pAmbientLight->r + pAmbientLight->g + pAmbientLight->b) * 0.0013071893f) : 0.0f;
#else
        rgb = (f32)(pAmbientLight->r + pAmbientLight->g + pAmbientLight->b) * 0.0013071893f;
#endif
        flags = inner->flags2U.flags2;
        if (!(flags & 0x02000000) && rgb < 0.5f) {
            prob *= (rgb + 0.2f);
        }
        if (pTarget->state_5 == SITH_MT_PHYSICS) {
            if (pTarget->flags3U.flags3 & SITH_PF_CROUCHING) {
                prob *= 0.75f;
            }
            if (pTarget->physVelX == 0.0f && pTarget->physVelY == 0.0f && pTarget->physVelZ == 0.0f) {
                prob *= 0.5f;
            }
        }
    }
    flags = inner->flags2U.flags2;
    if (!(flags & 0x1000)) {
        if (pTarget->flags2U.flags2 & SITH_AF_INVISIBLE) {
            prob *= 0.05f;
        }
        if (flags & 0x800) {
            prob *= 0.05f;
        }
    }
    if (prob < 0.05f) {
        clamped = 0.05f;
    } else if (prob > 1.0f) {
        clamped = 1.0f;
    } else {
        clamped = prob;
    }
    prob = clamped;
    if (((f32)rand_next() * 3.051e-05f) < prob) {
        return 1;
    }
    return 0;
}

/* --- member 18: sithAIUtil_CheckPathToPoint --- */

s32 sithAIUtil_CheckPathToPoint(void *sourceThing, F5Vec3f *targetPosVec, f32 castDistFloat, f32 *pOutDist, F5Vec3f *pHitPos, u8 castModeFlag, u8 rejectFlagByte) {
    F5Vec3f rayDirVec;
    
    f32 dist;
    s32 hit_ok;
    Rs3dDrawSlot *slot;
    s32 mode;

    rayDirVec.x = targetPosVec->x - ((SithThing *)sourceThing)->pos.x;
    rayDirVec.y = targetPosVec->y - ((SithThing *)sourceThing)->pos.y;
    rayDirVec.z = targetPosVec->z - ((SithThing *)sourceThing)->pos.z;
    dist = vec3_normalize(&rayDirVec);
    *pOutDist = dist;
    mode = 0x102;
    if (castModeFlag == 0) {
        mode = 0x103;
    }
    hit_ok = 0;
    sithCollision_SearchForCollisions(*(s32 *)&((SithThing *)sourceThing)->inSector.sectorIndex, sourceThing, (s8 *)&((SithThing *)sourceThing)->pos, &rayDirVec, dist, castDistFloat, mode);
    while ((slot = (s8 *)sithCollision_PopStack()) != NULL) {
        u8 fl = slot->hit_kind_view.kind;
        if (fl & 0x60) {
            continue;
        }
        if ((fl & 2) && (F5_PTR(WorldSurfaceRec, slot->hit_surf_view.surf)->flags & 0x8000)) {
            continue;
        }
        if ((fl & 2) && rejectFlagByte == 0 && (F5_PTR(WorldSurfaceRec, slot->hit_surf_view.surf)->flags & 1)) {
            continue;
        }
        {
            *pOutDist = slot->dist;
            pHitPos->x = slot->hit_pos.x;
            pHitPos->y = slot->hit_pos.y;
            pHitPos->z = slot->hit_pos.z;
            hit_ok = 1;
            break;
        }
    }
    rs3d_draw_slot_idx -= 1;
    return hit_ok;
}
/* --- member 19: sithAIUtil_MakeRoamPos --- */


s32 sithAIUtil_MakeRoamPos(SithAIControlBlock *pLocal, rdVector3 *pPos, f32 minDist, f32 moveDist, u8 bSomeBool, u32 maxRetries, rdVector3 *pDestPos) {
    SithVec3Padded local;
    s32 curresult;
    u32 i;

    local.x = F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->local_x;
    local.y = F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->local_y;
    local.z = F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->local_z;

    i = 0;
outer_loop:
    if (sithAIUtil_MakeRandPoint(pLocal, pPos, (bSomeBool != 0) ? 0xC006 : 0xC002, 360.0f, &moveDist, ((rdVector3 *)&local), pDestPos) == 0) {
        return 0;
    }
inner_loop:
    curresult = sithAIUtil_CheckPathToPos(pLocal, F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->to_pos_s32, &F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->to_pos_rd_vector3, (bSomeBool == 0) ? 0x80010 : 0x10, minDist, moveDist, 0.0f, ((rdVector3 *)&local), pDestPos);
    if (curresult != 0) {
        goto done;
    }
    if (sithAIUtil_RetryMakeRandPoint(pLocal, &F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->to_pos_rd_vector3, moveDist, ((rdVector3 *)&local), pDestPos) != 0) {
        goto inner_loop;
    }
    i++;
    if (i < maxRetries) {
        goto outer_loop;
    }

done:
    return curresult != 0;
}
/* --- member 20: sithAIUtil_MakePathPos --- */


s32 sithAIUtil_MakePathPos(SithAIControlBlock *pLocal, rdVector3 *pPos, f32 minDistFloat, f32 moveDistFloat, f32 angleDegFloat, u32 pathFlagsArg, rdVector3 *pDirection, rdVector3 *pDestPos) {
    u32 flags;

    if (sithAIUtil_MakeRandPoint(pLocal, pPos, pathFlagsArg, angleDegFloat, &moveDistFloat, pDirection, pDestPos) == 0) {
        return 0;
    }
    flags = pathFlagsArg & 0x8E2000;
    if (pathFlagsArg & 4) {
        flags |= 0x10;
    } else {
        flags |= 0x80010;
    }
loop:
    if (sithAIUtil_CheckPathToPos(pLocal, F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->to_pos_s32, &F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->to_pos_rd_vector3, flags, minDistFloat, moveDistFloat, 0.0f, pDirection, pDestPos) != 0) {
        return 1;
    }
    if (sithAIUtil_RetryMakeRandPoint(pLocal, &F5_PTR(SithAiRoamPosActor, pLocal->pOwner)->to_pos_rd_vector3, moveDistFloat, pDirection, pDestPos) != 0) {
        goto loop;
    }
    return 0;
}
/* --- member 21: sithAIUtil_CanWalk --- */
s32 sithAIUtil_CanWalk(F5_PTR_CELL(u32) *ctx_pp, s32 pt_arg, s32 mode_arg) {
    u16 *probe_res;
    u32 *obj_rec;
    obj_rec = F5_PTR_LOAD(ctx_pp, u32);
    probe_res = sithCollision_FindSectorAtThing((void *)obj_rec[9], obj_rec + 0x1c, F5_PTR(void, pt_arg), 0.0f);
    if (probe_res == 0) {
        return 0;
    }
    if (*probe_res & 0x20) {
        return 0;
    }
    if (!((*(u16 *)obj_rec[9]) & 2) && (*probe_res & 2) && (*obj_rec & 0x8000000)) {
        return 0;
    }
    return sithAIUtil_CanWalk_ExplicitSector(ctx_pp, pt_arg, probe_res, F5_PTR(void, mode_arg));
}

/* --- member 22: sithAIUtil_CanWalk_return_tail --- */

s32 sithAIUtil_CanWalk_return_tail(void) {
    return 0;
}

/* --- member 23: sithAIUtil_RandomRotate --- */

void sithAIUtil_RandomRotate(float *jitter_vec,float jitter_scale)

{
  int rand_val;
  float rand_bias;
  float rand_scale;
  
  rand_scale = (3.05100002e-05f);
  rand_val = rand_next();
  rand_bias = (0.5f);
  *jitter_vec = *jitter_vec + ((float)rand_val * rand_scale - (0.5f)) * jitter_scale;
  rand_val = rand_next();
  jitter_vec[1] = jitter_vec[1] + ((float)rand_val * rand_scale - rand_bias) * jitter_scale;
  rand_val = rand_next();
  jitter_vec[2] = jitter_vec[2] + ((float)rand_val * rand_scale - rand_bias) * jitter_scale;
  vec3_normalize(jitter_vec);
  return;
}

/* --- member 24: sithAIUtil_ApplyForce --- */


void sithAIUtil_ApplyForce(F5_PTR_CELL(void) *aiControlPtrWord, F5Vec3f *directionVecPtrWord, f32 forceScaleFloat) {
    f32 scaledForceVecFloats[3];
    
    void *ownerThingPtrWord;
    ownerThingPtrWord = F5_PTR_LOAD(aiControlPtrWord, void);
    scaledForceVecFloats[0] = directionVecPtrWord->x * (forceScaleFloat * (((SithThing *)ownerThingPtrWord)->physMass));
    scaledForceVecFloats[1] = directionVecPtrWord->y * (forceScaleFloat * (((SithThing *)ownerThingPtrWord)->physMass));
    scaledForceVecFloats[2] = directionVecPtrWord->z * (forceScaleFloat * (((SithThing *)ownerThingPtrWord)->physMass));
    sithPhysics_ApplyForce(ownerThingPtrWord, scaledForceVecFloats);
}

/* --- member 25: sithAIUtil_ApplyForce_return_tail --- */

void sithAIUtil_ApplyForce_return_tail(void) {

}

/* --- member 26: sithAIUtil_AIPauseMove --- */
void sithAIUtil_AIPauseMove(void *deadlineCtxPtrWord, u32 delayMsecWord) {
    (((SithAIControlBlock *)deadlineCtxPtrWord)->msecPauseMoveUntil) = (u32) (gate_thresh_f + (f32) (f64) delayMsecWord);
}

/* --- member 27: sithAIUtil_AIPlaySoundMode --- */

void sithAIUtil_AIPlaySoundMode(int *arg_base_1,u32 event_code_idx)

{
  if ((arg_base_1 != (int *)0x0) && (*arg_base_1 != 0)) {
    if (event_code_idx < 0x6e) {
        goto do_render;
    }
    if (event_code_idx >= 0x83) {
        goto do_render;
    }
    if (sithAI_HasInstinct(arg_base_1, 0xe) != 0) {
      sithAI_EmitEvent(arg_base_1, 0x400000, event_code_idx);
      return;
    }
do_render:
    sithSoundClass_PlayModeRandom(*arg_base_1, event_code_idx);
  }
  return;
}

/* --- member 28: sithAIUtil_AIPlaySoundMode_return_tail --- */

void sithAIUtil_AIPlaySoundMode_return_tail(void) {

}

/* --- member 29: sithAIUtil_SetWeaponFireFlags --- */
void sithAIUtil_SetWeaponFireFlags(u32 weaponNumWord, u32 *fireFlagsPtrWord) {
    switch (weaponNumWord) {
        case SITHAI_WEAPON_FIRE1:
            *fireFlagsPtrWord |= 0x40;
            break;
        case SITHAI_WEAPON_FIRE2:
            *fireFlagsPtrWord |= 0x80;
            break;
        case SITHAI_WEAPON_FIRE3:
            *fireFlagsPtrWord |= 0x100;
            break;
        case SITHAI_WEAPON_FIRE4:
            *fireFlagsPtrWord |= 0x200;
            break;
    }
}

/* --- member 30: sithAIUtil_SetWeaponFireFlags_return_tail --- */

void sithAIUtil_SetWeaponFireFlags_return_tail(void) {

}
