/* MATCHING TIER-1 GROUP TU (14 fns): heap_tertiary_region_lazy_build + heap_alloc + heap_free + heap_region_init_reserve_desc_blocks + heap_region_reinit_and_reserve_descs + heap_free_cell_size_sum + heap_largest_free_cell_size + heap_role_region_build_from_base_size + write_app_nmi_buffer_addr_and_size + get_dslot_dev_base_offset + heap_region_build_and_reserve_descs + heap_tertiary_region_ptr_zero + heap_release_cell_and_coalesce_neighbors + assert_fail_format_copy_and_halt
   union 0x400017d0..0x40002634 (3684 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"
#include "types.h"

/* --- member 0 (head): heap_tertiary_region_lazy_build --- */


extern u32 heap_region_tertiary_pp;
extern u8 g_heap_tertiary_inhibit_flag;
extern u32 mode_starter_fptr_pp;
extern FbInfo fb0_base_w;
extern u32 vi_free_slot_wait_value(void);
extern u32 coldtbl_wh_frame_size_bytes(void);
extern void heap_region_build_and_reserve_descs(F5Ptr32 *head_pp, u32 count, HeapDesc *descs, u32 start, u32 end, u8 init_flag);

extern u8 heap_mutex;
extern F5Ptr32 g_heap_region_secondary_head;
extern F5Ptr32 heap_head_cell_p;
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern HeapSaveState heap_desc_array_p;
extern void msgq_sync_init_pair(void *);
extern u8 osAppNMIBuffer[];
extern s32 boot_type_flag_w;
extern s32 sprintf(char *dst, const char *fmt, ...);
extern void record_name_field_copy(u8 *dst, const char *src, u32 len);
extern const char assert_fail_format_copy_buffer[];
/* [pc_port] Track exact borrowed FB slice so release never uses stale coldtbl dims. */
static u32 s_pc_tertiary_fb_base = 0;
static u32 s_pc_tertiary_fb_size = 0;
/* [pc_port state] Save/restore borrowed tertiary FB slice metadata. */
void pc_state_heap_rw(int save, u32 *base, u32 *size)
{
    if (save) {
        if (base) {
            *base = s_pc_tertiary_fb_base;
        }
        if (size) {
            *size = s_pc_tertiary_fb_size;
        }
    } else {
        if (base) {
            s_pc_tertiary_fb_base = *base;
        }
        if (size) {
            s_pc_tertiary_fb_size = *size;
        }
    }
}
void heap_tertiary_region_lazy_build(void)
{
  HeapDesc descs[8];
  u32 base;
  if (heap_region_tertiary_pp == 0 && g_heap_tertiary_inhibit_flag == 0 && (((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 0x80) == 0)
  {
    u32 fb_sz = coldtbl_wh_frame_size_bytes();
    base = vi_free_slot_wait_value();
    s_pc_tertiary_fb_base = base;
    s_pc_tertiary_fb_size = fb_sz;
    if (((((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 0x200) != 0) || ((descs[0].size = fb0_base_w.pool_end - (descs[0].start = base + fb_sz)) == 0))
    {
      do {
          heap_region_build_and_reserve_descs((F5Ptr32 *)&heap_region_tertiary_pp, 0, 0, base, base + fb_sz, 1);
      } while (0);
    }
    else
    {
      heap_region_build_and_reserve_descs((F5Ptr32 *)&heap_region_tertiary_pp, 1, descs, base, fb0_base_w.pool_end + fb_sz, 1);
    }
  }
}

/* --- member 1: heap_alloc --- */


void *heap_alloc(u32 size, u16 flags) {
    HeapBlockHdr *regions[16];
    u32 n_regions;
    u32 i;
    HeapBlockHdr *best;
    void *ret = 0;

    if (size != 0) {
        osRecvMesg(&heap_mutex, 0, 1);
        size = (size + 0xF) & ~0xF;
        if (flags & 4) {
            heap_tertiary_region_lazy_build();
            if (heap_region_tertiary_pp == 0) {
                goto unlock;
            }
            regions[0] = (HeapBlockHdr *)heap_region_tertiary_pp;
            n_regions = 1;
        } else if (g_heap_region_secondary_head != 0) {
            if (flags & 0x10) {
                regions[0] = (HeapBlockHdr *)g_heap_region_secondary_head;
                regions[1] = (HeapBlockHdr *)heap_head_cell_p;
            } else {
                regions[0] = (HeapBlockHdr *)heap_head_cell_p;
                regions[1] = (HeapBlockHdr *)g_heap_region_secondary_head;
            }
            n_regions = 2;
        } else {
            regions[0] = (HeapBlockHdr *)heap_head_cell_p;
            n_regions = 1;
        }
        best = 0;
        for (i = 0; i < n_regions; i++) {
            HeapBlockHdr *cur = regions[i];
            while (!(cur->flags & 8)) {
                if ((cur->flags & 1) && cur->size >= size) {
                    best = cur;
                    if ((flags & 0x88) != 8) {
                        break;
                    }
                }
                cur = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
            }
            if (best != 0) {
                ret = best + 1;
                best->flags = 2;
                best->tag = (u8)flags;
                if (size != best->size && (best->size - size) >= 0x20) {
                    cur = (HeapBlockHdr *)&((u8 *)ret)[size];
                    cur->flags = 1;
                    cur->size = best->size - size - 0x10;
                    best->size = size;
                }
                break;
            }
        }
unlock:
        osSendMesg(&heap_mutex, 0, 0);
    }
    return ret;
}

/* --- member 2: heap_free --- */


static __inline__ u8 heap_free_region(HeapBlockHdr *cur, HeapBlockHdr *target) {
    HeapBlockHdr *prev = 0;
    while (!(cur->flags & 8)) {
        HeapBlockHdr *next = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
        if (cur->flags & 2) {
            if (target == cur) {
                if (((cur->flags >> 2) ^ 1) & 1) {
                    target->flags = 1;
                    if ((next->flags & 1) && !(next->flags & 4)) {
                        target->size += 0x10 + next->size;
                    }
                    if (prev != 0 && (prev->flags & 1) && !(prev->flags & 4)) {
                        prev->size += 0x10 + cur->size;
                    }
                    return 1;
                }
                return 0;
            }
        }
        prev = cur;
        cur = next;
    }
    return 0;
}

void heap_free(void *ptr) {
    if (ptr != 0) {
        HeapBlockHdr *target;
        osRecvMesg(&heap_mutex, 0, 1);
        target = (HeapBlockHdr *)((u8 *)ptr - 0x10);
        if (!heap_free_region((HeapBlockHdr *)heap_head_cell_p, target)) {
            if (g_heap_region_secondary_head == 0 || !heap_free_region((HeapBlockHdr *)g_heap_region_secondary_head, target)) {
                if (heap_region_tertiary_pp != 0) {
                    heap_free_region((HeapBlockHdr *)heap_region_tertiary_pp, target);
                }
            }
        }
        osSendMesg(&heap_mutex, 0, 0);
    }
}

/* --- member 3: heap_region_init_reserve_desc_blocks --- */


static __inline__ void heap_inline_desc_init(F5Ptr32 *head_pp, u32 descCountWord, HeapPinEntry *pPinEntries, HeapBlockHdr *pHeapRegionStart, HeapBlockHdr *pHeapRegionEnd, u8 init_flag) {
    HeapBlockHdr *tail;
    HeapBlockHdr *cur;
    u32 i;

    msgq_sync_init_pair(&heap_mutex);
    if (init_flag != 0) {
        *head_pp = (F5Ptr32)(u32)pHeapRegionStart;
        ((HeapBlockHdr *)*head_pp)->flags = 1;
        ((HeapBlockHdr *)*head_pp)->tag = 0;
        tail = (HeapBlockHdr *)*head_pp;
        tail->size = ((u32)(((u8 *)pHeapRegionEnd) - ((u8 *)pHeapRegionStart))) - 0x20;
    } else {
        HeapBlockHdr *next = pHeapRegionStart;
        do {
            tail = next;
            next = (HeapBlockHdr *)&((((u8 *)tail) + tail->size))[0x10];
        } while (!(next->flags & 8));
        tail->size = ((u32)(((u8 *)pHeapRegionEnd) - ((u8 *)tail))) - 0x20;
    }

    pHeapRegionEnd[-1].flags = 8;
    pHeapRegionEnd[-1].tag = 0;
    pHeapRegionEnd[-1].size = 0;

    for (i = 0; i < descCountWord; i++) {
        HeapBlockHdr *target = (HeapBlockHdr *)(((u8 *)pPinEntries[i].block_ptr) - 0x10);
        u32 sz;
        cur = (HeapBlockHdr *)*head_pp;
        sz = (pPinEntries[i].size + 0xF) & (~0xF);
        while (!(cur->flags & 8)) {
            HeapBlockHdr *next = (HeapBlockHdr *)&((((u8 *)cur) + cur->size))[0x10];
            if ((((u32)target) >= ((u32)cur)) && (((u32)target) < ((u32)next))) {
                target->flags = 6;
                target->tag = 0;
                if (target != cur) {
                    cur->size = ((u32)(((u8 *)target) - ((u8 *)cur))) - 0x10;
                }
                {
                    u32 avail = ((u32)(((u8 *)next) - ((u8 *)target))) - 0x10;
                    if (avail != sz) {
                        if ((avail - sz) >= 0x21U) {
                            cur = (HeapBlockHdr *)&((((u8 *)target) + sz))[0x10];
                            cur->flags = 1;
                            cur->tag = 0;
                            cur->size = (avail - sz) - 0x10;
                        } else {
                            sz = avail;
                        }
                    }
                    target->size = sz;
                }
                break;
            }
            cur = next;
        }
    }
}

void heap_region_init_reserve_desc_blocks(u32 descCountWord, HeapPinEntry *pPinEntries, HeapBlockHdr *pHeapRegionStart, HeapBlockHdr *pHeapRegionEnd) {
    u8 e_slot;
    (void)&e_slot;
    heap_desc_array_p.entries = (u32)(pPinEntries);
    heap_desc_array_p.count = descCountWord;
    heap_desc_array_p.start = (u32)(pHeapRegionStart);
    heap_desc_array_p.end = (u32)(pHeapRegionEnd);
    heap_inline_desc_init(&heap_head_cell_p, descCountWord, pPinEntries, pHeapRegionStart, pHeapRegionEnd, 1);
    g_heap_region_secondary_head = 0;
    heap_region_tertiary_pp = 0;
}

/* --- member 4: heap_region_reinit_and_reserve_descs --- */


inline static void heap_free_pinned(HeapBlockHdr *cur, HeapBlockHdr *target)
{
  HeapBlockHdr *prev = 0;
  while (!(cur->flags & 8))
  {
    HeapBlockHdr *next = (HeapBlockHdr *) ((((u8 *) cur) + cur->size) + 0x10);
    if (cur->flags & 2)
    {
      if (target == cur)
      {
        target->flags = 1;
        if ((next->flags & 1) && (!(next->flags & 4)))
        {
          target->size += 0x10 + next->size;
        }
        if (((prev != 0) && (prev->flags & 1)) && (!(prev->flags & 4)))
        {
          prev->size += 0x10 + cur->size;
        }
        return;
      }
    }
    prev = cur;
    cur = next;
  }

}

void heap_region_reinit_and_reserve_descs(u32 descCountWord, HeapPinEntry *pPinEntries, HeapBlockHdr *pHeapStart, HeapBlockHdr *pHeapEnd)
{
  HeapBlockHdr *cur;
  HeapBlockHdr *last;
  u32 i;
  u8 e_slot;
  F5Ptr32 *head_pp;
  (void)&e_slot;
  heap_desc_array_p.entries = (u32)(pPinEntries);
  heap_desc_array_p.count = descCountWord;
  heap_desc_array_p.start = (u32)(pHeapStart);
  heap_desc_array_p.end = (u32)(pHeapEnd);
  {
    HeapBlockHdr *c1 = (HeapBlockHdr *)heap_head_cell_p;
    while (!(c1->flags & 8))
    {
      if ((c1->flags & 6) && (!(c1->tag & 0x80)))
      {
        heap_free_pinned((HeapBlockHdr *)heap_head_cell_p, c1);
      }
      c1 = (HeapBlockHdr *) ((((u8 *) c1) + c1->size) + 0x10);
    }

  }
  head_pp = &heap_head_cell_p;
  msgq_sync_init_pair(&heap_mutex);
  cur = pHeapStart;
  do
  {
    last = cur;
    cur = (HeapBlockHdr *) ((((u8 *) cur) + cur->size) + 0x10);
  }
  while (!(cur->flags & 8));
  last->size = ((u32) (((u8 *) pHeapEnd) - ((u8 *) last))) - 0x20;
  pHeapEnd[-1].flags = 8;
  pHeapEnd[-1].tag = 0;
  pHeapEnd[-1].size = 0;
  for (i = 0; i < descCountWord; i++)
  {
    HeapBlockHdr *target = (HeapBlockHdr *) (((u8 *) pPinEntries[i].block_ptr) - 0x10);
    u32 sz;
    cur = (HeapBlockHdr *)*head_pp;
    sz = (pPinEntries[i].size + 0xF) & (~0xF);
    while (!(cur->flags & 8))
    {
      HeapBlockHdr *next = (HeapBlockHdr *) ((((u8 *) cur) + cur->size) + 0x10);
      if ((((u32) target) >= ((u32) cur)) && (((u32) target) < ((u32) next)))
      {
        target->flags = 6;
        target->tag = 0;
        if (target != cur)
        {
          cur->size = ((u32) (((u8 *) target) - ((u8 *) cur))) - 0x10;
        }
        {
          u32 avail = ((u32) (((u8 *) next) - ((u8 *) target))) - 0x10;
          if (avail != sz)
          {
            target++;
            target--;
            if (((s32)(avail - sz)) >= 0x21) /* [pc_port H7] signed pin-carve guard */
            {
              cur = (HeapBlockHdr *) ((((u8 *) target) + sz) + 0x10);
              cur->flags = 1;
              cur->tag = 0;
              cur->size = (avail - sz) - 0x10;
            }
            else
            {
              sz = avail;
            }
          }
          target->size = sz;
        }
        break;
      }
      cur = next;
    }

  }

  { /* [pc_port H7] pin-span reserve continuation for remaining free blocks */
    u32 _pi;
    for (_pi = 0; _pi < descCountWord; _pi++) {
      u32 _plo = (u32)(unsigned long)pPinEntries[_pi].block_ptr;
      u32 _phi = _plo + ((pPinEntries[_pi].size + 0xF) & (~0xF));
      HeapBlockHdr *_b = (HeapBlockHdr *)(unsigned long)*head_pp;
      while (!(_b->flags & 8)) {
        u32 _bpay = (u32)(unsigned long)_b + 0x10;
        u32 _bend = _bpay + _b->size;
        if ((_b->flags & 1) && _bend > _plo && _bpay < _phi) {
          u32 _pend = _bend < _phi ? _bend : _phi;
          if (_bpay < _plo) {
            HeapBlockHdr *_pb = (HeapBlockHdr *)(unsigned long)(_plo - 0x10);
            _b->size = (_plo - 0x10) - (u32)(unsigned long)_b - 0x10;
            _pb->flags = 6;
            _pb->tag = 0;
            _pb->size = _pend - _plo;
            if (_bend > _phi && (_bend - _phi) >= 0x10) {
              HeapBlockHdr *_rb = (HeapBlockHdr *)(unsigned long)_phi;
              _rb->flags = 1;
              _rb->tag = 0;
              _rb->size = _bend - _phi - 0x10;
            } else if (_bend > _phi) {
                _pb->size = _bend - _plo;
            }
          } else {
            _b->flags = 6;
            _b->tag = 0;
            _b->size = _pend - _bpay;
            if (_bend > _phi && (_bend - _phi) >= 0x10) {
              HeapBlockHdr *_rb = (HeapBlockHdr *)(unsigned long)_phi;
              _rb->flags = 1;
              _rb->tag = 0;
              _rb->size = _bend - _phi - 0x10;
            } else if (_bend > _phi) {
                _b->size = _bend - _bpay;
            }
          }
        }
        _b = (HeapBlockHdr *)(unsigned long)_bend;
      }
    }
  }
  g_heap_region_secondary_head = 0;
  heap_region_tertiary_pp = 0;
  s_pc_tertiary_fb_base = 0;
  s_pc_tertiary_fb_size = 0;
}

/* --- member 5: heap_free_cell_size_sum --- */


u32 heap_free_cell_size_sum(void) {
    u32 sum = 0;
    HeapBlockHdr *cell = (HeapBlockHdr *)heap_head_cell_p;
    u32 i = 0;

    if (cell != 0) {
        do {
            while ((cell->flags & 8) == 0) {
                if (cell->flags & 1) {
                    sum += cell->size;
                }
                cell = (HeapBlockHdr *)&(((u8 *)cell + cell->size))[0x10];
            }
            cell = (HeapBlockHdr *)g_heap_region_secondary_head;
            i++;
        } while (i < 2 && cell != 0);
    }
    return sum;
}

/* --- member 6: heap_largest_free_cell_size --- */


u32 heap_largest_free_cell_size(void) {
    u32 max_sz = 0;
    HeapBlockHdr *cell = (HeapBlockHdr *)heap_head_cell_p;
    u32 i = 0;

    if (cell != 0) {
        do {
            while ((cell->flags & 8) == 0) {
                if (cell->flags & 1) {
                    if (max_sz < cell->size) {
                        max_sz = cell->size;
                    }
                }
                cell = (HeapBlockHdr *)&(((u8 *)cell + cell->size))[0x10];
            }
            cell = (HeapBlockHdr *)g_heap_region_secondary_head;
            i++;
        } while (i < 2 && cell != 0);
    }
    return max_sz;
}

/* --- member 7: heap_role_region_build_from_base_size --- */

void heap_role_region_build_from_base_size(s32 regionBase, s32 regionSize) {
    if ((regionBase != 0) & (regionSize != 0)) {
        heap_region_build_and_reserve_descs(&g_heap_region_secondary_head, 0, 0, regionBase, regionBase + regionSize, 1);
        return;
    }
    g_heap_region_secondary_head = 0;
}

/* --- member 8: write_app_nmi_buffer_addr_and_size --- */
void write_app_nmi_buffer_addr_and_size(u32 *nmi_buffer_addr_out_ptr, u32 *nmi_buffer_size_out_ptr) {
    *nmi_buffer_addr_out_ptr = (u32)osAppNMIBuffer;
    *nmi_buffer_size_out_ptr = 0x80000400U - (u32)osAppNMIBuffer;
}

/* --- member 9: get_dslot_dev_base_offset --- */

u32 get_dslot_dev_base_offset(void)
{
  int devBaseOffsetWord;
  int devRecordPtrWord;
  devRecordPtrWord = mode_starter_fptr_pp + 0x44;
  devBaseOffsetWord = 0x400000;
  if (((*((u32 *) ((u32)devRecordPtrWord))) & 0x400) != 0)
  {
    return devBaseOffsetWord;
  }
  return boot_type_flag_w;
}

/* --- member 10: heap_region_build_and_reserve_descs --- */


void heap_region_build_and_reserve_descs(F5Ptr32 *head_pp, u32 count, HeapDesc *descs, u32 start, u32 end, u8 init_flag) {
    HeapBlockHdr *blk;
    HeapBlockHdr *cur;
    u32 i;

    msgq_sync_init_pair(((s32 *)(&heap_mutex)));
    if (init_flag != 0) {
        *head_pp = (F5Ptr32)start;
        ((HeapBlockHdr *)*head_pp)->flags = 1;
        ((HeapBlockHdr *)*head_pp)->tag = 0;
        blk = (HeapBlockHdr *)*head_pp;
        blk->size = (end - start) - 0x20;
    } else {
        cur = (HeapBlockHdr *)start;
        do {
            blk = cur;
            cur = (HeapBlockHdr *)&(((u8 *)blk + blk->size))[0x10];
        } while ((cur->flags & 8) == 0);
        blk->size = (end - (u32)blk) - 0x20;
    }

    ((HeapBlockHdr *)(end - 0x10))->flags = 8;
    ((HeapBlockHdr *)(end - 0x10))->tag = 0;
    ((HeapBlockHdr *)(end - 0x10))->size = 0;

    for (i = 0; i < count; i++) {
        u32 r_sz;
        blk = (HeapBlockHdr *)descs[i].start;
        blk--;
        cur = (HeapBlockHdr *)*head_pp;
        r_sz = (descs[i].size + 0xF) & ~0xFU;
        while ((cur->flags & 8) == 0) {
            HeapBlockHdr *next = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
            if ((u32)blk >= (u32)cur && (u32)blk < (u32)next) {
                u32 rem;
                blk->flags = 6;
                blk->tag = 0;
                if (blk != cur) {
                    cur->size = (u32)blk - (u32)cur - 0x10;
                }
                rem = (u32)next - (u32)blk - 0x10;
                if (rem != r_sz) {
                    u32 diff = rem - r_sz;
                    if (diff >= 0x21) {
                        cur = (HeapBlockHdr *)&(((u8 *)blk + r_sz))[sizeof(HeapBlockHdr)];
                        cur->flags = 1;
                        cur->tag = 0;
                        cur->size = diff - 0x10;
                    } else {
                        r_sz = rem;
                    }
                }
                blk->size = r_sz;
                break;
            }
            cur = next;
        }
    }
}

/* --- member 11: heap_tertiary_region_ptr_zero --- */

extern void mem_zero_dcache(void *, s32);
void heap_tertiary_region_ptr_zero(void)

{
  /* [pc_port] Zero the borrowed inactive framebuffer on release from the
   * tertiary scratch heap so un-scissored edge pixels (x=399) stay black.
   * Use the exact (base, sz) recorded at lazy-build time and keep the final
   * 16-byte heap sentinel intact (off-screen bottom row) so any concurrent
   * heap walk terminates cleanly. */
  u32 base = heap_region_tertiary_pp;
  u32 rec_base = s_pc_tertiary_fb_base;
  u32 rec_sz = s_pc_tertiary_fb_size;
  heap_region_tertiary_pp = 0;
  s_pc_tertiary_fb_base = 0;
  s_pc_tertiary_fb_size = 0;
  if (base != 0 && base == rec_base && rec_sz > 0x10U) {
    mem_zero_dcache((void *)base, (s32)(rec_sz - 0x10U));
  }
  return;
}

/* --- member 12: heap_release_cell_and_coalesce_neighbors --- */


s32 heap_release_cell_and_coalesce_neighbors(HeapBlockHdr *peerCellPtr, HeapBlockHdr *cell, u8 force) {
    HeapBlockHdr *prev = 0;

    while ((cell->flags & 8) == 0) {
        HeapBlockHdr *next = (HeapBlockHdr *)&(((u8 *)cell + cell->size))[0x10];
        if ((cell->flags & 2) != 0) {
            if (peerCellPtr == cell) {
                if ((cell->flags & 4) == 0 || force == 0) {
                    cell->flags = 1;
                    if ((next->flags & 1) != 0 && (next->flags & 4) == 0) {
                        cell->size += next->size + 0x10;
                    }
                    if (prev != 0 && (prev->flags & 1) != 0 && (prev->flags & 4) == 0) {
                        prev->size += cell->size + 0x10;
                    }
                    return 1;
                }
                break;
            }
        }
        prev = cell;
        cell = next;
    }
    return 0;
}

/* --- member 13: assert_fail_format_copy_and_halt --- */


void assert_fail_format_copy_and_halt(s32 fileStr, s32 exprStr, s32 lineNum) {
    char msgBuf[512];
    s32 fmtLen;
    u32 copyLen;
    u32 maxCopyLen;

    fmtLen = sprintf(msgBuf, assert_fail_format_copy_buffer, fileStr, lineNum, exprStr);
    maxCopyLen = (u32)(((u32)1 << 31) | 0x400) - (u32)osAppNMIBuffer;
    copyLen = (u32)(fmtLen + 1);
    if (copyLen > maxCopyLen) {
        copyLen = maxCopyLen;
    }
    record_name_field_copy(osAppNMIBuffer, msgBuf, copyLen);
    while (1) {
    }
}
