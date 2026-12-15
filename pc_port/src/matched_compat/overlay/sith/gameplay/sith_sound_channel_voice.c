/* MATCHING TIER-1 GROUP TU (22 fns): sithSoundMixer_Update + sithSoundMixer_PlaySound + sithSoundMixer_FadeVolume + sithSoundMixer_UpdateSectorAmbient + sithSoundMixer_FadePitch + sithSoundMixer_CalcCameraRelativeSoundMix + sithSoundMixer_Startup + sithSoundMixer_Resume + sithSoundMixer_Pause + sithSoundMixer_IsVoicePlaying + sithSoundMixer_PlaySoundPos + sithSoundMixer_IsChannelActive + sithSoundMixer_IsThingFadingVol + sithSoundMixer_SetSectorAmbientSound + sithSoundMixer_PlaySoundThing + sithSoundMixer_FadeVolumeThing + sithSoundMixer_SetPitchThing + sithSoundMixer_StopAllSoundsThing + sithSoundMixer_StopAll + sithSoundMixer_FlushPendingFades + sithSoundMixer_QuantizeVolumeByte + sithSoundMixer_IsNonVoiceSound
   union 0x41087430..0x4108961c (8684 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_ui_types.h"
#include "sith_types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): sithSoundMixer_Update --- */
/* FRESH RESTART candidate: sithSoundMixer_Update @ 0x41087430 (2012 B, overlay)
 * Generated fresh: m2c (preproc jr31->ra) over retail asm + struct recovery from
 * Tier-1 matched neighbours (AudioChanSlot in sithSoundMixer_FadeVolume.c /
 * sithSoundMixer_UpdateSectorAmbient.c; Vec3+sithSoundMixer_CalcCameraRelativeSoundMix sig in sithSoundMixer_CalcCameraRelativeSoundMix.c;
 * sithSoundMixer_QuantizeVolumeByte sig in its Tier-1 file). Profile gcc295_fpfix_o2_r4k_cop1_gas0.
 * Fresh hypothesis under test: ONE loop-invariant `chan_dead = -1` variable used at
 * EVERY f4=-1 store (retail keeps -1 in callee-saved $s2=$18 across the loop;
 * installed dw281 form used the variable only at case1, letting greg rematerialize
 * addiu $v0,-1 at that sole use -> BB63 STRUCT-DIFF).
 */


extern f32 math_sin(f32);
extern s32 sndSeqGetValid(s32);
extern void sndSeqSpeed(s32, u32);
extern void sndPauseVolume(s32, s32, s32);
extern s32 sndFXStartEx(u16, s32, s32, s32);
extern s32 sndFXKeyOff();
extern void sndFXPanning(u32, u8);
extern void sndFXSurroundPanning(s32, u8);
extern void sndFXPitchbend(s32, s16);
extern void sndFXVolume(s32, u8);
extern s32 sndFXCheck(s32);
extern s32 sndStreamAlloc(u16, s32, s32, s32, s32, s32, s32, s32);
extern void sndStreamFree();
extern void sndStreamMixParameter(u32, u8, u8, u8, u8);
extern s32 sndStreamCheck(s32);
extern void audio_seq_unload(WorldSub *, s32);
extern void audio_seq_fade_volume(void *, s32, s32, f32);
extern void sithSoundMixer_CalcCameraRelativeSoundMix(F5Vec3f *pSrcPos, f32 baseVol, f32 minDist, f32 maxDist, f32 *pOutVol, s16 *pOutPan1, s16 *pOutPan2);
extern u8 sithSoundMixer_QuantizeVolumeByte(f32 gainFloatValue, s32 gainKindSelector);
/* MusyX stream asset bank IDs exempt from speech-ducking in sithSoundMixer_IsNonVoiceSound */
typedef enum SithNonVoiceStreamId {
    SITH_STREAM_NONVOICE_000 = 0x000,
    SITH_STREAM_NONVOICE_001 = 0x001,
    SITH_STREAM_NONVOICE_002 = 0x002,
    SITH_STREAM_NONVOICE_088 = 0x088,
    SITH_STREAM_NONVOICE_089 = 0x089,
    SITH_STREAM_NONVOICE_216 = 0x216,
    SITH_STREAM_NONVOICE_217 = 0x217,
    SITH_STREAM_NONVOICE_218 = 0x218,
    SITH_STREAM_NONVOICE_276 = 0x276,
    SITH_STREAM_NONVOICE_277 = 0x277,
    SITH_STREAM_NONVOICE_278 = 0x278,
    SITH_STREAM_NONVOICE_279 = 0x279,
    SITH_STREAM_NONVOICE_27A = 0x27A,
    SITH_STREAM_NONVOICE_27B = 0x27B,
    SITH_STREAM_NONVOICE_27C = 0x27C
} SithNonVoiceStreamId;

extern s32 sithSoundMixer_IsNonVoiceSound(u16 soundIdU16);

extern u32 world_ptr;
extern f32 frame_dt;
extern u8 sithCamera_bLetterboxActive;
extern AudioChanSlot sithSound_aChannelSlots[64];
extern f32 frame_dt_accum_f;
extern f32 frame_dt_countdown_f;

extern u32 heap_free_cell_size_sum(void);
extern s32 audio_voice_volume_scale(u8);
extern void audio_seq_async_play_post(u16, u8, u8 *);
extern u8 sithSound_bStreamPoolEnabled;
extern s32 sithSound_nextChannelId;
extern u8 roster_gated_s16_scale_table[];
extern u8 sithSound_bMixerMuted;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern u32 sithSound_pCurSectorMusicDesc;
extern s32 sithSound_curSectorMusicChannel;
extern f32 __cosf(f32);
extern F5_PTR_CELL(SithPlayerControlBlock) player_ctrl_ptr;
extern f32 vec3_normalize(SithVec3Padded *);
extern f32 vec3_length(F5Vec3fPadded *);

