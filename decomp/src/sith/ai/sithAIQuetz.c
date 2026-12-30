/* MATCHING TIER-1 GROUP TU (9 fns): sithAIMove_GetQuetzStrikeAngles + sithAIMove_UpdateQuetzStrike + sithAIMove_StartQuetzAnim3 + sithAIMove_StartQuetzAnim5 + sithThing_UpdateQuetzUserBlock + sithAIMove_StartQuetzStrike + sithAIMove_UpdateQuetzTail + sithAIMove_UpdateMardukTail + sithAIMove_StartQuetzAnim2
   union 0x41039250..0x4103a99c (5964 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_ai_types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"
#include "f5_ovl_types.h"
#include "types.h"

/* --- member 0 (head): sithAIMove_GetQuetzStrikeAngles --- */


extern rdVector3 def_plane_org_x;
extern void math_scalar_util_5();
extern f32 vec3_normalize(void *v);
extern f32 dot_class_signed_result();

extern void active_chain_node_record_table_build();
extern void aux88_attach_table_lazy_alloc();
extern f32 math_scalar_util_2(SithVec3Padded *dst, F5Vec3f *src);
extern void build_orient_basis_matrix_from_dir_vec(void *mtx, SithVec3Padded *dir);
extern void rs3d_forward_then_zero_trio(void *mtx, F5Vec3f *rot);
extern void math_scalar_util_3(void *a, void *b, void *out);
extern void c_memcpy(void *dst, void *src, s32 size);
extern u32 sithCollision_FindSectorAtThing(s32 arg0, F5Vec3f *p0, SithVec3Padded *p1, f32 arg3);
extern void sithThing_SetSector(SithThing *node, s32 arg1, s32 arg2);
extern f32 sithCollision_MoveThing(SithThing *node, SithVec3Padded *dir, f32 dist, s32 flags);
extern f32 __cosf(f32 arg0);
extern f32 def_plane_nrm_x;
extern f32 sithThing_quetzMinTurnDot;
extern u8 sithThing_bQuetzTurnFlipped;
extern F5Ptr32 g_sithAIQuetz_curChainSeg;
extern F5Ptr32 sithThing_prevQuetzAttachInfo;
extern f32 sithTime_invDeltaSeconds;
extern f32 stdMath_NormalizeAngle(f32 arg0);
extern s32 sithThing_GetThingJointIndex(SithThing *, s32);
extern f32 frame_dt;

void sithAIMove_GetQuetzStrikeAngles(SithAIControlBlock *pLocal, f32 *pYaw, f32 *pPitch, f32 *pHeadYaw, f32 *pHeadPitch) {
    SithThing *p17;
    SithThing *p18;
    SithVec3Padded targetEye;
    SithVec3Padded ownerEye;
    SithVec3Padded dir;
    SithVec3Padded vD0;
    SithVec3Padded ownerRVec;
    SithVec3Padded lookDir;
    f32 dot;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 clamped;
    f32 t;

    p17 = F5_PTR(SithThing, pLocal->pOwner);
    ownerEye.x = p17->pos.x;
    ownerEye.y = p17->pos.y;
    ownerEye.z = p17->pos.z;
    ownerEye.z += p17->eyeOffset.z;
    p18 = F5_PTR(SithThing, pLocal->pTargetThing);
#ifdef PC_PORT
    /* On N64 a NULL target thing silently reads RDRAM physical 0; on x86-64 it faults. */
    if (p18 == NULL) {
        return;
    }
#endif
    math_scalar_util_5((u8 *)&((SithThing *)p18)->orient.rvec.x, (u8 *)&((SithThing *)p18)->eyeOffset.x, &targetEye);
    targetEye.x += p18->pos.x;
    targetEye.y += p18->pos.y;
    targetEye.z += p18->pos.z;
    if ((p18->flags3U.flags3 & SITH_PF_CROUCHING) != 0) {
        targetEye.z -= 0.1f;
    }
    dir.x = targetEye.x - ownerEye.x;
    dir.y = targetEye.y - ownerEye.y;
    dir.z = targetEye.z - ownerEye.z;
    vec3_normalize(&dir);

    ownerRVec.x = p17->orient.rvec.z;
    ownerRVec.y = p17->orient.lvec.z;
    ownerRVec.z = p17->orient.uvec.z;
    dot = -(ownerRVec.x * (dir.x - def_plane_org_x.x) + ownerRVec.y * (dir.y - def_plane_org_x.y) + ownerRVec.z * (dir.z - def_plane_org_x.z));
    vD0.x = dir.x + ownerRVec.x * dot;
    vD0.y = dir.y + ownerRVec.y * dot;
    vD0.z = dir.z + ownerRVec.z * dot;
    vec3_normalize(&vD0);

    lookDir.x = p17->orient.rvec.y;
    lookDir.y = p17->orient.lvec.y;
    lookDir.z = p17->orient.uvec.y;
    {
        f32 res = dot_class_signed_result(&lookDir, &vD0, &ownerRVec);
        SithJointEntry *joints = F5_PTR(SithJointEntry, p17->quetz_v1_or_vec3_array_ptr);
        *pYaw = res;
        *pHeadYaw = -joints[2].yaw;
    }

    dx = p17->pos.x - p18->pos.x;
    dy = p17->pos.y - p18->pos.y;
    dist = sqrtf(dx * dx + dy * dy);
    if (dist < 0.3f) {
        clamped = 0.3f;
    } else if (dist > 0.5f) {
        clamped = 0.5f;
    } else {
        clamped = dist;
    }
    t = clamped - 0.3f;
    {
        SithJointEntry *joints2 = F5_PTR(SithJointEntry, p17->quetz_v1_or_vec3_array_ptr);
        *pPitch = t * -225.00001525878906f + -15.0f;
        *pHeadPitch = (t * 300.0000305175781f + 0.0f) - joints2[2].pitch;
    }
}
/* --- member 1: sithAIMove_UpdateQuetzStrike --- */

