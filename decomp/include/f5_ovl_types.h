#ifndef IJIM_F5_OVL_TYPES_H
#define IJIM_F5_OVL_TYPES_H

/* Factor 5 overlay canonical struct families (non-Sith, >= 0x41000000).
 * Lane struct_f5_ovl_canon: union of observed (offset,type,name) across
 * prioritized Factor 5 overlay TUs (mode5_boot_resource_load,
 * text_page_texture_loader, title_caption_frontend, hud_value_health_render,
 * controller_pak_pad_poll, attract_logo_presentation, level_select_screen,
 * atlas_tex_slot_manager, camera_follow_cinematic, camera_look_target_ctrl,
 * particle_slot_pool, caption_records_dispatch, rs3d_hmt_hob_lookup,
 * frontend_options_menu, frontend_canvas_world_ctx,
 * delayed_timer_record_queue) and recurring solo non-Sith overlay functions.
 * Offsets are byte-exact MIPS32 O32; honest u8 pad_XX[N] only for
 * genuinely unaccessed bytes. Known RESIDUAL conflicts are NOT unified
 * here (see offset_union_report.json): TexDescReq56/64 palette@0x04,
 * TextPageObj_7a60 entry_count@0x0A, InstRec cluster name[16]@0x18 view,
 * CameraCtrlSlot f144 s32 view, JpegOpenCfg mode@3 views, HudCtx f838 ptr view.
 */

#include "types.h"
#include "f5_shared_types.h"

/* F5Vec3f (0xc B): shared 3-float vector (Vec3/Vec3f slices) */
typedef struct F5Vec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} F5Vec3f; /* sizeof == 0xc */

/* F5ColorRGBA: promoted to f5_shared_types.h canon (wave16_w1; identical 0x4 layout, seen via shared include above) */

/* LayerRec (0x3c B): UI layer record; 0x1C pos_z observed in attract_logo slice (pad elsewhere) */
typedef struct LayerRec {
    /* 0x00 */ u32 next;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ u32 tile_table;
    /* 0x0c */ u32 coords;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1c */ f32 pos_z;
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ u8 r;
    /* 0x29 */ u8 g;
    /* 0x2a */ u8 b;
    /* 0x2b */ u8 a;
    /* 0x2c */ u8 r2;
    /* 0x2d */ u8 g2;
    /* 0x2e */ u8 color2_b;
    /* 0x2f */ u8 color2_a;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ F5ColorRGBA shadow_col;
    /* 0x38 */ s8 shadow_dx;
    /* 0x39 */ s8 shadow_dy;
    /* 0x3a */ u8 alpha;
    /* 0x3b */ u8 pad_3b;
} LayerRec; /* sizeof == 0x3c */

/* LayerAnimArg (0x14 B): dual-layer anim arg block at &layer_x_rec_pp[2] / rec+0x78 (promoted wave16_w1 from update_layer_pair_transform_and_dispatch TU-local; DualLayerBox in rec_fields_dl_handoff_pack is the same object -- same global layer_x_rec_pp slot @+0x78 in title_volume_slider_register/title_volume_slider_render) */
typedef struct LayerAnimArg {
    /* 0x00 */ u32 first;
    /* 0x04 */ u32 second;
    /* 0x08 */ u32 base;
    /* 0x0C */ f32 box_val_cf_arg;
    /* 0x10 */ u16 box_val10_arg;
    /* 0x12 */ u16 box_val12_arg;
} LayerAnimArg; /* sizeof == 0x14 */

/* TextPageDim: promoted to f5_shared_types.h canon (wave16_w1; identical 0x10 layout) */

/* TextPageObj (0x34 B): text page object; entry_count@0xA is high half of tile_count in _7a60 slice (conflict, not converted) */
typedef struct TextPageObj {
    /* 0x00 */ u16 tile_w;
    /* 0x02 */ u16 tile_h;
    /* 0x04 */ u16 bpp;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ u32 tile_count;
    /* 0x0c */ u32 layer;
    /* 0x10 */ u32 dim;
    /* 0x14 */ u32 tile_table;
    /* 0x18 */ u8 page_id;
    /* 0x19 */ u8 pad_19[0x17];
    /* 0x30 */ u16 dim_w;
    /* 0x32 */ u16 dim_h;
} TextPageObj; /* sizeof == 0x34 */

/* CaptionPair (0x4 B): caption anchor pair */
typedef struct CaptionPair {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} CaptionPair; /* sizeof == 0x4 */

/* CaptionRec (0x3c B): caption record union (index_caption_records + caption_records_dispatch + title_caption_frontend slices) */
typedef struct CaptionRec {
    /* 0x00 */ u32 next;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 h;
    /* 0x08 */ u32 tiles;
    /* 0x0c */ u32 coords;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1c */ f32 z;
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ u8 r;
    /* 0x29 */ u8 g;
    /* 0x2a */ u8 b;
    /* 0x2b */ u8 a;
    /* 0x2c */ u8 color2_r;
    /* 0x2d */ u8 color2_g;
    /* 0x2e */ u8 color2_b;
    /* 0x2f */ u8 color2_a;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ F5ColorRGBA shadow_col;
    /* 0x38 */ s8 shadow_dx;
    /* 0x39 */ s8 shadow_dy;
    /* 0x3a */ u8 alpha;
    /* 0x3b */ u8 pad_3b[0x1];
} CaptionRec; /* sizeof == 0x3c */

/* CaptionCtx (0x30 B): caption context union (ae150/ae340/index slices; font_id@0x24 conflicts ptr view) */
typedef struct CaptionCtx {
    /* 0x00 */ u32 font_path;
    /* 0x04 */ u8 line_h;
    /* 0x05 */ s8 font_desc_arg_a;
    /* 0x06 */ s8 font_desc_arg_b;
    /* 0x07 */ u8 pad_07[0x1];
    /* 0x08 */ u32 slot_mask;
    /* 0x0c */ union { u32 coords_pool; u32 inner_ctx; u32 arr_nodes; u32 node_head; } pool_u;
    /* 0x10 */ u32 anchors;
    /* 0x14 */ u32 recs;
    /* 0x18 */ s32 layer_hdr;
    /* 0x1c */ u32 tile_pool;
    /* 0x20 */ u16 slot_cap;
    /* 0x22 */ u8 desc_bank_entry_ptr_byte;
    /* 0x23 */ u8 pad_23[0x1];
    /* 0x24 */ u32 font_obj_or_cap_entry_ptr;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2c */ u16 tile_base;
    /* 0x2e */ u8 pad_2e[0x2];
} CaptionCtx; /* sizeof == 0x30 */

/* TexDesc (0x40 B): texture descriptor union (TexDescReq_71d4/TexDescArg/paged TexDesc); TexDescReq56/64 palette@4 RESIDUAL conflict, not converted */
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
    /* 0x2c */ s8 mips;
    /* 0x2d */ u8 pad_2d[0x3];
    /* 0x30 */ s32 flags;
    /* 0x34 */ F5ColorRGBA color;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3c */ s32 jpeg_info_ptr;
} TexDesc; /* sizeof == 0x40 */

/* InstRec (0x28 B): texture instance record union (mode5/texmat/cluster) */
typedef struct InstRec {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 w;
    /* 0x05 */ u8 h;
    /* 0x06 */ u16 pal_id;
    /* 0x08 */ u32 tex_off;
    /* 0x0c */ u32 bits;
    /* 0x10 */ u8 tex_fmt;
    /* 0x11 */ u8 mip;
    /* 0x12 */ u8 pal_r;
    /* 0x13 */ u8 pal_g;
    /* 0x14 */ u8 pal_b;
    /* 0x15 */ u8 refcnt;
    /* 0x16 */ u16 inst_word;
    /* 0x18 */ u8 name_prefix[4];
    /* 0x1c */ u8 tex_flags_byte_u8;
    /* 0x1d */ u8 n_mips;
    /* 0x1e */ u8 anim_idx;
    /* 0x1f */ u8 fx_mode;
    /* 0x20 */ u8 pad_20[0x1];
    /* 0x21 */ u8 anim_frame;
    /* 0x22 */ u16 row_id;
    /* 0x24 */ u32 dl_ptr;
} InstRec; /* sizeof == 0x28 */

/* TexMatSlot (0x4 B): texture material slot */
typedef struct TexMatSlot {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 inst_idx;
} TexMatSlot; /* sizeof == 0x4 */

/* TimerRecord (0x1c B): delayed timer record (Rec28) */
typedef struct TimerRecord {
    /* 0x00 */ u32 period;
    /* 0x04 */ s32 last_t;
    /* 0x08 */ u8 c_memcpy_u8[0x10];
    /* 0x18 */ u32 next;
} TimerRecord; /* sizeof == 0x1c */

/* ThingTimerRec (0x2c B): thing timer/state record written by the
 * set_timer_mode2 / set_dst_mode6 / play_sound (mode@5, value@8),
 * set_pulse_timer (duration@0x20, deadline@0x24) and
 * set_timer_flag8 (deadline@0x28) setters; all deadlines are
 * gate_thresh_f + ms. Distinct from pool TimerRecord (Rec28). */
typedef struct ThingTimerRec {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 pad_4;
    /* 0x05 */ s8 mode_5;
    /* 0x06 */ u16 pad_6;
    /* 0x08 */ u32 value_8;
    /* 0x0C */ u8 pad_C[0xC];
    /* 0x18 */ u32 msec_deadline;
    /* 0x1C */ u32 pad_1C;
    /* 0x20 */ u32 pulse_duration;
    /* 0x24 */ u32 pulse_deadline;
    /* 0x28 */ u32 fade_deadline;
} ThingTimerRec; /* sizeof == 0x2c */

/* TimerTblEntry (0x14 B): delayed timer dispatch table entry (TblEntry) */
typedef struct TimerTblEntry {
    /* 0x00 */ u32 period;
    /* 0x04 */ u32 last_t;
    /* 0x08 */ u32 cb; /* HANDLE of s32 (*cb)(u32, s32, s32) */
    /* 0x0c */ s32 enabled;
    /* 0x10 */ s32 user_arg;
} TimerTblEntry; /* sizeof == 0x14 */

/* HmtEntry (0x38 B): HMT record (rs3d_hmt_hob_lookup TU) */
typedef struct HmtEntry {
    /* 0x00 */ u32 ptrs[8];
    /* 0x20 */ u32 palette;
    /* 0x24 */ u32 name_ptr;
    /* 0x28 */ u8 pad_28[5];
    /* 0x2D */ s8 special_mode;
    /* 0x2E */ u8 pad_2e[2];
    /* 0x30 */ s32 flags;
    /* 0x34 */ u8 pad_34[4];
} HmtEntry; /* sizeof == 0x38 */

/* TexRef (0x14 B): HMT texture reference */
typedef struct TexRef {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 hmt_idx;
    /* 0x04 */ u8 pad_04[0x10];
} TexRef; /* sizeof == 0x14 */

/* HobModel (0x74 B): HOB model object (rs3d_hmt_hob_lookup TU) */
typedef struct HobModel {
    /* 0x00 */ u8 name[0x10];
    /* 0x10 */ u32 root_node;
    /* 0x14 */ u32 joint_table;
    /* 0x18 */ u32 part_lists;
    /* 0x1c */ u8 pad_1c[0xc];
    /* 0x28 */ u32 submesh_names;
    /* 0x2c */ u32 reloc_chain;
    /* 0x30 */ u32 geom_data;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ u16 flags_u16;
    /* 0x3a */ u16 is_loaded;
    /* 0x3c */ u8 pad_3c[0x1c];
    /* 0x58 */ u32 aux_data;
    /* 0x5c */ u8 pad_5c[0x18];
} HobModel; /* sizeof == 0x74 */

/* GlyphDesc (0x8 B): font glyph descriptor */
typedef struct GlyphDesc {
    /* 0x00 */ u16 offset;
    /* 0x02 */ u8 width;
    /* 0x03 */ u8 height;
    /* 0x04 */ s8 advance;
    /* 0x05 */ u8 y_offset;
    /* 0x06 */ s8 tex_delta;
    /* 0x07 */ u8 pad_07[0x1];
} GlyphDesc; /* sizeof == 0x8 */

/* FontObj (0x30 B): font object (font_loader) */
typedef struct FontObj {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 flags;
    /* 0x24 */ u32 glyphs;
    /* 0x28 */ s32 tex_bytes;
    /* 0x2c */ s16 base_tex;
    /* 0x2e */ s8 char_spacing;
    /* 0x2f */ s8 line_spacing;
} FontObj; /* sizeof == 0x30 */

/* JpegOpenCfg (0x40 B): jpeg open config (mode@2 text_page view; mode@3 views RESIDUAL) */
typedef struct JpegOpenCfg {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ u8 mode;
    /* 0x03 */ u8 color_fmt;
    /* 0x04 */ u8 dim_w;
    /* 0x05 */ u8 dim_h_byte;
    /* 0x06 */ u8 flags_byte;
    /* 0x07 */ u8 pad_07[0x39];
} JpegOpenCfg; /* sizeof == 0x40 */

/* CanvasCtx (0xc0 B): canvas/display-segment context union (frontend_canvas + title_sequence + attract DispSegDesc) */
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
    /* 0x24 */ u8 mtx[0x9C];
} CanvasCtx; /* sizeof == 0xc0 */

/* RecordTable64 (0x140 B): parallel pointer/age tables swept by
 * record_table64_age_sweep (WorldCtx.f_0xe0 points at one). */
typedef struct RecordTable64 {
    /* 0x00 */ u32 entries[64];
    /* 0x100 */ u8 ages[64];
} RecordTable64;

/* WorldCtx (0xe8 B): world/render root context (RenderCtx layout + frontend_canvas/pop slices) */
typedef struct WorldCtx {
    /* 0x00 */ u32 fx_vec3s;
    /* 0x04 */ u32 buf1;
    /* 0x08 */ u32 head_base; /* dual view: 8B-entry array base (sith) / elem list head (frontend); union member form rejected by exact-object scheduling (wave22) */
    /* 0x0c */ u32 cells;
    /* 0x10 */ u32 puppet_tracks;
    /* 0x14 */ u32 things;
    /* 0x18 */ u32 cog_nodes;
    /* 0x1c */ u32 cog_offsets;
    /* 0x20 */ u32 cog_links;
    /* 0x24 */ u32 subd30_recs;
    /* 0x28 */ u32 flags_s32;
    /* 0x2c */ u32 rec1c_base;
    /* 0x30 */ u32 sub23_recs;
    /* 0x34 */ u32 ptry_entries;
    /* 0x38 */ u32 psub_table;
    /* 0x3c */ u32 path_recs;
    /* 0x40 */ u16 count_u16;
    /* 0x42 */ u16 cell_count;
    /* 0x44 */ u16 wrld_count_10;
    /* 0x46 */ u16 wrld_count_12;
    /* 0x48 */ u16 mesh_idx_count;
    /* 0x4a */ u16 wrld_count_1a;
    /* 0x4c */ u16 thing_count;
    /* 0x4e */ u16 wrld_count_20;
    /* 0x50 */ u16 wrld_count_22;
    /* 0x52 */ u16 thing_scan_start;
    /* 0x54 */ u16 wrld_count_38;
    /* 0x56 */ u16 cog_count;
    /* 0x58 */ u16 subd30_count;
    /* 0x5a */ u16 aimf_count;
    /* 0x5c */ u16 sub23_count;
    /* 0x5e */ u16 sub11c_count;
    /* 0x60 */ u16 wrld_count_2e;
    /* 0x62 */ u16 sprite_count;
    /* 0x64 */ s32 thing_high;
    /* 0x68 */ u32 mesh_mgr;
    /* 0x6c */ u32 paged_cache;
    /* 0x70 */ u32 kmap_indices;
    /* 0x74 */ u32 sub74_ctx;
    /* 0x78 */ u32 atlas_ctx;
    /* 0x7c */ u32 queue_ctx;
    /* 0x80 */ u32 glow_sub;
    /* 0x84 */ u32 sized_ctx;
    /* 0x88 */ u32 sub11c_recs;
    /* 0x8c */ u32 tex_rec_sub;
    /* 0x90 */ u32 sound_entries;
    /* 0x94 */ u32 tile_ctx;
    /* 0x98 */ u32 mesh_ctx;
    /* 0x9c */ u32 ovl77_mgr;
    /* 0xa0 */ u32 cache_mgr;
    /* 0xa4 */ u32 sprite_tex;
    /* 0xa8 */ u32 cog_remap;
    /* 0xac */ u32 screen_tint_state;
    /* 0xb0 */ u32 slot_table;
    /* 0xb4 */ u32 color_ramp;
    /* 0xb8 */ u32 gate_table;
    /* 0xbc */ u32 vthg_table;
    /* 0xc0 */ u32 group_rec_base;
    /* 0xc4 */ u32 ring_build_u32;
    /* 0xc8 */ u32 lock_update_u32;
    /* 0xcc */ u32 muzzle_obj;
    /* 0xd0 */ u32 particle_pool;
    /* 0xd4 */ u32 tint_store_u32;
    /* 0xd8 */ u32 table16_recs;
    /* 0xdc */ u32 slot_links;
    /* 0xe0 */ u32 age_sweep_u32;
    /* 0xe4 */ u32 stream_ctx;
} WorldCtx; /* sizeof == 0xe8 */

/* HudMsgSlot (0x4 B): HUD message slot (MsgSub4/SlotPair) */
typedef struct HudMsgSlot {
    /* 0x00 */ u16 dl_id;
    /* 0x02 */ s16 slot_id;
} HudMsgSlot; /* sizeof == 0x4 */

/* HudBarRec: DELETED (wave19_w4 cascade). Zero store/src users of the name; sole embedder HudCtx.arr4E8[16] (@0x4e8, 0x28-stride) is accessed by 0 of HudCtx's 14 store users (store-wide arr4E8 token hit is hud_value_text_render's Rs3dLoHudSlotBarWorld.arr4E8 in f5_ovl_rs3d_types.h, a different type). Field retyped to opaque u8[0x280] in HudCtx below; offset/size preserved. */

/* HudCtx (0xadc B): HUD context union (cluster HudCtx + hud_value WorldSub8C + frontend_options HudMsgCtx slices) */
typedef struct HudCtx {
    /* 0x00 */ u8 pad_00[0x1a0];
    /* 0x1a0 */ u32 inst;
    /* 0x1a4 */ f32 timer;
    /* 0x1a8 */ s32 item_id;
    /* 0x1ac */ u8 played_sfx;
    /* 0x1ad */ u8 done;
    /* 0x1ae */ u8 pad_1ae[0x7a];
    /* 0x228 */ u8 banner[0x28];
    /* 0x250 */ u8 ban_r;
    /* 0x251 */ u8 ban_g;
    /* 0x252 */ u8 ban_b;
    /* 0x253 */ u8 pad_253[0x15];
    /* 0x268 */ f32 open_t;
    /* 0x26c */ u8 pad_26c[0xf0];
    /* 0x35c */ u32 msg_slots;
    /* 0x360 */ u8 pad_360[0xc];
    /* 0x36c */ f32 alpha_scale_flt;
    /* 0x370 */ u8 pad_370[0x2];
    /* 0x372 */ s16 last_fail_sfx_idx;
    /* 0x374 */ s32 pending_slot;
    /* 0x378 */ f32 slot_timer;
    /* 0x37c */ u32 pad_37c;
    /* 0x380 */ s32 active_slot_idx;
    /* 0x384 */ u8 pad_384[0x18];
    /* 0x39c */ f32 key_timer;
    /* 0x3a0 */ s32 slot_key;
    /* 0x3a4 */ u8 pad_3a4[0x144];
    /* 0x4e8 */ u8 bar_slots_buf[0x280]; /* was HudBarRec[16] (0x28 ea) -- wave19_w4 cascade, see HudBarRec tombstone */
    /* 0x768 */ u8 pad_768[0xa0];
    /* 0x808 */ s8 hud_msgcode_string_array_idx;
    /* 0x809 */ u8 pad_809[0x13];
    /* 0x81c */ f32 row_scroll_offsets[4];
    /* 0x82c */ f32 health_scale_flt;
    /* 0x830 */ u32 pad_830;
    /* 0x834 */ s32 saved_action_id;
    /* 0x838 */ s32 layout_ctx;
    /* 0x83c */ u32 msg_draw_node_ptr;
    /* 0x840 */ u8 pad_840[0x4];
    /* 0x844 */ s8 mode_idx;
    /* 0x845 */ s8 cur_row;
    /* 0x846 */ u8 row_count;
    /* 0x847 */ u8 state;
    /* 0x848 */ u8 pending_row;
    /* 0x849 */ s8 next_mode;
    /* 0x84a */ s8 exit_action;
    /* 0x84b */ s8 prev_mode;
    /* 0x84c */ u8 exit_confirm_lock;
    /* 0x84d */ u8 load_selected;
    /* 0x84e */ u8 quit_selected;
    /* 0x84f */ u8 save_and_resume;
    /* 0x850 */ f32 fade_t;
    /* 0x854 */ f32 pulse_t;
    /* 0x858 */ s32 row_objs[8];
    /* 0x878 */ s8 row_ids[8];
    /* 0x880 */ s8 row_sub[8];
    /* 0x888 */ u16 texmat_ids[12];
    /* 0x8a0 */ CaptionRec item0;
    /* 0x8dc */ u16 item0_tiles[10];
    /* 0x8f0 */ CaptionPair item0_coords[10];
    /* 0x918 */ u16 item1_tile;
    /* 0x91a */ u16 item2_tiles[2];
    /* 0x91e */ CaptionPair item2_coords[2];
    /* 0x926 */ u16 pad_926;
    /* 0x928 */ CaptionRec item1;
    /* 0x964 */ CaptionRec item2;
    /* 0x9a0 */ u8 buf_a[0x60];
    /* 0xa00 */ u8 buf_b[0x60];
    /* 0xa60 */ u8 buf_c[0x60];
    /* 0xac0 */ u8 pad_ac0[0x10];
    /* 0xad0 */ f32 slider_t;
    /* 0xad4 */ u8 prev_vol_1;
    /* 0xad5 */ u8 prev_vol_2;
    /* 0xad6 */ u8 slider_idx;
    /* 0xad7 */ u8 pad_ad7[0x1];
    /* 0xad8 */ s32 voice_handle;
} HudCtx; /* sizeof == 0xadc */

