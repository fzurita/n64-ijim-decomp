/* MATCHING TIER-1 GROUP TU (85 fns): jonesCog_SaveCfgInventory + jonesCog_LoadCfgInventory + sithCogFunction_SetFog + sithCog_noop_callback_a + sithCog_noop_callback_b + sithCog_noop_callback_c + sithCog_noop_callback_d + sithCog_noop_callback_e + sithCog_noop_callback_f + sithCog_noop_callback_g + sithCog_noop_callback_h + sithCogFunction_GetSenderID + sithCogFunction_GetSourceRef + sithCogFunction_GetSourceType + sithCogFunction_GetSenderRef + sithCogFunction_GetSenderType + sithCogFunction_GetParam + sithCogFunction_ReturnEx + sithCogFunction_Reset + sithCogFunction_SendMessage + sithCogFunction_SendMessageEx + sithCogFunction_GetSelfCog + sithCogFunction_GetMasterCog + sithCogFunction_SetMasterCog + sithCogFunction_GetCogByIndex + sithCogFunction_Sleep + sithCogFunction_SetPulse + sithCogFunction_SetTimer + sithCogFunction_SetTimerEx + sithCogFunction_KillTimerEx + sithCogFunctionThing_SetThingPulse + sithCogFunction_Rand + sithCogFunction_RandBetween + sithCogFunction_Abs + sithCogFunction_Truncate + sithCogFunction_Round + sithCogFunction_BitTest + sithCogFunction_BitSet + sithCogFunction_BitClear + sithCogFunction_VectorSet + sithCogFunction_VectorAdd + sithCogFunction_VectorScale + sithCogFunction_RandVec + sithCogFunction_VectorTransformToOrient + sithCogFunction_VectorSub + sithCogFunction_VectorNorm + sithCogFunction_VectorRotate + sithCogFunction_VectorDot + sithCogFunction_VectorLen + sithCogFunction_VectorX + sithCogFunction_VectorY + sithCogFunction_VectorZ + sithCogFunction_VectorDist + sithCogFunction_MaterialAnim + sithCogFunction_SetMaterialCel + sithCogFunction_StopAnim + sithCogFunction_StopMaterialAnim + sithCogFunction_SurfaceAnim + sithCogFunctionThing_GetCameraFOV + sithCogFunction_GetCameraMode + sithCogFunction_SetCameraMode + sithCogFunctionThing_SetCameraFOV + sithCogFunctionThing_SetCameraLookInterp + sithCogFunctionThing_SetCameraPosInterp + sithCogFunctionThing_SetExtCamOffset + sithCogFunctionThing_SetExtCamOffsetToThing + sithCogFunction_SetCameraFocus + sithCogFunction_SetCameraSecondaryFocus + sithCogFunctionThing_SetExtCamLookOffsetToThing + sithCogFunctionThing_SetExtCamLookOffset + sithCogFunctionThing_RestoreExtCam + sithCogFunctionThing_SetCameraPosition + sithCogFunctionThing_SetCameraInterpSpeed + sithCogFunctionThing_ResetCameraFOV + sithCogFunction_SetPOVShake + jonesCog_StartCutsceneFunc + jonesCog_EndCutscene + jonesCog_EndLevelFunc + sithWeaponActor_noop_callback + sithCogFunction_StartFadeIn + sithCogFunction_StartFadeOut + sithCogFunction_GetLevelNum + sithCogFunction_LoadHolsterModel + sithCogFunction_SetHolsterModel + sithCogFunction_ResetHolsterModel
   union 0x4108c260..0x4108de60 (7168 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_gs_types.h"
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "sith_types.h"
#include "types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): jonesCog_SaveCfgInventory --- */

#ifdef PC_PORT
extern s16 sithInventory_GetInventory(s32 slot_idx);
#else
extern s32 sithInventory_GetInventory(s32 slot_idx);
#endif
extern u8 hud_config_dirty_flag;

extern EngineGameState g_engine_game_state;

#ifdef PC_PORT
extern s16 sithInventory_SetInventory(s32 arg0, s32 arg1, f32 arg2);
#else
extern s32 sithInventory_SetInventory(s32 arg0, s32 arg1, f32 arg2);
#endif
extern F5_PTR_CELL(s32) cur_actor_ptr;
extern void color_ramp_state_retarget(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4);
extern void obj_flag1_set_inverted(void *arg0, s32 arg1);
extern u32 world_ptr;
extern s32 sithCog_SendMessageEx();
extern u32 g_sithCog_pUiControlCog;
extern F5_PTR_CELL(s32) wp_ctx_ptr;
extern f32 gate_thresh_f;
extern void enqueue_delayed_record(s32 arg0, s32 *arg1, s32 arg2);
extern void free_delayed_record_to_pool(void *arg0);
extern s32 sithEvent_pFirstQueuedEvent;
extern s32 rand_next();
extern F5Vec3f global_vec3_scratch;
extern void math_scalar_util_5(void *a0, s32 a1, F5Vec3f *a2);
extern F5Vec3f def_plane_org_x;
extern f32 math_scalar_util_2(void *, void *);
extern int xform_euler_wrap_trio();
extern f32 vec3_length(void *);
extern void *sithAnimate_StartMaterialAnim(u16 arg0, f32 arg1, s32 arg2);
extern void *tex_inst_rec_ptr_by_entry_get(u32);
extern s32 anim_task_pause_frame_set(void *, s32);
extern s32 sithAnimate_FinishAnim();
extern s32 *sithAnimate_GetAnim();
extern void *sithAnimate_GetAnimByKey();
extern void *sithAnimate_StartSurfaceAnim(s32 arg0, f32 arg1, s32 arg2);
extern s32 player_ctrl_ptr;
extern SithCameraCtrlSlot camera_control_slot_table[];
extern void sithCamera_SetCurrentCamera();
extern void *sithAnimate_CameraZoom(f32 arg0, f32 arg1);
extern void sithCamera_SetExtCameraOffset();
extern void rot_matrix_to_euler_extract(s32 a0, f32 *a1);
extern void xform_euler_wrap_pair(f32 *a0, f32 *a1);
extern void sithCamera_SetCameraFocus();
extern void sithCamera_SetExtCameraLookOffset();
extern int sithCamera_RestoreExtCamera();
extern void sithCamera_SetCameraPosition();
extern s32 sithCamera_SetPOVShake(s32, s32, f32, f32);
extern s32 sithAI_StopAllAttackingAIs();
extern s32 sithCamera_EnsureCameraInitialized();
extern void sithThing_DestroyThing();
extern SithCogColorFlagEntry sithCamera_camInfo;
extern u8 sithCamera_bLetterboxActive;
extern u8 sithCamera_bCutsceneDisabled;
extern s32 sithCamera_EnterFirstPerson();
extern s32 arm_poll_timer(f32 arg0);
extern s32 hud_state_force_update();
extern f32 screen_fade_rate_f;
extern s32 mode_cell_ptr;
extern u32 slot_desc_res_ptr;
extern s32 sithWeapon_SetHolsterModel();
extern s32 sithWeapon_ResetHolsterModel();

