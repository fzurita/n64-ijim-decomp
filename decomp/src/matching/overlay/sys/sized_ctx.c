/* MATCHING TIER-1 GROUP TU (4 fns): geo_cell_alloc_dispatch + sized_ctx_construct + link_word_tile_cell_lookup + geo_cell_span_byte_stamp
   union 0x4101d1f0..0x4101d6c8 (1240 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"
#include "types.h"

/* --- member 0 (head): geo_cell_alloc_dispatch --- */


extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern void ring_head_update(LruRing *, u8);
extern void free_table_range_check(void *, u32, u32);
extern void geo_cell_span_byte_stamp(GeoSpanRec *span, u8 stamp_byte);
extern s32 free_extent_fits_any_test(void *, u32);
extern s32 heap_hdr_span_scan(void *, u32);
extern void ring_slot_stamp_set(LruRing *, u8);
extern void rom_block_read_wait(s32, u32, u32, void *);

extern int heap_alloc();
extern int mem_zero_dcache();
extern int mem_fill_byte_fast();
extern int ctrl_block_alloc_init();
extern int suballoc_handle_create();
extern u32 world_ptr;
extern s32 sithWorld_FindKeyEntry(Rs3dLoTileArg *);

u16 *geo_cell_alloc_dispatch(Rs3dLoTileCellAllocCtx *pGeoCtx, s32 cellIdxWord) {
    u8 slot;
    s32 val;
    u32 allocSizeWords;
    u32 cellSizeWord;
    SithSectorRec *pCell;
    u32 mask;
    s32 val2;
    u16 *halfPtr;
    u32 i;

    if ((slot = pGeoCtx->cell_to_slot[cellIdxWord]) != 0xFF) {
        ring_head_update((F5_PTR_LOAD(&(pGeoCtx->lru_ring), F5_PTR_CELL(LruRing))), slot);
        return (u16 *)(pGeoCtx->data_base + pGeoCtx->span_start[slot] * 0x10);
    }

    val = 0;
    pCell = &F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[cellIdxWord];
    mask = 0;
    slot = 0;
    cellSizeWord = pCell->cellSizeOffHi & 0x1FFF;
    allocSizeWords = (cellSizeWord * 2 + 0xF) >> 4;

    while ((s8)slot >= 0) {
        if ((slot & 0x1F) == 0) {
            mask = pGeoCtx->mask[slot >> 5];
            if (mask == 0xFFFFFFFFU) {
                slot += 0x1F;
                goto next_slot;
            }
        }
        if (!(mask & (1U << (slot & 0x1F)))) {
            break;
        }
    next_slot:
        slot += 1;
    }

    if (slot == 0x80) {
    evict:
        do {
            LruRing *ring = (F5_PTR_LOAD(&(pGeoCtx->lru_ring), F5_PTR_CELL(LruRing)));
            u16 old_idx;
            slot = F5_PTR(u8, ring->items)[ring->count - 1];
            old_idx = pGeoCtx->slot_to_cell[slot];
            free_table_range_check(pGeoCtx->free_tbl, pGeoCtx->span_start[slot], pGeoCtx->span_words[slot]);
            geo_cell_span_byte_stamp(&F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[old_idx], 0xFF);
            pGeoCtx->cell_to_slot[old_idx] = 0xFF;
            if (free_extent_fits_any_test(pGeoCtx->free_tbl, allocSizeWords) == 0) {
                pGeoCtx->slot_to_cell[slot] = 0xFFFF;
                pGeoCtx->span_start[slot] = 0xFFFF;
                pGeoCtx->mask[slot >> 5] ^= 1U << (slot & 0x1F);
                F5_PTR(LruRing, F5_PTR_LOAD(&(pGeoCtx->lru_ring), F5_PTR_CELL(LruRing)))->count -= 1;
            } else {
                ring_head_update((F5_PTR_LOAD(&(pGeoCtx->lru_ring), F5_PTR_CELL(LruRing))), slot);
                val = 1;
                break;
            }
        } while (1);
    }

    val2 = heap_hdr_span_scan(pGeoCtx->free_tbl, allocSizeWords);
    if (val2 == -1) {
        goto evict;
    }

    pGeoCtx->slot_to_cell[slot] = (u16)cellIdxWord;
    pGeoCtx->cell_to_slot[cellIdxWord] = slot;
    pGeoCtx->span_start[slot] = (u16)val2;
    pGeoCtx->span_words[slot] = (u16)allocSizeWords;
    if (val == 0) {
        pGeoCtx->mask[slot >> 5] |= 1U << (slot & 0x1F);
        ring_slot_stamp_set((F5_PTR_LOAD(&(pGeoCtx->lru_ring), F5_PTR_CELL(LruRing))), slot);
    }

    {
        u32 rom_off = (pCell->romOffWordsLo | ((pCell->cellSizeOffHi & 0x8000) << 1)) * 2;
        halfPtr = (u16 *)(pGeoCtx->data_base + val2 * 0x10);
        rom_block_read_wait(
            F5_PTR(WpAsyncTaskCtx, F5_PTR_GET(wp_ctx_ptr, WpCtx)->dyn_task_ctx)->rom_read_ctx,
            rom_off,
            cellSizeWord * 2,
            halfPtr
        );
    }

    val2 = pCell->idxRelocBase;
    for (i = 0; i < cellSizeWord; i++) {
        u16 v = halfPtr[i];
        halfPtr[i] = ((v & 0x7FFF) + val2) | (v & 0x8000);
    }

    geo_cell_span_byte_stamp(pCell, slot);
    return halfPtr;
}
/* --- member 1: sized_ctx_construct --- */

