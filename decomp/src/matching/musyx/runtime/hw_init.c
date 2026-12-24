/* MATCHING TIER-1 GROUP TU (29 fns): hwInitSamplePlayback + hwDisableIrq + hwEnableIrq + hwIRQEnterCritical + hwIRQLeaveCritical + hwInit + hwInitEx + hwExit + hwSetHooks + hwIsActive + hwGlobalActivity + hwRelease + hwSetADSR + hwStart + hwKeyOff + hwSetPitch + hwSetVolume + hwBreak + hwChangeStudio + hwOff + hwDeactivateVoice + hwAddInput + hwRemoveInput + hwGetPos + hwFlushStream + hwCopyStreamVoiceState + hwTransAddr + hwSetActive + hwInitSyncQueue
   union 0x40025150..0x40025b14 (2500 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): hwInitSamplePlayback --- */
/* @rodata_f32 0x3f800000=kHwInitSamplePlayback_DefaultSustain */
/* @rodata_f64 0x41f0000000000000=kRodata_msx_strm_init_sample_two32_f64 */


extern u32 obj_rec_tbl_pp;
extern void hwResetVoice(u16 v, u32 z);
extern void hwAddVoiceToStudio(u8, u8);

extern s32 osRecvMesg();
extern s32 hwIrqLevel;
extern s32 global_crit_section_mutex;
extern s32 osSendMesg();
extern u8 msx_hw_ai_paused;
extern u8 audio_voice_count_is_24_flag;
extern u32 voice_rate_factor_h;
extern SYNTH_INFO_N64 synth_global_info_block;
extern void hwInitSyncQueue();
extern void hwSpawnDaemon(u32 *frq);
extern void hwInitMixerBufs(u32 frq);
extern void hwInitObjTables(u32 numVoices, u32 frq);
extern void hwInitCaches(u32 numVoices, u32 frq, u32 mode);
extern void hwInitStudioRates(u32 frq, u16 *rates);
extern void hwRegisterMixerUpdate(void);
extern void hwSetAiFrequency(u32 *frq);
extern s32 hwFreeSampleCache();
extern s32 hwFreeStreamCache();
extern s32 hwFreeVoiceTable();
extern s32 hwFreeAllStudios();
extern s32 hwFreeMixerBufs();
extern s32 hwYieldWait();
extern s32 hwFreeObjTables();
extern s32 hwFrameDone();
extern u8 sndActive;
extern SAL_HOOKS_N64 msx_hw_hooks;
extern void hwStopVoice(HW_VOICE_N64 *);
extern int hwActivateVoice();
extern void salCalcVolume(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux);
extern s32 hwRemoveVoiceFromStudio(u8);
extern void hwAllocStudioBuf(u8, void *);
extern int hwFreeStudioBuf();
extern int os_writeback_dcache();
extern s32 msx_hw_hooks_transAddr;
extern s32 msgq_sync_init_pair();

void hwInitSamplePlayback(u32 v, u8 studio, SAMPLE_INFO_N64 *smp, u8 set_defadsr) {
  HW_VOICE_INIT_N64 *vp;
  u32 startOff;
  u32 end;
  u32 a;

  hwResetVoice((u16)v, 0);
  if (set_defadsr != 0) {
    ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].atime = 0;
    ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].dtime = 0;
    ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].slevel = 1.0f;
    ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].rtime = 0x14;
  }
  ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].addr = ((u32)smp->addr);
  startOff = smp->offset;
  ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].startOff = startOff;
  ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].pos = (f64)startOff;
  ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].curOff = startOff;
  ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].len = smp->length;
  ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].loopStart = smp->loop;
  ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].loopLen = smp->loopLength;
  ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].type = smp->compType;

  vp = (HW_VOICE_INIT_N64 *)(v * 0x60 + (u32)obj_rec_tbl_pp);
  if (vp->loopLen == 0 || (end = vp->len - (vp->loopStart + vp->loopLen), vp->loopEnd = end, end < 10)) {
    vp->loopEnd = 0;
  }

  a = ((u32)smp->addr) & 0xF0000000;
  if (a == 0xB0000000 || a == 0) {
    ((HW_VOICE_INIT_N64 *)obj_rec_tbl_pp)[v].flags |= 1;
  }

  hwAddVoiceToStudio((u8)v, studio);
}

