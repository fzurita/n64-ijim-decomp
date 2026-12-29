/* MATCHING TIER-1 GROUP TU (37 fns): synthTicks2Samples + sndFXModulation + sndFXReverb + sndFXPedal + sndSetHooks + sndSetActive + sndVolume + sndMasterVolume + sndOutputMode + sndPauseVolume + sndSilence + sndIsIdle + sndFXStartEx + keyed_node_slot_fetch + sndFXKeyOff + sndFXPanning + sndFXSurroundPanning + sndFXPitchbend + sndFXDoppler + sndFXVolume + sndFXAssignVolGroup2FXId + sndReadFlag + sndWriteFlag + sndAddStudioInput + sndRemoveStudioInput + sndChangeStudioMasterMix + sndSetStudioVolume + sndDeactivateStudio + sndAddStudioCallback + sndRemoveStudioCallback + synthChangeStudioMasterMix + synthDeactivateStudio + synthSetStudioVolume + synthAddStudioCallback + synthRemoveStudioCallback + synthAddStudioInput + synthRemoveStudioInput
   union 0x4002f690..0x400305a4 (3860 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): synthTicks2Samples --- */
/* musyx: synth.c (synthTicks2Samples, iso:synthTicks2Samples, n64_ijim) */
/* @rodata_f64 0x41f0000000000000=kSynthTicks2Samples_TwoPow32 */
/* @rodata_f32 0x45800000=kRodata_synthTicks2Samples_4096_f32 0x4f000000=kRodata_synthTicks2Samples_two31_f32 */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


#pragma pack(push, 1)

#pragma pack(pop)


extern s32 mix_tscale_den_w;

extern void hwEnableIrq();
extern void hwDisableIrq();
extern SYNTH_VOICE synthVoice[32];
extern u8 cast_walk_enable_latch;
extern u32 vidGetInternalId();
extern void inpSetMidiCtrl(u8, u8, u8, u8);
extern int hwSetHooks();
extern int hwSetActive();
extern s32 synthVolume();
extern u8 sndActive;
extern unsigned char msx_synthIdleWaitActive;
extern s32 synthPauseVolume();
extern s32 seqKillAllInstances();
extern s32 synthKillAllVoices();
extern s32 hwGlobalActivity(void);
extern s32 hwIsActive();
extern volatile u8 synthIdleWaitActive;
extern u8 msx_synthInfo_voiceNum;
extern s32 synthFXStart();
extern s32 synthSendKeyOff();
extern s32 synthFXPanning();
extern s32 synthFXSurroundPanning();
extern s32 synthFXPitchbend();
extern s32 synthFXDoppler();
extern s32 synthFXVolume();
extern u8 *dataGetFX(u16);
extern void synthSetMusicVolumeType(u8, s32);
extern s16 synthGlobalVariable[];
extern void hwAddInput(s32, void *);
extern void hwRemoveInput(s32);
extern s32 hwInitStudioVolume();
extern s32 hwSetStudioVolume();
extern void hwDeactivateVoice(s32 vid);
extern void hwDeactivateStudio(u8);
extern s32 voiceKillSound(u32 voiceid);
extern s32 hwAddStudioCallback();
extern s32 hwRemoveStudioCallback();

u32 synthTicks2Samples(u32 ticks) {
  return (u32)(((f32)ticks * 4096.0f) / (f32)mix_tscale_den_w);
}


/* --- member 1: sndFXModulation --- */
/* musyx: snd_synthapi.c (sndFXModulation, iso:sndFXModulation, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


typedef char *va_list;
s32 sndFXModulation(u32 vid, u16 mod) {
  u32 i;
  s32 ret;
  ret = -1;
  if (cast_walk_enable_latch != 0) {
    hwDisableIrq();
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
      i = vid & 0xFF;
      if (synthVoice[i].id == vid) {
        if ((synthVoice[i].cFlags & 0x2) != 0) {
          u8 ch = i;
          inpSetMidiCtrl(1, ch, synthVoice[i].setup.midiSet, (u8)(mod >> 7));
          inpSetMidiCtrl(0x21, ch, synthVoice[i].setup.midiSet, (u8)(mod & 0x7F));
        } else {
          u8 ch = i;
          inpSetMidiCtrl(1, ch, synthVoice[i].midiSet, (u8)(mod >> 7));
          inpSetMidiCtrl(0x21, ch, synthVoice[i].midiSet, (u8)(mod & 0x7F));
        }
        vid = synthVoice[i].child;
        ret = 0;
      } else {
        hwEnableIrq();
        return ret;
      }
    }
    hwEnableIrq();
  }
  return ret;
}


/* --- member 2: sndFXReverb --- */
/* musyx: snd_synthapi.c (sndFXReverb, iso:sndFXReverb, n64_ijim) */


