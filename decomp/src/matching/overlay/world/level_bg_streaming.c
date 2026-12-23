/* MATCHING TIER-1 GROUP TU (7 fns): inst_rec_table_allocator + level_load_bg_streamer + level_bg_stream_task + tile_worker_task_destroy_free + sel_index_node_queue_post + sel_queue_pending_flag_get + caption_quoted_entry_program
   union 0x410a9510..0x410aa2a0 (3472 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"

/* --- member 0 (head): inst_rec_table_allocator --- */
/* wave79: exact=2792/2812B (+1452B) op=2804/2812B dist=99.59% dw=51 | gcc295_fpfix_o2_r4k_asn64 */
/* @rodata_f32 0x3a83126f=kLevelBgStreaming_MsecToSecScale 0x3eb33333=kRodata_inst_rec_table_allocator_0p35_f32 0x3f000000=kRodata_inst_rec_table_allocator_half_f32_e,kRodata_inst_rec_table_allocator_half_f32,kRodata_inst_rec_table_allocator_half_f32_b,kRodata_inst_rec_table_allocator_half_f32_c,kRodata_inst_rec_table_allocator_half_f32_d 0x3f800000=kRodata_inst_rec_table_allocator_one_f32,kRodata_inst_rec_table_allocator_one_f32_b,kRodata_inst_rec_table_allocator_one_f32_c 0x3f8ccccd=kRodata_inst_rec_table_allocator_1p1_f32 0x3fc00000=kRodata_inst_rec_table_allocator_1p5_f32 0x41f00000=kRodata_inst_rec_table_allocator_30_f32 0x431b0000=kRodata_inst_rec_table_allocator_155_f32 0x434f0000=kRodata_inst_rec_table_allocator_207_f32 0x43660000=kRodata_inst_rec_table_allocator_230_f32 0x4f000000=kLevelBgStreaming_UintToFloatBias,kRodata_inst_rec_table_allocator_two31_f32,kRodata_inst_rec_table_allocator_two31_f32_b */


extern f32 get_frame_delta_time(void);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32 arg0);
extern void dl_segment_begin(CanvasCtx *arg0);
extern s32 dc0_retry_wait(void);
extern void color_rgb_bytes_store(s32 r, s32 g, s32 b);
extern void dl_clear_pass_enable_set(s32 arg0);
extern void dl_append_rect_arg_b_set(s32 arg0);
extern void dl_append_rect_arg_a_set(s32 arg0);
extern void render_state_operand_a_select_from_table(s32 arg0);
extern void render_state_operand_b_select_from_table(s32 arg0);
extern void sndSilence(void);
extern s32 sndFXStartEx(s32 a0, s32 a1, s32 a2, s32 a3);
extern void pad_edge_filter_per_channel(void);
extern s32 input_pressed_buttons(s32 port);
extern void *zero_arg_heap_free_leaker(s32 a0, s32 a1);
extern void audio_seq_preload(void *ctx, s32 track);
extern void audio_seq_unload(void *ctx, s32 track);
extern void audio_seq_play(void *ctx, s32 track, s32 vol);
extern void audio_seq_stop(void *ctx, s32 track);
extern void audio_seq_fade_volume(void *ctx, s32 track, s32 ch, f32 sec);
extern MeshBatchPoolHdr *text_page_record_assemble(void *name, s32 a1, s16 a2, s16 a3, s16 a4, s16 a5);
extern void frontend_canvas_init(s32 a0, CanvasCtx *a1);
extern void scene_teardown_sync(CanvasCtx *a0);
extern MenuPage *title_menu_page_build(u8 id);
extern void title_menu_items_animate(MenuPage *page, f32 alpha, u8 changed, u8 flag);
extern void title_caption_pools_init(void);
extern s32 layer_pool_handle_get(void);
extern void level_bg_stream_task();
extern void tile_worker_task_destroy_free();
extern void sel_index_node_queue_post();
extern u8 sel_queue_pending_flag_get();
extern void caption_quoted_entry_program();

