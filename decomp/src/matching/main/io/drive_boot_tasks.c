/* MATCHING TIER-1 GROUP TU (9 fns): spawn_boot_asset_tasks + drive_dma_read_slot_request + drive_dma_remainder_chunk_pump + drive_dma_single_chunk_step + dir_tree_find_entry_by_name + drive_task_ring_stage_by_kind + drive_handle_slot_allocate + inst_rec_table_author_family + drive_task_ring_worker_loop
   union 0x40003330..0x40004620 (4848 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"
#include "f5_main_ext_types.h"

/* --- member 0 (head): spawn_boot_asset_tasks --- */


extern u32 drive_max_chunk_w;
extern MsgQ spawn_boot_asset_tasks_msgq[8];
extern s32 spawn_boot_asset_tasks_msgq_buf_first[8];
extern s32 boot_asset_task_msgq;
extern s32 spawn_boot_asset_tasks_msgq_buf_second;
extern s32 g_pi_mgr_cmd_queue;
extern s32 g_pi_mgr_cmd_buf;
extern DriveSlot drive_slot_entries[];
extern DriveHandle drive_handle_table[16];
extern s32 boot_asset_idx;
extern s32 drive_slot_countdown_w;
extern volatile u8 g_drive_dma_busy_flag;
extern u32 drive_dir_entry_count;
extern u32 drive_dir_table_base;
extern u8 boot_asset_tasks_byte_buffer[];
extern u8 g_drive_dir_table_rom_addr[];
extern u8 g_drive_blob_data_rom_addr[];
extern u32 drive_blob_data_base;
extern s32 drive_task_completion_msgq;
extern u32 drive_ring_handle;
extern u8 g_drive_worker_task_name[];
extern s32 rom_read_complete_sync;
extern s32 rom_read_complete_msgq_buf;
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osSendMesg();
extern void osCreatePiManager(s32, void *, void *, s32);
extern void * heap_alloc(u32, u16);
extern s32 drive_dma_read_slot_request();
extern void drive_dma_remainder_chunk_pump();
extern void msgq_sync_init_pair(void *);
extern void secondary_task_bootstrap(void);
extern s32 engine_task_alloc_thunk(s32, s32, s32, void (*)(void *), void *);
extern void engine_task_start(s32);
extern void drive_task_ring_worker_loop();

extern u32 drive_boot_tasks_table[8];
extern u32 drive_dma_slot_request_table[8];
extern u32 drive_boot_tasks_table_first[8];
extern u32 g_drive_dma_slot_rem_bytes[8];
extern u32 drive_slot_read_offsets[8];
extern u32 drive_slot_transferred_bytes[8];
extern MsgQ msg_q_table[8];
extern s32 osRecvMesg();
extern void osYieldThread(void);
extern s32 drive_dma_completion_release_cycle(void);
extern void os_writeback_dcache(void *, u32);
extern void os_inval_dcache(void *, u32);
extern s32 osPiStartDma(void *, s32, s32, u32, void *, u32, void *);
extern u8 dir_tree_entry_name_byte_buffer[];
extern void name_table_entry_walk(u8 *, DriveSlot *);
extern s32 get_string_length(u8 *);
extern void dir_name_entry_walk(u8 *, u8 *);
extern u8 *str_char_search(u8 *, s32);
extern void record_name_field_copy(u8 *, u8 *, s32);
extern s32 string_compare_max_len_bound(u8 *, u8 *, s32);
extern signed char g_drive_task_ring_tail_idx;
extern u8 drive_dispatch_counter;
extern DriveRingSlot g_drive_task_ring_slots[];
extern s8 drive_worker_head_index;
extern void heap_free();
extern void c_memcpy(void *, u32, s32);
extern void inflateEnd(void *);
extern void inflateInit_(void *, void *, s32);
extern s32 inflate(void *, s32);
extern s32 inst_rec_table_author_ptr_value;
extern u8 drive_cmd_slot_index_w;
extern u8 drive_free_slot_count;
extern u32 drive_sync_wait_result(s32);
extern s32 queue_sync_acquire_gate(s32);
extern void drive_completion_release(void *, s32, DriveReply *, u32);

