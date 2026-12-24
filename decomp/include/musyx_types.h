/* musyx_types.h -- canonical MusyX (N64) runtime struct layouts.
 * Union-by-offset merge of every MusyX struct variant in the matched
 * store (233 functions): fields shared at identical offsets are single;
 * variant-specific real fields replace pad bytes where accessed; honest
 * u8 pad_<offset>[N] remains ONLY for bytes no variant accesses by name.
 * CTRL_SOURCE/CTRL_DEST/SYNTH_VOICE canonical = majority N64 layout
 * (s16 scale; SYNTH_VOICE 0x1B0). Legacy-B-universe (snd_service
 * preamble copies, SYNTH_VOICE 800/1032B) functions are verified per-
 * function against this header; failures revert in the lane manifest. */
#ifndef IJIM_MUSYX_TYPES_H
#define IJIM_MUSYX_TYPES_H

#include "types.h"

typedef unsigned long size_t;
typedef unsigned char bool8;
typedef unsigned int bool;
typedef u32 SND_SEQID;
typedef u32 SND_VOICEID;
typedef u32 SND_STREAMID;
typedef u16 SND_GROUPID;
typedef u16 SND_SONGID;
typedef u16 SND_FXID;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned long uintptr_t;
struct ADSR_INFO;
struct ADSR_N64;
struct ADSR_VARS;
struct ARAMInfo;
struct ARR;
struct ARR_N64;
struct CALLSTACK;
struct CHANNEL_DEFAULTS;
struct CPAT;
struct CPAT_N64;
struct CTRL_DEST;
struct CTRL_SOURCE;
struct DATA_TAB;
struct DSPADPCMblock;
struct DSPADPCMplusInfo;
struct DSPhostDPop;
struct DSPinput;
struct DSPstudioinfo;
struct DSPvoice;
struct FILTERInfo;
struct FX_DATA;
struct FX_GROUP;
struct FX_TAB;
struct GROUP_DATA;
struct GSTACK;
struct HW_STREAM_VOICE_N64;
struct HW_VOICE;
struct HW_VOICE_ADSR_N64;
struct HW_VOICE_INIT_N64;
struct HW_VOICE_N64;
struct KEYMAP;
struct LAYER;
struct LAYER_TAB;
struct MAC_MAINTAB;
struct MAC_SUBTAB;
struct MEM_DATA;
struct MIDISETUP;
struct MIDISETUP_N64;
struct MIDI_CHANNEL_SETUP;
struct MIDI_CHAN_N64;
struct MIX_CFG_N64;
struct MIX_CMD_N64;
struct MSTEP;
struct MTRACK;
struct MTRACK_DATA;
struct MTRACK_DATA_N64;
struct NOTE;
struct NOTE_DATA;
struct NOTE_N64;
struct OSTASK_N64;
struct PAGE;
struct PAGE_N64;
struct PAIR;
struct POOL_DATA;
struct PRG_STATE;
struct SAL_HOOKS_CACHE_N64;
struct SAL_HOOKS_N64;
struct SAL_HOOKS_STRM_N64;
struct SAL_PANINFO;
struct SAL_VOLINFO;
struct SAMPLE_BLK_N64;
struct SAMPLE_HEADER;
struct SAMPLE_INFO;
struct SAMPLE_INFO_N64;
struct SDIR_DATA;
struct SDIR_DATA_INTER;
struct SDIR_TAB;
struct SEQ_EVENT;
struct SEQ_INSTANCE;
struct SEQ_INST_N64;
struct SEQ_PATTERN;
struct SEQ_SECTION;
struct SEQ_STREAM;
struct SNDADPCMinfo;
struct SND_3DINFO;
struct SND_ADPCMSTREAM_INFO;
struct SND_AUX_CHORUS;
struct SND_AUX_DELAY;
struct SND_AUX_INFO;
struct SND_AUX_REVERBHI;
struct SND_AUX_REVERBSTD;
struct SND_CROSSFADE;
struct SND_CROSSFADE_N64;
struct SND_DOOR;
struct SND_EMITTER;
struct SND_FMATRIX;
struct SND_FVECTOR;
struct SND_HOOKS;
struct SND_LISTENER;
struct SND_PARAMETER;
struct SND_PARAMETER_INFO;
struct SND_PLAYBACKINFO;
struct SND_PLAYPARA;
struct SND_PLAYPARA_N64;
struct SND_ROOM;
struct SND_SEQVOLDEF;
struct SND_STUDIO_INPUT;
struct STREAM_BLK_N64;
struct STREAM_INFO;
struct STREAM_SLOT_N64;
struct STREAM_SPLIT_OUT;
struct STUDIO_HALF;
struct STUDIO_IN_N64;
struct STUDIO_OBJ_N64;
struct STUDIO_VOL_N64;
struct STUD_INFO;
struct SYNTHMasterFader;
struct SYNTHMasterFader_n64;
struct SYNTH_INFO_N64;
struct SYNTH_JOBTAB;
struct SYNTH_LFO;
struct SYNTH_QUEUE;
struct SYNTH_ROOTLIST;
struct SYNTH_VOICE;
struct SYNTH_VOICELIST;
struct SynthInfo;
struct TENTRY;
struct TENTRY_N64;
struct TICKS;
struct TRACK;
struct TRACK_N64;
struct VID_LIST;
struct VOICE_REC;
struct VOICE_RT_ENTRY;
struct VOICE_SUB;
struct VSampleInfo;
struct _PB;
struct _PBADDR;
struct _PBADPCM;
struct _PBADPCMLOOP;
struct _PBDPOP;
struct _PBFIR;
struct _PBITD;
struct _PBMIX;
struct _PBSRC;
struct _PBUPDATE;
struct _PBVE;
struct _SND_CHORUS_SRCINFO;
struct _SND_CHORUS_WORK;
struct _SND_REVHI_DELAYLINE;
struct _SND_REVHI_WORK;
struct _SND_REVSTD_DELAYLINE;
struct _SND_REVSTD_WORK;
struct _SPB;
struct synthITDInfo;

typedef void* (*ARAMUploadCallback)(u32, u32);
typedef void (*DAEMON_FN_N64)(void *);
typedef u32 (*HW_STRM_CB_N64)(s16 *, u32, s16 *, u32, u32);
typedef void (*SND_AUX_CALLBACK)(u8 reason, struct SND_AUX_INFO* info, void* user);
typedef s32 (*SND_COMPARE)(void*, void*);
typedef void (*SND_MESSAGE_CALLBACK)(u32, u32);
typedef void* (*SND_S3D_OCCLUSION_CALLBACK)(struct SND_EMITTER* emitter, const struct SND_FVECTOR* listenerPos, const struct SND_FVECTOR* listenerHeading, const struct SND_FVECTOR* listenerUp, const struct SND_FVECTOR* emitterPos, const struct SND_FVECTOR* emitterHeading, f32* volOcclusionFactor, f32* frqOcclusionFactor);
typedef void (*SND_SOME_CALLBACK)();
typedef u32 (*SND_STREAM_UPDATE_CALLBACK)(void* buffer1, u32 len1, void* buffer2, u32 len2, u32 user);
typedef void (*STRM_CB_N64)(void);
typedef void (*SYNTH_MESSAGE_CALLBACK)(u32, s32);

typedef enum { MAC_STATE_RUNNABLE = 0, MAC_STATE_YIELDED, MAC_STATE_STOPPED } MAC_STATE;
typedef enum { SND_OUTPUTMODE_MONO = 0, SND_OUTPUTMODE_STEREO, SND_OUTPUTMODE_SURROUND } SND_OUTPUTMODE;
typedef enum { SND_STUDIO_TYPE_STD = 0, SND_STUDIO_TYPE_DPL2, SND_STUDIO_TYPE_RESERVED1, SND_STUDIO_TYPE_RESERVED2 } SND_STUDIO_TYPE;
typedef enum { SYNTH_JOBTYPE_LOW = 0, SYNTH_JOBTYPE_ZERO = 1, SYNTH_JOBTYPE_EVENT = 2 } SYNTH_JOBTYPE;

