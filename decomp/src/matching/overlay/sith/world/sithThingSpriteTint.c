/* MATCHING TIER-1 GROUP TU (7 fns): sithFX_UpdateSpriteTintPulse + sithFX_UpdateDistanceFadeAlpha + sithFX_UpdateAnimMoveSequencer + sithWorld_allocRenderTrailStateIfEnabled + sithThing_initSpriteFromModel + anim_move_sequencer_entry_alloc + sithFX_LinkActorSubrecordSlot
   union 0x4106aef0..0x4106b8e4 (2548 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "sith_types.h"
#include "types.h"

/* --- member 0 (head): sithFX_UpdateSpriteTintPulse --- */


extern u32 world_ptr;
extern f32 time_accum_f;
extern f32 frame_dt;

extern void sithThing_DestroyThing(SithThing *);
extern void get_node_world_matrix_via_link_chain_to_dst(SithThing *, u8, u8 *);
extern void sithThing_SetSector(SithThing *, s32, s32);
extern f32 math_sin(f32);
extern f32 float_fmod_wrap(f32, f32);
extern void rgb_selector_blend_calc(u8 *, f32, f32, f32);
extern s32 rand_next(void);
extern void record_table16_insert(SithSpriteTintAgeSub *);

extern F5_PTR_CELL(F5Vec3f) motion_cull_ctx_pp;
extern f32 g_sithRender_fadeEndDistScale;
extern f32 g_sithRender_fadeStartDistScale;
extern u8 g_sys_bLowMemSkipFx;
extern SithThing *texture_quad_instance_construct(s32);
extern void sprite_billboard_node_update(SithThing *);
extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache();
extern s32 sithSector_GetSectorIndex(s32);

void sithFX_UpdateSpriteTintPulse(SithThing *pActor) {
    SithActorCombatState *actorState = ((SithSpriteTintPulseState *)&pActor->flags2U.flags2);
    SithThing *thing;
    SithSpriteTintPulseSub *spriteTintPulseSub;
    SithSpriteTintAgeSub *spriteTintAgeSub;

    if ((pActor->aux90U.aux90 & 7) != 4) {
        sithThing_DestroyThing(pActor);
        return;
    }
    thing = ((SithThing *)pActor->flags2U.flags2);
    spriteTintPulseSub = F5_PTR(SithSpriteTintPulseSub, pActor->aux88U.aux88p);
    spriteTintAgeSub = F5_PTR(SithSpriteTintAgeSub, actorState->linked_thing_or_deadline_word);
    if (thing != 0 && thing->type != SITH_THING_FREE) {
        get_node_world_matrix_via_link_chain_to_dst(thing, actorState->color_bytes_view.b.b4, ((u8 *)&pActor->orient));
        {
            s32 idx = thing->inSector.sectorIndex;
            f32 valF3 = pActor->orient.dvec.x;
            f32 valF = pActor->orient.dvec.y;
            f32 valF2 = pActor->orient.dvec.z;
            f32 zero = 0.0f;
            pActor->orient.dvec.z = zero;
            pActor->orient.dvec.y = zero;
            pActor->orient.dvec.x = zero;
            pActor->pos.x = valF3;
            pActor->pos.y = valF;
            pActor->pos.z = valF2;
            sithThing_SetSector(pActor, idx, 1);
        }
        if (thing->type == SITH_THING_PLAYER) {
            f32 valF3 = (f32)(thing->alpha * spriteTintPulseSub->alpha_byte) / 65025.0f;
            actorState->pos.z = valF3;
            if (spriteTintPulseSub->mode_code_u8 == 0x7C) {
                actorState->pos.z = valF3 * ((SithSpriteTintWorld *)((WorldCtx *)world_ptr)->glow_sub)->pos_z;
            }
        }
    }
    switch (spriteTintPulseSub->mode_code_u8) {
        case SITH_SPRITE_TINT_RAINBOW_GLOW_3C:
        case SITH_SPRITE_TINT_RAINBOW_GLOW_3E:
        case SITH_SPRITE_TINT_RAINBOW_GLOW_3F:
        case SITH_SPRITE_TINT_RAINBOW_GLOW_40:
        case SITH_SPRITE_TINT_RAINBOW_GLOW_41:
            {
            f32 s = math_sin(time_accum_f * 1.6f) * 0.15f + 0.8f;
            f32 angle;
            actorState->pos.x = spriteTintPulseSub->pos_x * s;
            actorState->pos.y = spriteTintPulseSub->height * s;
            angle = math_sin((f32)((f64)time_accum_f * 2.3)) * 0.1f + 0.8f;
            actorState->pos.z *= angle;
            rgb_selector_blend_calc(&actorState->color_bytes_view.b.b4 + 2, float_fmod_wrap(time_accum_f * 25.0f, 360.0f), 0.6f, 1.0f);
            break;
        }
        case SITH_SPRITE_TINT_FLAME_FLICKER:
            {
            f32 r1 = ((f32)rand_next() * 3.051e-05f) * 0.1f + 0.7f;
            f32 v = spriteTintPulseSub->pos_x * r1;
            f32 r2;
            f32 tmpFlt;
            f32 angle;
            actorState->pos.y = v;
            actorState->pos.x = v;
            r2 = ((f32)rand_next() * 3.051e-05f) * 0.3f + 0.7f;
            actorState->pos.z *= r2;
            tmpFlt = math_sin(time_accum_f * 1.5f) * 10.0f + 40.0f;
            angle = math_sin(time_accum_f * 3.0f) * 0.2f + 0.6f;
            rgb_selector_blend_calc(&actorState->color_bytes_view.b.b4 + 2, tmpFlt, angle, 1.0f);
            break;
        }
    }
    if (spriteTintAgeSub != 0) {
        spriteTintAgeSub->ageSec += frame_dt;
        if (spriteTintAgeSub->ageSec > 15.0f) {
            record_table16_insert(spriteTintAgeSub);
            F5_PTR_STORE(&pActor->head_pyr_vec_x.y, SithSpriteTintAgeSub, 0);
        }
    }
}
/* --- member 1: sithFX_UpdateDistanceFadeAlpha --- */


