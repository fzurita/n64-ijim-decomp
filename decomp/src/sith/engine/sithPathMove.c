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
    SithPathVelState *sub = ((SithPathVelState *)&pActor->flags3U.flags3);
    s8 f6D = sub->prev_frame;
    s8 f6F = sub->to_pos_s8;
    s32 idx;
    f32 val;

    if (f6D == f6F) {
        val = sithPathMove_MoveToPos(pActor, &F5_PTR(SithPathPyrElem, sub->to_pos_s32)[f6D]);
        if (val == 0.0f) {
            sithPathMove_Finish(pActor);
            return;
        }
        idx = sub->to_pos_s8;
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
        sub->cur_frame = idx;
        val = sithPathMove_MoveToPos(pActor, &F5_PTR(SithPathPyrElem, sub->to_pos_s32)[idx]);
    }

    if (val < 1.0f) {
        val = 1.0f;
    }
    sithPathMove_RotateToPYR(pActor, &F5_PTR(SithPathPyrElem, sub->to_pos_s32)[idx].to_pyr_rd_vector3, val);
}
/* --- member 1: sithPathMove_RotateToPYR --- */


void sithPathMove_RotateToPYR(SithThing *pThing, rdVector3 *goalPYR, f32 rotateTime) {
    f32 diff[16];
    f32 euler[16];
    SithPathPyrState *pathPyrState = ((SithPathPyrState *)&pThing->flags3U.flags3);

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
        pathPyrState->rotRate = 1.0f / rotateTime;
        c_memcpy(pathPyrState->c_memcpy_u8, ((u8 *)&pThing->orient), 0x30);
        pathPyrState->rot_off_x = pathPyrState->rot_off_y = pathPyrState->rot_off_z = 0.0f;
        pathPyrState->rot_delta_x = diff[0];
        pathPyrState->rotDeltaY = diff[1];
        pathPyrState->rotDeltaZ = diff[2];
        {
            s32 sx = (s32)(goalPYR->x * 256.0f);
            s32 sy = (s32)(goalPYR->y * 256.0f);
            s32 sz = (s32)(goalPYR->z * 256.0f);
            pathPyrState->motionFlags = (pathPyrState->motionFlags | 2) & 0xEF;
            pathPyrState->rotProgress = 0.0f;
            pathPyrState->goal_pitch_q8 = sx;
            pathPyrState->goalYawQ8 = sy;
            pathPyrState->goalRollQ8 = sz;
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
    SithPathMoveState *pPath = ((SithPathMoveState *)&pThing->flags3U.flags3);
    f32 timeDelta = (frame_dt < pPath->time_remaining) ? frame_dt : pPath->time_remaining;
    f32 moveDist = pPath->move_dist * timeDelta;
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
            pPath->count_u8++;
        }
    }
    timeRemaining = pPath->time_remaining - timeDelta;
    pPath->time_remaining = timeRemaining;
    if (!((timeRemaining < 0.0f) ? (-timeRemaining > 0.00001f) : (timeRemaining > 0.00001f)) || pPath->time_remaining == 0.0f) {
        pPath->flags_u8 &= 0xFE;
    } else if (pPath->count_u8 >= 3 && (pThing->flagsU.flags_s & SITH_TF_COGLINKED)) {
        sithCog_ThingSendMessageEx(pThing, 0, SITHCOG_MSG_BLOCKED, 0, 0, 0, 0);
    }
}
/* --- member 4: sithPathMove_SkipToFrame --- */


void sithPathMove_SkipToFrame(SithThing *pThing, s32 frame, f32 velocity) {
    SithPathVelState *pathVelState = ((SithPathVelState *)&pThing->flags3U.flags3);
    u8 flags;

    pathVelState->cur_frame = (s8)frame;
    pathVelState->to_pos_s8 = (s8)frame;
    pathVelState->move_vel = velocity;
    flags = pathVelState->move_flags & 0xFB;
    pathVelState->move_flags = flags;
    if (sithCog_cutsceneSkipCountdown != -1 || (F5_PHYS0_PTR(ActorInputModeLatch, g_sithCog_pUiControlCog)->cutscene_skip_latch != 0 && F5_PHYS0_PTR(ActorInputModeLatch, g_sithCog_pUiControlCog)->mode_code_u8 == 0x1D)) {
        pathVelState->move_flags = flags | 0x40;
    } else {
        pathVelState->move_flags &= 0xBF;
    }
    if (!(pathVelState->move_flags & 0x40)) {
        sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_STARTMOVE);
        sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_MOVING);
    }
    sithPathMove_MoveToPos(pThing, pathVelState->to_pos_s32 + pathVelState->to_pos_s8 * 0x18);
}
/* --- member 5: sithPathMove_MoveToFrame --- */


