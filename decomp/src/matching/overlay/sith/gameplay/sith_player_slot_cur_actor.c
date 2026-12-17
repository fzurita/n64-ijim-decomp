/* MATCHING TIER-1 GROUP TU (17 fns): jonesCog_InventoryItemChanged + sithCogFunctionThing_GetInventoryMinimum + sithCogFunctionThing_GetInventory + sithCogFunctionThing_SetInventory + sithCogFunctionThing_GetInventoryCog + sithCogFunctionPlayer_SetInvAvailable + sithCogFunctionThing_ChangeInventory + sithCogFunctionThing_TakeItem + sithCogFunctionPlayer_GetCurItem + sithCogFunction_SetCurWeapon + sithCogFunction_GetCurWeapon + sithCogFunction_DeselectWeaponWait + sithCogFunction_DeselectWeapon + sithCogFunctionPlayer_SetSwimmingInventory + sithCogFunctionPlayer_IsItemFound + sithCogFunctionPlayer_SetInvDisabled + sithCogFunctionPlayer_ResetInventory
   union 0x4108f5d0..0x4108fac8 (1272 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"

/* --- member 0 (head): jonesCog_InventoryItemChanged --- */

extern int JonesHud_InventoryItemChanged();

extern f32 sithInventory_GetInventoryMinimum();
#ifdef PC_PORT
extern s16 sithInventory_GetInventory(u32);
#else
extern s32 sithInventory_GetInventory(u32);
#endif
extern void sithInventory_SetInventory(s32 arg0, s32 arg1, f32 arg2);
extern u16 *sithInventory_GetTypeChecked();
#ifdef PC_PORT
extern s16 sithInventory_ChangeInventory(s32 arg0, s32 arg1, f32 arg2);
#else
extern s32 sithInventory_ChangeInventory(s32 arg0, s32 arg1, f32 arg2);
#endif
extern s32 level_treasure_mark_found();
extern s32 sithCog_ThingSendMessageEx();
extern void sithThing_DestroyThing();
extern F5_PTR_CELL(s32) cur_actor_ptr;
#ifdef PC_PORT
extern s16 sithInventory_GetCurrentItem();
#else
extern s32 sithInventory_GetCurrentItem();
#endif
extern s32 sithInventory_SetCurrentWeapon();
extern s32 sithInventory_GetCurrentWeapon();
extern void sithWeapon_SaveDeselectedWeapon();
extern void hud_icons_dim_flag_set_bind();
extern s32 sithInventory_SetSwimmingInventory();
extern s32 sithInventory_SetInventoryDisabled();
extern u32 world_ptr;
extern s32 slot_state_tbl_ptr;
extern void sithThing_ResetSwapList(void *);
extern void sithInventory_ResetInventory(void *);

void jonesCog_InventoryItemChanged(u32 unusedArg1,u32 forward_arg)

{
  JonesHud_InventoryItemChanged(forward_arg);
  return;
}

/* --- member 1: sithCogFunctionThing_GetInventoryMinimum --- */
/* @rodata_f32 0xbf800000=kRodata_get_slot_desc_min_val_float_for_player_t_neg_one_f32 */

f32 sithCogFunctionThing_GetInventoryMinimum(s32 unusedSender, s32 slotIndex, void *pPlayerThing) {
    if ((pPlayerThing != NULL) && ((((SithThing *)pPlayerThing)->type) == 0xA)) {
        return sithInventory_GetInventoryMinimum(slotIndex);
    }
    return (-1.0f);
}

/* --- member 2: sithCogFunctionThing_GetInventory --- */

f32 sithCogFunctionThing_GetInventory(s32 unusedSender, u32 slotIndex, SithThing *pPlayerThing) {
    if (pPlayerThing != NULL && pPlayerThing->type == 0xA) {
        if (slotIndex < 0x80U) {
            return (f32)sithInventory_GetInventory(slotIndex);
        }
    }
    return 0.0f;
}

/* --- member 3: sithCogFunctionThing_SetInventory --- */

