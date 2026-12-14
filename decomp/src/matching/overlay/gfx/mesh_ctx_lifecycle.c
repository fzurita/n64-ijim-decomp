/* MATCHING TIER-1 GROUP TU (3 fns): mesh_vertex_slot_alloc + mesh_ctx_construct + mesh_ctx_drive_handle_close
   union 0x410153c0..0x41015a3c (1660 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_rs3d_types.h"
#include "types.h"

/* --- member 0 (head): mesh_vertex_slot_alloc --- */


extern void rom_block_read_wait(s32, u32, u32, void *);
extern void c_memcpy(void *, void *, u32);
extern void free_table_range_check(void *, u32, u32);
extern s32 heap_hdr_span_scan(void *, u32);
extern s32 free_extent_fits_any_test(void *, u32);
extern void ring_slot_stamp_set(LruRing *, u8);
extern void ring_head_update(LruRing *, u8);
extern u32 world_ptr;

extern void *heap_alloc();
extern s32 drive_ring_post_open();
extern s32 mem_zero_dcache();
extern s32 mem_fill_byte_fast();
extern s32 ctrl_block_alloc_init();
extern void *suballoc_handle_create();
extern s32 drive_ring_active_slot;
extern s32 g_level_coll_res_name;
extern int drive_ring_post_close();

void mesh_vertex_slot_alloc(Rs3dLoMeshHdr *hdr, F5_PTR_CELL(void) *out_verts, F5_PTR_CELL(void) *out_extra)
{
  Rs3dLoMeshCache *cache = F5_PTR(Rs3dLoMeshCache, ((WorldCtx *)world_ptr)->mesh_ctx);
  u32 id = hdr->rom_hi >> 7;
  u8 slot;
  u32 rom_addr;
  u32 num_blocks;
  u32 vert_bytes;
  int evictFlagWord;
  u32 mask;
  s32 reused;
  s32 block;
  u16 *dst;
  u16 *src;
  u16 *strip_start;
  u8 *extra_ptr;
  u8 *verts_ptr;
  u32 alloc_bytes;
  u32 strip_cnt;
  u32 sub_idx;
  slot = cache->id_to_slot[id];
  if (slot != 0xFF)
  {
    u8 *base;
    ring_head_update((F5_PTR_LOAD(&cache->lru, LruRing)), slot);
    base = &(((u8 *) F5_PTR(u16, cache->pool_base)))[cache->slot_block[slot] << 7];
    block = (hdr->unpacked_idx_size + 0xF) & 0xFFF0;
    F5_PTR_STORE(out_verts, void, base + block);
    F5_PTR_STORE(out_extra, void, base + (block + (hdr->num_verts * 6)));
    return;
  }
  reused = 0;
  mask = 0;
  rom_addr = (((u32) hdr->rom_hi) << 16) | hdr->rom_lo;
  vert_bytes = ((hdr->vert_end - hdr->vert_off) + 1) & 0xFFFE;
  num_blocks = ((((hdr->unpacked_idx_size + 0xF) & 0xFFF0) + vert_bytes) + 0x7F) >> 7;
  for (slot = 0; slot < 64; slot++)
  {
    if ((slot & 0x1F) == 0)
    {
      mask = cache->alloc_mask[slot >> 5];
      if (mask == 0xFFFFFFFFU)
      {
        slot += 31;
        continue;
      }
    }
    if (!(mask & (1 << (slot & 0x1F))))
    {
      break;
    }
  }

  if (slot == 64)
  {
    evict:
    while (1)
    {
      u16 old_id;
      slot = F5_PTR(u8, (F5_PTR_LOAD(&cache->lru, LruRing))->items)[(F5_PTR_LOAD(&cache->lru, LruRing))->count - 1];
      evictFlagWord = 1;
      old_id = cache->slot_to_id[slot];
      free_table_range_check(F5_PTR(void, cache->heap), cache->slot_block[slot], cache->slot_size[slot]);
      cache->id_to_slot[old_id] = 0xFF;
      if (free_extent_fits_any_test(F5_PTR(void, cache->heap), num_blocks) != 0)
      {
        ring_head_update((F5_PTR_LOAD(&cache->lru, LruRing)), slot);
        reused = evictFlagWord;
        break;
      }
      cache->slot_to_id[slot] = 0xFFFF;
      cache->slot_block[slot] = 0xFFFF;
      cache->alloc_mask[slot >> 5] ^= 1 << (slot & 0x1F);
      (F5_PTR_LOAD(&cache->lru, LruRing))->count--;
    }


  }
  block = heap_hdr_span_scan(F5_PTR(void, cache->heap), num_blocks);
  if (block == (-1))
  {
    goto evict;
  }
  alloc_bytes = num_blocks << 7;
  cache->slot_to_id[slot] = id;
  cache->id_to_slot[id] = slot;
  cache->slot_block[slot] = block;
  cache->slot_size[slot] = num_blocks;
  if (!reused)
  {
    cache->alloc_mask[slot >> 5] |= 1 << (slot & 0x1F);
    ring_slot_stamp_set((F5_PTR_LOAD(&cache->lru, LruRing)), slot);
  }
  dst = (u16 *) &(((u8 *) F5_PTR(u16, cache->pool_base)))[block << 7];
  src = (u16 *) (((u8 *) dst) + ((alloc_bytes - hdr->idx_size) & 0xFFF0));
  verts_ptr = ((u8 *) dst) + ((hdr->unpacked_idx_size + 0xF) & 0xFFF0);
  extra_ptr = verts_ptr + (hdr->num_verts * 6);
  rom_block_read_wait(cache->rom_handle, (((u32) hdr->idx_hi) << 16) | hdr->idx_lo, hdr->idx_size, src);
  strip_cnt = 0;
  sub_idx = 0;
  strip_start = dst;
  while (1)
  {
    while ((*src) == 0xFFFF)
    {
      Rs3dLoSubMesh *base_sm = ((Rs3dLoMeshImage *)hdr)->submeshes;
      Rs3dLoSubMesh *sm = &base_sm[sub_idx];
      s32 off;
      sm->flags_u16 = (sm->flags_u16 & 0x3F) | (strip_cnt << 6);
      if (strip_cnt != 0)
      {
        off = (strip_start - F5_PTR(u16, cache->pool_base)) * (sizeof(u16));
      }
      else
      {
        off = 0xFFFF;
      }
      strip_start = dst;
      strip_cnt = 0;
      src++;
      sm->strip_offset = off;
      sub_idx++;
      if (sub_idx == ((u32) (hdr->flags & 0x3F)))
      {
        goto done;
      }
    }

    {
      u32 hdr_w;
      u32 base_idx;
      u32 count;
      u32 mode;
      u32 bits;
      u32 k;
      *(dst++) = *(src++);
      hdr_w = *(src++);
      base_idx = hdr_w >> 7;
      count = hdr_w & 0x1F;
      mode = (hdr_w & 0x60) >> 5;
      bits = 0;
      switch (mode)
      {
        case MESH_IDX_PACK_4BIT_REL:
          for (k = 0; k < count; k++)
        {
          if ((k & 3) == 0)
          {
            bits = *(src++);
          }
          *(dst++) = base_idx + (bits & 0xF);
          bits >>= 4;
        }

          break;

        case MESH_IDX_PACK_8BIT_REL:
          for (k = 0; k < count; k++)
        {
          if ((k & 1) == 0)
          {
            bits = *(src++);
          }
          *(dst++) = base_idx + (bits & 0xFF);
          bits >>= 8;
        }

          break;

        case MESH_IDX_PACK_16BIT_ABS:
          c_memcpy(dst, src, count * 2);
          src += count;
          dst += count;
          break;

        case MESH_IDX_PACK_SEQ_TRI:
          *(dst++) = base_idx;
          *(dst++) = base_idx + 1;
          *(dst++) = base_idx + 2;
          break;

      }

      dst[-1] |= 0x8000;
      strip_cnt++;
    }
  }

  done:
  rom_block_read_wait(*F5_PTR(s32, ((WorldCtx *)world_ptr)->mesh_mgr), ((rom_addr & 0x3FFFFF) * 2) + hdr->vert_off, vert_bytes, verts_ptr);

  F5_PTR_STORE(out_verts, void, verts_ptr);
  F5_PTR_STORE(out_extra, void, extra_ptr);
}
/* --- member 1: mesh_ctx_construct --- */