#define CLAMP_READ(slot, lo, hi) \
    ((sithInventory_GetInventory(slot) < (lo)) ? (lo) : \
     ((sithInventory_GetInventory(slot) > (hi)) ? (hi) : sithInventory_GetInventory(slot)))

#define CLAMP_READ_LE(slot, lo, hi) \
    ((sithInventory_GetInventory(slot) <= 0) ? (lo) : \
     ((sithInventory_GetInventory(slot) > (hi)) ? (hi) : sithInventory_GetInventory(slot)))

void jonesCog_SaveCfgInventory(s32 unusedSender, s32 cfgField14Value) {
    s32 slot24Value = CLAMP_READ(0x24, 0, 0xFDE8);
    s32 slot26Value = CLAMP_READ(0x26, 0, 0xFA);
    s32 slot27Value = CLAMP_READ(0x27, 0, 0xFA);
    s32 slot30Value = CLAMP_READ(0x30, 0, 0xFA);
    s32 slot31Value = CLAMP_READ(0x31, 0, 0xFA);
    s32 slot2eValue = CLAMP_READ(0x2E, 0, 0xFA);
    s32 slot02Value = CLAMP_READ_LE(0x2, 1, 0xFA);
    s32 slot04Value = CLAMP_READ(0x4, 0, 0xFA);
    s32 slot05Value = CLAMP_READ(0x5, 0, 0xFA);
    s32 slot06Value = CLAMP_READ(0x6, 0, 0xFA);
    s32 slot08Value = CLAMP_READ(0x8, 0, 0xFA);
    s32 slot09Value = CLAMP_READ(0x9, 0, 0xFA);
    s32 slot0aValue = CLAMP_READ(0xA, 0, 0xFA);
    s32 slot0bValue = CLAMP_READ(0xB, 0, 0xFA);
    s32 slot0cValue = CLAMP_READ(0xC, 0, 0xFA);
    s32 dirty = 0;
    if (g_engine_game_state.cfg_bytes_u.raw_24[2] != slot26Value) dirty = 1;

    if (g_engine_game_state.cfg_bytes_u.raw_24[3] != slot27Value) dirty = 1;
    if (g_engine_game_state.cfg_bytes_u.raw_24[4] != slot30Value) dirty = 1;
    if (g_engine_game_state.cfg_bytes_u.raw_24[5] != slot31Value) dirty = 1;
    if (g_engine_game_state.cfg_bytes_u.raw_24[6] != slot2eValue) dirty = 1;
    if (g_engine_game_state.cfg_bytes_u.fields.cfg_points != slot24Value) dirty = 1;
    if (dirty || cfgField14Value != g_engine_game_state.cog_state_word) {
        g_engine_game_state.cog_state_word = cfgField14Value;
        g_engine_game_state.cfg_bytes_u.raw_24[2] = slot26Value;
        g_engine_game_state.cfg_bytes_u.raw_24[3] = slot27Value;
        g_engine_game_state.cfg_bytes_u.raw_24[4] = slot30Value;
        g_engine_game_state.cfg_bytes_u.raw_24[5] = slot31Value;
        g_engine_game_state.cfg_bytes_u.raw_24[6] = slot2eValue;
        g_engine_game_state.cfg_bytes_u.raw_24[7] = slot02Value;
        g_engine_game_state.cfg_bytes_u.raw_24[8] = slot04Value;
        g_engine_game_state.cfg_bytes_u.raw_24[9] = slot05Value;
        g_engine_game_state.cfg_bytes_u.raw_24[10] = slot06Value;
        g_engine_game_state.cfg_bytes_u.raw_24[11] = slot08Value;
        g_engine_game_state.cfg_bytes_u.raw_24[12] = slot09Value;
        g_engine_game_state.cfg_bytes_u.raw_24[13] = slot0aValue;
        g_engine_game_state.cfg_bytes_u.raw_24[14] = slot0bValue;
        g_engine_game_state.cfg_bytes_u.raw_24[15] = slot0cValue;
        g_engine_game_state.cfg_bytes_u.fields.cfg_points = slot24Value;
        hud_config_dirty_flag = 1;
    }
}

/* --- member 1: jonesCog_LoadCfgInventory --- */

void jonesCog_LoadCfgInventory(void) {
    s32 curActorThingHandle;

    curActorThingHandle = *F5_PTR_GET(cur_actor_ptr, s32);
    sithInventory_SetInventory(curActorThingHandle, 0x26, (f32) g_engine_game_state.cfg_bytes_u.raw_24[2]);
    sithInventory_SetInventory(curActorThingHandle, 0x27, (f32) g_engine_game_state.cfg_bytes_u.raw_24[3]);
    sithInventory_SetInventory(curActorThingHandle, 0x30, (f32) g_engine_game_state.cfg_bytes_u.raw_24[4]);
    sithInventory_SetInventory(curActorThingHandle, 0x31, (f32) g_engine_game_state.cfg_bytes_u.raw_24[5]);
    sithInventory_SetInventory(curActorThingHandle, 0x2E, (f32) g_engine_game_state.cfg_bytes_u.raw_24[6]);
    sithInventory_SetInventory(curActorThingHandle, 2, (f32) g_engine_game_state.cfg_bytes_u.raw_24[7]);
    sithInventory_SetInventory(curActorThingHandle, 4, (f32) g_engine_game_state.cfg_bytes_u.raw_24[8]);
    sithInventory_SetInventory(curActorThingHandle, 5, (f32) g_engine_game_state.cfg_bytes_u.raw_24[9]);
    sithInventory_SetInventory(curActorThingHandle, 6, (f32) g_engine_game_state.cfg_bytes_u.raw_24[10]);
    sithInventory_SetInventory(curActorThingHandle, 8, (f32) g_engine_game_state.cfg_bytes_u.raw_24[11]);
    sithInventory_SetInventory(curActorThingHandle, 9, (f32) g_engine_game_state.cfg_bytes_u.raw_24[12]);
    sithInventory_SetInventory(curActorThingHandle, 0xA, (f32) g_engine_game_state.cfg_bytes_u.raw_24[13]);
    sithInventory_SetInventory(curActorThingHandle, 0xB, (f32) g_engine_game_state.cfg_bytes_u.raw_24[14]);
    sithInventory_SetInventory(curActorThingHandle, 0xC, (f32) g_engine_game_state.cfg_bytes_u.raw_24[15]);
    sithInventory_SetInventory(curActorThingHandle, 0x24, (f32) g_engine_game_state.cfg_bytes_u.fields.cfg_points);
}

