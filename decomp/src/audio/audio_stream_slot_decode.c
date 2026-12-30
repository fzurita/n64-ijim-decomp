/* MATCHING TIER-1 GROUP TU (5 fns): audio_stream_slot_init + audio_stream_decode_pump + consume_stream_counter_clamped_by_remaining + audio_stream_slot_activate_decode + audio_stream_slot_stop_decode
   union 0x410b2a20..0x410b2ea8 (1160 B, profile=kmc_o3_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "f5_ovl_ui_types.h"

/* --- member 0 (head): audio_stream_slot_init --- */

extern void bzero(u8 *, s32);
extern s32 osCreateMesgQueue();

extern s32 osRecvMesg(void *, void *, s32);
extern void gsm_frame_bits_decode(STREAM_SLOT_N64 *, u8 *);

void audio_stream_slot_init(STREAM_SLOT_N64 *st,int gate_val_194,void *store_val_198,
                 u32 store_val_19c,int gate_val_190)

{
  bzero((u8 *)st, 400);
  st->frame_stride = 0x28;
  st->gate_val_194 = gate_val_194;
  st->stream_buf_ptr = (F5Ptr32)(u32)store_val_198;
  st->stream_buf_len = store_val_19c;
  st->decode_remaining = 0;
  st->gate_val_190 = gate_val_190;
  osCreateMesgQueue(&st->decode_mq, &st->decode_msg_slot, 1);
  if (gate_val_194 == 0 || gate_val_190 == 0) {
    st->decode_state = 0;
  }
  else {
    st->decode_state = 1;
  }
  st->decode_paused = 0;
  st->frame_cursor = 0;
  st->decoded_samples = 0;
  st->total_frames = 0;
  st->decode_stream_pos = 0;
  st->decode_error_flag = 0;
  st->decode_eof_flag = 0;
  st->decode_write_pos = 0;
  st->decode_read_pos = 0;
  st->decode_mode = 2;
  return;
}


/* --- member 1: audio_stream_decode_pump --- */


void audio_stream_decode_pump(STREAM_SLOT_N64 *pAudStream) {
    s32 cnt = pAudStream->decode_mode;
    if (pAudStream->decode_paused != 0) {
        if (osRecvMesg(pAudStream->decode_mq, 0, 0) >= 0) {
            if (pAudStream->decode_error_flag == 0) {
                pAudStream->decode_stream_pos = 0x60;
                pAudStream->total_frames = F5_BE32(pAudStream->gsm_ring_u.hdr.stream_pos_packed) >> 16;
                pAudStream->frame_cursor = F5_BE32(pAudStream->gsm_ring_u.hdr.stream_pos_packed);
                pAudStream->decoded_samples = F5_BE32(pAudStream->gsm_ring_u.hdr.stream_len_packed) & 0x00FFFFFFU;
            }
            pAudStream->decode_error_flag += 0x400;
            if (pAudStream->decoded_samples > 0x100U) {
                pAudStream->decoded_samples -= 0x100;
            } else {
                pAudStream->decoded_samples = 0;
            }
            pAudStream->decode_paused = 0;
        }
    }
    if (pAudStream->decode_paused == 0) {
        if (pAudStream->decode_state == 1 || pAudStream->decode_state == 2 || pAudStream->decode_state == 3) {
            if (pAudStream->decode_error_flag - pAudStream->decode_eof_flag <= 0xC00U) {
                s32 n;
                if (pAudStream->decode_error_flag == 0) {
                    n = 0x400;
                } else if (pAudStream->decoded_samples <= 0x100U) {
                    n = pAudStream->decoded_samples * 4;
                } else {
                    n = 0x400;
                }
                if (n > 0) {
                    pAudStream->decode_paused = 1;
                    F5_CALL_DECODE_SUBMIT(pAudStream->gate_val_190, pAudStream->gate_val_194 + pAudStream->decode_error_flag, (u32)pAudStream->gsm_ring_u.hdr.dst_buf + (pAudStream->decode_error_flag & 0xFF8), n, pAudStream->decode_mq);
                }
            }
        }
    }
    while ((u32)(pAudStream->decode_write_pos - pAudStream->decode_read_pos) < pAudStream->stream_buf_len - 0xA0) {
        if (pAudStream->decode_state != 1 && pAudStream->total_frames == 0) {
            break;
        }
        if ((pAudStream->decode_error_flag == 0 || pAudStream->decoded_samples != 0) && (pAudStream->decode_error_flag - pAudStream->decode_eof_flag < 0x25U)) {
            break;
        }
        if (cnt <= 0) {
            break;
        }
        gsm_frame_bits_decode(pAudStream, pAudStream->stream_buf_ptr + (((u32)pAudStream->decode_write_pos % pAudStream->stream_buf_len) >> 2) * 8);
        pAudStream->decode_eof_flag = (pAudStream->decode_stream_pos >> 3) & ~3;
        pAudStream->decode_write_pos += 0xA0;
        if (--pAudStream->total_frames == 0) {
            pAudStream->decode_remaining = pAudStream->stream_buf_len;
        }
        cnt--;
    }
    if ((pAudStream->decode_state == 3 || pAudStream->decode_state == 4) && (pAudStream->total_frames == 0)) {
        while ((u32)(pAudStream->decode_write_pos - pAudStream->decode_read_pos) < pAudStream->stream_buf_len - 0xA0 && cnt > 0) {
            bzero(pAudStream->stream_buf_ptr + (((u32)pAudStream->decode_write_pos % pAudStream->stream_buf_len) >> 2) * 8, 0x140);
            pAudStream->decode_write_pos += 0xA0;
            cnt--;
        }
    }
    if (pAudStream->decode_state == 1 && (u32)(pAudStream->decode_write_pos - pAudStream->decode_read_pos) >= pAudStream->stream_buf_len - 0x140) {
        pAudStream->decode_state = 2;
    }
}
/* --- member 2: consume_stream_counter_clamped_by_remaining --- */

