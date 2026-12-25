#ifndef IJIM_F5_MAIN_TYPES_H
#define IJIM_F5_MAIN_TYPES_H

/*
 * Factor 5 "main" canonical types (union across matched main functions).
 * Offsets verified against the matched C bodies cited in
 * offset_union_report.json.  Structs already present in
 * rom_build/include/cluster_structs.h (ColdTblState, InstRec, InstNode)
 * keep the cluster names/layouts here; do not include both headers in
 * one translation unit.
 */

#include "types.h"
#include "f5_shared_types.h"

typedef void (*F5ColdCallback)(void);

/* ---- Heap (heap.c) ---- */

typedef struct HeapBlockHdr {
    /* 0x00 */ u32 size;
    /* 0x04 */ u32 pad_4;
    /* 0x08 */ u8 flags;
    /* 0x09 */ u8 tag;
    /* 0x0A */ u8 pad_a[6];
} HeapBlockHdr; /* sizeof == 0x10 */

typedef struct HeapDesc {
    /* 0x00 */ u32 start;
    /* 0x04 */ u32 size;
} HeapDesc; /* sizeof == 0x08 */

typedef struct HeapPinEntry {
    /* 0x00 */ u32 block_ptr;
    /* 0x04 */ u32 size;
} HeapPinEntry; /* sizeof == 0x08 */

typedef struct HeapSaveState {
    /* 0x00 */ u32 entries;
    /* 0x04 */ u32 count;
    /* 0x08 */ u32 start;
    /* 0x0C */ u32 end;
} HeapSaveState; /* sizeof == 0x10 */

/* ---- Boot / mode (heap.c, mode_launch.c) ---- */

typedef struct ModeSndCfg {
    /* 0x00 */ s32 snd_freq;
    /* 0x04 */ u8 voice_num;
    /* 0x05 */ u8 max_music;
    /* 0x06 */ u8 max_sfx;
    /* 0x07 */ u8 pad_07;
    /* 0x08 */ u16 poly_count;
    /* 0x0A */ u16 pad_0a;
    /* 0x0C */ s32 freq_variant_s32;
    /* 0x10 */ u8 flags;
    /* 0x11 */ u8 pad_11;
} ModeSndCfg; /* sizeof == 0x12 (embedded at ModeCfg + 0x10) */

typedef struct ModeCfg {
    /* 0x00 */ s32 sndinit_task_on;
    /* 0x04 */ u16 fill_rec_count;
    /* 0x06 */ u16 fill_rec_count2;
    /* 0x08 */ s16 w;
    /* 0x0A */ s16 h;
    /* 0x0C */ u8 with_coldtbl_u8;
    /* 0x0D */ u8 fb2_enable;
    /* 0x0E */ u16 fb_pad;
    /* 0x10 */ s32 snd_freq;
    /* 0x14 */ union {
        u32 f14; struct {
            u8 a1;
            u8 a2;
            u8 a3;
            u8 pad_17;
        } s10lo;
    } freq_args_lo;
    /* 0x18 */ union {
        u32 f18; struct {
            u16 a4;
            u16 pad_1A;
        } s10mid;
    } freq_args_mid;
    /* 0x1C */ s32 freq_variant_s32;
    /* 0x20 */ union {
        u16 f20; struct {
            u8 a6;
            u8 pad_21;
        } s10hi;
    } freq_args_hi;
    /* 0x22 */ u16 freq_pad;
    /* 0x24 */ u16 xform_count_word;
    /* 0x26 */ u16 pad_26;
    /* 0x28 */ u32 arena_bytes;
    /* 0x2C */ u32 fb_offset;
    /* 0x30 */ u32 pal_delta;
    /* 0x34 */ u16 texmat_count_word;
    /* 0x36 */ u16 texchan_id;
    /* 0x38 */ u16 emitstat_count;
    /* 0x3A */ u16 texhash_bytes;
    /* 0x3C */ u16 emitstat_count_word;
    /* 0x3E */ u16 h_extra_a;
    /* 0x40 */ u16 h_extra_b;
    /* 0x42 */ u16 pad_42;
    /* 0x44 */ u32 mode_flags;
} ModeCfg; /* sizeof == 0x48 */

