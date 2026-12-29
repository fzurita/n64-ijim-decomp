/* MATCHING TIER-1 GROUP TU (6 fns): InsertData + sndPushGroup + sndPopGroup + sndSeqPlayEx + dataInitStack + seqPlaySong
   union 0x40028520..0x400291b4 (3220 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "types.h"

/* --- member 0 (head): InsertData --- */
/* musyx: s_data.c (InsertData, inl_prev:InsertData, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


extern bool dataInsertMacro(u16 mid, void* macroaddr);
extern bool dataRemoveMacro(u16 mid);
extern bool dataInsertCurve(u16 cid, void* curvedata );
extern bool dataRemoveCurve(u16 sid);
extern bool dataAddSampleReference(u16 sid, SDIR_DATA* sdir);
extern bool dataInsertKeymap(u16 cid, void* keymapdata);
extern bool dataRemoveKeymap(u16 sid);
extern bool dataInsertLayer(u16 cid, void* layerdata, u16 size);
extern bool dataRemoveLayer(u16 sid);


extern void dataRemoveSampleReference(u16, SDIR_DATA *);

extern void* hwTransAddr(void* samples);
extern u8 cast_walk_enable_latch;
extern bool dataInsertSDir(SDIR_DATA* sdir, void* smp_data);
extern bool dataInsertFX(u16 gid, FX_TAB* fx, u16 fxNum);
extern GSTACK cast_owner_record_ptr_tbl[8];
extern s16 cast_walk_depth_counter;
extern bool dataRemoveFX(u16 gid);
extern void hwEnableIrq();
extern void hwDisableIrq();
extern u32 seqStartPlay(PAGE *, PAGE *, MIDISETUP *, u32 *, SND_PLAYPARA *, u8);

static __inline__ MEM_DATA *_GetPoolAddr_n64(u16 id, MEM_DATA *m);
static __inline__ MEM_DATA *_GetPoolAddr_n64(u16 id, MEM_DATA *m) {
  while (m->nextOff != INVALID_HANDLE_U32) {
    if (m->id == id) {
        return m;
    }
    m = (MEM_DATA *)&((u8 *)m)[m->nextOff];
  }
  return NULL;
}
void InsertData(u16 id, void *data, u8 dataType, u8 remove) {
  MEM_DATA *m;
  switch (dataType) {
  case SND_DATA_MACRO:
    if (!remove) {
      if ((m = _GetPoolAddr_n64(id, (MEM_DATA *)((u8 *)data + ((POOL_DATA *)data)->macroOff))) != NULL) {
        dataInsertMacro(id, &m->data.cmd);
      }
    } else {
      dataRemoveMacro(id);
    }
    break;
  case SND_DATA_KEYMAP:
    id |= 0x4000;
    if (!remove) {
      if ((m = _GetPoolAddr_n64(id, (MEM_DATA *)((u8 *)data + ((POOL_DATA *)data)->keymapOff))) != NULL) {
        dataInsertKeymap(id, &m->data.map);
      }
    } else {
      dataRemoveKeymap(id);
    }
    break;
  case SND_DATA_LAYER:
    id |= 0x8000;
    if (!remove) {
      if ((m = _GetPoolAddr_n64(id, (MEM_DATA *)((u8 *)data + ((POOL_DATA *)data)->layerOff))) != NULL) {
        dataInsertLayer(id, &m->data.layer.entry, m->data.layer.num);
      }
    } else {
      dataRemoveLayer(id);
    }
    break;
  case SND_DATA_CURVE:
    if (!remove) {
      if ((m = _GetPoolAddr_n64(id, (MEM_DATA *)((u8 *)data + ((POOL_DATA *)data)->curveOff))) != NULL) {
        dataInsertCurve(id, &m->data.tab);
      }
    } else {
      dataRemoveCurve(id);
    }
    break;
  case SND_DATA_SAMPLE:
    if (!remove) {
      dataAddSampleReference(id, (SDIR_DATA *)data);
    } else {
      dataRemoveSampleReference(id, (SDIR_DATA *)data);
    }
    break;
  }
}


/* --- member 1: sndPushGroup --- */
/* musyx: s_data.c (sndPushGroup, inl_prev:sndPushGroup, n64_ijim) */


