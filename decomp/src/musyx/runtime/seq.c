/* MATCHING TIER-1 GROUP TU (31 fns): seqStartPlay + seqHandlePatterns + seqUpdatePatTimes + HandleNotes + seqHandlePitchBend + seqHandleModulation + seqHandleTracks + seqRewindMTrack + sndSeqGetLoopCount + seqPause + seqStop + seqSpeed + seqContinue + seqMute + entry_id_span_record_update + seqCrossFade + seqHandle + seqInit + sndSeqStop + sndSeqPause + sndSeqContinue + sndSeqMute + sndSeqSpeed + sndSeqLoop + sndSeqGetValid + sndSeqVolume + sndSeqGetVolGroup + sndSeqAssignVolGroup2Track + sndSeqCrossFade + sndSeqCrossFadeDone + seqKillAllInstances
   union 0x40022400..0x4002514c (11596 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "types.h"

/* --- member 0 (head): seqStartPlay --- */


extern SEQ_INST_N64 msx_seq_instances[3];
extern u32 chan_claim_count_w;
extern u8 synth_voices_block_table[38];
extern void synthVolume(u8, u16, u8, u8, u32);
extern void synthSetBpm(u32, u8);
extern void synthSetMusicVolumeType(u8, u8);
extern void inpResetMidiCtrl(u8 ch, u8 seqId);
extern void inpSetMidiCtrl(u8, u8, u8, u8);

extern u32 unseeded_ptr_cell;
extern u32 msx_seq_cur_id;
extern u8 msx_seq_cur_vgroup_vol;
extern F5Ptr32 msx_seq_note_free;
extern void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call);
extern u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup, s16 prioOffset, u8 studio);
extern void synthSendKeyOff(u32 id);
extern void seqRewindMTrack();
extern s32 mix_tscale_den_w;
extern u32 mix_tscale_num_w;
extern u8 msx_seq_cur_idx;
extern u8 cast_walk_enable_latch;
extern void voiceKillSound(u32);
extern void hwDisableIrq();
extern void hwEnableIrq();
extern u32 seqPlaySong(u16 gid, u16 sid, void *arr, SND_PLAYPARA_N64 *pp, u8 irq, u8 studio);
extern u32 sndSeqPlayEx(u16 gid, u16 sid, void *arr, SND_PLAYPARA_N64 *pp, u8 studio);
extern F5_RET_ABI(u32, u8) synthIsFadeOutActive(u8);
extern u32 sndFXCheck(u32);
extern NOTE_N64 msx_seq_note_pool[128];
extern u8 sndActive;

static __inline__ void BuildTransTab_n64(u8 *tab, PAGE_N64 *page) {
  u8 i;
  u8 *t = tab;
  PAGE_N64 *pg = page;
  for (i = 0; i < 128; ++i) {
    t[i] = 0xFF;
  }
  for (i = 0; pg->index != 0xFF; ++i, ++pg) {
    t[pg->index] = i;
  }
}

static __inline__ void DoPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
  PAGE_N64 *tab;
  SEQ_INST_N64 *s = seq;
  u8 p = prg;
  u8 m = midi;
  if (m != 9) {
    p = s->normTrans[p];
    if (p != 0xFF) {
      s->prgState[m] = ((u32)(tab = F5_PTR(PAGE_N64, s->normtab), tab[p].macro) << 16) | ((u32)F5_PTR(PAGE_N64, s->normtab)[p].prio << 8) | F5_PTR(PAGE_N64, s->normtab)[p].maxVoices;
    }
  } else {
    p = s->drumTrans[p];
    if (p != 0xFF) {
      s->prgState[9] = ((u32)(tab = F5_PTR(PAGE_N64, s->drumtab), tab[p].macro) << 16) | ((u32)F5_PTR(PAGE_N64, s->drumtab)[p].prio << 8) | F5_PTR(PAGE_N64, s->drumtab)[p].maxVoices;
    }
  }
}

static __inline__ u32 _GetPublicId_n64(u32 seqId) {
  u32 sid = seqId;
  u32 pub_id;
  u32 i;
  do {
    pub_id = chan_claim_count_w;
    chan_claim_count_w = (pub_id + 1) & 0x7FFFFFFF;
    for (i = 0; i < 3; ++i) {
      if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == pub_id) {
        pub_id = INVALID_HANDLE_U32;
        break;
      }
    }
  } while (pub_id == INVALID_HANDLE_U32);
  msx_seq_instances[sid].publicId = pub_id;
  return pub_id;
}

