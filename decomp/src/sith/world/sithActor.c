/* MATCHING TIER-1 GROUP TU (12 fns): sithActor_Update + sithActor_DamageActor + sithActor_PlayDamageSoundFx + sithActor_KillActor + sithActor_SetHeadPYR + sithActor_DestroyActor + sithActor_DestroyCorpse + sithActor_DamageRaftActor + sithActor_SetDifficulty + sithActor_UpdateAimJoints + sithActor_ActorCollisionHandler + sithActor_SurfaceCollisionHandler
   union 0x41042760..0x41043c78 (5400 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_ai_types.h"
#include "sith_types.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): sithActor_Update --- */


extern f32 frame_dt;
extern s32 sithTime_curFrame;
extern EngineGameState g_engine_game_state;

extern void get_node_world_matrix_via_link_chain_to_dst(SithThing *, u8, void *);
extern void sithThing_SetSector(SithThing *, SithSectorRec *, s32);
extern void sithVoice_UpdateLipSync(SithThing *);
extern void sithThing_DamageThing(SithThing *, SithThing *, f32, s32);
extern s32 sithSoundClass_PlayModeRandom();

extern u8 sithCamera_bCutsceneDisabled;
extern f32 screen_fade_rate;
extern f32 screen_fade_level;
extern void track_idx_stream_acquire_gate(u32, f32);
extern void sithActor_PlayDamageSoundFx();
extern void sithAI_EmitEvent();
extern void particle_slot_spawn(void *arg0, void *arg1, f32 arg2);
extern void *sithThing_GetThingParent(void *arg0);
extern void sithActor_KillActor();
extern s32 rand_next(void);
extern s32 sithPuppet_PlayForceMoveMode(void *, s32, s32, f32);
extern void sithSoundMixer_PlaySoundPos(u16, void *, s32, f32, f32, f32, s32);
extern void hud_slot_item_set();
extern void sticky_lock_target_set();
extern u32 world_row_u16_scaled_address();
extern void sithAI_Stop();
extern s32 sithAIAwareness_CreateEvent(s32, void *, s32, f32, void *);
extern void sithAIMove_PuppetCallback();
extern void sithActor_SetHeadPYR();
extern void sithActor_DestroyActor();
extern void sithCamera_SetCurrentCamera();
extern void sithCamera_SetCameraFocus();
extern s32 sithCog_ThingSendMessageEx();
extern void sithPlayer_PlayerKilledAction(void *, s32);
extern void sithPuppet_RemoveAllTracks();
extern void write_puppet_state_mode_byte_and_frame_short_from_value();
extern s32 sithPuppet_SetArmedMode();
extern void sithThing_DetachThing();
extern void sithThing_DestroyThing();
extern void *sithThing_CreateFromTemplate();
extern void sithVehicleControls_PuppetCallback();
extern void sithSoundMixer_FadeVolumeThing(void *, u16, f32, f32);
extern void *sithTemplate_CacheLoadByIndex();
extern u32 world_ptr;
extern float def_plane_org_x;
extern f32 scene_entry_timer_f;
extern s32 g_sithCamera_deathCameraSlot;
extern F5_PTR_CELL(s32) cur_actor_ptr;
extern s32 sithPlayerControls_pStickyTargetThing;
extern u32 target_sticky_lock_pp;
extern void aux88_attach_table_lazy_alloc(void *);
extern s32 sithPhysics_FindFloor();
extern void sithThing_DetachAttachedThings();
extern s32 sithSoundClass_PlayModeFirst();
extern f32 sith_ai_util_ai_float_table[];
extern s32 sithCollision_ThingCollisionHandler(void *, void *, s32, u8);
extern s32 sithCollision_HandleThingHitSurface(s32, s32 *, s32);

