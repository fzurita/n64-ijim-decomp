/* MATCHING TIER-1 GROUP TU (19 fns): sithWhip_UpdateWhipAim + sithWhip_StartWhipSwing + sithWhip_ProcessWhipClimbMove + sithWhip_SearchWhipSwingThing + sithWhip_SearchWhipClimbThing + sithWeapon_ActivateWhip + sithWhip_Startup + sithWhip_Reset + sithWhip_CreatePlayerWhip + sithWhip_StartWhipClimb + sithWhip_SetActorWhipClimbIdle + sithWhip_WhipClimbDismount + sithWhip_FinishWhipClimbDismount + sithWhip_GetWhipClimbThing + sithWhip_WhipClimbPuppetCallback + sithWhip_ClimbDismountPuppetCallback + sithWhip_DeactivateWhip + sithWhip_GetWhipSwingThing + sithWhip_RemoveWhip
   union 0x41073370..0x41074658 (4840 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_world_types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): sithWhip_UpdateWhipAim --- */


extern s32 sithCamera_SetExtCameraLookOffset(void *);
extern void sithCamera_SetExtCameraOffset(void *);
extern void sithWeapon_SendMessageAim(SithThing *, u32);
extern s32 sithWhip_SearchWhipSwingThing();
extern s32 sithWhip_SearchWhipClimbThing();
extern void sithWhip_Reset();
extern s32 sithWhip_vecCameraOffsetWhipClimbAim;
extern s32 sithWhip_vecCameraLookOffsetWhipClimbAim;
extern s32 sithWhip_vecCameraOffsetWhipSwingAim;
extern s32 sithWhip_vecCameraLookOffsetWhipSwingAim;

extern volatile int xform_euler_wrap_pair(SithVec3Padded *arg0, SithVec3Padded *arg1);
extern f32 vec3_normalize();
extern void sithWhip_CreatePlayerWhip();
extern u32 resolve_world_table_entry_ptr_by_index();
extern s32 sithCog_SendMessageEx();
extern void sithPlayerControls_PuppetCallback(void);
extern s8 sithPuppet_PlayMode(s32, s32, s32, f32);
extern s32 sithPuppet_PlayForceMoveMode(void *, s32, s32, f32);
extern rdVector3 def_plane_nrm_x;
extern u32 whip_target_thing_ptr;
extern s32 sithWhip_pSwingTargetThing;
extern void rs3d_forward_then_zero_trio(void *mtx, SithVec3Padded *pos);
extern void sithCollision_RotateThing(SithThing *actor, void *mtx);
extern void sithCamera_SetLookTarget();
extern u16 input_pressed_buttons(s32 arg0);
extern s32 sithSoundClass_PlayModeFirst();
extern void sithThing_RemoveThing();
extern s32 sithPuppet_StopMode(void *, u32, f32);
extern void sithInventory_SetCurrentWeapon();
extern void sithWeapon_SetWeaponModel();
extern void sithInventory_SetSwimmingInventory(void *, u8);
extern void sithWhip_ClimbDismountPuppetCallback();
extern f32 sithPuppet_climbAnimFrameRate;
extern rdVector2 sithPlayerControls_vecStickInput;
extern rdVector2 cached_dot_vec_x_f;
extern s32 whip_climb_mode_flags;
extern f32 jump_height_ref_f;
extern f32 sithCollision_SearchForCollisions(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, s32 arg6);
extern void * sithCollision_PopStack();
extern u32 sithCollision_FindSectorAtThing(s32 arg0, s32 arg1, s32 arg2, f32 arg3);
extern s32 rs3d_draw_slot_idx;
extern u8 sith_whip_search_whip_flag;
extern s32 sithWhip_pClimbTargetThing;
extern void sithCamera_RestoreExtCamera();
extern void sithThing_DetachThing();
extern void sithWhip_WhipClimbPuppetCallback();
extern u32 sithCog_ThingSendMessageEx(SithThing *, SithThing *, s32, s32, u32, s32, s32);
extern s32 world_tag_record_find();
extern u8 whip_climb_finished_flag;
extern s32 g_sithWhip_whipHandModelIdx;
extern void sithThing_SetAttachedJoint(SithThing *, SithThing *, s32);
extern s32 sithModel_GetMeshIndex(SithThing *, s32);
extern void * sithThing_CreateFromTemplate();
extern s32 sithThing_AddSwapEntry(SithThing *, s32, s32, s32);
extern u32 sithTemplate_MasterFileGetTemplateByIndex();
extern void sithPhysics_ResetThingMovement(SithThing *);
extern void sithThing_RemoveSwapEntry();
extern void sithPuppet_StopForceMove(void *, u8);
extern void sithWhip_RemoveWhip();
extern void sithSoundMixer_PlaySound(s32, s32, s32, f32, f32, f32, f32, f32, s32);
extern s32 sith_whip_whip_climb_ptr_value;

