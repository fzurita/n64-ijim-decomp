/* MATCHING TIER-1 GROUP TU (34 fns): sithAnimate_Update + sithAnimate_UpdateLightAnim + sithAnimate_UpdateSpriteSizeAnim + sithAnimate_UpdateThingMovePosAnim + sithAnimate_UpdateThingFadeAnim + sithAnimate_UpdatePullItemAnim + sithAnimate_UpdatePushItemAnim + sithAnimate_NewAnim + sithAnimate_GetThingFloorSurface + sithAnimate_FreeAllAnims + sithAnimate_FinishAnim + sithAnimate_FreeThingAnims + sithAnimate_GetAnim + sithAnimate_GetAnimByKey + sithAnimate_CameraZoom + sithAnimate_StartSectorLightAnim + sithAnimate_StartMaterialAnim + sithAnimate_StartSurfaceAnim + sithAnimate_PullItem + sithAnimate_PushItem + sithAnimate_StartSpriteAnim + sithAnimate_StartSpriteSizeAnim + sithAnimate_StartThingMoveToPos + sithAnimate_StartThingFadeAnim + sithAnimate_StartThingLightAnim + sithAnimate_FinishPushPullAnim + sithAnimate_FreeAnim + sithAnimate_GetPuppetTrackCurFrame + sithAnimate_GetAnimFrameIndex + sithAnimate_EnterFloorSurface + sithAnimate_FindAndEnterFloorSurface + sithAnimate_UpdateCameraZoomAnim + sithAnimate_UpdatePageFlipAnim + sithAnimate_UpdateSurfacePageFlipAnim
   union 0x410402d0..0x41042760 (9360 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"
#include "f5_shared_types.h"

/* --- member 0 (head): sithAnimate_Update --- */

extern void sithAnimate_UpdateLightAnim();
extern void sithAnimate_UpdateSpriteSizeAnim();
extern void sithAnimate_UpdateThingMovePosAnim();
extern void sithAnimate_UpdateThingFadeAnim();
extern void sithAnimate_UpdatePullItemAnim();
extern void sithAnimate_UpdatePushItemAnim();
extern void sithAnimate_FreeAnim();
extern void sithAnimate_UpdateCameraZoomAnim();
extern void sithAnimate_UpdatePageFlipAnim();
extern void sithAnimate_UpdateSurfacePageFlipAnim();
extern SithActiveAnimEntry sithAnimate_aAnims[];
extern s16 walk_prev_idx_s;

extern f32 frame_dt;
extern int tex_inst_rec_ptr_by_entry_get(u16);
extern void anim_task_register(s32, s32, f32, s32);
extern f32 vec3_normalize(rdVector3 *);
extern f32 sithCollision_MoveThing(void *, void *, f32, s32);
extern u32 sithCog_ThingSendMessageEx(SithThing *, u32, s32, u32, u32, u32, u32);
extern u8 sithAnimate_numPullItemFrames;
extern u8 sith_animate_pull_item_table[];
extern f32 sith_animate_pull_item_float_table[];
extern u32 g_sithAnimate_pActivePushPullAnim;
extern s32 mode_cell_ptr;
extern f32 sithAnimate_GetPuppetTrackCurFrame();
extern s32 sithAnimate_GetAnimFrameIndex(f32 frameFloat, u32 frameCount, u8 *animFrameTable);
extern void track_idx_stream_acquire_gate(s32, f32);
extern void sithThing_SetPos();
extern void sithAnimate_FindAndEnterFloorSurface();
extern u8 sithAnimate_numPushItemFrames;
extern u8 sith_animate_push_item_table[];
extern f32 sith_animate_push_item_float_table[];
extern void mem_zero_dcache();
extern s16 sith_animate_table[];
extern u16 anim_next_id_counter;
extern s16 anim_next_slot_index;
extern f32 sithCollision_SearchForCollisions(s32, s32, void *, void *, f32, f32, s32);
extern void * sithCollision_PopStack();
extern F5Vec3f def_plane_nrm_x;
extern s32 rs3d_draw_slot_idx;
extern s32 player_ctrl_ptr;
extern u8 wp_entry_tex_frame_count_get(u16);
extern u16 sithSurface_getDefaultMaterialIndex();
extern s32 sithThing_GetThingIndex();
extern void sithAnimate_EnterFloorSurface();
extern void sithCog_SurfaceSendMessageEx();
extern f32 math_ease_in_out_quad(f32);
extern void sithSurface_SetWallCel(void *, u32);
extern F5_PTR_CELL(void) wp_ctx_ptr;

void sithAnimate_Update(void) {
    SithActiveAnimEntry *p;
    s32 n;
    s32 flags;
    p = sithAnimate_aAnims;
    if (walk_prev_idx_s >= 0) {
        n = walk_prev_idx_s + 1;
        do {
            flags = p->flags;
            if (flags != 0) {
                if ((flags & 0x40000) && F5_PTR(u8, p->sub) != 0 && F5_PTR(u8, p->sub)[4] == 0) {
                    sithAnimate_FreeAnim(p);
                } else if (flags & 0x04000000) {
                    sithAnimate_UpdateCameraZoomAnim(p);
                } else if (flags & 0x40000000) {
                    sithAnimate_UpdateThingMovePosAnim(p);
                } else if (flags & 0x10) {
                    sithAnimate_UpdatePushItemAnim(p);
                } else if (flags & 0x20) {
                    sithAnimate_UpdatePullItemAnim(p);
                } else if (flags & 0x10000000) {
                    sithAnimate_UpdateSpriteSizeAnim(p);
                } else if (flags & 0x80000) {
                    sithAnimate_UpdatePageFlipAnim(p);
                } else if (flags & 0x08000000) {
                    sithAnimate_UpdateThingFadeAnim(p);
                } else if (flags & 0x400000) {
                    sithAnimate_UpdateLightAnim(p);
                } else if (flags & 0x20000) {
                    sithAnimate_UpdateSurfacePageFlipAnim(p);
                }
            }
            n--;
            p++;
        } while (n != 0);
    }
}

/* --- member 1: sithAnimate_UpdateLightAnim --- */


typedef struct SithSectorTintBytes {
 u8 pad_0[0x8]; s8 diff_x; s8 diff_y; s8 diff_z;
} SithSectorTintBytes;

