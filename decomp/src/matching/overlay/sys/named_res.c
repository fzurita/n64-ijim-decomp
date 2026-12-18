/* MATCHING TIER-1 GROUP TU (15 fns): scene_boot_march + level_res_handles_load + scene_descblk_construct + level_thng_load + pthg_gate_table_load_walk + world_ctx_teardown_all + object_activation_sweep + scene_state_words_reset + level_ai_tables_load + record_row_cell38_clear_walk + level_sound_tables_load + record_chain_reset_ff + lookup_bitflag_gather_13 + level_sprites_load + canvas_display_mode_setup
   union 0x41000b30..0x41001c60 (4400 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "types.h"
#ifdef PC_PORT
#include "pc_worldsnap.h"
#endif

/* --- member 0 (head): scene_boot_march --- */
/* @rodata_f32 0x3d088889=kSceneBootMarch_InvThirtyFps 0xbf800000=kRodata_scene_boot_march_neg_one_f32 0x3f800000=kRodata_scene_boot_march_one_f32 0x4e6e6b28=kRodata_scene_boot_march_1e09_f32 */


extern u8 g_sith_mempakExpansionEnabled;
extern u8 g_boot_display_mode_override;
extern ModeGfxCfg canvas_display_mode_cfg_block;
extern u8 g_drive_data_mount_name;
extern u8 g_txt_game_res_name;
extern u32 g_sithRender_pTexCtx;
extern u32 world_ptr;
extern Rs3dLoWorldStruct main_world_ctx_block;
extern f32 time_accum_f;
extern u8 g_audio_ctx_active_flag;
extern u32 scene_mode_progress_latch;
extern u8 sithCamera_bCutsceneCamActive;
extern u32 player_ctx_queue_slot_pp;
extern f32 mode_adv_timer_f;
extern F5_PTR_CELL(F5_PTR_CELL(u8)) cur_actor_ptr;
extern f32 frame_dt;
extern f32 g_mode_progress_poll_timer;
extern f32 scene_entry_timer_f;
extern s32 wp_ctx_ptr;
extern u32 mode_desc_tbl_pp;
extern s32 sithTime_curFrame;
extern u8 sithPuppet_animMatrixFrameSeq;
extern u8 sithPlayerControls_bActorClaimed;
extern u8 sithCog_cutsceneSkipCountdown;
extern u8 sithCamera_bCutsceneDisabled;
extern u8 sithCamera_bLetterboxActive;
extern f32 progress_gate_f;
extern f32 screen_fade_rate_f;
extern f32 screen_fade_level;
extern f32 rectsup_gate_f;
extern f32 screen_fade_pos_f;
extern f32 scene_boot_elapsed_seconds;

extern void canvas_display_mode_setup(s32 mode_idx, s32 dim_idx, u8 flag);
extern void level_load_core_dispatch(void *);
extern void drive_mount_load(void *);
extern void caption_ctx_table_reset(void);
extern void pad_button_states_reset(void);
extern void drive_ring_xfer_request(void *);
extern void overlay_free_chain_seed_init(void);
extern void *tex_ctx_construct(u32);
extern void color_rgb_bytes_store(s32, s32, s32);
extern void render_state_operand_a_select_from_table(u32);
extern void render_state_operand_b_select_from_table(u32);
extern void mem_zero_dcache();
extern void rand_seed_set(s32);
extern void scene_state_words_reset();
extern void sithSoundMixer_Startup(void);
extern void sithPlayer_Initialize(void);
extern void delayed_timer_queue_init(void);
extern void sithTime_Reset(void);
extern void sithCamera_Startup(void);
extern void clear_level_reset_gate_byte_and_latch_cog_pointer(void);
extern void sithAI_Open(void);
extern void sithAnimate_FreeAllAnims(void);
extern void sithCollision_Startup(void);
extern void sithVoice_Startup(void);
extern void sithPlayerControls_resetTargetAndSurfaceState(void);
extern void alloc_zero_candidate_buffer_2entries(void);
extern void sithExplosion_ResetExpandFade(void);
extern void clear_swim_bubble_stream_gate_byte(void);
extern void *record_clone_from_static(s32);
extern Rs3dLoWorldParamsCtx *wrld_params_ctx_construct(s32, u8);
extern s32 record_table16_alloc_init(void);
extern void *particle_lut_build(void);
extern s32 sithSurface_allocOverrideTable(void);
extern s32 sithWorld_allocRenderTrailStateIfEnabled(s32);
extern void sithAIAwareness_Open(void);
extern void level_sound_tables_load();
extern void scene_descblk_construct(u8 omodKindByte);
extern void level_sprites_load();
extern s32 record_row_cell38_clear_walk();
extern void level_thng_load();
extern void pthg_gate_table_load_walk();
extern void level_res_handles_load();
extern void record_chain_reset_ff();
extern void level_ai_tables_load();
extern void sithPlayer_PlacePlayers(void);
extern void gameplay_dyn_task(s32, u8, u32);
extern s32 sized_ctx_construct(s32);
extern void *audio_music_ctx_init(void);
extern void *paged_file_cache_construct(s32);
extern void *entry_record_construct(s32, s32);
extern void *lighting_entry_pool_init(s32);
extern void *inv_menu_ctx_create(void);
extern s32 mesh_ctx_construct(s32);
extern u32 *sithThing_AllocSwapEntryTable(s32);
extern u16 *load_level_cog_link_tables(s32);
extern s32 sithTemplate_LoadMasterFile(s32);
extern s32 screen_tint_state_alloc(void);
extern void *hud_ctx_create(void);
extern s32 level_shadow_ctx_build(s32);
extern void *scene_record_pool_build(s32);
extern void *sticky_lock_ctx_construct(void);
extern void *weapon_muzzle_disc_build(void);
extern s32 particle_pool_construct(void);
extern s32 pickup_desc_construct(s32);
extern void *stream_track_table_build(void);
extern void object_activation_sweep();
extern void sithPlayer_SetLocalPlayer(s32);
extern void sithCamera_ResetAllCameras(void);
extern void sithWhip_Startup(void);
extern void sithPlayerActions_resetTimerGlobals(void);
extern void sithInventory_InitInventory(u8 *);
extern void send_level_reset_messages_to_cogs(void);
extern void sithSoundMixer_Resume(void);
extern void rig_record_spawn_from_src(u8 *);
extern void engine_task_kickoff_completion_release(Rs3dLoWorldParamsCtx *);

