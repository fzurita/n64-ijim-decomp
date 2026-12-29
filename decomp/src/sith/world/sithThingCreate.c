/* MATCHING TIER-1 GROUP TU (14 fns): sithThing_Initialize + sithThing_CreateFromTemplate + sithThing_CreateThing + sithThing_CopyTemplate + sithThing_SetThingModel + sithThing_Create + sithThing_zeroInitSlotAndRenderData + sithThing_SetPosAndOrient + sithThing_RemoveThing + sithThing_FreeThing + sithThing_InitializeWorldThings + sithThing_PurgeGarbageThings + sithThing_FreeThingIndex + sithThing_GetFreeThingIndex
   union 0x41076760..0x41077734 (4052 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "sith_ai_types.h"
#include "types.h"
#include "sith_types.h"

/* --- member 0 (head): sithThing_Initialize --- */
/* @rodata_f32 0x3db851ec=kSithThing_DefaultActorPhysHeight */


extern u32 world_ptr;
extern s32 player_ctrl_ptr;

extern void sithPlayer_advanceWeaponDeadlines(SithThing *);
extern void sithThing_initSpriteFromModel(SithThing *);
extern void sithParticle_Initalize(SithThing *);
extern void sithWeapon_InitalizeActor(SithThing *);
extern void sithActor_SetDifficulty(SithThing *);
extern void sub88_child_block_alloc_link(SithThing *);
extern void sithPuppet_New(SithThing *);
extern void sithAI_Create(SithThing *, s32);
extern s32 sithSoundClass_PlayModeRandom(SithThing *, s32);
extern void obj_group_nodes_init(SithThing *);
extern s32 sithCog_SendMessageEx();
extern void sithPhysics_FindFloor(SithThing *, s32);

extern s32 sithThing_GetFreeThingIndex();
extern void sithThing_PurgeGarbageThings();
extern void sithThing_zeroInitSlotAndRenderData();
extern void c_memcpy();
extern void aux88_link_record_init();
extern void rs3d_forward_then_zero_trio();
extern void mem_zero_dcache();
extern f32 matrix_identity_init();
extern void aux88_record_zero_init();
extern f32 sithThing_SetPosAndOrient();
extern void math_scalar_util_3(void *arg0, void *arg1, void *arg2);
extern void sithThing_EnterSector(SithThing *arg0, void *arg1, s32 arg2, s32 arg3);
extern void sithExplosion_CreateSpriteThing(SithThing *arg0);
extern void math_scalar_util_5();
extern SithThing *sithTemplate_CacheLoadByIndex(s32 arg0);
extern void sithPlayerControls_AddAutoAimTarget(SithThing *arg0);
extern u8 g_sys_bLowMemSkipFx;
extern void world_cell_vec3_read_scaled(SithThingMeshHeader *, SithVec3Padded *);
extern void sprite_rec_vec3_copy(SithThingMeshHeader *, SithVec3Padded *);
extern u32 sithCollision_FindSectorAtThing(s32, f32 *, SithVec3Padded *, f32);
extern void sithPathMove_Create(SithThing *, SithThing *, SithVec3Padded *);
extern void aux88_record_release_by_kind();
extern s32 aux88_kind1_record_rand_init();
extern void sithThing_FreeThing();
extern void sithThing_FreeThingIndex();
extern void heap_free();
extern void sithAI_Free();
extern void sithAnimate_FreeThingAnims();
extern void sithPlayerControls_RemoveAutoAimTarget();
extern void sithPuppet_Free();
extern void sithThing_DetachThing();
extern void sithThing_DetachAttachedThings();
extern void sithThing_ExitSector();
extern void sithThing_ResetSwapList();
extern void sithSoundMixer_StopAllSoundsThing();
extern s32 level_change_state_w;
extern s16 sith_thing_table[];

