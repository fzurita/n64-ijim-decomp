/* MATCHING TIER-1 GROUP TU (27 fns): sithAIInstinct_Listen + sithAIInstinct_LookForTarget + sithAIInstinct_SenseDanger + sithAIInstinct_HoverDrift + sithAIInstinct_Talk + sithAIInstinct_RandomTurn + sithAIInstinct_Jump + sithAIInstinct_LobFire + sithAIInstinct_PrimaryFire + sithAIInstinct_AlternateFire + sithAIInstinct_CircleStrafe + sithAIInstinct_Dodge + sithAIInstinct_HitAndRun + sithAIInstinct_Retreat + sithAIInstinct_RandomMove + sithAIInstinct_HumanCombatMove + sithAIInstinct_Roam + sithAIInstinct_Flee + sithAIInstinct_BasicFallow + sithAIInstinct_WallCrawl + sithAIInstinct_SnakeMungeTestCheck + sithAIInstinct_SnakeFindMovePos + sithAIInstinct_SnakeFollow + sithAIInstinct_OpenDoors + sithAIInstinct_ReturnHome + sithAIInstinct_Hop + sithAIInstinct_FearGunshot
   union 0x4102c720..0x41033dcc (30380 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_ai_types.h"
#include "types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): sithAIInstinct_Listen --- */


extern f32 vec3_normalize();
extern s32 rand_next(void);
extern void sithAIMove_AISetLookPosEyeLevel();
extern s32 sithAIMove_AISetMovePos(void *, void *, f32);
extern void sithAIMove_AISetLookThing();
extern void sithAIMove_StopAIMovement();
extern s32 sithAIMove_AISetMoveTargetPos(void *, void *, f32);
extern void sithAIUtil_AISetMode();
extern s32 sithAIUtil_GetDistanceToTargetPos(void *, void *, void *, f32, f32, f32, void *, void *);
extern void sithAIUtil_AIPlaySoundMode();
extern s32 sithAIUtil_AIMoveToNextWpnt(void *, f32, f32, s32);
extern void * sithThing_GetThingParent();
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;

extern f32 time_accum_f;
extern f32 gate_thresh_f;
extern u8 sithCamera_bCutsceneDisabled;
extern u32 sithTime_curFrame;
extern void sithAIUtil_AIClearMode();
extern void sithAIUtil_UpdateTargetSight();
extern s32 sithAIAwareness_CreateEvent(void *, f32 *, s32, f32, SithThing *);
extern s32 sithAIUtil_GetDistanceToTarget(void *, void *, void *, f32, f32, f32, void *, void *);
extern void sithPhysics_ApplyForce();
extern s32 sithSoundClass_PlayModeRandom(void *a0, u32 a1);
extern void sithSoundMixer_StopAllSoundsThing(void *a0);
extern s32 sithSoundClass_PlayModeFirst(void *a0, u32 a1);
extern f32 rdroid_yVector3[3];
extern void xform_euler_wrap_pair(f32 *dst, f32 *src);
extern u32 sithCollision_FindSectorAtThing(s32, s32, s32, f32);
extern s32 sithAIUtil_CanWalk_ExplicitSector(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 sithAIUtil_CanWalk(F5_PTR_CELL(u32) *ctx_pp, s32 pt_arg, s32 mode_arg);
extern void sithAIMove_AIJump(void *arg0, void *arg1, f32 arg2);
extern rdVector3 def_plane_nrm_x;
extern s32 sithPuppet_PlayForceMoveMode(void *, s32, s32, f32);
extern s32 sithPuppet_IsAnyModeOnTrack();
extern void sithAIUtil_SetWeaponFireFlags(s32, s32 *);
extern s32 sithAIUtil_AIFire(SithAIControlBlock *, f32, f32, f32, f32, s32, s32, s32);
extern s32 sithAIUtil_IsLineOfFireClear();
extern f32 sithWeapon_GetWeaponMaxAimDistance();
extern s32 sithWeapon_HasWeaponSelected();
extern s32 sithWeapon_IsAiming(SithThing *);
extern void xform_euler_wrap_trio();
extern void sithAIUtil_UpdateGoalSight();
extern f32 vec3_length(rdVector3 *, ...);
extern s32 sithAIMove_StartSpecialMove();
extern void sithAIUtil_GetXYHeadingVector();
extern s32 sithAIUtil_MakePathPos(void *, void *, f32, f32, f32, s32, void *, void *);
extern f32 dot_class_signed_result();
extern s32 sithAI_ForceInstinctUpdate(SithAIControlBlock *, s32, u32);
extern s32 sithAI_HasInstinct(SithAIControlBlock *, s32);
extern s32 sithAI_EnableInstinct(SithAIControlBlock *, s32, s32);
extern s32 sithAIUtil_IsThingMoving(SithThing *);
extern s32 sithAIUtil_AIPauseMove(SithAIControlBlock *, s32);
extern s32 sithAIUtil_MakeRoamPos(SithAIControlBlock *, SithVec3Padded *, f32, f32, s32, s32, SithVec3Padded *);
extern void sithAI_EmitEvent(void *a0, s32 a1, s32 a2);
extern s32 sithAIUtil_CheckPathToPos(void *, s32, void *, s32, f32, f32, f32, void *, void *);
extern s32 sithAIUtil_SweepMoveToPathPos(void *a0, f32 *a1, f32 a2, f32 a3, f32 a4, s32 a5);
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern void sithAIUtil_AIGetMovePos(s32 arg0, s32 arg1, s32 arg2);
extern void sithAIMove_Unreachable(s32 arg0);
extern void sithThing_AttachThingToSurface(s32 arg0, s32 arg1, s32 arg2);
extern f32 g_sithAIInstinct_snakePathStepHeight;
extern f32 ai_move_backoff_distance;
extern f32 g_sithAIInstinct_snakeMinMoveDist;
extern void active_chain_node_record_table_build(SithThing *a0);
extern f32 sithPhysics_GetThingHeight(SithThing *a0);
extern s32 g_sithAIInstinct_snakeSearchMaxSteps;
extern f32 g_sithAIInstinct_snakeSearchStepAngle;
extern f32 g_sithAIInstinct_snakeSearchProbeDist;
extern f32 vec3_normalize_copy(void *a, void *b);
extern void sithAIMove_AISetLookPos(SithAIControlBlock *, rdVector3 *);
extern s32 sithSoundMixer_PlaySoundThing(u16, SithThing *, f32, f32, f32, u8);
extern f32 sithAIInstinct_snakePrevTurnSide;
extern f32 g_sithAIInstinct_snakeMoveSpeedScale;
extern f32 sithAIInstinct_snakeMaxTurnAngle;
extern f32 g_sithAIInstinct_snakeApproachYawSub;
extern f32 g_sithAIInstinct_snakeApproachYawAdd;
extern f32 snake_follow_turn_angle;
extern f32 g_sithAIInstinct_snakeTurnAngleAlt;
extern f32 g_sithAIInstinct_snakeRecoverTravelDist;
extern f32 g_sithAIInstinct_snakeApproachTravelDist;
extern f32 g_sithAIInstinct_snakeTurnTravelDist;
extern f32 g_sithAIInstinct_snakeAttackFarDist;
extern f32 g_sithAIInstinct_snakeFollowFarDist;
extern f32 g_sithAIInstinct_snakeAttackNearDist;
extern f32 g_sithAIInstinct_snakeFollowNearDist;
extern f32 sithAIInstinct_snakeTurnDotThresh;
extern f32 g_sithAIInstinct_snakeBehindDotThresh;
extern f32 sithAIInstinct_snakePrevDotFwd;
extern s32 sithPlayerActions_Activate();
extern void sithThing_DetachThing(void *);

s32 sithAIInstinct_Listen(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 eventType, SithThing *pThing) {
    Mtx4f firstProbePosVec;
    Mtx4f secondProbePosVec;
    Mtx4f thingVec;
    Mtx4f toDest;
    f32 firstTargetDistFloat;
    f32 secondTargetDistFloat;
    s32 targetFoundFlagWord;
    SithThing *thing;
    SithAiPerceptionState *listenAlertState;
    f32 alertListenLevel;

    if (!(pLocal->modeU.mode & SITHAI_MODE_SEARCHING)) {
        return 0;
    }
    if (pThing != 0 && (pThing->flagsU.flags & SITH_TF_DISABLED)) {
        return 0;
    }

    thing = F5_PTR(SithThing, pLocal->pOwner);
    alertListenLevel = 0.0f;
    listenAlertState = &pLocal->awareness;

    switch (eventType) {
    case SITHAI_EVENT_HIT_SECTOR:
    case SITHAI_EVENT_TOUCHED:
        if (pState->aParams[0] == 0.0f) {
            if (eventType == 1) {
                sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_SURPRISE);
            } else {
                sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_CURIOUS);
            }
            pState->aParams[0] = 0.1f;
        }
        if (pThing != 0) {
            SithThing *thing3;
            thingVec.m[0] = pThing->pos.x;
            thingVec.m[1] = pThing->pos.y;
            thingVec.m[2] = pThing->pos.z;
            thing3 = sithThing_GetThingParent(pThing);
            if (eventType == 1) {
                if ((f32)rand_next() * 0.00003051f > pInstinct->fltArg[1]) {
                    sithAIMove_AISetLookThing(pLocal, thing3);
                    return 0;
                }
                if (pLocal->modeU.mode & (SITHAI_MODE_INSTINCTUSEWPNTS | SITHAI_MODE_HUNTING)) {
                    sithAIUtil_AISetMode(pLocal, 0x800000);
                    pLocal->pTargetThing = (u32)*F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing));
                    if (sithAIUtil_AIMoveToNextWpnt(pLocal, 1.7f, 0.0f, 0) != 0) {
                        return 1;
                    }
                    break;
                }
                sithAIMove_AISetLookThing(pLocal, thing3);
                sithAIMove_AISetMovePos(pLocal, ((rdVector3 *)&thing3->pos), 1.7f);
                return 1;
            }
            if (eventType == 4) {
                if (thing3->type == SITH_THING_PLAYER) {
                    sithAIMove_StopAIMovement(pLocal);
                    sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&thing3->pos));
                    return 0;
                }
                if ((f32)rand_next() * 0.00003051f > pInstinct->fltArg[1]) {
                    sithAIMove_AISetLookThing(pLocal, thing3);
                    return 0;
                }
                if (pLocal->modeU.mode & (SITHAI_MODE_INSTINCTUSEWPNTS | SITHAI_MODE_HUNTING)) {
                    sithAIUtil_AIMoveToNextWpnt(pLocal, pLocal->moveSpeed, 0.0f, 0);
                    return 0;
                }
                {
                    SithThing *thing2 = F5_PTR(SithThing, pLocal->pOwner);
                    toDest.m[0] = thing2->pos.x - thing3->pos.x;
                    toDest.m[1] = thing2->pos.y - thing3->pos.y;
                    toDest.m[2] = thing2->pos.z - thing3->pos.z;
                    vec3_normalize((rdVector3 *)&toDest);
                    if (toDest.m[0] * pLocal->moveDirection.x + toDest.m[1] * pLocal->moveDirection.y + toDest.m[2] * pLocal->moveDirection.z < 0.0f) {
                        f32 scl = pInstinct->fltArg[2];
                        f32 sx = toDest.m[0] * scl;
                        f32 sy = toDest.m[1] * scl;
                        f32 sz = toDest.m[2] * scl;
                        SithThing *p = F5_PTR(SithThing, pLocal->pOwner);
                        toDest.m[0] = sx;
                        toDest.m[1] = sy;
                        toDest.m[2] = sz;
                        toDest.m[0] = sx + p->pos.x;
                        toDest.m[1] = sy + p->pos.y;
                        toDest.m[2] = sz + p->pos.z;
                        sithAIMove_StopAIMovement(pLocal);
                        sithAIMove_AISetLookPosEyeLevel(pLocal, (rdVector3 *)&toDest);
                        sithAIMove_AISetMoveTargetPos(pLocal, (rdVector3 *)&toDest, 0.75f);
                    }
                    return 0;
                }
            }
        }
        return 0;
    case SITHAI_EVENT_SOUND:
        if (thing->flags2U.flags2 & SITH_AF_DEAF) {
            return 0;
        }
        if (!(listenAlertState->eventMask & 1)) {
            return 0;
        }
        if ((f32)rand_next() * 0.00003051f < pInstinct->fltArg[0]) {
            s32 bFoundAlertPos = 0;
            SithThing *thing3 = F5_PTR(SithThing, listenAlertState->transmittingThings[0]);
            s32 bHasTargetPos = 0;
            s32 fp = 0;
            targetFoundFlagWord = 0;
            if (thing3 != 0 && (thing3->flags2U.flags2 & SITH_AF_INVISIBLE)) {
                return 0;
            }
            {
                rdVector3 *s3 = ((rdVector3 *)&thing->pos);
                s32 dist = sithAIUtil_GetDistanceToTargetPos(thing, s3, &listenAlertState->pos[0], -1.0f, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance, 0, &firstProbePosVec, &firstTargetDistFloat);
                if (firstTargetDistFloat <= F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->heardDistance) {
                    s32 targetDistResult;
                    if (thing3 != 0 && thing3->type != SITH_THING_FREE) {
                        targetDistResult = sithAIUtil_GetDistanceToTargetPos(thing, s3, ((rdVector3 *)&thing3->pos), -1.0f, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance, 0, &secondProbePosVec, &secondTargetDistFloat);
                    } else {
                        targetDistResult = 3;
                    }
                    if (thing3 != 0 && thing3->type != SITH_THING_FREE && (pLocal->modeU.mode & (SITHAI_MODE_INSTINCTUSEWPNTS | SITHAI_MODE_HUNTING))) {
                        targetFoundFlagWord = 1;
                    } else if (targetDistResult == 0) {
                        pLocal->alertPos.x = thing3->pos.x;
                        pLocal->alertPos.y = thing3->pos.y;
                        pLocal->alertPos.z = thing3->pos.z;
                        bFoundAlertPos = 1;
                        bHasTargetPos = 1;
                        alertListenLevel = listenAlertState->level[0];
                    } else if (dist == 0) {
                        pLocal->alertPos.x = listenAlertState->pos[0].x;
                        pLocal->alertPos.y = listenAlertState->pos[0].y;
                        pLocal->alertPos.z = listenAlertState->pos[0].z;
                        bFoundAlertPos = 1;
                        bHasTargetPos = 1;
                        alertListenLevel = listenAlertState->level[0];
                    } else if (thing3 != 0) {
                        if (!(pLocal->modeU.mode & SITHAI_MODE_HUNTING)) {
                            alertListenLevel = listenAlertState->level[0];
                            fp = 1;
                            bHasTargetPos = 1;
                        }
                    }
                    if ((fp | bFoundAlertPos) || (bHasTargetPos | targetFoundFlagWord)) {
                        if (thing3 != 0 && thing3->type != SITH_THING_FREE) {
                            s32 b1 = (*F5_PTR(u16, thing3->inSector.pInSector) & 2) != 0;
                            s32 b2 = (*((u16 *)F5_PTR(SithThing, pLocal->pOwner)->inSector.pInSector) & 2) != 0;
                            if (b1 && !b2) {
                                return 0;
                            }
                            if (!b1 && b2) {
                                return 0;
                            }
                        }
                        if (pState->aParams[0] < alertListenLevel) {
                            pState->aParams[0] = alertListenLevel;
                        }
                        sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_CURIOUS);
                        if (fp != 0) {
                            sithAIMove_StopAIMovement(pLocal);
                        }
                        if (bFoundAlertPos != 0 && (f32)rand_next() * 0.00003051f <= pInstinct->fltArg[1]) {
                            sithAIMove_AISetMovePos(pLocal, ((rdVector3 *)&pLocal->alertPos), 0.75f);
                        }
                        if (bHasTargetPos != 0) {
                            sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&pLocal->alertPos));
                        }
                        if (targetFoundFlagWord != 0) {
                            if ((f32)rand_next() * 0.00003051f <= pInstinct->fltArg[1]) {
                                sithAIUtil_AISetMode(pLocal, 0x800000);
                                pLocal->pTargetThing = (u32)*F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing));
                                sithAIUtil_AIMoveToNextWpnt(pLocal, 1.7f, 0.0f, 0);
                            }
                            return 0;
                        }
                    }
                }
            }
        }
        break;
    }
    return 0;
}
/* --- member 1: sithAIInstinct_LookForTarget --- */

