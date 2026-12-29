/* MATCHING TIER-1 GROUP TU (15 fns): sithPathMove_FollowNextPath + sithPathMove_RotateToPYR + sithPathMove_UpdateRotate + sithPathMove_UpdateMove + sithPathMove_SkipToFrame + sithPathMove_MoveToFrame + sithPathMove_StartMoveToPos + sithPathMove_MoveToPos + sithPathMove_Update + sithPathMove_SendMessageBlocked + sithPathMove_UpdatePath + sithPathMove_Finish + sithPathMove_PathMovePause + sithPathMove_PathMoveResume + sithPathMove_Create
   union 0x41053900..0x41054978 (4216 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_ai_types.h"
#include "sith_world_types.h"
#include "f5_ovl_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithPathMove_FollowNextPath --- */


extern f32 sithPathMove_MoveToPos();
extern void sithPathMove_Finish();
extern void sithPathMove_RotateToPYR(SithThing *pThing, rdVector3 *goalPYR, f32 rotateTime);

extern void rot_matrix_to_euler_extract(void *, void *);
extern f32 wrap_angle_deg_to_signed_180(f32);
extern void c_memcpy();
extern f32 frame_dt;
extern void rs3d_forward_then_zero_trio(SithVec3Padded *, SithVec3Padded *);
extern void math_scalar_util_3(void *, void *, void *);
extern f32 vec3_normalize();
extern f32 sithCollision_MoveThing(void *, void *, f32, s32);
extern void sithCollision_ApplyThingOrient(SithThing *, SithPathMatPad *);
extern u32 sithCog_ThingSendMessageEx();
extern s32 sithSoundClass_PlayModeFirst();
extern s8 sithCog_cutsceneSkipCountdown;
extern u32 g_sithCog_pUiControlCog;
extern void sithPathMove_UpdatePath();
extern s32 sithSoundClass_StopMode();
extern void *heap_alloc(s32, s32);
extern void xform_euler_wrap_trio(f32 *, void *, f32 *);

void sithPathMove_FollowNextPath(SithThing *pActor) {
    SithPathMove *sub = ((SithPathMove *)&pActor->flags3U.flags3);
    s8 f6D = sub->prevFrame;
    s8 f6F = sub->goalFrame;
    s32 idx;
    f32 val;

    if (f6D == f6F) {
        val = sithPathMove_MoveToPos(pActor, &F5_PTR(SithPathPyrElem, sub->aFrames.s)[f6D]);
        if (val == 0.0f) {
            sithPathMove_Finish(pActor);
            return;
        }
        idx = sub->goalFrame;
    } else {
        if (f6D < 0) {
            idx = f6F;
        } else {
            f32 fval = (f32)f6D;
            if ((f32)(f6F - f6D) < 0.0f) {
                idx = (u32)(fval + -1.0f);
            } else {
                idx = (u32)(fval + 1.0f);
            }
        }
        sub->activeFrame = idx;
        val = sithPathMove_MoveToPos(pActor, &F5_PTR(SithPathPyrElem, sub->aFrames.s)[idx]);
    }

    if (val < 1.0f) {
        val = 1.0f;
    }
    sithPathMove_RotateToPYR(pActor, &F5_PTR(SithPathPyrElem, sub->aFrames.s)[idx].to_pyr_rd_vector3, val);
}
/* --- member 1: sithPathMove_RotateToPYR --- */


