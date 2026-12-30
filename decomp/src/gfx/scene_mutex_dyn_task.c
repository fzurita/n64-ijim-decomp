/* MATCHING TIER-1 GROUP TU (10 fns): sector_tiles_load_new + sector_tile_window_update + mesh_stream_worker + gameplay_dyn_task + engine_task_kickoff_completion_release + wp_ctx_drive_close_sync + sector_pending_bits_test + dyn_task_msg_queue_init_release + scene_mutex_lock + scene_mutex_unlock
   union 0x4101d9b0..0x4101e4f0 (2880 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): sector_tiles_load_new --- */


extern u32 mode_desc_tbl_pp;
extern u8 g_sith_mempakExpansionEnabled;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern F5_PTR_CELL(u8) player_ctrl_ptr;

extern F5_RET_ABI(u16, s32) containing_sector_index_resolve(void *, u16);
extern void *rom_block_cache_fetch_lru(s32, u16);
extern void *c_memcpy(void *, const void *, s32);
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern s32 mesh_entry_vertex_load(WpCtx *, u16);

extern u8 g_sys_bLowMemForceEvict;
extern u8 g_sys_bLowMemSkipFx;
extern u32 world_ptr;
extern s32 level_change_state_w;
extern int coldtbl_record_bytes_total();
extern void tile_slot_release_notify(WpCtx *, u32);
extern void mem_zero_dcache();
extern s32 scene_mode_progress_latch;
extern s32 gamemain_selfcopy_arg_w;
extern s32 stream_buffer;
extern s32 queue_sync_acquire_gate(void *);
extern u32 drive_sync_wait_result();
extern s32 drive_completion_release(void *, void *, void *, u16);
extern s32 mesh_omod_record_build(WorldMeshMgr *, Rs3dMeshRec *, u32);
extern void atlas_tex_reload_pending_mask_slots(AtlasCtx *);
extern void atlas_tmem_run_alloc_compact_and_dl_reemit(AtlasCtx *);
extern void *heap_alloc();
extern s32 drive_ring_post_open();
extern s32 engine_mutex_create();
extern s32 engine_task_alloc_thunk();
extern s32 fmt_snprintf();
extern void dyn_task_msg_queue_init_release();
extern s32 drive_ring_active_slot;
extern u32 mesh_stream_buf_base;
extern s32 g_mesh_stream_buf_stride;
extern s32 g_dl_packet_staging_buf_a;
extern s32 g_level_pnts_path_fmt;
extern s32 g_level_gsrf_path_fmt;
extern s32 g_mesh_stream_task_name;
extern void engine_task_start();
extern struct Rs3dTaskFlagS16View engine_task_completion_block;
extern void heap_free();
extern void drive_ring_post_close();
extern void engine_task_destroy();
extern s32 osCreateMesgQueue();
extern s32 dyn_task_msgq;
extern s32 dyn_task_msgq_buf;
extern s32 scene_mutex_depth_w;
extern s32 scene_mutex_owner_tcb_w;
extern u32 os_running_thread;