s32 sithAIInstinct_LookForTarget(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, s32 eventType, u32 pObjectWord) {
    if (eventType == 0x100) {
        if (pObjectWord != 0 && (pLocal->modeU.mode & SITHAI_MODE_HUNTING) && !(pObjectWord & 0x800000)) {
            pState->aParams[0] = time_accum_f;
        }
    }
    if (eventType != 0) {
        return 0;
    }
    if (sithCamera_bCutsceneDisabled == 1) {
        return 0;
    }
    if (pLocal->modeU.mode & SITHAI_MODE_HUNTING) {
        SithThing *t = F5_PTR(SithThing, pLocal->pTargetThing);
        f32 dt = pInstinct->fltArg[3];
        if (t == 0) {
            goto clear_800000;
        }
        if (dt == 0.0f) {
            dt = 20.0f;
        }
        if (pState->aParams[0] + dt < time_accum_f) {
clear_800000:
            sithAIUtil_AIClearMode(pLocal, 0x800000);
        } else if (!((F5_PTR_LOAD(&pLocal->pOwner, SithThing))->flags2U.flags2 & SITH_AF_HUMAN) && (t->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE))) {
            sithAIUtil_AIClearMode(pLocal, 0x800000);
        }
    }
    if (pLocal->modeU.mode & SITHAI_MODE_ACTIVE) {
        if (((u32)pInstinct->intArg[1]) == 0) {
            return 0;
        }
        if ((f32)(pLocal->msecAttackStart + ((u32)pInstinct->intArg[1])) < gate_thresh_f) {
            sithAIUtil_AISetMode(pLocal, 4);
            if (pLocal->modeU.mode & SITHAI_MODE_INSTINCTUSEWPNTS) {
#ifdef PC_PORT
                /* On N64 reading NULL pTargetThing silently reads RDRAM physical 0; on x86-64 it faults. */
                if (!((F5_PTR_LOAD(&pLocal->pOwner, SithThing))->flags2U.flags2 & SITH_AF_HUMAN) && pLocal->pTargetThing != 0 && (F5_PTR(SithThing, pLocal->pTargetThing)->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE))) {
#else
                if (!((F5_PTR_LOAD(&pLocal->pOwner, SithThing))->flags2U.flags2 & SITH_AF_HUMAN) && (F5_PTR(SithThing, pLocal->pTargetThing)->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE))) {
#endif
                    return 0;
                }
                sithAIUtil_AISetMode(pLocal, 0x800000);
                sithAIUtil_AIMoveToNextWpnt(pLocal, 1.7f, 0.0f, 0);
            }
            return 1;
        }
        return 0;
    }
    if (pLocal->modeU.mode & SITHAI_MODE_SEARCHING) {
        SithThing *t;
        pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
        if ((F5_PTR_LOAD(&pLocal->pOwner, SithThing))->flags2U.flags2 & SITH_AF_BLIND) {
            return 0;
        }
        t = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
        pLocal->pTargetThing = (u32)t;
        if (t == 0 || (t->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) || (t->type == SITH_THING_PLAYER && (t->flags2U.flags2 & SITH_AF_CONTROLSDISABLED))) {
            pLocal->pTargetThing = 0;
            return 0;
        }
        if (!((F5_PTR_LOAD(&pLocal->pOwner, SithThing))->flags2U.flags2 & SITH_AF_HUMAN) && !((F5_PTR_LOAD(&pLocal->pOwner, SithThing))->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE)) && (F5_PTR(SithThing, pLocal->pTargetThing)->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE))) {
            pLocal->pTargetThing = 0;
            return 0;
        }
        sithAIUtil_UpdateTargetSight(pLocal, 0);
        if (pLocal->targetSightState == 0) {
            SithThing *prev = F5_PTR(SithThing, pLocal->pGoalThing);
            if (prev == F5_PTR(SithThing, pLocal->pTargetThing)) {
                {
                    u32 c = sithTime_curFrame;
                    pLocal->targetPos.x = pLocal->toTarget.x;
                    pLocal->targetPos.y = pLocal->toTarget.y;
                    pLocal->targetPos.z = pLocal->toTarget.z;
                    pLocal->targetDistance = pLocal->distance;
                    pLocal->goalFrameStamp = c;
                }
                pLocal->goalPos.x = prev->pos.x;
                pLocal->goalPos.y = prev->pos.y;
                pLocal->goalPos.z = prev->pos.z;
                pLocal->targetSightState2 = 0;
                pLocal->targetPosSnap.x = prev->pos.x;
                pLocal->targetPosSnap.y = prev->pos.y;
                pLocal->targetPosSnap.z = prev->pos.z;
            }
            if (pInstinct->fltArg[2] != 0.0f) {
                sithAIMove_AISetLookThing(pLocal, F5_PTR(SithThing, pLocal->pTargetThing));
                return 0;
            }
            sithAIUtil_AISetMode(pLocal, 2);
            if (!(pLocal->submodeU.submode & SITHAI_SUBMODE_CONTINUOUSWPNTMOTION)) {
                sithAIUtil_AIClearMode(pLocal, 0x4000000);
            }
            sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_ALERT);
            sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_ACTIVATE);
            sithAIAwareness_CreateEvent(((void *)F5_PTR(SithThing, pLocal->pTargetThing)->inSector.pInSector), ((f32 *)&(F5_PTR_LOAD(&pLocal->pOwner, SithThing))->pos), 0, 1.5f, F5_PTR(SithThing, pLocal->pTargetThing));
            F5_PTR_STORE(&pLocal->pGoalThing, SithThing, F5_PTR(SithThing, pLocal->pTargetThing));
            return 1;
        } else if (pInstinct->fltArg[0] == 0.0f) {
            pInstinct->fltArg[0] = 500.0f;
        }
    }
    return 0;
}
/* --- member 2: sithAIInstinct_SenseDanger --- */

s32 sithAIInstinct_SenseDanger(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 event, void *pThing) {
    f32 toTarget[16];
    u32 distance;
    SithThing *pOwner = F5_PTR(SithThing, pLocal->pOwner);
    SithAiPerceptionState *pAISector = &pLocal->awareness;

    if (event == 0 && pInstinct->intArg[0] != 0) {
        pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
    }
    if (pLocal->modeU.mode & SITHAI_MODE_FLEEING) {
        return 0;
    }
    if (!(pLocal->modeU.mode & SITHAI_MODE_SEARCHING)) {
        return 0;
    }
    switch (event) {
    case SITHAI_EVENT_HIT_SECTOR:
        {
        if ((f32)rand_next() * 3.051e-05f > pInstinct->fltArg[3]) {
            return 0;
        }
        sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_SURPRISE);
        if (pThing != 0) {
            F5_PTR_STORE(&pLocal->pFleeFromThing, SithThing, sithThing_GetThingParent(pThing));
        }
        sithAIUtil_AISetMode(pLocal, 0x800);
        return 1;
        break;
    }
    case SITHAI_EVENT_SOUND:
        {
        if (pAISector->eventMask & 4) {
            SithThing *pDanger;
            if (pAISector->level[2] <= pInstinct->fltArg[1]) {
                return 0;
            }
            pDanger = F5_PTR(SithThing, pAISector->transmittingThings[2]);
            if (pDanger == 0) {
                return 0;
            }
            if (pDanger == (SithThing *)F5_PTR(SithThing, pLocal->pOwner)) {
                return 0;
            }
            if (sithAIUtil_GetDistanceToTarget(pOwner, ((f32 *)&pOwner->pos), pDanger, -1.0f, (((f32 *)F5_PTR(void, pLocal->ai_class_or_instinct_recs_ptr))[6]), 0, toTarget, &distance) == 0) {
                F5_PTR_STORE(&pLocal->pFleeFromThing, SithThing, pDanger);
                if (!(pLocal->modeU.mode & SITHAI_MODE_FLEEING)) {
                    sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_FEAR);
                    sithAIAwareness_CreateEvent(((void *)F5_PTR(SithThing, pLocal->pOwner)->inSector.pInSector), ((f32 *)&F5_PTR(SithThing, pLocal->pOwner)->pos), 2, 4.0f, F5_PTR(SithThing, pLocal->pOwner));
                }
                sithAIUtil_AISetMode(pLocal, 0x800);
                return 1;
            }
        }
        break;
    }
    case SITHAI_EVENT_NONE:
        {
        if ((f32)rand_next() * 3.051e-05f > pInstinct->fltArg[2]) {
            return 0;
        }
        {
            SithThing *pTargetThing = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
            pLocal->pTargetThing = (u32)pTargetThing;
            if (pTargetThing == 0 || (pTargetThing->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) || (pTargetThing->type == SITH_THING_PLAYER && (pTargetThing->flags2U.flags2 & SITH_AF_CONTROLSDISABLED))) {
                pLocal->pTargetThing = 0;
                return 0;
            }
            sithAIUtil_UpdateTargetSight(pLocal, 0);
            if (pLocal->targetSightState == 0) {
                sithAIUtil_AISetMode(pLocal, 0x800);
                sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_FEAR);
                sithAIAwareness_CreateEvent(((void *)F5_PTR(SithThing, pLocal->pOwner)->inSector.pInSector), ((f32 *)&F5_PTR(SithThing, pLocal->pOwner)->pos), 1, 3.0f, F5_PTR(SithThing, pLocal->pOwner));
                F5_PTR_STORE(&pLocal->pFleeFromThing, SithThing, F5_PTR(SithThing, pLocal->pTargetThing));
            }
        }
        break;
    }
    }
    return 0;
}
/* --- member 3: sithAIInstinct_HoverDrift --- */

s32 sithAIInstinct_HoverDrift(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState) {
    f32 direction[16];
    f32 curForce[16];
    f32 curSpread;

    if (!(F5_PTR(SithThing, pLocal->pOwner)->flags3U.flags3 & SITH_PF_FLY)) {
        return 0;
    }
    curSpread = pInstinct->fltArg[0];
    curSpread += curSpread * ((f32)rand_next() * 3.051e-05f - 0.5f);
    pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)(s32)curSpread);
    if ((pLocal->modeU.mode & SITHAI_MODE_MOVING) || (F5_PTR(SithThing, pLocal->pOwner)->flags2U.flags2 & SITH_AF_IMMOBILE)) {
        return 0;
    }
    direction[0] = 2.0f * ((f32)rand_next() * 3.051e-05f - 0.5f);
    direction[1] = 2.0f * ((f32)rand_next() * 3.051e-05f - 0.5f);
    direction[2] = 2.0f * ((f32)rand_next() * 3.051e-05f - 0.5f);
    curForce[0] = direction[0] * (pInstinct->fltArg[1] * ((f32)rand_next() * 3.051e-05f));
    curForce[1] = direction[1] * (pInstinct->fltArg[1] * ((f32)rand_next() * 3.051e-05f));
    curForce[2] = direction[2] * (pInstinct->fltArg[1] * ((f32)rand_next() * 3.051e-05f));
    sithPhysics_ApplyForce(F5_PTR(SithThing, pLocal->pOwner), curForce);
    return 0;
}
/* --- member 4: sithAIInstinct_Talk --- */
/* MATCHING TIER-1 C FUNCTION: sithAIInstinct_Talk @ 0x4102d6e0 (996 B, profile=gcc295_fpfix_o2_r4k_asn64) */


s32 sithAIInstinct_Talk(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 eventType, SithThing *pObjectWord)
{
  SithThing *a4 = pObjectWord;
  f32 talkChance = pInstinct->fltArg[1];
  f32 talkIntervalSec = pInstinct->fltArg[0];
  f32 cooldownEndTime = -1.0f;
  u32 bit1 = 0;
  s32 ret = 0;
  s32 ok = 0;
  f32 cooldownSec = pInstinct->fltArg[2];
  SithThing *inner = F5_PTR(SithThing, pLocal->pOwner);
  u32 mask0;
  if (cooldownSec != 0.0f)
  {
    cooldownEndTime = pState->aParams[0] + cooldownSec;
  }
  switch (eventType)
  {
    case SITHAI_EVENT_NONE:
    {
      u32 bit2;
      mask0 = 0x100000;
      if (pLocal->modeU.mode & mask0)
      {
        talkChance += talkChance;
        talkIntervalSec *= 0.5f;
      }
      talkIntervalSec *= 1000.0f;
      pState->msecNextUpdate = (u32) (gate_thresh_f + ((f32) ((s32) talkIntervalSec)));
      if (time_accum_f < cooldownEndTime)
      {
        return 0;
      }
      if ((F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing)) != 0)
      {
        bit1 = (*(F5_PTR_LOAD(&(F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->inSector.sectorIndex, u16)) >> 1) & 1;
      }
      bit2 = ((*((u16 *)F5_PTR(SithThing, pLocal->pOwner)->inSector.pInSector)) >> 1) & 1;
      if (bit1 && (!bit2))
      {
        return 0;
      }
      if ((!bit1) && bit2)
      {
        return 0;
      }
      {
        f32 scale = 3.051e-05f;
        if ((((f32) rand_next()) * scale) < talkChance)
        {
          f32 ratio = inner->health / inner->maxHealth;
          u32 flg = pLocal->modeU.mode;
          if (!(flg & 0x200))
          {
            ok = sithSoundClass_PlayModeRandom(inner, SITHSOUNDCLASS_IDLE);
          }
          else
            if (flg & 0x800)
          {
            if (ratio > 0.5f)
            {
              ok = sithSoundClass_PlayModeRandom(inner, SITHSOUNDCLASS_GLOAT);
            }
            else
            {
              ok = sithSoundClass_PlayModeRandom(inner, SITHSOUNDCLASS_FEAR);
            }
          }
          else
            if (flg & 0x100000)
          {
            if ((((f32) rand_next()) * scale) < 0.6f)
            {
              ok = sithSoundClass_PlayModeFirst(F5_PTR(SithThing, pLocal->pOwner), SITHSOUNDCLASS_RESERVED8);
            }
            else
              if (ratio > 0.25f)
            {
              ok = sithSoundClass_PlayModeRandom(F5_PTR(SithThing, pLocal->pOwner), SITHSOUNDCLASS_GLOAT);
            }
            else
            {
              ok = sithSoundClass_PlayModeRandom(F5_PTR(SithThing, pLocal->pOwner), SITHSOUNDCLASS_FEAR);
            }
          }
          else
            if (!(flg & 0x400))
          {
            ok = sithSoundClass_PlayModeRandom(inner, SITHSOUNDCLASS_SEARCH);
          }
          else
            if (ratio < 0.25f)
          {
            ok = sithSoundClass_PlayModeRandom(inner, SITHSOUNDCLASS_FEAR);
          }
          else
          {
            ok = sithSoundClass_PlayModeRandom(inner, SITHSOUNDCLASS_BOAST);
          }
        }
      }
      break;
    }

    case SITHAI_EVENT_MODECHANGED:
      {
      u32 t = pLocal->modeU.mode & 0x100000;
      if (t) {
        t = ((u32) a4) & 0x100000;
        if (!t)
    {
      sithSoundMixer_StopAllSoundsThing(inner);
      ok = sithSoundClass_PlayModeFirst(F5_PTR(SithThing, pLocal->pOwner), SITHSOUNDCLASS_RESERVED8);
      }
    }
    }
      break;

    case SITHAI_EVENT_TOUCHED:
      if (!(pLocal->modeU.mode & SITHAI_MODE_SEARCHING))
    {
      return 0;
    }
      if (time_accum_f < cooldownEndTime)
    {
      return 0;
    }
      if (a4 == 0)
    {
      return 0;
    }
      if ((a4->type == SITH_THING_PLAYER) || (a4->type == SITH_THING_ACTOR))
    {
      if ((((f32) rand_next()) * 3.051e-05f) < talkChance)
      {
        ok = sithSoundClass_PlayModeRandom(F5_PTR(SithThing, pLocal->pOwner), SITHSOUNDCLASS_ALERT);
      }
    }
      break;

    case SITHAI_EVENT_TALK:
      if (time_accum_f < cooldownEndTime)
    {
      return 0;
    }
      ok = sithSoundClass_PlayModeRandom(inner, (u32) a4);
      ret = 1;
      break;

    default:
      return 0;

  }

  if (ok != 0)
  {
    pState->aParams[0] = time_accum_f;
  }
  return ret;
}

/* --- member 5: sithAIInstinct_RandomTurn --- */


s32 sithAIInstinct_RandomTurn(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState) {
    f32 randomPyr[16];
    f32 dir[16];
    f32 lookPos[16];
    f32 toTarget[16];
    u32 distToLook;
    f32 z;
    SithThing *sub;

    if (pInstinct->intArg[0] == 0) {
        pState->msecNextUpdate = (u32)(gate_thresh_f + 5000.0f);
    } else {
        pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
    }

    if ((pLocal->modeU.mode & SITHAI_MODE_SEARCHING) == 0) {
        return 0;
    }

    z = 0.0f;
    randomPyr[2] = z;
    randomPyr[1] = z;
    randomPyr[0] = z;
    randomPyr[1] = (f32)rand_next() * 3.051e-05f * 360.0f;
    dir[0] = rdroid_yVector3[0];
    dir[1] = rdroid_yVector3[1];
    dir[2] = rdroid_yVector3[2];
    xform_euler_wrap_pair(dir, randomPyr);

    sub = F5_PTR(SithThing, pLocal->pOwner);
    lookPos[0] = sub->pos.x + dir[0] * pInstinct->fltArg[1];
    lookPos[1] = sub->pos.y + dir[1] * pInstinct->fltArg[1];
    lookPos[2] = sub->pos.z + dir[2] * pInstinct->fltArg[1];

    if (sithAIUtil_GetDistanceToTargetPos(sub, ((f32 *)&sub->pos), lookPos, -1.0f, pInstinct->fltArg[1], z, toTarget, &distToLook) == 0) {
        sithAIMove_AISetLookPosEyeLevel(pLocal, lookPos);
    }
    return 1;
}
/* --- member 6: sithAIInstinct_Jump --- */