typedef struct FbInfo {
    /* 0x00 */ u32 fb_bases[3];
    /* 0x0C */ u32 pool_end;
    /* 0x10 */ u32 arena_base;
    /* 0x14 */ u32 fb_base;
    /* 0x18 */ u32 stream_pair_0;
    /* 0x1C */ u32 stream_pair_1;
    /* 0x20 */ u32 texel_base;
} FbInfo; /* sizeof == 0x24 */

/* ---- Message queue (drive_boot_tasks.c) ---- */

typedef struct MsgQ {
    /* 0x00 */ F5Ptr32 mtqueue;
    /* 0x04 */ F5Ptr32 fullqueue;
    /* 0x08 */ s32 validCount;
    /* 0x0C */ s32 first;
    /* 0x10 */ s32 msgCount;
    /* 0x14 */ F5Ptr32 msg;
} MsgQ; /* sizeof == 0x18 */

/* ---- Drive / dir (drive_boot_tasks.c, drive_mount_ring.c) ---- */

typedef struct DriveFile {
    /* 0x00 */ s32 file_off;
    /* 0x04 */ s32 raw_size;
    /* 0x08 */ u32 stored_size;
    /* 0x0C */ u8 flags;
    /* 0x0D */ u8 pad_d[3];
} DriveFile; /* sizeof == 0x10 */

typedef struct DriveDirEntry {
    /* 0x00 */ u8 name[24];
    /* 0x18 */ s32 entry_state_s32;
    /* 0x1C */ u32 blob_off;
} DriveDirEntry; /* sizeof == 0x20 */

typedef struct DirNode {
    /* 0x00 */ u8 pad_0[0x0C];
    /* 0x0C */ u8 flags;
    /* 0x0D */ u8 pad_d;
    /* 0x0E */ u16 size;
    /* 0x10 */ u8 name[0x10];
} DirNode; /* sizeof == 0x20 */

typedef struct DriveSlot {
    /* 0x00 */ u8 mount_prefix;
    /* 0x01 */ u8 pad_1[0x1F];
    /* 0x20 */ u32 image_buf;
    /* 0x24 */ u32 blob_base;
    /* 0x28 */ u32 node_count;
    /* 0x2C */ u16 read_inhibit;
    /* 0x2E */ u8 active;
    /* 0x2F */ u8 pad_2f;
} DriveSlot; /* sizeof == 0x30 */

typedef struct DriveHandle {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad_1[3];
    /* 0x04 */ u32 file;
    /* 0x08 */ s32 slot_idx;
} DriveHandle; /* sizeof == 0x0C */

typedef struct DriveReply {
    /* 0x00 */ u16 status;
    /* 0x02 */ u16 pad_2;
    /* 0x04 */ u32 pad_4;
    /* 0x08 */ union {
        s32 result;
        struct {
#ifdef PC_PORT
            /* Big-endian N64 stores the low byte of the 32-bit error word at +3;
             * little-endian x86-64 stores it at offset 0. */
            u8 err_code;
            u8 pad_8[3];
#else
            u8 pad_8[3];
            u8 err_code;
#endif
        } err_view;
    } u_result;
    /* 0x0C */ u8 pad_c[0x34];
} DriveReply; /* sizeof == 0x40 */

typedef struct DriveReqPart {
    /* 0x00 */ s32 handle_idx;
    /* 0x04 */ u32 arg_word; /* read op: offset cursor; open op: slot_idx (op-disjoint) */
    /* 0x08 */ u32 len;
    /* 0x0C */ union {
        u32 p;
        u8 b;
    } buf_ptr_u;
} DriveReqPart; /* sizeof == 0x10 */

typedef struct DriveRingReq {
    /* 0x00 */ u8 pad_0[0x0C];
    /* 0x0C */ u32 reply;
    /* 0x10 */ s32 task;
    /* 0x14 */ DriveReqPart part;
} DriveRingReq; /* sizeof == 0x24 */

