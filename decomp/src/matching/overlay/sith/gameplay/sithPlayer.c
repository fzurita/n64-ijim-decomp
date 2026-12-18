/* MATCHING TIER-1 GROUP TU (10 fns): sithPlayer_Update + sithPlayer_Initialize + sithPlayer_PlacePlayers + sithPlayer_SetLocalPlayer + sithPlayer_HidePlayer + sithPlayer_ShowPlayer + sithPlayer_KillPlayer + sithPlayer_PlayerKilledAction + sithPlayer_IMPStartFiring + sithPlayer_IMPEndFiring
   union 0x410585d0..0x41058d74 (1956 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "sith_world_types.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): sithPlayer_Update --- */
/* @rodata_f32 0x3e19999a=kRodata_sithPlayer_Update_0p15_f32 0x3f800000=kRodata_sithPlayer_Update_one_f32 0x41000000=kSithPlayer_Update_CooldownRate 0x41200000=kRodata_sithPlayer_Update_10_f32 0x42700000=kRodata_sithPlayer_Update_60_f32 0x43200000=kRodata_sithPlayer_Update_160_f32 0x43340000=kSithPlayer_Update_TempLimitDegA,kSithPlayer_Update_TempLimitDegB,kRodata_sithPlayer_Update_180_f32 0x437f0000=kSithPlayer_Update_Alpha255Scale 0x4f000000=kRodata_sithPlayer_Update_two31_f32 */


extern u8 sithPlayer_bDyingResetPending;
extern f32 dt_accum_f;
extern f32 frame_dt;
extern f32 sithCamera_focusFadeAlpha;
extern s32 sithPlayer_pendingActionState;
extern u8 g_engine_game_state;
extern f32 player_damage_ramp_floats[];
extern f32 float_ramp_f;
extern s8 sithPlayer_bSplashBubblePending;
extern u32 sithTime_curFrame;

extern void sithWeapon_UpdateActorWeaponState(SithThing *);
extern void sithPlayer_KillPlayer();
extern void sithThing_DamageThing(SithThing *, SithThing *, f32, s32);
extern s32 rand_next(void);
extern void sithFX_CreateBubble(SithThing *);
extern s32 sithInventory_GetCurrentWeapon(SithThing *);
extern void track_idx_stream_acquire_gate(u32, f32);
extern u8 sithPlayerActions_IsPlayerInvisible(void);
extern void update_swim_bubble_stream(SithThing *);

extern void *heap_alloc();
extern s32 mem_zero_dcache();
extern s32 slot_state_tbl_ptr;
extern s32 cur_actor_ptr;
extern u32 actor_rec_ptr_arr[];
extern F5_PTR_CELL(F5_PTR_CELL(WpInner)) wp_ctx_ptr;
extern u32 world_ptr;
extern u8 sithPlayer_numPlayers;
#ifdef PC_PORT
extern s8 sithPuppet_PlayMode(void *, s32, s32, f32);
#else
extern s32 sithPuppet_PlayMode(void *, s32, s32, f32);
#endif
extern u8 sithPlayer_curActorSlotIdx;
extern void sithActor_KillActor();
extern s32 sithActor_SetHeadPYR();
extern s32 sithCog_ThingSendMessageEx();
extern void sithThing_DetachAttachedThings();
extern void sithWeapon_DeactivateCurrentWeapon();
extern void sithSoundMixer_FadeVolumeThing(s32 arg0, u16 arg1, f32 arg2, f32 arg3);
extern f32 def_plane_org_x;
extern void sithPhysics_ResetThingMovement(void *);