s32 sithAIInstinct_Jump(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 eventTypeWord) {
    SithVec3Padded vec;
    SithVec3Padded curjumpPos;
    u8 flag;
    SithThing *sub;
    s32 res;

    sub = F5_PTR(SithThing, pLocal->pOwner);
    res = sub->inSector.sectorIndex;
    if (sub->attachFlags == 0) {
        return 0;
    }
    if (!(pLocal->modeU.mode & SITHAI_MODE_MOVING)) {
        return 0;
    }
    if (sub->flags_u8 != 0) {
        return 0;
    }
    if ((sub->physVelX * pLocal->targetPos.x + sub->physVelY * pLocal->targetPos.y + sub->physVelZ * pLocal->targetPos.z) > 0.02f) {
        return 0;
    }
    if (gate_thresh_f < pState->aParams[0]) {
        return 0;
    }
    pState->aParams[0] = gate_thresh_f + pInstinct->fltArg[0];

    switch (eventTypeWord) {
    case SITHAI_EVENT_TOUCHED:
    case SITHAI_EVENT_HIT_WALL:
        vec.x = sub->pos.x + def_plane_nrm_x.x * pInstinct->fltArg[1];
        vec.y = sub->pos.y + def_plane_nrm_x.y * pInstinct->fltArg[1];
        vec.z = sub->pos.z + def_plane_nrm_x.z * pInstinct->fltArg[1];
        res = sithCollision_FindSectorAtThing(res, (s32)((rdVector3 *)&sub->pos), (s32)&vec, 0.0f);
        if (res == 0) {
            return 0;
        }
        curjumpPos.x = vec.x + pLocal->moveDirection.x * 0.1f;
        curjumpPos.y = vec.y + pLocal->moveDirection.y * 0.1f;
        curjumpPos.z = vec.z;
        res = sithCollision_FindSectorAtThing(res, (s32)&vec, (s32)&curjumpPos, 0.0f);
        if (res == 0) {
            return 0;
        }
        if (sithAIUtil_CanWalk_ExplicitSector((s32)pLocal, (s32)&curjumpPos, res, (s32)&flag) == 1 && flag != 0) {
            sithAIMove_AIJump(pLocal, &curjumpPos, 1.0f);
        }
        break;
    case SITHAI_EVENT_HIT_CLIFF:
        curjumpPos.x = sub->pos.x + pLocal->moveDirection.x * pInstinct->fltArg[2];
        curjumpPos.y = sub->pos.y + pLocal->moveDirection.y * pInstinct->fltArg[2];
        curjumpPos.z = sub->pos.z + pLocal->moveDirection.z * pInstinct->fltArg[2];
        if (sithAIUtil_CanWalk((F5_PTR_CELL(u32) *)pLocal, (s32)&curjumpPos, 0) != 0) {
            sub->physVelX += pLocal->moveDirection.x * 0.1f;
            sub->physVelY += pLocal->moveDirection.y * 0.1f;
            sub->physVelZ += pLocal->moveDirection.z * 0.1f;
            sithAIMove_AIJump(pLocal, ((rdVector3 *)&pLocal->movePos), 1.0f);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
/* --- member 7: sithAIInstinct_LobFire --- */

s32 sithAIInstinct_LobFire(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState) {
    s32 fireFlags = 2;
    SithThing *tgt;

    tgt = F5_PTR(SithThing, pLocal->pTargetThing);
    if (F5_PTR(SithThing, pLocal->pOwner)->flags_u8 != 0) {
        return 0;
    }
    if (tgt == 0 || (tgt->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) || (tgt->type == SITH_THING_PLAYER && (tgt->flags2U.flags2 & SITH_AF_CONTROLSDISABLED))) {
        if (tgt != 0 && (tgt->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING)) && (pLocal->modeU.mode & SITHAI_MODE_TARGETVISIBLE)) {
            sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_VICTORY);
            sithPuppet_PlayForceMoveMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_VICTORY, 0, 0);
        }
        sithAIUtil_AISetMode(pLocal, 4);
        pLocal->pTargetThing = 0;
        return 1;
    }
    if (sithPuppet_IsAnyModeOnTrack(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_FIRE, SITHPUPPETSUBMODE_FIRE4) != 0) {
        pState->msecNextUpdate = (u32)(gate_thresh_f + 150.0f);
    } else {
        s32 weaponNum = pInstinct->intArg[6];
        if ((f32)rand_next() * 3.051e-05f < pInstinct->fltArg[5]) {
            weaponNum++;
        }
        sithAIUtil_SetWeaponFireFlags(weaponNum, &fireFlags);
        if (sithAIUtil_AIFire(pLocal, pInstinct->fltArg[2], pInstinct->fltArg[3], pInstinct->fltArg[1], pInstinct->fltArg[4], weaponNum, fireFlags, 1) != 0) {
            pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
            pLocal->msecFireWaitTime = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
        } else {
            sithAIMove_AISetLookThing(pLocal, tgt);
            pState->msecNextUpdate = (u32)(gate_thresh_f + 500.0f);
        }
    }
    return 0;
}
/* --- member 8: sithAIInstinct_PrimaryFire --- */

#define ABS_F(x) (((f32)(x) < 0.0f) ? -(x) : (x))


s32 sithAIInstinct_PrimaryFire(SithAIControlBlock *brain, SithAIInstinct *cfg, SithAIInstinctState *out) {
    f32 vec[3];
    
    s32 flags = 0x10;
    s32 bflags = brain->modeU.mode_s;
    SithThing *actor = F5_PTR(SithThing, brain->pOwner);
    SithThing *tgt;
    s32 mode;
    s32 burst;
    f32 p14;
    f32 p1C;

    if (bflags & 0x800) {
        return 0;
    }
    if (actor->flags_u8 != 0) {
        return 0;
    }
    tgt = F5_PTR(SithThing, brain->pTargetThing);
    if (tgt == NULL) {
        sithAIUtil_AISetMode(brain, 4);
        brain->pTargetThing = NULL;
        return 1;
    }
    if ((tgt->flagsU.flags_s & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) || (tgt->type == SITH_THING_PLAYER && (tgt->flags2U.flags2_s & SITH_AF_CONTROLSDISABLED))) {
        if ((tgt->flagsU.flags_s & (SITH_TF_DESTROYED | SITH_TF_DYING)) && (bflags & 0x400)) {
            sithAIUtil_AIPlaySoundMode(brain, SITHSOUNDCLASS_VICTORY);
            sithPuppet_PlayForceMoveMode(F5_PTR(SithThing, brain->pOwner), SITHPUPPETSUBMODE_VICTORY, 0, 0.0f);
        }
        sithAIUtil_AISetMode(brain, 4);
        brain->pTargetThing = NULL;
        return 1;
    }
    if (sithPuppet_IsAnyModeOnTrack(F5_PTR(SithThing, brain->pOwner), SITHPUPPETSUBMODE_FIRE, SITHPUPPETSUBMODE_FIRE4) != 0) {
        out->msecNextUpdate = (u32)(gate_thresh_f + 250.0f);
        return 0;
    }
    if (cfg->fltArg[17] != 0.0f) {
        vec[0] = actor->orient.rvec.y;
        vec[1] = actor->orient.lvec.y;
        vec[2] = actor->orient.uvec.y;
        if (brain->toTarget.x * vec[0] + brain->toTarget.y * vec[1] + brain->toTarget.z * vec[2] > cfg->fltArg[17]) {
            if (cfg->fltArg[16] == 0.0f) {
                sithAIMove_AISetLookThing(brain, F5_PTR(SithThing, brain->pTargetThing));
            }
            return 0;
        }
    }
    if (cfg->fltArg[6] != 0.0f && (f32)rand_next() * 0.00003051f <= cfg->fltArg[6]) {
        flags |= 1;
    }
    mode = cfg->intArg[11];
    if (brain->modeU.mode_s & SITHAI_MODE_MOVING) {
        switch (cfg->intArg[14]) {
            case SITHAI_FIREWHILEMOVING_NO_ANIM:
                mode = -1;
                break;
            case SITHAI_FIREWHILEMOVING_SUPPRESS:
                sithAIUtil_UpdateTargetSight(brain, 0);
                return 0;
        }
    } else if (cfg->fltArg[10] != 0.0f) {
        f32 f48 = cfg->fltArg[15];
        if (f48 != 0.0f) {
            sithAIUtil_UpdateTargetSight(brain, 0);
            if (brain->distance > f48) {
                mode = cfg->intArg[11] + 1;
            }
        } else {
            mode++;
        }
    }
    if (mode == cfg->intArg[11] && cfg->fltArg[7] != 0.0f && (f32)rand_next() * 0.00003051f <= cfg->fltArg[7]) {
        mode = cfg->intArg[11] + 1;
    }
    sithAIUtil_SetWeaponFireFlags(mode, &flags);
    burst = cfg->intArg[8];
    if (burst == 0) {
        burst = 1;
    }
    if (brain->modeU.mode_s & 0x100000) {
        burst *= (rand_next() % (6 - ABS_F(burst))) + ABS_F(burst);
    } else if (burst < 0) {
        burst = (rand_next() % ABS_F(burst)) + 1;
    }
    p14 = cfg->fltArg[2];
    p1C = cfg->fltArg[4];
    if (sithWeapon_HasWeaponSelected(actor) != 0) {
        p14 = sithWeapon_GetWeaponMaxAimDistance(actor->curWeaponID);
    }
    if (((brain->modeU.mode_s & 0x100000) || sithAIUtil_IsLineOfFireClear(brain, ((f32 *)&F5_PTR(SithThing, brain->pOwner)->pos)) != 0) &&
        sithAIUtil_AIFire(brain, p1C, p14, cfg->fltArg[1], cfg->fltArg[3], mode, flags, burst) != 0) {
        if (cfg->fltArg[16] == 0.0f && sithWeapon_IsAiming(F5_PTR(SithThing, brain->pOwner)) == 0) {
            sithAIMove_AISetLookThing(brain, tgt);
        }
        out->msecNextUpdate = (u32)(gate_thresh_f + (f32)(s32)((((f32)rand_next() * 0.00003051f * 0.4f - 0.2f) + 1.0f) * cfg->fltArg[0]));
    } else {
        if (cfg->fltArg[16] == 0.0f && !(brain->modeU.mode_s & SITHAI_MODE_MOVING)) {
            s32 state = brain->targetSightState;
            s32 tag = F5_PTR(SithThing, brain->pOwner)->curWeaponID;
            if (state != 0) {
                if (state == 2) {
                    sithAIMove_AISetLookThing(brain, F5_PTR(SithThing, brain->pTargetThing));
                }
            } else {
                if (F5_PTR(SithThing, brain->pTargetThing)->physVelX != 0.0f || F5_PTR(SithThing, brain->pTargetThing)->physVelY != 0.0f || F5_PTR(SithThing, brain->pTargetThing)->physVelZ != 0.0f) {
                    vec[0] = F5_PTR(SithThing, brain->pTargetThing)->pos.x + F5_PTR(SithThing, brain->pTargetThing)->physVelX * 0.5f;
                    vec[1] = F5_PTR(SithThing, brain->pTargetThing)->pos.y + F5_PTR(SithThing, brain->pTargetThing)->physVelY * 0.5f;
                    vec[2] = F5_PTR(SithThing, brain->pTargetThing)->pos.z + F5_PTR(SithThing, brain->pTargetThing)->physVelZ * 0.5f;
                    sithAIMove_AISetLookPosEyeLevel(brain, vec);
                } else if ((u32)tag >= 0x13U) {
                    if ((u32)tag < 0x19U) {
                        sithAIMove_AISetLookThing(brain, F5_PTR(SithThing, brain->pTargetThing));
                    }
                }
            }
        }
        out->msecNextUpdate = (u32)(gate_thresh_f + 750.0f);
    }
    return 0;
}
/* --- member 9: sithAIInstinct_AlternateFire --- */

s32 sithAIInstinct_AlternateFire(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState) {
    f32 predictedTgtPosArr[16];
    s32 weaponFireFlagsWord = 0x20;
    SithThing *tgt = F5_PTR(SithThing, pLocal->pTargetThing);
    s32 tmpVal0;
    s32 tmpVal1;

    if (tgt == 0 || (tgt->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) || (tgt->type == SITH_THING_PLAYER && (tgt->flags2U.flags2 & SITH_AF_CONTROLSDISABLED))) {
        return 1;
    }
    if (!(pLocal->modeU.mode & SITHAI_MODE_ATTACKING)) {
        pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[1]);
        return 0;
    }
    if (sithPuppet_IsAnyModeOnTrack(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_FIRE, SITHPUPPETSUBMODE_FIRE4) != 0) {
        pState->msecNextUpdate = (u32)(gate_thresh_f + 150.0f);
        return 0;
    }
    tmpVal0 = pInstinct->intArg[0];
    if (tmpVal0 < 0) {
        tmpVal0 = rand_next() % (((f32)tmpVal0 < 0.0f ? -tmpVal0 : tmpVal0) + 1);
    }
    sithAIUtil_SetWeaponFireFlags(tmpVal0, &weaponFireFlagsWord);
    if (pInstinct->fltArg[7] != 0.0f) {
        if ((f32)rand_next() * 3.051e-05f <= pInstinct->fltArg[7]) {
            weaponFireFlagsWord |= 1;
        }
    }
    tmpVal1 = pInstinct->intArg[8];
    if (tmpVal1 == 0) {
        tmpVal1 = 1;
    }
    if (pLocal->modeU.mode & 0x100000) {
        tmpVal1 = tmpVal1 * ((s16)(rand_next() % 8) + 3);
    } else if (tmpVal1 < 0) {
        s32 r = rand_next();
        tmpVal1 = (((f32)tmpVal1 < 0.0f) ? (r % -tmpVal1) : (r % tmpVal1)) + 1;
    }
    if (pInstinct->intArg[9] != 0) {
        weaponFireFlagsWord |= 0x400;
    }
    if (sithAIUtil_AIFire(pLocal, pInstinct->fltArg[4], pInstinct->fltArg[5], pInstinct->fltArg[3], pInstinct->fltArg[6], tmpVal0, weaponFireFlagsWord, tmpVal1) != 0) {
        f32 t = ((f32)rand_next() * 3.051e-05f * 0.4f - 0.2f + 1.0f) * pInstinct->fltArg[2];
        pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)(s32)t);
        return 0;
    }
    if (pLocal->targetSightState == 2) {
        sithAIMove_AISetLookThing(pLocal, tgt);
    } else if (pLocal->targetSightState == 0 && tgt->state_5 == SITH_MT_PHYSICS) {
        if (tgt->physVelX != 0.0f || tgt->physVelY != 0.0f || tgt->physVelZ != 0.0f) {
            predictedTgtPosArr[0] = tgt->pos.x + tgt->physVelX * 0.5f;
            predictedTgtPosArr[1] = tgt->pos.y + tgt->physVelY * 0.5f;
            predictedTgtPosArr[2] = tgt->pos.z + tgt->physVelZ * 0.5f;
            sithAIMove_AISetLookPosEyeLevel(pLocal, predictedTgtPosArr);
        }
    }
    pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[1]);
    return 0;
}
/* --- member 10: sithAIInstinct_CircleStrafe --- */

s32 sithAIInstinct_CircleStrafe(SithAIControlBlock *actor_ctx, SithAIInstinct *inter_params, SithAIInstinctState *rec_out, u32 mode_sel, SithThing *cand_rec) {
    Mtx4f targetPosVec;
    Mtx4f negDirScaledVec;
    Mtx4f nextPos;
    Mtx4f pyr;
    Mtx4f targetProbePosVec;
    Mtx4f toTargetVec;
    Mtx4f dirToTarget;
    f32 hitDist;
    f32 time_calc;
    s32 result_code;
    SithThing *target;

    time_calc = 1.25f;
    result_code = 0;
    rec_out->msecNextUpdate = (u32)(gate_thresh_f + (f32)inter_params->intArg[0]);
    if ((actor_ctx->modeU.mode & 0x1000804) != 0) {
        actor_ctx->modeU.mode &= ~SITHAI_MODE_CIRCLESTRAFING;
        return 0;
    }
    if ((actor_ctx->modeU.mode & SITHAI_MODE_ATTACKING) == 0) {
        actor_ctx->modeU.mode &= ~SITHAI_MODE_CIRCLESTRAFING;
        return 0;
    }

    target = F5_PTR(SithThing, actor_ctx->pGoalThing);
    if (target == NULL || (target->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) != 0 || (target->type == SITH_THING_PLAYER && (target->flags2U.flags2 & SITH_AF_CONTROLSDISABLED) != 0)) {
        sithAIUtil_AISetMode(actor_ctx, 4);
        actor_ctx->pGoalThing = NULL;
        return 0;
    }

    if (inter_params->fltArg[7] != 0.0f) {
        if (sithPuppet_IsAnyModeOnTrack(F5_PTR(SithThing, actor_ctx->pOwner), SITHPUPPETSUBMODE_FIRE, SITHPUPPETSUBMODE_FIRE4) != 0) {
            rec_out->msecNextUpdate = (u32)(gate_thresh_f + 500.0f);
            return 0;
        }
    }

    if (inter_params->fltArg[8] != 0.0f) {
        time_calc = inter_params->fltArg[8];
    }

    switch (mode_sel) {
    case SITHAI_EVENT_GOAL_REACHED:
        result_code = 1;
        goto do_move;
    case SITHAI_EVENT_TOUCHED:
        if ((actor_ctx->modeU.mode & SITHAI_MODE_CIRCLESTRAFING) == 0) {
            return 0;
        }
        if (cand_rec == NULL) {
            return 0;
        }
        if (cand_rec->type == SITH_THING_PLAYER) {
            return 0;
        }
        goto stop_move;
    case SITHAI_EVENT_HIT_WALL:
    case SITHAI_EVENT_HIT_CLIFF:
    case SITHAI_EVENT_HIT_THING:
    case SITHAI_EVENT_GOAL_UNREACHABLE:
        if ((actor_ctx->modeU.mode & SITHAI_MODE_CIRCLESTRAFING) == 0) {
            return 0;
        }
        goto stop_move;
    case SITHAI_EVENT_NONE:
    do_move:
    {
        u8 flag_7f;
        f32 speed_sel;
        f32 zero;
        SithThing *self_actor;

        if ((actor_ctx->modeU.mode & SITHAI_MODE_CIRCLESTRAFING) != 0 && inter_params->intArg[6] == 0) {
            sithAIMove_AISetLookThing(actor_ctx, F5_PTR(SithThing, actor_ctx->pGoalThing));
        }
#ifdef PC_PORT
        /* On BE N64 retail reads the low byte of intArg[4] (+0x7F) via lbu;
         * on LE x86-64 (after swap32 in swap_level_aicl) the low byte is at +0x7C. */
        flag_7f = (u8)inter_params->intArg[4];
#else
        flag_7f = ((u8 *)&inter_params->intArg[4])[3];
#endif
        sithAIUtil_UpdateGoalSight(actor_ctx);
        if (actor_ctx->targetDistance > inter_params->fltArg[2]) {
            goto stop_move;
        }
        if (actor_ctx->targetSightState2 != 0) {
            goto stop_move;
        }
        {
            f32 neg_dist = -actor_ctx->targetDistance;
            SithThing *t = F5_PTR(SithThing, actor_ctx->pGoalThing);
            negDirScaledVec.m[0] = actor_ctx->targetPos.x * neg_dist;
            negDirScaledVec.m[1] = actor_ctx->targetPos.y * neg_dist;
            negDirScaledVec.m[2] = actor_ctx->targetPos.z * neg_dist;
            targetPosVec.m[0] = t->orient.rvec.y;
            targetPosVec.m[1] = t->orient.lvec.y;
            targetPosVec.m[2] = t->orient.uvec.y;
            if (flag_7f == 0) {
                if (negDirScaledVec.m[0] * targetPosVec.m[0] + negDirScaledVec.m[1] * targetPosVec.m[1] + negDirScaledVec.m[2] * targetPosVec.m[2] < 0.0f) {
                    goto stop_move;
                }
            }
        }
        if (rec_out->aParams[1]++ > 4.0f) {
            goto stop_move;
        }
        if ((rec_out->aParams[0] == 0.0f) | (flag_7f != 0)) {
            if ((f32)rand_next() * 3.051e-05f < 0.5f) {
                rec_out->aParams[0] = -1.0f;
            } else {
                rec_out->aParams[0] = 1.0f;
            }
        }
        zero = 0.0f;
        pyr.m[2] = zero;
        pyr.m[1] = zero;
        pyr.m[0] = zero;
        speed_sel = rec_out->aParams[0];
        if (flag_7f == 0) {
            pyr.m[1] = speed_sel * inter_params->fltArg[1];
        } else {
            pyr.m[1] = speed_sel * ((f32)rand_next() * 3.051e-05f + 0.5f) * inter_params->fltArg[1];
        }
        {
            SithThing *t = F5_PTR(SithThing, actor_ctx->pGoalThing);
            self_actor = F5_PTR(SithThing, actor_ctx->pOwner);
            toTargetVec.m[0] = t->pos.x - self_actor->pos.x;
            toTargetVec.m[1] = t->pos.y - self_actor->pos.y;
            toTargetVec.m[2] = t->pos.z - self_actor->pos.z;
        }
        vec3_normalize(toTargetVec.m);
        xform_euler_wrap_trio(negDirScaledVec.m, toTargetVec.m, pyr.m);
        self_actor = F5_PTR(SithThing, actor_ctx->pOwner);
        nextPos.m[0] = self_actor->pos.x + negDirScaledVec.m[0] * ((f32)self_actor->movesizeU.movesize * F5_INV_FX12_F * 3.0f);
        nextPos.m[1] = self_actor->pos.y + negDirScaledVec.m[1] * ((f32)*(u16 *)&self_actor->movesizeU.movesize * F5_INV_FX12_F * 3.0f);
        nextPos.m[2] = self_actor->pos.z + negDirScaledVec.m[2] * ((f32)*(u16 *)&self_actor->movesizeU.movesize * F5_INV_FX12_F * 3.0f);
        if (inter_params->fltArg[5] != 0.0f) {
            dirToTarget.m[0] = self_actor->pos.x - nextPos.m[0];
            dirToTarget.m[1] = self_actor->pos.y - nextPos.m[1];
            dirToTarget.m[2] = self_actor->pos.z - nextPos.m[2];
            if (vec3_normalize(dirToTarget.m) < inter_params->fltArg[5]) {
                nextPos.m[0] += dirToTarget.m[0] * inter_params->fltArg[5];
                nextPos.m[1] += dirToTarget.m[1] * inter_params->fltArg[5];
                nextPos.m[2] += dirToTarget.m[2] * inter_params->fltArg[5];
            }
        }
        if (sithAIUtil_GetDistanceToTargetPos(F5_PTR(SithThing, actor_ctx->pGoalThing), &F5_PTR(SithThing, actor_ctx->pGoalThing)->pos, nextPos.m, -1.0f, F5_PTR(SithAIClass, actor_ctx->ai_class_or_instinct_recs_ptr)->sightDistance, 0, targetProbePosVec.m, &hitDist) == 0) {
            actor_ctx->modeU.mode |= SITHAI_MODE_CIRCLESTRAFING;
            sithAIMove_AISetMovePos(actor_ctx, nextPos.m, time_calc);
            if (inter_params->intArg[6] == 0) {
                sithAIMove_AISetLookThing(actor_ctx, F5_PTR(SithThing, actor_ctx->pGoalThing));
            } else {
                sithAIMove_AISetLookPosEyeLevel(actor_ctx, nextPos.m);
            }
            rec_out->msecNextUpdate = (u32)(gate_thresh_f + (f32)inter_params->intArg[3]);
        } else {
            rec_out->aParams[1] = 0.0f;
            rec_out->aParams[0] = -speed_sel;
            *(u32 *)&actor_ctx->modeU.mode &= ~SITHAI_MODE_CIRCLESTRAFING;
        }
        return result_code;
    }
    default:
        return 0;
    }

stop_move:
    sithAIMove_AISetLookThing(actor_ctx, F5_PTR(SithThing, actor_ctx->pGoalThing));
    rec_out->aParams[0] = 0.0f;
    rec_out->aParams[1] = 0.0f;
    *(u32 *)&actor_ctx->modeU.mode &= ~SITHAI_MODE_CIRCLESTRAFING;
    return result_code;
}
/* --- member 11: sithAIInstinct_Dodge --- */


