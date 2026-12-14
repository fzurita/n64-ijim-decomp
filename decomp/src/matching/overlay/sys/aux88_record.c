/* MATCHING TIER-1 GROUP TU (9 fns): aux88_record_zero_init + aux88_record_release_by_kind + aux88_kind1_record_rand_init + aux88_kind6_head_set + thing_sprite_render_attach_set + thing_kind5_particle_alloc_set + frustum_rect_visibility_test + aux88_entry_bit_set_clear_word + aux88_attach_table_lazy_alloc
   union 0x41029270..0x41029668 (1016 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "types.h"
#include "f5_ovl_rs3d_types.h"
#include "sith_types.h"

/* --- member 0 (head): aux88_record_zero_init --- */

extern u8 sithPuppet_animMatrixFrameSeq;

extern u32 world_ptr;
extern s32 mgr_instance_release(WorldMeshMgr *, s32);
extern void heap_free(void *);
extern void desc_block_ctx_release(s32);
extern void record_table16_insert(s32);
extern void record_table64_insert(s32);
extern void anim_channel_block_free(Rs3dLoAuxZeroInitObj *);
extern s32 rand_next();
extern void math_scalar_util_4(void *, f32 *, SithVec3Padded *);
extern s32 g_sithRender_pActiveCameraCtx;
extern s32 wp_ctx_ptr;
extern f32 g_cam_proj_cot_half_fov;
extern f32 g_cam_proj_aspect_scale;
extern void *heap_alloc();
extern s32 mem_zero_dcache();

void aux88_record_zero_init(Rs3dLoAuxZeroInitObj *aux, u32 init_field_word)
{
  u8 seq_flag_byte;

  aux->ctx_release_s32 = 0;
  aux->flags_u8 = 0;
  aux->anim_block = 0;
  seq_flag_byte = sithPuppet_animMatrixFrameSeq;
  aux->table16_insert_s32 = (s32)init_field_word;
  aux->state_b = 0;
  aux->slot_idx = 0xff;
  aux->flags_u8 = 0;
  aux->anim_frame_seq = ~seq_flag_byte;
}

/* --- member 1: aux88_record_release_by_kind --- */


typedef struct SithAuxAttachThing {
    u8 pad_00[0x90];
    u8 attach_kind;
    u8 pad_91[0x93];
    s32 sprite_table16_handle;  /* 0x124 */
    u8 pad_128[0x0C];
    u32 particle_table64_handle; /* 0x134 */
} SithAuxAttachThing;

void aux88_record_release_by_kind(Rs3dLoAuxZeroInitObj *auxObjPtrArg) {
    switch (auxObjPtrArg->flags_u8 & 7) {
    case RD_THING_NONE:
        break;
    case RD_THING_MODEL3:
        if (auxObjPtrArg->id_s32 != 0) {
            AuxMgrInstRec *inst = F5_PTR(AuxMgrInstRec, auxObjPtrArg->id_s32);
            WorldMeshMgr *f68 = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->mesh_mgr, WorldMeshMgr);
            u16 idx = inst->idx;
            if (f68->bits_b[idx >> 5] & (1 << (idx & 0x1F))) {
                inst->state = -1;
            } else {
                if (mgr_instance_release(f68, (s32)inst) == 0) {
                    inst->state = -1;
                }
            }
            auxObjPtrArg->id_s32 = 0;
        }
        if (F5_PTR(void, auxObjPtrArg->anim_data_buf) != NULL) {
            heap_free(F5_PTR(void, auxObjPtrArg->anim_data_buf));
            auxObjPtrArg->anim_data_buf = (u32)NULL;
        }
        break;
    case RD_THING_POLYLINE:
        desc_block_ctx_release(auxObjPtrArg->ctx_release_s32);
        break;
    case RD_THING_SPRITE3:
        record_table16_insert(F5_PTR(SithAuxAttachThing, auxObjPtrArg->table16_insert_s32)->sprite_table16_handle);
        break;
    case RD_THING_PARTICLE:
        record_table64_insert(F5_PTR(SithAuxAttachThing, auxObjPtrArg->table16_insert_s32)->particle_table64_handle);
        break;
    }
    if (auxObjPtrArg->anim_block != 0) {
        anim_channel_block_free(auxObjPtrArg);
    }
}
/* --- member 2: aux88_kind1_record_rand_init --- */

