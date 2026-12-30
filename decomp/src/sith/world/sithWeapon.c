/* MATCHING TIER-1 GROUP TU (36 fns): sithWeapon_UpdateActorWeaponState + sithWeapon_Update + sithWeapon_ProcessWeaponControls + sithWeapon_HandleImpact + sithWeapon_ThingCollisionHandler + sithWeapon_SurfaceCollisionHandler + sithWeapon_ReflectMophiaProjectile + sithWeapon_CreateWeaponExplosion + sithWeapon_SetHolsterModel + sithWeapon_WeaponFireProjectile + sithWeapon_FireProjectileEx + sithWeapon_FireProjectile + sithWeapon_SendMessageAim + sithWeapon_ActivateWeapon + sithWeapon_SelectWeapon + sithWeapon_DamageWeapon + sithWeapon_DeactivateWeapon + sithWeapon_DeactivateCurrentWeapon + sithWeapon_AIFireProjectile + sithWeapon_GetMountWait + sithWeapon_GetWeaponCollideSize + sithWeapon_GetWeaponMaxAimDistance + sithWeapon_HasWeaponSelected + sithWeapon_IsAiming + sithWeapon_IsLocalPlayerUnableToUseWeapon + sithWeapon_IsMountingWeapon + sithWeapon_InitalizeActor + sithWeapon_ResetHolsterModel + sithWeapon_ResetWeaponModel + sithWeapon_SetAimWait + sithWeapon_SetFireWait + sithWeapon_SetMountWait + sithWeapon_SetWeaponModel + sithWeapon_SaveDeselectedWeapon + sithWeapon_DestroyWeapon + sithWeapon_GetAimOrient
   union 0x4106fc80..0x41073364 (14052 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "sith_world_types.h"
#include "types.h"
#include "sith_ai_types.h"

/* --- member 0 (head): sithWeapon_UpdateActorWeaponState --- */


extern s32 obj_state171_w;
extern f32 time_accum_f;
extern f32 actor_deadline_b_f;
extern f32 actor_deadline_a_f;
extern u8 weapon_update_input_gate_flag;
extern u8 weapon_aim_input_gate_flag;
extern u8 held_weapon_input_gate_flag_a;
extern u32 world_ptr;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;

extern u32 sithInventory_GetType();
extern s32 sithCog_SendMessageEx();
extern s32 sithWeapon_IsLocalPlayerUnableToUseWeapon();
extern void sithInventory_SetCurrentWeapon(s32);
extern void hud_quick_slot_undim_by_item(s32, s32);
extern void hud_quick_slot_dim_by_item(s32, s32);
extern void sithWeapon_DeactivateCurrentWeapon();
extern void sithWhip_UpdateWhipAim(SithThing *);
extern void sithWeapon_SendMessageAim(SithThing *pThing, u8 bAimByte);

extern void sithWeapon_HandleImpact();
extern s32 sithAIAwareness_CreateEvent(s32, void *, s32, f32, void *);
extern f32 frame_dt;
extern u32 sithTime_curFrame;
extern u8 sithCamera_bCutsceneDisabled;
extern u32 input_held_buttons(u32);
extern void sithPhysics_ResetThingMovement(SithThing *);
extern s32 sithWeapon_ActivateWhip(SithThing *, s32);
extern s32 rs3d_draw_slot_idx;
extern void * sithTemplate_CacheLoadByIndex();
extern SithThing * sithWeapon_CreateWeaponExplosion(SithThing *pWeapon, s32 pExplosionTemplateWord, rdVector3 *pDir, u8 bRotateWord);
extern void sithSurface_HandleThingImpact(s32, void *, f32, u32);
extern f32 sithCollision_SearchForCollisions(s32, void *, void *, void *, f32, f32, s32);
extern void * sithCollision_PopStack();
extern f32 sithThing_DamageThing(void *, void *, f32, u32);
extern void sithPhysics_ApplyForce(SithThing *, SithVec3Padded *);
extern void sithThing_DestroyThing(SithThing *);
extern void sithThing_RemoveThing(SithThing *);
extern u8 rdroid_xVector3;
extern s32 sithWeapon_ReflectMophiaProjectile(SithThing *pProjectile, SithThing *pTargetThing, s32 unusedArg2Word, u8 unusedArg3Byte);
extern s32 sithSoundClass_PlayModeFirst(SithThing *arg0, u32 arg1);
extern s32 sithSoundClass_PlayModeRandom();
extern void math_scalar_util_5();
extern u16 sithSurface_getDefaultMaterialIndex();
extern s32 sithCollision_ThingCollisionHandler(SithThing *arg0, SithThing *arg1, SithCollSlot *arg2, u8 arg3);
extern f32 sithThing_ScaleCombatDamage(SithThing *arg0, SithThing *arg1);
extern u16 sith_weapon_surface_collision_table[];
extern s32 rand_next(void);
extern s32 sithSoundMixer_PlaySoundPos(u16, void *, s32, f32, f32, f32, s32);
extern void particle_slot_claim(SithThing *);
extern s32 sithCollision_HandleThingHitSurface(SithThing *, Surface *, s32);
extern void sithThing_AttachThingToSurface(SithThing *, Surface *, s32);
extern void sithPhysics_SetThingLook(SithThing *, SithVec3Padded *, f32);
extern f32 sithWeapon_mirrorReboundSpeedScale;
extern f32 sithWeapon_mirrorReboundDeflectScale;
extern void * sithTemplate_MasterFileGetTemplateByIndex();
extern s32 sithWeapon_IsAiming();
extern SithThing *sithThing_CreateThing(SithThing *, SithThing *);
extern f32 vec3_length(SithVec3Padded *);
extern f32 vec3_normalize();
extern f32 sithCollision_MoveThing(void *, void *, f32, s32);
extern f32 math_scalar_util_2();
extern s32 sithSoundMixer_PlaySoundThing(u16, void *, f32, f32, f32, s32);
extern rdVector3 def_plane_nrm_x;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern void matrix_identity_init(SithWeaponExplosionMatPad *);
extern SithThing *sithThing_GetThingParent(SithThing *);
extern void * sithThing_CreateFromTemplate();
extern u32 slot_desc_res_ptr;
extern s32 sithThing_AddSwapEntry();
extern s8 sithWeapon_playerWhipHolsterSwapRefNum;
extern s8 sithWeapon_playerPistolHolsterSwapRefNum;
extern s8 sithWeapon_playerBackHolsterSwapRefNum;
extern void weapon_muzzle_quad_place(void *);
extern void track_idx_stream_acquire_gate(s32 arg0, f32 arg1);
extern void build_orient_basis_matrix_from_dir_vec(void *, s32);
extern void get_node_world_matrix_via_link_chain_to_dst();
extern s32 sithThing_GetThingJointIndex();
extern void sithAI_EmitEvent(s32, s32, void *);
extern u32 sithCog_ThingSendMessageEx(void *, u32, s32, u32, u32, u32, u32);
extern u32 sithCollision_FindSectorAtThing(s32, void *, void *, f32);
extern s32 sithCollision_FindWaterSector(void *, s32, void *, void *, f32);
extern void sithPhysics_UpdateThing(void *, f32);
extern s32 sithPuppet_PlayForceMoveMode(void *, s32, s32, f32);
extern int sithInventory_GetCurrentWeapon();
extern u8 sithCollision_bFoundHit;
extern void rs3d_forward_then_zero_trio(SithMtx4f *, rdVector3 *);
extern void math_scalar_util_3(SithMtx4f *, SithMtx4f *, SithMtx4f *);
extern void c_memcpy(void *, void *, s32);
extern s32 sithWeapon_GetAimOrient(rdMatrix34 *outMatrix, SithThing *actorStateObj, void *srcMatrixBytes, f32 *originPosVec, f32 autoAimFovX, f32 autoAimFovZ);
extern s32 sithWhip_GetWhipSwingThing(void);
extern s32 sithWhip_GetWhipClimbThing(void);
extern s32 sithPuppet_IsModeOnTrack(SithThing *, s32);
extern void sithPlayerControls_CenterActorOrientation();
extern F5_RET_ABI(s16, s32) sithInventory_GetInventory();
extern s32 sithInventory_IsInventoryAvailable();
extern f32 sith_weapon_weapon_max_float_table[];
extern void sithThing_RemoveSwapEntry();
extern s32 sithModel_GetMeshIndex();
extern void matrix_build_from_origin_target(SithThing *, f32 *, SithVec3Padded *, f32);
extern u32 target_sticky_lock_pp;
extern F5Ptr32 sithPlayerControls_pStickyTargetThing;

void sithWeapon_UpdateActorWeaponState(SithThing *pThing) {
    SithWeaponActorSub *weaponActorSub = ((SithWeaponActorSub *)&pThing->secWeaponActivationStartTime);
    SithInventoryType *res;

    if (pThing->type == SITH_THING_PLAYER) {
        if (obj_state171_w != -1) {
            if (!(time_accum_f < actor_deadline_b_f)) {
                res = sithInventory_GetType(weaponActorSub->curWeaponID);
                if (((s32)res->pCog) != 0) {
                    sithCog_SendMessageEx(((s32)res->pCog), SITHCOG_MSG_DEACTIVATED, 0, 0, 3, pThing->idx, 0, 0, 0, 0, 0);
                }
                obj_state171_w = -1;
            }
            return;
        }
        if (sithWeapon_IsLocalPlayerUnableToUseWeapon() != 0) {
            if (weapon_update_input_gate_flag != 0) {
                weapon_update_input_gate_flag = 0;
                obj_state171_w = weaponActorSub->curWeaponID;
                actor_deadline_b_f = time_accum_f;
            }
            return;
        }
    }
    if (weaponActorSub->by_index_s8 != -1) {
        if (!(time_accum_f < weaponActorSub->secAimWaitEndTime)) {
            if (pThing->type == SITH_THING_PLAYER && weapon_update_input_gate_flag != 0) {
                sithWeapon_DeactivateCurrentWeapon(pThing);
                return;
            }
            {
                res = sithInventory_GetType(weaponActorSub->by_index_s8);
                if (((s32)res->pCog) != 0) {
                    sithCog_SendMessageEx(((s32)res->pCog), SITHCOG_MSG_DESELECTED, 1, weaponActorSub->message_ex_s8, 3, pThing->idx, 0, 0, 0, 0, 0);
                }
                if (pThing->type == SITH_THING_PLAYER) {
                    weapon_aim_input_gate_flag = 0;
                    sithInventory_SetCurrentWeapon(0);
                    hud_quick_slot_undim_by_item(((s32)((WorldCtx *)world_ptr)->sprite_tex), weaponActorSub->by_index_s8);
                }
                weaponActorSub->curWeaponID = SITHWEAPON_NO_WEAPON;
                weaponActorSub->by_index_s8 = -1;
            }
        }
    } else if (weaponActorSub->message_ex_s8 != -1) {
        if ((pThing->type != SITH_THING_PLAYER || !(time_accum_f < actor_deadline_a_f)) && !(time_accum_f < weaponActorSub->secAimWaitEndTime)) {
            res = sithInventory_GetType(weaponActorSub->message_ex_s8);
            if ((res->flags & 4) && ((s32)res->pCog) != 0) {
                weaponActorSub->secLastRapidFireTime = -1.0f;
                sithCog_SendMessageEx(((s32)res->pCog), SITHCOG_MSG_SELECTED, 0, 0, 3, pThing->idx, 0, 0, 0, 0, 0);
            }
            if (pThing->type == SITH_THING_PLAYER) {
                sithInventory_SetCurrentWeapon(weaponActorSub->message_ex_s8);
                hud_quick_slot_dim_by_item(((s32)((WorldCtx *)world_ptr)->sprite_tex), weaponActorSub->message_ex_s8);
            }
            weaponActorSub->curWeaponID = weaponActorSub->message_ex_s8;
            weaponActorSub->message_ex_s8 = -1;
        }
    } else if (weaponActorSub->secActivationWaitTime > 0.0f) {
        if (!(time_accum_f < weaponActorSub->secWeaponActivationWaitEndTime)) {
                        held_weapon_input_gate_flag_a = 1;
            res = sithInventory_GetType(weaponActorSub->curWeaponID);
            if (((s32)res->pCog) != 0) {
                sithCog_SendMessageEx(((s32)res->pCog), SITHCOG_MSG_FIRE, 0, 0, 3, pThing->idx, 0, 0, 0, 0, 0);
                weaponActorSub->secWeaponActivationWaitEndTime = time_accum_f + weaponActorSub->secActivationWaitTime;
            }
            if (pThing->type == SITH_THING_PLAYER && weapon_update_input_gate_flag == 0) {
                weapon_update_input_gate_flag = 1;
                sithWeapon_DeactivateCurrentWeapon(pThing);
            }
        }
    } else if (pThing->type == SITH_THING_PLAYER && weaponActorSub->curWeaponID == SITHWEAPON_WHIP) {
        s32 cond = 0;
        if (pThing->attachFlags & SITH_ATTACH_SURFACE) {
            cond = ((u32)F5_PTR(SurfEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx].flags >> 28) & 1;
        } else if (pThing->attachFlags & SITH_ATTACH_THINGFACE) {
            cond = (pThing->surfIdxU.surfIdx >> 15) & 1;
        }
        if (cond != 0) {
            sithWhip_UpdateWhipAim(pThing);
        } else if (weapon_aim_input_gate_flag != 0) {
            sithWeapon_SendMessageAim(pThing, 0);
        }
    }
}
/* --- member 1: sithWeapon_Update --- */