/* --- member 2: sithCogFunction_SetFog --- */
/* match_v104: prof=gcc295_fpfix_o2_r4k_asn64 */


static __inline__ u32 sithCogFunction_ClampColorChannel(f32 v) {
    if (v < 0.0f) {
        return 0;
    }
    if (v > 1.0f) {
        return 0xFF;
    }
    return (u32)(v * 255.0f);
}

void sithCogFunction_SetFog(s32 unusedArg0, f32 rampParam1F, f32 rampParam2F, f32 *pRgbFloats, u8 useRampFlag) {
    Local_col col;

    if (useRampFlag != 0) {
        col.r = sithCogFunction_ClampColorChannel(pRgbFloats[0]);
        col.g = sithCogFunction_ClampColorChannel(pRgbFloats[1]);
        col.b = sithCogFunction_ClampColorChannel(pRgbFloats[2]);

        color_ramp_state_retarget(F5_PTR(void, ((WorldCtx *)world_ptr)->color_ramp), &col, rampParam2F, rampParam1F, 3.0f);
        obj_flag1_set_inverted(F5_PTR(void, ((WorldCtx *)world_ptr)->color_ramp), 1);
        return;
    }
    obj_flag1_set_inverted(F5_PTR(void, ((WorldCtx *)world_ptr)->color_ramp), 0);
}

/* --- member 3: sithCog_noop_callback_a --- */

void sithCog_noop_callback_a(void) {

}

/* --- member 4: sithCog_noop_callback_b --- */

void sithCog_noop_callback_b(void) {

}

/* --- member 5: sithCog_noop_callback_c --- */

void sithCog_noop_callback_c(void) {

}

/* --- member 6: sithCog_noop_callback_d --- */

void sithCog_noop_callback_d(void) {

}

/* --- member 7: sithCog_noop_callback_e --- */

void sithCog_noop_callback_e(void) {

}

/* --- member 8: sithCog_noop_callback_f --- */

void sithCog_noop_callback_f(void) {

}

/* --- member 9: sithCog_noop_callback_g --- */

void sithCog_noop_callback_g(void) {

}

/* --- member 10: sithCog_noop_callback_h --- */

void sithCog_noop_callback_h(void) {

}

/* --- member 11: sithCogFunction_GetSenderID --- */

s8 sithCogFunction_GetSenderID(void *record_ptr) {
    return (((SithCogMsgNode *)record_ptr)->link_id);
}

/* --- member 12: sithCogFunction_GetSourceRef --- */

s16 sithCogFunction_GetSourceRef(void *record_ptr) {
    return (((SithCogMsgNode *)record_ptr)->source_id);
}
/* --- member 13: sithCogFunction_GetSourceType --- */

s8 sithCogFunction_GetSourceType(void *record_ptr) {
    return (((SithCogMsgNode *)record_ptr)->source_type);
}
/* --- member 14: sithCogFunction_GetSenderRef --- */

s16 sithCogFunction_GetSenderRef(void *record_ptr) {
    return (((SithCogMsgNode *)record_ptr)->sender_id);
}
/* --- member 15: sithCogFunction_GetSenderType --- */

s8 sithCogFunction_GetSenderType(void *record_ptr) {
    return (((SithCogMsgNode *)record_ptr)->sender_type);
}
/* --- member 16: sithCogFunction_GetParam --- */

s32 sithCogFunction_GetParam(SithCogMsgNode *msgNode, u32 entry_idx_u32)
{
  u32 idx_flag_then_scaled_base;
  SithCogMsgNode *slot;
  idx_flag_then_scaled_base = entry_idx_u32 < 4U;
  if (idx_flag_then_scaled_base)
  {
    slot = (SithCogMsgNode *)(idx_flag_then_scaled_base = (u32)msgNode + (entry_idx_u32 * 4));
    if (entry_idx_u32)
    {
      return slot->p0;
    }
    else
    {
      return slot->p0;
    }
  }
  return -0x270F;
}

/* --- member 17: sithCogFunction_ReturnEx --- */

void sithCogFunction_ReturnEx(void *record_ptr, s32 value_to_store_at_3c) {
    (((SithCogMsgNode *)record_ptr)->ret) = value_to_store_at_3c;
}

/* --- member 18: sithCogFunction_Reset --- */

void sithCogFunction_Reset(void *record_ptr) {
    ((SithCogMsgNode *)record_ptr)->msg_queue_depth = 0;
}

/* --- member 19: sithCogFunction_SendMessage --- */
typedef struct CogKind9Rec {
    u8 pad0[0x13];
    s8 sender_type;
    u8 pad14[2];
    s16 sender_id;
    u8 pad18[2];
    u16 source_id;
} CogKind9Rec;

void sithCogFunction_SendMessage(CogKind9Rec *rec, s32 evt_arg, void *target) {
    if (target != 0) {
        sithCog_SendMessageEx(target, evt_arg, 9, rec->source_id, rec->sender_type, rec->sender_id, 0, 0, 0, 0, 0);
    }
}

/* --- member 20: sithCogFunction_SendMessageEx --- */

s32 sithCogFunction_SendMessageEx(void *pThingFieldsSrc, s32 cogMsgArg1Word, s32 cogMsgArg2Word, s32 cogMsgArg3Word, s32 cogMsgArg4Word, s32 cogMsgCodeWord, s32 pCogMsgTarget) {
    s32 cogMsgResultIdOrMinus1;

    cogMsgResultIdOrMinus1 = -1;
    if (pCogMsgTarget != 0) {
        cogMsgResultIdOrMinus1 = sithCog_SendMessageEx(pCogMsgTarget, cogMsgCodeWord, 9, ((SithCogMsgNode *)pThingFieldsSrc)->cog_id, (s32) (s8) ((SithCogMsgNode *)pThingFieldsSrc)->sender_type, (s32) ((SithCogMsgNode *)pThingFieldsSrc)->sender_id, 0, cogMsgArg4Word, cogMsgArg3Word, cogMsgArg2Word, cogMsgArg1Word);
    }
    return cogMsgResultIdOrMinus1;
}
/* --- member 21: sithCogFunction_GetSelfCog --- */

u16 sithCogFunction_GetSelfCog(void *record_ptr) {
    return (((SithCogMsgNode *)record_ptr)->cog_id);
}

/* --- member 22: sithCogFunction_GetMasterCog --- */

u32 sithCogFunction_GetMasterCog(void) {
    s32 masterCogId;

    masterCogId = -1;
    if (g_sithCog_pUiControlCog != 0) {
        masterCogId = (((SithCogMsgNode *)g_sithCog_pUiControlCog)->cog_id);
    }
    return masterCogId;
}