s32 sithFX_UpdateDistanceFadeAlpha(SithThing *actorPtr)
{
  SithActorCombatState *fadeSub;
  SithVec3Padded distVec;
  float radiusClampMax;
  f32 dist2;
  f32 valF;
  f32 valF2;
  f32 dist;
  f32 f2_2;
  f32 fadeAlpha;
  SithThing *thing;
  fadeSub = ((SithActorDistanceFadeState *)&actorPtr->flags2U.flags2);
  if (fadeSub->pos.z < 0.005f)
  {
    return 0;
  }
  distVec.x = actorPtr->pos.x - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->x;
  distVec.y = actorPtr->pos.y - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->y;
  distVec.z = actorPtr->pos.z - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->z;
  dist2 = ((distVec.x * distVec.x) + (distVec.y * distVec.y)) + (distVec.z * distVec.z);
  if (fadeSub->pos.x > fadeSub->pos.y)
  {
    valF = fadeSub->pos.x * 4.0f;
  }
  else
  {
    valF = fadeSub->pos.y * 4.0f;
  }
  if (valF < 0.01f)
  {
    valF2 = 0.01f;
  }
  else
    if (!(valF > 10.0f))
  {
    valF2 = valF;
  }
  else
  {
    radiusClampMax = 10.0f;
    valF2 = radiusClampMax;
  }
  valF = valF2;
  dist = valF * g_sithRender_fadeEndDistScale;
  f2_2 = valF * g_sithRender_fadeStartDistScale;
  if (dist2 > dist)
  {
    fadeAlpha = 0.0f;
  }
  else
    if (dist2 < f2_2)
  {
    fadeAlpha = 1.0f;
  }
  else
  {
    fadeAlpha = 1.0f - ((dist2 - f2_2) / (dist - f2_2));
  }
  if (fadeAlpha <= 0.0f)
  {
    return 0;
  }
  fadeSub->turnRate = fadeAlpha;
  thing = F5_PTR(SithThing, fadeSub->linked_thing_or_deadline_word);
  if (thing == 0)
  {
    if (g_sys_bLowMemSkipFx != 0)
    {
      return 0;
    }
    thing = texture_quad_instance_construct(actorPtr->aux88U.aux88);
    fadeSub->linked_thing_or_deadline_word = (u32)(thing);
    if (thing == 0)
    {
      return 1;
    }
  }
  sprite_billboard_node_update(actorPtr);
  thing->light_color_vec_flt = 0;
  return 1;
}
/* --- member 2: sithFX_UpdateAnimMoveSequencer --- */