extern s32 fmt_snprintf();
extern void * res_load_by_name();
extern s32 puppet_track_record_ptr_by_key();
extern s32 g_sith_puppet_strafe_right_anim;
extern s32 sithPuppet_pWalkAnim;
extern u32 sithPuppet_pClimbUpAnim;
extern s32 level_res_handles_ptr_value;
extern s32 sithPuppet_pJogAnim;
extern s32 sithPuppet_pStrafeLeftAnim;
extern s32 sithPuppet_pWalkBackLeftAnim;
extern s32 sithPuppet_pWalkBackRightAnim;
extern s32 sithPuppet_pRunAnim;
extern s32 g_level_pupp_path_fmt;
extern s32 g_level_ptry_path_fmt;
extern s32 g_level_psub_path_fmt;
extern s32 g_level_ktrk_path_fmt;
extern s32 g_level_kmap_path_fmt;
extern void *omod_ctx_construct(WpCtx *, s32);
extern void *heap_alloc(u32, u16);
extern f32 rs3d_forward_then_store_trio(Rs3dLoDescItem *, f32 *, f32 *);
extern char g_level_thng_path_fmt;
extern char g_level_path_res_fmt;
extern char g_level_kthg_path_fmt;
extern s32 sprintf(void *, void *, ...);
extern void rs3d_forward_then_zero_trio(void *, void *);
extern void heap_free(void *);
extern char g_level_pthg_path_fmt;
extern char g_level_vthg_path_fmt;
extern void aux88_link_record_init();
extern void drive_mount_release();
extern void lookup_bitflag_gather_13();
extern void drive_ring_close_post();
extern void audio_music_ctx_shutdown();
extern void ctx_record_head_teardown();
extern void mesh_ctx_drive_handle_close();
extern void tex_atlas_ctx_teardown();
extern void rom_cache_ctx_drive_close();
extern void wp_ctx_drive_close_sync();
extern void sithWorld_closeLevelArchive();
extern s32 drive_ring_active_slot;
extern void sithThing_EnterSector(void *, void *, s32, s32);
extern void sithThing_Initialize(void *);
extern void sithPlayerControls_AddAutoAimTarget(void *);
extern void sithThing_InitializeWorldThings(void);
extern u8 ctrl_state_active_latch_b;
extern u8 g_sithPlayerControls_bPullingObject;
extern u8 sithPuppet_bPlayerLeapForward;
extern f32 sithCamera_focusFadeAlpha;
extern s32 g_sithPlayerControls_climbProbeState;
extern s32 g_level_aicl_path_fmt;
extern s32 g_level_aimf_path_fmt;
extern s32 g_level_sndc_path_fmt;
extern s32 g_level_snde_path_fmt;
extern u8 *sithInventory_GetSlotEntry();
extern u8 g_hud_slot_item_gather_ids[];
extern u8 g_hud_slot_present_flags[];
extern s32 g_level_sprt_path_fmt;
extern Rs3dLoModeDesc rs3d_lo_mode_desc_table[];
extern Rs3dLoDimPair rs3d_lo_dim_pair_entries[];
extern f32 g_sithRender_fadeStartDistScale;
extern f32 g_sithRender_fadeEndDistScale;
extern EngineGameState g_engine_game_state;
extern u8 g_gfx_lowres_mode_flag;

