/* MATCHING TIER-1 GROUP TU (11 fns): scene_bundle_build + record_grid_emit_dispatch + page_grid_transition_update + link_thresh_status_sweep + geom_splice_curve_blend + page_grid_curve_transition_insert + tier0_slot_pump + scene_bundle_grad_quad_create + projection_zoom_interp_step + hob_submesh_caller_d + present_kick_record_copy
   union 0x410aa2a0..0x410acd08 (10856 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"
#include "types.h"

/* --- member 0 (head): scene_bundle_build --- */
/* wave79: exact=1904/2008B (+984B) op=1972/2008B dist=96.4% dw=41 | gcc295_fpfix_o2_r4k_asn64 */


extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache(void *, s32);
extern s32 get_string_length();
extern s32 sprintf(char *, const char *, ...);
extern s32 tex_desc_relay();
extern void node_pending_pair_clear();
extern f32 matrix_identity_init();
extern void record_grid_emit_dispatch(JpegTileGridNode *node, u32 src_a, u32 src_b, u8 do_b);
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
extern void math_scalar_util_4();
extern f32 page_grid_transition_table[4][9];
extern f32 page_grid_transition_table_first[4][9];
extern void matrix_scale_init(s32, f32, f32, f32);
extern f32 link_thresh_status_sweep_table[][9];
extern f32 math_ease_in_out_quad(f32);
extern u32 inst_entry_ptrs;
extern u32 dl_timg_texture_load_commands_emit(u32 dl, InstRec *rec, s32 mip, u32 start_lv, u8 load_pal, u16 *tmem, s32 *tex_off_p, s32 pal_addr, u32 *dl_end);
extern SceneBundleGradTableEntry g_scene_bundle_grad_quad_table[];
extern void mem_fill_byte_fast(void *, s32, s32);
extern u16 tex_desc_load_register(void *, s32, s32);
extern s16 canvas_height_px;
extern SceneBundleZoomOffsetEntry g_scene_bundle_zoom_offset_table[];
extern f32 __cosf(f32);
extern f32 math_sin(f32);
extern f32 math_scalar_util_1(f32, f32);
extern void rot_matrix_angle_scaled_call(void *, f32);
extern f32 time_accum_f;
extern GfxMatrixListNode *hob_submesh_name_lookup(s32 arg0, char *arg1, F5_PTR_CELL(HobPivotInfo) *arg2);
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
            texDescCfg.mips = 1;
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
                hdr->items = bundle->quad_ptrs_a[i];
            } else {
                hdr->items = bundle->quad_ptrs_b[i];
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
            matrix_identity_init(mtx->identity_mat);
            mtx->node_ptr_u32 =(u32)( node);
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
            q->tex_idx_word = (u16)bundle->tex_ids_a[x + (y * bundle->grid_cols)]; /* [pc_port LE] +0x08 u16 tex_id */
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
            q->tex_idx_word = (u16)bundle->tex_ids_b[x + (y * bundle->grid_cols)]; /* [pc_port LE] +0x08 u16 tex_id */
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
/* demoted §K 2026-12-09: pure-C form prof=gcc295_o2_r4k size=580/580 ex=556/580 dw=6 ro_eq=n/a; was EQUAL-RAW only via K3/K4 */
/* MATCHING TIER-1 C FUNCTION: record_grid_emit_dispatch @ 0x410aaa78 (580 B, profile=gcc295_o2_r4k) */


void record_grid_emit_dispatch(JpegTileGridNode *node, u32 src_a, u32 src_b, u8 do_b)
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
  cfg.w = (u8)((u16 *)(&node->wh_pair))[0]; /* [pc_port LE] s16 cell_w */
  cfg.h = (u8)((u16 *)(&node->wh_pair))[1]; /* [pc_port LE] s16 cell_h */
  ctx = jpeg_open(src_a, &cfg, (u8 *)&info_buf);
  for (row = 0; row < node->rows; row++)
  {
    for (col = 0; col < node->cols; col++)
    {
      u16 cell;
      u32 basis;
      u32 off;
      u8 *tbl;
      cell = node->cell_ids_a[col + (row * node->cols)];
      basis = (u32) texmat_table;
      basis = ((BgTileTexMatEntry *) basis)[cell].inst_idx;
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
    cfg.w = ((u16 *) (&node->wh_pair))[0] >> 1;
    cfg.h = ((u16 *) (&node->wh_pair))[1] >> 1;
    ctx = jpeg_open(src_b, &cfg, (u8 *)&info_buf);
    for (row = 0; row < node->rows; row++)
    {
      for (col = 0; col < node->cols; col++)
      {
      u16 cell;
      u32 basis;
      u32 off;
      u8 *tbl;
      cell = node->cell_ids_b[col + (row * node->cols)];
      basis = (u32) texmat_table;
      basis = ((BgTileTexMatEntry *) basis)[cell].inst_idx;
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
/* wave79: exact=1952/1952B (+1428B) op=1952/1952B dist=100.0% dw=0 | gcc295_fpfix_o2_r4k_asn64 */


void page_grid_transition_update(PageObj *pPage, DrawList *pDrawList, f32 blendFloat, u32 modeCode) {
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

    vert = pPage->verts;
    inv_blend = 1.0f - blend;
    inv_pi = 0.31830987f;
    for (y = 0; y < pPage->h + 1; y++) {
        for (x = 0; x < pPage->w + 1; x++) {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -inv_pi;
            switch (modeCode) {
            case PAGE_FLIP_RIGHT:
                rot_matrix_angle_fill_b(&m, ((f32)x / (f32)pPage->w) * 180.0f);
                math_scalar_util_4(&m, &v, &v);
                v.x = (v.x * 2.0f + 1.0f) * (f32)((pPage->w + 1) / 2);
                v.y = (f32)(y - (pPage->h + 1) / 2);
                v.z = (v.z - inv_pi) * 9.5f;
                break;
            case PAGE_FLIP_LEFT:
                rot_matrix_angle_fill_b(&m, ((f32)x / (f32)pPage->w) * -180.0f);
                math_scalar_util_4(&m, &v, &v);
                v.x = (v.x * 2.0f - 1.0f) * (f32)((pPage->w + 1) / 2);
                v.y = (f32)(y - (pPage->h + 1) / 2);
                v.z = (-v.z - inv_pi) * 9.5f;
                break;
            case PAGE_FLIP_UP:
                sincos_rotate_buffer_apply(&m, ((f32)y / (f32)pPage->h) * 180.0f);
                math_scalar_util_4(&m, &v, &v);
                v.x = (f32)(x - (pPage->w + 1) / 2);
                v.y = (v.y * 2.0f - 1.0f) * (f32)((pPage->h + 1) / 2);
                v.z = (-v.z - inv_pi) * 9.5f;
                break;
            case PAGE_FLIP_DOWN:
                sincos_rotate_buffer_apply(&m, ((f32)y / (f32)pPage->h) * -180.0f);
                math_scalar_util_4(&m, &v, &v);
                v.x = (f32)(x - (pPage->w + 1) / 2);
                v.y = (v.y * 2.0f + 1.0f) * (f32)((pPage->h + 1) / 2) - 1.0f;
                v.z = (v.z - inv_pi) * 9.5f;
                break;
            }
            v.x = v.x * blend + (f32)(x - (pPage->w + 1) / 2) * inv_blend;
            v.y = v.y * blend + (f32)(y - (pPage->h + 1) / 2) * inv_blend;
            v.z = v.z * blend;
            vert->x = (s16)(v.x * 2.0f * 256.0f);
            vert->y = (s16)((v.y + 0.5f) * 256.0f);
            vert->z = (s16)(v.z * 256.0f);
            vert++;
        }
    }

    for (i = 0; i < 9; i++) {
        F5Mtx3x4 *mp = &pPage->src_mats[i].m;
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
        pPage->dst_mats[i].m = *mp;
    }

    for (i = 0; i < 9; i++) {
        if (page_grid_transition_table[modeCode][i] < blendFloat) {
            pPage->nodes_b[i].next = F5_PTR(PageGridDrawNode, pDrawList->list_head);
            pDrawList->list_head =(u32)( &pPage->nodes_b[i]);
        }
    }

    for (i = 0; i < 9; i++) {
        if (blendFloat < page_grid_transition_table_first[modeCode][i]) {
            pPage->nodes_a[i].next = F5_PTR(PageGridDrawNode, pDrawList->list_head);
            pDrawList->list_head =(u32)( &pPage->nodes_a[i]);
        }
    }
}

/* --- member 3: link_thresh_status_sweep --- */


 /* 0x44 */


 /* 0x44 */


void link_thresh_status_sweep(PageGridLinkCtx *linkCtx, s32 linkEntryBasePtrWord, s32 threshLinkPtrWord, f32 threshFloat, s32 statusByte, s32 threshRowIdx)
{
    s32 i;
    PageGridItem *items;

    if (threshFloat < 1.0f) {
        page_grid_transition_update(linkCtx, F5_PTR(void, threshLinkPtrWord), threshFloat, threshRowIdx);
    }

    items = linkCtx->items;
    for (i = 0; i < 9; i++) {
        if (link_thresh_status_sweep_table[threshRowIdx][i] < threshFloat) {
            s32 fE4 = linkEntryBasePtrWord + 0xE4 + i * 0x34;
            matrix_scale_init(fE4, 1.06f, 1.99f, 1.0f);
            vec3_add_inplace(((u32)fE4), 0.0f, 0.0f, 21.625f);
            *F5_PTR(s32, linkEntryBasePtrWord + 8 + i * 0xC) = *F5_PTR(s32, threshLinkPtrWord + 4);
            *F5_PTR(s32, threshLinkPtrWord + 4) = linkEntryBasePtrWord + 8 + i * 0xC;
        }
        ((PageGridItemColor *)((u8 *)&linkCtx->items[0].c[0]))[i].c[0] = (u8)statusByte;
        ((PageGridItemColor *)((u8 *)&linkCtx->items[0].c[0]))[i].c[1] = (u8)statusByte;
        ((PageGridItemColor *)((u8 *)&linkCtx->items[0].c[0]))[i].c[2] = (u8)statusByte;
        ((PageGridItemColor *)((u8 *)&linkCtx->items[0].c[0]))[i].c[3] = 0xFF;
        items[i].flags |= 1;
    }
}

/* --- member 4: geom_splice_curve_blend --- */
/* MATCHING TIER-1 C FUNCTION: geom_splice_curve_blend (profile=gcc2951_w32_o2_r4k_asn64_gas1) */
typedef struct 
{
  u32 w[12];
} GeomSplineMatrix3x4;
typedef struct 
{
  GeomSplineMatrix3x4 blk;
  u32 pad30;
} GeomSplineMtxSlot;
typedef struct ListNode
{
  F5Ptr32 next;
  u8 pad4[8];
} ListNode;
typedef struct 
{
  u8 pad0[4];
  ListNode head;
} ListCtx;
typedef struct 
{
  u8 pad0[0xC];
  u32 fC;
  u8 pad10[4];
  u8 f14;
  u8 f15;
  u8 f16;
  u8 f17;
  u8 pad18[0x2C];
} ColRec;
typedef struct 
{
  ColRec recs[9];
} ColGroup;
typedef struct 
{
  u8 pad0[8];
  ListNode n08;
  ListNode n14;
  ListNode n20;
  ListNode n2C;
  ListNode n38;
  ListNode n44;
  ListNode n50;
  ListNode n5C;
  ListNode n68;
  ListNode n74;
  ListNode n80;
  ListNode n8C;
  ListNode n98;
  ListNode nA4;
  ListNode nB0;
  ListNode nBC;
  ListNode nC8;
  ListNode nD4;
  u8 padE0[4];
  GeomSplineMtxSlot src[9];
  GeomSplineMtxSlot dst[8];
  GeomSplineMatrix3x4 dst8;
  ColGroup groups[2];
} GeomObj;
void geom_splice_curve_blend(GeomObj *pGeom, ListCtx *pList, f32 blendT, f32 alphaNorm, s32 bOpaqueMode)
{
  f32 easeArr[16];
  s32 i;
  s32 j;
  f32 alpha_f;
  f32 p4;
  f32 n4;
  f32 y;
  f32 ny;
  if (blendT > 0.4f) { easeArr[0] = 1.0f; } else { easeArr[0] = blendT * 2.5f; }
  if (blendT < 0.2f) { easeArr[1] = 0.0f; } else if (blendT > 0.6f) { easeArr[1] = 1.0f; } else { easeArr[1] = (blendT - 0.2f) * 2.5f; }
  if (blendT < 0.5f) { easeArr[2] = 0.0f; } else if (blendT > 0.9f) { easeArr[2] = 1.0f; } else { easeArr[2] = (blendT - 0.5f) * 2.5f; }
  if (blendT < 0.6f) { easeArr[3] = 0.0f; } else { easeArr[3] = (blendT - 0.6f) * 2.5f; }
  for (i = 0; i < 4; i++)
  {
    easeArr[i] = math_ease_in_out_quad(easeArr[i]);
  }

  p4 = 4.0f;
  y = 1.5f;
  cast_walk_rec_init_triple(&pGeom->src[0], p4, y, 0.0f);
  cast_walk_rec_init_triple(&pGeom->src[1], 0.0f, y, 0.0f);
  n4 = -p4;
  cast_walk_rec_init_triple(&pGeom->src[2], n4, y, 0.0f);
  cast_walk_rec_init_triple(&pGeom->src[3], p4, 0.0f, 0.0f);
  matrix_identity_init(&pGeom->src[4]);
  cast_walk_rec_init_triple(&pGeom->src[5], n4, 0.0f, 0.0f);
  ny = -y;
  cast_walk_rec_init_triple(&pGeom->src[6], p4, ny, 0.0f);
  cast_walk_rec_init_triple(&pGeom->src[7], 0.0f, ny, 0.0f);
  cast_walk_rec_init_triple(&pGeom->src[8], n4, ny, 0.0f);
  rot_matrix_angle_neg_call(&pGeom->src[0], (-easeArr[0]) * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->src[3], (-easeArr[0]) * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->src[6], (-easeArr[0]) * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->src[2], easeArr[1] * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->src[5], easeArr[1] * 180.0f);
  rot_matrix_angle_neg_call(&pGeom->src[8], easeArr[1] * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->src[0], easeArr[2] * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->src[1], easeArr[2] * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->src[2], easeArr[2] * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->src[6], (-easeArr[3]) * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->src[7], (-easeArr[3]) * 180.0f);
  sincos_rotate_buffer_scaled(&pGeom->src[8], (-easeArr[3]) * 180.0f);
  vec3_add_inplace(&pGeom->src[0], n4, ny, 0.0f);
  vec3_add_inplace(&pGeom->src[1], 0.0f, ny, 0.0f);
  vec3_add_inplace(&pGeom->src[2], p4, ny, 0.0f);
  vec3_add_inplace(&pGeom->src[3], n4, 0.0f, 0.0f);
  vec3_add_inplace(&pGeom->src[5], p4, 0.0f, 0.0f);
  vec3_add_inplace(&pGeom->src[6], n4, y, 0.0f);
  vec3_add_inplace(&pGeom->src[7], 0.0f, y, 0.0f);
  vec3_add_inplace(&pGeom->src[8], p4, y, 0.0f);
  for (i = 0; i < 9; i++)
  {
    matrix_scale_mul(&pGeom->src[i], 1.06f, 1.99f, 1.0f);
    vec3_add_inplace(&pGeom->src[i], 0.0f, 0.0f, 21.625f);
    pGeom->dst[i].blk = pGeom->src[i].blk;
  }

  if (blendT > 0.75f)
  {
    pGeom->nC8.next = pList->head.next;
    pList->head.next = (F5Ptr32)(u32)&pGeom->nC8;
  }
  if (blendT > 0.5f)
  {
    pGeom->n80.next = pList->head.next;
    pList->head.next = (F5Ptr32)(u32)&pGeom->n80;
  }
  if (blendT > 0.25f)
  {
    pGeom->n8C.next = pList->head.next;
    pList->head.next = (F5Ptr32)(u32)&pGeom->n8C;
    pGeom->nB0.next = pList->head.next;
    pList->head.next = (F5Ptr32)(u32)&pGeom->nB0;
    pGeom->nD4.next = pList->head.next;
    pList->head.next = (F5Ptr32)(u32)&pGeom->nD4;
  }
  if (blendT < 0.5f)
  {
    if (blendT != 0.0f)
    {
      pGeom->n74.next = pList->head.next;
      pList->head.next = (F5Ptr32)(u32)&pGeom->n74;
      pGeom->n98.next = pList->head.next;
      pList->head.next = (F5Ptr32)(u32)&pGeom->n98;
      pGeom->nBC.next = pList->head.next;
      pList->head.next = (F5Ptr32)(u32)&pGeom->nBC;
    }
    if (blendT < 0.35f)
    {
      pGeom->n08.next = pList->head.next;
      j++;
      j--;
      pList->head.next = (F5Ptr32)(u32)&pGeom->n08;
      pGeom->n2C.next = pList->head.next;
      pList->head.next = (F5Ptr32)(u32)&pGeom->n2C;
      pGeom->n50.next = pList->head.next;
      pList->head.next = (F5Ptr32)(u32)&pGeom->n50;
      pGeom->n14.next = pList->head.next;
      pList->head.next = (F5Ptr32)(u32)&pGeom->n14;
      pGeom->n5C.next = pList->head.next;
      pList->head.next = (F5Ptr32)(u32)&pGeom->n5C;
      pGeom->n38.next = pList->head.next;
      pList->head.next = (F5Ptr32)(u32)&pGeom->n38;
    }
    pGeom->n20.next = pList->head.next;
    pList->head.next = (F5Ptr32)(u32)&pGeom->n20;
    pGeom->n44.next = pList->head.next;
    pList->head.next = (F5Ptr32)(u32)&pGeom->n44;
    pGeom->n68.next = pList->head.next;
    pList->head.next = (F5Ptr32)(u32)&pGeom->n68;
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
      ColRec *rec = &pGeom->groups[j].recs[i];
      rec->f14 = (u8) ((u32) alpha_f);
      rec->f15 = (u8) ((u32) alpha_f);
      rec->f16 = (u8) ((u32) alpha_f);
      rec->f17 = (u8) ((u32) (alphaNorm * 255.0f));
      if (alphaNorm < 1.0f)
      {
        rec->fC |= 0x10;
      }
      else
      {
        rec->fC &= ~0x10;
      }
    }

  }

}

/* --- member 5: page_grid_curve_transition_insert --- */
/* match_v104: prof=gcc295_fpfix_o2_r4k_asn64 */


 /* 0xC */


 /* 0x34 */


 /* 0x44 */


 /* 0x44 */

void page_grid_curve_transition_insert(PageGridLinkCtx *pGridPage, PageGridCurveNodes *pNodeGrid, ListHdr *pNodeList, f32 transT, s32 colorByteWord) {
    f32 t;
    f32 f;
    s32 i;
    u8 *p;
    PageGridItem *items;

    t = (1.0f - transT) * 12.0f;
    f = (1.0f < t) ? 1.0f : t;
    if (transT < 1.0f) {
        geom_splice_curve_blend(pGridPage, pNodeList, transT, f, 1);
    }
    items = pGridPage->items;
    for (i = 0; i < 9; i++) {
        matrix_scale_init((u8 *)&pNodeGrid->page_nodes[i], 1.06f, 1.99f, 1.0f);
        vec3_add_inplace((u8 *)&pNodeGrid->page_nodes[i], 0.0f, 0.0f, 21.625f);
    }
    if (transT > 0.15f) {
        pNodeGrid->nodes[0].next = pNodeList->list_head;
        pNodeList->list_head = &pNodeGrid->nodes[0];
        pNodeGrid->nodes[3].next = &pNodeGrid->nodes[0];
        pNodeList->list_head = &pNodeGrid->nodes[3];
        pNodeGrid->nodes[6].next = &pNodeGrid->nodes[3];
        pNodeList->list_head = &pNodeGrid->nodes[6];
    }
    if (transT > 0.35f) {
        pNodeGrid->nodes[2].next = pNodeList->list_head;
        pNodeList->list_head = &pNodeGrid->nodes[2];
        pNodeGrid->nodes[5].next = &pNodeGrid->nodes[2];
        pNodeList->list_head = &pNodeGrid->nodes[5];
        pNodeGrid->nodes[8].next = &pNodeGrid->nodes[5];
        pNodeList->list_head = &pNodeGrid->nodes[8];
    }
    if (transT > 0.6f) {
        pNodeGrid->nodes[1].next = pNodeList->list_head;
        pNodeList->list_head = &pNodeGrid->nodes[1];
    }
    if (transT > 0.7f) {
        pNodeGrid->nodes[7].next = pNodeList->list_head;
        pNodeList->list_head = &pNodeGrid->nodes[7];
    }
    if (transT > 0.8f) {
        pNodeGrid->nodes[4].next = pNodeList->list_head;
        pNodeList->list_head = &pNodeGrid->nodes[4];
    }
    for (i = 0; i < 9; i++) {
        ((PageGridItemColor *)((u8 *)&pGridPage->items[0].c[0]))[i].c[0] = colorByteWord;
        ((PageGridItemColor *)((u8 *)&pGridPage->items[0].c[0]))[i].c[1] = colorByteWord;
        ((PageGridItemColor *)((u8 *)&pGridPage->items[0].c[0]))[i].c[2] = colorByteWord;
        ((PageGridItemColor *)((u8 *)&pGridPage->items[0].c[0]))[i].c[3] = 0xFF;
        items[i].flags |= 1;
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
    texDescLocalReq.mips = 1;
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
    obj->c_slot_ptr =(u32)( &obj->pair_head_ptr);
    obj->bc_head_word = 0;
    obj->vtx0_z = 0;
    obj->vtx1_x = 0;
    obj->vtx1_z = 0;
    obj->vtx2_z = 0;
    obj->vtx3_z = 0;
    obj->pair_head_ptr =(u32)( obj->pending_pair_ptr);
    obj->bc_slot_ptr =(u32)( &obj->bc_head_word);
    obj->render_owner_ptr =(u32)( obj->batch_hdr_bytes);
    obj->batch_quad_count = 1;
    obj->slot_ptr_copy =(u32)( slot);
    obj->render_dl_cmd = 0x00168008;
    obj->render_flags = 1;
    obj->color_r = 0xFF;
    obj->color_g = 0xFF;
    obj->color_b = 0xFF;
    obj->color_a = 0xFF;
    node_pending_pair_clear(obj->pending_pair_ptr);

    slot->dl_len_words = 0xE;
    slot->cmd_word = 0x0A0C9005;
    slot->tex_idx_word = (u32)(u16)r; /* [pc_port LE] +0x08 u16 tex_id */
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


s32 projection_zoom_interp_step(SceneBundleZoomCam *pCamObj, SceneBundleZoomObj *pObj, f32 zoomFactorFloat)
{
  F5Vec3fPadded zoomOffsetVec;
  F5Vec3fPadded camBasisVec;
  f32 a;
  f32 c;
  f32 s;
  f32 w;
  f32 len;
  u8 *pPosVecBytes;
  a = pCamObj->yaw_deg * 0.008726646f;
  c = __cosf(a);
  s = math_sin(a);
  a = c / s;
  w = zoomFactorFloat;
  if (w > 1.0f)
  {
    w = 1.0f;
  }
  zoomOffsetVec.x = ((f32) (pObj->coord_hi_x - pObj->coord_lo_x)) * w;
  zoomOffsetVec.y = ((f32) (pObj->coord_hi_y - pObj->coord_lo_y)) * w;
  zoomOffsetVec.z = 0.0f;
  len = sqrtf((zoomOffsetVec.x * zoomOffsetVec.x) + (zoomOffsetVec.y * zoomOffsetVec.y));
  if (len > 10.0f)
  {
    f32 half_h = ((f32) canvas_height_px) * 0.5f;
    f32 z;
    f32 v;
    matrix_scale_init(pObj->mat_block_ptr, ((len / half_h) * 1.333f) * 1.04f, 0.020833334f, 1.0f);
    z = math_scalar_util_1(-zoomOffsetVec.y, (zoomOffsetVec.x * 1.333f) / (240.0f / half_h));
    rot_matrix_angle_scaled_call(pObj->mat_block_ptr, (-z) * 57.29578f);
    pPosVecBytes = pObj->mat_block_ptr;
    vec3_add_inplace(pPosVecBytes, (((((f32) pObj->coord_lo_x) / half_h) - 1.0f) * 1.333f) * 1.04f, (((f32) pObj->coord_lo_y) / half_h) - 1.0f, a);
    v = (zoomFactorFloat - 0.1f) * 10.0f;
    if (v < 0.0f)
    {
      v = 0.0f;
    }
    if (v > 1.0f)
    {
      v = 1.0f;
    }
    pObj->line_alpha = (u32) (v * 200.0f);
    {
      void *tmp = F5_PTR(void, pCamObj->next_obj_handle);
      pCamObj->next_obj_handle =(u32)( pObj);
      pObj->next_handle =(u32)( tmp);
    }
    if (zoomFactorFloat > 1.0f)
    {
      SceneBundleZoomNode *n = &pObj->child_node;
      f32 px;
      f32 py;
      void *tmp2;
      camBasisVec.x = 1.0f;
      camBasisVec.y = 0.0f;
      camBasisVec.z = 0.0f;
      math_scalar_util_4(pPosVecBytes, &camBasisVec, &camBasisVec);
      px = ((((camBasisVec.x / 1.333f) + 1.0f) * half_h) - half_h) - 11.0f;
      py = (((camBasisVec.y + 1.0f) * half_h) - half_h) - 13.0f;
      n->proj_y = py;
      n->proj_x = px;
      n->proj_x += g_scene_bundle_zoom_offset_table[pObj->table_idx_u16].offset_x;
      n->proj_y -= g_scene_bundle_zoom_offset_table[pObj->table_idx_u16].offset_y;
      tmp2 = F5_PTR(void, pCamObj->head_obj_handle);
      pCamObj->head_obj_handle =(u32)( n);
      n->next_node_ptr_u32 =(u32)( tmp2);
      return 1;
    }
  }
  return 0;
}
/* --- member 9: hob_submesh_caller_d --- */


void hob_submesh_caller_d(F5_PTR_CELL(GfxMatrixListNode) *ppSubNodeList, s32 lookupIdWord, u32 subModeWord) {
    char *names[11] = { "r_prop_n", "r_engine", "r_bg_win", "r_sm_win", "fuselage", "top_thin", "l_prop_n", "l_engine", "l_bg_win", "l_sm_win", "" };
    
    HobPivotInfo *pSubObj;
    s32 i;
    GfxMatrixListNode *node;
    void *mat;

    for (i = 0; ; ) {
        node = hob_submesh_name_lookup(lookupIdWord, names[i], &pSubObj);
        mat = &F5_PTR(u8, node->matrix_buf_or_pal_item_ptr)[4];
        matrix_identity_init(mat);
        if (string_compare_strlen_bound(names[i] + 2, "prop_n") == 0) {
            vec3_add_inplace(mat, -pSubObj->pos.x, -pSubObj->pos.y, -pSubObj->pos.z);
            rot_matrix_angle_scaled_call(mat, time_accum_f * 1190.0f);
            vec3_add_inplace(mat, pSubObj->pos.x, pSubObj->pos.y, pSubObj->pos.z);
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
