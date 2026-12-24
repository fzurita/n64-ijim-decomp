/* MATCHING TIER-1 GROUP TU (11 fns): sithWorld_ClearSectorTileBits + sithThing_ClearThingFlags + sithWorld_EnableRegionCellBits + sithWorld_DisableRegionCellBits + sithThing_GetNumAttachedThings + sithWorld_FindKeyEntry + sithSector_GetSectorIndex + sithThing_SetThingFlags + sithSurface_FindByPackedTriList + sithSurface_GetSurfaceByPackedID + sithSector_FindWpSectorEntryByKey
   union 0x4106a670..0x4106aee8 (2168 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "types.h"

/* --- member 0 (head): sithWorld_ClearSectorTileBits --- */
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern u32 world_ptr;

extern void sithThing_ExitSector(s8 *);
extern void sithThing_EnterSector(s8 *, s8 *, s32, s32);
extern void sithThing_DestroyThing(s8 *);
extern void sithSoundMixer_SetSectorAmbientSound(s8 *, u16, f32);
extern u16 *link_word_tile_cell_lookup(s32 arg0);

void sithWorld_ClearSectorTileBits(s32 entryBytesAddr)
{
  u32 lo = 0;
  s32 prev = -1;
  u32 hi = F5_PTR(WpWrldHeader, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->sector_count - 1;
  u32 key = (u32) (((s32) (entryBytesAddr - (s32)((WorldCtx *)world_ptr)->head_base)) >> 3);
  SithSectorRec *entry;
  s32 idx;
  while (1)
  {
    u32 mid = (lo + hi) >> 1;
    u32 i = (u32) (prev + 1);
    u16 base;
    if (mid != ((u32) prev))
    {
      i = mid;
    }
    entry = &F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[i];
    base = entry->surfBaseIdx;
    prev = i;
    if ((key >= base) && (key < ((u32) (base + entry->numSurfs))))
    {
      break;
    }
    if (key < base)
    {
      hi = i;
    }
    else
    {
      lo = i;
    }
  }

  ;
  if (entry->pairIdx != 0xFFFF)
  {
    u32 *p = &F5_PTR(u32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists)[entry->pairIdx];
    *p &= ~SITH_PORTAL_HIDDEN;
    if (!(*p & SITH_PORTAL_LIST_END)) {
      s32 k = 1;
      do {
        p[k] &= ~SITH_PORTAL_HIDDEN;
      } while (!(p[k++] & SITH_PORTAL_LIST_END));
    }
  }
}

/* --- member 1: sithThing_ClearThingFlags --- */


void sithThing_ClearThingFlags(SithSectorRec *sector, s32 clearMaskWord) {
    u16 prev = sector->flags;
    u32 cur_flags = prev & ~clearMaskWord;
    sector->flags = cur_flags;
    if ((prev & 2) && !(cur_flags & 2)) {
        SithThing *node = F5_PTR_LOAD(&sector->pFirstThingInSector, SithThing);
        if (node != 0) {
            do {
                switch (node->type) {
                case SITH_THING_ACTOR:
                case SITH_THING_PLAYER:
                    sithThing_ExitSector((s8 *)node);
                    sithThing_EnterSector((s8 *)node, (s8 *)sector, 0, 0);
                    break;
                case SITH_THING_PARTICLE:
                case SITH_THING_SPRITE:
                    sithThing_DestroyThing((s8 *)node);
                    break;
                }
                node = F5_PTR_LOAD(&node->pNextThingInSector, SithThing);
            } while (node != 0);
        }
    }
    if (clearMaskWord & 2) {
        u16 idx = F5_PTR_GET(wp_ctx_ptr, WpCtx)->slots[(s32)((s8 *)sector - F5_PTR_LOAD(&((WorldCtx *)world_ptr)->cells, s8)) >> 6];
        if (idx != 0xFFFF) {
            RenderNode *rec = &F5_PTR(RenderNode, F5_PTR_GET(wp_ctx_ptr, WpCtx)->entries)[idx];
            rec->flags &= ~0x400;
        }
        sithSoundMixer_SetSectorAmbientSound((s8 *)sector, 0x13D, 1.0f);
    }
}

/* --- member 2: sithWorld_EnableRegionCellBits --- */

void sithWorld_EnableRegionCellBits(SithSectorRec *region_hdr) {
    u8 *cell_byte_ptr;
    u32 walk_idx;
    u32 cell_val;
    u8 cell_bits;
    walk_idx = (u32)region_hdr->pairIdx;
    if (walk_idx != 0xffff) {
        do {
            cell_val = F5_PTR(u32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists)[walk_idx];
            cell_byte_ptr = F5_PTR(u8, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals + (cell_val & 0xffff) * 2);
            cell_bits = *cell_byte_ptr;
            walk_idx = walk_idx + 1;
            if ((cell_bits & 1) != 0) {
                *cell_byte_ptr = (cell_bits | 0x20) & 0xfe;
            }
        } while ((cell_val & SITH_PORTAL_LIST_END) == 0);
    }
    region_hdr->flags = region_hdr->flags | SITH_SECTOR_ADJOINSOFF;
}

/* --- member 3: sithWorld_DisableRegionCellBits --- */

void sithWorld_DisableRegionCellBits(SithSectorRec *region_hdr)
{
  u8 *cell_byte_ptr;
  u32 walk_idx;
  u32 cell_val;
  u8 cell_bits;

  walk_idx = (u32)region_hdr->pairIdx;
  if (walk_idx != 0xffff) {
    do {
      cell_val = F5_PTR(u32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists)[walk_idx];
      cell_byte_ptr = F5_PTR(u8, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals + (cell_val & 0xffff) * 2);
      cell_bits = *cell_byte_ptr;
      walk_idx = walk_idx + 1;
      if ((cell_bits & 0x20) != 0) {
        *cell_byte_ptr = (cell_bits | 1) & 0xdf;
      }
    } while ((cell_val & SITH_PORTAL_LIST_END) == 0);
  }
  region_hdr->flags = region_hdr->flags & 0xff7f;
}

/* --- member 4: sithThing_GetNumAttachedThings --- */

s32 sithThing_GetNumAttachedThings(SithSectorRec *sector)
{
  s32 node_count;
  SithThing *link_walk;

  node_count = 0;
  for (link_walk = F5_PTR(SithThing, sector->pFirstThingInSector); link_walk != NULL;
      link_walk = F5_PTR(SithThing, link_walk->pNextThingInSector)) {
    node_count = node_count + 1;
  }
  return node_count;
}

/* --- member 5: sithWorld_FindKeyEntry --- */
/* match_v100: prof=gcc295_fpfix_o2_r4k_asn64 */


static inline u32 sithWorld_BinarySearchMid(u32 lo, u32 hi, u32 prev) {
    u32 tmp = (lo + hi) >> 1;
    u32 mid = prev + 1;
    if (tmp != prev) {
        mid = tmp;
    }
    return mid;
}

u32 sithWorld_FindKeyEntry(s32 tableKeyWord) {
    u32 lo;
    u32 hi;
    u32 prev;
    s32 key;
    u32 mid;
    SithSectorRec *entry;
    u16 halfVal;
    s32 cmp;

    lo = 0;
    hi = F5_PTR(WpResCountHdr, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->count - 1;
    prev = -1U;
    key = (tableKeyWord - ((s32)((WorldCtx *)world_ptr)->head_base)) >> 3;
    while (mid = sithWorld_BinarySearchMid(lo, hi, prev),
           entry = &F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[mid],
           halfVal = entry->surfBaseIdx,
           prev = mid,
           cmp = ((u32)key < halfVal),
           cmp || (u32)key >= (u32)(halfVal + entry->numSurfs)) {
        if (cmp) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    return mid;
}
/* --- member 6: sithSector_GetSectorIndex --- */

s32 sithSector_GetSectorIndex(s32 addr)
{
  return (addr - (s32)((WorldCtx *)world_ptr)->cells) >> 6;
}

/* --- member 7: sithThing_SetThingFlags --- */


void sithThing_SetThingFlags(s8 *thingBytesPtr, s32 flagBitsToSet) {
    u16 prev = *(u16 *)thingBytesPtr;
    u32 cur_flags = prev | flagBitsToSet;
    *(u16 *)thingBytesPtr = cur_flags;
    if (!(prev & 2) && (cur_flags & 2)) {
        s8 *node = F5_PTR_LOAD((thingBytesPtr + 0x38), s8);
        if (node != 0) {
            do {
                switch (((SithThing *)node)->type) {
                case SITH_THING_ACTOR:
                case SITH_THING_PLAYER:
                    sithThing_ExitSector(node);
                    sithThing_EnterSector(node, thingBytesPtr, 0, 0);
                    break;
                case SITH_THING_PARTICLE:
                case SITH_THING_SPRITE:
                    sithThing_DestroyThing(node);
                    break;
                }
                node = F5_PTR_LOAD((node + 0x2C), s8);
            } while (node != 0);
        }
    }
}

/* --- member 8: sithSurface_FindByPackedTriList --- */
/* imp_v106_cpu: prof=gcc295_fpfix_o2_r4k_asn64 size=376/376 ex=360/376 dw=4 */


s32 *sithSurface_FindByPackedTriList(s32 triListPtrWord)
{
  s32 *ptr2;
  s32 val2;
  s32 val3;
  s32 idx;
  u16 *halfPtr;
  u16 val;
  u32 j;
  u16 count;
  u16 *ptr;
  halfPtr = link_word_tile_cell_lookup(triListPtrWord);
  count = 0;
  while (!(halfPtr[count++] & 0x8000))
  {
  }

  idx = sithWorld_FindKeyEntry(triListPtrWord);
  {
    WorldCellEntry *entry = &F5_PTR(WorldCellEntry, ((WorldCtx *)world_ptr)->cells)[idx];
    if (entry->id_u16 != 0xFFFF)
    {
      ptr2 = F5_PTR(s32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists) + entry->id_u16;
    do
    {
      val2 = *ptr2;
      if (!(val2 & SITH_PORTAL_BLOCKED))
      {
        val3 = 0;
        ptr = (F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals) + (val2 & 0xFFFF)) + 3;
        do
        {
          for (j = 0; j < count; j++)
          {
            if ((halfPtr[val3] & (~0x8000)) == (ptr[j] & (~0x8000)))
            {
              val3++;
              if (val3 == count)
              {
                return ptr2;
              }
              break;
            }
          }

        }
        while (j != count);
      }
      ptr2++;
    }
    while (!(val2 & SITH_PORTAL_LIST_END));
  }
  }
  idx = (triListPtrWord - ((s32)((WorldCtx *)world_ptr)->head_base)) >> 3;
  return F5_PTR(s32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists) + idx;
}
/* --- member 9: sithSurface_GetSurfaceByPackedID --- */


s32 sithSurface_GetSurfaceByPackedID(u32 packedSurfId)
{
  u32 *ptr;
  u32 entryQuadWord;
  s32 val;
  int surfIdxMask;
  s32 entryRowPtr;
  u16 *halfPtr;
  u16 *halfPtr2;
  u16 *surfEntryList;
  u32 j;
  u16 count;
  u32 rowIndex;
  SithSectorRec *sector;
  u16 *triIdList;
  count = 0;
  triIdList = (F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals) + (packedSurfId & 0xFFFF)) + 3;
  while (!(triIdList[count++] & 0x8000))
  {
  }

  surfEntryList = &F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[(packedSurfId >> 16) & 0xFFF].pairIdx;
  ptr = F5_PTR(u32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists) + (*surfEntryList);
  surfIdxMask = 0xFFF;
  do
  {
    entryQuadWord = *ptr;
    if ((entryQuadWord & 0xFFFF) == (packedSurfId & 0xFFFF))
    {
      break;
    }
    ptr++;
  }
  while (!(entryQuadWord & SITH_PORTAL_LIST_END));
  sector = &F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors)[F5_U32_HI16(ptr) & surfIdxMask];
  entryRowPtr = ((s32)((WorldCtx *)world_ptr)->head_base) + (sector->surfBaseIdx * 8);
  for (rowIndex = 0; rowIndex < sector->numSurfs; rowIndex++, entryRowPtr += 8)
  {
    halfPtr = link_word_tile_cell_lookup(entryRowPtr);
    val = 0;
    do
    {
      for (j = 0; j < count; j++)
      {
        if ((triIdList[val] & (~0x8000)) == (halfPtr[j] & (~0x8000)))
        {
          val++;
          if (val == count)
          {
            return entryRowPtr;
          }
          break;
        }
      }

    }
    while (j != count);
  }

  return 0;
}

/* --- member 10: sithSector_FindWpSectorEntryByKey --- */

s32 *sithSector_FindWpSectorEntryByKey(u32 wpSectorKeyPacked) {
    s32 *pWpSectorWordWalk;
    s32 wpSectorWord;

    pWpSectorWordWalk = F5_PTR(s32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists + (F5_PTR(SithSectorRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->sectors + (((wpSectorKeyPacked >> 0x10) & 0xFFF) << 6))->pairIdx * 4));
    do {
        wpSectorWord = *pWpSectorWordWalk;
        if ((wpSectorWord & 0xFFFF) == (wpSectorKeyPacked & 0xFFFF)) {
            break;
        }
        pWpSectorWordWalk += 1;
    } while (!(wpSectorWord & SITH_PORTAL_LIST_END));
    return pWpSectorWordWalk;
}
