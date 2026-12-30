/* MATCHING TIER-1 GROUP TU (12 fns): present_lucasarts_logo + attract_nintendo_logo_render + attract_gear_logo_update + backdrop_tex_loader + attract_factor_letters_update + attract_lucasarts_letters_update + blend_layer_pair_composite + attract_backdrop_flares_update + attract_logo_particles_init + attract_logo_particles_update + logo_tex_name_special_flags_apply + factor5_preload_worker
   union 0x410a1860..0x410a5248 (14824 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_shared_types.h"
#include "f5_ovl_ui_types.h"
#include "types.h"

typedef enum F5GearLogoPart {
    F5_GEAR_PART_PLATTE  = 0,
    F5_GEAR_PART_RAD_G   = 1,
    F5_GEAR_PART_REF     = 2,
    F5_GEAR_PART_RAD_1   = 3,
    F5_GEAR_PART_RAD_2   = 4,
    F5_GEAR_PART_RAD_3   = 5,
    F5_GEAR_PART_SPEICHE = 6,
    F5_GEAR_PART_RAD_4   = 7,
    F5_GEAR_PART_ARM     = 8,
    F5_GEAR_PART_GREIF   = 9
} F5GearLogoPart;

typedef enum F5GearSpreadParity {
    F5_GEAR_SPREAD_EVEN_RIGHT = 0,
    F5_GEAR_SPREAD_ODD_LEFT   = 1
} F5GearSpreadParity;

typedef enum F5LogoLetterPart {
    F5_LETTER_PART_F    = 0,
    F5_LETTER_PART_A    = 1,
    F5_LETTER_PART_C    = 2,
    F5_LETTER_PART_T    = 3,
    F5_LETTER_PART_O    = 4,
    F5_LETTER_PART_GLOW = 5,
    F5_LETTER_PART_R    = 6
} F5LogoLetterPart;

/* --- member 0 (head): present_lucasarts_logo --- */


extern void *player_ctx_queue_slot_alloc_init(s32);
extern f32 get_frame_delta_time(void);
extern void heap_free(void *);
extern s32 pad_records_pump(void);
extern s32 engine_task_alloc_thunk(s32, s32, s32, void *, const char *);
extern void engine_task_start(s32);
extern void engine_task_destroy(s32);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8);
extern void dl_segment_begin(s32 *);
extern void dc0_retry_wait(void);
extern void frame_counter_reset(void);
extern void dl_clear_pass_enable_set(s32);
extern void logo_float_table_fill(f32 *, f32);
extern f32 vec3_normalize(void *);
extern void attract_state_word_set_a(u32);
extern void attract_state_word_set_b(u32);
extern f32 __cosf(f32);
extern f32 math_sin(f32);
extern s32 sprintf(char *, const char *, ...);
extern void *res_load_by_name(const char *);
extern void pad_edge_filter_per_channel(void);
extern s32 input_pressed_buttons(s32);
extern void eeprom_logo_seen_flag_set(s32);
extern F5_RET_ABI(u8, s32) logo_exit_flag_read(s32);
extern void walk_hmt_member_records(const char *, s32, s32, void *);
extern void *rs3d_name_hash_lookup(const char *);
extern void handle_refcount_release_free(s32);
extern void audio_seq_preload(void *, s32);
extern void audio_seq_play(void *, s32, s32);
extern void *texture_loader_main(const char *, s32, s32, s32);
extern void frontend_canvas_init(s32, s32 *);
extern void scene_teardown_sync(s32 *);
extern void attract_nintendo_logo_render();
extern s32 attract_gear_logo_update(F5_PTR_CELL(HobSubmeshEntry) *head_ptr, s32 nameTableWord, s32 callerBIndexWord, GearSlot *pGearSlots, f32 scaleFloat);
extern void backdrop_tex_loader();
extern s32 attract_lucasarts_letters_update();
extern void blend_layer_pair_composite(void *pOwnerObj, void *pLayerA, void *pLayerB, f32 alphaFloat);
extern void attract_backdrop_flares_update();
extern void attract_logo_particles_init();
extern void attract_logo_particles_update();
static inline void logo_tex_name_special_flags_apply(HmtEntry *texNameRecPtrWord);
static inline void factor5_preload_worker(void);
extern void *grid_node_constructor(const char *, const char *, s32, s32, s32, s32, s32, void *);
extern void width_fold_helper_caller(s32, u8);
extern void *particle_table_zero_init(s32);
extern s32 g_attract_f5_logo_ambient_light;
extern s32 g_attract_f5_ambient_light_ptr;
extern s32 g_attract_f5_logo_dir_light_vec;
extern s32 g_attract_gear_logo_ambient_light;
extern s32 g_attract_gear_ambient_light_ptr;
extern f32 frame_dt;
extern f32 time_accum_f;
extern EngineGameState g_engine_game_state;
extern u32 player_ctx_queue_slot_pp;
extern s32 texel_rewind_cur;
extern u32 ctx_queue_slot_ptr;
extern s32 g_attract_logo_fade_master;
extern s32 g_attract_present_iter_counter;
extern f32 g_attract_osc_ch1_vel;
extern f32 osc_ch1_pos_bdc;
extern f32 g_attract_osc_ch2_rate;
extern f32 g_attract_osc_ch2_pos;
extern f32 g_attract_logo_spread_x;
extern f32 g_attract_logo_drop_y;
extern f32 g_attract_logo_spread_rate;
extern f32 g_attract_logo_drop_vel;
extern s32 g_attract_particle_table_handle;
extern s32 g_attract_wheel_burn_res;
extern s32 g_attract_texel_rewind_save;
extern s32 g_attract_backdrop_flare_grid;
extern s32 w5_factor5_asset_global_a;
extern s32 w5_factor5_asset_global_b;
extern s32 g_attract_f5_logo_tex;
extern void no_controller_overlay_prepend(s32 *, f32);