u32 seqStartPlay(PAGE_N64 *norm, PAGE_N64 *drum, MIDISETUP_N64 *midiSetup,
                                            ARR_N64 *song, SND_PLAYPARA_N64 *para, u8 studio) {
  u32 seqId;
  SEQ_INST_N64 *nseq;
  s32 i;
  u32 *tracktab;
  ARR_N64 *arr;
  SND_PLAYPARA_N64 *p = para;
  MIDISETUP_N64 *mset = midiSetup;
  PAGE_N64 *np = norm;
  PAGE_N64 *dp = drum;
  u8 st = studio;

  for (seqId = 0; seqId < 3; ++seqId) {
    if (msx_seq_instances[seqId].state != 0) {
      break;
    }
  }
  if (seqId != 3) {
  nseq = &msx_seq_instances[seqId];
  nseq->syncCrossU.flat.syncActive = 0;
  nseq->normtab = (u32)(np);
  nseq->drumtab = (u32)(dp);
  nseq->arrbase = (u32)(song);
  {
      u8 *nt = nseq->normTrans;
      PAGE_N64 *ntab = F5_PTR(PAGE_N64, nseq->normtab);
      BuildTransTab_n64(nt, ntab);
  }
  {
      u8 *dt = nseq->drumTrans;
      PAGE_N64 *dtab = F5_PTR(PAGE_N64, nseq->drumtab);
      BuildTransTab_n64(dt, dtab);
  }
  {
      u8 dv = seqId + 0x1C;
      nseq->defVGroup = dv;
  }
  for (i = 0; i < 38; ++i) {
    nseq->trackVolGroup[i] = nseq->defVGroup;
  }

  nseq->syncCrossU.flat.defStudio = st;
  if (p == NULL) {
    nseq->trackMute[0] = 0xFFFFFFFF;
    nseq->trackMute[1] = 0xFFFFFFFF;
    nseq->speed = 0x100;
  } else {
    if (p->flags & 1) {
      nseq->trackMute[0] = p->trackMute[0];
      nseq->trackMute[1] = p->trackMute[1];
    } else {
      nseq->trackMute[0] = 0xFFFFFFFF;
      nseq->trackMute[1] = 0xFFFFFFFF;
    }
    if (p->flags & 2) {
      nseq->speed = p->speed;
    } else {
      nseq->speed = 0x100;
    }
    if (p->flags & 8) {
      for (i = 0; i < p->numSeqVolDef; ++i) {
        nseq->trackVolGroup[F5_PTR(SND_SEQVOLDEF, p->seqVolDef)[i].track] = F5_PTR(SND_SEQVOLDEF, p->seqVolDef)[i].volGroup;
        synthSetMusicVolumeType(F5_PTR(SND_SEQVOLDEF, p->seqVolDef)[i].volGroup, 0);
      }
    }
    if (p->flags & 4) {
      synthVolume(0, 0, nseq->defVGroup, 0, 0);
      synthVolume(p->volume.target, p->volume.time, nseq->defVGroup, 0, 0);
      for (i = 0; i < p->numFaded; ++i) {
        synthVolume(0, 0, F5_PTR(u8, p->faded)[i], 0, 0);
        synthVolume(p->volume.target, p->volume.time, F5_PTR(u8, p->faded)[i], 0, 0);
      }
    }
  }

  arr = song;
  {
      u32 bpm = arr->info;
      nseq->bpm = bpm;
      synthSetBpm(bpm, seqId);
  }
  if (arr->mTrack != 0) {
    void *mt = (void *)(arr->mTrack + (u32)arr);
    nseq->mTrackBase = (u32)(mt);
    nseq->mTrackAddr = (u32)(mt);
    nseq->mTrackLow = 0;
    nseq->mTrackHigh = 0;
  } else {
    nseq->mTrackBase = (u32)(NULL);
  }
  nseq->loopDisable = 0;

  {
      u32 *tt = (u32 *)(arr->tTab + (u32)arr);
      tracktab = tt;
  }
  for (i = 0; i < 38; ++i) {
    synth_voices_block_table[i] = 0x7F;
    nseq->track[i].low = 0;
    nseq->track[i].high = 0;
    nseq->cpat[i].addr = (F5Ptr32)0;
    nseq->cpat[i].pbAddr = (F5Ptr32)0;
    nseq->cpat[i].modAddr = (F5Ptr32)0;
    if (tracktab[i] != 0) {
      nseq->track[i].addr = (F5Ptr32)(nseq->track[i].base_u.base_h = tracktab[i] + (u32)arr);
    } else {
      nseq->track[i].addr = (F5Ptr32)(nseq->track[i].base_u.base_h = 0);
    }
  }

  nseq->noteRoot = (u32)(NULL);
  nseq->keyOffRoot = (u32)(NULL);
  for (i = 0; i < 16; ++i) {
    inpResetMidiCtrl(i, seqId);
  }
  {
    u32 empty = INVALID_HANDLE_U32;
    for (i = 15; i >= 0; --i) {
      nseq->prgState[i] = empty;
    }
  }
  if (mset != NULL) {
    for (i = 0; i < 16; ++i) {
      DoPrgChange_n64(nseq, mset->channel[i].program, i);
      inpSetMidiCtrl(7, i, seqId, mset->channel[i].volume);
      inpSetMidiCtrl(10, i, seqId, mset->channel[i].panning);
      {
          u8 rv = mset->channel[i].reverb;
          inpSetMidiCtrl(91, i, seqId, rv);
      }
      {
          u8 ch = mset->channel[i].chorus;
          inpSetMidiCtrl(93, i, seqId, ch);
      }
    }
  }
  nseq->loopCnt = 0;
  if (p == NULL || (p->flags & 0x10) == 0) {
    nseq->active = 1;
  }
  seqId = _GetPublicId_n64(seqId);
  nseq->state = 0;
  return seqId;
  }
  return INVALID_HANDLE_U32;
}

/* --- member 1: seqHandlePatterns --- */


static __inline__ NOTE_N64 *AllocateNote_n64(void) {
  NOTE_N64 *n = (NOTE_N64 *)msx_seq_note_free;
  if (n != NULL) {
    if ((msx_seq_note_free = (F5Ptr32)(u32)n->next) != 0) {
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)(NULL);
    }
    {
      NOTE_N64 *nr = F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot);
      n->next = (u32)(nr);
      n->prev = (u32)(NULL);
      if (nr != NULL) {
        nr->prev = (u32)(n);
      }
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot = (u32)(n);
    }
  }
  return n;
}

static __inline__ void FreeNote_n64(NOTE_N64 *n) {
  if (F5_PTR(struct NOTE_N64, n->next) != NULL) {
    F5_PTR(struct NOTE_N64, n->next)->prev = F5_PTR(struct NOTE_N64, n->prev);
  }
  if (F5_PTR(struct NOTE_N64, n->prev) != NULL) {
    F5_PTR(struct NOTE_N64, n->prev)->next = (u32)F5_PTR(struct NOTE_N64, n->next);
  } else {
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot = (u32)F5_PTR(struct NOTE_N64, n->next);
  }
  if ((n->next = (u32)(msx_seq_note_free)) != 0) {
    ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)(n);
  }
  n->prev = (u32)(NULL);
  msx_seq_note_free = (F5Ptr32)(u32)n;
}