void scene_boot_march(s32 levelIdxWord, u8 displayModeByte, u8 texFlagByte) {
    u8 display_mode;
    Rs3dLoWorldParamsHdr *hdr;
    Rs3dLoWorldParamsCtx *wp;

    display_mode = (g_sith_mempakExpansionEnabled != 0) ? 5 : 0;
    if (g_boot_display_mode_override != 0xFF) {
        display_mode = g_boot_display_mode_override;
    }
    canvas_display_mode_setup(displayModeByte, display_mode, texFlagByte);
    level_load_core_dispatch(&canvas_display_mode_cfg_block);
    drive_mount_load(&g_drive_data_mount_name);
    caption_ctx_table_reset();
    pad_button_states_reset();
    drive_ring_xfer_request(&g_txt_game_res_name);
    overlay_free_chain_seed_init();
    g_sithRender_pTexCtx = (texFlagByte != 0) ? tex_ctx_construct(0) : 0;
    color_rgb_bytes_store(0, 0, 0);
    render_state_operand_a_select_from_table(1);
    render_state_operand_b_select_from_table(1);
    world_ptr = (u32)(&main_world_ctx_block);
    mem_zero_dcache(&main_world_ctx_block, 0xE8);
    time_accum_f = 0.0f;
    g_audio_ctx_active_flag = 0;
    scene_mode_progress_latch = 0;
    sithCamera_bCutsceneCamActive = 0;
    F5_PTR_SET(cur_actor_ptr, F5_PTR_CELL(u8), 0);
    player_ctx_queue_slot_pp = 0;
    mode_adv_timer_f = 0.0f;
    frame_dt = 0.033333335f;
    g_mode_progress_poll_timer = -1.0f;
    scene_entry_timer_f = -1.0f;
    rand_seed_set(0xCAFFEE);
    scene_state_words_reset();
    sithSoundMixer_Startup();
    sithPlayer_Initialize();
    delayed_timer_queue_init();
    sithTime_Reset();
    sithCamera_Startup();
    clear_level_reset_gate_byte_and_latch_cog_pointer();
    sithAI_Open();
    sithAnimate_FreeAllAnims();
    sithCollision_Startup();
    sithVoice_Startup();
    sithPlayerControls_resetTargetAndSurfaceState();
    alloc_zero_candidate_buffer_2entries();
    sithExplosion_ResetExpandFade();
    clear_swim_bubble_stream_gate_byte();
    ((Rs3dLoWorldStruct *)world_ptr)->color_ramp = record_clone_from_static(displayModeByte);
    wp = wrld_params_ctx_construct(levelIdxWord, displayModeByte);
    {
        Rs3dLoWorldStruct *w = (Rs3dLoWorldStruct *)world_ptr;
        Rs3dLoWorldBuf0 *p0 = F5_PTR(Rs3dLoWorldBuf0, wp->verts);
        Rs3dLoWorldBuf0 *p1 = F5_PTR(Rs3dLoWorldBuf0, wp->portals);
        Rs3dLoWorldBuf0 *p2 = F5_PTR(Rs3dLoWorldBuf0, wp->surfaces);
        Rs3dLoWorldBuf0 *p3 = F5_PTR(Rs3dLoWorldBuf0, wp->world_buf0_ptr);
        hdr = F5_PTR(Rs3dLoWorldParamsHdr, wp->hdr);
        w->world_buf0_ptr.p = (u32)p0;
        w->world_buf1_ptr.p = (u32)p1;
        w->world_buf2_ptr.p = (u32)p2;
        w->world_buf3_ptr.p = (u32)p3;
        w->record_count = hdr->surface_count;
        w->cell_count = hdr->sector_count;
        w->wrld_count_a = hdr->wrld_count_10;
        w->wrld_count_b = hdr->wrld_count_12;
        w->wrld_count_c = hdr->wrld_count_1a;
        w->thing_count = hdr->thing_count;
        w->wrld_count_d = hdr->wrld_count_20;
        w->sprite_count = hdr->sprite_count;
        w->wrld_count_e = hdr->wrld_count_22;
        w->thing_scan_start = hdr->thing_scan_start;
        w->wrld_count_h = hdr->wrld_count_38;
        w->mesh_idx_count = hdr->model_count;
        w->aiclass_count = hdr->ai_class_count;
        w->head_attach_count = hdr->head_attach_count;
        w->sndclass_count = hdr->sound_class_count;
        w->wrld_count_f = hdr->wrld_count_2a;
        w->wrld_count_g = hdr->wrld_count_2e;
    }
    ((Rs3dLoWorldStruct *)world_ptr)->table16_recs = record_table16_alloc_init();
    ((Rs3dLoWorldStruct *)world_ptr)->particle_lut = particle_lut_build();
    ((Rs3dLoWorldStruct *)world_ptr)->alloc_and_zero_thing_slot_table_block_40c_sw = sithSurface_allocOverrideTable();
    ((Rs3dLoWorldStruct *)world_ptr)->alloc_world_dc_block124_when_mode_is_15_swor = sithWorld_allocRenderTrailStateIfEnabled(displayModeByte);
    sithAIAwareness_Open();
    level_sound_tables_load(displayModeByte);
    scene_descblk_construct(displayModeByte);
    level_sprites_load(displayModeByte);
    record_row_cell38_clear_walk();
    level_thng_load(displayModeByte);
    pthg_gate_table_load_walk(displayModeByte);
    level_res_handles_load(displayModeByte);
    record_chain_reset_ff();
    level_ai_tables_load(displayModeByte);
    sithPlayer_PlacePlayers();
    gameplay_dyn_task(wp_ctx_ptr, displayModeByte, 3);
    ((Rs3dLoWorldStruct *)world_ptr)->sized_ctx = sized_ctx_construct(0x4000);
    ((Rs3dLoWorldStruct *)world_ptr)->audio_ctx = audio_music_ctx_init();
    ((Rs3dLoWorldStruct *)world_ptr)->paged_cache = paged_file_cache_construct((*(u16 *)&((ModeTableEntry *)mode_desc_tbl_pp)->cache_construct_u8));
    ((Rs3dLoWorldStruct *)world_ptr)->entry_record_ctx = entry_record_construct(displayModeByte, levelIdxWord);
    ((Rs3dLoWorldStruct *)world_ptr)->lighting_pool = lighting_entry_pool_init(8);
    ((Rs3dLoWorldStruct *)world_ptr)->inv_menu_ctx = inv_menu_ctx_create();
    ((Rs3dLoWorldStruct *)world_ptr)->mesh_ctx = mesh_ctx_construct(0x6000);
    ((Rs3dLoWorldStruct *)world_ptr)->swap_entry_table = sithThing_AllocSwapEntryTable(0x20);
    ((Rs3dLoWorldStruct *)world_ptr)->cog_nodes = load_level_cog_link_tables(displayModeByte);
    ((Rs3dLoWorldStruct *)world_ptr)->template_master = sithTemplate_LoadMasterFile(displayModeByte);
    ((Rs3dLoWorldStruct *)world_ptr)->screen_tint_state = screen_tint_state_alloc();
    ((Rs3dLoWorldStruct *)world_ptr)->hud_ctx = hud_ctx_create();
    ((Rs3dLoWorldStruct *)world_ptr)->level_shadow_ctx = level_shadow_ctx_build(displayModeByte);
    ((Rs3dLoWorldStruct *)world_ptr)->scene_record_pool = scene_record_pool_build(displayModeByte);
    ((Rs3dLoWorldStruct *)world_ptr)->sticky_lock_ctx = sticky_lock_ctx_construct();
    ((Rs3dLoWorldStruct *)world_ptr)->weapon_muzzle_disc = weapon_muzzle_disc_build();
    ((Rs3dLoWorldStruct *)world_ptr)->particle_pool = particle_pool_construct();
    ((Rs3dLoWorldStruct *)world_ptr)->pickup_desc = pickup_desc_construct(displayModeByte);
    ((Rs3dLoWorldStruct *)world_ptr)->stream_track_table = stream_track_table_build();
    object_activation_sweep(displayModeByte);
    sithPlayer_SetLocalPlayer(0);
    sithCamera_ResetAllCameras();
    sithWhip_Startup();
    sithPlayerActions_resetTimerGlobals();
    sithInventory_InitInventory(F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(u8)), u8));
    sithTime_curFrame = 0;
    sithPuppet_animMatrixFrameSeq = 0xCD;
    sithPlayerControls_bActorClaimed = 0;
    sithCog_cutsceneSkipCountdown = 3;
    sithCamera_bCutsceneDisabled = 0;
    sithCamera_bLetterboxActive = 0;
    progress_gate_f = 0.0f;
    screen_fade_rate_f = 0.0f;
    screen_fade_level = 0.0f;
    rectsup_gate_f = 0.0f;
    screen_fade_pos_f = 1.0f;
    scene_boot_elapsed_seconds = 1e9f;