typedef struct DriveCmdRec {
    /* 0x00 */ u16 op;
    /* 0x02 */ u16 pad_2;
    /* 0x04 */ u32 pad_4;
    /* 0x08 */ u32 pad_8;
    /* 0x0C */ u32 reply;
    /* 0x10 */ s32 task;
    /* 0x14 */ union {
        struct {
            u32 entry;
            s32 drive_idx;
            u16 flags;
            u16 pad_a;
            u32 pad_c;
        } open;
        struct {
            s32 drive_cmd_stage_records_tbl_sword32;
            s32 arg1;
            s32 arg2;
            s32 arg3;
        } close_view;
        struct {
            s32 drive_cmd_stage_records_tbl_sword32;
            s32 offset;
            s32 size;
            u32 buf;
        } read_view;
        u32 raw[4];
    } payload;
} DriveCmdRec; /* sizeof == 0x24 */

typedef struct DriveRingSlot {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 active;
    /* 0x02 */ u16 slot_seq_no;
    /* 0x04 */ u32 req;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u16 pad_a;
    /* 0x0C */ s32 dma_slot;
    /* 0x10 */ u32 next_in;
    /* 0x14 */ u32 avail_in;
    /* 0x18 */ u32 pad_18;
    /* 0x1C */ u32 next_out;
    /* 0x20 */ u32 avail_out;
    /* 0x24 */ s32 total_out;
    /* 0x28 */ u8 pad_28[8];
    /* 0x30 */ s32 zalloc;
    /* 0x34 */ s32 zfree;
    /* 0x38 */ s32 z_opaque;
    /* 0x3C */ u8 pad_3c[0x0C];
    /* 0x48 */ u32 buf48;
    /* 0x4C */ u32 pad4c;
    /* 0x50 */ s32 rom_pos;
    /* 0x54 */ s32 dma_off;
    /* 0x58 */ u32 dma_rem;
    /* 0x5C */ u32 last_dma;
    /* 0x60 */ u32 out_pos;
    /* 0x64 */ u32 chunk_len;
    /* 0x68 */ s32 prev_total_out;
    /* 0x6C */ u32 out_rem;
    /* 0x70 */ u8 odd_flag;
    /* 0x71 */ u8 pad_71[3];
} DriveRingSlot; /* sizeof == 0x74 */

/* ---- Pad (pad_event_daemon.c) ---- */

typedef struct PadRamp {
    /* 0x00 */ u16 duration;
    /* 0x02 */ u16 count;
    /* 0x04 */ u32 on_table;
    /* 0x08 */ u32 off_table;
} PadRamp; /* sizeof == 0x0C */

typedef struct PadRecord {
    /* 0x00 */ u8 pad_0[0x68];
    /* 0x68 */ u8 pad_ready;
    /* 0x69 */ u8 probe_tried;
    /* 0x6A */ u8 motor_on;
    /* 0x6B */ u8 motor_active;
    /* 0x6C */ u8 state_flags;
    /* 0x6D */ u8 pad6d[3];
    /* 0x70 */ u32 ramp;
    /* 0x74 */ f32 phase_timer;
    /* 0x78 */ f32 on_dur;
    /* 0x7C */ f32 off_dur;
    /* 0x80 */ f32 ramp_elapsed;
    /* 0x84 */ s32 sync_latch_id;
} PadRecord; /* sizeof == 0x88 */

typedef struct PadType {
    /* 0x00 */ u8 pad_0[3];
    /* 0x03 */ u8 type_byte;
} PadType; /* sizeof == 0x04 */

/* ---- Cold table / screen (dl_renderer.c, coldtbl_tex.c, vi_fb_mode.c) ---- */

