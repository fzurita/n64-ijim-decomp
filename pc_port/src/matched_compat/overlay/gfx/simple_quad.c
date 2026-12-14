/* MATCHING TIER-1 GROUP TU (3 fns): waypoint_trail_alloc + target_pos_quad_node_build + desc_block_ctx_release
   union 0x41025e10..0x4102639c (1420 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): waypoint_trail_alloc --- */
/* match_v105: prof=gcc295_fpfix_o2_r4k_cop1_gas0 */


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
extern F5_PTR_CELL(F5_PTR_CELL(Rs3dLoTrailQuadOutNode)) g_sithRender_pActiveCameraCtx;
extern f32 vec3_normalize(void *v);
extern void math_scalar_util_6(void *dst, void *a, void *b);
extern s32 heap_free();
extern s32 desc_chunk_list_append();

Rs3dLoTrailAnimObj *waypoint_trail_alloc(u16 wp_id, f32 *pos_a, f32 *pos_b, f32 field_1, f32 field_2, u8 flag_c)
{
  Rs3dLoTrailAnimObj *trail;
  SithVec3Padded diff;
  Rs3dLoTrailAllocSub *s18;
  Rs3dLoTrailHandleSub *s58;
  Rs3dLoTrailEmitterSub *sac;
  f32 scale_f;
  s32 i;
  u8 *rec;
  s32 size_i;
  WpRenderEntry *entries;
  if (g_sys_bLowMemSkipFx != 0)
  {
    return 0;
  }
  trail = (Rs3dLoTrailAnimObj *) heap_alloc(0xF0, 0);
  mem_zero_dcache(trail, 0xF0);
  diff.x = pos_b[0] - pos_a[0];
  diff.y = pos_b[1] - pos_a[1];
  diff.z = pos_b[2] - pos_a[2];
  s18 = &trail->alloc_sub;
  trail->pos_b = (u32)pos_b;
  trail->sub18_ptr = (u32)s18;
  trail->trail_flt = field_1;
  trail->end_width = field_2;
  trail->length = vec3_length(&diff);
  trail->flicker_enable = flag_c;
  (*s18).node_ptr = (u32)((&s18->node_ptr) + 1);
  s58 = (Rs3dLoTrailHandleSub *)((Rs3dLoTrailAllocSub *)s18)->handle_sub_buf;
  sac = (Rs3dLoTrailEmitterSub *)((Rs3dLoTrailAllocSub *)s18)->emitter_sub_buf;
  s18->handle_sub = (u32)s58;
  s18->emitter_sub = (u32)sac;
  s18->prim_count = 1;
  s18->wp_id = wp_id;
  s58->flags = 0x120188;
  s58->prim_count = 1;
  s58->color_rgba[0] = 0xFF;
  s58->color_rgba[1] = 0xFF;
  s58->color_rgba[2] = 0xFF;
  s58->color_rgba[3] = 0xFF;
  if (flag_c != 0)
  {
    s58->flags = 0x9120188;
    scale_f = ((((f32) rand_next()) * 3.051e-05f) * 3.0f) + 1.0f;
  }
  else
  {
    scale_f = 1.0f;
  }
  s58->f24_u.f24_h = (u32)s18->f24_h;
  s58->f20_u.f20_h = (u32)s18->f20_h;
  sac->prim_type = 0x8E;
  sac->draw_flags = 0xA0C9005;
  sac->tex_id_packed = (u32) ((WpRenderEntry *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries), void))[wp_id].tex_idx; /* [pc_port H15] LE bytes == retail BE bytes (tex<<16 BE-placed); <<16 LE sampled texmat_table[0] */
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
  node_pending_pair_clear(s58);
  record_emit_driver(s58);
  scene_mutex_unlock();
  return trail;
}
/* --- member 1: target_pos_quad_node_build --- */
/* @rodata_f32 0x3e000000=kTargetPosQuad_HalfScaleEighth 0x45000000=kRodata_target_pos_quad_node_build_2048_f32 0x43800000=kRodata_target_pos_quad_node_build_256_f32 0x3f800000=kTargetPosQuad_UnityScale */


