/* MATCHING TIER-1 GROUP TU (14 fns): sithCogFunction_CopyPlayerHolsters + sithCogFunctionPlayer_GetLocalPlayerThing + sithPlayerActions_IsInvisible + sithCogFunctionPlayer_MakeMeStop + sithCogFunctionPlayer_IsAming + sithCogFunctionPlayer_IMPStartFiring + sithCogFunctionPlayer_IMPEndFiring + sithCogFunctionPlayer_IsInvisible + sithPlayerActions_StartInvisibility + sithPlayerActions_EndInvisibility + sithCogFunctionPlayer_JewelFlyingStatus + sithCogFunctionPlayer_StartJewelFlying + sithPlayerActions_SetElectricWhip + sithCogFunctionPlayer_SetPauseOverlayAnim
   union 0x4108fad0..0x4108ff0c (1084 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_ui_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithCogFunction_CopyPlayerHolsters --- */

extern s32 sithModel_GetMeshIndex(SithThing *, u32);
extern void sithThing_AddSwapEntry(SithThing *, s32, s32, s32);
extern void sithThing_ResetSwapList(SithThing *);
extern u32 world_ptr;

extern F5_PTR_CELL(s32) cur_actor_ptr;
extern u8 sithCamera_bCutsceneDisabled;
extern s32 sithPhysics_ResetThingMovement(void *);
extern s32 sithPlayerActions_Crawl2Stand(void *);
extern s32 sithWeapon_IsAiming();
extern int sithPlayer_IMPStartFiring();
extern int sithPlayer_IMPEndFiring();
extern F5_RET_ABI(u8, int) sithPlayerActions_IsPlayerInvisible(void);
extern u8 sithPlayer_bDyingResetPending;
extern void sithPlayerActions_EnableJewelFlying();
extern s32 sithPlayerActions_DisableJewelFlying();
extern int sithPlayerActions_StartJewelFlying();
extern u8 sithPlayer_bSplashBubblePending;
extern s32 tex_inst_rec_ptr_by_entry_get();
extern s32 anim_task_pause_frame_set();

void sithCogFunction_CopyPlayerHolsters(s32 unusedArg0, SithThing *targetThing, SithThing *templateThing) {
    if (templateThing != NULL && templateThing->type == 0xA && targetThing != NULL) {
        s32 renderType = templateThing->aux90U.aux90 & 7;
        if (renderType == 1 && (targetThing->aux90U.aux90 & 7) == renderType) {
            SithTemplateSwapSlot *slotListPtr;
            if (F5_PTR(void, targetThing->swapEntries) != NULL) {
                sithThing_ResetSwapList(targetThing);
            }
            slotListPtr = F5_PTR(SithTemplateSwapSlot, templateThing->swapEntries);
            if (slotListPtr != NULL) {
                u16 *entryTable = F5_PTR(u16, templateThing->aux88U.aux88p);
                s32 i;
                for (i = 0; i < (*entryTable & 0x3F); i++) {
                    if (slotListPtr[i].entry_id_masked_s16 != -1) {
                        s32 entryIdxMasked = (u16)slotListPtr[i].entry_id_masked_s16 & 0x7FFF;
                        s32 slotIndex = sithModel_GetMeshIndex(targetThing, entryTable[0x13 + i * 0xB] & 0x1F);
                        if (slotIndex != -1) {
                            SithSwapTableMgrView *worldMgrPtr = F5_PTR(SithSwapTableMgrView, ((WorldCtx *)world_ptr)->mesh_mgr);
                            sithThing_AddSwapEntry(
                                targetThing,
                                slotIndex,
                                worldMgrPtr->swap_offset_s32 + *(u16 *)(entryIdxMasked * 2 + F5_PTR(u8, worldMgrPtr->swap_table_ptr_s32)),
                                ~slotListPtr[i].entry_code_s8);
                        }
                    }
                }
            }
        }
    }
}

/* --- member 1: sithCogFunctionPlayer_GetLocalPlayerThing --- */

s32 sithCogFunctionPlayer_GetLocalPlayerThing(void) {
    return (s32) -((*F5_PTR_GET(cur_actor_ptr, s32) - (s32)((WorldCtx *)world_ptr)->things) * 0x10204081) >> 2;
}

/* --- member 2: sithPlayerActions_IsInvisible --- */

s32 sithPlayerActions_IsInvisible(void) {
    return sithCamera_bCutsceneDisabled != 0;
}

/* --- member 3: sithCogFunctionPlayer_MakeMeStop --- */


s32 sithCogFunctionPlayer_MakeMeStop(s8 *pMoveStatusStampRec) {
    void *pCurActorThing = F5_PTR_LOAD(F5_PTR_LOAD((&cur_actor_ptr), F5_PTR_CELL(void)), void);
    if (pCurActorThing == 0) {
        return -1;
    }
    if (((SithThing *)pCurActorThing)->flags3U.flags3_s & SITH_PF_VEHICLE_MASK) {
        return -1;
    }
    switch (((SithThing *)pCurActorThing)->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_HANGING:
        case SITHPLAYERMOVE_CLIMBIDLE:
        case SITHPLAYERMOVE_SWIMIDLE:
        case SITHPLAYERMOVE_JEEP_IMPACT:
        case SITHPLAYERMOVE_CLIMBING_UP:
        case SITHPLAYERMOVE_CLIMBING_DOWN:
        case SITHPLAYERMOVE_CLIMBING_LEFT:
        case SITHPLAYERMOVE_CLIMBING_RIGHT:
            return -1;
        case SITHPLAYERMOVE_CRAWL_STILL:
        case SITHPLAYERMOVE_CRAWL_MOVING:
        case SITHPLAYERMOVE_CRAWL_BACK:
            sithPlayerActions_Crawl2Stand(pCurActorThing);
            break;
        case SITHPLAYERMOVE_STILL:
        case SITHPLAYERMOVE_WALKING:
        case SITHPLAYERMOVE_RUNNING:
            sithPhysics_ResetThingMovement(pCurActorThing);
            ((SithThing *)pCurActorThing)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            break;
    }
    ((SithThing *)pCurActorThing)->flags2U.flags2_s |= SITH_AF_CONTROLSDISABLED;
    ((SithCogWaitRecord *)pMoveStatusStampRec)->wait_mode = 0xC;
    return 0;
}