void sithWeapon_Update(SithThing *thingPtr) {
    SithWeaponUpdateSub *weaponSub = ((SithWeaponUpdateSub *)&thingPtr->flags2U.flags2);

    if (weaponSub->flags_u32 & 0x2000) {
        sithWeapon_HandleImpact(thingPtr);
        return;
    }
    if (weaponSub->weapon_sub > weaponSub->minDamage && (weaponSub->flags_u32 & 0x4000)) {
        weaponSub->weapon_sub -= weaponSub->decayRate * frame_dt;
        weaponSub->weapon_sub = (weaponSub->minDamage < weaponSub->weapon_sub) ? weaponSub->weapon_sub : weaponSub->minDamage;
    }
    if (weaponSub->flags_u32 & 2) {
        f32 blastTimerLeft = weaponSub->blast_timer_left - frame_dt;
        weaponSub->blast_timer_left = blastTimerLeft;
        if (blastTimerLeft < 0.0f) {
            weaponSub->weapon_sub = 0.0f;
            weaponSub->flags_u32 &= ~2;
        }
    }
    if ((weaponSub->flags_u32 & 0x40000) && ((sithTime_curFrame + thingPtr->idx) & 7) == 0) {
        sithAIAwareness_CreateEvent(thingPtr->inSector.sectorIndex, &thingPtr->pos.x, 2, 0.5f, thingPtr);
    }
    if ((weaponSub->damageType & 0x08000000) && thingPtr->msecLifeLeft < 0x100) {
        thingPtr->alpha = (u8)thingPtr->msecLifeLeft;
    }
}
/* --- member 2: sithWeapon_ProcessWeaponControls --- */


void sithWeapon_ProcessWeaponControls(SithThing *pEntity) {
    s8 slot;
    SithInventoryType *sub;

    if (sithWeapon_IsLocalPlayerUnableToUseWeapon() != 0) {
        return;
    }
    if (sithCamera_bCutsceneDisabled != 0 || (pEntity->flagsU.flags & SITH_TF_DYING) || (pEntity->flags3U.flags3 & SITH_PF_MINECAR)) {
        if (weapon_update_input_gate_flag != 0) {
            sithWeapon_DeactivateCurrentWeapon(pEntity);
        }
        return;
    }
    slot = pEntity->curWeaponID;
    sub = sithInventory_GetType(slot);
    if ((pEntity->flags2U.flags2 & SITH_WF_EMITAITARGETEDEVENT) && !(sub->flags & 0x200)) {
        if (weapon_update_input_gate_flag == 1) {
            sithWeapon_DeactivateCurrentWeapon(pEntity);
        }
        return;
    }
    if (slot > 0 && time_accum_f > pEntity->secAimWaitEndTime) {
        if (input_held_buttons(0) & B_BUTTON) {
            if (weapon_update_input_gate_flag == 0) {
                s32 prev = obj_state171_w;
                if (prev != -1) {
                    obj_state171_w = -1;
                    weapon_update_input_gate_flag = 1;
                    return;
                }
                {
                    if (sub->flags & 0x200) {
                        if (pEntity->moveStatusU.moveStatus >= 3) {
                            return;
                        }
                        if (pEntity->puppet_mode_view.mode_code_u8_field_155 == 1) {
                            return;
                        }
                        sithPhysics_ResetThingMovement(pEntity);
                        if (slot == 2) {
                            if (sithWeapon_ActivateWhip(pEntity, ((s32)sub->pCog)) != 0) {
                                obj_state171_w = prev;
                                weapon_aim_input_gate_flag = 0;
                                return;
                            }
                        }
                    }
                    weapon_update_input_gate_flag = 1;
                    if (((s32)sub->pCog) != 0) {
                        sithCog_SendMessageEx(((s32)sub->pCog), SITHCOG_MSG_ACTIVATE, 0, 0, 3, pEntity->idx, 0, 0, 0, 0, 0);
                    }
                    held_weapon_input_gate_flag_a = 0;
                }
            }
        } else {
            if (held_weapon_input_gate_flag_a != 0 && weapon_update_input_gate_flag == 1) {
                sithWeapon_DeactivateCurrentWeapon(pEntity);
            }
        }
    }
}
/* --- member 3: sithWeapon_HandleImpact --- */

void sithWeapon_HandleImpact(SithThing *pWeapon) {
    SithVec3Padded dir;
    SithVec3Padded imp;
    SithWeaponImpactSub *sub;
    SithThing *tgt;
    SithThing *hit;
    Rs3dDrawSlot *slot;
    f32 dmg;
    s32 flags = 0;

    sub = ((SithWeaponImpactSub *)&pWeapon->flags2U.flags2);
    dmg = sub->damage;
    if (sub->by_id_u16 != 0) {
        tgt = sithTemplate_CacheLoadByIndex(sub->by_id_u16 - 1);
    } else {
        tgt = 0;
    }

    dir.x = pWeapon->orient.rvec.y;
    dir.y = pWeapon->orient.lvec.y;
    dir.z = pWeapon->orient.uvec.y;
    if (sub->damageType & 0x20) {
        flags = 0x200;
    }

    sithCollision_SearchForCollisions(pWeapon->inSector.sectorIndex, pWeapon, &pWeapon->pos.x, &dir, sub->range, (f32)pWeapon->movesizeU.movesize * F5_INV_FX12_F, flags);

    while ((slot = sithCollision_PopStack()) != 0) {
        if (sub->flags_u32 & 0x4000) {
            f32 min_d;
            dmg -= sub->decayRate * slot->dist;
            min_d = sub->min_damage;
            dmg = (dmg < min_d) ? min_d : dmg;
        }
        if (slot->hit_kind_view.kind & 2) {
            sithWeapon_CreateWeaponExplosion(pWeapon, tgt, 0, 0);
            sithSurface_HandleThingImpact(slot->hit_surf_view.surf_s, pWeapon, dmg, sub->damageType);
            break;
        }
        if (slot->hit_kind_view.kind & 1) {
            hit = ((SithThing *)slot->hit_actor_view.actor);
            sithThing_DamageThing(hit, pWeapon, dmg, sub->damageType);
            sithWeapon_CreateWeaponExplosion(pWeapon, tgt, 0, 0);
            if (sub->imp_x != 0.0f && hit->state_5 == SITH_MT_PHYSICS) {
                imp.x = dir.x * sub->imp_x;
                imp.y = dir.y * sub->imp_x;
                imp.z = dir.z * sub->imp_x;
                sithPhysics_ApplyForce(hit, &imp);
            }
            break;
        }
    }
    rs3d_draw_slot_idx--;
    sithThing_DestroyThing(pWeapon);
    sithThing_RemoveThing(pWeapon);
}
/* --- member 4: sithWeapon_ThingCollisionHandler --- */