void aux88_kind1_record_rand_init(Rs3dLoAuxZeroInitObj *aux, u32 init_head_word)
{
  u8 rand_byte = rand_next();

  aux->ctx_release_s32 = (s32)init_head_word;
  aux->flags_u8 = (rand_byte & 0x18) | 1;
  aux->state_a = 0;
  aux->state_b = 0;
  aux->anim_frame_seq = 0;
  aux->id_s32 = 0;
}

/* --- member 3: aux88_kind6_head_set --- */

void aux88_kind6_head_set(Rs3dLoAuxZeroInitObj *aux, u32 u_value)
{
  aux->flags_u8 = 6;
  aux->ctx_release_s32 = (s32)u_value;
}

/* --- member 4: thing_sprite_render_attach_set --- */

void thing_sprite_render_attach_set(SithThing *thing, s32 value_to_store_at_88) {
    thing->aux90U.aux90 = 4;
    thing->aux88U.aux88 = value_to_store_at_88;
}

/* --- member 5: thing_kind5_particle_alloc_set --- */

void thing_kind5_particle_alloc_set(SithAuxAttachThing *thing, u32 u_value)
{
  thing->attach_kind = 5;
  thing->particle_table64_handle = u_value;
}

/* --- member 6: frustum_rect_visibility_test --- */


s32 frustum_rect_visibility_test(f32 *world_pos, f32 radius, f32 x_min, f32 x_max, f32 y_min, f32 y_max) {
    SithVec3Padded projectedPosVec;
    f32 inv_z;
    f32 px, py;

    math_scalar_util_4(F5_PTR(WpViewCtx, g_sithRender_pActiveCameraCtx)->view_mtx, world_pos, &projectedPosVec);
    projectedPosVec.x *= F5_PTR(WpCtx, wp_ctx_ptr)->v_z;
    projectedPosVec.y *= F5_PTR(WpCtx, wp_ctx_ptr)->v_z;
    projectedPosVec.z *= F5_PTR(WpCtx, wp_ctx_ptr)->v_z;
    if (projectedPosVec.z + radius > 0.0f && projectedPosVec.z < F5_PTR(WpViewCtx, g_sithRender_pActiveCameraCtx)->far_z) {
        if (projectedPosVec.z < F5_PTR(WpViewCtx, g_sithRender_pActiveCameraCtx)->near_z) {
            projectedPosVec.z = F5_PTR(WpViewCtx, g_sithRender_pActiveCameraCtx)->near_z;
        }
        inv_z = g_cam_proj_cot_half_fov / projectedPosVec.z;
        radius *= inv_z;
        py = projectedPosVec.y * inv_z;
        if (py + radius < y_min) {
            return 0;
        }
        if (py - radius > y_max) {
            return 0;
        }
        px = projectedPosVec.x * inv_z * g_cam_proj_aspect_scale;
        if (px + radius < x_min) {
            return 0;
        }
        if (px - radius > x_max) {
            return 0;
        }
        return 1;
    }
    return 0;
}

/* --- member 7: aux88_entry_bit_set_clear_word --- */


void aux88_entry_bit_set_clear_word(Rs3dLoFrustumVisTestObj *aux88ObjPtrWord, u32 idx) {
    if (idx < (*F5_PTR(u16, aux88ObjPtrWord->u16_ptr) & 0x3F)) {
        F5_PTR_CELL(Rs3dLoAuxBitSlot) *f1c = (F5_PTR_CELL(Rs3dLoAuxBitSlot) *)(u32)aux88ObjPtrWord->attach_slots;
        aux88ObjPtrWord->bits[idx >> 5] |= 1 << (idx & 0x1F);
        (F5_PTR_LOAD(f1c, Rs3dLoAuxBitSlot))[idx].parent_node = 0;
    }
}
/* --- member 8: aux88_attach_table_lazy_alloc --- */

void aux88_attach_table_lazy_alloc(u32 *arg_base_1)

{
  u32 alloc_buf;
  short alloc_size;
  
  if (arg_base_1[6] == 0) {
    alloc_size = (*(u16 *)*arg_base_1 & 0x3f) * 0xc;
    alloc_buf = heap_alloc(alloc_size,0);
    arg_base_1[6] = alloc_buf;
    mem_zero_dcache(alloc_buf,alloc_size);
  }
  return;
}