void sithSoundMixer_Update(void) {
    f32 panVolOutFloat;
    f32 panVolScaledOutFloat;
    s32 has_voice = 0;
    s32 chan_dead;
    s32 i;
    f32 t;

    frame_dt_accum_f += frame_dt;
    for (i = 0; i < 64; i++) {
        AudioChanSlot *ch = &sithSound_aChannelSlots[i];
        chan_dead = -1;
        if ((ch->chan_id != chan_dead) || (ch->keyed_off != 0)) {
            switch (ch->kind) {
            case SITH_SOUND_KIND_FX:
                if ((ch->keyed_off == 0) && (sndFXCheck(ch->handle) == chan_dead)) {
                    if ((ch->flags & 1) && ((ch->handle = sndFXStartEx(ch->sound_id, 0xFF, ch->pan_l.b.lo, 0)) != chan_dead)) {
                        if (ch->positional == 0) {
                            sndFXVolume(ch->handle, sithSoundMixer_QuantizeVolumeByte(ch->vol, 0));
                            sndFXSurroundPanning(ch->handle, ch->pan_r.b.lo);
                        }
                        goto f50_check;
                    }
                    goto fail_chan;
                }
                goto f50_check;
            fail_chan:
                ch->chan_id = chan_dead;
                break;
            f50_check:
                if (ch->positional != 0) {
                    SithThing *pos = ((SithThing *)ch->actor);
                    if (pos != NULL) {
                        ch->pos.x = pos->pos.x;
                        ch->pos.y = pos->pos.y;
                        ch->pos.z = pos->pos.z;
                    }
                    /* [pc_port LE] Pass &ch->pan_l.w / &ch->pan_r.w directly (pan_l.b.hi is at +1 on LE). */
                    sithSoundMixer_CalcCameraRelativeSoundMix(((F5Vec3f *)&ch->pos), ch->vol, ch->min_dist, ch->max_dist, &panVolOutFloat, &ch->pan_l.w, &ch->pan_r.w);
                    if ((panVolOutFloat > 0.0f) && (ch->keyed_off != 0)) {
                        ch->handle = sndFXStartEx(ch->sound_id, 0xFF, ch->pan_l.b.lo, 0);
                        if (ch->handle != chan_dead) {
                            ch->keyed_off = 0;
                        }
                    } else if ((panVolOutFloat == 0.0f) && (ch->keyed_off == 0)) {
                        sndFXKeyOff(ch->handle);
                        ch->keyed_off = 1;
                        ch->handle = 0;
                    }
                    if (ch->keyed_off == 0) {
                        sndFXVolume(ch->handle, sithSoundMixer_QuantizeVolumeByte(panVolOutFloat, 0));
                        sndFXPanning(ch->handle, ch->pan_l.b.lo);
                        sndFXSurroundPanning(ch->handle, ch->pan_r.b.lo);
                    }
                }
                goto update_envelopes;
            case SITH_SOUND_KIND_STREAM:
                if (sithSoundMixer_IsNonVoiceSound(ch->sound_id) == 0) {
                    has_voice = 1;
                }
                if (sndStreamCheck(ch->handle) == 0) {
                    if (!(ch->flags & 1)) {
                        goto fail_chan;
                    }
                    ch->handle = sndStreamAlloc(ch->sound_id, 0x2AF8, 0x80, sithSoundMixer_QuantizeVolumeByte(ch->vol, 2), ch->pan_l.b.lo, ch->pan_r.b.lo, 0, 0);
                    if (ch->handle == chan_dead) {
                        goto fail_chan;
                    }
                }
                if (ch->positional != 0) {
                    SithThing *pos = ((SithThing *)ch->actor);
                    if (pos != NULL) {
                        ch->pos.x = pos->pos.x;
                        ch->pos.y = pos->pos.y;
                        ch->pos.z = pos->pos.z;
                    }
                    sithSoundMixer_CalcCameraRelativeSoundMix(((F5Vec3f *)&ch->pos), ch->vol, ch->min_dist * 1.5f, ch->max_dist * 1.5f, &panVolScaledOutFloat, &ch->pan_l.w, &ch->pan_r.w);
                    sndStreamMixParameter(ch->handle, sithSoundMixer_QuantizeVolumeByte(panVolScaledOutFloat, 2), ch->pan_l.b.lo, ch->pan_r.b.lo, 0);
                }
                goto update_envelopes;
            case SITH_SOUND_KIND_SEQ:
                if (ch->block_post_u8 != 0) {
                    break;
                }
                if (sndSeqGetValid(F5_PTR(WorldSub, ((WorldCtx *)world_ptr)->queue_ctx)->seq_id_table[ch->handle]) == 0) {
                    audio_seq_unload(F5_PTR(WorldSub, ((WorldCtx *)world_ptr)->queue_ctx), ch->handle);
                    goto fail_chan;
                }
                if (ch->flags & 0x40) {
                    f32 s = math_sin((frame_dt_accum_f * 0.05f) - 1.5707964f);
                    sndSeqSpeed(
                        F5_PTR(WorldSub, ((WorldCtx *)world_ptr)->queue_ctx)->seq_id_table[ch->handle],
                        (u16)(u32)(((s * 0.275f) + 0.95f) * 256.0f));
                }
                goto update_envelopes;
            default:
            update_envelopes:
                if (ch->vol_t1 > 0.0f) {
                    t = (frame_dt_accum_f - ch->vol_t0) / (ch->vol_t1 - ch->vol_t0);
                    t = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);
                    if (t < 1.0f) {
                        ch->vol = (t * (ch->vol_target - ch->vol_start)) + ch->vol_start;
                    } else {
                        ch->vol = ch->vol_target;
                        ch->vol_t1 = 0.0f;
                    }
                    switch (ch->kind) {
                    case SITH_SOUND_KIND_FX:
                        if (ch->vol > 0.0f) {
                            if (ch->positional == 0) {
                                sndFXVolume(ch->handle, sithSoundMixer_QuantizeVolumeByte(ch->vol, 0));
                            }
                        } else {
                            if (ch->keyed_off == 0) {
                                sndFXKeyOff(ch->handle);
                            }
                            ch->chan_id = chan_dead;
                            ch->keyed_off = 0;
                        }
                        break;
                    case SITH_SOUND_KIND_SEQ:
                        audio_seq_fade_volume(F5_PTR(WorldSub, ((WorldCtx *)world_ptr)->queue_ctx), ch->handle, sithSoundMixer_QuantizeVolumeByte(ch->vol, 1), 0);
                        break;
                    case SITH_SOUND_KIND_STREAM:
                        if (ch->vol > 0.0f) {
                            if (ch->positional == 0) {
                                sndStreamMixParameter(ch->handle, sithSoundMixer_QuantizeVolumeByte(ch->vol, 2), ch->pan_l.b.lo, ch->pan_r.b.lo, 0);
                            }
                        } else {
                            sndStreamFree(ch->handle);
                            ch->chan_id = chan_dead;
                        }
                        break;
                    }
                }
                if (ch->pitch_t1 > 0.0f) {
                    t = (frame_dt_accum_f - ch->pitch_t0) / (ch->pitch_t1 - ch->pitch_t0);
                    t = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);
                    if (t < 1.0f) {
                        ch->pitch = (t * (ch->pitch_target - ch->pitch_start)) + ch->pitch_start;
                    } else {
                        ch->pitch = ch->pitch_target;
                        ch->pitch_t1 = 0.0f;
                    }
                    if (ch->kind == 0) {
                        s32 pitchBend = 0x2000;
                        if (!(fabsf(ch->pitch) <= 0.001f)) {
                            f32 p;
                            if (ch->pitch < 1.0f) {
                                p = 8192.0f - (((1.0f / ch->pitch) - 1.0f) * 8192.0f);
                            } else {
                                p = ((ch->pitch - 1.0f) * 8192.0f) + 8192.0f;
                            }
                            pitchBend = (s32)p;
                        }
                        {
                            s32 mask = ((s32)~pitchBend) >> 31;
                            s32 lt = (pitchBend < 0x4000);
                            sndFXPitchbend(ch->handle, mask & lt);
                        }
                    }
                }
                break;
            }
        }
    }
    if (has_voice != 0) {
        if (frame_dt_countdown_f == 0.0f) {
            if (sithCamera_bLetterboxActive != 0) {
                sndPauseVolume(0x46, 0x190, 0xFD);
                sndPauseVolume(0x46, 0x190, 0xFE);
            } else {
                sndPauseVolume(0x46, 0x190, 0xFD);
            }
        }
        frame_dt_countdown_f = 0.1f;
    } else if (frame_dt_countdown_f != 0.0f) {
        f32 rem = frame_dt_countdown_f - frame_dt;
        frame_dt_countdown_f = rem;
        if (rem <= 0.0f) {
            sndPauseVolume(0x7F, 0x258, 0xFF);
            frame_dt_countdown_f = 0.0f;
        }
    }
}
/* --- member 1: sithSoundMixer_PlaySound --- */

