/* MATCHING TIER-1 GROUP TU (11 fns): scene_bundle_build + record_grid_emit_dispatch + page_grid_transition_update + link_thresh_status_sweep + geom_splice_curve_blend + page_grid_curve_transition_insert + tier0_slot_pump + scene_bundle_grad_quad_create + projection_zoom_interp_step + hob_submesh_caller_d + present_kick_record_copy
   union 0x410aa2a0..0x410acd08 (10856 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"
#include "types.h"

/* --- member 0 (head): scene_bundle_build --- */


extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache(void *, s32);
extern s32 get_string_length();
extern s32 sprintf(char *, const char *, ...);
extern s32 tex_desc_relay();
extern void node_pending_pair_clear();
extern f32 matrix_identity_init();
extern void record_grid_emit_dispatch(SceneBundle *node, u32 src_a, u32 src_b, u8 do_b);
extern void record_emit_driver(RenderNode *);

extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(F5Mtx4x4Buf *m, f32 angle);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void rot_matrix_angle_fill_b(F5Mtx4x4Buf *m, f32 angle);
extern void mtx34_xform_point();
extern f32 page_grid_transition_table[4][9];
extern f32 page_grid_transition_table_first[4][9];
extern void matrix_scale_init(s32, f32, f32, f32);
extern f32 link_thresh_status_sweep_table[][9];
extern f32 math_ease_in_out_quad(f32);
extern u32 inst_entry_ptrs;
extern u32 dl_timg_texture_load_commands_emit(u32 dl, InstRec *rec, s32 mip, u32 start_lv, u8 load_pal, u16 *tmem, s32 *tex_off_p, s32 pal_addr, u32 *dl_end);
extern SceneBundleGradTableEntry g_scene_bundle_grad_quad_table[];
extern void mem_fill_byte_fast(void *, s32, s32);
extern F5_RET_ABI(s32, u16) tex_desc_load_register(void *, s32, s32);
extern s16 canvas_height_px;
extern SceneBundleZoomOffsetEntry g_scene_bundle_zoom_offset_table[];
extern f32 __cosf(f32);
extern f32 math_sin(f32);
extern f32 math_atan2_cw(f32, f32);
extern void rot_matrix_angle_scaled_call(void *, f32);
extern f32 time_accum_f;
extern GfxMatrixListNode *hob_submesh_name_lookup(s32 arg0, char *arg1, F5_PTR_CELL(Rs3dTransformTreeNodeExt) *arg2);
extern s32 string_compare_strlen_bound(const void *arg0, const void *arg1);
extern s32 c_memcpy();