extern ModeGfxCfg canvas_display_mode_cfg_block;
extern u32 chan4_driver_ctx_ptr;
extern f32 frame_dt;
extern s32 g_game_options_flags;
extern u32 ctx_queue_slot_ptr;
extern u32 caption_page_rec_w;
extern s32 g_concept_team_bg_name;
extern s32 g_concept_zero_bg_name;

extern void mem_zero_dcache(void *, s32);
extern u16 *blocking_acquire_wrapper(s32);
extern void sprintf(char *, const char *, u16);
extern void heap_free(u16 *);
extern s32 level_bg_heap_request_ptr;
extern const char g_concept_backdrop_path_fmt[];
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern u8 level_bg_request_pending_flag;
extern s32 engine_task_alloc_thunk();
extern s32 engine_task_start();
extern s32 msgq_heap_init();
extern s32 tile_worker_task_obj_w;
extern s32 g_concept_stream_task_name;
extern void engine_task_destroy(s32);
extern void *heap_alloc();
extern s32 sync_release_pair_post();
extern s32 fmt_snprintf();
extern s32 title_menu_labels_layout();
extern F5Ptr32 g_cutscene_quoted_titles[];
extern char g_cutscene_quoted_title_buf[];
extern s32 g_concept_quoted_title_fmt;

