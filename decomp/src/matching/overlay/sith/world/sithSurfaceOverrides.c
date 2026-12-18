/* MATCHING TIER-1 GROUP TU (15 fns): sithThing_RefreshSlotBitmapState + sithSurface_getDefaultMaterialIndex + sithSurface_SetSurfaceMaterial + sithSurface_SetWallCel + sithSurface_SetFaceGeoMode + sithSurface_SetFaceLightMode + sithThing_GetThingIndex + sithSurface_GetCenterPoint + sithSurface_HandleThingImpact + sithSurface_PlaySurfaceHitSound + sithSurface_allocOverrideTable + sithSurface_GetFaceGeoMode + sithSurface_GetFaceLightMode + sithSurface_GetWallCel + sithSurface_findOverrideSlot
   union 0x4106b8f0..0x4106c6d4 (3556 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "f5_ovl_types.h"
#include "sith_world_types.h"

/* --- member 0 (head): sithThing_RefreshSlotBitmapState --- */
extern s32 coldtbl_record_bytes_total();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern s32 mesh_entry_vertex_load();
extern void tile_slot_release_notify();
extern s32 sithWorld_FindKeyEntry();
extern u8 g_sith_mempakExpansionEnabled;
extern u32 mode_desc_tbl_pp;
extern s32 wp_ctx_ptr;

extern u32 world_ptr;
extern void rom_block_read_wait(s32, s32, s32, s32);
extern u16 * sithSurface_findOverrideSlot();
extern u16 *link_word_tile_cell_lookup();
extern void sithCog_SurfaceSendMessageEx();
extern void sithSurface_PlaySurfaceHitSound();
extern void sithSoundMixer_PlaySoundPos(u16 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);
extern int heap_alloc();
extern int mem_zero_dcache();

