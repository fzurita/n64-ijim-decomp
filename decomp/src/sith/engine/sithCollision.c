/* MATCHING TIER-1 GROUP TU (36 fns): sithCollision_Startup + sithCollision_AddCollisionHandler + sithCollision_MoveThing + sithCollision_SearchForCollisions + sithCollision_FindActivatedThing + sithCollision_RaycastSector + sithCollision_CanThingsCollide + sithCollision_PushSurfaceCollision + sithCollision_CheckSearchFilter + sithCollision_SearchForSurfaceCollisions + sithCollision_PopClosest + sithCollision_PopStack + sithCollision_ApplyThingOrient + sithCollision_HandleThingHitSurface + sithCollision_CollideHurt + sithCollision_CheckDistance + sithCollision_ThingCollisionHandler + sithCollision_CheckPathClear + sithCollision_VehicleCollisionHandler + sithCollision_FindSectorInRadiusByTrace + sithCollision_CheckMoveFloorFlat + sithCollision_IsPointInSector + sithCollision_FindSectorAtThing + sithCollision_RotateThing + sithCollision_FindWaterSector + sithCollision_CanMoveToPos + sithCollision_ParticleAndActorCollisionHandler + sithCollision_HasLOS + sithCollision_ResetCurStack + sithCollision_PushThingCollision + sithCollision_AddSearchedSector + sithCollision_CheckSectorSearched + sithCollision_IsThingCollidable + sithCollision_AddSurfaceCollisionHandler + sithCollision_SearchForThingCollisions + sithCollision_CanRaftActorCollide
   union 0x4104aa30..0x41050984 (24404 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "sith_types.h"
#include "types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): sithCollision_Startup --- */

extern s32 sithCog_ThingSendMessageEx(void *, void *, s32, u32, u32, u32, u32);
extern void sithPhysics_ApplyForce(void *, void *);


extern F5Vec3f g_sithCollision_startupScratchVecB;
extern F5Vec3f g_sithCollision_startupScratchVecA;
extern F5Vec3f collision_hit_normal_vec3;
extern SithCollEntry sith_collision_collision_table[15][15];
extern u32 sith_collision_table[];
extern s32 sithCollision_aNumSearchedSectors[];
extern u32 sithCollision_aNumStackEntries[];
extern SithLatchSlot sithCollision_aCollisions[];
extern SithCollSectorBucket collision_searched_sector_slots[];
extern s32 sithCollision_bConsecutiveSurfaceHit;
extern s32 rs3d_draw_slot_idx;

extern void mem_zero_dcache(void *, s32);
extern void sithCollision_AddCollisionHandler();
extern void sithCollision_AddSurfaceCollisionHandler();
extern void sithActor_ActorCollisionHandler(void);
extern s32 sithCollision_CanRaftActorCollide(void *, void *);
extern s32 sithCollision_ThingCollisionHandler(void *arg0_v, void *arg1_v, void *arg2_v, u8 arg3);
extern s32 sithCollision_ParticleAndActorCollisionHandler();
extern void sithWeapon_ThingCollisionHandler(void);
extern u8 sithItem_PlayerCollisionHandler;
extern void sithActor_SurfaceCollisionHandler(void);
extern void sithWeapon_SurfaceCollisionHandler(void);

extern f32 math_scalar_util_2();
extern s32 rand_next(void);
extern void math_scalar_util_5(void *, void *, void *);
extern void puppet_advance_tracks_and_build_joint_matrices(void *, void *);
extern void sithCamera_SetLookTarget(rdVector3 *, s32);
extern void sithCamera_SetLookTargetAndResetLerp(rdVector3 *, s32);
extern void send_cog_message6_for_slot_to_thing(u16, SithThing *, s32);
extern f32 sithCollision_SearchForCollisions(void *pRaycastCtx, s32 raycastAuxWord, s32 pRayOriginVec, s32 pRayDirVec, f32 curHitDistFloat, f32 raycastEpsFloat, s32 queryFlagsWord);
extern void * sithCollision_PopStack();
extern s32 sithCollision_HandleThingHitSurface();
extern s32 sithCollision_CheckMoveFloorFlat(SithThing *thingPtr, rdVector3 *moveDirVec, f32 moveDist);
extern void sithPhysics_FindFloor(SithThing *, s32);
extern void sithPhysics_ResetThingMovement(void *);
extern s32 sithPlayerActions_SearchClimbSurface(SithThing *, rdVector3 *);
extern s32 sithPlayerActions_ProbeClimbMove(SithThing *, SithVec3Padded *, s32 *);
extern void sithThing_SetSector(SithThing *, void *, s32);
extern f32 sithThing_DamageThing(void *, void *, f32, s32);
extern void sithSurface_GetFaceVertexAndNormal(s32, s32, SithVec3Padded *);
extern void sithThing_SetPos(SithThing *, void *);
extern f32 frame_dt;
extern rdVector3 ground_plane_normal_w;
extern s32 sithCollision_vecPendingThingPos;
extern s32 g_sithPlayerControls_climbProbeState;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern F5_PTR_CELL(SithPlayerControlBlock) player_ctrl_ptr;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern void sithCollision_ResetCurStack();
extern f32 sithCollision_RaycastSector(SithThing *pSector, SithThing *pThing, rdVector3 *pStartPos, rdVector3 *pMoveNorm, f32 moveDist, f32 radius, s32 searchFlags);
extern s32 sithCollision_CheckSectorSearched();
extern s32 sithCollision_AddSearchedSector();
extern f32 sithCollision_SearchForThingCollisions(SithSectorRec *sectorPtr, s32 selfThing, s32 rayOriginArg, s32 rayDirArg, f32 maxDistArg, f32 rayRadiusArg, s32 colFlags);
extern u32 sithCollision_FindSectorAtThing(s32 boxPtrWord, s32 posPtrWord, s32 pBoxVec, f32 marginFloat);
extern f32 vec3_normalize();
extern s32 sithCollision_IsThingCollidable();
extern s32 sithCollision_CanThingsCollide();
extern s32 sithIntersect_CheckSphereThingModelIntersection(void *, void *, void *, f32, f32, void *, u32, void *, void *);
extern void sithCollision_PushThingCollision(SithThing *colliderThingPtr, f32 hitDistFloat, s32 resultKindByte, s32 arg3, rdVector3 *hitPosVecPtr);
extern s32 sithCollision_CheckSearchFilter();
extern void sithCollision_SearchForSurfaceCollisions(SithSectorRec *pCellRec, rdVector3 *pRayOrigin, rdVector3 *pRayDir, f32 rayStepFloat, f32 rayRadiusFloat, s32 hitFlagsWord);
extern u8 g_sithPlayerControls_bPullingObject;
extern u32 world_ptr;
extern u32 tri_idx_list_ptr;
extern f32 vert_pos_scale_f;
extern rdVector3 candidate_tri_nrm_x;
extern u32 vert_pool_ptr;
extern u32 link_word_tile_cell_lookup(SithSurfRec *);
extern s32 sithIntersect_CheckSphereFaceIntersectionEx(rdVector3 *, rdVector3 *, f32, f32, f32 *, SithVec3Padded *, s32);
extern F5_RET_ABI(u8, s32) sithIntersect_TestSphereFaceHit(rdVector3 *, rdVector3 *, f32, f32, u32, f32 *);
extern rdVector3 sith_collision_vec3[];
extern void matrix34_orthonormalize(f32 *);
extern void mtx_inverse_3x3(f32 *, f32 *);
extern void math_scalar_util_3();
extern void c_memcpy(void *, void *, s32);
extern s32 sithTime_curFrame;
extern rdVector2 sithCollision_vecHitPos;
extern s32 sithCollision_CollideHurt(SithThing *pThing, rdVector3 *pHitNorm, f32 colDistanceFloat, u32 *pSurfFlagsWord);
extern void sithCog_SurfaceSendMessageEx(u32 *, SithThing *, s32, s32, s32, s32, s32);
extern void sithActor_KillActor();
extern s32 sithSoundClass_PlayModeRandom();
extern s32 sithPuppet_PlayForceMoveMode(SithThing *, s32, s32, f32);
extern void sithPlayerControls_GetClimbSurfaceCenter(s32);
extern s32 sithSoundClass_PlayModeFirstEx(void *, s32, f32);
extern f32 vec3_length();
extern rdVector3 def_plane_nrm_x;
extern rdVector3 def_plane_org_x;
extern void sithCollision_VehicleCollisionHandler(SithThing *pThing, SithThing *pHitThing, f32 *pForce, f32 *pImpactForce, u8 *pAuxFlagByte, f32 *pHitNormal, f32 impactSpeed, f32 hitImpactSpeed);
extern f32 fabsf(f32);
extern u8 sithCollision_bFoundHit;
extern f32 g_sithCollision_lastProbeDist;
extern f32 sithPhysics_GetThingHeight();
extern void sithThing_DetachThing(SithThing *a);
extern s32 sithSoundClass_PlayModeFirst(SithThing *a, u32 id);
extern f32 g_sithCollision_vehicleHitLiftVelScale;
extern f32 g_sithCollision_vehicleHitDampScale;
extern f32 sithCollision_vehicleDamageSpeed;
extern f32 sithCollision_jeepDamage;
extern f32 sithCollision_vehicleMaxImpactSpeed;
extern f32 g_sithCollision_vehicleBumpImpulseScale;
extern f32 sithCollision_vehicleMaxActorDz;
extern f32 sithCollision_vehicleHitDot;
extern f32 sithCollision_vehicleMinSpeed;
extern s32 accepted_tri_meta_w;
extern rdVector3 accepted_tri_nrm_x;
extern u16 staged_meta_u16_cell;

void sithCollision_Startup(void) {
    g_sithCollision_startupScratchVecB.x = g_sithCollision_startupScratchVecB.y = g_sithCollision_startupScratchVecB.z = 0.0f;
    g_sithCollision_startupScratchVecA.x = g_sithCollision_startupScratchVecA.y = g_sithCollision_startupScratchVecA.z = 0.0f;
    mem_zero_dcache(sith_collision_collision_table, 0xA8C);
    mem_zero_dcache(sith_collision_table, 0x3C);
    mem_zero_dcache(((u8 *)sithCollision_aNumSearchedSectors), 0xC);
    mem_zero_dcache(sithCollision_aNumStackEntries, 0xC);
    mem_zero_dcache(sithCollision_aCollisions, 0x1500);
    mem_zero_dcache(collision_searched_sector_slots, 0x120);
    collision_hit_normal_vec3.x = collision_hit_normal_vec3.y = collision_hit_normal_vec3.z = 0.0f;
    sithCollision_bConsecutiveSurfaceHit = 0;
    rs3d_draw_slot_idx = -1;
    sithCollision_AddCollisionHandler(2, 2, (void *)sithActor_ActorCollisionHandler, 0);
    sithCollision_AddCollisionHandler(2, 0xA, (void *)sithActor_ActorCollisionHandler, (void *)sithCollision_CanRaftActorCollide);
    sithCollision_AddCollisionHandler(2, 7, (void *)sithActor_ActorCollisionHandler, 0);
    sithCollision_AddCollisionHandler(0xA, 0xA, (void *)sithCollision_ThingCollisionHandler, 0);
    sithCollision_AddCollisionHandler(0xA, 7, (void *)sithCollision_ThingCollisionHandler, 0);
    sithCollision_AddCollisionHandler(4, 2, (void *)&sithCollision_ParticleAndActorCollisionHandler, 0);
    sithCollision_AddCollisionHandler(4, 0xA, (void *)&sithCollision_ParticleAndActorCollisionHandler, 0);
    sithCollision_AddCollisionHandler(4, 4, (void *)sithCollision_ThingCollisionHandler, 0);
    sithCollision_AddCollisionHandler(3, 2, (void *)sithWeapon_ThingCollisionHandler, 0);
    sithCollision_AddCollisionHandler(3, 0xA, (void *)sithWeapon_ThingCollisionHandler, 0);
    sithCollision_AddCollisionHandler(3, 4, (void *)sithWeapon_ThingCollisionHandler, 0);
    sithCollision_AddCollisionHandler(3, 7, (void *)sithWeapon_ThingCollisionHandler, 0);
    sithCollision_AddCollisionHandler(5, 0xA, (void *)&sithItem_PlayerCollisionHandler, 0);
    sithCollision_AddSurfaceCollisionHandler(2, (void *)sithActor_SurfaceCollisionHandler);
    sithCollision_AddSurfaceCollisionHandler(3, (void *)sithWeapon_SurfaceCollisionHandler);
    sithCollision_AddCollisionHandler(7, 7, (void *)sithCollision_ThingCollisionHandler, 0);
}

/* --- member 1: sithCollision_AddCollisionHandler --- */


void sithCollision_AddCollisionHandler(s32 type1, s32 type2, s32 pProcessFunc, s32 pSearchFunc) {
    sith_collision_collision_table[type1][type2].fn = (u32)pProcessFunc;
    sith_collision_collision_table[type1][type2].pSearchFunc = pSearchFunc;
    sith_collision_collision_table[type1][type2].swap = 0;
    if (type1 != type2) {
        sith_collision_collision_table[type2][type1].fn = (u32)pProcessFunc;
        sith_collision_collision_table[type2][type1].pSearchFunc = pSearchFunc;
        sith_collision_collision_table[type2][type1].swap = 1;
    }
}

/* --- member 2: sithCollision_MoveThing --- */