SceneBundle *scene_bundle_build(s32 pBundleNameStr, s32 gridArgWord, u16 totalWidthWord, u16 totalHeightWord, u16 cellWidthWord, u16 cellHeightWord, u8 emitRecordFlagByte, s32 nodeFlagsWord) {
    s32 i;
    s32 k;
    s32 idx;
    s32 j;
    s32 x;
    s32 y;
    SceneBundle *bundle;
    SithWpNorm *vtx;
    BundleQuad *q;
    TexDesc texDescCfg;
    TexNameRecCanon texNameBuf;
    BundleQuad *aQuadPtrs[16];

    bundle = (SceneBundle *)heap_alloc(0x33F8U, 0U);
    mem_zero_dcache(bundle, 0x33F8);
    bundle->cell_w = cellWidthWord;
    bundle->cell_h = cellHeightWord;
    bundle->grid_cols = (s16)((u32)totalWidthWord / cellWidthWord);
    bundle->grid_rows = (s16)((u32)totalHeightWord / cellHeightWord);
    mem_zero_dcache(&texDescCfg, 0x38);
    mem_zero_dcache(&texNameBuf, 0x14);
    k = 0;
    if (bundle->grid_cols * bundle->grid_rows > 0) {
        do {
            texDescCfg.tile_w = bundle->cell_w;
            texDescCfg.tile_h = bundle->cell_h;
            texDescCfg.name_ptr = (u32)texNameBuf.name;
            texDescCfg.flags = 2;
            F5_PTR_STORE(&texDescCfg.pixels, void, bundle);
            texDescCfg.mip_count = 1;
            sprintf(texNameBuf.name, "m%03ld%s", k, F5_PTR(char, pBundleNameStr) + (get_string_length(F5_PTR(void, pBundleNameStr)) - 2));
            bundle->tex_ids_a[k] = tex_desc_relay(&texNameBuf, &texDescCfg);
            texDescCfg.tile_w = (u16)((s16)bundle->cell_w >> 1);
            texDescCfg.name_ptr = (u32)texNameBuf.name;
            texDescCfg.flags = 2;
            F5_PTR_STORE(&texDescCfg.pixels, void, bundle);
            texDescCfg.tile_h = (u16)((s16)bundle->cell_h >> 1);
            sprintf(texNameBuf.name, "b%03ld", k);
            bundle->tex_ids_b[k] = tex_desc_relay(&texNameBuf, &texDescCfg);
            k++;
        } while (k < bundle->grid_cols * bundle->grid_rows);
    }

    vtx = bundle->verts_ptr;
    {
        s32 y_off = -((bundle->grid_rows + 1) / 2);
        for (y = 0; y < bundle->grid_rows + 1; y++) {
            s32 x_off = -((bundle->grid_cols + 1) / 2);
            for (x = 0; x < bundle->grid_cols + 1; x++) {
                f32 fx = 2.0f * (f32)x_off * 256.0f;
                x_off++;
                vtx->y = (s16)(s32)(((f32)y_off + 0.5f) * 256.0f);
                vtx->z = 0;
                vtx->x = (s16)(s32)fx;
                vtx++;
            }
            y_off++;
        }
    }

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 9; i++) {
            BundlePtrSlot *slot = &bundle->ptr_slots[j][i];
            MeshBatchPoolHdr *hdr = &bundle->batch_hdrs[j][i];
            RenderNode *node = &bundle->render_nodes[j][i];
            BundleMtxNode *mtx = &bundle->mtx_nodes[j][i];
            if (j == 0) {
                hdr->items = (F5Ptr32)(u32)bundle->quad_ptrs_a[i];
            } else {
                hdr->items = (F5Ptr32)(u32)bundle->quad_ptrs_b[i];
            }
            hdr->count = (bundle->grid_cols * bundle->grid_rows) / 9;
            node_pending_pair_clear(node);
            node->dl_cmd = nodeFlagsWord | 0x04360180;
            node->flags = 1;
            node->owner = (u32)hdr;
            node->verts = (u32)bundle->verts_ptr;
            node->color.r = 0xFF;
            node->color.g = 0xFF;
            node->color.b = 0xFF;
            node->color.a = 0xFF;
            matrix_identity_init(&mtx->identity_mat);
            mtx->node_ptr_u32 = (u32)(node);
            F5_PTR_STORE(&slot->mtx_ptr_u32, void, mtx);
        }
    }

    for (i = 0; i < 9; i++) {
        aQuadPtrs[i] = bundle->quad_ptrs_a[i];
    }
    for (y = 0; y < bundle->grid_rows; y++) {
        for (x = 0; x < bundle->grid_cols; x++) {
            idx = (x / 4) + ((y / 3) * 3);
            q = aQuadPtrs[idx];
            q->dl_len_words = 0xC;
            q->cmd_word = 0x0A0C9005;
            q->tex_idx_word = F5_PACK_MAT_ONLY((u16)bundle->tex_ids_a[x + (y * bundle->grid_cols)]);
            q->uv0_s = 0;
            q->uv0_t = 0;
            q->uv1_s = 0;
            q->uv1_t = 0x1000;
            q->uv2_s = 0x1000;
            q->uv2_t = 0x1000;
            q->uv3_s = 0x1000;
            q->uv3_t = 0;
            q->color_r = 0xFF;
            aQuadPtrs[idx]->color_g = 0xFF;
            aQuadPtrs[idx]->color_b = 0xFF;
            aQuadPtrs[idx]->color_a = 0xFF;
            aQuadPtrs[idx]->vtx_idx_0 = (s16)(((bundle->grid_cols + 1) * y) + x);
            aQuadPtrs[idx]->vtx_idx_1 = (s16)(((bundle->grid_cols + 1) * (y + 1)) + x);
            aQuadPtrs[idx]->vtx_idx_2 = (s16)(((bundle->grid_cols + 1) * (y + 1)) + x + 1);
            aQuadPtrs[idx]->vtx_idx_3 = (s16)(((bundle->grid_cols + 1) * y) + x + 1);
            aQuadPtrs[idx]++;
        }
    }

    for (i = 0; i < 9; i++) {
        aQuadPtrs[i] = bundle->quad_ptrs_b[i];
    }
    for (y = 0; y < bundle->grid_rows; y++) {
        for (x = 0; x < bundle->grid_cols; x++) {
            idx = (x / 4) + ((y / 3) * 3);
            q = aQuadPtrs[idx];
            q->dl_len_words = 0xC;
            q->cmd_word = 0x0A0C9005;
            q->tex_idx_word = F5_PACK_MAT_ONLY((u16)bundle->tex_ids_b[x + (y * bundle->grid_cols)]);
            q->uv0_s = 0;
            q->uv0_t = 0;
            q->uv1_s = 0x1000;
            q->uv1_t = 0;
            q->uv2_s = 0x1000;
            q->uv2_t = 0x1000;
            q->uv3_s = 0;
            q->uv3_t = 0x1000;
            q->color_r = 0xFF;
            aQuadPtrs[idx]->color_g = 0xFF;
            aQuadPtrs[idx]->color_b = 0xFF;
            aQuadPtrs[idx]->color_a = 0xFF;
            aQuadPtrs[idx]->vtx_idx_0 = (s16)(((bundle->grid_cols + 1) * y) + x);
            aQuadPtrs[idx]->vtx_idx_1 = (s16)(((bundle->grid_cols + 1) * y) + x + 1);
            aQuadPtrs[idx]->vtx_idx_2 = (s16)(((bundle->grid_cols + 1) * (y + 1)) + x + 1);
            aQuadPtrs[idx]->vtx_idx_3 = (s16)(((bundle->grid_cols + 1) * (y + 1)) + x);
            aQuadPtrs[idx]++;
        }
    }

    if (emitRecordFlagByte != 0) {
        record_grid_emit_dispatch(bundle, pBundleNameStr, gridArgWord, 1U);
    }

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 9; i++) {
            record_emit_driver(&bundle->render_nodes[j][i]);
        }
    }

    return bundle;
}
/* --- member 1: record_grid_emit_dispatch --- */
/* MATCHING TIER-1 C FUNCTION: record_grid_emit_dispatch @ 0x410aaa78 (580 B, profile=gcc295_o2_r4k) */


void record_grid_emit_dispatch(SceneBundle *node, u32 src_a, u32 src_b, u8 do_b)
{
  JpegOpenCfg cfg;
  u32 info_buf;
  u32 ctx;
  s32 row;
  s32 col;
  mem_zero_dcache(&cfg, 0x20);
  cfg.color_fmt = 2;
  cfg.flags_byte = 0;
  cfg.mode = 0x10;
  cfg.w = F5_U16_LO8(&node->cell_w);
  cfg.h = F5_U16_LO8(&node->cell_h);
  ctx = jpeg_open(src_a, &cfg, (u8 *)&info_buf);
  for (row = 0; row < node->grid_rows; row++)
  {
    for (col = 0; col < node->grid_cols; col++)
    {
      u16 cell;
      u32 basis;
      u32 off;
      u8 *tbl;
      cell = (u16)node->tex_ids_a[col + (row * node->grid_cols)];
      basis = (u32) texmat_table;
      basis = ((TexMatEntry *) basis)[cell].mat_id;
      off = (basis << 2) + basis;
      off <<= 3;
      tbl = (u8 *) inst_rec_tbl;
      off = (u32) tbl - -off;
      jpeg_decode_tile(ctx, ((u8 *)((InstRec *) off)->tex_off), 1U);
    }

  }

  jpeg_destroy_context(ctx);
  if (do_b != 0)
  {
    cfg.w = node->cell_w >> 1;
    cfg.h = node->cell_h >> 1;
    ctx = jpeg_open(src_b, &cfg, (u8 *)&info_buf);
    for (row = 0; row < node->grid_rows; row++)
    {
      for (col = 0; col < node->grid_cols; col++)
      {
      u16 cell;
      u32 basis;
      u32 off;
      u8 *tbl;
      cell = (u16)node->tex_ids_b[col + (row * node->grid_cols)];
      basis = (u32) texmat_table;
      basis = ((TexMatEntry *) basis)[cell].mat_id;
      off = (basis << 2) + basis;
      off <<= 3;
      tbl = (u8 *) inst_rec_tbl;
      off = (u32) tbl - -off;
      jpeg_decode_tile(ctx, ((u8 *)((InstRec *) off)->tex_off), 1U);
      }

    }

    jpeg_destroy_context(ctx);
  }
}
/* --- member 2: page_grid_transition_update --- */


