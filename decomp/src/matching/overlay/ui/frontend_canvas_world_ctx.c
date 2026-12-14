/* MATCHING TIER-1 GROUP TU (4 fns): frontend_canvas_init + world_ctx_level_change_init + scene_teardown_sync + world_ctx_teardown
   union 0x41098020..0x410984e0 (1216 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "types.h"

/* --- member 0 (head): frontend_canvas_init --- */
/* @rodata_f32 0x3ffa0000=kRodata_frontend_canvas_init_1p95312_f32 0x42340000=kRodata_frontend_canvas_init_45_f32 0x428ca000=kRodata_frontend_canvas_init_70p3125_f32 */


extern FrontendCanvasModeEntry mode_table_entry_frontend_canvas_init_table[];
extern ModeGfxCfg canvas_display_mode_cfg_block;
extern ModeGfxCfg mode_gfx_cfg_block;
extern u8 g_sith_mempakExpansionEnabled;
extern s32 drive_ring_active_slot;
extern u32 world_ptr;
extern f32 time_accum_f;
extern f32 frame_dt;
extern u32 player_ctx_queue_slot_pp;
extern u32 ctx_queue_slot_ptr;
extern s32 g_frontend_data_mount_name;
extern s32 g_frontend_txt_res_name;

extern void c_memcpy(void *, void *, s32);
extern void level_load_core_dispatch(ModeGfxCfg *);
extern s32 drive_mount_load(s32 *);
extern void caption_ctx_table_reset(void);
extern void pad_button_states_reset(void);
extern void frontend_init_step_b(void);
extern void color_rgb_bytes_store(s32, s32, s32);
extern void render_state_operand_a_select_from_table(u32);
extern void render_state_operand_b_select_from_table(u32);
extern void rand_seed_set(s32);
extern void mem_zero_dcache();
extern void matrix_identity_init(void *);
extern void dl_append_rect_arg_a_set(s32);
extern void dl_append_rect_arg_b_set(s32);
extern void dl_clear_pass_enable_set(s32);
extern void dl_ushort_table_ptr_set(s32);
extern void *audio_music_ctx_init(void);
extern void overlay_free_chain_seed_init(void);
extern void drive_ring_xfer_request(s32 *);
extern void eeprom_async_task_start(void);

extern LevelChangeWorldCtx main_world_ctx_block;
extern u8 rs3d_lo_mode_desc_table[];
extern s32 mode_cell_ptr;
extern u32 mode_desc_tbl_pp;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern const char g_frontend_level_wrld_fmt[];
extern void *heap_alloc(s32, u32);
extern void sprintf(char *, const char *, s32);
extern ResHdr *res_load_by_name(char *);
extern void *paged_res_ctx_construct(WpCtx *, s32, s32);
extern void scene_descblk_construct(u8);
extern void *inv_menu_ctx_create(void);
extern void gameplay_dyn_task(WpCtx *, u8, u32);
extern void engine_task_kickoff_completion_release(WpCtx *);
extern s32 drive_mount_release();
extern s32 present_barrier_and_frame_record_drain();
extern void fb_display_mode_reinit_cycle();
extern void eeprom_async_task_stop();
extern void audio_music_ctx_shutdown();
extern u32 scene_bundle_arm_p;
extern u32 scene_seal_handle_p;
extern void ctx_record_head_teardown();
extern void tex_atlas_ctx_teardown();
extern void wp_ctx_drive_close_sync();