u32 seqHandlePatterns(void) {
  s32 i;
  u32 active = 0;

  for (i = 0; i < 38; ++i) {
    if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr != (F5Ptr32)0) {
      active = 1;
      while (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr != (F5Ptr32)0) {
        NOTE_DATA *pe = F5_PTR(NOTE_DATA, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr);
        u32 t = pe->time + ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].curTime;
        s32 key;
        s32 vel;
        u8 midi;
        s32 adv;

        if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].baseTime + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick < t) {
          break;
        }
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].curTime = t;
        key = pe->key;
        vel = pe->velocity;
        midi = ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi;
        if (key == 0xFF && vel == 0xFF) {
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr = (F5Ptr32)0;
          continue;
        }
        adv = 4;
        if ((key & 0x80) != 0 && vel == 0) {
          u8 prg = key & 0x7F;
          if (midi != 9) {
            prg = ((SEQ_INST_N64 *)unseeded_ptr_cell)->normTrans[prg];
            if (prg != 0xFF) {
              ((SEQ_INST_N64 *)unseeded_ptr_cell)->prgState[midi] = ((u32)((PAGE_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->normtab)[prg].macro << 16) | ((u32)((PAGE_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->normtab)[prg].prio << 8) | ((PAGE_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->normtab)[prg].maxVoices;
            }
          } else {
            prg = ((SEQ_INST_N64 *)unseeded_ptr_cell)->drumTrans[prg];
            if (prg != 0xFF) {
              ((SEQ_INST_N64 *)unseeded_ptr_cell)->prgState[9] = ((u32)((PAGE_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->drumtab)[prg].macro << 16) | ((u32)((PAGE_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->drumtab)[prg].prio << 8) | ((PAGE_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->drumtab)[prg].maxVoices;
            }
          }
        } else if ((key & 0x80) != 0 && vel == 1) {
          inpSetMidiCtrl(0x82, midi, (u8)msx_seq_cur_id, key & 0x7F);
        } else if ((key & 0x80) != 0 && (vel & 0x80) != 0) {
          if ((vel & 0x7F) == 0x68) {
            if (((SEQ_INST_N64 *)unseeded_ptr_cell)->syncCrossU.flat.syncActive != 0) {
              seqCrossFade(&((SEQ_INST_N64 *)unseeded_ptr_cell)->syncCrossU.syncCrossInfo, ((void *)((SEQ_INST_N64 *)unseeded_ptr_cell)->syncCrossU.flat.syncSeqIdPtr), 1);
              ((SEQ_INST_N64 *)unseeded_ptr_cell)->syncCrossU.flat.syncActive = 0;
            }
          } else {
            inpSetMidiCtrl(vel & 0x7F, midi, (u8)msx_seq_cur_id, key & 0x7F);
          }
        } else if (key != 0 || vel != 0) {
          s32 trk = ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].track;
          adv = 6;
          if ((((SEQ_INST_N64 *)unseeded_ptr_cell)->trackMute[trk / 32] & (1 << (trk & 0x1F))) != 0) {
            u32 id_pm = ((SEQ_INST_N64 *)unseeded_ptr_cell)->prgState[midi];
            if (id_pm != INVALID_HANDLE_U32) {
              NOTE_N64 *n;
              key += ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].transpose;
              key = key >= 0x80 ? 0x7F : key < 0 ? 0 : key;
              vel += ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].velocityAdd;
              vel = vel >= 0x80 ? 0x7F : vel < 0 ? 0 : vel;
              if ((n = AllocateNote_n64()) != NULL) {
                id_pm = synthStartSound(id_pm, key, vel, 0x40, midi, (u8)msx_seq_cur_id,
                                               0, trk, ((SEQ_INST_N64 *)unseeded_ptr_cell)->trackVolGroup[trk],
                                               msx_seq_cur_vgroup_vol != 0 ? -1 : 0, 0);
                if (id_pm != INVALID_HANDLE_U32) {
                  n->id = id_pm;
                  n->endTime = t + F5_PTR(NOTE_DATA, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr)->length;
                  {
                    SEQ_INST_N64 *sp = (SEQ_INST_N64 *)&((u8 *)unseeded_ptr_cell)[i * sizeof(CPAT_N64)];
                    n->curLow = sp->cpat[0].lTime;
                    n->curHigh = sp->cpat[0].baseTime;
                  }
                } else {
                  FreeNote_n64(n);
                }
              }
            }
          }
        }
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr + adv);
      }
    }
  }
  return active;
}

/* --- member 2: seqUpdatePatTimes --- */
/* musyx: seq.c (seqUpdatePatTimes, iso:seqUpdatePatTimes, n64_ijim) */


void seqUpdatePatTimes(void) {
  s32 i;
  for (i = 0; i < 38; ++i) {
    if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr != (F5Ptr32)0 || ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr != (F5Ptr32)0 || ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr != (F5Ptr32)0) {
      s32 lo = ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].lTime + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].lTime = lo & 0xFFFF;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].baseTime += (lo >> 16) + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
    }
  }
}


/* --- member 3: HandleNotes --- */
/* musyx: seq.c (HandleNotes) */


u32 HandleNotes(void) {
  NOTE_N64 *n;
  NOTE_N64 *next;
  if (F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot) == NULL) {
    return 0;
  }
  n = F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot);
  do {
    next = F5_PTR(struct NOTE_N64, n->next);
    if (n->curHigh + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick >= n->endTime) {
      NOTE_N64 *ko;
      synthSendKeyOff(n->id);
      if (F5_PTR(struct NOTE_N64, n->next) != NULL) {
        F5_PTR(struct NOTE_N64, n->next)->prev = F5_PTR(struct NOTE_N64, n->prev);
      }
      if (F5_PTR(struct NOTE_N64, n->prev) != NULL) {
        F5_PTR(struct NOTE_N64, n->prev)->next = (u32)F5_PTR(struct NOTE_N64, n->next);
      } else {
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot = (u32)F5_PTR(struct NOTE_N64, n->next);
      }
      ko = F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot);
      n->next = (u32)(ko);
      if (ko != NULL) {
        ko->prev = (u32)(n);
      }
      n->prev = (u32)(NULL);
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot = (u32)(n);
    } else {
      s32 lo = n->curLow + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
      n->curLow = lo & 0xFFFF;
      lo >>= 16;
      n->curHigh += lo + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
    }
    n = next;
  } while (n != NULL);
  return 1;
}

