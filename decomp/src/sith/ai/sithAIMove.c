/* MATCHING TIER-1 GROUP TU (29 fns): sithAIMove_Update + sithAIMove_UpdateMineCar + sithAIMove_UpdateTurn + sithAIMove_UpdateMove + sithAIMove_GetGoalTolerance + sithAIMove_CheckWalkMove + sithAIMove_CheckFlyMove + sithAIMove_CheckSwimMove + sithAIMove_TrySpecialTurn + sithAIMove_UpdateAIMove + sithAIMove_GetAIMoveModes + sithAIMove_SetSubMode + sithAIMove_PuppetCallback + sithAIMove_AISetLookPosEyeLevel + sithAIMove_AISetMovePos + sithAIMove_StartSpecialMove + sithAIMove_FinishSpecialMove + sithAIMove_UpdateBoss + sithAIMove_UpdateHeadTrackTarget + sithAIMove_UpdateHeadTrackLookPos + sithAIMove_AISetLookPos + sithAIMove_AISetLookThing + sithAIMove_AIJump + sithAIMove_AIStop + sithAIMove_SetGoalReached + sithAIMove_Unreachable + sithAIMove_StopAIMovement + sithAIMove_ResetAILook + sithAIMove_AISetMoveTargetPos
   union 0x41033dd0..0x410390e8 (21272 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "sith_ai_types.h"
#include "f5_ovl_types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): sithAIMove_Update --- */


extern u8 g_sith_ai_move_enabled;
extern f32 frame_dt;

extern void sithAIMove_AISetLookPos();
extern void sithAIMove_UpdateBoss();
extern void sithAIMove_UpdateMineCar();
extern void sithAIMove_AISetLookThing();
extern void sithAIMove_UpdateTurn();
extern void sithAIUtil_CheckWpntMoveAlign(SithAIControlBlock *);
extern void sithAIMove_CheckMoveAlign(SithAIControlBlock *);
extern void sithAIMove_UpdateMove();
extern s32 sithWeapon_HasWeaponSelected(SithThing *);
extern void sithPlayerControls_ProcessWeaponAim(SithThing *);
extern s32 sithWeapon_IsAiming(SithThing *);
extern void sithAIMove_UpdateHeadTrackLookPos();
extern void sithAIMove_UpdateHeadTrackTarget();
extern void sithAIMove_UpdateQuetzTail(SithAIControlBlock *, f32);
extern void sithAIMove_UpdateMardukTail(SithThing *);

extern u32 sithModel_GetMeshIndex(void *arg0, s32 arg1);
extern u32 sithModel_FindMeshEntryByKey(u16 *table_hdr, u32 key_val);
extern void get_node_world_matrix_via_link_chain_to_dst(void *ctx, s32 vtx_idx, void *dst);
extern void aux88_attach_table_lazy_alloc(void *arg_base_1);
extern void xform_euler_wrap_trio(void *arg0, void *arg1, void *arg2);
extern f32 vec3_normalize();
extern f32 dot_class_signed_result();
extern f32 math_scalar_util(f32 x);
extern void xform_euler_wrap_pair(void *arg0, void *arg1);
extern rdVector3 def_plane_org_x;
extern s32 sithAIMove_AIGetMoveState();
extern s32 sithAIMove_TrySpecialTurn(void *pLocal, f32 angle);
extern void rs3d_forward_then_zero_trio();
extern void math_scalar_util_3();
extern void matrix34_orthonormalize();
extern f32 gate_thresh_f;
extern f32 vec3_length();
extern f32 sithAIMove_GetGoalTolerance();
extern s32 sithAIMove_CheckWalkMove();
extern s32 sithAIMove_CheckFlyMove();
extern s32 sithAIMove_CheckSwimMove();
extern void sithAI_EmitEvent();
extern void sithAIMove_StopAIMovement();
extern s32 sithAIMove_AISetMovePos(SithAIControlBlock *pLocal, rdVector3 *moveToPos, f32 moveSpeed);
extern s32 sithAIUtil_SweepMoveToPathPos(SithAIControlBlock *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5);
extern s32 sithAIUtil_AIAdvanceToNextWpnt(SithAIControlBlock *arg0, u8 arg1);
extern void sithAIMove_SetGoalReached();
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern void sithAIMove_Unreachable();
extern f32 vec2_octagonal_dist_approx(f32 arg0, f32 arg1);
extern s32 sithTime_curFrame;
extern void sithAIUtil_GetXYZHeadingVector(void *, void *);
extern void sithAIUtil_GetXYHeadingVector();
extern s32 sithAIUtil_CanWalk();
extern s32 sithAI_HasInstinct(void *, s32);
extern s32 mode_cell_ptr;
extern u8 sithCamera_bCutsceneDisabled;
extern u8 sithCollision_bFoundHit;
extern f32 g_sithCollision_lastProbeDist;
extern f32 sithPhysics_GetThingHeight(SithThing *);
extern u32 sithCollision_FindSectorAtThing(void *, void *, void *, f32);
extern f32 sithCollision_MoveThing(void *, void *, f32, s32);
extern s32 sithAIMove_StartSpecialMove();
extern void mat3_transform_vec(rdVector3 *arg0, rdVector3 *arg1, rdVector3 *arg2);
extern void sithAIMove_GetAIMoveModes(SithThing *pThing, f32 moveSpeedFloat, s32 moveDirectionWord, s32 *pOutMoveStatus, s32 *pOutSubmode);
extern void sithAIMove_SetSubMode();
extern s32 sithPuppet_PlayForceMoveMode(s32, s32, s32, f32);
extern u32 world_row_u16_scaled_address();
extern void sithPuppet_ClearMode(s32 arg0, s32 arg1, f32 arg2);
extern s32 sithSoundClass_PlayModeFirst();
extern s8 sithPuppet_PlayMode(void *, s32, s32, f32);
extern void sithAIMove_PuppetCallback();
extern void sithPuppet_DefaultCallback(SithThing *arg0, s32 arg1, s32 arg2);
extern void sithAIMove_FinishSpecialMove();
extern s32 sithSoundClass_PlayModeRandom(SithThing *arg0, u32 arg1);
extern void math_scalar_util_5();
extern void sithAIUtil_AISetMode(SithAIControlBlock *, u32);
extern s32 rand_next(void);
extern void sithAIMove_ResetAILook();
extern s32 sithAIUtil_CheckPathToPoint(SithThing *a0, SithVec3Padded *a1, f32 a2, f32 *a3, SithVec3Padded *a4, s32 a5, s32 a6);
extern void sithAIUtil_ApplyForce(SithAIControlBlock *arg0, void *arg1, f32 arg2);
extern void sithThing_DetachThing(void *p);
extern void sithPhysics_FindFloor(void *p, s32 flag);
extern void sithActor_SetHeadPYR();
extern void sithPlayerActions_ClimbMove(s32, f32, s32);
extern s32 sithCog_ThingSendMessageEx();
extern void sithAIUtil_AIClearMode(SithAIControlBlock *, s32);
extern void sithSoundClass_StopMode(u32, s32);
extern u8 rdroid_zeroVector3;

void sithAIMove_Update(SithThing *pThing) {
    f32 vec[16];
    SithAIControlBlock *sub;
    u32 flags4;

    if (g_sith_ai_move_enabled == 0) {
        return;
    }
    if (pThing->health <= 0.0f) {
        return;
    }

    sub = F5_PTR(SithAIControlBlock, pThing->pAIControl);
    flags4 = sub->modeU.mode;
    if ((flags4 & 0x1100) == 0x1000 && !(pThing->flags2U.flags2 & SITH_AF_NOSLOPEMOVE)) {
        return;
    }
    if (pThing->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) {
        return;
    }

    if ((sub->submodeU.submode & SITHAI_SUBMODE_LOOK_AT_MOVEPOS) && (flags4 & 0x1) && !(flags4 & 0x2000)) {
        vec[0] = sub->movePos.x;
        vec[1] = sub->movePos.y;
        vec[2] = sub->movePos.z;
        vec[2] += F5_PTR(SithThing, sub->pOwner)->eyeOffset.z;
        sithAIMove_AISetLookPos(sub, vec);
    }

    if ((sub->modeU.mode & SITHAI_MODE_TURNING) || (sub->submodeU.submode & SITHAI_SUBMODE_BODYTRACKINGMOTION)) {
        if (pThing->flags2U.flags2 & SITH_AF_BOSS) {
            sithAIMove_UpdateBoss(sub);
        } else if (F5_PTR(SithThing, sub->pOwner)->state_5 == SITH_MT_PHYSICS && (pThing->flags3U.flags3 & SITH_PF_MINECAR)) {
            sithAIMove_UpdateMineCar(sub);
        } else {
            if ((sub->submodeU.submode & SITHAI_SUBMODE_BODYTRACKINGMOTION) && F5_PTR(void, sub->pTargetThing) != 0) {
                if ((sub->modeU.mode & SITHAI_MODE_TURNING) || !(sub->submodeU.submode & SITHAI_SUBMODE_HEADTRACK_TARGET)) {
                    sithAIMove_AISetLookThing(sub, F5_PTR(void, sub->pTargetThing));
                } else {
                    f32 v = pThing->head_pyr_vec_x.y;
                    if (v < 0.0f ? (-v > 20.0f) : (v > 20.0f)) {
                        sithAIMove_AISetLookThing(sub, F5_PTR(void, sub->pTargetThing));
                    }
                }
            }
            sithAIMove_UpdateTurn(sub);
        }
    }

    if (sub->submodeU.submode & SITHAI_SUBMODE_WAIT_ALIGN) {
        if (sub->modeU.mode & SITHAI_MODE_TRAVERSEWPNTS) {
            sithAIUtil_CheckWpntMoveAlign(sub);
        } else {
            sithAIMove_CheckMoveAlign(sub);
        }
    }

    if ((sub->modeU.mode & SITHAI_MODE_MOVING) && !(sub->submodeU.submode & SITHAI_SUBMODE_WAIT_ALIGN)) {
        sithAIMove_UpdateMove(sub);
    }

    if (sithWeapon_HasWeaponSelected(F5_PTR(SithThing, sub->pOwner)) != 0) {
        sithPlayerControls_ProcessWeaponAim(F5_PTR(SithThing, sub->pOwner));
    }

    if (sithWeapon_IsAiming(F5_PTR(SithThing, sub->pOwner)) == 0) {
        if ((sub->modeU.mode & (SITHAI_MODE_TURNING | SITHAI_MODE_LOOKING)) || (sub->submodeU.submode & SITHAI_SUBMODE_HEADTRACK_TARGET)) {
            if (((sub->modeU.mode & SITHAI_MODE_BLOCK) || (pThing->flags2U.flags2 & SITH_AF_NOSLOPEMOVE)) && !(sub->submodeU.submode & SITHAI_SUBMODE_HEADTRACK_TARGET)) {
                sithAIMove_UpdateHeadTrackLookPos(sub);
            } else {
                sithAIMove_UpdateHeadTrackTarget(sub);
            }
        }
    }

    if (F5_PTR(SithThing, F5_PTR(SithThing, sub->pOwner)->pAttachedThing) != 0 && (F5_PTR(SithThing, F5_PTR(SithThing, sub->pOwner)->pAttachedThing)->attachFlags & SITH_ATTACH_TAIL)) {
        sithAIMove_UpdateQuetzTail(sub, frame_dt);
        return;
    }

    if (pThing->mode_code_u8_field_9 == 0xC) {
        sithAIMove_UpdateMardukTail(pThing);
    }
}
/* --- member 1: sithAIMove_UpdateMineCar --- */

#define FABS(x) ((x) < 0.0f ? -(x) : (x))

