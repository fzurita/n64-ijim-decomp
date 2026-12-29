/* MATCHING TIER-1 GROUP TU (9 fns): level_shadow_ctx_build + mesh_poly_stream_emit + group_rec_alloc_init + thing_shadow_quad_build + walk_shadow_pair_build + shadow_surface_cast + thing_shadow_update + obj_group_nodes_init + actor_type_shadow_quad_build_if
   union 0x41015a40..0x41016fe4 (5540 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_rs3d_types.h"
#include "types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"
#include "sith_world_types.h"

/* --- member 0 (head): level_shadow_ctx_build --- */
/* MATCHING TIER-1 C FUNCTION: level_shadow_ctx_build (profile=gcc295_w32_o2_r4k_asn64) */
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3f;
typedef struct 
{
  u8 pad0[0x3F];
  u8 shadow_idx;
} WorldNode;
typedef struct 
{
  u8 pad0[0xC];
  F5Ptr32 nodes;
  u8 pad10[0x32];
  u16 count;
} ShadowWorldView;
typedef struct 
{
  u8 pad0[0x32];
  u16 static_shadow_count;
} ShadowWpCtxView;
typedef struct 
{
  u8 pad0[8];
  s32 dl_cmd;
  u8 padC[0x14];
  union {
      s32 i;
      f32 f;
  } mesh_desc;
  union {
      s32 i;
      f32 f;
  } verts;
  u8 pad28[0x1C];
} ShadowQuadRenderNode;
typedef struct 
{
  s32 sector_shadows;
  F5Ptr32 sshw_buf;
  ShadowQuadRenderNode items[3];
  s32 default_group;
} ShadowCtx;
typedef struct 
{
  u8 pad0[8];
  F5Ptr32 prims;
  s32 prim_count;
} ShadowQuadMeshHdr;
typedef struct 
{
  s32 prim_flags;
  s32 layout;
  s32 mat_packed;
  u8 padC[2];
  s16 vtx_idx1;
  s16 vtx_idx2;
  s16 vtx_idx3;
  u8 pad14[6];
  s16 v1;
  s16 u2;
  s16 v2;
  s16 u3;
  s32 color_rgba;
} ShadowQuadDrawDesc;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u32 world_ptr;
extern void * heap_alloc(u32, u16);
extern void heap_free(void *);
extern void mem_zero_dcache(void *, s32);
extern s32 sprintf(char *, const char *, ...);
extern void *res_load_by_name(char *);
extern void mesh_poly_stream_emit();
extern s32 tex_desc_load_register(const char *, s32, s32);
extern void node_pending_pair_clear();
extern void record_emit_driver();
extern Rs3dGroupRec * group_rec_alloc_init();

extern u32 mesh_stream_buf_base;
extern u8 g_shadow_joint_probe_indices[];
extern u8 sithThing_GetThingJointIndex(s32, u8);
extern u8 g_sys_bLowMemSkipFx;
extern F5_PTR_CELL(F5_PTR_CELL(Rs3dShadowGroupSub)) g_sithRender_pActiveCameraCtx;
extern s32 shadow_surface_cast(SithThing *pEnt, f32 *pOutNormalArr, f32 *pOutVertPosArr, f32 extraDistFloat);
extern void math_scalar_util_6();
extern f32 sithPhysics_GetThingHeight();
extern f32 vec3_normalize(void *arg0);
extern void get_node_world_matrix_via_link_chain_to_dst(void *arg0, s32 arg1, void *arg2);
extern u16 *link_word_tile_cell_lookup(void *);
extern void sithCollision_SearchForCollisions(s32, s32, F5Vec3f *, F5Vec3f *, f32, f32, s32);
extern Rs3dHitRec *sithCollision_PopStack(void);
extern void sithSurface_GetFaceVertexAndNormal(s32, f32 *, f32 *);
extern s32 rs3d_draw_slot_idx;
extern f32 nearest_entry_pos_query(SithThing *, F5Vec3f *, f32);
extern F5_PTR_CELL(s32) cur_actor_ptr;

