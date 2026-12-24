/* MATCHING TIER-1 GROUP TU (13 fns): vidRemoveVoiceReferences + vidMakeNew + voiceRemovePriority + voiceSetPriority + voiceAllocate + voiceFree + synthInitAllocationAids + voiceBlock + voiceKillSound + synthKillAllVoices + vidInit + search_key_slot_scan + voiceUnblock
   union 0x4002bc60..0x4002cc8c (4140 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): vidRemoveVoiceReferences --- */
/* musyx: synthvoice.c (vidRemoveVoiceReferences, iso:vidRemoveVoiceReferences, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)

extern SYNTH_VOICE synthVoice[32];


extern void voiceResetLastStarted();
extern VID_LIST vidList[32];
extern u32 vidRoot;
extern u32 vidFree;

extern u32 vidCurrentId;
extern SYNTH_VOICELIST voicePrioSortVoices[32];
extern u8 voicePrioSortVoicesRoot[256];
extern SYNTH_ROOTLIST voicePrioSortRootList[256];
extern u16 voicePrioSortRootListRoot;
extern u8 synthIdleWaitActive;
extern u8 voiceFxRunning;
extern u8 voiceMusicRunning;
extern u8 msx_synthInfo_maxMusic;
extern u8 msx_synthInfo_maxSFX;
extern u8 msx_synthInfo_voiceNum;
extern u8 voiceListRoot;
extern SYNTH_VOICELIST voiceList[32];
extern u8 voiceListInsert;
extern void hwBreak(s32 vid);
extern u32 hwIsActive(u32);
extern void hwOff(s32 vid);
extern u8 cast_walk_enable_latch;

void vidRemoveVoiceReferences(SYNTH_VOICE *svoice) {
  voiceResetLastStarted(svoice);
  if (svoice->id == F5_INVALID_U32) {
    return;
  }
  if (svoice->parent != INVALID_HANDLE_U32) {
    synthVoice[svoice->parent & 0xFF].child = svoice->child;
    if (svoice->child != INVALID_HANDLE_U32) {
      synthVoice[svoice->child & 0xFF].parent = svoice->parent;
    }
  } else if (svoice->child != INVALID_HANDLE_U32) {
    (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->root = svoice->child;
    synthVoice[svoice->child & 0xFF].parent = INVALID_HANDLE_U32;
    synthVoice[svoice->child & 0xFF].vidList = (u32)F5_PTR(VID_LIST, svoice->vidList);
  } else {
    VID_LIST *vl;
    if (F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->prev) != NULL) {
      F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->prev)->next = F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next);
    } else {
      vidRoot = (u32)F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next);
    }
    if (F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next) != NULL) {
      F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next)->prev = F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->prev);
    }
    vl = F5_PTR(VID_LIST, svoice->vidList);
    vl->next =vidFree;
    if (vidFree != 0) {
      ((VID_LIST *)vidFree)->prev = (u32)(vl);
    }
    {
      VID_LIST *vl2 = F5_PTR(VID_LIST, svoice->vidList);
      vl2->prev = (u32)(NULL);
      vidFree = (u32)vl2;
    }
  }
}


/* --- member 1: vidMakeNew --- */
/* musyx: synthvoice.c (vidMakeNew, inl_prev:vidMakeNew, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


static __inline__ VID_LIST *get_vidlist(u32 vid);
static __inline__ u32 get_newvid();
static __inline__ void vidRemove(F5_PTR_CELL(VID_LIST) *vidList);
static __inline__ VID_LIST *get_vidlist(u32 vid) {
  VID_LIST *vl = (VID_LIST *)vidRoot;
  while (vl != NULL) {
    if (vl->vid == vid) {
      return vl;
    }
    if (vl->vid > vid) {
      break;
    }
    vl = F5_PTR(struct VID_LIST, vl->next);
  }
  return NULL;
}
static __inline__ u32 get_newvid(void) {
  u32 vid;
  do {
    vid = vidCurrentId++;
  } while (vid == INVALID_HANDLE_U32);
  return vid;
}
static __inline__ void vidRemove(F5_PTR_CELL(VID_LIST) *vidList) {
  if (F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->prev) != NULL) {
    F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->prev)->next = F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->next);
  } else {
    vidRoot = (u32)F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->next);
  }
  if (F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->next) != NULL) {
    F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->next)->prev = F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->prev);
  }
  (F5_PTR_LOAD(vidList, VID_LIST))->next =vidFree;
  if (vidFree != 0) {
    ((VID_LIST *)vidFree)->prev = (u32)(F5_PTR_LOAD(vidList, VID_LIST));
  }
  (F5_PTR_LOAD(vidList, VID_LIST))->prev = (u32)(NULL);
  vidFree = (u32)*vidList;
  F5_PTR_STORE(vidList, VID_LIST, NULL);
}
u32 vidMakeNew(SYNTH_VOICE *svoice) {
  u32 vid;
  VID_LIST *nvl;
  VID_LIST *lvl;
  VID_LIST *vl;
  vid = get_newvid();
  lvl = NULL;
  nvl = (VID_LIST *)vidRoot;
  while (nvl != NULL && nvl->vid <= vid) {
    if (nvl->vid == vid) {
      vid = get_newvid();
    }
    lvl = nvl;
    nvl = F5_PTR(struct VID_LIST, nvl->next);
  }
  if ((vl = (VID_LIST *)vidFree) == 0) {
    return INVALID_HANDLE_U32;
  }
  if ((vidFree = ((VID_LIST *)vidFree)->next) != 0) {
    ((VID_LIST *)vidFree)->prev = (u32)(NULL);
  }
  if (lvl == NULL) {
    vidRoot = (u32)(vl);
  } else {
    lvl->next = (u32)(vl);
  }
  vl->prev = (u32)(lvl);
  vl->next = (u32)(nvl);
  if (nvl != NULL) {
    nvl->prev = (u32)(vl);
  }
  vl->vid = vid;
  vl->root = svoice->id;
  F5_PTR_STORE(&svoice->vidList, void, vl);
  return vid;
}


/* --- member 2: voiceRemovePriority --- */
/* musyx: synthvoice.c (voiceRemovePriority, iso:voiceRemovePriority, n64_150) */