s32 sithAIInstinct_Dodge(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, s32 eventType, SithThing *pThing)
{
  SithVec3Padded lookPosVec;
  union {
      SithVec3Padded v;
      u32 raw[3];
  } distToTargetVecU;
  SithVec3Padded heading;
  f32 hitDist;
  f32 dist;
  f32 valF;
  f32 cooldownEndTime;
  f32 dodgeYawOffset;
  f32 dodgeDirAngle;
  f32 dodgeSpeed;
  s32 dodgeMoveFlags;
  s32 bFromProjectile;
  s32 flags;
  f32 min_d;
  f32 max_d;
  SithThing *src;
  SithThing *tgt;
  dodgeSpeed = 1.5f;
  cooldownEndTime = -1.0f;
  dodgeYawOffset = 0.0f;
  bFromProjectile = 0;
  if (eventType == 0)
  {
    return 0;
  }
  if (eventType & 0x80800)
  {
    flags = pLocal->modeU.mode_s;
    if (flags & 0x10)
    {
      goto clear_flag10;
    }
  }
  if (pLocal->modeU.mode_s & 0x01100810)
  {
    return 0;
  }
  min_d = pInstinct->fltArg[0] + 0.03f;
  max_d = pInstinct->fltArg[1] + 0.03f;
  valF = min_d + ((((f32) rand_next()) * 3.051e-05f) * (max_d - min_d));
  dodgeDirAngle = pInstinct->fltArg[10];
  dist = pInstinct->fltArg[4];
  if (pInstinct->fltArg[2] != 0.0f)
  {
    dodgeSpeed = pInstinct->fltArg[2];
  }
  if (pInstinct->fltArg[3] != 0.0f)
  {
    cooldownEndTime = pState->aParams[0] + pInstinct->fltArg[3];
  }
  if (eventType == 0x1000)
  {
    if (pLocal->modeU.mode_s & SITHAI_MODE_SEARCHING)
    {
      return 0;
    }
    src = pThing;
    if (src == 0)
    {
      return 0;
    }
    if (((SithWeaponParams *)&src->flags2U)->damageClassU.damageClass & 0x810)
    {
      return 0;
    }
    if (!(src->flags2U.flags2 & SITH_AF_DELAYFIRE))
    {
      if (time_accum_f < cooldownEndTime)
      {
        return 0;
      }
      if (pInstinct->fltArg[5] <= (((f32) rand_next()) * 3.051e-05f))
      {
        return 0;
      }
    }
    bFromProjectile = 1;
    if (sithAIUtil_GetDistanceToTarget(F5_PTR(SithThing, pLocal->pOwner), &F5_PTR(SithThing, pLocal->pOwner)->pos, sithThing_GetThingParent(pThing), F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->fov, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance, 0, &distToTargetVecU.v, &hitDist) != 0)
    {
      return 0;
    }
    if (hitDist < dist)
    {
      return 0;
    }
    if ((pInstinct->fltArg[8] != 0.0f) && ((((f32) rand_next()) * 3.051e-05f) < pInstinct->fltArg[8]))
    {
      if (sithAIMove_StartSpecialMove(pLocal, 0x101) == 0)
      {
        dodgeMoveFlags = 0x8001;
        goto fire;
      }
      goto finish;
    }
    dodgeMoveFlags = 0x8001;
    goto fire;
  }
  else
    if (eventType == 1)
  {
    if (time_accum_f < cooldownEndTime)
    {
      return 0;
    }
    if (pInstinct->fltArg[6] <= (((f32) rand_next()) * 3.051e-05f))
    {
      return 0;
    }
    src = pThing;
    if (src == 0)
    {
      return 0;
    }
    if (((*(u32 *)&src->type) & F5_BE_BYTES32(0xFFFF0000)) != F5_BE_BYTES32(0x03010000))
    {
      return 0;
    }
    tgt = sithThing_GetThingParent(src);
    if (tgt == F5_PTR(SithThing, pLocal->pOwner))
    {
      return 0;
    }
#ifdef PC_PORT
    /* On N64 dodging near an untargeted AI (pTargetThing == 0) reads RDRAM physical 0;
     * on x86-64 dereferencing NULL pTargetThing SIGSEGVs. */
    if ((tgt->controlType == SITH_CT_AI) && (F5_PTR(SithAIControlBlock, tgt->pAIControl) != 0) &&
        (F5_PTR(SithAIControlBlock, tgt->pAIControl)->pTargetThing != 0))
#else
    if ((tgt->controlType == SITH_CT_AI) && (F5_PTR(SithAIControlBlock, tgt->pAIControl) != 0))
#endif
    {
      dodgeMoveFlags = 0x9001;
      distToTargetVecU.v.x = ((SithThing *)F5_PTR(SithAIControlBlock, tgt->pAIControl)->pTargetThing)->pos.x - tgt->pos.x;
      distToTargetVecU.v.y = ((SithThing *)F5_PTR(SithAIControlBlock, tgt->pAIControl)->pTargetThing)->pos.y - tgt->pos.y;
      valF = 1.0f;
      distToTargetVecU.v.z = ((SithThing *)F5_PTR(SithAIControlBlock, tgt->pAIControl)->pTargetThing)->pos.z - tgt->pos.z;
      vec3_normalize(&distToTargetVecU.v);
      pLocal->pFleeFromThing = (u32)tgt;
      goto fire;
    }
    if (sithAIUtil_GetDistanceToTarget(F5_PTR(SithThing, pLocal->pOwner), &F5_PTR(SithThing, pLocal->pOwner)->pos, tgt, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->fov, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance, 0, &distToTargetVecU.v, &hitDist) != 0)
    {
      return 0;
    }
    if (hitDist < dist)
    {
      return 0;
    }
    dodgeYawOffset = 60.0f;
    dodgeMoveFlags = 0x8002;
    goto fire;
  }
  else
    if (eventType == 2)
  {
    f32 d;
    f32 lim;
    {
      u8 *p2b8 = (u8 *) (&pLocal->awareness);
      if (!((*((s32 *) p2b8)) & 4))
      {
        return 0;
      }
      src = F5_PTR_LOAD((p2b8 + 0x4C), SithThing);
    }
    if ((src == 0) || (src->state_5 != SITH_MT_PHYSICS))
    {
      return 0;
    }
    if ((src->type == SITH_THING_WEAPON) && (((SithWeaponParams *)&src->flags2U)->damageClassU.damageClass & 0x10))
    {
      return 0;
    }
    tgt = sithThing_GetThingParent(src);
    if (tgt == F5_PTR(SithThing, pLocal->pOwner))
    {
      return 0;
    }
    if (!(tgt->flags3U.flags3_s & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE)))
    {
      if (sithAIUtil_GetDistanceToTarget(F5_PTR(SithThing, pLocal->pOwner), &F5_PTR(SithThing, pLocal->pOwner)->pos, tgt, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->fov, 1.0f, 0, &distToTargetVecU.v, &hitDist) != 0)
      {
        return 0;
      }
    }
    else
    {
      d = 2.0f * vec3_length(((rdVector3 *)&tgt->physVelX));
      if (F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance < d)
      {
        d = F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance;
      }
      lim = (d > 1.0f) ? (d) : (1.0f);
      if (sithAIUtil_GetDistanceToTarget(F5_PTR(SithThing, pLocal->pOwner), &F5_PTR(SithThing, pLocal->pOwner)->pos, tgt, -1.0f, lim, 0, &distToTargetVecU.v, &hitDist) != 0)
      {
        return 0;
      }
    }
    bFromProjectile = 1;
    if (tgt->flags3U.flags3_s & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE))
    {
      f32 pr;
      sithAIUtil_GetXYHeadingVector(src, &heading);
      if ((((distToTargetVecU.v.x * heading.x) + (distToTargetVecU.v.y * heading.y)) + (distToTargetVecU.v.z * heading.z)) > (-0.5f))
      {
        return 0;
      }
      pr = pInstinct->fltArg[9];
      valF = 0.5f;
      dodgeMoveFlags = 0x8001;
      if (pr == 0.0f)
      {
        pr = 0.98f;
      }
      if (vec3_length(((rdVector3 *)&tgt->physVelX)) > 1.4f)
      {
        pr -= 0.2f;
      }
      if ((((f32) rand_next()) * 3.051e-05f) < pr)
      {
        dodgeMoveFlags = 0x9001;
        pLocal->pFleeFromThing = (u32)tgt;
        goto fire;
      }
      pLocal->pFleeFromThing = (u32)tgt;
      goto fire;
    }
    else
    {
      if (time_accum_f < cooldownEndTime)
      {
        return 0;
      }
      if (pInstinct->fltArg[7] <= (((f32) rand_next()) * 3.051e-05f))
      {
        return 0;
      }
      sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_FEAR);
      dodgeYawOffset = 45.0f;
      dodgeMoveFlags = 0xC002;
      pLocal->pFleeFromThing = (u32)tgt;
      goto fire;
    }
  }
  else
  {
    return 0;
  }

  fire:
  pLocal->pFleeFromThing = 0;

  if (sithAIUtil_MakePathPos(pLocal, &F5_PTR(SithThing, pLocal->pOwner)->pos, dodgeDirAngle, valF, dodgeYawOffset, dodgeMoveFlags, &distToTargetVecU.v, &lookPosVec) == 0)
  {
    return 0;
  }
  sithAIMove_AISetLookPosEyeLevel(pLocal, &lookPosVec);
  sithAIMove_AISetMoveTargetPos(pLocal, &lookPosVec, dodgeSpeed);
  finish:
  pLocal->modeU.mode_s |= SITHAI_MODE_DODGING;

  sithAIUtil_AIClearMode(pLocal, 0x04000000);
  pState->aParams[0] = time_accum_f;
  return bFromProjectile;
  clear_flag10:
  pLocal->modeU.mode_s = flags & (~0x10);

  if (F5_PTR(void, pLocal->pTargetThing) != 0)
  {
    sithAIMove_AISetLookThing(pLocal, F5_PTR(void, pLocal->pTargetThing));
  }
  return 0;
}
/* --- member 12: sithAIInstinct_HitAndRun --- */


s32 sithAIInstinct_HitAndRun(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, s32 event)
{
  switch (event)
  {
    case SITHAI_EVENT_NONE:
      if (pState->aParams[1] != 1.0f)
    {
      goto check_else;
    }
      if (sithPuppet_IsAnyModeOnTrack(((s32)pLocal->pOwner), SITHPUPPETSUBMODE_FIRE, SITHPUPPETSUBMODE_FIRE4) == 0)
    {
      goto trigger_head;
    }
      pLocal->modeU.mode_s &= ~SITHAI_MODE_ATTACKING;
      pState->msecNextUpdate = (u32) (gate_thresh_f + 100.0f);
      return 0;

    case SITHAI_EVENT_FIRE:
      pState->aParams[3] = 1.0f;
      if ((((f32) rand_next()) * 3.05100002151e-05f) < pInstinct->fltArg[2])
    {
      pState->aParams[1] = 1.0f;
      pState->msecNextUpdate = (u32) (gate_thresh_f + 500.0f);
    }
      return 0;

    default:
      return 0;

  }

  check_else:
  if (pLocal->modeU.mode_s & SITHAI_MODE_FLEEING)
  {
    if (pState->aParams[2] == 1.0f)
    {
      sithAIUtil_AISetMode(pLocal, 2);
      pState->aParams[2] = 0.0f;
    }
    return 0;
  }

  if (((((pLocal->modeU.mode_s & SITHAI_MODE_TARGETVISIBLE) && (pState->aParams[3] != 0.0f)) && (F5_PTR(SithThing, pLocal->pTargetThing) != 0)) && (!(F5_PTR(SithThing, pLocal->pTargetThing)->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)))) && ((F5_PTR(SithThing, pLocal->pTargetThing)->type != SITH_THING_PLAYER) || (!(F5_PTR(SithThing, pLocal->pTargetThing)->flags2U.flags2 & SITH_AF_CONTROLSDISABLED))))
  {
    f32 next_f8 = pState->aParams[0] + 1000.0f;
    if (pInstinct->fltArg[0] < next_f8)
    {
      trigger_head:
      sithAIUtil_AISetMode(pLocal, 0x800);

 do {
     F5_PTR_STORE(&pLocal->pFleeFromThing, void, F5_PTR(SithThing, pLocal->pTargetThing));
 } while (0);
      goto trigger_tail;
    }
    pState->aParams[0] = next_f8;
    pState->msecNextUpdate = (u32) (gate_thresh_f + 1000.0f);
  }
  else
  {
    pState->aParams[0] = 0.0f;
    pState->msecNextUpdate = (u32) (gate_thresh_f + 1000.0f);
  }
  return 0;
  trigger_tail:
  pState->aParams[0] = 0.0f;

  pState->aParams[1] = 0.0f;
  pState->aParams[3] = 0.0f;
  pState->aParams[2] = 1.0f;
  pState->msecNextUpdate = (u32) (gate_thresh_f + ((f32) ((s32) pInstinct->fltArg[1])));
  return 0;
}

/* --- member 13: sithAIInstinct_Retreat --- */

s32 sithAIInstinct_Retreat(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 event) {
    SithThing *tgt;
    SithThing *sub;
    f32 ratio;

    if (!(pLocal->modeU.mode & SITHAI_MODE_ATTACKING)) {
        return 0;
    }
    tgt = F5_PTR(SithThing, pLocal->pTargetThing);
    if (tgt == 0 || (tgt->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) || (tgt->type == SITH_THING_PLAYER && (tgt->flags2U.flags2 & SITH_AF_CONTROLSDISABLED))) {
        pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
        return 0;
    }
    if (pLocal->modeU.mode & 0x100000) {
        pState->flagsU.flags_u |= 1;
        return 0;
    }
    sub = F5_PTR(SithThing, pLocal->pOwner);
    ratio = sub->health / sub->maxHealth;
    if (pInstinct->fltArg[3] != 0.0f && pInstinct->fltArg[3] < pState->aParams[0]) {
        return 0;
    }
    if (ratio < pInstinct->fltArg[1]) {
        if (event < 2) {
            if ((f32)rand_next() * 3.051e-05f < pInstinct->fltArg[2]) {
                pState->aParams[0] += 1.0f;
                sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_FLEE);
                sithAIUtil_AISetMode(pLocal, 0x800);
                F5_PTR_STORE(&pLocal->pFleeFromThing, SithThing, F5_PTR(SithThing, pLocal->pTargetThing));
            } else if ((f32)rand_next() * 3.051e-05f < 0.1f) {
                sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_FEAR);
            }
        }
    }
    pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
    return 0;
}
/* --- member 14: sithAIInstinct_RandomMove --- */


