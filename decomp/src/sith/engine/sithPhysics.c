/* MATCHING TIER-1 GROUP TU (15 fns): sithPhysics_FindFloor + sithPhysics_TryAttachFloor + sithPhysics_UpdateThing + sithPhysics_ApplyThrust + sithPhysics_UpdateAttachedThingPhysics + sithPhysics_GetAttachedSurfaceInfo + sithPhysics_ApplyDrag + sithPhysics_UpdateThingPhysics + sithPhysics_UpdateUnderwaterThingPhysics + sithPhysics_SetThingLook + sithPhysics_GetFloorClearance + sithPhysics_GetThingHeight + sithPhysics_ResetThingMovement + sithPhysics_ApplyForce + sithPhysics_FindWaterSurface
   union 0x41054980..0x410585d0 (15440 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): sithPhysics_FindFloor --- */


extern u32 world_ptr;
extern rdVector3 def_plane_nrm_x;

extern f32 sithCollision_SearchForCollisions(void *, s32, void *, void *, f32, f32, s32);
extern s32 sithCollision_IsPointInSector(u16 *, rdVector3 *);
extern u32 sithCollision_FindSectorAtThing(WorldCellEntry *, SithVec3Padded *, rdVector3 *, f32);
extern s32 sithPhysics_TryAttachFloor(SithThing *pThing, u8 attachFlagWord, s32 searchFlagsWord);
extern void sithPhysics_GetAttachedSurfaceInfo(SithThing *pThing, SithVec3Padded *pOutNormal, f32 *pOutDistance, f32 *pOutDragFactor);
extern f32 sithPhysics_GetThingHeight();
extern void sithPhysics_FindWaterSurface();
extern void sithPuppet_SetArmedMode(SithThing *, s32);
extern void sithThing_SetSector(SithThing *, s32, s32);
extern void sithThing_DetachThing();
extern void sithThing_DestroyThing(SithThing *);

extern void * sithCollision_PopStack();
extern void sithThing_AttachThingToSurface(SithThing *, s32 *, s32);
extern void sithThing_AttachThingToThingFace(SithThing *, s32, rdVector3 *, s32);
extern s32 sithSurface_GetSurfaceByPackedID(u32, SithSectorRec *, u32);
extern s32 rs3d_draw_slot_idx;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern s32 sithAIAwareness_CreateEvent(s32 arg0, rdVector3 *arg1, s32 arg2, f32 arg3, void *arg4);
extern void sithPhysics_ApplyThrust(SithPhysicsAttachObj *pPhysicsObj, f32 deltaTimeFloat);
extern void sithPhysics_UpdateAttachedThingPhysics(SithThing *pThing, f32 secDeltaTime);
extern void sithPhysics_UpdateThingPhysics(SithThing *ent, f32 dt);
extern void sithPhysics_UpdateUnderwaterThingPhysics(SithThing *ent, f32 dt);
extern void sithPhysics_UpdateJeepPhysics(SithThing *arg0);
extern void sithPhysics_UpdateMineCarPhysics(SithThing *ent);
extern void sithPhysics_UpdateRaftPhysics(SithThing *arg0);
extern s32 sithTime_curFrame;
extern void math_scalar_util_5();
extern f32 vec3_length();
extern f32 vec3_normalize();
extern void rs3d_forward_then_zero_trio();
extern void matrix34_orthonormalize();
extern void sithCollision_RotateThing();
extern void sithPhysics_ApplyDrag(F5Vec3f *velVec, f32 dragCoeff, f32 magLimit, f32 secDeltaTime);
extern void sithPhysics_SetThingLook(SithThing *pThing, rdVector3 *pLookNormalVec, f32 deltaTimeFloat);
extern void sithPhysics_ResetThingMovement();
extern f32 frame_dt;
extern f32 sithCamera_playerSpeedRatio;
extern f32 sithPhysics_curMoveSpeed;
extern f32 sithPhysics_curForwardSpeed;
extern F5_PTR_CELL(F5_PTR_CELL(void)) cur_actor_ptr;
extern f32 sithPlayerControls_stickMagnitude;
extern u16 *link_word_tile_cell_lookup(SithAttachedSurfaceCell *);
extern void sithSurface_GetFaceVertexAndNormal(s32, f32 *, f32 *);
extern f32 wrap_angle_deg_to_signed_180(f32);
extern s32 sithThing_GetThingJointIndex(SithThing *, s32);
extern void aux88_attach_table_lazy_alloc(void *);
extern f32 float_fmod_wrap(f32, f32);
extern f32 math_sin(f32);
extern s32 sithSoundClass_PlayModeFirst(SithThing *, s32);
extern f32 time_accum_f;
extern F5_PTR_CELL(SithThing) player_ctrl_ptr;

void sithPhysics_FindFloor(SithThing *pThing, u8 findFlagByte) {
    SithVec3Padded negDirVec;
    SithVec3Padded deltaSqVec;
    SithVec3Padded hitPosVec;
    SithVec3Padded surfNormalVec;
    f32 surfDistFloat;
    f32 probeRadius = 0.0f;
    f32 probeDist;
    s32 colFlags;
    s32 f184;
    u16 *ptr;

    if (pThing == 0) {
        return;
    }
    ptr = F5_PTR(u16, pThing->inSector.pInSector);
    if (ptr == 0 || pThing->state_5 == SITH_MT_NONE) {
        return;
    }
    f184 = pThing->flags3U.flags3_s;
    if (*ptr & 2) {
        if (pThing->type == SITH_THING_PLAYER) {
            sithPhysics_FindWaterSurface(pThing);
        }
        return;
    }
    if (*ptr & 0x100) {
        if (pThing->attachFlags != 0) {
            sithThing_DetachThing(pThing);
        }
        pThing->physAngVel.z = probeRadius;
        pThing->physAngVel.y = probeRadius;
        pThing->physAngVel.x = probeRadius;
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_SWIMIDLE;
        sithPuppet_SetArmedMode(pThing, 1);
        return;
    }

    colFlags = 0x2800;
    if (pThing->type == SITH_THING_PLAYER) {
        colFlags = !(f184 & 0x07000000) ? 0x2A00 : 0x2800;
    }
    if (f184 & 0x80) {
        negDirVec.x = -pThing->orient.rvec.z;
        negDirVec.y = -pThing->orient.lvec.z;
        negDirVec.z = -pThing->orient.uvec.z;
        colFlags |= 2;
    } else if (f184 & 0x02000000) {
        negDirVec.x = -def_plane_nrm_x.x;
        negDirVec.y = -def_plane_nrm_x.y;
        negDirVec.z = -def_plane_nrm_x.z;
        colFlags |= 1;
    } else {
        negDirVec.x = -def_plane_nrm_x.x;
        negDirVec.y = -def_plane_nrm_x.y;
        negDirVec.z = -def_plane_nrm_x.z;
        colFlags |= 0x10;
    }

    if (findFlagByte == 0 && pThing->attachFlags == 0) {
        probeDist = sithPhysics_GetThingHeight(pThing);
        if (probeDist == 0.0f) {
            probeDist = (f32)pThing->movesizeU.movesize * F5_INV_FX12_F + 0.005f;
        }
    } else {
        probeDist = sithPhysics_GetThingHeight(pThing);
        if (f184 & 0xC0) {
            probeDist *= 2.5f;
        } else {
            probeDist *= 1.1f;
        }
    }

    if (!(probeDist <= 0.0f)) {
    retry:
        sithCollision_SearchForCollisions(F5_PTR(u16, pThing->inSector.pInSector), 0, ((rdVector3 *)&pThing->pos), &negDirVec, probeDist, probeRadius, colFlags);
        if (sithPhysics_TryAttachFloor(pThing, findFlagByte, colFlags) != 0) {
            return;
        }
        if (probeRadius == 0.0f && (pThing->type == SITH_THING_ACTOR || pThing->type == SITH_THING_PLAYER) && pThing->movesizeU.movesize != 0) {
            if (!(f184 & 0x02000000)) {
                probeRadius = 0.005f;
                probeDist -= probeRadius;
                probeDist = (probeDist > 0.05f) ? probeDist : 0.05f;
                goto retry;
            } else {
                probeRadius = 0.001f;
                probeDist += probeDist;
                goto retry;
            }
        }
        if (sithCollision_IsPointInSector(F5_PTR(u16, pThing->inSector.pInSector), ((rdVector3 *)&pThing->pos)) != 0) {
            if (pThing->type != SITH_THING_PLAYER) {
                if (pThing->treasureId == 0) {
                    sithThing_DestroyThing(pThing);
                }
                return;
            } else {
                u32 i = 0;
                WorldCellEntry *cell = F5_PTR(WorldCellEntry, ((WorldCtx *)world_ptr)->cells);
                if (((WorldCtx *)world_ptr)->cell_count != 0) {
                    do {
                        f32 dx = (f32)cell->x * F5_INV_FX8_F - pThing->pos.x;
                        f32 dy = (f32)cell->y * F5_INV_FX8_F - pThing->pos.y;
                        f32 dz = (f32)cell->z * F5_INV_FX8_F - pThing->pos.z;
                        f32 d2;
                        deltaSqVec.x = dx * dx;
                        deltaSqVec.y = dy * dy;
                        deltaSqVec.z = dz * dz;
                        d2 = deltaSqVec.x + deltaSqVec.y + deltaSqVec.z;
                        if (d2 < 25.0f) {
                            sithCollision_SearchForCollisions(cell, 0, ((rdVector3 *)&pThing->pos), &negDirVec, probeDist, 0.0f, colFlags);
                            if (sithPhysics_TryAttachFloor(pThing, findFlagByte, colFlags) != 0) {
                                sithPhysics_GetAttachedSurfaceInfo(pThing, &surfNormalVec, &surfDistFloat, 0);
                                hitPosVec.x = pThing->pos.x + surfNormalVec.x * surfDistFloat;
                                hitPosVec.y = pThing->pos.y + surfNormalVec.y * surfDistFloat;
                                hitPosVec.z = pThing->pos.z + surfNormalVec.z * surfDistFloat;
                                sithThing_SetSector(pThing, sithCollision_FindSectorAtThing(cell, &hitPosVec, ((rdVector3 *)&pThing->pos), 0), 0);
                                return;
                            }
                        }
                        i++;
                        cell++;
                    } while (i < ((WorldCtx *)world_ptr)->cell_count);
                }
            }
        }
    }

    if (pThing->attachFlags != 0) {
        sithThing_DetachThing(pThing);
        if (!(f184 & 0x04000000)) {
            u8 t = pThing->type;
            if ((t == 0xA || t == 2) && pThing->flags_u8 == 0) {
                pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            }
        }
    }
}
/* --- member 1: sithPhysics_TryAttachFloor --- */