void spawn_boot_asset_tasks(void)
{
  u32 i;
  s32 slot;
  drive_max_chunk_w = 0x4000;
  for (i = 0; (s32)i < 8; i++)
  {
    osCreateMesgQueue(&spawn_boot_asset_tasks_msgq[i], &spawn_boot_asset_tasks_msgq_buf_first[i], 1);
  }

  osCreateMesgQueue(&boot_asset_task_msgq, &spawn_boot_asset_tasks_msgq_buf_second, 1);
  osSendMesg(&boot_asset_task_msgq, 1, 0);
  osCreatePiManager(0x96, &g_pi_mgr_cmd_queue, &g_pi_mgr_cmd_buf, 8);
  for (i = 1; (s32)i >= 0; i--)
  {
    drive_slot_entries[i].active = 0;
  }

  for (i = 15; (s32)i >= 0; i--)
  {
    drive_handle_table[i].active = 0;
  }

  i = (u32) boot_asset_tasks_byte_buffer;
  boot_asset_idx = 0;
  drive_slot_countdown_w = 8;
  g_drive_dma_busy_flag = 0;
  drive_dir_entry_count = i >> 5;
  drive_dir_table_base = (u32)heap_alloc(i, 0x80);
  slot = drive_dma_read_slot_request(g_drive_dir_table_rom_addr, (void *)drive_dir_table_base, i);
  drive_dma_remainder_chunk_pump(slot);
  drive_blob_data_base = (u32)g_drive_blob_data_rom_addr;
  msgq_sync_init_pair(&drive_task_completion_msgq);
  secondary_task_bootstrap();
  drive_ring_handle = (u32)(engine_task_alloc_thunk(8, 0x1000, 0x20, drive_task_ring_worker_loop, g_drive_worker_task_name));
  engine_task_start(drive_ring_handle);
  osCreateMesgQueue(&rom_read_complete_sync, &rom_read_complete_msgq_buf, 1);
}

/* --- member 1: drive_dma_read_slot_request --- */


s32 drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord) {
    s32 slot;
    u32 chunk;

    osRecvMesg(&boot_asset_task_msgq, 0, 1);
    slot = boot_asset_idx;
    boot_asset_idx = (slot + 1) % 8;
    chunk = byteCountWord;
    if (drive_max_chunk_w < chunk) {
        chunk = drive_max_chunk_w;
    }
    drive_boot_tasks_table[slot] = (u32)pBuf;
    drive_dma_slot_request_table[slot] = byteCountWord;
    drive_boot_tasks_table_first[slot] = slotCmdWord;
    g_drive_dma_slot_rem_bytes[slot] = byteCountWord;
    drive_slot_read_offsets[slot] = 0;
    drive_slot_transferred_bytes[slot] = chunk;
    while (drive_dma_completion_release_cycle() != 0) {
        osYieldThread();
    }
    g_drive_dma_busy_flag = 0;
    if (chunk & 0xF) {
        os_writeback_dcache(pBuf + (chunk & ~0xFU), 0x10);
    }
    os_inval_dcache(pBuf, chunk);
    osPiStartDma(&msg_q_table[slot], 0, 0, slotCmdWord, pBuf, chunk, &spawn_boot_asset_tasks_msgq[slot]);
    g_drive_dma_busy_flag = 1;
    drive_slot_countdown_w--;
    osSendMesg(&boot_asset_task_msgq, 1, 1);
    return slot;
}

/* --- member 2: drive_dma_remainder_chunk_pump --- */


void drive_dma_remainder_chunk_pump(s32 slot) {
    do {
        u32 rem;
        u32 off;
        u32 chunk;
        u8 *dst;
        u32 src;

        osRecvMesg(&spawn_boot_asset_tasks_msgq[slot], 0, 1);
        g_drive_dma_busy_flag = 0;
        rem = g_drive_dma_slot_rem_bytes[slot] - drive_slot_transferred_bytes[slot];
        off = drive_slot_read_offsets[slot] + drive_slot_transferred_bytes[slot];
        g_drive_dma_slot_rem_bytes[slot] = rem;
        drive_slot_read_offsets[slot] = off;
        if (rem == 0) {
            break;
        }
        chunk = rem;
        if (drive_max_chunk_w < chunk) {
            chunk = drive_max_chunk_w;
        }
        drive_slot_transferred_bytes[slot] = chunk;
        dst = ((u8 *)drive_boot_tasks_table[slot]) + off;
        src = drive_boot_tasks_table_first[slot] + off;
        while (drive_dma_completion_release_cycle() != 0) {
            osYieldThread();
        }
        if (chunk & 0xF) {
            os_writeback_dcache(dst + (chunk & ~0xFU), 0x10);
        }
        os_inval_dcache(dst, chunk);
        osPiStartDma(&msg_q_table[slot], 0, 0, src, dst, chunk, &spawn_boot_asset_tasks_msgq[slot]);
        g_drive_dma_busy_flag = 1;
    } while (g_drive_dma_slot_rem_bytes[slot] != 0);
    drive_slot_countdown_w++;
    drive_dma_completion_release_cycle();
}

