/* MATCHING TIER-1 GROUP TU (25 fns): sithThing_UpdateMove + sithThing_SetSector + sithThing_UpdateThingPhysicsMove + sithThing_AttachThingToSurface + sithThing_AttachThingToClimbSurface + sithThing_AttachThingToThingFace + sithThing_AttachThingToThing + sithThing_DetachThing + sithThing_EnterWater + sithThing_ExitWater + sithThing_ScaleCombatDamage + sithThing_BuildLedgeOrientationBasis + sithThing_DetachAttachedThings + sithThing_EnterSector + sithThing_DestroyThing + sithThing_ExitSector + sithThing_Update + sithThing_DamageThing + sithThing_LinkAttachedChild + sithThing_SetAttachedJoint + sithThing_PlayCogDamageSound + sithThing_DestroyDyingThing + sithThing_GetThingParent + sithModel_GetMeshIndex + sithModel_FindMeshEntryByKey
   union 0x4106c6e0..0x4106faf0 (13328 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "sith_world_types.h"
#include "types.h"

/* --- member 0 (head): sithThing_UpdateMove --- */


extern u32 world_ptr;
extern f32 sithTime_deltaMsecFloat;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern f32 frame_dt;

extern void sithThing_RemoveThing(SithThing *);
extern void entry_ptr_slot_claim_register(void *, SithThing *);
extern void sithThing_DestroyDyingThing();
extern void sithCog_UpdateThingTimer(SithThing *);
extern void sithExplosion_Update(SithThing *);
extern void sithAIMove_Update(SithThing *);
extern void sithFX_UpdateAttachedEffect(SithThing *);
extern void sithActor_Update(SithThing *, u32);
extern void sithFX_UpdateSpriteTintPulse(SithThing *);
extern void sithWeapon_Update(SithThing *);
extern void sithPhysics_UpdateThing(SithThing *, f32);
extern void sithPathMove_Update(SithThing *);
extern void sithThing_UpdateThingPhysicsMove();
extern s32 anim_channel_any_slot_flagged(s32);
extern void sithPuppet_UpdatePuppet(SithThing *);
extern void sithThing_BindMeshSwapEntries(SithThing *);

extern void sithCog_SectorSendMessageEx();
extern void sithThing_DetachThing();
extern void sithThing_EnterWater(void *pThing, u8 bNoSplash);
extern void sithThing_ExitWater(s8 *pThing, u8 bNoSplash);
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern f32 sithThing_jeepPosOffset;
extern f32 sithThing_raftPosOffset;
extern f32 math_scalar_util_2(void *, void *);
extern f32 sithCollision_MoveThing(void *, void *, f32, u32);
extern u32 sithCollision_FindSectorAtThing(s32, void *, void *, f32);
extern void *sithCollision_FindSectorInRadiusByTrace(s32, void *, void *, f32);
extern void sithPhysics_FindFloor(void *, s32);
extern void active_chain_node_record_table_build(void *);
extern void sithThing_SetPos(void *, void *);
extern void math_scalar_util_5(void *, void *, void *);
extern void sithThing_UpdateQuetzUserBlock(void *);
extern f32 vec3_normalize();
extern s32 input_held_buttons(s32 pad);
extern void track_idx_stream_acquire_gate(s32 arg0, f32 arg1);
extern void sithAI_EmitEvent(SithAIControlBlock *arg0, s32 arg1, Surface *arg2);
extern f32 sithActor_DamageActor(void *, void *, f32, s32);
extern void sithActor_KillActor();
extern u32 sithCog_ThingSendMessageEx();
extern void sithCog_SurfaceSendMessageEx();
extern void sithPhysics_ResetThingMovement();
extern void sithPlayerControls_PuppetCallback();
extern s8 sithPuppet_PlayMode(void *, s32, s32, f32);
extern s32 sithPuppet_PlayForceMoveMode(void *, s32, void *, f32);
extern void sithPuppet_ClearMode(SithThing *arg0, s32 arg1, f32 arg2);
extern void sithThing_DestroyThing();
extern void sithThing_PlayCogDamageSound();
extern void sithWeapon_DamageWeapon(void *, void *, f32);
extern void sithFX_CreateRaftRipple(SithThing *arg0, s32 arg1);
extern void sithFX_CreateWaterRipple(SithThing *arg0);
extern void sithVehicleControls_PuppetCallback(void);
extern s32 sithSoundClass_PlayModeFirst();
extern s32 sithSoundClass_PlayModeRandom();
extern rdVector3 def_plane_nrm_x;
extern s32 level_res_handles_ptr_value;
extern u8 sithPuppet_bPlayerLeapForward;
extern f32 sithPlayerControls_stickTiltMag;
extern void sithThing_BuildLedgeOrientationBasis();
extern void sithThing_LinkAttachedChild();
extern void mat3_transform_vec();
extern u32 sithWhip_GetWhipSwingThing(void);
extern u32 sithWhip_GetWhipClimbThing(void);
extern void sithWhip_Reset(void);
extern void sithWeapon_SendMessageAim(SithThing *, u8);
extern void mem_zero_dcache(s8 *, s32);
extern s32 sithCog_SendMessageEx(s32, s32, s32, u16, s32, s32, s32, s32, s32, s32, s32);
extern void sithPuppet_SetArmedMode();
extern F5_PTR_CELL(s8) player_ctrl_ptr;
extern void sithPhysics_SetThingLook(s8 *, f32 *, f32);
extern u8 g_engine_game_state;
extern f32 sith_thing_scale_combat_float_table_first[];
extern f32 sith_thing_scale_combat_float_table[];
extern f32 sith_ai_util_ai_float_table[];
extern s32 sithInventory_GetCurrentWeapon(SithThing *);
extern f32 sithWeapon_GetWeaponMaxAimDistance(s32);
extern f32 vec3_length(void *);
extern s32 rand_next(void);
extern void sithCamera_SetLookTarget(SithVec3Padded *, s32);
extern void puppet_advance_tracks_and_build_joint_matrices(void *, void *);
extern void sithPlayer_Update(F5_PTR_CELL(SithThing) *);
extern f32 sithActor_DamageRaftActor(s8 *arg0, s32 arg1, f32 arg2, s32 arg3);
extern u32 sithModel_FindMeshEntryByKey();
extern void sithSoundMixer_PlaySoundThing(s32, void *, f32, f32, f32, s32);
extern void sithWeapon_DestroyWeapon(s8 *arg0);
extern void sithActor_DestroyCorpse(s8 *arg0);
extern void sithActor_DestroyActor(s8 *arg0);
extern void set_thing_life3000_if_seq_matches_else_destroy(s8 *arg0);

void sithThing_UpdateMove(SithThing *actor) {
    if (actor->flagsU.flags & SITH_TF_DESTROYED) {
        sithThing_RemoveThing(actor);
    } else {
        if (actor->size_backoff_q12 != 0) {
            actor->collide_size_q12 += (actor->size_backoff_q12 < 3) ? actor->size_backoff_q12 : 2;
            actor->size_backoff_q12 = (actor->size_backoff_q12 < 3) ? 0 : (actor->size_backoff_q12 - 2);
        }
        if (actor->flagsU.flags & SITH_TF_DISABLED) {
            return;
        }
        if (actor->flagsU.flags & SITH_TF_EMITLIGHT) {
            if (!(actor->flagsU.flags & SITH_TF_LIGHT_REGISTERED)) {
                entry_ptr_slot_claim_register(F5_PTR(void, ((WorldCtx *)world_ptr)->glow_sub), actor);
            }
        }
        if (actor->flagsU.flags & SITH_TF_NOWEAPONCOLLIDE) {
            return;
        }
        if (actor->msecLifeLeft > 0) {
            actor->msecLifeLeft -= (s32)sithTime_deltaMsecFloat;
            if (actor->msecLifeLeft <= 0) {
                sithThing_DestroyDyingThing(actor);
            }
        }
        if (actor->type == SITH_THING_GHOST && (!(actor->motionFlags & 0x37) || (actor->motionFlags & 0x80))) {
            return;
        }
        if ((actor->flagsU.flags & (SITH_TF_MOUNTABLE | SITH_TF_COGLINKED)) == SITH_TF_MOUNTABLE && actor->pAnimTable == 0) {
            if (actor->state_5 != SITH_MT_PATH || !(actor->motionFlags & 0x37) || (actor->motionFlags & 0x80)) {
                return;
            }
        }
        if (actor->flagsU.flags & (SITH_TF_PULSESET | SITH_TF_TIMERSET)) {
            sithCog_UpdateThingTimer(actor);
        }
        switch (actor->controlType) {
            case SITH_CT_EXPLOSION:
                sithExplosion_Update(actor);
                break;
            case SITH_CT_AI:
                sithAIMove_Update(actor);
                break;
            case SITH_CT_PARTICLE:
                sithFX_UpdateAttachedEffect(actor);
                break;
        }
        switch (actor->type) {
            case SITH_THING_ACTOR:
            case SITH_THING_PLAYER:
                if (F5_PTR(SithThing, actor->parent) != 0 && F5_PTR(SithThing, actor->parent)->type == SITH_THING_PLAYER) {
                    actor->alpha = F5_PTR(SithThing, actor->parent)->alpha;
                }
                sithActor_Update(actor, (u32)sithTime_deltaMsecFloat);
                break;
            case SITH_THING_SPRITE:
                sithFX_UpdateSpriteTintPulse(actor);
                break;
            case SITH_THING_WEAPON:
                sithWeapon_Update(actor);
                break;
        }
        if (actor->state_5 == SITH_MT_PHYSICS) {
            if (actor->flags_u8 == 0) {
                if (actor->type == SITH_THING_PLAYER && actor != F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing)) {
                    actor->flags3U.flags3 |= SITH_PF_SKIP_DRAG_ONCE;
                }
                sithPhysics_UpdateThing(actor, frame_dt);
            }
        } else if (actor->state_5 == SITH_MT_PATH) {
            if ((actor->motionFlags & 0x37) && !(actor->motionFlags & 0x80)) {
                sithPathMove_Update(actor);
            }
        }
        if (actor->flags_u8 == 0) {
            sithThing_UpdateThingPhysicsMove(actor);
        }
        if (actor->pAnimTable != 0 && (actor->render_group != 0 || ((actor->flags_u8_field_e & 1) && anim_channel_any_slot_flagged(actor->puppetEntriesU.stop_key_s32) != 0))) {
            sithPuppet_UpdatePuppet(actor);
        }
        if (actor->flags_u8_field_e & 2) {
            sithThing_BindMeshSwapEntries(actor);
        }
    }
}
/* --- member 1: sithThing_SetSector --- */