void sithPathMove_RotateToPYR(SithThing *pThing, rdVector3 *goalPYR, f32 rotateTime) {
    f32 diff[16];
    f32 euler[16];
    SithPathMove *pathPyrState = ((SithPathMove *)&pThing->flags3U.flags3);

    rot_matrix_to_euler_extract(((u8 *)&pThing->orient), euler);
    diff[0] = goalPYR->x - euler[0];
    diff[1] = goalPYR->y - euler[1];
    diff[2] = goalPYR->z - euler[2];
    diff[0] = wrap_angle_deg_to_signed_180(diff[0]);
    diff[1] = wrap_angle_deg_to_signed_180(diff[1]);
    diff[2] = wrap_angle_deg_to_signed_180(diff[2]);
    if ((diff[0] < 0.0f ? -diff[0] : diff[0]) < 2.5f) {
        diff[0] = 0.0f;
    }
    if ((diff[1] < 0.0f ? -diff[1] : diff[1]) < 2.5f) {
        diff[1] = 0.0f;
    }
    if ((diff[2] < 0.0f ? -diff[2] : diff[2]) < 2.5f) {
        diff[2] = 0.0f;
    }
    if (diff[0] != 0.0f || diff[1] != 0.0f || diff[2] != 0.0f) {
        pathPyrState->invMoveSpeed = 1.0f / rotateTime;
        c_memcpy(&pathPyrState->startOrient, ((u8 *)&pThing->orient), 0x30);
        pathPyrState->startOrient.dvec.x = pathPyrState->startOrient.dvec.y = pathPyrState->startOrient.dvec.z = 0.0f;
        pathPyrState->rotDir.x = diff[0];
        pathPyrState->rotDir.y = diff[1];
        pathPyrState->rotDir.z = diff[2];
        {
            s32 sx = (s32)(goalPYR->x * 256.0f);
            s32 sy = (s32)(goalPYR->y * 256.0f);
            s32 sz = (s32)(goalPYR->z * 256.0f);
            pathPyrState->moveFlags = (pathPyrState->moveFlags | 2) & 0xEF;
            pathPyrState->elapsedTime.f = 0.0f;
            pathPyrState->goalPyrQ8[0] = sx;
            pathPyrState->goalPyrQ8[1] = sy;
            pathPyrState->goalPyrQ8[2] = sz;
        }
    }
}
/* --- member 2: sithPathMove_UpdateRotate --- */


void sithPathMove_UpdateRotate(SithThing *pThing) {
    SithPathMatPad orientMtx;
    SithVec3Padded pathOffsetVec;
    SithVec3Padded pathForwardVec;
    SithVec3Padded moveNorm;
    SithVec3Padded anchorOffsetVec;
    SithVec3Padded pathForwardVecB;
    SithPathRotateState *rotState;
    f32 step;
    f32 t;
    f32 zero;

    rotState = ((SithPathRotateState *)&pThing->flags3U.flags3);
    step = rotState->rotSpeed * frame_dt;
    t = rotState->rotProgress + step;
    if (t > 1.0f) {
        step = 1.0f - rotState->rotProgress;
        t = 1.0f;
    } else if (t < -1.0f) {
        step = -1.0f - rotState->rotProgress;
        t = -1.0f;
    }

    pathOffsetVec.x = rotState->path_offset_vec_x.x * t;
    pathOffsetVec.y = rotState->path_offset_vec_x.y * t;
    pathOffsetVec.z = rotState->path_offset_vec_x.z * t;
    c_memcpy(&orientMtx, rotState->c_memcpy_u8, 0x30);
    rs3d_forward_then_zero_trio(&pathForwardVec, &pathOffsetVec);
    math_scalar_util_3(&pathForwardVec, &orientMtx, &orientMtx);

    if (rotState->flags_u8 & 0x10) {
        anchorOffsetVec.x = (f32)rotState->anchor_offset_vec_x[0] * F5_INV_FX10_F;
        anchorOffsetVec.y = (f32)rotState->anchor_offset_vec_x[1] * F5_INV_FX10_F;
        anchorOffsetVec.z = (f32)rotState->anchor_offset_vec_x[2] * F5_INV_FX10_F;
        moveNorm.x = anchorOffsetVec.x + orientMtx.pos.x;
        moveNorm.y = anchorOffsetVec.y + orientMtx.pos.y;
        moveNorm.z = anchorOffsetVec.z + orientMtx.pos.z;
        moveNorm.x -= pThing->pos.x;
        moveNorm.y -= pThing->pos.y;
        moveNorm.z -= pThing->pos.z;
        if (moveNorm.x != 0.0f || moveNorm.y != 0.0f || moveNorm.z != 0.0f) {
            f32 d = vec3_normalize(&moveNorm);
            f32 clamped = ((d < 0.0f) ? (-d > 1e-5f) : (d > 1e-5f)) ? d : 0.0f;
            if (clamped != 0.0f) {
                f32 hit = sithCollision_MoveThing(pThing, &moveNorm, clamped, 0x8044);
                if (hit < clamped) {
                    t = rotState->rotProgress + step * (hit / clamped);
                    pathOffsetVec.x = rotState->path_offset_vec_x.x * t;
                    pathOffsetVec.y = rotState->path_offset_vec_x.y * t;
                    pathOffsetVec.z = rotState->path_offset_vec_x.z * t;
                    c_memcpy(&orientMtx, rotState->c_memcpy_u8, 0x30);
                    rs3d_forward_then_zero_trio(&pathForwardVecB, &pathOffsetVec);
                    math_scalar_util_3(&orientMtx, &pathForwardVecB, &orientMtx);
                }
            }
        }
    }

    zero = 0.0f;
    rotState->rotProgress = t;
    pThing->orient.dvec.z = zero;
    pThing->orient.dvec.y = zero;
    pThing->orient.dvec.x = zero;
    sithCollision_ApplyThingOrient(pThing, &orientMtx);
    if (rotState->rotProgress >= 1.0f || rotState->rotProgress <= -1.0f) {
        if (!(rotState->flags_u8 & 0x10)) {
            anchorOffsetVec.x = (f32)rotState->anchor_offset_vec_x_f5_e[0] * F5_INV_FX8_F;
            anchorOffsetVec.y = (f32)rotState->anchor_offset_vec_x_f5_e[1] * F5_INV_FX8_F;
            anchorOffsetVec.z = (f32)rotState->anchor_offset_vec_x_f5_e[2] * F5_INV_FX8_F;
            rs3d_forward_then_zero_trio(&orientMtx, &anchorOffsetVec);
            pThing->orient.dvec.z = zero;
            pThing->orient.dvec.y = zero;
            pThing->orient.dvec.x = zero;
            sithCollision_ApplyThingOrient(pThing, &orientMtx);
        }
        rotState->flags_u8 &= 0xED;
    }
}
/* --- member 3: sithPathMove_UpdateMove --- */