void sithThing_Initialize(SithThing *pObj) {
    u8 typ;
    s32 idx;

    pObj->flags_u8_field_e &= ~2;
    switch (pObj->type) {
        case SITH_THING_EXPLOSION:
            sithPlayer_advanceWeaponDeadlines(pObj);
            break;
        case SITH_THING_SPRITE:
            sithThing_initSpriteFromModel(pObj);
            break;
        case SITH_THING_PARTICLE:
            sithParticle_Initalize(pObj);
            break;
        case SITH_THING_ACTOR:
            pObj->aiArmedModeState = -1;
            pObj->aiState = -1;
            sithWeapon_InitalizeActor(pObj);
            sithActor_SetDifficulty(pObj);
            break;
        case SITH_THING_PLAYER:
            pObj->aiArmedModeState = -1;
            pObj->aiState = -1;
            sithWeapon_InitalizeActor(pObj);
            pObj->physHeight = 0.09f;
            break;
    }
    typ = pObj->type;
    if (typ == 2 || typ == 10) {
        pObj->voice_snd_chan = -1;
    }
    {
        idx = ((u32)pObj->pAnimTable);
        if (idx != 0) {
            idx--;
            pObj->pAnimTable = (u32)&((u8 *)((WorldCtx *)world_ptr)->sub23_recs)[idx * 35];
            sub88_child_block_alloc_link((SithThing *)((SithCogWpEdgePair **)&pObj->aux88U.aux88p));
            sithPuppet_New(pObj);
        }
    }
    if (pObj->controlType == SITH_CT_AI) {
        idx = pObj->id_s32 - 1;
        if (idx >= 0) {
            pObj->id_s32 = (s32)&((u8 *)((WorldCtx *)world_ptr)->subd30_recs)[idx * 3376];
            sithAI_Create(pObj, ((s32)pObj->pAIControl));
        } else {
            pObj->controlType = SITH_CT_PLOT;
        }
    }
    {
        idx = ((u32)pObj->count_s32);
        if (idx != 0) {
            idx--;
            pObj->count_s32 = (u32)&((u8 *)((WorldCtx *)world_ptr)->sub11c_recs)[idx * 284];
            if (player_ctrl_ptr != 0) {
                sithSoundClass_PlayModeRandom(pObj, SITHSOUNDCLASS_CREATE);
            }
        }
    }
    {
        idx = ((u32)pObj->pCog);
        pObj->alpha = 0xFF;
        if (idx != 0) {
            idx--;
            pObj->pCog = (u32)(((u8 *)((WorldCtx *)world_ptr)->cog_nodes) + ((u16 *)((WorldCtx *)world_ptr)->cog_offsets)[idx]);
        }
    }
    if (pObj->state_5 & 2) {
        idx = pObj->flags3U.flags3;
        if (idx != 0) {
            idx--;
            pObj->flags3U.flags3 = (u32)&((u8 *)((WorldCtx *)world_ptr)->path_recs)[idx * 24];
            pObj->p_obj_byte = 0;
        }
    }
    if ((pObj->aux90U.aux90 & 7) == 1) {
        obj_group_nodes_init(pObj);
    }
    if (((u32)pObj->pCog) != 0) {
        sithCog_SendMessageEx(((u32)pObj->pCog), SITHCOG_MSG_INITIALIZED, 3, pObj->idx, 0, 0, 0, 0, 0, 0, 0);
    }
    if (pObj->state_5 == SITH_MT_PHYSICS) {
        if (pObj->flags3U.flags3 & (SITH_PF_FLOORSTICK | SITH_PF_WALLSTICK)) {
            sithPhysics_FindFloor(pObj, 1);
        }
    }
    if ((pObj->aux90U.aux90 & 7) == 1) {
        s32 id = F5_PTR(SithCogWpEdgePair, pObj->aux88U.aux88p)->linkOffset & 0xFFF;
        if (id >= 0x32C) {
            if (id <= 0x32E) {
                pObj->flags_u8_field_e |= 8;
            } else if (id == 0x530) {
                pObj->flags_u8_field_e |= 8;
            }
        }
    }
}
/* --- member 1: sithThing_CreateFromTemplate --- */