#pragma pack(push, 4)


#pragma pack(pop)


void voiceRemovePriority(SYNTH_VOICE *svoice) {
  SYNTH_VOICELIST *vps;
  SYNTH_ROOTLIST *rps;
  vps = &voicePrioSortVoices[svoice->id & 0xFF];
  if (vps->user != 1) {
    return;
  }
  if (vps->prev != 0xFF) {
    voicePrioSortVoices[vps->prev].next = vps->next;
  } else {
    voicePrioSortVoicesRoot[svoice->prio] = vps->next;
  }
  if (vps->next != 0xFF) {
    voicePrioSortVoices[vps->next].prev = vps->prev;
  } else if (vps->prev == 0xFF) {
    rps = &voicePrioSortRootList[svoice->prio];
    if (rps->prev != INVALID_IDX_U16) {
      voicePrioSortRootList[rps->prev].next = rps->next;
    } else {
      voicePrioSortRootListRoot = rps->next;
    }
    if (rps->next != INVALID_IDX_U16) {
      voicePrioSortRootList[rps->next].prev = rps->prev;
    }
  }
  vps->user = 0;
}


/* --- member 3: voiceSetPriority --- */
/* musyx: synthvoice.c (voiceSetPriority, iso:voiceSetPriority, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio) {
  u16 li = 0;
  SYNTH_VOICELIST *vps;
  u16 i;
  u32 v;
  v = svoice->id & 0xFF;
  vps = &voicePrioSortVoices[v];
  if (vps->user == 1) {
    if (svoice->prio == prio) {
      return;
    }
    voiceRemovePriority(svoice);
  }
  vps->user = 1;
  vps->prev = 0xff;
  if ((vps->next = voicePrioSortVoicesRoot[prio]) != 0xFF) {
    voicePrioSortVoices[voicePrioSortVoicesRoot[prio]].prev = v;
  } else if (voicePrioSortRootListRoot != INVALID_IDX_U16) {
    if (prio >= voicePrioSortRootListRoot) {
      for (i = voicePrioSortRootListRoot; i != INVALID_IDX_U16 && i <= prio; i = voicePrioSortRootList[i].next) {
        li = i;
      }
      voicePrioSortRootList[li].next = (u16)prio;
      voicePrioSortRootList[prio].prev = li;
      voicePrioSortRootList[prio].next = i;
      if (i != INVALID_IDX_U16) {
        voicePrioSortRootList[i].prev = prio;
      }
    } else {
      voicePrioSortRootList[prio].next = voicePrioSortRootListRoot;
      voicePrioSortRootList[prio].prev = INVALID_IDX_U16;
      voicePrioSortRootList[voicePrioSortRootListRoot].prev = prio;
      voicePrioSortRootListRoot = prio;
    }
  } else {
    voicePrioSortRootList[prio].next = INVALID_IDX_U16;
    voicePrioSortRootList[prio].prev = INVALID_IDX_U16;
    voicePrioSortRootListRoot = prio;
  }
  voicePrioSortVoicesRoot[prio] = v;
  svoice->prio = prio;
}


/* --- member 4: voiceAllocate --- */
/* musyx: synthvoice.c (voiceAllocate) */


