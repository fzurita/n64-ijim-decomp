/* MATCHING TIER-1 GROUP TU (7 fns): texture_quad_instance_construct + sprite_billboard_node_update + record_table16_alloc_init + record_table16_timeout_sweep + record_table16_insert + sprite_rec_vec3_copy + sprite_rec_find_by_key
   union 0x41029670..0x41029c68 (1528 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_rs3d_types.h"
#include "sith_types.h"

/* --- member 0 (head): texture_quad_instance_construct --- */


extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache();
extern s32 wp_ctx_ptr;
extern s32 *tex_inst_rec_ptr_by_entry_get(u16);
extern void node_pending_pair_clear(void *);
extern void obj_texture_instance_coldtbl_register(void *);

extern F5_PTR_CELL(F5_PTR_CELL(Rs3dBillboardSceneNode)) g_sithRender_pActiveCameraCtx;
extern void math_scalar_util_4(f32 *, f32 *, f32 *);
extern s32 heap_free();
extern s32 coldtbl_instance_flush_and_clear_obj_flag();
extern f32 frame_dt;
extern u32 world_ptr;


Rs3dTexQuadInstObj *texture_quad_instance_construct(u8 *pTexQuadDescBytes)
{
  Rs3dTexQuadInstObj *obj = (Rs3dTexQuadInstObj *) heap_alloc(0xB4, 0);
  u8 *p0c;
  u8 *p40;
  long texQuadFlagsWord;
  u8 *p84;
  u16 idx;
  u16 val;
  mem_zero_dcache(obj, 0xB4);
  p0c = (u8 *)&((Rs3dTexQuadInstObj *)obj)->node_ptr;
  p40 = obj->node_data;
  p84 = obj->quad_prim;
  obj->scale_ptr = (s32) p0c;
  obj->node_ptr = (s32) p40;
  ((struct Rs3dInstScaleView *) p0c)->scale_z = 1.0f;
  texQuadFlagsWord = 0x201;
  ((struct Rs3dInstRadiusView *) p0c)->scale_y = 1.0f;
  ((struct Rs3dInstDepthView *) p0c)->scale_x = 1.0f;
  do
  {
    ((struct Rs3dQuadAlphaByteView *) p40)->quad_alpha = 0x3F;
    F5_PTR_STORE(&((Rs3dTexQuadInstObj *)((u8 *)p40 - 0x40))->node_data[0x20], void, p84);
    ((struct Rs3dQuadFlagsU16View *) p84)->tex_quad_flags_word = texQuadFlagsWord;
    idx = ((SithThingMeshHeader *)pTexQuadDescBytes)->masked_id_or_flag_word;
    val = F5_PTR(WpRenderEntry, F5_PTR(WpCtx, wp_ctx_ptr)->render_entries)[idx].tex_idx;
    ((struct Rs3dQuadFlagsU32View *) p40)->flags_u32 = 0x121000;
    p84[8] = 0xFF;
    p84[9] = 0xFF;
    p84[0xA] = 0xFF;
    p84[0xB] = 0xFF;
    ((struct Rs3dQuadValU16View *) p84)->tex_idx = val;
    if (((struct Rs3dQuadDescFlagsView *) pTexQuadDescBytes)->flags_u8 & 4)
    {
      ((struct Rs3dQuadFlagsU32View *) p40)->flags_u32 |= 0x9000000;
    }
    if (((struct Rs3dQuadDescFlagsView *) pTexQuadDescBytes)->flags_u8 & 2)
    {
      ((struct Rs3dQuadFlagsU32View *) p40)->flags_u32 |= 0x800;
    }
    else
    {
      ((struct Rs3dQuadFlagsU32View *) p40)->flags_u32 |= 0x40000000;
    }
  }
  while (0);
  if ((*tex_inst_rec_ptr_by_entry_get(((SithThingMeshHeader *)pTexQuadDescBytes)->masked_id_or_flag_word)) & 0xAC000000)
  {
    ((struct Rs3dQuadFlagsU16View *) p84)->tex_quad_flags_word |= 0x100;
  }
  node_pending_pair_clear(p40);
  obj_texture_instance_coldtbl_register(p40);
  return obj;
}
/* --- member 1: sprite_billboard_node_update --- */
/* @rodata_f32 0x42800000=kSpriteBillboard_OrthoScale64 0x43800000=kRodata_sprite_billboard_node_update_256_f32 0x4f000000=kSpriteBillboard_UintToFloatBias 0x4f000000=kRodata_sprite_billboard_node_update_two31_f32 0x4f000000=kRodata_sprite_billboard_node_update_two31_f32_b 0x437f0000=kRodata_sprite_billboard_node_update_255_f32 0x4f000000=kRodata_sprite_billboard_node_update_two31_f32_c 0x3c800000=kRodata_sprite_billboard_node_update_0p015625_f32 */