void sithThing_SetSector(SithThing *pThing, SithSectorRec *pSector, u8 bNotify)
{
  u32 savedNotifyWord;
  u16 thingFlagBits;
  SithSectorRec *pOldSector;
  SithSectorRec *pCurSector;
  SithThing *pPrevThingInSectorA;
  SithThing *pNewSectorFirstThing;
  SithThing *pPrevThingInSectorB;
  SithVec3Padded pos;
  pOldSector = F5_PTR(SithSectorRec, pThing->inSector.pInSector);
  savedNotifyWord = bNotify;
  if (pOldSector != NULL)
  {
    if (pOldSector != pSector)
    {
      if (pOldSector->flags & SITH_SECTOR_COGLINKED)
      {
        pos.x = pThing->pos.x;
        pos.y = pThing->pos.y;
        pos.z = pThing->pos.z;
        if (!(pThing->flagsU.flags & SITH_TF_DISABLED))
        {
          sithCog_SectorSendMessageEx(pOldSector, pThing, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
        }
      }
      if (F5_PTR(SithThing, pThing->pPrevThingInSector) == NULL)
      {
        F5_PTR(SithSectorRec, pThing->inSector.pInSector)->pFirstThingInSector = (u32)F5_PTR(SithThing, pThing->pNextThingInSector);
        pPrevThingInSectorA = F5_PTR(SithThing, pThing->pNextThingInSector);
        if (pPrevThingInSectorA != NULL)
        {
          pPrevThingInSectorA->pPrevThingInSector = NULL;
          goto clear_sector;
        }
        F5_PTR_STORE(&pThing->inSector.pInSector, SithSectorRec, NULL);
      }
      else
      {
        F5_PTR(SithThing, pThing->pPrevThingInSector)->pNextThingInSector = (u32)F5_PTR(SithThing, pThing->pNextThingInSector);
        pPrevThingInSectorB = F5_PTR(SithThing, pThing->pNextThingInSector);
        if (pPrevThingInSectorB != NULL)
        {
          pPrevThingInSectorB->pPrevThingInSector = (u32)F5_PTR(SithThing, pThing->pPrevThingInSector);
        }
        clear_sector:
        F5_PTR_STORE(&pThing->inSector.pInSector, SithSectorRec, NULL);
      }
      pThing->pPrevThingInSector = NULL;
      pThing->pNextThingInSector = NULL;
      goto link_new_sector;
    }
  }
  else
  {
    link_new_sector:
    pNewSectorFirstThing = F5_PTR(SithThing, pSector->pFirstThingInSector);

    pThing->pNextThingInSector = (u32)pNewSectorFirstThing;
    if (pNewSectorFirstThing != NULL)
    {
      pNewSectorFirstThing->pPrevThingInSector = (u32)pThing;
    }
    pThing->pPrevThingInSector = NULL;
    pSector->pFirstThingInSector = (u32)pThing;
    F5_PTR_STORE(&pThing->inSector.pInSector, SithSectorRec, pSector);
    if (pSector->flags & SITH_SECTOR_UNDERWATER)
    {
      if (pThing->state_5 == SITH_MT_PHYSICS)
      {
        thingFlagBits = pThing->attachFlags;
        if ((thingFlagBits != 0) && (!(thingFlagBits & 8)))
        {
          sithThing_DetachThing(pThing);
        }
      }
      if (!(pThing->flagsU.flags & SITH_TF_SUBMERGED))
      {
        sithThing_EnterWater(pThing, savedNotifyWord);
      }
    }
    else
      if (pThing->flagsU.flags & SITH_TF_SUBMERGED)
    {
      sithThing_ExitWater(pThing, savedNotifyWord);
    }
    if ((savedNotifyWord == 0) && ((pCurSector = F5_PTR(SithSectorRec, pThing->inSector.pInSector), (pCurSector->flags & SITH_SECTOR_COGLINKED) != 0)))
    {
      if (!(pThing->flagsU.flags & SITH_TF_DISABLED))
      {
        sithCog_SectorSendMessageEx(pCurSector, pThing, SITHCOG_MSG_ENTERED, 0, 0, 0, 0);
      }
    }
  }
}

/* --- member 2: sithThing_UpdateThingPhysicsMove --- */


void sithThing_UpdateThingPhysicsMove(u8 *obj_ptr) {
    SithVec3Padded v_head1;
    SithVec3Padded v_trace;
    SithVec3Padded v_pull;
    SithVec3Padded v_push;
    SithVec3Padded v_offs;
    SithVec3Padded v_probe;
    u32 mode_bits;
    SithPhysicsInfo *b;

    mode_bits = 0;
    b = (SithPhysicsInfo *)&((SithThing *)obj_ptr)->flags3U;
    if ((((SithThing *)obj_ptr)->attachFlags & SITH_ATTACH_NOMOVE) != 0) {
        return;
    }

    if (((SithThing *)obj_ptr)->state_5 == SITH_MT_PHYSICS) {
        ((SithThing *)obj_ptr)->moveDir.x = b->disp.x;
        ((SithThing *)obj_ptr)->moveDir.y = b->disp.y;
        *(s32 *)&((SithThing *)obj_ptr)->distance_moved = 0;
        ((SithThing *)obj_ptr)->moveDir.z = b->disp.z;
    } else {
        mode_bits = 4;
        ((SithThing *)obj_ptr)->moveDir.x = ((SithThing *)obj_ptr)->moveDir.y = ((SithThing *)obj_ptr)->moveDir.z = 0.0f;
    }

    if (((SithThing *)obj_ptr)->moveDir.x != 0.0f ||
        ((SithThing *)obj_ptr)->moveDir.y != 0.0f ||
        ((SithThing *)obj_ptr)->moveDir.z != 0.0f) {
        f32 trace_result = math_scalar_util_2(&v_trace, &((SithThing *)obj_ptr)->moveDir);
        f32 flt_res;
        if (((SithThing *)obj_ptr)->type == SITH_THING_PLAYER) {
            mode_bits |= 0x200;
        }
        if ((((SithThing *)obj_ptr)->flags3U.flags3 & SITH_PF_JEEP) != 0 &&
            ((SithThing *)obj_ptr)->moveStatusU.moveStatus != 'S' && ((SithThing *)obj_ptr)->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_IMPACT) {
            s32 new_sect;
            f32 neg_d;
            SithThing *node_walk;
            v_head1.x = ((SithThing *)obj_ptr)->orient.rvec.z;
            v_head1.y = ((SithThing *)obj_ptr)->orient.lvec.z;
            v_head1.z = ((SithThing *)obj_ptr)->orient.uvec.z;
            v_pull.x = ((SithThing *)obj_ptr)->pos.x + v_head1.x * sithThing_jeepPosOffset;
            v_pull.y = ((SithThing *)obj_ptr)->pos.y + v_head1.y * sithThing_jeepPosOffset;
            v_pull.z = ((SithThing *)obj_ptr)->pos.z + v_head1.z * sithThing_jeepPosOffset;
            new_sect = sithCollision_FindSectorAtThing(((SithThing *)obj_ptr)->inSector.sectorIndex, &((SithThing *)obj_ptr)->pos, &v_pull, 0.0f);
            ((SithThing *)obj_ptr)->pos.x = v_pull.x;
            ((SithThing *)obj_ptr)->pos.y = v_pull.y;
            ((SithThing *)obj_ptr)->pos.z = v_pull.z;
            if (new_sect != ((SithThing *)obj_ptr)->inSector.sectorIndex) {
                sithThing_SetSector(obj_ptr, F5_PTR(SithSectorRec, new_sect), 0);
            }
            flt_res = sithCollision_MoveThing(obj_ptr, &v_trace, trace_result, mode_bits);
            neg_d = -sithThing_jeepPosOffset;
            v_pull.x = ((SithThing *)obj_ptr)->pos.x + v_head1.x * neg_d;
            v_pull.y = ((SithThing *)obj_ptr)->pos.y + v_head1.y * neg_d;
            v_pull.z = ((SithThing *)obj_ptr)->pos.z + v_head1.z * neg_d;
            new_sect = sithCollision_FindSectorAtThing(((SithThing *)obj_ptr)->inSector.sectorIndex, &((SithThing *)obj_ptr)->pos, &v_pull, 0.0f);
            ((SithThing *)obj_ptr)->pos.x = v_pull.x;
            ((SithThing *)obj_ptr)->pos.y = v_pull.y;
            ((SithThing *)obj_ptr)->pos.z = v_pull.z;
            if (new_sect != ((SithThing *)obj_ptr)->inSector.sectorIndex) {
                sithThing_SetSector(obj_ptr, F5_PTR(SithSectorRec, new_sect), 0);
            }
            sithPhysics_FindFloor(obj_ptr, 0);
            node_walk = F5_PTR_LOAD(&((SithThing *)obj_ptr)->pAttachedThing, SithThing);
            while (node_walk != 0) {
                if ((node_walk->attachFlags & SITH_ATTACH_NOMOVE) != 0) {
                    f32 sc = F5_INV_FX8_F;
                    v_push.x = (f32)node_walk->attachOffX * sc;
                    v_push.y = (f32)node_walk->attachOffY * sc;
                    v_push.z = (f32)node_walk->attachOffZ * sc;
                    math_scalar_util_5(&((SithThing *)obj_ptr)->orient, &v_push, &node_walk->pos);
                    node_walk->pos.x += ((SithThing *)obj_ptr)->pos.x;
                    node_walk->pos.y += ((SithThing *)obj_ptr)->pos.y;
                    node_walk->pos.z += ((SithThing *)obj_ptr)->pos.z;
                    if (node_walk->inSector.sectorIndex != *(s32 *)&((SithThing *)obj_ptr)->inSector.sectorIndex) {
                        sithThing_SetSector(node_walk, F5_PTR(void, ((SithThing *)obj_ptr)->inSector.pInSector), 0);
                    }
                }
                node_walk = F5_PTR(SithThing, node_walk->pNextAttachedThing);
            }
        } else {
            if ((((SithThing *)obj_ptr)->flags3U.flags3 & SITH_PF_RAFT) != 0) {
                s32 new_sect;
                f32 neg_d;
                if ((((SithThing *)obj_ptr)->attachFlags & SITH_ATTACH_SURFACE) != 0) {
                    s16 *wp_nrm = F5_PTR(s16, (F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[F5_PTR(SithThing, obj_ptr)->surfIdxU.surfIdx * 4 + 2] & 0x3FFF) * 6 + (s32)((u32)F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals));
                    v_offs.x = (f32)wp_nrm[0] * 6.1035156e-05f;
                    v_offs.y = (f32)wp_nrm[1] * 6.1035156e-05f;
                    v_offs.z = (f32)wp_nrm[2] * 6.1035156e-05f;
                } else {
                    v_offs.x = ((SithThing *)obj_ptr)->orient.rvec.z;
                    v_offs.y = ((SithThing *)obj_ptr)->orient.lvec.z;
                    v_offs.z = ((SithThing *)obj_ptr)->orient.uvec.z;
                }
                v_push.x = ((SithThing *)obj_ptr)->pos.x + v_offs.x * sithThing_raftPosOffset;
                v_push.y = ((SithThing *)obj_ptr)->pos.y + v_offs.y * sithThing_raftPosOffset;
                v_push.z = ((SithThing *)obj_ptr)->pos.z + v_offs.z * sithThing_raftPosOffset;
                new_sect = sithCollision_FindSectorAtThing(((SithThing *)obj_ptr)->inSector.sectorIndex, &((SithThing *)obj_ptr)->pos, &v_push, 0.0f);
                ((SithThing *)obj_ptr)->pos.x = v_push.x;
                ((SithThing *)obj_ptr)->pos.y = v_push.y;
                ((SithThing *)obj_ptr)->pos.z = v_push.z;
                if (new_sect != ((SithThing *)obj_ptr)->inSector.sectorIndex) {
                    sithThing_SetSector(obj_ptr, F5_PTR(SithSectorRec, new_sect), 0);
                }
                flt_res = sithCollision_MoveThing(obj_ptr, &v_trace, trace_result, mode_bits);
                neg_d = -sithThing_raftPosOffset;
                v_push.x = ((SithThing *)obj_ptr)->pos.x + v_offs.x * neg_d;
                v_push.y = ((SithThing *)obj_ptr)->pos.y + v_offs.y * neg_d;
                v_push.z = ((SithThing *)obj_ptr)->pos.z + v_offs.z * neg_d;
                new_sect = sithCollision_FindSectorInRadiusByTrace(((SithThing *)obj_ptr)->inSector.sectorIndex, &((SithThing *)obj_ptr)->pos, &v_push, 0.0f);
                ((SithThing *)obj_ptr)->pos.x = v_push.x;
                ((SithThing *)obj_ptr)->pos.y = v_push.y;
                ((SithThing *)obj_ptr)->pos.z = v_push.z;
                if (new_sect != ((SithThing *)obj_ptr)->inSector.sectorIndex) {
                    sithThing_SetSector(obj_ptr, F5_PTR(SithSectorRec, new_sect), 0);
                }
                sithPhysics_FindFloor(obj_ptr, 0);
            } else {
                SithThing *n34 = F5_PTR_LOAD(&((SithThing *)obj_ptr)->pAttachedThing, SithThing);
                if (n34 != 0 && (n34->attachFlags & SITH_ATTACH_TAIL) != 0) {
                    SithQuetzUserBlock *n_f8;
                    f32 push_dist;
                    active_chain_node_record_table_build(obj_ptr);
                    v_offs.x = ((SithThing *)obj_ptr)->orient.rvec.z;
                    v_offs.y = ((SithThing *)obj_ptr)->orient.lvec.z;
                    v_offs.z = ((SithThing *)obj_ptr)->orient.uvec.z;
                    n_f8 = (SithQuetzUserBlock *)F5_PTR_LOAD(&((SithThing *)obj_ptr)->pUserBlock, u8);
                    push_dist = 0.18f;
                    n_f8->bPosFudged = 1;
                    n_f8->pushDist = push_dist;
                    v_probe.x = ((SithThing *)obj_ptr)->pos.x + v_offs.x * push_dist;
                    v_probe.y = ((SithThing *)obj_ptr)->pos.y + v_offs.y * push_dist;
                    v_probe.z = ((SithThing *)obj_ptr)->pos.z + v_offs.z * push_dist;
                    sithThing_SetPos(obj_ptr, &v_probe);
                    flt_res = sithCollision_MoveThing(obj_ptr, &v_trace, trace_result, mode_bits);
                    v_probe.x = ((SithThing *)obj_ptr)->pos.x + v_offs.x * -0.18f;
                    v_probe.y = ((SithThing *)obj_ptr)->pos.y + v_offs.y * -0.18f;
                    v_probe.z = ((SithThing *)obj_ptr)->pos.z + v_offs.z * -0.18f;
                    sithThing_SetPos(obj_ptr, &v_probe);
                    n_f8->bPosFudged = 0;
                    sithPhysics_FindFloor(obj_ptr, 0);
                } else {
                    flt_res = sithCollision_MoveThing(obj_ptr, &v_trace, trace_result, mode_bits);
                }
            }
        }
        ((SithThing *)obj_ptr)->distance_moved = flt_res;
    } else {
        if (((SithThing *)obj_ptr)->state_5 == SITH_MT_PHYSICS && (((SithThing *)obj_ptr)->attachFlags & (SITH_ATTACH_THINGFACE | SITH_ATTACH_THING)) != 0) {
            u32 idx = ((SithThing *)obj_ptr)->surfIdxU.surfIdx_h & 0xFFF;
            s32 b14 = ((WorldCtx *)world_ptr)->things;
            SithThing *w = (SithThing *)(idx * 0x1FC + b14);
            if (w->state_5 == SITH_MT_PATH && (w->motionFlags & 1) != 0 && ((SithThing *)obj_ptr)->moveStatusU.moveStatus != SITHPLAYERMOVE_HANGING) {
                sithPhysics_FindFloor(obj_ptr, 0);
            }
        }
    }

    {
        SithThing *n34 = F5_PTR_LOAD(&((SithThing *)obj_ptr)->pAttachedThing, SithThing);
        if (n34 != 0 && (n34->attachFlags & SITH_ATTACH_TAIL) != 0) {
            sithThing_UpdateQuetzUserBlock(obj_ptr);
        }
    }
}
/* --- member 3: sithThing_AttachThingToSurface --- */


void sithThing_AttachThingToSurface(SithThing *actor, Surface *surf, u8 bNoImpactUpdate) {
    SithVec3Padded v_nrm1;
    SithVec3Padded v_nrm2;
    SithVec3Padded v_fwd;
    SithVec3Padded v_right;
    SithVec3Padded v_fwd_xy;
    SithVec3Padded v_nrm_xy;
    s32 is_new;
    f32 impact;

    is_new = 1;
    sithPuppet_bPlayerLeapForward = 0;
#ifdef PC_PORT
    /* sithSurface_GetSurfaceByPackedID can return NULL on miss; on N64 reading surf->flags
     * silently reads RDRAM physical 0, whereas on x86-64 it SIGSEGVs. */
    if (surf == NULL) {
        return;
    }
#endif

    if (actor->attachFlags != 0) {
        if ((actor->attachFlags & SITH_ATTACH_SURFACE) && (&((Surface *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces), void))[actor->surfIdxU.surfIdx_s] == surf)) {
            return;
        }
        is_new = 0;
        sithThing_DetachThing(actor);
    }

    if (!(actor->flags3U.flags3_s & SITH_PF_VEHICLE_MASK)) {
        if (surf->flags & 0x200000) {
            if (((*(u32 *)&actor->type) & F5_BE_BYTES32(0xFF0000FF)) == F5_BE_BYTES32(0x0A00005E)) {
                goto done_dmg;
            }
            if (actor->type == SITH_THING_WEAPON || actor->type == SITH_THING_ITEM) {
                sithThing_DestroyThing(actor);
            }
            if (actor->type != SITH_THING_PLAYER && actor->type != SITH_THING_ACTOR) {
                goto done_dmg;
            }
            if (actor->type == SITH_THING_ACTOR && F5_PTR(SithAIControlBlock, actor->pAIControl) != NULL && (F5_PTR(SithAIControlBlock, actor->pAIControl)->allowedSurfaceTypes & 0x200000)) {
                goto done_dmg;
            }
            if (!(actor->flags2U.flags2 & SITH_AF_INVULNERABLE)) {
                s32 dmg = 0x200;
                if (surf->flags & 0x20000) {
                    dmg = 0x40000000;
                }
                sithActor_KillActor(actor, NULL, dmg);
            }
        }
        if (surf->flags & 0x1000) {
            if (actor->type == SITH_THING_WEAPON) {
                sithThing_DestroyThing(actor);
            }
            if (actor->type != SITH_THING_PLAYER && actor->type != SITH_THING_ACTOR) {
                goto done_dmg;
            }
            if (!(actor->flags2U.flags2 & SITH_AF_INVULNERABLE)) {
                sithActor_KillActor(actor, NULL, 1);
            }
        }
    }

done_dmg:
    ((s32 *)actor)[0x61] &= ~0x100;
    actor->surfIdxU.surfIdx_s = surf - ((Surface *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces), void));
    actor->attachFlags = 1;

    if ((surf->flags & 2) && !(actor->flagsU.flags & SITH_TF_DISABLED)) {
        sithCog_SurfaceSendMessageEx(surf, actor, SITHCOG_MSG_ENTERED, 0, 0, 0, 0);
    }

    if (!bNoImpactUpdate && is_new) {
        u32 idx = surf->nrm_idx & SITH_SURF_NRM_IDX_MASK;
        v_nrm1.x = (f32)((SithWpNorm *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void))[idx].x * 6.1035156e-05f;
        v_nrm1.y = (f32)((SithWpNorm *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void))[idx].y * 6.1035156e-05f;
        v_nrm1.z = (f32)((SithWpNorm *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void))[idx].z * 6.1035156e-05f;
        impact = -(actor->physVelX * v_nrm1.x + actor->physVelY * v_nrm1.y + actor->physVelZ * v_nrm1.z);

        if (actor->type == SITH_THING_ACTOR && F5_PTR(SithAIControlBlock, actor->pAIControl) != NULL) {
            sithAI_EmitEvent(F5_PTR(SithAIControlBlock, actor->pAIControl), 0x200000, surf);
        }

        if (actor->flags3U.flags3_s & SITH_PF_RAFT) {
            if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_FALLING) {
                actor->physVelZ = 0.0f;
                sithSoundClass_PlayModeRandom(actor, SITHSOUNDCLASS_LANDWATER);
                if (sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_LAND, sithVehicleControls_PuppetCallback, 0.0f) >= 0) {
                    actor->puppet_mode_view.p_thing_sbyte = 1;
                    actor->moveStatusU.moveStatus = SITHPLAYERMOVE_LAND;
                } else {
                    actor->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_STILL;
                }
                sithFX_CreateRaftRipple(actor, 1);
                sithPuppet_ClearMode(actor, SITHPUPPETSUBMODE_FALL, 0.0f);
                sithPuppet_ClearMode(actor, SITHPUPPETSUBMODE_FALLFORWARD, 0.0f);
                return;
            }
            actor->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_STILL;
            return;
        } else if (actor->flags3U.flags3_s & SITH_PF_JEEP) {
            if (actor->physVelZ < -1.65f) {
                if (!(actor->flags2U.flags2 & SITH_AF_INVULNERABLE)) {
                    actor->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_IMPACT;
                    sithActor_KillActor(actor, actor, 1);
                }
            } else if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_AIRBORNE) {
                sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_LAND, NULL, 0.14f);
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_STILL;
                sithSoundClass_PlayModeRandom(actor, SITHSOUNDCLASS_LANDHARD);
            }
            return;
        }

        if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_FALLING || actor->attachFlags == 0) {
            if ((actor->type == SITH_THING_PLAYER) && (impact > 0.75f)) {
                track_idx_stream_acquire_gate(8, 1.0f);
            }
            if (impact >= 1.45f) {
                if (impact >= 1.65f) {
                    if ((actor->type == SITH_THING_PLAYER || actor->type == SITH_THING_ACTOR) && !(actor->flags2U.flags2 & SITH_AF_INVULNERABLE)) {
                        sithActor_KillActor(actor, actor, 1);
                    }
                } else {
                    f32 dmg = 200.0f;
                    if (impact >= 1.55f) {
                        dmg = 500.0f;
                    }
                    if (!(dmg <= 0.0f) && !(actor->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED))) {
                        if (dmg < 1.0f) {
                            dmg = 1.0f;
                        }
                        if (actor->flagsU.flags & SITH_TF_COGLINKED) {
                            dmg = (f32)sithCog_ThingSendMessageEx(actor, actor, SITHCOG_MSG_DAMAGED, (s32)dmg, 1, 0, 0);
                        }
                        if (dmg > 0.0f) {
                            switch (actor->type) {
                            case SITH_THING_ACTOR:
                            case SITH_THING_PLAYER:
                                sithActor_DamageActor(actor, actor, dmg, 1);
                                break;
                            case SITH_THING_WEAPON:
                                sithWeapon_DamageWeapon(actor, actor, dmg);
                                break;
                            case SITH_THING_COG:
                                sithThing_PlayCogDamageSound(actor, 1);
                                break;
                            }
                        }
                    }
                }
                if (actor->count_s32 != 0) {
                    sithSoundClass_PlayModeRandom(actor, SITHSOUNDCLASS_LANDHURT);
                }
            }
        }

        if (actor->count_s32 != 0) {
            s32 sflags = surf->flags;
            if (!(sflags & 0xE0DF0080)) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDHARD);
            } else if (sflags & 0x10000) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDMETAL);
            } else if (sflags & 0x20000) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDWATER);
            } else if (sflags & 0x40000) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDPUDDLE);
            } else if (sflags & 0x400000) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDSNOW);
            } else if (sflags & 0x800000) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDWOOD);
            } else if (sflags & 0x80000) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDEARTH);
            } else if (sflags & 0x20000000) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDHARDECHO);
            } else if (sflags & 0x40000000) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDWOODECHO);
            } else if (sflags < 0) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDEARTHECHO);
            } else if (sflags & 0x80) {
                sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_LANDAET);
            }
        }

        if ((actor->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING)) || actor->pAnimTable == 0 || actor->state_5 != SITH_MT_PHYSICS || actor->moveStatusU.moveStatus == SITHPLAYERMOVE_CRAWL_STILL) {
            return;
        }

        if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_FALLING || actor->v_d_z < -0.15f) {
            if (actor->moveStatusU.moveStatus != SITHPLAYERMOVE_SLIDEDOWNFORWARD && actor->moveStatusU.moveStatus != SITHPLAYERMOVE_SLIDEDOWNBACK) {
                u32 idx2 = surf->nrm_idx & SITH_SURF_NRM_IDX_MASK;
                f32 dot;
                v_nrm2.x = (f32)((SithWpNorm *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void))[idx2].x * 6.1035156e-05f;
                v_nrm2.y = (f32)((SithWpNorm *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void))[idx2].y * 6.1035156e-05f;
                v_nrm2.z = (f32)((SithWpNorm *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals), void))[idx2].z * 6.1035156e-05f;
                dot = v_nrm2.x * def_plane_nrm_x.x + v_nrm2.y * def_plane_nrm_x.y + v_nrm2.z * def_plane_nrm_x.z;
                if (dot < 0.8f && dot > 0.69f) {
                    v_fwd.x = actor->orient.rvec.y;
                    v_fwd.y = actor->orient.lvec.y;
                    v_fwd.z = actor->orient.uvec.y;
                    v_fwd_xy.x = v_fwd.x;
                    v_fwd_xy.y = v_fwd.y;
                    v_fwd_xy.z = 0.0f;
                    vec3_normalize(&v_fwd_xy);
                    v_nrm_xy.x = v_nrm2.x;
                    v_nrm_xy.y = v_nrm2.y;
                    v_nrm_xy.z = 0.0f;
                    vec3_normalize(&v_nrm_xy);
                    if (v_nrm_xy.x * v_fwd_xy.x + v_nrm_xy.y * v_fwd_xy.y + v_nrm_xy.z * v_fwd_xy.z >= 0.0f) {
                        actor->moveStatusU.moveStatus = SITHPLAYERMOVE_SLIDEDOWNFORWARD;
                    } else {
                        actor->moveStatusU.moveStatus = SITHPLAYERMOVE_SLIDEDOWNBACK;
                        v_nrm_xy.x = -v_nrm_xy.x;
                        v_nrm_xy.y = -v_nrm_xy.y;
                        v_nrm_xy.z = -v_nrm_xy.z;
                    }
                    v_fwd.x = v_nrm_xy.x;
                    v_fwd.y = v_nrm_xy.y;
                    v_fwd.z = v_nrm_xy.z;
                    v_right.x = v_nrm_xy.y * def_plane_nrm_x.z - v_nrm_xy.z * def_plane_nrm_x.y;
                    v_right.y = v_nrm_xy.z * def_plane_nrm_x.x - v_nrm_xy.x * def_plane_nrm_x.z;
                    v_right.z = v_nrm_xy.x * def_plane_nrm_x.y - v_nrm_xy.y * def_plane_nrm_x.x;
                    vec3_normalize(&v_right);
                    actor->orient.rvec.z = def_plane_nrm_x.x;
                    actor->orient.lvec.z = def_plane_nrm_x.y;
                    actor->orient.uvec.z = def_plane_nrm_x.z;
                    actor->orient.rvec.y = v_fwd.x;
                    actor->orient.lvec.y = v_fwd.y;
                    actor->orient.uvec.y = v_fwd.z;
                    actor->orient.rvec.x = v_right.x;
                    actor->orient.lvec.x = v_right.y;
                    actor->orient.uvec.x = v_right.z;
                } else {
                    sithPhysics_ResetThingMovement(actor);
                    if (sithPlayerControls_stickTiltMag < 0.1f || (input_held_buttons(0) & Z_TRIG) || actor != F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing)) {
                        sithPuppet_PlayMode(actor, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
                        sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_LAND, sithPlayerControls_PuppetCallback, 0.25f);
                        actor->moveStatusU.moveStatus = SITHPLAYERMOVE_LAND;
                    } else {
                        sithPuppet_PlayMode(actor, SITHPUPPETSUBMODE_RUN, level_res_handles_ptr_value, -0.25f);
                        actor->moveStatusU.moveStatus = SITHPLAYERMOVE_RUNNING;
                        actor->physVelX = actor->orient.rvec.y * 0.5f;
                        actor->physVelY = actor->orient.lvec.y * 0.5f;
                        actor->physVelZ = actor->orient.uvec.y * 0.5f;
                        return;
                    }
                    if (surf->flags & 0x60000) {
                        sithFX_CreateWaterRipple(actor);
                    }
                }
            }
        }

        switch (actor->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_JUMPFWD:
        case SITHPLAYERMOVE_JUMPBACK:
        case SITHPLAYERMOVE_JUMPROLLBACK:
        case SITHPLAYERMOVE_JUMPROLLFWD:
        case SITHPLAYERMOVE_JUMPLEFT:
        case SITHPLAYERMOVE_JUMPRIGHT:
        case SITHPLAYERMOVE_LEAPFWD:
            return;
        }
        if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_JUMPFWD || actor->moveStatusU.moveStatus == SITHPLAYERMOVE_JUMPBACK) {
            actor->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
        }
        sithPhysics_ResetThingMovement(actor);
    }
}
/* --- member 4: sithThing_AttachThingToClimbSurface --- */