void sithPathMove_UpdateMove(SithThing *pThing) {
    SithPathMove *pPath = ((SithPathMove *)&pThing->flags3U.flags3);
    f32 timeDelta = (frame_dt < pPath->time_remaining) ? frame_dt : pPath->time_remaining;
    f32 moveDist = pPath->moveSpeed.f * timeDelta;
    f32 clippedDist;
    f32 timeRemaining;

    if ((moveDist < 0.0f) ? (-moveDist > 0.00001f) : (moveDist > 0.00001f)) {
        clippedDist = moveDist;
    } else {
        clippedDist = 0.0f;
    }
    if (clippedDist != 0.0f) {
        f32 movedDist = sithCollision_MoveThing(pThing, pPath->deltaPos, clippedDist, 0x8044);
        if (movedDist < clippedDist) {
            if (((movedDist < 0.0f) ? (-movedDist > 0.00001f) : (movedDist > 0.00001f)) && movedDist > 0.0f) {
                timeDelta *= movedDist / clippedDist;
            } else {
                timeDelta = 0.0f;
            }
            pPath->pathActive++;
        }
    }
    timeRemaining = pPath->time_remaining - timeDelta;
    pPath->time_remaining = timeRemaining;
    if (!((timeRemaining < 0.0f) ? (-timeRemaining > 0.00001f) : (timeRemaining > 0.00001f)) || pPath->time_remaining == 0.0f) {
        pPath->moveFlags &= 0xFE;
    } else if (pPath->pathActive >= 3 && (pThing->flagsU.flags_s & SITH_TF_COGLINKED)) {
        sithCog_ThingSendMessageEx(pThing, 0, SITHCOG_MSG_BLOCKED, 0, 0, 0, 0);
    }
}
/* --- member 4: sithPathMove_SkipToFrame --- */