void sprite_billboard_node_update(SithThing *pSpriteActor) {
    f32 billboardPosArr[16];
    SithThingMeshHeader *meshHdr = F5_PTR(SithThingMeshHeader, pSpriteActor->aux88U.aux88p);
    SithActorCombatState *combatState = ((SithActorCombatState *)&pSpriteActor->flags2U.flags2);
    Rs3dBillboardSceneNode *node = F5_PTR(Rs3dBillboardSceneNode, combatState->linked_thing_or_deadline_word);
    Rs3dBillboardTailSub *tail = &node->tail;

    if (meshHdr->flags_u8 & 2) {
        tail->scale_x = combatState->pos.x * 64.0f;
        tail->scale_y = combatState->pos.y * 64.0f;
    } else {
        WpCtx *wp = (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx));
        tail->scale_x = (combatState->pos.x * 256.0f) / wp->v_z;
        tail->scale_y = (combatState->pos.y * 256.0f) / wp->v_z;
    }
    tail->roll_angle = combatState->headPitchU.headPitch;
    tail->tex_idx = F5_PTR(WpRenderEntry, (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->render_entries)[meshHdr->masked_id_or_flag_word + combatState->color_bytes_view.b.b5].tex_idx;
    tail->col[0] = (u32)(combatState->color_bytes_view.b.b6 * (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->tint_scale);
    tail->col[1] = (u32)(combatState->color_bytes_view.b.b7 * (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->tint_scale);
    tail->col[2] = (u32)(combatState->timer_color_view.b.b8 * (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->tint_scale);
    tail->col[3] = (u32)(combatState->turnRate * combatState->pos.z * 255.0f);

    if (meshHdr->flags_u8 & 2) {
        f32 sc = 0.015625f;
        f32 *dst2 = &node->mtx[2];
        f32 *src0 = &pSpriteActor->orient.rvec.x;
        f32 *dst1 = &node->mtx[1];
        f32 *src1 = &pSpriteActor->orient.rvec.y;
        f32 *dst0 = &node->mtx[0];
        f32 *src2 = &pSpriteActor->orient.rvec.z;
        s32 j;
        for (j = 2; j >= 0; j--) {
            *dst0 = *src2 * sc;
            *dst1 = *src1 * sc;
            *dst2 = *src0 * sc;
            src2 += 3;
            src1 += 3;
            src0 += 3;
            dst0 += 3;
            dst1 += 3;
            dst2 += 3;
        }
    }

    billboardPosArr[0] = meshHdr->v_x;
    billboardPosArr[1] = meshHdr->v_z;
    billboardPosArr[2] = -meshHdr->v_y;
    math_scalar_util_4(((f32 *)&pSpriteActor->orient), billboardPosArr, node->pos);

    {
        F5_PTR_CELL(Rs3dBillboardSceneNode) *head = F5_PTR_GET(g_sithRender_pActiveCameraCtx, F5_PTR_CELL(Rs3dBillboardSceneNode));
        Rs3dBillboardSceneNode *prev = F5_PTR_LOAD(head, Rs3dBillboardSceneNode);
        F5_PTR_STORE(head, Rs3dBillboardSceneNode, node);
        node->next = prev;
    }
}
/* --- member 2: record_table16_alloc_init --- */

u32 record_table16_alloc_init(void)

{
  u32 alloc_block_ptr;
  
  alloc_block_ptr = heap_alloc(0x80,0);
  mem_zero_dcache(alloc_block_ptr,0x80);
  return alloc_block_ptr;
}

/* --- member 3: record_table16_timeout_sweep --- */

/* @rodata_f32 0x3e4ccccd=kRodata_record_table16_timeout_sweep_0p2_f32 */
void record_table16_timeout_sweep(s32 *recordTable) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (recordTable[i] != 0) {
            ((f32 *)recordTable)[16 + i] += frame_dt;
            if (((f32 *)recordTable)[16 + i] > 0.2f) {
                coldtbl_instance_flush_and_clear_obj_flag(recordTable[i] + 0x40);
                heap_free(recordTable[i]);
                recordTable[i] = 0;
                ((f32 *)recordTable)[16 + i] = 0.0f;
            }
        }
    }
}

/* --- member 4: record_table16_insert --- */

void record_table16_insert(int new_rec_ptr)

{
  int *slot_walk_ptr;
  int slot_idx;
  int *table_head_ptr;
  
  table_head_ptr = F5_PTR_LOAD((world_ptr + 0xd8), int);
  slot_idx = 0;
  slot_walk_ptr = table_head_ptr;
  do {
    if (*slot_walk_ptr == 0) {
      *slot_walk_ptr = new_rec_ptr;
      return;
    }
    slot_idx = slot_idx + 1;
    slot_walk_ptr = slot_walk_ptr + 1;
  } while (slot_idx < 0x10);
  coldtbl_instance_flush_and_clear_obj_flag(*table_head_ptr + 0x40);
  heap_free(*table_head_ptr);
  *table_head_ptr = new_rec_ptr;
  table_head_ptr[0x10] = 0;
  return;
}

/* --- member 5: sprite_rec_vec3_copy --- */

void sprite_rec_vec3_copy(s32 entryIndexWord, F5Vec3f *destVec) {
    WorldSpriteRecord *entry = &F5_PTR(WorldSpriteRecord, ((WorldCtx *)world_ptr)->rec1c_base)[entryIndexWord];
    destVec->x = entry->pos.x;
    destVec->y = entry->pos.y;
    destVec->z = entry->pos.z;
}

/* --- member 6: sprite_rec_find_by_key --- */

s32 sprite_rec_find_by_key(u32 entry_key_byte) {
    s32 i;
    WorldCtx *world = (WorldCtx *)world_ptr;
    for (i = 0; i < world->sprite_count; i++) {
        if (F5_PTR(WorldSpriteRecord, world->rec1c_base)[i].key_byte == entry_key_byte) {
            return i;
        }
    }
    return 0;
}
