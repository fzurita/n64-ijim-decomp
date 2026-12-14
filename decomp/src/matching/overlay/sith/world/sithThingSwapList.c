/* MATCHING TIER-1 GROUP TU (7 fns): sithThing_EvictMeshSwapPool + sithThing_BindMeshSwapEntries + sithThing_AddSwapEntry + sithThing_RemoveSwapEntry + sithThing_AllocSwapEntryTable + sithThing_MarkSwapEntriesDirty + sithThing_ResetSwapList
   union 0x41077740..0x41077f64 (2084 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithThing_EvictMeshSwapPool --- */


extern u32 world_ptr;
extern u8 g_sys_bLowMemForceEvict;
extern u32 sithTime_curFrame;
extern s32 mgr_instance_release(WorldMeshMgr *, s32);

extern ParticleSub *world_table_entry_read(s32);
extern ParticleSub *dl_instance_create(s32, WorldMeshMgr *, s32);
extern void group_entry_ptr_rebind();
extern void proxy_node_author(s32, s32, ParticleSub *, s32);
extern void sub40_entry_link_bind(s32, s32, ParticleSub *, s32);
extern s32 sithModel_FindMeshEntryByKey(void *, s32);
extern void * heap_alloc(u32, u16);
extern void mem_fill_byte_fast();
extern s32 mem_zero_dcache();
extern void heap_free(void *);

void sithThing_EvictMeshSwapPool(SithSurfRec *poolList)
{
  SithMeshSwapPoolEntry *entry = poolList->flags;
  WorldMeshMgr *pool = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
  u32 force = 0;
  s32 entryIdx;
  if (g_sys_bLowMemForceEvict || (pool->list_count >= 0xFD))
  {
    force = 1;
    force = 1;
  }
  for (entryIdx = 0; entryIdx < poolList->norm_idx; entryIdx++, entry++)
  {
    if (entry->mesh_idx == (-1))
    {
      continue;
    }
    if (entry->mode_code_u8 != 0)
    {
      continue;
    }
    if (entry->inst_handle == (entry->mesh_idx * 0))
    {
      entry->mesh_idx = -1;
      continue;
    }
    if ((entry->count_u8 == 0) || force)
    {
      int idx = entry->mesh_idx & 0x7FFF;
      if (pool->bits_b[((s32) idx) >> 5] & (1 << (idx & 0x1F)))
      {
        continue;
      }
      if (!mgr_instance_release(pool, entry->inst_handle))
      {
        continue;
      }
      entry->mesh_idx = -1;
    }
    if (!(sithTime_curFrame & 3))
    {
      entry->count_u8--;
    }
  }

}
/* --- member 1: sithThing_BindMeshSwapEntries --- */


void sithThing_BindMeshSwapEntries(SithThing *pInstance) {
    WorldMeshMgr *pool = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
    SithMeshSwapModelHdr *hdr = F5_PTR(SithMeshSwapModelHdr, pInstance->aux88U.aux88p);
    s32 key = hdr->model_key_packed >> 7;
    SithMeshSwapRec *rec;
    s32 n;
    s32 any_pending;
    s32 i;

    if (pInstance->render_group != 0 && (pool->bits_a[key >> 5] & (1 << (key & 0x1F)))) {
        rec = F5_PTR(SithMeshSwapRec, pInstance->swapEntries);
        n = hdr->mount_entry_count & 0x3F;
        any_pending = 0;
        for (i = 0; i < n; i++, rec++) {
            SithMeshSwapMgrSlot *slot;
            s32 idx;
            if (rec->src_model == -1 || !(rec->src_model & 0x8000)) {
                continue;
            }
            slot = &F5_PTR(SithMeshSwapMgrSlot, F5_PTR(SithMeshSwapMgr, ((WorldCtx *)world_ptr)->ovl77_mgr)->ovl77_slot_array)[rec->mgr_slot_scan_idx];
            idx = (u16)rec->src_model & 0x7FFF;
            if (F5_PTR(SithMeshSwapNode, slot->ovl77_node_ptr) == 0) {
                WorldMeshMgr *p2 = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
                slot->ovl77_node_ptr = (u32)(world_table_entry_read(((s32)p2->base) + F5_PTR(u16, p2->indices)[idx]));
                if (F5_PTR(SithMeshSwapNode, slot->ovl77_node_ptr) == 0) {
                    slot->ovl77_node_ptr = (u32)(dl_instance_create(0, pool, idx));
                    if (F5_PTR(SithMeshSwapNode, slot->ovl77_node_ptr) == 0) {
                        any_pending = 1;
                        continue;
                    }
                }
                F5_PTR(SithMeshSwapNode, slot->ovl77_node_ptr)->flags |= 2;
            }
            if (pool->bits_a[idx >> 5] & (1 << (idx & 0x1F))) {
                s32 ctx = pInstance->render_group;
                WorldMeshMgr *p3;
                group_entry_ptr_rebind(ctx, i);
                p3 = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
                if (*F5_PTR(u16, ((s32)p3->base) + F5_PTR(u16, p3->indices)[slot->swap_entry_key]) & 0x4000) {
                    proxy_node_author(ctx, i, F5_PTR(SithMeshSwapNode, slot->ovl77_node_ptr), rec->mount_entry_value);
                } else {
                    sub40_entry_link_bind(ctx, i, F5_PTR(SithMeshSwapNode, slot->ovl77_node_ptr), rec->mount_entry_value);
                }
                rec->src_model &= 0x7FFF;
            } else {
                any_pending = 1;
            }
        }
        if (!any_pending) {
            pInstance->flags_u8_field_e &= ~2;
        }
    }
}
/* --- member 2: sithThing_AddSwapEntry --- */


