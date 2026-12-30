/* MATCHING TIER-1 GROUP TU (7 fns): sithExplosion_Update + sithExplosion_CreateSpriteThing + sithExplosion_UpdateExpandFade + sithExplosion_MakeBlast + sithExplosion_ResetExpandFade + sithPlayer_advanceWeaponDeadlines + sithExplosion_InitSpriteAnim
   union 0x41089670..0x4108a858 (4584 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_ui_types.h"
#include "sith_types.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): sithExplosion_Update --- */


extern f32 gate_thresh_f;
extern void sithExplosion_MakeBlast();
extern void *sithTemplate_CacheLoadByIndex(s32);
extern void * sithThing_CreateFromTemplate();
extern void sithExplosion_UpdateExpandFade();

extern u32 sithTemplate_MasterFileGetTemplateByIndex(int world_table_idx);
extern void * sithAnimate_StartSpriteSizeAnim(void *, void *, void *, f32);
extern s32 rand_next(void);
extern void sithExplosion_InitSpriteAnim();
extern SithThing *sithThing_Create(s32 arg0);
extern s32 sprite_rec_find_by_key(u32 entry_key_byte);
extern void aux88_link_record_init(void *arg0, void *arg1, void *arg2);
extern f32 sithThing_SetPosAndOrient(s32 arg0, s32 arg1, s32 arg2);
extern void sithThing_EnterSector(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void sithThing_Initialize(void *arg0);
extern u8 sithExplosion_bExpandFadeSet;
extern f32 def_plane_org_x;
extern s32 rs3d_draw_slot_idx;
extern s32 level_change_state_w;
extern void sithAIAwareness_CreateEvent(s32, void *, s32, f32, void *);
extern f32 sithCollision_SearchForCollisions(s32, s32, void *, void *, f32, f32, s32);
extern SithCollSlot *sithCollision_PopStack(void);
extern void sithSurface_HandleThingImpact(s32, void *, f32, s32);
extern s32 sithCollision_HasLOS(void *, void *, u8);
extern void sithPhysics_ApplyForce(void *, void *);
extern f32 sithThing_ScaleCombatDamage(void *, void *);
extern void sithThing_DamageThing(void *, void *, f32, s32);
extern void rs3d_forward_then_zero_trio(void *, void *);
extern unsigned char sithExplosion_bExpandFadeLatched;
extern u8 wp_entry_tex_frame_count_get();
extern void *sithAnimate_StartSpriteAnim(s32 arg0, f32 arg1, s32 arg2);

void sithExplosion_Update(SithThing *pThing)
{
  SithExplosionInfo *sub = (SithExplosionInfo *)&pThing->flags2U.flags2;
  u32 msecBlastTimeWord;
  if ((pThing->flags2U.explosionFlags & 2) && (((u32) pThing->msecLifeLeft) <= sub->msecBlastTime))
  {
    sithExplosion_MakeBlast(pThing);
    pThing->flags2U.explosionFlags &= 0xFFFD;
  }
  if (((sub->flags & 8) && (((f32) sub->msecBabyTime) <= gate_thresh_f)) && (pThing->from_template_u16 != 0))
  {
    sithThing_CreateFromTemplate(sithTemplate_CacheLoadByIndex(pThing->from_template_u16 - 1), &pThing->pos, &pThing->orient, pThing->inSector.sectorIndex, pThing->pParentThing);
    sub->flags &= 0xFFF7;
  }
  if (sub->flags & 0x1800)
  {
    sithExplosion_UpdateExpandFade(sub);
  }
  if ((sub->msecBlastTime != 0) && (((u32) pThing->msecLifeLeft) <= sub->msecBlastTime))
  {
    s32 f14_val = pThing->msecLifeLeft;
    SithThingLight *ac = (SithThingLight *)&pThing->tintFlags;
    f32 v;
    ac->intensity = 2.0f;
    pThing->tintFlags = 0;
    msecBlastTimeWord = sub->msecBlastTime;
    *(u32 *)pThing |= 1;
    v = (((f32) f14_val) * 255.0f) / ((f32) msecBlastTimeWord);
    ac->r = (u32) v;
    ac->g = (u32) v;
    ac->b = (u32) v;
  }
}
/* --- member 1: sithExplosion_CreateSpriteThing --- */
typedef union SithThingU_expl {
    SithThing t;
    u32 raw[sizeof(SithThing)/4];
} SithThingU_expl;


void sithExplosion_CreateSpriteThing(SithThing *pThing) {
    SithExplosionInfo *sub = ((SithExplosionInfo *)&pThing->flags2U.flags2);
    SithThingU_expl *objA;
    SithThingU_expl *objB;
    void *sub88;

    if (sub->spriteTemplateIdx != 0) {
        objA = sithThing_CreateFromTemplate(sithTemplate_MasterFileGetTemplateByIndex(sub->spriteTemplateIdx - 1), (s32)&pThing->pos, (s32)&pThing->orient, (s32)pThing->inSector.sectorIndex, 0);
        sub->pSprite = (u32)objA;
        if (objA != NULL) {
            f32 rot;
            if (!(pThing->flags2U.explosionFlags & (SITH_EF_EXPAND | SITH_EF_FADE))) {
                sithAnimate_StartSpriteSizeAnim(objA, (u8 *)&sub->spriteStart, (u8 *)&sub->spriteEnd, (f32)objA->t.msecLifeLeft * 0.001f);
            } else {
                sithExplosion_UpdateExpandFade(sub);
            }
            if (sub->flags & 0x20) {
                rot = (f32)rand_next() * 3.051e-05f * 360.0f;
            } else {
                rot = 0.0f;
            }
            objA->t.head_pyr_vec_x.x = rot;
            if (sub->flags & 1) {
                sithExplosion_InitSpriteAnim((s32)objA);
            }
        } else {
            sub->pSprite = 0;
        }
    }
    if (sub->childTemplateIdx != 0) {
        objB = sithThing_Create(0xD);
        if (objB != NULL) {
            sub88 = &objB->t.aux88U.aux88;
            *((s8 *)&((SithThing *)sub88)->p_anim_byte) = 4;
            objB->t.aux88U.aux88 = sprite_rec_find_by_key(sub->childTemplateIdx - 1);
            aux88_link_record_init(sub88, objB, F5_PTR(void, pThing->inSector.sectorIndex));
            sithThing_SetPosAndOrient((s32)objB, (s32)&pThing->pos, (s32)&pThing->orient);
            sithThing_EnterSector(objB, pThing->inSector.sectorIndex, 1, 1);
            sithThing_Initialize(objB);
            {
                u16 flags = sub->flags;
                objB->t.msecLifeLeft = pThing->msecLifeLeft;
                if (flags & 1) {
                    sithExplosion_InitSpriteAnim((s32)objB);
                }
            }
        }
    }
}
/* --- member 2: sithExplosion_UpdateExpandFade --- */


static inline f32 sithExplosion_Lerp(f32 a, f32 b, f32 t, f32 dur) {
    if (dur > 0.0f) {
        return a + ((b - a) * t) / dur;
    }
    return b;
}

void sithExplosion_UpdateExpandFade(SithExplosionInfo *pExplode) {
    SithVec3Padded posVecA;
    SithVec3Padded posVecB;
    SithThing *sub = F5_PTR(SithThing, pExplode->pSprite);
    f32 valF;
    f32 valF2;
    f32 dt;
    f32 denom;

    if (sub == 0) {
        return;
    }

    valF = (f32)sub->msecLifeLeft;
    posVecA.x = pExplode->spriteStart.x;
    posVecA.y = pExplode->spriteStart.y;
    posVecA.z = pExplode->spriteStart.z;
    posVecB.x = pExplode->spriteEnd.x;
    posVecB.y = pExplode->spriteEnd.y;
    posVecB.z = pExplode->spriteEnd.z;
    valF2 = valF * 0.001f;

    if ((f32)pExplode->msecFadeTime == gate_thresh_f + valF) {
        pExplode->flags &= ~0x1000;
    }
    if ((f32)pExplode->msecExpandTime == gate_thresh_f + valF) {
        pExplode->flags &= ~0x800;
    }

    if (sithExplosion_bExpandFadeSet == 0) {
        if ((f32)pExplode->msecFadeTime == gate_thresh_f) {
            dt = (f32)pExplode->msecExpandTime - gate_thresh_f;
            posVecB.x = pExplode->spriteStart.x;
            posVecB.y = pExplode->spriteStart.y;
            posVecB.z = sithExplosion_Lerp(pExplode->spriteStart.z, pExplode->spriteEnd.z, dt, valF);
            valF2 = ((f32)pExplode->msecExpandTime - gate_thresh_f) * 0.001f;
            sithAnimate_StartSpriteSizeAnim(F5_PTR(SithThing, pExplode->pSprite), &posVecA, &posVecB, valF2);
            pExplode->flags &= ~0x1000;
        } else if ((f32)pExplode->msecExpandTime == gate_thresh_f) {
            dt = (f32)pExplode->msecFadeTime - gate_thresh_f;
            posVecB.x = sithExplosion_Lerp(pExplode->spriteStart.x, pExplode->spriteEnd.x, dt, valF);
            posVecB.y = sithExplosion_Lerp(pExplode->spriteStart.y, pExplode->spriteEnd.y, dt, valF);
            posVecB.z = pExplode->spriteStart.z;
            valF2 = ((f32)pExplode->msecFadeTime - gate_thresh_f) * 0.001f;
            sithAnimate_StartSpriteSizeAnim(F5_PTR(SithThing, pExplode->pSprite), &posVecA, &posVecB, valF2);
            pExplode->flags &= ~0x800;
        } else {
            valF2 = (((pExplode->msecFadeTime < pExplode->msecExpandTime) ? (f32)pExplode->msecFadeTime : (f32)pExplode->msecExpandTime) - gate_thresh_f) * 0.001f;
            sithAnimate_StartSpriteSizeAnim(F5_PTR(SithThing, pExplode->pSprite), &posVecA, &posVecB, valF2);
        }
        sithExplosion_bExpandFadeSet = 1;
    } else if (pExplode->msecExpandTime != pExplode->msecFadeTime) {
        if ((f32)pExplode->msecExpandTime <= gate_thresh_f && (pExplode->flags & 0x800)) {
            if (pExplode->msecExpandTime < pExplode->msecFadeTime) {
                dt = (f32)pExplode->msecFadeTime - gate_thresh_f;
                posVecB.x = sithExplosion_Lerp(pExplode->spriteStart.x, pExplode->spriteEnd.x, dt, valF);
                posVecB.y = sithExplosion_Lerp(pExplode->spriteStart.y, pExplode->spriteEnd.y, dt, valF);
                posVecB.z = pExplode->spriteStart.z;
                valF2 = ((f32)pExplode->msecFadeTime - gate_thresh_f) * 0.001f;
            } else {
                denom = (gate_thresh_f + valF) - (f32)pExplode->msecFadeTime;
                dt = gate_thresh_f - (f32)pExplode->msecFadeTime;
                posVecA.z = sithExplosion_Lerp(pExplode->spriteStart.z, pExplode->spriteEnd.z, dt, denom);
            }
            sithAnimate_StartSpriteSizeAnim(F5_PTR(SithThing, pExplode->pSprite), &posVecA, &posVecB, valF2);
            pExplode->msecExpandTime = (u32)gate_thresh_f;
            pExplode->flags &= ~0x800;
        } else if ((f32)pExplode->msecFadeTime <= gate_thresh_f) {
            if (pExplode->flags & 0x1000) {
                if (pExplode->msecFadeTime < pExplode->msecExpandTime) {
                    dt = (f32)pExplode->msecExpandTime - gate_thresh_f;
                    posVecB.x = pExplode->spriteStart.x;
                    posVecB.y = pExplode->spriteStart.y;
                    posVecB.z = sithExplosion_Lerp(pExplode->spriteStart.z, pExplode->spriteEnd.z, dt, valF);
                    valF2 = ((f32)pExplode->msecExpandTime - gate_thresh_f) * 0.001f;
                } else {
                    denom = (gate_thresh_f + valF) - (f32)pExplode->msecExpandTime;
                    dt = gate_thresh_f - (f32)pExplode->msecExpandTime;
                    posVecA.x = sithExplosion_Lerp(pExplode->spriteStart.x, pExplode->spriteEnd.x, dt, denom);
                    posVecA.y = sithExplosion_Lerp(pExplode->spriteStart.y, pExplode->spriteEnd.y, dt, denom);
                }
                sithAnimate_StartSpriteSizeAnim(F5_PTR(SithThing, pExplode->pSprite), &posVecA, &posVecB, valF2);
                pExplode->msecFadeTime = (u32)gate_thresh_f;
                pExplode->flags &= ~0x1000;
            }
        }
    } else if ((f32)pExplode->msecExpandTime <= gate_thresh_f) {
        if ((pExplode->flags & 0x1000) && (pExplode->flags & 0x800)) {
            sithAnimate_StartSpriteSizeAnim(F5_PTR(SithThing, pExplode->pSprite), &posVecA, &posVecB, valF2);
            pExplode->flags &= ~0x1800;
        }
    }

    if (!(pExplode->flags & 0x1800)) {
        sithExplosion_bExpandFadeSet = 0;
    }
}
/* --- member 3: sithExplosion_MakeBlast --- */


void sithExplosion_MakeBlast(SithThing *pThing)
{
  f32 impulseVecArr[16];
  f32 randAngleArr[16];
  f32 randOrientMtx[16];
  SithExplosionInfo *pActorSub;
  f32 blastRadiusFloat;
  f32 damageAmt;
  f32 blastDamageFloat;
  SithCollSlot *pDrawSlot;
  f32 distRatioFloat;
  f32 falloffFloat;
  f32 falloffScale;
  SithThing *pHitTarget;
  f32 impulseScaleFloat;
  u32 childIdx;
  u16 *unusedU16Ptr;
  SithThing *pBlastChild;
  s32 childSlotFlagsWord;
  SithThingMeshHeader *pSub88;
  pActorSub = (SithExplosionInfo *) (((u16 *)&pThing->flags2U.flags2));
  blastRadiusFloat = pActorSub->range;
  damageAmt = pActorSub->damage;
  blastDamageFloat = pActorSub->force;
  if (!(blastRadiusFloat <= 0.0f))
  {
    s32 b1 = damageAmt <= 0.0f;
    s32 b2 = blastDamageFloat <= 0.0f;
    if (!(b1 & b2))
    {
      sithAIAwareness_CreateEvent(pThing->inSector.sectorIndex, ((f32 *)&pThing->pos), 1, 3.0f, pThing);
      sithCollision_SearchForCollisions(pThing->inSector.sectorIndex, 0, ((f32 *)&pThing->pos), &def_plane_org_x, 0.0f, blastRadiusFloat, 0x482);
      while ((pDrawSlot = sithCollision_PopStack()) != NULL)
      {
        distRatioFloat = pDrawSlot->distance / blastRadiusFloat;
        falloffFloat = 1.0f - (distRatioFloat * distRatioFloat);
        if (falloffFloat < 0.25f)
        {
          falloffScale = 0.25f;
        }
        else
          if (falloffFloat > 1.0f)
        {
          falloffScale = 1.0f;
        }
        else
        {
          falloffScale = falloffFloat;
        }
        if (pDrawSlot->hitType & 2)
        {
          sithSurface_HandleThingImpact(pDrawSlot->pSurfaceCollided, pThing, falloffScale * damageAmt, pActorSub->damageType);
        }
        else
        {
          pHitTarget = F5_PTR(SithThing, pDrawSlot->pThingCollided);
          if (((!(pActorSub->flags & 0x40)) || (pHitTarget != F5_PTR(void, pThing->pParentThing))) && (sithCollision_HasLOS(pThing, pHitTarget, 1) != 0))
          {
            if (((blastDamageFloat != 0.0f) && (pHitTarget->state_5 == SITH_MT_PHYSICS)) && (pHitTarget->flags3U.flags3_s & SITH_PF_USEBLASTFORCE))
            {
              impulseScaleFloat = (-blastDamageFloat) * falloffScale;
              impulseVecArr[0] = pDrawSlot->hitNormal.x * impulseScaleFloat;
              impulseVecArr[1] = pDrawSlot->hitNormal.y * impulseScaleFloat;
              impulseVecArr[2] = pDrawSlot->hitNormal.z * impulseScaleFloat;
              sithPhysics_ApplyForce(pHitTarget, impulseVecArr);
            }
            damageAmt = sithThing_ScaleCombatDamage(pThing, pHitTarget);
            if (damageAmt > 0.0f)
            {
              sithThing_DamageThing(pHitTarget, pThing, falloffScale * damageAmt, pActorSub->damageType);
            }
          }
        }
      }

      rs3d_draw_slot_idx -= 1;
    }
  }
  if ((!(pActorSub->flags & 0x400)) || (pActorSub->hitSurfaceMatIdx != 0xFFFF))
  {
    for (childIdx = 0; childIdx < 0x10U; childIdx++)
    {
      if (pActorSub->aDebrisTemplateIdx[childIdx] != 0)
      {
        randAngleArr[0] = (((f32) rand_next()) * 0.00003051f) * 360.0f;
        randAngleArr[1] = (((f32) rand_next()) * 0.00003051f) * 360.0f;
        randAngleArr[2] = (((f32) rand_next()) * 0.00003051f) * 360.0f;
        rs3d_forward_then_zero_trio(randOrientMtx, randAngleArr);
        pBlastChild = sithThing_CreateFromTemplate(sithTemplate_CacheLoadByIndex(pActorSub->aDebrisTemplateIdx[childIdx] - 1), ((f32 *)&pThing->pos), randOrientMtx, pThing->inSector.sectorIndex, 0);
        if (pBlastChild != NULL)
        {
          if (pBlastChild->type == SITH_THING_WEAPON)
          {
            pBlastChild->flags2U.flags2_s |= SITH_EF_BLASTPHASE;
            pBlastChild->head_pyr_vec_x.y = ((f32) pBlastChild->msecLifeLeft) * 0.001f;
          }
          if (level_change_state_w >= 0xB)
          {
            pBlastChild->msecLifeLeft = (s32) (((f32) pBlastChild->msecLifeLeft) + ((((((f32) rand_next()) * 0.00003051f) * 20.0f) + 20.0f) * 1000.0f));
          }
          pBlastChild->movesizeU.movesize = (u16) ((u32) (((f32) pBlastChild->movesizeU.movesize) * 0.75f));
          childSlotFlagsWord = pBlastChild->aux90U.aux90 & 7;
          if ((pBlastChild->aux90U.aux90 & 7) == 1)
          {
            pSub88 = F5_PTR(SithThingMeshHeader, pBlastChild->aux88U.aux88p);
            if (pBlastChild->state_5 == (pBlastChild->aux90U.aux90 & 7))
            {
              pSub88->masked_id_or_flag_word |= 0x1000;
            }
            if (pActorSub->flags & 0x400)
            {
              pSub88->actor_sub = pActorSub->hitSurfaceMatIdx;
            }
          }
        }
      }
    }

  }
}
/* --- member 4: sithExplosion_ResetExpandFade --- */

void sithExplosion_ResetExpandFade(void)

{
  sithExplosion_bExpandFadeLatched = 0;
  return;
}

/* --- member 5: sithPlayer_advanceWeaponDeadlines --- */

void sithPlayer_advanceWeaponDeadlines(SithThing *pObj) {
    f32 advancedDeadlineFloat;
    s32 clampedDeadline;
    SithExplosionInfo *pSub104State;

    pSub104State = (SithExplosionInfo *)&pObj->flags2U.flags2;
    pSub104State->msecInitLife = (u32)pObj->msecLifeLeft;
    advancedDeadlineFloat = (f32)(f64)pSub104State->msecBabyTime + gate_thresh_f;
    if (!(advancedDeadlineFloat >= 2.1474836e9f)) {
        clampedDeadline = (s32)advancedDeadlineFloat;
    } else {
        clampedDeadline = (s32)(advancedDeadlineFloat - 2.1474836e9f) | 0x80000000;
    }
    pSub104State->msecBabyTime = (u32)clampedDeadline;
    pSub104State->msecExpandTime = (u32)((f32)(f64)pSub104State->msecExpandTime + gate_thresh_f);
    pSub104State->msecFadeTime = (u32)((f32)(f64)pSub104State->msecFadeTime + gate_thresh_f);
    pSub104State->hitSurfaceMatIdx = 0xFFFF;
}
/* --- member 6: sithExplosion_InitSpriteAnim --- */

void sithExplosion_InitSpriteAnim(SithThing *pSpriteThing)

{
  int level_val;
  
  if (0 < pSpriteThing->msecLifeLeft) {
    level_val = wp_entry_tex_frame_count_get(F5_PTR(SithThingMeshHeader, pSpriteThing->aux88U.aux88p)->masked_id_or_flag_word);
    if ((1.0f) < (float)level_val) {
      sithAnimate_StartSpriteAnim((s32)pSpriteThing,((float)level_val * (1000.0f)) / (float)pSpriteThing->msecLifeLeft,
                   0x200000);
    }
  }
  return;
}
