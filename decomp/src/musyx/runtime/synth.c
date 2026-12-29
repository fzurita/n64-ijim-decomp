/* MATCHING TIER-1 GROUP TU (23 fns): attr_key_slot_match + StartLayer + synthStartSound + HandleVoices + synthFXPanning + synthFXSurroundPanning + synthFXDoppler + synthFXPitchbend + synthFXVolume + synthVolume + synthPauseVolume + synthInit + synthSendKeyOff + synthSetBpm + synthSetMusicVolumeType + synthIsFadeOutActive + synthFXStart + synthFXCloneMidiSetup + synthHandle + synthGetTicksPerSec + synthInitPortamento + synthGetVolume + synthCheckPortamento
   union 0x400260d0..0x4002851c (9292 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): attr_key_slot_match --- */
/* musyx: synth.c (do_voice_portamento, iso:do_voice_portamento, n64_ijim) */


extern u8 msx_synthInfo_voiceNum;


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)

extern SYNTH_VOICE synthVoice[32];


extern s32 hwIsActive();
extern void macHandleActive(void *s);
extern u32 inpGetPedal(void *s);
extern u32 inpGetPortamento(void *s);
extern u32 inpGetPitchBend(void *s);
extern u32 inpGetModulation(void *s);
extern u32 inpGetDoppler(void *s);
extern u32 inpGetVolume(void *s);
extern u32 inpGetPanning(void *s);
extern s32 inpGetSurPanning(void *s);
extern u32 inpGetPreAuxA(void *s);


#pragma pack(2)

#pragma pack()


extern void voiceSetLastStarted(SYNTH_VOICE* svoice);
extern void vidRemoveVoiceReferences(SYNTH_VOICE* svoice);
extern u32 vidMakeNew(SYNTH_VOICE* svoice);


#pragma pack(push, 1)

#pragma pack(pop)
extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);

extern void* dataGetLayer(u16 cid, u16* n);
extern u8 inpGetMidiPortState(u8, u8);
extern u32 macStart(u32, u16, u8, u8, u8, u8, u8, u16, u16, u8, u8, u8);
extern void* dataGetKeymap(u16 cid);
extern u32 cached_block_stride;
extern SYNTHMasterFader_n64 msx_synthMasterFader[32];
extern u8 synth_voices_block_table[38];
extern u8 msx_synthIdleWaitActive;
extern s16 sndSin(u16 x);
extern void inpSetMidiPortState(u8, u8, u8);
extern void hwStart(u32 i);
extern void hwKeyOff(u32 i);
extern u32 sndGetPitch(u8 note, u32 sInfo);
extern F5_RET_ABI(u16, u32) hwScaleSemitone(u16 x);
extern void hwSetPitch(u32 i, u16 pitch);
extern void hwSetVolume(u32 i, s32 vol, s32 pan, s32 span, s32 auxa);
extern void seqStop(u32 seqId);
extern void seqPause(u32 seqId);
extern void seqMute(u32 seqId, u32 m0, u32 m1);
extern u32 vidGetInternalId(SND_VOICEID id);
extern void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);
extern void sndConvertMs(u32* time);
extern s16 synthGlobalVariable[16];
extern void voiceInitLastStarted();
extern void synthInitAllocationAids();
extern void vidInit();
extern u32 msx_synthTrackTime[4];
extern s32 mix_tscale_den_w;
extern u8 cast_walk_enable_latch;
extern u8 sndActive;
extern FX_TAB* dataGetFX(u16 fid);
extern s32 inpFXCopyCtrl();
extern s32 mix_tscale_num_w;


u32 do_voice_portamento(u8 key, u8 midi, u8 midiSet) {
  u32 i;
  u32 vid = INVALID_HANDLE_U32;
  u32 id = 0;
  SYNTH_VOICE *sv;
  SYNTH_VOICE *last_sv = NULL;
  for (i = 0, sv = synthVoice; i < msx_synthInfo_voiceNum; ++i, sv++) {
    if (sv->id != INVALID_HANDLE_U32 && sv->midi == midi && sv->midiSet == midiSet) {
      if ((sv->cFlags & 0x10) != 0 && (sv->cFlags & 0x20000008) != 0x8 && hwIsActive(i)) {
        last_sv = sv;
        sv->portCurPitch = (sv->curNote << 16) + ((sv->curDetune << 16) / 100);
        sv->lastNote = sv->curNote;
        sv->curNote = key + ((sv->curNote & 0xff) - (u8)sv->orgNote);
        sv->orgNote = key;
        sv->curDetune = 0;
        sv->portTime = 0;
        sv->cFlags |= 0x40000;
        vidRemoveVoiceReferences(&synthVoice[i]);
        if (vid == INVALID_HANDLE_U32) {
          sv->child = INVALID_HANDLE_U32;
          sv->parent = INVALID_HANDLE_U32;
          vid = vidMakeNew(&synthVoice[i]);
          id = sv->id;
        } else {
          synthVoice[id & 0xff].child = sv->id;
          sv->parent = id;
          id = sv->id;
        }
      }
    }
  }
  if (vid != INVALID_HANDLE_U32) {
    voiceSetLastStarted(last_sv);
    inpSetMidiLastNote(last_sv->midi, last_sv->midiSet, last_sv->curNote);
  }
  return vid;
}


