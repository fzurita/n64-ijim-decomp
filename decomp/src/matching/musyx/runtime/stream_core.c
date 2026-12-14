/* MATCHING TIER-1 GROUP TU (8 fns): hwStreamUpdate + hwStreamAlloc + hwStreamAllocStudio + hwStreamGetBufSize + hwStreamUnblockVoice + SetHWMix + hwStreamClearVoices + hwStreamFlushVoices
   union 0x40034620..0x40034d1c (1788 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): hwStreamUpdate --- */
/* musyx: stream.c (hwStreamUpdate, iso:hwStreamUpdate, n64_ijim) */


extern u32 hwGetPos();


extern u8 msx_synthInfo_voiceNum;


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


extern HW_STREAM_VOICE_N64 msx_strm_voices[32];
extern void hwFlushStream(s16 *, u32);

extern void hwSetPitch(int, u16);
extern void hwEnableIrq();
extern void hwDisableIrq();
extern u32 voiceBlock(u8 prio);
extern s32 mix_tscale_den_w;
extern u8 cast_walk_enable_latch;
extern void hwInitSamplePlayback(u32, u8, SAMPLE_INFO_N64 *, u8);
extern void hwSetVolume();
extern void hwStart(u32);
extern s32 voiceUnblock();
extern u8 sndActive;
extern void hwCopyStreamVoiceState(u32, u32);

void hwStreamUpdate(void) {
  s32 i;
  u32 pos;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    if (msx_strm_voices[i].active == 1) {
      pos = hwGetPos(i);
      if (msx_strm_voices[i].lastPos != pos) {
        if (msx_strm_voices[i].lastPos < pos) {
          if (((HW_STRM_CB_N64)(u32)msx_strm_voices[i].cb)(F5_PTR(s16, msx_strm_voices[i].buf) + msx_strm_voices[i].lastPos,
                                    pos - msx_strm_voices[i].lastPos, NULL, 0,
                                    msx_strm_voices[i].user) != 0) {
            hwFlushStream(F5_PTR(s16, msx_strm_voices[i].buf) + msx_strm_voices[i].lastPos,
                           pos - msx_strm_voices[i].lastPos);
          }
        } else {
          if (((HW_STRM_CB_N64)(u32)msx_strm_voices[i].cb)(F5_PTR(s16, msx_strm_voices[i].buf) + msx_strm_voices[i].lastPos,
                                    msx_strm_voices[i].len - msx_strm_voices[i].lastPos,
                                    F5_PTR(s16, msx_strm_voices[i].buf), pos,
                                    msx_strm_voices[i].user) != 0) {
            hwFlushStream(F5_PTR(s16, msx_strm_voices[i].buf) + msx_strm_voices[i].lastPos,
                           msx_strm_voices[i].len - msx_strm_voices[i].lastPos);
            hwFlushStream(F5_PTR(s16, msx_strm_voices[i].buf), pos);
          }
        }
      }
      msx_strm_voices[i].lastPos = pos;
    }
  }
}


/* --- member 1: hwStreamAlloc --- */
/* musyx: stream.c (hwStreamAlloc, iso:hwStreamAlloc, n64_ijim) */
/* @rodata_f64 0x41f0000000000000=kRodata_hwStreamAlloc_two32_f64 */
/* @rodata_f32 0x45800000=kRodata_hwStreamAlloc_4096_f32 0x4f000000=kHwStreamAlloc_UintToFloatBias */


s32 hwStreamAlloc(u8 prio, s16 *buf, u32 len, u32 frq, u8 vol, u8 pan, u8 span, u8 fx, HW_STRM_CB_N64 cb, u32 user) {
  s32 v;
  SAMPLE_INFO_N64 smp;
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    if ((v = voiceBlock(prio)) != -1) {
      msx_strm_voices[v].buf =(u32)( buf);
      msx_strm_voices[v].len = len;
      msx_strm_voices[v].cb = (F5Ptr32)(u32)cb;
      msx_strm_voices[v].active = 1;
      msx_strm_voices[v].lastPos = 0;
      msx_strm_voices[v].user = user;
      smp.info = frq | 0x400000;
      smp.addr =(u32)( buf);
      smp.offset = 0;
      smp.length = len;
      smp.loop = 0;
      smp.loopLength = len;
      smp.compType = 0;
      hwInitSamplePlayback(v, 0, &smp, 1);
      hwSetPitch(v, (u16)(u32)(((f32)frq / (f32)mix_tscale_den_w) * 4096.0f));
      hwSetVolume(v, vol << 16, pan << 16, span << 16, fx << 16);
      hwStart(v);
    }
    hwEnableIrq();
    return v;
  }
  return -1;
}