s32 sithPhysics_TryAttachFloor(SithThing *pThing, u8 attachFlagWord, s32 searchFlagsWord) {
    s32 flags2 = pThing->flags3U.flags3_s;
    Rs3dDrawSlot *slot;

    while ((slot = sithCollision_PopStack()) != (Rs3dDrawSlot *)0) {
        u8 flags = slot->hit_kind_view.kind;
        if (flags & 2) {
            if (flags2 & 0x02000000) {
                s32 *p = ((s32 *)slot->hit_surf_view.surf);
                if ((*p & 0x20010) == 0x20000) {
                    sithThing_AttachThingToSurface(pThing, p, attachFlagWord);
                    rs3d_draw_slot_idx--;
                    return 1;
                }
            } else {
                rs3d_draw_slot_idx--;
                sithThing_AttachThingToSurface(pThing, ((s32 *)slot->hit_surf_view.surf), attachFlagWord);
                return 1;
            }
        } else if (flags & 1) {
            SithThing *owner = ((SithThing *)slot->hit_actor_view.actor);
            if (owner != (SithThing *)pThing && owner->finished_anim == 3 &&
                (!(searchFlagsWord & 0x10) || !((slot->normal.x * def_plane_nrm_x.x + slot->normal.y * def_plane_nrm_x.y + slot->normal.z * def_plane_nrm_x.z) < 0.6f))) {
                sithThing_AttachThingToThingFace(pThing, slot->face_flags_view.surf_flags_s, ((rdVector3 *)&slot->normal), attachFlagWord);
                rs3d_draw_slot_idx--;
                return 1;
            }
        } else if ((flags & 0x20) && (flags2 & 0x02000000)) {
            if (F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[(slot->sector_id_view.flags_u32 >> 16) & 0xFFF].flags & 2) {
                sithThing_AttachThingToSurface(pThing, F5_PTR(s32, sithSurface_GetSurfaceByPackedID(slot->sector_id_view.flags_u32, F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors), slot->sector_id_view.flags_u32)), attachFlagWord);
                rs3d_draw_slot_idx--;
                return 1;
            }
        }
    }
    rs3d_draw_slot_idx--;
    return 0;
}
/* --- member 2: sithPhysics_UpdateThing --- */