void sithAIMove_UpdateQuetzStrike(SithAIControlBlock *pLocal, f32 deltaTimeFloat) {
    SithThing *pThing = F5_PTR(SithThing, pLocal->pOwner);
    SithQuetzStrike *pStrike;
    s32 idx;
    SithQuetzSnapShot *pSnapShot;
    f32 remainder;
    f32 angle, pitchAngle, headYaw, angleHeadPitch;

    active_chain_node_record_table_build(pThing);
    pStrike = &F5_PTR(SithQuetzUserBlock, pThing->pUserBlock)->strike;
    if (pStrike->mode != 1) {
        return;
    }

    aux88_attach_table_lazy_alloc(&pThing->aux88U.aux88b);
    idx = pStrike->snapShot;
    pSnapShot = &pStrike->aSnapShots[idx];
    remainder = pSnapShot->time - pStrike->curTime;

    if (idx == 1) {
        sithAIMove_GetQuetzStrikeAngles(pLocal, &angle, &pitchAngle, &headYaw, &angleHeadPitch);
        pStrike->aSnapShots[1].angle1 = 20.0f;
        pStrike->aSnapShots[1].angle2 = angle * 0.5f;
        pStrike->aSnapShots[1].angle3 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].pitch - 20.0f;
        pStrike->aSnapShots[1].angle4 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].yaw + headYaw * 0.5f;
        pStrike->aSnapShots[1].angle5 = pStrike->aSnapShots[0].angle5;
    } else if (idx == 2) {
        sithAIMove_GetQuetzStrikeAngles(pLocal, &angle, &pitchAngle, &headYaw, &angleHeadPitch);
        pStrike->aSnapShots[2].angle1 = pitchAngle * 0.9f;
        pStrike->aSnapShots[2].angle2 = angle * 0.9f;
        pStrike->aSnapShots[2].angle3 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].pitch + angleHeadPitch * 0.9f;
        pStrike->aSnapShots[2].angle4 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].yaw + headYaw * 0.9f;
        pStrike->aSnapShots[2].angle5 = -30.0f;
    } else if (idx == 3) {
        sithAIMove_GetQuetzStrikeAngles(pLocal, &angle, &pitchAngle, &headYaw, &angleHeadPitch);
        pStrike->aSnapShots[3].angle1 = pitchAngle;
        pStrike->aSnapShots[3].angle2 = angle;
        pStrike->aSnapShots[3].angle3 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].pitch + angleHeadPitch;
        pStrike->aSnapShots[3].angle4 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].yaw + headYaw;
        pStrike->aSnapShots[3].angle5 = 20.0f;
    } else if (idx == 4) {
        sithAIMove_GetQuetzStrikeAngles(pLocal, &angle, &pitchAngle, &headYaw, &angleHeadPitch);
        pStrike->aSnapShots[4].angle1 = 10.0f;
        pStrike->aSnapShots[4].angle2 = angle * 0.4f;
        pStrike->aSnapShots[4].angle3 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].pitch - 10.0f;
        pStrike->aSnapShots[4].angle4 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].yaw + headYaw * 0.4f;
        pStrike->aSnapShots[4].angle5 = pStrike->aSnapShots[0].angle5;
    } else if (idx == pStrike->numSnapShots - 1) {
        pSnapShot->angle3 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].pitch;
        pSnapShot->angle4 = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].yaw;
    }

    if (deltaTimeFloat <= remainder) {
        SithQuetzSnapShot *pPrevSnapShot = &pStrike->aSnapShots[pStrike->snapShot - 1];
        f32 length;
        f32 ratio;
        pStrike->curTime += deltaTimeFloat;
        length = pSnapShot->time - pPrevSnapShot->time;
        ratio = (pStrike->curTime - pPrevSnapShot->time) / length;
        if (ratio < 0.0f) {
            ratio = 0.0f;
        } else if (ratio > 1.0f) {
            ratio = 1.0f;
        }
        F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[1].pitch = pPrevSnapShot->angle1 + ratio * (pSnapShot->angle1 - pPrevSnapShot->angle1);
        F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[1].yaw = pPrevSnapShot->angle2 + ratio * (pSnapShot->angle2 - pPrevSnapShot->angle2);
        F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].pitch = pPrevSnapShot->angle3 + ratio * (pSnapShot->angle3 - pPrevSnapShot->angle3);
        F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[2].yaw = pPrevSnapShot->angle4 + ratio * (pSnapShot->angle4 - pPrevSnapShot->angle4);
        F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr)[28].pitch = pPrevSnapShot->angle5 + ratio * (pSnapShot->angle5 - pPrevSnapShot->angle5);
    } else {
        SithJointEntry *pos = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr);
        pStrike->curTime = pSnapShot->time;
        pos[1].pitch = pSnapShot->angle1;
        pos[1].yaw = pSnapShot->angle2;
        pos[2].pitch = pSnapShot->angle3;
        pos[2].yaw = pSnapShot->angle4;
        pos[28].pitch = pSnapShot->angle5;
        if (++pStrike->snapShot == pStrike->numSnapShots) {
            pStrike->mode = 0;
        } else {
            sithAIMove_UpdateQuetzStrike(pLocal, deltaTimeFloat - remainder);
        }
    }
}
/* --- member 2: sithAIMove_StartQuetzAnim3 --- */


