/* MATCHING TIER-1 GROUP TU (25 fns): sithPuppet_UpdatePuppet + sithPuppet_PlayFidgetMode + sithPuppet_UpdateThingMoveTracks + sithPuppet_UpdateThingMove + sithPuppet_PlayMode + sithPuppet_PlayForceMoveMode + sithPuppet_PlayKey + sithPuppet_StopForceMove + sithPuppet_DefaultCallback + sithPuppet_SynchMode + sithPuppet_New + sithPuppet_RemoveAllTracks + sithPuppet_Free + sithPuppet_StopKey + sithPuppet_StopFridgetTrack + sithPuppet_StopFridgetTrackTail + write_puppet_state_mode_byte_and_frame_short_from_value + sithPuppet_SetArmedMode + sithPuppet_ClearMode + sithPuppet_StopMode + sithPuppet_PlayIdleMode + sithPuppet_IsModeOnTrack + sithPuppet_IsAnyModeOnTrack + sithPuppet_GetModeTrack + sithPuppet_GetThingLocalVelocityAxis
   union 0x41066500..0x410699f8 (13560 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "sith_world_types.h"
#include "f5_ovl_types.h"
#include "types.h"

/* --- member 0 (head): sithPuppet_UpdatePuppet --- */


extern void sithPuppet_UpdateThingMoveTracks();
extern void sithPuppet_PlayFidgetMode();
extern s32 anim_channel_block_tick(void *arg0);
extern void puppet_advance_tracks_and_build_joint_matrices();
extern f32 vec3_normalize();
extern f32 sithCollision_MoveThing(void *, void *, f32, s32);
extern void sithWhip_ClimbDismountPuppetCallback(SithThing *arg0, s32 arg1, s32 arg2);
extern void sithPuppet_StopForceMove(u8 *attach_rec, u8 branch_flag);

extern s32 rand_next(void);
extern void sithPuppet_PlayIdleMode();
extern s8 sithPuppet_PlayMode(SithThing *pActor, s32 modeIdWord, s32 eventArgWord, f32 fadeTimeFloat);
extern void anim_entry_tick_flags_pushpull_climb_markers(AnimSys *arg0, s32 arg1, f32 arg2);
extern f32 sithAIMove_UpdateAIMove(void *arg0);
extern f32 sithPuppet_UpdateThingMove();
extern f32 frame_dt;
extern f32 sithPuppet_climbAnimFrameRate;
extern s32 g_sithPuppet_playerMoveAnimGainIdx;
extern f32 vec3_length(SithVec3Padded *v);
extern s32 input_held_buttons(s32 pad);
extern void mat3_transform_vec();
extern void sithAIMove_GetAIMoveModes(SithThing *arg0, f32 arg1, u32 arg2, s32 *arg3, s32 *arg4);
extern s32 sithAIMove_AIGetMoveState(SithAIControlBlock *arg0);
extern s32 sithPuppet_PlayForceMoveMode(SithThing *pActor, s32 eventSlotIdWord, s32 keyIdWord, f32 playScaleF);
extern s32 sithPuppet_StopKey(s32 puppetAddrValue, s32 trackIdx, f32 fadeTimeSec);
extern void sithPuppet_SetArmedMode();
extern s32 sithPuppet_StopMode(SithThing *thing, u32 mode, f32 fade_sec);
extern f32 sithPuppet_GetThingLocalVelocityAxis(SithThing *pThing, s32 *pAxis, f32 *pVelX, f32 *pVelY, f32 *pVelZ);
extern void sithFX_CreateWaterRipple();
extern s32 g_sith_puppet_strafe_right_anim;
extern s32 sithPuppet_pWalkAnim;
extern s32 sithPuppet_pJogAnim;
extern s32 sithPuppet_pStrafeLeftAnim;
extern f32 sithPhysics_curMoveSpeed;
extern s32 sithPuppet_pRunAnim;
extern s32 sithTime_curFrame;
extern void anim_slot_timed_progress_advance(void *, s32, f32);
extern u32 world_ptr;
extern f32 slot_scale_stage_cell;
extern u32 world_row_u16_scaled_address();
extern s32 sithPuppet_PlayKey(SithPuppetCommitPoolB *pPuppet, SithWpNorm *pTrack, s32 lowPriority, s32 highPriority, s32 keyFlags, void *pfCallback);
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern void puppet_slot_key_reset(SithPuppetCommitPoolB *, s32);
extern s32 rdPuppet_AddTrack(SithPuppetCommitPoolB *, SithWpNorm *, s32, s32);
extern void sithPuppet_DefaultCallback();
extern SithWpNorm *puppet_track_record_ptr_by_key(s32);
extern void anim_slot_instant_flag_set(SithPuppetCommitPoolB *, s32);
extern u32 sithPlayerActions_pCurClimbSurface;
extern u8 sithCamera_bCutsceneDisabled;
extern void math_scalar_util_5(void *, void *, void *);
extern void anim_channel_reverse_start(void *, s32, f32);
extern void sithPhysics_FindFloor(void *, s32);
extern void sithPhysics_ResetThingMovement();
extern f32 sithPlayerActions_SearchForCollision(void *, void *, void *, void *, void *);
extern void sithPlayerActions_ActorGrabLedge(void *, f32, void *, s32, void *);
extern void sithPlayerControls_SnapToClimbSurfacePlane(s32, s32);
extern void sithWhip_SetActorWhipClimbIdle(void *);
extern void sithWhip_FinishWhipClimbDismount(void *);
extern void sithInventory_SetSwimmingInventory(void *, u8);
extern void sithThing_SetPos(void *, void *);
extern void sithAIMove_SetGoalReached(SithAIControlBlock *arg0);
extern s32 sithAIUtil_AIFire(SithAIControlBlock *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, u32 arg6, s32 arg7);
extern void sithCamera_RestoreExtCamera(void);
extern s32 sithCog_SendMessageEx(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10);
extern u32 sithCog_ThingSendMessageEx(SithThing *arg0, u32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
extern f32 sithCollision_CheckDistance(SithThing *arg0, SithVec3Padded *arg1);
extern void sithPlayerActions_ClimbMove(SithThing *arg0, f32 arg1, s32 arg2);
extern void sithPlayerActions_UnmountWall(SithThing *arg0);
extern void sithPlayerActions_Jump(SithThing *arg0);
extern void sithPlayerActions_Crawl(SithThing *arg0);
extern void sithPlayerActions_JumpForward(SithThing *arg0);
extern s32 sithSoundClass_PlayModeFirst(SithThing *arg0, u32 arg1);
extern s32 sithSoundClass_PlayModeRandom(SithThing *arg0, u32 arg1);
extern SithSoundAttachSlot *sithInventory_GetType(s32 slot_idx);
extern u8 sithPuppet_bPlayerLeapForward;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u32 sithPuppet_GetModeTrack();
extern void anim_channel_entry_done();
extern void *heap_alloc();
extern void mem_zero_dcache();
extern s32 heap_free();

void sithPuppet_UpdatePuppet(SithThing *pThing) {
    SithVec3Padded jointDeltaVec;
    s16 prev;
    s32 val;
    SithPlayerControlBlock *p;
    f32 *dst;

    if (pThing->state_5 == SITH_MT_PHYSICS && !(pThing->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING | SITH_TF_DISABLED))) {
        u8 thingType;
        sithPuppet_UpdateThingMoveTracks(pThing);
        thingType = pThing->type;
        if (thingType == 0xA && pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_STILL) {
            sithPuppet_PlayFidgetMode(pThing);
        }
    }

    prev = F5_PTR(SithPuppetSubSlot, pThing->pSubE0)->scaled_address_s16;
    val = anim_channel_block_tick(F5_PTR(void, pThing->puppetEntriesU.pool7850_array));
    if (F5_PTR(SithPuppetSubSlot, pThing->pSubE0)->scaled_address_s16 != prev) {
        val = anim_channel_block_tick(F5_PTR(void, pThing->puppetEntriesU.pool7850_array));
    }

    if (((F5_PTR_CELL(SithPlayerControlBlock) *)pThing->render_group) == 0) {
        return;
    }

    p = F5_PTR_LOAD(pThing->render_group, SithPlayerControlBlock);
    dst = p->orient.r0;
    if (pThing->state_5 == SITH_MT_PATH) {
        if (val != 0) {
            f32 z = 0.0f;
            pThing->orient.dvec.z = z;
            pThing->orient.dvec.y = z;
            pThing->orient.dvec.x = z;
            pThing->aux90U.aux90 &= ~0x40;
            puppet_advance_tracks_and_build_joint_matrices(((u8 *)&pThing->aux88U.aux88), ((u8 *)&pThing->orient));
            pThing->aux90U.aux90 |= 0x40;
            jointDeltaVec.x = p->orient.r0[0] + pThing->physDragCoeffs[0];
            jointDeltaVec.y = dst[1] + pThing->physDragCoeffs[1];
            jointDeltaVec.z = dst[2] + pThing->physDragCoeffs[2];
            jointDeltaVec.x -= pThing->pos.x;
            jointDeltaVec.y -= pThing->pos.y;
            jointDeltaVec.z -= pThing->pos.z;
            if (jointDeltaVec.x != z || jointDeltaVec.y != z || jointDeltaVec.z != z) {
                f32 len = vec3_normalize(&jointDeltaVec);
                sithCollision_MoveThing(pThing, &jointDeltaVec, len, 0);
            }
            dst[0] = pThing->pos.x;
            dst[1] = pThing->pos.y;
            dst[2] = pThing->pos.z;
        } else {
            pThing->aux90U.aux90 &= ~0x40;
        }
    }

    if (pThing->flags_u8 != 0) {
        f32 z = 0.0f;
        f32 len;
        f32 ret;
        s32 handled;

        pThing->orient.dvec.z = z;
        pThing->orient.dvec.y = z;
        pThing->orient.dvec.x = z;
        pThing->aux90U.aux90 &= ~0x40;
        puppet_advance_tracks_and_build_joint_matrices(((u8 *)&pThing->aux88U.aux88), ((u8 *)&pThing->orient));
        pThing->aux90U.aux90 |= 0x40;
        jointDeltaVec.x = dst[0] + pThing->forceMoveStartPos.x;
        jointDeltaVec.y = dst[1] + pThing->forceMoveStartPos.y;
        jointDeltaVec.z = dst[2] + pThing->forceMoveStartPos.z;
        jointDeltaVec.x -= pThing->pos.x;
        jointDeltaVec.y -= pThing->pos.y;
        jointDeltaVec.z -= pThing->pos.z;
        pThing->physVelX = jointDeltaVec.x;
        pThing->physVelY = jointDeltaVec.y;
        pThing->physVelZ = jointDeltaVec.z;
        len = vec3_normalize(&jointDeltaVec);
        handled = 0;
        len = ((len < z ? -len : len) > 1e-05f) ? len : 0.0f;
        ret = 0.0f;
        if (len != ret) {
            ret = sithCollision_MoveThing(pThing, &jointDeltaVec, len, 0xA00);
        } else {
            len = ret;
            pThing->physVelZ = ret;
            pThing->physVelY = ret;
            pThing->physVelX = ret;
        }
        if ((len * 0.25f) > ret && pThing->type == SITH_THING_PLAYER) {
            switch (pThing->moveStatusU.moveStatus) {
                case SITHPLAYERMOVE_WHIPCLIMBIDLE:
                    sithWhip_ClimbDismountPuppetCallback(pThing, 0, 0);
                    handled = 1;
                    break;
                case SITHPLAYERMOVE_STILL:
                case SITHPLAYERMOVE_CRAWL_STILL:
                case SITHPLAYERMOVE_CRAWL_MOVING:
                case SITHPLAYERMOVE_CRAWL_BACK:
                case SITHPLAYERMOVE_HANGING:
                case SITHPLAYERMOVE_CLIMBIDLE:
                case SITHPLAYERMOVE_WHIPSWINGING:
                case SITHPLAYERMOVE_SWIMIDLE:
                case SITHPLAYERMOVE_CLIMBING_UP:
                case SITHPLAYERMOVE_CLIMBING_DOWN:
                case SITHPLAYERMOVE_CLIMBING_LEFT:
                case SITHPLAYERMOVE_CLIMBING_RIGHT:
                case SITHPLAYERMOVE_PULLINGUP:
                case SITHPLAYERMOVE_PULLINGUP_1M:
                case SITHPLAYERMOVE_WHIP_CLIMB_START:
                case SITHPLAYERMOVE_STAND_TO_CRAWL:
                case SITHPLAYERMOVE_CRAWL_TO_STAND:
                case SITHPLAYERMOVE_CLIMB_DOWN_TO_MOUNT:
                case SITHPLAYERMOVE_CLIMB_TO_HANG:
                    break;
                default:
                    sithPuppet_StopForceMove(pThing, 1);
                    handled = 1;
                    break;
            }
        }
        if (!handled) {
            dst[0] = pThing->pos.x;
            dst[1] = pThing->pos.y;
            dst[2] = pThing->pos.z;
        }
    }
}
/* --- member 1: sithPuppet_PlayFidgetMode --- */