extern f32 math_ease_in_out_quad(f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_scaled_call(void *, f32);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void rot_matrix_angle_fill_b(void *, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void math_scalar_util_3(void *, void *, void *);
extern void math_scalar_util_4();
extern HobSubmeshEntry *hob_submesh_name_lookup(s32, const char *, F5_PTR_CELL(Rs3dTransformTreeNodeExt) *);
extern void attract_factor_letters_update(F5_PTR_CELL(HobSubmeshEntry) *head_ptr, s32 arg1, f32 arg2, f32 arg3);
extern f32 g_attract_gear_rim_light_dir[3];
extern f32 g_attract_gear_key_light_dir[3];
extern s32 hob_submesh_caller_a_ptr_value;
extern void matrix_scale_init(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern s32 twelve_slot_table_slot_alloc(s32, s32, f32, void *);
extern u32 twelve_slot_table_find_by_id();
extern f32 g_attract_f5_logo_ambient_light_pos[];
extern s32 hob_submesh_caller_b_ptr_value;
extern f32 g_attract_gear_logo_ambient_light_pos[];
extern s32 g_attract_spark_part_idx;
extern f32 hob_submesh_caller_c_float_table[];
extern f32 hob_submesh_caller_c_float_table_first[];
extern s32 get_string_length(const void *arg0);
extern void mem_zero_dcache(void *ptr, s32 len);
extern s32 part_entry_append_load_textures(s32 arg0, PartDesc *desc);
extern s32 g_attract_spark_primary_rgba_ramp;
extern s32 g_attract_spark_gold_rgba_ramp;
extern s32 g_attract_spark_ember_rgba_ramp;
extern s32 g_attract_gear_smoke_rgba_ramp;
extern s32 g_attract_gear_smoke_size_ramp;
extern s32 logo_sound_handle_a;
extern s32 logo_sound_handle_b;
extern s32 logo_sound_handle_c;
extern s32 string_compare_strlen_bound();
extern void sincos_rotate_buffer_apply(void *, f32);

void present_lucasarts_logo(void)
{
  s32 audioChanIdArrA[16];
  s32 audioChanIdArrB[16];
  s32 audioChanIdArrC[16];
  SithVec3Padded lightDirVec;
  s32 backdropTexArgArr[16];
  s32 gearTexHandleArr[16];
  CanvasCtx canvasCtx;
  char gearTexNameBuf[0x40];
  s32 skipRequested;
  s32 preloadStarted;
  s32 canSkipFlag;
  s32 musicStarted;
  s32 f5ModelHandle;
  s32 ninTexHandle;
  f32 factorFadeAlpha;
  f32 f5TransitionT;
  s32 i;
  s32 lartsModelHandle;
  s32 gearLogoModelHandle;
  s32 glowStateActive;
  s32 preloadTaskHandle;
  s32 inGlowWindow;
  canSkipFlag = logo_exit_flag_read(0);
  frontend_canvas_init(5, ((s32 *)&canvasCtx.draw_list_head));
  lightDirVec.x = 0.0f;
  lightDirVec.y = 0.0f;
  canvasCtx.near_z = 1.3671875f;
  canvasCtx.far_z = 78.125f;
  lightDirVec.z = 1.0f;
  logo_float_table_fill(&lightDirVec.x, 0.35f);
  g_attract_particle_table_handle = particle_table_zero_init(0x12C);
  attract_logo_particles_init(g_attract_particle_table_handle);
  for (i = 0; i < 5; i++)
  {
    audioChanIdArrA[i] = -1;
  }
  for (i = 0; i < 6; i++)
  {
    audioChanIdArrC[i] = -1;
  }

  walk_hmt_member_records("vrml/gearlogo/gearlogo", 1, 0x802000, logo_tex_name_special_flags_apply);
  gearLogoModelHandle = rs3d_name_hash_lookup("gearlogo");
  backdrop_tex_loader(backdropTexArgArr);
  g_attract_wheel_burn_res = res_load_by_name("backdrop/wheel_burn");
  walk_hmt_member_records("vrml/f5/f5", 1, 0x800000, logo_tex_name_special_flags_apply);
  f5ModelHandle = rs3d_name_hash_lookup("f5");
  heap_free(((u32)g_attract_wheel_burn_res));
  walk_hmt_member_records("vrml/larts/larts", 1, 0x500000, (void *) 0);
  lartsModelHandle = rs3d_name_hash_lookup("larts");
  g_attract_backdrop_flare_grid = grid_node_constructor("backdrop/f_body", "backdrop/f_alpha", 0x04000000, 0x80, 0x80, 0x20, 0x20, 0);
  {
    s32 v = g_engine_game_state.pad_ready_flag;
    if (v != 0)
    {
      player_ctx_queue_slot_pp = player_ctx_queue_slot_alloc_init(v);
    }
  }
  g_attract_texel_rewind_save = texel_rewind_cur;
  ninTexHandle = texture_loader_main("nin", 0x40, 0x40, 0);
  for (i = 0; i < 5; i++)
  {
    sprintf(gearTexNameBuf, "n64_gear_%02ld", i);
    gearTexHandleArr[i] = texture_loader_main(gearTexNameBuf, 0x40, 0x20, 0);
  }

  w5_factor5_asset_global_a = 0;
  g_attract_f5_logo_tex = 0;
  w5_factor5_asset_global_b = 0;
  vec3_normalize(&g_attract_f5_logo_dir_light_vec);
  audio_seq_preload((void *)ctx_queue_slot_ptr, 1);
  audio_seq_preload((void *)ctx_queue_slot_ptr, 0);
  glowStateActive = 0;
  skipRequested = 0;
  preloadStarted = 0;
  musicStarted = 0;
  g_attract_logo_fade_master = 0xFF;
  {
    f32 z = 0.0f;
    g_attract_logo_drop_vel = z;
    g_attract_logo_spread_rate = z;
    g_attract_logo_drop_y = z;
    g_attract_logo_spread_x = z;
    g_attract_osc_ch2_pos = z;
    g_attract_osc_ch2_rate = z;
  }
  audioChanIdArrB[0] = -1;
  g_attract_present_iter_counter = 0;
  g_attract_osc_ch1_vel = 1.0f;
  time_accum_f = -4.0f;
  osc_ch1_pos_bdc = -11.0f;
  preloadTaskHandle = engine_task_alloc_thunk(4, 0x800, 1, factor5_preload_worker, "GRL");
  do
  {
    g_attract_present_iter_counter += 1;
    lightDirVec.x = math_sin(time_accum_f * 0.7f) * 0.3f;
    lightDirVec.y = __cosf(time_accum_f * 0.7f) * 0.3f;
    lightDirVec.z = 1.0f;
    logo_float_table_fill(&lightDirVec.x, 0.35f);
    inGlowWindow = ((time_accum_f > 9.3f) && (time_accum_f < 13.4f)) ? (1) : (0);
    if (inGlowWindow && (glowStateActive == 0))
    {
      attract_state_word_set_a(1);
      glowStateActive = 1;
    }
    if ((inGlowWindow == 0) && (glowStateActive != 0))
    {
      attract_state_word_set_b(1);
      glowStateActive = 0;
    }
    if ((time_accum_f > 10.0f) && (preloadStarted == 0))
    {
      engine_task_start(preloadTaskHandle);
      preloadStarted = 1;
    }
    frame_dt = get_frame_delta_time();
    pad_records_pump();
    pad_edge_filter_per_channel();
    if ((musicStarted == 0) && (time_accum_f > (-3.85f)))
    {
      audio_seq_play((void *)ctx_queue_slot_ptr, 0, 0x46);
      audio_seq_play((void *)ctx_queue_slot_ptr, 1, 0x46);
      musicStarted = 1;
    }
    if (((input_pressed_buttons(0) & (A_BUTTON | START_BUTTON)) && (canSkipFlag != 0)) && (time_accum_f > (-0.7f)))
    {
      skipRequested = 1;
    }
    {
      f32 r = (time_accum_f - 20.1f) * 3.0f;
      f5TransitionT = (r < 0.0f) ? (0.0f) : ((r > 1.0f) ? (1.0f) : (r));
    }
    {
      f32 r2 = 2.0f * (time_accum_f - 20.5f);
      factorFadeAlpha = (r2 < 0.0f) ? (0.0f) : ((r2 > 1.0f) ? (1.0f) : (r2));
    }
    width_fold_helper_caller(g_attract_particle_table_handle, (u8)g_attract_logo_fade_master);
    dc0_retry_wait();
    ring_cursor_zeroer();
    canvasCtx.draw_list_head = 0;
    canvasCtx.layer_rec_ptr = 0;
    canvasCtx.layer_head = 0;
    dl_clear_pass_enable_set(1);
    if (factorFadeAlpha > 0.0f)
    {
      blend_layer_pair_composite(((s32 *)&canvasCtx.draw_list_head), ((u32)w5_factor5_asset_global_b), ((u32)g_attract_f5_logo_tex), factorFadeAlpha);
    }
    attract_nintendo_logo_render(((s32 *)&canvasCtx.draw_list_head), ninTexHandle, gearTexHandleArr);
    dl_segment_begin(((s32 *)&canvasCtx.draw_list_head));
    frame_counter_reset();
    canvasCtx.draw_list_head = 0;
    canvasCtx.layer_rec_ptr = 0;
    canvasCtx.layer_head = 0;
    dl_clear_pass_enable_set(0);
    attract_logo_particles_update(((s32 *)&canvasCtx.draw_list_head), audioChanIdArrB, audioChanIdArrA, audioChanIdArrC);
    dl_segment_begin(((s32 *)&canvasCtx.draw_list_head));
    frame_counter_reset();
    canvasCtx.draw_list_head = 0;
    canvasCtx.layer_rec_ptr = 0;
    canvasCtx.layer_head = 0;
    g_attract_gear_ambient_light_ptr = (time_accum_f < 15.0f) ? (0) : ((s32) (&g_attract_gear_logo_ambient_light));
    g_attract_f5_ambient_light_ptr = (time_accum_f < 15.0f) ? (0) : ((s32) (&g_attract_f5_logo_ambient_light));
    attract_backdrop_flares_update(((s32 *)&canvasCtx.draw_list_head), g_attract_backdrop_flare_grid, w5_factor5_asset_global_a);
    if ((time_accum_f > 24.0f) || (skipRequested != 0))
    {
      g_attract_logo_fade_master = (s32) (((f32) g_attract_logo_fade_master) - (frame_dt * 150.0f));
    }
    if (g_attract_logo_fade_master < 0)
    {
      g_attract_logo_fade_master = 0;
    }
    if ((lartsModelHandle != 0) && (attract_lucasarts_letters_update(((s32 *)&canvasCtx.draw_list_head), lartsModelHandle) != 0))
    {
      handle_refcount_release_free(lartsModelHandle);
      lartsModelHandle = 0;
    }
    if ((gearLogoModelHandle != 0) && (attract_gear_logo_update(((s32 *)&canvasCtx.draw_list_head), gearLogoModelHandle, f5ModelHandle, backdropTexArgArr, 1.0f - f5TransitionT) != 0))
    {
      handle_refcount_release_free(gearLogoModelHandle);
      gearLogoModelHandle = 0;
    }
    no_controller_overlay_prepend(((s32 *)&canvasCtx.draw_list_head), ((f32) g_attract_logo_fade_master) / 255.0f);
    dl_segment_begin(((s32 *)&canvasCtx.draw_list_head));
    dl_frame_seal();
    frame_post_seal_gc(0xFF);
  }
  while (g_attract_logo_fade_master != 0);
  engine_task_destroy(preloadTaskHandle);
  scene_teardown_sync(((s32 *)&canvasCtx.draw_list_head));
  eeprom_logo_seen_flag_set(0);
}
/* --- member 11: factor5_preload_worker --- */

static inline void factor5_preload_worker(void) {
    texel_rewind_cur = g_attract_texel_rewind_save;
    w5_factor5_asset_global_a = grid_node_constructor("backdrop/f2_body", "backdrop/f2_alpha", 0x04000000, 0x100, 0x100, 0x20, 0x20, 0);
    w5_factor5_asset_global_b = texture_loader_main("factor", 0x80, 0x20, 1);
    g_attract_f5_logo_tex = texture_loader_main("f5", 0x40, 0x20, 0);
    F5_IDLE_FOREVER();
}

/* --- member 1: attract_nintendo_logo_render --- */


void attract_nintendo_logo_render(CaptionCtx *pTexList, TextPageObj *pTexItemSrc, F5_PTR_CELL(TextPageObj) *ppTexItemTable) {
    if (time_accum_f < 3.5f) {
        f32 brightnessScale;
        f32 c;
        f32 crossfadeAlpha;
        f32 outroAlpha;
        f32 outroT;
        f32 scale;
        f32 scale2;
        LayerRec *layer2;
        LayerRec *layer3;

        brightnessScale = (time_accum_f - (-4.0f)) * 2.5f;
        if (brightnessScale < 0.0f) {
            c = 0.0f;
        } else if (1.0f < brightnessScale) {
            c = 1.0f;
        } else {
            c = brightnessScale;
        }
        brightnessScale = math_ease_in_out_quad(c);

        layer3 = F5_PTR(SithLogoOrientBasis, F5_PTR_IDX_LOAD(ppTexItemTable, (g_attract_present_iter_counter >> 1) % 5, TextPageObj)->layer);
        layer2 = F5_PTR(SithLogoOrientBasis, pTexItemSrc->layer);

        layer3->scale_x = 0.48999998f;
        layer2->scale_x = 0.48999998f;
        layer3->scale_y = 0.65f;
        scale = layer2->scale_x * -128.0f;
        layer2->scale_y = 0.65f;
        layer3->pos_x = scale;
        scale2 = layer2->scale_y * -128.0f - 20.0f;

        crossfadeAlpha = (time_accum_f - (-2.5f)) * 0.7f;
        layer2->pos_x = scale;
        layer3->pos_y = scale2;
        layer2->pos_y = scale2;

        if (crossfadeAlpha < 0.0f) {
            crossfadeAlpha = 0.0f;
        } else if (1.0f < crossfadeAlpha) {
            crossfadeAlpha = 1.0f;
        }
        crossfadeAlpha = 1.0f - crossfadeAlpha;

        outroAlpha = (time_accum_f - 3.0f) * 7.5f;
        if (outroAlpha < 0.0f) {
            outroT = 0.0f;
        } else if (1.0f < outroAlpha) {
            outroT = 1.0f;
        } else {
            outroT = outroAlpha;
        }
        outroAlpha = 1.0f - outroT;

        layer2->flags |= (crossfadeAlpha < 1.0f) ? 0x8800003 : 0x2400003;
        layer3->flags |= (0.0f < crossfadeAlpha) ? 0x9000003 : 0x8400003;

        layer2->r = (u32)((f32)g_attract_logo_fade_master * brightnessScale);
        layer2->g = (u32)((f32)g_attract_logo_fade_master * brightnessScale);
        layer2->b = (u32)((f32)g_attract_logo_fade_master * brightnessScale);
        layer2->a = (u32)(crossfadeAlpha * 255.0f);

        layer3->r = (u32)((f32)g_attract_logo_fade_master * brightnessScale);
        layer3->g = (u32)((f32)g_attract_logo_fade_master * brightnessScale);
        layer3->b = (u32)((f32)g_attract_logo_fade_master * brightnessScale);
        layer3->a = (u32)(((1.0f - crossfadeAlpha) * outroAlpha) * 255.0f);

        if (crossfadeAlpha < 1.0f) {
            void *tmp = F5_PTR(void, pTexList->pool_u.node_head);
            pTexList->pool_u.node_head = (u32)layer3;
            layer3->next = (u32)tmp;
        }
        if (0.0f < crossfadeAlpha) {
            void *tmp = F5_PTR(void, pTexList->pool_u.node_head);
            pTexList->pool_u.node_head = (u32)layer2;
            layer2->next = (u32)tmp;
        }
    }
}

/* --- member 2: attract_gear_logo_update --- */


s32 attract_gear_logo_update(F5_PTR_CELL(HobSubmeshEntry) *head_ptr, s32 nameTableWord, s32 callerBIndexWord, GearSlot *pGearSlots, f32 scaleFloat) {
    AttractGearFlagArray flags = { { 1, 1, 0, 0, 0, 0, 1, 0, 0, 1 } };
    
    AttractGearPartNames names = { { (u32)"platte", (u32)"rad_g", (u32)"ref", (u32)"rad_1", (u32)"rad_2", (u32)"rad_3", (u32)"speiche", (u32)"rad_4", (u32)"arm", (u32)"greif" } };
    
    f32 t[3];
    
    f32 mat_a[16];
    f32 mat_b[16];
    F5_PTR_CELL(Rs3dTransformTreeNodeExt) piv;
    HobSubmeshEntry *entry;
    void *mat;
    RenderNode *node;
    void *tmp_ptr;
    RenderNode *attr;
    f32 ease;
    f32 u;
    s32 i;

    if (time_accum_f > 19.0f) {
        g_attract_logo_spread_x -= g_attract_logo_spread_rate;
        g_attract_logo_drop_y += g_attract_logo_drop_vel;
        if (time_accum_f > 19.7f) {
            g_attract_logo_spread_rate += frame_dt * 0.5f;
            g_attract_logo_drop_vel -= frame_dt * 3.1f;
        }
    }

    if (time_accum_f > 13.0f) {
        f32 dt = time_accum_f - 13.0f;
        ease = (dt > 2.0f) ? 2.0f : dt;
        ease = math_ease_in_out_quad(ease * 0.5f);
        g_attract_osc_ch1_vel += frame_dt * 1.5f;
        attract_factor_letters_update(head_ptr, callerBIndexWord, ease, scaleFloat);
    } else {
        ease = 0.0f;
    }

    if (-g_attract_logo_drop_y > 10.0f) {
        return 1;
    }

    rot_matrix_angle_fill_b(mat_a, ease * 180.0f);
    osc_ch1_pos_bdc += g_attract_osc_ch1_vel * frame_dt;
    if (ease == 0.0f) {
        if (osc_ch1_pos_bdc > 0.0f) {
            osc_ch1_pos_bdc = 0.0f;
        }
        if (osc_ch1_pos_bdc > -1.05f) {
            g_attract_osc_ch1_vel -= frame_dt * 0.5f;
            if (g_attract_osc_ch1_vel < 0.0f) {
                g_attract_osc_ch1_vel = 0.0f;
            }
        }
    }

    {
        f32 v = (time_accum_f * 0.25f > 1.0f) ? 1.0f : (time_accum_f * 0.25f);
        u = (v < 0.0f) ? 0.0f : ((v > 1.0f) ? 1.0f : v);
    }

    t[0] = (u - 0.0f) * 1.6f;
    t[1] = (u - 0.55f) * 2.23f;
    t[2] = (u - 0.15f) * 1.35f;
    for (i = 0; i < 3; i++) {
        t[i] = (t[i] < 0.0f) ? 0.0f : ((t[i] > 1.0f) ? 1.0f : t[i]);
    }

    vec3_add_inplace(mat_a, 0.0f, 0.0f, 3.3f);
    sincos_rotate_buffer_scaled(mat_a, math_ease_in_out_quad(1.0f - t[1]) * ((math_ease_in_out_quad(1.0f - t[0]) * 25.0f) + -95.0f));
    vec3_add_inplace(mat_a, 0.0f, 0.0f, -3.3f);
    rot_matrix_angle_scaled_call(mat_a, math_ease_in_out_quad(1.0f - t[2]) * -40.0f);
    vec3_add_inplace(mat_a, math_ease_in_out_quad(1.0f - t[0]), 0.4f - ((1.0f - t[0]) * 2.8f), t[0] * 14.0f);

    if (ease == 0.0f) {
        f32 ang = u * 5.0f * 100.0f;
        g_attract_gear_key_light_dir[0] = 1.0f;
        g_attract_gear_key_light_dir[1] = 0.0f;
        g_attract_gear_key_light_dir[2] = 0.0f;
        rot_matrix_angle_fill(mat_b, ang);
        math_scalar_util_4(mat_b, g_attract_gear_key_light_dir, g_attract_gear_key_light_dir);
        g_attract_gear_key_light_dir[2] = 0.8f;
        vec3_normalize(g_attract_gear_key_light_dir);

        g_attract_gear_rim_light_dir[0] = 1.0f;
        g_attract_gear_rim_light_dir[1] = 0.0f;
        g_attract_gear_rim_light_dir[2] = 0.0f;
        rot_matrix_angle_fill(mat_b, ang + 180.0f);
        math_scalar_util_4(mat_b, g_attract_gear_rim_light_dir, g_attract_gear_rim_light_dir);
        g_attract_gear_rim_light_dir[2] = 0.1f;
        vec3_normalize(g_attract_gear_rim_light_dir);
    }

    for (i = 9; i >= 0; i--) {
        if (ease != 1.0f || flags.a[i] != 0) {
            HobSubmeshEntry *prev;
            tmp_ptr = &piv;
            entry = hob_submesh_name_lookup(nameTableWord, F5_PTR(const char, names.a[i]), (F5_PTR_CELL(Rs3dTransformTreeNodeExt) *)tmp_ptr);
            mat = (void *)(F5_PTR_LOAD(&entry->mat, GridNodeMtxLink))->mtx.m;
            node = F5_PTR_LOAD(F5_PTR_LOAD(&(F5_PTR_LOAD(&entry->desc, MeshSubDesc))->nodes, F5_PTR_CELL(RenderNode)), RenderNode);
            attr = F5_PTR(RenderNode, node->inst_sub);

            node->draw_enable = (u32)(&hob_submesh_caller_a_ptr_value);
            cast_walk_rec_init_triple(mat, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.x, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.y, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.z);
            switch (i) {
            case F5_GEAR_PART_RAD_G:
                rot_matrix_angle_scaled_call(mat, osc_ch1_pos_bdc * 15.0f);
                break;
            case F5_GEAR_PART_REF:
                attr->dl_cmd |= 0x60000;
                rot_matrix_angle_scaled_call(mat, osc_ch1_pos_bdc * -18.0f);
                (F5_PTR_LOAD(&entry->desc, MeshSubDesc))->slot4 = (u32)(&F5_PTR(GridNode, pGearSlots[0].obj)->mtx_list_node);
                break;
            case F5_GEAR_PART_RAD_1:
                rot_matrix_angle_scaled_call(mat, osc_ch1_pos_bdc * -30.0f);
                (F5_PTR_LOAD(&entry->desc, MeshSubDesc))->slot4 = (u32)(&F5_PTR(GridNode, pGearSlots[1].obj)->mtx_list_node);
                break;
            case F5_GEAR_PART_RAD_2:
                rot_matrix_angle_scaled_call(mat, osc_ch1_pos_bdc * 30.0f);
                (F5_PTR_LOAD(&entry->desc, MeshSubDesc))->slot4 = (u32)(&F5_PTR(GridNode, pGearSlots[2].obj)->mtx_list_node);
                break;
            case F5_GEAR_PART_RAD_3:
                rot_matrix_angle_scaled_call(mat, osc_ch1_pos_bdc * -46.875f);
                (F5_PTR_LOAD(&entry->desc, MeshSubDesc))->slot4 = (u32)(&F5_PTR(GridNode, pGearSlots[3].obj)->mtx_list_node);
                break;
            case F5_GEAR_PART_SPEICHE:
                rot_matrix_angle_scaled_call(mat, osc_ch1_pos_bdc * 75.0f);
                (F5_PTR_LOAD(&entry->desc, MeshSubDesc))->slot4 = (u32)(&F5_PTR(GridNode, pGearSlots[4].obj)->mtx_list_node);
                break;
            case F5_GEAR_PART_RAD_4:
                rot_matrix_angle_scaled_call(mat, osc_ch1_pos_bdc * 20.0f);
                (F5_PTR_LOAD(&entry->desc, MeshSubDesc))->slot4 = (u32)(&F5_PTR(GridNode, pGearSlots[6].obj)->mtx_list_node);
                break;
            case F5_GEAR_PART_ARM:
                if (ease == 0.0f) {
                    rot_matrix_angle_scaled_call(mat, (osc_ch1_pos_bdc * -10.0f) + 140.0f);
                } else {
                    rot_matrix_angle_scaled_call(mat, 140.0f);
                }
                break;
            }
            vec3_add_inplace(mat, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.x, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.y, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.z);

            if (g_attract_osc_ch2_rate >= 127.5f) {
                f32 amp = (g_attract_osc_ch2_rate - 127.5f) / 127.5f;
                f32 fi = (f32)i;
                f32 dx = amp * math_sin((time_accum_f * 46.0f) + fi) * 0.01f;
                f32 dy = amp * __cosf((time_accum_f * 59.0f) - fi) * 0.01f;
                f32 dz = amp * __cosf((time_accum_f * 39.0f) - (fi * 1.5f)) * 0.01f;
                vec3_add_inplace(mat, dx, dy, dz);
                vec3_add_inplace(mat, 0.0f, -g_attract_logo_drop_y, 0.0f);
                switch (i & 1) {
                case F5_GEAR_SPREAD_EVEN_RIGHT:
                    vec3_add_inplace(mat, g_attract_logo_spread_x * ((fi * 0.1f) + 0.2f), 0.0f, 0.0f);
                    break;
                case F5_GEAR_SPREAD_ODD_LEFT:
                    vec3_add_inplace(mat, -g_attract_logo_spread_x * ((fi * 0.1f) + 0.2f), 0.0f, 0.0f);
                    break;
                }
            }

            math_scalar_util_3(mat_a, mat, mat);
            node->flags = 1;
            node->color.r = (u8)g_attract_logo_fade_master;
            node->color.g = (u8)g_attract_logo_fade_master;
            node->color.b = (u8)g_attract_logo_fade_master;
            node->color.a = 0xFF;
            prev = F5_PTR_LOAD(head_ptr, HobSubmeshEntry);
            F5_PTR_STORE(head_ptr, HobSubmeshEntry, entry);
            entry->next = (u32)(prev);
        }
    }

    entry = hob_submesh_name_lookup(nameTableWord, "rad_arm", &piv);
    mat = (void *)(F5_PTR_LOAD(&entry->mat, GridNodeMtxLink))->mtx.m;

    cast_walk_rec_init_triple(mat, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.x, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.y, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.z);
    rot_matrix_angle_scaled_call(mat, osc_ch1_pos_bdc * -20.0f);
    vec3_add_inplace(mat, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.x, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.y, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.z);

    {
        RenderNode *n2;
        attr = (F5_PTR_LOAD(F5_PTR_LOAD(&(F5_PTR_LOAD(&entry->desc, MeshSubDesc))->nodes, F5_PTR_CELL(RenderNode)), RenderNode))->inst_sub;
        attr->dl_cmd |= 8;
        tmp_ptr = F5_PTR_LOAD(F5_PTR_LOAD(&(F5_PTR_LOAD(&entry->desc, MeshSubDesc))->nodes, F5_PTR_CELL(RenderNode)), RenderNode);
        n2 = (RenderNode *)tmp_ptr;
        n2->draw_enable = (u32)(&hob_submesh_caller_a_ptr_value);
        n2->flags |= 1;
        n2->color.r = (u8)g_attract_logo_fade_master;
        n2->color.g = (u8)g_attract_logo_fade_master;
        n2->color.b = (u8)g_attract_logo_fade_master;
        n2->color.a = 0xFF;
    }
    (F5_PTR_LOAD(&entry->desc, MeshSubDesc))->flag0_view.slot0 = (u32)(&F5_PTR(GridNode, pGearSlots[5].obj)->mtx_list_node);

    for (i = 0; i < 7; i++) {
        F5_PTR(GridNode, pGearSlots[i].obj)->render_node.color.r = (u8)(((u32)g_attract_logo_fade_master * 5) >> 3);
        F5_PTR(GridNode, pGearSlots[i].obj)->render_node.color.g = (u8)(((u32)g_attract_logo_fade_master * 5) >> 3);
        F5_PTR(GridNode, pGearSlots[i].obj)->render_node.color.b = (u8)(((u32)g_attract_logo_fade_master * 5) >> 3);
    }

    return 0;
}
/* --- member 3: backdrop_tex_loader --- */


void backdrop_tex_loader(AttractBackdropTable *pBackdrop) {
    void *p;

    F5_PTR_STORE(&pBackdrop->t0, void, texture_loader_main("i_big", 0x40, 0x40, 0U));
    F5_PTR_STORE(&pBackdrop->g0, void, grid_node_constructor(0, 0, 0, 0x100, 0x100, 0x40, 0x40, F5_PTR(TextPageObj, pBackdrop->t0)->tile_table));
    F5_PTR(GridNode, pBackdrop->g0)->render_node.color.r = 0xA0;
    F5_PTR(GridNode, pBackdrop->g0)->render_node.color.g = 0xA0;
    F5_PTR(GridNode, pBackdrop->g0)->render_node.color.b = 0xA0;
    p = F5_PTR(GridNode, pBackdrop->g0)->mtx_link.mtx.m;
    matrix_scale_init(p, 1.225f, 1.225f, 1.0f);
    vec3_add_inplace(p, 0.375f, 0.1f, 0.1f);

    F5_PTR_STORE(&pBackdrop->t1, void, texture_loader_main("i_upleft", 0x30, 0x40, 0U));
    F5_PTR_STORE(&pBackdrop->g1, void, grid_node_constructor(0, 0, 0, 0x60, 0x40, 0x30, 0x40, F5_PTR(TextPageObj, pBackdrop->t1)->tile_table));
    p = F5_PTR(GridNode, pBackdrop->g1)->mtx_link.mtx.m;
    matrix_scale_init(p, 0.95f, 0.95f, 1.0f);
    vec3_add_inplace(p, -1.0669999f, -1.63f, -0.3f);

    F5_PTR_STORE(&pBackdrop->t2, void, texture_loader_main("i_body", 0x30, 0x40, 0U));
    F5_PTR_STORE(&pBackdrop->g2, void, grid_node_constructor(0, 0, 0, 0x60, 0x80, 0x30, 0x40, F5_PTR(TextPageObj, pBackdrop->t2)->tile_table));
    p = F5_PTR(GridNode, pBackdrop->g2)->mtx_link.mtx.m;
    matrix_scale_init(p, 0.9f, 1.21f, 1.0f);
    vec3_add_inplace(p, 0.38f, -0.14f, -0.3f);

    F5_PTR_STORE(&pBackdrop->t3, void, texture_loader_main("i_feet", 0x28, 0x28, 0U));
    F5_PTR_STORE(&pBackdrop->g3, void, grid_node_constructor(0, 0, 0, 0x50, 0x50, 0x28, 0x28, F5_PTR(TextPageObj, pBackdrop->t3)->tile_table));
    p = F5_PTR(GridNode, pBackdrop->g3)->mtx_link.mtx.m;
    matrix_scale_init(p, 0.7f, 0.7f, 1.0f);
    vec3_add_inplace(p, 0.49899998f, 1.72f, -0.3f);

    F5_PTR_STORE(&pBackdrop->t4, void, texture_loader_main("i_upright", 0x30, 0x30, 0U));
    F5_PTR_STORE(&pBackdrop->g4, void, grid_node_constructor(0, 0, 0, 0x30, 0x30, 0x30, 0x30, F5_PTR(TextPageObj, pBackdrop->t4)->tile_table));
    p = F5_PTR(GridNode, pBackdrop->g4)->mtx_link.mtx.m;
    matrix_scale_init(p, 0.82f, 0.92f, 1.0f);
    vec3_add_inplace(p, 1.4f, -1.39f, -0.6f);

    F5_PTR_STORE(&pBackdrop->t5, void, texture_loader_main("i_head", 0x30, 0x31, 0U));
    F5_PTR_STORE(&pBackdrop->g5, void, grid_node_constructor(0, 0, 0, 0x30, 0x31, 0x30, 0x31, F5_PTR(TextPageObj, pBackdrop->t5)->tile_table));
    p = F5_PTR(GridNode, pBackdrop->g5)->mtx_link.mtx.m;
    matrix_scale_init(p, 0.75f, 0.75f, 1.0f);
    rot_matrix_angle_scaled_call(p, -140.0f);
    vec3_add_inplace(p, 3.7641249f, -1.212125f, -0.845f);
    F5_PTR(GridNode, pBackdrop->g5)->render_node.dl_cmd &= ~0x40000;

    F5_PTR_STORE(&pBackdrop->t6, void, texture_loader_main("i_hand", 0x28, 0x1A, 0U));
    F5_PTR_STORE(&pBackdrop->g6, void, grid_node_constructor(0, 0, 0, 0x28, 0x1A, 0x28, 0x1A, F5_PTR(TextPageObj, pBackdrop->t6)->tile_table));
    p = F5_PTR(GridNode, pBackdrop->g6)->mtx_link.mtx.m;
    matrix_scale_init(p, 0.75f, 0.75f, 1.0f);
    vec3_add_inplace(p, 2.05f, -1.81f, -0.8f);
}
/* --- member 4: attract_factor_letters_update --- */
void attract_factor_letters_update(F5_PTR_CELL(HobSubmeshEntry) *head_ptr, s32 modelHandle, f32 easeProgress, f32 fadeScale)
{
  AttractLogoPartNames names = { { (s32)"ltr_f", (s32)"ltr_a", (s32)"ltr_c", (s32)"ltr_t", (s32)"ltr_o", (s32)"glow", (s32)"ltr_r" } };
  
  F5_PTR_CELL(Rs3dTransformTreeNodeExt) piv;
  f32 osc_amp;
  s32 i;
  if (time_accum_f > 13.0f)
  {
    g_attract_osc_ch2_rate += frame_dt * 55.0f;
  }
  if (g_attract_osc_ch2_rate > 255.0f)
  {
    g_attract_osc_ch2_rate = 255.0f;
  }
  g_attract_osc_ch2_pos += g_attract_osc_ch2_rate * frame_dt;
  for (i = 0; i < 7; i++)
  {
    HobSubmeshEntry *entry = hob_submesh_name_lookup(modelHandle, F5_PTR(const char, names.a[i]), &piv);
    void *mat;
    RenderNode *node;
    RenderNode *attr;
    F5_PTR_CELL(RenderNode) *np;
    GridNodeMtxLink *mw;
    f32 alpha;
    f32 sc;
    f32 one;

    np = (F5_PTR_CELL(RenderNode) *)(u32)F5_PTR(MeshSubDesc, entry->desc)->nodes;
    do
    {
      mw = F5_PTR(GridNodeMtxLink, entry->mat);
      one = 1.0f;
      node = F5_PTR_LOAD(np, RenderNode);
      mat = mw->mtx.m;
    }
    while (0);
    if (F5_PTR(GridNodeMtxLink, entry->mat) || mw->mtx.m)
    {
      attr = F5_PTR(RenderNode, node->inst_sub);
      node->draw_enable = (u32)(&hob_submesh_caller_b_ptr_value);
    }
    else
    {
      attr = F5_PTR(RenderNode, node->inst_sub);
      node->draw_enable = (u32)(&hob_submesh_caller_b_ptr_value);
    }

    if (fadeScale == one)
    {
      alpha = (easeProgress > 0.5f) ? ((easeProgress - 0.5f) * 2.0f) : (0.0f);
    }
    else
    {
      alpha = fadeScale;
    }
    if (alpha < 1.0f)
    {
      node->flags |= 0x10;
      node->color.a = (u8) ((u32) (alpha * 255.0f));
    }
    else
    {
      node->color.a = 0xFF;
      node->flags &= ~0x10;
    }
    cast_walk_rec_init_triple(mat, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.x, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.y, -(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.z);
    switch (i)
    {
      case F5_LETTER_PART_R:
      {
        MeshSubDesc *desc = F5_PTR(MeshSubDesc, entry->desc);
        if (((desc->flag0_view.flag0 == 0) && (g_attract_osc_ch2_rate > 150.0f)) && (g_attract_osc_ch2_rate < 200.0f))
        {
          s32 h = twelve_slot_table_slot_alloc(g_attract_particle_table_handle, g_attract_spark_part_idx, 3.9f, desc);
          HobSubmeshEntry *e2 = twelve_slot_table_find_by_id(g_attract_particle_table_handle, h);
          cast_walk_rec_init_triple(F5_PTR(GridNodeMtxLink, e2->mat)->mtx.m, 2.2f, 1.2f, 0.0f);
        }
      }

      case F5_LETTER_PART_F:

      case F5_LETTER_PART_A:

      case F5_LETTER_PART_C:

      case F5_LETTER_PART_T:
        (*(s32 *)&attr->dl_cmd) |= 8;
        break;

      case F5_LETTER_PART_O:
      {
        f32 t;
        rot_matrix_angle_scaled_call(mat, (-g_attract_osc_ch2_pos) * 5.0f);
        t = (g_attract_osc_ch2_rate - 150.0f) / 105.0f;
        (*(s32 *)&attr->dl_cmd) |= 8;
        t = (t < 0.0f) ? (0.0f) : (t);
        node->flags |= 0x400;
        node->alloc_byte_view.b.b1C = (u8) ((u32) (math_ease_in_out_quad(t) * 255.0f));
        break;
      }

      case F5_LETTER_PART_GLOW:
      {
        f32 t = (g_attract_osc_ch2_rate - 127.5f) / 127.5f;
        sc = (t * 0.25f) + 1.0f;
        if (sc < 1.0f)
        {
          sc = 1.0f;
        }
        matrix_scale_mul(mat, sc, sc, sc);
        rot_matrix_angle_scaled_call(mat, (-g_attract_osc_ch2_pos) * 5.0f);
        (*(s32 *)&attr->dl_cmd) |= 0x120008;
        node->color.a = 0;
        if (g_attract_osc_ch2_rate >= 127.5f)
        {
          node->color.a = (u8) ((u32) (((g_attract_osc_ch2_rate - 127.5f) * 2.0f) * fadeScale));
        }
        break;
      }

    }

    vec3_add_inplace(mat, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.x, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.y, (F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.z);
    if (((i == 4) || (i == 5)) && (time_accum_f > 19.5f))
    {
      sc = (time_accum_f - 19.5f) * 1.3f;
      if (sc > 1.0f)
      {
        sc = 1.0f;
      }
      sc = math_ease_in_out_quad(sc * 0.5f) * 2.0f;
      vec3_add_inplace(mat, sc * (-2.4f), 0.0f, 0.0f);
    }
    if (g_attract_osc_ch2_rate >= 127.5f)
    {
      f32 fi = (f32) i;
      f32 dx;
      f32 dy;
      f32 dz;
      osc_amp = (g_attract_osc_ch2_rate - 127.5f) / 127.5f;
      dx = (osc_amp * math_sin((time_accum_f * 46.0f) + fi)) * 0.01f;
      dy = (osc_amp * __cosf((time_accum_f * 59.0f) - fi)) * 0.01f;
      dz = (osc_amp * __cosf((time_accum_f * 39.0f) - (fi * 1.5f))) * 0.01f;
      vec3_add_inplace(mat, dx, dy, dz);
    }
    vec3_add_inplace(mat, 0.0f, 0.0f, -0.6f);
    rot_matrix_angle_neg_call(mat, (-(1.0f - easeProgress)) * 180.0f);
    vec3_add_inplace(mat, 0.0f, 0.0f, 0.6f);
    vec3_add_inplace(mat, 0.0f, 0.0f, 11.0f);
    if (node->color.a != 0)
    {
      HobSubmeshEntry *prev;
      node->flags |= 1;
      node->color.r = (u8)g_attract_logo_fade_master;
      node->color.g = (u8)g_attract_logo_fade_master;
      node->color.b = (u8)g_attract_logo_fade_master;
      prev = F5_PTR_LOAD(head_ptr, HobSubmeshEntry);
      F5_PTR_STORE(head_ptr, HobSubmeshEntry, entry);
      entry->next = (u32)(prev);
    }
  }

  {
    HobSubmeshEntry *e = hob_submesh_name_lookup(modelHandle, "glow", &piv);
    void *mat = F5_PTR(GridNodeMtxLink, e->mat)->mtx.m;
    LightXformRec *g1;
    LightXformRec *g2;
    math_scalar_util_4(mat, &(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.x, g_attract_gear_logo_ambient_light_pos);
    osc_amp = (g_attract_osc_ch2_rate - 105.0f) / 150.0f;
    g1 = (LightXformRec *) (g_attract_gear_logo_ambient_light_pos - 2);
    g1->pos.z -= 1.7653f;
    osc_amp = (osc_amp < 0.0f) ? (0.0f) : (osc_amp);
    g1->radius = ((osc_amp * 7.5f) + math_sin((time_accum_f * g_attract_osc_ch2_rate) * 0.14f)) + 0.1f;
    math_scalar_util_4(mat, &(F5_PTR_GET(piv, Rs3dTransformTreeNodeExt))->pivot.x, g_attract_f5_logo_ambient_light_pos);
    g2 = (LightXformRec *) (g_attract_f5_logo_ambient_light_pos - 2);
    g2->radius = ((osc_amp * 11.5f) + (math_sin((time_accum_f * g_attract_osc_ch2_rate) * 0.05f) * 0.5f)) + 0.1f;
    g2->pos.z -= 2.7653f;
  }
}
/* --- member 5: attract_lucasarts_letters_update --- */


s32 attract_lucasarts_letters_update(F5_PTR_CELL(AttractLetterSubNode) *ppSubNodeList, s32 lookupIdWord) {
    union {
        AttractLogoTitleStr title;
        char buf[0x40];
    } titleStr;
    char buf[0x40];
    F5_PTR_CELL(Rs3dTransformTreeNodeExt) pSubPosOut;
    s32 i;
    f32 fadeOutT;

    {
        static const AttractLogoTitleStr str10_block = { "LUCASARTS" };
        titleStr.title = str10_block;
    }
    fadeOutT = 0.0f;
    for (i = 0; i < get_string_length(titleStr.buf); i++) {
        f32 raw1;
        f32 enterT;
        f32 enterEase;
        s32 tmpVal;
        AttractLetterSubNode *letterNode;
        RenderNode *gfxItem;
        RenderNode *meshFlags;
        void *slotPtr;
        f32 alpha;

        raw1 = time_accum_f - ((f32)i * ((1.0f - (f32)i * 0.035f) * 0.35f) + 7.5f);
        raw1 *= ((f32)i * 0.05f + 1.2f);
        enterT = (raw1 < 0.0f) ? 0.0f : ((1.0f < raw1) ? 1.0f : raw1);
        enterEase = math_ease_in_out_quad(enterT);

        fadeOutT = (time_accum_f - ((f32)i * 0.1f + 12.0f)) * 1.3f;
        fadeOutT = math_ease_in_out_quad((fadeOutT < 0.0f) ? 0.0f : ((1.0f < fadeOutT) ? 1.0f : fadeOutT));

        if ((1.0f <= fadeOutT) | (enterT <= 0.0f)) {
            continue;
        }

        sprintf(buf, "%s_%c", (tmpVal = (i < 5)) ? "luc" : "ar", (s32)(u8)titleStr.buf[i]);
        letterNode = (AttractLetterSubNode *)hob_submesh_name_lookup(lookupIdWord, buf, &pSubPosOut);
        gfxItem = F5_PTR(RenderNode, (F5_PTR_LOAD(&F5_PTR(WpRenderEntry, letterNode->wp_entry_ptr)->tex_idx, GfxSlot))->item_ptr);
        slotPtr = &F5_PTR(u8, letterNode->pos_bytes_ptr)[4];
        gfxItem->flags |= 0x1;
        meshFlags = F5_PTR(RenderNode, gfxItem->inst_sub);
        meshFlags->dl_cmd |= (!tmpVal) ? 0x30000008 : 0x8;

        cast_walk_rec_init_triple(slotPtr, -(F5_PTR_GET(pSubPosOut, Rs3dTransformTreeNodeExt))->pivot.x, -(F5_PTR_GET(pSubPosOut, Rs3dTransformTreeNodeExt))->pivot.y, -(F5_PTR_GET(pSubPosOut, Rs3dTransformTreeNodeExt))->pivot.z);
        sincos_rotate_buffer_scaled(slotPtr, 90.0f);
        rot_matrix_angle_neg_call(slotPtr, fadeOutT * 85.0f);

        if (tmpVal) {
            vec3_add_inplace(slotPtr, -1.65f, (f32)i * 0.71f - 1.3f, enterEase * 6.1875f);
        } else {
            vec3_add_inplace(slotPtr, hob_submesh_caller_c_float_table[i - 5], hob_submesh_caller_c_float_table_first[i - 5], enterEase * 6.1875f);
        }

        alpha = 1.0f - fadeOutT;
        if (alpha < 1.0f) {
            gfxItem->flags |= 0x10;
            gfxItem->color.a = (u8)(u32)(alpha * 255.0f);
        } else {
            gfxItem->color.a = 0xFF;
            gfxItem->flags &= ~0x10;
        }

        if (tmpVal) {
            f32 v = (0.9f < enterT) ? (enterT - 0.9f) * 10.0f : 0.0f;
            f32 base = (1.0f - v) * 255.0f;
            gfxItem->color.r = ((s32)(v * 144.0f + base) * g_attract_logo_fade_master) >> 8;
            gfxItem->color.g = ((s32)(v * 85.0f + base) * g_attract_logo_fade_master) >> 8;
            gfxItem->color.b = ((s32)(v * 234.0f + base) * g_attract_logo_fade_master) >> 8;
        } else {
            gfxItem->color.r = (u8)g_attract_logo_fade_master;
            gfxItem->color.g = (u8)g_attract_logo_fade_master;
            gfxItem->color.b = (u8)g_attract_logo_fade_master;
        }

        if ((F5_PTR_LOAD(&F5_PTR(WpRenderEntry, letterNode->wp_entry_ptr)->buf_x, WpRenderEntry)) != 0) {
            matrix_scale_init(&((u8 *)(F5_PTR_LOAD(&(F5_PTR_LOAD(&F5_PTR(WpRenderEntry, letterNode->wp_entry_ptr)->buf_x, WpRenderEntry))->tex_idx, GfxSlot)))[4], 1.0f, (1.0f - enterT) * 10.0f + 0.001f, 1.0f);
            gfxItem = F5_PTR(RenderNode, (F5_PTR_LOAD(&(F5_PTR_LOAD(&(F5_PTR_LOAD(&F5_PTR(WpRenderEntry, letterNode->wp_entry_ptr)->buf_x, WpRenderEntry))->buf_x, WpRenderEntry))->tex_idx, GfxSlot))->item_ptr);
            gfxItem->flags |= 0x1;
            gfxItem->color.r = (u8)g_attract_logo_fade_master;
            gfxItem->color.g = (u8)g_attract_logo_fade_master;
            gfxItem->color.b = (u8)g_attract_logo_fade_master;
            gfxItem->color.a = (u8)(u32)((1.0f - enterT * 0.5f) * 255.0f);
            meshFlags = F5_PTR(RenderNode, gfxItem->inst_sub);
            meshFlags->dl_cmd |= 0x8;
        }

        if (1.0f <= enterT) {
            F5_PTR_STORE(&F5_PTR(WpRenderEntry, letterNode->wp_entry_ptr)->buf_x, WpRenderEntry, 0);
        }
        {
            AttractLetterSubNode *prev = F5_PTR_LOAD(ppSubNodeList, AttractLetterSubNode);
            F5_PTR_STORE(ppSubNodeList, AttractLetterSubNode, letterNode);
            letterNode->prev_ptr = (u32)(prev);
        }
    }

    return (1.0f <= fadeOutT);
}
/* --- member 6: blend_layer_pair_composite --- */


void blend_layer_pair_composite(void *pOwnerObj, void *pLayerA, void *pLayerB, f32 alphaFloat) {
    f32 alpha255FloatA;
    f32 alpha255FloatB;
    s32 alphaByte;
    LayerRec *pMatA;
    LayerRec *pMatB;
    void *pDisplacedMat;
    u8 *fade_bytes;

    if (((pLayerB == NULL) || (pLayerA == NULL)) == 0) {
        pMatA = F5_PTR(LayerRec, ((CanvasCtx *)pLayerA)->layer_rec_ptr);
        pMatA->r = (s8) ((u32) (g_attract_logo_fade_master * 7) >> 3);
        pMatA->g = (s8) ((u32) (g_attract_logo_fade_master * 7) >> 3);
        pMatA->scale_x = 0.6346667f;
        pMatA->scale_y = 0.96f;
        pMatA->pos_x = -167.47467f;
        pMatA->pos_y = -30.464f;
        pMatA->flags = (s32) (((s32)((u32)pMatA->flags)) | 3);
        pMatA->b = (s8) ((u32) (g_attract_logo_fade_master * 7) >> 3);
        alpha255FloatA = alphaFloat * 255.0f;
        pMatA->a = (s8) (u32) alpha255FloatA;
        pMatB = F5_PTR(LayerRec, ((CanvasCtx *)pLayerB)->layer_rec_ptr);
        pMatB->scale_x = 0.7093333f;
        pMatB->scale_y = 0.94f;
        pMatB->pos_x = (f32) (pMatA->scale_x * -96.0f);
        pMatB->flags = (s32) (((s32)((u32)pMatB->flags)) | 3);
        pMatB->pos_y = (f32) ((pMatA->scale_x * -128.0f) - 25.0f);
        alpha255FloatB = alphaFloat * 255.0f;
        pMatB->r = (u8)g_attract_logo_fade_master;
        pMatB->g = (u8)g_attract_logo_fade_master;
        pMatB->b = (u8)g_attract_logo_fade_master;
        alphaByte = (u32) alpha255FloatB;
        pMatB->a = (s8) alphaByte;
        if (alphaFloat > 0.0f) {
            pDisplacedMat = F5_PTR(LayerRec, ((CanvasCtx *)pOwnerObj)->layer_rec_ptr);
            ((CanvasCtx *)pOwnerObj)->layer_rec_ptr = (u32)pMatA;
            pMatB->next = (u32)pDisplacedMat;
            pMatA->next = (u32)pMatB;
        }
    }
}
/* --- member 7: attract_backdrop_flares_update --- */


void attract_backdrop_flares_update(F5_PTR_CELL(GfxMatrixListNode) *head, GridNode *node_a, GridNode *node_b) {
    f32 t;
    f32 sin_v;
    f32 s;
    void *mtx;
    RenderNode *part;
    GfxMatrixListNode *prev;

    t = (time_accum_f - 7.5f) * 1.2f;
    if (t > 0.0f && t < 1.0f) {
        sin_v = math_sin(t * F5_PI_F);
        s = sin_v * 0.9f + 0.05f;
        mtx = node_a->mtx_link.mtx.m;
        matrix_scale_init(mtx, s, s, s);
        rot_matrix_angle_scaled_call(mtx, math_ease_in_out_quad(t) * 140.0f);
        vec3_add_inplace(mtx, 0.1f, 0.03f, 5.0f);
        part = &node_a->render_node;
        part->dl_cmd |= 0x01000000;
        part->flags |= 1;
        part->color.r = (u8)g_attract_logo_fade_master;
        part->color.g = (u8)g_attract_logo_fade_master;
        part->color.b = (u8)g_attract_logo_fade_master;
        part->color.a = (u8)(u32)(sin_v * 200.0f + 15.0f);
        prev = F5_PTR_LOAD(head, GfxMatrixListNode);
        F5_PTR_STORE(head, GfxMatrixListNode, &node_a->mtx_list_node);
        node_a->mtx_list_node.next = (u32)(prev);
    }
    t = (time_accum_f - 20.0f) * 1.1f;
    if (t > 0.0f && t < 1.0f) {
        sin_v = math_sin(t * F5_PI_F);
        s = sin_v * 0.75f + 0.05f;
        mtx = node_b->mtx_link.mtx.m;
        matrix_scale_init(mtx, s, s, s);
        rot_matrix_angle_scaled_call(mtx, math_ease_in_out_quad(t) * 170.0f);
        vec3_add_inplace(mtx, 0.05f, 0.15f, 5.0f);
        part = &node_b->render_node;
        part->dl_cmd |= 0x01000000;
        part->flags |= 1;
        part->color.r = (u8)g_attract_logo_fade_master;
        part->color.g = (u8)g_attract_logo_fade_master;
        part->color.b = (u8)g_attract_logo_fade_master;
        part->color.a = (u8)(u32)(sin_v * 240.0f + 15.0f);
        prev = F5_PTR_LOAD(head, GfxMatrixListNode);
        F5_PTR_STORE(head, GfxMatrixListNode, &node_b->mtx_list_node);
        node_b->mtx_list_node.next = (u32)(prev);
    }
}
/* --- member 8: attract_logo_particles_init --- */


void attract_logo_particles_init(s32 logoPartIdxWord)
{
    PartDesc d;

    mem_zero_dcache(&d, 0x98);
    d.name = (u32)("spark");
    d.flags = 0x09060000;
    d.desc_flags = 0x1B4;
    d.color_table_ptr = (u32)(&g_attract_spark_primary_rgba_ramp);
    d.color_count = 8;
    d.vel_base_y = 0.0f;
    d.vel_base_z = 0.0f;
    d.vel_range_z = 0.0f;
    d.accel_z = 0.0f;
    d.tex_count_f = 1.0f;
    d.emit_rate_min = 0.045f;
    d.emit_rate_max = 0.003f;
    d.timer_jitter = 0.002f;
    d.lifetime_base = 0.4f;
    d.lifetime_range = 0.5f;
    d.scale_lo = 0.4f;
    d.scale_hi = 0.05f;
    d.spin_rate_lo = 1000.0f;
    d.spin_rate_hi = 30.0f;
    d.vel_scale_base = 2.5f;
    d.vel_scale_range = 1.2f;
    d.pos_range_x = 10.0f;
    d.pos_range_y = 10.0f;
    d.pos_range_z = 10.0f;
    d.vel_base_x = 2.8f;
    d.vel_range_x = 0.1f;
    d.vel_range_y = 0.1f;
    d.accel_x = -1.5f;
    d.accel_y = -2.0f;
    g_attract_spark_part_idx = part_entry_append_load_textures(logoPartIdxWord, &d);

    d.desc_flags = 0x1B4;
    d.lifetime_range = 0.4f;
    d.color_table_ptr = (u32)(&g_attract_spark_gold_rgba_ramp);
    d.color_count = 3;
    d.emit_rate_min = 0.0045f;
    d.emit_rate_max = 0.018f;
    d.timer_jitter = 0.0015f;
    d.lifetime_base = 0.25f;
    d.scale_lo = 0.4f;
    d.scale_hi = 0.1f;
    d.spin_rate_lo = 400.0f;
    d.spin_rate_hi = 180.0f;
    d.vel_scale_base = 7.0f;
    d.vel_scale_range = 3.2f;
    d.pos_range_x = 5.0f;
    d.pos_range_y = 5.0f;
    d.pos_range_z = 0.0f;
    d.vel_base_x = 1.0f;
    d.vel_base_y = 0.0f;
    d.vel_base_z = 0.0f;
    d.vel_range_x = 0.5f;
    d.vel_range_y = 0.5f;
    d.vel_range_z = 0.0f;
    d.accel_x = 0.0f;
    d.accel_y = 0.0f;
    d.accel_z = 0.0f;
    logo_sound_handle_a = part_entry_append_load_textures(logoPartIdxWord, &d);

    d.lifetime_base = 0.65f;
    d.desc_flags = 0x1B4;
    d.color_table_ptr = (u32)(&g_attract_spark_ember_rgba_ramp);
    d.color_count = 6;
    d.spin_rate_lo = 400.0f;
    d.spin_rate_hi = 180.0f;
    d.vel_base_x = 0.0f;
    d.vel_base_y = 0.0f;
    d.accel_x = 0.0f;
    d.accel_y = 0.0f;
    d.lifetime_range = 0.6f;
    d.scale_lo = 0.6f;
    d.emit_rate_min = 0.0025f;
    d.emit_rate_max = 0.005f;
    d.timer_jitter = 0.0005f;
    d.scale_hi = 0.2f;
    d.vel_scale_base = 1.5f;
    d.vel_range_z = 0.2f;
    d.vel_scale_range = 1.7f;
    d.pos_range_x = 55.0f;
    d.pos_range_y = 55.0f;
    d.pos_range_z = 20.0f;
    d.vel_base_z = -2.2f;
    d.vel_range_x = 0.35f;
    d.vel_range_y = 0.35f;
    d.accel_z = -3.2f;
    logo_sound_handle_c = part_entry_append_load_textures(logoPartIdxWord, &d);

    mem_zero_dcache(&d, 0x98);
    d.lifetime_range = 0.4f;
    d.name = (u32)("gear");
    d.size_table_ptr = (u32)(&g_attract_gear_smoke_size_ramp);
    d.flags = 0x460000;
    d.desc_flags = 0x3B6;
    d.color_table_ptr = (u32)(&g_attract_gear_smoke_rgba_ramp);
    d.color_count = 8;
    d.scale_lo = 0.65f;
    d.scale_hi = 0.6f;
    d.vel_scale_base = 2.5f;
    d.kick_scale = 0.2f;
    d.vel_base_x = 0.0f;
    d.vel_base_z = 0.0f;
    d.vel_range_x = 1.5f;
    d.vel_range_y = 0.6f;
    d.vel_range_z = 0.0f;
    d.accel_x = 0.0f;
    d.accel_y = 3.2f;
    d.accel_z = 0.0f;
    d.tex_count_f = 3.0f;
    d.emit_rate_min = 0.0001f;
    d.emit_rate_max = 0.0175f;
    d.timer_jitter = 0.0003f;
    d.lifetime_base = 1.1f;
    d.spin_rate_lo = 500.0f;
    d.spin_rate_hi = 90.0f;
    d.vel_scale_range = 4.0f;
    d.floor_y = 3.8f;
    d.bounce_factor = 0.7f;
    d.pos_range_x = 320.0f;
    d.pos_range_y = 320.0f;
    d.pos_range_z = 500.0f;
    d.vel_base_y = -1.3f;
    logo_sound_handle_b = part_entry_append_load_textures(logoPartIdxWord, &d);
}

/* --- member 10: logo_tex_name_special_flags_apply --- */

static inline void logo_tex_name_special_flags_apply(HmtEntry *texNameRecPtrWord) {
    if (string_compare_strlen_bound(((s32)texNameRecPtrWord->name_ptr), (s32)"whl_nrm") == 0) {
        texNameRecPtrWord->special_mode = 0;
        texNameRecPtrWord->flags |= 0x10000000;
        texNameRecPtrWord->ptrs[1] = (void *) (g_attract_wheel_burn_res + 0x10);
    }
    if (string_compare_strlen_bound(((s32)texNameRecPtrWord->name_ptr), (s32)"chrome_01") == 0) {
        texNameRecPtrWord->flags |= 0x40;
    }
}

/* --- member 9: attract_logo_particles_update --- */


void attract_logo_particles_update(F5_PTR_CELL(GfxMatrixListNode) *ppChanSlot, s32 *pChanHandlesA, s32 *pChanHandlesB, s32 *pChanHandlesC) {
    s32 i;
    GfxMatrixListNode *p;

    if (pChanHandlesA[0] == -1 && time_accum_f > 2.79f) {
        pChanHandlesA[0] = twelve_slot_table_slot_alloc(g_attract_particle_table_handle, logo_sound_handle_b, 0.4f, 0);
        pChanHandlesA[1] = twelve_slot_table_slot_alloc(g_attract_particle_table_handle, logo_sound_handle_a, 0.2f, 0);
    }

    p = twelve_slot_table_find_by_id(g_attract_particle_table_handle, pChanHandlesA[0]);
    if (p != 0) {
        GfxMatrixListNode *tmp;
        cast_walk_rec_init_triple(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, 0.0f, -0.3f, 10.0f);
        tmp = F5_PTR_LOAD(ppChanSlot, GfxMatrixListNode);
        F5_PTR_STORE(ppChanSlot, GfxMatrixListNode, p);
        p->next = (u32)tmp;
    }

    p = twelve_slot_table_find_by_id(g_attract_particle_table_handle, pChanHandlesA[1]);
    if (p != 0) {
        GfxMatrixListNode *tmp;
        rot_matrix_angle_fill(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, -95.0f);
        sincos_rotate_buffer_scaled(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, time_accum_f * 100.0f);
        vec3_add_inplace(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, 1.4f, 0.5f - (time_accum_f - 2.8f) * 4.7f, 10.0f);
        tmp = F5_PTR_LOAD(ppChanSlot, GfxMatrixListNode);
        F5_PTR_STORE(ppChanSlot, GfxMatrixListNode, p);
        p->next = (u32)tmp;
    }

    if (pChanHandlesB[0] == -1 && time_accum_f > 20.2f) {
        for (i = 0; i < 5; i++) {
            pChanHandlesB[i] = twelve_slot_table_slot_alloc(g_attract_particle_table_handle, logo_sound_handle_a, 0.7f, 0);
        }
    }

    for (i = 0; i < 5; i++) {
        p = twelve_slot_table_find_by_id(g_attract_particle_table_handle, pChanHandlesB[i]);
        if (p != 0) {
            GfxMatrixListNode *tmp;
            sincos_rotate_buffer_apply(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, time_accum_f * 180.0f);
            rot_matrix_angle_scaled_call(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, (f32)i * 72.0f - time_accum_f * 50.0f);
            vec3_add_inplace(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, 0.05f, 0.2f, 10.0f);
            tmp = F5_PTR_LOAD(ppChanSlot, GfxMatrixListNode);
            F5_PTR_STORE(ppChanSlot, GfxMatrixListNode, p);
            p->next = (u32)tmp;
        }
    }

    for (i = 0; i < 6; i++) {
        if (pChanHandlesC[i] == -1 && time_accum_f > (f32)i * 0.1f + 20.6f) {
            pChanHandlesC[i] = twelve_slot_table_slot_alloc(g_attract_particle_table_handle, logo_sound_handle_c, 0.25f, 0);
        }
        p = twelve_slot_table_find_by_id(g_attract_particle_table_handle, pChanHandlesC[i]);
        if (p != 0) {
            GfxMatrixListNode *tmp;
            rot_matrix_angle_fill(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, time_accum_f * 350.0f * 0.1f);
            vec3_add_inplace(F5_PTR(u8, p->matrix_buf_or_pal_item_ptr) + 4, (f32)i * 2.55f - 6.25f, 0.3f, 14.0f);
            tmp = F5_PTR_LOAD(ppChanSlot, GfxMatrixListNode);
            F5_PTR_STORE(ppChanSlot, GfxMatrixListNode, p);
            p->next = (u32)tmp;
        }
    }
}