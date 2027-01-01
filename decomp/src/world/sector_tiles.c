/* MATCHING TIER-1 GROUP TU (3 fns): rom_block_cache_fetch_lru + tile_ctx_construct + rom_cache_ctx_drive_close
   union 0x4101d6d0..0x4101d9ac (732 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): rom_block_cache_fetch_lru --- */


extern void rom_block_read_wait(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void rle_zero_fill_writer(s32 arg0, s32 arg1, s32 arg2);
extern void mem_zero_dcache();

extern void *heap_alloc();
extern s32 drive_ring_post_open();
extern void mem_fill_byte_fast();
extern s32 fmt_snprintf(char *, const char *, ...);
extern void *res_load_by_name();
extern s32 mode_cell_ptr;
extern s32 drive_ring_active_slot;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern s32 g_level_pvsd_path_fmt;
extern s32 g_level_pvsl_path_fmt;
extern int drive_ring_post_close();

u32 rom_block_cache_fetch_lru(WpRomCache *ctx, u16 id)
{
  int pastEndFlag;
  u8 slot = ctx->id_to_slot[id];
  if (slot == 0xFF)
  {
    u32 best_val = 0x10000;
    u32 shift = 0;
    u32 i;
    u8 best_slot = 0;
    u32 mask = ctx->used_mask;
    u16 count;
    for (i = 0; i < ctx->count; i++, shift++)
    {
      if (!(mask & (1 << shift)))
      {
        slot = i;
        break;
      }
      if (ctx->lru_vals[i] <= best_val)
      {
        best_val = ctx->lru_vals[i];
        best_slot = i;
      }
    }

    pastEndFlag = i == ctx->count;
    if (pastEndFlag)
    {
      slot = best_slot;
      ctx->id_to_slot[ctx->slot_to_id[slot]] = 0xFF;
    }
    else
    {
      ctx->used_mask = ctx->used_mask | (1 << slot);
    }
    {
      u16 *off = (u16 *)((id * 2) + ctx->offsets);
      u32 start = off[0] * 2;
      u32 end = off[1] * 2;
      u16 blk_sz;
      u32 base;
      rom_block_read_wait(ctx->rom_base, start, end - start, (s32) ctx);
      blk_sz = ctx->block_size;
      base = ctx->cache_base;
      rle_zero_fill_writer((s32) ctx, base + (slot * blk_sz), base + ((slot + 1) * blk_sz));
      ctx->id_to_slot[id] = slot;
      ctx->slot_to_id[slot] = id;
    }
  }
  {
    u16 tick = ctx->lru_tick;
    ctx->lru_tick = tick + 1;
    ctx->lru_vals[slot] = tick;
    if (ctx->lru_tick == 0)
    {
      mem_zero_dcache((s32) ctx->lru_vals, 0x20);
    }
  }
  return ctx->cache_base + (slot * ctx->block_size);
}

/* --- member 1: tile_ctx_construct --- */

WpRomCache *tile_ctx_construct(u16 tile_width)
{
  WpRomCache *tile_ctx;
  WpInner *wp_hdr;
  u8 path_buf[64];

  tile_ctx = (WpRomCache *)heap_alloc(0x9e8, 0);
  mem_zero_dcache(tile_ctx, 0x9e8);
  wp_hdr = F5_PTR(WpInner, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr);
  tile_ctx->count = tile_width;
  tile_ctx->block_size = (s16)((s32)(wp_hdr->sector_count + 7) >> 3);
  mem_fill_byte_fast(tile_ctx->id_to_slot, 0xff, 0x900);
  fmt_snprintf(path_buf, &g_level_pvsd_path_fmt, mode_cell_ptr);
  tile_ctx->rom_base = drive_ring_post_open(0, drive_ring_active_slot, path_buf, 0);
  fmt_snprintf(path_buf, &g_level_pvsl_path_fmt, mode_cell_ptr);
  tile_ctx->offsets = (u32)res_load_by_name(path_buf);
  tile_ctx->cache_base = (u32)heap_alloc((u32)tile_width * (tile_ctx->block_size + 3), 0);
  return tile_ctx;
}

/* --- member 2: rom_cache_ctx_drive_close --- */

void rom_cache_ctx_drive_close(WpRomCache *cache_ctx)
{
  drive_ring_post_close(cache_ctx->rom_base);
}
