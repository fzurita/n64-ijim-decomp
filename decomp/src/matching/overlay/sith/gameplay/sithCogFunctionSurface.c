/* MATCHING TIER-1 GROUP TU (14 fns): sithCogFunctionSurface_SetFaceGeoMode + sithCogFunctionSurface_SetSurfaceMaterial + sithCogFunctionSurface_SetSurfaceFlags + sithCogFunctionSurface_GetSurfaceFlags + sithCogFunctionSurface_ClearSurfaceFlags + sithCogFunctionSurface_GetSurfaceAdjoin + sithCogFunctionSurface_ClearFaceType + sithCogFunctionSurface_SetFaceType + sithCogFunctionSurface_SetFaceLightMode + sithCogFunctionSurface_GetFaceLightMode + sithCogFunctionSurface_SetWallCel + sithCogFunctionSurface_GetWallCel + sithCogFunctionSurface_GetSurfaceMaterial + sithCogFunctionSurface_GetSurfaceCenter
   union 0x410909e0..0x41090d38 (856 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
/* --- member 0 (head): sithCogFunctionSurface_SetFaceGeoMode --- */
#include "types.h"

extern s32 sithSurface_SetFaceGeoMode();

extern s32 sithSurface_SetSurfaceMaterial();
extern s32 * sithSurface_FindByPackedTriList();
extern s32 sithSurface_GetSurfaceByPackedID();
extern s32 *sithSector_FindWpSectorEntryByKey();
extern s32 sithThing_GetThingIndex();
extern s32 sithWorld_ClearSectorTileBits();
extern s32 sithSurface_SetFaceLightMode();
extern int sithSurface_GetFaceLightMode();
extern void sithSurface_SetWallCel(void *arg0, s32 arg1);
#ifdef PC_PORT
extern u8 sithSurface_GetWallCel();
#else
extern int sithSurface_GetWallCel();
#endif
extern int sithWorld_FindKeyEntry();
extern void sithSurface_GetCenterPoint(u32 arg0, void *arg1);
extern f32 global_vec3_scratch[3];

void sithCogFunctionSurface_SetFaceGeoMode(s32 unusedArg0, s32 geoModeArg, s32 thingSlotForwardWord) {
    if (thingSlotForwardWord != 0) {
        sithSurface_SetFaceGeoMode(thingSlotForwardWord, geoModeArg);
    }
}

/* --- member 1: sithCogFunctionSurface_SetSurfaceMaterial --- */

void sithCogFunctionSurface_SetSurfaceMaterial(u32 unusedArg1,s32 value_u16,int evt_rec_ptr)

{
  s32 masked_value_u16;

  masked_value_u16 = value_u16 & 0xFFFF;
  if (evt_rec_ptr != 0) {
    sithSurface_SetSurfaceMaterial(evt_rec_ptr,masked_value_u16);
  }
  return;
}

/* --- member 2: sithCogFunctionSurface_SetSurfaceFlags --- */

void sithCogFunctionSurface_SetSurfaceFlags(s32 unusedArg0, s32 bits_to_or, s32 *dest_s32_ptr) {
    if (dest_s32_ptr != NULL) {
        *dest_s32_ptr |= bits_to_or;
    }
}

/* --- member 3: sithCogFunctionSurface_GetSurfaceFlags --- */

s32 sithCogFunctionSurface_GetSurfaceFlags(s32 unusedArg0, s32 *value_ptr_s32) {
    if (value_ptr_s32 != NULL) {
        return *value_ptr_s32;
    }
    return -1;
}

/* --- member 4: sithCogFunctionSurface_ClearSurfaceFlags --- */

void sithCogFunctionSurface_ClearSurfaceFlags(s32 unusedArg0, s32 bits_to_andnot, s32 *dest_s32_ptr) {
    if (dest_s32_ptr != NULL) {
        *dest_s32_ptr &= ~bits_to_andnot;
    }
}

/* --- member 5: sithCogFunctionSurface_GetSurfaceAdjoin --- */

u32 sithCogFunctionSurface_GetSurfaceAdjoin(u32 unusedSender,int gate_flag)

{
  u32 *chain_ptr;
  int addr;
  u32 result_val;
  
  if (gate_flag != 0) {
    chain_ptr = (u32 *)sithSurface_FindByPackedTriList(gate_flag);
    chain_ptr = (u32 *)sithSector_FindWpSectorEntryByKey(*chain_ptr);
    addr = sithSurface_GetSurfaceByPackedID(*chain_ptr);
    if (addr != 0) {
      result_val = sithThing_GetThingIndex(addr);
      return result_val;
    }
  }
  return 0xffffffff;
}