void sithPhysics_UpdateThing(SithThing *pThing, f32 secDeltaTime) {
    SithPhysicsMoveState *pPhysics;
    u32 physFlags;
    SithPhysicsUpdateFlags *pInSector;

    if (F5_PTR(SithPhysicsUpdateFlags, pThing->inSector.pInSector) == NULL) {
        return;
    }
    if ((pThing->type == SITH_THING_ACTOR && pThing->flags_u8 != 0) || (pThing->flags3U.flags3_s & SITH_PF_NOUPDATE)) {
        return;
    }

    pPhysics = ((SithPhysicsMoveState *)&pThing->flags3U.flags3);
    pPhysics->gravAccel = pPhysics->physics_y_f5_c = pPhysics->physics_z = pPhysics->delta_vel_z = 0.0f;

    if ((pThing->type == SITH_THING_ACTOR || pThing->type == SITH_THING_PLAYER) && (pThing->flags2U.flags2 & SITH_AF_IMMOBILE)) {
        pPhysics->physics_x = pPhysics->physics_y = pPhysics->thrust_z = 0.0f;
    }

    if ((pThing->attachFlags & SITH_ATTACH_THINGFACE) && (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_HANGING)) {
        sithPhysics_ApplyThrust(pThing, secDeltaTime);
        return;
    }

    physFlags = pPhysics->phys_flags;
    if (physFlags & 0x04000000) {
        sithPhysics_UpdateJeepPhysics(pThing);
        if (!((sithTime_curFrame + pThing->idx) & 3)) {
            sithAIAwareness_CreateEvent((s32)F5_PTR(SithPhysicsUpdateFlags, pThing->inSector.pInSector), ((rdVector3 *)&pThing->pos), 2, 4.0f, pThing);
        }
        return;
    }
    if ((physFlags & 0x01000000) && (pThing->attachFlags & SITH_ATTACH_SURFACE)) {
        sithPhysics_UpdateMineCarPhysics(pThing);
        if (!((sithTime_curFrame + pThing->idx) & 7)) {
            sithAIAwareness_CreateEvent((s32)F5_PTR(SithPhysicsUpdateFlags, pThing->inSector.pInSector), ((rdVector3 *)&pThing->pos), 2, 2.0f, pThing);
        }
        return;
    }
    if (physFlags & 0x02000000) {
        if (pThing->attachFlags & SITH_ATTACH_SURFACE) {
            sithPhysics_UpdateRaftPhysics(pThing);
            return;
        }
    }
    if (pThing->attachFlags & (SITH_ATTACH_SURFACE | SITH_ATTACH_THINGFACE)) {
        sithPhysics_UpdateAttachedThingPhysics(pThing, secDeltaTime);
        return;
    }
    if (pThing->attachFlags & SITH_ATTACH_CLIMBSURFACE) {
        sithPhysics_ApplyThrust(pThing, secDeltaTime);
        return;
    }
    if (!(physFlags & 0x02000000)) {
        pInSector = F5_PTR(SithPhysicsUpdateFlags, pThing->inSector.pInSector);
#ifdef PC_PORT
        /* On N64 a thing outside any sector (pInSector == 0) reads RDRAM physical 0;
         * on x86-64 dereferencing NULL faults. */
        if (pInSector != NULL && F5_BE_U32_HI16_MASK(pInSector->w, 0x0102U)) {
#else
        if (F5_BE_U32_HI16_MASK(pInSector->w, 0x0102U)) {
#endif
            if (pThing->type != SITH_THING_PLAYER && (pInSector->h & 0x100)) {
                sithPhysics_UpdateThingPhysics(pThing, secDeltaTime);
                return;
            }
            sithPhysics_UpdateUnderwaterThingPhysics(pThing, secDeltaTime);
            return;
        }
    }
    sithPhysics_UpdateThingPhysics(pThing, secDeltaTime);
}
/* --- member 3: sithPhysics_ApplyThrust --- */


void sithPhysics_ApplyThrust(SithPhysicsAttachObj *pPhysicsObj, f32 deltaTimeFloat) {
    SithVec3Padded thrustVelVec;
    SithVec3Padded thrustDirVec;
    SithPhysicsInfo *physInfo = &pPhysicsObj->sith_physics_info_sith_physics_info;
    f32 s;

    if (physInfo->thrust.x == 0.0f && physInfo->thrust.y == 0.0f && physInfo->thrust.z == 0.0f) {
        return;
    }

    s = deltaTimeFloat * 0.1f;
    thrustVelVec.x = physInfo->thrust.x * s;
    thrustVelVec.y = physInfo->thrust.y * s;
    thrustVelVec.z = physInfo->thrust.z * s;

    thrustVelVec.x = ((thrustVelVec.x < 0.0f) ? (-thrustVelVec.x > 1e-5f) : (thrustVelVec.x > 1e-5f)) ? thrustVelVec.x : 0.0f;
    thrustVelVec.y = ((thrustVelVec.y < 0.0f) ? (-thrustVelVec.y > 1e-5f) : (thrustVelVec.y > 1e-5f)) ? thrustVelVec.y : 0.0f;
    thrustVelVec.z = ((thrustVelVec.z < 0.0f) ? (-thrustVelVec.z > 1e-5f) : (thrustVelVec.z > 1e-5f)) ? thrustVelVec.z : 0.0f;

    if (thrustVelVec.x != 0.0f || thrustVelVec.y != 0.0f || thrustVelVec.z != 0.0f) {
        math_scalar_util_5(&pPhysicsObj->util_5_u8, &thrustVelVec, &thrustVelVec);
    }

    if (physInfo->mass != 0.0f && (F5_PTR(SithFloorThrustSurface, pPhysicsObj->floor552_a8_ptr)->flags_u16 & 8) && !(physInfo->flagsU.flags_u & SITH_PF_NOTHRUST)) {
        thrustDirVec.x = (f32)F5_PTR(SithFloorThrustSurface, pPhysicsObj->floor552_a8_ptr)->thrust_dir_vec_x * F5_INV_FX8_F;
        thrustDirVec.y = (f32)F5_PTR(SithFloorThrustSurface, pPhysicsObj->floor552_a8_ptr)->thrust_dir_vec_y * F5_INV_FX8_F;
        thrustDirVec.z = (f32)F5_PTR(SithFloorThrustSurface, pPhysicsObj->floor552_a8_ptr)->thrust_dir_vec_z * F5_INV_FX8_F;
        thrustVelVec.x += thrustDirVec.x * deltaTimeFloat;
        thrustVelVec.y += thrustDirVec.y * deltaTimeFloat;
        thrustVelVec.z += thrustDirVec.z * deltaTimeFloat;
    }

    physInfo->velocity.x = thrustVelVec.x;
    physInfo->velocity.y = thrustVelVec.y;
    physInfo->velocity.z = thrustVelVec.z;
    physInfo->disp.x = thrustVelVec.x * deltaTimeFloat;
    physInfo->disp.y = thrustVelVec.y * deltaTimeFloat;
    physInfo->disp.z = thrustVelVec.z * deltaTimeFloat;
}
/* --- member 4: sithPhysics_UpdateAttachedThingPhysics --- */


void sithPhysics_UpdateAttachedThingPhysics(SithThing *pThing, f32 secDeltaTime)
{
  SithVec3Padded accelDeltaVec;
  SithVec3Padded surfNormalVec;
  SithVec3Padded sideNormalVec;
  SithVec3Padded horizFwdVec;
  SithVec3Padded horizontalSurfVec;
  SithVec3Padded rotTrioVec;
  SithVec3Padded angVelScaledVec;
  SithVec3Padded rotVelVec;
  SithVec3Padded surfNormalSlopeVec;
  f32 surfDistFloat;
  f32 dragScaleFloat;
  SithPhysicsInfo *phys;
  f32 dot;
  phys = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
  accelDeltaVec.x = (accelDeltaVec.y = (accelDeltaVec.z = 0.0f));
  pThing->flags3U.flags3 &= ~SITH_PF_SURFACE_STEP_RESET;
  sithPhysics_GetAttachedSurfaceInfo(pThing, &surfNormalVec, &surfDistFloat, &dragScaleFloat);
  dot = ((def_plane_nrm_x.x * surfNormalVec.x) + (def_plane_nrm_x.y * surfNormalVec.y)) + (def_plane_nrm_x.z * surfNormalVec.z);
  if (pThing->flags3U.flags3 & SITH_PF_ALIGNUP)
  {
    if (dot < 1.0f)
    {
      surfDistFloat /= dot;
    }
  }
  if (!(phys->flagsU.flags_u & 0x100))
  {
    if (phys->flagsU.flags_u & 0x10)
    {
      sithPhysics_SetThingLook(pThing, &surfNormalVec, phys->maxReverse * secDeltaTime);
    }
    else
      if (phys->flagsU.flags_u & 0x800)
    {
      sithPhysics_SetThingLook(pThing, &def_plane_nrm_x, phys->maxReverse * secDeltaTime);
    }
    else
    {
      phys->flagsU.flags_u |= 0x100;
    }
  }
  if ((((pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_LEAPFWD) && (dot < 0.8f)) && (dot > 0.69f)) && ((pThing->type == SITH_THING_PLAYER) || (pThing->flags2U.flags2 & SITH_AF_NOSLOPEMOVE)))
  {
    horizFwdVec.z = 0.0f;
    horizFwdVec.x = pThing->orient.rvec.y;
    horizFwdVec.y = pThing->orient.lvec.y;
    vec3_normalize(&horizFwdVec);
    horizontalSurfVec.x = surfNormalVec.x;
    horizontalSurfVec.y = surfNormalVec.y;
    horizontalSurfVec.z = 0.0f;
    vec3_normalize(&horizontalSurfVec);
    if ((((horizontalSurfVec.x * horizFwdVec.x) + (horizontalSurfVec.y * horizFwdVec.y)) + (horizontalSurfVec.z * horizFwdVec.z)) >= 0.0f)
    {
      pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_SLIDEDOWNFORWARD;
    }
    else
    {
      pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_SLIDEDOWNBACK;
      horizontalSurfVec.x = -horizontalSurfVec.x;
      horizontalSurfVec.y = -horizontalSurfVec.y;
      horizontalSurfVec.z = -horizontalSurfVec.z;
    }
    pThing->orient.rvec.y = horizontalSurfVec.x;
    pThing->orient.lvec.y = horizontalSurfVec.y;
    pThing->orient.uvec.y = horizontalSurfVec.z;
    sideNormalVec.x = (horizontalSurfVec.y * def_plane_nrm_x.z) - (horizontalSurfVec.z * def_plane_nrm_x.y);
    sideNormalVec.y = (horizontalSurfVec.z * def_plane_nrm_x.x) - (horizontalSurfVec.x * def_plane_nrm_x.z);
    sideNormalVec.z = (horizontalSurfVec.x * def_plane_nrm_x.y) - (horizontalSurfVec.y * def_plane_nrm_x.x);
    vec3_normalize(&sideNormalVec);
    pThing->orient.rvec.x = sideNormalVec.x;
    pThing->orient.lvec.x = sideNormalVec.y;
    pThing->orient.uvec.x = sideNormalVec.z;
    pThing->orient.rvec.z = def_plane_nrm_x.x;
    pThing->orient.lvec.z = def_plane_nrm_x.y;
    pThing->orient.uvec.z = def_plane_nrm_x.z;
    accelDeltaVec.x = surfNormalVec.x;
    accelDeltaVec.y = surfNormalVec.y;
    accelDeltaVec.z = -surfNormalVec.z;
    vec3_normalize(&accelDeltaVec);
    phys->velocity.x = accelDeltaVec.x;
    phys->velocity.y = accelDeltaVec.y;
    phys->velocity.z = accelDeltaVec.z;
    dragScaleFloat = (dragScaleFloat < 0.25f) ? (0.25f) : ((dragScaleFloat > 1.0f) ? (1.0f) : (dragScaleFloat));
    sithPhysics_ApplyDrag(((rdVector3 *)&phys->velocity), phys->speedScale * dragScaleFloat, 0.0f, secDeltaTime);
    phys->velocity.x *= 0.5f;
    phys->velocity.y *= 0.5f;
    phys->velocity.z *= 0.5f;
    phys->velocity.x = (((phys->velocity.x < 0.0f) ? (-phys->velocity.x) : (phys->velocity.x)) > 0.00001f) ? (phys->velocity.x) : (0.0f);
    phys->velocity.y = (((phys->velocity.y < 0.0f) ? (-phys->velocity.y) : (phys->velocity.y)) > 0.00001f) ? (phys->velocity.y) : (0.0f);
    phys->velocity.z = (((phys->velocity.z < 0.0f) ? (-phys->velocity.z) : (phys->velocity.z)) > 0.00001f) ? (phys->velocity.z) : (0.0f);
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      phys->disp.x = phys->velocity.x * secDeltaTime;
      phys->disp.y = phys->velocity.y * secDeltaTime;
      phys->disp.z = phys->velocity.z * secDeltaTime;
    }
  }
  else
  {
    if ((((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNFORWARD) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNBACK)) && (((sithPhysics_ResetThingMovement(pThing), ((void *) pThing) == (F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(void)), void)))) || (pThing->flags2U.flags2 & SITH_AF_NOSLOPEMOVE))) && (!(pThing->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE))))
    {
      SurfObj *s = F5_PTR(SurfObj, pThing->inSector.pInSector);
      if ((s != NULL) && F5_BE_U32_HI16_MASK(s->u.flags, 0x0102U))
      {
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_SWIMIDLE;
#ifdef PC_PORT
        /* On N64 reading NULL pSubE0 reads RDRAM physical 0; on x86-64 it faults
         * (sithPuppet_SetArmedMode itself guards pSubE0 != NULL). */
        if (pThing->pSubE0 != 0 && F5_PTR(SithPuppetSubSlot, pThing->pSubE0)->byte_val_word != 1)
#else
        if (F5_PTR(SithPuppetSubSlot, pThing->pSubE0)->byte_val_word != 1)
#endif
        {
          sithPuppet_SetArmedMode(pThing, 1);
        }
      }
      else
      {
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
      }
    }
    if (phys->flagsU.flags_u & 0x1000)
    {
      if (((phys->angularVelocity.x != 0.0f) || (phys->angularVelocity.y != 0.0f)) || (phys->angularVelocity.z != 0.0f))
      {
        sithPhysics_ApplyDrag(((rdVector3 *)&phys->angularVelocity), phys->speedScale + 0.2f, 0.0f, secDeltaTime);
      }
      phys->angularVelocity.y += phys->rotThrust.y * secDeltaTime;
      phys->angularVelocity.x = (phys->angularVelocity.x < (-phys->maxRotationVelocity)) ? (-phys->maxRotationVelocity) : ((phys->angularVelocity.x > phys->maxRotationVelocity) ? (phys->maxRotationVelocity) : (phys->angularVelocity.x));
      phys->angularVelocity.y = (phys->angularVelocity.y < (-phys->maxRotationVelocity)) ? (-phys->maxRotationVelocity) : ((phys->angularVelocity.y > phys->maxRotationVelocity) ? (phys->maxRotationVelocity) : (phys->angularVelocity.y));
      phys->angularVelocity.z = (phys->angularVelocity.z < (-phys->maxRotationVelocity)) ? (-phys->maxRotationVelocity) : ((phys->angularVelocity.z > phys->maxRotationVelocity) ? (phys->maxRotationVelocity) : (phys->angularVelocity.z));
      phys->angularVelocity.x = (((phys->angularVelocity.x < 0.0f) ? (-phys->angularVelocity.x) : (phys->angularVelocity.x)) > 0.00001f) ? (phys->angularVelocity.x) : (0.0f);
      phys->angularVelocity.y = (((phys->angularVelocity.y < 0.0f) ? (-phys->angularVelocity.y) : (phys->angularVelocity.y)) > 0.00001f) ? (phys->angularVelocity.y) : (0.0f);
      phys->angularVelocity.z = (((phys->angularVelocity.z < 0.0f) ? (-phys->angularVelocity.z) : (phys->angularVelocity.z)) > 0.00001f) ? (phys->angularVelocity.z) : (0.0f);
    }
    if (phys->angularVelocity.y != 0.0f)
    {
      angVelScaledVec.x = phys->angularVelocity.x * secDeltaTime;
      angVelScaledVec.y = phys->angularVelocity.y * secDeltaTime;
      angVelScaledVec.z = phys->angularVelocity.z * secDeltaTime;
      rs3d_forward_then_zero_trio(&rotTrioVec, &angVelScaledVec);
      sithCollision_RotateThing(pThing, &rotTrioVec);
      if (dragScaleFloat < 1.0f)
      {
        f32 inv = 1.0f - dragScaleFloat;
        f32 vx, vy, vz;
        math_scalar_util_5(&rotTrioVec, ((rdVector3 *)&phys->velocity), &rotVelVec);
        vx = phys->velocity.x * inv;
        vy = phys->velocity.y * inv;
        vz = phys->velocity.z * inv;
        phys->velocity.x = vx + (rotVelVec.x * dragScaleFloat);
        phys->velocity.y = vy + (rotVelVec.y * dragScaleFloat);
        phys->velocity.z = vz + (rotVelVec.z * dragScaleFloat);
      }
      else
      {
        math_scalar_util_5(&rotTrioVec, ((rdVector3 *)&phys->velocity), ((rdVector3 *)&phys->velocity));
      }
      matrix34_orthonormalize(&pThing->orient.rvec.x);
    }
    dragScaleFloat = (dragScaleFloat < 0.25f) ? (0.25f) : ((dragScaleFloat > 1.0f) ? (1.0f) : (dragScaleFloat));
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      if (phys->speedScale != 0.0f)
      {
        if (phys->flagsU.flags_u & 0x8000)
        {
          phys->flagsU.flags_u &= ~0x8000U;
        }
        else if ((((phys->thrust.x == 0.0f) && (phys->thrust.y == 0.0f)) && (phys->thrust.z == 0.0f)) &&
                 (!(F5_PTR(SurfObj, pThing->inSector.pInSector)->u.flags16 & 8)) && (dragScaleFloat > 0.8f))
        {
          sithPhysics_ApplyDrag(((rdVector3 *)&phys->velocity), phys->speedScale * dragScaleFloat, phys->staticDrag * dragScaleFloat, secDeltaTime);
        }
        else
        {
          sithPhysics_ApplyDrag(((rdVector3 *)&phys->velocity), phys->speedScale * dragScaleFloat, 0.0f, secDeltaTime);
        }
      }
    }
    if ((phys->flagsU.flags_u & 2) && (((phys->thrust.x != 0.0f) || (phys->thrust.y != 0.0f)) || (phys->thrust.z != 0.0f)))
    {
      f32 dt_s;
      f32 len;
      f32 max_len;
      f32 ratio;
      dt_s = secDeltaTime * ((phys->flagsU.flags_u & 0x10000) ? 0.8f : dragScaleFloat);
      accelDeltaVec.x = phys->thrust.x * dt_s;
      accelDeltaVec.y = phys->thrust.y * dt_s;
      accelDeltaVec.z = phys->thrust.z * dt_s;
      accelDeltaVec.x = (((accelDeltaVec.x < 0.0f) ? (-accelDeltaVec.x) : (accelDeltaVec.x)) > 0.00001f) ? (accelDeltaVec.x) : (0.0f);
      accelDeltaVec.y = (((accelDeltaVec.y < 0.0f) ? (-accelDeltaVec.y) : (accelDeltaVec.y)) > 0.00001f) ? (accelDeltaVec.y) : (0.0f);
      accelDeltaVec.z = (((accelDeltaVec.z < 0.0f) ? (-accelDeltaVec.z) : (accelDeltaVec.z)) > 0.00001f) ? (accelDeltaVec.z) : (0.0f);
      ratio = 1.0f;
      len = vec3_length(&accelDeltaVec);
      if ((pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_LAND) && (sithPlayerControls_stickMagnitude > 0.1f))
      {
        max_len = sithPlayerControls_stickMagnitude * 0.039f;
      }
      else
      {
        max_len = 0.0039000001f;
      }
      max_len *= frame_dt * 30.0f;
      if (max_len < len)
      {
        ratio = max_len / len;
        accelDeltaVec.x *= ratio;
        accelDeltaVec.y *= ratio;
        accelDeltaVec.z *= ratio;
      }
      sithPhysics_curForwardSpeed = len * ratio;
      if (((accelDeltaVec.x != 0.0f) || (accelDeltaVec.y != 0.0f)) || (accelDeltaVec.z != 0.0f))
      {
        math_scalar_util_5(&pThing->orient.rvec.x, &accelDeltaVec, &accelDeltaVec);
      }
    }
    if (phys->mass != 0.0f)
    {
      SurfObj *s = F5_PTR(SurfObj, pThing->inSector.pInSector);
#ifdef PC_PORT
      /* On N64 reading NULL pInSector silently reads RDRAM physical 0; on x86-64 it faults. */
      if (s != NULL && (s->u.flags16 & 8) && (!(phys->flagsU.flags_u & 0x400000)))
#else
      if ((s->u.flags16 & 8) && (!(phys->flagsU.flags_u & 0x400000)))
#endif
      {
        surfNormalSlopeVec.x = ((f32) s->thrustX) * F5_INV_FX8_F;
        surfNormalSlopeVec.y = ((f32) s->thrustY) * F5_INV_FX8_F;
        surfNormalSlopeVec.z = ((f32) s->thrustZ) * F5_INV_FX8_F;
        if ((2.0f * phys->mass) < surfNormalSlopeVec.z)
        {
          sithThing_DetachThing(pThing);
          sithPhysics_UpdateThingPhysics(pThing, secDeltaTime);
          return;
        }
        accelDeltaVec.x += surfNormalSlopeVec.x * secDeltaTime;
        accelDeltaVec.y += surfNormalSlopeVec.y * secDeltaTime;
        accelDeltaVec.z += surfNormalSlopeVec.z * secDeltaTime;
      }
    }
    if (((accelDeltaVec.x != 0.0f) || (accelDeltaVec.y != 0.0f)) || (accelDeltaVec.z != 0.0f))
    {
      phys->velocity.x += accelDeltaVec.x;
      phys->velocity.y += accelDeltaVec.y;
      phys->velocity.z += accelDeltaVec.z;
    }
    if (((pThing->type == SITH_THING_PLAYER) && (phys->flagsU.flags_u & 1)) && (dot < 1.0f))
    {
      f32 s = dragScaleFloat;
      if ((((s < 0.8f) || (phys->velocity.x != 0.0f)) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
      {
        f32 v;
        s = 1.0f - s;
        v = 0.2f;
        if (!(s < 0.2f))
        {
          if (s > 0.8f)
          {
            v = 0.8f;
          }
          else
          {
            v = s;
          }
        }
        phys->velocity.z -= v * (2.0f * secDeltaTime);
      }
    }
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      f32 vn = ((phys->velocity.x * surfNormalVec.x) + (phys->velocity.y * surfNormalVec.y)) + (phys->velocity.z * surfNormalVec.z);
      vn = (((vn < 0.0f) ? (-vn) : (vn)) > 0.00001f) ? (vn) : (0.0f);
      if ((F5_PTR(SurfObj, pThing->inSector.pInSector) != NULL) && F5_BE_U32_HI16_MASK(F5_PTR(SurfObj, pThing->inSector.pInSector)->u.flags, 0x0102U))
      {
        if (vn != 0.0f)
        {
          f32 neg_vn = -vn;
          phys->velocity.x += surfNormalVec.x * neg_vn;
          phys->velocity.y += surfNormalVec.y * neg_vn;
          phys->velocity.z += surfNormalVec.z * neg_vn;
        }
      }
    }
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      phys->velocity.x = (((phys->velocity.x < 0.0f) ? (-phys->velocity.x) : (phys->velocity.x)) > 0.00001f) ? (phys->velocity.x) : (0.0f);
      phys->velocity.y = (((phys->velocity.y < 0.0f) ? (-phys->velocity.y) : (phys->velocity.y)) > 0.00001f) ? (phys->velocity.y) : (0.0f);
      phys->velocity.z = (((phys->velocity.z < 0.0f) ? (-phys->velocity.z) : (phys->velocity.z)) > 0.00001f) ? (phys->velocity.z) : (0.0f);
    }
    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f)) || (phys->velocity.z != 0.0f))
    {
      phys->disp.x = phys->velocity.x * secDeltaTime;
      phys->disp.y = phys->velocity.y * secDeltaTime;
      phys->disp.z = phys->velocity.z * secDeltaTime;
    }
    if (pThing->type == SITH_THING_PLAYER)
    {
      f32 spd = sqrtf((phys->velocity.x * phys->velocity.x) + (phys->velocity.y * phys->velocity.y));
      sithPhysics_curMoveSpeed = spd;
      sithCamera_playerSpeedRatio = spd / 0.39f;
    }
    surfDistFloat -= sithPhysics_GetThingHeight(pThing);
    surfDistFloat = (((surfDistFloat < 0.0f) ? (-surfDistFloat) : (surfDistFloat)) > 0.00001f) ? (surfDistFloat) : (0.0f);
    if (surfDistFloat != 0.0f)
    {
      f32 lim = secDeltaTime * 1.5f;
      if (pThing->type == SITH_THING_PLAYER)
      {
        if (fabsf(surfDistFloat) >= 0.04f)
        {
          lim = secDeltaTime * 0.5f;
        }
        surfDistFloat = (surfDistFloat < (-lim)) ? (-lim) : ((surfDistFloat > lim) ? (lim) : (surfDistFloat));
      }
      else
      {
        surfDistFloat = (surfDistFloat < (-lim)) ? (-lim) : ((surfDistFloat > lim) ? (lim) : (surfDistFloat));
      }
      if (surfDistFloat != 0.0f)
      {
        if (surfDistFloat > 0.0f)
        {
          f32 step = frame_dt * 0.6f;
          surfDistFloat = (surfDistFloat < step) ? (surfDistFloat) : (step);
        }
        else
        {
          f32 step = frame_dt * (-0.6f);
          surfDistFloat = (surfDistFloat > step) ? (surfDistFloat) : (step);
        }
        if (phys->flagsU.flags_u & 0x800)
        {
          phys->disp.z -= surfDistFloat;
        }
        else
        {
          f32 neg_d = -surfDistFloat;
          phys->disp.x += surfNormalVec.x * neg_d;
          phys->disp.y += surfNormalVec.y * neg_d;
          phys->disp.z += surfNormalVec.z * neg_d;
        }
      }
    }
  }
}
/* --- member 5: sithPhysics_GetAttachedSurfaceInfo --- */


