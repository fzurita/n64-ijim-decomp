/* MATCHING TIER-1 GROUP TU (27 fns): sithPlayerActions_Activate + sithPlayerActions_ClimbMove + sithPlayerActions_CommitClimbMove + sithPlayerActions_UnmountWall + sithPlayerActions_ClimbPullUp + sithPlayerActions_Jump + sithPlayerActions_CanStandToCrawl + sithPlayerActions_Crawl2Stand + sithPlayerActions_SearchForCollision + sithPlayerActions_CanClimbOn1m + sithPlayerActions_CanClimbOn2m + sithPlayerActions_SearchClimbSurface + sithPlayerActions_ActorGrabLedge + sithPlayerActions_ClimbDownToIdle + sithPlayerActions_CanPullUp + sithPlayerActions_ProbeClimbMove + sithPlayerActions_MoveToClimbSector + sithPlayerActions_Crawl + sithPlayerActions_StartJewelFlying + sithPlayerActions_PlayFootstepSound + sithPlayerActions_GetFaceTopZ + sithPlayerActions_resetTimerGlobals + sithPlayerActions_IsPlayerInvisible + sithPlayerActions_HasActiveWeapon + sithPlayerActions_ClimbOn1m + sithPlayerActions_StartSlopeSlide + sithPlayerActions_ClimbOn2m
   union 0x41058d80..0x4105d760 (18912 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "sith_world_types.h"
#include "types.h"

/* --- member 0 (head): sithPlayerActions_Activate --- */
extern f32 vec3_normalize();
extern void sithCamera_SetCameraFocus(void *a0, SithThing *a1, s32 a2);
extern void sithCog_SendMessageEx(s32 a0, s32 a1, s32 a2, u16 a3, s32 a4, u16 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10);
extern s32 sithCog_ThingSendMessageEx(SithThing *a0, SithThing *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern void sithCog_SectorSendMessageEx(SithSectorRec *a0, SithThing *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern void sithCog_SurfaceSendMessageEx(SithSurfRec *a0, SithThing *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern void clear_last_dispatched_cog_msg_type(void);
extern s32 was_cog_msg_dispatched_since_clear(void);
extern f32 sithCollision_SearchForCollisions(s32, void *, void *, void *, f32, f32, s32);
extern void * sithCollision_PopStack();
extern u32 sithCollision_FindSectorAtThing(s32, void *, void *, f32);
extern void sithPhysics_FindFloor(void *, u8);
extern f32 sithPhysics_GetThingHeight();
extern void sithPlayer_SetLocalPlayer(s32 a0);
extern void sithPlayer_HidePlayer(u8 a0);
extern void sithPlayer_ShowPlayer(s32 a0);
extern s8 sithPuppet_PlayMode(void *, s32, s32, f32);
extern void sithPuppet_SetArmedMode();
extern void sithThing_EnterSector();
extern void sithThing_ExitSector();
extern s32 sithWeapon_IsMountingWeapon();
extern void sithThing_SetPosAndOrient(SithThing *a0, rdVector3 *a1, SithMat3Slot *a2);
extern void sithVehicleControls_PuppetCallback(void);
extern void sithVehicleControls_sendActivateMessage(SithThing *a0);
extern void sithVehicleControls_InitVehiclePhysics(SithThing *a0);
extern s32 sithSoundClass_PlayModeFirst();
extern void sithSoundClass_StopMode(SithThing *a0, s32 a1);
extern void sithInventory_SetInventory(SithThing *a0, s32 a1, f32 a2);
extern void sithInventory_SetSwimmingInventory(s32, u8);
extern SithInventoryType *sithInventory_GetType(s32 a0);
extern int sithInventory_GetCurrentWeapon();
extern F5_RET_ABI(s16, s32) sithInventory_GetCurrentItem(void);
extern F5_RET_ABI(s16, s32) sithInventory_GetInventory(s32 a0);
extern void sithInventory_SetInventoryDisabled(s32 a0, s32 a1);

extern rdVector3 def_plane_nrm_x;
extern f32 sithPlayerActions_raftInflateDistance;
extern f32 sithPlayerActions_raftActivateSearchRadius;
extern f32 sithPlayerActions_raftFloorNormalZ;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u8 player_camera_records_base;
extern s32 rs3d_draw_slot_idx;
extern u8 sithPlayer_curActorSlotIdx;
extern u8 sithPlayer_numPlayers;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern u32 actor_rec_ptr_arr[];
extern u32 sithPlayerActions_msecLastActivateTime;
extern f32 gate_thresh_f;

extern void math_scalar_util_5();
extern void sithPlayerActions_PlayFootstepSound();
extern void sithThing_DetachThing();
extern void sithThing_AttachThingToClimbSurface();
extern void sithPhysics_ResetThingMovement();
extern void sithPhysics_SetThingLook(SithThing *, f32 *, f32);
extern void sithThing_SetPos();
extern f32 sithPlayerActions_climbLedgeDist;
extern rdVector3 ground_plane_normal_w;
extern void sithSurface_GetFaceVertexAndNormal(s32 arg0, s32 arg1, void *arg2);
extern void sithPuppet_RemoveAllTracks(SithThing *);
extern f32 sithPlayerActions_GetFaceTopZ();
extern u32 world_ptr;
extern u8 sithCollision_bFoundHit;
extern s32 sithPlayerActions_pCurCollidedSurface;
extern s32 sithPlayerActions_pCurCollidedModelFace;
extern void *sithCollision_CheckPathClear(void *, F5Vec3f *, F5Vec3f *, f32, s32);
extern void sithPlayerControls_SnapToClimbSurfacePlane(s32, SithSurfRec *);
extern void sithPlayerControls_GetClimbSurfaceCenter(SithSurfRec *);
extern void sithPlayerControls_BuildClimbEdgeProbeBits(s32);
extern s32 sithPlayerActions_climbProbeFlags;
extern F5Vec3f sithCollision_vecHitPos;
extern s32 g_sithPlayer_climbHitSector;
extern F5Vec3f sithPlayerActions_vecClimbWallNormal;
extern F5Vec3f sithCollision_vecPendingThingPos;
extern u32 sithPlayerActions_pCurClimbSurface;
extern void mesh_vertex_slot_alloc();
extern u16 * link_word_tile_cell_lookup();
extern void track_idx_stream_acquire_gate(s32 arg0, f32 arg1);
extern void sithThing_AttachThingToThingFace();
extern void sithThing_BuildLedgeOrientationBasis();
extern void sithPlayerActions_MoveToClimbSector();
extern void sithPuppet_PlayForceMoveMode(SithThing *, s32, s32, f32);
extern u8 sithPlayerActions_bJewelFlying;
extern u32 jewel_fly_target_thing_ptr;
extern s32 slot_scale_stage_cell;
extern s32 sithPlayerActions_jewelFlyPuppetTrack;
extern void *sithAnimate_StartThingMoveToPos(SithThing *, SithVec3Padded *, f32);
extern s32 puppet_track_record_ptr_by_key(s32);
extern s32 sithPuppet_PlayKey(void *, void *, s32, s32, s32, void *);
extern void sithPuppet_ClearMode(SithThing *, s32, f32);
extern s32 sithSoundClass_PlayModeRandom(void *arg0, u32 arg1);
extern s32 sithPlayerActions_pCurCollidedModel;
extern f32 dt_accum_f;
extern u8 sithPlayer_bDyingResetPending;
extern s32 sithPlayerControls_PuppetCallback();

#define FABS(x) ((x) < 0.0f ? -(x) : (x))

s32 sithPlayerActions_Activate(SithThing *pPlayer, u8 activateFlagByte) {
    SithVec3Padded v_30;
    SithVec3Padded v_70;
    SithVec3Padded v_b0;
    SithVec3Padded v_f0;
    SithVec3Padded v_130;
    SithVec3Padded v_170;
    SithVec3Padded v_1b0;
    SithMat3Slot mat_1f0;
    s32 did_act;
    s32 slot_type;
    s32 res_mask;
    SithCollSlot *hit;

    did_act = 0;
    slot_type = pPlayer->curWeaponID;
    res_mask = 0;
    if ((u32) (slot_type - 1) < 0xCU) {
        return 0;
    }

    if (activateFlagByte != 0) {
        if (gate_thresh_f < (f32) (sithPlayerActions_msecLastActivateTime + 0x1F4)) {
            return 0;
        }
        if (slot_type != 0xD) {
            sithPlayerActions_msecLastActivateTime = (u32) gate_thresh_f;
        }
    }

    v_30.x = pPlayer->orient.rvec.y;
    v_30.y = pPlayer->orient.lvec.y;
    v_30.z = pPlayer->orient.uvec.y;

    if (sithInventory_GetCurrentItem() != 0x38) {
        sithCollision_SearchForCollisions(F5_PTR(SithSectorRec, pPlayer->inSector.pInSector), pPlayer, &pPlayer->pos, ((rdVector3 *)&v_30.x), (f32) pPlayer->movesizeU.movesize * F5_INV_FX12_F + 0.02f, 0.05f, 0xA00);
        while ((hit = sithCollision_PopStack()) != NULL) {
            if (hit->hitType & 2) {
                if (activateFlagByte != 0) {
                    if ((((F5_PTR(SithSurfRec, hit->pSurfaceCollided)->flags >> 1) & 1) & ((u32) slot_type < 0xEU)) != 0) {
                        sithCog_SurfaceSendMessageEx(F5_PTR(SithSurfRec, hit->pSurfaceCollided), pPlayer, SITHCOG_MSG_ACTIVATE, 0, 0, 0, 0);
                        did_act = 1;
                        break;
                    }
                }
            } else if (hit->hitType & 1) {
                SithThing *other = F5_PTR(SithThing, hit->pThingCollided);
                u8 okind = other->type;
                s32 model_id = -1;

                if ((okind == 5) | (okind == 3)) {
                    continue;
                }
                if (pPlayer->controlType == SITH_CT_AI) {
                    if (okind == 0xA) {
                        continue;
                    }
                }
                if ((other->aux90U.aux90 & 7) == 1) {
                    model_id = F5_PTR(SithModelInfo, other->aux88U.aux88p)->id & 0xFFF;
                }
                if ((model_id == 0x87) | (model_id == 0x6F2)) {
                    continue;
                }
                if (!(other->flagsU.flags & SITH_TF_COGLINKED)) {
                    continue;
                }
                if (other->flagsU.flags & SITH_TF_MOVABLE) {
                    continue;
                }
                res_mask = other->flagsU.flags & SITH_TF_ACTIVATE_PROMPT_MASK;
                if (res_mask == 0x200120) {
                    res_mask = 0;
                }
                if (model_id == 0x469) {
                    f32 dot_f;
                    f32 dot_r;

                    v_130.x = pPlayer->orient.rvec.y;
                    v_130.y = pPlayer->orient.lvec.y;
                    v_130.z = pPlayer->orient.uvec.y;

                    v_f0.x = other->orient.rvec.y;
                    v_f0.y = other->orient.lvec.y;
                    v_f0.z = other->orient.uvec.y;

                    v_b0.x = other->orient.rvec.x;
                    v_b0.y = other->orient.lvec.x;
                    v_b0.z = other->orient.uvec.x;

                    v_1b0.x = other->pos.x + v_b0.x * -0.0275f;
                    v_1b0.y = other->pos.y + v_b0.y * -0.0275f;
                    v_1b0.z = other->pos.z + v_b0.z * -0.0275f;

                    v_1b0.x += v_f0.x * -0.15f;
                    v_1b0.y += v_f0.y * -0.15f;
                    v_1b0.z += v_f0.z * -0.15f;

                    v_70.x = v_1b0.x - pPlayer->pos.x;
                    v_70.y = v_1b0.y - pPlayer->pos.y;
                    v_70.z = v_1b0.z - pPlayer->pos.z;
                    vec3_normalize(((rdVector3 *)&v_70.x));

                    if ((v_70.x * v_130.x + v_70.y * v_130.y + v_70.z * v_130.z) < 0.8660254f) {
                        continue;
                    }

                    v_170.x = pPlayer->pos.x - v_1b0.x;
                    v_170.y = pPlayer->pos.y - v_1b0.y;
                    v_170.z = pPlayer->pos.z - v_1b0.z;

                    dot_f = v_170.x * v_f0.x + v_170.y * v_f0.y + v_170.z * v_f0.z;
                    if ((dot_f > -0.05f) | (dot_f < -0.08f)) {
                        continue;
                    }

                    dot_r = v_170.x * v_b0.x + v_170.y * v_b0.y + v_170.z * v_b0.z;
                    if (FABS(dot_r) > 0.07f) {
                        continue;
                    }

                    if (sithInventory_GetInventory(0x42) == 0) {
                        res_mask = 0x200020;
                    }
                }

                if (activateFlagByte != 0) {
                    sithCog_ThingSendMessageEx(other, pPlayer, SITHCOG_MSG_ACTIVATE, 0, 0, 0, 0);
                    did_act = 1;
                    if ((u32) slot_type >= 0xEU) {
                        if (((other->aux90U.aux90 & 7) != 1) || (F5_PTR(SithModelInfo, other->aux88U.aux88p) == NULL)) {
                            continue;
                        }
                        if ((F5_PTR(SithModelInfo, other->aux88U.aux88p)->id & 0xFFF) == 0x2C9) {
                            SithInventoryType *info = sithInventory_GetType(slot_type);
                            if (info->pCog != 0) {
                                sithCog_SendMessageEx(info->pCog, SITHCOG_MSG_CHANGED, 3, pPlayer->idx, 3, other->idx, 0, 0, 0, 0, 0);
                            }
                        }
                    }
                }
                if (res_mask != 0) {
                    break;
                }
            }
        }
        rs3d_draw_slot_idx--;

        if ((!activateFlagByte) & (res_mask != 0)) {
            return res_mask;
        }

        if (did_act == 0) {
            SithSectorRec *sec;

            v_1b0.x = pPlayer->pos.x + v_30.x * 0.035f;
            v_1b0.y = pPlayer->pos.y + v_30.y * 0.035f;
            v_1b0.z = pPlayer->pos.z + v_30.z * 0.035f;
            sec = sithCollision_FindSectorAtThing(F5_PTR(SithSectorRec, pPlayer->inSector.pInSector), &pPlayer->pos, ((rdVector3 *)&v_1b0.x), 0.0f);
            if (sec != NULL) {
                v_170.x = -def_plane_nrm_x.x;
                v_170.y = -def_plane_nrm_x.y;
                v_170.z = -def_plane_nrm_x.z;
                sithCollision_SearchForCollisions(sec, pPlayer, ((rdVector3 *)&v_1b0.x), ((rdVector3 *)&v_170.x), 0.11f, 0.04f, 2);
                while ((hit = sithCollision_PopStack()) != NULL) {
                    if (hit->hitType & 2) {
                        if ((activateFlagByte != 0) && (F5_PTR(SithSurfRec, hit->pSurfaceCollided)->flags & 2)) {
                            clear_last_dispatched_cog_msg_type();
                            sithCog_SurfaceSendMessageEx(F5_PTR(SithSurfRec, hit->pSurfaceCollided), pPlayer, SITHCOG_MSG_ACTIVATE, 0, 0, 0, 0);
                            if (was_cog_msg_dispatched_since_clear() != 0) {
                                did_act = 1;
                                break;
                            }
                        }
                    } else if (hit->hitType & 1) {
                        SithThing *other = F5_PTR(SithThing, hit->pThingCollided);
                        u8 okind = other->type;

                        if ((okind == 5) | (okind == 3)) {
                            continue;
                        }
                        if ((other->aux90U.aux90 & 7) == 1) {
                            s32 mid = F5_PTR(SithModelInfo, other->aux88U.aux88p)->id & 0xFFF;
                            if ((mid == 0x469) | (mid == 0x87)) {
                                break;
                            }
                            if (mid == 0x6F2) {
                                break;
                            }
                        }
                        if (pPlayer->controlType == SITH_CT_AI) {
                            if (okind == 0xA) {
                                continue;
                            }
                        }
                        if (other->flagsU.flags & SITH_TF_COGLINKED) {
                            if (activateFlagByte == 0) {
                                rs3d_draw_slot_idx--;
                                res_mask = other->flagsU.flags & SITH_TF_ACTIVATE_PROMPT_MASK;
                                if (res_mask == 0x200120) {
                                    res_mask = 0;
                                }
                                return res_mask;
                            }
                            if (!(other->flagsU.flags & SITH_TF_MOVABLE)) {
                                clear_last_dispatched_cog_msg_type();
                                sithCog_ThingSendMessageEx(other, pPlayer, SITHCOG_MSG_ACTIVATE, 0, 0, 0, 0);
                                if (was_cog_msg_dispatched_since_clear() != 0) {
                                    did_act = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
                rs3d_draw_slot_idx--;
            } else {
                goto check_place;
            }
        }
    }

    if (activateFlagByte == 0) {
        return 0;
    }

check_place:
    if (did_act == 0) {
        if (pPlayer == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing)) {
            if ((F5_PTR(SithSectorRec, pPlayer->inSector.pInSector) != NULL) && !(F5_PTR(SithSectorRec, pPlayer->inSector.pInSector)->flags & 2)) {
                s32 cur_item = sithInventory_GetCurrentItem();
                if (cur_item == 0x39) {
                    if (sithInventory_GetCurrentWeapon(pPlayer) == 0) {
                        if (sithWeapon_IsMountingWeapon(pPlayer) == 0) {
                            if (!(pPlayer->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE))) {
                                SithThing *found = NULL;
                                f32 hit_dist = 0.0f;
                                s32 got_hit = 0;
                                if (pPlayer->attachFlags & SITH_ATTACH_SURFACE) {
                                    SithSurfRec *gsurf = &F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pPlayer->surfIdxU.surfIdx];
                                    if (gsurf->flags & SITH_SURFACE_ISFLOOR) {
                                        s32 nidx = gsurf->norm_idx & SITH_SURF_NRM_IDX_MASK;
                                        v_130.x = (f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[nidx].x * F5_INV_FX14_F;
                                        v_130.y = (f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[nidx].y * F5_INV_FX14_F;
                                        v_130.z = (f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[nidx].z * F5_INV_FX14_F;
                                        if (v_130.z > sithPlayerActions_raftFloorNormalZ) {
                                            SithSectorRec *sec;

                                            v_f0.x = pPlayer->orient.rvec.y;
                                            v_f0.y = pPlayer->orient.lvec.y;
                                            v_f0.z = pPlayer->orient.uvec.y;

                                            v_1b0.x = pPlayer->pos.x + v_f0.x * sithPlayerActions_raftInflateDistance;
                                            v_1b0.y = pPlayer->pos.y + v_f0.y * sithPlayerActions_raftInflateDistance;
                                            v_1b0.z = pPlayer->pos.z + v_f0.z * sithPlayerActions_raftInflateDistance;

                                            sec = sithCollision_FindSectorAtThing(F5_PTR(SithSectorRec, pPlayer->inSector.pInSector), &pPlayer->pos, ((rdVector3 *)&v_1b0.x), 0.001f);
                                            if (sec == NULL) {
                                                return 0;
                                            }

                                            v_170.x = -def_plane_nrm_x.x;
                                            v_170.y = -def_plane_nrm_x.y;
                                            v_170.z = -def_plane_nrm_x.z;
                                            sithCollision_SearchForCollisions(sec, NULL, ((rdVector3 *)&v_1b0.x), ((rdVector3 *)&v_170.x), sithPhysics_GetThingHeight(pPlayer) + 0.06f, sithPlayerActions_raftActivateSearchRadius, 1);

                                            while ((hit = sithCollision_PopStack()) != NULL) {
                                                if (hit->hitType & 0x20) {
                                                    if (F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[F5_U32_HI16(&hit->adjoinWord) & 0xFFF].flags & 2) {
                                                        hit_dist = hit->distance;
                                                        got_hit = 1;
                                                        break;
                                                    }
                                                } else {
                                                    if (hit->hitType & 2) {
                                                        if (hit->hitType & 4) {
                                                            SithSurfRec *hsurf = F5_PTR(SithSurfRec, hit->pSurfaceCollided);
                                                            if (hsurf->flags & SITH_SURFACE_WATER) {
                                                                s32 hnidx = hsurf->norm_idx & SITH_SURF_NRM_IDX_MASK;
                                                                v_130.x = (f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[hnidx].x * F5_INV_FX14_F;
                                                                v_130.y = (f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[hnidx].y * F5_INV_FX14_F;
                                                                v_130.z = (f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[hnidx].z * F5_INV_FX14_F;
                                                                if (v_130.z > 0.99984f) {
                                                                    f32 h = sithPhysics_GetThingHeight(pPlayer);
                                                                    f32 total_d = sithPlayerActions_raftActivateSearchRadius + hit->distance;
                                                                    f32 delta_d = total_d - h;
                                                                    if ((delta_d >= 0.04f) & (delta_d <= 0.06f)) {
                                                                        hit_dist = total_d;
                                                                        got_hit = 1;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                    break;
                                                }
                                            }
                                            rs3d_draw_slot_idx--;

                                            if (got_hit != 0) {
                                                s32 idx;
                                                for (idx = 0; idx < sithPlayer_numPlayers; idx++) {
                                                    if ((((SithThing *)actor_rec_ptr_arr[idx])->mode_code_u8_field_9 == 0x12) || (((SithThing *)actor_rec_ptr_arr[idx])->mode_code_u8_field_9 == 0x13)) {
                                                        found = (SithThing *)actor_rec_ptr_arr[idx];
                                                        break;
                                                    }
                                                }
                                                if (found != NULL) {
                                                    sithVehicleControls_InitVehiclePhysics(found);
                                                    v_b0.x = v_1b0.x;
                                                    v_b0.y = v_1b0.y;
                                                    v_b0.z = v_1b0.z;
                                                    v_b0.z -= hit_dist - sithPhysics_GetThingHeight(found);
                                                    sec = sithCollision_FindSectorAtThing(sec, ((rdVector3 *)&v_1b0.x), ((rdVector3 *)&v_b0.x), 0.0f);
                                                    if (sec != NULL) {
                                                        s32 diff_sec;

                                                        mat_1f0.m[0][2] = pPlayer->orient.rvec.z;
                                                        mat_1f0.m[1][2] = pPlayer->orient.lvec.z;
                                                        mat_1f0.m[2][2] = pPlayer->orient.uvec.z;

                                                        mat_1f0.m[0][1] = pPlayer->orient.rvec.x;
                                                        mat_1f0.m[1][1] = pPlayer->orient.lvec.x;
                                                        mat_1f0.m[2][1] = pPlayer->orient.uvec.x;

                                                        v_70.x = -pPlayer->orient.rvec.y;
                                                        v_70.y = -pPlayer->orient.lvec.y;
                                                        v_70.z = -pPlayer->orient.uvec.y;

                                                        mat_1f0.m[0][0] = v_70.x;
                                                        mat_1f0.m[1][0] = v_70.y;
                                                        mat_1f0.m[2][0] = v_70.z;

                                                        diff_sec = (sec != F5_PTR(SithSectorRec, pPlayer->inSector.pInSector));
                                                        if (diff_sec != 0) {
                                                            sithCog_SectorSendMessageEx(F5_PTR(SithSectorRec, pPlayer->inSector.pInSector), pPlayer, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
                                                        }
                                                        sithPlayer_HidePlayer(sithPlayer_curActorSlotIdx);
                                                        sithThing_ExitSector(found);
                                                        found->health = pPlayer->health;
                                                        sithPlayer_SetLocalPlayer(idx);
                                                        sithPlayer_ShowPlayer(idx);
                                                        sithThing_SetPosAndOrient(found, ((rdVector3 *)&v_b0.x), &mat_1f0);
                                                        sithThing_EnterSector(found, sec, 1, !diff_sec);
                                                        sithPuppet_SetArmedMode(found, 0);
                                                        sithPhysics_FindFloor(found, 1);
                                                        sithCamera_SetCameraFocus(&player_camera_records_base, found, 0);
                                                        sithCamera_SetCameraFocus(&player_camera_records_base - 0x1FF8, found, 0);
                                                        found->moveStatusU.moveStatus_s = SITHPLAYERMOVE_RAFT_BOARDING;
                                                        sithPuppet_PlayMode(found, SITHPUPPETSUBMODE_HOPBACK, &sithVehicleControls_PuppetCallback, 0.0f);
                                                        found->puppet_mode_view.p_thing_sbyte = 1;
                                                        sithInventory_SetSwimmingInventory(found, 0);
                                                        found->alpha = 0xFF;
                                                        sithInventory_SetInventoryDisabled(0x38, 0);
                                                        sithVehicleControls_sendActivateMessage(found);
                                                        if (found->pCog != 0) {
                                                            sithCog_SendMessageEx(found->pCog, SITHCOG_MSG_BOARDED, 3, found->idx, 3, pPlayer->idx, 0, 0, 0, 0, 0);
                                                        }
                                                        if (pPlayer->flags2U.flags2 & SITH_AF_INVULNERABLE) {
                                                            found->flags2U.flags2 |= SITH_AF_INVULNERABLE;
                                                        }
                                                        if (found->endurance != 0.0f) {
                                                            found->endurance = 1.0f;
                                                        }
                                                        sithCog_ThingSendMessageEx(found, NULL, SITHCOG_MSG_CALLBACK, 0, 0x10, 0, 0);
                                                        return 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else if (cur_item == 0x38) {
                    if ((pPlayer->flags3U.flags3 & SITH_PF_RAFT) && (pPlayer->endurance != 0.0f)) {
                        pPlayer->endurance = 0.0f;
                        sithInventory_SetInventory(pPlayer, 0x38, (f32) sithInventory_GetInventory(0x38) - 1.0f);
                        sithSoundClass_PlayModeFirst(pPlayer, SITHSOUNDCLASS_ACTIVATE);
                        sithSoundClass_StopMode(pPlayer, SITHSOUNDCLASS_JUMPWOOD);
                        return 1;
                    }
                }
            }
        }
    }
    return did_act;
}
/* --- member 1: sithPlayerActions_ClimbMove --- */


void sithPlayerActions_ClimbMove(SithThing *pThing, f32 pSurf, s32 climbDir) {
    SithVec3Padded climbMoveDirVec;
    SithVec3Padded localClimbDirVec;
    SithVec3Padded worldClimbDirVec;
    SithPlayerClimbMoveState *playerClimbMoveState = ((SithPlayerClimbMoveState *)&pThing->flags3U.flags3);

    if ((pThing->type) != 2 && (pThing->type) != 10) {
        return;
    }
    if ((pThing->flags2U.flags2) & SITH_AF_IMMOBILE) {
        return;
    }
    switch (climbDir) {
    case SITH_JUMP_DIR_BACK:
    case SITH_JUMP_DIR_UP:
        localClimbDirVec.x = 0.0f;
        localClimbDirVec.y = 0.0f;
        localClimbDirVec.z = 0.0f;
        break;
    case SITH_JUMP_DIR_BACK_IMPULSE:
        localClimbDirVec.x = 0.0f;
        localClimbDirVec.y = -1.0f;
        localClimbDirVec.z = 0.0f;
        break;
    case SITH_JUMP_DIR_LEFT_IMPULSE:
        localClimbDirVec.x = -1.0f;
        localClimbDirVec.y = 0.0f;
        localClimbDirVec.z = 0.0f;
        break;
    case SITH_JUMP_DIR_RIGHT_IMPULSE:
        localClimbDirVec.x = 1.0f;
        localClimbDirVec.y = 0.0f;
        localClimbDirVec.z = 0.0f;
        break;
    case SITH_JUMP_DIR_FWD:
    case SITH_JUMP_DIR_FWD_IMPULSE:
        localClimbDirVec.x = 0.0f;
        localClimbDirVec.y = 1.0f;
        localClimbDirVec.z = 0.0f;
        break;
    }
    climbMoveDirVec.x = 0.0f;
    climbMoveDirVec.y = 0.0f;
    climbMoveDirVec.z = 2.4f;
    if (climbDir != 0) {
        math_scalar_util_5(((u8 *)&pThing->orient), &localClimbDirVec, &worldClimbDirVec);
        climbMoveDirVec.x += worldClimbDirVec.x;
        climbMoveDirVec.y += worldClimbDirVec.y;
        climbMoveDirVec.z += worldClimbDirVec.z;
    }
    vec3_normalize(&climbMoveDirVec);
    if ((pThing->attachFlags) != 0) {
        sithPlayerActions_PlayFootstepSound(pThing);
        sithThing_DetachThing(pThing);
        pThing->forceMoveStartPos.x = pThing->pos.x;
        pThing->forceMoveStartPos.y = pThing->pos.y;
        pThing->forceMoveStartPos.z = pThing->pos.z;
        playerClimbMoveState->angVelY = 0.0f;
        switch (climbDir) {
        case SITH_JUMP_DIR_BACK:
            pThing->moveStatusU.moveStatus_s = SITHPLAYERMOVE_JUMPBACK;
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_HOPBACK, 0, 0.0f);
            break;
        case SITH_JUMP_DIR_UP:
            pThing->moveStatusU.moveStatus_s = SITHPLAYERMOVE_JUMPUP;
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_JUMPUP, 0, 0.0f);
            break;
        case SITH_JUMP_DIR_FWD:
            (*(s16 *)&pThing->movesizeU.movesize_s) = 0xF5;
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_JUMPFWD, 0, playerClimbMoveState->angVelY);
            pThing->moveStatusU.moveStatus_s = SITHPLAYERMOVE_JUMPFWD;
            break;
        default:
            playerClimbMoveState->x = climbMoveDirVec.x;
            playerClimbMoveState->y = climbMoveDirVec.y;
            playerClimbMoveState->z = climbMoveDirVec.z;
            break;
        }
    }
}
/* --- member 2: sithPlayerActions_CommitClimbMove --- */


void sithPlayerActions_CommitClimbMove(SithThing *pActor, s32 climbSurfaceWord, s32 climbDirEnum) {
    s32 idx;

    pActor->movesizeU.movesize >>= 2;
    switch (climbDirEnum) {
    case SITH_CLIMB_DIR_UP:
        pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBING_UP;
        idx = sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_CLIMBWALLUP, 0, 0.14f);
        F5_PTR(u16, (F5_PTR_LOAD(&pActor->puppetEntriesU.pool7850_array, SithPuppetTrackTable))->items[idx].pClip)[2] = 0x16;
        (F5_PTR_LOAD(&pActor->puppetEntriesU.pool7850_array, SithPuppetTrackTable))->items[idx].flags_u32_field_4 |= 0x1000;
        break;
    case SITH_CLIMB_DIR_DOWN:
        pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBING_DOWN;
        idx = sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_CLIMBWALLDOWN, 0, 0.14f);
        F5_PTR(u16, (F5_PTR_LOAD(&pActor->puppetEntriesU.pool7850_array, SithPuppetTrackTable))->items[idx].pClip)[2] = 0x16;
        (F5_PTR_LOAD(&pActor->puppetEntriesU.pool7850_array, SithPuppetTrackTable))->items[idx].flags_u32_field_4 |= 0x1000;
        break;
    case SITH_CLIMB_DIR_RIGHT:
        pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBING_RIGHT;
        sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_CLIMBWALLRIGHT, 0, 0.14f);
        sithSoundClass_PlayModeFirst(pActor, SITHSOUNDCLASS_CLIMBHORIZ);
        break;
    case SITH_CLIMB_DIR_LEFT:
        pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBING_LEFT;
        sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_CLIMBWALLLEFT, 0, 0.14f);
        sithSoundClass_PlayModeFirst(pActor, SITHSOUNDCLASS_CLIMBHORIZ);
        break;
    }
    sithThing_AttachThingToClimbSurface(pActor, climbSurfaceWord, 0);
}
/* --- member 3: sithPlayerActions_UnmountWall --- */


void sithPlayerActions_UnmountWall(SithThing *actorPtr) {
    SithVec3Padded negPosVec;
    SithVec3Padded smallOffsetVec;
    SithVec3Padded rotatedOutVec;

    actorPtr->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
    actorPtr->puppet_mode_view.mode_code_u8_field_155 = 0;
    actorPtr->flags_u8 = 0;
    actorPtr->flags3U.flags3 = (actorPtr->flags3U.flags3 & ~SITH_PF_ALIGNED) | 0x40;
    sithPhysics_ResetThingMovement(actorPtr);
    negPosVec.x = -actorPtr->orient.rvec.y;
    negPosVec.y = -actorPtr->orient.lvec.y;
    negPosVec.z = -actorPtr->orient.uvec.y;
    smallOffsetVec.x = 0.0f;
    smallOffsetVec.y = -0.075f;
    smallOffsetVec.z = 0.01f;
    math_scalar_util_5(((u8 *)&actorPtr->orient), &smallOffsetVec, &rotatedOutVec);
    actorPtr->physVelX = rotatedOutVec.x;
    actorPtr->physVelY = rotatedOutVec.y;
    actorPtr->physVelZ = rotatedOutVec.z;
    sithThing_DetachThing(actorPtr);
    sithPhysics_FindFloor(actorPtr, 0);
    if (actorPtr->attachFlags != 0) {
        actorPtr->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
        sithPuppet_PlayMode(actorPtr, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
    } else {
        actorPtr->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
        sithPuppet_PlayMode(actorPtr, SITHPUPPETSUBMODE_FALLFORWARD, 0, 0.25f);
    }
    sithPhysics_SetThingLook(actorPtr, ((f32 *)(&def_plane_nrm_x)), 0.0f);
    sithInventory_SetSwimmingInventory(actorPtr, 1);
}
/* --- member 4: sithPlayerActions_ClimbPullUp --- */
/* retail_fp_rodata constants (from retail ROM):
 *   f32 g_sithPlayerActions_ledgePullupFloorDeltaThresh @ 0x410b867c = 0.01f (0x3c23d70a) [$at]
 *   f32 g_sithPlayerActions_ledgePullupZOffset @ 0x410b8680 = 0.03f (0x3cf5c28f) [$at]
 */
void sithPlayerActions_ClimbPullUp(SithThing *ledgeThingPtr) {
    f32 pullupPosVec[15];
    f32 pullupNormalDist;
    if (ledgeThingPtr->flags_u8 == 0) {
        if (sithPlayerActions_climbLedgeDist < 0.01f) {
            pullupNormalDist = sithPlayerActions_climbLedgeDist - 0.03f;
            pullupPosVec[0] = ledgeThingPtr->pos.x + ((*(f32 *)(((f32 *)(&ground_plane_normal_w)))) * pullupNormalDist);
            pullupPosVec[1] = ledgeThingPtr->pos.y + (((((f32 *)(&ground_plane_normal_w)))[1]) * pullupNormalDist);
            pullupPosVec[2] = ledgeThingPtr->pos.z + (((((f32 *)(&ground_plane_normal_w)))[2]) * pullupNormalDist);
            sithThing_SetPos(ledgeThingPtr, (s32) pullupPosVec);
        }
        ledgeThingPtr->flags_u8 = 1U;
        ledgeThingPtr->moveStatusU.moveStatus_s = SITHPLAYERMOVE_PULLINGUP;
        ledgeThingPtr->movesizeU.movesize_s = 0x28;
        ledgeThingPtr->forceMoveStartPos.x = (f32) ledgeThingPtr->pos.x;
        ledgeThingPtr->forceMoveStartPos.y = (f32) ledgeThingPtr->pos.y;
        ledgeThingPtr->forceMoveStartPos.z = (f32) ledgeThingPtr->pos.z;
        sithThing_DetachThing(ledgeThingPtr);
        sithPuppet_PlayMode(ledgeThingPtr, SITHPUPPETSUBMODE_MOUNT2MLEDGE, 0, 0.14f);
        sithInventory_SetSwimmingInventory(ledgeThingPtr, 0U);
        sithSoundClass_PlayModeFirst(ledgeThingPtr, SITHSOUNDCLASS_CLIMBONTO);
    }
}
/* --- member 5: sithPlayerActions_Jump --- */



void sithPlayerActions_Jump(SithThing *pActor) {
    f32 localJumpVel[16];
    SithVec3Padded worldJumpVel;
    SithVec3Padded surfNormal;
    f32 faceNormalDot;
    f32 px, py, pz;
    s32 aboveMinDot;
    s32 belowMaxDot;
    s32 isSlope;
    u16 actorFlagBits;
    u16 bc;
    s16 *pVertexShorts;

    actorFlagBits = pActor->attachFlags;
    isSlope = 0;
    if (actorFlagBits != 0) {
        if (actorFlagBits & 1) {
            pVertexShorts = (s16 *)(((F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pActor->surfIdxU.surfIdx_s].norm_idx & 0x3FFF) * 6) + (u32)F5_PTR(s16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals));
            surfNormal.x = (f32)pVertexShorts[0] * F5_INV_FX14_F;
            surfNormal.y = (f32)pVertexShorts[1] * F5_INV_FX14_F;
            surfNormal.z = (f32)pVertexShorts[2] * F5_INV_FX14_F;
        } else {
            sithSurface_GetFaceVertexAndNormal(pActor->surfIdxU.surfIdx_s, 0, &surfNormal);
        }
        faceNormalDot = (def_plane_nrm_x.x * surfNormal.x) + (def_plane_nrm_x.y * surfNormal.y) + (def_plane_nrm_x.z * surfNormal.z);
        belowMaxDot = 1;
        if (!(faceNormalDot < 0.8f)) {
            belowMaxDot = 0;
        }
        aboveMinDot = 1;
        if (!(faceNormalDot > 0.69f)) {
            aboveMinDot = 0;
        }
        if (belowMaxDot & aboveMinDot) {
            isSlope = 1;
        }
    }
    if (isSlope != 0) {
        localJumpVel[0] = 0.0f;
        localJumpVel[1] = 0.77f;
        localJumpVel[2] = 0.75f;
    } else {
        localJumpVel[0] = 0.0f;
        localJumpVel[1] = 0.77f;
        localJumpVel[2] = 0.75f;
    }
    math_scalar_util_5(((u8 *)&pActor->orient), localJumpVel, &worldJumpVel);
    px = worldJumpVel.x;
    py = worldJumpVel.y;
    pz = worldJumpVel.z;
    bc = pActor->attachFlags;
    pActor->movesizeU.movesize_s = 0xF5;
    pActor->physVelX = px;
    pActor->physVelY = py;
    pActor->physVelZ = pz;
    if (bc != 0) {
        sithPlayerActions_PlayFootstepSound(pActor);
    }
    sithThing_DetachThing(pActor);
}

/* --- member 6: sithPlayerActions_CanStandToCrawl --- */


void sithPlayerActions_CanStandToCrawl(SithThing *pActor) {
    SithVec3Padded dir;
    Rs3dDrawSlot *slot;
    s32 ok = 1;

    dir.x = -def_plane_nrm_x.x;
    dir.y = -def_plane_nrm_x.y;
    dir.z = -def_plane_nrm_x.z;
    sithCollision_SearchForCollisions(pActor->inSector.sectorIndex, pActor, &pActor->pos.x, &dir, 0.045f, 0.04f, 0x200);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if (slot->hit_kind_view.kind & 2) {
            ok = 0;
            break;
        }
        if (slot->hit_kind_view.kind & 1) {
            if (((SithThing *)slot->hit_actor_view.actor)->type == 5 || ((SithThing *)slot->hit_actor_view.actor)->type == 3) {
                continue;
            }
            ok = 0;
            break;
        }
    }
    rs3d_draw_slot_idx--;
    if (ok != 0) {
        sithInventory_SetSwimmingInventory(pActor, 0);
        pActor->movesizeU.movesize = 0x51;
        pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_STAND_TO_CRAWL;
        sithPuppet_SetArmedMode(pActor, 2);
        sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_STAND2CRAWL, 0, 0.14f);
        sithSoundClass_PlayModeFirst(pActor, SITHSOUNDCLASS_CLIMBDOWNONTO);
    }
}
/* --- member 7: sithPlayerActions_Crawl2Stand --- */


s32 sithPlayerActions_Crawl2Stand(SithThing *pActor) {
    SithVec3Padded dir;
    SithMountWallSlot *slot;
    s32 ok = 1;

    dir.x = def_plane_nrm_x.x;
    dir.y = def_plane_nrm_x.y;
    dir.z = def_plane_nrm_x.z;
    sithCollision_SearchForCollisions(pActor->inSector.sectorIndex, pActor, &pActor->pos.x, &dir, 0.115f, 0.04f, 0x200);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if (slot->flags_u8 & 2) {
            ok = 0;
            break;
        }
        if (slot->flags_u8 & 1) {
            ok = 0;
            break;
        }
    }
    rs3d_draw_slot_idx--;
    if (ok == 0) {
        return 0;
    }
    sithInventory_SetSwimmingInventory(pActor, 1);
    pActor->movesizeU.movesize = 0xA3;
    pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_CRAWL_TO_STAND;
    pActor->forceMoveStartPos.x = pActor->pos.x;
    pActor->forceMoveStartPos.y = pActor->pos.y;
    pActor->forceMoveStartPos.z = pActor->pos.z;
    sithPuppet_RemoveAllTracks(pActor);
    sithPuppet_PlayMode(pActor, SITHPUPPETSUBMODE_CRAWL2STAND, 0, 0);
    sithSoundClass_PlayModeFirst(pActor, SITHSOUNDCLASS_CLIMBONTO);
    return 1;
}
/* --- member 8: sithPlayerActions_SearchForCollision --- */


f32 sithPlayerActions_SearchForCollision(SithThing *pThing, s32 unusedArg1Word, f32 *pHitNormalOut, F5_PTR_CELL(void) *ppHitObj, s32 *pHitSectorEntryWord) {
    SithVec3Padded lookDirVec;
    SithVec3Padded probePointVec;
    SithVec3Padded rightDir;
    SithPlayerProbeVecBlock probeOffsets;
    SithVec3Padded faceNormalVec;
    SithVec3Padded probePosVec;
    s32 eyeSector;
    f32 *unusedS4;
    f32 *unusedS5;
    f32 *unusedS6;
    f32 distance;
    s32 *pSlotWord8Ptr;
    s32 probeSector;
    s32 bFloorFound;
    s32 bCannotGrab;
    u16 savedModeWord;
    u32 hitThingWord;
    u32 probeIdx;
    u8 slotFlagsByteA;
    u8 slotFlagsByteB;
    SithSurfRec *pFaceNode;
    SithCollSlot *pDrawSlot;
    void *pHitLedge;

    distance = 0.0f;
    if (sithInventory_GetCurrentWeapon(pThing) != 0) {
        bCannotGrab = 1;
    } else {
        bCannotGrab = sithWeapon_IsMountingWeapon(pThing);
    }
    if (bCannotGrab & 0xFF) {
        return -1.0f;
    }
    {
        lookDirVec.x = pThing->orient.rvec.y;
        lookDirVec.y = pThing->orient.lvec.y;
        lookDirVec.z = pThing->orient.uvec.y;
        probeOffsets.a[2].x = pThing->pos.x;
        probeOffsets.a[2].y = pThing->pos.y;
        probeOffsets.a[2].z = pThing->pos.z + 0.09f;
        eyeSector = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &probeOffsets.a[2], 0.0f);
        if (sithCollision_bFoundHit != 0) {
            return -1.0f;
        }
        {
            f32 orientXFloat = pThing->orient.rvec.x;
            f32 orientYFloat = pThing->orient.lvec.x;
            f32 orientZFloat = pThing->orient.uvec.x;
            rightDir.x = orientXFloat;
            rightDir.y = orientYFloat;
            rightDir.z = orientZFloat;
            probeOffsets.a[0].x = probeOffsets.a[2].x + (orientXFloat * -0.02f);
            probeOffsets.a[0].y = probeOffsets.a[2].y + (orientYFloat * -0.02f);
            probeOffsets.a[0].z = probeOffsets.a[2].z + (orientZFloat * -0.02f);
            probeOffsets.a[1].x = probeOffsets.a[2].x + (orientXFloat * 0.02f);
            probeOffsets.a[1].y = probeOffsets.a[2].y + (orientYFloat * 0.02f);
            probeOffsets.a[1].z = probeOffsets.a[2].z + (orientZFloat * 0.02f);
            probeIdx = 0;
            do {
            probePointVec.x = probeOffsets.a[probeIdx].x;
            probePointVec.y = probeOffsets.a[probeIdx].y;
            probePointVec.z = probeOffsets.a[probeIdx].z;
            pHitLedge = NULL;
            if (probeIdx < 2U) {
                probeSector = sithCollision_FindSectorAtThing(eyeSector, &probeOffsets.a[2], (rdVector3 *)&probePointVec, 0.0f);
                if (sithCollision_bFoundHit != 0) {
                    return -1.0f;
                }
            } else {
                probeSector = eyeSector;
            }
            sithCollision_SearchForCollisions(probeSector, pThing, (rdVector3 *)&probePointVec, &lookDirVec, 0.09f, 0.005f, 0xA00);
            while ((pDrawSlot = sithCollision_PopStack()) != NULL) {
                slotFlagsByteA = pDrawSlot->hitType;
                if (slotFlagsByteA & 2) {
                    pFaceNode = F5_PTR(SithPlayerCollSurfNode, pDrawSlot->pSurfaceCollided);
                    if ((pFaceNode != NULL) && (pFaceNode->flags & SITH_SURFACE_LEDGE)) {
                        f32 fx;
                        f32 fy;
                        f32 fz;
                        faceNormalVec.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[pFaceNode->norm_idx & SITH_SURF_NRM_IDX_MASK].x * F5_INV_FX14_F;
                        faceNormalVec.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[pFaceNode->norm_idx & SITH_SURF_NRM_IDX_MASK].y * F5_INV_FX14_F;
                        faceNormalVec.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[pFaceNode->norm_idx & SITH_SURF_NRM_IDX_MASK].z * F5_INV_FX14_F;
                        fx = pThing->orient.rvec.y;
                        fy = pThing->orient.lvec.y;
                        fz = pThing->orient.uvec.y;
                        probePosVec.x = fx;
                        probePosVec.y = fy;
                        probePosVec.z = fz;
                        if (((fx * faceNormalVec.x) + (fy * faceNormalVec.y) + (fz * faceNormalVec.z)) <= -0.85f) {
                            if (sithPlayerActions_pCurCollidedSurface != (s32)pFaceNode) {
                                distance = pDrawSlot->distance;
                                if (distance < 0.0f) {
                                    distance = 0.0f;
                                }
                                pHitNormalOut[0] = faceNormalVec.x;
                                pHitNormalOut[1] = faceNormalVec.y;
                                pHitNormalOut[2] = faceNormalVec.z;
                                F5_PTR_STORE(ppHitObj, void, pFaceNode);
                                pHitLedge = pFaceNode;
                                *pHitSectorEntryWord = 0;
                            }
                            break;
                        }
                    }
                } else if (slotFlagsByteA & 1) {
                    hitThingWord = (u32)pDrawSlot->tri_meta_word;
                    if ((hitThingWord != (u32)sithPlayerActions_pCurCollidedModelFace) && (hitThingWord & 0x4000)) {
                        f32 fx = -pThing->orient.rvec.y;
                        f32 fy = -pThing->orient.lvec.y;
                        f32 fz = -pThing->orient.uvec.y;
                        probePosVec.x = fx;
                        probePosVec.y = fy;
                        probePosVec.z = fz;
                        if ((((fx * pDrawSlot->hitNormal.x) + (fy * pDrawSlot->hitNormal.y) + (fz * pDrawSlot->hitNormal.z)) > 0.8f) && ((u32)sithPlayerActions_pCurCollidedModelFace != hitThingWord)) {
                            distance = pDrawSlot->distance;
                            if (distance < 0.0f) {
                                distance = 0.0f;
                            }
                            if (probeIdx == 2) {
                                pHitNormalOut[0] = pDrawSlot->surfNormal.x;
                                pHitNormalOut[1] = pDrawSlot->surfNormal.y;
                                pHitNormalOut[2] = pDrawSlot->surfNormal.z;
                                F5_PTR_STORE(ppHitObj, void, (void *)hitThingWord);
                                *pHitSectorEntryWord = (s32)&F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[(hitThingWord >> 0x10) & 0xFFF];
                            }
                            pHitLedge = (void *)pDrawSlot->tri_meta_word;
                        }
                    }
                    break;
                }
            }
            rs3d_draw_slot_idx -= 1;
            if (pHitLedge == NULL) {
                goto done_probe;
            }
            probeIdx += 1;
            } while (probeIdx < 3U);
            bFloorFound = 0;
            savedModeWord = pThing->movesizeU.movesize;
            *(u16 *)&pThing->movesizeU.movesize = 0x51U;
            lookDirVec.x = -def_plane_nrm_x.x;
            lookDirVec.y = -def_plane_nrm_x.y;
            lookDirVec.z = -def_plane_nrm_x.z;
            probePosVec.x = pThing->pos.x;
            probePosVec.y = pThing->pos.y;
            probePosVec.z = pThing->pos.z;
            probePosVec.z = sithPlayerActions_GetFaceTopZ((s32)pHitLedge, *pHitSectorEntryWord);
            sithCollision_SearchForCollisions(sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), (rdVector3 *)&probePosVec, 0.0f), NULL, (rdVector3 *)&probePosVec, &lookDirVec, 0.19f, 0.02f, 0xA00);
            while ((pDrawSlot = sithCollision_PopStack()) != NULL) {
                slotFlagsByteB = pDrawSlot->hitType;
                if (slotFlagsByteB & 2) {
                    if (!(F5_PTR(SithPlayerCollSurfNode, pDrawSlot->pSurfaceCollided)->flags & 0x200000)) {
                        bFloorFound = 1;
                        break;
                    }
                } else if ((slotFlagsByteB & 1) && ((pSlotWord8Ptr = F5_PTR(s32, pDrawSlot->pThingCollided), (*pSlotWord8Ptr & 0x40) != 0)) && ((s32)pSlotWord8Ptr != *pHitSectorEntryWord)) {
                    bFloorFound = 1;
                    break;
                }
            }
            pThing->movesizeU.movesize = savedModeWord;
            rs3d_draw_slot_idx -= 1;
            if (bFloorFound != 0) {
                return -1.0f;
            }
            sithPhysics_ResetThingMovement(pThing);
            sithPlayerActions_pCurCollidedModelFace = (s32)pHitLedge;
done_probe:
            return (pHitLedge != NULL) ? distance : -1.0f;
        }
    }
}

/* --- member 9: sithPlayerActions_CanClimbOn1m --- */


static inline s32 sithPlayerActions_GetModelID(SithThing *o) {
    return F5_PTR(ObjSub, o->aux88U.aux88p)->model_id & 0xFFF;
}
s32 sithPlayerActions_CanClimbOn1m(SithThing *pThing) {
    SithVec3Padded probePosVec;
    SithVec3Padded orientVec;
    SithVec3Padded surfNormal;
    f32 rad;
    f32 dist;
    f32 base_dist;
    s32 hit;
    s32 clear;
    s32 sec;
    s32 flags;
    u32 i;
    Rs3dDrawSlot *rec;

    rad = 0.01f;
    hit = 0;
    clear = 1;
    probePosVec.x = pThing->pos.x;
    probePosVec.y = pThing->pos.y;
    probePosVec.z = pThing->pos.z;
    probePosVec.z = (probePosVec.z - sithPhysics_GetThingHeight(pThing)) + 0.098f;

    orientVec.x = pThing->orient.rvec.y;
    orientVec.y = pThing->orient.lvec.y;
    orientVec.z = pThing->orient.uvec.y;

    dist = ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F) + rad;
    sec = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &probePosVec, 0.0f);
    flags = 0xA00;
    if (sec != 0) {
        sithCollision_SearchForCollisions((void *)sec, pThing, &probePosVec, &orientVec, dist, rad, flags);
        while ((rec = sithCollision_PopStack()) != NULL) {
            if (rec->hit_kind_view.kind & 2) {
                SithWpNorm *s = ((SithWpNorm *)rec->hit_surf_view.surf);
                if (s != NULL) {
                    f32 dot;
                    surfNormal.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[s->z & 0x3FFF].x * F5_INV_FX14_F;
                    surfNormal.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[s->z & 0x3FFF].y * F5_INV_FX14_F;
                    surfNormal.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[s->z & 0x3FFF].z * F5_INV_FX14_F;
                    dot = (surfNormal.x * def_plane_nrm_x.x) + (surfNormal.y * def_plane_nrm_x.y) + (surfNormal.z * def_plane_nrm_x.z);
                    if ((dot < 0.1f) && (dot > -0.1f)) {
                        hit = 1;
                        ground_plane_normal_w.x = -surfNormal.x;
                        ground_plane_normal_w.y = -surfNormal.y;
                        ground_plane_normal_w.z = -surfNormal.z;
                        break;
                    }
                }
            } else if (rec->hit_kind_view.kind & 1) {
                SithThing *obj = ((SithThing *)rec->hit_actor_view.actor);
                if (((obj->aux90U.aux90 & 7) == 1) && (((obj->flagsU.flags & (SITH_TF_STANDON | SITH_TF_MOUNTABLE)) == (SITH_TF_STANDON | SITH_TF_MOUNTABLE)) || (obj->flagsU.flags & SITH_TF_CLIMB_1M_OVERRIDE)) && (rec->normal.z == 0.0f)) {
                    if (((sithPlayerActions_GetModelID(obj) == 0x77B) | (sithPlayerActions_GetModelID(obj) == 0x777))
                        || ((sithPlayerActions_GetModelID(obj) == 0x77A) | (sithPlayerActions_GetModelID(obj) == 0x779))
                        || (sithPlayerActions_GetModelID(obj) == 0x775)) {
                        hit = 0;
                    } else {
                        ground_plane_normal_w.x = -rec->normal.x;
                        ground_plane_normal_w.y = -rec->normal.y;
                        ground_plane_normal_w.z = -rec->normal.z;
                        hit = 1;
                    }
                    break;
                }
            }
        }
        rs3d_draw_slot_idx--;
        if (hit != 0) {
            base_dist = rec->dist + rad;
            probePosVec.z += 0.102f;
            rad = 0.045f;
            dist = (base_dist + 0.092f) - rad;
            for (i = 0; i < 2U; i++) {
                sec = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &probePosVec, 0.0f);
                if ((sec == 0) || (sithCollision_bFoundHit != 0)) {
                    return 0;
                }
                sithCollision_SearchForCollisions((void *)sec, pThing, &probePosVec, &orientVec, dist, rad, flags);
                while ((rec = sithCollision_PopStack()) != NULL) {
                    if (rec->hit_kind_view.kind & 2) {
                        if (((SithWpNorm *)rec->hit_surf_view.surf) != NULL) {
                            clear = 0;
                            break;
                        }
                    } else if (rec->hit_kind_view.kind & 1) {
                        if (rec->face_flags_view.surf_flags_s != 0) {
                            clear = 0;
                            break;
                        }
                    }
                }
                probePosVec.z -= 0.088f;
                rs3d_draw_slot_idx--;
                rad = 0.008f;
                dist = (base_dist + 0.042f) - rad;
            }
            return hit && clear;
        }
    }
    return 0;
}
/* --- member 10: sithPlayerActions_CanClimbOn2m --- */


s32 sithPlayerActions_CanClimbOn2m(SithThing *pThing) {
    SithVec3Padded probePosVec;
    SithVec3Padded probePosBVec;
    SithVec3Padded lookDir;
    s32 hit1;
    s32 hit2;
    s32 clear;
    s32 sec1;
    s32 sec2;
    f32 dist;
    f32 rad;
    s32 flags;
    Rs3dDrawSlot *rec;

    rad = 0.02f;
    hit1 = 0;
    hit2 = 0;
    probePosVec.x = pThing->pos.x;
    probePosVec.y = pThing->pos.y;
    probePosVec.z = pThing->pos.z;
    probePosVec.z = (probePosVec.z - sithPhysics_GetThingHeight(pThing)) + 0.15f;

    lookDir.x = pThing->orient.rvec.y;
    lookDir.y = pThing->orient.lvec.y;
    lookDir.z = pThing->orient.uvec.y;

    dist = ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F) + 0.01f;
    sec1 = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &probePosVec, 0.0f);
    flags = 0xA00;
    if (sec1 == 0) {
        return 0;
    }

    sithCollision_SearchForCollisions((void *)sec1, pThing, &probePosVec, &lookDir, dist, rad, flags);
    while ((rec = sithCollision_PopStack()) != NULL) {
        if (rec->hit_kind_view.kind & 2) {
            SithSurfRec *s = ((SithSurfRec *)rec->hit_surf_view.surf);
            if ((s != NULL) && (s->flags & 0x01000000) && (rec->dist < 0.04f)) {
                f32 nx = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[s->norm_idx & SITH_SURF_NRM_IDX_MASK].x * F5_INV_FX14_F;
                f32 ny = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[s->norm_idx & SITH_SURF_NRM_IDX_MASK].y * F5_INV_FX14_F;
                f32 nz = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[s->norm_idx & SITH_SURF_NRM_IDX_MASK].z * F5_INV_FX14_F;
                ground_plane_normal_w.x = -nx;
                ground_plane_normal_w.y = -ny;
                ground_plane_normal_w.z = -nz;
                hit1 = 1;
                sithPlayerActions_climbLedgeDist = rec->dist;
                break;
            }
        } else if (rec->hit_kind_view.kind & 1) {
            if ((((HitObj *)rec->hit_actor_view.actor) != NULL) && (((HitObj *)rec->hit_actor_view.actor)->flags & 0x04000000) && (rec->dist < 0.04f)) {
                ground_plane_normal_w.x = rec->normal.x;
                ground_plane_normal_w.y = rec->normal.y;
                ground_plane_normal_w.z = rec->normal.z;
                ground_plane_normal_w.x = -ground_plane_normal_w.x;
                ground_plane_normal_w.y = -ground_plane_normal_w.y;
                ground_plane_normal_w.z = -ground_plane_normal_w.z;
                hit1 = 1;
                sithPlayerActions_climbLedgeDist = rec->dist;
                break;
            }
        }
    }
    rs3d_draw_slot_idx--;

    if (hit1 != 0) {
        probePosBVec.x = probePosVec.x;
        probePosBVec.y = probePosVec.y;
        probePosBVec.z = probePosVec.z + 0.105000004f;
        sec2 = sithCollision_FindSectorAtThing(sec1, (rdVector3 *)&probePosVec, &probePosBVec, 0.0f);
        if (sec2 == 0) {
            return 0;
        }
        rad = 0.045f;
        dist = ((f32)pThing->movesizeU.movesize * F5_INV_FX12_F) + 0.05f;
        sithCollision_SearchForCollisions((void *)sec2, pThing, &probePosBVec, &lookDir, dist, rad, flags);
        while ((rec = sithCollision_PopStack()) != NULL) {
            if (rec->hit_kind_view.kind & 2) {
                if (((SithSurfRec *)rec->hit_surf_view.surf) != NULL) {
                    hit2 = 1;
                    break;
                }
            } else if (rec->hit_kind_view.kind & 1) {
                hit2 = 1;
                break;
            }
        }
        rs3d_draw_slot_idx--;
    }

    clear = 1;
    dist = 0.2f;
    rad = 0.01f;
    sithCollision_SearchForCollisions((void *)pThing->inSector.sectorIndex, pThing, ((rdVector3 *)&pThing->pos), &def_plane_nrm_x, dist, rad, flags);
    while ((rec = sithCollision_PopStack()) != NULL) {
        if (rec->hit_kind_view.kind & 2) {
            if (((SithSurfRec *)rec->hit_surf_view.surf) != NULL) {
                clear = 0;
                break;
            }
        } else if (rec->hit_kind_view.kind & 1) {
            if ((SithThing *)((HitObj *)rec->hit_actor_view.actor) != pThing) {
                clear = 0;
                break;
            }
        }
    }
    rs3d_draw_slot_idx--;

    if (clear != 0) {
        if ((hit1 != 0) & (hit2 != 0)) {
            return 0;
        }
    } else {
        return 0;
    }
    if ((hit1 != 0) & (hit2 == 0)) {
        return 1;
    }
    return hit1;
}
/* --- member 11: sithPlayerActions_SearchClimbSurface --- */


s32 sithPlayerActions_SearchClimbSurface(SithThing *actor, F5Vec3f *dir) {
    SithVec3Padded v_norm;
    SithVec3Padded v_down;
    SithVec3Padded v_neg_dir;
    SithVec3Padded v_probe;
    SithVec3Padded v_probe_end;
    SithVec3Padded v_delta;
    s32 found_b;
    s32 found_tall;
    s32 found_a;
    void *cmd;
    SithCollSlot *hit;
    f32 dot;
    s32 mask;

    v_down.x = 0.0f;
    v_down.y = 0.0f;
    v_down.z = -1.0f;

    if (sithInventory_GetCurrentWeapon(actor) != 0) {
        return 0;
    }
    if (sithWeapon_IsMountingWeapon(actor) != 0) {
        return 0;
    }

    found_tall = 0;
    mask = 0xA00;
    v_probe.x = actor->pos.x + (dir->x * 0.046f);
    v_probe.y = actor->pos.y + (dir->y * 0.046f);
    v_probe.z = actor->pos.z + (dir->z * 0.046f);
    cmd = sithCollision_CheckPathClear(F5_PTR(void, actor->inSector.pInSector), ((F5Vec3f *)&actor->pos), (F5Vec3f *)&v_probe, (f32)actor->movesizeU.movesize * F5_INV_FX12_F, mask);

    if (sithCollision_bFoundHit != 0) {
        return 0;
    }

    v_probe_end.x = v_probe.x + (v_down.x * (((f32)actor->movesizeU.movesize * F5_INV_FX12_F) + 0.1f));
    v_probe_end.y = v_probe.y + (v_down.y * (((f32)actor->movesizeU.movesize * F5_INV_FX12_F) + 0.1f));
    v_probe_end.z = v_probe.z + (v_down.z * (((f32)actor->movesizeU.movesize * F5_INV_FX12_F) + 0.1f));
    sithCollision_SearchForCollisions(cmd, NULL, (F5Vec3f *)&v_probe, (F5Vec3f *)&v_down, ((f32)actor->movesizeU.movesize * F5_INV_FX12_F) + 0.1f, 0.0f, mask);

    while ((hit = sithCollision_PopStack()) != NULL) {
        if (hit->hitType & 2) {
            if (F5_PTR(SithSurfRec, hit->pSurfaceCollided) == NULL) {
                rs3d_draw_slot_idx--;
                return 0;
            }
            if ((F5_PTR(SithSurfRec, hit->pSurfaceCollided)->flags & 0x2000) && hit->surfNormal.z > 0.1f) {
                v_norm.x = hit->surfNormal.x;
                v_norm.y = hit->surfNormal.y;
                v_norm.z = 0.0f;
                vec3_normalize((F5Vec3f *)&v_norm);
                dot = (dir->x * v_norm.x) + (dir->y * v_norm.y) + (dir->z * v_norm.z);
                if (dot > 0.8f) {
                    SithSurfRec *surf = F5_PTR(SithSurfRec, hit->pSurfaceCollided);
                    ground_plane_normal_w.x = hit->surfNormal.x;
                    ground_plane_normal_w.y = hit->surfNormal.y;
                    ground_plane_normal_w.z = hit->surfNormal.z;
                    sithPlayerActions_pCurClimbSurface = (u32)(surf);
                    g_sithPlayer_climbHitSector = hit->collidedIdx;
                    sithPlayerActions_vecClimbWallNormal.x = -v_norm.x;
                    sithPlayerActions_vecClimbWallNormal.y = -v_norm.y;
                    sithPlayerActions_vecClimbWallNormal.z = -v_norm.z;
                    sithPlayerControls_SnapToClimbSurfacePlane(0x10, surf);
                    sithPlayerControls_BuildClimbEdgeProbeBits(0);
                    if (sithPlayerActions_climbProbeFlags & 3) {
                        f32 t;
                        v_delta.x = sithCollision_vecHitPos.x - actor->pos.x;
                        v_delta.y = sithCollision_vecHitPos.y - actor->pos.y;
                        t = (((v_delta.x * v_norm.x) + (v_delta.y * v_norm.y)) - 0.025f) / dot;
                        sithCollision_vecPendingThingPos.x = actor->pos.x + (dir->x * t);
                        sithCollision_vecPendingThingPos.y = actor->pos.y + (dir->y * t);
                        sithCollision_vecPendingThingPos.z = actor->pos.z + (dir->z * t);
                    } else {
                        sithCollision_vecPendingThingPos.x = sithCollision_vecHitPos.x;
                        sithCollision_vecPendingThingPos.y = sithCollision_vecHitPos.y;
                        sithCollision_vecPendingThingPos.z = actor->pos.z;
                        sithCollision_vecPendingThingPos.x += v_norm.x * -0.025f;
                        sithCollision_vecPendingThingPos.y += v_norm.y * -0.025f;
                        sithCollision_vecPendingThingPos.z += v_norm.z * -0.025f;
                    }
                    sithCollision_vecPendingThingPos.x += v_norm.x * -0.02f;
                    sithCollision_vecPendingThingPos.y += v_norm.y * -0.02f;
                    sithCollision_vecPendingThingPos.z += v_norm.z * -0.02f;
                    rs3d_draw_slot_idx--;
                    return 3;
                }
            } else {
                rs3d_draw_slot_idx--;
                return 0;
            }
        } else if (hit->hitType & 1) {
            rs3d_draw_slot_idx--;
            return 0;
        }
    }

    rs3d_draw_slot_idx--;
    cmd = sithCollision_CheckPathClear(cmd, (F5Vec3f *)&v_probe, (F5Vec3f *)&v_probe_end, 0.0f, mask);
    found_a = 0;
    found_b = 0;
    v_neg_dir.x = -dir->x;
    v_neg_dir.y = -dir->y;
    v_neg_dir.z = -dir->z;
    sithCollision_SearchForCollisions(cmd, NULL, (F5Vec3f *)&v_probe_end, (F5Vec3f *)&v_neg_dir, 0.046f, (f32)actor->movesizeU.movesize * F5_INV_FX12_F, mask);

    while ((hit = sithCollision_PopStack()) != NULL) {
        if (hit->hitType & 2) {
            if (F5_PTR(SithSurfRec, hit->pSurfaceCollided) != NULL && (F5_PTR(SithSurfRec, hit->pSurfaceCollided)->flags & 0x01002000)) {
                if (hit->surfNormal.z > 0.1f) {
                    found_tall = 1;
                }
                v_norm.x = hit->surfNormal.x;
                v_norm.y = hit->surfNormal.y;
                v_norm.z = 0.0f;
                vec3_normalize((F5Vec3f *)&v_norm);
                dot = (dir->x * v_norm.x) + (dir->y * v_norm.y) + (dir->z * v_norm.z);
                if (dot > 0.8f) {
                    SithSurfRec *surf = F5_PTR(SithSurfRec, hit->pSurfaceCollided);
                    if (surf->flags & SITH_SURFACE_LEDGE) {
                        f32 t;
                        ground_plane_normal_w.x = hit->surfNormal.x;
                        ground_plane_normal_w.y = hit->surfNormal.y;
                        ground_plane_normal_w.z = hit->surfNormal.z;
                        g_sithPlayer_climbHitSector = hit->collidedIdx;
                        sithPlayerActions_pCurClimbSurface = (u32)(surf);
                        sithPlayerActions_vecClimbWallNormal.x = -v_norm.x;
                        sithPlayerActions_vecClimbWallNormal.y = -v_norm.y;
                        sithPlayerActions_vecClimbWallNormal.z = -v_norm.z;
                        sithPlayerControls_GetClimbSurfaceCenter(surf);
                        v_delta.x = sithCollision_vecHitPos.x - actor->pos.x;
                        v_delta.y = sithCollision_vecHitPos.y - actor->pos.y;
                        t = (((v_delta.x * v_norm.x) + (v_delta.y * v_norm.y)) - 0.025f) / dot;
                        sithCollision_vecPendingThingPos.x = actor->pos.x + (dir->x * t);
                        sithCollision_vecPendingThingPos.y = actor->pos.y + (dir->y * t);
                        sithCollision_vecPendingThingPos.z = actor->pos.z + (dir->z * t);
                        found_b = 1;
                        break;
                    } else if (surf->flags & SITH_SURFACE_CLIMBABLE) {
                        ground_plane_normal_w.x = hit->surfNormal.x;
                        ground_plane_normal_w.y = hit->surfNormal.y;
                        ground_plane_normal_w.z = hit->surfNormal.z;
                        g_sithPlayer_climbHitSector = hit->collidedIdx;
                        sithPlayerActions_pCurClimbSurface = (u32)(surf);
                        sithPlayerActions_vecClimbWallNormal.x = -v_norm.x;
                        sithPlayerActions_vecClimbWallNormal.y = -v_norm.y;
                        sithPlayerActions_vecClimbWallNormal.z = -v_norm.z;
                        sithPlayerControls_SnapToClimbSurfacePlane(0x10, surf);
                        sithPlayerControls_BuildClimbEdgeProbeBits(0);
                        found_a = 1;
                        if (sithPlayerActions_climbProbeFlags & 3) {
                            f32 t;
                            v_delta.x = sithCollision_vecHitPos.x - actor->pos.x;
                            v_delta.y = sithCollision_vecHitPos.y - actor->pos.y;
                            t = (((v_delta.x * v_norm.x) + (v_delta.y * v_norm.y)) - 0.025f) / dot;
                            sithCollision_vecPendingThingPos.x = actor->pos.x + (dir->x * t);
                            sithCollision_vecPendingThingPos.y = actor->pos.y + (dir->y * t);
                            sithCollision_vecPendingThingPos.z = actor->pos.z + (dir->z * t);
                        } else {
                            sithCollision_vecPendingThingPos.x = sithCollision_vecHitPos.x;
                            sithCollision_vecPendingThingPos.y = sithCollision_vecHitPos.y;
                            sithCollision_vecPendingThingPos.z = actor->pos.z;
                            sithCollision_vecPendingThingPos.x += ground_plane_normal_w.x * -0.025f;
                            sithCollision_vecPendingThingPos.y += ground_plane_normal_w.y * -0.025f;
                            sithCollision_vecPendingThingPos.z += ground_plane_normal_w.z * -0.025f;
                        }
                        break;
                    }
                }
            }
        } else if ((hit->hitType & 1) && (hit->tri_meta_word & 0x4000)) {
            ground_plane_normal_w.x = hit->surfNormal.x;
            ground_plane_normal_w.y = hit->surfNormal.y;
            ground_plane_normal_w.z = hit->surfNormal.z;
            sithPlayerActions_vecClimbWallNormal.x = -hit->surfNormal.x;
            sithPlayerActions_vecClimbWallNormal.y = -hit->surfNormal.y;
            sithPlayerActions_vecClimbWallNormal.z = 0.0f;
            vec3_normalize(&sithPlayerActions_vecClimbWallNormal);
            dot = (hit->surfNormal.x * dir->x) + (hit->surfNormal.y * dir->y) + (hit->surfNormal.z * dir->z);
            if (dot > 0.8f) {
                f32 off = 0.02f / dot;
                sithCollision_vecPendingThingPos.x = actor->pos.x + (dir->x * ((0.046f - hit->distance) - off));
                sithCollision_vecPendingThingPos.y = actor->pos.y + (dir->y * ((0.046f - hit->distance) - off));
                sithCollision_vecPendingThingPos.z = actor->pos.z + (dir->z * ((0.046f - hit->distance) - off));
                found_b = 1;
                sithPlayerActions_pCurClimbSurface = (u32)F5_PTR(SithSurfRec, hit->pSurfaceCollided);
                break;
            }
        }
    }

    rs3d_draw_slot_idx--;
    if ((found_a != 0) | (found_b != 0)) {
        if (found_tall == 0) {
            v_probe_end.x = v_probe.x + (v_down.x * (((f32)actor->movesizeU.movesize * F5_INV_FX12_F) + 0.21f));
            v_probe_end.y = v_probe.y + (v_down.y * (((f32)actor->movesizeU.movesize * F5_INV_FX12_F) + 0.21f));
            v_probe_end.z = v_probe.z + (v_down.z * (((f32)actor->movesizeU.movesize * F5_INV_FX12_F) + 0.21f));
            sithCollision_CheckPathClear(cmd, (F5Vec3f *)&v_probe, (F5Vec3f *)&v_probe_end, 0.0f, mask);
            if (sithCollision_bFoundHit != 0) {
                return 0;
            }
        }
    }
    if (found_a != 0) {
        if (found_tall != 0) {
            sithCollision_vecPendingThingPos.x += v_norm.x * -0.02f;
            sithCollision_vecPendingThingPos.y += v_norm.y * -0.02f;
            sithCollision_vecPendingThingPos.z += v_norm.z * -0.02f;
            return 3;
        }
        return 1;
    }
    if (found_b != 0) {
        return 2;
    }
    return 0;
}

/* --- member 12: sithPlayerActions_ActorGrabLedge --- */


void sithPlayerActions_ActorGrabLedge(SithThing *pThing, f32 unusedArg1Word, rdVector3 *pHitSurfNormalVec, u32 hitFacePackedWord, SithThing *pHitMesh)
{
  SithWpNorm *pMeshElem;
  SithVec3Padded ledgePointVec;
  SithVec3Padded actorPosVec;
  SithVec3Padded ledgePosVec;
  SithVec3Padded lookDir;
  s32 vertBaseWord;
  s32 meshAllocOutWordB;
  f32 actorPosYFloat;
  f32 actorPosXFloat;
  f32 meshPosZFloat;
  f32 planeDistFloat;
  f32 unusedF0;
  f32 topZ;
  s16 maxZRaw;
  s16 vertCoordWord;
  s32 faceDataOffWord;
  s32 wpVertBaseWord;
  s32 hitSectorWord;
  u16 *pVertIndices;
  u16 vertIdxWord;
  SithWpNorm *pVertElem;
  lookDir.x = -pHitSurfNormalVec->x;
  lookDir.y = -pHitSurfNormalVec->y;
  lookDir.z = -pHitSurfNormalVec->z;
  pThing->moveStatusU.moveStatus_s = SITHPLAYERMOVE_HANGING;
  sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_HANGLEDGE, 0, 0.0f);
  if (pHitMesh != NULL)
  {
    mesh_vertex_slot_alloc(pHitMesh->aux88U.aux88, &vertBaseWord, &meshAllocOutWordB);
    {
      u8 *base88 = F5_PTR_LOAD((((((hitFacePackedWord >> 0x10) & 0xFFF) * 0x1FC) + (F5_PTR_LOAD((((u8 *) world_ptr) + 0x14), u8))) + 0x88), u8);
      s32 off22 = (((((u32) (hitFacePackedWord & 0x3C00)) >> 0xA) | ((hitFacePackedWord >> 0x18) & 0xF0)) * 0x16) + 0x22;
      u16 *ptr = (u16 *) ((F5_PTR_LOAD((((((hitFacePackedWord >> 0x10) & 0xFFF) * 0x1FC) + (F5_PTR_LOAD((((u8 *) world_ptr) + 0x14), u8))) + 0x88), u8)) + off22);
      faceDataOffWord = (hitFacePackedWord & 0x3FF) * 2;
      if (ptr[4] != 0xFFFF)
      {
        pVertIndices = (u16 *)((((F5_PTR_LOAD((((u8 *) ((void *)((WorldCtx *)world_ptr)->mesh_ctx)) + 0x32C), u8)) + ptr[4]) + faceDataOffWord) + 2);
      }
      else
      {
        pVertIndices = F5_PTR(u16, faceDataOffWord + 2);
      }
    }
    topZ = -1e30f;
      do
      {
        vertIdxWord = *pVertIndices;
        pVertElem = F5_PTR(SithWpNorm, ((vertIdxWord & 0x7FFF) * 6) + vertBaseWord);
        ledgePointVec.x = ((f32) ((s32) pVertElem->x)) * F5_INV_FX12_F;
        ledgePointVec.y = ((f32) ((s32) pVertElem->y)) * F5_INV_FX12_F;
        ledgePointVec.z = ((f32) ((s32) pVertElem->z)) * F5_INV_FX12_F;
        math_scalar_util_5((u8 *)&((SithThing *)pHitMesh)->orient.rvec.x, &ledgePointVec, &ledgePointVec);
        pVertIndices += 1;
        topZ = (ledgePointVec.z < topZ) ? (topZ) : (ledgePointVec.z);
      }
      while (!(vertIdxWord & 0x8000));
      meshPosZFloat = pHitMesh->pos.z;
      topZ = topZ + meshPosZFloat;
    ledgePointVec.x += pHitMesh->pos.x;
    ledgePointVec.y += pHitMesh->pos.y;
    ledgePointVec.z += meshPosZFloat;
  }
  else
  {
    wpVertBaseWord = (s32)F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts;
    vertBaseWord = wpVertBaseWord;
    pVertIndices = link_word_tile_cell_lookup(hitFacePackedWord);
    ledgePointVec.x = ((f32) ((s32) F5_PTR(SithWpNorm, vertBaseWord)[*pVertIndices].x)) * F5_INV_FX8_F;
    ledgePointVec.y = ((f32) ((s32) F5_PTR(SithWpNorm, vertBaseWord)[*pVertIndices].y)) * F5_INV_FX8_F;
    maxZRaw = -0x8000;
    ledgePointVec.z = ((f32) ((s32) F5_PTR(SithWpNorm, vertBaseWord)[*pVertIndices].z)) * F5_INV_FX8_F;
    do
    {
      vertIdxWord = *pVertIndices;
      vertCoordWord = (pMeshElem = (SithWpNorm *) ((u32)vertBaseWord))[vertIdxWord & 0x7FFF].z;
      pVertIndices += 1;
      if (maxZRaw < vertCoordWord)
      {
        maxZRaw = vertCoordWord;
      }
    }
    while (!(vertIdxWord & 0x8000));
    topZ = ((f32) ((s32) maxZRaw)) * F5_INV_FX8_F;
  }
  actorPosXFloat = pThing->pos.x;
  actorPosYFloat = pThing->pos.y;
  planeDistFloat = (((pHitSurfNormalVec->x * (actorPosXFloat - ledgePointVec.x)) + (pHitSurfNormalVec->y * (actorPosYFloat - ledgePointVec.y))) + (pHitSurfNormalVec->z * (topZ - ledgePointVec.z))) - 0.024f;
  ledgePosVec.z = topZ;
  actorPosVec.x = actorPosXFloat;
  actorPosVec.y = actorPosYFloat;
  ledgePosVec.x = actorPosXFloat;
  actorPosVec.z = pThing->pos.z;
  (&ledgePosVec)->y = actorPosYFloat;
  pThing->pos.z = (f32) (topZ - 0.1219f);
  pThing->pos.x = (f32) (actorPosXFloat + (lookDir.x * planeDistFloat));
  pThing->pos.y = (f32) (actorPosYFloat + (lookDir.y * planeDistFloat));
  hitSectorWord = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, &actorPosVec, &pThing->pos.x, 0.0f);
  if (hitSectorWord != pThing->inSector.sectorIndex)
  {
    sithThing_ExitSector(pThing);
    sithThing_EnterSector(pThing, hitSectorWord, 1, 0);
  }
  sithPlayerActions_pCurCollidedSurface = (s32) hitFacePackedWord;
  if (pHitMesh != NULL)
  {
    sithThing_AttachThingToThingFace(pThing, hitFacePackedWord, pHitSurfNormalVec, 1);
    sithThing_BuildLedgeOrientationBasis(pThing, pHitSurfNormalVec);
  }
  else
  {
    sithThing_AttachThingToClimbSurface(pThing, hitFacePackedWord, 1);
  }
  sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_HANGLEDGE, 0, 0.0f);
  pThing->flags3U.flags3_s = (s32) (pThing->flags3U.flags3_s & (~0x40));
  sithInventory_SetSwimmingInventory(pThing, 0);
  track_idx_stream_acquire_gate(8, 1.0f);
}

/* --- member 13: sithPlayerActions_ClimbDownToIdle --- */


s32 sithPlayerActions_ClimbDownToIdle(SithThing *pActor) {
    SithVec3Padded dir;
    Rs3dDrawSlot *slot;

    dir.x = pActor->orient.rvec.y;
    dir.y = pActor->orient.lvec.y;
    dir.z = pActor->orient.uvec.y;
    sithCollision_SearchForCollisions(pActor->inSector.sectorIndex, pActor, &pActor->pos.x, &dir, (f32)pActor->movesizeU.movesize * F5_INV_FX12_F, (f32)pActor->movesizeU.movesize * F5_INV_FX12_F, 0xA00);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if (F5_BE_U32_B0_MASK(slot->hit_kind_view.flags_w, 0x42U) && ((u32 *)slot->hit_surf_view.surf) != NULL && (*((u32 *)slot->hit_surf_view.surf) & 0x2000)) {
            pActor->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBIDLE;
            sithPlayerActions_MoveToClimbSector(pActor, ((u32 *)slot->hit_surf_view.surf));
            sithThing_AttachThingToClimbSurface(pActor, ((u32 *)slot->hit_surf_view.surf), 1);
            sithPuppet_PlayForceMoveMode(pActor, SITHPUPPETSUBMODE_CLIMBWALLIDLE, 0, 1.0f);
            pActor->flags3U.flags3 &= ~SITH_PF_FLOORSTICK;
            sithInventory_SetSwimmingInventory(pActor, 1);
            break;
        }
    }
    rs3d_draw_slot_idx--;
    return 1;
}
/* --- member 14: sithPlayerActions_CanPullUp --- */


s32 sithPlayerActions_CanPullUp(SithThing *pThing) {
    SithVec3Padded probeDirVec;
    SithVec3Padded probeTopPosVec;
    Rs3dDrawSlot *slot;
    s32 ok1;
    s32 ok2;
    s32 ret;
    s32 hit;
    s32 val;
    s32 flags;
    f32 a;
    f32 b;

    a = 0.22f;
    b = 0.015f;
    ok1 = 1;
    flags = 0xA00;
    sithCollision_SearchForCollisions(pThing->inSector.sectorIndex, pThing, ((rdVector3 *)&pThing->pos), &def_plane_nrm_x, a, b, flags);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if (slot->hit_kind_view.kind & 2) {
            val = slot->hit_surf_view.surf_s;
        } else {
            val = slot->hit_kind_view.kind & 1;
        }
        if (val != 0) {
            ok1 = 0;
            break;
        }
    }
    rs3d_draw_slot_idx -= 1;
    if (ok1 == 0) {
        return 0;
    }
    ret = 1;
    ok2 = 1;
    probeTopPosVec.x = pThing->pos.x;
    probeTopPosVec.y = pThing->pos.y;
    probeTopPosVec.z = pThing->pos.z + 0.178f;
    hit = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &probeTopPosVec, 0.0f);
    if (hit == 0) {
        return 0;
    }
    a = 0.07f;
    b = 0.01f;
    probeDirVec.x = pThing->orient.rvec.y;
    probeDirVec.y = pThing->orient.lvec.y;
    probeDirVec.z = pThing->orient.uvec.y;
    sithCollision_SearchForCollisions(hit, NULL, &probeTopPosVec, &probeDirVec, a, b, flags);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if (slot->hit_kind_view.kind & 2) {
            val = slot->hit_surf_view.surf_s;
        } else {
            val = slot->hit_kind_view.kind & 1;
        }
        if (val != 0) {
            ok2 = 0;
            break;
        }
    }
    rs3d_draw_slot_idx -= 1;
    if (ok2 == 0) {
        return 0;
    }
    probeTopPosVec.z += 0.069f;
    hit = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), &probeTopPosVec, 0.0f);
    if (hit == 0) {
        return 0;
    }
    a = 0.07f;
    b = 0.02f;
    probeDirVec.x = pThing->orient.rvec.y;
    probeDirVec.y = pThing->orient.lvec.y;
    probeDirVec.z = pThing->orient.uvec.y;
    sithCollision_SearchForCollisions(hit, NULL, &probeTopPosVec, &probeDirVec, a, b, flags);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if (slot->hit_kind_view.kind & 2) {
            if (slot->hit_surf_view.surf_s != 0) {
                ret = 0;
                break;
            }
        } else {
            if (slot->hit_kind_view.kind & 1) {
                ret = 0;
                break;
            }
        }
    }
    rs3d_draw_slot_idx -= 1;
    return ret;
}
/* --- member 15: sithPlayerActions_ProbeClimbMove --- */