/* --- member 3: drive_dma_single_chunk_step --- */


s32 drive_dma_single_chunk_step(s32 slot) {
    if (osRecvMesg(&spawn_boot_asset_tasks_msgq[slot], 0, 1) != -1) {
        u32 rem;
        u32 off;
        g_drive_dma_busy_flag = 0;
        rem = g_drive_dma_slot_rem_bytes[slot] - drive_slot_transferred_bytes[slot];
        off = drive_slot_read_offsets[slot] + drive_slot_transferred_bytes[slot];
        g_drive_dma_slot_rem_bytes[slot] = rem;
        drive_slot_read_offsets[slot] = off;
        if (rem != 0) {
            u32 chunk = rem;
            u8 *dst;
            u32 src;
            if (drive_max_chunk_w < chunk) {
                chunk = drive_max_chunk_w;
            }
            dst = ((u8 *)drive_boot_tasks_table[slot]) + off;
            src = drive_boot_tasks_table_first[slot] + off;
            drive_slot_transferred_bytes[slot] = chunk;
            while (drive_dma_completion_release_cycle() != 0) {
                osYieldThread();
            }
            if (chunk & 0xF) {
                os_writeback_dcache(dst + (chunk & ~0xFU), 0x10);
            }
            os_inval_dcache(dst, chunk);
            osPiStartDma(&msg_q_table[slot], 0, 0, src, dst, chunk, &spawn_boot_asset_tasks_msgq[slot]);
            g_drive_dma_busy_flag = 1;
            return 0;
        }
        drive_slot_countdown_w++;
        drive_dma_completion_release_cycle();
        return 1;
    }
    return 0;
}

/* --- member 4: dir_tree_find_entry_by_name --- */


DirNode *dir_tree_find_entry_by_name(s32 dirIdxWord, u8 *pNameToFind) {
    u8 buf[256];
    u8 part[64];
    DirNode *dir;
    s32 rem;
    u8 *cur;
    u8 *slash;

    name_table_entry_walk(buf, &drive_slot_entries[dirIdxWord]);
    if (buf[0] != 0 && buf[get_string_length(buf) - 1] != '/') {
        dir_name_entry_walk(buf, dir_tree_entry_name_byte_buffer);
    }
    dir_name_entry_walk(buf, pNameToFind);
    dir_name_entry_walk(buf, dir_tree_entry_name_byte_buffer);

    dir = F5_PTR(void, drive_slot_entries[dirIdxWord].image_buf);
    rem = drive_slot_entries[dirIdxWord].node_count;
    cur = buf;
    slash = str_char_search(cur, '/');
    record_name_field_copy(part, cur, slash - cur);
    part[slash - cur] = 0;
    cur = slash + 1;

    do {
        if (string_compare_max_len_bound(part, dir->name, 0x10) != 0) {
            if (dir->flags & 0x80) {
                u32 skip = dir->size >> 5;
                dir += skip;
                rem -= skip;
            } else {
                dir++;
                rem--;
            }
        } else {
            if (dir->flags & 0x80) {
                rem = dir->size >> 5;
                slash = str_char_search(cur, '/');
                dir++;
                record_name_field_copy(part, cur, slash - cur);
                part[slash - cur] = 0;
                cur = slash + 1;
                rem--;
            } else {
                return dir;
            }
        }
    } while (rem > 0);
    return 0;
}

/* --- member 5: drive_task_ring_stage_by_kind --- */