void inst_rec_table_allocator(u8 altTableSelFlag) {
    CanvasCtx canvas;
    MenuPage *page;
    LayerRec *node;
    MeshBatchPoolHdr *caprec;
    u32 mode;
    s32 img_idx;
    s32 done;
    s32 exiting;
    s32 sel_track;
    s32 cur_track;
    s32 next_page;
    s32 pending_track;
    u32 sub_state;
    f32 fade;
    f32 switch_timer;
    f32 menu_alpha;
    f32 prev_alpha;
    f32 img_timer;

    frontend_canvas_init(8, &canvas);
    level_bg_stream_task();
    render_state_operand_a_select_from_table(0);
    render_state_operand_b_select_from_table(0);
    color_rgb_bytes_store(0, 0, 0);
    dl_clear_pass_enable_set(0);
    dl_append_rect_arg_a_set(1);
    dl_append_rect_arg_b_set(0);

    caprec = text_page_record_assemble(altTableSelFlag ? (void *)&g_concept_team_bg_name : (void *)&g_concept_zero_bg_name, 2, 0x40, 0x20, 0, 0);
    caption_page_rec_w = (u32)caprec;
    mode = 0;
    img_idx = 0;
    done = 0;
    exiting = 0;
    sel_track = 0x82;
    fade = 0.0f;
    node = F5_PTR(LayerRec, caprec->count);
    node->pos_x = (f32)(-((s16)canvas_display_mode_cfg_block.w) / 2);
    switch_timer = 0.0f;
    node->pos_y = (f32)(-((s16)canvas_display_mode_cfg_block.h) / 2);
    node->flags |= 2;
    title_caption_pools_init();

    menu_alpha = 0.0f;
    page = title_menu_page_build(6);
    if (altTableSelFlag != 0) {
        sel_track = 0x43;
    }
    cur_track = sel_track;
    prev_alpha = 0.0f;
    img_timer = 0.0f;
    next_page = 0;
    sub_state = 0;
    pending_track = 0;
    audio_seq_preload( (void *)ctx_queue_slot_ptr, sel_track);
    audio_seq_play( (void *)ctx_queue_slot_ptr, sel_track, 0x5A);

    for (;;) {
        frame_dt = get_frame_delta_time();
        pad_records_pump();
        pad_edge_filter_per_channel();
        dc0_retry_wait();
        canvas.layer_head = 0;
        F5_PTR_STORE(&canvas.layer_rec_ptr, LayerRec, NULL);
        canvas.draw_list_head = 0;

        if (altTableSelFlag != 0) {
            if (exiting == 0) {
                fade += frame_dt * 0.5f;
                if (fade > 1.0f) {
                    fade = 1.0f;
                }
            } else {
                fade -= frame_dt * 0.5f;
                if (fade < 0.0f) {
                    break;
                }
            }
            if ((exiting == 0) && (input_pressed_buttons(0) & (A_BUTTON | B_BUTTON | START_BUTTON))) {
                sndFXStartEx(0x16A, 0x50, 0x40, 0);
                audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, cur_track, 0, 1.0f);
                exiting = 1;
            }
        } else {
            switch (mode) {
            case EXTRAS_MODE_MENU:
                if (((done != 0) | (switch_timer > 0.0f)) == 0) {
                    prev_alpha = menu_alpha;
                    menu_alpha += frame_dt;
                    if (menu_alpha > 1.0f) {
                        menu_alpha = 1.0f;
                    }
                    if (menu_alpha >= 1.0f) {
                        u8 old_sel = page->sel;
                        if (input_pressed_buttons(0) & (F5_PAD_RIGHT | F5_PAD_DOWN)) {
                            do {
                                page->sel++;
                                if (page->sel == page->count) {
                                    page->sel = 0;
                                }
                            } while (!((page->mask >> page->sel) & 1) || (page->items[page->sel] == 0) || (page->items[page->sel] == 8));
                        }
                        if (input_pressed_buttons(0) & (F5_PAD_LEFT | F5_PAD_UP)) {
                            do {
                                page->sel--;
                                if (page->sel == 0xFF) {
                                    page->sel = page->count - 1;
                                }
                            } while (!((page->mask >> page->sel) & 1) || (page->items[page->sel] == 0) || (page->items[page->sel] == 8));
                        }
                        if (page->sel != old_sel) {
                            sndFXStartEx(0x16C, 0x50, 0x40, 0);
                            page->anim_state = 0;
                            page->anim_timer = 0.5f;
                        }
                        if ((input_pressed_buttons(0) & (B_BUTTON | L_TRIG)) && ((page->id == 6) || (page->parent_id != page->id))) {
                            if (page->id == 6) {
                                goto exit_menu;
                            }
                            next_page = page->parent_id;
                            sndFXStartEx(0x16A, 0x50, 0x40, 0);
                            goto set_mode_1;
                        } else if (input_pressed_buttons(0) & (A_BUTTON | START_BUTTON)) {
                            switch (page->items[page->sel]) {
                            case TITLE_ACT_BACK:
                                if (page->id == 6) {
exit_menu:
                                    audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, cur_track, 0, 1.0f);
                                    exiting = 1;
                                }
                                sndFXStartEx(0x16A, 0x50, 0x40, 0);
                                next_page = page->parent_id;
                                goto set_mode_1;
                            case TITLE_ACT_OPEN_PAGE:
                                next_page = page->sub_ids[page->sel];
                                if ((next_page == 7) && !(g_game_options_flags & 0x10)) {
                                    sndFXStartEx(0x2F5, 0x50, 0x40, 0);
                                } else {
                                    sndFXStartEx(0x1AA, 0x41, 0x40, 0);
set_mode_1:
                                    mode = 1;
                                }
                                break;
                            case TITLE_ACT_ANCIENT_ART:
                                if (!(g_game_options_flags & 0x20)) {
                                    sndFXStartEx(0x2F5, 0x50, 0x40, 0);
                                } else {
                                    sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                                    img_timer = 0.0f;
                                    mode = 2;
                                    sub_state = 0;
                                }
                                break;
                            case TITLE_ACT_CONCERT_PREV:
                                sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                                sel_track--;
                                if (sel_track == 0) {
                                    sel_track = 0x8A;
                                }
                                caption_quoted_entry_program(page, sel_track);
                                break;
                            case TITLE_ACT_CONCERT_NEXT:
                                sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                                sel_track++;
                                if (sel_track == 0x8B) {
                                    sel_track = 1;
                                }
                                caption_quoted_entry_program(page, sel_track);
                                break;
                            case TITLE_ACT_CONCERT_PLAY:
                                if (switch_timer == 0.0f) {
                                    pending_track = sel_track;
                                    audio_seq_fade_volume( (void *)ctx_queue_slot_ptr, cur_track, 0, 1.0f);
                                    switch_timer = 0.001f;
                                    sndFXStartEx(0x1AA, 0x41, 0x40, 0);
                                }
                                break;
                            }
                        }
                    }
                }
                break;

            case EXTRAS_MODE_PAGE_TRANSITION:
                if (exiting != 0) {
                    fade -= frame_dt;
                    if (fade < 0.0f) {
                        fade = 0.0f;
                    }
                }
                menu_alpha -= frame_dt;
                if (menu_alpha < 0.0f) {
                    menu_alpha = 0.0f;
                    if (exiting != 0) {
                        done = 1;
                    }
                    title_menu_page_build(next_page & 0xFF);
                    if (next_page == 7) {
                        caption_quoted_entry_program(page, cur_track);
                    }
                    mode = 0;
                }
                break;

            case EXTRAS_MODE_GALLERY:
                menu_alpha -= frame_dt;
                if (menu_alpha < 0.0f) {
                    menu_alpha = 0.0f;
                }
                switch (sub_state) {
                case GALLERY_STATE_DISPLAY:
                    fade += frame_dt * 0.5f;
                    if (fade > 1.0f) {
                        fade = 1.0f;
                    }
                    img_timer += frame_dt;
                    if ((img_timer > 30.0f) || (input_pressed_buttons(0) & (F5_PAD_LEFT | F5_PAD_RIGHT))) {
                        if (input_pressed_buttons(0) & (F5_PAD_LEFT | F5_PAD_RIGHT)) {
                            sndFXStartEx(0x16C, 0x50, 0x40, 0);
                        }
                        if (!(input_pressed_buttons(0) & F5_PAD_LEFT)) {
                            img_idx++;
                            if (img_idx >= 13) {
                                img_idx = 0;
                            }
                        } else {
                            img_idx--;
                            if (img_idx < 0) {
                                img_idx = 12;
                            }
                        }
                        sub_state = 1;
                    } else if (input_pressed_buttons(0) & (B_BUTTON | L_TRIG)) {
                        sub_state = 2;
                    }
                    break;
                case GALLERY_STATE_LOAD_NEXT:
                    if (fade > 0.0f) {
                        fade -= frame_dt * 0.5f;
                        if (fade < 0.0f) {
                            fade = 0.0f;
                            sel_index_node_queue_post(img_idx);
                        }
                    }
                    if ((sel_queue_pending_flag_get() != 0) && (fade == 0.0f)) {
                        img_timer = 0.0f;
                        sub_state = 0;
                    }
                    break;
                case GALLERY_STATE_EXIT:
                    fade -= frame_dt * 1.5f;
                    if (fade < 0.35f) {
                        fade = 0.35f;
                        mode = 0;
                    }
                    break;
                }
                break;
            }

            if (done != 0) {
                break;
            }
            if (switch_timer > 0.0f) {
                switch_timer += frame_dt;
                if (switch_timer > 1.1f) {
                    audio_seq_stop( (void *)ctx_queue_slot_ptr, cur_track);
                    audio_seq_unload( (void *)ctx_queue_slot_ptr, cur_track);
                    switch_timer = 0.0f;
                    sndSilence();
                    cur_track = pending_track;
                    audio_seq_preload( (void *)ctx_queue_slot_ptr, cur_track);
                    audio_seq_play( (void *)ctx_queue_slot_ptr, cur_track, 0x5A);
                }
            }
            title_menu_items_animate(page, menu_alpha, menu_alpha != prev_alpha, 0);
            if ((cur_track == sel_track) && (page->sel != 1) && (page->id == 7)) {
                CaptionRec *p = &F5_PTR(CaptionRec, ((CaptionCtx *)chan4_driver_ctx_ptr)->recs)[1];
                p->r = 0xFF;
                p->g = 0xFF;
                p->b = 0xFF;
            }
            canvas.layer_head = zero_arg_heap_free_leaker(layer_pool_handle_get(), -1);
        }

        dl_clear_pass_enable_set(fade == 0.0f);
        {
            MeshBatchPoolHdr *caprec2 = (MeshBatchPoolHdr *)caption_page_rec_w;
            LayerRec *n = F5_PTR(LayerRec, caprec2->count);
            LayerRec *prev;
            n->r = (u32)(fade * 230.0f);
            n->g = (u32)(fade * 207.0f);
            n->b = (u32)(fade * 155.0f);
            n->a = 0xFF;
            prev = F5_PTR(LayerRec, canvas.layer_rec_ptr);
            F5_PTR_STORE(&canvas.layer_rec_ptr, LayerRec, n);
            n->next = (u32)prev;
        }
        ring_cursor_zeroer();
        dl_segment_begin(&canvas);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    }

    tile_worker_task_destroy_free();
    scene_teardown_sync(&canvas);
}
/* --- member 1: level_load_bg_streamer --- */