s32 sithAIInstinct_RandomMove(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 eventType) {
    SithVec3Padded out_vec;
    SithVec3Padded dir_vec;
    SithThing *target;
    u32 flags;
    f32 min_d;
    f32 max_d;
    f32 dist;
    f32 min_v;
    f32 max_v;
    f32 val;
    f32 valF;
    s32 mask;

    if (!(pLocal->modeU.mode & SITHAI_MODE_ATTACKING)) {
        return 0;
    }
    target = F5_PTR(SithThing, pLocal->pTargetThing);
    if (target == NULL) {
        return 0;
    }
    if (target->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) {
        return 0;
    }
    if (target->type == SITH_THING_PLAYER && (target->flags2U.flags2 & SITH_AF_CONTROLSDISABLED)) {
        return 0;
    }
    flags = pLocal->modeU.mode;
    if (flags & 0x4804) {
        return 0;
    }
    if (flags & 0x100000) {
        return 0;
    }
    if (pInstinct->intArg[6] != 0 && sithPuppet_IsAnyModeOnTrack(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_FIRE, SITHPUPPETSUBMODE_FIRE4) != 0) {
        return 0;
    }

    sithAIUtil_UpdateTargetSight(pLocal, 0);

    switch (eventType) {
    case SITHAI_EVENT_FIRE:
        if (pInstinct->intArg[7] == 0) {
            return 0;
        }
        break;
    case SITHAI_EVENT_NONE:
        {
        u32 t = ((u32)pInstinct->intArg[0]);
        t += (s32)((f32)t * (((f32)rand_next() * 0.00003051f) - 0.5f));
        pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)t);
        if (pLocal->targetSightState != 0) {
            return 0;
        }
        break;
    }
    case SITHAI_EVENT_GOAL_REACHED:
        if (pLocal->targetSightState == 0 && F5_PTR(SithThing, pLocal->pTargetThing) != NULL) {
            sithAIMove_AISetLookThing(pLocal, F5_PTR(SithThing, pLocal->pTargetThing));
        } else if (pState->aParams[3] != 0.0f) {
            dir_vec.x = pState->aParams[0];
            dir_vec.y = pState->aParams[1];
            dir_vec.z = pState->aParams[2];
            sithAIMove_AISetLookPosEyeLevel(pLocal, &dir_vec.x);
        }
        pState->aParams[3] = 0.0f;
        return 0;
    default:
        return 0;
    }

    min_d = pInstinct->fltArg[1] + 0.03f;
    max_d = pInstinct->fltArg[2] + 0.03f;
    dist = min_d + ((f32)rand_next() * 0.00003051f) * (max_d - min_d);
    min_v = pInstinct->fltArg[3];
    max_v = pInstinct->fltArg[4];
    val = min_v + ((f32)rand_next() * 0.00003051f) * (max_v - min_v);
    valF = pInstinct->fltArg[5];
    dir_vec.x = -pLocal->toTarget.x;
    dir_vec.y = -pLocal->toTarget.y;
    dir_vec.z = -pLocal->toTarget.z;
    mask = pInstinct->intArg[9] ? 0x808006 : 0x808002;
    if (valF < 0.0f) {
        mask |= 0x4000;
    }

    if (sithAIUtil_MakePathPos(pLocal, &F5_PTR(SithThing, pLocal->pOwner)->pos.x, min_d, dist, valF, mask, &dir_vec, &out_vec) != 0) {
        SithThing *thing = F5_PTR(SithThing, pLocal->pTargetThing);
        if (thing != NULL) {
            pState->aParams[0] = thing->pos.x;
            pState->aParams[1] = thing->pos.y;
            pState->aParams[2] = thing->pos.z;
            pState->aParams[3] = 1.0f;
        } else {
            pState->aParams[3] = 0.0f;
        }
        if (pInstinct->intArg[8] != 0 || (min_d + (max_d - min_d) * 0.5f) <= dist) {
            sithAIMove_AISetLookPosEyeLevel(pLocal, &out_vec.x);
        }
        sithAIMove_AISetMoveTargetPos(pLocal, &out_vec, val);
    }

    return 0;
}

/* --- member 15: sithAIInstinct_HumanCombatMove --- */
/* sithAIInstinct_HumanCombatMove @ 0x4103049c (2620 B, overlay, profile=gcc2951_w32_o2_r4k_asn64) */
s32 sithAIInstinct_HumanCombatMove(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, s32 eventType, s32 pObjectWord)
{
  SithVec3Padded lookPosVec;
  SithVec3Padded workingDirVec;
  SithVec3Padded upVec;
  f32 probeDist;
  SithThing *tgt;
  SithThing *sub;
  s32 bAimAtDest = 1;
  s32 bLineClear = 0;
  SithAIInstinct **ppInstinctArg;
  f32 ratio;
  tgt = F5_PTR(SithThing, pLocal->pTargetThing);
  sub = F5_PTR(SithThing, pLocal->pOwner);
  if (((tgt == 0) || (tgt->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED))) || ((tgt->type == SITH_THING_PLAYER) && (tgt->flags2U.flags2 & SITH_AF_CONTROLSDISABLED)))
  {
    return 0;
  }
  if (!(pLocal->modeU.mode_s & SITHAI_MODE_ATTACKING))
  {
    pState->aParams[1] = 0.0f;
    pState->aParams[2] = 0.0f;
    return 0;
  }
  if (pLocal->modeU.mode_s & 0x104804)
  {
    pState->aParams[1] = 0.0f;
    pState->aParams[2] = 0.0f;
    return 0;
  }
  sithAIUtil_UpdateTargetSight(pLocal, 0);
  ratio = sub->health / sub->maxHealth;
  switch ((u32) eventType)
  {
    default:
      return 0;

    case SITHAI_EVENT_MODECHANGED:
    {
      if (pLocal->modeU.mode_s & SITHAI_MODE_CHASE_GOAL)
      {
        if (pObjectWord & 0x80000)
        {
          return 0;
        }
        if (pLocal->modeU.mode_s & 0x01000000)
        {
          return 0;
        }
        sithAIMove_StopAIMovement(pLocal);
        {
          s32 hit = sithAIUtil_GetDistanceToTargetPos(F5_PTR(SithThing, pLocal->pOwner), ((rdVector3 *)&F5_PTR(SithThing, pLocal->pOwner)->pos), ((rdVector3 *)&pLocal->goalPos), -1.0f, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance, 0, &workingDirVec, &probeDist);
          ppInstinctArg = &pInstinct;
          if ((ratio <= pInstinct->fltArg[6]) && ((((f32) rand_next()) * 3.051e-05f) < pInstinct->fltArg[9]))
          {
            if (hit == 0)
            {
              return 0;
            }
            sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&pLocal->moveStartPos));
            sithAIMove_AISetMovePos(pLocal, ((rdVector3 *)&pLocal->moveStartPos), (*ppInstinctArg)->fltArg[5]);
            pLocal->modeU.mode_s = (pLocal->modeU.mode_s | 0x01000000) & (~0x80000);
            pState->aParams[3] = 3.0f;
            return 1;
          }
          if (hit != 0)
          {
            sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&pLocal->moveStartPos));
            sithAIMove_AISetMovePos(pLocal, ((rdVector3 *)&pLocal->moveStartPos), pInstinct->fltArg[5]);
            return 1;
          }
          return 0;
        }
      }
      return 0;
    }

    case SITHAI_EVENT_HIT_SECTOR:
    {
      if (ratio <= pInstinct->fltArg[6])
      {
        if ((((f32) rand_next()) * 3.051e-05f) < pInstinct->fltArg[7])
        {
          sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_FLEE);
          sithAIUtil_AISetMode(pLocal, 0x800);
          F5_PTR_STORE(&pLocal->pFleeFromThing, SithThing, F5_PTR(SithThing, pLocal->pTargetThing));
          return 0;
        }
        if (((((f32) rand_next()) * 3.051e-05f) < pInstinct->fltArg[8]) && (sithAI_HasInstinct(pLocal, 0xC) != 0))
        {
          sithAI_EnableInstinct(pLocal, 0xC, 1);
          pLocal->submodeU.submode_s |= SITHAI_SUBMODE_HALVE_FOLLOW_DIST;
        }
        if ((((f32) rand_next()) * 3.051e-05f) < pInstinct->fltArg[10])
        {
          sithAIMove_StopAIMovement(pLocal);
          pLocal->modeU.mode_s |= 0x100000;
          sithAI_ForceInstinctUpdate(pLocal, 3, 0);
          sithAI_ForceInstinctUpdate(pLocal, 5, 0);
          sithAI_ForceInstinctUpdate(pLocal, 4, 0);
        }
      }
      return 0;
    }

    case SITHAI_EVENT_NONE:
    {
      if (pLocal->targetSightState != 0)
      {
        return 0;
      }
      if (sithAIUtil_IsLineOfFireClear(pLocal, ((rdVector3 *)&F5_PTR(SithThing, pLocal->pOwner)->pos)) != 0)
      {
        SithThing *t1e8 = F5_PTR(SithThing, pLocal->pTargetThing);
        bLineClear = 1;
        if (!(t1e8->flags3U.flags3_s & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE)))
        {
          if (sithAIUtil_IsThingMoving(t1e8) != 0)
          {
            pState->aParams[1] += 0.2f;
          }
        }
        if (pState->aParams[0] > gate_thresh_f)
        {
          return 0;
        }
        {
          f32 fc = pInstinct->fltArg[0];
          pState->aParams[0] = gate_thresh_f + (fc + (fc * ((((f32) rand_next()) * 3.051e-05f) - 0.5f)));
        }
        if (pState->aParams[1] < (((f32) rand_next()) * 3.051e-05f))
        {
          pState->aParams[1] += 0.05f;
          return 0;
        }
      }
      {
        f32 min_d = pInstinct->fltArg[2] + 0.03f;
        f32 max_d = pInstinct->fltArg[3] + 0.03f;
        s32 mask;
        f32 dist;
        f32 valF;
        s32 sel;
        f32 f10_arg;
        s32 cmd;
        probeDist = min_d + ((((f32) rand_next()) * 3.051e-05f) * (max_d - min_d));
        mask = (s32) pState->aParams[2];
        dist = pInstinct->fltArg[4];
        valF = pInstinct->fltArg[5];
        if (mask != 0)
        {
          if (mask & 1)
          {
            if (mask & 2)
            {
              if (!(mask & 4))
              {
                goto try_4;
              }
              pState->aParams[2] = 0.0f;
              return 0;
            }
            goto try_2;
          }
          goto try_1;
        }
        else
        {
          f32 r = ((f32) rand_next()) * 3.051e-05f;
          if (r >= 0.0f)
          {
            if (r <= 0.4f)
            {
              sel = 1;
              goto try_1_body;
            }
          }
          if (r >= 0.5f)
          {
            if (r <= 0.8f)
            {
              goto try_2_body;
            }
          }
          goto try_4;
        }
        try_1:
        sel = 1;

        try_1_body:
        workingDirVec.x = pLocal->toTarget.x;

        workingDirVec.y = pLocal->toTarget.y;
        workingDirVec.z = pLocal->toTarget.z;
        dist = valF;
        f10_arg = 0.0f;
        cmd = 0x8001;
        goto do_probe;
        try_2:
        try_2_body:
        sel = 2;


        if ((pInstinct->intArg[1] == 0) && (((((f32) sub->movesizeU.movesize) * F5_INV_FX12_F) * 4.0f) < pLocal->distance))
        {
          return 1;
        }
        bAimAtDest = 0;
        f10_arg = 30.0f;
        cmd = 0xC002;
        workingDirVec.x = -pLocal->toTarget.x;
        workingDirVec.y = -pLocal->toTarget.y;
        workingDirVec.z = -pLocal->toTarget.z;
        goto do_probe;
        try_4:
        sel = 4;

        if (pInstinct->intArg[1] != 0)
        {
          dist += (((f32) rand_next()) * 3.051e-05f) * (valF - dist);
          f10_arg = 30.0f;
          cmd = 0xC002;
          workingDirVec.x = pLocal->toTarget.x;
          workingDirVec.y = pLocal->toTarget.y;
          workingDirVec.z = pLocal->toTarget.z;
          goto do_probe;
        }
        return 1;
        do_probe:
        if ((sithAIUtil_MakePathPos(pLocal, ((rdVector3 *)&F5_PTR(SithThing, pLocal->pOwner)->pos), min_d, probeDist, f10_arg, cmd, &workingDirVec, &lookPosVec) != 0) && ((bLineClear == 0) || (sithAIUtil_IsLineOfFireClear(pLocal, (rdVector3 *) (&lookPosVec)) != 0)))
        {
          pState->aParams[1] = 0.0f;
          pState->aParams[2] = 0.0f;
          if (bAimAtDest != 0)
          {
            sithAIMove_AISetLookPosEyeLevel(pLocal, (rdVector3 *) (&lookPosVec));
          }
          else
          {
            workingDirVec.x = sub->pos.x - lookPosVec.x;
            workingDirVec.y = sub->pos.y - lookPosVec.y;
            workingDirVec.z = sub->pos.z - lookPosVec.z;
            workingDirVec.x = sub->pos.x + workingDirVec.x;
            workingDirVec.y = sub->pos.y + workingDirVec.y;
            workingDirVec.z = sub->pos.z + workingDirVec.z;
            sithAIMove_AISetLookPosEyeLevel(pLocal, (rdVector3 *) (&workingDirVec));
          }
          sithAIMove_AISetMoveTargetPos(pLocal, &lookPosVec, dist);
          return 0;
        }

        mask |= sel;
        pState->aParams[2] = (f32) ((u32) mask);
        return 0;
      }
    }

    case SITHAI_EVENT_GOAL_REACHED:
    {
      if (pLocal->modeU.mode_s & 0x01000000)
      {
        if (pState->aParams[3] == 3.0f)
        {
          if (pLocal->targetSightState == 0)
          {
            sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&pLocal->combatLookPos));
            sithAIUtil_AIPauseMove(pLocal, ((s16) (rand_next() % 1001)) + 0x7D0);
            pState->aParams[3] = 2.0f;
          }
          else
          {
            pLocal->modeU.mode_s &= ~0x01000000;
            return 0;
          }
        }
        else
          if (pState->aParams[3] == 2.0f)
        {
          if (pLocal->targetSightState == 0)
          {
            pLocal->modeU.mode_s &= ~0x01000000;
            return 0;
          }
          sithAIUtil_AIPauseMove(pLocal, ((s16) (rand_next() % 2001)) + 0x3E8);
          pState->aParams[3] = 3.0f;
        }
        lookPosVec.x = pLocal->combatLookPos.x - F5_PTR(SithThing, pLocal->pOwner)->pos.x;
        lookPosVec.y = pLocal->combatLookPos.y - F5_PTR(SithThing, pLocal->pOwner)->pos.y;
        lookPosVec.z = pLocal->combatLookPos.z - F5_PTR(SithThing, pLocal->pOwner)->pos.z;
        vec3_normalize(&lookPosVec);
        workingDirVec.x = pLocal->moveStartPos.x - F5_PTR(SithThing, pLocal->pOwner)->pos.x;
        workingDirVec.y = pLocal->moveStartPos.y - F5_PTR(SithThing, pLocal->pOwner)->pos.y;
        workingDirVec.z = pLocal->moveStartPos.z - F5_PTR(SithThing, pLocal->pOwner)->pos.z;
        vec3_normalize(&workingDirVec);
        sub->aiState = 1;
        upVec.x = sub->orient.rvec.z;
        upVec.y = sub->orient.lvec.z;
        upVec.z = sub->orient.uvec.z;
        if (dot_class_signed_result(&workingDirVec, &lookPosVec, &upVec) < 0.0f)
        {
          sub->aiArmedModeState = 0x201;
        }
        else
        {
          sub->aiArmedModeState = 0x401;
        }
        return 1;
      }
      if (pLocal->modeU.mode_s & SITHAI_MODE_CHASE_GOAL)
      {
        if (sithAIUtil_GetDistanceToTargetPos(F5_PTR(SithThing, pLocal->pOwner), ((rdVector3 *)&F5_PTR(SithThing, pLocal->pOwner)->pos), ((rdVector3 *)&pLocal->goalPos), -1.0f, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance, 0, &workingDirVec, &probeDist) != 0)
        {
          sithAIMove_AISetMovePos(pLocal, ((rdVector3 *)&pLocal->goalPos), 1.7f);
          sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&pLocal->goalPos));
          return 1;
        }
      }
      else
        if (F5_PTR(SithThing, pLocal->pTargetThing) != 0)
      {
        sithAIMove_AISetLookThing(pLocal, F5_PTR(SithThing, pLocal->pTargetThing));
      }
    }

    case SITHAI_EVENT_GOAL_UNREACHABLE:
      pState->aParams[1] = 0.0f;
      pState->aParams[2] = 0.0f;
      return 0;

  }

}
/* --- member 16: sithAIInstinct_Roam --- */
/* MATCHING TIER-1 C FUNCTION: sithAIInstinct_Roam @ 0x41030ed8 (1112 B, profile=gcc295_fpfix_o2_r4k_asn64) */


