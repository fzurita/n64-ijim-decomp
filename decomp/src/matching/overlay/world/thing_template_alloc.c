/* MATCHING TIER-1 GROUP TU (3 fns): alloc_thing_from_world_template_entry + alloc_zero_candidate_buffer_2entries + is_rec_one_of_two_strided_bases
   union 0x4108c0a0..0x4108c260 (448 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "sith_types.h"

/* --- member 0 (head): alloc_thing_from_world_template_entry --- */
/* @rodata_f32 0x3b800000=kThingTemplateAlloc_PosQ8ToFloat 0x3db40000=kThingTemplateAlloc_RotQ12ToDeg */

extern void rs3d_forward_then_zero_trio(void *a0, f32 *a1);
extern u16 g_thing_template_cand_count;
extern u32 world_ptr;
extern u32 candidate_buf_pp;

extern void *heap_alloc(u32 a0, u16 a1);
extern void mem_zero_dcache(void *a0, s32 a1);
extern u16 g_thing_template_active_flag;

SithThing *alloc_thing_from_world_template_entry(s32 templateEntryId) {
    f32 pyrVec[15];
    u16 candidateCounter = g_thing_template_cand_count;
    u32 maskedEntryIdx = (u32)templateEntryId & 0x7FFFFFFF;
    SithThing *slot;
    WorldVthgEntry *entry;

    g_thing_template_cand_count = candidateCounter + 1;
    slot = (SithThing *)(((s16)candidateCounter * (s32)sizeof(SithThing)) + (u8 *)candidate_buf_pp);
    entry = &F5_PTR_LOAD(&((WorldCtx *)world_ptr)->vthg_table, WorldVthgEntry)[maskedEntryIdx];

    slot->inSector.sectorIndex = (u32)((WorldCtx *)world_ptr)->cells + ((u32)entry->sector_idx << 6);
    slot->pos.x = (f32)entry->pos_q8[0] * F5_INV_FX8_F;
    slot->pos.y = (f32)entry->pos_q8[1] * F5_INV_FX8_F;
    slot->pos.z = (f32)entry->pos_q8[2] * F5_INV_FX8_F;
    pyrVec[0] = (f32)entry->pyr_q12[0] * 0.087890625f;
    pyrVec[1] = (f32)entry->pyr_q12[1] * 0.087890625f;
    pyrVec[2] = (f32)entry->pyr_q12[2] * 0.087890625f;
    rs3d_forward_then_zero_trio(&slot->orient, pyrVec);
    return slot;
}

/* --- member 1: alloc_zero_candidate_buffer_2entries --- */


void alloc_zero_candidate_buffer_2entries(void) {
    s32 i;
    candidate_buf_pp = (u32)heap_alloc(0x3F8, 0);
    mem_zero_dcache((void *)candidate_buf_pp, 0x3F8);
    for (i = 0; i < 2; i++) {
        ((sSithAiModelTargetEntry *)candidate_buf_pp)[i].flags_u8 = 8;
    }
    g_thing_template_cand_count = 0;
    g_thing_template_active_flag = 0;
}
/* --- member 2: is_rec_one_of_two_strided_bases --- */

u32 is_rec_one_of_two_strided_bases(int candidate_id_key)

{
  int candidate_base;
  int iter_count;

  iter_count = 0;
  candidate_base = candidate_buf_pp;
  while (iter_count < 2) {
    iter_count = iter_count + 1;
    if (candidate_id_key == candidate_base) {
      return 1;
    }
    candidate_base = candidate_base + 0x1fc;
  }
  return 0;
}