s32 sithWeapon_ThingCollisionHandler(SithThing *pWeaponThing, SithThing *pCollidedThing, SithCollSlot *pCollisionCtx, u8 secondIsSourceFlagWord) {
    SithWorldVecPad hitOffsetVec;
    void *slotPtr = (((SithWeaponParams *)&pWeaponThing->flags2U)->explodeTemplateIdx != 0) ? sithTemplate_CacheLoadByIndex(((SithWeaponParams *)&pWeaponThing->flags2U)->explodeTemplateIdx - 1) : 0;

    if (pCollidedThing->flagsU.flags & SITH_TF_NOWEAPONCOLLIDE) {
        return 0;
    }

    if ((pWeaponThing->flags2U.flags2 & SITH_WF_MOPHIABOMB) && pCollidedThing->type == SITH_THING_PLAYER) {
        if (sithWeapon_ReflectMophiaProjectile(pWeaponThing, pCollidedThing, pCollisionCtx, secondIsSourceFlagWord) != 0) {
            return 1;
        }
    }

    if (pWeaponThing->flags2U.flags2 & SITH_WF_PROXIMITY) {
        pWeaponThing->flags2U.flags2 = (pWeaponThing->flags2U.flags2 & ~SITH_WF_PROXIMITY) | 0x100;
        pWeaponThing->collide_size_q12 = 0;
        pWeaponThing->msecLifeLeft = 0x1F4;
        sithSoundClass_PlayModeFirst(pWeaponThing, SITHSOUNDCLASS_ACTIVATE);
        return 0;
    }

    if ((pWeaponThing->flags2U.flags2 & SITH_WF_SURFACERICOCHET) && pCollidedThing->type == SITH_THING_COG) {
        if (((SithWeaponParams *)&pWeaponThing->flags2U)->ricochetCount++ < 6) {
            sithSoundClass_PlayModeRandom(pWeaponThing, SITHSOUNDCLASS_DEFLECTED);
        } else {
            pWeaponThing->flags3U.flags3 = (pWeaponThing->flags3U.flags3 & ~SITH_PF_SURFACEBOUNCE) | 0x40;
        }
    }

    if (pCollidedThing->type != SITH_THING_ACTOR && pCollidedThing->type != SITH_THING_PLAYER) {
        if (pWeaponThing->maxHealth != 0.0f) {
            sithThing_DamageThing(pCollidedThing, pWeaponThing, pWeaponThing->maxHealth, ((SithWeaponParams *)&pWeaponThing->flags2U)->damageClassU.damageClass);
        }
        if (pWeaponThing->flags2U.flags2 & SITH_WF_FACEHITEXPLODE) {
            if (((SithWeaponParams *)&pWeaponThing->flags2U)->explodeTemplateIdx != 0) {
                void *p = sithTemplate_CacheLoadByIndex(((SithWeaponParams *)&pWeaponThing->flags2U)->explodeTemplateIdx - 1);
                if (F5_PTR(void, pCollisionCtx->pSurfaceCollided) != 0) {
                    SithThing *res;
                    math_scalar_util_5(&pCollidedThing->orient, &pCollisionCtx->surfNormal, &hitOffsetVec);
                    res = sithWeapon_CreateWeaponExplosion(pWeaponThing, p, &hitOffsetVec, 1);
                    if (res != 0 && (res->flags2U.explosionFlags & 0x400)) {
                        res->slotId = sithSurface_getDefaultMaterialIndex(F5_PTR(void, pCollisionCtx->pSurfaceCollided));
                    }
                } else {
                    sithWeapon_CreateWeaponExplosion(pWeaponThing, p, &rdroid_xVector3, 0);
                }
                return 1;
            }
        }
    } else {
        f32 f;
        if (pWeaponThing->maxHealth == 0.0f && !(pWeaponThing->flags2U.flags2 & SITH_WF_THINGHITEXPLODE)) {
            return 0;
        }
        if (sithCollision_ThingCollisionHandler(pWeaponThing, pCollidedThing, pCollisionCtx, secondIsSourceFlagWord) == 0) {
            return 0;
        }
        f = sithThing_ScaleCombatDamage(pWeaponThing, pCollidedThing);
        if (f != 0.0f) {
            sithThing_DamageThing(pCollidedThing, pWeaponThing, f, ((SithWeaponParams *)&pWeaponThing->flags2U)->damageClassU.damageClass);
        }
        if (pWeaponThing->flags2U.flags2 & SITH_WF_THINGHITEXPLODE) {
            sithWeapon_CreateWeaponExplosion(pWeaponThing, slotPtr, 0, 0);
            return 1;
        }
        return sithCollision_ThingCollisionHandler(pWeaponThing, pCollidedThing, pCollisionCtx, secondIsSourceFlagWord);
    }

    return sithCollision_ThingCollisionHandler(pWeaponThing, pCollidedThing, pCollisionCtx, secondIsSourceFlagWord);
}
/* --- member 5: sithWeapon_SurfaceCollisionHandler --- */
/* MATCHING TIER-1 C FUNCTION: sithWeapon_SurfaceCollisionHandler @ 0x4107091c (924 B, profile=gcc295_fpfix_o2_r4k_asn64) */


s32 sithWeapon_SurfaceCollisionHandler(SithThing *pThing, Surface *pSurf, s32 pHitCollisionWord)
{
  SithVec3Padded surfNormalVec;
  SithVec3Padded surfNormalVecB;
  SithWeaponParams *surfCollState;
  F5_PTR_CELL(SithWpNorm) *ppWpCtxShort3;
  void *tgt;
  s32 flag;
  int surfIdxWord;
  if (pThing->state_5 != SITH_MT_PHYSICS)
  {
    return 0;
  }
  surfCollState = ((SithWeaponParams *)&pThing->flags2U.flags2);
  if (surfCollState->explodeTemplateIdx != 0)
  {
    tgt = sithTemplate_CacheLoadByIndex(surfCollState->explodeTemplateIdx - 1);
  }
  else
  {
    tgt = 0;
  }
  flag = 0;
  if ((pThing->aux88U.aux88 != 0) && (!(surfCollState->damageClassU.damageClass_u & 0x08000000)))
  {
    u32 mask = 0x80000;
    u32 f0v = surfCollState->typeflags;
    f0v &= mask;
    flag = f0v == 0;
  }
  if ((flag != 0) && ((((f32) rand_next()) * 3.051e-05f) > 0.3f))
  {
    sithSoundMixer_PlaySoundPos((u16) (sith_weapon_surface_collision_table[rand_next() & 3] + 1), ((f32 *)&pThing->pos), pThing->inSector.sectorIndex, 1.0f, 0.1f, 1.5f, 2);
  }
  if (surfCollState->typeflags & 0x80000)
  {
    if ((surfCollState->ricochetCount++) >= 6)
    {
      pThing->flags3U.flags3 = (pThing->flags3U.flags3 & (~0x20)) | 0x40;
    }
    else
    {
      sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_DEFLECTED);
    }
  }
  if (surfCollState->damage != 0.0f)
  {
    sithSurface_HandleThingImpact(pSurf, pThing, surfCollState->damage, surfCollState->damageClassU.damageClass_u);
  }
  if (surfCollState->typeflags & 4)
  {
    SithWpNorm *nrm;
    SithThing *res;
    if ((flag != 0) && ((((f32) rand_next()) * 3.051e-05f) > 0.2f))
    {
      particle_slot_claim(pThing);
    }
    {
      F5_PTR_CELL(WpCtx) *ctx_p = &wp_ctx_ptr;
      u32 idx = pSurf->nrm_idx & SITH_SURF_NRM_IDX_MASK;
      SithWpNorm *base = F5_PTR(SithWpNorm, (F5_PTR_LOAD(ctx_p, WpCtx))->normals);
      u32 off = idx * (sizeof(SithWpNorm));
      off = off + ((u32) base);
      nrm = (SithWpNorm *) off;
    }
    surfNormalVec.x = ((f32) nrm->x) * 6.1035156e-05f;
    surfNormalVec.y = ((f32) nrm->y) * 6.1035156e-05f;
    surfNormalVec.z = ((f32) nrm->z) * 6.1035156e-05f;
    res = sithWeapon_CreateWeaponExplosion(pThing, tgt, &surfNormalVec, 1);
    if ((res != 0) && (res->flags2U.explosionFlags & 0x400))
    {
      res->slotId = sithSurface_getDefaultMaterialIndex(pSurf);
    }
    return 1;
  }
  if (surfCollState->typeflags & 0x80)
  {
    SithWpNorm *nrm;
    sithCollision_HandleThingHitSurface(pThing, pSurf, pHitCollisionWord);
    sithPhysics_ResetThingMovement(pThing);
    pThing->movesizeU.movesize_s = 0;
    sithThing_AttachThingToSurface(pThing, pSurf, 0);
    ppWpCtxShort3 = ((F5_PTR_CELL(SithWpNorm) *)&F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals);
    surfIdxWord = pSurf->nrm_idx & SITH_SURF_NRM_IDX_MASK;
    {
      SithWpNorm *base = F5_PTR_LOAD(ppWpCtxShort3, SithWpNorm);
      u32 off = surfIdxWord * (sizeof(SithWpNorm));
      off = off + ((u32) base);
      nrm = (SithWpNorm *) off;
    }
    surfNormalVecB.x = ((f32) nrm->x) * 6.1035156e-05f;
    surfNormalVecB.y = ((f32) nrm->y) * 6.1035156e-05f;
    surfNormalVecB.z = ((f32) nrm->z) * 6.1035156e-05f;
    sithPhysics_SetThingLook(pThing, &surfNormalVecB, 0.0f);
    pThing->flags3U.flags3 |= SITH_PF_NOTHRUST;
    return 1;
  }
  return sithCollision_HandleThingHitSurface(pThing, pSurf, pHitCollisionWord);
}
/* --- member 6: sithWeapon_ReflectMophiaProjectile --- */


