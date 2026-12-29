/* MATCHING TIER-1 GROUP TU (19 fns): sithAI_Process + sithAI_ProcessAIState + sithAI_InstinctUpdate + sithAI_ForceInstinctUpdate + sithAI_EmitEvent + sithAI_ProcessUnhandledEvent + sithAI_Open + sithAI_Create + sithAI_Free + sithAI_HasInstinct + sithAI_EnableInstinct + sithAI_Stop + sithAI_StopAllAttackingAIs + sithAI_ProcessUnhandledWpntEvent + sithAI_ProcessBlockedEvent + sithAI_GetInstinctIndex + sithAI_CreateAI + sithAI_FreeAI + sithAI_ResetAllAIs
   union 0x4102ae00..0x4102c24c (5196 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"
#include "sith_ai_types.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): sithAI_Process --- */
/* @rodata_f64 0x41f0000000000000=kSithAI_Process_TwoPow32 */

extern u32 sithAI_apControlBlocks[];
extern s16 sithAI_lastUsedAIIndex;
extern void sithAI_ProcessAIState();
extern void sithWeapon_UpdateActorWeaponState(s32);
extern s32 sithAIMove_AIGetMoveState();
extern void sithAI_InstinctUpdate();
extern f32 gate_thresh_f;

extern s32 sithPuppet_IsAnyModeOnTrack(SithThing *, s32, s32);
extern void sithPuppet_RemoveAllTracks(SithThing *);
extern void write_puppet_state_mode_byte_and_frame_short_from_value(SithThing *, s32);
extern void sithAIMove_UpdateAIMove(SithAIControlBlock *);
extern void sithAIMove_StartSpecialMove(SithAIControlBlock *, s32);
extern u32 sithCog_ThingSendMessageEx();
extern void sithAI_EmitEvent();
typedef s32 (*GateCallback)(SithAIControlBlock *, void *, SithAIInstinctState *, s32, s32);
extern F5_FPTR_CELL(GateCallback) gate_callback_table[];
extern s32 sithAI_GetInstinctIndex();
extern s32 sithThing_GetThingIndex(u32);
extern s32 sithAI_ProcessUnhandledWpntEvent();
extern s32 sithAI_ProcessBlockedEvent();
extern s32 sithAI_ProcessUnhandledEvent();
extern s32 rand_next(void);
extern void sithAIUtil_GetXYHeadingVector(SithThing *a0, rdVector3 *a1);
extern void sithAIMove_StopAIMovement();
extern void sithAIUtil_ApplyForce(SithAIControlBlock *a0, rdVector3 *a1, f32 a2);
extern s32 sithAIUtil_MakePathPos(SithAIControlBlock *a0, f32 *a1, f32 a2, f32 a3, f32 a4, u32 a5, void *a6, rdVector3 *a7);
extern void sithAIMove_AISetLookPosEyeLevel(SithAIControlBlock *a0, rdVector3 *a1);
extern s32 sithAIMove_AISetMoveTargetPos(SithAIControlBlock *a0, rdVector3 *a1, f32 a2);
extern void sithAIMove_Unreachable();
extern f32 vec3_normalize(rdVector3 *a0);
extern void sithAIUtil_AISetMode();
extern s32 sithAIMove_AISetMovePos(SithAIControlBlock *a0, rdVector3 *a1, f32 a2);
extern void sithAI_ResetAllAIs();
extern int sithAIUtil_AIResetWaypoints();
extern void *heap_alloc();
extern void mem_zero_dcache();
extern u32 sithAI_CreateAI();
extern u32 world_ptr;
extern void sithAI_FreeAI();
extern s32 sithAIUtil_ClearAIWaypoint();
extern void sithAIMove_AIStop(void *);
extern s32 sithAIUtil_AIMoveToNextWpnt(SithAIControlBlock *, f32, f32, s32);
extern u16 rs3d_byte_counter_h;
extern u8 sith_ai_table[];
extern void heap_free(void *);