/* --- member 4: sithCogFunctionPlayer_IsAming --- */

s32 sithCogFunctionPlayer_IsAming(s32 unusedSender, void *pThing) {
    u8 thingTypeByte;

    if ((pThing == NULL) || (thingTypeByte = (((SithThing *)pThing)->type), (((thingTypeByte != 2) & (thingTypeByte != 0xA)) != 0))) {
        return 0;
    }
    return sithWeapon_IsAiming(pThing);
}

/* --- member 5: sithCogFunctionPlayer_IMPStartFiring --- */

void sithCogFunctionPlayer_IMPStartFiring(u32 cb_ctx,u32 cb_arg)

{
  sithPlayer_IMPStartFiring(cb_arg);
  return;
}

/* --- member 6: sithCogFunctionPlayer_IMPEndFiring --- */

void sithCogFunctionPlayer_IMPEndFiring(u32 cb_ctx,u32 cb_arg)

{
  sithPlayer_IMPEndFiring(cb_arg);
  return;
}

/* --- member 7: sithCogFunctionPlayer_IsInvisible --- */

int sithCogFunctionPlayer_IsInvisible(void)

{
  int poll_result;
  
  poll_result = sithPlayerActions_IsPlayerInvisible();
  return poll_result != 0;
}

/* --- member 8: sithPlayerActions_StartInvisibility --- */

void sithPlayerActions_StartInvisibility(void) {
    void *curActorPtrVal;

    sithPlayer_bDyingResetPending = 1;
    curActorPtrVal = (void *)*F5_PTR_GET(cur_actor_ptr, u32);
    (((SithThing *)curActorPtrVal)->flags2U.flags2_s) = (s32) ((((SithThing *)curActorPtrVal)->flags2U.flags2_s) | SITH_AF_INVISIBLE);
}

/* --- member 9: sithPlayerActions_EndInvisibility --- */

void sithPlayerActions_EndInvisibility(void) {
    void *curActorPtrVal;

    curActorPtrVal = (void *)*F5_PTR_GET(cur_actor_ptr, u32);
    sithPlayer_bDyingResetPending = 0;
    (((SithThing *)curActorPtrVal)->flags2U.flags2_s) = (s32) ((((SithThing *)curActorPtrVal)->flags2U.flags2_s) & ~SITH_AF_INVISIBLE);
}

/* --- member 10: sithCogFunctionPlayer_JewelFlyingStatus --- */

void sithCogFunctionPlayer_JewelFlyingStatus(s32 unusedSender, s32 pFlyTargetThing, u8 flyFlagByte) {
    u8 curMoveStatusByte;
    void *pCurActor;

    if (flyFlagByte & 0xFF) {
        sithPlayerActions_EnableJewelFlying(pFlyTargetThing);
        return;
    }
    pCurActor = (void *)*F5_PTR_GET(cur_actor_ptr, u32);
    curMoveStatusByte = (((SithThing *)pCurActor)->moveStatusU.moveStatus);
    if (curMoveStatusByte != 0x57) {
        sithPlayerActions_DisableJewelFlying((s32) pCurActor, (s32) curMoveStatusByte);
    }
}

/* --- member 11: sithCogFunctionPlayer_StartJewelFlying --- */

s32 sithCogFunctionPlayer_StartJewelFlying(void)

{
  return sithPlayerActions_StartJewelFlying();
}

/* --- member 12: sithPlayerActions_SetElectricWhip --- */

void sithPlayerActions_SetElectricWhip(s32 unusedArg0, s8 accum_w_value_s8) {
    sithPlayer_bSplashBubblePending = accum_w_value_s8;
}

/* --- member 13: sithCogFunctionPlayer_SetPauseOverlayAnim --- */

void sithCogFunctionPlayer_SetPauseOverlayAnim(s32 unusedSender, u16 animEntryIdx, u8 animPauseFlagByte) {
    s32 pauseFlagMaskedByte;
    void *pCurActorThing;

    pauseFlagMaskedByte = animPauseFlagByte & 0xFF;
    pCurActorThing = (void *)*F5_PTR_GET(cur_actor_ptr, u32);
    if (pauseFlagMaskedByte != 0) {
        (((SithThing *)pCurActorThing)->flags2U.flags2_s) = (s32) ((((SithThing *)pCurActorThing)->flags2U.flags2_s) | SITH_AF_ELECTRICWHIP);
    } else {
        (((SithThing *)pCurActorThing)->flags2U.flags2_s) = (s32) ((((SithThing *)pCurActorThing)->flags2U.flags2_s) & ~SITH_AF_ELECTRICWHIP);
    }
    anim_task_pause_frame_set(tex_inst_rec_ptr_by_entry_get(animEntryIdx & 0xFFFF), pauseFlagMaskedByte != 0);
}