void sithAnimate_UpdateLightAnim(SithActiveAnimEntry *pTintObj) {
    u8 *sub;
    f32 t;
    f32 r, g, b;

    pTintObj->lerp_t += frame_dt * pTintObj->lerp_rate;
    sub = (u8 *)&F5_PTR(SithThing, pTintObj->sub)->tintFlags;
    t = (pTintObj->lerp_t > 1.0f) ? 1.0f : pTintObj->lerp_t;
    r = t * (pTintObj->dest_pos_vec.x - pTintObj->pos_x.x) + pTintObj->pos_x.x;
    g = t * (pTintObj->dest_pos_vec.y - pTintObj->pos_x.y) + pTintObj->pos_x.y;
    b = t * (pTintObj->dest_pos_vec.z - pTintObj->pos_x.z) + pTintObj->pos_x.z;

    if (((u32)pTintObj->flags) & 0x40000) {
        sub[1] = (u32)r;
        sub[2] = (u32)g;
        sub[3] = (u32)b;
        r = t * (pTintObj->end - pTintObj->start) + pTintObj->start;
        *(f32 *)(sub + 4) = r;
    } else {
        SithSectorTintBytes *sectorTintBytes = F5_PTR(SithSectorTintBytes, pTintObj->control_ptr_view.sith_player_control_block_ptr);
        sectorTintBytes->diff_x = (u32)r;
        sectorTintBytes->diff_y = (u32)g;
        sectorTintBytes->diff_z = (u32)b;
    }

    if (t >= 1.0f) {
        if (((u32)pTintObj->flags) & 1) {
            SithVec3Padded tmp;
            f32 tmpf;
            pTintObj->lerp_t = 0.0f;
            tmp.x = pTintObj->pos_x.x;
            tmp.y = pTintObj->pos_x.y;
            tmp.z = pTintObj->pos_x.z;
            pTintObj->pos_x.x = pTintObj->dest_pos_vec.x;
            pTintObj->pos_x.y = pTintObj->dest_pos_vec.y;
            pTintObj->pos_x.z = pTintObj->dest_pos_vec.z;
            pTintObj->dest_pos_vec.x = tmp.x;
            pTintObj->dest_pos_vec.y = tmp.y;
            pTintObj->dest_pos_vec.z = tmp.z;
            tmpf = pTintObj->start;
            pTintObj->start = pTintObj->end;
            pTintObj->end = tmpf;
            return;
        }
        if (((u32)pTintObj->flags) & 0x40000) {
            if (((*(u32 *)sub & F5_BE_BYTES32(0x00FFFFFF)) == 0) || (*(f32 *)(sub + 4) <= 0.0f)) {
                F5_PTR(SithThing, pTintObj->sub)->flagsU.flags &= ~SITH_TF_EMITLIGHT;
            }
        }
        if (((u32)pTintObj->flags) & 0x10000) {
            anim_task_register(0, tex_inst_rec_ptr_by_entry_get(pTintObj->control_ptr_view.h.task_register_u16), 0.0f, 0);
        }
        if (((u32)pTintObj->flags) & 0x40000000) {
            if (F5_PTR(SithThing, pTintObj->sub) != 0 && F5_PTR(SithThing, pTintObj->sub)->state_5 == SITH_MT_PHYSICS) {
                F5_PTR(SithThing, pTintObj->sub)->flags3U.flags3 &= ~SITH_PF_NOUPDATE;
            }
        }
        sithAnimate_FreeAnim(pTintObj);
    }
}
/* --- member 2: sithAnimate_UpdateSpriteSizeAnim --- */
/* match_v105: prof=gcc295_w32_o2_r4k_asn64 */


static __inline__ void sithAnimate_Stop(SithActiveAnimEntry *pAnim) {
    if (((u32)pAnim->flags) & 0x10000) {
        anim_task_register(0, tex_inst_rec_ptr_by_entry_get(pAnim->control_ptr_view.h.task_register_u16), 0.0f, 0);
    }
    if (((u32)pAnim->flags) & 0x40000000) {
        SithThing *a = F5_PTR(SithThing, pAnim->sub);
        if (a != 0 && a->state_5 == SITH_MT_PHYSICS) {
            a->flags3U.flags3 &= ~SITH_PF_NOUPDATE;
        }
    }
    sithAnimate_FreeAnim(pAnim);
}

void sithAnimate_UpdateSpriteSizeAnim(SithActiveAnimEntry *pAnim) {
    SithThing *actor;
    f32 t;

    actor = F5_PTR(SithThing, pAnim->sub);
    if (actor == 0 || (actor->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING))) {
        sithAnimate_Stop(pAnim);
        return;
    }
    t = pAnim->lerp_t + (frame_dt * pAnim->lerp_rate);
    actor = (SithThing *)((SithActorCombatState *)&actor->flags2U.flags2);
    pAnim->lerp_t = t;
    if (t > 1.0f) {
        ((SithActorCombatState *)actor)->pos.x = pAnim->dest_pos_vec.x;
        ((SithActorCombatState *)actor)->pos.y = pAnim->dest_pos_vec.y;
        ((SithActorCombatState *)actor)->pos.z = pAnim->dest_pos_vec.z;
        sithAnimate_Stop(pAnim);
        return;
    }
    ((SithActorCombatState *)actor)->pos.x = (t * (pAnim->dest_pos_vec.x - pAnim->pos_x.x)) + pAnim->pos_x.x;
    ((SithActorCombatState *)actor)->pos.y = (pAnim->lerp_t * (pAnim->dest_pos_vec.y - pAnim->pos_x.y)) + pAnim->pos_x.y;
    ((SithActorCombatState *)actor)->pos.z = (pAnim->lerp_t * (pAnim->dest_pos_vec.z - pAnim->pos_x.z)) + pAnim->pos_x.z;
}
/* --- member 3: sithAnimate_UpdateThingMovePosAnim --- */


void sithAnimate_UpdateThingMovePosAnim(SithActiveAnimEntry *pAnimSlot) {
    SithThing *thing = F5_PTR(SithThing, pAnimSlot->sub);
    f32 idx;
    f32 valF;
    SithThing *thing2;

    pAnimSlot->pos_x.x = pAnimSlot->dest_pos_vec.x - thing->pos.x;
    pAnimSlot->pos_x.y = pAnimSlot->dest_pos_vec.y - thing->pos.y;
    pAnimSlot->pos_x.z = pAnimSlot->dest_pos_vec.z - thing->pos.z;
    idx = vec3_normalize(((rdVector3 *)&pAnimSlot->pos_x));
    if (((idx < 0.0f) ? (-idx > 1e-5f) : (idx > 1e-5f)) && idx != 0.0f) {
        if (((pAnimSlot->time_left < 0.0f) ? (-pAnimSlot->time_left > 1e-5f) : (pAnimSlot->time_left > 1e-5f)) && pAnimSlot->time_left != 0.0f) {
            if (sithCollision_MoveThing(F5_PTR(SithThing, pAnimSlot->sub), ((rdVector3 *)&pAnimSlot->pos_x), (idx / pAnimSlot->time_left) * frame_dt, 0) != 0.0f) {
                f32 v;
                pAnimSlot->time_left = pAnimSlot->time_left - frame_dt;
                if (pAnimSlot->time_left < 0.0f) {
                    v = 0.0f;
                } else {
                    v = pAnimSlot->time_left;
                }
                pAnimSlot->time_left = v;
                return;
            }
        }
    }
    thing2 = F5_PTR(SithThing, pAnimSlot->sub);
    if (thing2->flagsU.flags & SITH_TF_COGLINKED) {
        sithCog_ThingSendMessageEx(thing2, 0, 0xB, 0, 0, 0, 0);
    }
    thing2 = F5_PTR(SithThing, pAnimSlot->sub);
    if (thing2->type == SITH_THING_PLAYER || thing2->type == SITH_THING_ACTOR) {
        thing2->puppet_mode_view.p_thing_sbyte = 0;
    }
    if (((u32)pAnimSlot->flags) & 0x10000) {
        anim_task_register(0, tex_inst_rec_ptr_by_entry_get(pAnimSlot->control_ptr_view.h.task_register_u16), 0.0f, 0);
    }
    if (((u32)pAnimSlot->flags) & 0x40000000) {
        thing2 = F5_PTR(SithThing, pAnimSlot->sub);
        if (thing2 != 0 && thing2->state_5 == SITH_MT_PHYSICS) {
            thing2->flags3U.flags3 &= ~SITH_PF_NOUPDATE;
        }
    }
    sithAnimate_FreeAnim(pAnimSlot);
}
/* --- member 4: sithAnimate_UpdateThingFadeAnim --- */