void sithAIMove_StartQuetzAnim3(F5_PTR_CELL(SithThing) *ctx_pp) {
    SithThing *cfg = F5_PTR_LOAD(ctx_pp, SithThing);
    SithQuetzUserBlock *dst;
    SithQuetzStrike *pStrike;
    SithJointEntry *src;

    active_chain_node_record_table_build(cfg);
    aux88_attach_table_lazy_alloc(&cfg->aux88U.aux88b);
    dst = ((SithQuetzUserBlock *)cfg->pUserBlock);
    src = F5_PTR(SithJointEntry, cfg->quetz_v1_or_vec3_array_ptr);
    pStrike = &dst->strike;

    pStrike->curTime = 0.0f;
    pStrike->aSnapShots[0].time = 0.0f;
    pStrike->aSnapShots[0].angle1 = src[1].pitch;
    pStrike->aSnapShots[0].angle2 = src[1].yaw;
    pStrike->aSnapShots[0].angle3 = src[2].pitch;
    pStrike->aSnapShots[0].angle4 = src[2].yaw;
    pStrike->aSnapShots[0].angle5 = src[28].pitch;
    *(f32 *)&pStrike->snapShot = 0.0f;

    pStrike->aSnapShots[1].time = 0.1f;
    pStrike->aSnapShots[1].angle1 = -10.0f;
    pStrike->aSnapShots[1].angle2 = 0.0f;
    pStrike->aSnapShots[1].angle3 = 50.0f;
    pStrike->aSnapShots[1].angle4 = 0.0f;
    pStrike->aSnapShots[1].angle5 = -40.0f;

    pStrike->aSnapShots[2].time = 0.3f;
    pStrike->aSnapShots[2].angle1 = -15.0f;
    pStrike->aSnapShots[2].angle2 = 30.0f;
    pStrike->aSnapShots[2].angle3 = 60.0f;
    pStrike->aSnapShots[2].angle4 = 50.0f;
    pStrike->aSnapShots[2].angle5 = -60.0f;

    pStrike->aSnapShots[3].time = 0.6f;
    pStrike->aSnapShots[3].angle1 = -12.0f;
    pStrike->aSnapShots[3].angle2 = -30.0f;
    pStrike->aSnapShots[3].angle3 = 55.0f;
    pStrike->aSnapShots[3].angle4 = -50.0f;
    pStrike->aSnapShots[3].angle5 = -50.0f;

    pStrike->aSnapShots[4].time = 0.9f;
    pStrike->aSnapShots[4].angle1 = -15.0f;
    pStrike->aSnapShots[4].angle2 = 30.0f;
    pStrike->aSnapShots[4].angle3 = 60.0f;
    pStrike->aSnapShots[4].angle4 = 50.0f;
    pStrike->aSnapShots[4].angle5 = -35.0f;

    pStrike->aSnapShots[5].time = 1.2f;
    pStrike->aSnapShots[5].angle1 = -12.0f;
    pStrike->aSnapShots[5].angle2 = -30.0f;
    pStrike->aSnapShots[5].angle3 = 55.0f;
    pStrike->aSnapShots[5].angle4 = -50.0f;
    pStrike->aSnapShots[5].angle5 = -50.0f;

    pStrike->aSnapShots[6].time = 1.5f;
    pStrike->aSnapShots[6].angle1 = -15.0f;
    pStrike->aSnapShots[6].angle2 = 30.0f;
    pStrike->aSnapShots[6].angle3 = 60.0f;
    pStrike->aSnapShots[6].angle4 = 50.0f;
    pStrike->aSnapShots[6].angle5 = -60.0f;

    pStrike->aSnapShots[7].time = 1.8f;
    pStrike->aSnapShots[7].angle1 = -12.0f;
    pStrike->aSnapShots[7].angle2 = -30.0f;
    pStrike->aSnapShots[7].angle3 = 55.0f;
    pStrike->aSnapShots[7].angle4 = -50.0f;
    pStrike->aSnapShots[7].angle5 = -50.0f;

    pStrike->aSnapShots[8].time = 2.1f;
    pStrike->aSnapShots[8].angle1 = -15.0f;
    pStrike->aSnapShots[8].angle2 = 30.0f;
    pStrike->aSnapShots[8].angle3 = 60.0f;
    pStrike->aSnapShots[8].angle4 = 50.0f;
    pStrike->aSnapShots[8].angle5 = -35.0f;

    pStrike->aSnapShots[9].time = 2.4f;
    pStrike->aSnapShots[9].angle1 = -12.0f;
    pStrike->aSnapShots[9].angle2 = -30.0f;
    pStrike->aSnapShots[9].angle3 = 55.0f;
    pStrike->aSnapShots[9].angle4 = -50.0f;
    pStrike->aSnapShots[9].angle5 = -50.0f;

    pStrike->aSnapShots[10].time = 2.7f;
    pStrike->aSnapShots[10].angle1 = -15.0f;
    pStrike->aSnapShots[10].angle2 = 30.0f;
    pStrike->aSnapShots[10].angle3 = 60.0f;
    pStrike->aSnapShots[10].angle4 = 50.0f;
    pStrike->aSnapShots[10].angle5 = -60.0f;

    pStrike->aSnapShots[11].time = 3.0f;
    pStrike->aSnapShots[11].angle1 = -12.0f;
    pStrike->aSnapShots[11].angle2 = -30.0f;
    pStrike->aSnapShots[11].angle3 = 55.0f;
    pStrike->aSnapShots[11].angle4 = -50.0f;
    pStrike->aSnapShots[11].angle5 = -50.0f;

    pStrike->aSnapShots[12].time = 3.3f;
    pStrike->aSnapShots[12].angle1 = -10.0f;
    pStrike->aSnapShots[12].angle2 = 0.0f;
    pStrike->aSnapShots[12].angle3 = 20.0f;
    pStrike->aSnapShots[12].angle4 = 0.0f;
    pStrike->aSnapShots[12].angle5 = -15.0f;

    pStrike->aSnapShots[13].time = 3.7f;
    pStrike->aSnapShots[13].angle1 = 0.0f;
    pStrike->aSnapShots[13].angle2 = 0.0f;
    pStrike->aSnapShots[13].angle3 = 5.0f;
    pStrike->aSnapShots[13].angle4 = 0.0f;
    pStrike->aSnapShots[13].angle5 = -10.0f;

    pStrike->aSnapShots[14].time = 5.0f;
    pStrike->aSnapShots[14].angle1 = src[1].pitch;
    pStrike->aSnapShots[14].angle2 = src[1].yaw;
    pStrike->aSnapShots[14].angle3 = src[2].pitch;
    pStrike->aSnapShots[14].angle4 = src[2].yaw;
    dst->strike.mode = 3;
    pStrike->numSnapShots = 0xF;
    pStrike->aSnapShots[14].angle5 = src[28].pitch;
}
/* --- member 3: sithAIMove_StartQuetzAnim5 --- */
/* MATCHING TIER-1 C FUNCTION: sithAIMove_StartQuetzAnim5 @ 0x41039bbc (576 B, profile=gcc295_fpfix_o2_r4k_asn64) */


