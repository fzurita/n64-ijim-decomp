/* MATCHING TIER-1 GROUP TU (23 fns): sithInventory_ChangeInventory + sithInventory_SetInventory + sithInventory_SetSwimmingInventory + sithInventory_SelectItem + sithInventory_GetType + sithInventory_GetCurrentWeapon + sithInventory_SetCurrentWeapon + sithInventory_GetCurrentItem + sithInventory_SetCurrentItem + sithInventory_GetInventory + sithInventory_SetInventoryAvailable + sithInventory_IsInventoryActivated + sithInventory_IsInventoryAvailable + sithInventory_SetInventoryDisabled + sithInventory_IsWeapon + sithInventory_GetInventoryMinimum + sithInventory_SetInventoryFlags + sithInventory_GetInventoryFlags + sithInventory_ClearInventoryFlags + sithInventory_InitInventory + sithInventory_GetSlotEntry + sithInventory_GetTypeChecked + sithInventory_ResetInventory
   union 0x4108ae00..0x4108b714 (2324 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithInventory_ChangeInventory --- */
/* match_v100: prof=gcc295_fpfix_o2_r4k_asn64 */

extern void hud_expired_slots_clear_bind(s32 arg0);
extern s32 sithCog_SendMessageEx();

extern u32 world_ptr;
extern s32 slot_state_tbl_ptr;
extern u32 slot_desc_res_ptr;

extern s32 sithInventory_IsInventoryAvailable();
extern u32 sithInventory_GetType();
extern s32 fmt_snprintf();
extern void *res_load_by_name();
extern void sithInventory_ResetInventory();
extern s32 mode_cell_ptr;
extern s32 sithInventory_szLevelInvPathFmt;

s16 sithInventory_ChangeInventory(SithThing *pThing, s32 slotIdx, f32 deltaFloat) {
    f32 oldValueFloat;
    s32 newValueInt;
    u16 bound;
    s32 clampedValue;
    u8 slotFlagsByte;
    SlotDescRec *pSlotDesc;
    SlotEntry *pSlotState;

    pSlotDesc = &((SlotDescRec *)slot_desc_res_ptr)[slotIdx];
    if ((slot_state_tbl_ptr == 0) || (!(pSlotDesc->flags & 1))) {
        return 0;
    }
    pSlotState = &F5_PTR(SithInventorySlotTable, slot_state_tbl_ptr)->entries[slotIdx];
    oldValueFloat = (f32)(s32)pSlotState->val;
    newValueInt = (s32)(oldValueFloat + deltaFloat);
    pSlotState->val = (s16)newValueInt;
    bound = pSlotDesc->min_val;
    if (((s16)newValueInt) < ((s32)bound)) {
        goto set_bound;
    }
    bound = pSlotDesc->max_val;
    clampedValue = (s16)newValueInt;
    if (clampedValue > ((s32)bound)) {
        goto set_bound;
    }
after_clamp:
    pSlotState->val = (s16)clampedValue;
    if (oldValueFloat != ((f32)((s16)clampedValue))) {
        if (pSlotDesc->pCog != 0) {
            sithCog_SendMessageEx(F5_PTR(void, pSlotDesc->pCog), 0x14, 0, 0, 3, (s32)pThing->idx, slotIdx, 0, 0, 0, 0);
        }
        slotFlagsByte = pSlotState->flags | 1;
        pSlotState->flags = slotFlagsByte;
        if (!(slotFlagsByte & 8)) {
            pSlotState->flags = (u8)(slotFlagsByte | 8);
        }
        hud_expired_slots_clear_bind(((WorldCtx *)world_ptr)->sprite_tex);
    }
    return pSlotState->val;
set_bound:
    clampedValue = bound;
    goto after_clamp;
}

/* --- member 1: sithInventory_SetInventory --- */
/* imp_v109: prof=gcc295_w32_o2_r4k_asn64 size=312/312 ex=252/312 dw=12 */
/* imp_v100: prof=gcc295_w32_o2_r4k_asn64 ex=296/312 dw=45 */


