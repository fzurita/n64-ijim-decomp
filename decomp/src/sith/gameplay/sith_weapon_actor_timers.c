/* MATCHING TIER-1 GROUP TU (25 fns): sithCogFunction_SetMountWait + sithCogFunction_SetAimWait + sithCogFunction_SetWeaponModel + sithCogFunction_ResetWeaponModel + sithCogFunction_ActivateWeapon + sithCogFunction_DeactivateWeapon + sithCogFunction_DeactivateCurrentWeapon + sithCogFunction_SetFireWait + sithCogFunction_FireProjectile + sithCogFunction_GetLastPistol + sithCogFunction_SelectWeapon + sithCogFunction_GetLastRifle + sithCogFunction_ShowWeaponPrompt + sithCogFunction_SetHintSolved + sithCogFunction_GetHintSolved + sithCogFunction_SetHintUnsolved + sithWorld_setBackdropTint + sithWorld_clearBackdropTint + sithCogFunction_FindNewSectorFromThing + sithCogFunction_GetDifficulty + sithTime_getLevelTime + jonesCog_SetDifficulty + sithCogFunction_CreateEffectTrail + sithCogFunction_AttachActorToWorldSlot + sithCog_setViewportFlashMask
   union 0x4108de64..0x4108e4e8 (1668 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "f5_ovl_gs_types.h"

/* --- member 0 (head): sithCogFunction_SetMountWait --- */
/* @rodata_f32 0xbf800000=kRodata_arm_global_timer_latch_if_player_and_dur_neg_one_f32 */

extern void sithWeapon_SetMountWait(f32 arg0);

extern void sithWeapon_SetAimWait(void *arg0, f32 arg1);
extern s32 sithWeapon_SetWeaponModel();
extern u32 slot_desc_res_ptr;
extern s32 sithWeapon_ResetWeaponModel();
extern void sithWeapon_ActivateWeapon(void *arg0, f32 arg1);
extern f32 sithWeapon_DeactivateWeapon(void *arg0);
extern int sithWeapon_DeactivateCurrentWeapon();
extern void sithWeapon_SetFireWait(SithThing *, f32);
extern void *sithWeapon_FireProjectile(void *, void *, u16, s32, void *, void *, f32, s32, f32, f32);
extern s32 slot_state_tbl_ptr;
extern s32 sithWeapon_SelectWeapon();
extern s32 sithInventory_IsWeapon();
extern s32 sithSoundClass_PlayModeRandomEx();
extern u32 world_ptr;
extern F5_PTR_CELL(s32) cur_actor_ptr;
extern s32 g_sithOverlayMap_minUnseenHintIdx;
extern void sithFX_UpdateSpriteTintPulse();
extern u32 sithCollision_FindSectorAtThing(u32, void *, u32, f32);
extern s32 sithSector_GetSectorIndex();
extern EngineGameState g_engine_game_state;
extern f32 time_accum_f;
extern u8 hud_config_dirty_flag;
extern s32 anim_move_sequencer_entry_alloc(u32, u32, f32, f32, u32, u32, u32, u32, u8);
extern s32 sithFX_LinkActorSubrecordSlot();

void sithCogFunction_SetMountWait(f32 durationFloat, s32 unusedArg1, s32 latchCtxPtrWord) {
    if (latchCtxPtrWord != 0) {
        if (((F5_PTR(SithThing, latchCtxPtrWord)->type) == 0xA) & ((-1.0f) <= durationFloat)) {
            sithWeapon_SetMountWait(durationFloat);
        }
    }
}

/* --- member 1: sithCogFunction_SetAimWait --- */
/* @rodata_f32 0xbf800000=kRodata_stamp_thing_deadline_if_player_or_actor_neg_one_f32 */

void sithCogFunction_SetAimWait(s32 unusedSender, f32 deadlineDeltaSec, void *pThing) {
    if ((pThing != NULL) & ((-1.0f) <= deadlineDeltaSec)) {
        u8 thingTypeByte = *((u8 *)&((SithThing *)pThing)->type);
        if ((thingTypeByte == 0xA) | (thingTypeByte == 2)) {
            sithWeapon_SetAimWait(pThing, deadlineDeltaSec);
        }
    }
}

/* --- member 2: sithCogFunction_SetWeaponModel --- */

