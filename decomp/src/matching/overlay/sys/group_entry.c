/* MATCHING TIER-1 GROUP TU (21 fns): dl_instance_create + mesh_omod_record_build + mgr_instance_release + distance_fade_alpha_update + cull_range_instance_create + instance_age_sweep_release + omod_ctx_construct + ctx_record_head_teardown + world_table_entry_read + sub40_entry_link_bind + proxy_node_author + group_entry_ptr_rebind + group_entry_nodes_flag8_set_clear + dl_instance_set_tint + dl_instance_set_alpha + group_entry_nodes_val_set_all + ctx_record_snapshot_clone + ctx_record_snapshot_adopt + packed_rowcol_cell_addr_pair + dl_subnode_flags_apply_from_hdr_bits + range_bound_clamp_scale
   union 0x410137d0..0x410153bc (7148 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"
#include "types.h"

/* --- member 0 (head): dl_instance_create --- */


extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache();
extern void packed_rowcol_cell_addr_pair(void *packedRowColPtrWord, s32 *cellBasePtrWord, void *outAddrPairPtrWord, u8 unusedCount);
extern f32 rs3d_forward_then_store_trio(void *dst, SithVec3Padded *rot, SithVec3Padded *pos);
extern s32 c_memcpy();
extern void node_pending_pair_clear();
extern void dl_subnode_flags_apply_from_hdr_bits();
extern s32 osRecvMesg(void *mq, void *msg, s32 flag);
extern u32 coldtbl_record_bytes_total(void);
extern s32 mesh_omod_record_build();
extern s32 osSendMesg(void *mq, void *msg, s32 flag);

extern s32 dl_instance_mesh_omod_table[];
extern F5ColorRGBA g_gfx_default_white_rgba;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;

extern u32 mesh_stream_buf_base;
extern void heap_free();
extern u8 drive_ring_post_read(void *, u32, u32, u32, void *);
extern void codec_backref_decompress(u8 *, u8 *);
extern void scene_mutex_lock(void);
extern void record_emit_driver(RenderNode *);
extern void scene_mutex_unlock(void);
extern void desc_chunk_list_append(void *);
extern void sithThing_MarkSwapEntriesDirty(SithThing *);
extern F5_PTR_CELL(f32) motion_cull_ctx_pp;
extern f32 g_sithRender_fadeEndDistScale;
extern f32 g_sithRender_fadeStartDistScale;
extern f32 range_bound_clamp_scale();
extern u32 world_ptr;
extern u8 g_sys_bLowMemForceEvict;
extern s32 drive_ring_post_open();
extern s32 engine_mutex_create();
extern s32 fmt_snprintf();
extern void *res_load_by_name();
extern s32 drive_ring_active_slot;
extern u32 omod_ctx_ctor_sentinel_w;
extern s32 g_level_omod_path_fmt;
extern s32 g_level_olst_path_fmt;
extern s32 g_level_ogeo_res_name;
extern int drive_ring_post_close();
extern u8 g_gfx_lowres_mode_flag;