void sithThing_RefreshSlotBitmapState(void *pThing)
{
  u32 slot_idx;
  u32 gate_val;
  DynTaskCtx *dyn;
  u8 *alt_bitmap_base;
  u8 *bitmap_byte_ptr;
  dyn = F5_PTR(DynTaskCtx, F5_PTR(WpCtx, wp_ctx_ptr)->dyn_task_ctx);
  slot_idx = sithWorld_FindKeyEntry(pThing);
  osRecvMesg(F5_PTR(DynTaskCtx, F5_PTR(WpCtx, wp_ctx_ptr)->dyn_task_ctx)->mutex, 0, 1);
  if (((((s32)((u32)dyn->loaded_bitmap[slot_idx >> 3])) >> (slot_idx & 7)) & 1U) != 0)
  {
    tile_slot_release_notify(wp_ctx_ptr, slot_idx);
    if (((((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags) & 8) == 0 || (g_sith_mempakExpansionEnabled != 0))
    {
      alt_bitmap_base = dyn->hi_mem_bitmap;
    }
    else
    {
      alt_bitmap_base = dyn->lo_mem_bitmap;
    }
    if (((((((s32)((u32)alt_bitmap_base[slot_idx >> 3])) >> (slot_idx & 7)) & 1U) != 0) && ((gate_val = coldtbl_record_bytes_total(), 0x14000 < gate_val))) && (1 < F5_PTR(WpCtx, wp_ctx_ptr)->free_cnt))
    {
      if (mesh_entry_vertex_load(wp_ctx_ptr, slot_idx & 0xffff) != 0)
      {
        bitmap_byte_ptr = &dyn->loaded_bitmap[slot_idx >> 3];
        dyn->slot_stamp[slot_idx] = dyn->cur_stamp;
        *bitmap_byte_ptr = (*bitmap_byte_ptr) | ((u8)(1 << (slot_idx & 7)));
      }
    }
  }
  osSendMesg(F5_PTR(DynTaskCtx, F5_PTR(WpCtx, wp_ctx_ptr)->dyn_task_ctx)->mutex, 0, 0);
  return;
}

/* --- member 1: sithSurface_getDefaultMaterialIndex --- */


static __inline__ SurfOverrideSlot *find_slot(s32 *thingSlotPtr) {
    SurfOverrideTable *tbl = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->slot_table, SurfOverrideTable);
    u32 target = ((s32)thingSlotPtr - (s32)((WorldCtx *)world_ptr)->head_base) >> 3;
    u32 count = tbl->count;
    SurfOverrideSlot *cur = tbl->slots;
    u32 i;
    for (i = 0; i < count; i++, cur++) {
        if (cur->surf_idx == target) {
            return cur;
        }
    }
    return 0;
}

u16 sithSurface_getDefaultMaterialIndex(s32 *thingSlotPtr) {
    u16 ret;
    if (*thingSlotPtr & 0x100) {
#ifdef PC_PORT
        SurfOverrideSlot *slot = find_slot(thingSlotPtr); if (slot == 0) slot = F5_PTR(SurfOverrideSlot, 0x80000000u); /* [pc_port H9/T250] NULL-slot -> phys0 alias (retail lw 8(0)) */
#else
        SurfOverrideSlot *slot = find_slot(thingSlotPtr);
#endif
        if (slot->flags & 1) {
            ret = 0x7FF;
        } else {
            ret = slot->base_cel + slot->cel_off;
        }
    } else {
        WorldCtx *w = (WorldCtx *)world_ptr;
        s32 idx = ((s32)thingSlotPtr - (s32)w->head_base) >> 3;
        if (idx < w->count_u16) {
            s32 buf = w->slot_table;
            rom_block_read_wait(F5_PTR(DynTaskCtx, F5_PTR(WpCtx, wp_ctx_ptr)->dyn_task_ctx)->gsrf_handle, idx << 2, 4, buf);
            ret = F5_U32_LO16(F5_PTR(void, buf)) & 0x7FF;
        } else {
            ret = 0;
        }
    }
    return ret;
}

/* --- member 2: sithSurface_SetSurfaceMaterial --- */
/* match_v102: prof=gcc295_fpfix_o2_r4k_asn64 */


void sithSurface_SetSurfaceMaterial(s32 *pThingRecWord, s32 keyWord) {
    u16 key = keyWord;
    SlotEntry_SithWorld *slot;

    if (*pThingRecWord & 0x100) {
        slot = sithSurface_findOverrideSlot(pThingRecWord);
    } else {
        SlotTable *tbl = ((SlotTable *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->slot_table), void)));
        SlotEntry_SithWorld *entry = &tbl->entries[tbl->count++];
        u16 h;
        s32 flags;
        ActorB *unk8;
        entry->mode_code_u8 = 0;
        h = sithSurface_getDefaultMaterialIndex(pThingRecWord);
        unk8 = ((ActorB *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->head_base), void)));
        flags = *pThingRecWord;
        entry->id_u16 = h;
        entry->cur_mat_idx = h;
        entry->valid_code_s32 = 3;
        entry->id_s32 = 0;
        *pThingRecWord = flags | 0x100;
        entry->id = (ActorB *)pThingRecWord - unk8;
        slot = entry;
    }

#ifdef PC_PORT
    if (slot == 0) slot = F5_PTR(SlotEntry_SithWorld, 0x80000000u); /* [pc_port H9/T250] NULL-slot -> phys0 alias */
#endif
    slot->mode_code_u8 = 0;
    if (key != slot->cur_mat_idx) {
        slot->cur_mat_idx = key;
        sithThing_RefreshSlotBitmapState(pThingRecWord);
    }

    if (slot->cur_mat_idx == slot->id_u16 && slot->mode_code_u8 == 0 && slot->id_s32 == 0 && slot->valid_code_s32 == 3) {
        SlotTable *tbl = ((SlotTable *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->slot_table), void)));
        s32 idx = slot - tbl->entries;
        if (tbl->count >= 2) {
            u32 last = tbl->count - 1;
            if (idx != last) {
                tbl->entries[idx] = tbl->entries[last];
            }
        }
        tbl->count--;
        *pThingRecWord &= ~0x100;
    }
}
/* --- member 3: sithSurface_SetWallCel --- */