void sithThing_AttachThingToClimbSurface(SithThing *pThing, s8 *pSurfBytes)
{
  f32 vec[3];
  
  u16 bc = pThing->attachFlags;
  
  if (bc != 0)
  {
    if ((bc & 0x10) && (&F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s] == (SithSurfRec *)pSurfBytes))
    {
      return;
    }
    sithThing_DetachThing(pThing);
  }
  {
    s8 *c = F5_PTR(s8, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces);
    pThing->flags3U.flags3_s &= ~SITH_PF_ALIGNED;
    pThing->surfIdxU.surfIdx_s = (((s32) pSurfBytes) - ((s32) c)) >> 3;
  }
  pThing->attachFlags = 0x10;
  if (((((SithSurfRec *)pSurfBytes)->flags & SITH_SURFACE_COGLINKED)) && (!((*((s32 *) pThing)) & 0x80000)))
  {
    sithCog_SurfaceSendMessageEx((s8 *)((SithSurfRec *)pSurfBytes), pThing, SITHCOG_MSG_ENTERED, 0, 0, 0, 0);
  }
  {
    SithWpNorm *v;
    f32 s = 1.0f / F5_FX14_SCALE_F;
    vec[0] = ((f32) (&F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[(((SithSurfRec *)pSurfBytes)->norm_idx) & 0x3FFF])->x) * s;
    vec[1] = ((f32) (&F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[(((SithSurfRec *)pSurfBytes)->norm_idx) & 0x3FFF])->y) * s;
    vec[2] = ((f32) (&F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[(((SithSurfRec *)pSurfBytes)->norm_idx) & 0x3FFF])->z) * s;
    sithThing_BuildLedgeOrientationBasis(pThing, vec);
  }
}