void sithAnimate_UpdateThingFadeAnim(SithActiveAnimEntry *anim) {
    f32 cur = anim->cur + frame_dt * anim->anim_rate;
    s32 done = 0;
    if (anim->anim_rate == 0.0f) {
        done = 1;
    }
    if (anim->anim_rate < 0.0f && cur <= anim->end) {
        cur = anim->end;
        done = 1;
    } else if (anim->anim_rate > 0.0f && cur >= anim->end) {
        cur = anim->end;
        done = 1;
    }
    anim->cur = cur;
    F5_PTR(SithThing, anim->sub)->alpha = (u8)(u32)(cur * 255.0f);
    if (done) {
        if (((u32)anim->flags) & 1) {
            f32 tmp = anim->end;
            anim->end = anim->start;
            anim->start = tmp;
            anim->anim_rate = -anim->anim_rate;
        } else {
            if (((u32)anim->flags) & 0x10000) {
                anim_task_register(0, tex_inst_rec_ptr_by_entry_get(anim->control_ptr_view.h.task_register_u16), 0, 0);
            }
            if ((((u32)anim->flags) & 0x40000000) && F5_PTR(SithThing, anim->sub) != NULL && F5_PTR(SithThing, anim->sub)->state_5 == SITH_MT_PHYSICS) {
                F5_PTR(SithThing, anim->sub)->flags3U.flags3 &= ~SITH_PF_NOUPDATE;
            }
            sithAnimate_FreeAnim(anim);
        }
    }
}
/* --- member 5: sithAnimate_UpdatePullItemAnim --- */
typedef union DragCoeffU_pullpush { f32 f; u32 u; } DragCoeffU_pullpush;


void sithAnimate_UpdatePullItemAnim(SithActiveAnimEntry *pAnim)
{
  SithVec3Padded motionDir;
  f32 curFrameVal = sithAnimate_GetPuppetTrackCurFrame(F5_PTR(SithThing, pAnim->sub), ((s32)pAnim->control_ptr_view.sith_player_control_block_ptr));
  s32 bFinish = 0;
  f32 directionZ;
  f32 moveDiff;
  if (curFrameVal < pAnim->anim_rate)
  {
    moveDiff = pAnim->end - pAnim->cur_dist;
    if (moveDiff > 0.0f)
    {
      f32 savedSurfDrag = ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnim->thing)->physDragCoeffs[1])->f;
      ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnim->thing)->physDragCoeffs[1])->f = 0.0f;
      sithCollision_MoveThing(F5_PTR(SithThing, pAnim->thing), &motionDir, moveDiff, 0);
      ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnim->thing)->physDragCoeffs[1])->f = savedSurfDrag;
      bFinish = 1;
      goto after;
    }
  }
  {
    s32 frameIdx;
    u32 keyFrameVal;
    pAnim->anim_rate = curFrameVal;
    frameIdx = sithAnimate_GetAnimFrameIndex(curFrameVal, sithAnimate_numPullItemFrames, sith_animate_pull_item_table);
    keyFrameVal = sith_animate_pull_item_table[frameIdx];
    if (frameIdx != pAnim->last_frame)
    {
      track_idx_stream_acquire_gate(0xB, 1.0f);
      pAnim->last_frame = frameIdx;
    }
    if (((f32) sith_animate_pull_item_table[sithAnimate_numPullItemFrames - 1]) < curFrameVal)
    {
      bFinish = 1;
    }
    else
    {
      f32 tableDist = sith_animate_pull_item_float_table[frameIdx * 2];
      f32 frameDelta = curFrameVal - ((f32) keyFrameVal);
      f32 curDistance;
      f32 directionY;
      curDistance = pAnim->cur_dist;
      directionY = pAnim->pos_x.y;
      tableDist += sith_animate_pull_item_float_table[(frameIdx * 2) + 1] * frameDelta;
      directionZ = pAnim->pos_x.z;
      tableDist = fabsf(tableDist);
      tableDist -= curDistance;
      motionDir.x = pAnim->pos_x.x;
      motionDir.y = directionY;
      motionDir.z = directionZ;
      if (tableDist > 0.0f)
      {
        f32 totalDist = tableDist + pAnim->cur_dist;
        if (pAnim->end < totalDist)
        {
          bFinish = 1;
          moveDiff = totalDist - pAnim->end;
        }
        else
        {
          moveDiff = tableDist;
        }
        if (F5_PTR(SithThing, pAnim->thing) != 0)
        {
          f32 savedSurfDrag = ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnim->thing)->physDragCoeffs[1])->f;
          ((DragCoeffU_pullpush *)&((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnim->thing)->physDragCoeffs[1])->f)->u = 0;
          pAnim->cur_dist += sithCollision_MoveThing(F5_PTR(SithThing, pAnim->thing), &motionDir, moveDiff, 0);
          ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnim->thing)->physDragCoeffs[1])->f = savedSurfDrag;
        }
      }
    }
  }
  after:
  if ((pAnim->cur_dist >= pAnim->end) || bFinish)
  {
    SithActiveAnimEntry *pFinishedAnim = (SithActiveAnimEntry *)g_sithAnimate_pActivePushPullAnim;
    if (pFinishedAnim != 0)
    {
      if (mode_cell_ptr != 9)
      {
        sithThing_SetPos(F5_PTR(SithThing, pFinishedAnim->thing), ((rdVector3 *)&pFinishedAnim->dest_pos_vec));
      }
      F5_PTR(SithThing, pFinishedAnim->thing)->finished_anim = pFinishedAnim->thing_byte;
      sithAnimate_FindAndEnterFloorSurface(F5_PTR(SithThing, pFinishedAnim->thing), pFinishedAnim->prev_surf);
      if (((u32)pFinishedAnim->flags) & 0x10000)
      {
        anim_task_register(0, tex_inst_rec_ptr_by_entry_get(pFinishedAnim->control_ptr_view.h.task_register_u16), 0.0f, 0);
      }
      if (((u32)pFinishedAnim->flags) & 0x40000000)
      {
        SithThing *thing2 = F5_PTR(SithThing, pFinishedAnim->sub);
        if ((thing2 != 0) && (thing2->state_5 == SITH_MT_PHYSICS))
        {
          thing2->flags3U.flags3 &= ~SITH_PF_NOUPDATE;
        }
      }
      sithAnimate_FreeAnim(pFinishedAnim);
      g_sithAnimate_pActivePushPullAnim = 0;
    }
  }

}
/* --- member 6: sithAnimate_UpdatePushItemAnim --- */