s32 sithAIInstinct_Roam(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 eventType, u32 pThing) {
    SithVec3Padded targetPosVec;
    SithVec3Padded headingVec;
    SithVec3Padded movePos;
    f32 roamSpeed = 0.75f;
    s32 bAllowVertical = 0;
    f32 roamRadius;
    f32 minRoamDist;
    f32 targetRoamDist;
    f32 d;
    f32 dist;
    void *dst;
    u32 flags2 = pLocal->modeU.mode;

    if (flags2 & 0xA12) {
        return 0;
    }
    if (eventType == 0x100) {
        if (pThing != 0 && (flags2 & 4) && !(pThing & 4)) {
            pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
            return 0;
        }
    }
    if (pLocal->modeU.mode & SITHAI_MODE_TRAVERSEWPNTS) {
        return 0;
    }

    roamRadius = pInstinct->fltArg[1];
    minRoamDist = (f32)F5_PTR(SithThing, pLocal->pOwner)->movesizeU.movesize * F5_INV_FX12_F + 0.03f;
    d = (f32)rand_next() * 3.05100002151e-05f;
    targetRoamDist = minRoamDist + d * ((roamRadius < 0.0f ? -roamRadius : roamRadius) - minRoamDist);
    dist = pInstinct->fltArg[3];
    if (dist != 0.0f) {
        roamSpeed = dist;
    }
    if (roamRadius > 0.0f) {
        targetPosVec.x = pLocal->homePos.x;
        targetPosVec.y = pLocal->homePos.y;
        targetPosVec.z = pLocal->homePos.z;
    } else {
        SithThing *p = F5_PTR(SithThing, pLocal->pOwner);
        targetPosVec.x = p->pos.x;
        targetPosVec.y = p->pos.y;
        targetPosVec.z = p->pos.z;
    }
    if (pInstinct->fltArg[2] != 0.0f) {
        bAllowVertical = 1;
    }

    switch (eventType) {
        default:
            return 0;
        case SITHAI_EVENT_TOUCHED:
        case SITHAI_EVENT_HIT_WALL:
        case SITHAI_EVENT_HIT_CLIFF:
        {
            s32 flags = 0x20C002;
            sithAIUtil_GetXYHeadingVector(F5_PTR(SithThing, pLocal->pOwner), &headingVec);
            headingVec.x = -headingVec.x;
            headingVec.y = -headingVec.y;
            headingVec.z = -headingVec.z;
            if (sithAIUtil_MakePathPos(pLocal, ((SithVec3Padded *)&F5_PTR(SithThing, pLocal->pOwner)->pos), minRoamDist, targetRoamDist, 45.0f, flags, &headingVec, &movePos) != 0) {
                sithAIMove_StopAIMovement(pLocal);
                if (sithAIMove_AISetMovePos(pLocal, &movePos, roamSpeed) != 0) {
                    sithAIMove_AISetLookPosEyeLevel(pLocal, &movePos);
                    goto ret1;
                }
            }
            goto try_pred;
        }
        case SITHAI_EVENT_GOAL_REACHED:
            if (!(pLocal->submodeU.submode & (SITHAI_SUBMODE_CONTINUOUSMOTION | SITHAI_SUBMODE_SEMICONTINUOUSMOTION))) {
                return 0;
            }
        case SITHAI_EVENT_NONE:
            pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
            if ((pLocal->modeU.mode & SITHAI_MODE_INSTINCTUSEWPNTS) && sithAIUtil_AIMoveToNextWpnt(pLocal, roamSpeed, 0.0f, 1) != 0) {
                return 0;
            }
            if (roamRadius > 0.0f) {
                SithThing *p = F5_PTR(SithThing, pLocal->pOwner);
                f32 dx = p->pos.x - pLocal->homePos.x;
                f32 dy = p->pos.y - pLocal->homePos.y;
                f32 dz = p->pos.z - pLocal->homePos.z;
                if (roamRadius < sqrtf(dx * dx + dy * dy + dz * dz)) {
                    sithAIMove_AISetLookPosEyeLevel(pLocal, ((SithVec3Padded *)&pLocal->homePos));
                    sithAIMove_AISetMovePos(pLocal, ((SithVec3Padded *)&pLocal->homePos), roamSpeed);
                    return 0;
                }
            }
        try_pred:
            if (sithAIUtil_MakeRoamPos(pLocal, &targetPosVec, minRoamDist, targetRoamDist, bAllowVertical, 2, &movePos) != 0) {
                if (sithAIMove_AISetMovePos(pLocal, &movePos, roamSpeed) != 0) {
                    sithAIMove_AISetLookPosEyeLevel(pLocal, &movePos);
                    goto ret1;
                }
            }
            dst = ((SithVec3Padded *)&pLocal->homePos);
            if (sithAIMove_AISetMovePos(pLocal, dst, roamSpeed) == 0) {
                return 0;
            }
            dst = ((SithVec3Padded *)&pLocal->homePos);
        ok:
            sithAIMove_AISetLookPosEyeLevel(pLocal, dst);
            return 1;
        ret1:
            return 1;
    }
}

/* --- member 17: sithAIInstinct_Flee --- */


s32 sithAIInstinct_Flee(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 event, SithThing *pThing) {
    SithVec3Padded direction;
    SithVec3Padded endPos;
    s32 threatRange;
    f32 minStep;
    f32 fleeingSpeed;
    f32 fleeRange;
    f32 panicTime;
    f32 angle;
    s32 bPanic;
    s32 ret;
    s32 flags;

    minStep = (f32)F5_PTR(SithThing, pLocal->pOwner)->movesizeU.movesize * F5_INV_FX12_F + 0.03f;
    panicTime = pInstinct->fltArg[2];
    fleeingSpeed = 1.5f;
    bPanic = 0;
    fleeRange = pInstinct->fltArg[0];

    if (!(pLocal->modeU.mode & SITHAI_MODE_FLEEING)) {
        if (0.0f < pState->aParams[0]) {
            goto clear_tail;
        }
        return 0;
    }

    pLocal->pGoalThing = 0;
    pLocal->pTargetThing = 0;
    if (pState->aParams[0] == 0.0f) {
        pState->aParams[0] = time_accum_f;
        bPanic = 1;
    }

    if (panicTime == 0.0f) {
        if (pLocal->modeU.mode & SITHAI_MODE_FLEEINGTOWAYPOINT) {
            panicTime = 25.1f;
        } else {
            panicTime = 10.0f;
        }
    }

    if (((s32)pLocal->pFleeFromThing) == 0) {
        goto clear_mid;
    }

    if (pState->aParams[0] + panicTime < time_accum_f) {
        goto clear_tail;
    }

    if (pInstinct->fltArg[4] != 0.0f) {
        fleeingSpeed = pInstinct->fltArg[4];
    }

    if (pInstinct->intArg[1] != 0) {
        pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[1]);
    } else {
        pState->msecNextUpdate = (u32)(gate_thresh_f + 5000.0f);
    }

    ret = sithAIUtil_GetDistanceToTarget(F5_PTR(SithThing, pLocal->pOwner), ((u8 *)&F5_PTR(SithThing, pLocal->pOwner)->pos), (pLocal->pFleeFromThing), -1.0f, fleeRange, 0, &direction, &threatRange);
    if (ret == 0) {
        goto do_switch;
    }
    if (bPanic != 0) {
    do_switch:
        switch (event) {
            case SITHAI_EVENT_MODECHANGED:
                if (pThing == 0) {
                    return 0;
                }
                if (!(pLocal->modeU.mode & SITHAI_MODE_FLEEING)) {
                    return 0;
                }
                if ((u32)pThing & 0x800) {
                    return 0;
                }
                direction.x = -direction.x;
                direction.y = -direction.y;
                direction.z = -direction.z;
                break;
            case SITHAI_EVENT_NONE:
            case SITHAI_EVENT_GOAL_REACHED:
                direction.x = -direction.x;
                direction.y = -direction.y;
                direction.z = -direction.z;
                break;
            case SITHAI_EVENT_TOUCHED:
                if (pThing != 0 && pThing->type == SITH_THING_PLAYER) {
                    return 1;
                }
            default:
                sithAIUtil_GetXYHeadingVector(F5_PTR(SithThing, pLocal->pOwner), &direction);
                pLocal->modeU.mode &= ~SITHAI_MODE_TRAVERSEWPNTS;
                break;
        }
    } else {
        if (pLocal->submodeU.submode & SITHAI_SUBMODE_CONTINUOUSWPNTMOTION) {
            return 0;
        }
    clear_tail:
        if (((s32)pLocal->pFleeFromThing) != 0) {
            sithAIMove_AISetLookPosEyeLevel(pLocal, F5_PTR(void, ((s32)pLocal->pFleeFromThing) + 0x70));
        }
    clear_mid:
        sithAIMove_StopAIMovement(pLocal);
        sithAIUtil_AISetMode(pLocal, 4);
        pState->aParams[0] = 0.0f;
        pLocal->pFleeFromThing = 0;
        return 0;
    }

    if (pLocal->modeU.mode & SITHAI_MODE_INSTINCTUSEWPNTS) {
        if (pLocal->modeU.mode & SITHAI_MODE_TRAVERSEWPNTS) {
            return 1;
        }
        if (sithAIUtil_AIMoveToNextWpnt(pLocal, fleeingSpeed, 0.0f, 0) != 0) {
            return 1;
        }
    }

    sithAIMove_StopAIMovement(pLocal);
    flags = 0x21002;
    if (0.0f < pInstinct->fltArg[5]) {
        minStep = pInstinct->fltArg[5];
    }
    angle = pInstinct->fltArg[3];
    if (angle != 0.0f) {
        if (angle < 0.0f) {
            flags = 0x2D002;
        } else {
            flags = 0x29002;
        }
    }

    if (sithAIUtil_MakePathPos(pLocal, ((u8 *)&F5_PTR(SithThing, pLocal->pOwner)->pos), minStep, fleeRange, angle, flags, &direction, &endPos) != 0) {
        if (sithAIMove_AISetMovePos(pLocal, &endPos, fleeingSpeed) != 0) {
            goto success;
        }
    }

    if (sithAIUtil_MakePathPos(pLocal, ((u8 *)&F5_PTR(SithThing, pLocal->pOwner)->pos), minStep, fleeRange, angle, 0x29001, &direction, &endPos) != 0) {
        if (sithAIMove_AISetMovePos(pLocal, &endPos, fleeingSpeed) != 0) {
success:
            sithAIMove_AISetLookPosEyeLevel(pLocal, &endPos);
            return 1;
        }
    }

    goto clear_tail;
}

/* --- member 18: sithAIInstinct_BasicFallow --- */


#define FABS(x) ((x) < 0.0f ? -(x) : (x))
#define CLAMP_ZERO(x) ((FABS(x) > 0.00001f) ? (x) : 0.0f)

s32 sithAIInstinct_BasicFallow(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState, u32 eventType, void *pObjectWord) {
    SithVec3Padded pathPosVec;
    SithVec3Padded toDirVec;
    SithVec3Padded targetVec;
    SithVec3Padded heading;
    f32 pathMoveDistFloat;
    SithAiFollowThing *self;
    SithAiFollowThing *target;
    f32 moveSpeed = 1.0f;
    f32 move_dist = 0.0f;

    self = F5_PTR(SithAiFollowThing, pLocal->pOwner);
    if ((pLocal->modeU.mode_s) & 0x01000810) {
        return 0;
    }
    if ((pLocal->modeU.mode_s) & SITHAI_MODE_CIRCLESTRAFING) {
        if ((pLocal->modeU.mode_s) & SITHAI_MODE_MOVING) {
            return 0;
        }
        pLocal->modeU.mode_s &= ~SITHAI_MODE_CIRCLESTRAFING;
    }
    if ((pLocal->modeU.mode_s) & SITHAI_MODE_TRAVERSEWPNTS) {
        return 0;
    }
    if (eventType & 0x8204) {
        if ((pLocal->modeU.mode_s) & SITHAI_MODE_SEARCHING) {
            return 0;
        }
        if (!((pLocal->modeU.mode_s) & (SITHAI_MODE_MOVING | SITHAI_MODE_ACTIVE))) {
            return 0;
        }
        if ((pLocal->submodeU.submode_s) & 4) {
            return 1;
        }
        sithAIUtil_GetXYHeadingVector(self, &heading.x);
        if (pState->aParams[0] > 3.0f) {
            f32 rad;
            pState->aParams[0] = 0.0f;
            pState->aParams[1] = 0.0f;
            pLocal->savedMovePos.x = pLocal->movePos.x;
            pLocal->savedMovePos.y = pLocal->movePos.y;
            pLocal->savedMovePos.z = pLocal->movePos.z;
            heading.x = -heading.x;
            heading.y = -heading.y;
            heading.z = -heading.z;
            rad = (f32)(s32)self->movesize * F5_INV_FX12_F * 4.0f;
            pathPosVec.x = self->path_pos_vec_x + heading.x * rad;
            pathPosVec.y = self->path_pos_vec_y + heading.y * rad;
            pathPosVec.z = self->path_pos_vec_z + heading.z * rad;
            pathMoveDistFloat = rad;
            if (sithAIUtil_SweepMoveToPathPos(pLocal, &pathPosVec.x, 0.0f, 60.0f, 30.0f, 0x100) != 0) {
                pLocal->submodeU.submode_s |= 8;
                return 1;
            }
            return 0;
        }
    }
    if (eventType & 0x8604) {
        pState->aParams[1] = 1.0f;
    }
    if ((pInstinct->intArg[5] != 0) && (sithPuppet_IsAnyModeOnTrack(self, SITHPUPPETSUBMODE_FIRE, SITHPUPPETSUBMODE_FIRE4) != 0)) {
        pState->msecNextUpdate = (u32)(gate_thresh_f + 500.0f);
        return 0;
    }
    target = F5_PTR(SithAiFollowThing, pLocal->pGoalThing);
    if (target == NULL) {
        return 0;
    }
    sithAIUtil_UpdateGoalSight(pLocal);

    switch (eventType) {
    case SITHAI_EVENT_TOUCHED:
    case SITHAI_EVENT_HIT_THING:
        if (pObjectWord != NULL) {
            SithAiFollowThing *other = (SithAiFollowThing *)pObjectWord;
            if (other->mode_code_u8 == 0xA) {
                return 0;
            }
            toDirVec.x = self->path_pos_vec_x - other->path_pos_vec_x;
            toDirVec.y = self->path_pos_vec_y - other->path_pos_vec_y;
            toDirVec.z = 0.0f;
            vec3_normalize(&toDirVec.x);
            if ((heading.x * toDirVec.x + heading.y * toDirVec.y + heading.z * toDirVec.z) > 0.0f) {
                return 1;
            }
        }
        pState->aParams[0] += 1.0f;
        (*(s32 *)&pLocal->submodeU.submode_s) |= 4;
        return sithAIUtil_SweepMoveToPathPos(pLocal, &pLocal->movePos.x, 45.0f, 135.0f, 45.0f, 0x100) != 0;

    case SITHAI_EVENT_HIT_WALL:
        if (pObjectWord == NULL) {
            return 0;
        }
        {
            f32 r;
            SithWpNorm *hit = (SithWpNorm *)pObjectWord;
            WpCtx *wp = F5_PTR_GET(wp_ctx_ptr, WpCtx);
            s32 idx = hit->z & 0x3FFF;
            SithWpNorm *norms = F5_PTR(SithWpNorm, wp->normals);
            toDirVec.x = (f32)norms[idx].x * F5_INV_FX14_F;
            toDirVec.y = (f32)norms[idx].y * F5_INV_FX14_F;
            toDirVec.z = 0.0f;
            toDirVec.x = CLAMP_ZERO(toDirVec.x);
            toDirVec.y = CLAMP_ZERO(toDirVec.y);
            toDirVec.z = CLAMP_ZERO(toDirVec.z);
            vec3_normalize(&toDirVec.x);
            if ((pLocal->targetSightState2) == 0) {
                f32 dot1, dot2;
                targetVec.x = pLocal->targetPos.x;
                targetVec.y = pLocal->targetPos.y;
                targetVec.z = 0.0f;
                targetVec.x = CLAMP_ZERO(targetVec.x);
                targetVec.y = CLAMP_ZERO(targetVec.y);
                targetVec.z = CLAMP_ZERO(targetVec.z);
                vec3_normalize(&targetVec.x);
                dot1 = heading.x * targetVec.x + heading.y * targetVec.y;
                dot2 = heading.x * toDirVec.x + heading.y * toDirVec.y;
                if (dot1 > 0.701f && dot2 > -0.966) {
                    return 1;
                }
            }
            if (F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->rank < 0.5f) {
                if ((f32)rand_next() * 0.00003051f > F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->rank) {
                    return 0;
                }
            }
            (*(s32 *)&pLocal->submodeU.submode_s) |= 4;
            pState->aParams[0] += 1.0f;
            if ((pLocal->targetSightState2) == 0) {
                s32 res;
                r = (f32)(s32)self->movesize * F5_INV_FX12_F;
                pathMoveDistFloat = r * 2.0f;
                res = sithAIUtil_CheckPathToPos(pLocal, self->to_pos_s32, &self->path_pos_vec_x, 0x2120, r, pathMoveDistFloat, 0, &toDirVec.x, &pathPosVec.x);
                if (res != 0 && !(res & 2)) {
                    sithAIMove_AISetLookPosEyeLevel(pLocal, &pathPosVec.x);
                    sithAIMove_AISetMoveTargetPos(pLocal, &pathPosVec.x, 1.0f);
                    return 1;
                }
            }
            {
                f32 tmp = (f32)(s32)self->movesize * F5_INV_FX12_F;
                if (!(tmp > 0.089999996f)) {
                    r = 0.089999996f;
                } else {
                    r = tmp;
                }
            }
            pathMoveDistFloat = r + (f32)rand_next() * 0.00003051f * 0.1f;
            if (sithAIUtil_MakePathPos(pLocal, &self->path_pos_vec_x, r, pathMoveDistFloat, 45.0f, 0x8102, &toDirVec.x, &pathPosVec.x) != 0) {
                sithAIMove_StopAIMovement(pLocal);
                sithAIMove_AISetLookPosEyeLevel(pLocal, &pathPosVec.x);
                sithAIMove_AISetMoveTargetPos(pLocal, &pathPosVec.x, 1.0f);
                return 1;
            }
        }
        return 0;

    case SITHAI_EVENT_NONE:
        if (pInstinct->intArg[0] != 0) {
            pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)pInstinct->intArg[0]);
        }
        goto do_move;

    case SITHAI_EVENT_GOAL_REACHED:
        pState->aParams[0] = 0.0f;
        if (pState->aParams[1] == 1.0f) {
            pState->aParams[1] = 0.0f;
            sithAIMove_AISetLookPosEyeLevel(pLocal, &target->path_pos_vec_x);
        }
        if ((pLocal->modeU.mode_s) & SITHAI_MODE_SEARCHING) {
            return 0;
        }
        if (!((pLocal->submodeU.submode_s) & (SITHAI_SUBMODE_CONTINUOUSMOTION | SITHAI_SUBMODE_SEMICONTINUOUSMOTION))) {
            return 0;
        }

    do_move:
        pLocal->submodeU.submode_s &= ~SITHAI_SUBMODE_BACKING_OR_IN_RANGE;
        if (!(self->flags2 & 0x08000000) && (target->phys_flags.i & 0x0F000000)) {
            return 0;
        }
        {
            f32 min_d = pInstinct->fltArg[1];
            f32 max_d;
            f32 mid_d;
            if ((pLocal->modeU.mode_s) & 0x100000) {
                f32 r = (f32)(s32)self->movesize * F5_INV_FX12_F * 3.0f;
                moveSpeed = 2.0f;
                max_d = (r < min_d) ? r : min_d;
                mid_d = 0.0f;
            } else {
                max_d = pInstinct->fltArg[2];
                mid_d = pInstinct->fltArg[3];
                if (sithWeapon_HasWeaponSelected(self) != 0) {
                    mid_d = 0.0f;
                    max_d = sithWeapon_GetWeaponMaxAimDistance(self->aim_distance_s8) - 0.1f;
                }
                if ((pLocal->submodeU.submode_s) & SITHAI_SUBMODE_HALVE_FOLLOW_DIST) {
                    min_d *= 0.5f;
                    max_d *= 0.5f;
                    mid_d *= 0.5f;
                }
            }
            if (((pLocal->submodeU.submode_s) & SITHAI_SUBMODE_USEMATCHVELOCITY) &&
                (F5_PTR(SithAiFollowThing, pLocal->pGoalThing)->vel_x != 0.0f || F5_PTR(SithAiFollowThing, pLocal->pGoalThing)->vel_y != 0.0f || F5_PTR(SithAiFollowThing, pLocal->pGoalThing)->vel_z != 0.0f) &&
                pLocal->targetDistance >= 0.0f &&
                pLocal->targetDistance <= 2.0f * ((f32)(s32)self->movesize * F5_INV_FX12_F)) {
                pLocal->modeU.mode_s |= SITHAI_MODE_MATCH_GOAL_VEL;
            } else {
                pLocal->modeU.mode_s &= ~SITHAI_MODE_MATCH_GOAL_VEL;
            }

            if ((pLocal->targetSightState2) == 0 || (pLocal->targetSightState2) == 2) {
                pLocal->modeU.mode_s &= ~SITHAI_MODE_CHASE_GOAL;
                if (!((pLocal->submodeU.submode_s) & SITHAI_SUBMODE_CONTINUOUSWPNTMOTION)) {
                    sithAIUtil_AIClearMode(pLocal, 0x04000000);
                }
                sithAIMove_AISetLookPosEyeLevel(pLocal, &target->path_pos_vec_x);
                if (pLocal->targetDistance > max_d) {
                    move_dist = pLocal->targetDistance - max_d;
                } else if (pLocal->targetDistance < min_d) {
                    if (mid_d != 0.0f) {
                        move_dist = pLocal->targetDistance - mid_d;
                    } else {
                        move_dist = pLocal->targetDistance - min_d;
                    }
                }
                if (move_dist != 0.0f) {
                    if (move_dist < 0.0f) {
                        pLocal->submodeU.submode_s |= SITHAI_SUBMODE_BACKING_OR_IN_RANGE;
                    }
                    pathPosVec.x = self->path_pos_vec_x + pLocal->targetPos.x * move_dist;
                    pathPosVec.y = self->path_pos_vec_y + pLocal->targetPos.y * move_dist;
                    pathPosVec.z = self->path_pos_vec_z + pLocal->targetPos.z * move_dist;
                    if (self->phys_flags.i & 0x2000) {
                        pathPosVec.z = target->path_pos_vec_z + (f32)(s32)self->movesize * F5_INV_FX12_F;
                    } else if (self->flags_s32 & 0x02000000) {
                        pathPosVec.z = target->path_pos_vec_z;
                    }
                } else {
                    pLocal->submodeU.submode_s |= SITHAI_SUBMODE_BACKING_OR_IN_RANGE;
                    if (!(self->phys_flags.i & 0x2000)) {
                        return 0;
                    }
                    move_dist = target->path_pos_vec_z + (f32)(s32)self->movesize * F5_INV_FX12_F * 0.5f;
                    if (FABS(self->path_pos_vec_z - move_dist) <= 0.05f) {
                        return 0;
                    }
                    pathPosVec.x = self->path_pos_vec_x;
                    pathPosVec.y = self->path_pos_vec_y;
                    pathPosVec.z = move_dist;
                }
                {
                    s32 hit = sithAIUtil_GetDistanceToTargetPos(target, &target->path_pos_vec_x, &pathPosVec.x, -1.0f, F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->sightDistance, 0, &toDirVec.x, &pathMoveDistFloat);
                    if (pInstinct->fltArg[4] != 0.0f || hit == 0) {
                        sithAIMove_AISetMovePos(pLocal, &pathPosVec.x, moveSpeed);
                        return 1;
                    }
                    if ((pLocal->modeU.mode_s) & SITHAI_MODE_WANTALLEVENTS) {
                        sithAI_EmitEvent(pLocal, 0x80000, 0);
                    }
                    return 0;
                }
            } else {
                if ((pLocal->modeU.mode_s) & SITHAI_MODE_CHASE_GOAL) {
                    return 0;
                }
                if ((target->mode_code_u8 == 0xA || target->mode_code_u8 == 2) && (target->flags2 & 0x80)) {
                    return 0;
                }
                if (self->flags2 & 0x800) {
                    return 0;
                }
                pLocal->modeU.mode_s |= SITHAI_MODE_CHASE_GOAL;
                return 1;
            }
        }

    case SITHAI_EVENT_HIT_CLIFF:
    case SITHAI_EVENT_GOAL_UNREACHABLE:
        return 0;
    }
    return 0;
}
/* --- member 19: sithAIInstinct_WallCrawl --- */


