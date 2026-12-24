/* MATCHING TIER-1 GROUP TU (26 fns): dataInsertKeymap + dataRemoveKeymap + dataInsertLayer + dataRemoveLayer + dataInsertCurve + dataRemoveCurve + dataInsertSDir + dataRemoveSDir + dataInsertMacro + dataRemoveMacro + dataGetMacro + dataGetSample + dataAddSampleReference + dataRemoveSampleReference + dataInsertFX + dataRemoveFX + guarded_stub_lookup + dataGetKeymap + dataGetLayer + dataGetFX + dataInit + maccmp + smpcmp + curvecmp + layercmp + fxcmp
   union 0x4002a810..0x4002bc54 (5188 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "types.h"

/* --- member 0 (head): dataInsertKeymap --- */


extern void hwDisableIrq();
extern void hwEnableIrq();
extern s32 msx_dataKeymapNum;
extern DATA_TAB synth_keymap_data_table[1024];

extern DATA_TAB dataKeymapTab[256];
extern LAYER_TAB dataLayerTab[256];
extern s32 dataLayerNum;
extern DATA_TAB dataCurveTab[2048];
extern s32 dataCurveNum;
extern SDIR_TAB dataSmpSDirs[128];
extern s32 dataSmpSDirNum;
extern MAC_MAINTAB dataMacMainTab[512];
extern MAC_SUBTAB dataMacSubTabmem[2048];
extern s32 dataMacTotal;
extern void* sndBSearch(void* key, void* base, s32 num, s32 len, SND_COMPARE cmp);
extern s32 maccmp();
extern s32 msx_st_dataGetMacro_base;
extern s32 msx_st_dataGetMacro_main;
extern MAC_SUBTAB msx_st_dataGetMacro_key;
extern u32 msx_st_dataGetMacro_result;
extern s32 smpcmp();
extern SDIR_DATA msx_st_dataGetSample_key;
extern u32 msx_st_dataGetSample_result;
extern F5Ptr32 msx_st_dataGetSample_sheader;
extern FX_GROUP dataFXGroups[128];
extern s32 dataFXGroupNum;
extern s32 curvecmp();
extern DATA_TAB msx_st_dataGetCurve_key;
extern u32 msx_st_dataGetCurve_result;
extern DATA_TAB msx_st_dataGetKeymap_key;
extern u32 msx_st_dataGetKeymap_result;
extern s32 layercmp();
extern LAYER_TAB msx_st_dataGetLayer_key;
extern u32 msx_st_dataGetLayer_result;
extern int fxcmp();
extern FX_TAB msx_st_dataGetFX_key;