void sithAIMove_UpdateMineCar(SithAIControlBlock *pLocal) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    SithVec3Padded vD0;
    SithVec3Padded vecBuf3;
    SithVec3Padded vecBuf4;
    SithVec3Padded vecBuf5;
    SithVec3Padded v1D0;
    SithVec3Padded vecBuf6;
    SithVec3Padded vecBuf7;
    SithAiTransformPad mtx290;
    SithThing *obj;
    SithAIMoveVelocityCfg *sub;
    s32 joint_idx;
    f32 dot;
    f32 abs_dot;
    f32 neg_dot;
    f32 angle;
    f32 unusedTurnSpeed;
    f32 step;
    f32 slow_thresh;
    f32 dot_fwd;
    f32 dot_right;
    f32 out_ang;

    obj = F5_PTR(SithThing, pLocal->pOwner);
    sub = ((SithAIMoveVelocityCfg *)&obj->flags2U.flags2);
    if (sub->flags & 0x40000) {
        return;
    }

    v1D0.x = obj->orient.rvec.z;
    v1D0.y = obj->orient.lvec.z;
    v1D0.z = obj->orient.uvec.z;
    vecBuf6.x = obj->orient.rvec.y;
    vecBuf6.y = obj->orient.lvec.y;
    vecBuf6.z = obj->orient.uvec.y;
    vecBuf7.x = obj->orient.rvec.x;
    vecBuf7.y = obj->orient.lvec.x;
    vecBuf7.z = obj->orient.uvec.x;

    joint_idx = sithModel_FindMeshEntryByKey(F5_PTR(u16, obj->aux88U.aux88p), sithModel_GetMeshIndex(obj, 0xE));
    get_node_world_matrix_via_link_chain_to_dst(obj, joint_idx, &mtx290);

    vD0.x = mtx290.tx;
    vD0.y = mtx290.ty;
    vD0.z = mtx290.tz;
    vecBuf0.x = pLocal->lookPos.x - vD0.x;
    vecBuf0.y = pLocal->lookPos.y - vD0.y;
    vecBuf0.z = pLocal->lookPos.z - vD0.z;

    aux88_attach_table_lazy_alloc(((u16 **)&obj->aux88U.aux88p));
    xform_euler_wrap_trio(&vecBuf3, &vecBuf6, &F5_PTR(SithJointEntry, obj->quetz_v1_or_vec3_array_ptr)[joint_idx]);

    neg_dot = -(vecBuf3.x * v1D0.x + vecBuf3.y * v1D0.y + vecBuf3.z * v1D0.z);
    vecBuf5.x = vecBuf3.x + v1D0.x * neg_dot;
    vecBuf5.y = vecBuf3.y + v1D0.y * neg_dot;
    vecBuf5.z = vecBuf3.z + v1D0.z * neg_dot;
    vec3_normalize(&vecBuf5.x);

    vecBuf4.x = vecBuf5.y * v1D0.z - vecBuf5.z * v1D0.y;
    vecBuf4.y = vecBuf5.z * v1D0.x - vecBuf5.x * v1D0.z;
    vecBuf4.z = vecBuf5.x * v1D0.y - vecBuf5.y * v1D0.x;
    vec3_normalize(&vecBuf4.x);

    dot = vecBuf0.x * v1D0.x + vecBuf0.y * v1D0.y + vecBuf0.z * v1D0.z;
    abs_dot = dot;
    if (dot < 0.0f) {
        abs_dot = -dot;
    }
    if (!(abs_dot > 0.999f)) {
        neg_dot = -dot;
        vecBuf1.x = vecBuf0.x + v1D0.x * neg_dot;
        vecBuf1.y = vecBuf0.y + v1D0.y * neg_dot;
        vecBuf1.z = vecBuf0.z + v1D0.z * neg_dot;
        vec3_normalize(&vecBuf1.x);

        angle = dot_class_signed_result(&vecBuf1.x, &vecBuf5.x, &v1D0.x);
        step = frame_dt * sub->max_rot_vel;
        slow_thresh = sub->max_rot_vel * 0.07f;

        if (FABS(angle) <= slow_thresh && FABS(angle) >= 1.0f) {
            step *= FABS(angle) / slow_thresh;
        }

        if (FABS(angle) <= step * 1.05f) {
            dot_fwd = vecBuf1.x * vecBuf6.x + vecBuf1.y * vecBuf6.y + vecBuf1.z * vecBuf6.z;
            dot_right = vecBuf1.x * vecBuf7.x + vecBuf1.y * vecBuf7.y + vecBuf1.z * vecBuf7.z;
            out_ang = 90.0f - math_scalar_util(dot_fwd) * F5_RAD2DEG_F;
            F5_PTR(SithJointEntry, obj->quetz_v1_or_vec3_array_ptr)[joint_idx].yaw = out_ang;
            if (dot_right > 0.0f) {
                F5_PTR(SithJointEntry, obj->quetz_v1_or_vec3_array_ptr)[joint_idx].yaw = -out_ang;
            }
        } else {
            vecBuf2.x = 0.0f;
            vecBuf2.z = 0.0f;
            if (vecBuf2.x <= angle) {
                vecBuf2.y = -step;
            } else {
                vecBuf2.y = step;
            }
            xform_euler_wrap_pair(&vecBuf5, &vecBuf2);

            dot_fwd = vecBuf5.x * vecBuf6.x + vecBuf5.y * vecBuf6.y + vecBuf5.z * vecBuf6.z;
            dot_right = vecBuf5.x * vecBuf7.x + vecBuf5.y * vecBuf7.y + vecBuf5.z * vecBuf7.z;
            out_ang = 90.0f - math_scalar_util(dot_fwd) * F5_RAD2DEG_F;
            F5_PTR(SithJointEntry, obj->quetz_v1_or_vec3_array_ptr)[joint_idx].yaw = out_ang;
            if (dot_right >= 0.0f) {
                F5_PTR(SithJointEntry, obj->quetz_v1_or_vec3_array_ptr)[joint_idx].yaw = -out_ang;
            }

            if (angle < 0.0f) {
                obj->moveStatusU.moveStatus_s = SITHPLAYERMOVE_TURNING_LEFT;
                if (angle < -45.0f) {
                    obj->moveStatusU.moveStatus_s = 0x69;
                }
            } else {
                obj->moveStatusU.moveStatus_s = SITHPLAYERMOVE_TURNING_RIGHT;
                if (angle > 45.0f) {
                    obj->moveStatusU.moveStatus_s = 0x6A;
                }
            }
            return;
        }
    }
    pLocal->modeU.mode &= ~SITHAI_MODE_TURNING;
    obj->moveStatusU.moveStatus_s = SITHPLAYERMOVE_STILL;
}
/* --- member 2: sithAIMove_UpdateTurn --- */


#define ABSF(v) ((v) < 0.0f ? -(v) : (v))

void sithAIMove_UpdateTurn(SithAIControlBlock *pLocal) {
    SithVec3Padded goalPosVec;
    SithVec3Padded desiredDirVec;
    SithVec3Padded stepVec;
    SithVec3Padded actorLVec;
    SithVec3Padded actorSideVec;
    SithVec3Padded actorFwdVec;
    SithVec3Padded rotOutVec;
    SithThing *actor;
    SithAIMoveVelocityCfg *sub;
    s32 state;
    f32 dot;
    f32 t;
    f32 ang;
    f32 step;
    f32 max_step;

    goalPosVec.x = pLocal->goalLVec.x;
    actor = F5_PTR(SithThing, pLocal->pOwner);
    goalPosVec.y = pLocal->goalLVec.y;
    goalPosVec.z = pLocal->goalLVec.z;

    sub = ((SithAIMoveVelocityCfg *)&actor->flags2U.flags2);
    if (sub->flags & 0x40000) {
        return;
    }

    actorSideVec.x = actor->orient.rvec.z;
    actorSideVec.y = actor->orient.lvec.z;
    actorSideVec.z = actor->orient.uvec.z;
    actorLVec.x = actor->orient.rvec.y;
    actorLVec.y = actor->orient.lvec.y;
    actorLVec.z = actor->orient.uvec.y;
    actorFwdVec.x = actor->orient.rvec.x;
    actorFwdVec.y = actor->orient.lvec.x;
    actorFwdVec.z = actor->orient.uvec.x;

    state = sithAIMove_AIGetMoveState(pLocal);
    if (state == 2) {
        return;
    }

    dot = goalPosVec.x * actorSideVec.x + goalPosVec.y * actorSideVec.y + goalPosVec.z * actorSideVec.z;
    if (dot < 0.0f) {
        dot = -dot;
    }
    if (dot > 0.999f) {
        goto clear_flag;
    }

    t = -(actorSideVec.x * (goalPosVec.x - ((f32 *)(&def_plane_org_x))[0]) + actorSideVec.y * (goalPosVec.y - ((f32 *)(&def_plane_org_x))[1]) + actorSideVec.z * (goalPosVec.z - ((f32 *)(&def_plane_org_x))[2]));
    desiredDirVec.x = goalPosVec.x + actorSideVec.x * t;
    desiredDirVec.y = goalPosVec.y + actorSideVec.y * t;
    desiredDirVec.z = goalPosVec.z + actorSideVec.z * t;
    vec3_normalize(&desiredDirVec);

    ang = dot_class_signed_result(&desiredDirVec, &actorLVec, &actorSideVec);
    if (sithAIMove_TrySpecialTurn(pLocal, ang) != 0) {
        return;
    }

    step = frame_dt * sub->max_rot_vel;
    max_step = sub->max_rot_vel * 0.07f;
    if (ABSF(ang) <= max_step && ABSF(ang) >= 1.0f) {
        step *= (ang < 0.0f ? -ang : ang) / max_step;
    }

    if (ABSF(ang) <= step * 1.05f) {
        actor->orient.rvec.y = desiredDirVec.x;
        actor->orient.lvec.y = desiredDirVec.y;
        actor->orient.uvec.y = desiredDirVec.z;
        actorFwdVec.x = desiredDirVec.y * actorSideVec.z - desiredDirVec.z * actorSideVec.y;
        actorFwdVec.y = desiredDirVec.z * actorSideVec.x - desiredDirVec.x * actorSideVec.z;
        actorFwdVec.z = desiredDirVec.x * actorSideVec.y - desiredDirVec.y * actorSideVec.x;
        vec3_normalize(&actorFwdVec);
        actor->orient.rvec.x = actorFwdVec.x;
        actor->orient.lvec.x = actorFwdVec.y;
        actor->orient.uvec.x = actorFwdVec.z;
        actorSideVec.x = actorFwdVec.y * desiredDirVec.z - actorFwdVec.z * desiredDirVec.y;
        actorSideVec.y = actorFwdVec.z * desiredDirVec.x - actorFwdVec.x * desiredDirVec.z;
        actorSideVec.z = actorFwdVec.x * desiredDirVec.y - actorFwdVec.y * desiredDirVec.x;
        actor->orient.rvec.z = actorSideVec.x;
        actor->orient.lvec.z = actorSideVec.y;
        actor->orient.uvec.z = actorSideVec.z;
        goto clear_flag;
    }

    stepVec.x = 0.0f;
    if (ang < stepVec.x) {
        stepVec.y = step;
    } else {
        stepVec.y = -step;
    }
    stepVec.z = 0.0f;
    rs3d_forward_then_zero_trio(&rotOutVec, &stepVec);
    math_scalar_util_3(((f32 *)&actor->orient), &rotOutVec, ((f32 *)&actor->orient));
    matrix34_orthonormalize(((f32 *)&actor->orient));
    if (state == 0) {
        if (ang < 0.0f) {
            actor->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_LEFT;
            if (ang < -45.0f) {
                actor->moveStatusU.moveStatus = 0x69;
            }
        } else {
            actor->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_RIGHT;
            if (ang > 45.0f) {
                actor->moveStatusU.moveStatus = 0x6A;
            }
        }
    }
    return;

clear_flag:
    pLocal->modeU.mode &= ~SITHAI_MODE_TURNING;
    if (state == 0) {
        actor->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
    }
}
/* --- member 3: sithAIMove_UpdateMove --- */


void sithAIMove_UpdateMove(SithAIControlBlock *pLocal) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    SithVec3Padded vD8;
    SithVec3Padded vecBuf3;
    SithVec3Padded vecBuf4;
    SithThing *p16;
    s32 tmpVal;
    f32 timeVal;
    f32 valF;
    f32 dot;
    s32 r;

    p16 = F5_PTR(SithThing, pLocal->pOwner);
    tmpVal = 0;
    if (p16->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) {
        return;
    }
    if (p16->flags2U.flags2 & SITH_AF_IMMOBILE) {
        return;
    }
    if (gate_thresh_f < (f32)pLocal->msecPauseMoveUntil) {
        return;
    }

    vD8.x = p16->orient.rvec.y;
    vD8.y = p16->orient.lvec.y;
    vD8.z = p16->orient.uvec.y;
    pLocal->submodeU.submode &= ~0x4004;

    timeVal = p16->maxThrust * frame_dt * pLocal->moveSpeed;
    vecBuf0.x = p16->pos.x;
    vecBuf0.y = p16->pos.y;
    vecBuf0.z = p16->pos.z;
    vecBuf1.x = pLocal->movePos.x;
    vecBuf1.y = pLocal->movePos.y;
    vecBuf1.z = pLocal->movePos.z;
    valF = sithAIMove_GetGoalTolerance(pLocal, &vecBuf0, &vecBuf1);

    pLocal->moveDirection.x = vecBuf1.x - vecBuf0.x;
    pLocal->moveDirection.y = vecBuf1.y - vecBuf0.y;
    pLocal->moveDirection.z = vecBuf1.z - vecBuf0.z;
    pLocal->moveDistance = vec3_normalize(&pLocal->moveDirection.x);

    if (!(pLocal->submodeU.submode & SITHAI_SUBMODE_LOOK_AT_MOVEPOS)) {
        vecBuf2.x = pLocal->moveDirection.x * timeVal;
        vecBuf2.y = pLocal->moveDirection.y * timeVal;
        vecBuf2.z = pLocal->moveDirection.z * timeVal;
    } else {
        dot = vD8.x * pLocal->moveDirection.x + vD8.y * pLocal->moveDirection.y + vD8.z * pLocal->moveDirection.z;
        if (dot < 0.3f) {
            dot = 0.3f;
        } else if (1.0f < dot) {
            dot = 1.0f;
        }
        timeVal *= dot;
        vecBuf2.x = vD8.x * timeVal;
        vecBuf2.y = vD8.y * timeVal;
        vecBuf2.z = vD8.z * timeVal;
    }

    vecBuf2.x = ((vecBuf2.x < 0.0f ? -vecBuf2.x : vecBuf2.x) > 1e-05f) ? vecBuf2.x : 0.0f;
    vecBuf2.y = ((vecBuf2.y < 0.0f ? -vecBuf2.y : vecBuf2.y) > 1e-05f) ? vecBuf2.y : 0.0f;
    vecBuf2.z = ((vecBuf2.z < 0.0f ? -vecBuf2.z : vecBuf2.z) > 1e-05f) ? vecBuf2.z : 0.0f;

    if ((pLocal->modeU.mode & SITHAI_MODE_MATCH_GOAL_VEL) && F5_PTR(SithThing, pLocal->pGoalThing) != 0) {
        f32 spd;
        vecBuf4.x = F5_PTR(SithThing, pLocal->pGoalThing)->physVelX;
        vecBuf4.y = F5_PTR(SithThing, pLocal->pGoalThing)->physVelY;
        vecBuf4.z = F5_PTR(SithThing, pLocal->pGoalThing)->physVelZ;
        spd = vec3_normalize(&vecBuf4);
        vecBuf3.x = p16->physVelX;
        vecBuf3.y = p16->physVelY;
        vecBuf3.z = p16->physVelZ;
        vec3_normalize(&vecBuf3);
        p16->physVelX = vecBuf3.x * spd;
        p16->physVelY = vecBuf3.y * spd;
        p16->physVelZ = vecBuf3.z * spd;
    } else {
        p16->physVelX += vecBuf2.x;
        p16->physVelY += vecBuf2.y;
        p16->physVelZ += vecBuf2.z;
    }

    r = sithAIMove_AIGetMoveState(pLocal);
    switch ((u32)r) {
        case SITHAI_MOVESTATE_NORMAL:
        case SITHAI_MOVESTATE_BUSY:
            break;
        case SITHAI_MOVESTATE_LOCKED:
            {
            f32 z = 0.0f;
            SithThing *zobj = F5_PTR(SithThing, pLocal->pOwner);
            zobj->physVelZ = z;
            zobj->physVelY = z;
            zobj->physVelX = z;
            break;
        }
    }

    if (pLocal->submodeU.submode & SITHAI_SUBMODE_LOOK_AT_MOVEPOS) {
        f32 len = vec3_length(&p16->physVelX);
        p16->physVelX = vD8.x * len;
        p16->physVelY = vD8.y * len;
        p16->physVelZ = vD8.z * len;
    }

    if (!(pLocal->modeU.mode & SITHAI_MODE_NOCHECKFORCLIFF)) {
        if (p16->physVelX != 0.0f || p16->physVelY != 0.0f || p16->physVelZ != 0.0f) {
            if (!(p16->flags3U.flags3 & SITH_PF_FLY)) {
                if (p16->attachFlags != 0) {
                    tmpVal = sithAIMove_CheckWalkMove(pLocal);
                    goto check_end;
                }
            } else {
                if (!(p16->flags2U.flags2 & SITH_AF_BREATHEUNDERWATER)) {
                    tmpVal = sithAIMove_CheckFlyMove(pLocal);
                    goto check_end;
                }
            }
            if (p16->flagsU.flags & (SITH_TF_SUBMERGED | SITH_TF_AIRDESTROYED)) {
                tmpVal = sithAIMove_CheckSwimMove(pLocal);
            }
        check_end:
            if (!(pLocal->modeU.mode & SITHAI_MODE_MOVING)) {
                return;
            }
        }
    }

    if (pLocal->moveDistance <= (f32)p16->movesizeU.movesize * F5_INV_FX12_F * 3.0f) {
        sithAI_EmitEvent(pLocal, 0x2000, 0);
    }
    if (tmpVal == 0) {
        if (pLocal->moveDistance <= valF) {
            tmpVal = 1;
        }
    }
    if (tmpVal == 0) {
        return;
    }
    if (pLocal->submodeU.submode & 0x2) {
        sithAIMove_StopAIMovement(pLocal);
        sithAIMove_AISetMovePos(pLocal, ((u8 *)&pLocal->savedMovePos), pLocal->moveSpeed);
        return;
    }
    if (pLocal->submodeU.submode & 0x8) {
        s32 flg = ((s32)(pLocal->modeU.mode & SITHAI_MODE_ACTIVE)) > 0;
        if (sithAIUtil_SweepMoveToPathPos(pLocal, ((u8 *)&pLocal->savedMovePos), 45.0f, 90.0f, 45.0f, flg << 8) != 0) {
            return;
        }
    }
    if (pLocal->modeU.mode & SITHAI_MODE_TRAVERSEWPNTS) {
        if (sithAIUtil_AIAdvanceToNextWpnt(pLocal, 1) != 0) {
            return;
        }
    }
    sithAIMove_SetGoalReached(pLocal);
}

