/* MATCHING TIER-1 GROUP TU (4 fns): voiceInitLastStarted + voiceResetLastStarted + voiceSetLastStarted + voiceIsLastStarted
   union 0x4002f4b0..0x4002f684 (468 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): voiceInitLastStarted --- */
/* musyx: synthvoice.c (voiceInitLastStarted, iso:voiceInitLastStarted, n64_150) */


#pragma pack(push, 4)


#pragma pack(pop)


extern u8 synth_last_started[3][16];
extern u8 synth_last_fxstarted[32];
void voiceInitLastStarted(void) {
  u32 i;
  u32 j;
  for (i = 0; i < 3; ++i) {
    for (j = 0; j < 16; ++j) {
      synth_last_started[i][j] = INVALID_IDX_U8;
    }
  }
  for (j = 0; j < 32; ++j) {
    synth_last_fxstarted[j] = INVALID_IDX_U8;
  }
}


/* --- member 1: voiceResetLastStarted --- */
/* musyx: synthvoice.c (voiceResetLastStarted, iso:voiceResetLastStarted, n64_150) */


void voiceResetLastStarted(struct SYNTH_VOICE *svoice) {
  u8 i;
  if ((svoice->id != F5_INVALID_U32) && (svoice->midi != MUSYX_MIDI_NONE)) {
    i = svoice->id & 0xff;
    if (svoice->midiSet == MUSYX_MIDI_NONE) {
      if (synth_last_fxstarted[i] == i) {
        synth_last_fxstarted[i] = 0xff;
      }
    } else if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
      synth_last_started[svoice->midiSet][svoice->midi] = 0xff;
    }
  }
}


/* --- member 2: voiceSetLastStarted --- */


void voiceSetLastStarted(SYNTH_VOICE *svoice)
{
  unsigned char i;
  if ((svoice->id != F5_INVALID_U32) && (svoice->midi != MUSYX_MIDI_NONE))
  {
    i = svoice->id & 0xFF;
    if (svoice->midiSet == MUSYX_MIDI_NONE)
    {
      synth_last_fxstarted[i] = i;
    }
    else
    {
      synth_last_started[svoice->midiSet][svoice->midi] = i;
    }
  }
}

/* --- member 3: voiceIsLastStarted --- */
/* musyx: synthvoice.c (voiceIsLastStarted, iso:voiceIsLastStarted, n64_150) */


u32 voiceIsLastStarted(SYNTH_VOICE *svoice) {
  u8 i;
  if (svoice->id != F5_INVALID_U32 && svoice->midi != MUSYX_MIDI_NONE) {
    i = svoice->id & 0xFF;
    if (svoice->midiSet == MUSYX_MIDI_NONE) {
      if (synth_last_fxstarted[i] == i) {
        return 1;
      }
    } else if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
      return 1;
    }
  }
  return 0;
}