void sithCogFunctionThing_SetInventory(s32 unusedArg0, f32 slotStateFloatVal, s32 slotStateValueWord, s32 thingPtrWord) {
    if (thingPtrWord != 0) {
        if ((F5_PTR(SithThing, thingPtrWord)->type) == 0xA) {
            if ((u32) slotStateValueWord < 0x80U) {
                sithInventory_SetInventory(thingPtrWord, slotStateValueWord, slotStateFloatVal);
            }
        }
    }
}

/* --- member 4: sithCogFunctionThing_GetInventoryCog --- */

s32 sithCogFunctionThing_GetInventoryCog(s32 cogKeyResult, s32 slotIndex, s32 pPlayerThing)
{
  s32 pSlotDescEntryPtr;
  void *pCogKeyRec;
  if (pPlayerThing != 0)
  {
    if ((F5_PTR(SithThing, pPlayerThing)->type) == 0xA)
    {
      pSlotDescEntryPtr = sithInventory_GetTypeChecked(slotIndex);
      if (((((u32) slotIndex) >= 0x80U) | (pSlotDescEntryPtr == 0)) == 0)
      {
        pCogKeyRec = F5_PTR_LOAD((((s8 *) ((u32)pSlotDescEntryPtr)) + 0xC), void);
        cogKeyResult = -1U;
        if (pCogKeyRec != NULL)
        {
          cogKeyResult = (((SithCogMsgNode *)pCogKeyRec)->cog_id);
        }
        return (s32) cogKeyResult;
      }
    }
    return -1;
  }
  return -1;
}

/* --- member 5: sithCogFunctionPlayer_SetInvAvailable --- */

void sithCogFunctionPlayer_SetInvAvailable(void) {

}

/* --- member 6: sithCogFunctionThing_ChangeInventory --- */
f32 sithCogFunctionThing_ChangeInventory(s32 unusedSender, f32 slotAddValueFloat, s32 slotIndex, s32 pPlayerThing) {
    if (pPlayerThing != 0) {
        if ((F5_PTR(SithThing, pPlayerThing)->type) == 0xA) {
            if ((u32)slotIndex < 0x80U) {
                return (f32)sithInventory_ChangeInventory(pPlayerThing, slotIndex, slotAddValueFloat);
            }
        }
    }
    return 0.0f;
}

/* --- member 7: sithCogFunctionThing_TakeItem --- */

void sithCogFunctionThing_TakeItem(s32 unusedArg0, s32 actorThingPtrWord, s32 destroyTargetPtrWord) {
    if (((destroyTargetPtrWord != 0) & (actorThingPtrWord != 0)) && ((F5_PTR(SithThing, destroyTargetPtrWord)->type) == 5) && (actorThingPtrWord == *F5_PTR_GET(cur_actor_ptr, s32))) {
        sithCog_ThingSendMessageEx(destroyTargetPtrWord, actorThingPtrWord, 0x1A, 0, 0, 0, 0);
    }
    if (destroyTargetPtrWord != 0) {
        sithThing_DestroyThing(destroyTargetPtrWord);
        level_treasure_mark_found(destroyTargetPtrWord);
    }
}

/* --- member 8: sithCogFunctionPlayer_GetCurItem --- */

s32 sithCogFunctionPlayer_GetCurItem(s32 unusedSender, void *pPlayerThing) {
    if (pPlayerThing != NULL) {
        if ((((SithThing *)pPlayerThing)->type) == 0xA) {
            return sithInventory_GetCurrentItem();
        }
    }
    return -1;
}

/* --- member 9: sithCogFunction_SetCurWeapon --- */

void sithCogFunction_SetCurWeapon(u32 unusedSender, u32 evt_payload, SithThing *evt_rec_ptr)
{
  if ((evt_rec_ptr != NULL) && (((unsigned long) 10) == ((s8)evt_rec_ptr->type)))
  {
    sithInventory_SetCurrentWeapon(evt_payload);
  }
  return;
}

/* --- member 10: sithCogFunction_GetCurWeapon --- */

s32 sithCogFunction_GetCurWeapon(s32 unusedSender, void *pPlayerThing) {
    if (pPlayerThing != NULL) {
        if ((((SithThing *)pPlayerThing)->type) == 0xA) {
            return sithInventory_GetCurrentWeapon(pPlayerThing);
        }
    }
    return -1;
}