void sithAI_Process(void) {
    s32 i;
    for (i = 0; i <= sithAI_lastUsedAIIndex; i++) {
        SithAIControlBlock *slot = (SithAIControlBlock *)sithAI_apControlBlocks[i];
        SithThing *obj;
        if (slot == NULL || slot->ai_class_or_instinct_recs_ptr == 0) {
            continue;
        }
        obj = F5_PTR(SithThing, slot->pOwner);
        if (obj->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) {
            continue;
        }
        if (obj->health <= 0.0f) {
            continue;
        }
        if (obj->flags_u8 != 0) {
            continue;
        }
        if (slot->modeU.mode & SITHAI_MODE_BLOCK) {
            continue;
        }
        if (slot->modeU.mode & (SITHAI_MODE_SLEEPING | SITHAI_MODE_DISABLED)) {
            continue;
        }
        sithAI_ProcessAIState(slot);
        sithWeapon_UpdateActorWeaponState((s32)slot->pOwner);
        if ((f32)slot->msecNextUpdate > gate_thresh_f) {
            continue;
        }
        if (sithAIMove_AIGetMoveState(slot) != 0) {
            continue;
        }
        sithAI_InstinctUpdate(slot);
    }
}

/* --- member 1: sithAI_ProcessAIState --- */
/* @rodata_f64 0x41f0000000000000=kRodata_sithAI_ProcessAIState_two32_f64 */


void sithAI_ProcessAIState(SithAIControlBlock *pLocalAiCtrl) {
    SithThing *sub = F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner);
    switch (sub->aiState) {
    case SITHAI_STATECHANGE_ARMEDMODE:
        if (sithPuppet_IsAnyModeOnTrack(sub, SITHPUPPETSUBMODE_STAND2WALK, SITHPUPPETSUBMODE_WALK2ATTACK) != 0) {
            return;
        }
        sithPuppet_RemoveAllTracks(F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner));
        write_puppet_state_mode_byte_and_frame_short_from_value(F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner), F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner)->from_value_s16);
        F5_PTR(u8, F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner)->puppet_sub)[3] = 0;
        F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner)->ai_msg_flag = 0;
        sithAIMove_UpdateAIMove(pLocalAiCtrl);
        break;
    case SITHAI_STATECHANGE_SPECIALMOVE:
        if ((f32)pLocalAiCtrl->msecPauseMoveUntil > gate_thresh_f) {
            return;
        }
        sithAIMove_StartSpecialMove(pLocalAiCtrl, sub->aiArmedModeState);
        break;
    default:
        return;
    }
    sithCog_ThingSendMessageEx(F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner), 0, SITHCOG_MSG_STATECHANGE, F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner)->message_ex_s8, F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner)->from_value_s16, 0, 0);
    F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner)->message_ex_s8 = -1;
    F5_PTR(Rs3dAiMessageSub, pLocalAiCtrl->pOwner)->from_value_s16 = -1;
}
/* --- member 2: sithAI_InstinctUpdate --- */
/* @rodata_f32 0x447a0000=kRodata_sithAI_InstinctUpdate_1000_f32 0x459c4000=kRodata_sithAI_InstinctUpdate_5000_f32 0x4f000000=kSithAI_InstinctUpdate_UintToFloatBias,kRodata_sithAI_InstinctUpdate_two31_f32 */
/* @rodata_f64 0x41f0000000000000=kSithAI_InstinctUpdate_TwoPow32 */