/* N64 MusyX runtime state & bytecode enums */
typedef enum HW_ADSR_STATE {
    HW_ADSR_ATTACK  = 0,
    HW_ADSR_DECAY   = 1,
    HW_ADSR_SUSTAIN = 2,
    HW_ADSR_RELEASE = 3
} HW_ADSR_STATE;

typedef enum HW_DAEMON_MSG {
    HW_DAEMON_MSG_AI_DMA = 1,
    HW_DAEMON_MSG_EXIT   = 0xFF
} HW_DAEMON_MSG;

typedef enum SND_COMP_TYPE {
    SND_COMP_PCM16 = 0,
    SND_COMP_ADPCM = 3
} SND_COMP_TYPE;

typedef enum SND_DATA_TYPE {
    SND_DATA_MACRO  = 0,
    SND_DATA_SAMPLE = 1,
    SND_DATA_KEYMAP = 2,
    SND_DATA_LAYER  = 3,
    SND_DATA_CURVE  = 4
} SND_DATA_TYPE;

typedef enum SEQ_TRACK_CMD {
    SEQ_TRACK_LOOP = 0xFFFE,
    SEQ_TRACK_END  = 0xFFFF
} SEQ_TRACK_CMD;

typedef enum SEQ_VOL_MODE {
    SEQ_VOL_MODE_NORMAL = 0,
    SEQ_VOL_MODE_STOP   = 1,
    SEQ_VOL_MODE_PAUSE  = 2,
    SEQ_VOL_MODE_MUTE   = 3
} SEQ_VOL_MODE;

typedef enum MIDI_INT_CTRL {
    MIDI_INT_CTRL_PITCHBEND    = 0x80,
    MIDI_INT_CTRL_AFTERTOUCH   = 0x82,
    MIDI_INT_CTRL_SURROUND_PAN = 0x83,
    MIDI_INT_CTRL_DOPPLER      = 0x84,
    MIDI_INT_CTRL_LFO1         = 0xA0,
    MIDI_INT_CTRL_LFO2         = 0xA1
} MIDI_INT_CTRL;

typedef enum CTRL_COMBINE_MODE {
    CTRL_COMBINE_SET = 0,
    CTRL_COMBINE_ADD = 1,
    CTRL_COMBINE_MUL = 2
} CTRL_COMBINE_MODE;

typedef enum MIDI_EX_CTRL {
    MIDI_EX_CTRL_PITCHBEND    = 0x80,
    MIDI_EX_CTRL_AFTERTOUCH   = 0x81,
    MIDI_EX_CTRL_LFO1         = 0x82,
    MIDI_EX_CTRL_LFO2         = 0x83,
    MIDI_EX_CTRL_SURROUND_PAN = 0x84,
    MIDI_EX_CTRL_DOPPLER      = 0x85
} MIDI_EX_CTRL;

typedef enum STREAM_SLOT_STATE {
    STREAM_STATE_IDLE     = 0,
    STREAM_STATE_STARTING = 1,
    STREAM_STATE_PLAYING  = 2,
    STREAM_STATE_STOPPING = 3
} STREAM_SLOT_STATE;

typedef enum SND_ID_TYPE {
    SND_ID_MACRO  = 0x0000,
    SND_ID_KEYMAP = 0x4000,
    SND_ID_LAYER  = 0x8000
} SND_ID_TYPE;

typedef enum SND_VOLGROUP_SPECIAL {
    SND_VOLGROUP_USER_MUSIC    = 0xFA,
    SND_VOLGROUP_USER_FX       = 0xFB,
    SND_VOLGROUP_ALL_USER      = 0xFC,
    SND_VOLGROUP_DEFAULT_MUSIC = 0xFD,
    SND_VOLGROUP_DEFAULT_FX    = 0xFE,
    SND_VOLGROUP_ALL_DEFAULT   = 0xFF
} SND_VOLGROUP_SPECIAL;

typedef enum MAC_SAMPLE_OFFSET_MODE {
    MAC_SMP_OFF_FIXED   = 0,
    MAC_SMP_OFF_INV_VEL = 1,
    MAC_SMP_OFF_VEL     = 2
} MAC_SAMPLE_OFFSET_MODE;

typedef enum MAC_VAR_OP {
    MAC_VAR_OP_ADD     = 0,
    MAC_VAR_OP_SUB     = 1,
    MAC_VAR_OP_MUL     = 2,
    MAC_VAR_OP_DIV     = 3,
    MAC_VAR_OP_ADD_IMM = 4
} MAC_VAR_OP;

typedef enum MAC_VAR_CMP {
    MAC_VAR_CMP_EQ = 0,
    MAC_VAR_CMP_LT = 1
} MAC_VAR_CMP;

typedef enum MAC_PORTAMENTO_MODE {
    MAC_PORTAMENTO_OFF = 0,
    MAC_PORTAMENTO_ON  = 1
} MAC_PORTAMENTO_MODE;

typedef enum MAC_CMD {
    MAC_CMD_END                 = 0x00,
    MAC_CMD_STOP                = 0x01,
    MAC_CMD_SPLIT_KEY           = 0x02,
    MAC_CMD_SPLIT_VEL           = 0x03,
    MAC_CMD_WAIT_TICKS          = 0x04,
    MAC_CMD_LOOP                = 0x05,
    MAC_CMD_GOSUB               = 0x06,
    MAC_CMD_WAIT_MS             = 0x07,
    MAC_CMD_PLAY_MACRO          = 0x08,
    MAC_CMD_SEND_KEYOFF         = 0x09,
    MAC_CMD_SPLIT_MOD           = 0x0A,
    MAC_CMD_KEY_PANNING         = 0x0B,
    MAC_CMD_SET_ADSR            = 0x0C,
    MAC_CMD_SCALE_VOLUME        = 0x0D,
    MAC_CMD_PANNING             = 0x0E,
    MAC_CMD_ENVELOPE            = 0x0F,
    MAC_CMD_START_SAMPLE        = 0x10,
    MAC_CMD_STOP_SAMPLE         = 0x11,
    MAC_CMD_KEYOFF              = 0x12,
    MAC_CMD_SPLIT_RND           = 0x13,
    MAC_CMD_FADE_IN             = 0x14,
    MAC_CMD_SPANNING            = 0x15,
    MAC_CMD_RANDOM_KEY          = 0x17,
    MAC_CMD_ADD_KEY             = 0x18,
    MAC_CMD_SET_KEY             = 0x19,
    MAC_CMD_LAST_KEY            = 0x1A,
    MAC_CMD_PORTAMENTO          = 0x1B,
    MAC_CMD_VIBRATO             = 0x1C,
    MAC_CMD_PITCH_SWEEP1        = 0x1D,
    MAC_CMD_PITCH_SWEEP2        = 0x1E,
    MAC_CMD_SET_PITCH           = 0x1F,
    MAC_CMD_TRAP_EVENT          = 0x28,
    MAC_CMD_UNTRAP_EVENT        = 0x29,
    MAC_CMD_ADD_AGE_COUNT       = 0x30,
    MAC_CMD_SET_AGE_COUNT       = 0x31,
    MAC_CMD_SEND_FLAG           = 0x32,
    MAC_CMD_PITCH_WHEEL_RANGE   = 0x33,
    MAC_CMD_SCALE_REVERB        = 0x34,
    MAC_CMD_PITCH_WHEEL_SELECT  = 0x35,
    MAC_CMD_SET_PRIORITY        = 0x36,
    MAC_CMD_ADD_PRIORITY        = 0x37,
    MAC_CMD_AGE_COUNT_SPEED     = 0x38,
    MAC_CMD_AGE_COUNT_VEL       = 0x39,
    MAC_CMD_ADD_CTRL_VOLUME     = 0x40,
    MAC_CMD_ADD_CTRL_PANNING    = 0x41,
    MAC_CMD_ADD_CTRL_PITCHBEND  = 0x42,
    MAC_CMD_ADD_CTRL_MODULATION = 0x43,
    MAC_CMD_ADD_CTRL_PEDAL      = 0x44,
    MAC_CMD_ADD_CTRL_PORTAMENTO = 0x45,
    MAC_CMD_ADD_CTRL_REVERB     = 0x46,
    MAC_CMD_ADD_CTRL_SPANNING   = 0x47,
    MAC_CMD_ADD_CTRL_DOPPLER    = 0x48,
    MAC_CMD_SETUP_LFO           = 0x50,
    MAC_CMD_ADD_VARS            = 0x60,
    MAC_CMD_SUB_VARS            = 0x61,
    MAC_CMD_MUL_VARS            = 0x62,
    MAC_CMD_DIV_VARS            = 0x63,
    MAC_CMD_ADD_VAR_IMM         = 0x64,
    MAC_CMD_SET_VAR             = 0x65,
    MAC_CMD_IF_VAR_EQ           = 0x70,
    MAC_CMD_IF_VAR_LT           = 0x71
} MAC_CMD;