s32 target_pos_quad_node_build(Rs3dLoTrailTargetQuadArg *pTargetQuadObj) {
    SithVec3Padded v10;
    SithVec3Padded v50;
    SithVec3Padded v90;
    Rs3dLoTargetQuadBuildSub *p20 = F5_PTR(Rs3dLoTargetQuadBuildSub, pTargetQuadObj->quad_mode_sub.build_sub_ptr);
    Rs3dLoTargetQuadModeSub *p22 = &pTargetQuadObj->quad_mode_sub;
    Rs3dQuadPosView *p19 = &pTargetQuadObj->start_pos;
    Rs3dLoTrailQuadOutNode *out;
    s32 a4;
    s32 a3;
    s32 a2;
    s32 r;
    s32 g;
    s32 b;
    F5_PTR_CELL(Rs3dLoTrailQuadOutNode) *head;

    out = F5_PTR(Rs3dLoTrailQuadOutNode, p20->out_node_ptr);
    if (p22->mode_code_u8 == 0) {
        return 0;
    }
    v10.x = F5_PTR(F5Vec3f, p20->v_x)->x - p19->v_x;
    v10.y = F5_PTR(F5Vec3f, p20->v_x)->y - p19->v_y;
    v10.z = F5_PTR(F5Vec3f, p20->v_x)->z - p19->v_z;
    p20->length = vec3_normalize(&v10);
    if (p20->length <= 0.0f) {
        return 0;
    }

    v90.x = p19->v_x - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->x;
    v90.y = p19->v_y - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->y;
    v90.z = p19->v_z - F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->z;
    vec3_normalize(&v90);
    math_scalar_util_6(&v50, &v10, &v90);
    vec3_normalize(&v50);

    v50.x *= 0.125f;
    v50.y *= 0.125f;
    v50.z *= 0.125f;

    {
        f32 *m;
        out->m[0] = v50.x;
        m = out->m;
        m[3] = v50.y;
        m[6] = v50.z;
        m[1] = v90.x;
        m[4] = v90.y;
        m[7] = v90.z;
        m[2] = v10.x;
        m[5] = v10.y;
        m[8] = v10.z;
        m[9] = p19->v_x;
        m[10] = p19->v_y;
        m[11] = p19->v_z;
    }

    a4 = (s32)(p20->width_a * 2048.0f);
    if (a4 == 0) {
        a4 = 1;
    }
    a3 = (s32)(p20->width_b * 2048.0f);
    if (a3 == 0) {
        a3 = 1;
    }
    a2 = (s32)(p20->length * 256.0f + 1.0f);
    out->v0_x = -a3;
    out->v0_y = 0;
    out->v0_z = a2;
    out->v1_x = -a4;
    out->v1_y = 0;
    out->v1_z = 0;
    out->v2_x = a4;
    out->v2_y = 0;
    out->v2_z = 0;
    out->v3_x = a3;
    out->v3_y = 0;
    out->v3_z = a2;

    {
        RgbTailRecord *c = F5_PTR(RgbTailRecord, pTargetQuadObj->rgb_tail_rec8_ptr);
        if (p20->mode_code_u8 == 0) {
        r = (c->r + 0x1A) * 2;
        g = (c->g + 0x1A) * 2;
        b = (c->b + 0x1A) * 2;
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
    out->a = p22->mode_code_u8;

    {
        F5_PTR_CELL(Rs3dLoTrailQuadOutNode) *head = F5_PTR_GET(g_sithRender_pActiveCameraCtx, F5_PTR_CELL(Rs3dLoTrailQuadOutNode));
        Rs3dLoTrailQuadOutNode *prev = F5_PTR_LOAD(head, Rs3dLoTrailQuadOutNode);
        F5_PTR_STORE(head, Rs3dLoTrailQuadOutNode, out);
        out->next = (u32)prev;
    }
    return 1;
}
/* --- member 2: desc_block_ctx_release --- */

void desc_block_ctx_release(SimpleQuadCtx *ctx)
{
  if (ctx != NULL) {
    desc_chunk_list_append(ctx->block_ptr + 0x40);
    heap_free(ctx->block_ptr);
    ctx->block_ptr = 0;
    heap_free(ctx);
  }
}
