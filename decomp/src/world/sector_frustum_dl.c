/* MATCHING TIER-1 GROUP TU (9 fns): wrld_params_ctx_construct + mesh_entry_vertex_load + dl_face_packet_emit + tile_slot_release_notify + select_sector_resolution + sector_portal_tint_build + is_world_sphere_in_view_frustum + wpctx_mask_bit_clear_count_inc + world_view_params_init
   union 0x4101e4f0..0x410208c4 (9172 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "types.h"
#include "sith_types.h"
#include "f5_shared_types.h"

/* --- member 0 (head): wrld_params_ctx_construct --- */

extern void * heap_alloc(u32, u16);
extern f32 matrix_identity_init();
extern void mem_zero_dcache();
extern void mem_fill_byte_fast();
extern s32 fmt_snprintf();
extern void *res_load_by_name();
extern void *paged_res_ctx_construct();
extern s32 tile_ctx_construct();
extern void world_view_params_init();
typedef struct {
    u8 pad0[0xB];
    u8 alt_mode_flag;
} GlobalCfg;
extern void node_pending_pair_clear(void *ctx_ptr);
extern void record_emit_driver(void *arg0);
extern GlobalCfg g_engine_game_state;
extern u32 world_ptr;
extern u32 mode_desc_tbl_pp;
extern s32 wp_ctx_ptr;
extern s32 g_level_wrld_path_fmt;
extern s32 g_level_vert_path_fmt;
extern s32 g_level_norm_path_fmt;
extern s32 g_level_esrf_path_fmt;
extern s32 g_level_sect_path_fmt;
extern s32 g_level_port_path_fmt;
extern s32 g_level_plst_path_fmt;

extern void heap_free(void *ptr);
extern u8 drive_ring_post_read(void *async_reply, s32 fd, s32 offset, s32 size, void *buf);
extern void scene_mutex_lock(void);
extern void scene_mutex_unlock(void);
extern void dl_face_packet_emit(Rs3dDlFaceEmitCtx *pFaceCtx, u32 **ppDlOutWord, u32 faceFlagsWord, s32 *pFaceCountWord, u8 *pOutFlagType4Byte, u8 *pOutFlagHiByte, s32 vertSlotIdxWord);
extern void wpctx_mask_bit_clear_count_inc(Rs3dWpMaskClearCtx *ctx, u16 idx);
extern u8 g_gfx_lowres_mode_flag;
extern u32 g_mesh_face_idx_cursor;
extern F5Ptr32 g_mesh_vtx_color_uv_buf;
extern F5Ptr32 g_mesh_vtx_idx_buf;
extern u32 thread_raw2_table[64];
extern s32 g_dl_packet_staging_buf_a;
extern s32 g_dl_packet_staging_buf_b;
extern u16 sithSurface_getDefaultMaterialIndex(s32 *);
extern s32 sithSurface_GetFaceGeoMode(s32 *);
extern void desc_chunk_list_append(EngineGameState *);
extern f32 fabsf(f32);
extern void math_scalar_util_4();
extern f32 __cosf(f32);
extern f32 math_sin(f32);
extern F5_RET_ABI(u16, s32) containing_sector_index_resolve(F5Vec3f *, u16);
extern void screen_tint_flash_render(s16 *);
extern void plain_rect_entry_append(s16 *, f32, f32, f32, f32);
extern void colored_rect_entry_append(s16 *, f32, f32, f32, f32, u8 *);
extern s32 entry_sphere_overlap_test(Rs3dSector *);
extern s32 rom_block_cache_fetch_lru(s32, u16);
extern void sector_tile_window_update(Rs3dSectorCtx *, u16);
extern void sector_portal_tint_build(WpCtx *pPortalObj, u8 *pTintOutBytes, s32 *pTintOutWordA, s32 *pTintOutWordB, u8 tintModeFlagByte);
extern s32 sector_portal_in_frustum(s32, void *, u16 *, FrustumRectF *);
extern void sector_queue_link_propagate(u32, s32, s32);
extern s32 sector_queue_best_slot_pick(s32);
extern s32 sector_queue_slot_remove(s32);
extern s32 sector_queue_slot_alloc(void);
extern void sector_portal_chain_build(Rs3dSectorCtx *, u16, s32, s32);
extern void sithCog_SectorSendMessageEx(Rs3dSector *, s32, s32, s32, s32, s32, s32);
extern Rs3dDisplayCfg canvas_display_mode_cfg_block;
extern Rs3dSectorResModeEntry rs3d_lo_table_row_table[];
extern s32 g_sector_portal_queue[];
extern f32 sector_resolution_float_table[];
extern u64 sector_resolution_table[];
extern u64 sector_resolution_table_first[];
extern u64 sector_resolution_table_second[];
extern u32 mode_cell_ptr;
extern f32 g_cam_proj_cot_half_fov;
extern u8 g_sithCamera_bUseRigCamera;
extern F5_PTR_CELL(F5Vec3f) motion_cull_ctx_pp;
extern F5_PTR_CELL(s8) g_sithRender_pActiveCameraCtx;
extern u8 g_sith_mempakExpansionEnabled;
extern f32 g_cam_proj_aspect_scale;
extern u32 g_sector_visible_bitset[];
extern u8 sector_resolution_table_third[];
extern FrustumRectF sithRender_aSectorClipRects[];
extern u16 sector_resolution_table_fourth[];
extern u64 g_sector_queue_slot_mask;
extern FrustumRectF rs3d_lo_rect4_table[];
extern FrustumRectF sector_resolution_rects[];
extern F5_PTR_CELL(ModeTableEntry) player_ctrl_ptr;
extern f32 time_accum_f;
extern f32 coldtbl_ratio_scale_f32(f32);

