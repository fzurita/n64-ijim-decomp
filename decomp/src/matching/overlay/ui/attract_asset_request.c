/* MATCHING TIER-1 GROUP TU (37 fns): eeprom_save_boot_init + save_slot_new_game_init + save_slot_load + save_slot_write + eeprom_settings_sync_save + eeprom_logo_seen_flag_set + eeprom_max_level_unlock_save + pak_packet_cells_reset + save_slot_progress_commit + save_slot_cfg_blob_select + trigraph_char_pack + packed_three_char_code_decode + save_slot_occupied_mask_get + save_active_slot_idx_get + eeprom_settings_restore + eeprom_save_buffer_clear + logo_exit_flag_read + eeprom_level_is_unlocked + save_slot_ptr_if_occupied + save_slot_commit_and_flush + save_slot_erase + save_slot_unlocked_level_calc + eeprom_async_task_start + eeprom_async_task_stop + level_treasures_found_count + level_treasure_is_found + level_treasure_mark_found + total_treasure_points_calc + eeprom_save_buffer_load + eeprom_save_buffer_flush + eeprom_async_write_post + eeprom_async_writer_thread + game_state_and_expansion_pak_reset + boot_blank_frames_render + eeprom_verify_status_classify + gain_bytes_word_pack + gain_bytes_word_unpack
   union 0x41003bc0..0x410050a0 (5344 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_shared_types.h"
#include "types.h"
#include "sith_types.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): eeprom_save_boot_init --- */


extern void *heap_alloc();
extern void heap_free();
extern u8 get_disk_complete_flag();
extern s32 drive_mount_load();
extern void drive_mount_release();
extern s32 pak_workbuf_eeprom_format_verify();
extern void mem_zero_dcache();
extern void *res_load_by_name();
extern s32 pad_is_connected();
extern void eeprom_settings_restore();
extern void eeprom_save_buffer_clear();
extern s32 eeprom_save_buffer_load();
extern void game_state_and_expansion_pak_reset();
extern void boot_blank_frames_render();
extern s32 eeprom_verify_status_classify();
extern s32 drive_ring_active_slot;

extern EngineGameState g_engine_game_state;
extern u8 g_eeprom_async_wait_flag;
extern s32 attract_movie_task_handle;
extern u32 padctl_ptr;
extern s32 g_boot_drive_data_mount_name;
extern s32 g_gamesave_res_name;

extern void name_table_entry_walk();
extern s32 mode_cell_ptr;
extern void c_memcpy();
extern void save_slot_cfg_blob_select(u8 padSlotIndexByte);
extern void packed_three_char_code_decode();
extern void eeprom_save_buffer_flush(unsigned char arg_flag_1);
extern u8 ctrl_pak_blob_src_w[];
extern u32 save_slot_ptr_if_occupied();
extern void trigraph_char_pack();
extern void save_slot_commit_and_flush(s32 srcPadStatePtr, u8 padSlotIndexByte);
extern s32 gain_bytes_word_pack();
extern s32 pak_workbuf_write_gated_dispatch();
extern void eeprom_async_write_post();
extern u8 g_eeprom_write_ok_flag;
extern unsigned char pak_eeprom_staging_bytes;
extern void gain_bytes_word_unpack(u16 packedGainWord);
extern s32 g_game_options_flags;
extern s32 engine_mutex_create();
extern s32 engine_task_alloc_thunk();
extern void engine_task_start();
extern void eeprom_async_writer_thread();
extern s32 g_eeprom_task_name;
extern s32 g_eeprom_async_mutex;
extern void engine_task_destroy();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern u8 g_sith_checkpointFlagsBuf[];
extern EngineGameState engine_game_state_d0_d8_block;
extern s32 pak_workbuf_read_gated_dispatch();
extern s32 drive_completion_release();
extern s32 gamemain_selfcopy_arg_w;
extern u32 drive_sync_wait_result();
extern s32 get_dslot_dev_base_offset();
extern s32 menu_state_zero_and_reset();
extern ModeGfxCfg canvas_display_mode_cfg_block;
extern void matrix_identity_init(void *);
extern void color_rgb_bytes_store(s32, s32, s32);
extern void dl_clear_pass_enable_set(s32);
extern void dl_append_rect_arg_a_set(s32);
extern void dl_append_rect_arg_b_set(s32);
extern void dl_ushort_table_ptr_set(s32);
extern void pad_records_pump(void);
extern void dc0_retry_wait(void);
extern void ring_cursor_zeroer(void);
extern void dl_segment_begin(CanvasCtx *);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u32);