void sithWhip_UpdateWhipAim(SithThing *actorPtr) {
    s32 trackIdx;
    for (trackIdx = 0; trackIdx < 4; trackIdx++) {
        u8 *base = (u8 *)F5_PTR(SithWhipAimTrackSlot, actorPtr->puppetEntriesU.pool7850_array);
        s32 off = trackIdx * 0x64;
        if (((SithWhipAimTrackSlot *)(base + off))->mode_code_u8 == 0x3E) {
            break;
        }
    }
    if (trackIdx != 4) {
        u8 *base = (u8 *)F5_PTR(SithWhipAimTrackSlot, actorPtr->puppetEntriesU.pool7850_array);
        s32 off = trackIdx * 0x64;
        if (((SithWhipAimTrackSlot *)(base + off))->flags_u32 & 0x10) {
        if (sithWhip_SearchWhipSwingThing(actorPtr)) {
            sithCamera_SetExtCameraOffset(&sithWhip_vecCameraOffsetWhipSwingAim);
            sithCamera_SetExtCameraLookOffset(&sithWhip_vecCameraLookOffsetWhipSwingAim);
            sithWeapon_SendMessageAim(actorPtr, 1);
            return;
        }
        if (sithWhip_SearchWhipClimbThing(actorPtr)) {
            sithCamera_SetExtCameraOffset(&sithWhip_vecCameraOffsetWhipClimbAim);
            sithCamera_SetExtCameraLookOffset(&sithWhip_vecCameraLookOffsetWhipClimbAim);
            sithWeapon_SendMessageAim(actorPtr, 1);
            return;
        }
        sithWhip_Reset();
        sithWeapon_SendMessageAim(actorPtr, 0);
        }
    }
}
/* --- member 1: sithWhip_StartWhipSwing --- */


s32 sithWhip_StartWhipSwing(SithThing *pThing)
{
  SithVec3Padded crossDirVec;
  SithVec3Padded swingDirVec;
  SithVec3Padded rotAngles;
  SithVec3Padded rightVec;
  f32 dot;
  s32 worldEntryPtrWord;
  rightVec.x = pThing->orient.rvec.x;
  rightVec.y = pThing->orient.lvec.x;
  rightVec.z = pThing->orient.uvec.x;
  swingDirVec.x = (F5_PTR_LOAD((&sithWhip_pSwingTargetThing), SithThing))->orient.rvec.y;
  swingDirVec.y = (F5_PTR_LOAD((&sithWhip_pSwingTargetThing), SithThing))->orient.lvec.y;
  swingDirVec.z = (F5_PTR_LOAD((&sithWhip_pSwingTargetThing), SithThing))->orient.uvec.y;
  dot = ((rightVec.x * swingDirVec.x) + (rightVec.y * swingDirVec.y)) + (rightVec.z * swingDirVec.z);
  if (dot != 0.0f)
  {
    if (dot < 0.0f)
    {
      rotAngles.x = 0.0f;
      do
      {
        rotAngles.z = 0.0f;
        rotAngles.y = -90.0f;
      }
      while (0);
    }
    else
    {
      {
        rotAngles.x = 0.0f;
        rotAngles.y = 90.0f;
        rotAngles.z = 0.0f;
      }
    }
    xform_euler_wrap_pair(&swingDirVec, &rotAngles);
    rightVec.x = (swingDirVec.y * def_plane_nrm_x.z) - (swingDirVec.z * def_plane_nrm_x.y);
    rightVec.y = (swingDirVec.z * def_plane_nrm_x.x) - (swingDirVec.x * def_plane_nrm_x.z);
    rightVec.z = (swingDirVec.x * def_plane_nrm_x.y) - (swingDirVec.y * def_plane_nrm_x.x);
    vec3_normalize(&rightVec);
    crossDirVec.x = (rightVec.y * swingDirVec.z) - (rightVec.z * swingDirVec.y);
    crossDirVec.y = (rightVec.z * swingDirVec.x) - (rightVec.x * swingDirVec.z);
    crossDirVec.z = (rightVec.x * swingDirVec.y) - (rightVec.y * swingDirVec.x);
    pThing->orient.rvec.y = swingDirVec.x;
    pThing->orient.lvec.y = swingDirVec.y;
    pThing->orient.uvec.y = swingDirVec.z;
    pThing->orient.rvec.x = rightVec.x;
    pThing->orient.lvec.x = rightVec.y;
    pThing->orient.uvec.x = rightVec.z;
    pThing->orient.rvec.z = crossDirVec.x;
    pThing->orient.lvec.z = crossDirVec.y;
    pThing->orient.uvec.z = crossDirVec.z;
  }
  sithWhip_CreatePlayerWhip(pThing);
  if (whip_target_thing_ptr != 0)
  {
    pThing->moveStatusU.moveStatus_s = SITHPLAYERMOVE_WHIPSWINGING;
    F5_PTR_STORE((&sithWhip_pSwingTargetThing), SithThing, 0);
    pThing->puppet_mode_view.p_thing_sbyte = 1;
    pThing->forceMoveStartPos.x = pThing->pos.x;
    pThing->forceMoveStartPos.y = pThing->pos.y;
    pThing->forceMoveStartPos.z = pThing->pos.z;
    worldEntryPtrWord = resolve_world_table_entry_ptr_by_index(8);
    ((SithThing *)whip_target_thing_ptr)->pCaptureCog = (u32)worldEntryPtrWord;
    sithCog_SendMessageEx(worldEntryPtrWord, SITHCOG_MSG_USER0, 3, ((SithThing *)whip_target_thing_ptr)->idx, 3, pThing->idx, 0, 0, 0, 0, 0);
    sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_WHIPSWING, sithPlayerControls_PuppetCallback, 0.0f);
    sithPuppet_PlayForceMoveMode((SithThing *)whip_target_thing_ptr, SITHPUPPETSUBMODE_WHIPSWING, 0, 0.0f);
    return 1;
  }
  return 0;
}
/* --- member 2: sithWhip_ProcessWhipClimbMove --- */