void sithPuppet_PlayFidgetMode(s8 *puppetThingBytesPtr) {
    if ((((SithThing *)puppetThingBytesPtr)->type != SITH_THING_PLAYER || ((SithThing *)puppetThingBytesPtr)->curWeaponID == SITHWEAPON_NO_WEAPON) &&
        (((SithThing *)puppetThingBytesPtr)->controlType != SITH_CT_AI || (s8 *)((SithThing *)puppetThingBytesPtr)->pAIControl == 0 || !(F5_PTR(SithAIControlBlock, ((SithThing *)puppetThingBytesPtr)->pAIControl)->modeU.mode_s & SITHAI_MODE_BLOCK))) {
        u8 kind = F5_PTR(SithPuppetSubSlot, ((SithThing *)puppetThingBytesPtr)->pSubE0)->event_slot_id_word;
        if ((u32)(kind - 0x16) >= 2U && F5_PTR(SithPuppetSubSlot, ((SithThing *)puppetThingBytesPtr)->pSubE0)->byte_val_word == 0) {
            u32 val = F5_PTR(SithPuppetSubSlot, ((SithThing *)puppetThingBytesPtr)->pSubE0)->flags_u16 + 1;
            F5_PTR(SithPuppetSubSlot, ((SithThing *)puppetThingBytesPtr)->pSubE0)->flags_u16 = val;
            if ((s8)kind == 1 && (u32)(val & 0x7FFF) >= 0x191U) {
                F5_PTR(SithPuppetSubSlot, ((SithThing *)puppetThingBytesPtr)->pSubE0)->flags_u16 = val & 0x8000;
                F5_PTR(SithPuppetSubSlot, ((SithThing *)puppetThingBytesPtr)->pSubE0)->flags_u16 = (F5_PTR(SithPuppetSubSlot, ((SithThing *)puppetThingBytesPtr)->pSubE0)->flags_u16 + (rand_next() & 0x7F)) ^ 0x8000;
                if ((rand_next() & 0x7F) >= 0x10) {
                    sithPuppet_PlayMode(puppetThingBytesPtr, SITHPUPPETSUBMODE_FIDGET, sithPuppet_PlayIdleMode, 0.25f);
                }
            }
        }
    }
}
/* --- member 2: sithPuppet_UpdateThingMoveTracks --- */


void sithPuppet_UpdateThingMoveTracks(SithThing *actor)
{
    static const SithPuppetAnimGains g_sithPuppet_playerMoveAnimGains = { 527.0f, 160.0f, 100.0f, 280.0f, 300.0f };
  SithPuppetAnimTrack *track;
  AnimSys *pAnimSys;
  f32 dist;
  s32 i;
  SithThing *pActor;
  track = &F5_PTR(AnimSys, actor->puppetEntriesU.pool7850_array)->tracks[0];
  if (actor->controlType == SITH_CT_AI && F5_PTR(void, actor->pAIControl) != 0)
  {
    if (!(actor->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE)) && (actor->flags2U.flags2 & (SITH_AF_NOSLOPEMOVE | SITH_AF_HUMAN)) != (SITH_AF_NOSLOPEMOVE | SITH_AF_HUMAN))
    {
      dist = sithAIMove_UpdateAIMove(F5_PTR(void, actor->pAIControl)) * frame_dt;
    }
    else
    {
      dist = sithPuppet_UpdateThingMove(actor, 0) * frame_dt;
    }
  }
  else
  {
    dist = sithPuppet_UpdateThingMove(actor, 0) * frame_dt;
  }
  for (i = 0; i < 4; i++)
  {
    pActor = actor;
    if (track[i].flags_u32 & 0x200)
    {
      f32 val;
      if (F5_PTR(SithPuppetSubSlot, pActor->pSubE0)->event_slot_id_word == 3)
      {
        if (((dist < 0.0f) ? (-dist) : (dist)) > (frame_dt * 0.3f))
        {
          val = (dist < 0.0f) ? ((-dist) * 90.0f) : (dist * 90.0f);
        }
        else
        {
          val = (frame_dt * 0.3f) * 90.0f;
        }
      }
      else
        if (pActor->flags2U.flags2 & SITH_AF_FASTMOVE15)
      {
        val = (dist < 0.0f) ? ((-dist) * 500.0f) : (dist * 500.0f);
      }
      else
        if (pActor->flags2U.flags2 & SITH_AF_FASTMOVE10)
      {
        val = (dist < 0.0f) ? ((-dist) * 300.0f) : (dist * 300.0f);
      }
      else
        if (pActor->type == SITH_THING_PLAYER)
      {
        if (pActor->moveStatusU.moveStatus == SITHPLAYERMOVE_WALKING)
        {
          GainSlot slot;
          slot.g = g_sithPuppet_playerMoveAnimGains;
          val = (dist < 0.0f) ? ((-dist) * slot.g.v[g_sithPuppet_playerMoveAnimGainIdx]) : (dist * slot.g.v[g_sithPuppet_playerMoveAnimGainIdx]);
        }
        else
        {
          val = (dist < 0.0f) ? ((-dist) * 180.0f) : (dist * 180.0f);
        }
      }
      else
      {
        val = (dist < 0.0f) ? ((-dist) * 180.0f) : (dist * 180.0f);
      }
      anim_entry_tick_flags_pushpull_climb_markers(F5_PTR(AnimSys, pActor->puppetEntriesU.pool7850_array), i, val);
    }
    else
      if ((track[i].flags_u32 & 0x800) && (sithPuppet_climbAnimFrameRate >= 0.0f))
    {
      pAnimSys = F5_PTR(AnimSys, pActor->puppetEntriesU.pool7850_array);
      anim_entry_tick_flags_pushpull_climb_markers(pAnimSys, i, frame_dt * sithPuppet_climbAnimFrameRate);
    }
  }
}
/* --- member 3: sithPuppet_UpdateThingMove --- */


static inline u8 sithPuppet_HasMoveTrack(SithPuppetMoveAnimSys *sys, u8 id) {
    s32 i;
    SithPuppetAnimTrack *tr = sys->tracks;
    for (i = 0; i < 4; i++, tr++) {
        if ((tr->flags_u32 & 2) && tr->submode == id) {
            return 1;
        }
    }
    return 0;
}