s32 sithThing_AddSwapEntry(SithThing *pThing, s32 meshNum, SithMeshSwapModelHdr *pSrcModel, s32 meshNumSrc) {
    SithMeshSwapModelHdr *pMountHdr = F5_PTR(SithMeshSwapModelHdr, pThing->aux88U.aux88p);
    s32 mountEntryCount = pMountHdr->mount_entry_count & 0x3F;
    s32 mountEntryValue;
    s32 slotIndexResolved;
    SithMeshSwapRec *swapSlotEntry;
    SithMeshSwapMgr *swapMgrBlock;
    SithMeshSwapMgrSlot *foundMgrSlot;
    s32 swapEntryKey;
    s32 mgrSlotScanIdx;

    if (meshNumSrc >= 0) {
        mountEntryValue = sithModel_FindMeshEntryByKey(pSrcModel, meshNumSrc);
    } else {
        mountEntryValue = ~meshNumSrc;
    }

    if (meshNum >= 0) {
        slotIndexResolved = sithModel_FindMeshEntryByKey(pMountHdr, meshNum);
    } else {
        slotIndexResolved = ~meshNum;
    }

    if (F5_PTR(void, pThing->swapEntries) == 0) {
        pThing->swapEntries = (u32)(heap_alloc(mountEntryCount * 4, 0));
        mem_fill_byte_fast(F5_PTR(void, pThing->swapEntries), 0xFF, mountEntryCount * 4);
    }

    swapSlotEntry = &F5_PTR(SithMeshSwapRec, pThing->swapEntries)[slotIndexResolved];
    if (swapSlotEntry->src_model != -1) {
        SithMeshSwapMgrSlot *previousMgrSlot;
        if (pThing->render_group != 0) {
            group_entry_ptr_rebind(pThing->render_group, slotIndexResolved);
        }
        previousMgrSlot = &F5_PTR(SithMeshSwapMgrSlot, F5_PTR(SithMeshSwapMgr, ((WorldCtx *)world_ptr)->ovl77_mgr)->ovl77_slot_array)[swapSlotEntry->mgr_slot_scan_idx];
        previousMgrSlot->count_u8--;
        if (previousMgrSlot->count_u8 == 0) {
            previousMgrSlot->previous_mgr_slot_byte = 0xC8;
        }
    }

    swapSlotEntry->src_model = pSrcModel->model_key_packed >> 7;
    swapSlotEntry->mount_entry_value = mountEntryValue;

    swapMgrBlock = F5_PTR(SithMeshSwapMgr, ((WorldCtx *)world_ptr)->ovl77_mgr);
    foundMgrSlot = 0;
    swapEntryKey = pSrcModel->model_key_packed >> 7;
    for (mgrSlotScanIdx = 0; mgrSlotScanIdx < swapMgrBlock->count_u16; mgrSlotScanIdx++) {
        foundMgrSlot = &F5_PTR(SithMeshSwapMgrSlot, swapMgrBlock->ovl77_slot_array)[mgrSlotScanIdx];
        if (foundMgrSlot->swap_entry_key == swapEntryKey) {
            foundMgrSlot->count_u8++;
            goto set_slot;
        }
    }

    for (mgrSlotScanIdx = 0; mgrSlotScanIdx < swapMgrBlock->count_u16; mgrSlotScanIdx++) {
        foundMgrSlot = &F5_PTR(SithMeshSwapMgrSlot, swapMgrBlock->ovl77_slot_array)[mgrSlotScanIdx];
        if (foundMgrSlot->swap_entry_key == -1) {
            break;
        }
    }
    if (foundMgrSlot != 0) {
        foundMgrSlot->count_u8 = 1;
        foundMgrSlot->swap_entry_key = swapEntryKey;
        foundMgrSlot->ovl77_node_ptr = 0;
    }

set_slot:
    swapSlotEntry->mgr_slot_scan_idx = mgrSlotScanIdx;
    pThing->flags_u8_field_e |= 2;
    swapSlotEntry->src_model |= 0x8000;
    return slotIndexResolved;
}
/* --- member 3: sithThing_RemoveSwapEntry --- */
/* match_v100: prof=gcc295_w32_o2_r4k_asn64 */