void sithWhip_ProcessWhipClimbMove(SithThing *jump_rec, f32 dt) {
    SithVec3Padded pos;
    u8 mtx[0x40];
    f32 height_delta;
    s32 jump_pressed;

    if ((whip_climb_mode_flags & 1) != 0) {
        if (sithPlayerControls_vecStickInput.x < -0.0f || sithPlayerControls_vecStickInput.x > 0.0f) {
            f32 zero = 0.0f;
            pos.y = sithPlayerControls_vecStickInput.x * -120.0f * dt;
            pos.z = zero;
            pos.x = zero;
            if (pos.y != zero) {
                rs3d_forward_then_zero_trio(mtx, &pos);
                sithCollision_RotateThing(jump_rec, mtx);
                pos.x = jump_rec->orient.rvec.y;
                pos.y = jump_rec->orient.lvec.y;
                pos.z = jump_rec->orient.uvec.y;
                sithCamera_SetLookTarget(&pos.x, 0x100);
            }
        }
        if ((whip_climb_mode_flags & 4) == 0) {
            height_delta = jump_rec->pos.z - jump_height_ref_f;
            if ((whip_climb_mode_flags & 2) != 0) {
                sithPuppet_climbAnimFrameRate = 0.0f;
                if (((cached_dot_vec_x_f.x < sithPuppet_climbAnimFrameRate) ? -cached_dot_vec_x_f.x : cached_dot_vec_x_f.x) < cached_dot_vec_x_f.y * 0.5f) {
                    f32 v = sithPlayerControls_vecStickInput.y * 40.0f;
                    sithPuppet_climbAnimFrameRate = v;
                    if (v < 12.0f) {
                        sithPuppet_climbAnimFrameRate = 12.0f;
                    }
                } else {
                    sithPuppet_climbAnimFrameRate = 30.0f;
                }
            } else {
                jump_pressed = (input_pressed_buttons(0) & (A_BUTTON | B_BUTTON)) != 0;
                if (jump_pressed) {
                    if (height_delta > 0.3f) {
                        jump_rec->forceMoveStartPos.x = jump_rec->pos.x;
                        jump_rec->forceMoveStartPos.y = jump_rec->pos.y;
                        jump_rec->forceMoveStartPos.z = jump_rec->pos.z;
                        sithPuppet_PlayMode(jump_rec, SITHPUPPETSUBMODE_WHIPCLIMBDISMOUNT, (void *)&sithWhip_ClimbDismountPuppetCallback, 0.0f);
                        sithSoundClass_PlayModeFirst(jump_rec, SITHSOUNDCLASS_CLIMBDOWNONTO);
                        if (whip_target_thing_ptr != 0) {
                            sithPuppet_PlayForceMoveMode((void *)whip_target_thing_ptr, SITHPUPPETSUBMODE_WHIPCLIMBDISMOUNT, 0, 0.0f);
                        }
                        whip_climb_mode_flags = 0;
                    } else {
                        f32 fadeZero = 0.0f;
                        jump_rec->movesizeU.movesize_s = 0xA3;
                        if (whip_target_thing_ptr != 0) {
                            sithThing_RemoveThing((void *)whip_target_thing_ptr);
                            whip_target_thing_ptr = 0;
                        }
                        sithPuppet_StopMode(jump_rec, SITHPUPPETSUBMODE_WHIPCLIMBIDLE, fadeZero);
                        sithInventory_SetCurrentWeapon(2);
                        jump_rec->curWeaponID = SITHWEAPON_WHIP;
                        sithWeapon_SetWeaponModel(jump_rec, 2);
                        sithPuppet_PlayMode(jump_rec, SITHPUPPETSUBMODE_DRAWWEAPON, 0, fadeZero);
                        jump_rec->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
                        jump_rec->attachFlags = 0;
                        jump_rec->flags3U.flags3 |= SITH_PF_USEGRAVITY;
                        sithInventory_SetSwimmingInventory(jump_rec, 1);
                        sithSoundClass_PlayModeFirst(jump_rec, SITHSOUNDCLASS_CLIMBDOWNONTO);
                        whip_climb_mode_flags = 0;
                    }
                }
                if ((((cached_dot_vec_x_f.x < 0.0f) ? -cached_dot_vec_x_f.x : cached_dot_vec_x_f.x) < cached_dot_vec_x_f.y * 0.5f) && !jump_pressed) {
                    if (height_delta <= 0.3f) {
                        sithPuppet_PlayMode(jump_rec, SITHPUPPETSUBMODE_WHIPCLIMBUP, 0, 0.0f);
                        sithSoundClass_PlayModeFirst(jump_rec, SITHSOUNDCLASS_CLIMBHANDLEFT);
                        whip_climb_mode_flags = 3;
                    }
                } else if ((((cached_dot_vec_x_f.x < 0.0f) ? cached_dot_vec_x_f.x : -cached_dot_vec_x_f.x) > cached_dot_vec_x_f.y * 0.5f) && !jump_pressed) {
                    if (height_delta > 0.04f) {
                        sithSoundClass_PlayModeFirst(jump_rec, SITHSOUNDCLASS_CLIMBHANDRIGHT);
                        whip_climb_mode_flags = 5;
                        sithPuppet_PlayMode(jump_rec, SITHPUPPETSUBMODE_WHIPCLIMBDOWN, 0, 0.14f);
                    }
                }
            }
        }
    }
}

