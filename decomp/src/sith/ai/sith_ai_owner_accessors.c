/* MATCHING TIER-1 GROUP TU (50 fns): sithCogFunctionAI_AISetMoveFrame + sithCogFunctionAI_AISetCutsceneMode + sithCogFunctionAI_AIClearCutsceneMode + sithCogFunctionAI_AISetSubMode + sithCogFunctionAI_AIClearSubMode + sithCogFunctionAI_AIGetMode + sithCogFunctionAI_AISetMode + sithCogFunctionAI_AIClearMode + sithCogFunctionAI_AIGetArmedMode + sithCogFunctionAI_AISetLookThing + sithCogFunctionAI_AISetMoveSpeed + sithCogFunctionAI_AISetMovePos + sithCogFunctionAI_AIGetHomePos + sithCogFunctionAI_AISetMoveThing + sithCogFunctionAI_AISetLookFrame + sithCogFunctionAI_AISetLookThingEyeLevel + sithCogFunctionAI_AIPauseMove + sithCogFunctionAI_AIDisableBodyTracking + sithCogFunctionAI_AIDisableHeadTracking + sithCogFunctionAI_AIEnableHeadTracking + sithCogFunctionAI_AIEnableBodyTracking + sithCogFunctionAI_AIWaitForStop + sithCogFunctionAI_AISetWpnt + sithCogFunctionAI_AISetWpntRank + sithCogFunctionAI_AIConnectWpnts + sithCogFunctionAI_AISetInstinctWpntMode + sithCogFunctionAI_AIClearInstinctWpntMode + sithCogFunctionAI_AIFleeToWpnt + sithCogFunctionAI_AIClearTraverseWpnts + sithCogFunctionAI_AIWpntHuntTarget + sithCogFunctionAI_AITraverseWpnts + sithCogFunctionAI_AIFindNearestWpnt + sithCogFunctionAI_AISetActiveWpntLayer + sithCogFunctionAI_AIEnableInstinct + sithCogFunctionAI_AISetFireTarget + sithCogFunctionAI_AIFlee + sithCogFunctionAI_AIStopFlee + sithCogFunctionAI_AISetClass + sithCogFunctionAI_AIRunOver + sithCogFunctionAI_AISetLookPos + sithCogFunctionAI_AISetMaxHomeDist + sithCogFunctionAI_AIGetGoalThing + sithCogFunctionAI_AISetAllowedSurfaceType + sithCogFunctionAI_IsAITargetInSight + sithCogFunctionAI_AIConnectWpntsOneWay + sithCogFunctionAI_AISetWpntFlags + sithCogFunctionAI_AIClearWpntFlags + sithCogFunctionAI_AISetGoalThing + sithCogFunctionAI_AISpat + sithCogFunctionAI_AIKnockout
   union 0x4108e4f0..0x4108f5d0 (4320 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_ui_types.h"

/* --- member 0 (head): sithCogFunctionAI_AISetMoveFrame --- */

extern void sithAI_EmitEvent();
extern s32 sithAIMove_AISetMovePos(s32, s32, f32);
extern void sithAIUtil_AISetMode();
extern u32 sithCollision_FindSectorAtThing(s32 arg0, s32 arg1, s32 arg2, f32 arg3);
extern void sithThing_SetPosAndOrientWithChildren();
extern s8 sithCog_cutsceneSkipCountdown;
extern u32 g_sithCog_pUiControlCog;

