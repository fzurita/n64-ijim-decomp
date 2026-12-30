/* MATCHING TIER-1 GROUP TU (2 fns): grid_node_constructor + tile_blend_op_dispatch
   union 0x410acd10..0x410ad388 (1656 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"

/* --- member 0 (head): grid_node_constructor --- */


 /* 0xC */

 /* 0x28 */

 /* 0xC */

 /* 0x34 */

 /* 0x44 */

 /* 0x10 */

 /* 0xB4 */

 /* 0x40 */

 /* 0x40 */

extern void *heap_alloc(u32 size, u16 flags);
extern void mem_zero_dcache();
extern s32 sprintf(char *arg0, char *arg1, ...);
extern s32 tex_desc_relay(TexNameBuf *arg0, TexDesc *arg1);
extern void c_memcpy(void *arg0, void *arg1, s32 arg2);
extern void node_pending_pair_clear(RenderNode *ctx_ptr);
extern f32 matrix_identity_init(void *arg0);
extern void tile_blend_op_dispatch();

extern u8 g_gfx_grid_name_prefix_char;
extern char g_gfx_grid_tile_name_fmt[];

extern u32 texmat_table;
extern u32 inst_rec_tbl;

GridNode *grid_node_constructor(char *blendParam0Word, char *blendParam1Word, s32 blendFlagsWord, s16 widthWord, s16 heightWord, s16 tileWidthWord, s16 tileHeightWord, void *pTileIdsBuf) {
    TexDesc td;
    TexNameBuf tnb;
    GridNode *node;
    MeshBatchPoolHdr *batchPool;
    GridNodeMtxLink *mtxLink;
    RenderNode *renderNode;
    GfxMatrixListNode *mtxListNode;
    s32 i;
    s32 x;
    s32 y;
    F5Vec3f *v;
    Quad *q;
    f32 fy;
    f32 fx;

    node = heap_alloc(sizeof(GridNode), 0);
    mem_zero_dcache(node, sizeof(GridNode));
    node->width = widthWord;
    node->height = heightWord;
    node->tile_w = tileWidthWord;
    node->tile_h = tileHeightWord;
    node->cols = widthWord / tileWidthWord;
    node->rows = heightWord / tileHeightWord;
    node->num_tiles = node->cols * node->rows;
    node->vtx_cols = node->cols + 1;
    node->vtx_rows = node->rows + 1;
    node->num_verts = node->vtx_cols * node->vtx_rows;

    node->verts = (u32)(heap_alloc(node->num_verts * sizeof(F5Vec3f), 0));
    node->quads = (u32)(heap_alloc(node->num_tiles * sizeof(Quad), 0));
    node->tile_ids = (u32)(heap_alloc(node->num_tiles * sizeof(u16), 0));

    mem_zero_dcache(&td, 0x38);
    mem_zero_dcache(&tnb, 0x14);

    if (blendParam0Word != 0) {
        for (i = 0; i < node->num_tiles; i++) {
            td.tile_w = node->tile_w;
            td.tile_h = node->tile_h;
            td.name_ptr = (u32)tnb.name;
            td.flags = blendFlagsWord | 2;
            F5_PTR_STORE(&td.pixels, GridNode, node);
            td.aux_pixels = (u32)node;
            td.mip_count = 1;
            sprintf(tnb.name, g_gfx_grid_tile_name_fmt, g_gfx_grid_name_prefix_char, i);
            F5_PTR(u16, node->tile_ids)[i] = tex_desc_relay(&tnb, &td);
        }
    } else {
        c_memcpy(F5_PTR(void, node->tile_ids), pTileIdsBuf, node->num_tiles * 2);
    }

    v = F5_PTR(F5Vec3f, node->verts);
    fy = -((f32)node->vtx_rows * 0.5f) + 0.5f;
    for (y = 0; y < node->vtx_rows; y++, fy += 1.0f) {
        fx = -((f32)node->vtx_cols * 0.5f) + 0.5f;
        for (x = 0; x < node->vtx_cols; x++, fx += 1.0f) {
            v->x = fx;
            v->y = fy;
            v->z = 0.0f;
            v++;
        }
    }

    batchPool = &node->batch_hdr;
    renderNode = &node->render_node;
    mtxLink = &node->mtx_link;
    mtxListNode = &node->mtx_list_node;
    batchPool->items = node->quads;
    batchPool->count = node->num_tiles;
    node_pending_pair_clear(renderNode);
    renderNode->owner = (u32)batchPool;
    renderNode->verts = node->verts;
    renderNode->dl_cmd = F5_RNODE_CMD_HOB_SUBMESH;
    renderNode->flags = 1;
    renderNode->color.r = 0xFF;
    renderNode->color.g = 0xFF;
    renderNode->color.b = 0xFF;
    renderNode->color.a = 0xFF;
    matrix_identity_init(mtxLink->mtx);
    mtxListNode->matrix_buf_or_pal_item_ptr = (u32)mtxLink;
    mtxLink->link_ptr_0 = (u32)(renderNode);

    q = (F5_PTR_LOAD(&node->quads, Quad));
    for (y = 0; y < node->rows; y++) {
        for (x = 0; x < node->cols; x++) {
            if (blendParam1Word != 0) {
                q->dl_len_words = 0xE;
            } else {
                q->dl_len_words = 0xC;
            }
            q->cmd_word = 0x0A0C9005;
            q->tex_idx_word = F5_PACK_MAT_ONLY(F5_PTR(u16, node->tile_ids)[x + y * node->cols]);
            q->uv0 = 0;
            q->uv1 = 0;
            q->uv2 = 0;
            q->uv3 = 0x1000;
            q->uv4 = 0x1000;
            q->uv5 = 0x1000;
            q->uv6 = 0x1000;
            q->uv7 = 0;
            q->r = 0xFF;
            q->g = 0xFF;
            q->b = 0xFF;
            q->a = 0xFF;
            q->v0 = node->vtx_cols * y + x;
            q->v1 = node->vtx_cols * (y + 1) + x;
            q->v2 = node->vtx_cols * (y + 1) + x + 1;
            q->v3 = node->vtx_cols * y + x + 1;
            q++;
        }
    }

    if (blendParam0Word != 0) {
        tile_blend_op_dispatch(node, blendParam0Word, blendParam1Word, blendFlagsWord);
    }

    g_gfx_grid_name_prefix_char = (g_gfx_grid_name_prefix_char == 0x5A) ? 0x41 : (g_gfx_grid_name_prefix_char + 1);

    return node;
}
/* --- member 1: tile_blend_op_dispatch --- */


