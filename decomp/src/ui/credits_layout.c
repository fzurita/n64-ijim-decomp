/* MATCHING TIER-1 GROUP TU (6 fns): credits_screen_run + credits_ctx_alloc_init + credits_state_step + layout_credits_captions + credits_scroll_lines_update + credits_scroll_buffers_alloc
   union 0x41099310..0x4109a480 (4464 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "musyx_types.h"
#include "types.h"

typedef enum CreditsScreenState {
    CREDITS_SCREEN_ACTIVE   = 0,
    CREDITS_SCREEN_FADE_OUT = 1
} CreditsScreenState;

typedef enum CreditsStepState {
    CREDITS_STEP_LAYOUT_PAGE = 0,
    CREDITS_STEP_FADE_IN     = 1,
    CREDITS_STEP_HOLD        = 2,
    CREDITS_STEP_FADE_OUT    = 3,
    CREDITS_STEP_SCROLL      = 4
} CreditsStepState;

/* --- member 0 (head): credits_screen_run --- */


extern void frontend_canvas_init(s32 mode_idx, CanvasCtx *canvas);
extern void render_state_operand_a_select_from_table(s32 arg0);
extern void render_state_operand_b_select_from_table(s32 arg0);
extern u32 *fade_record_create(u16);
extern TextPageObj *texture_loader_main(const char *name, s32 tile_w, s32 tile_h, u8 flag_hi);
extern void record_dl_handoff(void *arg0, LayerRec *arg1, u8 arg2);
extern CaptionStepObj * credits_ctx_alloc_init();
extern void audio_seq_preload(void *, s32);
extern void audio_seq_play(void *, s32, s32);
extern void dc0_retry_wait(void);
extern void *zero_arg_heap_free_leaker(void *arg0, s32 arg1);
extern void ring_cursor_zeroer(void);
extern void dl_segment_begin(CanvasCtx *arg0);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8 mode);
extern f32 get_frame_delta_time(void);
extern s32 pad_records_pump(void);
extern void pad_edge_filter_per_channel(void);
extern void credits_state_step(CaptionStepObj *pCaptionObj, f32 fadeScaleFloat, f32 deltaTimeFloat);
extern s32 input_pressed_buttons(s32 arg0);
extern void audio_seq_fade_volume(void *, s32, s32, f32);
extern f32 math_ease_in_out_quad(f32 t);
extern void layer_record_dispatch(void *, void *, u8);
extern void scene_teardown_sync(CanvasCtx *arg0);

extern f32 frame_dt;
extern u32 ctx_queue_slot_ptr;
extern u8 g_credits_skip_or_done_flag;
extern u32 fade_anim_cell_w;
extern s32 g_credits_fade_layer_ctx;
extern u32 fade_rec_cell_w;

extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache(void *, s32);
extern void mint_handle_table_entries(s32, u16, u16, u16);
extern void caption_bank_enqueue_layers(u16, u8);
extern F5Ptr32 g_caption_ctx_table[4];
extern F5ColorRGBA tween_target_red_b;
extern s32 fade_layer_work_ptr_value;
extern s32 layout_credits_captions();
extern void credits_scroll_buffers_alloc();
extern s32 credits_scroll_lines_update(CaptionStepObj *pSpriteCtx, f32 frameDeltaFloat);
extern void read_desc_caption_records(s32 arg0, s32 arg1, s32 arg2);
extern f32 caption_record_scale_centered(u16, u16, f32);
extern void * dispatch_caption_records(u16, s32, u16, f32, f32);
extern void caption_metrics_configure(u8, s16, s16);

