/* MATCHING TIER-1 GROUP TU (14 fns): sithCogFunctionSound_PlaySoundLocal + sithCogFunctionSound_PlaySoundGlobal + sithCogFunctionSound_PlaySoundThing + sithCogFunctionSound_PlaySoundPos + sithCogFunctionSound_PlayVoiceMode + sithCogFunctionSound_StopSound + sithCogFunctionSound_WaitForSound + sithCogFunctionSound_ChangeVolume + sithCogFunctionSound_ChangePitch + sithCogFunctionSound_SectorSound + sithCogFunctionSound_PlaySoundClass + sithCogFunctionSound_StopAllSoundsThing + sithCogFunctionSound_StopSoundClass + sithSoundMixer_PlayFlagsToChannelFlags
   union 0x41090470..0x410909d8 (1384 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_ui_types.h"
#include "f5_ovl_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithCogFunctionSound_PlaySoundLocal --- */

extern s32 sithCogFunctionSound_PlaySoundGlobal(SithSoundPlaySlot *outRec, u8 storeFlag, s32 flagsArg, s32 unusedArg3, f32 panValue, f32 volumeArg, u16 soundId);

extern s32 sithSoundMixer_PlayFlagsToChannelFlags();
/* [pc_port] match sith_sound_channel_voice.c exact x86_64 float-vs-int ABI */
extern s32 sithSoundMixer_PlaySound(u16, s32, void *, f32, f32, f32, f32, f32, u8);
extern s32 is_rec_one_of_two_strided_bases(SithThing *arg0);
extern s32 sithSoundMixer_PlaySoundThing(u16 arg0, SithThing *arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5);
extern s32 sithSoundMixer_PlaySoundPos(u16, void *, s32, f32, f32, f32, u8);
extern int sithSoundClass_PlayModeRandomEx();
extern void sithSoundMixer_FadeVolume(s32, f32, f32);
extern void sithSoundMixer_FadePitch(s32, f32, f32);
extern s32 sithSoundMixer_SetSectorAmbientSound(s32 arg0, s32 arg1, f32 arg2);
extern s32 sithSoundClass_PlayModeRandom();
extern s32 sithSoundMixer_StopAllSoundsThing();
extern int sithSoundClass_StopMode();

/* [pc_port] return s32 matching MIPS tail-call to PlaySoundGlobal */
s32 sithCogFunctionSound_PlaySoundLocal(s32 fwd_a, u8 fwd_b, s32 fwd_c, s32 fwd_d, f32 fwd_e, u16 fwd_f) {
    return sithCogFunctionSound_PlaySoundGlobal(F5_PTR(void, fwd_a), fwd_b, fwd_c, fwd_d, 0, fwd_e, fwd_f);
}

/* --- member 1: sithCogFunctionSound_PlaySoundGlobal --- */
/* @rodata_f32 0xbf800000=kRodata_play_sound_with_pan_store_handle_neg_one_f32 0x3f800000=kRodata_play_sound_with_pan_store_handle_one_f32 */


s32 sithCogFunctionSound_PlaySoundGlobal(SithSoundPlaySlot *outRec, u8 storeFlag, s32 flagsArg, s32 unusedArg3, f32 panValue, f32 volumeArg, u16 soundId) {
    if (soundId != 0 && soundId != 0xFFFF) {
        s32 playHandle;
        if (panValue < -1.0f) {
            panValue = -1.0f;
        } else {
            panValue = (panValue > 1.0f) ? 1.0f : panValue;
        }
        playHandle = sithSoundMixer_PlaySound(soundId, 0, 0, volumeArg, panValue, 0, 0, 0, (u8)sithSoundMixer_PlayFlagsToChannelFlags(flagsArg & ~6));
        if (playHandle != -1) {
            if (storeFlag == 1) {
                outRec->sound_kind_6 = 6;
                outRec->play_handle = playHandle;
            }
            return playHandle;
        }
    }
    return -1;
}

/* --- member 2: sithCogFunctionSound_PlaySoundThing --- */
/* match_v102: prof=gcc295_fpfix_o2_r4k_asn64 */


s32 sithCogFunctionSound_PlaySoundThing(s32 unusedSender, s32 soundFlags, f32 durationRaw, f32 minDurationRaw, f32 volumeFloat, SithThing *pActor, u16 soundId) {
    f32 minDurationScaled;

    if ((soundId != 0) && (soundId != 0xFFFF)) {
        if (minDurationRaw < 0.0f) {
            minDurationScaled = 0.5f;
        } else {
            minDurationScaled = minDurationRaw * 0.1f;
        }
        durationRaw = (durationRaw < 0.0f) ? 2.5f : (durationRaw * 0.1f);
        soundFlags = sithSoundMixer_PlayFlagsToChannelFlags(soundFlags);
        if (durationRaw <= minDurationScaled) {
            durationRaw = minDurationScaled;
        }
        if (pActor != NULL) {
            if ((is_rec_one_of_two_strided_bases(pActor) == 0) && (soundFlags & 4)) {
                return sithSoundMixer_PlaySoundThing(soundId, pActor, volumeFloat, minDurationScaled, durationRaw, soundFlags & 0xFD);
            }
            soundFlags |= 2;
            return sithSoundMixer_PlaySoundPos(soundId, ((F5Vec3f *)&pActor->pos), pActor->inSector.sectorIndex, volumeFloat, minDurationScaled, durationRaw, soundFlags);
        }
        return sithSoundMixer_PlaySound(soundId, 0, 0, volumeFloat, 0, 0, 0.0f, 0.0f, soundFlags & 0xF9);
    }
    return -1;
}

/* --- member 3: sithCogFunctionSound_PlaySoundPos --- */


