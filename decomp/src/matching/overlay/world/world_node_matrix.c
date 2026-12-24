/* MATCHING TIER-1 GROUP TU (5 fns): instance_tint_blend_update + get_node_world_matrix_via_link_chain_to_dst + dual_color_add_clamp + world_tag_record_find + world_cell_vec3_read_scaled
   union 0x41023e90..0x41024658 (1992 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): instance_tint_blend_update --- */
/* @rodata_f32 0x4f000000=kInstanceTintBlend_UintToFloatBias 0x4f000000=kRodata_instance_tint_blend_update_two31_f32 0x4f000000=kRodata_instance_tint_blend_update_two31_f32_b */


extern f32 tint_stage_scale_f;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u32 omod_ctx_ctor_sentinel_w;
extern u8 sithPuppet_animMatrixFrameSeq;
extern F5_PTR_CELL(F5_PTR_CELL(void)) g_sithRender_pActiveCameraCtx;

extern void dual_color_add_clamp();
extern void group_entry_nodes_flag8_set_clear(Rs3dInstTintSub *a0, u8 a1);
extern void puppet_advance_tracks_and_build_joint_matrices(Rs3dTintBlendInstEntry *a0, void *a1);
extern void dl_instance_set_alpha(Rs3dInstTintSub *a0, s32 a1);
extern void dl_instance_set_tint(Rs3dInstTintSub *a0, u8 *a1);

extern void matrix_scale_init(void *, f32, f32, f32);
extern void math_scalar_util_3(void *, void *, void *);
extern u32 world_ptr;