s32 sithPlayerActions_ProbeClimbMove(SithThing *pThing, rdVector3 *pPointVec, u8 *pHitFlagByte) {
    static const rdVector3 collision_vec3 = { 0.0f, 0.0f, -1.0f };
    SithVec3Padded planeNormalVec;
    SithVec3Padded vertPosVec;
    SithVec3Padded horizVecA;
    SithVec3Padded horizVecB;
    f32 rad;
    s32 box;
    s32 ret;
    Rs3dDrawSlot *slot;

    *(rdVector3 *)&planeNormalVec = collision_vec3;
    rad = (f32)pThing->movesizeU.movesize * F5_INV_FX13_F;
    box = sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, ((rdVector3 *)&pThing->pos), pPointVec, 0.0f);
    ret = 0;
    if (sithCollision_bFoundHit != 0) {
        return 2;
    }

    sithCollision_SearchForCollisions(box, pThing, pPointVec, &planeNormalVec,
                       sithPhysics_GetThingHeight(pThing) + 0.115f,
                       rad, 0xA00);

    while ((slot = sithCollision_PopStack()) != 0) {
        u8 flags = slot->hit_kind_view.kind;
        if (flags & 2) {
            SithSurfRec *n = (SithSurfRec *)slot->hit_surf_view.surf;
            u32 nf0;
            vertPosVec.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[n->norm_idx & SITH_SURF_NRM_IDX_MASK].x * 6.1035156e-05f;
            vertPosVec.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[n->norm_idx & SITH_SURF_NRM_IDX_MASK].y * 6.1035156e-05f;
            vertPosVec.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[n->norm_idx & SITH_SURF_NRM_IDX_MASK].z * 6.1035156e-05f;
            nf0 = n->flags;
            if (nf0 & 0x00200001) {
                u8 byteVal = pThing->moveStatusU.moveStatus;
                if ((u32)(byteVal - 4) < 2 && (nf0 & 0x00060000)) {
                    ret = 0;
                    break;
                }
                if (nf0 & 0x00200000) {
                    ret = 0;
                    break;
                }
                {
                    f32 dot = vertPosVec.x * def_plane_nrm_x.x + vertPosVec.y * def_plane_nrm_x.y + vertPosVec.z * def_plane_nrm_x.z;
                    if ((dot < 0.8f) && (dot > 0.69f)) {
                        if (pThing->flags2U.flags2 & SITH_AF_CONTROLSDISABLED) {
                            ret = 1;
                        } else if (byteVal != 2) {
                            ret = 0;
                        } else {
                            f32 d2;
                            horizVecA.x = vertPosVec.x;
                            horizVecA.y = vertPosVec.y;
                            horizVecA.z = 0.0f;
                            vec3_normalize(&horizVecA);
                            horizVecB.x = pThing->orient.rvec.y;
                            horizVecB.y = pThing->orient.lvec.y;
                            horizVecB.z = 0.0f;
                            vec3_normalize(&horizVecB);
                            d2 = horizVecB.x * horizVecA.x + horizVecB.y * horizVecA.y + horizVecB.z * horizVecA.z;
                            ret = (d2 > 0.0f) ? 0 : 3;
                        }
                    } else {
                        ret = (dot < 0.69f) ? 0 : 1;
                    }
                }
            } else {
                if (vertPosVec.z < 0.6293204f) {
                    if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_RUNNING) {
                        ret = 0;
                    } else {
                        f32 d2;
                        horizVecB.x = vertPosVec.x;
                        horizVecB.y = vertPosVec.y;
                        horizVecB.z = 0.0f;
                        vec3_normalize(&horizVecB);
                        horizVecA.x = pThing->orient.rvec.y;
                        horizVecA.y = pThing->orient.lvec.y;
                        horizVecA.z = 0.0f;
                        vec3_normalize(&horizVecA);
                        d2 = horizVecA.x * horizVecB.x + horizVecA.y * horizVecB.y + horizVecA.z * horizVecB.z;
                        ret = (d2 > 0.0f) ? 0 : 3;
                    }
                } else {
                    ret = 2;
                }
            }
            if (pHitFlagByte != 0) {
                if ((pThing->attachFlags & SITH_ATTACH_SURFACE) && &F5_PTR(SithPlayerProbeNode, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s] == (SithPlayerProbeNode *)slot->hit_surf_view.surf) {
                    *pHitFlagByte = 0;
                } else {
                    *pHitFlagByte = 1;
                }
            }
            break;
        } else if (flags & 1) {
            SithThing *thing = ((SithThing *)slot->hit_actor_view.actor);
            if (!(thing->flagsU.flags & SITH_TF_STANDON) && thing->type != SITH_THING_ITEM) {
                ret = 0;
                break;
            }
            ret = 1;
            if (pHitFlagByte != 0) {
                if ((pThing->attachFlags & SITH_ATTACH_THINGFACE) && &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[pThing->surfIdxU.surfIdx_h & 0xFFF] == (SithThing *)thing) {
                    *pHitFlagByte = 0;
                } else {
                    *pHitFlagByte = ret;
                }
            }
            break;
        } else if (flags & 0x20) {
            if (((u8 *)F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals))[slot->sector_id_view.h.surface_items_14_word * 2] & 8) {
                *pHitFlagByte = 0;
                ret = 0;
                break;
            }
        }
    }
    rs3d_draw_slot_idx--;
    return ret;
}
/* --- member 16: sithPlayerActions_MoveToClimbSector --- */