/* ParticleSub (0x28 B): particle sub-record (SithThingSubFlagsView, particle_slot_pool TU) */
typedef struct ParticleSub {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u16 particle_pool_word;
    /* 0x06 */ s16 particle_count;
    /* 0x08 */ f32 quad_w;
    /* 0x0c */ f32 quad_h;
    /* 0x10 */ u8 color_r;
    /* 0x11 */ u8 color_g;
    /* 0x12 */ u8 color_b;
    /* 0x13 */ u8 eased_byte;
    /* 0x14 */ u32 frame_desc_ptr;
    /* 0x18 */ u32 keyframe_ramp_ptr;
    /* 0x1c */ u16 cols;
    /* 0x1e */ u16 rows;
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
} ParticleSub; /* sizeof == 0x28 */

/* ParticleSlot (0x10c B): particle slot (Slot10C, particle_slot_pool TU) */
typedef struct ParticleSlot {
    /* 0x00 */ union { u32 flags; f32 scale_x; } flags_u;
    /* 0x04 */ f32 scale_y;
    /* 0x08 */ u8 color_r;
    /* 0x09 */ u8 color_g;
    /* 0x0a */ union { u16 fA; struct { u8 bA; u8 fB; } b; } color_ba_u;
    /* 0x0c */ u16 slot_word;
    /* 0x0e */ u16 flags_u16;
    /* 0x10 */ s16 pos_x256;
    /* 0x12 */ s16 pos_y256;
    /* 0x14 */ s32 pos_z256;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ u32 anim_timer;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ u32 next;
    /* 0x2c */ f32 slot_flt;
    /* 0x30 */ f32 particle_desc;
    /* 0x34 */ f32 vel_x;
    /* 0x38 */ f32 vel_y;
    /* 0x3c */ f32 particle_desc_f3_c;
    /* 0x40 */ f32 vel_dt_scale;
    /* 0x44 */ f32 p_particle_desc_flt;
    /* 0x48 */ u32 emitter;
    /* 0x4c */ u8 pad_4c[0x1c];
    /* 0x68 */ u32 buf;
    /* 0x6c */ u8 pad_6c[0x1c];
    /* 0x88 */ ParticleSub draw_sub;
    /* 0xb0 */ u8 pad_b0[0x38];
    /* 0xe8 */ f32 prog;
    /* 0xec */ f32 decay_rate;
    /* 0xf0 */ u32 update_fn; /* HANDLE of void (*fF0)(void *, s32) */
    /* 0xf4 */ F5Vec3f pos;
    /* 0x100 */ F5Vec3f vel;
} ParticleSlot; /* sizeof == 0x10c */

/* CamSlotSlice (0x50 B): camera slot handles view at CameraCtrlSlot+0x3A8 (Rs3dLoCamSlot layout) */
typedef struct CamSlotSlice {
    /* 0x00 */ s32 handles[20];
} CamSlotSlice; /* sizeof == 0x50 */

/* CameraCtrlSlot (0x830 B): camera control slot union (CamCtrl + CtrlObj + Slot554 slices + camera_slot lane views 0x30c..0x82c); f144 s32 view RESIDUAL conflict */
typedef struct CameraCtrlSlot {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 pad_04[0xc];
    /* 0x10 */ u32 primary_focus_thing;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 sector;
    /* 0x1c */ u8 pad_1c[0x48];
    /* 0x64 */ F5Vec3f look_pos;
    /* 0x70 */ u8 pad_70[0xc];
    /* 0x7c */ s32 pos_interp_state;
    /* 0x80 */ u8 pad_80[0x4];
    /* 0x84 */ s32 focus_interp_state;
    /* 0x88 */ u8 pad_88[0xc];
    /* 0x94 */ F5Vec3f pos;
    /* 0xa0 */ F5Vec3f focus_pos;
    /* 0xac */ u8 pad_ac[0x14];
    /* 0xc0 */ u32 cam_flags;
    /* 0xc4 */ u32 follow_offset_mode;
    /* 0xc8 */ s32 clip_sector;
    /* 0xcc */ u8 pad_cc[0x30];
    /* 0xfc */ f32 smooth_dist;
    /* 0x100 */ u8 pad_100[0x8];
    /* 0x108 */ f32 blend_weight;
    /* 0x10c */ u8 pad_10c[0x4];
    /* 0x110 */ f32 blend_scale;
    /* 0x114 */ u8 pad_114[0xc];
    /* 0x120 */ F5Vec3f smooth_cam_pos;
    /* 0x12c */ f32 cur_yaw;
    /* 0x130 */ u8 pad_130[0x4];
    /* 0x134 */ f32 cur_pitch;
    /* 0x138 */ u8 pad_138[0xc];
    /* 0x144 */ f32 yaw_settle_timer;
    /* 0x148 */ s32 recenter_timer;
    /* 0x14C */ u8 pad_14c[0x1C0];
    /* 0x30C */ u8 val_all_u8[0x50];
    /* 0x35C */ u32 inv_items_ptr;
    /* 0x360 */ s32 instance_release_s32;
    /* 0x364 */ s16 cur_slot_id;
    /* 0x366 */ u8 pad_366[0x02];
    /* 0x368 */ s32 id_s32;
    /* 0x36C */ f32 col_expand_t;
    /* 0x370 */ u8 pad_370[0x34];
    /* 0x3A4 */ u8 counts[4];
    /* 0x3A8 */ CamSlotSlice f3A8slice[0];
    /* 0x3A8 */ s32 item_dl_insts[4][20];
    /* 0x4E8 */ s16 h[4][20];
    /* 0x588 */ f32 item_spin_speeds[4][20];
    /* 0x6C8 */ f32 item_rot_angles[4][20];
    /* 0x808 */ s8 cur_chan;
    /* 0x809 */ u8 pad_809[0x13];
    /* 0x81C */ f32 cur_chan_flt[4];
    /* 0x82C */ f32 row_expand_t;
} CameraCtrlSlot; /* sizeof == 0x830 */

/* AtlasCtx (0x20b4 B): texture atlas context union (atlas_tex_slot_manager slices) */
typedef struct AtlasCtx {
    /* 0x00 */ u32 free_mask[12];
    /* 0x30 */ u16 cell_words[0x180];
    /* 0x330 */ s16 slot_free;
    /* 0x332 */ u16 count_u16;
    /* 0x334 */ s16 page_total;
    /* 0x336 */ u16 page_free;
    /* 0x338 */ u32 extents[0xBF];
    /* 0x634 */ s16 ext_cnt;
    /* 0x636 */ u16 slot_to_mat[0x180];
    /* 0x936 */ u16 frame_tex[0x27D];
    /* 0xe30 */ u32 occ_mask[12];
    /* 0xe60 */ u8 pad_e60[0x94];
    /* 0xef4 */ u16 rel_cnt;
    /* 0xef6 */ u8 timer_extents[0x48];
    /* 0xf3e */ s16 active_timers;
    /* 0xf40 */ u8 atlas_locked;
    /* 0xf41 */ u8 tex_atlas;
    /* 0xf42 */ u16 mat_slots[0x180];
    /* 0x1242 */ u8 pad_1242[0x94a];
    /* 0x1b8c */ s32 rom_handle;
    /* 0x1b90 */ s32 idx_handle;
    /* 0x1b94 */ u32 mutex;
    /* 0x1b98 */ u32 tex_base;
    /* 0x1b9c */ u32 id_list;
    /* 0x1ba0 */ u16 anim_count;
    /* 0x1ba2 */ u16 anim_frame_total;
    /* 0x1ba4 */ u16 anim_inst[0x40];
    /* 0x1c24 */ u8 max_frames[0x40];
    /* 0x1c64 */ u16 frame_tex_base[0x40];
    /* 0x1ce4 */ u32 anim_bits[4];
    /* 0x1cf4 */ f32 anim_t[0x40];
    /* 0x1df4 */ f32 anim_speed[0x40];
    /* 0x1ef4 */ u8 cur_frame[0x40];
    /* 0x1f34 */ u32 anim_task[0x40];
    /* 0x2034 */ u16 spec_count;
    /* 0x2036 */ u16 spec_mat_head;
    /* 0x2038 */ u8 pad_2038[0x74];
    /* 0x20ac */ u32 upload_buf;
    /* 0x20b0 */ u8 ctx_backup[4];
    /* 0x20b4 */ u8 pad_20b4[0xffc];
    /* 0x30b0 */ u32 read_buf_hdr;
    /* 0x30b4 */ u8 pad_30b4[0x5c];
    /* 0x3110 */ s32 read_offset;
    /* 0x3114 */ u8 pad_3114[0xC];
    /* 0x3120 */ u8 tex_data[1];
} AtlasCtx; /* sizeof == 0x3124 */

/* ModeTableEntry (0x1c B): mode table entry (frontend_canvas_world_ctx TU) */
typedef struct ModeTableEntry {
    /* 0x00 */ u16 w;
    /* 0x02 */ u16 h;
    /* 0x04 */ u8 math_sin_u8;
    /* 0x05 */ u8 h_extra_b;
    /* 0x06 */ u8 with_coldtbl;
    /* 0x07 */ u8 snd_voice_count;
    /* 0x08 */ u8 exp_pool_kb;
    /* 0x09 */ u8 snd_sfx_voices;
    /* 0x0a */ u16 base_pool_kb;
    /* 0x0c */ u16 tex_atlas_kb;
    /* 0x0e */ u16 count_u16;
    /* 0x10 */ u16 dl_pool_kb;
    /* 0x12 */ u8 cache_construct_u8;
    /* 0x13 */ u8 rect_arg_b;
    /* 0x14 */ u16 mode_flags;
    /* 0x16 */ u8 pad_16[0x2];
    /* 0x18 */ s32 p_sector;
} ModeTableEntry; /* sizeof == 0x1c */

/* ModeGfxCfg (0x48 B): mode gfx config (frontend_canvas_world_ctx TU) */
typedef struct ModeGfxCfg {
    /* 0x00 */ u8 pad_00[0x6];
    /* 0x06 */ s16 fill_rec_count2;
    /* 0x08 */ u16 w;
    /* 0x0a */ u16 h;
    /* 0x0c */ u8 with_coldtbl;
    /* 0x0d */ u8 pad_0d[0x3];
    /* 0x10 */ s32 snd_freq;
    /* 0x14 */ u8 snd_voices;
    /* 0x15 */ u8 snd_music_voices;
    /* 0x16 */ u8 snd_sfx_voices;
    /* 0x17 */ u8 pad_17[0x1];
    /* 0x18 */ u16 snd_studios;
    /* 0x1a */ u8 pad_1a[0x2];
    /* 0x1c */ s32 flags_s32;
    /* 0x20 */ u8 pad_20[0x8];
    /* 0x28 */ s32 arena_bytes;
    /* 0x2c */ s32 fb_offset;
    /* 0x30 */ s32 pal_delta;
    /* 0x34 */ s16 texmat_count;
    /* 0x36 */ s16 texchan_id;
    /* 0x38 */ u8 pad_38[0x6];
    /* 0x3e */ s16 flags_s16;
    /* 0x40 */ s16 h_extra_b;
    /* 0x42 */ u8 pad_42[0x2];
    /* 0x44 */ s32 mode_flags;
} ModeGfxCfg; /* sizeof == 0x48 */

/* ResHdr (0x1a B): resource header slice (frontend_canvas_world_ctx TU) */
typedef struct ResHdr {
    /* 0x00 */ u8 pad_00[0x16];
    /* 0x16 */ u16 render_entry_count;
    /* 0x18 */ u16 omod_count;
} ResHdr; /* sizeof == 0x1a */

/* WpCtx (0x13e8 B): world-partition context union (frontend_canvas WpCtx + cluster WpCtx slices) */
/* AudioMusicCtx (0x4A0 B): background music/sequence context at WorldCtx.queue_ctx */
typedef struct AudioMusicCtx {
    /* 0x000 */ u8 pad_00[0x0C];
    /* 0x00C */ s32 rom_handle_a;
    /* 0x010 */ s32 rom_handle_b;
    /* 0x014 */ u8 pad_14[0x28];
    /* 0x03C */ u32 seq_data[0x8B];
    /* 0x268 */ s32 seq_handles[0x8B];
    /* 0x494 */ u32 worker_task;
    /* 0x498 */ u32 mutex;
    /* 0x49C */ u32 req_queue;
} AudioMusicCtx; /* sizeof == 0x4A0 */

/* AudioSeqReq (0x14 B): async music request message (attract_ctx_queue.c) */
typedef struct AudioSeqReq {
    /* 0x00 */ u8 pad_00[0x0C];
    /* 0x0C */ u32 param_val;
    /* 0x10 */ u16 key_id;
    /* 0x12 */ u8 flag_byte;
    /* 0x13 */ u8 pad_13;
} AudioSeqReq; /* sizeof == 0x14 */

/* TexResHdr (0x10 B): texture resource header (hud_value_health_render.c) */
typedef struct TexResHdr {
    /* 0x00 */ s32 fmt;
    /* 0x04 */ u32 pad_04;
    /* 0x08 */ u16 w;
    /* 0x0A */ u16 h;
    /* 0x0C */ u32 pad_0c;
} TexResHdr; /* sizeof == 0x10 */

/* TextPageTrackCtx (0x54 B): text page JPEG/tracking context (text_page_texture_loader.c) */
typedef struct TextPageTrackCtx {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u32 work_buf;
    /* 0x1C */ u8 pad_1c[0x34];
    /* 0x50 */ u32 jpeg_ctx;
} TextPageTrackCtx; /* sizeof == 0x54 */

/* SpriteRec1C (0x1C B): sprite record entry in WorldCtx.rec1c_base (record_drive.c) */
typedef struct SpriteRec1C {
    /* 0x00 */ u8 pad_00;
    /* 0x01 */ u8 key_byte;
    /* 0x02 */ u8 pad_02[0x0E];
    /* 0x10 */ F5Vec3f pos;
} SpriteRec1C; /* sizeof == 0x1C */

/* WorldRec8 (0x08 B): 8-byte surface/head entry in WorldCtx.head_base & WpCtx.surfaces */
typedef struct WorldRec8 {
    /* 0x00 */ s32 flags;
    /* 0x04 */ u8 pad_04[2];
    /* 0x06 */ u8 stamp_byte;
    /* 0x07 */ u8 pad_07;
} WorldRec8; /* sizeof == 0x08 */

/* KtrkEntry (0x38 B): puppet keyframe track entry in WorldCtx.puppet_tracks */
typedef struct KtrkEntry {
    /* 0x00 */ u8 pad_00[3];
    /* 0x03 */ u8 fps;
    /* 0x04 */ u8 pad_04[0x34];
} KtrkEntry; /* sizeof == 0x38 */

/* SithMeshSubEntry (0x16 B): submesh mount entry at SithThingMeshHeader + 0x22 */
typedef struct SithMeshSubEntry {
    /* 0x00 */ u16 pad_00[2];
    /* 0x04 */ u16 mount_packed;
    /* 0x06 */ u8 pad_06[0x10];
} SithMeshSubEntry; /* sizeof == 0x16 */

/* GeoSpanRec (0x08 B): span header passed to geo_cell_span_byte_stamp (sized_ctx.c) */
typedef struct GeoSpanRec {
    /* 0x00 */ u16 pad_00;
    /* 0x02 */ u16 start_idx;
    /* 0x04 */ u8 span_count;
    /* 0x05 */ u8 pad_05[3];
} GeoSpanRec; /* sizeof == 0x08 */

/* AuxMgrInstRec (0x0C B): instance record referenced by aux88_record_release_by_kind */
typedef struct AuxMgrInstRec {
    /* 0x00 */ u32 pad_00;
    /* 0x04 */ s32 state;
    /* 0x08 */ u16 idx;
    /* 0x0A */ u16 pad_0a;
} AuxMgrInstRec; /* sizeof == 0x0C */

/* ColorRampState (0x04 B): underwater color ramp state (drive_ring_str_table.c) */
typedef struct ColorRampState {
    /* 0x00 */ u8 active;
    /* 0x01 */ s8 inv_flag;
    /* 0x02 */ u8 underwater_mode;
    /* 0x03 */ u8 pad_03;
} ColorRampState; /* sizeof == 0x04 */

/* MeshCtx (0x34C B): collision mesh cache context (mesh_ctx_lifecycle.c) */
typedef struct MeshCtx {
    /* 0x000 */ u8 pad_000[0x08];
    /* 0x008 */ u8 slot_a[0x80];
    /* 0x088 */ u8 slot_b[0x1A0];
    /* 0x228 */ u32 ctrl_block;
    /* 0x22C */ u8 slot_c[0x80];
    /* 0x2AC */ u8 slot_d[0x80];
    /* 0x32C */ u32 data_aligned;
    /* 0x330 */ u32 rom_handle;
    /* 0x334 */ u32 suballoc;
    /* 0x338 */ u8 pad_338[0x14];
} MeshCtx; /* sizeof == 0x34C */

/* DynTaskCtx (0x1578 B): streaming world geometry worker context (scene_mutex_dyn_task.c) */
typedef struct DynTaskCtx {
    /* 0x0000 */ u8 loaded_bitmap[0x120];
    /* 0x0120 */ u8 hi_mem_bitmap[0x120];
    /* 0x0240 */ u8 lo_mem_bitmap[0x120];
    /* 0x0360 */ s16 pvs_row_bytes;
    /* 0x0362 */ u16 slot_stamp[0x900];
    /* 0x1562 */ u16 cur_stamp;
    /* 0x1564 */ u8 pad_1564[4];
    /* 0x1568 */ u32 task;
    /* 0x156C */ u32 mutex;
    /* 0x1570 */ u32 pnts_handle;
    /* 0x1574 */ u32 gsrf_handle;
} DynTaskCtx; /* sizeof == 0x1578 */

/* SurfOverrideSlot (0x10 B) & SurfOverrideTable: dynamic surface material override table at WorldCtx.slot_table */
typedef struct SurfOverrideSlot {
    /* 0x00 */ u16 surf_idx;
    /* 0x02 */ u16 pad_02;
    /* 0x04 */ u16 base_cel;
    /* 0x06 */ u8 cel_off;
    /* 0x07 */ u8 pad_07;
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 geo_mode;
} SurfOverrideSlot; /* sizeof == 0x10 */

typedef struct SurfOverrideTable {
    /* 0x00 */ u32 rom_read_scratch;
    /* 0x04 */ u32 pad_04;
    /* 0x08 */ u32 count;
    /* 0x0C */ SurfOverrideSlot slots[1];
} SurfOverrideTable;

/* SithSwapListHdr (0x08 B) & SithSwapSlot (0x04 B): thing mesh swap list (sithThingSwapList.c) */
typedef struct SithSwapListHdr {
    /* 0x00 */ u32 data_block;
    /* 0x04 */ s16 count;
    /* 0x06 */ u16 pad_06;
} SithSwapListHdr; /* sizeof == 0x08 */

typedef struct SithSwapSlot {
    /* 0x00 */ s16 ref_idx;
    /* 0x02 */ u16 pad_02;
} SithSwapSlot; /* sizeof == 0x04 */

/* WpVertS16 (0x06 B): packed Q8 vertex in WpCtx.verts */
typedef struct WpVertS16 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} WpVertS16; /* sizeof == 0x06 */

/* SithDelayedEventRec (0x1C B): delayed timer queue node (sithEvent_pFirstQueuedEvent) */
typedef struct SithDelayedEventRec {
    /* 0x00 */ u32 deadline;
    /* 0x04 */ s32 event_type;
    /* 0x08 */ s32 cog_id;
    /* 0x0C */ s32 timer_id;
    /* 0x10 */ u32 arg_10;
    /* 0x14 */ u32 arg_14;
    /* 0x18 */ u32 next;
} SithDelayedEventRec; /* sizeof == 0x1C */

/* SithCutsceneCamState: rig camera state (sithCamera_pCutsceneCameraState) */
typedef struct SithCutsceneCamState {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 orient[12];
} SithCutsceneCamState;

/* SithTexRenderCtx: render texture context (g_sithRender_pTexCtx) */
typedef struct SithTexRenderCtx {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ u8 b_skip_rig;
} SithTexRenderCtx;

/* SithEffectTrailRec (0xB4 B): animated effect trail record (sithThingSpriteTint.c) */
typedef struct SithEffectTrailRec {
    /* 0x00 */ F5Vec3f pos_a;
    /* 0x0C */ F5Vec3f pos_b;
    /* 0x18 */ f32 dist;
    /* 0x1C */ f32 rate;
    /* 0x20 */ s32 param_20;
    /* 0x24 */ s32 param_24;
    /* 0x28 */ s32 cog_id;
    /* 0x2C */ s32 link_idx;
    /* 0x30 */ u8 pad_30[0x30];
    /* 0x60 */ u8 flag;
    /* 0x61 */ u8 pad_61[0x53];
} SithEffectTrailRec; /* sizeof == 0xB4 */