Rs3dLoDlInst *dl_instance_create(Rs3dLoMaskArg *pInstanceMask, Rs3dLoDlCtx *ctx, u16 id) {
    SithVec3Padded pos;
    SithVec3Padded rot;
    Rs3dLoDlInstModelHdr *hdr;
    s32 part_count;
    s32 alloc_size;
    s32 masked;
    Rs3dLoDlInst *inst;
    Rs3dLoPartRec *part;
    s32 i;

    if (ctx->inst_count == 0x100) {
        return NULL;
    }

    hdr = (Rs3dLoDlInstModelHdr *)(F5_PTR(u8, ctx->data_base) + F5_PTR(u16, ctx->offsets)[id]);
    part_count = hdr->header & 0x3F;
    alloc_size = (part_count * 0x84) + 0x18;
    inst = (Rs3dLoDlInst *)heap_alloc(alloc_size, 0);
    mem_zero_dcache(inst, alloc_size);

    F5_PTR_STORE(&inst->nodes, Rs3dLoDlInstNode, (Rs3dLoDlInstNode *)(inst + 1));
    inst->model_id = id;
    inst->prev_idx = 0xFFFF;
    inst->next_idx = 0xFFFF;
    inst->alpha = g_gfx_default_white_rgba.a;
    inst->tint_r = 0xFF;
    inst->tint_g = 0xFF;
    inst->tint_b = 0xFF;

    inst->slot_idx = ctx->inst_count++;
    ctx->instances[inst->slot_idx] = (u32)inst;

    part = hdr->parts;
    for (i = 0; i < part_count; i++) {
        Rs3dLoDlInstNode *node = &(F5_PTR_LOAD(&inst->nodes, Rs3dLoDlInstNode))[i];
        Rs3dLoPartRec *p = &part[i];
        masked = 0;

        node->dl_head = (u32)(&node->render_node_ptr);
        if (pInstanceMask != NULL) {
            u32 m = pInstanceMask->mask[i >> 5] & (1 << (i & 0x1F));
            masked = (m != 0);
        }
        node->render_node_ptr = (u32)(&node->sub);
        packed_rowcol_cell_addr_pair(p, inst, node, part_count);
        if (masked != 0) {
            node->vis_flags = 0;
        }
        if (i != 0) {
            Vec3s *v = &p->pos;
            pos.x = (f32)v->x * F5_INV_FX8_F;
            pos.y = (f32)v->y * F5_INV_FX8_F;
            pos.z = (f32)v->z * F5_INV_FX8_F;
            v = &p->rot;
            rot.x = (f32)v->x * 0.087890625f;
            rot.y = (f32)v->y * 0.087890625f;
            rot.z = (f32)v->z * 0.087890625f;
            rs3d_forward_then_store_trio(node->mat, &rot, &pos);
        } else {
            c_memcpy(node->mat, &F5_PTR(u8, ctx->mat_base)[id * 0x30], 0x30);
        }
    }

    if (ctx->ref_counts[id] != 0) {
        F5_PTR_CELL(Rs3dLoDlInst) *fi = (F5_PTR_CELL(Rs3dLoDlInst) *)ctx->first_insts;
        Rs3dLoDlInst *first = F5_PTR_GET(fi[id], Rs3dLoDlInst);
        u16 tail_idx = first->slot_idx;

        while (F5_PTR(Rs3dLoDlInst, ctx->instances[tail_idx])->next_idx != 0xFFFF) {
            tail_idx = F5_PTR(Rs3dLoDlInst, ctx->instances[tail_idx])->next_idx;
        }
        F5_PTR(Rs3dLoDlInst, ctx->instances[tail_idx])->next_idx = inst->slot_idx;
        inst->prev_idx = tail_idx;

        for (i = 0; i < part_count; i++, part++) {
            Rs3dLoDlInstNode *node = &(F5_PTR_LOAD(&inst->nodes, Rs3dLoDlInstNode))[i];
            RenderNode *sub = &node->sub;
            s32 base_flags;
            s32 flags;

            node_pending_pair_clear(sub);
            base_flags = dl_instance_mesh_omod_table[(part->flags & 0x6000) >> 13];
            flags = base_flags | 0x81;
            if (ctx->mode_code_u8 == 0) {
                flags = base_flags | 0x85;
            }
            sub->flags = flags;
            sub->color = g_gfx_default_white_rgba;
            dl_subnode_flags_apply_from_hdr_bits(sub, hdr);
            if (!(part->flags & 0x8000)) {
                sub->dl_cmd = 0x84;
                sub->inst_sub = &(F5_PTR_LOAD(&first->nodes, Rs3dLoDlInstNode))[i].sub;
            }
        }
    } else if (hdr->header & 0x1000) {
        s32 built = 0;
        osRecvMesg(F5_PTR(void, F5_PTR(WpAsyncTaskCtx, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx)->mesg), NULL, 1);
        if ((coldtbl_record_bytes_total() > 0x14000U) &&
            (mesh_omod_record_build(ctx, inst, (Rs3dLoDlInstModelHdr *)(F5_PTR(u8, ctx->data_base) + F5_PTR(u16, ctx->offsets)[id])) != 0)) {
            { F5_PTR_CELL(Rs3dLoDlInst) *fi2 = (F5_PTR_CELL(Rs3dLoDlInst) *)ctx->first_insts; F5_PTR_SET(fi2[id], Rs3dLoDlInst, inst); }
            ctx->omod_bits[id >> 5] |= 1 << (id & 0x1F);
            built = 1;
        }
        osSendMesg(F5_PTR(void, F5_PTR(WpAsyncTaskCtx, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx)->mesg), NULL, 0);
        if (built == 0) {
            goto do_pending;
        }
    } else {
        u16 pidx;
do_pending:
        osRecvMesg((F5_PTR_LOAD(&ctx->mq, void)), NULL, 1);
        pidx = ctx->pending_count++;
        { F5_PTR_CELL(Rs3dLoDlInst) *fi2 = (F5_PTR_CELL(Rs3dLoDlInst) *)ctx->first_insts; F5_PTR_SET(fi2[id], Rs3dLoDlInst, inst); }
        ctx->pending_insts[pidx] = (u32)inst;
        ctx->pend_bits[id >> 5] |= 1 << (id & 0x1F);
        osSendMesg((F5_PTR_LOAD(&ctx->mq, void)), NULL, 0);
    }

    ctx->ref_counts[id]++;
    return inst;
}
/* --- member 1: mesh_omod_record_build --- */
/* wave80: exact=1568/1772B (+848B) op=1736/1772B dist=96.6% dw=58 | gcc295_fpfix_o2_r4k_asn64 */