void sithCogFunction_SetWeaponModel(u32 unusedSender,int slot_index,SithThing *interact_target)

{
  if (((interact_target != NULL) &&
      (interact_target->type == SITH_THING_PLAYER || interact_target->type == SITH_THING_ACTOR)) &&
     (F5_PTR(SithInventoryType, slot_desc_res_ptr)[slot_index].mesh_idx != -1)) {
    sithWeapon_SetWeaponModel(interact_target,slot_index);
  }
  return;
}

/* --- member 3: sithCogFunction_ResetWeaponModel --- */

void sithCogFunction_ResetWeaponModel(u32 unusedSender,SithThing *msg_ptr)

{
  if ((msg_ptr != NULL) && (msg_ptr->type == SITH_THING_PLAYER || msg_ptr->type == SITH_THING_ACTOR)) {
    sithWeapon_ResetWeaponModel(msg_ptr);
  }
  return;
}

/* --- member 4: sithCogFunction_ActivateWeapon --- */

void sithCogFunction_ActivateWeapon(s32 unusedArg0, f32 timerDurationFloat, void *thingPtrWord) {
    if (((thingPtrWord != NULL) & (timerDurationFloat >= 0.0f))) {
        sithWeapon_ActivateWeapon(thingPtrWord, timerDurationFloat);
    }
}

/* --- member 5: sithCogFunction_DeactivateWeapon --- */
/* @rodata_f32 0xbf800000=kRodata_get_thing_timer_elapsed_or_last_result_neg_one_f32 */

f32 sithCogFunction_DeactivateWeapon(s32 unusedSender, void *pThing) {
    if (pThing != NULL) {
        return sithWeapon_DeactivateWeapon(pThing);
    }
    return (-1.0f);
}

/* --- member 6: sithCogFunction_DeactivateCurrentWeapon --- */

void sithCogFunction_DeactivateCurrentWeapon(u32 unusedArg1,void *target)

{
  if (target != NULL) {
    sithWeapon_DeactivateCurrentWeapon(target);
  }
  return;
}

/* --- member 7: sithCogFunction_SetFireWait --- */
/* @rodata_f32 0xbf800000=kRodata_stamp_thing_deadline_scaled_if_above_thr_neg_one_f32 */
void sithCogFunction_SetFireWait(s32 unusedSender, f32 duration, SithThing *pThing) {
    if (pThing != NULL) {
        if (pThing->type == SITH_THING_PLAYER || pThing->type == SITH_THING_ACTOR) {
            if (duration >= -1.0f) {
                sithWeapon_SetFireWait(pThing, duration);
            }
        }
    }
}

/* --- member 8: sithCogFunction_FireProjectile --- */

s32 sithCogFunction_FireProjectile(s32 unusedSender, f32 autoAimFovZFloat, f32 autoAimFovXFloat, s32 fireFlags, f32 extraFloat, void *pAimErrorVec, void *pFireOffsetVec, s32 puppetSubMode, u16 fireSoundHandleU16, void *pProjectileTemplateThing, void *pShooterThing)
{
  s32 projectileThingIdxOrMinus1;
  s32 projectileIdxOrMinus1;
  void *pProjectileThing;
 do {
     projectileThingIdxOrMinus1 = -1;
 } while (0);
  if (pShooterThing != NULL)
  {
    pProjectileThing = sithWeapon_FireProjectile(pShooterThing, pProjectileTemplateThing, fireSoundHandleU16, puppetSubMode, pFireOffsetVec, pAimErrorVec, extraFloat, fireFlags, autoAimFovXFloat, autoAimFovZFloat);
    projectileIdxOrMinus1 = -1;
    if (pProjectileThing != NULL)
    {
      projectileIdxOrMinus1 = ((SithThing *)pProjectileThing)->idx;
    }
    projectileThingIdxOrMinus1 = projectileIdxOrMinus1;
  }
  return projectileThingIdxOrMinus1;
}

/* --- member 9: sithCogFunction_GetLastPistol --- */

s16 sithCogFunction_GetLastPistol(void)
{
  slot_state_tbl_ptr++;
  slot_state_tbl_ptr--;
  return (s16)F5_PTR(SithInventorySlotTable, slot_state_tbl_ptr)->slot_state_tbl_ptr_word;
}