SithThing *sithThing_CreateFromTemplate(SithThing *pTemplateThing, s32 posWord, s32 orientWord, void *pSector, s32 parentThingWord) {
    u8 thingType;
    s32 idx;
    SithThing *obj;
    SithThing *ret;
    void *mat;
    SithThingMeshHeader *sub;

#ifdef PC_PORT
    /* On N64 reading pTemplateThing->type when pTemplateThing == NULL reads RDRAM physical 0;
     * on x86-64 it faults (line 196 below already handles pTemplateThing == NULL). */
    thingType = (pTemplateThing != NULL) ? pTemplateThing->type : 0;
#else
    thingType = pTemplateThing->type;
#endif
    if ((g_sys_bLowMemSkipFx == 0) || (obj = NULL, ((thingType == 0xD) | (thingType == 0xB)) == 0)) {
        idx = sithThing_GetFreeThingIndex();
        if ((idx < 0) & (thingType != 0xB)) {
            sithThing_PurgeGarbageThings();
            idx = sithThing_GetFreeThingIndex();
        }
        if (idx < 0) {
            obj = NULL;
        } else {
            SithThing *slot = &F5_PTR(SithThing, ((SithTemplateSpawnWorld *)world_ptr)->things)[idx];
            sithThing_zeroInitSlotAndRenderData(slot);
            slot->idx = idx;
            slot->type = thingType;
            obj = slot;
        }
    }
    ret = NULL;
    if (obj != NULL) {
        sub = ((SithThingMeshHeader *)&obj->aux88U.aux88);
        if (pTemplateThing != NULL) {
            c_memcpy(obj, pTemplateThing, 0x1FC);
            switch (sub->vec_y_flags_view.flags_u8_f8_b & 7) {
            case RD_THING_MODEL3:
            case RD_THING_SPRITE3:
                aux88_link_record_init(sub, obj, pSector);
            case RD_THING_NONE:
                mat = ((u8 *)&obj->orient);
                break;
            default:
                mat = ((u8 *)&obj->orient);
                break;
            }
            rs3d_forward_then_zero_trio(mat, mat);
        } else {
            mem_zero_dcache(obj, 0x1FC);
            mat = ((u8 *)&obj->orient);
            matrix_identity_init(mat);
            aux88_record_zero_init(sub, obj);
            obj->cogLinkIdx = -1;
            obj->mode_code_u8 = 0xFF;
        }
        {
            SithThing *base;
            base = F5_PTR(SithThing, ((SithTemplateSpawnWorld *)world_ptr)->things);
            F5_PTR_STORE(&obj->pSelf, void, obj);
            obj->cogLinkIdx = -1;
            obj->mode_code_u8 = 0xFF;
            obj->idx = obj - base;
        }
        sithThing_SetPosAndOrient(obj, posWord, orientWord);
#ifdef PC_PORT
        /* On N64 passing &pTemplateThing->orient when pTemplateThing == NULL reads RDRAM 0x40;
         * on x86-64 it faults (only apply template orient when pTemplateThing != NULL). */
        if (pTemplateThing != NULL) {
            math_scalar_util_3(mat, ((u8 *)&pTemplateThing->orient), mat);
        }
#else
        math_scalar_util_3(mat, ((u8 *)&pTemplateThing->orient), mat);
#endif
        sithThing_EnterSector(obj, pSector, 1, 0);
        if (parentThingWord != 0) {
            obj->pParentThing = parentThingWord;
        }
        sithThing_Initialize(obj);
        if (obj->type == SITH_THING_EXPLOSION) {
            sithExplosion_CreateSpriteThing(obj);
        }
        if ((obj->state_5 == SITH_MT_PHYSICS) && !(obj->flags3U.flags3_s & SITH_PF_STARTORIENTMOVE)) {
            math_scalar_util_5(mat, ((u8 *)&obj->physVelX), ((u8 *)&obj->physVelX));
        }
        if (((void *)obj->pCog) != NULL) {
            sithCog_SendMessageEx(F5_PTR(void, obj->pCog), SITHCOG_MSG_CREATED, 3, obj->idx, 0, 0, 0, 0, 0, 0, 0);
        }
        if (obj->type != SITH_THING_EXPLOSION) {
            if (obj->from_template_u16 != 0) {
                sithThing_CreateFromTemplate(sithTemplate_CacheLoadByIndex(obj->from_template_u16 - 1), posWord, orientWord, pSector, parentThingWord);
            }
        }
        sithPlayerControls_AddAutoAimTarget(obj);
        ret = obj;
    }
    return ret;
}
/* --- member 2: sithThing_CreateThing --- */
/* @rodata_f32 0x3b800000=kSithThing_CreateThing_Q8FixedToFloat */