typedef struct ColdTblState {
    /* 0x00 */ s16 w;
    /* 0x02 */ s16 h;
    /* 0x04 */ f32 aspect;
    /* 0x08 */ s16 full_h;
    /* 0x0A */ s16 pad_full_h;
    /* 0x0C */ s32 seg_base;
    /* 0x10 */ s32 texel_base;
    /* 0x14 */ s32 pal_base;
    /* 0x18 */ s32 othermode_def_a;
    /* 0x1C */ s32 othermode_def_b;
    /* 0x20 */ u8 default_othermode_state;
    /* 0x21 */ u8 othermode_state;
    /* 0x22 */ u8 fb_slot_sel;
    /* 0x23 */ u8 interlace_flag;
    /* 0x24 */ u8 dup_fb_flag;
    /* 0x25 */ u8 mode_code_u8;
    /* 0x26 */ u8 status_mask_sel_b;
    /* 0x27 */ u8 status_mask_sel_c;
    /* 0x28 */ u8 status_mask_sel_d;
    /* 0x29 */ u8 cblift_mode;
    /* 0x2A */ u8 pos_scale_en;
    /* 0x2B */ u8 pad_2b;
    /* 0x2C */ u8 fill_r;
    /* 0x2D */ u8 fill_g;
    /* 0x2E */ u8 fill_b;
    /* 0x2F */ u8 pad_2f;
    /* 0x30 */ s8 pass_cmd_en;
    /* 0x31 */ s8 do_pass0;
    /* 0x32 */ s8 do_pass1;
    /* 0x33 */ u8 color_rgb[5];
    /* 0x38 */ f32 grad_start;
    /* 0x3C */ f32 grad_end;
    /* 0x40 */ u8 pad_40[0x0C];
    /* 0x4C */ s8 init_state;
    /* 0x4D */ u8 pad_4d[3];
    /* 0x50 */ u32 owner_thread;
    /* 0x54 */ s32 frame_counter;
    /* 0x58 */ s16 tex_rec_seq;
    /* 0x5A */ u8 alt_othermode_en;
    /* 0x5B */ u8 dl_parity;
    /* 0x5C */ u8 dc0_retry_flag;
    /* 0x5D */ volatile u8 park_msg_flag;
    /* 0x5E */ volatile u8 rsp_task_active;
    /* 0x5F */ volatile u8 park_msg_pending;
    /* 0x60 */ volatile u8 rsp_done_msg_pending;
    /* 0x61 */ volatile u8 rsp_task_state;
    /* 0x62 */ volatile u8 rsp_task2_pending;
    /* 0x63 */ volatile u8 sealed_frame_pending;
    /* 0x64 */ union {
        s32 slot_vals[2];
        u32 cbs[2];
    } u64_view;
    /* 0x6C */ u16 xform_count;
    /* 0x6E */ u16 texmat_count;
    /* 0x70 */ u32 stamp_count;
    /* 0x74 */ s32 stamp_sweep_count;
    /* 0x78 */ union {
        struct {
            s32 stream_pair_0;
            s32 stream_pair_1;
        } words;
        u32 dl_parity_ptr[2];
    } u78_view;
} ColdTblState; /* sizeof == 0x80 */

/* ---- Texture instance (coldtbl_tex.c, dl_renderer.c) ---- */

#ifndef IJIM_F5_OVL_TYPES_H
typedef struct InstRec {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 w;
    /* 0x05 */ u8 h;
    /* 0x06 */ u16 pal_id;
    /* 0x08 */ u32 tex_off;
    /* 0x0C */ u32 aux_off;
    /* 0x10 */ u8 fmt;
    /* 0x11 */ u8 levels;
    /* 0x12 */ u8 p0;
    /* 0x13 */ u8 p1;
    /* 0x14 */ u8 p2;
    /* 0x15 */ u8 ref_count;
    /* 0x16 */ u16 inst_word;
    /* 0x18 */ union {
        u8 name[16];
        struct {
            u8 pad_18[0x0C];
            u32 cached_ptr;
        } cached_view;
    } u_name;
} InstRec; /* sizeof == 0x28 */
#endif /* !IJIM_F5_OVL_TYPES_H: ovl InstRec (f5_ovl_types.h) is the canon when co-included */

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
    /* 0x16 */ u16 pad_16;
} InstNode; /* sizeof == 0x18 */

/* ---- Display list (dl_renderer.c, dl_chunk_stream.c) ---- */

typedef union Gfx {
    struct {
        u32 dl_cmd_word;
        u32 dl_arg_word;
    } words;
    u64 force_align;
} Gfx; /* sizeof == 0x08 */

typedef struct DisplayListChunk {
    /* 0x00 */ F5Ptr32 next; /* HANDLE of struct DisplayListChunk* next */
    /* 0x04 */ F5Ptr32 prev; /* HANDLE of struct DisplayListChunk* prev */
    /* 0x08 */ Gfx cmds[31];
} DisplayListChunk; /* sizeof == 0x100 */