s32 sithAIInstinct_WallCrawl(SithAIControlBlock *pLocal, s32 pInstinct, SithAIInstinctState *pState, u32 eventType, SithWpNorm *pSurfaceWord) {
    SithThing *sub;
    f32 thresh;
    f32 buf[16];
    f32 diff;

    sub = F5_PTR(SithThing, pLocal->pOwner);
    if ((eventType & 0x100200) != 0) {
        if ((pLocal->modeU.mode & (SITHAI_MODE_MOVING | SITHAI_MODE_ACTIVE)) == 0) {
            return 0;
        }
    }

    thresh = (f32)sub->movesizeU.movesize * F5_INV_FX12_F + 0.03f;
    if (pLocal->modeU.mode & (SITHAI_MODE_ATTACKING | SITHAI_MODE_ACTIVE)) {
        sithAIUtil_UpdateGoalSight(pLocal);
        sithAIUtil_AIGetMovePos((s32)pLocal, 0x100, (s32)buf);
    } else {
        sithAIUtil_AIGetMovePos((s32)pLocal, 0x400, (s32)buf);
    }

    diff = buf[2] - sub->pos.z;
    switch (eventType) {
        case SITHAI_EVENT_HIT_CLIFF:
            if (pLocal->modeU.mode & SITHAI_MODE_WALLCRAWLING) {
                sithAIMove_Unreachable((s32)pLocal);
                return 1;
            }
            return 0;

        case SITHAI_EVENT_TOUCHED:
        case SITHAI_EVENT_HIT_THING:
            if (pLocal->modeU.mode & SITHAI_MODE_WALLCRAWLING) {
                return 1;
            }
            break;

        case SITHAI_EVENT_HIT_FLOOR:
        case SITHAI_EVENT_LAND_FLOOR:
            if (pSurfaceWord == 0) {
                break;
            }
            if (pLocal->modeU.mode & 0x400000) {
                pLocal->modeU.mode &= ~0x400000;
                return 1;
            } else if (pLocal->modeU.mode & SITHAI_MODE_WALLCRAWLING) {
                sithAIUtil_AIClearMode((s32)pLocal, 0x200000);
                goto after_switch;
            }
            break;

        case SITHAI_EVENT_HIT_WALL:
            if (pLocal->submodeU.submode & 0x8000004) {
                return 1;
            }
            if (pSurfaceWord == 0) {
                break;
            }
            if (pLocal->modeU.mode & SITHAI_MODE_WALLCRAWLING) {
                goto after_switch;
            }
            if (!(thresh < diff)) {
                break;
            }
            sithAIUtil_AISetMode(pLocal, 0x200000);
            goto after_switch;

        case SITHAI_EVENT_NONE:
            if (!(pLocal->modeU.mode & SITHAI_MODE_WALLCRAWLING)) {
                break;
            }
            if ((sub->attachFlags & SITH_ATTACH_SURFACE) && (F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[sub->surfIdxU.surfIdx_s].flags & 1)) {
                sithAIUtil_AIClearMode((s32)pLocal, 0x200000);
            }
            pState->msecNextUpdate = (u32)(gate_thresh_f + 500.0f);
            return 1;

        default:
            return 0;
    }

    if (pLocal->modeU.mode & 0x1004814) {
        return 0;
    }
    return sithAIInstinct_BasicFallow(pLocal, F5_PTR(void, pInstinct), pState, eventType, F5_PTR(void, pSurfaceWord));

after_switch:
    if (((pLocal->submodeU.submode & 4) == 0) & (pSurfaceWord != 0)) {
        f32 valF[16];
        f32 v2[16];
        u32 idx;
        SithWpNorm *tris;

        v2[0] = sub->orient.rvec.y;
        v2[1] = sub->orient.lvec.y;
        v2[2] = sub->orient.uvec.y;
        idx = pSurfaceWord->z & 0x3FFF;
        tris = F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals);
        valF[0] = (f32)tris[idx].x * 6.1035156e-05f;
        valF[1] = (f32)tris[idx].y * 6.1035156e-05f;
        valF[2] = (f32)tris[idx].z * 6.1035156e-05f;
        if (v2[0] * valF[0] + v2[1] * valF[1] + v2[2] * valF[2] >= 0.0f) {
            return 1;
        }
        pLocal->submodeU.submode |= 4;
        pLocal->savedMovePos.x = valF[0];
        pLocal->savedMovePos.y = valF[1];
        pLocal->savedMovePos.z = valF[2];
        if (sithAIMove_StartSpecialMove((s32)pLocal, 0x40) == 0) {
            sithThing_AttachThingToSurface((s32)sub, (s32)pSurfaceWord, 1);
        }
    }
    return 1;
}
/* --- member 20: sithAIInstinct_SnakeMungeTestCheck --- */


s32 sithAIInstinct_SnakeMungeTestCheck(SithThing *pLocal, rdVector3 *pDirVec, f32 moveDistFloat, f32 *pOutPosArr) {
    SithThing *p = pLocal->flagsU.flags;
    f32 valF = 0.0f;
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vA8;
    SithVec3Padded vE8;
    SithVec3Padded vecBuf2;

    active_chain_node_record_table_build(p);
    if (((SithQuetzUserBlock *)p->pUserBlock)->bPosFudged != 0) {
        valF = ((SithQuetzUserBlock *)p->pUserBlock)->pushDist;
    }

    {
        f32 step = moveDistFloat + ai_move_backoff_distance;
        vecBuf0.x = p->pos.x + pDirVec->x * step;
        vecBuf0.y = p->pos.y + pDirVec->y * step;
        vecBuf0.z = p->pos.z + pDirVec->z * step;
    }

    pOutPosArr[0] = p->pos.x + pDirVec->x * moveDistFloat;
    pOutPosArr[1] = p->pos.y + pDirVec->y * moveDistFloat;
    pOutPosArr[2] = p->pos.z + pDirVec->z * moveDistFloat;

    vE8.x = p->pos.x;
    vE8.y = p->pos.y;
    vE8.z = p->pos.z;
    vE8.z += (g_sithAIInstinct_snakePathStepHeight - sithPhysics_GetThingHeight(p)) + 0.002f - valF;
    vecBuf0.z += (g_sithAIInstinct_snakePathStepHeight - sithPhysics_GetThingHeight(p)) + 0.002f - valF;
    vecBuf1.x = vE8.x;
    vecBuf1.y = vE8.y;
    vecBuf1.z = vE8.z;

    {
        f32 len;
        s32 box = sithCollision_FindSectorAtThing(*(u32 *)&p->inSector.pInSector, &p->pos, ((rdVector3 *)&vE8.x), 0.0f);
        if (box == 0) {
            return 0;
        }
        vA8.x = vecBuf1.x - vE8.x;
        vA8.y = vecBuf1.y - vE8.y;
        vA8.z = vecBuf1.z - vE8.z;

        vA8.x = ((vA8.x < 0.0f) ? (-vA8.x > 1e-05f) : (vA8.x > 1e-05f)) ? vA8.x : 0.0f;
        vA8.y = ((vA8.y < 0.0f) ? (-vA8.y > 1e-05f) : (vA8.y > 1e-05f)) ? vA8.y : 0.0f;
        vA8.z = ((vA8.z < 0.0f) ? (-vA8.z > 1e-05f) : (vA8.z > 1e-05f)) ? vA8.z : 0.0f;

        if (vA8.x != 0.0f || vA8.y != 0.0f || vA8.z != 0.0f) {
            return 0;
        }
        {
            s32 r = sithAIUtil_CheckPathToPos(pLocal, box, ((rdVector3 *)&vE8.x), 0x00062010, 0.0f, moveDistFloat + ai_move_backoff_distance, g_sithAIInstinct_snakePathStepHeight, pDirVec, ((rdVector3 *)&vecBuf2.x));
            switch (r) {
            case SITHAI_PATHCHECK_BLOCKED:
                return 0;
            case SITHAI_PATHCHECK_CLEAR:
                return 1;
            default:
                {
                f32 dx = vE8.x - vecBuf2.x;
                f32 dy = vE8.y - vecBuf2.y;
                len = sqrtf(dx * dx + dy * dy);
                if (len - ai_move_backoff_distance >= g_sithAIInstinct_snakeMinMoveDist) {
                    pOutPosArr[0] = p->pos.x + pDirVec->x * (len - ai_move_backoff_distance);
                    pOutPosArr[1] = p->pos.y + pDirVec->y * (len - ai_move_backoff_distance);
                    pOutPosArr[2] = p->pos.z + pDirVec->z * (len - ai_move_backoff_distance);
                    return 1;
                } else {
                    goto fail;
                }
            }
            }
        }
    }
fail:
    return 0;
}
/* --- member 21: sithAIInstinct_SnakeFindMovePos --- */

void sithAIInstinct_SnakeFindMovePos(SithAIControlBlock *pLocal, rdVector3 *pMovePos, rdVector3 *pAltPos) {
    SithVec3Padded ownerLVec;
    SithVec3Padded angles;
    SithVec3Padded diff;
    SithVec3Padded probe;
    SithVec3Padded dir;
    SithVec3Padded ownerLVec2;
    SithThing *sub;
    s32 hit;
    s32 sign;
    s32 cnt;
    f32 z = 0.0f;
    f32 ang;

    sub = F5_PTR(SithThing, pLocal->pOwner);
    angles.z = z;
    angles.y = z;
    angles.x = z;

    ownerLVec2.x = sub->orient.rvec.y;
    ownerLVec2.y = sub->orient.lvec.y;
    ownerLVec2.z = sub->orient.uvec.y;

    dir.x = pMovePos->x - sub->pos.x;
    dir.y = pMovePos->y - sub->pos.y;
    dir.z = pMovePos->z - sub->pos.z;
    vec3_normalize(&dir);
    dot_class_signed_result(&dir, &ownerLVec2, &def_plane_nrm_x);
    dir.z = z;

    hit = 0;
    diff.x = pMovePos->x - sub->pos.x;
    diff.y = pMovePos->y - sub->pos.y;
    diff.z = pMovePos->z - sub->pos.z;
    if (sithAIInstinct_SnakeMungeTestCheck(pLocal, &probe, vec3_normalize_copy(&probe, &diff), pMovePos)) {
        return;
    }

    diff.x = pAltPos->x - sub->pos.x;
    diff.y = pAltPos->y - sub->pos.y;
    diff.z = pAltPos->z - sub->pos.z;
    if (sithAIInstinct_SnakeMungeTestCheck(pLocal, &probe, vec3_normalize_copy(&probe, &diff), pMovePos)) {
        return;
    }

    if (((f32)rand_next() * 3.051e-05f - 0.5f) < z) {
        sign = -1;
    } else {
        sign = 1;
    }

    cnt = g_sithAIInstinct_snakeSearchMaxSteps;
    probe.x = sub->orient.rvec.y;
    probe.y = sub->orient.lvec.y;
    probe.z = sub->orient.uvec.y;
    ang = z;

    do {
        if (sithAIInstinct_SnakeMungeTestCheck(pLocal, &probe, g_sithAIInstinct_snakeSearchProbeDist, pMovePos)) {
            hit = 1;
        }
        if (ang == 0.0f) {
            ang = g_sithAIInstinct_snakeSearchStepAngle * (f32)sign;
        } else if (ang < 0.0f) {
            if ((f32)sign == -1.0f) {
                ang = -ang;
            } else {
                ang = -ang + g_sithAIInstinct_snakeSearchStepAngle * (f32)sign;
            }
        } else {
            if ((f32)sign == 1.0f) {
                ang = -ang;
            } else {
                ang = -ang + g_sithAIInstinct_snakeSearchStepAngle * (f32)sign;
            }
        }
        angles.y = ang;
        ownerLVec.x = sub->orient.rvec.y;
        ownerLVec.y = sub->orient.lvec.y;
        ownerLVec.z = sub->orient.uvec.y;
        xform_euler_wrap_trio(&probe, &ownerLVec, &angles);
    } while (!hit && cnt-- != 0);

    if (!hit) {
        pMovePos->x = sub->pos.x;
        pMovePos->y = sub->pos.y;
        pMovePos->z = sub->pos.z;
    }
}
/* --- member 22: sithAIInstinct_SnakeFollow --- */


