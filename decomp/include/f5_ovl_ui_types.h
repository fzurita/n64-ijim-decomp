#ifndef IJIM_F5_OVL_UI_TYPES_H
#define IJIM_F5_OVL_UI_TYPES_H

/* Overlay-hi UI/audio/title/caption/attract struct families (vma >= 0x41087400),
 * extracted verbatim (field order/types unchanged) from formerly-local padded
 * struct definitions in matched standalone C; identical shapes deduped. */
#include "f5_ovl_types.h"
#include "f5jpeg_types.h"
#include "sith_types.h"

/* Waypoint: first seen 0x4109329c */
typedef struct Waypoint {

    f32 pos[3];
    f32 dir[3];
} Waypoint;

/* Actor: first seen 0x4109329c */

/* SithPuppetSectorFlags: first seen 0x4108861c */

/* Actor861c: first seen 0x4108861c */

/* SithExplosionParticleSub: first seen 0x41089a48 */
typedef struct SithExplosionParticleSub {

    u8 pad0[0x14];
    s32 duration_ms;
} SithExplosionParticleSub;

/* SithExplosionExpandFade: first seen 0x41089a48 */
typedef struct SithExplosionExpandFade {

    u16 anim_flags;
    u8 pad2[6];
    u32 expand_time_z;
    u32 expand_time_xy;
    u8 pad10[0x1C];
    f32 from_pos_x;
    f32 from_pos_y;
    f32 from_pos_z;
    f32 to_pos_x;
    f32 to_pos_y;
    f32 to_pos_z;
    u32 particle_slot_handle;
} SithExplosionExpandFade;

/* Actor8fe8: first seen 0x41088fe8 */

/* Actor90598: first seen 0x41090598 */

/* SithPuppetTrackTarget: first seen 0x41090d40 */
typedef struct SithPuppetTrackTarget {

  u8 pad0[0x38];
} SithPuppetTrackTarget;

/* AnimTrack: first seen 0x41090d40 */
typedef RdPuppetTrack AnimTrack;

/* AnimSys: first seen 0x41090d40 */
typedef struct UiAnimSys { /* wave19_w1: renamed from AnimSys (world AnimSys=sAnimSys canon) */

  u32 pad0;
  RdPuppetTrack tracks[4];
} UiAnimSys;

/* SithPuppetTableHdr: first seen 0x41090d40 */

/* Actor91970: first seen 0x41091970 */

/* SithExplosionBlastParams: first seen 0x4108a210 */
typedef struct SithExplosionBlastParams {

  u16 flags_u16;
  u8 pad_2[0x16];
  f32 blast_radius_float;
  f32 blast_damage_float;
  u8 pad_20[0x4];
  f32 damage;
  s32 damage_kind_s32;
  u8 pad_2C[0x1E];
  u16 sub_actor_id_u16;
  u16 child_template_ids_u16[16];
} SithExplosionBlastParams;

/* SithThingPathFrameEntry: first seen 0x410929dc */
typedef struct SithThingPathFrameEntry {

    f32 x;
    f32 y;
    f32 z;
    u8 c[12];
} SithThingPathFrameEntry;

/* Actor_929dc: first seen 0x410929dc */

/* Actor_A210: first seen 0x4108a210 */

/* AnimCtx_9f584_f584: first seen 0x4109f584 */

/* SithExplosionSpriteParams: first seen 0x41089894 */
typedef struct SithExplosionSpriteParams {

    u16 flags_u16;
    u16 child_template_id_u16;
    u8 pad_4[0x40];
    u32 spawned_obj_a_ptr_u32;
    u16 sprite_template_id_u16;
} SithExplosionSpriteParams;

/* SithActorUpdateArg: first seen 0x41089894 */

/* SithVisSweepCtx: first seen 0x4109e2d4 */
typedef struct UiArg0Ctx { /* wave19_w1: renamed from SithVisSweepCtx (world SithVisSweepCtx=sSithVisSweepCtx canon) */

    u8 pad0[0xC];
    u32 stage_word_slot[1];
    s32 level_name_str;
} UiArg0Ctx;

/* SithCogWaitRecord: first seen 0x41094188 */
typedef struct SithCogWaitRecord {
 u8 pad_0[0x5]; s8 wait_mode; u8 pad_1[0x2]; s32 target_ptr; s32 track_key; 
} SithCogWaitRecord;

/* PageGridItem: first seen 0x410ab45c */

/* Arg0_410ab45c: first seen 0x410ab45c */

/* TitleBackdropLayerRgba: first seen 0x4109f8c4 */
typedef struct TitleBackdropLayerRgba {

    u8 pad_0[0x68];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
} TitleBackdropLayerRgba;

/* TitleBackdropAnimCtx: first seen 0x4109f8c4 */
typedef struct TitleBackdropAnimCtx {

    F5Ptr32 backdrop_layer_arr[3]; /* HANDLE of TitleBackdropLayerRgba* */
    u8 pad_C[0x40];
    u8 fade_alpha_a_byte;
    u8 pad_4D;
    u8 fade_alpha_b_byte;
    u8 pad_4F[0x2];
    u8 alpha_scale_byte;
    u8 pad_52[0x6];
    s32 backdrop_cursor_s32;
    u8 pad_5C[0x20];
    u32 layer_state_arr[3];
    f32 layer_alpha_arr[3];
    char backdrop_name_arr[3][0x10];
} TitleBackdropAnimCtx;

/* TitleAnimArgU: union canon of TitleBackdropAnimCtx (title_save_slot_backdrops_update view)
 * and TitleAnimCtx (title_save_slots_carousel_render caller view) of the
 * one title-anim context object. Named members (GCC 2.95 C). */
typedef union TitleAnimArgU {
    TitleAnimCtx t;
    TitleBackdropAnimCtx g;
} TitleAnimArgU;

/* LevelSelectScoreLayout: first seen 0x410a6d9c */
typedef Layout LevelSelectScoreLayout;

/* Arg1: first seen 0x410922b8 */

/* TitleSaveSlotSrcCtx: first seen 0x4109e2d4 */
typedef struct TitleSaveSlotSrcCtx {

    u8 pad0[0xC4];
    s32 slot_src_ptrs[3];
} TitleSaveSlotSrcCtx;

/* Node: first seen 0x410abddc */
/* wave19_w1: Node alias deleted (UiNode above is canon; world struct Node unaffected). */

/* PageGridCurveNodes: first seen 0x410abddc */
typedef struct PageGridCurveNodes {

    u8 pad0[8];
    UiNode nodes[9];
    u8 pad74[0x70];
    TextPageObj page_nodes[9];
} PageGridCurveNodes;

/* Arg3_f45c: first seen 0x4108f45c */

/* TitleArtworkEffectCfg: first seen 0x4109fc88 */
typedef struct TitleArtworkEffectCfg {

  u8 pad0[0xCC];
  f32 chan_phase_x_base;
  f32 chan_sub_x_base;
} TitleArtworkEffectCfg;

/* SithThingAuxPosS16: first seen 0x410936b0 */
typedef struct SithThingAuxPosS16 {

    u8 pad0[6];
    s16 insert_pos_x;
    s16 insert_pos_y;
    s16 insert_pos_z;
} SithThingAuxPosS16;

/* Arg936B0: first seen 0x410936b0 */

/* TitleMenuSeedRecord: first seen 0x4109a480 */
typedef struct TitleMenuSeedRecord {

    u8 pad_0[0x4];
    s32 menu_state;
    s32 back_action_state;
    u32 name_buf_ptr;
    u32 title_str_a;
    u32 title_str_b;
    u8 pad_18[0x14];
    s32 slot_action_codes[8];
    struct {
        s16 x;
        s16 y;
    } slot_y_offsets[8];
    u32 pad_6C;
    f32 color_r;
    f32 color_g;
    f32 color_b;
    u8 pad_7C[0x14];
    s32 slot_actions[8];
    u8 sel_idx;
    u8 sel_count;
    s16 y_scroll_offset;
    u16 slot_enable_mask;
    u8 pad_B6[2];
    f32 anim_timer_a;
    f32 anim_timer_b;
    u8 pad_C0[0x54];
    u8 dispatch_pending;
    u8 pad_115[3];
} TitleMenuSeedRecord;


/* UiPtrList: first seen 0x410ac7f4 */
typedef struct UiPtrList {

    u32 p[11];
} UiPtrList;


/* ArtifactMenuItem_647c: first seen 0x410a647c */


/* AudStream: first seen 0x410b2af4 */
typedef struct AudStream {

    u8 pad0[0x190];
    u32 decode_submit_fn; /* fnptr: void (*)(s32, u32, s32, void *) */
    s32 src_buf_ptr_s32;
    u32 frame_buf_ptr_u32;
    u32 buf_size_u32;
    u8 dst_buf_ptr_u8[4];
    u32 stream_pos_packed_u32;
    u32 stream_len_packed_u32;
    u8 pad1AC[0xFF4];
    u16 stream_frames_hi_u16;
    u16 stream_bytes_lo_u16;
    u32 bytes_left_u32;
    u32 reload_size_u32;
    u8 mesg_queue_id_u8[0x1C];
    u32 bits_total_u32;
    u32 decoded_bytes_u32;
    u32 recv_pos_u32;
    u32 decode_base_pos_u32;
    u32 write_pos_u32;
    u8 msg_pending_u8;
    u8 stream_state_u8;
    u8 pump_frame_count_u8;
} AudStream;

/* AudStreamGsmBits: first seen 0x410b34e4 */
typedef struct AudStreamGsmBits {

    u8 pad0[0x18A];
    s16 frame_bits_a_s16;
    s16 frame_bits_b_s16;
    u8 pad18E[0x12];
    u32 bit_ring_ptr_u32[1024];
    u8 pad11A0[0x28];
    s32 bit_pos_s32;
} AudStreamGsmBits;