/* --- member 4: sithAIMove_GetGoalTolerance --- */


f32 sithAIMove_GetGoalTolerance(SithAIControlBlock *pLocal, rdVector3 *pFromPosVec, rdVector3 *pGoalPosVec) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    SithVec3Padded vD0;
    SithThing *goalMotionState;
    s32 val2;
    s32 val3;
    f32 valF;
    f32 norm;
    f32 val;

    goalMotionState = F5_PTR(SithThing, pLocal->pOwner);
    if ((*F5_PTR(u16, goalMotionState->inSector.pInSector) & 2) || (goalMotionState->flags3U.flags3 & 0x2000)) {
        val = (f32)goalMotionState->movesizeU.movesize * F5_INV_FX12_F;
        if (val < 0.05f) {
            return val;
        }
        return 0.05f;
    }

    if ((pLocal->modeU.mode) & SITHAI_MODE_WALLCRAWLING) {
        val2 = 0;
        val3 = 0;
        val = (f32)goalMotionState->movesizeU.movesize * F5_INV_FX12_F;
        norm = 0.0f;
        if (!(val < 0.03f)) {
            valF = 0.03f;
        } else {
            valF = val;
        }
        if (goalMotionState->moveStatusU.moveStatus == 0x14) {
            return valF;
        }

        vecBuf1.x = pGoalPosVec->x - pFromPosVec->x;
        vecBuf1.y = pGoalPosVec->y - pFromPosVec->y;
        vecBuf1.z = pGoalPosVec->z - pFromPosVec->z;

        if (((vecBuf1.x < 0.0f) ? (-vecBuf1.x <= valF) : (vecBuf1.x <= valF))) {
            val2 = 1;
            vecBuf1.x = 0.0f;
            pGoalPosVec->x = pFromPosVec->x;
        }
        if (((vecBuf1.y < 0.0f) ? (-vecBuf1.y <= valF) : (vecBuf1.y <= valF))) {
            val2++;
            vecBuf1.y = 0.0f;
            pGoalPosVec->y = pFromPosVec->y;
        }
        if (((vecBuf1.z < 0.0f) ? (-vecBuf1.z <= valF) : (vecBuf1.z <= valF))) {
            val2++;
            vecBuf1.z = 0.0f;
            pGoalPosVec->z = pFromPosVec->z;
        }

        if (goalMotionState->attachFlags & 1) {
            u32 idx;
            f32 dot;
            norm = vec3_normalize(&vecBuf1);
            idx = F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[goalMotionState->surfIdxU.surfIdx_s].norm_idx & 0x3FFF;
            vecBuf0.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].x * 6.103515625e-05f;
            vecBuf0.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].y * 6.103515625e-05f;
            vecBuf0.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[idx].z * 6.103515625e-05f;
            dot = vecBuf1.x * vecBuf0.x + vecBuf1.y * vecBuf0.y + vecBuf1.z * vecBuf0.z;
            if (((dot < 0.0f) ? (-dot < 0.996f) : (dot < 0.996f))) {
                val3 = 1;
            }
        }

        if (val3 != 0) {
            return valF;
        }
        if (val2 == 2) {
            goto copy_vec;
        }
        if (norm <= (f32)goalMotionState->movesizeU.movesize * F5_INV_FX12_F * 2.0f) {
            goto copy_vec;
        }
        sithAIMove_Unreachable(pLocal);
        return valF;
    }

    val = (f32)goalMotionState->movesizeU.movesize * F5_INV_FX12_F;
    if (!(val < 0.03f)) {
        valF = 0.03f;
    } else {
        valF = val;
    }
    pFromPosVec->z = goalMotionState->pos.z;
    pGoalPosVec->z = goalMotionState->pos.z;

    if ((*(u32 *)&pLocal->submodeU.submode) & SITHAI_SUBMODE_LOOK_AT_MOVEPOS) {
        f32 d1;
        f32 d2;
        vD0.x = goalMotionState->orient.rvec.x;
        vD0.y = goalMotionState->orient.lvec.x;
        vD0.z = goalMotionState->orient.uvec.x;

        vecBuf1.x = pFromPosVec->x + vD0.x * 0.05f;
        vecBuf1.y = pFromPosVec->y + vD0.y * 0.05f;
        vecBuf1.z = pFromPosVec->z + vD0.z * 0.05f;
        d1 = vec2_octagonal_dist_approx(vecBuf1.x - pGoalPosVec->x, vecBuf1.y - pGoalPosVec->y);

        vecBuf2.x = pFromPosVec->x + vD0.x * -0.05f;
        vecBuf2.y = pFromPosVec->y + vD0.y * -0.05f;
        vecBuf2.z = pFromPosVec->z + vD0.z * -0.05f;
        d2 = vec2_octagonal_dist_approx(vecBuf2.x - pGoalPosVec->x, vecBuf2.y - pGoalPosVec->y);

        if (d1 < 0.05f || d2 < 0.05f) {
copy_vec:
            pGoalPosVec->x = pFromPosVec->x;
            pGoalPosVec->y = pFromPosVec->y;
            pGoalPosVec->z = pFromPosVec->z;
        }
    }
    return valF;
}
/* --- member 5: sithAIMove_CheckWalkMove --- */


s32 sithAIMove_CheckWalkMove(void *pLocal) {
    f32 endPos[16];
    f32 direction[16];
    f32 offsetTry;
    f32 offset;
    u32 walkResultWord;
    void *pOwner;

    pOwner = F5_PTR(void, ((SithAIControlBlock *)pLocal)->pOwner);
    endPos[0] = ((SithThing *)pOwner)->pos.x + (((SithThing *)pOwner)->physVelX * frame_dt);
    endPos[1] = ((SithThing *)pOwner)->pos.y + (((SithThing *)pOwner)->physVelY * frame_dt);
    endPos[2] = ((SithThing *)pOwner)->pos.z + (((SithThing *)pOwner)->physVelZ * frame_dt);
    if ((((SithThing *)pOwner)->idx + sithTime_curFrame) & 1) {
        if (((SithAIControlBlock *)pLocal)->modeU.mode & SITHAI_MODE_WALLCRAWLING) {
            sithAIUtil_GetXYZHeadingVector(pOwner, direction);
            offset = (f32)(s32)F5_PTR(SithThing, ((SithAIControlBlock *)pLocal)->pOwner)->movesizeU.movesize * F5_INV_FX12_F;
            offsetTry = offset - 0.03f;
            if (offsetTry > 0.0f) {
                offset = offsetTry;
            }
        } else {
            sithAIUtil_GetXYHeadingVector(pOwner, direction);
            offset = ((f32)(s32)F5_PTR(SithThing, ((SithAIControlBlock *)pLocal)->pOwner)->movesizeU.movesize * F5_INV_FX12_F) + 0.03f;
        }
        endPos[0] += direction[0] * offset;
        endPos[1] += direction[1] * offset;
        endPos[2] += direction[2] * offset;
    }
    walkResultWord = sithAIUtil_CanWalk(pLocal, endPos, 0);
    switch (walkResultWord) {
    case SITHAI_WALKCHECK_BLOCKED:
    case SITHAI_WALKCHECK_NO_FLOOR:
        sithAI_EmitEvent(pLocal, 0x400, 0);
        break;
    case SITHAI_WALKCHECK_OK:
        break;
    case SITHAI_WALKCHECK_NONFLOOR:
        if (sithAI_HasInstinct(pLocal, 0x14) == 0) {
            sithAI_EmitEvent(pLocal, 0x400, 0);
        }
        break;
    case SITHAI_WALKCHECK_HIT_THING:
        if (!(((SithAIControlBlock *)pLocal)->submodeU.submode & SITHAI_SUBMODE_ALLOWSTEPTHING)) {
            sithAI_EmitEvent(pLocal, 0x8000, 0);
        }
        break;
    default:
        sithAIMove_Unreachable(pLocal);
        break;
    }
    return 0;
}

/* --- member 6: sithAIMove_CheckFlyMove --- */