f32 sithCollision_MoveThing(SithThing *pThing, rdVector3 *pTargetPosVec, f32 rangeLimitFloat, s32 flagsWord) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vA0;
    SithVec3Padded vE0;
    SithVec3Padded vecBuf2;
    SithCollVecPadUnion collVecBuf;
    s32 aheadCollideType;
    f32 totalDist;
    f32 fracRem;
    f32 stepDist;
    f32 radius;
    u32 iter;
    s32 flags;
    SithThing *child;
    s32 hit;
    s32 res;
    SithPhysicsInfo *phys;
    s32 st;

    flags = flagsWord;
    iter = 0;
    phys = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
    totalDist = 0.0f;
    fracRem = 0.0f;

    if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_CRAWL_STILL && sithCollision_CheckMoveFloorFlat(pThing, pTargetPosVec, rangeLimitFloat) == 0) {
        return 0.0f;
    }
    if (rangeLimitFloat <= 0.0f) {
        return 0.0f;
    }

    vE0.x = pTargetPosVec->x;
    vE0.y = pTargetPosVec->y;
    vE0.z = pTargetPosVec->z;

    if (pThing->finished_anim == SITH_COLLIDE_NONE) {
        flags |= 5;
    }
    if (pThing->state_5 == SITH_MT_PATH) {
        flags |= 4;
    }
    if (flags & 1) {
        flags &= ~0x800;
    } else {
        flags |= 0x800;
    }
    if (pThing->type == SITH_THING_PLAYER) {
        flags |= 0x8000;
    }
    if (pThing->type == SITH_THING_ACTOR && (pThing->flagsU.flags_s & SITH_TF_ACTIVATE_PROMPT_MASK) == SITH_TF_ACTIVATE_PROMPT_MASK) {
        flags |= 0x200;
    }

    for (child = (F5_PTR_LOAD(&pThing->pAttachedThing, SithThing)); child != NULL; child = (F5_PTR_LOAD(&child->pNextAttachedThing, SithThing))) {
        f32 childDist;
        if (child->attachFlags & SITH_ATTACH_NOMOVE) {
            continue;
        }
        if (child->type == SITH_THING_PLAYER && child->flags_u8 != 0) {
            vecBuf2.x = child->pos.x;
            vecBuf2.y = child->pos.y;
            vecBuf2.z = child->pos.z;
        }
        childDist = sithCollision_MoveThing(child, pTargetPosVec, rangeLimitFloat, 0x40);
        if (child->type == SITH_THING_PLAYER && child->flags_u8 != 0) {
            SithPlayerControlBlock *pObj;
            f32 *dst;
            collVecBuf.v.x = vecBuf2.x - child->pos.x;
            collVecBuf.v.y = vecBuf2.y - child->pos.y;
            collVecBuf.v.z = vecBuf2.z - child->pos.z;
            child->forceMoveStartPos.x -= collVecBuf.v.x;
            pObj = F5_PTR_LOAD(F5_PTR_LOAD(&child->render_group, F5_PTR_CELL(F5_PTR_CELL(SithPlayerControlBlock))), F5_PTR_CELL(SithPlayerControlBlock));
            child->forceMoveStartPos.y -= collVecBuf.v.y;
            child->forceMoveStartPos.z -= collVecBuf.v.z;
            child->orient.dvec.x = child->orient.dvec.y = child->orient.dvec.z = 0.0f;
            child->aux90U.aux90 &= 0xBF;
            puppet_advance_tracks_and_build_joint_matrices(&child->aux88U.aux88, &child->orient);
            child->aux90U.aux90 |= 0x40;
            dst = pObj->orient.r0;
            dst[0] = child->pos.x;
            dst[1] = child->pos.y;
            dst[2] = child->pos.z;
        }
        child->joint_cache_state = 0;
        if (childDist < rangeLimitFloat) {
            if (child->attachFlags & SITH_ATTACH_THINGFACE) {
                f32 dot;
                sithSurface_GetFaceVertexAndNormal(child->surfIdxU.surfIdx_s, 0, &collVecBuf);
                dot = collVecBuf.v.x * pTargetPosVec->x + collVecBuf.v.y * pTargetPosVec->y + collVecBuf.v.z * pTargetPosVec->z;
                if (!((dot < 0.0f ? (-dot > 0.00001f) : (dot > 0.00001f)) && !(dot <= 0.0f))) {
                    continue;
                }
            }
            if (!(pThing->flagsU.flags_s & SITH_TF_NOCRUSH)) {
                sithThing_DamageThing(child, pThing, rangeLimitFloat - childDist * 100.0f, 1);
            }
            rangeLimitFloat = childDist;
        }
    }

    sithCollision_bConsecutiveSurfaceHit = 0;
    if (pThing == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing) && !(phys->flagsU.flags & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE)) && (st = pThing->moveStatusU.moveStatus) < 6 && st != 0) {
        if (F5_BE_U32_HI16_MASK(*(F5_PTR_LOAD(&pThing->inSector.pInSector, s32)), 0x0102U)) {
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_SWIMIDLE;
        } else if (pThing->attachFlags != 0) {
            s32 res;
            vecBuf0.x = pThing->pos.x;
            vecBuf0.y = pThing->pos.y;
            vecBuf0.z = pThing->pos.z;
            if ((u32)(pThing->moveStatusU.moveStatus - 1) < 2U) {
                vecBuf1.x = vecBuf0.x + pTargetPosVec->x * ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F);
                vecBuf1.y = vecBuf0.y + pTargetPosVec->y * ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F);
                vecBuf1.z = vecBuf0.z + pTargetPosVec->z * ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F);
            } else {
                vecBuf1.x = vecBuf0.x + pTargetPosVec->x * ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F * 3.0f);
                vecBuf1.y = vecBuf0.y + pTargetPosVec->y * ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F * 3.0f);
                vecBuf1.z = vecBuf0.z + pTargetPosVec->z * ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F * 3.0f);
            }
            vecBuf1.z = vecBuf0.z;
            res = sithPlayerActions_ProbeClimbMove(pThing, &vecBuf1, &aheadCollideType);
            if ((res == 0) | (res == 3)) {
                if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RUNNING) {
                    s32 r2 = sithPlayerActions_SearchClimbSurface(pThing, pTargetPosVec);
                    if (r2 == 1) {
                        f32 px, py, pz;
                        pTargetPosVec->x = -ground_plane_normal_w.x;
                        pTargetPosVec->y = -ground_plane_normal_w.y;
                        pTargetPosVec->z = -ground_plane_normal_w.z;
                        px = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r0[1];
                        collVecBuf.v.x = px;
                        py = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r1[1];
                        collVecBuf.v.y = py;
                        pz = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r2[1];
                        g_sithPlayerControls_climbProbeState = r2;
                        collVecBuf.v.z = pz;
                        if (ground_plane_normal_w.x * px + ground_plane_normal_w.y * py + ground_plane_normal_w.z * pz < -0.7f) {
                            sithCamera_SetLookTarget(pTargetPosVec, 0x80);
                        } else {
                            sithCamera_SetLookTargetAndResetLerp(pTargetPosVec, 0x80);
                        }
                        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                        sithPhysics_ResetThingMovement(pThing);
                        sithThing_SetPos(pThing, &sithCollision_vecPendingThingPos);
                        return 0.0f;
                    } else if (res == 3) {
                        phys->disp.x = phys->disp.y = phys->disp.z = 0.0f;
                        return 0.0f;
                    }
                } else {
                    if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_WALKING) {
                        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                    }
                    phys->disp.x = phys->disp.y = phys->disp.z = 0.0f;
                    sithPhysics_ResetThingMovement(pThing);
                    return 0.0f;
                }
            }
        }
    }

    radius = (f32)pThing->movesizeU.movesize * F5_INV_FX12_F;
    if (radius > 0.02f) {
        radius -= 0.002f;
    }

    while ((rangeLimitFloat != 0.0f) & (iter < 4U)) {
        SithCollSlot *slot;
        hit = 0;
        stepDist = 0.0f;
        vecBuf0.x = pThing->pos.x;
        vecBuf0.y = pThing->pos.y;
        vecBuf0.z = pThing->pos.z;
        vA0.x = vE0.x;
        vA0.y = vE0.y;
        vA0.z = vE0.z;
        sithCollision_SearchForCollisions((F5_PTR_LOAD(&pThing->inSector.pInSector, s32)), pThing, ((rdVector3 *)&pThing->pos), &vE0, rangeLimitFloat, radius, flags);
        while (!hit && (slot = sithCollision_PopStack()) != NULL) {
            stepDist = slot->dist;
            if (stepDist != 0.0f) {
                pThing->pos.x = vecBuf0.x + vE0.x * stepDist;
                pThing->pos.y = vecBuf0.y + vE0.y * stepDist;
                pThing->pos.z = vecBuf0.z + vE0.z * stepDist;
            }
            if (stepDist < rangeLimitFloat) {
                f32 rem = rangeLimitFloat - stepDist;
                pThing->moveDir.x = vE0.x * rem;
                pThing->moveDir.y = vE0.y * rem;
                pThing->moveDir.z = vE0.z * rem;
                if (pThing->state_5 == SITH_MT_PHYSICS && (pThing->flags3U.flags3_s & SITH_PF_SURFACEBOUNCE)) {
                    f32 v1dc = pThing->step_vel_z;
                    if (v1dc != 0.0f) {
                        fracRem = 1.0f - (stepDist / rangeLimitFloat);
                        pThing->physVelZ -= v1dc * fracRem;
                    }
                }
            } else {
                pThing->moveDir.x = pThing->moveDir.y = pThing->moveDir.z = 0.0f;
            }

            if (slot->flags & 1) {
                SithThing *other = F5_PTR(SithThing, slot->other);
                u8 tA = pThing->type;
                u8 tB = other->type;
                if (tA == 0xA && (other->flags_u8_field_e & 8)) {
                    if (other->collide_size_q12 != 0 && other->size_backoff_q12 < 0xFCU) {
                        other->size_backoff_q12 += (other->collide_size_q12 < 5U) ? other->collide_size_q12 : 4;
                        other->collide_size_q12 = (other->collide_size_q12 >= 5U) ? (other->collide_size_q12 - 4) : 0;
                    }
                }
                if (sith_collision_collision_table[tA][tB].swap != 0) {
                    hit = F5_CALL_COLL_PAIR(sith_collision_collision_table[tA][tB].fn, other, pThing, slot, 1);
                } else {
                    hit = F5_CALL_COLL_PAIR(sith_collision_collision_table[tA][tB].fn, pThing, other, slot, 0);
                }
            } else if (slot->flags & 0x20) {
                u32 off;
                collVecBuf.v.x = pThing->pos.x;
                collVecBuf.v.y = pThing->pos.y;
                collVecBuf.v.z = pThing->pos.z;
                off = slot->portal_off * 2;
                if (F5_PTR(u8, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals)[off] & 0x40) {
                    send_cog_message6_for_slot_to_thing(slot->to_thing_u16, pThing, SITHCOG_MSG_CROSSED);
                }
                sithThing_SetSector(pThing, F5_PTR(u8, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors) + ((slot->flags_u16 & 0xFFF) << 6), 0);
                res = (collVecBuf.v.x == pThing->pos.x && collVecBuf.v.y == pThing->pos.y && collVecBuf.v.z == pThing->pos.z) ? 0 : 1;
                hit = res;
            } else {
                F5CollSurfFn fn = F5_GET_COLL_SURF_FN(sith_collision_table[pThing->type]);
                s32 idx = slot->pSurfaceCollided;
                if (fn != NULL) {
                    hit = fn(pThing, idx, slot);
                } else {
                    res = sithCollision_HandleThingHitSurface(pThing, idx, slot);
                    hit = res;
                }
            }

            if (fracRem != 0.0f) {
                f32 dt = frame_dt * fracRem;
                f32 vx = pThing->physVelX * dt;
                f32 vy = pThing->physVelY * dt;
                f32 vz = pThing->physVelZ * dt;
                fracRem = 0.0f;
                pThing->moveDir.x = vx;
                pThing->moveDir.y = vy;
                pThing->moveDir.z = vz;
            }
        }
        rs3d_draw_slot_idx--;
        if (hit == 0) {
            totalDist += rangeLimitFloat;
            pThing->moveDir.x = pThing->moveDir.y = pThing->moveDir.z = 0.0f;
            pThing->pos.x = vecBuf0.x + vE0.x * rangeLimitFloat;
            pThing->pos.y = vecBuf0.y + vE0.y * rangeLimitFloat;
            pThing->pos.z = vecBuf0.z + vE0.z * rangeLimitFloat;
            rangeLimitFloat = 0.0f;
        } else {
            totalDist += stepDist;
            if (pThing->moveDir.x != 0.0f || pThing->moveDir.y != 0.0f || pThing->moveDir.z != 0.0f) {
                rangeLimitFloat = math_scalar_util_2(&vE0, ((rdVector3 *)&pThing->moveDir));
                rangeLimitFloat = (rangeLimitFloat < 0.0f ? (-rangeLimitFloat > 0.00001f) : (rangeLimitFloat > 0.00001f)) ? rangeLimitFloat : 0.0f;
            } else {
                rangeLimitFloat = 0.0f;
            }
            iter++;
        }
        if (pThing->flagsU.flags_s & SITH_TF_DESTROYED) {
            return totalDist;
        }
        if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_CRAWL_STILL) {
            rangeLimitFloat = 0.0f;
        }
    }

    if (iter >= 4U && pThing->state_5 == SITH_MT_PHYSICS) {
        sithPhysics_ResetThingMovement(pThing);
        if (pThing->type == SITH_THING_PLAYER && (*(u8 *)&pThing->moveStatusU.moveStatus) == 0xF) {
            pThing->physVelX = (((f32)rand_next() * 0.00003051f) - 0.5f) * 0.5f;
            pThing->physVelY = (((f32)rand_next() * 0.00003051f) - 0.5f) * 0.5f;
            pThing->physVelZ = (f32)rand_next() * 0.00003051f * 0.7f;
        }
    }

    totalDist = (totalDist < 0.0f ? (-totalDist > 0.00001f) : (totalDist > 0.00001f)) ? totalDist : 0.0f;

    for (child = (F5_PTR_LOAD(&pThing->pAttachedThing, SithThing)); child != NULL; child = (F5_PTR_LOAD(&child->pNextAttachedThing, SithThing))) {
        if (F5_BE_U32_HI16_MASK(*(s32 *)&child->attachFlags, 0x48) == F5_BE_U32_HI16_CONST(0x8)) {
            collVecBuf.v.x = (f32)child->attachOffX * F5_INV_FX8_F;
            collVecBuf.v.y = (f32)child->attachOffY * F5_INV_FX8_F;
            collVecBuf.v.z = (f32)child->attachOffZ * F5_INV_FX8_F;
            math_scalar_util_5(&pThing->orient, &collVecBuf, ((rdVector3 *)&child->pos));
            child->pos.x += pThing->pos.x;
            child->pos.y += pThing->pos.y;
            child->pos.z += pThing->pos.z;
            if ((F5_PTR_LOAD(&child->inSector.pInSector, s32)) != (F5_PTR_LOAD(&pThing->inSector.pInSector, s32))) {
                sithThing_SetSector(child, (F5_PTR_LOAD(&pThing->inSector.pInSector, s32)), 0);
            }
        }
    }

    if (pThing->state_5 == SITH_MT_PHYSICS) {
        if (totalDist == 0.0f) {
            return 0.0f;
        }
        if (!(flags & 0x40)) {
            switch (pThing->moveStatusU.moveStatus) {
                case SITHPLAYERMOVE_HANGING:
                case SITHPLAYERMOVE_CLIMBIDLE:
                case SITHPLAYERMOVE_WHIPSWINGING:
                case SITHPLAYERMOVE_WHIPCLIMBIDLE:
                case SITHPLAYERMOVE_JUMPFWD:
                case SITHPLAYERMOVE_JUMPUP:
                case SITHPLAYERMOVE_CLIMBING_UP:
                case SITHPLAYERMOVE_CLIMBING_DOWN:
                case SITHPLAYERMOVE_CLIMBING_LEFT:
                case SITHPLAYERMOVE_CLIMBING_RIGHT:
                case SITHPLAYERMOVE_PULLINGUP:
                case SITHPLAYERMOVE_WHIP_CLIMB_START:
                case SITHPLAYERMOVE_JEEP_STILL:
                case SITHPLAYERMOVE_RAFT_STILL:
                case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT:
                case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT:
                case SITHPLAYERMOVE_RAFT_TURN_LEFT:
                case SITHPLAYERMOVE_RAFT_TURN_RIGHT:
                case SITHPLAYERMOVE_RAFT_PADDLE_BACK_LEFT:
                case SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT:
                case SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT:
                case SITHPLAYERMOVE_RAFT_ENDPADDLE_LEFT:
                case SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT:
                case SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT:
                case SITHPLAYERMOVE_RAFT_PADDLERIGHT_STARTPADDLE_LEFT:
                case SITHPLAYERMOVE_RAFT_PADDLE_LEFT_STARTPADDLE_RIGHT:
                case SITHPLAYERMOVE_JEEP_BOARDING:
                case SITHPLAYERMOVE_JUMPBACK:
                case SITHPLAYERMOVE_STAND_TO_CRAWL:
                case SITHPLAYERMOVE_CRAWL_TO_STAND:
                case SITHPLAYERMOVE_CLIMB_DOWN_TO_MOUNT:
                case SITHPLAYERMOVE_CLIMB_TO_HANG:
                case SITHPLAYERMOVE_RAFT_BOARDING:
                case SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT:
                case SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT:
                case SITHPLAYERMOVE_RAFT_UNBOARD_START:
                case SITHPLAYERMOVE_JEEP_AIRBORNE:
                case SITHPLAYERMOVE_JEEP_FALL_DEATH:
                case SITHPLAYERMOVE_JEEP_UNBOARDING:
                case SITHPLAYERMOVE_JEWELFLYING:
                case SITHPLAYERMOVE_JEWELFLYING_HOVER:
                case SITHPLAYERMOVE_JEWELFLYING_LANDING:
                case SITHPLAYERMOVE_LEAPFWD:
                    break;
                default:
                    if (!(pThing->flags3U.flags3_s & SITH_PF_RAFT)) {
                        if ((F5_PTR_LOAD(&pThing->pAttachedThing, SithThing)) == NULL || !((F5_PTR_LOAD(&pThing->pAttachedThing, SithThing))->attachFlags & SITH_ATTACH_TAIL)) {
                            if (!(pThing->attachFlags & SITH_ATTACH_TAIL)) {
                                if (pThing->attachFlags != 0 && !(pThing->attachFlags & SITH_ATTACH_NOMOVE)) {
                                    sithPhysics_FindFloor(pThing, 0);
                                } else if (pThing->flags3U.flags3_s & SITH_PF_FLOORSTICK) {
                                    if (pThing->physVelZ >= -2.0f && pThing->physVelZ <= 0.2f) {
                                        sithPhysics_FindFloor(pThing, 0);
                                    }
                                }
                            }
                        }
                    }
                    break;
            }
        }
    }

    return totalDist;
}
/* --- member 3: sithCollision_SearchForCollisions --- */

 /* 0x38 */

 /* 0x700 */


 /* 0x60 */

 /* 0x40 */