/* --- member 1: StartLayer --- */
/* musyx: synth.c (StartLayer, iso:StartLayer, n64_ijim) */


static __inline__ u32 _check_port_n64(u8 key, u8 midi, u8 midiSet);
static __inline__ u32 _check_port_n64(u8 key, u8 midi, u8 midiSet) {
  u32 vid;
  if (midi != MUSYX_MIDI_NONE && inpGetMidiPortState(midi, midiSet) != 0) {
    if ((vid = do_voice_portamento(key & 0x7f, midi, midiSet)) != INVALID_HANDLE_U32) {
      return vid;
    }
  }
  return INVALID_HANDLE_U32;
}

u32 StartLayer(u32 id_prio_max, u16 layerID, u8 key, u8 vol, u8 panning,
                   u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup, u8 studio) {
  u16 n;
  u32 vid;
  u32 new_id;
  u32 tmp_vid;
  u32 id;
  LAYER *l;
  LAYER *l0;
  s32 p;
  s32 k;
  u8 v;
  s32 pr;
  s32 i;

  vid = INVALID_HANDLE_U32;
  id = 0;
  if ((l0 = (LAYER *)dataGetLayer(id_prio_max >> 16, &n)) == NULL) {
    goto end;
  }

  for (i = 0; i < n; ++i) {
    u32 k80 = key & 0x80;
    l = &l0[i];
    if (l->id == INVALID_IDX_U16 || l->keyLow > (key & 0x7f) || l->keyHigh < (key & 0x7f)) {
      continue;
    }

    k = (key & 0x7f) + l->transpose;
    k = k > 127 ? 127 : k < 0 ? 0 : k;

    if ((tmp_vid = _check_port_n64(k, midi, midiSet)) != INVALID_HANDLE_U32) {
      return tmp_vid;
    }

    if ((l->panning & 0x80) == 0) {
      p = l->panning - 0x40;
      p += panning;
      p = p < 0 ? 0 : (p > 0x7f ? 0x7f : p);
    } else {
      p = 0x80;
    }

    v = (vol * l->volume) / 0x7f;
    {
      u32 mac_id_pm = id_prio_max;
      s32 p0;
      p0 = ((mac_id_pm >> 8) & 0xFF);
      p0 += l->prioOffset;
      if (p0 <= 0xFF) {
          if (p0 < 0) {
              p0 = 0;
          }
          pr = p0;
      } else {
          pr = 0xFF;
      }
      mac_id_pm = (id_prio_max & 0xFF);
      mac_id_pm |= ((u32)pr << 8);
      mac_id_pm |= ((u32)l->id << 16);
      if ((l->id & 0xC000) == 0) {
      if (vid == INVALID_HANDLE_U32) {
        id = macStart(mac_id_pm, layerID, k | k80, v, p,
                              midi, midiSet, step, trackid, 0, vGroup, studio);
        if (id != INVALID_HANDLE_U32) {
          vid = vidMakeNew(&synthVoice[id & 0xff]);
        }
      } else if ((new_id = macStart(mac_id_pm, layerID, k | k80, v, p,
                                            midi, midiSet, step, trackid, 0, vGroup, studio)) != INVALID_HANDLE_U32) {
        synthVoice[id & 0xff].child = new_id;
        synthVoice[new_id & 0xff].parent = id;
        id = new_id;
      }
    }
    }
  }

end:
  return vid;
}

/* --- member 2: synthStartSound --- */
/* musyx: synth.c (synthStartSound, inl_prev:synthStartSound, n64_ijim) */