/* --- member 10: sithCogFunction_SelectWeapon --- */

s32 sithCogFunction_SelectWeapon(s32 unusedSender, s32 weaponIndex, void *pThing) {
    u8 thingTypeByte;

    if (pThing != NULL) {
        thingTypeByte = (((SithThing *)pThing)->type);
        if (((thingTypeByte == 0xA) | (thingTypeByte == 2)) != 0) {
            if (sithInventory_IsWeapon(weaponIndex) != 0) {
                return sithWeapon_SelectWeapon(pThing, weaponIndex);
            }
        }
    }
    return 0;
}

/* --- member 11: sithCogFunction_GetLastRifle --- */

s16 sithCogFunction_GetLastRifle(void)
{
  slot_state_tbl_ptr++;
  slot_state_tbl_ptr--;
  return (s16)F5_PTR(SithInventorySlotTable, slot_state_tbl_ptr)->state_word_6;
}

/* --- member 12: sithCogFunction_ShowWeaponPrompt --- */
/* @rodata_f32 0x3fc00000=world_fields_timer_seconds */

void sithCogFunction_ShowWeaponPrompt(s32 unusedSender, s32 worldField3a0Value) {
    s32 pCurActorThing;
    void *pWorldSubBlock8c;

    pCurActorThing = *F5_PTR_GET(cur_actor_ptr, s32);
    sithSoundClass_PlayModeRandomEx(pCurActorThing, SITHSOUNDCLASS_RESERVED1);
    sithWeapon_SelectWeapon(pCurActorThing, 3);
    pWorldSubBlock8c = (F5_PTR_LOAD(((s8 *)(world_ptr) + (0x8C)), void));
    ((Rs3dHudSlotBarWorld *)pWorldSubBlock8c)->hud_flash_state = worldField3a0Value;
    ((Rs3dHudSlotBarWorld *)pWorldSubBlock8c)->hud_flash_timer = (f32) 1.5f;
}

/* --- member 13: sithCogFunction_SetHintSolved --- */

void sithCogFunction_SetHintSolved(s32 unusedArg0, void *thingPtr) {
    if ((thingPtr != NULL) && ((((SithThing *)thingPtr)->type) == 0xC)) {
        (((SithThing *)thingPtr)->entry_flags_word) = (f32) ((s32) (((SithThing *)thingPtr)->entry_flags_word) | 0x4000);
    }
}
/* --- member 14: sithCogFunction_GetHintSolved --- */

s32 sithCogFunction_GetHintSolved(s32 unusedArg0, void *thingPtr) {
    if ((thingPtr != NULL) && ((((SithThing *)thingPtr)->type) == 0xC)) {
        return ((u32) (s32) (((SithThing *)thingPtr)->entry_flags_word) >> 0xE) & 1;
    }
    return -1;
}
/* --- member 15: sithCogFunction_SetHintUnsolved --- */


s32 sithCogFunction_SetHintUnsolved(s32 unusedArg0, SithThing *seedEntryPtr) {
    s32 entryFlagsWord;
    s32 worldEntryCount;
    s32 thingIdx;
    s32 minHintIdx;
    u32 unflaggedFlagsWord;
    u32 minHintOrder;

    minHintIdx = 0xFA000;
    minHintOrder = 0xFA000;
    if (seedEntryPtr != NULL) {
        thingIdx = 0;
        if (seedEntryPtr->type == SITH_THING_HINT) {
            seedEntryPtr->entry_flags_word = (f32) ((s32) seedEntryPtr->entry_flags_word & ~0x4000);
            worldEntryCount = ((WorldCtx *)world_ptr)->thing_high;
            if (worldEntryCount >= 0) {
                do {
                    SithThing *elem = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[thingIdx];
                    if (elem->type == SITH_THING_HINT) {
                        entryFlagsWord = (s32) elem->entry_flags_word;
                        if (!(entryFlagsWord & 0x4000)) {
                            unflaggedFlagsWord = entryFlagsWord & 0xFFFF3FFF;
                            if (unflaggedFlagsWord < minHintOrder) {
                                minHintOrder = unflaggedFlagsWord;
                                minHintIdx = thingIdx;
                            }
                        }
                    }
                    thingIdx += 1;
                } while (worldEntryCount >= thingIdx);
            }
            g_sithOverlayMap_minUnseenHintIdx = minHintIdx;
            return minHintIdx != 0xFA000;
        }
    }
    return 0;
}
/* --- member 16: sithWorld_setBackdropTint --- */