void level_load_bg_streamer(void) {
    char path[64];
    JpegOpenCfg cfg;
    u32 info_buf;
    s32 area;
    s32 count;
    u16 *req;
    u32 ctx;
    u32 i;

    mem_zero_dcache(&cfg, 0x20);
    cfg.w = 0x40;
    cfg.h = 0x20;
    cfg.color_fmt = 2;
    area = ((s16)canvas_display_mode_cfg_block.w) * ((s16)canvas_display_mode_cfg_block.h);
    count = area / 0x800;
    while (1) {
        req = blocking_acquire_wrapper(level_bg_heap_request_ptr);
        sprintf(path, g_concept_backdrop_path_fmt, *req);
        ctx = jpeg_open(path, &cfg, (u8 *)&info_buf);
        for (i = 0; i < (u32)count; i++) {
            u32 off = ((BgTileTexMatEntry *)texmat_table)[F5_PTR(u16, F5_PTR(CaptionLayer, ((TextPageObj *)caption_page_rec_w)->layer)->tile_ids)[i]].inst_idx * sizeof(InstRec);
            u32 data = (*(InstRec *)&((u8 *)inst_rec_tbl)[off]).tex_off;
            jpeg_decode_tile(ctx, data, 1U);
        }
        jpeg_destroy_context(ctx);
        heap_free(req);
        level_bg_request_pending_flag = 1;
    }
}
/* --- member 2: level_bg_stream_task --- */

