/* MATCHING TIER-1 GROUP TU (20 fns): hwDaemonThread + hwSpawnDaemon + hwSetAiFrequency + hwInitCaches + hwInitSampleCache + hwAllocSampleBlock + hwInitStreamCache + hwAllocStreamBlock + hwFetchStreamSegments + hwFreeSampleCache + hwTickSampleCache + hwFreeStreamCache + hwFreeVoiceTable + hwWaitRspDone + hwStartSampleDma + hwResetDmaQueue + hwAllocStudioBuf + hwInitStudioRates + hwFreeStudioBuf + hwFreeAllStudios
   union 0x400305b0..0x40031ab8 (5384 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): hwDaemonThread --- */


extern u8 audio_voice_count_is_24_flag;
extern u32 msx_daem_frq;
extern u16 audio_voice_count_h;
extern u32 global_alloc_fptr_w;
extern u32 audio_voice_dma_buffer_ptrs[24];
extern void mem_zero_dcache(void *, s32);
extern void os_writeback_dcache(void *, s32);
extern volatile u8 msx_hw_ai_buf_idx;
extern void osAiSetNextBuffer(void *, s32);
extern u8 msx_daem_mq[];
extern s32 osRecvMesg(void *, void *, s32);
extern u8 msx_hw_ai_paused;

extern SAL_HOOKS_N64 msx_hw_hooks;
extern u8 msx_daem_msg;
extern u8 msx_daem_mq_buf[0x10];
extern u32 audiod_tcb_spbase_w;
extern u8 msx_daem_tcb[0x1C0];
extern void osCreateMesgQueue(void *, void *, s32);
extern void osSetEventMesg(u32, void *, void *);
extern s32 osAiSetFrequency();
extern void osCreateThread(void *, s32, DAEMON_FN_N64, void *, void *, s32);
extern void osStartThread(void *);
extern u16 msx_hw_sample_cache_num;
extern u32 voice_rt_tbl_pp;
extern u8 msx_hw_rsp_done_msgq[];
extern u8 msx_hw_rsp_done_msgq_buf[];
extern volatile u8 msx_hw_rsp_busy;
extern void hwInitSampleCache();
extern void hwInitStreamCache(u16 count);
extern u16 hw_caches_table[];
extern void os_inval_dcache(void *, s32);
extern u32 audio_blk_tbl_pp;
extern u32 audio_blk_buf_pp;
extern u32 audio_node_list_head_pp;
extern u32 audio_node_alloc_cursor_pp;
extern u32 msx_smp_latch;
extern u32 audio_sample_cache_block_ptr;
extern u32 voice_rt_walk_ptr_w;
extern u32 dcache_create_dirty_range(u32, u32);
extern u16 voice_rec_count_h;
extern u32 msx_strm_blk_buf;
extern u32 msx_strm_blk_tbl;
extern u32 ctrl_blk_free_head_pp;
extern u32 ctrl_blk_free_tail_pp;
extern u32 ctrl_blk_alloc_cursor_pp;
extern s32 osYieldThread();
extern s32 msx_hw_hooks_dmaCb;
extern u32 msx_hw_studio_bases[4];
#ifdef PC_PORT
/* N64 RDRAM does not bounds-check studio buffer zeroing; PC tracks allocated lengths to clamp clears below. */
extern u32 msx_hw_studio_lens[4];
#endif
extern f32 hwPitchLookup(s32);
extern u32 msx_hw_studio_sample_pos[4];
extern u32 msx_hw_studio_bufs[4];
extern u32 voice_rate_factor_h;
extern u32 msx_hw_studio_lens[4];
extern void hwYieldWait(void);

