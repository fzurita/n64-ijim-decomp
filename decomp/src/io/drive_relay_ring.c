/* MATCHING TIER-1 GROUP TU (6 fns): drive_result_relay_ring_daemon + src_item_ring_enqueue_batch + secondary_task_bootstrap + drive_dma_completion_release_cycle + drive_handle_position_compute_forward_thunk + set_drive_max_chunk_aligned16
   union 0x40005140..0x4000551c (988 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"

/* --- member 0 (head): drive_result_relay_ring_daemon --- */


typedef struct {
    s32 sync_word;
} RelayArg;

extern s32 g_drive_relay_ring_head_idx;
extern s32 g_drive_relay_ring_tail_idx;
extern volatile u8 async_ring_worker_busy_b;
extern DriveRelayEntry drive_relay_entry_entries[];
extern s32 drive_result_relay_ring_ptr_value;
extern s32 drive_result_relay_ring_msgq;

extern u32 drive_sync_wait_result(s32);
extern s32 osPiStartDma(void *, s32, s32, s32, void *, u32, void *);
extern s32 osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);
extern s32 osSendMesg(void *, s32, s32);

extern s32 secondary_task_handle_w;
extern F5_RET_ABI(s32, u8) get_drive_dma_busy_flag(void);
extern s32 drive_completion_release(void *, void *, void *, u16);
extern s32 engine_task_alloc_thunk();
extern void engine_task_start();
extern void osCreateMesgQueue();
extern s32 g_drive_relay_task_name;
extern s32 secondary_task_bootstrap_msgq_buf;
extern int drive_handle_position_compute();
extern s32 drive_max_chunk_w;

void drive_result_relay_ring_daemon(RelayArg *pRelayArg) {
    while (1) {
        drive_sync_wait_result(pRelayArg->sync_word);
        async_ring_worker_busy_b = 1;
        while (g_drive_relay_ring_head_idx != g_drive_relay_ring_tail_idx) {
            s32 idx = g_drive_relay_ring_head_idx;
            DriveRelayEntry *e = &drive_relay_entry_entries[idx];
            g_drive_relay_ring_head_idx = (idx + 1) % 256;
            if (e->is_tail == 0) {
                osPiStartDma(&drive_result_relay_ring_ptr_value, 1, 0, e->src_addr, F5_PTR(void, e->dst_addr), e->size, &drive_result_relay_ring_msgq);
                osRecvMesg(&drive_result_relay_ring_msgq, 0, 1);
                osYieldThread();
            } else {
                if (g_drive_relay_ring_head_idx == g_drive_relay_ring_tail_idx) {
                    async_ring_worker_busy_b = 0;
                }
                osSendMesg(F5_PTR(void, e->tail_mq), 1, 0);
            }
        }
        async_ring_worker_busy_b = 0;
    }
}

/* --- member 1: src_item_ring_enqueue_batch --- */

typedef struct {
    u32 transfer_size;
    s32 src_addr;
    u32 dst_addr;
} SrcItem;


s32 src_item_ring_enqueue_batch(SrcItem *pSrcItems, s32 itemCountWord, void *itemTailWord) {
    u8 msg[0x40];
    s32 i;

    if (g_drive_relay_ring_head_idx >= g_drive_relay_ring_tail_idx ? ((g_drive_relay_ring_head_idx - g_drive_relay_ring_tail_idx) + itemCountWord + 1 >= 0x100) : ((g_drive_relay_ring_tail_idx - g_drive_relay_ring_head_idx) + itemCountWord + 1 >= 0x100)) {
        return 0;
    }
    for (i = 0; i < itemCountWord; i++) {
        s32 idx = g_drive_relay_ring_tail_idx;
        drive_relay_entry_entries[idx].size = pSrcItems->transfer_size;
        drive_relay_entry_entries[idx].src_addr = pSrcItems->src_addr;
        F5_PTR_STORE(&drive_relay_entry_entries[idx].dst_addr, void, F5_PTR_LOAD(&pSrcItems->dst_addr, void));
        drive_relay_entry_entries[idx].is_tail = 0;
        g_drive_relay_ring_tail_idx = (idx + 1) % 256;
        pSrcItems++;
    }

    drive_relay_entry_entries[g_drive_relay_ring_tail_idx].is_tail = 1;
    F5_PTR_STORE(&drive_relay_entry_entries[g_drive_relay_ring_tail_idx].tail_mq, void, itemTailWord);
    g_drive_relay_ring_tail_idx = (g_drive_relay_ring_tail_idx + 1) % 256;

    if (get_drive_dma_busy_flag() == 0) {
        if (g_drive_relay_ring_head_idx != g_drive_relay_ring_tail_idx && async_ring_worker_busy_b == 0) {
            drive_completion_release(((u32)secondary_task_handle_w), ((u32)secondary_task_handle_w), msg, 0);
        }
    }
    return 1;
}

/* --- member 2: secondary_task_bootstrap --- */

void secondary_task_bootstrap(void) {
    s32 secondaryTaskHandleWord;

    osCreateMesgQueue(&drive_result_relay_ring_msgq, &secondary_task_bootstrap_msgq_buf, 1);
    g_drive_relay_ring_tail_idx = 0;
    g_drive_relay_ring_head_idx = 0;
    async_ring_worker_busy_b = 0;
    secondaryTaskHandleWord = engine_task_alloc_thunk(4, 0x200, 0x78, &drive_result_relay_ring_daemon, &g_drive_relay_task_name);
    secondary_task_handle_w = secondaryTaskHandleWord;
    engine_task_start(secondaryTaskHandleWord);
}

/* --- member 3: drive_dma_completion_release_cycle --- */

s32 drive_dma_completion_release_cycle(void) {
    u8 reply_buf[64];
    if (g_drive_relay_ring_head_idx != g_drive_relay_ring_tail_idx) {
        if (async_ring_worker_busy_b == 0) {
            drive_completion_release(((u32)secondary_task_handle_w), ((u32)secondary_task_handle_w), reply_buf, 0);
        }
        return 1;
    }
    return 0;
}

/* --- member 4: drive_handle_position_compute_forward_thunk --- */

s32 drive_handle_position_compute_forward_thunk(s32 handleIdx)

{
  return drive_handle_position_compute(handleIdx);
}

/* --- member 5: set_drive_max_chunk_aligned16 --- */

s32 set_drive_max_chunk_aligned16(s32 requestedChunkSize) {
    s32 previousMaxChunk;
    s32 alignedChunkSize;

    alignedChunkSize = (requestedChunkSize + 0xF) & ~0xF;
    previousMaxChunk = drive_max_chunk_w;
    if (alignedChunkSize == 0) {
        alignedChunkSize = 0x10;
    }
    drive_max_chunk_w = alignedChunkSize;
    return previousMaxChunk;
}