f32 sithPuppet_UpdateThingMove(SithThing *actor, s32 callbackArgWord) {
    SithVec3Padded tmp_vel;
    u32 moveModeCode;
    s32 velX;
    s32 velAxisOutA;
    s32 velAxisOutB;
    s32 out_state;
    s32 next_anim;
    s32 flag_s2;
    f32 moveSpeed;
    s32 orig_anim;

    flag_s2 = 0;
    moveSpeed = sithPuppet_GetThingLocalVelocityAxis(actor, &moveModeCode, &velX, &velAxisOutA, &velAxisOutB);

    if (actor->type == SITH_THING_PLAYER) {
        if (F5_PTR(SithPuppetFlagWord, actor->inSector.pInSector) != NULL && (F5_PTR(SithPuppetFlagWord, actor->inSector.pInSector)->h.hi & 2)) {
            if (actor->flags_u8 == 0 && actor->moveStatusU.moveStatus != SITHPLAYERMOVE_ACTIVATING) {
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_SWIMIDLE;
            }
            sithPuppet_SetArmedMode(actor, 1);
        }
    }

    if (actor->flags_u8 == 1) {
        return moveSpeed;
    }
    if (actor->puppet_mode_view.mode_code_u8_field_155 != 0) {
        return moveSpeed;
    }

    if (((*(u32 *)&actor->type) & F5_BE_BYTES32(0xFF0000FF)) == F5_BE_BYTES32(0x0A000001)) {
        s32 count = 0;
        SithPuppetAnimTrack *found = NULL;
        u32 i;
        SithPuppetAnimTrack *tr = F5_PTR(SithPuppetMoveAnimSys, actor->puppetEntriesU.pool7850_array)->tracks;
        for (i = 0; i < 4; i++, tr++) {
            if (tr->flags_u32 != 0) {
                s32 id = ((s32)tr->sub5_c_ptr);
                if (id == sithPuppet_pWalkAnim || id == sithPuppet_pJogAnim || id == sithPuppet_pRunAnim || id == sithPuppet_pStrafeLeftAnim || id == g_sith_puppet_strafe_right_anim) {
                    count++;
                    found = tr;
                }
            }
        }
        if (count == 1) {
            f32 abs_y = (actor->physThrustY < 0.0f) ? -actor->physThrustY : actor->physThrustY;
            s32 anim_id;
            if ((actor->physThrustX < 0.0f ? -actor->physThrustX : actor->physThrustX) < abs_y) {
                if (sithPhysics_curMoveSpeed < 0.32f) {
                    if (sithPhysics_curMoveSpeed < 0.1f) {
                        anim_id = sithPuppet_pWalkAnim;
                        g_sithPuppet_playerMoveAnimGainIdx = 0;
                    } else {
                        anim_id = sithPuppet_pJogAnim;
                        g_sithPuppet_playerMoveAnimGainIdx = 1;
                    }
                } else {
                    anim_id = sithPuppet_pRunAnim;
                    g_sithPuppet_playerMoveAnimGainIdx = 2;
                }
            } else {
                if (actor->physThrustX > 0.0f) {
                    anim_id = g_sith_puppet_strafe_right_anim;
                } else {
                    anim_id = sithPuppet_pStrafeLeftAnim;
                }
                g_sithPuppet_playerMoveAnimGainIdx = 3;
            }
            if (((s32)found->sub5_c_ptr) != anim_id) {
                sithPuppet_StopKey(F5_PTR(SithPuppetMoveAnimSys, actor->puppetEntriesU.pool7850_array), F5_PTR(ActorInfo, actor->pSubE0)->trackIdx, 0.25f);
                sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_WALK, anim_id, -0.25f);
            }
        } else if (F5_PTR(ActorInfo, actor->pSubE0)->submode == 4) {
            g_sithPuppet_playerMoveAnimGainIdx = 3;
        } else if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_CRAWL_STILL) {
            g_sithPuppet_playerMoveAnimGainIdx = 4;
        }
    }

    next_anim = F5_PTR(ActorInfo, actor->pSubE0)->submode;
    orig_anim = next_anim;
    if (actor->type == SITH_THING_ACTOR && F5_PTR(SithVec3Padded, actor->pAIControl) != NULL && sithAIMove_AIGetMoveState(F5_PTR(SithVec3Padded, actor->pAIControl)) == 0) {
        sithAIMove_GetAIMoveModes(actor, moveSpeed, moveModeCode, &out_state, &next_anim);
        actor->moveStatusU.moveStatus = (u8)out_state;
    }

    switch (actor->moveStatusU.moveStatus) {
    case SITHPLAYERMOVE_CRAWL_MOVING:
    case SITHPLAYERMOVE_CRAWL_BACK:
    case SITHPLAYERMOVE_PUSHING:
    case SITHPLAYERMOVE_PULLING:
    case SITHPLAYERMOVE_WHIPSWINGING:
    case SITHPLAYERMOVE_JUMPFWD:
    case SITHPLAYERMOVE_JUMPUP:
    case SITHPLAYERMOVE_JUMP_READY:
    case SITHPLAYERMOVE_PUSHPULL_READY:
    case SITHPLAYERMOVE_MOUNTING_WALL:
    case SITHPLAYERMOVE_CLIMBING_UP:
    case SITHPLAYERMOVE_CLIMBING_DOWN:
    case SITHPLAYERMOVE_CLIMBING_LEFT:
    case SITHPLAYERMOVE_CLIMBING_RIGHT:
    case SITHPLAYERMOVE_PULLINGUP:
    case SITHPLAYERMOVE_PULLINGUP_1M:
    case SITHPLAYERMOVE_MINECAR_IDLE:
    case SITHPLAYERMOVE_MINECAR_BOARDING:
    case SITHPLAYERMOVE_MINECAR_UNBOARDING_LEFT:
    case SITHPLAYERMOVE_MINECAR_UNBOARDING_RIGHT:
    case SITHPLAYERMOVE_MINECAR_DUCKING:
    case SITHPLAYERMOVE_MINECAR_DUCKED:
    case SITHPLAYERMOVE_MINECAR_GETTING_UP:
    case SITHPLAYERMOVE_JEEP_BOARDING:
    case SITHPLAYERMOVE_ROLLING_LEFT:
    case SITHPLAYERMOVE_ROLLING_RIGHT:
    case SITHPLAYERMOVE_STRAFING_LEFT:
    case SITHPLAYERMOVE_STRAFING_RIGHT:
    case SITHPLAYERMOVE_ACTIVATING:
    case SITHPLAYERMOVE_JUMPBACK:
    case SITHPLAYERMOVE_STAND_TO_CRAWL:
    case SITHPLAYERMOVE_CRAWL_TO_STAND:
    case SITHPLAYERMOVE_JUMPROLLBACK:
    case SITHPLAYERMOVE_JUMPROLLFWD:
    case SITHPLAYERMOVE_CLIMB_DOWN_TO_MOUNT:
    case SITHPLAYERMOVE_CLIMB_TO_HANG:
    case SITHPLAYERMOVE_WALK2STAND:
    case SITHPLAYERMOVE_STAND2WALK:
    case SITHPLAYERMOVE_JEWELFLYING:
    case SITHPLAYERMOVE_JUMPLEFT:
    case SITHPLAYERMOVE_JUMPRIGHT:
    case SITHPLAYERMOVE_LEAPFWD:
    case SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES:
    case SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES:
        return moveSpeed;
    case SITHPLAYERMOVE_TURNING_LEFT:
        next_anim = 0xA;
        break;
    case SITHPLAYERMOVE_TURNING_RIGHT:
        next_anim = 0xB;
        break;
    case SITHPLAYERMOVE_LAND:
        next_anim = 1;
        break;
    case SITHPLAYERMOVE_STILL:
        switch (moveModeCode) {
        case SITH_LOCAL_AXIS_UP:
            if (moveSpeed < 0.0f && !(actor->flags3U.flags3 & SITH_PF_FLY)) {
                if (actor->physVelX != 0.0f || actor->physVelY != 0.0f) {
                    next_anim = 0x53;
                } else {
                    next_anim = 0x13;
                }
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            } else {
                next_anim = 1;
            }
            break;
        case SITH_LOCAL_AXIS_RIGHT:
        case SITH_LOCAL_AXIS_FORWARD:
            if (moveSpeed < 0.0f) {
                next_anim = 4;
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            } else if (moveSpeed > 0.0001f) {
                next_anim = 2;
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_WALKING;
            } else {
                next_anim = 1;
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            }
            break;
        default:
            moveSpeed = actor->physAngVel.y * 0.0002f;
            if (moveSpeed < -0.001f) {
                next_anim = 0xB;
            } else if (moveSpeed > 0.001f) {
                next_anim = 0xA;
            } else if (next_anim == 0x16 || next_anim == 0x17) {
                if (F5_PTR(SithPuppetMoveAnimSys, actor->puppetEntriesU.pool7850_array)->tracks[F5_PTR(ActorInfo, actor->pSubE0)->trackIdx].flags & 8) {
                    next_anim = 1;
                }
            } else {
                next_anim = 1;
            }
            break;
        }
        break;
    case SITHPLAYERMOVE_WALKING:
        mat3_transform_vec(&tmp_vel, ((rdVector3 *)&actor->physVelX), ((f32 *)&actor->orient));
        if (!(vec3_length(&tmp_vel) > 0.001f)) {
            next_anim = 1;
            actor->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
        } else {
            next_anim = 2;
        }
        break;
    case SITHPLAYERMOVE_RUNNING:
        switch (moveModeCode) {
        case SITH_LOCAL_AXIS_FORWARD:
            if (moveSpeed != 0.0f) {
                next_anim = 3;
            } else {
                next_anim = 1;
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            }
            break;
        case SITH_LOCAL_AXIS_RIGHT:
            if (moveSpeed != 0.0f) {
                next_anim = 3;
            } else {
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                next_anim = 1;
            }
            break;
        case SITH_LOCAL_AXIS_UP:
        default:
            if (moveSpeed < 0.0f && !(actor->flags3U.flags3 & SITH_PF_FLY)) {
                if (actor->physVelX != 0.0f || actor->physVelY != 0.0f) {
                    next_anim = 0x53;
                } else {
                    next_anim = 0x13;
                }
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            } else {
                next_anim = 1;
                actor->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            }
            break;
        }
        break;
    case SITHPLAYERMOVE_CRAWL_STILL:
        if (actor->flags_u8 == 0) {
            if (moveModeCode == 1) {
                if (moveSpeed < 0.0f) {
                    next_anim = 4;
                } else if (moveSpeed > 0.0001f) {
                    next_anim = 2;
                }
            } else {
                f32 yaw = actor->physAngVel.y * 0.0002f;
                if (yaw <= -0.001f) {
                    next_anim = 0xB;
                } else if (yaw >= 0.001f) {
                    next_anim = 0xA;
                } else {
                    next_anim = 1;
                }
            }
        }
        break;
    case SITHPLAYERMOVE_HANGING:
        next_anim = 0x1E;
        break;
    case SITHPLAYERMOVE_RAFT_STILL:
    case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT:
    case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT:
    case SITHPLAYERMOVE_RAFT_TURN_LEFT:
    case SITHPLAYERMOVE_RAFT_TURN_RIGHT:
    case SITHPLAYERMOVE_RAFT_PADDLE_BACK_LEFT:
    case SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT:
    case SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT:
    case SITHPLAYERMOVE_RAFT_ENDPADDLE_LEFT:
    case SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT:
    case SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT:
    case SITHPLAYERMOVE_RAFT_PADDLERIGHT_STARTPADDLE_LEFT:
    case SITHPLAYERMOVE_RAFT_PADDLE_LEFT_STARTPADDLE_RIGHT:
    case SITHPLAYERMOVE_RAFT_UNBOARD_PENDING:
    case SITHPLAYERMOVE_RAFT_UNUSED_46:
    case SITHPLAYERMOVE_SLIDING:
    case SITHPLAYERMOVE_RAFT_BOARDING:
    case SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT:
    case SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT:
        F5_PTR(ActorInfo, actor->pSubE0)->submode = 1;
        return moveSpeed;
    case SITHPLAYERMOVE_JEEP_STILL:
        {
        f32 yaw = actor->physAngVel.y * 0.0002f;
        if (moveSpeed > 0.001f || (moveSpeed < -0.001f && (input_held_buttons(0) & A_BUTTON))) {
            if (sithPuppet_HasMoveTrack(F5_PTR(SithPuppetMoveAnimSys, actor->puppetEntriesU.pool7850_array), 4)) {
                goto stop_track4;
            }
            if (yaw < -0.001f) {
                next_anim = 0xB;
            } else if (yaw > 0.001f) {
                next_anim = 0xA;
            } else {
                next_anim = 1;
            }
        } else if (moveSpeed < -0.001f) {
            next_anim = 4;
            if (yaw < -0.001f) {
                sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_HITHEADL, callbackArgWord, 0.14f);
            } else if (yaw > 0.001f) {
                sithPuppet_PlayForceMoveMode(actor, SITHPUPPETSUBMODE_HITHEADR, callbackArgWord, 0.14f);
            } else {
                sithPuppet_StopMode(actor, SITHPUPPETSUBMODE_HITHEADL, 0.14f);
                sithPuppet_StopMode(actor, SITHPUPPETSUBMODE_HITHEADR, 0.14f);
            }
        } else if (sithPuppet_HasMoveTrack(F5_PTR(SithPuppetMoveAnimSys, actor->puppetEntriesU.pool7850_array), 4)) {
        stop_track4:
            sithPuppet_StopMode(actor, SITHPUPPETSUBMODE_WALKBACK, 0.1f);
            sithPuppet_StopMode(actor, SITHPUPPETSUBMODE_HITHEADL, 0.01f);
            sithPuppet_StopMode(actor, SITHPUPPETSUBMODE_HITHEADR, 0.01f);
            next_anim = 0xE;
        } else if (sithPuppet_HasMoveTrack(F5_PTR(SithPuppetMoveAnimSys, actor->puppetEntriesU.pool7850_array), 0xE)) {
            return moveSpeed;
        }
        break;
    }
    case SITHPLAYERMOVE_WHIPCLIMBIDLE:
    case SITHPLAYERMOVE_WHIP_CLIMB_START:
        next_anim = 0x29;
        break;
    case SITHPLAYERMOVE_CLIMBIDLE:
        next_anim = 0x22;
        break;
    case SITHPLAYERMOVE_SWIMIDLE:
        {
        SithPuppetFlagWord *p24 = F5_PTR(SithPuppetFlagWord, actor->inSector.pInSector);
#ifdef PC_PORT
        /* On N64 dereferencing NULL p24 or pSubE0 silently reads RDRAM physical 0;
         * on x86-64 it SIGSEGVs (line below already checks p24 != NULL). */
        if (p24 == NULL || F5_BE_U32_HI16_MASK(p24->w, 0x0102U) != F5_BE_U32_HI16_CONST(0x0002U)) {
            flag_s2 = 1;
        }
        if (p24 != NULL) {
            if ((((p24->h.hi >> 1) & 1) | flag_s2) && actor->pSubE0 != 0 && F5_PTR(ActorInfo, actor->pSubE0)->moveMode != 1) {
                sithPuppet_SetArmedMode(actor, 1);
            }
        }
#else
        if (F5_BE_U32_HI16_MASK(p24->w, 0x0102U) != F5_BE_U32_HI16_CONST(0x0002U)) {
            flag_s2 = 1;
        }
        if (p24 != NULL) {
            if ((((p24->h.hi >> 1) & 1) | flag_s2) && F5_PTR(ActorInfo, actor->pSubE0)->moveMode != 1) {
                sithPuppet_SetArmedMode(actor, 1);
            }
        }
#endif
        if (moveModeCode == 1) {
            if (!(actor->flags3U.flags3 & SITH_PF_ONWATERSURFACE)) {
                if (moveSpeed < 0.0f) {
                    moveSpeed = -moveSpeed;
                }
            }
            if (moveSpeed < -0.04f) {
                next_anim = 4;
                if (F5_PTR(ActorInfo, actor->pSubE0)->submode != 4 || (!((sithTime_curFrame + actor->idx) & 7) && ((f32)rand_next() * 3.051e-05f) < 0.4f)) {
                    sithFX_CreateWaterRipple(actor);
                }
            } else if (moveSpeed > 0.04f) {
                if (((actor->flagsU.flags & SITH_TF_SUBMERGED) && !(actor->flags3U.flags3 & SITH_PF_NEAR_WATER_SURFACE)) || flag_s2) {
                    next_anim = 3;
                } else {
                    next_anim = 2;
                    if (F5_PTR(ActorInfo, actor->pSubE0)->submode != 2 || (!((sithTime_curFrame + actor->idx) & 7) && ((f32)rand_next() * 3.051e-05f) < 0.3f)) {
                        sithFX_CreateWaterRipple(actor);
                    }
                }
            } else {
                if (((actor->flagsU.flags & SITH_TF_SUBMERGED) && !(actor->flags3U.flags3 & SITH_PF_NEAR_WATER_SURFACE)) || flag_s2) {
                    next_anim = 0x12;
                } else {
                    next_anim = 1;
                }
            }
        } else {
            if (((actor->flagsU.flags & SITH_TF_SUBMERGED) && !(actor->flags3U.flags3 & SITH_PF_NEAR_WATER_SURFACE)) || flag_s2) {
                next_anim = 0x12;
            } else {
                next_anim = 1;
            }
        }
        break;
    }
    case SITHPLAYERMOVE_FALLING:
        next_anim = (actor->physVelX != 0.0f || actor->physVelY != 0.0f) ? 0x53 : 0x13;
        break;
    case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
        next_anim = 0xC;
        break;
    case SITHPLAYERMOVE_SLIDEDOWNBACK:
        next_anim = 0xD;
        break;
    }

    if (next_anim == 0) {
        next_anim = orig_anim;
    }
    sithPuppet_PlayMode(actor, next_anim, callbackArgWord, 0.25f);
    return moveSpeed;
}
/* --- member 4: sithPuppet_PlayMode --- */