SithThing *sithThing_CreateThing(SithThing *pTemplateThing, SithThing *pMarkerThing) {
    SithVec3Padded vec;
    SithVec3Padded v2;
    SithVec3Padded v3;
    SithVec3Padded v4;
    s32 room;
    SithThing *res;

    switch (pTemplateThing->aux90U.aux90 & 7) {
        case RD_THING_MODEL3:
            world_cell_vec3_read_scaled(F5_PTR(SithThingMeshHeader, pTemplateThing->aux88U.aux88p), &vec);
            break;
        case RD_THING_SPRITE3:
            sprite_rec_vec3_copy(F5_PTR(SithThingMeshHeader, pTemplateThing->aux88U.aux88p), &vec);
            break;
        default:
            {
            f32 z = 0.0f;
            vec.z = z;
            vec.y = z;
            vec.x = z;
            break;
        }
    }
    switch (pMarkerThing->aux90U.aux90 & 7) {
        case RD_THING_MODEL3:
            {
            SithThingMeshHeader *d = F5_PTR(SithThingMeshHeader, pMarkerThing->aux88U.aux88p);
            v2.x = d->insert_x_q8 * F5_INV_FX8_F;
            v2.y = d->vec_y_flags_view.f8_h * F5_INV_FX8_F;
            v2.z = d->insert_z_q8 * F5_INV_FX8_F;
            break;
        }
        case RD_THING_SPRITE3:
            {
            SithThingMeshHeader *d = F5_PTR(SithThingMeshHeader, pMarkerThing->aux88U.aux88p);
            v2.x = d->v_x;
            v2.y = d->v_y;
            v2.z = d->v_z;
            break;
        }
        default:
            {
            f32 z = 0.0f;
            v2.z = z;
            v2.y = z;
            v2.x = z;
            break;
        }
    }
    vec.x -= v2.x;
    vec.y -= v2.y;
    vec.z -= v2.z;
    math_scalar_util_5(((s32 *)&pMarkerThing->orient), &vec, &v3);
    v4.x = pMarkerThing->pos.x + v3.x;
    v4.y = pMarkerThing->pos.y + v3.y;
    v4.z = pMarkerThing->pos.z + v3.z;
    if (pMarkerThing->pos.x != v4.x || pMarkerThing->pos.y != v4.y || pMarkerThing->pos.z != v4.z) {
        room = sithCollision_FindSectorAtThing(pMarkerThing->inSector.sectorIndex, &pMarkerThing->pos.x, &v4, 0.0f);
    } else {
        room = pMarkerThing->inSector.sectorIndex;
    }
    res = sithThing_CreateFromTemplate(pTemplateThing, &v4, ((s32 *)&pMarkerThing->orient), ((u32)room), 0);
    if (res == 0) {
        return 0;
    }
    if (res->state_5 == SITH_MT_PATH && pMarkerThing->state_5 == SITH_MT_PATH && pMarkerThing->flags3U.flags3_s != 0 && res->flags3U.flags3_s == 0) {
        sithPathMove_Create(res, pMarkerThing, &vec);
    }
    return res;
}
/* --- member 3: sithThing_CopyTemplate --- */


void sithThing_CopyTemplate(SithThing *newThing, void *templateRec, s32 initArg2)
{
  SithThingMeshHeader *renderSub = &newThing->aux88U.aux88;
  if (templateRec != 0)
  {
    c_memcpy(newThing, templateRec, 0x1FC);
    switch (renderSub->vec_y_flags_view.flags_u8_f8_b & 7)
    {
      case RD_THING_MODEL3:

      case RD_THING_SPRITE3:
        aux88_link_record_init(renderSub, newThing, initArg2);
        break;

      case RD_THING_NONE:
        break;

    }

    rs3d_forward_then_zero_trio(&newThing->orient.rvec.x, &newThing->orient.rvec.x);
  }
  else
  {
    mem_zero_dcache(newThing, 0x1FC);
    matrix_identity_init(&newThing->orient.rvec.x);
    aux88_record_zero_init(renderSub, newThing);
    newThing->cogLinkIdx = -1;
    newThing->mode_code_u8 = 0xFF;
  }
  newThing->pSelf = newThing;
  newThing->cogLinkIdx = -1;
  newThing->idx = newThing - (F5_PTR_LOAD(&((SithThing *)world_ptr)->msecLifeLeft, SithThing));
  newThing->mode_code_u8 = 0xFF;
}
/* --- member 4: sithThing_SetThingModel --- */

u32 sithThing_SetThingModel(SithThing *thing, s32 newModel)
{
  u32 result_flag;
  u32 saved_field;
  if (((thing->aux90U.aux90 & 7) == 1) && (thing->aux88U.aux88 != newModel))
  {
    saved_field = thing->puppetEntriesU.puppetEntries;
    thing->puppetEntriesU.puppetEntries = 0;
    aux88_record_release_by_kind(&thing->aux88U);
    aux88_record_zero_init(&thing->aux88U, thing);
    aux88_kind1_record_rand_init(&thing->aux88U, newModel);
    result_flag = 1;
    thing->puppetEntriesU.puppetEntries = saved_field;
  }
  else
  {
    result_flag = 0;
  }
  return result_flag;
}