void sithPlayerActions_MoveToClimbSector(SithThing *pThing, SithSurfRec *pClimbSector) {
    SithVec3Padded climbDirVec;
    SithVec3Padded climbSideVec;
    SithVec3Padded snappedPosVec;
    SithVec3Padded centeredPos;
    SithVec3Padded centerDeltaVec;
    u16 *p;
    s16 min_x;
    int minXSentinelWord;
    s16 max_x;
    s16 min_y;
    s16 max_y;
    u16 val;
    f32 mid_x;
    f32 mid_y;
    s32 res;

    climbDirVec.x = ((f32) (&F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[pClimbSector->norm_idx & SITH_SURF_NRM_IDX_MASK])->x) * 6.103515625e-5f;
    climbDirVec.y = ((f32) (&F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[pClimbSector->norm_idx & SITH_SURF_NRM_IDX_MASK])->y) * 6.103515625e-5f;
    climbDirVec.z = 0.0f;
    vec3_normalize(&climbDirVec.x);
    minXSentinelWord = 0x7FFF;
    climbSideVec.x = (climbDirVec.y * def_plane_nrm_x.z) - (climbDirVec.z * def_plane_nrm_x.y);
    climbSideVec.y = (climbDirVec.z * def_plane_nrm_x.x) - (climbDirVec.x * def_plane_nrm_x.z);
    climbSideVec.z = (climbDirVec.x * def_plane_nrm_x.y) - (climbDirVec.y * def_plane_nrm_x.x);
    min_y = 0x7FFF;
    min_x = minXSentinelWord;
    max_y = -0x8000;
    max_x = -0x8000;
    p = link_word_tile_cell_lookup((s32) pClimbSector);
    do {
        SithWpNorm *pt;
        val = *(p++);
        pt = (SithWpNorm *)(((val & 0x7FFF) * sizeof(SithWpNorm)) + (u32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts));
        max_x = (pt->x < max_x) ? (s32)max_x : (s32)pt->x;
        min_x = (min_x < pt->x) ? (s32)min_x : (s32)pt->x;
        max_y = (pt->y < max_y) ? (s32)max_y : (s32)pt->y;
        min_y = (min_y < pt->y) ? (s32)min_y : (s32)pt->y;
    } while (!(val & 0x8000));
    mid_x = ((f32) (((max_x - min_x) / 2) + min_x)) * F5_INV_FX8_F;
    mid_y = ((f32) (((max_y - min_y) / 2) + min_y)) * F5_INV_FX8_F;
    centerDeltaVec.x = mid_x - pThing->pos.x;
    centerDeltaVec.y = mid_y - pThing->pos.y;
    centerDeltaVec.z = 0.0f;
    centeredPos.x = pThing->pos.x + centerDeltaVec.x;
    centeredPos.y = pThing->pos.y + centerDeltaVec.y;
    centeredPos.z = pThing->pos.z + centerDeltaVec.z;
    snappedPosVec.x = centeredPos.x + (climbDirVec.x * 0.05f);
    snappedPosVec.y = centeredPos.y + (climbDirVec.y * 0.05f);
    snappedPosVec.z = centeredPos.z + (climbDirVec.z * 0.05f);
    res = sithCollision_FindSectorAtThing(pThing->inSector.pInSector, (((rdVector3 *)&pThing->pos)), (&snappedPosVec), centerDeltaVec.z);
    if (res != 0) {
        if (res == pThing->inSector.sectorIndex) {
            pThing->pos.x = snappedPosVec.x;
            pThing->pos.y = snappedPosVec.y;
            pThing->pos.z = snappedPosVec.z;
            return;
        }
        pThing->pos.x = snappedPosVec.x;
        pThing->pos.y = snappedPosVec.y;
        pThing->pos.z = snappedPosVec.z;
        sithThing_ExitSector(pThing);
        sithThing_EnterSector(pThing, (u16 *) ((u32)res), 1, 1);
    }
}