/* --- member 5: sithThing_AttachThingToThingFace --- */


void sithThing_AttachThingToThingFace(SithThing *pThing, s32 attachWord, rdVector3 *pFaceVertsVec, u8 bNoImpactFlagByte) {
    SithVec3Padded thingDeltaVec;
    SithVec3Padded localDeltaVec;
    s32 val = 1;
    u16 bc = pThing->attachFlags;
    SithThing *other = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[(u32)(attachWord & 0x0FFF0000) >> 16];

    if (bc != 0) {
        val = 0;
        if ((bc & 2) && &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[(u32)(pThing->surfIdxU.surfIdx_s & 0x0FFF0000) >> 16] == other && pThing->surfIdxU.surfIdx_s == attachWord) {
            return;
        }
        sithThing_DetachThing(pThing);
    }
    pThing->attachFlags = 2;
    pThing->surfIdxU.surfIdx_s = attachWord;
    sithThing_LinkAttachedChild(pThing, other);
    if (other->state_5 == SITH_MT_PHYSICS) {
        pThing->physVelX -= other->physVelX;
        pThing->physVelY -= other->physVelY;
        pThing->physVelZ -= other->physVelZ;
    } else if (other->state_5 == SITH_MT_PATH) {
        pThing->physVelX += other->physVelX * -other->physAngVel.y;
        pThing->physVelY += other->physVelY * -other->physAngVel.y;
        pThing->physVelZ += other->physVelZ * -other->physAngVel.y;
    }
    pThing->flags3U.flags3_s &= ~SITH_PF_ALIGNED;
    thingDeltaVec.x = pThing->pos.x - other->pos.x;
    thingDeltaVec.y = pThing->pos.y - other->pos.y;
    thingDeltaVec.z = pThing->pos.z - other->pos.z;
    mat3_transform_vec(&localDeltaVec, &thingDeltaVec, ((f32 *)&other->orient));
    {
        s32 f400 = other->flagsU.flags_s & SITH_TF_COGLINKED;
        pThing->attachOffX = (s16)(s32)(localDeltaVec.x * 256.0f);
        pThing->attachOffY = (s16)(s32)(localDeltaVec.y * 256.0f);
        pThing->attachOffZ = (s16)(s32)(localDeltaVec.z * 256.0f);
        if (f400) {
            sithCog_ThingSendMessageEx(other, pThing, SITHCOG_MSG_ENTERED, 0, 0, 0, 0);
        }
    }
    if (val != 0 && bNoImpactFlagByte == 0) {
        f32 dot = -(pThing->physVelX * pFaceVertsVec->x + pThing->physVelY * pFaceVertsVec->y + pThing->physVelZ * pFaceVertsVec->z);
        if ((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_FALLING || pThing->attachFlags == 0) && dot >= 1.45f) {
            if (dot >= 1.65f) {
                u8 t = pThing->type;
                if ((t == 0xA || t == 2) && !(pThing->flags2U.flags2_s & SITH_AF_INVULNERABLE)) {
                    sithActor_KillActor(pThing, pThing, 1);
                }
            } else if (dot >= 1.55f) {
                f32 dmg = 500.0f;
                if (!(pThing->flagsU.flags_s & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED))) {
                    if (pThing->flagsU.flags_s & SITH_TF_COGLINKED) {
                        dmg = (f32)sithCog_ThingSendMessageEx(pThing, pThing, SITHCOG_MSG_DAMAGED, 0x1F4, 1, 0, 0);
                    }
                    if (dmg > 0.0f) {
                        switch (pThing->type) {
                        case SITH_THING_ACTOR:
                        case SITH_THING_PLAYER:
                            sithActor_DamageActor(pThing, pThing, dmg, 1);
                            break;
                        case SITH_THING_WEAPON:
                            sithWeapon_DamageWeapon(pThing, pThing, dmg);
                            break;
                        case SITH_THING_COG:
                            sithThing_PlayCogDamageSound(pThing, 1);
                            break;
                        }
                    }
                }
            } else {
                f32 dmg = 200.0f;
                if (!(pThing->flagsU.flags_s & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED))) {
                    if (pThing->flagsU.flags_s & SITH_TF_COGLINKED) {
                        dmg = (f32)sithCog_ThingSendMessageEx(pThing, pThing, SITHCOG_MSG_DAMAGED, 0xC8, 1, 0, 0);
                    }
                    if (dmg > 0.0f) {
                        switch (pThing->type) {
                        case SITH_THING_ACTOR:
                        case SITH_THING_PLAYER:
                            sithActor_DamageActor(pThing, pThing, dmg, 1);
                            break;
                        case SITH_THING_WEAPON:
                            sithWeapon_DamageWeapon(pThing, pThing, dmg);
                            break;
                        case SITH_THING_COG:
                            sithThing_PlayCogDamageSound(pThing, 1);
                            break;
                        }
                    }
                }
            }
            if (pThing->count_s32 != 0) {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_LANDHURT);
            }
        }
        if (pThing->count_s32 != 0) {
            s32 f = other->flagsU.flags_s;
            if (f & 0x400000) {
                sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_LANDMETAL);
            } else if (f & 0x800000) {
                sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_LANDEARTH);
            } else if (f & 0x10000) {
                sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_LANDSNOW);
            } else if (f & 0x2000) {
                sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_LANDWOOD);
            } else {
                sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_LANDHARD);
            }
        }
        if (pThing->pAnimTable != 0 && pThing->state_5 == SITH_MT_PHYSICS) {
            if (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_CRAWL_STILL) {
                if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_FALLING || pThing->v_d_z < -0.15f) {
                    sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
                    sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_LAND, sithPlayerControls_PuppetCallback, 0);
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_LAND;
                }
                if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JUMPFWD) {
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                }
                sithPhysics_ResetThingMovement(pThing);
            }
        }
    }
}
/* --- member 6: sithThing_AttachThingToThing --- */


