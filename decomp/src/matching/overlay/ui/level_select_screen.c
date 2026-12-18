/* MATCHING TIER-1 GROUP TU (7 fns): level_select_screen_run + level_grid_icons_init + level_grid_icons_update + level_grid_text_update + level_select_detail_panel_init + level_select_score_panel_build + level_select_treasures_panel_update
   union 0x410a5250..0x410a7214 (8132 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "types.h"
#ifdef PC_PORT
#include "pc_worldsnap.h"
#endif

/* --- member 0 (head): level_select_screen_run --- */


extern f32 get_frame_delta_time(void);
extern s32 pad_records_pump(void);
extern s32 drive_entry_stored_size(s32, char *);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8);
extern void dl_segment_begin(CanvasCtx *);
extern void dc0_retry_wait(void);
extern void frame_counter_reset(void);
extern u32 sndFXStartEx(u16, u8, u8, u8);
extern s32 sndFXSurroundPanning(s32, s32);
extern s32 sprintf(char *, const char *, ...);
extern void pad_edge_filter_per_channel(void);
extern s32 input_pressed_buttons(s32);
extern void pad_buttons_clear_mask(s32, s32, u8);
extern s32 total_treasure_points_calc(void);
extern u32 str_table_get();
extern void *font_loader(void *, u8, s32);
extern f32 text_string_layout_build(void *, f32, f32, s32, void *, s32);
extern void font_desc_constructor(void *, s32, s32);
extern void glyph_advance_deltas_apply(void *, void *);
extern u32 text_object_alloc_init(s32, u8, s32, s32);
extern void audio_seq_preload(void *, s32);
extern void audio_seq_play(void *, s32, s32);
extern void audio_seq_fade_volume(s32, s32, s32, f32);
extern void * text_page_record_assemble(void *, s32, s16, s16, s16, s16);
extern void frontend_canvas_init(s32, CanvasCtx *);
extern void scene_teardown_sync(CanvasCtx *);
extern void level_grid_icons_init();
extern void level_grid_icons_update(CanvasCtx *pLayerHolder, LevelGridItem *pMenuItems, s32 itemCountWord, f32 brightnessFloat);
extern void level_grid_text_update(CanvasCtx *holder, LevelGridItem *items, f32 phase, s32 unused, f32 alpha);
extern void level_select_detail_panel_init();
extern void level_select_score_panel_build();
extern void level_select_treasures_panel_update();
extern s32 glyph_advance_deltas;
extern F5ColorRGBA tween_target_red_b;
extern f32 frame_dt;
extern s32 drive_ring_active_slot;
extern EngineGameState g_engine_game_state;
extern u32 ctx_queue_slot_ptr;
extern s32 menu_cursor_col_w;
extern s32 level_grid_selected_column;
extern s32 level_grid_row_count;
extern s32 level_grid_item_count;
extern u8 level_grid_has_16_levels_flag;
extern s32 g_level_sel_title_font_name;
extern s32 g_level_sel_detail_font_name;
extern s32 g_level_sel_bg_res_name;
extern char g_level_sel_wrld_path_fmt[];