void sithPlayer_Update(F5_PTR_CELL(SithThing) *ppPlayer) {
    s32 impAppliedFlag = 0;
    SithThing *s = F5_PTR_LOAD(ppPlayer, SithThing);
    f32 v;

    if (sithPlayer_bDyingResetPending != 0) {
        dt_accum_f -= frame_dt;
    } else {
        dt_accum_f += frame_dt;
    }
    {
        f32 *p = &dt_accum_f;
        f32 v = *p;
        if (v < 0.15f) {
            v = 0.15f;
        } else if (v > 1.0f) {
            v = 1.0f;
        }
        *p = v;
    }
    s->alpha = (u8)(u32)(sithCamera_focusFadeAlpha * dt_accum_f * 255.0f);
    sithWeapon_UpdateActorWeaponState(s);
    if (s->attachFlags == 0 && !(s->flags2U.flags2 & 0x400000) && s->state_5 == 1 && F5_PTR(u16, s->inSector.pInSector) != NULL && (*F5_PTR(u16, s->inSector.pInSector) & 0x40)) {
        s->flags2U.flags2 |= 0x400000;
    }
    if ((s->flags2U.flags2 & 0x400000) && !(s->flagsU.flags & 0x200)) {
        s->flagsU.flags |= 0x200;
        sithPlayer_KillPlayer(s);
    }
    if (sithPlayer_pendingActionState != -1) {
        switch (sithPlayer_pendingActionState) {
        case SITHWEAPON_IMP1:
        case SITHWEAPON_IMP4: {
            f32 f = float_ramp_f + player_damage_ramp_floats[g_engine_game_state] * 160.0f;
            impAppliedFlag = 1;
            sithPlayer_pendingActionState = -1;
            float_ramp_f = f;
            if (f > 180.0f) {
                float_ramp_f = 180.0f;
                sithThing_DamageThing(s, s, 2.0f * (f - 180.0f) * player_damage_ramp_floats[g_engine_game_state], 0x10000000);
            }
            break;
        }
        case SITHWEAPON_IMP2:
        case SITHWEAPON_IMP3:
        case SITHWEAPON_IMP5: {
            f32 f = float_ramp_f + frame_dt * player_damage_ramp_floats[g_engine_game_state] * 10.0f;
            impAppliedFlag = 1;
            float_ramp_f = f;
            if (f >= 180.0f) {
                float_ramp_f = 180.0f;
                sithThing_DamageThing(s, s, frame_dt * 60.0f * player_damage_ramp_floats[g_engine_game_state], 0x10000000);
            }
            break;
        }
        }
    }
    if (*F5_PTR(u16, s->inSector.pInSector) & 0x100) {
        f32 f = float_ramp_f + frame_dt * player_damage_ramp_floats[g_engine_game_state];
        float_ramp_f = f;
        if (f >= 180.0f) {
            float_ramp_f = 180.0f;
            sithThing_DamageThing(s, s, frame_dt * 180.0f * player_damage_ramp_floats[g_engine_game_state], 0x10000000);
        }
    } else if (float_ramp_f != 0.0f && !(s->flagsU.flags & 0x202) && sithPlayer_bSplashBubblePending != 0 && impAppliedFlag == 0) {
        f32 f = float_ramp_f - frame_dt * 8.0f;
        float_ramp_f = f;
        if (f < 0.0f) {
            float_ramp_f = 0.0f;
        }
    }
#ifdef PC_PORT
    if ((*F5_PTR(u16, s->inSector.pInSector) & 2) && s->moveStatusU.moveStatus == 0xC && !(s->flags3U.flags3 & 0x100000) && !(sithTime_curFrame & (pc_physics_fps_mode() >= 60 ? 7 : 3)) && (rand_next() & 1)) {
#else
    if ((*F5_PTR(u16, s->inSector.pInSector) & 2) && s->moveStatusU.moveStatus == 0xC && !(s->flags3U.flags3 & 0x100000) && !(sithTime_curFrame & 3) && (rand_next() & 1)) {
#endif
        sithFX_CreateBubble(s);
    }
#ifdef PC_PORT
    if ((u32)(sithInventory_GetCurrentWeapon(s) - 0xE) < 5U && !(sithTime_curFrame & (pc_physics_fps_mode() >= 60 ? 0x1F : 0xF))) {
#else
    if ((u32)(sithInventory_GetCurrentWeapon(s) - 0xE) < 5U && !(sithTime_curFrame & 0xF)) {
#endif
        track_idx_stream_acquire_gate(0, 1.0f);
    }
    if (((s32)s->pUserBlock) != 0 && sithPlayerActions_IsPlayerInvisible() != 0) {
        update_swim_bubble_stream(s);
    }
}

/* --- member 1: sithPlayer_Initialize --- */

void sithPlayer_Initialize(void)

{
  sithPlayer_pendingActionState = 0xffffffff;
  cur_actor_ptr = 0;
  float_ramp_f = 0;
  sithPlayer_bSplashBubblePending = 1;
  slot_state_tbl_ptr = heap_alloc(0x208,0);
  mem_zero_dcache(slot_state_tbl_ptr,0x208);
  mem_zero_dcache(&actor_rec_ptr_arr[0],0x60);
  return;
}

/* --- member 2: sithPlayer_PlacePlayers --- */


void sithPlayer_PlacePlayers(void)
{
  F5_PTR_CELL(ActorSlot) *out = (F5_PTR_CELL(ActorSlot) *)actor_rec_ptr_arr;
  ActorSlot *p = F5_PTR(ActorSlot, ((WorldCtx *)world_ptr)->things);
  s32 n = 0;
  s32 i;
  for (i = 0; i < (F5_PTR_LOAD(F5_PTR_GET(wp_ctx_ptr, F5_PTR_CELL(WpInner)), WpInner))->thing_count; i++, p++)
  {
    if (p->kind == 0xA)
    {
      F5_PTR_STORE(out++, ActorSlot, p);
      n++;
      p->flags |= 0x80000;
    }
  }
  sithPlayer_numPlayers = n;
}
/* --- member 3: sithPlayer_SetLocalPlayer --- */

void sithPlayer_SetLocalPlayer(s32 actorSlotIndex) {
    F5_PTR_CELL(u32) *p;
    u32 *a;

    p = (F5_PTR_CELL(u32) *)&actor_rec_ptr_arr[actorSlotIndex];
    a = F5_PTR_LOAD(p, u32);
    sithPlayer_curActorSlotIdx = (u8)actorSlotIndex;
    F5_PTR_STORE((&cur_actor_ptr), F5_PTR_CELL(u32), p);
    *a &= 0xFFF7FFFF;
    sithPuppet_PlayMode(a, 1, 0, 0);
}

/* --- member 4: sithPlayer_HidePlayer --- */
void sithPlayer_HidePlayer(s32 actor_index) {
    *(u32 *)actor_rec_ptr_arr[actor_index] |= 0x80000;
}

/* --- member 5: sithPlayer_ShowPlayer --- */

void sithPlayer_ShowPlayer(int slot_idx)
{
  *F5_PTR_LOAD(((u8 *)&actor_rec_ptr_arr[0] + (slot_idx * 4)), u32) = (*(F5_PTR_LOAD(((u8 *)&actor_rec_ptr_arr[0] + (slot_idx * 4)), u32))) & 0xfff7ffff;
  return;
}

/* --- member 6: sithPlayer_KillPlayer --- */

void sithPlayer_KillPlayer(s32 pPlayerThingAddr) {
    SithThing *pPlayerThing = F5_PTR(SithThing, pPlayerThingAddr);
    if (!(pPlayerThing->flagsU.flags_s & 0x400) || (sithCog_ThingSendMessageEx(pPlayerThingAddr, pPlayerThingAddr, 0xC, 0, 0, 0, 0), ((pPlayerThing->flagsU.flags_s & 2) == 0))) {
        sithSoundMixer_FadeVolumeThing(pPlayerThingAddr, 0U, 0.0f, 0.02f);
        sithThing_DetachAttachedThings(pPlayerThingAddr);
        sithActor_SetHeadPYR(pPlayerThingAddr, ((s32)&def_plane_org_x));
        pPlayerThing->flags3U.flags3_s = (s32) ((pPlayerThing->flags3U.flags3_s | 0x11) & ~0x900);
        sithActor_KillActor(pPlayerThingAddr, 0, 0x40);
        sithWeapon_DeactivateCurrentWeapon(pPlayerThingAddr);
    }
}

/* --- member 7: sithPlayer_PlayerKilledAction --- */
void sithPlayer_PlayerKilledAction(void *pThing) {
    u32 flags = (((SithThing *)pThing)->flags3U.flags3 | 0x11) & ~0x900;
    ((SithThing *)pThing)->flags3U.flags3 = flags;
    ((SithThing *)pThing)->flagsU.flags |= 0x200;
    if (!(flags & 0x5000000)) {
        sithPhysics_ResetThingMovement(pThing);
    } else {
        ((SithThing *)pThing)->physThrustX = ((SithThing *)pThing)->physThrustY = ((SithThing *)pThing)->physThrustZ = ((SithThing *)pThing)->physRotThrust.x = ((SithThing *)pThing)->physRotThrust.y = ((SithThing *)pThing)->physRotThrust.z = 0.0f;
    }
    sithWeapon_DeactivateCurrentWeapon(pThing);
    sithPlayer_bDyingResetPending = 0;
}

/* --- member 8: sithPlayer_IMPStartFiring --- */

void sithPlayer_IMPStartFiring(u32 store_val)

{
  sithPlayer_pendingActionState = store_val;
  return;
}

/* --- member 9: sithPlayer_IMPEndFiring --- */

void sithPlayer_IMPEndFiring(int cmp_val)

{
  if (cmp_val == sithPlayer_pendingActionState) {
    sithPlayer_pendingActionState = -1;
  }
  return;
}
