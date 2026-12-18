/* MATCHING TIER-1 GROUP TU (7 fns): engine_game_main + no_controller_overlay_prepend + drive_first_nonzero_formatted_entry_idx + drive_formatted_entry_size_lookup + player_ctx_queue_slot_alloc_init + get_frame_delta_time + display_mode_latch_ff_screen_cfg_ptr_getter
   union 0x40000f90..0x400016fc (1900 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"
#ifdef PC_PORT
#include "pc_worldsnap.h"
#endif

/* --- member 0 (head): engine_game_main --- */
extern s32 drive_mount_cells_store(u8 arg0, u32 arg1);
extern void boot_pre_async_load_noop(void);
extern void eeprom_save_boot_init(void);
extern void save_slot_new_game_init(u8 arg0, s32 arg1);
extern void present_mempak_boot_screen(void);
extern void present_lucasarts_logo(void);
extern void present_title_artwork_menu(u8 arg0);
extern void save_slot_write(u8 arg0);
extern void credits_screen_run(u8 arg0);
extern void save_slot_progress_commit(u8 arg0);
extern void save_slot_load(u8 arg0);
extern void level_select_screen_run(void);
extern void pak_packet_cells_reset(void);
extern void save_slot_cfg_blob_select(u8 arg0);
extern s32 poll_mode_progress(void);
extern void inst_rec_table_allocator(u8 arg0);
extern void run_attract_hud_loop(void);
extern void title_sequence_run(s32 arg0);
extern void iq_shop_screen_run(void);

extern s32 g_engine_dbg_tag_str;
extern u8 engine_game_table[];
extern u32 mode_cell_ptr;
extern u8 g_engine_boot_active_flag;
extern u8 g_engine_attract_state_byte;
extern u8 title_timeout_flag;
extern u32 pad_slot_hardware_records;
extern u8 g_engine_attract_abort_flag;
extern u32 g_engine_attract_cycle_offset;
extern u32 engine_game_count;
extern EngineGameState g_engine_game_state;
extern s32 gamemain_selfcopy_arg_w;
extern u8 g_sith_ai_move_enabled;

extern void *heap_alloc();
extern void mem_zero_dcache();
extern f32 math_sin(f32 arg0);
extern s32 tex_desc_load_register();
extern s32 g_no_controller_tex_name_str;
extern s32 canvas_display_mode_cfg_block;
extern f32 time_accum_f;
extern u8 g_no_controller_flag;
extern u32 player_ctx_queue_slot_pp;
extern u8 drive_formatted_entry_size_lookup();
extern s32 drive_mount_load();
extern s32 drive_mount_release();
extern s32 drive_entry_stored_size();
extern s32 fmt_snprintf();
extern s32 g_drive_mount_data_str;
extern s32 g_level_world_path_fmt_str;
extern s32 drive_ring_active_slot;
extern void sample_frame_time_ratios(f32 *);
extern u8 g_boot_display_mode_override;