void sithAI_InstinctUpdate(SithAIControlBlock *ctx) {
    u32 msecNextUpdate = (u32)(gate_thresh_f + 5000.0f);
    u32 i;
    u32 saved_mask;
    s32 ret;

restart:
    saved_mask = ctx->modeU.mode;
    for (i = 0; i < ctx->numInstincts; i++) {
        if ((ctx->aInstinctStates[i].flagsU.flags_u & 1) == 0) {
            if ((ctx->modeU.mode & F5_PTR(sSithAiInstinctRuleTable, ctx->ai_class_or_instinct_recs_ptr)->recs[i].req_mode_mask_u32) != 0 && (ctx->modeU.mode & F5_PTR(sSithAiInstinctRuleTable, ctx->ai_class_or_instinct_recs_ptr)->recs[i].block_mode_mask_u32) == 0) {
                if ((f32)ctx->aInstinctStates[i].msecNextUpdate <= gate_thresh_f) {
                    s32 fn_idx = F5_PTR(sSithAiInstinctRuleTable, ctx->ai_class_or_instinct_recs_ptr)->recs[i].instinct_fn_idx_s32;
                    ctx->aInstinctStates[i].msecNextUpdate = (u32)(gate_thresh_f + 1000.0f);
                    ret = F5_FPTR_GET(gate_callback_table[fn_idx], GateCallback)(ctx, &F5_PTR(sSithAiInstinctRuleTable, ctx->ai_class_or_instinct_recs_ptr)->recs[i], &ctx->aInstinctStates[i], 0, 0);
                    if (saved_mask != ctx->modeU.mode) {
                        sithAI_EmitEvent(ctx, 0x100, saved_mask);
                    }
                    if (ret != 0) {
                        goto restart;
                    }
                }
                if (ctx->aInstinctStates[i].msecNextUpdate < msecNextUpdate) {
                    msecNextUpdate = ctx->aInstinctStates[i].msecNextUpdate;
                }
            }
        }
    }
    ctx->msecNextUpdate = msecNextUpdate;
}
/* --- member 3: sithAI_ForceInstinctUpdate --- */

typedef s32 (*GateCb)(SithAIControlBlock *, void *, SithAIInstinctState *, s32, s32);

s32 sithAI_ForceInstinctUpdate(SithAIControlBlock *ctx, s32 target_id, u8 bSendModeChangeEvent) {
    u32 saved_f8;
    s32 idx;
    s32 cb_idx;

    saved_f8 = ctx->modeU.mode;
    idx = sithAI_GetInstinctIndex((s32)ctx, target_id);
    if (idx < 0) {
        return 0;
    }
    cb_idx = F5_PTR(struct sSithAiInstinctRuleTable, ctx->ai_class_or_instinct_recs_ptr)->recs[idx].instinct_fn_idx_s32;
    if (ctx->aInstinctStates[idx].flagsU.flags & 1) {
        return 0;
    }
    if ((ctx->modeU.mode & F5_PTR(struct sSithAiInstinctRuleTable, ctx->ai_class_or_instinct_recs_ptr)->recs[idx].req_mode_mask_u32) && !(ctx->modeU.mode & F5_PTR(struct sSithAiInstinctRuleTable, ctx->ai_class_or_instinct_recs_ptr)->recs[idx].block_mode_mask_u32)) {
        ctx->aInstinctStates[idx].msecNextUpdate = (u32)(gate_thresh_f + 1000.0f);
        {
            GateCb cb = F5_FPTR_GET(gate_callback_table[cb_idx], GateCb);
            cb(ctx, &F5_PTR(struct sSithAiInstinctRuleTable, ctx->ai_class_or_instinct_recs_ptr)->recs[idx], &ctx->aInstinctStates[idx], 0, 0);
        }
        if (bSendModeChangeEvent != 0 && saved_f8 != ctx->modeU.mode) {
            sithAI_EmitEvent(ctx, 0x100, saved_f8);
        }
        return 1;
    }
    return 0;
}
/* --- member 4: sithAI_EmitEvent --- */


typedef s32 (*Fn2B404)(SithAIControlBlock *, SithAiModelSubEntry *, SithAIInstinctState *, u32, u32);
static inline u32 sithAI_GetInstinctFuncPtr(u32 *pEntPtr)
{
  return *pEntPtr;
}