void sector_tiles_load_new(DynTaskCtx *pTileLoadCtx) {
    u8 *src;
    s32 i;

    if (!(((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags & 8) || g_sith_mempakExpansionEnabled != 0) {
        F5_PTR_GET(wp_ctx_ptr, WpCtx)->sector_idx = containing_sector_index_resolve(F5_PTR_GET(player_ctrl_ptr, u8) + 0x64, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sector_idx);
        c_memcpy(pTileLoadCtx->hi_mem_bitmap, rom_block_cache_fetch_lru(F5_PTR_GET(wp_ctx_ptr, WpCtx)->rom_cache, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sector_idx), pTileLoadCtx->pvs_row_bytes);
    } else {
        c_memcpy(pTileLoadCtx->hi_mem_bitmap, pTileLoadCtx->lo_mem_bitmap, pTileLoadCtx->pvs_row_bytes);
    }
    src = pTileLoadCtx->hi_mem_bitmap;
    osRecvMesg(((s32)pTileLoadCtx->mutex), 0, 1);
    for (i = 0; i < (s32)F5_PTR(WpInner, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->sector_count; i++) {
        s32 byte_idx = (i >> 3);
        s32 bit = i & 7;
        if (((src[byte_idx] >> bit) & 1) && !((pTileLoadCtx->loaded_bitmap[byte_idx] >> bit) & 1)) {
            if (mesh_entry_vertex_load(F5_PTR_GET(wp_ctx_ptr, WpCtx), (u16)i) != 0) {
                pTileLoadCtx->loaded_bitmap[byte_idx] |= (1 << bit);
            }
        }
    }
    osSendMesg(((s32)pTileLoadCtx->mutex), 0, 0);
}
/* --- member 1: sector_tile_window_update --- */


void sector_tile_window_update(WpCtx *pWpCtx, u16 tileWindowIdxWord) {
    DynTaskCtx *sectorTileWindowSub = F5_PTR(DynTaskCtx, pWpCtx->dyn_task_ctx);
    u8 *src;
    s32 i;

    if (!(((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags & 8) || g_sith_mempakExpansionEnabled != 0) {
        u8 *p120 = sectorTileWindowSub->hi_mem_bitmap;
        if (tileWindowIdxWord != pWpCtx->sector_idx) {
            c_memcpy(p120, rom_block_cache_fetch_lru(pWpCtx->rom_cache, tileWindowIdxWord), sectorTileWindowSub->pvs_row_bytes);
        }
        src = p120;
    } else {
        src = sectorTileWindowSub->lo_mem_bitmap;
    }
    g_sys_bLowMemForceEvict = ((u32)coldtbl_record_bytes_total() <= 0x17BFFU || F5_PTR(AtlasCtx, ((WorldCtx *)world_ptr)->atlas_ctx)->tex_atlas != 0 || pWpCtx->free_cnt < 6U);
    g_sys_bLowMemSkipFx = ((u32)coldtbl_record_bytes_total() <= 0x17BFFU || F5_PTR(AtlasCtx, ((WorldCtx *)world_ptr)->atlas_ctx)->tex_atlas != 0 || level_change_state_w < 6);
    for (i = 0; i < 0xC0; i++) {
        s32 idx = sectorTileWindowSub->scan_idx + i;
        s32 byte_idx;
        if ((i & 7) == 0) {
            s32 b = idx >> 3;
            if (sectorTileWindowSub->loaded_bitmap[b] == 0 || src[b] == 0xFF) {
                i += 7;
                continue;
            }
        }
        byte_idx = idx >> 3;
        {
            s32 bit = idx & 7;
            if (!((src[byte_idx] >> bit) & 1) && ((sectorTileWindowSub->loaded_bitmap[byte_idx] >> bit) & 1)) {
                if ((s32)(sectorTileWindowSub->cur_stamp - sectorTileWindowSub->slot_stamp[idx]) >= 0x709 || g_sys_bLowMemForceEvict != 0) {
                    tile_slot_release_notify(pWpCtx, idx);
                }
            }
        }
    }
    sectorTileWindowSub->scan_idx += 0xC0;
    if (sectorTileWindowSub->scan_idx >= (s32)F5_PTR(WpInner, pWpCtx->wp08ca0_or_res_count_ptr)->sector_count) {
        sectorTileWindowSub->scan_idx = 0;
    }
    sectorTileWindowSub->cur_stamp += 1;
    if (sectorTileWindowSub->cur_stamp == 0) {
        mem_zero_dcache(sectorTileWindowSub->slot_stamp, F5_PTR(WpInner, pWpCtx->wp08ca0_or_res_count_ptr)->sector_count * 2);
    }
}
/* --- member 2: mesh_stream_worker --- */


void mesh_stream_worker(s32 *pSyncWordPtr) {
    WorldMeshMgr *mgr;
    DynTaskCtx *st;
    u8 *mask;

    drive_sync_wait_result(*pSyncWordPtr);
    mgr = ((WorldMeshMgr *)((WorldCtx *)world_ptr)->mesh_mgr);
    st = F5_PTR(DynTaskCtx, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx);
    if (!(((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags & 8) || g_sith_mempakExpansionEnabled != 0) {
        mask = st->hi_mem_bitmap;
    } else {
        mask = st->lo_mem_bitmap;
    }

    while (1) {
        u32 i;
        if (queue_sync_acquire_gate(F5_PTR(void, st->task)) != 0) {
            goto done;
        }
        osRecvMesg(F5_PTR(void, st->mutex), 0, 1);
        for (i = 0; i < F5_PTR(ModeTableEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->mode_flags; i++) {
            if (mgr->count != 0 && (coldtbl_record_bytes_total() > 0x14000U || scene_mode_progress_latch == 2)) {
                Rs3dMeshRec *rec;
                u16 id;
                s32 n;
                osRecvMesg((F5_PTR_LOAD(&(mgr->mq), F5_PTR_CELL(void))), 0, 1);
                mgr->busy = 1;
                n = mgr->count - 1;
                rec = F5_PTR(Rs3dMeshRec, mgr->queue[(u16)n]);
                mgr->count = n;
                id = rec->model_id;
                osSendMesg((F5_PTR_LOAD(&(mgr->mq), F5_PTR_CELL(void))), 0, 0);
                if (mesh_omod_record_build(mgr, rec, mgr->base + F5_PTR(u16, mgr->indices)[id]) != 0) {
                    u32 bit;
                    osRecvMesg((F5_PTR_LOAD(&(mgr->mq), F5_PTR_CELL(void))), 0, 1);
                    bit = 1 << (id & 0x1F);
                    mgr->bits_a[id >> 5] |= bit;
                    mgr->bits_b[id >> 5] &= ~bit;
                    osSendMesg((F5_PTR_LOAD(&(mgr->mq), F5_PTR_CELL(void))), 0, 0);
                } else {
                    osRecvMesg((F5_PTR_LOAD(&(mgr->mq), F5_PTR_CELL(void))), 0, 1);
                    mgr->queue[mgr->count++] = (u32)rec;
                    osSendMesg((F5_PTR_LOAD(&(mgr->mq), F5_PTR_CELL(void))), 0, 0);
                }
                mgr->busy = 0;
            }

            if (((AtlasCtx *)((WorldCtx *)world_ptr)->atlas_ctx)->atlas_locked == 0) {
                u32 bit_idx = i & 7;
                u32 byte_idx = i >> 3;
                if (bit_idx == 0) {
                    if (mask[byte_idx] == 0 || st->loaded_bitmap[byte_idx] == 0xFF) {
                        i += 7;
                        continue;
                    }
                }
                {
                    u32 bit = 1 << bit_idx;
                    if ((mask[byte_idx] & bit) && !(st->loaded_bitmap[byte_idx] & bit)) {
                        if (coldtbl_record_bytes_total() > 0x14000U) {
                            if (F5_PTR_GET(wp_ctx_ptr, WpCtx)->free_cnt >= 2U) {
                                if (mesh_entry_vertex_load(F5_PTR_GET(wp_ctx_ptr, WpCtx), i) != 0) {
                                    st->slot_stamp[i] = st->cur_stamp;
                                    st->loaded_bitmap[byte_idx] |= bit;
                                }
                            }
                        }
                    }
                }
                atlas_tmem_run_alloc_compact_and_dl_reemit(((AtlasCtx *)((WorldCtx *)world_ptr)->atlas_ctx));
                atlas_tex_reload_pending_mask_slots(((AtlasCtx *)((WorldCtx *)world_ptr)->atlas_ctx));
            }
        }
        osSendMesg(F5_PTR(void, st->mutex), 0, 0);
    }

done:
    mem_zero_dcache(&stream_buffer, 0xC);
    drive_completion_release(F5_PTR(void, st->task), ((u32)gamemain_selfcopy_arg_w), &stream_buffer, 0);
    while (1) {
#ifdef PC_PORT
        /* PC_PORT: On N64 higher-priority threads preempt this idle park loop until
         * the parent calls engine_task_destroy(); on PC's cooperative fiber scheduler,
         * yield explicitly so this completed worker never starves the parent fiber. */
        extern void osYieldThread(void);
        osYieldThread();
#endif
    }
}
/* --- member 3: gameplay_dyn_task --- */

void gameplay_dyn_task(WpCtx *ownerCtx, s32 dynSlotIdArg, u8 taskCtxByteArg) {
    u8 path_buf[64];
    s32 dynIdByteVal;
    DynTaskCtx *dynCtx;

    dynIdByteVal = dynSlotIdArg & 0xFF;
    dynCtx = (DynTaskCtx *)heap_alloc(sizeof(DynTaskCtx), 0);
    mem_zero_dcache(dynCtx, sizeof(DynTaskCtx));
    dyn_task_msg_queue_init_release();
    dynCtx->mutex = (u32)engine_mutex_create();
    dynCtx->pvs_row_bytes = (s16)((s32)(((WpInner *)F5_PTR_LOAD(&ownerCtx->wp08ca0_or_res_count_ptr, WpInner))->sector_count + 7) >> 3);
    fmt_snprintf(path_buf, &g_level_pnts_path_fmt, dynIdByteVal);
    dynCtx->pnts_handle = (u32)drive_ring_post_open(0, drive_ring_active_slot, path_buf, 0);
    fmt_snprintf(path_buf, &g_level_gsrf_path_fmt, dynIdByteVal);
    dynCtx->gsrf_handle = (u32)drive_ring_post_open(0, drive_ring_active_slot, path_buf, 0);
    dynCtx->task = (u32)engine_task_alloc_thunk(4, 0x1000, taskCtxByteArg, &mesh_stream_worker, &g_mesh_stream_task_name);
    ownerCtx->dyn_task_ctx = (u32)dynCtx;
    mesh_stream_buf_base = (s32)&g_dl_packet_staging_buf_a;
    g_mesh_stream_buf_stride = 0x6400;
}
/* --- member 4: engine_task_kickoff_completion_release --- */

void engine_task_kickoff_completion_release(WpCtx *ownerCtx) {
    engine_task_start(F5_PTR(DynTaskCtx, ownerCtx->dyn_task_ctx)->task);
    mem_zero_dcache(&engine_task_completion_block, 0x10);
    engine_task_completion_block.kickoff_done = 0;
    drive_completion_release((u32)gamemain_selfcopy_arg_w, F5_PTR(void, F5_PTR_LOAD(&ownerCtx->dyn_task_ctx, DynTaskCtx)->task), &engine_task_completion_block, 0);
}
/* --- member 5: wp_ctx_drive_close_sync --- */


void wp_ctx_drive_close_sync(void *wpCtxPtr) {
    void *driveStatePtr;

    driveStatePtr = F5_PTR(void, ((WpCtx *)(wpCtxPtr))->dyn_task_ctx);
    osRecvMesg(((struct Rs3dDriveSyncView *)(driveStatePtr))->sync_acquire_s32, 0, 1);
    engine_task_completion_block.kickoff_done = 1;
    drive_completion_release(((u32)gamemain_selfcopy_arg_w), F5_PTR(void, F5_PTR(struct Rs3dDriveTaskView, driveStatePtr)->completion_release_s32), &engine_task_completion_block, 0);
    osSendMesg(((struct Rs3dDriveSyncView *)(driveStatePtr))->sync_acquire_s32, 0, 0);
    drive_sync_wait_result(gamemain_selfcopy_arg_w);
    engine_task_destroy(((struct Rs3dDriveTaskView *)(driveStatePtr))->completion_release_s32);
    heap_free(((struct Rs3dDriveSyncView *)(driveStatePtr))->sync_acquire_s32);
    drive_ring_post_close(((struct DriveRingCloseAView *)(driveStatePtr))->post_close_s32);
    drive_ring_post_close(((struct DriveRingCloseBView *)(driveStatePtr))->post_close_s32);
}
/* --- member 6: sector_pending_bits_test --- */


s32 sector_pending_bits_test(void) {
    u8 *mask;
    u8 *base = F5_PTR(void, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx);
    s32 i;
    if (!(((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags & 8) || g_sith_mempakExpansionEnabled != 0) {
        mask = base + 0x120;
    } else {
        mask = base + 0x240;
    }
    for (i = 0; i < (s32)((WorldCtx *)world_ptr)->cell_count; i++) {
        s32 byte_idx = i >> 3;
        s32 bit = 1 << (i & 7);
        if ((mask[byte_idx] & bit) && !(base[byte_idx] & bit)) {
            return 1;
        }
    }
    return 0;
}
/* --- member 7: dyn_task_msg_queue_init_release --- */

void dyn_task_msg_queue_init_release(void) {
    osCreateMesgQueue(&dyn_task_msgq, &dyn_task_msgq_buf, 1);
    osSendMesg(&dyn_task_msgq, 0, 0);
    scene_mutex_depth_w = 0;
    scene_mutex_owner_tcb_w = 0;
}

/* --- member 8: scene_mutex_lock --- */


void scene_mutex_lock(void) {
    if (scene_mutex_owner_tcb_w != F5_RUNNING_THREAD() || scene_mutex_depth_w++ == 0) {
        osRecvMesg(&dyn_task_msgq, 0, 1);
        scene_mutex_depth_w = 1;
        scene_mutex_owner_tcb_w = F5_RUNNING_THREAD();
    }
}

/* --- member 9: scene_mutex_unlock --- */

void scene_mutex_unlock(void)

{
  if ((scene_mutex_owner_tcb_w != F5_RUNNING_THREAD()) || (scene_mutex_depth_w = scene_mutex_depth_w + -1, scene_mutex_depth_w == 0))
  {
#ifdef PC_PORT
    /* Single-core N64 MIPS cannot preempt onto another core between osSendMesg and clearing
     * the owner fields; on multi-core SMP PC hosts clear and fence before waking waiters. */
    scene_mutex_depth_w = 0;
    scene_mutex_owner_tcb_w = 0;
    __sync_synchronize();
#endif
    osSendMesg(((s32)&dyn_task_msgq),0,0);
#ifndef PC_PORT
    /* N64 clears owner/depth after posting the release message (see SMP guard above). */
    scene_mutex_depth_w = 0;
    scene_mutex_owner_tcb_w = 0;
#endif
  }
  return;
}
