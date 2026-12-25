/* MATCHING TIER-1 GROUP TU (13 fns): GeneratePublicID + sndStreamAlloc + sndStreamFree + sndStreamMixParameter + streamHandle + sndStreamGetPos + streamSetTable + streamInit + streamExit + sndStreamCheck + _streamWaitAllIdle + streamUpdateCallback + streamDmaCallback
   union 0x40034d20..0x40035c68 (3912 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "types.h"

/* --- member 0 (head): GeneratePublicID --- */
    

extern STREAM_SLOT_N64 msx_strm_slots[2];
extern u32 msx_strm_next_id;

extern volatile u8 msx_strm_active;
extern u32 seek_entry_count_w;
extern u32 seek_entry_tbl_pp;
extern u32 seek_payload_base_w;
extern u32 pb_disp_flag_w;
extern u32 msx_strm_prealloc[2];
extern u32 global_alloc_fptr_w;
extern u32 task_dispatch_mutex_handle;
extern void osCreateMesgQueue(void *, u32 *, s32);
extern int hwStreamGetBufSize();
extern void os_inval_dcache();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern void streamDmaCallback();
extern void audio_stream_slot_init();
extern SAL_HOOKS_STRM_N64 msx_hw_hooks;
extern void audio_stream_slot_stop_decode(STREAM_SLOT_N64 *);
extern s32 streamUpdateCallback();
extern void audio_stream_decode_pump(STREAM_SLOT_N64 *);
extern void audio_stream_slot_activate_decode(STREAM_SLOT_N64 *);
extern s32 hwStreamAllocStudio(u8, void *, u32, u32, u8, u8, u8, u8, u8, void (*)(void), u32);
extern void hwStreamUnblockVoice(s32);
extern u8 msx_strm_seek_alloc;
extern u32 msx_strm_dir_rom;
extern void msx_strm_dma(void *, void *, u32);
extern u32 mixer_pre_update_cb_pp;
extern void *engine_mutex_create(void);
extern void hwEnableIrq();
extern void hwDisableIrq();
extern void msx_strm_shutdown_dma(void);
extern s32 consume_stream_counter_clamped_by_remaining();
extern int stream_dma_enqueue_no_wait();

u32 GeneratePublicID(u32 slot) {
    u32 i;
    u32 id;
    STREAM_SLOT_N64 *s;
    do {
        i = 0;
        do {
            s = &msx_strm_slots[i];
            if (s->state != 0 && i != slot && s->id == msx_strm_next_id) {
                break;
            }
            i++;
        } while (i < 2);
        if (i == 2) {
            break;
        }
        if (++msx_strm_next_id == INVALID_HANDLE_U32) {
            msx_strm_next_id = 0;
        }
    } while (1);
    { STREAM_SLOT_N64 *dst = msx_strm_slots;
    dst[slot].id = id = msx_strm_next_id;
    if (++msx_strm_next_id == INVALID_HANDLE_U32) {
        msx_strm_next_id = 0;
    }
    return id;
}
}
/* --- member 1: sndStreamAlloc --- */
/* @rodata_f64 0x41f0000000000000=kRodata_stream_open_for_seek_id_two32_f64 */