f32 sithCollision_SearchForCollisions(void *pRaycastCtx, s32 raycastAuxWord, s32 pRayOriginVec, s32 pRayDirVec, f32 curHitDistFloat, f32 raycastEpsFloat, s32 queryFlagsWord) {
    f32 dist = curHitDistFloat;

    if (pRaycastCtx == 0 || pRayOriginVec == 0 || pRayDirVec == 0) {
        return 0.0f;
    }
    if (++rs3d_draw_slot_idx != 3) {
        u32 i;
        SithCollCmdLatchItem *collCmdLatchItem;
        sithCollision_ResetCurStack(pRayDirVec);
        dist = sithCollision_RaycastSector(pRaycastCtx, F5_PTR(void, raycastAuxWord), F5_PTR(void, pRayOriginVec), F5_PTR(void, pRayDirVec), dist, raycastEpsFloat, queryFlagsWord);
        i = 0;
        collCmdLatchItem = (SithCollCmdLatchItem *)sithCollision_aCollisions[rs3d_draw_slot_idx].items;
        if (((u32 *)sithCollision_aNumSearchedSectors)[rs3d_draw_slot_idx] != 0) {
            do {
                if (collCmdLatchItem->mode_code_u8 == 0x40) {
                    if ((queryFlagsWord & 0x400) || collCmdLatchItem->distance <= dist) {
                        dist = sithCollision_RaycastSector(&F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[(collCmdLatchItem->flags_u32 & 0x0FFF0000) >> 16], F5_PTR(void, raycastAuxWord), F5_PTR(void, pRayOriginVec), F5_PTR(void, pRayDirVec), dist, raycastEpsFloat, queryFlagsWord);
                    }
                    collCmdLatchItem->bEnumerated = 1;
                }
                i++;
                collCmdLatchItem++;
            } while (i < ((u32 *)sithCollision_aNumSearchedSectors)[rs3d_draw_slot_idx]);
        }
        if (dist != 0.0f && (queryFlagsWord & 0x800)) {
            u32 j = 0;
            u32 cnt = sithCollision_aNumStackEntries[rs3d_draw_slot_idx];
            SithThing *ro = F5_PTR(SithCollRoItemView, collision_searched_sector_slots[rs3d_draw_slot_idx].items[0]);
            if (cnt != 0) {
                do {
                    if (ro->from_template_u16 != 0xFFFF) {
                        u32 *p = &F5_PTR(u32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists)[ro->from_template_u16];
                        u32 w;
                        do {
                            w = *p++;
                            if (!(w & 0x10000000)) {
                                SithSectorRec *wp = &F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[(w & 0x0FFF0000) >> 16];
                                if (F5_PTR(void, wp->pFirstThingInSector) != 0 && sithCollision_CheckSectorSearched(wp) == 0 && sithCollision_AddSearchedSector(wp) != 0) {
                                    dist = sithCollision_SearchForThingCollisions(wp, raycastAuxWord, pRayOriginVec, pRayDirVec, dist, raycastEpsFloat, queryFlagsWord);
                                }
                            }
                        } while (!(w & (1U << 31)));
                    }
                    j++;
                    ro = F5_PTR(SithCollRoItemView, collision_searched_sector_slots[rs3d_draw_slot_idx].items[j]);
                } while (j < cnt);
            }
        }
    }
    return dist;
}
/* --- member 4: sithCollision_FindActivatedThing --- */


SithThing *sithCollision_FindActivatedThing(SithThing *pThing, s32 *pOutFoundFlagWord)
{
  SithVec3Padded lookDirVec;
  SithVec3Padded probePosVec;
  SithVec3Padded fwdDirVec;
  SithVec3Padded toTargetDirVec;
  SithVec3Padded backOffPosVec;
  SithThing *ret = 0;
  float rayDistFloat;
  s32 found = 0;
  s32 cull;
  s32 cmd = 4;
  Rs3dDrawSlot *slot;
  if ((pThing->curWeaponID != SITHWEAPON_NO_WEAPON) && (pThing->curWeaponID != SITHWEAPON_ZIPPO))
  {
    return 0;
  }
  {
    f32 c03 = 0.03f;
    lookDirVec.x = pThing->orient.rvec.y;
    lookDirVec.y = pThing->orient.lvec.y;
    lookDirVec.z = pThing->orient.uvec.y;
    probePosVec.x = pThing->pos.x;
    probePosVec.y = pThing->pos.y;
    rayDistFloat = 0.08f;
    probePosVec.z = pThing->pos.z + c03;
    cull = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &probePosVec, 0.0f);
    if (cull == 0)
    {
      return 0;
    }
    sithCollision_SearchForCollisions(((u32)cull), 0, &probePosVec, &lookDirVec, rayDistFloat, c03, cmd);
  }
  while ((slot = sithCollision_PopStack()) != 0)
  {
    if (slot->hit_kind_view.kind & 1)
    {
      ret = ((SithThing *)slot->hit_actor_view.actor);
      if (ret->type == SITH_THING_ITEM)
      {
        found = 1;
        *pOutFoundFlagWord = 0;
        break;
      }
    }
  }

  rs3d_draw_slot_idx--;
  if (found != 0)
  {
    return ret;
  }
  lookDirVec.x = 0.0f;
  lookDirVec.y = 0.0f;
  lookDirVec.z = -1.0f;
  sithCollision_SearchForCollisions(pThing->inSector.pInSector, 0, ((rdVector3 *)&pThing->pos), &lookDirVec, 0.08f, 0.03f, cmd);
  while ((slot = sithCollision_PopStack()) != 0)
  {
    if (slot->hit_kind_view.kind & 1)
    {
      ret = ((SithThing *)slot->hit_actor_view.actor);
      if (ret->type == SITH_THING_ITEM)
      {
        fwdDirVec.x = pThing->orient.rvec.y;
        fwdDirVec.y = pThing->orient.lvec.y;
        fwdDirVec.z = pThing->orient.uvec.y;
        backOffPosVec.x = pThing->pos.x + (pThing->orient.rvec.y * (-0.026f));
        backOffPosVec.y = pThing->pos.y + (pThing->orient.lvec.y * (-0.026f));
        backOffPosVec.z = pThing->pos.z + (pThing->orient.uvec.y * (-0.026f));
        toTargetDirVec.x = ret->pos.x - backOffPosVec.x;
        toTargetDirVec.y = ret->pos.y - backOffPosVec.y;
        toTargetDirVec.z = 0.0f;
        vec3_normalize(&toTargetDirVec);
        if ((((toTargetDirVec.x * fwdDirVec.x) + (toTargetDirVec.y * fwdDirVec.y)) + (toTargetDirVec.z * fwdDirVec.z)) > 0.7880108f)
        {
          found = 1;
          *pOutFoundFlagWord = 1;
          break;
        }
      }
    }
  }

  rs3d_draw_slot_idx--;
  return (found) ? (ret) : (0);
}
/* --- member 5: sithCollision_RaycastSector --- */


f32 sithCollision_RaycastSector(SithThing *pSector, SithThing *pThing, rdVector3 *pStartPos, rdVector3 *pMoveNorm, f32 moveDist, f32 radius, s32 searchFlags)
{
  SithVec3Padded hit_pos;
  f32 hit_t;
  f32 best;
  SithThing *cur;
  s32 hit;
  if ((sithCollision_CheckSectorSearched(pSector) != 0) || (sithCollision_AddSearchedSector(pSector) == 0))
  {
    return moveDist;
  }
  best = moveDist;
  if (!(searchFlags & SITH_COLLSEARCH_NOTHINGS))
  {
    for (cur = F5_PTR(SithThing, pSector->pNextAttachedThing); cur != NULL; cur = F5_PTR(SithThing, cur->pNextThingInSector))
    {
      if ((searchFlags & SITH_COLLSEARCH_MOUNTABLE) && (!(cur->flagsU.flags & SITH_TF_MOUNTABLE)))
      {
        continue;
      }
      if ((searchFlags & SITH_COLLSEARCH_STANDON) && (!(cur->flagsU.flags & SITH_TF_STANDON)))
      {
        continue;
      }
      if ((searchFlags & SITH_COLLSEARCH_SOLIDWORLDONLY) && (((((cur->type == SITH_THING_PLAYER) || (cur->type == SITH_THING_ACTOR)) || (cur->type == SITH_THING_WEAPON)) || (cur->type == SITH_THING_DEBRIS)) || (cur->flagsU.flags & (SITH_TF_NOWEAPONCOLLIDE | SITH_TF_INVISIBLE))))
      {
        continue;
      }
      if ((sithCollision_IsThingCollidable(cur, searchFlags) != 0) && ((pThing == NULL) || (sithCollision_CanThingsCollide(pThing, cur, searchFlags) != 0)))
      {
        hit = sithIntersect_CheckSphereThingModelIntersection(pThing, pStartPos, pMoveNorm, best, radius, cur, (u32) searchFlags, &hit_t, ((rdVector3 *)&hit_pos.x));
        if (hit != 0)
        {
          sithCollision_PushThingCollision(cur, hit_t, hit | 1, 0, ((rdVector3 *)&hit_pos.x));
          if (g_sithPlayerControls_bPullingObject == 0)
          {
            if ((pThing != NULL) && (sithCollision_CheckSearchFilter(pThing, cur) != 0))
            {
              best = hit_t;
            }
          }
        }
      }
    }

  }
  if (searchFlags & SITH_COLLSEARCH_NOCLAMPDIST)
  {
    sithCollision_SearchForSurfaceCollisions(pSector, pStartPos, pMoveNorm, moveDist, radius, searchFlags);
  }
  else
  {
    sithCollision_SearchForSurfaceCollisions(pSector, pStartPos, pMoveNorm, best, radius, searchFlags);
  }
  return best;
}

/* --- member 6: sithCollision_CanThingsCollide --- */


s32 sithCollision_CanThingsCollide(SithThing *pThingA, SithThing *pThingB, s32 collisionFlagsWord) {
    SithThing *own0;
    SithThing *own1;
    if (pThingA == pThingB) {
        goto ret0;
    }
    if (sith_collision_collision_table[pThingA->type][pThingB->type].fn == 0
        || (pThingA->flagsU.flags & SITH_TF_DYING)
        || (pThingB->flagsU.flags & SITH_TF_DYING)) goto ret0;
    if (pThingA->type == SITH_THING_WEAPON && (pThingA->flags2U.flags2 & SITH_WF_NOSHOOTERDAMAGE)
        && ((F5_PTR(SithThing, pThingA->pParentThing) != 0 && F5_PTR(SithThing, pThingB->pParentThing) != 0 && F5_PTR(SithThing, pThingA->pParentThing) == F5_PTR(SithThing, pThingB->pParentThing)) || F5_PTR(SithThing, pThingA->pParentThing) == pThingB)) {
        goto ret0;
    }
    if (pThingB->type == SITH_THING_WEAPON && (pThingB->flags2U.flags2 & SITH_WF_NOSHOOTERDAMAGE)
        && ((F5_PTR(SithThing, pThingB->pParentThing) != 0 && F5_PTR(SithThing, pThingA->pParentThing) != 0 && F5_PTR(SithThing, pThingB->pParentThing) == F5_PTR(SithThing, pThingA->pParentThing)) || F5_PTR(SithThing, pThingB->pParentThing) == pThingA)) {
        goto ret0;
    }
    if ((pThingA->attachFlags & (SITH_ATTACH_THINGFACE | SITH_ATTACH_THING))
        && (SithThing *)(F5_PTR(u8, ((WorldCtx *)world_ptr)->things) + ((pThingA->surfIdxU.surfIdx_h & 0xFFF) * 0x1FC)) == pThingB
        && ((pThingA->attachFlags & SITH_ATTACH_NOMOVE) || (collisionFlagsWord & 0x40) || (pThingA->type == SITH_THING_ACTOR && (pThingA->flags2U.flags2 & SITH_AF_IGNORE_ATTACH_COLLIDE)))) {
        goto ret0;
    }
    if ((pThingB->attachFlags & (SITH_ATTACH_THINGFACE | SITH_ATTACH_THING))
        && (SithThing *)(F5_PTR(u8, ((WorldCtx *)world_ptr)->things) + ((pThingB->surfIdxU.surfIdx_h & 0xFFF) * 0x1FC)) == pThingA
        && ((pThingB->attachFlags & SITH_ATTACH_NOMOVE) || (collisionFlagsWord & 0x40) || (pThingB->type == SITH_THING_ACTOR && (pThingB->flags2U.flags2 & SITH_AF_IGNORE_ATTACH_COLLIDE)))) {
ret0:
        return 0;
    }
    if ((pThingA->attachFlags & SITH_ATTACH_TAIL) && (pThingB->attachFlags & SITH_ATTACH_TAIL)) {
        return 0;
    }
    own0 = F5_PTR(SithThing, pThingA->pAttachedThing);
    if (((own0 != 0 && (own0->attachFlags & SITH_ATTACH_TAIL)) || (pThingA->attachFlags & SITH_ATTACH_TAIL)) && pThingB->controlType == SITH_CT_AI) {
        return 0;
    }
    own1 = F5_PTR(SithThing, pThingB->pAttachedThing);
    if (((own1 != 0 && (own1->attachFlags & SITH_ATTACH_TAIL)) || (pThingB->attachFlags & SITH_ATTACH_TAIL)) && pThingA->controlType == SITH_CT_AI) {
        return 0;
    }
    if (((own0 != 0 && (own0->attachFlags & SITH_ATTACH_TAIL)) || (pThingA->attachFlags & SITH_ATTACH_TAIL)) && pThingB->type == SITH_THING_PLAYER && (u32)(pThingB->moveStatusU.moveStatus - 0x57) < 2U) {
        return 0;
    }
    if (((own1 != 0 && (own1->attachFlags & SITH_ATTACH_TAIL)) || (pThingB->attachFlags & SITH_ATTACH_TAIL)) && pThingA->type == SITH_THING_PLAYER && (u32)(pThingA->moveStatusU.moveStatus - 0x57) < 2U) {
        return 0;
    }
    if (pThingA->state_5 == SITH_MT_PHYSICS && (pThingA->flags3U.flags3 & (SITH_PF_MINECAR | SITH_PF_JEEP)) && pThingB->moveStatusU.moveStatus == SITHPLAYERMOVE_RUNOVER) {
        return 0;
    }
    if (pThingB->state_5 == SITH_MT_PHYSICS && (pThingB->flags3U.flags3 & (SITH_PF_MINECAR | SITH_PF_JEEP)) && pThingA->moveStatusU.moveStatus == SITHPLAYERMOVE_RUNOVER) {
        return 0;
    }
    return 1;
}

/* --- member 7: sithCollision_PushSurfaceCollision --- */


void sithCollision_PushSurfaceCollision(SithSurfRec *surfPtrArg, f32 hitDistFloat, s32 collKindByteArg, SithVec3Padded *hitNormalPtr, s32 collidedIdxArg)
{
  s32 idx = rs3d_draw_slot_idx;
  s32 count = sithCollision_aNumSearchedSectors[idx];
  if (count != 0x20)
  {
    SithCollHitResultSlot *slot = &((SithCollHitResultSlot (*)[32])sithCollision_aCollisions)[idx][count];
    s16 *v;
    slot->bEnumerated = 0;
    slot->coll_kind_byte_arg = (s8) collKindByteArg;
    ;
    sithCollision_aNumSearchedSectors[idx] = count + 1;
    slot->pThingCollided = 0;
    slot->hit_dist_float = hitDistFloat;
    slot->surf_ptr_arg = (s32) surfPtrArg;
    slot->collided_idx_arg = collidedIdxArg;
    slot->surf_ptr_arg_rd_vector3.x = ((f32) (((s16 *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void)) + ((surfPtrArg->norm_idx & SITH_SURF_NRM_IDX_MASK) * 3))[0]) * 6.103515625e-5f;
    slot->surf_ptr_arg_rd_vector3.y = ((f32) (((s16 *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void)) + ((surfPtrArg->norm_idx & SITH_SURF_NRM_IDX_MASK) * 3))[1]) * 6.103515625e-5f;
    slot->surf_ptr_arg_rd_vector3.z = ((f32) (((s16 *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void)) + ((surfPtrArg->norm_idx & SITH_SURF_NRM_IDX_MASK) * 3))[2]) * 6.103515625e-5f;
    if (hitNormalPtr != ((SithVec3Padded *) 0))
    {
      slot->hit_normal_ptr_rd_vector3.x = hitNormalPtr->x;
      slot->hit_normal_ptr_rd_vector3.y = hitNormalPtr->y;
      slot->hit_normal_ptr_rd_vector3.z = hitNormalPtr->z;
    }
  }
}
/* --- member 8: sithCollision_CheckSearchFilter --- */