static __inline__ void _ScanIDList_n64(u16 *ref, void *data, u8 dataType, u8 remove);
static __inline__ void _InsertSamples_n64(u16 *ref, void *samples, void *sdir);
static __inline__ void _ScanIDList_n64(u16 *ref, void *data, u8 dataType, u8 remove) {
  u16 id;
  while (*ref != INVALID_IDX_U16) {
    if (*ref & 0x8000) {
      id = *ref & MASK_14BIT;
      while (id <= ref[1]) {
        InsertData(id, data, dataType, remove);
        ++id;
      }
      ref += 2;
    } else {
      InsertData(*ref++, data, dataType, remove);
    }
  }
}
static __inline__ void _InsertSamples_n64(u16 *ref, void *samples, void *sdir) {
  samples = hwTransAddr(samples);
  if (dataInsertSDir((SDIR_DATA *)sdir, samples)) {
    _ScanIDList_n64(ref, sdir, 1, 0);
  }
}
bool sndPushGroup(void *prj_data, u16 gid, void *samples, void *sdir, void *pool) {
  GROUP_DATA *g;
  if (cast_walk_enable_latch && cast_walk_depth_counter < 8) {
    g = (GROUP_DATA *)prj_data;
    while (g->nextOff != INVALID_HANDLE_U32) {
      if (g->id == gid) {
        F5_PTR_STORE(&cast_owner_record_ptr_tbl[cast_walk_depth_counter].gAddr, void, g);
        F5_PTR_STORE(&cast_owner_record_ptr_tbl[cast_walk_depth_counter].prjAddr, void, prj_data);
        _ScanIDList_n64((u16 *)((u8 *)prj_data + g->macroOff), pool, 0, 0);
        _InsertSamples_n64((u16 *)((u8 *)prj_data + g->sampleOff), samples, sdir);
        _ScanIDList_n64((u16 *)((u8 *)prj_data + g->curveOff), pool, 4, 0);
        _ScanIDList_n64((u16 *)((u8 *)prj_data + g->keymapOff), pool, 2, 0);
        _ScanIDList_n64((u16 *)((u8 *)prj_data + g->layerOff), pool, 3, 0);
        if (g->type == 1) {
          FX_DATA *fd = (FX_DATA *)((u8 *)prj_data + g->data.fx.tableOff);
          dataInsertFX(gid, fd->fx, fd->num);
        }
        ++cast_walk_depth_counter;
        return 1;
      }
      g = (GROUP_DATA *)((u8 *)prj_data + g->nextOff);
    }
  }
  return 0;
}


/* --- member 2: sndPopGroup --- */
/* musyx: s_data.c (sndPopGroup, inl_prev:sndPopGroup, n64_ijim) */


static __inline__ void _ScanIDList_n64_g2(u16 *ref, void *data, u8 dataType, u8 remove);
static __inline__ void _ScanIDListReverse_n64(u16 *refBase, void *data, u8 dataType, u8 remove);
static __inline__ void _ScanIDList_n64_g2(u16 *ref, void *data, u8 dataType, u8 remove) {
  u16 id;
  while (*ref != INVALID_IDX_U16) {
    if (*ref & 0x8000) {
      id = *ref & MASK_14BIT;
      while (id <= ref[1]) {
        InsertData(id, data, dataType, remove);
        ++id;
      }
      ref += 2;
    } else {
      InsertData(*ref++, data, dataType, remove);
    }
  }
}
static __inline__ void _ScanIDListReverse_n64(u16 *refBase, void *data, u8 dataType, u8 remove) {
  u16 id;
  u16 *ref;
  if (*refBase != INVALID_IDX_U16) {
    ref = refBase;
    while (*ref != INVALID_IDX_U16) {
      ref++;
    }
    ref--;
    while (ref != refBase) {
      if ((ref - refBase) > 1) {
        if ((ref[-1] & 0x8000) != 0) {
          id = *ref;
          while (id >= (ref[-1] & MASK_14BIT)) {
            InsertData(id, data, dataType, remove);
            id--;
          }
          ref -= 2;
        } else {
          InsertData(*ref, data, dataType, remove);
          ref--;
        }
      } else {
        InsertData(*ref, data, dataType, remove);
        ref--;
      }
    }
  }
}
bool sndPopGroup(void) {
  GROUP_DATA *g;
  void *prj;
  if (cast_walk_enable_latch != 0 && cast_walk_depth_counter != 0) {
    g = F5_PTR(GROUP_DATA, cast_owner_record_ptr_tbl[--cast_walk_depth_counter].gAddr);
    prj = F5_PTR(void, cast_owner_record_ptr_tbl[cast_walk_depth_counter].prjAddr);
    _ScanIDList_n64_g2((u16 *)((u8 *)prj + g->macroOff), NULL, 0, 1);
    _ScanIDListReverse_n64((u16 *)((u8 *)prj + g->sampleOff), NULL, 1, 1);
    _ScanIDList_n64_g2((u16 *)((u8 *)prj + g->curveOff), NULL, 4, 1);
    _ScanIDList_n64_g2((u16 *)((u8 *)prj + g->keymapOff), NULL, 2, 1);
    _ScanIDList_n64_g2((u16 *)((u8 *)prj + g->layerOff), NULL, 3, 1);
    if (g->type == 1) {
      dataRemoveFX(g->id);
    }
    return 1;
  }
  return 0;
}