/* --- member 1: hwDisableIrq --- */
/* musyx: snd_service.c (hwDisableIrq) */


void hwDisableIrq(void) {
    if (hwIrqLevel == 0) {
        osRecvMesg(&global_crit_section_mutex, 0, 1);
    }
    hwIrqLevel += 1;
}

/* --- member 2: hwEnableIrq --- */
/* musyx: snd_service.c (hwEnableIrq) */


void hwEnableIrq(void) {
    s32 irqCountAfterDecWord;

    if (hwIrqLevel > 0) {
        irqCountAfterDecWord = hwIrqLevel - 1;
        hwIrqLevel = irqCountAfterDecWord;
        if (irqCountAfterDecWord == 0) {
            osSendMesg(&global_crit_section_mutex, 0, 0);
        }
    }
}

/* --- member 3: hwIRQEnterCritical --- */

void hwIRQEnterCritical(void) {
    osRecvMesg(&global_crit_section_mutex, 0, 1);
}

/* --- member 4: hwIRQLeaveCritical --- */

void hwIRQLeaveCritical(void) {
    osSendMesg(&global_crit_section_mutex, 0, 0);
}

/* --- member 5: hwInit --- */


static __inline__ void hwInitBody(u32 *frq, u16 numVoices, u16 rate, s8 mode) {
  u16 rates[32];
  u8 i;
  u32 nv;
  nv = numVoices;
  if (nv > 0x20) {
      nv = 0x20;
  }
  for (i = 0; i < voice_rate_factor_h; ++i)
      rates[i] = rate;
  hwInitMixerBufs(*frq);
  hwInitObjTables(nv, *frq);
  hwInitCaches(nv, *frq, mode);
  hwInitStudioRates(*frq, rates);
  hwRegisterMixerUpdate();
  synth_global_info_block.mixFrq = *frq;
  synth_global_info_block.studioNum = 0x10;
  synth_global_info_block.initialized = 1;
}

void hwInit(u32 *frq, u16 numVoices, u16 rate, u32 flags) {
  u32 mode;
  msx_hw_ai_paused = 0;
  hwInitSyncQueue();
  audio_voice_count_is_24_flag = (flags >> 20) & 1;
  hwSpawnDaemon(frq);
  if (flags & 0x10000) {
      mode = 2;
  }
  else if (flags & 0x20000) mode = 3;
  else if (flags & 0x40000) mode = 4;
  else if (flags & 0x80000) mode = 0;
  else {
      mode = 1;
  }
  hwInitBody(frq, numVoices, rate, mode);
}

/* --- member 6: hwInitEx --- */


static __inline__ void hwInitBody_g1(u32 *frq, u16 numVoices, u16 rate, s8 mode) {
  u16 rates[32];
  u8 i;
  u32 nv;
  nv = numVoices;
  if (nv > 0x20) {
      nv = 0x20;
  }
  for (i = 0; i < voice_rate_factor_h; ++i)
      rates[i] = rate;
  hwInitMixerBufs(*frq);
  hwInitObjTables(nv, *frq);
  hwInitCaches(nv, *frq, mode);
  hwInitStudioRates(*frq, rates);
  hwRegisterMixerUpdate();
  synth_global_info_block.mixFrq = *frq;
  synth_global_info_block.studioNum = 0x10;
  synth_global_info_block.initialized = 1;
}
void hwInitEx(u32 *frq, u16 numVoices, u16 rate, u32 flags) {
  u32 mode;
  hwInitSyncQueue();
  hwSetAiFrequency(frq);
  if (flags & 0x10000) {
      mode = 2;
  }
  else if (flags & 0x20000) mode = 3;
  else if (flags & 0x40000) mode = 4;
  else if (flags & 0x80000) mode = 0;
  else {
      mode = 1;
  }
  hwInitBody_g1(frq, numVoices, rate, mode);
}

/* --- member 7: hwExit --- */
/* musyx: seq_api.c (hwExit) */