MeshCtx *mesh_ctx_construct(s32 arg_size_req_1)
{
  MeshCtx *ctx;

  ctx = (MeshCtx *)heap_alloc((arg_size_req_1 >> 7) * 0x80 + 0x34c, 0);
  mem_zero_dcache(ctx, 0x33c);
  ctx->data_aligned = ((u32)ctx + 0x34bU) & 0xfffffff0U;
  ctx->suballoc = (u32)suballoc_handle_create(0x40);
  ctx->ctrl_block = (u32)ctrl_block_alloc_init(0x10, arg_size_req_1 >> 7, 0x40);
  mem_fill_byte_fast(ctx->slot_a, 0xff, sizeof(ctx->slot_a));
  mem_fill_byte_fast(ctx->slot_b, 0xff, sizeof(ctx->slot_b));
  mem_fill_byte_fast(ctx->slot_c, 0xff, sizeof(ctx->slot_c));
  mem_fill_byte_fast(ctx->slot_d, 0xff, sizeof(ctx->slot_d));
  ctx->rom_handle = (u32)drive_ring_post_open(0, drive_ring_active_slot, &g_level_coll_res_name, 0);
  return ctx;
}

/* --- member 2: mesh_ctx_drive_handle_close --- */

void mesh_ctx_drive_handle_close(MeshCtx *ctx)
{
  drive_ring_post_close(ctx->rom_handle);
}