/* --- member 5: sithThing_Create --- */


SithThing *sithThing_Create(s32 thingTypeId) {
    s32 freeThingIdx;
    SithThing *pThingElem;

    if (g_sys_bLowMemSkipFx != 0 && (thingTypeId == 0xD || thingTypeId == 0xB)) {
        return 0;
    }
    freeThingIdx = sithThing_GetFreeThingIndex();
    if (freeThingIdx < 0 && thingTypeId != 0xB) {
        sithThing_PurgeGarbageThings();
        freeThingIdx = sithThing_GetFreeThingIndex();
    }
    if (freeThingIdx < 0) {
        return 0;
    }
    pThingElem = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[freeThingIdx];
    sithThing_zeroInitSlotAndRenderData(pThingElem);
    pThingElem->idx = freeThingIdx;
    pThingElem->type = thingTypeId;
    return pThingElem;
}

/* --- member 6: sithThing_zeroInitSlotAndRenderData --- */

void sithThing_zeroInitSlotAndRenderData(SithThing *obj)
{
  mem_zero_dcache(obj, sizeof(SithThing));
  matrix_identity_init(&obj->orient);
  aux88_record_zero_init(&obj->aux88U, obj);
  obj->cogLinkIdx = -1;
  obj->mode_code_u8 = 0xff;
}

/* --- member 7: sithThing_SetPosAndOrient --- */

f32 sithThing_SetPosAndOrient(SithThing *pThing, rdVector3 *pPos, s32 orientMatrixPtrValue)
{
  s32 *ppOrientMatrixArg;
  pThing->pos.x = pPos->x;
  pThing->pos.y = pPos->y;
  pThing->pos.z = pPos->z;
  ppOrientMatrixArg = &orientMatrixPtrValue;
  c_memcpy(&pThing->orient, *ppOrientMatrixArg, 0x30);
  pThing->orient.dvec.y = (pThing->orient.dvec.z = 0.0f);
  pThing->orient.dvec.x = 0.0f;
  return 0.0f;
}

/* --- member 8: sithThing_RemoveThing --- */

void sithThing_RemoveThing(s32 rec_ptr)
{
  sithThing_FreeThing(rec_ptr);
  sithThing_FreeThingIndex((rec_ptr - (s32)((WorldCtx *)world_ptr)->things) * -0x10204081 >> 2);
}

/* --- member 9: sithThing_FreeThing --- */

void sithThing_FreeThing(s32 thingValue) {
    s32 pathFramesPtr;
    s32 userBlockPtr;

    sithPlayerControls_RemoveAutoAimTarget(thingValue);
    sithAnimate_FreeThingAnims(thingValue);
    if (F5_PTR(SithThing, thingValue)->attachFlags != 0) {
        sithThing_DetachThing(thingValue);
    }
    sithThing_DetachAttachedThings(thingValue);
    if (F5_PTR(SithThing, thingValue)->inSector.sectorIndex != 0) {
        sithThing_ExitSector(thingValue);
    }
    if (F5_PTR(SithThing, thingValue)->state_5 == SITH_MT_PATH) {
        pathFramesPtr = F5_PTR(SithThing, thingValue)->flags3U.flags3_s;
        if ((pathFramesPtr != 0) && F5_PTR(SithThing, thingValue)->p_obj_byte != 0) {
            heap_free(pathFramesPtr);
        }
    }
    if (F5_PTR(SithThing, thingValue)->pAIControl != 0) {
        sithAI_Free(thingValue);
    }
    if (F5_PTR(SithThing, thingValue)->pAnimTable != 0) {
        sithPuppet_Free(thingValue);
    }
    if (F5_PTR(SithThing, thingValue)->swapEntries != 0) {
        sithThing_ResetSwapList(thingValue);
    }
    aux88_record_release_by_kind((s32)&F5_PTR(SithThing, thingValue)->aux88U);
    userBlockPtr = F5_PTR(SithThing, thingValue)->pShadowNodes;
    if (userBlockPtr != 0) {
        heap_free(userBlockPtr);
    }
    sithSoundMixer_StopAllSoundsThing(thingValue);
    mem_zero_dcache(thingValue, 0x1FC);
    F5_PTR(SithThing, thingValue)->type = 0;
    F5_PTR(SithThing, thingValue)->idx = (s16)((s32) -((thingValue - ((WorldCtx *)world_ptr)->things) * 0x10204081) >> 2);
}
/* --- member 10: sithThing_InitializeWorldThings --- */