s32 sndFXReverb(u32 vid, u8 rev) {
  u32 i;
  s32 ret;
  ret = -1;
  if (cast_walk_enable_latch != 0) {
    hwDisableIrq();
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
      i = vid & 0xFF;
      if (synthVoice[i].id == vid) {
        if ((synthVoice[i].cFlags & 0x2) != 0) {
          inpSetMidiCtrl(0x5B, i, synthVoice[i].setup.midiSet, rev);
        } else {
          inpSetMidiCtrl(0x5B, i, synthVoice[i].midiSet, rev);
        }
        vid = synthVoice[i].child;
        ret = 0;
      } else {
        hwEnableIrq();
        return ret;
      }
    }
    hwEnableIrq();
  }
  return ret;
}


/* --- member 3: sndFXPedal --- */
/* musyx: snd_synthapi.c (sndFXPedal, iso:sndFXPedal, n64_ijim) */


s32 sndFXPedal(u32 vid, u8 ped) {
  u32 i;
  s32 ret;
  ret = -1;
  if (cast_walk_enable_latch != 0) {
    hwDisableIrq();
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
      i = vid & 0xFF;
      if (synthVoice[i].id == vid) {
        if ((synthVoice[i].cFlags & 0x2) != 0) {
          inpSetMidiCtrl(0x40, i, synthVoice[i].setup.midiSet, ped);
        } else {
          inpSetMidiCtrl(0x40, i, synthVoice[i].midiSet, ped);
        }
        vid = synthVoice[i].child;
        ret = 0;
      } else {
        hwEnableIrq();
        return ret;
      }
    }
    hwEnableIrq();
  }
  return ret;
}


/* --- member 4: sndSetHooks --- */


void sndSetHooks(void *hooks)

{
  hwSetHooks(hooks);
  return;
}

/* --- member 5: sndSetActive --- */


void sndSetActive(void)

{
  hwSetActive();
  return;
}

/* --- member 6: sndVolume --- */
/* musyx: snd_synthapi.c (sndVolume) */

void sndVolume(u8 passthru_a,u16 passthru_b,u8 passthru_c)

{
  if (sndActive != 0) {
    hwDisableIrq();
    synthVolume(passthru_a,passthru_b,passthru_c,0,0);
    hwEnableIrq();
  }
  return;
}

/* --- member 7: sndMasterVolume --- */
/* musyx: snd_synthapi.c (sndMasterVolume) */

void sndMasterVolume(u8 masterVolume, u16 fadeTime, u8 musicFlag, u8 fxFlag) {
    u16 timeMasked;
    u8 volumeMasked;

    volumeMasked = masterVolume & 0xFF;
    timeMasked = fadeTime & 0xFFFF;
    if (sndActive != 0) {
        hwDisableIrq();
        if (musicFlag & 0xFF) {
            synthVolume(volumeMasked, timeMasked, 0x1AU, 0U, 0);
        }
        if (fxFlag & 0xFF) {
            synthVolume(volumeMasked, timeMasked, 0x1BU, 0U, 0);
        }
        hwEnableIrq();
    }
}

/* --- member 8: sndOutputMode --- */


void sndOutputMode(u8 stored_byte)

{
  msx_synthIdleWaitActive = stored_byte;
  return;
}

/* --- member 9: sndPauseVolume --- */
/* musyx: snd_synthapi.c (sndPauseVolume) */

void sndPauseVolume(u8 b_passthru_1,u16 w_passthru_2,u8 b_passthru_3)

{
  if (sndActive != 0) {
    hwDisableIrq();
    synthPauseVolume(b_passthru_1,w_passthru_2,b_passthru_3);
    hwEnableIrq();
  }
  return;
}

/* --- member 10: sndSilence --- */
/* musyx: snd_synthapi.c (sndSilence) */

void sndSilence(void)

{
  if (sndActive != 0) {
    hwDisableIrq();
    seqKillAllInstances();
    synthKillAllVoices(0);
    hwEnableIrq();
  }
  return;
}

/* --- member 11: sndIsIdle --- */
/* musyx: snd_synthapi.c (sndIsIdle) */
s32 sndIsIdle(void) {
    s32 i;
    u8 res = 0;
    if (sndActive != 0) {
        synthIdleWaitActive = 1;
        if (hwGlobalActivity() == 0) {
            for (i = 0; i < msx_synthInfo_voiceNum; i++) {
                res |= hwIsActive(i);
            }
        } else {
            res = 1;
        }
        synthIdleWaitActive = 0;
    }
    return res == 0;
}

/* --- member 12: sndFXStartEx --- */
/* musyx: snd_synthapi.c (sndFXStartEx) */

u32
sndFXStartEx
          (u16 table_entry_key,u8 arg_flag_2,u8 arg_flag_3,
          u8 entry_option_byte)