s32 mesh_omod_record_build(Rs3dLoDlInstAllocCtx *pSrcRec, Rs3dLoGroupRec *pGroupRec, Rs3dLoOmodHdr *pOmodHdr) {
    u8 nameStrBuf[0x40];
    u8 colorPackBuf[0x40];
    s32 flag6;
    s32 flag7;
    u8 *buf;
    u8 *next_src;
    s32 n_entries;
    u8 *idx_base;
    u8 *vtx_base;
    u8 *cur;
    u8 *decomp;
    u16 *entry_hdr;
    s32 i;
    s32 k;
    s32 s30_flag;

    {
        u32 sz = pOmodHdr->geom_bytes;
        u32 off = ((((u32)pOmodHdr->geom_off_hi << 16) | pOmodHdr->count_u16) & 0x3FFFFF) * 2;
        buf = (u8 *)heap_alloc(sz, 0);
        if (buf == 0) {
            return 0;
        }
        drive_ring_post_read(0, pSrcRec->post_read_u32, off, sz, buf);
        cur = buf;
        next_src = 0;
    }

    {
        s32 hdr_flags = pOmodHdr->hdr_flags;
        entry_hdr = &pOmodHdr->first_part;
        n_entries = hdr_flags & 0x3F;
        vtx_base = buf + pOmodHdr->vtx_base_word;
        idx_base = vtx_base + pOmodHdr->idx_base_word * 6;
        flag6 = ((u16)hdr_flags >> 6) & 1;
        flag7 = ((u16)hdr_flags >> 7) & 1;
    }
    mem_zero_dcache(nameStrBuf, 0x10);

    decomp = 0;
    for (i = 0; i < n_entries; i++, entry_hdr += 0xB) {
        AudioChanSlot *ent;
        Rs3dLoGroupEntrySub *sub;
        u32 base_flags;
        u32 flags;
        Rs3dLoStreamSec *sec;
        u32 *out;

        if (next_src != 0) {
            cur = next_src;
            next_src = 0;
            heap_free(decomp);
            decomp = 0;
        }
        ent = &F5_PTR(Rs3dGroupMeshEntry, pGroupRec->entries)[i];
        sub = ((Rs3dLoGroupEntrySub *)&ent->pos);
        node_pending_pair_clear(sub);
        sub->dl_cmd = 0x88;
        base_flags = dl_instance_mesh_omod_table[(*entry_hdr & 0x6000) >> 13];
        flags = base_flags | 0x81;
        if (pSrcRec->mode_code_u8 == 0) {
            flags = base_flags | 0x85;
        }
        sub->render_flags = flags;
        sub->color = g_gfx_default_white_rgba;
        dl_subnode_flags_apply_from_hdr_bits(sub, pOmodHdr);
        if (!(*entry_hdr & 0x8000)) {
            sec = (Rs3dLoStreamSec *)cur;
            cur = sec->data;
            if (sec->id_u16 != 0) {
                u32 alloc_sz = ((u32)cur[1] << 8) | cur[2];
                decomp = (u8 *)heap_alloc(alloc_sz, 0);
                codec_backref_decompress(cur, decomp);
                next_src = cur + sec->id_u16;
                cur = decomp;
            }

            sub->owner_u.p.f20 = nameStrBuf;
            sub->owner_u.p.f24 = vtx_base;
            sub->owner_u.p.f28 = idx_base;
            *(u32 *)(nameStrBuf + 8) = mesh_stream_buf_base;
            *(u32 *)(nameStrBuf + 12) = sec->name_str_buf_word;
            out = (u32 *)mesh_stream_buf_base;
            s30_flag = 0;

            for (k = 0; k < (s32)sec->name_str_buf_word; k++) {
                u32 off_hdr, off_nrm, off_col, off_uv;
                u32 w;
                u32 n_verts;
                s32 m_idx;
                u32 off_idx;
                WpRenderEntry *mat;
                u16 *p_idx, *p_nrm;
                u32 *p_uv;
                u8 *p_col;
                u8 alpha;
                u32 j;

                off_nrm = 0;
                off_col = 0;
                off_hdr = 0;
                off_uv = 0;
                w = ((u32)((u16 *)cur)[0]) | ((u32)((u16 *)cur)[1] << 16);
                n_verts = w >> 27;
                m_idx = F5_PTR(s16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->mat_indices)[w & 0x1FFF];
                off_idx = 0;

                cur += 4;
                if (pOmodHdr->override_mat_idx != 0xFFFF) {
                    m_idx = (s16)pOmodHdr->override_mat_idx;
                }
                mat = &F5_PTR(WpRenderEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries)[m_idx];
                m_idx = ((s16)mat->tex_idx);
                colorPackBuf[0] = (u8)(((mat->buf_x >> 11) << 3));
                colorPackBuf[1] = (u8)(((mat->buf_x >> 5) << 2));
                colorPackBuf[2] = (u8)(F5_U16_LO8(&mat->buf_x) << 3);
                if (((mat->b_trail_flag >> 15) & 7) == 4) {
                    s30_flag = 1;
                }
                out[0] = 0x844;
                if (flag6 == 0 && flag7 == 0) {
                    off_col = 3;
                    off_nrm = 4;
                    off_idx = 5;
                    off_uv = ((n_verts + 1) >> 1) + 5;
                    off_hdr = off_uv + n_verts;
                } else if (flag6 != 0 && flag7 == 0) {
                    off_col = 3;
                    off_idx = 4;
                    off_nrm = ((n_verts + 1) >> 1) + 4;
                    off_uv = off_nrm + ((n_verts + 1) >> 1);
                    off_hdr = off_uv + n_verts;
                    out[0] = 0x864;
                } else if (flag6 == 0 && flag7 != 0) {
                    off_nrm = 3;
                    off_idx = 4;
                    off_col = ((n_verts + 1) >> 1) + 4;
                    off_uv = off_col + n_verts;
                    off_hdr = off_uv + n_verts;
                    out[0] = 0x854;
                }
                out[1] = (off_idx << 18) | off_uv | (off_hdr << 24) | (off_col << 12) | (off_nrm << 6);
                out[2] = F5_PACK_MAT_NVERTS(m_idx, n_verts - 2);
                if (w & 0x4000) {
                    out[0] |= 0x80;
                }
                if (w & 0x2000) {
                    out[0] |= 2;
                }
                p_idx = (u16 *)(out + off_idx);
                p_uv = (u32 *)(out + off_uv);
                p_col = (u8 *)&out[off_col];
                p_nrm = (u16 *)(out + off_nrm);
                if (mat->b_trail_flag & 0x100) {
                    alpha = (u8)(F5_U32_B3(&mat->b_trail_flag) & 0x3F) << 2;
                } else {
                    alpha = 0xFF;
                }
                if (flag6 == 0 && flag7 == 0) {
                    *p_nrm = (u16)((w & 0x03FF8000) >> 15);
                    p_col[0] = colorPackBuf[0];
                    p_col[1] = colorPackBuf[1];
                    p_col[2] = colorPackBuf[2];
                    p_col[3] = alpha;
                    for (j = 0; j < n_verts; j++) {
                        p_idx[j] = ((u16 *)(cur + j * 6))[0];
                        ((u16 *)&p_uv[j])[0] = ((u16 *)(cur + j * 6))[1];
                        ((u16 *)&p_uv[j])[1] = ((u16 *)(cur + j * 6))[2];
                    }
                    cur += n_verts * 6;
                } else if (flag6 != 0 && flag7 == 0) {
                    p_col[0] = colorPackBuf[0];
                    p_col[1] = colorPackBuf[1];
                    p_col[2] = colorPackBuf[2];
                    p_col[3] = alpha;
                    for (j = 0; j < n_verts; j++) {
                        p_idx[j] = ((u16 *)(cur + j * 8))[0];
                        p_nrm[j] = ((u16 *)(cur + j * 8))[3];
                        ((u16 *)&p_uv[j])[0] = ((u16 *)(cur + j * 8))[1];
                        ((u16 *)&p_uv[j])[1] = ((u16 *)(cur + j * 8))[2];
                    }
                    cur += n_verts * 8;
                } else if (flag6 == 0 && flag7 != 0) {
                    *p_nrm = (u16)((w & 0x03FF8000) >> 15);
                    for (j = 0; j < n_verts; j++) {
                        u16 col16;
                        p_idx[j] = ((u16 *)(cur + j * 8))[0];
                        ((u16 *)&p_uv[j])[0] = ((u16 *)(cur + j * 8))[1];
                        ((u16 *)&p_uv[j])[1] = ((u16 *)(cur + j * 8))[2];
                        col16 = (pSrcRec->white_vtx_override != 0) ? 0xFFFF : ((u16 *)(cur + j * 8))[3];
                        p_col[j * 4 + 0] = (u8)((col16 >> 8) & 0xF8);
                        p_col[j * 4 + 1] = (u8)((col16 >> 3) & 0xFC);
                        p_col[j * 4 + 2] = (u8)(col16 << 3);
                        p_col[j * 4 + 3] = alpha;
                    }
                    cur += n_verts * 8;
                }
                out += off_hdr;
            }
            if (s30_flag != 0) {
                sub->render_flags |= 0x200;
            }
            scene_mutex_lock();
            record_emit_driver(sub);
            scene_mutex_unlock();
        }
    }

    if (decomp != 0) {
        heap_free(decomp);
    }
    heap_free(buf);
    pGroupRec->group_flags &= ~1;
    pOmodHdr->override_mat_idx = 0xFFFF;
    return 1;
}
/* --- member 2: mgr_instance_release --- */