WpCtx *wrld_params_ctx_construct(u32 arg_ctx, u8 res_mode)
{
  WpCtx *wp_ctx;
  u32 load_result;
  u32 *slab_cursor;
  s32 slab_count;
  s32 n_entries;
  u8 path_buf[64];
  u16 size_shift_src;

  wp_ctx = (WpCtx *)heap_alloc(sizeof(WpCtx), 0);
  mem_zero_dcache(wp_ctx, sizeof(WpCtx));
  wp_ctx->free_cnt = 0x180;
  wp_ctx_ptr = (s32)wp_ctx;
  fmt_snprintf(path_buf, &g_level_wrld_path_fmt, res_mode);
  load_result = (u32)res_load_by_name(path_buf);
  wp_ctx->wp08ca0_or_res_count_ptr = load_result;
  world_view_params_init(arg_ctx);
  load_result = (u32)heap_alloc((u32)F5_PTR(WpWrldHeader, wp_ctx->wp08ca0_or_res_count_ptr)->render_entry_count * 0xc, 0);
  slab_cursor = &wp_ctx->entries;
  size_shift_src = ((ModeTableEntry *)mode_desc_tbl_pp)->tex_atlas_kb;
  slab_count = 0;
  wp_ctx->render_entries = load_result;
  ((WorldCtx *)world_ptr)->atlas_ctx = (u32)paged_res_ctx_construct(wp_ctx, res_mode, (u32)size_shift_src << 10);
  fmt_snprintf(path_buf, &g_level_vert_path_fmt, res_mode);
  wp_ctx->verts = (u32)res_load_by_name(path_buf);
  fmt_snprintf(path_buf, &g_level_norm_path_fmt, res_mode);
  wp_ctx->normals = (u32)res_load_by_name(path_buf);
  fmt_snprintf(path_buf, &g_level_esrf_path_fmt, res_mode);
  wp_ctx->surfaces = (u32)res_load_by_name(path_buf);
  fmt_snprintf(path_buf, &g_level_sect_path_fmt, res_mode);
  wp_ctx->sectors = (u32)res_load_by_name(path_buf);
  fmt_snprintf(path_buf, &g_level_port_path_fmt, res_mode);
  wp_ctx->portals = (u32)res_load_by_name(path_buf);
  fmt_snprintf(path_buf, &g_level_plst_path_fmt, res_mode);
  wp_ctx->portal_lists = (u32)res_load_by_name(path_buf);
  mem_zero_dcache(&wp_ctx->render_head, 0x34);
  matrix_identity_init(wp_ctx->render_mtx);
  do {
    u32 slab = (u32)heap_alloc(0x6600, 0);
    *slab_cursor = slab;
    mem_zero_dcache(slab, 0x6600);
    slab_count--;
    slab_cursor++;
  } while (-1 < slab_count);
  mem_fill_byte_fast(wp_ctx->slots, 0xff, sizeof(wp_ctx->slots));
  load_result = (u32)heap_alloc(F5_PTR(WpWrldHeader, wp_ctx->wp08ca0_or_res_count_ptr)->vert_count * 2, 0);
  n_entries = F5_PTR(WpWrldHeader, wp_ctx->wp08ca0_or_res_count_ptr)->vert_count;
  wp_ctx->vert_vis_slots = load_result;
  mem_zero_dcache(load_result, n_entries * 2);
  wp_ctx->tile_pool_buf = (u32)heap_alloc(0x960, 0);
  wp_ctx->rom_cache = tile_ctx_construct(0x14);
  wp_ctx->render_cursor = (u32)&wp_ctx->render_head;
  wp_ctx->tint_base_r = 0xff;
  wp_ctx->tint_base_g = 0xff;
  wp_ctx->tint_base_b = 0xff;
  wp_ctx->tint_a = 0xff;
  wp_ctx->tint_scale = 0.0f;
  return wp_ctx;
}

/* --- member 1: mesh_entry_vertex_load --- */
/* MATCHING TIER-1 C FUNCTION: mesh_entry_vertex_load (profile=gcc295_w32_o2_r4k_asn64) */

typedef struct {
    u32 next;
    u32 pad_04;
    F5Ptr32 prims;
    u32 prim_count;
} SubInfo;

typedef struct {
    u32 pad_00;
    u32 next_slot;
    u32 flags;
    u32 render_flags;
    u32 pad10[4];
    union {
        struct {
            F5Ptr32 mesh_chunk;
            F5Ptr32 verts;
            u32 pad28[7];
        } s;
        F5Ptr32 raw[9];
    } u;
} Node;

typedef struct {
    u16 flags;
    u16 first_surf;
    u8 surf_count;
    u8 pad5[9];
    u16 first_vtx;
    u8 pad10[2];
    u16 pnts_off_lo;
    u16 vtx_cnt_flags;
    u8 pad16[0x2A];
} MeshEntry;

typedef struct {
    u32 pad0[3];
    u32 color_uv_off_u16;
} FileHeader;

typedef struct {
    u8 pad0[0x1570];
    s32 pnts_handle;
    s32 gsrf_handle;
} StreamCtx;

typedef struct {
    F5Ptr32 wrld_hdr;
    F5Ptr32 verts;
    u32 pad8[2];
    F5Ptr32 sectors;
    u32 pad14[0x15];
    F5Ptr32 entry_slabs[2];
    u32 pad70;
    u16 slots[0x900];
    u32 mask_words[12];
    u32 pad12A4;
    F5Ptr32 dyn_task_ctx;
    u16 pad12AC[7];
    u16 free_cnt;
} MeshMgr;