void hwDaemonThread(void) {
    u8 *msg;
    s32 i;
    s32 done;
    audio_voice_count_h = (audio_voice_count_is_24_flag != 0) ? 24 : 16;
    if (msx_daem_frq < 0x5623) {
        audio_voice_count_h >>= 1;
    }
    audio_voice_dma_buffer_ptrs[0] = F5_PTR_ADDR(SAL_GLOBAL_MALLOC(global_alloc_fptr_w, audio_voice_count_h * 0x300, 0x80));
    for (i = 1; i < audio_voice_count_h; ++i) {
        audio_voice_dma_buffer_ptrs[i] = audio_voice_dma_buffer_ptrs[i - 1] + 0x300;
    }
    mem_zero_dcache((void *)audio_voice_dma_buffer_ptrs[0], audio_voice_count_h * 0x300);
    os_writeback_dcache((void *)audio_voice_dma_buffer_ptrs[0], audio_voice_count_h * 0x300);
    msx_hw_ai_buf_idx = 0;
    osAiSetNextBuffer((void *)audio_voice_dma_buffer_ptrs[0], 0x300);
    done = 0;
    while (!done) {
        osRecvMesg(msx_daem_mq, &msg, 1);
        if (msx_hw_ai_paused == 0) {
            switch (*msg) {
            case HW_DAEMON_MSG_AI_DMA:
                msx_hw_ai_buf_idx = (msx_hw_ai_buf_idx + 1) % audio_voice_count_h;
                osAiSetNextBuffer((void *)audio_voice_dma_buffer_ptrs[msx_hw_ai_buf_idx], 0x300);
                break;
            case HW_DAEMON_MSG_EXIT:
                done = 1;
                break;
            }
        }
    }
}

/* --- member 1: hwSpawnDaemon --- */
/* musyx: hardware.c (hwSpawnDaemon, iso:hwSpawnDaemon, n64_ijim) */


void hwSpawnDaemon(u32 *frq) {
  msx_daem_msg = 1;
  osCreateMesgQueue(msx_daem_mq, msx_daem_mq_buf, 4);
  osSetEventMesg(OS_EVENT_AI, msx_daem_mq, &msx_daem_msg);
  *frq = msx_daem_frq = osAiSetFrequency(*frq);
  audiod_tcb_spbase_w = (u32)SAL_MALLOC(msx_hw_hooks, 0x400, 0x80);
  osCreateThread(msx_daem_tcb, 42, hwDaemonThread, NULL, (u8 *)audiod_tcb_spbase_w + 0x400, 122);
  osStartThread(msx_daem_tcb);
}


/* --- member 2: hwSetAiFrequency --- */
/* musyx: hardware.c (hwSetAiFrequency) */


void hwSetAiFrequency(u32 *value_ptr)

{
  *value_ptr = msx_daem_frq = osAiSetFrequency(*value_ptr);
  return;
}

/* --- member 3: hwInitCaches --- */
/* musyx: hardware.c (hwInitCaches) */
/* @rodata_f64 0x41f0000000000000=kRodata_hwInitCaches_two32_f64,kRodata_hwInitCaches_two32_f64_b */
/* @rodata_f32 0x42480000=kRodata_hwInitCaches_50_f32 0x43400000=kRodata_hwInitCaches_192_f32,kRodata_hwInitCaches_192_f32_b 0x4f000000=kRodata_hwInitCaches_two31_f32,kRodata_hwInitCaches_two31_f32_b 0x41c80000=kRodata_hwInitCaches_25_f32 */


void hwInitCaches(u16 unit_scale, u32 norm_input, u8 table_idx) {
    if (audio_voice_count_is_24_flag == 0) {
        msx_hw_sample_cache_num = unit_scale * ((u16)(u32)(((f32)norm_input / 50.0f) / 192.0f) + 1);
    } else {
        msx_hw_sample_cache_num = unit_scale * ((u16)(u32)(((f32)norm_input / 25.0f) / 192.0f) + 1);
    }
    voice_rt_tbl_pp = F5_PTR_ADDR(SAL_GLOBAL_MALLOC(global_alloc_fptr_w, msx_hw_sample_cache_num * 0x18, 0));
    osCreateMesgQueue(msx_hw_rsp_done_msgq, msx_hw_rsp_done_msgq_buf, 1);
    msx_hw_rsp_busy = 0;
    hwInitSampleCache(msx_hw_sample_cache_num);
    hwInitStreamCache(unit_scale * hw_caches_table[table_idx]);
}