u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag) {
    s32 i;
    s32 num;
    s32 voice;
    u16 p;
    u8 type_alloc;
    SYNTH_VOICELIST *sfv;

    if (!synthIdleWaitActive) {
        if (fxFlag) {
            type_alloc = (voiceMusicRunning >= msx_synthInfo_maxSFX && msx_synthInfo_voiceNum > msx_synthInfo_maxSFX);
            if (msx_synthInfo_maxSFX <= maxVoices) {
                goto _skip_alloc;
            }
            goto _do_alloc;
        } else {
            type_alloc = (voiceFxRunning >= msx_synthInfo_maxMusic && msx_synthInfo_voiceNum > msx_synthInfo_maxMusic);
            if (msx_synthInfo_maxMusic <= maxVoices) {
                goto _skip_alloc;
            }
        _do_alloc:;
        }

        num = 0;
        voice = -1;
        p = voicePrioSortRootListRoot;
        while (p != INVALID_IDX_U16 && priority >= p && voice == -1) {
            for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                if (synthVoice[i].block)
                    continue;
                if (synthVoice[i].allocId != allocId)
                    continue;
                ++num;
                if (!type_alloc || synthVoice[i].fxFlag == fxFlag) {
                    if (synthVoice[i].cFlags & 2)
                        continue;
                    if (voice != -1) {
                        if (synthVoice[i].age < synthVoice[voice].age)
                            voice = i;
                    } else {
                        voice = i;
                    }
                }
            }
            p = voicePrioSortRootList[p].next;
        }

        if (num < maxVoices) {
            while (p != INVALID_IDX_U16 && num < maxVoices) {
                i = voicePrioSortVoicesRoot[p];
                while (i != 0xFF) {
                    if (!synthVoice[i].block) {
                        if (synthVoice[i].allocId == allocId) {
                            num++;
                        }
                    }
                    i = voicePrioSortVoices[i].next;
                }
                p = voicePrioSortRootList[p].next;
            }
            if (num < maxVoices) {
            _skip_alloc:
                voice = -1;
                if (voiceListRoot != 0xFF && type_alloc == 0) {
                    voice = voiceListRoot;
                    goto _update;
                }
                if (priority < voicePrioSortRootListRoot) {
                    return -1;
                }
                p = voicePrioSortRootListRoot;
                while (p != INVALID_IDX_U16 && priority >= p && voice == -1) {
                    for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                        if (synthVoice[i].block != 0)
                            continue;
                        if (!type_alloc || synthVoice[i].fxFlag == fxFlag) {
                            if (synthVoice[i].cFlags & 2)
                                continue;
                            if (voice != -1) {
                                if (synthVoice[voice].age > synthVoice[i].age)
                                    voice = i;
                            } else {
                                voice = i;
                            }
                        }
                    }
                    p = voicePrioSortRootList[p].next;
                }
                if (voice == -1) {
                    return INVALID_HANDLE_U32;
                }
            _update:
                if (synthVoice[voice].prio > priority) {
                    goto _fail;
                }
            }
        }
        if (voice == -1) {
            goto _fail;
        }
        if (voiceList[voice].user == 1) {
            sfv = &voiceList[voice];
            i = sfv->prev;
            if (i != 0xFF) {
                voiceList[i].next = sfv->next;
            } else {
                voiceListRoot = sfv->next;
            }
            i = sfv->next;
            if (i != 0xFF) {
                voiceList[i].prev = sfv->prev;
            }
            if (voice == voiceListInsert) {
                voiceListInsert = sfv->prev;
            }
            sfv->user = 0;
        } else if (synthVoice[voice].fxFlag) {
            voiceMusicRunning--;
        } else {
            voiceFxRunning--;
        }
        if (fxFlag != 0) {
            ++voiceMusicRunning;
        } else {
            ++voiceFxRunning;
        }
        return voice;
    }