/* AudStreamU: union canon of the two AudStream views of one object
 * (audio_stream_decode_pump AudStream* <-> gsm_frame_bits_decode
 * AudStreamGsmBits*). Named union members (GCC 2.95 C). */
typedef union AudStreamU {
    AudStream a;
    AudStreamGsmBits g;
} AudStreamU;

/* AudioChan: first seen 0x41087430 */

/* AttractBackdropGrid: first seen 0x410a30b8 */
typedef Grid AttractBackdropGrid;

/* AttractBackdropTable: first seen 0x410a30b8 */
typedef struct AttractBackdropTable {

    u32 g0;
    u32 t0;
    u32 g1;
    u32 t1;
    u32 g2;
    u32 t2;
    u32 g3;
    u32 t3;
    u32 g4;
    u32 t4;
    u32 g5;
    u32 t5;
    u32 g6;
    u32 t6;
} AttractBackdropTable;

/* BankSlot: first seen 0x410adec0 */
typedef struct BankSlot {

    u8 pair_toggle;
    s8 dir;
    u8 pad2[2];
    f32 alpha;
    u8 ctx_idx;
    u8 slot_idx;
    s16 x;
    s16 y;
    u8 rate;
    u8 pad_F;
    s32 emit_param; /* 0x10 caption_dual_slot_emit_alloc emitParamWord */
    s32 layer_hdr; /* 0x14 ctx1->layer_hdr */
} BankSlot; /* sizeof == 0x18 */


/* BundleQuad: first seen 0x410aa2a0 */
typedef struct BundleQuad {

    s32 dl_len_words;
    s32 cmd_word;
    s32 tex_idx_word;
    s16 vtx_idx_0;
    s16 vtx_idx_1;
    s16 vtx_idx_2;
    s16 vtx_idx_3;
    s16 uv0_s;
    s16 uv0_t;
    s16 uv1_s;
    s16 uv1_t;
    s16 uv2_s;
    s16 uv2_t;
    s16 uv3_s;
    s16 uv3_t;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
} BundleQuad;

/* Block40: first seen 0x410a1860 */

/* BundleMtxNode: first seen 0x410aa2a0 */
typedef struct BundleMtxNode {

    u32 node_ptr_u32;
    u8 identity_mat[0x30];
} BundleMtxNode;

/* BundlePtrSlot: first seen 0x410aa2a0 */
typedef struct BundlePtrSlot {

    s32 next;
    s32 link_pad;
    u32 mtx_ptr_u32;
} BundlePtrSlot;

/* CacheSlot: first seen 0x4108bb90 */
typedef struct CacheSlot {

    u8 pad0[0x40];
    u8 forward_trio_buf[0x48];
    u32 mesh_idx_key;
    u8 pad8C[4];
    u8 load_kind_low3;
    u8 pad91[0x3B];
    u32 sub11c_idx_key;
    u8 padD0[4];
    u32 wp_idx_key;
    u8 padD8[4];
    u32 sub23_idx_key;
    u8 padE0[0x114];
    u32 subd30_idx_key;
    u8 pad1F8[8];
} CacheSlot;

/* Ring: first seen 0x4108bb90 */

/* RomEntry: first seen 0x4108bb90 */
typedef struct RomEntry {

    u16 off;
    u16 size;
} RomEntry;

/* CacheMgr: first seen 0x4108bb90 */
typedef struct CacheMgr {

    u32 used_mask;
    u16 slot_to_id[8];
    u8 id_to_slot[0x1F4];
    u32 ring;
    s32 rom_base;
    CacheSlot slots[8];
    u32 tmpm_table;
    u32 pad_1214;
    u32 entries;
} CacheMgr;

/* SceneBundleZoomCam: first seen 0x410ac4ac */
typedef struct SceneBundleZoomCam {

  u32 next_obj_handle;
  u8 pad0[4];
  u32 head_obj_handle;
  u8 pad1[0xC];
  f32 yaw_deg;
} SceneBundleZoomCam;

/* TextObj: first seen 0x410a5250 */

/* LightDef: first seen 0x410a7220 */
typedef PanelLightDef LightDef;


/* CanvasState: first seen 0x4109a480 */

/* CanvasState_410a9510: first seen 0x410a9510 */

/* CapCtxLite: first seen 0x41098d50 */

/* CapSubCtx: first seen 0x4109d01c */

/* CapCtxTable: first seen 0x4109d01c */

/* CapCtxTable_d368: first seen 0x4109d368 */


/* CapEntry: first seen 0x4109d368 */
typedef struct CapEntry {

    s32 cmd_len;        /* 0x00 */
    s32 cmd_word;        /* 0x04 */
    s32 tile_word;        /* 0x08 */
    s16 vtx_idx_0;        /* 0x0C */
    s16 vtx_idx_1;        /* 0x0E */
    s16 vtx_idx_2;        /* 0x10 */
    s16 vtx_idx_3;        /* 0x12 */
    u8 pad14[4];    /* 0x14 */
    s16 uv1_s;        /* 0x18 */
    s16 uv1_t;        /* 0x1A */
    s16 uv2_s;        /* 0x1C */
    s16 uv2_t;        /* 0x1E */
    s16 uv3_s;        /* 0x20 */
    s16 uv3_t;        /* 0x22 */
    F5ColorRGBA color[4];/* 0x24..0x33 */
    s16 char_idx;        /* 0x34 */
    u8 pad36[2];    /* 0x36 */
} CapEntry;

/* CapLayerSlot: first seen 0x4109d634 */

/* CapMixerBlock: first seen 0x4109d368 */
typedef struct CapMixerBlock {

    u8 pad0[8];
    u32 rec_a_link;      /* 0x08 */
    u8 padC[8];
    u32 rec_b_link;      /* 0x14 */
    u32 rec_a_ptr;      /* 0x18 */
    u8 mtx_a[0x30];   /* 0x1C */
    u32 rec_b_ptr;      /* 0x4C */
    u8 mtx_b[0x30];   /* 0x50 */
    u8 emit_rec_a[8];      /* 0x80 */
    s32 mesh_a_flags;        /* 0x88 */
    u8 pad8C[4];
    u32 mesh_a_light_list;      /* 0x90 */
    u8 pad94[0xC];
    u32 rec_copy_ptr_a;      /* 0xA0 */
    u32 norms_ptr_a;      /* 0xA4 */
    u32 chan_dirs_ptr;      /* 0xA8 */
    u8 padAC[0x18];
    u32 emit_rec_b;      /* 0xC4 */
    u8 padC8[4];
    s32 mesh_b_flags;        /* 0xCC */
    u8 padD0[0x14];
    u32 rec_copy_ptr_b;      /* 0xE4 */
    u32 norms_ptr_b;      /* 0xE8 */
    u8 padEC[0x1C];
    u8 rec_copy_src_a[8];     /* 0x108 */
    u32 entries_a_ptr;     /* 0x110 */
    s32 entries_a_count;       /* 0x114 */
    u8 rec_copy_src_b[8];     /* 0x118 */
    u32 entries_b_ptr;     /* 0x120 */
    s32 entries_b_count;       /* 0x124 */
    CapEntry entries_a[0x1D]; /* 0x128..0x77F */
    CapEntry entries_b[0x1D]; /* 0x780..0xDD7 */
    SithWpNorm quad_norms[116]; /* 0xDD8..0x108F */
    F5Vec3f chan_dirs[29];/* 0x1090..0x11EB */
    u8 pad_11EC[0x18];/* 0x11EC..0x1203 */
} CapMixerBlock;

/* CaptionContext: first seen 0x41099724 */

/* CreditsLineMetricsSub: first seen 0x41099f80 */

/* CtxInner: first seen 0x41099f80 */
typedef struct CtxInner {

    u8 pad0[0x4];
    u8 y_offset_u8;
    u8 pad5[0xF];
    u32 face_list_ptr_u32;
    u8 pad18[0xC];
    u32 sub_ctx_ptr_u32;
} CtxInner;

/* CaptionCtxTable: first seen 0x41099f80 */

/* CreditsLayerRec: first seen 0x4109963c */
typedef LayerRec CreditsLayerRec;

/* CaptionCtx_4109963c: first seen 0x4109963c */

/* CaptionRec_410adec0: first seen 0x410adec0 */

/* CaptionCtx_410adec0: first seen 0x410adec0 */

/* CaptionRec_410999f4: first seen 0x410999f4 */

/* CaptionCtx_99f4: first seen 0x410999f4 */

/* CaptionCtxInit: first seen 0x410ae150 */
typedef struct CaptionCtxInit {

  u32 font_path_ptr_u32;
  u8 font_kind_u8;
  s8 desc_arg_a_s8;
  s8 desc_arg_b_s8;
  u8 pad_7;
  u32 reserved_word_u32;
  u32 slot_pair_table_ptr_u32;
  u32 pair_table_ptr_u32;
  u32 caption_recs_ptr_u32;
  s32 ctx_word_s32;
  u32 handle_table_buf;
  u16 slot_count_u16;
  u8 entry_count_u8;
  u8 pad_23;
  u32 font_desc_ptr_u32;
} CaptionCtxInit;

/* CaptionMetrics: first seen 0x4109c27c */
typedef struct CaptionMetrics {

    u8 pad_0[0x14];
    f32 pos_x;
    f32 pos_y;
} CaptionMetrics;

/* TitleCaptionMetricsRec: first seen 0x4109c27c */
typedef struct TitleCaptionMetricsRec {

    u8 pad_0[0x1E0];
    CaptionMetrics metrics;
    u8 pad_1fc[0xC];
    u8 color[3];
} TitleCaptionMetricsRec;