void credits_screen_run(u8 allowInputSkipFlag) {
    CanvasCtx canvas;
    f32 maskFadeT;
    f32 creditsAlpha;
    void *caption;
    s32 state;
    s32 done;

    frontend_canvas_init(2, &canvas);
    render_state_operand_a_select_from_table(0);
    render_state_operand_b_select_from_table(0);
    g_credits_fade_layer_ctx = fade_record_create(0x40);
    fade_rec_cell_w = fade_record_create(8);
    fade_anim_cell_w = (u32)texture_loader_main("medal_sh", 0x40, 0x40, 1)->layer;
    creditsAlpha = 1.0f;
    ((LayerRec *)fade_anim_cell_w)->flags |= 0x02400003;
    ((LayerRec *)fade_anim_cell_w)->r = 0;
    ((LayerRec *)fade_anim_cell_w)->g = 0;
    ((LayerRec *)fade_anim_cell_w)->b = 0;
    ((LayerRec *)fade_anim_cell_w)->a = 0xFF;
    record_dl_handoff((void *)fade_rec_cell_w, (LayerRec *)fade_anim_cell_w, 0xF);
    done = 0;
    state = 0;
    maskFadeT = 1.0f;
    caption = credits_ctx_alloc_init();
    audio_seq_preload((void *)ctx_queue_slot_ptr, 0x82);
    audio_seq_play((void *)ctx_queue_slot_ptr, 0x82, 0x5A);
    g_credits_skip_or_done_flag = 0;
    do {
        frame_dt = get_frame_delta_time();
        pad_records_pump();
        pad_edge_filter_per_channel();
        switch (state) {
        case CREDITS_SCREEN_ACTIVE:
            maskFadeT -= frame_dt * 1.5f;
            if (maskFadeT < 0.0f) {
                maskFadeT = 0.0f;
            }
            credits_state_step(caption, creditsAlpha, frame_dt);
            if (allowInputSkipFlag != 0) {
                if (input_pressed_buttons(0) & (A_BUTTON | START_BUTTON)) {
                    g_credits_skip_or_done_flag = 1;
                }
            }
            if (g_credits_skip_or_done_flag != 0) {
                audio_seq_fade_volume((void *)ctx_queue_slot_ptr, 0x82, 0, 0.8f);
                state = 1;
            }
            break;
        case CREDITS_SCREEN_FADE_OUT:
            creditsAlpha -= frame_dt;
            if (creditsAlpha < 0.0f) {
                creditsAlpha = 0.0f;
                done = 1;
            }
            credits_state_step(caption, creditsAlpha, frame_dt);
            break;
        }
        if (maskFadeT > 0.05f) {
            f32 scale = math_ease_in_out_quad(maskFadeT) * 3.2f;
            f32 pos = scale * -128.0f;
            ((LayerRec *)fade_anim_cell_w)->scale_y = scale;
            ((LayerRec *)fade_anim_cell_w)->scale_x = scale;
            ((LayerRec *)fade_anim_cell_w)->pos_y = pos;
            ((LayerRec *)fade_anim_cell_w)->pos_x = pos;
        }
        layer_record_dispatch((void *)fade_rec_cell_w, (LayerRec *)fade_anim_cell_w, maskFadeT > 0.05f);
        if (done == 1) {
            break;
        }
        dc0_retry_wait();
        canvas.layer_rec_ptr = zero_arg_heap_free_leaker(((u32)g_credits_fade_layer_ctx), -1);
        canvas.layer_head = (u32)zero_arg_heap_free_leaker((void *)fade_rec_cell_w, -1);
        ring_cursor_zeroer();
        dl_segment_begin(&canvas);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    } while (1);
    scene_teardown_sync(&canvas);
}
/* --- member 1: credits_ctx_alloc_init --- */


CaptionStepObj *credits_ctx_alloc_init(void) {
    CaptionStepObj *work;
    u32 layerIdx;

    work = heap_alloc(0x60U, 0U);
    mem_zero_dcache(work, 0x60);
    mint_handle_table_entries(g_credits_fade_layer_ctx, 3U, 0x12U, 0x1000);
    caption_bank_enqueue_layers(3U, 0x14);
    for (layerIdx = 0; layerIdx < 0x12U; layerIdx = (layerIdx + 1) & 0xFF) {
        ((LayerRec *)F5_PTR(ARR_N64, g_caption_ctx_table[3])->loopPoint)[layerIdx].r = tween_target_red_b.r;
        ((LayerRec *)F5_PTR(ARR_N64, g_caption_ctx_table[3])->loopPoint)[layerIdx].g = tween_target_red_b.g;
        ((LayerRec *)F5_PTR(ARR_N64, g_caption_ctx_table[3])->loopPoint)[layerIdx].b = tween_target_red_b.b;
    }
    work->text_base_ptr = fade_layer_work_ptr_value;
    work->text_cursor_ptr = fade_layer_work_ptr_value;
    work->alloc_pending_flag = 0;
    work->step_state = 0;
    work->done_flag = 0;
    return work;
}
/* --- member 2: credits_state_step --- */