void sithThing_AttachThingToThing(SithThing *pThing, SithThing *pAttachThing) {
    f32 localOffsetVec[16];
    f32 thingPosDeltaVec[16];
    u16 bc = pThing->attachFlags;

    if (bc != 0) {
        if ((bc & 4) && &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[pThing->surfIdxU.surfIdx_h & 0xFFF] == pAttachThing) {
            return;
        }
        sithThing_DetachThing(pThing);
    }
    {
        SithThing *base = F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things);
        SithThing *head = F5_PTR(SithThing, pAttachThing->pAttachedThing);
        pThing->attachFlags = 4;
        pThing->pNextAttachedThing = (u32)head;
        pThing->surfIdxU.surfIdx = (u32)(pAttachThing - base) << 16;
        if (head != 0) {
            head->pPrevAttachedThing = (u32)pThing;
        }
        pThing->pPrevAttachedThing = 0;
        pAttachThing->pAttachedThing = (u32)pThing;
        thingPosDeltaVec[0] = pThing->pos.x - pAttachThing->pos.x;
        thingPosDeltaVec[1] = pThing->pos.y - pAttachThing->pos.y;
        thingPosDeltaVec[2] = pThing->pos.z - pAttachThing->pos.z;
        mat3_transform_vec(localOffsetVec, thingPosDeltaVec, ((f32 *)&pAttachThing->orient));
        pThing->attachOffX = (s16)(s32)(localOffsetVec[0] * 256.0f);
        pThing->attachOffY = (s16)(s32)(localOffsetVec[1] * 256.0f);
        pThing->attachOffZ = (s16)(s32)(localOffsetVec[2] * 256.0f);
        if ((*(s32 *)&pAttachThing->flagsU.flags_s) & SITH_TF_COGLINKED) {
            sithCog_ThingSendMessageEx(pAttachThing, pThing, SITHCOG_MSG_ENTERED, 0, 0, 0, 0);
        }
    }
}