/* SithAnimTableJointHdr: puppet anim table joint indices (sithActor_UpdateAimJoints) */
typedef struct SithAnimTableJointHdr {
    /* 0x00 */ u8 pad_00[0x1F];
    /* 0x1F */ u8 joint_pitch_idx;
    /* 0x20 */ u8 joint_yaw_idx;
} SithAnimTableJointHdr;

/* SithShadowNodeHdr: thing shadow node header at SithThing.pShadowNodes */
typedef struct SithShadowNodeHdr {
    /* 0x00 */ u32 pad_00;
    /* 0x04 */ u8 flags;
} SithShadowNodeHdr;

/* AtlasTimerExtent (0x06 B): pending free-extent timer slot inside AtlasCtx.pad_ef6 */
typedef struct AtlasTimerExtent {
    /* 0x00 */ u8 active;
    /* 0x01 */ s8 age;
    /* 0x02 */ u16 start;
    /* 0x04 */ u16 len;
} AtlasTimerExtent; /* sizeof == 0x06 */

/* SithPuppetOwnerHdr: puppet channel owner header (anim_channel_block_free) */
typedef struct SithPuppetOwnerHdr {
    /* 0x00 */ u32 pad_00;
    /* 0x04 */ u32 puppet;
} SithPuppetOwnerHdr;

/* SimpleQuadCtx (0x14 B): simple quad descriptor holder (simple_quad.c) */
typedef struct SimpleQuadCtx {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u32 block_ptr;
} SimpleQuadCtx; /* sizeof == 0x14 */

/* TextObjExt (0x48 B): full allocated text object (texmat_block.c) */
typedef struct TextObjExt {
    /* 0x00 */ u32 next;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ u32 tiles;
    /* 0x0C */ u32 coords;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 depth;
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ u8 r;
    /* 0x29 */ u8 g;
    /* 0x2A */ u8 b;
    /* 0x2B */ u8 a;
    /* 0x2C */ u8 r2;
    /* 0x2D */ u8 g2;
    /* 0x2E */ u8 b2;
    /* 0x2F */ u8 a2;
    /* 0x30 */ u8 r3;
    /* 0x31 */ u8 g3;
    /* 0x32 */ u8 b3;
    /* 0x33 */ u8 a3;
    /* 0x34 */ u8 pad_34[4];
    /* 0x38 */ s8 shadow_dx;
    /* 0x39 */ s8 shadow_dy;
    /* 0x3A */ u8 shadow_alpha;
    /* 0x3B */ u8 pad_3b;
    /* 0x3C */ s16 glyph_cap;
    /* 0x3E */ u16 pad_3e;
    /* 0x40 */ u32 coord_buf;
    /* 0x44 */ u32 tile_buf;
} TextObjExt; /* sizeof == 0x48 */

/* StarfieldPoint (0x08 B) & StarfieldGeomBlock (0x41EC B) (scene_record.c) */
typedef struct StarfieldPoint {
    /* 0x00 */ s16 x_q8;
    /* 0x02 */ s16 y_q8;
    /* 0x04 */ s16 z_q8;
    /* 0x06 */ u8 size_idx;
    /* 0x07 */ u8 shade_idx;
} StarfieldPoint; /* sizeof == 0x08 */

typedef struct StarfieldGeomBlock {
    /* 0x0000 */ StarfieldPoint pts[0x800];
    /* 0x4000 */ F5ColorRGBA pal[0x20];
    /* 0x4080 */ s16 lut_pairs[0x20][2];
    /* 0x4100 */ u8 pad_4100[0x08];
    /* 0x4108 */ u32 link_ptr;
    /* 0x410C */ u32 node_ptr;
    /* 0x4110 */ u8 pad_4110[0x30];
    /* 0x4140 */ u8 node_hdr[0x08];
    /* 0x4148 */ s32 node_flags;
    /* 0x414C */ u8 pad_414c[0x14];
    /* 0x4160 */ u32 desc_ptr;
    /* 0x4164 */ u32 pts_ptr;
    /* 0x4168 */ u8 pad_4168[0x1C];
    /* 0x4184 */ u8 desc_hdr[0x04];
    /* 0x4188 */ u16 tex_id;
    /* 0x418A */ u16 pt_count;
    /* 0x418C */ f32 scale_x;
    /* 0x4190 */ f32 scale_y;
    /* 0x4194 */ u8 r;
    /* 0x4195 */ u8 g;
    /* 0x4196 */ u8 b;
    /* 0x4197 */ u8 a;
    /* 0x4198 */ u32 pal_ptr;
    /* 0x419C */ u32 lut_ptr;
    /* 0x41A0 */ u16 tile_w;
    /* 0x41A2 */ u16 tile_h;
    /* 0x41A4 */ f32 radius_a;
    /* 0x41A8 */ f32 radius_b;
    /* 0x41AC */ u8 pad_41ac[0x38];
    /* 0x41E4 */ f32 max_dist;
    /* 0x41E8 */ u32 pad_41e8;
} StarfieldGeomBlock; /* sizeof == 0x41EC */

/* PickupDescBlock (0x10 B) (scene_record.c) */
typedef struct PickupDescBlock {
    /* 0x00 */ u32 quad_inst;
    /* 0x04 */ F5Vec3f offset;
} PickupDescBlock; /* sizeof == 0x10 */

/* StickyLockCtx (0x154 B): lock-on target context at WorldCtx.lock_update_u32 (wpctx_mask.c) */
typedef struct StickyLockCtx {
    /* 0x000 */ u8 pad_000[0x138];
    /* 0x138 */ s32 target_handle;
    /* 0x13C */ s32 lock_timer;
    /* 0x140 */ u8 pad_140[0x10];
    /* 0x150 */ u8 lock_mode;
    /* 0x151 */ u8 pad_151[3];
} StickyLockCtx; /* sizeof == 0x154 */

/* ParticlePoolSlot (0x10C B): pool slot layout used by particle_pool_construct */
typedef struct ParticlePoolSlot {
    /* 0x000 */ u8 pad_00[0x0C];
    /* 0x00C */ u32 link_ptr;
    /* 0x010 */ u32 node_ptr;
    /* 0x014 */ u8 pad_14[0x30];
    /* 0x044 */ u32 hob_pad_00[2];
    /* 0x04C */ u32 hob_flags;
    /* 0x050 */ u8 hob_pad_0c[0x14];
    /* 0x064 */ u32 hob_desc;
    /* 0x068 */ u8 pad_68[0x20];
    /* 0x088 */ u8 draw_sub[0x84];
} ParticlePoolSlot; /* sizeof == 0x10C */

/* ParticlePoolBlock (0x86C B): 8 particle slots + 3 texture IDs (particle_slot_pool.c) */
typedef struct ParticlePoolBlock {
    /* 0x000 */ u32 pad_000;
    /* 0x004 */ ParticlePoolSlot slots[8];
    /* 0x864 */ u16 tex_debris;
    /* 0x866 */ u16 tex_blood;
    /* 0x868 */ u16 tex_blood_green;
    /* 0x86A */ u16 pad_86a;
} ParticlePoolBlock; /* sizeof == 0x86C */

/* WpWrldHeader (0x40 B): header of level .wrld resource referenced by WpCtx.wp08ca0_or_res_count_ptr */
typedef struct WpWrldHeader {
    /* 0x00 */ u32 pad_00;
    /* 0x04 */ s32 vert_count;
    /* 0x08 */ u8 pad_08[0x0C];
    /* 0x14 */ u16 sector_count;
    /* 0x16 */ u16 render_entry_count;
    /* 0x18 */ u8 pad_18[0x24];
    /* 0x3C */ f32 fov_scale;
} WpWrldHeader; /* sizeof == 0x40 */

/* WpViewCtx (0x84 B): active render camera/view context (g_sithRender_pActiveCameraCtx) */
typedef struct WpViewCtx {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s16 screen_w;
    /* 0x12 */ s16 screen_h;
    /* 0x14 */ s16 half_w;
    /* 0x16 */ s16 half_h;
    /* 0x18 */ f32 aspect_ratio;
    /* 0x1C */ f32 near_z;
    /* 0x20 */ f32 far_z;
    /* 0x24 */ f32 view_mtx[12];
    /* 0x54 */ u8 pad_54[0x30];
} WpViewCtx; /* sizeof == 0x84 */

/* WorldCellPosQ8 (0x0C B): mesh-mgr entry with Q8 fixed-point position at +6..+10 */
typedef struct WorldCellPosQ8 {
    /* 0x00 */ u16 pad_00;
    /* 0x02 */ u16 id;
    /* 0x04 */ u16 pad_04;
    /* 0x06 */ s16 pos_x_q8;
    /* 0x08 */ s16 pos_y_q8;
    /* 0x0A */ s16 pos_z_q8;
} WorldCellPosQ8; /* sizeof == 0x0C */

/* WorldVthgEntry (0x0E B): compact template spawn record in WorldCtx.vthg_table */
typedef struct WorldVthgEntry {
    /* 0x00 */ s16 pyr_q12[3];
    /* 0x06 */ s16 pos_q8[3];
    /* 0x0C */ u16 sector_idx;
} WorldVthgEntry; /* sizeof == 0x0E */

typedef struct WpCtx {
    /* 0x00 */ u32 wp08ca0_or_res_count_ptr;
    /* 0x04 */ u32 verts;
    /* 0x08 */ u32 normals;
    /* 0x0c */ u32 surfaces;
    /* 0x10 */ u32 sectors;
    /* 0x14 */ u32 portals;
    /* 0x18 */ u32 portal_lists;
    /* 0x1c */ u32 vert_vis_slots;
    /* 0x20 */ u32 render_entries;
    /* 0x24 */ u32 mat_indices;
    /* 0x28 */ u8 retBase[0x08];
    /* 0x30 */ u32 render_cursor;
    /* 0x34 */ u32 render_head;
    /* 0x38 */ f32 render_mtx[12];
    /* 0x68 */ u32 entries;
    /* 0x6c */ u32 entries_slab_b;
    /* 0x70 */ u32 tile_pool_buf;
    /* 0x74 */ u16 slots[0x900];
    /* 0x1274 */ u32 mask_words[12];
    /* 0x12a4 */ s32 rom_cache;
    /* 0x12a8 */ u32 dyn_task_ctx;
    /* 0x12ac */ u8 tint_base_r;
    /* 0x12ad */ u8 tint_base_g;
    /* 0x12ae */ u8 tint_base_b;
    /* 0x12af */ u8 tint_base_a;
    /* 0x12b0 */ f32 tint_scale;
    /* 0x12b4 */ u8 tint_r;
    /* 0x12b5 */ u8 tint_g;
    /* 0x12b6 */ u8 tint_b;
    /* 0x12b7 */ u8 tint_a;
    /* 0x12b8 */ u16 sector_idx;
    /* 0x12ba */ u16 free_cnt;
    /* 0x12bc */ u32 vis_sector_bits[0x48];
    /* 0x13dc */ f32 v_z;
    /* 0x13e0 */ f32 max_depth;
    /* 0x13e4 */ u32 count_u32;
} WpCtx; /* sizeof == 0x13e8 */

/* WpRomCache (0xec B): ROM block cache LRU context at WpCtx->f_12a4 (overlay/world/sector_tiles rom_block_cache_fetch_lru) */
typedef struct WpRomCache {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ u16 count;
    /* 0x82 */ u16 block_size;
    /* 0x84 */ s32 rom_base;
    /* 0x88 */ u16 lru_tick;
    /* 0x8A */ u16 pad_8a;
    /* 0x8C */ u32 offsets;
    /* 0x90 */ u32 cache_base;
    /* 0x94 */ u32 used_mask;
    /* 0x98 */ u16 lru_vals[20];
    /* 0xC0 */ u16 slot_to_id[20];
    /* 0xE8 */ u8 id_to_slot[1];
} WpRomCache; /* sizeof == 0xec */

/* SithHeadAttachEntry: first seen 0x4108bb90; row stride 0x23=35 proven by
   sithFX idx*35 binding onto world_ptr->sub23_recs and by
   sith_slot_desc_thing_attach p[i].f22 array walk over sub23_recs.
   f19/f1A/f1D/f1E: sithActor_SetHeadPYR head-angle attach indices.
   (Moved here from f5_ovl_ui_types.h: defining WorldCtx.sub23_recs lives
   in this header, and f5_ovl_ui_types.h includes this header first.) */
typedef struct SithHeadAttachEntry {
    u8 pad00[0x19];
    u8 head_joint_idx;
    u8 neck_joint_idx;
    u8 pad_1B[2];
    u8 torso_joint_idx;
    u8 spine_joint_idx;
    u8 pad_1F[3];
    u8 lookup_key_u8;
} SithHeadAttachEntry;

