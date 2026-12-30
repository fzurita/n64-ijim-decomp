/* MATCHING TIER-1 GROUP TU (12 fns): sithVehicleControls_PuppetCallback + sithVehicleControls_TryExitJeep + sithVehicleControls_ProcessJeepPlayerMove + sithVehicleControls_CanMoveInDirection + sithPlayerControls_ExitVehicle + sithVehicleControls_ProcessRaftPlayerMove + sithVehicleControls_ExitRaft + sithVehicleControls_ProcessMineCarPlayerMove + sithVehicleControls_sendActivateMessage + sithVehicleControls_SendMessageUser1 + sithVehicleControls_InitVehiclePhysics + sithVehicleControls_FadeJeepMoveSounds
   union 0x41083000..0x41086b1c (15132 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_world_types.h"
#include "sith_types.h"
#include "f5_ovl_types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): sithVehicleControls_PuppetCallback --- */


extern f32 sithVehicleControls_secRaftRowStartTime;
extern HangState sithVehicleControls_raftPaddleState;
extern f32 time_accum_f;

extern void sithFX_CreateRipple(SithThing *arg0, f32 arg1);
extern void sithPuppet_DefaultCallback(SithThing *arg0, s32 arg1, s32 arg2);
extern void sithFX_CreateRaftRipple(SithThing *arg0, s32 arg1);
extern void sithFX_CreateRowWaterFx(void *, f32);
extern void sithVehicleControls_UpdateRaftPaddleSoundFx(SithThing *arg0);
extern void sithVehicleControls_PlayPuppetMode();
extern u32 sithCog_ThingSendMessageEx();
extern void sithVehicleControls_SendMessageUser1();
extern void sithVehicleControls_ExitRaft();
extern s32 sithSoundClass_PlayModeFirst();
extern s8 sithPuppet_PlayMode(void *, s32, s32, f32);
extern void sithPlayerControls_ExitVehicle();

extern int input_held_buttons();
extern u32 sithVehicleControls_FindRaftExitSurfacePos(SithThing *actor, f32 scalar_arg_2, f32 *arg_base_3, f32 *arg_base_4);
extern s32 sithVehicleControls_bMineCarMoving;
extern f32 sithVehicleControls_raftExitSurfPosAndPYR[];
extern u8 sithVehicleControls_bJeepDismountBlocked;
extern u8 sithVehicleControls_bRaftExitBlocked;
extern s32 sithVehicleControls_raftExitProbeResult;
extern u8 sithVehicleControls_bMineCarLeftExitOpen;
extern u8 sithVehicleControls_bMineCarRightExitOpen;
extern f32 vec3_length();
extern f32 stdMath_NormalizeAngle(f32 x);
extern s32 sithThing_GetThingJointIndex(SithThing *actor, u32 idx);
extern u8 sithVehicleControls_CanMoveInDirection();
extern void sithVehicleControls_sendActivateMessage();
extern void sithVehicleControls_FadeJeepMoveSounds();
extern s32 sithSoundClass_PlayModeFirstEx(void *actor, u32 id, f32 arg2);
extern s32 sithSoundClass_PlayVoiceModeRandom();
extern u8 jeep_move_state_byte_a;
extern u8 jeep_move_state_byte_b;
extern f32 sithVehicleControls_jeepSurfDrag;
extern f32 sithVehicleControls_jeepStaticDrag;
extern f32 sithVehicleControls_jeepForceStopSurfDrag;
extern f32 sithVehicleControls_jeepForceStopStaticDrag;
extern f32 sithVehicleControls_jeepMaxVelocity;
extern f32 sithVehicleControls_jeepAccelMaxVelocity;
extern f32 sithVehicleControls_jeepReverseThrustScale;
extern f32 sithVehicleControls_jeepBrakeThrust;
extern f32 sithVehicleControls_jeepReverseBrakeThrust;
extern f32 sithVehicleControls_jeepAccel;
extern f32 sithVehicleControls_jeepBoostAccel;
extern f32 sithVehicleControls_jeepMaxRotVelocity;
extern f32 sithVehicleControls_jeepRotDecel;
extern f32 sithVehicleControls_jeepRotThrustScale;
extern f32 sithVehicleControls_jeepFullTurnSpeed;
extern f32 sithVehicleControls_jeepHeight;
extern f32 sithVehicleControls_jeepMoveSize;
extern f32 sithVehicleControls_jeepAccelSndVolume;
extern f32 sithPlayerControls_vecStickInput;
extern f32 cached_dot_vec_x_f;
extern u8 sithPlayerControls_bActionHeld;
extern f32 sithCollision_SearchForCollisions(void *arg0, void *arg1, SithVec3Padded *arg2, void *arg3, f32 arg4, f32 arg5, s32 arg6);
extern Rs3dDrawSlot *sithCollision_PopStack(void);
extern u32 sithCollision_FindSectorAtThing(void *, void *, void *, f32);
extern f32 sithPhysics_GetThingHeight();
extern f32 sithVehicleControls_canMoveProbeDist;
extern f32 sithVehicleControls_canMoveProbeRadius;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern s32 rs3d_draw_slot_idx;
extern f32 vec3_normalize();
extern void sithCamera_SetCameraFocus();
extern void sithCog_SectorSendMessageEx();
extern void sithPhysics_FindFloor(void *, u8);
extern void sithPlayer_SetLocalPlayer();
extern void sithPlayer_HidePlayer();
extern void sithPlayer_ShowPlayer();
extern void sithPuppet_SetArmedMode();
extern void sithThing_AttachThingToThing(SithThing *a, SithThing *b);
extern void sithThing_DetachThing(SithThing *a);
extern void sithThing_EnterSector();
extern void sithThing_ExitSector();
extern f32 sithThing_SetPosAndOrient();
extern void sithInventory_SetSwimmingInventory(void *, u8);
extern rdVector3 def_plane_nrm_x;
extern s32 player_camera_records_base;
extern u8 sithPlayer_curActorSlotIdx;
extern u32 actor_rec_ptr_arr[];
extern F5Ptr32 g_sithPlayerControls_pBoardedVehicleThing;
extern s32 sith_vehicle_controls_raft_table[];
extern f32 sithVehicleControls_raftWakeInterval;
extern f32 sithVehicleControls_raftWakeMinSpeed;
extern f32 sithVehicleControls_raftExitReachDist;
extern f32 sithVehicleControls_raftExitAlignDot;
extern f32 sithVehicleControls_raftRotThrust;
extern f32 sithVehicleControls_raftTurnRotScale;
extern f32 sithVehicleControls_raftUnboardTimeout;
extern f32 sithVehicleControls_raftUnboardThrustScale;
extern f32 sithVehicleControls_raftUnboardRotScale;
extern f32 sithVehicleControls_raftUnboardMinRotVel;
extern u8 sithCamera_bCutsceneDisabled;
extern void sithPhysics_ResetThingMovement(void *arg0);
extern void sithFX_CreateRaftWake(void *arg0);
extern void sithInventory_SetInventoryDisabled(s32 slot_idx, u8 set_flag);
extern void sithSoundClass_StopMode(SithThing *arg0, u32 arg1);
extern s32 sithPuppet_PlayForceMoveMode(SithThing *a0, s32 a1, s32 a2, f32 a3);
extern void sithPuppet_StopKey(s32 a0, s32 a1, f32 a2);
extern s32 sithPuppet_IsModeOnTrack(SithThing *a0, s32 a1);
extern s32 sithPhysics_CreateMineCarUserBlock(SithThing *ent);
extern void sithSoundClass_FadeModeVolume(void *, s32, f32, f32);
extern MoveCtrl sithVehicleControls_mineCarMoveCtrl;
extern f32 sithVehicleControls_mineCarLeanStartAngVel;
extern f32 sithVehicleControls_mineCarLeanStopAngVel;
extern f32 sithVehicleControls_mineCarLeanMinSpeed;
extern f32 sithVehicleControls_mineCarLeanStopSpeed;
extern f32 sithVehicleControls_mineCarBreakSoundDelay;

#define IS_A1(m) ((m) == 0x21 || (m) == 0x22 || (m) == 0x25)
#define IS_B1(m) ((m) == 0x2B || (m) == 0x2C || (m) == 0x28)

