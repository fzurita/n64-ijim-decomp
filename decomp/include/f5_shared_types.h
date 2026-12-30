/* f5_shared_types.h - Cross-segment canonical Factor 5 engine structs shared by main and overlay TUs. */
#ifndef IJIM_F5_SHARED_TYPES_H
#define IJIM_F5_SHARED_TYPES_H

#include "types.h"

/* EngineGameState (0x88 B): main+overlay global engine state at g_engine_game_state */
typedef struct EngineGameState {
    /* 0x00 */ union {
        s32 f00;
        u8 mode_byte0;
        struct {
            u8 b0;
            u8 seg_idx;
            u8 b2;
            u8 b3;
        } bytes;
    } sel_bytes_u;
    /* 0x04 */ union {
        u32 w;
        u32 flags[1];
        struct {
#if defined(__mips__) || defined(_MIPS_SZPTR)
            /* Big-endian N64 stores the low byte of opt_flags.w at +3;
             * little-endian x86-64 hosts store it at +0. */
            u8 b0;
            u8 b1;
            u8 b2;
            u8 lo;
#else
            u8 lo;
            u8 b1;
            u8 b2;
            u8 b0;
#endif
        } bytes;
    } opt_flags;
    /* 0x08 */ u8 gain_b[3];
    /* 0x0B */ u8 alt_mode_flag;
    /* 0x0C */ u8 pad_ready_flag;
    /* 0x0D */ s8 pak_write_latch;
    /* 0x10 */ u32 difficulty10;
    /* 0x14 */ u32 cog_state_word;
    /* 0x18 */ u32 save_ext_word_a;
    /* 0x1C */ u32 save_ext_word_b;
    /* 0x20 */ u8 difficulty20;
    /* 0x21 */ u8 cog_health_msg_en;
    /* 0x22 */ u16 health_floor;
    /* 0x24 */ union {
        struct {
            u16 cfg_points;
            s8 cfg_slot_26;
            s8 cfg_slot_27;
            s8 cfg_slot_30;
            s8 cfg_slot_31;
            s8 cfg_slot_2e;
            s8 cfg_slot_02;
            s8 cfg_slot_04;
            s8 cfg_slot_05;
            s8 cfg_slot_06;
            s8 cfg_slot_08;
            s8 cfg_slot_09;
            s8 cfg_slot_0a;
            s8 cfg_slot_0b;
            s8 cfg_slot_0c;
        } fields;
        u8 raw_24[0x10];
    } cfg_bytes_u;
    /* 0x34 */ u8 pak_subfield_lo;
    /* 0x35 */ u8 pak_subfield_mid;
    /* 0x36 */ u8 pak_subfield_hi;
    /* 0x37 */ u8 pak_bitmap[0x16];
    /* 0x4D */ u8 name_code[4];
    /* 0x51 */ u8 max_level;
    /* 0x52 */ u8 bitfield10[0x16];
    /* 0x68 */ u32 checkpoint_flags[2];
    /* 0x70 */ s32 next_state;
    /* 0x74 */ u8 sel_pad;
    /* 0x75 */ u8 cursor_col;
    /* 0x76 */ u8 cur_pad;
    /* 0x77 */ u8 slot_present[13];
    /* 0x84 */ u8 mode_advance_flag;
} EngineGameState; /* sizeof == 0x88 */

/* F5Vec3fPadded (0x40 B): 64-byte-strided 3-float vector slot shared across main/overlay */
typedef struct F5Vec3fPadded {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ u8 pad_0c[0x34];
} F5Vec3fPadded; /* sizeof == 0x40 */


/* F5Vec4fPadded (0x40 B): 64-byte-strided 4-float / quaternion slot shared across main/overlay
 * (promoted from f5_ovl_types.h wave15_w2; sithAnimate_StartThingLightAnim def param Vec4* anchor) */
typedef struct F5Vec4fPadded {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
    /* 0x10 */ u8 pad_10[0x30];
} F5Vec4fPadded; /* sizeof == 0x40 */

/* F5ColorRGBA (0x4 B): RGBA color word (promoted from f5_ovl_types.h wave16_w1; identical layout;
 * f5_main_types.h guarded copy is W5-owned -- see w1 VERDICT note) */
typedef struct F5ColorRGBA {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} F5ColorRGBA; /* sizeof == 0x4 */