void credits_state_step(CaptionStepObj *pCaptionObj, f32 fadeScaleFloat, f32 deltaTimeFloat) {
    u8 i;
    u8 alpha;

    switch (pCaptionObj->step_state) {
        case CREDITS_STEP_LAYOUT_PAGE:
            pCaptionObj->chan_ready_mask = layout_credits_captions(pCaptionObj);
            if (pCaptionObj->chan_ready_mask != 0) {
                for (i = 0; i < 16; i++) {
                    if (!(pCaptionObj->chan_ready_mask & (1 << i))) {
                        layer_record_dispatch(((u32)g_credits_fade_layer_ctx), &F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[3])->recs)[i], 0);
                    }
                }
                pCaptionObj->fade_alpha = 0.0f;
                pCaptionObj->step_state = 1;
            } else if (pCaptionObj->alloc_pending_flag == 1) {
                credits_scroll_buffers_alloc(pCaptionObj);
                pCaptionObj->fade_alpha = 0.0f;
                pCaptionObj->step_state = 4;
                break;
            }
            /* fallthrough */
        case CREDITS_STEP_FADE_IN:
            pCaptionObj->fade_alpha += deltaTimeFloat * 3.0f;
            if (pCaptionObj->fade_alpha > 1.0f) {
                pCaptionObj->fade_alpha = 1.0f;
                pCaptionObj->step_state = 2;
                pCaptionObj->step_timer = 6.0f;
            }
            break;
        case CREDITS_STEP_HOLD:
            pCaptionObj->step_timer -= deltaTimeFloat;
            if (pCaptionObj->step_timer < 0.0f) {
                if (pCaptionObj->done_flag != 0) {
                    g_credits_skip_or_done_flag = 1;
                } else {
                    pCaptionObj->step_state = 3;
                }
            }
            break;
        case CREDITS_STEP_FADE_OUT:
            pCaptionObj->fade_alpha -= deltaTimeFloat * 3.0f;
            if (pCaptionObj->fade_alpha < 0.0f) {
                pCaptionObj->fade_alpha = 0.0f;
                pCaptionObj->step_state = 0;
            }
            break;
        case CREDITS_STEP_SCROLL:
            pCaptionObj->fade_alpha += deltaTimeFloat * 0.333f;
            if (pCaptionObj->fade_alpha > 1.0f) {
                pCaptionObj->fade_alpha = 1.0f;
            }
            if (credits_scroll_lines_update(pCaptionObj, deltaTimeFloat) != 0) {
                while (*(u8 *)(pCaptionObj->text_cursor_ptr++) != '~') {
                }
                pCaptionObj->fade_alpha = 0.0f;
                pCaptionObj->step_state = 0;
            }
            break;
    }

    alpha = (u8)(u32)(pCaptionObj->fade_alpha * fadeScaleFloat * 255.0f);
    for (i = 0; i < 16; i++) {
        if (pCaptionObj->chan_ready_mask & (1 << i)) {
            read_desc_caption_records(3, i, alpha);
        }
    }
}

/* --- member 3: layout_credits_captions --- */