ShadowCtx *level_shadow_ctx_build(s32 levelNum)
{
  char buf[0x40];
  Vec3f verts[4];
  ShadowQuadDrawDesc primDesc;
  ShadowQuadMeshHdr meshDesc;
  ShadowCtx *ctx;
  s32 i;
  s32 off;
  s32 idx;
  WorldNode *node;
  ShadowQuadRenderNode *sub;
  ctx = (ShadowCtx *) heap_alloc(0xD8, 0U);
  mem_zero_dcache(ctx, 0xD8);
  if ((F5_PTR_LOAD(F5_PTR_LOAD((&wp_ctx_ptr), F5_PTR_CELL(ShadowWpCtxView)), ShadowWpCtxView))->static_shadow_count != 0)
  {
    void *p = heap_alloc((F5_PTR_LOAD(F5_PTR_LOAD((&wp_ctx_ptr), F5_PTR_CELL(ShadowWpCtxView)), ShadowWpCtxView))->static_shadow_count * 0x44, 0U);
    s32 n = (F5_PTR_LOAD(F5_PTR_LOAD((&wp_ctx_ptr), F5_PTR_CELL(ShadowWpCtxView)), ShadowWpCtxView))->static_shadow_count * 0x44;
    ctx->sector_shadows = (s32)p;
    mem_zero_dcache(p, n);
    sprintf(buf, "level/l%02ld/sshw", levelNum);
    idx = 0;
    i = 0;
    ctx->sshw_buf = (F5Ptr32)(u32)res_load_by_name(buf);
    node = F5_PTR(WorldNode, (*F5_PTR(ShadowWorldView, world_ptr)).nodes);
    if ((*F5_PTR(ShadowWorldView, world_ptr)).count != 0)
    {
      off = 0;
 do {
     do {
         if (node->shadow_idx != 0) {
             mesh_poly_stream_emit(ctx, node, ctx->sector_shadows + off);
             off += 0x44;
             node->shadow_idx = idx;
             idx++;
         }
         i++;
         node++;
     } while (i < (*F5_PTR(ShadowWorldView, world_ptr)).count);
 } while (0);
    }
    heap_free(F5_PTR(void, ctx->sshw_buf));
  }
  do {
      mem_zero_dcache(&meshDesc, 0x10);
  } while (0);
  mem_zero_dcache(&primDesc, 0x28);
  meshDesc.prims = (F5Ptr32)(u32)&primDesc;
  meshDesc.prim_count = 1;
  primDesc.prim_flags = 0xE;
  primDesc.layout = 0x0A0C9005;
  primDesc.mat_packed = F5_PACK_MAT_ONLY(tex_desc_load_register("shad_streak", 0, 0x20000000));
  sub = &ctx->items[0];
  primDesc.color_rgba = -1;
  primDesc.v1 = 0x1000;
  primDesc.u2 = 0x1000;
  primDesc.v2 = 0x1000;
  primDesc.u3 = 0x1000;
  primDesc.vtx_idx1 = 1;
  primDesc.vtx_idx2 = 2;
  primDesc.vtx_idx3 = 3;
  verts[0].z = 0.0f;
  verts[1].z = 0.0f;
  verts[2].z = 0.0f;
  verts[3].z = 0.0f;
  sub->dl_cmd = 0x104009;
  verts[0].x = -0.01f;
  verts[0].y = 0.005f;
  verts[1].x = -0.01f;
  verts[1].y = -0.09f;
  verts[2].x = 0.01f;
  verts[2].y = -0.09f;
  verts[3].x = 0.01f;
  verts[3].y = 0.005f;
  sub->mesh_desc.i = (s32) &meshDesc;
  sub->verts.i = (s32) verts;
  node_pending_pair_clear(sub);
  record_emit_driver(sub);
  verts[0].z = 0.0f;
  verts[1].z = 0.0f;
  verts[2].z = 0.0f;
  verts[3].z = 0.0f;
  verts[0].x = -0.05f;
  verts[0].y = 0.05f;
  verts[1].x = -0.05f;
  verts[1].y = -0.05f;
  verts[2].x = 0.05f;
  verts[2].y = -0.05f;
  verts[3].x = 0.05f;
  verts[3].y = 0.05f;
  primDesc.mat_packed = F5_PACK_MAT_ONLY(tex_desc_load_register("shad_round", 0, 0x20000000));
  sub = &ctx->items[1];
  sub->dl_cmd = 0x104009;
  sub->mesh_desc.i = (s32) &meshDesc;
  sub->verts.i = (s32) verts;
  node_pending_pair_clear(sub);
  record_emit_driver(sub);
  verts[0].x = -0.05f;
  verts[0].z = 0.0f;
  verts[1].x = -0.05f;
  verts[1].z = 0.0f;
  verts[2].x = 0.05f;
  verts[2].z = 0.0f;
  verts[3].x = 0.05f;
  verts[3].z = 0.0f;
  verts[0].y = 0.1f;
  verts[1].y = -0.1f;
  verts[2].y = -0.1f;
  verts[3].y = 0.1f;
  primDesc.mat_packed = F5_PACK_MAT_ONLY(tex_desc_load_register("shad_square", 0, 0x20000000));
  sub = &ctx->items[2];
  sub->dl_cmd = 0x104009;
  sub->mesh_desc.i = (s32) &meshDesc;
  sub->verts.i = (s32) verts;
  node_pending_pair_clear(sub);
  record_emit_driver(sub);
  ctx->default_group = group_rec_alloc_init(ctx, 0, 1);
  return ctx;
}