void hwExit(void)

{
  if (sndActive != 0) {
    hwFrameDone();
    hwYieldWait();
    hwFreeAllStudios();
    hwFreeVoiceTable();
    hwFreeSampleCache();
    hwFreeStreamCache();
    hwFreeMixerBufs();
    hwFreeObjTables();
  }
  return;
}

/* --- member 8: hwSetHooks --- */
/* musyx: seq_api.c (hwSetHooks) */

void hwSetHooks(SAL_HOOKS_N64 *hooksTablePtr) {
    msx_hw_hooks = *hooksTablePtr;
}

/* --- member 9: hwIsActive --- */
/* musyx: seq_api.c (hwIsActive) */

s32 hwIsActive(s32 voiceIndex) {
    return ((HW_VOICE_N64 *)obj_rec_tbl_pp)[voiceIndex].active != 0;
}

/* --- member 10: hwGlobalActivity --- */
/* musyx: seq_api.c (hwGlobalActivity) */


u32 hwGlobalActivity(void)

{
  return 0;
}

/* --- member 11: hwRelease --- */
/* musyx: hardware.c (hwRelease, iso:hwRelease, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


void hwRelease(u32 v, u8 flag) {
  ((HW_VOICE_N64 *)obj_rec_tbl_pp)[v].rtime = 0x14;
  if (flag != 0) {
    hwStopVoice(&((HW_VOICE_N64 *)obj_rec_tbl_pp)[v]);
  }
}


/* --- member 12: hwSetADSR --- */
/* musyx: hardware.c (hwSetADSR, iso:hwSetADSR, n64_ijim) */
/* @rodata_f64 0x3f30000000000000=kHwSetADSR_TimeStepInv4096 */


void hwSetADSR(u32 v, ADSR_N64 *_adsr) {
  ((HW_VOICE_N64 *)obj_rec_tbl_pp)[v].atime = _adsr->atime;
  ((HW_VOICE_N64 *)obj_rec_tbl_pp)[v].dtime = _adsr->dtime;
  ((HW_VOICE_N64 *)obj_rec_tbl_pp)[v].slevel = (f32)_adsr->slevel * 0.000244140625;
  ((HW_VOICE_N64 *)obj_rec_tbl_pp)[v].rtime = _adsr->rtime;
}


/* --- member 13: hwStart --- */


void hwStart(u32 voiceIdx)

{
  hwActivateVoice(voiceIdx & 0xffff);
  return;
}

/* --- member 14: hwKeyOff --- */
/* musyx: hardware.c (hwKeyOff) */

void hwKeyOff(int slot_idx)
{
  ((HW_VOICE_N64 *)obj_rec_tbl_pp)[slot_idx].keyOn = 0;
  return;
}

/* --- member 15: hwSetPitch --- */
/* musyx: hardware.c (hwSetPitch) */

void hwSetPitch(int slot, u16 val)
{
  if (val < 0x2001) {
    ((HW_VOICE_N64 *)obj_rec_tbl_pp)[slot].pitch = val;
    return;
  }
  ((HW_VOICE_N64 *)obj_rec_tbl_pp)[slot].pitch = 0x2000;
  return;
}

/* --- member 16: hwSetVolume --- */


void hwSetVolume
               (int rec_table_index,u32 volFixed,u32 panFixed,
               u32 spanFixed,u32 fxFixed)

{
  u32 voiceRecBase;
  
  voiceRecBase = obj_rec_tbl_pp + rec_table_index * 0x60;
  salCalcVolume
            (voiceRecBase + 0x3e,voiceRecBase + 0x3c,volFixed,panFixed,spanFixed,
             voiceRecBase + 0x40,fxFixed,voiceRecBase + 0x42);
  return;
}

/* --- member 17: hwBreak --- */
/* musyx: hardware.c (hwBreak, iso:hwBreak, n64_ijim) */