_fail:
    return -1;
}

/* --- member 5: voiceFree --- */
/* musyx: synthvoice.c (voiceFree) */


void voiceFree(u8 *svoice) {
    u8 idx;
    SYNTH_VOICELIST *slot;
    voiceRemovePriority(svoice);
#ifdef PC_PORT
    /* [pcfix] Original N64 code reads the slot index as raw byte +0x27 (BE: id&0xFF,
     * vidMakeNew encodes slot in id low byte). On LE host that byte is
     * id's MSB (always 2), so read the field by name. */
    idx = (u8)(((SYNTH_VOICE *)svoice)->id & 0xFF);
#else
    idx = svoice[0x27];
#endif
    svoice[0x33] = 0;
    slot = &voiceList[idx];
    *(s32 *)svoice = 0;
    if (slot->user == 0) {
        slot->user = 1;
        if (voiceListRoot != 0xFF) {
            slot->next = 0xFF;
            slot->prev = voiceListInsert;
            voiceList[voiceListInsert].next = idx;
        } else {
            slot->next = voiceListRoot;
            slot->prev = voiceListRoot;
            voiceListRoot = idx;
        }
        voiceListInsert = idx;
        if (((SYNTH_VOICE *)svoice)->fxFlag != 0) {
            voiceMusicRunning--;
        } else {
            voiceFxRunning--;
        }
    }
    ((SYNTH_VOICE *)svoice)->id = (u32)-1;
}