s32 drive_task_ring_stage_by_kind(TaskArg *taskArgPtr) {
    signed char idx = g_drive_task_ring_tail_idx;

    g_drive_task_ring_tail_idx = (idx + 1) % 8;
    drive_dispatch_counter--;
    g_drive_task_ring_slots[idx].active = 1;
    g_drive_task_ring_slots[idx].slot_seq_no = 0;
    F5_PTR_STORE(&g_drive_task_ring_slots[idx].req, TaskArg, taskArgPtr);
    switch (taskArgPtr->kind) {
    case DRIVE_TASK_OPEN:
        g_drive_task_ring_slots[idx].kind = 0;
        break;
    case DRIVE_TASK_CLOSE:
        g_drive_task_ring_slots[idx].kind = 1;
        break;
    case DRIVE_TASK_READ:
        g_drive_task_ring_slots[idx].kind = 2;
        g_drive_task_ring_slots[idx].flags = 0;
        g_drive_task_ring_slots[idx].buf48 = 0;
        break;
    }
    return 1;
}

/* --- member 6: drive_handle_slot_allocate --- */


void drive_handle_slot_allocate(u32 *handleIdxOut) {
    u32 slotIdx;
    DriveRingReq *mountRecPtr;

    for (slotIdx = 0; slotIdx < 16; slotIdx++) {
        if (drive_handle_table[slotIdx].active == 0) {
            break;
        }
    }
    drive_handle_table[slotIdx].active = 1;
    mountRecPtr = ((DriveRingReq *)g_drive_task_ring_slots[drive_worker_head_index].req);
    drive_handle_table[slotIdx].file = mountRecPtr->part.handle_idx;
    drive_handle_table[slotIdx].slot_idx = mountRecPtr->part.arg_word;
    *handleIdxOut = slotIdx;
}

/* --- member 7: inst_rec_table_author_family --- */
/* improved_v63: dist 75.838->94.720% exact 536->588/1504 dw 355->229 | gcc295_fpfix_o2_r4k_cop1_gas0 | 64/78 BBs MATCH, stack=0 branch=0; fixed 3-branch dma tail-merge, post-call total_out, next_out/avail_out order, prologue *arg0=0; remaining: 1 extra insn (+4B) at if(flags&0x400) delay-slot addiu dup + buf48/flags strict-aliasing reorder */