s32 mesh_entry_vertex_load(MeshMgr *mgr, u16 idx) {
    s32 counts[16];
    u32 slots[16];
    void *bufs[16];
#ifdef PC_PORT
    /* N64 stack lives in 32-bit KSEG0 RDRAM so (u32)&info[i] round-trips; on 64-bit PC
     * host stacks sit above 4 GiB, so allocate info on the 32-bit guest heap instead. */
    SubInfo *info = 0;
#else
    SubInfo info[4];
#endif
    Node *nodes[16];
    u8 flag0;
    u8 flag1;
    MeshEntry *entry;
    u32 vtx_cnt;
    u32 vtx_idx_bytes;
    u32 vtx_bytes;
    u32 i;
    u32 base_off;
    u32 slab;
    u32 slab2;

    entry = &F5_PTR(MeshEntry, mgr->sectors)[idx];
    vtx_cnt = entry->vtx_cnt_flags & 0x1FFF;
    if ((vtx_cnt == 0) || (entry->surf_count == 0)) {
        mgr->slots[idx] = 0xFFFF;
        return 1;
    }

#ifndef PC_PORT
    /* On N64 info is stack-allocated above; on PC it is allocated and zeroed below. */
    mem_zero_dcache(info, 0x20);
#endif
    vtx_idx_bytes = vtx_cnt * 2;
    vtx_bytes = vtx_cnt * 6;
    g_mesh_vtx_color_uv_buf = (F5Ptr32)(u32)heap_alloc(vtx_idx_bytes + vtx_bytes + 0x10, 0);
    if (g_mesh_vtx_color_uv_buf == 0) {
        return 0;
    }
#ifdef PC_PORT
    /* Guest-heap allocation counterpart to N64 stack SubInfo info[4] (see declaration above). */
    info = F5_PTR(SubInfo, heap_alloc(0x20, 0));
    if (info == 0) {
        heap_free((void *)g_mesh_vtx_color_uv_buf);
        return 0;
    }
    mem_zero_dcache(info, 0x20);
#endif

    g_mesh_vtx_idx_buf = (F5Ptr32)(((u32)g_mesh_vtx_color_uv_buf + vtx_bytes + 0xF) & ~0xFU);
    slab = 0;

    for (i = 0; i < 2; i++) {
        u32 word = 0;
        u32 bit;
        for (bit = 0; bit < 0x180; bit++) {
            if ((bit & 0x1F) == 0) {
                word = mgr->mask_words[bit >> 5];
                if (word == 0xFFFFFFFFU) {
                    bit += 0x1F;
                    continue;
                }
            }
            if (!(word & (1 << (bit & 0x1F)))) {
                break;
            }
        }
        slots[i] = (u16)bit;
        mgr->mask_words[bit >> 5] |= 1 << (bit & 0x1F);
        mgr->free_cnt--;
    }

    base_off = entry->pnts_off_lo | ((entry->vtx_cnt_flags & 0x8000) << 1);
    drive_ring_post_read(0, F5_PTR(StreamCtx, mgr->dyn_task_ctx)->pnts_handle, base_off * 2, vtx_idx_bytes, (void *)g_mesh_vtx_idx_buf);
    drive_ring_post_read(0, F5_PTR(StreamCtx, mgr->dyn_task_ctx)->pnts_handle, (F5_PTR(FileHeader, mgr->wrld_hdr)->color_uv_off_u16 + (base_off * 3)) * 2, vtx_bytes, (void *)g_mesh_vtx_color_uv_buf);
    drive_ring_post_read(0, F5_PTR(StreamCtx, mgr->dyn_task_ctx)->gsrf_handle, entry->first_surf * 4, entry->surf_count * 4, thread_raw2_table);

    slab2 = slab;
    g_mesh_face_idx_cursor = 0;
    for (i = 0; i < 2; i++) {
        nodes[i] = &F5_PTR(Node, mgr->entry_slabs[slab2])[slots[i]];
        nodes[i]->u.s.verts = (F5Ptr32)(u32)(F5_PTR(u8, mgr->verts) + (entry->first_vtx * 6));
        nodes[i]->u.s.mesh_chunk = (F5Ptr32)(u32)&info[i];
        nodes[i]->flags = (i == 0) ? 0x41088 : 0x1088;
        nodes[i]->render_flags = 0x1005;
        if (g_gfx_lowres_mode_flag != 0) {
            nodes[i]->flags |= 0x30000000;
        }
        if (g_engine_game_state.alt_mode_flag == 0) {
            nodes[i]->flags |= 0x100;
        }
    }

    counts[1] = 0;
    counts[0] = 0;
    bufs[0] = &g_dl_packet_staging_buf_a;
    bufs[1] = &g_dl_packet_staging_buf_b;
    flag1 = 0;
    flag0 = 0;

    for (i = 0; i < entry->surf_count; i++) {
        u32 face = thread_raw2_table[i];
        u32 pass = (face >> 11) & 1;
        dl_face_packet_emit(mgr, &bufs[pass], face, &counts[pass], &flag0, &flag1, entry->first_surf + i);
    }

    for (i = 0; i < 2; i++) {
        if (counts[i] != 0) {
            info[i].prims = (F5Ptr32)(u32)((i == 0) ? &g_dl_packet_staging_buf_a : &g_dl_packet_staging_buf_b);
            info[i].prim_count = counts[i];
            if (flag0 != 0) {
                entry->flags |= 0x800;
                nodes[i]->render_flags |= 0x200;
            }
            if (flag1 != 0) {
                nodes[i]->render_flags |= 0x400;
            }
            scene_mutex_lock();
            node_pending_pair_clear(nodes[i]);
            record_emit_driver(nodes[i]);
            scene_mutex_unlock();
        } else {
            wpctx_mask_bit_clear_count_inc(mgr, (u16)slots[i]);
        }
    }

    {
        u32 has0 = (counts[0] != 0);
        u32 has1 = (counts[1] != 0);
        u32 no0 = !has0;
        u32 no1 = !has1;
        Node *n;
        if (no0 & no1) {
            mgr->slots[idx] = 0xFFFF;
        } else if (has0 & no1) {
            mgr->slots[idx] = slots[0];
            n = &F5_PTR(Node, mgr->entry_slabs[slab])[slots[0]];
            n->next_slot = 0xFFFF;
        } else if (no0 & has1) {
            mgr->slots[idx] = slots[1];
            n = &F5_PTR(Node, mgr->entry_slabs[slab])[slots[1]];
            n->next_slot = 0xFFFF;
        } else {
            mgr->slots[idx] = slots[0];
            n = &F5_PTR(Node, mgr->entry_slabs[slab])[slots[0]];
            n->next_slot = slots[1];
        }
    }
    heap_free((void *)g_mesh_vtx_color_uv_buf);
#ifdef PC_PORT
    /* Free guest-heap SubInfo allocated above (stack-resident on N64). */
    heap_free(info);
#endif
    return 1;
}

/* --- member 2: dl_face_packet_emit --- */