extern s32 sithAIMove_AISetLookThing();
extern s32 sithAIMove_StopAIMovement();
extern s32 sithCog_ThingSendMessageEx();
extern F5Vec3f global_vec3_scratch;
extern void sithAIMove_AISetLookPos();
extern s32 sithAIMove_AISetLookPosEyeLevel();
extern s32 sithAIUtil_AIPauseMove();
extern int sithAIUtil_AISetWpnt();
extern int sithAIUtil_AISetWpntRank();
extern s32 sithAIUtil_AIConnectWpnts();
extern void *sithAIUtil_AIGetWpntThing();
extern void sithAIUtil_AIClearMode();
extern s32 sithAIUtil_AIFindNearestWpnt();
extern void sithAIUtil_AITraverseWpnts(s32 arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4);
extern F5_PTR_CELL(s32) cur_actor_ptr;
extern int sithAIUtil_AISetActiveWpntLayer();
extern s32 sithAI_EnableInstinct();
extern f32 gate_thresh_f;
extern s32 sithAI_ForceInstinctUpdate(SithAIControlBlock *, s32, u8);
extern void sithPuppet_RemoveAllTracks();
extern s32 sithPuppet_PlayForceMoveMode(void *, s32, void *, f32);
extern void sithAIMove_PuppetCallback();
extern s32 sithSoundClass_PlayModeRandom(void *a0, s32 a1);
extern s32 enqueue_delayed_record();
extern void *sithInventory_GetType(s32 a0);
extern void sithCog_SendMessageEx(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern int sithAIUtil_AISetWpntFlags();
extern int sithAIUtil_AIClearWpntFlags();
extern void sithPuppet_StopMode(void *arg0, s32 arg1, f32 arg2);

void sithCogFunctionAI_AISetMoveFrame(s32 unusedSender, s32 pathEntryIdx, SithThing *pThing) {
    u32 pathTableBase;
    s32 entryByteOffset;
    SithAIControlBlock *pAiBlock;

    if (pThing != NULL) {
        pAiBlock = F5_PTR(SithAIControlBlock, pThing->pAIControl);
        if ((pAiBlock != NULL) && (pathTableBase = pAiBlock->pFrames, (pathTableBase != 0)) && ((u32)pathEntryIdx < pAiBlock->numFrames)) {
            if ((sithCog_cutsceneSkipCountdown != -1) || ((F5_PHYS0_PTR(SithCogMsgNode, g_sithCog_pUiControlCog)->active_state != 0) && (F5_PHYS0_PTR(SithCogMsgNode, g_sithCog_pUiControlCog)->mode_code == 0x1D))) {
                entryByteOffset = pathEntryIdx * 0xC;
                sithThing_SetPosAndOrientWithChildren(pThing, 0, pAiBlock->pFrames + entryByteOffset, sithCollision_FindSectorAtThing(pThing->inSector.sectorIndex, (s32)&pThing->pos, pathTableBase + entryByteOffset, 0.0f), 0);
                pAiBlock->movePos.x = pThing->pos.x;
                pAiBlock->movePos.y = pThing->pos.y;
                pAiBlock->movePos.z = pThing->pos.z;
                pAiBlock->moveStartPos.x = pThing->pos.x;
                pAiBlock->moveStartPos.y = pThing->pos.y;
                pAiBlock->moveStartPos.z = pThing->pos.z;
                sithAIUtil_AISetMode((s32)pAiBlock, 1);
                if (pAiBlock->modeU.mode_s & SITHAI_MODE_WANTALLEVENTS) {
                    sithAI_EmitEvent((s32)pAiBlock, 0x40, 0);
                }
            } else {
                sithAIMove_AISetMovePos((s32)pAiBlock, pathTableBase + (pathEntryIdx * 0xC), pAiBlock->moveSpeed);
            }
        }
    }
}

/* --- member 1: sithCogFunctionAI_AISetCutsceneMode --- */

void sithCogFunctionAI_AISetCutsceneMode(u32 unusedSender, SithThing *thing)
{
  if ((thing != NULL) && (thing->pAIControl != 0)) {
    sithAIUtil_AISetMode(thing->pAIControl, 0x100);
  }
}

/* --- member 2: sithCogFunctionAI_AIClearCutsceneMode --- */

void sithCogFunctionAI_AIClearCutsceneMode(u32 unusedSender, SithThing *thing)
{
  if ((thing != NULL) && (thing->pAIControl != 0)) {
    sithAIUtil_AISetMode(thing->pAIControl, 4);
  }
}

/* --- member 3: sithCogFunctionAI_AISetSubMode --- */

void sithCogFunctionAI_AISetSubMode(s32 unusedArg0, s32 flagsMaskWord, void *thingPtr) {
    void *aiOwnerSlotPtr;

    if (thingPtr != NULL) {
        aiOwnerSlotPtr = ((void *)((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerSlotPtr != NULL) {
            (((SithAIControlBlock *)aiOwnerSlotPtr)->submodeU.submode_s) = (s32) ((((SithAIControlBlock *)aiOwnerSlotPtr)->submodeU.submode_s) | flagsMaskWord);
        }
    }
}

/* --- member 4: sithCogFunctionAI_AIClearSubMode --- */

void sithCogFunctionAI_AIClearSubMode(s32 unusedArg0, s32 flagsMaskWord, void *thingPtr) {
    void *aiOwnerSlotPtr;

    if (thingPtr != NULL) {
        aiOwnerSlotPtr = ((void *)((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerSlotPtr != NULL) {
            (((SithAIControlBlock *)aiOwnerSlotPtr)->submodeU.submode_s) = (s32) ((((SithAIControlBlock *)aiOwnerSlotPtr)->submodeU.submode_s) & ~flagsMaskWord);
        }
    }
}

/* --- member 5: sithCogFunctionAI_AIGetMode --- */

s32 sithCogFunctionAI_AIGetMode(s32 unusedArg0, void *ai_rec_ptr) {
    s32 aiMode;
    void *owner_rec_ptr;

    aiMode = -1;
    if (ai_rec_ptr != NULL) {
        owner_rec_ptr = ((void *)((SithThing *)ai_rec_ptr)->pAIControl);
        if (owner_rec_ptr != NULL) {
            aiMode = (((SithAIControlBlock *)owner_rec_ptr)->modeU.mode_s);
        }
    }
    return aiMode;
}

/* --- member 6: sithCogFunctionAI_AISetMode --- */

void sithCogFunctionAI_AISetMode(u32 unusedSender, u32 or_in_flag_mask, SithThing *thing)
{
  SithAIControlBlock *ai;
  u32 flags_merged;

  if ((thing != NULL) && (ai = F5_PTR(SithAIControlBlock, thing->pAIControl), ai != NULL)) {
    flags_merged = ai->modeU.mode;
    ai->modeU.mode = flags_merged | or_in_flag_mask;
    if (flags_merged != (flags_merged | or_in_flag_mask)) {
      sithAI_EmitEvent(ai, 0x100, flags_merged);
    }
  }
}

/* --- member 7: sithCogFunctionAI_AIClearMode --- */

void sithCogFunctionAI_AIClearMode(u32 unusedSender, u32 clear_mask_c, u32 thing_addr)
{
  u32 new_flags;
  SithAIControlBlock *ai;

  if (thing_addr != 0) {
    ai = F5_PTR(SithAIControlBlock, ((SithThing *)thing_addr)->pAIControl);
    if (ai != NULL) {
      thing_addr = ai->modeU.mode;
      new_flags = thing_addr & ~clear_mask_c;
      ai->modeU.mode = new_flags;
      if (thing_addr != new_flags) {
        sithAI_EmitEvent(ai, 0x100, thing_addr);
      }
    }
  }
}

/* --- member 8: sithCogFunctionAI_AIGetArmedMode --- */

s8 sithCogFunctionAI_AIGetArmedMode(s32 unusedArg0, void *puppetPtr)
{
  s8 *subBytePtr;
  s8 *puppetByteBasePtr;
  if (puppetPtr != NULL)
  {
    if (subBytePtr)
    {
      subBytePtr = F5_PTR(s8, ((SithThing *)puppetPtr)->pSubE0);
    }
    else
    {
      subBytePtr = F5_PTR(s8, ((SithThing *)puppetPtr)->pSubE0);
    }
    if (subBytePtr != NULL)
    {
      return *subBytePtr;
    }
  }
  return -1;
}

/* --- member 9: sithCogFunctionAI_AISetLookThing --- */

void sithCogFunctionAI_AISetLookThing(u32 unusedSender, u32 forward_arg, SithThing *thing)
{
  if ((thing != NULL) && (thing->pAIControl != 0)) {
    sithAIMove_AISetLookThing(thing->pAIControl, forward_arg);
  }
}

/* --- member 10: sithCogFunctionAI_AISetMoveSpeed --- */
/* @rodata_f32 0x41200000=kRodata_set_ai_owner_float_1d0_clamped_0_10_10_f32 */

void sithCogFunctionAI_AISetMoveSpeed(s32 unusedArg0, f32 clampFloatValue, void *aiCtrlPtrWord) {
    f32 clampedSpeed;
    void *ownerThingPtrWord;

    if (aiCtrlPtrWord != NULL) {
        ownerThingPtrWord = ((void *)((SithThing *)aiCtrlPtrWord)->pAIControl);
        if (ownerThingPtrWord != NULL) {
            if (clampFloatValue < 0.0f) {
                clampedSpeed = 0.0f;
            } else if (10.0f < clampFloatValue) {
                clampedSpeed = 10.0f;
            } else {
                clampedSpeed = clampFloatValue;
            }
            (((SithAIControlBlock *)ownerThingPtrWord)->moveSpeed) = clampedSpeed;
        }
    }
}

/* --- member 11: sithCogFunctionAI_AISetMovePos --- */

void sithCogFunctionAI_AISetMovePos(SithCogWaitRecord *waitRec, s32 notify_enable_flag, u32 lookup_key_word, SithThing *pActorThing)
{
  s32 aiSetMovePosHitResult;
  SithAIControlBlock *pAiOwnerRec;

  if ((pActorThing != NULL) &&
     (pAiOwnerRec = F5_PTR_LOAD(&pActorThing->pAIControl, SithAIControlBlock), pAiOwnerRec != NULL)) {
    if ((pAiOwnerRec->submodeU.submode & 3) != 0) {
      sithAIMove_StopAIMovement(pAiOwnerRec);
    }
    aiSetMovePosHitResult = sithAIMove_AISetMovePos((s32)pAiOwnerRec, (s32)lookup_key_word, pAiOwnerRec->moveSpeed);
    if (aiSetMovePosHitResult == 0) {
      sithCog_ThingSendMessageEx(pAiOwnerRec->pOwner, 0, SITHCOG_MSG_ARRIVED, 0, 0, 0, 0);
    }
    else if (notify_enable_flag != 0) {
      waitRec->wait_mode = 7;
      waitRec->target_ptr = (s32)pActorThing;
    }
  }
}

/* --- member 12: sithCogFunctionAI_AIGetHomePos --- */

typedef struct SithThingCtrlU_getvec {
    u8 pad0[0x1F8];
    union {
        F5Ptr32 pAIControl;
        F5Ptr32 pControl;
    } ctrl;
} SithThingCtrlU_getvec;

F5Vec3f *sithCogFunctionAI_AIGetHomePos(s32 unusedArg0, SithThingCtrlU_getvec *thing) {
    if (thing != NULL && thing->ctrl.pAIControl != (F5Ptr32)0) {
        global_vec3_scratch.x = F5_PTR(SithAIControlBlock, thing->ctrl.pAIControl)->movePos.x;
        global_vec3_scratch.y = F5_PTR(SithAIControlBlock, thing->ctrl.pAIControl)->movePos.y;
        global_vec3_scratch.z = F5_PTR(SithAIControlBlock, thing->ctrl.pAIControl)->movePos.z;
    } else {
        f32 z = 0.0f;
        global_vec3_scratch.z = z;
        global_vec3_scratch.y = z;
        global_vec3_scratch.x = z;
    }
    return &global_vec3_scratch;
}

/* --- member 13: sithCogFunctionAI_AISetMoveThing --- */

void sithCogFunctionAI_AISetMoveThing(SithCogWaitRecord *waitRec, u8 notifyFlagByte, SithThing *pTargetThing, SithThing *pLinkedThing) {
    SithAIControlBlock *pAiMoveOwnerRec;

    if (pLinkedThing != NULL) {
        pAiMoveOwnerRec = F5_PTR_LOAD(&pLinkedThing->pAIControl, SithAIControlBlock);
        if (pAiMoveOwnerRec != NULL) {
            pAiMoveOwnerRec->pGoalThing = (u32)pTargetThing;
#ifdef PC_PORT
            /* COG VM returns 0 for invalid thing ID (-1); on N64 reading &pTargetThing->pos (0x18)
             * reads RDRAM physical 0x18, whereas on x86-64 dereferencing 0x18 SIGSEGVs. */
            if (pTargetThing == NULL) {
                return;
            }
#endif
            sithAIMove_AISetMovePos((s32)pAiMoveOwnerRec, (s32)&pTargetThing->pos, pAiMoveOwnerRec->moveSpeed);
            if (notifyFlagByte & 0xFF) {
                waitRec->wait_mode = 7;
                waitRec->target_ptr = (s32)pLinkedThing;
            }
        }
    }
}

/* --- member 14: sithCogFunctionAI_AISetLookFrame --- */

void sithCogFunctionAI_AISetLookFrame(u32 unusedSender, u32 table_entry_idx, SithThing *thing)
{
  SithAIControlBlock *ai;

  if ((thing != NULL) && (ai = F5_PTR(SithAIControlBlock, thing->pAIControl), ai != NULL) &&
      (ai->pFrames != 0) && (table_entry_idx < ai->numFrames)) {
    sithAIMove_AISetLookPos(ai, ai->pFrames + table_entry_idx * 0xc);
  }
}

/* --- member 15: sithCogFunctionAI_AISetLookThingEyeLevel --- */

void sithCogFunctionAI_AISetLookThingEyeLevel(u32 unusedSender, SithThing *actor, SithThing *holder)
{
#ifdef PC_PORT
  /* COG VM returns 0 for invalid thing ID (-1); on N64 &actor->pos reads RDRAM 0x18,
   * whereas on x86-64 dereferencing NULL actor SIGSEGVs. */
  if ((actor != NULL) && (holder != NULL) && (holder->pAIControl != 0)) {
#else
  if ((holder != NULL) && (holder->pAIControl != 0)) {
#endif
    sithAIMove_AISetLookPosEyeLevel(holder->pAIControl, &actor->pos);
  }
}

/* --- member 16: sithCogFunctionAI_AIPauseMove --- */

void sithCogFunctionAI_AIPauseMove(u32 unusedSender, u32 evt_payload, SithThing *actor)
{
  if ((actor != NULL) && (actor->pAIControl != 0)) {
    sithAIUtil_AIPauseMove(actor->pAIControl, evt_payload);
  }
}

/* --- member 17: sithCogFunctionAI_AIDisableBodyTracking --- */

void sithCogFunctionAI_AIDisableBodyTracking(s32 unusedArg0, void *thingPtr) {
    void *aiOwnerSlotPtr;

    if (thingPtr != NULL) {
        aiOwnerSlotPtr = ((void *)((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerSlotPtr != NULL) {
            (((SithAIControlBlock *)aiOwnerSlotPtr)->submodeU.submode_s) = (s32) ((((SithAIControlBlock *)aiOwnerSlotPtr)->submodeU.submode_s) & ~SITHAI_SUBMODE_BODYTRACKINGMOTION);
        }
    }
}

/* --- member 18: sithCogFunctionAI_AIDisableHeadTracking --- */

void sithCogFunctionAI_AIDisableHeadTracking(s32 unusedArg0, void *thingPtr) {
    void *aiOwnerSlotPtr;

    if (thingPtr != NULL) {
        aiOwnerSlotPtr = ((void *)((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerSlotPtr != NULL) {
            (((SithAIControlBlock *)aiOwnerSlotPtr)->submodeU.submode_s) = (s32) ((((SithAIControlBlock *)aiOwnerSlotPtr)->submodeU.submode_s) & ~(SITHAI_SUBMODE_HEADTRACK_TARGET | SITHAI_SUBMODE_HEADTRACKINGMOTION));
        }
    }
}

/* --- member 19: sithCogFunctionAI_AIEnableHeadTracking --- */

void sithCogFunctionAI_AIEnableHeadTracking(s32 unusedArg0, s32 aiOwnerValueWord, void *thingPtr) {
    void *aiOwnerPtr;
    void *aiOwnerReloadPtr;

    if (thingPtr != NULL) {
        aiOwnerPtr = F5_PTR(void, ((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerPtr != NULL) {
            (((SithAIControlBlock *)aiOwnerPtr)->pTargetThing) = (u32)aiOwnerValueWord;
            aiOwnerReloadPtr = F5_PTR(void, ((SithThing *)thingPtr)->pAIControl);
            (((SithAIControlBlock *)aiOwnerReloadPtr)->submodeU.submode_s) = (s32) ((((SithAIControlBlock *)aiOwnerReloadPtr)->submodeU.submode_s) | 0x1C00);
        }
    }
}

/* --- member 20: sithCogFunctionAI_AIEnableBodyTracking --- */

void sithCogFunctionAI_AIEnableBodyTracking(s32 unusedArg0, s32 aiOwnerValueWord, void *thingPtr) {
    void *aiOwnerPtr;
    void *aiOwnerReloadPtr;

    if (thingPtr != NULL) {
        aiOwnerPtr = F5_PTR(void, ((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerPtr != NULL) {
            (((SithAIControlBlock *)aiOwnerPtr)->pTargetThing) = (u32)aiOwnerValueWord;
            aiOwnerReloadPtr = F5_PTR(void, ((SithThing *)thingPtr)->pAIControl);
            (((SithAIControlBlock *)aiOwnerReloadPtr)->submodeU.submode_s) = (s32) ((((SithAIControlBlock *)aiOwnerReloadPtr)->submodeU.submode_s) | SITHAI_SUBMODE_BODYTRACKINGMOTION);
        }
    }
}

/* --- member 21: sithCogFunctionAI_AIWaitForStop --- */

void sithCogFunctionAI_AIWaitForStop(void *dstRecordPtr, void *thingPtr) {
    void *aiOwnerPtr;

    if (thingPtr != NULL) {
        aiOwnerPtr = F5_PTR(void, ((SithThing *)thingPtr)->pAIControl);
        if ((aiOwnerPtr != NULL) && ((((SithAIControlBlock *)aiOwnerPtr)->modeU.mode_s) & (SITHAI_MODE_MOVING | SITHAI_MODE_TURNING))) {
            (((SithCogWaitRecord *)dstRecordPtr)->wait_mode) = 7;
            (((SithCogWaitRecord *)dstRecordPtr)->target_ptr) = (s32)thingPtr;
        }
    }
}
/* --- member 22: sithCogFunctionAI_AISetWpnt --- */

void sithCogFunctionAI_AISetWpnt(u32 unusedArg1,u32 val,int target)

{
  if (target != 0) {
    sithAIUtil_AISetWpnt(target,val);
  }
  return;
}

/* --- member 23: sithCogFunctionAI_AISetWpntRank --- */

void sithCogFunctionAI_AISetWpntRank(u32 unusedArg1,u32 byte_value,u32 rec_idx)

{
  sithAIUtil_AISetWpntRank(rec_idx,byte_value);
  return;
}

/* --- member 24: sithCogFunctionAI_AIConnectWpnts --- */

void sithCogFunctionAI_AIConnectWpnts(u32 unusedArg1,u32 link_target_b,u32 link_source_a)

{
  sithAIUtil_AIConnectWpnts(link_source_a,link_target_b,1);
  return;
}

/* --- member 25: sithCogFunctionAI_AISetInstinctWpntMode --- */

void sithCogFunctionAI_AISetInstinctWpntMode(s32 unusedArg0, void *thingPtr) {
    void *aiOwnerSlotPtr;

    if (thingPtr != NULL) {
        aiOwnerSlotPtr = ((void *)((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerSlotPtr != NULL) {
            (((SithAIControlBlock *)aiOwnerSlotPtr)->modeU.mode_s) = (s32) ((((SithAIControlBlock *)aiOwnerSlotPtr)->modeU.mode_s) | SITHAI_MODE_INSTINCTUSEWPNTS);
        }
    }
}

/* --- member 26: sithCogFunctionAI_AIClearInstinctWpntMode --- */

void sithCogFunctionAI_AIClearInstinctWpntMode(s32 unusedArg0, void *thingPtr) {
    void *aiOwnerPtr;

    if (thingPtr != NULL) {
        aiOwnerPtr = ((void *)((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerPtr != NULL) {
            (((SithAIControlBlock *)aiOwnerPtr)->modeU.mode_s) = (s32) ((((SithAIControlBlock *)aiOwnerPtr)->modeU.mode_s) & ~SITHAI_MODE_INSTINCTUSEWPNTS);
        }
    }
}

/* --- member 27: sithCogFunctionAI_AIFleeToWpnt --- */

void sithCogFunctionAI_AIFleeToWpnt(u32 unusedSender, u32 evt_payload, SithThing *thing)
{
  u32 oldMode;
  SithAIControlBlock *ai;

  if ((thing != NULL) && (thing->type == SITH_THING_ACTOR) && (ai = F5_PTR(SithAIControlBlock, thing->pAIControl), ai != NULL)) {
    ai->pFleeFromThing = (u32)sithAIUtil_AIGetWpntThing(ai, evt_payload);
    oldMode = ai->modeU.mode;
    sithAIUtil_AISetMode(ai, 0x10000000);
    sithAI_EmitEvent(thing->pAIControl, 0x100, oldMode);
  }
}

/* --- member 28: sithCogFunctionAI_AIClearTraverseWpnts --- */

void sithCogFunctionAI_AIClearTraverseWpnts(u32 unusedSender, SithThing *thing)
{
  if ((thing != NULL) && (thing->pAIControl != 0)) {
    sithAIUtil_AIClearMode(thing->pAIControl, 0x4000000);
  }
}

/* --- member 29: sithCogFunctionAI_AIWpntHuntTarget --- */

s32 sithCogFunctionAI_AIWpntHuntTarget(s32 unusedArg0, f32 degTurnArg, f32 moveSpeedArg, s32 aiThingHandleArg) {
    s32 savedAiModeWord;
    s32 nearestWpntIdx;
    s32 wpntIdx;
    void *pLocal;

    wpntIdx = -1;
    if (aiThingHandleArg != 0) {
        pLocal = F5_PTR(void, F5_PTR(SithThing, aiThingHandleArg)->pAIControl);
        if (pLocal != NULL) {
            savedAiModeWord = (((SithAIControlBlock *)pLocal)->modeU.mode_s);
            ((SithAIControlBlock *)pLocal)->pTargetThing = (s32) *F5_PTR_GET(cur_actor_ptr, s32);
            sithAIUtil_AISetMode((s32) pLocal, 0x800000);
            nearestWpntIdx = sithAIUtil_AIFindNearestWpnt(aiThingHandleArg, 1U);
            if (nearestWpntIdx >= 0) {
                wpntIdx = nearestWpntIdx;
                sithAIUtil_AITraverseWpnts((s32) pLocal, wpntIdx, moveSpeedArg, degTurnArg, 0);
            } else {
                sithAIUtil_AISetMode((s32) pLocal, 4);
            }
            sithAI_EmitEvent((s32) F5_PTR(void, F5_PTR(SithThing, aiThingHandleArg)->pAIControl), 0x100, savedAiModeWord);
        }
    }
    return wpntIdx;
}

/* --- member 30: sithCogFunctionAI_AITraverseWpnts --- */

s32 sithCogFunctionAI_AITraverseWpnts(s32 unusedArg0, s32 traverseModeWord, f32 degTurnFloat, f32 moveSpeedFloat, s32 wpntIdxWord, SithThing *aiThing) {
    u32 waypointLocal;

    if (aiThing != NULL) {
        waypointLocal = aiThing->pAIControl;
        if (waypointLocal != 0) {
            sithAIUtil_AITraverseWpnts((s32)waypointLocal, wpntIdxWord, moveSpeedFloat, degTurnFloat, traverseModeWord);
            return 1;
        }
        return -1;
    }
    return -1;
}

/* --- member 31: sithCogFunctionAI_AIFindNearestWpnt --- */

s32 sithCogFunctionAI_AIFindNearestWpnt(s32 unusedSender, void *pThing) {
    if (pThing != NULL) {
        if (((((SithThing *)pThing)->type) == 0xA) || ((((SithThing *)pThing)->pAIControl) != 0)) {
            return sithAIUtil_AIFindNearestWpnt(pThing, 1);
        }
    }
    return -1;
}

/* --- member 32: sithCogFunctionAI_AISetActiveWpntLayer --- */

void sithCogFunctionAI_AISetActiveWpntLayer(u32 cb_ctx,u32 cb_arg)

{
  sithAIUtil_AISetActiveWpntLayer(cb_arg);
  return;
}

/* --- member 33: sithCogFunctionAI_AIEnableInstinct --- */

s32 sithCogFunctionAI_AIEnableInstinct(s32 unusedSender, s32 bEnableFlagRaw, s32 pInstinctNamePtr, void *pThing)
{
  int instinctEnableByteMasked;
  s32 pAiSub;
  instinctEnableByteMasked = bEnableFlagRaw & 0xFF;
  if (pThing != NULL)
  {
    pAiSub = ((SithThing *)pThing)->pAIControl;
    if (pAiSub != 0)
    {
      return sithAI_EnableInstinct(pAiSub, pInstinctNamePtr, instinctEnableByteMasked);
    }
  }
  return 0;
}

/* --- member 34: sithCogFunctionAI_AISetFireTarget --- */
/* @rodata_f32 0x4f000000=kSithCogFunctionAI_SetFireTarget_UintToFloatBias */


void sithCogFunctionAI_AISetFireTarget(s32 unusedArg0, s32 targetThing, SithThing *actorPtr) {
    if (targetThing != 0 && actorPtr != 0) {
        SithAIControlBlock *sub = F5_PTR(SithAIControlBlock, actorPtr->pAIControl);
        if (sub != 0) {
            u32 oldModeWord;
            sub->pGoalThing = (u32)targetThing;
            sub->pTargetThing = (u32)targetThing;
            sub->msecAttackStart = (u32)gate_thresh_f;
            oldModeWord = sub->modeU.mode;
            sithAIUtil_AISetMode(sub, 2);
            if (!(sub->submodeU.submode & SITHAI_SUBMODE_CONTINUOUSWPNTMOTION)) {
                sithAIUtil_AIClearMode(sub, 0x4000000);
            }
            sithAI_ForceInstinctUpdate(sub, 3, 0);
            sithAI_ForceInstinctUpdate(sub, 5, 0);
            sithAI_ForceInstinctUpdate(sub, 4, 0);
            if (sub->modeU.mode != oldModeWord) {
                sithAI_EmitEvent(sub, 0x100, oldModeWord);
            }
        }
    }
}

/* --- member 35: sithCogFunctionAI_AIFlee --- */

void sithCogFunctionAI_AIFlee(u32 unusedSender, u32 fleeTarget, SithThing *thing)
{
  SithAIControlBlock *ai;
  u32 oldMode;

  if ((fleeTarget != 0) && (thing != NULL) && (thing->type == SITH_THING_ACTOR) && (ai = F5_PTR(SithAIControlBlock, thing->pAIControl), ai != NULL)) {
    oldMode = ai->modeU.mode;
    ai->pFleeFromThing = fleeTarget;
    if ((oldMode & 0x800) == 0) {
      sithAIUtil_AISetMode(ai, 0x800);
      sithAI_EmitEvent(ai, 0x100, oldMode);
    }
  }
}

/* --- member 36: sithCogFunctionAI_AIStopFlee --- */

void sithCogFunctionAI_AIStopFlee(u32 unusedSender, SithThing *thing)
{
  SithAIControlBlock *ai;
  u32 oldMode;

  if ((thing != NULL) && (thing->type == SITH_THING_ACTOR) && (ai = F5_PTR(SithAIControlBlock, thing->pAIControl), ai != NULL) && ((oldMode = ai->modeU.mode, (oldMode & 0x800) != 0))) {
    sithAIUtil_AISetMode(ai, 4);
    sithAI_EmitEvent(ai, 0x100, oldMode);
    ai->pFleeFromThing = 0;
  }
}

/* --- member 37: sithCogFunctionAI_AISetClass --- */
void sithCogFunctionAI_AISetClass(s32 unusedArg0, SithAIClassHeader *aiClass, SithThing *thing) {
    if ((aiClass != NULL) & (thing != NULL)) {
        void *ai = F5_PTR_LOAD((void *)&thing->pAIControl, void);
        if (ai != NULL) {
            F5_PTR_STORE((void *)&((SithAIControlBlock *)ai)->ai_class_or_instinct_recs_ptr, void, aiClass);
            thing->id_s32 = (s32)aiClass;
            ((SithAIControlBlock *)F5_PTR_LOAD((void *)&thing->pAIControl, void))->numInstincts = aiClass->numInstincts;
        }
    }
}

/* --- member 38: sithCogFunctionAI_AIRunOver --- */
/* @rodata_f32 0x447a0000=kRodata_start_ai_move_order_30_1000_f32 */

typedef struct SithInvTypeCogView {
    u8 pad_00[0x0C];
    s32 pCog;
} SithInvTypeCogView;

void sithCogFunctionAI_AIRunOver(SithCogMsgNode *srcCog, s32 moveArg1, f32 durationSec, SithThing *actor) {
    s32 queuedParams[16];
    SithInvTypeCogView *invType;
    if (actor == NULL || actor->puppetEntriesU.stop_key_s32 == 0) {
        return;
    }
    if ((F5_PTR_LOAD(&actor->pAIControl, void) == NULL) | (durationSec <= 0.0f)) {
        return;
    }
    sithPuppet_RemoveAllTracks(actor);
    actor->flags2U.flags2 |= (SITH_AF_INVULNERABLE | SITH_AF_IMMOBILE);
    sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_WHIPSWING, &sithAIMove_PuppetCallback, 0.0f);
    actor->puppet_mode_view.mode_code_u8_field_155 = 1;
    actor->moveStatusU.moveStatus = SITHPLAYERMOVE_RUNOVER;
    sithSoundClass_PlayModeRandom(actor, SITHSOUNDCLASS_DEATH2);
    queuedParams[3] = 0;
    queuedParams[1] = moveArg1;
    queuedParams[2] = actor->idx;
    queuedParams[0] = srcCog->cog_id;
    enqueue_delayed_record(4, queuedParams, (s32)(durationSec * 1000.0f));
    invType = (SithInvTypeCogView *)sithInventory_GetType(actor->curWeaponID);
    if (invType->pCog != 0) {
        sithCog_SendMessageEx(invType->pCog, SITHCOG_MSG_DESELECTED, 0, 0, 3, actor->idx, 0, 0, 0, 0, 0);
    }
    F5_PTR(SithAIControlBlock, actor->pAIControl)->modeU.mode |= SITHAI_MODE_DISABLED;
    F5_PTR(SithAIControlBlock, actor->pAIControl)->modeU.mode &= ~(SITHAI_MODE_MOVING | SITHAI_MODE_TURNING | SITHAI_MODE_LOOKING | SITHAI_MODE_ACTIVE);
}

/* --- member 39: sithCogFunctionAI_AISetLookPos --- */

void sithCogFunctionAI_AISetLookPos(u32 unusedSender, u32 lookPosArg, SithThing *thing)
{
  if ((thing != NULL) && (thing->pAIControl != 0)) {
    sithAIMove_AISetLookPos(thing->pAIControl, lookPosArg);
  }
}

/* --- member 40: sithCogFunctionAI_AISetMaxHomeDist --- */

void sithCogFunctionAI_AISetMaxHomeDist(s32 unusedArg0, f32 value_f32, void *ai_rec_ptr) {
    void *owner_rec_ptr;

    if (ai_rec_ptr != NULL) {
        owner_rec_ptr = ((void *)((SithThing *)ai_rec_ptr)->pAIControl);
        if (owner_rec_ptr != NULL) {
            (((SithAIControlBlock *)owner_rec_ptr)->maxHomeDist) = value_f32;
        }
    }
}

/* --- member 41: sithCogFunctionAI_AIGetGoalThing --- */

volatile unsigned int sithCogFunctionAI_AIGetGoalThing(s32 resultValueWord, void *thingPtr)
{
  F5_PTR_CELL(void) *targetPtrSlotAddr;
  void *aiOwnerSlotPtr;
  void *targetObjPtr;
  resultValueWord = -1U;
  if (thingPtr != NULL)
  {
    aiOwnerSlotPtr = (void *)((SithThing *)thingPtr)->pAIControl;
    if (aiOwnerSlotPtr != NULL)
    {
      targetPtrSlotAddr = (F5_PTR_CELL(void) *) ((s8 *)&((SithAIControlBlock *)aiOwnerSlotPtr)->pGoalThing);
      targetObjPtr = F5_PTR_LOAD(targetPtrSlotAddr, void);
      if (targetObjPtr != NULL)
      {
        resultValueWord = ((SithThing *)targetObjPtr)->idx;
      }
    }
  }
  return resultValueWord;
}

/* --- member 42: sithCogFunctionAI_AISetAllowedSurfaceType --- */

void sithCogFunctionAI_AISetAllowedSurfaceType(s32 unusedArg0, s32 flagsMaskWord, void *thingPtr) {
    void *aiOwnerSlotPtr;

    if (thingPtr != NULL) {
        aiOwnerSlotPtr = ((void *)((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerSlotPtr != NULL) {
            ((SithAIControlBlock *)aiOwnerSlotPtr)->allowedSurfaceTypes = (s32) ((((SithAIControlBlock *)aiOwnerSlotPtr)->allowedSurfaceTypes) | flagsMaskWord);
        }
    }
}

/* --- member 43: sithCogFunctionAI_IsAITargetInSight --- */

s32 sithCogFunctionAI_IsAITargetInSight(s32 unusedArg0, SithThing *actor) {
    if (actor != NULL && actor->type == SITH_THING_ACTOR) {
        SithAIControlBlock *sub = F5_PTR_LOAD(&actor->pAIControl, SithAIControlBlock);
        if (sub != NULL && sub->pTargetThing != 0 && sub->targetSightState == 0) {
            return 1;
        }
    }
    return 0;
}

/* --- member 44: sithCogFunctionAI_AIConnectWpntsOneWay --- */

void sithCogFunctionAI_AIConnectWpntsOneWay(u32 unusedArg1,u32 evt_payload,u32 evt_rec_ptr)

{
  sithAIUtil_AIConnectWpnts(evt_rec_ptr,evt_payload,0);
  return;
}

/* --- member 45: sithCogFunctionAI_AISetWpntFlags --- */

void sithCogFunctionAI_AISetWpntFlags(u32 unusedArg1,u32 mask_bits,u32 rec_idx)

{
  sithAIUtil_AISetWpntFlags(rec_idx,mask_bits);
  return;
}

/* --- member 46: sithCogFunctionAI_AIClearWpntFlags --- */

void sithCogFunctionAI_AIClearWpntFlags(u32 unusedArg1,u32 mask_bits,u32 rec_idx)

{
  sithAIUtil_AIClearWpntFlags(rec_idx,mask_bits);
  return;
}

/* --- member 47: sithCogFunctionAI_AISetGoalThing --- */

void sithCogFunctionAI_AISetGoalThing(s32 unusedArg0, s32 targetPtrValue, void *thingPtr) {
    void *aiOwnerSlotPtr;

    if ((thingPtr != NULL) & (targetPtrValue != 0)) {
        aiOwnerSlotPtr = ((void *)((SithThing *)thingPtr)->pAIControl);
        if (aiOwnerSlotPtr != NULL) {
            ((SithAIControlBlock *)aiOwnerSlotPtr)->pGoalThing = targetPtrValue;
        }
    }
}

/* --- member 48: sithCogFunctionAI_AISpat --- */
/* @rodata_f32 0x447a0000=kRodata_toggle_ai_move_order_03_1000_f32 */

void sithCogFunctionAI_AISpat(SithCogMsgNode *srcCog, s32 moveArg1, f32 durationSec, SithThing *actor) {
    s32 queuedParams[16];
    if (actor != NULL && actor->puppetEntriesU.stop_key_s32 != 0) {
        SithAIControlBlock *sub = F5_PTR_LOAD(&actor->pAIControl, SithAIControlBlock);
        if (sub != NULL) {
            if (durationSec > 0.0f) {
                sithPuppet_RemoveAllTracks(actor);
                sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_RUN, 0, 0.0f);
                actor->puppet_mode_view.mode_code_u8_field_155 = 1;
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_RUNNING;
                queuedParams[3] = 0;
                queuedParams[1] = moveArg1;
                queuedParams[2] = actor->idx;
                queuedParams[0] = srcCog->cog_id;
                enqueue_delayed_record(4, queuedParams, (s32)(durationSec * 1000.0f));
                F5_PTR_LOAD(&actor->pAIControl, SithAIControlBlock)->modeU.mode_s |= SITHAI_MODE_DISABLED;
            } else {
                sub->modeU.mode_s &= ~SITHAI_MODE_DISABLED;
                actor->puppet_mode_view.mode_code_u8_field_155 = 0;
            }
        }
    }
}

/* --- member 49: sithCogFunctionAI_AIKnockout --- */
/* @rodata_f32 0x447a0000=kRodata_toggle_ai_move_order_3c_1000_f32 0x4f000000=kSithCogFunctionAI_Knockout_UintToFloatBias */


void sithCogFunctionAI_AIKnockout(void *srcActor, s32 moveArg1, f32 durationSec, SithThing *actorPtr) {
    s32 queuedParams[16];
    f32 delayMsFloat;
    s32 delayMs;
    void *pAttachedSub;
    if (actorPtr != NULL) {
        if ((actorPtr->puppetEntriesU.stop_key_s32 != 0) && (F5_PTR(void, actorPtr->pAIControl) != NULL)) {
            if (durationSec > 0.0f) {
                sithPuppet_RemoveAllTracks(actorPtr);
                actorPtr->flags2U.flags2_s |= (SITH_AF_INVULNERABLE | SITH_AF_IMMOBILE);
                sithPuppet_PlayForceMoveMode(actorPtr, SITHPUPPETSUBMODE_ACTIVATE, &sithAIMove_PuppetCallback, 0.0f);
                actorPtr->puppet_mode_view.mode_code_u8_field_155 = 1;
                actorPtr->moveStatusU.moveStatus = SITHPLAYERMOVE_KNOCKEDOUT;
                delayMsFloat = durationSec * 1000.0f;
                queuedParams[1] = moveArg1;
                queuedParams[3] = 0;
                queuedParams[0] = (s32) ((SithThing *)srcActor)->cogIdx;
                queuedParams[2] = (s32) actorPtr->idx;
                delayMs = (u32) delayMsFloat;
                enqueue_delayed_record(4, queuedParams, delayMs);
                pAttachedSub = F5_PTR(void, actorPtr->pAIControl);
                (((SithAIControlBlock *)pAttachedSub)->modeU.mode_s) |= SITHAI_MODE_DISABLED;
                actorPtr->finished_anim = SITH_COLLIDE_NONE;
            } else {
                sithPuppet_PlayForceMoveMode(actorPtr, SITHPUPPETSUBMODE_ACTIVATEHIGH, &sithAIMove_PuppetCallback, 0.0f);
                sithPuppet_StopMode(actorPtr, SITHPUPPETSUBMODE_ACTIVATE, 0.0f);
                sithPuppet_PlayForceMoveMode(actorPtr, SITHPUPPETSUBMODE_DRAWWEAPON, NULL, 0.0f);
            }
        }
    }
}