bool dataInsertKeymap(u16 cid, void *keymapdata) {
    long i;
    long j;
    hwDisableIrq();

    for (i = 0; i < msx_dataKeymapNum && synth_keymap_data_table[i].id < cid; ++i)
        ;

    if (i < msx_dataKeymapNum) {
        if (synth_keymap_data_table[i].id != cid) {
            if (msx_dataKeymapNum < 1024) {
                for (j = msx_dataKeymapNum - 1; j >= i; --j) {
                    synth_keymap_data_table[j + 1] = synth_keymap_data_table[j];
                }
                ++msx_dataKeymapNum;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            synth_keymap_data_table[i].refCount++;
            hwEnableIrq();
            return 0;
        }
    } else if (msx_dataKeymapNum < 1024) {
        ++msx_dataKeymapNum;
    } else {
        hwEnableIrq();
        return 0;
    }

    synth_keymap_data_table[i].id = cid;
    synth_keymap_data_table[i].data = (u32)(keymapdata);
    synth_keymap_data_table[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

/* --- member 1: dataRemoveKeymap --- */
/* musyx: synthdata.c (dataRemoveKeymap, iso:dataRemoveKeymap, n64_150) */


bool dataRemoveKeymap(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < msx_dataKeymapNum && dataKeymapTab[i].id != sid; ++i)
    ;
  if (i != msx_dataKeymapNum && --dataKeymapTab[i].refCount == 0) {
    for (j = i + 1; j < msx_dataKeymapNum; j++) {
      dataKeymapTab[j - 1] = dataKeymapTab[j];
    }
    --msx_dataKeymapNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}


/* --- member 2: dataInsertLayer --- */
/* musyx: synthdata.c (dataInsertLayer, iso:dataInsertLayer, n64_150_commuted) */


bool dataInsertLayer(u16 cid, void *layerdata, u16 size) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataLayerNum && dataLayerTab[i].id < cid; ++i)
    ;
  if (i < dataLayerNum) {
    if (dataLayerTab[i].id != cid) {
      if (dataLayerNum < 64) {
        for (j = dataLayerNum - 1; j >= i; --j)
          dataLayerTab[j + 1] = dataLayerTab[j];
        ++dataLayerNum;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      dataLayerTab[i].refCount++;
      hwEnableIrq();
      return 0;
    }
  } else if (dataLayerNum < 64) {
    ++dataLayerNum;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataLayerTab[i].id = cid;
  dataLayerTab[i].data = (u32)(layerdata);
  dataLayerTab[i].num = size;
  dataLayerTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}


/* --- member 3: dataRemoveLayer --- */
/* musyx: synthdata.c (dataRemoveLayer, iso:dataRemoveLayer, n64_150) */


bool dataRemoveLayer(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataLayerNum && dataLayerTab[i].id != sid; ++i)
    ;
  if (i != dataLayerNum && --dataLayerTab[i].refCount == 0) {
    for (j = i + 1; j < dataLayerNum; j++) {
      dataLayerTab[j - 1] = dataLayerTab[j];
    }
    --dataLayerNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}


/* --- member 4: dataInsertCurve --- */
/* musyx: synthdata.c (dataInsertCurve, iso:dataInsertCurve, n64_150_commuted) */


bool dataInsertCurve(u16 cid, void *curvedata
) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataCurveNum && dataCurveTab[i].id < cid; ++i)
    ;
  if (i < dataCurveNum) {
    if (dataCurveTab[i].id != cid) {
      if (dataCurveNum < 1024) {
        for (j = dataCurveNum - 1; j >= i; --j)
          dataCurveTab[j + 1] = dataCurveTab[j];
        ++dataCurveNum;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      hwEnableIrq();
      dataCurveTab[i].refCount++;
      return 0;
    }
  } else if (dataCurveNum < 1024) {
    ++dataCurveNum;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataCurveTab[i].id = cid;
  dataCurveTab[i].data = (u32)(curvedata);
  dataCurveTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}


/* --- member 5: dataRemoveCurve --- */
/* musyx: synthdata.c (dataRemoveCurve) */
/* musyx: synthdata.c (dataRemoveKeymap, iso:dataRemoveKeymap, n64_150) */


bool dataRemoveCurve(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataCurveNum && dataCurveTab[i].id != sid; ++i)
    ;
  if (i != dataCurveNum && --dataCurveTab[i].refCount == 0) {
    for (j = i + 1; j < dataCurveNum; j++) {
      dataCurveTab[j - 1] = dataCurveTab[j];
    }
    --dataCurveNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}


/* --- member 6: dataInsertSDir --- */
/* musyx: synthdata.c (dataInsertSDir, iso:dataInsertSDir, n64_ijim) */


bool dataInsertSDir(SDIR_DATA *sdir, void *smp_data) {
  s32 i;
  SDIR_DATA *s;
  u16 n;
  u16 j;
  u16 k;
  for (i = 0; i < dataSmpSDirNum && dataSmpSDirs[i].data != sdir; ++i)
    ;
  if (i == dataSmpSDirNum) {
    if (dataSmpSDirNum < 8) {
      for (n = 0, s = sdir; s->id != INVALID_IDX_U16; ++n, s++)
        ;
hwDisableIrq();
      dataSmpSDirs[dataSmpSDirNum].data = (u32)(sdir);
      dataSmpSDirs[dataSmpSDirNum].numSmp = n;
      dataSmpSDirs[dataSmpSDirNum].base = (u32)(smp_data);
      for (j = 0, s = sdir; j < n; ++j, ++s) {
        s->ref_cnt = 0;
      }
      ++dataSmpSDirNum;
      hwEnableIrq();
      return 1;
    } else {
      return 0;
    }
  }
  return 1;
}


/* --- member 7: dataRemoveSDir --- */
/* musyx: synthdata.c (dataRemoveSDir, iso:dataRemoveSDir, n64_ijim) */


bool dataRemoveSDir(struct SDIR_DATA *sdir) {
  long j;
  long index;
  for (index = 0; index < dataSmpSDirNum && dataSmpSDirs[index].data != sdir; ++index) {
  }
  if (index != dataSmpSDirNum) {
    hwDisableIrq();
    for (j = index + 1; j < dataSmpSDirNum; ++j) {
      dataSmpSDirs[j - 1] = dataSmpSDirs[j];
    }
    --dataSmpSDirNum;
    hwEnableIrq();
    return 1;
  }
  return 0;
}


/* --- member 8: dataInsertMacro --- */
/* musyx: synthdata.c (dataInsertMacro, iso:dataInsertMacro, n64_150_commuted) */


bool dataInsertMacro(u16 mid, void *macroaddr) {
  long main;
  long pos;
  long base;
  long i;
  hwDisableIrq();
  main = mid >> 6;
  if (dataMacMainTab[main].num == 0) {
    pos = base = dataMacMainTab[main].subTabIndex = dataMacTotal;
  } else {
    base = dataMacMainTab[main].subTabIndex;
    for (i = 0; i < dataMacMainTab[main].num && dataMacSubTabmem[base + i].id < mid; ++i) {
    }
    if (i < dataMacMainTab[main].num) {
      pos = base + i;
      if (dataMacSubTabmem[pos].id == mid) {
        dataMacSubTabmem[pos].refCount++;
        hwEnableIrq();
        return 0;
      }
    } else {
      pos = base + i;
    }
  }
  if (((1 << 16) | (5 << 8) | (0)) <= ((2 << 16) | (0 << 8) | (1)) ? (dataMacTotal < 1024) : 1) {
    for (i = 0; i < 512; ++i) {
      if (dataMacMainTab[i].subTabIndex > base) {
        dataMacMainTab[i].subTabIndex++;
      }
    }
    i = dataMacTotal - 1;
    for (; i >= pos; --i) {
      dataMacSubTabmem[i + 1] = dataMacSubTabmem[i];
    }
    dataMacSubTabmem[pos].id = mid;
    dataMacSubTabmem[pos].data = (u32)(macroaddr);
    dataMacSubTabmem[pos].refCount = 1;
    dataMacMainTab[main].num++;
    dataMacTotal++;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}


/* --- member 9: dataRemoveMacro --- */
/* musyx: synthdata.c (dataRemoveMacro, iso:dataRemoveMacro, n64_150_commuted) */


bool dataRemoveMacro(u16 mid) {
  s32 main;
  s32 base;
  s32 i;
  hwDisableIrq();
  main = mid >> 6;
  if (dataMacMainTab[main].num != 0) {
    base = dataMacMainTab[main].subTabIndex;
    for (i = 0; i < dataMacMainTab[main].num && dataMacSubTabmem[base + i].id != mid; ++i) {
    }
    if (i < dataMacMainTab[main].num) {
      if (--dataMacSubTabmem[base + i].refCount == 0) {
        for (i = base + i + 1; i < dataMacTotal; ++i) {
          dataMacSubTabmem[i - 1] = dataMacSubTabmem[i];
        }
        for (i = 0; i < 512; ++i) {
          if (dataMacMainTab[i].subTabIndex > base) {
            --dataMacMainTab[i].subTabIndex;
          }
        }
        --dataMacMainTab[main].num;
        --dataMacTotal;
      }
    }
  }
  hwEnableIrq();
  return 0;
}


/* --- member 10: dataGetMacro --- */
/* musyx: synthdata.c (dataGetMacro, iso:dataGetMacro, upstream_150) */


MSTEP *dataGetMacro(u16 mid) {


  msx_st_dataGetMacro_main = mid >> 6;
  if (dataMacMainTab[msx_st_dataGetMacro_main].num != 0) {
    msx_st_dataGetMacro_base = dataMacMainTab[msx_st_dataGetMacro_main].subTabIndex;
    msx_st_dataGetMacro_key.id = mid;
    if ((msx_st_dataGetMacro_result = (u32)(MAC_SUBTAB *)sndBSearch(&msx_st_dataGetMacro_key, &dataMacSubTabmem[msx_st_dataGetMacro_base], dataMacMainTab[msx_st_dataGetMacro_main].num,
                                           sizeof(MAC_SUBTAB), maccmp)) != 0) {
      return (MSTEP *)F5_PTR(void, ((MAC_SUBTAB *)msx_st_dataGetMacro_result)->data);
    }
  }
  return NULL;
}


/* --- member 11: dataGetSample --- */
/* musyx: synthdata.c (dataGetSample, iso:dataGetSample, n64_ijim) */


s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp) {


  long i;
  msx_st_dataGetSample_key.id = sid;
  for (i = 0; i < dataSmpSDirNum; ++i) {
    if ((msx_st_dataGetSample_result = (u32)(SDIR_DATA *)sndBSearch(&msx_st_dataGetSample_key, F5_PTR(SDIR_DATA, dataSmpSDirs[i].data), dataSmpSDirs[i].numSmp,
                                          sizeof(SDIR_DATA), smpcmp)) != 0) {
      msx_st_dataGetSample_sheader = (F5Ptr32)(u32)&((SDIR_DATA *)msx_st_dataGetSample_result)->header;
      newsmp->info = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->info;
      *(F5Ptr32B *)&newsmp->addr = (*(F5Ptr32B *)&((SDIR_DATA *)msx_st_dataGetSample_result)->addr);
      newsmp->offset = 0;
      newsmp->loop = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->loopOffset;
      newsmp->length = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->length & 0xffffff;
      newsmp->loopLength = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->loopLength;
      newsmp->compType = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->length >> 24;
      return 0;
    }
  }
  return -1;
}


/* --- member 12: dataAddSampleReference --- */
/* musyx: synthdata.c (dataAddSampleReference, iso:dataAddSampleReference, n64_ijim) */


bool dataAddSampleReference(u16 sid, SDIR_DATA *sdir) {
  u32 i;
  SDIR_DATA *s;
  for (i = 0; i < dataSmpSDirNum; ++i) {
    if (F5_PTR(SDIR_DATA, dataSmpSDirs[i].data) == sdir) {
      break;
    }
  }
  for (s = sdir; s->id != INVALID_IDX_U16; ++s) {
    if (s->id == sid) {
      if (s->ref_cnt == 0) {
        s->addr = (u32)((void *)((size_t)s->offset + (size_t)F5_PTR(void, dataSmpSDirs[i].base)));
      }
      ++s->ref_cnt;
      break;
    }
  }
  return 1;
}


/* --- member 13: dataRemoveSampleReference --- */
/* musyx: synthdata.c (dataRemoveSampleReference, iso:dataRemoveSampleReference, n64_ijim) */


bool dataRemoveSampleReference(u16 sid
) {
  u32 i;
  u8 found;
  u8 any_ref;
  SDIR_DATA *sdir;
  found = 0;
  for (i = 0; i < dataSmpSDirNum; ++i) {
    any_ref = 0;
    for (sdir = F5_PTR(SDIR_DATA, dataSmpSDirs[i].data); sdir->id != INVALID_IDX_U16; ++sdir) {
      if (sdir->id == sid) {
        --sdir->ref_cnt;
        found = 1;
      }
      if (sdir->ref_cnt != 0) {
        any_ref = 1;
      }
    }
    if (found) {
      if (!any_ref) {
        dataRemoveSDir(F5_PTR(SDIR_DATA, dataSmpSDirs[i].data));
      }
      return 1;
    }
  }
  return 0;
}


/* --- member 14: dataInsertFX --- */
/* musyx: synthdata.c (dataInsertFX, iso:dataInsertFX, n64_150_commuted) */


bool dataInsertFX(u16 gid, struct FX_TAB *fx, u16 fxNum) {
  long i;
  for (i = 0; i < dataFXGroupNum && dataFXGroups[i].gid != gid; ++i) {
  }
  if (i == dataFXGroupNum) {
    if (dataFXGroupNum < 4) {
      hwDisableIrq();
      dataFXGroups[dataFXGroupNum].gid = gid;
      dataFXGroups[dataFXGroupNum].fxNum = fxNum;
      dataFXGroups[dataFXGroupNum].fxTab = (u32)(fx);
      for (i = 0; i < fxNum; ++i, fx++) {
        fx->vGroup = 31;
      }
      dataFXGroupNum++;
      hwEnableIrq();
      return 1;
    }
  }
  return 0;
}


/* --- member 15: dataRemoveFX --- */
/* musyx: synthdata.c (dataRemoveFX, iso:dataRemoveFX, n64_150_commuted) */


bool dataRemoveFX(u16 gid) {
  long i;
  long j;
  for (i = 0; i < dataFXGroupNum && dataFXGroups[i].gid != gid; ++i) {
  }
  if (i != dataFXGroupNum) {
      hwDisableIrq();
      for (j = i + 1; j < dataFXGroupNum; j++) {
        dataFXGroups[j - 1] = dataFXGroups[j];
      }
      --dataFXGroupNum;
      hwEnableIrq();
    return 1;
  }
  return 0;
}


/* --- member 16: guarded_stub_lookup --- */
/* musyx: synthdata.c (dataGetCurve, iso:dataGetCurve, n64_150) */


void *dataGetCurve(u16 cid) {


  msx_st_dataGetCurve_key.id = cid;
  if ((msx_st_dataGetCurve_result =
           (u32)(DATA_TAB *)sndBSearch(&msx_st_dataGetCurve_key, dataCurveTab, dataCurveNum, sizeof(DATA_TAB), curvecmp))) {
    return F5_PTR(void, ((DATA_TAB *)msx_st_dataGetCurve_result)->data);
  }
  return NULL;
}


/* --- member 17: dataGetKeymap --- */
/* musyx: synthdata.c (dataGetKeymap) */
/* musyx: synthdata.c (dataGetCurve, iso:dataGetCurve, n64_150) */


void *dataGetKeymap(u16 cid) {


  msx_st_dataGetKeymap_key.id = cid;
  if ((msx_st_dataGetKeymap_result =
           (u32)(DATA_TAB *)sndBSearch(&msx_st_dataGetKeymap_key, dataKeymapTab, msx_dataKeymapNum, sizeof(DATA_TAB), curvecmp))) {
    return F5_PTR(void, ((DATA_TAB *)msx_st_dataGetKeymap_result)->data);
  }
  return NULL;
}


/* --- member 18: dataGetLayer --- */
/* musyx: synthdata.c (dataGetLayer, iso:dataGetLayer, n64_150) */


void *dataGetLayer(u16 cid, u16 *n) {


  msx_st_dataGetLayer_key.id = cid;
  if ((msx_st_dataGetLayer_result = (u32)(LAYER_TAB *)sndBSearch(&msx_st_dataGetLayer_key, dataLayerTab, dataLayerNum, sizeof(LAYER_TAB),
                                        layercmp))) {
    *n = ((LAYER_TAB *)msx_st_dataGetLayer_result)->num;
    return F5_PTR(void, ((LAYER_TAB *)msx_st_dataGetLayer_result)->data);
  }
  return NULL;
}


/* --- member 19: dataGetFX --- */
/* musyx: synthdata.c (dataGetFX, iso:dataGetFX, n64_150) */


FX_TAB *dataGetFX(u16 fid) {

  FX_TAB *ret;
  long i;
  msx_st_dataGetFX_key.id = fid;
  for (i = 0; i < dataFXGroupNum; ++i) {
    if ((ret = (FX_TAB *)sndBSearch(&msx_st_dataGetFX_key, F5_PTR(FX_TAB, dataFXGroups[i].fxTab), dataFXGroups[i].fxNum,
                                    sizeof(FX_TAB), fxcmp))) {
      return ret;
    }
  }
  return NULL;
}


/* --- member 20: dataInit --- */

void dataInit(void)
{
  u16 *dataClearWalkPtr;
  int wordsToClear;
  dataClearWalkPtr = (u16 *) (((s32 *)dataMacMainTab));
  wordsToClear = 0x1ff;
  dataSmpSDirNum = 0;
  dataCurveNum = 0;
  msx_dataKeymapNum = 0;
  dataLayerNum = 0;
  dataFXGroupNum = 0;
  dataMacTotal = 0;
  do
  {
    *dataClearWalkPtr = 0;
    dataClearWalkPtr[1] = 0;
 do {
     wordsToClear = wordsToClear + (-1);
     dataClearWalkPtr = dataClearWalkPtr + 2;
 } while (0);
  }
  while ((-1) < wordsToClear);
  return;
}

/* --- member 21: maccmp --- */
/* musyx: synthdata.c (maccmp) */

s32 maccmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr) {
    return (((MAC_SUBTAB *)first_cmp_rec_ptr)->id) - (((MAC_SUBTAB *)second_cmp_rec_ptr)->id);
}

/* --- member 22: smpcmp --- */
/* musyx: synthdata.c (smpcmp) */

s32 smpcmp(u16 *first_cmp_entry_ptr, u16 *second_cmp_entry_ptr) {
    return *first_cmp_entry_ptr - *second_cmp_entry_ptr;
}

/* --- member 23: curvecmp --- */
/* musyx: synthdata.c (curvecmp) */

s32 curvecmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr) {
    return (((DATA_TAB *)first_cmp_rec_ptr)->id) - (((DATA_TAB *)second_cmp_rec_ptr)->id);
}

/* --- member 24: layercmp --- */
/* musyx: synthdata.c (layercmp) */

s32 layercmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr) {
    return (((LAYER_TAB *)first_cmp_rec_ptr)->id) - (((LAYER_TAB *)second_cmp_rec_ptr)->id);
}

/* --- member 25: fxcmp --- */
/* musyx: synthdata.c (fxcmp) */

int fxcmp(u16 *first_cmp_entry_ptr,u16 *second_cmp_entry_ptr)

{
  return (u32)*first_cmp_entry_ptr - (u32)*second_cmp_entry_ptr;
}