typedef struct SegDesc {
    /* 0x00 */ u8 pad_0[8];
    /* 0x08 */ u32 flags;
    /* 0x0C */ u32 render_flags;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ u8 color_r;
    /* 0x15 */ u8 color_g;
    /* 0x16 */ u8 color_b;
    /* 0x17 */ u8 color_a;
    /* 0x18 */ u32 scissor_rect;
    /* 0x1C */ u8 alpha_byte;
    /* 0x1D */ u8 pad_1d[3];
} SegDesc; /* sizeof == 0x20 */

typedef struct DlSegRec {
    /* 0x00 */ u32 dl_start_addr;
    /* 0x04 */ u32 mtx_a;
    /* 0x08 */ u32 mtx_b;
    /* 0x0C */ u32 desc;
} DlSegRec; /* sizeof == 0x10 */

typedef struct MeshDesc {
    /* 0x00 */ u32 pad_0;
    /* 0x04 */ u32 pad_4;
    /* 0x08 */ u32 flags;
    /* 0x0C */ u32 render_flags;
    /* 0x10 */ u32 light_list;
    /* 0x14 */ u8 pad_14[0xA];
    /* 0x1E */ s16 xform_idx2;
    /* 0x20 */ u8 pad_20[4];
    /* 0x24 */ s32 verts;
    /* 0x28 */ s32 norms;
    /* 0x2C */ u16 xform_idx;
    /* 0x2E */ u16 pad_2e;
} MeshDesc; /* sizeof == 0x30 */

/* MeshSubDesc (0x40 B): mesh sub-descriptor emitted by dl_mesh_prim_emit and
 * consumed as Arg1Mat by dl_tri_quad_vertex_slot_emit (flags@0x0,
 * layout@0x4, val_8@0x8; tail unaccessed). */
typedef struct MeshSubDesc {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 layout;
    /* 0x08 */ u32 texmat_idx;
    /* 0x0C */ u8 pad_c[0x34];
} MeshSubDesc; /* sizeof == 0x40 */

/* DlPrimCursor (0x18 B): DL primitive cursor global dl_cmd_cursor_b_pp;
 * unified from the three TU-local views (bucket_record_emit DlPrimCursor,
 * actor_node_builder DlCurBActorNodeBuilder, dl_tri_quad DlCmdCursor). */
typedef struct DlPrimCursor {
    /* 0x00 */ u32 group_gfx;
    /* 0x04 */ u32 tail_gfx;
    /* 0x08 */ u32 vtx_base;
    /* 0x0C */ u32 vtx_slot_mask;
    /* 0x10 */ u8 has_tail;
    /* 0x11 */ u8 vtx_count;
    /* 0x12 */ u8 vtx_pad;
    /* 0x13 */ u8 stride_half;
    /* 0x14 */ u8 vtx_buf[4];
} DlPrimCursor; /* sizeof == 0x18 */

/* VpStruct (0x10 B): viewport scale/trans globals at g_dl_viewport;
 * written by dl_segment_begin, zeroed by vi_mode_apply_with_coldtbl. */
typedef struct {
    s16 vscale[4];
    s16 vtrans[4];
} Vp_t;
typedef union {
    Vp_t vp;
    long long int force_structure_alignment;
} VpStruct;

/* DlSegSpan (0x0C B): per-segment DL span record in dl_seg_record_table[];
 * written by sprite_render_dispatch, read by dl_frame_consume. */
typedef struct DlSegSpan {
    /* 0x00 */ u16 rec_start;
    /* 0x02 */ u16 rec_end;
    /* 0x04 */ u16 b_start;
    /* 0x06 */ u16 b_end;
    /* 0x08 */ u16 a_start;
    /* 0x0A */ u16 a_end;
} DlSegSpan; /* sizeof == 0x0C */

typedef struct MeshPrim {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 stride_word;
    /* 0x08 */ u16 mat_idx;
    /* 0x0A */ u16 pad_a;
} MeshPrim; /* sizeof == 0x0C */

/* F5ColorRGBA: single canon in f5_shared_types.h (included above); duplicate guarded copy deleted Wave17-W5. */

/* Sprite layer record (0x3C B): list node consumed by
 * sprite_layer_tile_dl_emit (TU-local LayerRec there) and chained by
 * sprite_render_dispatch. Distinct layout from cluster LayerRec. */
typedef struct CoordPair {
    s16 x;
    s16 y;
} CoordPair;