s32 sithCollision_CheckSearchFilter(void *pThing1, void *pThing2) {
    s32 (*fn)(void *, void *);
    f32 otherOrientVec[16];

    if (((SithThing *)pThing2)->flagsU.flags_s & SITH_TF_JEEPSTOP) {
        if (((SithThing *)pThing1)->type == SITH_THING_PLAYER && (((SithThing *)pThing1)->flags3U.flags3_s & SITH_PF_JEEP)) {
            otherOrientVec[0] = ((SithThing *)pThing2)->orient.rvec.y;
            otherOrientVec[1] = ((SithThing *)pThing2)->orient.lvec.y;
            otherOrientVec[2] = ((SithThing *)pThing2)->orient.uvec.y;
            if ((otherOrientVec[0] * ((SithThing *)pThing1)->physVelX) +
                (otherOrientVec[1] * ((SithThing *)pThing1)->physVelY) +
                (otherOrientVec[2] * ((SithThing *)pThing1)->physVelZ) < 0.0f) {
                return 1;
            }
        }
        return 0;
    }
    fn = F5_GET_COLL_SEARCH_FN(sith_collision_collision_table[((SithThing *)pThing1)->type][((SithThing *)pThing2)->type].pSearchFunc);
    if (fn != NULL) {
        return fn(pThing1, pThing2);
    }
    return 1;
}

/* --- member 9: sithCollision_SearchForSurfaceCollisions --- */


inline static u8 sithCollision_CheckSectorSearchedInline(u32 val)
{
  u32 j;
  for (j = 0; j < sithCollision_aNumStackEntries[rs3d_draw_slot_idx]; j++)
  {
    if (collision_searched_sector_slots[rs3d_draw_slot_idx].items[j] == val)
    {
      return 1;
    }
  }

  return 0;
}

inline static void sithCollision_PushCollisionResultInline(u8 f0_val, u32 w, f32 d, u32 *p)
{
  s32 idx = rs3d_draw_slot_idx;
  s32 cnt = sithCollision_aNumSearchedSectors[idx];
  if (cnt != 0x20)
  {
    SithLatchItem *slot = &sithCollision_aCollisions[idx].items[cnt];
    slot->bEnumerated = 0;
    slot->hitType = f0_val;
    sithCollision_aNumSearchedSectors[idx] = cnt + 1;
    slot->pThingCollided = 0;
    slot->distance = d;
    slot->pSurfaceCollided = 0;
    slot->adjoinWord = w;
    slot->portalIdx = ((s16) (p - ((u32 *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists), void)))) - 1;
  }
}

void sithCollision_SearchForSurfaceCollisions(SithSectorRec *pCellRec, rdVector3 *pRayOrigin, rdVector3 *pRayDir, f32 rayStepFloat, f32 rayRadiusFloat, s32 hitFlagsWord)
{
  SithVec3Padded hitPosVec;
  SithVec3Padded rayPosVec;
  f32 hitDist;
  f32 centerHitDist;
  s32 adjoinFlagMask;
  f32 px;
  f32 py;
  f32 pz;
  s32 i;
  SithSurfRec *cell;
  px = pRayOrigin->x + (pRayDir->x * rayStepFloat);
  py = pRayOrigin->y + (pRayDir->y * rayStepFloat);
  pz = pRayOrigin->z + (pRayDir->z * rayStepFloat);
  rayPosVec.x = px;
  rayPosVec.y = py;
  rayPosVec.z = pz;
  if (((((((!(pCellRec->flags & SITH_SECTOR_HASCOLLIDEBOX)) || (!((((f32) pCellRec->bboxMinZ) * F5_INV_FX8_F) < (pz - rayRadiusFloat)))) || (!((((f32) pCellRec->bboxMinY) * F5_INV_FX8_F) < (py - rayRadiusFloat)))) || (!((((f32) pCellRec->bboxMinX) * F5_INV_FX8_F) < (px - rayRadiusFloat)))) || (!((px + rayRadiusFloat) < (((f32) pCellRec->bboxMaxX) * F5_INV_FX8_F)))) || (!((py + rayRadiusFloat) < (((f32) pCellRec->bboxMaxY) * F5_INV_FX8_F)))) || (!((pz + rayRadiusFloat) < (((f32) pCellRec->bboxMaxZ) * F5_INV_FX8_F))))
  {
    vert_pool_ptr = (u32)(((SithWpNorm *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts), void)));
    i = 0;
    vert_pos_scale_f = F5_INV_FX8_F;
    cell = &((SithSurfRec *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces), void))[pCellRec->surfBaseIdx];
    if (i < pCellRec->numSurfs)
    {
      adjoinFlagMask = hitFlagsWord & 0x300;
      do
      {
        s32 ok = 0;
        if ((!(cell->flags & SITH_SURFACE_ADJOIN_PASSABLE)) || ((adjoinFlagMask == 0x200) && (cell->flags & SITH_SURFACE_COLLISION)))
        {
          ok = 1;
        }
        if ((ok && (!(hitFlagsWord & 4))) && ((!(hitFlagsWord & 0x10)) || (cell->flags & SITH_SURFACE_ISFLOOR)))
        {
          u32 tri = link_word_tile_cell_lookup(cell);
          SithWpNorm *nrm = &((SithWpNorm *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void))[cell->norm_idx & SITH_SURF_NRM_IDX_MASK];
          s32 hit;
          candidate_tri_nrm_x.x = ((f32) (ok = nrm->x)) * F5_INV_FX14_F;
          candidate_tri_nrm_x.y = ((f32) nrm->y) * F5_INV_FX14_F;
          tri_idx_list_ptr = tri;
          candidate_tri_nrm_x.z = ((f32) nrm->z) * F5_INV_FX14_F;
          hit = sithIntersect_CheckSphereFaceIntersectionEx(pRayOrigin, pRayDir, rayStepFloat, rayRadiusFloat, &hitDist, &hitPosVec, hitFlagsWord);
          if ((hit != 0) && ((hitFlagsWord & 0x400) || ((((pRayDir->x * hitPosVec.x) + (pRayDir->y * hitPosVec.y)) + (pRayDir->z * hitPosVec.z)) < 0.0f)))
          {
            sithCollision_PushSurfaceCollision(cell, hitDist, hit | 2, &hitPosVec, pCellRec);
          }
        }
        i++;
        cell++;
      }
      while (i < pCellRec->numSurfs);
    }
    if (pCellRec->pairIdx != 0xFFFF)
    {
      u32 *p = &((u32 *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists), void))[pCellRec->pairIdx];
      u32 w;
      do
      {
        w = *(p++);
        if (!(w & 0x10000000))
        {
          if (sithIntersect_TestSphereFaceHit(pRayOrigin, pRayDir, rayStepFloat, rayRadiusFloat, w, &hitDist) != 0)
          {
            s32 bit2 = hitFlagsWord & 4;
            s32 bit1;
            if (!((bit2) ? ((hitFlagsWord & 1) != 0) : (0)))
            {
              if (!sithCollision_CheckSectorSearchedInline(((w & 0x0FFF0000) >> 10) + ((u32)F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)))
              {
                {
                  f32 d0 = hitDist;
                  sithCollision_PushCollisionResultInline(0x40, w, d0, p);
                }
              }
            }
            bit1 = hitFlagsWord & 2;
            if ((!bit1) && (sithIntersect_TestSphereFaceHit(pRayOrigin, pRayDir, rayStepFloat, 0.0f, w, &centerHitDist) != 0))
            {
              if (bit2)
              {
                if (hitFlagsWord & 1)
                {
                  if (!sithCollision_CheckSectorSearchedInline(((w & 0x0FFF0000) >> 10) + ((u32)F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)))
                  {
                    {
                      f32 d0 = hitDist;
                      sithCollision_PushCollisionResultInline(0x40, w, d0, p);
                    }
                  }
                }
              }
              sithCollision_PushCollisionResultInline(0x20, w, centerHitDist, p);
            }
          }
        }
      }
      while (((s32) w) >= 0);
    }
  }
}
/* --- member 10: sithCollision_PopClosest --- */


SithCollBestSlotInfo *sithCollision_PopClosest(void)
{
  f32 best_d = 1e30f;
  SithCollBestSlotInfo *curSlotPtr;
  u32 i;
  SithCollBestSlotInfo *bestSlotAliasPtr;
  SithCollBestSlotInfo *best = (SithCollBestSlotInfo *) 0;
  SithCollBestSlotInfo *slot = ((SithCollBestSlotInfo (*)[32])sithCollision_aCollisions)[rs3d_draw_slot_idx];
  for (i = 0; i < ((u32) sithCollision_aNumSearchedSectors[rs3d_draw_slot_idx]); i++, slot++)
  {
    curSlotPtr = slot;
    if (curSlotPtr->mode_code_u8 == 0)
    {
      f32 d = curSlotPtr->distance;
      if (d < best_d)
      {
 do {
     best = curSlotPtr;
 } while (0);
        best_d = d;
      }
      else
        if ((d == best_d) && (0x18 & best->best_d_byte))
      {
        u8 idx = curSlotPtr->best_d_byte;
        if ((idx & 4) || ((idx & 0x18) && ((((curSlotPtr->best_slot_alias_ptr_rd_vector3.x * sith_collision_vec3[rs3d_draw_slot_idx].x) + (curSlotPtr->best_slot_alias_ptr_rd_vector3.y * sith_collision_vec3[rs3d_draw_slot_idx].y)) + (curSlotPtr->best_slot_alias_ptr_rd_vector3.z * sith_collision_vec3[rs3d_draw_slot_idx].z)) < (((best->best_slot_alias_ptr_rd_vector3.x * sith_collision_vec3[rs3d_draw_slot_idx].x) + (best->best_slot_alias_ptr_rd_vector3.y * sith_collision_vec3[rs3d_draw_slot_idx].y)) + ((bestSlotAliasPtr = best)->best_slot_alias_ptr_rd_vector3.z * sith_collision_vec3[rs3d_draw_slot_idx].z)))))
        {
          best = curSlotPtr;
        }
      }
    }
  }

  return best;
}
/* --- member 11: sithCollision_PopStack --- */

void *sithCollision_PopStack(void) {
    void *drawSlotPtrWord;

    drawSlotPtrWord = sithCollision_PopClosest();
    if (drawSlotPtrWord != NULL) {
        ((SithCollSlot *)drawSlotPtrWord)->popped_flag = 1;
    } else {
        (((s32 *)sithCollision_aNumSearchedSectors))[rs3d_draw_slot_idx] = 0;
        sithCollision_aNumStackEntries[rs3d_draw_slot_idx] = 0;
    }
    return drawSlotPtrWord;
}

/* --- member 12: sithCollision_ApplyThingOrient --- */


void sithCollision_ApplyThingOrient(SithThing *pThing, f32 *pOrient) {
    f32 moveNormVec[16];
    f32 invOrientMat[16];
    f32 attachedMat[16];
    SithThing *thing;

    if (F5_PTR(SithThing, pThing->pAttachedThing) != (SithThing *)0) {
        matrix34_orthonormalize(pOrient);
        pOrient[9] = pThing->pos.x;
        pOrient[10] = pThing->pos.y;
        pOrient[11] = pThing->pos.z;
        pThing->orient.dvec.x = pThing->pos.x;
        pThing->orient.dvec.y = pThing->pos.y;
        pThing->orient.dvec.z = pThing->pos.z;
        mtx_inverse_3x3(invOrientMat, ((f32 *)&pThing->orient));
        thing = F5_PTR(SithThing, pThing->pAttachedThing);
        while (thing != (SithThing *)0) {
            SithThing *next = F5_PTR(SithThing, thing->pNextAttachedThing);
            f32 len;
            thing->orient.dvec.x = thing->pos.x;
            thing->orient.dvec.y = thing->pos.y;
            thing->orient.dvec.z = thing->pos.z;
            math_scalar_util_3(invOrientMat, ((f32 *)&thing->orient), attachedMat);
            math_scalar_util_3(pOrient, attachedMat, attachedMat);
            moveNormVec[0] = attachedMat[9] - thing->pos.x;
            moveNormVec[1] = attachedMat[10] - thing->pos.y;
            moveNormVec[2] = attachedMat[11] - thing->pos.z;
            len = vec3_normalize(moveNormVec);
            attachedMat[9] = attachedMat[10] = attachedMat[11] = 0.0f;
            if (len != 0.0f) {
                sithCollision_MoveThing(thing, moveNormVec, len, 0x40);
            }
            sithCollision_ApplyThingOrient(thing, attachedMat);
            if (thing->state_5 == SITH_MT_PHYSICS) {
                thing->flags3U.flags3_s &= ~SITH_PF_ALIGNED;
            }
            thing = next;
        }
    } else if (!((sithTime_curFrame + pThing->idx) & 7)) {
        matrix34_orthonormalize(pOrient);
    }
    pOrient[9] = pOrient[10] = pOrient[11] = 0.0f;
    c_memcpy(((f32 *)&pThing->orient), pOrient, 0x30);
}

/* --- member 13: sithCollision_HandleThingHitSurface --- */


s32 sithCollision_HandleThingHitSurface(SithThing *pThing, u32 *pSurfaceFlagsWord, SithCollSurfaceHitArg *pHitContact) {
    f32 hitNormalArr[16];
    SithCollDistBoundRec *sub;
    f32 abs_vy;
    f32 dot;

    if (pThing->state_5 == SITH_MT_PHYSICS) {
        sub = (SithCollDistBoundRec *)&pThing->flags3U.flags3;
        dot = -(sub->velX * pHitContact->hitNormX + sub->velY * pHitContact->hitNormY + sub->velZ * pHitContact->hitNormZ);
        abs_vy = fabsf(sub->velZ);
        hitNormalArr[0] = pHitContact->hitNormX;
        hitNormalArr[1] = pHitContact->hitNormY;
        hitNormalArr[2] = pHitContact->hitNormZ;
        if (pThing->type == SITH_THING_PLAYER && (pHitContact->flags_u8 & 8) && pHitContact->surfNormZ == 0.0f && hitNormalArr[2] != 0.0f) {
            hitNormalArr[2] = 0.0f;
            vec3_normalize(hitNormalArr);
        }
        if (sithCollision_CollideHurt(pThing, hitNormalArr, pHitContact->distance, pSurfaceFlagsWord) != 0) {
    if (*pSurfaceFlagsWord & 2) {
        sithCog_SurfaceSendMessageEx(pSurfaceFlagsWord, pThing, SITHCOG_MSG_TOUCHED, 0, 0, 0, 0);
    }
    if (pThing->type == SITH_THING_PLAYER) {
        if (pThing->flags3U.flags3 & SITH_PF_JEEP) {
            if (pThing->physVelZ < -1.65f) {
                if (!(pThing->flags2U.flags2 & SITH_AF_INVULNERABLE)) {
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_IMPACT;
                    sithActor_KillActor(pThing, pThing, 1);
                }
            } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_AIRBORNE) {
                sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_LAND, 0, 0.0f);
                pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_STILL;
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_LANDHARD);
            }
        } else if ((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_FALLING || pThing->attachFlags == 0) && abs_vy >= 1.45f) {
            if (abs_vy >= 1.65f) {
                if ((pThing->type == SITH_THING_PLAYER || pThing->type == SITH_THING_ACTOR) && !(pThing->flags2U.flags2 & SITH_AF_INVULNERABLE)) {
                    sithActor_KillActor(pThing, pThing, 1);
                }
            } else if (abs_vy >= 1.55f) {
                sithThing_DamageThing(pThing, pThing, 500.0f, 1);
            } else {
                sithThing_DamageThing(pThing, pThing, 200.0f, 1);
            }
            if (pThing->count_s32 != 0) {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_LANDHURT);
            }
        }
        if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_FALLING && !(pThing->flags3U.flags3 & SITH_PF_VEHICLE_MASK)) {
            sithPlayerControls_GetClimbSurfaceCenter(pHitContact->bbox_center_s32);
            if (hitNormalArr[2] > 0.8f) {
                if (pThing->pos.x > sithCollision_vecHitPos.x) {
                    pThing->physVelX = (f32)rand_next() * 3.051e-05f * 0.15f;
                } else {
                    pThing->physVelX = (f32)rand_next() * 3.051e-05f * -0.15f;
                }
                if (pThing->pos.y > sithCollision_vecHitPos.y) {
                    pThing->physVelY = (f32)rand_next() * 3.051e-05f * 0.15f;
                } else {
                    pThing->physVelY = (f32)rand_next() * 3.051e-05f * -0.15f;
                }
                pThing->physVelZ = (f32)rand_next() * 3.051e-05f * 0.3f;
            }
        }
    }
            if (dot > 0.15f) {
                f32 dist = (dot > 1.0f) ? 1.0f : dot;
                if (*pSurfaceFlagsWord & 0x10000) {
                    sithSoundClass_PlayModeFirstEx(pThing, SITHSOUNDCLASS_HITMETAL, dist);
                } else if (*pSurfaceFlagsWord & 0x80000) {
                    sithSoundClass_PlayModeFirstEx(pThing, SITHSOUNDCLASS_HITEARTH, dist);
                } else {
                    sithSoundClass_PlayModeFirstEx(pThing, SITHSOUNDCLASS_HITHARD, dist);
                }
            }
            return 1;
        }
    }
    return 0;
}
/* --- member 14: sithCollision_CollideHurt --- */