void sithFX_UpdateAnimMoveSequencer(SithAnimMoveSeqArg *pMoveSeqCtx)
{
  s32 i;
  for (i = 0; i < pMoveSeqCtx->count; i++)
  {
      SithAnimMoveSeqElem *s = F5_PTR(SithAnimMoveSeqElem, pMoveSeqCtx->elems[i]);
      s32 k;
      for (k = 0; k < s->count_s32_a; k++)
      {
        if (s->fadeRates[k] != 0.0f)
        {
          f32 t = s->stepProgress[k] + (s->fadeRates[k] * frame_dt);
          f32 v;
          if (t < 0.0f)
          {
            v = 0.0f;
          }
          else
            if (t > 1.0f)
          {
            v = 1.0f;
          }
          else
          {
            v = t;
          }
          if ((v == 0.0f) || (v == 1.0f))
          {
            s->fadeRates[k] = 0.0f;
          }
          s->stepProgress[k] = v;
          F5_PTR(sSithThingInterpVec, s->s_sub30_array[k])->interpX = ((s->endX - s->startY) * v) + s->startX;
          F5_PTR(sSithThingInterpVec, s->s_sub30_array[k])->interpY = ((s->endY - s->startX) * v) + s->startY;
          F5_PTR(sSithThingInterpVec, s->s_sub30_array[k])->interpZ = ((s->endZ - s->startZ) * v) + s->startZ;
        }
      }

      if (s->mode_code_u8 != 0)
      {
        s->stepTimer += frame_dt;
        if (!(s->stepTimer < s->stepInterval))
        {
          s->stepTimer = 0.0f;
          if (F5_PTR(sSithThingInterpVec, s->s_sub30_array[s->s_sub30_ptr_c]) != 0)
          {
            s->fadeRates[s->s_sub30_ptr_c] = (-1.0f) / s->fadeDuration;
          }
          s->s_sub30_ptr_c += s->stepDelta;
          if ((s->s_sub30_ptr_c >= s->count_s32_a) && ((s->s_sub30_ptr_c -= s->count_s32_a, s->id_s32_b >= 0)))
          {
            for (k = 0; k < pMoveSeqCtx->count; k++)
            {
              if (F5_PTR(SithAnimMoveSeqElem, pMoveSeqCtx->elems[k])->targetSeqId == s->id_s32_b)
              {
                F5_PTR(SithAnimMoveSeqElem, pMoveSeqCtx->elems[k])->mode_code_u8 = 1;
                F5_PTR(SithAnimMoveSeqElem, pMoveSeqCtx->elems[k])->stepTimer = 0.0f;
                break;
              }
            }

            s->mode_code_u8 = 0;
          }
          else
            if (F5_PTR(sSithThingInterpVec, s->s_sub30_array[s->s_sub30_ptr_c]) != 0)
          {
            s->fadeRates[s->s_sub30_ptr_c] = 1.0f / s->fadeDuration;
          }
        }
      }
  }
}
/* --- member 3: sithWorld_allocRenderTrailStateIfEnabled --- */


u32 sithWorld_allocRenderTrailStateIfEnabled(s32 worldAllocMode) {
    u32 ptr;

    if (worldAllocMode != 0xf) {
        return 0;
    }
    ptr = heap_alloc(0x124, 0);
    mem_zero_dcache(ptr, 0x124);
    return ptr;
}

/* --- member 4: sithThing_initSpriteFromModel --- */