#ifdef __mips__
#define F5OVL_OFF_(T, f) ((u32)&(((T *)0)->f))
#define F5OVL_CHK_(n, c) extern char f5ovl_chk_##n[(c) ? 1 : -1]
F5OVL_CHK_(sz_F5Vec3f, sizeof(F5Vec3f) == 12);
F5OVL_CHK_(o_F5Vec3f_x, F5OVL_OFF_(F5Vec3f, x) == 0);
F5OVL_CHK_(o_F5Vec3f_y, F5OVL_OFF_(F5Vec3f, y) == 4);
F5OVL_CHK_(o_F5Vec3f_z, F5OVL_OFF_(F5Vec3f, z) == 8);
F5OVL_CHK_(sz_F5ColorRGBA, sizeof(F5ColorRGBA) == 4);
F5OVL_CHK_(o_F5ColorRGBA_r, F5OVL_OFF_(F5ColorRGBA, r) == 0);
F5OVL_CHK_(o_F5ColorRGBA_g, F5OVL_OFF_(F5ColorRGBA, g) == 1);
F5OVL_CHK_(o_F5ColorRGBA_b, F5OVL_OFF_(F5ColorRGBA, b) == 2);
F5OVL_CHK_(o_F5ColorRGBA_a, F5OVL_OFF_(F5ColorRGBA, a) == 3);
F5OVL_CHK_(sz_LayerRec, sizeof(LayerRec) == 60);
F5OVL_CHK_(o_LayerRec_next, F5OVL_OFF_(LayerRec, next) == 0);
F5OVL_CHK_(o_LayerRec_w, F5OVL_OFF_(LayerRec, w) == 4);
F5OVL_CHK_(o_LayerRec_h, F5OVL_OFF_(LayerRec, h) == 6);
F5OVL_CHK_(o_LayerRec_tile_table, F5OVL_OFF_(LayerRec, tile_table) == 8);
F5OVL_CHK_(o_LayerRec_coords, F5OVL_OFF_(LayerRec, coords) == 12);
F5OVL_CHK_(o_LayerRec_flags, F5OVL_OFF_(LayerRec, flags) == 16);
F5OVL_CHK_(o_LayerRec_pos_x, F5OVL_OFF_(LayerRec, pos_x) == 20);
F5OVL_CHK_(o_LayerRec_pos_y, F5OVL_OFF_(LayerRec, pos_y) == 24);
F5OVL_CHK_(o_LayerRec_pos_z, F5OVL_OFF_(LayerRec, pos_z) == 28);
F5OVL_CHK_(o_LayerRec_scale_x, F5OVL_OFF_(LayerRec, scale_x) == 32);
F5OVL_CHK_(o_LayerRec_scale_y, F5OVL_OFF_(LayerRec, scale_y) == 36);
F5OVL_CHK_(o_LayerRec_r, F5OVL_OFF_(LayerRec, r) == 40);
F5OVL_CHK_(o_LayerRec_g, F5OVL_OFF_(LayerRec, g) == 41);
F5OVL_CHK_(o_LayerRec_b, F5OVL_OFF_(LayerRec, b) == 42);
F5OVL_CHK_(o_LayerRec_a, F5OVL_OFF_(LayerRec, a) == 43);
F5OVL_CHK_(sz_LayerAnimArg, sizeof(LayerAnimArg) == 20);
F5OVL_CHK_(o_LayerAnimArg_first, F5OVL_OFF_(LayerAnimArg, first) == 0);
F5OVL_CHK_(o_LayerAnimArg_base, F5OVL_OFF_(LayerAnimArg, base) == 8);
F5OVL_CHK_(o_LayerAnimArg_box_val_cf_arg, F5OVL_OFF_(LayerAnimArg, box_val_cf_arg) == 12);
F5OVL_CHK_(sz_TextPageDim, sizeof(TextPageDim) == 16);
F5OVL_CHK_(o_TextPageDim_flags, F5OVL_OFF_(TextPageDim, flags) == 0);
F5OVL_CHK_(o_TextPageDim_w, F5OVL_OFF_(TextPageDim, w) == 8);
F5OVL_CHK_(o_TextPageDim_h, F5OVL_OFF_(TextPageDim, h) == 10);
F5OVL_CHK_(sz_TextPageObj, sizeof(TextPageObj) == 52);
F5OVL_CHK_(o_TextPageObj_tile_w, F5OVL_OFF_(TextPageObj, tile_w) == 0);
F5OVL_CHK_(o_TextPageObj_tile_h, F5OVL_OFF_(TextPageObj, tile_h) == 2);
F5OVL_CHK_(o_TextPageObj_bpp, F5OVL_OFF_(TextPageObj, bpp) == 4);
F5OVL_CHK_(o_TextPageObj_tile_count, F5OVL_OFF_(TextPageObj, tile_count) == 8);
F5OVL_CHK_(o_TextPageObj_layer, F5OVL_OFF_(TextPageObj, layer) == 12);
F5OVL_CHK_(o_TextPageObj_dim, F5OVL_OFF_(TextPageObj, dim) == 16);
F5OVL_CHK_(o_TextPageObj_tile_table, F5OVL_OFF_(TextPageObj, tile_table) == 20);
F5OVL_CHK_(o_TextPageObj_flag_18, F5OVL_OFF_(TextPageObj, flag_18) == 24);
F5OVL_CHK_(o_TextPageObj_dim_w, F5OVL_OFF_(TextPageObj, dim_w) == 48);
F5OVL_CHK_(o_TextPageObj_dim_h, F5OVL_OFF_(TextPageObj, dim_h) == 50);
F5OVL_CHK_(sz_CaptionPair, sizeof(CaptionPair) == 4);
F5OVL_CHK_(o_CaptionPair_x, F5OVL_OFF_(CaptionPair, x) == 0);
F5OVL_CHK_(o_CaptionPair_y, F5OVL_OFF_(CaptionPair, y) == 2);
F5OVL_CHK_(sz_CaptionRec, sizeof(CaptionRec) == 60);
F5OVL_CHK_(o_CaptionRec_count, F5OVL_OFF_(CaptionRec, count) == 4);
F5OVL_CHK_(o_CaptionRec_h, F5OVL_OFF_(CaptionRec, h) == 6);
F5OVL_CHK_(o_CaptionRec_tiles, F5OVL_OFF_(CaptionRec, tiles) == 8);
F5OVL_CHK_(o_CaptionRec_coords, F5OVL_OFF_(CaptionRec, coords) == 12);
F5OVL_CHK_(o_CaptionRec_flags, F5OVL_OFF_(CaptionRec, flags) == 16);
F5OVL_CHK_(o_CaptionRec_x, F5OVL_OFF_(CaptionRec, x) == 20);
F5OVL_CHK_(o_CaptionRec_y, F5OVL_OFF_(CaptionRec, y) == 24);
F5OVL_CHK_(o_CaptionRec_sx, F5OVL_OFF_(CaptionRec, sx) == 32);
F5OVL_CHK_(o_CaptionRec_sy, F5OVL_OFF_(CaptionRec, sy) == 36);
F5OVL_CHK_(o_CaptionRec_r, F5OVL_OFF_(CaptionRec, r) == 40);
F5OVL_CHK_(o_CaptionRec_g, F5OVL_OFF_(CaptionRec, g) == 41);
F5OVL_CHK_(o_CaptionRec_b, F5OVL_OFF_(CaptionRec, b) == 42);
F5OVL_CHK_(o_CaptionRec_a, F5OVL_OFF_(CaptionRec, a) == 43);
F5OVL_CHK_(o_CaptionRec_shadow_dx, F5OVL_OFF_(CaptionRec, shadow_dx) == 56);
F5OVL_CHK_(o_CaptionRec_shadow_dy, F5OVL_OFF_(CaptionRec, shadow_dy) == 57);
F5OVL_CHK_(o_CaptionRec_alpha, F5OVL_OFF_(CaptionRec, alpha) == 58);
F5OVL_CHK_(sz_CaptionCtx, sizeof(CaptionCtx) == 48);
F5OVL_CHK_(o_CaptionCtx_f_0, F5OVL_OFF_(CaptionCtx, f_0) == 0);
F5OVL_CHK_(o_CaptionCtx_line_h, F5OVL_OFF_(CaptionCtx, line_h) == 4);
F5OVL_CHK_(o_CaptionCtx_f_5, F5OVL_OFF_(CaptionCtx, f_5) == 5);
F5OVL_CHK_(o_CaptionCtx_f_6, F5OVL_OFF_(CaptionCtx, f_6) == 6);
F5OVL_CHK_(o_CaptionCtx_slot_mask, F5OVL_OFF_(CaptionCtx, slot_mask) == 8);
F5OVL_CHK_(o_CaptionCtx_uC, F5OVL_OFF_(CaptionCtx, uC) == 12);
F5OVL_CHK_(o_CaptionCtx_anchors, F5OVL_OFF_(CaptionCtx, anchors) == 16);
F5OVL_CHK_(o_CaptionCtx_recs, F5OVL_OFF_(CaptionCtx, recs) == 20);
F5OVL_CHK_(o_CaptionCtx_layer_hdr, F5OVL_OFF_(CaptionCtx, layer_hdr) == 24);
F5OVL_CHK_(o_CaptionCtx_tile_pool, F5OVL_OFF_(CaptionCtx, tile_pool) == 28);
F5OVL_CHK_(o_CaptionCtx_slot_cap, F5OVL_OFF_(CaptionCtx, slot_cap) == 32);
F5OVL_CHK_(o_CaptionCtx_desc_bank_entry_ptr_byte, F5OVL_OFF_(CaptionCtx, desc_bank_entry_ptr_byte) == 34);
F5OVL_CHK_(o_CaptionCtx_font_obj_or_cap_entry_ptr, F5OVL_OFF_(CaptionCtx, font_obj_or_cap_entry_ptr) == 36);
F5OVL_CHK_(o_CaptionCtx_tile_base, F5OVL_OFF_(CaptionCtx, tile_base) == 44);
F5OVL_CHK_(sz_TexDesc, sizeof(TexDesc) == 64);
F5OVL_CHK_(o_TexDesc_pixels, F5OVL_OFF_(TexDesc, pixels) == 0);
F5OVL_CHK_(o_TexDesc_palette, F5OVL_OFF_(TexDesc, palette) == 32);
F5OVL_CHK_(o_TexDesc_name_ptr, F5OVL_OFF_(TexDesc, name_ptr) == 36);
F5OVL_CHK_(o_TexDesc_tile_w, F5OVL_OFF_(TexDesc, tile_w) == 40);
F5OVL_CHK_(o_TexDesc_tile_h, F5OVL_OFF_(TexDesc, tile_h) == 42);
F5OVL_CHK_(o_TexDesc_mips, F5OVL_OFF_(TexDesc, mips) == 44);
F5OVL_CHK_(o_TexDesc_flags, F5OVL_OFF_(TexDesc, flags) == 48);
F5OVL_CHK_(o_TexDesc_color, F5OVL_OFF_(TexDesc, color) == 52);
F5OVL_CHK_(sz_InstRec, sizeof(InstRec) == 40);
F5OVL_CHK_(o_InstRec_flags, F5OVL_OFF_(InstRec, flags) == 0);
F5OVL_CHK_(o_InstRec_w, F5OVL_OFF_(InstRec, w) == 4);
F5OVL_CHK_(o_InstRec_h, F5OVL_OFF_(InstRec, h) == 5);
F5OVL_CHK_(o_InstRec_pal_id, F5OVL_OFF_(InstRec, pal_id) == 6);
F5OVL_CHK_(o_InstRec_tex_off, F5OVL_OFF_(InstRec, tex_off) == 8);
F5OVL_CHK_(o_InstRec_f_10, F5OVL_OFF_(InstRec, f_10) == 16);
F5OVL_CHK_(o_InstRec_mip, F5OVL_OFF_(InstRec, mip) == 17);
F5OVL_CHK_(o_InstRec_refcnt, F5OVL_OFF_(InstRec, refcnt) == 21);
F5OVL_CHK_(o_InstRec_inst_word, F5OVL_OFF_(InstRec, inst_word) == 22);
F5OVL_CHK_(o_InstRec_n_mips, F5OVL_OFF_(InstRec, n_mips) == 29);
F5OVL_CHK_(o_InstRec_anim_idx, F5OVL_OFF_(InstRec, anim_idx) == 30);
F5OVL_CHK_(o_InstRec_spec, F5OVL_OFF_(InstRec, spec) == 31);
F5OVL_CHK_(o_InstRec_anim_frame, F5OVL_OFF_(InstRec, anim_frame) == 33);
F5OVL_CHK_(o_InstRec_row_id, F5OVL_OFF_(InstRec, row_id) == 34);
F5OVL_CHK_(o_InstRec_dl_ptr, F5OVL_OFF_(InstRec, dl_ptr) == 36);
F5OVL_CHK_(sz_TexMatSlot, sizeof(TexMatSlot) == 4);
F5OVL_CHK_(o_TexMatSlot_f0, F5OVL_OFF_(TexMatSlot, f0) == 0);
F5OVL_CHK_(o_TexMatSlot_inst_idx, F5OVL_OFF_(TexMatSlot, inst_idx) == 2);
F5OVL_CHK_(sz_TimerRecord, sizeof(TimerRecord) == 28);
F5OVL_CHK_(o_TimerRecord_period, F5OVL_OFF_(TimerRecord, period) == 0);
F5OVL_CHK_(o_TimerRecord_last_t, F5OVL_OFF_(TimerRecord, last_t) == 4);
F5OVL_CHK_(o_TimerRecord_c_memcpy_u8, F5OVL_OFF_(TimerRecord, c_memcpy_u8) == 8);
F5OVL_CHK_(o_TimerRecord_next, F5OVL_OFF_(TimerRecord, next) == 24);
F5OVL_CHK_(sz_TimerTblEntry, sizeof(TimerTblEntry) == 20);
F5OVL_CHK_(o_TimerTblEntry_period, F5OVL_OFF_(TimerTblEntry, period) == 0);
F5OVL_CHK_(o_TimerTblEntry_last_t, F5OVL_OFF_(TimerTblEntry, last_t) == 4);
F5OVL_CHK_(o_TimerTblEntry_cb, F5OVL_OFF_(TimerTblEntry, cb) == 8);
F5OVL_CHK_(o_TimerTblEntry_enabled, F5OVL_OFF_(TimerTblEntry, enabled) == 12);
F5OVL_CHK_(o_TimerTblEntry_gate_slot_index_sword32, F5OVL_OFF_(TimerTblEntry, gate_slot_index_sword32) == 16);
F5OVL_CHK_(sz_HmtEntry, sizeof(HmtEntry) == 56);
F5OVL_CHK_(o_HmtEntry_ptrs, F5OVL_OFF_(HmtEntry, ptrs) == 0);
F5OVL_CHK_(o_HmtEntry_hmt_tbl_fld, F5OVL_OFF_(HmtEntry, palette) == 32);
F5OVL_CHK_(o_HmtEntry_name_ptr, F5OVL_OFF_(HmtEntry, name_ptr) == 36);
F5OVL_CHK_(sz_TexRef, sizeof(TexRef) == 20);
F5OVL_CHK_(o_TexRef_flags, F5OVL_OFF_(TexRef, flags) == 0);
F5OVL_CHK_(o_TexRef_hmt_idx, F5OVL_OFF_(TexRef, hmt_idx) == 2);
F5OVL_CHK_(sz_HobModel, sizeof(HobModel) == 116);
F5OVL_CHK_(o_HobModel_name, F5OVL_OFF_(HobModel, name) == 0);
F5OVL_CHK_(o_HobModel_u8_ptr, F5OVL_OFF_(HobModel, root_node) == 16);
F5OVL_CHK_(o_HobModel_u8_ptr_f14, F5OVL_OFF_(HobModel, u8_ptr_f14) == 20);
F5OVL_CHK_(o_HobModel_u8_ptr_f18, F5OVL_OFF_(HobModel, u8_ptr_f18) == 24);
F5OVL_CHK_(o_HobModel_u8_ptr_f28, F5OVL_OFF_(HobModel, u8_ptr_f28) == 40);
F5OVL_CHK_(o_HobModel_u8_ptr_f2_c, F5OVL_OFF_(HobModel, reloc_chain) == 44);
F5OVL_CHK_(o_HobModel_u8_ptr_f30, F5OVL_OFF_(HobModel, u8_ptr_f30) == 48);
F5OVL_CHK_(o_HobModel_flags_u16, F5OVL_OFF_(HobModel, flags_u16) == 56);
F5OVL_CHK_(o_HobModel_objs_word, F5OVL_OFF_(HobModel, is_loaded) == 58);
F5OVL_CHK_(o_HobModel_u8_ptr_f_58, F5OVL_OFF_(HobModel, u8_ptr_f_58) == 88);
F5OVL_CHK_(sz_GlyphDesc, sizeof(GlyphDesc) == 8);
F5OVL_CHK_(o_GlyphDesc_offset, F5OVL_OFF_(GlyphDesc, offset) == 0);
F5OVL_CHK_(o_GlyphDesc_width, F5OVL_OFF_(GlyphDesc, width) == 2);
F5OVL_CHK_(o_GlyphDesc_height, F5OVL_OFF_(GlyphDesc, height) == 3);
F5OVL_CHK_(o_GlyphDesc_advance, F5OVL_OFF_(GlyphDesc, advance) == 4);
F5OVL_CHK_(o_GlyphDesc_tex_delta, F5OVL_OFF_(GlyphDesc, tex_delta) == 6);
F5OVL_CHK_(sz_FontObj, sizeof(FontObj) == 48);
F5OVL_CHK_(o_FontObj_flags, F5OVL_OFF_(FontObj, flags) == 32);
F5OVL_CHK_(o_FontObj_glyphs, F5OVL_OFF_(FontObj, glyphs) == 36);
F5OVL_CHK_(o_FontObj_tex_bytes, F5OVL_OFF_(FontObj, tex_bytes) == 40);
F5OVL_CHK_(o_FontObj_base_tex, F5OVL_OFF_(FontObj, base_tex) == 44);
F5OVL_CHK_(sz_JpegOpenCfg, sizeof(JpegOpenCfg) == 64);
F5OVL_CHK_(o_JpegOpenCfg_w, F5OVL_OFF_(JpegOpenCfg, w) == 0);
F5OVL_CHK_(o_JpegOpenCfg_h, F5OVL_OFF_(JpegOpenCfg, h) == 1);
F5OVL_CHK_(o_JpegOpenCfg_mode, F5OVL_OFF_(JpegOpenCfg, mode) == 2);
F5OVL_CHK_(o_JpegOpenCfg_record_formatter_byte_f_3, F5OVL_OFF_(JpegOpenCfg, record_formatter_byte_f_3) == 3);
F5OVL_CHK_(o_JpegOpenCfg_tex_desc_relay_ctx_byte, F5OVL_OFF_(JpegOpenCfg, dim_w) == 4);
F5OVL_CHK_(o_JpegOpenCfg_dim_h_byte, F5OVL_OFF_(JpegOpenCfg, dim_h_byte) == 5);
F5OVL_CHK_(o_JpegOpenCfg_record_formatter_byte_f_6, F5OVL_OFF_(JpegOpenCfg, record_formatter_byte_f_6) == 6);
F5OVL_CHK_(sz_CanvasCtx, sizeof(CanvasCtx) == 192);
F5OVL_CHK_(o_CanvasCtx_head, F5OVL_OFF_(CanvasCtx, head) == 0);
F5OVL_CHK_(o_CanvasCtx_canvas_sword32, F5OVL_OFF_(CanvasCtx, light_list) == 4);
F5OVL_CHK_(o_CanvasCtx_layer_head, F5OVL_OFF_(CanvasCtx, layer_head) == 8);
F5OVL_CHK_(o_CanvasCtx_layer_rec_ptr, F5OVL_OFF_(CanvasCtx, layer_rec_ptr) == 12);
F5OVL_CHK_(o_CanvasCtx_width, F5OVL_OFF_(CanvasCtx, width) == 16);
F5OVL_CHK_(o_CanvasCtx_height, F5OVL_OFF_(CanvasCtx, height) == 18);
F5OVL_CHK_(o_CanvasCtx_half_width, F5OVL_OFF_(CanvasCtx, half_width) == 20);
F5OVL_CHK_(o_CanvasCtx_half_height, F5OVL_OFF_(CanvasCtx, half_height) == 22);
F5OVL_CHK_(o_CanvasCtx_fov, F5OVL_OFF_(CanvasCtx, fov) == 24);
F5OVL_CHK_(o_CanvasCtx_near_z, F5OVL_OFF_(CanvasCtx, near_z) == 28);
F5OVL_CHK_(o_CanvasCtx_far_z, F5OVL_OFF_(CanvasCtx, far_z) == 32);
F5OVL_CHK_(o_CanvasCtx_mtx, F5OVL_OFF_(CanvasCtx, mtx) == 36);
F5OVL_CHK_(sz_WorldCtx, sizeof(WorldCtx) == 232);
F5OVL_CHK_(o_WorldCtx_fx_vec3s, F5OVL_OFF_(WorldCtx, fx_vec3s) == 0);
F5OVL_CHK_(o_WorldCtx_buf1, F5OVL_OFF_(WorldCtx, buf1) == 4);
F5OVL_CHK_(o_WorldCtx_head_base, F5OVL_OFF_(WorldCtx, head_base) == 8);
F5OVL_CHK_(o_WorldCtx_cells, F5OVL_OFF_(WorldCtx, cells) == 12);
F5OVL_CHK_(o_WorldCtx_world_ptr_word32, F5OVL_OFF_(WorldCtx, puppet_tracks) == 16);
F5OVL_CHK_(o_WorldCtx_things, F5OVL_OFF_(WorldCtx, things) == 20);
F5OVL_CHK_(o_WorldCtx_cog_nodes, F5OVL_OFF_(WorldCtx, cog_nodes) == 24);
F5OVL_CHK_(o_WorldCtx_cog_offsets, F5OVL_OFF_(WorldCtx, cog_offsets) == 28);
F5OVL_CHK_(o_WorldCtx_cog_links, F5OVL_OFF_(WorldCtx, cog_links) == 32);
F5OVL_CHK_(o_WorldCtx_subd30_recs, F5OVL_OFF_(WorldCtx, subd30_recs) == 36);
F5OVL_CHK_(o_WorldCtx_flags_s32, F5OVL_OFF_(WorldCtx, flags_s32) == 40);
F5OVL_CHK_(o_WorldCtx_rec1c_base, F5OVL_OFF_(WorldCtx, rec1c_base) == 44);
F5OVL_CHK_(o_WorldCtx_sub23_recs, F5OVL_OFF_(WorldCtx, sub23_recs) == 48);
F5OVL_CHK_(o_WorldCtx_f_0x34, F5OVL_OFF_(WorldCtx, ptry_entries) == 52);
F5OVL_CHK_(o_WorldCtx_f_0x38, F5OVL_OFF_(WorldCtx, psub_table) == 56);
F5OVL_CHK_(o_WorldCtx_path_recs, F5OVL_OFF_(WorldCtx, path_recs) == 60);
F5OVL_CHK_(o_WorldCtx_count_u16, F5OVL_OFF_(WorldCtx, count_u16) == 64);
F5OVL_CHK_(o_WorldCtx_cell_count, F5OVL_OFF_(WorldCtx, cell_count) == 66);
F5OVL_CHK_(o_WorldCtx_f_0x44, F5OVL_OFF_(WorldCtx, wrld_count_10) == 68);
F5OVL_CHK_(o_WorldCtx_f_0x46, F5OVL_OFF_(WorldCtx, wrld_count_12) == 70);
F5OVL_CHK_(o_WorldCtx_mesh_idx_count, F5OVL_OFF_(WorldCtx, mesh_idx_count) == 72);
F5OVL_CHK_(o_WorldCtx_f_0x4a, F5OVL_OFF_(WorldCtx, wrld_count_1a) == 74);
F5OVL_CHK_(o_WorldCtx_thing_count, F5OVL_OFF_(WorldCtx, thing_count) == 76);
F5OVL_CHK_(o_WorldCtx_f_0x4e, F5OVL_OFF_(WorldCtx, wrld_count_20) == 78);
F5OVL_CHK_(o_WorldCtx_f_0x50, F5OVL_OFF_(WorldCtx, wrld_count_22) == 80);
F5OVL_CHK_(o_WorldCtx_thing_scan_start, F5OVL_OFF_(WorldCtx, thing_scan_start) == 82);
F5OVL_CHK_(o_WorldCtx_f_0x54, F5OVL_OFF_(WorldCtx, wrld_count_38) == 84);
F5OVL_CHK_(o_WorldCtx_cog_count, F5OVL_OFF_(WorldCtx, cog_count) == 86);
F5OVL_CHK_(o_WorldCtx_subd30_count, F5OVL_OFF_(WorldCtx, subd30_count) == 88);
F5OVL_CHK_(o_WorldCtx_f_0x5a, F5OVL_OFF_(WorldCtx, aimf_count) == 90);
F5OVL_CHK_(o_WorldCtx_sub23_count, F5OVL_OFF_(WorldCtx, sub23_count) == 92);
F5OVL_CHK_(sz_Sub23, sizeof(SithHeadAttachEntry) == 35);
F5OVL_CHK_(o_Sub23_head_pyr_byte_f19, F5OVL_OFF_(SithHeadAttachEntry, head_pyr_byte_f19) == 25);
F5OVL_CHK_(o_Sub23_head_pyr_byte_f1_a, F5OVL_OFF_(SithHeadAttachEntry, head_pyr_byte_f1_a) == 26);
F5OVL_CHK_(o_Sub23_head_pyr_byte_f1_d, F5OVL_OFF_(SithHeadAttachEntry, head_pyr_byte_f1_d) == 29);
F5OVL_CHK_(o_Sub23_head_pyr_byte_f1_e, F5OVL_OFF_(SithHeadAttachEntry, head_pyr_byte_f1_e) == 30);
F5OVL_CHK_(o_Sub23_lookup_key_u8, F5OVL_OFF_(SithHeadAttachEntry, lookup_key_u8) == 34);
F5OVL_CHK_(o_WorldCtx_sub11c_count, F5OVL_OFF_(WorldCtx, sub11c_count) == 94);
F5OVL_CHK_(o_WorldCtx_f_0x60, F5OVL_OFF_(WorldCtx, wrld_count_2e) == 96);
F5OVL_CHK_(o_WorldCtx_f_0x62, F5OVL_OFF_(WorldCtx, sprite_count) == 98);
F5OVL_CHK_(o_WorldCtx_thing_high, F5OVL_OFF_(WorldCtx, thing_high) == 100);
F5OVL_CHK_(o_WorldCtx_mesh_mgr, F5OVL_OFF_(WorldCtx, mesh_mgr) == 104);
F5OVL_CHK_(o_WorldCtx_paged_cache, F5OVL_OFF_(WorldCtx, paged_cache) == 108);
F5OVL_CHK_(o_WorldCtx_f_0x70, F5OVL_OFF_(WorldCtx, kmap_indices) == 112);
F5OVL_CHK_(o_WorldCtx_sub74_ctx, F5OVL_OFF_(WorldCtx, sub74_ctx) == 116);
F5OVL_CHK_(o_WorldCtx_sub78, F5OVL_OFF_(WorldCtx, sub78) == 120);
F5OVL_CHK_(o_WorldCtx_queue_ctx, F5OVL_OFF_(WorldCtx, queue_ctx) == 124);
F5OVL_CHK_(o_WorldCtx_glow_sub, F5OVL_OFF_(WorldCtx, glow_sub) == 128);
F5OVL_CHK_(o_WorldCtx_sized_ctx, F5OVL_OFF_(WorldCtx, sized_ctx) == 132);
F5OVL_CHK_(o_WorldCtx_sub11c_recs, F5OVL_OFF_(WorldCtx, sub11c_recs) == 136);
F5OVL_CHK_(o_WorldCtx_tex_rec_sub, F5OVL_OFF_(WorldCtx, tex_rec_sub) == 140);
F5OVL_CHK_(o_WorldCtx_f_0x90, F5OVL_OFF_(WorldCtx, sound_entries) == 144);
F5OVL_CHK_(o_WorldCtx_tile_ctx, F5OVL_OFF_(WorldCtx, tile_ctx) == 148);
F5OVL_CHK_(o_WorldCtx_mesh_ctx, F5OVL_OFF_(WorldCtx, mesh_ctx) == 152);
F5OVL_CHK_(o_WorldCtx_ovl77_mgr, F5OVL_OFF_(WorldCtx, ovl77_mgr) == 156);
F5OVL_CHK_(o_WorldCtx_cache_mgr, F5OVL_OFF_(WorldCtx, cache_mgr) == 160);
F5OVL_CHK_(o_WorldCtx_sprite_tex, F5OVL_OFF_(WorldCtx, sprite_tex) == 164);
F5OVL_CHK_(o_WorldCtx_cog_remap, F5OVL_OFF_(WorldCtx, cog_remap) == 168);
F5OVL_CHK_(o_WorldCtx_byte_value_to_store_at_c2_word32, F5OVL_OFF_(WorldCtx, screen_tint_state) == 172);
F5OVL_CHK_(o_WorldCtx_slot_table, F5OVL_OFF_(WorldCtx, slot_table) == 176);
F5OVL_CHK_(o_WorldCtx_color_ramp, F5OVL_OFF_(WorldCtx, color_ramp) == 180);
F5OVL_CHK_(o_WorldCtx_gate_table, F5OVL_OFF_(WorldCtx, gate_table) == 184);
F5OVL_CHK_(o_WorldCtx_vthg_table, F5OVL_OFF_(WorldCtx, vthg_table) == 188);
F5OVL_CHK_(o_WorldCtx_group_rec_base, F5OVL_OFF_(WorldCtx, group_rec_base) == 192);
F5OVL_CHK_(o_WorldCtx_ring_build_u32, F5OVL_OFF_(WorldCtx, ring_build_u32) == 196);
F5OVL_CHK_(o_WorldCtx_lock_update_u32, F5OVL_OFF_(WorldCtx, lock_update_u32) == 200);
F5OVL_CHK_(o_WorldCtx_muzzle_obj, F5OVL_OFF_(WorldCtx, muzzle_obj) == 204);
F5OVL_CHK_(o_WorldCtx_particle_pool, F5OVL_OFF_(WorldCtx, particle_pool) == 208);
F5OVL_CHK_(o_WorldCtx_tint_store_u32, F5OVL_OFF_(WorldCtx, tint_store_u32) == 212);
F5OVL_CHK_(o_WorldCtx_table16_recs, F5OVL_OFF_(WorldCtx, table16_recs) == 216);
F5OVL_CHK_(o_WorldCtx_slot_fld, F5OVL_OFF_(WorldCtx, slot_links) == 220);
F5OVL_CHK_(o_WorldCtx_age_sweep_u32, F5OVL_OFF_(WorldCtx, age_sweep_u32) == 224);
F5OVL_CHK_(o_WorldCtx_f_0xe4, F5OVL_OFF_(WorldCtx, stream_ctx) == 228);
F5OVL_CHK_(sz_HudMsgSlot, sizeof(HudMsgSlot) == 4);
F5OVL_CHK_(o_HudMsgSlot_dl_id, F5OVL_OFF_(HudMsgSlot, dl_id) == 0);
F5OVL_CHK_(o_HudMsgSlot_slot_id, F5OVL_OFF_(HudMsgSlot, slot_id) == 2);
F5OVL_CHK_(sz_HudCtx, sizeof(HudCtx) == 2780);
F5OVL_CHK_(o_HudCtx_inst, F5OVL_OFF_(HudCtx, inst) == 416);
F5OVL_CHK_(o_HudCtx_timer, F5OVL_OFF_(HudCtx, timer) == 420);
F5OVL_CHK_(o_HudCtx_item_id, F5OVL_OFF_(HudCtx, item_id) == 424);
F5OVL_CHK_(o_HudCtx_played_sfx, F5OVL_OFF_(HudCtx, played_sfx) == 428);
F5OVL_CHK_(o_HudCtx_done, F5OVL_OFF_(HudCtx, done) == 429);
F5OVL_CHK_(o_HudCtx_banner, F5OVL_OFF_(HudCtx, banner) == 552);
F5OVL_CHK_(o_HudCtx_ban_r, F5OVL_OFF_(HudCtx, ban_r) == 592);
F5OVL_CHK_(o_HudCtx_ban_g, F5OVL_OFF_(HudCtx, ban_g) == 593);
F5OVL_CHK_(o_HudCtx_ban_b, F5OVL_OFF_(HudCtx, ban_b) == 594);
F5OVL_CHK_(o_HudCtx_open_t, F5OVL_OFF_(HudCtx, open_t) == 616);
F5OVL_CHK_(o_HudCtx_msg_slots, F5OVL_OFF_(HudCtx, msg_slots) == 860);
F5OVL_CHK_(o_HudCtx_alpha_scale_flt, F5OVL_OFF_(HudCtx, alpha_scale_flt) == 876);
F5OVL_CHK_(o_HudCtx_arr4E8, F5OVL_OFF_(HudCtx, arr4E8) == 1256);
F5OVL_CHK_(o_HudCtx_hud_msgcode_string_array_idx, F5OVL_OFF_(HudCtx, hud_msgcode_string_array_idx) == 2056);
F5OVL_CHK_(o_HudCtx_arr81c, F5OVL_OFF_(HudCtx, arr81c) == 2076);
F5OVL_CHK_(o_HudCtx_health_scale_flt, F5OVL_OFF_(HudCtx, health_scale_flt) == 2092);
F5OVL_CHK_(o_HudCtx_layout_ctx, F5OVL_OFF_(HudCtx, layout_ctx) == 2104);
F5OVL_CHK_(o_HudCtx_mode_idx, F5OVL_OFF_(HudCtx, mode_idx) == 2116);
F5OVL_CHK_(o_HudCtx_cur_row, F5OVL_OFF_(HudCtx, cur_row) == 2117);
F5OVL_CHK_(o_HudCtx_row_count, F5OVL_OFF_(HudCtx, row_count) == 2118);
F5OVL_CHK_(o_HudCtx_state, F5OVL_OFF_(HudCtx, state) == 2119);
F5OVL_CHK_(o_HudCtx_pending_row, F5OVL_OFF_(HudCtx, pending_row) == 2120);
F5OVL_CHK_(o_HudCtx_next_mode, F5OVL_OFF_(HudCtx, next_mode) == 2121);
F5OVL_CHK_(o_HudCtx_exit_action, F5OVL_OFF_(HudCtx, exit_action) == 2122);
F5OVL_CHK_(o_HudCtx_prev_mode, F5OVL_OFF_(HudCtx, prev_mode) == 2123);
F5OVL_CHK_(o_HudCtx_flag_84c, F5OVL_OFF_(HudCtx, flag_84c) == 2124);
F5OVL_CHK_(o_HudCtx_flag_84d, F5OVL_OFF_(HudCtx, flag_84d) == 2125);
F5OVL_CHK_(o_HudCtx_flag_84e, F5OVL_OFF_(HudCtx, flag_84e) == 2126);
F5OVL_CHK_(o_HudCtx_flag_84f, F5OVL_OFF_(HudCtx, flag_84f) == 2127);
F5OVL_CHK_(o_HudCtx_fade_t, F5OVL_OFF_(HudCtx, fade_t) == 2128);
F5OVL_CHK_(o_HudCtx_pulse_t, F5OVL_OFF_(HudCtx, pulse_t) == 2132);
F5OVL_CHK_(o_HudCtx_row_objs, F5OVL_OFF_(HudCtx, row_objs) == 2136);
F5OVL_CHK_(o_HudCtx_row_ids, F5OVL_OFF_(HudCtx, row_ids) == 2168);
F5OVL_CHK_(o_HudCtx_row_sub, F5OVL_OFF_(HudCtx, row_sub) == 2176);
F5OVL_CHK_(o_HudCtx_buf_a, F5OVL_OFF_(HudCtx, buf_a) == 2464);
F5OVL_CHK_(o_HudCtx_buf_b, F5OVL_OFF_(HudCtx, buf_b) == 2560);
F5OVL_CHK_(o_HudCtx_buf_c, F5OVL_OFF_(HudCtx, buf_c) == 2656);
F5OVL_CHK_(o_HudCtx_slider_t, F5OVL_OFF_(HudCtx, slider_t) == 2768);
F5OVL_CHK_(o_HudCtx_prev_vol_1, F5OVL_OFF_(HudCtx, prev_vol_1) == 2772);
F5OVL_CHK_(o_HudCtx_prev_vol_2, F5OVL_OFF_(HudCtx, prev_vol_2) == 2773);
F5OVL_CHK_(o_HudCtx_slider_idx, F5OVL_OFF_(HudCtx, slider_idx) == 2774);
F5OVL_CHK_(o_HudCtx_voice_handle, F5OVL_OFF_(HudCtx, voice_handle) == 2776);
F5OVL_CHK_(sz_ParticleSub, sizeof(ParticleSub) == 40);
F5OVL_CHK_(o_ParticleSub_particle_pool_word, F5OVL_OFF_(ParticleSub, particle_pool_word) == 4);
F5OVL_CHK_(o_ParticleSub_slot_sword, F5OVL_OFF_(ParticleSub, particle_count) == 6);
F5OVL_CHK_(o_ParticleSub_slot_spawn_flt_f08, F5OVL_OFF_(ParticleSub, slot_spawn_flt_f08) == 8);
F5OVL_CHK_(o_ParticleSub_slot_spawn_flt_f0_c, F5OVL_OFF_(ParticleSub, quad_h) == 12);
F5OVL_CHK_(o_ParticleSub_slot_spawn_byte_f10, F5OVL_OFF_(ParticleSub, slot_spawn_byte_f10) == 16);
F5OVL_CHK_(o_ParticleSub_rgb_tail_rec8_ptr_byte, F5OVL_OFF_(ParticleSub, color_g) == 17);
F5OVL_CHK_(o_ParticleSub_rgb_tail_rec8_ptr_byte_f12, F5OVL_OFF_(ParticleSub, rgb_tail_rec8_ptr_byte_f12) == 18);
F5OVL_CHK_(o_ParticleSub_eased_byte, F5OVL_OFF_(ParticleSub, eased_byte) == 19);
F5OVL_CHK_(o_ParticleSub_slot_spawn_word32_f14, F5OVL_OFF_(ParticleSub, slot_spawn_word32_f14) == 20);
F5OVL_CHK_(o_ParticleSub_slot_spawn_word32_f18, F5OVL_OFF_(ParticleSub, slot_spawn_word32_f18) == 24);
F5OVL_CHK_(o_ParticleSub_slot_spawn_word_f1_c, F5OVL_OFF_(ParticleSub, cols) == 28);
F5OVL_CHK_(o_ParticleSub_slot_spawn_word_f1_e, F5OVL_OFF_(ParticleSub, rows) == 30);
F5OVL_CHK_(o_ParticleSub_slot_spawn_flt_f20, F5OVL_OFF_(ParticleSub, slot_spawn_flt_f20) == 32);
F5OVL_CHK_(o_ParticleSub_slot_spawn_flt_f24, F5OVL_OFF_(ParticleSub, slot_spawn_flt_f24) == 36);
F5OVL_CHK_(sz_ParticleSlot, sizeof(ParticleSlot) == 268);
F5OVL_CHK_(o_ParticleSlot_flags, F5OVL_OFF_(ParticleSlot, flags) == 0);
F5OVL_CHK_(o_ParticleSlot_buf, F5OVL_OFF_(ParticleSlot, buf) == 104);
F5OVL_CHK_(o_ParticleSlot_sub88, F5OVL_OFF_(ParticleSlot, sub88) == 136);
F5OVL_CHK_(o_ParticleSlot_prog, F5OVL_OFF_(ParticleSlot, prog) == 232);
F5OVL_CHK_(o_ParticleSlot_fEC, F5OVL_OFF_(ParticleSlot, fEC) == 236);
F5OVL_CHK_(o_ParticleSlot_fF0, F5OVL_OFF_(ParticleSlot, fF0) == 240);
F5OVL_CHK_(o_ParticleSlot_pos, F5OVL_OFF_(ParticleSlot, pos) == 244);
F5OVL_CHK_(o_ParticleSlot_vel, F5OVL_OFF_(ParticleSlot, vel) == 256);
F5OVL_CHK_(sz_CameraCtrlSlot, sizeof(CameraCtrlSlot) == 2096);
F5OVL_CHK_(o_CameraCtrlSlot_flags, F5OVL_OFF_(CameraCtrlSlot, flags) == 0);
F5OVL_CHK_(o_CameraCtrlSlot_f_10, F5OVL_OFF_(CameraCtrlSlot, f_10) == 16);
F5OVL_CHK_(o_CameraCtrlSlot_f_18, F5OVL_OFF_(CameraCtrlSlot, f_18) == 24);
F5OVL_CHK_(o_CameraCtrlSlot_f_64, F5OVL_OFF_(CameraCtrlSlot, f_64) == 100);
F5OVL_CHK_(o_CameraCtrlSlot_f_7c, F5OVL_OFF_(CameraCtrlSlot, f_7c) == 124);
F5OVL_CHK_(o_CameraCtrlSlot_f_84, F5OVL_OFF_(CameraCtrlSlot, f_84) == 132);
F5OVL_CHK_(o_CameraCtrlSlot_f_94, F5OVL_OFF_(CameraCtrlSlot, f_94) == 148);
F5OVL_CHK_(o_CameraCtrlSlot_f_a0, F5OVL_OFF_(CameraCtrlSlot, f_a0) == 160);
F5OVL_CHK_(o_CameraCtrlSlot_f_c0, F5OVL_OFF_(CameraCtrlSlot, f_c0) == 192);
F5OVL_CHK_(o_CameraCtrlSlot_f_c4, F5OVL_OFF_(CameraCtrlSlot, f_c4) == 196);
F5OVL_CHK_(o_CameraCtrlSlot_f_c8, F5OVL_OFF_(CameraCtrlSlot, f_c8) == 200);
F5OVL_CHK_(o_CameraCtrlSlot_f_fc, F5OVL_OFF_(CameraCtrlSlot, f_fc) == 252);
F5OVL_CHK_(o_CameraCtrlSlot_f_108, F5OVL_OFF_(CameraCtrlSlot, f_108) == 264);
F5OVL_CHK_(o_CameraCtrlSlot_f_110, F5OVL_OFF_(CameraCtrlSlot, f_110) == 272);
F5OVL_CHK_(o_CameraCtrlSlot_f_120, F5OVL_OFF_(CameraCtrlSlot, f_120) == 288);
F5OVL_CHK_(o_CameraCtrlSlot_f_12c, F5OVL_OFF_(CameraCtrlSlot, f_12c) == 300);
F5OVL_CHK_(o_CameraCtrlSlot_f_134, F5OVL_OFF_(CameraCtrlSlot, f_134) == 308);
F5OVL_CHK_(o_CameraCtrlSlot_f_144, F5OVL_OFF_(CameraCtrlSlot, f_144) == 324);
F5OVL_CHK_(o_CameraCtrlSlot_f_148, F5OVL_OFF_(CameraCtrlSlot, f_148) == 328);
F5OVL_CHK_(sz_AtlasCtx, sizeof(AtlasCtx) == 12580);
F5OVL_CHK_(o_AtlasCtx_free_mask, F5OVL_OFF_(AtlasCtx, free_mask) == 0);
F5OVL_CHK_(o_AtlasCtx_cell_words, F5OVL_OFF_(AtlasCtx, cell_words) == 48);
F5OVL_CHK_(o_AtlasCtx_slot_free, F5OVL_OFF_(AtlasCtx, slot_free) == 816);
F5OVL_CHK_(o_AtlasCtx_count_u16, F5OVL_OFF_(AtlasCtx, count_u16) == 818);
F5OVL_CHK_(o_AtlasCtx_page_total, F5OVL_OFF_(AtlasCtx, page_total) == 820);
F5OVL_CHK_(o_AtlasCtx_page_free, F5OVL_OFF_(AtlasCtx, page_free) == 822);
F5OVL_CHK_(o_AtlasCtx_extents, F5OVL_OFF_(AtlasCtx, extents) == 824);
F5OVL_CHK_(o_AtlasCtx_ext_cnt, F5OVL_OFF_(AtlasCtx, ext_cnt) == 1588);
F5OVL_CHK_(o_AtlasCtx_slot_to_mat, F5OVL_OFF_(AtlasCtx, slot_to_mat) == 1590);
F5OVL_CHK_(o_AtlasCtx_frame_tex, F5OVL_OFF_(AtlasCtx, frame_tex) == 2358);
F5OVL_CHK_(o_AtlasCtx_occ_mask, F5OVL_OFF_(AtlasCtx, occ_mask) == 3632);
F5OVL_CHK_(o_AtlasCtx_rel_cnt, F5OVL_OFF_(AtlasCtx, rel_cnt) == 3828);
F5OVL_CHK_(o_AtlasCtx_active_timers, F5OVL_OFF_(AtlasCtx, active_timers) == 3902);
F5OVL_CHK_(o_AtlasCtx_tex_atlas, F5OVL_OFF_(AtlasCtx, tex_atlas) == 3905);
F5OVL_CHK_(o_AtlasCtx_mat_slots, F5OVL_OFF_(AtlasCtx, mat_slots) == 3906);
F5OVL_CHK_(o_AtlasCtx_mutex, F5OVL_OFF_(AtlasCtx, mutex) == 7060);
F5OVL_CHK_(o_AtlasCtx_tex_base, F5OVL_OFF_(AtlasCtx, tex_base) == 7064);
F5OVL_CHK_(o_AtlasCtx_anim_count, F5OVL_OFF_(AtlasCtx, anim_count) == 7072);
F5OVL_CHK_(o_AtlasCtx_anim_inst, F5OVL_OFF_(AtlasCtx, anim_inst) == 7076);
F5OVL_CHK_(o_AtlasCtx_max_frames, F5OVL_OFF_(AtlasCtx, max_frames) == 7204);
F5OVL_CHK_(o_AtlasCtx_frame_tex_base, F5OVL_OFF_(AtlasCtx, frame_tex_base) == 7268);
F5OVL_CHK_(o_AtlasCtx_anim_bits, F5OVL_OFF_(AtlasCtx, anim_bits) == 7396);
F5OVL_CHK_(o_AtlasCtx_anim_t, F5OVL_OFF_(AtlasCtx, anim_t) == 7412);
F5OVL_CHK_(o_AtlasCtx_anim_speed, F5OVL_OFF_(AtlasCtx, anim_speed) == 7668);
F5OVL_CHK_(o_AtlasCtx_cur_frame, F5OVL_OFF_(AtlasCtx, cur_frame) == 7924);
F5OVL_CHK_(o_AtlasCtx_anim_task, F5OVL_OFF_(AtlasCtx, anim_task) == 7988);
F5OVL_CHK_(o_AtlasCtx_ctx_backup, F5OVL_OFF_(AtlasCtx, ctx_backup) == 8368);
F5OVL_CHK_(sz_ModeTableEntry, sizeof(ModeTableEntry) == 28);
F5OVL_CHK_(o_ModeTableEntry_w, F5OVL_OFF_(ModeTableEntry, w) == 0);
F5OVL_CHK_(o_ModeTableEntry_h, F5OVL_OFF_(ModeTableEntry, h) == 2);
F5OVL_CHK_(o_ModeTableEntry_math_sin_u8, F5OVL_OFF_(ModeTableEntry, math_sin_u8) == 4);
F5OVL_CHK_(o_ModeTableEntry_f_5, F5OVL_OFF_(ModeTableEntry, f_5) == 5);
F5OVL_CHK_(o_ModeTableEntry_f_6, F5OVL_OFF_(ModeTableEntry, f_6) == 6);
F5OVL_CHK_(o_ModeTableEntry_f_7, F5OVL_OFF_(ModeTableEntry, f_7) == 7);
F5OVL_CHK_(o_ModeTableEntry_mode_desc_tbl_pp_byte, F5OVL_OFF_(ModeTableEntry, exp_pool_kb) == 8);
F5OVL_CHK_(o_ModeTableEntry_f_9, F5OVL_OFF_(ModeTableEntry, f_9) == 9);
F5OVL_CHK_(o_ModeTableEntry_mode_desc_tbl_pp_word_f_a, F5OVL_OFF_(ModeTableEntry, base_pool_kb) == 10);
F5OVL_CHK_(o_ModeTableEntry_mode_desc_tbl_pp_word_f_c, F5OVL_OFF_(ModeTableEntry, tex_atlas_kb) == 12);
F5OVL_CHK_(o_ModeTableEntry_count_u16, F5OVL_OFF_(ModeTableEntry, count_u16) == 14);
F5OVL_CHK_(o_ModeTableEntry_mode_desc_tbl_pp_word, F5OVL_OFF_(ModeTableEntry, dl_pool_kb) == 16);
F5OVL_CHK_(o_ModeTableEntry_cache_construct_u8, F5OVL_OFF_(ModeTableEntry, cache_construct_u8) == 18);
F5OVL_CHK_(o_ModeTableEntry_f_13, F5OVL_OFF_(ModeTableEntry, f_13) == 19);
F5OVL_CHK_(o_ModeTableEntry_sub68_fld, F5OVL_OFF_(ModeTableEntry, mode_flags) == 20);
F5OVL_CHK_(o_ModeTableEntry_rs3d_lo_sector_ptr, F5OVL_OFF_(ModeTableEntry, p_sector) == 24);
F5OVL_CHK_(sz_ModeGfxCfg, sizeof(ModeGfxCfg) == 72);
F5OVL_CHK_(o_ModeGfxCfg_mode_desc_tbl_pp_fld, F5OVL_OFF_(ModeGfxCfg, fill_rec_count2) == 6);
F5OVL_CHK_(o_ModeGfxCfg_w, F5OVL_OFF_(ModeGfxCfg, w) == 8);
F5OVL_CHK_(o_ModeGfxCfg_h, F5OVL_OFF_(ModeGfxCfg, h) == 10);
F5OVL_CHK_(o_ModeGfxCfg_dst_f0c_word_byte, F5OVL_OFF_(ModeGfxCfg, with_coldtbl) == 12);
F5OVL_CHK_(o_ModeGfxCfg_dst_f10_word_sword32, F5OVL_OFF_(ModeGfxCfg, snd_freq) == 16);
F5OVL_CHK_(o_ModeGfxCfg_dst_f14_word_byte, F5OVL_OFF_(ModeGfxCfg, snd_voices) == 20);
F5OVL_CHK_(o_ModeGfxCfg_dst_f15_word_byte, F5OVL_OFF_(ModeGfxCfg, snd_music_voices) == 21);
F5OVL_CHK_(o_ModeGfxCfg_dst_f16_word_byte, F5OVL_OFF_(ModeGfxCfg, snd_sfx_voices) == 22);
F5OVL_CHK_(o_ModeGfxCfg_dst_f18_word_word, F5OVL_OFF_(ModeGfxCfg, snd_studios) == 24);
F5OVL_CHK_(o_ModeGfxCfg_flags_s32, F5OVL_OFF_(ModeGfxCfg, flags_s32) == 28);
F5OVL_CHK_(o_ModeGfxCfg_mode_desc_tbl_pp_fld_f_28, F5OVL_OFF_(ModeGfxCfg, mode_desc_tbl_pp_fld_f_28) == 40);
F5OVL_CHK_(o_ModeGfxCfg_scaled_word_14_sword32, F5OVL_OFF_(ModeGfxCfg, fb_offset) == 44);
F5OVL_CHK_(o_ModeGfxCfg_mode_desc_tbl_pp_sword32, F5OVL_OFF_(ModeGfxCfg, pal_delta) == 48);
F5OVL_CHK_(o_ModeGfxCfg_canvas_init_sword_f_34, F5OVL_OFF_(ModeGfxCfg, canvas_init_sword_f_34) == 52);
F5OVL_CHK_(o_ModeGfxCfg_canvas_init_sword_f_36, F5OVL_OFF_(ModeGfxCfg, canvas_init_sword_f_36) == 54);
F5OVL_CHK_(o_ModeGfxCfg_flags_s16, F5OVL_OFF_(ModeGfxCfg, flags_s16) == 62);
F5OVL_CHK_(o_ModeGfxCfg_flags_s16_f_40, F5OVL_OFF_(ModeGfxCfg, flags_s16_f_40) == 64);
F5OVL_CHK_(o_ModeGfxCfg_flags_s32_f_44, F5OVL_OFF_(ModeGfxCfg, flags_s32_f_44) == 68);
F5OVL_CHK_(sz_ResHdr, sizeof(ResHdr) == 26);
F5OVL_CHK_(o_ResHdr_count_16, F5OVL_OFF_(ResHdr, count_16) == 22);
F5OVL_CHK_(o_ResHdr_val_18, F5OVL_OFF_(ResHdr, val_18) == 24);
F5OVL_CHK_(sz_WpCtx, sizeof(WpCtx) == 5096);
F5OVL_CHK_(o_WpCtx_wp08ca0_or_res_count_ptr, F5OVL_OFF_(WpCtx, wp08ca0_or_res_count_ptr) == 0);
F5OVL_CHK_(o_WpCtx_arr_20, F5OVL_OFF_(WpCtx, arr_20) == 32);
F5OVL_CHK_(o_WpCtx_entries, F5OVL_OFF_(WpCtx, entries) == 104);
F5OVL_CHK_(o_WpCtx_slots, F5OVL_OFF_(WpCtx, slots) == 116);
F5OVL_CHK_(o_WpCtx_mask_words, F5OVL_OFF_(WpCtx, mask_words) == 4724);
F5OVL_CHK_(o_WpCtx_mesg_queue_or_dyn_task_word, F5OVL_OFF_(WpCtx, dyn_task_ctx) == 4776);
F5OVL_CHK_(o_WpCtx_tint_base_r, F5OVL_OFF_(WpCtx, tint_base_r) == 4780);
F5OVL_CHK_(o_WpCtx_tint_base_g, F5OVL_OFF_(WpCtx, tint_base_g) == 4781);
F5OVL_CHK_(o_WpCtx_tint_base_b, F5OVL_OFF_(WpCtx, tint_base_b) == 4782);
F5OVL_CHK_(o_WpCtx_tint_scale, F5OVL_OFF_(WpCtx, tint_scale) == 4784);
F5OVL_CHK_(o_WpCtx_free_cnt, F5OVL_OFF_(WpCtx, free_cnt) == 4794);
#undef F5OVL_OFF_
#undef F5OVL_CHK_
#endif