/* --- member 7: sithThing_DetachThing --- */


void sithThing_DetachThing(SithThing *pThing) {
    u16 bc = pThing->attachFlags;

    if (bc & 6) {
        SithThing *other = (SithThing *)(F5_PTR(s8, ((WorldCtx *)world_ptr)->things) + ((pThing->surfIdxU.surfIdx_h & 0xFFF) * 0x1FC));
        if (pThing->state_5 == SITH_MT_PHYSICS) {
            u8 o5 = other->state_5;
            if (o5 == pThing->state_5) {
                pThing->physVelX += other->physVelX;
                pThing->physVelY += other->physVelY;
                pThing->physVelZ += other->physVelZ;
            } else if (o5 == 2) {
                pThing->physVelX += other->physVelX * other->physAngVel.y;
                pThing->physVelY += other->physVelY * other->physAngVel.y;
                pThing->physVelZ += other->physVelZ * other->physAngVel.y;
            }
        }
        if (pThing->type == SITH_THING_PLAYER && (pThing->attachFlags & SITH_ATTACH_THINGFACE) && (pThing->surfIdxU.surfIdx_s & 0x8000)) {
            if (sithWhip_GetWhipSwingThing() || sithWhip_GetWhipClimbThing()) {
                sithWhip_Reset();
                sithWeapon_SendMessageAim(pThing, 0);
            }
        }
        if (other->flagsU.flags_s & SITH_TF_COGLINKED) {
            sithCog_ThingSendMessageEx(other, pThing, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
        }
        if (F5_PTR(SithThing, pThing->pPrevAttachedThing) != 0) {
            F5_PTR(SithThing, pThing->pPrevAttachedThing)->pNextAttachedThing = (u32)F5_PTR(SithThing, pThing->pNextAttachedThing);
            if (F5_PTR(SithThing, pThing->pNextAttachedThing) != 0) {
                F5_PTR(SithThing, pThing->pNextAttachedThing)->pPrevAttachedThing = (u32)F5_PTR(SithThing, pThing->pPrevAttachedThing);
            }
        } else {
            other->pAttachedThing = (u32)F5_PTR(SithThing, pThing->pNextAttachedThing);
            if (F5_PTR(SithThing, pThing->pNextAttachedThing) != 0) {
                F5_PTR(SithThing, pThing->pNextAttachedThing)->pPrevAttachedThing = 0;
            }
        }
        pThing->pPrevAttachedThing = 0;
        pThing->pNextAttachedThing = 0;
    } else if ((bc & 1) || (bc & 0x10)) {
        s32 *cell = &F5_PTR(SurfEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].flags;
        if (pThing->type == SITH_THING_PLAYER && (*cell & 0x10000000)) {
            if (sithWhip_GetWhipSwingThing() || sithWhip_GetWhipClimbThing()) {
                sithWhip_Reset();
                sithWeapon_SendMessageAim(pThing, 0);
            }
        }
        if (*cell & 2) {
            sithCog_SurfaceSendMessageEx(cell, pThing, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
        }
    }
    mem_zero_dcache((s8 *)&pThing->attachFlags, 0x10);
    pThing->surfIdxU.surfIdx_s = -1;
}

/* --- member 8: sithThing_EnterWater --- */

void sithThing_EnterWater(void *pThing, u8 bNoSplash) {
    f32 newVelZ;
    s32 pSplashCog;
    s32 pSplashCog2;

    *&((SithThing *)pThing)->flagsU.flags = (s32)((((SithThing *)pThing)->flagsU.flags) | SITH_TF_SUBMERGED);
    if ((((SithThing *)pThing)->state_5) == 1) {
        ((SithThing *)pThing)->flags3U.flags3 = (s32)(((((SithThing *)pThing)->flags3U.flags3) | SITH_PF_NEAR_WATER_SURFACE) & 0xFFEFFFFF);
    }
    if ((((SithThing *)pThing)->pAnimTable) != 0) {
        sithPuppet_SetArmedMode(pThing, 1);
        if ((pThing == (void *)*(F5_PTR_LOAD((&cur_actor_ptr), u32))) && ((F5_PTR(SithThing, pThing)->moveStatusU.moveStatus) != 0x1A)) {
            ((SithThing *)pThing)->moveStatusU.moveStatus = SITHPLAYERMOVE_SWIMIDLE;
        }
    }
    if ((((SithThing *)pThing)->flagsU.flags) & SITH_TF_WATERDESTROYED) {
        sithThing_DestroyThing(pThing);
        return;
    }
    if (!bNoSplash) {
        if ((((SithThing *)pThing)->count_s32) != 0) {
            if (((((SithThing *)pThing)->state_5) == 1) && ((((SithThing *)pThing)->physVelZ) > 0.75f)) {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_ENTERWATERSLOW);
            } else {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_ENTERWATER);
            }
        }
        if ((((SithThing *)pThing)->flagsU.flags) & SITH_TF_SPLASH) {
            pSplashCog = (((SithThing *)pThing)->pCog);
            if (pSplashCog != 0) {
                sithCog_SendMessageEx(pSplashCog, SITHCOG_MSG_SPLASH, 3, (((SithThing *)pThing)->idx), 0, 1, 0, 0, 0, 0, 0);
            }
            pSplashCog2 = (s32)(((SithThing *)pThing)->pCaptureCog);
            if (pSplashCog2 != 0) {
                sithCog_SendMessageEx(pSplashCog2, SITHCOG_MSG_SPLASH, 3, (((SithThing *)pThing)->idx), 0, 1, 0, 0, 0, 0, 0);
            }
        }
        if ((((SithThing *)pThing)->state_5) == 1) {
            newVelZ = (((SithThing *)pThing)->physVelZ) * 0.36f;
            ((SithThing *)pThing)->physVelZ = newVelZ;
            if (((((SithThing *)pThing)->type) == 3) && !((((SithThing *)pThing)->flags3U.flags3) & SITH_PF_USEGRAVITY) && (*(s32 *)&((SithThing *)pThing)->health & 1)) {
                ((SithThing *)pThing)->physVelX = (f32) ((((SithThing *)pThing)->physVelX) * 0.5f);
                ((SithThing *)pThing)->physVelY = (f32) ((((SithThing *)pThing)->physVelY) * 0.5f);
                ((SithThing *)pThing)->physVelZ = (f32) (newVelZ * 0.5f);
            }
        }
        if ((((SithThing *)pThing)->type) == 0xA) {
            F5_PTR(HudCtx, ((WorldCtx *)world_ptr)->tex_rec_sub)->slot_timer = 0;
        }
    }
}
/* --- member 9: sithThing_ExitWater --- */


