/* MATCHING TIER-1 GROUP TU (3 fns): hwStepVoiceAdsr + hwInitVoiceAdsr + hwStopVoice
   union 0x40032350..0x4003251c (460 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): hwStepVoiceAdsr --- */
/* musyx: hardware.c (hwStepVoiceAdsr, iso:hwStepVoiceAdsr, n64_ijim) */
/* @rodata_f64 0x41f0000000000000=kRodata_hwStepVoiceAdsr_two32_f64 */
/* @rodata_f32 0x3f800000=kRodata_hwStepVoiceAdsr_one_f32,kRodata_hwStepVoiceAdsr_one_f32_b 0x47800000=kRodata_hwStepVoiceAdsr_65536_f32 */


extern u32 msx_daem_frq;

void hwStepVoiceAdsr(HW_VOICE_ADSR_N64 *v, u16 samples, u8 *activeOut) {
  u32 step = (((u32)samples * 32000) / msx_daem_frq) << 11;
  f32 t;
  if (v->keyOn == 0 && v->envState != 3) {
    v->envState = 3;
    v->envTarget = 0.0f;
    v->envPos = 0;
    v->envStart = v->curLevel;
    v->envTime = v->rtime;
  } else if ((u16)(v->envPos >> 16) >= v->envTime) {
    switch (v->envState) {
    case HW_ADSR_ATTACK:
      v->envState = 1;
      v->envPos = 0;
      v->envStart = 1.0f;
      v->envTarget = v->slevel;
      v->envTime = v->dtime;
      break;
    case HW_ADSR_DECAY:
      v->envState = 2;
      v->envStart = v->slevel;
      v->envTarget = v->slevel;
      v->curLevel = v->slevel;
      return;
    case HW_ADSR_RELEASE:
      *activeOut = 0;
      v->curLevel = 0.0f;
      return;
    }
  }
  if (v->envTime != 0) {
    t = (f32)v->envPos / ((f32)v->envTime * F5_FX16_SCALE_F);
  } else {
    t = 1.0f;
  }
  v->curLevel = (v->envTarget - v->envStart) * t + v->envStart;
  v->envPos += step;
}


/* --- member 1: hwInitVoiceAdsr --- */
/* musyx: hardware.c (hwInitVoiceAdsr, iso:hwInitVoiceAdsr, n64_ijim) */
/* @rodata_f32 0x3f800000=kRodata_hwInitVoiceAdsr_one_f32 */


void hwInitVoiceAdsr(HW_VOICE_ADSR_N64 *v) {
  v->envState = 0;
  v->envPos = 0;
  v->curLevel = v->envStart = 0.0f;
  v->envTime = v->atime;
  v->envTarget = 1.0f;
}


/* --- member 2: hwStopVoice --- */
/* musyx: hardware.c (hwStopVoice) */


void hwStopVoice(void *voicePtr) {
    ((HW_VOICE *)voicePtr)->env[14] = 3;
    *(s32 *)&((HW_VOICE *)voicePtr)->env[4] = 0;
    *(s32 *)&((HW_VOICE *)voicePtr)->env[0] = 0;
    *(f32 *)&((HW_VOICE *)voicePtr)->env[8] = ((HW_VOICE *)voicePtr)->curLevel;
    *(u16 *)&((HW_VOICE *)voicePtr)->env[12] = *(u16 *)&((HW_VOICE *)voicePtr)->adsr[8];
}