#ifdef PC_PORT
    if (!pc_worldsnap_on_level_boot()) {
        send_level_reset_messages_to_cogs();
        sithSoundMixer_Resume();
        sithTime_Reset();
    } else {
        sithSoundMixer_Resume();
    }
#else
    send_level_reset_messages_to_cogs();
    sithSoundMixer_Resume();
    sithTime_Reset();
#endif
    rig_record_spawn_from_src(F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(u8)), u8) + 0x70);
    engine_task_kickoff_completion_release(wp);
}
/* --- member 1: level_res_handles_load --- */

void level_res_handles_load(u32 name_arg)
{
  u32 res_handle;
  u8 path_buf[64];

  fmt_snprintf(path_buf, &g_level_pupp_path_fmt, name_arg);
  res_handle = (u32)res_load_by_name(path_buf);
  ((WorldCtx *)world_ptr)->sub23_recs = res_handle;
  fmt_snprintf(path_buf, &g_level_ptry_path_fmt, name_arg);
  res_handle = (u32)res_load_by_name(path_buf);
  ((WorldCtx *)world_ptr)->ptry_entries = res_handle;
  fmt_snprintf(path_buf, &g_level_psub_path_fmt, name_arg);
  res_handle = (u32)res_load_by_name(path_buf);
  ((WorldCtx *)world_ptr)->psub_table = res_handle;
  fmt_snprintf(path_buf, &g_level_ktrk_path_fmt, name_arg);
  res_handle = (u32)res_load_by_name(path_buf);
  ((WorldCtx *)world_ptr)->puppet_tracks = res_handle;
  fmt_snprintf(path_buf, &g_level_kmap_path_fmt, name_arg);
  res_handle = (u32)res_load_by_name(path_buf);
  ((WorldCtx *)world_ptr)->kmap_indices = res_handle;
  sithPuppet_pWalkAnim = puppet_track_record_ptr_by_key(0x360);
  sithPuppet_pJogAnim = puppet_track_record_ptr_by_key(0x392);
  sithPuppet_pRunAnim = puppet_track_record_ptr_by_key(0x31e);
  sithPuppet_pWalkBackLeftAnim = puppet_track_record_ptr_by_key(0x38f);
  sithPuppet_pWalkBackRightAnim = puppet_track_record_ptr_by_key(0x390);
  sithPuppet_pStrafeLeftAnim = puppet_track_record_ptr_by_key(0x359);
  g_sith_puppet_strafe_right_anim = puppet_track_record_ptr_by_key(0x35a);
  sithPuppet_pClimbUpAnim = puppet_track_record_ptr_by_key(0x362);
  level_res_handles_ptr_value = puppet_track_record_ptr_by_key(0x330);
  return;
}