s32 sithWeapon_ReflectMophiaProjectile(SithThing *pProjectile, SithThing *pTargetThing, s32 unusedArg2Word, u8 unusedArg3Byte) {
    SithVec3Padded vec;
    SithVec3Padded v2;
    SithVec3Padded v3;
    SithVec3Padded v4;
    SithVec3Padded v5;
    s32 fail = 1;
    SithThing *tgt;
    SithThing *res;

    if (pTargetThing->curWeaponID != SITHWEAPON_MIRROR) {
        goto fail_lbl;
    }
    res = 0;
    tgt = sithTemplate_MasterFileGetTemplateByIndex(6);
    if (sithWeapon_IsAiming(pTargetThing) != 0) {
        res = sithThing_CreateThing(tgt, pProjectile);
        if (res != 0) {
            f32 len;
            f32 sp;
            SithThing *owner;
            vec.x = res->orient.rvec.z;
            vec.y = res->orient.lvec.z;
            vec.z = res->orient.uvec.z;
            len = vec3_length((SithVec3Padded *)&pProjectile->physVelX);
            owner = F5_PTR(SithThing, pProjectile->pParentThing);
#ifdef PC_PORT
            /* On N64 a reflected projectile with cleared/missing parent reads RDRAM physical 0;
             * on x86-64 dereferencing NULL owner SIGSEGVs, so reverse its velocity instead. */
            if (owner != NULL) {
                v2.x = owner->pos.x - pProjectile->pos.x;
                v2.y = owner->pos.y - pProjectile->pos.y;
                v2.z = owner->pos.z - pProjectile->pos.z;
            } else {
                v2.x = -pProjectile->physVelX;
                v2.y = -pProjectile->physVelY;
                v2.z = -pProjectile->physVelZ;
            }
#else
            v2.x = owner->pos.x - pProjectile->pos.x;
            v2.y = owner->pos.y - pProjectile->pos.y;
            v2.z = owner->pos.z - pProjectile->pos.z;
#endif
            vec3_normalize(&v2);
            v3.x = v2.y * vec.z - v2.z * vec.y;
            v3.y = v2.z * vec.x - v2.x * vec.z;
            v3.z = v2.x * vec.y - v2.y * vec.x;
            vec3_normalize(&v3);
            vec.x = v2.y * v3.z - v2.z * v3.y;
            vec.y = v2.z * v3.x - v2.x * v3.z;
            vec.z = v2.x * v3.y - v2.y * v3.x;
            vec3_normalize(&vec);
            res->orient.rvec.z = vec.x;
            res->orient.lvec.z = vec.y;
            res->orient.uvec.z = vec.z;
            res->orient.rvec.y = v2.x;
            res->orient.lvec.y = v2.y;
            res->orient.uvec.y = v2.z;
            res->orient.rvec.x = v3.x;
            res->orient.lvec.x = v3.y;
            res->orient.uvec.x = v3.z;
            sp = len * sithWeapon_mirrorReboundSpeedScale;
            res->physVelX = v2.x * sp;
            res->physVelY = v2.y * sp;
            res->physVelZ = v2.z * sp;
            fail = 0;
            sithCollision_MoveThing(res, &v2, 0.06f, 5);
        }
    } else {
        f32 spd = math_scalar_util_2(&v3, &pProjectile->physVelX);
        f32 dot;
        v2.x = pTargetThing->orient.rvec.y;
        v2.y = pTargetThing->orient.lvec.y;
        v2.z = pTargetThing->orient.uvec.y + 0.04f;
        vec3_normalize(&v2);
        dot = v2.x * v3.x + v2.y * v3.y + v2.z * v3.z;
        if (dot <= -0.737f) {
            res = sithThing_CreateThing(tgt, pProjectile);
            if (res != 0) {
                f32 k = sithWeapon_mirrorReboundDeflectScale * dot;
                f32 sp;
                if (k < 0.0f) {
                    k = -k;
                }
                vec.x = res->orient.rvec.z;
                vec.y = res->orient.lvec.z;
                vec.z = res->orient.uvec.z;
                v4.x = v3.x + v2.x * k;
                v4.y = v3.y + v2.y * k;
                v4.z = v3.z + v2.z * k;
                vec3_normalize(&v4);
                v5.x = v4.y * vec.z - v4.z * vec.y;
                v5.y = v4.z * vec.x - v4.x * vec.z;
                v5.z = v4.x * vec.y - v4.y * vec.x;
                vec3_normalize(&v5);
                vec.x = v4.y * v5.z - v4.z * v5.y;
                vec.y = v4.z * v5.x - v4.x * v5.z;
                vec.z = v4.x * v5.y - v4.y * v5.x;
                vec3_normalize(&vec);
                res->orient.rvec.z = vec.x;
                res->orient.lvec.z = vec.y;
                res->orient.uvec.z = vec.z;
                res->orient.rvec.y = v4.x;
                res->orient.lvec.y = v4.y;
                res->orient.uvec.y = v4.z;
                res->orient.rvec.x = v5.x;
                res->orient.lvec.x = v5.y;
                res->orient.uvec.x = v5.z;
                sp = spd * sithWeapon_mirrorReboundSpeedScale;
                res->physVelX = v4.x * sp;
                res->physVelY = v4.y * sp;
                res->physVelZ = v4.z * sp;
                fail = 0;
                sithCollision_MoveThing(res, &v4, 0.06f, 5);
                sithThing_DamageThing(pTargetThing, pProjectile, 25.0f, 0x00100000);
            }
        }
    }
    if (fail == 0) {
        res->pParentThing = (u32)pTargetThing;
        sithSoundMixer_PlaySoundThing(0x17, res, 1.0f, 0.5f, 2.0f, 0x14);
        {
            f32 z = 0.0f;
            pProjectile->moveDir.z = z;
            pProjectile->moveDir.y = z;
            pProjectile->moveDir.x = z;
        }
        sithThing_DestroyThing(pProjectile);
        return 1;
    }
fail_lbl:
    sithSoundMixer_PlaySoundThing(0x1D, pTargetThing, 1.0f, 0.5f, 2.0f, 0x14);
    return 0;
}

/* --- member 7: sithWeapon_CreateWeaponExplosion --- */


SithThing *sithWeapon_CreateWeaponExplosion(SithThing *pWeapon, s32 pExplosionTemplateWord, rdVector3 *pDir, u8 bRotateWord) {
    SithVec3Padded explosionPos;
    SithWeaponExplosionMatPad orientMat;
    SithVec3Padded rightVec;
    s32 val = pExplosionTemplateWord;
    SithThing *ret = 0;

    if ((pWeapon->flags2U.flags2 & SITH_WF_EXPLODE) && (pWeapon->flagsU.flags & SITH_TF_SUBMERGED) && !(pWeapon->flags3U.flags3 & SITH_PF_ONWATERSURFACE)) {
        val = sithTemplate_MasterFileGetTemplateByIndex(0xF);
    }
    if (val != 0) {
        SithThing *thing;
        explosionPos.x = pWeapon->pos.x;
        explosionPos.y = pWeapon->pos.y;
        explosionPos.z = pWeapon->pos.z;
        matrix_identity_init(&orientMat);
        if (bRotateWord != 0) {
            f32 bx = pDir->y * def_plane_nrm_x.z - pDir->z * def_plane_nrm_x.y;
            f32 by = pDir->z * def_plane_nrm_x.x - pDir->x * def_plane_nrm_x.z;
            f32 bz = pDir->x * def_plane_nrm_x.y - pDir->y * def_plane_nrm_x.x;
            orientMat.m[0][2] = def_plane_nrm_x.x;
            orientMat.m[1][2] = def_plane_nrm_x.y;
            orientMat.m[2][2] = def_plane_nrm_x.z;
            orientMat.m[0][1] = pDir->x;
            orientMat.m[1][1] = pDir->y;
            orientMat.m[2][1] = pDir->z;
            rightVec.x = bx;
            rightVec.y = by;
            rightVec.z = bz;
            orientMat.m[0][0] = bx;
            orientMat.m[1][0] = by;
            orientMat.m[2][0] = bz;
            explosionPos.x += pDir->x * 0.001f;
            explosionPos.y += pDir->y * 0.001f;
            explosionPos.z += pDir->z * 0.001f;
        }
        thing = sithThing_GetThingParent(pWeapon);
        ret = sithThing_CreateFromTemplate(val, &explosionPos, &orientMat, pWeapon->inSector.sectorIndex, thing);
        if (ret != 0) {
            SithInventoryType *s = sithInventory_GetType(thing->curWeaponID);
            if (F5_PTR(void, s->pCog) != 0) {
                sithCog_SendMessageEx(F5_PTR(void, s->pCog), SITHCOG_MSG_CREATED, 3, ret->idx, 0, 0, 0, 0, 0, 0, 0);
            }
            if (thing == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing)) {
                sithAIAwareness_CreateEvent(ret->inSector.sectorIndex, ((rdVector3 *)&ret->pos), 0, 1.0f, thing);
            }
        }
    }
    sithThing_DestroyThing(pWeapon);
    return ret;
}
/* --- member 8: sithWeapon_SetHolsterModel --- */


void sithWeapon_SetHolsterModel(SithThing *pThing, s32 slotKindIndex, s32 meshNumArg) {
    if (pThing->type == SITH_THING_PLAYER) {
        switch (slotKindIndex) {
            case SITHWEAPON_WHIP:
                sithWeapon_playerWhipHolsterSwapRefNum = sithThing_AddSwapEntry(pThing, meshNumArg, F5_PTR(MeshBatchPoolHdr, ((WorldCtx *)world_ptr)->mesh_mgr)->count + ((u16 *)((MeshBatchPoolHdr *)((WorldCtx *)world_ptr)->mesh_mgr)->items)[((SithInventoryType *)slot_desc_res_ptr)[slotKindIndex].holster_mesh_idx], 0);
                break;
            case SITHWEAPON_PISTOL:
            case SITHWEAPON_TOKAREV:
            case SITHWEAPON_MAUSER:
                sithWeapon_playerPistolHolsterSwapRefNum = sithThing_AddSwapEntry(pThing, meshNumArg, F5_PTR(MeshBatchPoolHdr, ((WorldCtx *)world_ptr)->mesh_mgr)->count + ((u16 *)((MeshBatchPoolHdr *)((WorldCtx *)world_ptr)->mesh_mgr)->items)[((SithInventoryType *)slot_desc_res_ptr)[slotKindIndex].holster_mesh_idx], 0);
                break;
            case SITHWEAPON_SIMONOV:
            case SITHWEAPON_MACHETE:
            case SITHWEAPON_SUBMACHINE:
            case SITHWEAPON_SHOTGUN:
            case SITHWEAPON_BAZOOKA:
                sithWeapon_playerBackHolsterSwapRefNum = sithThing_AddSwapEntry(pThing, meshNumArg, F5_PTR(MeshBatchPoolHdr, ((WorldCtx *)world_ptr)->mesh_mgr)->count + ((u16 *)((MeshBatchPoolHdr *)((WorldCtx *)world_ptr)->mesh_mgr)->items)[((SithInventoryType *)slot_desc_res_ptr)[slotKindIndex].holster_mesh_idx], 0);
                break;
        }
    } else if (pThing->type == SITH_THING_ACTOR) {
        sithThing_AddSwapEntry(pThing, meshNumArg, F5_PTR(MeshBatchPoolHdr, ((WorldCtx *)world_ptr)->mesh_mgr)->count + ((u16 *)((MeshBatchPoolHdr *)((WorldCtx *)world_ptr)->mesh_mgr)->items)[((SithInventoryType *)slot_desc_res_ptr)[slotKindIndex].holster_mesh_idx], 0);
    }
}
/* --- member 9: sithWeapon_WeaponFireProjectile --- */