/* --- member 4: seqHandlePitchBend --- */
/* musyx: seq.c (seqHandlePitchBend, iso:seqHandlePitchBend, n64_ijim) */


void seqHandlePitchBend(void) {
  s32 i;
  s32 done;
  u8 b0, b1;
  u32 dt;
  s32 adv;
  s16 dv;
  for (i = 0; i < 38; ++i) {
    if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr != (F5Ptr32)0) {
      done = 0;
      do {
        b0 = F5_PTR(u8, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr)[0];
        b1 = F5_PTR(u8, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr)[1];
        if (b0 == 0x80 && b1 == 0) {
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr = (F5Ptr32)0;
          done = 1;
        } else {
          if (b0 & 0x80) {
              dt = ((b0 & 0x7F) << 8) | b1;
              adv = 2;
          }
          else {
              dt = b0;
              adv = 1;
          }
          if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbTime + dt <= (u32)(((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].baseTime + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick)) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbTime += dt;
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr + adv);
            b0 = F5_PTR(u8, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr)[0];
            b1 = F5_PTR(u8, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr)[1];
            if (b0 & 0x80) {
              dv = ((b0 & 0x7F) << 8) | b1;
              dv <<= 1;
              dv >>= 1;
              ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr + 2);
            } else {
              dv = b0;
              dv <<= 9;
              dv >>= 9;
              ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr + 1);
            }
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbVal += dv;
            inpSetMidiCtrl(0x80, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi, msx_seq_cur_id, (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbVal >> 7) & 0xFF);
            inpSetMidiCtrl(0x81, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi, msx_seq_cur_id, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbVal & 0x7F);
          } else {
            done = 1;
          }
        }
      } while (!done);
    }
  }
}


/* --- member 5: seqHandleModulation --- */
/* musyx: seq.c (seqHandleModulation, iso:seqHandleModulation, n64_ijim) */


void seqHandleModulation(void) {
  s32 i;
  s32 done;
  u8 b0, b1;
  s32 adv;
  s16 v;
  for (i = 0; i < 38; ++i) {
    if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr != (F5Ptr32)0) {
      done = 0;
      do {
        b0 = F5_PTR(u8, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr)[0];
        b1 = F5_PTR(u8, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr)[1];
        if (b0 == 0x80 && b1 == 0) {
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr = (F5Ptr32)0;
          done = 1;
        } else {
          if (b0 & 0x80) {
              v = ((b0 & 0x7F) << 8) | b1;
              adv = 2;
          }
          else {
              v = b0;
              adv = 1;
          }
          if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modTime + v <= (u32)(((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].baseTime + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick)) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modTime += v;
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr + adv);
            b0 = F5_PTR(u8, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr)[0];
            b1 = F5_PTR(u8, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr)[1];
            if (b0 & 0x80) {
              v = ((b0 & 0x7F) << 8) | b1;
              v <<= 1;
              v >>= 1;
              ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr + 2);
            } else {
              v = (s8)b0;
              ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr + 1);
            }
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modVal += v;
            inpSetMidiCtrl(0x01, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi, msx_seq_cur_id, (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modVal >> 7) & 0xFF);
            inpSetMidiCtrl(0x21, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi, msx_seq_cur_id, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modVal & 0x7F);
          } else {
            done = 1;
          }
        }
      } while (!done);
    }
  }
}


/* --- member 6: seqHandleTracks --- */


static __inline__ void DoTrackPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
  if (midi != 9) {
    prg = seq->normTrans[prg];
    if (prg != 0xFF) {
      seq->prgState[midi] = ((u32)(F5_PTR_LOAD(&seq->normtab, PAGE_N64))[prg].macro << 16) | ((u32)(F5_PTR_LOAD(&seq->normtab, PAGE_N64))[prg].prio << 8) | (F5_PTR_LOAD(&seq->normtab, PAGE_N64))[prg].maxVoices;
    }
  } else {
    prg = seq->drumTrans[prg];
    if (prg != 0xFF) {
      seq->prgState[9] = ((u32)(F5_PTR_LOAD(&seq->drumtab, PAGE_N64))[prg].macro << 16) | ((u32)(F5_PTR_LOAD(&seq->drumtab, PAGE_N64))[prg].prio << 8) | (F5_PTR_LOAD(&seq->drumtab, PAGE_N64))[prg].maxVoices;
    }
  }
}

u32 seqHandleTracks(void) {
  s32 i;
  s32 rewind = 1;
  u32 active = 0;
  u32 tmp;

  for (i = 0; i < 38; ++i) {
    if (((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr != (F5Ptr32)0) {
      active = 1;
      for (;;) {
        TENTRY *te = F5_PTR(TENTRY, ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr);
        if (((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].high + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick < te->time) {
          break;
        }
        switch (te->pattern) {
        case SEQ_TRACK_END:
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr = (F5Ptr32)0;
          goto next_track;
        case SEQ_TRACK_LOOP:
          if (((SEQ_INST_N64 *)unseeded_ptr_cell)->loopDisable != 0) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr = (F5Ptr32)0;
            goto next_track;
          }
          tmp = *(u16 *)&te->transpose;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr = (F5Ptr32)(u32)&F5_PTR(TENTRY_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].base_u.base_h)[tmp];
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].high = ((ARR_N64 *)(*(F5Ptr32B *)&((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase))->loopPoint;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].low = 0;
          if (rewind != 0) {
            seqRewindMTrack(((ARR_N64 *)(*(F5Ptr32B *)&((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase))->loopPoint);
            rewind = 0;
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->loopCnt++;
          }
          break;
        default:
            {
          ARR_N64 *arr = F5_PTR(ARR_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase);
          u32 *pTab = (u32 *)(arr->pTab + (u32)arr);
          SEQ_PATTERN *pptr = (SEQ_PATTERN *)(pTab[te->pattern] + (u32)arr);
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].baseTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].lTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].curTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr = (F5Ptr32)(u32)&pptr->noteData;
          tmp = pptr->pitchBend;
          if (tmp != 0) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr = (F5Ptr32)(tmp + (u32)arr);
          } else {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr = (F5Ptr32)0;
          }
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbVal = 0x2000;
          if (pptr->modulation != 0) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr = (F5Ptr32)(u32)&F5_PTR(u8, pptr->modulation)[((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase];
          } else {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr = (F5Ptr32)0;
          }
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modVal = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi = ((u8 *)(((ARR_N64 *)(*(F5Ptr32B *)&((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase))->tmTab + ((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase))[i];
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].velocityAdd = te->velocityAdd;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].transpose = te->transpose;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].track = i;
          if (te->prgChange != 0xFF) {
            DoTrackPrgChange_n64((SEQ_INST_N64 *)unseeded_ptr_cell, te->prgChange, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi);
          }
          if (te->velocity != 0xFF) {
            inpSetMidiCtrl(7, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi, (u8)msx_seq_cur_id, te->velocity);
          }
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr + sizeof(TENTRY_N64));
          break;
        }
        }
      }
      tmp = ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].low + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].low = tmp & 0xFFFF;
      tmp >>= 16;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].high += tmp + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
    }