/* --- member 17: sithPlayerActions_Crawl --- */


void sithPlayerActions_Crawl(SithThing *pActor) {
    SithVec3Padded dir;
    SithVec3Padded pos;
    Rs3dDrawSlot *slot;
    f32 hit_d = 0.0f;
    f32 diff;

    dir.x = -def_plane_nrm_x.x;
    dir.y = -def_plane_nrm_x.y;
    dir.z = -def_plane_nrm_x.z;
    sithCollision_SearchForCollisions(pActor->inSector.sectorIndex, NULL, &pActor->pos.x, &dir, 0.2f, 0.0f, 0xA00);
    while ((slot = sithCollision_PopStack()) != NULL) {
        if ((slot->hit_kind_view.kind & 2) && ((u32 *)slot->hit_surf_view.surf) != NULL && (*((u32 *)slot->hit_surf_view.surf) & 1)) {
            hit_d = slot->dist;
            break;
        }
    }
    rs3d_draw_slot_idx--;
    diff = hit_d - 0.04413f;
    if (diff <= 0.0f) {
        return;
    }
    {
        s32 r;
        pos.x = dir.x * diff + pActor->pos.x;
        pos.y = dir.y * diff + pActor->pos.y;
        pos.z = dir.z * diff + pActor->pos.z;
        r = sithCollision_FindSectorAtThing(pActor->inSector.sectorIndex, &pActor->pos.x, &pos, 0.0f);
        pActor->pos.x = pos.x;
        pActor->pos.y = pos.y;
        pActor->pos.z = pos.z;
        if (r != pActor->inSector.sectorIndex) {
            sithThing_ExitSector(pActor);
            sithThing_EnterSector(pActor, r, 0, 0);
        }
    }
}
/* --- member 18: sithPlayerActions_StartJewelFlying --- */