void sithThing_initSpriteFromModel(void *thingPtrWord) {
    SithActorCombatState *sub104Ptr = (SithActorCombatState *)&((SithThing *)thingPtrWord)->flags2U;

    sub104Ptr->pos.x = F5_PTR(SithSpriteTintPulseSub, ((SithThing *)thingPtrWord)->aux88U.aux88p)->pos_x;
    sub104Ptr->pos.y = F5_PTR(SithSpriteTintPulseSub, ((SithThing *)thingPtrWord)->aux88U.aux88p)->height;
    sub104Ptr->pos.z = (f32)(F5_PTR(SithSpriteTintPulseSub, ((SithThing *)thingPtrWord)->aux88U.aux88p)->alpha_byte) / 255.0f;
    sub104Ptr->color_bytes_view.b.b5 = 0;
    sub104Ptr->headPitchU.headPitch = 0;
    sub104Ptr->color_bytes_view.b.b6 = 0xFF;
    sub104Ptr->color_bytes_view.b.b7 = 0xFF;
    sub104Ptr->timer_color_view.b.b8 = 0xFF;
}
/* --- member 5: anim_move_sequencer_entry_alloc --- */

s32 anim_move_sequencer_entry_alloc(F5Vec3f *srcVecAPtr, F5Vec3f *srcVecBPtr, f32 recDistF32Arg, f32 recField1CFArg, s32 recField20IntArg, s32 recField24IntArg, s32 recField28IntArg, s32 linkIdxArg, u8 flagByteArg)
{
  f32 clampedDist;
  s32 *dcListHeadPtr;
  s32 dcListSlotIdx;
  SithEffectTrailRec *newRec;
  clampedDist = recDistF32Arg;
  newRec = (SithEffectTrailRec *)heap_alloc(sizeof(SithEffectTrailRec), 0);
  mem_zero_dcache(newRec, sizeof(SithEffectTrailRec));
  if (clampedDist <= 0.0f)
  {
    clampedDist = 0.05f;
  }
  newRec->pos_a.x = srcVecAPtr->x;
  newRec->pos_a.y = srcVecAPtr->y;
  newRec->pos_a.z = srcVecAPtr->z;
  newRec->pos_b.x = srcVecBPtr->x;
  newRec->pos_b.y = srcVecBPtr->y;
  newRec->pos_b.z = srcVecBPtr->z;
  newRec->pos_a.z = 0.0f;
  newRec->dist = clampedDist;
  newRec->rate = recField1CFArg;
  newRec->param_20 = recField20IntArg;
  newRec->param_24 = recField24IntArg;
  newRec->cog_id = recField28IntArg;
  newRec->link_idx = linkIdxArg;
  if (linkIdxArg != (-1))
  {
    newRec->flag = flagByteArg;
  }
  else
  {
    newRec->flag = 1U;
  }
  dcListHeadPtr = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->slot_links, s32);
  dcListSlotIdx = *dcListHeadPtr;
  F5_PTR_IDX_STORE(((s8 *)dcListHeadPtr) + (dcListSlotIdx << 2), 1, void, newRec);
  *dcListHeadPtr = dcListSlotIdx + 1;
  return dcListSlotIdx;
}
/* --- member 6: sithFX_LinkActorSubrecordSlot --- */
/* @rodata_f32 0x3ca3d70a=kSithThingSlot_LinkSubrecordOffsetStep */


void sithFX_LinkActorSubrecordSlot(s32 worldSlotIdxArg, s32 slotWordIdxArg, SithThing *actorRecPtr) {
    f32 vec[16];

    if (worldSlotIdxArg < 0) {
        return;
    }
    if (actorRecPtr != 0) {
        SithActorCombatState *sub = &actorRecPtr->flags2U.flags2;
        u8 *slot = &F5_PTR(u8, F5_PTR(SithWorldSlotLinkTable, ((WorldCtx *)world_ptr)->slot_links)->ptrs[worldSlotIdxArg])[slotWordIdxArg * 4];
        s32 id;
        F5_PTR_STORE((slot + 0x30), SithActorCombatState, sub);
        sub->timer_color_view.b.b9 = worldSlotIdxArg;
        id = actorRecPtr->inSector.sectorIndex;
        sub->pos.z = 0;
        if (sithSector_GetSectorIndex(id) == 0x55) {
            f32 x = actorRecPtr->orient.rvec.y;
            f32 y = actorRecPtr->orient.lvec.y;
            f32 z = actorRecPtr->orient.uvec.y;
            f32 dt = 0.02f;
            actorRecPtr->pos.x += x * dt;
            actorRecPtr->pos.y += y * dt;
            actorRecPtr->pos.z += z * dt;
            vec[0] = x;
            vec[1] = y;
            vec[2] = z;
        }
    }
}