next_track:;
  }
  return active;
}

/* --- member 7: seqRewindMTrack --- */
/* musyx: seq.c (seqRewindMTrack, iso:seqRewindMTrack, n64_ijim) */


void seqRewindMTrack(s32 deltaTime) {
  if (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase) != NULL) {
    u32 tickDelta;
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr = (u32)(((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase));
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh = deltaTime;
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackLow = 0;
    while (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->time != INVALID_HANDLE_U32 &&
           (u32)(((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick) >= ((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->time) {
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm = ((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->bpm;
      synthSetBpm(((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm, msx_seq_cur_idx);
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr += sizeof(MTRACK_DATA_N64);
    }
    tickDelta = ((((((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm * 384 * 8) / 60) * ((s32)(mix_tscale_num_w << 16) / mix_tscale_den_w)) >> 3);
    tickDelta = (tickDelta * ((SEQ_INST_N64 *)unseeded_ptr_cell)->speed) >> 8;
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow = tickDelta & 0xFFFF;
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh = tickDelta >> 16;
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick = ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh >> 1;
  }
}


/* --- member 8: sndSeqGetLoopCount --- */
/* musyx: seq.c (sndSeqGetLoopCount, inl_prev:sndSeqGetLoopCount, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64(u32 seqId);
static __inline__ u32 _seqGetPriv_n64(u32 seqId) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}
u16 sndSeqGetLoopCount(u32 seqId) {
  if (cast_walk_enable_latch) {
    if ((seqId = _seqGetPriv_n64(seqId)) != INVALID_HANDLE_U32) {
      if ((seqId & 0x80000000) == 0) {
        return msx_seq_instances[seqId].loopCnt;
      }
    }
  }
  return 0;
}


/* --- member 9: seqPause --- */
/* musyx: seq.c (seqPause, inl_prev:seqPause, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g9(u32 seqId);
static __inline__ void _seqKillNotes_n64(SEQ_INST_N64 *seq);
static __inline__ void _seqResetNotes_n64(SEQ_INST_N64 *seq);
static __inline__ u32 _seqGetPriv_n64_g9(u32 seqId) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}
static __inline__ void _seqKillNotes_n64(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}
static __inline__ void _seqResetNotes_n64(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  if ((n = F5_PTR(NOTE_N64, seq->noteRoot)) != NULL) {
    for (; F5_PTR(struct NOTE_N64, n->next) != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    }
    if (msx_seq_note_free != 0) {
      n->next = (u32)(msx_seq_note_free);
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)(n);
    }
    msx_seq_note_free = seq->noteRoot;
    seq->noteRoot = 0;
  }
  if ((n = F5_PTR(NOTE_N64, seq->keyOffRoot)) != NULL) {
    for (; F5_PTR(struct NOTE_N64, n->next) != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    }
    if (msx_seq_note_free != 0) {
      n->next = (u32)(msx_seq_note_free);
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)(n);
    }
    msx_seq_note_free = seq->keyOffRoot;
    seq->keyOffRoot = 0;
  }
}
void seqPause(u32 seqId) {
  if ((seqId = _seqGetPriv_n64_g9(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        msx_seq_instances[seqId].active = 0;
        _seqKillNotes_n64(&msx_seq_instances[seqId]);
        _seqResetNotes_n64(&msx_seq_instances[seqId]);
      }
    } else {
      seqId &= ~0x80000000;
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 8;
      }
    }
  }
}


/* --- member 10: seqStop --- */
/* musyx: seq.c (seqStop, inl_prev:seqStop, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g10(u32 seqId);
static __inline__ void _seqKillNotes_n64_g10(SEQ_INST_N64 *seq);
static __inline__ void _seqResetNotes_n64_g10(SEQ_INST_N64 *seq);
static __inline__ u32 _seqGetPriv_n64_g10(u32 seqId) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}
static __inline__ void _seqKillNotes_n64_g10(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}
static __inline__ void _seqResetNotes_n64_g10(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  if ((n = F5_PTR(NOTE_N64, seq->noteRoot)) != NULL) {
    for (; F5_PTR(struct NOTE_N64, n->next) != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    }
    if (msx_seq_note_free != 0) {
      n->next = (u32)(msx_seq_note_free);
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)(n);
    }
    msx_seq_note_free = seq->noteRoot;
    seq->noteRoot = 0;
  }
  if ((n = F5_PTR(NOTE_N64, seq->keyOffRoot)) != NULL) {
    for (; F5_PTR(struct NOTE_N64, n->next) != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    }
    if (msx_seq_note_free != 0) {
      n->next = (u32)(msx_seq_note_free);
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)(n);
    }
    msx_seq_note_free = seq->keyOffRoot;
    seq->keyOffRoot = 0;
  }
}
void seqStop(u32 seqId) {
  if ((seqId = _seqGetPriv_n64_g10(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        msx_seq_instances[seqId].active = 0;
        _seqKillNotes_n64_g10(&msx_seq_instances[seqId]);
        _seqResetNotes_n64_g10(&msx_seq_instances[seqId]);
      }
      msx_seq_instances[seqId].state = 1;
    } else {
      seqId &= ~0x80000000;
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        F5_PTR_STORE(&msx_seq_instances[seqId].syncCrossU.flat.syncSeqIdPtr, void, NULL);
      }
    }
  }
}


/* --- member 11: seqSpeed --- */
/* musyx: seq.c (seqSpeed, inl_prev:seqSpeed, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g11(u32 seqId);
static __inline__ u32 _seqGetPriv_n64_g11(u32 seqId) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}
void seqSpeed(u32 seqId, u16 speedScale) {
  seqId = _seqGetPriv_n64_g11(seqId);
  if (seqId != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      msx_seq_instances[seqId].speed = speedScale;
    } else {
      seqId &= ~0x80000000;
      msx_seq_instances[seqId].syncCrossU.flat.speed2 = speedScale;
      msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 0x20;
    }
  }
}


/* --- member 12: seqContinue --- */
/* musyx: seq.c (seqContinue, inl_prev:seqContinue, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g12(u32 seqId);
static __inline__ u32 _seqGetPriv_n64_g12(u32 seqId) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}
void seqContinue(u32 seqId) {
  if ((seqId = _seqGetPriv_n64_g12(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      msx_seq_instances[seqId].active = 1;
    } else {
      msx_seq_instances[seqId & 0x7FFFFFFF].syncCrossU.flat.xfFlags &= ~8;
    }
  }
}


/* --- member 13: seqMute --- */
/* musyx: seq.c (seqMute, inl_prev:seqMute, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g13(u32 seqId);
static __inline__ u32 _seqGetPriv_n64_g13(u32 seqId) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}
void seqMute(u32 seqId, u32 mask1, u32 mask2) {
  seqId = _seqGetPriv_n64_g13(seqId);
  if (seqId != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      msx_seq_instances[seqId].trackMute[0] = mask1;
      msx_seq_instances[seqId].trackMute[1] = mask2;
    } else {
      seqId &= ~0x80000000;
      msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 0x10;
      msx_seq_instances[seqId].syncCrossU.flat.trackMute2[0] = mask1;
      msx_seq_instances[seqId].syncCrossU.flat.trackMute2[1] = mask2;
    }
  }
}


/* --- member 14: entry_id_span_record_update --- */
/* musyx: seq.c (seqVolume, inl_prev:seqVolume, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g14(u32 seqId);
static __inline__ u32 _seqGetPriv_n64_g14(u32 seqId) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}
void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode) {
  u32 i;
  u32 pub_id = seqId;
  if ((seqId = _seqGetPriv_n64_g14(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      synthVolume(volume, time, msx_seq_instances[seqId].defVGroup, mode, pub_id);
      for (i = 0; i < 38; ++i) {
        if (msx_seq_instances[seqId].trackVolGroup[i] != msx_seq_instances[seqId].defVGroup) {
          synthVolume(volume, time, msx_seq_instances[seqId].trackVolGroup[i], 0, 0);
        }
      }
    } else {
      seqId &= ~0x80000000;
      switch (mode & 0xF) {
      case SEQ_VOL_MODE_NORMAL:
        msx_seq_instances[seqId].syncCrossU.flat.vol2 = volume;
        break;
      case SEQ_VOL_MODE_STOP:
        msx_seq_instances[seqId].syncCrossU.flat.syncSeqIdPtr = (u32)(NULL);
        break;
      case SEQ_VOL_MODE_PAUSE:
        msx_seq_instances[seqId].syncCrossU.flat.vol2 = volume;
        msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 8;
        break;
      case SEQ_VOL_MODE_MUTE:
        msx_seq_instances[seqId].syncCrossU.flat.vol2 = volume;
        msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 0x80;
        break;
      }
    }
  }
}


/* --- member 15: seqCrossFade --- */
/* musyx: seq.c (seqCrossFade) */


static __inline__ u32 _seqGetPrivateId_n64(u32 seqId) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call) {
  SND_PLAYPARA_N64 pp;
  u32 seqId;

  seqId = _seqGetPrivateId_n64(ci->seqId1);
  if (seqId == INVALID_HANDLE_U32) {
    return;
  }

  if ((ci->flags & 4) != 0) {
    msx_seq_instances[seqId].syncCrossU.syncCrossInfo = *(SND_CROSSFADE_N64 *)ci;
    msx_seq_instances[seqId].syncCrossU.flat.syncActive = 1;
    msx_seq_instances[seqId].syncCrossU.flat.syncSeqIdPtr = (u32)(new_seqId);
    msx_seq_instances[seqId].syncCrossU.syncCrossInfo.flags &= ~4;
#ifdef PC_PORT
    /* On N64 writing *new_seqId when new_seqId == NULL hits RDRAM physical 0; on x86-64
     * it SIGSEGVs (line 1029 below already checks new_seqId == NULL). */
    if (new_seqId != NULL) {
      *new_seqId = ci->seqId1 | 0x80000000;
    }
#else
    *new_seqId = ci->seqId1 | 0x80000000;
#endif
    return;
  }

  if (irq_call) {
    if ((ci->flags & 1) != 0) {
      seqVolume(0, ci->time1, ci->seqId1, 2);
    } else if ((ci->flags & 0x40) != 0) {
      seqVolume(0, ci->time1, ci->seqId1, 3);
    } else {
      seqVolume(0, ci->time1, ci->seqId1, 1);
    }
  } else {
    if ((ci->flags & 1) != 0) {
      _sndSeqVolume(0, ci->time1, ci->seqId1, 2);
    } else if ((ci->flags & 0x40) != 0) {
      _sndSeqVolume(0, ci->time1, ci->seqId1, 3);
    } else {
      _sndSeqVolume(0, ci->time1, ci->seqId1, 1);
    }
  }

  if (new_seqId == NULL) {
    return;
  }

  if ((ci->flags & 2) != 0) {
    if (_seqGetPrivateId_n64(ci->seqId2) != INVALID_HANDLE_U32) {
      if (irq_call) {
        seqContinue(ci->seqId2);
        seqVolume(ci->vol2, ci->time2, ci->seqId2, 0);
        if ((ci->flags & 0x10) != 0) {
          seqMute(ci->seqId2, ci->trackMute2[0], ci->trackMute2[1]);
        }
        if ((ci->flags & 0x20) != 0) {
          seqSpeed(ci->seqId2, ci->speed2);
        }
      } else {
        _sndSeqContinue(ci->seqId2);
        _sndSeqVolume(ci->vol2, ci->time2, ci->seqId2, 0);
        if ((ci->flags & 0x10) != 0) {
          _sndSeqMute(ci->seqId2, ci->trackMute2[0], ci->trackMute2[1]);
        }
        if ((ci->flags & 0x20) != 0) {
          _sndSeqSpeed(ci->seqId2, ci->speed2);
        }
      }
      *new_seqId = ci->seqId2;
    } else {
      *new_seqId = INVALID_HANDLE_U32;
    }
  } else {
    pp.flags = 4;
    if ((ci->flags & 8) != 0) {
      pp.flags |= 0x10;
    }
    if ((ci->flags & 0x20) != 0) {
      pp.flags |= 2;
      pp.speed = ci->speed2;
    }
    if ((ci->flags & 0x10) != 0) {
      pp.flags |= 1;
      pp.trackMute[0] = ci->trackMute2[0];
      pp.trackMute[1] = ci->trackMute2[1];
    }
    pp.volume.time = ci->time2;
    pp.volume.target = ci->vol2;
    pp.numFaded = 0;
    if (irq_call != 0) {
      if ((*new_seqId = seqPlaySong(ci->gid2, ci->sid2, F5_PTR(void, ci->arrfile2), &pp, 1, ci->studio2)) != INVALID_HANDLE_U32 &&
          (ci->flags & 0x80) != 0) {
        seqMute(*new_seqId, 0, 0);
      }
    } else {
      if ((*new_seqId = sndSeqPlayEx(ci->gid2, ci->sid2, F5_PTR(void, ci->arrfile2), &pp, ci->studio2)) != INVALID_HANDLE_U32 &&
          (ci->flags & 0x80) != 0) {
        _sndSeqMute(*new_seqId, 0, 0);
      }
    }
  }
}

/* --- member 16: seqHandle --- */
/* musyx: seq.c (seqHandle, iso:seqHandle, n64_ijim) */


void seqHandle(void) {
  u32 i;
  if (mix_tscale_num_w != 0) {
    for (i = 0; i < 3; ++i) {
      if (msx_seq_instances[i].active != 0) {
        u32 tickDelta;
        u32 r1, r2, r3;
        NOTE_N64 *n, *next;
        unseeded_ptr_cell = (u32)(&msx_seq_instances[i]);
        msx_seq_cur_id = i;
        msx_seq_cur_vgroup_vol = synthIsFadeOutActive(msx_seq_instances[i].defVGroup);
        if (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase) != NULL) {
          while (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->time != INVALID_HANDLE_U32 &&
                 (u32)(((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick) >= ((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->time) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm = ((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->bpm;
            synthSetBpm(((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm, msx_seq_cur_id);
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr += sizeof(MTRACK_DATA_N64);
          }
        }
        tickDelta = ((((((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm * 384 * 8) / 60) * ((s32)(mix_tscale_num_w << 16) / mix_tscale_den_w)) >> 3);
        tickDelta = (tickDelta * ((SEQ_INST_N64 *)unseeded_ptr_cell)->speed) >> 8;
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow = tickDelta & 0xFFFF;
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh = tickDelta >> 16;
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick = ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh >> 1;
        if (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase) != NULL) {
          u32 lo = ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackLow + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackLow = lo & 0xFFFF;
          lo >>= 16;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh += lo + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
        }
        r1 = seqHandleTracks();
        r2 = seqHandlePatterns();
        seqHandlePitchBend();
        seqHandleModulation();
        seqUpdatePatTimes();
        r3 = HandleNotes();
        n = F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot);
        while (n != NULL) {
          next = F5_PTR(struct NOTE_N64, n->next);
          if (sndFXCheck(n->id) == INVALID_HANDLE_U32) {
            if (F5_PTR(struct NOTE_N64, n->next) != NULL) {
                F5_PTR(struct NOTE_N64, n->next)->prev = F5_PTR(struct NOTE_N64, n->prev);
            }
            if (F5_PTR(struct NOTE_N64, n->prev) != NULL) {
                F5_PTR(struct NOTE_N64, n->prev)->next = (u32)F5_PTR(struct NOTE_N64, n->next);
            }
            else {
                ((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot = (u32)F5_PTR(struct NOTE_N64, n->next);
            }
            if ((n->next = (u32)(msx_seq_note_free)) != 0) {
                ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)(n);
            }
            n->prev = (u32)(NULL);
            msx_seq_note_free = (F5Ptr32)(u32)n;
          }
          n = next;
        }
        if (r1 == 0 && r2 == 0 && r3 == 0) {
          msx_seq_instances[i].active = 0;
          msx_seq_instances[i].state = 1;
        }
      }
    }
  }
}


/* --- member 17: seqInit --- */
/* musyx: seq.c (seqInit, inl_prev:seqInit, n64_ijim) */


static __inline__ void _seqClearNotes_n64(void);
static __inline__ void _seqClearNotes_n64(void) {
  NOTE_N64 *ln = NULL;
  s32 i;
  msx_seq_note_free = (F5Ptr32)(u32)&msx_seq_note_pool[0];
  for (i = 0; i < 128; ++i) {
    msx_seq_note_pool[i].prev = (u32)(ln);
    if (ln != NULL) {
        ln->next = (u32)(&msx_seq_note_pool[i]);
    }
    ln = &msx_seq_note_pool[i];
  }
  ln->next = (u32)(NULL);
}
void seqInit(void) {
  u32 i;
  for (i = 0; i < 3; ++i) {
    msx_seq_instances[i].active = 0;
    msx_seq_instances[i].state = 1;
  }
  _seqClearNotes_n64();
  chan_claim_count_w = 0;
}


/* --- member 18: sndSeqStop --- */
/* musyx: seq_api.c (sndSeqStop) */

void sndSeqStop(u32 wrapped_arg)

{
  if (sndActive != 0) {
    hwDisableIrq();
    seqStop(wrapped_arg);
    hwEnableIrq();
  }
  return;
}

/* --- member 19: sndSeqPause --- */
/* musyx: seq_api.c (sndSeqPause) */

void sndSeqPause(s32 seqIdxWord) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqPause(seqIdxWord);
        hwEnableIrq();
    }
}

/* --- member 20: sndSeqContinue --- */
/* musyx: seq_api.c (sndSeqContinue) */

void sndSeqContinue(s32 seqIdxWord) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqContinue(seqIdxWord);
        hwEnableIrq();
    }
}

/* --- member 21: sndSeqMute --- */
/* musyx: seq_api.c (sndSeqMute) */

void sndSeqMute(s32 seqIdWord, s32 muteMask1Word, s32 muteMask2Word) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqMute(seqIdWord, muteMask1Word, muteMask2Word);
        hwEnableIrq();
    }
}

/* --- member 22: sndSeqSpeed --- */
/* musyx: seq_api.c (sndSeqSpeed) */

void sndSeqSpeed(u32 seqIdWord,u16 speedWord)

{
  if (sndActive != 0) {
    hwDisableIrq();
    seqSpeed(seqIdWord,speedWord);
    hwEnableIrq();
  }
  return;
}

/* --- member 23: sndSeqLoop --- */
/* musyx: seq_api.c (sndSeqLoop, inl_prev:sndSeqLoop, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(push, 1)

#pragma pack(pop)

static __inline__ u32 _seqGetPrivateId_n64(u32 seqId);
u32 sndSeqLoop(u32 seqId, u8 on) {
  if (cast_walk_enable_latch) {
    if ((seqId = _seqGetPrivateId_n64(seqId)) != INVALID_HANDLE_U32) {
      if ((seqId & 0x80000000) == 0) {
        msx_seq_instances[seqId].loopDisable = !on;
        return 1;
      }
    }
  }
  return 0;
}


/* --- member 24: sndSeqGetValid --- */
/* musyx: seq_api.c (sndSeqGetValid, inl_prev:sndSeqGetValid, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(push, 1)

#pragma pack(pop)

u32 sndSeqGetValid(u32 seqId) {
  if (cast_walk_enable_latch) {
    return _seqGetPrivateId_n64(seqId) != INVALID_HANDLE_U32;
  }
  return 0;
}


/* --- member 25: sndSeqVolume --- */
/* musyx: seq_api.c (sndSeqVolume) */


void sndSeqVolume(u8 passthru_a,u16 passthru_b,u32 passthru_c,u8 passthru_d)

{
  if (sndActive != 0) {
    hwDisableIrq();
    seqVolume(passthru_a,passthru_b,passthru_c,passthru_d);
    hwEnableIrq();
  }
  return;
}

/* --- member 26: sndSeqGetVolGroup --- */
/* musyx: seq_api.c (sndSeqGetVolGroup, inl_prev:sndSeqGetVolGroup, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(push, 1)

#pragma pack(pop)

u8 sndSeqGetVolGroup(u32 seqId) {
  if (cast_walk_enable_latch) {
    if ((seqId = _seqGetPrivateId_n64(seqId)) != INVALID_HANDLE_U32) {
      return msx_seq_instances[seqId].defVGroup;
    }
  }
  return 0;
}


/* --- member 27: sndSeqAssignVolGroup2Track --- */
/* musyx: seq_api.c (sndSeqAssignVolGroup2Track, inl_prev:sndSeqAssignVolGroup2Track, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(push, 1)

#pragma pack(pop)

void sndSeqAssignVolGroup2Track(u32 seqId, u8 track, u8 vGroup) {
  if (cast_walk_enable_latch) {
    if ((seqId = _seqGetPrivateId_n64(seqId)) != INVALID_HANDLE_U32) {
      msx_seq_instances[seqId].trackVolGroup[track] = vGroup;
      synthSetMusicVolumeType(vGroup, 2);
    }
  }
}


/* --- member 28: sndSeqCrossFade --- */
/* musyx: seq_api.c (sndSeqCrossFade) */


void sndSeqCrossFade(s32 crossfadeInfoPtrWord, s32 newSeqIdWord) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqCrossFade(F5_PTR(void, crossfadeInfoPtrWord), F5_PTR(void, newSeqIdWord), 0);
        hwEnableIrq();
    }
}

/* --- member 29: sndSeqCrossFadeDone --- */
/* musyx: seq_api.c (sndSeqCrossFadeDone) */


s32 sndSeqCrossFadeDone(u32 *new_seq_id_ptr)
{
  u32 new_seq_id_value;
  new_seq_id_value = *new_seq_id_ptr;
  if (new_seq_id_value != (-1U))
  {
    return (new_seq_id_value >> 0x1F) ^ 1;
  }
  return 1;
}

/* --- member 30: seqKillAllInstances --- */
/* musyx: seq_api.c (seqKillAllInstances) */


s32 seqKillAllInstances(void) {
    s32 *pInstCursor;
    s32 instanceSeqWord;
    s32 instancesRemainingFlag;
    u32 instIdx;

    instIdx = 0;
    pInstCursor = ((s32 *)msx_seq_instances);
    do {
        instanceSeqWord = *pInstCursor;
        pInstCursor += 652;
        instIdx += 1;
        seqStop(instanceSeqWord);
        instancesRemainingFlag = instIdx < 3U;
    } while (instancesRemainingFlag != 0);
    return instancesRemainingFlag;
}