void eeprom_save_boot_init(void)
{
  s32 loadThreadRetWord;
  s32 padctlAllocWord;
  s32 loadResultWord;
  s32 loadedAssetPtrWord;
  g_eeprom_async_wait_flag = 0;
  attract_movie_task_handle = 0;
  boot_blank_frames_render(0x10);
  padctlAllocWord = heap_alloc(0xF0, 0x80);
  padctl_ptr = (u32)(padctlAllocWord);
  mem_zero_dcache(padctlAllocWord, 0xF0);
  game_state_and_expansion_pak_reset();
  do
  {
#ifdef PC_PORT
    /* PC_PORT: On N64 interrupts preempt this spin-wait while boot flags clear;
     * on PC's cooperative fiber scheduler, yield explicitly if still waiting. */
    if (get_disk_complete_flag() == 1) {
      extern void osYieldThread(void);
      osYieldThread();
    }
#endif
  }
  while (get_disk_complete_flag() == 1);
  drive_ring_active_slot = drive_mount_load(&g_boot_drive_data_mount_name);
  loadResultWord = res_load_by_name(&g_gamesave_res_name);
  loadedAssetPtrWord = loadResultWord;
  loadThreadRetWord = pak_workbuf_eeprom_format_verify(loadedAssetPtrWord, &eeprom_verify_status_classify);
  heap_free(loadedAssetPtrWord);
  drive_mount_release(drive_ring_active_slot);
  if (loadThreadRetWord == 0)
  {
    g_engine_game_state.pak_write_latch = 1;
  }
  if (((g_eeprom_async_wait_flag != 0) || (eeprom_save_buffer_load() == 0)) || ((((Rs3dPadCtl *)padctl_ptr)->padctl_ptr_byte) != 0x37))
  {
    eeprom_save_buffer_clear();
 do {
     g_eeprom_async_wait_flag = 0;
 } while (0);
  }
  boot_blank_frames_render(0x20);
  g_engine_game_state.pad_ready_flag = (s8) (pad_is_connected(0) == 0);
  eeprom_settings_restore();
}
/* --- member 1: save_slot_new_game_init --- */


void save_slot_new_game_init(u8 resetByteArgCls, s32 nameWalkCtxArg)
{
  s8 selModeByte;
  g_engine_game_state.difficulty20 = 0;
  g_engine_game_state.health_floor = 0x3E8;
  g_engine_game_state.cog_health_msg_en = 0;
  g_engine_game_state.save_ext_word_b = 0;
  g_engine_game_state.save_ext_word_a = 0;
  g_engine_game_state.cog_state_word = 0;
  g_engine_game_state.difficulty10 = 0;
  if (mode_cell_ptr != 0xA)
  {
    g_engine_game_state.pak_subfield_lo = 0xD;
    g_engine_game_state.pak_subfield_mid = 2;
    g_engine_game_state.pak_subfield_hi = 3;
  }
  else
  {
    g_engine_game_state.pak_subfield_lo = 0xD;
    g_engine_game_state.pak_subfield_mid = 1;
    g_engine_game_state.pak_subfield_hi = 0;
  }
  mem_zero_dcache((s32) &g_engine_game_state.pak_bitmap[0], 0x16);
  mem_zero_dcache((s32) &g_engine_game_state.cfg_bytes_u.raw_24[0], 0x10);
  mem_zero_dcache((s32) &g_engine_game_state.bitfield10[0], 0x16);
  selModeByte = 3;
  g_engine_game_state.cfg_bytes_u.fields.cfg_slot_02 = 1;
  g_engine_game_state.max_level = 0;
  mode_cell_ptr = 0;
  g_engine_game_state.cur_pad = resetByteArgCls;
  if ((g_engine_game_state.opt_flags.w) & 0x200)
  {
    selModeByte = 5;
  }
  g_engine_game_state.sel_bytes_u.mode_byte0 = selModeByte;
  name_table_entry_walk((s32) &g_engine_game_state.name_code[0], nameWalkCtxArg);
}

/* --- member 2: save_slot_load --- */