void sithActor_Update(SithThing *pThing, u32 msecDeltaTime) {
    SithAiActorUpdateRec *actorUpdateRec = ((SithAiActorUpdateRec *)&pThing->flags2U.flags2);
    SithThing *thing = ((SithThing *)&pThing->flags3U.flags3);
    u8 *aux88 = &pThing->aux88U.aux88b;
    SithThing *thing2;

    if (aux88[0x0B] != 0) {
        f32 v = (f32)aux88[0x0B] - frame_dt * 800.0f;
        if (v < 0.0f) {
            v = 0.0f;
        }
        aux88[0x0B] = (u8)(u32)v;
    }

    thing2 = F5_PTR(SithAiActorSectorState, actorUpdateRec->pJointCtx);
    if (thing2 != 0) {
        f32 x;
        f32 y;
        f32 z;
        get_node_world_matrix_via_link_chain_to_dst(thing2, actorUpdateRec->to_dst_u8, ((u8 *)&pThing->orient));
        x = pThing->orient.dvec.x;
        y = pThing->orient.dvec.y;
        z = pThing->orient.dvec.z;
        {
            f32 z = 0.0f;
            pThing->orient.dvec.z = z;
            pThing->orient.dvec.y = z;
            pThing->orient.dvec.x = z;
        }
        pThing->pos.x = x;
        pThing->pos.y = y;
        pThing->pos.z = z;
        sithThing_SetSector(pThing, (F5_PTR_LOAD(&thing2->inSector.pInSector, SithSectorRec)), 1);
    }

    if (actorUpdateRec->voice_channel != -1) {
        sithVoice_UpdateLipSync(pThing);
    }
    if ((actorUpdateRec->flags_u32 & 0x40) || (pThing->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING))) {
        return;
    }

    if (!(thing->flagsU.flags & SITH_TF_SEEN) && ((F5_PTR_LOAD(&pThing->inSector.pInSector, SithSectorRec))->flags & 2)) {
        actorUpdateRec->endurance += (f32)msecDeltaTime;
        if (actorUpdateRec->endurance >= 60000.0f) {
            sithThing_DamageThing(pThing, pThing, frame_dt * 100.0f, 0x40);
            actorUpdateRec->endurance = 60000.0f;
        }
        return;
    }

    if (actorUpdateRec->endurance > 0.0f) {
        if (!(thing->flagsU.flags & SITH_TF_SUBMERGED)) {
            if (actorUpdateRec->endurance > 15000.0f) {
                if (((sithTime_curFrame + pThing->idx) & 7) == 0) {
                    sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_GASP);
                }
            }
            actorUpdateRec->endurance -= (f32)(msecDeltaTime * 6);
            if (actorUpdateRec->endurance < 0.0f || actorUpdateRec->endurance > 60000.0f) {
                actorUpdateRec->endurance = 0.0f;
            }
        } else {
            if ((u32)(pThing->moveStatusU.moveStatus - 0x46) >= 4U) {
                f32 denom = (f32)g_engine_game_state.sel_bytes_u.mode_byte0 * -0.120000005f + 1.2f;
                sithThing_DamageThing(pThing, pThing, (f32)msecDeltaTime / denom, 0x800000);
            }
        }
    }
}
/* --- member 1: sithActor_DamageActor --- */
/* MATCHING TIER-1 C FUNCTION: sithActor_DamageActor (profile=gcc2951_w32_o2_r4k_asn64_gas1) */
typedef struct SithDamageActorView
{
  u8 pad00[0x04];
  u8 type;
  u8 pad05[0x01];
  u8 controlType;
  u8 moveStatus;
  u8 pad08[0x20];
  F5Ptr32 pParentThing;
  u8 pad2C[0x67];
  u8 renderType;
  u8 pad94[0x48];
  s32 pClassCog;
  u8 padE0[0x24];
  u32 actorFlags;
  f32 health;
  u8 pad10C[0xEC];
  s32 pAIControl;
} SithDamageActorView;
f32 sithActor_DamageActor(SithDamageActorView *pActor, SithDamageActorView *pDamager, f32 damage, s32 damageType)
{
  if (pActor->type == SITH_THING_PLAYER)
  {
    if (((pActor->moveStatus >= 0x46) && (pActor->moveStatus <= 0x49)) || (pActor->moveStatus == SITHPLAYERMOVE_MINECAR_BOARDING))
    {
      return 0.0f;
    }
    if (pActor->moveStatus == SITHPLAYERMOVE_MINECAR_UNBOARDING_LEFT)
    {
      return 0.0f;
    }
    if (pActor->moveStatus == SITHPLAYERMOVE_MINECAR_UNBOARDING_RIGHT)
    {
      return 0.0f;
    }
    if (pActor->moveStatus == SITHPLAYERMOVE_JEEP_BOARDING)
    {
      return 0.0f;
    }
    if (pActor->moveStatus == SITHPLAYERMOVE_JEEP_UNBOARDING)
    {
      return 0.0f;
    }
    if ((sithCamera_bCutsceneDisabled > 0) && (damageType == 0x100))
    {
      return 0.0f;
    }
  }
  if ((pActor->type == SITH_THING_PLAYER) & (damage >= 50.0f))
  {
    f32 v;
    u32 idx;
    if (damage < 50.0f)
    {
      v = 50.0f;
    }
    else if (damage > 250.0f)
    {
      v = 250.0f;
    }
    else
    {
      v = damage;
    }
    v = (((v - 50.0f) / 200.0f) * 1.8f) + 0.2f;
    {
      f32 *p = &screen_fade_level;
      if (damage < 50.0f)
      {
        *p = 0.33333334f;
      }
      else if (damage > 150.0f)
      {
        *p = 1.0f;
      }
      else
      {
        *p = damage / 150.0f;
      }
    }
    screen_fade_rate = 1.0f / v;
    if (damage < 50.0f)
    {
      v = 0.0f;
    }
    else if (damage > 250.0f)
    {
      v = 200.0f;
    }
    else
    {
      v = damage - 50.0f;
    }
    v *= 0.02f;
    if (v < 0.0f)
    {
      idx = 0;
    }
    else if (v > 3.0f)
    {
      idx = 3;
    }
    else
    {
      idx = (u32) v;
    }
    track_idx_stream_acquire_gate(idx + 4, 1.0f);
  }
  if ((((pDamager != 0) && (pDamager->type == SITH_THING_WEAPON)) && (pDamager->actorFlags & 0x00400000)) && (!(pActor->actorFlags & 0x100)))
  {
    particle_slot_spawn(pActor, pDamager, damage);
  }
  if (((pActor->actorFlags >> 3) & 1) && (damageType != 0x80))
  {
    if ((pDamager->pParentThing != (F5Ptr32)0) && (F5_PTR(SithDamageActorView, pDamager->pParentThing)->type == SITH_THING_PLAYER))
    {
      sithActor_PlayDamageSoundFx(pActor, damageType);
    }
    return 0.0f;
  }
  if (pActor->health <= 0.0f)
  {
    return damage;
  }
  if (pActor->type == SITH_THING_PLAYER)
  {
    f32 z;
    if (damage < 10.0f)
    {
      z = 10.0f;
    }
    else
      if (damage > 120.0f)
    {
      z = 120.0f;
    }
    else
    {
      z = damage;
    }
    pActor->renderType = (u8) ((u32) (z * 2.125f));
  }
  else
  {
    pActor->renderType = 0xFF;
  }
  pActor->health -= damage;
  sithActor_PlayDamageSoundFx(pActor, damageType);
  if (pDamager != 0)
  {
    if ((pDamager != pActor) && (pActor->controlType == SITH_CT_AI))
    {
      sithAI_EmitEvent(pActor->pAIControl, 1, pDamager);
    }
    pDamager = sithThing_GetThingParent(pDamager);
  }
  if (pActor->health <= 0.0f)
  {
    sithActor_KillActor(pActor, pDamager, damageType);
    return damage - pActor->health;
  }
  if ((pActor->pClassCog != 0) && (pActor != pDamager))
  {
    if ((((f32) rand_next()) * 3.051e-05f) < (damage * 0.05f))
    {
      sithPuppet_PlayForceMoveMode(pActor, SITHPUPPETSUBMODE_HIT, 0, 0.0f);
    }
  }
  return damage;
}