void sithThing_InitializeWorldThings(void)
{
  s32 thingSlotIndexDescending;
  s32 thingSlotByteAddrWord;

  level_change_state_w = 0;
  thingSlotIndexDescending = ((WorldCtx *)world_ptr)->thing_count - 1;
  ((WorldCtx *)world_ptr)->thing_high = -1;
  if (-1 < thingSlotIndexDescending) {
    thingSlotByteAddrWord = thingSlotIndexDescending * (s32)sizeof(SithThing);
    do {
      if (((SithThing *)(thingSlotByteAddrWord + ((WorldCtx *)world_ptr)->things))->type == SITH_THING_FREE) {
        sithThing_FreeThingIndex(thingSlotIndexDescending);
      }
      else if (((WorldCtx *)world_ptr)->thing_high < thingSlotIndexDescending) {
        ((WorldCtx *)world_ptr)->thing_high = thingSlotIndexDescending;
      }
      thingSlotByteAddrWord = thingSlotByteAddrWord - (s32)sizeof(SithThing);
      thingSlotIndexDescending = thingSlotIndexDescending - 1;
    } while (-1 < thingSlotIndexDescending);
  }
}

/* --- member 11: sithThing_PurgeGarbageThings --- */
void sithThing_PurgeGarbageThings(void) {
    u16 startCursor;
    u32 thingIdx;
    u32 purgedCount;
    u8 thingType;
    void *thingPtrCursor;

    purgedCount = 0;
    startCursor = ((WorldCtx *)world_ptr)->thing_scan_start;
    thingPtrCursor = F5_PTR(void, ((s32)F5_PTR(WorldCtx, world_ptr)->things) + (startCursor * 0x1FC));
    thingIdx = startCursor;
    if (thingIdx < (u16) ((WorldCtx *)world_ptr)->thing_count) {
        do {
            if (((((SithThing *)thingPtrCursor)->flagsU.flags_s) & SITH_TF_DESTROYED) || ((thingType = (((SithThing *)thingPtrCursor)->type), (((thingType == 4) | (thingType == 0xD)) != 0)) && ((((SithThing *)thingPtrCursor)->msecLifeLeft) > 0)) || ((thingType == 3) && ((*(s32 *)&(((SithThing *)thingPtrCursor)->health) & 0x08000000) != 0) && (((((SithThing *)thingPtrCursor)->flags3U.flags3_s) & SITH_PF_SURFACEBOUNCE) == 0))) {
                sithThing_RemoveThing((s32) thingPtrCursor);
                purgedCount += 1;
            }
            thingPtrCursor += 0x1FC;
            if (purgedCount >= 4U) {
                break;
            }
            thingIdx += 1;
        } while (thingIdx < (u16) ((WorldCtx *)world_ptr)->thing_count);
    }
}

/* --- member 12: sithThing_FreeThingIndex --- */


void sithThing_FreeThingIndex(s32 freeThingIndexToPush) {
    s32 scanDownCandidateIdx;

    if (freeThingIndexToPush >= ((WorldCtx *)world_ptr)->thing_scan_start) {
        if (freeThingIndexToPush == ((WorldCtx *)world_ptr)->thing_high) {
            scanDownCandidateIdx = freeThingIndexToPush - 1;
            while (scanDownCandidateIdx >= 0 && F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[scanDownCandidateIdx].type == 0) {
                scanDownCandidateIdx--;
            }
            ((WorldCtx *)world_ptr)->thing_high = scanDownCandidateIdx;
        }
        sith_thing_table[level_change_state_w++] = freeThingIndexToPush;
    }
}

/* --- member 13: sithThing_GetFreeThingIndex --- */


s32 sithThing_GetFreeThingIndex(void) {
    s16 val;

    if (level_change_state_w == 0) {
        return -1;
    }
    val = sith_thing_table[--level_change_state_w];
    if (((WorldCtx *)world_ptr)->thing_high < val) {
        ((WorldCtx *)world_ptr)->thing_high = val;
    }
    return val;
}