void sithVehicleControls_PuppetCallback(SithThing *pPuppetThing, s32 track, s32 markerType) {
    SithVec3Padded v;
    s32 *flags = &pPuppetThing->flags3U.flags3_s;

    if (pPuppetThing->puppet_mode_view.mode_code_u8_field_155 == 0) {
        return;
    }

    if (markerType == 0x18) {
        sithFX_CreateRipple(pPuppetThing, 0.02f);
        sithPuppet_DefaultCallback(pPuppetThing, track, 0x18);
        return;
    } else if (markerType == 0x19) {
        sithFX_CreateRipple(pPuppetThing, 0.04f);
        sithPuppet_DefaultCallback(pPuppetThing, track, 0x19);
        return;
    } else if (markerType == 0x1A) {
        sithFX_CreateRipple(pPuppetThing, 0.06f);
        sithPuppet_DefaultCallback(pPuppetThing, track, 0x1A);
        return;
    } else if (markerType == 0x1B) {
        sithFX_CreateRipple(pPuppetThing, 0.08f);
        sithPuppet_DefaultCallback(pPuppetThing, track, 0x1B);
        return;
    } else if (markerType == 0x1C) {
        sithFX_CreateRipple(pPuppetThing, 0.1f);
        sithPuppet_DefaultCallback(pPuppetThing, track, 0x1C);
        return;
    } else if (markerType == 0x1D) {
        sithFX_CreateRipple(pPuppetThing, 0.12f);
        sithPuppet_DefaultCallback(pPuppetThing, track, 0x1D);
        return;
    } else if (markerType == 0x1E) {
        sithFX_CreateRipple(pPuppetThing, 0.14f);
        sithPuppet_DefaultCallback(pPuppetThing, track, 0x1E);
        return;
    } else if (markerType == 0x20) {
        if (pPuppetThing->flagsU.flags & SITH_TF_DYING) {
            sithFX_CreateRaftRipple(pPuppetThing, 0);
        } else {
            sithVehicleControls_raftPaddleState.bRowing = 1;
            sithVehicleControls_raftPaddleState.secRowStartTime = time_accum_f;
            sithFX_CreateRowWaterFx(pPuppetThing, time_accum_f);
            sithVehicleControls_UpdateRaftPaddleSoundFx(pPuppetThing);
        }
        sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
        return;
    } else if (markerType == 0x21) {
        sithVehicleControls_raftPaddleState.bRowing = 0;
        sithPuppet_DefaultCallback(pPuppetThing, track, 0x21);
        return;
    } else if (markerType == 0x0F) {
        if (IS_A1(pPuppetThing->moveStatusU.moveStatus)) {
            goto do_a;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT) {
            goto do_a;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_TURN_LEFT) {
            goto do_a;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_TURN_RIGHT) {
do_a:
            if (pPuppetThing->moveStatusU.moveStatus != sithVehicleControls_raftPaddleState.moveStatus) {
                pPuppetThing->moveStatusU.moveStatus = (u8)sithVehicleControls_raftPaddleState.moveStatus;
                sithVehicleControls_PlayPuppetMode(pPuppetThing, sithVehicleControls_raftPaddleState.puppetSubmode);
            }
        } else if (IS_B1(pPuppetThing->moveStatusU.moveStatus)) {
            goto do_b;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT) {
            goto do_b;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT) {
            goto do_b;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT) {
do_b:
            pPuppetThing->moveStatusU.moveStatus = (u8)sithVehicleControls_raftPaddleState.moveStatus;
            sithVehicleControls_PlayPuppetMode(pPuppetThing, sithVehicleControls_raftPaddleState.puppetSubmode);
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_UNBOARD_PENDING) {
            sithVehicleControls_PlayPuppetMode(pPuppetThing, sithVehicleControls_raftPaddleState.puppetSubmode);
        }
        sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
        return;
    } else {
        if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_UNBOARD_PENDING) {
            if (markerType == 0) {
                pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_UNBOARD_START;
                sithPuppet_DefaultCallback(pPuppetThing, track, 0);
                return;
            }
        }
        if (IS_B1(pPuppetThing->moveStatusU.moveStatus)) {
            goto do_b2;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT) {
            goto do_b2;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT) {
            goto do_b2;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT) {
do_b2:
            if (markerType == 0 && pPuppetThing->moveStatusU.moveStatus != sithVehicleControls_raftPaddleState.moveStatus) {
                pPuppetThing->moveStatusU.moveStatus = (u8)sithVehicleControls_raftPaddleState.moveStatus;
                sithVehicleControls_PlayPuppetMode(pPuppetThing, sithVehicleControls_raftPaddleState.puppetSubmode);
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            return;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_LAND) {
            if (markerType == 0) {
                pPuppetThing->puppet_mode_view.mode_code_u8_field_155 = 0;
                if (*flags & 0x02000000) {
                    pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_STILL;
                    sithVehicleControls_PlayPuppetMode(pPuppetThing, SITHPUPPETSUBMODE_STAND);
                    return;
                }
                pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
                return;
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            return;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_BOARDING) {
            if (markerType == 0) {
                pPuppetThing->puppet_mode_view.mode_code_u8_field_155 = 0;
                sithCog_ThingSendMessageEx(pPuppetThing, 0, SITHCOG_MSG_CALLBACK, 0, 0x16, 0, 0);
                sithCog_ThingSendMessageEx(pPuppetThing, 0, SITHCOG_MSG_CALLBACK, 0, 0x1E, 0, 0);
                pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_STILL;
                sithVehicleControls_SendMessageUser1(pPuppetThing);
            } else if (markerType == 0xE) {
                v.x = pPuppetThing->orient.rvec.x;
                v.y = pPuppetThing->orient.lvec.x;
                v.z = pPuppetThing->orient.uvec.x;
                pPuppetThing->physAngVel.y = 67.0f;
                pPuppetThing->physVelX = v.x * -0.04f;
                pPuppetThing->physVelY = v.y * -0.04f;
                pPuppetThing->physVelZ = v.z * -0.04f;
                sithFX_CreateRaftRipple(pPuppetThing, 0);
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            return;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT || pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT) {
            if (markerType == 0) {
                pPuppetThing->puppet_mode_view.mode_code_u8_field_155 = 0;
                sithVehicleControls_ExitRaft(pPuppetThing);
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            return;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_BOARDING) {
            sithSoundClass_PlayModeFirst(pPuppetThing, SITHSOUNDCLASS_STARTMOVE);
            if (markerType == 0) {
                sithVehicleControls_SendMessageUser1(pPuppetThing);
                pPuppetThing->puppet_mode_view.mode_code_u8_field_155 = 0;
                pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_STILL;
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            sithPuppet_PlayMode(pPuppetThing, SITHPUPPETSUBMODE_STAND, 0, 0.0f);
            return;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_UNBOARDING) {
            if (markerType == 0) {
                sithPlayerControls_ExitVehicle(pPuppetThing);
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            return;
        }

        if (*flags & 0x04000000) {
            if (markerType == 0xA) {
                sithSoundClass_PlayModeFirst(pPuppetThing, SITHSOUNDCLASS_DEATH1);
            }
        }

        if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_BOARDING) {
            sithSoundClass_PlayModeFirst(pPuppetThing, SITHSOUNDCLASS_STARTMOVE);
            if (markerType == 0) {
                sithVehicleControls_SendMessageUser1(pPuppetThing);
                pPuppetThing->puppet_mode_view.mode_code_u8_field_155 = 0;
                pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_MINECAR_IDLE;
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            sithPuppet_PlayMode(pPuppetThing, SITHPUPPETSUBMODE_STAND, 0, 0.0f);
            return;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_UNBOARDING_LEFT || pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_UNBOARDING_RIGHT) {
            if (markerType == 0) {
                sithPlayerControls_ExitVehicle(pPuppetThing);
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            return;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_DUCKING) {
            if (markerType == 0xE) {
                pPuppetThing->puppet_mode_view.mode_code_u8_field_155 = 0;
                pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_MINECAR_DUCKED;
                sithVehicleControls_secRaftRowStartTime = time_accum_f;
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            return;
        } else if (pPuppetThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_GETTING_UP) {
            if (markerType == 0) {
                pPuppetThing->puppet_mode_view.mode_code_u8_field_155 = 0;
                pPuppetThing->moveStatusU.moveStatus = SITHPLAYERMOVE_MINECAR_IDLE;
                pPuppetThing->flags3U.flags3_s &= ~SITH_PF_CROUCHING;
            }
            sithPuppet_DefaultCallback(pPuppetThing, track, markerType);
            sithPuppet_PlayMode(pPuppetThing, SITHPUPPETSUBMODE_STAND, 0, 0.0f);
            return;
        }
    }
}
/* --- member 1: sithVehicleControls_TryExitJeep --- */


s32 sithVehicleControls_TryExitJeep(SithThing *actorPtr) {
    SithPhysicsInfo *phys = ((SithPhysicsInfo *)&actorPtr->flags3U.flags3);
    u32 flags;

    if ((actorPtr->flags3U.flags3_s & SITH_PF_JEEP) && (sithVehicleControls_bJeepDismountBlocked == 0)) {
        if ((phys->velocity.x == 0.0f) && (phys->velocity.y == 0.0f) &&
            (phys->velocity.z == 0.0f) && (phys->angularVelocity.x == 0.0f) &&
            (phys->angularVelocity.y == 0.0f) && (phys->angularVelocity.z == 0.0f)) {
            return 9;
        }
        return 0xB;
    }

    flags = actorPtr->flags3U.flags3_s;
    if (flags & 0x01000000) {
        if (input_held_buttons(0) & B_BUTTON) {
            return 0;
        }
        if (sithVehicleControls_bMineCarMoving != 0) {
            return 0xB;
        }
        if (sithVehicleControls_bMineCarRightExitOpen != 0 || sithVehicleControls_bMineCarLeftExitOpen != 0) {
            return 9;
        }
    } else if ((flags & 0x02000000) && (actorPtr->moveStatusU.moveStatus != SITHPLAYERMOVE_RAFT_UNBOARD_START)) {
        u32 res = sithVehicleControls_FindRaftExitSurfacePos(actorPtr, 0.2f, sithVehicleControls_raftExitSurfPosAndPYR, sithVehicleControls_raftExitSurfPosAndPYR + 3);
        sithVehicleControls_raftExitProbeResult = res;
        if (res != 8) {
            sithVehicleControls_bRaftExitBlocked = 0;
            return 9;
        }
        sithVehicleControls_bRaftExitBlocked = 1;
        return 1;
    }

ret_zero:
    return 0;
}

/* --- member 2: sithVehicleControls_ProcessJeepPlayerMove --- */


void sithVehicleControls_ProcessJeepPlayerMove(SithThing *actor, f32 dt)
{
  SithVec3Padded right;
  SithVec3Padded reverseDirVec;
  SithPhysicsInfo *sub = ((SithPhysicsInfo *)&actor->flags3U.flags3);
  f32 speed_mul;
  f32 rightY;
  f32 rightX;
  f32 accel_base;
  f32 fwd_acc;
  f32 back_acc;
  f32 turn_max;
  f32 dot;
  f32 ratio;
  f32 accel_pos;
  f32 accel_neg;
  f32 tmp;
  f32 dv_g;
  f32 z0;
  f32 step_g;
  if ((actor->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_BOARDING) || (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_UNBOARDING))
  {
    return;
  }
  if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH)
  {
    return;
  }
  if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_FALL_DEATH)
  {
    return;
  }
  if (actor->moveStatusU.moveStatus == SITHPLAYERMOVE_JEEP_IMPACT)
  {
    return;
  }
  {
    s16 ms;
    f32 sd;
    f32 st;
    f32 mv;
    f32 mr;
    tmp = sithVehicleControls_jeepMoveSize * 4096.0f;
    sub->height = sithVehicleControls_jeepHeight;
    ms = (s16) ((u32) tmp);
    sd = sithVehicleControls_jeepSurfDrag;
    st = sithVehicleControls_jeepStaticDrag;
    mv = sithVehicleControls_jeepMaxVelocity;
    mr = sithVehicleControls_jeepMaxRotVelocity;
    *(s16 *)&actor->movesizeU.movesize_s = ms;
    sub->speedScale = sd;
    sub->staticDrag = st;
    sub->maxForward = mv;
    sub->maxRotationVelocity = mr;
    (*(s32 *)&sub->flagsU.flags) |= SITH_TF_CLIMB_1M_OVERRIDE;
  }
  if (sithVehicleControls_bJeepDismountBlocked != 0)
  {
    sub->speedScale = sithVehicleControls_jeepForceStopSurfDrag;
    sub->staticDrag = sithVehicleControls_jeepForceStopStaticDrag;
  }
  if ((((sub->velocity.x != 0.0f) || (sub->velocity.y != 0.0f)) || (sub->velocity.z != 0.0f)) && (sithVehicleControls_bJeepDismountBlocked == 0))
  {
    f32 spin = stdMath_NormalizeAngle(((vec3_length(((rdVector3 *)&sub->velocity)) * 4.2441354f) * 360.0f) * dt);
    right.x = actor->orient.rvec.y;
    right.y = actor->orient.lvec.y;
    right.z = actor->orient.uvec.y;
    if ((((sub->velocity.x * right.x) + (sub->velocity.y * right.y)) + (sub->velocity.z * right.z)) < 0.0f)
    {
      spin = -spin;
    }
    F5_PTR(rdVector3, actor->quetz_v1_or_vec3_array_ptr)[sithThing_GetThingJointIndex(actor, 2)].x -= spin;
    F5_PTR(rdVector3, actor->quetz_v1_or_vec3_array_ptr)[sithThing_GetThingJointIndex(actor, 1)].x -= spin;
    F5_PTR(rdVector3, actor->quetz_v1_or_vec3_array_ptr)[sithThing_GetThingJointIndex(actor, 4)].x -= spin;
    F5_PTR(rdVector3, actor->quetz_v1_or_vec3_array_ptr)[sithThing_GetThingJointIndex(actor, 3)].x -= spin;
  }
  if ((input_held_buttons(0) & A_BUTTON) && (vec3_length(((rdVector3 *)&sub->velocity)) > 0.9f))
  {
    speed_mul = sithVehicleControls_jeepBoostAccel;
    accel_base = sithVehicleControls_jeepAccelMaxVelocity;
    if (jeep_move_state_byte_a == 0)
    {
      sithSoundClass_PlayModeFirstEx(actor, SITHSOUNDCLASS_RWALKSNOW, sithVehicleControls_jeepAccelSndVolume);
      jeep_move_state_byte_a = 1;
    }
  }
  else
  {
    speed_mul = sithVehicleControls_jeepAccel;
    accel_base = sub->maxForward;
    jeep_move_state_byte_a = 0;
  }
  {
    f32 turn_base = sub->maxRotationVelocity;
    f32 tmpFlt = sub->speedScale;
    fwd_acc = accel_base * tmpFlt;
    back_acc = (-sithVehicleControls_jeepReverseThrustScale) * tmpFlt;
    accel_pos = sithVehicleControls_jeepBrakeThrust;
    accel_neg = sithVehicleControls_jeepReverseBrakeThrust;
    ratio = vec3_length(((rdVector3 *)&sub->velocity)) * (1.0f / sithVehicleControls_jeepFullTurnSpeed);
    if (ratio < 0.0f)
    {
      ratio = 0.0f;
    }
    else
      if (ratio > 1.0f)
    {
      ratio = 1.0f;
    }
    turn_base *= ratio;
    turn_max = turn_base * sub->speedScale;
  }
  if (((sub->velocity.x != 0.0f) || (sub->velocity.y != 0.0f)) || (sub->velocity.z != 0.0f))
  {
    rightX = actor->orient.rvec.y;
    right.x = rightX;
    rightY = actor->orient.lvec.y;
    right.y = rightY;
    right.z = actor->orient.uvec.y;
    dot = ((rightX * sub->velocity.x) + (rightY * sub->velocity.y)) + (right.z * sub->velocity.z);
  }
  else
  {
    dot = 0.0f;
  }
  if (input_held_buttons(0) & B_BUTTON)
  {
    if (vec3_length(((rdVector3 *)&sub->velocity)) <= 0.2f)
    {
      f32 z = 0.0f;
      sub->velocity.z = z;
      sub->velocity.y = z;
      sub->velocity.x = z;
    }
    {
      f32 vx = sub->angularVelocity.x;
      if (((vx < 0.0f) ? (-vx) : (vx)) <= 3.0f)
      {
        sub->angularVelocity.x = 0.0f;
      }
    }
    {
      f32 vy = sub->angularVelocity.y;
      if (((vy < 0.0f) ? (-vy) : (vy)) <= 3.0f)
      {
        sub->angularVelocity.y = 0.0f;
      }
    }
    {
      f32 vz = sub->angularVelocity.z;
      if (((vz < 0.0f) ? (-vz) : (vz)) <= 3.0f)
      {
        sub->angularVelocity.z = 0.0f;
      }
    }
    if (((((((sub->velocity.x == 0.0f) && (sub->velocity.y == 0.0f)) && (sub->velocity.z == 0.0f)) && (sub->angularVelocity.x == 0.0f)) && (sub->angularVelocity.y == 0.0f)) && (sub->angularVelocity.z == 0.0f)) && (sithVehicleControls_bJeepDismountBlocked == 0))
    {
      sithPlayerControls_bActionHeld = 1;
      reverseDirVec.x = -actor->orient.rvec.x;
      reverseDirVec.y = -actor->orient.lvec.x;
      reverseDirVec.z = -actor->orient.uvec.x;
      if (sithVehicleControls_CanMoveInDirection(actor, &reverseDirVec) != 0)
      {
        sithVehicleControls_FadeJeepMoveSounds(actor);
        sithSoundClass_PlayModeFirst(actor, SITHSOUNDCLASS_STOPMOVE);
        actor->puppet_mode_view.p_thing_sbyte = 1;
        sithPuppet_PlayMode(actor, SITHPUPPETSUBMODE_PULLITEM, (void *) (&sithVehicleControls_PuppetCallback), 0.0f);
        actor->moveStatusU.moveStatus = SITHPLAYERMOVE_JEEP_UNBOARDING;
        sithVehicleControls_sendActivateMessage(actor);
        return;
      }
      sithSoundClass_PlayVoiceModeRandom(actor, SITHSOUNDCLASS_LRUNSNOW);
    }
    sithVehicleControls_bJeepDismountBlocked = 1;
    sub->thrust.y = 0.0f;
  }
  else
  {
    sithVehicleControls_bJeepDismountBlocked = 0;
  }
  if (input_held_buttons(0) & A_BUTTON)
  {
    if ((dot >= 0.0f) && (sithVehicleControls_bJeepDismountBlocked == 0))
    {
      f32 next_v;
      if (jeep_move_state_byte_b == 0)
      {
        sithSoundClass_PlayModeFirstEx(actor, SITHSOUNDCLASS_RWALKSNOW, sithVehicleControls_jeepAccelSndVolume);
      }
      jeep_move_state_byte_b = 1;
      next_v = sub->thrust.y + ((fwd_acc * dt) * speed_mul);
      sub->thrust.y = next_v;
      if (fwd_acc < next_v)
      {
        sub->thrust.y = fwd_acc;
      }
    }
    else
    {
      sithVehicleControls_bJeepDismountBlocked = 1;
      sub->thrust.y = 0.0f;
    }
  }
  else
    if ((input_held_buttons(0) & Z_TRIG) || (input_held_buttons(0) & R_TRIG))
  {
    if ((dot <= 0.0f) && (sithVehicleControls_bJeepDismountBlocked == 0))
    {
      f32 next_v = sub->thrust.y + ((back_acc * dt) * speed_mul);
      sub->thrust.y = next_v;
      if (next_v < back_acc)
      {
        sub->thrust.y = back_acc;
      }
    }
    else
    {
      sithVehicleControls_bJeepDismountBlocked = 1;
      sub->thrust.y = 0.0f;
    }
  }
  else
  {
    step_g = 0.0f;
    if (dot < step_g)
    {
      dv_g = (accel_neg * 0.5f) * dt;
      if (sub->thrust.y < (-dv_g))
      {
        sub->thrust.y = sub->thrust.y + dv_g;
      }
      else
      {
        sub->thrust.y = step_g;
      }
    }
    else
      if (dot > step_g)
    {
      dv_g = (accel_pos * 0.5f) * dt;
      if ((-dv_g) < sub->thrust.y)
      {
        sub->thrust.y = sub->thrust.y + dv_g;
      }
      else
      {
        sub->thrust.y = step_g;
      }
    }
    jeep_move_state_byte_b = 0;
  }
  if (actor->moveStatusU.moveStatus != SITHPLAYERMOVE_JEEP_AIRBORNE)
  {
    if (((sub->velocity.x != 0.0f) || (sub->velocity.y != 0.0f)) || (sub->velocity.z != 0.0f))
    {
      dv_g = actor->orient.rvec.y;
      right.x = dv_g;
      rightY = actor->orient.lvec.y;
      right.y = rightY;
      rightX = actor->orient.uvec.y;
      right.z = rightX;
      if (cached_dot_vec_x_f > 0.2f)
      {
        z0 = 0.0f;
        if (z0 <= (((right.x * sub->velocity.x) + (right.y * sub->velocity.y)) + (right.z * sub->velocity.z)))
        {
          step_g = turn_max * dt;
          step_g = step_g * sithVehicleControls_jeepRotThrustScale;
          sub->rotThrust.y -= step_g;
        }
        else
        {
          step_g = turn_max * dt;
          goto add_2c;
        }
      }
      else
        if (cached_dot_vec_x_f < (-0.2f))
      {
        z0 = 0.0f;
        if (z0 <= (((right.x * sub->velocity.x) + (right.y * sub->velocity.y)) + (right.z * sub->velocity.z)))
        {
          step_g = turn_max * dt;
          add_2c:
          step_g = step_g * sithVehicleControls_jeepRotThrustScale;
          sub->rotThrust.y += step_g;
        }
        else
        {
          step_g = turn_max * dt;
          step_g = step_g * sithVehicleControls_jeepRotThrustScale;
          sub->rotThrust.y -= step_g;
        }
      }
      else
      {
        f32 z;
        f32 abs_step;
        step_g = sithVehicleControls_jeepRotDecel * dt;
        sub->rotThrust.y = 0.0f;
        z = sub->rotThrust.y;
        abs_step = (step_g < z) ? (-step_g) : (step_g);
        if (((sub->angularVelocity.y < z) ? (-sub->angularVelocity.y) : (sub->angularVelocity.y)) <= abs_step)
        {
          sub->angularVelocity.y = 0.0f;
        }
        else
          if (sub->angularVelocity.y < 0.0f)
        {
          f32 neg = -step_g;
          sub->angularVelocity.y -= neg;
        }
        else
        {
          sub->angularVelocity.y -= step_g;
        }
      }
    }
  }
  {
    f32 t = sub->rotThrust.y;
    f32 scaled;
    f32 clamped;
    if (sithPlayerControls_vecStickInput < 0.0f)
    {
      scaled = t * (-sithPlayerControls_vecStickInput);
    }
    else
    {
      scaled = t * sithPlayerControls_vecStickInput;
    }
    sub->rotThrust.y = scaled;
    clamped = -turn_max;
    if (!(scaled < clamped))
    {
      if (!(turn_max < scaled))
      {
        clamped = scaled;
      }
      else
      {
        clamped = turn_max;
      }
    }
    sub->rotThrust.y = clamped;
  }
}
/* --- member 3: sithVehicleControls_CanMoveInDirection --- */


u8 sithVehicleControls_CanMoveInDirection(SithThing *pThing, rdVector3 *pDirVec)
{
  SithVec3Padded pos;
  SithVec3Padded vec;
  SithVec3Padded hit_norm;
  Rs3dDrawSlot *slot;
  void *cull;
  u8 ok;
  s32 flags;
  ok = 1;
  flags = 0x200;
  sithCollision_SearchForCollisions(F5_PTR(void, pThing->inSector.pInSector), pThing, (SithVec3Padded *) (((rdVector3 *)&pThing->pos)), pDirVec, sithVehicleControls_canMoveProbeDist, sithVehicleControls_canMoveProbeRadius, flags);
  while ((slot = sithCollision_PopStack()) != NULL)
  {
    u8 flags = slot->hit_kind_view.kind;
    if (flags & 1)
    {
      if (pThing != ((SithThing *)slot->hit_actor_view.actor)) {
          ok = 0;
      }
    }
    else
      if (!(flags & 0x20))
    {
      if ((flags & 0x40) == 0) {
          ok = 0;
      }
    }
  }

  rs3d_draw_slot_idx--;
  if (ok == 0)
  {
    return 0;
  }
  vec.x = 0.0f;
  vec.y = 0.0f;
  vec.z = -1.0f;
  pos.x = pThing->pos.x + (pDirVec->x * sithVehicleControls_canMoveProbeDist);
  pos.y = pThing->pos.y + (pDirVec->y * sithVehicleControls_canMoveProbeDist);
  pos.z = pThing->pos.z + (pDirVec->z * sithVehicleControls_canMoveProbeDist);
  cull = sithCollision_FindSectorAtThing(F5_PTR(void, pThing->inSector.pInSector), ((rdVector3 *)&pThing->pos), &pos, vec.x);
  if (cull == NULL)
  {
    return 0;
  }
  ok = 0;
  flags = 0x200;
  sithCollision_SearchForCollisions(cull, (void *) 0, &pos, &vec, sithPhysics_GetThingHeight(pThing) + 0.005f, 0.001f, flags);
  while ((slot = sithCollision_PopStack()) != NULL)
  {
    u8 flags = slot->hit_kind_view.kind;
    if (flags & 1)
    {
      if (pThing != ((SithThing *)slot->hit_actor_view.actor))
      {
        ok = 0;
        break;
      }
    }
    else
      if (flags & 2)
    {
      u32 idx = ((SithSurfRec *)slot->hit_surf_view.surf)->norm_idx & 0x3FFF;
      SithWpNorm *tri = (SithWpNorm *)((idx * 6) + (u32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals));
      hit_norm.x = ((f32) tri->x) * 6.1035156e-05f;
      hit_norm.y = ((f32) tri->y) * 6.1035156e-05f;
      hit_norm.z = ((f32) tri->z) * 6.1035156e-05f;
      if (slot->hit_kind_view.kind & 4)
      {
        if (hit_norm.z >= 0.89f)
        {
          ok = 1;
        }
        else
        {
          ok = 0;
          break;
        }
      }
    }
  }

  rs3d_draw_slot_idx--;
  return ok;
}
/* --- member 4: sithPlayerControls_ExitVehicle --- */


void sithPlayerControls_ExitVehicle(SithThing *pThing) {
    SithVec3Padded pos;
    SithMat3Slot mtx;
    SithVec3Padded vA;
    SithVec3Padded vE;
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    f32 z_off;
    SithThing *act;
    s32 cmd;
    s32 old_f24;
    s32 diff;
    u8 saved_accum;

    sithCog_ThingSendMessageEx(pThing, pThing, SITHCOG_MSG_USER1, 0, 0, 0, 0);
    sithInventory_SetSwimmingInventory(pThing, 1);

    pos.x = pThing->pos.x;
    pos.y = pThing->pos.y;
    pos.z = pThing->pos.z;

    if (pThing->moveStatusU.moveStatus == 0x31) {
        vA.x = pThing->orient.rvec.z;
        vA.y = pThing->orient.lvec.z;
        vA.z = pThing->orient.uvec.z;

        vE.x = pThing->orient.rvec.y;
        vE.y = pThing->orient.lvec.y;
        vE.z = pThing->orient.uvec.y;

        vecBuf0.x = pThing->orient.rvec.x;
        vecBuf0.y = pThing->orient.lvec.x;
        vecBuf0.z = pThing->orient.uvec.x;

        pos.x += vecBuf0.x * -0.08f;
        pos.y += vecBuf0.y * -0.08f;
        pos.z += vecBuf0.z * -0.08f;

        vE.x = -vE.x;
        vE.y = -vE.y;
        vE.z = -vE.z;

        mtx.m[0][2] = vA.x;
        mtx.m[1][2] = vA.y;
        mtx.m[2][2] = vA.z;

        mtx.m[0][1] = vecBuf0.x;
        mtx.m[1][1] = vecBuf0.y;
        mtx.m[2][1] = vecBuf0.z;

        mtx.m[0][0] = vE.x;
        mtx.m[1][0] = vE.y;
        mtx.m[2][0] = vE.z;

        z_off = ((f32)(s32)F5_PTR(SithModelInfo, ((SithThing *)g_sithPlayerControls_pBoardedVehicleThing)->aux88U.aux88p)->height * F5_INV_FX8_F) - sithPhysics_GetThingHeight(pThing);
    } else if (pThing->moveStatusU.moveStatus == 0x32) {
        vecBuf0.x = pThing->orient.rvec.z;
        vecBuf0.y = pThing->orient.lvec.z;
        vecBuf0.z = pThing->orient.uvec.z;

        vE.x = pThing->orient.rvec.y;
        vE.y = pThing->orient.lvec.y;
        vE.z = pThing->orient.uvec.y;

        vA.x = -pThing->orient.rvec.x;
        vA.y = -pThing->orient.lvec.x;
        vA.z = -pThing->orient.uvec.x;

        mtx.m[0][2] = vecBuf0.x;
        mtx.m[1][2] = vecBuf0.y;
        mtx.m[2][2] = vecBuf0.z;

        mtx.m[0][0] = vE.x;
        mtx.m[1][0] = vE.y;
        mtx.m[2][0] = vE.z;

        mtx.m[0][1] = vA.x;
        mtx.m[1][1] = vA.y;
        mtx.m[2][1] = vA.z;

        pos.x += pThing->orient.rvec.x * 0.08f;
        pos.y += pThing->orient.lvec.x * 0.08f;
        pos.z += pThing->orient.uvec.x * 0.08f;
        z_off = ((f32)(s32)F5_PTR(SithModelInfo, ((SithThing *)g_sithPlayerControls_pBoardedVehicleThing)->aux88U.aux88p)->height * F5_INV_FX8_F) - sithPhysics_GetThingHeight(pThing);
    } else {
        vecBuf1.x = pThing->orient.rvec.x;
        vecBuf1.y = pThing->orient.lvec.x;
        vecBuf1.z = pThing->orient.uvec.x;

        vA.x = pThing->orient.rvec.y;
        vA.y = pThing->orient.lvec.y;
        vA.z = pThing->orient.uvec.y;

        pos.x += vecBuf1.x * -0.12f;
        pos.y += vecBuf1.y * -0.12f;
        pos.z += vecBuf1.z * -0.12f;

        vecBuf0.x = def_plane_nrm_x.y * vA.z - def_plane_nrm_x.z * vA.y;
        vecBuf0.y = def_plane_nrm_x.z * vA.x - def_plane_nrm_x.x * vA.z;
        vecBuf0.z = def_plane_nrm_x.x * vA.y - def_plane_nrm_x.y * vA.x;
        vec3_normalize(&vecBuf0);

        vE.x = vecBuf0.y * def_plane_nrm_x.z - vecBuf0.z * def_plane_nrm_x.y;
        vE.y = vecBuf0.z * def_plane_nrm_x.x - vecBuf0.x * def_plane_nrm_x.z;
        vE.z = vecBuf0.x * def_plane_nrm_x.y - vecBuf0.y * def_plane_nrm_x.x;
        vec3_normalize(&vE);

        z_off = 0.0f;

        mtx.m[0][2] = def_plane_nrm_x.x;
        mtx.m[1][2] = def_plane_nrm_x.y;
        mtx.m[2][2] = def_plane_nrm_x.z;

        mtx.m[0][1] = vecBuf0.x;
        mtx.m[1][1] = vecBuf0.y;
        mtx.m[2][1] = vecBuf0.z;

        mtx.m[0][0] = vE.x;
        mtx.m[1][0] = vE.y;
        mtx.m[2][0] = vE.z;

        while (F5_PTR(SithThing, pThing->pAttachedThing) != NULL) {
            SithThing *child = F5_PTR(SithThing, pThing->pAttachedThing);
            u16 flags = child->attachFlags;
            sithThing_DetachThing(child);
            sithThing_AttachThingToThing(child, (SithThing *)g_sithPlayerControls_pBoardedVehicleThing);
            flags = (flags >> 3) & 1;
            child->attachFlags |= flags;
        }
    }

    act = (SithThing *)actor_rec_ptr_arr[0];
    act->alpha = 0xFF;
    cmd = sithCollision_FindSectorAtThing(F5_PTR(void, pThing->inSector.pInSector), &pThing->pos, &pos, 0.0f);
    old_f24 = pThing->inSector.sectorIndex;
    diff = (cmd != old_f24);
    saved_accum = sithPlayer_curActorSlotIdx;
    if (diff) {
        sithCog_SectorSendMessageEx(old_f24, pThing, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
    }
    sithPlayer_HidePlayer(saved_accum);
    act->health = pThing->health;
    if (pThing->flags2U.flags2 & 8) {
        act->flags2U.flags2 |= 8;
    } else {
        act->flags2U.flags2 &= ~8;
    }
    if (pThing->flags2U.flags2 & 0x2000) {
        act->flags2U.flags2 |= 0x2000;
    } else {
        act->flags2U.flags2 &= ~0x2000;
    }
    sithThing_ExitSector(act);
    sithPlayer_SetLocalPlayer(0);
    sithPlayer_ShowPlayer(0);
    sithThing_SetPosAndOrient(act, &pos, &mtx);
    sithCog_ThingSendMessageEx((SithThing *)g_sithPlayerControls_pBoardedVehicleThing, pThing, SITHCOG_MSG_UNBOARDED, 0, 0, 0, 0);
    sithThing_EnterSector(act, cmd, 1, !diff);
    act->moveStatusU.moveStatus = 0;
    sithPuppet_SetArmedMode(act, 0);
    sithCamera_SetCameraFocus(&player_camera_records_base, act, 0);
    sithCamera_SetCameraFocus(&player_camera_records_base - 0x7FE, act, 0);
    sithPhysics_FindFloor(act, 1);
    act->alpha = 0xFF;
    sithThing_ExitSector((SithThing *)g_sithPlayerControls_pBoardedVehicleThing);
    pos.x = pThing->pos.x;
    pos.y = pThing->pos.y;
    pos.z = pThing->pos.z + z_off;
    sithThing_SetPosAndOrient((SithThing *)g_sithPlayerControls_pBoardedVehicleThing, &pos, &pThing->orient);
    sithThing_EnterSector((SithThing *)g_sithPlayerControls_pBoardedVehicleThing, old_f24, 1, 1);
    {
        SithThing *obj = (SithThing *)g_sithPlayerControls_pBoardedVehicleThing;
        g_sithPlayerControls_pBoardedVehicleThing = 0;
        *(u32 *)&obj->flagsU.flags &= ~0x80000;
    }
}
/* --- member 5: sithVehicleControls_ProcessRaftPlayerMove --- */


void sithVehicleControls_ProcessRaftPlayerMove(SithThing *pThing, f32 secDeltaTime) {
    SithVec3Padded orientVecA;
    SithVec3Padded crossOrientVec;
    SithVec3Padded raftAxisVec;
    SithPhysicsInfo *phys;
    f32 maxThrust;
    f32 raftRotThrust;
    f32 reverseThrust;
    s32 dir_btn;
    s32 dir_stick;
    s32 inputComboIdx;
    s32 paddleStateRow;

    phys = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
    maxThrust = pThing->maxThrust;
    raftRotThrust = sithVehicleControls_raftRotThrust;
    reverseThrust = -maxThrust * 0.5f;

    if (sithVehicleControls_raftPaddleState.velocity <= 0.0f && sithVehicleControls_raftWakeMinSpeed <= vec3_length(&phys->velocity) && (s32)pThing->entry_flags_word >= 3) {
        sithFX_CreateRaftWake(pThing);
        sithVehicleControls_raftPaddleState.velocity = sithVehicleControls_raftWakeInterval;
    } else if (sithVehicleControls_raftPaddleState.velocity > 0.0f) {
        sithVehicleControls_raftPaddleState.velocity -= vec3_length(&phys->velocity) * secDeltaTime;
    } else if (sithVehicleControls_raftPaddleState.velocity < 0.0f) {
        sithVehicleControls_raftPaddleState.velocity = 0.0f;
    }

    if (sithVehicleControls_raftPaddleState.bRowing != 0) {
        sithFX_CreateRowWaterFx(pThing, sithVehicleControls_raftPaddleState.secRowStartTime);
    }

    if (input_held_buttons(0U) & A_BUTTON) {
        dir_btn = 1;
    } else if (input_held_buttons(0U) & Z_TRIG) {
        dir_btn = 2;
    } else if (input_held_buttons(0U) & R_TRIG) {
        dir_btn = 2;
    } else if (!(input_held_buttons(0U) & B_BUTTON) || sithVehicleControls_bRaftExitBlocked == 0) {
        dir_btn = 0;
    } else {
        dir_btn = 2;
    }

    if (cached_dot_vec_x_f < -0.2f) {
        dir_stick = 1;
    } else if (cached_dot_vec_x_f > 0.2f) {
        dir_stick = 2;
    } else {
        dir_stick = 0;
    }

    inputComboIdx = dir_stick * 3 + dir_btn;
    switch (pThing->moveStatusU.moveStatus) {
    case SITHPLAYERMOVE_FALLING:
    case SITHPLAYERMOVE_LAND:
    case SITHPLAYERMOVE_RAFT_UNBOARD_PENDING:
    case SITHPLAYERMOVE_RAFT_BOARDING:
    case SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT:
    case SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT:
    case SITHPLAYERMOVE_RAFT_UNBOARD_START:
        break;
    default:
        if ((input_held_buttons(0U) & B_BUTTON) && sithPlayerControls_bActionHeld == 0 && sithVehicleControls_bRaftExitBlocked == 0) {
            sithPlayerControls_bActionHeld = 1;
            if (sithVehicleControls_raftExitProbeResult != 8) {
                f32 t = (f32)(s32)pThing->movesizeU.movesize * F5_INV_FX12_F;
                sithVehicleControls_raftPaddleState.secUnboardTime = 0.0f;
                sithVehicleControls_raftPaddleState.moveSize = t;
                pThing->movesizeU.movesize = (u16)(u32)(t * 0.5f * 4096.0f);
                sithPhysics_ResetThingMovement(pThing);
                sithVehicleControls_bMineCarLeftExitOpen = 1;
                sithCog_ThingSendMessageEx(pThing, pThing, SITHCOG_MSG_USER0, 0U, 0U, 0U, 0U);
                sithCamera_bCutsceneDisabled = 0;
                switch (pThing->moveStatusU.moveStatus) {
                case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT:
                case SITHPLAYERMOVE_RAFT_TURN_LEFT:
                case SITHPLAYERMOVE_RAFT_PADDLE_BACK_LEFT:
                case SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT:
                case SITHPLAYERMOVE_RAFT_PADDLERIGHT_STARTPADDLE_LEFT:
                    sithVehicleControls_raftPaddleState.moveStatus = SITHPLAYERMOVE_RAFT_ENDPADDLE_LEFT;
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_UNBOARD_PENDING;
                    sithVehicleControls_raftPaddleState.puppetSubmode = 0x2C;
                    break;
                case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT:
                case SITHPLAYERMOVE_RAFT_TURN_RIGHT:
                case SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT:
                case SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT:
                case SITHPLAYERMOVE_RAFT_PADDLE_LEFT_STARTPADDLE_RIGHT:
                    sithVehicleControls_raftPaddleState.moveStatus = SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT;
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_UNBOARD_PENDING;
                    sithVehicleControls_raftPaddleState.puppetSubmode = 0x2D;
                    break;
                case SITHPLAYERMOVE_RAFT_STILL:
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_UNBOARD_START;
                    break;
                default:
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_UNBOARD_PENDING;
                    sithVehicleControls_raftPaddleState.moveStatus = SITHPLAYERMOVE_RAFT_UNBOARD_START;
                    break;
                }
            } else {
                sithSoundClass_PlayVoiceModeRandom(pThing, SITHSOUNDCLASS_LRUNSNOW);
            }
        }
        break;
    }

    paddleStateRow = 0;
    switch (pThing->moveStatusU.moveStatus) {
    case SITHPLAYERMOVE_RAFT_BOARDING:
        sithVehicleControls_raftPaddleState.moveStatus = SITHPLAYERMOVE_RAFT_STILL;
        break;
    case SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT:
    case SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT:
        break;
    case SITHPLAYERMOVE_RAFT_UNBOARD_PENDING:
    case SITHPLAYERMOVE_RAFT_UNBOARD_START:
        sithVehicleControls_raftPaddleState.secUnboardTime += secDeltaTime;
        if (sithVehicleControls_raftPaddleState.secUnboardTime >= sithVehicleControls_raftUnboardTimeout) {
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_STILL;
            pThing->movesizeU.movesize = (u16)(u32)(sithVehicleControls_raftPaddleState.moveSize * 4096.0f);
            sithCog_ThingSendMessageEx(pThing, pThing, SITHCOG_MSG_USER1, 0U, 0U, 0U, 0U);
        } else if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_UNBOARD_START) {
            f32 dx, dy, dz, ax, ay, az, dot;
            orientVecA.x = pThing->orient.rvec.z;
            orientVecA.y = pThing->orient.lvec.z;
            orientVecA.z = pThing->orient.uvec.z;
            dx = sithVehicleControls_raftPaddleState.exitSurfPos.x - pThing->pos.x;
            dy = sithVehicleControls_raftPaddleState.exitSurfPos.y - pThing->pos.y;
            dz = sithVehicleControls_raftPaddleState.exitSurfPos.z - pThing->pos.z;
            ax = pThing->orient.rvec.x;
            ay = pThing->orient.lvec.x;
            az = pThing->orient.uvec.x;
            dot = ax * sithVehicleControls_raftPaddleState.exitSurfPYR.x + ay * sithVehicleControls_raftPaddleState.exitSurfPYR.y + az * sithVehicleControls_raftPaddleState.exitSurfPYR.z;
            raftAxisVec.x = ax;
            raftAxisVec.y = ay;
            raftAxisVec.z = az;
            if (sqrtf(dx * dx + dy * dy + dz * dz) <= sithVehicleControls_raftExitReachDist && ((dot < 0.0f) ? (-dot > sithVehicleControls_raftExitAlignDot) : (dot > sithVehicleControls_raftExitAlignDot))) {
                pThing->movesizeU.movesize = (u16)(u32)(sithVehicleControls_raftPaddleState.moveSize * 4096.0f);
                sithPhysics_ResetThingMovement(pThing);
                if (dot < 0.0f) {
                    sithVehicleControls_PlayPuppetMode(pThing, SITHPUPPETSUBMODE_HOPRIGHT);
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT;
                    raftAxisVec.x = -sithVehicleControls_raftPaddleState.exitSurfPYR.x;
                    raftAxisVec.y = -sithVehicleControls_raftPaddleState.exitSurfPYR.y;
                    raftAxisVec.z = -sithVehicleControls_raftPaddleState.exitSurfPYR.z;
                    pThing->orient.rvec.x = raftAxisVec.x;
                    pThing->orient.lvec.x = raftAxisVec.y;
                    pThing->orient.uvec.x = raftAxisVec.z;
                } else {
                    sithVehicleControls_PlayPuppetMode(pThing, SITHPUPPETSUBMODE_HOPLEFT);
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT;
                    pThing->orient.rvec.x = sithVehicleControls_raftPaddleState.exitSurfPYR.x;
                    pThing->orient.lvec.x = sithVehicleControls_raftPaddleState.exitSurfPYR.y;
                    pThing->orient.uvec.x = sithVehicleControls_raftPaddleState.exitSurfPYR.z;
                }
                crossOrientVec.x = orientVecA.y * raftAxisVec.z - orientVecA.z * raftAxisVec.y;
                crossOrientVec.y = orientVecA.z * raftAxisVec.x - orientVecA.x * raftAxisVec.z;
                crossOrientVec.z = orientVecA.x * raftAxisVec.y - orientVecA.y * raftAxisVec.x;
                vec3_normalize(&crossOrientVec);
                pThing->orient.rvec.y = crossOrientVec.x;
                pThing->orient.lvec.y = crossOrientVec.y;
                pThing->orient.uvec.y = crossOrientVec.z;
                sithCog_ThingSendMessageEx(pThing, NULL, SITHCOG_MSG_CALLBACK, 0U, 0x15U, 0U, 0U);
                sithCog_ThingSendMessageEx(pThing, NULL, SITHCOG_MSG_CALLBACK, 0U, 0x1EU, 0U, 0U);
            }
        }
        break;
    case SITHPLAYERMOVE_RAFT_STILL:
        {
        s32 tbl[9] = { 99, 38, 38, 37, 38, 37, 38, 37, 38 };
        
        if (sith_vehicle_controls_raft_table[inputComboIdx] != 0x63) {
            pThing->moveStatusU.moveStatus = (u8)sith_vehicle_controls_raft_table[inputComboIdx];
        }
        if (tbl[inputComboIdx] != 0x63) {
            sithVehicleControls_PlayPuppetMode(pThing, tbl[inputComboIdx]);
        }
        break;
    }
    case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT:
        paddleStateRow = 1;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT:
        paddleStateRow = 2;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_BACK_LEFT:
        paddleStateRow = 3;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT:
        paddleStateRow = 4;
        break;
    case SITHPLAYERMOVE_RAFT_TURN_LEFT:
    case SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT:
    case SITHPLAYERMOVE_RAFT_PADDLERIGHT_STARTPADDLE_LEFT:
        paddleStateRow = 5;
        break;
    case SITHPLAYERMOVE_RAFT_TURN_RIGHT:
    case SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT:
    case SITHPLAYERMOVE_RAFT_PADDLE_LEFT_STARTPADDLE_RIGHT:
        paddleStateRow = 6;
        break;
    case SITHPLAYERMOVE_RAFT_ENDPADDLE_LEFT:
        sithVehicleControls_raftPaddleState.moveStatus = SITHPLAYERMOVE_RAFT_STILL;
        break;
    case SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT:
        sithVehicleControls_raftPaddleState.moveStatus = SITHPLAYERMOVE_RAFT_STILL;
        break;
    case SITHPLAYERMOVE_LAND:
        sithVehicleControls_raftPaddleState.moveStatus = pThing->moveStatusU.moveStatus;
        break;
    case SITHPLAYERMOVE_FALLING:
        sithCog_ThingSendMessageEx(pThing, NULL, SITHCOG_MSG_CALLBACK, 0U, 0x16U, 0U, 0U);
        pThing->puppet_mode_view.p_thing_sbyte = 0;
        sithVehicleControls_raftPaddleState.moveStatus = pThing->moveStatusU.moveStatus;
        break;
    default:
        pThing->puppet_mode_view.p_thing_sbyte = 0;
        sithVehicleControls_raftPaddleState.moveStatus = pThing->moveStatusU.moveStatus;
        break;
    }

    if (paddleStateRow != 0) {
        sithVehicleControls_raftPaddleState.moveStatus = sith_vehicle_controls_raft_table[paddleStateRow * 9 + inputComboIdx];
    }

    switch (pThing->moveStatusU.moveStatus) {
    case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT:
        if (sithVehicleControls_raftPaddleState.bRowing != 0) {
            if (cached_dot_vec_x_f < -0.2f) {
                phys->rotThrust.y = 0.0f;
            } else if (cached_dot_vec_x_f > 0.2f) {
                phys->rotThrust.y = -raftRotThrust;
            } else {
                phys->rotThrust.y = -raftRotThrust * 0.5f;
            }
            phys->thrust.y = maxThrust;
        }
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT:
        if (sithVehicleControls_raftPaddleState.bRowing != 0) {
            if (cached_dot_vec_x_f > 0.2f) {
                phys->rotThrust.y = 0.0f;
            } else if (cached_dot_vec_x_f < -0.2f) {
                phys->rotThrust.y = raftRotThrust;
            } else {
                phys->rotThrust.y = raftRotThrust * 0.5f;
            }
            phys->thrust.y = maxThrust;
        }
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_BACK_LEFT:
        if (sithVehicleControls_raftPaddleState.bRowing != 0) {
            if (cached_dot_vec_x_f > 0.2f) {
                phys->rotThrust.y = 0.0f;
            } else if (cached_dot_vec_x_f < -0.2f) {
                phys->rotThrust.y = raftRotThrust;
            } else {
                phys->rotThrust.y = raftRotThrust * -0.5f;
            }
            phys->thrust.y = reverseThrust;
        }
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT:
        if (sithVehicleControls_raftPaddleState.bRowing != 0) {
            if (cached_dot_vec_x_f < -0.2f) {
                phys->rotThrust.y = 0.0f;
            } else if (cached_dot_vec_x_f > 0.2f) {
                phys->rotThrust.y = -raftRotThrust;
            } else {
                phys->rotThrust.y = -raftRotThrust * 0.5f;
            }
            phys->thrust.y = reverseThrust;
        }
        break;
    case SITHPLAYERMOVE_RAFT_TURN_LEFT:
        if (sithVehicleControls_raftPaddleState.bRowing != 0) {
            if (cached_dot_vec_x_f < -0.2f) {
                phys->rotThrust.y = raftRotThrust * sithVehicleControls_raftTurnRotScale;
            } else {
                phys->rotThrust.y = 0.0f;
            }
            phys->thrust.y = 0.0f;
        }
        break;
    case SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT:
        phys->rotThrust.y = 0.0f;
        phys->thrust.y = 0.0f;
        break;
    case SITHPLAYERMOVE_RAFT_ENDPADDLE_LEFT:
        phys->rotThrust.y = 0.0f;
        phys->thrust.y = 0.0f;
        break;
    case SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT:
        phys->rotThrust.y = 0.0f;
        phys->thrust.y = 0.0f;
        break;
    case SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT:
        phys->rotThrust.y = 0.0f;
        phys->thrust.y = 0.0f;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLERIGHT_STARTPADDLE_LEFT:
        phys->rotThrust.y = 0.0f;
        phys->thrust.y = 0.0f;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_LEFT_STARTPADDLE_RIGHT:
        phys->rotThrust.y = 0.0f;
        phys->thrust.y = 0.0f;
        break;
    case SITHPLAYERMOVE_RAFT_TURN_RIGHT:
        if (sithVehicleControls_raftPaddleState.bRowing != 0) {
            if (cached_dot_vec_x_f > 0.2f) {
                phys->rotThrust.y = -(raftRotThrust * sithVehicleControls_raftTurnRotScale);
            } else {
                phys->rotThrust.y = 0.0f;
            }
            phys->thrust.y = 0.0f;
        }
        break;
    case SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT:
    case SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT:
        break;
    case SITHPLAYERMOVE_RAFT_UNBOARD_PENDING:
    case SITHPLAYERMOVE_RAFT_UNBOARD_START:
        {
        f32 dx, dy, dz;
        f32 dot_up;
        f32 dot_side;
        crossOrientVec.x = pThing->orient.rvec.y;
        crossOrientVec.y = pThing->orient.lvec.y;
        crossOrientVec.z = pThing->orient.uvec.y;
        orientVecA.x = pThing->orient.rvec.x;
        orientVecA.y = pThing->orient.lvec.x;
        orientVecA.z = pThing->orient.uvec.x;
        dx = sithVehicleControls_raftPaddleState.exitSurfPos.x - pThing->pos.x;
        dy = sithVehicleControls_raftPaddleState.exitSurfPos.y - pThing->pos.y;
        dz = sithVehicleControls_raftPaddleState.exitSurfPos.z - pThing->pos.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) > sithVehicleControls_raftExitReachDist) {
            raftAxisVec.x = dx;
            raftAxisVec.y = dy;
            raftAxisVec.z = dz;
            vec3_normalize(&raftAxisVec);
            dot_side = crossOrientVec.x * raftAxisVec.x + crossOrientVec.y * raftAxisVec.y + crossOrientVec.z * raftAxisVec.z;
            phys->thrust.y = dot_side * sithVehicleControls_raftUnboardThrustScale;
            dot_side = orientVecA.x * raftAxisVec.x + orientVecA.y * raftAxisVec.y + orientVecA.z * raftAxisVec.z;
            phys->thrust.x = dot_side * sithVehicleControls_raftUnboardThrustScale;
        } else {
            f32 z = 0.0f;
            phys->thrust.z = z;
            phys->thrust.y = z;
            phys->thrust.x = z;
            phys->velocity.z = z;
            phys->velocity.y = z;
            phys->velocity.x = z;
        }
        dot_side = sithVehicleControls_raftPaddleState.exitSurfPYR.x * crossOrientVec.x + sithVehicleControls_raftPaddleState.exitSurfPYR.y * crossOrientVec.y + sithVehicleControls_raftPaddleState.exitSurfPYR.z * crossOrientVec.z;
        dot_up = sithVehicleControls_raftPaddleState.exitSurfPYR.x * orientVecA.x + sithVehicleControls_raftPaddleState.exitSurfPYR.y * orientVecA.y + sithVehicleControls_raftPaddleState.exitSurfPYR.z * orientVecA.z;
        if (dot_up >= 0.0f) {
            phys->angularVelocity.y = dot_side * sithVehicleControls_raftUnboardRotScale;
        } else {
            phys->angularVelocity.y = -dot_side * sithVehicleControls_raftUnboardRotScale;
        }
        if (phys->angularVelocity.y < sithVehicleControls_raftUnboardMinRotVel && -sithVehicleControls_raftUnboardMinRotVel < phys->angularVelocity.y) {
            phys->angularVelocity.y = (phys->angularVelocity.y < 0.0f) ? -sithVehicleControls_raftUnboardMinRotVel : sithVehicleControls_raftUnboardMinRotVel;
        }
        break;
    }
    default:
        {
        f32 z = 0.0f;
        phys->rotThrust.z = z;
        phys->rotThrust.y = z;
        phys->rotThrust.x = z;
        phys->thrust.z = z;
        phys->thrust.y = z;
        phys->thrust.x = z;
        break;
    }
    }

    switch (sithVehicleControls_raftPaddleState.moveStatus) {
    case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 8;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 9;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_BACK_LEFT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0x1F;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0x20;
        break;
    case SITHPLAYERMOVE_RAFT_TURN_LEFT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0xA;
        break;
    case SITHPLAYERMOVE_RAFT_TURN_RIGHT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0xB;
        break;
    case SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0x25;
        break;
    case SITHPLAYERMOVE_RAFT_ENDPADDLE_LEFT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0x2C;
        break;
    case SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0x26;
        break;
    case SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0x2D;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLE_LEFT_STARTPADDLE_RIGHT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0x2A;
        break;
    case SITHPLAYERMOVE_RAFT_PADDLERIGHT_STARTPADDLE_LEFT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 0x2B;
        break;
    case SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 7;
        break;
    case SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT:
        sithVehicleControls_raftPaddleState.puppetSubmode = 6;
        break;
    case SITHPLAYERMOVE_RAFT_STILL:
    case SITHPLAYERMOVE_RAFT_UNBOARD_START:
    default:
        sithVehicleControls_raftPaddleState.puppetSubmode = 1;
        break;
    }
}
/* --- member 6: sithVehicleControls_ExitRaft --- */


void sithVehicleControls_ExitRaft(SithThing *pRaftPlayer) {
    F5Vec3fPadded vecBuf0;
    SithMat3Slot mat60;
    F5Vec3fPadded vA0;
    F5Vec3fPadded vE0;
    F5Vec3fPadded vecBuf1;
    F5Vec3fPadded vecBuf2;
    F5Vec3fPadded v1A0;
    f32 h;
    SithThing *player;
    s32 cell;
    s32 changed;
    u8 idx;
    s32 *tbl;

    sithCog_ThingSendMessageEx(pRaftPlayer, pRaftPlayer, SITHCOG_MSG_USER1, 0, 0, 0, 0);
    sithInventory_SetSwimmingInventory(pRaftPlayer, 1);
    sithInventory_SetInventoryDisabled(0x38, 1);

    vecBuf2.x = pRaftPlayer->orient.rvec.y;
    vecBuf2.y = pRaftPlayer->orient.lvec.y;
    vecBuf2.z = pRaftPlayer->orient.uvec.y;

    v1A0.x = pRaftPlayer->orient.rvec.x;
    v1A0.y = pRaftPlayer->orient.lvec.x;
    v1A0.z = pRaftPlayer->orient.uvec.x;

    vA0.x = def_plane_nrm_x.x;
    vA0.y = def_plane_nrm_x.y;
    vA0.z = def_plane_nrm_x.z;

    if (pRaftPlayer->moveStatusU.moveStatus == SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT) {
        vE0.x = vecBuf2.y * vA0.z - vecBuf2.z * vA0.y;
        vE0.y = vecBuf2.z * vA0.x - vecBuf2.x * vA0.z;
        vE0.z = vecBuf2.x * vA0.y - vecBuf2.y * vA0.x;
        vecBuf0.x = pRaftPlayer->pos.x + v1A0.x * -0.1f;
        vecBuf0.y = pRaftPlayer->pos.y + v1A0.y * -0.1f;
        vecBuf0.z = pRaftPlayer->pos.z + v1A0.z * -0.1f;
    } else {
        vE0.x = vA0.y * vecBuf2.z - vA0.z * vecBuf2.y;
        vE0.y = vA0.z * vecBuf2.x - vA0.x * vecBuf2.z;
        vE0.z = vA0.x * vecBuf2.y - vA0.y * vecBuf2.x;
        vecBuf0.x = pRaftPlayer->pos.x + v1A0.x * 0.1f;
        vecBuf0.y = pRaftPlayer->pos.y + v1A0.y * 0.1f;
        vecBuf0.z = pRaftPlayer->pos.z + v1A0.z * 0.1f;
    }

    vec3_normalize(((rdVector3 *)&vE0.x));

    vecBuf1.x = vE0.y * vA0.z - vE0.z * vA0.y;
    vecBuf1.y = vE0.z * vA0.x - vE0.x * vA0.z;
    vecBuf1.z = vE0.x * vA0.y - vE0.y * vA0.x;

    mat60.m[0][2] = vA0.x;
    mat60.m[1][2] = vA0.y;
    mat60.m[2][2] = vA0.z;

    mat60.m[0][1] = vE0.x;
    mat60.m[1][1] = vE0.y;
    mat60.m[2][1] = vE0.z;

    mat60.m[0][0] = vecBuf1.x;
    mat60.m[1][0] = vecBuf1.y;
    mat60.m[2][0] = vecBuf1.z;

    player = (SithThing *)actor_rec_ptr_arr[0];
    h = sithPhysics_GetThingHeight(player);
    vecBuf0.z = vecBuf0.z + (h - sithPhysics_GetThingHeight(pRaftPlayer)) + 0.05f;

    cell = sithCollision_FindSectorAtThing(pRaftPlayer->inSector.pInSector, ((rdVector3 *)&pRaftPlayer->pos), ((rdVector3 *)&vecBuf0.x), 0.0f);
    changed = (cell != pRaftPlayer->inSector.sectorIndex);
    idx = sithPlayer_curActorSlotIdx;
    if (changed) {
        sithCog_SectorSendMessageEx(pRaftPlayer->inSector.sectorIndex, pRaftPlayer, SITHCOG_MSG_EXITED, 0, 0, 0, 0);
    }

    sithPlayer_HidePlayer(idx);
    player->health = pRaftPlayer->health;

    if (pRaftPlayer->flags2U.flags2 & SITH_AF_INVULNERABLE) {
        player->flags2U.flags2 |= SITH_AF_INVULNERABLE;
    } else {
        player->flags2U.flags2 &= ~SITH_AF_INVULNERABLE;
    }

    if (pRaftPlayer->flags2U.flags2 & SITH_AF_POISONED) {
        player->flags2U.flags2 |= SITH_AF_POISONED;
    } else {
        player->flags2U.flags2 &= ~SITH_AF_POISONED;
    }

    sithThing_ExitSector(player);
    sithPlayer_SetLocalPlayer(0);
    sithPlayer_ShowPlayer(0);
    sithThing_SetPosAndOrient(player, ((rdVector3 *)&vecBuf0.x), &mat60);
    sithThing_EnterSector(player, cell, 1, !changed);

    player->moveStatusU.moveStatus = SITHPLAYERMOVE_STILL;
    sithPuppet_SetArmedMode(player, 0);

    tbl = &player_camera_records_base;
    sithCamera_SetCameraFocus(tbl, player, 0);
    sithCamera_SetCameraFocus(tbl - 0x7FE, player, 0);

    sithPhysics_FindFloor(player, 1);
    player->alpha = 0xFF;
    sithCog_ThingSendMessageEx(pRaftPlayer, 0, SITHCOG_MSG_CALLBACK, 0, 0x10, 0, 0);
    sithSoundClass_StopMode(pRaftPlayer, SITHSOUNDCLASS_JUMPWOOD);
}

/* --- member 7: sithVehicleControls_ProcessMineCarPlayerMove --- */


#define FABS(x) ((x) < 0.0f ? -(x) : (x))
#define DEADZONE(x) (FABS(x) > 0.00001f ? (x) : 0.0f)

void sithVehicleControls_ProcessMineCarPlayerMove(SithThing *pThing, f32 secDeltaTime) {
    rdVector3 dir;
    f32 max_fwd_vel;
    f32 max_rev_vel;
    f32 rev_thresh;
    f32 fwd_thresh;
    f32 brake_rate;
    f32 accel_rate;
    f32 turn_timeout;
    f32 rate;
    f32 delta_v;
    f32 cur_v;
    s32 has_input;
    s32 is_accel;
    SithPhysicsInfo *phys;
    SithMineCarState *aux;

    is_accel = 0;
    phys = ((SithPhysicsInfo *)&pThing->flags3U.flags3);
    if (sithPhysics_CreateMineCarUserBlock(pThing) == 0) {
        return;
    }

    aux = &((SithMineCarUserBlock *)pThing->pUserBlock)->state;
    if (((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_BOARDING) | (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_UNBOARDING_RIGHT)) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_UNBOARDING_LEFT)) {
        sithVehicleControls_mineCarMoveCtrl.state = 0;
        sithVehicleControls_mineCarMoveCtrl.lean_state = 0;
        sithVehicleControls_mineCarMoveCtrl.dodge_state = 0;
        return;
    }

    if (sithVehicleControls_mineCarMoveCtrl.state == 0) {
        dir.x = pThing->orient.rvec.x;
        dir.y = pThing->orient.lvec.x;
        dir.z = pThing->orient.uvec.x;
        sithVehicleControls_bMineCarRightExitOpen = sithVehicleControls_CanMoveInDirection(pThing, &dir);
        dir.x = -dir.x;
        dir.y = -dir.y;
        dir.z = -dir.z;
        sithVehicleControls_bMineCarLeftExitOpen = sithVehicleControls_CanMoveInDirection(pThing, &dir);
    } else {
        sithVehicleControls_bMineCarLeftExitOpen = 0;
        sithVehicleControls_bMineCarRightExitOpen = 0;
    }

    if (((phys->velocity.x != 0.0f) || (phys->velocity.y != 0.0f) || (phys->velocity.z != 0.0f)) && (sithVehicleControls_mineCarMoveCtrl.state == 0)) {
        sithVehicleControls_mineCarMoveCtrl.state = 4;
    }

    if (!(input_held_buttons(0) & Z_TRIG) && (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_IDLE)) {
        sithVehicleControls_mineCarMoveCtrl.mode33_ready = 1;
    }

    {
        f32 scale;
        f32 nr;
        f32 base_fwd;

        phys->thrust.x = phys->thrust.z = 0.0f;
        base_fwd = (f32) pThing->base_fwd_speed * 0.1f;
        max_fwd_vel = phys->maxForward * phys->speedScale;
        nr = -phys->maxReverse;
        max_rev_vel = nr * phys->speedScale;
        scale = phys->speedScale + 1.0f;
        has_input = 0;
        accel_rate = pThing->maxThrust;
        turn_timeout = phys->airDrag;
        rate = 0.0f;
        brake_rate = pThing->max_rot_velocity;
        fwd_thresh = base_fwd * scale;
        rev_thresh = nr * scale;
    }

    phys->velocity.x = DEADZONE(phys->velocity.x);
    phys->velocity.y = DEADZONE(phys->velocity.y);
    phys->velocity.z = DEADZONE(phys->velocity.z);

    if ((phys->velocity.x == 0.0f) && (phys->velocity.y == 0.0f) && (phys->velocity.z == 0.0f)) {
        if (sithVehicleControls_mineCarMoveCtrl.state != 1) {
            sithVehicleControls_mineCarMoveCtrl.state = 0;
        }
    }

    if ((sithVehicleControls_mineCarMoveCtrl.lean_state == 0) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_GETTING_UP) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_DUCKING) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_DUCKED)) {
        if (vec3_length(&phys->velocity) > sithVehicleControls_mineCarLeanMinSpeed) {
            if (phys->angularVelocity.y > sithVehicleControls_mineCarLeanStartAngVel) {
                sithVehicleControls_mineCarMoveCtrl.lean_handle = sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_STAND2WALK, 0, 0);
                sithVehicleControls_mineCarMoveCtrl.lean_state = 1;
            } else if (phys->angularVelocity.y < -sithVehicleControls_mineCarLeanStartAngVel) {
                sithVehicleControls_mineCarMoveCtrl.lean_handle = sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_WALK2STAND, 0, 0);
                sithVehicleControls_mineCarMoveCtrl.lean_state = 2;
            }
        }
    } else if (sithVehicleControls_mineCarMoveCtrl.lean_state == 1) {
        if ((phys->angularVelocity.y < sithVehicleControls_mineCarLeanStopAngVel) || (vec3_length(&phys->velocity) < sithVehicleControls_mineCarLeanStopSpeed) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_DUCKING)) {
            sithPuppet_StopKey(pThing->puppetEntriesU.stop_key_s32, sithVehicleControls_mineCarMoveCtrl.lean_handle, 0.15f);
            sithVehicleControls_mineCarMoveCtrl.lean_state = 0;
        }
    } else if (sithVehicleControls_mineCarMoveCtrl.lean_state == 2) {
        if ((phys->angularVelocity.y > -sithVehicleControls_mineCarLeanStopAngVel) || (vec3_length(&phys->velocity) < sithVehicleControls_mineCarLeanStopSpeed) || (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_DUCKING)) {
            sithPuppet_StopKey(pThing->puppetEntriesU.stop_key_s32, sithVehicleControls_mineCarMoveCtrl.lean_handle, 0.15f);
            sithVehicleControls_mineCarMoveCtrl.lean_state = 0;
        }
    }

    if (sithVehicleControls_mineCarMoveCtrl.state == 1) {
        sithVehicleControls_mineCarMoveCtrl.stop_timer += secDeltaTime;
        if (sithVehicleControls_mineCarMoveCtrl.stop_timer > 0.4f) {
            sithVehicleControls_mineCarMoveCtrl.state = 0;
        }
        return;
    }

    if ((pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_DUCKED) && ((time_accum_f - sithVehicleControls_mineCarMoveCtrl.turn_time) > turn_timeout)) {
        sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_SLIDEDOWNBACK, &sithVehicleControls_PuppetCallback, 0);
        pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_MINECAR_GETTING_UP;
        pThing->puppet_mode_view.p_thing_sbyte = 1;
        return;
    }

    if (sithVehicleControls_mineCarMoveCtrl.dodge_state == 0) {
        if (!(input_held_buttons(0) & B_BUTTON)) {
            sithVehicleControls_mineCarMoveCtrl.dodge_state = 1;
        }
    } else if (sithVehicleControls_mineCarMoveCtrl.dodge_state == 1) {
        if ((input_held_buttons(0) & B_BUTTON) && (sithVehicleControls_mineCarMoveCtrl.state < 2U)
            && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_DUCKING) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_GETTING_UP) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_DUCKED)) {
            sithVehicleControls_mineCarMoveCtrl.dodge_state = 3;
            sithVehicleControls_mineCarMoveCtrl.dodge_timer = 0.0f;
            sithPlayerControls_bActionHeld = 1;
        }
    } else if (sithVehicleControls_mineCarMoveCtrl.dodge_state >= 3U) {
        s32 dodge_dir = 0;
        sithVehicleControls_mineCarMoveCtrl.dodge_timer += secDeltaTime;
        if ((sithVehicleControls_mineCarMoveCtrl.dodge_timer >= 0.2f)
            || (cached_dot_vec_x_f < -0.2f)
            || (cached_dot_vec_x_f > 0.2f)
            || !(input_held_buttons(0) & B_BUTTON)) {
            s32 do_dodge = 0;
            if (cached_dot_vec_x_f < -0.2f) {
                if (sithVehicleControls_bMineCarLeftExitOpen != 0) {
                    do_dodge = 1;
                    dodge_dir = 1;
                } else {
                    sithVehicleControls_mineCarMoveCtrl.dodge_state = 4;
                    sithSoundClass_PlayVoiceModeRandom(pThing, SITHSOUNDCLASS_LRUNSNOW);
                }
            } else if (cached_dot_vec_x_f > 0.2f) {
                if (sithVehicleControls_bMineCarRightExitOpen != 0) {
                    do_dodge = 1;
                    dodge_dir = 0;
                } else {
                    sithVehicleControls_mineCarMoveCtrl.dodge_state = 4;
                    sithSoundClass_PlayVoiceModeRandom(pThing, SITHSOUNDCLASS_LRUNSNOW);
                }
            } else if (sithVehicleControls_mineCarMoveCtrl.dodge_state == 3) {
                if (sithVehicleControls_bMineCarLeftExitOpen != 0) {
                    do_dodge = 1;
                    dodge_dir = 1;
                } else if (sithVehicleControls_bMineCarRightExitOpen != 0) {
                    do_dodge = 1;
                    dodge_dir = 0;
                } else {
                    sithVehicleControls_mineCarMoveCtrl.dodge_state = 0;
                    sithSoundClass_PlayVoiceModeRandom(pThing, SITHSOUNDCLASS_LRUNSNOW);
                }
            }

            if (do_dodge != 0) {
                if (dodge_dir != 0) {
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_MINECAR_UNBOARDING_LEFT;
                    sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_STRAFELEFT, &sithVehicleControls_PuppetCallback, 0);
                } else {
                    pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_MINECAR_UNBOARDING_RIGHT;
                    sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_STRAFERIGHT, &sithVehicleControls_PuppetCallback, 0);
                }
                sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_STOPMOVE);
                pThing->puppet_mode_view.p_thing_sbyte = 1;
                sithVehicleControls_mineCarMoveCtrl.dodge_state = 0;
                sithVehicleControls_bMineCarLeftExitOpen = 1;
                sithCog_ThingSendMessageEx(pThing, pThing, SITHCOG_MSG_USER0, 0, 0, 0, 0);
                sithCamera_bCutsceneDisabled = 0;
                return;
            }
            if (!(input_held_buttons(0) & B_BUTTON)) {
                sithVehicleControls_mineCarMoveCtrl.dodge_state = 1;
            }
            return;
        }
    }

    if (sithVehicleControls_mineCarMoveCtrl.dodge_state >= 3U) {
        return;
    }

    if ((input_held_buttons(0) & Z_TRIG) && (sithVehicleControls_mineCarMoveCtrl.mode33_ready != 0)) {
        if (pThing->moveStatusU.moveStatus == SITHPLAYERMOVE_MINECAR_IDLE) {
            sithVehicleControls_mineCarMoveCtrl.mode33_handle = sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_SLIDEDOWNFWD, &sithVehicleControls_PuppetCallback, 0);
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_MINECAR_DUCKING;
            pThing->puppet_mode_view.p_thing_sbyte = 1;
            pThing->flags3U.flags3 |= SITH_PF_CROUCHING;
            sithVehicleControls_mineCarMoveCtrl.mode33_ready = 0;
        }
    } else if ((input_held_buttons(0) & A_BUTTON) || ((input_held_buttons(0) & B_BUTTON) && (phys->thrust.y < 0.0f))) {
        if ((phys->thrust.y < max_fwd_vel) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_DUCKING) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_DUCKED) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_GETTING_UP)
            && (sithVehicleControls_mineCarMoveCtrl.lean_state == 0) && (sithPuppet_IsModeOnTrack(pThing, SITHPUPPETSUBMODE_ACTIVATEHIGH) == 0)) {
            sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_ACTIVATEHIGH, 0, 0);
        }
        has_input = 1;
        if (phys->thrust.y >= 0.0f) {
            is_accel = 1;
            rate = accel_rate;
        } else {
            is_accel = 0;
            rate = brake_rate;
        }
        sithVehicleControls_mineCarMoveCtrl.dodge_state = 0;
    } else if ((input_held_buttons(0) & R_TRIG) || ((input_held_buttons(0) & B_BUTTON) && (phys->thrust.y > 0.0f))) {
        if ((phys->thrust.y > max_rev_vel) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_DUCKING) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_DUCKED) && (pThing->moveStatusU.moveStatus != SITHPLAYERMOVE_MINECAR_GETTING_UP)
            && (sithVehicleControls_mineCarMoveCtrl.lean_state == 0) && (sithPuppet_IsModeOnTrack(pThing, SITHPUPPETSUBMODE_ACTIVATE) == 0)) {
            sithPuppet_PlayForceMoveMode(pThing, SITHPUPPETSUBMODE_ACTIVATE, 0, 0);
        }
        has_input = 1;
        if (phys->thrust.y <= 0.0f) {
            is_accel = 1;
            rate = -accel_rate;
        } else {
            is_accel = 0;
            rate = -brake_rate;
        }
        sithVehicleControls_mineCarMoveCtrl.dodge_state = 0;
    } else {
        if (sithVehicleControls_mineCarMoveCtrl.state == 3) {
            has_input = 1;
            is_accel = 1;
            rate = accel_rate;
            if (!(phys->thrust.y >= 0.0f)) {
                rate = -rate;
            }
        } else if (sithVehicleControls_mineCarMoveCtrl.state == 2) {
            has_input = 1;
            is_accel = 0;
            rate = brake_rate;
            if (phys->thrust.y >= 0.0f) {
                rate = -rate;
            }
        }
    }

    if (has_input != 0) {
        delta_v = rate * secDeltaTime;
        if (is_accel != 0) {
            sithVehicleControls_mineCarMoveCtrl.brake_timer = 0.0f;
            cur_v = phys->thrust.y;
            if ((cur_v < fwd_thresh) & (cur_v > rev_thresh)) {
                sithVehicleControls_mineCarMoveCtrl.state = 3;
            }
            cur_v = DEADZONE(cur_v);
            if (cur_v == 0.0f) {
                phys->thrust.y = delta_v;
            } else {
                cur_v += delta_v;
                if (cur_v > max_fwd_vel) {
                    cur_v = max_fwd_vel;
                } else if (cur_v < max_rev_vel) {
                    cur_v = max_rev_vel;
                }
                phys->thrust.y = cur_v;
            }
            if (sithVehicleControls_mineCarMoveCtrl.state == 3) {
                if ((cur_v >= fwd_thresh) | (cur_v <= rev_thresh)) {
                    sithVehicleControls_mineCarMoveCtrl.state = 4;
                }
            }
        } else {
            sithVehicleControls_mineCarMoveCtrl.brake_timer += secDeltaTime;
            if ((sithVehicleControls_mineCarMoveCtrl.brake_timer > sithVehicleControls_mineCarBreakSoundDelay) && (sithVehicleControls_mineCarMoveCtrl.brake_snd == 0)) {
                sithVehicleControls_mineCarMoveCtrl.brake_snd = sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_RRUNMETAL);
                aux->bUpdateSparks = 1;
            }
            cur_v = phys->thrust.y;
            if (FABS(cur_v) < FABS(delta_v)) {
                sithVehicleControls_mineCarMoveCtrl.state = 1;
                sithVehicleControls_mineCarMoveCtrl.brake_timer = sithVehicleControls_mineCarMoveCtrl.stop_timer =
                    phys->velocity.x = phys->velocity.y = phys->velocity.z =
                    phys->thrust.x = phys->thrust.y = phys->thrust.z = 0.0f;
            } else {
                cur_v += delta_v;
                phys->thrust.y = cur_v;
                if ((cur_v < fwd_thresh) & (cur_v > rev_thresh)) {
                    sithVehicleControls_mineCarMoveCtrl.state = 2;
                }
            }
        }
    } else {
        sithVehicleControls_mineCarMoveCtrl.brake_timer = 0.0f;
    }

    if ((sithVehicleControls_mineCarMoveCtrl.brake_timer == 0.0f) && (sithVehicleControls_mineCarMoveCtrl.brake_snd != 0)) {
        sithSoundClass_FadeModeVolume(pThing, SITHSOUNDCLASS_RRUNMETAL, 0.0f, 0.6f);
        sithVehicleControls_mineCarMoveCtrl.brake_snd = 0;
        if (aux->bUpdateSparks != 0) {
            aux->bUpdateLeftSparks = 0;
            aux->bUpdateRightSparks = 0;
            aux->bUpdateSparks = 0;
        }
    }
}
/* --- member 8: sithVehicleControls_sendActivateMessage --- */