void save_slot_load(u8 padIdxByte)
{
  Rs3dPadEnt *e = (Rs3dPadEnt *) ((u8 *)padctl_ptr + (padIdxByte * 0x4E));
  u32 m = e->level_health_hi;
  m >>= 3;
  mode_cell_ptr = m;
  g_engine_game_state.difficulty10 = e->cfg_difficulty10_u32;
  g_engine_game_state.cog_state_word = e->cfg_word14_u32;
  g_engine_game_state.difficulty20 = e->difficulty;
  g_engine_game_state.save_ext_word_a = e->cfg_word18_u32;
  g_engine_game_state.save_ext_word_b = e->cfg_word1c_u32;
  g_engine_game_state.cog_health_msg_en = (e->level_health_hi >> 2) & 1;
  g_engine_game_state.health_floor = ((e->level_health_hi << 8) | e->level_health_lo) & 0x3FF;
  g_engine_game_state.pak_subfield_lo = e->quick_slots_lo & 0x1F;
  g_engine_game_state.pak_subfield_mid = (((u32) (e->quick_slots_lo | (e->quick_slots_hi << 8))) >> 5) & 0x1F;
  g_engine_game_state.pak_subfield_hi = (e->quick_slots_hi >> 2) & 0x1F;
  if (m < e->max_level)
  {
    m = e->max_level;
  }
  g_engine_game_state.max_level = m;
  g_engine_game_state.cur_pad = padIdxByte;
  g_engine_game_state.sel_bytes_u.bytes.b0 = (g_engine_game_state.opt_flags.w & 0x200) ? (5) : (3);
  c_memcpy(g_engine_game_state.pak_bitmap, e->pak_bitmap, 0x16);
  c_memcpy(g_engine_game_state.bitfield10, e->pak_bitmap, 0x16);
  save_slot_cfg_blob_select(padIdxByte);
  packed_three_char_code_decode(e, g_engine_game_state.name_code);
  if ((((Rs3dPadCtl *)padctl_ptr)->slot_flags & 3) != padIdxByte)
  {
    ((Rs3dPadCtl *)padctl_ptr)->slot_flags &= 0xFC;
    ((Rs3dPadCtl *)padctl_ptr)->slot_flags |= padIdxByte;
    eeprom_save_buffer_flush(0);
  }
}
/* --- member 3: save_slot_write --- */


void save_slot_write(u8 padSlotIdx)
{
  Rs3dPakPkt pkt;
  
  u8 *slot;
  u32 m;
  u32 b;
  u16 f;
  mem_zero_dcache(&pkt, 0x4E);
  slot = save_slot_ptr_if_occupied(padSlotIdx);
  if (slot != 0)
  {
    c_memcpy(&pkt.pad_cfg_block, slot + 0x26, 0x10);
  }
  b = g_engine_game_state.cog_health_msg_en != 0;
  pkt.flags = b << 10;
  pkt.save_words[0] = g_engine_game_state.difficulty10;
  pkt.difficulty = g_engine_game_state.difficulty20;
  pkt.save_words[1] = g_engine_game_state.cog_state_word;
  pkt.save_words[2] = g_engine_game_state.save_ext_word_a;
  pkt.save_words[3] = g_engine_game_state.save_ext_word_b;
  f = pkt.flags;
  pkt.flags = f | (((u16) mode_cell_ptr) << 11);
  f = pkt.flags;
  pkt.flags = f;
  pkt.flags = g_engine_game_state.health_floor | pkt.flags;
  pkt.pak_subfields = ((g_engine_game_state.pak_subfield_mid << 5) | g_engine_game_state.pak_subfield_lo) | (g_engine_game_state.pak_subfield_hi << 10);
  m = mode_cell_ptr;
  if (m < g_engine_game_state.max_level)
  {
    m = g_engine_game_state.max_level;
  }
  pkt.mode_cell_ptr_byte = m;
  c_memcpy(pkt.pak_bitmap, g_engine_game_state.pak_bitmap, 0x16);
  if (mode_cell_ptr == pkt.mode_cell_ptr_byte)
  {
    c_memcpy(&pkt.pad_cfg_block, g_engine_game_state.cfg_bytes_u.raw_24, 0x10);
  }
  else
  {
    pkt.pad_cfg_block.h = *((u16 *) g_engine_game_state.cfg_bytes_u.raw_24);
  }
  c_memcpy(pkt.c_memcpy_u8, ctrl_pak_blob_src_w, 0x10);
  trigraph_char_pack(&pkt, ctrl_pak_blob_src_w + 0x29);
  save_slot_commit_and_flush(&pkt, padSlotIdx);
}
/* --- member 4: eeprom_settings_sync_save --- */