s32 mgr_instance_release(WorldMeshMgr *pInstMgr, Rs3dLoAgeSweepInst *pInstToRelease) {
    u16 id = pInstToRelease->id;
    Rs3dLoAgeSweepInst *primary = F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->inst_rec_or_group_rec_array[id]);
    u32 n_sub = *(u16 *)(F5_PTR(u8, pInstMgr->base) + F5_PTR(u16, pInstMgr->indices)[id]) & 0x3F;
    u32 i;
    s32 n_bits;

    if (pInstToRelease == primary && pInstMgr->refcnt[id] >= 2) {
        Rs3dLoAgeSweepInst *next_inst;
        Rs3dLoInstOwner *owner;
        n_bits = pInstToRelease->next;
        next_inst = F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->list[n_bits]);
        owner = F5_PTR(Rs3dLoInstOwner, next_inst->owner);
        if (owner == NULL) {
            return 0;
        }
        if (owner != (Rs3dLoInstOwner *)-1) {
            s32 j;
            pInstToRelease->owner = (u32)owner;
            pInstToRelease->tick_stamp = next_inst->tick_stamp;
            owner->inst_ptr = (u32)pInstToRelease;
            n_bits = *F5_PTR(u16, owner->count_ptr.p) & 0x3F;
            {
                Rs3dLoMgrReleaseInstSub *sub = F5_PTR(Rs3dLoMgrReleaseInstSub, pInstToRelease->subs);
                for (j = 0; j < n_bits; j++) {
                    if (owner->bits[j >> 5] & (1 << (j & 0x1F))) {
                        sub[j].parent_node = 0;
                    }
                }
            }
            F5_PTR(Rs3dLoInstOwner, primary->owner)->rs3d_lo_inst_owner_byte = 0;
            if (F5_PTR(SithThing, F5_PTR(Rs3dLoInstOwner, primary->owner)->thing) != NULL && F5_PTR(SithThing, F5_PTR(Rs3dLoInstOwner, primary->owner)->thing)->swapEntries != 0) {
                sithThing_MarkSwapEntriesDirty(F5_PTR(SithThing, F5_PTR(Rs3dLoInstOwner, primary->owner)->thing));
            }
        }
        pInstToRelease = next_inst;
    }

    if (--pInstMgr->refcnt[id] == 0) {
        for (i = 0; i < n_sub; i++) {
            if (F5_PTR(Rs3dLoMgrReleaseInstSub, pInstToRelease->subs)[i].heap_free_u32 != NULL) {
                desc_chunk_list_append(F5_PTR(Rs3dLoMgrReleaseInstSub, pInstToRelease->subs)[i].list_append_u8);
                if (F5_PTR_LOAD((u32)(F5_PTR(Rs3dLoMgrReleaseInstSub, pInstToRelease->subs)[i].heap_free_u32), void) != NULL) {
                    heap_free(F5_PTR_LOAD((u32)(F5_PTR(Rs3dLoMgrReleaseInstSub, pInstToRelease->subs)[i].heap_free_u32), void));
                }
            }
        }
        pInstMgr->bits_a[id >> 5] &= ~(1 << (id & 0x1F));
    }

    if (pInstToRelease->prev != 0xFFFF) {
        F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->list[pInstToRelease->prev])->next = pInstToRelease->next;
    }
    if (pInstToRelease->next != 0xFFFF) {
        F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->list[pInstToRelease->next])->prev = pInstToRelease->prev;
    }

    {
        u16 slot = pInstToRelease->slot;
        u16 last = --pInstMgr->list_count;
        if (last != slot) {
            pInstMgr->list[slot] = (u32)pInstMgr->list[last];
            for (i = 0; i < last; i++) {
                if (F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->list[i])->next == last) {
                    F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->list[i])->next = slot;
                }
                if (F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->list[i])->prev == last) {
                    F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->list[i])->prev = slot;
                }
            }
            F5_PTR(Rs3dLoAgeSweepInst, pInstMgr->list[slot])->slot = slot;
        }
    }

    heap_free(pInstToRelease);
    return 1;
}
/* --- member 3: distance_fade_alpha_update --- */