void sithPhysics_GetAttachedSurfaceInfo(SithThing *pThing, SithVec3Padded *pOutNormal, f32 *pOutDistance, f32 *pOutDragFactor) {
    f32 normalVec[16];
    f32 faceVertVec[16];
    u16 flags = pThing->attachFlags;

    if (flags & 0x11) {
        u16 *ptr = link_word_tile_cell_lookup(&F5_PTR(SithAttachedSurfaceCell, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s]);
        Vec3s *vecS16 = F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts);
                faceVertVec[0] = (f32)vecS16[*ptr].x * F5_INV_FX8_F;
        faceVertVec[1] = (f32)vecS16[*ptr].y * F5_INV_FX8_F;
        faceVertVec[2] = (f32)vecS16[*ptr].z * F5_INV_FX8_F;
        normalVec[0] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithAttachedSurfaceCell, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].flags_u16 & 0x3FFF].x * F5_INV_FX14_F;
        normalVec[1] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithAttachedSurfaceCell, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].flags_u16 & 0x3FFF].y * F5_INV_FX14_F;
        normalVec[2] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithAttachedSurfaceCell, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].flags_u16 & 0x3FFF].z * F5_INV_FX14_F;
    } else if (flags & 2) {
        sithSurface_GetFaceVertexAndNormal(pThing->surfIdxU.surfIdx_s, faceVertVec, normalVec);
    }
    if (pOutNormal != (SithVec3Padded *)0) {
        pOutNormal->x = normalVec[0];
        pOutNormal->y = normalVec[1];
        pOutNormal->z = normalVec[2];
    }
    if (pOutDistance != (f32 *)0) {
        *pOutDistance = (pOutNormal->x * (pThing->pos.x - faceVertVec[0])) + (pOutNormal->y * (pThing->pos.y - faceVertVec[1])) + (pOutNormal->z * (pThing->pos.z - faceVertVec[2]));
    }
    if (pOutDragFactor != (f32 *)0) {
        *pOutDragFactor = 1.0f;
    }
}
/* --- member 6: sithPhysics_ApplyDrag --- */