s32 sithCollision_CollideHurt(SithThing *pThing, rdVector3 *pHitNorm, f32 colDistanceFloat, u32 *pSurfFlagsWord) {
    f32 hitPointVec[16];
    f32 hitPointVecB[16];
    f32 dot;
    f32 neg_dot;
    f32 scale;
    f32 d;
    f32 push;
    SithAiVelVectorState *velVectorState;

    if (pThing->state_5 != SITH_MT_PHYSICS) {
        return 0;
    }

    dot = (pThing->moveDir.x * pHitNorm->x) + (pThing->moveDir.y * pHitNorm->y) + (pThing->moveDir.z * pHitNorm->z);
    velVectorState = (SithAiVelVectorState *)&pThing->flags3U.flags3;
    neg_dot = -dot;
    neg_dot = ((neg_dot < 0.0f ? -neg_dot : neg_dot) > 0.00001f) ? neg_dot : 0.0f;

    if (neg_dot <= 0.0f) {
        return 0;
    }

    scale = 1.0001f;
    if (velVectorState->flags_u32 & 0x20) {
        scale = 1.9f;
    }

    if ((colDistanceFloat == 0.0f) && (sithCollision_bConsecutiveSurfaceHit != 0)) {
        f32 d3;
        neg_dot = -((pThing->moveDir.x * pHitNorm->x) + (pThing->moveDir.y * pHitNorm->y) + (pThing->moveDir.z * pHitNorm->z));
        if (!(neg_dot > 0.0f)) {
            return 0;
        }
        pThing->moveDir.x += pHitNorm->x * neg_dot;
        pThing->moveDir.y += pHitNorm->y * neg_dot;
        pThing->moveDir.z += pHitNorm->z * neg_dot;

        d = -((velVectorState->flags_rd_vector3.x * pHitNorm->x) + (velVectorState->flags_rd_vector3.y * pHitNorm->y) + (velVectorState->flags_rd_vector3.z * pHitNorm->z));
        if (((velVectorState->flags_u32 >> 0x19) & 1) && (pSurfFlagsWord != (u32 *)0) && (*pSurfFlagsWord & 0x20000)) {
            f32 t = (pHitNorm->x * (velVectorState->flags_rd_vector3.x - def_plane_org_x.x)) +
                    (pHitNorm->y * (velVectorState->flags_rd_vector3.y - def_plane_org_x.y)) +
                    (pHitNorm->z * (velVectorState->flags_rd_vector3.z - def_plane_org_x.z));
            f32 denom = (pHitNorm->x * def_plane_nrm_x.x) +
                        (pHitNorm->y * def_plane_nrm_x.y) +
                        (pHitNorm->z * def_plane_nrm_x.z);
            f32 neg_t;
            if (denom != 0.0f) {
                t /= denom;
            } else {
                t = 0.0f;
            }
            neg_t = -t;
            hitPointVec[0] = velVectorState->flags_rd_vector3.x + (def_plane_nrm_x.x * neg_t);
            hitPointVec[1] = velVectorState->flags_rd_vector3.y + (def_plane_nrm_x.y * neg_t);
            hitPointVec[2] = velVectorState->flags_rd_vector3.z + (def_plane_nrm_x.z * neg_t);
            vec3_normalize((rdVector3 *)hitPointVec);
            hitPointVec[0] *= vec3_length(&velVectorState->flags_rd_vector3);
            hitPointVec[1] *= vec3_length(&velVectorState->flags_rd_vector3);
            hitPointVec[2] *= vec3_length(&velVectorState->flags_rd_vector3);
            velVectorState->flags_rd_vector3.x = hitPointVec[0];
            velVectorState->flags_rd_vector3.y = hitPointVec[1];
            velVectorState->flags_rd_vector3.z = hitPointVec[2];
        } else {
            velVectorState->flags_rd_vector3.x += pHitNorm->x * d;
            velVectorState->flags_rd_vector3.y += pHitNorm->y * d;
            velVectorState->flags_rd_vector3.z += pHitNorm->z * d;
        }

        d3 = -((pHitNorm->x * collision_hit_normal_vec3.x) + (pHitNorm->y * collision_hit_normal_vec3.y) + (pHitNorm->z * collision_hit_normal_vec3.z));
        collision_hit_normal_vec3.x += pHitNorm->x * d3;
        collision_hit_normal_vec3.y += pHitNorm->y * d3;
        collision_hit_normal_vec3.z += pHitNorm->z * d3;
        vec3_normalize(((rdVector3 *)(&collision_hit_normal_vec3)));

        d = -((collision_hit_normal_vec3.x * velVectorState->flags_rd_vector3.x) + (collision_hit_normal_vec3.y * velVectorState->flags_rd_vector3.y) + (collision_hit_normal_vec3.z * velVectorState->flags_rd_vector3.z));
        velVectorState->flags_rd_vector3.x += collision_hit_normal_vec3.x * d;
        velVectorState->flags_rd_vector3.y += collision_hit_normal_vec3.y * d;
        velVectorState->flags_rd_vector3.z += collision_hit_normal_vec3.z * d;

        neg_dot = -((collision_hit_normal_vec3.x * pThing->moveDir.x) + (collision_hit_normal_vec3.y * pThing->moveDir.y) + (collision_hit_normal_vec3.z * pThing->moveDir.z));
        if (!(neg_dot > 0.0f)) {
            return 1;
        }
        pThing->moveDir.x += collision_hit_normal_vec3.x * neg_dot;
        pThing->moveDir.y += collision_hit_normal_vec3.y * neg_dot;
        pThing->moveDir.z += collision_hit_normal_vec3.z * neg_dot;
    }

    collision_hit_normal_vec3.x = pHitNorm->x;
    collision_hit_normal_vec3.y = pHitNorm->y;
    collision_hit_normal_vec3.z = pHitNorm->z;
    {
        d = -((velVectorState->flags_rd_vector3.x * pHitNorm->x) + (velVectorState->flags_rd_vector3.y * pHitNorm->y) + (velVectorState->flags_rd_vector3.z * pHitNorm->z));
        sithCollision_bConsecutiveSurfaceHit = 1;
        if (d > 0.0f) {
            if (((velVectorState->flags_u32 >> 0x19) & 1) && (pSurfFlagsWord != (u32 *)0) && (*pSurfFlagsWord & 0x20000)) {
                f32 t = (pHitNorm->x * (velVectorState->flags_rd_vector3.x - def_plane_org_x.x)) +
                        (pHitNorm->y * (velVectorState->flags_rd_vector3.y - def_plane_org_x.y)) +
                        (pHitNorm->z * (velVectorState->flags_rd_vector3.z - def_plane_org_x.z));
                f32 denom = (pHitNorm->x * def_plane_nrm_x.x) +
                            (pHitNorm->y * def_plane_nrm_x.y) +
                            (pHitNorm->z * def_plane_nrm_x.z);
                f32 neg_t;
                if (denom != 0.0f) {
                    t /= denom;
                } else {
                    t = 0.0f;
                }
                neg_t = -t;
                hitPointVecB[0] = velVectorState->flags_rd_vector3.x + (def_plane_nrm_x.x * neg_t);
                hitPointVecB[1] = velVectorState->flags_rd_vector3.y + (def_plane_nrm_x.y * neg_t);
                hitPointVecB[2] = velVectorState->flags_rd_vector3.z + (def_plane_nrm_x.z * neg_t);
                vec3_normalize((rdVector3 *)hitPointVecB);
                hitPointVecB[0] *= vec3_length(&velVectorState->flags_rd_vector3);
                hitPointVecB[1] *= vec3_length(&velVectorState->flags_rd_vector3);
                hitPointVecB[2] *= vec3_length(&velVectorState->flags_rd_vector3);
                velVectorState->flags_rd_vector3.x = hitPointVecB[0];
                velVectorState->flags_rd_vector3.y = hitPointVecB[1];
                velVectorState->flags_rd_vector3.z = hitPointVecB[2];
            } else {
                push = d * scale;
                velVectorState->flags_rd_vector3.x += pHitNorm->x * push;
                velVectorState->flags_rd_vector3.y += pHitNorm->y * push;
                velVectorState->flags_rd_vector3.z += pHitNorm->z * push;
            }
        }
    }
    {
        push = neg_dot * scale;
        pThing->moveDir.x += pHitNorm->x * push;
        pThing->moveDir.y += pHitNorm->y * push;
        pThing->moveDir.z += pHitNorm->z * push;
    }
    return 1;
}
/* --- member 15: sithCollision_CheckDistance --- */