s16 sithInventory_SetInventory(SithThing *pSlotOwnerObj, s32 slotIdx, f32 slotValFloat)
{
    SlotDescRec *desc = &((SlotDescRec *)slot_desc_res_ptr)[slotIdx];
    SlotState *state;
    f32 old_f;
    s32 val;
    s32 new_val;

    if (((F5_PTR_LOAD((&slot_state_tbl_ptr), SlotStateTbl)) == 0) || !(desc->flags & 1))
    {
        return 0;
    }

    state = &(F5_PTR_LOAD((&slot_state_tbl_ptr), SlotStateTbl))->slots[slotIdx];
    old_f = (f32)state->val;
    state->val = (s32)slotValFloat;
    state->val = (state->val < desc->min_val) ? desc->min_val : ((state->val > desc->max_val) ? desc->max_val : state->val);
    if (old_f != (f32)state->val)
    {
        if (F5_PTR(void, desc->pCog) != 0)
        {
            sithCog_SendMessageEx(F5_PTR(void, desc->pCog), 0x14, 0, 0, 3, pSlotOwnerObj->idx, slotIdx, 0, 0, 0, 0);
        }
        state->flags |= 1;
        if (!(state->flags & 8))
        {
            state->flags |= 8;
        }
        hud_expired_slots_clear_bind(((s32)((WorldCtx *)world_ptr)->sprite_tex));
    }
    return state->val;
}
/* --- member 2: sithInventory_SetSwimmingInventory --- */
/* match_v100: prof=gcc295_fpfix_o2_r4k_asn64 */


static inline void sithInventory_SetInventoryDisabledInline(u32 idx, u8 enable) {
    SlotDescRec *desc = &((SlotDescRec *)slot_desc_res_ptr)[idx];
    SithInventorySlotTable *tbl = (F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable));
    if (tbl != NULL && (desc->flags & 1)) {
        SlotEntry *entry = &tbl->entries[idx];
        if (enable) {
            entry->flags |= 0x10;
        } else {
            entry->flags &= ~0x10;
        }
    }
}

void sithInventory_SetSwimmingInventory(s32 unusedActorPtrArg, u8 setFlagByteArg) {
    u32 i;

    for (i = 1; i < 19; i++) {
        sithInventory_SetInventoryDisabledInline(i, !setFlagByteArg);
    }

    sithInventory_SetInventoryDisabledInline(47, !setFlagByteArg);

    for (i = 50; i < 122; i++) {
        sithInventory_SetInventoryDisabledInline(i, !setFlagByteArg);
    }
}

/* --- member 3: sithInventory_SelectItem --- */

void sithInventory_SelectItem(void *thingPtr, s32 newSlotIndex) {
    s16 oldSlotIndex;
    s32 *desc;

    if ((newSlotIndex >= 0) && (sithInventory_IsInventoryAvailable(newSlotIndex) != 0)) {
        oldSlotIndex = *(F5_PTR_LOAD((&slot_state_tbl_ptr), s16));
        desc = sithInventory_GetType(oldSlotIndex);
        if (desc[3] != 0) {
            sithCog_SendMessageEx(desc[3], 0x12, 1, oldSlotIndex, 3, ((SithThing *)thingPtr)->idx, 0, 0, 0, 0, 0);
        }
        desc = sithInventory_GetType(newSlotIndex);
        if (desc[3] != 0) {
            sithCog_SendMessageEx(desc[3], 0x11, 1, newSlotIndex, 3, ((SithThing *)thingPtr)->idx, 0, 0, 0, 0, 0);
        }
        *F5_PTR_LOAD((&slot_state_tbl_ptr), s16) = newSlotIndex;
    }
}

/* --- member 4: sithInventory_GetType --- */

u32 sithInventory_GetType(int slot_idx)

{
  return slot_desc_res_ptr + slot_idx * 0x10;
}

/* --- member 5: sithInventory_GetCurrentWeapon --- */

s32 sithInventory_GetCurrentWeapon(SithThing *thing)
{
  s32 selected_value;

  selected_value = 0;
  if ((thing->type == SITH_THING_ACTOR) && (thing->pAIControl != 0)) {
    selected_value = (s32)thing->curWeaponID;
  }
  else if (thing->type == SITH_THING_PLAYER) {
    selected_value = (s32)(s16)F5_PTR(SithInventorySlotTable, slot_state_tbl_ptr)->active_slot;
  }
  return selected_value;
}

/* --- member 6: sithInventory_SetCurrentWeapon --- */

void sithInventory_SetCurrentWeapon(s32 state_val) {
    SithInventorySlotTable *tbl = F5_PTR(SithInventorySlotTable, slot_state_tbl_ptr);
    tbl->active_slot = state_val;
    if (state_val > 2) {
        if (state_val < 6) {
            tbl->slot_state_tbl_ptr_word = state_val;
            return;
        }
        if (state_val < 0xb) {
            tbl->state_word_6 = state_val;
        }
    }
}