static __inline__ u32 _check_port_n64_g2(u8 key, u8 midi, u8 midiSet);
static __inline__ u32 _check_port_n64_g2(u8 key, u8 midi, u8 midiSet) {
  u32 vid;
  if (midi != MUSYX_MIDI_NONE && inpGetMidiPortState(midi, midiSet) != 0) {
    if ((vid = do_voice_portamento(key & 0x7f, midi, midiSet)) != INVALID_HANDLE_U32) {
      return vid;
    }
  }
  return INVALID_HANDLE_U32;
}
u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                             u16 step, u16 trackid, u8 vGroup, s16 prioOffset, u8 studio) {
  u16 id = id_prio_max >> 16;
  s32 pr;
  u32 tmp_vid;
  KEYMAP *km;
  s32 k;
  s32 p;
  u8 o;
  pr = ((id_prio_max >> 8) & 0xFF) + prioOffset;
  pr = pr < 0 ? 0 : pr > 0xFF ? 0xFF : pr;
  id_prio_max = (id_prio_max & 0xFFFF00FF) | ((u32)pr << 8);
  switch (id & 0xC000) {
  case SND_ID_MACRO:
    if ((tmp_vid = _check_port_n64_g2(key, midi, midiSet)) != INVALID_HANDLE_U32) {
      return tmp_vid;
    }
    return macStart(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet,
                            step, trackid, 1, vGroup, studio);
  case SND_ID_KEYMAP:
    if ((km = (KEYMAP *)dataGetKeymap(id)) != NULL) {
      o = key & 0x7f;
      if (km[o].id != INVALID_IDX_U16) {
        if ((km[o].panning & 0x80) == 0) {
          p = km[key].panning - 0x40;
          p += panning;
          if (p < 0) {
              panning = 0;
          }
          else if (p > 0x7f) panning = 0x7f;
          else {
              panning = p;
          }
        } else {
          panning = 0x80;
        }
        k = (key & 0x7f) + km[o].transpose;
        k = k > 127 ? 127 : k < 0 ? 0 : k;
        pr = pr + km[o].prioOffset;
        pr = pr > 0xFF ? 0xFF : pr < 0 ? 0 : pr;
        id_prio_max &= 0xFF;
        id_prio_max |= ((u32)pr << 8);
        id_prio_max |= ((u32)km[o].id << 16);
        if ((km[o].id & 0xC000) == 0) {
          if ((tmp_vid = _check_port_n64_g2(k, midi, midiSet)) != INVALID_HANDLE_U32) {
            return tmp_vid;
          }
          return macStart(id_prio_max, id, k | (key & 0x80), vol, panning, midi, midiSet,
                                  step, trackid, 1, vGroup, studio);
        } else {
          return StartLayer(id_prio_max, id, k | (key & 0x80), vol, panning, midi, midiSet,
                                    step, trackid, vGroup, studio);
        }
      }
    }
    return INVALID_HANDLE_U32;
  case SND_ID_LAYER:
    return StartLayer(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet,
                              step, trackid, vGroup, studio);
  }
  return INVALID_HANDLE_U32;
}


/* --- member 3: HandleVoices --- */
#define CLAMP_INV(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))




typedef struct SynthVoiceFaderView {
  u32 addr;
  u32 curAddr;
  u32 callStackDummy;
  u32 pad_0c;
  u32 trapEventAddr;
  u32 trapEventCurAddr;
  u32 cFlags;
  u32 child;
  u32 parent;
  u32 id;
  u32 vidList;
  u8 block;
  u8 vGroup;
  u8 studio;
  u8 midi;
  u8 midiSet;
  u8 fxFlag;
  u8 section;
  u8 prio;
  s32 age;
  u32 sAddr;
  u32 sInfo;
  u16 ageSpeed;
  u16 allocId;
  u16 macroId;
  u16 pad_46;
  u16 curNote;
  u16 orgNote;
  s8 curDetune;
  u8 lastNote;
  u16 pad_4e;
  s32 volume;
  s32 orgVolume;
  s32 envDelta;
  s32 envTarget;
  s32 envTime;
  s32 panning[2];
  s32 panDelta[2];
  u32 panTime[2];
  s32 panTarget[2];
  s32 sweepOff[2];
  s32 sweepAdd[2];
  u8 sweepNum[2];
  u8 sweepCnt[2];
  SYNTH_LFO lfo[2];
  u8 vibKeyRange;
  u8 vibCentRange;
  u8 lfoUsedByInput[2];
  u32 vibCurTime;
  u32 vibPeriod;
  s32 vibMod;
  s32 portTime;
  s32 portDuration;
  u32 portCurPitch;
  u8 portType;
  u8 pbLowerKeyRange;
  u8 pbUpperKeyRange;
  u8 pad_cf;
  u16 pbLast;
  u8 revVolScale;
  u8 revVolOffset;
  u16 loop;
  u8 timeUsedByInput;
  u8 track;
  u32 wait;
  u32 waitTime;
  u32 curTime;
  struct {
    u8 vol;
    u8 pan;
    u8 midi;
    u8 midiSet;
    u8 section;
    u8 vGroup;
    u8 studio;
    u8 itdMode;
  } setup;
  CTRL_DEST inpVolume;
  CTRL_DEST inpPanning;
  CTRL_DEST inpSurroundPanning;
  CTRL_DEST inpPitchBend;
  CTRL_DEST inpDoppler;
  CTRL_DEST inpModulation;
  CTRL_DEST inpPedal;
  CTRL_DEST inpPortamento;
  CTRL_DEST inpReverb;
  s16 local_vars[16];
  s16 curOutputVolume;
} SynthVoiceFaderView;