void engine_game_main(s32 *bootArg)
{
    s32 prog;
    s32 do_panel;

    gamemain_selfcopy_arg_w = *bootArg;
    drive_mount_cells_store(1, (u32)(&pad_slot_hardware_records));
    g_sith_ai_move_enabled = 1;
    g_engine_boot_active_flag = 1;
    g_engine_attract_state_byte = 0;
    g_engine_attract_cycle_offset = 0;
    boot_pre_async_load_noop();
    eeprom_save_boot_init();
    save_slot_new_game_init(0, (s32)(&g_engine_dbg_tag_str));

#ifdef PC_PORT
    loop_1:
#else
loop_1:
#endif
    while (1) {
#ifdef PC_PORT
        if (pc_worldsnap_prepare_boot_jump(&mode_cell_ptr)) {
            title_timeout_flag = 0;
            goto enter_worldsnap_play;
        }
#endif
        present_mempak_boot_screen();
    loop_2:
#ifdef PC_PORT
        if (pc_worldsnap_prepare_boot_jump(&mode_cell_ptr)) {
            title_timeout_flag = 0;
            goto enter_worldsnap_play;
        }
#endif
        present_lucasarts_logo();
    loop_3:
#ifdef PC_PORT
        if (pc_worldsnap_prepare_boot_jump(&mode_cell_ptr)) {
            title_timeout_flag = 0;
            goto enter_worldsnap_play;
        }
#endif
        g_engine_game_state.next_state = 0;
        present_title_artwork_menu(0);
#ifdef PC_PORT
        if (pc_worldsnap_prepare_boot_jump(&mode_cell_ptr)) {
            title_timeout_flag = 0;
            goto enter_worldsnap_play;
        }
#endif
        switch (g_engine_game_state.next_state) {
        run_credits:
            g_engine_game_state.max_level = 0x10;
            save_slot_write(g_engine_game_state.cur_pad);
            credits_screen_run(0);
            goto run_level_select;
        commit_progress:
            save_slot_progress_commit(g_engine_game_state.cur_pad);
        case ENGINE_STATE_LOAD_GAME:
        run_level_select:
            save_slot_load(g_engine_game_state.sel_pad);
            level_select_screen_run();
#ifdef PC_PORT
            if (pc_worldsnap_prepare_boot_jump(&mode_cell_ptr)) {
                title_timeout_flag = 0;
                goto enter_worldsnap_play;
            }
#endif
            if (g_engine_game_state.next_state == 3) {
                goto loop_3;
            }
            if (g_engine_game_state.cursor_col != mode_cell_ptr) {
                mode_cell_ptr = g_engine_game_state.cursor_col;
                pak_packet_cells_reset();
            }
            save_slot_cfg_blob_select(g_engine_game_state.sel_pad);
            goto loop_22;

        case ENGINE_STATE_NEW_GAME:
            save_slot_new_game_init(g_engine_game_state.sel_pad, (s32)g_engine_game_state.name_code);
            save_slot_write(g_engine_game_state.sel_pad);
            if (g_engine_game_state.opt_flags.w & 0xC0) {
                goto run_level_select;
            }
            goto loop_22;

        case ENGINE_STATE_ATTRACT_DEMO:
            for (engine_game_count = 0; engine_game_count < 3; engine_game_count++) {
                mode_cell_ptr = engine_game_table[(g_engine_attract_cycle_offset + engine_game_count) % 9];
                g_engine_attract_abort_flag = 0;
                pak_packet_cells_reset();
                poll_mode_progress();
                if (g_engine_attract_abort_flag != 0) {
                    title_timeout_flag = 0;
                    g_engine_attract_cycle_offset += 3;
                    goto loop_3;
                }
            }
            title_timeout_flag = 0;
            g_engine_attract_cycle_offset += 3;
            goto loop_2;

        case ENGINE_STATE_CREDITS:
            credits_screen_run(1);
            g_engine_game_state.next_state = 0;
            goto loop_3;

        case ENGINE_STATE_EXTRAS_MENU:
        case ENGINE_STATE_TEAM_PHOTO:
            inst_rec_table_allocator(g_engine_game_state.next_state == 7);
            g_engine_game_state.next_state = 0;
            goto loop_3;
        }

    loop_22:
        if (mode_cell_ptr == 0) {
            run_attract_hud_loop();
        } else {
            title_sequence_run(mode_cell_ptr);
        }
#ifdef PC_PORT
        if (pc_worldsnap_prepare_boot_jump(&mode_cell_ptr)) {
            title_timeout_flag = 0;
        }
#endif

#ifdef PC_PORT
    enter_worldsnap_play:
#endif
        for (;;) {
            prog = poll_mode_progress();
            if (prog == 2) {
                goto commit_progress;
            }
            if (prog == 3) {
                if (mode_cell_ptr == 0xF) {
                    goto run_credits;
                }
                if (mode_cell_ptr == 0x10) {
                    goto loop_1;
                }
                do_panel = mode_cell_ptr == g_engine_game_state.max_level;
                if (mode_cell_ptr == 0xC) {
                    do_panel &= -(g_engine_game_state.alt_mode_flag != 0);
                }
                if (do_panel) {
                    save_slot_write(g_engine_game_state.cur_pad);
                    iq_shop_screen_run();
                }
                mode_cell_ptr++;
                g_engine_game_state.max_level = (mode_cell_ptr < g_engine_game_state.max_level) ? g_engine_game_state.max_level : mode_cell_ptr;
                pak_packet_cells_reset();
                save_slot_write(g_engine_game_state.cur_pad);
                goto loop_22;
            }
        }
    }
}