/* --- member 23: sithCogFunction_SetMasterCog --- */

void sithCogFunction_SetMasterCog(s32 unusedArg0, s32 latched_rec_ptr_value) {
    g_sithCog_pUiControlCog = (u32)(latched_rec_ptr_value);
}

/* --- member 24: sithCogFunction_GetCogByIndex --- */


s16 sithCogFunction_GetCogByIndex(s32 unusedArg0, s32 indexWord) {
    return (indexWord < 0x1F) ? (F5_PTR_LOAD(F5_PTR_LOAD((&wp_ctx_ptr), F5_PTR_CELL(WpInner)), WpInner))->count_s16[indexWord] : -1;
}
/* --- member 25: sithCogFunction_Sleep --- */
void sithCogFunction_Sleep(void *timerRecPtrWord, f32 deadlineSecFloat) {
    f32 clampedSec;

    clampedSec = deadlineSecFloat;
    if (clampedSec <= 0.0f) {
        clampedSec = 0.1f;
    }
    ((ThingTimerRec *)timerRecPtrWord)->mode_5 = 2;
    ((ThingTimerRec *)timerRecPtrWord)->value_8 = (u32) (gate_thresh_f + (clampedSec * 1000.0f));
}

/* --- member 26: sithCogFunction_SetPulse --- */
void sithCogFunction_SetPulse(void *timerRecPtr, f32 durationSecFloat) {
    u32 durationMs;
    if (durationSecFloat > 0.0f) {
        (*(u8 *)(timerRecPtr)) |= 4;
        durationMs = (u32)(durationSecFloat * 1000.0f);
        ((ThingTimerRec *)timerRecPtr)->pulse_duration = durationMs;
        ((ThingTimerRec *)timerRecPtr)->pulse_deadline = (u32)(gate_thresh_f + (f32)(f64)durationMs);
        return;
    }
    (*(u8 *)(timerRecPtr)) &= 0xFB;
}

/* --- member 27: sithCogFunction_SetTimer --- */
void sithCogFunction_SetTimer(void *timerObjPtr, f32 deadlineSecondsFloat) {
    if (deadlineSecondsFloat > 0.0f) {
        (*(u8 *)(timerObjPtr)) |= 8;
        ((ThingTimerRec *)timerObjPtr)->fade_deadline = (u32) (gate_thresh_f + (deadlineSecondsFloat * 1000.0f));
        return;
    }
    (*(u8 *)(timerObjPtr)) &= 0xF7;
}

/* --- member 28: sithCogFunction_SetTimerEx --- */
typedef union DelayedMsgBuf_t4 {
    s32 words[16];
    u8 bytes[64];
} DelayedMsgBuf_t4;

void sithCogFunction_SetTimerEx(void *ctxPtrWord, s32 recordField3Word, s32 recordField2Word, s32 recordField1Word, f32 delaySecFloat) {
    DelayedMsgBuf_t4 rec;
    s32 delayMsecWord;
    rec.words[3] = recordField3Word;
    rec.words[2] = recordField2Word;
    rec.words[1] = recordField1Word;
    rec.words[0] = (s32)(((SithCogMsgNode *)ctxPtrWord)->cog_id);
    delayMsecWord = (s32)(delaySecFloat * 1000.0f);
    if (delayMsecWord >= 0) {
        enqueue_delayed_record(4, rec.words, delayMsecWord);
    }
}

/* --- member 29: sithCogFunction_KillTimerEx --- */

void sithCogFunction_KillTimerEx(SithCogMsgNode *keyRecord, s32 purgeKeyArg) {
    SithDelayedEventRec *nextEvent;
    SithDelayedEventRec *curEvent;
    SithDelayedEventRec *prevEvent;

    if (purgeKeyArg > 0) {
        curEvent = F5_PTR(SithDelayedEventRec, sithEvent_pFirstQueuedEvent);
        prevEvent = NULL;
        if (curEvent != NULL) {
            do {
                nextEvent = F5_PTR(SithDelayedEventRec, curEvent->next);
                if ((curEvent->event_type == 4) && (curEvent->cog_id == keyRecord->cog_id) && (curEvent->timer_id == purgeKeyArg)) {
                    if (prevEvent != NULL) {
                        prevEvent->next = (u32)nextEvent;
                    } else {
                        sithEvent_pFirstQueuedEvent = (s32)nextEvent;
                    }
                    free_delayed_record_to_pool(curEvent);
                    curEvent = prevEvent;
                }
                prevEvent = curEvent;
                curEvent = nextEvent;
            } while (curEvent != NULL);
        }
    }
}

/* --- member 30: sithCogFunctionThing_SetThingPulse --- */


void sithCogFunctionThing_SetThingPulse(s32 unusedArg0, f32 timerSecArg, SithTimerDeadlineRec *timerRecPtrArg)
{
  f32 timerMsecFVal;
  f32 clampedSec;
  u32 durationMs;
  if (timerRecPtrArg != 0)
  {
    clampedSec = ((timerSecArg < 0.0f) ? ((-timerSecArg) > 0.00001f) : (timerSecArg > 0.00001f)) ? timerSecArg : 0.0f;
    if (clampedSec > 0.0f)
    {
      timerMsecFVal = clampedSec * 1000.0f;
      durationMs = (u32) timerMsecFVal;
      timerRecPtrArg->deadline_msec_s32 = (s32) (gate_thresh_f + ((f32) ((f64) durationMs)));
      timerRecPtrArg->timer_flags_s32 = (s32) (timerRecPtrArg->timer_flags_s32 | 0x40000);
    }
    else
    {
      timerRecPtrArg->deadline_msec_s32 = 0;
      timerRecPtrArg->timer_flags_s32 = (s32) (timerRecPtrArg->timer_flags_s32 & 0xFFFBFFFF);
    }
  }
}
/* --- member 31: sithCogFunction_Rand --- */

float sithCogFunction_Rand(void)

{
  int raw_ticks;
  
  raw_ticks = rand_next();
  return (float)raw_ticks * (3.05100002e-05f);
}

/* --- member 32: sithCogFunction_RandBetween --- */

s32 sithCogFunction_RandBetween(s32 unusedSender, s32 randRangeMax, s32 randRangeMin)
{
  s32 randSpanAdjustValue;
  s32 *pRandRangeMaxPtr;
  pRandRangeMaxPtr = &randRangeMax;
  ;
  if ((*pRandRangeMaxPtr) >= randRangeMin)
  {
    randSpanAdjustValue = 1;
    return (rand_next() % ((s32) ((*pRandRangeMaxPtr) - (randRangeMin - randSpanAdjustValue)))) + randRangeMin;
  }
  if (*pRandRangeMaxPtr)
  {
    randSpanAdjustValue = randRangeMin;
    return randSpanAdjustValue;
  }
  else
  {
    randSpanAdjustValue = randRangeMin;
    return randSpanAdjustValue;
  }
}