typedef struct ADSR_INFO {
  union ai_data {
      struct {
          s32 atime;
          s32 dtime;
          u16 slevel;
          u16 rtime;
          s32 ascale;
          s32 dscale;
      }
      dls; struct {
          u16 atime;
          u16 dtime;
          u16 slevel;
          u16 rtime;
      } linear;
  } data;
} ADSR_INFO;

typedef struct ADSR_N64 {
  u16 atime;
  u16 dtime;
  u16 slevel;
  u16 rtime;
} ADSR_N64;

typedef struct ADSR_VARS {
  u8 mode;
  u8 state;
  u8 pad_04[2];
  u32 cnt;
  s32 currentVolume;
  s32 currentIndex;
  s32 currentDelta;
  union data {
      struct _dls {
          u32 aTime;
          u32 dTime;
          u16 sLevel;
          u32 rTime;
          u16 cutOff;
          u8 aMode;
      }
      dls; struct _linear {
          u32 aTime;
          u32 dTime;
          u16 sLevel;
          u32 rTime;
      } linear;
  } data;
} ADSR_VARS;

typedef struct ARAMInfo {
  u32 aramBase;
  u32 aramTop;
  u32 aramWrite;
} ARAMInfo;

typedef struct ARR {
  u32 tTab;
  u32 pTab;
  u32 tmTab;
  u32 mTrack;
  u32 info;
  u32 loopPoint[16];
  u32 tsTab;
} ARR;

typedef struct ARR_N64 {
  u32 tTab;
  u32 pTab;
  u32 tmTab;
  u32 mTrack;
  u32 info;
  u32 loopPoint;
} ARR_N64;

typedef struct CHANNEL_DEFAULTS {
  u8 pbRange;
} CHANNEL_DEFAULTS;

typedef struct CPAT_N64 {
  s32 lTime;
  s32 baseTime;
  u32 curTime;
  F5Ptr32 addr;
  F5Ptr32 pbAddr;
  F5Ptr32 modAddr;
  u16 pbVal;
  u16 modVal;
  u32 pbTime;
  u32 modTime;
  u8 midi;
  s8 velocityAdd;
  s8 transpose;
  u8 track;
} CPAT_N64;

typedef struct CTRL_SOURCE {
  u8 midiCtrl;
  u8 combine;
  s16 scale;
} CTRL_SOURCE;

typedef struct DATA_TAB {
  u32 data;
  u16 id;
  u16 refCount;
} DATA_TAB;

typedef struct DSPADPCMblock {
  signed short Y0;
  signed short Y1;
  unsigned char PS;
  unsigned char reserved;
} DSPADPCMblock;

typedef struct DSPhostDPop {
  s32 l;
  s32 r;
  s32 s;
  s32 lA;
  s32 rA;
  s32 sA;
  s32 lB;
  s32 rB;
  s32 sB;
} DSPhostDPop;

typedef struct FILTERInfo {
  u8 on;
  u8 pad_02[1];
  u16 coefA;
  u16 coefB;
} FILTERInfo;

typedef struct FX_TAB {
  u16 id;
  u16 macro;
  u8 maxVoices;
  u8 priority;
  u8 volume;
  u8 panning;
  u8 key;
  u8 vGroup;
} FX_TAB;

typedef struct GROUP_DATA {
  u32 nextOff;
  u16 id;
  u16 type;
  u32 macroOff;
  u32 sampleOff;
  u32 curveOff;
  u32 keymapOff;
  u32 layerOff;
  union {
      struct fx {
          u32 tableOff;
      }
      fx; struct song {
          u32 normpageOff;
          u32 drumpageOff;
          u32 midiSetupOff;
      } song;
  } data;
} GROUP_DATA;


typedef struct HW_STREAM_VOICE_N64 {
  u8 active;
  u8 pad_01[3];
  F5Ptr32 cb; /* fnptr: u32 (*)(s16 *, u32, s16 *, u32, u32) */
  u32 buf;
  u32 len;
  u32 lastPos;
  u32 user;
} HW_STREAM_VOICE_N64;

typedef struct HW_VOICE {
  f64 pos;
  u8 active;
  u8 keyOn;
  u16 flags;
  u32 curOff;
  u32 startOff;
  s16 old[4];
  u8 adsr[0x26 - 0x1C];
  u16 pitch;
  u32 addr;
  u32 length;
  u32 loopStart;
  u32 loopLength;
  u32 loopMode;
  s16 new[4];
  f32 curLevel;
  u8 env[0x57 - 0x48];
  u8 compType;
  u8 channel;
  u8 mask_studio;
  u8 studio;
  u8 next_in_studio;
  u8 prev_in_studio;
  u8 pad5D[3];
} HW_VOICE;

typedef struct HW_VOICE_ADSR_N64 {
  f64 pos;
  u8 active;
  u8 keyOn;
  u16 flags;
  u32 curOff;
  u32 startOff;
  u32 pad14[2];
  u16 atime;
  u16 dtime;
  f32 slevel;
  u16 rtime;
  u16 pitch;
  u8 pad28[4];
  u32 length;
  u32 loopStart;
  u32 loopLength;
  u32 loopMode;
  u8 pad3c[8];
  f32 curLevel;
  u32 envPos;
  f32 envTarget;
  f32 envStart;
  u16 envTime;
  u8 envState;
  u8 pad57;
  u32 pad58[2];
} HW_VOICE_ADSR_N64;

typedef struct HW_VOICE_INIT_N64 {
  f64 pos;
  u8 active;
  u8 keyOn;
  u16 flags;
  u32 curOff;
  u32 startOff;
  u32 pad14[2];
  u16 atime;
  u16 dtime;
  f32 slevel;
  u16 rtime;
  u16 pad26;
  u32 addr;
  u32 len;
  u32 loopStart;
  u32 loopLen;
  u32 loopEnd;
  u8 pad3c[0x57 - 0x3C];
  u8 type;
  u8 pad58[0x60 - 0x58];
} HW_VOICE_INIT_N64;

typedef struct HW_VOICE_N64 {
  u8 pad_00[0x8];
  u8 active;
  u8 keyOn;
  u8 pad_0a[0x10 - 0x0A];
  u32 pos;
  u8 pad_14[0x1C - 0x14];
  u16 atime;
  u16 dtime;
  f32 slevel;
  u16 rtime;
  u16 pitch;
  u8 pad_28[0x59 - 0x28];
  u8 mask_studio;
  u8 studio;
  u8 next_in_studio;
  u8 prev_in_studio;
  u8 pad_5d[3];
} HW_VOICE_N64;

typedef struct KEYMAP {
  u16 id;
  s8 transpose;
  u8 panning;
  s16 prioOffset;
  u8 reserved[2];
} KEYMAP;


typedef struct LAYER {
  u16 id;
  u8 keyLow;
  u8 keyHigh;
  s8 transpose;
  u8 volume;
  s16 prioOffset;
  u8 panning;
  u8 reserved[3];
} LAYER;

typedef struct LAYER_TAB {
  u32 data;
  u16 id;
  u16 num;
  u16 refCount;
  u16 reserved;
} LAYER_TAB;

typedef struct MAC_MAINTAB {
  u16 num;
  u16 subTabIndex;
} MAC_MAINTAB;

typedef struct MAC_SUBTAB {
  u32 data;
  u16 id;
  u16 refCount;
} MAC_SUBTAB;