u32 sndStreamAlloc(u32 sid, u32 frq, u8 fx, u8 vol, u8 pan, u8 span, u8 prio, u8 studio) {
    u32 i;
    STREAM_SLOT_N64 *st;
    u32 id;
    u32 val;
    if (!msx_strm_active || sid >= seek_entry_count_w) {
        return INVALID_HANDLE_U32;
    }
    val = (u32)msx_strm_slots;
    for (i = 0; i < 2; i++) {
        if (((STREAM_SLOT_N64 *)val)[i].state == 0) {
            break;
        }
    }
    if (i == 2) {
        return INVALID_HANDLE_U32;
    }
    st = &msx_strm_slots[i];
    osCreateMesgQueue(st->mq, st->msgs, 2);
    if (frq == 0) {
        if (F5_U32_B0(&((u32 *)seek_entry_tbl_pp)[sid]) == 0) {
            frq = 0x1F40;
        } else {
            frq = 0x3E80;
        }
    }
    st->prio = fx;
    st->frq = (f32)frq;
    st->vol = vol;
    st->pan = pan;
    st->span = span;
    st->fx = prio;
    st->studio = studio;
    val = (((frq * 8 / 30) + 0x9F) / 0xA0) * 0xA0;
    st->bufLen = val;
    if (pb_disp_flag_w & 1) {
        st->buf = F5_PTR_ADDR(msx_strm_prealloc[i]);
    } else {
#ifdef PC_PORT
        /* On N64 MIPS O32, hwStreamGetBufSize() reads the buffer size left in $a0
         * by the preceding computation without taking a formal parameter; on x86-64
         * we pass st->bufLen explicitly so the argument is in the ABI register. */
        u32 sz = hwStreamGetBufSize(st->bufLen);
#else
        u32 sz = hwStreamGetBufSize();
#endif
        st->buf = F5_PTR_ADDR(SAL_GLOBAL_MALLOC(global_alloc_fptr_w, sz, 0));
        os_inval_dcache(F5_PTR(void, st->buf), sz);
    }
    if (F5_PTR(void, st->buf) == 0) {
        return INVALID_HANDLE_U32;
    }
    osRecvMesg((void *)task_dispatch_mutex_handle, 0, 1);
    audio_stream_slot_init(st, ((*(u32 *)&((u32 *)seek_entry_tbl_pp)[sid]) & 0xFFFFFF) + seek_payload_base_w, F5_PTR(void, st->buf), st->bufLen, streamDmaCallback);
    st->voice = -1;
    st->state = 1;
    id = GeneratePublicID(i);
    osSendMesg((void *)task_dispatch_mutex_handle, 0, 0);
    return id;
}

/* --- member 2: sndStreamFree --- */
/* musyx: stream.c (sndStreamFree, inl_prev:sndStreamFree, n64_ijim) */


static __inline__ u32 _FindStream_n64(u32 id);
static __inline__ u32 _FindStream_n64(u32 id) {
  u32 i;
  for (i = 0; i < 2; ++i) {
    STREAM_SLOT_N64 *s = &msx_strm_slots[i];
    if (s->state != 0 && s->id == id) {
        return i;
    }
  }
  return INVALID_HANDLE_U32;
}
void sndStreamFree(u32 stid) {
  if (stid != INVALID_HANDLE_U32 && msx_strm_active) {
    if ((stid = _FindStream_n64(stid)) != INVALID_HANDLE_U32) {
      STREAM_SLOT_N64 *st;
      u8 s;
      osRecvMesg((void *)task_dispatch_mutex_handle, NULL, 1);
      st = &msx_strm_slots[stid];
      s = st->state;
      switch (s) {
      case STREAM_STATE_STARTING:
        st->state = 0;
        if ((pb_disp_flag_w & 1) == 0) {
          SAL_FREE(msx_hw_hooks, F5_PTR(void, st->buf));
        }
        break;
      case STREAM_STATE_PLAYING:
        audio_stream_slot_stop_decode(st);
        st->state = 3;
        st->state2 = 4;
        break;
      }
      osSendMesg((void *)task_dispatch_mutex_handle, NULL, 0);
    }
  }
}


/* --- member 3: sndStreamMixParameter --- */
/* musyx: stream.c (sndStreamMixParameter) */


void SetHWMix(u32 voice, u32 vol, u32 pan, u32 span, u32 fx);

static __inline__ u32 _FindStream_n64_g11(u32 id) {
    u32 i;
    for (i = 0; i < 2; ++i) {
        STREAM_SLOT_N64 *s = &msx_strm_slots[i];
        if (s->state != 0 && s->id == id) {
            return i;
        }
    }
    return INVALID_HANDLE_U32;
}