/* --- member 1: no_controller_overlay_prepend --- */
typedef struct LayerRec {
    /* 0x00 */ u32 next;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ u32 tile_table;
    /* 0x0c */ union {
        u32 coords;
        s16 inline_tile[2];
    } u0c;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1c */ f32 pos_z;
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ u8 r;
    /* 0x29 */ u8 g;
    /* 0x2a */ u8 b;
    /* 0x2b */ u8 a;
    /* 0x2c */ u8 r2;
    /* 0x2d */ u8 g2;
    /* 0x2e */ u8 b2;
    /* 0x2f */ u8 a2;
    /* 0x30 */ u8 pad_30[0x8];
    /* 0x38 */ s8 shadow_dx;
    /* 0x39 */ s8 shadow_dy;
    /* 0x3a */ u8 alpha;
    /* 0x3b */ u8 pad_3b;
} LayerRec;
struct ModeCfgWidthView { u8 _pad[8]; s16 width; };
struct SithDisplayHeightView { u8 _pad[10]; s16 height; };
struct ModeCfgHeightExtraBView { u8 _pad[64]; u16 height_extra_b; };
struct ModeCfgHeightExtraAView { u8 _pad[62]; u16 height_extra_a; };

/* @rodata_f32 0x3e99999a=kRodata_no_controller_overlay_prepend_0p3_f32 0x3f333333=kRodata_no_controller_overlay_prepend_0p7_f32 0x41200000=kRodata_no_controller_overlay_prepend_10_f32 0x430ccccd=kRodata_no_controller_overlay_prepend_140p8_f32 0x432f3334=kRodata_no_controller_overlay_prepend_175p2_f32 0x43500000=kRodata_no_controller_overlay_prepend_208_f32 0x43600000=kRodata_no_controller_overlay_prepend_224_f32 0x43700000=kRodata_no_controller_overlay_prepend_240_f32 0x437f0000=kRodata_no_controller_overlay_prepend_255_f32 0x43f00000=kRodata_no_controller_overlay_prepend_480_f32 0x44200000=kRodata_no_controller_overlay_prepend_640_f32 0x4f000000=kRodata_no_controller_overlay_prepend_two31_f32,kRodata_no_controller_overlay_prepend_two31_f32_b,kRodata_no_controller_overlay_prepend_two31_f32_c,kRodata_no_controller_overlay_prepend_two31_f32_d */


void no_controller_overlay_prepend(s32 cellPtrWord, f32 alphaFloat) {
    f32 redScaledFloat;
    f32 greenScaledFloat;
    f32 blueScaledFloat;
    f32 alphaScaledFloat;
    f32 cfgAvgFloat;
    f32 pulseModFloat;
    f32 cfgRatioFloat;
    LayerRec *pCtxCell;
    s32 allocCellWord;
    s32 prevCellWord;
    s32 redByte;
    s32 greenByte;
    s32 blueByte;

    if (g_no_controller_flag != 0) {
        if (player_ctx_queue_slot_pp == 0) {
            allocCellWord = heap_alloc(0x3C, 0U);
            mem_zero_dcache(allocCellWord, 0x3C);
            F5_PTR(LayerRec, allocCellWord)->u0c.inline_tile[0] = (s16)tex_desc_load_register((s32) &g_no_controller_tex_name_str, 0, 0x20000000);
            ((LayerRec *)(((u32)allocCellWord)))->tile_table = (void *)(&F5_PTR(LayerRec, allocCellWord)->u0c.inline_tile[0]);
            ((LayerRec *)(((u32)allocCellWord)))->h = 1;
            ((LayerRec *)(((u32)allocCellWord)))->w = 1;
            ((LayerRec *)(((u32)allocCellWord)))->flags = 0x283;
            ((LayerRec *)(((u32)allocCellWord)))->shadow_dx = -4;
            ((LayerRec *)(((u32)allocCellWord)))->shadow_dy = 4;
            ((LayerRec *)(((u32)allocCellWord)))->alpha = 0x40;
            player_ctx_queue_slot_pp = allocCellWord;
        }
        cfgRatioFloat = (f32) ((struct ModeCfgWidthView *)(&canvas_display_mode_cfg_block))->width / 640.0f;
        pCtxCell = (LayerRec *)player_ctx_queue_slot_pp;
        pCtxCell->scale_x = cfgRatioFloat;
        cfgAvgFloat = (f32) (((struct SithDisplayHeightView *)(&canvas_display_mode_cfg_block))->height + ((struct ModeCfgHeightExtraBView *)(&canvas_display_mode_cfg_block))->height_extra_b + ((struct ModeCfgHeightExtraAView *)(&canvas_display_mode_cfg_block))->height_extra_a) / 480.0f;
        pCtxCell->pos_x = (f32) (cfgRatioFloat * 140.8f);
        pCtxCell->scale_y = cfgAvgFloat;
        pCtxCell->pos_y = (f32) (cfgAvgFloat * 175.20001f);
        pulseModFloat = (math_sin(time_accum_f * 10.0f) * 0.3f) + 0.7f;
        redScaledFloat = pulseModFloat * 240.0f;
        redByte = (u32) redScaledFloat;
        greenScaledFloat = pulseModFloat * 224.0f;
        pCtxCell->r = (s8) redByte;
        greenByte = (u32) greenScaledFloat;
        blueScaledFloat = pulseModFloat * 208.0f;
        pCtxCell->g = (s8) greenByte;
        blueByte = (u32) blueScaledFloat;
        alphaScaledFloat = alphaFloat * 255.0f;
        pCtxCell->b = (s8) blueByte;
        pCtxCell->a = (s8) (u32) alphaScaledFloat;
        prevCellWord = (s32)F5_PTR(LayerRec, cellPtrWord)->tile_table;
        F5_PTR(LayerRec, cellPtrWord)->tile_table = (void *)pCtxCell;
        pCtxCell->next = (u32)(LayerRec *)prevCellWord;
    }
}
/* --- member 2: drive_first_nonzero_formatted_entry_idx --- */