void sithPathMove_SkipToFrame(SithThing *pThing, s32 frame, f32 velocity) {
    SithPathMove *pathVelState = ((SithPathMove *)&pThing->flags3U.flags3);
    u8 flags;

    pathVelState->activeFrame = (s8)frame;
    pathVelState->goalFrame = (s8)frame;
    pathVelState->moveSpeed.f = velocity;
    flags = pathVelState->moveFlags & 0xFB;
    pathVelState->moveFlags = flags;
    if (sithCog_cutsceneSkipCountdown != -1 || (F5_PHYS0_PTR(ActorInputModeLatch, g_sithCog_pUiControlCog)->cutscene_skip_latch != 0 && F5_PHYS0_PTR(ActorInputModeLatch, g_sithCog_pUiControlCog)->mode_code_u8 == 0x1D)) {
        pathVelState->moveFlags = flags | 0x40;
    } else {
        pathVelState->moveFlags &= 0xBF;
    }
    if (!(pathVelState->moveFlags & 0x40)) {
        sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_STARTMOVE);
        sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_MOVING);
    }
    sithPathMove_MoveToPos(pThing, pathVelState->aFrames.s + pathVelState->goalFrame * 0x18);
}
/* --- member 5: sithPathMove_MoveToFrame --- */


void sithPathMove_MoveToFrame(SithThing *thingPtr, s32 frameIndex, f32 moveSpeedWord)
{
  SithPathMove *sub = ((SithPathMove *)&thingPtr->flags3U.flags3);
  sub->moveFlags |= 4;
  sub->moveSpeed.f = moveSpeedWord;
  if (sithCog_cutsceneSkipCountdown != -1)
  {
    sub->moveFlags |= 0x40;
  }
  else if (F5_PHYS0_PTR(ActorInputModeLatch, g_sithCog_pUiControlCog)->cutscene_skip_latch != 0 && F5_PHYS0_PTR(ActorInputModeLatch, g_sithCog_pUiControlCog)->mode_code_u8 == 0x1D)
  {
    sub->moveFlags |= 0x40;
  }
  else
  {
    sub->moveFlags &= ~0x40;
  }
  sub->goalFrame = frameIndex;
  if (!(sub->moveFlags & 0x40))
  {
    sithSoundClass_PlayModeFirst(thingPtr, SITHSOUNDCLASS_STARTMOVE);
    sithSoundClass_PlayModeFirst(thingPtr, SITHSOUNDCLASS_MOVING);
  }
  sithPathMove_FollowNextPath(thingPtr);
}
/* --- member 6: sithPathMove_StartMoveToPos --- */


void sithPathMove_StartMoveToPos(s32 actorPtrWord, f32 *pTargetPosArr, f32 *pMoveDirArr, f32 moveSpeedFloat) {
    u8 pathFlagsByte;
    SithThing *actor = F5_PTR(SithThing, actorPtrWord);
    SithPathMove *pPathMoveState = (SithPathMove *)&actor->flags3U;

    pathFlagsByte = pPathMoveState->moveFlags | 0x12;
    pPathMoveState->moveFlags = pathFlagsByte;
    if (!(pathFlagsByte & 0x40)) {
        sithSoundClass_PlayModeFirst(actorPtrWord, SITHSOUNDCLASS_STARTMOVE);
        sithSoundClass_PlayModeFirst(actorPtrWord, SITHSOUNDCLASS_MOVING);
    }
    pPathMoveState->targetPosQ10[0] = (s16)(s32)(pTargetPosArr[0] * 1024.0f);
    pPathMoveState->targetPosQ10[1] = (s16)(s32)(pTargetPosArr[1] * 1024.0f);
    pPathMoveState->targetPosQ10[2] = (s16)(s32)(pTargetPosArr[2] * 1024.0f);
    c_memcpy(&pPathMoveState->startOrient, &actor->orient, 0x30);
    pPathMoveState->startOrient.dvec.x = actor->pos.x - pTargetPosArr[0];
    pPathMoveState->startOrient.dvec.y = actor->pos.y - pTargetPosArr[1];
    pPathMoveState->startOrient.dvec.z = actor->pos.z - pTargetPosArr[2];
    pPathMoveState->invMoveSpeed = 1.0f / moveSpeedFloat;
    pPathMoveState->rotDir.x = pMoveDirArr[0];
    pPathMoveState->rotDir.y = pMoveDirArr[1];
    pPathMoveState->rotDir.z = pMoveDirArr[2];
    pPathMoveState->elapsedTime.s = 0;
    pPathMoveState->pathActive = 0;
    pPathMoveState->activeFrame = pPathMoveState->prevFrame;
    pPathMoveState->prevFrame = -1;
}
/* --- member 7: sithPathMove_MoveToPos --- */