f32 sithCollision_CheckDistance(SithThing *pOwnerThing, s32 rayDirVecPtrWord) {
    f32 scale = (f32)(pOwnerThing->movesizeU.movesize) * F5_INV_FX12_F;
    f32 min_d = 10.0f;
    Rs3dDrawSlot *slot;

    sithCollision_SearchForCollisions(pOwnerThing->inSector.pInSector, pOwnerThing, ((rdVector3 *)&pOwnerThing->pos), rayDirVecPtrWord, min_d, scale, 0x210);
    while ((slot = sithCollision_PopStack()) != (Rs3dDrawSlot *)0) {
        u8 idx = slot->hit_kind_view.kind;
        if (idx & 2) {
            if (*((s32 *)slot->hit_surf_view.surf) & 1) {
                if (slot->dist < min_d) {
                    min_d = slot->dist;
                }
            }
        } else if ((idx & 1) && slot->hit_actor_view.actor_s != (s32)pOwnerThing) {
            if (((s32 *)slot->hit_surf_view.surf) == (s32 *)0) {
                rs3d_draw_slot_idx -= 1;
                return 100.0f;
            }
            if (!((slot->normal.x * def_plane_nrm_x.x +
                   slot->normal.y * def_plane_nrm_x.y +
                   slot->normal.z * def_plane_nrm_x.z) < 0.6f)) {
                if (slot->dist < min_d) {
                    min_d = slot->dist;
                }
            }
        }
    }
    rs3d_draw_slot_idx -= 1;
    return min_d;
}
/* --- member 16: sithCollision_ThingCollisionHandler --- */
/* MATCHING TIER-1 C FUNCTION: sithCollision_ThingCollisionHandler (profile=gcc295_w32_o2_r4k_asn64_fnoalias) */
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  u8 pad00[0x14];
  f32 dist;
  Vec3 normal;
} HitInfo;
s32 sithCollision_ThingCollisionHandler(void *arg0_v, void *arg1_v, void *arg2_v, u8 bSecondThingIsSource) {
    SithThing *pSrcThing = (SithThing *)arg0_v;
    SithThing *pThingCollided = (SithThing *)arg1_v;
    HitInfo *pCollision = (HitInfo *)arg2_v;
  SithVec3Padded normal;
  SithVec3Padded imp_a;
  SithVec3Padded imp_b;
  SithVec3Padded tmp_v1;
  SithVec3Padded tmp_v2;
  u8 do_push;
  SithThing *a;
  SithThing *b;
  u8 pa;
  u8 pb;
  if ((((pSrcThing->type == SITH_THING_COG) && (pThingCollided->type == SITH_THING_COG)) && (!(pSrcThing->flagsU.flags & SITH_TF_MOVABLE))) && (!(pThingCollided->flagsU.flags & SITH_TF_MOVABLE)))
  {
    return 0;
  }
  normal.x = pCollision->normal.x;
  normal.y = pCollision->normal.y;
  normal.z = pCollision->normal.z;
  if (bSecondThingIsSource != 0)
  {
    a = pThingCollided;
    b = pSrcThing;
  }
  else
  {
    a = pSrcThing;
    b = pThingCollided;
  }
  if ((a->type != SITH_THING_ITEM) && (a->flagsU.flags & SITH_TF_COGLINKED))
  {
    sithCog_ThingSendMessageEx(a, b, SITHCOG_MSG_TOUCHED, 0, 0, 0, 0);
  }
  if ((b->type != SITH_THING_ITEM) && (b->flagsU.flags & SITH_TF_COGLINKED))
  {
    sithCog_ThingSendMessageEx(b, a, SITHCOG_MSG_TOUCHED, 0, 0, 0, 0);
  }
  if ((a->type == SITH_THING_PLAYER) && (b->type == SITH_THING_ITEM))
  {
    return 1;
  }
  if (b->flagsU.flags & SITH_TF_JEEPSTOP)
  {
    if ((a->type == SITH_THING_PLAYER) && (a->flags3U.flags3 & SITH_PF_JEEP))
    {
      tmp_v1.x = b->orient.rvec.y;
      tmp_v1.y = b->orient.lvec.y;
      tmp_v1.z = b->orient.uvec.y;
      if ((((tmp_v1.x * a->physVelX) + (tmp_v1.y * a->physVelY)) + (tmp_v1.z * a->physVelZ)) >= 0.0f)
      {
        return 0;
      }
    }
    else
    {
      return 0;
    }
  }
  pa = a->state_5;
  if ((pa != 1) || (a->physMass == 0.0f))
  {
    pb = b->state_5;
    if ((pb == 1) && (b->physMass != 0.0f))
    {
      f32 dot;
      if (b->flags3U.flags3 & SITH_PF_MINECAR)
      {
        sithPhysics_ResetThingMovement(b);
        return 0;
      }
      if ((((b->pAttachedThing != 0) && (F5_PTR(SithThing, b->pAttachedThing)->attachFlags & 0x40)) || (b->attachFlags & 0x40)) && (a->mode_code_u8_field_9 == 0x11))
      {
        return 0;
      }
      dot = ((a->moveDir.x * normal.x) + (a->moveDir.y * normal.y)) + (a->moveDir.z * normal.z);
      dot = ((dot < 0.0f) ? ((-dot) > 0.00001f) : (dot > 0.00001f)) ? (dot) : (0.0f);
      if (dot >= 0.0f)
      {
        return 0;
      }
      {
        f32 push = -dot;
        f32 moved;
        push *= 1.0001f;
        tmp_v1.x = -normal.x;
        tmp_v1.y = -normal.y;
        tmp_v1.z = -normal.z;
        moved = sithCollision_MoveThing(b, (Vec3 *) (&tmp_v1), push, 0);
        if (moved < push)
        {
          if (!(a->flagsU.flags & SITH_TF_NOCRUSH))
          {
            sithThing_DamageThing(b, a, (push - moved) * 100.0f, 1);
          }
          a->moveDir.z = 0.0f;
          a->moveDir.y = 0.0f;
          a->moveDir.x = 0.0f;
        }
      }
      return 1;
    }
    return 1;
  }
  pb = b->state_5;
  if ((pb != pa) || (b->physMass == 0.0f))
  {
    f32 vz = a->physVelZ;
    f32 vn = -(((a->physVelX * normal.x) + (a->physVelY * normal.y)) + (vz * normal.z));
    u32 pflags = a->flags3U.flags3;
    if (pflags & SITH_PF_MINECAR)
    {
      if (a->controlType == 2)
      {
        sithCog_ThingSendMessageEx(a, (void *) 0, SITHCOG_MSG_BLOCKED, 0, 0, 0, 0);
      }
      sithPhysics_ResetThingMovement(a);
      return 1;
    }
    if ((((*((u32 *) (&a->type))) & F5_BE_BYTES32(0xFF0000FF)) == F5_BE_BYTES32(0x0A00000F)) && (!(pflags & SITH_PF_VEHICLE_MASK)))
    {
      if (bSecondThingIsSource == 0)
      {
        pSrcThing->physVelX = ((((f32) rand_next()) * 0.00003051f) - 0.5f) * 0.3f;
        pSrcThing->physVelY = ((((f32) rand_next()) * 0.00003051f) - 0.5f) * 0.3f;
        pSrcThing->physVelZ = (((f32) rand_next()) * 0.00003051f) * 0.3f;
      }
      else
      {
        pThingCollided->physVelX = ((((f32) rand_next()) * 0.00003051f) - 0.5f) * 0.3f;
        pThingCollided->physVelY = ((((f32) rand_next()) * 0.00003051f) - 0.5f) * 0.3f;
        pThingCollided->physVelZ = (((f32) rand_next()) * 0.00003051f) * 0.3f;
      }
    }
    if ((((a->pAttachedThing != 0) && (F5_PTR(SithThing, a->pAttachedThing)->attachFlags & 0x40)) || (a->attachFlags & 0x40)) && (a->mode_code_u8_field_9 == 0x11))
    {
      return 0;
    }
    if (sithCollision_CollideHurt(a, (Vec3 *) (&normal), pCollision->dist, (void *) 0) == 0)
    {
      return 0;
    }
    if ((vn > 0.15f) | (vz < (-0.15f)))
    {
      f32 avz = fabsf(vz);
      vn = (avz < vn) ? (vn) : (avz);
      if ((a->type == SITH_THING_PLAYER) && (!(a->flags3U.flags3 & SITH_PF_VEHICLE_MASK)))
      {
        if ((pSrcThing->attachFlags == 0) & (vn >= 1.45f))
        {
          if (vn >= 1.65f)
          {
            if (!(pSrcThing->flags2U.flags2 & SITH_AF_INVULNERABLE))
            {
              sithActor_KillActor(pSrcThing, pSrcThing, 1);
            }
          }
          else
            if (vn >= 1.55f)
          {
            sithThing_DamageThing(pSrcThing, pSrcThing, 500.0f, 1);
          }
          else
          {
            sithThing_DamageThing(pSrcThing, pSrcThing, 200.0f, 1);
          }
          if (pSrcThing->count_s32 != 0)
          {
            sithSoundClass_PlayModeRandom(pSrcThing, SITHSOUNDCLASS_LANDHURT);
          }
        }
      }
      vn = (vn > 1.0f) ? (1.0f) : (vn);
      if (b->flagsU.flags & SITH_TF_METAL)
      {
        sithSoundClass_PlayModeFirstEx(a, SITHSOUNDCLASS_HITMETAL, vn);
      }
      else
        if (b->flagsU.flags & SITH_TF_EARTH)
      {
        sithSoundClass_PlayModeFirstEx(a, SITHSOUNDCLASS_HITEARTH, vn);
      }
      else
        if (!(b->flagsU.flags & SITH_TF_NOSOUND))
      {
        sithSoundClass_PlayModeFirstEx(a, SITHSOUNDCLASS_HITHARD, vn);
      }
    }
    return 1;
  }
  else
  {
    f32 va;
    f32 vb;
    f32 vrel;
    f32 ma;
    f32 mb;
    f32 k;
    do_push = pb;
    va = -(((a->physVelX * normal.x) + (a->physVelY * normal.y)) + (a->physVelZ * normal.z));
    vb = ((b->physVelX * normal.x) + (b->physVelY * normal.y)) + (b->physVelZ * normal.z);
    vrel = va + vb;
    ma = a->physMass;
    mb = b->physMass;
    vrel = ((vrel < 0.0f) ? ((-vrel) > 0.00001f) : (vrel > 0.00001f)) ? (vrel) : (0.0f);
    if (vrel <= 0.0f)
    {
      return 0;
    }
    if (!(a->flags3U.flags3 & SITH_PF_SURFACEBOUNCE))
    {
      vrel *= 0.5f;
    }
    if (!(b->flags3U.flags3 & SITH_PF_SURFACEBOUNCE))
    {
      vrel *= 0.5f;
    }
    k = (2.0f * (ma * mb)) / (ma + mb);
    imp_a.x = (normal.x * vrel) * k;
    imp_a.y = (normal.y * vrel) * k;
    imp_a.z = (normal.z * vrel) * k;
    imp_b.x = -imp_a.x;
    imp_b.y = -imp_a.y;
    imp_b.z = -imp_a.z;
    if ((a->state_5 == 1) && (a->flags3U.flags3 & (SITH_PF_MINECAR | SITH_PF_JEEP)))
    {
      sithCollision_VehicleCollisionHandler(a, b, (Vec3 *) (&imp_a), (Vec3 *) (&imp_b), &do_push, (Vec3 *) (&normal), va, vb);
    }
    else
      if ((b->state_5 == 1) && (b->flags3U.flags3 & (SITH_PF_MINECAR | SITH_PF_JEEP)))
    {
      sithCollision_VehicleCollisionHandler(a, b, (Vec3 *) (&imp_a), (Vec3 *) (&imp_b), &do_push, (Vec3 *) (&normal), va, vb);
    }
    else
      if (((a->pAttachedThing != 0) && (0x40 & F5_PTR(SithThing, a->pAttachedThing)->attachFlags)) || (a->attachFlags & 0x40))
    {
      f32 d;
      tmp_v2.x = b->orient.rvec.y;
      tmp_v2.y = b->orient.lvec.y;
      tmp_v2.z = b->orient.uvec.y;
      d = ((tmp_v2.x * normal.x) + (tmp_v2.y * normal.y)) + (tmp_v2.z * normal.z);
      if (d < 0.0f)
      {
        d = -d;
      }
      {
        f32 nv;
        vrel = vec3_length(&b->physThrustX) * frame_dt;
        vrel *= d;
        vrel += va + vb;
        nv = -vrel;
        imp_b.x = normal.x * (nv * b->physMass);
        imp_b.y = normal.y * (nv * b->physMass);
        imp_b.z = normal.z * (nv * b->physMass);
        imp_b.x *= 1.2f;
        imp_b.y *= 1.2f;
        imp_b.z *= 1.2f;
        imp_a.z = 0.0f;
        imp_a.y = 0.0f;
        imp_a.x = 0.0f;
        do_push = 0;
      }
    }
    else
      if (((b->pAttachedThing != 0) && (F5_PTR(SithThing, b->pAttachedThing)->attachFlags & 0x40)) || (b->attachFlags & 0x40))
    {
      f32 d;
      tmp_v2.x = a->orient.rvec.y;
      tmp_v2.y = a->orient.lvec.y;
      tmp_v2.z = a->orient.uvec.y;
      d = ((tmp_v2.x * normal.x) + (tmp_v2.y * normal.y)) + (tmp_v2.z * normal.z);
      if (d < 0.0f)
      {
        d = -d;
      }
      vrel = vec3_length(&a->physThrustX) * frame_dt;
      vrel *= d;
      vrel += va + vb;
      imp_a.x = normal.x * (vrel * a->physMass);
      imp_a.y = normal.y * (vrel * a->physMass);
      imp_a.z = normal.z * (vrel * a->physMass);
      imp_a.x *= 1.2f;
      imp_a.y *= 1.2f;
      imp_a.z *= 1.2f;
      imp_b.z = 0.0f;
      imp_b.y = 0.0f;
      imp_b.x = 0.0f;
    }
    sithPhysics_ApplyForce(a, (Vec3 *) (&imp_a));
    sithPhysics_ApplyForce(b, (Vec3 *) (&imp_b));
    if (do_push != 0)
    {
      return sithCollision_CollideHurt(a, (Vec3 *) (&normal), pCollision->dist, (void *) 0);
    }
    return 0;
  }
}

/* --- member 17: sithCollision_CheckPathClear --- */


s32 sithCollision_CheckPathClear(s32 slotIdWord, rdVector3 *pStartVec, rdVector3 *pEndVec, f32 moveDistFloat, s32 submitFlagWord) {
    SithVec3Padded deltaVec;

    sithCollision_bFoundHit = 0;
    if (pStartVec->x != pEndVec->x || pStartVec->y != pEndVec->y || pStartVec->z != pEndVec->z) {
        s32 idx;
        Rs3dDrawSlot *slot;
        deltaVec.x = pEndVec->x - pStartVec->x;
        deltaVec.y = pEndVec->y - pStartVec->y;
        deltaVec.z = pEndVec->z - pStartVec->z;
        g_sithCollision_lastProbeDist = vec3_normalize(&deltaVec);
        idx = slotIdWord;
        sithCollision_SearchForCollisions(((u32)idx), 0, pStartVec, &deltaVec, g_sithCollision_lastProbeDist, moveDistFloat, submitFlagWord);
        while ((slot = sithCollision_PopStack()) != 0) {
            u8 flags = slot->hit_kind_view.kind;
            if (flags & 0x20) {
                idx = ((s32)F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors) + ((slot->sector_id_view.h.flags_u16 & 0xFFF) << 6);
                continue;
            }
            if (flags & 1) {
                SithThing *a;
                if (slot->dist == 0.0f) {
                    continue;
                }
                a = ((SithThing *)slot->hit_actor_view.actor);
                if (a == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing) || a->type == SITH_THING_ITEM || a->type == SITH_THING_CORPSE || a->type == SITH_THING_WEAPON || a->collide_size_q12 < 0x199) {
                    continue;
                }
            hit:
                sithCollision_bFoundHit = 1;
                break;
            } else if (flags & 2) {
                goto hit;
            }
        }
        rs3d_draw_slot_idx -= 1;
        if (sithCollision_bFoundHit != 0) {
            pEndVec->x = pStartVec->x + deltaVec.x * (slot->dist - 0.00001f);
            pEndVec->y = pStartVec->y + deltaVec.y * (slot->dist - 0.00001f);
            pEndVec->z = pStartVec->z + deltaVec.z * (slot->dist - 0.00001f);
            g_sithCollision_lastProbeDist = slot->dist;
        }
        return idx;
    }
    return slotIdWord;
}
/* --- member 18: sithCollision_VehicleCollisionHandler --- */


