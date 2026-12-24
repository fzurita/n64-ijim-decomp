/* MATCHING TIER-1 GROUP TU (8 fns): cgso_asset_ctx_construct + tile_slot_acquire_refcount + drive_ring_close_post + tile_refcount_dec + tile_ptr_by_index + tile_slot_list_insert + pool_slot_list_remove + tile_chain_slot_find
   union 0x41008b70..0x410090fc (1420 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): cgso_asset_ctx_construct --- */


extern void *heap_alloc(u32 arg0, u16 arg1);
extern s32 drive_ring_post_open(s32, s32, void *, s32);
extern void mem_zero_dcache(s32, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern s32 sprintf(char *, const char *, ...);
extern s32 get_string_length(const char *);
extern void *res_load_by_name(void *);
extern void *suballoc_handle_create(s32);

extern s32 mode_cell_ptr;
extern s32 drive_ring_active_slot;
extern char g_level_cgso_path_fmt;
extern u8 g_level_cogs_res_name;

extern u32 world_ptr;
extern s32 tile_chain_slot_find();
extern void ring_head_update(LruRing *, u8);
extern void ring_slot_stamp_set(LruRing *, u8);
extern void pool_slot_list_remove();
extern void tile_slot_list_insert();
extern void rom_block_read_wait(u32, u32, s32, u8 *);
extern int drive_ring_post_close();

void *cgso_asset_ctx_construct(void) {
    char path_buf[64];
    Rs3dLoCgsoAssetCtx *ctx;
    s32 len;

    ctx = heap_alloc(0x1538, 0);
    mem_zero_dcache((s32)ctx, 0x1538);
    ctx->suballoc_handle = suballoc_handle_create(0x20);
    mem_fill_byte_fast(ctx->slot_table_a, 0xFF, 0x40);
    mem_fill_byte_fast(ctx->tile_slots_buf, 0xFF, 0x900);
    mem_fill_byte_fast(ctx->slot_table_b, 0xFF, 0x20);
    mem_fill_byte_fast(ctx->slot_table_c, 0xFF, 0x20);
    sprintf(path_buf, &g_level_cgso_path_fmt, mode_cell_ptr);
    ctx->cgso_res = (u32)res_load_by_name(path_buf);
    len = get_string_length(path_buf);
    path_buf[len - 1] = 'c';
    ctx->cgsc_res = (u32)res_load_by_name(path_buf);
    ctx->cogs_drive_handle = drive_ring_post_open(0, drive_ring_active_slot, &g_level_cogs_res_name, 0);
    return ctx;
}
/* --- member 1: tile_slot_acquire_refcount --- */


u8 *tile_slot_acquire_refcount(s32 groupId, s32 blockIdx) {
    Rs3dLoTileCtx *ctx = F5_PTR(Rs3dLoTileCtx, ((WorldCtx *)world_ptr)->tile_ctx);
    s32 slot;
    u32 m;
    Rs3dLoTileMeta *meta;
    s32 sz;
    u8 *dst;

    slot = tile_chain_slot_find(ctx, groupId, blockIdx);
    if (slot != 0xFF) {
        ctx->refs[slot]++;
        ring_head_update(F5_PTR(LruRing, ctx->ring), (u8)slot);
        return ctx->slots[slot];
    }
    m = 0;
    for (slot = 0; slot < 0x20; slot++) {
        if ((slot & 0x1F) == 0) {
            m = ctx->mask[slot >> 5];
            if (m == 0xFFFFFFFFU) {
                slot += 0x1F;
                continue;
            }
        }
        if (!(m & (1 << (slot & 0x1F)))) {
            break;
        }
    }
    if (slot == 0x20) {
        s32 i = F5_PTR(LruRing, ctx->ring)->count - 1;
        while (i >= 0) {
            slot = F5_PTR(u8, F5_PTR(LruRing, ctx->ring)->items)[i];
            if (ctx->refs[slot] == 0) {
                break;
            }
            i--;
        }
        pool_slot_list_remove(ctx, ctx->slot_groups[slot], ctx->slot_keys[slot], slot);
        ring_head_update(F5_PTR(LruRing, ctx->ring), (u8)slot);
    } else {
        ring_slot_stamp_set(F5_PTR(LruRing, ctx->ring), (u8)slot);
    }
    meta = (Rs3dLoTileMeta *)(F5_PTR(Rs3dLoTileCtx, ((WorldCtx *)world_ptr)->tile_ctx)->meta_base + F5_PTR(u16, ((Rs3dLoTileCtx *)((WorldCtx *)world_ptr)->tile_ctx)->group_offsets)[groupId]);
    tile_slot_list_insert(ctx, groupId, blockIdx, slot);
    ctx->refs[slot] = 1;
    dst = ctx->slots[slot];
    sz = 0x80;
    if ((meta->words << 2) < (blockIdx << 7) + 0x80) {
        sz = (meta->words << 2) - (blockIdx << 7);
    }
    rom_block_read_wait(ctx->rom_handle, meta->offset + (blockIdx << 7), sz, dst);
    return dst;
}

/* --- member 2: drive_ring_close_post --- */

void drive_ring_close_post(Rs3dLoTileCtx *tile_ctx)
{
  drive_ring_post_close(tile_ctx->rom_handle);
}

/* --- member 3: tile_refcount_dec --- */

void tile_refcount_dec(u32 tile_chain_key_a, u32 tile_chain_key_b)
{
  Rs3dLoTileCtx *tile_ctx = F5_PTR(Rs3dLoTileCtx, ((WorldCtx *)world_ptr)->tile_ctx);
  s32 slot_idx = tile_chain_slot_find(tile_ctx, tile_chain_key_a, tile_chain_key_b);
  tile_ctx->refs[slot_idx]--;
}

/* --- member 4: tile_ptr_by_index --- */

u8 *tile_ptr_by_index(s32 index)
{
  Rs3dLoTileCtx *tile_ctx = F5_PTR(Rs3dLoTileCtx, ((WorldCtx *)world_ptr)->tile_ctx);
  return F5_PTR(u8, tile_ctx->meta_base) + F5_PTR(u16, tile_ctx->group_offsets)[index];
}

/* --- member 5: tile_slot_list_insert --- */


void tile_slot_list_insert(Rs3dLoTileCtx *tilePoolPtr, s32 groupIndex, s32 slotFlagByte, u32 tileSlotIndex) {
    u8 cur = tilePoolPtr->heads[groupIndex];
    if (cur != 0xFF) {
        while (tilePoolPtr->next[cur] != 0xFF) {
            cur = tilePoolPtr->next[cur];
        }
        tilePoolPtr->next[cur] = tileSlotIndex;
    } else {
        tilePoolPtr->heads[groupIndex] = tileSlotIndex;
    }
    tilePoolPtr->mask[tileSlotIndex >> 5] |= 1 << (tileSlotIndex & 0x1F);
    tilePoolPtr->slot_keys[tileSlotIndex] = slotFlagByte;
    tilePoolPtr->slot_groups[tileSlotIndex] = groupIndex;
}

/* --- member 6: pool_slot_list_remove --- */


void pool_slot_list_remove(Rs3dLoTileCtx *ctx, s32 head_idx, s32 unused, u32 slot) {
    u8 cur = ctx->heads[head_idx];
    u8 prev;

    if (cur == slot) {
        ctx->heads[head_idx] = ctx->next[cur];
        goto clear_slot;
    }
    prev = cur;
    while ((cur = ctx->next[prev]) != 0xFF) {
        if (cur == slot) {
            ctx->next[prev] = ctx->next[cur];
clear_slot:
            ctx->mask[cur >> 5] ^= (1 << (cur & 0x1F));
            ctx->next[cur] = 0xFF;
            ctx->slot_keys[cur] = 0xFF;
            ctx->slot_groups[cur] = 0xFFFF;
            return;
        }
        prev = cur;
    }
}

/* --- member 7: tile_chain_slot_find --- */


s32 tile_chain_slot_find(Rs3dLoTileCtx *ctx, s32 idx, s32 key) {
    u32 slot = ctx->heads[idx];
    while (slot != 0xFF) {
        if (ctx->slot_keys[slot] == key) {
            return slot;
        }
        slot = ctx->next[slot];
    }
    return 0xFF;
}