/* --- member 2: sithActor_PlayDamageSoundFx --- */
void sithActor_PlayDamageSoundFx(void *pThing, u32 damageType) {
    switch (damageType) {
    case SITH_DAMAGE_POISON:
    case SITH_DAMAGE_IMP1:
    case SITH_DAMAGE_IMP2:
    case SITH_DAMAGE_IMP3:
    case SITH_DAMAGE_IMP4:
    case SITH_DAMAGE_IMP5:
        break;
    case SITH_DAMAGE_LIGHTNING:
    case SITH_DAMAGE_LASER:
    case SITH_DAMAGE_ENERGY:
        sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_HURTENERGY);
        break;
    case SITH_DAMAGE_FIRE:
        sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_HURTFIRE);
        break;
    case SITH_DAMAGE_FISTS:
        sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_HURTFISTS);
        break;
    case SITH_DAMAGE_DROWN:
        if (!((sithTime_curFrame + ((SithThing *)pThing)->idx) & 0xF)) {
            sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_DROWNING);
        }
        break;
    case SITH_DAMAGE_BONK:
        sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_HURTIMPACT);
        break;
    case SITH_DAMAGE_MACHETE:
        if (sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_HURTMACHETE) == 0) {
            u16 macheteSoundId = 0x113;
            if (((SithThing *)pThing)->flags2U.flags2_s & SITH_AF_DROID) {
                macheteSoundId = 0x115;
            }
            sithSoundMixer_PlaySoundPos(macheteSoundId, &((SithThing *)pThing)->pos, ((SithThing *)pThing)->inSector.sectorIndex, 1.0f, 0.5f, 2.5f, 2);
        }
        break;
    default:
        if (((SithThing *)pThing)->type != SITH_THING_PLAYER || (!(((SithThing *)pThing)->flagsU.flags_s & SITH_TF_SUBMERGED) && !(((f32)rand_next() * 0.00003051f) > 0.5f))) {
            sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_HURTIMPACT);
        }
        break;
    case SITH_DAMAGE_IMP_BLAST:
        break;
    }
}