void sithPhysics_ApplyDrag(F5Vec3f *velVec, f32 dragCoeff, f32 magLimit, f32 secDeltaTime) {
    f32 scale;

    if ((magLimit != 0.0f) && (vec3_length(velVec) < magLimit)) {
        velVec->z = 0.0f;
        velVec->y = 0.0f;
        velVec->x = 0.0f;
    } else if (dragCoeff > 0.0f) {
        f32 neg_scale;
        scale = dragCoeff * secDeltaTime;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        neg_scale = -scale;
        velVec->x += velVec->x * neg_scale;
        velVec->y += velVec->y * neg_scale;
        velVec->z += velVec->z * neg_scale;
        velVec->x = ((velVec->x < 0.0f) ? (-velVec->x > 0.00001f) : (velVec->x > 0.00001f)) ? velVec->x : 0.0f;
        velVec->y = ((velVec->y < 0.0f) ? (-velVec->y > 0.00001f) : (velVec->y > 0.00001f)) ? velVec->y : 0.0f;
        velVec->z = ((velVec->z < 0.0f) ? (-velVec->z > 0.00001f) : (velVec->z > 0.00001f)) ? velVec->z : 0.0f;
    }
}

/* --- member 7: sithPhysics_UpdateThingPhysics --- */


#define FABSF(x) ((x) < 0.0f ? -(x) : (x))
#define CLAMP_SYM(x, lim) ((x) < -(lim) ? -(lim) : ((x) > (lim) ? (lim) : (x)))
#define DEADZONE(x) (FABSF(x) > 0.00001f ? (x) : 0.0f)