/* --- member 4: hwInitSampleCache --- */
/* musyx: hardware.c (hwInitSampleCache, iso:hwInitSampleCache, n64_ijim) */


void hwInitSampleCache(s32 count) {
  s32 i;
  audio_blk_tbl_pp = (u32)SAL_MALLOC(msx_hw_hooks, count * sizeof(SAMPLE_BLK_N64), 0);
  audio_blk_buf_pp = (u32)SAL_MALLOC(msx_hw_hooks, count * 0x100, 0);
  os_inval_dcache((u8 *)audio_blk_buf_pp, count * 0x100);
  audio_node_list_head_pp = 0;
  audio_node_alloc_cursor_pp = (u32)(audio_blk_tbl_pp);
  ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[0].buf = (u8 *)audio_blk_buf_pp;
  ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[0].prev = NULL;
  for (i = 1; i < count; ++i) {
    ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i - 1].next = &((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i];
    ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i].prev = &((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i - 1];
    ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i].buf = (u8 *)audio_blk_buf_pp + i * 0x100;
  }
  msx_smp_latch = 0;
  ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i - 1].next = NULL;
}


/* --- member 5: hwAllocSampleBlock --- */


typedef struct VoiceRtSampleEntry {
    u32 flags;
    u32 sample_key;
    u32 buf_addr;
} VoiceRtSampleEntry;


void *hwAllocSampleBlock(u32 key) {
    SAMPLE_BLK_N64 *blk;
    SAMPLE_BLK_N64 *head;
    for (blk = (SAMPLE_BLK_N64 *)audio_node_list_head_pp; blk != 0; blk = F5_PTR(struct SAMPLE_BLK_N64, blk->next)) {
        if (blk->key == key) {
            blk->alloc_state = 2;
            return F5_PTR(void, blk->buf);
        }
    }
    if (audio_node_alloc_cursor_pp != 0) {
        blk = (SAMPLE_BLK_N64 *)audio_node_alloc_cursor_pp;
        audio_node_alloc_cursor_pp = blk->next;
        if (audio_node_alloc_cursor_pp != 0) {
            ((SAMPLE_BLK_N64 *)audio_node_alloc_cursor_pp)->prev = (u32)(0);
        }
        if (audio_node_list_head_pp != 0) {
            ((SAMPLE_BLK_N64 *)audio_node_list_head_pp)->prev = (u32)(blk);
        }
        head = (SAMPLE_BLK_N64 *)audio_node_list_head_pp;
        audio_node_list_head_pp = (u32)blk;
        blk->next = (u32)(head);
    } else {
        for (blk = (SAMPLE_BLK_N64 *)audio_node_list_head_pp; blk != 0 && blk->alloc_state != 0; blk = F5_PTR(struct SAMPLE_BLK_N64, blk->next))
            ;
    }
    blk->alloc_state = 2;
    blk->key = key;
    voice_rt_walk_ptr_w += 0xc;
    audio_sample_cache_block_ptr = dcache_create_dirty_range(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
    ((VoiceRtSampleEntry *)voice_rt_tbl_pp)[voice_rec_count_h].sample_key = key;
    ((VoiceRtSampleEntry *)voice_rt_tbl_pp)[voice_rec_count_h].flags = 0x100;
    ((VoiceRtSampleEntry *)voice_rt_tbl_pp)[voice_rec_count_h++].buf_addr = (u32)blk->buf;
    return F5_PTR(void, blk->buf);
}

/* --- member 6: hwInitStreamCache --- */
/* musyx: hardware.c (hwInitStreamCache, iso:hwInitStreamCache, n64_ijim) */


void hwInitStreamCache(u16 count) {
  s32 i;
  msx_strm_blk_buf = (u32)SAL_MALLOC(msx_hw_hooks, count * 0x600, 0);
  os_inval_dcache((u8 *)msx_strm_blk_buf, count * 0x600);
  msx_strm_blk_tbl = (u32)SAL_MALLOC(msx_hw_hooks, count * sizeof(STREAM_BLK_N64), 0);
  ctrl_blk_free_head_pp = 0;
  ctrl_blk_free_tail_pp = 0;
  ctrl_blk_alloc_cursor_pp = (u32)(msx_strm_blk_tbl);
  ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[0].prev_u.prev_h = (u32)(NULL);
  ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[0].buf = (F5Ptr32)msx_strm_blk_buf;
  for (i = 1; i < count; ++i) {
    ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i - 1].next_u.next_h = (u32)(&((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i]);
    ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i].prev_u.prev_h = (u32)(&((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i - 1]);
    ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i].buf = (F5Ptr32)(msx_strm_blk_buf + i * 0x600);
  }
  ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i - 1].next_u.next_h = (u32)(NULL);
}