void sithWorld_setBackdropTint(s32 unusedSender, s32 tintByteValue, s32 tintInfoWord) {
    void *world80SubRecPtr;

    world80SubRecPtr = (F5_PTR_LOAD(((s8 *)(world_ptr) + (0x80)), void));
    ((WorldGlowCtx *)world80SubRecPtr)->glow_emitter_ptr = tintInfoWord;
    ((WorldGlowCtx *)world80SubRecPtr)->pulse_active = (s8) tintByteValue;
    sithFX_UpdateSpriteTintPulse(tintInfoWord);
}
/* --- member 17: sithWorld_clearBackdropTint --- */

void sithWorld_clearBackdropTint(void) {
    void *linked_rec_ptr_at_80;

    linked_rec_ptr_at_80 = (F5_PTR_LOAD(((s8 *)(world_ptr) + (0x80)), void));
    ((WorldGlowCtx *)linked_rec_ptr_at_80)->glow_fade_t = 0;
    ((WorldGlowCtx *)linked_rec_ptr_at_80)->glow_emitter_ptr = 0;
}
/* --- member 18: sithCogFunction_FindNewSectorFromThing --- */

u32
sithCogFunction_FindNewSectorFromThing(u32 unusedSender,u32 lookup_query_key,SithThing *state_block_rec_ptr)

{
  int hit_result;
  u32 mapped_result;
  
  if (state_block_rec_ptr != NULL) {
    if ((state_block_rec_ptr->inSector.pInSector != 0) &&
       (hit_result = sithCollision_FindSectorAtThing
                               (state_block_rec_ptr->inSector.pInSector,&state_block_rec_ptr->pos,
                                lookup_query_key,0), hit_result != 0)) {
      mapped_result = sithSector_GetSectorIndex(hit_result);
      return mapped_result;
    }
  }
  return 0xffffffff;
}

/* --- member 19: sithCogFunction_GetDifficulty --- */

u8 sithCogFunction_GetDifficulty(void) {
    return g_engine_game_state.sel_bytes_u.mode_byte0;
}

/* --- member 20: sithTime_getLevelTime --- */

f32 sithTime_getLevelTime(void) {
    return time_accum_f;
}

/* --- member 21: jonesCog_SetDifficulty --- */

void jonesCog_SetDifficulty(s32 unusedArg0, s32 difficultyField20Word, s32 difficultyField10Word) {
    hud_config_dirty_flag = 0;
    if (difficultyField20Word == g_engine_game_state.difficulty20 && difficultyField10Word == g_engine_game_state.difficulty10) {
        return;
    }
    g_engine_game_state.difficulty20 = (u8) difficultyField20Word;
    g_engine_game_state.difficulty10 = difficultyField10Word;
    hud_config_dirty_flag = 1;
}

/* --- member 22: sithCogFunction_CreateEffectTrail --- */

s32 sithCogFunction_CreateEffectTrail(SithCogMsgNode *obj_ptr,u8 fwd_a,u32 fwd_b,u32 fwd_c,u32 fwd_d,
                 f32 fwd_e,f32 fwd_f,u32 fwd_g,u32 fwd_h)

{
  return anim_move_sequencer_entry_alloc(fwd_h,fwd_g,fwd_f,fwd_e,fwd_d,fwd_c,obj_ptr->cog_id,fwd_b,fwd_a);
}

/* --- member 23: sithCogFunction_AttachActorToWorldSlot --- */

void sithCogFunction_AttachActorToWorldSlot(u32 unusedArg1,u32 fwd_arg3,u32 fwd_arg2,u32 fwd_arg1)

{
  sithFX_LinkActorSubrecordSlot(fwd_arg1,fwd_arg2,fwd_arg3);
  return;
}

/* --- member 24: sithCog_setViewportFlashMask --- */

void sithCog_setViewportFlashMask(s32 unusedArg0, s8 byte_value_to_store_at_c2) {
    F5_PTR(Rs3dScreenTintFlashObj, ((WorldCtx *)world_ptr)->screen_tint_state)->mode_code_u8 = (u8)byte_value_to_store_at_c2;
}