typedef struct SpriteLayerRec {
    u32 next;
    u16 w;
    u16 h;
    u32 tiles;
    u32 coords;
    u32 flags;
    f32 pos_x;
    f32 pos_y;
    f32 depth;
    f32 scale_x;
    f32 scale_y;
    F5ColorRGBA colors[3];
    F5ColorRGBA shadow_col;
    s8 shadow_dx;
    s8 shadow_dy;
    u8 alpha;
    u8 pad_3b;
} SpriteLayerRec; /* sizeof == 0x3C */

/* ---- VI frame table (vi_fb_mode.c) ---- */

typedef struct FrameRecTbl {
    /* 0x00 */ u32 addrs[3];
    /* 0x0C */ u8 count;
    /* 0x0D */ u8 states[3];
    /* 0x10 */ s16 counters[3];
    /* 0x16 */ s16 flags[3];
    /* 0x1C */ s16 limit;
    /* 0x1E */ u16 def_val;
} FrameRecTbl; /* sizeof == 0x20 */

/* ---- Stream DMA (stream_dma.c) ---- */

typedef struct StreamDmaDesc {
    /* 0x00 */ F5Ptr32 dst; /* HANDLE of void* dst */
    /* 0x04 */ F5Ptr32 src; /* HANDLE of void* src */
    /* 0x08 */ u32 len;
} StreamDmaDesc; /* sizeof == 0x0C */

/* DL command builder global state at dl_cmd_state_block (0x218 B) */
typedef struct DlCmdState {
    /* 0x000 */ u8 pad_0[0x100];
    /* 0x100 */ u8 attr_buf[0x100];
    /* 0x200 */ u32 dl_start;
    /* 0x204 */ u32 self_ptr;
    /* 0x208 */ u32 cmd_buf_ptr;
    /* 0x20C */ union {
        struct {
            u32 val_20c;
            u32 val_210;
        } words;
        u32 pair[2];
    } stamp_pair_u;
    /* 0x214 */ u8 has_stamp_pair;
    /* 0x215 */ u8 slot_count;
    /* 0x216 */ u8 mode_byte;
    /* 0x217 */ u8 pad_217;
} DlCmdState; /* sizeof == 0x218 */

/* HobNode (0x44 B): main render/HOB object passed to child_link_walk() */
typedef struct HobNode {
    /* 0x00 */ u32 pad_0;
    /* 0x04 */ F5_PTR_CELL(struct HobNode) target;
    /* 0x08 */ u32 flags;
    /* 0x0C */ u32 render_flags;
    /* 0x10 */ u8 pad_10[0x0D];
    /* 0x1D */ u8 xlu_sort_bucket;
    /* 0x1E */ u8 pad_1e[0x02];
    /* 0x20 */ u32 desc;
    /* 0x24 */ u32 moveword_arg;
    /* 0x28 */ u8 pad_28[0x04];
    /* 0x2C */ union {
        u32 state_word;
        struct {
            u16 pad_2c;
            u8 inst_slot_idx;
            u8 pad_2f;
        } slot;
    } u2c;
    /* 0x30 */ s32 frame_id;
    /* 0x34 */ u32 dl_opaque;
    /* 0x38 */ u32 dl_xlu;
    /* 0x3C */ u32 opaque_chunk_head;
    /* 0x40 */ u32 xlu_chunk_head;
} HobNode; /* sizeof == 0x44 */


/* DriveRelayEntry (0x14 B): drive relay ring item at drive_relay_entry_entries[] */
typedef struct DriveRelayEntry {
    /* 0x00 */ u32 size;
    /* 0x04 */ s32 src_addr;
    /* 0x08 */ u32 dst_addr;
    /* 0x0C */ u32 tail_mq;
    /* 0x10 */ u8 is_tail;
    /* 0x11 */ u8 pad_11[3];
} DriveRelayEntry; /* sizeof == 0x14 */