void distance_fade_alpha_update(WorldMeshMgr *pFadeObj, F5Vec3f *pObjPosVec) {
    u16 *p = F5_PTR(u16, pFadeObj->u16_ptr);
    u32 mode = (*p & 0x300) >> 8;
    f32 val;
    if (mode != 3) {
        F5Vec3f d;
        
        f32 dist_sq, base, hi, lo;
        d.x = pObjPosVec->x - F5_PTR_GET(motion_cull_ctx_pp, f32)[0];
        d.y = pObjPosVec->y - F5_PTR_GET(motion_cull_ctx_pp, f32)[1];
        d.z = pObjPosVec->z - F5_PTR_GET(motion_cull_ctx_pp, f32)[2];
        dist_sq = d.x * d.x + d.y * d.y + d.z * d.z;
        base = range_bound_clamp_scale(p, mode);
        hi = base * g_sithRender_fadeEndDistScale;
        lo = base * g_sithRender_fadeStartDistScale;
        if (hi < dist_sq) {
            val = 0.0f;
        } else if (dist_sq < lo) {
            val = 1.0f;
        } else {
            val = 1.0f - (dist_sq - lo) / (hi - lo);
        }
    } else {
        val = 1.0f;
    }
    ((u8 *)&pFadeObj->indices)[2] = (u32)(val * 255.0f);
}
/* --- member 4: cull_range_instance_create --- */


s32 cull_range_instance_create(WorldMeshMgr *cullOwnerObj, f32 *targetPosVec) {
    F5Vec3fPadded deltaPosVec;
    f32 lim;
    f32 range;
    f32 clamped;
    s32 ok;
    u32 flags;
    Rs3dLoDesc *desc;
    Rs3dLoCullRangeInst *inst;
    ModeTableEntry *sub68;
    f32 dist_sq;

    desc = F5_PTR(Rs3dLoDesc, cullOwnerObj->u16_ptr);
    deltaPosVec.x = targetPosVec[0] - F5_PTR_GET(motion_cull_ctx_pp, f32)[0];
    range = (f32)(s32)desc->range_word * 0.001653125f;
    deltaPosVec.y = targetPosVec[1] - F5_PTR_GET(motion_cull_ctx_pp, f32)[1];
    deltaPosVec.z = targetPosVec[2] - F5_PTR_GET(motion_cull_ctx_pp, f32)[2];
    inst = (F5_PTR_LOAD(&cullOwnerObj->refcnt[2], Rs3dLoCullRangeInst));
    sub68 = F5_PTR(ModeTableEntry, ((WorldCtx *)world_ptr)->mesh_mgr);
    flags = (desc->flags_u16 & 0x300) >> 8;
    dist_sq = deltaPosVec.x * deltaPosVec.x + deltaPosVec.y * deltaPosVec.y + deltaPosVec.z * deltaPosVec.z;
    if (range < 0.01f) {
        clamped = 0.01f;
    } else if (range > 30.0f) {
        clamped = 30.0f;
    } else {
        clamped = range;
    }
    range = clamped * 1.5f;
    if (flags == 1) {
        range *= 2.0f;
    }
    if (flags == 2) {
        range *= 8.0f;
    }
    ok = 1;
    if (!(dist_sq <= (range * g_sithRender_fadeEndDistScale * 1.25f))) {
        ok = 0;
    }
    {
        s32 ok2 = ok | (flags == 3);
        s32 c = (inst == 0);
        if (c & ok2) {
        inst = dl_instance_create(cullOwnerObj, sub68, desc->instance_create_u16 >> 7);
        if (inst == 0) {
            return 0;
        }
        F5_PTR_STORE(&cullOwnerObj->refcnt[2], Rs3dLoCullRangeInst, inst);
        inst->owner = (u32)cullOwnerObj;
        return 1;
    } else if (ok2 != 0) {
        inst->cull_flags = sub68->mode_flags;
    }
    }
    return 0;
}
/* --- member 5: instance_age_sweep_release --- */
/* match_v104: prof=gcc295_fpfix_o2_r4k_asn64 */