/* CaptionCtx_c27c: first seen 0x4109c27c */

/* TitleMenuCaptionCtx: first seen 0x4109e438 */
typedef struct TitleMenuCaptionCtx {

  u8 pad00[0x0c];
  u32 name_buf;
  u32 str10;
  u32 str14;
  u32 str18;
  u32 str1c;
  u8 pad20[0x0c];
  s32 action_slot0;
  u8 pad30[4];
  s32 action_slot2;
  s32 action_slot3;
  s32 action_slot4;
  u8 pad40[0x14];
  s16 chan0_pos_x;
  s16 chan0_pos_y;
  s16 chan1_pos_x;
  s16 chan1_pos_y;
  s16 chan2_pos_x;
  s16 chan2_pos_y;
  u8 pad60[0x18];
  f32 chan_scale_0;
  f32 chan_scale_1;
  f32 chan_scale_2;
  u8 pad84[0x2c];
  u8 name_len;
  u8 padb1[3];
  u16 chan_enable_mask;
  u8 padb6[2];
  f32 anim_t;
  u8 padbc[4];
  f32 str_delay_t;
  u8 padc4[4];
  u32 pending_str_ptr;
} TitleMenuCaptionCtx;

/* CaptionLayer: first seen 0x410aa00c */

/* CaptionStepObj: first seen 0x41099724 */
typedef struct CaptionStepObj {

    u32 text_cursor_ptr;
    u8 pad4[0x4];
    f32 step_timer;
    f32 fade_alpha;
    u32 chan_ready_mask;
    u8 step_state;
    u8 alloc_pending_flag;
    u8 done_flag;
    u8 pad_17;
    /* 0x18 */ s32 channel_bufs[16];
    /* 0x58 */ s32 scroll_pos;
    /* 0x5C */ f32 scroll_speed;
} CaptionStepObj; /* sizeof == 0x60 */

/* Chan4Ctx: first seen 0x410a9510 */

/* Elem60: first seen 0x4109fc88 */

/* Holder: first seen 0x4109fc88 */

/* Chan4Obj: first seen 0x4109fc88 */

/* ChanSlot: first seen 0x41088308 */

/* ChanSlot_4108861c: first seen 0x4108861c */

/* ChanSlot_41088908: first seen 0x41088908 */

/* ChanSlot_41088d08: first seen 0x41088d08 */

/* ChanSlot_41088d84: first seen 0x41088d84 */

/* ChanSlot_41088f04: first seen 0x41088f04 */

/* TitleSaveSlotCode: first seen 0x4109e2d4 */
typedef struct TitleSaveSlotCode {

    char s[4];
} TitleSaveSlotCode;

/* Sub88_A210: first seen 0x4108a210 */

/* Child_A210: first seen 0x4108a210 */

/* CreditsCtx: first seen 0x410999f4 */
typedef struct CreditsCtx {

    u32 text_cursor_ptr;
    u32 text_base_ptr;
    f32 line_pause_t;
    u8 padC[9];
    s8 cfg_digit;
    s8 quit_flag;
} CreditsCtx;

/* SlotA8248: first seen 0x410a8248 */

/* FxTableSlot: first seen 0x410af53c */
typedef struct FxTableSlot {

    u8 in_use_flag;
    u8 clear_flag_1;
    s8 sub_idx;
    u8 pad3;
    f32 float_arg_4;
    f32 float_arg_8;
    s32 zero_word_c;
    u8 mtx_buf[0x40];
    u8 sub_block_ptr[0x44];
    u32 out_ptr_slot;
    s32 serial_no;
} FxTableSlot;

/* FxTableSubDesc: first seen 0x410af53c */
typedef struct FxTableSubDesc {

    u8 pad0[0x10];
    s32 hob_flags;
    u8 pad14[0x84];
} FxTableSubDesc;

/* FxTableCtx: first seen 0x410af53c */
typedef struct FxTableCtx {

    FxTableSubDesc subs[8];
    s32 pad4C0;
    s32 next_serial_no;
    FxTableSlot slots[12];
} FxTableCtx;

/* GsmLarParamDst: first seen 0x410b2eb0 */
typedef struct GsmLarParamDst {

    s16 larp_0, larp_1, larp_2, larp_3, larp_4, larp_5, larp_6, larp_7;
} GsmLarParamDst;

/* GsmSynthCtx: first seen 0x410b2eb0 */
typedef struct GsmSynthCtx {

    u8 pad0[0x168];
    GsmLarParamDst entries[2];
    s16 idx;
} GsmSynthCtx;

/* TitleSaveNameBuf: first seen 0x4109a480 */
typedef struct TitleSaveNameBuf {

    u8 raw[9];
} TitleSaveNameBuf;

/* PageGridDrawNode: first seen 0x410aacbc */
typedef struct PageGridDrawNode {

    u32 next;
    u32 link_pad;
    u32 mtx_node_ptr;
} PageGridDrawNode;

/* DrawList: first seen 0x410aacbc */
typedef struct DrawList {

    u32 pad00;
    u32 list_head;
} DrawList;

/* DrawSlot_A210: first seen 0x4108a210 */

/* DriverCtx: first seen 0x4109d6fc */

/* DriverCtx_fc88: first seen 0x4109fc88 */

/* DualBoxLayerRec: first seen 0x410a0540 */
typedef UiLayerRec DualBoxLayerRec;

/* DualLayerBox: first seen 0x410a0540 */
typedef struct DualLayerBox {

    UiLayerRec a;
    UiLayerRec b;
    u8 pad_78[0x14];
    s8 active_flag;
    u8 pad_8d;
    u16 tex_id;
} DualLayerBox;

/* PanelSpinTransformNode: first seen 0x410a853c */
typedef struct PanelSpinTransformNode {

    u32 prev_ptr;
    u8 pad4[0xC];
    u8 transform_mtx[4];
} PanelSpinTransformNode;

/* PanelSpinTextObj: first seen 0x410a853c */
typedef struct PanelSpinTextObj {

    u32 next;
    u8 pad4[0x24];
    u8 tint_byte_r_u8;
    u8 tint_byte_g_u8;
    u8 tint_byte_b_u8;
} PanelSpinTextObj;

/* PanelSpinSlotElem: first seen 0x410a853c */
typedef struct PanelSpinSlotElem {

    u8 pad0[0x4];
    s32 row_idx;
    u8 item_kind_u8;
    u8 pad9[0x17];
    u32 inst_record_ptr_u32;
    f32 spin_phase;
    u32 text_obj_ptr_u32;
    u32 alt_label_str_ptr_u32;
    u32 label_str_ptr_u32;
} PanelSpinSlotElem;

/* Elem5C: first seen 0x410892c4 */

/* Elem5C_41089340: first seen 0x41089340 */

/* Elem5C_4108944c: first seen 0x4108944c */

/* Elem_88ca0: first seen 0x41088ca0 */

/* FadeColor: first seen 0x410a0cc0 */
typedef union FadeColor {

  s32 w;
  struct 
  {
#ifdef PC_PORT
    u8 color_r;
    u8 pad0[3];
#else
    u8 pad0[3];
    u8 color_r;
#endif
  } b;
} FadeColor;

/* FadeSubSlot: first seen 0x410a0784 */
typedef struct FadeSubSlot {

    u8 flag;
    u8 pad_1[0xF];
} FadeSubSlot;

/* FadeWork: first seen 0x4109963c */
typedef struct FadeWork {

    s32 fade_cell_a_s32;
    s32 fade_cell_b_s32;
    u8 pad_8[0xC];
    s8 fade_flag_a_s8;
    s8 fade_flag_b_s8;
    s8 fade_flag_c_s8;
    u8 pad_17[0x49];
} FadeWork;

/* AttractGearFlagArray: first seen 0x410a25ac */
typedef struct AttractGearFlagArray {

    u8 a[10];
} AttractGearFlagArray;

/* FollowerRec: first seen 0x41092ee4 */
typedef struct FollowerRec {

    u8 pad0[5];
    u8 slot_kind_5;
    u8 pad6[2];
    u32 slot_cell_ptr;
    u32 track_data_ptr;
} FollowerRec;

/* FontGridNode: first seen 0x4109e168 */
typedef struct FontGridNode {

    u8 pad_0[0x14];
    u32 next;
} FontGridNode;

/* FontGridCtx: first seen 0x4109e168 */
typedef struct FontGridCtx {

    u32 nodes[3];
    u8 pad_c[4];
    u32 node_list_head;
    u32 tail;
    u8 slot_nodes_buf[0xAC];
    s32 slot_ids[3];
    u8 pad_d0[4];
} FontGridCtx;

/* GearObj: first seen 0x410a25ac */

/* GearSlot: first seen 0x410a25ac */
typedef struct GearSlot {

    u32 obj;
    s32 pad4;
} GearSlot;

/* MeshFlags: first seen 0x410a3d58 */
typedef struct MeshFlags {

    u8 pad0[0x8];
    u32 mesh_flags_word;
} MeshFlags;

/* GfxItem: first seen 0x410a3d58 */
typedef struct GfxItem {

    u8 pad0[0x4];
    u32 mesh_flags_ptr;
    u8 pad8[0x4];
    u32 item_flags;
    u8 pad10[0x4];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
} GfxItem;

/* GfxSlot: first seen 0x410a3d58 */
typedef struct GfxSlot {

    u32 item_ptr;
} GfxSlot;

/* GlobalBase: first seen 0x4109e438 */

/* GlobalCfg: first seen 0x410a9348 */


/* JpegTileGridNode: first seen 0x410aaa78 */
typedef struct JpegTileGridNode {

  u8 wh_pair;
  u8 tile_w_src;
  u8 tile_h_hi;
  u8 tile_h_src;
  s16 cols;
  s16 rows;
  u8 pad_8[0x3240];
  u16 cell_ids_a[0x6C];
  u16 cell_ids_b[0x6C];
} JpegTileGridNode;