/* --- member 6: sithCogFunctionSurface_ClearFaceType --- */

void sithCogFunctionSurface_ClearFaceType(s32 unusedSender, s32 selectFlags, s32 *pStateWord) {
    s32 *pLinkedStateWord;

    if ((pStateWord != NULL) & (selectFlags != 0)) {
        if (selectFlags & 2) {
            *pStateWord &= 0xFFFF7FFF;
        }
        if (selectFlags & 0x10) {
            *pStateWord &= ~4;
        }
        if (selectFlags & 1) {
            pLinkedStateWord = sithSurface_FindByPackedTriList(pStateWord);
            *pLinkedStateWord |= 0x20000000;
        }
    }
}

/* --- member 7: sithCogFunctionSurface_SetFaceType --- */


void sithCogFunctionSurface_SetFaceType(s32 unusedSender, u32 set_select, u32 *state_word_ptr) {
    u32 *global_state_ptr;

    if (state_word_ptr != (u32 *)0 && set_select != 0) {
        if ((set_select & 2) != 0) {
            *state_word_ptr = *state_word_ptr | 0x8000;
        }
        if ((set_select & 0x10) != 0) {
            *state_word_ptr = *state_word_ptr | 4;
        }
        if ((set_select & 1) != 0) {
            global_state_ptr = (u32 *)sithSurface_FindByPackedTriList(state_word_ptr);
            *global_state_ptr = *global_state_ptr & 0xDFFFFFFF;
        }
    }
}

/* --- member 8: sithCogFunctionSurface_SetFaceLightMode --- */

void sithCogFunctionSurface_SetFaceLightMode(u32 unusedArg1,int mode_sel,int evt_obj)

{
  if (evt_obj != 0) {
    if (mode_sel == 4) {
      sithSurface_SetFaceLightMode(evt_obj,1);
    }
    else if (mode_sel == 0) {
      sithSurface_SetFaceLightMode(evt_obj,0);
      sithWorld_ClearSectorTileBits(evt_obj);
    }
  }
  return;
}

/* --- member 9: sithCogFunctionSurface_GetFaceLightMode --- */

u32 sithCogFunctionSurface_GetFaceLightMode(u32 unusedSender,int guarded_rec_ptr)

{
  u32 selected_result;
  
  if (guarded_rec_ptr == 0) {
    selected_result = 0xffffffff;
  }
  else {
    selected_result = sithSurface_GetFaceLightMode(guarded_rec_ptr);
  }
  return selected_result;
}

/* --- member 10: sithCogFunctionSurface_SetWallCel --- */
void sithCogFunctionSurface_SetWallCel(s32 unusedSender, s32 slotField6Value, void *pSlotRec) {
    if (slotField6Value >= 0 && pSlotRec != NULL) {
        sithSurface_SetWallCel(pSlotRec, slotField6Value);
    }
}

/* --- member 11: sithCogFunctionSurface_GetWallCel --- */

u32 sithCogFunctionSurface_GetWallCel(u32 unusedSender,int guarded_rec_ptr)

{
  u32 selected_result;
  
  if (guarded_rec_ptr == 0) {
    selected_result = 0xffffffff;
  }
  else {
    selected_result = sithSurface_GetWallCel(guarded_rec_ptr);
  }
  return selected_result;
}

/* --- member 12: sithCogFunctionSurface_GetSurfaceMaterial --- */

u32 sithCogFunctionSurface_GetSurfaceMaterial(u32 unusedSender,int guarded_rec_ptr)

{
  u32 selected_result;
  
  if (guarded_rec_ptr == 0) {
    selected_result = 0xffffffff;
  }
  else {
    selected_result = sithWorld_FindKeyEntry(guarded_rec_ptr);
  }
  return selected_result;
}

/* --- member 13: sithCogFunctionSurface_GetSurfaceCenter --- */


f32 *sithCogFunctionSurface_GetSurfaceCenter(s32 unusedSender, u32 pMeshAddr) {
    if (pMeshAddr != 0) {
        sithSurface_GetCenterPoint(pMeshAddr, global_vec3_scratch);
    } else {
        global_vec3_scratch[0] = global_vec3_scratch[1] = global_vec3_scratch[2] = 0.0f;
    }
    return global_vec3_scratch;
}