void HandleVoices(void) {
  s32 i;
  SynthVoiceFaderView *s;
  SynthMasterFaderVoiceView *smf;

  s = (SynthVoiceFaderView *)synthVoice;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i, ++s) {
    if (s->addr != 0) {
      macHandleActive(s);
    } else if (!hwIsActive(i)) {
      continue;
    }

    smf = (SynthMasterFaderVoiceView *)msx_synthMasterFader;
    if (s->block == 0) {
      s32 j;
      u32 pitch;
      u32 pitch2;
      u32 pb;
      u32 f;
      u32 p;
      s32 vol;
      s32 pan;
      s32 span;
      s32 auxa;
      u8 midi;
      u32 off;
      SynthMasterFaderVoiceView *smfp;

      for (j = 0; j < 2; ++j) {
        if (s->lfo[j].period != 0) {
          s->lfo[j].time += cached_block_stride;
          s->lfo[j].value = sndSin(((s->lfo[j].time % s->lfo[j].period) * 16) / (s->lfo[j].period >> 8));
        }
      }

      if (s->cFlags & 0x4000) {
        s->vibCurTime += cached_block_stride;
        s->vibMod = sndSin(((s->vibCurTime % s->vibPeriod) * 16) / (s->vibPeriod >> 8));
      }

      for (j = 0; j < 2; ++j) {
        if (s->sweepNum[j] != 0) {
          if (--s->sweepCnt[j] == 0) {
            s->sweepCnt[j] = s->sweepNum[j];
            s->sweepOff[j] = 0;
          } else {
            s->sweepOff[j] += s->sweepAdd[j];
          }
        }
      }

      if (s->midi != MUSYX_MIDI_NONE && inpGetPedal(s) >= 0x1F81) {
        s->cFlags |= 0x20000000;
      } else {
        s->cFlags &= ~0x20000000;
      }

      if ((s->cFlags & 0x1000) == 0) {
        if (s->midi != MUSYX_MIDI_NONE) {
          if (inpGetPortamento(s) < 0x1F81) {
            s->cFlags &= ~0x800;
            inpSetMidiPortState(s->midi, s->midiSet, 0);
          } else {
            if ((s->cFlags & 0x800) == 0) {
              if ((s->cFlags & 0x40000) == 0) {
                if (s->portType == 1 && (s->cFlags & 0x2000) == 0) {
                  s->portTime = 0;
                } else {
                  s->portTime = s->portDuration;
                }
                s->portCurPitch = (u32)s->lastNote << 16;
              }
              if (s->midi != MUSYX_MIDI_NONE) {
                inpSetMidiPortState(s->midi, s->midiSet, 1);
              }
            }
            s->cFlags |= 0x800;
          }
        }
        s->cFlags |= 0x2000;
      }

      if (s->cFlags & 0x20) {
        s->cFlags = (s->cFlags & ~0x20) | 0x10;
        hwStart(i);
      }

      if (s->cFlags & 0x80) {
        if ((s->cFlags & 0x20000000) == 0) {
          s->cFlags &= ~0x90;
          hwKeyOff(i);
        }
      }

      if (s->age != 0) {
        s->age -= s->ageSpeed * cached_block_stride;
        if (s->age < 0) {
          s->age = 0;
        }
      }

      for (j = 0; j < 2; ++j) {
        if (s->panning[j] != s->panTarget[j]) {
          s->panning[j] = s->panTarget[j] - ((s->panTime[j] >> 8) * s->panDelta[j]);
          s->panning[j] = CLAMP_INV(s->panning[j], 0, 0x7F0000u);
          s->panTime[j] -= cached_block_stride;
          if (s->panTime[j] == 0) {
            s->panning[j] = s->panTarget[j];
          }
        }
      }

      pitch = ((u32)s->curNote << 16) + ((s32)s->curDetune << 16) / 100;
      if (s->cFlags & 0x20010) {
        if (s->midi != MUSYX_MIDI_NONE) {
          pb = inpGetPitchBend(s);
          s->pbLast = pb;
          goto do_pb;
        }
      } else {
        pb = s->pbLast;
do_pb:
        if (pb != 0x2000) {
          s32 dp = pb - 0x2000;
          pitch += (dp < 0 ? s->pbLowerKeyRange : s->pbUpperKeyRange) * dp * 8;
        }
      }

      if (s->cFlags & 0x4000) {
        s32 range = (s->vibKeyRange << 8) + ((s->vibCentRange << 8) / 100);
        s32 mod;
        if ((s->cFlags & 0x8000) && s->midi != MUSYX_MIDI_NONE) {
          mod = (s32)(s->vibMod * ((inpGetModulation(s) >> 7) & 0xFFFF)) >> 7;
        } else {
          mod = s->vibMod;
        }
        pitch += (range * mod) >> 4;
      }

      pitch2 = pitch;
      if (s->cFlags & 0x800) {
        s32 pt = (u32)(s->portDuration - s->portTime) >> 8;
        if (pt > 0) {
          u32 cp = s->portCurPitch;
          s->portCurPitch = cp + (s32)(cached_block_stride * ((s32)(pitch - cp) >> 8)) / pt;
          if ((cp < pitch && s->portCurPitch < pitch) || (pitch < cp && pitch < s->portCurPitch)) {
            pitch2 = s->portCurPitch;
            s->portTime += cached_block_stride;
          } else {
            s->portTime = s->portDuration;
          }
        }
      }
      pitch = pitch2;

      p = sndGetPitch((pitch >> 16) & 0xFF, s->sInfo) << 16;
      f = pitch & 0xFFFF;
      if (f != 0) {
        u32 p0 = p >> 16;
        p += (hwScaleSemitone((u16)p0) - p0) * f;
      }
      pitch = p + (s->sweepOff[0] + s->sweepOff[1]);
      if (s->midi != MUSYX_MIDI_NONE) {
        pitch = ((pitch >> 16) * inpGetDoppler(s)) >> 13;
      } else {
        pitch >>= 16;
      }
      hwSetPitch(i, pitch & 0xFFFF);

      if (s->cFlags & 0x10000) {
        s->volume = s->envTarget - (((u32)s->envTime >> 8) * s->envDelta);
        s->volume = CLAMP_INV(s->volume, 0, 0x7F0000u);
        s->envTime -= cached_block_stride;
        if (s->envTime <= 0) {
          s->cFlags &= ~0x10000;
          s->volume = s->envTarget;
        }
      }

      vol = s->volume;
      off = s->vGroup * 40;
      smfp = smf + s->vGroup;
      vol = (vol >> 7) * smfp->pauseVol.h.hi;
      pan = s->panning[0];
      span = s->panning[1];
      midi = s->midi;
      vol = (vol >> 7) * ((SynthMasterFaderVoiceView *)(off + (u8 *)msx_synthMasterFader))->volume.h.hi;
      vol = (vol >> 7) * (s16)(msx_synthMasterFader[s->fxFlag != 0 ? 27 : 26].volume >> 16);
      if (s->section != 0xFF) {
        vol = (vol >> 7) * synth_voices_block_table[s->section];
      }
      if (msx_synthIdleWaitActive == 0) {
        if (midi != MUSYX_MIDI_NONE) {
          vol = (vol >> 7) * ((inpGetVolume(s) >> 7) & 0xFFFF);
          if (pan != 0x800000) {
            pan += ((((inpGetPanning(s) >> 7) & 0xFFFF) - 0x40) << 16);
            pan = CLAMP_INV(pan, 0, 0x7F0000);
          }
          span += inpGetSurPanning(s) << 9;
          if (span > 0x7F0000) {
            span = 0x7F0000;
          }
          goto do_aux;
        }
        auxa = 0;
      } else {
        if (midi != MUSYX_MIDI_NONE) {
          vol = (vol >> 7) * ((inpGetVolume(s) >> 7) & 0xFFFF);
        }
        pan = 0x400000;
        span = 0;
do_aux:
        if (midi != MUSYX_MIDI_NONE) {
          auxa = ((s32)(((inpGetPreAuxA(s) >> 7) & 0xFFFF) * vol)) >> 7;
          if (auxa > 0x7F0000) {
            auxa = 0x7F0000;
          }
          auxa = (auxa >> 7) * s->revVolScale;
          if (auxa > 0x7F0000) {
            auxa = 0x7F0000;
          }
          auxa += s->revVolOffset << 16;
          if (auxa > 0x7F0000) {
            auxa = 0x7F0000;
          }
        } else {
          auxa = 0;
        }
      }
      s->curOutputVolume = vol >> 8;
      hwSetVolume(i, vol, pan, span, auxa);
    }
  }

  for (i = 0; i < 32; ++i) {
    if (msx_synthMasterFader[i].time != 0) {
      msx_synthMasterFader[i].volume = msx_synthMasterFader[i].target - ((s32)msx_synthMasterFader[i].time >> 8) * msx_synthMasterFader[i].delta;
      if ((s32)msx_synthMasterFader[i].volume < 0) {
        msx_synthMasterFader[i].volume = 0;
      }
      msx_synthMasterFader[i].time -= cached_block_stride;
      if ((s32)msx_synthMasterFader[i].time <= 0) {
        msx_synthMasterFader[i].volume = msx_synthMasterFader[i].target;
        msx_synthMasterFader[i].time = 0;
        switch (msx_synthMasterFader[i].seqMode) {
        case SEQ_VOL_MODE_STOP:
          seqStop(msx_synthMasterFader[i].seqId);
          break;
        case SEQ_VOL_MODE_PAUSE:
          seqPause(msx_synthMasterFader[i].seqId);
          break;
        case SEQ_VOL_MODE_MUTE:
          seqMute(msx_synthMasterFader[i].seqId, 0, 0);
          break;
        }
      }
    }
    if (msx_synthMasterFader[i].pauseTime != 0) {
      msx_synthMasterFader[i].pauseVol = msx_synthMasterFader[i].pauseTarget - ((s32)msx_synthMasterFader[i].pauseTime >> 8) * msx_synthMasterFader[i].pauseDelta;
      if ((s32)msx_synthMasterFader[i].pauseVol < 0) {
        msx_synthMasterFader[i].pauseVol = 0;
      }
      msx_synthMasterFader[i].pauseTime -= cached_block_stride;
      if ((s32)msx_synthMasterFader[i].pauseTime <= 0) {
        msx_synthMasterFader[i].pauseVol = msx_synthMasterFader[i].pauseTarget;
        msx_synthMasterFader[i].pauseTime = 0;
      }
    }
  }
}