/* rdPuppet_AddTrack (0x4102858c) */
typedef struct RdKeyframeHdr {
    u8 pad0[1];
    u8 mode_code_u8;
    u8 pad2[1];
    u8 fps;
} RdKeyframeHdr;

typedef struct RdPuppetTrack {
    u32 flags;
    u32 pad04;
    u8 fps;
    u8 high_pri;
    u8 low_pri;
    u8 mode_id;
    u32 track_state;
    u32 pad10;
    f32 cur_frame;
    f32 prev_frame;
    u8 flags_u8[0x40];
    u32 u16_array;
    u32 done_callback;
} RdPuppetTrack;

typedef struct RdPuppet {
    u32 flags_u32;
    RdPuppetTrack tracks[4];
} RdPuppet;

/* WorldF6C_2858c: DELETED (wave18_w4). Zero store users, zero repo-src users, zero embeds in any surviving type (word-boundary census vs current store at 8353c20; wave17_w1/2/3 landings re-verified). */

/* sithCamera_FindClearPathPoint (0x41048434): migrated to F5Vec3f/F5Vec3fPadded/SithLoCamCtrl (wave14_w6) */



/* ---- Wave 4 canonical overlay engine/UI/audio structs ---- */

/* AudioChanSlot (0x5c B, ZERO pad): audio channel table at sithSound_aChannelSlots[] */
typedef struct AudioChanSlot {
    /* 0x00 */ s32 handle;
    /* 0x04 */ s32 chan_id;
    /* 0x08 */ f32 vol_start;
    /* 0x0C */ f32 vol_target;
    /* 0x10 */ f32 vol_t0;
    /* 0x14 */ f32 vol_t1;
    /* 0x18 */ f32 pitch_start;
    /* 0x1C */ f32 pitch_target;
    /* 0x20 */ f32 pitch_t0;
    /* 0x24 */ f32 pitch_t1;
    /* 0x28 */ f32 vol;
    /* 0x2C */ f32 fade_vol;
    /* 0x30 */ f32 fade_dur;
    /* 0x34 */ f32 pitch;
#ifdef PC_PORT
    /* 0x38 */ union { s16 w; struct { u8 lo; u8 hi; } b; } pan_l;
    /* 0x3A */ union { s16 w; struct { u8 lo; u8 hi; } b; } pan_r;
#else
    /* 0x38 */ union { s16 w; struct { u8 hi; u8 lo; } b; } pan_l;
    /* 0x3A */ union { s16 w; struct { u8 hi; u8 lo; } b; } pan_r;
#endif
    /* 0x3C */ u32 actor;
    /* 0x40 */ F5Vec3f pos;
    /* 0x4C */ u16 sound_id;
    /* 0x4E */ u8 kind;
    /* 0x4F */ u8 flags;
    /* 0x50 */ u8 positional;
    /* 0x51 */ u8 fade_pending;
    /* 0x52 */ u8 block_post_u8;
    /* 0x53 */ u8 keyed_off;
    /* 0x54 */ f32 min_dist;
    /* 0x58 */ f32 max_dist;
} AudioChanSlot; /* sizeof == 0x5c */

