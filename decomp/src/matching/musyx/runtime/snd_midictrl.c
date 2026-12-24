/* MATCHING TIER-1 GROUP TU (23 fns): inpSetMidiCtrl14 + inpResetMidiCtrl + inpGetMidiCtrl + inpFXCopyCtrl + _GetInputValue + inpSetMidiCtrl + inpSetMidiLastNote + inpGetMidiLastNote + inpSetMidiPortState + inpGetMidiPortState + inpInit + inpGetVolume + inpGetPanning + inpGetSurPanning + inpGetPitchBend + inpGetDoppler + inpGetModulation + inpGetPedal + inpGetPortamento + inpGetPreAuxA + inpTranslateExCtrl + inpGetExCtrl + inpSetExCtrl
   union 0x400293c0..0x4002a804 (5188 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): inpSetMidiCtrl14 --- */
/* musyx: snd_midictrl.c (inpSetMidiCtrl14, inl_prev:inpSetMidiCtrl14, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


#pragma pack(push, 1)

#pragma pack(pop)
extern u8 midi_ctrl[3][16][134];
extern u8 fx_ctrl[32][134];

extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);
extern u8 midi_lastNote[8][16];
extern u8 fx_lastNote[64];
extern u8 midi_portstate[8][16];
extern u8 fx_portstate[64];

static __inline__ void _set_ctrl_raw_n64(u8 ctrl, u8 channel, u8 set, u8 value);
static __inline__ void _set_ctrl_raw_n64(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}
void inpSetMidiCtrl14(u8 ctrl, u8 channel, u8 set, u16 value) {
  if (ctrl < 64) {
    _set_ctrl_raw_n64(ctrl & 31, channel, set, value >> 7);
    _set_ctrl_raw_n64((ctrl & 31) + 32, channel, set, value & 0x7F);
  } else if (ctrl == 128 || ctrl == 129) {
    _set_ctrl_raw_n64(ctrl & 254, channel, set, value >> 7);
    _set_ctrl_raw_n64((ctrl & 254) + 1, channel, set, value & 0x7F);
  } else if (ctrl == 132 || ctrl == 133) {
    _set_ctrl_raw_n64(ctrl & 254, channel, set, value >> 7);
    _set_ctrl_raw_n64((ctrl & 254) + 1, channel, set, value & 0x7F);
  } else {
    _set_ctrl_raw_n64(ctrl, channel, set, value >> 7);
  }
}


/* --- member 1: inpResetMidiCtrl --- */
/* musyx: snd_midictrl.c (inpResetMidiCtrl, inl_prev:inpResetMidiCtrl, n64_ijim) */


static __inline__ void _set_ctrl_raw_n64_g1(u8 ctrl, u8 channel, u8 set, u8 value);
static __inline__ void _set_ctrl_raw_n64_g1(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}
void inpResetMidiCtrl(u8 ch, u8 set) {
  u32 i;
  if (set != 0xFF) {
    for (i = 0; i < 134; ++i) {
      midi_ctrl[set][ch][i] = 0;
    }
  } else {
    for (i = 0; i < 134; ++i) {
      fx_ctrl[ch][i] = 0;
    }
  }
  _set_ctrl_raw_n64_g1(7, ch, set, 0x7F);
  _set_ctrl_raw_n64_g1(10, ch, set, 0x40);
  _set_ctrl_raw_n64_g1(0x80, ch, set, 0x40);
  _set_ctrl_raw_n64_g1(0x81, ch, set, 0);
  _set_ctrl_raw_n64_g1(0x40, ch, set, 0);
  _set_ctrl_raw_n64_g1(0x41, ch, set, 0);
  _set_ctrl_raw_n64_g1(0x5B, ch, set, 0);
  _set_ctrl_raw_n64_g1(0x83, ch, set, 0);
  _set_ctrl_raw_n64_g1(0x84, ch, set, 0x40);
  _set_ctrl_raw_n64_g1(0x85, ch, set, 0);
  inpSetMidiLastNote(ch, set, 0xFF);
  inpSetMidiPortState(ch, set, 0);
}


/* --- member 2: inpGetMidiCtrl --- */
/* musyx: snd_midictrl.c (inpGetMidiCtrl, iso:inpGetMidiCtrl, n64_ijim) */