s8 sithPuppet_PlayMode(SithThing *pActor, s32 modeIdWord, s32 eventArgWord, f32 fadeTimeFloat) {
    s32 val = 0;
    s32 val2 = 0;
    s32 val3 = 0;
    s8 idx;
    SithPuppetSubSlot *e0;

    if (pActor->pAnimTable == 0) {
        return -1;
    }
    e0 = F5_PTR(SithPuppetSubSlot, pActor->pSubE0);
    if (e0 == 0) {
        return -1;
    }
    if (e0->event_slot_id_word != 0) {
        idx = e0->cur_track_slot;
        if (e0->event_slot_id_word == modeIdWord) {
            if (!(F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array)->slots[idx].flags & 8)) {
                val2 = 1;
            } else {
                val = 1;
            }
        }
        if (val2 == 0 && (u32)((u8)e0->event_slot_id_word - 0x36) >= 0x18) {
            val3 = 1;
            if (val != 0 || fadeTimeFloat == 0.0f) {
                if (fadeTimeFloat == 0.0f) {
                    sithPuppet_StopKey(F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array), idx, 0.0f);
                }
#ifdef PC_PORT
            /* On N64 reading NULL pAIControl silently reads RDRAM physical 0; on x86-64 it faults. */
            } else if (pActor->controlType == SITH_CT_AI && pActor->pAIControl != 0 && (F5_PTR(SithPuppetActorFlagRec, pActor->pAIControl)->flags_s32 & 0x40000)) {
                sithPuppet_StopKey(F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array), idx, 0.005f);
            } else if (pActor->controlType == SITH_CT_AI && pActor->pAIControl != 0 && (F5_PTR(SithPuppetActorFlagRec, pActor->pAIControl)->flags_s32 & 0x80000)) {
                sithPuppet_StopKey(F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array), idx, 0.25f);
#else
            } else if (pActor->controlType == SITH_CT_AI && (F5_PTR(SithPuppetActorFlagRec, pActor->pAIControl)->flags_s32 & 0x40000)) {
                sithPuppet_StopKey(F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array), idx, 0.005f);
            } else if (pActor->controlType == SITH_CT_AI && (F5_PTR(SithPuppetActorFlagRec, pActor->pAIControl)->flags_s32 & 0x80000)) {
                sithPuppet_StopKey(F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array), idx, 0.25f);
#endif
            } else {
                f32 v = fadeTimeFloat;
                if (fadeTimeFloat < 0.0f) {
                    v = -fadeTimeFloat;
                }
                sithPuppet_StopKey(F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array), idx, v);
            }
        }
    }
    if (val2 == 0 && modeIdWord != 0) {
        s32 ret = sithPuppet_PlayForceMoveMode(pActor, modeIdWord, eventArgWord, fadeTimeFloat);
#ifdef PC_PORT
        /* On N64 writing to NULL pSubE0 hits RDRAM physical 0; on x86-64 it faults. */
        if (pActor->pSubE0 != 0) {
            F5_PTR(SithPuppetSubSlot, pActor->pSubE0)->cur_track_slot = ret;
        }
#else
        F5_PTR(SithPuppetSubSlot, pActor->pSubE0)->cur_track_slot = ret;
#endif
        idx = ret;
        if (idx != -1 && idx != -0x63) {
            if (F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array)->slots[idx].flags & 0x400) {
                pActor->flags_u8 = 1;
                pActor->forceMoveStartPos.x = pActor->pos.x;
                pActor->forceMoveStartPos.y = pActor->pos.y;
                pActor->forceMoveStartPos.z = pActor->pos.z;
            }
            if (val3 != 0) {
                if (pActor->controlType != SITH_CT_AI) {
                    return idx;
                }
#ifdef PC_PORT
                /* On N64 reading NULL pAIControl reads RDRAM physical 0; on x86-64 it faults. */
                if (pActor->pAIControl == 0 || !(F5_PTR(SithPuppetActorFlagRec, pActor->pAIControl)->flags_s32 & 0x80000)) {
                    return idx;
                }
#else
                if (!(F5_PTR(SithPuppetActorFlagRec, pActor->pAIControl)->flags_s32 & 0x80000)) {
                    return idx;
                }
#endif
                anim_slot_timed_progress_advance(F5_PTR(SithPuppetActivatePool, pActor->puppetEntriesU.pool7850_array), idx, 0.25f);
            }
        }
        return idx;
    }
    return -0x63;
}
/* --- member 5: sithPuppet_PlayForceMoveMode --- */