s32 layout_credits_captions(CaptionStepObj *ctx) {
    u8 buf[128];
    s32 scale_idx = 0;
    ScaleTbl scales = { { 0.75f, 0.5f, 0.4f } };
    s32 done = 0;
    s32 line_idx = -1;
    s32 len = -1;
    s32 group = -1;
    s32 col = 0;
    f32 saved_y = 0.0f;
    f32 cur_y = 0.0f;
    u32 mask;
    f32 min_y;
    f32 max_y;
    u32 i;
    CaptionRec *rec;

    caption_metrics_configure(2, 0x280, 0);

    {
        u8 c;
        while (!done) {
            c = *(u8 *)(ctx->text_cursor_ptr++);
            if (c == 0) {
                ctx->text_cursor_ptr = (u32)F5_PTR(u8, ctx->text_base_ptr);
                ctx->step_timer = 5.0f;
                break;
            }
            if (c == '#') {
                s32 next_line;
                s32 prev_scale;
                c = *(u8 *)(ctx->text_cursor_ptr++);
                switch (c) {
                case 's':
                    prev_scale = scale_idx;
                    {
                        u8 *p = F5_PTR(u8, ctx->text_cursor_ptr);
                        p++;
                        ctx->text_cursor_ptr = (u32)(p);
                        next_line = line_idx + 1;
                        scale_idx = *p - '0';
                        p++;
                        ctx->text_cursor_ptr = (u32)(p);
                    }
                emit_line:
                    if (line_idx != -1) {
                        f32 x = -320.0f;
                        s32 g2 = (group == 2);
                        s32 c1 = (col == 1);
                        f32 new_y;
                        if (g2 & c1) {
                            x = -448.0f;
                        }
                        {
                            s32 c2 = (col == 2);
                            if (g2 & c2) {
                                x += 128.0f;
                            }
                        }
                        {
                            s32 g3 = (group == 3);
                            if (g3 & c1) {
                                x -= 213.0f;
                            }
                            {
                                s32 c3 = (col == 3);
                                if (g3 & c3) {
                                    x += 213.0f;
                                }
                            }
                        }
                        dispatch_caption_records(3, buf, (u16)line_idx, x, cur_y);
                        {
                            f32 h = caption_record_scale_centered(3, (u16)line_idx, scales.v[prev_scale]);
                            CaptionCtx *cctx = (CaptionCtx *)g_caption_ctx_table[3];
                            rec = &F5_PTR(CaptionRec, cctx->recs)[line_idx];
                            new_y = rec->y - (h * scales.v[prev_scale]);
                            rec->y = new_y;
                            cur_y = new_y + ((f32)(F5_PTR(CaptionPair, rec->coords)[rec->count - 1].y + cctx->line_h) * rec->sy);
                            cur_y += scales.v[scale_idx] * 34.0f;
                        }
                    }
                    line_idx = next_line;
                    len = 0;
                    break;
                case 'p':
                    {
                    u8 *p = F5_PTR(u8, ctx->text_cursor_ptr);
                    u8 ch;
                    p++;
                    ctx->text_cursor_ptr = (u32)(p);
                    ch = *p;
                    p++;
                    ctx->text_cursor_ptr = (u32)(p);
                    cur_y += (f32)((ch - '0') * ((CaptionCtx *)g_caption_ctx_table[3])->line_h) * 0.5f;
                    break;
                }
                case 'g':
                    {
                    u8 *p = F5_PTR(u8, ctx->text_cursor_ptr);
                    p++;
                    ctx->text_cursor_ptr = (u32)(p);
                    saved_y = cur_y;
                    group = *p - '0';
                    p++;
                    ctx->text_cursor_ptr = (u32)(p);
                    break;
                }
                case 'e':
                    {
                    u8 *p = F5_PTR(u8, ctx->text_cursor_ptr);
                    cur_y = saved_y;
                    p++;
                    ctx->text_cursor_ptr = (u32)(p);
                    col = '3' - *p;
                    p++;
                    ctx->text_cursor_ptr = (u32)(p);
                    break;
                }
                case 'l':
                    caption_metrics_configure(1, 0x280, 0);
                    col = 0;
                    break;
                case 'r':
                    caption_metrics_configure(0x10, 0x280, 0);
                    col = 0;
                    break;
                case 'q':
                    ctx->done_flag = 1;
                    break;
                case 'c':
                    caption_metrics_configure(2, 0x280, 0);
                    col = 0;
                    break;
                case 'm':
                    {
                    u8 *p = F5_PTR(u8, ctx->text_cursor_ptr);
                    p++;
                    ctx->text_cursor_ptr = (u32)(p);
                    ctx->alloc_pending_flag = *p - '0';
                    p++;
                    ctx->text_cursor_ptr = (u32)(p);
                    if (ctx->alloc_pending_flag == 1) {
                        return 0;
                    }
                    break;
                }
                case '#':
                    {
                    u32 val = 0;
                    next_line = line_idx + 1;
                    ctx->text_cursor_ptr = (u32)&F5_PTR(u8, ctx->text_cursor_ptr)[1];
                    do {
                        c = *(u8 *)(ctx->text_cursor_ptr++);
                        c -= '0';
                        if (c >= 10) {
                            break;
                        }
                        val = (val * 10) + c;
                    } while (1);
                    ctx->text_cursor_ptr = (u32)(F5_PTR(u8, ctx->text_cursor_ptr) - 1);
                    ctx->step_timer = (f32)val;
                    done = 1;
                    prev_scale = scale_idx;
                    goto emit_line;
                }
                default:
                    break;
                }
            } else {
                buf[len++] = c;
                buf[len] = '\0';
            }
        }
    }

    {
        s32 nz = (line_idx != 0);
        s32 nm1 = (line_idx != -1);
        if (nz & nm1) {
            mask = (1 << line_idx) - 1;
        } else {
            mask = 0;
        }
    }

    min_y = 2000.0f;
    max_y = 0.0f;
    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            f32 top;
            rec = &F5_PTR(CaptionRec, ((CaptionCtx *)g_caption_ctx_table[3])->recs)[i];
            top = rec->y;
            min_y = (min_y < top) ? min_y : top;
            top = ((f32)(F5_PTR(CaptionPair, rec->coords)[rec->count - 1].y + ((CaptionCtx *)g_caption_ctx_table[3])->line_h) * rec->sy) + rec->y;
            max_y = (top < max_y) ? max_y : top;
        }
    }

    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            rec = &F5_PTR(CaptionRec, ((CaptionCtx *)g_caption_ctx_table[3])->recs)[i];
            rec->y -= (max_y - min_y) * 0.5f;
        }
    }

    return mask;
}