void page_grid_transition_update(SceneBundle *pPage, CanvasCtx *pDrawList, f32 blendFloat, u32 modeCode) {
    SithVec3Padded v;
    F5Mtx4x4Buf m;
    f32 blend;
    f32 inv_blend;
    f32 thresh;
    f32 rot_t;
    SithWpNorm *vert;
    s32 y;
    s32 x;
    s32 i;
    f32 inv_pi;

    if (modeCode == 2 || modeCode == 3) {
        f32 t = blendFloat * 2.0f;
        blend = (t > 1.0f) ? 1.0f : t;
        thresh = 0.5f;
        rot_t = (blendFloat - 0.5f) * 2.0f;
    } else {
        f32 t = blendFloat * 1.54f;
        blend = (t > 1.0f) ? 1.0f : t;
        thresh = 0.65f;
        rot_t = (blendFloat - 0.65f) * 2.86f;
    }

    vert = &pPage->verts_ptr[130];
    inv_blend = 1.0f - blend;
    inv_pi = F5_INV_PI_F;
    for (y = 0; y < pPage->grid_rows + 1; y++) {
        for (x = 0; x < pPage->grid_cols + 1; x++) {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -inv_pi;
            switch (modeCode) {
            case PAGE_FLIP_RIGHT:
                rot_matrix_angle_fill_b(&m, ((f32)x / (f32)pPage->grid_cols) * 180.0f);
                mtx34_xform_point(&m, &v, &v);
                v.x = (v.x * 2.0f + 1.0f) * (f32)((pPage->grid_cols + 1) / 2);
                v.y = (f32)(y - (pPage->grid_rows + 1) / 2);
                v.z = (v.z - inv_pi) * 9.5f;
                break;
            case PAGE_FLIP_LEFT:
                rot_matrix_angle_fill_b(&m, ((f32)x / (f32)pPage->grid_cols) * -180.0f);
                mtx34_xform_point(&m, &v, &v);
                v.x = (v.x * 2.0f - 1.0f) * (f32)((pPage->grid_cols + 1) / 2);
                v.y = (f32)(y - (pPage->grid_rows + 1) / 2);
                v.z = (-v.z - inv_pi) * 9.5f;
                break;
            case PAGE_FLIP_UP:
                sincos_rotate_buffer_apply(&m, ((f32)y / (f32)pPage->grid_rows) * 180.0f);
                mtx34_xform_point(&m, &v, &v);
                v.x = (f32)(x - (pPage->grid_cols + 1) / 2);
                v.y = (v.y * 2.0f - 1.0f) * (f32)((pPage->grid_rows + 1) / 2);
                v.z = (-v.z - inv_pi) * 9.5f;
                break;
            case PAGE_FLIP_DOWN:
                sincos_rotate_buffer_apply(&m, ((f32)y / (f32)pPage->grid_rows) * -180.0f);
                mtx34_xform_point(&m, &v, &v);
                v.x = (f32)(x - (pPage->grid_cols + 1) / 2);
                v.y = (v.y * 2.0f + 1.0f) * (f32)((pPage->grid_rows + 1) / 2) - 1.0f;
                v.z = (v.z - inv_pi) * 9.5f;
                break;
            }
            v.x = v.x * blend + (f32)(x - (pPage->grid_cols + 1) / 2) * inv_blend;
            v.y = v.y * blend + (f32)(y - (pPage->grid_rows + 1) / 2) * inv_blend;
            v.z = v.z * blend;
            vert->x = (s16)(v.x * 2.0f * 256.0f);
            vert->y = (s16)((v.y + 0.5f) * 256.0f);
            vert->z = (s16)(v.z * 256.0f);
            vert++;
        }
    }

    for (i = 0; i < 9; i++) {
        F5Mtx3x4 *mp = &pPage->mtx_nodes[0][i].identity_mat;
        matrix_identity_init(mp);
        if (blendFloat >= thresh) {
            switch (modeCode) {
            case PAGE_FLIP_RIGHT:
                vec3_add_inplace(mp, -12.0f, 0.0f, 0.0f);
                rot_matrix_angle_neg_call(mp, -rot_t * 55.0f);
                vec3_add_inplace(mp, 12.0f, 0.0f, 0.0f);
                break;
            case PAGE_FLIP_LEFT:
                vec3_add_inplace(mp, 12.0f, 0.0f, 0.0f);
                rot_matrix_angle_neg_call(mp, rot_t * 55.0f);
                vec3_add_inplace(mp, -12.0f, 0.0f, 0.0f);
                break;
            case PAGE_FLIP_UP:
                vec3_add_inplace(mp, 0.0f, 10.0f, 0.0f);
                sincos_rotate_buffer_scaled(mp, -rot_t * 55.0f);
                vec3_add_inplace(mp, 0.0f, -10.0f, 0.0f);
                break;
            case PAGE_FLIP_DOWN:
                vec3_add_inplace(mp, 0.0f, -10.0f, 0.0f);
                sincos_rotate_buffer_scaled(mp, rot_t * 55.0f);
                vec3_add_inplace(mp, 0.0f, 10.0f, 0.0f);
                break;
            }
        }
        matrix_scale_mul(mp, 1.06f, 1.99f, 1.0f);
        vec3_add_inplace(mp, 0.0f, 0.0f, 21.625f);
        pPage->mtx_nodes[1][i].identity_mat = *mp;
    }

    for (i = 0; i < 9; i++) {
        if (page_grid_transition_table[modeCode][i] < blendFloat) {
            pPage->ptr_slots[1][i].next = (s32)F5_PTR(BundlePtrSlot, pDrawList->light_list);
            pDrawList->light_list = (s32)(&pPage->ptr_slots[1][i]);
        }
    }

    for (i = 0; i < 9; i++) {
        if (blendFloat < page_grid_transition_table_first[modeCode][i]) {
            pPage->ptr_slots[0][i].next = (s32)F5_PTR(BundlePtrSlot, pDrawList->light_list);
            pDrawList->light_list = (s32)(&pPage->ptr_slots[0][i]);
        }
    }
}