s32 sithPlayerActions_StartJewelFlying(void) {
    SithThing *p = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    s32 t;

    if (sithInventory_GetCurrentWeapon(p) != 0x10) {
        return 0;
    }
    if (sithPlayerActions_bJewelFlying == 0) {
        return 0;
    }
    sithPhysics_ResetThingMovement(p);
    p->moveStatusU.moveStatus = SITHPLAYERMOVE_JEWELFLYING;
    sithThing_DetachThing(p);
    p->flags3U.flags3 = (p->flags3U.flags3 | SITH_PF_FLY) & ~1;
    if (jewel_fly_target_thing_ptr != 0) {
        SithVec3Padded targetPosVec;
        targetPosVec.x = p->pos.x;
        targetPosVec.y = p->pos.y;
        targetPosVec.z = p->pos.z;
        targetPosVec.x = ((SithThing *)jewel_fly_target_thing_ptr)->pos.x;
        targetPosVec.y = ((SithThing *)jewel_fly_target_thing_ptr)->pos.y;
        targetPosVec.z += 0.05f;
        *(u32 *)&((SithThing *)jewel_fly_target_thing_ptr)->flagsU.flags &= ~SITH_TF_DISABLED;
        p->finished_anim = SITH_COLLIDE_NONE;
        p->puppet_mode_view.mode_code_u8_field_155 = 1;
        sithAnimate_StartThingMoveToPos(p, &targetPosVec, 1.0f);
    }
    sithInventory_SetSwimmingInventory(p, 0);
    t = puppet_track_record_ptr_by_key(0x31D);
    slot_scale_stage_cell = 0;
    sithPlayerActions_jewelFlyPuppetTrack = sithPuppet_PlayKey(F5_PTR(void, p->puppetEntriesU.pool7850_array), F5_PTR(void, t), 3, 4, 0, (void *)0);
    sithPuppet_ClearMode(p, SITHPUPPETSUBMODE_STAND, 0.14f);
    return 1;
}
/* --- member 19: sithPlayerActions_PlayFootstepSound --- */