{
  u32 guarded_result;
  
  guarded_result = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    guarded_result = synthFXStart(table_entry_key,arg_flag_2,arg_flag_3,entry_option_byte);
    hwEnableIrq();
  }
  return guarded_result;
}

/* --- member 13: keyed_node_slot_fetch --- */
/* musyx: snd_synthapi.c (sndFXCheck, iso:sndFXCheck, upstream_150) */


SND_VOICEID sndFXCheck(SND_VOICEID vid) {
  ;
  if (vidGetInternalId(vid) != -1) {
    return vid;
  }
  return -1;
}


/* --- member 14: sndFXKeyOff --- */
/* musyx: snd_synthapi.c (sndFXKeyOff) */

s32 sndFXKeyOff(s32 voiceIdWord) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = synthSendKeyOff(voiceIdWord);
        hwEnableIrq();
    }
    return ret;
}

/* --- member 15: sndFXPanning --- */
/* musyx: snd_synthapi.c (sndFXPanning) */

u32 sndFXPanning(u32 voiceIdWord,u8 panByteValue)

{
  u32 val_u1;
  
  val_u1 = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    val_u1 = synthFXPanning(voiceIdWord,panByteValue);
    hwEnableIrq();
  }
  return val_u1;
}

/* --- member 16: sndFXSurroundPanning --- */
/* musyx: snd_synthapi.c (sndFXSurroundPanning) */

u32 sndFXSurroundPanning(u32 passthru_a,u8 passthru_b)

{
  u32 calc_val_1;
  
  calc_val_1 = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    calc_val_1 = synthFXSurroundPanning(passthru_a,passthru_b);
    hwEnableIrq();
  }
  return calc_val_1;
}

/* --- member 17: sndFXPitchbend --- */
/* musyx: snd_synthapi.c (sndFXPitchbend) */

u32 sndFXPitchbend(u32 voiceIdWord,u16 pitchBendWord)

{
  u32 val_u1;
  
  val_u1 = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    val_u1 = synthFXPitchbend(voiceIdWord,pitchBendWord);
    hwEnableIrq();
  }
  return val_u1;
}

/* --- member 18: sndFXDoppler --- */
/* musyx: snd_synthapi.c (sndFXDoppler) */

s32 sndFXDoppler(s32 voiceIdWord, u16 dopplerWord) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = synthFXDoppler(voiceIdWord, dopplerWord & 0xFFFF);
        hwEnableIrq();
    }
    return ret;
}

/* --- member 19: sndFXVolume --- */
/* musyx: snd_synthapi.c (sndFXVolume) */

u32 sndFXVolume(u32 passthru_a,u8 passthru_b)

{
  u32 calc_val_1;
  
  calc_val_1 = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    calc_val_1 = synthFXVolume(passthru_a,passthru_b);
    hwEnableIrq();
  }
  return calc_val_1;
}

/* --- member 20: sndFXAssignVolGroup2FXId --- */
/* musyx: snd_synthapi.c (sndFXAssignVolGroup2FXId) */
void sndFXAssignVolGroup2FXId(u16 passthru_a, u8 scalar_arg_2) {
    u8 *rec;
    if (sndActive != 0) {
        hwDisableIrq();
        rec = dataGetFX(passthru_a);
        if (rec != 0) {
            if (scalar_arg_2 != 0xfe) {
                rec[9] = scalar_arg_2;
                synthSetMusicVolumeType(scalar_arg_2, 3);
            } else {
                rec[9] = 0x1f;
            }
        }
        hwEnableIrq();
    }
}

/* --- member 21: sndReadFlag --- */
/* musyx: snd_synthapi.c (sndReadFlag) */


s16 sndReadFlag(s32 flag_index_num) {
    return synthGlobalVariable[flag_index_num & 0xF];
}

/* --- member 22: sndWriteFlag --- */
/* musyx: snd_synthapi.c (sndWriteFlag, iso:sndWriteFlag, n64_ijim) */


s16 sndWriteFlag(u8 num, s16 value) {
  s16 old;
  num &= 0xf;
  hwDisableIrq();
  old = synthGlobalVariable[num];
  synthGlobalVariable[num] = value;
  hwEnableIrq();
  return old;
}


/* --- member 23: sndAddStudioInput --- */


void sndAddStudioInput(u8 inputByte, void *in)

{
  if (sndActive != 0) {
    hwAddInput(inputByte, in);
  }
  return;
}

/* --- member 24: sndRemoveStudioInput --- */


void sndRemoveStudioInput(s32 inputIdWord)
{
  long maskedInputIdWord;
  maskedInputIdWord = inputIdWord & 0xFF;
  if (sndActive != 0)
  {
    hwDisableIrq();
    hwRemoveInput(maskedInputIdWord);
    hwEnableIrq();
  }
}

