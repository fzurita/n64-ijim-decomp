/* MATCHING TIER-1 GROUP TU (6 fns): sndSin + sndRand + generic_binary_search + sndConvertMs + sndConvertTicks + sndConvert2Ms
   union 0x400291c0..0x400293bc (508 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): sndSin --- */
/* musyx: snd_service.c (sndSin, iso:sndSin, upstream_150) */


#pragma pack(push, 4)


#pragma pack(pop)


extern s16 sndSintab[1024];

extern s32 last_rnd;
extern s32 synthGetTicksPerSec();

s16 sndSin(u16 angle) {
  angle &= 0xFFF;
  if (angle < 1024) {
    return sndSintab[angle];
  }
  if (angle < 2048) {
    return sndSintab[(sizeof(sndSintab) / sizeof(u16) - 1) - (angle & (sizeof(sndSintab) / sizeof(u16) - 1))];
  }
  if (angle < 3072) {
    return (s16)-sndSintab[angle & (sizeof(sndSintab) / sizeof(u16) - 1)];
  }
  return -sndSintab[(sizeof(sndSintab) / sizeof(u16) - 1) - (angle & (sizeof(sndSintab) / sizeof(u16) - 1))];
}


/* --- member 1: sndRand --- */
/* musyx: snd_service.c (sndRand) */


u32 sndRand(void) {
    s32 nextSeedWord;

    nextSeedWord = last_rnd * 0xA8351D63;
    last_rnd = nextSeedWord;
    return ((u32) nextSeedWord >> 6) & 0xFFFF;
}

/* --- member 2: generic_binary_search --- */
/* musyx: snd_service.c (sndBSearch, iso:sndBSearch, upstream_150) */


#pragma pack(push, 4)


#pragma pack(pop)


void *sndBSearch(void *key, void *base, s32 num, s32 len, SND_COMPARE cmp) {
  long l;
  long r;
  long m;
  long c;
  void *ptr;
  if (num != 0) {
    l = 1;
    r = num;
    do {
      if ((c = cmp(key, (ptr = (void *)((size_t)base + len * ((m = (l + r) >> 1) - 1))))) == 0) {
        return ptr;
      }
      if (c < 0) {
        r = m - 1;
      } else {
        l = m + 1;
      }
    } while (l <= r);
  }
  return NULL;
}


/* --- member 3: sndConvertMs --- */
/* musyx: snd_service.c (sndConvertMs) */


void sndConvertMs(int *word_ptr)

{
  *word_ptr = *word_ptr << 8;
  return;
}

/* --- member 4: sndConvertTicks --- */
/* musyx: snd_service.c (sndConvertTicks) */


void sndConvertTicks(u32 *outTicksPtrWord, s32 svoicePtrWord) {
    *outTicksPtrWord = (u32) (((u32) (*outTicksPtrWord << 0x10) / synthGetTicksPerSec(svoicePtrWord)) * 0x3E8) >> 5;
}

/* --- member 5: sndConvert2Ms --- */
/* musyx: snd_service.c (sndConvert2Ms) */


u32 sndConvert2Ms(u32 time)

{
  return time >> 8;
}