/* --- member 3: sithActor_KillActor --- */

void sithActor_KillActor(void *pThing, s32 pSrcThing, s32 damageTypeWord) {
    s32 *unusedArg2;
    s32 *pfCallback;
    s32 unusedArg1;
    s32 unusedArg1B;
    f32 curHealth;
    s16 *pWorldRowWord;
    s32 actorBitIdxWord;
    s32 thingFlagsWord;
    s32 subFlags184Word;
    s32 typeByteA;
    u8 typeByteSwitch;
    void *pActorSub104;
    void *pSubObjE0;

    pfCallback = NULL;
    pActorSub104 = (void *)&((SithThing *)pThing)->flags2U;
    if ((pThing == (void *)*F5_PTR_GET(cur_actor_ptr, u32)) && (scene_entry_timer_f == -1.0f)) {
        if (!(damageTypeWord & 0x40C00400)) {
            screen_fade_level = 1.0f;
            screen_fade_rate = 0.25641024f;
        }
        scene_entry_timer_f = 4.0f;
        hud_slot_item_set((((WorldCtx *)world_ptr)->sprite_tex), 1, 0);
        sticky_lock_target_set(0, 0);
        target_sticky_lock_pp = 0;
        sithPlayerControls_pStickyTargetThing = 0;
        track_idx_stream_acquire_gate(9, 1.0f);
    }
    if ((((SithThing *)pThing)->message_ex_u8) != 0) {
        actorBitIdxWord = (((SithThing *)pThing)->message_ex_u8) - 1;
        g_engine_game_state.checkpoint_flags[actorBitIdxWord >> 5] |= 1 << (actorBitIdxWord & 0x1F);
    }
    thingFlagsWord = (((SithThing *)pThing)->flagsU.flags);
    if (!(thingFlagsWord & 0x202) && ((curHealth = (*(f32 *)&((SithActorCombatState *)pActorSub104)->color_bytes_view.flags_s32), ((SithActorCombatState *)pActorSub104)->color_bytes_view.flags_s32 = 0.0f, ((thingFlagsWord & 0x400) == 0)) || (sithCog_ThingSendMessageEx(pThing, pSrcThing, SITHCOG_MSG_KILLED, 0, damageTypeWord, 0, 0), (((((SithThing *)pThing)->flagsU.flags) & SITH_TF_DESTROYED) == 0)))) {
        sithSoundMixer_FadeVolumeThing(pThing, 0, 0.0f, 0.02f);
        if (!((((SithThing *)pThing)->flags3U.flags3) & SITH_PF_JEEP) && ((((SithThing *)pThing)->moveStatusU.moveStatus) != 0x5F)) {
            if (damageTypeWord == 0x40) {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_DROWNED);
            } else if ((((SithThing *)pThing)->flagsU.flags) & SITH_TF_SUBMERGED) {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_DEATHUNDER);
            } else if (curHealth < -10.0f) {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_DEATH2);
            } else {
                sithSoundClass_PlayModeRandom(pThing, SITHSOUNDCLASS_DEATH1);
            }
        }
        sithActor_SetHeadPYR(pThing, &def_plane_org_x);
        sithAIAwareness_CreateEvent((((SithThing *)pThing)->inSector.sectorIndex), &((SithThing *)pThing)->pos, 0, 2.0f, F5_PTR(void, pSrcThing));
        (((SithThing *)pThing)->flags3U.flags3) = (s32) ((((SithThing *)pThing)->flags3U.flags3) & ~SITH_PF_CROUCHING);
        (((SithThing *)pThing)->flagsU.flags) = (s32) ((((SithThing *)pThing)->flagsU.flags) | SITH_TF_DYING);
        if ((((SithThing *)pThing)->type) == 0xA) {
            sithPlayer_PlayerKilledAction(pThing, pSrcThing);
            sithCamera_SetCameraFocus(&g_sithCamera_deathCameraSlot, pThing, pThing);
            sithCamera_SetCurrentCamera(&g_sithCamera_deathCameraSlot);
            typeByteSwitch = (((SithThing *)pThing)->moveStatusU.moveStatus);
            switch (typeByteSwitch) {
            case SITHPLAYERMOVE_HANGING:
            case SITHPLAYERMOVE_CLIMBIDLE:
            case SITHPLAYERMOVE_CLIMBING_UP:
            case SITHPLAYERMOVE_CLIMBING_DOWN:
            case SITHPLAYERMOVE_CLIMBING_LEFT:
            case SITHPLAYERMOVE_CLIMBING_RIGHT:
                sithThing_DetachThing(pThing);
                (((SithThing *)pThing)->flags3U.flags3) = (s32) ((((SithThing *)pThing)->flags3U.flags3) | SITH_PF_FLOORSTICK);
                ((SithThing *)pThing)->movesizeU.movesize_s = 0xA3;
                break;
            case SITHPLAYERMOVE_CRAWL_STILL:
            case SITHPLAYERMOVE_CRAWL_MOVING:
            case SITHPLAYERMOVE_CRAWL_BACK:
                sithPuppet_SetArmedMode(pThing, 0);
                sithPuppet_RemoveAllTracks(pThing);
                ((SithThing *)pThing)->movesizeU.movesize_s = 0xA3;
                break;
            }
        }
        if (((*(s32 *)&((SithThing *)pThing)->type) & F5_BE_BYTES32(0xFF00FF00)) == F5_BE_BYTES32(0x02000200)) {
            typeByteA = (((SithThing *)pThing)->moveStatusU.moveStatus);
            pfCallback = &sithAIMove_PuppetCallback;
            if ((s32) typeByteA < 0x39) { if ((s32) typeByteA >= 0x37) {
                write_puppet_state_mode_byte_and_frame_short_from_value(pThing, 1);
            } }
        }
        if (((((SithThing *)pThing)->pAnimTable) != 0) && ((((SithThing *)pThing)->moveStatusU.moveStatus) != 0x5F)) {
            sithPuppet_RemoveAllTracks(pThing);
            subFlags184Word = (((SithThing *)pThing)->flags3U.flags3);
            if (subFlags184Word & 0x02000000) {
                if ((((SithActorCombatState *)pActorSub104)->pos.x) >= 100000.0f) {
                    sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_DEATH2, &sithVehicleControls_PuppetCallback, 0);
                    SITH_THING_FROM_ACTOR_SUB(pActorSub104)->puppet_mode_view.mode_code_u8_field_155 = 1;
                } else {
                    sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_DEATH, NULL, 0);
                }
            } else if (subFlags184Word & 0x04000000) {
                sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_DEATH, &sithVehicleControls_PuppetCallback, 0);
                SITH_THING_FROM_ACTOR_SUB(pActorSub104)->puppet_mode_view.mode_code_u8_field_155 = 1;
            } else {
                if (damageTypeWord == 0x40000000) {
                    pSubObjE0 = F5_PTR(void, ((SithThing *)pThing)->pSubE0);
                    curHealth = -31.0f;
                    ((SithPuppetSubSlot *)pSubObjE0)->scaled_address_s16 = (s16) ((s8)(((SithPuppetSubSlot *)pSubObjE0)->puppet_subrecord_ptr_byte) + 8);
                }
                pWorldRowWord = world_row_u16_scaled_address((((SithThing *)pThing)->pAnimTable), (F5_PTR(SithPuppetSubSlot, ((SithThing *)pThing)->pSubE0)->scaled_address_s16), 0x15);
                if ((curHealth < -30.0f) && (*pWorldRowWord != -1)) {
                    sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_DEATH2, pfCallback, 0);
                } else {
                    sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_DEATH, pfCallback, 0);
                }
            }
        }
        if ((((SithThing *)pThing)->type) == 2) {
            if ((((SithThing *)pThing)->controlType) == (((SithThing *)pThing)->type)) {
                sithAI_Stop(pThing);
            }
            if ((((SithActorCombatState *)pActorSub104)->flags_view.flags) & 0x20) {
                if (SITH_THING_FROM_ACTOR_SUB(pActorSub104)->explodeTemplateIdx != 0) {
                    sithThing_CreateFromTemplate(sithTemplate_CacheLoadByIndex(SITH_THING_FROM_ACTOR_SUB(pActorSub104)->explodeTemplateIdx - 1), &((SithThing *)pThing)->pos, &((SithThing *)pThing)->orient, (((SithThing *)pThing)->inSector.sectorIndex), 0);
                    sithThing_DestroyThing(pThing);
                    return;
                }
            }
            if ((((SithActorCombatState *)pActorSub104)->flags_view.flags) & 0x40) {
                ((SithThing *)pThing)->physBuoyancy = 0.3f;
            }
            if ((((SithThing *)pThing)->flags3U.flags3) & SITH_PF_FLY) {
                sithActor_DestroyActor(pThing);
                return;
            }
            ((SithThing *)pThing)->msecLifeLeft = 0xBB8;
        }
    }
}
/* --- member 4: sithActor_SetHeadPYR --- */