s32 sithAIMove_CheckFlyMove(SithAIControlBlock *pLocal) {
    SithVec3Padded endPosition;
    SithVec3Padded curdir;
    SithVec3Padded endDir;
    SithThing *obj;
    u16 *hit;
    f32 rad;

    obj = F5_PTR(SithThing, pLocal->pOwner);
    if (obj->flagsU.flags & SITH_TF_SUBMERGED) {
        sithAIMove_StopAIMovement(pLocal);
        obj->physVelZ += 0.5f;
        obj->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
    } else {
        endPosition.x = obj->pos.x + obj->physVelX * frame_dt;
        endPosition.y = obj->pos.y + obj->physVelY * frame_dt;
        endPosition.z = obj->pos.z + obj->physVelZ * frame_dt;
        sithAIUtil_GetXYHeadingVector(obj, &curdir);
        endPosition.x += curdir.x * ((f32)obj->movesizeU.movesize * F5_INV_FX12_F + 0.05f);
        endPosition.y += curdir.y * ((f32)*(u16 *)&obj->movesizeU.movesize * F5_INV_FX12_F + 0.05f);
        endPosition.z += curdir.z * ((f32)*(u16 *)&obj->movesizeU.movesize * F5_INV_FX12_F + 0.05f);
        rad = sithPhysics_GetThingHeight(obj);
        hit = sithCollision_FindSectorAtThing(obj->inSector.pInSector, &obj->pos.x, &endPosition, rad);
        if (mode_cell_ptr == 2 && sithCamera_bCutsceneDisabled != 0) {
            if (sithCollision_bFoundHit == 0) {
                return 0;
            }
            endDir.x = endPosition.x - obj->pos.x;
            endDir.y = endPosition.y - obj->pos.y;
            endDir.z = endPosition.z - obj->pos.z;
            vec3_normalize(&endDir);
            sithCollision_MoveThing(obj, &endDir, g_sithCollision_lastProbeDist, 0);
            sithAIMove_Unreachable(pLocal);
            return 1;
        }
#ifdef PC_PORT
        /* On N64 dereferencing NULL hit silently reads RDRAM physical 0; on x86-64 it faults
         * (the very next check already guards hit != 0). */
        if (hit != 0 && (*hit & 0x20)) {
#else
        if (*hit & 0x20) {
#endif
            sithAIMove_Unreachable(pLocal);
            return 1;
        }
        if (hit != 0 && (*hit & 2)) {
            sithAIMove_StopAIMovement(pLocal);
            obj->physVelZ += 0.5f;
            obj->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            return 1;
        }
    }
    return 0;
}

/* --- member 7: sithAIMove_CheckSwimMove --- */


s32 sithAIMove_CheckSwimMove(SithAIControlBlock *pLocal)
{
  SithVec3Padded endPosition;
  SithVec3Padded curdir;
  SithThing *actor;
  u16 *hit16;
  u32 *hit32;
  actor = F5_PTR(SithThing, pLocal->pOwner);
  if (actor->physVelZ != 0.0f)
  {
    endPosition.x = actor->pos.x;
    endPosition.y = actor->pos.y;
    endPosition.z = actor->pos.z;
    if ((pLocal->submodeU.submode & SITHAI_SUBMODE_SWIMNEARSURFACE) != 0)
    {
      endPosition.z += (((f32) actor->movesizeU.movesize) * F5_INV_FX12_F) * 0.2f;
    }
    else
    {
      endPosition.z += (((f32) actor->movesizeU.movesize) * F5_INV_FX12_F) * 0.5f;
    }
    hit16 = F5_PTR(u16, sithCollision_FindSectorAtThing(F5_PTR_AT(void, actor, 9), &actor->pos.x, &endPosition, 0));
    if ((hit16 != 0) && (((*hit16) & 2) == 0))
    {
      actor->physVelZ = -0.05f;
      if (pLocal->movePos.z > actor->pos.z)
      {
        pLocal->movePos.z = actor->pos.z - 0.05f;
      }
    }
  }
  endPosition.x = actor->pos.x + (actor->physVelX * frame_dt);
  endPosition.y = actor->pos.y + (actor->physVelY * frame_dt);
  endPosition.z = actor->pos.z + (actor->physVelZ * frame_dt);
  sithAIUtil_GetXYHeadingVector(F5_PTR(SithThing, pLocal->pOwner), &curdir);
  endPosition.x += curdir.x * ((((f32) F5_PTR(u16, pLocal->pOwner)[90]) * F5_INV_FX12_F) + 0.03f);
  endPosition.y += curdir.y * ((((f32) F5_PTR(u16, pLocal->pOwner)[90]) * F5_INV_FX12_F) + 0.03f);
  endPosition.z += curdir.z * ((((f32) F5_PTR(u16, pLocal->pOwner)[90]) * F5_INV_FX12_F) + 0.03f);
  hit32 = F5_PTR(u32, sithCollision_FindSectorAtThing(F5_PTR_AT(void, actor, 9), &actor->pos.x, &endPosition, 0));
  if (hit32 == 0)
  {
    sithAIMove_Unreachable(pLocal);
    return 0;
  }
  else if (((*hit32) & 0x220000) != 0x20000)
  {
    sithAIMove_Unreachable(pLocal);
  }
  return 0;
}

/* --- member 8: sithAIMove_TrySpecialTurn --- */

s32 sithAIMove_TrySpecialTurn(void *pLocal, f32 angle) {
    s32 turned;
    s32 move_state;
    f32 absAngle;
    s32 currentdirFlags;
    s32 turnFlags;

    turned = 0;
    if (!(((SithAIControlBlock *)pLocal)->submodeU.submode_s & SITHAI_SUBMODE_SPECIALTURNS)) {
        return 0;
    }
    switch (F5_PTR(SithThing, F5_PTR_LOAD(pLocal, void))->moveStatusU.moveStatus) {
    case SITHPLAYERMOVE_ROLLING_LEFT:
    case SITHPLAYERMOVE_ROLLING_RIGHT:
    case SITHPLAYERMOVE_STRAFING_LEFT:
    case SITHPLAYERMOVE_STRAFING_RIGHT:
    case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
    case SITHPLAYERMOVE_STAND_TO_CRAWL:
    case SITHPLAYERMOVE_CRAWL_TO_STAND:
    case SITHPLAYERMOVE_WALK2STAND:
    case SITHPLAYERMOVE_STAND2WALK:
    case SITHPLAYERMOVE_RUN2STAND:
    case SITHPLAYERMOVE_STAND2RUN:
    case SITHPLAYERMOVE_WALK2RUN:
    case SITHPLAYERMOVE_RUN2WALK:
    case SITHPLAYERMOVE_SLIDEDOWNBACK:
    case SITHPLAYERMOVE_KNOCKEDOUT:
    case SITHPLAYERMOVE_RUNOVER:
        move_state = 1;
        break;
    case SITHPLAYERMOVE_MOUNTING_WALL:
    case SITHPLAYERMOVE_TURNING_LEFT_45_DEGREES:
    case SITHPLAYERMOVE_TURNING_RIGHT_45_DEGREES:
    case SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES:
    case SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES:
    case SITHPLAYERMOVE_TURNING_LEFT_135_DEGREES:
    case SITHPLAYERMOVE_TURNING_RIGHT_135_DEGREES:
    case SITHPLAYERMOVE_TURNING_180_DEGREES:
        move_state = 2;
        break;
    default:
        move_state = 0;
        break;
    }
    if (move_state != 0) {
        return 1;
    }
    absAngle = angle;
    if (absAngle < 0.0f) {
        absAngle = -absAngle;
    }
    if (absAngle < 22.5f) {
        return 0;
    }
    currentdirFlags = 0x400;
    if (angle < 0.0f) {
        currentdirFlags = 0x200;
    }
    if (absAngle >= 112.5f) {
        if (absAngle <= 180.0f) {
            turnFlags = currentdirFlags | 0x10;
            if (absAngle >= 112.5f) {
                if (absAngle <= 157.5f) {
                    if (sithAIMove_StartSpecialMove(pLocal, turnFlags) != 0) {
                        turned = 1;
                    }
                }
            }
            if (turned != 0) {
                return turned;
            }
            if (sithAIMove_StartSpecialMove(pLocal, 0x20) != 0) {
                turned = 1;
            }
            goto check4;
        }
    }
    if (absAngle >= 67.5f) {
        if (absAngle <= 112.5f) {
            if (sithAIMove_StartSpecialMove(pLocal, currentdirFlags | 8) != 0) {
                turned = 1;
            }
        }
    }
check4:
    if (turned != 0) {
        return turned;
    }
    if (sithAIMove_StartSpecialMove(pLocal, currentdirFlags | 4) != 0) {
        turned = 1;
    }
    return turned;
}

/* --- member 9: sithAIMove_UpdateAIMove --- */

f32 sithAIMove_UpdateAIMove(SithAIControlBlock *pLocal) {
    f32 thr = 0.01f;
    s32 b = 1;
    s32 a = 0;
    SithThing *p = F5_PTR(SithThing, pLocal->pOwner);
    f32 res = 0.0f;

    if (*((s32 *)&p->inSector) != 0) {
        SithAiVelVectorState *sub = ((SithAiVelVectorState *)&p->flags3U.flags3);
        if ((sub->flags_rd_vector3.x == 0.0f && sub->flags_rd_vector3.y == 0.0f && sub->flags_rd_vector3.z == 0.0f && !(pLocal->modeU.mode & SITHAI_MODE_TURNING)) || (p->flags2U.flags2 & SITH_AF_IMMOBILE)) {
            goto after_call;
        }
        {
            SithVec3Padded v;
            s32 mode;
            mat3_transform_vec(((rdVector3 *)&v.x), &sub->flags_rd_vector3, ((rdVector3 *)&p->orient.rvec));
            if (sub->flags_u32 & 0x2000) {
                if (((v.z < 0.0f) ? -v.z : v.z) > ((v.y < 0.0f) ? -v.y : v.y) &&
                    ((v.z < 0.0f) ? -v.z : v.z) > ((v.x < 0.0f) ? -v.x : v.x)) {
                    res = v.z;
                    if (res > thr) {
                        a = 0x67;
                        b = 0x12;
                    } else if (res < -thr) {
                        a = 0x68;
                        b = 0x53;
                    }
                    goto after_call;
                }
            }
            if (((v.z < 0.0f) ? -v.z : v.z) > ((v.y < 0.0f) ? -v.y : v.y) &&
                ((v.z < 0.0f) ? -v.z : v.z) > ((v.x < 0.0f) ? -v.x : v.x)) {
                res = v.z;
                mode = 2;
            } else if (((v.y < 0.0f) ? -v.y : v.y) > ((v.x < 0.0f) ? -v.x : v.x)) {
                res = v.y;
                mode = 1;
            } else {
                res = v.x;
                mode = 0;
            }
            sithAIMove_GetAIMoveModes(p, res, mode, &a, &b);
        }
    }

after_call:
    if (!((*(u32 *)&p->flags_u8) & F5_BE_BYTES32(0xFFFF0000))) {
        s32 st;
        switch (F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_ROLLING_LEFT:
        case SITHPLAYERMOVE_ROLLING_RIGHT:
        case SITHPLAYERMOVE_STRAFING_LEFT:
        case SITHPLAYERMOVE_STRAFING_RIGHT:
        case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
        case SITHPLAYERMOVE_STAND_TO_CRAWL:
        case SITHPLAYERMOVE_CRAWL_TO_STAND:
        case SITHPLAYERMOVE_WALK2STAND:
        case SITHPLAYERMOVE_STAND2WALK:
        case SITHPLAYERMOVE_RUN2STAND:
        case SITHPLAYERMOVE_STAND2RUN:
        case SITHPLAYERMOVE_WALK2RUN:
        case SITHPLAYERMOVE_RUN2WALK:
        case SITHPLAYERMOVE_SLIDEDOWNBACK:
        case SITHPLAYERMOVE_KNOCKEDOUT:
        case SITHPLAYERMOVE_RUNOVER:
            st = 1;
            break;
        case SITHPLAYERMOVE_MOUNTING_WALL:
        case SITHPLAYERMOVE_TURNING_LEFT_45_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_45_DEGREES:
        case SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES:
        case SITHPLAYERMOVE_TURNING_LEFT_135_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_135_DEGREES:
        case SITHPLAYERMOVE_TURNING_180_DEGREES:
            st = 2;
            break;
        default:
            st = 0;
            break;
        }
        if (st == 1) {
            return res;
        }
        if (st == 0) {
            goto do_call;
        }
        if (st == 2) {
            return 0.0f;
        }
    do_call:
        if (F5_PTR(SithPuppetSubSlot, p->pSubE0)->event_slot_id_word != b) {
            sithAIMove_SetSubMode(pLocal, a, b);
        }
    }
    return res;
}
/* --- member 10: sithAIMove_GetAIMoveModes --- */
void sithAIMove_GetAIMoveModes(SithThing *pThing, f32 moveSpeedFloat, s32 moveDirectionWord, s32 *pOutMoveStatus, s32 *pOutSubmode) {
    f32 t_pos = 0.001f;
    f32 t_outer = 0.27f;
    f32 t_inner = 0.005f;
    u32 f104 = pThing->flags2U.flags2;
    SithAIControlBlock *sub = F5_PTR(SithAIControlBlock, pThing->pAIControl);
    s32 one;

    if (f104 & 0x4000) {
        t_pos = 0.00115f;
        t_outer = 0.3105f;
    } else if (f104 & 0x8000) {
        t_pos = 0.0011000001f;
        t_outer = 0.29700002f;
    }

    if (sub->modeU.mode & SITHAI_MODE_TURNING) {
        f104 = pThing->flags2U.flags2;
        if (f104 & 0x10000000) {
            u8 t = pThing->moveStatusU.moveStatus;
            if (t == 0x69) {
                *pOutMoveStatus = 0x4A;
                *pOutSubmode = 0xA;
                return;
            }
            if (t == 0x6A) {
                *pOutMoveStatus = 0x4B;
                *pOutSubmode = 0xB;
                return;
            }
        }
        if (f104 & 0x4000) {
            t_inner = 0.0057499995f;
        } else if (f104 & 0x8000) {
            t_inner = 0.0055f;
        }
        if ((moveSpeedFloat < 0.0f) ? (-moveSpeedFloat < t_inner) : (moveSpeedFloat < t_inner)) {
            u8 t = pThing->moveStatusU.moveStatus;
            if (t == 0x4A || t == 0x69) {
                *pOutMoveStatus = 0x4A;
                *pOutSubmode = 0xA;
                return;
            }
            *pOutMoveStatus = 0x4B;
            *pOutSubmode = 0xB;
            return;
        }
    }

    one = 1;
    if (moveDirectionWord == one) {
        goto case1;
    }
    switch (moveDirectionWord) {
    case SITH_LOCAL_AXIS_RIGHT:
        if ((moveSpeedFloat < 0.0f) ? (-moveSpeedFloat >= t_outer) : (moveSpeedFloat >= t_outer)) {
            *pOutMoveStatus = 2;
            *pOutSubmode = 3;
            return;
        }
        if ((moveSpeedFloat < 0.0f) ? (-moveSpeedFloat >= t_pos) : (moveSpeedFloat >= t_pos)) {
            if ((moveSpeedFloat < 0.0f) ? (-moveSpeedFloat < t_outer) : (moveSpeedFloat < t_outer)) {
                *pOutMoveStatus = 1;
                *pOutSubmode = 2;
                return;
            }
        }
        goto def_ret;
    case SITH_LOCAL_AXIS_UP:
        if (pThing->attachFlags != 0) {
            goto case1;
        }
        if ((-t_pos <= moveSpeedFloat) & (moveSpeedFloat <= t_pos)) {
            *pOutMoveStatus = 0;
            *pOutSubmode = one;
            return;
        }
        if ((moveSpeedFloat < 0.0f) ? (-moveSpeedFloat > t_pos) : (moveSpeedFloat > t_pos)) {
            *pOutMoveStatus = 0xF;
            *pOutSubmode = 0x13;
            return;
        }
        return;
    default:
        goto def_ret;
    }

case1:
    if (moveSpeedFloat >= t_outer) {
        *pOutMoveStatus = 2;
        *pOutSubmode = 3;
        return;
    }
    {
        s32 ok = (moveSpeedFloat >= t_pos);
        s32 v = 1;
        if (ok & 1) {
            *pOutMoveStatus = v;
            *pOutSubmode = 2;
            return;
        }
        if ((-t_pos < moveSpeedFloat) & (moveSpeedFloat < t_pos)) {
            *pOutMoveStatus = 0;
            *pOutSubmode = v;
            return;
        }
        if (moveSpeedFloat <= -t_pos) {
            *pOutMoveStatus = v;
            *pOutSubmode = 4;
            return;
        }
    }
    return;

def_ret:
    *pOutMoveStatus = 0;
    *pOutSubmode = 1;
}

/* --- member 11: sithAIMove_SetSubMode --- */


void sithAIMove_SetSubMode(SithAiMoveAnimHolder *holder, u32 state_byte, u32 anim_id)
{
  SithThing *actor;
  SithAiMoveAnimSlot *anim_rec;
  s32 anim_type;
  s32 anim_slot;
  s32 new_anim;
  s32 new_state;
  s32 flag23;
  void (*cb)(void);
  s16 *lookup;
  flag23 = 0;
  new_anim = 0;
  cb = 0;
  actor = F5_PTR(SithThing, holder->sith_thing_ptr);
  if (actor == 0)
  {
    return;
  }
  if (actor->pAnimTable == 0)
  {
    return;
  }
  anim_rec = F5_PTR(SithPuppetSubSlot, actor->pSubE0);
  if (anim_rec == 0)
  {
    return;
  }
  new_state = 0;
  anim_type = anim_rec->anim_type;
  anim_slot = (*anim_rec).anim_slot;
  switch (anim_type)
  {
    case SITHPUPPETSUBMODE_STAND:

    case SITHPUPPETSUBMODE_TURNLEFT:

    case SITHPUPPETSUBMODE_TURNRIGHT:
      if (anim_id < 5)
    {
      if (anim_id >= 2)
      {
        new_anim = 0x45;
        new_state = 0x4D;
      }
    }
      break;

    case SITHPUPPETSUBMODE_WALK:
      switch (anim_id)
    {
      case SITHPUPPETSUBMODE_STAND:

      case SITHPUPPETSUBMODE_TURNLEFT:

      case SITHPUPPETSUBMODE_TURNRIGHT:
        new_anim = 0x46;
        new_state = 0x4C;
        break;

      case SITHPUPPETSUBMODE_RUN:
        break;

    }

      break;

    case SITHPUPPETSUBMODE_RUN:
      switch (anim_id)
    {
      case SITHPUPPETSUBMODE_STAND:

      case SITHPUPPETSUBMODE_TURNLEFT:

      case SITHPUPPETSUBMODE_TURNRIGHT:
        new_anim = 0x46;
        new_state = 0x4C;
        break;

      case SITHPUPPETSUBMODE_WALK:
        break;

    }

      break;

    case SITHPUPPETSUBMODE_FALL:
      if (anim_id == 1)
    {
      if (sithPuppet_PlayForceMoveMode((s32) actor, SITHPUPPETSUBMODE_LAND, (s32) sithAIMove_PuppetCallback, 0.05f) >= 0)
      {
        state_byte = 0x10;
      }
    }
      break;

  }

  if (new_anim != 0)
  {
    lookup = F5_PTR(s16, world_row_u16_scaled_address(actor->pAnimTable, anim_slot, new_anim));
    if ((*lookup) != (-1))
    {
      flag23 = 1;
    }
    if (flag23 != 0)
    {
      sithPuppet_ClearMode((s32) actor, anim_type, 0.05f);
      state_byte = new_state;
      anim_id = new_anim;
      cb = sithAIMove_PuppetCallback;
      switch (anim_id)
      {
        case SITHPUPPETSUBMODE_STAND2WALK:
          actor->physVelX = (actor->physVelY = (actor->physVelZ = 0.0f));
          sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_STAND2WALK);
          break;

        case SITHPUPPETSUBMODE_WALK2STAND:
          sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_WALK2STAND);
          break;

      }

    }
  }
  lookup = F5_PTR(s16, world_row_u16_scaled_address(actor->pAnimTable, anim_slot, anim_id));
  if ((*lookup) != (-1))
  {
    sithPuppet_PlayMode(actor, anim_id, (s32) cb, 0.05f);
  }
  if (F5_PTR(SithPuppetSubSlot, actor->pSubE0)->event_slot_id_word != ((s32) anim_id))
  {
    F5_PTR(SithPuppetSubSlot, actor->pSubE0)->event_slot_id_word = (s8) anim_id;
  }
  if (actor->moveStatusU.moveStatus != state_byte)
  {
    actor->moveStatusU.moveStatus = (u8) state_byte;
  }
}
/* --- member 12: sithAIMove_PuppetCallback --- */

