/* MATCHING TIER-1 GROUP TU (4 fns): suballoc_handle_create + ring_slot_stamp_set + ring_buf_byte_remove_first + ring_head_update
   union 0x41013630..0x410137c4 (404 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"

/* --- member 0 (head): suballoc_handle_create --- */

typedef struct SuballocHandle {
    u16 cursor;
    u16 capacity;
    u32 payload_ptr;
} SuballocHandle;
extern void *heap_alloc(s32, s32);
SuballocHandle *suballoc_handle_create(u16 size) {
    SuballocHandle *block = (SuballocHandle *)heap_alloc(size + 8, 0);
    block->capacity = size;
    block->cursor = 0;
    block->payload_ptr = (u32)(block + 1);
    return block;
}

/* --- member 1: ring_slot_stamp_set --- */

void ring_slot_stamp_set(SuballocHandle *ring, u8 arg_flag_2)
{
  s32 shift_idx;
  u8 *items;

  for (shift_idx = (s16)ring->cursor; 0 < shift_idx; shift_idx--) {
    items = F5_PTR(u8, ring->payload_ptr);
    items[shift_idx] = items[shift_idx - 1];
  }
  *F5_PTR_LOAD(&ring->payload_ptr, u8) = arg_flag_2;
  ring->cursor++;
}

/* --- member 2: ring_buf_byte_remove_first --- */


void ring_buf_byte_remove_first(LruRing *ring, u8 byte_val) {
    s32 scan_idx, shift_idx;
    for (scan_idx = 0; scan_idx < (s16)ring->capacity; scan_idx++) {
        if (F5_PTR(u8, ring->items)[scan_idx] == byte_val) {
            break;
        }
    }
    for (shift_idx = scan_idx; shift_idx < ring->count - 1; shift_idx++) {
        F5_PTR(u8, ring->items)[shift_idx] = F5_PTR(u8, ring->items)[shift_idx + 1];
    }
    ring->count--;
}

/* --- member 3: ring_head_update --- */


void ring_head_update(LruRing *ringBufPtr, u8 ringByteValue) {
    s32 i;
    if (ringBufPtr->count < 2) {
        return;
    }
    for (i = 0; i < ringBufPtr->count; i++) {
        if (F5_PTR(u8, ringBufPtr->items)[i] == ringByteValue) {
            break;
        }
    }
    if (i != 0) {
        for (i = i - 1; i >= 0; i--) {
            F5_PTR(u8, ringBufPtr->items)[i + 1] = F5_PTR(u8, ringBufPtr->items)[i];
        }
        F5_PTR(u8, ringBufPtr->items)[0] = ringByteValue;
    }
}