/* WpInner (0x13c B): world-pack header block pointed to by *wp_ctx_ptr (WpCtx->hdr_0) */
typedef struct WpInner {
    /* 0x000 */ u8 pad_00[0x14];
    /* 0x014 */ u16 sector_count;
    /* 0x016 */ u8 pad_16[0x08];
    /* 0x01E */ u16 thing_count;
    /* 0x020 */ u8 pad_20[0x16];
    /* 0x036 */ u16 box_count;
    /* 0x038 */ u8 pad_38[0x14];
    /* 0x04C */ u16 cog_link_start;
    /* 0x04E */ u16 surface_cog_link_start;
    /* 0x050 */ u16 thing_cog_link_start;
    /* 0x052 */ u16 slot_cog_link_start;
    /* 0x054 */ u16 cog_link_count;
    /* 0x056 */ u16 surface_cog_link_count;
    /* 0x058 */ u16 thing_cog_link_count;
    /* 0x05A */ u16 slot_cog_link_count;
    /* 0x05C */ s16 count_s16[31];
    /* 0x09A */ s16 sndclass_remap[1];
    /* 0x09C */ u8 pad_9c[0x72];
    /* 0x10E */ u16 portal_count;
    /* 0x110 */ u8 pad_110[0x14];
    /* 0x124 */ u8 texmat_ids_idx[10];
    /* 0x12E */ u8 bounds_boxes[0x0C];
    /* 0x13A */ u8 pad_13a[0x02];
} WpInner; /* sizeof == 0x13c */

/* SithWpNode (0x24 B): waypoint node table at ai_frame60_table_zero_array[] */
typedef struct SithWpNode {
    /* 0x00 */ union { u8 hdr[8]; u32 flags_u32; u8 raw0[4]; } node_hdr_view;
    /* 0x08 */ u32 flags;
    /* 0x0C */ s32 rot_delta_x;
    /* 0x10 */ F5Vec3f pos;
    /* 0x1C */ s8 flags_s8;
    /* 0x1D */ s8 active;
    /* 0x1E */ u8 pad_1e[2];
    /* 0x20 */ u32 null_u32;
} SithWpNode; /* sizeof == 0x24 */

/* SithActiveAnimEntry (0x5c B): animation/entry table at sithAnimate_aAnims[] & sithAnimate */
typedef struct SithActiveAnimEntry {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 flags;
#ifdef PC_PORT
    /* 0x08 */ union { u32 sith_player_control_block_ptr; struct { u16 task_register_u16; u16 pad_8; } h; } control_ptr_view;
#else
    /* 0x08 */ union { u32 sith_player_control_block_ptr; struct { u16 pad_8; u16 task_register_u16; } h; } control_ptr_view;
#endif
    /* 0x0C */ u32 sub;
    /* 0x10 */ u32 thing;
    /* 0x14 */ s32 prev_surf;
    /* 0x18 */ F5Vec3f pos_x;
    /* 0x24 */ F5Vec3f dest_pos_vec;
    /* 0x30 */ f32 cur;
    /* 0x34 */ f32 start;
    /* 0x38 */ f32 end;
    /* 0x3C */ f32 time_left;
    /* 0x40 */ f32 anim_rate;
    /* 0x44 */ f32 cur_dist;
    /* 0x48 */ f32 lerp_t;
    /* 0x4C */ f32 lerp_rate;
    /* 0x50 */ f32 anim_start_val;
    /* 0x54 */ f32 anim_end_val;
    /* 0x58 */ u8 thing_byte;
    /* 0x59 */ u8 last_frame;
    /* 0x5A */ u16 key;
} SithActiveAnimEntry; /* sizeof == 0x5c */

/* SithCameraCtrlSlot (0x554 B): slot table at sithCamera_Startup_tbl[] */
typedef struct SithCameraCtrlSlot {
    /* 0x000 */ s32 camera_type;
    /* 0x004 */ s32 camera_flags;
    /* 0x008 */ f32 init_field_8;
    /* 0x00C */ f32 fov;
    /* 0x010 */ s32 primary_focus_thing;
    /* 0x014 */ s32 secondary_focus_thing;
    /* 0x018 */ u8 pad_18[0x04];
    /* 0x01C */ F5Vec3f p_camera_f5_vec3f;
    /* 0x028 */ F5Vec3f pos_offset;
    /* 0x034 */ f32 orient_mtx[12];
    /* 0x064 */ F5Vec3f init_pos_vec;
    /* 0x070 */ F5Vec3f look_offset;
    /* 0x07C */ s32 pos_interp_state;
    /* 0x080 */ s32 cur_target_id;
    /* 0x084 */ s32 focus_interp_state;
    /* 0x088 */ u8 pad_88[0x0C];
    /* 0x094 */ F5Vec3f camera_slot_base_ptr_f5_vec3f;
    /* 0x0A0 */ F5Vec3f lat_w_40078da_x;
    /* 0x0AC */ u8 pad_ac[0x0C];
    /* 0x0B8 */ u8 b_pos_interp;
    /* 0x0B9 */ u8 b_look_interp;
    /* 0x0BA */ u8 pad_ba[0x02];
    /* 0x0BC */ f32 slot_float_val;
    /* 0x0C0 */ u8 pad_c0[0x18];
    /* 0x0D8 */ s32 look_vec_x;
    /* 0x0DC */ u8 pad_dc[0x74];
    /* 0x150 */ F5Vec3f cam_tail_vec;
    /* 0x15C */ u8 pad_15c[0x3F8];
} SithCameraCtrlSlot; /* sizeof == 0x554 */

/* SlotDescRec (0x10 B): slot descriptor at slot_desc_res_ptr */
typedef struct SlotDescRec {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 min_val;
    /* 0x04 */ u16 max_val;
    /* 0x06 */ s16 mesh_idx;
    /* 0x08 */ s16 holster_mesh_idx;
    /* 0x0A */ u16 pad_0a;
    /* 0x0C */ u32 pCog;
} SlotDescRec; /* sizeof == 0x10 */

/* PanelSlotRec (0x34 B), PanelLightDef (0x50 B), PanelCtxRec (0x42c B): item panel UI */
typedef struct PanelSlotRec {
    /* 0x00 */ u32 msg_slot_id;
    /* 0x04 */ s32 entry_idx;
    /* 0x08 */ u8 id;
    /* 0x09 */ u8 pad_9[0x03];
    /* 0x0C */ u32 dl_inst;
    /* 0x10 */ f32 spin_t;
    /* 0x14 */ f32 delay_t;
    /* 0x18 */ f32 spin_angle;
    /* 0x1C */ f32 spin_vel;
    /* 0x20 */ u32 alt_dl_inst;
    /* 0x24 */ f32 phase;
    /* 0x28 */ u32 label;
    /* 0x2C */ s32 prev_val;
    /* 0x30 */ s32 cur_val;
} PanelSlotRec; /* sizeof == 0x34 */

typedef struct PanelLightDef {
    /* 0x00 */ u32 next;
    /* 0x04 */ s8 enabled;
    /* 0x05 */ u8 pad_5[0x0F];
    /* 0x14 */ f32 dir[3];
    /* 0x20 */ f32 col[3];
    /* 0x2C */ u8 pad_2c[0x24];
} PanelLightDef; /* sizeof == 0x50 */

typedef struct PanelCtxRec {
    /* 0x000 */ PanelSlotRec slots[13];
    /* 0x2A4 */ s32 count;
    /* 0x2A8 */ f32 angle;
    /* 0x2AC */ f32 vel;
    /* 0x2B0 */ f32 cursor_frac;
    /* 0x2B4 */ f32 prev_frac;
    /* 0x2B8 */ s32 cur_idx;
    /* 0x2BC */ s32 prev_idx;
    /* 0x2C0 */ s8 hold_l;
    /* 0x2C1 */ s8 hold_r;
    /* 0x2C2 */ u8 pad_2c2[0x02];
    /* 0x2C4 */ u32 points;
    /* 0x2C8 */ u32 max_points;
    /* 0x2CC */ u32 pts_layer;
    /* 0x2D0 */ u8 dirty;
    /* 0x2D1 */ u8 pad_2d1[0x03];
    /* 0x2D4 */ u32 row_layers[3];
    /* 0x2E0 */ s32 active_row;
    /* 0x2E4 */ f32 blink_t;
    /* 0x2E8 */ s32 font_b;
    /* 0x2EC */ PanelLightDef lights[4];
} PanelCtxRec; /* sizeof == 0x42c */

/* ---- Wave 5 canonical collision/raycast/mesh/render-node structs ---- */

/* Rs3dDrawSlot (0x34 B, ZERO pad): collision hit slot returned by sithCollision_PopStack() */
typedef struct Rs3dDrawSlot {
    /* 0x00 */ union { u8 kind; u32 flags_w; } hit_kind_view;
#if defined(__mips__) || defined(_MIPS_SZPTR)
    /* 0x04 */ union { u32 flags_u32; struct { u16 flags_u16; u16 surface_items_14_word; } h; } sector_id_view;
#else
    /* 0x04 */ union { u32 flags_u32; struct { u16 surface_items_14_word; u16 flags_u16; } h; } sector_id_view;
#endif
    /* 0x08 */ union { u32 actor; s32 actor_s; } hit_actor_view; /* actor: HANDLE of void *actor */
    /* 0x0C */ union { s32 id_0c; u32 id_0c_u; } hit_id_view;
    /* 0x10 */ union { u32 surf; s32 surf_s; } hit_surf_view; /* surf: HANDLE of void *surf */
    /* 0x14 */ f32 dist;
    /* 0x18 */ F5Vec3f hit_pos;
    /* 0x24 */ F5Vec3f normal;
    /* 0x30 */ union { u32 surf_flags; s32 surf_flags_s; } face_flags_view;
} Rs3dDrawSlot; /* sizeof == 0x34 */

/* WorldMeshMgr (0x14c8 B): mesh/instance manager at world_ptr->mesh_mgr (+0x68) */
typedef struct WorldMeshMgr {
    /* 0x000 */ u32 u16_ptr;      /* HANDLE of void* f_0 (Wave23-W6 pilot) */
    /* 0x004 */ u32 mq;       /* HANDLE of void* mq */
    /* 0x008 */ u32 indices;  /* HANDLE of u16* indices */
    /* 0x00C */ u32 base;     /* HANDLE of u8* base */
    /* 0x010 */ u32 pad_10;
    /* 0x014 */ u16 id_u16;
    /* 0x016 */ u16 list_idx;
    /* 0x018 */ s16 refcnt[0x1A0];
    /* 0x358 */ u32 inst_rec_or_group_rec_array[0x1A0];  /* HANDLEs of void* inst_rec_or_group_rec_array[] */
    /* 0x9D8 */ u32 list[0x100];  /* HANDLEs of void* list[] */
    /* 0xDD8 */ u16 list_count;
    /* 0xDDA */ u16 count;
    /* 0xDDC */ u32 bits_a[13];
    /* 0xE10 */ u32 bits_b[13];
    /* 0xE44 */ u32 queue[0x1A0]; /* HANDLEs of void *queue[] */
    /* 0x14C4 */ u8 busy;
    /* 0x14C5 */ u8 dirty_a;
    /* 0x14C6 */ u8 dirty_b;
    /* 0x14C7 */ u8 pad_14c7;
} WorldMeshMgr; /* sizeof == 0x14c8 */

/* RenderNode (0x44 B): scene/particle render node passed to node_pending_pair_clear() */
typedef struct RenderNode {
    /* 0x00 */ u32 next;
    /* 0x04 */ u32 inst_sub;
    /* 0x08 */ u32 dl_cmd;
    /* 0x0C */ s32 flags;
    /* 0x10 */ u32 draw_enable;
    /* 0x14 */ F5ColorRGBA color;
    /* 0x18 */ u32 sector_recs_end;
    /* 0x1C */ union { u32 f1C; struct { u8 b1C; u8 system_alloc_byte_unk1_d; u16 pad_1E; } b; } alloc_byte_view;
    /* 0x20 */ u32 owner;
    /* 0x24 */ u32 verts;
    /* 0x28 */ u8 pad_28[0x1C];
} RenderNode; /* sizeof == 0x44 */

/* WpRenderEntry (0x0c B): world-pack entry at wp_ctx_ptr->arr_20 */
typedef struct WpRenderEntry {
    /* 0x00 */ u32 b_trail_flag;
    /* 0x04 */ u16 buf_x;
    /* 0x06 */ u16 buf_y;
    /* 0x08 */ u16 tex_idx;
    /* 0x0A */ u16 pad_0a;
} WpRenderEntry; /* sizeof == 0x0c */

/* PanelItemDef (0x0c B): UI item preview scale + initial Euler rotation */
typedef struct PanelItemDef {
    /* 0x00 */ f32 scale;
    /* 0x04 */ u16 buf_x;
    /* 0x06 */ u16 buf_y;
    /* 0x08 */ u16 tex_idx;
    /* 0x0A */ u16 pad_0a;
} PanelItemDef; /* sizeof == 0x0c */

/* ---- Wave 6 canonical sub-structs (mesh88, world sub-tables, LRU ring, tex name) ---- */

/* SithThingMeshHeader (0x38 B): thing mesh/draw header at SithThing->field88U.field_88p */
typedef struct SithThingMeshHeader {
    /* 0x00 */ u8 flags_u8;
    /* 0x01 */ u8 pad_01;
    /* 0x02 */ u16 masked_id_or_flag_word;
    /* 0x04 */ u8 pad_04[2];
    /* 0x06 */ s16 insert_x_q8;
    /* 0x08 */ union { u8 flags_u8_f8_b; s16 f8_h; } vec_y_flags_view;
    /* 0x0A */ s16 insert_z_q8;
    /* 0x0C */ u8 pad_0c[4];
    /* 0x10 */ f32 v_x;
    /* 0x14 */ f32 v_y;
    /* 0x18 */ f32 v_z;
    /* 0x1C */ u8 pad_1c[2];
    /* 0x1E */ u16 actor_sub;
    /* 0x20 */ u8 pad_20[2];
    /* 0x22 */ u8 submesh_entries[0x16];
} SithThingMeshHeader; /* sizeof == 0x38 */

/* WorldMeshCtx (0x330 B): mesh context at world_ptr->mesh_ctx (+0x98) */
typedef struct WorldMeshCtx {
    /* 0x000 */ u8 pad_00[0x32C];
    /* 0x32C */ u32 face_indices_base;
} WorldMeshCtx; /* sizeof == 0x330 */

/* WorldCellEntry (0x40 B): world cell record at world_ptr->buf3 */
typedef struct WorldCellEntry {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u16 id_u16;
    /* 0x12 */ u8 pad_12[0x12];
    /* 0x24 */ s16 x;
    /* 0x26 */ s16 y;
    /* 0x28 */ s16 z;
    /* 0x2A */ u8 pad_2a[0x0C];
    /* 0x36 */ u16 packed;
    /* 0x38 */ u8 pad_38[0x08];
} WorldCellEntry; /* sizeof == 0x40 */

