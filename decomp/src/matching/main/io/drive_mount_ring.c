/* MATCHING TIER-1 GROUP TU (16 fns): drive_mount_load + drive_mount_release + drive_ring_post_open + drive_ring_post_close + drive_ring_post_read + drive_entry_stored_size + drive_entry_size_field_select + rom_block_read_wait + drive_dma_slot_request_then_remainder_pump + drive_handle_position_compute + heap_alloc_with_fallback + heap_free_forward_arg_thunk + heap_sized_zero_alloc_with_flag_fallback + get_drive_dma_busy_flag + engine_mutex_create + msgq_sync_init_pair
   union 0x40004620..0x4000513c (2844 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"
#include "f5_main_ext_types.h"

/* --- member 0 (head): drive_mount_load --- */


extern s32 drive_dir_entry_count;
extern u32 drive_dir_table_base;
extern DriveSlot drive_slot_entries[2];
extern u32 drive_blob_data_base;

extern s32 string_compare_strlen_bound(u8 *, u8 *);
extern void * heap_alloc(u32, u16);
extern void heap_free();
extern s32 drive_dma_read_slot_request();
extern void drive_dma_remainder_chunk_pump();

extern DriveHandle drive_handle_table[16];
extern u8 drive_task_completion_msgq;
extern s8 drive_cmd_slot_index_w;
extern u8 drive_free_slot_count;
extern DriveCmdRec drive_cmd_stage_records_tbl[8];
extern u32 drive_ring_handle;
extern void *engine_task_self(void);
extern void * dir_tree_find_entry_by_name();
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg();
extern void drive_completion_release(s32, s32, DriveCmdRec *, u32);
extern DriveReply *drive_sync_wait_result(s32);
extern s32 drive_handle_position_compute();
extern void os_writeback_dcache(s32, s32);
extern void os_inval_dcache(s32, s32);
extern void osPiStartDma(void *, s32, s32, s32, void *, s32, void *);
extern s32 rom_dma_request_queue;
extern s32 rom_read_complete_sync;
extern void mem_zero_dcache();
extern volatile u8 g_drive_dma_busy_flag;
extern s32 osCreateMesgQueue();

s32 drive_mount_load(u8 *mountEntryName) {
    s32 i;
    s32 slot;
    u32 off;
    u32 *hdr;
    u32 d_off;
    u32 d_sz;
    void *buf;
    s32 req;
    u32 base;
    DriveSlot *ds;

    for (i = 0; i < drive_dir_entry_count; i++) {
        if (string_compare_strlen_bound(((DriveDirEntry *)drive_dir_table_base)[i].name, mountEntryName) == 0) {
            break;
        }
    }
    off = ((DriveDirEntry *)drive_dir_table_base)[i].blob_off;
    for (slot = 0; slot < 2; slot++) {
        if (drive_slot_entries[slot].active == 0) {
            break;
        }
    }
    hdr = (u32 *)heap_alloc(8, 8);
    ds = &drive_slot_entries[slot];
    if (((DriveDirEntry *)drive_dir_table_base)[i].entry_state_s32 == 0) {
        req = drive_dma_read_slot_request(drive_blob_data_base + off, hdr, 8);
        drive_dma_remainder_chunk_pump(req);
        d_off = hdr[0];
        d_sz = hdr[1] & 0x7FFFFFFF;
        heap_free(hdr);
        buf = heap_alloc(d_sz, 8);
        ds->image_buf =(u32)( buf);
        ds->active = 1;
        ds->mount_prefix = 0;
        ds->node_count = d_sz >> 5;
        ds->read_inhibit = 0;
        base = drive_blob_data_base + off;
        ds->blob_base = base;
        req = drive_dma_read_slot_request(base + d_off, buf, d_sz);
        drive_dma_remainder_chunk_pump(req);
    }
    return slot;
}
/* --- member 1: drive_mount_release --- */


s32 drive_mount_release(s32 mountIdx) {
    if (mountIdx == -1) {
        for (mountIdx = 0; (u32)mountIdx < 2; mountIdx++) {
            DriveSlot *m = &drive_slot_entries[mountIdx];
            if (m->active == 1) {
                u32 j;
                for (j = 0; j < 16; j++) {
                    if (drive_handle_table[j].active == 1 && drive_handle_table[j].slot_idx == mountIdx) {
                        drive_handle_table[j].active = 0;
                    }
                }
                heap_free(F5_PTR(void, m->image_buf));
                m->active = 0;
            }
        }
    } else {
        DriveSlot *m = &drive_slot_entries[mountIdx];
        u32 j;
        for (j = 0; j < 16; j++) {
            if (drive_handle_table[j].active == 1 && drive_handle_table[j].slot_idx == mountIdx) {
                drive_handle_table[j].active = 0;
            }
        }
        heap_free(F5_PTR(void, m->image_buf));
        m->active = 0;
    }
    return 1;
}