void *sithWeapon_WeaponFireProjectile(void *pSrcThing, void *pTemplateThing, s32 dirVecWord, void *pHitPosVec, u16 soundIdWord, s32 eventSlotWord, f32 scaleFloat, s32 flagsWord, f32 deltaTimeFloat)
{
  SithVec3Padded utilOutVec;
  SithVec3Padded srcPosVec;
  SithVec3Padded curShooterOffset;
  SithVec3Padded projectileOrient;
  SithVec3Padded srcOffsetVec;
  s8 *hitPosBytePtr;
  SithVec3Padded xformOffsetVec;
  SithVec3Padded jointMat;
  void *unusedS0_2;
  s32 *pOrient;
  s32 rumbleTrack;
  f32 distFloat;
  f32 searchDist;
  s32 templateWordD4;
  s32 sectorWord;
  s32 hitDistWord;
  s32 inputModeWord;
  s32 unusedA1;
  s32 unusedV0;
  s32 unusedV1;
  void *pDrawSlot;
  void *pSlotObj;
  void *srcThingPtr;
  void *pProjectile;
  if ((pSrcThing == NULL) || (dirVecWord == 0))
  {
    return (void *) 0;
  }
  pProjectile = (void *) 0;
  if (pTemplateThing != NULL)
  {
    build_orient_basis_matrix_from_dir_vec(&projectileOrient, dirVecWord);
    if (((((((SithThing *)pSrcThing)->fireOffset.x)) != 0.0f) || (((((SithThing *)pSrcThing)->fireOffset.y)) != 0.0f)) || (((((SithThing *)pSrcThing)->fireOffset.z)) != 0.0f))
    {
      pOrient = (s32 *)&((SithThing *)pSrcThing)->orient;
      if (((((SithThing *)pSrcThing)->controlType)) != 2)
      {
        srcOffsetVec.x = (((SithThing *)pSrcThing)->fireOffset.x);
        srcOffsetVec.y = (((SithThing *)pSrcThing)->fireOffset.y);
        srcOffsetVec.z = (((SithThing *)pSrcThing)->fireOffset.z);
        if (flagsWord & 0x80)
        {
          get_node_world_matrix_via_link_chain_to_dst(pSrcThing, sithThing_GetThingJointIndex(pSrcThing, 0xC), &xformOffsetVec);
          math_scalar_util_5(&xformOffsetVec, &srcOffsetVec, &srcOffsetVec);
        }
        else
          if (flagsWord & 0x100)
        {
          get_node_world_matrix_via_link_chain_to_dst(pSrcThing, sithThing_GetThingJointIndex(pSrcThing, 0xD), &jointMat);
          math_scalar_util_5(&jointMat, &srcOffsetVec, &srcOffsetVec);
        }
        else
        {
          math_scalar_util_5(pOrient, &srcOffsetVec, &srcOffsetVec);
        }
        (((rdVector3 *)pHitPosVec)->x) = (f32) (((((rdVector3 *)pHitPosVec)->x)) + srcOffsetVec.x);
        (((rdVector3 *)pHitPosVec)->y) = (f32) (((((rdVector3 *)pHitPosVec)->y)) + srcOffsetVec.y);
        (((rdVector3 *)pHitPosVec)->z) = (f32) (((((rdVector3 *)pHitPosVec)->z)) + srcOffsetVec.z);
      }
    }
    curShooterOffset.y = 0.0f;
    srcPosVec.x = (((SithThing *)pSrcThing)->pos.x);
    srcPosVec.y = (((SithThing *)pSrcThing)->pos.y);
    srcPosVec.z = (((SithThing *)pSrcThing)->pos.z);
    curShooterOffset.x = 0.022f;
    srcThingPtr = pSrcThing;
    curShooterOffset.z = 0.05f;
    math_scalar_util_5(&((SithThing *)pSrcThing)->orient, &curShooterOffset, &curShooterOffset);
    srcPosVec.x += curShooterOffset.x;
    srcPosVec.y += curShooterOffset.y;
    srcPosVec.z += curShooterOffset.z;
    sectorWord = sithCollision_FindSectorAtThing((((SithThing *)srcThingPtr)->inSector.sectorIndex), &((SithThing *)srcThingPtr)->pos, &srcPosVec, 0.0f);
    if (sectorWord == 0)
    {
      return (void *) 0;
    }
    hitDistWord = sithCollision_FindWaterSector(pSrcThing, sectorWord, &srcPosVec, pHitPosVec, 0.0f);
    if (sithCollision_bFoundHit != 0)
    {
      return (void *) 0;
    }
    pProjectile = sithThing_CreateFromTemplate(pTemplateThing, pHitPosVec, &projectileOrient, hitDistWord, pSrcThing);
    if (pProjectile == NULL)
    {
      return (void *) 0;
    }
    templateWordD4 = (((SithThing *)pTemplateThing)->pCog);
    if (templateWordD4 != 0)
    {
      sithCog_SendMessageEx(((s32)(((WorldCtx *)world_ptr)->cog_nodes)) + F5_PTR(u16, ((WorldCtx *)world_ptr)->cog_offsets)[templateWordD4 - 1], SITHCOG_MSG_FIRE, 3, (((SithThing *)pProjectile)->idx), 3, (s32)(((SithThing *)pSrcThing)->idx), 0, 0, 0, 0, 0);
    }
    if (flagsWord & 1)
    {
      (((SithThing *)pProjectile)->physVelX) = (f32) (((((SithThing *)pProjectile)->physVelX)) * scaleFloat);
      (((SithThing *)pProjectile)->physVelY) = (f32) (((((SithThing *)pProjectile)->physVelY)) * scaleFloat);
      (((SithThing *)pProjectile)->physVelZ) = (f32) (((((SithThing *)pProjectile)->physVelZ)) * scaleFloat);
    }
    if (flagsWord & 2)
    {
      (((SithThing *)pProjectile)->maxHealth) = (f32) (((((SithThing *)pProjectile)->maxHealth)) * scaleFloat);
    }
    if (flagsWord & 4)
    {
      (((SithThing *)pProjectile)->head_pyr_vec_x.x) = (f32) (((((SithThing *)pProjectile)->head_pyr_vec_x.x)) * scaleFloat);
    }
    if (flagsWord & 8)
    {
      (((SithThing *)pProjectile)->max_rot_velocity) = (f32) (((((SithThing *)pProjectile)->max_rot_velocity)) * scaleFloat);
    }
    if (deltaTimeFloat > 0.02f)
    {
      sithPhysics_UpdateThing(pProjectile, deltaTimeFloat);
      distFloat = math_scalar_util_2(&utilOutVec, &((SithThing *)pProjectile)->physDispX);
      if (distFloat > 0.0f)
      {
        sithCollision_MoveThing(pProjectile, &utilOutVec, distFloat, (((SithThing *)pProjectile)->flags3U.flags3));
      }
    }
    searchDist = math_scalar_util_2(&utilOutVec, &((SithThing *)pProjectile)->physVelX) * 3.0f;
    if (!(searchDist < 5.0f))
    {
      searchDist = 5.0f;
    }
    sithCollision_SearchForCollisions((((SithThing *)pProjectile)->inSector.sectorIndex), pProjectile, &((SithThing *)pProjectile)->pos, &utilOutVec, searchDist, ((f32) ((s32)(((SithThing *)pProjectile)->movesizeU.movesize))) * F5_INV_FX12_F, 2);
    pDrawSlot = sithCollision_PopStack();
    rs3d_draw_slot_idx -= 1;
    if ((pDrawSlot != NULL) && ((((Rs3dDrawSlot *)pDrawSlot)->hit_kind_view.kind) & 1))
    {
      if ((pSrcThing == F5_PTR(void, *(F5_PTR_LOAD((&cur_actor_ptr), s32)))) && (((((SithThing *)pProjectile)->flags2U.flags2)) & 0x200000))
      {
        pSlotObj = F5_PTR(void, ((Rs3dDrawSlot *)pDrawSlot)->hit_actor_view.actor);
        if (((((SithThing *)pSlotObj)->controlType)) == 2)
        {
          sithAI_EmitEvent(((s32)(((SithThing *)pSlotObj)->pAIControl)), 0x1000, pProjectile);
        }
      }
    }
    else
    {
      sithCog_ThingSendMessageEx(pSrcThing, 0, SITHCOG_MSG_MISSED, (s32) ((((SithThing *)pProjectile)->maxHealth)), ((SithWeaponParams *)&((SithThing *)pProjectile)->flags2U)->damageClassU.damageClass, 0, 0);
    }
  }
  if (flagsWord & 0x200)
  {
    weapon_muzzle_quad_place(pSrcThing);
    if (((((SithThing *)pSrcThing)->type)) == 0xA)
    {
      inputModeWord = sithInventory_GetCurrentWeapon(pSrcThing);
      rumbleTrack = 1;
      if ((inputModeWord == 6) || (inputModeWord == 9))
      {
        rumbleTrack = 2;
      }
      track_idx_stream_acquire_gate(rumbleTrack, 1.0f);
    }
  }
  if ((soundIdWord != 0) && (soundIdWord != 0xFFFF))
  {
    sithSoundMixer_PlaySoundThing(soundIdWord, pSrcThing, 1.0f, 1.0f, 5.0f, 4);
  }
  if ((eventSlotWord > 0) && (((((SithThing *)pSrcThing)->pAnimTable)) != 0))
  {
    sithPuppet_PlayForceMoveMode(pSrcThing, eventSlotWord, 0, 0);
  }
  return pProjectile;
}
/* --- member 10: sithWeapon_FireProjectileEx --- */


F5_RET_ABI(void *, s32) sithWeapon_FireProjectileEx(SithThing *pShooter, void *pProjectileTemplate, u16 hSndFire, s32 submode, rdVector3 *pFirePos, rdVector3 *pTargetPos, f32 extra, s32 flags, f32 autoAimFovX, f32 autoAimFovZ, rdVector3 *pFireOffset, u8 bUseFireOffset) {
    SithAIControlBlock *pAiLocal;
    f32 secDeltaTime;
    f32 expectedFiresRemainder;
    f32 lookVecZ;
    f32 lookVecY;
    f32 lastFireTime;
    f32 fireIntervalSec;
    f32 lookVecX;
    SithVec3Padded fireDirVec;
    SithVec3Padded reusedDotFireOffsetVec;
    SithVec3Padded *pFireDirVec;

    if (pShooter->type != SITH_THING_ACTOR) {
        return 0;
    }
    if (pShooter->controlType == SITH_CT_AI) {
        lookVecX = pShooter->orient.rvec.y;
        lookVecY = pShooter->orient.lvec.y;
        lookVecZ = pShooter->orient.uvec.y;
        pAiLocal = F5_PTR(SithAIControlBlock, pShooter->pAIControl);
        reusedDotFireOffsetVec.x = lookVecX;
        reusedDotFireOffsetVec.y = lookVecY;
        reusedDotFireOffsetVec.z = lookVecZ;
#ifdef PC_PORT
        /* On N64 reading NULL pAIControl silently reads RDRAM physical 0; on x86-64 it faults. */
        if (pAiLocal != NULL && ((pAiLocal->toTarget.x * lookVecX) + (pAiLocal->toTarget.y * lookVecY) + (pAiLocal->toTarget.z * lookVecZ)) < pAiLocal->fireDot) {
            return 0;
        }
#else
        if (((pAiLocal->toTarget.x * lookVecX) + (pAiLocal->toTarget.y * lookVecY) + (pAiLocal->toTarget.z * lookVecZ)) < pAiLocal->fireDot) {
            return 0;
        }
#endif
    }
    if ((pFirePos->x == 0.0f) && (pFirePos->y == 0.0f) && (pFirePos->z == 0.0f)) {
        pFirePos->x = pShooter->pos.x;
        pFirePos->y = pShooter->pos.y;
        pFirePos->z = pShooter->pos.z;
    }
    if (bUseFireOffset == 1) {
        if ((pShooter->fireOffset.x != 0.0f) || (pShooter->fireOffset.y != 0.0f) || (pShooter->fireOffset.z != 0.0f)) {
            reusedDotFireOffsetVec.x = pShooter->fireOffset.x;
            reusedDotFireOffsetVec.y = pShooter->fireOffset.y;
            reusedDotFireOffsetVec.z = pShooter->fireOffset.z;
            math_scalar_util_5((u8 *)&((SithThing *)pShooter)->orient.rvec.x, &reusedDotFireOffsetVec, &reusedDotFireOffsetVec);
            pFirePos->x += reusedDotFireOffsetVec.x;
            pFirePos->y += reusedDotFireOffsetVec.y;
            pFirePos->z += reusedDotFireOffsetVec.z;
        }
        fireDirVec.x = pTargetPos->x - pFirePos->x;
        fireDirVec.y = pTargetPos->y - pFirePos->y;
        fireDirVec.z = pTargetPos->z - pFirePos->z;
        fireDirVec.x += pFireOffset->x;
        fireDirVec.y += pFireOffset->y;
        fireDirVec.z += pFireOffset->z;
        vec3_normalize(&fireDirVec);
    } else {
        fireDirVec.x = pShooter->orient.rvec.y;
        fireDirVec.y = pShooter->orient.lvec.y;
        fireDirVec.z = pShooter->orient.uvec.y;
    }
    secDeltaTime = 0.0f;
    if (flags & 0x10) {
        lastFireTime = pShooter->secTimeLastRapidFired;
        expectedFiresRemainder = 1.0f;
        if (lastFireTime != -1.0f) {
            fireIntervalSec = pShooter->secWeaponActivationWaitTime;
            if (fireIntervalSec > 0.0f) {
                expectedFiresRemainder = ((time_accum_f - lastFireTime) / fireIntervalSec) - 1.0f;
            }
        }
        pShooter->secTimeLastRapidFired = time_accum_f;
        while (expectedFiresRemainder > 1.0f) {
            pFireDirVec = &fireDirVec;
            expectedFiresRemainder -= 1.0f;
            secDeltaTime = expectedFiresRemainder * pShooter->secWeaponActivationWaitTime;
            if (pShooter->type == SITH_THING_PLAYER) {
                if (!(((SithWeaponParams *)&((SithThing *)pProjectileTemplate)->flags2U)->damageClassU.damageClass & 0x838)) {
                    sithAIAwareness_CreateEvent(pShooter->inSector.sectorIndex, (&pShooter->pos.x), 3, 1.5f, pShooter);
                }
            }
            sithWeapon_WeaponFireProjectile(pShooter, pProjectileTemplate, pFireDirVec, pFirePos, 0, submode, extra, flags, secDeltaTime);
        }
    } else {
        pFireDirVec = &fireDirVec;
        pShooter->secTimeLastRapidFired = -1.0f;
    }
    pFireDirVec = &fireDirVec;
    if ((hSndFire != 0) && (hSndFire != 0xFFFF)) {
        sithAIAwareness_CreateEvent(pShooter->inSector.sectorIndex, (&pShooter->pos.x), 0, 3.0f, pShooter);
    }
    if (pShooter->type == SITH_THING_PLAYER) {
        if (!(((SithWeaponParams *)&((SithThing *)pProjectileTemplate)->flags2U)->damageClassU.damageClass & 0x838)) {
            sithAIAwareness_CreateEvent(pShooter->inSector.sectorIndex, (&pShooter->pos.x), 3, 1.5f, pShooter);
        }
    }
    return sithWeapon_WeaponFireProjectile(pShooter, pProjectileTemplate, pFireDirVec, pFirePos, hSndFire, submode, extra, flags, secDeltaTime);
}