void sithActor_SetHeadPYR(void *pThing, F5Vec3f *headAngles) {
    SithHeadAttachEntry *ptr = F5_PTR(SithHeadAttachEntry, ((SithThing *)pThing)->pAnimTable);
    ((SithThing *)pThing)->flags2U.flags2 &= ~SITH_AF_VIEWCENTRED;
    ((SithThing *)pThing)->head_pyr_vec_x.x = headAngles->x;
    ((SithThing *)pThing)->head_pyr_vec_x.y = headAngles->y;
    ((SithThing *)pThing)->head_pyr_vec_x.z = headAngles->z;
    if (ptr != NULL && (((SithThing *)pThing)->aux90U.aux90 & 7) == 1) {
        s32 i0 = ptr->head_joint_idx;
        s32 i1 = ptr->neck_joint_idx;
        s32 i3 = ptr->torso_joint_idx;
        s32 i6 = ptr->spine_joint_idx;
        s32 max_i = (*F5_PTR_LOAD(&((SithThing *)pThing)->aux88U.aux88p, u16) & 0x3F) - 1;
        aux88_attach_table_lazy_alloc((s8 *)&((SithThing *)pThing)->aux88U);
        if (i0 >= 0) {
            if (max_i >= i0) {
                F5Vec3f *arr = F5_PTR(F5Vec3f, ((SithThing *)pThing)->quetz_v1_or_vec3_array_ptr);
                arr[i0].x = headAngles->x * 0.5f;
                arr[i0].y = headAngles->y;
            }
        }
        if (i1 >= 0) {
            if (max_i >= i1) {
                F5_PTR(F5Vec3f, ((SithThing *)pThing)->quetz_v1_or_vec3_array_ptr)[i1].x = headAngles->x * 0.5f;
            }
        }
        if (i3 >= 0) {
            if (max_i >= i3) {
                F5_PTR(F5Vec3f, ((SithThing *)pThing)->quetz_v1_or_vec3_array_ptr)[i3].x = headAngles->x * 0.3f;
            }
        }
        if (i6 >= 0) {
            if (max_i >= i6) {
                F5_PTR(F5Vec3f, ((SithThing *)pThing)->quetz_v1_or_vec3_array_ptr)[i6].x = headAngles->x * 0.3f;
            }
        }
    }
}
/* --- member 5: sithActor_DestroyActor --- */

