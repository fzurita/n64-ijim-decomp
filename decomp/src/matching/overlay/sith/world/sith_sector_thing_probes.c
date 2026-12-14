/* MATCHING TIER-1 GROUP TU (12 fns): sithCogFunctionSector_SetSectorLight + sithCogFunctionSector_SetSectorFlags + sithCogFunctionSector_ClearSectorFlags + sithCogFunctionSector_SetSectorThrust + sithCogFunctionSector_SetSectorAdjoins + sithCogFunctionSector_GetSectorThingCount + sithCogFunctionSector_FindSectorAtPos + sithCogFunctionSector_GetSectorPlayerCount + sithCogFunctionSector_GetSectorThrust + sithCogFunctionSector_SetSectorSurfflags + sithCogFunctionSector_ClearSectorSurfflags + sithCogFunctionSector_GetSectorFlags
   union 0x4108ff10..0x41090468 (1368 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_ui_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithCogFunctionSector_SetSectorLight --- */


extern void sithAnimate_StartSectorLightAnim(s32 arg0, s32 arg1, f32 arg2, s32 arg3);

extern void sithThing_SetThingFlags(s32, s32);
extern s32 sithThing_ClearThingFlags();
extern void sithWorld_EnableRegionCellBits(u16 *);
extern void sithWorld_DisableRegionCellBits(u16 *);
extern int sithThing_GetNumAttachedThings();
extern s32 sithIntersect_IsSphereInSector();
extern u32 world_ptr;
extern F5_PTR_CELL(s32) cur_actor_ptr;
extern F5Vec3f def_plane_org_x;
extern F5Vec3f global_vec3_scratch;

void sithCogFunctionSector_SetSectorLight(s32 unusedArg0, f32 transitionTimeFloat, rdVector3 *pSrcColor, SithSectorTintBytes *pSector) {
    SithVec3Padded colorVec;
    f32 scaledRedFloat;
    f32 scaledGreenFloat;
    f32 scaledBlueFloat;
    f32 clampedBlue;
    f32 clampedRed;
    f32 clampedGreen;
    s32 greenByte;
    if (pSector != 0) {
        scaledRedFloat = pSrcColor->x * 255.0f;
        if (scaledRedFloat < 0.0f) {
            clampedRed = 0.0f;
        } else if (scaledRedFloat > 255.0f) {
            clampedRed = 255.0f;
        } else {
            clampedRed = scaledRedFloat;
        }
        scaledGreenFloat = pSrcColor->y * 255.0f;
        colorVec.x = clampedRed;
        if (scaledGreenFloat < 0.0f) {
            clampedGreen = 0.0f;
        } else if (scaledGreenFloat > 255.0f) {
            clampedGreen = 255.0f;
        } else {
            clampedGreen = scaledGreenFloat;
        }
        scaledBlueFloat = pSrcColor->z * 255.0f;
        colorVec.y = clampedGreen;
        if (scaledBlueFloat < 0.0f) {
            clampedBlue = 0.0f;
        } else if (scaledBlueFloat > 255.0f) {
            clampedBlue = 255.0f;
        } else {
            clampedBlue = scaledBlueFloat;
        }
        colorVec.z = clampedBlue;
        if (transitionTimeFloat <= 0.0f) {
            pSector->diff_x = (s8) (u32) colorVec.x;
            greenByte = (u32) colorVec.y;
            pSector->diff_y = (s8) greenByte;
            pSector->diff_z = (s8) (u32) colorVec.z;
            return;
        }
        sithAnimate_StartSectorLightAnim((s32) pSector, (s32) &colorVec, transitionTimeFloat, 0);
    }
}
/* --- member 1: sithCogFunctionSector_SetSectorFlags --- */

void sithCogFunctionSector_SetSectorFlags(s32 unusedSender, s32 flagBitsWord, s32 pThing) {
    if ((pThing != 0) & (flagBitsWord != 0)) {
        sithThing_SetThingFlags(pThing, flagBitsWord);
    }
}

/* --- member 2: sithCogFunctionSector_ClearSectorFlags --- */

void sithCogFunctionSector_ClearSectorFlags(s32 unusedSender, s32 flagBitsWord, s32 pThing)
{
  int guardLatchWord;
  if (1)
  {
    if (guardLatchWord)
    {
      guardLatchWord = (pThing != 0) & (flagBitsWord != 0);
    }
    else
    {
      ;
    }
    if ((pThing != 0) & (flagBitsWord != 0))
    {
      sithThing_ClearThingFlags(pThing);
    }
  }
}

/* --- member 3: sithCogFunctionSector_SetSectorThrust --- */
/* matched_v109: prof=gcc295_w32_o2_r4k_asn64 size=204/204 exact=204/204 dw=0 equal_raw=True ro_eq=True */


void sithCogFunctionSector_SetSectorThrust(s32 unusedArg0, f32 velScaleFloat, F5Vec3f *srcVecPtr, SithSectorRec *outVelObjPtr) {
    if (outVelObjPtr != NULL) {
        if (srcVecPtr->x != 0.0f || srcVecPtr->y != 0.0f || srcVecPtr->z != 0.0f) {
            f32 vx = srcVecPtr->x * velScaleFloat;
            outVelObjPtr->flags |= 8;
            outVelObjPtr->thrustX = (s16)(s32)(vx * 256.0f);
            outVelObjPtr->thrustY = (s16)(s32)((srcVecPtr->y * velScaleFloat) * 256.0f);
            outVelObjPtr->thrustZ = (s16)(s32)((srcVecPtr->z * velScaleFloat) * 256.0f);
        } else {
            outVelObjPtr->thrustX = 0;
            outVelObjPtr->thrustY = 0;
            outVelObjPtr->thrustZ = 0;
            outVelObjPtr->flags &= ~8;
        }
    }
}