/* --- member 3: link_thresh_status_sweep --- */


void link_thresh_status_sweep(SceneBundle *linkCtx, s32 linkEntryBasePtrWord, s32 threshLinkPtrWord, f32 threshFloat, s32 statusByte, s32 threshRowIdx)
{
    s32 i;
    u8 *flags_p;
    u8 *col_p;

    if (threshFloat < 1.0f) {
        page_grid_transition_update(linkCtx, F5_PTR(void, threshLinkPtrWord), threshFloat, threshRowIdx);
    }

    flags_p = (u8 *)&linkCtx->render_nodes[0][0].flags;
    col_p = (u8 *)&linkCtx->render_nodes[0][0].color;
    for (i = 0; i < 9; i++) {
        if (link_thresh_status_sweep_table[threshRowIdx][i] < threshFloat) {
            s32 fE4 = linkEntryBasePtrWord + 0xE4 + i * 0x34;
            matrix_scale_init(fE4, 1.06f, 1.99f, 1.0f);
            vec3_add_inplace(((u32)fE4), 0.0f, 0.0f, 21.625f);
            *F5_PTR(s32, linkEntryBasePtrWord + 8 + i * 0xC) = *F5_PTR(s32, threshLinkPtrWord + 4);
            *F5_PTR(s32, threshLinkPtrWord + 4) = linkEntryBasePtrWord + 8 + i * 0xC;
        }
        col_p[i * sizeof(RenderNode) + 0] = (u8)statusByte;
        col_p[i * sizeof(RenderNode) + 1] = (u8)statusByte;
        col_p[i * sizeof(RenderNode) + 2] = (u8)statusByte;
        col_p[i * sizeof(RenderNode) + 3] = 0xFF;
        *(u32 *)(flags_p + i * sizeof(RenderNode)) |= 1;
    }
}