void eeprom_settings_sync_save(void) {
    u8 buf[0x40];
    u32 v = gain_bytes_word_pack();
    Rs3dPadCtl *pad = (Rs3dPadCtl *)padctl_ptr;

    if (v != (pad->word_unpack_u8 | (pad->count_u8 << 8)) || g_engine_game_state.opt_flags.w != pad->flags_u8) {
        pad->count_u8 = v >> 8;
        pad->word_unpack_u8 = v;
        ((Rs3dPadCtl *)padctl_ptr)->flags_u8 = ((struct Rs3dPadStatePollBytes *)&g_engine_game_state)->fld_7 & 0x3F;
        ((Rs3dPadCtl *)padctl_ptr)->padctl_ptr_byte = 0x37;
        if (attract_movie_task_handle == 0) {
            if (pak_workbuf_write_gated_dispatch(1, 0, 0, (s32)buf, (s32)padctl_ptr, 0xF0) & 0xFF) {
                g_engine_game_state.pak_write_latch = 1;
            }
            if (pak_workbuf_write_gated_dispatch(1, 0, 1, (s32)buf, (s32)padctl_ptr, 0xF0) & 0xFF) {
                g_engine_game_state.pak_write_latch = 1;
            }
        } else {
            eeprom_async_write_post();
        }
    }
}
/* --- member 5: eeprom_logo_seen_flag_set --- */

void eeprom_logo_seen_flag_set(void) {
    u8 save_buf[64];
    u8 padCtlFlagsByteEA;

    padCtlFlagsByteEA = (((Rs3dPadCtl *)padctl_ptr)->slot_flags);
    if (!((padCtlFlagsByteEA >> 6) & 1)) {
        (((Rs3dPadCtl *)padctl_ptr)->slot_flags) = (u8) (padCtlFlagsByteEA | 0x40);
        ((Rs3dPadCtl *)padctl_ptr)->padctl_ptr_byte = 0x37;
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, save_buf, padctl_ptr, 0xF0) & 0xFF) {
            g_eeprom_write_ok_flag = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, save_buf, padctl_ptr, 0xF0) & 0xFF) {
            g_eeprom_write_ok_flag = 1;
        }
    }
}
/* --- member 6: eeprom_max_level_unlock_save --- */

void eeprom_max_level_unlock_save(u32 assetPairIndexArg) {
    u8 save_buf[64];
    u8 padCtlByteEC;

    padCtlByteEC = (F5_PTR(Rs3dPadCtl, padctl_ptr)->asset_pair_idx);
    if (assetPairIndexArg >= (u32) (padCtlByteEC & 0x1F)) {
        (F5_PTR(Rs3dPadCtl, padctl_ptr)->asset_pair_idx) = (u8) (padCtlByteEC & 0xE0);
        (F5_PTR(Rs3dPadCtl, padctl_ptr)->asset_pair_idx) = (u8) ((F5_PTR(Rs3dPadCtl, padctl_ptr)->asset_pair_idx) | (assetPairIndexArg + 1));
        (F5_PTR(Rs3dPadCtl, padctl_ptr)->padctl_ptr_byte) = 0x37;
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, save_buf, padctl_ptr, 0xF0) & 0xFF) {
            g_eeprom_write_ok_flag = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, save_buf, padctl_ptr, 0xF0) & 0xFF) {
            g_eeprom_write_ok_flag = 1;
        }
    }
}
/* --- member 7: pak_packet_cells_reset --- */


void pak_packet_cells_reset(void) {
    g_engine_game_state.difficulty20 = 0;
    g_engine_game_state.save_ext_word_b = 0;
    g_engine_game_state.save_ext_word_a = 0;
    g_engine_game_state.cog_state_word = 0;
    g_engine_game_state.difficulty10 = 0;
    g_engine_game_state.cog_health_msg_en = 0;
    g_engine_game_state.health_floor = 0x3E8;
    if (mode_cell_ptr != 0xA) {
        g_engine_game_state.pak_subfield_lo = 0xD;
        g_engine_game_state.pak_subfield_mid = 2;
        g_engine_game_state.pak_subfield_hi = 3;
        return;
    }
    g_engine_game_state.pak_subfield_lo = 0xD;
    g_engine_game_state.pak_subfield_mid = 1;
    g_engine_game_state.pak_subfield_hi = 0;
}

/* --- member 8: save_slot_progress_commit --- */