static __inline__ SithSlotField6Entry *find_wall_cel_override_slot(SithThing *pThing) {
    if (pThing->flagsU.flags_s & 0x100) {
        SithSlotField6Table *tbl = F5_PTR(SithSlotField6Table, ((WorldCtx *)world_ptr)->slot_table);
        u32 target = ((s32)pThing - (*(F5S32Long *)&((WorldCtx *)world_ptr)->head_base)) >> 3;
        SithSlotField6Entry *cur = tbl->entries;
        u32 i;
        for (i = 0; i < tbl->count; i++, cur++) {
            if (cur->id == target) {
                return cur;
            }
        }
    }
    return 0;
}

static __inline__ SithSlotField6Entry *get_or_alloc_wall_cel_override_slot(SithThing *pThing) {
    if (pThing->flagsU.flags_s & 0x100) {
        return sithSurface_findOverrideSlot(pThing);
    } else {
        SithSlotField6Table *tbl = F5_PTR(SithSlotField6Table, ((WorldCtx *)world_ptr)->slot_table);
        SithSlotField6Entry *slot = &tbl->entries[tbl->count++];
        u16 val;
        s32 id;
        s32 flags;
        slot->active_flags = 0;
        val = sithSurface_getDefaultMaterialIndex(pThing);
        id = ((s32)pThing - (*(F5S32Long *)&((WorldCtx *)world_ptr)->head_base)) >> 3;
        flags = pThing->flagsU.flags_s;
        slot->cur_val = val;
        slot->target_val = val;
        slot->valid_code_s32 = 3;
        slot->id_s32 = 0;
        pThing->flagsU.flags_s = flags | 0x100;
        slot->id = id;
        return slot;
    }
}

void sithSurface_SetWallCel(SithThing *pThing, s32 field6ValueWord) {
    u8 prev = 0;
    SithSlotField6Entry *slot;
    if (field6ValueWord != 0) {
#ifdef PC_PORT
        slot = get_or_alloc_wall_cel_override_slot(pThing); if (slot == 0) slot = F5_PTR(SithSlotField6Entry, 0x80000000u); /* [pc_port H9/T250] NULL-slot -> phys0 alias */
#else
        slot = get_or_alloc_wall_cel_override_slot(pThing);
#endif
        prev = slot->active_flags;
        slot->active_flags = field6ValueWord;
    } else {
        slot = find_wall_cel_override_slot(pThing);
        if (slot != 0) {
            prev = slot->active_flags;
            slot->active_flags = 0;
            if (slot->target_val == slot->cur_val && slot->id_s32 == 0 && slot->valid_code_s32 == 3) {
                SithSlotField6Table *tbl = F5_PTR(SithSlotField6Table, ((WorldCtx *)world_ptr)->slot_table);
                s32 idx = slot - tbl->entries;
                if (tbl->count >= 2 && idx != (s32)(tbl->count - 1)) {
                    tbl->entries[idx] = tbl->entries[tbl->count - 1];
                }
                tbl->count--;
                pThing->flagsU.flags_s &= ~0x100;
            }
        }
    }
    if (prev != field6ValueWord) {
        sithThing_RefreshSlotBitmapState(pThing);
    }
}
/* --- member 4: sithSurface_SetFaceGeoMode --- */