extern f32 math_ease_in_out_quad(f32);
extern void sine_ramp_triple_compute(s32 *, s32 *, s32 *, f32);
extern void obj_scaled_float_pair_store(LayerRec *, f32, f32);
extern void mem_zero_dcache(void *, s32);
extern s32 tex_desc_load_register();
extern void *res_load_by_name(const char *);
extern void c_memcpy(void *, void *, s32);
extern void heap_free(void *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u16 *texmat_link_consumer_b(u16);
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern u32 level_treasure_is_found(s32, s32);
extern s32 level_treasures_found_count(s32);

void level_select_screen_run(void)
{
  void *fonts[16];
  GridState grid;
  CanvasCtx canvas;
  LevelSelectPanelCtx menu;
  char nameBuf[64];
  s32 maxLevel;
  s32 fadeState;
  f32 fade;
  f32 fadeClamped;
  f32 rumbleTimer;
  f32 animTimer;
  TextObj *titleObj;
  TextObj *bgObj;
  maxLevel = g_engine_game_state.max_level;
  if (((g_engine_game_state.opt_flags.w >> 6) & 1) & (maxLevel < 0xF))
  {
    maxLevel = 0xF;
  }
  if ((maxLevel == 0x10) && (total_treasure_points_calc() < 0x5DCU))
  {
    maxLevel = 0xF;
  }
  if (g_engine_game_state.opt_flags.w & 0x80)
  {
    maxLevel = 0x10;
  }
  level_grid_has_16_levels_flag = maxLevel == 0x10;
  frontend_canvas_init(6, &canvas);
  fonts[0] = font_loader(&g_level_sel_title_font_name, 0x18, 0);
  fonts[1] = font_loader(&g_level_sel_detail_font_name, 8, 0);
  font_desc_constructor(fonts[1], -1, 0);
  glyph_advance_deltas_apply(fonts[0], &glyph_advance_deltas);
  titleObj = text_object_alloc_init(0x20, 1, -0x10, 0x14);
  text_string_layout_build(str_table_get(0x53), 0.5f, -0.27f, fonts[0], titleObj, 1);
  bgObj = ((PageRecord *)text_page_record_assemble(&g_level_sel_bg_res_name, 5, 0x40, 0x40, 0, 0))->obj;
  bgObj->flags |= 2;
  bgObj->x = -256.0f;
  bgObj->y = -224.0f;
  level_grid_icons_init(&grid, fonts[1], maxLevel);
  level_select_detail_panel_init(&menu, fonts[1], maxLevel);
  level_select_score_panel_build(&menu, fonts[1]);
  rumbleTimer = -1.0f;
  audio_seq_preload( (void *)ctx_queue_slot_ptr, 0x84);
  audio_seq_play( (void *)ctx_queue_slot_ptr, 0x84, 0x41);
  fade = 0.0f;
  fadeState = 0;
  menu_cursor_col_w = maxLevel;
  animTimer = 0.0f;
  level_grid_selected_column = maxLevel % 5;
  level_grid_row_count = maxLevel / 5;
  level_grid_item_count = maxLevel;
  for (;;)
  {
    s32 sel;
    s32 i;
#ifdef PC_PORT
    if (pc_worldsnap_load_pending())
    {
      break;
    }
#endif
    frame_dt = get_frame_delta_time();
    pad_records_pump();
    pad_edge_filter_per_channel();
    animTimer += frame_dt;
    if (fadeState == 0)
    {
      fade += frame_dt * 2.5f;
      if (fade > 1.0f)
      {
        fade = 1.0f;
        fadeState = 1;
      }
    }
    else
      if (fade != 1.0f)
    {
      fade -= frame_dt * 2.5f;
      if (fade < (-0.2f))
      {
        break;
      }
      if (fade == 1.0f)
      {
        fade = 0.999999f;
      }
    }
    fadeClamped = (fade < 0.0f) ? (0.0f) : ((fade > 1.0f) ? (1.0f) : (fade));
    if ((input_pressed_buttons(0) & 0x9000) && (fade == 1.0f))
    {
      sprintf(nameBuf, &g_level_sel_wrld_path_fmt, menu_cursor_col_w);
      if (drive_entry_stored_size(drive_ring_active_slot, nameBuf) != 0)
      {
        fade = 2.0f;
        g_engine_game_state.next_state = 0;
        g_engine_game_state.cursor_col = (u8) menu_cursor_col_w;
        sndFXSurroundPanning(sndFXStartEx(0x137, 0x41, 0, 0), 0);
        sndFXSurroundPanning(sndFXStartEx(0x137, 0x41, 0x7F, 0), 0);
        sndFXSurroundPanning(sndFXStartEx(0x137, 0x46, 0, 0), 0x7F);
        sndFXSurroundPanning(sndFXStartEx(0x137, 0x46, 0x7F, 0), 0x7F);
        audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 0x84, 0, 0.7f);
      }
      else
      {
        sndFXStartEx(0x2F5, 0x50, 0x40, 0);
      }
    }
    if ((input_pressed_buttons(0) & 0x4000) && (fade == 1.0f))
    {
      fade = 2.0f;
      g_engine_game_state.next_state = 3;
      audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, 0x84, 0, 0.7f);
      sndFXStartEx(0x16A, 0x50, 0x40, 0);
    }
    if (rumbleTimer > 0.0f)
    {
      rumbleTimer -= frame_dt;
      if (rumbleTimer <= 0.0f)
      {
        pad_buttons_clear_mask(0, 0xF00F00, 1);
      }
    }
    if (input_pressed_buttons(0) & 0x200800)
    {
      level_grid_row_count--;
      if (level_grid_row_count < 0)
      {
        level_grid_row_count = 4;
        while (((level_grid_row_count * 5) + level_grid_selected_column) > maxLevel)
        {
          level_grid_row_count--;
        }

      }
    }
    else
      if (input_pressed_buttons(0) & 0x100400)
    {
      level_grid_row_count++;
      if (((level_grid_row_count * 5) + level_grid_selected_column) > maxLevel)
      {
        level_grid_row_count = 0;
      }
    }
    else
      if (input_pressed_buttons(0) & 0x800200)
    {
      level_grid_selected_column--;
      if (level_grid_selected_column < 0)
      {
        level_grid_selected_column = (level_grid_row_count != (maxLevel / 5)) ? (4) : (maxLevel - (level_grid_row_count * 5));
      }
    }
    else
      if (input_pressed_buttons(0) & 0x400100)
    {
      level_grid_selected_column++;
      if ((level_grid_row_count == (maxLevel / 5)) ? (level_grid_selected_column > (maxLevel - (level_grid_row_count * 5))) : (level_grid_selected_column >= 5))
      {
        level_grid_selected_column = 0;
      }
    }
    sel = (level_grid_row_count * 5) + level_grid_selected_column;
    menu_cursor_col_w = sel;
    if (sel != level_grid_item_count)
    {
      rumbleTimer = 0.1717f;
      grid.items[sel].timer = 0.1f;
      grid.items[level_grid_item_count].timer = 0.0f;
      animTimer = grid.items[level_grid_item_count].timer;
      level_select_treasures_panel_update(&menu, fonts[1], sel);
      sndFXStartEx(0x16C, 0x4B, (((level_grid_selected_column - 2) * 0x1E) + 0x40) & 0xFE, 0);
      level_grid_item_count = menu_cursor_col_w;
    }
    dc0_retry_wait();
    ring_cursor_zeroer();
    canvas.draw_list_head = 0;
    F5_PTR_STORE(&canvas.layer_rec_ptr, TextObj, (void *) 0);
    canvas.layer_head = (u32)(void *) 0;
    level_grid_text_update(&canvas, &grid, animTimer, maxLevel, fadeClamped);
    level_grid_icons_update(&canvas, &grid, maxLevel, fadeClamped);
    bgObj->r = (u8) ((u32) (fadeClamped * 128.0f));
    bgObj->g = (u8) ((u32) (fadeClamped * 93.0f));
    bgObj->b = (u8) ((u32) (fadeClamped * 64.0f));
    {
      TextObj *_prev = (F5_PTR_LOAD(&canvas.layer_rec_ptr, TextObj));
      F5_PTR_STORE(&canvas.layer_rec_ptr, TextObj, bgObj);
      F5_PTR_STORE(&(bgObj->next), struct TextObj, _prev);
    }
    ;
    titleObj->r = (u8) ((u32) (((f32) tween_target_red_b.r) * fadeClamped));
    titleObj->g = (u8) ((u32) (((f32) tween_target_red_b.g) * fadeClamped));
    titleObj->b = (u8) ((u32) (((f32) tween_target_red_b.b) * fadeClamped));
    titleObj->a = 0xFF;
    {
      TextObj *_prev = (F5_PTR_LOAD(&canvas.layer_head, TextObj));
      canvas.layer_head = (u32)titleObj;
      F5_PTR_STORE(&(titleObj->next), struct TextObj, _prev);
    }
    ;
    {
      TextObj *p0;
      TextObj *p;
      p0 = &menu.panel_obj_u.objC4;
      p0->r = (u8) ((u32) (fadeClamped * 255.0f));
      p0->g = (u8) ((u32) (fadeClamped * 252.0f));
      p0->b = (u8) ((u32) (fadeClamped * 248.0f));
      p0->a = 0xFF;
      p0->r2 = (u8) ((u32) (fadeClamped * 175.0f));
      p0->g2 = (u8) ((u32) (fadeClamped * 172.0f));
      p0->color2_b = (u8) ((u32) (fadeClamped * 168.0f));
      p0->color2_a = 0x60;
      {
        TextObj *_prev = (F5_PTR_LOAD(&canvas.layer_head, TextObj));
        canvas.layer_head = (u32)p0;
        F5_PTR_STORE(&(p0->next), struct TextObj, _prev);
      }
      ;
      p = F5_PTR_LOAD(&menu.head_layout.layout_p, void);
      p->r = (u8) ((u32) (fadeClamped * 224.0f));
      p->g = (u8) ((u32) (fadeClamped * 208.0f));
      p->b = (u8) ((u32) (fadeClamped * 192.0f));
      p->a = 0xFF;
      {
        TextObj *_prev = (F5_PTR_LOAD(&canvas.layer_head, TextObj));
        canvas.layer_head = (u32)p;
        F5_PTR_STORE(&(p->next), struct TextObj, _prev);
      }
      ;
      p = F5_PTR_LOAD(&menu.score_layout.layout_p, void);
      p->r = (u8) ((u32) (fadeClamped * 224.0f));
      p->g = (u8) ((u32) (fadeClamped * 208.0f));
      p->b = (u8) ((u32) (fadeClamped * 192.0f));
      p->a = 0xFF;
      {
        TextObj *_prev = (F5_PTR_LOAD(&canvas.layer_head, TextObj));
        canvas.layer_head = (u32)p;
        F5_PTR_STORE(&(p->next), struct TextObj, _prev);
      }
      ;
      p = &menu.grade_layer.obj154;
      p->r = (u8) ((u32) (fadeClamped * 224.0f));
      p->g = (u8) ((u32) (fadeClamped * 208.0f));
      p->b = (u8) ((u32) (fadeClamped * 192.0f));
      p->a = 0xD0;
      {
        TextObj *_prev = (F5_PTR_LOAD(&canvas.layer_head, TextObj));
        canvas.layer_head = (u32)p;
        F5_PTR_STORE(&(p->next), struct TextObj, _prev);
      }
      ;
      p = &menu.grade_layer2.obj190;
      p->r = (u8) ((u32) (fadeClamped * 255.0f));
      p->g = (u8) ((u32) (fadeClamped * 255.0f));
      p->b = (u8) ((u32) (fadeClamped * 255.0f));
      p->a = 0xE0;
      {
        TextObj *_prev = (F5_PTR_LOAD(&canvas.layer_head, TextObj));
        canvas.layer_head = (u32)p;
        F5_PTR_STORE(&(p->next), struct TextObj, _prev);
      }
      ;
    }
    dl_segment_begin(&canvas);
    frame_counter_reset();
    F5_PTR_STORE(&canvas.layer_rec_ptr, TextObj, (void *) 0);
    canvas.layer_head = (u32)(void *) 0;
    for (i = 0; i <= maxLevel; i++)
    {
      if (grid.items[i].alpha > 0.0f)
      {
        TextObj *obj = F5_PTR(TextObj, F5_PTR(PageRecord, grid.items[i].page_record_or_text_page_obj_ptr)->obj);
        obj->next = canvas.layer_head;
        canvas.layer_head = (u32)obj;
      }
    }

    dl_segment_begin(&canvas);
    dl_frame_seal();
    frame_post_seal_gc(0xFF);
  }

  scene_teardown_sync(&canvas);
}
/* --- member 1: level_grid_icons_init --- */