void sithAI_EmitEvent(SithAIControlBlock *pEntPtr, u32 eventTypeWord, u32 eventArgWord)
{
  s32 val;
  u32 val2;
  s32 handlerResultWord;
  SithThing *pModelHead;
  u32 entFlagsWord;
  u32 val3;
  if (F5_PTR(SithAIClass, pEntPtr->ai_class_or_instinct_recs_ptr) == 0)
  {
    return;
  }
  pModelHead = F5_PTR(SithThing, pEntPtr->pOwner);
  if (pModelHead == 0)
  {
    return;
  }
  if (pModelHead->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED))
  {
    return;
  }
  entFlagsWord = pEntPtr->modeU.mode;
  if (entFlagsWord & 0x2000)
  {
    return;
  }
  if (pModelHead->health <= 0.0f)
  {
    return;
  }
  val = 0;
  handlerResultWord = 0;
  val2 = 0;
  if (entFlagsWord & 0x1000)
  {
    if (eventTypeWord != 2)
    {
      return;
    }
    pEntPtr->modeU.mode = entFlagsWord & 0xDFFFEFFF;
  }
  switch (eventTypeWord)
  {
    case SITHAI_EVENT_NONE:
      break;

    case SITHAI_EVENT_HIT_SECTOR:
      if (eventArgWord != 0)
    {
      val2 = ((SithAISenseTargetSlot *) eventArgWord)->sith_ai_arg2_c12_word;
    }
      val = 1;
      break;

    case SITHAI_EVENT_TOUCHED:

    case SITHAI_EVENT_TARGETED:

    case SITHAI_EVENT_FIRE:
      if (eventArgWord != 0)
    {
      val2 = ((SithAISenseTargetSlot *) eventArgWord)->sith_ai_arg2_c12_word;
      val = 1;
    }
      break;

    case SITHAI_EVENT_HIT_WALL:

    case SITHAI_EVENT_HIT_FLOOR:

    case SITHAI_EVENT_LAND_FLOOR:
      if (eventArgWord != 0)
    {
      s32 r = sithThing_GetThingIndex(eventArgWord);
      if (r >= 0)
      {
        val2 = r;
        val = 1;
      }
    }
      break;

    default:
      val2 = eventArgWord;
      val = 1;
      break;

  }

  if (val != 0)
  {
    val3 = sithCog_ThingSendMessageEx(pModelHead, 0, SITHCOG_MSG_AIEVENT, eventTypeWord, pEntPtr->modeU.mode, val2, 0);
  }
  else
  {
    val3 = 0;
  }
  ;
  if (((val3 == 0) != 0) && (!(pEntPtr->modeU.mode & SITHAI_MODE_BLOCK)))
  {
    if (sithAIMove_AIGetMoveState(pEntPtr) == 0)
    {
      u32 i = 0;
      while (i < pEntPtr->numInstincts)
      {
        val = 0xD0;
        if (!(pEntPtr->aInstinctStates[i].flagsU.flags_u & 1))
        {
          if (sithAI_GetInstinctFuncPtr((u32 *)&(F5_PTR(u8, pEntPtr->ai_class_or_instinct_recs_ptr) + i * val)[0x38]) & eventTypeWord)
          {
            handlerResultWord = F5_FPTR_GET(gate_callback_table[*((s32 *)&(F5_PTR(u8, pEntPtr->ai_class_or_instinct_recs_ptr) + i * val)[0xFC])], Fn2B404)(pEntPtr, &F5_PTR(sSithAiModelHeader, pEntPtr->ai_class_or_instinct_recs_ptr)->subs[i], &pEntPtr->aInstinctStates[i], eventTypeWord, eventArgWord);
            if (handlerResultWord != 0)
            {
              break;
            }
          }
        }
        i += 1;
      }

    }
  }
  if ((val3 == 0) && (handlerResultWord == 0))
  {
    if (pEntPtr->modeU.mode & SITHAI_MODE_TRAVERSEWPNTS)
    {
      handlerResultWord = sithAI_ProcessUnhandledWpntEvent(pEntPtr, eventTypeWord, eventArgWord);
    }
    if (handlerResultWord == 0)
    {
      if ((pEntPtr->modeU.mode & SITHAI_MODE_BLOCK) || (pModelHead->flags2U.flags2 & SITH_AF_NOSLOPEMOVE))
      {
        sithAI_ProcessBlockedEvent(pEntPtr, eventTypeWord, eventArgWord);
      }
      else
      {
        sithAI_ProcessUnhandledEvent(pEntPtr, eventTypeWord, eventArgWord);
      }
    }
  }
  if (pEntPtr->modeU.mode != entFlagsWord)
  {
    sithAI_EmitEvent(pEntPtr, 0x100, entFlagsWord);
  }
}
/* --- member 5: sithAI_ProcessUnhandledEvent --- */