/* --- member 4: synthFXPanning --- */
/* musyx: synth.c (synthFXPanning, iso:synthFXPanning, n64_ijim) */


s32 synthFXPanning(u32 vid, u8 pan) {
  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x0A, i, synthVoice[i].setup.midiSet, pan);
      } else {
        inpSetMidiCtrl(0x0A, i, synthVoice[i].midiSet, pan);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}


/* --- member 5: synthFXSurroundPanning --- */
/* musyx: synth.c (synthFXSurroundPanning, iso:synthFXSurroundPanning, n64_ijim) */


s32 synthFXSurroundPanning(u32 vid, u8 span) {
  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x83, i, synthVoice[i].setup.midiSet, span);
      } else {
        inpSetMidiCtrl(0x83, i, synthVoice[i].midiSet, span);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}


/* --- member 6: synthFXDoppler --- */
/* musyx: synth.c (synthFXDoppler, iso:synthFXDoppler, n64_ijim) */


s32 synthFXDoppler(u32 vid, u16 doppler) {
  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        u8 ch = i;
        inpSetMidiCtrl(0x84, ch, synthVoice[i].setup.midiSet, (u8)(doppler >> 7));
        inpSetMidiCtrl(0x85, ch, synthVoice[i].setup.midiSet, (u8)(doppler & 0x7F));
      } else {
        u8 ch = i;
        inpSetMidiCtrl(0x84, ch, synthVoice[i].midiSet, (u8)(doppler >> 7));
        inpSetMidiCtrl(0x85, ch, synthVoice[i].midiSet, (u8)(doppler & 0x7F));
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}