void level_grid_icons_init(LevelGridItem *pItems, void *pTextCtx, s32 unlockCountWord) {
    char buf[0x40];
    s32 i;

    for (i = 0; i < 0x11; i++) {
        s32 locked;
        LayerRec *obj;
        s32 row;
        s32 col;
        s32 str;

        sprintf(buf, "l_%02ld", i);
        if ((g_engine_game_state.alt_mode_flag == 0) && (i == 0xC)) {
            *(s32 *)buf = *(const s32 *)"l_12b";
            *(u16 *)(buf + 4) = *(const u16 *)("l_12b" + 4);
        }
        locked = unlockCountWord < i;
        if (!locked) {
            pItems[i].u.a.icon_page = text_page_record_assemble(buf, 2, 0x20, 0x40, 0x60, 0x40);
        } else {
            pItems[i].u.a.icon_page = text_page_record_assemble(buf, 5, 0x30, 0x40, 0x60, 0x40);
        }
        pItems[i].u.a.active = 0;
        pItems[i].u.a.scale = 1.0f;
        obj = text_object_alloc_init(0x30, 1, -8, 0xC);
        pItems[i].u.a.text_obj = obj;
        obj->alpha = 0xFA;
        col = i % 5;
        row = i / 5;
        pItems[i].u.a.x = ((f32)col * 0.175f) + 0.14f;
        pItems[i].u.a.y = ((f32)row * 0.395f) + 0.12f;
        if (!locked) {
            str = str_table_get(i + 0x11);
        } else {
            str = (s32)"???";
        }
        text_string_layout_build(((u32)str), 0.0f, 0.0f, pTextCtx, pItems[i].u.a.text_obj, 0x11);
    }
}