void sithActor_DestroyActor(s32 pThing) {
    (*F5_PTR(s32, pThing)) = (s32) ((*F5_PTR(s32, pThing)) | 0x200);
    sithThing_DetachAttachedThings(pThing);
    F5_PTR(SithThing, pThing)->type = 9;
    F5_PTR(SithThing, pThing)->controlType = 8;
    F5_PTR(SithThing, pThing)->msecLifeLeft = 0x7530;
    F5_PTR(SithThing, pThing)->flags3U.flags3_s = (F5_PTR(SithThing, pThing)->flags3U.flags3_s | (SITH_PF_USEGRAVITY | SITH_PF_ALIGNSURFACE | SITH_PF_FLOORSTICK)) & ~0x2980;
    sithPhysics_FindFloor(pThing, 0);
}

/* --- member 6: sithActor_DestroyCorpse --- */

void sithActor_DestroyCorpse(void *pThing) {
    if (((((SithThing *)pThing)->last_update_frame) + 1) == sithTime_curFrame) {
        (((SithThing *)pThing)->msecLifeLeft) = 0xBB8;
        return;
    }
    sithThing_DestroyThing(pThing, pThing);
}
/* --- member 7: sithActor_DamageRaftActor --- */
f32 sithActor_DamageRaftActor(void *pActor, s32 pPerpetrator, f32 damageFloat, s32 damageTypeArg)
{
  f32 raftDamageFloat;
  void *actorInfoBytesPtr;
  actorInfoBytesPtr = pActor + 0x104;
  if (((((u32) (((SithThing *)pActor)->flags2U.flags2_s)) >> 3) & 1) & (damageTypeArg != 0x80))
  {
    return 0.0f;
  }
  raftDamageFloat = SITH_THING_FROM_ACTOR_SUB(actorInfoBytesPtr)->endurance;
  if (!((100000.0f) <= raftDamageFloat))
  {
    SITH_THING_FROM_ACTOR_SUB(actorInfoBytesPtr)->endurance = (f32) (raftDamageFloat + damageFloat);
    if (damageTypeArg & 0x800000)
    {
      sithSoundClass_PlayModeFirst(pActor, SITHSOUNDCLASS_JUMPWOOD);
    }
    else
    {
      sithSoundClass_PlayModeFirst(pActor, SITHSOUNDCLASS_HITDAMAGED);
    }
    raftDamageFloat = SITH_THING_FROM_ACTOR_SUB(actorInfoBytesPtr)->endurance;
    if ((100000.0f) <= raftDamageFloat)
    {
      sithActor_KillActor(pActor, pPerpetrator, damageTypeArg);
    }
  }
  return damageFloat;
}
/* --- member 8: sithActor_SetDifficulty --- */