static __inline__ SithSlotFieldCEntry *find_geo_mode_override_slot(SithThing *pThing) {
    if (pThing->flagsU.flags_s & 0x100) {
        SithSlotFieldCTable *tbl = F5_PTR(SithSlotFieldCTable, ((WorldCtx *)world_ptr)->slot_table);
        u32 target = ((s32)pThing - ((s32)((WorldCtx *)world_ptr)->head_base)) >> 3;
        u32 count = tbl->count;
        SithSlotFieldCEntry *cur = tbl->entries;
        u32 i;
        for (i = 0; i < count; i++, cur++) {
            if (cur->id == target) {
                return cur;
            }
        }
    }
    return 0;
}

static __inline__ SithSlotFieldCEntry *get_or_alloc_geo_mode_override_slot(SithThing *pThing) {
    if (pThing->flagsU.flags_s & 0x100) {
        return sithSurface_findOverrideSlot(pThing);
    } else {
        SithSlotFieldCTable *tbl = F5_PTR(SithSlotFieldCTable, ((WorldCtx *)world_ptr)->slot_table);
        SithSlotFieldCEntry *slot = &tbl->entries[tbl->count++];
        u16 val;
        s32 flags;
        s32 id;
        slot->mode_code_u8 = 0;
        val = sithSurface_getDefaultMaterialIndex(pThing);
        id = ((s32)pThing - ((s32)((WorldCtx *)world_ptr)->head_base)) >> 3;
        flags = pThing->flagsU.flags_s;
        slot->cur_mat_idx = val;
        slot->orig_mat_idx = val;
        slot->slot_c_value_s32 = 3;
        slot->id_long = 0;
        pThing->flagsU.flags_s = flags | 0x100;
        slot->id = id;
        return slot;
    }
}

void sithSurface_SetFaceGeoMode(SithThing *pThing, s32 fieldCValueWord) {
    s32 prev = 3;
    SithSlotFieldCEntry *slot;
    if (fieldCValueWord != 3) {
#ifdef PC_PORT
        slot = get_or_alloc_geo_mode_override_slot(pThing); if (slot == 0) slot = F5_PTR(SithSlotFieldCEntry, 0x80000000u); /* [pc_port H9/T250] NULL-slot -> phys0 alias */
#else
        slot = get_or_alloc_geo_mode_override_slot(pThing);
#endif
        prev = slot->slot_c_value_s32;
        slot->slot_c_value_s32 = fieldCValueWord;
    } else {
        slot = find_geo_mode_override_slot(pThing);
        if (slot != 0) {
            prev = slot->slot_c_value_s32;
            slot->slot_c_value_s32 = 3;
            if (slot->mode_code_u8 == 0 && slot->orig_mat_idx == slot->cur_mat_idx && slot->id_long == 0) {
                SithSlotFieldCTable *tbl = F5_PTR(SithSlotFieldCTable, ((WorldCtx *)world_ptr)->slot_table);
                s32 idx = slot - tbl->entries;
                if (tbl->count >= 2 && idx != (s32)(tbl->count - 1)) {
                    tbl->entries[idx] = tbl->entries[tbl->count - 1];
                }
                tbl->count--;
                pThing->flagsU.flags_s &= ~0x100;
            }
        }
    }
    if (prev != fieldCValueWord) {
        sithThing_RefreshSlotBitmapState(pThing);
    }
}
/* --- member 5: sithSurface_SetFaceLightMode --- */
/* match_v105: prof=gcc295_fpfix_o2_r4k_asn64 */


inline static SithSlotFlagBit0Entry *find_light_mode_override_slot(SithThing *pThing) {
    if (pThing->flagsU.flags_s & 0x100) {
        SithSlotFlagBit0Table *tbl = F5_PTR(SithSlotFlagBit0Table, ((WorldCtx *)world_ptr)->slot_table);
        u32 target = (((s32) pThing) - ((s32)((WorldCtx *)world_ptr)->head_base)) >> 3;
        SithSlotFlagBit0Entry *cur = tbl->entries;
        u32 i;
        for (i = 0; i < tbl->count; i++, cur++) {
            if (cur->id == target) {
                return cur;
            }
        }
    }
    return 0;
}