void sithPlayerActions_PlayFootstepSound(SithThing *pActor) {
    u32 soundMode;
    s32 *surfFlagWordPtr;
    s32 attachedSurfFlags;
    u32 sectorSurfFlags;

    if (pActor->attachFlags & (SITH_ATTACH_THINGFACE | SITH_ATTACH_THING)) {
        s32 offset = (pActor->surfIdxU.surfIdx_h & 0xFFF) * 0x1FC;
        sectorSurfFlags = *F5_PTR(u32, ((WorldCtx *)world_ptr)->things + offset);
        if (sectorSurfFlags & 0x400000) {
            soundMode = 0x3D;
        } else if (sectorSurfFlags & 0x800000) {
            soundMode = 0x3F;
        } else if (sectorSurfFlags & 0x10000) {
            soundMode = 0x40;
        } else if (sectorSurfFlags & 0x2000) {
            soundMode = 0x41;
        } else {
            soundMode = 0x3C;
        }
    } else {
        surfFlagWordPtr = F5_PTR(s32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces) + (pActor->surfIdxU.surfIdx_s * 2);
        attachedSurfFlags = *surfFlagWordPtr;
        if (attachedSurfFlags & 0xE0DF0080) {
            if (attachedSurfFlags & 0x10000) {
                soundMode = 0x3D;
            } else if (attachedSurfFlags & 0x20000) {
                soundMode = 0x3E;
            } else if (attachedSurfFlags & 0x40000) {
                soundMode = 0x3E;
            } else if (attachedSurfFlags & 0x80000) {
                soundMode = 0x3F;
            } else if (attachedSurfFlags & 0x400000) {
                soundMode = 0x40;
            } else if (attachedSurfFlags & 0x800000) {
                soundMode = 0x41;
            } else if (attachedSurfFlags & 0x20000000) {
                soundMode = 0x42;
            } else if (attachedSurfFlags & 0x40000000) {
                soundMode = 0x43;
            } else if (attachedSurfFlags < 0) {
                soundMode = 0x44;
            } else if (*surfFlagWordPtr & 0x80) {
                soundMode = 0x45;
            } else {
                soundMode = 0x3C;
            }
        } else {
            soundMode = 0x3C;
        }
    }
    sithSoundClass_PlayModeRandom(pActor, soundMode);
}