u16 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set) {
  if (set != 0xFF) {
    if (ctrl < 0x40) {
      return midi_ctrl[set][channel][ctrl & 0x1F] << 7 |
             midi_ctrl[set][channel][(ctrl & 0x1F) + 0x20];
    }
    if ((ctrl == 0x80) || (ctrl == 0x81)) {
      return midi_ctrl[set][channel][ctrl & 0xFE] << 7 |
             midi_ctrl[set][channel][(ctrl & 0xFE) + 1];
    }
    if ((ctrl == 0x84) || (ctrl == 0x85)) {
      return midi_ctrl[set][channel][ctrl & 0xFE] << 7 |
             midi_ctrl[set][channel][(ctrl & 0xFE) + 1];
    }
    if (ctrl < 0x46) {
      return midi_ctrl[set][channel][ctrl] < 0x40 ? 0 : MASK_14BIT;
    }
    if (ctrl >= 0x60 && ctrl < 0x66) {
      return 0;
    }
    return midi_ctrl[set][channel][ctrl] << 7;
  }
  if (ctrl < 0x40) {
    return fx_ctrl[channel][ctrl & 0x1F] << 7 | fx_ctrl[channel][(ctrl & 0x1F) + 0x20];
  }
  if ((ctrl == 0x80) || (ctrl == 0x81)) {
    return fx_ctrl[channel][ctrl & 0xFE] << 7 | fx_ctrl[channel][(ctrl & 0xFE) + 1];
  }
  if ((ctrl == 0x84) || (ctrl == 0x85)) {
    return fx_ctrl[channel][ctrl & 0xFE] << 7 | fx_ctrl[channel][(ctrl & 0xFE) + 1];
  }
  if (ctrl < 0x46) {
    return fx_ctrl[channel][ctrl] < 0x40 ? 0 : MASK_14BIT;
  }
  if (ctrl >= 0x60 && ctrl < 0x66) {
    return 0;
  }
  return fx_ctrl[channel][ctrl] << 7;
}


/* --- member 3: inpFXCopyCtrl --- */
/* musyx: snd_midictrl.c (inpFXCopyCtrl, iso:inpFXCopyCtrl, n64_150) */


#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


#pragma pack(push, 1)

#pragma pack(pop)
void inpFXCopyCtrl(u8 ctrl, SYNTH_VOICE *dvoice, SYNTH_VOICE *svoice) {
  u8 di;
  u8 si;
  di = dvoice->id;
  si = svoice->id;
  if (ctrl < 64) {
    fx_ctrl[di][ctrl & 31] = fx_ctrl[si][ctrl & 31];
    fx_ctrl[di][(ctrl & 31) + 32] = fx_ctrl[si][(ctrl & 31) + 32];
  } else if (ctrl == 128 || ctrl == 129) {
    fx_ctrl[di][ctrl & 254] = fx_ctrl[si][ctrl & 254];
    fx_ctrl[di][(ctrl & 254) + 1] = fx_ctrl[si][(ctrl & 254) + 1];
  } else if (ctrl == 132 || ctrl == 133) {
    fx_ctrl[di][ctrl & 254] = fx_ctrl[si][ctrl & 254];
    fx_ctrl[di][(ctrl & 254) + 1] = fx_ctrl[si][(ctrl & 254) + 1];
  } else {
    fx_ctrl[di][ctrl] = fx_ctrl[si][ctrl];
  }
}


/* --- member 4: _GetInputValue --- */