void instance_age_sweep_release(WorldMeshMgr *pInstPool) {
    s32 flag;
    u32 max_age;
    s32 count;
    u32 limit;
    u32 i;
    Rs3dLoAgeSweepInst *inst;
    Rs3dLoInstOwner *obj;
    void *pos;
    u16 bit;

    if ((u16)++pInstPool->id_u16 == 0) {
        for (i = 0; i < pInstPool->list_count; i++) {
            F5_PTR(Rs3dLoAgeSweepInst, pInstPool->list[i])->tick_stamp = 0;
        }
    }
    flag = 0;
    if (g_sys_bLowMemForceEvict != 0 || pInstPool->list_count >= 0xFD) {
        flag = 1;
    }
    count = (pInstPool->list_count < 0x21) ? pInstPool->list_count : 0x20;
    limit = count;
    max_age = 0x384;
    if (flag != 0) {
        max_age = 8;
    }
    for (i = 0; i < limit; i++) {
        inst = F5_PTR(Rs3dLoAgeSweepInst, pInstPool->list[(u32)(i + pInstPool->list_idx) % pInstPool->list_count]);
        obj = F5_PTR(Rs3dLoInstOwner, inst->owner);
        if (obj == NULL) {
            continue;
        }
        if ((s32)obj == -1) {
            obj = NULL;
            goto release;
        }
        if (max_age >= (u32)(pInstPool->id_u16 - inst->tick_stamp)) {
            continue;
        }
        if ((obj->render_flags & 7) != 1) {
            F5_PTR_STORE(&inst->owner, Rs3dLoInstOwner, (Rs3dLoInstOwner *)-1);
            obj = NULL;
            goto release;
        }
        pos = ((F5_PTR_LOAD(&obj->thing, void)) != NULL) ? &((u8 *)(F5_PTR_LOAD(&obj->thing, void)))[0x70] : &((u8 *)((u32)F5_PTR(Rs3dLoMgrReleaseInstSub, inst->subs)))[0x34];
        if (g_sys_bLowMemForceEvict == 0) {
            distance_fade_alpha_update(obj, pos);
            if (obj->alpha != 0) {
                continue;
            }
        }
    release:
        bit = inst->id;
        if (!(pInstPool->bits_b[bit >> 5] & (1 << (bit & 0x1F))) &&
            mgr_instance_release(F5_PTR(void, ((WorldCtx *)world_ptr)->mesh_mgr), inst) != 0) {
            if (obj != NULL) {
                obj->inst_ptr = 0;
            }
            count -= 1;
        }
    }
    pInstPool->list_idx += count;
    if ((u32)pInstPool->list_idx >= pInstPool->list_count) {
        pInstPool->list_idx = 0;
    }
}
/* --- member 6: omod_ctx_construct --- */


void *omod_ctx_construct(F5_PTR_CELL(void) *ctxHolderPtr, s32 ctxIndexArg) {
    u8 path_buf[64];
    s32 ctxIndexByte;
    void *newCtxPtr;

    ctxIndexByte = ctxIndexArg & 0xFF;
    newCtxPtr = heap_alloc(0x14C8, 0);
    mem_zero_dcache(newCtxPtr, 0x14C8);
    fmt_snprintf(path_buf, &g_level_omod_path_fmt, ctxIndexByte);
    ((struct Rs3dLoCtxResHandleView *)(newCtxPtr))->omod_res = res_load_by_name(path_buf);
    fmt_snprintf(path_buf, &g_level_olst_path_fmt, ctxIndexByte);
    ((struct Rs3dLoEmitRecordWordView *)(newCtxPtr))->flags_or_olst = res_load_by_name(path_buf);
    ((struct Rs3dLoCtxDriveSlotView *)(newCtxPtr))->ogeo_drive_handle = drive_ring_post_open(0, drive_ring_active_slot, &g_level_ogeo_res_name, 0);
    ((struct Rs3dLoCtxMutexView *)(newCtxPtr))->mutex = engine_mutex_create();
    omod_ctx_ctor_sentinel_w = (s32) (newCtxPtr + 0xDDC);
    ((WorldCtx *)(world_ptr))->mesh_idx_count = (u16) ((struct Rs3dLoHolderMeshCountView *)F5_PTR(void, ((struct Rs3dLoCtxHolderPtrView *)(ctxHolderPtr))->holder_ptr))->mesh_idx_count;
    return newCtxPtr;
}
/* --- member 7: ctx_record_head_teardown --- */

void ctx_record_head_teardown(u32 *record_base)

{
  heap_free(record_base[1]);
  drive_ring_post_close(*record_base);
  return;
}

/* --- member 8: world_table_entry_read --- */


s32 world_table_entry_read(SithMeshSwapModelHdr *rec) {
    u32 idx = rec->model_key_packed >> 7;
    return (F5_PTR(Rs3dLoWorldTbl, ((WorldCtx *)world_ptr)->mesh_mgr)->flags[idx] != 0) ? ((Rs3dLoWorldTbl *)((WorldCtx *)world_ptr)->mesh_mgr)->vals[idx] : 0;
}
/* --- member 9: sub40_entry_link_bind --- */

typedef struct Sub40LinkRec {
    u32 f0;
    u32 link;
    u32 flags;
} Sub40LinkRec;

void sub40_entry_link_bind(s32 *srcEntryTablePtr, s32 srcEntryIdxWord, s32 *dstEntryTablePtr, s32 dstEntryIdxWord) {
    Sub40LinkRec *srcEntryPtr;

    srcEntryPtr = F5_PTR(Sub40LinkRec, *srcEntryTablePtr + (srcEntryIdxWord * 0x84) + 0x40);
    srcEntryPtr->link = (u32) (*dstEntryTablePtr + (dstEntryIdxWord * 0x84) + 0x40);
    srcEntryPtr->flags |= 4;
}