void sithAIMove_PuppetCallback(SithThing *pThing, s32 trackNumWord, s32 markerTypeWord) {
    SithAIControlBlock *sub = F5_PTR(SithAIControlBlock, pThing->pAIControl);
    SithCollDistBoundRec *vec = ((SithCollDistBoundRec *)&pThing->flags3U.flags3);

    if (sub == 0) {
        sithPuppet_DefaultCallback(pThing, trackNumWord, markerTypeWord);
        return;
    }

    switch (markerTypeWord) {
    case RDKEYMARKER_LEFTFOOT:
        if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_STRAFING_RIGHT) {
            sithAIMove_FinishSpecialMove(sub, 2);
        } else {
            sithPuppet_DefaultCallback(pThing, trackNumWord, 1);
        }
        break;
    case RDKEYMARKER_RIGHTFOOT:
        if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_STRAFING_LEFT) {
            sithAIMove_FinishSpecialMove(sub, 2);
        } else {
            sithPuppet_DefaultCallback(pThing, trackNumWord, 2);
        }
        break;
    case RDKEYMARKER_DIED:
        switch (pThing->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_KNOCKEDOUT:
            sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_RESERVED1);
            break;
        case SITHPLAYERMOVE_RUNOVER:
            sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_RESERVED2);
            break;
        case SITHPLAYERMOVE_ROLLING_LEFT:
        case SITHPLAYERMOVE_ROLLING_RIGHT:
            sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_RESERVED3);
            break;
        default:
            sithPuppet_DefaultCallback(pThing, trackNumWord, markerTypeWord);
            break;
        }
        break;
    case RDKEYMARKER_TRACK_END:
        if (pThing->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING)) {
            return;
        }
        switch (pThing->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_TURNING_LEFT_45_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_45_DEGREES:
            sithAIMove_FinishSpecialMove(sub, 4);
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            break;
        case SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES:
            sithAIMove_FinishSpecialMove(sub, 8);
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            break;
        case SITHPLAYERMOVE_TURNING_LEFT_135_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_135_DEGREES:
            sithAIMove_FinishSpecialMove(sub, 0x10);
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            break;
        case SITHPLAYERMOVE_TURNING_180_DEGREES:
            sithAIMove_FinishSpecialMove(sub, 0x20);
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            break;
        case SITHPLAYERMOVE_ROLLING_LEFT:
        case SITHPLAYERMOVE_ROLLING_RIGHT:
            sithAIMove_FinishSpecialMove(sub, 1);
        case SITHPLAYERMOVE_STRAFING_LEFT:
        case SITHPLAYERMOVE_STRAFING_RIGHT:
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            sithAIMove_SetGoalReached(sub);
            break;
        case SITHPLAYERMOVE_MOUNTING_WALL:
            sithAIMove_FinishSpecialMove(sub, 0x40);
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            break;
        case SITHPLAYERMOVE_STAND2WALK:
        case SITHPLAYERMOVE_STAND2RUN:
            if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_STAND2WALK) {
                pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            } else {
                pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RUNNING;
            }
            break;
        case SITHPLAYERMOVE_KNOCKEDOUT:
            pThing->puppet_mode_view.mode_code_u8_field_155 = 0;
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            pThing->finished_anim = SITH_COLLIDE_SPHERE;
            F5_PTR(SithAIControlBlock, pThing->pAIControl)->modeU.mode &= ~SITHAI_MODE_DISABLED;
            pThing->flags2U.flags2 &= ~(SITH_AF_INVULNERABLE | SITH_AF_IMMOBILE);
            break;
        case SITHPLAYERMOVE_LAND:
        case SITHPLAYERMOVE_WALK2STAND:
        case SITHPLAYERMOVE_RUN2STAND:
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            break;
        default:
            return;
        }

        switch (pThing->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_STILL:
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_STAND, 0, 0.05f);
            break;
        case SITHPLAYERMOVE_WALKING:
            if (vec->velX == 0.0f && vec->velY == 0.0f && vec->velZ == 0.0f) {
                vec->velY = 0.06f;
            } else if (vec3_length(&vec->velX) < 0.06f) {
                vec->velX *= 1.06f;
                vec->velY *= 1.06f;
                vec->velZ *= 1.06f;
            }
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_WALK, 0, 0.05f);
            break;
        case SITHPLAYERMOVE_RUNNING:
            if (vec->velX == 0.0f && vec->velY == 0.0f && vec->velZ == 0.0f) {
                vec->velY = 0.27f;
            }
            if (vec3_length(&vec->velX) < 0.27f) {
                vec->velX *= 1.27f;
                vec->velY *= 1.27f;
                vec->velZ *= 1.27f;
            }
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_RUN, 0, 0.05f);
            break;
        }
        break;
    default:
        sithPuppet_DefaultCallback(pThing, trackNumWord, markerTypeWord);
        break;
    }
}
/* --- member 13: sithAIMove_AISetLookPosEyeLevel --- */


void sithAIMove_AISetLookPosEyeLevel(SithAIControlBlock *pLocal, f32 *targetPos)
{
  f32 curlookPos[16];
  f32 eyePos[16];
  f32 normalVec[16];
  f32 ownerEyePos[16];
  SithThing *obj;
  f32 dot;
  u8 *pObjSub104;
  f32 len;
  f32 *p;
  if (pLocal == 0)
  {
    return;
  }
  obj = F5_PTR(SithThing, pLocal->pOwner);
  if (obj == 0)
  {
    return;
  }
  eyePos[0] = 0.0f;
  eyePos[1] = 0.0f;
  curlookPos[0] = targetPos[0];
  curlookPos[1] = targetPos[1];
  curlookPos[2] = targetPos[2];
  eyePos[2] = obj->eyeOffset.z;
  math_scalar_util_5(&obj->orient.rvec.x, eyePos, eyePos);
  eyePos[0] += obj->pos.x;
  eyePos[1] += obj->pos.y;
  eyePos[2] += obj->pos.z;
  normalVec[0] = obj->orient.rvec.z;
  normalVec[1] = obj->orient.lvec.z;
  normalVec[2] = obj->orient.uvec.z;
  dot = -(((normalVec[0] * (curlookPos[0] - eyePos[0])) + (normalVec[1] * (curlookPos[1] - eyePos[1]))) + (normalVec[2] * (curlookPos[2] - eyePos[2])));
  curlookPos[0] += normalVec[0] * dot;
  p = curlookPos;
  curlookPos[1] += normalVec[1] * dot;
  curlookPos[2] += normalVec[2] * dot;
  if (pLocal->submodeU.submode & 1)
  {
    return;
  }
  obj = F5_PTR(SithThing, pLocal->pOwner);
  ownerEyePos[0] = obj->pos.x;
  pObjSub104 = (u8 *)&((SithThing *)obj)->flags2U.flags2_s;
  ownerEyePos[1] = obj->pos.y;
  ownerEyePos[2] = obj->pos.z;
  if ((obj->type == SITH_THING_ACTOR) || (obj->type == SITH_THING_PLAYER))
  {
    ownerEyePos[2] += ((SithActorCombatState *) pObjSub104)->owner_eye_pos_flt;
  }
  pLocal->goalLVec.x = curlookPos[0] - ownerEyePos[0];
  pLocal->goalLVec.y = p[1] - ownerEyePos[1];
  pLocal->goalLVec.z = p[2] - ownerEyePos[2];
  len = vec3_normalize(&pLocal->goalLVec.x);
  if (len < 0.001f)
  {
    pLocal->goalLVec.x = obj->orient.rvec.y;
    pLocal->goalLVec.y = obj->orient.lvec.y;
    pLocal->goalLVec.z = obj->orient.uvec.y;
    len = 0.0f;
  }
  pLocal->lookPos.x = curlookPos[0];
  pLocal->lookPos.y = p[1];
  pLocal->lookPos.z = p[2];
  if (len > 0.0f)
  {
    pLocal->modeU.mode |= SITHAI_MODE_TURNING;
    pLocal->submodeU.submode |= SITHAI_SUBMODE_WAIT_ALIGN;
  }
  pLocal->modeU.mode |= SITHAI_MODE_LOOKING;
  if (pLocal->modeU.mode & SITHAI_MODE_WANTALLEVENTS)
  {
    sithAI_EmitEvent(pLocal, 0x40000, 0);
  }
}
/* --- member 14: sithAIMove_AISetMovePos --- */


s32 sithAIMove_AISetMovePos(SithAIControlBlock *pLocal, rdVector3 *moveToPos, f32 moveSpeed) {
    f32 endPos[16];
    f32 startPos[16];
    f32 homeDir[16];
    SithThing *sub;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 limit;

    if (pLocal == 0) {
        return 0;
    }
    if ((sub = F5_PTR(SithThing, pLocal->pOwner)) == 0 || F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr) == 0 || (pLocal->submodeU.submode_s & 1)) {
        return 0;
    }
    endPos[0] = moveToPos->x;
    endPos[1] = moveToPos->y;
    endPos[2] = moveToPos->z;
    startPos[0] = sub->pos.x;
    startPos[1] = sub->pos.y;
    startPos[2] = sub->pos.z;
    if (pLocal->maxHomeDist > 0.0f) {
        homeDir[0] = endPos[0] - pLocal->homePos.x;
        homeDir[1] = endPos[1] - pLocal->homePos.y;
        homeDir[2] = endPos[2] - pLocal->homePos.z;
        if (vec3_normalize(homeDir) > pLocal->maxHomeDist) {
            endPos[0] = pLocal->homePos.x + homeDir[0] * pLocal->maxHomeDist;
            endPos[1] = pLocal->homePos.y + homeDir[1] * pLocal->maxHomeDist;
            endPos[2] = pLocal->homePos.z + homeDir[2] * pLocal->maxHomeDist;
        }
    }
    limit = sithAIMove_GetGoalTolerance(pLocal, startPos, endPos);
    {
        SithThing *sub2 = F5_PTR(SithThing, pLocal->pOwner);
        dx = moveToPos->x - sub2->pos.x;
        dy = moveToPos->y - sub2->pos.y;
        dz = moveToPos->z - sub2->pos.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) <= limit) {
            return 0;
        }
        pLocal->moveSpeed = moveSpeed;
        pLocal->movePos.x = moveToPos->x;
        pLocal->movePos.y = moveToPos->y;
        pLocal->movePos.z = moveToPos->z;
        pLocal->moveStartPos.x = sub2->pos.x;
        pLocal->moveStartPos.y = sub2->pos.y;
        pLocal->moveStartPos.z = sub2->pos.z;
        sithSoundClass_PlayModeFirst(sub2, SITHSOUNDCLASS_MOVING);
    }
    sithAIUtil_AISetMode(pLocal, 1U);
    if (pLocal->modeU.mode_s & SITHAI_MODE_WANTALLEVENTS) {
        sithAI_EmitEvent(pLocal, 0x40, 0);
    }
    return 1;
}
/* --- member 15: sithAIMove_StartSpecialMove --- */