void sithPhysics_UpdateThingPhysics(SithThing *ent, f32 dt) {
    Mtx4f vecThrust;
    Mtx4f angVelocityDelta;
    Mtx4f rotMat;
    Mtx4f sectorThrustVec;
    SithPhysicsInfo *phys = ((SithPhysicsInfo *)&ent->flags3U.flags3);
    s32 pflags;

    phys->gravityForceZ = vecThrust.m[0] = vecThrust.m[1] = vecThrust.m[2] = 0.0f;
    pflags = ent->flags3U.flags3_s;

    if (ent->type == SITH_THING_PLAYER) {
        if (pflags & 0x02000000) {
            s32 idx2;
            s32 idx3;
            aux88_attach_table_lazy_alloc(((u8 *)&ent->aux88U.aux88));
            idx2 = sithThing_GetThingJointIndex(ent, 0xA);
            idx3 = sithThing_GetThingJointIndex(ent, 9);
            F5_PTR(rdVector3, ent->quetz_v1_or_vec3_array_ptr)[idx2].x -= wrap_angle_deg_to_signed_180(F5_PTR(rdVector3, ent->quetz_v1_or_vec3_array_ptr)[idx2].x) * 0.5f;
            F5_PTR(rdVector3, ent->quetz_v1_or_vec3_array_ptr)[idx3].x -= wrap_angle_deg_to_signed_180(F5_PTR(rdVector3, ent->quetz_v1_or_vec3_array_ptr)[idx3].x) * 0.5f;
            sithPhysics_SetThingLook(ent, ((f32 *)(&def_plane_nrm_x)), dt * 0.2f);
        }
        if (ent->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNFORWARD || ent->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNBACK) {
            SithSectorRec *sec = F5_PTR(SithSectorRec, ent->inSector.pInSector);
            ent->puppet_mode_view.p_thing_sbyte = 0;
            if (sec != (SithSectorRec *)0 && F5_BE_U32_HI16_MASK(*(u32 *)sec, 0x0102U)) {
                ent->moveStatusU.moveStatus = SITHPLAYERMOVE_SWIMIDLE;
#ifdef PC_PORT
                /* On N64 reading NULL pSubE0 reads RDRAM physical 0; on x86-64 it faults. */
                if (ent->pSubE0 != 0 && F5_PTR(SithPuppetSubSlot, ent->pSubE0)->byte_val_word != 1) {
#else
                if (F5_PTR(SithPuppetSubSlot, ent->pSubE0)->byte_val_word != 1) {
#endif
                    sithPuppet_SetArmedMode(ent, 1);
                }
            } else {
                ent->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            }
        }
    }

    if (pflags & 0x1000) {
        if (phys->angularVelocity.x != 0.0f || phys->angularVelocity.y != 0.0f || phys->angularVelocity.z != 0.0f) {
            sithPhysics_ApplyDrag((rdVector3 *)&phys->angularVelocity.x, phys->airDrag + 0.2f, 0.0f, dt);
        }
        phys->angularVelocity.x += phys->rotThrust.x * dt;
        phys->angularVelocity.y += phys->rotThrust.y * dt;
        phys->angularVelocity.z += phys->rotThrust.z * dt;
        phys->angularVelocity.x = CLAMP_SYM(phys->angularVelocity.x, phys->maxRotationVelocity);
        phys->angularVelocity.y = CLAMP_SYM(phys->angularVelocity.y, phys->maxRotationVelocity);
        phys->angularVelocity.z = CLAMP_SYM(phys->angularVelocity.z, phys->maxRotationVelocity);
        phys->angularVelocity.x = DEADZONE(phys->angularVelocity.x);
        phys->angularVelocity.y = DEADZONE(phys->angularVelocity.y);
        phys->angularVelocity.z = DEADZONE(phys->angularVelocity.z);
    }

    if (phys->angularVelocity.x != 0.0f || phys->angularVelocity.y != 0.0f || phys->angularVelocity.z != 0.0f) {
        angVelocityDelta.m[0] = phys->angularVelocity.x * dt;
        angVelocityDelta.m[1] = phys->angularVelocity.y * dt;
        angVelocityDelta.m[2] = phys->angularVelocity.z * dt;
    } else {
        angVelocityDelta.m[2] = 0.0f;
        angVelocityDelta.m[1] = 0.0f;
        angVelocityDelta.m[0] = 0.0f;
    }

    if (angVelocityDelta.m[0] != 0.0f || angVelocityDelta.m[1] != 0.0f || angVelocityDelta.m[2] != 0.0f) {
        rs3d_forward_then_zero_trio(&rotMat, (rdVector3 *)&angVelocityDelta);
        sithCollision_RotateThing(ent, &rotMat);
        if (pflags & 0x2000) {
            math_scalar_util_5(rotMat.m, (rdVector3 *)&phys->velocity.x, (rdVector3 *)&phys->velocity.x);
        }
        if (((sithTime_curFrame + ent->idx) & 7) == 0) {
            matrix34_orthonormalize(((f32 *)&ent->orient));
        }
    }

    if (phys->airDrag != 0.0f) {
        sithPhysics_ApplyDrag((rdVector3 *)&phys->velocity.x, phys->airDrag, 0.0f, dt);
    }

    if (pflags & 2) {
        if (!(pflags & 0x2000) && ent->moveStatusU.moveStatus != SITHPLAYERMOVE_FALLING) {
            phys->thrust.x *= 0.3f;
            phys->thrust.y *= 0.3f;
            phys->thrust.z *= 0.3f;
        }
        vecThrust.m[0] = phys->thrust.x * dt;
        vecThrust.m[1] = phys->thrust.y * dt;
        vecThrust.m[2] = phys->thrust.z * dt;
        math_scalar_util_5(((f32 *)&ent->orient), (rdVector3 *)&vecThrust, (rdVector3 *)&vecThrust);
    }

    if (phys->mass != 0.0f) {
        SithSectorRec *sec = F5_PTR(SithSectorRec, ent->inSector.pInSector);
#ifdef PC_PORT
        /* On N64 reading NULL pInSector reads RDRAM physical 0; on x86-64 it faults. */
        if (sec != NULL && (sec->flags & SITH_SECTOR_USETHRUST) && !(pflags & 0x400000)) {
#else
        if ((sec->flags & SITH_SECTOR_USETHRUST) && !(pflags & 0x400000)) {
#endif
            sectorThrustVec.m[0] = (f32)sec->thrustX * F5_INV_FX8_F;
            sectorThrustVec.m[1] = (f32)sec->thrustY * F5_INV_FX8_F;
            sectorThrustVec.m[2] = (f32)sec->thrustZ * F5_INV_FX8_F;
            vecThrust.m[0] += sectorThrustVec.m[0] * dt;
            vecThrust.m[1] += sectorThrustVec.m[1] * dt;
            vecThrust.m[2] += sectorThrustVec.m[2] * dt;
        }
    }

    if (phys->mass != 0.0f && (pflags & 1)) {
        f32 g = 2.0f * dt;
        if (phys->flagsU.flags & SITH_TF_TIMERSET) {
            g *= 0.5f;
        }
        vecThrust.m[2] -= g;
        phys->gravityForceZ -= g;
    }

    if (vecThrust.m[0] != 0.0f || vecThrust.m[1] != 0.0f || vecThrust.m[2] != 0.0f) {
        phys->velocity.x += vecThrust.m[0];
        phys->velocity.y += vecThrust.m[1];
        phys->velocity.z += vecThrust.m[2];
    }

    if (phys->velocity.x != 0.0f || phys->velocity.y != 0.0f || phys->velocity.z != 0.0f) {
        phys->disp.x += phys->velocity.x * dt;
        phys->disp.y += phys->velocity.y * dt;
        phys->disp.z += phys->velocity.z * dt;
    }
}
/* --- member 8: sithPhysics_UpdateUnderwaterThingPhysics --- */


void sithPhysics_UpdateUnderwaterThingPhysics(SithThing *ent, f32 dt) {
    Mtx4f vecThrust;
    Mtx4f angVelocityDelta;
    Mtx4f rotMat;
    Mtx4f sectorThrustVec;
    f32 max_spd = 0.55f;
    s32 pflags = ent->flags3U.flags3_s;
    SithPhysicsInfo *phys = ((SithPhysicsInfo *)&ent->flags3U.flags3);
    rdVector3 *vel_ptr;
    f32 spd;

#ifdef PC_PORT
    /* On N64 reading NULL pInSector reads RDRAM physical 0; on x86-64 it faults. */
    if (ent->inSector.pInSector != 0 && (F5_PTR(SectorInfo, ent->inSector.pInSector)->flags & 0x100)) {
#else
    if (F5_PTR(SectorInfo, ent->inSector.pInSector)->flags & 0x100) {
#endif
        max_spd = 0.3f;
    }

    phys->gravityForceZ = vecThrust.m[0] = vecThrust.m[1] = vecThrust.m[2] = 0.0f;

    if (pflags & 0x1000) {
        if (phys->angularVelocity.x != 0.0f || phys->angularVelocity.y != 0.0f || phys->angularVelocity.z != 0.0f) {
            sithPhysics_ApplyDrag((rdVector3 *)&phys->angularVelocity.x, 0.4f, 0.0f, dt);
        }
        phys->angularVelocity.x += phys->rotThrust.x * dt;
        phys->angularVelocity.y += phys->rotThrust.y * dt;
        phys->angularVelocity.z += phys->rotThrust.z * dt;
        phys->angularVelocity.x = CLAMP_SYM(phys->angularVelocity.x, phys->maxRotationVelocity);
        phys->angularVelocity.y = CLAMP_SYM(phys->angularVelocity.y, phys->maxRotationVelocity);
        phys->angularVelocity.z = CLAMP_SYM(phys->angularVelocity.z, phys->maxRotationVelocity);
        phys->angularVelocity.x = DEADZONE(phys->angularVelocity.x);
        phys->angularVelocity.y = DEADZONE(phys->angularVelocity.y);
        phys->angularVelocity.z = DEADZONE(phys->angularVelocity.z);
    }

    if (phys->angularVelocity.x != 0.0f || phys->angularVelocity.y != 0.0f || phys->angularVelocity.z != 0.0f) {
        angVelocityDelta.m[0] = phys->angularVelocity.x * dt;
        angVelocityDelta.m[1] = phys->angularVelocity.y * dt;
        angVelocityDelta.m[2] = phys->angularVelocity.z * dt;
    } else {
        angVelocityDelta.m[2] = 0.0f;
        angVelocityDelta.m[1] = 0.0f;
        angVelocityDelta.m[0] = 0.0f;
    }

    if (angVelocityDelta.m[0] != 0.0f || angVelocityDelta.m[1] != 0.0f || angVelocityDelta.m[2] != 0.0f) {
        rs3d_forward_then_zero_trio(&rotMat, (rdVector3 *)&angVelocityDelta);
        sithCollision_RotateThing(ent, &rotMat);
        if (((sithTime_curFrame + ent->idx) & 7) == 0) {
            matrix34_orthonormalize(((f32 *)&ent->orient));
        }
    }

    vel_ptr = (rdVector3 *)&phys->velocity.x;
    if (phys->airDrag != 0.0f) {
        sithPhysics_ApplyDrag(vel_ptr, phys->airDrag * 4.0f, 0.0f, dt);
    }

    if (pflags & 2) {
        phys->thrust.x *= 0.6f;
        phys->thrust.y *= 0.6f;
        phys->thrust.z *= 0.6f;
        vecThrust.m[0] = phys->thrust.x * dt;
        vecThrust.m[1] = phys->thrust.y * dt;
        vecThrust.m[2] = phys->thrust.z * dt;
        math_scalar_util_5(((f32 *)&ent->orient), (rdVector3 *)&vecThrust, (rdVector3 *)&vecThrust);
    }

    if (phys->mass != 0.0f) {
        SithSectorRec *sec = F5_PTR(SectorInfo, ent->inSector.pInSector);
#ifdef PC_PORT
        /* On N64 reading NULL pInSector reads RDRAM physical 0; on x86-64 it faults. */
        if (sec != NULL && (sec->flags & SITH_SECTOR_USETHRUST) && !(pflags & 0x400000)) {
#else
        if ((sec->flags & SITH_SECTOR_USETHRUST) && !(pflags & 0x400000)) {
#endif
            sectorThrustVec.m[0] = (f32)sec->thrustX * F5_INV_FX8_F;
            sectorThrustVec.m[1] = (f32)sec->thrustY * F5_INV_FX8_F;
            sectorThrustVec.m[2] = (f32)sec->thrustZ * F5_INV_FX8_F;
            vecThrust.m[0] += sectorThrustVec.m[0] * dt;
            vecThrust.m[1] += sectorThrustVec.m[1] * dt;
            vecThrust.m[2] += sectorThrustVec.m[2] * dt;
        }
    }

    if ((!(pflags & 0x100000) || (ent->flagsU.flags_s & SITH_TF_DYING)) && (pflags & 1)) {
        f32 g = 2.0f * dt * phys->grav;
        vecThrust.m[2] -= g;
        phys->gravityForceZ -= g;
    }

    phys->velocity.x += vecThrust.m[0];
    phys->velocity.y += vecThrust.m[1];
    phys->velocity.z += vecThrust.m[2];
    phys->velocity.x = DEADZONE(phys->velocity.x);
    phys->velocity.y = DEADZONE(phys->velocity.y);
    phys->velocity.z = DEADZONE(phys->velocity.z);

    spd = vec3_length(vel_ptr);
    if (max_spd < spd) {
        f32 s = max_spd / spd;
        phys->velocity.x *= s;
        phys->velocity.y *= s;
        phys->velocity.z *= s;
    }

    if (phys->velocity.x != 0.0f || phys->velocity.y != 0.0f || phys->velocity.z != 0.0f) {
        phys->disp.x = phys->velocity.x * dt;
        phys->disp.y = phys->velocity.y * dt;
        phys->disp.z = phys->velocity.z * dt;
    }

    if (ent->type == SITH_THING_PLAYER && ent->surfDistScaled < 0x199U && !(F5_PTR(SectorInfo, ent->inSector.pInSector)->flags & 0x100)) {
        if (!(phys->flagsU.flags & SITH_TF_WATERDESTROYED)) {
            sithPhysics_SetThingLook(ent, ((f32 *)(&def_plane_nrm_x)), 0);
        }
        phys->flagsU.flags |= SITH_TF_WATERDESTROYED;
    } else {
        phys->flagsU.flags &= ~SITH_TF_WATERDESTROYED;
    }

    if ((phys->flagsU.flags & (SITH_TF_SEEN | SITH_TF_WATERDESTROYED)) == SITH_TF_WATERDESTROYED && phys->velocity.z > -0.1f) {
        phys->flagsU.flags |= SITH_TF_SEEN;
        sithSoundClass_PlayModeFirst(ent, SITHSOUNDCLASS_EXITWATER);
        if (phys->velocity.z > 0.0f) {
            F5_PTR_GET(player_ctrl_ptr, SithThing)->surfIdxU.surfIdx_s &= ~1;
        }
    }

    if (phys->flagsU.flags & SITH_TF_SEEN) {
        f32 bob = (f32)ent->surfDistScaled * F5_INV_FX12_F - 0.051f;
        f32 s;
        s = float_fmod_wrap(time_accum_f, 2.0f) * 0.5f;
        s = math_sin(s * 360.0f * F5_DEG2RAD_F) * 0.005f;
        bob += s;
        if (bob > 0.0f) {
            f32 lim = dt * 0.1f;
            bob = (bob < lim) ? bob : lim;
        } else {
            f32 lim = dt * -0.1f * 2.8f;
            bob = (lim < bob) ? bob : lim;
        }
        phys->disp.z = bob;
    }
}

/* --- member 9: sithPhysics_SetThingLook --- */


void sithPhysics_SetThingLook(SithThing *pThing, rdVector3 *pLookNormalVec, f32 deltaTimeFloat) {
    SithVec3Padded curLookVec;
    SithVec3Padded rightVec;
    SithVec3Padded upVec;
    f32 diff;
    f32 clamped;

    curLookVec.x = pThing->orient.rvec.z;
    curLookVec.y = pThing->orient.lvec.z;
    curLookVec.z = pThing->orient.uvec.z;
    diff = 1.0f - (pLookNormalVec->x * curLookVec.x + pLookNormalVec->y * curLookVec.y + pLookNormalVec->z * curLookVec.z);
    clamped = ((diff < 0.0f) ? (-diff > 1e-5f) : (diff > 1e-5f)) ? diff : 0.0f;
    if (clamped != 0.0f) {
        if (deltaTimeFloat == 0.0f) {
            curLookVec.x = pLookNormalVec->x;
            curLookVec.y = pLookNormalVec->y;
            curLookVec.z = pLookNormalVec->z;
            upVec.x = pThing->orient.rvec.y;
            upVec.y = pThing->orient.lvec.y;
            upVec.z = pThing->orient.uvec.y;
            rightVec.x = upVec.y * curLookVec.z - upVec.z * curLookVec.y;
            rightVec.y = upVec.z * curLookVec.x - upVec.x * curLookVec.z;
            rightVec.z = upVec.x * curLookVec.y - upVec.y * curLookVec.x;
            vec3_normalize(&rightVec);
            upVec.x = curLookVec.y * rightVec.z - curLookVec.z * rightVec.y;
            upVec.y = curLookVec.z * rightVec.x - curLookVec.x * rightVec.z;
            upVec.z = curLookVec.x * rightVec.y - curLookVec.y * rightVec.x;
            pThing->flags3U.flags3 |= SITH_PF_ALIGNED;
        } else {
            f32 s = deltaTimeFloat * 10.0f;
            curLookVec.x += pLookNormalVec->x * s;
            curLookVec.y += pLookNormalVec->y * s;
            curLookVec.z += pLookNormalVec->z * s;
            vec3_normalize(&curLookVec);
            rightVec.x = pThing->orient.rvec.x;
            rightVec.y = pThing->orient.lvec.x;
            rightVec.z = pThing->orient.uvec.x;
            upVec.x = curLookVec.y * rightVec.z - curLookVec.z * rightVec.y;
            upVec.y = curLookVec.z * rightVec.x - curLookVec.x * rightVec.z;
            upVec.z = curLookVec.x * rightVec.y - curLookVec.y * rightVec.x;
            vec3_normalize(&upVec);
            rightVec.x = upVec.y * curLookVec.z - upVec.z * curLookVec.y;
            rightVec.y = upVec.z * curLookVec.x - upVec.x * curLookVec.z;
            rightVec.z = upVec.x * curLookVec.y - upVec.y * curLookVec.x;
        }

        pThing->orient.rvec.z = curLookVec.x;
        pThing->orient.lvec.z = curLookVec.y;
        pThing->orient.uvec.z = curLookVec.z;
        pThing->orient.rvec.x = rightVec.x;
        pThing->orient.lvec.x = rightVec.y;
        pThing->orient.uvec.x = rightVec.z;
        pThing->orient.rvec.y = upVec.x;
        pThing->orient.lvec.y = upVec.y;
        pThing->orient.uvec.y = upVec.z;
    } else {
        pThing->flags3U.flags3 |= SITH_PF_ALIGNED;
    }
}

/* --- member 10: sithPhysics_GetFloorClearance --- */


static inline f32 sithPhysics_GetThingHeightInline(SithThing *pThing) {
    f32 v = 0.0f;
    f32 b;
    if (pThing->state_5 == SITH_MT_PHYSICS) {
        v = pThing->physHeight;
        if (v != 0.0f) {
            return v;
        }
    }
    if ((pThing->aux90U.aux90 & 7) == 1) {
        v = (f32)(F5_PTR_LOAD(&pThing->aux88U.aux88, SithThingMeshHeader)->insert_z_q8) * F5_INV_FX8_F;
    }
    b = ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F) + 0.005f;
    if (b < v) {
        b = v;
    }
    return b;
}

f32 sithPhysics_GetFloorClearance(SithThing *pThing) {
    SithVec3Padded surfInfoPos;
    f32 d;
    f32 tmp;

    sithPhysics_GetAttachedSurfaceInfo(pThing, &surfInfoPos, &d, &tmp);
    d /= surfInfoPos.z;
    d -= sithPhysics_GetThingHeightInline(pThing);
    d = (((d < 0.0f) ? -d : d) > 1e-5f) ? d : 0.0f;
    return d;
}

/* --- member 11: sithPhysics_GetThingHeight --- */

f32 sithPhysics_GetThingHeight(SithThing *thing) {
    f32 v = 0.0f;
    f32 b;

    if (thing->state_5 == SITH_MT_PHYSICS) {
        v = thing->physHeight;
        if (v != 0.0f) {
            return v;
        }
    }
    if ((thing->aux90U.aux90 & 7) == 1) {
        v = (f32)(F5_PTR_LOAD(&thing->aux88U.aux88, SithThingMeshHeader)->insert_z_q8) * F5_INV_FX8_F;
    }
    b = (f32)thing->movesizeU.movesize * F5_INV_FX12_F + 0.005f;
    if (b < v) {
        b = v;
    }
    return b;
}

/* --- member 12: sithPhysics_ResetThingMovement --- */

void sithPhysics_ResetThingMovement(SithThing *thing) {
    thing->moveDir.x = thing->moveDir.y = thing->moveDir.z =
    thing->physDispX = thing->physDispY = thing->v_d_z =
    thing->physThrustX = thing->physThrustY = thing->physThrustZ =
    thing->physRotThrust.x = thing->physRotThrust.y = thing->physRotThrust.z =
    thing->physAngVel.x = thing->physAngVel.y = thing->physAngVel.z =
    thing->physVelX = thing->physVelY = thing->physVelZ = 0.0f;
}

/* --- member 13: sithPhysics_ApplyForce --- */


void sithPhysics_ApplyForce(SithThing *pThing, F5Vec3f *pImpulseVec) {
    SithVec3Padded scaledImpulseVec;
    f32 inv;
    f32 t;

    if (pThing->state_5 != SITH_MT_PHYSICS) {
        return;
    }
    if (pThing->physMass <= 0.0f) {
        return;
    }
    if (pImpulseVec->x == 0.0f && pImpulseVec->y == 0.0f && pImpulseVec->z == 0.0f) {
        return;
    }
    inv = 1.0f / pThing->physMass;
    scaledImpulseVec.x = pImpulseVec->x * inv;
    scaledImpulseVec.y = pImpulseVec->y * inv;
    scaledImpulseVec.z = pImpulseVec->z * inv;
    if (scaledImpulseVec.z > 0.5f) {
        sithThing_DetachThing(pThing);
    }
    t = pThing->physMass * 0.001f;
    if ((scaledImpulseVec.x * scaledImpulseVec.x) + (scaledImpulseVec.y * scaledImpulseVec.y) + (scaledImpulseVec.z * scaledImpulseVec.z) > (t * t)) {
        pThing->flags3U.flags3 |= SITH_PF_SKIP_DRAG_ONCE;
        pThing->physVelX += scaledImpulseVec.x;
        pThing->physVelY += scaledImpulseVec.y;
        pThing->physVelZ += scaledImpulseVec.z;
    }
}

/* --- member 14: sithPhysics_FindWaterSurface --- */


void sithPhysics_FindWaterSurface(SithThing *probeActorPtr) {
    SithCollisionHitSlot *slot;

    probeActorPtr->surfDistScaled = 0x199;
    sithCollision_SearchForCollisions(probeActorPtr->inSector.pInSector, probeActorPtr, &probeActorPtr->pos.x, ((f32 *)(&def_plane_nrm_x)), 0.1f, 0.0f, 1);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if ((slot->flags_u8 & 0x20) && !(F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[slot->idx_u16 & 0xFFF].flags & 2)) {
            probeActorPtr->surfDistScaled = (u32)(slot->hitDist * 4096.0f);
            break;
        }
    }
    rs3d_draw_slot_idx--;
}