void sithThing_ExitWater(s8 *pThing, u8 bNoSplash) {
    s32 flag = 0;
    s32 thingFlags = ((SithThing *)pThing)->flagsU.flags;

    if (thingFlags & 0x10000000) {
        sithThing_DestroyThing(pThing);
    } else {
        s8 *cur = F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(s8)), s8);
        ((SithThing *)pThing)->flagsU.flags = thingFlags & ~0x02000000;
        if (pThing == cur && ((SithThing *)pThing)->moveStatusU.moveStatus == SITHPLAYERMOVE_SWIMIDLE && ((SithThing *)pThing)->flags_u8 == 0 && !(F5_PTR(SithSectorRec, ((SithThing *)pThing)->inSector.pInSector)->flags & 2)) {
            ((SithThing *)pThing)->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            sithPuppet_SetArmedMode(pThing, 0);
            flag = 1;
            if (!(F5_PTR(SithSectorRec, ((SithThing *)pThing)->inSector.pInSector)->flags & 0x100)) {
                s8 *ctrl = F5_PTR_GET(player_ctrl_ptr, s8);
                *(s32 *)&((SithThing *)pThing)->physVelZ = 0;
                ((SithPlayerControlBlock *)ctrl)->followFlags &= ~SITHCAMERA_FOLLOW_INITIALIZED;
            }
            sithPhysics_SetThingLook(pThing, ((f32 *)(&def_plane_nrm_x)), 0.0f);
        }
        if (((SithThing *)pThing)->count_s32 != 0) {
            f32 x, y, z;
            if (((SithThing *)pThing)->state_5 == SITH_MT_PHYSICS && (x = ((SithThing *)pThing)->physVelX, y = ((SithThing *)pThing)->physVelY, z = ((SithThing *)pThing)->physVelZ, (x * x + y * y + z * z) < 0.56f)) {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_EXITWATERSLOW);
            } else {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_EXITWATER);
            }
        }
        if (pThing == F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(s8)), s8) && (((SithThing *)pThing)->flagsU.flags & SITH_TF_SPLASH)) {
            if (!bNoSplash & (flag == 0)) {
                s32 d4 = ((SithThing *)pThing)->pCog;
                s32 d8;
                if (d4 != 0) {
                    sithCog_SendMessageEx(d4, SITHCOG_MSG_SPLASH, 3, ((SithThing *)pThing)->idx, 0, 0, 0, 0, 0, 0, 0);
                }
                d8 = ((SithThing *)pThing)->pCaptureCog;
                if (d8 != 0) {
                    sithCog_SendMessageEx(d8, SITHCOG_MSG_SPLASH, 3, ((SithThing *)pThing)->idx, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        }
    }
}
/* --- member 10: sithThing_ScaleCombatDamage --- */


f32 sithThing_ScaleCombatDamage(SithThing *pThing, SithThing *pHitThing) {
    SithAIControlBlock *aiCtrl;
    SithThingCombatDamageView *thingCombatDamageView;
    f32 valF;
    f32 scale;
    SithThing *thing;

    if (pThing == 0) {
        return 0.0f;
    }
    aiCtrl = 0;
    thingCombatDamageView = ((SithThingCombatDamageView *)&pThing->flags2U.flags2);
    switch (pThing->type) {
        case SITH_THING_WEAPON:
            valF = thingCombatDamageView->weaponDamage;
            break;
        case SITH_THING_EXPLOSION:
            valF = thingCombatDamageView->explosionDamage;
            break;
        default:
            valF = 0.0f;
            break;
    }
    if (valF == 0.0f) {
        return valF;
    }
    thing = pThing;
    while (F5_PTR(SithThing, thing->pParentThing) != 0) {
        thing = F5_PTR(SithThing, thing->pParentThing);
    }
    if (thing == 0) {
        return valF;
    }
    if (pHitThing == 0) {
        return valF;
    }
    switch (pHitThing->controlType) {
        case SITH_CT_PLAYER:
            break;
        case SITH_CT_AI:
            aiCtrl = F5_PTR(SithAIControlBlock, pHitThing->pAIControl);
            break;
        default:
            return valF;
    }
    switch (pHitThing->type) {
        case SITH_THING_ACTOR:
            switch (thing->type) {
                case SITH_THING_ACTOR:
                    if (thingCombatDamageView->id_s32 != 0x40 && thingCombatDamageView->id_s32 != 0x80) {
                        if (thing->flags2U.flags2 & SITH_AF_FULLDAMAGE) {
                            return valF;
                        }
                        scale = 0.5f;
                        valF *= scale;
                    }
                    break;
                case SITH_THING_EXPLOSION:
                    break;
                case SITH_THING_PLAYER:
                    {
                    s32 val = sithInventory_GetCurrentWeapon(thing);
                    f32 dist2;
                    F5Vec3fPadded vec;
                    f32 dist;
                    f32 valF2;
                    f32 chance;
                    if (val < 3) {
                        return valF;
                    }
                    if (val >= 0xA) {
                        return valF;
                    }
                    dist2 = sithWeapon_GetWeaponMaxAimDistance(val);
                    vec.x = pThing->pos.x - thing->pos.x;
                    vec.y = pThing->pos.y - thing->pos.y;
                    vec.z = pThing->pos.z - thing->pos.z;
                    dist = vec3_length(&vec);
                    scale = sith_thing_scale_combat_float_table_first[g_engine_game_state] * 0.25f;
                    valF2 = (dist - (f32)thing->collide_size_q12 * F5_INV_FX12_F) - (f32)pHitThing->collide_size_q12 * F5_INV_FX12_F;
                    if (valF2 < dist2 * scale) {
                        break;
                    }
                    chance = sith_thing_scale_combat_float_table[val];
                    if ((f32)rand_next() * 3.051e-05f <= chance) {
                        return valF;
                    }
                    if (pHitThing->physMass > 0.0f && pHitThing->physMass < 50.0f) {
                        scale = pHitThing->physMass * 0.02f;
                        valF *= scale;
                    }
                    if (aiCtrl != 0) {
                        if (aiCtrl->modeU.mode & SITHAI_MODE_TOUGHSKIN) {
                            scale = sith_thing_scale_combat_float_table_first[g_engine_game_state] * 0.75f;
                            valF *= scale;
                        }
                        if ((aiCtrl->modeU.mode & SITHAI_MODE_NOCHECKFORCLIFF) != 0) {
                            scale = sith_thing_scale_combat_float_table_first[g_engine_game_state] * 0.5f;
                        }
                        if (aiCtrl->modeU.mode & (SITHAI_MODE_DODGING | SITHAI_MODE_FLEEING)) {
                            if (valF2 <= dist2) {
                                return valF;
                            }
                            return valF;
                        }
                    }
                    break;
                }
                default:
                    return valF;
            }
            break;
        case SITH_THING_PLAYER:
            scale = sith_ai_util_ai_float_table[g_engine_game_state];
            valF *= scale;
            break;
        default:
            return valF;
    }
    return valF;
}
/* --- member 11: sithThing_BuildLedgeOrientationBasis --- */


void sithThing_BuildLedgeOrientationBasis(s8 *outBasisBytes, rdVector3 *ledgeDirVec) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    SithVec3Padded vD0;

    vD0.x = -ledgeDirVec->x;
    vD0.y = -ledgeDirVec->y;
    vD0.z = -ledgeDirVec->z;

    vecBuf2.x = vD0.y * def_plane_nrm_x.z - vD0.z * def_plane_nrm_x.y;
    vecBuf2.y = vD0.z * def_plane_nrm_x.x - vD0.x * def_plane_nrm_x.z;
    vecBuf2.z = vD0.x * def_plane_nrm_x.y - vD0.y * def_plane_nrm_x.x;

    vec3_normalize(&vecBuf2);

    vecBuf0.x = vecBuf2.y * vD0.z - vecBuf2.z * vD0.y;
    vecBuf0.y = vecBuf2.z * vD0.x - vecBuf2.x * vD0.z;
    vecBuf0.z = vecBuf2.x * vD0.y - vecBuf2.y * vD0.x;

    ((SithThing *)outBasisBytes)->orient.rvec.y = vD0.x;
    ((SithThing *)outBasisBytes)->orient.lvec.y = vD0.y;
    ((SithThing *)outBasisBytes)->orient.uvec.y = vD0.z;

    ((SithThing *)outBasisBytes)->orient.rvec.x = vecBuf2.x;
    ((SithThing *)outBasisBytes)->orient.lvec.x = vecBuf2.y;
    ((SithThing *)outBasisBytes)->orient.uvec.x = vecBuf2.z;

    vecBuf1.x = vD0.x;
    vecBuf1.y = vD0.y;
    vecBuf1.z = vD0.z;

    ((SithThing *)outBasisBytes)->orient.rvec.z = vecBuf0.x;
    ((SithThing *)outBasisBytes)->orient.lvec.z = vecBuf0.y;
    ((SithThing *)outBasisBytes)->orient.uvec.z = vecBuf0.z;

    sithCamera_SetLookTarget(&vecBuf1, 0x80);
}

/* --- member 12: sithThing_DetachAttachedThings --- */

void sithThing_DetachAttachedThings(void *thingPtr) {
    void *nextAttachedPtr;
    void *attach;

    attach = ((void *)((SithThing *)thingPtr)->pAttachedThing);
    if (attach != NULL) {
        do {
            nextAttachedPtr = ((void *)((SithThing *)attach)->pNextAttachedThing);
            sithThing_DetachThing(attach);
            attach = nextAttachedPtr;
        } while (attach != NULL);
    }
}

/* --- member 13: sithThing_EnterSector --- */

void sithThing_EnterSector(void *pThingEnter, u16 *pNewSectorPtr, s32 bNoWaterSplashArg, s32 bNoNotifyArg) {
    s32 noNotifyByteVal;
    s32 noWaterSplashByteVal;
    u16 *curSectorPtrVal;
    u16 thingFlagsWordVal;
    void *prevThingInSectorPtr;

#ifdef PC_PORT
    /* On N64 entering a NULL sector silently hits RDRAM physical 0; on x86-64 it SIGSEGVs. */
    if (pThingEnter == NULL || pNewSectorPtr == NULL) {
        return;
    }
#endif
    prevThingInSectorPtr = F5_PTR(void, ((SithSectorRec *)pNewSectorPtr)->pFirstThingInSector);
    noWaterSplashByteVal = bNoWaterSplashArg & 0xFF;
    noNotifyByteVal = bNoNotifyArg & 0xFF;
    ((SithThing *)pThingEnter)->pNextThingInSector = (u32)prevThingInSectorPtr;
    if (prevThingInSectorPtr != NULL) {
        ((SithThing *)prevThingInSectorPtr)->pPrevThingInSector = (u32)pThingEnter;
    }
    ((SithThing *)pThingEnter)->pPrevThingInSector = 0;
    ((SithSectorRec *)pNewSectorPtr)->pFirstThingInSector = (u32)pThingEnter;
    F5_PTR_STORE(((s8 *)(pThingEnter) + (0x24)), u16, pNewSectorPtr);
    if (((SithSectorRec *)pNewSectorPtr)->flags & SITH_SECTOR_UNDERWATER) {
        if (((SithThing *)pThingEnter)->state_5 == SITH_MT_PHYSICS) {
            thingFlagsWordVal = ((SithThing *)pThingEnter)->attachFlags;
            if ((thingFlagsWordVal != 0) && !(thingFlagsWordVal & 8)) {
                sithThing_DetachThing(pThingEnter);
            }
        }
        if (!(((SithThing *)pThingEnter)->flagsU.flags_s & SITH_TF_SUBMERGED)) {
            sithThing_EnterWater(pThingEnter, noWaterSplashByteVal | noNotifyByteVal);
        }
    } else if (((SithThing *)pThingEnter)->flagsU.flags_s & SITH_TF_SUBMERGED) {
        sithThing_ExitWater(pThingEnter, noWaterSplashByteVal | noNotifyByteVal);
    }
    if ((noNotifyByteVal == 0) && (curSectorPtrVal = (F5_PTR_LOAD(((s8 *)(pThingEnter) + (0x24)), u16)), ((*curSectorPtrVal & 4) != 0))) {
        if (!(((SithThing *)pThingEnter)->flagsU.flags_s & SITH_TF_DISABLED)) {
            sithCog_SectorSendMessageEx(curSectorPtrVal, pThingEnter, SITHCOG_MSG_ENTERED, 0, 0, 0, 0);
        }
    }
}

/* --- member 14: sithThing_DestroyThing --- */

void sithThing_DestroyThing(u32 *arg_base_1)
{
  u32 prev_flags;
  prev_flags = *arg_base_1;
  *arg_base_1 = prev_flags | 2;
  if (((*arg_base_1) & 0x400) != 0)
  {
    sithCog_ThingSendMessageEx(arg_base_1, 0, SITHCOG_MSG_REMOVED, 0, 0, 0, 0);
  }
  return;
}

/* --- member 15: sithThing_ExitSector --- */