/* --- member 7: hwAllocStreamBlock --- */
typedef struct HwStreamBlkNode {
    F5Ptr32 next;
    F5Ptr32 prev;
} HwStreamBlkNode;


HwStreamBlkNode *hwAllocStreamBlock(void) {
    HwStreamBlkNode *blk;
    if (ctrl_blk_alloc_cursor_pp != 0) {
        blk = (HwStreamBlkNode *)ctrl_blk_alloc_cursor_pp;
        ctrl_blk_alloc_cursor_pp = (u32)blk->next;
        if (ctrl_blk_alloc_cursor_pp != 0) {
            ((HwStreamBlkNode *)ctrl_blk_alloc_cursor_pp)->prev = (F5Ptr32)0;
        }
        if (ctrl_blk_free_tail_pp == 0) {
            blk->next = (F5Ptr32)ctrl_blk_free_head_pp;
            if (ctrl_blk_free_head_pp != 0) {
                ((HwStreamBlkNode *)ctrl_blk_free_head_pp)->prev = (F5Ptr32)(u32)blk;
            }
            ctrl_blk_free_head_pp = (u32)blk;
            ctrl_blk_free_tail_pp = (u32)blk;
        } else {
            blk->next = (F5Ptr32)0;
            blk->prev = (F5Ptr32)ctrl_blk_free_tail_pp;
            ((HwStreamBlkNode *)ctrl_blk_free_tail_pp)->next = (F5Ptr32)(u32)blk;
            ctrl_blk_free_tail_pp = (u32)blk;
        }
        return blk;
    } else {
        HwStreamBlkNode *next;
        HwStreamBlkNode *tail;
        blk = (HwStreamBlkNode *)ctrl_blk_free_head_pp;
        F5_PTR(HwStreamBlkNode, blk->next)->prev = (F5Ptr32)0;
        next = F5_PTR(HwStreamBlkNode, blk->next);
        tail = (HwStreamBlkNode *)ctrl_blk_free_tail_pp;
        ctrl_blk_free_tail_pp = (u32)blk;
        tail->next = (F5Ptr32)(u32)blk;
        blk->prev = (F5Ptr32)(u32)tail;
        blk->next = (F5Ptr32)0;
        ctrl_blk_free_head_pp = (u32)next;
        return blk;
    }
}

/* --- member 8: hwFetchStreamSegments --- */


