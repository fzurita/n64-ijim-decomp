/* MATCHING TIER-1 GROUP TU (4 fns): sithTemplate_CacheLoadByIndex + sithTemplate_LoadMasterFile + sithWorld_closeLevelArchive + sithTemplate_MasterFileGetTemplateByIndex
   union 0x4108bb90..0x4108c098 (1288 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"

/* --- member 0 (head): sithTemplate_CacheLoadByIndex --- */


extern u32 world_ptr;
extern F5_PTR_CELL(F5_PTR_CELL(WpInner)) wp_ctx_ptr;

extern void ring_head_update(LruRing *, u8);
extern void ring_slot_stamp_set(LruRing *, u8);
extern void * heap_alloc(u32, u16);
extern void rom_block_read_wait(s32, u16, u32, void *);
extern void codec_backref_decompress(void *, void *);
extern void heap_free(void *);
extern void rs3d_forward_then_zero_trio(void *, void *);
extern u32 sprite_rec_find_by_key(u32);

extern s32 drive_ring_post_open();
extern s32 mem_zero_dcache();
extern s32 mem_fill_byte_fast();
extern s32 fmt_snprintf(char *, const char *, ...);
extern void *res_load_by_name();
extern void *suballoc_handle_create();
extern s32 drive_ring_active_slot;
extern s32 sithWorld_szTemplatePakPath;
extern s32 sithWorld_szLevelTmpmPathFmt;
extern s32 sithWorld_szTpldResPath;
extern int drive_ring_post_close();

CacheSlot *sithTemplate_CacheLoadByIndex(s32 cacheIdWord) {
    CacheMgr *mgr = F5_PTR(CacheMgr, ((WorldCtx *)world_ptr)->cache_mgr);
    u32 slot = mgr->id_to_slot[cacheIdWord];
    CacheSlot *rec;
    RomEntry *ent;
    u32 sz;
    void *buf;
    u32 key;
    u32 i;

    if (slot != 0xFF) {
        ring_head_update(F5_PTR(LruRing, mgr->ring), slot);
        return &mgr->slots[slot];
    }

    for (slot = 0; slot < 8; slot++) {
        if (!(mgr->used_mask & (1 << slot))) {
            break;
        }
    }

    if (slot == 8) {
        slot = F5_PTR(u8, F5_PTR(LruRing, mgr->ring)->items)[F5_PTR(LruRing, mgr->ring)->count - 1];
        ring_head_update(F5_PTR(LruRing, mgr->ring), slot);
        mgr->id_to_slot[mgr->slot_to_id[slot]] = 0xFF;
    } else {
        ring_slot_stamp_set(F5_PTR(LruRing, mgr->ring), slot);
        mgr->used_mask |= (1 << slot);
    }

    mgr->slot_to_id[slot] = cacheIdWord;
    mgr->id_to_slot[cacheIdWord] = slot;

    ent = &F5_PTR(RomEntry, mgr->entries)[cacheIdWord];
    sz = (ent->size + 1) & ~1;
    rec = &mgr->slots[slot];
    buf = heap_alloc(sz, 0);
    rom_block_read_wait(mgr->rom_base, ent->off, sz, buf);
    codec_backref_decompress(buf, rec);
    heap_free(buf);
    rs3d_forward_then_zero_trio(&rec->tmpl.orient, &rec->tmpl.orient);

    key = rec->tmpl.aux88U.aux88p;
    if (key != 0) {
        key--;
        switch (rec->tmpl.aux90U.aux90 & 7) {
            case RD_THING_MODEL3:
                {
                WorldMeshMgr *sub = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
                for (i = 0; i < ((WorldCtx *)world_ptr)->mesh_idx_count; i++) {
                    if ((((SithThingMeshHeader *)(F5_PTR(u8, sub->base) + F5_PTR(u16, sub->indices)[i]))->masked_id_or_flag_word & 0xFFF) == key) {
                        rec->tmpl.aux88U.aux88p = i;
                        break;
                    }
                }
                break;
            }
            case RD_THING_SPRITE3:
                rec->tmpl.aux88U.aux88p = sprite_rec_find_by_key(key);
                break;
        }
    }

    key = (u32)rec->tmpl.pAnimTable;
    if (key != 0) {
        SithHeadAttachEntry *p = F5_PTR(SithHeadAttachEntry, ((WorldCtx *)world_ptr)->sub23_recs);
        key--;
        for (i = 0; i < ((WorldCtx *)world_ptr)->sub23_count; i++) {
            if (p[i].lookup_key_u8 == key) {
                rec->tmpl.pAnimTable = (s32)(i + 1);
                break;
            }
        }
    }

    key = (u32)rec->tmpl.count_s32;
    if (key != 0) {
        SithSoundClassEntry *p = F5_PTR(SithSoundClassEntry, ((WorldCtx *)world_ptr)->sub11c_recs);
        key--;
        for (i = 0; i < ((WorldCtx *)world_ptr)->sub11c_count; i++) {
            if (p[i].lookup_key_u8 == key) {
                rec->tmpl.count_s32 = (s32)(i + 1);
                break;
            }
        }
    }

    key = (u32)rec->tmpl.pCog;
    if (key != 0) {
        s16 v = (F5_PTR_LOAD(F5_PTR_GET(wp_ctx_ptr, F5_PTR_CELL(WpInner)), WpInner))->sndclass_remap[key - 1];
        if (v != -1) {
            rec->tmpl.pCog = v + 1;
        } else {
            rec->tmpl.pCog = 0;
        }
    }

    key = (u32)rec->tmpl.id_s32;
    if (key != 0) {
        SithAIClass *p = F5_PTR(SithAIClass, ((WorldCtx *)world_ptr)->subd30_recs);
        key--;
        for (i = 0; i < ((WorldCtx *)world_ptr)->subd30_count; i++) {
            if (p[i].lookupKey == key) {
                rec->tmpl.id_s32 = (s32)(i + 1);
                break;
            }
        }
    }

    return rec;
}
/* --- member 1: sithTemplate_LoadMasterFile --- */