inline static SithSlotFlagBit0Entry *get_or_alloc_light_mode_override_slot(SithThing *pThing) {
    if (pThing->flagsU.flags_s & 0x100) {
        return sithSurface_findOverrideSlot(pThing);
    } else {
        SithSlotFlagBit0Table *tbl = F5_PTR(SithSlotFlagBit0Table, ((WorldCtx *)world_ptr)->slot_table);
        SithSlotFlagBit0Entry *slot = &tbl->entries[tbl->count++];
        u16 val;
        s32 id;
        s32 flags;
        slot->mode_code_u8 = 0;
        val = sithSurface_getDefaultMaterialIndex(pThing);
        id = (((s32) pThing) - ((s32)((WorldCtx *)world_ptr)->head_base)) >> 3;
        flags = pThing->flagsU.flags_s;
        slot->orig_mat_idx = val;
        slot->cur_mat_idx = val;
        slot->valid_code_s32 = 3;
        slot->id_long = 0;
        pThing->flagsU.flags_s = flags | 0x100;
        slot->id = id;
        return slot;
    }
}

void sithSurface_SetFaceLightMode(SithThing *pThing, s32 bit0ValueWord) {
    s32 changed = 1;
    SithSlotFlagBit0Entry *slot;
    bit0ValueWord &= 0xFF;
    if (bit0ValueWord == 0) {
        s32 v;
#ifdef PC_PORT
        slot = get_or_alloc_light_mode_override_slot(pThing); if (slot == 0) slot = F5_PTR(SithSlotFlagBit0Entry, 0x80000000u); /* [pc_port H9/T250] NULL-slot -> phys0 alias */
#else
        slot = get_or_alloc_light_mode_override_slot(pThing);
#endif
        v = slot->id_long;
        changed = (v ^ 1) & 1;
        slot->id_long = v | 1;
    } else {
        slot = find_light_mode_override_slot(pThing);
        if (slot != 0) {
            s32 v = slot->id_long;
            changed = (v ^ 1) & 1;
            slot->id_long = v & (~1);
            if ((((slot->mode_code_u8 == 0) && (slot->cur_mat_idx == slot->orig_mat_idx)) && (slot->id_long == 0)) && (slot->valid_code_s32 == 3)) {
                SithSlotFlagBit0Table *tbl = F5_PTR(SithSlotFlagBit0Table, ((WorldCtx *)world_ptr)->slot_table);
                s32 idx = slot - tbl->entries;
                if ((tbl->count >= 2) && (idx != ((s32) (tbl->count - 1)))) {
                    tbl->entries[idx] = tbl->entries[tbl->count - 1];
                }
                tbl->count--;
                pThing->flagsU.flags_s &= ~0x100;
            }
        }
    }
    if (changed != bit0ValueWord) {
        sithThing_RefreshSlotBitmapState(pThing);
    }
}
/* --- member 6: sithThing_GetThingIndex --- */

s32 sithThing_GetThingIndex(s32 addr)
{
  return (addr - (s32)((WorldCtx *)world_ptr)->head_base) >> 3;
}

/* --- member 7: sithSurface_GetCenterPoint --- */
/* @rodata_f32 0x3b800000=kRodata_compute_mesh_vertex_centroid_0p00390625_f32 */