s32 sithCogFunctionSound_PlaySoundPos(s32 unusedArg0, s32 playFlags, f32 durationMax, f32 durationMin, f32 panOrVol, void *posPtr, u16 soundId) {
    if (soundId != 0xFFFF && soundId != 0) {
        f32 scaledDurMin;
        f32 scaledDurMax;
        scaledDurMin = (durationMin < 0.0f) ? 0.5f : (durationMin * 0.1f);
        durationMax = (durationMax < 0.0f) ? 2.5f : (durationMax * 0.1f);
        playFlags = (u8)(sithSoundMixer_PlayFlagsToChannelFlags(playFlags) | 2);
        if (durationMax < scaledDurMin) {
            scaledDurMax = scaledDurMin;
        } else {
            scaledDurMax = durationMax;
        }
        return sithSoundMixer_PlaySoundPos(soundId, posPtr, 0, panOrVol, scaledDurMin, scaledDurMax, playFlags);
    }
    return -1;
}

/* --- member 4: sithCogFunctionSound_PlayVoiceMode --- */

void sithCogFunctionSound_PlayVoiceMode(u32 unusedArg1,u32 snd_code_idx,int evt_obj)

{
  if (evt_obj != 0) {
    sithSoundClass_PlayModeRandomEx(evt_obj,snd_code_idx);
  }
  return;
}

/* --- member 5: sithCogFunctionSound_StopSound --- */

void sithCogFunctionSound_StopSound(s32 unusedArg0, f32 evt_payload, s32 evt_rec_ptr) {
    sithSoundMixer_FadeVolume(evt_rec_ptr, 0, evt_payload);
}

/* --- member 6: sithCogFunctionSound_WaitForSound --- */

void sithCogFunctionSound_WaitForSound(void *dst_rec_ptr, s32 ptr_value_to_store) {
    if (ptr_value_to_store != -1) {
        ((ThingTimerRec *)dst_rec_ptr)->mode_5 = 6;
        ((ThingTimerRec *)dst_rec_ptr)->value_8 = ptr_value_to_store;
    }
}

/* --- member 7: sithCogFunctionSound_ChangeVolume --- */

/* [pc_port] match sithSoundMixer_FadeVolume/FadePitch (s32, f32, f32) ABI */
void sithCogFunctionSound_ChangeVolume(s32 unusedArg1, f32 fwd_third, f32 fwd_second, s32 fwd_first) {
    sithSoundMixer_FadeVolume(fwd_first, fwd_second, fwd_third);
}

/* --- member 8: sithCogFunctionSound_ChangePitch --- */

/* [pc_port ABI] MIPS passes both fwd_second (pitch) and fwd_third (ramp) as f32 to sithSoundMixer_FadePitch. */
void sithCogFunctionSound_ChangePitch(s32 unusedArg1, f32 fwd_third, f32 fwd_second, s32 fwd_first) {
    sithSoundMixer_FadePitch(fwd_first, fwd_second, fwd_third);
}

/* --- member 9: sithCogFunctionSound_SectorSound --- */

void sithCogFunctionSound_SectorSound(s32 unusedSender, f32 volumeFloat, u16 soundIdU16, s32 pSoundTargetRec) {
    s32 soundIdMaskedWord;

    soundIdMaskedWord = soundIdU16 & 0xFFFF;
    if (pSoundTargetRec != 0) {
        sithSoundMixer_SetSectorAmbientSound(pSoundTargetRec, soundIdMaskedWord & -(soundIdMaskedWord != 0xFFFF), volumeFloat);
    }
}

/* --- member 10: sithCogFunctionSound_PlaySoundClass --- */

s32 sithCogFunctionSound_PlaySoundClass(s32 unusedSender, s32 sndIndexArg, void *pSoundRecThing) {
    if (pSoundRecThing != NULL) {
        if ((((SithThing *)pSoundRecThing)->count_s32) != 0) {
            /* [pc_port] pass sndIndexArg explicitly (MIPS matched form relied on $a1). */
            return sithSoundClass_PlayModeRandom(pSoundRecThing, sndIndexArg);
        }
    }
    return -1;
}
/* --- member 11: sithCogFunctionSound_StopAllSoundsThing --- */

void sithCogFunctionSound_StopAllSoundsThing(s32 unusedArg0, s32 ownerKey) {
    if (ownerKey != 0) {
        sithSoundMixer_StopAllSoundsThing(ownerKey);
    }
}

/* --- member 12: sithCogFunctionSound_StopSoundClass --- */

void sithCogFunctionSound_StopSoundClass(u32 unusedArg1,u32 snd_code_idx,u32 evt_obj)

{
  sithSoundClass_StopMode(evt_obj,snd_code_idx);
  return;
}

/* --- member 13: sithSoundMixer_PlayFlagsToChannelFlags --- */

s32 sithSoundMixer_PlayFlagsToChannelFlags(s32 soundFlagBitsArg) {
    u16 soundFlagBitsRaw = (u16)soundFlagBitsArg;
    s32 maskedFlagBits;
    s32 compactMaskResult;

    maskedFlagBits = soundFlagBitsRaw & 0x2FC1;
    compactMaskResult = maskedFlagBits & 1;
    if (maskedFlagBits & 0x40) {
        compactMaskResult |= 2;
    }
    if (maskedFlagBits & 0x80) {
        compactMaskResult |= 4;
    }
    if (maskedFlagBits & 0x400) {
        compactMaskResult |= 8;
    }
    if (maskedFlagBits & 0x800) {
        compactMaskResult |= 0x10;
    }
    if (maskedFlagBits & 0x2000) {
        compactMaskResult |= 0x20;
    }
    return compactMaskResult & 0xFF;
}