f32 sithPathMove_MoveToPos(void *thingPtrWord, void *targetPosFramePtr) {
    f32 deltaDistLength;
    void *pathMoveInfoPtr;

    pathMoveInfoPtr = thingPtrWord + 0x184;
    ((SithPhysicsInfo *)pathMoveInfoPtr)->velocity.x = (f32) (((rdVector3 *)targetPosFramePtr)->x - ((SithThing *)thingPtrWord)->pos.x);
    ((SithPhysicsInfo *)pathMoveInfoPtr)->velocity.y = (f32) (((rdVector3 *)targetPosFramePtr)->y - ((SithThing *)thingPtrWord)->pos.y);
    ((SithPhysicsInfo *)pathMoveInfoPtr)->velocity.z = (f32) (((rdVector3 *)targetPosFramePtr)->z - ((SithThing *)thingPtrWord)->pos.z);
    deltaDistLength = vec3_normalize(&((SithThing *)thingPtrWord)->physVelX);
    if (deltaDistLength != 0.0f) {
        ((SithPathMove *)pathMoveInfoPtr)->pathActive = 0;
        ((SithPathMove *)pathMoveInfoPtr)->moveFlags = (u8) (((SithPathMove *)pathMoveInfoPtr)->moveFlags | 1);
        ((SithPhysicsInfo *)pathMoveInfoPtr)->angularVelocity.x = (f32) (deltaDistLength / ((SithPhysicsInfo *)pathMoveInfoPtr)->angularVelocity.y);
    }
    return ((SithPhysicsInfo *)pathMoveInfoPtr)->angularVelocity.x;
}
/* --- member 8: sithPathMove_Update --- */

void sithPathMove_Update(s32 pThing) {
    SithPathMove *pPathMoveState;

    pPathMoveState = (SithPathMove *)&F5_PTR(SithThing, pThing)->flags3U;
    if (pPathMoveState->moveFlags & 2) {
        sithPathMove_UpdateRotate(F5_PTR(SithThing, pThing));
    }
    if (pPathMoveState->moveFlags & 1) {
        sithPathMove_UpdateMove(F5_PTR(void, pThing));
    }
    if (!(pPathMoveState->moveFlags & 3)) {
        sithPathMove_UpdatePath(pThing);
    }
}
/* --- member 9: sithPathMove_SendMessageBlocked --- */

void sithPathMove_SendMessageBlocked(u32 *flags_rec)

{
  if ((*flags_rec & SITH_TF_COGLINKED) != 0) {
    sithCog_ThingSendMessageEx(flags_rec,0,SITHCOG_MSG_BLOCKED,0,0,0,0);
  }
  return;
}

/* --- member 10: sithPathMove_UpdatePath --- */

void sithPathMove_UpdatePath(s32 pThing)
{
  u8 pathModeByteScratch;
  SithPathMove *pPathMoveState;
  pPathMoveState = (SithPathMove *)&F5_PTR(SithThing, pThing)->flags3U;
  ;
  if (pPathMoveState->moveFlags & 4)
  {
    pPathMoveState->prevFrame = pPathMoveState->activeFrame;
    if (pPathMoveState->activeFrame == pPathMoveState->goalFrame)
    {
      sithPathMove_Finish(pThing);
      return;
    }
    sithPathMove_FollowNextPath(F5_PTR(void, pThing));
    return;
  }
  pPathMoveState->prevFrame = pPathMoveState->activeFrame;
  sithPathMove_Finish(pThing);
}
/* --- member 11: sithPathMove_Finish --- */