void hwBreak(u32 vid) {
  if (((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid].active != 0) {
    ((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid].active = 0;
    ((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid].mask_studio = ((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid].studio;
    hwRemoveVoiceFromStudio((u8)vid);
  }
}


/* --- member 18: hwChangeStudio --- */
/* musyx: hardware.c (hwChangeStudio) */


void hwChangeStudio(u32 voiceIdWord, u8 destStudioByte)
{
  HW_VOICE_N64 *voices;
  HW_VOICE_N64 *voice;
  voices = (HW_VOICE_N64 *)obj_rec_tbl_pp;
  voice = (HW_VOICE_N64 *)(voiceIdWord * sizeof(HW_VOICE_N64) + (u32)voices);
  voice->mask_studio = voice->studio;
  hwRemoveVoiceFromStudio(voiceIdWord & 0xff);
  hwAddVoiceToStudio(voiceIdWord & 0xff, destStudioByte);
  return;
}

/* --- member 19: hwOff --- */
/* musyx: hardware.c (hwOff, iso:hwOff, n64_ijim) */


void hwOff(u32 vid) {
  if (((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid].active != 0) {
    ((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid].rtime = 0x14;
    if (((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid].keyOn != 0) {
      ((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid].keyOn = 0;
    } else {
      hwStopVoice(&((HW_VOICE_N64 *)obj_rec_tbl_pp)[vid]);
    }
  }
}


/* --- member 20: hwDeactivateVoice --- */


void hwDeactivateVoice(u32 voiceIdRaw)
{
  hwRemoveVoiceFromStudio(voiceIdRaw & 0xff);
  ((HW_VOICE_N64 *)obj_rec_tbl_pp)[voiceIdRaw].active = 0;
  return;
}

/* --- member 21: hwAddInput --- */

void hwAddInput(u8 forwarded_studio_input_arg, void *in)

{
  hwAllocStudioBuf(forwarded_studio_input_arg, in);
  return;
}

/* --- member 22: hwRemoveInput --- */

void hwRemoveInput(u8 forwarded_studio_input_arg)

{
  hwFreeStudioBuf(forwarded_studio_input_arg);
  return;
}

/* --- member 23: hwGetPos --- */
/* musyx: hardware.c (hwGetPos) */


u32 hwGetPos(int slot_idx)
{
  return ((HW_VOICE_N64 *)obj_rec_tbl_pp)[slot_idx].pos;
}

/* --- member 24: hwFlushStream --- */


void hwFlushStream(u32 flushBufPtr,int word_count)

{
  os_writeback_dcache(flushBufPtr,word_count << 1);
  return;
}

/* --- member 25: hwCopyStreamVoiceState --- */


void hwCopyStreamVoiceState(u16 *src_ptr, int dstByteOffset)
{
  u16 *srcPtr;
  u16 *dstPtr;
  char copyIdx2;
  char copyIdx2Store;
  dstPtr = src_ptr - (-dstByteOffset);
  srcPtr = &(*src_ptr);
  *dstPtr = *srcPtr;
  copyIdx2 = 2;
  dstPtr[1] = src_ptr[1];
  dstPtr[copyIdx2Store = copyIdx2] = src_ptr[copyIdx2];
  dstPtr[3] = src_ptr[3];
  os_writeback_dcache(dstPtr, 8);
  return;
}

/* --- member 26: hwTransAddr --- */
/* musyx: hardware.c (hwTransAddr) */


s32 hwTransAddr(s32 sampleAddrWord) {
    s32 addrTopByteWord;
    s32 translatedAddr;

    translatedAddr = sampleAddrWord;
    addrTopByteWord = translatedAddr & 0xFF000000;
    if ((addrTopByteWord != 0x80000000) & (addrTopByteWord != 0xB0000000)) {
        translatedAddr = SAL_TRANS_ADDR2(msx_hw_hooks_transAddr, translatedAddr, translatedAddr);
    }
    return translatedAddr;
}

/* --- member 27: hwSetActive --- */
/* musyx: hardware.c (hwSetActive) */


void hwSetActive(void)

{
  msx_hw_ai_paused = 1;
  return;
}

/* --- member 28: hwInitSyncQueue --- */
/* musyx: hardware.c (hwInitSyncQueue) */


void hwInitSyncQueue(void)

{
  msgq_sync_init_pair(((s32)&global_crit_section_mutex));
  return;
}