/* --- member 1: mesh_poly_stream_emit --- */


void mesh_poly_stream_emit(WorldMeshMgr *pMeshBase, Rs3dMeshPolyEmitArg *pMeshDesc, Rs3dShadowStreamArg *pEmitCtx) {
    PolyStreamLocalCtx local;
    u32 *out;
    u8 *p;
    u32 i;
    s32 temp;
    u32 *buf;
    u32 count;

    buf = (u32 *)mesh_stream_buf_base;
    count = pMeshDesc->poly_count;
    pEmitCtx->f20_u.f20_h = (u32)((u8 *)&local);
    local.reserved = 0;
    local.next = 0;
    local.out_buf = (u32)buf;
    local.count = count;
    pEmitCtx->dl_cmd = 0x160008;
    pEmitCtx->dl_flags = 0x1000;
    if (*(F5_PTR_LOAD(&((WorldCtx *)world_ptr)->color_ramp, u8)) != 0) {
        pEmitCtx->dl_flags = 0x1010;
    }

    out = (u32 *)mesh_stream_buf_base;
    p = &F5_PTR(u8, pMeshBase->mq)[pMeshDesc->idx_u16];
    i = 0;
    if (local.count != 0) {
        Rs3dMeshPolyWpEntry *wp_entries = F5_PTR(Rs3dMeshPolyWpEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries);
        do {
            u16 tex_idx = *(u16 *)(p + 2);
            u16 poly_cnt = *(u16 *)p;
            Rs3dSrcTri *src = (Rs3dSrcTri *)(p + 4);
            Rs3dMeshPolyWpEntry *entry;
            u32 n_words;
            u32 total_words;
            u32 hdr;
            u16 *dst1;
            u16 *dst2;
            u32 j;

            out[0] = 0x806;
            entry = &wp_entries[tex_idx];
            n_words = ((u32)(poly_cnt + 1) >> 1) + 4;
            total_words = n_words + poly_cnt;
            hdr = n_words | 0x100000;
            out[1] = hdr | (total_words << 24) | 0x3000;
            out[3] = -1;
            out[2] = F5_PACK_MAT_NVERTS(entry->poly_cnt_word, poly_cnt - 2);
            dst1 = (u16 *)(out + 4);
            dst2 = (u16 *)(out + n_words);
            for (j = 0; j < poly_cnt; j++) {
                dst1[j] = src->c;
                ((PolyIndexPair *)dst2)[j].a = src->a;
                ((PolyIndexPair *)dst2)[j].b = src->b;
                src++;
            }
            out += total_words;
            p = (u8 *)src;
            i++;
        } while (i < local.count);
    }

    pEmitCtx->stream_end = (u32)p;
    node_pending_pair_clear((int)pEmitCtx);
    record_emit_driver((s32)pEmitCtx);
    temp = pEmitCtx->driver_out;
    pEmitCtx->driver_out = 0;
    pEmitCtx->saved_driver_out = temp;
}
/* --- member 2: group_rec_alloc_init --- */