/* --- member 2: level_grid_icons_update --- */


void level_grid_icons_update(CanvasCtx *pLayerHolder, LevelGridItem *pMenuItems, s32 itemCountWord, f32 brightnessFloat)
{
  s32 i;
  LayerRec *pNewLayerRec;
  s32 row;
  s32 savedFlagsWord;
  int gridColWord;
  for (i = 0; i < 17; i++)
  {
    if ((i != 16) || (level_grid_has_16_levels_flag != 0))
    {
      LevelGridItem *item = &pMenuItems[i];
      LayerRec *layer = F5_PTR(LayerRec, ((TextPageObj *)item->u.g.page_record_or_text_page_obj_ptr)->layer);
      f32 alpha;
      gridColWord = i % 5;
      row = i / 5;
      layer->pos_x = (f32) ((gridColWord * 90) - 224);
      layer->pos_y = (f32) ((row * 88) - 160);
      layer->scale_x = item->u.g.alpha * 0.8f;
      layer->scale_y = item->u.g.alpha;
      layer->pos_x -= (layer->scale_x - 0.8f) * 48.0f;
      layer->pos_y -= (layer->scale_y - 1.0f) * 32.0f;
      alpha = (item->u.g.alpha - 1.0f) * 2.0f;
      alpha = (alpha * 0.7f) + 0.3f;
      alpha *= 255.0f;
      if (i <= itemCountWord)
      {
        savedFlagsWord = layer->flags;
        if (alpha < 255.0f)
        {
          layer->flags |= 0x402;
        }
        else
        {
          layer->flags = savedFlagsWord | 0x2;
        }
        {
          f32 t = item->u.g.alpha - 1.0f;
          f32 base_r = 240.0f;
          s32 r = (s32) ((t * 32.0f) + base_r);
          f32 base_g = 224.0f;
          s32 g = (s32) ((t * 64.0f) + base_g);
          f32 base_b = 208.0f;
          s32 b = (s32) ((t * 96.0f) + base_b);
          layer->r = (u8) (((f32) r) * brightnessFloat);
          layer->g = (u8) (((f32) g) * brightnessFloat);
          layer->b = (u8) (((f32) b) * brightnessFloat);
          layer->a = (u8) alpha;
        }
      }
      else
      {
        layer->flags |= 0x402;
        layer->r = (u8) (brightnessFloat * 32.0f);
        layer->g = (u8) (brightnessFloat * 32.0f);
        layer->b = (u8) (brightnessFloat * 32.0f);
        layer->a = 0x50;
      }
      if (i == menu_cursor_col_w)
      {
        item->u.g.timer += frame_dt * 8.5f;
        if (item->u.g.timer > 50.0f)
        {
          item->u.g.timer = 50.0f;
        }
      }
      else
      {
        item->u.g.timer -= frame_dt * 3.0f;
        if (item->u.g.timer < (-50.0f))
        {
          item->u.g.timer = -50.0f;
        }
      }
      item->u.g.alpha += item->u.g.timer * frame_dt;
      item->u.g.alpha = (item->u.g.alpha < 1.0f) ? (1.0f) : ((item->u.g.alpha > 1.4f) ? (1.4f) : (item->u.g.alpha));
      if (item->u.g.alpha == ((float) 1.0f))
      {
        LayerRec *prev = F5_PTR(void, pLayerHolder->layer_head);
        pNewLayerRec = layer;
        pLayerHolder->layer_head = (u32)pNewLayerRec;
        layer->next = (u32)prev;
      }
    }
  }

}
/* --- member 3: level_grid_text_update --- */