s32 sithPuppet_PlayForceMoveMode(SithThing *pActor, s32 eventSlotIdWord, s32 keyIdWord, f32 playScaleF) {
    s32 dc = pActor->pAnimTable;
    EvSlotRes *res;
    s16 r0;
    s32 val;
    s32 val2;
    u32 val3;
    u8 flags;
    s32 slot;
#ifdef PC_PORT
    /* On N64 reading NULL pSubE0 silently reads RDRAM physical 0; on x86-64 it SIGSEGVs. */
    if (dc == 0 || pActor->pSubE0 == 0 || eventSlotIdWord < 0 || eventSlotIdWord >= 0x54) {
#else
    if (dc == 0 || eventSlotIdWord < 0 || eventSlotIdWord >= 0x54) {
#endif
        return -1;
    }
    {
        res = world_row_u16_scaled_address(dc, F5_PTR(SithPuppetSubSlot, pActor->pSubE0)->scaled_address_s16, eventSlotIdWord);
        r0 = res->anim_track_idx;
        if (r0 == -1) {
            return -1;
        }
        val = keyIdWord;
        if (playScaleF >= 0.0f) {
            if (F5_PTR(SithPuppetSubSlot, pActor->pSubE0)->event_slot_id_word == eventSlotIdWord) {
                return -0x63;
            }
            val = (s32)&F5_PTR(s8, ((WorldCtx *)world_ptr)->puppet_tracks)[r0 * 0x38];
        } else {
            keyIdWord = 0;
            playScaleF = -playScaleF;
        }
        flags = res->key_flags;
        {
            u8 v = res->priority_packed;
            slot_scale_stage_cell = playScaleF;
            val2 = v & 0xF;
            val3 = v >> 4;
        }
        if ((u32)(eventSlotIdWord - 0x16) >= 2) {
            F5_PTR(SithPuppetSubSlot, pActor->pSubE0)->flags_u16 &= 0x8000;
            if (pActor->controlType != SITH_CT_AI || F5_PTR(s32, pActor->pAIControl) == 0 || !(F5_PTR(SithAIControlBlock, pActor->pAIControl)->modeU.mode_s & SITHAI_MODE_BLOCK)) {
                SithPuppetSubSlot *e0 = F5_PTR(SithPuppetSubSlot, pActor->pSubE0);
                if ((u32)((u8)e0->event_slot_id_word - 0x16) < 2) {
                    sithPuppet_StopKey(F5_PTR(SithPuppetCommitPoolA, pActor->puppetEntriesU.pool7850_array), e0->cur_track_slot, 0.25f);
                }
            }
        }
        slot = sithPuppet_PlayKey(F5_PTR(SithPuppetCommitPoolB, pActor->puppetEntriesU.pool7850_array), F5_PTR(SithWpNorm, val), val2, val3, flags, F5_PTR(void, keyIdWord));
        if (slot < 0) {
            return -1;
        }
        F5_PTR(SithPuppetCommitPoolA, pActor->puppetEntriesU.pool7850_array)->slots[slot].slot_id_s8 = eventSlotIdWord;
        if ((u32)(eventSlotIdWord - 0x36) >= 0x18 && eventSlotIdWord != 0x14) {
            F5_PTR(SithPuppetSubSlot, pActor->pSubE0)->event_slot_id_word = eventSlotIdWord;
            F5_PTR(SithPuppetSubSlot, pActor->pSubE0)->cur_track_slot = slot;
        }
        return slot;
    }
}
/* --- member 6: sithPuppet_PlayKey --- */


s32 sithPuppet_PlayKey(SithPuppetCommitPoolB *pPuppet, SithWpNorm *pTrack, s32 lowPriority, s32 highPriority, s32 keyFlags, void *pfCallback) {
    s32 val = 1;
    s32 trackIdx = 0;

    if (keyFlags & 8) {
        s8 *p = (s8 *)&pPuppet->slots[0].track_ptr_s32;
        for (trackIdx = 0; trackIdx < 4; trackIdx++) {
            if (*(s32 *)(p - 0x5C) != 0 && F5_PTR_LOAD(p, SithWpNorm) == pTrack) {
                puppet_slot_key_reset(pPuppet, trackIdx);
                val = 0;
                break;
            }
            p += 0x64;
        }
    }
    if (val != 0) {
        trackIdx = rdPuppet_AddTrack(pPuppet, pTrack, lowPriority, highPriority);
        if (trackIdx < 0) {
            return -1;
        }
    }
    if (pfCallback != 0) {
        pPuppet->slots[trackIdx].callback_fn_ptr_s32 = F5_PTR_ADDR(pfCallback);
    } else {
        pPuppet->slots[trackIdx].callback_fn_ptr_s32 = (s32)sithPuppet_DefaultCallback;
    }
    if (keyFlags & 2) {
        pPuppet->slots[trackIdx].flags |= 0x20;
    } else if (keyFlags & 0x20) {
        pPuppet->slots[trackIdx].flags |= 0x80;
    } else if (keyFlags & 4) {
        pPuppet->slots[trackIdx].flags |= 0x40;
    }
    pPuppet->slots[trackIdx].flags &= ~0x1E00;
    if (keyFlags & 0x40) {
        pPuppet->slots[trackIdx].flags |= 0x400;
    }
    if (keyFlags & 1) {
        pPuppet->slots[trackIdx].track_state_s32 = 0;
        pPuppet->slots[trackIdx].flags |= 0x200;
    }
    if (keyFlags & 0x80) {
        pPuppet->slots[trackIdx].track_state_s32 = 0;
        pPuppet->slots[trackIdx].flags |= 0x800;
    }
    if (pTrack == puppet_track_record_ptr_by_key(0x355) ||
        pTrack == puppet_track_record_ptr_by_key(0x31C) ||
        pTrack == puppet_track_record_ptr_by_key(0x323) ||
        pTrack == puppet_track_record_ptr_by_key(0x311) ||
        pTrack == puppet_track_record_ptr_by_key(0x32D)) {
        pPuppet->slots[trackIdx].flags |= 0x2000;
    }
    if (!((F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->flags2U.flags2_s & SITH_AF_CONTROLSDISABLED) && pTrack == puppet_track_record_ptr_by_key(0x346)) {
        pPuppet->slots[trackIdx].flags |= 0x40;
    }
    if (pTrack == puppet_track_record_ptr_by_key(0x33D)) {
        pTrack->z = 0x86;
        pPuppet->slots[trackIdx].flags = (pPuppet->slots[trackIdx].flags | 0x40) & ~0x20;
    }
    if (pTrack == puppet_track_record_ptr_by_key(0x342)) {
        pTrack->z = 0x82;
        pPuppet->slots[trackIdx].flags = (pPuppet->slots[trackIdx].flags | 0x40) & ~0x20;
    }
    if (pTrack == puppet_track_record_ptr_by_key(0x330)) {
        pPuppet->slots[trackIdx].flags |= 0x4000;
    }
    if (slot_scale_stage_cell != 0.0f) {
        anim_slot_timed_progress_advance(pPuppet, trackIdx, slot_scale_stage_cell);
    } else {
        anim_slot_instant_flag_set(pPuppet, trackIdx);
    }
    return trackIdx;
}
/* --- member 7: sithPuppet_StopForceMove --- */


void sithPuppet_StopForceMove(u8 *attach_rec, u8 branch_flag) {
    f32 angle_arg;
    SithVec3Padded grabPosVec;
    SithVec3Padded surfacePosVec;
    SithVec3Padded attachPosVec;
    SithVec3Padded fwdHorizVec;
    s32 surfHitDistWord;
    s32 ledgeGrabDist;

    ((SithThing *)attach_rec)->flags_u8 = 0;
    if (((SithThing *)attach_rec)->type != SITH_THING_PLAYER) {
        f32 z;
        sithPhysics_ResetThingMovement(attach_rec);
        sithPhysics_FindFloor(attach_rec, 1);
        ((SithThing *)attach_rec)->aux90U.aux90 &= 0xBF;
        ((SithThing *)attach_rec)->orient.dvec.x = ((SithThing *)attach_rec)->pos.x;
        ((SithThing *)attach_rec)->orient.dvec.y = ((SithThing *)attach_rec)->pos.y;
        ((SithThing *)attach_rec)->orient.dvec.z = ((SithThing *)attach_rec)->pos.z;
        puppet_advance_tracks_and_build_joint_matrices(&((SithThing *)attach_rec)->aux88U, &((SithThing *)attach_rec)->orient);
        z = 0.0f;
        ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
        ((SithThing *)attach_rec)->orient.dvec.z = z;
        ((SithThing *)attach_rec)->orient.dvec.y = z;
        ((SithThing *)attach_rec)->orient.dvec.x = z;
        return;
    }

    if (branch_flag != 0) {
        s32 slot_idx = 0;
        SithPuppetAnimTrack *slot_table = F5_PTR_LOAD(&((SithThing *)attach_rec)->puppetEntriesU.pool7850_array, SithPuppetAnimTrack);
        SithPuppetAnimTrack *slot_walk = slot_table + 1;
        while (1) {
            if ((slot_walk[-1].flags_u32_field_4 & 0x400) != 0) {
                angle_arg = 0.14f;
                if ((u32)slot_idx < 5 && slot_walk[-1].pClip != 0) {
                    slot_walk->flags_u32 = 0;
                    anim_channel_reverse_start((void *)slot_table, slot_idx, angle_arg);
                }
                break;
            }
            slot_idx++;
            slot_walk++;
            if (slot_idx >= 4) {
                break;
            }
        }
        ((SithThing *)attach_rec)->aux90U.aux90 &= 0xBF;
    } else {
        SithPlayerControlBlock *anchor_rec = F5_PTR_LOAD(F5_PTR_LOAD(&((SithThing *)attach_rec)->render_group, F5_PTR_CELL(SithPlayerControlBlock)), SithPlayerControlBlock);
        rdVector3 *anchor_pos;
        f32 zero_cmp = 0.0f;

        ((SithThing *)attach_rec)->orient.dvec.z = zero_cmp;
        ((SithThing *)attach_rec)->orient.dvec.y = zero_cmp;
        ((SithThing *)attach_rec)->orient.dvec.x = zero_cmp;
        ((SithThing *)attach_rec)->aux90U.aux90 &= 0xBF;
        puppet_advance_tracks_and_build_joint_matrices(&((SithThing *)attach_rec)->aux88U, &((SithThing *)attach_rec)->orient);

        anchor_pos = (rdVector3 *)&anchor_rec->orient;
        surfacePosVec.x = anchor_pos->x + ((SithThing *)attach_rec)->forceMoveStartPos.x;
        surfacePosVec.y = anchor_pos->y + ((SithThing *)attach_rec)->forceMoveStartPos.y;
        surfacePosVec.z = anchor_pos->z + ((SithThing *)attach_rec)->forceMoveStartPos.z;
        surfacePosVec.x -= ((SithThing *)attach_rec)->pos.x;
        surfacePosVec.y -= ((SithThing *)attach_rec)->pos.y;
        surfacePosVec.z -= ((SithThing *)attach_rec)->pos.z;

        if (!(surfacePosVec.x == zero_cmp && surfacePosVec.y == zero_cmp && surfacePosVec.z == zero_cmp)) {
            ((SithThing *)attach_rec)->physVelX = surfacePosVec.x;
            ((SithThing *)attach_rec)->physVelY = surfacePosVec.y;
            ((SithThing *)attach_rec)->physVelZ = surfacePosVec.z;
            angle_arg = vec3_normalize(&surfacePosVec);
            sithCollision_MoveThing(attach_rec, &surfacePosVec, angle_arg, 0xA00);
        }
    }

    switch (((SithThing *)attach_rec)->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_CLIMB_DOWN_TO_MOUNT:
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            sithPhysics_ResetThingMovement(attach_rec);
            sithPlayerControls_SnapToClimbSurfacePlane(0x2A, sithPlayerActions_pCurClimbSurface);
            ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBIDLE;
            sithPuppet_PlayForceMoveMode(attach_rec, SITHPUPPETSUBMODE_CLIMBWALLIDLE, 0, 1.0f);
            ((SithThing *)attach_rec)->flags3U.flags3 &= ~SITH_PF_FLOORSTICK;
            sithInventory_SetSwimmingInventory(attach_rec, 1);
            break;

        case SITHPLAYERMOVE_CLIMB_TO_HANG:
            {
            f32 ret;
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            grabPosVec.x = ((SithThing *)attach_rec)->orient.rvec.y;
            grabPosVec.y = ((SithThing *)attach_rec)->orient.lvec.y;
            grabPosVec.z = ((SithThing *)attach_rec)->orient.uvec.y;
            ret = sithPlayerActions_SearchForCollision(attach_rec, &grabPosVec, &surfacePosVec, &surfHitDistWord, &ledgeGrabDist);
            if (0.0f <= ret) {
                sithPlayerActions_ActorGrabLedge(attach_rec, ret, &surfacePosVec, surfHitDistWord, F5_PTR(void, ledgeGrabDist));
            } else {
                ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
                sithPuppet_PlayForceMoveMode(attach_rec, SITHPUPPETSUBMODE_FALLFORWARD, 0, 0.25f);
                sithInventory_SetSwimmingInventory(attach_rec, 1);
            }
            break;
        }

        case SITHPLAYERMOVE_STAND_TO_CRAWL:
            ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_CRAWL_STILL;
            sithPuppet_PlayForceMoveMode(attach_rec, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
            break;

        case SITHPLAYERMOVE_CRAWL_TO_STAND:
            ((SithThing *)attach_rec)->flags3U.flags3 = (((SithThing *)attach_rec)->flags3U.flags3 & ~SITH_PF_ALIGNSURFACE) | 0x800U;
            ((SithThing *)attach_rec)->physHeight = 0.09f;
            sithPhysics_FindFloor(attach_rec, 1);
            if (((SithThing *)attach_rec)->pAnimTable != 0) {
                SithPuppetSubSlot *p = ((SithThing *)attach_rec)->pSubE0;
                if (p != 0) {
                    u8 b = p->puppet_subrecord_ptr_byte;
                    p->byte_val_word = 0;
                    p->scaled_address_s16 = (s8)b;
                }
            }
            sithPuppet_PlayForceMoveMode(attach_rec, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
            ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            break;

        case SITHPLAYERMOVE_PULLINGUP_1M:
            sithPhysics_ResetThingMovement(attach_rec);
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            sithPhysics_FindFloor(attach_rec, 1);
            sithInventory_SetSwimmingInventory(attach_rec, 1);
            ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            sithPuppet_PlayMode(attach_rec, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
            break;

        case SITHPLAYERMOVE_WHIPSWINGING:
            if ((((SithThing *)attach_rec)->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING)) == 0) {
                ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            }
            sithPhysics_ResetThingMovement(attach_rec);
            sithPhysics_FindFloor(attach_rec, 1);
            break;

        case SITHPLAYERMOVE_WHIP_CLIMB_START:
            sithWhip_SetActorWhipClimbIdle(attach_rec);
            break;

        case SITHPLAYERMOVE_WHIPCLIMBIDLE:
            sithWhip_FinishWhipClimbDismount(attach_rec);
            break;

        case SITHPLAYERMOVE_JUMPUP:
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            sithPhysics_ResetThingMovement(attach_rec);
            if ((((SithThing *)attach_rec)->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING)) == 0) {
                ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            }
            sithPuppet_PlayMode(attach_rec, SITHPUPPETSUBMODE_FALL, 0, 0.0f);
            break;

        case SITHPLAYERMOVE_CLIMBIDLE:
        case SITHPLAYERMOVE_CLIMBING_UP:
        case SITHPLAYERMOVE_CLIMBING_DOWN:
        case SITHPLAYERMOVE_CLIMBING_LEFT:
        case SITHPLAYERMOVE_CLIMBING_RIGHT:
            ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBIDLE;
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            sithPlayerControls_SnapToClimbSurfacePlane(0xE, 0);
            sithPuppet_PlayForceMoveMode(attach_rec, SITHPUPPETSUBMODE_CLIMBWALLIDLE, 0, 0.25f);
            break;

        case SITHPLAYERMOVE_HANGING:
            sithPuppet_PlayForceMoveMode(attach_rec, SITHPUPPETSUBMODE_HANGLEDGE, 0, 0.25f);
            sithPhysics_ResetThingMovement(attach_rec);
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            break;

        case SITHPLAYERMOVE_PULLINGUP:
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            ((SithThing *)attach_rec)->finished_anim = SITH_COLLIDE_SPHERE;
            sithPhysics_ResetThingMovement(attach_rec);
            if ((((SithThing *)attach_rec)->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING)) == 0) {
                ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            }
            ((SithThing *)attach_rec)->flags3U.flags3 &= ~SITH_PF_ONWATERSURFACE;
            if (((SithThing *)attach_rec)->orient.uvec.z < 0.9702957f) {
                fwdHorizVec.z = 0.0f;
                fwdHorizVec.x = ((SithThing *)attach_rec)->orient.rvec.y;
                fwdHorizVec.y = ((SithThing *)attach_rec)->orient.lvec.y;
                vec3_normalize(&fwdHorizVec);
                attachPosVec.x = ((SithThing *)attach_rec)->pos.x + fwdHorizVec.x * -0.03f;
                attachPosVec.y = ((SithThing *)attach_rec)->pos.y + fwdHorizVec.y * -0.03f;
                attachPosVec.z = (((SithThing *)attach_rec)->pos.z + fwdHorizVec.z * -0.03f) + 0.011f;
                sithThing_SetPos(attach_rec, &attachPosVec);
            }
            sithPhysics_FindFloor(attach_rec, 1);
            if (((SithThing *)attach_rec)->pAnimTable != 0) {
                SithPuppetSubSlot *p = ((SithThing *)attach_rec)->pSubE0;
                if (p != 0) {
                    u8 b = p->puppet_subrecord_ptr_byte;
                    p->byte_val_word = 0;
                    p->scaled_address_s16 = (s8)b;
                }
            }
            sithPuppet_PlayForceMoveMode(attach_rec, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
            sithInventory_SetSwimmingInventory(attach_rec, 1);
            break;

        case SITHPLAYERMOVE_JUMPBACK:
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            sithPhysics_ResetThingMovement(attach_rec);
            if ((((SithThing *)attach_rec)->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING)) == 0) {
                ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            }
            ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            sithPuppet_PlayMode(attach_rec, SITHPUPPETSUBMODE_FALL, 0, 0.25f);
            ((SithThing *)attach_rec)->physVelX = 0.0f;
            ((SithThing *)attach_rec)->physVelZ = 0.0f;
            ((SithThing *)attach_rec)->physVelY = -0.35f;
            math_scalar_util_5(&((SithThing *)attach_rec)->orient, &((SithThing *)attach_rec)->physVelX, &((SithThing *)attach_rec)->physVelX);
            break;

        case SITHPLAYERMOVE_STRAFING_LEFT:
        case SITHPLAYERMOVE_STRAFING_RIGHT:
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
            sithPhysics_FindFloor(attach_rec, 0);
            if (((SithThing *)attach_rec)->attachFlags != 0) {
                ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                sithPhysics_ResetThingMovement(attach_rec);
            } else {
                ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            }
            ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            sithPuppet_PlayMode(attach_rec, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
            break;

        case SITHPLAYERMOVE_SWIMIDLE:
            sithPhysics_ResetThingMovement(attach_rec);
            sithPuppet_PlayForceMoveMode(attach_rec, SITHPUPPETSUBMODE_RISING, 0, 0.25f);
            break;

        default:
            ((SithThing *)attach_rec)->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
            ((SithThing *)attach_rec)->movesizeU.movesize = 0xA3;
        case SITHPLAYERMOVE_RAFT_STILL:
            sithPuppet_PlayMode(attach_rec, SITHPUPPETSUBMODE_STAND, 0, 0.25f);
            sithPhysics_ResetThingMovement(attach_rec);
            sithCamera_bCutsceneDisabled = 0;
            if (((SithThing *)attach_rec)->attachFlags == 0) {
                sithPhysics_FindFloor(attach_rec, 1);
            }
            break;

        case SITHPLAYERMOVE_CRAWL_STILL:
            break;
    }
}
/* --- member 8: sithPuppet_DefaultCallback --- */


void sithPuppet_DefaultCallback(SithThing *pPuppetThing, s32 track, s32 markerType) {
    SithVec3Padded vec;
    s32 sndmode = 0;

    switch ((u32)markerType) {
    case RDKEYMARKER_TRACK_END:
        if (pPuppetThing->flags_u8 == 1) {
            SithPuppetAnimTrack *e_base = F5_PTR(SithPuppetAnimTrack, pPuppetThing->puppetEntriesU.puppetEntries);
            s32 e_off = track * 0x64;
            if (((SithPuppetAnimTrack *)((u8 *)e_base + e_off))->flags_u32_field_4 & 0x400) {
                sithPuppet_StopForceMove(pPuppetThing, 0);
            }
            if (pPuppetThing->controlType == SITH_CT_AI && F5_PTR(SithAIControlBlock, pPuppetThing->pAIControl) != NULL) {
                sithAIMove_SetGoalReached(F5_PTR(SithAIControlBlock, pPuppetThing->pAIControl));
            }
        }
        switch (pPuppetThing->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_JUMPROLLBACK:
            sithCamera_RestoreExtCamera();
        case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
        case SITHPLAYERMOVE_SLIDEDOWNBACK:
            sithPhysics_ResetThingMovement(pPuppetThing);
            if ((pPuppetThing == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing) || (pPuppetThing->flags2U.flags2 & SITH_AF_NOSLOPEMOVE)) && !(pPuppetThing->flags3U.flags3 & (SITH_PF_VEHICLE_MASK | SITH_PF_NEAR_WATER_SURFACE))) {
                SithThingTypeFlags *p24 = F5_PTR(SithThingTypeFlags, pPuppetThing->inSector.pInSector);
                pPuppetThing->puppet_mode_view.p_thing_sbyte = 0;
                if (p24 != NULL && F5_BE_U32_HI16_MASK(p24->w, 0x0102U)) {
                    SithPuppetSubSlot *pe0 = F5_PTR(SithPuppetSubSlot, pPuppetThing->pSubE0);
                    pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_SWIMIDLE;
#ifdef PC_PORT
                    /* On N64 reading pe0->byte_val_word when pe0 == NULL reads RDRAM physical 0;
                     * on x86-64 it faults (2 lines below already checks pe0 != NULL). */
                    if (pe0 != NULL && pe0->byte_val_word != 1) {
#else
                    if (pe0->byte_val_word != 1) {
#endif
                        if (pPuppetThing->pAnimTable != 0) {
                            if (pe0 != NULL) {
                                pe0->byte_val_word = 1;
                                pe0->scaled_address_s16 = (s16)((s8)pe0->puppet_subrecord_ptr_byte + 8);
                                return;
                            }
                        }
                    }
                } else if (pPuppetThing->attachFlags != 0) {
        case SITHPLAYERMOVE_JUMPROLLFWD:
        case SITHPLAYERMOVE_JUMPLEFT:
        case SITHPLAYERMOVE_JUMPRIGHT:
                    pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                } else {
                    pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
                }
            } else {
                return;
            }
            break;
        case SITHPLAYERMOVE_JUMPFWD:
        case SITHPLAYERMOVE_JUMPBACK:
        case SITHPLAYERMOVE_LEAPFWD:
            pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
            pPuppetThing->movesizeU.movesize_s = 0xA3;
            sithPuppet_PlayMode(pPuppetThing, SITHPUPPETSUBMODE_FALLFORWARD, 0, 0.14f);
            break;
        }
        break;
    case RDKEYMARKER_LEFTFOOT:
    case RDKEYMARKER_RIGHTFOOT:
    case RDKEYMARKER_RUNLEFTFOOT:
    case RDKEYMARKER_RUNRIGHTFOOT:
        {
        SithPuppetAnimTrack *e_base = F5_PTR(SithPuppetAnimTrack, pPuppetThing->puppetEntriesU.puppetEntries);
        s32 e_off = track * 0x64;
        if (!(((SithPuppetAnimTrack *)((u8 *)e_base + e_off))->weight < 0.5f) && !(pPuppetThing->flagsU.flags & SITH_TF_DYING) && pPuppetThing->type != SITH_THING_CORPSE) {
            u16 bc = pPuppetThing->attachFlags;
            if (bc != 0 && pPuppetThing->count_s32 != 0) {
                if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNFORWARD || pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_SLIDEDOWNBACK) {
                    sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_SLIDE1);
                } else {
                    u32 sndModeOffset = markerType - 1;
                    if (sndModeOffset >= 2U) {
                        sndModeOffset = markerType - 6;
                    }
                    if (bc & 2) {
                        s32 w_off = (pPuppetThing->surfIdxU.surfIdx_h & 0xFFF) * 0x1FC;
                        SithThing *w_base = F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things);
                        u32 flags = ((SithThing *)((u8 *)w_base + w_off))->flagsU.flags;
                        if (!(flags & 0x400000)) {
                            if (!(flags & 0x800000)) {
                                if (!(flags & 0x10000)) {
                                    if (flags & 0x2000) {
                                    set_6:
                                        sndmode = 6;
                                    }
                                } else {
                                    sndmode = 5;
                                }
                            } else {
                                sndmode = 4;
                            }
                        } else {
                            sndmode = 1;
                        }
                    } else if (bc & 1) {
                        SithSurfRec *wp_base = F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces);
                        s32 wp_off = pPuppetThing->surfIdxU.surfIdx * 8;
                        s32 flags = ((SithSurfRec *)((u8 *)wp_base + wp_off))->flags;
                        if (flags & 0xE0DF0080) {
                            sndmode = 1;
                            if (!(flags & 0x10000)) {
                                sndmode = 2;
                                if (!(flags & 0x20000)) {
                                    sndmode = 3;
                                    if (!(flags & 0x40000)) {
                                        sndmode = 4;
                                        if (!(flags & 0x80000)) {
                                            sndmode = 5;
                                            if (!(flags & 0x400000)) {
                                                if (flags & 0x800000) {
                                                    goto set_6;
                                                }
                                                sndmode = 7;
                                                if (!(flags & 0x20000000)) {
                                                    sndmode = 8;
                                                    if (!(flags & 0x40000000)) {
                                                        if (flags < 0) {
                                                            sndmode = 9;
                                                        } else {
                                                            sndmode = -((flags & 0x80) != 0) & 0xA;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    sithSoundClass_PlayModeRandom(pPuppetThing, (sndmode * 4) + sndModeOffset + 6);
                    if ((u32)(sndmode - 2) < 2U) {
                        sithFX_CreateWaterRipple(pPuppetThing);
                    }
                }
            }
        }
        break;
    }
    case RDKEYMARKER_SWIMLEFT:
        {
        SithPuppetAnimTrack *e_base = F5_PTR(SithPuppetAnimTrack, pPuppetThing->puppetEntriesU.puppetEntries);
        s32 e_off = track * 0x64;
        if (!(((SithPuppetAnimTrack *)((u8 *)e_base + e_off))->weight < 0.5f) && pPuppetThing->count_s32 != 0) {
            SithThingTypeFlags *p24 = F5_PTR(SithThingTypeFlags, pPuppetThing->inSector.pInSector);
            if (p24 != NULL && (p24->h & 0x100)) {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_LSWIMAET);
            } else if (pPuppetThing->flags3U.flags3 & SITH_PF_ONWATERSURFACE) {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_LSWIMSURFACE);
            } else {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_LSWIMUNDER);
            }
        }
        break;
    }
    case RDKEYMARKER_SWIMRIGHT:
        {
        SithPuppetAnimTrack *e_base = F5_PTR(SithPuppetAnimTrack, pPuppetThing->puppetEntriesU.puppetEntries);
        s32 e_off = track * 0x64;
        if (!(((SithPuppetAnimTrack *)((u8 *)e_base + e_off))->weight < 0.5f) && pPuppetThing->count_s32 != 0) {
            SithThingTypeFlags *p24 = F5_PTR(SithThingTypeFlags, pPuppetThing->inSector.pInSector);
            if (p24 != NULL && (p24->h & 0x100)) {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_RSWIMAET);
            } else if (pPuppetThing->flags3U.flags3 & SITH_PF_ONWATERSURFACE) {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_RSWIMSURFACE);
            } else {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_RSWIMUNDER);
            }
        }
        break;
    }
    case RDKEYMARKER_TREAD:
        {
        SithPuppetAnimTrack *e_base = F5_PTR(SithPuppetAnimTrack, pPuppetThing->puppetEntriesU.puppetEntries);
        s32 e_off = track * 0x64;
        if (!(((SithPuppetAnimTrack *)((u8 *)e_base + e_off))->weight < 0.5f) && pPuppetThing->count_s32 != 0) {
            SithThingTypeFlags *p24 = F5_PTR(SithThingTypeFlags, pPuppetThing->inSector.pInSector);
            if (p24 != NULL && (p24->h & 0x100)) {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_TREADAET);
            } else if (pPuppetThing->flags3U.flags3 & SITH_PF_ONWATERSURFACE) {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_TREADSURFACE);
            } else {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_TREADUNDER);
            }
        }
        break;
    }
    case RDKEYMARKER_DIED:
        {
        SithPuppetAnimTrack *e_base = F5_PTR(SithPuppetAnimTrack, pPuppetThing->puppetEntriesU.puppetEntries);
        s32 e_off = track * 0x64;
        if (!(((SithPuppetAnimTrack *)((u8 *)e_base + e_off))->weight < 0.5f)) {
            if (pPuppetThing == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing) || pPuppetThing->attachFlags != 0) {
                sithSoundClass_PlayModeRandom(pPuppetThing, SITHSOUNDCLASS_CORPSEHIT);
            }
        }
        break;
    }
    case RDKEYMARKER_JUMP:
        switch (pPuppetThing->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_JUMPFWD:
            sithPlayerActions_JumpForward(pPuppetThing);
            break;
        case SITHPLAYERMOVE_LEAPFWD:
            pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JUMPFWD;
            if (pPuppetThing->attachFlags != 0) {
                sithPlayerActions_Jump(pPuppetThing);
            }
            break;
        default:
#ifdef PC_PORT
            /* On N64 writing NULL pAIControl hits RDRAM physical 0; on x86-64 it faults
             * (RDKEYMARKER_ATTACK right below already checks pAIControl != NULL). */
            if (pPuppetThing->controlType == SITH_CT_AI && pPuppetThing->pAIControl != 0) {
#else
            if (pPuppetThing->controlType == SITH_CT_AI) {
#endif
                F5_PTR(SithAIControlBlock, pPuppetThing->pAIControl)->modeU.mode_s |= SITHAI_MODE_MOVING;
            }
            break;
        }
        break;
    case RDKEYMARKER_JUMPUP:
        if (pPuppetThing->attachFlags != 0) {
            sithPlayerActions_ClimbMove(pPuppetThing, 2.0f, 0);
#ifdef PC_PORT
            /* On N64 writing NULL pAIControl hits RDRAM physical 0; on x86-64 it faults
             * (RDKEYMARKER_ATTACK right below already checks pAIControl != NULL). */
            if (pPuppetThing->controlType == SITH_CT_AI && pPuppetThing->pAIControl != 0) {
#else
            if (pPuppetThing->controlType == SITH_CT_AI) {
#endif
                F5_PTR(SithAIControlBlock, pPuppetThing->pAIControl)->modeU.mode_s |= SITHAI_MODE_MOVING;
            }
        }
        break;
    case RDKEYMARKER_ATTACK:
        if (pPuppetThing->controlType == SITH_CT_AI && F5_PTR(SithAIControlBlock, pPuppetThing->pAIControl) != NULL) {
            SithSoundAttachSlot *slot = sithInventory_GetType(pPuppetThing->curWeaponID);
            if (F5_PTR(void, slot->pCog) == NULL) {
                SithAIControlBlock *p = F5_PTR(SithAIControlBlock, pPuppetThing->pAIControl);
                sithAIUtil_AIFire(p, p->minFireDist, p->maxFireDist, p->fireDot, p->aimError, p->fireWeaponNum, p->fireFlags, 1);
            } else {
                sithCog_SendMessageEx(F5_PTR(void, slot->pCog), SITHCOG_MSG_FIRE, 0, 0, 3, pPuppetThing->idx, 0, -1, 0, 0, 0);
            }
        } else if (pPuppetThing->controlType == SITH_CT_PLAYER) {
            SithSoundAttachSlot *slot = sithInventory_GetType(pPuppetThing->curWeaponID);
            if (F5_PTR(void, slot->pCog) != NULL) {
                sithCog_SendMessageEx(F5_PTR(void, slot->pCog), SITHCOG_MSG_FIRE, 0, 0, 3, pPuppetThing->idx, 0, -1, 0, 0, 0);
            }
        }
        break;
    case RDKEYMARKER_ACTIVATE:
    case RDKEYMARKER_PLACERIGHTARM:
    case RDKEYMARKER_PLACERIGHTARMREST:
    case RDKEYMARKER_REACHRIGHTARM:
    case RDKEYMARKER_REACHRIGHTARMREST:
    case RDKEYMARKER_PICKUP:
    case RDKEYMARKER_DROP:
    case RDKEYMARKER_MOVE:
    case RDKEYMARKER_INVENTORYPULL:
    case RDKEYMARKER_INVENTORYPUT:
    case RDKEYMARKER_ATTACKFINISH:
    case RDKEYMARKER_TURNOFF:
        if ((u32)(pPuppetThing->moveStatusU.moveStatus - 7) < 2U) {
            if (markerType == 0x1B) {
                SithSurfRec *e = &F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pPuppetThing->surfIdxU.surfIdx];
                if (e == NULL) {
                    break;
                }
                {
                    s32 flags = e->flags;
                    u32 snd = 0x56;
                    if (flags & 0xE0DF0080) {
                        snd = 0x58;
                        if (flags & 0x10000) {
                            snd = 0x57;
                        }
                    }
                    sithSoundClass_PlayModeFirst(pPuppetThing, snd);
                }
            }
        }
        sithCog_ThingSendMessageEx(pPuppetThing, 0, SITHCOG_MSG_CALLBACK, (u32)track, (u32)markerType, 0, 0);
        break;
    case RDKEYMARKER_RUNJUMPLAND:
        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = -1.0f;
        if (sithCollision_CheckDistance(pPuppetThing, &vec) < 0.165f) {
            sithPuppet_StopForceMove(pPuppetThing, 1);
            pPuppetThing->movesizeU.movesize_s = 0xA3;
            sithPlayerActions_UnmountWall(pPuppetThing);
            sithPuppet_bPlayerLeapForward = 1;
        }
        break;
    case RDKEYMARKER_LEFTHAND:
        sithSoundClass_PlayModeFirst(pPuppetThing, SITHSOUNDCLASS_CLIMBHANDLEFT);
        break;
    case RDKEYMARKER_RIGHTHAND:
        sithSoundClass_PlayModeFirst(pPuppetThing, SITHSOUNDCLASS_CLIMBHANDRIGHT);
        break;
    case RDKEYMARKER_CRAWL:
        if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_STAND_TO_CRAWL) {
            pPuppetThing->physHeight = 0.04413f;
            pPuppetThing->flags3U.flags3 = (pPuppetThing->flags3U.flags3 | SITH_PF_ALIGNSURFACE) & ~0x800;
            sithPlayerActions_Crawl(pPuppetThing);
        }
        break;
    }
}
/* --- member 9: sithPuppet_SynchMode --- */