/* WorldAnimTable (0x2034 B): world anim table at world_ptr->sub78 (+0x78) */
typedef struct WorldAnimTable {
    /* 0x0000 */ u8 pad_00[0xF40];
    /* 0x0F40 */ u8 mode_code_u8;
    /* 0x0F41 */ u8 pad_f41[0xC53];
    /* 0x1B94 */ u32 mesg;
    /* 0x1B98 */ u8 pad_1b98[0x8C];
    /* 0x1C24 */ u8 limits[0xC0];
    /* 0x1CE4 */ u32 bits1CE4[2];
    /* 0x1CEC */ u32 bits1CEC[2];
    /* 0x1CF4 */ f32 anim_values[64];
    /* 0x1DF4 */ union { u32 ptrs[64]; f32 arr1DF4[64]; } task_ptrs_view;
    /* 0x1EF4 */ union { u8 vals[64]; s8 arr1EF4[64]; } task_vals_view;
    /* 0x1F34 */ u32 anim_tasks[64];
} WorldAnimTable; /* sizeof == 0x2034 */

/* LruRing (0x08 B): LRU ring header passed to ring_slot_stamp_set / ring_head_update */
typedef struct LruRing {
    /* 0x00 */ s16 count;
    /* 0x02 */ u16 capacity;
    /* 0x04 */ u32 items;
} LruRing; /* sizeof == 0x08 */

/* TexNameRecCanon (0x40 B): texture name record passed to tex_desc_relay */
typedef struct TexNameRecCanon {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 pad_02;
    /* 0x04 */ char name[0x3C];
} TexNameRecCanon; /* sizeof == 0x40 */

/* ---- Wave 7 canonical exact-clone engine/UI/Sith structs ---- */

/* GfxMatrixListNode (0x0c B): linked pointer pair (f0, f8) */
typedef struct GfxMatrixListNode {
    /* 0x00 */ u32 next;
    /* 0x04 */ u32 pad_04;
    /* 0x08 */ u32 matrix_buf_or_pal_item_ptr;
} GfxMatrixListNode; /* sizeof == 0x0c */

/* SithCogMsgNode (0x40 B): 64-byte cog/scene node record */
typedef struct SithCogMsgNode {
    /* 0x00 */ u32 pad_00;
    /* 0x04 */ u8 mode_code;
    /* 0x05 */ u8 active_state;
    /* 0x06 */ u16 msg_param_u16;
    /* 0x08 */ u8 pad_08[0x08];
    /* 0x10 */ u8 msg_queue_depth;
    /* 0x11 */ u8 msg_pending_flag;
    /* 0x12 */ u8 source_type;
    /* 0x13 */ u8 sender_type;
    /* 0x14 */ s16 source_id;
    /* 0x16 */ s16 sender_id;
    /* 0x18 */ u8 link_id;
    /* 0x19 */ u8 pad_19[1];
    /* 0x1A */ u16 cog_id;
    /* 0x1C */ u8 pad_1c[0x10];
    /* 0x2C */ s32 p0;
    /* 0x30 */ s32 p1;
    /* 0x34 */ s32 p2;
    /* 0x38 */ s32 p3;
    /* 0x3C */ s32 ret;
} SithCogMsgNode; /* sizeof == 0x40 */

/* MeshBatchPoolHdr (0x10 B): batch/pool header (ptr@8, count@0xc) */
typedef struct MeshBatchPoolHdr {
    /* 0x00 */ u8 pad_00[0x08];
    /* 0x08 */ u32 items;
    /* 0x0C */ s32 count;
} MeshBatchPoolHdr; /* sizeof == 0x10 */

/* PropInstHeader (0x0c B): prop instance header (ptr@0, id@8) */
typedef struct PropInstHeader {
    /* 0x00 */ u32 node84_or_entry84_array_ptr;
    /* 0x04 */ u32 pad_04;
    /* 0x08 */ s16 id;
    /* 0x0A */ u16 pad_0a;
    /* 0x0C */ u8 pad_0c[7];
    /* 0x13 */ u8 alpha;
} PropInstHeader; /* sizeof == 0x14 */

/* HobPivotInfo (0x50 B): HOB submesh pivot vector at +0x44 */
typedef struct HobPivotInfo {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ F5Vec3f pos;
} HobPivotInfo; /* sizeof == 0x50 */

/* RgbTailRecord (0x08 B): 8-byte record with trailing RGB bytes at +5..+7 */
typedef struct RgbTailRecord {
    /* 0x00 */ u8 pad_00[0x05];
    /* 0x05 */ u8 r;
    /* 0x06 */ u8 g;
    /* 0x07 */ u8 b;
} RgbTailRecord; /* sizeof == 0x08 */

/* ActorInputModeLatch (0x06 B): latch state at g_sithCog_pUiControlCog */
typedef struct ActorInputModeLatch {
    /* 0x00 */ u8 pad_00[0x04];
    /* 0x04 */ u8 mode_code_u8;
    /* 0x05 */ u8 cutscene_skip_latch;
} ActorInputModeLatch; /* sizeof == 0x06 */

/* ---- Wave 8 canonical exact-clone & subsystem structs ---- */

/* Rs3dGroupMeshEntry (0x84 B): RS3D group mesh entry (Rs3dLoEntry84_* x8) */
typedef struct Rs3dGroupMeshEntry {
    /* 0x00 */ u8 pad_00[0x08];
    /* 0x08 */ u32 node_list_ptr;
    /* 0x0C */ u32 node_head;
    /* 0x10 */ u8 pad_10[0x30];
    /* 0x40 */ u8 render_sub_buf[0x44];
} Rs3dGroupMeshEntry; /* sizeof == 0x84 */

/* WpAsyncTaskCtx (0x1574 B): world-pack sub-block with msgq at +0x156c */
typedef struct WpAsyncTaskCtx {
    /* 0x0000 */ u8 bits[0x120];
    /* 0x0120 */ u8 buf120[0x120];
    /* 0x0240 */ u8 buf240[0x120];
    /* 0x0360 */ u16 copy_len;
    /* 0x0362 */ u8 pad_362[0x120A];
    /* 0x156C */ u32 mesg;
    /* 0x1570 */ s32 rom_read_ctx;
} WpAsyncTaskCtx; /* sizeof == 0x1574 */

/* SlotGrid324A: DELETED (wave18_w4). Zero store users, zero repo-src users, zero embeds in any surviving type (word-boundary census vs current store at 8353c20; wave17_w1/2/3 landings re-verified). */

/* Ovl77Obj100 DELETED (wave16_w1): zero word-boundary refs in repo include/src/rebuild and zero store users (sithThing_BindMeshSwapEntries/sithThing_AddSwapEntry migrated to SithThing, wave15_w4); no parent embedded it. */

/* F5Vec4fPadded: promoted to f5_shared_types.h canon (wave15_w2; identical 0x40 layout, seen via shared include above) */

/* F5Vec3sPadded (0x40 B): 64-byte-strided 3-s16 keyframe slot */
typedef struct F5Vec3sPadded {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ u8 pad_06[0x3A];
} F5Vec3sPadded; /* sizeof == 0x40 */

/* FreeSpanTable (0x18 B): 24-byte free-table / raw2 context header */
typedef struct FreeSpanTable {
    /* 0x00 */ s16 count_s16;
    /* 0x02 */ u16 pad_02;
    /* 0x04 */ u32 u32_array;
    /* 0x08 */ u32 pad_08;
    /* 0x0C */ s32 count_s32;
    /* 0x10 */ s32 count_shift;
    /* 0x14 */ u32 mask;
} FreeSpanTable; /* sizeof == 0x18 */

/* wave14_w6: GridItem18 migrated to GridItem (level_grid_icons_update; caller passes GridState*) */

/* Sub48Rec: DELETED (wave18_w4). Zero store users, zero repo-src users, zero embeds in any surviving type (word-boundary census vs current store at 8353c20; wave17_w1/2/3 landings re-verified). */

/* ---- Wave 9 canonical TU-group subsystem structs ---- */

struct Rs3dLoHudEnduranceNode;
/* InGameHudCtx (0x4378 B): in-game HUD status/bars context (overlay/ui/hud_value_health_render); tail f378 tex buffers from Rs3dLoHud_7bf74d36 slice */
typedef struct InGameHudCtx {
    /* 0x000 */ f32 fade_alpha; /* dual view: fade-alpha float (hud_frame/health) vs node-list head ptr (pickup fns cast); union form rejected by exact-object regalloc diff in hud_frame_update (wave22) */
    /* 0x004 */ union { s32 slot_words[5]; struct { s32 w4; u32 node_head; } s; } hud_slots_view;
    /* 0x018 */ union { u8 bytes[8]; f32 bar_val_f32; } flags18_u;
    /* 0x020 */ f32 float_a;
    /* 0x024 */ f32 float_b;
    /* 0x028 */ u8 pad_28[12];
    /* 0x034 */ u8 hud_pulse_state;
    /* 0x035 */ u8 icon_bind_flag;
    /* 0x036 */ u8 pad_36[0x04];
    /* 0x03A */ u16 flagged_tex_ids[0x13];
    /* 0x060 */ u16 icon_tex_ids[0x80];
    /* 0x160 */ u8 pad_160[0x12];
    /* 0x172 */ u16 base_xy[8];
    /* 0x182 */ s16 slot_xy[8];
    /* 0x192 */ u8 pad_192[0x06];
    /* 0x198 */ u16 slot_tex[4];
    /* 0x1A0 */ u32 inst;
    /* 0x1A4 */ f32 timer;
    /* 0x1A8 */ s32 item_id;
    /* 0x1AC */ u8 played_sfx;
    /* 0x1AD */ u8 done;
    /* 0x1AE */ u8 cap_slot[0x0C];
    /* 0x1BA */ s16 tex_hr;
    /* 0x1BC */ s16 tex_hs;
    /* 0x1BE */ u16 health_tex;
    /* 0x1C0 */ s16 tex_hm;
    /* 0x1C2 */ s16 tex_hb;
    /* 0x1C4 */ s16 tex_ha;
    /* 0x1C6 */ u16 endur_tex;
    /* 0x1C8 */ LayerRec layers[6];
    /* 0x330 */ s16 layer_coords[8];
    /* 0x340 */ u8 pad_340[0x04];
    /* 0x344 */ f32 health_scale;
    /* 0x348 */ f32 endur_scale;
    /* 0x34C */ f32 prev_hp;
    /* 0x350 */ f32 hp_timer;
    /* 0x354 */ s16 prev_health;
    /* 0x356 */ s16 prev_endur;
    /* 0x358 */ s32 glyph_ctx;
    /* 0x35C */ u32 str_node;
    /* 0x360 */ u32 pickup_node;
    /* 0x364 */ u32 pickup_inst;
    /* 0x368 */ f32 elapsed_t;
    /* 0x36C */ f32 inst_t;
    /* 0x370 */ f32 text_t;
    /* 0x374 */ u8 pickup_done;
    /* 0x375 */ u8 pickup_state;
    /* 0x376 */ u8 pad_376[2];
    /* 0x378 */ u8 icon_tex_bufs[4][0x1000];
    /* 0x4378 */ u16 slot_tex_raw[4];
    /* 0x4380 */ s32 intro_card_active;
    /* 0x4384 */ u32 intro_card_rec;
    /* 0x4388 */ f32 idle_sound_stamp; /* hud_frame_update screen-time stamp; allocation heap_alloc(0x4390) in hud_ctx_create */
    /* 0x438C */ u8 pad_438C[4];
} InGameHudCtx; /* sizeof == 0x4390 */

typedef struct F5ColorRGB {
    u8 r;
    u8 g;
    u8 b;
} F5ColorRGB; /* sizeof == 0x03 */

/* WorldGlowEntry (0x14 B): glow/particle entry inside WorldGlowCtx->items[23] */
typedef struct WorldGlowEntry {
    /* 0x00 */ f32 rad;
    /* 0x04 */ F5Vec3f pos;
    /* 0x10 */ union { struct { s8 r; s8 g; s8 b; } rgb; F5ColorRGB rgb_u8; u8 bytes[3]; } col;
    /* 0x13 */ u8 pad_13;
} WorldGlowEntry; /* sizeof == 0x14 */

/* WorldGlowCtx (0xf18 B): glow/particle list sub-context at world_ptr->glow_sub */
typedef struct WorldGlowCtx {
    /* 0x000 */ s16 count;
    /* 0x002 */ s16 id_s16;
    /* 0x004 */ WorldGlowEntry items[23];
    /* 0x1D0 */ u8 pad_1d0[0x58];
    /* 0x228 */ u8 f228_raw[0x728];
    /* 0x950 */ u32 out_recs;
    /* 0x954 */ u32 entry_ptrs;
    /* 0x958 */ u16 out_count;
    /* 0x95A */ u16 out_cap;
    /* 0x95C */ u32 glow_emitter_ptr;
    /* 0x960 */ f32 glow_entry;
    /* 0x964 */ f32 glow_fade_t;
    /* 0x968 */ u8 mode_code_u8;
    /* 0x969 */ u8 rgb[3];
    /* 0x96C */ u8 pulse_active;
    /* 0x96D */ u8 pad_96d[3];
    /* 0x970 */ f32 trail_t;
    /* 0x974 */ F5Vec3f pos2;
    /* 0x980 */ F5Vec3f pos1;
    /* 0x98C */ u32 bits[3];
    /* 0x998 */ u8 map[0x400];
    /* 0xD98 */ u32 ptrs[96];
} WorldGlowCtx; /* sizeof == 0xf18 */

/* TitleSlotSlice (0x44 B): caption layer slot view at TitleAnimCtx+0x8C (CapLayerSlot layout) */
typedef struct TitleSlotSlice {
    /* 0x00 */ s32 flags;
    /* 0x04 */ u8 pad_4[0x04];
    /* 0x08 */ u8 rgba[0x04];
    /* 0x0C */ u8 pad_c[0x38];
} TitleSlotSlice; /* sizeof == 0x44 */

/* TitleCharGrid (0x30 B): char[3][0x10] grid view at TitleAnimCtx+0x94 */
typedef struct TitleCharGrid {
    /* 0x00 */ char rows[3][0x10];
} TitleCharGrid; /* sizeof == 0x30 */

/* TitleAnimCtx (0x110 B): title/menu animation & fade context (overlay/ui/title_caption_frontend) */
typedef struct TitleAnimCtx {
    /* 0x00 */ union { u32 ptrs[3]; struct { u32 w0; s32 p_chan4_sword32; u32 w8; } s; } chan4_ptrs_view;
    /* 0x0C */ union { s32 menu_strs[8]; u8 mtx_scratch[0x20]; } menu_scratch_view;
    /* 0x2C */ s32 tags[8];
    /* 0x4C */ u8 fade_ctx_ptr_byte;
    /* 0x4D */ u8 alpha_slot0;
    /* 0x4E */ u8 alpha_sub;
    /* 0x4F */ u8 alpha_slot2;
    /* 0x50 */ u8 alpha_slot4;
    /* 0x51 */ u8 fade_alpha;
    /* 0x52 */ u8 alpha_slot1;
    /* 0x53 */ u8 alpha_slot3;
    /* 0x54 */ u32 state_code;
    /* 0x58 */ s32 sel_slot;
    /* 0x5C */ f32 fade_t;
    /* 0x60 */ f32 angle;
    /* 0x64 */ union { f32 slot_dir; u32 holder; } dir_or_holder;
    /* 0x68 */ f32 anim_t;
    /* 0x6C */ f32 exit_t;
    /* 0x70 */ union { u8 pend_flag; f32 phase_t; } pend_or_phase;
    /* 0x74 */ f32 sub_t;
    /* 0x78 */ f32 anim_rate[0];
    /* 0x78 */ u8 sub_cmd;
    /* 0x79 */ u8 name_len;
    /* 0x7A */ u8 exit_code;
    /* 0x7B */ s8 del_step;
    /* 0x7C */ u32 slot_ready[1];
    /* 0x80 */ u32 shadow_cap_next;
    /* 0x84 */ u16 cap_count;
    /* 0x86 */ u16 pad_86;
    /* 0x88 */ f32 cap_tiles[1];
    /* 0x8C */ TitleSlotSlice cap_slots[0];
    /* 0x8C */ u8 pad_8C[0x04];
    /* 0x90 */ u32 entry_idx[0];
    /* 0x90 */ s32 cap_flags;
    /* 0x94 */ TitleCharGrid fade_slots[0];
    /* 0x94 */ f32 p_chan4_flt;
    /* 0x98 */ f32 cap_y;
    /* 0x9C */ f32 cap_z;
    /* 0xA0 */ u8 pad_A0[0x08];
    /* 0xA8 */ u8 p_chan4_byte;
    /* 0xA9 */ u8 cap_g;
    /* 0xAA */ u8 cap_b;
    /* 0xAB */ u8 cap_a;
    /* 0xAC */ u8 pad_AC[0x04];
    /* 0xB0 */ u8 sel_idx;
    /* 0xB1 */ u8 caption_records_u8;
    /* 0xB2 */ u8 y_base_offset;
    /* 0xB3 */ u8 pad_b3;
    /* 0xB4 */ f32 slot_enable_mask;
    /* 0xB8 */ f32 shadow_t;
    /* 0xBC */ f32 sine_phase_t;
    /* 0xC0 */ f32 cross_t;
    /* 0xC4 */ s32 pad_addr[2];
    /* 0xCC */ s32 slot_ptr_or_scratch_x0;
    /* 0xD0 */ u8 pad_idx[0x04];
    /* 0xD4 */ u8 pad_D4[0x18];
    /* 0xEC */ s32 scratch_y0;
    /* 0xF0 */ u8 pad_f0[0x1C];
    /* 0x10C */ f32 title_cur_x;
} TitleAnimCtx; /* sizeof == 0x110 */


/* LayerHolder: DELETED (wave18_w4). Zero store users, zero repo-src users, zero embeds in any surviving type (word-boundary census vs current store at 8353c20; wave17_w1/2/3 landings re-verified). */

/* Wave13 canonical promotion: WpResCountHdr */
typedef struct WpResCountHdr {
    u8 pad0[0x14];
    u16 count;

} WpResCountHdr;

/* Wave13 canonical promotion: TrigraphCodePair */
typedef struct TrigraphCodePair {
    u8 pad0[0x14];
    u8 packed_hi;
    u8 packed_lo;

} TrigraphCodePair;

/* Wave13 canonical promotion: Rs3dCamRangeParams */
typedef struct Rs3dCamRangeParams {
    u8 pad0[0x1C];
    f32 cam_near_z;
    f32 cam_far_z;

} Rs3dCamRangeParams;

/* TexSub: DELETED (wave18_w4). Zero store users, zero repo-src users, zero embeds in any surviving type (word-boundary census vs current store at 8353c20; wave17_w1/2/3 landings re-verified). */

/* Wave13 canonical promotion: SithSectorMusicSlice */
typedef struct SithSectorMusicSlice {

    u8 pad0[0xB];
    u8 ambient_snd_vol;
    u16 ambient_snd_id;

} SithSectorMusicSlice;

/* Wave13 canonical promotion: PageGridItemColor */
typedef struct PageGridItemColor {

    u8 c[4];
    u8 pad[0x40];

} PageGridItemColor;

/* Wave13 canonical promotion: PageGridItem */
typedef struct PageGridItem {

    u32 flags;
    u32 draw_enable;
    u8 c[4];
    u8 pad[0x38];

} PageGridItem;

/* Wave13 canonical promotion: PageGridLinkCtx */
typedef struct PageGridLinkCtx {

    u8 pad0[0x494];
    PageGridItem items[9];

} PageGridLinkCtx;

/* Wave13 canonical promotion: Rs3dQuadPosView */
typedef struct Rs3dQuadPosView {
    u8 pad0[0x24];
    f32 v_x;
    f32 v_y;
    f32 v_z;

} Rs3dQuadPosView;
/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoActor27DBC_Rs3dLoEntry64 */
typedef struct Rs3dLoPuppetTarget {

    u8 pad0[7];
    u8 move_status;
    u8 pad8[0x3C];
    f32 orient_rvec_y;
    f32 orient_rvec_z;
    u8 pad4C[4];
    f32 orient_lvec_y;
    f32 orient_lvec_z;
    u8 pad58[4];
    f32 orient_uvec_y;
    f32 orient_uvec_z;
    u8 pad64[0xC];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 force_move_start_x;
    f32 force_move_start_y;
    f32 force_move_start_z;
    u8 pad88[0x2C];
    s16 movesize;
    u8 padB6[0x2A];
    u32 puppet_sub;
    u8 padE4[0x20];
    s32 flags2;

} Rs3dLoPuppetTarget;

/* Rs3dLoActorInner: DELETED (wave18_w4). Zero store users, zero repo-src users, zero embeds in any surviving type (word-boundary census vs current store at 8353c20; wave17_w1/2/3 landings re-verified). */

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoArr4E8_V1 */
typedef struct Rs3dLoHudSlotBar {

    s16 slot_idx;
    u8 pad2[0x26];

} Rs3dLoHudSlotBar;