void sithAIMove_StartQuetzAnim5(F5_PTR_CELL(SithThing) *ctx_pp) {
    SithThing *cfg = F5_PTR_LOAD(ctx_pp, SithThing);
    SithQuetzUserBlock *dst;
    SithQuetzStrike *pStrike;
    SithJointEntry *src;

    active_chain_node_record_table_build(cfg);
    aux88_attach_table_lazy_alloc(&cfg->aux88U.aux88b);
    dst = ((SithQuetzUserBlock *)cfg->pUserBlock);
    src = F5_PTR(SithJointEntry, cfg->quetz_v1_or_vec3_array_ptr);
    pStrike = &dst->strike;

    pStrike->curTime = 0.0f;
    pStrike->aSnapShots[0].time = 0.0f;
    pStrike->aSnapShots[0].angle1 = src[1].pitch;
    pStrike->aSnapShots[0].angle2 = src[1].yaw;
    pStrike->aSnapShots[0].angle3 = src[2].pitch;
    pStrike->aSnapShots[0].angle4 = src[2].yaw;
    pStrike->aSnapShots[0].angle5 = src[28].pitch;
    *(f32 *)&pStrike->snapShot = 0.0f;

    pStrike->aSnapShots[1].time = 0.1f;
    pStrike->aSnapShots[1].angle1 = -10.0f;
    pStrike->aSnapShots[1].angle2 = 0.0f;
    pStrike->aSnapShots[1].angle3 = 50.0f;
    pStrike->aSnapShots[1].angle4 = 0.0f;
    pStrike->aSnapShots[1].angle5 = -40.0f;

    pStrike->aSnapShots[2].time = 0.3f;
    pStrike->aSnapShots[2].angle1 = -15.0f;
    pStrike->aSnapShots[2].angle2 = 30.0f;
    pStrike->aSnapShots[2].angle3 = 60.0f;
    pStrike->aSnapShots[2].angle4 = 50.0f;
    pStrike->aSnapShots[2].angle5 = -60.0f;

    pStrike->aSnapShots[3].time = 0.6f;
    pStrike->aSnapShots[3].angle1 = -12.0f;
    pStrike->aSnapShots[3].angle2 = -30.0f;
    pStrike->aSnapShots[3].angle3 = 55.0f;
    pStrike->aSnapShots[3].angle4 = -50.0f;
    pStrike->aSnapShots[3].angle5 = -50.0f;

    pStrike->aSnapShots[4].time = 0.9f;
    pStrike->aSnapShots[4].angle1 = -15.0f;
    pStrike->aSnapShots[4].angle2 = 30.0f;
    pStrike->aSnapShots[4].angle3 = 60.0f;
    pStrike->aSnapShots[4].angle4 = 50.0f;
    pStrike->aSnapShots[4].angle5 = -35.0f;

    pStrike->aSnapShots[5].time = 1.2f;
    pStrike->aSnapShots[5].angle1 = -12.0f;
    pStrike->aSnapShots[5].angle2 = -30.0f;
    pStrike->aSnapShots[5].angle3 = 55.0f;
    pStrike->aSnapShots[5].angle4 = -50.0f;
    pStrike->aSnapShots[5].angle5 = -50.0f;

    pStrike->aSnapShots[6].time = 1.5f;
    pStrike->aSnapShots[6].angle1 = -15.0f;
    pStrike->aSnapShots[6].angle2 = 30.0f;
    pStrike->aSnapShots[6].angle3 = 60.0f;
    pStrike->aSnapShots[6].angle4 = 50.0f;
    pStrike->aSnapShots[6].angle5 = -60.0f;

    pStrike->aSnapShots[7].time = 1.8f;
    pStrike->aSnapShots[7].angle1 = -12.0f;
    pStrike->aSnapShots[7].angle2 = -30.0f;
    pStrike->aSnapShots[7].angle3 = 55.0f;
    pStrike->aSnapShots[7].angle4 = -50.0f;
    pStrike->aSnapShots[7].angle5 = -50.0f;

    pStrike->aSnapShots[8].time = 2.1f;
    pStrike->aSnapShots[8].angle1 = -15.0f;
    pStrike->aSnapShots[8].angle2 = 30.0f;
    pStrike->aSnapShots[8].angle3 = 60.0f;
    pStrike->aSnapShots[8].angle4 = 50.0f;
    pStrike->aSnapShots[8].angle5 = -35.0f;

    pStrike->aSnapShots[9].time = 3.0f;
    pStrike->aSnapShots[9].angle1 = src[1].pitch;
    pStrike->aSnapShots[9].angle2 = src[1].yaw;
    { f32 t18 = src[2].pitch;
    dst->strike.mode = 5;
    pStrike->aSnapShots[9].angle3 = t18;
}
    pStrike->aSnapShots[9].angle4 = src[2].yaw;
    pStrike->numSnapShots = 10;
    pStrike->aSnapShots[9].angle5 = src[28].pitch;
}
/* --- member 4: sithThing_UpdateQuetzUserBlock --- */