CacheMgr *sithTemplate_LoadMasterFile(u32 sceneResourceNameKey)
{
  CacheMgr *mgr;
  u32 stagedResourceValue;
  u8 name_buf[64];

  mgr = (CacheMgr *)heap_alloc(sizeof(CacheMgr), 0);
  mem_zero_dcache(mgr, sizeof(CacheMgr));
  stagedResourceValue = drive_ring_post_open(0, drive_ring_active_slot, &sithWorld_szTemplatePakPath, 0);
  mgr->rom_base = stagedResourceValue;
  fmt_snprintf(name_buf, &sithWorld_szLevelTmpmPathFmt, sceneResourceNameKey);
  stagedResourceValue = (u32)res_load_by_name(name_buf);
  mgr->tmpm_table = stagedResourceValue;
  mem_fill_byte_fast(mgr->slot_to_id, 0xff, sizeof(mgr->slot_to_id));
  mem_fill_byte_fast(mgr->id_to_slot, 0xff, sizeof(mgr->id_to_slot));
  stagedResourceValue = (u32)suballoc_handle_create(8);
  mgr->ring = stagedResourceValue;
  stagedResourceValue = (u32)res_load_by_name(&sithWorld_szTpldResPath);
  mgr->entries = stagedResourceValue;
  return mgr;
}

/* --- member 2: sithWorld_closeLevelArchive --- */

void sithWorld_closeLevelArchive(CacheMgr *ctx)
{
  drive_ring_post_close(ctx->rom_base);
}

/* --- member 3: sithTemplate_MasterFileGetTemplateByIndex --- */

u32 sithTemplate_MasterFileGetTemplateByIndex(s32 world_table_idx)
{
  s16 entry = F5_PTR(s16, F5_PTR(CacheMgr, ((WorldCtx *)world_ptr)->cache_mgr)->tmpm_table)[world_table_idx];
  if (entry >= 0) {
    return (u32)sithTemplate_CacheLoadByIndex(entry);
  }
  return 0;
}