void sithSurface_GetCenterPoint(u32 mesh_ref, f32 *centroid_out)
{
  u16 *idx_walk;
  u16 vert_count;
  WpVertS16 *vert;
  s32 sum_x;
  s32 sum_y;
  s32 sum_z;
  WpVertS16 *vert_pool;
  f32 centroid_z;
  f32 centroid_y;
  f32 count_f;
  u16 vert_idx;

  sum_z = 0;
  sum_y = 0;
  sum_x = 0;
  vert_count = 0;
  vert_pool = F5_PTR(WpVertS16, F5_PTR(WpCtx, wp_ctx_ptr)->verts);
  idx_walk = (u16 *)link_word_tile_cell_lookup(mesh_ref);
  do {
    vert_idx = *idx_walk;
    idx_walk = idx_walk + 1;
    vert_count = vert_count + 1;
    vert = (WpVertS16 *)(((vert_idx & 0x7fff) * (u32)sizeof(WpVertS16)) + (u32)vert_pool);
    sum_x = sum_x + vert->x;
    sum_y = sum_y + vert->y;
    sum_z = sum_z + vert->z;
  } while ((vert_idx & 0x8000) == 0);
  count_f = (f32)vert_count;
  centroid_y = (f32)sum_y * 0.00390625f;
  centroid_z = (f32)sum_z * 0.00390625f;
  *centroid_out = ((f32)sum_x * 0.00390625f) / count_f;
  centroid_out[1] = centroid_y / count_f;
  centroid_out[2] = centroid_z / count_f;
}

/* --- member 8: sithSurface_HandleThingImpact --- */

void sithSurface_HandleThingImpact(WorldRec8 *surfRec, SithThing *impactThing, f32 drawRelayFloatWord, s32 soundRelayModeWord) {
    if ((impactThing->type == 3) && (impactThing->flags2U.flags2_s & 0x400)) {
        sithSurface_PlaySurfaceHitSound(surfRec, impactThing, soundRelayModeWord);
    }
    if (surfRec->flags & 2) {
        sithCog_SurfaceSendMessageEx(surfRec, impactThing, 0xA, (s32)drawRelayFloatWord, soundRelayModeWord, 0, 0);
    }
}

/* --- member 9: sithSurface_PlaySurfaceHitSound --- */
/* @rodata_f32 0x3f000000=kSithThingSlot_PlayFlagLatticeMinDist 0x40200000=kSithThingSlot_PlayFlagLatticeMaxDist */

void sithSurface_PlaySurfaceHitSound(s32 flagsWordPtr, s32 thingPtr, s32 enableFlagWord) {
    s32 thingFlagsWord;
    u16 soundId;

    if (enableFlagWord & 0x20) {
        thingFlagsWord = (*F5_PTR(s32, flagsWordPtr));
        if (thingFlagsWord & 0x10000) {
            soundId = 0x114;
        } else if (thingFlagsWord & 0x80480000) {
            soundId = 0x116;
        } else if (thingFlagsWord & 0x100000) {
            soundId = 0x2E8;
        } else {
            soundId = (-((thingFlagsWord & 0x40800000) != 0) & 0x117) | 0x115;
        }
        sithSoundMixer_PlaySoundPos(soundId, (s32)&F5_PTR(SithThing, thingPtr)->pos, F5_PTR(SithThing, thingPtr)->inSector.sectorIndex, 1.0f, 0.5f, 2.5f, 2);
    }
}

/* --- member 10: sithSurface_allocOverrideTable --- */

u32 sithSurface_allocOverrideTable(void)

{
  u32 alloc_block_ptr;
  
  alloc_block_ptr = heap_alloc(0x40c,0);
  mem_zero_dcache(alloc_block_ptr,0x40c);
  return alloc_block_ptr;
}

/* --- member 11: sithSurface_GetFaceGeoMode --- */


static __inline__ SurfOverrideSlot *find_geo_mode_override_slot_for_get(s32 *thingSlotPtr) {
    SurfOverrideTable *tbl = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->slot_table, SurfOverrideTable);
    u32 target = ((s32)thingSlotPtr - (s32)((WorldCtx *)world_ptr)->head_base) >> 3;
    u32 count = tbl->count;
    SurfOverrideSlot *cur = tbl->slots;
    u32 i;
    for (i = 0; i < count; i++, cur++) {
        if (cur->surf_idx == target) {
            return cur;
        }
    }
    return 0;
}