void sithAnimate_UpdatePushItemAnim(SithActiveAnimEntry *pAnimSlot)
{
  SithVec3Padded itemPosVec;
  f32 val = sithAnimate_GetPuppetTrackCurFrame(F5_PTR(SithThing, pAnimSlot->sub), ((s32)pAnimSlot->control_ptr_view.sith_player_control_block_ptr));
  s32 done = 0;
  f32 diff;
  if (val < pAnimSlot->anim_rate)
  {
    diff = pAnimSlot->end - pAnimSlot->cur_dist;
    if (diff > 0.0f)
    {
      f32 saved = ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnimSlot->thing)->physDragCoeffs[1])->f;
      ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnimSlot->thing)->physDragCoeffs[1])->f = 0.0f;
      sithCollision_MoveThing(F5_PTR(SithThing, pAnimSlot->thing), &itemPosVec, diff, 0);
      ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnimSlot->thing)->physDragCoeffs[1])->f = saved;
      done = 1;
      goto after;
    }
  }
  {
    s32 idx;
    u32 tbl_val;
    pAnimSlot->anim_rate = val;
    idx = sithAnimate_GetAnimFrameIndex(val, sithAnimate_numPushItemFrames, sith_animate_push_item_table);
    tbl_val = sith_animate_push_item_table[idx];
    if (idx != pAnimSlot->last_frame)
    {
      track_idx_stream_acquire_gate(0xB, 1.0f);
      pAnimSlot->last_frame = idx;
    }
    if (((f32) sith_animate_push_item_table[sithAnimate_numPushItemFrames - 1]) < val)
    {
      done = 1;
    }
    else
    {
      f32 d = sith_animate_push_item_float_table[idx * 2];
      f32 delta = val - (f32)tbl_val;
      d += sith_animate_push_item_float_table[idx * 2 + 1] * delta;
      d -= pAnimSlot->cur_dist;
      itemPosVec.x = pAnimSlot->pos_x.x;
      itemPosVec.y = pAnimSlot->pos_x.y;
      itemPosVec.z = pAnimSlot->pos_x.z;
      if (d > 0.0f)
      {
        f32 total = d + pAnimSlot->cur_dist;
        if (pAnimSlot->end < total)
        {
          done = 1;
          diff = total - pAnimSlot->end;
        }
        else
        {
          diff = d;
        }
        if (F5_PTR(SithThing, pAnimSlot->thing) != 0)
        {
          f32 saved = ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnimSlot->thing)->physDragCoeffs[1])->f;
          ((DragCoeffU_pullpush *)&((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnimSlot->thing)->physDragCoeffs[1])->f)->u = 0;
          pAnimSlot->cur_dist += sithCollision_MoveThing(F5_PTR(SithThing, pAnimSlot->thing), &itemPosVec, diff, 0);
          ((DragCoeffU_pullpush *)&F5_PTR(SithThing, pAnimSlot->thing)->physDragCoeffs[1])->f = saved;
        }
      }
    }
  }
  after:
  if ((pAnimSlot->cur_dist >= pAnimSlot->end) || done)
  {
    SithActiveAnimEntry *p = (SithActiveAnimEntry *)g_sithAnimate_pActivePushPullAnim;
    if (p != 0)
    {
      if (mode_cell_ptr != 9)
      {
        sithThing_SetPos(F5_PTR(SithThing, p->thing), ((rdVector3 *)&p->dest_pos_vec));
      }
      F5_PTR(SithThing, p->thing)->finished_anim = p->thing_byte;
      sithAnimate_FindAndEnterFloorSurface(F5_PTR(SithThing, p->thing), p->prev_surf);
      if (((u32)p->flags) & 0x10000)
      {
        anim_task_register(0, tex_inst_rec_ptr_by_entry_get(p->control_ptr_view.h.task_register_u16), 0.0f, 0);
      }
      if (((u32)p->flags) & 0x40000000)
      {
        SithThing *thing2 = F5_PTR(SithThing, p->sub);
        if ((thing2 != 0) && (thing2->state_5 == SITH_MT_PHYSICS))
        {
          thing2->flags3U.flags3 &= ~SITH_PF_NOUPDATE;
        }
      }
      sithAnimate_FreeAnim(p);
      g_sithAnimate_pActivePushPullAnim = 0;
    }
  }

}
/* --- member 7: sithAnimate_NewAnim --- */

SithActiveAnimEntry *sithAnimate_NewAnim(void) {
    s32 idx;
    u16 u_cnt;
    u16 *tbl;
    SithActiveAnimEntry *p;
    u16 slot;
    u16 id;
    u_cnt = anim_next_slot_index;
    if (anim_next_slot_index == 0) {
        return (SithActiveAnimEntry *)0;
    }
    tbl = ((u16 *)sith_animate_table);
    idx = u_cnt - 1;
    slot = tbl[(s16)idx];
    anim_next_slot_index = idx;
    if (walk_prev_idx_s < (s32)slot) {
        walk_prev_idx_s = slot;
    }
    p = &sithAnimate_aAnims[slot];
    mem_zero_dcache(p, 0x5C);
    id = anim_next_id_counter++;
    p->id = id;
    if (anim_next_id_counter == 0) {
        anim_next_id_counter++;
    }
    return p;
}

/* --- member 8: sithAnimate_GetThingFloorSurface --- */

s32 sithAnimate_GetThingFloorSurface(void *pThing) {
    F5Vec3f moveNormVec;
    
    f32 moveSizeFloat;
    void *collisionSlotPtr;
    s32 ret;
    

    moveSizeFloat = (f32)((SithThing *)pThing)->movesizeU.movesize;
    moveNormVec.x = -def_plane_nrm_x.x;
    moveNormVec.y = -def_plane_nrm_x.y;
    moveNormVec.z = -def_plane_nrm_x.z;
    sithCollision_SearchForCollisions(((SithThing *)pThing)->inSector.sectorIndex, 0, (s8 *)&((SithThing *)pThing)->pos.x, &moveNormVec, moveSizeFloat * 4.0f * F5_INV_FX12_F, moveSizeFloat * 0.5f * F5_INV_FX12_F, 0x2812);
    while ((collisionSlotPtr = sithCollision_PopStack()) != NULL) {
        if (*(u8 *)collisionSlotPtr & 2) {
            ret = ((SithFloorCollisionSlot *)collisionSlotPtr)->p_surface;
            rs3d_draw_slot_idx -= 1;
            return ret;
        }
    }
    rs3d_draw_slot_idx -= 1;
    return 0;
}
/* --- member 9: sithAnimate_FreeAllAnims --- */

void sithAnimate_FreeAllAnims(void) {
    s32 i;

    mem_zero_dcache((s32)&(*(s32 *)sithAnimate_aAnims), 0x1140);
    for (i = 0x2F; i >= 0; i--) {
        sith_animate_table[i] = 0x2F - i;
    }
    anim_next_slot_index = 0x30;
    walk_prev_idx_s = 0;
    anim_next_id_counter = 0xA9D;
    g_sithAnimate_pActivePushPullAnim = 0;
}

/* --- member 10: sithAnimate_FinishAnim --- */

void sithAnimate_FinishAnim(void *animRecPtr) {
    void *animSubRecPtr;

    if ((((SithActiveAnimEntry *)animRecPtr)->flags) & 0x10000) {
        anim_task_register(0, tex_inst_rec_ptr_by_entry_get(((SithActiveAnimEntry *)animRecPtr)->control_ptr_view.h.task_register_u16), 0, 0);
    }
    if ((((SithActiveAnimEntry *)animRecPtr)->flags) & 0x40000000) {
        animSubRecPtr = F5_PTR(void, ((SithActiveAnimEntry *)animRecPtr)->sub);
        if ((animSubRecPtr != NULL) && (((SithThing *)animSubRecPtr)->state_5 == SITH_MT_PHYSICS)) {
            ((SithThing *)animSubRecPtr)->flags3U.flags3_s &= ~SITH_PF_NOUPDATE;
        }
    }
    sithAnimate_FreeAnim(animRecPtr);
}
/* --- member 11: sithAnimate_FreeThingAnims --- */

void sithAnimate_FreeThingAnims(int target_id)
{
  int animFlagMask40000;
  int rec_countdown;
  SithActiveAnimEntry *rec_walk_ptr;
  rec_walk_ptr = sithAnimate_aAnims;
  if ((-1) < walk_prev_idx_s)
  {
    animFlagMask40000 = 0x40000;
    rec_countdown = walk_prev_idx_s + 1;
    do
    {
      if (((((u32)rec_walk_ptr->flags) & animFlagMask40000) != 0) && (((int)rec_walk_ptr->sub) == target_id))
      {
        sithAnimate_FreeAnim(rec_walk_ptr);
      }
      rec_countdown = rec_countdown + (-1);
      rec_walk_ptr = rec_walk_ptr + 1;
    }
    while (rec_countdown != 0);
  }
  return;
}

/* --- member 12: sithAnimate_GetAnim --- */

s32 *sithAnimate_GetAnim(s32 record_match_key) {
    s32 i;
    if (record_match_key != -1) {
        for (i = 0; i <= walk_prev_idx_s; i++) {
            SithActiveAnimEntry *rec = &sithAnimate_aAnims[i];
            if (rec->flags != 0 && rec->id == record_match_key) {
                return (s32 *)rec;
            }
        }
    }
    return NULL;
}

/* --- member 13: sithAnimate_GetAnimByKey --- */

void *sithAnimate_GetAnimByKey(u16 record_match_key) {
    s32 i;
    for (i = 0; i <= walk_prev_idx_s; i++) {
        if (sithAnimate_aAnims[i].flags != 0 && sithAnimate_aAnims[i].key == record_match_key) {
            return &sithAnimate_aAnims[i];
        }
    }
    return (void *)0;
}

