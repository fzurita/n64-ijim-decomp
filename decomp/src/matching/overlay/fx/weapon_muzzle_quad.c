/* MATCHING TIER-1 GROUP TU (3 fns): weapon_muzzle_disc_build + weapon_muzzle_quad_place + muzzle_slot_lifetime_tick
   union 0x410208d0..0x41020e1c (1356 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_world_types.h"

/* --- member 0 (head): weapon_muzzle_disc_build --- */


extern void *heap_alloc(u32 size, u16 flags);
extern void mem_zero_dcache(s32 arg0, s32 arg1);
extern f32 math_sin(f32 arg0);
extern f32 __cosf(f32 arg0);
extern void node_pending_pair_clear(int ctx_ptr);
extern void record_emit_driver(s32 arg0);

extern void matrix_scale_mul(void *, f32, f32, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void math_scalar_util_3(void *, void *, void *);
extern void math_scalar_util_4(void *, void *, void *);
extern void get_node_world_matrix_via_link_chain_to_dst(Rs3dLoMuzzleDiscBuildArg *, s32, void *);
extern s32 sithModel_GetMeshIndex(Rs3dLoMuzzleDiscBuildArg *, s32);
extern s32 sithModel_FindMeshEntryByKey(s32, s32);
extern u32 world_ptr;
extern Rs3dLoMuzzleQuadPlaceCfg rs3d_lo_tbl20_ae4_table[];
extern u8 g_sys_bLowMemSkipFx;
extern f32 math_ease_in_out_quad(f32 t);
extern void glow_pos_color_entry_append(s32 arg0, void *arg1, f32 arg2, void *arg3);
extern u8 muzzle_slot_lifetime_ptr_value[];
extern f32 frame_dt;

Rs3dLoMuzzleDiscHolder *weapon_muzzle_disc_build(void) {
    F5Vec3f verts[16];
    Rs3dLoMuzzleDiscPrim prims[10];
    Rs3dLoMuzzleDiscCtx ctx;
    s32 i;
    f32 angle;
    Rs3dLoMuzzleDiscHolder *obj;
    Rs3dLoMuzzleDiscTail *tail;

    obj = heap_alloc(0x278U, 0U);
    mem_zero_dcache((s32)obj, 0x278);
    mem_zero_dcache((s32)&ctx, 0x10);
    tail = &obj->tail;
    tail->flags = 0x09130009;
    tail->desc = (u32)(&ctx);
    tail->verts = (u32)verts;
    ctx.prims = (u32)prims;
    ctx.count = 0xA;
    verts[0].x = 0.0f;
    verts[0].y = 0.0f;
    verts[0].z = 0.0f;
    for (i = 0; i < 10; i++) {
        F5Vec3f *vp = &verts[i + 1];
        angle = (f32)i * F5_DEG2RAD_F * 36.0f;
        vp->x = 8.5f;
        vp->y = math_sin(angle);
        vp->z = __cosf(angle);
    }
    for (i = 0; i < 10; i++) {
        Rs3dLoMuzzleDiscPrim *pp = &prims[i];
        pp->vtx_idx_1 = i + 1;
        pp->flags = 0x92;
        pp->layout_word = 0x080C5000;
        pp->texmat_word = 0;
        pp->vtx_idx_0 = 0;
        if (i + 2 < 0xB) {
            pp->vtx_idx_2 = i + 2;
        } else {
            pp->vtx_idx_2 = 1;
        }
        pp->rgba[0] = 0xFF;
        pp->rgba[1] = 0xFF;
        pp->rgba[2] = 0xFF;
        pp->rgba[3] = 0xFF;
        pp->rgba[4] = 0xFF;
        pp->rgba[5] = 0xC0;
        pp->rgba[6] = 0x80;
        pp->rgba[7] = 0;
        pp->rgba[8] = 0xFF;
        pp->rgba[9] = 0xC0;
        pp->rgba[10] = 0x80;
        pp->rgba[11] = 0;
    }
    node_pending_pair_clear((s32)tail);
    record_emit_driver((s32)tail);
    for (i = 0; i < 4; i++) {
        Rs3dLoMuzzleSub *sub = &obj->items[i].sub;
        F5_PTR_STORE(&obj->items[i].next_sub_ptr, void, &obj->items[i].sub_ptr);
        F5_PTR_STORE(&obj->items[i].sub_ptr, void, (void *)sub);
        sub->dl_cmd = 4;
        sub->flags = 1;
        sub->hob_node = (u32)&obj->tail;
    }
    return obj;
}
/* --- member 1: weapon_muzzle_quad_place --- */


void weapon_muzzle_quad_place(Rs3dLoMuzzleDiscBuildArg *pThing) {
    F5Vec3fPadded muzzleOffsetVec;
    F5Vec3fPadded muzzleMat;
    u8 *ptr = F5_PTR(u8, ((WorldCtx *)world_ptr)->muzzle_obj);
    if (g_sys_bLowMemSkipFx == 0) {
        if (((SithWorldRenderFlagsSub *)ptr)->flags_s32 != 0xF) {
            Rs3dLoMuzzleQuadPlaceCfg *muzzleQuadPlaceCfg = &rs3d_lo_tbl20_ae4_table[pThing->weapon_muzzle_quad_place_tbl_idx];
            if (muzzleQuadPlaceCfg->to_dst > 0.0f) {
                s32 idx = 0;
                Rs3dLoMuzzleQuadSlot *muzzleQuadSlot;
                void *ptr2;
                f32 s;
                for (idx = 0; idx < 4 && (*(u32 *)&((SithWorldRenderFlagsSub *)ptr)->flags_s32 & (1 << idx)); idx++) {
                }
                muzzleQuadSlot = (Rs3dLoMuzzleQuadSlot *)(ptr + idx * 0x8C);
                ((SithWorldRenderFlagsSub *)ptr)->flags_s32 |= (1 << idx);
                ptr2 = ((Rs3dLoMuzzleQuadSlot *)muzzleQuadSlot)->quad_sub_buf;
                get_node_world_matrix_via_link_chain_to_dst(pThing, sithModel_FindMeshEntryByKey(pThing->to_dst_s32, sithModel_GetMeshIndex(pThing, 8)), ptr2);
                muzzleOffsetVec.x = muzzleQuadPlaceCfg->muzzle_offset_vec_x * 0.1f;
                muzzleOffsetVec.y = muzzleQuadPlaceCfg->muzzle_offset_vec_y * 0.1f;
                muzzleOffsetVec.z = muzzleQuadPlaceCfg->muzzle_offset_vec_z * 0.1f;
                math_scalar_util_4(ptr2, &muzzleOffsetVec, &muzzleOffsetVec);
                rot_matrix_angle_fill(&muzzleMat, -muzzleQuadPlaceCfg->roll_angle);
                s = muzzleQuadPlaceCfg->scale * 0.008f;
                matrix_scale_mul(&muzzleMat, s, s, s);
                math_scalar_util_3(&muzzleMat, ptr2, ptr2);
                muzzleQuadSlot->muzzle_offset_vec_x = muzzleOffsetVec.x;
                muzzleQuadSlot->muzzle_offset_vec_y = muzzleOffsetVec.y;
                muzzleQuadSlot->muzzle_offset_vec_z = muzzleOffsetVec.z;
                muzzleQuadSlot->lifetime = 1.0f;
                muzzleQuadSlot->decay_rate = 1.0f / muzzleQuadPlaceCfg->to_dst;
                muzzleQuadSlot->color_r = muzzleQuadPlaceCfg->color_r;
                muzzleQuadSlot->color_g = muzzleQuadPlaceCfg->color_g;
                muzzleQuadSlot->color_b = muzzleQuadPlaceCfg->color_b;
            }
        }
    }
}
/* --- member 2: muzzle_slot_lifetime_tick --- */
/* match_v100: prof=gcc295_fpfix_o2_r4k_asn64 */


void muzzle_slot_lifetime_tick(Rs3dLoMuzzleQuadHolder *muzzleOwnerObj, F5_PTR_CELL(Rs3dLoMuzzleLifetimeSlot) *ppSlotListHead) {
    s32 i;
    Rs3dLoMuzzleLifetimeSlot *slot;
    s32 bit;
    s32 mask;
    f32 val;

    for (i = 0; i < 4; i++) {
        mask = muzzleOwnerObj->active_mask;
        bit = 1 << i;
        if (mask & bit) {
            slot = &muzzleOwnerObj->slots[i];
            val = slot->life_t - (frame_dt * slot->decay_rate);
            slot->life_t = val;
            if (val < 0.0f) {
                muzzleOwnerObj->active_mask = mask ^ bit;
            } else {
                if (g_sys_bLowMemSkipFx == 0) {
                    Rs3dLoMuzzleLifetimeSlot *prev;
                    slot->alpha = (u8)(u32)(val * 255.0f);
                    prev = F5_PTR_LOAD(ppSlotListHead, Rs3dLoMuzzleLifetimeSlot);
                    F5_PTR_STORE(ppSlotListHead, Rs3dLoMuzzleLifetimeSlot, slot);
                    slot->next = (u32)prev;
                }
                glow_pos_color_entry_append(((s32)((WorldCtx *)world_ptr)->glow_sub), slot->world_pos, (2.0f * math_ease_in_out_quad(slot->life_t)) + 0.05f, muzzle_slot_lifetime_ptr_value);
            }
        }
    }
}