/* TextPageDim (0x10 B): text-page dimension record (promoted from f5_ovl_types.h wave16_w1;
 * cluster_structs.h copy is cluster-owner-routed -- do not co-include cluster+shared/ovl until then) */
typedef struct TextPageDim {
    /* 0x00 */ s32 flags;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ u16 w;
    /* 0x0a */ u16 h;
    /* 0x0c */ u8 pad_0c[0x4];
} TextPageDim; /* sizeof == 0x10 */

/* Factor 5 N64 texture pixel formats (low 3 bits of TexRec.flags and TextPageDim.flags) */
typedef enum F5TexFmt {
    F5_TEX_FMT_CI4    = 0,
    F5_TEX_FMT_CI8    = 1,
    F5_TEX_FMT_RGBA16 = 2,
    F5_TEX_FMT_RGBA32 = 3,
    F5_TEX_FMT_I4     = 4,
    F5_TEX_FMT_I8     = 5
} F5TexFmt;

/* Save-device verification callback event codes (pak_workbuf.c / attract_asset_request.c) */
typedef enum PakEepromVerifyEvent {
    PAK_VERIFY_EVT_INSUFFICIENT_SIZE = 2,
    PAK_VERIFY_EVT_BAD_DATA          = 6,
    PAK_VERIFY_EVT_UNFORMATTED       = 8,
    PAK_VERIFY_EVT_IO_ERROR          = 9
} PakEepromVerifyEvent;

/* Top-level engine state machine transitions (g_engine_game_state.next_state) */
typedef enum EngineNextState {
    ENGINE_STATE_TITLE_NONE    = 0,
    ENGINE_STATE_LOAD_GAME     = 1,
    ENGINE_STATE_NEW_GAME      = 2,
    ENGINE_STATE_BACK_TO_TITLE = 3,
    ENGINE_STATE_ATTRACT_DEMO  = 4,
    ENGINE_STATE_CREDITS       = 5,
    ENGINE_STATE_EXTRAS_MENU   = 6,
    ENGINE_STATE_TEAM_PHOTO    = 7
} EngineNextState;

/* Retail level indices (mode_cell_ptr: l00..l16) */
typedef enum LevelId {
    LEVEL_ID_CANYONLANDS = 0,
    LEVEL_ID_BABYLON     = 1,
    LEVEL_ID_TIANSHAN    = 2,
    LEVEL_ID_SHAMBHALA   = 3,
    LEVEL_ID_LAGOON      = 4,
    LEVEL_ID_VOLCANO     = 5,
    LEVEL_ID_TEMPLE      = 6,
    LEVEL_ID_JEEP        = 7,
    LEVEL_ID_TEOTIHUACAN = 8,
    LEVEL_ID_OLMEC       = 9,
    LEVEL_ID_VIP         = 10,
    LEVEL_ID_MEROE       = 11,
    LEVEL_ID_SOLOMON     = 12,
    LEVEL_ID_NUB         = 13,
    LEVEL_ID_INFERNAL    = 14,
    LEVEL_ID_AETHERIUM   = 15,
    LEVEL_ID_PERU        = 16
} LevelId;

/* LayerRec (0x3C B): unified 2D sprite/text/UI layer record shared across main and overlay */
typedef struct LayerRec {
    /* 0x00 */ u32 next;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ u32 tile_table;
    /* 0x0C */ u32 coords;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ f32 pos_z;
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ u8 r;
    /* 0x29 */ u8 g;
    /* 0x2A */ u8 b;
    /* 0x2B */ u8 a;
    /* 0x2C */ u8 r2;
    /* 0x2D */ u8 g2;
    /* 0x2E */ u8 color2_b;
    /* 0x2F */ u8 color2_a;
    /* 0x30 */ u8 r3;
    /* 0x31 */ u8 g3;
    /* 0x32 */ u8 b3;
    /* 0x33 */ u8 a3;
    /* 0x34 */ F5ColorRGBA shadow_col;
    /* 0x38 */ s8 shadow_dx;
    /* 0x39 */ s8 shadow_dy;
    /* 0x3A */ u8 alpha;
    /* 0x3B */ u8 pad_3b;
} LayerRec; /* sizeof == 0x3C */