/* --- member 3: sithWhip_SearchWhipSwingThing --- */


s32 sithWhip_SearchWhipSwingThing(SithWhipSwingThing *pThing) {
    F5Vec3fPadded vecBuf0;
    F5Vec3fPadded vecBuf1;
    F5Vec3fPadded vA0;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 px;
    f32 py;
    f32 pz;
    f32 nx;
    f32 ny;
    f32 nz;
    s32 cmd;
    f32 dist_far;
    f32 dist_near;
    s32 box_res;
    u32 iter;
    Rs3dDrawSlot *slot;

    vx = pThing->fwdX;
    vy = pThing->fwdY;
    vz = pThing->fwd_z;
    pz = pThing->cull_submit_rd_vector3.z;
    px = pThing->cull_submit_rd_vector3.x;
    py = pThing->cull_submit_rd_vector3.y;
    nx = px + (vx * 0.07f);
    F5_PTR_STORE((&sithWhip_pSwingTargetThing), SithWhipSwingThing, NULL);
    vecBuf0.x = vx;
    ny = py + (vy * 0.07f);
    vecBuf0.y = vy;
    vecBuf0.z = vz;
    vecBuf1.x = px;
    vecBuf1.y = py;
    vecBuf1.z = pz + 0.01f;
    vecBuf0.z = sqrtf((vx * vx) + (vy * vy));
    vA0.x = nx;
    vA0.y = ny;
    vA0.z = pz + (vz * 0.07f);
    vec3_normalize(&vecBuf0.x);

    cmd = 0x122;
    dist_far = 0.075f;
    dist_near = 0.65f;
    for (iter = 0; iter < 2U; iter++) {
        if ((F5_PTR_LOAD((&sithWhip_pSwingTargetThing), SithWhipSwingThing)) != NULL) {
            break;
        }
        box_res = sithCollision_FindSectorAtThing(pThing->cull_submit_s32, (s32)&pThing->cull_submit_rd_vector3, (s32)&vecBuf1, 0.0f);
        if (box_res == 0) {
            return 0;
        }
        if (sithCollision_SearchForCollisions((void *)((u32)box_res), 0, (s32)&vecBuf1, (s32)&vecBuf0, dist_near, dist_far, cmd) <= dist_near) {
            while ((slot = sithCollision_PopStack()) != NULL) {
                if ((slot->hit_kind_view.kind & 1) && (((SithWhipSwingThing *)slot->hit_actor_view.actor) != pThing) && (((SithWhipSwingThing *)slot->hit_actor_view.actor)->flags_u32 & 0x80000000)) {
                    F5_PTR_STORE((&sithWhip_pSwingTargetThing), SithWhipSwingThing, ((SithWhipSwingThing *)slot->hit_actor_view.actor));
                    break;
                }
            }
            rs3d_draw_slot_idx -= 1;
        }
        vecBuf1.x = vA0.x;
        vecBuf1.y = vA0.y;
        vecBuf1.z = vA0.z;
    }
    return (F5_PTR_LOAD((&sithWhip_pSwingTargetThing), SithWhipSwingThing)) != NULL;
}
/* --- member 4: sithWhip_SearchWhipClimbThing --- */