u16 _GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *inp) {
    u32 i;
    u32 value;
    s32 vtmp;
    u8 ctrl;
    s32 tmp;
    CTRL_SOURCE *src;

    vtmp = 0;
    i = 0;
    value = 0;
    for (; i < inp->numSource; ++i) {
        src = &inp->source[i];
            ctrl = src->midiCtrl;
            if (ctrl == 0x80 || ctrl == 1 || ctrl == 10 || ctrl == 0xA0 || ctrl == 0xA1 || ctrl == 0x83 || ctrl == 0x84) {
                switch (ctrl) {
                case MIDI_INT_CTRL_LFO1:
                    tmp = svoice->lfo[0].value << 1;
                    break;
                case MIDI_INT_CTRL_LFO2:
                    tmp = svoice->lfo[1].value << 1;
                    break;
                default:
                    tmp = inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) - 0x2000;
                    break;
                }
                tmp = (tmp * src->scale) >> 8;
                tmp = tmp < -0x2000 ? (tmp = -0x2000) : tmp > 0x1FFF ? 0x1FFF : tmp;
                switch (src->combine) {
                case CTRL_COMBINE_SET:
                    vtmp = tmp;
                    break;
                case CTRL_COMBINE_ADD:
                    {
                        s32 d = tmp - 0x2000;
                        vtmp = value + d;
                    }
                    vtmp = vtmp < -0x2000 ? -0x2000 : vtmp > 0x1FFF ? 0x1FFF : vtmp;
                    break;
                case CTRL_COMBINE_MUL:
                    vtmp = (s32)((value - 0x2000) * tmp) >> 13;
                    vtmp = vtmp < -0x2000 ? -0x2000 : vtmp > 0x1FFF ? 0x1FFF : vtmp;
                    break;
                }
                value = vtmp + 0x2000;
            } else {
                tmp = (inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) * src->scale) >> 8;
                if (tmp > MASK_14BIT) {
                    tmp = MASK_14BIT;
                }
                switch (src->combine) {
                case CTRL_COMBINE_SET:
                    value = tmp;
                    break;
                case CTRL_COMBINE_ADD:
                    value += tmp;
                    if (value > MASK_14BIT) {
                        value = MASK_14BIT;
                    }
                    break;
                case CTRL_COMBINE_MUL:
                    value = (value * tmp) >> 14;
                    if (value > MASK_14BIT) {
                        value = MASK_14BIT;
                    }
                    break;
                }
            }
    }
    return value;
}

/* --- member 5: inpSetMidiCtrl --- */
/* musyx: snd_midictrl.c (inpSetMidiCtrl, iso:inpSetMidiCtrl, n64_ijim) */


void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}


/* --- member 6: inpSetMidiLastNote --- */
/* musyx: snd_midictrl.c (inpSetMidiLastNote, iso:inpSetMidiLastNote, upstream_150) */


void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key) {
  if (midiSet != MUSYX_MIDI_NONE) {
    midi_lastNote[midiSet][midi] = key;
  } else {
    fx_lastNote[midi] = key;
  }
}


/* --- member 7: inpGetMidiLastNote --- */
/* musyx: snd_midictrl.c (inpGetMidiLastNote, iso:inpGetMidiLastNote, upstream_150) */


u8 inpGetMidiLastNote(u8 midi, u8 midiSet) {
  if (midiSet != MUSYX_MIDI_NONE) {
    return midi_lastNote[midiSet][midi];
  }
  return fx_lastNote[midi];
}


/* --- member 8: inpSetMidiPortState --- */
/* musyx: snd_midictrl.c (inpSetMidiPortState) */
/* musyx: snd_midictrl.c (inpSetMidiPortState, iso:inpSetMidiPortState, upstream_150) */


void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state) {
  if (midiSet != MUSYX_MIDI_NONE) {
    midi_portstate[midiSet][midi] = state;
  } else {
    fx_portstate[midi] = state;
  }
}


/* --- member 9: inpGetMidiPortState --- */
/* musyx: snd_midictrl.c (inpGetMidiPortState) */
/* musyx: snd_midictrl.c (inpGetMidiPortState, iso:inpGetMidiPortState, upstream_150) */


u8 inpGetMidiPortState(u8 midi, u8 midiSet) {
  if (midiSet != MUSYX_MIDI_NONE) {
    return midi_portstate[midiSet][midi];
  }
  return fx_portstate[midi];
}