void sithThing_RemoveSwapEntry(SithThing *thingPtr, s32 entryIndex) {
    SithMeshSwapRec *recs;
    s32 count;
    SithMeshSwapRec *rec;
    s32 scanIdx;
    SithSlotEntryTail *worldMgrEntry;

    if (entryIndex < 0 || thingPtr == NULL) {
        return;
    }
    recs = F5_PTR(SithMeshSwapRec, thingPtr->swapEntries);
    if (recs == NULL) {
        return;
    }
    count = *F5_PTR(u16, thingPtr->aux88U.aux88p) & 0x3F;
    if (entryIndex >= count) {
        return;
    }
    rec = &recs[entryIndex];
    if (rec->src_model == -1) {
        return;
    }
    if (rec->src_model & 0x8000) {
        scanIdx = 0;
        goto loop_cond;
loop_next:
        scanIdx++;
loop_cond:
        if (scanIdx < count) {
            if (scanIdx == entryIndex) {
                goto loop_next;
            }
            if (recs[scanIdx].src_model == -1) {
                goto loop_next;
            }
            if (!(recs[scanIdx].src_model & 0x8000)) {
                goto loop_next;
            }
        }
        if (scanIdx == count) {
            thingPtr->flags_u8_field_e &= ~2;
        }
    }
    if (((void *)thingPtr->render_group) != NULL) {
        group_entry_ptr_rebind(F5_PTR(void, thingPtr->render_group), entryIndex);
    }
    worldMgrEntry = &(F5_PTR_LOAD((u32)((WorldCtx *)world_ptr)->ovl77_mgr, SithSlotEntryTail))[rec->mgr_slot_scan_idx];
    worldMgrEntry->count_u8--;
    if (worldMgrEntry->count_u8 == 0) {
        worldMgrEntry->evictTimer = 0xC8;
    }
    rec->src_model = -1;
    rec->mount_entry_value = -1;
    rec->mgr_slot_scan_idx = 0xFF;
}
/* --- member 4: sithThing_AllocSwapEntryTable --- */

u32 * sithThing_AllocSwapEntryTable(int dataElemCount)

{
  SithSwapListHdr *header;
  u32 data_block_ptr;

  header = (SithSwapListHdr *)heap_alloc(sizeof(SithSwapListHdr), 0);
  mem_zero_dcache(header, sizeof(SithSwapListHdr));
  header->count = (s16)dataElemCount;
  data_block_ptr = heap_alloc(dataElemCount << 3, 0);
  header->data_block = data_block_ptr;
  mem_fill_byte_fast(data_block_ptr, 0xff, dataElemCount << 3);
  return (u32 *)header;
}

/* --- member 5: sithThing_MarkSwapEntriesDirty --- */


void sithThing_MarkSwapEntriesDirty(SithThing *pThing) {
    u32 swapEntryCountRemaining;
    SithMeshSwapRec *pSwapEntryWalk;
    s32 anyEntryFlaggedFlag;

    pSwapEntryWalk = F5_PTR(SithMeshSwapRec, pThing->swapEntries);
    swapEntryCountRemaining = *F5_PTR(u16, pThing->aux88U.aux88p) & 0x3F;
    anyEntryFlaggedFlag = 0;
    while (swapEntryCountRemaining != 0) {
        if (pSwapEntryWalk->src_model != -1 && !(pSwapEntryWalk->src_model & 0x8000)) {
            pSwapEntryWalk->src_model |= 0x8000;
            anyEntryFlaggedFlag = 1;
        }
        swapEntryCountRemaining--;
        pSwapEntryWalk++;
    }
    if (anyEntryFlaggedFlag) {
        pThing->flags_u8_field_e |= 2;
    }
}
/* --- member 6: sithThing_ResetSwapList --- */


void sithThing_ResetSwapList(SithThing *thingPtr) {
    s32 n;
    s32 i;

    n = *F5_PTR(u16, thingPtr->aux88U.aux88p) & 0x3F;
    for (i = 0; i < n; i++) {
        if (((SithSwapSlot *)(((u32)thingPtr->swapEntries) + (u32)(i << 2)))->ref_idx != -1) {
            sithThing_RemoveSwapEntry(thingPtr, i);
        }
    }
    heap_free((void *)((u32)thingPtr->swapEntries));
    thingPtr->swapEntries = 0;
}