void sndStreamMixParameter(u32 id, u8 vol, u8 pan, u8 span, u8 fx) {
    u32 slot;
    if (msx_strm_active) {
        osRecvMesg((void *)task_dispatch_mutex_handle, 0, 1);
        slot = _FindStream_n64_g11(id);
        if (slot != INVALID_HANDLE_U32) {
            STREAM_SLOT_N64 *st = msx_strm_slots;
            if (st[slot].voice != -1) {
                SetHWMix(st[slot].voice, vol, pan, span, fx);
            }
            st[slot].pan = pan;
            st[slot].span = span;
            st[slot].vol = vol;
        }
        osSendMesg((void *)task_dispatch_mutex_handle, 0, 0);
    }
}

/* --- member 4: streamHandle --- */
/* musyx: stream.c (streamHandle) */
/* @rodata_f32 0x43200000=kStreamHandle_BytesPerFrame 0x4f000000=kRodata_streamHandle_two31_f32 */


void streamHandle(void) {
    s32 i;
    STREAM_SLOT_N64 *st;
    if (msx_strm_active == 0) {
        return;
    }
    osRecvMesg(task_dispatch_mutex_handle, 0, 1);
    for (i = 0; i < 2; i++) {
        st = &msx_strm_slots[i];
        if (st->state != 0) {
            audio_stream_decode_pump(st);
            switch (st->state) {
            case STREAM_STATE_STARTING:
                if (st->decode_state == 2) {
                    st->played = 0;
                    st->state = 2;
                    st->totalTime = ((f32)st->total_frames * 160.0f) / st->frq;
                    audio_stream_slot_activate_decode(st);
                    st->voice = hwStreamAllocStudio(st->prio, F5_PTR(void, st->buf), st->bufLen, (u32)st->frq, st->vol, st->pan, st->span, st->fx, st->studio, streamUpdateCallback, i);
                    if (st->voice == -1) {
                        audio_stream_slot_stop_decode(st);
                        if ((pb_disp_flag_w & 1) == 0) {
                            SAL_FREE(msx_hw_hooks, F5_PTR(void, st->buf));
                        }
                        st->state = 0;
                    }
                }
                break;
            case STREAM_STATE_PLAYING:
                if (st->decode_state == 4) {
                    st->state = 3;
                    st->state2 = 4;
                }
                break;
            case STREAM_STATE_STOPPING:
                if (st->state2 == 0) {
                    if ((pb_disp_flag_w & 1) == 0) {
                        SAL_FREE(msx_hw_hooks, F5_PTR(void, st->buf));
                    }
                    st->state = 0;
                } else {
                    if (st->state2 == 2) {
                        hwStreamUnblockVoice(st->voice);
                        st->voice = -1;
                    }
                    st->state2--;
                }
                break;
            }
        }
    }
    osSendMesg(task_dispatch_mutex_handle, 0, 0);
}

/* --- member 5: sndStreamGetPos --- */
/* @rodata_f64 0x41f0000000000000=kRodata_stream_position_seconds_and_total_time_two32_f64 */


static __inline__ u32 _FindStream_n64_g13(u32 id) {
    u32 i;
    for (i = 0; i < 2; ++i) {
        STREAM_SLOT_N64 *s = &msx_strm_slots[i];
        if (s->state != 0 && s->id == id) {
            return i;
        }
    }
    return INVALID_HANDLE_U32;
}

f32 sndStreamGetPos(u32 id, f32 *timeOut) {
    f32 pos = 0.0f;
    u32 slot;
    if (id != INVALID_HANDLE_U32 && msx_strm_active) {
        osRecvMesg((void *)task_dispatch_mutex_handle, 0, 1);
        slot = _FindStream_n64_g13(id);
        if (slot != INVALID_HANDLE_U32) {
            STREAM_SLOT_N64 *st = msx_strm_slots;
            if (st[slot].state == 2) {
                pos = (f32)st[slot].played / st[slot].frq;
            }
            *timeOut = (msx_strm_slots + slot)->totalTime;
        }
        osSendMesg((void *)task_dispatch_mutex_handle, 0, 0);
    }
    return pos;
}

