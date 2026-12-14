/* MATCHING TIER-1 GROUP TU (5 fns): stream_dma_descriptors_flush_to_rt + msx_strm_dma + stream_dma_queue_lazy_init + msx_strm_shutdown_dma + stream_dma_enqueue_no_wait
   union 0x40035c70..0x400360b4 (1092 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"

/* --- member 0 (head): stream_dma_descriptors_flush_to_rt --- */


typedef struct {
    u32 a;
    u32 b;
    u32 c;
} RtEntry;

extern void osSendMesg(s32, s32, s32);
extern s32 dcache_create_dirty_range(s32, s32);

extern u8 stream_dma_descriptors_flush_flag;
extern volatile u8 stream_dma_pending_desc_index;
extern volatile StreamDmaDesc stream_dma_desc_entries[4];
extern s32 msx_strm_dma_msgq;
extern s32 voice_rt_walk_ptr_w;
extern s32 audio_sample_cache_block_ptr;
extern u16 voice_rec_count_h;
extern u32 voice_rt_tbl_pp;

extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void osCreateMesgQueue();
extern void os_inval_dcache(s32, s32);
extern void osRecvMesg(s32, s32, s32);
extern void osYieldThread(void);
extern u32 mixer_post_update_cb_pp;
extern s32 msx_strm_dma_msgq_buf;

void stream_dma_descriptors_flush_to_rt(void) {
    u8 i;
    s32 p;

    if (stream_dma_descriptors_flush_flag != 0) {
        osSendMesg((s32)&msx_strm_dma_msgq, 0, 0);
    }
    if (stream_dma_pending_desc_index != 0) {
        for (i = 0; i < stream_dma_pending_desc_index; i++) {
            p = voice_rt_walk_ptr_w + 0xC;
            voice_rt_walk_ptr_w = p;
            audio_sample_cache_block_ptr = dcache_create_dirty_range(audio_sample_cache_block_ptr, p);
            ((RtEntry *)voice_rt_tbl_pp)[voice_rec_count_h].b = (u32)stream_dma_desc_entries[i].src;
            ((RtEntry *)voice_rt_tbl_pp)[voice_rec_count_h].a = stream_dma_desc_entries[i].len;
            ((RtEntry *)voice_rt_tbl_pp)[voice_rec_count_h].c = (u32)stream_dma_desc_entries[i].dst;
            voice_rec_count_h++;
        }
        stream_dma_pending_desc_index = 0;
        stream_dma_descriptors_flush_flag = 1;
        return;
    }
    stream_dma_descriptors_flush_flag = 0;
}

/* --- member 1: msx_strm_dma --- */


void msx_strm_dma(s32 dmaDstWord, s32 dmaSrcWord, s32 dmaLenWord) {
    hwDisableIrq();
    if (mixer_post_update_cb_pp == 0) {
        osCreateMesgQueue((s32)&msx_strm_dma_msgq, (s32)&msx_strm_dma_msgq_buf, 1);
        stream_dma_pending_desc_index = 0;
        mixer_post_update_cb_pp = (u32)stream_dma_descriptors_flush_to_rt;
    }
    if (stream_dma_pending_desc_index < 4) {
        stream_dma_desc_entries[stream_dma_pending_desc_index].dst = dmaDstWord;
        stream_dma_desc_entries[stream_dma_pending_desc_index].src = dmaSrcWord;
        stream_dma_desc_entries[stream_dma_pending_desc_index].len = (dmaLenWord + 0xF) & ~0xF;
        stream_dma_pending_desc_index++;
        os_inval_dcache(dmaDstWord, dmaLenWord);
        hwEnableIrq();
        osRecvMesg((s32)&msx_strm_dma_msgq, 0, 1);
        osYieldThread();
        return;
    }
    hwEnableIrq();
}

/* --- member 2: stream_dma_queue_lazy_init --- */

void stream_dma_queue_lazy_init(void) {
    if (mixer_post_update_cb_pp == 0) {
        osCreateMesgQueue(&msx_strm_dma_msgq, &msx_strm_dma_msgq_buf, 1);
        stream_dma_pending_desc_index = 0;
        mixer_post_update_cb_pp = (u32) &stream_dma_descriptors_flush_to_rt;
    }
}

/* --- member 3: msx_strm_shutdown_dma --- */

void msx_strm_shutdown_dma(void)

{
  mixer_post_update_cb_pp = 0;
  return;
}

/* --- member 4: stream_dma_enqueue_no_wait --- */


void stream_dma_enqueue_no_wait(s32 dmaDstAddrArg, s32 dmaSrcAddrArg, s32 dmaLenBytesArg) {
    hwDisableIrq();
    if (mixer_post_update_cb_pp == 0) {
        osCreateMesgQueue((s32)&msx_strm_dma_msgq, (s32)&msx_strm_dma_msgq_buf, 1);
        stream_dma_pending_desc_index = 0;
        mixer_post_update_cb_pp = (u32)stream_dma_descriptors_flush_to_rt;
    }
    if (stream_dma_pending_desc_index < 4) {
        stream_dma_desc_entries[stream_dma_pending_desc_index].dst = dmaDstAddrArg;
        stream_dma_desc_entries[stream_dma_pending_desc_index].src = dmaSrcAddrArg;
        stream_dma_desc_entries[stream_dma_pending_desc_index].len = (dmaLenBytesArg + 0xF) & ~0xF;
        stream_dma_pending_desc_index++;
        os_inval_dcache(dmaDstAddrArg, dmaLenBytesArg);
    }
    hwEnableIrq();
}