void sithCollision_VehicleCollisionHandler(SithThing *pThing, SithThing *pHitThing, f32 *pForce, f32 *pImpactForce, u8 *pAuxFlagByte, f32 *pHitNormal, f32 impactSpeed, f32 hitImpactSpeed) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    SithVec3Padded vD0;
    SithVec3Padded vecBuf3;
    SithVec3Padded vecBuf4;
    s32 is_a0;
    f32 v;

    if ((pThing->state_5 == SITH_MT_PHYSICS) && (pThing->flags3U.flags3_s & SITH_PF_MINECAR)) {
        is_a0 = 1;
    } else if ((pHitThing->state_5 == SITH_MT_PHYSICS) && (pHitThing->flags3U.flags3_s & SITH_PF_MINECAR)) {
        is_a0 = 0;
    } else if ((pThing->state_5 == SITH_MT_PHYSICS) && (pThing->flags3U.flags3_s & SITH_PF_JEEP)) {
        is_a0 = 1;
    } else {
        is_a0 = 0;
    }

    if (is_a0) {
        pForce[0] = pForce[1] = pForce[2] = 0.0f;
        *pAuxFlagByte = 0;
        if ((pHitThing->state_5 == SITH_MT_PHYSICS) && (pHitThing->flags3U.flags3_s & SITH_PF_JEEP)) {
            f32 dot;
            f32 imp;
            vecBuf3.x = pHitThing->orient.rvec.y;
            vecBuf3.y = pHitThing->orient.lvec.y;
            vecBuf3.z = pHitThing->orient.uvec.y;
            dot = vecBuf3.x * pHitNormal[0] + vecBuf3.y * pHitNormal[1] + vecBuf3.z * pHitNormal[2];
            if (dot < 0.0f) {
                dot = -dot;
            }
            v = vec3_length(((rdVector3 *)&pHitThing->physThrustX)) * frame_dt;
            v *= dot;
            v += impactSpeed + hitImpactSpeed;
            imp = -v;
            pImpactForce[0] = pHitNormal[0] * (imp * pHitThing->physMass);
            pImpactForce[1] = pHitNormal[1] * (imp * pHitThing->physMass);
            pImpactForce[2] = pHitNormal[2] * (imp * pHitThing->physMass);
            pImpactForce[0] *= g_sithCollision_vehicleBumpImpulseScale;
            pImpactForce[1] *= g_sithCollision_vehicleBumpImpulseScale;
            pImpactForce[2] *= g_sithCollision_vehicleBumpImpulseScale;
            sithSoundClass_PlayModeFirstEx(pThing, SITHSOUNDCLASS_HITMETAL, 1.0f);
        } else if (pHitThing->type == SITH_THING_PLAYER) {
            f32 dz = pHitThing->pos.z - pThing->pos.z;
            f32 h0;
            f32 h1;
            if (dz > sithCollision_vehicleMaxActorDz) {
                return;
            }
            vecBuf3.x = pHitThing->pos.x - pThing->pos.x;
            vecBuf3.y = pHitThing->pos.y - pThing->pos.y;
            vecBuf3.z = dz;
            h0 = sithPhysics_GetThingHeight(pThing);
            h1 = sithPhysics_GetThingHeight(pHitThing);
            vecBuf3.z += h0 - h1;
            vec3_normalize((rdVector3 *)&vecBuf3);
            math_scalar_util_2((rdVector3 *)&vecBuf0, ((rdVector3 *)&pThing->physVelX));
            if ((vecBuf0.x * vecBuf3.x + vecBuf0.y * vecBuf3.y + vecBuf0.z * vecBuf3.z) < sithCollision_vehicleHitDot) {
                return;
            }
            if (vec3_length(((rdVector3 *)&pThing->physVelX)) < sithCollision_vehicleMinSpeed) {
                return;
            }
            {
                f32 spd = vec3_length(((rdVector3 *)&pThing->physVelX));
                f32 cl = (spd < 0.0f) ? 0.0f : ((spd > sithCollision_vehicleMaxImpactSpeed) ? sithCollision_vehicleMaxImpactSpeed : spd);
                pImpactForce[2] = cl * g_sithCollision_vehicleHitLiftVelScale * pHitThing->physMass;
                sithThing_DetachThing(pHitThing);
                vecBuf1.x = pHitThing->orient.rvec.z;
                vecBuf1.y = pHitThing->orient.lvec.z;
                vecBuf1.z = pHitThing->orient.uvec.z;
                vD0.x = pHitNormal[1] * vecBuf1.z - pHitNormal[2] * vecBuf1.y;
                vD0.y = pHitNormal[2] * vecBuf1.x - pHitNormal[0] * vecBuf1.z;
                vD0.z = pHitNormal[0] * vecBuf1.y - pHitNormal[1] * vecBuf1.x;
                vec3_normalize((rdVector3 *)&vD0);
                pHitThing->orient.rvec.y = pHitNormal[0];
                pHitThing->orient.lvec.y = pHitNormal[1];
                pHitThing->orient.uvec.y = pHitNormal[2];
                pHitThing->orient.rvec.x = vD0.x;
                pHitThing->orient.lvec.x = vD0.y;
                pHitThing->orient.uvec.x = vD0.z;
                sithThing_DamageThing(pHitThing, pThing, pHitThing->maxHealth + 1.0f, 0x02000000U);
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_HITHARD);
                if (pImpactForce[2] < 0.0f) {
                    pImpactForce[2] = 0.0f;
                }
                pImpactForce[0] *= g_sithCollision_vehicleHitDampScale;
                pImpactForce[1] *= g_sithCollision_vehicleHitDampScale;
                pImpactForce[2] *= g_sithCollision_vehicleHitDampScale;
            }
        } else if (pHitThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RUNOVER) {
            pImpactForce[0] = pImpactForce[1] = pImpactForce[2] = 0.0f;
        } else if (pHitThing->type == SITH_THING_ACTOR) {
            if ((pHitThing->physMass <= 75.0f) || ((vec3_length((rdVector3 *)pImpactForce) / pHitThing->physMass) >= sithCollision_vehicleDamageSpeed)) {
                f32 spd = vec3_length(((rdVector3 *)&pThing->physVelX));
                f32 cl = (spd < 0.0f) ? 0.0f : ((spd > sithCollision_vehicleMaxImpactSpeed) ? sithCollision_vehicleMaxImpactSpeed : spd);
                pImpactForce[2] = cl * g_sithCollision_vehicleHitLiftVelScale * pHitThing->physMass;
                sithThing_DetachThing(pHitThing);
                vecBuf1.x = pHitThing->orient.rvec.z;
                vecBuf1.y = pHitThing->orient.lvec.z;
                vecBuf1.z = pHitThing->orient.uvec.z;
                vD0.x = pHitNormal[1] * vecBuf1.z - pHitNormal[2] * vecBuf1.y;
                vD0.y = pHitNormal[2] * vecBuf1.x - pHitNormal[0] * vecBuf1.z;
                vD0.z = pHitNormal[0] * vecBuf1.y - pHitNormal[1] * vecBuf1.x;
                vec3_normalize((rdVector3 *)&vD0);
                pHitThing->orient.rvec.y = pHitNormal[0];
                pHitThing->orient.lvec.y = pHitNormal[1];
                pHitThing->orient.uvec.y = pHitNormal[2];
                pHitThing->orient.rvec.x = vD0.x;
                pHitThing->orient.lvec.x = vD0.y;
                pHitThing->orient.uvec.x = vD0.z;
                sithThing_DamageThing(pHitThing, pThing, pHitThing->maxHealth + 1.0f, 0x02000000U);
                if (pThing->flags3U.flags3_s & SITH_PF_JEEP) {
                    sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_LWALKSNOW);
                }
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_HITHARD);
            } else {
                sithThing_DamageThing(pHitThing, pThing, sithCollision_jeepDamage, 0x02000000U);
            }
            if (pImpactForce[2] < 0.0f) {
                pImpactForce[2] = 0.0f;
            }
            pImpactForce[0] *= g_sithCollision_vehicleHitDampScale;
            pImpactForce[1] *= g_sithCollision_vehicleHitDampScale;
            pImpactForce[2] *= g_sithCollision_vehicleHitDampScale;
        }
    } else {
        pImpactForce[0] = pImpactForce[1] = pImpactForce[2] = 0.0f;
        if ((pThing->state_5 == SITH_MT_PHYSICS) && (pThing->flags3U.flags3_s & SITH_PF_JEEP)) {
            f32 dot;
            vecBuf3.x = pThing->pos.x - pHitThing->pos.x;
            vecBuf3.y = pThing->pos.y - pHitThing->pos.y;
            vecBuf3.z = (pThing->pos.z - pHitThing->pos.z) - 0.14f;
            vec3_normalize((rdVector3 *)&vecBuf3);
            vecBuf2.x = pThing->orient.rvec.y;
            vecBuf2.y = pThing->orient.lvec.y;
            vecBuf2.z = pThing->orient.uvec.y;
            dot = vecBuf2.x * vecBuf3.x + vecBuf2.y * vecBuf3.y + vecBuf2.z * vecBuf3.z;
            if (dot < 0.0f) {
                dot = -dot;
            }
            v = vec3_length(((rdVector3 *)&pThing->physThrustX)) * frame_dt;
            v *= dot;
            v += impactSpeed + hitImpactSpeed;
            pForce[0] = vecBuf3.x * (v * pThing->physMass);
            pForce[1] = vecBuf3.y * (v * pThing->physMass);
            pForce[2] = vecBuf3.z * (v * pThing->physMass);
            pForce[0] *= g_sithCollision_vehicleBumpImpulseScale;
            pForce[1] *= g_sithCollision_vehicleBumpImpulseScale;
            pForce[2] *= g_sithCollision_vehicleBumpImpulseScale;
            sithSoundClass_PlayModeFirstEx(pHitThing, SITHSOUNDCLASS_HITMETAL, 1.0f);
        } else if (pThing->type == SITH_THING_PLAYER) {
            f32 dz = pThing->pos.z - pHitThing->pos.z;
            f32 h1;
            f32 h0;
            if (dz > sithCollision_vehicleMaxActorDz) {
                return;
            }
            vecBuf4.x = pThing->pos.x - pHitThing->pos.x;
            vecBuf4.y = pThing->pos.y - pHitThing->pos.y;
            vecBuf4.z = dz;
            h1 = sithPhysics_GetThingHeight(pHitThing);
            h0 = sithPhysics_GetThingHeight(pThing);
            vecBuf4.z += h1 - h0;
            vec3_normalize((rdVector3 *)&vecBuf4);
            math_scalar_util_2((rdVector3 *)&vecBuf0, ((rdVector3 *)&pHitThing->physVelX));
            if ((vecBuf0.x * vecBuf4.x + vecBuf0.y * vecBuf4.y + vecBuf0.z * vecBuf4.z) < sithCollision_vehicleHitDot) {
                return;
            }
            if (vec3_length(((rdVector3 *)&pHitThing->physVelX)) < sithCollision_vehicleMinSpeed) {
                return;
            }
            {
                f32 spd = vec3_length(((rdVector3 *)&pHitThing->physVelX));
                f32 cl = (spd < 0.0f) ? 0.0f : ((spd > sithCollision_vehicleMaxImpactSpeed) ? sithCollision_vehicleMaxImpactSpeed : spd);
                pForce[2] = cl * g_sithCollision_vehicleHitLiftVelScale * pThing->physMass;
                sithThing_DetachThing(pThing);
                vecBuf1.x = pThing->orient.rvec.z;
                vecBuf1.y = pThing->orient.lvec.z;
                vecBuf1.z = pThing->orient.uvec.z;
                vecBuf2.x = -pHitNormal[0];
                vecBuf2.y = -pHitNormal[1];
                vecBuf2.z = -pHitNormal[2];
                vD0.x = vecBuf2.y * vecBuf1.z - vecBuf2.z * vecBuf1.y;
                vD0.y = vecBuf2.z * vecBuf1.x - vecBuf2.x * vecBuf1.z;
                vD0.z = vecBuf2.x * vecBuf1.y - vecBuf2.y * vecBuf1.x;
                vec3_normalize((rdVector3 *)&vD0);
                pThing->orient.rvec.y = vecBuf2.x;
                pThing->orient.lvec.y = vecBuf2.y;
                pThing->orient.uvec.y = vecBuf2.z;
                pThing->orient.rvec.x = vD0.x;
                pThing->orient.lvec.x = vD0.y;
                pThing->orient.uvec.x = vD0.z;
                sithThing_DamageThing(pThing, pHitThing, pThing->maxHealth + 1.0f, 0x02000000U);
                sithSoundClass_PlayModeRandom(pHitThing, SITHSOUNDCLASS_HITHARD);
                if (pForce[2] < 0.0f) {
                    pForce[2] = 0.0f;
                }
                pForce[0] *= g_sithCollision_vehicleHitDampScale;
                pForce[1] *= g_sithCollision_vehicleHitDampScale;
                pForce[2] *= g_sithCollision_vehicleHitDampScale;
            }
        } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RUNOVER) {
            pForce[0] = pForce[1] = pForce[2] = 0.0f;
        } else if (pThing->type == SITH_THING_ACTOR) {
            if ((pThing->physMass <= 75.0f) || ((vec3_length((rdVector3 *)pForce) / pThing->physMass) >= sithCollision_vehicleDamageSpeed)) {
                f32 spd = vec3_length(((rdVector3 *)&pHitThing->physVelX));
                f32 cl = (spd < 0.0f) ? 0.0f : ((spd > sithCollision_vehicleMaxImpactSpeed) ? sithCollision_vehicleMaxImpactSpeed : spd);
                pForce[2] = cl * g_sithCollision_vehicleHitLiftVelScale * pThing->physMass;
                sithThing_DetachThing(pThing);
                vecBuf1.x = pThing->orient.rvec.z;
                vecBuf1.y = pThing->orient.lvec.z;
                vecBuf1.z = pThing->orient.uvec.z;
                vecBuf2.x = -pHitNormal[0];
                vecBuf2.y = -pHitNormal[1];
                vecBuf2.z = -pHitNormal[2];
                vD0.x = vecBuf2.y * vecBuf1.z - vecBuf2.z * vecBuf1.y;
                vD0.y = vecBuf2.z * vecBuf1.x - vecBuf2.x * vecBuf1.z;
                vD0.z = vecBuf2.x * vecBuf1.y - vecBuf2.y * vecBuf1.x;
                vec3_normalize((rdVector3 *)&vD0);
                pThing->orient.rvec.y = vecBuf2.x;
                pThing->orient.lvec.y = vecBuf2.y;
                pThing->orient.uvec.y = vecBuf2.z;
                pThing->orient.rvec.x = vD0.x;
                pThing->orient.lvec.x = vD0.y;
                pThing->orient.uvec.x = vD0.z;
                sithThing_DamageThing(pThing, pHitThing, pThing->maxHealth + 1.0f, 0x02000000U);
                if (pHitThing->flags3U.flags3_s & SITH_PF_JEEP) {
                    sithSoundClass_PlayModeFirst(pHitThing, SITHSOUNDCLASS_LWALKSNOW);
                }
                sithSoundClass_PlayModeRandom(pHitThing, SITHSOUNDCLASS_HITHARD);
            } else {
                sithThing_DamageThing(pThing, pHitThing, sithCollision_jeepDamage, 0x02000000U);
            }
            if (pForce[2] < 0.0f) {
                pForce[2] = 0.0f;
            }
            pForce[0] *= g_sithCollision_vehicleHitDampScale;
            pForce[1] *= g_sithCollision_vehicleHitDampScale;
            pForce[2] *= g_sithCollision_vehicleHitDampScale;
        }
    }
}

/* --- member 19: sithCollision_FindSectorInRadiusByTrace --- */