/* --- member 6: streamSetTable --- */
/* musyx: stream.c (streamSetTable, iso:streamSetTable, n64_ijim) */


u32 streamSetTable(void *dir, void *samples) {
  if (msx_strm_active) {
    if (seek_entry_tbl_pp != 0 && msx_strm_seek_alloc != 0) {
      SAL_FREE(msx_hw_hooks, (u32 *)seek_entry_tbl_pp);
    }
    if (((u32)dir & 0xF0000000) != 0x80000000) {
      u32 *tmp;
      msx_strm_dir_rom = (u32)(SAL_TRANS_ADDR(msx_hw_hooks, dir));
      seek_payload_base_w = (u32)(msx_strm_dir_rom);
      if ((tmp = (u32 *)SAL_MALLOC(msx_hw_hooks, 4, 0)) == NULL) {
          return 0;
      }
      msx_strm_dma(tmp, (void *)msx_strm_dir_rom, 4);
      seek_entry_count_w = F5_BE32(*tmp);
      SAL_FREE(msx_hw_hooks, tmp);
      if ((seek_entry_tbl_pp = (u32)SAL_MALLOC(msx_hw_hooks, seek_entry_count_w * 4, 0)) == 0) {
          return 0;
      }
      msx_strm_dma((u32 *)seek_entry_tbl_pp, (u8 *)msx_strm_dir_rom + 4, seek_entry_count_w * 4);
      F5_BE32_ARRAY_SWAP(F5_PTR(u32, seek_entry_tbl_pp), seek_entry_count_w);
      msx_strm_seek_alloc = 1;
    } else {
      void *p;
      msx_strm_dir_rom = (u32)(dir);
      p = SAL_TRANS_ADDR(msx_hw_hooks, samples);
      seek_entry_count_w = *(u32 *)dir;
      seek_payload_base_w = (u32)(p);
      seek_entry_tbl_pp = (u32)dir + 4;
      msx_strm_seek_alloc = 0;
    }
    return 1;
  }
  return 0;
}


/* --- member 7: streamInit --- */
/* musyx: stream.c (streamInit, iso:streamInit, n64_ijim) */


void streamInit(u32 flags) {
  u32 i;
  pb_disp_flag_w = flags;
  seek_entry_tbl_pp = 0;
  for (i = 0; i < 2; ++i) {
    audio_stream_slot_init(&msx_strm_slots[i], 0, 0, 0, 0);
    msx_strm_slots[i].state = 0;
  }
  task_dispatch_mutex_handle = (u32)(engine_mutex_create());
  if (pb_disp_flag_w & 1) {
    u32 sz = hwStreamGetBufSize(0x10E0);
    for (i = 0; i < 2; ++i) {
      msx_strm_prealloc[i] = (u32)SAL_MALLOC(msx_hw_hooks, sz, 0);
      os_inval_dcache((void *)msx_strm_prealloc[i], sz);
    }
  }
  mixer_pre_update_cb_pp = (u32)streamHandle;
  msx_strm_active = 1;
  msx_strm_next_id = 0;
}


/* --- member 8: streamExit --- */
/* musyx: stream.c (streamExit, inl_prev:streamExit, n64_ijim) */