typedef struct MIDI_CHANNEL_SETUP {
  u8 program;
  u8 volume;
  u8 panning;
  u8 reverb;
  u8 chorus;
} MIDI_CHANNEL_SETUP;

typedef struct MIDI_CHAN_N64 {
  u8 program;
  u8 volume;
  u8 panning;
  u8 reverb;
  u8 chorus;
} MIDI_CHAN_N64;

typedef struct MIX_CFG_N64 {
  u8 volL;
  u8 volR;
  u8 volB;
  u8 useIIR;
  u16 coeff[4];
} MIX_CFG_N64;

typedef struct MIX_CMD_N64 {
  u16 volL;
  u16 volL2;
  u16 volR;
  u16 volB;
  u16 coeff[4];
  u32 buf;
  u32 pad14;
} MIX_CMD_N64;

typedef struct MSTEP {
  u32 para[2];
} MSTEP;

typedef struct MTRACK_DATA {
  volatile u32 time;
  u32 bpm;
} MTRACK_DATA;

typedef struct MTRACK_DATA_N64 {
  u32 time;
  u32 bpm;
} MTRACK_DATA_N64;

typedef struct NOTE {
  u32 next;
  u32 prev;
  u32 id;
  s32 endTime;
  u8 section;
  u8 reserved[3];
} NOTE;

typedef struct NOTE_DATA {
  u16 time;
  u8 key;
  u8 velocity;
  u16 length;
} NOTE_DATA;


typedef struct NOTE_N64 {
  u32 next;
  u32 prev;
  u32 id;
  s32 endTime;
  s32 curLow;
  s32 curHigh;
} NOTE_N64;

typedef struct OSTASK_N64 {
  u32 type;
  u32 flags;
  u32 ucode_boot;
  u32 ucode_boot_size;
  u32 ucode;
  u32 ucode_size;
  u32 ucode_data;
  u32 ucode_data_size;
  u32 dram_stack;
  u32 dram_stack_size;
  u32 output_buff;
  u32 output_buff_size;
  u32 data_ptr;
  u32 data_size;
  u32 yield_data_ptr;
  u32 yield_data_size;
} OSTASK_N64;

typedef struct PAGE {
  u16 macro;
  u8 prio;
  u8 maxVoices;
  u8 index;
  u8 reserved;
} PAGE;

typedef struct PAGE_N64 {
  u16 macro;
  u8 prio;
  u8 maxVoices;
  u8 index;
  u8 reserved;
} PAGE_N64;

typedef struct PAIR {
  u32 dl_cmd_word_or_studio_voice_word;
  u32 dl_arg_word;
} PAIR;

typedef struct POOL_DATA {
  u32 macroOff;
  u32 curveOff;
  u32 keymapOff;
  u32 layerOff;
} POOL_DATA;

typedef struct PRG_STATE {
  u16 macId;
  u8 priority;
  u8 maxVoices;
} PRG_STATE;

typedef struct SAL_HOOKS_CACHE_N64 {
  F5Ptr32 startTask;
  u32 pad_04[2];
  F5Ptr32 frameCb;
  u32 dmaCb;
  F5Ptr32 transAddr;
  F5Ptr32 mallocFn;
  F5Ptr32 freeFn;
} SAL_HOOKS_CACHE_N64;

typedef struct SAL_HOOKS_N64 {
  F5Ptr32 startTask;
  u32 pad_04[2];
  F5Ptr32 frameCb;
  u32 dmaCb;
  F5Ptr32 transAddr;
  F5Ptr32 mallocFn;
  F5Ptr32 freeFn;
} SAL_HOOKS_N64;

typedef struct SAL_HOOKS_STRM_N64 {
  F5Ptr32 startTask;
  u32 pad_04[2];
  F5Ptr32 frameCb;
  u32 dmaCb;
  F5Ptr32 transAddr;
  F5Ptr32 mallocFn;
  F5Ptr32 freeFn;
} SAL_HOOKS_STRM_N64;

#define SAL_START_TASK(h, a) ((void (*)(void *))(u32)(h).startTask)(a)
#define SAL_FRAME_CB(h, a)   ((void (*)(void (*)(void)))(u32)(h).frameCb)(a)
#define SAL_TRANS_ADDR(h, a) ((void *(*)(void *))(u32)(h).transAddr)(a)
#define SAL_MALLOC(h, a, b)  ((void *(*)(u32, u32))(u32)(h).mallocFn)((a), (b))
#define SAL_FREE(h, a)       ((void (*)(void *))(u32)(h).freeFn)(a)

typedef struct SAL_PANINFO {
  u32 pan_i;
  u32 pan_im;
  u32 span_i;
  u32 span_im;
  u32 rpan_i;
  u32 rpan_im;
  f32 pan_f;
  f32 pan_fm;
  f32 span_f;
  f32 span_fm;
  f32 rpan_f;
  f32 rpan_fm;
} SAL_PANINFO;

typedef struct SAL_VOLINFO {
  f32 volL;
  f32 volR;
  f32 volS;
  f32 volAuxAL;
  f32 volAuxAR;
  f32 volAuxAS;
  f32 volAuxBL;
  f32 volAuxBR;
  f32 volAuxBS;
} SAL_VOLINFO;

typedef struct SAMPLE_BLK_N64 {
  u32 next;
  u32 prev;
  u32 buf;
  u32 key;
  u16 alloc_state;
  u16 pad;
} SAMPLE_BLK_N64;

typedef struct SAMPLE_HEADER {
  u32 info;
  u32 length;
  u32 loopOffset;
  u32 loopLength;
} SAMPLE_HEADER;

typedef struct SAMPLE_INFO {
  u32 info;
  u32 addr;
  u32 offset;
  u32 length;
  u32 loop;
  u32 loopLength;
  u8 compType;
  u8 pad_tail_19[3];
} SAMPLE_INFO;

typedef struct SAMPLE_INFO_N64 {
  u32 info;
  u32 addr;
  u32 offset;
  u32 length;
  u32 loop;
  u32 loopLength;
  u8 compType;
  u8 pad[0x27];
} SAMPLE_INFO_N64;


typedef struct SEQ_PATTERN {
  u32 headerLen;
  u32 pitchBend;
  u32 modulation;
  u32 noteData;
} SEQ_PATTERN;

typedef struct SEQ_STREAM {
  u32 nextAddr;
  u16 value;
  s16 nextDelta;
  u32 nextTime;
} SEQ_STREAM;

typedef struct SNDADPCMinfo {
  u16 numCoef;
  u8 initialPS;
  u8 loopPS;
  s16 loopY0;
  s16 loopY1;
  s16 coefTab[8][2];
} SNDADPCMinfo;

typedef struct SND_3DINFO {
  u8 vol;
  u8 pan;
  u8 span;
  u8 pad_04[1];
  u16 doppler;
} SND_3DINFO;

typedef struct SND_ADPCMSTREAM_INFO {
  s16 coefTab[8][2];
} SND_ADPCMSTREAM_INFO;

typedef struct SND_AUX_DELAY {
  u32 currentSize[3];
  u32 currentPos[3];
  u32 currentFeedback[3];
  u32 currentOutput[3];
  u32 left;
  u32 right;
  u32 sur;
  u32 delay[3];
  u32 feedback[3];
  u32 output[3];
} SND_AUX_DELAY;

typedef struct SND_AUX_INFO {
  union SND_AUX_DATA {
      struct SND_AUX_BUFFERUPDATE {
          u32 left;
          u32 right;
          u32 surround;
      }
      bufferUpdate; struct SND_AUX_PARAMETERUPDATE {
          u16 para[4];
      } parameterUpdate;
  } data;
} SND_AUX_INFO;

typedef struct SND_CROSSFADE {
  SND_SEQID seqId1;
  u16 time1;
  u8 pad_08[2];
  SND_SEQID seqId2;
  u16 time2;
  u8 pad_10[2];
  u32 arrfile2;
  SND_GROUPID gid2;
  SND_SONGID sid2;
  u8 vol2;
  u8 studio2;
  u8 pad_1c[2];
  u32 trackMute2[2];
  u16 speed2;
  u8 flags;
  u8 pad_tail_27[1];
} SND_CROSSFADE;