/* --- member 11: sithWeapon_FireProjectile --- */


#ifdef PC_PORT
/* Retail MIPS code relied on $v0 from sithWeapon_FireProjectileEx / sithWeapon_WeaponFireProjectile
 * surviving a void return (read by sithCogFunction_FireProjectile); on x86-64 the compiler is free
 * to clobber %rax in a void epilogue, so explicitly return the spawned projectile pointer. */
void *sithWeapon_FireProjectile(SithThing *pShooter, SithThing *pProjectileTemplate, u16 hFireSnd, s32 submode, rdVector3 *pFireOffset, rdVector3 *pAimError, f32 extra, u32 flags, f32 autoAimFovX, f32 autoAimFovZ) {
#else
void sithWeapon_FireProjectile(SithThing *pShooter, SithThing *pProjectileTemplate, u16 hFireSnd, s32 submode, rdVector3 *pFireOffset, rdVector3 *pAimError, f32 extra, u32 flags, f32 autoAimFovX, f32 autoAimFovZ) {
#endif
    SithMtx4f scratchFireVec;
    SithMtx4f muzzleOrientMat;
    SithMtx4f aimOrientMat;
    SithMtx4f targetPosVec;
    SithMtx4f aimErrorEulerVec;
    f32 secDeltaTime;
    SithMtx4f *pFireDirVec;

    if (pShooter->type == SITH_THING_ACTOR) {
        SithAIControlBlock *pAiLocalSub;
        scratchFireVec.m[0] = pShooter->weaponVecX;
        scratchFireVec.m[1] = pShooter->weaponVecY;
        scratchFireVec.m[2] = pShooter->weaponVecZ;
        pAiLocalSub = F5_PTR(SithAIControlBlock, pShooter->pAIControl);
#ifdef PC_PORT
        /* On N64 a COG-triggered actor without pAIControl silently reads RDRAM physical 0;
         * on x86-64 dereferencing NULL faults. */
        if (pAiLocalSub == NULL) {
            return NULL;
        }
#endif
        targetPosVec.m[0] = pAiLocalSub->lastSightPos.x;
        targetPosVec.m[1] = pAiLocalSub->lastSightPos.y;
        targetPosVec.m[2] = pAiLocalSub->lastSightPos.z;
#ifdef PC_PORT
        /* Propagate return pointer explicitly on x86-64 (see function header comment). */
        return sithWeapon_FireProjectileEx(pShooter, pProjectileTemplate, hFireSnd, submode, pFireOffset, &targetPosVec, extra, flags, autoAimFovX, autoAimFovZ, &scratchFireVec, 1);
#else
        sithWeapon_FireProjectileEx(pShooter, pProjectileTemplate, hFireSnd, submode, pFireOffset, &targetPosVec, extra, flags, autoAimFovX, autoAimFovZ, &scratchFireVec, 1);
        return;
#endif
    }

    if (flags & 0x80) {
        s32 jointIdx = sithThing_GetThingJointIndex(pShooter, 0xC);
        get_node_world_matrix_via_link_chain_to_dst(pShooter, jointIdx, &muzzleOrientMat);
        scratchFireVec.m[0] = 0.0f;
        scratchFireVec.m[2] = 0.0f;
        scratchFireVec.m[1] = -90.0f;
        rs3d_forward_then_zero_trio(&aimErrorEulerVec, (rdVector3 *)&scratchFireVec);
        math_scalar_util_3(&muzzleOrientMat, &aimErrorEulerVec, &muzzleOrientMat);
    } else if (flags & 0x100) {
        s32 jointIdx = sithThing_GetThingJointIndex(pShooter, 0xD);
        get_node_world_matrix_via_link_chain_to_dst(pShooter, jointIdx, &muzzleOrientMat);
    } else {
        c_memcpy(&muzzleOrientMat, ((u8 *)&pShooter->orient), 0x30);
    }

    if (pFireOffset->x == 0.0f && pFireOffset->y == 0.0f && pFireOffset->z == 0.0f) {
        pFireOffset->x = pShooter->pos.x;
        pFireOffset->y = pShooter->pos.y;
        pFireOffset->z = pShooter->pos.z;
    }

    if (flags & 0x20) {
        if (sithWeapon_GetAimOrient(&aimOrientMat, pShooter, &muzzleOrientMat, pFireOffset, autoAimFovX, autoAimFovZ) != 0) {
            goto done_rot;
        }
        if (pAimError->x != 0.0f || pAimError->y != 0.0f || pAimError->z != 0.0f) {
            rs3d_forward_then_zero_trio(&aimErrorEulerVec, pAimError);
            math_scalar_util_3(&aimOrientMat, &aimErrorEulerVec, &aimOrientMat);
        }
    } else {
        c_memcpy(&aimOrientMat, &muzzleOrientMat, 0x30);
        if (pAimError->x != 0.0f || pAimError->y != 0.0f || pAimError->z != 0.0f) {
            rs3d_forward_then_zero_trio(&aimErrorEulerVec, pAimError);
            math_scalar_util_3(&aimOrientMat, &aimErrorEulerVec, &aimOrientMat);
        }
    }

done_rot:
    scratchFireVec.m[0] = aimOrientMat.m[1];
    scratchFireVec.m[1] = aimOrientMat.m[4];
    scratchFireVec.m[2] = aimOrientMat.m[7];

    secDeltaTime = 0.0f;
    if (flags & 0x10) {
        f32 expectedFiresRemainder = 1.0f;
        if (pShooter->secTimeLastRapidFired != -1.0f && pShooter->secWeaponActivationWaitTime > 0.0f) {
            expectedFiresRemainder = ((time_accum_f - pShooter->secTimeLastRapidFired) / pShooter->secWeaponActivationWaitTime) - expectedFiresRemainder;
        }
        pShooter->secTimeLastRapidFired = time_accum_f;
        while (expectedFiresRemainder > 1.0f) {
            pFireDirVec = &scratchFireVec;
            expectedFiresRemainder -= 1.0f;
            secDeltaTime = expectedFiresRemainder * pShooter->secWeaponActivationWaitTime;
            if (pShooter->type == SITH_THING_PLAYER && !(((SithWeaponParams *)&pProjectileTemplate->flags2U)->damageClassU.damageClass_u & 0x838)) {
                sithAIAwareness_CreateEvent(pShooter->inSector.sectorIndex, &pShooter->pos.x, 3, 1.5f, pShooter);
            }
            sithWeapon_WeaponFireProjectile(pShooter, pProjectileTemplate, pFireDirVec, pFireOffset, 0, submode, extra, flags, secDeltaTime);
        }
    } else {
        pFireDirVec = &scratchFireVec;
        pShooter->secTimeLastRapidFired = -1.0f;
    }
    pFireDirVec = &scratchFireVec;

    if (hFireSnd != 0 && hFireSnd != 0xFFFF) {
        sithAIAwareness_CreateEvent(pShooter->inSector.sectorIndex, &pShooter->pos.x, 0, 3.0f, pShooter);
    }
    if (pShooter->type == SITH_THING_PLAYER && !(((SithWeaponParams *)&pProjectileTemplate->flags2U)->damageClassU.damageClass_u & 0x838)) {
        sithAIAwareness_CreateEvent(pShooter->inSector.sectorIndex, &pShooter->pos.x, 3, 1.5f, pShooter);
    }
#ifdef PC_PORT
    /* Propagate return pointer explicitly on x86-64 (see function header comment). */
    return (void *)sithWeapon_WeaponFireProjectile(pShooter, pProjectileTemplate, pFireDirVec, pFireOffset, hFireSnd, submode, extra, flags, secDeltaTime);
#else
    sithWeapon_WeaponFireProjectile(pShooter, pProjectileTemplate, pFireDirVec, pFireOffset, hFireSnd, submode, extra, flags, secDeltaTime);
#endif
}
/* --- member 12: sithWeapon_SendMessageAim --- */


static __inline__ u8 sithWeapon_IsWaitActiveInline(SithThing *pThing) {
    if (time_accum_f < actor_deadline_a_f) {
        return 1;
    }
    if (pThing->selectedWeaponID != -1) {
        return 1;
    }
    if (time_accum_f < pThing->secAimWaitEndTime) {
        return 1;
    }
    if (time_accum_f < pThing->secWeaponActivationWaitEndTime) {
        return 1;
    }
    return 0;
}

static __inline__ u8 sithWeapon_IsMountingOrAimingInline(SithThing *pThing) {
    if (pThing->selectedWeaponID != -1) {
        return 1;
    }
    if (time_accum_f < pThing->secAimWaitEndTime) {
        return 1;
    }
    if (time_accum_f < pThing->secWeaponActivationWaitEndTime) {
        return 1;
    }
    return 0;
}

static __inline__ u8 sithWeapon_IsActorBusyInline(void) {
    SithThing *cur = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    if (F5_PTR(SithPuppetSubSlot, cur->pSubE0)->event_slot_id_word == 0x19) {
        return 1;
    }
    switch (cur->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_STILL:
        case SITHPLAYERMOVE_WALKING:
        case SITHPLAYERMOVE_RUNNING:
        case SITHPLAYERMOVE_SWIMIDLE:
        case SITHPLAYERMOVE_RAFT_STILL:
        case SITHPLAYERMOVE_WALK2STAND:
        case SITHPLAYERMOVE_STAND2WALK:
        case SITHPLAYERMOVE_RUN2STAND:
        case SITHPLAYERMOVE_STAND2RUN:
        case SITHPLAYERMOVE_WALK2RUN:
        case SITHPLAYERMOVE_RUN2WALK:
            return 0;
        default:
            return 1;
    }
}

void sithWeapon_SendMessageAim(SithThing *pThing, u8 bAimByte) {
    s32 slot = pThing->curWeaponID;
    SithInventoryType *sub = sithInventory_GetType(slot);

    if (sub == 0 || ((s32)sub->pCog) == 0) {
        return;
    }
    if (pThing->type == SITH_THING_PLAYER) {
        if (sithWeapon_IsWaitActiveInline(pThing)) {
            return;
        }
        if (sithWeapon_IsActorBusyInline()) {
            return;
        }
        if (bAimByte != 0) {
            if (weapon_aim_input_gate_flag != 0) {
                return;
            }
            sithCog_SendMessageEx(((s32)sub->pCog), SITHCOG_MSG_AIM, 0, 0, 3, pThing->idx, 0, 1, 0, 0, 0);
            weapon_aim_input_gate_flag = 1;
            return;
        }
        if (pThing->curWeaponID == SITHWEAPON_WHIP) {
            if (sithWhip_GetWhipSwingThing() != 0) {
                return;
            }
            if (sithWhip_GetWhipClimbThing() != 0) {
                return;
            }
        }
        if (weapon_aim_input_gate_flag != 0) {
            weapon_aim_input_gate_flag = 0;
        }
        if (sithPuppet_IsModeOnTrack(pThing, SITHPUPPETSUBMODE_AIMWEAPON) != 0) {
            sithCog_SendMessageEx(((s32)sub->pCog), SITHCOG_MSG_AIM, 0, 0, 3, pThing->idx, 0, 0, 0, 0, 0);
        }
    } else if (pThing->type == SITH_THING_ACTOR) {
        if (bAimByte != 0) {
            if (sithWeapon_IsMountingOrAimingInline(pThing)) {
                return;
            }
            sithCog_SendMessageEx(((s32)sub->pCog), SITHCOG_MSG_AIM, 0, 0, 3, pThing->idx, 0, 1, 0, 0, 0);
        } else {
            if (sithWeapon_IsMountingOrAimingInline(pThing)) {
                if ((u32)slot < 0x13U) {
                    goto reset_timers;
                }
                if ((u32)slot < 0x19U) {
                    if (pThing->type == SITH_THING_PLAYER) {
                        if (weapon_update_input_gate_flag == 1) {
                            weapon_update_input_gate_flag = 0;
                            obj_state171_w = pThing->curWeaponID;
                            actor_deadline_b_f = pThing->secWeaponActivationWaitEndTime;
                        } else {
                            goto do_call;
                        }
                    } else {
                        SithInventoryType *soundAttachSlot = sithInventory_GetType(pThing->curWeaponID);
                        if (((s32)soundAttachSlot->pCog) != 0) {
                            sithCog_SendMessageEx(((s32)soundAttachSlot->pCog), SITHCOG_MSG_DEACTIVATED, 0, 0, 3, pThing->idx, 0, 0, 0, 0, 0);
                        }
                        goto do_call;
                    }
                } else {
                reset_timers:
                    pThing->secWeaponActivationWaitTime = 0;
                    pThing->secWeaponActivationStartTime = -1.0f;
                    pThing->secTimeLastRapidFired = -1.0f;
                    pThing->secWeaponActivationWaitEndTime = -1.0f;
                }
            }
        do_call:
            sithCog_SendMessageEx(((s32)sub->pCog), SITHCOG_MSG_AIM, 0, 0, 3, pThing->idx, 0, 0, 0, 0, 0);
        }
    }
}
/* --- member 13: sithWeapon_ActivateWeapon --- */
void sithWeapon_ActivateWeapon(void *pThing, f32 durationSecFloat) {
    (((SithThing *)pThing)->secWeaponActivationWaitTime) = durationSecFloat;
    (((SithThing *)pThing)->secWeaponActivationStartTime) = (f32) time_accum_f;
    if (durationSecFloat <= 0.0f) {
        (((SithThing *)pThing)->secWeaponActivationWaitEndTime) = (f32) (-1.0f);
        return;
    }
    (((SithThing *)pThing)->secWeaponActivationWaitEndTime) = (f32) (time_accum_f + durationSecFloat);
}

/* --- member 14: sithWeapon_SelectWeapon --- */

s32 sithWeapon_SelectWeapon(s32 thingValue, s32 typeId) {
    s32 hasWeapon;

    if (F5_PTR(SithThing, thingValue)->type == SITH_THING_PLAYER) {
        F5_PTR(SithThing, thingValue)->curWeaponID = sithInventory_GetCurrentWeapon(thingValue);
    }
    if (typeId != F5_PTR(SithThing, thingValue)->curWeaponID) {
        if (F5_PTR(SithThing, thingValue)->selectedWeaponID == -1) {
            if (F5_PTR(SithThing, thingValue)->type == SITH_THING_PLAYER) {
                hasWeapon = 0;
                if ((f32) sithInventory_GetInventory(typeId) != 0.0f) {
                    hasWeapon = sithInventory_IsInventoryAvailable(typeId) != 0;
                }
            } else {
                hasWeapon = 1;
                sithPlayerControls_CenterActorOrientation(thingValue);
            }
            if (hasWeapon != 0) {
                if ((F5_PTR(SithThing, thingValue)->secWeaponActivationStartTime != -1.0f) && (F5_PTR(SithThing, thingValue)->type == SITH_THING_PLAYER)) {
                    obj_state171_w = (s32) F5_PTR(SithThing, thingValue)->curWeaponID;
                    actor_deadline_b_f = F5_PTR(SithThing, thingValue)->secWeaponActivationWaitEndTime;
                }
                if (F5_PTR(SithThing, thingValue)->curWeaponID != SITHWEAPON_NO_WEAPON) {
                    F5_PTR(SithThing, thingValue)->deselectedWeaponID = (u8) F5_PTR(SithThing, thingValue)->curWeaponID;
                }
                if (typeId != 0) {
                    F5_PTR(SithThing, thingValue)->selectedWeaponID = (s8) typeId;
                }
                return 1;
            }
        }
    }
    return 0;
}

/* --- member 15: sithWeapon_DamageWeapon --- */

void sithWeapon_DamageWeapon(SithThing *pWeaponThing, u32 pDamageThing, f32 damage)
{
  if (((*(u32 *)&pWeaponThing->flags2U.flags2 >> 9 & 1 & (u32)(1.0f < damage)) != 0) &&
     (pWeaponThing->msecLifeLeft == 0 || 0xfa < pWeaponThing->msecLifeLeft)) {
    pWeaponThing->msecLifeLeft = 0xfa;
  }
}

/* --- member 16: sithWeapon_DeactivateWeapon --- */

f32 sithWeapon_DeactivateWeapon(SithThing *pThing) {
    f32 timerStartTime;
    f32 elapsedValue;

    timerStartTime = pThing->secWeaponActivationStartTime;
    if (timerStartTime == -1.0f) {
        elapsedValue = 0.0f;
    } else {
        elapsedValue = time_accum_f - timerStartTime;
    }
    pThing->secWeaponActivationStartTime = -1.0f;
    pThing->secTimeLastRapidFired = -1.0f;
    pThing->secWeaponActivationWaitEndTime = -1.0f;
    pThing->secWeaponActivationWaitTime = 0;
    return elapsedValue;
}

/* --- member 17: sithWeapon_DeactivateCurrentWeapon --- */

void sithWeapon_DeactivateCurrentWeapon(void *pThingRecord) {
    void *pSlotDescEntry;

    if (((SithThing *)pThingRecord)->type == SITH_THING_PLAYER) {
        if (weapon_update_input_gate_flag == 1) {
            weapon_update_input_gate_flag = 0;
            obj_state171_w = (s32) ((SithThing *)pThingRecord)->curWeaponID;
            actor_deadline_b_f = ((SithThing *)pThingRecord)->secWeaponActivationWaitEndTime;
        }
    } else {
        pSlotDescEntry = sithInventory_GetType(((SithThing *)pThingRecord)->curWeaponID);
        if ((s32)((SithInventoryType *)pSlotDescEntry)->pCog != 0) {
            sithCog_SendMessageEx((s32)((SithInventoryType *)pSlotDescEntry)->pCog, SITHCOG_MSG_DEACTIVATED, 0, 0, 3, (s32) ((SithThing *)pThingRecord)->idx, 0, 0, 0, 0, 0);
        }
    }
}
/* --- member 18: sithWeapon_AIFireProjectile --- */

void *sithWeapon_AIFireProjectile(SithThing *shooterThing, SithThing *targetThing, s32 fireArg2, s32 fireArg3, u16 weaponId, s32 fireArg5, f32 fireArg6F, s32 fireArg7, f32 fireArg8F) {
    if (weaponId != 0 && weaponId != 0xFFFF) {
        sithAIAwareness_CreateEvent(shooterThing->inSector.sectorIndex, &shooterThing->pos, 0, 3.0f, shooterThing);
    }
    if (shooterThing->type == SITH_THING_PLAYER && !(((SithWeaponParams *)&targetThing->flags2U)->damageClassU.damageClass & 0x838)) {
        sithAIAwareness_CreateEvent(shooterThing->inSector.sectorIndex, &shooterThing->pos, 3, 1.5f, shooterThing);
    }
    return sithWeapon_WeaponFireProjectile(shooterThing, targetThing, fireArg2, F5_PTR(void, fireArg3), weaponId, fireArg5, fireArg6F, fireArg7, fireArg8F);
}

/* --- member 19: sithWeapon_GetMountWait --- */

float sithWeapon_GetMountWait(void)

{
  return actor_deadline_a_f;
}

/* --- member 20: sithWeapon_GetWeaponCollideSize --- */

f32 sithWeapon_GetWeaponCollideSize(u32 sel_idx) {
    switch (sel_idx) {
        case SITHWEAPON_COMTOKAREV:
        case SITHWEAPON_COMMAUSER:
        case SITHWEAPON_COMSIMONOV:
        case SITHWEAPON_COMSUBMACHINE:
            return 0.02f;
        case SITHWEAPON_COMSHOTGUN:
            return 0.065f;
        default:
            return 0.0f;
    }
}

/* --- member 21: sithWeapon_GetWeaponMaxAimDistance --- */


f32 sithWeapon_GetWeaponMaxAimDistance(u32 idx) {
    if (idx < 0xB) {
        return sith_weapon_weapon_max_float_table[idx];
    }
    if (idx >= 0x13) {
        if (idx < 0x19) {
            return sith_weapon_weapon_max_float_table[idx];
        }
    }
    return (idx != 0x32) ? 0.0f : 4.0f;
}

/* --- member 22: sithWeapon_HasWeaponSelected --- */


s32 sithWeapon_HasWeaponSelected(SithThing *pThing) {
    if (pThing->type == SITH_THING_PLAYER && pThing->curWeaponID > 0 && pThing->curWeaponID < 0xB) {
        return 1;
    }
    if (pThing->type == SITH_THING_ACTOR) {
        if (pThing->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE)) {
            return 0;
        }
        if (pThing->curWeaponID >= 0x14) {
            if (pThing->curWeaponID < 0x19) {
                return 1;
            }
        }
    }
    return 0;
}