#define SIGN_F(x) (((x) < 0.0f) ? -1.0f : 1.0f)
#define FABS_F(x) (((x) < 0.0f) ? -(x) : (x))

void sithThing_UpdateQuetzUserBlock(SithThing *pChainNode) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    SithVec3Padded vD0;
    SithVec3Padded vecBuf3;
    SithVec3Padded vecBuf4;
    SithVec3Padded vecBuf5;
    u8 mtx1D0[0x40];
    SithVec3Padded vecBuf6;
    SithVec3Padded vecBuf7;
    u8 mtx290[0x40];
    SithVec3Padded v2D0;
    SithVec3Padded vecBuf8;
    SithVec3Padded vecBuf9;
    f32 step_dist;
    s32 flip_flag;
    s32 same_sign;
    u32 node_count;
    f32 sum_ang;
    f32 first_ang;
    f32 dot;
    SithThing *cur;
    SithThing *prev;

    active_chain_node_record_table_build(pChainNode);
    math_scalar_util_2(&vecBuf5, ((rdVector3 *)&pChainNode->physVelX));

    vecBuf7.x = pChainNode->orient.rvec.y;
    vecBuf7.y = pChainNode->orient.lvec.y;
    vecBuf7.z = pChainNode->orient.uvec.y;
    dot = (vecBuf7.x * vecBuf5.x) + (vecBuf7.y * vecBuf5.y) + (vecBuf7.z * vecBuf5.z);
    sum_ang = 0.0f;
    first_ang = 0.0f;
    same_sign = 0;
    if (dot < 0.0f) {
        dot = 0.0f;
    } else if (dot > 1.0f) {
        dot = 1.0f;
    }

    node_count = 0;
    flip_flag = 0;
    cur = F5_PTR(SithThing, pChainNode->pAttachedThing);
    prev = pChainNode;
    sithThing_prevQuetzAttachInfo = 0;
    g_sithAIQuetz_curChainSeg = (F5Ptr32)(u32)&((SithQuetzUserBlock *)pChainNode->pUserBlock)->aAttachInfos[0];
    step_dist = dot * pChainNode->distance_moved;

    while (cur != NULL) {
        if ((cur->attachFlags) & SITH_ATTACH_TAIL) {
            f32 rem = ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->remainingLen - step_dist;
            f32 ratio = rem / ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->segTotalLength;
            f32 t;
            f32 inv_t;
            f32 move_len;

            ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->remainingLen = rem;
            if (ratio < 0.0f) {
                t = 0.0f;
            } else if (ratio > 1.0f) {
                t = 1.0f;
            } else {
                t = ratio;
            }

            vecBuf0.x = 0.0f;
            vecBuf0.y = ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->v_y;
            vecBuf0.z = 0.0f;
            math_scalar_util_5(&prev->orient.rvec.x, &vecBuf0, &vecBuf1);
            vecBuf1.z += ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->attachOffsetZ;

            vecBuf4.x = ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach.x * t;
            vecBuf4.y = ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach.y * t;
            vecBuf4.z = ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach.z * t;
            inv_t = 1.0f - t;
            vecBuf4.x += ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection.x * inv_t;
            vecBuf4.y += ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection.y * inv_t;
            vecBuf4.z += ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection.z * inv_t;
            vec3_normalize(&vecBuf4);

            build_orient_basis_matrix_from_dir_vec(mtx1D0, &vecBuf4);
            rs3d_forward_then_zero_trio(mtx290, &((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->attachRotPYR);
            math_scalar_util_3(mtx1D0, mtx290, mtx1D0);
            c_memcpy(&cur->orient.rvec.x, mtx1D0, 0x30);

            vecBuf0.x = 0.0f;
            vecBuf0.y = ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->nextAttachOffsetY;
            vecBuf0.z = 0.0f;
            math_scalar_util_5(&cur->orient.rvec.x, &vecBuf0, &vecBuf2);

            vecBuf3.x = vecBuf1.x + vecBuf2.x;
            vecBuf3.y = vecBuf1.y + vecBuf2.y;
            vecBuf3.z = vecBuf1.z + vecBuf2.z;
            vecBuf3.x += prev->pos.x;
            vecBuf3.y += prev->pos.y;
            vecBuf3.z += prev->pos.z;

            vD0.x = vecBuf3.x - cur->pos.x;
            vD0.y = vecBuf3.y - cur->pos.y;
            vD0.z = vecBuf3.z - cur->pos.z;
            cur->physVelX = vD0.x * sithTime_invDeltaSeconds;
            cur->physVelY = vD0.y * sithTime_invDeltaSeconds;
            cur->physVelZ = vD0.z * sithTime_invDeltaSeconds;
            cur->physDispX = vD0.x;
            cur->physDispY = vD0.y;
            cur->v_d_z = vD0.z;
            cur->moveDir.x = vD0.x;
            cur->moveDir.y = vD0.y;
            cur->moveDir.z = vD0.z;

            move_len = vec3_normalize(&vD0);
            if (move_len != 0.0f) {
                s32 hit;
                vecBuf6.x = cur->orient.rvec.z;
                vecBuf6.y = cur->orient.lvec.z;
                vecBuf6.z = cur->orient.uvec.z;

                v2D0.x = cur->pos.x + (vecBuf6.x * ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->v2_d_x);
                v2D0.y = cur->pos.y + (vecBuf6.y * ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->v2_d_x);
                v2D0.z = cur->pos.z + (vecBuf6.z * ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->v2_d_x);
                hit = sithCollision_FindSectorAtThing((*(s32 *)&cur->inSector.sectorIndex), ((rdVector3 *)&cur->pos), &v2D0, 0.0f);
                cur->pos.x = v2D0.x;
                cur->pos.y = v2D0.y;
                cur->pos.z = v2D0.z;
                sithThing_SetSector(cur, hit, 1);

                sithCollision_MoveThing(cur, &vD0, move_len, 4);

                v2D0.x = cur->pos.x + (vecBuf6.x * -((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->v2_d_x);
                v2D0.y = cur->pos.y + (vecBuf6.y * -((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->v2_d_x);
                v2D0.z = cur->pos.z + (vecBuf6.z * -((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->v2_d_x);
                hit = sithCollision_FindSectorAtThing((*(s32 *)&cur->inSector.sectorIndex), ((rdVector3 *)&cur->pos), &v2D0, 0.0f);
                cur->pos.x = v2D0.x;
                cur->pos.y = v2D0.y;
                cur->pos.z = v2D0.z;
                sithThing_SetSector(cur, hit, 1);
            }

            if (t <= sithThing_quetzMinTurnDot || (sithThing_prevQuetzAttachInfo == 0 && ((SithQuetzUserBlock *)pChainNode->pUserBlock)->bNeedReset != 0) || flip_flag != 0) {
                f32 ang_old;
                f32 ang_new;

                ((SithQuetzUserBlock *)pChainNode->pUserBlock)->bNeedReset = 0;
                ang_old = dot_class_signed_result(&((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection, &((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach, &def_plane_nrm_x);
                ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection.x = prev->orient.rvec.y;
                ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection.y = prev->orient.lvec.y;
                ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection.z = 0.0f;
                vec3_normalize(&((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection);
                ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach.x = cur->orient.rvec.y;
                ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach.y = cur->orient.lvec.y;
                ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach.z = 0.0f;
                vec3_normalize(&((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach);
                ang_new = dot_class_signed_result(&((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirection, &((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->vecDirectionNextAttach, &def_plane_nrm_x);

                if (SIGN_F(ang_old) != SIGN_F(ang_new)) {
                    flip_flag = 1;
                } else {
                    flip_flag = 0;
                }

                if (sithThing_prevQuetzAttachInfo != 0) {
                    f32 c = __cosf(((SithQuetzAttachInfo *)sithThing_prevQuetzAttachInfo)->attachRotPYR.x * F5_DEG2RAD_F);
                    ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->segTotalLength = FABS_F(((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->nextAttachOffsetY) * c;
                } else {
                    ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->segTotalLength = FABS_F(((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->v_y);
                }
                {
                    f32 c = __cosf(((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->attachRotPYR.x * F5_DEG2RAD_F);
                    ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->segTotalLength += FABS_F(((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->nextAttachOffsetY) * c;
                }
                if (sithThing_bQuetzTurnFlipped != 0) {
                    ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->segTotalLength *= ((f32)node_count * 0.07f) + 1.0f;
                }
                ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->remainingLen = ((SithQuetzAttachInfo *)g_sithAIQuetz_curChainSeg)->segTotalLength;
            }

            vecBuf8.x = prev->orient.rvec.y;
            vecBuf8.y = prev->orient.lvec.y;
            vecBuf8.z = 0.0f;
            vec3_normalize(&vecBuf8);

            vecBuf9.x = cur->orient.rvec.y;
            vecBuf9.y = cur->orient.lvec.y;
            vecBuf9.z = 0.0f;
            vec3_normalize(&vecBuf9);

            if (sithThing_prevQuetzAttachInfo == 0) {
                sum_ang = dot_class_signed_result(&vecBuf8, &vecBuf9, &def_plane_nrm_x);
                first_ang = sum_ang;
                same_sign = 1;
            } else {
                f32 ang = dot_class_signed_result(&vecBuf8, &vecBuf9, &def_plane_nrm_x);
                sum_ang += ang;
                if (SIGN_F(first_ang) != SIGN_F(ang)) {
                    same_sign = 0;
                }
            }

            prev = cur;
            node_count++;
            sithThing_prevQuetzAttachInfo = g_sithAIQuetz_curChainSeg;
            g_sithAIQuetz_curChainSeg = (F5Ptr32)((u32)g_sithAIQuetz_curChainSeg + sizeof(SithQuetzAttachInfo));
        }
        cur = F5_PTR(SithThing, cur->pNextAttachedThing);
    }

    sithThing_bQuetzTurnFlipped = 0;
    if (same_sign != 0) {
        u32 cnt = ((SithQuetzUserBlock *)pChainNode->pUserBlock)->numAttachInfos;
        f32 avg = sum_ang / (f32)cnt;
        if ((sum_ang / (f32)cnt) < 0.0f) {
            avg = -avg;
        }
        if (avg > 25.0f) {
            sithThing_bQuetzTurnFlipped = 1;
        }
    }
}
/* --- member 5: sithAIMove_StartQuetzStrike --- */


void sithAIMove_StartQuetzStrike(F5_PTR_CELL(SithThing) *ppAiCtrlBlock)
{
  s32 strikeAngleOutVal;
  s32 strikePitchOutVal;
  s32 headYawOutVal;
  s32 neckPitchOutVal;
  SithThing *ownerThingBlockPtr;
  SithQuetzUserBlock *quetzStrikePtr;
  SithQuetzStrike *strikeAnimBlockPtr;
  SithJointEntry *targetThingQuetzPtr;
  ownerThingBlockPtr = F5_PTR_LOAD(ppAiCtrlBlock, SithThing);
  active_chain_node_record_table_build(ownerThingBlockPtr);
  aux88_attach_table_lazy_alloc((u8 *)&((SithThing *)ownerThingBlockPtr)->aux88U.aux88);
  quetzStrikePtr = (SithQuetzUserBlock *) ownerThingBlockPtr->pUserBlock;
  sithAIMove_GetQuetzStrikeAngles(ppAiCtrlBlock, &strikeAngleOutVal, &strikePitchOutVal, &headYawOutVal, &neckPitchOutVal);
  targetThingQuetzPtr = F5_PTR(SithJointEntry, ownerThingBlockPtr->quetz_v1_or_vec3_array_ptr);
  strikeAnimBlockPtr = &quetzStrikePtr->strike;
  strikeAnimBlockPtr->curTime = 0.0f;
  strikeAnimBlockPtr->aSnapShots[0].time = 0.0f;
  strikeAnimBlockPtr->aSnapShots[0].angle1 = targetThingQuetzPtr[1].pitch;
  strikeAnimBlockPtr->aSnapShots[0].angle2 = targetThingQuetzPtr[1].yaw;
  strikeAnimBlockPtr->aSnapShots[0].angle3 = targetThingQuetzPtr[2].pitch;
  strikeAnimBlockPtr->aSnapShots[0].angle4 = targetThingQuetzPtr[2].yaw;
  strikeAnimBlockPtr->aSnapShots[0].angle5 = targetThingQuetzPtr[28].pitch;
  strikeAnimBlockPtr->aSnapShots[1].time = 0.11f;
  strikeAnimBlockPtr->aSnapShots[2].time = 0.24f;
  strikeAnimBlockPtr->aSnapShots[3].time = 0.3f;
  strikeAnimBlockPtr->aSnapShots[4].time = 0.5f;
  strikeAnimBlockPtr->aSnapShots[5].time = 0.7f;
  strikeAnimBlockPtr->aSnapShots[5].angle1 = targetThingQuetzPtr[1].pitch;
  strikeAnimBlockPtr->aSnapShots[5].angle2 = targetThingQuetzPtr[1].yaw;
  strikeAnimBlockPtr->aSnapShots[5].angle3 = targetThingQuetzPtr[2].pitch;
  strikeAnimBlockPtr->aSnapShots[5].angle4 = targetThingQuetzPtr[2].yaw;
  strikeAnimBlockPtr->aSnapShots[5].angle5 = targetThingQuetzPtr[28].pitch;
  F5_PTR_STORE(&strikeAnimBlockPtr->snapShot, void, 0);
  strikeAnimBlockPtr->mode = 1;
  strikeAnimBlockPtr->numSnapShots = 6;
}
/* --- member 6: sithAIMove_UpdateQuetzTail --- */

void sithAIMove_UpdateQuetzTail(SithAIControlBlock *quetzCtxPtr, f32 strikeDeltaFloat) {
    SithThing *quetzOwnerThing;

    quetzOwnerThing = F5_PTR(SithThing, quetzCtxPtr->pOwner);
    active_chain_node_record_table_build((s32)quetzOwnerThing);
    if (F5_PTR(SithQuetzUserBlock, quetzOwnerThing->pUserBlock)->strike.mode == 1) {
        sithAIMove_UpdateQuetzStrike((void *)quetzCtxPtr, strikeDeltaFloat);
    }
}

/* --- member 7: sithAIMove_UpdateMardukTail --- */
void sithAIMove_UpdateMardukTail(SithThing *actorThingPtrWord) {
    s32 entry_idx;
    f32 delta_f;
    aux88_attach_table_lazy_alloc(&actorThingPtrWord->aux88U.aux88b);
    entry_idx = sithThing_GetThingJointIndex(actorThingPtrWord, 0x2d);
    if (entry_idx != -1) {
        delta_f = stdMath_NormalizeAngle(frame_dt * 720.0f);
        F5_PTR(SithJointEntry, actorThingPtrWord->quetz_v1_or_vec3_array_ptr)[entry_idx].yaw += delta_f;
    }
}
/* --- member 8: sithAIMove_StartQuetzAnim2 --- */


void sithAIMove_StartQuetzAnim2(F5_PTR_CELL(SithThing) *ppAiLocalSlot)
{
  SithThing *pThing;
  SithQuetzStrike *pStrike;
  SithJointEntry *angleTablePtr;
  void *quetzBlockPtr;
  pThing = F5_PTR_LOAD(ppAiLocalSlot, SithThing);
  active_chain_node_record_table_build(pThing);
  aux88_attach_table_lazy_alloc((u8 *)&((SithThing *)pThing)->aux88U.aux88);
  quetzBlockPtr = pThing->pUserBlock;
  angleTablePtr = F5_PTR(SithJointEntry, pThing->quetz_v1_or_vec3_array_ptr);
  pStrike = &((SithQuetzUserBlock *)quetzBlockPtr)->strike;
  pStrike->curTime = 0.0f;
  pStrike->aSnapShots[0].time = 0.0f;
  pStrike->aSnapShots[0].angle1 = angleTablePtr[1].pitch;
  pStrike->aSnapShots[0].angle2 = angleTablePtr[1].yaw;
  pStrike->aSnapShots[0].angle3 = angleTablePtr[2].pitch;
  pStrike->aSnapShots[0].angle4 = angleTablePtr[2].yaw;
  pStrike->aSnapShots[0].angle5 = angleTablePtr[28].pitch;
  pStrike->aSnapShots[1].time = 0.11f;
  pStrike->aSnapShots[2].time = 0.24f;
  pStrike->aSnapShots[3].time = 0.5f;
  pStrike->aSnapShots[3].angle1 = angleTablePtr[1].pitch;
  pStrike->aSnapShots[3].angle2 = angleTablePtr[1].yaw;
  pStrike->aSnapShots[3].angle3 = angleTablePtr[2].pitch;
  pStrike->aSnapShots[3].angle4 = angleTablePtr[2].yaw;
  pStrike->snapShot = 0;
  *((F5S32Long *)&((SithQuetzUserBlock *)quetzBlockPtr)->strike) = 2;
  pStrike->numSnapShots = 4;
  pStrike->aSnapShots[3].angle5 = angleTablePtr[28].pitch;
}