typedef struct SND_CROSSFADE_N64 {
  u32 seqId1;
  u16 time1;
  u8 pad_08[2];
  u32 seqId2;
  u16 time2;
  u8 pad_10[2];
  u32 arrfile2;
  u16 gid2;
  u16 sid2;
  u8 vol2;
  u8 studio2;
  u8 pad_1c[2];
  u32 trackMute2[2];
  u16 speed2;
  u8 flags;
  u8 pad_tail_27[1];
} SND_CROSSFADE_N64;

typedef struct SND_FMATRIX {
  f32 m[3][3];
  f32 t[3];
} SND_FMATRIX;

typedef struct SND_FVECTOR {
  f32 x;
  f32 y;
  f32 z;
} SND_FVECTOR;

typedef struct SND_HOOKS {
  F5Ptr32 malloc;
  F5Ptr32 free;
} SND_HOOKS;

typedef struct SND_PARAMETER {
  u8 ctrl;
  u8 pad_02[1];
  union _paraData {
      u8 value7;
      u16 value14;
  } paraData;
} SND_PARAMETER;

typedef struct SND_PLAYBACKINFO {
  u32 frq;
  u8 stereo;
  u8 bits;
  s8 deviceName[256];
  s8 versionText[256];
  u8 pad_tail_206[2];
} SND_PLAYBACKINFO;

typedef struct SND_SEQVOLDEF {
  u8 track;
  u8 volGroup;
} SND_SEQVOLDEF;

typedef struct SND_STUDIO_INPUT {
  u8 vol;
  u8 volA;
  u8 volB;
  u8 srcStudio;
} SND_STUDIO_INPUT;

typedef struct STREAM_BLK_N64 {
  union {
      F5Ptr32 next;
      u32 next_h;
  } next_u;
  union {
      F5Ptr32 prev;
      u32 prev_h;
  } prev_u;
  u32 start;
  u32 tag;
  u32 len;
  F5Ptr32 buf;
} STREAM_BLK_N64;

typedef struct STREAM_SLOT_N64 {
  u8 decode_buf[0x166];
  u16 frame_stride;
  u8 pad_168[0x28];
  s32 gate_val_190;
  s32 gate_val_194;
  F5Ptr32 stream_buf_ptr;
  u32 stream_buf_len;
  u8 gsm_ring_buf[0x1000];
  u16 total_frames;
  u16 frame_cursor;
  u32 decoded_samples;
  s32 decode_remaining;
  u8 decode_mq[0x18];
  u32 decode_msg_slot;
  u32 decode_stream_pos;
  u32 decode_eof_flag;
  u32 decode_error_flag;
  s32 decode_read_pos;
  s32 decode_write_pos;
  u8 decode_paused;
  u8 decode_state;
  u8 decode_mode;
  u8 pad_11df;
  u8 mq[0x18];
  u32 msgs[2];
  u8 vol;
  u8 pan;
  u8 span;
  u8 prio;
  f32 frq;
  s32 voice;
  u32 buf;
  u32 bufLen;
  volatile u8 state;
  u8 state2;
  u8 fx;
  u8 studio;
  u32 played;
  f32 totalTime;
  u32 id;
  u32 pad_1224;
} STREAM_SLOT_N64;

typedef struct STREAM_SPLIT_OUT {
  u32 ptrs[2];
  u16 lens[2];
} STREAM_SPLIT_OUT;

typedef struct STUDIO_HALF {
  u32 buf;
  s16 vol;
  u16 pad6;
} STUDIO_HALF;

typedef struct STUDIO_IN_N64 {
  u16 dur_ms;
  u16 delay_ms[8];
  u8 level[8];
  u8 count;
  u8 mix_level;
  u8 pitch_a;
  u8 pitch_b;
  u8 coeffs_on;
  u8 pad_1f;
  u16 coeff[4];
} STUDIO_IN_N64;

typedef struct STUDIO_OBJ_N64 {
  u32 buf_base;
  u32 num_samples;
  s16 count;
  s16 mix_level_q8;
  u32 delays[8];
  s16 level_q8[8];
  s16 pitch_a;
  s16 pitch_b;
  u16 coeff[4];
} STUDIO_OBJ_N64;

typedef struct STUDIO_VOL_N64 {
  u32 buf;
  s16 vol4;
  u16 pad_06;
  u32 pad_08;
  s16 volC;
  u16 pad_0e;
} STUDIO_VOL_N64;

typedef struct STUD_INFO {
  u32 buf_base;
  s32 num_samples;
} STUD_INFO;

typedef struct SYNTHMasterFader {
  f32 volume;
  f32 target;
  f32 start;
  f32 time;
  f32 deltaTime;
  u8 type;
  u8 seqMode;
  u16 pad;
  f32 pauseVol;
  u8 seqId_pad[4];
  f32 pauseTime;
  f32 pauseDeltaTime;
  u32 seqId;
} SYNTHMasterFader;

typedef struct SYNTHMasterFader_n64 {
  u32 volume;
  u32 target;
  s32 delta;
  u32 time;
  u32 seqId;
  u8 type;
  u8 seqMode;
  u16 pad_16;
  u32 pauseVol;
  u32 pauseTarget;
  s32 pauseDelta;
  u32 pauseTime;
} SYNTHMasterFader_n64;

typedef struct SYNTH_INFO_N64 {
  u32 mixFrq;
  u8 initialized;
  u8 studioNum;
  u8 pad[2];
} SYNTH_INFO_N64;

typedef struct SYNTH_LFO {
  u32 time;
  u32 period;
  s16 value;
  s16 lastValue;
} SYNTH_LFO;

typedef struct SYNTH_QUEUE {
  u32 next;
  u32 prev;
  u8 voice;
  u8 jobTabIndex;
  u8 pad_tail_0a[2];
} SYNTH_QUEUE;

typedef struct SYNTH_ROOTLIST {
  u16 next;
  u16 prev;
} SYNTH_ROOTLIST;

typedef struct SYNTH_VOICELIST {
  u8 prev;
  u8 next;
  u16 user;
} SYNTH_VOICELIST;

typedef struct TENTRY {
  u32 time;
  u8 prgChange;
  u8 velocity;
  u8 res[2];
  u16 pattern;
  s8 transpose;
  s8 velocityAdd;
} TENTRY;

typedef struct TENTRY_N64 {
  u32 time;
  u8 prgChange;
  u8 velocity;
  u16 pad;
  u16 pattern;
  s8 transpose;
  s8 velocityAdd;
} TENTRY_N64;

typedef struct TICKS {
  u32 low;
  s32 high;
} TICKS;

typedef struct VID_LIST {
  u32 next;
  u32 prev;
  u32 vid;
  u32 root;
} VID_LIST;

typedef struct VOICE_RT_ENTRY {
  u32 len;
  u32 src;
  union {
      F5Ptr32 dst;
      u32 dst_h;
  } dst_u;
} VOICE_RT_ENTRY;

typedef struct VOICE_SUB {
  s32 vol[4];
  s32 delta[4];
  u16 pos_frac;
  u16 pitch;
  u32 src0_addr;
  u32 src0_seg2_addr;
  u16 src0_len;
  u16 src0_seg2_len;
  u32 src1_addr;
  u32 src1_seg2_addr;
  u16 src1_len;
  u16 src1_seg2_len;
  u8 src0_seg_cnt;
  u8 src1_seg_cnt;
  u8 src0_lo;
  u8 src1_lo;
  union {
      u32 samp_addr; struct {
          u16 pad_len0;
          u16 pad_len1;
      } s;
  } samp_u;
  u32 studio_buf;
  u16 seg_end0;
  u16 seg_end1;
  u16 phase_step;
  u16 loop_off;
} VOICE_SUB;

typedef struct VSampleInfo {
  u32 loopBufferAddr;
  u32 loopBufferLength;
  u8 inLoopBuffer;
  u8 pad_tail_09[3];
} VSampleInfo;