/* --- member 14: sithAnimate_CameraZoom --- */
void *sithAnimate_CameraZoom(f32 targetFov, f32 zoomTimeDelta) {
    SithThing *pZoomAnimSlot;

    pZoomAnimSlot = NULL;
    if ((targetFov - F5_PTR(SithPlayerControlBlock, player_ctrl_ptr)->fovDeg) != 0.0f) {
        pZoomAnimSlot = sithAnimate_NewAnim();
        if (pZoomAnimSlot != NULL) {
            pZoomAnimSlot->orient.rvec.z = 0.0f;
            pZoomAnimSlot->orient.lvec.x = (f32) (1.0f / zoomTimeDelta);
            ((SithActiveAnimEntry *)pZoomAnimSlot)->flags = 0x04000000;
            ((SithActiveAnimEntry *)pZoomAnimSlot)->sub = (u32)player_ctrl_ptr;
            pZoomAnimSlot->orient.lvec.y = F5_PTR(SithPlayerControlBlock, player_ctrl_ptr)->fovDeg;
            pZoomAnimSlot->orient.lvec.z = targetFov;
        }
    }
    return pZoomAnimSlot;
}

/* --- member 15: sithAnimate_StartSectorLightAnim --- */

void *sithAnimate_StartSectorLightAnim(void *pSector, F5Vec3f *pNewLight, f32 timeDelta, s32 flags) {
    F5Vec3f diff;
    
    s32 flag = flags & 1;
    diff.x = pNewLight->x - (f32)*(u8 *)&((SithSectorTintBytes *)pSector)->diff_x;
    diff.y = pNewLight->y - (f32)*(u8 *)&((SithSectorTintBytes *)pSector)->diff_y;
    diff.z = pNewLight->z - (f32)*(u8 *)&((SithSectorTintBytes *)pSector)->diff_z;
    if (diff.x != 0.0f || diff.y != 0.0f || diff.z != 0.0f) {
        s8 *obj = (s8 *)sithAnimate_NewAnim();
        if (obj != NULL) {
            ((SithActiveAnimEntry *)obj)->flags = flag | 0x02400000;
            ((SithActiveAnimEntry *)obj)->control_ptr_view.sith_player_control_block_ptr = (u32)pSector;
            ((SithActiveAnimEntry *)obj)->pos_x.x = (f32)*(u8 *)&((SithSectorTintBytes *)pSector)->diff_x;
            ((SithActiveAnimEntry *)obj)->pos_x.y = (f32)*(u8 *)&((SithSectorTintBytes *)pSector)->diff_y;
            ((SithActiveAnimEntry *)obj)->pos_x.z = (f32)*(u8 *)&((SithSectorTintBytes *)pSector)->diff_z;
            ((SithActiveAnimEntry *)obj)->dest_pos_vec.x = pNewLight->x;
            ((SithActiveAnimEntry *)obj)->dest_pos_vec.y = pNewLight->y;
            ((SithActiveAnimEntry *)obj)->dest_pos_vec.z = pNewLight->z;
            ((SithActiveAnimEntry *)obj)->lerp_rate = 1.0f / timeDelta;
            return obj;
        }
    }
    return NULL;
}
/* --- member 16: sithAnimate_StartMaterialAnim --- */
void *sithAnimate_StartMaterialAnim(u16 matEntryIdxArg, f32 fpsFloat, s32 animFlagsArg) {
    s32 tmp;
    void *p;
    void *rec;
    rec = F5_PTR(void, tex_inst_rec_ptr_by_entry_get(matEntryIdxArg));
    if (((InstRec *)rec)->anim_idx == 0xFF) {
        return (void *)0;
    }
    p = sithAnimate_NewAnim();
    if (p == (void *)0) {
        return (void *)0;
    }
    if (animFlagsArg & 4) {
        tmp = 2;
    } else if (animFlagsArg & 2) {
        tmp = 1;
    } else {
        tmp = 0;
    }
    ((SithActiveAnimEntry *)p)->control_ptr_view.sith_player_control_block_ptr = matEntryIdxArg;
    ((SithActiveAnimEntry *)p)->flags = (animFlagsArg & 0xFFFF) | 0x210000;
    anim_task_register(p, rec, fpsFloat, tmp);
    return p;
}
/* --- member 17: sithAnimate_StartSurfaceAnim --- */
/* retail_fp_rodata constants (from retail ROM):
 *   f32 g_sithAnimate_surfaceStartFrameTwo @ 0x410b78c4 = 2.0f (0x40000000) [$at]
 *   f32 g_sithAnimate_surfaceStartFrameOne @ 0x410b78c8 = 1.0f (0x3f800000) [$at]
 */

void *sithAnimate_StartSurfaceAnim(s32 thingPtrArg, f32 fpsFloat, s32 animFlagsArg) {
    void *animSlotPtr;

    animSlotPtr = sithAnimate_NewAnim();
    if (animSlotPtr == NULL) {
        return NULL;
    }
        if (animFlagsArg & 4) {
            ((SithActiveAnimEntry *)animSlotPtr)->cur = 2.0f;
        } else if (animFlagsArg & 2) {
            ((SithActiveAnimEntry *)animSlotPtr)->cur = 1.0f;
        } else {
            ((SithActiveAnimEntry *)animSlotPtr)->cur = 0.0f;
        }
        ((SithActiveAnimEntry *)animSlotPtr)->flags = (s32) ((animFlagsArg & 0xFFFF) | 0x220000);
        ((SithActiveAnimEntry *)animSlotPtr)->lerp_rate = fpsFloat;
        ((SithActiveAnimEntry *)animSlotPtr)->control_ptr_view.sith_player_control_block_ptr = sithThing_GetThingIndex(thingPtrArg);
        ((SithActiveAnimEntry *)animSlotPtr)->last_frame = (u8) wp_entry_tex_frame_count_get(sithSurface_getDefaultMaterialIndex(thingPtrArg));
    return animSlotPtr;
}
/* --- member 18: sithAnimate_PullItem --- */

void *sithAnimate_PullItem(s32 actorSigArg, void *pItemThing, void *pDirectionVec, s32 trackNumArg) {
    s32 floorSurfHandleVal;
    s32 floorSurfaceVal;
    void *newAnimSlotPtr;

    newAnimSlotPtr = sithAnimate_NewAnim();
    if (newAnimSlotPtr == NULL) {
        return NULL;
    }
    ((SithActiveAnimEntry *)newAnimSlotPtr)->sub = (u32)actorSigArg;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->thing = (u32)pItemThing;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->flags = 0x40020;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->control_ptr_view.sith_player_control_block_ptr = (u32)trackNumArg;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->end = 0.2f;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->thing_byte = (u8)((SithThing *)pItemThing)->finished_anim;
    floorSurfaceVal = sithAnimate_GetThingFloorSurface(pItemThing);
    ((SithActiveAnimEntry *)newAnimSlotPtr)->pos_x.x = (f32)((SithVec3Padded *)pDirectionVec)->x;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->pos_x.y = (f32)((SithVec3Padded *)pDirectionVec)->y;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->pos_x.z = (f32)((SithVec3Padded *)pDirectionVec)->z;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->dest_pos_vec.x = (f32)(((SithThing *)pItemThing)->pos.x + (((SithVec3Padded *)pDirectionVec)->x * 0.2f));
    ((SithActiveAnimEntry *)newAnimSlotPtr)->dest_pos_vec.y = (f32)(((SithThing *)pItemThing)->pos.y + (((SithVec3Padded *)pDirectionVec)->y * 0.2f));
    ((SithActiveAnimEntry *)newAnimSlotPtr)->prev_surf = floorSurfaceVal;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->dest_pos_vec.z = (f32)(((SithThing *)pItemThing)->pos.z + (((SithVec3Padded *)pDirectionVec)->z * 0.2f));
    ((SithThing *)pItemThing)->finished_anim = SITH_COLLIDE_NONE;
    floorSurfHandleVal = ((SithActiveAnimEntry *)newAnimSlotPtr)->prev_surf;
    if (floorSurfHandleVal != 0) {
        sithAnimate_EnterFloorSurface(pItemThing, floorSurfHandleVal);
    }
    g_sithAnimate_pActivePushPullAnim = (s32) newAnimSlotPtr;
    return newAnimSlotPtr;
}
/* --- member 19: sithAnimate_PushItem --- */

