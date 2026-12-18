/* MATCHING TIER-1 GROUP TU (5 fns): audio_stream_slot_init + audio_stream_decode_pump + consume_stream_counter_clamped_by_remaining + audio_stream_slot_activate_decode + audio_stream_slot_stop_decode
   union 0x410b2a20..0x410b2ea8 (1160 B, profile=kmc_o3_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "f5_ovl_ui_types.h"

/* --- member 0 (head): audio_stream_slot_init --- */

extern void bzero(u8 *, s32);
extern s32 osCreateMesgQueue();

extern s32 osRecvMesg(void *, void *, s32);
extern void gsm_frame_bits_decode(AudStreamU *, u8 *);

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


void audio_stream_decode_pump(AudStreamU *pAudStream) {
    s32 cnt = pAudStream->a.pump_frame_count_u8;
    if (pAudStream->a.msg_pending_u8 != 0) {
        if (osRecvMesg(pAudStream->a.mesg_queue_id_u8, 0, 0) >= 0) {
            if (pAudStream->a.recv_pos_u32 == 0) {
#ifdef PC_PORT
                /* [pc_port] Raw DMA'd ROM stream header words are big-endian u32. */
                u32 pos_packed = __builtin_bswap32(pAudStream->a.stream_pos_packed_u32);
                u32 len_packed = __builtin_bswap32(pAudStream->a.stream_len_packed_u32);
#endif
                pAudStream->a.bits_total_u32 = 0x60;
#ifdef PC_PORT
                pAudStream->a.stream_frames_hi_u16 = pos_packed >> 16;
                pAudStream->a.stream_bytes_lo_u16 = pos_packed;
                pAudStream->a.bytes_left_u32 = len_packed & 0x00FFFFFFU;
#else
                pAudStream->a.stream_frames_hi_u16 = pAudStream->a.stream_pos_packed_u32 >> 16;
                pAudStream->a.stream_bytes_lo_u16 = pAudStream->a.stream_pos_packed_u32;
                pAudStream->a.bytes_left_u32 = pAudStream->a.stream_len_packed_u32 & 0x00FFFFFFU;
#endif
            }
            pAudStream->a.recv_pos_u32 += 0x400;
            if (pAudStream->a.bytes_left_u32 > 0x100U) {
                pAudStream->a.bytes_left_u32 -= 0x100;
            } else {
                pAudStream->a.bytes_left_u32 = 0;
            }
            pAudStream->a.msg_pending_u8 = 0;
        }
    }
    if (pAudStream->a.msg_pending_u8 == 0) {
        if (pAudStream->a.stream_state_u8 == 1 || pAudStream->a.stream_state_u8 == 2 || pAudStream->a.stream_state_u8 == 3) {
            if (pAudStream->a.recv_pos_u32 - pAudStream->a.decoded_bytes_u32 <= 0xC00U) {
                s32 n;
                if (pAudStream->a.recv_pos_u32 == 0) {
                    n = 0x400;
                } else if (pAudStream->a.bytes_left_u32 <= 0x100U) {
                    n = pAudStream->a.bytes_left_u32 * 4;
                } else {
                    n = 0x400;
                }
                if (n > 0) {
                    pAudStream->a.msg_pending_u8 = 1;
                    ((void (*)(s32, u32, s32, void *))(u32)pAudStream->a.decode_submit_fn)(pAudStream->a.src_buf_ptr_s32 + pAudStream->a.recv_pos_u32, (u32)pAudStream->a.dst_buf_ptr_u8 + (pAudStream->a.recv_pos_u32 & 0xFF8), n, pAudStream->a.mesg_queue_id_u8);
                }
            }
        }
    }
    while (pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 < pAudStream->a.buf_size_u32 - 0xA0) {
        if (pAudStream->a.stream_state_u8 != 1 && pAudStream->a.stream_frames_hi_u16 == 0) {
            break;
        }
        if ((pAudStream->a.recv_pos_u32 == 0 || pAudStream->a.bytes_left_u32 != 0) && (pAudStream->a.recv_pos_u32 - pAudStream->a.decoded_bytes_u32 < 0x25U)) {
            break;
        }
        if (cnt <= 0) {
            break;
        }
        gsm_frame_bits_decode(pAudStream, pAudStream->a.frame_buf_ptr_u32 + ((pAudStream->a.write_pos_u32 % pAudStream->a.buf_size_u32) >> 2) * 8);
        pAudStream->a.decoded_bytes_u32 = (pAudStream->a.bits_total_u32 >> 3) & ~3;
        pAudStream->a.write_pos_u32 += 0xA0;
        if (--pAudStream->a.stream_frames_hi_u16 == 0) {
            pAudStream->a.reload_size_u32 = pAudStream->a.buf_size_u32;
        }
        cnt--;
    }
    if ((pAudStream->a.stream_state_u8 == 3 || pAudStream->a.stream_state_u8 == 4) && (pAudStream->a.stream_frames_hi_u16 == 0)) {
        while (pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 < pAudStream->a.buf_size_u32 - 0xA0 && cnt > 0) {
            bzero(pAudStream->a.frame_buf_ptr_u32 + ((pAudStream->a.write_pos_u32 % pAudStream->a.buf_size_u32) >> 2) * 8, 0x140);
            pAudStream->a.write_pos_u32 += 0xA0;
            cnt--;
        }
    }
    if (pAudStream->a.stream_state_u8 == 1 && pAudStream->a.write_pos_u32 - pAudStream->a.decode_base_pos_u32 >= pAudStream->a.buf_size_u32 - 0x140) {
        pAudStream->a.stream_state_u8 = 2;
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