typedef struct _PBADDR {
  u16 loopFlag;
  u16 format;
  u16 loopAddressHi;
  u16 loopAddressLo;
  u16 endAddressHi;
  u16 endAddressLo;
  u16 currentAddressHi;
  u16 currentAddressLo;
} _PBADDR;

typedef struct _PBADPCM {
  u16 a[8][2];
  u16 gain;
  u16 pred_scale;
  u16 yn1;
  u16 yn2;
} _PBADPCM;

typedef struct _PBADPCMLOOP {
  u16 loop_pred_scale;
  u16 loop_yn1;
  u16 loop_yn2;
} _PBADPCMLOOP;

typedef struct _PBDPOP {
  u16 aL;
  u16 aAuxAL;
  u16 aAuxBL;
  u16 aR;
  u16 aAuxAR;
  u16 aAuxBR;
  u16 aS;
  u16 aAuxAS;
  u16 aAuxBS;
} _PBDPOP;

typedef struct _PBFIR {
  u16 numCoefs;
  u16 coefsHi;
  u16 coefsLo;
} _PBFIR;

typedef struct _PBITD {
  u16 flag;
  u16 bufferHi;
  u16 bufferLo;
  u16 shiftL;
  u16 shiftR;
  u16 targetShiftL;
  u16 targetShiftR;
} _PBITD;

typedef struct _PBMIX {
  u16 vL;
  u16 vDeltaL;
  u16 vR;
  u16 vDeltaR;
  u16 vAuxAL;
  u16 vDeltaAuxAL;
  u16 vAuxAR;
  u16 vDeltaAuxAR;
  u16 vAuxBL;
  u16 vDeltaAuxBL;
  u16 vAuxBR;
  u16 vDeltaAuxBR;
  u16 vAuxBS;
  u16 vDeltaAuxBS;
  u16 vS;
  u16 vDeltaS;
  u16 vAuxAS;
  u16 vDeltaAuxAS;
} _PBMIX;

typedef struct _PBSRC {
  u16 ratioHi;
  u16 ratioLo;
  u16 currentAddressFrac;
  u16 last_samples[4];
} _PBSRC;

typedef struct _PBUPDATE {
  u16 updNum[5];
  u16 dataHi;
  u16 dataLo;
} _PBUPDATE;

typedef struct _PBVE {
  u16 currentVolume;
  u16 currentDelta;
} _PBVE;

typedef struct _SND_CHORUS_SRCINFO {
  u32 dest;
  u32 smpBase;
  u32 old;
  u32 posLo;
  u32 posHi;
  u32 pitchLo;
  u32 pitchHi;
  u32 trigger;
  u32 target;
} _SND_CHORUS_SRCINFO;

typedef struct _SND_REVHI_DELAYLINE {
  s32 inPoint;
  s32 outPoint;
  s32 length;
  u32 inputs;
  f32 lastOutput;
} _SND_REVHI_DELAYLINE;

typedef struct _SND_REVSTD_DELAYLINE {
  s32 inPoint;
  s32 outPoint;
  s32 length;
  u32 inputs;
  f32 lastOutput;
} _SND_REVSTD_DELAYLINE;

typedef struct _SPB {
  u16 dpopLHi;
  u16 dpopLLo;
  u16 dpopLDelta;
  u16 dpopRHi;
  u16 dpopRLo;
  u16 dpopRDelta;
  u16 dpopSHi;
  u16 dpopSLo;
  u16 dpopSDelta;
  u16 dpopALHi;
  u16 dpopALLo;
  u16 dpopALDelta;
  u16 dpopARHi;
  u16 dpopARLo;
  u16 dpopARDelta;
  u16 dpopASHi;
  u16 dpopASLo;
  u16 dpopASDelta;
  u16 dpopBLHi;
  u16 dpopBLLo;
  u16 dpopBLDelta;
  u16 dpopBRHi;
  u16 dpopBRLo;
  u16 dpopBRDelta;
  u16 dpopBSHi;
  u16 dpopBSLo;
  u16 dpopBSDelta;
} _SPB;

typedef struct synthITDInfo {
  u8 music;
  u8 sfx;
} synthITDInfo;

typedef struct CALLSTACK {
  u32 addr;
  u32 curAddr;
} CALLSTACK;

typedef struct CPAT {
  u32 lTime;
  u32 baseTime;
  u32 addr;
  u32 patternInfo;
  SEQ_STREAM pitchBend;
  SEQ_STREAM modulation;
  u8 midi;
  u8 pad_tail_29[3];
} CPAT;

typedef struct CTRL_DEST {
  CTRL_SOURCE source[4];
  u8 numSource;
  u8 pad_11;
} CTRL_DEST;

typedef struct DSPADPCMplusInfo {
  unsigned short numCoef;
  unsigned char initialPS;
  unsigned char loopPS;
  signed short loopY0;
  signed short loopY1;
  signed short coefTab[8][2];
  DSPADPCMblock blk[1];
} DSPADPCMplusInfo;

typedef struct DSPinput {
  u8 studio;
  u8 pad_02[1];
  u16 vol;
  u16 volA;
  u16 volB;
  u32 desc;
} DSPinput;

typedef struct FX_DATA {
  u16 num;
  u16 reserverd;
  FX_TAB fx[1];
} FX_DATA;

typedef struct FX_GROUP {
  u16 gid;
  u16 fxNum;
  u32 fxTab;
} FX_GROUP;

typedef struct GSTACK {
  u32 gAddr;
  u32 prjAddr;
} GSTACK;


typedef struct MEM_DATA {
  u32 nextOff;
  u16 id;
  u16 reserved;
  union {
      struct {
          u32 num;
          LAYER entry[1];
      }
      layer;
      KEYMAP map[128];
      u8 tab[1];
      MSTEP cmd[1][2];
  } data;
} MEM_DATA;

typedef struct MIDISETUP {
  u16 songId;
  u16 reserved;
  MIDI_CHANNEL_SETUP channel[16];
} MIDISETUP;

typedef struct MIDISETUP_N64 {
  u16 songId;
  u16 reserved;
  MIDI_CHAN_N64 channel[16];
} MIDISETUP_N64;

typedef struct MTRACK {
  u32 base;
  u32 addr;
} MTRACK;

typedef struct SDIR_DATA {
  u16 id;
  u16 ref_cnt;
  u32 offset;
  u32 addr;
  SAMPLE_HEADER header;
} SDIR_DATA;

typedef struct SDIR_DATA_INTER {
  u16 id;
  u16 ref_cnt;
  u32 offset;
  u32 addr;
  SAMPLE_HEADER header;
} SDIR_DATA_INTER;

typedef struct SND_PARAMETER_INFO {
  u8 numPara;
  u8 pad_04[3];
  u32 paraArray;
} SND_PARAMETER_INFO;

typedef struct SND_PLAYPARA {
  u32 flags;
  u32 trackMute[2];
  u16 speed;
  struct {
      u16 time;
      u8 target;
  } volume;
  u8 numSeqVolDef;
  u8 pad_14[1];
  u32 seqVolDef;
  u8 numFaded;
  u8 pad_1c[3];
  u32 faded;
} SND_PLAYPARA;

typedef struct SND_PLAYPARA_N64 {
  u32 flags;
  u32 trackMute[2];
  u16 speed;
  struct {
      u16 time;
      u8 target;
  } volume;
  u8 numSeqVolDef;
  u8 pad_14[1];
  u32 seqVolDef;
  u8 numFaded;
  u8 pad_1c[3];
  u32 faded;
  u8 pad_20[0x20];
} SND_PLAYPARA_N64;

typedef struct SND_ROOM {
  u32 next;
  u32 prev;
  u32 flags;
  SND_FVECTOR pos;
  f32 distance;
  u8 studio;
  u8 pad_20[3];
  F5Ptr32 activateReverb;
  F5Ptr32 deActivateReverb;
  u32 user;
  u32 curMVol;
} SND_ROOM;

typedef struct STREAM_INFO {
  SND_STREAMID stid;
  u32 flags;
  u8 state;
  u8 type;
  u8 pad_0c[2];
  F5Ptr32 updateFunction;
  u32 buffer;
  u32 size;
  u32 bytes;
  u32 last;
  SNDADPCMinfo adpcmInfo;
  volatile SND_VOICEID voice;
  u32 user;
  u32 frq;
  u8 prio;
  u8 vol;
  u8 pan;
  u8 span;
  u8 auxa;
  u8 auxb;
  u8 studio;
  u8 hwStreamHandle;
  SND_STREAMID nextStreamHandle;
} STREAM_INFO;