#define CLAMP(x, lo, hi) (((x) < (lo)) ? (lo) : (((x) > (hi)) ? (hi) : (x)))

s32 sithAIInstinct_SnakeFollow(SithAIControlBlock *pLocal, f32 pInstinct, SithAIInstinctState *pState, u32 eventType, u8 *pObjectWord) {
    SithVec3Padded ownerOrientVec;
    SithVec3Padded ownerRightVec;
    SithVec3Padded movePosVec;
    SithVec3Padded altPos;
    SithVec3Padded angleVecA;
    SithVec3Padded angleVecB;
    SithVec3Padded workDirVec;
    f32 dot_fwd;
    f32 dot_side;
    f32 ang_abs;
    f32 thresh_hi;
    f32 thresh_lo;
    f32 dist;
    f32 ang1;
    f32 ang2;
    f32 len1;
    f32 len2;
    s32 do_steer;
    SithThing *pPhysState;

    do_steer = 1;
    pPhysState = F5_PTR(SithThing, pLocal->pOwner);
    switch (eventType) {
    case SITHAI_EVENT_HIT_WALL:
    case SITHAI_EVENT_HIT_CLIFF:
    case SITHAI_EVENT_HIT_THING:
        if (!(pLocal->modeU.mode & SITHAI_MODE_MOVING)) {
            return 1;
        }
        if (!(pLocal->modeU.mode & SITHAI_MODE_ACTIVE)) {
            return 1;
        }
        break;
    case SITHAI_EVENT_TOUCHED:
        do_steer = (pObjectWord[4] != 0xA);
        break;
    case SITHAI_EVENT_NONE:
        do_steer = (pLocal->modeU.mode & SITHAI_MODE_MOVING) ^ 1;
        break;
    case SITHAI_EVENT_GOAL_REACHED:
        break;
    default:
    ret_zero:
        return 0;
    }

    if (F5_PTR(SithThing, pLocal->pGoalThing) == 0) {
        pLocal->submodeU.submode &= ~SITHAI_SUBMODE_CONTINUOUSMOTION;
        return 0;
    }

    pState->msecNextUpdate = (u32)(gate_thresh_f + 500.0f);
    sithAIUtil_UpdateGoalSight(pLocal);
    sithAIUtil_UpdateTargetSight(pLocal, 0);

    if (pLocal->targetSightState2 == 0 || pLocal->targetSightState2 == 2) {
        pState->aParams[0] = 0.0f;
        dist = pLocal->targetDistance;
        workDirVec.x = pLocal->targetPos.x;
        workDirVec.y = pLocal->targetPos.y;
        workDirVec.z = pLocal->targetPos.z;
        pLocal->modeU.mode |= SITHAI_MODE_LOSTSIGHTOFGOAL;
    } else {
        pState->aParams[0] = 1.0f;
        workDirVec.x = pLocal->goalPos.x - F5_PTR(SithThing, pLocal->pOwner)->pos.x;
        workDirVec.y = pLocal->goalPos.y - F5_PTR(SithThing, pLocal->pOwner)->pos.y;
        workDirVec.z = pLocal->goalPos.z - F5_PTR(SithThing, pLocal->pOwner)->pos.z;
        dist = vec3_normalize(&workDirVec);
        pLocal->modeU.mode &= ~SITHAI_MODE_LOSTSIGHTOFGOAL;
    }

    if (do_steer != 0) {
        ownerOrientVec.x = F5_PTR(SithThing, pLocal->pOwner)->orient.rvec.y;
        ownerOrientVec.y = F5_PTR(SithThing, pLocal->pOwner)->orient.lvec.y;
        ownerOrientVec.z = F5_PTR(SithThing, pLocal->pOwner)->orient.uvec.y;
        ownerRightVec.x = F5_PTR(SithThing, pLocal->pOwner)->orient.rvec.x;
        ownerRightVec.y = F5_PTR(SithThing, pLocal->pOwner)->orient.lvec.x;
        ownerRightVec.z = F5_PTR(SithThing, pLocal->pOwner)->orient.uvec.x;
        dot_fwd = (ownerOrientVec.x * workDirVec.x) + (ownerOrientVec.y * workDirVec.y) + (ownerOrientVec.z * workDirVec.z);
        dot_side = (ownerRightVec.x * workDirVec.x) + (ownerRightVec.y * workDirVec.y) + (ownerRightVec.z * workDirVec.z);
        ang_abs = (dot_class_signed_result(&ownerOrientVec, &workDirVec, &def_plane_nrm_x) < 0.0f)
                      ? -dot_class_signed_result(&ownerOrientVec, &workDirVec, &def_plane_nrm_x)
                      : dot_class_signed_result(&ownerOrientVec, &workDirVec, &def_plane_nrm_x);
        F5_PTR(SithThing, pLocal->pOwner)->orient.rvec.y = ownerOrientVec.x;
        F5_PTR(SithThing, pLocal->pOwner)->orient.lvec.y = ownerOrientVec.y;
        F5_PTR(SithThing, pLocal->pOwner)->orient.uvec.y = ownerOrientVec.z;

        if (*(u32 *)&pLocal->modeU.mode & SITHAI_MODE_ATTACKING) {
            thresh_hi = g_sithAIInstinct_snakeAttackFarDist;
            thresh_lo = g_sithAIInstinct_snakeAttackNearDist;
        } else {
            thresh_hi = g_sithAIInstinct_snakeFollowFarDist;
            thresh_lo = g_sithAIInstinct_snakeFollowNearDist;
        }

        if (dot_fwd <= g_sithAIInstinct_snakeBehindDotThresh) {
            if (((f32)rand_next() * 3.051e-05f) - 0.5f < 0.0f) {
                ang1 = -snake_follow_turn_angle;
            } else {
                ang1 = snake_follow_turn_angle;
            }
            ang2 = -ang1;
            len1 = g_sithAIInstinct_snakeTurnTravelDist;
            len2 = g_sithAIInstinct_snakeTurnTravelDist;
        } else if (dot_fwd < sithAIInstinct_snakeTurnDotThresh) {
            ang1 = snake_follow_turn_angle;
            ang2 = g_sithAIInstinct_snakeTurnAngleAlt;
            len1 = g_sithAIInstinct_snakeTurnTravelDist;
            len2 = g_sithAIInstinct_snakeTurnTravelDist;
        } else if (dist > thresh_hi) {
            if (sithAIInstinct_snakePrevDotFwd < sithAIInstinct_snakeTurnDotThresh) {
                ang1 = ang_abs;
                ang2 = 0.0f;
                len1 = g_sithAIInstinct_snakeRecoverTravelDist;
                len2 = g_sithAIInstinct_snakeRecoverTravelDist;
            } else {
                ang1 = ang_abs + g_sithAIInstinct_snakeApproachYawAdd;
                if (ang1 < 0.0f) {
                    ang1 = 0.0f;
                } else if (ang1 > sithAIInstinct_snakeMaxTurnAngle) {
                    ang1 = sithAIInstinct_snakeMaxTurnAngle;
                }
                ang2 = -g_sithAIInstinct_snakeApproachYawSub + ang_abs;
                len1 = g_sithAIInstinct_snakeApproachTravelDist;
                len2 = g_sithAIInstinct_snakeApproachTravelDist;
            }
        } else if (dist > thresh_lo) {
            ang2 = ang_abs;
            ang1 = ang2;
            if (pLocal->modeU.mode & SITHAI_MODE_ATTACKING) {
                len1 = dist - 0.1f;
                len1 = CLAMP(len1, 0.1f, dist);
                len2 = dist - 0.45f;
                len2 = CLAMP(len2, 0.1f, dist);
            } else {
                len1 = dist;
                len2 = len1 - 0.05f;
                len2 = CLAMP(len2, 0.1f, len1);
            }
        } else {
            len2 = dist + 0.1f;
            len1 = len2;
            ang1 = -ang_abs;
            ang2 = ang_abs + ang_abs;
        }

        sithAIInstinct_snakePrevDotFwd = dot_fwd;
        if (dot_side > 0.0f) {
            angleVecA.x = 0.0f;
            angleVecA.z = 0.0f;
            angleVecB.x = 0.0f;
            angleVecB.z = 0.0f;
            angleVecA.y = -ang1;
            angleVecB.y = -ang2;
        } else {
            angleVecA.x = 0.0f;
            angleVecA.y = ang1;
            angleVecA.z = 0.0f;
            angleVecB.x = 0.0f;
            angleVecB.y = ang2;
            angleVecB.z = 0.0f;
        }

        ownerOrientVec.x = F5_PTR(SithThing, pLocal->pOwner)->orient.rvec.y;
        ownerOrientVec.y = F5_PTR(SithThing, pLocal->pOwner)->orient.lvec.y;
        ownerOrientVec.z = F5_PTR(SithThing, pLocal->pOwner)->orient.uvec.y;
        xform_euler_wrap_trio(&workDirVec, &ownerOrientVec, &angleVecA);
        movePosVec.x = F5_PTR(SithThing, pLocal->pOwner)->pos.x + (workDirVec.x * len1);
        movePosVec.y = F5_PTR(SithThing, pLocal->pOwner)->pos.y + (workDirVec.y * len1);
        movePosVec.z = F5_PTR(SithThing, pLocal->pOwner)->pos.z + (workDirVec.z * len1);
        xform_euler_wrap_trio(&workDirVec, &ownerOrientVec, &angleVecB);
        altPos.x = F5_PTR(SithThing, pLocal->pOwner)->pos.x + (workDirVec.x * len2);
        altPos.y = F5_PTR(SithThing, pLocal->pOwner)->pos.y + (workDirVec.y * len2);
        altPos.z = F5_PTR(SithThing, pLocal->pOwner)->pos.z + (workDirVec.z * len2);
        movePosVec.z = F5_PTR(SithThing, pLocal->pOwner)->pos.z;
        altPos.z = F5_PTR(SithThing, pLocal->pOwner)->pos.z;
        sithAIInstinct_SnakeFindMovePos(pLocal, &movePosVec, &altPos);
        sithAIMove_AISetMovePos(pLocal, &movePosVec, g_sithAIInstinct_snakeMoveSpeedScale);
        movePosVec.x = pLocal->movePos.x;
        movePosVec.y = pLocal->movePos.y;
        movePosVec.z = pLocal->movePos.z;
        movePosVec.z += F5_PTR(SithThing, pLocal->pOwner)->eyeOffset.z;
        sithAIMove_AISetLookPos(pLocal, &movePosVec);

        workDirVec.x = pLocal->movePos.x - pPhysState->pos.x;
        workDirVec.y = pLocal->movePos.y - pPhysState->pos.y;
        workDirVec.z = pLocal->movePos.z - pPhysState->pos.z;
        ownerRightVec.x = F5_PTR(SithThing, pLocal->pOwner)->orient.rvec.x;
        ownerRightVec.y = F5_PTR(SithThing, pLocal->pOwner)->orient.lvec.x;
        ownerRightVec.z = F5_PTR(SithThing, pLocal->pOwner)->orient.uvec.x;
        len2 = (ownerRightVec.x * workDirVec.x) + (ownerRightVec.y * workDirVec.y) + (ownerRightVec.z * workDirVec.z);
        dot_side = len2;
        if (((len2 < 0.0f) ? -len2 : len2) < 0.1f) {
            len2 = 0.0f;
        } else {
            len2 = -1.0f;
            if (dot_side > 0.0f) {
                len2 = 1.0f;
            }
        }
        if (sithAIInstinct_snakePrevTurnSide != len2) {
            u16 snd = (len2 < 0.0f) ? 0x2F4 : 0x2F5;
            sithSoundMixer_PlaySoundThing(snd, pPhysState, 1.0f, 0.01f, 7.0f, 0x80U);
            sithAIInstinct_snakePrevTurnSide = len2;
        }
        if (F5_PTR(SithThing, pLocal->pOwner)->pUserBlock != NULL) {
            ((u8 *)F5_PTR(SithThing, pLocal->pOwner)->pUserBlock)[0x61C] = 1;
        }
    }

    pLocal->modeU.mode &= ~SITHAI_MODE_LOOKING;
    pLocal->submodeU.submode |= (SITHAI_SUBMODE_LOOK_AT_MOVEPOS | SITHAI_SUBMODE_CONTINUOUSMOTION | SITHAI_SUBMODE_HEADTRACK_TARGET);
    switch (eventType) {
    case SITHAI_EVENT_TOUCHED:
    case SITHAI_EVENT_HIT_WALL:
    case SITHAI_EVENT_HIT_CLIFF:
    case SITHAI_EVENT_HIT_THING:
        break;
    default:
        goto ret_zero;
    }
    return 1;
}


/* --- member 23: sithAIInstinct_OpenDoors --- */
s32 sithAIInstinct_OpenDoors(void *aiControlBlockPtr, s32 unusedInstinctPtrArg, void *instinctStatePtr) {
    if ((((SithAIControlBlock *)aiControlBlockPtr)->modeU.mode_s) & SITHAI_MODE_MOVING) {
        sithPlayerActions_Activate(((SithAIControlBlock *)aiControlBlockPtr)->pOwner, 1);
        ((SithAIInstinctState *)instinctStatePtr)->msecNextUpdate = (u32)(gate_thresh_f + 1000.0f);
        return 0;
    }
    return 0;
}

/* --- member 24: sithAIInstinct_ReturnHome --- */


s32 sithAIInstinct_ReturnHome(SithAIControlBlock *pLocal, s32 pInstinct, s32 pInstinctState, s32 eventType, s32 pObject) {
    f32 lookPos[16];
    s32 homePosPtr;
    SithThing *ownerThingPtr;
    switch (eventType) {
    case SITHAI_EVENT_MODECHANGED:
        if (pLocal->modeU.mode_s & SITHAI_MODE_SEARCHING) {
            if (!(pObject & 4)) {
                homePosPtr = (s32)&pLocal->homePos;
                sithAIMove_AISetMovePos(pLocal, (void *)((u32)homePosPtr), 1.2f);
                sithAIMove_AISetLookPosEyeLevel(pLocal, (void *)((u32)homePosPtr));
            }
        }
        break;
    case SITHAI_EVENT_GOAL_REACHED:
        if (pLocal->modeU.mode_s & SITHAI_MODE_SEARCHING) {
            ownerThingPtr = F5_PTR(SithThing, pLocal->pOwner);
            lookPos[0] = ownerThingPtr->pos.x + pLocal->homeOrient.x;
            lookPos[1] = ownerThingPtr->pos.y + pLocal->homeOrient.y;
            lookPos[2] = ownerThingPtr->pos.z + pLocal->homeOrient.z;
            sithAIMove_AISetLookPosEyeLevel(pLocal, lookPos);
        }
        break;
    }
    return 0;
}

/* --- member 25: sithAIInstinct_Hop --- */

s32 sithAIInstinct_Hop(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, SithAIInstinctState *pState) {
    f32 force[16];
    f32 hopDelay = (f32)pInstinct->intArg[0];

    pState->msecNextUpdate = (u32)(gate_thresh_f + (f32)(u32)(hopDelay * ((f32)rand_next() * 0.00003051f)));
    if ((F5_PTR_LOAD(&pLocal->pOwner, SithThing))->attachFlags != 0) {
        f32 z;
        if (!(pLocal->modeU.mode_s & SITHAI_MODE_MOVING)) {
            return 0;
        }
        sithThing_DetachThing((F5_PTR_LOAD(&pLocal->pOwner, SithThing)));
        force[0] = 0.0f;
        force[1] = 0.0f;
        z = pInstinct->fltArg[1];
        force[2] = z * ((f32)rand_next() * 0.00003051f);
        sithPhysics_ApplyForce((F5_PTR_LOAD(&pLocal->pOwner, SithThing)), force);
        sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_JUMP);
    }
    return 0;
}

/* --- member 26: sithAIInstinct_FearGunshot --- */

s32 sithAIInstinct_FearGunshot(SithAIControlBlock *pLocal, SithAIInstinct *pInstinct, s32 unusedInstinctStatePtrArg, s32 eventType) {
    f32 selfToTargetDirVec[16];
    f32 targetAimDirVec[16];
    SithAiPerceptionState *sub = &pLocal->awareness;
    SithThing *tgt;
    SithThing *self;
    f32 dist;
    f32 dot;

    if (pLocal->modeU.mode_s & SITHAI_MODE_FLEEING) {
        return 0;
    }
    if (eventType != 2 || !(pLocal->awareness.eventMask & 8)) {
        return 0;
    }
    tgt = F5_PTR(SithThing, sub->transmittingThings[3]);
    if (tgt == 0) {
        return 0;
    }
    self = F5_PTR(SithThing, pLocal->pOwner);
    if (tgt == self) {
        return 0;
    }
    selfToTargetDirVec[0] = self->pos.x - tgt->pos.x;
    selfToTargetDirVec[1] = self->pos.y - tgt->pos.y;
    selfToTargetDirVec[2] = self->pos.z - tgt->pos.z;
    dist = vec3_normalize(selfToTargetDirVec);
    targetAimDirVec[0] = tgt->orient.rvec.y;
    targetAimDirVec[1] = tgt->orient.lvec.y;
    targetAimDirVec[2] = tgt->orient.uvec.y;
    dot = selfToTargetDirVec[0] * targetAimDirVec[0] + selfToTargetDirVec[1] * targetAimDirVec[1] + selfToTargetDirVec[2] * targetAimDirVec[2];
    if (dist < pInstinct->fltArg[0]) {
        sithAIUtil_AISetMode(pLocal, 0x800U);
        pLocal->pFleeFromThing = (u32)tgt;
        sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_FEAR);
        return 1;
    }
    if (dist < pInstinct->fltArg[1]) {
        if (dot > pInstinct->fltArg[3]) {
            if ((f32)rand_next() * 0.00003051f < pInstinct->fltArg[2]) {
                sithAIUtil_AISetMode(pLocal, 0x800U);
                pLocal->pFleeFromThing = (u32)tgt;
                sithAIUtil_AIPlaySoundMode(pLocal, SITHSOUNDCLASS_FEAR);
                return 1;
            }
        }
    }
    return 0;
}