/* --- member 2: drive_ring_post_open --- */

static __inline__ void *find_drive_entry(s32 *drive_idx, char *name) {
    if (*drive_idx == -1) {
        u32 i;
        for (i = 0; i < 2; i++) {
            if (drive_slot_entries[i].active) {
                void *ent = dir_tree_find_entry_by_name(i, name);
                if (ent != 0) {
                    *drive_idx = i;
                    return ent;
                }
            }
        }
        return 0;
    }
    return dir_tree_find_entry_by_name(*drive_idx, name);
}

s32 drive_ring_post_open(DriveReply *async_reply, s32 drive_idx, char *name, u16 flags) {
    DriveReply reply;
    s32 task;
    void *ent;
    s8 slot;

    task = engine_task_self();
    ent = find_drive_entry(&drive_idx, name);
    if (ent == 0) {
        return 0;
    }
    osRecvMesg(&drive_task_completion_msgq, 0, 1);
    slot = drive_cmd_slot_index_w;
    drive_cmd_slot_index_w = (slot + 1) % 8;
    drive_free_slot_count--;
    osSendMesg(&drive_task_completion_msgq, 0, 0);
    if (slot == -1) {
        return 0;
    }
    drive_cmd_stage_records_tbl[slot].op = 0x8000;
    drive_cmd_stage_records_tbl[slot].task = task;
    drive_cmd_stage_records_tbl[slot].payload.open.entry =(u32)( ent);
    drive_cmd_stage_records_tbl[slot].payload.open.drive_idx = drive_idx;
    drive_cmd_stage_records_tbl[slot].payload.open.flags = flags;
    if (async_reply != 0) {
        async_reply->status = 0xFFFF;
        drive_cmd_stage_records_tbl[slot].reply =(u32)( async_reply);
        drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
        return -1;
    } else {
        drive_cmd_stage_records_tbl[slot].reply =(u32)( &reply);
        reply.status = 0x80FF;
        drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
        return drive_sync_wait_result(task)->u_result.result;
    }
}

/* --- member 3: drive_ring_post_close --- */


void drive_ring_post_close(s32 fd) {
    DriveReply reply;
    s32 task;
    s8 slot;

    task = engine_task_self();
    osRecvMesg(&drive_task_completion_msgq, 0, 1);
    slot = drive_cmd_slot_index_w;
    drive_cmd_slot_index_w = (slot + 1) % 8;
    drive_free_slot_count--;
    osSendMesg(&drive_task_completion_msgq, 0, 0);
    drive_cmd_stage_records_tbl[slot].op = 0x8001;
    drive_cmd_stage_records_tbl[slot].task = task;
    drive_cmd_stage_records_tbl[slot].reply =(u32)( &reply);
    drive_cmd_stage_records_tbl[slot].payload.close_view.drive_cmd_stage_records_tbl_sword32 = fd;
    reply.status = 0x80FF;
    drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
    drive_sync_wait_result(task);
}
/* --- member 4: drive_ring_post_read --- */


u8 drive_ring_post_read(DriveReply *async_reply, s32 fd, s32 offset, s32 size, void *buf) {
    DriveReply reply;
    s8 slot;
    s32 task;

    osRecvMesg(&drive_task_completion_msgq, 0, 1);
    slot = drive_cmd_slot_index_w;
    drive_cmd_slot_index_w = (slot + 1) % 8;
    drive_free_slot_count--;
    osSendMesg(&drive_task_completion_msgq, 0, 0);
    task = engine_task_self();
    drive_cmd_stage_records_tbl[slot].op = 0x8002;
    drive_cmd_stage_records_tbl[slot].task = task;
    drive_cmd_stage_records_tbl[slot].payload.read_view.drive_cmd_stage_records_tbl_sword32 = fd;
    drive_cmd_stage_records_tbl[slot].payload.read_view.offset = offset;
    drive_cmd_stage_records_tbl[slot].payload.read_view.size = size;
    drive_cmd_stage_records_tbl[slot].payload.read_view.buf =(u32)( buf);
    if (async_reply == 0) {
        drive_cmd_stage_records_tbl[slot].reply =(u32)( &reply);
        reply.status = 0x80FF;
        drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
        return drive_sync_wait_result(task)->u_result.err_view.err_code;
    } else {
        async_reply->status = 0xFFFF;
        drive_cmd_stage_records_tbl[slot].reply =(u32)( async_reply);
        drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
        return 0;
    }
}
/* --- member 5: drive_entry_stored_size --- */