typedef struct SYNTH_JOBTAB {
  u32 lowPrecision;
  u32 event;
  u32 zeroOffset;
} SYNTH_JOBTAB;

typedef struct SynthInfo {
  u32 mixFrq;
  u32 numSamples;
  SND_PLAYBACKINFO pbInfo;
  u8 voiceNum;
  u8 maxMusic;
  u8 maxSFX;
  u8 pad_tail_213[1];
} SynthInfo;

typedef struct TRACK {
  u32 base;
  u32 addr;
} TRACK;

typedef struct TRACK_N64 {
  union {
      F5Ptr32 base;
      u32 base_h;
  } base_u;
  F5Ptr32 addr;
  u32 low;
  u32 high;
} TRACK_N64;

typedef struct VOICE_REC {
  u16 cnt;
  u16 seal_idx;
  F5Ptr32 studio_mask;
  F5Ptr32 mix_buf;
  union {
      F5Ptr32 studio_obj;
      u32 studio_obj_h;
  } studio_obj_u;
  u32 mixer_cmd;
  u8 cb_mask;
  u8 cb_rem_mask;
  u16 seal_flags;
  u32 src_pairs;
  union {
      F5Ptr32 mixer_scratch;
      u32 mixer_scratch_h;
  } mixer_scratch_u;
  u32 out_buf;
  u32 aux_buf;
  VOICE_SUB sub[32];
} VOICE_REC;

typedef struct _PB {
  u16 nextHi;
  u16 nextLo;
  u16 currHi;
  u16 currLo;
  u16 srcSelect;
  u16 coefSelect;
  u16 mixerCtrl;
  u16 state;
  u16 loopType;
  _PBMIX mix;
  _PBITD itd;
  _PBUPDATE update;
  _PBDPOP dpop;
  _PBVE ve;
  _PBFIR fir;
  _PBADDR addr;
  _PBADPCM adpcm;
  _PBSRC src;
  _PBADPCMLOOP adpcmLoop;
} _PB;

typedef struct _SND_CHORUS_WORK {
  u32 lastLeft[3];
  u32 lastRight[3];
  u32 lastSur[3];
  u8 currentLast;
  u8 pad_10[3];
  s32 oldLeft[4];
  s32 oldRight[4];
  s32 oldSur[4];
  u32 currentPosLo;
  u32 currentPosHi;
  s32 pitchOffset;
  u32 pitchOffsetPeriodCount;
  u32 pitchOffsetPeriod;
  _SND_CHORUS_SRCINFO src;
} _SND_CHORUS_WORK;

typedef struct _SND_REVHI_WORK {
  _SND_REVHI_DELAYLINE AP[9];
  _SND_REVHI_DELAYLINE C[9];
  f32 allPassCoeff;
  f32 combCoef[9];
  f32 lpLastout[3];
  f32 level;
  f32 damping;
  s32 preDelayTime;
  f32 crosstalk;
  u32 preDelayLine[3];
  u32 preDelayPtr[3];
} _SND_REVHI_WORK;

typedef struct _SND_REVSTD_WORK {
  _SND_REVSTD_DELAYLINE AP[6];
  _SND_REVSTD_DELAYLINE C[6];
  f32 allPassCoeff;
  f32 combCoef[6];
  f32 lpLastout[3];
  f32 level;
  f32 damping;
  s32 preDelayTime;
  u32 preDelayLine[3];
  u32 preDelayPtr[3];
} _SND_REVSTD_WORK;

typedef struct DSPvoice {
  u32 pb;
  u32 patchData;
  u32 itdBuffer;
  u32 next;
  u32 prev;
  u32 nextAlien;
  u32 mesgCallBackUserValue;
  u32 prio;
  u32 currentAddr;
  u32 changed[5];
  u32 pitch[5];
  u16 volL;
  u16 volR;
  u16 volS;
  u16 volLa;
  u16 volRa;
  u16 volSa;
  u16 volLb;
  u16 volRb;
  u16 volSb;
  u16 lastVolL;
  u16 lastVolR;
  u16 lastVolS;
  u16 lastVolLa;
  u16 lastVolRa;
  u16 lastVolSa;
  u16 lastVolLb;
  u16 lastVolRb;
  u16 lastVolSb;
  u16 smp_id;
  u8 pad_74[2];
  SAMPLE_INFO smp_info;
  VSampleInfo vSampleInfo;
  u8 streamLoopPS;
  u8 pad_a0[3];
  ADSR_VARS adsr;
  u16 srcTypeSelect;
  u16 srcCoefSelect;
  u16 itdShiftL;
  u16 itdShiftR;
  u8 singleOffset;
  u8 pad_d4[3];
  struct {
      u32 posHi;
      u32 posLo;
      u32 pitch;
  } playInfo;
  struct {
      u8 pitch;
      u8 vol;
      u8 volA;
      u8 volB;
  } lastUpdate;
  u8 state;
  u8 postBreak;
  u8 studio;
  u8 pad_e8[1];
  u32 flags;
} DSPvoice;

typedef struct SDIR_TAB {
  u32 data;
  u32 base;
  u16 numSmp;
  u16 res;
} SDIR_TAB;

typedef struct SEQ_EVENT {
  u32 next;
  u32 prev;
  u32 time;
  union evInfo {
      u32 trackAddr; struct {
          u32 addr;
          u32 base;
      } pattern;
  } info;
  u8 type;
  u8 trackId;
  u8 pad_tail_16[2];
} SEQ_EVENT;

typedef struct SEQ_INST_N64 {
  u32 publicId;
  u32 normtab;
  u8 normTrans[128];
  u32 drumtab;
  u8 drumTrans[128];
  u32 arrbase;
  u32 trackMute[2];
  s32 tickDeltaLow;
  s32 tickDeltaHigh;
  s32 halfTick;
  u32 bpm;
  TRACK_N64 track[38];
  u8 trackVolGroup[38];
  u8 pad_3ae[2];
  CPAT_N64 cpat[38];
  u32 mTrackBase;
  u32 mTrackAddr;
  u32 mTrackLow;
  s32 mTrackHigh;
  F5Ptr32 noteRoot;
  F5Ptr32 keyOffRoot;
  u32 prgState[16];
  u8 active;
  u8 state;
  u16 speed;
  u8 defVGroup;
  u8 loopDisable;
  u16 loopCnt;
  union {
    SND_CROSSFADE_N64 syncCrossInfo;
    struct {
      u32 cf_seqId1;
      u16 cf_time1;
      u8 cf_pad06[2];
      u32 cf_seqId2;
      u16 cf_time2;
      u8 cf_pad0e[2];
      u32 cf_arr2;
      u16 cf_gid2;
      u16 cf_sid2;
      u8 vol2;
      u8 cf_studio2;
      u8 pad_a1a[2];
      u32 trackMute2[2];
      u16 speed2;
      u8 xfFlags;
      u8 pad_a27;
      u32 syncSeqIdPtr;
      u8 syncActive;
      u8 defStudio;
      u8 pad_tail_a2e[2];
    } flat;
  } syncCrossU;
} SEQ_INST_N64;

typedef struct SND_AUX_CHORUS {
  _SND_CHORUS_WORK work;
  u32 baseDelay;
  u32 variation;
  u32 period;
} SND_AUX_CHORUS;

typedef struct SND_AUX_REVERBHI {
  _SND_REVHI_WORK rv;
  bool8 tempDisableFX;
  u8 pad_1b8[3];
  f32 coloration;
  f32 mix;
  f32 time;
  f32 damping;
  f32 preDelay;
  f32 crosstalk;
} SND_AUX_REVERBHI;

typedef struct SND_AUX_REVERBSTD {
  _SND_REVSTD_WORK rv;
  bool8 tempDisableFX;
  u8 pad_130[3];
  f32 coloration;
  f32 mix;
  f32 time;
  f32 damping;
  f32 preDelay;
} SND_AUX_REVERBSTD;