s32 sithAI_ProcessUnhandledEvent(SithAIControlBlock *pLocal, u32 eventTypeWord, SithThing *pEventObject)
{
  SithVec3Padded vecBuf0;
  SithVec3Padded vecBuf1;
  f32 valF;
  u32 flg;
  switch (eventTypeWord)
  {
    case SITHAI_EVENT_HIT_CLIFF:
    {
      f32 scale = 3.051e-05f;
      if ((((f32) rand_next()) * scale) <= F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->alignment)
      {
        f32 rnd;
        sithAIUtil_GetXYHeadingVector(F5_PTR(SithThing, pLocal->pOwner), ((rdVector3 *)&vecBuf1.x));
        vecBuf1.x = -vecBuf1.x;
        vecBuf1.y = -vecBuf1.y;
        vecBuf1.z = -vecBuf1.z;
        sithAIMove_StopAIMovement(pLocal);
        sithAIUtil_ApplyForce(pLocal, ((rdVector3 *)&vecBuf1.x), 0.05f);
        flg = 0xC002;
        {
          f32 tmp = ((f32) F5_PTR(SithThing, pLocal->pOwner)->movesizeU.movesize) * F5_INV_FX12_F;
          if (!(0.089999996f < tmp)) {
              valF = 0.089999996f;
          } else {
              valF = tmp;
          }
        }
        rnd = valF + ((((f32) rand_next()) * scale) * 0.2f);
        if (pLocal->modeU.mode & SITHAI_MODE_ACTIVE)
        {
          flg = 0xC102;
        }
        if (sithAIUtil_MakePathPos(pLocal, &F5_PTR(SithThing, pLocal->pOwner)->pos.x, valF, rnd, 60.0f, flg, ((rdVector3 *)&vecBuf1.x), ((rdVector3 *)&vecBuf0.x)) != 0)
        {
          sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&vecBuf0.x));
          sithAIMove_AISetMoveTargetPos(pLocal, ((rdVector3 *)&vecBuf0.x), 1.0f);
          return 1;
        }
      }
      sithAIMove_Unreachable(pLocal);
      return 0;
    }

    case SITHAI_EVENT_TOUCHED:
      if (!(pLocal->modeU.mode & SITHAI_MODE_MOVING))
    {
      return 0;
    }
      if (pEventObject != 0)
    {
      sithAIUtil_GetXYHeadingVector(F5_PTR(SithThing, pLocal->pOwner), ((rdVector3 *)&vecBuf0.x));
      vecBuf1.x = F5_PTR(SithThing, pLocal->pOwner)->pos.x - pEventObject->pos.x;
      vecBuf1.y = F5_PTR(SithThing, pLocal->pOwner)->pos.y - pEventObject->pos.y;
      vecBuf1.z = 0.0f;
      vec3_normalize(((rdVector3 *)&vecBuf1.x));
      if ((((vecBuf0.x * vecBuf1.x) + (vecBuf0.y * vecBuf1.y)) + (vecBuf0.z * vecBuf1.z)) >= 0.0f)
      {
        return 1;
      }
    }

    case SITHAI_EVENT_HIT_WALL:

    case SITHAI_EVENT_HIT_THING:
      sithAIMove_Unreachable(pLocal);
      return 1;

    case SITHAI_EVENT_MODECHANGED:
    {
      u32 flags = pLocal->modeU.mode;
      if (!(flags & 0x80000))
      {
        return 0;
      }
      if (((u32) pEventObject) & 0x80000)
      {
        return 0;
      }
      if ((flags & 0x2000000) && (pLocal->targetDistance > F5_PTR(SithAIClass, pLocal->ai_class_or_instinct_recs_ptr)->maxStep))
      {
        sithAIMove_StopAIMovement(pLocal);
        sithAIUtil_AISetMode(pLocal, 4);
        return 1;
      }
      if (pLocal->submodeU.submode & SITHAI_SUBMODE_CONTINUOUSWPNTMOTION)
      {
        return 1;
      }
      sithAIMove_AISetMovePos(pLocal, ((rdVector3 *)&pLocal->goalPos), 1.7f);
      sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&pLocal->goalPos));
      return 0;
    }

    case SITHAI_EVENT_GOAL_REACHED:
    {
      if (!(pLocal->modeU.mode & SITHAI_MODE_CHASE_GOAL))
      {
        return 0;
      }
      sithAIUtil_GetXYHeadingVector(F5_PTR(SithThing, pLocal->pOwner), ((rdVector3 *)&vecBuf1.x));
      flg = 0xC102;
      {
        f32 tmp = ((f32) F5_PTR(SithThing, pLocal->pOwner)->movesizeU.movesize) * F5_INV_FX12_F;
        if (!(0.089999996f < tmp)) {
            valF = 0.089999996f;
        } else {
            valF = tmp;
        }
      }
      if (sithAIUtil_MakePathPos(pLocal, &F5_PTR(SithThing, pLocal->pOwner)->pos.x, valF, valF + 0.2f, 45.0f, flg, ((rdVector3 *)&vecBuf1.x), ((rdVector3 *)&vecBuf0.x)) != 0)
      {
        sithAIMove_AISetLookPosEyeLevel(pLocal, ((rdVector3 *)&vecBuf0.x));
        sithAIMove_AISetMovePos(pLocal, ((rdVector3 *)&vecBuf0.x), 1.7f);
        return 1;
      }
      return 0;
    }

    case SITHAI_EVENT_HIT_FLOOR:
      return 1;

  }

  return 0;
}
/* --- member 6: sithAI_Open --- */

