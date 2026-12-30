/* MATCHING TIER-1 GROUP TU (3 fns): waypoint_trail_alloc + target_pos_quad_node_build + desc_block_ctx_release
   union 0x41025e10..0x4102639c (1420 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): waypoint_trail_alloc --- */


extern u8 g_sys_bLowMemSkipFx;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern void *heap_alloc(s32 size, s32 tag);
extern void mem_zero_dcache(void *ptr, s32 size);
extern f32 vec3_length(void *v);
extern s32 rand_next(void);
extern u8 *tex_inst_rec_ptr_by_entry_get(u32 wp_id);
extern void scene_mutex_lock(void);
extern void node_pending_pair_clear(void *p);
extern void record_emit_driver(void *p);
extern void scene_mutex_unlock(void);

extern F5_PTR_CELL(F5Vec3f) motion_cull_ctx_pp;
extern F5_PTR_CELL(F5_PTR_CELL(Rs3dTrailQuadOutNode)) g_sithRender_pActiveCameraCtx;
extern f32 vec3_normalize(void *v);
extern void math_scalar_util_6(void *dst, void *a, void *b);
extern s32 heap_free();
extern s32 desc_chunk_list_append();

Rs3dTrailAnimObj *waypoint_trail_alloc(u16 wp_id, f32 *pos_a, f32 *pos_b, f32 start_width, f32 end_width, u8 flag_c)
{
  Rs3dTrailAnimObj *trail;
  SithVec3Padded diff;
  Rs3dTrailAllocSub *trailAlloc;
  RenderNode *trailHandle;
  Rs3dTrailEmitterSub *sac;
  f32 scale_f;
  s32 i;
  u8 *rec;
  s32 size_i;
  WpRenderEntry *entries;
  if (g_sys_bLowMemSkipFx != 0)
  {
    return 0;
  }
  trail = (Rs3dTrailAnimObj *) heap_alloc(0xF0, 0);
  mem_zero_dcache(trail, 0xF0);
  diff.x = pos_b[0] - pos_a[0];
  diff.y = pos_b[1] - pos_a[1];
  diff.z = pos_b[2] - pos_a[2];
  trailAlloc = &trail->alloc_sub;
  trail->pos_b = (u32)pos_b;
  trail->sub18_ptr = (u32)trailAlloc;
  trail->trail_flt = start_width;
  trail->end_width = end_width;
  trail->length = vec3_length(&diff);
  trail->flicker_enable = flag_c;
  (*trailAlloc).node_ptr = (u32)((&trailAlloc->node_ptr) + 1);
  trailHandle = (RenderNode *)((Rs3dTrailAllocSub *)trailAlloc)->handle_sub_buf;
  sac = (Rs3dTrailEmitterSub *)((Rs3dTrailAllocSub *)trailAlloc)->emitter_sub_buf;
  trailAlloc->handle_sub = (u32)trailHandle;
  trailAlloc->emitter_sub = (u32)sac;
  trailAlloc->prim_count = 1;
  trailAlloc->wp_id = wp_id;
  trailHandle->dl_cmd = 0x120188;
  trailHandle->flags = 1;
  trailHandle->color.r = 0xFF;
  trailHandle->color.g = 0xFF;
  trailHandle->color.b = 0xFF;
  trailHandle->color.a = 0xFF;
  if (flag_c != 0)
  {
    trailHandle->dl_cmd = 0x9120188;
    scale_f = ((((f32) rand_next()) * 3.051e-05f) * 3.0f) + 1.0f;
  }
  else
  {
    scale_f = 1.0f;
  }
  ((union { u32 u; u32 p; } *)&trailHandle->verts)->p = (u32)trailAlloc->f24_h;
  ((union { u32 u; u32 p; } *)&trailHandle->owner)->p = (u32)trailAlloc->f20_h;
  sac->prim_type = 0x8E;
  sac->draw_flags = 0xA0C9005;
  sac->tex_id_packed = F5_PACK_MAT_ONLY(((WpRenderEntry *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries), void))[wp_id].tex_idx);
  for (i = 3; i >= 0; i--)
  {
    sac->vert_indices[i] = (s16) i;
  }

  sac->rgba[0] = 0xFF;
  sac->rgba[1] = 0xFF;
  sac->rgba[2] = 0xFF;
  sac->rgba[3] = 0xFF;
  rec = tex_inst_rec_ptr_by_entry_get(wp_id);
  sac->v3 = -0x10;
  sac->u3 = -0x10;
  sac->v2 = -0x10;
  sac->u0 = -0x10;
  size_i = (sac->u2 = (s32) ((((f32) (rec[4] << 5)) * scale_f) - 16.0f));
  sac->u1 = size_i;
  size_i = (rec[5] << 5) - 0x10;
  sac->v1 = size_i;
  sac->v0 = size_i;
  scene_mutex_lock();
  node_pending_pair_clear(trailHandle);
  record_emit_driver(trailHandle);
  scene_mutex_unlock();
  return trail;
}
/* --- member 1: target_pos_quad_node_build --- */
/* @rodata_f32 0x3e000000=kTargetPosQuad_HalfScaleEighth 0x45000000=kRodata_target_pos_quad_node_build_2048_f32 0x43800000=kRodata_target_pos_quad_node_build_256_f32 0x3f800000=kTargetPosQuad_UnityScale */