/* --- member 4: geom_splice_curve_blend --- */
/* MATCHING TIER-1 C FUNCTION: geom_splice_curve_blend (profile=gcc2951_w32_o2_r4k_asn64_gas1) */
void geom_splice_curve_blend(SceneBundle *pGeom, CanvasCtx *pList, f32 blendT, f32 alphaNorm, s32 bOpaqueMode)
{
  f32 easeArr[16];
  s32 i;
  s32 j;
  f32 alpha_f;
  f32 p4;
  f32 n4;
  f32 y;
  f32 ny;
  if (blendT > 0.4f) {
      easeArr[0] = 1.0f;
  } else {
      easeArr[0] = blendT * 2.5f;
  }
  if (blendT < 0.2f) {
      easeArr[1] = 0.0f;
  } else if (blendT > 0.6f) {
      easeArr[1] = 1.0f;
  } else {
      easeArr[1] = (blendT - 0.2f) * 2.5f;
  }
  if (blendT < 0.5f) {
      easeArr[2] = 0.0f;
  } else if (blendT > 0.9f) {
      easeArr[2] = 1.0f;
  } else {
      easeArr[2] = (blendT - 0.5f) * 2.5f;
  }
  if (blendT < 0.6f) {
      easeArr[3] = 0.0f;
  } else {
      easeArr[3] = (blendT - 0.6f) * 2.5f;
  }
  for (i = 0; i < 4; i++)
  {
    easeArr[i] = math_ease_in_out_quad(easeArr[i]);
  }

  p4 = 4.0f;
  y = 1.5f;
  cast_walk_rec_init_triple(&pGeom->mtx_nodes[0][0].identity_mat, p4, y, 0.0f);
  cast_walk_rec_init_triple(&pGeom->mtx_nodes[0][1].identity_mat, 0.0f, y, 0.0f);
  n4 = -p4;
  cast_walk_rec_init_triple(&pGeom->mtx_nodes[0][2].identity_mat, n4, y, 0.0f);
  cast_walk_rec_init_triple(&pGeom->mtx_nodes[0][3].identity_mat, p4, 0.0f, 0.0f);
  matrix_identity_init(&pGeom->mtx_nodes[0][4].identity_mat);
  cast_walk_rec_init_triple(&pGeom->mtx_nodes[0][5].identity_mat, n4, 0.0f, 0.0f);
  ny = -y;
  cast_walk_rec_init_triple(&pGeom->mtx_nodes[0][6].identity_mat, p4, ny, 0.0f);
  cast_walk_rec_init_triple(&pGeom->mtx_nodes[0][7].identity_mat, 0.0f, ny, 0.0f);
  cast_walk_rec_init_triple(&pGeom->mtx_nodes[0][8].identity_mat, n4, ny, 0.0f);
  rot_matrix_angle_neg_call(&pGeom->mtx_nodes[0][0].identity_mat, (-easeArr[0]) * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->mtx_nodes[0][3].identity_mat, (-easeArr[0]) * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->mtx_nodes[0][6].identity_mat, (-easeArr[0]) * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->mtx_nodes[0][2].identity_mat, easeArr[1] * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->mtx_nodes[0][5].identity_mat, easeArr[1] * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->mtx_nodes[0][8].identity_mat, easeArr[1] * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->mtx_nodes[0][0].identity_mat, easeArr[2] * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->mtx_nodes[0][1].identity_mat, easeArr[2] * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->mtx_nodes[0][2].identity_mat, easeArr[2] * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->mtx_nodes[0][6].identity_mat, (-easeArr[3]) * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->mtx_nodes[0][7].identity_mat, (-easeArr[3]) * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->mtx_nodes[0][8].identity_mat, (-easeArr[3]) * 180.0f);
  vec3_add_inplace(&pGeom->mtx_nodes[0][0].identity_mat, n4, ny, 0.0f);
  vec3_add_inplace(&pGeom->mtx_nodes[0][1].identity_mat, 0.0f, ny, 0.0f);
  vec3_add_inplace(&pGeom->mtx_nodes[0][2].identity_mat, p4, ny, 0.0f);
  vec3_add_inplace(&pGeom->mtx_nodes[0][3].identity_mat, n4, 0.0f, 0.0f);
  vec3_add_inplace(&pGeom->mtx_nodes[0][5].identity_mat, p4, 0.0f, 0.0f);
  vec3_add_inplace(&pGeom->mtx_nodes[0][6].identity_mat, n4, y, 0.0f);
  vec3_add_inplace(&pGeom->mtx_nodes[0][7].identity_mat, 0.0f, y, 0.0f);
  vec3_add_inplace(&pGeom->mtx_nodes[0][8].identity_mat, p4, y, 0.0f);
  for (i = 0; i < 9; i++)
  {
    matrix_scale_mul(&pGeom->mtx_nodes[0][i].identity_mat, 1.06f, 1.99f, 1.0f);
    vec3_add_inplace(&pGeom->mtx_nodes[0][i].identity_mat, 0.0f, 0.0f, 21.625f);
    pGeom->mtx_nodes[1][i].identity_mat = pGeom->mtx_nodes[0][i].identity_mat;
  }

  if (blendT > 0.75f)
  {
    *(F5Ptr32 *)&pGeom->ptr_slots[1][7].next = *(F5Ptr32 *)&pList->light_list;
    *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[1][7];
  }
  if (blendT > 0.5f)
  {
    *(F5Ptr32 *)&pGeom->ptr_slots[1][1].next = *(F5Ptr32 *)&pList->light_list;
    *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[1][1];
  }
  if (blendT > 0.25f)
  {
    *(F5Ptr32 *)&pGeom->ptr_slots[1][2].next = *(F5Ptr32 *)&pList->light_list;
    *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[1][2];
    *(F5Ptr32 *)&pGeom->ptr_slots[1][5].next = *(F5Ptr32 *)&pList->light_list;
    *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[1][5];
    *(F5Ptr32 *)&pGeom->ptr_slots[1][8].next = *(F5Ptr32 *)&pList->light_list;
    *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[1][8];
  }
  if (blendT < 0.5f)
  {
    if (blendT != 0.0f)
    {
      *(F5Ptr32 *)&pGeom->ptr_slots[1][0].next = *(F5Ptr32 *)&pList->light_list;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[1][0];
      *(F5Ptr32 *)&pGeom->ptr_slots[1][3].next = *(F5Ptr32 *)&pList->light_list;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[1][3];
      *(F5Ptr32 *)&pGeom->ptr_slots[1][6].next = *(F5Ptr32 *)&pList->light_list;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[1][6];
    }
    if (blendT < 0.35f)
    {
      *(F5Ptr32 *)&pGeom->ptr_slots[0][0].next = *(F5Ptr32 *)&pList->light_list;
      j++;
      j--;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][0];
      *(F5Ptr32 *)&pGeom->ptr_slots[0][3].next = *(F5Ptr32 *)&pList->light_list;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][3];
      *(F5Ptr32 *)&pGeom->ptr_slots[0][6].next = *(F5Ptr32 *)&pList->light_list;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][6];
      *(F5Ptr32 *)&pGeom->ptr_slots[0][1].next = *(F5Ptr32 *)&pList->light_list;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][1];
      *(F5Ptr32 *)&pGeom->ptr_slots[0][7].next = *(F5Ptr32 *)&pList->light_list;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][7];
      *(F5Ptr32 *)&pGeom->ptr_slots[0][4].next = *(F5Ptr32 *)&pList->light_list;
      *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][4];
    }
    *(F5Ptr32 *)&pGeom->ptr_slots[0][2].next = *(F5Ptr32 *)&pList->light_list;
    *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][2];
    *(F5Ptr32 *)&pGeom->ptr_slots[0][5].next = *(F5Ptr32 *)&pList->light_list;
    *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][5];
    *(F5Ptr32 *)&pGeom->ptr_slots[0][8].next = *(F5Ptr32 *)&pList->light_list;
    *(F5Ptr32 *)&pList->light_list = (F5Ptr32)(u32)&pGeom->ptr_slots[0][8];
  }
  if (bOpaqueMode == 0)
  {
    alpha_f = (1.0f - blendT) * 5.0f;
    if (alpha_f > 1.0f)
    {
      alpha_f = 1.0f;
    }
    alpha_f = math_ease_in_out_quad(alpha_f) * 255.0f;
  }
  else
  {
    alpha_f = 255.0f;
  }
  for (j = 0; j < 2; j++)
  {
    for (i = 0; i < 9; i++)
    {
      RenderNode *rec = &pGeom->render_nodes[j][i];
      rec->color.r = (u8) ((u32) alpha_f);
      rec->color.g = (u8) ((u32) alpha_f);
      rec->color.b = (u8) ((u32) alpha_f);
      rec->color.a = (u8) ((u32) (alphaNorm * 255.0f));
      if (alphaNorm < 1.0f)
      {
        rec->flags |= 0x10;
      }
      else
      {
        rec->flags &= ~0x10;
      }
    }

  }

}

/* --- member 5: page_grid_curve_transition_insert --- */