void *sithAnimate_PushItem(s32 actorSigArg, void *pItemThing, void *pDirectionVec, s32 trackNumArg) {
    s32 floorSurfHandleVal;
    s32 floorSurfaceVal;
    void *newAnimSlotPtr;

    newAnimSlotPtr = sithAnimate_NewAnim();
    if (newAnimSlotPtr == NULL) {
        return NULL;
    }
    ((SithActiveAnimEntry *)newAnimSlotPtr)->sub = (u32)actorSigArg;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->thing = (u32)pItemThing;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->flags = 0x40010;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->control_ptr_view.sith_player_control_block_ptr = (u32)trackNumArg;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->anim_rate = 0.002f;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->end = 0.2f;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->thing_byte = (u8)((SithThing *)pItemThing)->finished_anim;
    floorSurfaceVal = sithAnimate_GetThingFloorSurface(pItemThing);
    ((SithActiveAnimEntry *)newAnimSlotPtr)->pos_x.x = (f32)((SithVec3Padded *)pDirectionVec)->x;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->pos_x.y = (f32)((SithVec3Padded *)pDirectionVec)->y;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->pos_x.z = (f32)((SithVec3Padded *)pDirectionVec)->z;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->dest_pos_vec.x = (f32)(((SithThing *)pItemThing)->pos.x + (((SithVec3Padded *)pDirectionVec)->x * 0.2f));
    ((SithActiveAnimEntry *)newAnimSlotPtr)->dest_pos_vec.y = (f32)(((SithThing *)pItemThing)->pos.y + (((SithVec3Padded *)pDirectionVec)->y * 0.2f));
    ((SithActiveAnimEntry *)newAnimSlotPtr)->prev_surf = floorSurfaceVal;
    ((SithActiveAnimEntry *)newAnimSlotPtr)->dest_pos_vec.z = (f32)(((SithThing *)pItemThing)->pos.z + (((SithVec3Padded *)pDirectionVec)->z * 0.2f));
    ((SithThing *)pItemThing)->finished_anim = SITH_COLLIDE_NONE;
    floorSurfHandleVal = ((SithActiveAnimEntry *)newAnimSlotPtr)->prev_surf;
    if (floorSurfHandleVal != 0) {
        sithAnimate_EnterFloorSurface(pItemThing, floorSurfHandleVal);
    }
    g_sithAnimate_pActivePushPullAnim = (s32) newAnimSlotPtr;
    return newAnimSlotPtr;
}
/* --- member 20: sithAnimate_StartSpriteAnim --- */
/* retail_fp_rodata constants (from retail ROM):
 *   f32 g_sithAnimate_spriteStartFrameTwo @ 0x410b78d8 = 2.0f (0x40000000) [$at]
 *   f32 g_sithAnimate_spriteStartFrameOne @ 0x410b78dc = 1.0f (0x3f800000) [$at]
 */

void *sithAnimate_StartSpriteAnim(s32 spriteThingPtrWord, f32 msecPerFrameValue, s32 animFlagsWord) {
    void *animSlotPtr;

    animSlotPtr = sithAnimate_NewAnim();
    if (animSlotPtr == NULL) {
        return NULL;
    }
        if (animFlagsWord & 4) {
            ((SithActiveAnimEntry *)animSlotPtr)->cur = 2.0f;
        } else if (animFlagsWord & 2) {
            ((SithActiveAnimEntry *)animSlotPtr)->cur = 1.0f;
        } else {
            ((SithActiveAnimEntry *)animSlotPtr)->cur = 0.0f;
        }
    ((SithActiveAnimEntry *)animSlotPtr)->flags = (s32) ((animFlagsWord & 0xFFFF) | 0x2C0000);
    ((SithActiveAnimEntry *)animSlotPtr)->sub = (u32)spriteThingPtrWord;
    ((SithActiveAnimEntry *)animSlotPtr)->lerp_rate = msecPerFrameValue;
    return animSlotPtr;
}

/* --- member 21: sithAnimate_StartSpriteSizeAnim --- */

typedef union SithSpriteSizeAnimUnion { SithActiveAnimEntry s; u32 raw[sizeof(SithActiveAnimEntry)/4]; } SithSpriteSizeAnimUnion;
void *sithAnimate_StartSpriteSizeAnim(void *pSpriteThingPtr, F5Vec3f *startVecPtr, F5Vec3f *endVecPtr, f32 timeDeltaFloat)
{
  void *p;
  f32 inv;
  f32 x;
  p = sithAnimate_NewAnim();
  if (p == NULL)
  {
    return (void *) 0;
  }
  inv = 1.0f / timeDeltaFloat;
  ((SithSpriteSizeAnimUnion *)p)->s.pos_x.x = startVecPtr->x;
  ((SithSpriteSizeAnimUnion *)p)->s.pos_x.y = startVecPtr->y;
  ((SithSpriteSizeAnimUnion *)p)->s.pos_x.z = startVecPtr->z;
  ((SithSpriteSizeAnimUnion *)p)->s.dest_pos_vec.x = endVecPtr->x;
  ((SithSpriteSizeAnimUnion *)p)->s.dest_pos_vec.y = endVecPtr->y;
  ((SithSpriteSizeAnimUnion *)p)->s.dest_pos_vec.z = endVecPtr->z;
  ((SithSpriteSizeAnimUnion *)p)->s.lerp_t = 0;
  ((SithSpriteSizeAnimUnion *)p)->s.lerp_rate = inv;
  x = startVecPtr->x;
  ((SithSpriteSizeAnimUnion *)p)->s.flags = 0x10040000;
  ((SithSpriteSizeAnimUnion *)p)->s.sub = (u32)pSpriteThingPtr;
  ((SithThing *)pSpriteThingPtr)->endurance = x;
  ((SithThing *)pSpriteThingPtr)->extraThrust = startVecPtr->y;
  ((SithThing *)pSpriteThingPtr)->maxThrust = startVecPtr->z;
  return p;
}
/* --- member 22: sithAnimate_StartThingMoveToPos --- */
void *sithAnimate_StartThingMoveToPos(void *pThing, void *pPosVecPtr, f32 timeFloat) {
    u8 kind;
    void *p;
    p = sithAnimate_NewAnim();
    if (p == (void *)0) {
        kind = ((SithThing *)pThing)->type;
        if (kind == 0xA || kind == 2) {
            ((SithThing *)pThing)->puppet_mode_view.p_thing_sbyte = 0;
        }
        return (void *)0;
    }
    ((SithActiveAnimEntry *)p)->time_left = timeFloat;
    ((SithActiveAnimEntry *)p)->dest_pos_vec.x = ((F5Vec3f *)pPosVecPtr)->x;
    ((SithActiveAnimEntry *)p)->dest_pos_vec.y = ((F5Vec3f *)pPosVecPtr)->y;
    ((SithActiveAnimEntry *)p)->sub = (u32)pThing;
    ((SithActiveAnimEntry *)p)->flags = 0x40040000;
    ((SithActiveAnimEntry *)p)->dest_pos_vec.z = ((F5Vec3f *)pPosVecPtr)->z;
    if (((SithThing *)pThing)->state_5 == SITH_MT_PHYSICS) {
        ((SithThing *)pThing)->flags3U.flags3 |= SITH_PF_NOUPDATE;
    }
    return p;
}
/* --- member 23: sithAnimate_StartThingFadeAnim --- */