void sithThing_ExitSector(SithThing *pThing) {
    f32 vec[16];
#ifdef PC_PORT
    /* Several callers invoke sithThing_ExitSector without checking pInSector != 0; on N64
     * reading/writing NULL sector hits RDRAM physical 0, whereas on x86-64 it SIGSEGVs. */
    if (pThing == NULL || pThing->inSector.pInSector == 0) {
        return;
    }
#endif
    if (F5_PTR(SithSectorRec, pThing->inSector.pInSector)->flags & 4) {
        vec[0] = pThing->pos.x;
        vec[1] = pThing->pos.y;
        vec[2] = pThing->pos.z;
        if (!(pThing->flagsU.flags & SITH_TF_DISABLED)) {
            sithCog_SectorSendMessageEx(F5_PTR(SithSectorRec, pThing->inSector.pInSector), pThing, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
        }
    }
    if (F5_PTR(SithThing, pThing->pPrevThingInSector) == 0) {
        F5_PTR(SithSectorRec, pThing->inSector.pInSector)->pFirstThingInSector = (u32)F5_PTR(SithThing, pThing->pNextThingInSector);
        if (F5_PTR(SithThing, pThing->pNextThingInSector) != 0) {
            F5_PTR(SithThing, pThing->pNextThingInSector)->pPrevThingInSector = 0;
        }
    } else {
        F5_PTR(SithThing, pThing->pPrevThingInSector)->pNextThingInSector = (u32)F5_PTR(SithThing, pThing->pNextThingInSector);
        if (F5_PTR(SithThing, pThing->pNextThingInSector) != 0) {
            F5_PTR(SithThing, pThing->pNextThingInSector)->pPrevThingInSector = (u32)F5_PTR(SithThing, pThing->pPrevThingInSector);
        }
    }
    F5_PTR_STORE(&pThing->inSector.pInSector, SithSectorRec, 0);
    pThing->pPrevThingInSector = 0;
    pThing->pNextThingInSector = 0;
}

/* --- member 16: sithThing_Update --- */


void sithThing_Update(void) {
    SithThing *a = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    s32 n;
    f32 z;
    sithThing_UpdateMove(a);
    a->orient.dvec.x = a->pos.x;
    a->orient.dvec.y = a->pos.y;
    a->orient.dvec.z = a->pos.z;
    puppet_advance_tracks_and_build_joint_matrices(&a->aux88U.aux88b, ((u8 *)&a->orient));
    z = 0.0f;
    a->orient.dvec.z = z;
    a->orient.dvec.y = z;
    a->orient.dvec.x = z;
    n = ((WorldCtx *)world_ptr)->thing_high;
    a = F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things);
    if (n >= 0) {
        s32 i;
        for (i = 0; i <= n; i++, a++) {
            u8 t = a->type;
            if (t == 0 || t == 0xC) {
                continue;
            }
            if (t != 0xA) {
                sithThing_UpdateMove(a);
            }
        }
    }
    sithPlayer_Update(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)));
}

/* --- member 17: sithThing_DamageThing --- */

f32 sithThing_DamageThing(s8 *pActorBytes, s32 srcActorWord, f32 damageFloat, s32 damageFlagsWord) {
    f32 val = damageFloat;
    s32 flags;

    if (val <= 0.0f) {
        return 0.0f;
    }
    flags = ((SithThing *)pActorBytes)->flagsU.flags;
    if (flags & 0x80202) {
        return 0.0f;
    }
    if (val < 1.0f) {
        val = 1.0f;
    }
    if (flags & 0x400) {
        val = (f32)sithCog_ThingSendMessageEx(pActorBytes, srcActorWord, SITHCOG_MSG_DAMAGED, (s32)val, damageFlagsWord, 0, 0);
    }
    if (val > 0.0f) {
        switch (((SithThing *)pActorBytes)->type) {
        case SITH_THING_ACTOR:
        case SITH_THING_PLAYER:
            if ((damageFlagsWord & 0xC00000) && (((SithThing *)pActorBytes)->flags3U.flags3 & SITH_PF_RAFT)) {
                val -= sithActor_DamageRaftActor(pActorBytes, srcActorWord, val, damageFlagsWord);
            } else {
                val -= sithActor_DamageActor(pActorBytes, F5_PTR(void, srcActorWord), val, damageFlagsWord);
            }
            break;
        case SITH_THING_WEAPON:
            sithWeapon_DamageWeapon(pActorBytes, F5_PTR(void, srcActorWord), val);
            break;
        case SITH_THING_COG:
            sithThing_PlayCogDamageSound(pActorBytes, damageFlagsWord);
            break;
        }
    }
    return val;
}

/* --- member 18: sithThing_LinkAttachedChild --- */

void sithThing_LinkAttachedChild(SithThing *childThing, SithThing *parentThing)
{
  SithThing *next_link;

  next_link = F5_PTR(SithThing, parentThing->pAttachedThing);
  childThing->pNextAttachedThing = (u32)next_link;
  if (next_link != NULL) {
    next_link->pPrevAttachedThing = (u32)childThing;
  }
  childThing->pPrevAttachedThing = 0;
  parentThing->pAttachedThing = (u32)childThing;
}

/* --- member 19: sithThing_SetAttachedJoint --- */


void sithThing_SetAttachedJoint(s8 *ownerThingPtr, s8 *attachedThingPtr, s32 mountKeyValue) {
    u32 idx = sithModel_FindMeshEntryByKey(((SithThing *)attachedThingPtr)->aux88U.aux88, mountKeyValue);
    switch (((SithThing *)ownerThingPtr)->type) {
    case SITH_THING_SPRITE:
        ((SithThing *)ownerThingPtr)->flags2U.flags2 = (u32)attachedThingPtr;
        *(s8 *)&((SithThing *)ownerThingPtr)->health = idx;
        break;
    case SITH_THING_EXPLOSION:
        {
            s8 *sub = F5_PTR_LOAD(&((SithThing *)ownerThingPtr)->fireOffset.z, s8);
            if (sub != 0) {
                ((SithThing *)sub)->flags2U.flags2 = (u32)attachedThingPtr;
                *(s8 *)&((SithThing *)sub)->health = idx;
            }
        }
        break;
    case SITH_THING_ACTOR:
        {
            s8 *sub = ownerThingPtr + 0x104;
            ((SithThing *)(sub - 0x104))->parent = (u32)attachedThingPtr;
            ((SithThing *)(sub - 0x104))->whipAttachIdx = idx;
        }
        break;
    }
}

/* --- member 20: sithThing_PlayCogDamageSound --- */


void sithThing_PlayCogDamageSound(u32 *actor, u32 trigger) {
    s32 sfx_id = 0;
    if (trigger & 1) {
        if (sithSoundClass_PlayModeRandom(actor, SITHSOUNDCLASS_HURTIMPACT) == 0 && !(*actor & 0x812000)) {
            s32 r = rand_next();
            s32 pick = 0x2EB;
            if (r & 1) {
                pick = 0x11E;
            }
            sfx_id = pick;
        }
    } else if (trigger & 0x20) {
        if (sithSoundClass_PlayModeRandom(actor, SITHSOUNDCLASS_HURTMACHETE) == 0) {
            u32 fl = *actor;
            if (fl & 0x400000) {
                sfx_id = 0x114;
            } else if (fl & 0x810000) {
                sfx_id = 0x116;
            } else {
                sfx_id = (-(s32)((fl & 0x2000) != 0) & 0x117) | 0x115;
            }
        }
    }
    if (sfx_id != 0) {
        sithSoundMixer_PlaySoundThing(sfx_id, actor, 1.0f, 0.5f, 2.5f, 0);
    }
}

/* --- member 21: sithThing_DestroyDyingThing --- */


void sithThing_DestroyDyingThing(s8 *expiredThingPtr) {
    switch (((SithThing *)expiredThingPtr)->type) {
    case SITH_THING_WEAPON:
        sithWeapon_DestroyWeapon(expiredThingPtr);
        break;
    case SITH_THING_CORPSE:
        sithActor_DestroyCorpse(expiredThingPtr);
        break;
    case SITH_THING_ACTOR:
        sithActor_DestroyActor(expiredThingPtr);
        break;
    case SITH_THING_ITEM:
        set_thing_life3000_if_seq_matches_else_destroy(expiredThingPtr);
        break;
    case SITH_THING_PLAYER:
        break;
    default:
        sithThing_DestroyThing(expiredThingPtr);
        break;
    }
}

/* --- member 22: sithThing_GetThingParent --- */

void *sithThing_GetThingParent(void *headThingPtr) {
    void *pThing;

    pThing = headThingPtr;
    if ((((SithThing *)pThing)->pParentThing) != 0) {
        do {
            pThing = ((void *)((SithThing *)pThing)->pParentThing);
        } while ((((SithThing *)pThing)->pParentThing) != 0);
    }
    return pThing;
}

/* --- member 23: sithModel_GetMeshIndex --- */

u32 sithModel_GetMeshIndex(SithThing *pThing, s32 mountTypeKey) {
    SithThingMeshHeader *hdr = F5_PTR_LOAD(&pThing->aux88U.aux88, SithThingMeshHeader);
    u32 count = *(u16 *)hdr & 0x3F;
    u32 i = 0;
    SithMeshSubEntry *entry = (SithMeshSubEntry *)hdr->submesh_entries;
    while (i < count) {
        u16 val = entry->mount_packed;
        if ((val & 0x1F) == mountTypeKey) {
            u32 ret = (u32)(val & 0x7E0) >> 5;
            u32 out = -1U;
            if (ret != 0x3F) {
                out = ret;
            }
            return out;
        }
        i += 1;
        entry += 1;
    }
    return -1U;
}

/* --- member 24: sithModel_FindMeshEntryByKey --- */

u32 sithModel_FindMeshEntryByKey(u16 *table_hdr, u32 key_val) {
    u32 count = *table_hdr & 0x3f;
    u32 entry_idx = 0;
    u16 *base_ptr_2 = table_hdr + 0x11;

    while (entry_idx < count) {
        if ((u32)(base_ptr_2[2] & 0x7e0) >> 5 == key_val) {
            return entry_idx;
        }
        entry_idx += 1;
        base_ptr_2 += 0xb;
    }
    return 0;
}