/* --- member 2: scene_descblk_construct --- */
/* @rodata_f32 0x3b800000=kRodata_scene_descblk_construct_0p00390625_f32 0x3db40000=kRodata_scene_descblk_construct_0p0878906_f32 */


void scene_descblk_construct(u8 omodKindByte) {
    Rs3dLoOmodCtx *ctx;
    ResHdr *_res;
    WorldCtx *_w;
    u16 count;
    u32 i;
    f32 vec1[16];
    f32 vec2[16];

    ctx = omod_ctx_construct((F5_PTR_LOAD((&wp_ctx_ptr), WpCtx)), omodKindByte);
    _res = F5_PTR(ResHdr, (F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->wp08ca0_or_res_count_ptr);
    _w = (WorldCtx *)world_ptr;
    count = _res->omod_count;
    _w->mesh_mgr = (u32)ctx;
    ctx->items = (u32)heap_alloc(count * 0x30, 0);
    for (i = 0; i < count; i++) {
        Rs3dLoSubRec *rec = (Rs3dLoSubRec *)(F5_PTR(u8, ctx->blob) + F5_PTR(u16, ctx->indices)[i] + 0x22);
        vec1[0] = (f32)rec->pos_x * 0.00390625f;
        vec1[1] = (f32)rec->pos_y * 0.00390625f;
        vec1[2] = (f32)rec->pos_z * 0.00390625f;
        vec2[0] = (f32)rec->rot_x * 0.087890625f;
        vec2[1] = (f32)rec->rot_y * 0.087890625f;
        vec2[2] = (f32)rec->rot_z * 0.087890625f;
        rs3d_forward_then_store_trio(&F5_PTR(Rs3dLoDescItem, ctx->items)[i], vec2, vec1);
    }
}
/* --- member 3: level_thng_load --- */
/* @rodata_f32 0x3d4ccccd=kRodata_level_thng_load_0p05_f32 0x3c23d70a=kRodata_level_thng_load_0p01_f32 */


void level_thng_load(s32 levelIndexWord) {
    char buf[0x40];
    u32 i;
    SithThing *rec;
    u16 *tbl;

    sprintf(buf, &g_level_thng_path_fmt, levelIndexWord);
    ((WorldCtx *)world_ptr)->things = (u32)res_load_by_name(buf);
    sprintf(buf, &g_level_path_res_fmt, levelIndexWord);
    ((WorldCtx *)world_ptr)->path_recs = (s32)res_load_by_name(buf);
    rec = F5_PTR(Rs3dLoThngRecReal, ((WorldCtx *)world_ptr)->things);
    for (i = 0; i < ((Rs3dLoWpHdr *)(F5_PTR_LOAD(&((F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->wp08ca0_or_res_count_ptr), ResHdr)))->thing_count; i++, rec++) {
        rs3d_forward_then_zero_trio(((u8 *)&rec->orient), ((u8 *)&rec->orient));
        rec->message_ex_u8 = 0;
        rec->treasureId = 0;
        rec->cogLinkIdx = -1;
        rec->pSelf = rec;
    }
    sprintf(buf, &g_level_kthg_path_fmt, levelIndexWord);
    tbl = res_load_by_name(buf);
    for (i = 0; i < ((Rs3dLoWpHdr *)(F5_PTR_LOAD(&((F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->wp08ca0_or_res_count_ptr), ResHdr)))->kthg_count; i++) {
        F5_PTR(Rs3dLoThngRecReal, ((WorldCtx *)world_ptr)->things)[tbl[i]].kthg_idx = i + 1;
    }
    for (i = 0; i < 0xA; i++) {
        F5_PTR(Rs3dLoThngRecReal, ((WorldCtx *)world_ptr)->things)[((Rs3dLoWpHdr *)(F5_PTR_LOAD(&((F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->wp08ca0_or_res_count_ptr), ResHdr)))->key_thing_indices[i]].key_thing_idx = i + 1;
    }
    if (levelIndexWord == 0xA) {
        F5_PTR(Rs3dLoThngRecReal, ((WorldCtx *)world_ptr)->things)[456].pos_y -= 0.05f;
        F5_PTR(Rs3dLoThngRecReal, ((WorldCtx *)world_ptr)->things)[456].pos_z += 0.01f;
    }
    heap_free(tbl);
}
/* --- member 4: pthg_gate_table_load_walk --- */


void pthg_gate_table_load_walk(s32 displayModeByte)
{
  char buf[0x40];
  u32 i;
  sprintf(buf, &g_level_pthg_path_fmt, displayModeByte);
  ((WorldCtx *)world_ptr)->gate_table = (u32)res_load_by_name(buf);
  if (F5_PTR(u8, ((WorldCtx *)world_ptr)->gate_table) != 0)
  {
    WorldCellEntry *rec;
    rec = F5_PTR(WorldCellEntry, ((WorldCtx *)world_ptr)->cells);
    for (i = 0; i < ((WorldCtx *)world_ptr)->cell_count; i++)
    {
      u16 val = rec->packed;
      u32 cnt = val >> 10;
      u32 idx = val & 0x3FF;
      u32 j;
      for (j = 0; j < cnt; j++)
      {
        sDrawRef *entry = &((Rs3dLoGateHdr *) (F5_PTR(u8, ((WorldCtx *)world_ptr)->gate_table) + ((idx + j) * 0x3C)))->entries[0];
        aux88_link_record_init(entry, 0, rec);
        entry->flags |= 0x80;
      }

      rec++;
    }

  }
  sprintf(buf, &g_level_vthg_path_fmt, displayModeByte);
  ((WorldCtx *)world_ptr)->vthg_table = (u32)res_load_by_name(buf);
}

/* --- member 5: world_ctx_teardown_all --- */

void world_ctx_teardown_all(void)
{
  lookup_bitflag_gather_13();
  audio_music_ctx_shutdown(((WorldCtx *)world_ptr)->queue_ctx);
  wp_ctx_drive_close_sync(wp_ctx_ptr);
  ctx_record_head_teardown(((WorldCtx *)world_ptr)->mesh_mgr);
  mesh_ctx_drive_handle_close(((WorldCtx *)world_ptr)->mesh_ctx);
  drive_ring_close_post(((WorldCtx *)world_ptr)->tile_ctx);
  sithWorld_closeLevelArchive(((WorldCtx *)world_ptr)->cache_mgr);
  tex_atlas_ctx_teardown(((WorldCtx *)world_ptr)->atlas_ctx);
  rom_cache_ctx_drive_close(F5_PTR(WpCtx, wp_ctx_ptr)->rom_cache);
  drive_mount_release(drive_ring_active_slot);
  mem_zero_dcache((void *)world_ptr, sizeof(WorldCtx));
}

/* --- member 6: object_activation_sweep --- */


void object_activation_sweep(void) {
    u32 i;
    SithThing *obj = F5_PTR(void, ((WorldCtx *)world_ptr)->things);

    for (i = 0; i < ((WorldCtx *)world_ptr)->thing_count; i++, obj++) {
        if (obj->type != 0) {
            void *sub = F5_PTR(void, ((WorldCtx *)world_ptr)->cells) + (((u32)obj->inSector.sectorIndex) << 6);
            aux88_link_record_init(&obj->aux88U.aux88b, obj, sub);
            sithThing_EnterSector(obj, sub, 1, 1);
            sithThing_Initialize(obj);
            sithPlayerControls_AddAutoAimTarget(obj);
        }
    }
    sithThing_InitializeWorldThings();
}

/* --- member 7: scene_state_words_reset --- */
/* @rodata_f32 0x3f800000=kSceneStateReset_FocusFadeAlpha */

void scene_state_words_reset(void)

{
  g_sithPlayerControls_climbProbeState = 0;
  sithPuppet_bPlayerLeapForward = 0;
  g_sithPlayerControls_bPullingObject = 0;
  ctrl_state_active_latch_b = 0;
  sithCamera_focusFadeAlpha = 1.0f;
  return;
}

/* --- member 8: level_ai_tables_load --- */

void level_ai_tables_load(u32 arg_name_arg_1)
{
  u32 res_ptr;
  u8 name_buf[64];

  fmt_snprintf(name_buf, &g_level_aicl_path_fmt, arg_name_arg_1);
  res_ptr = (u32)res_load_by_name(name_buf);
  ((WorldCtx *)world_ptr)->subd30_recs = res_ptr;
  fmt_snprintf(name_buf, &g_level_aimf_path_fmt, arg_name_arg_1);
  res_ptr = (u32)res_load_by_name(name_buf);
  ((WorldCtx *)world_ptr)->flags_s32 = res_ptr;
}

/* --- member 9: record_row_cell38_clear_walk --- */

s32 record_row_cell38_clear_walk(void) {
    u16 rowCountWord;
    u16 rowCountOrCond;
    u32 rowIdx;
    SithSectorRec *pRowCur;

    rowCountOrCond = ((WorldCtx *)world_ptr)->cell_count;
    rowIdx = 0;
    pRowCur = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->cells, SithSectorRec);
    if (rowCountOrCond != 0) {
        rowCountWord = rowCountOrCond;
        do {
            pRowCur->pFirstThingInSector = 0;
            rowIdx += 1;
            rowCountOrCond = rowIdx < rowCountWord;
            pRowCur++;
        } while (rowCountOrCond != 0);
    }
    return (s32)rowCountOrCond;
}

/* --- member 10: level_sound_tables_load --- */

void level_sound_tables_load(u32 arg_name_arg_1)
{
  u32 res_ptr;
  u8 name_buf[64];

  fmt_snprintf(name_buf, &g_level_sndc_path_fmt, arg_name_arg_1);
  res_ptr = (u32)res_load_by_name(name_buf);
  ((WorldCtx *)world_ptr)->sub11c_recs = res_ptr;
  fmt_snprintf(name_buf, &g_level_snde_path_fmt, arg_name_arg_1);
  res_ptr = (u32)res_load_by_name(name_buf);
  ((WorldCtx *)world_ptr)->sound_entries = res_ptr;
}

/* --- member 11: record_chain_reset_ff --- */

void record_chain_reset_ff(void)
{
  WorldRec8 *record_cursor;
  u32 record_index;

  record_index = 0;
  record_cursor = F5_PTR(WorldRec8, ((WorldCtx *)world_ptr)->head_base);
  if (((WorldCtx *)world_ptr)->count_u16 != 0) {
    do {
      record_cursor->stamp_byte = 0xff;
      record_index++;
      record_cursor++;
    } while (record_index < ((WorldCtx *)world_ptr)->count_u16);
  }
}

/* --- member 12: lookup_bitflag_gather_13 --- */

void lookup_bitflag_gather_13(void)
{
  u8 *entry;
  s32 idx;

  idx = 0;
  do {
    HudCtx *hud = F5_PTR(HudCtx, ((WorldCtx *)world_ptr)->tex_rec_sub);
    HudMsgSlot *slots = F5_PTR(HudMsgSlot, hud->msg_slots);
    entry = sithInventory_GetSlotEntry((s32)slots[g_hud_slot_item_gather_ids[idx]].slot_id);
#ifdef PC_PORT
    g_hud_slot_present_flags[idx] = ((entry ? entry : F5_PTR(u8, 0x80000000u))[2] >> 3) & 1; /* [pc_port H14/T255] NULL slot entry -> phys0 alias (retail lbu 2(0)) */
#else
    g_hud_slot_present_flags[idx] = (entry[2] >> 3) & 1;
#endif
    idx++;
  } while (idx < 0xd);
}

/* --- member 13: level_sprites_load --- */

void level_sprites_load(u32 arg_name_arg_1)
{
  u8 path_buf[64];

  fmt_snprintf(path_buf, &g_level_sprt_path_fmt, arg_name_arg_1);
  ((WorldCtx *)world_ptr)->rec1c_base = (u32)res_load_by_name(path_buf);
}

/* --- member 14: canvas_display_mode_setup --- */
/* @rodata_f32 0x3f99999a=kRodata_canvas_display_mode_setup_1p2_f32 */


void canvas_display_mode_setup(s32 mode_idx, s32 dim_idx, u8 flag) {
    mode_desc_tbl_pp = (u32)&rs3d_lo_mode_desc_table[mode_idx];
    canvas_display_mode_cfg_block.mode_flags = 0x1000;
    canvas_display_mode_cfg_block.snd_voices = 0x10;
    canvas_display_mode_cfg_block.snd_music_voices = 0xA;
    canvas_display_mode_cfg_block.snd_sfx_voices = 0xA;
    g_sithRender_fadeStartDistScale = *(f32 *)&((ModeTableEntry *)mode_desc_tbl_pp)->w;
    g_sithRender_fadeEndDistScale = *(f32 *)&((ModeTableEntry *)mode_desc_tbl_pp)->w * 1.2f;
    canvas_display_mode_cfg_block.fb_offset = 0x6000;
    canvas_display_mode_cfg_block.w = rs3d_lo_dim_pair_entries[dim_idx].w;
    canvas_display_mode_cfg_block.h = rs3d_lo_dim_pair_entries[dim_idx].h;
    if (mode_idx == 0xC && g_engine_game_state.alt_mode_flag == 0) {
        canvas_display_mode_cfg_block.w = 0xE0;
        canvas_display_mode_cfg_block.snd_voices = 6;
        canvas_display_mode_cfg_block.snd_music_voices = 0;
        canvas_display_mode_cfg_block.snd_sfx_voices = 6;
        canvas_display_mode_cfg_block.fb_offset = 0x2000;
    }
    if (((s16)canvas_display_mode_cfg_block.h) >= 0xF1) {
        g_gfx_lowres_mode_flag = 0;
        canvas_display_mode_cfg_block.mode_flags |= 0x140;
    } else {
        g_gfx_lowres_mode_flag = 1;
        canvas_display_mode_cfg_block.mode_flags |= 0x14;
    }
    canvas_display_mode_cfg_block.flags_s16 = (((u32)canvas_display_mode_cfg_block.mode_flags) & 0x40) ? 0x10 : 8;
    canvas_display_mode_cfg_block.h_extra_b = (((u32)canvas_display_mode_cfg_block.mode_flags) & 0x40) ? 0x10 : 8;
    canvas_display_mode_cfg_block.pal_delta = (g_engine_game_state.alt_mode_flag != 0 ? *(u16 *)&((ModeTableEntry *)mode_desc_tbl_pp)->exp_pool_kb : ((ModeTableEntry *)mode_desc_tbl_pp)->base_pool_kb) << 10;
    canvas_display_mode_cfg_block.arena_bytes = ((ModeTableEntry *)mode_desc_tbl_pp)->count_u16 << 10;
    canvas_display_mode_cfg_block.fill_rec_count2 = ((ModeTableEntry *)mode_desc_tbl_pp)->dl_pool_kb;
    if (flag == 0) {
        canvas_display_mode_cfg_block.fill_rec_count2 += 3;
        canvas_display_mode_cfg_block.pal_delta -= 0x3800;
    }
    if (g_engine_game_state.alt_mode_flag != 0) {
        canvas_display_mode_cfg_block.fb_offset = 0x20000;
        canvas_display_mode_cfg_block.flags_s32 = 0x20000;
        canvas_display_mode_cfg_block.arena_bytes += 0x180000;
        ((ModeTableEntry *)mode_desc_tbl_pp)->tex_atlas_kb = 0x1C0;
        canvas_display_mode_cfg_block.snd_voices = 0x1C;
        canvas_display_mode_cfg_block.snd_music_voices = 0x12;
        canvas_display_mode_cfg_block.snd_sfx_voices = 0xA;
        canvas_display_mode_cfg_block.snd_studios = 0xA0;
        canvas_display_mode_cfg_block.fill_rec_count2 = 0xC8;
    } else {
        canvas_display_mode_cfg_block.mode_flags |= 0x1000;
    }
}