s32 sithWhip_SearchWhipClimbThing(SithThing *pThing)
{
    static const rdVector3 sith_whip_search_whip_vec3 = { 0.0f, 0.0f, 1.0f };
  F5Vec3fPadded moveNormVec;
  SithActorHitSlot *slot;
  SithThing *cand;
  f32 searchRadius;
  void *nullClimbThing;
  f32 searchDist;
  F5_PTR_STORE((&sithWhip_pClimbTargetThing), void, (void *) 0);
  nullClimbThing = (void *) 0;
  (*(rdVector3 *)&moveNormVec.x) = sith_whip_search_whip_vec3;
  searchRadius = 0.075f;
  searchDist = 0.6f;
  if (sithCollision_SearchForCollisions(F5_PTR(void, pThing->inSector.pInSector), (s32) pThing, (s32) (&pThing->pos.x), (s32) (&moveNormVec), searchDist, searchRadius, 0x122) <= searchDist)
  {
    goto loop_cond;
    do
    {
      if (((slot->flags & 1) && ((cand = F5_PTR(SithActorPosView, slot->actor)) != pThing)) && (cand->flagsU.flags & SITH_TF_WHIPCLIMB))
      {
        F5_PTR_STORE((&sithWhip_pClimbTargetThing), void, cand);
        if ((cand->pos.z - pThing->pos.z) < 0.3f)
        {
          F5_PTR_STORE((&sithWhip_pClimbTargetThing), void, (void *) 0);
        }
        else
        {
          break;
        }
      }
      loop_cond:
      slot = (SithActorHitSlot *) sithCollision_PopStack();

    }
    while (slot != NULL);
    rs3d_draw_slot_idx -= 1;
  }
  if ((F5_PTR_LOAD((&sithWhip_pClimbTargetThing), void)) != nullClimbThing)
  {
    sith_whip_search_whip_flag = 1;
    return 1;
  }
  sith_whip_search_whip_flag = 0;
  return 0;
}

/* --- member 5: sithWeapon_ActivateWhip --- */