void sithPathMove_MoveToFrame(SithThing *thingPtr, s32 frameIndex, f32 moveSpeedWord)
{
  SithPathMoveToFrameState *sub = ((SithPathMoveToFrameState *)&thingPtr->flags3U.flags3);
  sub->path_move_state |= 4;
  *(f32 *)&sub->move_speed_word = moveSpeedWord;
  if (sithCog_cutsceneSkipCountdown != -1)
  {
    sub->path_move_state |= 0x40;
  }
  else if (F5_PHYS0_PTR(ActorInputModeLatch, g_sithCog_pUiControlCog)->cutscene_skip_latch != 0 && F5_PHYS0_PTR(ActorInputModeLatch, g_sithCog_pUiControlCog)->mode_code_u8 == 0x1D)
  {
    sub->path_move_state |= 0x40;
  }
  else
  {
    sub->path_move_state &= ~0x40;
  }
  sub->frame_index = frameIndex;
  if (!(sub->path_move_state & 0x40))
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
    struct sSithPathMoveToFrameState *pPathMoveState = (struct sSithPathMoveToFrameState *)&actor->flags3U;

    pathFlagsByte = pPathMoveState->path_move_state | 0x12;
    pPathMoveState->path_move_state = pathFlagsByte;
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
    pPathMoveState->elapsedTime = 0;
    pPathMoveState->path_active = 0;
    pPathMoveState->path_move_state_f6_e = pPathMoveState->prev_frame;
    pPathMoveState->prev_frame = -1;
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
        ((struct sSithPathVelState *)pathMoveInfoPtr)->path_active = 0;
        ((struct sSithPathVelState *)pathMoveInfoPtr)->move_flags = (u8) (((struct sSithPathVelState *)pathMoveInfoPtr)->move_flags | 1);
        ((SithPhysicsInfo *)pathMoveInfoPtr)->angularVelocity.x = (f32) (deltaDistLength / ((SithPhysicsInfo *)pathMoveInfoPtr)->angularVelocity.y);
    }
    return ((SithPhysicsInfo *)pathMoveInfoPtr)->angularVelocity.x;
}
/* --- member 8: sithPathMove_Update --- */