s32 sithPuppet_SynchMode(SithThing *ctx, s32 src_id, s32 dst_id, f32 syncArg4, u8 bReverse) {
    s16 *src_key_ptr;
    s16 *dst_key_ptr;
    u32 entry_idx;
    s32 new_slot;
    SithPuppetSynchTrackSet *table;
    f32 cur_val;
    u16 denom;
    f32 ratio;
    f32 blend_f;

    new_slot = -1;
    if (src_id > 0) {
#ifdef PC_PORT
        /* On N64 reading NULL pSubE0 silently reads RDRAM physical 0; on x86-64 it faults. */
        if (ctx->pSubE0 == 0) {
            return new_slot;
        }
#endif
        if (src_id > 0x53) {
            return new_slot;
        }
        if (dst_id > 0) {
            if (dst_id < 0x54) {
                src_key_ptr = F5_PTR(s16, world_row_u16_scaled_address(ctx->pAnimTable, F5_PTR(SithPuppetSubSlot, ctx->pSubE0)->scaled_address_s16, src_id));
                dst_key_ptr = F5_PTR(s16, world_row_u16_scaled_address(ctx->pAnimTable, F5_PTR(SithPuppetSubSlot, ctx->pSubE0)->scaled_address_s16, dst_id));
                if ((*src_key_ptr != -1) && (*dst_key_ptr != -1)) {
                    entry_idx = sithPuppet_GetModeTrack(ctx, src_id);
                    if ((s32)entry_idx >= 0) {
                        new_slot = sithPuppet_PlayForceMoveMode(ctx, dst_id, 0, 0.25f);
                        if (new_slot == -1) {
                            return -1;
                        }
                        if (new_slot != -99) {
                            table = F5_PTR(SithPuppetSynchTrackSet, ctx->puppetEntriesU.pool7850_array);
                            if ((table->items[entry_idx].flags & 0x10) == 0) {
                                goto do_blend;
                            }
                        }
                    }
                }
            }
        }
    }
    return -1;

do_blend:
    cur_val = table->items[entry_idx].cur_frame;
    denom = F5_PTR(u16, table->items[entry_idx].u16_array)[2];
    ratio = cur_val / (f32)denom;
    if (bReverse != 0) {
        blend_f = (f32)F5_PTR(u16, table->items[new_slot].u16_array)[2] * (1.0f - ratio);
    } else {
        blend_f = (f32)F5_PTR(u16, table->items[new_slot].u16_array)[2] * ratio;
    }
    table->items[new_slot].cur_frame = blend_f;
    table->items[new_slot].prev_frame = blend_f;
    if ((u32)(dst_id - 0x36) > 0x17) {
        F5_PTR(SithPuppetSubSlot, ctx->pSubE0)->event_slot_id_word = (s8)dst_id;
    }
    if (entry_idx < 5) {
        if (table->items[entry_idx].u16_array != 0) {
            table->items[entry_idx].done_callback = 0;
            anim_channel_entry_done((F5_PTR_CELL(void) *)table, entry_idx);
        }
    }
    return new_slot;
}
/* --- member 10: sithPuppet_New --- */