s32 inst_rec_table_author_family(u8 *pStatusOutByte) {
    s32 head = drive_worker_head_index;
    DriveRingReq *req = F5_PTR(DriveRingReq, g_drive_task_ring_slots[head].req);
    DriveRingSlot *slot;
    DriveReqPart *req_part;
    DriveHandle *handle;
    DriveFile *file;
    u8 *p;

    handle = &drive_handle_table[req->part.handle_idx];
    *pStatusOutByte = 0;
    slot = &g_drive_task_ring_slots[head];
    req_part = &req->part;
    file = (F5_PTR_LOAD(&handle->file, DriveFile));
    if (file->stored_size == -1 || (file->flags & 4)) {
        if (drive_slot_entries[handle->slot_idx].read_inhibit != 0) {
            return 0;
        }
        if (slot->flags & 0x8000) {
            if (drive_dma_single_chunk_step(slot->dma_slot) == 1) {
                if (slot->odd_flag == 0) {
                    return 1;
                }
                if (slot->flags & 0x400) {
                    c_memcpy(F5_PTR(u8, req_part->buf_ptr_u.p), slot->buf48, 1);
                    heap_free(slot->buf48);
                    slot->buf48 = 0;
                    return 1;
                }
                slot->flags = (slot->flags & 0x7FFF) | 0x800;
                return 0;
            }
            return 0;
        }
        if (slot->flags & 0x800) {
            DriveFile *driveFile;
            s32 sidx;
            u32 len;
            u32 buf = heap_alloc(0x10, 8U);
            u32 off = req_part->arg_word - 1;
            slot->buf48 = buf;
            len = req_part->len;
            p = F5_PTR(u8, req_part->buf_ptr_u.p);
            driveFile = (F5_PTR_LOAD(&handle->file, DriveFile));
            req_part->arg_word = off + len;
            sidx = handle->slot_idx;
            p = p + (len - 1);
            req_part->buf_ptr_u.p = (u32)p;
            slot->flags |= 0x8400;
            slot->dma_slot = drive_dma_read_slot_request(
                drive_slot_entries[sidx].blob_base + driveFile->file_off + req_part->arg_word,
                slot->buf48, 8);
        } else {
            slot->odd_flag = req_part->len & 1;
            if (req_part->len == 1) {
                u32 buf = heap_alloc(0x10, 8U);
                u16 fl = slot->flags;
                s32 addr = drive_slot_entries[handle->slot_idx].blob_base + (F5_PTR_LOAD(&handle->file, DriveFile))->file_off + req_part->arg_word;
                slot->buf48 = buf;
                slot->flags = fl | 0x8400;
                slot->dma_slot = drive_dma_read_slot_request(addr, buf, 8);
            } else {
                slot->flags |= 0x8000;
                slot->dma_slot = drive_dma_read_slot_request(
                    drive_slot_entries[handle->slot_idx].blob_base + file->file_off + req_part->arg_word,
                    *(u32 *)&req_part->buf_ptr_u.p, req_part->len - slot->odd_flag);
            }
        }
        return 0;
    }

    if (drive_slot_entries[handle->slot_idx].read_inhibit != 0) {
        return 0;
    }
    {
    u16 fl = slot->flags;
    if (!(fl & 0x4000)) {
        DriveFile *driveFile2;
        s32 odd;
        u32 buf;
        slot->flags = fl | 0x4000;
        buf = heap_alloc(0x1000, 8U);
        driveFile2 = (F5_PTR_LOAD(&handle->file, DriveFile));
        slot->rom_pos = drive_slot_entries[handle->slot_idx].blob_base + driveFile2->file_off;
        slot->dma_off = 0;
        odd = driveFile2->stored_size & 1;
        slot->odd_flag = odd;
        slot->dma_rem = ((driveFile2->stored_size + 1) >> 1) * 2;
        slot->buf48 = buf;
        slot->last_dma = 0;
        slot->out_pos = 0;
        slot->prev_total_out = 0;
        slot->out_rem = F5_PTR(DriveRingReq, slot->req)->part.len;
        if (req_part->arg_word != 0) {
            slot->flags |= 0x1000;
        } else {
            slot->flags |= 0x200;
        }
        slot->zalloc = 0;
        slot->zfree = 0;
        slot->z_opaque = 0;
        inflateInit_(&slot->next_in, &inst_rec_table_author_ptr_value, 0x38);
        fl = slot->flags;
    }
    if (fl & 0x2000) {
        DriveRingReq *r2 = F5_PTR(DriveRingReq, slot->req);
        u32 out_pos = slot->out_pos;
        u32 target = r2->part.arg_word;
        u32 req_len = r2->part.len;
        if (out_pos < target) {
            s32 ok;
            s32 total_out;
            if (!(fl & 0x800)) {
                u32 rem = target - out_pos;
                if (req_len < rem) {
                    rem = req_len;
                }
                slot->chunk_len = rem;
                if (rem >= 0x1001U) {
                    slot->chunk_len = 0x1000U;
                }
                slot->next_out =(u32)( F5_PTR(DriveRingReq, slot->req)->part.buf_ptr_u.p);
                slot->avail_out = slot->chunk_len;
            } else {
                slot->flags = fl & 0xF7FF;
            }
            if (slot->flags & 0x400) {
                slot->flags &= 0xFBFF;
                slot->next_out =(u32)( F5_PTR(DriveRingReq, slot->req)->part.buf_ptr_u.p);
                slot->avail_out = slot->chunk_len;
            }
            ok = (u32)inflate(&slot->next_in, 1) < 2U;
            total_out = slot->total_out;
            slot->out_pos += total_out - slot->prev_total_out;
            slot->prev_total_out = total_out;
            if (ok) {
                if (slot->avail_in == 0) {
                    if (slot->avail_out != 0) {
                        slot->flags |= 0x800;
                    }
                    slot->flags &= 0xDFFF;
                }
                if (slot->avail_out == 0) {
                    slot->next_out =(u32)( F5_PTR(DriveRingReq, slot->req)->part.buf_ptr_u.p);
                    slot->avail_out = slot->chunk_len;
                }
                if (slot->out_pos >= target) {
                    slot->flags |= 0x200;
                }
                return 0;
            }
        } else {
            s32 zret;
            s32 total_out;
            s32 delta;
            if (fl & 0x200) {
                slot->flags = fl & 0xFDFF;
                p = F5_PTR(u8, r2->part.buf_ptr_u.p);
                slot->next_out =(u32)( p);
            }
            if (slot->avail_out == 0) {
                u32 rem = slot->out_rem;
                if (rem >= 0x1001U) {
                    rem = 0x1000;
                }
                slot->avail_out = rem;
            }
            zret = inflate(&slot->next_in, 1);
            total_out = slot->total_out;
            delta = total_out - slot->prev_total_out;
            slot->out_rem -= delta;
            slot->out_pos += delta;
            slot->prev_total_out = total_out;
            if ((u32)zret < 2U) {
                if (slot->avail_in == 0) {
                    slot->flags &= 0xDFFF;
                }
                if (zret != 0) {
                    inflateEnd(&slot->next_in);
                    return 1;
                }
                return 0;
            }
        }
    }
    if (!(slot->flags & 0x8000)) {
        u32 rem = slot->dma_rem;
        slot->flags |= 0x8000;
        if (rem >= 0x1000U) {
            slot->last_dma = 0x1000U;
        } else {
            slot->last_dma = rem;
        }
        slot->dma_slot = drive_dma_read_slot_request(slot->rom_pos + slot->dma_off, slot->buf48, slot->last_dma);
        slot->dma_rem -= slot->last_dma;
        if (slot->dma_rem == 0 && slot->odd_flag != 0) {
            slot->last_dma -= 1;
        }
        slot->dma_off += slot->last_dma;
        slot->next_in =(u32)( (u8 *)slot->buf48);
        slot->avail_in = slot->last_dma;
    } else if (drive_dma_single_chunk_step(slot->dma_slot) == 1) {
        slot->flags = (slot->flags & 0x7FFF) | 0x2000;
    }
    }
    return 0;
}