s32 sithWeapon_ActivateWhip(SithThing *pThing, s32 pCogWord) {
    SithVec3Padded pos;
    SithThing *tgt;
    s32 flag = 0;
    s32 ok = 0;
    f32 fadeZero = 0.0f;

    tgt = (F5_PTR_LOAD((&sithWhip_pSwingTargetThing), SithThing));
    if (tgt != 0) {
        flag = ((tgt->flagsU.flags >> 3) ^ 1) & 1;
        if (flag != 0) {
            ok = sithWhip_StartWhipSwing(pThing);
        }
    } else {
        tgt = (F5_PTR_LOAD((&sithWhip_pClimbTargetThing), SithThing));
        if (tgt == 0) {
            goto check_ok;
        }
        flag = (tgt->flagsU.flags >> 31) ^ 1;
        if (flag != 0) {
            f32 tx;
            f32 ty;
            f32 tz;
            sithCamera_RestoreExtCamera();
            sithInventory_SetSwimmingInventory(pThing, 0);
            pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_WHIP_CLIMB_START;
            pThing->puppet_mode_view.mode_code_u8_field_155 = 1;
            sithThing_DetachThing(pThing);
            pThing->flags3U.flags3 &= ~SITH_PF_USEGRAVITY;
            sithPuppet_StopMode(pThing, SITHPUPPETSUBMODE_DRAWWEAPON, fadeZero);
            sithPuppet_StopMode(pThing, SITHPUPPETSUBMODE_AIMWEAPON, fadeZero);
            tx = tgt->pos.x;
            pThing->pos.x = tx;
            ty = tgt->pos.y;
            pThing->movesizeU.movesize_s = 0xE1;
            pThing->forceMoveStartPos.x = tx;
            pThing->forceMoveStartPos.z = pThing->pos.z;
            pThing->pos.y = ty;
            pThing->forceMoveStartPos.y = ty;
            sithWhip_CreatePlayerWhip(pThing);
            sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_WHIPCLIMBMOUNT, &sithWhip_WhipClimbPuppetCallback, fadeZero);
            sithPuppet_PlayForceMoveMode(whip_target_thing_ptr, SITHPUPPETSUBMODE_WHIPCLIMBMOUNT, 0, fadeZero);
            sithSoundClass_PlayModeFirst(pThing, SITHSOUNDCLASS_CLIMBONTO);
            whip_climb_mode_flags = 0;
            pos.x = pThing->orient.rvec.y;
            pos.y = pThing->orient.lvec.y;
            pos.z = pThing->orient.uvec.y;
            sithCamera_SetLookTarget(&pos, 8);
            ok = 1;
        }
    }
    if (tgt != 0) {
        if (pThing->flags2U.flags2 & SITH_AF_ELECTRICWHIP) {
            sithCog_ThingSendMessageEx(tgt, pThing, SITHCOG_MSG_DAMAGED, 0, 0x800, 0, 0);
        } else {
            sithCog_ThingSendMessageEx(tgt, pThing, SITHCOG_MSG_DAMAGED, 0, 0x10, 0, 0);
        }
        if (flag == 0) {
            return 1;
        }
    }