void sithAI_Open(void)

{
  sithAIUtil_AIResetWaypoints();
  sithAI_ResetAllAIs();
  return;
}

/* --- member 7: sithAI_Create --- */
/* @rodata_f32 0x3fc00000=kRodata_sithAI_Create_1p5_f32 */

void sithAI_Create(s32 pThingWord, s32 aiClassPackedWord) {
    s32 aiFreeIdx;
    s32 newAILocalBlock;
    void *puppetStatePtr;
    void *aiClassPtr;

    aiClassPtr = F5_PTR(void, F5_PTR(SithThing, pThingWord)->id_s32);
    aiFreeIdx = sithAI_CreateAI();
    if (aiFreeIdx < 0) {
        F5_PTR(SithThing, pThingWord)->controlType = SITH_CT_PLOT;
        return;
    }
    {
        SithAIControlBlock *aiBlock = (SithAIControlBlock *)heap_alloc(0x310, 0U);
        SithThing *thing = F5_PTR(SithThing, pThingWord);
        SithAIClassHeader *aiClass = (SithAIClassHeader *)aiClassPtr;
        mem_zero_dcache(aiBlock, 0x310);
        sithAI_apControlBlocks[aiFreeIdx] = (u32)aiBlock;
        thing->pAIControl = (u32)aiBlock;
        aiBlock->aiIdx = (u8)aiFreeIdx;
        if (aiClassPackedWord != 0) {
            aiBlock->pFrames = F5_PTR(WorldCtx, world_ptr)->flags_s32 + (((aiClassPackedWord & 0xFFFF) - 1) * 0xC);
            aiBlock->numFrames = (u16)(aiClassPackedWord >> 0x10);
        }
        aiBlock->homePos.x = thing->pos.x;
        aiBlock->homePos.y = thing->pos.y;
        aiBlock->homePos.z = thing->pos.z;
        aiBlock->homeOrient.x = thing->orient.rvec.y;
        aiBlock->homeOrient.y = thing->orient.lvec.y;
        aiBlock->homeOrient.z = thing->orient.uvec.y;
        aiBlock->pOwner = (u32)thing;
        F5_PTR_STORE(&aiBlock->ai_class_or_instinct_recs_ptr, void, aiClass);
        aiBlock->modeU.mode_s = 0x1004;
        aiBlock->numInstincts = aiClass->numInstincts;
        aiBlock->moveSpeed = 1.5f;
        if (thing->pAnimTable != 0) {
            F5_PTR(SithPuppetSubSlot, thing->pSubE0)->puppet_subrecord_ptr_byte = aiClass->sub_u.b.puppetSubByte;
            puppetStatePtr = F5_PTR(void, thing->pSubE0);
            ((SithPuppetSubSlot *)puppetStatePtr)->scaled_address_s16 = (s16)(aiClass->sub_u.baseSubIdx + (((SithPuppetSubSlot *)puppetStatePtr)->byte_val_word * 8));
        }
        aiBlock->allowedSurfaceTypes = 0;
        mem_zero_dcache(&aiBlock->awareness, 0x54);
    }
}
/* --- member 8: sithAI_Free --- */