void level_grid_text_update(CanvasCtx *holder, LevelGridItem *items, f32 phase, s32 unused, f32 alpha) {
    s32 r;
    s32 g;
    s32 b;
    s32 i;
    s32 a_val;
    f32 t;
    f32 sc;
    LayerRec *obj;
    LayerRec *prev;

    for (i = 0; i < 0x11; i++) {
        if (i != 0x10 || level_grid_has_16_levels_flag != 0) {
            obj = items[i].u.a.text_obj;
            t = (math_ease_in_out_quad((2.0f * (items[i].u.a.scale - 1.0f)) * 1.25f) * 0.8f) + 0.2f;
            a_val = (s32)(t * 255.0f);
            if (i == menu_cursor_col_w) {
                sine_ramp_triple_compute(&r, &g, &b, phase);
            } else {
                r = (s32)((t * 80.0f) + 170.0f);
                g = (s32)((t * 120.0f) + 130.0f);
                b = (s32)((t * 160.0f) + 90.0f);
            }
            obj->r = (u8)(u32)((f32)r * alpha);
            obj->g = (u8)(u32)((f32)g * alpha);
            obj->b = (u8)(u32)((f32)b * alpha);
            obj->a = (u8)a_val;
            sc = ((2.0f * (items[i].u.a.scale - 1.0f)) * 0.304f) + 1.0f;
            obj->scale_y = sc;
            obj->scale_x = sc;
            obj_scaled_float_pair_store(items[i].u.a.text_obj, items[i].u.a.x, items[i].u.a.y + ((items[i].u.a.scale - 1.0f) * 0.13f));
            prev = F5_PTR(void, holder->layer_head);
            holder->layer_head = (u32)obj;
            obj->next = (u32)prev;
        }
    }
}