check_ok:
    if ((flag != 0) & (ok != 0)) {
        sithCog_SendMessageEx(pCogWord, SITHCOG_MSG_ACTIVATE, 3, -0x63, 3, pThing->idx, 0, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}
/* --- member 6: sithWhip_Startup --- */

void sithWhip_Startup(void)

{
  whip_climb_finished_flag = 0;
  sithWhip_pSwingTargetThing = 0;
  sithWhip_pClimbTargetThing = 0;
  whip_target_thing_ptr = 0;
  sith_whip_search_whip_flag = 0;
  g_sithWhip_whipHandModelIdx = world_tag_record_find(0x8c0);
  return;
}

/* --- member 7: sithWhip_Reset --- */

void sithWhip_Reset(void)

{
  sithWhip_pSwingTargetThing = 0;
  sithWhip_pClimbTargetThing = 0;
  sithCamera_RestoreExtCamera();
  return;
}

/* --- member 8: sithWhip_CreatePlayerWhip --- */

void sithWhip_CreatePlayerWhip(SithThing *draw_ctx_rec) {
    s32 draw_handle = sithModel_GetMeshIndex(draw_ctx_rec, 8);
    s32 buf_base_ptr = sithTemplate_MasterFileGetTemplateByIndex(0x11);
    F5_PTR_STORE((&whip_target_thing_ptr), SithThing, sithThing_CreateFromTemplate(buf_base_ptr, &draw_ctx_rec->pos, &draw_ctx_rec->orient, draw_ctx_rec->inSector.sectorIndex, 0));
    if ((F5_PTR_LOAD((&whip_target_thing_ptr), SithThing)) != 0) {
        draw_ctx_rec->weaponSwapRefNum = (s8)sithThing_AddSwapEntry(draw_ctx_rec, draw_handle, g_sithWhip_whipHandModelIdx, 0);
        sithThing_SetAttachedJoint((F5_PTR_LOAD((&whip_target_thing_ptr), SithThing)), draw_ctx_rec, draw_handle);
    }
}

/* --- member 9: sithWhip_StartWhipClimb --- */
void sithWhip_StartWhipClimb(SithThing *pThingCls, SithThing *pWhippedThing) {
    F5Vec3fPadded playerPosVecArr;
    f32 whippedPosXVal;
    f32 whippedPosYVal;
    sithCamera_RestoreExtCamera();
    sithInventory_SetSwimmingInventory(pThingCls, 0);
    pThingCls->moveStatusU.moveStatus_s = SITHPLAYERMOVE_WHIP_CLIMB_START;
    pThingCls->puppet_mode_view.p_thing_sbyte = 1;
    sithThing_DetachThing(pThingCls);
    pThingCls->flags3U.flags3_s = (s32) (pThingCls->flags3U.flags3_s & ~SITH_PF_USEGRAVITY);
    sithPuppet_StopMode(pThingCls, SITHPUPPETSUBMODE_DRAWWEAPON, 0);
    sithPuppet_StopMode(pThingCls, SITHPUPPETSUBMODE_AIMWEAPON, 0);
    whippedPosXVal = pWhippedThing->pos.x;
    pThingCls->pos.x = whippedPosXVal;
    whippedPosYVal = pWhippedThing->pos.y;
    pThingCls->movesizeU.movesize_s = 0xE1;
    pThingCls->forceMoveStartPos.x = whippedPosXVal;
    pThingCls->forceMoveStartPos.z = (f32) pThingCls->pos.z;
    pThingCls->pos.y = whippedPosYVal;
    pThingCls->forceMoveStartPos.y = whippedPosYVal;
    sithWhip_CreatePlayerWhip(pThingCls);
    sithPuppet_PlayMode(pThingCls, SITHPUPPETSUBMODE_WHIPCLIMBMOUNT, &sithWhip_WhipClimbPuppetCallback, 0);
    sithPuppet_PlayForceMoveMode(whip_target_thing_ptr, SITHPUPPETSUBMODE_WHIPCLIMBMOUNT, 0, 0);
    sithSoundClass_PlayModeFirst(pThingCls, SITHSOUNDCLASS_CLIMBONTO);
    whip_climb_mode_flags = 0;
    playerPosVecArr.x = pThingCls->orient.rvec.y;
    playerPosVecArr.y = pThingCls->orient.lvec.y;
    playerPosVecArr.z = pThingCls->orient.uvec.y;
    sithCamera_SetLookTarget(((f32 *)&playerPosVecArr.x), 8);
}
/* --- member 10: sithWhip_SetActorWhipClimbIdle --- */

void sithWhip_SetActorWhipClimbIdle(SithThing *pThing)
{
  SithThing *pThingMain = pThing;
  s32 *climbThingGlobalAddr = (s32 *)&sithWhip_pClimbTargetThing;
  do {
    *climbThingGlobalAddr = 0;
  } while (0);
  sithPhysics_ResetThingMovement(pThing);
  pThingMain->moveStatusU.moveStatus = SITHPLAYERMOVE_WHIPCLIMBIDLE;
  pThingMain->puppet_mode_view.mode_code_u8_field_155 = 0;
  pThingMain->attachFlags = 0x20;
  pThingMain->attachOffZ = 0;
  sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_WHIPCLIMBIDLE, 0, 0);
  sithThing_RemoveSwapEntry(pThing, pThingMain->weaponSwapRefNum);
  jump_height_ref_f = pThingMain->pos.z;
  whip_climb_mode_flags = 1;
}
/* --- member 11: sithWhip_WhipClimbDismount --- */

void sithWhip_WhipClimbDismount(SithThing *pThing)
{
  u32 activateCallZeroArgValue;
  s32 had_active_rec;
  s32 pWhipClimbRecThing;

  pWhipClimbRecThing = whip_target_thing_ptr;
  had_active_rec = whip_target_thing_ptr != 0;
  pThing->movesizeU.movesize = 0xa3;
  if (had_active_rec) {
    sithThing_RemoveThing(pWhipClimbRecThing);
    whip_target_thing_ptr = 0;
  }
  activateCallZeroArgValue = 0;
  sithPuppet_StopMode(pThing, SITHPUPPETSUBMODE_WHIPCLIMBIDLE, 0);
  sithInventory_SetCurrentWeapon(2);
  pThing->curWeaponID = SITHWEAPON_WHIP;
  sithWeapon_SetWeaponModel(pThing, 2);
  sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_DRAWWEAPON, 0, activateCallZeroArgValue);
  pThing->moveStatusU.moveStatus = SITHPLAYERMOVE_FALLING;
  pThing->attachFlags = 0;
  pThing->flags3U.flags3 |= SITH_PF_USEGRAVITY;
  sithInventory_SetSwimmingInventory(pThing, 1);
}

/* --- member 12: sithWhip_FinishWhipClimbDismount --- */