void level_bg_stream_task(void) {
    s32 t;
    level_bg_request_pending_flag = 1;
    level_bg_heap_request_ptr = msgq_heap_init(0x10);
    t = engine_task_alloc_thunk(4, 0x1000, 5, &level_load_bg_streamer, &g_concept_stream_task_name);
    tile_worker_task_obj_w = t;
    engine_task_start(t);
}

/* --- member 3: tile_worker_task_destroy_free --- */


void tile_worker_task_destroy_free(void) {
  engine_task_destroy(tile_worker_task_obj_w);
  heap_free(((u32)level_bg_heap_request_ptr));
  return;
}

/* --- member 4: sel_index_node_queue_post --- */

void sel_index_node_queue_post(s32 arg_sel_index_1)

{
  u16 *node_ptr;
  u32 queue_tail_val;
  
  level_bg_request_pending_flag = 0;
  node_ptr = (u16 *)heap_alloc(0xc,0);
  queue_tail_val = level_bg_heap_request_ptr;
  *node_ptr = arg_sel_index_1;
  sync_release_pair_post(queue_tail_val,node_ptr);
  return;
}

/* --- member 5: sel_queue_pending_flag_get --- */

u8 sel_queue_pending_flag_get(void)

{
  return level_bg_request_pending_flag;
}

/* --- member 6: caption_quoted_entry_program --- */

void caption_quoted_entry_program(MenuPage *page, s32 entry_index)
{
  fmt_snprintf(g_cutscene_quoted_title_buf, &g_concept_quoted_title_fmt, g_cutscene_quoted_titles[entry_index]);
  page->title_str = (u32)g_cutscene_quoted_title_buf;
  title_menu_labels_layout(page, 7, 0);
}