/* --- member 10: inpInit --- */
/* musyx: snd_midictrl.c (inpInit, iso:inpInit, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


#pragma pack(push, 1)

#pragma pack(pop)
void inpInit(SYNTH_VOICE *svoice) {
  svoice->inpVolume.source[0].midiCtrl = 7;
  svoice->inpVolume.source[0].combine = 0;
  svoice->inpVolume.source[0].scale = 0x100;
  svoice->inpVolume.numSource = 1;
  svoice->inpPanning.source[0].midiCtrl = 10;
  svoice->inpPanning.source[0].combine = 0;
  svoice->inpPanning.source[0].scale = 0x100;
  svoice->inpPanning.numSource = 1;
  svoice->inpSurroundPanning.source[0].midiCtrl = 0x83;
  svoice->inpSurroundPanning.source[0].combine = 0;
  svoice->inpSurroundPanning.source[0].scale = 0x100;
  svoice->inpSurroundPanning.numSource = 1;
  svoice->inpPitchBend.source[0].midiCtrl = 0x80;
  svoice->inpPitchBend.source[0].combine = 0;
  svoice->inpPitchBend.source[0].scale = 0x100;
  svoice->inpPitchBend.numSource = 1;
  svoice->inpModulation.source[0].midiCtrl = 1;
  svoice->inpModulation.source[0].combine = 0;
  svoice->inpModulation.source[0].scale = 0x100;
  svoice->inpModulation.numSource = 1;
  svoice->inpPedal.source[0].midiCtrl = 0x40;
  svoice->inpPedal.source[0].combine = 0;
  svoice->inpPedal.source[0].scale = 0x100;
  svoice->inpPedal.numSource = 1;
  svoice->inpPortamento.source[0].midiCtrl = 0x41;
  svoice->inpPortamento.source[0].combine = 0;
  svoice->inpPortamento.source[0].scale = 0x100;
  svoice->inpPortamento.numSource = 1;
  svoice->inpReverb.source[0].midiCtrl = 0x5B;
  svoice->inpReverb.source[0].combine = 0;
  svoice->inpReverb.source[0].scale = 0x100;
  svoice->inpReverb.numSource = 1;
  svoice->inpDoppler.source[0].midiCtrl = 0x84;
  svoice->inpDoppler.source[0].combine = 0;
  svoice->inpDoppler.source[0].scale = 0x100;
  svoice->inpDoppler.numSource = 1;
}


/* --- member 11: inpGetVolume --- */
/* musyx: snd_midictrl.c (inpGetVolume) */

#ifdef PC_PORT
/* Retail MIPS code relied on $v0 from _GetInputValue surviving a void return (callers in
 * synth.c / synthmacros.c declare these returning s32/u32); on x86-64 a void epilogue is
 * UB and lets -O2 clobber %eax, so return the s32 value explicitly. */
s32 inpGetVolume(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpVolume);
}
#else
void inpGetVolume(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpVolume);
  return;
}
#endif

/* --- member 12: inpGetPanning --- */
/* musyx: snd_midictrl.c (inpGetPanning) */

#ifdef PC_PORT
/* Return _GetInputValue explicitly on x86-64 (see inpGetVolume comment). */
s32 inpGetPanning(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpPanning);
}
#else
void inpGetPanning(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpPanning);
  return;
}
#endif

/* --- member 13: inpGetSurPanning --- */
/* musyx: snd_midictrl.c (inpGetSurPanning) */

#ifdef PC_PORT
/* Return _GetInputValue explicitly on x86-64 (see inpGetVolume comment). */
s32 inpGetSurPanning(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpSurroundPanning);
}
#else
void inpGetSurPanning(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpSurroundPanning);
  return;
}
#endif

/* --- member 14: inpGetPitchBend --- */
/* musyx: snd_midictrl.c (inpGetPitchBend) */

#ifdef PC_PORT
/* Return _GetInputValue explicitly on x86-64 (see inpGetVolume comment). */
s32 inpGetPitchBend(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpPitchBend);
}
#else
void inpGetPitchBend(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpPitchBend);
  return;
}
#endif

/* --- member 15: inpGetDoppler --- */
/* musyx: snd_midictrl.c (inpGetDoppler) */

#ifdef PC_PORT
/* Return _GetInputValue explicitly on x86-64 (see inpGetVolume comment). */
s32 inpGetDoppler(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpDoppler);
}
#else
void inpGetDoppler(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpDoppler);
  return;
}
#endif

/* --- member 16: inpGetModulation --- */
/* musyx: snd_midictrl.c (inpGetModulation) */

#ifdef PC_PORT
/* Return _GetInputValue explicitly on x86-64 (see inpGetVolume comment). */
s32 inpGetModulation(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpModulation);
}
#else
void inpGetModulation(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpModulation);
  return;
}
#endif

/* --- member 17: inpGetPedal --- */
/* musyx: snd_midictrl.c (inpGetPedal) */

#ifdef PC_PORT
/* Return _GetInputValue explicitly on x86-64 (see inpGetVolume comment). */
s32 inpGetPedal(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpPedal);
}
#else
void inpGetPedal(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpPedal);
  return;
}
#endif