void sithWhip_FinishWhipClimbDismount(u32 pThing) {
    F5_PTR(SithThing, pThing)->puppet_mode_view.mode_code_u8_field_155 = 0;
    if (whip_climb_finished_flag != 0) {
        whip_climb_finished_flag = 0;
        sithWhip_WhipClimbDismount(F5_PTR(SithThing, pThing));
        return;
    }
    sithPuppet_PlayMode(pThing, SITHPUPPETSUBMODE_WHIPCLIMBIDLE, 0, 0);
    whip_climb_mode_flags = 1;
}
/* --- member 13: sithWhip_GetWhipClimbThing --- */

u32 sithWhip_GetWhipClimbThing(void)

{
  return sithWhip_pClimbTargetThing;
}

/* --- member 14: sithWhip_WhipClimbPuppetCallback --- */
/* @rodata_f32 0x3e4f56eb=kRodata_sithWhip_WhipClimbPuppetCallback_0p20248_f32 */


void sithWhip_WhipClimbPuppetCallback(SithThing *actorPtr, s32 trackArg, s32 markerType) {
    F5Vec3fPadded whipPosBuf;
    SithThing *whipThing;
    SithThing *climbThing;

    switch (markerType) {
        case RDKEYMARKER_TRACK_END:
            sithPuppet_StopForceMove(actorPtr, 0);
            break;
        case RDKEYMARKER_CLIMB:
            sithThing_RemoveSwapEntry(actorPtr, actorPtr->weaponSwapRefNum);
            whipThing = (SithThing *)whip_target_thing_ptr;
#ifdef PC_PORT
            /* On N64 a cleared/missing whip_target_thing_ptr silently reads RDRAM physical 0;
             * on x86-64 dereferencing NULL whipThing SIGSEGVs. */
            if (whipThing == NULL) {
                break;
            }
#endif
            whipPosBuf.x = whipThing->pos.x;
            whipPosBuf.y = whipThing->pos.y;
            whipPosBuf.z = whipThing->pos.z;
            sithWhip_RemoveWhip();
            climbThing = sithTemplate_MasterFileGetTemplateByIndex(0x12);
            whipPosBuf.z += 0.20248f;
            whip_target_thing_ptr = (u32)(climbThing);
            climbThing = sithThing_CreateFromTemplate(climbThing, ((f32 *)&whipPosBuf.x), &sith_whip_whip_climb_ptr_value, actorPtr->inSector.sectorIndex, 0);
            whip_target_thing_ptr = (u32)(climbThing);
            if (climbThing != 0) {
                sithPuppet_PlayMode(climbThing, SITHPUPPETSUBMODE_WHIPCLIMBIDLE, 0, 0);
            }
            sithSoundMixer_PlaySound(0x138, 0, 0, 1.0f, 0, 0, 0, 0, 0);
            break;
    }
}

/* --- member 15: sithWhip_ClimbDismountPuppetCallback --- */


void sithWhip_ClimbDismountPuppetCallback(void *pThing, s32 unusedArg1, s32 whipCallbackModeArg) {
    if (whipCallbackModeArg == 0) {
        whip_climb_finished_flag = 1;
        if ((((SithThing *)pThing)->flags_u8) != 0) {
            sithPuppet_StopForceMove(pThing, 0);
        }
    }
}
/* --- member 16: sithWhip_DeactivateWhip --- */

void sithWhip_DeactivateWhip(SithThing *pThing) {
    void *pWhipCog;
    sithPuppet_StopForceMove(pThing, 0);
    pWhipCog = resolve_world_table_entry_ptr_by_index(8);
    sithCog_SendMessageEx(pWhipCog, SITHCOG_MSG_DEACTIVATED, 3, -0x63, 3, pThing->idx, 0, 0, 0, 0, 0);
    F5_PTR_STORE((&whip_target_thing_ptr), void, 0);
}

/* --- member 17: sithWhip_GetWhipSwingThing --- */

u32 sithWhip_GetWhipSwingThing(void)

{
  return sithWhip_pSwingTargetThing;
}

/* --- member 18: sithWhip_RemoveWhip --- */

void sithWhip_RemoveWhip(void)
{
  SithThing *rec_base;
  s32 rec_ptr;

  rec_base = (SithThing *)whip_target_thing_ptr;
  if (whip_target_thing_ptr != 0) {
    ((SithThing *)whip_target_thing_ptr)->whipAttachIdx = 0;
    rec_ptr = whip_target_thing_ptr;
    rec_base->parent = 0;
    sithThing_RemoveThing(rec_ptr);
    whip_target_thing_ptr = 0;
  }
}