/* --- member 4: level_select_detail_panel_init --- */


void level_select_detail_panel_init(LevelSelectPanelCtx *pPanelCtx, s32 texmatLinkWordA, s32 texmatLinkWordB) {
    char buf[0x40];
    s32 i;
    u16 *p0;

    u8 (*p1)[0xA];
    CaptionRec *rec;

    mem_zero_dcache(pPanelCtx, 0x1CC);
    pPanelCtx->head_layout.layout_w = text_object_alloc_init(0x40, 1U, -8, 0xC);
    pPanelCtx->score_layout.layout_w = text_object_alloc_init(0x40, 1U, -8, 0xC);
    for (i = 0; i < 0xC; i++) {
        sprintf(buf, "tr_%02ld", i);
        pPanelCtx->tex_ids[i] = (u16)tex_desc_load_register(buf, 0, 0);
    }

    i = 0;
    rec = &pPanelCtx->panel_obj_u.obj_rec_c4;
    do {
        void *res;
        sprintf(buf, g_level_sel_wrld_path_fmt, i);
        res = res_load_by_name(buf);
        if (res != 0) {
            c_memcpy(pPanelCtx->tex_idx_map[i], (u8 *)res + 0x124, 0xA);
            heap_free(res);
        } else {
            mem_fill_byte_fast(pPanelCtx->tex_idx_map[i], 7, 0xA);
        }
        i++;
    } while (i < 0x11);

    rec->count = 0xA;
    rec->h = 1;
    rec->flags = 0xA93;
    F5_PTR_STORE(&rec->tiles, void, pPanelCtx->tiles);
    F5_PTR_STORE(&rec->coords, void, pPanelCtx->coords);
    rec->shadow_dx = -0xE;
    rec->shadow_dy = 0x12;
    rec->alpha = 0xFF;
    rec->sx = 0.7f;
    rec->sy = 0.8f;
    rec->x = -24.0f;
    rec->y = 135.0f;
    level_select_treasures_panel_update(pPanelCtx, texmatLinkWordA, texmatLinkWordB);
}

/* --- member 5: level_select_score_panel_build --- */


