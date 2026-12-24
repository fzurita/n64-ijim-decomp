/* f5_main_ext_types.h -- additive Factor 5 main extension types (pad_w2_main).
 * Local padded structs relocated verbatim from matched main functions
 * (vma < 0x41000000) whose layout has no byte-exact canonical twin in
 * f5_main_types.h / musyx_types.h; field order/types preserved exactly.
 * Unaccessed gap bytes keep honest u8 pad_XX[N] fields. */
#ifndef IJIM_F5_MAIN_EXT_TYPES_H
#define IJIM_F5_MAIN_EXT_TYPES_H

#include "f5_main_types.h"

typedef void (*ColdCallback)(void);

struct JoybusPadReply;
struct TaskArg;
struct PakCfg;
struct MeshPart;
struct XformCtx;
struct MeshChunk;
struct ProjMtx;
struct ColdTblSpriteRec;
struct ColdTblSpriteObj;
struct SpriteDesc;
struct TexChan;
struct TexRelayArg;
struct ArenaNode;
struct XformRec;
struct ColdTblTexOwner;
struct ColdTblFlaggedTexOwner;
struct SND_SEQVOLDEF;
struct LAYER;
struct KEYMAP;
struct NOTE;
struct ADSR_N64;


typedef struct JoybusPadReply {
    u8 pad0[6];
} JoybusPadReply;

typedef struct TaskArg {
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
    /* Big-endian N64 stores the low byte of the 16-bit task-kind arg at +1;
     * little-endian x86-64 hosts store the low byte at +0. */
    u8 kind;
    u8 pad0;
#else
    u8 pad0;
    u8 kind;
#endif
} TaskArg;

typedef struct PakCfg {
  u32 header_magic;
  s32 eeprom_data_size;
  u32 entry_data_size;
  u16 entry_pad;
  u16 entry_count;
  u8 pad10[0x10];
} PakCfg;

typedef struct MeshPart {
    u32 next;
    u32 pad_4;
    u32 flags;
    u32 render_flags;
    u32 draw_enable;
    u32 xform_block;
    u8 pad_18[0x6];
    s16 xform_parent;
    u8 pad_20[0xC];
    u32 packed_xform;
} MeshPart;

typedef struct XformCtx {
    u32 pad_0;
    u32 force_draw;
    u8 pad_8[0x4C];
    u8 inv_scale_mtx[0x40];
} XformCtx;

typedef struct MeshChunk {
    u32 next;
    u32 pad_4;
    u32 prims;
    u32 prim_count;
} MeshChunk;

typedef struct ProjMtx {
  u16 pair1_hi;
  u8 pad2[8];
  u16 pair1_lo;
  u8 padC[0x14];
  u16 pair2_hi;
  u8 pad22[8];
  u16 pair2_lo;
} ProjMtx;

typedef struct ColdTblSpriteRec {
    u8 pad0[0xC];
    u16 mat_idx;
    u16 flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 pad16[0x12];
    u32 next;
} ColdTblSpriteRec;

typedef struct ColdTblSpriteObj {
    u8 pad0[0x20];
    union {
        u32 first_rec;
        u16 h;
    } rec_head_u;
} ColdTblSpriteObj;


typedef struct SpriteDesc {
    f32 width;
    f32 height;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u16 mat_idx;
} SpriteDesc;

typedef struct TexChan {
  u32 w[3];
} TexChan;

typedef struct TexRelayArg {
  u16 flags;
  u16 pad2;
  TexChan ch;
  u8 pad10[0x30];
} TexRelayArg;

typedef struct ArenaNode {
  u32 next;
  u32 prev;
  u8 pad[0x100];
} ArenaNode;

typedef struct XformRec {
    u8 pad_0[0x30];
} XformRec;

typedef struct ColdTblTexOwner {
    u8 pad_0[4];
    u16 tex_idx;
} ColdTblTexOwner;

typedef struct ColdTblFlaggedTexOwner {
    u8 pad_0[0xC];
    u16 tex_idx;
    u16 flags;
} ColdTblFlaggedTexOwner;


typedef struct SND_SEQVOLDEF {
  u8 track;
  u8 volGroup;
} SND_SEQVOLDEF;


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

typedef struct KEYMAP {
  u16 id;
  s8 transpose;
  u8 panning;
  s16 prioOffset;
  u8 reserved[2];
} KEYMAP;

typedef struct NOTE {
  u32 next;
  u32 prev;
  u32 id;
  s32 endTime;
  u8 section;
  u8 reserved[3];
} NOTE;

typedef struct ADSR_N64 {
  u16 atime;
  u16 dtime;
  u16 slevel;
  u16 rtime;
  u8 pad_08[0x38];
} ADSR_N64;

#endif