Rs3dGroupRec *group_rec_alloc_init(s32 basePtrWord, s32 probeKeyWord, s32 modeFlagWord) {
    s32 n = (modeFlagWord & 3) ? 1 : 2;
    s32 sz = n * 0x84 + 0xC;
    Rs3dGroupRec *rec = (Rs3dGroupRec *)heap_alloc(sz, 0);
    s32 i;
    Rs3dGroupMeshEntry *elems;
    mem_zero_dcache(rec, sz);
    elems = (Rs3dGroupMeshEntry *)rec->elems_base;
    for (i = 0; i < n; i++) {
        Rs3dGroupAllocSub *s = ((Rs3dGroupAllocSub *)&elems[i].render_sub_buf[0]);
        u8 *p8 = (u8 *)&elems[i].node_head;
        elems[i].node_list_ptr = (u32)p8;
        elems[i].node_head = (u32)s;
        s->dl_cmd = 4;
        s->flags_s32 = 1;
        if (modeFlagWord & 1) {
            s->base_ptr_word = basePtrWord + 0x4C;
        } else if (modeFlagWord & 2) {
            s->base_ptr_word = basePtrWord + 0x90;
        } else {
            s->base_ptr_word = basePtrWord + 8;
        }
        if (*F5_PTR(u8, ((WorldCtx *)world_ptr)->color_ramp) != 0) {
            s->flags_s32 |= 0x10;
        }
    }
    rec->entries = (u32)elems;
    rec->mode_flags = modeFlagWord;
    if (modeFlagWord & 4) {
        for (i = 0; i < 4; i++) {
            rec->joint_idx_a = sithThing_GetThingJointIndex(probeKeyWord, g_shadow_joint_probe_indices[i]);
            rec->joint_idx_b = sithThing_GetThingJointIndex(probeKeyWord, g_shadow_joint_probe_indices[i + 4]);
            if (rec->joint_idx_a != 0 && rec->joint_idx_b != 0) {
                break;
            }
        }
    }
    return rec;
}
/* --- member 3: thing_shadow_quad_build --- */