void level_select_score_panel_build(LevelSelectPanelCtx *pScorePanel, s32 glyphCtxWord) {
    char buf[0x40];
    s32 total;
    LayerRec *s;
    u16 *tbl;
    s32 i;

    total = total_treasure_points_calc();
    if (total == 2000) {
        sprintf(buf, "%s %s!", str_table_get(0x4F), str_table_get(0x51));
    } else if (total == 0) {
        sprintf(buf, "%s %s", str_table_get(0x45), str_table_get(0x51));
    } else {
        sprintf(buf, "%s %ld %s", str_table_get(0x52), total, str_table_get(0x51));
    }

    text_string_layout_build(buf, 0.455f, 1.365f, glyphCtxWord, pScorePanel->score_layout.layout, 0x12);
    obj_scaled_float_pair_store(pScorePanel->score_layout.layout, 0.455f, 1.365f);

    (F5_PTR_LOAD(&pScorePanel->score_layout.layout, Layout))->scale_y = 1.3f;
    (F5_PTR_LOAD(&pScorePanel->score_layout.layout, Layout))->scale_x = 1.3f;

    pScorePanel->tex_iq_gr = tex_desc_load_register("iq_gr", 0, 0);
    pScorePanel->tex_iq_g1 = tex_desc_load_register("iq_g1", 0, 0);
    pScorePanel->tex_iq_g2 = tex_desc_load_register("iq_g2", 0, 0);

    s = &pScorePanel->grade_layer.layer_rec;
    s->tile_table = (u32)&pScorePanel->tex_iq_gr;
    s->h = 1;
    s->w = 1;
    s->flags = 3;
    pScorePanel->grade_tile1_x = 0x40;
    s->scale_x = 1.61f;
    s->scale_y = 1.55f;
    s->pos_x = -24.0f;
    s->pos_y = 159.0f;

    s = &pScorePanel->grade_layer2.layer_rec;
    s->w = 2;
    s->h = 1;
    s->shadow_dx = -0x18;
    s->shadow_dy = 0x18;
    s->alpha = 0x80;
    s->tile_table = (u32)&pScorePanel->tex_iq_g1;
    s->coords = (u32)&pScorePanel->grade_tile0_x;
    s->scale_x = 1.61f;
    s->scale_y = 1.55f;
    s->pos_x = -24.0f;
    s->pos_y = 159.0f;
    s->flags = 0x293;

    tbl = texmat_link_consumer_b(pScorePanel->tex_iq_gr);
    for (i = (s32)((f32)total / 7.87f); i < 0xFF; i++) {
#ifdef PC_PORT
        tbl[i] &= (u16)~0x0100U;
#else
        tbl[i] &= ~1;
#endif
    }
}

/* --- member 6: level_select_treasures_panel_update --- */
/* imp_v102: prof=gcc295_fpfix_o2_r4k_cop1_gas0 ex=484/492 dw=16 */


void level_select_treasures_panel_update(LevelSelectPanelCtx *pTexmatCtx, s32 textCtxWord, s32 texBitmaskWord) {
    char buf[0x80];

    s32 x = 0;
    s32 i;
    s32 count;
    s32 s0;
    s32 s1;
    s32 s2;
    LayerRec *obj;

    for (i = 0; i < 10; i++) {
        u16 idx = pTexmatCtx->tex_ids[pTexmatCtx->tex_idx_map[texBitmaskWord][i]];
        u16 mat_id;
        InstRec *rec;
        u8 w;
        u8 h;
        s32 next_x;
        pTexmatCtx->tiles[i] = idx;
        if (level_treasure_is_found(texBitmaskWord, i) == 0) {
            pTexmatCtx->tiles[i] |= 0x4000;
        }
        mat_id = ((TexMatEntry *)texmat_table)[idx].mat_id;
        {
            u32 base = inst_rec_tbl;
            rec = (InstRec *)(mat_id * sizeof(InstRec) + base);
        }
        w = rec->w;
        h = rec->h;
        next_x = x + 4;
        pTexmatCtx->coords[i].x = (s16)x;
        x = (s16)(w + next_x);
        pTexmatCtx->coords[i].y = -h;
    }

    count = level_treasures_found_count(texBitmaskWord);
    s0 = str_table_get(count + 0x45);
    s1 = str_table_get(count >= 2 ? 0x55 : 0x54);
    s2 = str_table_get(0x50);
    sprintf(buf, "%s %s %s%c", s0, s1, s2, count == 10 ? 0x21 : 0);
    text_string_layout_build(buf, 0.0f, 0.0f, textCtxWord, pTexmatCtx->head_layout.layout, 0x12);
    obj = pTexmatCtx->head_layout.layout;
    obj->scale_y = 1.3f;
    obj->scale_x = 1.3f;
    obj_scaled_float_pair_store(obj, 0.455f, 1.165f);
}
