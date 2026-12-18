/* MATCHING TIER-1 C FUNCTION: present_mempak_boot_screen @ 0x41098d50 (1460 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "f5_ovl_rs3d_types.h"
#ifdef PC_PORT
#include "pc_worldsnap.h"
#endif

typedef enum MempakBootFadeState {
    MEMPAK_BOOT_FADE_IN  = 0,
    MEMPAK_BOOT_HOLD     = 1,
    MEMPAK_BOOT_FADE_OUT = 2
} MempakBootFadeState;


extern void no_controller_overlay_prepend(void *arg0, f32 arg1);
extern f32 get_frame_delta_time(void);
extern s32 pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8 mode);
extern void dl_segment_begin(void *arg0);
extern void dc0_retry_wait(void);
extern void vec3_add_inplace(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern void sincos_rotate_buffer_scaled(s32 arg0, f32 arg1);
extern void rot_matrix_angle_neg_call(s32 arg0, f32 arg1);
extern void matrix_scale_init(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern f32 math_sin(f32 arg0);
extern void pad_edge_filter_per_channel(void);
extern void *zero_arg_heap_free_leaker(void *, s32);
extern u32 *fade_record_create(u16 arg0);
extern void walk_hmt_member_records(char *, u8, s32, s32);
extern void * rs3d_name_hash_lookup(char *);
extern f32 math_ease_in_out_quad(f32 arg0);
extern void frontend_canvas_init(s32 arg0, void *arg1);
extern void scene_teardown_sync(void *arg0);
extern void mint_handle_table_entries(s32 arg0, u16 arg1, u16 arg2, u16 arg3);
extern void caption_bank_enqueue_layers(u16 arg0, u8 arg1);
extern void dispatch_caption_records(u16 arg0, s32 arg1, u16 arg2, f32 arg3, f32 arg4);
extern void caption_metrics_configure(u8 arg0, s16 arg1, s16 arg2);
extern void rgb_triple_subentry_stage(u16 arg0, u16 arg1, u8 arg2, void *arg3);
extern s32 caption_mixer_const_c_w;
extern u8 g_ui_highlight_color_rgba;
extern s32 g_boot_screen_legal_lines;
extern s32 g_boot_screen_no_exp_pak_line_y;
extern s32 g_boot_screen_exp_pak_line_y;

extern u32 g_caption_ctx_table[];
extern f32 frame_dt;
extern f32 time_accum_f;
extern u8 g_sith_mempakExpansionEnabled;
extern s32 g_boot_screen_empty_str;
extern s32 g_mempak_boot_hmt_path;
extern s32 g_mempak_boot_model_name;
void present_mempak_boot_screen(void) {
    CanvasCtx canvasCtx;
    s32 fadeRecAlias;
    f32 modelScale;
    f32 fadeAlpha;
    f32 pulseAmp;
    f32 holdTimer;
    f32 hold_limit;
    s16 *lineYTable;
    s32 captionRecIdxWord;
    s32 pObjPosWord;
    s32 nextCaptionIdxWord;
    s32 captionRecByteOffWord;
    s32 fadeRecWord;
    s32 fadeState;
    s32 lineIdx;
    s32 lineYBase;
    s32 doneFlag;
    s32 unusedTmp;
    u8 mempakFlagByte;
    void *pNamedObj;
    void *savedCanvasPtr;

    frontend_canvas_init(1, &canvasCtx);
    fadeRecWord = fade_record_create(0xC);
    fadeRecAlias = fadeRecWord;
    mint_handle_table_entries(fadeRecWord, 1, 0xB, 0x96);
    mint_handle_table_entries(fadeRecAlias, 2, 1, 0x96);
    caption_bank_enqueue_layers(1, 0x14);
    caption_bank_enqueue_layers(2, 0x14);
    mempakFlagByte = g_sith_mempakExpansionEnabled;
    if (mempakFlagByte != 0) {
        lineYTable = (s16 *)&g_boot_screen_exp_pak_line_y;
    } else {
        lineYTable = (s16 *)&g_boot_screen_no_exp_pak_line_y;
    }
    lineYBase = 0x58;
    if (mempakFlagByte != 0) {
        lineYBase = 0x93;
    }
    caption_metrics_configure(2, 0x280, 0);
    dispatch_caption_records(2, g_boot_screen_legal_lines, 0, -320.0f, (f32) (*lineYTable - lineYBase));
    F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[2])->recs)[0].r = (u8) ((F5ColorRGBA *)&g_ui_highlight_color_rgba)->r;
    lineIdx = 0;
    F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[2])->recs)[0].g = (u8) ((F5ColorRGBA *)&g_ui_highlight_color_rgba)->g;
    F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[2])->recs)[0].b = (u8) ((F5ColorRGBA *)&g_ui_highlight_color_rgba)->b;
    do {
        nextCaptionIdxWord = lineIdx + 1;
        captionRecIdxWord = lineIdx & 0xFFFF;
        dispatch_caption_records(1, (&g_boot_screen_legal_lines)[nextCaptionIdxWord], captionRecIdxWord, -320.0f, (f32) (lineYTable[lineIdx + 1] - lineYBase));
        captionRecByteOffWord = lineIdx * 0x3C;
        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[1])->recs)[lineIdx].r = (u8) ((F5ColorRGBA *)&g_ui_highlight_color_rgba)->r;
        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[1])->recs)[lineIdx].g = (u8) ((F5ColorRGBA *)&g_ui_highlight_color_rgba)->g;
        F5_PTR(CaptionRec, F5_PTR(CaptionCtx, g_caption_ctx_table[1])->recs)[lineIdx].b = (u8) ((F5ColorRGBA *)&g_ui_highlight_color_rgba)->b;
        rgb_triple_subentry_stage(1, captionRecIdxWord, 1, &caption_mixer_const_c_w);
        lineIdx = nextCaptionIdxWord;
    } while (lineIdx < 0xB);
    if (mempakFlagByte == 0) {
        dispatch_caption_records(1, (s32) &g_boot_screen_empty_str, 9, 0.0f, 0.0f);
    }
    walk_hmt_member_records(&g_mempak_boot_hmt_path, 1, 0x960000, 0);
    pNamedObj = rs3d_name_hash_lookup(&g_mempak_boot_model_name);
    doneFlag = 0;
    fadeState = 0;
    pulseAmp = 1.0f;
    hold_limit = 4.5f;
    fadeAlpha = 0.0f;
    holdTimer = 0.0f;
    do {
        frame_dt = get_frame_delta_time();
        pad_records_pump();
        pad_edge_filter_per_channel();
        canvasCtx.draw_list_head = NULL;
        switch (fadeState) {
        case MEMPAK_BOOT_FADE_IN:
            fadeAlpha += 2.0f * frame_dt;
            if (fadeAlpha > 1.0f) {
                fadeAlpha = 1.0f;
            }
            if (fadeAlpha == 1.0f) {
                fadeState = 1;
            }
            break;
        case MEMPAK_BOOT_HOLD:
            holdTimer += frame_dt;
            if (holdTimer > hold_limit) {
                holdTimer = 4.5f;
                fadeState = 2;
            }
            break;
        case MEMPAK_BOOT_FADE_OUT:
            fadeAlpha -= 2.0f * frame_dt;
            if (fadeAlpha < 0.0f) {
                fadeAlpha = 0.0f;
            }
            if (fadeAlpha == 0.0f) {
                doneFlag = 1;
            }
            break;
        }
        if ((fadeState != 0) & (mempakFlagByte != 0)) {
            modelScale = (math_sin(time_accum_f * 10.0f) * pulseAmp * 0.3f) + 1.0f;
            if (time_accum_f > 1.0f) {
                pulseAmp -= 2.0f * frame_dt;
                if (pulseAmp < 0.0f) {
                    pulseAmp = 0.0f;
                }
            }
            if ((time_accum_f >= 0.5f) && (time_accum_f <= 1.0f)) {
                modelScale *= (math_ease_in_out_quad(2.0f * (time_accum_f - 0.5f)) * 0.95f) + 0.05f;
            }
            if (fadeState == 2) {
                modelScale *= fadeAlpha;
            }
            modelScale *= 0.018f;
            if (modelScale > 0.005f) {
                pObjPosWord = ((Rs3dLoTransformTreeNode *)((s8 *)pNamedObj + 0xC))->sub_ptr + 4;
                matrix_scale_init(pObjPosWord, modelScale, modelScale, modelScale);
                sincos_rotate_buffer_scaled(pObjPosWord, -5.0f);
                rot_matrix_angle_neg_call(pObjPosWord, (math_sin(time_accum_f * 1.2f) * 45.0f) + 180.0f);
                vec3_add_inplace(pObjPosWord, 0.0f, 0.52f, 2.41421f);
                savedCanvasPtr = F5_PTR(void, canvasCtx.draw_list_head);
                canvasCtx.draw_list_head = (u32)(u8 *)pNamedObj + 0xC;
                ((Rs3dLoTransformTreeNode *)((s8 *)pNamedObj + 0xC))->parent = (u32)savedCanvasPtr;
            }
        }
#ifdef PC_PORT
        if (doneFlag != 0 || pc_worldsnap_load_pending()) {
#else
        if (doneFlag != 0) {
#endif
            break;
        }
        dc0_retry_wait();
        ring_cursor_zeroer();
        canvasCtx.layer_rec_ptr = 0;
        canvasCtx.layer_head = zero_arg_heap_free_leaker(((u32)fadeRecAlias), (s32) (fadeAlpha * 255.0f));
        no_controller_overlay_prepend(&canvasCtx, fadeAlpha);
        dl_segment_begin(&canvasCtx);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    } while (1);
    scene_teardown_sync(&canvasCtx);
}