void page_grid_curve_transition_insert(SceneBundle *pGridPage, SceneBundle *pNodeGrid, CanvasCtx *pNodeList, f32 transT, s32 colorByteWord) {
    f32 t;
    f32 f;
    s32 i;
    u8 *flags_p;

    t = (1.0f - transT) * 12.0f;
    f = (1.0f < t) ? 1.0f : t;
    if (transT < 1.0f) {
        geom_splice_curve_blend(pGridPage, pNodeList, transT, f, 1);
    }
    flags_p = (u8 *)&pGridPage->render_nodes[0][0].flags;
    for (i = 0; i < 9; i++) {
        matrix_scale_init((u8 *)&pNodeGrid->mtx_nodes[0][i].identity_mat, 1.06f, 1.99f, 1.0f);
        vec3_add_inplace((u8 *)&pNodeGrid->mtx_nodes[0][i].identity_mat, 0.0f, 0.0f, 21.625f);
    }
    if (transT > 0.15f) {
        pNodeGrid->ptr_slots[0][0].next = pNodeList->light_list;
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][0];
        pNodeGrid->ptr_slots[0][3].next = (s32)&pNodeGrid->ptr_slots[0][0];
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][3];
        pNodeGrid->ptr_slots[0][6].next = (s32)&pNodeGrid->ptr_slots[0][3];
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][6];
    }
    if (transT > 0.35f) {
        pNodeGrid->ptr_slots[0][2].next = pNodeList->light_list;
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][2];
        pNodeGrid->ptr_slots[0][5].next = (s32)&pNodeGrid->ptr_slots[0][2];
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][5];
        pNodeGrid->ptr_slots[0][8].next = (s32)&pNodeGrid->ptr_slots[0][5];
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][8];
    }
    if (transT > 0.6f) {
        pNodeGrid->ptr_slots[0][1].next = pNodeList->light_list;
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][1];
    }
    if (transT > 0.7f) {
        pNodeGrid->ptr_slots[0][7].next = pNodeList->light_list;
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][7];
    }
    if (transT > 0.8f) {
        pNodeGrid->ptr_slots[0][4].next = pNodeList->light_list;
        pNodeList->light_list = (s32)&pNodeGrid->ptr_slots[0][4];
    }
    for (i = 0; i < 9; i++) {
        F5ColorRGBA *c = (F5ColorRGBA *)&((RenderNode *)((u8 *)&pGridPage->render_nodes[0][0].color))[i];
        c->r = (u8)colorByteWord;
        c->g = (u8)colorByteWord;
        c->b = (u8)colorByteWord;
        c->a = 0xFF;
        *(u32 *)(flags_p + i * sizeof(RenderNode)) |= 1;
    }
}

/* --- member 6: tier0_slot_pump --- */


void tier0_slot_pump(SceneBundle *pSlotGridA, SceneBundle *pSlotGridB) {
    s32 i;
    u16 tmemOffWord;
    s32 texOffWord;
    u32 texAddrWord;

    for (i = 0; i < pSlotGridA->grid_cols * pSlotGridA->grid_rows; i++) {
        u16 m0 = ((TexMatEntry *)texmat_table)[(u16)pSlotGridA->tex_ids_a[i]].mat_id;
        u16 m1 = ((TexMatEntry *)texmat_table)[(u16)pSlotGridB->tex_ids_a[i]].mat_id;
        InstRec *r0 = &((InstRec *)inst_rec_tbl)[m0];
        InstRec *r1 = &((InstRec *)inst_rec_tbl)[m1];
        s32 tmp = r0->tex_off;
        InstNode *node;
        u8 *blk0;
        u8 *blk1;

        r0->tex_off = r1->tex_off;
        r1->tex_off = tmp;

        node = F5_PTR(InstNode, ((F5Ptr32 *)inst_entry_ptrs)[m0]);
        blk0 = (u8 *)(*(F5Ptr32 *)&node->block_ptr);
        tmemOffWord = 0;
        texAddrWord = (u32)(blk0 + 0x100);
        texOffWord = r0->tex_off;
        dl_timg_texture_load_commands_emit((u32)(blk0 + 8), r0, 0, 0, 1, &tmemOffWord, &texOffWord, 0, &texAddrWord);

        node = F5_PTR(InstNode, ((F5Ptr32 *)inst_entry_ptrs)[m1]);
        blk1 = (u8 *)(node->block_ptr);
        tmemOffWord = 0;
        texOffWord = r1->tex_off;
        texAddrWord = (u32)(blk1 + 0x100);
        dl_timg_texture_load_commands_emit((u32)(blk1 + 8), r1, 0, 0, 1, &tmemOffWord, &texOffWord, 0, &texAddrWord);
    }
}

/* --- member 7: scene_bundle_grad_quad_create --- */