void thing_shadow_quad_build(SithThing *pThing, ThingShadowWrap *pShadowWrap, f32 shadowScaleFloat, u8 shadowModeByte) {
    F5Vec3fPadded vecBuf0;
    F5Vec3fPadded vecBuf1;
    F5Vec3fPadded vecBuf2;
    F5Vec3fPadded vD0;
    f32 valF;
    Rs3dShadowGroupSub *p1;
    f32 *m;
    f32 dot;
    f32 sc;

    if (g_sys_bLowMemSkipFx != 0) {
        return;
    }
    if (pThing->alpha == 0) {
        return;
    }
    if (pThing->shadowAlpha == 0) {
        return;
    }

    {
        F5Vec3f *pD0 = ((F5Vec3f *)&vD0.x);
        sc = (shadowModeByte != 0) ? 0.3f : 0.1f;
        if (shadow_surface_cast(pThing, pD0, ((F5Vec3f *)&vecBuf0.x), sc) == 0) {
        return;
    }

    }
    p1 = F5_PTR(Rs3dShadowGroupSub, pShadowWrap->shadow_group_ptr);
    m = F5_PTR(ShadowOrientMat, p1->mat_ptr)->m;
    vecBuf2.x = pThing->orient.rvec.y;
    vecBuf2.y = pThing->orient.lvec.y;
    vecBuf2.z = pThing->orient.uvec.y;
    math_scalar_util_6(((F5Vec3f *)&vecBuf1.x), ((F5Vec3f *)&vecBuf2.x), ((F5Vec3f *)&vD0.x));
    math_scalar_util_6(((F5Vec3f *)&vecBuf2.x), ((F5Vec3f *)&vD0.x), ((F5Vec3f *)&vecBuf1.x));

    dot = (vD0.x * (pThing->pos.x - vecBuf0.x) + vD0.y * (pThing->pos.y - vecBuf0.y) + vD0.z * (pThing->pos.z - vecBuf0.z)) / vD0.z;
    {
        f32 sc2 = (f32)F5_PTR(Rs3dThingShadowScale, pThing->aux88U.aux88p)->shadow_scale_q12 * F5_INV_FX12_F * 10.0f;
        f32 scale = sc2 * shadowScaleFloat;
    m[9] = pThing->pos.x;
    m[10] = pThing->pos.y;
    m[11] = pThing->pos.z - dot;

    if (shadowModeByte == 0) {
        valF = (pThing->pos.z - sithPhysics_GetThingHeight(pThing) - m[11]) * 10.0f;
        valF = (valF < 0.1f) ? 1.0f : ((valF > 1.1f) ? 0.0f : (1.0f - (valF - 0.1f)));
    } else {
        f32 valF2;
        valF = (pThing->pos.z - sithPhysics_GetThingHeight(pThing) - m[11]) * 10.0f;
        valF2 = valF * 0.7f - 0.05f;
        if (valF2 < 0.0f) {
            valF2 = 0.0f;
        } else if (valF2 > 0.9f) {
            valF2 = 0.9f;
        }
        valF = valF2;
        scale *= 1.0f - valF * 0.3f;
    }

    vecBuf1.x *= scale;
    vecBuf1.y *= scale;
    vecBuf1.z *= scale;
    vecBuf2.x *= scale;
    vecBuf2.y *= scale;
    vecBuf2.z *= scale;

    m[0] = vecBuf1.x;
    m[3] = vecBuf1.y;
    m[6] = vecBuf1.z;
    m[1] = vecBuf2.x;
    m[4] = vecBuf2.y;
    m[7] = vecBuf2.z;
    m[2] = vD0.x;
    m[5] = vD0.y;
    m[8] = vD0.z;

    F5_PTR(Rs3dShadowGroupSub, pShadowWrap->shadow_group_ptr)->p_thing = (u8)(u32)((f32)pThing->alpha * 0.65f * valF * (f32)pThing->shadowAlpha * F5_INV_U8_F);
    if (F5_PTR(Rs3dShadowGroupSub, pShadowWrap->shadow_group_ptr)->p_thing != 0) {
        Rs3dShadowGroupSub *old = F5_PTR_LOAD(F5_PTR_GET(g_sithRender_pActiveCameraCtx, F5_PTR_CELL(Rs3dShadowGroupSub)), Rs3dShadowGroupSub);
        F5_PTR_STORE(F5_PTR_GET(g_sithRender_pActiveCameraCtx, F5_PTR_CELL(Rs3dShadowGroupSub)), Rs3dShadowGroupSub, p1);
        p1->next = old;
    }
    }
}
/* --- member 4: walk_shadow_pair_build --- */