/* --- member 25: sndChangeStudioMasterMix --- */
/* musyx: snd_synthapi.c (sndChangeStudioMasterMix) */


void sndChangeStudioMasterMix(u8 studioIdxByte, u8 mixVolumeByte) {
    u8 studioIdxMaskedByte;

    studioIdxMaskedByte = studioIdxByte & 0xFF;
    if (studioIdxMaskedByte != 0) {
        hwDisableIrq();
        hwInitStudioVolume(studioIdxMaskedByte, mixVolumeByte & 0xFF);
        hwEnableIrq();
    }
}

/* --- member 26: sndSetStudioVolume --- */


void sndSetStudioVolume(u8 studioIdxByte, u8 studioVolumeByte) {
    u8 studioIdxMaskedByte;

    studioIdxMaskedByte = studioIdxByte & 0xFF;
    if (studioIdxMaskedByte != 0) {
        hwDisableIrq();
        hwSetStudioVolume(studioIdxMaskedByte, studioVolumeByte & 0xFF);
        hwEnableIrq();
    }
}

/* --- member 27: sndDeactivateStudio --- */
/* musyx: snd_synthapi.c (sndDeactivateStudio, iso:sndDeactivateStudio, n64_ijim) */


void sndDeactivateStudio(u8 studio) {
  u32 i;
  if (studio != 0) {
    hwDisableIrq();
    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
      if (synthVoice[i].studio == studio) {
        if (synthVoice[i].id != INVALID_HANDLE_U32) {
          voiceKillSound(F5_PTR(VID_LIST, synthVoice[i].vidList)->vid);
        } else if (hwIsActive(i)) {
          hwDeactivateVoice(i);
        }
      }
    }
    hwDeactivateStudio(studio);
    hwEnableIrq();
  }
}


/* --- member 28: sndAddStudioCallback --- */
/* musyx: snd_synthapi.c (sndAddStudioCallback) */

u8 sndAddStudioCallback(u8 callbackStudioIdxByte,u32 callbackWord)

{
  u8 val_u1;
  
  hwDisableIrq();
  val_u1 = hwAddStudioCallback(callbackStudioIdxByte,callbackWord);
  hwEnableIrq();
  return val_u1;
}

/* --- member 29: sndRemoveStudioCallback --- */
/* musyx: snd_synthapi.c (sndRemoveStudioCallback) */

u8 sndRemoveStudioCallback(u8 callbackStudioIdxByte,u32 callbackWord)

{
  u8 val_u1;
  
  hwDisableIrq();
  val_u1 = hwRemoveStudioCallback(callbackStudioIdxByte,callbackWord);
  hwEnableIrq();
  return val_u1;
}

/* --- member 30: synthChangeStudioMasterMix --- */
/* musyx: snd_synthapi.c (synthChangeStudioMasterMix) */


void synthChangeStudioMasterMix(u8 studio_idx_byte,u8 mix_volume_byte)

{
  hwInitStudioVolume(studio_idx_byte,mix_volume_byte);
  return;
}

/* --- member 31: synthDeactivateStudio --- */
/* musyx: snd_synthapi.c (synthDeactivateStudio, iso:synthDeactivateStudio, n64_ijim) */


void synthDeactivateStudio(u8 studio) {
  u32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    if (synthVoice[i].studio == studio) {
      if (synthVoice[i].id != INVALID_HANDLE_U32) {
        voiceKillSound(F5_PTR(VID_LIST, synthVoice[i].vidList)->vid);
      } else if (hwIsActive(i)) {
        hwDeactivateVoice(i);
      }
    }
  }
  hwDeactivateStudio(studio);
}


/* --- member 32: synthSetStudioVolume --- */


void synthSetStudioVolume(u8 studio_idx_byte,u8 volume_byte)

{
  hwSetStudioVolume(studio_idx_byte,volume_byte);
  return;
}

/* --- member 33: synthAddStudioCallback --- */
/* musyx: snd_synthapi.c (synthAddStudioCallback) */

void synthAddStudioCallback(u8 forwarded_studio_arg, void *cb)

{
  hwAddStudioCallback(forwarded_studio_arg, cb);
  return;
}

/* --- member 34: synthRemoveStudioCallback --- */
/* musyx: snd_synthapi.c (synthRemoveStudioCallback) */

void synthRemoveStudioCallback(u8 forwarded_studio_arg, void *cb)

{
  hwRemoveStudioCallback(forwarded_studio_arg, cb);
  return;
}

/* --- member 35: synthAddStudioInput --- */

void synthAddStudioInput(u8 studioByteForward, void *in)

{
  hwAddInput(studioByteForward, in);
  return;
}

/* --- member 36: synthRemoveStudioInput --- */

void synthRemoveStudioInput(u8 studioByteForward)

{
  hwRemoveInput(studioByteForward);
  return;
}