/* --- member 4: credits_scroll_lines_update --- */


s32 credits_scroll_lines_update(CaptionStepObj *pSpriteCtx, f32 frameDeltaFloat) {
    u8 *lineBufPtrArr[16];
    u16 lineLenArr[32];
    f32 lineYArr[16];

    f32 valF = 0.0f;
    u8 *p;
    u8 c;
    u8 col;
    u8 idx;
    s32 bits;
    s32 on_screen;
    s32 stop;
    s32 first;
    f32 cur_y;
    u8 i;
    CaptionRec *entry;

    lineBufPtrArr[0] = F5_PTR(u8, pSpriteCtx->bufs_u.s.line_buf_0);
    lineBufPtrArr[1] = F5_PTR(u8, pSpriteCtx->bufs_u.s.line_buf_1);
    for (i = 2; i < 16; i++) {
        lineBufPtrArr[i] = F5_PTR(u8, pSpriteCtx->bufs_u.s.line_bufs[i - 2]);
    }
    for (i = 0; i < 16; i++) {
        layer_record_dispatch(((u32)g_credits_fade_layer_ctx), &F5_PTR(rdFace, F5_PTR(CaptionCtx, g_caption_ctx_table[3])->recs)[i], 0);
        *lineBufPtrArr[i] = 0;
        lineLenArr[i] = 0;
    }

    col = 0;
    bits = 2;
    idx = 2;
    p = F5_PTR(u8, pSpriteCtx->text_cursor_ptr);
    on_screen = 0;
    first = 0;
    stop = 0;
    cur_y = -pSpriteCtx->scroll_pos - 170.0f;

    while ((c = *p++) != 0) {
        if (c == '~') {
            pSpriteCtx->alloc_pending_flag = 0;
            return 1;
        } else if (c == '\t') {
            col = 1;
        } else if (c == '#') {
            col = idx;
            if (on_screen == 1) {
                bits = ++idx;
            }
            lineYArr[col] = cur_y;
        } else if (c == '\n') {
            if (on_screen == 1) {
                for (i = 0; i < 2; i++) {
                    lineBufPtrArr[i][lineLenArr[i]++] = '\n';
                    lineBufPtrArr[i][lineLenArr[i]] = 0;
                }
            }
            cur_y += (f32)(F5_PTR(CaptionCtx, g_caption_ctx_table[3])->line_h + F5_PTR(CreditsLineMetricsSub, F5_PTR(CaptionCtx, g_caption_ctx_table[3])->font_obj_or_cap_entry_ptr)->line_height_pad) * 0.5f;
            col = 0;
            if (-170.0f <= cur_y && cur_y <= 170.0f) {
                on_screen = 1;
                if (!first) {
                    valF = cur_y;
                    first = 1;
                }
            } else {
                on_screen = 0;
                if (170.0f < cur_y) {
                    stop = 1;
                }
            }
        } else if (on_screen == 1) {
            lineBufPtrArr[col][lineLenArr[col]++] = c;
            lineBufPtrArr[col][lineLenArr[col]] = 0;
        }
        if (stop) {
            break;
        }
    }

    caption_metrics_configure(0x10, 0, 0);
    dispatch_caption_records(3, F5_PTR(u8, pSpriteCtx->bufs_u.s.line_buf_0), 0, -7.0f, valF);
    entry = &F5_PTR(rdFace, F5_PTR(CaptionCtx, g_caption_ctx_table[3])->recs)[0];
    entry->sy = 0.5f;
    entry->sx = 0.5f;
    caption_metrics_configure(1, 0, 0);
    dispatch_caption_records(3, F5_PTR(u8, pSpriteCtx->bufs_u.s.line_buf_1), 1, 7.0f, valF);
    entry = &F5_PTR(rdFace, F5_PTR(CaptionCtx, g_caption_ctx_table[3])->recs)[1];
    entry->sy = 0.5f;
    entry->sx = 0.5f;
    caption_metrics_configure(2, 0x280, 0);
    for (i = 2; i < idx; i++) {
        dispatch_caption_records(3, F5_PTR(u8, pSpriteCtx->bufs_u.s.line_bufs[i - 2]), i, -320.0f, lineYArr[i]);
        caption_record_scale_centered(3, i, 0.6f);
    }
    pSpriteCtx->scroll_pos += frameDeltaFloat * pSpriteCtx->scroll_speed * 1.007813f;
    pSpriteCtx->chan_ready_mask = (1 << bits) - 1;
    return 0;
}
/* --- member 5: credits_scroll_buffers_alloc --- */
/* @rodata_f32 0x416e6666=kRodata_alloc_caption_channel_buffers_14p9_f32 */

void credits_scroll_buffers_alloc(void *captionCtxPtr) {
    s32 *chanBufPtr;
    s32 chanIdx;

    chanIdx = 0;
    chanBufPtr = ((CaptionStepObj *)captionCtxPtr)->bufs_u.channel_bufs;
    do {
        if (chanIdx >= 2) {
            *chanBufPtr = heap_alloc(0x80, 0);
        }
        chanIdx += 1;
        chanBufPtr += 1;
    } while (chanIdx < 0x10);
    (((CaptionStepObj *)captionCtxPtr)->bufs_u.channel_bufs[0]) = (s32) heap_alloc(0x1000, 0);
    (((CaptionStepObj *)captionCtxPtr)->bufs_u.channel_bufs[1]) = (s32) heap_alloc(0x1000, 0);
    (*(s32 *)&((CaptionStepObj *)captionCtxPtr)->scroll_pos) = 0;
    (((CaptionStepObj *)captionCtxPtr)->scroll_speed) = (f32) (14.8999996f);
}