/* --- member 33: sithCogFunction_Abs --- */

f32 sithCogFunction_Abs(s32 unusedArg0, f32 float_value) {
    return fabsf(float_value);
}

/* --- member 34: sithCogFunction_Truncate --- */

f32 sithCogFunction_Truncate(s32 unusedArg0, f32 inputFloatVal) {
    if (!(inputFloatVal >= 0.0f)) {
        return (f32) -(s32) -inputFloatVal;
    }
    return (f32) (s32) inputFloatVal;
}

/* --- member 35: sithCogFunction_Round --- */

f32 sithCogFunction_Round(s32 unusedArg0, f32 inputFloatValue) {
    f32 truncatedFloatValue;
    s32 floorInt;

    if (inputFloatValue < 0.0f) {
        floorInt = (s32) (inputFloatValue - 1.0f);
    } else {
        floorInt = (s32) inputFloatValue;
    }
    truncatedFloatValue = (f32) floorInt;
    if ((inputFloatValue - truncatedFloatValue) < 0.5f) {
        return truncatedFloatValue;
    }
    return truncatedFloatValue + 1.0f;
}

/* --- member 36: sithCogFunction_BitTest --- */

s32 sithCogFunction_BitTest(s32 unusedArg0, s32 mask_bits, s32 tested_bits) {
    return (tested_bits & mask_bits) != 0;
}

/* --- member 37: sithCogFunction_BitSet --- */

s32 sithCogFunction_BitSet(s32 unusedArg0, s32 bits_to_or_a, s32 bits_to_or_b) {
    return bits_to_or_b | bits_to_or_a;
}

/* --- member 38: sithCogFunction_BitClear --- */

s32 sithCogFunction_BitClear(s32 unusedArg0, s32 mask_bits_to_clear, s32 base_bits) {
    return base_bits & ~mask_bits_to_clear;
}

/* --- member 39: sithCogFunction_VectorSet --- */

f32 *sithCogFunction_VectorSet(s32 unusedArg0, s32 value_at_offset8, s32 value_at_offset4, s32 value_at_offset0) {
    (*(s32 *)(((s32 *)(&global_vec3_scratch)))) = value_at_offset0;
    (*(s32 *)&((F5Vec3f *)&global_vec3_scratch)->y) = value_at_offset4;
    (*(s32 *)&((F5Vec3f *)&global_vec3_scratch)->z) = value_at_offset8;
    return &global_vec3_scratch.x;
}

/* --- member 40: sithCogFunction_VectorAdd --- */

f32 *sithCogFunction_VectorAdd(s32 unusedArg0, void *firstVecPtr, void *secondVecPtr) {
    global_vec3_scratch.x = (((F5Vec3f *)firstVecPtr)->x) + (((F5Vec3f *)secondVecPtr)->x);
    global_vec3_scratch.y = (f32) ((((F5Vec3f *)firstVecPtr)->y) + (((F5Vec3f *)secondVecPtr)->y));
    global_vec3_scratch.z = (f32) ((((F5Vec3f *)firstVecPtr)->z) + (((F5Vec3f *)secondVecPtr)->z));
    return &global_vec3_scratch.x;
}

/* --- member 41: sithCogFunction_VectorScale --- */
f32 *sithCogFunction_VectorScale(s32 unusedArg0, f32 scaleFloat, f32 *srcVecPtr) {
    global_vec3_scratch.x = srcVecPtr[0] * scaleFloat;
    global_vec3_scratch.y = srcVecPtr[1] * scaleFloat;
    global_vec3_scratch.z = srcVecPtr[2] * scaleFloat;
    return &global_vec3_scratch.x;
}

/* --- member 42: sithCogFunction_RandVec --- */
f32 *sithCogFunction_RandVec(void) {
    global_vec3_scratch.x = (f32) rand_next() * 0.00003051f;
    global_vec3_scratch.y = (f32) rand_next() * 0.00003051f;
    global_vec3_scratch.z = (f32) rand_next() * 0.00003051f;
    return &global_vec3_scratch.x;
}

/* --- member 43: sithCogFunction_VectorTransformToOrient --- */


F5Vec3f *sithCogFunction_VectorTransformToOrient(s32 unusedSender, s32 pSrcVecAddr, u8 *pThingBody) {
    F5Vec3f *ret;
    if (pThingBody != NULL) {
        math_scalar_util_5(pThingBody + 0x40, pSrcVecAddr, &global_vec3_scratch);
        ret = &global_vec3_scratch;
    } else {
        ret = &def_plane_org_x;
    }
    return ret;
}

/* --- member 44: sithCogFunction_VectorSub --- */

f32 *sithCogFunction_VectorSub(s32 unusedArg0, void *subtrahendVecPtr, void *minuendVecPtr) {
    global_vec3_scratch.x = (((F5Vec3f *)minuendVecPtr)->x) - (((F5Vec3f *)subtrahendVecPtr)->x);
    global_vec3_scratch.y = (f32) ((((F5Vec3f *)minuendVecPtr)->y) - (((F5Vec3f *)subtrahendVecPtr)->y));
    global_vec3_scratch.z = (f32) ((((F5Vec3f *)minuendVecPtr)->z) - (((F5Vec3f *)subtrahendVecPtr)->z));
    return &global_vec3_scratch.x;
}

/* --- member 45: sithCogFunction_VectorNorm --- */

u8 * sithCogFunction_VectorNorm(s32 unusedArg0, void *srcVec)

{
  (void)unusedArg0;
  math_scalar_util_2(((int *)(&global_vec3_scratch)), srcVec);
  return ((int *)(&global_vec3_scratch));
}

/* --- member 46: sithCogFunction_VectorRotate --- */

u8 * sithCogFunction_VectorRotate(u32 unusedSender,u32 operand_b,u32 operand_a)

{
  xform_euler_wrap_trio(((int *)(&global_vec3_scratch)),operand_a,operand_b);
  return ((int *)(&global_vec3_scratch));
}

/* --- member 47: sithCogFunction_VectorDot --- */

f32 sithCogFunction_VectorDot(s32 unusedArg0, void *vecAPtr, void *vecBPtr) {
    return ((*(f32 *)(vecBPtr)) * (*(f32 *)(vecAPtr))) + ((((F5Vec3f *)vecBPtr)->y) * (((F5Vec3f *)vecAPtr)->y)) + ((((F5Vec3f *)vecBPtr)->z) * (((F5Vec3f *)vecAPtr)->z));
}

/* --- member 48: sithCogFunction_VectorLen --- */

f32 sithCogFunction_VectorLen(u32 unusedArg1,u32 forwarded_arg)