Rs3dLoTileCellAllocCtx *sized_ctx_construct(u32 arg_size_req_1)
{
  Rs3dLoTileCellAllocCtx *ctx;

  ctx = F5_PTR(Rs3dLoTileCellAllocCtx, heap_alloc((arg_size_req_1 >> 4) * 0x10 + 0xc30, 0));
  mem_zero_dcache(ctx, 0xc20);
  ctx->data_base = ((u32)ctx + 0xc2fU) & 0xfffffff0U;
  ctx->lru_ring = (u32)suballoc_handle_create(0x80);
  ctx->free_tbl = (u32)ctrl_block_alloc_init(0x10, arg_size_req_1 >> 4, 0x80);
  mem_fill_byte_fast(ctx->slot_to_cell, 0xff, sizeof(ctx->slot_to_cell));
  mem_fill_byte_fast(ctx->cell_to_slot, 0xff, sizeof(ctx->cell_to_slot));
  mem_fill_byte_fast(ctx->span_start, 0xff, sizeof(ctx->span_start));
  mem_fill_byte_fast(ctx->span_words, 0xff, sizeof(ctx->span_words));
  return ctx;
}

/* --- member 2: link_word_tile_cell_lookup --- */
/* match_v105: prof=gcc295_o2_r4k */


u16 *link_word_tile_cell_lookup(Rs3dLoTileArg *tileArgPtr)
{
  Rs3dLoTileCellAllocCtx *sub = F5_PTR(Rs3dLoTileCellAllocCtx, ((WorldCtx *)world_ptr)->sized_ctx);
  u8 key = tileArgPtr->cell_key;
  s32 idx = tileArgPtr->vert_idx | ((tileArgPtr->flags_u16 & 0xC000) >> 6);
  u16 *res;
  if (key != 0xFF)
  {
    res = &((u16 *)(F5_PTR(u8, sub->data_base) + (sub->span_start[key] << 4)))[idx];
  }
  else
  {
    res = geo_cell_alloc_dispatch(sub, sithWorld_FindKeyEntry(tileArgPtr)) + idx;
  }
  return res;
}
/* --- member 3: geo_cell_span_byte_stamp --- */

void geo_cell_span_byte_stamp(GeoSpanRec *span, u8 stamp_byte)
{
  WorldRec8 *cell;
  u32 iter = 0;
  u8 span_count;

  cell = &F5_PTR(WorldRec8, F5_PTR(WpCtx, wp_ctx_ptr)->surfaces)[span->start_idx];
  span_count = span->span_count;
  if (span_count != 0) {
    do {
      cell->stamp_byte = stamp_byte;
      iter++;
      cell++;
    } while (iter < span_count);
  }
}