void sithAI_Free(SithThing *thing)
{
  if (thing->pAIControl != 0) {
    sithAI_FreeAI((u32)F5_PTR(SithAIControlBlock, thing->pAIControl)->aiIdx);
    thing->pAIControl = 0;
    thing->controlType = SITH_CT_PLOT;
  }
}

/* --- member 9: sithAI_HasInstinct --- */

static __inline__ s32 find_slot(SithAIControlBlock *ai, s32 target_id) {
    s32 i = 0;
    s32 count = ai->numInstincts;
    SithAIInstinctDesc *desc;

    if (count != 0) {
        desc = (SithAIInstinctDesc *)F5_PTR(SithAIClassN64, ai->ai_class_or_instinct_recs_ptr)->instincts;
        do {
            if (desc->instinctId == target_id) {
                return i;
            }
            i++;
            desc++;
        } while (i < count);
    }
    return -1;
}

s32 sithAI_HasInstinct(SithAIControlBlock *ai, s32 target_id) {
    return find_slot(ai, target_id) != -1;
}

/* --- member 10: sithAI_EnableInstinct --- */


s32 sithAI_EnableInstinct(SithAIControlBlock *ai, s32 instinctIdWord, u32 enableFlag) {
    s32 i;
    s32 idx;
    SithAIInstinctDesc *instincts;

    enableFlag &= 0xFF;
    for (i = 0; i < ai->numInstincts; i++) {
        instincts = (SithAIInstinctDesc *)F5_PTR(SithAIClassN64, ai->ai_class_or_instinct_recs_ptr)->instincts;
        if (instincts[i].instinctId == instinctIdWord) {
            idx = i;
            goto found;
        }
    }
    idx = -1;
found:
    if (idx == -1) {
        return 0;
    }
    if (enableFlag != 0) {
        ai->aInstinctStates[idx].flagsU.flags &= ~1;
    } else {
        ai->aInstinctStates[idx].flagsU.flags |= 1;
    }
    return 1;
}
/* --- member 11: sithAI_Stop --- */

void sithAI_Stop(SithThing *victim)
{
  SithAIControlBlock *ai;

  if ((victim != NULL) && (ai = F5_PTR(SithAIControlBlock, victim->pAIControl), ai != NULL)) {
    sithAIMove_StopAIMovement(ai);
    sithAIUtil_AISetMode(ai, 4);
    sithAIUtil_ClearAIWaypoint(ai);
  }
}

/* --- member 12: sithAI_StopAllAttackingAIs --- */


void sithAI_StopAllAttackingAIs(void) {
    s32 i;
    for (i = 0; i <= sithAI_lastUsedAIIndex; i++) {
        SithAIControlBlock *slot = (SithAIControlBlock *)sithAI_apControlBlocks[i];
        if (slot != NULL) {
            SithThing *obj = F5_PTR_LOAD(&slot->pOwner, SithThing);
            if (obj == NULL) {
                continue;
            }
            if (obj->controlType == SITH_CT_AI && !(obj->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED)) && (slot->modeU.mode & SITHAI_MODE_ATTACKING)) {
                sithAIMove_AIStop(slot);
                sithAIUtil_AISetMode(slot, 4);
            }
        }
    }
}