{
  return vec3_length((void *)forwarded_arg);
}

/* --- member 49: sithCogFunction_VectorX --- */

f32 sithCogFunction_VectorX(s32 unusedArg0, f32 *vec3_ptr) {
    return *vec3_ptr;
}

/* --- member 50: sithCogFunction_VectorY --- */

f32 sithCogFunction_VectorY(s32 unusedArg0, void *vec3_ptr) {
    return (((F5Vec3f *)vec3_ptr)->y);
}

/* --- member 51: sithCogFunction_VectorZ --- */

f32 sithCogFunction_VectorZ(s32 unusedArg0, void *vec3_ptr) {
    return (((F5Vec3f *)vec3_ptr)->z);
}

/* --- member 52: sithCogFunction_VectorDist --- */


f32 sithCogFunction_VectorDist(s32 unusedArg0, F5Vec3f *firstVec3Ptr, F5Vec3f *secondVec3Ptr) {
    f32 dx = secondVec3Ptr->x - firstVec3Ptr->x;
    f32 dy = secondVec3Ptr->y - firstVec3Ptr->y;
    f32 dz = secondVec3Ptr->z - firstVec3Ptr->z;
    return sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}

/* --- member 53: sithCogFunction_MaterialAnim --- */
s32 sithCogFunction_MaterialAnim(s32 unusedSender, s32 animFlags, f32 animRateRawFloat, s32 animEntryIdxRaw) {
    f32 animRateFloat;
    s32 *pAnimSlotResult;
    s32 animResultIdOrMinus1;
    u32 animEntryIdxMasked;

    animRateFloat = animRateRawFloat;
    animEntryIdxMasked = animEntryIdxRaw & 0xFFFF;
    if (animEntryIdxMasked >= (u16) (F5_PTR(u16, *F5_PTR_GET(wp_ctx_ptr, s32))[0xB])) {
        return -1;
    }
    if (animRateFloat <= 0.0f) {
        animRateFloat = 15.0f;
    }
    pAnimSlotResult = sithAnimate_StartMaterialAnim(animEntryIdxMasked, animRateFloat, animFlags);
    animResultIdOrMinus1 = -1;
    if (pAnimSlotResult != NULL) {
        animResultIdOrMinus1 = *pAnimSlotResult;
    }
    return animResultIdOrMinus1;
}

/* --- member 54: sithCogFunction_SetMaterialCel --- */


s32 sithCogFunction_SetMaterialCel(s32 unusedSender, s32 animPauseFrameValue, u16 animEntryIdxRaw) {
    u32 animEntryIdx;
    void *pAnimEntryRec;
    s32 entryInRangeFlag;

    animEntryIdx = animEntryIdxRaw;
    entryInRangeFlag = animEntryIdx < ((u16)((F5_PTR(u16, *F5_PTR_GET(wp_ctx_ptr, s32))[0xB])));
    if (entryInRangeFlag & (((u32)(~animPauseFrameValue)) >> 0x1F)) {
        pAnimEntryRec = tex_inst_rec_ptr_by_entry_get(animEntryIdx);
        if (((((InstRec *)pAnimEntryRec)->anim_idx)) != 0xFF) {
            return anim_task_pause_frame_set(pAnimEntryRec, animPauseFrameValue);
        }
    }
    return -1;
}

/* --- member 55: sithCogFunction_StopAnim --- */

void sithCogFunction_StopAnim(u32 unusedSender,u32 record_match_key)

{
  int lookup_result;
  
  lookup_result = sithAnimate_GetAnim(record_match_key);
  if (lookup_result != 0) {
    sithAnimate_FinishAnim(lookup_result);
  }
  return;
}

/* --- member 56: sithCogFunction_StopMaterialAnim --- */

void sithCogFunction_StopMaterialAnim(u32 unusedSender,u16 record_match_key)

{
  int lookup_result;
  
  lookup_result = sithAnimate_GetAnimByKey(record_match_key);
  if (lookup_result != 0) {
    sithAnimate_FinishAnim(lookup_result);
  }
  return;
}

/* --- member 57: sithCogFunction_SurfaceAnim --- */

s32 sithCogFunction_SurfaceAnim(s32 unusedSender, s32 animFlags, f32 animRateRawFloat, s32 pSurfaceThing) {
    f32 animRateFloat;
    s32 *pAnimSlotResult;

    animRateFloat = animRateRawFloat;
    if (pSurfaceThing != 0) {
        if (animRateFloat <= 0.0f) {
            animRateFloat = 15.0f;
        }
        pAnimSlotResult = sithAnimate_StartSurfaceAnim(pSurfaceThing, animRateFloat, animFlags);
        if (pAnimSlotResult != NULL) {
            return *pAnimSlotResult;
        }
    }
    return -1;
}

/* --- member 58: sithCogFunctionThing_GetCameraFOV --- */

f32 sithCogFunctionThing_GetCameraFOV(void) {
    return F5_PTR(SithPlayerControlBlock, player_ctrl_ptr)->fovDeg;
}

/* --- member 59: sithCogFunction_GetCameraMode --- */


s32 sithCogFunction_GetCameraMode(void) {
    s32 idx;
    s32 ret;
    if ((F5_PTR_LOAD((&player_ctrl_ptr), SithCameraCtrlSlot)) != NULL) {
        idx = (s32)((F5_PTR_LOAD((&player_ctrl_ptr), SithCameraCtrlSlot)) - camera_control_slot_table);
        ret = idx;
        if (idx < 8) {
            return ret;
        }
    }
    return -1;
}

/* --- member 60: sithCogFunction_SetCameraMode --- */

void sithCogFunction_SetCameraMode(u32 unusedSender, u32 slot_idx, u32 fwd_a, u32 fwd_b)
{
  if (slot_idx < 8) {
    sithCamera_SetCurrentCamera(&camera_control_slot_table[slot_idx], slot_idx, fwd_a, fwd_b);
  }
}

/* --- member 61: sithCogFunctionThing_SetCameraFOV --- */

void sithCogFunctionThing_SetCameraFOV(s32 unusedSender, f32 durationSec, u8 instantFlag, f32 fovValue)
{
  s32 durationNonPositive;
  int bInstantFovSet;
  int instantFlagIsZero;
  int zeroSentinel;
  durationNonPositive = 1;
  zeroSentinel = 0;
  instantFlagIsZero = !(instantFlag & 0xFF);
  if (!(durationSec <= 0.0f))
  {
    durationNonPositive = 0;
  }
  bInstantFovSet = (instantFlagIsZero | durationNonPositive) != zeroSentinel;
  if (bInstantFovSet)
  {
    F5_PTR(SithPlayerControlBlock, player_ctrl_ptr)->fovDeg = fovValue;
    return;
  }
  sithAnimate_CameraZoom(fovValue, durationSec);
}