void sithPathMove_Finish(void *thingPtrWord) {
    SithPathMove *pathMoveInfoPtr;

    pathMoveInfoPtr = (SithPathMove *)(thingPtrWord + 0x184);
    pathMoveInfoPtr->moveSpeed.s = 0;
    pathMoveInfoPtr->goalFrame = 0;
    pathMoveInfoPtr->activeFrame = 0;
    pathMoveInfoPtr->pathActive = 0;
    if (!(pathMoveInfoPtr->moveFlags & 0x40)) {
        sithSoundClass_StopMode(thingPtrWord, SITHSOUNDCLASS_MOVING);
        sithSoundClass_PlayModeFirst(thingPtrWord, SITHSOUNDCLASS_STOPMOVE);
    }
    pathMoveInfoPtr->moveFlags = (u8) (pathMoveInfoPtr->moveFlags & 0xA8);
    if (((SithThing *)thingPtrWord)->flagsU.flags_s & SITH_TF_COGLINKED) {
        sithCog_ThingSendMessageEx(thingPtrWord, 0, SITHCOG_MSG_ARRIVED, 0, 0, 0, 0);
    }
}
/* --- member 12: sithPathMove_PathMovePause --- */

s32 sithPathMove_PathMovePause(s32 pThing) {
    u8 pathModeByte;
    SithPathMove *pPathMoveState;

    pPathMoveState = (SithPathMove *)&F5_PTR(SithThing, pThing)->flags3U;
    pathModeByte = pPathMoveState->moveFlags;
    if (!(pathModeByte & 3)) {
        return 0;
    }
    if (!(pathModeByte & 0x40)) {
        sithSoundClass_StopMode(pThing, SITHSOUNDCLASS_MOVING);
    }
    pPathMoveState->moveFlags = pPathMoveState->moveFlags | 0x80;
    return 1;
}
/* --- member 13: sithPathMove_PathMoveResume --- */

s32 sithPathMove_PathMoveResume(s32 pThing) {
    u8 pathModeByte;
    SithPathMove *pPathMoveState;

    pPathMoveState = (SithPathMove *)&F5_PTR(SithThing, pThing)->flags3U;
    pathModeByte = pPathMoveState->moveFlags;
    if (!(pathModeByte & 0x80)) {
        return 0;
    }
    if (!(pathModeByte & 0x40)) {
        sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_MOVING);
    }
    pPathMoveState->moveFlags = pPathMoveState->moveFlags & 0x7F;
    return 1;
}
/* --- member 14: sithPathMove_Create --- */


void sithPathMove_Create(SithThing *dstPathThingPtr, SithThing *srcPathThingPtr, void *xformCtxPtr) {
    f32 xformOffsetVec[16];
    SithPathMove *pathTbl = (SithPathMove *)&srcPathThingPtr->flags3U;
    SithPathMove *pathTbl2 = (SithPathMove *)&dstPathThingPtr->flags3U;
    SithPathFrameEntry *p;
    u32 i;

    p = (SithPathFrameEntry *)heap_alloc(pathTbl->numFrames * 0x18, 0);
    pathTbl2->aFrames.u = (u32)p;
    c_memcpy(p, F5_PTR(SithPathFrameEntry, pathTbl->aFrames.u), pathTbl->numFrames * 0x18);
    pathTbl2->numFrames = pathTbl2->sizeFrames = pathTbl->numFrames;
    for (i = 0; i < (u32)pathTbl2->numFrames; i++) {
        SithPathFrameEntry *e = &F5_PTR(SithPathFrameEntry, pathTbl2->aFrames.u)[i];
        xform_euler_wrap_trio(xformOffsetVec, xformCtxPtr, e->pyr);
        e->x += xformOffsetVec[0];
        e->y += xformOffsetVec[1];
        e->z += xformOffsetVec[2];
    }
    pathTbl2->curFrame = 1;
}