int drive_first_nonzero_formatted_entry_idx(void)

{
  int entrySize;
  int entryIdx;
  
  entryIdx = 0;
  while ((entryIdx < 0x11 && (entrySize = drive_formatted_entry_size_lookup(entryIdx), entrySize == 0))) {
    entryIdx = entryIdx + 1;
  }
  return entryIdx;
}

/* --- member 3: drive_formatted_entry_size_lookup --- */

u8 drive_formatted_entry_size_lookup(u32 entryIdx)

{
  u8 storedSize;
  u8 path_buf[64];
  
  drive_ring_active_slot = drive_mount_load(((s32)&g_drive_mount_data_str));
  fmt_snprintf(path_buf, ((s32)&g_level_world_path_fmt_str), entryIdx);
  storedSize = drive_entry_stored_size(drive_ring_active_slot, path_buf);
  drive_mount_release(drive_ring_active_slot);
  return storedSize;
}

/* --- member 4: player_ctx_queue_slot_alloc_init --- */

LayerRec *player_ctx_queue_slot_alloc_init(void) {
    LayerRec *slotRec;

    slotRec = heap_alloc(0x3C, 0);
    mem_zero_dcache(slotRec, 0x3C);
    slotRec->u0c.inline_tile[0] = tex_desc_load_register(&g_no_controller_tex_name_str, 0, 0x20000000);
    F5_PTR_STORE(&slotRec->tile_table, void, (void *)&slotRec->u0c.inline_tile[0]);
    slotRec->h = 1;
    slotRec->w = 1;
    slotRec->flags = 0x283;
    slotRec->shadow_dx = -4;
    slotRec->shadow_dy = 4;
    slotRec->alpha = 0x40;
    return slotRec;
}

/* --- member 5: get_frame_delta_time --- */
/* @rodata_f32 0x3c888889=kRodata_get_frame_delta_time_0p0166667_f32 0x3e2aaaab=kRodata_get_frame_delta_time_0p166667_f32 */


f32 get_frame_delta_time(void) {
    f32 buf[16];
    f32 dt;

    sample_frame_time_ratios(buf);
    dt = buf[1];
    if (dt < 0.016666668f) {
        dt = 0.016666668f;
    } else if (dt > 0.16666667f) {
        dt = 0.16666667f;
    }
    time_accum_f += dt;
    return dt;
}

/* --- member 6: display_mode_latch_ff_screen_cfg_ptr_getter --- */

void *display_mode_latch_ff_screen_cfg_ptr_getter(void)
{
  g_boot_display_mode_override = 0xff;
  return ((u8 *)(&canvas_display_mode_cfg_block));
}