/* --- member 62: sithCogFunctionThing_SetCameraLookInterp --- */

void sithCogFunctionThing_SetCameraLookInterp(s32 unusedArg0, s32 newByteB9ValWord, u32 playerIdxWord) {
    void *playerCtrlRecordPtr;

    if (playerIdxWord < 8U) {
        playerCtrlRecordPtr = (s32 *)&camera_control_slot_table[playerIdxWord];
        if (newByteB9ValWord != ((SithCameraCtrlSlot *)playerCtrlRecordPtr)->b_look_interp) {
            ((SithCameraCtrlSlot *)playerCtrlRecordPtr)->cur_target_id = -1;
        }
        ((SithCameraCtrlSlot *)playerCtrlRecordPtr)->b_look_interp = newByteB9ValWord;
    }
}

/* --- member 63: sithCogFunctionThing_SetCameraPosInterp --- */

void sithCogFunctionThing_SetCameraPosInterp(s32 unusedArg0, s32 newByteB8ValWord, u32 playerIdxWord) {
    void *playerCtrlRecordPtr;

    if (playerIdxWord < 8U) {
        playerCtrlRecordPtr = (s32 *)&camera_control_slot_table[playerIdxWord];
        if (newByteB8ValWord != ((SithCameraCtrlSlot *)playerCtrlRecordPtr)->b_pos_interp) {
            (((SithCameraCtrlSlot *)playerCtrlRecordPtr)->pos_interp_state) = -1;
        }
        ((SithCameraCtrlSlot *)playerCtrlRecordPtr)->b_pos_interp = newByteB8ValWord;
    }
}
/* --- member 64: sithCogFunctionThing_SetExtCamOffset --- */

void sithCogFunctionThing_SetExtCamOffset(u32 cb_ctx,u32 cb_arg)

{
  sithCamera_SetExtCameraOffset(cb_arg);
  return;
}

/* --- member 65: sithCogFunctionThing_SetExtCamOffsetToThing --- */

void sithCogFunctionThing_SetExtCamOffsetToThing(s32 unusedSender, void *pTargetThing) {
    f32 cameraOffsetFromTargetFloats[16];
    f32 curActorEulerScratchFloats[15];
    void *pCurActorThing = F5_PTR_LOAD((F5_PTR_LOAD((&cur_actor_ptr), void)), void);
    if ((pTargetThing != NULL) && (pCurActorThing != NULL)) {
        cameraOffsetFromTargetFloats[0] = ((SithThing *)pTargetThing)->pos.x - ((SithThing *)pCurActorThing)->pos.x;
        cameraOffsetFromTargetFloats[1] = ((SithThing *)pTargetThing)->pos.y - ((SithThing *)pCurActorThing)->pos.y;
        cameraOffsetFromTargetFloats[2] = ((SithThing *)pTargetThing)->pos.z - ((SithThing *)pCurActorThing)->pos.z;
        rot_matrix_to_euler_extract((s32)&((SithThing *)pCurActorThing)->orient, curActorEulerScratchFloats);
        curActorEulerScratchFloats[0] = 0.0f;
        curActorEulerScratchFloats[2] = 0.0f;
        curActorEulerScratchFloats[1] = -curActorEulerScratchFloats[1];
        xform_euler_wrap_pair(cameraOffsetFromTargetFloats, curActorEulerScratchFloats);
        sithCamera_SetExtCameraOffset(cameraOffsetFromTargetFloats);
    }
}

/* --- member 66: sithCogFunction_SetCameraFocus --- */

void sithCogFunction_SetCameraFocus(s32 unusedArg0, s32 linkedThingPtrWord, s32 cameraSlotIndex) {
    SithThing *linkedThing;
    SithPlayerControlBlock *cameraSlot;

    if (((u32)cameraSlotIndex < 8U) & (linkedThingPtrWord != 0)) {
        cameraSlot = (SithPlayerControlBlock *)&camera_control_slot_table[cameraSlotIndex];
        if (cameraSlotIndex == 2) {
            if (cameraSlot->bPosInterp != 0) {
                linkedThing = F5_PTR_LOAD(&cameraSlot->pPrimaryFocusThing, SithThing);
                if (linkedThing != NULL) {
                    cameraSlot->pos.x = linkedThing->pos.x;
                    cameraSlot->pos.y = linkedThing->pos.y;
                    cameraSlot->pos.z = linkedThing->pos.z;
                    cameraSlot->posInterpState = 0;
                }
            }
        }
        sithCamera_SetCameraFocus((s32)cameraSlot, linkedThingPtrWord, 0);
    }
}
/* --- member 67: sithCogFunction_SetCameraSecondaryFocus --- */

void sithCogFunction_SetCameraSecondaryFocus(u32 unusedSender, int target, u32 slot_idx)
{
  if (slot_idx < 8 && target != 0) {
    sithCamera_SetCameraFocus(&camera_control_slot_table[slot_idx], 0, target);
  }
}

/* --- member 68: sithCogFunctionThing_SetExtCamLookOffsetToThing --- */

void sithCogFunctionThing_SetExtCamLookOffsetToThing(s32 unusedArg0, void *lookTargetThingPtr) {
    f32 lookDeltaVec[16];
    f32 eulerAngleVec[15];
    if (lookTargetThingPtr != NULL) {
        void *curActorPtr = F5_PTR_LOAD((F5_PTR_LOAD((&cur_actor_ptr), void)), void);
        lookDeltaVec[0] = ((SithThing *)lookTargetThingPtr)->pos.x - ((SithThing *)curActorPtr)->pos.x;
        lookDeltaVec[1] = ((SithThing *)lookTargetThingPtr)->pos.y - ((SithThing *)curActorPtr)->pos.y;
        lookDeltaVec[2] = ((SithThing *)lookTargetThingPtr)->pos.z - ((SithThing *)curActorPtr)->pos.z;
        rot_matrix_to_euler_extract((s32)&((SithThing *)curActorPtr)->orient, eulerAngleVec);
        eulerAngleVec[0] = 0.0f;
        eulerAngleVec[2] = 0.0f;
        eulerAngleVec[1] = -eulerAngleVec[1];
        xform_euler_wrap_pair(lookDeltaVec, eulerAngleVec);
        sithCamera_SetExtCameraLookOffset(lookDeltaVec);
    }
}

/* --- member 69: sithCogFunctionThing_SetExtCamLookOffset --- */

void sithCogFunctionThing_SetExtCamLookOffset(u32 cb_ctx,u32 cb_arg)

{
  sithCamera_SetExtCameraLookOffset(cb_arg);
  return;
}

/* --- member 70: sithCogFunctionThing_RestoreExtCam --- */

void sithCogFunctionThing_RestoreExtCam(void)