void frontend_canvas_init(s32 mode_idx, CanvasCtx *canvas) {
    FrontendCanvasModeEntry *ent;

    ent = &mode_table_entry_frontend_canvas_init_table[mode_idx];
    c_memcpy(&mode_gfx_cfg_block, &canvas_display_mode_cfg_block, 0x48);
    canvas_display_mode_cfg_block.texmat_count = 0x800;
    canvas_display_mode_cfg_block.texchan_id = 0x800;
    canvas_display_mode_cfg_block.fill_rec_count2 = 0x20;
    canvas_display_mode_cfg_block.w = ent->w;
    canvas_display_mode_cfg_block.h = ent->h;
    canvas_display_mode_cfg_block.flags_s16 = (s16)ent->height_extra_a;
    canvas_display_mode_cfg_block.h_extra_b = (s16)ent->height_extra_b;
    canvas_display_mode_cfg_block.pal_delta = (s32)ent->pal_delta_kb << 0xA;
    canvas_display_mode_cfg_block.arena_bytes = (s32)ent->arena_kb << 0xA;
    canvas_display_mode_cfg_block.fb_offset = (s32)ent->fb_offset_kb << 0xA;
    canvas_display_mode_cfg_block.mode_flags = ent->mode_flags;
    canvas_display_mode_cfg_block.snd_voices = ent->voice_count;
    canvas_display_mode_cfg_block.snd_music_voices = ent->music_voices;
    canvas_display_mode_cfg_block.snd_sfx_voices = ent->sfx_voices;
    canvas_display_mode_cfg_block.snd_freq = (s32)ent->snd_freq;
    canvas_display_mode_cfg_block.with_coldtbl = ent->with_coldtbl;
    canvas_display_mode_cfg_block.snd_studios = ent->studio_count;
    if (g_sith_mempakExpansionEnabled != 0 || mode_idx == 3 || mode_idx == 8 || mode_idx == 2) {
        canvas_display_mode_cfg_block.flags_s32 |= 0x10000;
    }
    level_load_core_dispatch(&canvas_display_mode_cfg_block);
    drive_ring_active_slot = drive_mount_load(&g_frontend_data_mount_name);
    caption_ctx_table_reset();
    pad_button_states_reset();
    frontend_init_step_b();
    color_rgb_bytes_store(0, 0, 0);
    render_state_operand_a_select_from_table(1U);
    render_state_operand_b_select_from_table(1U);
    rand_seed_set(0xCAFF);
    world_ptr = 0;
    frame_dt = time_accum_f = 0.0f;
    mem_zero_dcache(canvas, 0x84);
    canvas->width = ent->w;
    canvas->height = ent->h;
    canvas->half_width = (s16)(ent->w >> 1);
    canvas->half_height = (s16)(ent->h >> 1);
    canvas->fov = 45.0f;
    canvas->near_z = 1.953125f;
    canvas->far_z = 70.3125f;
    matrix_identity_init(canvas->mtx);
    dl_append_rect_arg_a_set((s32)ent->rect_arg_a);
    dl_append_rect_arg_b_set((s32)ent->rect_arg_b);
    dl_clear_pass_enable_set(*(u16 *)&ent->rect_arg_a != 0);
    dl_ushort_table_ptr_set(0);
    player_ctx_queue_slot_pp = 0;
    ctx_queue_slot_ptr = (u32)(audio_music_ctx_init());
    overlay_free_chain_seed_init();
    drive_ring_xfer_request(&g_frontend_txt_res_name);
    eeprom_async_task_start();
}
/* --- member 1: world_ctx_level_change_init --- */
/* @rodata_f32 0x3f800000=kWorldCtxLevelChange_DefaultTintScale */


void world_ctx_level_change_init(void) {
    char path[64];
    ResHdr *res;

    world_ptr = (u32)(&main_world_ctx_block);
    mode_desc_tbl_pp = (u32)(rs3d_lo_mode_desc_table + (mode_cell_ptr * 0x18));
    mem_zero_dcache(&main_world_ctx_block, 0xE8);
    F5_PTR_SET(wp_ctx_ptr, WpCtx, (WpCtx *)heap_alloc(0x13E8, 0U));
    mem_zero_dcache(F5_PTR_GET(wp_ctx_ptr, WpCtx), 0x13E8);
    sprintf(path, g_frontend_level_wrld_fmt, mode_cell_ptr);
    res = res_load_by_name(path);
    F5_PTR_STORE(&F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr, ResHdr, res);
    F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries = (u32)heap_alloc(res->render_entry_count * 0xC, 0U);
    ((LevelChangeWorldCtx *)world_ptr)->paged_ctx_ptr_s32 = paged_res_ctx_construct(F5_PTR_GET(wp_ctx_ptr, WpCtx), mode_cell_ptr, 0x19000);
    F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_base_r = 0xFF;
    F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_base_g = 0xFF;
    F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_base_b = 0xFF;
    F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale = 1.0f;
    scene_descblk_construct(F5_U32_B3(&mode_cell_ptr));
    F5_PTR(UiWorldSub, ((LevelChangeWorldCtx *)world_ptr)->ui_sub_ptr_u32)->level_change_ready = 1;
    F5_PTR(UiWorldSub, ((LevelChangeWorldCtx *)world_ptr)->ui_sub_ptr_u32)->skip_fade_flag = 1;
    ((LevelChangeWorldCtx *)world_ptr)->res_header_word_u16 = F5_PTR(ResHdr, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->omod_count;
    ((LevelChangeWorldCtx *)world_ptr)->tex_ctx_result_s32 = inv_menu_ctx_create();
    gameplay_dyn_task(F5_PTR_GET(wp_ctx_ptr, WpCtx), F5_U32_B3(&mode_cell_ptr), 3U);
    engine_task_kickoff_completion_release(F5_PTR_GET(wp_ctx_ptr, WpCtx));
}
/* --- member 2: scene_teardown_sync --- */

void scene_teardown_sync(void)

{
  scene_bundle_arm_p = 0;
  scene_seal_handle_p = 0;
  fb_display_mode_reinit_cycle();
  present_barrier_and_frame_record_drain();
  eeprom_async_task_stop();
  audio_music_ctx_shutdown(ctx_queue_slot_ptr);
  drive_mount_release(drive_ring_active_slot);
  c_memcpy((&canvas_display_mode_cfg_block),(&mode_gfx_cfg_block),0x48);
  return;
}

/* --- member 3: world_ctx_teardown --- */

void world_ctx_teardown(void)
{
  wp_ctx_drive_close_sync(wp_ctx_ptr);
  ctx_record_head_teardown(((WorldCtx *)world_ptr)->mesh_mgr);
  tex_atlas_ctx_teardown(((WorldCtx *)world_ptr)->atlas_ctx);
  mem_zero_dcache((void *)world_ptr, sizeof(WorldCtx));
}