/* --- member 13: sithAI_ProcessUnhandledWpntEvent --- */

s32 sithAI_ProcessUnhandledWpntEvent(SithAIControlBlock *ai, u32 mode)
{
  switch (mode)
  {
    case SITHAI_EVENT_TOUCHED:
    case SITHAI_EVENT_HIT_WALL:
    case SITHAI_EVENT_HIT_CLIFF:
      sithAI_EmitEvent(ai, 0x80000, 0);
      if (sithAIUtil_AIMoveToNextWpnt(ai, ai->moveSpeed, 0, 0) != 0)
      {
        return 1;
      }

    default:
      return 0;
  }
}

/* --- member 14: sithAI_ProcessBlockedEvent --- */

s32 sithAI_ProcessBlockedEvent(SithAIControlBlock *ai, u32 mode) {
    switch (mode) {
    case SITHAI_EVENT_HIT_FLOOR:
        return 1;
    case SITHAI_EVENT_TOUCHED:
    case SITHAI_EVENT_HIT_THING:
        if (!(ai->modeU.mode & SITHAI_MODE_MOVING)) {
            return 0;
        }
    case SITHAI_EVENT_HIT_WALL:
    case SITHAI_EVENT_HIT_CLIFF:
        sithAIMove_Unreachable(ai);
        return 1;
    default:
        return 0;
    }
}

/* --- member 15: sithAI_GetInstinctIndex --- */

s32 sithAI_GetInstinctIndex(SithAIControlBlock *ai, s32 target_id) {
    s32 i = 0;
    s32 count = ai->numInstincts;
    SithAIInstinctDesc *desc;

    if (count != 0) {
        desc = (SithAIInstinctDesc *)F5_PTR(SithAIClassN64, ai->ai_class_or_instinct_recs_ptr)->instincts;
        do {
            if (desc->instinctId == target_id) {
                return i;
            }
            i++;
            desc++;
        } while (i < count);
    }
    return -1;
}

/* --- member 16: sithAI_CreateAI --- */

u32 sithAI_CreateAI(void)
{
  u8 popped_slot_byte;

  if (rs3d_byte_counter_h == 0) {
    return 0xffffffff;
  }
  popped_slot_byte = sith_ai_table[(u16)(rs3d_byte_counter_h - 1)];
  rs3d_byte_counter_h--;
  if ((s32)(s16)sithAI_lastUsedAIIndex < (s32)(u32)popped_slot_byte) {
    sithAI_lastUsedAIIndex = (u16)popped_slot_byte;
  }
  return (u32)popped_slot_byte;
}

/* --- member 17: sithAI_FreeAI --- */


void sithAI_FreeAI(s32 idx) {
    s32 i;
    heap_free((void *)sithAI_apControlBlocks[idx]);
    sithAI_apControlBlocks[idx] = NULL;
    if (idx == sithAI_lastUsedAIIndex) {
        for (i = idx - 1; i >= 0; i--) {
            if ((void *)sithAI_apControlBlocks[i] != NULL) {
                break;
            }
        }
        sithAI_lastUsedAIIndex = i;
    }
    sith_ai_table[rs3d_byte_counter_h++] = idx;
}

/* --- member 18: sithAI_ResetAllAIs --- */


void sithAI_ResetAllAIs(void) {
    s32 idx;
    rs3d_byte_counter_h = 0;
    for (idx = 0x95; idx >= 0; idx--) {
        s32 i;
        heap_free((void *)sithAI_apControlBlocks[idx]);
        sithAI_apControlBlocks[idx] = NULL;
        if (idx == sithAI_lastUsedAIIndex) {
            for (i = idx - 1; i >= 0; i--) {
                if ((void *)sithAI_apControlBlocks[i] != NULL) {
                    break;
                }
            }
            sithAI_lastUsedAIIndex = i;
        }
        sith_ai_table[rs3d_byte_counter_h++] = idx;
    }
}