void *sithCollision_FindSectorInRadiusByTrace(SithSectorRec *pRenderCtx, rdVector3 *pFromVec, rdVector3 *pToVec, f32 radiusFloat) {
    f32 deltaVecArr[15];
    Rs3dDrawSlot *claim;

#ifdef PC_PORT
    /* On N64 a NULL starting sector silently reads RDRAM physical 0; on x86-64 it faults
     * (sibling sithCollision_SearchForCollisions already returns 0 on NULL sector). */
    if (pRenderCtx == NULL) {
        return NULL;
    }
#endif
    if (pRenderCtx->flags & SITH_SECTOR_HASCOLLIDEBOX) {
        f32 valF = radiusFloat + 0.001f;
        f32 valF2 = pToVec->z;
        if ((f32)pRenderCtx->bboxMinZ * F5_INV_FX8_F < valF2 - valF) {
            f32 valF3 = pToVec->y;
            if ((f32)pRenderCtx->bboxMinY * F5_INV_FX8_F < valF3 - valF) {
                f32 valF4 = pToVec->x;
                if ((f32)pRenderCtx->bboxMinX * F5_INV_FX8_F < valF4 - valF &&
                    valF4 + valF < (f32)pRenderCtx->bboxMaxX * F5_INV_FX8_F &&
                    valF3 + valF < (f32)pRenderCtx->bboxMaxY * F5_INV_FX8_F &&
                    valF2 + valF < (f32)pRenderCtx->bboxMaxZ * F5_INV_FX8_F) {
                    sithCollision_bFoundHit = 0;
                    return pRenderCtx;
                }
            }
        }
    }
    deltaVecArr[0] = pToVec->x - pFromVec->x;
    deltaVecArr[1] = pToVec->y - pFromVec->y;
    deltaVecArr[2] = pToVec->z - pFromVec->z;
    sithCollision_SearchForCollisions(pRenderCtx, 0, pFromVec, deltaVecArr, vec3_normalize(deltaVecArr), radiusFloat, 1);
    while ((claim = sithCollision_PopStack()) != 0) {
        if (claim->hit_kind_view.kind & 0x20) {
            pRenderCtx = (SithSectorRec *)&F5_PTR(SithMtx4f, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[claim->sector_id_view.h.flags_u16 & 0xFFF];
        } else {
            pToVec->x = pFromVec->x + deltaVecArr[0] * claim->dist;
            pToVec->y = pFromVec->y + deltaVecArr[1] * claim->dist;
            pToVec->z = pFromVec->z + deltaVecArr[2] * claim->dist;
            break;
        }
    }
    rs3d_draw_slot_idx--;
    return pRenderCtx;
}
/* --- member 20: sithCollision_CheckMoveFloorFlat --- */


s32 sithCollision_CheckMoveFloorFlat(SithThing *thingPtr, rdVector3 *moveDirVec, f32 moveDist) {
    f32 downProbeDir[16];
    f32 destPos[16];
    s32 sectorResult;
    Rs3dDrawSlot *slot;

    destPos[0] = thingPtr->pos.x + moveDirVec->x * moveDist;
    destPos[1] = thingPtr->pos.y + moveDirVec->y * moveDist;
    destPos[2] = thingPtr->pos.z;
    sectorResult = sithCollision_CheckPathClear(thingPtr->inSector.sectorIndex, ((rdVector3 *)&thingPtr->pos), destPos, 0.003f, 0xA00);
    if (sithCollision_bFoundHit != 0) {
        return 0;
    }
    downProbeDir[0] = -def_plane_nrm_x.x;
    downProbeDir[1] = -def_plane_nrm_x.y;
    downProbeDir[2] = -def_plane_nrm_x.z;
    sithCollision_SearchForCollisions(((u32)sectorResult), 0, destPos, downProbeDir, sithPhysics_GetThingHeight(thingPtr) * 2.5f, 0.003f, 0xA00);
    while ((slot = sithCollision_PopStack()) != (Rs3dDrawSlot *)0) {
        u8 flags = slot->hit_kind_view.kind;
        if (flags & 2) {
            rs3d_draw_slot_idx--;
            if (slot->normal.z < 0.98f) {
                return 0;
            }
            return 1;
        }
        if ((flags & 1) && slot->hit_actor_view.actor != thingPtr && !(slot->normal.z < 0.98f)) {
            rs3d_draw_slot_idx--;
            return 1;
        }
    }
    rs3d_draw_slot_idx--;
    return 0;
}
/* --- member 21: sithCollision_IsPointInSector --- */


s32 sithCollision_IsPointInSector(s32 sectorRecHandleArg, s32 pointPtrArg) {
    f32 negPlaneNormal[16];
    s32 idx;
    s32 ret = 0;

    if (rs3d_draw_slot_idx == 2) {
        return 0;
    }
    idx = rs3d_draw_slot_idx + 1;
    rs3d_draw_slot_idx = idx;
    sithCollision_aNumSearchedSectors[idx] = 0;
    sithCollision_aNumStackEntries[idx] = 0;
    negPlaneNormal[0] = -def_plane_nrm_x.x;
    negPlaneNormal[1] = -def_plane_nrm_x.y;
    negPlaneNormal[2] = -def_plane_nrm_x.z;
    sithCollision_SearchForSurfaceCollisions(F5_PTR(void, sectorRecHandleArg), F5_PTR(void, pointPtrArg), negPlaneNormal, 100.0f, 0, 1);
    if (sithCollision_aNumSearchedSectors[rs3d_draw_slot_idx] == 0) {
        ret = 1;
    }
    rs3d_draw_slot_idx -= 1;
    return ret;
}

/* --- member 22: sithCollision_FindSectorAtThing --- */

u32 sithCollision_FindSectorAtThing(s32 boxPtrWord, s32 posPtrWord, s32 pBoxVec, f32 marginFloat) {
    SithSectorRec *box = F5_PTR(SithSectorRec, boxPtrWord);
    rdVector3 *boxVec = F5_PTR(rdVector3, pBoxVec);
    f32 boxPosYFloat;
    f32 boxPosZFloat;
    f32 expandMarginFloat;
    f32 boxPosXFloat;

#ifdef PC_PORT
    /* On N64 a NULL starting sector silently reads RDRAM physical 0; on x86-64 it faults. */
    if (box == NULL) {
        return 0;
    }
#endif
    if (box->flags & SITH_SECTOR_HASCOLLIDEBOX) {
        expandMarginFloat = marginFloat + 0.001f;
        boxPosZFloat = boxVec->z;
        if (((f32) box->bboxMinZ * F5_INV_FX8_F) < (boxPosZFloat - expandMarginFloat)) {
            boxPosYFloat = boxVec->y;
            if (((f32) box->bboxMinY * F5_INV_FX8_F) < (boxPosYFloat - expandMarginFloat)) {
                boxPosXFloat = boxVec->x;
                if ((((f32) box->bboxMinX * F5_INV_FX8_F) < (boxPosXFloat - expandMarginFloat)) && ((boxPosXFloat + expandMarginFloat) < ((f32) box->bboxMaxX * F5_INV_FX8_F)) && ((boxPosYFloat + expandMarginFloat) < ((f32) box->bboxMaxY * F5_INV_FX8_F)) && ((boxPosZFloat + expandMarginFloat) < ((f32) box->bboxMaxZ * F5_INV_FX8_F))) {
                    sithCollision_bFoundHit = 0;
                    return boxPtrWord;
                }
            }
        }
    }
    return sithCollision_CheckPathClear(boxPtrWord, F5_PTR(void, posPtrWord), F5_PTR(void, pBoxVec), marginFloat, 1);
}

/* --- member 23: sithCollision_RotateThing --- */


void sithCollision_RotateThing(SithThing *pThing, s32 pOrientWord) {
    f32 moveNormVec[16];
    f32 dirVec[16];
    SithThing *thing;

    math_scalar_util_3(((u8 *)&pThing->orient), pOrientWord, ((u8 *)&pThing->orient));
    thing = F5_PTR(SithThing, pThing->pAttachedThing);
    if (thing != (SithThing *)0) {
        do {
            dirVec[0] = thing->pos.x - pThing->pos.x;
            dirVec[1] = thing->pos.y - pThing->pos.y;
            dirVec[2] = thing->pos.z - pThing->pos.z;
            thing->orient.dvec.x = dirVec[0];
            thing->orient.dvec.y = dirVec[1];
            thing->orient.dvec.z = dirVec[2];
            sithCollision_RotateThing(thing, pOrientWord);
            if (!(thing->attachFlags & SITH_ATTACH_NOMOVE)) {
                moveNormVec[0] = thing->orient.dvec.x - dirVec[0];
                moveNormVec[1] = thing->orient.dvec.y - dirVec[1];
                moveNormVec[2] = thing->orient.dvec.z - dirVec[2];
                if (moveNormVec[0] != 0.0f || moveNormVec[1] != 0.0f || moveNormVec[2] != 0.0f) {
                    sithCollision_MoveThing(thing, moveNormVec, vec3_normalize(moveNormVec), 0);
                }
            }
            thing->orient.dvec.x = thing->orient.dvec.y = thing->orient.dvec.z = 0.0f;
            thing = F5_PTR(SithThing, thing->pNextAttachedThing);
        } while (thing != (SithThing *)0);
    }
}

/* --- member 24: sithCollision_FindWaterSector --- */


s32 sithCollision_FindWaterSector(s32 pSrcThing, s32 sectorWord, rdVector3 *pRayOriginVec, rdVector3 *pHitPosVec, f32 rayLenFloat) {
    f32 rayDirVec[16];
    Rs3dDrawSlot *slot;

    rayDirVec[0] = pHitPosVec->x - pRayOriginVec->x;
    rayDirVec[1] = pHitPosVec->y - pRayOriginVec->y;
    rayDirVec[2] = pHitPosVec->z - pRayOriginVec->z;
    sithCollision_SearchForCollisions(F5_PTR(void, sectorWord), 0, pRayOriginVec, rayDirVec, vec3_normalize(rayDirVec), rayLenFloat, 0);
    while ((slot = sithCollision_PopStack()) != (Rs3dDrawSlot *)0) {
        if (!(slot->hit_kind_view.kind & 1) || slot->hit_actor_view.actor_s != pSrcThing) {
            pHitPosVec->x = pRayOriginVec->x + rayDirVec[0] * (slot->dist - 0.001f);
            pHitPosVec->y = pRayOriginVec->y + rayDirVec[1] * (slot->dist - 0.001f);
            pHitPosVec->z = pRayOriginVec->z + rayDirVec[2] * (slot->dist - 0.001f);
            break;
        }
    }
    rs3d_draw_slot_idx--;
    return sectorWord;
}
/* --- member 25: sithCollision_CanMoveToPos --- */


s32 sithCollision_CanMoveToPos(s32 startSectorHandle, rdVector3 *startPosPtr, rdVector3 *endPosPtr, f32 moveRadiusFloat) {
    f32 normMoveVec[15];
    s32 ret = 1;
    Rs3dDrawSlot *slot;

    normMoveVec[0] = endPosPtr->x - startPosPtr->x;
    normMoveVec[1] = endPosPtr->y - startPosPtr->y;
    normMoveVec[2] = endPosPtr->z - startPosPtr->z;
    sithCollision_SearchForCollisions(F5_PTR(void, startSectorHandle), 0, startPosPtr, normMoveVec, vec3_normalize(normMoveVec), moveRadiusFloat, 0x4120);
    while ((slot = sithCollision_PopStack()) != (Rs3dDrawSlot *)0) {
        u8 idx = slot->hit_kind_view.kind;
        if ((!(idx & 1) || (*((s32 *)slot->hit_actor_view.actor) & 0x202) == 0) && !(idx & 0x20)) {
            ret = 0;
            break;
        }
    }
    rs3d_draw_slot_idx -= 1;
    return ret;
}
/* --- member 26: sithCollision_ParticleAndActorCollisionHandler --- */

s32 sithCollision_ParticleAndActorCollisionHandler(void) {
    return 1;
}

/* --- member 27: sithCollision_HasLOS --- */


s32 sithCollision_HasLOS(SithThing *pViewerThing, SithThing *pTargetThing, u8 losFlagArg) {
    f32 moveNormalVecArr[15];
    Rs3dDrawSlot *slot;
    s32 ret = 1;
    s32 flags;
    f32 len;

    moveNormalVecArr[0] = pTargetThing->pos.x - pViewerThing->pos.x;
    moveNormalVecArr[1] = pTargetThing->pos.y - pViewerThing->pos.y;
    moveNormalVecArr[2] = pTargetThing->pos.z - pViewerThing->pos.z;
    flags = !losFlagArg ? 0x6120 : 0x6020;
    len = vec3_normalize(moveNormalVecArr);
    sithCollision_SearchForCollisions(pViewerThing->inSector.pInSector, 0, ((rdVector3 *)&pViewerThing->pos), moveNormalVecArr, len, 0.0f, flags);
    while ((slot = sithCollision_PopStack()) != (Rs3dDrawSlot *)0) {
        u8 idx = slot->hit_kind_view.kind;
        if (idx & 1) {
            s32 idx2 = slot->hit_actor_view.actor_s;
            if (idx2 == (s32)pTargetThing) {
                ret = 1;
                break;
            } else if (idx2 != (s32)pViewerThing) {
                ret = 0;
                break;
            }
        } else if (!(idx & 0x20)) {
            ret = 0;
            break;
        }
    }
    rs3d_draw_slot_idx -= 1;
    return ret;
}
/* --- member 28: sithCollision_ResetCurStack --- */


void sithCollision_ResetCurStack(F5Vec3f *pSeedPosVec) {
    sithCollision_aNumSearchedSectors[rs3d_draw_slot_idx] = 0;
    sithCollision_aNumStackEntries[rs3d_draw_slot_idx] = 0;
    if (pSeedPosVec != (F5Vec3f *)0) {
        sith_collision_vec3[rs3d_draw_slot_idx].x = pSeedPosVec->x;
        sith_collision_vec3[rs3d_draw_slot_idx].y = pSeedPosVec->y;
        sith_collision_vec3[rs3d_draw_slot_idx].z = pSeedPosVec->z;
    }
}

/* --- member 29: sithCollision_PushThingCollision --- */


void sithCollision_PushThingCollision(SithThing *colliderThingPtr, f32 hitDistFloat, s32 resultKindByte, s32 unusedArg3, rdVector3 *hitPosVecPtr)
{
  s32 idx = rs3d_draw_slot_idx;
  s32 triMetaWord;
  int flagsMaskWord;
  s32 count = sithCollision_aNumSearchedSectors[idx];
  if (count != 0x20)
  {
    SithCollTriResultSlot *slot = &((SithCollTriResultSlot (*)[32])sithCollision_aCollisions)[rs3d_draw_slot_idx][count];
    slot->bEnumerated = 0;
    slot->result_kind_byte = (s8) resultKindByte;
    slot->hit_dist_float = hitDistFloat;
    slot->hit_pos_vec_ptr_rd_vector3.x = hitPosVecPtr->x;
    sithCollision_aNumSearchedSectors[rs3d_draw_slot_idx] = count + 1;
    slot->collider_thing_ptr = (s32) colliderThingPtr;
    slot->hit_pos_vec_ptr_rd_vector3.y = hitPosVecPtr->y;
    slot->tri_flags = staged_meta_u16_cell;
    slot->hit_pos_vec_ptr_rd_vector3.z = hitPosVecPtr->z;
    flagsMaskWord = 0x0FFF0000;
    triMetaWord = accepted_tri_meta_w;
    slot->tri_meta_word = triMetaWord | ((colliderThingPtr->idx << 0x10) & flagsMaskWord);
    slot->accepted_tri_nrm_x_rd_vector3.x = accepted_tri_nrm_x.x;
    slot->accepted_tri_nrm_x_rd_vector3.y = accepted_tri_nrm_x.y;
    slot->accepted_tri_nrm_x_rd_vector3.z = accepted_tri_nrm_x.z;
  }
}
/* --- member 30: sithCollision_AddSearchedSector --- */


s32 sithCollision_AddSearchedSector(s32 pSector) {
    s32 idx = rs3d_draw_slot_idx;
    s32 count = sithCollision_aNumStackEntries[idx];

    if (count == 0x18) {
        return 0;
    }
    collision_searched_sector_slots[idx].items[count] = pSector;
    sithCollision_aNumStackEntries[idx] = count + 1;
    return 1;
}

/* --- member 31: sithCollision_CheckSectorSearched --- */


s32 sithCollision_CheckSectorSearched(s32 pSector) {
    s32 idx = rs3d_draw_slot_idx;
    u32 i;
    s32 *p;

    for (i = 0; i < (u32)sithCollision_aNumStackEntries[idx]; i++) {
        if (((s32 (*)[24])collision_searched_sector_slots)[idx][i] == pSector) {
            return 1;
        }
    }
    return 0;
}

/* --- member 32: sithCollision_IsThingCollidable --- */

s32 sithCollision_IsThingCollidable(void *pThing, s32 searchFlags) {
    if ((((SithThing *)pThing)->finished_anim == SITH_COLLIDE_NONE) || (((SithThing *)pThing)->flagsU.flags_s & (SITH_TF_DESTROYED | SITH_TF_DISABLED))) {
        return 0;
    }
    if ((searchFlags & SITH_COLLSEARCH_COGONLY) && (((SithThing *)pThing)->type != SITH_THING_COG) && (((SithThing *)pThing)->mode_code_u8_field_9 != 0xB)) {
        return 0;
    }
    return 1;
}
/* --- member 33: sithCollision_AddSurfaceCollisionHandler --- */

void sithCollision_AddSurfaceCollisionHandler(s32 thing_type, s32 surface_handler_ptr) {
    sith_collision_table[thing_type] = surface_handler_ptr;
}

/* --- member 34: sithCollision_SearchForThingCollisions --- */


f32 sithCollision_SearchForThingCollisions(SithSectorRec *sectorPtr, s32 selfThing, s32 rayOriginArg, s32 rayDirArg, f32 maxDistArg, f32 rayRadiusArg, s32 colFlags) {
    s32 hitNormal[16];
    f32 hitDistOut;

    f32 best = maxDistArg;
    SithThing *thingNode = F5_PTR(void, sectorPtr->pFirstThingInSector);

    while (thingNode != (SithThing *)0) {
        if ((!(colFlags & 8) || (thingNode->flagsU.flags_s & SITH_TF_MOUNTABLE)) && (!(colFlags & 0x10) || (thingNode->flagsU.flags_s & SITH_TF_STANDON))) {
            if (colFlags & 0x4000) {
                u8 t = thingNode->type;
                if ((t == 0xA) | (t == 2)) {
                    goto next;
                } else {
                    if (thingNode->type != SITH_THING_WEAPON) {
                        if (thingNode->type == SITH_THING_DEBRIS) {
                            goto next;
                        }
                        if (thingNode->flagsU.flags_s & (SITH_TF_NOWEAPONCOLLIDE | SITH_TF_INVISIBLE)) {
                            goto next;
                        }
                    } else {
                        goto next;
                    }
                }
            }
            if (sithCollision_IsThingCollidable(thingNode, colFlags) != 0 && (selfThing == 0 || sithCollision_CanThingsCollide(F5_PTR(void, selfThing), thingNode, colFlags) != 0)) {
                s32 hit = sithIntersect_CheckSphereThingModelIntersection(F5_PTR(void, selfThing), F5_PTR(void, rayOriginArg), F5_PTR(void, rayDirArg), best, rayRadiusArg, thingNode, colFlags, &hitDistOut, hitNormal);
                if (hit != 0) {
                    sithCollision_PushThingCollision(thingNode, hitDistOut, hit | 1, 0, hitNormal);
                    if (g_sithPlayerControls_bPullingObject == 0) {
                        if (selfThing != 0 && sithCollision_CheckSearchFilter(F5_PTR(void, selfThing), thingNode) != 0) {
                            best = hitDistOut;
                        }
                    }
                }
            }
        }
    next:
        thingNode = F5_PTR(SithThing, thingNode->pNextThingInSector);
    }
    return best;
}

/* --- member 35: sithCollision_CanRaftActorCollide --- */

s32 sithCollision_CanRaftActorCollide(void *raftThingPtr, void *otherThingPtr) {
    u8 otherTypeByte;
    u8 raftTypeByte;
    void *linkedThingPtr;

    if ((((((SithThing *)raftThingPtr)->type) == 0xA) && ((((SithThing *)raftThingPtr)->flags3U.flags3) & (SITH_PF_MINECAR | SITH_PF_JEEP))) && ((((SithThing *)otherThingPtr)->type) == 2)) {
        return 0;
    }
    linkedThingPtr = F5_PTR(void, ((SithThing *)raftThingPtr)->pAttachedThing);
    if ((((linkedThingPtr != NULL) && ((((SithThing *)linkedThingPtr)->attachFlags) & SITH_ATTACH_TAIL)) || ((((SithThing *)raftThingPtr)->attachFlags) & SITH_ATTACH_TAIL)) && ((((SithThing *)otherThingPtr)->type) == 0xA)) {
        return 0;
    }
    raftTypeByte = ((SithThing *)raftThingPtr)->type;
    if (raftTypeByte == 2 && (((SithThing *)raftThingPtr)->state_5) == 1 && ((((SithThing *)raftThingPtr)->flags3U.flags3) & SITH_PF_MINECAR)) {
        otherTypeByte = ((SithThing *)otherThingPtr)->type;
        if ((otherTypeByte == 0xA && !((((SithThing *)otherThingPtr)->flags3U.flags3) & (SITH_PF_MINECAR | SITH_PF_JEEP))) || (otherTypeByte == raftTypeByte)) {
            return 0;
        }
    }
    return 1;
}