/* --- member 2: hwStreamAllocStudio --- */
/* musyx: stream.c (hwStreamAllocStudio, iso:hwStreamAllocStudio, n64_ijim) */
/* @rodata_f64 0x41f0000000000000=kRodata_hwStreamAllocStudio_two32_f64 */
/* @rodata_f32 0x45800000=kRodata_hwStreamAllocStudio_4096_f32 0x4f000000=kHwStreamAllocStudio_UintToFloatBias */


s32 hwStreamAllocStudio(u8 prio, s16 *buf, u32 len, u32 frq, u8 vol, u8 pan, u8 span, u8 fx, u8 studio, HW_STRM_CB_N64 cb, u32 user) {
  s32 v;
  SAMPLE_INFO_N64 smp;
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    if ((v = voiceBlock(prio)) != -1) {
      msx_strm_voices[v].buf =(u32)( buf);
      msx_strm_voices[v].len = len;
      msx_strm_voices[v].cb = (F5Ptr32)(u32)cb;
      msx_strm_voices[v].active = 1;
      msx_strm_voices[v].lastPos = 0;
      msx_strm_voices[v].user = user;
      smp.info = frq | 0x400000;
      smp.addr =(u32)( buf);
      smp.offset = 0;
      smp.length = len;
      smp.loop = 0;
      smp.loopLength = len;
      smp.compType = 0;
      hwInitSamplePlayback(v, studio, &smp, 1);
      hwSetPitch(v, (u16)(u32)(((f32)frq / (f32)mix_tscale_den_w) * 4096.0f));
      hwSetVolume(v, vol << 16, pan << 16, span << 16, fx << 16);
      hwStart(v);
    }
    hwEnableIrq();
    return v;
  }
  return -1;
}


/* --- member 3: hwStreamGetBufSize --- */


int hwStreamGetBufSize(int bufSizeArg)

{
  return (bufSizeArg + 4) * 2;
}

/* --- member 4: hwStreamUnblockVoice --- */


void hwStreamUnblockVoice(int rec_index)
{
  int voiceSlotIndexCopy;
  voiceSlotIndexCopy = rec_index;
  if (sndActive != 0)
  {
    hwDisableIrq();
    if ((((volatile unsigned char *)msx_strm_voices))[rec_index * 0x18] == 1)
    {
      (((volatile unsigned char *)msx_strm_voices))[rec_index * 0x18] = '\0';
      voiceUnblock(voiceSlotIndexCopy);
    }
    hwEnableIrq();
  }
  return;
}

/* --- member 5: SetHWMix --- */


void SetHWMix(s32 voiceId, u8 volByte, u8 panByte, u8 spanByte, u8 fxByte)
{
  if ((sndActive != 0) & ((~voiceId) != 0))
  {
    hwDisableIrq();
    hwSetVolume(voiceId, (volByte & 0xFF) << 0x10, (panByte & 0xFF) << 0x10, (spanByte & 0xFF) << 0x10, fxByte << 0x10);
    hwEnableIrq();
  }
}

/* --- member 6: hwStreamClearVoices --- */


void hwStreamClearVoices(void)

{
  u8 *clear_walk_ptr;
  u32 clear_count;
  
  clear_count = (u32)msx_synthInfo_voiceNum;
  if (clear_count != 0) {
    clear_walk_ptr = ((s32 *)msx_strm_voices);
    do {
      *clear_walk_ptr = 0;
      clear_count = clear_count - 1;
      clear_walk_ptr = clear_walk_ptr + 0x18;
    } while (clear_count != 0);
  }
  return;
}

/* --- member 7: hwStreamFlushVoices --- */
typedef struct MsxStrmVoiceSlot {
    u8 state;
    u8 pad[7];
    u32 a;
    u32 b;
    u8 pad2[8];
} MsxStrmVoiceSlot;

void hwStreamFlushVoices(void) {
    s32 i;
    for (i = 0; i < msx_synthInfo_voiceNum; i++) {
        if (((MsxStrmVoiceSlot *)msx_strm_voices)[i].state == 1) {
            hwCopyStreamVoiceState(((MsxStrmVoiceSlot *)msx_strm_voices)[i].a, ((MsxStrmVoiceSlot *)msx_strm_voices)[i].b);
        }
    }
}