void sithVehicleControls_sendActivateMessage(u32 rec_ptr)

{
  sithVehicleControls_bMineCarLeftExitOpen = 1;
  sithCog_ThingSendMessageEx(rec_ptr,rec_ptr,SITHCOG_MSG_USER0,0,0,0,0);
  sithCamera_bCutsceneDisabled = 0;
  return;
}

/* --- member 9: sithVehicleControls_SendMessageUser1 --- */

void sithVehicleControls_SendMessageUser1(u32 rec_ptr)

{
  sithCog_ThingSendMessageEx(rec_ptr,rec_ptr,SITHCOG_MSG_USER1,0,0,0,0);
  return;
}

/* --- member 10: sithVehicleControls_InitVehiclePhysics --- */
void sithVehicleControls_InitVehiclePhysics(void *pVehicleThing) {
    void *pVehicleSubrec184;

    pVehicleSubrec184 = pVehicleThing + 0x184;
    ((SithPhysicsInfo *)pVehicleSubrec184)->staticDrag = 0.0f;
    ((SithThing *)pVehicleThing)->movesizeU.movesize_s = 0x199;
    ((SithPhysicsInfo *)pVehicleSubrec184)->height = 0.03f;
    ((SithPhysicsInfo *)pVehicleSubrec184)->speedScale = 0.4f;
    ((SithThing *)pVehicleThing)->maxThrust = 0.2f;
    ((SithPhysicsInfo *)pVehicleSubrec184)->maxReverse = 0.0f;
    ((SithPhysicsInfo *)pVehicleSubrec184)->maxRotationVelocity = 135.0f;
}

/* --- member 11: sithVehicleControls_FadeJeepMoveSounds --- */

void sithVehicleControls_FadeJeepMoveSounds(s32 pJeepThingAddr) {
    sithSoundClass_FadeModeVolume(F5_PTR(void, pJeepThingAddr), SITHSOUNDCLASS_LWALKMETAL, 0.0f, 0.1f);
    sithSoundClass_FadeModeVolume(F5_PTR(void, pJeepThingAddr), SITHSOUNDCLASS_RWALKMETAL, 0.0f, 0.1f);
}