SceneBundleGradQuadObj *scene_bundle_grad_quad_create(s32 texDescIdxWord) {
    JpegOpenCfg texDescRelayCtx;
    TexDesc texDescLocalReq;
    SceneBundleGradQuadObj *obj;
    SceneBundleQuadCmd *slot;
    LayerRec *spr;
    s32 r;
    u16 tex_id;

    obj = heap_alloc(0x150, 0);
    mem_zero_dcache(obj, 0x150);

    obj->tex_desc_idx = texDescIdxWord;
    obj->vtx4_x = g_scene_bundle_grad_quad_table[texDescIdxWord].tbl_word_0;
    obj->vtx4_y = g_scene_bundle_grad_quad_table[texDescIdxWord].tbl_word_2;
    obj->vtx4_z = 0;
    obj->vtx5_x = g_scene_bundle_grad_quad_table[texDescIdxWord].tbl_word_4;
    obj->vtx5_y = g_scene_bundle_grad_quad_table[texDescIdxWord].tbl_word_6;
    obj->vtx5_z = 0;

    mem_zero_dcache(&texDescLocalReq, 0x38);
    mem_zero_dcache(&texDescRelayCtx, 0x14);

    slot = &obj->req_sub;
    F5_PTR_STORE(&texDescLocalReq.name_ptr, void, ((u32 *)&texDescRelayCtx.dim_w));
    texDescLocalReq.tile_w = 1;
    texDescLocalReq.tile_h = 0x10;
    texDescLocalReq.mip_count = 1;
    texDescLocalReq.flags = 0x04000005;
    F5_PTR_STORE(&texDescLocalReq.pixels, void, obj->grad_pixels_a);
    texDescLocalReq.aux_pixels = (u32)obj->grad_pixels_b;

    mem_fill_byte_fast(obj->grad_pixels_a, 0xFF, 0x10);
    mem_fill_byte_fast(obj->grad_pixels_b, 0xFF, 0x10);

    obj->grad_pixels_a[0] = 0x40;
    obj->grad_pixels_a[1] = 0x80;
    obj->grad_pixels_a[2] = 0xC0;
    obj->grad_pixels_a[3] = 0xE0;
    obj->grad_pixels_a[12] = 0xE0;
    obj->grad_pixels_a[13] = 0xC0;
    obj->grad_pixels_a[14] = 0x80;
    obj->grad_pixels_a[15] = 0x40;
    obj->grad_pixels_b[0] = 0x40;
    obj->grad_pixels_b[1] = 0x80;
    obj->grad_pixels_b[2] = 0xC0;
    obj->grad_pixels_b[3] = 0xE0;
    obj->grad_pixels_b[12] = 0xE0;
    obj->grad_pixels_b[13] = 0xC0;
    obj->grad_pixels_b[14] = 0x80;
    obj->grad_pixels_b[15] = 0x40;

    (*(u32 *)&texDescRelayCtx.dim_w) = *(const u32 *)"red";
    r = tex_desc_relay(&texDescRelayCtx, &texDescLocalReq);

    obj->scale_be_neg = -0x100;
    obj->vtx1_y = 0x100;
    obj->vtx2_x = 0x100;
    obj->vtx2_y = 0x100;
    obj->vtx3_x = 0x100;
    obj->scale_d6_neg = -0x100;
    obj->c_slot_ptr = (u32)(&obj->pair_head_ptr);
    obj->bc_head_word = 0;
    obj->vtx0_z = 0;
    obj->vtx1_x = 0;
    obj->vtx1_z = 0;
    obj->vtx2_z = 0;
    obj->vtx3_z = 0;
    obj->pair_head_ptr = (u32)(obj->pending_pair_ptr);
    obj->bc_slot_ptr = (u32)(&obj->bc_head_word);
    obj->render_owner_ptr = (u32)(obj->batch_hdr_bytes);
    obj->batch_quad_count = 1;
    obj->slot_ptr_copy = (u32)(slot);
    obj->render_dl_cmd = F5_RNODE_CMD_SCENE_QUAD;
    obj->render_flags = 1;
    obj->color_r = 0xFF;
    obj->color_g = 0xFF;
    obj->color_b = 0xFF;
    obj->color_a = 0xFF;
    node_pending_pair_clear(obj->pending_pair_ptr);

    slot->dl_len_words = 0xE;
    slot->cmd_word = 0x0A0C9005;
    slot->tex_idx_word = F5_PACK_MAT_ONLY(r);
    slot->vtx_idx_0 = 0;
    slot->vtx_idx_1 = 1;
    slot->vtx_idx_2 = 2;
    slot->vtx_idx_3 = 3;
    slot->uv0_s = 0;
    slot->uv0_t = 0;
    slot->uv1_s = 0;
    slot->uv1_t = 0x1000;
    slot->uv2_s = 0x1000;
    slot->uv2_t = 0x1000;
    slot->uv3_s = 0x1000;
    slot->uv3_t = 0;
    slot->color_r = 0xA0;
    slot->color_g = 0;
    slot->color_b = 0x10;
    slot->color_a = 0xFF;

    tex_id = tex_desc_load_register((u8 *)"red_dot", 0, 0);
    spr = &obj->sprite_rect;
    obj->tex_id_word = tex_id;
    spr->b = 0x10;
    spr->h = 1;
    spr->w = 1;
    spr->a = 0xFF;
    spr->r = 0xA0;
    spr->tile_table = (u32)&obj->tex_id_word;
    spr->g = 0;
    spr->flags |= 3;
    spr->scale_x = 0.64f;
    spr->scale_y = 0.85311997f;

    return obj;
}
/* --- member 8: projection_zoom_interp_step --- */