/* --- member 20: sithPlayerActions_GetFaceTopZ --- */


f32 sithPlayerActions_GetFaceTopZ(u32 packedHitId, SithThing *hitThing) {
    f32 vec[16];
    F5_PTR_CELL(SithFloorClearanceVec3s) verts;
    F5_PTR_CELL(void) extra;
    u16 *ptr;
    u16 v;

    if (hitThing != NULL) {
        f32 max_z;
        u32 cell_off;
        u16 val;
        SithThing *sec;
        u32 sub_idx;
        u8 *p;

        mesh_vertex_slot_alloc(F5_PTR(void, hitThing->aux88U.aux88p), &verts, &extra);
        {
            u8 *base88 = ((u8 *)F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[(packedHitId >> 16) & 0xFFF].aux88U.aux88p);
            s32 off22 = (((((u32)(packedHitId & 0x3C00)) >> 10) | ((packedHitId >> 24) & 0xF0)) * 0x16) + 0x22;
            u16 *ep = (u16 *)&((u8 *)F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[(packedHitId >> 16) & 0xFFF].aux88U.aux88p)[off22];
            s32 vertexByteOffset = (packedHitId & 0x3FF) * 2;
            (void)base88;
            if (ep[4] != 0xFFFF) {
                ptr = (u16 *)(((F5_PTR(WorldMeshCtx, ((WorldCtx *)world_ptr)->mesh_ctx)->face_indices_base + ep[4]) + vertexByteOffset) + 2);
            } else {
                ptr = F5_PTR(u16, vertexByteOffset + 2);
            }
        }
        max_z = -1e30f;
        do {
            u32 idx;
            v = *ptr;
            idx = v & 0x7FFF;
            vec[0] = (f32)F5_PTR_GET(verts, SithFloorClearanceVec3s)[idx].x * F5_INV_FX12_F;
            vec[1] = (f32)F5_PTR_GET(verts, SithFloorClearanceVec3s)[idx].y * F5_INV_FX12_F;
            vec[2] = (f32)F5_PTR_GET(verts, SithFloorClearanceVec3s)[idx].z * F5_INV_FX12_F;
            math_scalar_util_5(((u8 *)&hitThing->orient), vec, vec);
            ptr++;
            max_z = (vec[2] < max_z) ? max_z : vec[2];
        } while (!(v & 0x8000));
        return max_z + hitThing->pos.z;
    } else {
        s32 max_z_i;
        F5_PTR_SET(verts, SithFloorClearanceVec3s, F5_PTR(SithFloorClearanceVec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts));
        ptr = link_word_tile_cell_lookup(packedHitId);
        max_z_i = -0x8000;
        do {
            s16 z;
            v = *ptr;
            z = F5_PTR_GET(verts, SithFloorClearanceVec3s)[v & 0x7FFF].z;
            ptr++;
            if (max_z_i < z) {
                max_z_i = z;
            }
        } while (!(v & 0x8000));
        return (f32)max_z_i * F5_INV_FX8_F;
    }
}
/* --- member 21: sithPlayerActions_resetTimerGlobals --- */