/* --- member 7: synthFXPitchbend --- */
/* musyx: synth.c (synthFXPitchbend, iso:synthFXPitchbend, n64_ijim) */


s32 synthFXPitchbend(u32 vid, u16 pb) {
  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        u8 ch = i;
        inpSetMidiCtrl(0x80, ch, synthVoice[i].setup.midiSet, (u8)(pb >> 7));
        inpSetMidiCtrl(0x81, ch, synthVoice[i].setup.midiSet, (u8)(pb & 0x7F));
      } else {
        u8 ch = i;
        inpSetMidiCtrl(0x80, ch, synthVoice[i].midiSet, (u8)(pb >> 7));
        inpSetMidiCtrl(0x81, ch, synthVoice[i].midiSet, (u8)(pb & 0x7F));
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}


/* --- member 8: synthFXVolume --- */
/* musyx: synth.c (synthFXVolume, iso:synthFXVolume, n64_ijim) */


s32 synthFXVolume(u32 vid, u8 vol) {
  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x07, i, synthVoice[i].setup.midiSet, vol);
      } else {
        inpSetMidiCtrl(0x07, i, synthVoice[i].midiSet, vol);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}


/* --- member 9: synthVolume --- */
/* musyx: synth.c (synthVolume, iso:synthVolume, n64_ijim) */


void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, u32 seqId) {
  u32 i;
  u32 ltime;
  u8 type;
  if (time == 0) {
      ++time;
  }
  ltime = time;
  sndConvertMs(&ltime);
  switch (vGroup) {
  case SND_VOLGROUP_ALL_DEFAULT:
    for (i = 0; i < 32; ++i) {
      if (msx_synthMasterFader[i].type == 0 || msx_synthMasterFader[i].type == 1) {
        msx_synthMasterFader[i].target = (u32)volume << 16;
        msx_synthMasterFader[i].time = ltime;
        msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
        msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
      }
    }
    return;
  case SND_VOLGROUP_ALL_USER:
    for (i = 0; i < 32; ++i) {
      if (msx_synthMasterFader[i].type == 2 || msx_synthMasterFader[i].type == 3) {
        msx_synthMasterFader[i].target = (u32)volume << 16;
        msx_synthMasterFader[i].time = ltime;
        msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
        msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
      }
    }
    return;
  case SND_VOLGROUP_USER_MUSIC:
      type = 2;
      goto setup_type;
  case SND_VOLGROUP_USER_FX:
      type = 3;
      goto setup_type;
  case SND_VOLGROUP_DEFAULT_MUSIC:
      type = 0;
      goto setup_type;
  case SND_VOLGROUP_DEFAULT_FX:
      type = 1;
      goto setup_type;
  setup_type:
    for (i = 0; i < 32; ++i) {
      if (msx_synthMasterFader[i].type == type) {
        msx_synthMasterFader[i].target = (u32)volume << 16;
        msx_synthMasterFader[i].time = ltime;
        msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
        msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
      }
    }
    return;
  default:
    msx_synthMasterFader[vGroup].target = (u32)volume << 16;
    msx_synthMasterFader[vGroup].time = ltime;
    msx_synthMasterFader[vGroup].delta = (s32)(msx_synthMasterFader[vGroup].target - msx_synthMasterFader[vGroup].volume) / (s32)time;
    msx_synthMasterFader[vGroup].seqMode = seqMode;
    msx_synthMasterFader[vGroup].seqId = seqId;
    return;
  }
}


/* --- member 10: synthPauseVolume --- */
/* musyx: synth.c (synthPauseVolume, iso:synthPauseVolume, n64_ijim) */