void walk_shadow_pair_build(SithThing *pThing, s32 *pRecTableBase, Rs3dShadowSrcPosVec2 *pSrcPosVec, f32 blendFactorFloat) {
    F5Vec3fPadded surfPointVec;
    F5Vec3fPadded crossVec;
    F5Vec3fPadded deltaDirVec;
    F5Vec3fPadded surfNormal;
    Rs3dShadowMatrixBuf nodeMatrixVec;
    u8 *pNodePtrTbl;
    s32 *pScaleWord;
    GfxMatrixListNode *pRecSlot;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 tintByteFloat;
    f32 deltaLenFloat;
    f32 shadowFadeFloat;
    f32 srcPosZFloat;
    f32 projPosZFloat;
    f32 clampedLen;
    f32 clampedFade;
    f32 clampedBlend;
    f32 fadeRange;
    s32 footIdx;
    s32 unusedS5;
    s32 unusedS6;
    s32 unusedS7;
    void *pShadowRec;
    void *pShadowBase;
    Rs3dShadowOutMat34 *pShadowOutRec;
    if (g_sys_bLowMemSkipFx == 0) {
        if ((pThing->alpha != 0) && (pThing->shadowAlpha != 0)) {
            if (shadow_surface_cast(pThing, &surfNormal, &surfPointVec, 0.1f) != 0) {
                if (blendFactorFloat < 0.0f) {
                    clampedBlend = 0.0f;
                } else if (blendFactorFloat > 1.0f) {
                    clampedBlend = 1.0f;
                } else {
                    clampedBlend = blendFactorFloat;
                }
                deltaDirVec.z = 0.0f;
                deltaDirVec.x = pSrcPosVec->delta_dir_vec_x - pThing->pos.x;
                deltaDirVec.y = pSrcPosVec->delta_dir_vec_y - pThing->pos.y;
                deltaLenFloat = vec3_normalize(&deltaDirVec);
                if (!(deltaLenFloat < 0.0001f)) {
                    if (deltaLenFloat < 0.35f) {
                        clampedLen = 0.35f;
                    } else if (deltaLenFloat > 0.55f) {
                        clampedLen = 0.55f;
                    } else {
                        clampedLen = deltaLenFloat;
                    }
                    deltaLenFloat = 2.0f * clampedLen;
                    math_scalar_util_6(&crossVec, &deltaDirVec, &surfNormal);
                    math_scalar_util_6(&deltaDirVec, &surfNormal, &crossVec);
                    footIdx = 0;
                    pNodePtrTbl = (u8 *)pRecTableBase + 5;
                    for (; footIdx < 2; footIdx++) {
                        pRecSlot = F5_PTR(GfxMatrixListNode, *pRecTableBase + footIdx * 0x84);
                        pShadowBase = F5_PTR(void, pRecSlot->matrix_buf_or_pal_item_ptr);
                        get_node_world_matrix_via_link_chain_to_dst(pThing, pNodePtrTbl[footIdx], &nodeMatrixVec);
                        pShadowOutRec = (Rs3dShadowOutMat34 *)((u8 *)pShadowBase + 4);
                        pShadowOutRec->cross_vec_x = crossVec.x;
                        pShadowOutRec->cross_vec_y = crossVec.y;
                        pShadowOutRec->cross_vec_z = crossVec.z;
                        sx = deltaDirVec.x;
                        pShadowOutRec->dir_vec_x = sx;
                        sy = deltaDirVec.y;
                        pShadowOutRec->dir_vec_y = sy;
                        sz = deltaDirVec.z;
                        pShadowOutRec->dir_vec_z = sz;
                        pShadowOutRec->sp_d_x = surfNormal.x;
                        pShadowOutRec->sp_d_y = surfNormal.y;
                        pShadowOutRec->sp_d_z = surfNormal.z;
                        pShadowOutRec->dir_vec_x = sx * deltaLenFloat;
                        pShadowOutRec->dir_vec_y = sy * deltaLenFloat;
                        pShadowOutRec->dir_vec_z = sz * deltaLenFloat;
                        srcPosZFloat = pThing->pos.z;
                        projPosZFloat = srcPosZFloat - (((surfNormal.x * (nodeMatrixVec.x - surfPointVec.x)) + (surfNormal.y * (nodeMatrixVec.y - surfPointVec.y)) + (surfNormal.z * (srcPosZFloat - surfPointVec.z))) / surfNormal.z);
                        pShadowOutRec->proj_pos_z_float = projPosZFloat;
                        shadowFadeFloat = (nodeMatrixVec.z - projPosZFloat) * 10.0f;
                        if (shadowFadeFloat < 0.1f) {
                            clampedFade = 0.1f;
                        } else if (shadowFadeFloat > 0.55f) {
                            clampedFade = 0.55f;
                        } else {
                            clampedFade = shadowFadeFloat;
                        }
                        fadeRange = clampedFade - 0.1f;
                        shadowFadeFloat = fadeRange * 2.22f;
                        tintByteFloat = ((1.0f - shadowFadeFloat) * 0.65f * (f32) (s32) pThing->alpha * clampedBlend * (f32) (s32) pThing->shadowAlpha) / 255.0f;
                        pShadowRec = F5_PTR(void, footIdx * 0x84 + *pRecTableBase);
                        ((Rs3dGroupMeshEntry *)pShadowRec)->render_sub_buf[0x17] = (u8) (u32) tintByteFloat;
                        pShadowOutRec->proj_pos_x = (f32) (nodeMatrixVec.x - (shadowFadeFloat * deltaDirVec.x * 0.03f));
                        pShadowOutRec->proj_pos_y = (f32) (nodeMatrixVec.y - (shadowFadeFloat * deltaDirVec.y * 0.03f));
                        if ((F5_PTR(u8, footIdx * 0x84 + *pRecTableBase)[0x57]) != 0) {
                            pScaleWord = (s32 *)*(F5_PTR_LOAD((&g_sithRender_pActiveCameraCtx), u32));
                            *F5_PTR_LOAD((&g_sithRender_pActiveCameraCtx), s32) = (s32)pRecSlot;
                            pRecSlot->next = (u32)pScaleWord;
                        }
                    }
                }
            }
        }
    }
}
/* --- member 5: shadow_surface_cast --- */