void sithPuppet_New(void *pThing) {
    u16 surfaceFlagsWord;
    void *pNewSubblock;

    pNewSubblock = heap_alloc(0xC, 0);
    ((SithThing *)pThing)->pSubE0 = (u32)pNewSubblock;
    mem_zero_dcache(pNewSubblock, 0xC);
#ifdef PC_PORT
    /* On N64 spawning a puppet with pInSector == 0 reads RDRAM physical 0; on x86-64 it faults. */
    surfaceFlagsWord = (((SithThing *)pThing)->inSector.pInSector != 0)
        ? F5_PTR(SithSectorRec, ((SithThing *)pThing)->inSector.pInSector)->flags
        : 0U;
#else
    surfaceFlagsWord = F5_PTR(SithSectorRec, ((SithThing *)pThing)->inSector.pInSector)->flags;
#endif
    if ((surfaceFlagsWord & 2) || ((surfaceFlagsWord & 0x100) && (((SithThing *)pThing)->type == SITH_THING_PLAYER))) {
        F5_PTR(SithPuppetSubSlot, ((SithThing *)pThing)->pSubE0)->byte_val_word = 1;
        return;
    }
    F5_PTR(SithPuppetSubSlot, ((SithThing *)pThing)->pSubE0)->byte_val_word = 0;
}
/* --- member 11: sithPuppet_RemoveAllTracks --- */

void sithPuppet_RemoveAllTracks(SithThing *owner_ptr)

{
  int entry_idx;
  
  entry_idx = 0;
  do {
    if (F5_PTR(RdPuppet, owner_ptr->puppetEntriesU.stop_key_s32)->tracks[entry_idx].flags != 0) {
      anim_channel_entry_done(owner_ptr->puppetEntriesU.stop_key_s32,entry_idx);
    }
    entry_idx = entry_idx + 1;
  } while (entry_idx < 4);
  F5_PTR(SithPuppetSubSlot, owner_ptr->pSubE0)->event_slot_id_word = 0;
  return;
}

/* --- member 12: sithPuppet_Free --- */

void sithPuppet_Free(void *thingPtr) {
    s32 puppetStateBlockWord;

    puppetStateBlockWord = ((SithThing *)thingPtr)->pSubE0;
    if (puppetStateBlockWord != 0) {
        heap_free(puppetStateBlockWord);
        ((SithThing *)thingPtr)->pSubE0 = 0;
    }
}