/* --- member 8: drive_task_ring_worker_loop --- */


void drive_task_ring_worker_loop(s32 *pQueueWord) {
    s32 i;
    s32 busy;
    u8 read_status;
    s32 open_handle;

    for (i = 0; i < 8; i++) {
        g_drive_task_ring_slots[i].active = 0;
    }
    busy = 0;
    g_drive_task_ring_tail_idx = 0;
    drive_cmd_slot_index_w = 0;
    drive_dispatch_counter = drive_free_slot_count = 8;
    drive_worker_head_index = 0;

    while (1) {
        if (busy == 0) {
            busy = 1;
            drive_task_ring_stage_by_kind(drive_sync_wait_result(*pQueueWord));
        } else {
            s32 msg = queue_sync_acquire_gate(*pQueueWord);
            if (msg != 0) {
                drive_task_ring_stage_by_kind(((u32)msg));
                busy = 1;
            }
            {
                DriveRingSlot *slot = &g_drive_task_ring_slots[drive_worker_head_index];
                if (slot->active != 0) {
                    s32 done;
                    switch (slot->kind) {
                        case DRIVE_TASK_OPEN:
                            drive_handle_slot_allocate(&open_handle);
                            F5_PTR(DriveReply, F5_PTR(DriveRingReq, slot->req)->reply)->u_result.result = open_handle;
                            done = 1;
                            break;
                        case DRIVE_TASK_CLOSE:
                            drive_handle_table[F5_PTR(DriveRingReq, g_drive_task_ring_slots[drive_worker_head_index].req)->part.handle_idx].active = 0;
                            done = 1;
                            break;
                        case DRIVE_TASK_READ: {
                            s32 read_done = inst_rec_table_author_family(&read_status);
                            done = read_done;
                            if (read_done == 1) {
                                heap_free(((void *)slot->buf48));
                                F5_PTR(DriveReply, F5_PTR(DriveRingReq, slot->req)->reply)->u_result.result = read_status;
                            }
                            break;
                        }
                        default:
                            done = 1;
                            break;
                    }
                    if (done == 1) {
                        drive_completion_release( (void *)drive_ring_handle, F5_PTR(DriveRingReq, slot->req)->task, F5_PTR(DriveReply, F5_PTR(DriveRingReq, slot->req)->reply), 1);
                        g_drive_task_ring_slots[drive_worker_head_index].active = 0;
                        drive_worker_head_index = (drive_worker_head_index + 1) % 8;
                        drive_dispatch_counter++;
                        osRecvMesg(((u8 *)(&drive_task_completion_msgq)), 0, 1);
                        drive_free_slot_count++;
                        osSendMesg(((u8 *)(&drive_task_completion_msgq)), 0, 0);
                    }
                    if (g_drive_task_ring_slots[drive_worker_head_index].active == 0) {
                        busy = 0;
                    }
                }
            }
            osYieldThread();
        }
    }
}