/* EngineTaskRec (0x4c B): main engine cooperative task roster entry */
typedef struct EngineTaskRec {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 pad_04[4];
    /* 0x08 */ u8 prio;
    /* 0x09 */ u8 active;
    /* 0x0A */ u16 msg_cap;
    /* 0x0C */ F5Ptr32 stack_top;
    /* 0x10 */ F5Ptr32 sentinel;
    /* 0x14 */ s32 stack_sz;
    /* 0x18 */ F5Ptr32 entry;
    /* 0x1C */ F5Ptr32 next;
    /* 0x20 */ F5Ptr32 self;
    /* 0x24 */ F5Ptr32 msgs;
    /* 0x28 */ u8 pad_28[4];
    /* 0x2C */ u8 mq[0x1C];
    /* 0x48 */ u8 thread[4];
} EngineTaskRec; /* sizeof == 0x4c */

/* EngineTaskSentinelPair (0x08 B): pair written after the msg buffer of
 * an EngineTaskRec allocation (engine_task_alloc stamps both words). */
typedef struct EngineTaskSentinelPair {
    /* 0x00 */ u32 magic0;
    /* 0x04 */ u32 magic1;
} EngineTaskSentinelPair;

/* EngineTaskAllocImage: allocation image of engine_task_alloc —
 * header, pad to 0x1F8, then the msg buffer (count derived). */
typedef struct EngineTaskAllocImage {
    /* 0x00 */ EngineTaskRec rec;
    /* 0x4C */ u8 pad_4c[0x1AC];
    /* 0x1F8 */ u32 msgs_data[1];
} EngineTaskAllocImage;

/* CtrlBlockHdr (0x18 B): header of ctrl_block_alloc_init allocations
 * (entry array follows at +0x18; ctrl_block_store_init writes fields). */
typedef struct CtrlBlockHdr {
    /* 0x00 */ s16 span_count;
    /* 0x02 */ s16 entry_count_2;
    /* 0x04 */ u32 entries_ptr;
    /* 0x08 */ s32 ctrl_value_word;
    /* 0x0C */ s32 free_units;
    /* 0x10 */ s32 size_shift;
    /* 0x14 */ s32 offset_mask;
} CtrlBlockHdr; /* sizeof == 0x18 */

/* ColdTblChainEntry (0x04 B): tex_instance_chain_entries chain entry walked by
 * coldtbl_instance_row_flush (stride 4, node stride = sizeof(InstNode)). */
typedef struct ColdTblChainEntry {
    /* 0x00 */ u16 next_idx;
    /* 0x02 */ u16 node_idx;
} ColdTblChainEntry;

/* SyncQueueGate (0x30 B): queue sync acquire/release gate object */
typedef struct SyncQueueGate {
#ifdef PC_PORT
    /* SyncQueueGate aliases EngineTaskRec (s32 id at +0x00). On big-endian N64
     * byte +0x03 is the low byte of id (task priority/ID); on little-endian PC
     * the low byte of s32 id lives at +0x00, so reading +0x03 would always get 0. */
    /* 0x00 */ u8 prio;
    /* 0x01 */ u8 pad_01[3];
#else
    /* 0x00 */ u8 pad_00[3];
    /* 0x03 */ u8 prio;
#endif
    /* 0x04 */ u8 pad_04[0x24];
    /* 0x28 */ s32 val;
    /* 0x2C */ s32 mq;
} SyncQueueGate; /* sizeof == 0x30 */

/* EngineMsgPacket (0x08 B): 8-byte engine message buffer (VI / drive completion) */
typedef struct EngineMsgPacket {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 pad_01;
    /* 0x02 */ u8 flags;
    /* 0x03 */ u8 prio;
    /* 0x04 */ union {
        u32 ptr;
        s32 ptr_s;
    } msg_ptr_u;
} EngineMsgPacket; /* sizeof == 0x08 */

/* SpriteListRec (0x18 B): main sprite render dispatch list context */
typedef struct SpriteListRec {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ u32 list_hi;
    /* 0x0C */ u32 list_lo;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ s16 origin_x;
    /* 0x16 */ s16 origin_y;
} SpriteListRec; /* sizeof == 0x18 */

/* SyncMsgBox (0x1C B): heap-allocated OSMesgQueue + receive value slot */
typedef struct SyncMsgBox {
    /* 0x00 */ MsgQ mq;
    /* 0x18 */ u32 val;
} SyncMsgBox; /* sizeof == 0x1C */