/* wave14_w6: Rs3dLoLayerObj_f2763d70 migrated to LayerRec (zero_arg_heap_free_leaker; run_attract_hud_loop return anchor) */

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoDlRec_V1 */
typedef struct Rs3dLoDlRec {

    u32 val; /* wave14_w6: was Rs3dLoLayerObj_f2763d70* */
    u8 key;
    u8 flag;
    u8 pad6[2];

} Rs3dLoDlRec;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoFxPoint */
typedef struct Rs3dLoFxPoint {

  s16 x;
  s16 y;
  s16 z;
  s8 uv_u;
  s8 uv_v;

} Rs3dLoFxPoint;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoFxNode80_Rs3dLoFxNode80 */
typedef struct Rs3dLoFxPointNode {

  s32 node_type;
  u8 pad_4[0x4];
  u32 next;
  u32 fx_params;
  u32 jitter_offsets;
  u8 pad_14[0x4];
  Rs3dLoFxPoint pts[32];

} Rs3dLoFxPointNode;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoMuzzleSub */
typedef struct Rs3dLoMuzzleSub {

    u32 next;
    u32 hob_node;
    s32 dl_cmd;
    s32 flags;

} Rs3dLoMuzzleSub;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoItem8C_V1 */
typedef struct Rs3dLoMuzzleItem {

    u32 next;
    u32 next_sub_ptr;
    u32 sub_ptr;
    u8 pad0C[0x30];
    Rs3dLoMuzzleSub sub;
    u8 pad4C[0x40];

} Rs3dLoMuzzleItem;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoItemMetric_V1 */
typedef struct Rs3dLoItemMetric {

    u8 pad00[2];
    s16 h;

} Rs3dLoItemMetric;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoLevelHdr_V1 */
typedef struct Rs3dLoLevelHdr {

  u8 pad00[4];
  s32 count4;
  u8 pad08[0x0C];
  u16 numSectors;

} Rs3dLoLevelHdr;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoNode2C_Rs3dLoNode2C */
typedef struct Rs3dLoTaggedNode {

    u8 pad0[0xC];
    u16 tag;
    u16 draw_flags;
    u8 pad1[0x20 - 0x10];
    f32 rot_angle;
    u32 pad_24;
    u32 next;

} Rs3dLoTaggedNode;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoNodeBlk_Rs3dLoNodeBlk */
typedef struct Rs3dLoNodeBlk {

    u32 node_head;
    u8 pad0[4];
    u32 next_blk;

} Rs3dLoNodeBlk;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoObjSub_V1 */
typedef struct Rs3dLoObjSub {

    u8 pad0[0xC];
    s32 flags;

} Rs3dLoObjSub;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoObjMid_EntryRecordConstruct */
typedef struct Rs3dLoObjMid {

    u8 pad0[0x8];
    u32 sub_pp;

} Rs3dLoObjMid;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoRec24_V1 */
typedef struct Rs3dLoByteTripletRec {

    u8 pad0[5];
    u8 color_r;
    u8 color_g;
    u8 color_b;

} Rs3dLoByteTripletRec;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoResHdr_V1 */
typedef struct Rs3dLoResHdr {

    u8 pad_0[0x16];
    u16 tex_count;
    u8 pad_18[0x22];
    u16 max_id;

} Rs3dLoResHdr;

/* Rs3dLoRing8708: DELETED (wave18_w4). Zero store users, zero repo-src users, zero embeds in any surviving type (word-boundary census vs current store at 8353c20; wave17_w1/2/3 landings re-verified). */

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoSlot3C_V1 */
typedef struct Rs3dLoRadialWheelSlot {

    u8 pad0[4];
    s16 tile_cols;
    s16 tile_rows;
    u32 tiles;
    u8 padC[4];
    u32 draw_flags;
    f32 pos_x;
    f32 pos_y;
    u8 pad1C[4];
    f32 scale_x;
    f32 scale_y;
    F5ColorRGBA p_stick_ctx_f5_color_rgba;
    u8 pad2C[0x10];

} Rs3dLoRadialWheelSlot;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoSlot50_V1 */
typedef struct Rs3dLoCamDissolveSlot {

    u32 ptr;
    u8 pad4[0x4C];

} Rs3dLoCamDissolveSlot;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoSub104_V1 */
typedef struct Rs3dLoThingStateSub {

    u8 pad0[6];
    u8 color_r;
    u8 color_g;
    u8 color_b;

} Rs3dLoThingStateSub;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoSub50_Rs3dLoSub50 */
typedef struct Rs3dLoBlendVecSub {

  u32 next;
  u32 pad4;
  F5Vec3f light_pos;
  F5Vec3f identity_mat_arr;
  F5Vec3f light_rgb;
  u8 pad2C[0x24];

} Rs3dLoBlendVecSub;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoSub88_V1 */
typedef struct Rs3dLoThingShadowScale {

    u8 pad0[4];
    u16 shadow_scale_q12;

} Rs3dLoThingShadowScale;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoTextNode_V1 */
typedef struct Rs3dLoTextNode {

    u8 pad0[0x28];
    u8 r, g, b, a;

} Rs3dLoTextNode;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoThngRecReal_Rs3dLoThngRecReal */
typedef struct Rs3dLoThngRecReal {

    u8 pad0[0xC];
    s16 cog_link_idx;
    u8 padE[5];
    u8 kthg_idx;
    u8 pad14[0xE];
    u8 key_thing_idx;
    u8 pad23[0x1D];
    u8 orient_and_pos_x[0x34];
    f32 pos_y;
    f32 pos_z;
    u8 pad7C[0x2C];
    u32 self_ptr;
    u8 padAC[0x150];

} Rs3dLoThngRecReal;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoWpHdr_V1 */
typedef struct Rs3dLoWpHdr {

    u8 pad0[0x1E];
    u16 thing_count;
    u8 pad20[0x10];
    u16 kthg_count;
    u8 pad32[0xDE];
    u16 key_thing_indices[10];

} Rs3dLoWpHdr;

/* wave13_w4 promoted f5_ovl_ui_types.h:CanvasState */
typedef struct CanvasState {


    u32 sweep_out_word;
    u8 pad_4[4];
    s32 caption_rec_ptr;
    s32 heap_free_bytes;
    u8 pad_10[0xC];
    f32 near_z;
    f32 far_z;

} CanvasState;

/* wave13_w4 promoted f5_ovl_ui_types.h:CapLayerSlot */
typedef struct CapLayerSlot {


    s32 flags;
    u8 pad_4[4];
    u8 rgba[4];
    u8 pad_c[0x38];

} CapLayerSlot;

/* wave13_w4 promoted f5_ovl_ui_types.h:CaptionLayer */
typedef struct CaptionLayer {


    u8 pad_0[8];
    u32 tile_ids;

} CaptionLayer;

/* wave13_w4 promoted f5_ovl_ui_types.h:CreditsLineMetricsSub */
typedef struct CreditsLineMetricsSub {


    u8 pad0[0x2F];
    s8 line_height_pad;

} CreditsLineMetricsSub;

/* wave13_w4 promoted f5_ovl_ui_types.h:GearObj */
typedef struct GearObj {


    u8 pad00[0x14];
    u8 data14[0x54];
    u8 r;
    u8 g;
    u8 b;

} GearObj;

/* wave13_w4 promoted f5_ovl_ui_types.h:TextObj */
typedef struct TextObj {


  u32 next;
  u8 pad04[0x0C];
  s32 flags;
  f32 x;
  f32 y;
  u8 pad1C[0x0C];
  u8 r;
  u8 g;
  u8 b;
  u8 a;
  u8 r2;
  u8 g2;
  u8 color2_b;
  u8 color2_a;
  u8 pad30[0x0C];

} TextObj;

/* wave13_w4 promoted f5_ovl_ui_types.h:PageRecord */
typedef struct PageRecord {


  u8 pad00[0x0C];
  u32 obj;

} PageRecord;

/* wave13_w4 promoted f5_ovl_ui_types.h:GridItem */
typedef struct GridItem {


  u32 page_record_or_text_page_obj_ptr;
  u8 pad04[0x0C];
  f32 alpha;
  f32 timer;

} GridItem;

/* wave13_w4 promoted f5_ovl_ui_types.h:AttractBackdropGrid */
typedef struct Grid {


    u8 pad0[0x24];
    u8 xform_mtx[0x38];
    s32 flags_s32;
    u8 pad60[8];
    u8 color_r;
    u8 color_g;
    u8 color_b;

} Grid;

/* wave13_w4 promoted f5_ovl_ui_types.h:SithPuppetTableHdr */
typedef struct SithPuppetTableHdr {


  u8 pad0[4];
  s16 scaled_address_s16;

} SithPuppetTableHdr;

/* Elem60: DELETED (wave17_w1). Was alias `typedef CaptionRec Elem60;` (wave15_w2 collapse of
 * identical 0x3C body). Remaining uses were ui Chan4Obj.f_4/f_80 embeds (by value, identical
 * size/offsets); ui owner repoints those fields directly to CaptionRec (atomic-landing note
 * in wave17_w1 VERDICT). No store fn used the Elem60 spelling (census wave17_w1). */

/* wave13_w4 promoted f5_ovl_ui_types.h:Holder */
typedef struct Holder {


  u8 pad0[0xC];
  u32 caption_rec;

} Holder;

/* wave13_w4 promoted f5_ovl_ui_types.h:DualBoxLayerRec */
typedef struct UiLayerRec {


    u8 pad_0[4];
    s16 w;
    s16 h;
    u32 tile_table;
    u8 pad_c[4];
    s32 flags;
    f32 pos_x;
    f32 pos_y;
    u8 pad_1c[4];
    f32 scale_x;
    f32 scale_y;
    F5ColorRGBA color;
    u8 pad_2c[0x10];

} UiLayerRec;

/* wave13_w4 promoted f5_ovl_ui_types.h:LevelSelectScoreLayout */
typedef struct Layout {


    u8 pad_0[0x20];
    f32 scale_x;
    f32 scale_y;

} Layout;

/* wave13_w4 promoted f5_ovl_ui_types.h:ParticleEmitter */
typedef struct ParticleEmitter {


    u8 active;
    u8 stopped;
    u8 desc_idx;
    u8 pad3;
    f32 timer_a;
    f32 duration;
    f32 timer_b;
    u8 pad10[0x60];
    u32 particle_list_head;
    u8 pad74[0x20];
    u32 cb_ptr;
    s32 sound_handle;

} ParticleEmitter;

/* wave13_w4 promoted f5_ovl_ui_types.h:ParticleSlot_WidthFoldHelperCaller */
typedef struct UiParticleSlot {


    u8 pad0[0x28];
    u32 next;
    u8 pad2C[0x1C];
    u32 emitter;

} UiParticleSlot;

/* wave13_w4 promoted f5_ovl_ui_types.h:ParticleSlot_ParticlePhaseInit */
typedef struct UiParticleSlot2 {


    f32 scale_x;
    f32 scale_y;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
    u16 vec_idx_base;
    u16 slot_flags;
    s16 pos_x256;
    s16 pos_y256;
    s16 pos_z256;
    u8 pad16[0xA];
    u32 interp_val;
    u8 pad24[0x8];
    f32 age_t;
    f32 lifetime_t;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    f32 vel_dt_scale;
    f32 interp_base;
    s32 emitter;

} UiParticleSlot2;

/* Ring: DELETED (wave17_w1). Was alias `typedef LruRing Ring;` (wave15_w2 collapse of
 * identical 0x8 body). Sole remaining use was ui CacheMgr.ring (pointer); ui owner repoints
 * that field directly to LruRing (atomic-landing note in wave17_w1 VERDICT). No store fn
 * used the Ring spelling (census wave17_w1). */

/* SlotA8248: DELETED (wave18_w4). Zero store users, zero repo-src users, zero embeds in any surviving type (word-boundary census vs current store at 8353c20; wave17_w1/2/3 landings re-verified). */

/* wave13_w4 promoted f5_ovl_ui_types.h:SithThingFlags2Alias */
typedef struct SithThingFlags2Sub {


  u16 flags_u16;
  u8 pad2[0xE];
  u32 blast_deadline;
  u8 pad14[0xC];
  u32 linked_thing_or_deadline;

} SithThingFlags2Sub;

/* wave13_w4 promoted f5_ovl_ui_types.h:SithThingSubFlagsView */
typedef struct SithThingSubFlagsView {


    u8 pad0[2];
    u16 flags_u16;

} SithThingSubFlagsView;

/* wave13_w4 promoted f5_ovl_ui_types.h:TileSubMap */
typedef struct TileSubMap {


  u8 pad0[8];
  s16 w;
  s16 h;
  u8 padC[0xB0 - 0xC];
  u32 tiles;

} TileSubMap;

/* wave13_w4 promoted f5_ovl_ui_types.h:WorldSub_WorldCtxLevelChangeInit */
typedef struct UiWorldSub {


    u8 pad_0[0x14C5];
    s8 level_change_ready;
    s8 skip_fade_flag;

} UiWorldSub;

/* Rs3dLoInner2: DELETED as separate def (wave16_w1; proven identical pointed object to Rs3dLoObjMid: entry_record_construct casts (*obj)->f10 to Rs3dLoObjMid and derefs sub_pp@8; mesh_sector_cmd_sort_emit reaches same @8 through Inner1.f10->f8) and DELETED as alias (wave17_w1). rs3d header's Rs3dLoInner2_V1 alias must repoint directly to Rs3dLoObjMid (atomic-landing note in wave17_w1 VERDICT; no store fn used either spelling). */

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoInner1_V1 */
typedef struct Rs3dLoInner1 {

    u8 pad0[0x10];
    u32 c_memcpy_u32; /* wave16_w1: was Rs3dLoInner2* (same object, see alias note above) */

} Rs3dLoInner1;

/* wave13_w4 promoted f5_ovl_ui_types.h:Node */
typedef struct UiNode {


    u32 next;
    u8 pad[8];

} UiNode;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoRgba */
typedef struct Rs3dLoRgba {

    u8 c[4];

} Rs3dLoRgba;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoGroupOwnerU */
typedef union Rs3dLoGroupOwnerU {
    struct {
        u32 f20; /* HANDLE of void *f20 */
        u32 f24; /* HANDLE of void *f24 */
        u32 f28; /* HANDLE of void *f28 */
    } p;
    u8 raw[0xC];
} Rs3dLoGroupOwnerU;

/* wave13_w4 promoted f5_ovl_rs3d_types.h:Rs3dLoSub40_MeshOmodRecordBuild */
typedef struct Rs3dLoGroupEntrySub {

    u32 next;
    u32 hob_node;
    u32 dl_cmd;
    u32 render_flags;
    u32 draw_enable;
    F5ColorRGBA color;
    u8 pad18[8];
    Rs3dLoGroupOwnerU owner_u;
    u8 pad2C[0x18];

} Rs3dLoGroupEntrySub;

/* wave13_w4 promoted sith_world_types.h:sModelInfo */
typedef struct sModelInfo {

    u8 pad0[2];
    u16 info_flags_u16;
    u16 bounds_radius_u16;

} sModelInfo;

/* wave13_w4 promoted sith_world_types.h:sDrawRef */
typedef struct sDrawRef {

    union {
        u32 info;
        u32 radius_ptr;
    } u;
    u8 pad4[4];
    u8 flags;
    u8 pad9[1];
    u8 message_ex_u8;

} sDrawRef;

/* wave13_w4 promoted sith_world_types.h:SithSectorActorNode */
typedef struct SithSectorActorNode {

    u32 flags;
    u8 pad4[0x28];
    u32 next;
    u8 pad30[0x40];
    F5Vec3f pos;
    u8 pad7C[0xC];
    sDrawRef draw_ref;
    u8 pad94[0x68];
    s32 swap_entries;
    u8 pad100[4];
    TimerTblEntry combat_state;

} SithSectorActorNode;

/* SithWpTurnCacheEntry (0xC B, wave19_w4): SithThingOrient-style zero-size f32 view at +8 over the
 * SithAiWpPathEntry-identical layout (s32 a/b/c in sith_ai_types.h). fview[0] sits at offset 8
 * (between b and c), exposing the f32 word that sithAIUtil_CreateAIWaypoint stores and
 * sithAIUtil_CheckWpntMoveAlign loads as f32 field #2 of their TU-local Entry12 views.
 * Zero-size: sizeof/stride/offsets identical to SithAiWpPathEntry (a@0 b@4 c@8). Defined here
 * (not in sith_ai_types.h) so the ovl+shared patch is self-contained; a future sith_ai
 * canon edit may fold fview[0] into sSithAiWpPathEntry directly (mirror-verified equivalent). */
typedef struct SithWpTurnCacheEntry {
    s32 a;
    s32 b;
    f32 fview[0];
    s32 c;
} SithWpTurnCacheEntry;

/* In-game pause/inventory menu mode (frontend_options_menu.c / mode5_boot_resource_load.c) */
typedef enum InGameMenuMode {
    INGAME_MENU_MODE_INVENTORY = 0,
    INGAME_MENU_MODE_OPTIONS   = 1
} InGameMenuMode;

/* Gameplay <-> pause-menu transition state (scene_mode_progress_latch) */
typedef enum ScenePauseMenuState {
    SCENE_PAUSE_STATE_GAMEPLAY      = 0,
    SCENE_PAUSE_STATE_ENTERING_MENU = 1,
    SCENE_PAUSE_STATE_IN_MENU       = 2
} ScenePauseMenuState;

/* Jones3D HUD menu / item type codes (verified against retail hud_msgcode_string_table + l00/invm) */
typedef enum JonesHudMenuType {
    JONESHUD_MENU_WEAP_GLOVES        = 0,
    JONESHUD_MENU_WEAP_WHIP          = 1,
    JONESHUD_MENU_WEAP_REVOLVER      = 2,
    JONESHUD_MENU_WEAP_TOKAREV       = 3,
    JONESHUD_MENU_WEAP_MAUSER        = 4,
    JONESHUD_MENU_WEAP_SIMONOV       = 5,
    JONESHUD_MENU_WEAP_MACHETE       = 6,
    JONESHUD_MENU_WEAP_SUBMACHINE    = 7,
    JONESHUD_MENU_WEAP_SHOTGUN       = 8,
    JONESHUD_MENU_WEAP_GRENADE       = 9,
    JONESHUD_MENU_WEAP_SATCHEL       = 10,
    JONESHUD_MENU_WEAP_BAZOOKA       = 11,
    JONESHUD_MENU_AMMO_MAUSER        = 12,
    JONESHUD_MENU_AMMO_SUBMACHINE    = 13,
    JONESHUD_MENU_AMMO_SIMONOV       = 14,
    JONESHUD_MENU_AMMO_TOKAREV       = 15,
    JONESHUD_MENU_AMMO_SHOTGUN       = 16,
    JONESHUD_MENU_AMMO_BAZOOKA       = 17,
    JONESHUD_MENU_HEALTH_SMALL       = 0x15,
    JONESHUD_MENU_HEALTH_BIG         = 0x16,
    JONESHUD_MENU_HEALTH_HERBS_SMALL = 0x17,
    JONESHUD_MENU_HEALTH_HERBS_BIG   = 0x18,
    JONESHUD_MENU_HEALTH_POISONKIT   = 0x19,
    JONESHUD_MENU_TREASURE_CHEST     = 0x27,
    JONESHUD_MENU_INVITEM_PATCHKIT   = 0x37,
    JONESHUD_MENU_GAME_STATS         = 0x7D,
    JONESHUD_MENU_SAVE_GAME          = 0x7F,
    JONESHUD_MENU_OPTIONS            = 0x84
} JonesHudMenuType;

/* HUD C-button quick-slot assignment IDs */
typedef enum HudQuickSlot {
    HUD_SLOT_NONE        = 0,
    HUD_SLOT_ACTIVE_ITEM = 1,
    HUD_SLOT_C_LEFT      = 2,
    HUD_SLOT_C_DOWN      = 3,
    HUD_SLOT_C_RIGHT     = 4
} HudQuickSlot;

/* Animated texture FX mode (InstRec.fx_mode & 7) */
typedef enum TexInstFxMode {
    TEX_FX_NONE                      = 0,
    TEX_FX_AQUA_SCROLL_U_WAVE_V      = 1,
    TEX_FX_AQUA_WAVE_U_SCROLL_V      = 2,
    TEX_FX_DUAL_TILE_OPPOSING_SCROLL = 3,
    TEX_FX_FIXED_UV_OFFSET           = 4
} TexInstFxMode;

/* Hardware particle system backend types (particle_system_alloc / sithParticle_Initalize) */
typedef enum ParticleSysType {
    PARTICLE_SYS_RISING_MIST     = 0x1,
    PARTICLE_SYS_SPARK_PUFF      = 0x2,
    PARTICLE_SYS_DISC_SPRAY      = 0x7,
    PARTICLE_SYS_WEATHER_STREAM  = 0x9,
    PARTICLE_SYS_SPHERE_BURST    = 0xA,
    PARTICLE_SYS_RISING_SMOKE    = 0xC,
    PARTICLE_SYS_RADIAL_FOUNTAIN = 0xD,
    PARTICLE_SYS_SPLASH          = 0x12,
    PARTICLE_SYS_SHOCKWAVE_RING  = 0x3C
} ParticleSysType;

/* HOB mesh triangle-strip index packing formats ((hdr_w & 0x60) >> 5) */
typedef enum MeshStripIndexPacking {
    MESH_IDX_PACK_4BIT_REL  = 0,
    MESH_IDX_PACK_8BIT_REL  = 1,
    MESH_IDX_PACK_16BIT_ABS = 2,
    MESH_IDX_PACK_SEQ_TRI   = 3
} MeshStripIndexPacking;

/* 3D page-curl / map-flip directions (scene_bundle_geom.c) */
typedef enum PageGridFlipDir {
    PAGE_FLIP_RIGHT = 0,
    PAGE_FLIP_LEFT  = 1,
    PAGE_FLIP_UP    = 2,
    PAGE_FLIP_DOWN  = 3
} PageGridFlipDir;

/* Chapter-intro airplane flyby camera paths (scene_bundle_geom.c) */
typedef enum PlaneFlybyPath {
    PLANE_FLYBY_LEFT_TO_RIGHT = 0,
    PLANE_FLYBY_RIGHT_TO_LEFT = 1,
    PLANE_FLYBY_DIVE_APPROACH = 2,
    PLANE_FLYBY_CLIMB_PASS    = 3
} PlaneFlybyPath;

#endif /* IJIM_F5_OVL_TYPES_H */