s32 sithSurface_GetFaceGeoMode(s32 *thingSlotPtr) {
    if (*thingSlotPtr & 0x100) {
#ifdef PC_PORT
        { SurfOverrideSlot *_sl250 = find_geo_mode_override_slot_for_get(thingSlotPtr); return (_sl250 ? _sl250 : F5_PTR(SurfOverrideSlot, 0x80000000u))->geo_mode; } /* [pc_port H9/T250] NULL-slot -> phys0 alias (retail lw 0xC(0)) */
#else
        return find_geo_mode_override_slot_for_get(thingSlotPtr)->geo_mode;
#endif
    }
    return 3;
}

/* --- member 12: sithSurface_GetFaceLightMode --- */


static __inline__ SurfOverrideSlot *find_light_mode_override_slot_for_get(s32 *thingSlotPtr) {
    SurfOverrideTable *tbl = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->slot_table, SurfOverrideTable);
    u32 target = ((s32)thingSlotPtr - (s32)((WorldCtx *)world_ptr)->head_base) >> 3;
    u32 count = tbl->count;
    SurfOverrideSlot *cur = tbl->slots;
    u32 i;
    for (i = 0; i < count; i++, cur++) {
        if (cur->surf_idx == target) {
            return cur;
        }
    }
    return 0;
}

s32 sithSurface_GetFaceLightMode(s32 *thingSlotPtr) {
    if (*thingSlotPtr & 0x100) {
#ifdef PC_PORT
        SurfOverrideSlot *_sl250 = find_light_mode_override_slot_for_get(thingSlotPtr); if ((_sl250 ? _sl250 : F5_PTR(SurfOverrideSlot, 0x80000000u))->flags & 1) { /* [pc_port H9/T250] NULL-slot -> phys0 alias (retail lw 8(0)) */
#else
        if (find_light_mode_override_slot_for_get(thingSlotPtr)->flags & 1) {
#endif
            return 0;
        }
    }
    return 4;
}

/* --- member 13: sithSurface_GetWallCel --- */


static __inline__ SurfOverrideSlot *find_wall_cel_override_slot_for_get(s32 *thingSlotPtr) {
    SurfOverrideTable *tbl = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->slot_table, SurfOverrideTable);
    u32 target = ((s32)thingSlotPtr - (s32)((WorldCtx *)world_ptr)->head_base) >> 3;
    u32 count = tbl->count;
    SurfOverrideSlot *cur = tbl->slots;
    u32 i;
    for (i = 0; i < count; i++, cur++) {
        if (cur->surf_idx == target) {
            return cur;
        }
    }
    return 0;
}

u8 sithSurface_GetWallCel(s32 *thingSlotPtr) {
    if (*thingSlotPtr & 0x100) {
#ifdef PC_PORT
        { SurfOverrideSlot *_sl250 = find_wall_cel_override_slot_for_get(thingSlotPtr); return (_sl250 ? _sl250 : F5_PTR(SurfOverrideSlot, 0x80000000u))->cel_off; } /* [pc_port H9/T250] NULL-slot -> phys0 alias (retail lbu 6(0)) */
#else
        return find_wall_cel_override_slot_for_get(thingSlotPtr)->cel_off;
#endif
    }
    return 0;
}

/* --- member 14: sithSurface_findOverrideSlot --- */


u16 *sithSurface_findOverrideSlot(s32 *thingSlotPtrWord) {
    if (*thingSlotPtrWord & 0x100) {
        SurfOverrideTable *tbl = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->slot_table, SurfOverrideTable);
        u32 target = ((s32)thingSlotPtrWord - (s32)((WorldCtx *)world_ptr)->head_base) >> 3;
        u32 count = tbl->count;
        SurfOverrideSlot *cur = tbl->slots;
        u32 i;
        for (i = 0; i < count; i++, cur++) {
            if (cur->surf_idx == target) {
                return (u16 *)cur;
            }
        }
    }
    return 0;
}