s32 target_pos_quad_node_build(SithThing *pTargetQuadObj) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    Rs3dTargetQuadBuildSub *p20 = F5_PTR(Rs3dTargetQuadBuildSub, pTargetQuadObj->aux88U.aux88p);
    u8 *p22 = (u8 *)&pTargetQuadObj->aux88U;
    SithThingOrient *p19 = &pTargetQuadObj->orient;
    Rs3dTrailQuadOutNode *out;
    s32 a4;
    s32 val;
    s32 dist;
    s32 r;
    s32 g;
    s32 b;
    F5_PTR_CELL(Rs3dTrailQuadOutNode) *head;

    out = F5_PTR(Rs3dTrailQuadOutNode, p20->out_node_ptr);
    if (p22[0x17] == 0) {
        return 0;
    }
    vecBuf0.x = F5_PTR(F5Vec3f, p20->v_x)->x - p19->dvec.x;
    vecBuf0.y = F5_PTR(F5Vec3f, p20->v_x)->y - p19->dvec.y;
    vecBuf0.z = F5_PTR(F5Vec3f, p20->v_x)->z - p19->dvec.z;
    p20->length = vec3_normalize(&vecBuf0);
    if (p20->length <= 0.0f) {
        return 0;
    }

    vecBuf2.x = p19->dvec.x - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->x;
    vecBuf2.y = p19->dvec.y - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->y;
    vecBuf2.z = p19->dvec.z - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->z;
    vec3_normalize(&vecBuf2);
    math_scalar_util_6(&vecBuf1, &vecBuf0, &vecBuf2);
    vec3_normalize(&vecBuf1);

    vecBuf1.x *= 0.125f;
    vecBuf1.y *= 0.125f;
    vecBuf1.z *= 0.125f;

    {
        f32 *m;
        out->m[0] = vecBuf1.x;
        m = out->m;
        m[3] = vecBuf1.y;
        m[6] = vecBuf1.z;
        m[1] = vecBuf2.x;
        m[4] = vecBuf2.y;
        m[7] = vecBuf2.z;
        m[2] = vecBuf0.x;
        m[5] = vecBuf0.y;
        m[8] = vecBuf0.z;
        m[9] = p19->dvec.x;
        m[10] = p19->dvec.y;
        m[11] = p19->dvec.z;
    }

    a4 = (s32)(p20->width_a * 2048.0f);
    if (a4 == 0) {
        a4 = 1;
    }
    val = (s32)(p20->width_b * 2048.0f);
    if (val == 0) {
        val = 1;
    }
    dist = (s32)(p20->length * 256.0f + 1.0f);
    out->v0_x = -val;
    out->v0_y = 0;
    out->v0_z = dist;
    out->v1_x = -a4;
    out->v1_y = 0;
    out->v1_z = 0;
    out->v2_x = a4;
    out->v2_y = 0;
    out->v2_z = 0;
    out->v3_x = val;
    out->v3_y = 0;
    out->v3_z = dist;

    {
        SithSectorRec *c = F5_PTR(SithSectorRec, pTargetQuadObj->inSector.pInSector);
        if (p20->mode_code_u8 == 0) {
        r = (c->tintRgb[0] + 0x1A) * 2;
        g = (c->tintRgb[1] + 0x1A) * 2;
        b = (c->tintRgb[2] + 0x1A) * 2;
        if (r >= 0x100) {
            r = 0xFF;
        }
        if (g >= 0x100) {
            g = 0xFF;
        }
        if (b >= 0x100) {
            b = 0xFF;
        }
        } else {
            b = 0xFF;
            g = 0xFF;
            r = 0xFF;
        }
    }
    out->r = r;
    out->g = g;
    out->b = b;
    out->a = p22[0x17];

    {
        F5_PTR_CELL(Rs3dTrailQuadOutNode) *head = F5_PTR_GET(g_sithRender_pActiveCameraCtx, F5_PTR_CELL(Rs3dTrailQuadOutNode));
        Rs3dTrailQuadOutNode *prev = F5_PTR_LOAD(head, Rs3dTrailQuadOutNode);
        F5_PTR_STORE(head, Rs3dTrailQuadOutNode, out);
        out->next = (u32)prev;
    }
    return 1;
}
/* --- member 2: desc_block_ctx_release --- */

void desc_block_ctx_release(Rs3dTrailAnimObj *ctx)
{
  if (ctx != NULL) {
    desc_chunk_list_append(ctx->sub18_ptr + 0x40);
    heap_free(ctx->sub18_ptr);
    ctx->sub18_ptr = 0;
    heap_free(ctx);
  }
}