s32 projection_zoom_interp_step(CanvasCtx *pCamObj, SceneBundleGradQuadObj *pObj, f32 zoomFactorFloat)
{
  F5Vec3fPadded zoomOffsetVec;
  F5Vec3fPadded camBasisVec;
  f32 a;
  f32 c;
  f32 s;
  f32 w;
  f32 len;
  u8 *pPosVecBytes;
  a = pCamObj->fov * 0.008726646f;
  c = __cosf(a);
  s = math_sin(a);
  a = c / s;
  w = zoomFactorFloat;
  if (w > 1.0f)
  {
    w = 1.0f;
  }
  zoomOffsetVec.x = ((f32) (pObj->vtx5_x - pObj->vtx4_x)) * w;
  zoomOffsetVec.y = ((f32) (pObj->vtx5_y - pObj->vtx4_y)) * w;
  zoomOffsetVec.z = 0.0f;
  len = sqrtf((zoomOffsetVec.x * zoomOffsetVec.x) + (zoomOffsetVec.y * zoomOffsetVec.y));
  if (len > 10.0f)
  {
    f32 half_h = ((f32) canvas_height_px) * 0.5f;
    f32 z;
    f32 v;
    matrix_scale_init(pObj->mat_block, ((len / half_h) * 1.333f) * 1.04f, 0.020833334f, 1.0f);
    z = math_atan2_cw(-zoomOffsetVec.y, (zoomOffsetVec.x * 1.333f) / (240.0f / half_h));
    rot_matrix_angle_scaled_call(pObj->mat_block, (-z) * F5_RAD2DEG_F);
    pPosVecBytes = pObj->mat_block;
    vec3_add_inplace(pPosVecBytes, (((((f32) pObj->vtx4_x) / half_h) - 1.0f) * 1.333f) * 1.04f, (((f32) pObj->vtx4_y) / half_h) - 1.0f, a);
    v = (zoomFactorFloat - 0.1f) * 10.0f;
    if (v < 0.0f)
    {
      v = 0.0f;
    }
    if (v > 1.0f)
    {
      v = 1.0f;
    }
    pObj->color_a = (u32) (v * 200.0f);
    {
      void *tmp = F5_PTR(void, pCamObj->draw_list_head);
      pCamObj->draw_list_head = (u32)(pObj);
      pObj->next_handle = (u32)(tmp);
    }
    if (zoomFactorFloat > 1.0f)
    {
      LayerRec *n = &pObj->sprite_rect;
      f32 px;
      f32 py;
      void *tmp2;
      camBasisVec.x = 1.0f;
      camBasisVec.y = 0.0f;
      camBasisVec.z = 0.0f;
      mtx34_xform_point(pPosVecBytes, &camBasisVec, &camBasisVec);
      px = ((((camBasisVec.x / 1.333f) + 1.0f) * half_h) - half_h) - 11.0f;
      py = (((camBasisVec.y + 1.0f) * half_h) - half_h) - 13.0f;
      n->pos_y = py;
      n->pos_x = px;
      n->pos_x += g_scene_bundle_zoom_offset_table[pObj->tex_desc_idx].offset_x;
      n->pos_y -= g_scene_bundle_zoom_offset_table[pObj->tex_desc_idx].offset_y;
      tmp2 = F5_PTR(void, pCamObj->layer_head);
      pCamObj->layer_head = (u32)(n);
      n->next = (u32)(tmp2);
      return 1;
    }
  }
  return 0;
}
/* --- member 9: hob_submesh_caller_d --- */


void hob_submesh_caller_d(F5_PTR_CELL(GfxMatrixListNode) *ppSubNodeList, s32 lookupIdWord, u32 subModeWord) {
    char *names[11] = { "r_prop_n", "r_engine", "r_bg_win", "r_sm_win", "fuselage", "top_thin", "l_prop_n", "l_engine", "l_bg_win", "l_sm_win", "" };
    
    Rs3dTransformTreeNodeExt *pSubObj;
    s32 i;
    GfxMatrixListNode *node;
    void *mat;

    for (i = 0; ; ) {
        node = hob_submesh_name_lookup(lookupIdWord, names[i], &pSubObj);
        mat = &F5_PTR(u8, node->matrix_buf_or_pal_item_ptr)[4];
        matrix_identity_init(mat);
        if (string_compare_strlen_bound(names[i] + 2, "prop_n") == 0) {
            vec3_add_inplace(mat, -pSubObj->pivot.x, -pSubObj->pivot.y, -pSubObj->pivot.z);
            rot_matrix_angle_scaled_call(mat, time_accum_f * 1190.0f);
            vec3_add_inplace(mat, pSubObj->pivot.x, pSubObj->pivot.y, pSubObj->pivot.z);
        }
        matrix_scale_mul(mat, 0.1f, 0.1f, 0.1f);
        switch (subModeWord) {
            case PLANE_FLYBY_LEFT_TO_RIGHT:
                rot_matrix_angle_scaled_call(mat, math_sin(time_accum_f * 0.7f) * 5.0f - 7.5f);
                rot_matrix_angle_neg_call(mat, math_sin(time_accum_f * 0.4f) * 2.0f - 75.0f);
                vec3_add_inplace(mat, time_accum_f * 0.325f - 4.5f, math_sin(time_accum_f * 0.1f) * 0.15f, 7.5f);
                break;
            case PLANE_FLYBY_RIGHT_TO_LEFT:
                rot_matrix_angle_scaled_call(mat, math_sin(time_accum_f * 0.7f) * 5.0f - 7.5f);
                rot_matrix_angle_neg_call(mat, math_sin(time_accum_f * 0.4f) * 2.0f + 75.0f);
                vec3_add_inplace(mat, (-time_accum_f) * 0.325f + 4.5f, math_sin(time_accum_f * 0.1f) * 0.15f, 7.5f);
                break;
            case PLANE_FLYBY_DIVE_APPROACH:
                vec3_add_inplace(mat, 0.0f, 0.0f, (-time_accum_f) * 0.325f + 4.5f);
                sincos_rotate_buffer_scaled(mat, -25.0f);
                rot_matrix_angle_scaled_call(mat, math_sin(time_accum_f * 0.7f) * 3.0f + 15.0f - 7.5f);
                rot_matrix_angle_neg_call(mat, math_sin(time_accum_f * 0.7f) * 2.0f + (-40.0f));
                vec3_add_inplace(mat, 0.0f, math_sin(time_accum_f * 0.1f) * 0.15f, 8.5f);
                break;
            case PLANE_FLYBY_CLIMB_PASS:
                vec3_add_inplace(mat, 0.0f, 0.0f, (-time_accum_f) * 0.325f + 6.5f);
                sincos_rotate_buffer_scaled(mat, 15.0f);
                rot_matrix_angle_scaled_call(mat, math_sin(time_accum_f * 0.7f));
                rot_matrix_angle_neg_call(mat, math_sin(time_accum_f * 1.3f) * 0.5f - 12.0f);
                vec3_add_inplace(mat, 0.0f, math_sin(time_accum_f * 0.1f) * 0.15f + 0.2f, 7.0f);
                break;
        }
        {
            char *next_nm = names[++i];
            GfxMatrixListNode *prev = F5_PTR_LOAD(ppSubNodeList, GfxMatrixListNode);
            F5_PTR_STORE(ppSubNodeList, GfxMatrixListNode, node);
            node->next = (u32)prev;
            if (get_string_length(next_nm) == 0) {
                break;
            }
        }
    }
}
/* --- member 10: present_kick_record_copy --- */

void present_kick_record_copy(int record_base)

{
  c_memcpy(record_base + 0xa70,record_base + 0xd7c,0x30c);
  return;
}