void hwFetchStreamSegments(STREAM_SPLIT_OUT *out, u32 req_start, u32 req_len, u32 seg_tag) {
    u32 ptrs[16];
    u32 lens[16];
    u32 starts[16];
    u32 cnt;
    STREAM_BLK_N64 *blk;
    STREAM_BLK_N64 *prev_blk;
    u32 req_end;
    u32 min_start;
    u32 page_off;

    cnt = 0;
    req_end = req_start + req_len;
    min_start = req_start - 0x600;
    blk = (STREAM_BLK_N64 *)ctrl_blk_free_tail_pp;
    while (blk != 0) {
        prev_blk = F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h);
        if (blk->tag == seg_tag && blk->start < req_end && blk->start > min_start) {
            if (blk->len != 0x600 && blk->start + blk->len < req_start + req_len) {
                u32 add_len = req_start + req_len;
                if (add_len >= blk->start + 0x600) {
                    add_len = 0x600 - blk->len;
                } else {
                    add_len = ((add_len - (blk->start + blk->len)) + 0xFF) & ~0xFF;
                }
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = dcache_create_dirty_range(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start + blk->len;
                ((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h].len = add_len;
                *(F5Ptr32 *)&((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h++].dst_u.dst_h = (F5Ptr32)((u32)blk->buf + blk->len);
                blk->len += add_len;
            }
            if ((void *)blk != (void *)ctrl_blk_free_tail_pp) {
                if (F5_PTR(struct STREAM_BLK_N64, blk->next_u.next_h) != 0) {
                    F5_PTR(struct STREAM_BLK_N64, blk->next_u.next_h)->prev_u.prev_h = blk->prev_u.prev_h;
                }
                if (F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h) != 0) {
                    F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h)->next_u.next_h = (F5Ptr32)blk->next_u.next_h;
                } else {
                    ctrl_blk_free_head_pp = blk->next_u.next_h;
                }
                {
                STREAM_BLK_N64 *tail = (STREAM_BLK_N64 *)ctrl_blk_free_tail_pp;
                *(F5Ptr32 *)&tail->next_u.next_h = (F5Ptr32)(u32)blk;
                ctrl_blk_free_tail_pp = (u32)blk;
                blk->prev_u.prev_h = (u32)tail;
                blk->next_u.next_h = (F5Ptr32)0;
                }
            }
            if (req_start < blk->start) {
                u32 got;
                ptrs[cnt] = (u32)blk->buf;
                starts[cnt] = blk->start;
                got = req_len - (blk->start - req_start);
                req_len -= got;
                lens[cnt] = got;
                cnt = (cnt + 1) & 0xFFFF;
            } else if (req_start + req_len <= blk->start + blk->len) {
                ptrs[cnt] = (u32)blk->buf + (req_start - blk->start);
                starts[cnt] = req_start;
                lens[cnt] = req_len;
                cnt = (cnt + 1) & 0xFFFF;
                req_len = 0;
                break;
            } else {
                u32 got;
                ptrs[cnt] = (u32)blk->buf + (req_start - blk->start);
                starts[cnt] = req_start;
                got = (blk->start + blk->len) - req_start;
                lens[cnt] = got;
                req_len -= got;
                req_start = blk->start + blk->len;
                cnt = (cnt + 1) & 0xFFFF;
            }
        }
        blk = prev_blk;
    }
    if (req_len != 0) {
        page_off = (req_start - seg_tag) % 0x600;
        do {
            blk = hwAllocStreamBlock();
            blk->tag = seg_tag;
            blk->start = req_start - page_off;
            if (req_len + page_off >= 0x601) {
                blk->len = 0x600;
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = dcache_create_dirty_range(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start;
                ((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h].len = 0x600;
                ((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h++].dst_u.dst_h = blk->buf;
                ptrs[cnt] = (u32)blk->buf + page_off;
                starts[cnt] = blk->start + page_off;
                lens[cnt] = 0x600 - page_off;
                cnt = (cnt + 1) & 0xFFFF;
                {
                u32 d = page_off - 0x600;
                req_len = req_len - (0x600 - page_off);
                req_start -= d;
                }
            } else {
                blk->len = (req_len + page_off + 0xFF) & ~0xFF;
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = dcache_create_dirty_range(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start;
                ((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h].len = blk->len;
                ((VOICE_RT_ENTRY *)voice_rt_tbl_pp)[voice_rec_count_h++].dst_u.dst_h = blk->buf;
                ptrs[cnt] = (u32)blk->buf + page_off;
                starts[cnt] = blk->start + page_off;
                lens[cnt] = req_len;
                cnt = (cnt + 1) & 0xFFFF;
                req_len = 0;
            }
            page_off = 0;
        } while (req_len != 0);
    }
    if (cnt == 1) {
        out->lens[1] = 0;
        out->ptrs[0] = (u32)((u8 *)ptrs[0]);
        out->lens[0] = lens[0];
    } else {
        if (starts[0] < starts[1]) {
            out->ptrs[0] = (u32)((u8 *)ptrs[0]);
            out->ptrs[1] = (u32)((u8 *)ptrs[1]);
            out->lens[0] = lens[0];
            out->lens[1] = lens[1];
        } else {
            out->ptrs[0] = (u32)((u8 *)ptrs[1]);
            out->ptrs[1] = (u32)((u8 *)ptrs[0]);
            out->lens[0] = lens[1];
            out->lens[1] = lens[0];
        }
    }
}

/* --- member 9: hwFreeSampleCache --- */
/* musyx: hardware.c (hwFreeSampleCache) */


void hwFreeSampleCache(void) {
    SAL_FREE(msx_hw_hooks, F5_PTR(void, audio_blk_buf_pp));
    SAL_FREE(msx_hw_hooks, F5_PTR(void, audio_blk_tbl_pp));
}

/* --- member 10: hwTickSampleCache --- */
/* musyx: hardware.c (hwTickSampleCache) */


void hwTickSampleCache(void) {
    SAMPLE_BLK_N64 *pSampleBlk;
    u16 tickCountWord;

    pSampleBlk = (SAMPLE_BLK_N64 *)audio_node_list_head_pp;
    if (pSampleBlk != NULL) {
        do {
            tickCountWord = pSampleBlk->alloc_state;
            if (tickCountWord != 0) {
                pSampleBlk->alloc_state = (u16)(tickCountWord - 1);
            }
            pSampleBlk = F5_PTR(SAMPLE_BLK_N64, pSampleBlk->next);
        } while (pSampleBlk != NULL);
    }
}

/* --- member 11: hwFreeStreamCache --- */
/* musyx: hardware.c (hwFreeStreamCache) */


void hwFreeStreamCache(void) {
    SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_tbl);
    SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_buf);
}

/* --- member 12: hwFreeVoiceTable --- */
/* musyx: hardware.c (hwFreeVoiceTable, iso:hwFreeVoiceTable, n64_ijim) */


void hwFreeVoiceTable(void) {
  while (msx_hw_rsp_busy) {
#ifdef PC_PORT
    /* PC_PORT: On N64 hardware interrupts preempt this spin-wait so the audio RSP
     * completion path clears msx_hw_rsp_busy; on PC's cooperative fiber scheduler,
     * yield explicitly while an audio RSP task is still in flight. */
    osYieldThread();
#endif
  }
  SAL_FREE(msx_hw_hooks, (void *)voice_rt_tbl_pp);
}


/* --- member 13: hwWaitRspDone --- */
/* musyx: hardware.c (hwWaitRspDone) */

void hwWaitRspDone(void) {
    if (msx_hw_rsp_busy != 0) {
        osRecvMesg(((volatile s32 *)msx_hw_rsp_done_msgq), 0, 1);
        msx_hw_rsp_busy = 0;
        osYieldThread();
    }
}

/* --- member 14: hwStartSampleDma --- */


void hwStartSampleDma(void) {
    if (voice_rec_count_h != 0) {
        msx_hw_rsp_busy = 1;
        SAL_DMA_CB(msx_hw_hooks_dmaCb, voice_rt_tbl_pp, voice_rec_count_h, ((s32 *)msx_hw_rsp_done_msgq));
    }
}

/* --- member 15: hwResetDmaQueue --- */


void hwResetDmaQueue(void)

{
  voice_rec_count_h = 0;
  audio_sample_cache_block_ptr = voice_rt_tbl_pp & 0xfffffff0;
  voice_rt_walk_ptr_w = voice_rt_tbl_pp;
  return;
}

/* --- member 16: hwAllocStudioBuf --- */
/* @rodata_f32 0x477fff00=kRodata_hw_studio_object_build_from_input_65535_f32,kHwAllocStudioBuf_PitchScaleMax 0x4f000000=kHwAllocStudioBuf_UintToFloatBias,kRodata_hw_studio_object_build_from_input_two31_f32 */


void hwAllocStudioBuf(u8 idx, STUDIO_IN_N64 *in) {
    if ((void *)msx_hw_studio_bases[idx] != 0) {
        u32 n = (in->dur_ms * msx_daem_frq) / 1000;
        STUDIO_OBJ_N64 *obj;
        u32 i;
        n = (n / 192) * 192 + 192;
        obj = (STUDIO_OBJ_N64 *)SAL_GLOBAL_MALLOC(global_alloc_fptr_w, 0x48, 0);
        obj->buf_base = (u32)((void *)msx_hw_studio_bases[idx]);
        {
#ifdef PC_PORT
            /* N64 RDRAM tolerates over-clearing past the allocated studio buffer into adjacent
             * scratch RAM; on PC clamp zero/writeback to msx_hw_studio_lens[idx] to stay in bounds. */
            u32 clearBytes = (msx_hw_studio_lens[idx] != 0 && n > msx_hw_studio_lens[idx]) ? msx_hw_studio_lens[idx] * 2 : n * 2;
#else
            u32 clearBytes = n * 2;
#endif
            mem_zero_dcache(F5_PTR(void, obj->buf_base), clearBytes);
            os_writeback_dcache(F5_PTR(void, obj->buf_base), clearBytes);
        }
        obj->num_samples = n;
        obj->mix_level_q8 = in->mix_level << 8;
        obj->count = in->count;
        for (i = 0; i < in->count; ++i) {
            obj->delays[i] = (((msx_daem_frq * in->delay_ms[i]) / 1000) + 3) & 0xFFFC;
            obj->level_q8[i] = in->level[i] << 8;
        }
        obj->pitch_a = (u32)(hwPitchLookup(in->pitch_a << 16) * F5_U16_MAX_F);
        obj->pitch_b = (u32)(hwPitchLookup(in->pitch_b << 16) * F5_U16_MAX_F);
        if (in->coeffs_on == 1) {
            for (i = 0; i < 4; ++i) {
                obj->coeff[i] = in->coeff[i];
            }
        } else {
            obj->coeff[0] = 0;
            obj->coeff[1] = 0;
            obj->coeff[2] = 0;
            obj->coeff[3] = 0x7FFF;
        }
        os_writeback_dcache(obj, 0x48);
        msx_hw_studio_sample_pos[idx] = 0;
        msx_hw_studio_bufs[idx] = (u32)obj;
    }
}

/* --- member 17: hwInitStudioRates --- */
/* musyx: hardware.c (hwInitStudioRates, iso:hwInitStudioRates, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


void hwInitStudioRates(u32 mixFrq, u16 *rates) {
  u32 i;
  for (i = 0; i < voice_rate_factor_h; ++i) {
    if (rates[i] != 0) {
      u32 n = (mixFrq * rates[i]) / 1000;
      n = (n / 192) * 192 + 192;
      msx_hw_studio_lens[i] = n;
      msx_hw_studio_bufs[i] = NULL;
      msx_hw_studio_bases[i] = (u32)SAL_MALLOC(msx_hw_hooks, n * 2, 0);
    } else {
      msx_hw_studio_bases[i] = NULL;
    }
  }
}


/* --- member 18: hwFreeStudioBuf --- */
/* musyx: hardware.c (hwFreeStudioBuf, iso:hwFreeStudioBuf, n64_ijim) */


void hwFreeStudioBuf(u8 i) {
  if ((void *)msx_hw_studio_bufs[i] != NULL) {
    hwYieldWait();
    SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_bufs[i]);
    msx_hw_studio_bufs[i] = NULL;
  }
}


/* --- member 19: hwFreeAllStudios --- */
/* musyx: hardware.c (hwFreeAllStudios, iso:hwFreeAllStudios, n64_ijim) */


void hwFreeAllStudios(void) {
  u8 i;
  for (i = 0; i < voice_rate_factor_h; ++i) {
    if ((void *)msx_hw_studio_bufs[i] != NULL) {
      hwYieldWait();
      SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_bufs[i]);
      msx_hw_studio_bufs[i] = NULL;
    }
  }
  if ((void **)msx_hw_studio_bases != NULL) {
    SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_bases);
  }
}