/* --- member 11: sithCogFunction_DeselectWeaponWait --- */

void sithCogFunction_DeselectWeaponWait(SithCogWaitRecord *state_ctx, SithThing *msg_ptr)
{
  if (((msg_ptr != NULL) && (msg_ptr->type == 10)) && (msg_ptr->curWeaponID != 0))
  {
    state_ctx->wait_mode = 9;
    state_ctx->target_ptr = (s32)msg_ptr;
    sithWeapon_SaveDeselectedWeapon(msg_ptr);
  }
  return;
}

/* --- member 12: sithCogFunction_DeselectWeapon --- */

int sithCogFunction_DeselectWeapon(u32 unusedSender,SithThing *actor_rec_ptr)

{
  int state_byte_val;
  
  if (actor_rec_ptr == NULL) {
    state_byte_val = -1;
  }
  else {
    sithWeapon_SaveDeselectedWeapon(actor_rec_ptr);
    state_byte_val = (int)actor_rec_ptr->curWeaponID;
  }
  return state_byte_val;
}

/* --- member 13: sithCogFunctionPlayer_SetSwimmingInventory --- */

void sithCogFunctionPlayer_SetSwimmingInventory(s32 unusedArg0, s32 weaponSlotStateByteValue, void *weaponSlotRecPtrWord) {
    s32 maskedSlotStateByteValue;

    maskedSlotStateByteValue = weaponSlotStateByteValue & 0xFF;
    if (weaponSlotRecPtrWord != NULL) {
        if ((((SithThing *)weaponSlotRecPtrWord)->type) == 0xA) {
            sithInventory_SetSwimmingInventory(weaponSlotRecPtrWord, maskedSlotStateByteValue);
            if (maskedSlotStateByteValue == 0) {
                sithInventory_SetInventoryDisabled(7, 0);
                sithInventory_SetInventoryDisabled(0x5D, 0);
                sithInventory_SetInventoryDisabled(0x5E, 0);
            }
        }
    }
    hud_icons_dim_flag_set_bind(((WorldCtx *)(F5_PTR_LOAD(((s32)&world_ptr), void)))->sprite_tex, maskedSlotStateByteValue == 0);
}

/* --- member 14: sithCogFunctionPlayer_IsItemFound --- */

s32 sithCogFunctionPlayer_IsItemFound(s32 unusedArg0, s32 slotIndexWord)
{
  void *slotStatePtr;
  int slotStateOffsetWord;
  slotStateOffsetWord = (slotIndexWord * 4) + 8;
  slotStatePtr = F5_PTR(void, slot_state_tbl_ptr + slotStateOffsetWord);
  if (NULL != slotStatePtr)
  {
    return (((SlotState *)slotStatePtr)->flags >> 3) & 1;
  }
  return 0;
}

/* --- member 15: sithCogFunctionPlayer_SetInvDisabled --- */

void sithCogFunctionPlayer_SetInvDisabled(u32 unusedSender, u8 evt_payload, int slot_idx, SithThing *evt_rec_ptr)
{
  if ((evt_rec_ptr != NULL) && ((((s8)evt_rec_ptr->type) == (10 & 0xFFFFFFFF)) && (slot_idx < 0x80)))
  {
    sithInventory_SetInventoryDisabled(slot_idx, evt_payload);
    return;
  }
}

/* --- member 16: sithCogFunctionPlayer_ResetInventory --- */
void sithCogFunctionPlayer_ResetInventory(s32 unusedSender, void *pPlayerThing) {
    s32 slotStateIdx;
    if (pPlayerThing != 0 && ((SithThing *)pPlayerThing)->type == 0xA) {
        sithInventory_ResetInventory(pPlayerThing);
        if (((SithThing *)pPlayerThing)->swapEntries != 0) {
            sithThing_ResetSwapList(pPlayerThing);
        }
        for (slotStateIdx = 0; slotStateIdx < 0xB; slotStateIdx++) {
            u8 *pSlotStateByte = (F5_PTR_LOAD((&slot_state_tbl_ptr), u8)) + 0x10 + slotStateIdx * 4;
            if (pSlotStateByte != 0) {
                pSlotStateByte[2] &= 0xF7;
            }
        }
    }
}