/* --- member 3: sndSeqPlayEx --- */
/* musyx: s_data.c (sndSeqPlayEx, iso:sndSeqPlayEx, n64_ijim) */


u32 sndSeqPlayEx(u16 sgid, u16 sid, void *arrfile, SND_PLAYPARA *para, u8 studio) {
  int i;
  GROUP_DATA *g;
  PAGE *norm;
  PAGE *drum;
  MIDISETUP *midiSetup;
  u32 seqId;
  void *prj;
  if (cast_walk_enable_latch != 0) {
    for (i = 0; i < cast_walk_depth_counter; ++i) {
      if (F5_PTR(GROUP_DATA, cast_owner_record_ptr_tbl[i].gAddr)->id != sgid) {
          continue;
      }
      if (F5_PTR(GROUP_DATA, cast_owner_record_ptr_tbl[i].gAddr)->type == 0) {
        g = F5_PTR(GROUP_DATA, cast_owner_record_ptr_tbl[i].gAddr);
        prj = F5_PTR(void, cast_owner_record_ptr_tbl[i].prjAddr);
        norm = (PAGE *)&((u8 *)prj)[g->data.song.normpageOff];
        drum = (PAGE *)&((u8 *)prj)[g->data.song.drumpageOff];
        midiSetup = (MIDISETUP *)&((u8 *)prj)[g->data.song.midiSetupOff];
        while (midiSetup->songId != INVALID_IDX_U16) {
          if (midiSetup->songId == sid) {
            hwDisableIrq();
            seqId = seqStartPlay(norm, drum, midiSetup, (u32 *)arrfile, para, studio);
            hwEnableIrq();
            return seqId;
          }
          ++midiSetup;
        }
        return INVALID_HANDLE_U32;
      } else {
        return INVALID_HANDLE_U32;
      }
    }
  }
  return INVALID_HANDLE_U32;
}


/* --- member 4: dataInitStack --- */
void dataInitStack(void) {
    cast_walk_depth_counter = 0;
}

/* --- member 5: seqPlaySong --- */
/* musyx: s_data.c (seqPlaySong, iso:seqPlaySong, n64_ijim) */


u32 seqPlaySong(u16 sgid, u16 sid, void *arrfile, SND_PLAYPARA *para, u8 irq_call, u8 studio) {
  int i;
  GROUP_DATA *g;
  PAGE *norm;
  PAGE *drum;
  MIDISETUP *midiSetup;
  u32 seqId;
  void *prj;
  if (cast_walk_enable_latch != 0) {
    for (i = 0; i < cast_walk_depth_counter; ++i) {
      if (F5_PTR(GROUP_DATA, cast_owner_record_ptr_tbl[i].gAddr)->id != sgid) {
          continue;
      }
      if (F5_PTR(GROUP_DATA, cast_owner_record_ptr_tbl[i].gAddr)->type == 0) {
        g = F5_PTR(GROUP_DATA, cast_owner_record_ptr_tbl[i].gAddr);
        prj = F5_PTR(void, cast_owner_record_ptr_tbl[i].prjAddr);
        norm = (PAGE *)&((u8 *)prj)[g->data.song.normpageOff];
        drum = (PAGE *)&((u8 *)prj)[g->data.song.drumpageOff];
        midiSetup = (MIDISETUP *)&((u8 *)prj)[g->data.song.midiSetupOff];
        while (midiSetup->songId != INVALID_IDX_U16) {
          if (midiSetup->songId == sid) {
            if (irq_call != 0) {
              seqId = seqStartPlay(norm, drum, midiSetup, (u32 *)arrfile, para, studio);
            } else {
              hwDisableIrq();
              seqId = seqStartPlay(norm, drum, midiSetup, (u32 *)arrfile, para, studio);
              hwEnableIrq();
            }
            return seqId;
          }
          ++midiSetup;
        }
        return INVALID_HANDLE_U32;
      } else {
        return INVALID_HANDLE_U32;
      }
    }
  }
  return INVALID_HANDLE_U32;
}

