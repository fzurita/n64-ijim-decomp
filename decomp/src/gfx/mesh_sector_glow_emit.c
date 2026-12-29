/* MATCHING TIER-1 GROUP TU (5 fns): mesh_sector_cmd_sort_emit + glow_pos_color_arc_segment_emit + entry_record_construct + glow_trail_transform_build_then_emit + hmt_member_tex_rgb_expand_if_mode
   union 0x41016ff0..0x410177fc (2060 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "f5_ovl_rs3d_types.h"
#include "types.h"
#include "sith_types.h"
#include "f5_main_ext_types.h"

/* --- member 0 (head): mesh_sector_cmd_sort_emit --- */


extern f32 g_dl_cam_near_z;
extern f32 g_dl_cam_far_z;
extern f32 g_dl_persp_z_coef;
extern f32 g_dl_persp_z_bias;

extern void * heap_alloc(u32, u16);
extern void heap_free(void *);
extern f32 math_scalar_util_1(f32, f32);
extern void c_memcpy(void *, void *, u32);
extern void mem_zero_dcache(void *, s32);
extern void node_pending_pair_clear(RenderNode *);
extern void record_emit_driver(RenderNode *);

extern void read_authoritative_position(SithVec3Padded *arg0);
extern void rot_matrix_angle_fill(Rs3dMtxF *m, f32 deg);
extern void math_scalar_util_4(Rs3dMtxF *arg0, SithVec3Padded *arg1, SithVec3Padded *arg2);
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern s32 sprintf(u8 *, void *, ...);
extern void walk_hmt_member_records(u8 *, u32, s32, void *);
extern F5_PTR_CELL(Rs3dHashEntry) *rs3d_name_hash_lookup(void *);
extern void *jitter_fx_geom_build(void);
extern void hmt_member_tex_rgb_expand_if_mode();
extern SectorGlowAnimRow rs3d_lo_table_row_table[];
extern s32 g_game_options_flags;
extern s32 g_sky_hmt_path_fmt;
extern s32 g_sky_model_name;
extern void vec3_add_inplace(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern void matrix_scale_mul(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern void rot_matrix_angle_scaled_call(s32 arg0, f32 arg1);
extern void sincos_rotate_buffer_apply(s32 arg0, f32 arg1);
extern void fx_position_tint_update();
extern f32 time_accum_f;
extern s32 motion_cull_ctx_pp;
extern void tex_rgb_expand_copy();
extern u8 g_sith_mempakExpansionEnabled;
extern u32 mode_desc_tbl_pp;

void mesh_sector_cmd_sort_emit(Rs3dCamRangeParams *pSectorParams, Rs3dMeshCmdSortArg *pSectorRecs) {
    u16 *bins[16];
    u16 counts[32];
    s16 mid[32];
    Rs3dScratch batchCtx;
    void *buf;
    Rs3dMesh *mesh;
    MeshBatchPoolHdr *sub20;
    Rs3dVert *verts;
    SithAiDangerAlertFlags *cmd;
    u16 total;
    s32 i;
    s32 j;

    mesh = F5_PTR_LOAD((u32)F5_PTR(MeshDescMid, (F5_PTR_LOAD((u32)pSectorRecs->c_memcpy_u32, Rs3dHashEntry))->c_memcpy_u32)->sub_pp, MeshDescSub);
    sub20 = mesh->batch_pool;
    verts = mesh->verts;

    for (i = 0; i < 8; i++) {
        bins[i] = (u16 *)heap_alloc(((u32)sub20->count) * 2, 0);
        counts[i] = 0;
    }

    total = 0;
    cmd = F5_PTR(SithAiDangerAlertFlags, sub20->items);
    for (i = 0; (u32)i < ((u32)sub20->count); i++) {
        Rs3dTriIdx *tri = (Rs3dTriIdx *)((u8 *)cmd + (F5_U32_HI16(&cmd->msecNextUpdate) & 0xFC));
        u32 len;
        mid[0] = verts[tri->idx[0]].x + ((verts[tri->idx[1]].x + verts[tri->idx[2]].x) - verts[tri->idx[0]].x * 2) / 2;
        mid[2] = verts[tri->idx[0]].z + ((verts[tri->idx[1]].z + verts[tri->idx[2]].z) - verts[tri->idx[0]].z * 2) / 2;
        j = (s32)(math_scalar_util_1((f32)mid[0], (f32)mid[2]) / F5_QUARTER_PI_F) & 7;
        bins[j][counts[j]] = total;
        len = (cmd->msecNextUpdate >> 22) & 0xFC;
        cmd = (SithAiDangerAlertFlags *)&((u8 *)cmd)[len];
        counts[j]++;
        total += len;
    }

    buf = heap_alloc(total, 0);
    c_memcpy(buf, F5_PTR(SithAiDangerAlertFlags, sub20->items), total);
    mem_zero_dcache(&batchCtx, 0x10);
    cmd = F5_PTR(SithAiDangerAlertFlags, sub20->items);

    for (i = 0; i < 8; i++) {
        RenderNode *rec = &pSectorRecs->recs[i];
        c_memcpy(rec, F5_PTR_LOAD((u32)F5_PTR(MeshDescMid, (F5_PTR_LOAD((u32)pSectorRecs->c_memcpy_u32, Rs3dHashEntry))->c_memcpy_u32)->sub_pp, MeshDescSub), 0x44);
        rec->dl_cmd = F5_RNODE_CMD_SECTOR_GLOW;
        rec->owner = (u32)&batchCtx;
        rec->sector_recs_end = (u32)&pSectorRecs->recs[8];
        batchCtx.cmd_ptr = cmd;
        batchCtx.count = counts[i];
        for (j = 0; j < counts[i]; j++) {
            SithAiDangerAlertFlags *src = (SithAiDangerAlertFlags *)&((u8 *)buf)[bins[i][j]];
            c_memcpy(cmd, src, (src->msecNextUpdate & 0x3F000000) >> 22);
            cmd->flags_u32 &= ~0x20;
            cmd = (SithAiDangerAlertFlags *)&((u8 *)cmd)[(cmd->msecNextUpdate & 0x3F000000) >> 22];
        }
        g_dl_cam_near_z = pSectorParams->cam_near_z;
        g_dl_cam_far_z = pSectorParams->cam_far_z;
        g_dl_persp_z_coef = 1.0015f;
        g_dl_persp_z_bias = -30.0225f;
        node_pending_pair_clear(rec);
        record_emit_driver(rec);
    }

    heap_free(buf);
    for (i = 0; i < 8; i++) {
        heap_free(bins[i]);
    }
}
/* --- member 1: glow_pos_color_arc_segment_emit --- */


void glow_pos_color_arc_segment_emit(F5_PTR_CELL(void) *ppLinkHead, Rs3dGlowArcEmitArg *pArcCtx, f32 rotAngleF, u8 *pColorBytes)
{
  SithVec3Padded out;
  SithVec3Padded pos;
  Rs3dMtxF mtx;
  s32 start;
  s32 end;
  s32 i;
  s32 first_idx;
  Rs3dGlowArcSegNode *arr;
  Rs3dGlowArcEmitRec *rec;
  read_authoritative_position(&pos);
  if (pos.z < (-0.5f))
  {
    return;
  }
  if (pos.z > 0.6f)
  {
    start = 0;
    end = 7;
  }
  else
  {
    s32 base;
    rot_matrix_angle_fill(&mtx, -rotAngleF);
    math_scalar_util_4(&mtx, &pos, &out);
    base = ((s32) (math_scalar_util_1(out.x, out.y) * 1.2732395f)) & 7;
    start = base + pArcCtx->seg_start_off;
    end = base + pArcCtx->seg_end_off;
  }
  i = start;
  arr = pArcCtx->arr;
  first_idx = i & 7;
  if (i <= end)
  {
    do
    {
      s32 idx = i & 7;
      Rs3dGlowArcSegNode *e = (Rs3dGlowArcSegNode *) ((idx * 0x44) + ((u32) arr));
      s32 next_i;
      s32 r_val;
      s32 g_val;
      F5ColorRGBA *c;
      if (i != end)
      {
        s32 tmp = i + 1;
        e->next = (u32)(&arr[tmp & 7]);
        next_i = tmp;
      }
      else
      {
        e->next = 0;
        next_i = i + 1;
      }
      r_val = (pColorBytes[1] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_r) >> 8;
      g_val = (pColorBytes[2] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_g) >> 8;
      arr[idx].c.r = r_val;
      c = &arr[idx].c;
      c->g = g_val;
      c->b = g_val;
      i = next_i;
      c->a = 0xFF;
    }
    while (i <= end);
  }
  rec = F5_PTR(Rs3dGlowArcEmitRec, pArcCtx->emit_rec_ptr);
  rec->segment_emit = (u32)(F5_PTR_LOAD(ppLinkHead, void));
  F5_PTR_STORE(ppLinkHead, void, &rec->segment_emit);
  F5_PTR_STORE((u32)rec->seg_head, Rs3dGlowArcSegNode, &pArcCtx->arr[first_idx]);
}
/* --- member 2: entry_record_construct --- */


SectorGlowEntryRec *entry_record_construct(s32 entryIdxArgCls, s32 meshSortCtxArg) {
    u8 stk_buf[64];
    SectorGlowEntryRec *rec;
    u8 hmtId;
    SectorGlowAnimRow *row;
    F5_PTR_CELL(Rs3dHashEntry) *obj;

    rec = (SectorGlowEntryRec *)heap_alloc(0x240, 0);
    mem_zero_dcache(rec, 0x240);
    rec->idx = (s8)entryIdxArgCls;
    row = &rs3d_lo_table_row_table[entryIdxArgCls];
    if (row->flags & 1) {
        hmtId = 2;
        if (!(g_game_options_flags & 0x100)) {
            hmtId = row->val;
        }
        sprintf(stk_buf, &g_sky_hmt_path_fmt, hmtId);
        walk_hmt_member_records(stk_buf, 0, 0x3D0000, hmt_member_tex_rgb_expand_if_mode);
        obj = rs3d_name_hash_lookup(&g_sky_model_name);
        F5_PTR_STORE(&(rec->obj), F5_PTR_CELL(F5_PTR_CELL(MeshDescRoot)), obj);
        (F5_PTR_LOAD((u32)((MeshDescMid *)(F5_PTR_LOAD(obj, Rs3dHashEntry))->c_memcpy_u32)->sub_pp, MeshDescSub))->flags |= 1;
        mesh_sector_cmd_sort_emit(F5_PTR(void, meshSortCtxArg), rec);
    }
    if (row->flags & 2) {
        rec->geom = jitter_fx_geom_build();
    }
    return rec;
}
/* --- member 3: glow_trail_transform_build_then_emit --- */
/* @rodata_f32 0x3f800000=kGlowTrailTransform_UnityAxisScale */

void glow_trail_transform_build_then_emit(s32 glowCtxArgCls, s32 fxSrcRecPtr) {
    f32 rotAngleFVal;
    s32 fxTintHandleVal;
    s32 transformBlockPtrVal;
    void *srcMeshBlockPtr;
    void *tblRowPtrVal;

    if ((F5_PTR(SectorGlowEntryRec, fxSrcRecPtr)->glow_active) != 0) {
        srcMeshBlockPtr = (F5_PTR_LOAD((fxSrcRecPtr), void));
        if (srcMeshBlockPtr != NULL) {
            tblRowPtrVal = (*(u8 *)&(F5_PTR(SectorGlowEntryRec, fxSrcRecPtr)->idx) * 0x14) + ((u8 *)rs3d_lo_table_row_table);
            rotAngleFVal = time_accum_f * ((SectorGlowAnimRow *)tblRowPtrVal)->rot_speed;
            transformBlockPtrVal = ((MeshPart *)srcMeshBlockPtr)->xform_block + 4;
            sincos_rotate_buffer_apply(transformBlockPtrVal, -90.0f);
            rot_matrix_angle_scaled_call(transformBlockPtrVal, rotAngleFVal);
            matrix_scale_mul(transformBlockPtrVal, 1.0f, ((SectorGlowAnimRow *)tblRowPtrVal)->scale_y, 1.0f);
            vec3_add_inplace(transformBlockPtrVal, F5_PTR(F5Vec3f, motion_cull_ctx_pp)->x, F5_PTR(F5Vec3f, motion_cull_ctx_pp)->y, F5_PTR(F5Vec3f, motion_cull_ctx_pp)->z + ((SectorGlowAnimRow *)tblRowPtrVal)->z_offset);
            glow_pos_color_arc_segment_emit(F5_PTR(void, glowCtxArgCls), F5_PTR(void, fxSrcRecPtr), rotAngleFVal, tblRowPtrVal);
        }
        fxTintHandleVal = F5_PTR(SectorGlowEntryRec, fxSrcRecPtr)->geom;
        if (fxTintHandleVal != 0) {
            fx_position_tint_update(fxTintHandleVal, glowCtxArgCls);
        }
    }
}

/* --- member 4: hmt_member_tex_rgb_expand_if_mode --- */

void hmt_member_tex_rgb_expand_if_mode(s32 texDataWord) {
    if (((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags & 4) {
        if (g_sith_mempakExpansionEnabled == 0) {
            tex_rgb_expand_copy(texDataWord);
        }
    }
}