void tile_blend_op_dispatch(GridNode *node, char *src_a, char *src_b, s32 mode_flag) {
    JpegOpenCfg cfg;
    u32 info_buf;
    u32 ctx_a;
    u32 ctx_b;
    s32 row;
    s32 col;
    u16 idx;
    InstRec *inst;

    mem_zero_dcache(&cfg, 0x20);
    cfg.color_fmt = 2;
    cfg.flags_byte = 0;
    cfg.mode = 0x10;
    cfg.w = F5_U16_LO8(&node->tile_w);
    cfg.h = F5_U16_LO8(&node->tile_h);
    ctx_a = jpeg_open(src_a, &cfg, (u8 *)&info_buf);
    if (mode_flag == (1 << 27)) {
        cfg.color_fmt = 4;
    } else {
        cfg.color_fmt = 5;
    }
    ctx_b = jpeg_open(src_b, &cfg, (u8 *)&info_buf);
    for (row = 0; row < node->rows; row++) {
        for (col = 0; col < node->cols; col++) {
            BgTileTexMatEntry *tm = (BgTileTexMatEntry *)texmat_table;
            idx = F5_PTR(u16, node->tile_ids)[col + row * node->cols];
            inst = &((InstRec *)inst_rec_tbl)[tm[idx].inst_idx];
            jpeg_decode_tile(ctx_a, ((u8 *)inst->tex_off), 1U);
            jpeg_decode_tile(ctx_b, ((u8 *)inst->tex_off) + 0x800, 1U);
        }
    }
    jpeg_destroy_context(ctx_b);
    jpeg_destroy_context(ctx_a);
}