/* --- member 6: synthInitAllocationAids --- */
/* musyx: synthvoice.c (synthInitAllocationAids, inl_prev:synthInitAllocationAids, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


static __inline__ void _voiceInitFreeList_n64(void);
static __inline__ void _voiceInitPrioSort_n64(void);
static __inline__ void _voiceInitFreeList_n64(void) {
  u32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    voiceList[i].prev = i - 1;
    voiceList[i].next = i + 1;
    voiceList[i].user = 1;
  }
  voiceListRoot = 0;
  voiceList[0].prev = 0xff;
  voiceList[msx_synthInfo_voiceNum - 1].next = 0xff;
  voiceListInsert = msx_synthInfo_voiceNum - 1;
}
static __inline__ void _voiceInitPrioSort_n64(void) {
  u32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    voicePrioSortVoices[i].user = 0;
  }
  for (i = 0; i < 256; ++i) {
    voicePrioSortVoicesRoot[i] = 0xff;
  }
  voicePrioSortRootListRoot = INVALID_IDX_U16;
}
void synthInitAllocationAids(void) {
  _voiceInitFreeList_n64();
  _voiceInitPrioSort_n64();
  voiceMusicRunning = 0;
  voiceFxRunning = 0;
}


/* --- member 7: voiceBlock --- */
/* musyx: synthvoice.c (voiceBlock, iso:voiceBlock, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


u32 voiceBlock(u8 prio) {
  u32 voice;
  if ((voice = voiceAllocate(prio, 0xFF, 0xFFFF, 1)) != INVALID_HANDLE_U32) {
    synthVoice[voice].block = 1;
    synthVoice[voice].fxFlag = 1;
    vidRemoveVoiceReferences(&synthVoice[voice]);
    synthVoice[voice].id = voice | 0xFFFFFF00;
    if (hwIsActive(voice)) {
      hwBreak(voice);
    }
synthVoice[voice].addr = (u32)(NULL);
    voiceSetPriority(&synthVoice[voice], prio);
  }
  return voice;
}


/* --- member 8: voiceKillSound --- */
/* musyx: synthvoice.c (voiceKillSound, inl_prev:voiceKillSound, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


static __inline__ VID_LIST *_get_vidlist_n64(u32 vid);
static __inline__ u32 _vidGetInternalId_n64(u32 vid);
static __inline__ void _voiceKill_n64(u32 vi);
static __inline__ VID_LIST *_get_vidlist_n64(u32 vid) {
  VID_LIST *vl = (VID_LIST *)vidRoot;
  while (vl != NULL) {
    if (vl->vid == vid) {
        return vl;
    }
    if (vl->vid > vid) {
        break;
    }
    vl = F5_PTR(struct VID_LIST, vl->next);
  }
  return NULL;
}
static __inline__ u32 _vidGetInternalId_n64(u32 vid) {
  VID_LIST *vl;
  if (vid != INVALID_HANDLE_U32) {
    if ((vl = _get_vidlist_n64(vid)) != NULL) {
        return vl->root;
    }
  }
  return INVALID_HANDLE_U32;
}
static __inline__ void _voiceKill_n64(u32 vi) {
  SYNTH_VOICE *sv = &synthVoice[vi];
  if (F5_PTR(MSTEP, sv->addr) != NULL) {
    vidRemoveVoiceReferences(sv);
    sv->age = 0;
    sv->cFlags &= ~3;
    voiceFree(sv);
  }
  hwOff(vi);
}
s32 voiceKillSound(u32 voiceid) {
  s32 ret = -1;
  u32 next_voiceid;
  u32 i;
  if (cast_walk_enable_latch != 0) {
    for (voiceid = _vidGetInternalId_n64(voiceid); voiceid != INVALID_HANDLE_U32; voiceid = next_voiceid) {
      i = voiceid & 0xff;
      next_voiceid = synthVoice[i].child;
      if (synthVoice[i].id == voiceid) {
        _voiceKill_n64(i);
        ret = 0;
      }
    }
  }
  return ret;
}


/* --- member 9: synthKillAllVoices --- */
/* musyx: synthvoice.c (synthKillAllVoices, iso:synthKillAllVoices, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


void synthKillAllVoices(u8 musiconly) {
  s32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    if (F5_PTR(MSTEP, synthVoice[i].addr) != NULL) {
      if (musiconly != 0 && synthVoice[i].fxFlag != 0) {
          continue;
      }
      vidRemoveVoiceReferences(&synthVoice[i]);
      synthVoice[i].age = 0;
      synthVoice[i].cFlags &= ~3;
      voiceFree(&synthVoice[i]);
      synthVoice[i].addr = (u32)(NULL);
      synthVoice[i].cFlags &= ~3;
    }
    hwOff(i);
  }
}


/* --- member 10: vidInit --- */
/* musyx: synthvoice.c (vidInit, iso:vidInit, n64_150) */


#pragma pack(push, 4)


#pragma pack(pop)


void vidInit(void) {
  int i;
  VID_LIST *lvl;
  vidCurrentId = 0;
  vidRoot = 0;
  vidFree = (u32)vidList;
  lvl = NULL;
  for (i = 0; i < 32; ++i) {
    vidList[i].prev = (u32)(lvl);
    if (lvl != NULL) {
      lvl->next = (u32)(&vidList[i]);
    }
    lvl = &vidList[i];
  }
  lvl->next = (u32)(NULL);
}


/* --- member 11: search_key_slot_scan --- */
/* musyx: synthvoice.c (vidGetInternalId, inl_prev:vidGetInternalId, upstream_150) */


#pragma pack(push, 4)


#pragma pack(pop)


u32 vidGetInternalId(u32 vid) {
  VID_LIST *vl;
  if (vid != INVALID_HANDLE_U32) {
    if ((vl = get_vidlist(vid)) != NULL) {
      return vl->root;
    }
  }
  return INVALID_HANDLE_U32;
}


/* --- member 12: voiceUnblock --- */
/* musyx: synthvoice.c (voiceUnblock, iso:voiceUnblock, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


void voiceUnblock(u32 voice) {
  if (voice == INVALID_HANDLE_U32) {
    return;
  }
  if (hwIsActive(voice)) {
    hwBreak(voice);
  }
  synthVoice[voice].id = voice;
  voiceFree(&synthVoice[voice]);
  synthVoice[voice].block = 0;
}

