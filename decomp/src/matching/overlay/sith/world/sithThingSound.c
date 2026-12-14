/* MATCHING TIER-1 GROUP TU (3 fns): sithVoice_Startup + sithVoice_PlayThingVoice + sithVoice_UpdateLipSync
   union 0x4106fb90..0x4106fc7c (236 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"

extern s32 sithSoundMixer_PlaySound(u16, s32, s32, f32, s32, s32, f32, f32, s32);
extern void sithSoundMixer_FadeVolume(s32 arg0, f32 arg1, f32 arg2);
extern s32 sithSoundMixer_IsChannelActive();

/* --- member 0 (head): sithVoice_Startup --- */

void sithVoice_Startup(void)

{
  return;
}

/* --- member 1: sithVoice_PlayThingVoice --- */


s32 sithVoice_PlayThingVoice(SithThing *pThing, u16 soundIdU16, f32 volumeFloat) {
    SithActorSub *sub = (SithActorSub *)&pThing->flags2U;
    return (sub->voiceSndChan = sithSoundMixer_PlaySound(soundIdU16, pThing, 0, volumeFloat * 0.5f, 0, 0, 1.0f, 15.0f, 0xC));
}

/* --- member 2: sithVoice_UpdateLipSync --- */

void sithVoice_UpdateLipSync(s32 *pThing)
{
  s32 soundChannelHandle;
  void *pThingSoundSlotBlock;
  int noChannelSentinelMinus1;
  noChannelSentinelMinus1 = -1;
  pThingSoundSlotBlock = pThing;
  pThingSoundSlotBlock = pThingSoundSlotBlock + 0x104;
  soundChannelHandle = ((SithThing *)((s8 *)pThingSoundSlotBlock - 0x104))->voice_snd_chan;
  if (soundChannelHandle != noChannelSentinelMinus1)
  {
    if ((*pThing) & 0x202)
    {
      sithSoundMixer_FadeVolume(soundChannelHandle, 0, 0.2f);
    }
    if (sithSoundMixer_IsChannelActive(((SithThing *)((s8 *)pThingSoundSlotBlock - 0x104))->voice_snd_chan) == 0)
    {
      ((SithThing *)((s8 *)pThingSoundSlotBlock - 0x104))->voice_snd_chan = -1;
    }
  }
}