void dl_face_packet_emit(Rs3dDlFaceEmitCtx *pFaceCtx, u32 **ppDlOutWord, u32 faceFlagsWord, s32 *pFaceCountWord, u8 *pOutFlagType4Byte, u8 *pOutFlagHiByte, s32 vertSlotIdxWord) {
    s32 *ptr = F5_PTR(s32, pFaceCtx->vtx_slot_table) + (vertSlotIdxWord * 2);
    u32 count = (faceFlagsWord >> 13) & 0x3F;
    s32 idx;
    s32 flag;
    WpRenderEntry *rec;
    u32 rec_w0;
    u32 *out;
    s32 hi;
    s32 off_idx;
    s32 off_uv;
    s32 total_words;
    u16 *p_idx;
    ColorRgbaU8 *p_col;
    u16 *p_uv;
    u32 i;

    if (*ptr & 0x100) {
        idx = sithSurface_getDefaultMaterialIndex(ptr);
        flag = (sithSurface_GetFaceGeoMode(ptr) == 0);
    } else {
        idx = faceFlagsWord & 0x7FF;
        flag = 0;
    }
    if (idx == 0x7FF) {
        g_mesh_face_idx_cursor += count;
        return;
    }
    rec = &F5_PTR(WpRenderEntry, pFaceCtx->render_entries)[idx];
    rec_w0 = rec->b_trail_flag;
    idx = rec->tex_idx;
    if (((rec_w0 >> 15) & 7) == 4) {
        *pOutFlagType4Byte = 1;
    }
    if (rec->buf_y & 0xE00) {
        *pOutFlagHiByte = 1;
    }
    out = *ppDlOutWord;
    hi = (vertSlotIdxWord + 1) << 16;
    off_idx = count + 3;
    off_uv = off_idx + ((u32)(count + 1) >> 1);
    total_words = off_uv + count;
#ifdef PC_PORT
    /* On N64 big-endian, a 55 KB DL overflow wrote a harmless negative index into adjacent BSS;
     * on little-endian PC that overflow amplifies out of the RDRAM mirror, so bound writes here. */
    {
        u32 dlAddr = F5_PTR_ADDR(out);
        u32 dlLim = (dlAddr < 0x40070568u) ? 0xFFFFFFFFu : ((dlAddr < 0x40074568u) ? 0x40074568u : 0x40076558u);
        if (dlAddr + (u32)total_words * 4u > dlLim) {
            g_mesh_face_idx_cursor += count;
            return;
        }
    }
#endif
    out[0] = hi | 0x854;
    out[1] = (off_idx << 18) | off_uv | (total_words << 24) | 0x3000;
    out[2] = F5_PACK_MAT_NVERTS(idx, count - 2);
    if (faceFlagsWord & 0x1000) {
        out[0] = hi | 0x8D4;
    }
    if (faceFlagsWord & 0x800) {
        out[0] |= 2;
    }
    p_idx = (u16 *)(out + off_idx);
    p_uv = (u16 *)(out + off_uv);
    p_col = (ColorRgbaU8 *)(out + 3);
    i = 0;
    while (i < count) {
            DlFaceUvColor *col;
            u16 c;
            u32 m = g_mesh_face_idx_cursor;
            p_idx[i] = ((u16 *)g_mesh_vtx_idx_buf)[m] & 0x7FFF;
            col = (DlFaceUvColor *)(m * 6 + (s32)g_mesh_vtx_color_uv_buf);
            p_uv[i * 2 + 0] = col->u;
            p_uv[i * 2 + 1] = col->v;
            c = 0xFFFF;
            if (flag == 0) {
                c = col->c;
            }
            p_col[i].r = (c >> 8) | 7;
            p_col[i].g = (c >> 3) | 3;
            p_col[i].b = (c << 3) | 3;
            if (rec_w0 & 0x100) {
                p_col[i].a = (rec_w0 & 0x3F) << 2;
            } else {
                p_col[i].a = 0xFF;
            }
            i++;
            g_mesh_face_idx_cursor += 1;
    }
    *ppDlOutWord += total_words;
    *pFaceCountWord += 1;
}
/* --- member 3: tile_slot_release_notify --- */


void tile_slot_release_notify(WpCtx *ctx, u32 slot_idx) {
    u32 slot_off = slot_idx * 2;
    u16 *slots = ctx->slots;
    u16 *slot_ptr = &slots[slot_idx];
    u32 entry_idx = *slot_ptr;

    if (entry_idx != 0xFFFF) {
        u32 chained = F5_PTR(Rs3dTileReleaseEntry, ctx->entries)[entry_idx].chained_idx;
        u32 *masks;

        desc_chunk_list_append(&F5_PTR(Rs3dTileReleaseEntry, ctx->entries)[entry_idx]);
        if (chained != 0xFFFF) {
            desc_chunk_list_append(&F5_PTR(Rs3dTileReleaseEntry, ctx->entries)[chained]);
        }
        {
            u32 idx = (u16)entry_idx;
            u32 word_off = (idx >> 5) * 4;
            u32 *mp;
            u32 bit;
            u32 w;
            masks = ctx->mask_words;
            mp = &masks[idx >> 5];
            bit = 1 << (idx & 0x1F);
            w = *mp;
            *slot_ptr = 0xFFFF;
            if (w & bit) {
                *mp = w ^ bit;
                ctx->free_cnt++;
            }
        }
        if (chained != 0xFFFF) {
            u32 idx = (u16)chained;
            u32 *mp = &masks[idx >> 5];
            u32 w = *mp;
            u32 bit = 1 << (idx & 0x1F);

            if (w & bit) {
                *mp = w ^ bit;
                ctx->free_cnt++;
            }
        }
    }
    F5_PTR(Rs3dDynTask, ctx->dyn_task_ctx)->flags[slot_idx >> 3] &= ~(1 << (slot_idx & 7));
}
/* --- member 4: select_sector_resolution --- */


