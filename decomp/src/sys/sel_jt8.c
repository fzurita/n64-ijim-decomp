/* MATCHING TIER-1 GROUP TU (7 fns): sel_jt8_dispatch + menu_state_zero_and_reset + menu_flags_bits_set_b + gain_scale_defaults_reset + hashed_ring_slot_find + key_bytes_table_hash + crc32_table_build
   union 0x410038f0..0x41003bb4 (708 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_shared_types.h"
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): sel_jt8_dispatch --- */


extern EngineGameState g_engine_game_state;
extern u32 hashed_ring_slot_find();

extern int mem_zero_dcache();
extern void menu_flags_bits_set_b();
extern void gain_scale_defaults_reset();
extern s32 audio_master_volumes_apply();
extern void heap_free(s32);
extern u32 key_bytes_table_hash();
extern u32 * crc32_table_build();
extern s32 g_crc32_ring_slot_hashes[8];
extern u32 *heap_alloc(s32, s32);

s32 sel_jt8_dispatch(void *entry) {
    s32 slot = hashed_ring_slot_find(entry);
    switch (slot) {
    case CHEAT_SLOT_ALL_LEVELS:
        g_engine_game_state.opt_flags.w |= 0x40;
        break;
    case CHEAT_SLOT_BONUS_PERU:
        g_engine_game_state.opt_flags.w |= 0x80;
        break;
    case CHEAT_SLOT_ALT_SKY:
        g_engine_game_state.opt_flags.w |= 0x100;
        break;
    case CHEAT_SLOT_EXTRA_HINTS:
        g_engine_game_state.opt_flags.w |= 0x200;
        break;
    case CHEAT_SLOT_JUKEBOX:
        g_engine_game_state.opt_flags.w |= 0x10;
        break;
    case CHEAT_SLOT_CONCEPT_ART:
        g_engine_game_state.opt_flags.w |= 0x20;
        break;
    case CHEAT_SLOT_TEAM_PHOTO:
        g_engine_game_state.opt_flags.w |= 0x400;
        break;
    case CHEAT_SLOT_CREDITS:
        g_engine_game_state.opt_flags.w |= 0x800;
        break;
    }
    return slot != -1;
}

/* --- member 1: menu_state_zero_and_reset --- */

void menu_state_zero_and_reset(u32 word_arg)

{
  mem_zero_dcache(word_arg,0x88);
  menu_flags_bits_set_b();
  gain_scale_defaults_reset();
  return;
}

/* --- member 2: menu_flags_bits_set_b --- */


void menu_flags_bits_set_b(void) {
    ((EngineGameState *)(((s32 *)(&g_engine_game_state))))->opt_flags.w = (s32) (((EngineGameState *)(((s32 *)(&g_engine_game_state))))->opt_flags.w | 0xB);
}

/* --- member 3: gain_scale_defaults_reset --- */


void gain_scale_defaults_reset(void) {
    s32 gainModeWordAfterMask;

    ((EngineGameState *)(((u8 *)(&g_engine_game_state))))->gain_b[0] = 0x7F;
    ((EngineGameState *)(((u8 *)(&g_engine_game_state))))->gain_b[1] = 0x7F;
    ((EngineGameState *)(((u8 *)(&g_engine_game_state))))->gain_b[2] = 0x7F;
    gainModeWordAfterMask = (s32)((EngineGameState *)(((u8 *)(&g_engine_game_state))))->opt_flags.w & ~4;
    ((EngineGameState *)(((u8 *)(&g_engine_game_state))))->opt_flags.w = gainModeWordAfterMask;
    audio_master_volumes_apply(-5, gainModeWordAfterMask);
}

/* --- member 4: hashed_ring_slot_find --- */
u32 hashed_ring_slot_find(s32 hashKeyWord) {
    s32 hashCtx = crc32_table_build();
    s32 h = key_bytes_table_hash(hashCtx, hashKeyWord);
    u32 i;
    for (i = 0; i < 8; i++) {
        if (g_crc32_ring_slot_hashes[i] == h) {
            break;
        }
    }
    heap_free(hashCtx);
    return (i == 8) ? -1U : i;
}

/* --- member 5: key_bytes_table_hash --- */

u32 key_bytes_table_hash(int arg_ring_handle_1,int arg_search_key_2)

{
  u8 *byte_walk_ptr;
  u32 hash_acc;
  u32 byte_idx;
  
  hash_acc = 0xfac5fac5;
  byte_idx = 0;
  do {
    byte_walk_ptr = (u8 *)(arg_search_key_2 + byte_idx);
    byte_idx = byte_idx + 1;
    hash_acc = *(u32 *)(((hash_acc ^ *byte_walk_ptr) & 0xff) * 4 + arg_ring_handle_1) ^ hash_acc >> 8;
  } while (byte_idx < 8);
  return hash_acc;
}

/* --- member 6: crc32_table_build --- */

u32 *crc32_table_build(void) {
    u32 *table = heap_alloc(0x400, 0);
    u32 i;
    for (i = 0; i < 0x100; i++) {
        u32 c = i;
        u32 j;
        for (j = 0; j < 8; j++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xedb88320U;
            } else {
                c >>= 1;
            }
        }
        table[i] = c;
    }
    return table;
}