/* --- member 7: sithInventory_GetCurrentItem --- */

s16 sithInventory_GetCurrentItem(void)
{
  s16 *slot_state_entry_ptr;
  s16 *slot_state_table_cursor_ptr;
  slot_state_table_cursor_ptr = (F5_PTR_LOAD((&slot_state_tbl_ptr), s16));
  slot_state_entry_ptr = &(*(slot_state_entry_ptr = &(*slot_state_table_cursor_ptr)));
  ;
  F5_PTR_ADD_ADDR((&slot_state_tbl_ptr), s16, 0);
  return *(&(*slot_state_entry_ptr));
}

/* --- member 8: sithInventory_SetCurrentItem --- */

void sithInventory_SetCurrentItem(u16 state_val)
{
  *F5_PTR_LOAD((&slot_state_tbl_ptr), short) = state_val;
  return;
}

/* --- member 9: sithInventory_GetInventory --- */


s16 sithInventory_GetInventory(s32 slot_idx) {
    SlotDescRec *desc = &((SlotDescRec *)slot_desc_res_ptr)[slot_idx];
    if (((F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable)) == NULL) || !(desc->flags & 1)) {
        return 0;
    }
    return (F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable))->entries[slot_idx].val;
}

/* --- member 10: sithInventory_SetInventoryAvailable --- */


void sithInventory_SetInventoryAvailable(s32 slot_idx, u8 set_flag) {
    SlotDescRec *desc = &((SlotDescRec *)slot_desc_res_ptr)[slot_idx];
    if (((F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable)) != NULL) && (desc->flags & 1)) {
        SlotEntry *e = &(F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable))->entries[slot_idx];
        if (set_flag != 0) {
            e->flags |= 2;
        } else {
            e->flags &= ~2;
        }
    }
}

/* --- member 11: sithInventory_IsInventoryActivated --- */
s32 sithInventory_IsInventoryActivated(s32 slotIdxWord)
{
  s8 *slotStateBytePtr;
  SlotDescRec *slotDescPtr;
  int slotStateFlag2MaskedWord;
  slotDescPtr = &((SlotDescRec *)slot_desc_res_ptr)[slotIdxWord];
  if ((slot_state_tbl_ptr == 0) || (!(slotDescPtr->flags & 1)))
  {
    return 0;
  }
  slotStateBytePtr = F5_PTR(s8, (slotIdxWord * 4) + slot_state_tbl_ptr);
  slotStateFlag2MaskedWord = (((SlotState *)((s8 *)slotStateBytePtr + 8))->flags) & 2;
  return slotStateFlag2MaskedWord != 0;
}

/* --- member 12: sithInventory_IsInventoryAvailable --- */

s32 sithInventory_IsInventoryAvailable(s32 slotIndexValue) {
    SlotDescRec *desc = &((SlotDescRec *)slot_desc_res_ptr)[slotIndexValue];
    if ((slot_state_tbl_ptr == 0) || !(desc->flags & 1)) {
        return 0;
    }
    return ((F5_PTR(SithInventorySlotTable, slot_state_tbl_ptr + slotIndexValue * (s32)sizeof(SlotEntry))->entries[0].flags >> 4) ^ 1) & 1;
}

/* --- member 13: sithInventory_SetInventoryDisabled --- */


void sithInventory_SetInventoryDisabled(s32 slot_idx, u8 set_flag) {
    SlotDescRec *desc = &((SlotDescRec *)slot_desc_res_ptr)[slot_idx];
    if (((F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable)) != NULL) && (desc->flags & 1)) {
        SlotEntry *e = &(F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable))->entries[slot_idx];
        if (set_flag != 0) {
            e->flags |= 0x10;
        } else {
            e->flags &= ~0x10;
        }
    }
}

/* --- member 14: sithInventory_IsWeapon --- */

s32 sithInventory_IsWeapon(int slot_idx)
{
  int slot_desc_entry_addr;
  int expected_zero_value;
  slot_desc_entry_addr = slot_desc_res_ptr + (slot_idx * 0x10);
  expected_zero_value = 0;
  return ((*((u16 *) ((u32)slot_desc_entry_addr))) & 4) != expected_zero_value;
}