s32 consume_stream_counter_clamped_by_remaining(s32 streamCtxPtrWord, u32 consumeCountWord) {
    s32 streamCounterValue;
    s32 streamCounterAfterConsume;
    u32 rem;
    u32 clampedCount;

    if (F5_PTR(STREAM_SLOT_N64, streamCtxPtrWord)->decode_state != 3) {
        return 0;
    }
    streamCounterValue = F5_PTR(STREAM_SLOT_N64, streamCtxPtrWord)->decode_remaining;
    if (streamCounterValue > 0) {
        streamCounterAfterConsume = streamCounterValue - (s32)consumeCountWord;
        F5_PTR(STREAM_SLOT_N64, streamCtxPtrWord)->decode_remaining = streamCounterAfterConsume;
        if (streamCounterAfterConsume <= 0) {
            F5_PTR(STREAM_SLOT_N64, streamCtxPtrWord)->decode_state = 4;
            F5_PTR(STREAM_SLOT_N64, streamCtxPtrWord)->decode_remaining = 0;
        }
    }
    rem = F5_PTR(STREAM_SLOT_N64, streamCtxPtrWord)->decode_write_pos - F5_PTR(STREAM_SLOT_N64, streamCtxPtrWord)->decode_read_pos;
    if (consumeCountWord < rem) {
        clampedCount = consumeCountWord;
    } else {
        clampedCount = rem;
    }
    F5_PTR(STREAM_SLOT_N64, streamCtxPtrWord)->decode_read_pos += clampedCount;
    return clampedCount;
}

/* --- member 3: audio_stream_slot_activate_decode --- */

void audio_stream_slot_activate_decode(void *rec_ptr) {
    if ((((STREAM_SLOT_N64 *)(rec_ptr))->decode_state) == 2) {
        (((STREAM_SLOT_N64 *)(rec_ptr))->decode_state) = 3U;
    }
}

/* --- member 4: audio_stream_slot_stop_decode --- */

void audio_stream_slot_stop_decode(STREAM_SLOT_N64 *slot)
{
  slot->decode_state = 4;
}