/* LightXformRec (0x50 B): light transform record used by xform_rec_vec3_transform */
typedef struct LightXformRec {
    /* 0x00 */ u32 pad_00;
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 pad_05[3];
    /* 0x08 */ f32 pos[3];
    /* 0x14 */ f32 dir[3];
    /* 0x20 */ u8 pad_20[0x0C];
    /* 0x2C */ f32 radius;
    /* 0x30 */ u32 pad_30;
    /* 0x34 */ f32 xformed_vec[3];
    /* 0x40 */ f32 xformed_alt[3];
    /* 0x4C */ f32 radius_sq;
} LightXformRec; /* sizeof == 0x50 */

/* TaskDesc: OS task descriptor view (msg_delivery_launch_poll_cycle; f18/f1c = OSTask_t ucode_data/ucode_data_size offsets, callee task_record_rsp_gated_dual_pi_xfer def OSTask*) */
typedef struct {
    s32 pad[6];
    s32 dma_dram_addr_u32;
    s32 dma_xfer_len_u32;
} TaskDesc;

/* RSP light source type codes (LightSrcRec.enabled / xform_rec_vec3_transform) */
typedef enum F5LightType {
    F5_LIGHT_AMBIENT     = 0,
    F5_LIGHT_DIRECTIONAL = 1,
    F5_LIGHT_POINT       = 4,
    F5_LIGHT_POINT_OMNI  = 5
} F5LightType;

/* Render-mode AA quality override bits (flags & 0x30000000 in rsp_render_state_block_build) */
typedef enum F5RenderAaFlag {
    F5_RENDER_AA_OFF     = 0x10000000,
    F5_RENDER_AA_REDUCED = 0x20000000,
    F5_RENDER_AA_FULL    = 0x30000000
} F5RenderAaFlag;

/* RSP scheduler message kinds (ai_done_rsp_task_launch_loop) */
typedef enum RspSchedMsgKind {
    RSP_SCHED_MSG_GFX_TASK   = 1,
    RSP_SCHED_MSG_AUDIO_TASK = 2,
    RSP_SCHED_MSG_SP_DONE    = 0x81
} RspSchedMsgKind;

/* Async drive ring command kinds (drive_boot_tasks.c) */
typedef enum DriveTaskKind {
    DRIVE_TASK_OPEN  = 0,
    DRIVE_TASK_CLOSE = 1,
    DRIVE_TASK_READ  = 2
} DriveTaskKind;

/* Save storage backend selection (pak_workbuf.c) */
typedef enum SaveStorageDevice {
    SAVE_DEV_EEPROM = 1,
    SAVE_DEV_MEMPAK = 2
} SaveStorageDevice;

typedef union RingCounter {
    s32 w;
    struct {
#ifdef PC_PORT
        /* Big-endian N64 places the high 16-bit halfword first; little-endian x86-64 places lo first. */
        u16 lo;
        u16 hi;
#else
        u16 hi;
        u16 lo;
#endif
    } h;
} RingCounter;

typedef struct
{
  union
  {
    u32 flags;
    struct
    {
#ifdef PC_PORT
      /* Big-endian N64 places flags_hi at +0 and flags_lo at +2; little-endian x86-64 reverses them. */
      u16 flags_lo;
      u16 flags_hi;
#else
      u16 flags_hi;
      u16 flags_lo;
#endif
    } h;
  } u0;
  u16 mat_idx;
  u16 particle_count;
  f32 quad_w;
  f32 quad_h;
  u8 color_r;
  u8 color_g;
  u8 color_b;
  u8 color_a;
  u32 color_lut_ptr;
  u32 size_lut_ptr;
  u16 color_lut_count;
  u16 size_lut_count;
  f32 fade_dist;
  f32 fade_dist_scaled;
  F5Ptr32 chunk_list_head;
  f32 step_dt;
  u16 vel_x;
  u16 vel_y;
  u16 vel_z;
  u16 pad36;
  u8 bounds_box[0x10];
  u8 spawn_box[0x10];
  u32 clip_boxes_ptr;
  union
  {
    s32 clip_box_count;
    struct
    {
#ifdef PC_PORT
      /* Big-endian N64 stores the low byte of clip_box_count at +3; little-endian x86-64 stores it at +0. */
      u8 clip_box_count_u8;
      u8 pad5C[3];
#else
      u8 pad5C[3];
      u8 clip_box_count_u8;
#endif
    } b;
  } u5C;
} HobBuilderModel;

#endif