/* --- member 15: sithInventory_GetInventoryMinimum --- */
typedef struct SlotDescMinValEntry {
    u32 f0;
    u16 f4;
    u16 f6;
    u32 f8;
    u32 fc;
} SlotDescMinValEntry;

f32 sithInventory_GetInventoryMinimum(s32 slot_idx) {
    return (f32)(F5_PTR_LOAD((&slot_desc_res_ptr), SlotDescMinValEntry))[slot_idx].f4;
}

/* --- member 16: sithInventory_SetInventoryFlags --- */

void sithInventory_SetInventoryFlags(s32 slot_idx, s32 flags_to_or) {
    u16 *slot_flags_ptr;

    slot_flags_ptr = (slot_idx * 0x10) + slot_desc_res_ptr;
    *slot_flags_ptr |= flags_to_or;
}

/* --- member 17: sithInventory_GetInventoryFlags --- */
u16 sithInventory_GetInventoryFlags(s32 slot_idx) {
    return ((SlotDescRec *)slot_desc_res_ptr)[slot_idx].flags;
}

/* --- member 18: sithInventory_ClearInventoryFlags --- */

void sithInventory_ClearInventoryFlags(s32 slotIndex, s32 flagsMaskWord) {
    u16 *slotDescFlagsPtr;

    slotDescFlagsPtr = (slotIndex * 0x10) + slot_desc_res_ptr;
    *slotDescFlagsPtr &= ~flagsMaskWord;
}

/* --- member 19: sithInventory_InitInventory --- */

void sithInventory_InitInventory(u32 resetAllSlotsForwardArg)
{
  SlotDescRec *slotDescWalk;
  s32 slotDescCountdownRemaining;
  u8 slotDescNameBuffer[64];
  u16 *state_tbl_ptr;
  WorldCtx *world;

  fmt_snprintf(slotDescNameBuffer, &sithInventory_szLevelInvPathFmt, mode_cell_ptr);
  slot_desc_res_ptr = (u32)(res_load_by_name(slotDescNameBuffer));
  world = (WorldCtx *)world_ptr;
  slotDescWalk = (SlotDescRec *)slot_desc_res_ptr;
  slotDescCountdownRemaining = 0x7f;
  do {
    if (slotDescWalk->pCog != 0) {
      slotDescWalk->pCog = world->cog_nodes + F5_PTR(u16, world->cog_offsets)[slotDescWalk->pCog - 1];
    }
    slotDescCountdownRemaining--;
    slotDescWalk++;
  } while (-1 < slotDescCountdownRemaining);
  sithInventory_ResetInventory(resetAllSlotsForwardArg);
  state_tbl_ptr = (F5_PTR_LOAD((&slot_state_tbl_ptr), u16));
  state_tbl_ptr[0] = 0;
  state_tbl_ptr[1] = 0;
}

/* --- member 20: sithInventory_GetSlotEntry --- */


SlotEntry *sithInventory_GetSlotEntry(s32 slot_idx) {
    SlotDescRec *desc = &((SlotDescRec *)slot_desc_res_ptr)[slot_idx];
    if (((F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable)) == NULL) || !(desc->flags & 1)) {
        return NULL;
    }
    return &(F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable))->entries[slot_idx];
}

/* --- member 21: sithInventory_GetTypeChecked --- */

u16 *sithInventory_GetTypeChecked(s32 playerSlotIndex) {
    u16 *pSlotDescEntry;

    pSlotDescEntry = slot_desc_res_ptr + (playerSlotIndex * 0x10);
    if ((slot_state_tbl_ptr == 0) || !(*pSlotDescEntry & 1)) {
        return NULL;
    }
    return pSlotDescEntry;
}

/* --- member 22: sithInventory_ResetInventory --- */

void sithInventory_ResetInventory(s32 pPlayerThingAddr) {
    s32 slotIndexCounter;

    slotIndexCounter = 0;
    do {
        sithInventory_SetInventory(F5_PTR(void, pPlayerThingAddr), slotIndexCounter, 0);
        sithInventory_SetInventoryAvailable(slotIndexCounter, 0);
        slotIndexCounter += 1;
    } while (slotIndexCounter < 0x80);
    (F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable))->slot_state_tbl_ptr_word = 3;
    (F5_PTR_LOAD((&slot_state_tbl_ptr), SithInventorySlotTable))->state_word_6 = 0;
}