void sithActor_SetDifficulty(SithThing *actorObjPtr) {
    u8 typ;
    f32 scale;
    f32 val;

    if (actorObjPtr == 0) {
        return;
    }
    typ = actorObjPtr->type;
    if (typ != 2) {
        return;
    }
    if (actorObjPtr->controlType != typ) {
        return;
    }
    if (actorObjPtr->id_s32 == 0) {
        return;
    }
    scale = sith_ai_util_ai_float_table[g_engine_game_state.sel_bytes_u.mode_byte0];
    val = actorObjPtr->maxHealth * (scale > 1.17f ? 1.17f : scale);
    if (val < 1.0f) {
        actorObjPtr->health = 1.0f;
        return;
    }
    if (val > 1000.0f) {
        actorObjPtr->health = 1000.0f;
        return;
    }
    actorObjPtr->health = val;
}
/* --- member 9: sithActor_UpdateAimJoints --- */


void sithActor_UpdateAimJoints(void *thingPtrWord)
{
  SithAnimTableJointHdr *ptr = F5_PTR(SithAnimTableJointHdr, ((SithThing *)thingPtrWord)->pAnimTable);
  u8 slot_pad;
  s32 ok = 1;
  (void)&slot_pad;
  if (ptr != 0)
  {
    s32 i0 = ptr->joint_pitch_idx;
    s32 i1 = ptr->joint_yaw_idx;
    if (i1 < 0)
    {
      ok = 0;
    }
    if (ok)
    {
      aux88_attach_table_lazy_alloc(&((SithThing *)thingPtrWord)->aux88U);
      if (i0 >= 0)
      {
        F5_PTR(F5Vec3f, ((SithThing *)thingPtrWord)->quetz_v1_or_vec3_array_ptr)[i0].x = ((SithThing *)thingPtrWord)->head_pyr_vec_x.x;
      }
      if (i1 >= 0)
      {
        F5_PTR(F5Vec3f, ((SithThing *)thingPtrWord)->quetz_v1_or_vec3_array_ptr)[i1].y = ((SithThing *)thingPtrWord)->head_pyr_vec_x.y;
      }
    }
  }
}
/* --- member 10: sithActor_ActorCollisionHandler --- */
s32 sithActor_ActorCollisionHandler(void *pThingA, void *pThingB, s32 collisionProcessWordArg, u8 collisionProcessByteArg) {
    s32 aiBlockAAddr;
    s32 aiBlockBAddr;
    s32 ret;
    ret = sithCollision_ThingCollisionHandler(pThingA, pThingB, collisionProcessWordArg, collisionProcessByteArg);
    if (ret == 0) {
        return 0;
    }
    aiBlockAAddr = ((SithThing *)pThingA)->pAIControl;
    if (aiBlockAAddr != 0) {
        sithAI_EmitEvent(aiBlockAAddr, 4, pThingB);
    }
    aiBlockBAddr = ((SithThing *)pThingB)->pAIControl;
    if (aiBlockBAddr != 0) {
        sithAI_EmitEvent(aiBlockBAddr, 4, pThingA);
    }
    return ret;
}

/* --- member 11: sithActor_SurfaceCollisionHandler --- */
s32 sithActor_SurfaceCollisionHandler(s32 pThing, s32 *pSurfaceCollidedPtr, s32 pCollisionPtr) {
    s32 aiControlHandle;
    s32 collHitResult;

    aiControlHandle = F5_PTR(SithThing, pThing)->pAIControl;
    if (aiControlHandle == 0) {
        return 0;
    }
    if ((F5_PTR(SithThing, pThing)->flags3U.flags3_s & SITH_PF_MINECAR) && ((f32)F5_PTR(SithThing, pThing)->movesizeU.movesize * F5_INV_FX12_F > 0.3f)) {
        return 0;
    }
    collHitResult = sithCollision_HandleThingHitSurface(pThing, pSurfaceCollidedPtr, pCollisionPtr);
    if (collHitResult != 0) {
        if (*pSurfaceCollidedPtr & 1) {
            sithAI_EmitEvent(aiControlHandle, 0x100000, pSurfaceCollidedPtr);
        } else {
            sithAI_EmitEvent(aiControlHandle, 0x200, pSurfaceCollidedPtr);
        }
    }
    return collHitResult;
}