s32 sithAIMove_StartSpecialMove(SithAIControlBlock *pLocal, u32 armedModeState) {
    SithVec3Padded moveDirVec;
    SithVec3Padded probePosVec;
    SithVec3Padded halfPos;
    SithVec3Padded hitNorm;
    SithVec3Padded orientColBVec;
    SithVec3Padded orientColAVec;
    SithVec3Padded actorUVec;
    SithVec3Padded lookTargetPos;
    SithVec3Padded childOffsetVec;
    f32 probeDistFloat;
    s32 hasFlagBit0;
    SithThing *phys;
    s32 bRight;
    s32 bHaveSecond;
    s32 submode2;
    s32 submode;
    s32 lateralMask;
    s32 numTries;
    SithThing *child;
    f32 dot;

    bHaveSecond = 0;
    if (pLocal == NULL) {
        return 0;
    }
    phys = F5_PTR(SithThing, pLocal->pOwner);
    if (phys == NULL) {
        return 0;
    }
    bRight = 0;
    orientColBVec.x = phys->orient.rvec.y;
    orientColBVec.y = phys->orient.lvec.y;
    orientColBVec.z = phys->orient.uvec.y;
    orientColAVec.x = phys->orient.rvec.x;
    orientColAVec.y = phys->orient.lvec.x;
    orientColAVec.z = phys->orient.uvec.x;
    actorUVec.x = phys->orient.rvec.z;
    actorUVec.y = phys->orient.lvec.z;
    actorUVec.z = phys->orient.uvec.z;
    submode2 = 1;
    hasFlagBit0 = armedModeState & 1;
    if (hasFlagBit0 != 0) {
        if (((orientColBVec.x * pLocal->toTarget.x) + (orientColBVec.y * pLocal->toTarget.y) + (orientColBVec.z * pLocal->toTarget.z)) <= 0.4f) {
            return 0;
        }
        submode = 6;
        submode2 = 7;
    } else if (armedModeState & 2) {
        if (((orientColBVec.x * pLocal->toTarget.x) + (orientColBVec.y * pLocal->toTarget.y) + (orientColBVec.z * pLocal->toTarget.z)) <= 0.4f) {
            return 0;
        }
        submode = 8;
        submode2 = 9;
    } else if (armedModeState & 4) {
        submode = 0x2A;
        submode2 = 0x2B;
    } else if (armedModeState & 8) {
        submode = 0x2C;
        submode2 = 0x2D;
    } else if (armedModeState & 0x10) {
        submode = 0x2E;
        submode2 = 0x2F;
    } else if (armedModeState & 0x20) {
        submode = 0x28;
        bHaveSecond = 1;
    } else if (armedModeState & 0x40) {
        submode = 0x21;
        bHaveSecond = 1;
    } else {
        return 0;
    }

    {
        s16 *ret1 = world_row_u16_scaled_address(phys->pAnimTable, F5_PTR(SithPuppetSubSlot, phys->pSubE0)->scaled_address_s16, submode);
        s32 ok = (ret1[0] != -1);
        if (bHaveSecond == 0) {
            s16 *ret2 = world_row_u16_scaled_address(phys->pAnimTable, F5_PTR(SithPuppetSubSlot, phys->pSubE0)->scaled_address_s16, submode2);
            ok = (ret2[0] != -1);
        }
        if ((ok == 0) || (bHaveSecond == 0)) {
            return 0;
        }
    }

    lateralMask = armedModeState & 3;
    if (lateralMask != 0) {
        if (hasFlagBit0 != 0) {
            probeDistFloat = 0.21000001f;
        } else {
            probeDistFloat = 0.08f;
        }
        bRight = 1;
        if (armedModeState & 0x100) {
            if (((f32)rand_next() * 3.051e-05f) < 0.5f) {
                bRight = 0;
            }
        } else if (armedModeState & 0x200) {
            bRight = 0;
        }
        if (bRight == 0) {
            moveDirVec.x = -orientColAVec.x;
            moveDirVec.y = -orientColAVec.y;
            moveDirVec.z = -orientColAVec.z;
        } else {
            moveDirVec.x = orientColAVec.x;
            moveDirVec.y = orientColAVec.y;
            moveDirVec.z = orientColAVec.z;
        }
        {
            f32 half = 0.5f * probeDistFloat;
            halfPos.x = phys->pos.x + (moveDirVec.x * half);
            halfPos.y = phys->pos.y + (moveDirVec.y * half);
            halfPos.z = phys->pos.z + (moveDirVec.z * half);
            probePosVec.x = phys->pos.x + (moveDirVec.x * probeDistFloat);
            probePosVec.y = phys->pos.y + (moveDirVec.y * probeDistFloat);
            probePosVec.z = phys->pos.z + (moveDirVec.z * probeDistFloat);
        }
    } else {
        if (armedModeState & 0x1C) {
            bRight = ((armedModeState & 0x200) == 0);
        }
        goto after_probe;
    }

    numTries = 0;
loop_top:
    if ((sithAIUtil_CheckPathToPoint(phys, &probePosVec, (f32)phys->movesizeU.movesize * F5_INV_FX12_F, &probeDistFloat, &hitNorm, 1, 0) != 0) && (lateralMask != 0)) {
        numTries++;
        if (numTries >= 2) {
            return 0;
        }
        bRight = 1 - bRight;
        moveDirVec.x = -moveDirVec.x;
        moveDirVec.y = -moveDirVec.y;
        moveDirVec.z = -moveDirVec.z;
        goto loop_top;
    }
    if (hasFlagBit0 != 0) {
        if (sithAIUtil_CanWalk(pLocal, &halfPos, 0) != 1) {
            return 0;
        }
    }
    if (lateralMask != 0) {
        if (sithAIUtil_CanWalk(pLocal, &probePosVec, 0) != 1) {
            return 0;
        }
    }
after_probe:

    if (armedModeState & 2) {
        sithAIMove_StopAIMovement(pLocal);
        if (bRight == 0) {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_STRAFING_LEFT;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_STRAFELEFT, (void *)sithAIMove_PuppetCallback, 0.05f);
        } else {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_STRAFING_RIGHT;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_STRAFERIGHT, (void *)sithAIMove_PuppetCallback, 0.05f);
        }
        child = F5_PTR(SithThing, pLocal->pTargetThing);
        if (child != NULL) {
            if ((child->type == SITH_THING_ACTOR) || (child->type == SITH_THING_PLAYER)) {
                math_scalar_util_5(&child->orient.rvec.x, ((u8 *)&child->eyeOffset), &childOffsetVec);
                lookTargetPos.x = child->pos.x + childOffsetVec.x;
                lookTargetPos.y = child->pos.y + childOffsetVec.y;
                lookTargetPos.z = child->pos.z + childOffsetVec.z;
            } else {
                lookTargetPos.x = child->pos.x;
                lookTargetPos.y = child->pos.y;
                lookTargetPos.z = child->pos.z;
            }
            sithAIMove_AISetLookPos(pLocal, &lookTargetPos);
        }
        if (pLocal != NULL) {
            pLocal->submodeU.submode &= ~1U;
            if (sithAIMove_AISetMovePos(pLocal, &probePosVec, 1.0f) != 0) {
                pLocal->submodeU.submode |= 1U;
            }
        }
        return 1;
    }
    if (hasFlagBit0 != 0) {
        sithAIMove_StopAIMovement(pLocal);
        sithAIMove_ResetAILook(pLocal);
        if (bRight == 0) {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_ROLLING_LEFT;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_HOPLEFT, (void *)sithAIMove_PuppetCallback, 0.05f);
        } else {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_ROLLING_RIGHT;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_HOPRIGHT, (void *)sithAIMove_PuppetCallback, 0.05f);
        }
        if (pLocal != NULL) {
            pLocal->submodeU.submode &= ~1U;
            if (sithAIMove_AISetMovePos(pLocal, &probePosVec, 2.0f) != 0) {
                pLocal->submodeU.submode |= 1U;
            }
        }
        return 1;
    }
    if (armedModeState & 4) {
        if (bRight == 0) {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_LEFT_45_DEGREES;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_WHIPCLIMBUP, (void *)sithAIMove_PuppetCallback, 0.05f);
        } else {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_RIGHT_45_DEGREES;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_WHIPCLIMBDOWN, (void *)sithAIMove_PuppetCallback, 0.05f);
        }
        return 1;
    }
    if (armedModeState & 8) {
        if (bRight == 0) {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_WHIPCLIMBLEFT, (void *)sithAIMove_PuppetCallback, 0.05f);
        } else {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_WHIPCLIMBRIGHT, (void *)sithAIMove_PuppetCallback, 0.05f);
        }
        return 1;
    }
    if (armedModeState & 0x10) {
        if (bRight == 0) {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_LEFT_135_DEGREES;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_WHIPCLIMBDISMOUNT, (void *)sithAIMove_PuppetCallback, 0.05f);
        } else {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_RIGHT_135_DEGREES;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_WHIPSWINGMOUNT, (void *)sithAIMove_PuppetCallback, 0.05f);
        }
        return 1;
    }
    if (armedModeState & 0x20) {
        F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_TURNING_180_DEGREES;
        sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_WHIPCLIMBMOUNT, (void *)sithAIMove_PuppetCallback, 0.05f);
        return 1;
    }
    if (armedModeState & 0x40) {
        dot = dot_class_signed_result(((rdVector3 *)&pLocal->savedMovePos), &actorUVec, &orientColBVec);
        if ((((dot < 0.0f) ? (-dot >= 80.0f) : (dot >= 80.0f))) &&
            (((dot < 0.0f) ? (-dot <= 100.0f) : (dot <= 100.0f)))) {
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_MOUNTING_WALL;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_MOUNTWALL, (void *)sithAIMove_PuppetCallback, 0.05f);
            return 1;
        }
        if ((((dot < 0.0f) ? (-dot >= 60.0f) : (dot >= 60.0f))) &&
            (((dot < 0.0f) ? (-dot <= 79.0f) : (dot <= 79.0f)))) {
            moveDirVec.x = actorUVec.x + (pLocal->savedMovePos.x * -0.2f);
            moveDirVec.y = actorUVec.y + (pLocal->savedMovePos.y * -0.2f);
            moveDirVec.z = actorUVec.z + (pLocal->savedMovePos.z * -0.2f);
            vec3_normalize(&moveDirVec);
            {
                f32 proj = -((moveDirVec.x * (orientColBVec.x - def_plane_org_x.x)) + (moveDirVec.y * (orientColBVec.y - def_plane_org_x.y)) + (moveDirVec.z * (orientColBVec.z - def_plane_org_x.z)));
                probePosVec.x = orientColBVec.x + (moveDirVec.x * proj);
                probePosVec.y = orientColBVec.y + (moveDirVec.y * proj);
                probePosVec.z = orientColBVec.z + (moveDirVec.z * proj);
            }
            vec3_normalize(&probePosVec);
            phys->orient.rvec.z = moveDirVec.x;
            phys->orient.lvec.z = moveDirVec.y;
            phys->orient.uvec.z = moveDirVec.z;
            orientColAVec.x = (orientColBVec.y * moveDirVec.z) - (orientColBVec.z * moveDirVec.y);
            orientColAVec.y = (orientColBVec.z * moveDirVec.x) - (orientColBVec.x * moveDirVec.z);
            orientColAVec.z = (orientColBVec.x * moveDirVec.y) - (orientColBVec.y * moveDirVec.x);
            vec3_normalize(&orientColAVec);
            phys->orient.rvec.x = orientColAVec.x;
            phys->orient.lvec.x = orientColAVec.y;
            phys->orient.uvec.x = orientColAVec.z;
            orientColBVec.x = (moveDirVec.y * orientColAVec.z) - (moveDirVec.z * orientColAVec.y);
            orientColBVec.y = (moveDirVec.z * orientColAVec.x) - (moveDirVec.x * orientColAVec.z);
            orientColBVec.z = (moveDirVec.x * orientColAVec.y) - (moveDirVec.y * orientColAVec.x);
            phys->orient.rvec.y = orientColBVec.x;
            phys->orient.lvec.y = orientColBVec.y;
            phys->orient.uvec.y = orientColBVec.z;
            F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus = SITHPLAYERMOVE_MOUNTING_WALL;
            sithPuppet_PlayMode(F5_PTR(SithThing, pLocal->pOwner), SITHPUPPETSUBMODE_MOUNTWALL, (void *)sithAIMove_PuppetCallback, 0.05f);
            return 1;
        }
        if ((dot < 0.0f) ? (-dot > 40.0f) : (dot > 40.0f)) {
            sithAIMove_FinishSpecialMove(pLocal, 0x40);
            return 1;
        }
    }
    return 0;
}
/* --- member 16: sithAIMove_FinishSpecialMove --- */

void sithAIMove_FinishSpecialMove(SithAIControlBlock *pLocal, u32 cmd) {
    SithVec3Padded pyr;
    SithVec3Padded orientVec;
    SithVec3Padded vecBuf;
    SithVec3Padded vD0;
    SithThing *p16 = F5_PTR(SithThing, pLocal->pOwner);
    switch (cmd) {
    case SITHAI_SPECIALMOVE_ROLL:
        break;
    case SITHAI_SPECIALMOVE_STRAFE:
        sithAIMove_StopAIMovement(pLocal);
        sithAIUtil_ApplyForce(pLocal, ((u8 *)&pLocal->moveDirection), -0.05f);
        break;
    case SITHAI_SPECIALMOVE_TURN45:
    case SITHAI_SPECIALMOVE_TURN90:
    case SITHAI_SPECIALMOVE_TURN135:
    case SITHAI_SPECIALMOVE_TURN180:
        if (p16->moveStatusU.moveStatus == SITHPLAYERMOVE_TURNING_LEFT_45_DEGREES) {
            pyr.x = 0.0f;
            pyr.y = 45.0f;
            pyr.z = 0.0f;
        }
        if (p16->moveStatusU.moveStatus == SITHPLAYERMOVE_TURNING_RIGHT_45_DEGREES) {
            pyr.x = 0.0f;
            pyr.y = -45.0f;
            pyr.z = 0.0f;
        }
        if (p16->moveStatusU.moveStatus == SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES) {
            pyr.x = 0.0f;
            pyr.y = 90.0f;
            pyr.z = 0.0f;
        }
        if (p16->moveStatusU.moveStatus == SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES) {
            pyr.x = 0.0f;
            pyr.y = -90.0f;
            pyr.z = 0.0f;
        }
        if (p16->moveStatusU.moveStatus == SITHPLAYERMOVE_TURNING_LEFT_135_DEGREES) {
            pyr.x = 0.0f;
            pyr.y = 135.0f;
            pyr.z = 0.0f;
        }
        if (p16->moveStatusU.moveStatus == SITHPLAYERMOVE_TURNING_RIGHT_135_DEGREES) {
            pyr.x = 0.0f;
            pyr.y = -135.0f;
            pyr.z = 0.0f;
        }
        {
            SithVec3Padded *dst = &vD0;
            if (p16->moveStatusU.moveStatus == SITHPLAYERMOVE_TURNING_180_DEGREES) {
            pyr.x = 0.0f;
            pyr.y = 180.0f;
            pyr.z = 0.0f;
        }
            rs3d_forward_then_zero_trio(dst, &pyr);
            p16 = (SithThing *)&p16->orient;
            math_scalar_util_3(p16, dst, p16);
        }
        matrix34_orthonormalize(p16);
        break;
    case SITHAI_SPECIALMOVE_WALLMOUNT:
        sithThing_DetachThing(p16);
        p16->orient.rvec.z = pLocal->savedMovePos.x;
        p16->orient.lvec.z = pLocal->savedMovePos.y;
        p16->orient.uvec.z = pLocal->savedMovePos.z;
        orientVec.x = p16->orient.rvec.x;
        orientVec.y = p16->orient.lvec.x;
        orientVec.z = p16->orient.uvec.x;
        vecBuf.x = pLocal->savedMovePos.y * orientVec.z - pLocal->savedMovePos.z * orientVec.y;
        vecBuf.y = pLocal->savedMovePos.z * orientVec.x - pLocal->savedMovePos.x * orientVec.z;
        vecBuf.z = pLocal->savedMovePos.x * orientVec.y - pLocal->savedMovePos.y * orientVec.x;
        vec3_normalize(&vecBuf);
        p16->orient.rvec.y = vecBuf.x;
        p16->orient.lvec.y = vecBuf.y;
        p16->orient.uvec.y = vecBuf.z;
        sithPhysics_FindFloor(p16, 1);
        if (p16->moveStatusU.moveStatus == SITHPLAYERMOVE_MOUNTING_WALL) {
            sithCollision_MoveThing(p16, &vecBuf, (f32)p16->movesizeU.movesize * F5_INV_FX12_F, 0);
        }
        break;
    }
}