/* --- member 23: sithWeapon_IsAiming --- */


s32 sithWeapon_IsAiming(SithThing *pThing) {
    if (pThing->type == SITH_THING_PLAYER) {
        return weapon_aim_input_gate_flag;
    }
    if (pThing->type == SITH_THING_ACTOR) {
        if (pThing->curWeaponID < 0x14) {
            return 0;
        }
        if (pThing->curWeaponID < 0x19) {
            if (sithPuppet_IsModeOnTrack(pThing, SITHPUPPETSUBMODE_AIMWEAPON)) {
                return 1;
            }
        }
    }
    return 0;
}

/* --- member 24: sithWeapon_IsLocalPlayerUnableToUseWeapon --- */


s32 sithWeapon_IsLocalPlayerUnableToUseWeapon(void) {
    SithThing *actor = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);

    if (F5_PTR(SithPuppetSubSlot, actor->pSubE0)->event_slot_id_word == 0x19) {
        return 1;
    }
    switch (actor->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_STILL:
        case SITHPLAYERMOVE_WALKING:
        case SITHPLAYERMOVE_RUNNING:
        case SITHPLAYERMOVE_SWIMIDLE:
        case SITHPLAYERMOVE_RAFT_STILL:
        case SITHPLAYERMOVE_WALK2STAND:
        case SITHPLAYERMOVE_STAND2WALK:
        case SITHPLAYERMOVE_RUN2STAND:
        case SITHPLAYERMOVE_STAND2RUN:
        case SITHPLAYERMOVE_WALK2RUN:
        case SITHPLAYERMOVE_RUN2WALK:
            return 0;
        default:
            return 1;
    }
}
/* --- member 25: sithWeapon_IsMountingWeapon --- */