{
  sithCamera_RestoreExtCamera();
  return;
}

/* --- member 71: sithCogFunctionThing_SetCameraPosition --- */

void sithCogFunctionThing_SetCameraPosition(u32 unusedSender, u32 val, u32 slot_idx)
{
  if (slot_idx < 8) {
    sithCamera_SetCameraPosition(&camera_control_slot_table[slot_idx], val);
  }
}

/* --- member 72: sithCogFunctionThing_SetCameraInterpSpeed --- */


void sithCogFunctionThing_SetCameraInterpSpeed(s32 unusedArg0, f32 slotFloatVal, u32 slotIndexWord) {
    if (slotIndexWord < 8U) {
        camera_control_slot_table[slotIndexWord].slot_float_val = slotFloatVal;
    }
}
/* --- member 73: sithCogFunctionThing_ResetCameraFOV --- */

void sithCogFunctionThing_ResetCameraFOV(s32 unusedSender, f32 zoomDurationSec, u8 instantFlagByte) {
    if (((instantFlagByte == 0) | (zoomDurationSec <= 0.0f))) {
        F5_PTR(SithPlayerControlBlock, player_ctrl_ptr)->fovDeg = 90.0f;
        return;
    }
    sithAnimate_CameraZoom(90.0f, zoomDurationSec);
}

/* --- member 74: sithCogFunction_SetPOVShake --- */

void sithCogFunction_SetPOVShake(s32 unusedSender, f32 fwd_fourth, f32 fwd_third, s32 fwd_second, s32 fwd_first) {
    sithCamera_SetPOVShake(fwd_first, fwd_second, fwd_third, fwd_fourth);
}

/* --- member 75: jonesCog_StartCutsceneFunc --- */

void jonesCog_StartCutsceneFunc(void)
{
  SithThing *actor;
  s32 loop_idx;

  actor = F5_PTR(SithThing, *F5_PTR_GET(cur_actor_ptr, s32));
  sithCamera_camInfo.flags_s32 = sithCamera_camInfo.flags_s32 | 1;
  if ((actor != NULL) &&
     (actor->flags2U.flags2 |= 8,
     actor->pCog != 0)) {
    sithCog_SendMessageEx(actor->pCog, 0x1d, 3, actor->idx, 0, 0, 0, 0, 0, 0, 0);
  }
  loop_idx = 0;
  actor = F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things);
  if (-1 < ((WorldCtx *)world_ptr)->thing_high) {
    do {
      if ((actor->type == 3) && ((((SithWeaponParams *)&actor->flags2U)->damageClassU.damageClass_u & 0x8000000) == 0))
      {
        sithThing_DestroyThing(actor);
      }
      loop_idx = loop_idx + 1;
      actor++;
    } while (loop_idx <= ((WorldCtx *)world_ptr)->thing_high);
  }
  sithCamera_bCutsceneDisabled = 1;
  sithCamera_bLetterboxActive = 1;
  sithAI_StopAllAttackingAIs();
  sithCamera_EnsureCameraInitialized();
}
/* --- member 76: jonesCog_EndCutscene --- */

void jonesCog_EndCutscene(void)
{
  SithThing *cur_actor;

  cur_actor = F5_PTR(SithThing, *F5_PTR_GET(cur_actor_ptr, s32));
  if ((cur_actor != NULL) &&
     (cur_actor->flags2U.flags2 &= 0xfffffff7,
     cur_actor->pCog != 0)) {
    sithCog_SendMessageEx(cur_actor->pCog, 0x1e, 3, cur_actor->idx, 0, 0, 0, 0, 0, 0, 0);
  }
  sithCamera_bCutsceneDisabled = 0;
  sithCamera_bLetterboxActive = 0;
  sithCamera_camInfo.flags_s32 = sithCamera_camInfo.flags_s32 & 0xfffffffe;
  sithCamera_EnterFirstPerson();
}
/* --- member 77: jonesCog_EndLevelFunc --- */

void jonesCog_EndLevelFunc(void) {
    if (g_engine_game_state.mode_advance_flag == 0) {
        g_engine_game_state.mode_advance_flag = 1U;
        hud_state_force_update(g_sithCog_pUiControlCog, 1);
        arm_poll_timer(3.5f);
    }
}

/* --- member 78: sithWeaponActor_noop_callback --- */

void sithWeaponActor_noop_callback(void) {

}

/* --- member 79: sithCogFunction_StartFadeIn --- */

void sithCogFunction_StartFadeIn(s32 unusedArg0, f32 durationFloat) {
    f32 clampedDuration;

    clampedDuration = durationFloat;
    if (clampedDuration < 0.01f) {
        clampedDuration = 0.01f;
    }
    screen_fade_rate_f = 1.0f / clampedDuration;
}

/* --- member 80: sithCogFunction_StartFadeOut --- */

void sithCogFunction_StartFadeOut(s32 unusedArg0, f32 durationFloat) {
    f32 clampedDuration;

    clampedDuration = durationFloat;
    if (clampedDuration < 0.01f) {
        clampedDuration = 0.01f;
    }
    screen_fade_rate_f = (-1.0f) / clampedDuration;
}

/* --- member 81: sithCogFunction_GetLevelNum --- */

s32 sithCogFunction_GetLevelNum(void) {
    return mode_cell_ptr;
}

/* --- member 82: sithCogFunction_LoadHolsterModel --- */

s32 sithCogFunction_LoadHolsterModel(s32 unusedArg0, s32 slotDescValueWord, s32 slotDescIndexWord) {
    if (((u32)slotDescIndexWord < 0x80U) && ((u32)slotDescValueWord < ((WorldCtx *)world_ptr)->mesh_idx_count)) {
        ((SlotDescRec *)slot_desc_res_ptr)[slotDescIndexWord].holster_mesh_idx = (s16)slotDescValueWord;
    }
    return slotDescValueWord;
}

/* --- member 83: sithCogFunction_SetHolsterModel --- */

void sithCogFunction_SetHolsterModel(u32 unusedSender, u32 forward_arg, u32 slot_idx, s32 target_ptr)
{
  if (((target_ptr != 0 && slot_idx != 0) && (slot_idx < 0x19)) &&
     (((SlotDescRec *)slot_desc_res_ptr)[slot_idx].holster_mesh_idx != -1)) {
    sithWeapon_SetHolsterModel(target_ptr, slot_idx, forward_arg);
  }
}

/* --- member 84: sithCogFunction_ResetHolsterModel --- */

void sithCogFunction_ResetHolsterModel(u32 unusedSender,u32 slot_sel,int enable)

{
  if ((enable != 0 && slot_sel != 0) && (slot_sel < 4)) {
    sithWeapon_ResetHolsterModel(enable,slot_sel);
  }
  return;
}