/* --- member 17: sithAIMove_UpdateBoss --- */


void sithAIMove_UpdateBoss(SithAIControlBlock *pLocalAiBlock) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    SithVec3Padded vD0;
    SithVec3Padded vecBuf3;
    SithVec3Padded vecBuf4;
    u8 mat[0x40];
    SithThing *sub;
    SithActorCombatState *combatState;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 dot;
    f32 ang;
    f32 step;
    f32 lim;

    sub = F5_PTR(SithThing, pLocalAiBlock->pOwner);
    vx = pLocalAiBlock->goalLVec.x;
    vy = pLocalAiBlock->goalLVec.y;
    vz = pLocalAiBlock->goalLVec.z;
    vecBuf0.x = vx;
    vecBuf0.y = vy;
    vecBuf0.z = vz;

    vD0.x = sub->orient.rvec.z;
    vD0.y = sub->orient.lvec.z;
    vD0.z = sub->orient.uvec.z;
    vecBuf3.x = sub->orient.rvec.y;
    vecBuf3.y = sub->orient.lvec.y;
    vecBuf3.z = sub->orient.uvec.y;
    combatState = &sub->flags2U.flags2;

    dot = vx * vD0.x + vy * vD0.y + vz * vD0.z;
    if (dot < 0.0f) {
        dot = -dot;
    }
    if (dot > 0.999f) {
        pLocalAiBlock->modeU.mode &= ~SITHAI_MODE_TURNING;
        return;
    }

    {
        f32 t = -(vD0.x * (vx - def_plane_org_x.x) +
                  vD0.y * (vy - def_plane_org_x.y) +
                  vD0.z * (vz - def_plane_org_x.z));
        vecBuf1.x = vx + vD0.x * t;
        vecBuf1.y = vy + vD0.y * t;
        vecBuf1.z = vz + vD0.z * t;
    }
    vec3_normalize(&vecBuf1);
    ang = dot_class_signed_result(&vecBuf1, &vecBuf3, &vD0);

    step = frame_dt * combatState->turnRate;
    lim = step * 1.05f;
    if ((ang < 0.0f) ? (-ang <= lim) : (ang <= lim)) {
        vecBuf3.x = vecBuf1.x;
        vecBuf3.y = vecBuf1.y;
        vecBuf3.z = vecBuf1.z;
        vecBuf4.x = vecBuf1.y * vD0.z - vecBuf1.z * vD0.y;
        vecBuf4.y = vecBuf1.z * vD0.x - vecBuf1.x * vD0.z;
        vecBuf4.z = vecBuf1.x * vD0.y - vecBuf1.y * vD0.x;
        vec3_normalize(&vecBuf4);
        vD0.x = vecBuf4.y * vecBuf3.z - vecBuf4.z * vecBuf3.y;
        vD0.y = vecBuf4.z * vecBuf3.x - vecBuf4.x * vecBuf3.z;
        vD0.z = vecBuf4.x * vecBuf3.y - vecBuf4.y * vecBuf3.x;

        sub->orient.rvec.y = vecBuf3.x;
        sub->orient.lvec.y = vecBuf3.y;
        sub->orient.uvec.y = vecBuf3.z;
        sub->orient.rvec.z = vD0.x;
        sub->orient.lvec.z = vD0.y;
        sub->orient.uvec.z = vD0.z;
        sub->orient.rvec.x = vecBuf4.x;
        sub->orient.lvec.x = vecBuf4.y;
        sub->orient.uvec.x = vecBuf4.z;
        *(u32 *)&pLocalAiBlock->modeU.mode &= ~SITHAI_MODE_TURNING;
    } else {
        f32 z;
        vecBuf2.x = 0.0f;
        z = vecBuf2.x;
        vecBuf2.y = -step;
        if (ang < z) {
            vecBuf2.y = step;
        }
        vecBuf2.z = z;
        rs3d_forward_then_zero_trio(mat, &vecBuf2);
        math_scalar_util_3(&sub->orient.rvec.x, mat, &sub->orient.rvec.x);
        matrix34_orthonormalize(&sub->orient.rvec.x);
    }
}


/* --- member 18: sithAIMove_UpdateHeadTrackTarget --- */


void sithAIMove_UpdateHeadTrackTarget(SithAIControlBlock *pLocal) {
    SithVec3Padded targetPos;
    SithVec3Padded eyePos;
    SithVec3Padded targetDir;
    SithVec3Padded projTargetDir;
    SithVec3Padded headPYR;
    SithVec3Padded pitchDir;
    SithVec3Padded aimDir;
    SithVec3Padded projLookDir;
    SithVec3Padded lookDir;
    SithVec3Padded actorUVec;
    SithVec3Padded actorLVec;
    SithVec3Padded actorRVec;

    SithThing *actor = ((SithThing *)pLocal->pOwner);
    SithThing *target = ((SithThing *)pLocal->pTargetThing);
    SithActorSub *sub = (SithActorSub *)&actor->flags2U;
    u32 flags;
    f32 d;

    headPYR.x = sub->headPyr.x;
    headPYR.y = sub->headPyr.y;
    flags = actor->flags2U.flags2;
    headPYR.z = sub->headPyr.z;

    if (flags & SITH_AF_IMMOBILE) {
        return;
    }
    if (!(flags & SITH_AF_CANROTATEHEAD)) {
        return;
    }

    eyePos.x = 0.0f;
    eyePos.y = 0.0f;
    eyePos.z = actor->eyeOffset.z;
    math_scalar_util_5(&actor->orient.rvec.x, &eyePos, &eyePos);
    eyePos.x += actor->pos.x;
    eyePos.y += actor->pos.y;
    eyePos.z += actor->pos.z;

    if (target != NULL) {
        u32 aflags = actor->flags2U.flags2;
        if (!(aflags & SITH_AF_SEEINVISIBLE)) {
            if ((target->type == SITH_THING_ACTOR) | (target->type == SITH_THING_PLAYER)) {
                if (target->flags2U.flags2 & SITH_AF_INVISIBLE) {
                    target = NULL;
                }
            }
            if (aflags & SITH_AF_BLIND) {
                target = NULL;
            }
        }
    }

    actorUVec.x = actor->orient.rvec.z;
    actorUVec.y = actor->orient.lvec.z;
    actorUVec.z = actor->orient.uvec.z;
    actorLVec.x = actor->orient.rvec.y;
    actorLVec.y = actor->orient.lvec.y;
    actorLVec.z = actor->orient.uvec.y;

    if (target != NULL) {
        if ((target->type == SITH_THING_ACTOR) | (target->type == SITH_THING_PLAYER)) {
            math_scalar_util_5(&target->orient.rvec.x, &target->eyeOffset, &targetPos);
            targetPos.x += target->pos.x;
            targetPos.y += target->pos.y;
            targetPos.z += target->pos.z;
        } else {
            targetPos.x = target->pos.x;
            targetPos.y = target->pos.y;
            targetPos.z = target->pos.z;
        }

        targetDir.x = targetPos.x - eyePos.x;
        targetDir.y = targetPos.y - eyePos.y;
        targetDir.z = targetPos.z - eyePos.z;
        vec3_normalize(&targetDir);

        d = ((actorUVec.x * (targetDir.x - def_plane_org_x.x)) +
             (actorUVec.y * (targetDir.y - def_plane_org_x.y)) +
             (actorUVec.z * (targetDir.z - def_plane_org_x.z)));
        projTargetDir.x = targetDir.x + (actorUVec.x * -d);
        projTargetDir.y = targetDir.y + (actorUVec.y * -d);
        projTargetDir.z = targetDir.z + (actorUVec.z * -d);
        vec3_normalize(&projTargetDir);
    }

    targetPos.x = pLocal->lookPos.x;
    targetPos.y = pLocal->lookPos.y;
    targetPos.z = pLocal->lookPos.z;

    lookDir.x = targetPos.x - eyePos.x;
    lookDir.y = targetPos.y - eyePos.y;
    lookDir.z = targetPos.z - eyePos.z;
    vec3_normalize(&lookDir);

    d = ((actorUVec.x * (lookDir.x - def_plane_org_x.x)) +
         (actorUVec.y * (lookDir.y - def_plane_org_x.y)) +
         (actorUVec.z * (lookDir.z - def_plane_org_x.z)));
    projLookDir.x = lookDir.x + (actorUVec.x * -d);
    projLookDir.y = lookDir.y + (actorUVec.y * -d);
    projLookDir.z = lookDir.z + (actorUVec.z * -d);
    vec3_normalize(&projLookDir);

    {
        f32 thresh = -0.2f;
        f32 max_yaw;
        f32 max_pitch;
        f32 dot;
        f32 yaw_target;
        f32 pitch_target;
        f32 diff;

        if (target == NULL) {
            pLocal->submodeU.submode &= ~0x800;
        } else if ((sub->flags2 & 0x10000) || (pLocal->modeU.mode & SITHAI_MODE_BLOCK)) {
            thresh = -1.0f;
            pLocal->submodeU.submode |= 0x800;
        } else {
            dot = (actorLVec.x * projTargetDir.x) + (actorLVec.y * projTargetDir.y) + (actorLVec.z * projTargetDir.z);
            if (pLocal->submodeU.submode & 0x800) {
                if (dot < thresh) {
                    pLocal->submodeU.submode &= ~0x800;
                }
            } else {
                if (dot > 0.0f) {
                    pLocal->submodeU.submode |= 0x800;
                }
            }
        }

        if (pLocal->submodeU.submode & 0x800) {
            aimDir.x = projTargetDir.x;
            aimDir.y = projTargetDir.y;
            aimDir.z = projTargetDir.z;
            pitchDir.x = targetDir.x;
            pitchDir.y = targetDir.y;
            pitchDir.z = targetDir.z;
        } else {
            aimDir.x = projLookDir.x;
            aimDir.y = projLookDir.y;
            aimDir.z = projLookDir.z;
            pitchDir.x = lookDir.x;
            pitchDir.y = lookDir.y;
            pitchDir.z = lookDir.z;
        }

        {
            s16 rate = sub->headMaxVel;
            dot = (actorLVec.x * aimDir.x) + (actorLVec.y * aimDir.y) + (actorLVec.z * aimDir.z);
            max_yaw = (f32)rate * frame_dt;
            max_pitch = (f32)((f64)rate * 0.5 * (f64)frame_dt);
        }

        if (dot >= thresh) {
            yaw_target = dot_class_signed_result(&actorLVec, &aimDir, &actorUVec);
        } else {
            yaw_target = 0.0f;
        }

        diff = yaw_target - sub->headPyr.y;
        diff = (diff < -max_yaw) ? -max_yaw : ((diff > max_yaw) ? max_yaw : diff);

        headPYR.y += diff;
        {
            s16 lim = sub->headYawMax;
            if ((headPYR.y <= (f32)(-lim)) || (headPYR.y >= (f32)lim)) {
                f32 v = (f32)lim;
                if (headPYR.y < 0.0f) {
                    v = -v;
                }
                headPYR.y = v;
                pLocal->submodeU.submode &= ~SITHAI_SUBMODE_HEADTRACKINGMOTION;
            } else {
                pLocal->submodeU.submode |= SITHAI_SUBMODE_HEADTRACKINGMOTION;
            }
        }

        if (dot > 0.0f) {
            actorRVec.x = actor->orient.rvec.x;
            actorRVec.y = actor->orient.lvec.x;
            actorRVec.z = actor->orient.uvec.x;
            pitch_target = dot_class_signed_result(&aimDir, &pitchDir, &actorRVec);
        } else {
            pitch_target = 0.0f;
        }

        diff = pitch_target - sub->headPyr.x;
        diff = (diff < -max_pitch) ? -max_pitch : ((diff > max_pitch) ? max_pitch : diff);

        {
            f32 val = headPYR.x + diff;
            if (val < (f32)sub->headPitchMin) {
                val = (f32)sub->headPitchMin;
            } else if (val > (f32)sub->headPitchMax) {
                val = (f32)sub->headPitchMax;
            }
            headPYR.x = val;
        }

        sithActor_SetHeadPYR(((SithThing *)pLocal->pOwner), &headPYR);
    }
}
/* --- member 19: sithAIMove_UpdateHeadTrackLookPos --- */


