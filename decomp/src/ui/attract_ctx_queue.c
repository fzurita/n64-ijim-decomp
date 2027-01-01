/* MATCHING TIER-1 GROUP TU (13 fns): audio_music_ctx_init + audio_seq_stream_worker + audio_music_ctx_shutdown + audio_master_volumes_apply + audio_voice_volume_scale + audio_seq_preload + audio_seq_unload + audio_seq_async_play_post + audio_seq_play + audio_seq_stop + audio_seq_fade_volume + audio_seq_group_push + audio_seq_group_pop
   union 0x41009680..0x41009fe4 (2404 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): audio_music_ctx_init --- */


extern char g_audio_sound_pool_path;
extern char g_audio_sound_sdir_path;
extern char g_audio_sound_proj_path;
extern char g_audio_sound_samp_path;
extern char g_audio_mort_stream_name;
extern char g_audio_stream_task_name;
extern s32 drive_ring_active_slot;
extern u16 canvas_overlay_u16[];
extern u8 g_audio_ctx_active_flag;
extern void audio_seq_stream_worker();
extern void *heap_alloc(u32, u16);
extern void mem_zero_dcache(void *, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void *res_load_by_name(void *);
extern s32 osRecvMesg();
extern s32 drive_ring_post_open(s32, s32, void *, s32);
extern void sndAddStudioInput(s32, void *);
#ifdef PC_PORT
/* sndPushGroup in musyx/runtime/s_data.c returns bool (u32) and takes pointer args;
 * match its exact prototype on x86-64 so return and 64-bit pointer ABIs agree. */
extern u32 sndPushGroup(void *, u16, void *, void *, void *);
#else
extern s32 sndPushGroup(s32, s32, s32, void *, void *);
#endif
extern void audio_master_volumes_apply();
extern void sndVolume(u8, u16, u8);
extern void sndFXAssignVolGroup2FXId(u16, u8);
extern void streamInit(u32);
extern u32 streamSetTable(s32, void *);
extern s32 engine_mutex_create(void);
extern s32 msgq_heap_init(s32);
extern void *engine_task_alloc_thunk(u32, u32, u8, void (*)(void), void *);
extern void engine_task_start(void *);

extern u32 world_ptr;
extern u32 ctx_queue_slot_ptr;
extern Rs3dKeyPair g_audio_seq_group_map[];
extern char g_audio_seq_path_fmt;
extern AudioSeqReq *blocking_acquire_wrapper(void *);
extern void heap_free(void *);
extern s32 sprintf(char *, const char *, ...);
extern void audio_seq_group_push();
extern u32 sndSeqPlayEx(u16, u16, void *, void *, u8);
extern int drive_ring_post_close();
extern int engine_task_destroy();
extern int sndSilence();
extern int sndIsIdle();
extern int streamExit();
extern int _streamWaitAllIdle();
extern s32 sndMasterVolume();
extern s32 sndOutputMode();
extern u8 g_engine_game_state;
extern u8 g_audio_voice_gain_scale;
extern s32 fmt_snprintf(char *, const char *, ...);
extern void audio_seq_group_pop();
extern void sync_release_pair_post();
extern void sndSeqVolume(u8, u16, u32, u8);
extern s32 sndSeqStop();
extern s32 osSendMesg();
extern void sndPopGroup(void);

AudioMusicCtx *audio_music_ctx_init(void)
{
  AudioMusicCtx *ctx = heap_alloc(0x4B4, 0);
  s32 handle;
  mem_zero_dcache(ctx, 0x4B4);
  mem_fill_byte_fast(ctx->seq_handles, 0xFF, 0x22C);
  ctx->sound_pool = (u32)res_load_by_name(&g_audio_sound_pool_path);
  ctx->sound_sdir = (u32)res_load_by_name(&g_audio_sound_sdir_path);
  ctx->sound_proj = (u32)res_load_by_name(&g_audio_sound_proj_path);
  ctx->rom_handle_a = drive_ring_post_open(0, drive_ring_active_slot, &g_audio_sound_samp_path, 0);
  ctx->snd_active_u16 = 0xA0;
  ctx->studio_fx_id_a = 0x65;
  ctx->studio_fx_id_b = 0x9D;
  ctx->studio_vol_left = 0x63;
  ctx->studio_vol_right = 0x63;
  ctx->studio_send_a = 2;
  ctx->studio_send_b = 0x68;
  ctx->studio_active_flag = 1;
  ctx->studio_master_vol = 0x7F;
  ctx->studio_dry_mix = 0;
  ctx->studio_coeff_a = 0x51E;
  ctx->studio_coeff_b = 0xF5C;
  ctx->studio_coeff_c = 0x1999;
  ctx->studio_coeff_d = 0x800;
  if (canvas_overlay_u16[0] != 0)
  {
    sndAddStudioInput(0, &ctx->snd_active_u16);
  }
#ifdef PC_PORT
  /* Pass 64-bit pointer args via F5_PTR to match sndPushGroup prototype on x86-64. */
  sndPushGroup(F5_PTR(void, ctx->sound_proj), 0, F5_PTR(void, ctx->rom_handle_a), F5_PTR(void, ctx->sound_sdir), F5_PTR(void, ctx->sound_pool));
#else
  sndPushGroup(F5_PTR(void, ctx->sound_proj), 0, ctx->rom_handle_a, F5_PTR(void, ctx->sound_sdir), F5_PTR(void, ctx->sound_pool));
#endif
  audio_master_volumes_apply();
  sndVolume(0x69, 0, 0xFD);
  sndVolume(0x7F, 0, 0xFE);
  sndVolume(0x4B, 0, 0);
  sndFXAssignVolGroup2FXId(0x16F, 0);
  sndFXAssignVolGroup2FXId(0x2FA, 0);
  ctx->rom_handle_b = drive_ring_post_open(0, drive_ring_active_slot, &g_audio_mort_stream_name, 1);
  streamInit(1);
  streamSetTable(ctx->rom_handle_b, 0);
  mem_fill_byte_fast(ctx->seq_group_keys, 0xFF, 8);
  ctx->mutex = engine_mutex_create();
  ctx->req_queue = msgq_heap_init(8);
  ctx->worker_task = (u32)engine_task_alloc_thunk(4, 0x800, 4, audio_seq_stream_worker, &g_audio_stream_task_name);
  engine_task_start(F5_PTR(void, ctx->worker_task));
  g_audio_ctx_active_flag = 1;
  return ctx;
}
/* --- member 1: audio_seq_stream_worker --- */


void audio_seq_stream_worker(void) {
    char name_buf[0x40];
    AudioSeqFadeCfg cfg;
    AudioMusicCtx *qctx;

    mem_zero_dcache(&cfg, 0x20);
    cfg.flags = 4;
    cfg.vol_time = 0;
#ifdef PC_PORT
    /* PC_PORT: On retail N64, audio_seq_stream_worker runs immediately during
     * frontend_canvas_init() while world_ptr == 0 and latches ctx_queue_slot_ptr
     * before iq_shop_screen_run() calls world_ctx_level_change_init() (which sets
     * world_ptr = &main_world_ctx_block with queue_ctx == 0). On PC's cooperative
     * fiber scheduler, the worker can start after world_ctx_level_change_init(),
     * seeing world_ptr != 0 with queue_ctx == 0 (SIGSEGV). Fall back to
     * ctx_queue_slot_ptr whenever ((WorldCtx *)world_ptr)->queue_ctx is NULL. */
    if (world_ptr != 0 && ((WorldCtx *)world_ptr)->queue_ctx != 0) {
        qctx = F5_PTR(AudioMusicCtx, ((WorldCtx *)world_ptr)->queue_ctx);
    } else {
        qctx = (AudioMusicCtx *)ctx_queue_slot_ptr;
    }
    if (qctx == NULL) {
        return;
    }
#else
    if (world_ptr != 0) {
        qctx = F5_PTR(AudioMusicCtx, ((WorldCtx *)world_ptr)->queue_ctx);
    } else {
        qctx = (AudioMusicCtx *)ctx_queue_slot_ptr;
    }
#endif
    while (1) {
        AudioSeqReq *msg = blocking_acquire_wrapper(F5_PTR(void, qctx->req_queue));
        s32 key = msg->key_id;
        u8 extra = msg->flag_byte;
        u8 *flag_ptr = F5_PTR(u8, msg->param_val);
        s32 found;
        s32 i;

        heap_free(msg);
        if (F5_PTR(void, qctx->seq_data[key]) != 0) {
            *flag_ptr = 0;
            continue;
        }
        sprintf(name_buf, &g_audio_seq_path_fmt, key);
        qctx->seq_data[key] = (u32)res_load_by_name(name_buf);
        audio_seq_group_push(qctx, key);
        cfg.vol_target = extra;
        found = -1;
        for (i = 0; i < 0x8B; i++) {
            if (g_audio_seq_group_map[i].key == key) {
                found = g_audio_seq_group_map[i].val;
                break;
            }
        }
        qctx->seq_handles[key] = sndSeqPlayEx((u16)found, key, F5_PTR(void, qctx->seq_data[key]), &cfg, 0);
        *flag_ptr = 0;
    }
}
/* --- member 2: audio_music_ctx_shutdown --- */

void audio_music_ctx_shutdown(AudioMusicCtx *ctx)
{
  s32 poll_result;

  osRecvMesg(ctx->mutex, 0, 1);
  engine_task_destroy(ctx->worker_task);
  heap_free(ctx->mutex);
  heap_free(ctx->req_queue);
  _streamWaitAllIdle();
  sndSilence();
  do {
    poll_result = sndIsIdle();
#ifdef PC_PORT
    /* PC_PORT: On N64 hardware interrupts preempt this spin-wait so the MusyX audio
     * thread finishes decaying active voices and flips sndIsIdle() to non-zero;
     * on PC's cooperative fiber scheduler, yield explicitly while voices are still active. */
    if (poll_result == 0) {
      extern void osYieldThread(void);
      osYieldThread();
    }
#endif
  } while (poll_result == 0);
  streamExit();
  drive_ring_post_close(ctx->rom_handle_a);
  drive_ring_post_close(ctx->rom_handle_b);
}

/* --- member 3: audio_master_volumes_apply --- */


void audio_master_volumes_apply(void) {
    sndMasterVolume(((EngineGameState *)(&g_engine_game_state))->gain_b[0], 0, 1, 0);
    sndMasterVolume(((EngineGameState *)(&g_engine_game_state))->gain_b[1], 0, 0, 1);
    sndOutputMode(((u32) ((EngineGameState *)(&g_engine_game_state))->opt_flags.w >> 2) & 1);
}

/* --- member 4: audio_voice_volume_scale --- */

s32 audio_voice_volume_scale(s32 gainInputByteWord) {
    return ((g_audio_voice_gain_scale * (gainInputByteWord & 0xFF)) / 127) & 0xFF;
}

/* --- member 5: audio_seq_preload --- */

void audio_seq_preload(AudioMusicCtx *ctx, s32 slotIndexValue)
{
  u8 path_buf[64];

  fmt_snprintf(path_buf, &g_audio_seq_path_fmt, slotIndexValue);
  ctx->seq_data[slotIndexValue] = (u32)res_load_by_name(path_buf);
  audio_seq_group_push(ctx, slotIndexValue);
}

/* --- member 6: audio_seq_unload --- */
void audio_seq_unload(void *owner_rec_ptr, s32 slot_idx)
{
  unsigned char pad;
  u8 *ownerSlotArrayPtr;
  u8 **ownerSlotArrayLocalAddr;
  F5_PTR_CELL(void) *targetSlotPtrPtr;
  F5_PTR_CELL(void) *slots;
  F5_PTR_CELL(void) *ownerSlotsPtr;
  ownerSlotArrayLocalAddr = &ownerSlotArrayPtr;
  if (1)
  {
    audio_seq_group_pop(owner_rec_ptr, slot_idx);
    ;
    do
    {
      targetSlotPtrPtr = &slots[slot_idx];
      ownerSlotArrayPtr = ((u8 *) owner_rec_ptr) - (-0x3C);
      slots = (ownerSlotsPtr = (F5_PTR_CELL(void) *) (*ownerSlotArrayLocalAddr));
    }
    while (0);
    ;
    targetSlotPtrPtr = &slots[slot_idx];
    ;
    {
      heap_free(F5_PTR_LOAD(targetSlotPtrPtr, void));
      F5_PTR_SET(slots[slot_idx], void, 0);
    }
  }
}

/* --- member 7: audio_seq_async_play_post --- */

void audio_seq_async_play_post(s32 block_key_u16_p1, s32 block_flag_u8_p2, u32 block_value_u32_p3)
{
  AudioSeqReq *req;
  AudioMusicCtx *owner_ctx;
  u32 dst_stream_handle;

#ifdef PC_PORT
  /* PC_PORT: Mirror audio_seq_stream_worker() fallback when world_ptr is bound
   * by world_ctx_level_change_init() (IQ shop) with queue_ctx == 0; retail N64
   * only invokes audio_seq_async_play_post from gameplay where queue_ctx != 0. */
  if (world_ptr != 0 && ((WorldCtx *)world_ptr)->queue_ctx != 0) {
    owner_ctx = F5_PTR(AudioMusicCtx, ((WorldCtx *)world_ptr)->queue_ctx);
  } else {
    owner_ctx = (AudioMusicCtx *)ctx_queue_slot_ptr;
  }
  if (owner_ctx == NULL) {
    return;
  }
#else
  owner_ctx = F5_PTR(AudioMusicCtx, ((WorldCtx *)world_ptr)->queue_ctx);
#endif
  req = (AudioSeqReq *)heap_alloc(sizeof(AudioSeqReq), 0);
  mem_zero_dcache((u32)req, sizeof(AudioSeqReq));
  req->flag_byte = (u8)block_flag_u8_p2;
  dst_stream_handle = owner_ctx->req_queue;
  req->key_id = (u16)block_key_u16_p1;
  req->param_val = block_value_u32_p3;
  sync_release_pair_post(dst_stream_handle, req);
}

/* --- member 8: audio_seq_play --- */


void audio_seq_play(AudioMusicCtx *ctx, s32 key, s32 ch) {
    s32 found = -1;
    s32 i;
    u32 res;

    for (i = 0; i < 0x8B; i++) {
        if (g_audio_seq_group_map[i].key == key) {
            found = g_audio_seq_group_map[i].val;
            break;
        }
    }
    res = sndSeqPlayEx((u16)found, (u16)key, F5_PTR(void, ctx->seq_data[key]), 0, 0);
    ctx->seq_handles[key] = res;
    sndSeqVolume((u8)ch, 0xF, res, 0);
}
/* --- member 9: audio_seq_stop --- */

void audio_seq_stop(AudioMusicCtx *ctx, s32 slotIndex) {
    sndSeqStop(ctx->seq_handles[slotIndex], slotIndex * 4);
}

/* --- member 10: audio_seq_fade_volume --- */


void audio_seq_fade_volume(AudioMusicCtx *ctx, s32 idx, s32 ch, f32 sec) {
    u8 ch_byte = (u8)ch;
    u16 ms = (u16)(u32)(sec * 1000.0f);
    sndSeqVolume(ch_byte, ms, ctx->seq_handles[idx], ch == 0);
}

/* --- member 11: audio_seq_group_push --- */

void audio_seq_group_push(AudioMusicCtx *ctx, s32 key) {
    s32 found;
    s32 i;

    osRecvMesg(F5_PTR(void, ctx->mutex), 0, 1);
    ctx->seq_group_keys[ctx->seq_group_count] = key;
    ctx->seq_group_active[ctx->seq_group_count] = 1;
    ctx->seq_group_count++;
    found = -1;
    for (i = 0; i < 0x8B; i++) {
        if (g_audio_seq_group_map[i].key == key) {
            found = g_audio_seq_group_map[i].val;
            break;
        }
    }
#ifdef PC_PORT
    /* Pass 64-bit pointer args via F5_PTR to match sndPushGroup prototype on x86-64. */
    sndPushGroup(F5_PTR(void, ctx->sound_proj), (u16)found, F5_PTR(void, ctx->rom_handle_a), F5_PTR(void, ctx->sound_sdir), F5_PTR(void, ctx->sound_pool));
#else
    sndPushGroup(ctx->sound_proj, (u16)found, ctx->rom_handle_a, F5_PTR(void, ctx->sound_sdir), F5_PTR(void, ctx->sound_pool));
#endif
    osSendMesg(F5_PTR(void, ctx->mutex), 0, 0);
}
/* --- member 12: audio_seq_group_pop --- */


void audio_seq_group_pop(AudioMusicCtx *ctx, s32 key) {
    s32 top_idx;

    osRecvMesg(F5_PTR(void, ctx->mutex), 0, 1);
    top_idx = ctx->seq_group_count - 1;
    if (ctx->seq_group_keys[top_idx] == key) {
        sndPopGroup();
        ctx->seq_group_active[top_idx] = 0;
        ctx->seq_group_keys[top_idx] = 0xFF;
        ctx->seq_group_count--;
        while (ctx->seq_group_count != 0) {
            top_idx = ctx->seq_group_count - 1;
            if (ctx->seq_group_active[top_idx] != 0) {
                break;
            }
            sndPopGroup();
            ctx->seq_group_keys[top_idx] = 0xFF;
            ctx->seq_group_count--;
        }
    } else {
        s32 i;
        for (i = 0; i < ctx->seq_group_count; i++) {
            if (ctx->seq_group_keys[i] == key) {
                ctx->seq_group_active[i] = 0;
                break;
            }
        }
    }
    osSendMesg(F5_PTR(void, ctx->mutex), 0, 0);
}
