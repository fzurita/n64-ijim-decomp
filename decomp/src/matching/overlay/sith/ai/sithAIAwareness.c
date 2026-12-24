/* MATCHING TIER-1 GROUP TU (4 fns): sithAIAwareness_CreateEvent + sithAIAwareness_Update + sithAIAwareness_Open + sithAIAwareness_IsInTransmittingRange
   union 0x4102c250..0x4102c714 (1220 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "f5_fpu_intrinsics.h"
#include "sith_types.h"

/* --- member 0 (head): sithAIAwareness_CreateEvent --- */


extern SithKeyRecord key_record_table_cell[32];
extern f32 sithAIAwareness_numEvents;

extern f32 sithAIAwareness_IsInTransmittingRange(SithAIControlBlock *awarenessSectorPtr, s32 startSectorHandle, f32 *thingPosVecPtr, f32 transmitRangeFloat);
extern void sithAI_EmitEvent(s32 arg0, s32 arg1, s32 arg2);
extern u32 sithAI_apControlBlocks[];
extern s16 sithAI_lastUsedAIIndex;
extern s32 sithAIAwareness_Update();
extern void gate_tick_clamp_calc();
extern s32 sithCollision_CanMoveToPos(s32, f32 *, f32 *, f32);

s32 sithAIAwareness_CreateEvent(s32 keyIdWord0, F5Vec3f *keyVecPtr, s32 keyWord14, f32 threshWord18, void *pSourceThing)
{
  u32 idx;
  u32 i;
  if (sithAIAwareness_numEvents == 32.0f)
  {
    return 0;
  }
  idx = (u32) (sithAIAwareness_numEvents++);
  for (i = 0; i < idx; i++)
  {
    if (((key_record_table_cell[i].transmitting_range_s32 == keyIdWord0) && (key_record_table_cell[idx].event_type == keyWord14)) && (key_record_table_cell[i].levelAtTransmittingPos <= threshWord18))
    {
      idx = i;
      sithAIAwareness_numEvents -= 1.0f;
      break;
    }
  }

  key_record_table_cell[idx].transmitting_range_rd_vector3.x = keyVecPtr->x;
  key_record_table_cell[idx].transmitting_range_s32 = keyIdWord0;
  key_record_table_cell[idx].event_type = keyWord14;
  key_record_table_cell[idx].transmitting_range_rd_vector3.y = keyVecPtr->y;
  key_record_table_cell[idx].thing = F5_PTR_ADDR(pSourceThing);
  key_record_table_cell[idx].transmitting_range_rd_vector3.z = keyVecPtr->z;
  key_record_table_cell[idx].levelAtTransmittingPos = threshWord18;
  return 1;
}
/* --- member 1: sithAIAwareness_Update --- */
/* size 0x1C */


s32 sithAIAwareness_Update(void) {
    u32 eventIdx;
    u32 aiNum;
    SithAIControlBlock *actor;
    f32 rangeDist;
    u32 bit_slot_idx;
    u32 slot_mask;
    u32 slot_bit;

    if (sithAIAwareness_numEvents == 0.0f) {
        return 1;
    }

    for (eventIdx = 0; (f32)eventIdx < sithAIAwareness_numEvents; eventIdx++) {
        aiNum = 0;
        do {
            actor = (SithAIControlBlock *)sithAI_apControlBlocks[aiNum];
            if (actor != NULL && F5_PTR(SithAIClass, actor->ai_class_or_instinct_recs_ptr) != 0) {
                if (F5_PTR(SithThing, actor->pOwner) != NULL && (F5_PTR(SithThing, actor->pOwner)->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) == 0) {
                    rangeDist = sithAIAwareness_IsInTransmittingRange(actor, key_record_table_cell[eventIdx].transmitting_range_s32, &key_record_table_cell[eventIdx].transmitting_range_rd_vector3.x, key_record_table_cell[eventIdx].levelAtTransmittingPos);
                    if (rangeDist != 0.0f) {
                        bit_slot_idx = key_record_table_cell[eventIdx].event_type;
                        slot_mask = actor->awareness.eventMask;
                        slot_bit = 1 << bit_slot_idx;
                        if (!(slot_mask & slot_bit) || actor->awareness.bit_slot_idx_flt[bit_slot_idx] < rangeDist) {
                            actor->awareness.bit_slot_idx_flt[bit_slot_idx] = rangeDist;
                            actor->awareness.key_record_table_cell_rd_vector3[bit_slot_idx].x = key_record_table_cell[eventIdx].transmitting_range_rd_vector3.x;
                            actor->awareness.key_record_table_cell_rd_vector3[bit_slot_idx].y = key_record_table_cell[eventIdx].transmitting_range_rd_vector3.y;
                            actor->awareness.key_record_table_cell_rd_vector3[bit_slot_idx].z = key_record_table_cell[eventIdx].transmitting_range_rd_vector3.z;
                            {
                                F5_PTR_CELL(void) *slot_pp = (F5_PTR_CELL(void) *)actor->awareness.transmittingThings;
                                F5_PTR_SET(slot_pp[bit_slot_idx], void, F5_PTR(void, key_record_table_cell[eventIdx].thing));
                            }
                            actor->awareness.eventMask = slot_mask | slot_bit;
                        }
                    }
                }
            }
            aiNum++;
        } while (aiNum <= (u32)(s32)sithAI_lastUsedAIIndex);
    }

    aiNum = 0;
    do {
        actor = (SithAIControlBlock *)sithAI_apControlBlocks[aiNum];
        if (actor != NULL && actor->awareness.eventMask != 0) {
            sithAI_EmitEvent((s32)actor, 2, 0);
            actor->awareness.eventMask = 0;
        }
        aiNum++;
    } while (aiNum <= (u32)(s32)sithAI_lastUsedAIIndex);
    sithAIAwareness_numEvents = 0.0f;
    return 1;
}
/* --- member 2: sithAIAwareness_Open --- */

void sithAIAwareness_Open(void) {
    sithAIAwareness_numEvents = 0;
    gate_tick_clamp_calc(3, &sithAIAwareness_Update, 0x1F4, 1);
}

/* --- member 3: sithAIAwareness_IsInTransmittingRange --- */


f32 sithAIAwareness_IsInTransmittingRange(SithAIControlBlock *awarenessSectorPtr, s32 startSectorHandle, f32 *thingPosVecPtr, f32 transmitRangeFloat) {
    SithThing *p = F5_PTR(SithThing, awarenessSectorPtr->pOwner);
    f32 dx = p->pos.x - thingPosVecPtr[0];
    f32 dy;
    f32 dz;
    f32 d2;

    if (dx > transmitRangeFloat) {
        return 0.0f;
    }
    dy = p->pos.y - thingPosVecPtr[1];
    if (dy > transmitRangeFloat) {
        return 0.0f;
    }
    dz = p->pos.z - thingPosVecPtr[2];
    if (dz > transmitRangeFloat) {
        return 0.0f;
    }
    d2 = dx * dx + dy * dy + dz * dz;
    if (!(d2 < transmitRangeFloat * transmitRangeFloat)) {
        return 0.0f;
    }
    if (sithCollision_CanMoveToPos(startSectorHandle, thingPosVecPtr, ((f32 *)&p->pos), 0.0f) != 0 || (awarenessSectorPtr->modeU.mode & SITHAI_MODE_IGNORE_AWARENESS_PATH)) {
        return transmitRangeFloat - sqrtf(d2);
    }
    return 0.0f;
}