void *sithAnimate_StartThingFadeAnim(s32 thingPtrWord, f32 startFadeValue, f32 endFadeValue, f32 fadeTimeDelta, s32 animFlagsWord)
{
  void *p;
  f32 diff;
  s32 f;
  f = animFlagsWord;
  f = f & 1;
  diff = endFadeValue - startFadeValue;
  if (diff == 0.0f)
  {
    return (void *) 0;
  }
  p = sithAnimate_NewAnim();
  if (p == NULL)
  {
    return (void *) 0;
  }
  ((SithActiveAnimEntry *)p)->sub = (u32)thingPtrWord;
  ((SithActiveAnimEntry *)p)->flags = f | 0x08040000;
  ((SithActiveAnimEntry *)p)->cur = startFadeValue;
  ((SithActiveAnimEntry *)p)->start = startFadeValue;
  ((SithActiveAnimEntry *)p)->end = endFadeValue;
  ((SithActiveAnimEntry *)p)->anim_rate = diff / fadeTimeDelta;
  return p;
}

/* --- member 24: sithAnimate_StartThingLightAnim --- */
void *sithAnimate_StartThingLightAnim(void *pThing, F5Vec4fPadded *lightColorVec, f32 timeDelta, s32 animFlags) {
    F5Vec4fPadded diff;
    s8 *sub = (s8 *)&((SithThing *)pThing)->tintFlags;
    s32 flag = animFlags & 1;
    s8 *obj;
    diff.x = lightColorVec->x - (f32)((SithThing *)(sub - 0xAC))->diff_x;
    diff.y = lightColorVec->y - (f32)((SithThing *)(sub - 0xAC))->diff_y;
    diff.z = lightColorVec->z - (f32)((SithThing *)(sub - 0xAC))->diff_z;
    diff.w = lightColorVec->w - ((SithThing *)(sub - 0xAC))->light_color_vec_flt;
    if (diff.x == 0.0f && diff.y == 0.0f && diff.z == 0.0f && diff.w == 0.0f) {
        return NULL;
    }
    obj = (s8 *)sithAnimate_NewAnim();
    if (obj == NULL) {
        return NULL;
    }
    {
        s32 prev = ((SithThing *)pThing)->flagsU.flags;
        ((SithActiveAnimEntry *)obj)->flags = flag | 0x440000;
        ((SithActiveAnimEntry *)obj)->sub = (u32)pThing;
        ((SithThing *)pThing)->flagsU.flags = prev | 1;
    }
    ((SithActiveAnimEntry *)obj)->pos_x.x = (f32)((SithThing *)(sub - 0xAC))->diff_x;
    ((SithActiveAnimEntry *)obj)->pos_x.y = (f32)((SithThing *)(sub - 0xAC))->diff_y;
    ((SithActiveAnimEntry *)obj)->pos_x.z = (f32)((SithThing *)(sub - 0xAC))->diff_z;
    ((SithActiveAnimEntry *)obj)->dest_pos_vec.x = lightColorVec->x;
    ((SithActiveAnimEntry *)obj)->dest_pos_vec.y = lightColorVec->y;
    ((SithActiveAnimEntry *)obj)->dest_pos_vec.z = lightColorVec->z;
    ((SithActiveAnimEntry *)obj)->start = ((SithThing *)(sub - 0xAC))->light_color_vec_flt;
    ((SithActiveAnimEntry *)obj)->end = lightColorVec->w;
    ((SithActiveAnimEntry *)obj)->lerp_rate = 1.0f / timeDelta;
    return obj;
}
/* --- member 25: sithAnimate_FinishPushPullAnim --- */