s32 drive_entry_stored_size(s32 driveSlotIdx, const char *entryNamePtr) {
    DriveFile *e;
    s32 *slot_p = &driveSlotIdx;
    s32 extra;

    if (driveSlotIdx == -1) {
        u32 i = 0;
        do {
            if (drive_slot_entries[i].active != 0) {
                DriveFile *tmp = dir_tree_find_entry_by_name(i, entryNamePtr);
                if (tmp != 0) {
                    *slot_p = (s32)i;
                    e = tmp;
                    goto got_e;
                }
            }
            i++;
        } while (i < 2);
        e = 0;
    } else {
        e = dir_tree_find_entry_by_name((u32)driveSlotIdx, entryNamePtr);
    }
got_e:
    if (e == 0) {
        return 0;
    }
    extra = 0;
    if (((DriveSlot *)((u32)driveSlotIdx * sizeof(DriveSlot) + (u8 *)drive_slot_entries))->read_inhibit != 0 && e->stored_size != -1) {
        extra = ((e->flags & 0x44) == 0) << 6;
    }
    return (e->flags & 4) ? (e->stored_size + extra) : (e->raw_size + extra);
}

/* --- member 6: drive_entry_size_field_select --- */


s32 drive_entry_size_field_select(s32 driveSlotIdxArg, const char *entryNamePtr) {
    DriveFile *e;
    s32 *slot_p = &driveSlotIdxArg;

    if (driveSlotIdxArg == -1) {
        u32 i = 0;
        do {
            if (drive_slot_entries[i].active != 0) {
                DriveFile *tmp = dir_tree_find_entry_by_name(i, entryNamePtr);
                if (tmp != 0) {
                    *slot_p = (s32)i;
                    e = tmp;
                    goto got_e;
                }
            }
            i++;
        } while (i < 2);
        e = 0;
    } else {
        e = dir_tree_find_entry_by_name((u32)driveSlotIdxArg, entryNamePtr);
    }
got_e:
    if (e == 0) {
        return 0;
    }
    return (e->flags & 4) ? e->stored_size : e->raw_size;
}

/* --- member 7: rom_block_read_wait --- */


void rom_block_read_wait(s32 romHandle, s32 romOffsetBytes, s32 byteCount, s32 dstAddr) {
    romOffsetBytes += drive_handle_position_compute(romHandle);
    if (byteCount & 0xF) {
        os_writeback_dcache(dstAddr + (byteCount & ~0xF), 0x10);
    }
    os_inval_dcache(dstAddr, byteCount);
    osPiStartDma(&rom_dma_request_queue, 0, 0, romOffsetBytes, F5_PTR(void, dstAddr), byteCount, &rom_read_complete_sync);
    osRecvMesg(&rom_read_complete_sync, 0, 1);
}

/* --- member 8: drive_dma_slot_request_then_remainder_pump --- */

void drive_dma_slot_request_then_remainder_pump(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord)

{
  u32 dmaSlotVal;
  
  dmaSlotVal = drive_dma_read_slot_request(slotCmdWord, pBuf, byteCountWord);
  drive_dma_remainder_chunk_pump(dmaSlotVal);
  return;
}

/* --- member 9: drive_handle_position_compute --- */


s32 drive_handle_position_compute(s32 handleIdx) {
    return drive_slot_entries[drive_handle_table[handleIdx].slot_idx].blob_base + F5_PTR(DriveFile, drive_handle_table[handleIdx].file)->file_off;
}

/* --- member 10: heap_alloc_with_fallback --- */

void heap_alloc_with_fallback(u32 allocSize)

{
  int allocPtr;
  
  allocPtr = heap_alloc(allocSize,4);
  if (allocPtr == 0) {
    heap_alloc(allocSize,8);
  }
  return;
}

/* --- member 11: heap_free_forward_arg_thunk --- */

void heap_free_forward_arg_thunk(void *ptr)

{
  heap_free(ptr);
  return;
}

/* --- member 12: heap_sized_zero_alloc_with_flag_fallback --- */

int heap_sized_zero_alloc_with_flag_fallback(int elemCount, int elemSize)
{
  int wasNull;
  int allocPtr;
  elemCount = elemCount * elemSize;
  allocPtr = heap_alloc(elemCount, 4);
  wasNull = allocPtr == 0;
  if (wasNull)
  {
    allocPtr = heap_alloc(elemCount, 8);
  }
  if (allocPtr != 0)
  {
    mem_zero_dcache(allocPtr, elemCount);
  }
  return allocPtr;
}

/* --- member 13: get_drive_dma_busy_flag --- */

s32 get_drive_dma_busy_flag(void)
{
  return g_drive_dma_busy_flag;
}

/* --- member 14: engine_mutex_create --- */

int engine_mutex_create(void)

{
  u32 msgq_blk_ptr;
  
  msgq_blk_ptr = heap_alloc(0x1c,0);
  osCreateMesgQueue(msgq_blk_ptr,msgq_blk_ptr + 0x18,1);
  osSendMesg(msgq_blk_ptr,0,0);
  return msgq_blk_ptr;
}

/* --- member 15: msgq_sync_init_pair --- */

void msgq_sync_init_pair(u32 queue_base)

{
  osCreateMesgQueue(queue_base,queue_base + 0x18,1);
  osSendMesg(queue_base,0,0);
  return;
}