/* --- member 13: sithPuppet_StopKey --- */
s32 sithPuppet_StopKey(s32 puppetAddrValue, s32 trackIdx, f32 fadeTimeSec)
{
  s32 trackByteOffset;
  if ((((u32) trackIdx) >= 5U) || ((trackByteOffset = trackIdx * sizeof(RdPuppetTrack), F5_PTR(RdPuppet, puppetAddrValue + trackByteOffset)->tracks[0].u16_array == 0)))
  {
 do {
     return 0;
 } while (0);
  }
  F5_PTR(RdPuppet, puppetAddrValue + trackByteOffset)->tracks[0].done_callback = 0;
  if (0.0f < fadeTimeSec)
  {
    anim_channel_reverse_start(F5_PTR(void, puppetAddrValue), trackIdx, fadeTimeSec);
  }
  else
  {
    anim_channel_entry_done(puppetAddrValue, trackIdx);
  }
  return 1;
}

/* --- member 14: sithPuppet_StopFridgetTrack --- */

void sithPuppet_StopFridgetTrack(s32 pThingAddr) {
    void *pAiSubBlock;
    void *pSubblockE0;
    void *pSubblockE0Again;

    pSubblockE0 = F5_PTR(void, F5_PTR(SithThing, pThingAddr)->pSubE0);
#ifdef PC_PORT
    /* On N64 accessing NULL pSubE0 silently hits RDRAM physical 0; on x86-64 it faults. */
    if (pSubblockE0 == NULL) {
        return;
    }
#endif
    ((SithPuppetSubSlot *)pSubblockE0)->flags_u16 &= 0x8000;
    if ((F5_PTR(SithThing, pThingAddr)->controlType != SITH_CT_AI) || (pAiSubBlock = F5_PTR(void, F5_PTR(SithThing, pThingAddr)->pAIControl), (pAiSubBlock == NULL)) || !(((SithAIControlBlock *)pAiSubBlock)->modeU.mode_s & SITHAI_MODE_BLOCK)) {
        pSubblockE0Again = F5_PTR(void, F5_PTR(SithThing, pThingAddr)->pSubE0);
        if ((u32) ((*(u8 *)&((SithPuppetSubSlot *)pSubblockE0Again)->event_slot_id_word) - 0x16) < 2U) {
            sithPuppet_StopKey(F5_PTR(SithThing, pThingAddr)->puppetEntriesU.stop_key_s32, (s32)((SithPuppetSubSlot *)pSubblockE0Again)->cur_track_slot, 0.25f);
        }
    }
}
/* --- member 15: sithPuppet_StopFridgetTrackTail --- */

void sithPuppet_StopFridgetTrackTail(void) {

}

/* --- member 16: write_puppet_state_mode_byte_and_frame_short_from_value --- */

void write_puppet_state_mode_byte_and_frame_short_from_value(SithThing *actor_ptr, int coord_value)
{
#ifdef PC_PORT
  /* On N64 writing NULL pSubE0 silently hits RDRAM physical 0; on x86-64 it faults
   * (sibling sithPuppet_SetArmedMode already guards pSubE0 != NULL). */
  if (actor_ptr->pAnimTable != 0 && actor_ptr->pSubE0 != 0)
#else
  if (actor_ptr->pAnimTable != 0)
#endif
  {
    F5_PTR(SithPuppetSubSlot, actor_ptr->pSubE0)->puppet_subrecord_ptr_byte = (u8) coord_value;
    F5_PTR(SithPuppetSubSlot, actor_ptr->pSubE0)->scaled_address_s16 = coord_value + (F5_PTR(SithPuppetSubSlot, actor_ptr->pSubE0)->byte_val_word * 8);
  }
  return;
}

/* --- member 17: sithPuppet_SetArmedMode --- */

void sithPuppet_SetArmedMode(void *thingPtr, s32 byteValWord) {
    void *puppetSubrecordPtr;

    if (((SithThing *)thingPtr)->pAnimTable != 0) {
        puppetSubrecordPtr = F5_PTR(void, ((SithThing *)thingPtr)->pSubE0);
        if (puppetSubrecordPtr != NULL) {
            ((SithPuppetSubSlot *)puppetSubrecordPtr)->byte_val_word = byteValWord;
            ((SithPuppetSubSlot *)puppetSubrecordPtr)->scaled_address_s16 = (s16) ((s8)((SithPuppetSubSlot *)puppetSubrecordPtr)->puppet_subrecord_ptr_byte + (byteValWord * 8));
        }
    }
}
/* --- member 18: sithPuppet_ClearMode --- */
void sithPuppet_ClearMode(SithThing *puppetRecPtr, s32 expectedChannelId, f32 channelRateFloat) {
    SithPuppetSubSlot *e0 = F5_PTR(SithPuppetSubSlot, puppetRecPtr->pSubE0);
    s32 idx;
    SithThing *sub;
#ifdef PC_PORT
    /* On N64 reading NULL pSubE0 silently reads RDRAM physical 0; on x86-64 it faults. */
    if (e0 == NULL || e0->event_slot_id_word != expectedChannelId) {
#else
    if (e0->event_slot_id_word != expectedChannelId) {
#endif
        return;
    }
    idx = e0->cur_track_slot;
    sub = F5_PTR(SithThing, puppetRecPtr->puppetEntriesU.pool7850_array);
    if ((u32)idx >= 5U) {
        return;
    }
    if (sub->orient.uvec.puppetChansAt60[idx].count_s32 == 0) {
        return;
    }
    sub->orient.uvec.puppetChansAt60[idx].track_id = 0;
    if (channelRateFloat > 0.0f) {
        anim_channel_reverse_start(sub, idx, channelRateFloat);
    } else {
        anim_channel_entry_done(sub, idx);
    }
}
/* --- member 19: sithPuppet_StopMode --- */


static __inline__ void sithPuppet_StopKeyInline(SithThing *thing, u32 track, f32 fade_sec) {
    SithThing *puppet = F5_PTR(SithThing, thing->puppetEntriesU.pool7850_array);
    if (track < 5U && puppet->orient.uvec.puppetChansAt60[track].count_s32 != 0) {
        puppet->orient.uvec.puppetChansAt60[track].track_id = 0;
        if (fade_sec > 0.0f) {
            anim_channel_reverse_start(puppet, track, fade_sec);
        } else {
            anim_channel_entry_done((s32)puppet, track);
        }
    }
}

s32 sithPuppet_StopMode(SithThing *thing, u32 mode, f32 fade_sec) {
    s32 track_idx;
    u8 *track_ptr;

    if (mode >= 0x54U) {
        return 0;
    }
    track_ptr = (u8 *)&F5_PTR(SithPuppetAnimTrack, thing->puppetEntriesU.pool7850_array)[0].flags_u32_field_4;
    for (track_idx = 0; track_idx < 4; track_idx++, track_ptr += 0x64) {
        if ((*(u32 *)track_ptr & 2) && (*(track_ptr + 0xB) == mode)) {
            sithPuppet_StopKeyInline(thing, (u32)track_idx, fade_sec);
        }
    }
    return 1;
}
/* --- member 20: sithPuppet_PlayIdleMode --- */

void sithPuppet_PlayIdleMode(u32 rec_ptr)

{
  sithPuppet_PlayMode(rec_ptr,SITHPUPPETSUBMODE_STAND,0,0.25f);
  return;
}

/* --- member 21: sithPuppet_IsModeOnTrack --- */

s32 sithPuppet_IsModeOnTrack(s32 pThing, u32 key) {
    s32 i;
    s8 *ptr;

    if (key >= 0x54U) {
        return 0;
    }
    ptr = F5_PTR_LOAD(&F5_PTR(SithThing, pThing)->puppetEntriesU.pool7850_array, s8) + 4;
    for (i = 0; i < 4; i++) {
        if ((*(u32 *)ptr & 2) != 0 && ((SithPuppetAnimTrack *)(ptr - 4))->trackKey == key) {
            return 1;
        }
        ptr += 0x64;
    }
    return 0;
}
/* --- member 22: sithPuppet_IsAnyModeOnTrack --- */

s32 sithPuppet_IsAnyModeOnTrack(void *pThing, u32 firstMode, u32 lastMode) {
    u32 lo;
    u32 hi;
    u32 i;
    s8 *ptr;

    lo = lastMode;
    if (firstMode < lo) {
        lo = firstMode;
    }
    hi = lastMode;
    if (hi < firstMode) {
        hi = firstMode;
    }
    i = 0;
    ptr = F5_PTR_LOAD(&((SithThing *)pThing)->puppetEntriesU.pool7850_array, s8) + 4;
    for (i = 0; i < 4U; i++, ptr += 0x64) {
        if ((*(u32 *)ptr & 2) != 0) {
            u8 val = ((SithPuppetAnimTrack *)(ptr - 4))->trackKey;
            if (val >= lo && val <= hi) {
                return 1;
            }
        }
    }
    return 0;
}
/* --- member 23: sithPuppet_GetModeTrack --- */

u32 sithPuppet_GetModeTrack(void *puppetBlockPtr, s32 modeIdWord) {
    u32 trackIdx;
    u8 *pModeId;

    trackIdx = 0;
    pModeId = &F5_PTR(RdPuppet, ((SithThing *)puppetBlockPtr)->puppetEntriesU.stop_key_s32)->tracks[0].mode_id;
loop_1:
    if (*pModeId != modeIdWord) {
        trackIdx += 1;
        pModeId += 0x64;
        if (trackIdx >= 4U) {
            return -1U;
        }
        goto loop_1;
    }
    return trackIdx;
}
/* --- member 24: sithPuppet_GetThingLocalVelocityAxis --- */


f32 sithPuppet_GetThingLocalVelocityAxis(SithThing *pThing, s32 *pAxis, f32 *pVelX, f32 *pVelY, f32 *pVelZ)
{
  SithVec3Padded localVel;
  f32 absLocalY;
  SithPuppetLocalVelState *pPhysics = ((SithPuppetLocalVelState *)&pThing->flags3U.flags3);
  f32 **velYAlias;
  f32 *pLocalX;
  velYAlias = &pVelY;
  if (F5_PTR(s32, pThing->inSector.pInSector) == 0)
  {
    *pVelX = 0.0f;
    *(*velYAlias) = 0.0f;
    *pVelZ = 0.0f;
    return *pVelZ;
  }
  if (((pPhysics->velX == 0.0f) && (pPhysics->velY == 0.0f)) && (pPhysics->vel_z == 0.0f))
  {
    *pVelX = 0.0f;
    *pVelY = 0.0f;
    *pVelZ = 0.0f;
    *pAxis = 0x63;
    return 0.0f;
  }
  mat3_transform_vec(&localVel, &pPhysics->velX, ((f32 *)&pThing->orient));
  pLocalX = &localVel.x;
  if (((pThing->attachFlags == 0) && (!(pPhysics->flags_s32 & 0x2000))) && (!F5_BE_U32_HI16_MASK(*F5_PTR(s32, pThing->inSector.pInSector), 0x0102U)))
  {
    *pVelX = localVel.x;
    *pVelY = localVel.y;
    *pAxis = 2;
    *pVelZ = pPhysics->vel_z;
    return pPhysics->vel_z;
  }
  absLocalY = localVel.y;
  if (absLocalY < 0.0f)
  {
    absLocalY = -absLocalY;
  }
  if ((localVel.x < 0.0f) ? ((-localVel.x) < absLocalY) : (localVel.x < absLocalY))
  {
    *pAxis = 1;
    *pVelX = localVel.x;
    *pVelY = localVel.y;
    *pVelZ = pPhysics->vel_z;
    return localVel.y;
  }
  else
  {
    *pVelX = *pLocalX;
    *pVelY = localVel.y;
    *pAxis = 0;
    *pVelZ = pPhysics->vel_z;
    return *pLocalX;
  }
}