void sithAnimate_FinishPushPullAnim(void) {
    s32 pushPullAnimPtr;
    void *linkedAnimPtr;

    pushPullAnimPtr = g_sithAnimate_pActivePushPullAnim;
    if (pushPullAnimPtr != 0) {
        if (mode_cell_ptr != 9) {
            sithThing_SetPos(((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->thing, &((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->dest_pos_vec);
        }
        F5_PTR(SithThing, ((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->thing)->finished_anim = (u8) ((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->thing_byte;
        sithAnimate_FindAndEnterFloorSurface(F5_PTR(void, ((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->thing), ((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->prev_surf);
        if (((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->flags & 0x10000) {
            anim_task_register(0, tex_inst_rec_ptr_by_entry_get(((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->control_ptr_view.h.task_register_u16), 0, 0);
        }
        if (((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->flags & 0x40000000) {
            linkedAnimPtr = F5_PTR(void, ((SithActiveAnimEntry *)((u32)pushPullAnimPtr))->sub);
            if ((linkedAnimPtr != NULL) && (((SithThing *)linkedAnimPtr)->state_5 == SITH_MT_PHYSICS)) {
                ((SithThing *)linkedAnimPtr)->flags3U.flags3_s = (s32) (((SithThing *)linkedAnimPtr)->flags3U.flags3_s & ~SITH_PF_NOUPDATE);
            }
        }
        sithAnimate_FreeAnim(pushPullAnimPtr);
        g_sithAnimate_pActivePushPullAnim = 0;
    }
}
/* --- member 26: sithAnimate_FreeAnim --- */

void sithAnimate_FreeAnim(SithActiveAnimEntry *animSlotPtr) {
    s32 idx;
    s32 i;
    u16 slot;
    idx = animSlotPtr - sithAnimate_aAnims;
    slot = anim_next_slot_index;
    animSlotPtr->flags = 0;
    anim_next_slot_index = slot + 1;
    sith_animate_table[(s16)slot] = idx;
    if (idx == walk_prev_idx_s) {
        i = idx - 1;
        while (i >= 0 && sithAnimate_aAnims[i].flags == 0) {
            i--;
        }
        walk_prev_idx_s = i;
    }
}

/* --- member 27: sithAnimate_GetPuppetTrackCurFrame --- */

f32 sithAnimate_GetPuppetTrackCurFrame(SithThing *owner_ptr, s32 entry_idx)
{
  RdPuppet *puppet = F5_PTR(RdPuppet, owner_ptr->puppetEntriesU.stop_key_s32);
  return puppet->tracks[entry_idx].cur_frame;
}

/* --- member 28: sithAnimate_GetAnimFrameIndex --- */
s32 sithAnimate_GetAnimFrameIndex(f32 frameFloat, u32 frameCount, u8 *animFrameTable) {
    u32 curFrameNum;
    u32 scanIdx;
    u32 frameIndexResult;

    curFrameNum = (u32)frameFloat;
    frameIndexResult = 0;
    for (scanIdx = 1; scanIdx < frameCount; scanIdx++) {
        if (curFrameNum < animFrameTable[scanIdx]) {
            break;
        }
        frameIndexResult = scanIdx;
    }
    return frameIndexResult;
}

/* --- member 29: sithAnimate_EnterFloorSurface --- */

void sithAnimate_EnterFloorSurface(int payload_arg,u32 *flags_ptr)

{
  if ((flags_ptr != (u32 *)0x0 && payload_arg != 0) && ((*flags_ptr & 2) != 0)) {
    sithCog_SurfaceSendMessageEx(flags_ptr,payload_arg,7,0,0,0,0);
  }
  return;
}

/* --- member 30: sithAnimate_FindAndEnterFloorSurface --- */
/* retail_fp_rodata constants (from retail ROM):
 *   f32 def_plane_nrm_x @ 0x4004a398 = 0.0f (0x00000000)
 *   f32 g_sithAnimate_floorProbeMaxSizeScale @ 0x410b78ec = 4.0f (0x40800000) [$at]
 *   f32 g_sithAnimate_floorProbeRadiusScale @ 0x410b78f0 = 0.5f (0x3f000000) [$at]
 *   f32 g_sithAnimate_movesizeFixedToFloatScale @ 0x410b78f4 = 0.00024414062f (0x39800000) [$at]
 */
void sithAnimate_FindAndEnterFloorSurface(SithThing *pThing, s32 pPrevSurfWord) {
    f32 moveNormVec[3];
    
    f32 moveSizeFloat;
    s32 *pSurface;
    SithFloorCollisionSlot *pCollisionSlot;
    moveSizeFloat = (f32) pThing->movesizeU.movesize;
    pSurface = NULL;
    moveNormVec[0] = -(*(f32 *)(((f32 *)(&def_plane_nrm_x))));
    moveNormVec[1] = -((((f32 *)(&def_plane_nrm_x)))[1]);
    moveNormVec[2] = -((((f32 *)(&def_plane_nrm_x)))[2]);
    sithCollision_SearchForCollisions(pThing->inSector.sectorIndex, 0, &pThing->pos, moveNormVec, moveSizeFloat * 4.0f * F5_INV_FX12_F, moveSizeFloat * 0.5f * F5_INV_FX12_F, 0x2812);
loop_1:
    pCollisionSlot = sithCollision_PopStack();
    if (pCollisionSlot != NULL) {
        if (!(pCollisionSlot->flags_u8 & 2) || (pSurface = F5_PTR(s32, pCollisionSlot->p_surface), (pSurface == F5_PTR(s32, pPrevSurfWord)))) {
            goto loop_1;
        }
    }
    rs3d_draw_slot_idx -= 1;
    if ((pSurface != NULL) && (*pSurface & 2)) {
        sithCog_SurfaceSendMessageEx(pSurface, pThing, 6, 0, 0, 0, 0);
    }
}
/* --- member 31: sithAnimate_UpdateCameraZoomAnim --- */
void sithAnimate_UpdateCameraZoomAnim(void *pAnim) {
    f32 t;
    void *sub;
    void *sub2;
    t = ((SithActiveAnimEntry *)pAnim)->lerp_t + frame_dt * ((SithActiveAnimEntry *)pAnim)->lerp_rate;
    sub = F5_PTR(void, ((SithActiveAnimEntry *)pAnim)->sub);
    ((SithActiveAnimEntry *)pAnim)->lerp_t = t;
    if (t > 1.0f) {
        *(f32 *)&((SithThing *)sub)->p_anim_byte = ((SithActiveAnimEntry *)pAnim)->anim_end_val;
        if (((SithActiveAnimEntry *)pAnim)->flags & 0x10000) {
            anim_task_register(0, tex_inst_rec_ptr_by_entry_get(((SithActiveAnimEntry *)pAnim)->control_ptr_view.h.task_register_u16), 0.0f, 0);
        }
        if (((SithActiveAnimEntry *)pAnim)->flags & 0x40000000) {
            sub2 = F5_PTR(void, ((SithActiveAnimEntry *)pAnim)->sub);
            if (sub2 != (void *)0 && ((SithThing *)sub2)->state_5 == SITH_MT_PHYSICS) {
                ((SithThing *)sub2)->flags3U.flags3 &= ~SITH_PF_NOUPDATE;
            }
        }
        sithAnimate_FreeAnim(pAnim);
        return;
    }
    *(f32 *)&((SithThing *)sub)->p_anim_byte = math_ease_in_out_quad(t) * (((SithActiveAnimEntry *)pAnim)->anim_end_val - ((SithActiveAnimEntry *)pAnim)->anim_start_val) + ((SithActiveAnimEntry *)pAnim)->anim_start_val;
}
/* --- member 32: sithAnimate_UpdatePageFlipAnim --- */
void sithAnimate_UpdatePageFlipAnim(void *pAnimSlot)
{
  f32 *curFPtrVal;
  s32 max_i;
  f32 cur_f;
  int bFinishZeroVal;
  s32 flags;
  s32 done;
  void *sub;
  max_i = wp_entry_tex_frame_count_get(F5_PTR(SithThingMeshHeader, F5_PTR(SithThing, ((SithActiveAnimEntry *)pAnimSlot)->sub)->aux88U.aux88p)->masked_id_or_flag_word);
  cur_f = ((SithActiveAnimEntry *)pAnimSlot)->cur + (((SithActiveAnimEntry *)pAnimSlot)->lerp_rate * frame_dt);
  done = 0;
  ((SithActiveAnimEntry *)pAnimSlot)->cur = cur_f;
  bFinishZeroVal = 0;
  if (cur_f >= ((f32) max_i))
  {
    flags = ((SithActiveAnimEntry *)pAnimSlot)->flags;
    if (flags & 1)
    {
      cur_f -= (f32) max_i;
      ((SithActiveAnimEntry *)pAnimSlot)->cur = cur_f;
      if (flags & 2)
      {
        curFPtrVal = &cur_f;
        ((SithActiveAnimEntry *)pAnimSlot)->cur = (*curFPtrVal) + 1.0f;
      }
      else
        if (flags & 4)
      {
        ((SithActiveAnimEntry *)pAnimSlot)->cur = cur_f + 2.0f;
      }
    }
    else
    {
      done = 1;
      if (flags & 8)
      {
        ((SithActiveAnimEntry *)pAnimSlot)->cur = 0.0f;
      }
      else
      {
        ((SithActiveAnimEntry *)pAnimSlot)->cur = ((f32) max_i) - 1.0f;
      }
    }
  }
  sub = F5_PTR(void, ((SithActiveAnimEntry *)pAnimSlot)->sub);
  ((SithActorCombatState *)&((SithThing *)sub)->flags2U)->color_bytes_view.b.b5 = (u8) ((u32) (((SithActiveAnimEntry *)pAnimSlot)->cur));
  if (done != bFinishZeroVal)
  {
    sithAnimate_FreeAnim(pAnimSlot);
  }
}
/* --- member 33: sithAnimate_UpdateSurfacePageFlipAnim --- */
void sithAnimate_UpdateSurfacePageFlipAnim(void *pAnimSlot) {
    f32 curFrameFloat;
    f32 endFrameFloat;
    f32 wrappedFrameFloat;
    s32 animFlagsWord;
    s32 bDone;
    void *entry;

    bDone = 0;
    curFrameFloat = ((SithActiveAnimEntry *)pAnimSlot)->cur + ((SithActiveAnimEntry *)pAnimSlot)->lerp_rate * frame_dt;
    entry = F5_PTR_LOAD(((s8 *)F5_PTR_GET(wp_ctx_ptr, void) + 0xC), u8) + (s32)((SithActiveAnimEntry *)pAnimSlot)->control_ptr_view.sith_player_control_block_ptr * 8;
    endFrameFloat = (f32)((SithActiveAnimEntry *)pAnimSlot)->last_frame;
    ((SithActiveAnimEntry *)pAnimSlot)->cur = curFrameFloat;
    if (endFrameFloat <= curFrameFloat) {
        animFlagsWord = ((SithActiveAnimEntry *)pAnimSlot)->flags;
        if (animFlagsWord & 1) {
            wrappedFrameFloat = curFrameFloat - endFrameFloat;
            ((SithActiveAnimEntry *)pAnimSlot)->cur = wrappedFrameFloat;
            if (animFlagsWord & 2) {
                ((SithActiveAnimEntry *)pAnimSlot)->cur = wrappedFrameFloat + 1.0f;
            } else if (animFlagsWord & 4) {
                ((SithActiveAnimEntry *)pAnimSlot)->cur = wrappedFrameFloat + 2.0f;
            }
        } else {
            bDone = 1;
            if (animFlagsWord & 8) {
                ((SithActiveAnimEntry *)pAnimSlot)->cur = 0.0f;
            } else {
                ((SithActiveAnimEntry *)pAnimSlot)->cur = endFrameFloat - 1.0f;
            }
        }
    }
    sithSurface_SetWallCel(entry, (u32)((SithActiveAnimEntry *)pAnimSlot)->cur);
    if (bDone != 0) {
        sithAnimate_FreeAnim(pAnimSlot);
    }
}