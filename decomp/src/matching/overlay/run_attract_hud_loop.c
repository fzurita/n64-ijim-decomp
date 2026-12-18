/* MATCHING TIER-1 C FUNCTION: run_attract_hud_loop @ 0x410a0cc0 (2972 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#ifdef PC_PORT
#include "pc_worldsnap.h"
#endif

typedef enum IntroSlideshowPhase {
    INTRO_SLIDESHOW_PLAYING    = 0,
    INTRO_SLIDESHOW_IRIS_OUTRO = 1
} IntroSlideshowPhase;

typedef enum IntroSlideshowSlide {
    INTRO_SLIDE_SURRENDER = 0,
    INTRO_SLIDE_BOMB      = 1,
    INTRO_SLIDE_GRAB      = 2,
    INTRO_SLIDE_GRAB_MAP  = 3
} IntroSlideshowSlide;


extern f32 frame_dt;
extern u32 ctx_queue_slot_ptr;
extern FadeColor g_attract_fade_master;
extern s32 eeprom_level_is_unlocked(u32 arg0);
extern void frontend_canvas_init(s32 arg0, CanvasCtx *arg1);
extern void *fade_record_create(u16 arg0);
extern TexItem *texture_loader_main(const char *arg0, s32 arg1, s32 arg2, u8 arg3);
extern void record_dl_handoff(void *arg0, LayerRec *arg1, u8 arg2);
extern MedalObj *scene_bundle_grad_quad_create(s32 arg0);
extern void audio_seq_preload(void *arg0, s32 arg1);
extern void audio_seq_play(void *arg0, s32 arg1, s32 arg2);
extern f32 get_frame_delta_time(void);
extern s32 pad_records_pump(void);
extern void pad_edge_filter_per_channel(void);
extern s32 input_pressed_buttons(s32 arg0);
extern void dc0_retry_wait(void);
extern void ring_cursor_zeroer(void);
extern u32 sndFXStartEx(u16 arg0, u8 arg1, u8 arg2, u8 arg3);
extern void layer_record_dispatch(void *arg0, LayerRec *arg1, u8 arg2);
extern f32 math_ease_in_out_quad(f32 arg0);
extern void attract_state_word_set_a(u32 arg0);
extern void attract_state_word_set_b(u32 arg0);
extern LayerRec *zero_arg_heap_free_leaker(void *arg0, s32 arg1);
extern void dl_segment_begin(CanvasCtx *arg0);
extern void frame_counter_reset(void);
extern s32 projection_zoom_interp_step(CanvasCtx *arg0, MedalObj *arg1, f32 arg2);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8 arg0);
extern void scene_teardown_sync(CanvasCtx *arg0);
extern void eeprom_max_level_unlock_save(u32 arg0);
void run_attract_hud_loop(void)
{
  TexItem *items[16];
  CanvasCtx desc;
  s32 fade_out;
  s32 cue_81_sent;
  s32 cue_snd_sent;
  s32 has_pad;
  s32 phase;
  s32 active_flag;
  void *fade_ctx;
  MedalObj *medal_obj;
  LayerRec *shadow_rec;
  LayerRec *rec;
  f32 elapsed;
  f32 phase2_t;
  f32 outro_t;
  f32 zoom_ratio;
  f32 shift_x;
  s32 i;
  has_pad = eeprom_level_is_unlocked(0U);
  frontend_canvas_init(4, &desc);
  fade_ctx = fade_record_create(8U);
  items[0] = texture_loader_main("surrender", 0x40, 0x40, 0U);
  items[1] = texture_loader_main("bomb", 0x40, 0x40, 0U);
  items[2] = texture_loader_main("grab", 0x40, 0x80, 0U);
  items[3] = texture_loader_main("grab_map", 0x40, 0x20, 0U);
  rec = F5_PTR(SithLogoOrientBasis, items[3]->layer);
  rec->pos_x = 36.0f;
  rec->pos_y = -101.0f;
  rec->scale_x = 1.162f;
  rec->scale_y = 1.1775f;
  rec->r = 0xFF;
  rec->g = 0xFF;
  rec->b = 0xFF;
  rec->flags |= 3;
  for (i = 0; i < 3; i++)
  {
    rec = F5_PTR(SithLogoOrientBasis, items[i]->layer);
    rec->pos_y = -254.5f;
    rec->pos_x = -254.5f;
    rec->flags |= 0x08000002;
    record_dl_handoff(fade_ctx, rec, (u8) (0x14 - i));
  }

  medal_obj = scene_bundle_grad_quad_create(0);
  shadow_rec = ((TexItem *)texture_loader_main("medal_sh", 0x40, 0x40, 1U))->layer;
  phase = 0;
  fade_out = 0;
  cue_81_sent = 0;
  elapsed = 0.0f;
  cue_snd_sent = 0;
  outro_t = 0.0f;
  shadow_rec->r = 0;
  shadow_rec->g = 0;
  shadow_rec->b = 0;
  shadow_rec->a = 0xFF;
  shadow_rec->flags |= 0x02400003;
  g_attract_fade_master.w = 0xFF;
  audio_seq_preload( (void *)ctx_queue_slot_ptr, 0x80);
  audio_seq_play( (void *)ctx_queue_slot_ptr, 0x80, 0x46);
  phase2_t = 0.0f;
  audio_seq_preload( (void *)ctx_queue_slot_ptr, 0x81);
  do
  {
    frame_dt = get_frame_delta_time();
    pad_records_pump();
    pad_edge_filter_per_channel();
    if ((has_pad != 0) && (input_pressed_buttons(0) & 0x9000))
    {
      fade_out = 1;
    }
    dc0_retry_wait();
    ring_cursor_zeroer();
    active_flag = 0;
    desc.draw_list_head = (u32)(void *) 0;
    desc.layer_rec_ptr = (void *) 0;
    desc.layer_head = (u32)(void *) 0;
    if ((elapsed > 15.75f) & (cue_81_sent == 0))
    {
      audio_seq_play( (void *)ctx_queue_slot_ptr, 0x81, 0x46);
      cue_81_sent = 1;
    }
    if ((elapsed > 4.5f) & (cue_snd_sent == 0))
    {
      sndFXStartEx(0x2F2U, 0x46U, 0x40U, 0U);
      cue_snd_sent = 1;
    }
    switch (phase)
    {
      case INTRO_SLIDESHOW_PLAYING:
      {
        f32 seg_end;
        elapsed += frame_dt;
        for (i = 0; i < 3; i++)
        {
          f32 seg_start = ((f32) i) * 6.0f;
          f32 t;
          seg_end = seg_start + 2.0f;
          t = (elapsed - seg_start) / (seg_end - seg_start);
          if (t < 0.0f)
          {
            t = 0.0f;
          }
          if (t > 1.0f)
          {
            t = 1.0f;
          }
          rec = F5_PTR(SithLogoOrientBasis, items[i]->layer);
          if (t != 1.0f)
          {
            rec->scale_y = ((1.0f - t) * 3.0f) + 1.0f;
          }
          else
          {
            rec->scale_y = 1.0f;
          }
          rec->scale_x = rec->scale_y;
          if (i == 0)
          {
            rec->r = (u8) ((u32) (((f32) ((g_attract_fade_master.w * 0xAF) >> 8)) * t));
            rec->g = (u8) ((u32) (((f32) ((g_attract_fade_master.w * 0x9B) >> 8)) * t));
            rec->b = (u8) ((u32) (((f32) ((g_attract_fade_master.w * 0x7F) >> 8)) * t));
            t = 1.0f;
            rec->a = 0xFF;
          }
          else
          {
            rec->r = (g_attract_fade_master.w * 0xAF) >> 8;
            rec->g = (g_attract_fade_master.w * 0x9B) >> 8;
            rec->b = (g_attract_fade_master.w * 0x7F) >> 8;
            rec->a = (u8) ((u32) (t * 255.0f));
          }
          if ((t > 0.0f) & (t < 1.0f))
          {
            rec->flags |= 1;
          }
          else
          {
            rec->flags &= ~1;
          }
          layer_record_dispatch(fade_ctx, rec, t > 0.0f);
          if (rec->flags & 1)
          {
            active_flag = 1;
          }
          if ((i == 1) & (elapsed > seg_end))
          {
            layer_record_dispatch(fade_ctx, F5_PTR(SithLogoOrientBasis, items[0]->layer), 0U);
          }
          if ((i == 2) & (elapsed > seg_end))
          {
            layer_record_dispatch(fade_ctx, F5_PTR(SithLogoOrientBasis, items[1]->layer), 0U);
          }
        }

        if ((seg_end + 3.0f) < elapsed)
        {
          f32 e;
          f32 sc;
          e = elapsed - (seg_end + 3.0f);
          e = math_ease_in_out_quad(((e / 5.5f) < 1.0f) ? (e / 5.5f) : 1.0f);
          sc = (e * 0.6f) + 1.0f;
          shift_x = (e * 576.0f) * 1.7f;
          rec->h = 8;
          rec->scale_y = sc;
          rec->scale_x = sc;
        }
        else
        {
          shift_x = 0.0f;
          rec->h = 4;
        }
        for (i = 0; i < 3; i++)
        {
          f32 px;
          f32 py;
          rec = F5_PTR(SithLogoOrientBasis, items[i]->layer);
          px = rec->scale_x * (-224.0f);
          py = rec->scale_y * (-254.5f);
          rec->pos_x = px;
          rec->pos_y = py;
          switch (i)
          {
            case INTRO_SLIDE_SURRENDER:
              rec->pos_x = rec->scale_x;
              rec->pos_x = px - ((rec->pos_x - 1.0f) * 100.0f);
              break;

            case INTRO_SLIDE_GRAB:
              rec->pos_y = py - shift_x;
              rec->pos_x = px - (shift_x * 0.155f);
              break;

          }

        }

        if (elapsed > 23.0f)
        {
          phase2_t += frame_dt * 0.334f;
          if (phase2_t > 1.0f)
          {
            phase2_t = 1.0f;
          }
          if (elapsed > 27.0f)
          {
            phase = 1;
          }
        }
        break;
      }

      case INTRO_SLIDESHOW_IRIS_OUTRO:
        outro_t += frame_dt * 0.33f;
        if (outro_t > 1.0f)
      {
        outro_t = 1.0f;
        g_attract_fade_master.w = 0;
      }
        active_flag = 1;
        break;

    }

    if (active_flag != 0)
    {
      attract_state_word_set_b(8U);
    }
    else
    {
      attract_state_word_set_a(8U);
    }
    desc.layer_rec_ptr = zero_arg_heap_free_leaker(fade_ctx, -1);
    dl_segment_begin(&desc);
    frame_counter_reset();
    zoom_ratio = elapsed / 23.0f;
    desc.draw_list_head = (u32)(void *) 0;
    desc.layer_rec_ptr = (void *) 0;
    desc.layer_head = (u32)(void *) 0;
    if (zoom_ratio > 1.05f)
    {
      zoom_ratio = 1.05f;
    }
    if (zoom_ratio < 0.0f)
    {
      zoom_ratio = 0.0f;
    }
    if (outro_t > 0.0f)
    {
      phase2_t -= frame_dt * 0.7f;
    }
    if (phase2_t < 0.0f)
    {
      phase2_t = 0.0f;
    }
    if (phase2_t > 0.0f)
    {
      rec = F5_PTR(SithLogoOrientBasis, items[3]->layer);
      rec->r = g_attract_fade_master.b.color_r;
      rec->g = g_attract_fade_master.b.color_r;
      rec->b = g_attract_fade_master.b.color_r;
      rec->a = (u8) ((u32) (phase2_t * 255.0f));
      F5_PTR_STORE(&rec->next, void, desc.layer_rec_ptr);
      desc.layer_rec_ptr = rec;
    }
    dl_segment_begin(&desc);
    frame_counter_reset();
    desc.draw_list_head = (u32)(void *) 0;
    desc.layer_rec_ptr = (void *) 0;
    desc.layer_head = (u32)(void *) 0;
    projection_zoom_interp_step(&desc, medal_obj, zoom_ratio);
    medal_obj->quad_alpha = (u8) (((s32) (medal_obj->quad_alpha * g_attract_fade_master.w)) >> 8);
    medal_obj->sprite_alpha = g_attract_fade_master.b.color_r;
    dl_segment_begin(&desc);
    frame_counter_reset();
    desc.draw_list_head = (u32)(void *) 0;
    desc.layer_rec_ptr = (void *) 0;
    desc.layer_head = (outro_t > 0.05f) ? (shadow_rec) : NULL;
    if (outro_t > 0.05f)
    {
      f32 sx = math_ease_in_out_quad(outro_t) * 3.5f;
      f32 sy = sx * 1.3333334f;
      shadow_rec->scale_x = sx;
      shadow_rec->scale_y = sy;
      shadow_rec->pos_x = ((sx * (-128.0f)) + medal_obj->x) + 10.0f;
      shadow_rec->pos_y = ((sy * (-128.0f)) + medal_obj->y) + 12.0f;
    }
    dl_segment_begin(&desc);
    dl_frame_seal();
    frame_post_seal_gc(0xFFU);
#ifdef PC_PORT
    if (pc_worldsnap_load_pending())
    {
      g_attract_fade_master.w = 0;
      break;
    }
#endif
    if (fade_out != 0)
    {
      g_attract_fade_master.w = (s32) (((f32) g_attract_fade_master.w) - (frame_dt * 150.0f));
    }
    if (g_attract_fade_master.w < 0)
    {
      g_attract_fade_master.w = 0;
    }
  }
  while (g_attract_fade_master.w != 0);
  scene_teardown_sync(&desc);
  eeprom_max_level_unlock_save(0U);
}