void save_slot_progress_commit(u8 padSlotIndexByte)
{
  s32 padSlotAddrPtr;
  u16 pakWordValueB;
  u16 pakWordValueA;
  u8 padSlotIndex;
  void *pakStageBasePtr;
  padSlotIndex = padSlotIndexByte & 0xFF;
  padSlotAddrPtr = save_slot_ptr_if_occupied(padSlotIndex);
  if (padSlotAddrPtr != 0)
  {
    c_memcpy(padSlotAddrPtr + 0x38, (s32) (&pak_eeprom_staging_bytes), 0x16);
    pakStageBasePtr = (&pak_eeprom_staging_bytes) - 0x37;
    pakWordValueA = (((EngineGameState *)pakStageBasePtr)->cfg_bytes_u.fields.cfg_points);
    F5_U16_HI8(((u8 *)((u32)padSlotAddrPtr)) + 0x26) = (u8) (pakWordValueA >> 8);
    F5_U16_LO8(((u8 *)((u32)padSlotAddrPtr)) + 0x26) = (u8) pakWordValueA;
    pakWordValueB = (((EngineGameState *)pakStageBasePtr)->cfg_bytes_u.fields.cfg_points);
    F5_U16_HI8(((u8 *)((u32)padSlotAddrPtr)) + 0x16) = (u8) (pakWordValueB >> 8);
    F5_U16_LO8(((u8 *)((u32)padSlotAddrPtr)) + 0x16) = (u8) pakWordValueB;
    save_slot_commit_and_flush(padSlotAddrPtr, padSlotIndex);
  }
}

/* --- member 9: save_slot_cfg_blob_select --- */

typedef struct SaveSlotBlobCfg {
    u8 pad_00[0x16];
    u8 blob_a[0x10];
    u8 blob_b[0x10];
    u8 mode_id;
    u8 pad_37[0x17];
} SaveSlotBlobCfg;

void save_slot_cfg_blob_select(u8 padSlotIndexByte) {
    SaveSlotBlobCfg *padSlotPtr;

    padSlotPtr = (SaveSlotBlobCfg *)(padctl_ptr + ((padSlotIndexByte & 0xFF) * 0x4E));
    if (mode_cell_ptr == padSlotPtr->mode_id) {
        c_memcpy((s32) &ctrl_pak_blob_src_w, (s32) padSlotPtr->blob_b, 0x10);
        return;
    }
    c_memcpy((s32) &ctrl_pak_blob_src_w, (s32) padSlotPtr->blob_a, 0x10);
}

/* --- member 10: trigraph_char_pack --- */


void trigraph_char_pack(TrigraphCodePair *dst, u8 *in) {
    u8 buf[0x40];
    u8 i;
    u16 packed;

    for (i = 0; i < 3; i++) {
        s32 c = in[i];
        if ((u8)(c - 'A') < 0x1A) {
            buf[i] = (c - 'A') & 0x1F;
        } else if ((u8)c == '!') {
            buf[i] = 0x1A;
        } else if ((u8)c == '?') {
            buf[i] = 0x1B;
        } else if ((u8)c == '&') {
            buf[i] = 0x1C;
        }
    }
    packed = buf[0] | (buf[1] << 5) | (buf[2] << 10);
    dst->packed_hi = packed >> 8;
    dst->packed_lo = packed;
}

/* --- member 11: packed_three_char_code_decode --- */


void packed_three_char_code_decode(TrigraphCodePair *src, char *out) {
    u8 i;
    for (i = 0; i < 3; i++) {
        u32 c = ((src->packed_lo | (src->packed_hi << 8)) >> (i * 5)) & 0x1F;
        if (c < 0x1A) {
            out[i] = c + 'A';
        } else if (c == 0x1A) {
            out[i] = '!';
        } else if (c == 0x1B) {
            out[i] = '?';
        } else if (c == 0x1C) {
            out[i] = '&';
        }
    }
    out[3] = '\0';
}

/* --- member 12: save_slot_occupied_mask_get --- */

u32 save_slot_occupied_mask_get(void)
{
  int padctl_byte_ea_masked;
  padctl_ptr++;
  padctl_ptr--;
  padctl_byte_ea_masked = (((Rs3dPadCtl *)padctl_ptr)->slot_flags) & 0x1C;
  return ((u32) padctl_byte_ea_masked) >> 2;
}

/* --- member 13: save_active_slot_idx_get --- */