/* roster_fix3: EQUAL-RAW pure C | sid_tmp/sid_tmp2 computed before a do{sound_id=(u16)sid_tmp2;}while(0) block placed before the kind def, retail BB92 stores (f24,f4E,f4C). The do-block gives sound_id a loop ref (refs12 pri1107 -> $s2) and pins the andiFFFF emission before the kind chain in BB6, without putting arg0/sid_tmp inside the loop (no loop-weight cascade). */


#define CLAMP127(v) ((v) < 0 ? 0 : ((v) > 127 ? 127 : (v)))

static __inline__ u8 sithSoundMixer_LookupChannelVolume(f32 v) {
    f32 c;
    if (v < 0.0f) {
        c = 0.0f;
    } else if (v > 1.0f) {
        c = 1.0f;
    } else {
        c = v;
    }
    return roster_gated_s16_scale_table[(s32)(c * 127.0f + 0.5f)];
}

static __inline__ u8 sithSoundMixer_LookupMasterVolume(f32 v) {
    if (v < 0.0f) {
        v = 0.0f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    return roster_gated_s16_scale_table[(s32)(v * 127.0f + 0.5f)];
}

s32 sithSoundMixer_PlaySound(u16 soundIdWord, s32 ownerThingIdWord, F5Vec3f *pPosVec, f32 volFloat, f32 panLeftFloat, f32 panRightFloat, f32 listenerXFloat, f32 listenerYFloat, u8 flagsByte) {
    u32 i;
    AudioChanSlot *slot;
    u16 sound_id;
    s32 kind;
    u32 sid_tmp;
    u32 sid_tmp2;
    s32 handle;

    if (sithSound_bMixerMuted != 0) {
        return -1;
    }

    for (i = 0; i < 64; i++) {
        if (sithSound_aChannelSlots[i].chan_id == -1) {
            break;
        }
    }
    if (i == 64) {
        return -1;
    }

    handle = -1;
    slot = &sithSound_aChannelSlots[i];
    sid_tmp = soundIdWord & 0x3FF;
    sid_tmp2 = sid_tmp - 1;
    do { sound_id = (u16)sid_tmp2; } while (0);
    kind = (soundIdWord & 0xC00) >> 10;

    if (flagsByte & 8) {
        for (i = 0; i < 64; i++) {
            if (sithSound_aChannelSlots[i].chan_id != -1 &&
                sithSound_aChannelSlots[i].kind == kind &&
                sithSound_aChannelSlots[i].sound_id == sound_id) {
                return -1;
            }
        }
    }

    if (ownerThingIdWord != 0 && (flagsByte & 0x10)) {
        for (i = 0; i < 64; i++) {
            if (sithSound_aChannelSlots[i].chan_id != -1 &&
                sithSound_aChannelSlots[i].kind == kind &&
                sithSound_aChannelSlots[i].sound_id == sound_id &&
                ((s32)sithSound_aChannelSlots[i].actor) == ownerThingIdWord) {
                return -1;
            }
        }
    }

    slot->pan_r.w = 64;
    slot->pan_l.w = 64;
    slot->keyed_off = 0;
    slot->positional = 0;
    if (ownerThingIdWord != 0 || pPosVec != NULL) {
        slot->positional = 1;
    } else {
        slot->pan_l.w = (s16)(panLeftFloat * 64.0f + 64.0f);
        slot->pan_l.w = CLAMP127(slot->pan_l.w);
        slot->pan_r.w = (s16)(panRightFloat * 64.0f + 64.0f);
        slot->pan_r.w = CLAMP127(slot->pan_r.w);
    }

    switch (kind) {
        case SITH_SOUND_KIND_FX:
            if (slot->positional == 0) {
                handle = sndFXStartEx(sound_id, 0xFF, (u8)slot->pan_l.w, 0);
                if (handle == -1) {
                    return -1;
                }
                sndFXVolume(handle, sithSoundMixer_LookupChannelVolume(volFloat * 0.65f));
                sndFXSurroundPanning(handle, (u8)slot->pan_r.w);
            } else {
                f32 vol;
                void *pos = (pPosVec != NULL) ? (void *)pPosVec : (void *)&F5_PTR(SithThing, ownerThingIdWord)->pos;
                sithSoundMixer_CalcCameraRelativeSoundMix(pos, volFloat, listenerXFloat, listenerYFloat, &vol, &slot->pan_l.w, &slot->pan_r.w);
                if (vol > 0.0f) {
                    handle = sndFXStartEx(sound_id, 0xFF, (u8)slot->pan_l.w, 0);
                    if (handle == -1) {
                        return -1;
                    }
                    sndFXVolume(handle, sithSoundMixer_LookupMasterVolume(vol * 0.65f));
                    sndFXSurroundPanning(handle, (u8)slot->pan_r.w);
                } else {
                    handle = 0;
                    slot->keyed_off = 1;
                }
                slot->min_dist = listenerXFloat;
                slot->max_dist = listenerYFloat;
            }
            break;
        case SITH_SOUND_KIND_STREAM: {
            u32 active = 0;
            u32 j;
            for (j = 0; j < 64; j++) {
                if (sithSound_aChannelSlots[j].chan_id != -1 && sithSound_aChannelSlots[j].kind == 2) {
                    active++;
                }
            }
            if (active >= 3) {
                return -1;
            }
            {
                u8 vidx;
                if (slot->positional == 0) {
                    vidx = sithSoundMixer_LookupChannelVolume(volFloat);
                } else {
                    f32 vol;
                    void *pos = (pPosVec != NULL) ? (void *)pPosVec : (void *)&F5_PTR(SithThing, ownerThingIdWord)->pos;
                    sithSoundMixer_CalcCameraRelativeSoundMix(pos, volFloat, listenerXFloat, listenerYFloat, &vol, &slot->pan_l.w, &slot->pan_r.w);
                    vidx = sithSoundMixer_LookupChannelVolume(vol);
                }
                handle = sndStreamAlloc(sound_id, 0x2AF8, 0x80, audio_voice_volume_scale(vidx) & 0xFF, (u8)slot->pan_l.w, (u8)slot->pan_r.w, 0, 0);
                if (handle == -1) {
                    return -1;
                }
            }
            break;
        }
        case SITH_SOUND_KIND_SEQ:
            if (sithSound_bStreamPoolEnabled == 0) {
                return -1;
            }
            if (heap_free_cell_size_sum() < 0x10400U) {
                return -1;
            }
            slot->block_post_u8 = 1;
            audio_seq_async_play_post(sound_id, sithSoundMixer_LookupChannelVolume(volFloat * 0.4f), &slot->block_post_u8);
            handle = sound_id;
            break;
    }

    if (handle != -1) {
        sithSound_nextChannelId++;
        if (sithSound_nextChannelId == -1) {
            sithSound_nextChannelId++;
        }
        slot->handle = handle;
        slot->vol = volFloat;
        slot->flags = flagsByte;
        slot->vol_t1 = 0;
        slot->pitch_t1 = 0;
        slot->kind = kind;
        slot->sound_id = sound_id;
        slot->actor = ownerThingIdWord;
        slot->fade_pending = 0;
        slot->chan_id = sithSound_nextChannelId;
        slot->pitch = 1.0f;
        if (pPosVec != NULL) {
            slot->pos.x = pPosVec->x;
            slot->pos.y = pPosVec->y;
            slot->pos.z = pPosVec->z;
        }
    }
    return slot->chan_id;
}
/* --- member 2: sithSoundMixer_FadeVolume --- */


static inline s32 sithSoundMixer_FindChannelSlot(s32 id) {
    s32 idx;
    if (id != -1) {
        for (idx = 0; idx < 64; idx++) {
            if (sithSound_aChannelSlots[idx].chan_id == id) {
                return idx;
            }
        }
    }
    return -1;
}

static inline u8 sithSoundMixer_MapVolumeByte(f32 val, s32 kind) {
    f32 v = val;
    f32 c = 0.0f;
    s32 b;
    if (kind == 0) {
        v *= 0.65f;
    } else if (kind == 1) {
        v *= 0.4f;
    }
    if (v < 0.0f) {
        c = 0.0f;
    } else {
        c = (v > 1.0f) ? 1.0f : v;
    }
    b = roster_gated_s16_scale_table[(s32)(c * 127.0f + 0.5f)];
    if (kind == 2) {
        b = audio_voice_volume_scale(b);
    }
    return (u8)b;
}

void sithSoundMixer_FadeVolume(s32 chanIdWord, f32 targetValFloat, f32 deltaTimeFloat) {
    s32 idx;
    AudioChanSlot *slot;
    u32 h;

    if (sithSound_bMixerMuted != 0) {
        return;
    }
    idx = sithSoundMixer_FindChannelSlot(chanIdWord);
    if (idx == -1) {
        return;
    }
    slot = &sithSound_aChannelSlots[idx];
    h = ((u32)slot->handle);
    if (deltaTimeFloat <= 0.0f) {
        slot->vol = targetValFloat;
        switch (slot->kind) {
        case SITH_SOUND_KIND_FX:
            if (targetValFloat != 0.0f) {
                if (slot->positional == 0) {
                    sndFXVolume(h, sithSoundMixer_MapVolumeByte(targetValFloat, slot->kind));
                }
            } else {
                if (slot->keyed_off == 0) {
                    sndFXKeyOff(h);
                }
                slot->chan_id = -1;
                slot->keyed_off = 0;
            }
            break;
        case SITH_SOUND_KIND_SEQ:
            audio_seq_fade_volume(F5_PTR(void, ((WorldCtx *)world_ptr)->queue_ctx), ((u32)slot->handle), sithSoundMixer_MapVolumeByte(targetValFloat, 1), 0.015f);
            break;
        case SITH_SOUND_KIND_STREAM:
            if (targetValFloat != 0.0f) {
                if (slot->positional == 0) {
                    sndStreamMixParameter(h, sithSoundMixer_MapVolumeByte(targetValFloat, 2), slot->pan_l.b.lo, slot->pan_r.b.lo, 0);
                }
            } else {
                sndStreamFree(h);
                slot->chan_id = -1;
            }
            break;
        }
    } else {
        slot->vol_target = targetValFloat;
        slot->vol_start = slot->vol;
        slot->vol_t0 = frame_dt_accum_f - 0.025f;
        slot->vol_t1 = frame_dt_accum_f + deltaTimeFloat;
    }
}

/* --- member 3: sithSoundMixer_UpdateSectorAmbient --- */


static inline s32 find_audio_channel_slot_by_id(s32 id) {
    s32 idx = 0;
    do {
        if (sithSound_aChannelSlots[idx].chan_id == id) {
            return idx;
        }
        idx++;
    } while (idx < 64);
    return -1;
}

void sithSoundMixer_UpdateSectorAmbient(void) {
    if (sithSound_bMixerMuted == 0) {
        if (((SithSectorMusicSlice *)(F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->inSector.pInSector) != (SithSectorMusicSlice *)sithSound_pCurSectorMusicDesc) {
            f32 old_gain;
            u16 old_id = 0;
            u16 new_id;
            f32 new_gain;
            SithSectorMusicSlice *cur;
            u8 b;

            if (sithSound_pCurSectorMusicDesc != 0) {
                old_id = ((SithSectorMusicSlice *)sithSound_pCurSectorMusicDesc)->ambient_snd_id;
                old_gain = (f32)((SithSectorMusicSlice *)sithSound_pCurSectorMusicDesc)->ambient_snd_vol * 0.004f;
            } else {
                old_gain = 0.0f;
            }

            cur = ((SithSectorMusicSlice *)(F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->inSector.pInSector);
            sithSound_pCurSectorMusicDesc = (u32)cur;
            b = cur->ambient_snd_vol;
            new_gain = (f32)b * 0.004f;
            new_id = cur->ambient_snd_id;
            if (b == 0) {
                new_id = 0;
            }

            if (new_id != old_id) {
                if (sithSound_curSectorMusicChannel != -1) {
                    sithSoundMixer_FadeVolume(sithSound_curSectorMusicChannel, 0.0f, 3.5f);
                    sithSound_curSectorMusicChannel = -1;
                }
                if (new_id != 0) {
                    sithSound_curSectorMusicChannel = sithSoundMixer_PlaySound(new_id, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1);
                    if (sithSound_curSectorMusicChannel == -1) {
                        goto out;
                    }
                    sithSoundMixer_FadeVolume(sithSound_curSectorMusicChannel, new_gain, 3.5f);
                }
            } else if (new_gain != old_gain) {
                sithSoundMixer_FadeVolume(sithSound_curSectorMusicChannel, new_gain, 3.5f);
            }
        }

        if (sithSound_curSectorMusicChannel != -1) {
            s32 idx = find_audio_channel_slot_by_id(sithSound_curSectorMusicChannel);
            if (idx != -1) {
                AudioChanSlot *slot = &sithSound_aChannelSlots[idx];
                u32 h = ((u32)slot->handle);
                if (slot->kind == 0) {
                    f32 s = math_sin(frame_dt_accum_f * 0.5f) * 0.75f;
                    f32 c = __cosf(frame_dt_accum_f * 0.4f) * 0.95f;
                    s32 ia = (s32)(s * 64.0f + 64.0f);
                    s32 ib = (s32)(c * 64.0f + 64.0f);
                    ia = (ia < 0) ? 0 : ((ia >= 0x80) ? 0x7F : ia);
                    ib = (ib < 0) ? 0 : ((ib >= 0x80) ? 0x7F : ib);
                    slot->pan_l.w = ia;
                    slot->pan_r.w = ib;
                    sndFXPanning(h, (u32)s);
                    sndFXSurroundPanning(h, ib);
                }
            }
        }
    }
out:
    sithSoundMixer_Update();
}
/* --- member 4: sithSoundMixer_FadePitch --- */
/* matched_v109: prof=gcc295_fpfix_o2_r4k_asn64 size=360/360 exact=360/360 dw=0 equal_raw=True ro_eq=True */


static inline s32 sithSoundMixer_FindChannelByID(s32 id) {
    s32 i;
    if (id != -1) {
        for (i = 0; i < 0x40; i++) {
            if (sithSound_aChannelSlots[i].chan_id == id) {
                return i;
            }
        }
    }
    return -1;
}

void sithSoundMixer_FadePitch(s32 channelId, f32 pitch, f32 secRamp) {
    f32 clampedPitch;
    f32 unusedPitchScratch;
    s32 pitchBendValue;
    s32 slotIndex;
    s32 channelHandle;
    AudioChanSlot *pSlot;

    if (pitch < 0.5f) {
        clampedPitch = 0.5f;
    } else if (pitch > 2.0f) {
        clampedPitch = 2.0f;
    } else {
        clampedPitch = pitch;
    }

    slotIndex = sithSoundMixer_FindChannelByID(channelId);
    if (slotIndex != -1) {
        pSlot = &sithSound_aChannelSlots[slotIndex];
        channelHandle = pSlot->handle;
        if (secRamp <= 0.0f) {
            pitchBendValue = 0x2000;
            if (!(fabsf(clampedPitch) <= 0.001f)) {
                pitchBendValue = (s32) ((clampedPitch < 1.0f)
                    ? (8192.0f - (((1.0f / clampedPitch) - 1.0f) * 8192.0f))
                    : (((clampedPitch - 1.0f) * 8192.0f) + 8192.0f));
            }
            sndFXPitchbend(channelHandle, (pitchBendValue < 0) ? 0 : (pitchBendValue < 0x4000));
            return;
        }
        pSlot->pitch_target = clampedPitch;
        pSlot->pitch_start = pSlot->pitch;
        pSlot->pitch_t0 = frame_dt_accum_f - 0.025f;
        pSlot->pitch_t1 = frame_dt_accum_f + secRamp;
    }
}

/* --- member 5: sithSoundMixer_CalcCameraRelativeSoundMix --- */


void sithSoundMixer_CalcCameraRelativeSoundMix(F5Vec3f *pSrcPos, f32 baseVol, f32 minDist, f32 maxDist, f32 *pOutVol, s16 *pOutPan1, s16 *pOutPan2)
{
  SithVec3Padded v0;
  SithVec3Padded v1;
  f32 distBeyondMin;
  float dotPartialZ;
  SithVec3Padded v2;
  f32 d;
  v0.x = pSrcPos->x - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.x;
  v0.y = pSrcPos->y - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.y;
  v0.z = pSrcPos->z - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.z;
  v2.x = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r0[0];
  v2.y = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r1[0];
  v2.z = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r2[0];
  v1.x = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r0[1];
  v1.y = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r1[1];
  v1.z = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->orient.r2[1];
  d = vec3_normalize(&v0);
  dotPartialZ = 64.0f;
  dotPartialZ = v0.z * v2.z;
  {
    f32 d1 = ((v0.x * v2.x) + (v0.y * v2.y)) + dotPartialZ;
    f32 d2 = -(((v0.x * v1.x) + (v0.y * v1.y)) + (v0.z * v1.z));
    s32 s1 = (s32) ((d1 * 64.0f) + 64.0f);
    s32 s2;
    *pOutPan1 = (s16) s1;
    if ((s16) s1 >= 0)
    {
      if ((s16) s1 >= 0x80)
      {
        s1 = 0x7F;
      }
    }
    else
    {
      s1 = 0;
    }
    *pOutPan1 = (s16) s1;
    s2 = (s32) ((d2 * 64.0f) + 64.0f);
    *pOutPan2 = (s16) s2;
    if ((s16) s2 >= 0)
    {
      if ((s16) s2 >= 0x80)
      {
        s2 = 0x7F;
      }
    }
    else
    {
      s2 = 0;
    }
    *pOutPan2 = (s16) s2;
  }
  d -= minDist;
  distBeyondMin = d;
  if (distBeyondMin > 0.0f)
  {
    f32 t;
    f32 c;
    if (minDist == maxDist)
    {
      t = d * 0.0f;
    }
    else
    {
      t = distBeyondMin * (1.0f / (maxDist - minDist));
    }
    if (t < 0.0f)
    {
      c = 0.0f;
    }
    else
      if (t > 1.0f)
    {
      c = 1.0f;
    }
    else
    {
      c = (float) t;
    }
    *pOutVol = baseVol * (1.0f - c);
  }
  else
  {
    *pOutVol = baseVol;
  }
}

/* --- member 6: sithSoundMixer_Startup --- */


void sithSoundMixer_Startup(void) {
    s32 i;

    sithSound_pCurSectorMusicDesc = 0;
    sithSound_curSectorMusicChannel = -1;
    for (i = 0; i < 0x40; i++) {
        sithSound_aChannelSlots[i].chan_id = -1;
        sithSound_aChannelSlots[i].keyed_off = 0;
    }
    sithSound_bMixerMuted = 1;
    frame_dt_accum_f = 0.0f;
    frame_dt_countdown_f = 0.0f;
}

/* --- member 7: sithSoundMixer_Resume --- */

void sithSoundMixer_Resume(void)

{
  sithSound_bMixerMuted = 0;
  return;
}

/* --- member 8: sithSoundMixer_Pause --- */


void sithSoundMixer_Pause(f32 fadeRate) {
    s32 chanSlotIdx;
    for (chanSlotIdx = 0; chanSlotIdx < 64; chanSlotIdx++) {
        if (sithSound_aChannelSlots[chanSlotIdx].chan_id != -1) {
            sithSoundMixer_FadeVolume(sithSound_aChannelSlots[chanSlotIdx].chan_id, 0.0f, fadeRate);
        }
    }
    sithSound_bMixerMuted = 1;
}

/* --- member 9: sithSoundMixer_IsVoicePlaying --- */

s32 sithSoundMixer_IsVoicePlaying(void) {
    s32 i;
    for (i = 0; i < 64; i++) {
        AudioChanSlot *slot = &sithSound_aChannelSlots[i];
        if (slot->chan_id != -1 && slot->kind == 1) {
            return 1;
        }
    }
    return 0;
}

/* --- member 10: sithSoundMixer_PlaySoundPos --- */


s32 sithSoundMixer_PlaySoundPos(u16 soundId, F5Vec3f *posPtr, s32 sectorArg, f32 volumeArg, f32 durMinArg, f32 audibleRange, u8 playFlags) {
    F5Vec3fPadded diff;
    if (soundId == 0 || soundId == 0xFFFF) {
        return -1;
    }
    if (!(playFlags & 1)) {
        diff.x = posPtr->x - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.x;
        diff.y = posPtr->y - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.y;
        diff.z = posPtr->z - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.z;
        if (vec3_length(&diff) > audibleRange) {
            return -1;
        }
    }
    return sithSoundMixer_PlaySound(soundId, 0, posPtr, volumeArg, 0, 0, durMinArg, audibleRange, playFlags);
}

/* --- member 11: sithSoundMixer_IsChannelActive --- */
s32 sithSoundMixer_IsChannelActive(s32 soundHandle)
{
  u8 *pSoundChannelTableBase;
  s32 *pChannelSlotWalk;
  int handleWordOffset;
  s32 slotScanIndex;
  int foundSlotIndexOrMinus1;
  foundSlotIndexOrMinus1 = -1;
  slotScanIndex = 0;
  if (soundHandle != (-1))
  {
    foundSlotIndexOrMinus1 = 4;
    handleWordOffset = foundSlotIndexOrMinus1;
    pChannelSlotWalk = (pSoundChannelTableBase = ((u8 *)sithSound_aChannelSlots)) - (-handleWordOffset);
    foundSlotIndexOrMinus1 = slotScanIndex != 0;
    do
    {
      if ((*pChannelSlotWalk) == soundHandle)
      {
        foundSlotIndexOrMinus1 = slotScanIndex;
        goto done;
      }
      slotScanIndex += 1;
      pChannelSlotWalk = pChannelSlotWalk + 23;
    }
    while (slotScanIndex <= (0x40 - 1));
    foundSlotIndexOrMinus1 = -1;
  }
done:
  return (~foundSlotIndexOrMinus1) != 0;
}

/* --- member 12: sithSoundMixer_IsThingFadingVol --- */


s32 sithSoundMixer_IsThingFadingVol(s32 ownerThingPtrWord, u16 channelHandleWord) {
    u16 idx = (channelHandleWord & 0x3FF) - 1;
    u32 kind = (channelHandleWord & 0xC00) >> 10;
    AudioChanSlot *p = sithSound_aChannelSlots;
    s32 i = 0;
    for (; i < 64; i++, p++) {
        if (p->chan_id != -1 && ((s32)p->actor) == ownerThingPtrWord && p->kind == kind && p->sound_id == idx && p->vol_t1 != 0.0f) {
            return 1;
        }
    }
    return 0;
}

/* --- member 13: sithSoundMixer_SetSectorAmbientSound --- */


void sithSoundMixer_SetSectorAmbientSound(SithSectorMusicSlice *pChannelSlot, u16 soundId, f32 volumeFloat) {
    s32 volume250RawInt;
    s32 clampedVolume250;

    volume250RawInt = (s32) (volumeFloat * 250.0f);
    if (volume250RawInt >= 0) {
        clampedVolume250 = volume250RawInt;
        if (clampedVolume250 >= 0xFB) {
            clampedVolume250 = 0xFA;
        }
        pChannelSlot->ambient_snd_vol = (s8) clampedVolume250;
    } else {
        pChannelSlot->ambient_snd_vol = 0;
    }
    pChannelSlot->ambient_snd_id = (s16) soundId;
    if ((SithSectorMusicSlice *)sithSound_pCurSectorMusicDesc == pChannelSlot) {
        sithSound_pCurSectorMusicDesc = 0;
    }
}
/* --- member 14: sithSoundMixer_PlaySoundThing --- */


s32 sithSoundMixer_PlaySoundThing(u16 soundId, SithThing *actorPtr, f32 volumeArg, f32 durMinArg, f32 audibleRange, u8 playFlags) {
    F5Vec3fPadded diff;
    if (soundId == 0 || soundId == 0xFFFF) {
        return -1;
    }
    if (!(playFlags & 1)) {
        diff.x = actorPtr->pos.x - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.x;
        diff.y = actorPtr->pos.y - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.y;
        diff.z = actorPtr->pos.z - F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->lookPos.z;
        if (vec3_length(&diff) > audibleRange) {
            return -1;
        }
    }
    return sithSoundMixer_PlaySound(soundId, actorPtr, 0, volumeArg, 0, 0, durMinArg, audibleRange, playFlags);
}

/* --- member 15: sithSoundMixer_FadeVolumeThing --- */


void sithSoundMixer_FadeVolumeThing(s32 ownerId, u16 packedKey, f32 volumeStep, f32 deltaStep) {
    u16 idx = (packedKey & 0x3FF) - 1;
    u32 kind = (packedKey & 0xC00) >> 10;
    s32 slotIdx;
    for (slotIdx = 0; slotIdx < 64; slotIdx++) {
        if (sithSound_aChannelSlots[slotIdx].chan_id != -1 && ((s32)sithSound_aChannelSlots[slotIdx].actor) == ownerId &&
            (packedKey == 0 || (sithSound_aChannelSlots[slotIdx].kind == kind && sithSound_aChannelSlots[slotIdx].sound_id == idx))) {
            sithSoundMixer_FadeVolume(sithSound_aChannelSlots[slotIdx].chan_id, volumeStep, deltaStep);
        }
    }
}

/* --- member 16: sithSoundMixer_SetPitchThing --- */


void sithSoundMixer_SetPitchThing(s32 owner_id, u16 packed_key, f32 pitchValue) {
    f32 clamped;
    u16 sid;
    u32 kind;
    s32 slotIdx;
    if (pitchValue < 0.5f) {
        clamped = 0.5f;
    } else if (pitchValue > 2.0f) {
        clamped = 2.0f;
    } else {
        clamped = pitchValue;
    }
    sid = (packed_key & 0x3FF) - 1;
    kind = (packed_key & 0xC00) >> 10;
    for (slotIdx = 0; slotIdx < 64; slotIdx++) {
        if (sithSound_aChannelSlots[slotIdx].chan_id != -1 && ((s32)sithSound_aChannelSlots[slotIdx].actor) == owner_id) {
            if (packed_key == 0 || (sithSound_aChannelSlots[slotIdx].kind == kind && sithSound_aChannelSlots[slotIdx].sound_id == sid)) {
                sithSoundMixer_FadePitch(sithSound_aChannelSlots[slotIdx].chan_id, clamped, 0.02f);
            }
        }
    }
}

/* --- member 17: sithSoundMixer_StopAllSoundsThing --- */


void sithSoundMixer_StopAllSoundsThing(s32 match_key) {
    s32 chanSlotIdx;
    for (chanSlotIdx = 0; chanSlotIdx < 64; chanSlotIdx++) {
        AudioChanSlot *e = &sithSound_aChannelSlots[chanSlotIdx];
        if (e->chan_id != -1 && ((s32)e->actor) == match_key) {
            sithSoundMixer_FadeVolume(e->chan_id, 0.0f, 0.02f);
        }
    }
}

/* --- member 18: sithSoundMixer_StopAll --- */
/* match_v100: prof=gcc295_fpfix_o2_r4k_asn64 */


void sithSoundMixer_StopAll(f32 fadeGainFArg, f32 fadeRateFArg) {
    f32 chanCurF14Val;
    AudioChanSlot *ch;
    s32 chanIdx;

    for (chanIdx = 0; chanIdx < 64; chanIdx++) {
        ch = &sithSound_aChannelSlots[chanIdx];
        if ((ch->chan_id != -1) && (ch->fade_pending == 0)) {
            chanCurF14Val = ch->vol_t1;
            if (chanCurF14Val != 0.0f) {
                ch->fade_vol = ch->vol_target;
                ch->fade_dur = chanCurF14Val - frame_dt_accum_f;
            } else {
                ch->fade_dur = 0.0f;
                ch->fade_vol = ch->vol;
            }
            if (ch->kind == 1) {
                sithSoundMixer_FadeVolume(ch->chan_id, 0.0f, fadeRateFArg);
            } else {
                sithSoundMixer_FadeVolume(ch->chan_id, ch->vol * fadeGainFArg, fadeRateFArg);
            }
            ch->fade_pending = 1;
        }
    }
}

/* --- member 19: sithSoundMixer_FlushPendingFades --- */


void sithSoundMixer_FlushPendingFades(f32 deltaTimeFloat) {
    s32 i;
    for (i = 0; i < 64; i++) {
        AudioChanSlot *e = &sithSound_aChannelSlots[i];
        s32 a0 = e->chan_id;
        if (a0 != -1 && e->fade_pending != 0) {
            f32 f0 = e->fade_dur;
            if (f0 == 0.0f) {
                sithSoundMixer_FadeVolume(a0, e->fade_vol, deltaTimeFloat);
            } else {
                sithSoundMixer_FadeVolume(a0, e->fade_vol, f0);
            }
        }
        e->fade_pending = 0;
    }
}

/* --- member 20: sithSoundMixer_QuantizeVolumeByte --- */

u8 sithSoundMixer_QuantizeVolumeByte(f32 gainFloatValue, s32 gainKindSelector) {
    f32 gainClampBoundFloat;
    f32 scaledGainFloat;
    s32 quantizedGainByteValue;

    scaledGainFloat = gainFloatValue;
    if (gainKindSelector != 1) {
        if (gainKindSelector == 0) {
            scaledGainFloat *= 0.65f;
        }
    } else {
        scaledGainFloat *= 0.4f;
    }
    gainClampBoundFloat = 0.0f;
    if ((scaledGainFloat < 0.0f) || (gainClampBoundFloat = 1.0f, (scaledGainFloat > 1.0f))) {
        scaledGainFloat = gainClampBoundFloat;
    }
    quantizedGainByteValue = roster_gated_s16_scale_table[(s32) ((scaledGainFloat * 127.0f) + 0.5f)];
    if (gainKindSelector == 2) {
        quantizedGainByteValue = audio_voice_volume_scale(quantizedGainByteValue);
    }
    return (u8) quantizedGainByteValue;
}

/* --- member 21: sithSoundMixer_IsNonVoiceSound --- */

s32 sithSoundMixer_IsNonVoiceSound(u16 soundIdU16) {
    switch (soundIdU16) {
        case SITH_STREAM_NONVOICE_000:
        case SITH_STREAM_NONVOICE_001:
        case SITH_STREAM_NONVOICE_002:
        case SITH_STREAM_NONVOICE_088:
        case SITH_STREAM_NONVOICE_089:
        case SITH_STREAM_NONVOICE_216:
        case SITH_STREAM_NONVOICE_217:
        case SITH_STREAM_NONVOICE_218:
        case SITH_STREAM_NONVOICE_276:
        case SITH_STREAM_NONVOICE_277:
        case SITH_STREAM_NONVOICE_278:
        case SITH_STREAM_NONVOICE_279:
        case SITH_STREAM_NONVOICE_27A:
        case SITH_STREAM_NONVOICE_27B:
        case SITH_STREAM_NONVOICE_27C:
            return 1;
        default:
            return 0;
    }
}