/* --- member 18: inpGetPortamento --- */
/* musyx: snd_midictrl.c (inpGetPortamento) */

#ifdef PC_PORT
/* Return _GetInputValue explicitly on x86-64 (see inpGetVolume comment). */
s32 inpGetPortamento(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpPortamento);
}
#else
void inpGetPortamento(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpPortamento);
  return;
}
#endif

/* --- member 19: inpGetPreAuxA --- */
/* musyx: snd_midictrl.c (inpGetPreAuxA) */

#ifdef PC_PORT
/* Return _GetInputValue explicitly on x86-64 (see inpGetVolume comment). */
s32 inpGetPreAuxA(SYNTH_VOICE *svoice)
{
  return _GetInputValue(svoice, &svoice->inpReverb);
}
#else
void inpGetPreAuxA(SYNTH_VOICE *svoice)

{
  _GetInputValue(svoice, &svoice->inpReverb);
  return;
}
#endif

/* --- member 20: inpTranslateExCtrl --- */
/* musyx: snd_midictrl.c (inpTranslateExCtrl) */


s32 inpTranslateExCtrl(s32 midiCtrlByteValue) {
    s32 translatedCtrl;

    translatedCtrl = midiCtrlByteValue & 0xFF;
    switch (translatedCtrl) {
    case MIDI_EX_CTRL_PITCHBEND:
        translatedCtrl = 0x80;
        break;
    case MIDI_EX_CTRL_AFTERTOUCH:
        translatedCtrl = 0x82;
        break;
    case MIDI_EX_CTRL_LFO1:
        translatedCtrl = 0xA0;
        break;
    case MIDI_EX_CTRL_LFO2:
        translatedCtrl = 0xA1;
        break;
    case MIDI_EX_CTRL_SURROUND_PAN:
        translatedCtrl = 0x83;
        break;
    case MIDI_EX_CTRL_DOPPLER:
        translatedCtrl = 0x84;
        break;
    }
    return translatedCtrl;
}

/* --- member 21: inpGetExCtrl --- */
/* musyx: snd_midictrl.c (inpGetExCtrl, inl_prev:inpGetExCtrl, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


#pragma pack(push, 1)

#pragma pack(pop)
static __inline__ u8 _inpTranslateExCtrl_inl(u8 ctrl);
static __inline__ u8 _inpTranslateExCtrl_inl(u8 ctrl) {
  switch (ctrl) {
  case MIDI_EX_CTRL_PITCHBEND:
    ctrl = 0x80;
    break;
  case MIDI_EX_CTRL_AFTERTOUCH:
    ctrl = 0x82;
    break;
  case MIDI_EX_CTRL_LFO1:
    ctrl = 0xa0;
    break;
  case MIDI_EX_CTRL_LFO2:
    ctrl = 0xa1;
    break;
  case MIDI_EX_CTRL_SURROUND_PAN:
    ctrl = 0x83;
    break;
  case MIDI_EX_CTRL_DOPPLER:
    ctrl = 0x84;
    break;
  }
  return ctrl;
}
u16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl) {
  u16 v;
  switch (_inpTranslateExCtrl_inl(ctrl)) {
  case MIDI_INT_CTRL_LFO1:
    v = (svoice->lfo[0].value << 1) + 0x2000;
    break;
  case MIDI_INT_CTRL_LFO2:
    v = (svoice->lfo[1].value << 1) + 0x2000;
    break;
  default:
    v = svoice->midi != MUSYX_MIDI_NONE ? inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) : 0;
    break;
  }
  return v;
}


/* --- member 22: inpSetExCtrl --- */
/* musyx: snd_midictrl.c (inpSetExCtrl, inl_prev:inpSetExCtrl, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


#pragma pack(push, 1)

#pragma pack(pop)
void inpSetExCtrl(SYNTH_VOICE *svoice, u8 ctrl, s16 v) {
  v = v < 0 ? 0 : v > MASK_14BIT ? MASK_14BIT : v;
  switch (_inpTranslateExCtrl_inl(ctrl)) {
  case MIDI_INT_CTRL_LFO2:
  case MIDI_INT_CTRL_LFO1:
    break;
  default:
    if (svoice->midi != MUSYX_MIDI_NONE) {
      inpSetMidiCtrl14(ctrl, svoice->midi, svoice->midiSet, v);
    }
    break;
  }
}