void synthPauseVolume(u8 volume, u16 time, u8 vGroup) {
  u32 i;
  u32 ltime;
  u8 type;
  if (time == 0) {
      ++time;
  }
  ltime = time;
  sndConvertMs(&ltime);
  switch (vGroup) {
  case SND_VOLGROUP_ALL_DEFAULT:
    for (i = 0; i < 32; ++i) {
      if (msx_synthMasterFader[i].type == 0 || msx_synthMasterFader[i].type == 1) {
        msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
        msx_synthMasterFader[i].pauseTime = ltime;
        msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
      }
    }
    return;
  case SND_VOLGROUP_ALL_USER:
    for (i = 0; i < 32; ++i) {
      if (msx_synthMasterFader[i].type == 2 || msx_synthMasterFader[i].type == 3) {
        msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
        msx_synthMasterFader[i].pauseTime = ltime;
        msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
      }
    }
    return;
  case SND_VOLGROUP_USER_MUSIC:
      type = 2;
      goto setup_type;
  case SND_VOLGROUP_USER_FX:
      type = 3;
      goto setup_type;
  case SND_VOLGROUP_DEFAULT_MUSIC:
      type = 0;
      goto setup_type;
  case SND_VOLGROUP_DEFAULT_FX:
      type = 1;
      goto setup_type;
  setup_type:
    for (i = 0; i < 32; ++i) {
      if (msx_synthMasterFader[i].type == type) {
        msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
        msx_synthMasterFader[i].pauseTime = ltime;
        msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
      }
    }
    return;
  default:
    msx_synthMasterFader[vGroup].pauseTarget = (u32)volume << 16;
    msx_synthMasterFader[vGroup].pauseTime = ltime;
    msx_synthMasterFader[vGroup].pauseDelta = (s32)(msx_synthMasterFader[vGroup].pauseTarget - msx_synthMasterFader[vGroup].pauseVol) / (s32)time;
    return;
  }
}


/* --- member 11: synthInit --- */
/* musyx: synth.c (synthInit, iso:synthInit, n64_ijim) */


void synthInit(u32 mixFrq) {
  s32 i;
  mix_tscale_den_w = mixFrq;
  msx_synthTrackTime[3] = 0x1800;
  msx_synthIdleWaitActive = 0;
  for (i = 0; i < 32; ++i) {
    synthVoice[i].id = INVALID_HANDLE_U32;
    synthVoice[i].addr = (u32)(NULL);
    synthVoice[i].cFlags = 0;
    synthVoice[i].age = 0;
    synthVoice[i].prio = 0;
    synthVoice[i].loop = 0;
    synthVoice[i].midi = 0xFF;
    synthVoice[i].volume = 0;
    synthVoice[i].revVolScale = 0x80;
    synthVoice[i].revVolOffset = 0;
    synthVoice[i].panning[0] = synthVoice[i].panTarget[0] = 0x400000;
    synthVoice[i].panning[1] = synthVoice[i].panTarget[1] = 0;
    synthVoice[i].sweepOff[0] = 0;
    synthVoice[i].sweepOff[1] = 0;
    synthVoice[i].sweepNum[0] = 0;
    synthVoice[i].sweepNum[1] = 0;
    synthVoice[i].block = 0;
    synthVoice[i].vGroup = 28;
    synthVoice[i].lfo[0].period = 0;
    synthVoice[i].lfo[0].value = 0;
    synthVoice[i].lfo[1].period = 0;
    synthVoice[i].lfo[1].value = 0;
    synthVoice[i].portTime = 100;
    synthVoice[i].portType = 0;
    synthVoice[i].studio = 0;
  }
  for (i = 0; i < 32; ++i) {
    msx_synthMasterFader[i].volume = 0;
    msx_synthMasterFader[i].target = 0;
    msx_synthMasterFader[i].time = 0;
    msx_synthMasterFader[i].type = 4;
    msx_synthMasterFader[i].pauseVol = 0x7f0000;
  }
  msx_synthMasterFader[31].type = 1;
  for (i = 2; i >= 0; --i) {
    msx_synthMasterFader[28 + i].type = 0;
  }
  msx_synthMasterFader[26].volume = 0x7f0000;
  msx_synthMasterFader[27].volume = 0x7f0000;
  vidInit();
  synthInitAllocationAids();
  for (i = 15; i >= 0; --i) {
    synthGlobalVariable[i] = 0;
  }
  voiceInitLastStarted();
}


/* --- member 12: synthSendKeyOff --- */
/* musyx: synth.c (synthSendKeyOff, iso:synthSendKeyOff, n64_ijim) */


s32 synthSendKeyOff(u32 voiceid) {
  u32 i;
  s32 ret = -1;
  if (cast_walk_enable_latch != 0) {
    voiceid = vidGetInternalId(voiceid);
    while (voiceid != INVALID_HANDLE_U32) {
      i = voiceid & 0xff;
      if (synthVoice[i].id == voiceid) {
        synthVoice[i].cFlags |= 8;
        ret = 0;
      }
      voiceid = synthVoice[i].child;
    }
  }
  return ret;
}