/* --- member 10: proxy_node_author --- */


void proxy_node_author(Rs3dLoGroupRec *dstGroupPtr, s32 dstEntryIdx, Rs3dLoGroupRec *srcGroupPtr, s32 srcEntryIdx) {
    Rs3dGroupMeshEntry *e = &F5_PTR(Rs3dGroupMeshEntry, dstGroupPtr->entries)[dstEntryIdx];
    Rs3dLoProxyAuthorSub *dst = ((Rs3dLoProxyAuthorSub *)&e->render_sub_buf[0]);
    Rs3dLoProxyAuthorSub *node = (Rs3dLoProxyAuthorSub *)(F5_PTR_LOAD(&e->render_sub_buf[0], void));
    Rs3dGroupMeshEntry *src_e;
    Rs3dLoProxyAuthorSub *src;
    if (node == 0) {
        node = (Rs3dLoProxyAuthorSub *)heap_alloc(0x44, 0);
        mem_zero_dcache((s32)node, 0x44);
        node_pending_pair_clear((s32)node);
        F5_PTR_STORE(&e->render_sub_buf[0], void, node);
    }
    src_e = &F5_PTR(Rs3dGroupMeshEntry, srcGroupPtr->entries)[srcEntryIdx];
    src = ((Rs3dLoProxyAuthorSub *)&src_e->render_sub_buf[0]);
    node->dl_cmd = src->dl_cmd | 4;
    F5_PTR_STORE(&(node->target_node), F5_PTR_CELL(void), src);
    node->flags = src->flags;
    node->color = src->color;
    if (!(dst->flags & 0x800)) {
        node->flags &= ~0x800U;
    }
}
/* --- member 11: group_entry_ptr_rebind --- */


void group_entry_ptr_rebind(Rs3dLoGroupRec *group_rec, s32 idx) {
    WorldMeshMgr *sub68 = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
    Rs3dGroupMeshEntry *e = &(F5_PTR_LOAD(&group_rec->entries, Rs3dGroupMeshEntry))[idx];
    Rs3dLoGroupRebindSub *s = ((Rs3dLoGroupRebindSub *)&e->render_sub_buf[0]);
    Rs3dLoGroupRec *ref;
    if (F5_PTR(void, s->ptr) != 0) {
        heap_free(F5_PTR(void, s->ptr));
        s->ptr = 0;
    }
    ref = F5_PTR(Rs3dLoGroupRec, sub68->inst_rec_or_group_rec_array[group_rec->idx]);
    if (group_rec == ref) {
        s->ref_sub = 0;
        s->flags &= ~4U;
    } else {
        s->flags |= 4;
        s->ref_sub = (u32)&(F5_PTR_LOAD(&ref->entries, Rs3dGroupMeshEntry))[idx].render_sub_buf;
    }
}
/* --- member 12: group_entry_nodes_flag8_set_clear --- */


void group_entry_nodes_flag8_set_clear(Rs3dLoGroupRec *group_rec, u8 clearFlag8Select) {
    s32 count = *(u16 *)(F5_PTR(u8, F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr)->base) + F5_PTR(u16, ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr)->indices)[group_rec->idx]) & 0x3F;
    s32 i;
    for (i = 0; i < count; i++) {
        Rs3dLoGroupFlagsLinkNode *node = (F5_PTR_LOAD(&group_rec->entries, Rs3dGroupMeshEntry))[i].node_head;
        while (node != 0) {
            if (clearFlag8Select != 0) {
                node->flags &= ~8U;
            } else {
                node->flags |= 8;
            }
            node = F5_PTR(struct Rs3dLoGroupFlagsLinkNode, node->next);
        }
    }
}

/* --- member 13: dl_instance_set_tint --- */


void dl_instance_set_tint(Rs3dLoGroupRec *group_rec, u8 *tint) {
    s32 count = *(u16 *)(F5_PTR(u8, F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr)->base) + F5_PTR(u16, ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr)->indices)[group_rec->idx]) & 0x3F;
    s32 i;
    for (i = 0; i < count; i++) {
        Rs3dLoDlTintLinkNode *node = F5_PTR(Rs3dGroupMeshEntry, group_rec->entries)[i].node_head;
        while (node != 0) {
            node->tint[0] = tint[0];
            node->tint[1] = tint[1];
            node->tint[2] = tint[2];
            node = F5_PTR(struct Rs3dLoDlTintLinkNode, node->next);
        }
    }
    group_rec->tint[0] = tint[0];
    group_rec->tint[1] = tint[1];
    group_rec->tint[2] = tint[2];
}

/* --- member 14: dl_instance_set_alpha --- */


void dl_instance_set_alpha(PropInstHeader *group_rec, s32 alpha) {
    s32 count = *(u16 *)(F5_PTR(u8, ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr)->base) + F5_PTR(u16, ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr)->indices)[((u16)group_rec->id)]) & 0x3F;
    s32 i;
    for (i = 0; i < count; i++) {
        Rs3dLoDlAlphaLinkNode *node = F5_PTR(Rs3dGroupMeshEntry, group_rec->node84_or_entry84_array_ptr)[i].node_head;
        while (node != 0) {
            if (alpha < 0xFF) {
                node->alpha = alpha;
                node->flags |= 0x10;
            } else {
                node->flags &= ~0x10U;
                node->alpha = 0xFF;
            }
            node = F5_PTR(struct Rs3dLoDlAlphaLinkNode, node->next);
        }
    }
    group_rec->alpha = alpha;
}
/* --- member 15: group_entry_nodes_val_set_all --- */