u8 save_active_slot_idx_get(void)
{
  return ((Rs3dPadCtl *)padctl_ptr)->slot_flags & 3;
}

/* --- member 14: eeprom_settings_restore --- */

void eeprom_settings_restore(void) {
    gain_bytes_word_unpack((((Rs3dPadCtl *)padctl_ptr)->word_unpack_u8) | ((((Rs3dPadCtl *)padctl_ptr)->count_u8) << 8));
    g_game_options_flags = (((Rs3dPadCtl *)padctl_ptr)->flags_u8) & 0x3F;
}
/* --- member 15: eeprom_save_buffer_clear --- */

void eeprom_save_buffer_clear(void)

{
  mem_zero_dcache(padctl_ptr,0xf0);
  game_state_and_expansion_pak_reset();
  eeprom_settings_sync_save();
  return;
}

/* --- member 16: logo_exit_flag_read --- */

u8 logo_exit_flag_read(void)
{
  return (((Rs3dPadCtl *)padctl_ptr)->slot_flags >> 6) & 1;
}

/* --- member 17: eeprom_level_is_unlocked --- */

s32 eeprom_level_is_unlocked(u32 query_value)
{
  return query_value < (((Rs3dPadCtl *)padctl_ptr)->asset_pair_idx & 0x1f);
}

/* --- member 18: save_slot_ptr_if_occupied --- */


u32 save_slot_ptr_if_occupied(s32 padIdxWord) {
    s32 maskedPadIdxWord = padIdxWord & 0xFF;
    if (!(((((Rs3dPadCtl *)padctl_ptr)->slot_flags) >> (maskedPadIdxWord + 2)) & 1)) {
        return 0;
    }
    return padctl_ptr + (maskedPadIdxWord * 0x4E);
}

/* --- member 19: save_slot_commit_and_flush --- */

void save_slot_commit_and_flush(s32 srcPadStatePtr, u8 padSlotIndexByte)
{
  s32 padSlotDestPtr;
  s32 padSlotIndex;
  padSlotIndex = padSlotIndexByte & 0xFF;
  padSlotDestPtr = padctl_ptr + (padSlotIndex * 0x4E);
  if (srcPadStatePtr != padSlotDestPtr)
  {
    c_memcpy(padSlotDestPtr, srcPadStatePtr, 0x4E);
  }
  (F5_PTR(Rs3dPadCtl, padctl_ptr)->slot_flags) = (u8) (((F5_PTR(Rs3dPadCtl, padctl_ptr)->slot_flags)) | (1 << (padSlotIndex + 2)));
  (F5_PTR(Rs3dPadCtl, padctl_ptr)->slot_flags) = (u8) (((F5_PTR(Rs3dPadCtl, padctl_ptr)->slot_flags)) & 0xFC);
  (F5_PTR(Rs3dPadCtl, padctl_ptr)->slot_flags) = (u8) ((padSlotIndexByte & 0xFF) | ((F5_PTR(Rs3dPadCtl, padctl_ptr)->slot_flags)));
  eeprom_save_buffer_flush(0U);
}

/* --- member 20: save_slot_erase --- */

void save_slot_erase(u8 padSlotIndexValue) {
    s32 maskedPadSlotIndex;

    maskedPadSlotIndex = padSlotIndexValue & 0xFF;
    mem_zero_dcache(padctl_ptr + (maskedPadSlotIndex * 0x4E), 0x4E);
    (((Rs3dPadCtl *)padctl_ptr)->slot_flags) = (u8) ((((Rs3dPadCtl *)padctl_ptr)->slot_flags) & ~(1 << (maskedPadSlotIndex + 2)));
    eeprom_save_buffer_flush(0U);
}

/* --- member 21: save_slot_unlocked_level_calc --- */


u8 save_slot_unlocked_level_calc(SaveSlotUnlockMask *ctx)
{
  u32 total = 0;
  u32 i;
  u8 ret;
  for (i = 0; i < 0x11; i++)
  {
    u32 bit;
    for (bit = i * 10; bit < (i * 10) + 10; bit++)
    {
      if ((ctx->bitmap[bit >> 3] >> (bit & 7)) & 1)
      {
        if (i == 0x10)
        {
          total += 40;
        }
        else
        {
          total += 10;
        }
      }
    }
  }

  ret = ctx->max_level;
  if ((ret == 0x10) && (total < 0x5DC))
  {
    ret = 0xF;
  }
  return ret;
}
/* --- member 22: eeprom_async_task_start --- */