s32 shadow_surface_cast(SithThing *pEnt, f32 *pOutNormalArr, f32 *pOutVertPosArr, f32 extraDistFloat) {
    F5Vec3fPadded vec;
    s32 ret;

    if ((pEnt->inSector.sectorIndex) == 0) {
        return 0;
    }
    if ((pEnt->attachFlags) & SITH_ATTACH_SURFACE) {
        u16 *vp = link_word_tile_cell_lookup(&F5_PTR(Rs3dShadowCastTriEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[(pEnt->surfIdxU.surfIdx_s)]);
        u16 ni;
        pOutVertPosArr[0] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*vp].x * F5_INV_FX8_F;
        pOutVertPosArr[1] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*vp].y * F5_INV_FX8_F;
        pOutVertPosArr[2] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*vp].z * F5_INV_FX8_F;
        ni = F5_PTR(Rs3dShadowCastTriEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[(*(s32 *)&pEnt->surfIdxU.surfIdx_s)].n & 0x3FFF;
        pOutNormalArr[0] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[ni].x * F5_INV_FX14_F;
        pOutNormalArr[1] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(Rs3dShadowCastTriEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[(pEnt->surfIdxU.surfIdx_s)].n & 0x3FFF].y * F5_INV_FX14_F;
        pOutNormalArr[2] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(Rs3dShadowCastTriEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[(pEnt->surfIdxU.surfIdx_s)].n & 0x3FFF].z * F5_INV_FX14_F;
    } else if ((pEnt->attachFlags) & SITH_ATTACH_THINGFACE) {
        sithSurface_GetFaceVertexAndNormal((pEnt->surfIdxU.surfIdx_s), pOutVertPosArr, pOutNormalArr);
    } else {
        f32 dist = sithPhysics_GetThingHeight(pEnt) + extraDistFloat;
        Rs3dHitRec *rec;
        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = -1.0f;
        sithCollision_SearchForCollisions((pEnt->inSector.sectorIndex), 0, ((F5Vec3f *)&pEnt->pos), ((F5Vec3f *)&vec.x), dist, 0, 0x812);
        while ((rec = sithCollision_PopStack()) != 0) {
            if (rec->flags_u8 & 2) {
                u16 *vp2;
                rs3d_draw_slot_idx--;
                pOutNormalArr[0] = rec->pos.x;
                pOutNormalArr[1] = rec->pos.y;
                pOutNormalArr[2] = rec->pos.z;
                vp2 = link_word_tile_cell_lookup(F5_PTR(void, rec->vert_indices));
                pOutVertPosArr[0] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*vp2].x * F5_INV_FX8_F;
                pOutVertPosArr[1] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*vp2].y * F5_INV_FX8_F;
                pOutVertPosArr[2] = (f32)F5_PTR(Vec3s, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*vp2].z * F5_INV_FX8_F;
                goto done;
            }
            if ((rec->flags_u8 & 1) && rec->ent != pEnt && F5_PTR(SithThing, rec->ent)->finished_anim == 3 && (F5_PTR(SithThing, rec->ent)->aux90U.aux90 & 7) == 1) {
                rs3d_draw_slot_idx -= 1;
                sithSurface_GetFaceVertexAndNormal(rec->packed_key_s32, pOutVertPosArr, pOutNormalArr);
                goto done;
            }
        }
        rs3d_draw_slot_idx -= 1;
        return 0;
    }
done:
    ret = 1;
    if (fabsf(pOutNormalArr[2]) < 0.001f) {
        ret = 0;
    }
    return ret;
}
/* --- member 6: thing_shadow_update --- */


