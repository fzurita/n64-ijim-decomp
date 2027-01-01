/* MATCHING TIER-1 GROUP TU (3 fns): stream_track_table_build + track_idx_stream_acquire_gate + stream_track_current_close
   union 0x41021fd0..0x41022364 (916 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "types.h"

/* --- member 0 (head): stream_track_table_build --- */

typedef struct {
    u16 src_a_val;
    u16 src_b_count;
    u32 table_a_ptr;
    u32 table_b_ptr;
} PadRampLutRow;

typedef struct {
    u32 cur_track;
    s32 init_sentinel;
    u16 val_table[13][10];
    u16 inv_table[13][10];
    PadRampLutRow rows[13];
} PadRampLut;

extern f32 stream_track_table_float_table[13];
extern f32 stream_track_table_float_table_first[13];
extern f32 stream_track_table_float_table_second[13];
extern void *heap_alloc(s32 size, s32 tag);
extern void mem_zero_dcache(void *ptr, s32 size);
extern void pad_controllers_reset_all(void);
extern s32 pad_record_flags_clear_by_channel(s32 arg0);

extern s32 pad_press_record_author();
extern s32 sync_acquire_release_cycle();
extern u8 get_pad_record_active_flag();
extern u32 world_ptr;
extern u8 title_timeout_flag;
extern u8 g_no_controller_flag;

PadRampLut *stream_track_table_build(void) {
    PadRampLut *lut;
    s32 i;

    lut = (PadRampLut *)heap_alloc(0x2AC, 0);
    mem_zero_dcache(lut, 0x2AC);
    pad_controllers_reset_all();
    pad_record_flags_clear_by_channel(0);
    lut->init_sentinel = -1;

    for (i = 0; i < 13; i++) {
        s32 j;
        lut->rows[i].src_a_val = (u16)(u32)stream_track_table_float_table[i];
        lut->rows[i].src_b_count = (u16)(u32)stream_track_table_float_table_second[i];
        lut->rows[i].table_a_ptr = (u32)&lut->val_table[i];
        lut->rows[i].table_b_ptr = (u32)&lut->inv_table[i];
        for (j = 0; (f32)j < stream_track_table_float_table_second[i]; j++) {
            f32 ratio = stream_track_table_float_table[i] / stream_track_table_float_table_second[i];
            f32 t = 1.0f - (f32)j / (stream_track_table_float_table_second[i] - 1.0f);
            f32 val = stream_track_table_float_table_first[i] * t;
            f32 inv = 1.0f - val;
            lut->val_table[i][j] = (u16)(u32)(ratio * val);
            lut->inv_table[i][j] = (u16)(u32)(ratio * inv);
        }
    }
    return lut;
}

/* --- member 1: track_idx_stream_acquire_gate --- */

typedef struct RumbleStreamCtx {
    u32 cur_track;
    s32 active_handle;
} RumbleStreamCtx;

void track_idx_stream_acquire_gate(u32 trackIdxArg, f32 unusedScaleArg) {
    s32 prevTrackHandle;
    s32 acquiredTrackHandle;
    RumbleStreamCtx *streamCtxPtr;

    streamCtxPtr = (F5_PTR_LOAD(((s8 *)(world_ptr) + (0xE4)), RumbleStreamCtx));
    if (g_no_controller_flag == 0) {
        if ((title_timeout_flag == 0) && ((trackIdxArg >= streamCtxPtr->cur_track) || (get_pad_record_active_flag(0, world_ptr) == 0))) {
            prevTrackHandle = streamCtxPtr->active_handle;
            if (prevTrackHandle != -1) {
                sync_acquire_release_cycle(prevTrackHandle);
            }
            acquiredTrackHandle = pad_press_record_author(0, (u8 *)streamCtxPtr + ((trackIdxArg * 0xC) + 0x210));
            streamCtxPtr->active_handle = acquiredTrackHandle;
            if (acquiredTrackHandle != -1) {
                streamCtxPtr->cur_track = trackIdxArg;
            }
        }
    }
}

/* --- member 2: stream_track_current_close --- */

void stream_track_current_close(void)
{
  u32 *base_ptr_1 = F5_PTR_LOAD((world_ptr + 0xe4), u32);
  if (base_ptr_1[1] != (u32)-1) {
    sync_acquire_release_cycle(base_ptr_1[1]);
    base_ptr_1[1] = 0xffffffff;
    *base_ptr_1 = 0;
  }
}