/* PageRecord: first seen 0x410a5250 */

/* GridItem: first seen 0x410a5250 */

/* Quad: first seen 0x410acd10 */
typedef struct Quad {

    s32 dl_len_words;
    s32 cmd_word;
    u32 tex_idx_word;
    s16 v0;
    s16 v1;
    s16 v2;
    s16 v3;
    s16 uv0;
    s16 uv1;
    s16 uv2;
    s16 uv3;
    s16 uv4;
    s16 uv5;
    s16 uv6;
    s16 uv7;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Quad;

/* SithSpriteTintAgeSub: first seen 0x410acd10 */
typedef struct GridNodeMtxLink { /* wave19_w1: renamed from SithSpriteTintAgeSub (world SithSpriteTintAgeSub=sSithSpriteTintAgeSub canon) */

    u32 link_ptr_0;
    u8 mtx[0x30];
} GridNodeMtxLink;

/* GridNode: first seen 0x410acd10 */
typedef struct GridNode {

    s16 width;
    s16 height;
    s16 tile_w;
    s16 tile_h;
    s16 cols;
    s16 rows;
    s16 num_tiles;
    s16 vtx_cols;
    s16 vtx_rows;
    s16 num_verts;
    GfxMatrixListNode mtx_list_node;
    GridNodeMtxLink mtx_link; /* wave19_w1 */
    RenderNode render_node;
    SlotDescRec batch_hdr;
    u32 verts;
    u32 quads;
    u32 tile_ids;
} GridNode;


/* GridState: first seen 0x410a5250 */
typedef struct GridState {

  GridItem items[18];
  u8 pad1B0[0x10];
} GridState;

/* TitleLetterWheelHandle: first seen 0x4109a480 */
typedef struct TitleLetterWheelHandle {

    u8 pad_0[0x11EC];
    f32 wheel_angle_vel;
    u8 pad_11F0[4];
    s32 spin_timer;
} TitleLetterWheelHandle;

/* HandleObj: first seen 0x4109e438 */
typedef struct HandleObj {

  u8 pad00[0x11ec];
  f32 wheel_angle_vel;
  f32 stored_default_f;
  f32 spin_timer;
  f32 wheel_y_offset;
  f32 wheel_tilt_angle;
} HandleObj;

/* HudObj: first seen 0x410a7220 */

/* InstNode: first seen 0x410ac00c */
typedef struct InstNode {

    u32 next; /* HANDLE of struct InstNode* next (Wave25-W6 chained pilot, duplicate-def twin) */
    u32 prev; /* HANDLE of struct InstNode* prev (Wave25-W6 chained pilot, duplicate-def twin) */
    u16 age;
    u16 rec_idx;
    u8 tex_state;
    u8 pad_d;
    u8 tex_state_copy;
    u8 mode_bits;
    u32 block_ptr;
    u16 pinned;
    u16 pad_16;
} InstNode;

/* InstRec_410aaa78: first seen 0x410aaa78 */

/* PageGridItemColor: first seen 0x410ab45c */

/* JpegInfo: first seen 0x41096ec0 */
typedef struct JpegInfo {

    u8 pad_0[0x2C];
    u16 w;
    u16 h;
} JpegInfo;

/* JpegOpenCfg_410aaa78: first seen 0x410aaa78 */

/* LayerHolder: first seen 0x410a647c */

/* ListHdr: first seen 0x410abddc */
typedef struct ListHdr {

    u8 pad0[4];
    u32 list_head;
} ListHdr;

/* ListPair: first seen 0x410a853c */

/* Local_col: first seen 0x4108c878 */
typedef struct Local_col {

        u8 r;
        u8 g;
        u8 b;
        u8 pad[0x3d];
    
} Local_col;

/* SithAttachTransformFrame: first seen 0x4108b934 */
typedef struct SithAttachTransformFrame {

    f32 attach_off_x;
    f32 attach_off_y;
    f32 attach_off_z;
    u8 pad_24[0x34];
    f32 world_pos_x;
    f32 world_pos_y;
    f32 world_pos_z;
    u8 pad_end[0x34];
  
} SithAttachTransformFrame;

/* TitleArtworkMenuFrame: first seen 0x4109a480 */
typedef struct TitleArtworkMenuFrame {

        char buf2[0x40];
        CanvasState canvas_state;
        u8 mat84[0x9C];
        F5ColorRGBA col120;
        u8 pad_124[0x3C];
        char buf1[0x40];
        F5ColorRGBA col1A0;
        u8 pad_1A4[0x3C];
    
} TitleArtworkMenuFrame;

/* M2cAutoStruct_blend_layer_pair_composite_temp_a1: first seen 0x410a4398 */

/* M2cAutoStruct_blend_layer_pair_composite_temp_a2: first seen 0x410a4398 */

/* M2cAutoStruct_init_sound_channel_slot_volume250_and_id_clear_current_arg0: first seen 0x41088f90 */

/* SithTemplateThingView: first seen 0x4108fad0 */
typedef struct SithTemplateThingView {

  u8 pad_0[0x4];
  u8 template_type_u8;
  u8 pad_1[0x83];
  u32 entry_table_ptr_u32;
  u8 pad_2[0x4];
  u8 render_type_u8;
  u8 pad_3[0x6B];
  u32 slot_list_ptr_u32;
} SithTemplateThingView;

/* SithSwapTableMgrView: first seen 0x4108fad0 */
typedef struct SithSwapTableMgrView {

  u8 pad_0[0x8];
  s32 swap_table_ptr_s32;
  s32 swap_offset_s32;
} SithSwapTableMgrView;

/* SithTemplateSwapSlot: first seen 0x4108fad0 */
typedef struct SithTemplateSwapSlot {

  s16 entry_id_masked_s16;
  s8 entry_code_s8;
  u8 pad_end[0x1];
} SithTemplateSwapSlot;

/* SithSectorTintBytes: first seen 0x4108ff10 */
typedef struct SithSectorTintBytes {
 u8 pad_0[0x8]; s8 diff_x; s8 diff_y; s8 diff_z; 
} SithSectorTintBytes;

/* TitleLetterWheelCtx: first seen 0x4109d990 */
typedef struct TitleLetterWheelCtx {
    u32 list_next_ptr_u32;
    u8 pad_0[0x8];
    u32 list_prev_word_u32;
    u8 pad_10[0xC];
    u8 wheel_mtx_a[0x34];
    u8 wheel_mtx_b[0x11DC - 0x40];
    f32 wheel_angle_vel;
    f32 wheel_angle;
    f32 spin_timer;
    f32 wheel_y_offset;
    f32 buffer_scale;
    u8 prev_char_idx_u8;
} TitleLetterWheelCtx;

/* SithTimerDeadlineRec: first seen 0x4108cf04 */
typedef struct SithTimerDeadlineRec {

  s32 timer_flags_s32;
  u8 pad_0[0x14];
  s32 deadline_msec_s32;
} SithTimerDeadlineRec;

/* F5Mtx3x4: first seen 0x410aacbc */
typedef struct F5Mtx3x4 {

    u32 w[12];
} F5Mtx3x4;

/* PageGridMatEntry: first seen 0x410aacbc */
typedef struct PageGridMatEntry {

    F5Mtx3x4 m;
    u32 pad30;
} PageGridMatEntry;

/* MatWrap: first seen 0x410a25ac */
typedef TextPageObj MatWrap;

/* MatWrapU: union canon of the MatWrap object (0x34 B) -- TextPageObj view
 * (attract_gear_logo_update entry->mat, (u8*)mat+4 matrix) and the gs 0x410a3510
 * view {u8 pad00[4]; f32 m[12]@+4} (attract_factor_letters_update mw->m). Same object:
 * both callers reach it through hob_submesh_name_lookup HobSubmeshEntry* and
 * caller_a calls caller_b. Named union members (GCC 2.95 C). */
typedef union MatWrapU {
    TextPageObj t;
    struct {
        u8 pad00[4];
        f32 m[12];
    } g;
} MatWrapU;

/* GlowRec: first seen 0x410a3510 (gs body, verbatim) */
typedef struct GlowRec {
    u8 pad00[8];
    f32 pos_xy[2];
    f32 glow_decay_t;
    u8 pad14[0x18];
    f32 glow_osc_amp;
} GlowRec;

/* AttractLogoPartNames: first seen 0x410a3510 (gs body, verbatim) */
typedef struct AttractLogoPartNames {
    s32 a[7];
} AttractLogoPartNames;

/* MedalObj: first seen 0x410a0cc0 */
typedef struct MedalObj {

  u8 pad_0[0x57];
  u8 quad_alpha;
  u8 pad_58[0xCC];
  f32 x;
  f32 y;
  u8 pad_12c[0xF];
  u8 sprite_alpha;
} MedalObj;

/* MenuCtx: first seen 0x4109ccec */
typedef struct MenuCtx {

    u8 pad_00[0x04];
    s32 menu_id;
    u8 pad_08[0x24];
    s32 slot_actions[8];
    u8 pad_4C[0x64];
    u8 sel_idx;
    u8 sel_count;
    u8 pad_B2[0x02];
    u16 slot_enable_mask;
    u8 pad_B6[0x02];
    f32 shadow_t;
    f32 sine_phase_t;
    u8 pad_C0[0x0C];
    f32 slot_x_bases[8];
    u8 pad_EC[0x20];
    f32 title_cur_x;
} MenuCtx;

/* LevelSelectPanelCtx: promoted 0x200 level-select menu-panel object.
 * One object, four TU spellings anchored in level_select_screen_run
 * (0x410a5250): local MenuInfo menu passed by &menu to
 * level_select_detail_panel_init (Arg0_a6bc4 view), level_select_treasures_panel_update
 * (Arg0_a7028 view) and level_select_score_panel_build (Arg0_a6d9c view).
 * Named union member form (SEQ_INST_N64 syncCrossU precedent); anonymous
 * unions are not promoted under GCC 2.95.2 C mode. */
typedef struct LevelSelectPanelCtx {
    u16 tex_ids[12];
    u8 tex_idx_map[17][0xA];
    u8 pad_C2[2];
    union {
        CaptionRec obj_rec_c4;
        TextObj objC4;
    } panel_obj_u;
    u16 tiles[10];
    CaptionPair coords[10];
    union {
        u32 layout;
        s32 layout_w;
        u32 layout_p;
    } head_layout;
    union {
        u32 layout;
        s32 layout_w;
        u32 layout_p;
    } score_layout;
    u16 tex_iq_gr;
    u16 tex_iq_g1;
    u16 tex_iq_g2;
    u16 grade_tile0_x;
    u8 pad_14C[0x2];
    s16 grade_tile1_x;
    u8 pad_150[0x4];
    union {
        LayerRec layer_rec;
        TextObj obj154;
    } grade_layer;
    union {
        LayerRec layer_rec;
        TextObj obj190;
    } grade_layer2;
    u8 pad1CC[0x34];
} LevelSelectPanelCtx;

/* MenuPage: first seen 0x410a9510 */
typedef struct MenuPage {

    u8 pad00[0x04];
    s32 id;
    s32 parent_id;
    u32 pad0C;
    u32 title_str;
    u8 pad14[0x18];
    s32 items[25];
    s32 sub_ids[8];
    u8 sel;
    u8 count;
    u8 padB2[2];
    u16 mask;
    u16 padB6;
    s32 anim_state;
    f32 anim_timer;
} MenuPage;

/* MenuRowDesc: first seen 0x410a7220 */
typedef struct MenuRowDesc {

    s8 tbl_id_byte;
    s8 mult;
    s8 inc;
    s8 pad_3;
    s16 str_a;
    s16 str_b;
} MenuRowDesc;



/* MeshAttr: first seen 0x410a25ac */
typedef struct MeshAttr {

    u8 pad00[8];
    s32 flags;
} MeshAttr;

/* MeshHdr: first seen 0x4108b720 */

/* ModeGfxCfg_41098020: first seen 0x41098020 */

/* FrontendCanvasModeEntry: first seen 0x41098020 */
typedef struct FrontendCanvasModeEntry {

    u16 w;
    u16 h;
    u8 height_extra_a;
    u8 height_extra_b;
    u8 with_coldtbl;
    u8 voice_count;
    u8 music_voices;
    u8 sfx_voices;
    u16 snd_freq;
    u16 studio_count;
    u16 pal_delta_kb;
    u16 arena_kb;
    u8 rect_arg_a;
    u8 rect_arg_b;
    u16 fb_offset_kb;
    u16 pad_16;
    s32 mode_flags;
} FrontendCanvasModeEntry;

/* F5Mtx4x4Buf: first seen 0x410aacbc */
#ifndef IJIM_SITH_WORLD_TYPES_H /* wave19_w1: world-first F5Mtx4x4Buf def wins in co-include */
typedef struct F5Mtx4x4Buf {

    u8 data[0x40];
} F5Mtx4x4Buf;
#endif

/* AttractGearPartNames: first seen 0x410a25ac */
typedef struct AttractGearPartNames {

    u32 a[10];
} AttractGearPartNames;

/* SceneBundleZoomNode: first seen 0x410ac4ac */
typedef struct SceneBundleZoomNode {

  u32 next_node_ptr_u32;
  u8 pad0[0x10];
  f32 proj_x;
  f32 proj_y;
} SceneBundleZoomNode;

/* NodePart: first seen 0x410a455c */
typedef struct NodePart {

    u8 pad_0[8];
    s32 dl_cmd;
    s32 flags;
    u8 pad_10[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} NodePart;

/* Obj: first seen 0x41092bf0 */

/* SithThingFlags2Alias: first seen 0x41089670 */
typedef SithThingFlags2Sub SithThingFlags2Alias;

/* SithExplosionColorSub: first seen 0x41089670 */
typedef struct SithExplosionColorSub {

  u8 sub_flag_0;
  u8 r;
  u8 g;
  u8 b;
  f32 color_intensity;
} SithExplosionColorSub;

/* SithExplosionObj: first seen 0x41089670 */
typedef struct SithExplosionObj {

  u32 obj_flags_lo;
  u8 pad4[0xC];
  u16 tmpl_cache_id;
  u8 pad12[2];
  s32 blast_age_time;
  u8 pad18[0xC];
  u32 spawn_arg_c;
  u32 spawn_arg_d;
  u8 pad2C[0x14];
  u8 spawn_arg_b[0x30];
  u8 spawn_arg_a[0x3C];
  SithExplosionColorSub color_sub;
  u8 padB4[0x50];
  SithThingFlags2Sub explosion_sub;
} SithExplosionObj;

/* ParticleInterpSlot: first seen 0x410aec24 */
typedef struct ParticleInterpSlot {

    f32 scale_x;
    f32 scale_y;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
    u16 vec_idx_base;
    u8 padE[0x2];
    s16 pos_x256;
    s16 pos_y256;
    s16 pos_z256;
    u8 pad16[0xA];
    f32 spin_angle;
    u8 pad24[0x8];
    f32 age_t;
    f32 lifetime_t;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    f32 vel_dt_scale;
    f32 spin_base;
    u32 expired_flag;
} ParticleInterpSlot;

/* ParticleInterpDesc: first seen 0x410aec24 */
typedef struct ParticleInterpDesc {

    u8 pad0[0x4];
    f32 span_total;
    u32 vec_table_ptr;
    u8 padC[0x8];
    u16 desc_flags;
    u16 entry_count;
    u32 color_table_ptr;
    u8 pad1C[0x24];
    f32 range_lo;
    f32 range_hi;
    u8 pad48[0x4];
    f32 scale_lo;
    f32 scale_hi;
    u8 pad54[0x28];
    f32 src_vel_x;
    f32 src_vel_y;
    f32 src_vel_z;
    f32 pos_y_floor;
    f32 bounce_factor;
    f32 kick_scale;
    u16 vec_idx_base;
} ParticleInterpDesc;

/* Obj8ee60: first seen 0x4108ee60 */

/* Sub1F8: first seen 0x410928d8 */

/* Obj928: first seen 0x410928d8 */

/* SithThingTimerRec: first seen 0x41093a90 */
typedef struct SithThingTimerRec {

    s32 timer_flags_s32;
    u8 pad_0[0x18];
    s32 deadline_msec_s32;
    s16 delay_msec_s16;
} SithThingTimerRec;

/* CreditsScrollCtx: first seen 0x41099f80 */
typedef struct CreditsScrollCtx {

    u32 text_buf_ptr;
    u8 pad4[0xC];
    s32 chan_mask_bits;
    u8 pad14;
    u8 done_flag;
    u8 pad16[0x2];
    u32 line_buf_0;
    u32 line_buf_1;
    u32 line_bufs[14];
    f32 scroll_pos;
    f32 scroll_speed;
} CreditsScrollCtx;

/* ObjA4d4c: first seen 0x410a4d4c */

/* SithThingSubFlagsView: first seen 0x41090e58 */

/* SithThingColorState: first seen 0x41090e58 */
typedef struct SithThingColorState {

    u8 color_mode_4;
    u8 r, g, b;
    f32 color_intensity_f;
} SithThingColorState;

/* SithThingColorTarget: first seen 0x41090e58 */
typedef struct SithThingColorTarget {

    s32 flags;
    u8 pad4[0x84];
    u32 sub88_ptr;
    u8 pad8C[4];
    u8 kind_low3;
    u8 pad91[0x1B];
    SithThingColorState color_state;
} SithThingColorTarget;

/* SceneBundleQuadCmd: first seen 0x410ac1c0 */
typedef struct SceneBundleQuadCmd {

    u32 dl_len_words;
    u32 cmd_word;
    u32 tex_idx_word;
    s16 vtx_idx_0;
    s16 vtx_idx_1;
    u16 vtx_idx_2;
    s16 vtx_idx_3;
    s16 uv0_s;
    s16 uv0_t;
    s16 uv1_s;
    s16 uv1_t;
    s16 uv2_s;
    s16 uv2_t;
    s16 uv3_s;
    s16 uv3_t;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
} SceneBundleQuadCmd;

/* SceneBundleGradQuadObj: first seen 0x410ac1c0 */
typedef struct SceneBundleGradQuadObj {

    u8 pad0[8];
    u32 c_slot_ptr;
    u32 pair_head_ptr;
    u8 pad1[0x30];
    u8 pending_pair_ptr[8];
    u32 render_dl_cmd;
    u32 render_flags;
    u8 pad2[4];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
    u8 pad3[8];
    u32 render_owner_ptr;
    u32 bc_slot_ptr;
    u8 pad4[0x1C];
    u8 batch_hdr_bytes[8];
    u32 slot_ptr_copy;
    u32 batch_quad_count;
    SceneBundleQuadCmd req_sub;
    s16 bc_head_word;
    s16 scale_be_neg;
    s16 vtx0_z;
    s16 vtx0_pad;
    s16 vtx1_x;
    s16 vtx1_y;
    s16 vtx1_z;
    s16 vtx1_pad;
    s16 vtx2_x;
    s16 vtx2_y;
    s16 vtx2_z;
    s16 vtx2_pad;
    s16 vtx3_x;
    s16 scale_d6_neg;
    s16 vtx3_z;
    s16 vtx3_pad;
    s16 vtx4_x;
    s16 vtx4_y;
    s16 vtx4_z;
    s16 vtx4_pad;
    s16 vtx5_x;
    s16 vtx5_y;
    s16 vtx5_z;
    s16 vtx5_pad;
    u8 grad_pixels_a[0x10];
    u8 grad_pixels_b[0x10];
    u16 tex_id_word;
    u16 tex_pad;
    LayerRec sprite_rect;
    s16 tex_desc_idx;
    s16 tail_pad;
} SceneBundleGradQuadObj;

/* SceneBundleZoomObj: first seen 0x410ac4ac */
typedef struct SceneBundleZoomObj {

  u32 next_handle;
  u8 pad0[0xC];
  u8 mat_block_ptr[0x47];
  u8 line_alpha;
  u8 pad1[0x84];
  s16 coord_lo_x;
  s16 coord_lo_y;
  u8 pad2[4];
  s16 coord_hi_x;
  s16 coord_hi_y;
  u8 pad3[0x28];
  SceneBundleZoomNode child_node;
  u8 pad4[0x14C - 0x12C];
  u16 table_idx_u16;
} SceneBundleZoomObj;

/* CaptionDualSlotToggle: first seen 0x410adbe4 */
typedef struct CaptionDualSlotToggle {

    u8 pair_toggle;
    s8 pair_state;
    u8 pad2[2];
    f32 alpha_f;
    u8 chan_id_8;
    u8 base_idx_9;
    s16 float_arg_a;
    s16 float_arg_c;
    u8 padE[2];
    F5S32Long saved_state_word;
} CaptionDualSlotToggle;

/* SithSoundPlaySlot: first seen 0x410904a0 */
typedef struct SithSoundPlaySlot {

    u8 pad0[5];
    u8 sound_kind_6;
    u8 pad6[2];
    s32 play_handle;
} SithSoundPlaySlot;

/* OutObj: first seen 0x41090120 */

/* OutRec_9f584: first seen 0x4109f584 */

/* OwnerRec: first seen 0x41092ee4 */
typedef struct OwnerRec {

    u8 pad0[0x8C];
    u32 slots;
    u8 pad90[0xDC - 0x90];
    u32 row_base_ptr;
    u32 puppet_sub;
} OwnerRec;

/* Pad10: first seen 0x410a1860 */

/* PageObj: first seen 0x410aacbc */
typedef struct PageObj {

    u32 pad00;
    s16 w;
    s16 h;
    PageGridDrawNode nodes_a[9];
    PageGridDrawNode nodes_b[9];
    u32 padE0;
    PageGridMatEntry src_mats[9];
    PageGridMatEntry dst_mats[9];
    u8 pad48C[0x8F0];
    SithWpNorm verts[1];
} PageObj;

/* RgbS8Triplet: first seen 0x410984e0 */
typedef struct RgbS8Triplet {

    s8 r;
    s8 g;
    s8 b;
} RgbS8Triplet;

/* PanelCtx_410a9464: first seen 0x410a9464 */


/* ParticleTexEntry: first seen 0x410af3e0 */
typedef struct ParticleTexEntry {

    s32 entry_name_id;
    f32 entry_count_f;
    u8 pad8[4];
    u8 use_flag_c;
    u8 padD[0x87];
    s16 tex_id_first;
    u8 pad96[2];
} ParticleTexEntry;

/* ParticleTexTableCtx: first seen 0x410af3e0 */
typedef struct ParticleTexTableCtx {

    ParticleTexEntry entries[8];
    s32 count;
} ParticleTexTableCtx;

/* PartDesc: first seen 0x410a48c4 */
typedef struct PartDesc {

    u32 name;      /* 0x00 (sp+0x10) */
    f32 tex_count_f;         /* 0x04 (sp+0x14) */
    u32 size_table_ptr;       /* 0x08 (sp+0x18) */
    u32 pad_0c;      /* 0x0C (sp+0x1C) */
    s32 flags;       /* 0x10 (sp+0x20) */
    s16 desc_flags;         /* 0x14 (sp+0x24) */
    s16 color_count;         /* 0x16 (sp+0x26) */
    u32 color_table_ptr;       /* 0x18 (sp+0x28) */
    f32 emit_rate_min;         /* 0x1C (sp+0x2C) */
    f32 emit_rate_max;         /* 0x20 (sp+0x30) */
    f32 timer_jitter;         /* 0x24 (sp+0x34) */
    u8 pad_28[0xC];  /* 0x28..0x33 */
    f32 pos_range_x;         /* 0x34 (sp+0x44) */
    f32 pos_range_y;         /* 0x38 (sp+0x48) */
    f32 pos_range_z;         /* 0x3C (sp+0x4C) */
    u32 pad_40;      /* 0x40 (sp+0x50) */
    f32 spin_rate_lo;         /* 0x44 (sp+0x54) */
    f32 spin_rate_hi;         /* 0x48 (sp+0x58) */
    f32 scale_lo;         /* 0x4C (sp+0x5C) */
    f32 scale_hi;         /* 0x50 (sp+0x60) */
    f32 lifetime_base;         /* 0x54 (sp+0x64) */
    f32 lifetime_range;         /* 0x58 (sp+0x68) */
    f32 vel_base_x;         /* 0x5C (sp+0x6C) */
    f32 vel_base_y;         /* 0x60 (sp+0x70) */
    f32 vel_base_z;         /* 0x64 (sp+0x74) */
    f32 vel_range_x;         /* 0x68 (sp+0x78) */
    f32 vel_range_y;         /* 0x6C (sp+0x7C) */
    f32 vel_range_z;         /* 0x70 (sp+0x80) */
    f32 vel_scale_base;         /* 0x74 (sp+0x84) */
    f32 vel_scale_range;         /* 0x78 (sp+0x88) */
    f32 accel_x;         /* 0x7C (sp+0x8C) */
    f32 accel_y;         /* 0x80 (sp+0x90) */
    f32 accel_z;         /* 0x84 (sp+0x94) */
    f32 floor_y;         /* 0x88 (sp+0x98) */
    f32 bounce_factor;         /* 0x8C (sp+0x9C) */
    f32 kick_scale;         /* 0x90 (sp+0xA0) */
    u8 pad_94[0x2C]; /* total 0xC0 -> sp frame 0x120 */
} PartDesc;

/* ParticleEmitterInitRec: first seen 0x410af2ec */
typedef struct ParticleEmitterInitRec {

  u8 pad0[0x18];
  u32 self_link_ptr;
  u32 sub_node_ptr;
  u8 identity_mtx_ptr[0x30];
  u8 hob_node_buf[0x48];
  s32 serial_id;
} ParticleEmitterInitRec;

/* ParticleSlotInitRec: first seen 0x410af2ec */
typedef struct ParticleSlotInitRec {

  u8 pad0[8];
  u8 color_r;
  u8 color_g;
  u8 color_b;
  u8 color_a;
  u8 padC[2];
  u16 flags;
  u8 pad10[0x3C];
} ParticleSlotInitRec;

/* ParticleDesc: first seen 0x410ae6b0 */
typedef struct ParticleDesc {

    u8 pad0[0x1C];
    f32 emit_rate_min;
    f32 emit_rate_max;
    f32 timer_jitter;
    u8 pad28[0x70];
} ParticleDesc;

/* UiParticlePhaseDesc: first seen 0x410ae96c */
typedef struct UiParticlePhaseDesc {

    u8 pad0[0x4];
    f32 idx_modulus;
    u8 pad8[0xC];
    u16 desc_flags;
    u8 pad16[0x12];
    f32 base_pos_x;
    f32 base_pos_y;
    f32 base_pos_z;
    f32 rand_range_x;
    f32 rand_range_y;
    f32 rand_range_z;
    u8 pad40[0x8];
    f32 spin_rand_range;
    u8 pad4C[0x8];
    f32 lifetime_base;
    f32 lifetime_range;
    f32 vel_base_x;
    f32 vel_base_y;
    f32 vel_base_z;
    f32 vel_range_x;
    f32 vel_range_y;
    f32 vel_range_z;
    f32 vel_scale_base;
    f32 vel_scale_range;
    u8 pad7C[0x18];
    u16 tex_idx_base;
} UiParticlePhaseDesc;

/* ParticleEmitter: first seen 0x410ae6b0 */

/* ParticleSlot_WidthFoldHelperCaller: first seen 0x410ae6b0 */
typedef UiParticleSlot ParticleSlot_WidthFoldHelperCaller;

/* ParticleSlot_ParticlePhaseInit: first seen 0x410ae96c */
typedef UiParticleSlot2 ParticleSlot_ParticlePhaseInit;

/* ParticleSys: first seen 0x410ae6b0 */
typedef struct ParticleSys {

    ParticleDesc descs[8];
    u32 pad4C0;
    s32 sys_size_bytes;
    ParticleEmitter emitters[12];
    UiParticleSlot slots[300];
} ParticleSys;

/* UiParticlePhaseSys: first seen 0x410ae96c */
typedef struct UiParticlePhaseSys {

    u8 pad0[0xC18];
    UiParticleSlot2 slots[300];
    u8 pad6528[0x6528 - (0xC18 + 300 * 0x4C)];
    s32 count;
} UiParticlePhaseSys;

/* PivotInfo: first seen 0x410a25ac */

/* PlayerCtrl: first seen 0x41088a70 */

/* PlayerCtrl_41088dcc: first seen 0x41088dcc */

/* PlayerCtrl_41088fe8: first seen 0x41088fe8 */

/* PlayerCtrl_4108d5ec: first seen 0x4108d5ec */

/* Pos64: first seen 0x41092788 */

/* RectCmd: first seen 0x410a7220 */
typedef struct RectCmd {

    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u8 r;
    u8 g;
    u8 b;
    u8 flags;
} RectCmd;

/* RenderCtx: first seen 0x410a7220 */

/* SithPuppetRowEntry: first seen 0x41090d40 */
typedef struct SithPuppetRowEntry {

  s16 puppet_row_idx_s16;
} SithPuppetRowEntry;

/* SaveHeader: first seen 0x410a5250 */

/* SaveHeader_6280: first seen 0x410a6280 */

/* ScaleTbl: first seen 0x410999f4 */
typedef struct ScaleTbl {

    f32 v[16];
} ScaleTbl;

/* SceneBundle: first seen 0x410aa2a0 */
typedef struct SceneBundle {

    u16 cell_w;
    u16 cell_h;
    s16 grid_cols;
    s16 grid_rows;
    BundlePtrSlot ptr_slots[2][9];
    BundleMtxNode mtx_nodes[2][9];
    RenderNode render_nodes[2][9];
    SlotDescRec batch_hdrs[2][9];
    SithWpNorm verts_ptr[260];
    BundleQuad quad_ptrs_a[9][12];
    BundleQuad quad_ptrs_b[9][12];
    s16 tex_ids_a[108];
    s16 tex_ids_b[108];
} SceneBundle;

/* SceneNode: first seen 0x410984e0 */
typedef struct SceneNode {

    u32 next;
    s32 draw_flags;
    u32 sub;
    u8 pad_c[0x34];
} SceneNode;

/* SceneSub: first seen 0x410984e0 */
typedef struct SceneSub {

    s32 node_ptr;
    f32 mtx[12];
    u8 pad_34[0xC];
} SceneSub;

/* ScreenCfg: first seen 0x410a9510 */

/* ScreenDim: first seen 0x410aa00c */

/* SlotDesc: first seen 0x4108af3c */

/* SlotDesc_4108b074: first seen 0x4108b074 */

/* SlotEntry: first seen 0x4108b074 */
typedef struct SlotEntry {

    s16 val;
    u8 flags;
    u8 slot_pad;
} SlotEntry;

/* SlotGrid: first seen 0x410ac00c */

/* SlotState: first seen 0x4108af3c */
typedef struct SlotState {

    s16 val;
    u8 flags;
    u8 pad3;
} SlotState;

/* SlotStateTbl: first seen 0x4108af3c */
typedef struct SlotStateTbl {

    u8 pad0[8];
    SlotState slots[1];
} SlotStateTbl;

/* SithInventorySlotTable: first seen 0x4108b074 */
typedef struct SithInventorySlotTable {

    u16 cur_slot, active_slot, slot_state_tbl_ptr_word, state_word_6;
    SlotEntry entries[128];
} SithInventorySlotTable;

/* SoundSlot: first seen 0x41087c0c */

/* SoundSlot91c0: first seen 0x410891c0 */

/* SpliceNode: first seen 0x410a455c */
typedef struct SpliceNode {

    u8 pad_0[0x14];
    u32 next;
    u8 pad_18[0xC];
    u8 mtx[0x30];
    NodePart part;
} SpliceNode;

/* GsmLarParamSrc: first seen 0x410b2eb0 */
typedef struct GsmLarParamSrc {

    s16 larc_0, larc_1, larc_2, larc_3, larc_4, larc_5, larc_6, larc_7;
} GsmLarParamSrc;

/* StagePairCtx: first seen 0x4109a480 */
typedef struct StagePairCtx {

    s32 sweep_arg_0;
    s32 stream_key_src_4;
    f32 sweep_arg_8;
    u8 pad_C[4];
    u8 mode_code_u8;
    u8 pad_11;
    u8 stream_base_pending;
    u8 pad_13;
    s32 sweep_out_word;
    s32 thresh_flag;
    u32 render_head_ptr;
    u32 render_head;
    u8 identity_mtx[0x40];
} StagePairCtx;

/* AttractLogoTitleStr: first seen 0x410a3d58 */
typedef struct AttractLogoTitleStr {

    char s[10];
} AttractLogoTitleStr;

/* TileSubMap: first seen 0x4109dec4 */

/* TileCfgHeader: first seen 0x4109dec4 */
typedef struct TileCfgHeader {

  u8 w;
  u8 h;
  u8 pad2;
  u8 pad3;
} TileCfgHeader;

/* StreamMsg: first seen 0x4109dec4 */
typedef struct StreamMsg {

  u8 pad0[0xC];
  s32 type;
  u8 name[0x20];
  s32 title_asset_word;
  u32 cfg_hdr;
  u32 sub_map;
} StreamMsg;

/* TitleStreamLoadReq: first seen 0x4109f8c4 */
typedef struct TitleStreamLoadReq {

    u8 pad_0[0xC];
    s32 req_kind_3;
    char stream_name[0x20];
    s32 stream_key;
    s32 tile_map_ptr;
    u32 sub_map_ptr;
} TitleStreamLoadReq;

/* SithSoundClassEntry: first seen 0x4108bb90 */
typedef struct SithSoundClassEntry {

    u8 pad0[0x11A];
    u8 lookup_key_u8;
    u8 pad11B;
} SithSoundClassEntry;

/* SithHeadAttachEntry: moved to f5_ovl_types.h (with WorldCtx.sub23_recs owner) */

/* Sub68: first seen 0x4108bb90 */

/* SithAiClassTableEntry: first seen 0x4108bb90 */
typedef struct SithAiClassTableEntry {

    u8 pad0[0x2E];
    u8 lookup_key_u8;
    u8 pad2F[0xD30 - 0x2F];
} SithAiClassTableEntry;

/* HobSubmeshNode: first seen 0x410a25ac */
typedef struct HobSubmeshNode {

    u8 pad00[4];
    u32 attr;
    u8 pad08[4];
    s32 flags;
    u32 mat_ptr;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad18[4];
    u8 alpha2;
} HobSubmeshNode;

/* MeshSubDesc: first seen 0x410a25ac */
typedef struct MeshSubDesc {

    union {
        u32 slot0;
        s32 flag0;
    } flag0_view;
    u32 slot4;
    u32 nodes;
} MeshSubDesc;

/* HobSubmeshEntry: first seen 0x410a25ac */
typedef struct HobSubmeshEntry {

    u32 next;
    u32 desc;
    u32 mat;
} HobSubmeshEntry;

/* AttractLetterSubNode: first seen 0x410a3d58 */
typedef struct AttractLetterSubNode {

    u32 prev_ptr;
    u32 wp_entry_ptr;
    u32 pos_bytes_ptr;
} AttractLetterSubNode;

/* SubNode_410ac7f4: first seen 0x410ac7f4 */

/* SubObj4: first seen 0x410a3d58 */

/* SubPos: first seen 0x410a3d58 */

/* TextPageTagPrefix: first seen 0x41096ec0 */
typedef struct TextPageTagPrefix {

    s32 tag_word0;
    u16 tag_tail;
} TextPageTagPrefix;



/* SceneBundleGradTableEntry: first seen 0x410ac1c0 */
typedef struct SceneBundleGradTableEntry {

    s16 tbl_word_0;
    s16 tbl_word_2;
    s16 tbl_word_4;
    s16 tbl_word_6;
} SceneBundleGradTableEntry;

/* SceneBundleZoomOffsetEntry: first seen 0x410ac4ac */
typedef struct SceneBundleZoomOffsetEntry {

  f32 offset_x;
  f32 offset_y;
} SceneBundleZoomOffsetEntry;

/* TblSlot: first seen 0x4108da38 */

/* TblSlotEntry: first seen 0x4109cbe0 */
typedef struct TblSlotEntry {

    u16 off_str_idx;
    u16 on_str_idx;
    u8 opt_bit;
    u8 entry_ptr_byte;
} TblSlotEntry;

/* TexDescCfg: first seen 0x410aa2a0 */

/* TexDescObj: first seen 0x410984e0 */
typedef struct TexDescObj {

    u8 pad_0[0x124];
    f32 dot_pos_x;
    f32 dot_pos_y;
} TexDescObj;

/* TexDescReq: first seen 0x41096ec0 */
typedef struct TexDescReq {

    u8 pad_0[8];
    TextPageTagPrefix tag;
    u8 pad_e[0x8];
    u32 pixel_buf_ptr;
    u8 pad_1c[0x20];
    u32 name_ptr;
    u16 tile_w;
    u16 tile_h;
    u8 mips;
    u8 pad_45[3];
    u32 flags;
    u8 pad_4c[4];
    u32 jpeg_info_ptr;
    u8 pad_54[4];
} TexDescReq;

/* TexDescGradReq: first seen 0x410976f8 */
typedef struct TexDescGradReq {

    u32 pixels;
    u32 palette;
    u8 pad_8[0x1C];
    u32 name_ptr;
    u16 tile_w;
    u16 tile_h;
    s8 mips;
    u8 pad_2d[3];
    s32 flags;
    s32 color_rgba;
    u8 pad_38[8];
} TexDescGradReq;

/* TexDesc_410acd10: first seen 0x410acd10 */

/* TexDesc_ac1c0: first seen 0x410ac1c0 */

/* TexSub: first seen 0x410a20e4 */

/* TexItem: first seen 0x410a20e4 */
typedef struct TexItem {

    u8 pad0[0xC];
    u32 layer;
} TexItem;

/* TexMat: first seen 0x4109dec4 */
typedef struct TexMat {

  u16 pad0;
  u16 idx;
} TexMat;

/* TexMatEntry: first seen 0x410a7028 */
typedef struct TexMatEntry {

    u16 flags;
    u16 mat_id;
} TexMatEntry;

/* BgTileTexMatEntry: first seen 0x410aa00c */
typedef struct BgTileTexMatEntry {

    u16 flags;
    u16 inst_idx;
} BgTileTexMatEntry;

/* TexNameBuf: first seen 0x410aa2a0 */

/* TexNameBuf: first seen 0x410acd10 */
typedef struct TexNameBuf {

    s32 texmat_hdr;
    char name[0x3C];
} TexNameBuf;

/* TexNameRec: first seen 0x410971d4 */

/* TexNameWrap: first seen 0x410971d4 */

/* TitleLogoTexPair: first seen 0x4109fb3c */
typedef struct TitleLogoTexPair {

    u32 obj0;
    u8 pad_4[0x60];
    u32 obj1;
    u8 pad_68[0x54];
} TitleLogoTexPair;

/* TextPageObj_41096ec0: first seen 0x41096ec0 */

/* TextPageObj_410984e0: first seen 0x410984e0 */

/* TileMap: first seen 0x4109dec4 */
typedef struct TileMap {

  u8 hdr_type;
  u8 tile_w;
  u8 pad2;
  u8 tile_h;
  s16 w;
  s16 h;
  u8 pad8[0x2C];
  u8 pad34[0x3248 - 0x34];
  u16 tiles[1];
} TileMap;

/* TimerAccum: first seen 0x410a0ba8 */
typedef struct TimerAccum {

    u8 pad_0[8];
    f32 accum;
    f32 rate;
    u8 done;
} TimerAccum;

/* TripleIdx: first seen 0x4109e2d4 */
typedef struct TripleIdx {

    s32 vals[3];
} TripleIdx;

/* Type12WorldEntry: first seen 0x4108e2a4 */

/* Vec3b: first seen 0x4108b720 */
typedef struct Vec3b {

    s8 x, y, z;
} Vec3b;

/* Vec3s: first seen 0x4108b720 */
#if !defined(IJIM_SITH_WORLD_TYPES_H) && !defined(IJIM_F5_OVL_RS3D_TYPES_H)
/* wave19_w1: suppressed when world/rs3d included first (Vec3s=sVec3s there). */
typedef struct Vec3s {

    s16 x, y, z;
} Vec3s;
#endif

/* SithWorldVecPad: first seen 0x410a1860 */

/* Vec4Pad40: first seen 0x41090e58 */

/* VecPad40: first seen 0x41088a70 */

/* VecPad40_41088dcc: first seen 0x41088dcc */

/* SithThingFireOffsetView: first seen 0x41091e8c */
typedef struct SithThingFireOffsetView {

    u8 pad0[0x140];
    f32 x;
    f32 y;
    f32 z;
} SithThingFireOffsetView;

/* WorldSub: first seen 0x41087430 */
typedef struct WorldSub {

    u8 pad00[0x268];
    s32 seq_id_table[1];
} WorldSub;

/* World: first seen 0x41087430 */

/* World8308: first seen 0x41088308 */

/* World90d40: first seen 0x41090d40 */

/* WorldA8248: first seen 0x410a8248 */

/* WorldCtx_4108bb90: first seen 0x4108bb90 */

/* WorldSub_WorldCtxLevelChangeInit: first seen 0x410982ac */
typedef UiWorldSub WorldSub_WorldCtxLevelChangeInit;

/* LevelChangeWorldCtx: first seen 0x410982ac */
typedef struct LevelChangeWorldCtx {

    u8 pad_0[0x48];
    u16 res_header_word_u16;
    u8 pad_4a[0x1E];
    u32 ui_sub_ptr_u32;
    u8 pad_6c[0xC];
    s32 paged_ctx_ptr_s32;
    u8 pad_7c[0x10];
    s32 tex_ctx_result_s32;
    u8 pad_90[0x58];
} LevelChangeWorldCtx;

/* WorldE2A4: first seen 0x4108e2a4 */

/* WorldObj: first seen 0x4108b720 */

/* WorldObj_410a8a70: first seen 0x410a8a70 */

/* WorldSub98: first seen 0x4108b720 */

/* World_4108af3c: first seen 0x4108af3c */

/* World_4108b720: first seen 0x4108b720 */

/* World_4108c878: first seen 0x4108c878 */

/* World_410a853c: first seen 0x410a853c */

/* WpCtx_4108cbe4: first seen 0x4108cbe4 */

/* WpCtx_410982ac: first seen 0x410982ac */

/* WpSub0: first seen 0x4108bb90 */

/* iq_shop_carousel_item_render (0x410a8df0) */





/* TitleMenuCfgScratch (0x118 B): MenuCfg_c27c layout with named scratch arrays
 * over reserved_bc @0xBC. One object (global g_title_menu_cfg_scratch): def view in
 * title_menu_page_build (MenuCfg_c27c), callee view in
 * title_menu_labels_layout (ex-Arg_9ca2c_ca2c: f_CC@0xCC/f_EC@0xEC are
 * the scratch arrays at reserved_bc+0x10/+0x30, ending exactly at cur_x). */
typedef struct TitleMenuCfgScratch {
    u32 title;
    u32 id;
    u32 parent_id;
    u32 label[8];
    s32 action[8];
    CaptionPair pos[8];
    s16 title_x;
    s16 title_y;
    f32 scale[8];
    s32 param[8];
    u8 sel;
    u8 count;
    s16 base_y;
    u16 mask;
    u16 pad_b6;
    s32 anim_state;
    union {
        u8 reserved_bc[0x50];
        struct {
            u8 pad_bc0[0x10];
            f32 scratch_xs[8];
            f32 scratch_ys[8];
        } scratch;
    } scratch_u;
    f32 cur_x;
    f32 cur_y;
    u32 dispatch_pending_word;
} TitleMenuCfgScratch;

/* LevelGridItem (0x18 B): level-select grid element, one object three views:
 * GridItem (canon f5_ovl_types.h: page@0/alpha@0x10/timer@0x14) in
 * level_grid_icons_update, and the artifact view
 * (icon_page@0/text_obj@4/x@8/y@0xC/scale@0x10/active@0x14) in
 * level_grid_icons_init (ex-ArtifactMenuItem) and level_grid_text_update
 * (ex-ArtifactMenuItem_691c). Anchored in level_select_screen_run passing
 * &grid (GridState.items[18], GridItem stride 0x18) to all three.
 * Named union member form (LevelSelectPanelCtx precedent). */
typedef struct LevelGridItem {
    union {
        GridItem g;
        struct {
            u32 icon_page;
            u32 text_obj;
            f32 x;
            f32 y;
            f32 scale;
            s32 active;
        } a;
    } u;
} LevelGridItem;

/* Title & Museum/Extras frontend menu action codes (title_caption_frontend.c / level_bg_streaming.c) */
typedef enum TitleMenuAction {
    TITLE_ACT_NONE                  = 0,
    TITLE_ACT_OPEN_PAGE             = 1,
    TITLE_ACT_OPEN_SUBPAGE          = 2,
    TITLE_ACT_SAVE_SLOT_SELECT      = 3,
    TITLE_ACT_TOGGLE_OPTION         = 4,
    TITLE_ACT_SAVE_SLOT_ERASE       = 5,
    TITLE_ACT_SAVE_CONFIRM_YES      = 6,
    TITLE_ACT_SAVE_CONFIRM_NO       = 7,
    TITLE_ACT_DISPLAY_ONLY          = 8,
    TITLE_ACT_RESTORE_GAME_DEFAULTS = 9,
    TITLE_ACT_RESTORE_SFX_DEFAULTS  = 10,
    TITLE_ACT_DEFAULTS_CONFIRM_YES  = 11,
    TITLE_ACT_DEFAULTS_CONFIRM_NO   = 12,
    TITLE_ACT_PASSCODE_SUBMIT       = 13,
    TITLE_ACT_PASSCODE_BACK         = 14,
    TITLE_ACT_PASSCODE_INPUT        = 15,
    TITLE_ACT_VOLUME_MUSIC          = 16,
    TITLE_ACT_VOLUME_SFX            = 17,
    TITLE_ACT_VOLUME_SPEECH         = 18,
    TITLE_ACT_BACK                  = 19,
    TITLE_ACT_OPEN_CREDITS          = 20,
    TITLE_ACT_OPEN_MUSEUM           = 21,
    TITLE_ACT_CONCERT_PREV          = 22,
    TITLE_ACT_CONCERT_PLAY          = 23,
    TITLE_ACT_CONCERT_NEXT          = 24,
    TITLE_ACT_ANCIENT_ART           = 25
} TitleMenuAction;

/* Title & Museum frontend page IDs (title_menu_page_build) */
typedef enum TitleMenuPageId {
    TITLE_PAGE_MAIN           = 0,
    TITLE_PAGE_SELECT_GAME    = 1,
    TITLE_PAGE_OPTIONS        = 2,
    TITLE_PAGE_SOUND_SETTINGS = 3,
    TITLE_PAGE_PASSCODES      = 4,
    TITLE_PAGE_MUSEUM         = 6,
    TITLE_PAGE_CONCERT_HALL   = 7
} TitleMenuPageId;

/* Bonus Museum / Extras screen modes (level_bg_streaming.c) */
typedef enum ExtrasScreenMode {
    EXTRAS_MODE_MENU            = 0,
    EXTRAS_MODE_PAGE_TRANSITION = 1,
    EXTRAS_MODE_GALLERY         = 2
} ExtrasScreenMode;

/* Concept Art Gallery slide transition states (level_bg_streaming.c) */
typedef enum GallerySlideState {
    GALLERY_STATE_DISPLAY   = 0,
    GALLERY_STATE_LOAD_NEXT = 1,
    GALLERY_STATE_EXIT      = 2
} GallerySlideState;

#endif /* IJIM_F5_OVL_UI_TYPES_H */