typedef struct SND_DOOR {
  u32 next;
  u32 prev;
  SND_FVECTOR pos;
  f32 open;
  f32 dampen;
  u8 fxVol;
  u8 destStudio;
  u8 pad_20[2];
  u32 a;
  u32 b;
  u32 flags;
  s16 filterCoef[4];
  SND_STUDIO_INPUT input;
} SND_DOOR;

typedef struct SND_EMITTER {
  u32 next;
  u32 prev;
  u32 room;
  u32 paraInfo;
  u32 flags;
  SND_FVECTOR pos;
  SND_FVECTOR dir;
  f32 maxDis;
  f32 maxVol;
  f32 minVol;
  f32 volPush;
  SND_VOICEID vid;
  u32 group;
  SND_FXID fxid;
  u8 studio;
  u8 pad_48[1];
  u16 VolLevelCnt;
  u8 pad_4c[2];
  f32 fade;
} SND_EMITTER;

typedef struct SND_LISTENER {
  u32 next;
  u32 prev;
  u32 room;
  u32 flags;
  SND_FVECTOR pos;
  SND_FVECTOR dir;
  SND_FVECTOR heading;
  SND_FVECTOR right;
  SND_FVECTOR up;
  SND_FMATRIX mat;
  f32 surroundDisFront;
  f32 surroundDisBack;
  f32 soundSpeed;
  f32 vol;
} SND_LISTENER;

typedef struct SYNTH_VOICE {
  u32 addr;
  u32 curAddr;
  u32 retAddr;
  u32 retCurAddr;
  u32 trapEventAddr;
  u32 trapEventCurAddr;
  u32 cFlags;
  u32 child;
  u32 parent;
  u32 id;
  u32 vidList;
  u8 block;
  u8 vGroup;
  u8 studio;
  u8 midi;
  u8 midiSet;
  u8 fxFlag;
  u8 section;
  u8 prio;
  u32 age;
  u32 sAddr;
  u32 sInfo;
  u16 ageSpeed;
  u16 allocId;
  u16 macroId;
  u16 pad_46;
  u16 curNote;
  u16 orgNote;
  s8 curDetune;
  u8 lastNote;
  u16 pad_4e;
  u32 volume;
  u32 orgVolume;
  s32 envDelta;
  u32 envTarget;
  u32 envTime;
  u32 panning[2];
  u32 panDelta[2];
  u32 panTime[2];
  u32 panTarget[2];
  s32 sweepOff[2];
  s32 sweepAdd[2];
  u8 sweepNum[2];
  u8 sweepCnt[2];
  SYNTH_LFO lfo[2];
  s8 vibKeyRange;
  s8 vibCentRange;
  u8 lfoUsedByInput[2];
  u32 vibCurTime;
  u32 vibPeriod;
  s32 vibMod;
  u32 portTime;
  u32 portDuration;
  u32 portCurPitch;
  u8 portType;
  u8 pbLowerKeyRange;
  u8 pbUpperKeyRange;
  u8 pad_cf;
  u16 pbLast;
  u8 revVolScale;
  u8 revVolOffset;
  u16 loop;
  u8 timeUsedByInput;
  u8 track;
  u32 wait;
  u32 waitTime;
  u32 curTime;
  struct setup {
      u8 vol;
      u8 pan;
      u8 midi;
      u8 midiSet;
      u8 section;
      u8 vGroup;
      u8 studio;
      u8 itdMode;
  } setup;
  CTRL_DEST inpVolume;
  CTRL_DEST inpPanning;
  CTRL_DEST inpSurroundPanning;
  CTRL_DEST inpPitchBend;
  CTRL_DEST inpDoppler;
  CTRL_DEST inpModulation;
  CTRL_DEST inpPedal;
  CTRL_DEST inpPortamento;
  CTRL_DEST inpReverb;
  s16 local_vars[16];
  u16 curOutputVolume;
} SYNTH_VOICE;

typedef struct DSPstudioinfo {
  u32 spb;
  DSPhostDPop hostDPopSum;
  u32 main[2];
  u32 auxA[3];
  u32 auxB[3];
  u32 voiceRoot;
  u32 alienVoiceRoot;
  u8 state;
  u8 isMaster;
  u8 numInputs;
  u8 pad_40[1];
  SND_STUDIO_TYPE type;
  DSPinput in[7];
  F5Ptr32 auxAHandler;
  F5Ptr32 auxBHandler;
  u32 auxAUser;
  u32 auxBUser;
} DSPstudioinfo;

typedef struct SEQ_SECTION {
  MTRACK mTrack;
  u32 bpm;
  TICKS tickDelta;
  u32 globalEventRoot;
  TICKS time;
  s32 noteTime;
  u16 speed;
  u16 loopCnt;
  u8 loopDisable;
  u8 pad_tail_29[3];
} SEQ_SECTION;

typedef struct SEQ_INSTANCE {
  u32 next;
  u32 prev;
  u8 state;
  u8 index;
  u16 groupID;
  u32 publicId;
  u32 normtab;
  u8 normTrans[128];
  u32 drumtab;
  u8 drumTrans[128];
  u32 arrbase;
  u32 trackMute[2];
  TRACK track[64];
  u8 trackVolGroup[64];
  CPAT pattern[64];
  u32 noteUsed;
  u32 noteKeyOff;
  PRG_STATE prgState[16];
  u8 defVGroup;
  u8 pad_eb0[3];
  SND_CROSSFADE syncCrossInfo;
  u32 syncSeqIdPtr;
  u8 syncActive;
  u8 defStudio;
  u8 keyOffCheck;
  u8 pad_ee0[1];
  SEQ_EVENT event[64];
  u32 trackSectionTab;
  SEQ_SECTION section[16];
} SEQ_INSTANCE;

typedef struct SynthMasterFaderVoiceView {
  union {
    s32 w;
    struct {
#ifdef PC_PORT
      /* Big-endian N64 stores the signed high 16 bits of 16.16 fixed-point volume at +0;
       * little-endian x86-64 stores lo at +0 and hi at +2. */
      u16 lo;
      s16 hi;
#else
      s16 hi;
      u16 lo;
#endif
    } h;
  } volume;
  s32 target;
  s32 delta;
  s32 time;
  u32 seqId;
  u8 type;
  u8 seqMode;
  u16 pad_16;
  union {
    s32 w;
    struct {
#ifdef PC_PORT
      /* Big-endian N64 stores the signed high 16 bits of 16.16 fixed-point volume at +0;
       * little-endian x86-64 stores lo at +0 and hi at +2. */
      u16 lo;
      s16 hi;
#else
      s16 hi;
      u16 lo;
#endif
    } h;
  } pauseVol;
  s32 pauseTarget;
  s32 pauseDelta;
  s32 pauseTime;
} SynthMasterFaderVoiceView;

/* Typed MusyX host/SAL callback invocation helpers (avoid raw inline fn-ptr casts). */
typedef void *(*SalGlobalMallocFn)(u32, u32);
typedef void (*SalVoidCbFn)(void);
typedef s32 (*SalDmaCbFn)(s32, u16, s32 *);
typedef s32 (*SalRegisterMixerFn)(s32 *);
typedef s32 (*SalTransAddr2Fn)(s32, s32);

#define SAL_GLOBAL_MALLOC(fn, sz, align)   (F5_FPTR_CAST((fn), SalGlobalMallocFn)((sz), (align)))
#define SAL_CALL_VOID_CB(fn)               (F5_FPTR_CAST((fn), SalVoidCbFn)())
#define SAL_DMA_CB(fn, tbl, cnt, out)      (F5_FPTR_CAST((fn), SalDmaCbFn)((tbl), (cnt), (out)))
#define SAL_REGISTER_MIXER(fn, cb)         (F5_FPTR_CAST((fn), SalRegisterMixerFn)((cb)))
#define SAL_TRANS_ADDR2(fn, a, b)          (F5_FPTR_CAST((fn), SalTransAddr2Fn)((a), (b)))

#endif /* IJIM_MUSYX_TYPES_H */