void sithPlayerActions_resetTimerGlobals(void)

{
  sithPlayerActions_pCurCollidedSurface = 0;
  sithPlayerActions_pCurCollidedModelFace = 0;
  sithPlayerActions_pCurCollidedModel = 0;
  sithPlayerActions_msecLastActivateTime = 0;
  sithPlayer_bDyingResetPending = 0;
  jewel_fly_target_thing_ptr = 0;
  sithPlayerActions_bJewelFlying = 0;
  sithPlayerActions_jewelFlyPuppetTrack = 0xffffffff;
  dt_accum_f = 1.0f;
  return;
}

/* --- member 22: sithPlayerActions_IsPlayerInvisible --- */

u8 sithPlayerActions_IsPlayerInvisible(void)

{
  return sithPlayer_bDyingResetPending;
}

/* --- member 23: sithPlayerActions_HasActiveWeapon --- */

s32 sithPlayerActions_HasActiveWeapon(s32 pInputSubjectThing) {
    if (sithInventory_GetCurrentWeapon(pInputSubjectThing)) {
        return 1;
    }
    return sithWeapon_IsMountingWeapon(pInputSubjectThing);
}

/* --- member 24: sithPlayerActions_ClimbOn1m --- */

void sithPlayerActions_ClimbOn1m(s32 thingAddrArg) {
    s32 thingFlagsWord;

    if (F5_PTR(SithThing, thingAddrArg)->flags_u8 == 0) {
        thingFlagsWord = F5_PTR(SithThing, thingAddrArg)->flags3U.flags3_s;
        F5_PTR(SithThing, thingAddrArg)->flags_u8 = 1;
        F5_PTR(SithThing, thingAddrArg)->moveStatusU.moveStatus_s = SITHPLAYERMOVE_PULLINGUP_1M;
        if (thingFlagsWord & 0x100000) {
            F5_PTR(SithThing, thingAddrArg)->flags3U.flags3_s = thingFlagsWord & 0xFFEFFFFF;
        }
        F5_PTR(SithThing, thingAddrArg)->movesizeU.movesize = (u16)(F5_PTR(SithThing, thingAddrArg)->movesizeU.movesize >> 1);
        F5_PTR(SithThing, thingAddrArg)->forceMoveStartPos.x = F5_PTR(SithThing, thingAddrArg)->pos.x;
        F5_PTR(SithThing, thingAddrArg)->forceMoveStartPos.y = F5_PTR(SithThing, thingAddrArg)->pos.y;
        F5_PTR(SithThing, thingAddrArg)->forceMoveStartPos.z = F5_PTR(SithThing, thingAddrArg)->pos.z;
        sithThing_DetachThing(thingAddrArg);
        sithPuppet_PlayMode(F5_PTR(void, thingAddrArg), SITHPUPPETSUBMODE_MOUNT1MSTEP, 0, 0.14f);
        sithInventory_SetSwimmingInventory(thingAddrArg, 0U);
        sithSoundClass_PlayModeFirst(thingAddrArg, SITHSOUNDCLASS_CLIMBONTO);
    }
}
/* --- member 25: sithPlayerActions_StartSlopeSlide --- */

void sithPlayerActions_StartSlopeSlide(SithThing *actor)
{
  actor->moveStatusU.moveStatus = SITHPLAYERMOVE_JUMP_READY;
  sithPhysics_ResetThingMovement((s32)actor);
  sithPuppet_PlayMode((void *)actor, SITHPUPPETSUBMODE_JUMPREADY, &sithPlayerControls_PuppetCallback, 0);
  actor->puppet_mode_view.mode_code_u8_field_155 = 1;
  return;
}

/* --- member 26: sithPlayerActions_ClimbOn2m --- */

void sithPlayerActions_ClimbOn2m(s32 thingPtrWord) {
    F5_PTR(SithThing, thingPtrWord)->flags_u8 = 1;
    F5_PTR(SithThing, thingPtrWord)->moveStatusU.moveStatus_s = SITHPLAYERMOVE_PULLINGUP;
    F5_PTR(SithThing, thingPtrWord)->movesizeU.movesize = (u16)(F5_PTR(SithThing, thingPtrWord)->movesizeU.movesize >> 2);
    F5_PTR(SithThing, thingPtrWord)->forceMoveStartPos.x = F5_PTR(SithThing, thingPtrWord)->pos.x;
    F5_PTR(SithThing, thingPtrWord)->forceMoveStartPos.y = F5_PTR(SithThing, thingPtrWord)->pos.y;
    F5_PTR(SithThing, thingPtrWord)->forceMoveStartPos.z = F5_PTR(SithThing, thingPtrWord)->pos.z;
    F5_PTR(SithThing, thingPtrWord)->flags3U.flags3_s = (F5_PTR(SithThing, thingPtrWord)->flags3U.flags3_s & ~SITH_PF_ALIGNED) | 0x40;
    sithPuppet_PlayMode(F5_PTR(void, thingPtrWord), SITHPUPPETSUBMODE_CLIMBPULLINGUP, 0, 0.14f);
    sithSoundClass_PlayModeFirst(thingPtrWord, SITHSOUNDCLASS_CLIMBONTO);
    sithInventory_SetSwimmingInventory(thingPtrWord, 1U);
}