/* --- member 4: sithCogFunctionSector_SetSectorAdjoins --- */

void sithCogFunctionSector_SetSectorAdjoins(s32 unusedSender, s32 flagByteArg1, u16 *pRegionHdrWord) {
    s32 flagByteValue = flagByteArg1 & 0xFF;
    if (pRegionHdrWord != NULL) {
        u16 regionHdrWordValue = *pRegionHdrWord;
        if (flagByteValue != 0) {
            if (regionHdrWordValue & 0x80) {
                sithWorld_DisableRegionCellBits(pRegionHdrWord);
            }
        } else if (!(regionHdrWordValue & 0x80)) {
            sithWorld_EnableRegionCellBits(pRegionHdrWord);
        }
    }
}

/* --- member 5: sithCogFunctionSector_GetSectorThingCount --- */

u32 sithCogFunctionSector_GetSectorThingCount(u32 unusedSender,int guarded_rec_ptr)

{
  u32 selected_result;
  
  if (guarded_rec_ptr == 0) {
    selected_result = 0xffffffff;
  }
  else {
    selected_result = sithThing_GetNumAttachedThings(guarded_rec_ptr);
  }
  return selected_result;
}

/* --- member 6: sithCogFunctionSector_FindSectorAtPos --- */

u32 sithCogFunctionSector_FindSectorAtPos(u32 unusedSender,u32 probe_ctx)

{
  int probe_res;
  u32 probe_idx;
  
  probe_idx = 0;
  if (((WorldCtx *)world_ptr)->cell_count != 0) {
    do {
      probe_res = sithIntersect_IsSphereInSector(probe_ctx,probe_idx & 0xffff);
      if (probe_res != 0) {
        return probe_idx;
      }
      probe_idx = probe_idx + 1;
    } while ((int)probe_idx < (int)(u32)((WorldCtx *)world_ptr)->cell_count);
  }
  return 0xffffffff;
}

/* --- member 7: sithCogFunctionSector_GetSectorPlayerCount --- */

s32 sithCogFunctionSector_GetSectorPlayerCount(s32 unusedArg0, s32 compare_sector_ptr_value) {
    return (F5_PTR(SithThing, *F5_PTR_GET(cur_actor_ptr, s32))->inSector.sectorIndex) == compare_sector_ptr_value;
}

/* --- member 8: sithCogFunctionSector_GetSectorThrust --- */
/* @rodata_f32 0x3b800000=kSithCogFunctionSector_ThrustQ8ToFloat */

F5Vec3f *sithCogFunctionSector_GetSectorThrust(s32 unusedArg0, SithSectorRec *sector) {
    if (sector != NULL) {
        global_vec3_scratch.x = (f32)sector->thrustX * 0.00390625f;
        global_vec3_scratch.y = (f32)sector->thrustY * 0.00390625f;
        global_vec3_scratch.z = (f32)sector->thrustZ * 0.00390625f;
    } else {
        global_vec3_scratch.x = def_plane_org_x.x;
        global_vec3_scratch.y = def_plane_org_x.y;
        global_vec3_scratch.z = def_plane_org_x.z;
    }
    return &global_vec3_scratch;
}

/* --- member 9: sithCogFunctionSector_SetSectorSurfflags --- */

void sithCogFunctionSector_SetSectorSurfflags(s32 unusedArg0, s32 sectorFlagsMaskWord, SithSectorRec *sector) {
    WorldRec8 *pEntry;
    u32 entryIdx;

    if ((sector != NULL) & (sectorFlagsMaskWord != 0)) {
        entryIdx = 0;
        pEntry = &F5_PTR(WorldRec8, ((WorldCtx *)world_ptr)->head_base)[sector->surfBaseIdx];
        if (sector->numSurfs != 0) {
            do {
                pEntry->flags |= sectorFlagsMaskWord;
                entryIdx += 1;
                pEntry += 1;
            } while (entryIdx < sector->numSurfs);
        }
    }
}

/* --- member 10: sithCogFunctionSector_ClearSectorSurfflags --- */

void sithCogFunctionSector_ClearSectorSurfflags(s32 unusedArg0, s32 sectorFlagsMaskWord, SithSectorRec *sector) {
    WorldRec8 *pEntry;
    u32 entryIdx;

    if ((sector != NULL) & (sectorFlagsMaskWord != 0)) {
        entryIdx = 0;
        pEntry = &F5_PTR(WorldRec8, ((WorldCtx *)world_ptr)->head_base)[sector->surfBaseIdx];
        if (sector->numSurfs != 0) {
            do {
                pEntry->flags &= ~sectorFlagsMaskWord;
                entryIdx += 1;
                pEntry += 1;
            } while (entryIdx < sector->numSurfs);
        }
    }
}

/* --- member 11: sithCogFunctionSector_GetSectorFlags --- */

u16 sithCogFunctionSector_GetSectorFlags(s32 unusedArg0, u16 *value_ptr_u16) {
    if (value_ptr_u16 != NULL) {
        return *value_ptr_u16;
    }
    return 0U;
}