/* TexDesc (0x40 B): texture descriptor shared across main/coldtbl_tex.c and overlay UI/GFX TUs. */
typedef struct TexDesc {
    /* 0x00 */ u32 pixels;
    /* 0x04 */ u32 aux_pixels;
    /* 0x08 */ u32 mip2_pixels;
    /* 0x0c */ u8 pad_0c[0xc];
    /* 0x18 */ u32 mip6_pixels;
    /* 0x1c */ u8 pad_1c[0x4];
    /* 0x20 */ u32 palette;
    /* 0x24 */ u32 name_ptr;
    /* 0x28 */ u16 tile_w;
    /* 0x2a */ u16 tile_h;
    /* 0x2c */ s8 mip_count;
    /* 0x2d */ u8 fmt;
    /* 0x2e */ u8 pad_2e[0x2];
    /* 0x30 */ s32 flags;
    /* 0x34 */ F5ColorRGBA color;
    /* 0x38 */ u32 jpeg_ctx;
    /* 0x3c */ s32 jpeg_info_ptr;
} TexDesc; /* sizeof == 0x40 */

/* F5Vec3f (0xc B): shared 3-float vector */
typedef struct F5Vec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} F5Vec3f; /* sizeof == 0xc */

/* F5Mtx3x4 (0x30 B): 3x4 float matrix (12 words) shared across main/overlay */
typedef struct F5Mtx3x4 {
    /* 0x00 */ u32 w[12];
} F5Mtx3x4; /* sizeof == 0x30 */

/* TexMatEntry (0x4 B): texmat_table entry mapping a texture slot to an InstRec index */
typedef struct TexMatEntry {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 mat_id;
} TexMatEntry; /* sizeof == 0x4 */

/* LightXformRec (0x50 B): canonical RSP light record shared across main/overlay */
typedef struct LightXformRec {
    /* 0x00 */ u32 next;
    /* 0x04 */ u8 type;          /* F5LightType: 0=ambient, 1=dir, 4=point, 5=point_omni */
    /* 0x08 */ F5Vec3f pos;
    /* 0x14 */ F5Vec3f dir;
    /* 0x20 */ f32 col[3];
    /* 0x2C */ f32 radius;
    /* 0x30 */ u32 pad_30;
    /* 0x34 */ f32 xformed_vec[3];
    /* 0x40 */ f32 xformed_alt[3];
    /* 0x4C */ f32 radius_sq;
} LightXformRec; /* sizeof == 0x50 */

/* GridNodeMtxLink (0x34 B): render-node list head + 4x3 float transform matrix */
typedef struct GridNodeMtxLink {
    /* 0x00 */ u32 link_ptr_0;
    /* 0x04 */ union {
        f32 m[12];
        f32 matrix[4][3];
    } mtx;
} GridNodeMtxLink; /* sizeof == 0x34 */

/* CanvasCtx (0xc0 B): canonical canvas/display-segment context shared across main/overlay */
typedef struct CanvasCtx {
    /* 0x00 */ u32 draw_list_head;
    /* 0x04 */ s32 light_list;
    /* 0x08 */ u32 layer_head;
    /* 0x0c */ s32 layer_rec_ptr;
    /* 0x10 */ u16 width;
    /* 0x12 */ u16 height;
    /* 0x14 */ s16 half_width;
    /* 0x16 */ s16 half_height;
    /* 0x18 */ f32 fov;
    /* 0x1c */ f32 near_z;
    /* 0x20 */ f32 far_z;
    /* 0x24 */ u8 mtx[0x30];
    /* 0x54 */ u8 inv_scale_mtx[0x40];
    /* 0x94 */ u8 pad_94[0x2C];
} CanvasCtx; /* sizeof == 0xc0 */

/* InstNode (0x18 B): cold-table texture instance LRU node shared across main/overlay */
typedef struct InstNode {
    /* 0x00 */ u32 next; /* HANDLE of struct InstNode* next */
    /* 0x04 */ u32 prev; /* HANDLE of struct InstNode* prev */
    /* 0x08 */ u16 age;
    /* 0x0A */ u16 rec_idx;
    /* 0x0C */ u8 tex_state;
    /* 0x0D */ u8 accum_w_save;
    /* 0x0E */ u8 tex_state_copy;
    /* 0x0F */ u8 mode_bits;
    /* 0x10 */ F5Ptr32 block_ptr; /* HANDLE of u8* block_ptr */
    /* 0x14 */ u16 pinned;
} InstNode; /* sizeof == 0x18 */

#endif