void eeprom_async_task_start(void) {
    attract_movie_task_handle = engine_task_alloc_thunk(4, 0x400, 9, &eeprom_async_writer_thread, &g_eeprom_task_name);
    g_eeprom_async_mutex = engine_mutex_create();
    engine_task_start(attract_movie_task_handle);
}

/* --- member 23: eeprom_async_task_stop --- */

void eeprom_async_task_stop(void)
{
  if (attract_movie_task_handle != 0)
  {
    osRecvMesg(g_eeprom_async_mutex, 0, 1);
    engine_task_destroy(attract_movie_task_handle);
    osSendMesg(g_eeprom_async_mutex, 0, 0);
    heap_free(g_eeprom_async_mutex);
  }
  g_eeprom_async_mutex = (attract_movie_task_handle = 0);
  return;
}

/* --- member 24: level_treasures_found_count --- */
s32 level_treasures_found_count(s32 startBitIndexWord) {
    u32 start = startBitIndexWord * 10;
    u32 i = start;
    s32 cnt = 0;
    if (start < start + 10) {
        do {
            cnt += (g_sith_checkpointFlagsBuf[i >> 3] >> (i & 7)) & 1;
            i++;
        } while (i < start + 10);
    }
    return cnt;
}

/* --- member 25: level_treasure_is_found --- */


u32 level_treasure_is_found(s32 row, s32 col) {
    u32 idx = row * 10 + col;
    return (engine_game_state_d0_d8_block.bitfield10[idx >> 3] >> (idx & 7)) & 1;
}

/* --- member 26: level_treasure_mark_found --- */


void level_treasure_mark_found(int arg_target_1)
{
  s32 bit_index;
  s32 modeSlotByteValue;
  if ((F5_PTR(SithThing, arg_target_1)->treasureId) != 0)
  {
    modeSlotByteValue = (F5_PTR(SithThing, arg_target_1)->treasureId) - 1;
    bit_index = (mode_cell_ptr * 10) + modeSlotByteValue;
    g_engine_game_state.bitfield10[bit_index >> 3] |= (1 << (bit_index & 7));
  }
}
/* --- member 27: total_treasure_points_calc --- */


s32 total_treasure_points_calc(void) {
    s32 total = 0;
    u32 i;
    for (i = 0; i < 0x11; i++) {
        s32 sum = 0;
        u32 start = i * 10;
        u32 b;
        for (b = start; b < start + 10; b++) {
            sum += (g_sith_checkpointFlagsBuf[b >> 3] >> (b & 7)) & 1;
        }
        if (i == 0x10) {
            total += sum * 40;
        } else {
            total += sum * 10;
        }
    }
    return total;
}

/* --- member 28: eeprom_save_buffer_load --- */

s32 eeprom_save_buffer_load(void) {
    s32 readStatus;

    if (g_eeprom_write_ok_flag != 0) {
        return 0;
    }
    readStatus = pak_workbuf_read_gated_dispatch(1, 0, 0, padctl_ptr, 0xF0) & 0xFF;
    if (readStatus != 0) {
        readStatus = pak_workbuf_read_gated_dispatch(1, 0, 1, padctl_ptr, 0xF0) & 0xFF;
    }
    return readStatus == 0;
}

/* --- member 29: eeprom_save_buffer_flush --- */

void eeprom_save_buffer_flush(unsigned char arg_flag_1)
{
  unsigned char poll_result;
  u8 poll_out_buf[64];
  *((u8 *) (padctl_ptr + 0xeb)) = 0x37;
  if ((attract_movie_task_handle == 0) || (arg_flag_1 != 0))
  {
    poll_result = pak_workbuf_write_gated_dispatch(1, (int) 0, 0, poll_out_buf, padctl_ptr, 0xf0);
    if (poll_result != 0)
    {
      g_eeprom_write_ok_flag = 1;
    }
    poll_result = pak_workbuf_write_gated_dispatch(1, 0, 1, poll_out_buf, padctl_ptr, 0xf0);
    if (poll_result != 0)
    {
      g_eeprom_write_ok_flag = 1;
    }
  }
  else
  {
    eeprom_async_write_post();
  }
  return;
}

/* --- member 30: eeprom_async_write_post --- */

void eeprom_async_write_post(void)

{
  u32 alloc_block_ptr;
  
  alloc_block_ptr = heap_alloc(0xc,0);
  mem_zero_dcache(alloc_block_ptr,0xc);
  drive_completion_release(gamemain_selfcopy_arg_w,attract_movie_task_handle,alloc_block_ptr,0);
  return;
}