static __inline__ void _streamWaitAllIdle_n64(void);
static __inline__ void _streamWaitAllIdle_n64(void) {
  s32 i;
  do {
    for (i = 0; i < 2 && msx_strm_slots[i].state == 0; ++i) {
    }
#ifdef PC_PORT
    /* PC_PORT: N64 hardware interrupts preempt this spin-wait so the MusyX audio
     * thread can run streamHandle() and drain msx_strm_slots[i].state to 0.
     * On PC's cooperative fiber scheduler, yield explicitly when a slot is still busy. */
    if (i != 2) {
      extern void osYieldThread(void);
      osYieldThread();
    }
#endif
  } while (i != 2);
}
void streamExit(void) {
  s32 i;
  for (i = 0; i < 2; ++i) {
    u8 st;
    osRecvMesg((void *)task_dispatch_mutex_handle, NULL, 1);
    st = msx_strm_slots[i].state;
    switch (st) {
    case STREAM_STATE_STARTING:
      msx_strm_slots[i].state = 0;
      if ((pb_disp_flag_w & 1) == 0) {
        SAL_FREE(msx_hw_hooks, F5_PTR(void, msx_strm_slots[i].buf));
      }
      break;
    case STREAM_STATE_PLAYING:
      audio_stream_slot_stop_decode(&msx_strm_slots[i]);
      msx_strm_slots[i].state = 3;
      msx_strm_slots[i].state2 = 4;
      break;
    }
    osSendMesg((void *)task_dispatch_mutex_handle, NULL, 0);
  }
  _streamWaitAllIdle_n64();
  msx_strm_active = 0;
  hwDisableIrq();
  mixer_pre_update_cb_pp = 0;
  msx_strm_shutdown_dma();
  hwEnableIrq();
  if (seek_entry_tbl_pp != 0 && msx_strm_seek_alloc != 0) {
    SAL_FREE(msx_hw_hooks, (u32 *)seek_entry_tbl_pp);
  }
  if (pb_disp_flag_w & 1) {
    for (i = 0; i < 2; ++i) {
      SAL_FREE(msx_hw_hooks, (void *)msx_strm_prealloc[i]);
    }
  }
}


/* --- member 9: sndStreamCheck --- */
/* musyx: stream.c (sndStreamCheck, inl_prev:sndStreamCheck, n64_ijim) */


static __inline__ u32 _FindStream_n64_g17(u32 id);
static __inline__ u32 _FindStream_n64_g17(u32 id) {
  u32 i;
  for (i = 0; i < 2; ++i) {
    STREAM_SLOT_N64 *s = &msx_strm_slots[i];
    if (s->state != 0 && s->id == id) {
        return i;
    }
  }
  return INVALID_HANDLE_U32;
}
u32 sndStreamCheck(u32 id) {
  if (msx_strm_active) {
    if ((id = _FindStream_n64_g17(id)) == INVALID_HANDLE_U32) {
        return 0;
    }
    return msx_strm_slots[id].state != 0;
  }
  return 0;
}


/* --- member 10: _streamWaitAllIdle --- */
/* musyx: stream.c (_streamWaitAllIdle, iso:_streamWaitAllIdle, n64_ijim) */


void _streamWaitAllIdle(void) {
  s32 i;
  do {
    for (i = 0; i < 2 && msx_strm_slots[i].state == 0; ++i) {
    }
#ifdef PC_PORT
    /* PC_PORT: N64 hardware interrupts preempt this spin-wait so the MusyX audio
     * thread can run streamHandle() and drain msx_strm_slots[i].state to 0.
     * On PC's cooperative fiber scheduler, yield explicitly when a slot is still busy. */
    if (i != 2) {
      extern void osYieldThread(void);
      osYieldThread();
    }
#endif
  } while (i != 2);
}


/* --- member 11: streamUpdateCallback --- */


s32 streamUpdateCallback(s32 bufPtr, s32 deltaLen, s32 totalPosArg, s32 wrapPos, s32 slotIdx)
{
  s32 advanceBytes;
  s32 playedAdvanceWord;
  STREAM_SLOT_N64 *streamSlot;
  if (msx_strm_active != 0)
  {
    streamSlot = &msx_strm_slots[slotIdx];
    advanceBytes = deltaLen + wrapPos;
    consume_stream_counter_clamped_by_remaining(streamSlot, advanceBytes);
    playedAdvanceWord = advanceBytes;
    streamSlot->played = (s32) (streamSlot->played + playedAdvanceWord);
  }
  return 0;
}

/* --- member 12: streamDmaCallback --- */

void streamDmaCallback(u32 dmaSrc,u32 dmaDst,u32 dmaLenUnused,u32 releaseQueuePtr)

{
  stream_dma_enqueue_no_wait(dmaDst,dmaSrc,dmaLenUnused);
  osSendMesg(releaseQueuePtr,0,1);
  return;
}