void sithPathMove_Update(s32 pThing) {
    void *pPathMoveState;

    pPathMoveState = &F5_PTR(SithThing, pThing)->flags3U;
    if (((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state & 2) {
        sithPathMove_UpdateRotate(F5_PTR(SithThing, pThing));
    }
    if (((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state & 1) {
        sithPathMove_UpdateMove(F5_PTR(void, pThing));
    }
    if (!(((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state & 3)) {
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
  void *pPathMoveState;
  pPathMoveState = &F5_PTR(SithThing, pThing)->flags3U;
  ;
  if (((struct sSithPathVelState *)pPathMoveState)->move_flags & 4)
  {
    ((struct sSithPathVelState *)pPathMoveState)->prev_frame = ((struct sSithPathVelState *)pPathMoveState)->cur_frame;
    if (((struct sSithPathVelState *)pPathMoveState)->cur_frame == ((struct sSithPathVelState *)pPathMoveState)->to_pos_s8)
    {
      sithPathMove_Finish(pThing);
      return;
    }
    sithPathMove_FollowNextPath(F5_PTR(void, pThing));
    return;
  }
  ((struct sSithPathVelState *)pPathMoveState)->prev_frame = ((struct sSithPathVelState *)pPathMoveState)->cur_frame;
  sithPathMove_Finish(pThing);
}
/* --- member 11: sithPathMove_Finish --- */

void sithPathMove_Finish(void *thingPtrWord) {
    void *pathMoveInfoPtr;

    pathMoveInfoPtr = thingPtrWord + 0x184;
    ((struct sSithPathMoveToFrameState *)pathMoveInfoPtr)->move_speed_word = 0;
    ((struct sSithPathMoveToFrameState *)pathMoveInfoPtr)->frame_index = 0;
    ((struct sSithPathMoveToFrameState *)pathMoveInfoPtr)->path_move_state_f6_e = 0;
    ((struct sSithPathMoveToFrameState *)pathMoveInfoPtr)->path_active = 0;
    if (!(((struct sSithPathMoveToFrameState *)pathMoveInfoPtr)->path_move_state & 0x40)) {
        sithSoundClass_StopMode(thingPtrWord, SITHSOUNDCLASS_MOVING);
        sithSoundClass_PlayModeFirst(thingPtrWord, SITHSOUNDCLASS_STOPMOVE);
    }
    ((struct sSithPathMoveToFrameState *)pathMoveInfoPtr)->path_move_state = (u8) (((struct sSithPathMoveToFrameState *)pathMoveInfoPtr)->path_move_state & 0xA8);
    if (((SithThing *)thingPtrWord)->flagsU.flags_s & SITH_TF_COGLINKED) {
        sithCog_ThingSendMessageEx(thingPtrWord, 0, SITHCOG_MSG_ARRIVED, 0, 0, 0, 0);
    }
}
/* --- member 12: sithPathMove_PathMovePause --- */

s32 sithPathMove_PathMovePause(s32 pThing) {
    u8 pathModeByte;
    void *pPathMoveState;

    pPathMoveState = &F5_PTR(SithThing, pThing)->flags3U;
    pathModeByte = ((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state;
    if (!(pathModeByte & 3)) {
        return 0;
    }
    if (!(pathModeByte & 0x40)) {
        sithSoundClass_StopMode(pThing, SITHSOUNDCLASS_MOVING);
    }
    ((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state = ((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state | 0x80;
    return 1;
}
/* --- member 13: sithPathMove_PathMoveResume --- */

s32 sithPathMove_PathMoveResume(s32 pThing) {
    u8 pathModeByte;
    void *pPathMoveState;

    pPathMoveState = &F5_PTR(SithThing, pThing)->flags3U;
    pathModeByte = ((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state;
    if (!(pathModeByte & 0x80)) {
        return 0;
    }
    if (!(pathModeByte & 0x40)) {
        sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_MOVING);
    }
    ((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state = ((struct sSithPathMoveToFrameState *)pPathMoveState)->path_move_state & 0x7F;
    return 1;
}
/* --- member 14: sithPathMove_Create --- */


void sithPathMove_Create(SithPathFrameHolder *dstPathThingPtr, SithPathFrameHolder *srcPathThingPtr, void *xformCtxPtr) {
    f32 xformOffsetVec[16];
    SithPathFrameTable *pathTbl = &srcPathThingPtr->entry4870_ptr;
    SithPathFrameTable *pathTbl2 = &dstPathThingPtr->entry4870_ptr;
    SithPathFrameEntry *p;
    u32 i;

    p = (SithPathFrameEntry *)heap_alloc(pathTbl->numFrames * 0x18, 0);
    pathTbl2->ptr = (u32)p;
    c_memcpy(p, F5_PTR(SithPathFrameEntry, srcPathThingPtr->entry4870_ptr.ptr), pathTbl->numFrames * 0x18);
    pathTbl2->numFrames = pathTbl2->sizeFrames = pathTbl->numFrames;
    for (i = 0; i < (u32)pathTbl2->numFrames; i++) {
        SithPathFrameEntry *e = &F5_PTR(SithPathFrameEntry, pathTbl2->ptr)[i];
        xform_euler_wrap_trio(xformOffsetVec, xformCtxPtr, e->pyr);
        e->x += xformOffsetVec[0];
        e->y += xformOffsetVec[1];
        e->z += xformOffsetVec[2];
    }
    pathTbl2->curFrame = 1;
}