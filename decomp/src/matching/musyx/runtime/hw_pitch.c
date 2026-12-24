/* MATCHING TIER-1 GROUP TU (5 fns): salCalcVolume + sndGetPitch + hwScaleSemitone + hwPitchLookup + hwTruncF64
   union 0x40025b20..0x400260cc (1452 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): salCalcVolume --- */
/* @rodata_f64 0x41f0000000000000=kRodata_hw_vol_pan_span_gains_calc_two32_f64,kSalCalcVolume_TwoPow32A,kSalCalcVolume_TwoPow32B,kSalCalcVolume_TwoPow32C,kSalCalcVolume_TwoPow32D,kSalCalcVolume_TwoPow32E */
/* @rodata_f32 0x37800000=kRodata_hw_vol_pan_span_gains_calc_1p52588eneg_05_f32,kRodata_hw_vol_pan_span_gains_calc_1p52588eneg_05_f32_b 0x3f800000=kSalCalcVolume_UnityGain,kRodata_hw_vol_pan_span_gains_calc_one_f32 0x34800000=kSalCalcVolume_InvTwoPow22 0x3f3538ef=kSalCalcVolume_SurroundAtten,kRodata_hw_vol_pan_span_gains_calc_0p7079_f32 0xbf3538ef=kRodata_hw_vol_pan_span_gains_calc_neg_0p7079_f32 0x46fffe00=kRodata_hw_vol_pan_span_gains_calc_32767_f32,kRodata_hw_vol_pan_span_gains_calc_32767_f32_b */


extern f32 msx_hw_pitch_tab[];
extern f32 audio_pan_gain_lookup_table[];

extern f32 snd_pitch_float_table[];
extern f32 snd_pitch_float_table_first[];
extern s32 mix_tscale_den_w;
extern f64 kHwTruncF64_TwoPow31;
extern f64 kHwTruncF64_TwoPow32;

static __inline__ f32 lookup_vol(u32 v) {
  u32 hi;
  f32 t;
  if (v > 0x7F0000) {
    v = 0x7F0000;
  }
  hi = v >> 16;
  t = (f32)(v & 0xFFFF) * F5_INV_FX16_F;
  return (1.0f - t) * msx_hw_pitch_tab[hi] + t * msx_hw_pitch_tab[hi + 1];
}

void salCalcVolume(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux) {
  f32 v;
  f32 t;
  f32 valF;
  f32 valF2;
  u32 hi;

  v = lookup_vol(vol);

  hi = span >> 22;
  t = (f32)(span & 0x3FFFFF) * 0.0000002384185791015625f;
  valF = (1.0f - t) * audio_pan_gain_lookup_table[hi] + t * audio_pan_gain_lookup_table[hi + 1];
  *outS = (s16)(s32)((v * valF) * 0.7078999876976013f * F5_S16_MAX_F);

  span = 0x800000 - span;
  if (span > 0x7FFFFF) {
    span = 0x7F0000;
  }
  hi = span >> 22;
  t = (f32)(span & 0x3FFFFF) * 0.0000002384185791015625f;
  valF2 = (1.0f - t) * audio_pan_gain_lookup_table[hi] + t * audio_pan_gain_lookup_table[hi + 1];
  v = v * valF2;

  if (pan == 0x800000) {
    *outL = (s16)(s32)(v * 0.7078999876976013f * F5_S16_MAX_F);
    *outR = (s16)(s32)(v * -0.7078999876976013f * F5_S16_MAX_F);
  } else {
    hi = pan >> 22;
    t = (f32)(pan & 0x3FFFFF) * 0.0000002384185791015625f;
    valF = (1.0f - t) * audio_pan_gain_lookup_table[hi] + t * audio_pan_gain_lookup_table[hi + 1];
    *outL = (s16)(s32)((v * valF) * F5_S16_MAX_F);

    pan = 0x800000 - pan;
    if (pan > 0x7FFFFF) {
      pan = 0x7F0000;
    }
    hi = pan >> 22;
    t = (f32)(pan & 0x3FFFFF) * 0.0000002384185791015625f;
    valF2 = (1.0f - t) * audio_pan_gain_lookup_table[hi] + t * audio_pan_gain_lookup_table[hi + 1];
    *outR = (s16)(s32)((v * valF2) * F5_S16_MAX_F);
  }

  v = lookup_vol(auxVol);
  *outAux = (s16)(s32)(v * 0.7078999876976013f * F5_S16_MAX_F);
}

/* --- member 1: sndGetPitch --- */
/* musyx: hardware.c (sndGetPitch) */
/* @rodata_f64 0x41f0000000000000=kRodata_sndGetPitch_two32_f64,kSndGetPitch_TwoPow32 */
/* @rodata_f32 0x45800000=kRodata_sndGetPitch_4096_f32 0x4f000000=kRodata_sndGetPitch_two31_f32 */


u32 sndGetPitch(u32 noteKey, u32 packedBasePitch) {
  u32 baseKey;
  f32 freq;
  if (packedBasePitch == F5_INVALID_U32) {
    packedBasePitch = 0x40005622;
  }
  noteKey &= 0xFF;
  baseKey = packedBasePitch >> 24;
  if (noteKey != baseKey) {
    freq = (f32)(packedBasePitch & 0xFFFFFF);
    if (noteKey > baseKey) {
      freq *= snd_pitch_float_table[noteKey - baseKey];
    } else {
      freq *= snd_pitch_float_table_first[baseKey - noteKey];
    }
  } else {
    freq = (f32)(packedBasePitch & 0xFFFFFF);
  }
  return (u32)((freq * 4096.0f) / (f32)mix_tscale_den_w);
}

/* --- member 2: hwScaleSemitone --- */
/* musyx: hardware.c (hwScaleSemitone, iso:hwScaleSemitone, n64_ijim) */
/* @rodata_f32 0x3f879c7d=kRodata_hwScaleSemitone_1p05946_f32 0x4f000000=kRodata_hwScaleSemitone_two31_f32 */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


u16 hwScaleSemitone(u16 val) {
  return (u16)(u32)((f32)val * 1.059463143f);
}


/* --- member 3: hwPitchLookup --- */
/* musyx: hardware.c (hwPitchLookup, iso:hwPitchLookup, n64_ijim) */
/* @rodata_f64 0x41f0000000000000=kRodata_hwPitchLookup_two32_f64 */
/* @rodata_f32 0x37800000=kRodata_hwPitchLookup_1p52588eneg_05_f32 0x3f800000=kRodata_hwPitchLookup_one_f32 */


f32 hwPitchLookup(u32 x) {
  f32 t;
  u32 hi;
  if (x > 0x7f0000) {
      x = 0x7f0000;
  }
  hi = x >> 16;
  t = (f32)(u32)(x & 0xffff) * F5_INV_FX16_F;
  return (1.0f - t) * msx_hw_pitch_tab[hi] + t * msx_hw_pitch_tab[hi + 1];
}


/* --- member 4: hwTruncF64 --- */

f64 hwTruncF64(f64 xVal) {
    f64 floorVal;
    s32 magicInt;

    if (!(xVal >= kHwTruncF64_TwoPow31)) {
        magicInt = (s32) xVal;
    } else {
        magicInt = (s32) (xVal - kHwTruncF64_TwoPow31) | 0x80000000;
    }
    floorVal = (f64) magicInt;
    if (magicInt < 0) {
        floorVal += kHwTruncF64_TwoPow32;
    }
    return floorVal;
}