/* --- member 31: eeprom_async_writer_thread --- */


void eeprom_async_writer_thread(u32 *req_ptr)
{
  u32 req_buf;
  unsigned char read_res;
  u8 save_buf[64];
  mem_zero_dcache(save_buf, 0x10);
  do
  {
    req_buf = drive_sync_wait_result(*req_ptr);
    osRecvMesg(g_eeprom_async_mutex, 0, 1);
    read_res = pak_workbuf_write_gated_dispatch(1, 0, 0, save_buf, padctl_ptr, 0xf0);
    if (read_res != 0)
    {
      g_engine_game_state.pak_write_latch = 1;
    }
    read_res = pak_workbuf_write_gated_dispatch(1, 0, 1, save_buf, padctl_ptr, 0xf0);
    if (read_res != 0)
    {
      g_engine_game_state.pak_write_latch = 1;
    }
    heap_free(req_buf);
    osSendMesg(g_eeprom_async_mutex, 0, 0);
  }
  while (1);
}

/* --- member 32: game_state_and_expansion_pak_reset --- */

void game_state_and_expansion_pak_reset(void) {
    menu_state_zero_and_reset(((u8 *)(&g_engine_game_state)));
    g_engine_game_state.alt_mode_flag = (u8) (get_dslot_dev_base_offset() > 0x400000U);
    g_engine_game_state.pak_write_latch = 0;
}

/* --- member 33: boot_blank_frames_render --- */


void boot_blank_frames_render(u32 count) {
    CanvasCtx desc;
    u32 i;

    mem_zero_dcache(&desc, 0x84);
    desc.width = canvas_display_mode_cfg_block.w;
    desc.height = canvas_display_mode_cfg_block.h;
    desc.half_width = (s16)canvas_display_mode_cfg_block.w >> 1;
    desc.half_height = (s16)canvas_display_mode_cfg_block.h >> 1;
    desc.fov = 45.0f;
    desc.near_z = 0.5f;
    desc.far_z = 10.0f;
    matrix_identity_init(desc.mtx);
    color_rgb_bytes_store(0, 0, 0);
    dl_clear_pass_enable_set(1);
    dl_append_rect_arg_a_set(1);
    dl_append_rect_arg_b_set(1);
    dl_ushort_table_ptr_set(0);
    for (i = 0; i < count; i++) {
        pad_records_pump();
        dc0_retry_wait();
        ring_cursor_zeroer();
        dl_segment_begin(&desc);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    }
}

/* --- member 34: eeprom_verify_status_classify --- */


s32 eeprom_verify_status_classify(s32 modeSelValue) {
    switch (modeSelValue) {
    case PAK_VERIFY_EVT_BAD_DATA:
    case PAK_VERIFY_EVT_IO_ERROR:
        return 1;
    case PAK_VERIFY_EVT_UNFORMATTED:
        g_eeprom_async_wait_flag = 1;
        return 2;
    default:
        return 0;
    }
}

/* --- member 35: gain_bytes_word_pack --- */


s32 gain_bytes_word_pack(void) {
    return (((u8) ((EngineGameState *)(((u8 *)(&g_engine_game_state))))->gain_b[0] >> 2) & 0x1F) | ((((EngineGameState *)(((u8 *)(&g_engine_game_state))))->gain_b[1] * 8) & 0x3E0) | ((((EngineGameState *)(((u8 *)(&g_engine_game_state))))->gain_b[2] << 8) & 0x7C00);
}

/* --- member 36: gain_bytes_word_unpack --- */


void gain_bytes_word_unpack(u16 packedGainWord) {
    g_engine_game_state.gain_b[0] = (packedGainWord & 0x1F) * 4;
    g_engine_game_state.gain_b[1] = (packedGainWord >> 3) & 0x7C;
    g_engine_game_state.gain_b[2] = (packedGainWord >> 8) & 0x7C;
    if (g_engine_game_state.gain_b[0] >= 0x40) {
        g_engine_game_state.gain_b[0] |= 3;
    }
    if (g_engine_game_state.gain_b[1] >= 0x40) {
        g_engine_game_state.gain_b[1] |= 3;
    }
    if (g_engine_game_state.gain_b[2] >= 0x40) {
        g_engine_game_state.gain_b[2] |= 3;
    }
}