/* --- member 13: synthSetBpm --- */
/* musyx: synth.c (synthSetBpm, iso:synthSetBpm, n64_ijim) */


void synthSetBpm(u32 bpm, u8 set) {
  if (set == 0xFF) {
      set = 3;
  }
  msx_synthTrackTime[set] = ((bpm << 3) * 1536) / 240;
}


/* --- member 14: synthSetMusicVolumeType --- */
/* musyx: synth.c (synthSetMusicVolumeType, iso:synthSetMusicVolumeType, n64_150) */
void synthSetMusicVolumeType(u8 vGroup, u8 type) {
  if (sndActive) {
    msx_synthMasterFader[vGroup].type = type;
  }
}

/* --- member 15: synthIsFadeOutActive --- */
/* musyx: synth.c (synthIsFadeOutActive, iso:synthIsFadeOutActive, n64_ijim) */


u32 synthIsFadeOutActive(u8 vGroup) {
  if (msx_synthMasterFader[vGroup].type != 4 && msx_synthMasterFader[vGroup].time != 0 && msx_synthMasterFader[vGroup].delta < 0) {
    return 1;
  }
  return 0;
}


/* --- member 16: synthFXStart --- */
/* musyx: synth.c (synthFXStart, iso:synthFXStart, n64_ijim) */


u32 synthFXStart(u16 fid, u8 vol, u8 pan, u8 studio) {
  FX_TAB *fx;
  u32 v = INVALID_HANDLE_U32;
  if ((fx = dataGetFX(fid)) != NULL) {
    if (vol == 0xFF) {
        vol = fx->volume;
    }
    if (pan == 0xFF) {
        pan = fx->panning;
    }
    v = synthStartSound(((u32)fx->macro << 16) | ((u32)fx->priority << 8) | fx->maxVoices,
                            fx->key | 0x80, vol, pan, 0xFF, 0xFF, 0, 0xFF, fx->vGroup, 0, studio);
  }
  return v;
}


/* --- member 17: synthFXCloneMidiSetup --- */
/* musyx: synth.c (synthFXCloneMidiSetup) */


void synthFXCloneMidiSetup(u32 destVoicePtrWord,u32 srcVoicePtrWord)

{
  inpFXCopyCtrl(7,destVoicePtrWord,srcVoicePtrWord);
  inpFXCopyCtrl(10,destVoicePtrWord,srcVoicePtrWord);
  inpFXCopyCtrl(0x5b,destVoicePtrWord,srcVoicePtrWord);
  inpFXCopyCtrl(0x80,destVoicePtrWord,srcVoicePtrWord);
  inpFXCopyCtrl(0x84,destVoicePtrWord,srcVoicePtrWord);
  return;
}

/* --- member 18: synthHandle --- */


void synthHandle(void)

{
  if (mix_tscale_num_w != 0) {
    
    cached_block_stride = (mix_tscale_num_w * 32000) / mix_tscale_den_w << 3;
    HandleVoices();
  }
  return;
}

/* --- member 19: synthGetTicksPerSec --- */
/* musyx: synth.c (synthGetTicksPerSec, iso:synthGetTicksPerSec, n64_ijim) */


u32 synthGetTicksPerSec(SYNTH_VOICE *svoice) {
  return msx_synthTrackTime[svoice->midiSet == MUSYX_MIDI_NONE ? 3 : svoice->midiSet];
}


/* --- member 20: synthInitPortamento --- */
/* musyx: synth.c (synthInitPortamento, iso:synthInitPortamento, n64_ijim) */


void synthInitPortamento(SYNTH_VOICE *svoice) {
  if (!(svoice->cFlags & 0x40000)) {
    if (svoice->portType == 1 && !(svoice->cFlags & 0x2000)) {
      svoice->portTime = 0;
    } else {
      svoice->portTime = svoice->portDuration;
    }
    svoice->portCurPitch = (u32)svoice->lastNote << 16;
  }
  if (svoice->midi != MUSYX_MIDI_NONE) {
    inpSetMidiPortState(svoice->midi, svoice->midiSet, 1);
  }
}


/* --- member 21: synthGetVolume --- */
/* musyx: synth.c (synthGetVolume, iso:synthGetVolume, n64_ijim_commuted) */


u16 synthGetVolume(u32 vid) {
  u32 i;
  vid = vidGetInternalId(vid);
  if (INVALID_HANDLE_U32 != vid) {
    i = vid & 0xff;
    if (synthVoice[i].id == vid && (synthVoice[i].cFlags & 0x2) == 0) {
      return synthVoice[i].curOutputVolume;
    }
  }
  return 0;
}


/* --- member 22: synthCheckPortamento --- */
/* musyx: synth.c (synthCheckPortamento, iso:synthCheckPortamento, n64_ijim) */


s32 synthCheckPortamento(u8 key, u8 midi, u8 midiSet) {
  s32 v;
  if (midi != MUSYX_MIDI_NONE && inpGetMidiPortState(midi, midiSet) != 0) {
    if ((v = do_voice_portamento(key & 0x7f, midi, midiSet)) != -1) {
      return v;
    }
  }
  return -1;
}