void sithAIMove_UpdateHeadTrackLookPos(void *pLocal) {
    SithVec3Padded lookPosVec;
    SithVec3Padded upVec;
    SithVec3Padded headPyrVec;
    SithVec3Padded lookDir;
    SithVec3Padded lookDirVec;
    SithVec3Padded orientCol1Vec;
    SithVec3Padded orientCol0Vec;
    SithVec3Padded actorRVec;
    u8 *obj;
    u8 *f104;
    f32 max_a, max_b;
    f32 da, db, d, a;

    obj = F5_PTR_LOAD(pLocal, u8);
    f104 = obj + 0x104;
    headPyrVec.x = ((SithThing *)(f104 - 0x104))->head_pyr_vec_x.x;
    headPyrVec.y = ((SithThing *)(f104 - 0x104))->head_pyr_vec_x.y;
    headPyrVec.z = ((SithThing *)(f104 - 0x104))->head_pyr_vec_x.z;
    lookPosVec.x = ((SithAIControlBlock *)pLocal)->lookPos.x;
    lookPosVec.y = ((SithAIControlBlock *)pLocal)->lookPos.y;
    lookPosVec.z = ((SithAIControlBlock *)pLocal)->lookPos.z;
    if (!(*(u32 *)&((SithThing *)obj)->flags2U.flags2 & SITH_AF_CANROTATEHEAD)) {
        return;
    }
    if (((SithThing *)obj)->flags2U.flags2 & SITH_AF_IMMOBILE) {
        return;
    }
    upVec.x = 0.0f;
    upVec.y = 0.0f;
    upVec.z = ((SithThing *)obj)->eyeOffset.z;
    math_scalar_util_5(&((SithThing *)obj)->orient, &upVec, &upVec);
    upVec.x += ((SithThing *)obj)->pos.x;
    upVec.y += ((SithThing *)obj)->pos.y;
    upVec.z += ((SithThing *)obj)->pos.z;
    orientCol1Vec.x = ((SithThing *)obj)->orient.rvec.z;
    orientCol1Vec.y = ((SithThing *)obj)->orient.lvec.z;
    orientCol1Vec.z = ((SithThing *)obj)->orient.uvec.z;
    orientCol0Vec.x = ((SithThing *)obj)->orient.rvec.y;
    orientCol0Vec.y = ((SithThing *)obj)->orient.lvec.y;
    orientCol0Vec.z = ((SithThing *)obj)->orient.uvec.y;
    lookDir.x = lookPosVec.x - upVec.x;
    lookDir.y = lookPosVec.y - upVec.y;
    lookDir.z = lookPosVec.z - upVec.z;
    vec3_normalize(&lookDir);
    {
        f32 dot = -(orientCol1Vec.x * (lookDir.x - def_plane_org_x.x) + orientCol1Vec.y * (lookDir.y - def_plane_org_x.y) + orientCol1Vec.z * (lookDir.z - def_plane_org_x.z));
        lookDirVec.x = lookDir.x + orientCol1Vec.x * dot;
        lookDirVec.y = lookDir.y + orientCol1Vec.y * dot;
        lookDirVec.z = lookDir.z + orientCol1Vec.z * dot;
    }
    vec3_normalize(&lookDirVec);
    {
        f32 rate = (f32)(((SithThing *)(f104 - 0x104))->headMaxVel);
        max_a = rate * frame_dt;
        max_b = rate * 0.5f * frame_dt;
    }
    {
        f32 raw = dot_class_signed_result(&orientCol0Vec, &lookDirVec, &orientCol1Vec) - ((SithThing *)(f104 - 0x104))->head_pyr_vec_x.y;
        if (raw < -max_a) {
            da = -max_a;
        } else if (raw > max_a) {
            da = max_a;
        } else {
            da = raw;
        }
    }
    {
        s16 lim = ((SithThing *)(f104 - 0x104))->headYawMax;
        f32 raw_y = headPyrVec.y + da;
        f32 y;
        if (raw_y < (f32)(-lim)) {
            y = (f32)(-lim);
        } else if (raw_y > (f32)lim) {
            y = (f32)lim;
        } else {
            y = raw_y;
        }
        headPyrVec.y = y;
    }
    d = 0.0f;
    if (orientCol0Vec.x * lookDirVec.x + orientCol0Vec.y * lookDirVec.y + orientCol0Vec.z * lookDirVec.z > d) {
        actorRVec.x = ((SithThing *)obj)->orient.rvec.x;
        actorRVec.y = ((SithThing *)obj)->orient.lvec.x;
        actorRVec.z = ((SithThing *)obj)->orient.uvec.x;
        d = dot_class_signed_result(&lookDirVec, &lookDir, &actorRVec);
    }
    {
        f32 raw = d - ((SithThing *)(f104 - 0x104))->head_pyr_vec_x.x;
        if (raw < -max_b) {
            db = -max_b;
        } else if (raw > max_b) {
            db = max_b;
        } else {
            db = raw;
        }
    }
    a = headPyrVec.x + db;
    if (a < (f32)(((SithThing *)(f104 - 0x104))->headPitchMin)) {
        a = (f32)(((SithThing *)(f104 - 0x104))->headPitchMin);
    } else if (a > (f32)(((SithThing *)(f104 - 0x104))->headPitchMax)) {
        a = (f32)(((SithThing *)(f104 - 0x104))->headPitchMax);
    }
    headPyrVec.x = a;
    sithActor_SetHeadPYR(F5_PTR_LOAD(pLocal, void), &headPyrVec);
    if (((da < 0.0f) ? (-da <= 0.5f) : (da <= 0.5f)) && ((db < 0.0f) ? (-db <= 0.5f) : (db <= 0.5f))) {
        ((SithAIControlBlock *)pLocal)->modeU.mode &= ~SITHAI_MODE_LOOKING;
    }
}
/* --- member 20: sithAIMove_AISetLookPos --- */
void sithAIMove_AISetLookPos(void *pLocal, rdVector3 *targetPos)
{
  rdVector3 eyePos;
  
  SithActorCombatState *pCurActorInfo;
  if (!(((SithAIControlBlock *)pLocal)->submodeU.submode_s & 1))
  {
    SithThing *obj = F5_PTR(SithThing, ((SithAIControlBlock *)pLocal)->pOwner);
    f32 len;
    s32 flags;
    u8 kind;
    eyePos.x = obj->pos.x;
    eyePos.y = obj->pos.y;
    eyePos.z = obj->pos.z;
    kind = obj->type;
    pCurActorInfo = &obj->flags2U.flags2;
    if ((kind == 2) || (kind == 0xA))
    {
      SithActorCombatState *pActorInfo = pCurActorInfo;
      eyePos.z += pActorInfo->owner_eye_pos_flt;
    }
    ((SithAIControlBlock *)pLocal)->goalLVec.x = targetPos->x - eyePos.x;
    ((SithAIControlBlock *)pLocal)->goalLVec.y = targetPos->y - eyePos.y;
    ((SithAIControlBlock *)pLocal)->goalLVec.z = targetPos->z - eyePos.z;
    len = vec3_normalize(&((SithAIControlBlock *)pLocal)->goalLVec);
    if (len < 0.001f)
    {
      ((SithAIControlBlock *)pLocal)->goalLVec.x = obj->orient.rvec.y;
      ((SithAIControlBlock *)pLocal)->goalLVec.y = obj->orient.lvec.y;
      ((SithAIControlBlock *)pLocal)->goalLVec.z = obj->orient.uvec.y;
      len = 0.0f;
    }
    ((SithAIControlBlock *)pLocal)->lookPos.x = targetPos->x;
    ((SithAIControlBlock *)pLocal)->lookPos.y = targetPos->y;
    ((SithAIControlBlock *)pLocal)->lookPos.z = targetPos->z;
    if (len > 0.0f)
    {
      ((SithAIControlBlock *)pLocal)->modeU.mode_s |= SITHAI_MODE_TURNING;
      ((SithAIControlBlock *)pLocal)->submodeU.submode_s |= SITHAI_SUBMODE_WAIT_ALIGN;
    }
    flags = ((SithAIControlBlock *)pLocal)->modeU.mode_s | SITHAI_MODE_LOOKING;
    ((SithAIControlBlock *)pLocal)->modeU.mode_s = flags;
    if (flags & 0x10000)
    {
      sithAI_EmitEvent(pLocal, 0x40000, 0);
    }
  }
}
/* --- member 21: sithAIMove_AISetLookThing --- */

void sithAIMove_AISetLookThing(void *pLocal, void *pLookThingPtr) {
    rdVector3 lookPosVec;
    
    rdVector3 lookOffsetVec;
    
    if (pLookThingPtr != NULL) {
        u8 kind = ((SithThing *)pLookThingPtr)->type;
        if (kind == 2 || kind == 0xA) {
            math_scalar_util_5(&((SithThing *)pLookThingPtr)->orient, &((SithThing *)pLookThingPtr)->eyeOffset, &lookOffsetVec);
            lookPosVec.x = ((SithThing *)pLookThingPtr)->pos.x + lookOffsetVec.x;
            lookPosVec.y = ((SithThing *)pLookThingPtr)->pos.y + lookOffsetVec.y;
            lookPosVec.z = ((SithThing *)pLookThingPtr)->pos.z + lookOffsetVec.z;
        } else {
            lookPosVec.x = ((SithThing *)pLookThingPtr)->pos.x;
            lookPosVec.y = ((SithThing *)pLookThingPtr)->pos.y;
            lookPosVec.z = ((SithThing *)pLookThingPtr)->pos.z;
        }
        sithAIMove_AISetLookPos(pLocal, &lookPosVec);
    }
}

/* --- member 22: sithAIMove_AIJump --- */
void sithAIMove_AIJump(void *pLocal, void *movePos, f32 jumpVel) {
    ((SithAIControlBlock *)pLocal)->movePos.x = ((rdVector3 *)movePos)->x;
    ((SithAIControlBlock *)pLocal)->movePos.y = ((rdVector3 *)movePos)->y;
    ((SithAIControlBlock *)pLocal)->movePos.z = ((rdVector3 *)movePos)->z;
    ((SithAIControlBlock *)pLocal)->moveSpeed = 2.0f;
    if (sithPuppet_PlayForceMoveMode((s32)((SithAIControlBlock *)pLocal)->pOwner, SITHPUPPETSUBMODE_JUMPUP, 0, 0.05f) < 0) {
        sithPlayerActions_ClimbMove((s32)((SithAIControlBlock *)pLocal)->pOwner, jumpVel, 0);
    }
    ((SithAIControlBlock *)pLocal)->msecPauseMoveUntil = (u32)(gate_thresh_f + 2000.0f);
    ((SithAIControlBlock *)pLocal)->modeU.mode_s |= SITHAI_MODE_MOVING;
}

/* --- member 23: sithAIMove_AIStop --- */

void sithAIMove_AIStop(void *aiControlPtrWord) {
    void *ownerThingPtrWord;

    sithAIMove_StopAIMovement(aiControlPtrWord);
    sithAIMove_ResetAILook(aiControlPtrWord);
    ownerThingPtrWord = F5_PTR(void, ((SithAIControlBlock *)aiControlPtrWord)->pOwner);
    ((SithAIControlBlock *)aiControlPtrWord)->movePos.x = ((SithThing *)ownerThingPtrWord)->pos.x;
    ((SithAIControlBlock *)aiControlPtrWord)->movePos.y = ((SithThing *)ownerThingPtrWord)->pos.y;
    ((SithAIControlBlock *)aiControlPtrWord)->movePos.z = ((SithThing *)ownerThingPtrWord)->pos.z;
    sithAI_EmitEvent(aiControlPtrWord, 0x80000, 0);
    sithAIMove_UpdateAIMove(F5_PTR(void, aiControlPtrWord));
}

/* --- member 24: sithAIMove_SetGoalReached --- */

void sithAIMove_SetGoalReached(SithAIControlBlock *pLocal) {
    s32 moveState;

    sithAI_EmitEvent(pLocal, 0x800, 0);
    if (pLocal->modeU.mode_s & SITHAI_MODE_BLOCK) {
        sithCog_ThingSendMessageEx(pLocal->pOwner, 0, SITHCOG_MSG_ARRIVED, 0, 0, 0, 0);
    }
    if (!(pLocal->submodeU.submode_s & 0x4000) && !(pLocal->modeU.mode_s & SITHAI_MODE_TRAVERSEWPNTS)) {
        sithAIMove_StopAIMovement(pLocal);
        switch (F5_PTR(SithThing, pLocal->pOwner)->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_ROLLING_LEFT:
        case SITHPLAYERMOVE_ROLLING_RIGHT:
        case SITHPLAYERMOVE_STRAFING_LEFT:
        case SITHPLAYERMOVE_STRAFING_RIGHT:
        case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
        case SITHPLAYERMOVE_STAND_TO_CRAWL:
        case SITHPLAYERMOVE_CRAWL_TO_STAND:
        case SITHPLAYERMOVE_WALK2STAND:
        case SITHPLAYERMOVE_STAND2WALK:
        case SITHPLAYERMOVE_RUN2STAND:
        case SITHPLAYERMOVE_STAND2RUN:
        case SITHPLAYERMOVE_WALK2RUN:
        case SITHPLAYERMOVE_RUN2WALK:
        case SITHPLAYERMOVE_SLIDEDOWNBACK:
        case SITHPLAYERMOVE_KNOCKEDOUT:
        case SITHPLAYERMOVE_RUNOVER:
            moveState = 1;
            break;
        case SITHPLAYERMOVE_MOUNTING_WALL:
        case SITHPLAYERMOVE_TURNING_LEFT_45_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_45_DEGREES:
        case SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES:
        case SITHPLAYERMOVE_TURNING_LEFT_135_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_135_DEGREES:
        case SITHPLAYERMOVE_TURNING_180_DEGREES:
            moveState = 2;
            break;
        default:
            moveState = 0;
            break;
        }
        if (moveState == 0) {
            sithAIMove_UpdateAIMove(pLocal);
        }
    }
}

/* --- member 25: sithAIMove_Unreachable --- */

void sithAIMove_Unreachable(SithAIControlBlock *ai) {
    if (ai->modeU.mode_s & SITHAI_MODE_BLOCK) {
        sithCog_ThingSendMessageEx(ai->pOwner, 0, SITHCOG_MSG_BLOCKED, 0, 0, 0, 0);
        return;
    }
    sithAIMove_StopAIMovement(ai);
    sithAI_EmitEvent(ai, 0x80000, 0);
    sithAIMove_UpdateAIMove(ai);
}

/* --- member 26: sithAIMove_StopAIMovement --- */
void sithAIMove_StopAIMovement(SithAIControlBlock *ai) {
    SithThing *owner;
    sithAIUtil_AIClearMode(ai, 1);
    sithAIUtil_AIClearMode(ai, 0x04000000);
    if (ai->submodeU.submode_s & SITHAI_SUBMODE_CONTINUOUSMOTION) {
        ai->modeU.mode_s |= SITHAI_MODE_MOVING;
    } else {
        f32 z = 0.0f;
        sithSoundClass_StopMode(ai->pOwner, SITHSOUNDCLASS_MOVING);
        owner = F5_PTR(SithThing, ai->pOwner);
        owner->physVelZ = z;
        owner->physVelY = z;
        owner->physVelX = z;
    }
}

/* --- member 27: sithAIMove_ResetAILook --- */

void sithAIMove_ResetAILook(void *aiControlPtrWord) {
    void *ownerThingPtrWord;

    sithActor_SetHeadPYR(F5_PTR(void, ((SithAIControlBlock *)aiControlPtrWord)->pOwner), ((s32)&rdroid_zeroVector3));
    ownerThingPtrWord = F5_PTR(void, ((SithAIControlBlock *)aiControlPtrWord)->pOwner);
    ((SithAIControlBlock *)aiControlPtrWord)->goalLVec.x = ((SithThing *)ownerThingPtrWord)->orient.rvec.y;
    ((SithAIControlBlock *)aiControlPtrWord)->goalLVec.y = ((SithThing *)ownerThingPtrWord)->orient.lvec.y;
    ((SithAIControlBlock *)aiControlPtrWord)->goalLVec.z = ((SithThing *)ownerThingPtrWord)->orient.uvec.y;
    sithAIUtil_AIClearMode(aiControlPtrWord, 8);
}

/* --- member 28: sithAIMove_AISetMoveTargetPos --- */
s32 sithAIMove_AISetMoveTargetPos(void *aiControlPtrWord, s32 moveTargetPosPtrWord, f32 moveSpeedFloat) {
    if (aiControlPtrWord == 0) {
        return 0;
    }
    ((SithAIControlBlock *)aiControlPtrWord)->submodeU.submode_s &= ~1;
    if (sithAIMove_AISetMovePos(aiControlPtrWord, F5_PTR(void, moveTargetPosPtrWord), moveSpeedFloat) != 0) {
        ((SithAIControlBlock *)aiControlPtrWord)->submodeU.submode_s |= 1;
        return 1;
    }
    return 0;
}