void group_entry_nodes_val_set_all(PropInstHeader *group_rec, s32 payload_int) {
    s32 count = *(u16 *)(F5_PTR(u8, ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr)->base) + F5_PTR(u16, ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr)->indices)[((u16)group_rec->id)]) & 0x3F;
    s32 i;
    for (i = 0; i < count; i++) {
        Rs3dLoGroupValLinkNode *node = ((Rs3dGroupMeshEntry *)(F5_PTR_LOAD(&(group_rec->node84_or_entry84_array_ptr), void)))[i].node_head;
        while (node != 0) {
            node->val = payload_int;
            node = F5_PTR(struct Rs3dLoGroupValLinkNode, node->next);
        }
    }
}
/* --- member 16: ctx_record_snapshot_clone --- */

WorldMeshMgr *ctx_record_snapshot_clone(WorldMeshMgr *src)
{
  WorldMeshMgr *copy;

  osRecvMesg(src->mq, 0, 1);
  copy = (WorldMeshMgr *)heap_alloc(sizeof(WorldMeshMgr), 0);
  c_memcpy(copy, src, sizeof(WorldMeshMgr));
  mem_zero_dcache(src->refcnt, sizeof(src->refcnt));
  mem_zero_dcache(src->inst_rec_or_group_rec_array, sizeof(src->inst_rec_or_group_rec_array));
  mem_zero_dcache(src->list, sizeof(src->list));
  mem_zero_dcache(src->bits_a, sizeof(src->bits_a) + sizeof(src->bits_b));
  src->list_count = 0;
  src->dirty_a = 1;
  src->dirty_b = 1;
  src->count = 0;
  osSendMesg(src->mq, 0, 0);
  return copy;
}

/* --- member 17: ctx_record_snapshot_adopt --- */

void ctx_record_snapshot_adopt(WorldMeshMgr *dst, WorldMeshMgr *src)
{
  osRecvMesg(dst->mq, 0, 1);
  c_memcpy(dst, src, sizeof(WorldMeshMgr));
  heap_free(src);
  dst->dirty_a = 0;
  dst->dirty_b = 0;
  osSendMesg(dst->mq, 0, 0);
}

/* --- member 18: packed_rowcol_cell_addr_pair --- */

void packed_rowcol_cell_addr_pair(void *packedRowColPtrWord, s32 *cellBasePtrWord, void *outAddrPairPtrWord, u8 unusedCount) {
    u16 *packedRowCol = (u16 *)packedRowColPtrWord;
    s32 *outAddrPair = (s32 *)outAddrPairPtrWord;
    s32 colIndexValue;
    u32 rowIndexValue;

    rowIndexValue = (u32) (packedRowCol[0] & 0x1F80) >> 7;
    colIndexValue = packedRowCol[1] & 0x3F;
    if (rowIndexValue != 0x3F) {
        outAddrPair[1] = (s32) (*cellBasePtrWord + (rowIndexValue * 0x84));
    }
    if (colIndexValue != 0x3F) {
        outAddrPair[0] = (s32) (*cellBasePtrWord + (colIndexValue * 0x84));
    }
}

/* --- member 19: dl_subnode_flags_apply_from_hdr_bits --- */

void dl_subnode_flags_apply_from_hdr_bits(void *dlNodePtrWord, void *dlHdrPtrWord)
{
  int latchFlagMaskWord;
  void *dlNodePtrAlias;
  s8 *hdrSubfieldPtr;
  dlNodePtrAlias = dlNodePtrWord;
  if ((*((u16 *) dlHdrPtrWord)) & 0x2000)
  {
    ((RenderNode *)dlNodePtrAlias)->flags = (s32) ((((RenderNode *)dlNodePtrWord)->flags | 0x800) & (~4));
  }
  hdrSubfieldPtr = ((s8 *) dlHdrPtrWord) + 2;
  if ((*((u16 *) dlHdrPtrWord)) & 0x400)
  {
    ((RenderNode *)dlNodePtrWord)->dl_cmd = (s32) ((((RenderNode *)dlNodePtrWord)->dl_cmd) | 0x09000000);
  }
  if ((latchFlagMaskWord = g_gfx_lowres_mode_flag) != 0)
  {
    ((RenderNode *)dlNodePtrWord)->dl_cmd = (s32) ((((RenderNode *)dlNodePtrWord)->dl_cmd) | 0x30000000);
  }
  if (((u32) (((*((u16 *) hdrSubfieldPtr)) & 0xFFF) - 0x303)) < 8U)
  {
    latchFlagMaskWord = 0x60000;
    ((RenderNode *)dlNodePtrWord)->dl_cmd = (s32) ((((RenderNode *)dlNodePtrWord)->dl_cmd) | latchFlagMaskWord);
  }
}

/* --- member 20: range_bound_clamp_scale --- */
f32 range_bound_clamp_scale(Rs3dLoDesc *rangeRec, s32 rangeModeIndex) {
    f32 boundVal;
    f32 scaledVal;
    f32 clampedVal;

    clampedVal = (f32) rangeRec->range_word * 0.001653125f;
    boundVal = 0.01f;
    if ((clampedVal < boundVal) || (boundVal = 30.0f, (boundVal < clampedVal))) {
        clampedVal = boundVal;
    }
    scaledVal = clampedVal * 1.5f;
    if (rangeModeIndex == 1) {
        scaledVal *= 2.0f;
    }
    if (rangeModeIndex == 2) {
        scaledVal *= 8.0f;
    }
    return scaledVal;
}