s32 instance_tint_blend_update(SithThing *pInstanceObj, Rs3dTintBlendInstEntry *pEntryObj, s32 tintValueWord) {
    u8 buf[0x40];
    u8 *p14 = pEntryObj->cur_tint_rgb;
    Rs3dInstTintSub *sub = F5_PTR(Rs3dInstTintSub, pEntryObj->tint_sub_ptr);
    u32 b;
    s32 alpha;
    u16 idx;

    dual_color_add_clamp(pEntryObj, tintValueWord, pInstanceObj, buf);
    buf[0] = (u8)((f32)p14[0] + (f32)(buf[0] - p14[0]) * tint_stage_scale_f);
    buf[1] = (u8)((f32)p14[1] + (f32)(buf[1] - p14[1]) * tint_stage_scale_f);
    b = (u32)((f32)p14[2] + (f32)(buf[2] - p14[2]) * tint_stage_scale_f);
    p14[2] = b;
    p14[0] = buf[0];
    p14[1] = buf[1];
    buf[2] = b;

    if (*F5_PTR(u16, pEntryObj->u16_ptr) & 0x2000) {
        buf[2] = 0xFF;
        buf[1] = 0xFF;
        buf[0] = 0xFF;
    }

    buf[0] = (buf[0] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_r) >> 8;
    buf[1] = (buf[1] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_g) >> 8;
    buf[2] = (buf[2] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_b) >> 8;

    if (pEntryObj->mode_code_u8 != 0) {
        u32 inv = 255 - pEntryObj->mode_code_u8;
#ifdef PC_PORT
        /* On N64 non-thing world geometry passes pInstanceObj == NULL and reads RDRAM physical 0;
         * on x86-64 it faults (line 89 below already checks pInstanceObj != 0). */
        if (pInstanceObj != NULL && pInstanceObj->type == 10) {
#else
        if (pInstanceObj->type == 10) {
#endif
            buf[1] = (buf[1] * inv) >> 8;
            buf[2] = (buf[2] * inv) >> 8;
        } else {
            buf[0] = (buf[0] * inv) >> 8;
            buf[1] = (buf[1] * inv) >> 8;
        }
    }

    if (sub == 0) {
        return 0;
    }

    idx = sub->omod_idx;
    if (pEntryObj->flags_u8 & 0x20) {
        if (!(sub->flags_u8 & 1)) {
            group_entry_nodes_flag8_set_clear(sub, 1);
            sub->flags_u8 |= 1;
        }
    } else {
        if (sub->flags_u8 & 1) {
            group_entry_nodes_flag8_set_clear(sub, 0);
            sub->flags_u8 ^= 1;
        }
    }

    if (((u32 *)omod_ctx_ctor_sentinel_w)[idx >> 5] & (1 << (idx & 0x1F))) {
        /* PERM_START */
        alpha = (pEntryObj->alpha_scale * pEntryObj->alpha_byte) / 255;
        if (alpha == 0) {
            return 0;
        }

        if (pInstanceObj != 0 && pEntryObj->anim_frame_seq != sithPuppet_animMatrixFrameSeq) {
            puppet_advance_tracks_and_build_joint_matrices(pEntryObj, ((u8 *)&pInstanceObj->orient));
        }

        if (sub->alpha_byte != alpha) {
            dl_instance_set_alpha(sub, alpha);
        }

        if (sub->tint_rgb[0] != buf[0] || sub->tint_rgb[1] != buf[1] || sub->tint_rgb[2] != buf[2]) {
            dl_instance_set_tint(sub, buf);
        }
        /* PERM_END */

        {
            F5_PTR_CELL(void) *p = F5_PTR_GET(g_sithRender_pActiveCameraCtx, F5_PTR_CELL(void));
            F5_PTR_CELL(void) *node = (F5_PTR_CELL(void) *)(u32)sub->render_node;
            void *next = F5_PTR_LOAD(p, void);
            F5_PTR_STORE(p, void, node);
            F5_PTR_STORE(node, void, next);
        }
        return 1;
    }
    return 0;
}
/* --- member 1: get_node_world_matrix_via_link_chain_to_dst --- */


void get_node_world_matrix_via_link_chain_to_dst(Rs3dLinkChainMatrixCtx *ctx, s32 vtx_idx, Rs3dMtx4x3 *dst)
{
  Rs3dLinkChainFlagsSub *sub = &ctx->link_sub;
  Rs3dMtx4x3 *chain[32];
  s32 count;
  s32 n_rem;
  s32 i;
  u8 *links_base;
  u8 *tbl;
  if ((sub->flags_u8 & 7) != 1)
  {
    goto fallback;
  }
  links_base = F5_PTR_LOAD((&ctx->link_sub), u8);
  if ((F5_PTR_CELL(Rs3dBoneTransformNode) *)(u32)sub->id_u32 == 0)
  {
    fallback:
    matrix_scale_init(dst, ctx->pos.x, ctx->pos.y, ctx->pos.z);

  }
  else
  {
    count = 0;
    tbl = links_base + 0x22;
    do
    {
      Rs3dWorldLinkIdxPair *lk = (Rs3dWorldLinkIdxPair *) (tbl + (vtx_idx * 0x16));
      chain[count] = &(F5_PTR_LOAD((u32)sub->id_u32, Rs3dBoneTransformNode))[vtx_idx].mtx;
      vtx_idx = (lk->to_dst >> 11) * 2;
      vtx_idx += (lk->vtx_idx_word >> 6) & 1;
      count++;
    }
    while (vtx_idx != 0x3F);
    n_rem = count - 2;
    for (i = 0; i < 3; i++)
    {
      dst->rows[i].x = chain[count - 1]->rows[i].x * 16.0f;
      dst->rows[i].y = chain[count - 1]->rows[i].y * 16.0f;
      dst->rows[i].z = chain[count - 1]->rows[i].z * 16.0f;
    }

    dst->rows[3].x = (chain[count - 1]->rows[3].x - ctx->pos.x) * 16.0f;
    dst->rows[3].y = (chain[count - 1]->rows[3].y - ctx->pos.y) * 16.0f;
    dst->rows[3].z = (chain[count - 1]->rows[3].z - ctx->pos.z) * 16.0f;
    for (i = n_rem; i >= 0; i--)
    {
      math_scalar_util_3(dst, chain[i], dst);
    }

    dst->rows[3].x *= 0.0625f;
    dst->rows[3].y *= 0.0625f;
    dst->rows[3].z *= 0.0625f;
    dst->rows[3].x += ctx->pos.x;
    dst->rows[3].y += ctx->pos.y;
    dst->rows[3].z += ctx->pos.z;
  }
}
/* --- member 2: dual_color_add_clamp --- */


void dual_color_add_clamp(Rs3dTintBlendInstEntry *instEntry, u8 *dualSrcColBytes, Rs3dNodeMatrixTintArg *tintColRecPtr, u8 *dstColBytes) {
    s32 r, g, b;

    if ((instEntry->flags_u8 & 7) != 1 || dualSrcColBytes == NULL) {
        return;
    }
    if (*F5_PTR(u16, instEntry->u16_ptr) & 0x800) {
        b = 0xFF;
        g = 0xFF;
        r = 0xFF;
    } else {
        r = (dualSrcColBytes[5] + dualSrcColBytes[8]) * 2;
        g = (dualSrcColBytes[6] + dualSrcColBytes[9]) * 2;
        b = (dualSrcColBytes[7] + dualSrcColBytes[0xA]) * 2;
        if (r > 0xFF) {
            r = 0xFF;
        }
        if (g > 0xFF) {
            g = 0xFF;
        }
        if (b > 0xFF) {
            b = 0xFF;
        }
        if (tintColRecPtr != NULL && (tintColRecPtr->flags & 1)) {
            u8 *c = tintColRecPtr->col;
            r += tintColRecPtr->col[0];
            g += c[1];
            b += c[2];
            if (r > 0xFF) {
                r = 0xFF;
            }
            if (g > 0xFF) {
                g = 0xFF;
            }
            if (b > 0xFF) {
                b = 0xFF;
            }
        }
    }
    dstColBytes[0] = r;
    dstColBytes[1] = g;
    dstColBytes[2] = b;
}

/* --- member 3: world_tag_record_find --- */


s32 world_tag_record_find(u32 tag_lookup)
{
  WorldCtx *w = (WorldCtx *)world_ptr;
  WorldMeshMgr *subRecPtrWord;
  s32 i;
  subRecPtrWord = F5_PTR(WorldMeshMgr, w->mesh_mgr);
  for (i = 0; i < w->mesh_idx_count; i++)
  {
    SithModelInfo *rec = (SithModelInfo *)(F5_PTR(u8, subRecPtrWord->base) + F5_PTR(u16, F5_PTR(WorldMeshMgr, w->mesh_mgr)->indices)[i]);
    if ((rec->id & 0xFFF) == tag_lookup)
    {
      return (s32) rec;
    }
  }

  return 0;
}

/* --- member 4: world_cell_vec3_read_scaled --- */
/* @rodata_f32 0x3b800000=world_cell_vec3_scaled_scale_factor */

void world_cell_vec3_read_scaled(s32 cell_idx, f32 *vec_out)
{
  WorldMeshMgr *mgr = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
  WorldCellPosQ8 *cell;
  f32 scale = F5_INV_FX8_F;

  cell = (WorldCellPosQ8 *)(F5_PTR(u8, mgr->base) + F5_PTR(u16, mgr->indices)[cell_idx]);
  vec_out[0] = (f32)cell->pos_x_q8 * F5_INV_FX8_F;
  vec_out[1] = (f32)cell->pos_y_q8 * scale;
  vec_out[2] = (f32)cell->pos_z_q8 * scale;
}