void thing_shadow_update(SithThing *pThing, Rs3dThingShadowUpdateArg *pShadowList) {
    f32 scores[16];
    F5Vec3fPadded pos;
    Rs3dShadowLinkSub *node;
    u8 flags;

    if (g_sys_bLowMemSkipFx != 0) {
        return;
    }
    if (pThing->alpha == 0 || pThing->shadowAlpha == 0) {
        return;
    }
    node = F5_PTR(Rs3dShadowLinkSub, pThing->pShadowNodes);
    flags = node->flags;
    if (flags & 3) {
        thing_shadow_quad_build(pThing, node, 1.0f, 0);
        return;
    }
    if (flags & 8) {
        Rs3dThingShadowElem *arr50 = pShadowList->lights;
        s32 count = pShadowList->count190;
        s32 j;
        for (j = 0; j < count; j++) {
            scores[j] = (arr50[j].color_r + arr50[j].color_g + arr50[j].color_b) * ((count == 1) ? 0.35f : 0.55f);
        }
        while (node != 0 && count > 0) {
            s32 best_idx = 0;
            f32 best_val = 0.0f;
            for (j = 0; j < pShadowList->count190; j++) {
                f32 v = scores[j];
                if (best_val <= v) {
                    best_idx = j;
                    best_val = v;
                }
            }
            if (!(best_val > 0.0f)) {
                break;
            }
            walk_shadow_pair_build(pThing, node, &arr50[best_idx].pos8, scores[best_idx]);
            node = node->next;
            count--;
            scores[best_idx] = -1.0f;
        }
    } else {
        f32 t = nearest_entry_pos_query(pThing, ((F5Vec3f *)&pos.x), 1.0f);
        f32 weight;
        if (t < 0.0f) {
            weight = 0.6f;
            pos.z = pThing->pos.z;
            pos.x = pThing->pos.x + 0.2f;
            pos.y = pThing->pos.y + 0.2f;
        } else {
            weight = 1.0f - t * 0.7f;
        }
        walk_shadow_pair_build(pThing, node, ((F5Vec3f *)&pos.x), weight);
    }
}
/* --- member 7: obj_group_nodes_init --- */


void obj_group_nodes_init(Rs3dShadowThingObj *obj) {
    if ((obj->render_flags & 7) == 1) {
        u16 w = F5_PTR(Rs3dShadowObjAxisSub, obj->aux_sub)->axis_w;
        switch ((u32)(w & 0x3000) >> 12) {
        case THING_SHADOW_BLOB:
            {
            u32 flg = 1;
            if (w & 0x8000) {
                flg = 2;
            }
            obj->shadow_node = (u32)group_rec_alloc_init(((s32)((WorldCtx *)world_ptr)->group_rec_base), NULL, flg);
            break;
        }
        case THING_SHADOW_JOINT_SINGLE:
            obj->shadow_node = (u32)group_rec_alloc_init(((s32)((WorldCtx *)world_ptr)->group_rec_base), obj, 4);
            break;
        case THING_SHADOW_JOINT_DUAL:
            obj->shadow_node = (u32)group_rec_alloc_init(((s32)((WorldCtx *)world_ptr)->group_rec_base), obj, 0xC);
            if (F5_PTR(Rs3dNodeBlk, obj->shadow_node) != NULL) {
                F5_PTR(Rs3dNodeBlk, obj->shadow_node)->next_blk = group_rec_alloc_init(((s32)((WorldCtx *)world_ptr)->group_rec_base), obj, 0xC);
            }
            break;
        }
    }
}
/* --- member 8: actor_type_shadow_quad_build_if --- */

void actor_type_shadow_quad_build_if(WorldCtx *worldCtx)
{
  unsigned long actorTypeByteValue;
  void *curActorPtrWord;
  if ((g_sys_bLowMemSkipFx == 0) && ((curActorPtrWord = (void *)*F5_PTR_GET(cur_actor_ptr, u32), actorTypeByteValue = ((SithThing *)curActorPtrWord)->moveStatusU.moveStatus, (((s32) actorTypeByteValue) < 0x10) != 0)))
  {
    if (((s32) actorTypeByteValue) >= 0xC)
    {
      thing_shadow_quad_build(curActorPtrWord, F5_PTR(void, worldCtx->tint_store_u32), 0.9f, 1);
    }
  }
}