void *select_sector_resolution(Rs3dSectorCtx *ctx, Rs3dCamArgs *cam, F5Vec3f *camPos)
{
  F5Vec3f stk_v20;
  F5ColorRGBA stk_col60;
  u8 stk_rgbA0[3];
  FrustumRectF stk_rectE0;
  F5Vec3f stk_nrm120;
  F5Vec3f stk_pt160;
  u8 stk_rgb1A0[3];
  s32 stk_outA;
  s32 stk_outB;
  s32 hasSky;
  s32 portalFlag;
  s32 d1d6d0;
  s32 portalIdx;
  s32 orderCnt;
  f32 maxDepth;
  s32 startSec;
  s32 seenCnt;
  s32 qCnt;
  s32 curSlot;
  f32 curX0;
  f32 curX1;
  f32 curY1;
  f32 curY0;
  s32 curSec;
  s32 pCount;
  u64 mask;
  FrustumRectF *skyBox;
  F5Ptr32 *headPtr;
  F5ColorRGBA *pPortalTintColor;
  Rs3dCamOut *camOut;
  Rs3dVisBuf *visBuf;
  F5ColorRGBA *pOutA;
  F5ColorRGBA *pOutB;
  Rs3dSector *sec;
  visBuf = F5_PTR(Rs3dVisBuf, ctx->visBuf);
  if (g_sithCamera_bUseRigCamera != 0)
  {
    startSec = containing_sector_index_resolve(camPos, ctx->lastSector);
  }
  else
  {
#ifdef PC_PORT
    /* If the active camera has p_sector == NULL (detached/transition frame), subtracting
     * ctx->sectors produces a huge negative index into ctx->sectors[]; on N64 the bogus
     * pointer read did not fault, whereas on x86-64 it SIGSEGVs. Fall back to resolving
     * the containing sector from camPos. */
    if (F5_PTR_GET(player_ctrl_ptr, ModeTableEntry)->p_sector == 0)
    {
      startSec = containing_sector_index_resolve(camPos, ctx->lastSector);
    }
    else
    {
      startSec = F5_PTR(Rs3dSector, F5_PTR_GET(player_ctrl_ptr, ModeTableEntry)->p_sector) - F5_PTR(Rs3dSector, ctx->sectors);
    }
#else
    startSec = F5_PTR(Rs3dSector, F5_PTR_GET(player_ctrl_ptr, ModeTableEntry)->p_sector) - F5_PTR(Rs3dSector, ctx->sectors);
#endif
  }
  d1d6d0 = rom_block_cache_fetch_lru(ctx->fetch_lru_s32, (u16) startSec);
  ctx->skyCnt = 0;
  ctx->render_head = (F5Ptr32)0;
  headPtr = &ctx->render_head;
  *F5_PTR(s16, ((Rs3dWorldCtx *)world_ptr)->dbgBuf) = 0;
  mem_zero_dcache(F5_PTR(void, ctx->visited_masks), F5_PTR(Rs3dLevelHdr, ctx->hdr)->count4 * 2);
  mem_zero_dcache(g_sector_visible_bitset, ((F5_PTR(Rs3dLevelHdr, ctx->hdr)->numSectors >> 5) + 1) * 4);
  mem_zero_dcache(sector_resolution_table_third, F5_PTR(Rs3dLevelHdr, ctx->hdr)->numSectors);
  g_cam_proj_cot_half_fov = cam->fov * 0.008726646f;
  g_cam_proj_cot_half_fov = __cosf(g_cam_proj_cot_half_fov) / math_sin(g_cam_proj_cot_half_fov);
  {
    s32 h = (canvas_display_mode_cfg_block.screenH + canvas_display_mode_cfg_block.padTop) + canvas_display_mode_cfg_block.padBot;
    s32 num = cam->viewH * canvas_display_mode_cfg_block.screenW;
    g_cam_proj_aspect_scale = ((f32) num) / ((((f32) cam->viewW) * 1.3333334f) * ((f32) h));
  }
  curSlot = 0x40;
  g_sector_queue_slot_mask = 0ULL;
  curY1 = 1.0f;
  orderCnt = 0;
  hasSky = 0;
  seenCnt = 0;
  qCnt = 0;
  maxDepth = 0.0f;
  curX0 = -1.0f;
  curY0 = -1.0f;
  curX1 = curY1;
  curSec = startSec;
  camOut = F5_PTR(Rs3dCamOut, ((Rs3dWorldCtx *)world_ptr)->camOut);
  skyBox = &camOut->skyBox;
  skyBox->yMin = 2.0f;
  camOut->skyBox.xMin = 2.0f;
  skyBox->yMax = -2.0f;
  skyBox->xMax = -2.0f;
  pCount = 0;
  {
    Rs3dSector *s = &F5_PTR(Rs3dSector, ctx->sectors)[curSec];
    u16 pidx = s->portalIdx;
    if (pidx != 0xFFFF)
    {
      pCount = 1;
      if (!(F5_PTR(u32, ctx->portalLinks)[pidx] & 0x80000000U))
      {
        while (!(F5_PTR(u32, ctx->portalLinks)[pidx + pCount++] & 0x80000000U))
        {
        }
      }
    }
  }
  mask = (1ULL << pCount) - 1;
  sector_tile_window_update(ctx, (u16) curSec);
  ctx->lastSector = (u16) startSec;
  if ((((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags & 8) && (g_sith_mempakExpansionEnabled == 0))
  {
    mem_zero_dcache(visBuf->out, visBuf->zero_dcache_u16);
  }
  pPortalTintColor = &stk_col60;
  sec = &F5_PTR(Rs3dSector, ctx->sectors)[curSec];
  portalFlag = (sec->flags >> 1) & 1;
  pOutA = (F5ColorRGBA *)&stk_outA;
  pOutB = (F5ColorRGBA *)&stk_outB;
  sector_portal_tint_build(ctx, pPortalTintColor, pOutA, pOutB, portalFlag);
  mem_zero_dcache(ctx->visited, ((F5_PTR(Rs3dLevelHdr, ctx->hdr)->numSectors >> 5) + 1) * 4);
  ctx->visited[((u32) curSec) >> 5] |= 1 << (curSec & 0x1F);
  do
  {
    sec = &F5_PTR(Rs3dSector, ctx->sectors)[curSec];
    portalIdx = sec->portalIdx - 1;
    if (((curX0 >= curX1) | (curY0 >= curY1)) == 0)
    {
      FrustumRectF *r;
      if (g_sector_visible_bitset[((u32) curSec) >> 5] & (1 << (curSec & 0x1F)))
      {
        r = &sithRender_aSectorClipRects[sector_resolution_table_fourth[curSec]];
        if (curX0 < r->xMin)
        {
          r->xMin = curX0;
        }
        if (curY0 < r->yMin)
        {
          r->yMin = curY0;
        }
        if (r->xMax < curX1)
        {
          r->xMax = curX1;
        }
        if (r->yMax < curY1)
        {
          r->yMax = curY1;
        }
      }
      else
      {
        r = &sithRender_aSectorClipRects[seenCnt];
        sector_resolution_table_fourth[curSec] = (u16) seenCnt;
        seenCnt++;
        g_sector_visible_bitset[((u32) curSec) >> 5] |= 1 << (curSec & 0x1F);
        r->xMin = curX0;
        r->yMin = curY0;
        r->xMax = curX1;
        r->yMax = curY1;
        if (sec->flags & 0x200)
        {
          if (curX0 < skyBox->xMin)
          {
            skyBox->xMin = curX0;
          }
          if (curY0 < skyBox->yMin)
          {
            skyBox->yMin = curY0;
          }
          if (skyBox->xMax < curX1)
          {
            skyBox->xMax = curX1;
          }
          if (skyBox->yMax < curY1)
          {
            skyBox->yMax = curY1;
          }
          hasSky = 1;
        }
        visBuf->out[((u32) curSec) >> 3] |= 1 << (curSec & 7);
        if (sec->flags & 4)
        {
          if (!(sec->flags & 0x4000))
          {
            sec->flags |= 0x4000;
            sithCog_SectorSendMessageEx(sec, 0, SITHCOG_MSG_SIGHTED, 0, 0, 0, 0);
          }
        }
        if (((visBuf->bits[((u32) curSec) >> 3] >> (curSec & 7)) & 1) == 0)
        {
          stk_rgbA0[0] = sec->rgb[0] >> 2;
          stk_rgbA0[1] = sec->rgb[1] >> 2;
          stk_rgbA0[2] = sec->rgb[2] >> 2;
          colored_rect_entry_append(F5_PTR(s16, ((Rs3dWorldCtx *)world_ptr)->dbgBuf), curX0, curY0, curX1, curY1, stk_rgbA0);
          ctx->skyCnt++;
        }
        else
        {
          u16 objIdx = ctx->secToObj[curSec];
          if (objIdx != 0xFFFF)
          {
            s32 vis = 1;
            Rs3dRenderObj *obj;
            if (!(sec->flags & 0x800))
            {
              vis = entry_sphere_overlap_test(sec);
            }
            obj = &F5_PTR(Rs3dRenderObj, ctx->objs)[objIdx];
            if (vis != 0)
            {
              obj->flags &= ~8;
            }
            else
            {
              obj->flags |= 8;
            }
            visBuf->sec_vis_stamps[curSec] = visBuf->cur_sec_word;
            if (sec->flags & 2)
            {
#ifdef PC_PORT
              /* Big-endian N64 stores the low byte of the u32 alpha word at +3 (pOutA->a);
               * little-endian x86-64 stores it at offset 0 ((u8)stk_outA). */
              obj->alpha = (u8)stk_outA;
#else
              obj->alpha = pOutA->a;
#endif
              if (portalFlag != 0)
              {
                obj->col = ctx->col12B4;
              }
              else
              {
                obj->col = stk_col60;
              }
            }
            else
            {
#ifdef PC_PORT
              /* Big-endian N64 stores the low byte of the u32 alpha word at +3 (pOutB->a);
               * little-endian x86-64 stores it at offset 0 ((u8)stk_outB). */
              obj->alpha = (u8)stk_outB;
#else
              obj->alpha = pOutB->a;
#endif
              obj->col = ctx->col12B4;
            }
            if (obj->linkIdx != 0xFFFF)
            {
              Rs3dRenderObj *link = &F5_PTR(Rs3dRenderObj, ctx->objs)[obj->linkIdx];
              link->col = obj->col;
              link->flags = obj->flags;
              link->alpha = obj->alpha;
              link->order = (s8) (orderCnt++);
              link->rect = (u32)r;
              link->next = (u32)(*headPtr);
              *headPtr = (F5Ptr32)(u32)link;
            }
            if (sec->hasExtra != 0)
            {
              Rs3dRenderObj *ex = &(F5_PTR_LOAD((u32)((Rs3dWorldCtx *)world_ptr)->extraObjs, Rs3dRenderObj))[sec->extraIdx];
              ex->rect = (u32)r;
              ex->next = (u32)(*headPtr);
              *headPtr = (F5Ptr32)(u32)ex;
            }
            stk_v20.x = ((f32) sec->cx) * F5_INV_FX8_F;
            stk_v20.y = ((f32) sec->cy) * F5_INV_FX8_F;
            stk_v20.z = ((f32) sec->cz) * F5_INV_FX8_F;
            math_scalar_util_4(F5_PTR_GET(g_sithRender_pActiveCameraCtx, s8) + 0x24, &stk_v20, &stk_v20);
            stk_v20.z = (stk_v20.z * (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->v_z) + (((f32) sec->radius) * F5_INV_FX8_F);
            if (maxDepth < stk_v20.z)
            {
              maxDepth = stk_v20.z;
            }
            obj->rect = (u32)r;
            obj->next = (u32)(*headPtr);
            *headPtr = (F5Ptr32)(u32)obj;
          }
        }
        if (sec->flags & 0x80)
        {
          plain_rect_entry_append(F5_PTR(s16, ((Rs3dWorldCtx *)world_ptr)->dbgBuf), curX0, curY0, curX1, curY1);
        }
        else
        {
          while (mask != 0)
          {
            u64 prev;
            u32 nextSec;
            u32 link;
            portalIdx++;
            prev = mask;
            mask >>= 1;
            if ((prev & 1ULL) == 0)
            {
              link = F5_PTR(u32, ctx->portalLinks)[portalIdx];
              if (!(link & SITH_PORTAL_BLOCKED))
              {
                nextSec = (link >> 16) & 0xFFF;
                if ((F5_PTR(Rs3dSector, ctx->sectors)[nextSec].id_s32 != 0) || (F5_PTR(Rs3dSector, ctx->sectors)[nextSec].id_u16 != 0))
                {
                  ctx->visited[nextSec >> 5] |= 1 << (nextSec & 0x1F);
                }
              }
            }
            else
            {
              link = F5_PTR(u32, ctx->portalLinks)[portalIdx];
              if (!(link & SITH_PORTAL_BLOCKED))
              {
                nextSec = (link >> 16) & 0xFFF;
                if ((F5_PTR(Rs3dSector, ctx->sectors)[nextSec].id_s32 != 0) || (F5_PTR(Rs3dSector, ctx->sectors)[nextSec].id_u16 != 0))
                {
                  ctx->visited[nextSec >> 5] |= 1 << (nextSec & 0x1F);
                }
                visBuf->out[nextSec >> 3] |= 1 << (nextSec & 7);
                if (!(link & SITH_PORTAL_HIDDEN))
                {
                  u16 *portal = &F5_PTR(u16, ctx->portals)[link & 0xFFFF];
                  f32 nx0;
                  f32 nx1;
                  f32 ny0;
                  f32 ny1;
                  if (curSec == startSec)
                  {
                    s16 *nrm = &F5_PTR(s16, (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->normals)[portal[1] * 3];
                    s16 *pt = &F5_PTR(s16, (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->verts)[portal[3] * 3];
                    stk_nrm120.x = ((f32) nrm[0]) * F5_INV_FX14_F;
                    stk_nrm120.y = ((f32) nrm[1]) * F5_INV_FX14_F;
                    stk_nrm120.z = ((f32) nrm[2]) * F5_INV_FX14_F;
                    stk_pt160.x = ((f32) pt[0]) * F5_INV_FX8_F;
                    stk_pt160.y = ((f32) pt[1]) * F5_INV_FX8_F;
                    stk_pt160.z = ((f32) pt[2]) * F5_INV_FX8_F;
                    if (fabsf(((stk_nrm120.x * (F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->x - stk_pt160.x)) + (stk_nrm120.y * (F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->y - stk_pt160.y))) + (stk_nrm120.z * (F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->z - stk_pt160.z))) < 0.008f)
                    {
                      ny0 = -1.0f;
                      ny1 = 1.0f;
                      nx0 = -1.0f;
                      nx1 = 1.0f;
                      goto do_clip;
                    }
                  }
                  if (sector_portal_in_frustum(ctx->portal_list, cam->frustum, portal, &stk_rectE0) == 0)
                  {
                    continue;
                  }
                  nx1 = stk_rectE0.xMax;
                  nx0 = stk_rectE0.xMin;
                  ny0 = stk_rectE0.yMin;
                  ny1 = stk_rectE0.yMax;
                  if (((nx1 < curX0) | (ny1 < curY0)) != 0)
                  {
                    continue;
                  }
                  if (((curX1 < nx0) | (curY1 < ny0)) != 0)
                  {
                    continue;
                  }
                  do_clip:
                  if (nx0 < curX0)
                  {
                    nx0 = curX0;
                  }

                  if (ny0 < curY0)
                  {
                    ny0 = curY0;
                  }
                  if (curX1 < nx1)
                  {
                    nx1 = curX1;
                  }
                  if (curY1 < ny1)
                  {
                    ny1 = curY1;
                  }
                  {
                    s32 slot = sector_resolution_table_third[nextSec];
                    if (slot != 0)
                    {
                      FrustumRectF *qr = &rs3d_lo_rect4_table[slot];
                      if (nx0 < qr->xMin)
                      {
                        qr->xMin = nx0;
                      }
                      if (ny0 < qr->yMin)
                      {
                        qr->yMin = ny0;
                      }
                      if (qr->xMax < nx1)
                      {
                        qr->xMax = nx1;
                      }
                      if (qr->yMax < ny1)
                      {
                        qr->yMax = ny1;
                      }
                    }
                    else
                    {
                      slot = sector_queue_slot_alloc();
                      sector_resolution_table_third[nextSec] = (u8) (slot + 1);
                      sec = &F5_PTR(Rs3dSector, ctx->sectors)[nextSec];
                      g_sector_portal_queue[qCnt++] = (nextSec << 16) | slot;
                      stk_v20.x = (((f32) sec->cx) * F5_INV_FX8_F) - camPos->x;
                      stk_v20.y = (((f32) sec->cy) * F5_INV_FX8_F) - camPos->y;
                      stk_v20.z = (((f32) sec->cz) * F5_INV_FX8_F) - camPos->z;
                      sector_resolution_rects[slot].xMin = nx0;
                      sector_resolution_rects[slot].yMin = ny0;
                      sector_resolution_rects[slot].xMax = nx1;
                      sector_resolution_rects[slot].yMax = ny1;
                      sector_resolution_table[slot] = (sector_resolution_table_first[slot] = 0ULL);
                      sector_resolution_float_table[slot] = ((stk_v20.x * stk_v20.x) + (stk_v20.y * stk_v20.y)) + (stk_v20.z * stk_v20.z);
                      sector_portal_chain_build(ctx, sec->portalIdx, d1d6d0, ((nextSec << 16) | (qCnt << 8)) | slot);
                      sector_queue_link_propagate(nextSec, qCnt, slot);
                    }
                  }
                }
              }
            }
          }

        }
      }
    }
    if (sector_queue_slot_remove(curSlot) != 0)
    {
      break;
    }
    {
      s32 *best = &g_sector_portal_queue[sector_queue_best_slot_pick(qCnt)];
      curSec = *best;
      curSlot = curSec & 0x3F;
      qCnt--;
      mask = sector_resolution_table_second[curSlot];
      curX0 = sector_resolution_rects[curSlot].xMin;
      curY0 = sector_resolution_rects[curSlot].yMin;
      curX1 = sector_resolution_rects[curSlot].xMax;
      curY1 = sector_resolution_rects[curSlot].yMax;
      curSec = ((u32) curSec) >> 16;
      sector_resolution_table_third[curSec] = 0;
      *best = g_sector_portal_queue[qCnt];
    }
  }
  while (1);
  (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->max_depth = maxDepth;
  camOut->hasSky = (s8) hasSky;
  if (hasSky != 0)
  {
    Rs3dSectorResModeEntry *me = rs3d_lo_table_row_table;
    u8 mflags = me[mode_cell_ptr].flags;
    if (mflags & 1)
    {
      camOut->skyMin = (s32) ((2.0f * skyBox->xMin) - 1.35f);
      camOut->skyMax = (s32) ((2.0f * skyBox->xMax) + 1.35f);
      if (camOut->skyMin < (-2))
      {
        camOut->skyMin = -2;
      }
      if (camOut->skyMax >= 3)
      {
        camOut->skyMax = 2;
      }
    }
    if (mflags & 2)
    {
      stk_rgb1A0[0] = 0;
      stk_rgb1A0[1] = 0;
      stk_rgb1A0[2] = 0;
      colored_rect_entry_append(F5_PTR(s16, ((Rs3dWorldCtx *)world_ptr)->dbgBuf), camOut->skyBox.xMin, camOut->skyBox.yMin, camOut->skyBox.xMax, camOut->skyBox.yMax, stk_rgb1A0);
    }
  }
  screen_tint_flash_render(F5_PTR(s16, ((Rs3dWorldCtx *)world_ptr)->dbgBuf));
  return ctx->retBase;
}
/* --- member 5: sector_portal_tint_build --- */


void sector_portal_tint_build(WpCtx *pPortalObj, u8 *pTintOutBytes, s32 *pTintOutWordA, s32 *pTintOutWordB, u8 tintModeFlagByte) {
    u8 col[3];


    pPortalObj->tint_r = (u8)((f32)pPortalObj->tint_base_r * pPortalObj->tint_scale);
    pPortalObj->tint_g = (u8)((f32)pPortalObj->tint_base_g * pPortalObj->tint_scale);
    pPortalObj->tint_b = (u8)((f32)pPortalObj->tint_base_b * pPortalObj->tint_scale);

    col[0] = 0xA5;
    col[1] = 0xD2;
    col[2] = 0xFF;

    pTintOutBytes[0] = (u8)((f32)(col[0] * pPortalObj->tint_r) * F5_INV_U8_F);
    pTintOutBytes[1] = (u8)((f32)(col[1] * pPortalObj->tint_g) * F5_INV_U8_F);
    pTintOutBytes[2] = (u8)((f32)(col[2] * pPortalObj->tint_b) * F5_INV_U8_F);
    pTintOutBytes[3] = 0xFF;

    if (tintModeFlagByte != 0) {
        pPortalObj->tint_r = (u8)((f32)pPortalObj->tint_r * ((f32)col[0] * F5_INV_U8_F));
        pPortalObj->tint_g = (u8)((f32)pPortalObj->tint_g * ((f32)col[1] * F5_INV_U8_F));
        pPortalObj->tint_b = (u8)((f32)pPortalObj->tint_b * ((f32)col[2] * F5_INV_U8_F));
    }

    *pTintOutWordA = (s32)((math_sin(time_accum_f * 0.5f) * 0.035f + (*(f32 *)&((ModeTableEntry *)mode_desc_tbl_pp)->math_sin_u8)) * 255.0f);

    switch (mode_cell_ptr) {
        case LEVEL_ID_INFERNAL:
        case LEVEL_ID_AETHERIUM:
            *pTintOutWordB = (s32)(math_sin(time_accum_f * 0.6f) * 55.0f + 128.0f);
            break;
        case LEVEL_ID_VOLCANO:
        case LEVEL_ID_TEMPLE:
            *pTintOutWordB = (s32)(math_sin(time_accum_f * 1.2f) * 90.0f + 128.0f);
            break;
        default:
            *pTintOutWordB = (s32)(math_sin(time_accum_f * 0.6f) * 45.0f + 60.0f);
            break;
    }
}
/* --- member 6: is_world_sphere_in_view_frustum --- */
/* @rodata_f32 0xbf800000=kRodata_is_world_sphere_in_view_frustum_neg_one_f32 0x3f800000=kRodata_is_world_sphere_in_view_frustum_one_f32 */


s32 is_world_sphere_in_view_frustum(f32 *worldPosVec, f32 radiusFloat) {
    SithVec3Padded projectedPosVec;
    f32 inv_z;
    f32 px, py;
    WpCtx *wp;
    WpViewCtx *cam;

    cam = F5_PTR(WpViewCtx, g_sithRender_pActiveCameraCtx);
    math_scalar_util_4(cam->view_mtx, worldPosVec, &projectedPosVec);
    wp = F5_PTR(WpCtx, wp_ctx_ptr);
    projectedPosVec.x *= wp->v_z;
    projectedPosVec.y *= wp->v_z;
    projectedPosVec.z *= wp->v_z;
    if (projectedPosVec.z + radiusFloat > 0.0f && projectedPosVec.z < wp->max_depth + radiusFloat) {
        if (projectedPosVec.z < F5_PTR(WpViewCtx, g_sithRender_pActiveCameraCtx)->near_z) {
            projectedPosVec.z = F5_PTR(WpViewCtx, g_sithRender_pActiveCameraCtx)->near_z;
        }
        inv_z = g_cam_proj_cot_half_fov / projectedPosVec.z;
        radiusFloat *= inv_z;
        py = projectedPosVec.y * inv_z;
        if (py + radiusFloat < -1.0f) {
            return 0;
        }
        if (py - radiusFloat > 1.0f) {
            return 0;
        }
        px = projectedPosVec.x * inv_z * g_cam_proj_aspect_scale;
        if (px + radiusFloat < -1.0f) {
            return 0;
        }
        if (px - radiusFloat > 1.0f) {
            return 0;
        }
        return 1;
    }
    return 0;
}

/* --- member 7: wpctx_mask_bit_clear_count_inc --- */
   

void wpctx_mask_bit_clear_count_inc(Rs3dWpMaskClearCtx *ctx, u16 idx) {
    u32 i = idx; if (ctx->mask_words[i >> 5] & (1 << (i & 0x1F))) {
        ctx->mask_words[i >> 5] ^= (1 << (i & 0x1F));
        ctx->count++;
    }
}

/* --- member 8: world_view_params_init --- */
/* @rodata_f32 0x42340000=kRodata_world_view_params_init_45_f32 0x42f00000=kRodata_world_view_params_init_120_f32 0x3f800000=kRodata_world_view_params_init_one_f32 0x41000000=kRodata_world_view_params_init_8_f32 0x42fde800=kRodata_world_view_params_init_126p953_f32 */


void world_view_params_init(WpViewCtx *viewObjPtr) {
    f32 v;
    f32 clamped;
    WpCtx *wp;

    mem_zero_dcache(viewObjPtr, sizeof(WpViewCtx));
    viewObjPtr->screen_w = canvas_display_mode_cfg_block.screenW;
    viewObjPtr->screen_h = canvas_display_mode_cfg_block.screenH;
    viewObjPtr->half_w = (s16)canvas_display_mode_cfg_block.screenW >> 1;
    viewObjPtr->half_h = (s16)canvas_display_mode_cfg_block.screenH >> 1;
    viewObjPtr->aspect_ratio = coldtbl_ratio_scale_f32(45.0f);
    wp = F5_PTR(WpCtx, wp_ctx_ptr);
    v = 120.0f / F5_PTR(WpWrldHeader, wp->wp08ca0_or_res_count_ptr)->fov_scale;
    clamped = 1.0f;
    if (!(v < 1.0f)) {
        if (8.0f < v) {
            clamped = 8.0f;
        } else {
            clamped = v;
        }
    }
    wp->v_z = clamped;
    viewObjPtr->far_z = 126.953125f;
    matrix_identity_init(viewObjPtr->view_mtx);
}

