/* MATCHING TIER-1 GROUP TU (4 fns): sithCogFunction_NoopA + puppet_link_sound_noop_callback_b + puppet_link_sound_noop_callback_c + sithCogFunctionSound_PlayThingSound
   union 0x41094220..0x410942c0 (160 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"

extern s32 sithVoice_PlayThingVoice(s32 arg0, s32 arg1, f32 arg2);

/* --- member 0 (head): sithCogFunction_NoopA --- */

void sithCogFunction_NoopA(void) {

}

/* --- member 1: puppet_link_sound_noop_callback_b --- */

void puppet_link_sound_noop_callback_b(void) {

}

/* --- member 2: puppet_link_sound_noop_callback_c --- */

void puppet_link_sound_noop_callback_c(void) {

}

/* --- member 3: sithCogFunctionSound_PlayThingSound --- */

s32 sithCogFunctionSound_PlayThingSound(void *soundRecordPtrWord, u8 storeHandleFlagByte, f32 soundVolumeFloat, u16 soundIdWord, s32 soundOwnerPtrWord) {
    if ((soundOwnerPtrWord != 0) && (soundIdWord != 0) && (soundIdWord != 0xFFFF)) {
        s32 v = sithVoice_PlayThingVoice(soundOwnerPtrWord, soundIdWord, soundVolumeFloat);
        if (v != -1) {
            if (storeHandleFlagByte) {
                ((ThingTimerRec *)soundRecordPtrWord)->mode_5 = 6;
                ((ThingTimerRec *)soundRecordPtrWord)->value_8 = v;
            }
            return v;
        }
    }
    return -1;
}