s32 sithWeapon_IsMountingWeapon(SithThing *ovlTimedObjPtr) {
    if ((ovlTimedObjPtr->type == SITH_THING_PLAYER && time_accum_f < actor_deadline_a_f) || ovlTimedObjPtr->selectedWeaponID != -1) {
        return 1;
    }
    if (time_accum_f < ovlTimedObjPtr->secAimWaitEndTime) {
        return 1;
    }
    if (time_accum_f < ovlTimedObjPtr->secWeaponActivationWaitEndTime) {
        return 1;
    }
    return 0;
}

/* --- member 26: sithWeapon_InitalizeActor --- */

void sithWeapon_InitalizeActor(SithThing *actorObjPtr) {
    f32 z = 0.0f;
    actorObjPtr->selectedWeaponID = -1;
    actorObjPtr->curWeaponID = SITHWEAPON_NO_WEAPON;
    actorObjPtr->deselectedWeaponID = -1;
    actorObjPtr->weaponSwapRefNum = -1;
    actorObjPtr->secAimWaitEndTime = z;
    actorObjPtr->secWeaponActivationWaitTime = z;
    actorObjPtr->weaponVecZ = z;
    actorObjPtr->weaponVecY = z;
    actorObjPtr->weaponVecX = z;
    actorObjPtr->secWeaponActivationStartTime = -1.0f;
    actorObjPtr->secTimeLastRapidFired = -1.0f;
    actorObjPtr->secWeaponActivationWaitEndTime = -1.0f;
    if (actorObjPtr->type == SITH_THING_PLAYER) {
        sithWeapon_playerBackHolsterSwapRefNum = -1;
        sithWeapon_playerPistolHolsterSwapRefNum = -1;
        sithWeapon_playerWhipHolsterSwapRefNum = -1;
        obj_state171_w = -1;
        actor_deadline_b_f = z;
        actor_deadline_a_f = z;
        weapon_aim_input_gate_flag = 0;
        weapon_update_input_gate_flag = 0;
    }
}

/* --- member 27: sithWeapon_ResetHolsterModel --- */


void sithWeapon_ResetHolsterModel(s32 thingPtrWord, u32 slotKindIndex) {
    s8 v;
    switch (slotKindIndex) {
        case SITHWEAPON_HOLSTER_WHIP:
            v = sithWeapon_playerWhipHolsterSwapRefNum;
            if (v != -1) {
                sithThing_RemoveSwapEntry(thingPtrWord, v);
            }
            break;
        case SITHWEAPON_HOLSTER_PISTOL:
            v = sithWeapon_playerPistolHolsterSwapRefNum;
            if (v != -1) {
                sithThing_RemoveSwapEntry(thingPtrWord, v);
            }
            break;
        case SITHWEAPON_HOLSTER_BACK:
            v = sithWeapon_playerBackHolsterSwapRefNum;
            if (v != -1) {
                sithThing_RemoveSwapEntry(thingPtrWord, v);
            }
            break;
    }
}

/* --- member 28: sithWeapon_ResetWeaponModel --- */

void sithWeapon_ResetWeaponModel(SithThing *rec)
{
  sithThing_RemoveSwapEntry(rec, (s32)rec->weaponSwapRefNum);
}

/* --- member 29: sithWeapon_SetAimWait --- */

void sithWeapon_SetAimWait(SithThing *obj, f32 delta_f)
{
  obj->secAimWaitEndTime = time_accum_f + delta_f;
}

/* --- member 30: sithWeapon_SetFireWait --- */
void sithWeapon_SetFireWait(SithThing *pThing, f32 durationSecFloat) {
    SithWeaponTimers *wt = (SithWeaponTimers *)&pThing->secWeaponActivationStartTime;
    if (durationSecFloat == (-1.0f)) {
        wt->activationWaitEnd = (f32)(-1.0f);
        wt->activationWaitTime = 0.0f;
        return;
    }
    wt->activationWaitTime = durationSecFloat;
    wt->activationWaitEnd = (f32)(time_accum_f + durationSecFloat);
}

/* --- member 31: sithWeapon_SetMountWait --- */

void sithWeapon_SetMountWait(f32 dt)
{
  actor_deadline_a_f = time_accum_f + dt;
}

/* --- member 32: sithWeapon_SetWeaponModel --- */

void sithWeapon_SetWeaponModel(SithThing *entity, s32 slot_desc_idx)
{
  u32 index_arg;
  u8 stored_flag;
  WorldMeshMgr *meshMgr;
  s16 meshIdx;

  index_arg = sithModel_GetMeshIndex(entity, 8);
  meshMgr = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
  meshIdx = ((SithInventoryType *)slot_desc_res_ptr)[slot_desc_idx].mesh_idx;
  stored_flag = sithThing_AddSwapEntry(entity, index_arg,
                             meshMgr->base + F5_PTR(u16, meshMgr->indices)[meshIdx], 0);
  entity->weaponSwapRefNum = (s8)stored_flag;
}

/* --- member 33: sithWeapon_SaveDeselectedWeapon --- */

void sithWeapon_SaveDeselectedWeapon(SithThing *rec)
{
  SithInventoryType *slotDesc;

  if ((rec->curWeaponID != SITHWEAPON_NO_WEAPON) &&
     (slotDesc = (SithInventoryType *)sithInventory_GetType((s32)rec->curWeaponID), (slotDesc->flags & 4) != 0)) {
    rec->selectedWeaponID = 0;
    rec->deselectedWeaponID = rec->curWeaponID;
  }
}

/* --- member 34: sithWeapon_DestroyWeapon --- */


void sithWeapon_DestroyWeapon(SithThing *weaponThing) {
    s32 explosionTemplate;
    SithThing *explosionThing;
    s32 materialIdx;

    if ((weaponThing->flags2U.flags2 & SITH_WF_EXPLODE) && ((SithWeaponParams *)&weaponThing->flags2U)->explodeTemplateIdx != 0) {
        explosionTemplate = sithTemplate_CacheLoadByIndex(((SithWeaponParams *)&weaponThing->flags2U)->explodeTemplateIdx - 1);
        if ((weaponThing->attachFlags & SITH_ATTACH_SURFACE) && ((WorldCtx *)world_ptr)->count_u16 > weaponThing->surfIdxU.surfIdx) {
            materialIdx = sithSurface_getDefaultMaterialIndex(((s32)F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces) + weaponThing->surfIdxU.surfIdx * 8);
        } else {
            materialIdx = 0x7FF;
        }
        explosionThing = sithWeapon_CreateWeaponExplosion(weaponThing, explosionTemplate, 0, 0);
        if (explosionThing != 0 && (explosionThing->flags2U.explosionFlags & 0x400)) {
            if (materialIdx != 0x7FF) {
                explosionThing->slotId = (s16)materialIdx;
            }
        }
    } else {
        sithThing_DestroyThing(weaponThing);
    }
}
/* --- member 35: sithWeapon_GetAimOrient --- */

s32 sithWeapon_GetAimOrient(rdMatrix34 *outMatrix, SithThing *actorStateObj, void *srcMatrixBytes, f32 *originPosVec, f32 autoAimFovX, f32 autoAimFovZ) {
    SithVec3Padded target;
    SithVec3Padded diff;
    s8 state;
    SithThing *lock;
    f32 h;

    c_memcpy(outMatrix, srcMatrixBytes, 0x30);
    outMatrix->dvec.x = originPosVec[0];
    outMatrix->dvec.y = originPosVec[1];
    outMatrix->dvec.z = originPosVec[2];
    state = actorStateObj->curWeaponID;
    if (state >= 3 && state <= 0xA && state != 7) {
        lock = (SithThing *)target_sticky_lock_pp;
        if (lock == 0) {
            lock = (SithThing *)sithPlayerControls_pStickyTargetThing;
        }
        if (lock != 0 && !(lock->flags2U.flags2 & SITH_AF_NOTARGET)) {
            h = lock->eyeOffset.z;
            target.x = lock->pos.x;
            target.y = lock->pos.y;
            target.z = lock->pos.z;
            if (lock->flags2U.flags2 & SITH_AF_HUMAN) {
                h *= 0.25f;
            } else if (state == 8 || state == 9) {
                h *= 0.5f;
            }
            target.z += h;
            diff.x = target.x - originPosVec[0];
            diff.y = target.y - originPosVec[1];
            diff.z = target.z - originPosVec[2];
            if (vec3_length(&diff) > 0.0f) {
                matrix_build_from_origin_target(outMatrix, originPosVec, &target, 0.0f);
                return 1;
            }
        }
    }
    return 0;
}
