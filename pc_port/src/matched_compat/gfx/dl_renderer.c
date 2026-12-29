/* MATCHING TIER-1 GROUP TU (102 fns): dl_parity_buffer_set_activate + cblift_guarded_deref_host + dl_chunk_pop + dl_inflight_batch_freelist_drain + desc_chunk_list_append + dl_second_ctx_chunk_append + dl_stream_chunk_copy + dl_group_open_vertex_hash_reserve + dl_prim_group_flush + dl_vertex_slot_hash_lookup + dl_group_open_both_ctx + dl_cmd_append + frame_bucket_splicer + ring_cursor_zeroer + dl_frame_consume + dl_record_subwalk + dl_frame_seal + present_barrier_and_frame_record_drain + frame_post_seal_gc + scene_node_meshpart_xform_walk + matrix_invert_scale_rsp_pack + dl_scissor_state_cmd_emit + dl_segment_begin + vi_count_timing_ratio_delta + cblift_guarded_assign_site + dl_matrix_cmd_pair_emit + dl_tri_quad_vertex_slot_emit + dl_mesh_prim_emit + dl_chunk_light_chain_emit + rsp_light_record_pack + rsp_render_state_block_build + bucket_dl_emit + material_stamp_pair_emit + sprite_layer_tile_dl_emit + sprite_render_dispatch + dl_quad_emit + stamp_tag_sweep + stamp_bucket_writer + tile_stream_emit + thng_build_dispatch + child_link_walk + bucket_record_emit + texmat_cell_consumer + walk_sprite_rec_chain + hob_model_dl_emit + actor_node_builder + coldtbl_init_caller + dl_chunk_new + vi_mode_apply_with_coldtbl + vi_mode_reinit_with_coldtbl + dc0_retry_wait + tertiary_heap_gate_flag_set_one + frame_counter_reset + node_pending_pair_clear + record_emit_driver + dl_color_store_and_coldtbl_gradient_set + coldtbl_gradient_range_set + dl_color_bytes_store + tex_alt_state_flag_set + color_rgb_bytes_store + dl_clear_pass_enable_set + dl_append_rect_arg_b_set + dl_append_rect_arg_a_set + dl_ushort_table_ptr_set + canvas_scale_word_store + render_state_operand_a_select_from_table + render_state_operand_b_select_from_table + sample_frame_time_ratios + audio_callback_slot_claim + coldtbl_f64_slots_zero_first_match + coldtbl_record_bytes_total + logo_float_table_fill + coldtbl_sync_acquire_gate + coldtbl_sync_release_gate + frame_time_delta_latch + coldtbl_f64_slots_zero_all + seal_tail_consumer + othermode_flag22e_assign_wrapper + resolve_tex_hash_keys_to_slot_indices + bump_vertex_cache_generation + coldtbl_ctrl_block_init + dl_chunk_arena_init + free_list_pair_unlink + append_dl_chunk_to_lane_list_and_return_cmds + dl_chunk_pop_head_link_return_cmds + reset_inflight_record_list + clamp_perspective_z_to_ndc + quantize_perspective_z_to_depth16 + quantize_perspective_z_return_tail + tex_hash_table_alloc_and_reset + advance_vertex_hash_cursor_and_clear_slot_gen + dl_prim_flush_then_group_open_vertex_hash_reserve + emit_dl_link_command_and_bump_vtx_gen + dl_vertex_raw8_append + stamp_index_reset + dl_slot_reserve_and_stamp_offsets + pack_color_from_s8_triplet + pack_color_from_u16_triplet + pack_color_from_f32_triplet + xform_rec_vec3_transform + thng_record_builder_dispatch + reset_stamp_table_heads_and_cursors
   union 0x40006050..0x400185f0 (75168 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"
#include "f5_fpu_intrinsics.h"

#define F5_LAYER_PC_ANCHOR_LEFT  0x40000000U
#define F5_LAYER_PC_ANCHOR_RIGHT 0x80000000U
extern void pc_gfx_tag_texrect_stretch(u32 dl_phys, s32 mode);
static s32 g_pc_quad_stretch_hint = 0;
static u32 g_pc_frame_tick = 1U;
static u32 g_pc_cam_pass_idx = 0U;

/* RT64 converts G_TEXRECT 10.2 fixed-point coords to whole N64 pixels via
 * (x + 3) >> 2. Fractional quarter-pixel shadow offsets cause adjacent glyphs
 * in the same string to snap to different pixel offsets (e.g. 0 vs 1 px or
 * 1 vs 2 px) depending on each glyph's subpixel phase. Snap scaled shadow
 * offsets to a non-zero multiple of 4 quarter-pixels (whole N64 pixels) so
 * every glyph in a string gets an identical drop-shadow offset. */
static f32 pc_snap_shadow_qpx(s8 raw_d, f32 scale) {
    f32 q;
    s32 px;
    if (raw_d == 0) {
        return 0.0f;
    }
    q = ((f32)raw_d) * scale;
    px = (q >= 0.0f) ? (s32)(q * 0.25f + 0.5f) : (s32)(q * 0.25f - 0.5f);
    if (px == 0) {
        px = (raw_d > 0) ? 1 : -1;
    }
    return (f32)(px * 4);
}

/* --- member 0 (head): dl_parity_buffer_set_activate --- */
extern u32 os_running_thread;
extern u32 g_dl_parity_chunk_heads[2];
extern u32 g_dl_lane_head_ptr_slots[2];
extern u32 dl_parity_pool_a_head_ptrs[2];
extern u32 dl_parity_pool_b_head_ptrs[2];
extern u32 dl_lane_a_chunk_head_ptrs[];
extern u32 dl_lane_b_chunk_head_ptrs[];
extern u32 g_dl_lane_tail_ptr_slots[2];
extern s32 g_dl_parity_chunk_tails;

extern ColdTblState coldtbl_ptr;
extern u32 g_dl_pool_a_lane_tail_ptr_slots[];
extern s32 g_dl_parity_pool_a_tails;

extern u32 dl_mutex_owner_tcb_w;
extern u8 dl_mutex_recursion_count;
extern u8 resource_mgr_port;
extern s32 dl_free_chunk_count_w;
extern F5Ptr32 dl_arena_freelist_pp;
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern void coldtbl_reclaim_one(void);
extern u32 inflight_rec_list_head_pp;
extern u32 inflight_rec_list_tail_pp;
extern void heap_free(void *);
extern void coldtbl_instance_row_flush(u8 *);
extern void * heap_alloc(u32, u16);
extern void c_memcpy(void *, void *, s32);
extern DlPrimCursor dl_cmd_cursor_b_pp;
extern u16 vtx_cache_gen_w;
extern u32 tex_hash_tbl_pp;
extern void * othermode_flag22e_assign_wrapper();
extern F5_PTR_CELL(Gfx) dl_capacity_watermark;
extern u32 ushort_tbl_p;
extern s16 rec_edge_lo_a;
extern s16 rec_span_lo_b;
extern s16 rec_edge_hi_a;
extern s16 rec_span_hi_b;
extern F5_PTR_CELL(Gfx) dl_write_cursor_ptr;
extern u16 g_dl_fb_patch_cmd_count;
extern u32 g_dl_fb_patch_cmd_ptrs[];
extern u32 rect_supply_tbl_pp;
extern u32 dl_cursor_snapshot;
extern u32 g_dl_child_link_bufs[2];
extern u32 child_link_cursor;
extern u32 ring_write_cursor;
extern s32 child_link_ring_count;
extern s16 dl_segment_count;
extern s16 stamp_index;
extern u16 g_dl_renderer_table_cursor;
extern s16 child_link_frame_count;
extern s16 frame_seg_counter;
extern u16 g_dl_segment_stack_count;
typedef struct LightPool {
    u32 ptr;
    s32 count;
} LightPool;
typedef struct ViStampPair {
    s32 prev;
    s32 delta;
} ViStampPair;
extern RingCounter g_dl_xform_rec_counter;
extern s16 g_dl_saved_xform_parent;
extern s16 te4_state_cell_p;
extern LightPool tier0_bucket_ptr;
extern void mem_zero_dcache();
extern void coldtbl_age_pump(void);
extern u32 dl_cursor_snapshot_w;
extern u32 dl_frame_consume_ptr_value[];
extern u32 mtx_slot_cache_a_w;
extern u32 mtx_slot_cache_b_w;
extern DlSegSpan dl_seg_record_table[];
extern DlSegRec g_dl_seg_records[];
extern u32 dl_renderer_table[];
/* [pc_port widescreen] Expanded per-frame CPU-side render buffers so wide FOV
 * (16:9 / 21:9 / 32:9) never overflows retail 4:3 fixed BSS limits:
 *  - s_pc_dl_seg_records[2048] (4x retail 512)
 *  - s_pc_dl_renderer_table[512] (~2.6x retail 192)
 *  - PC_CHILD_LINK_WALK_ENTRIES @ 0x42010000 (512 LinkNodes, 4x retail 128,
 *    in 32-bit KUSEG scratch so 32-bit F5Ptr32 head->p links stay valid and
 *    0 bytes are consumed from the N64 guest heap)
 *  - PC_XLU_SPRITE_DRAW_NODES @ 0x42014000 (256 DrawNodes, 8x retail 32,
 *    also 32-bit KUSEG scratch for g_dl_seg_buckets[].xlu[idx] 32-bit links) */
#define PC_DL_SEG_RECORDS_CAP       2048
#define PC_DL_RENDERER_TABLE_CAP    512
#define PC_CHILD_LINK_WALK_CAP      512
#define PC_CHILD_LINK_WALK_ENTRIES  F5_PTR(LinkNode, 0x42010000U)
#define PC_XLU_SPRITE_DRAW_CAP      256
#define PC_XLU_SPRITE_DRAW_NODES    F5_PTR(DrawNode, 0x42014000U)
#define PC_CHILD_LINK_RING_CAP_8MB  256
#define PC_CHILD_LINK_RING_CAP_4MB  32
extern s32 boot_type_flag_w;
extern void pc_warn_oob_material(const char *where, u32 idx, u32 limit);
#define PC_CHILD_LINK_RING_CAP()    ((boot_type_flag_w > 0x400000) ? PC_CHILD_LINK_RING_CAP_8MB : PC_CHILD_LINK_RING_CAP_4MB)
#define PC_DL_SEG_STACK_CAP         256
static DlSegRec s_pc_dl_seg_records[PC_DL_SEG_RECORDS_CAP];
static u32 s_pc_dl_renderer_table[PC_DL_RENDERER_TABLE_CAP];
extern s16 rsp_current_matrix_coeff_words[3];
extern u32 g_dl_default_scissor_rect;
extern void dl_record_subwalk();
extern Gfx * dl_scissor_state_cmd_emit(Gfx *cur, f32 *rect);
extern Gfx * seal_tail_consumer();
extern s32 present_barrier_and_frame_record_drain_msgq;
extern s32 present_barrier_msgq;
extern FrameRecTbl vi_frame_record_table;
extern void present_head_barrier(void);
extern void frame_record_table_scan(u8);
extern void dc0_lock_round(void);
extern void vi_mutex_acquire(void);
extern void sync_release_pair_post_b(void);
extern u32 scene_seal_handle_p;
extern volatile u8 g_vi_reset_halt_flag;
extern u8 g_dl_vtx_hash_gc_cursor;
extern u8 scene_node_meshpart_xform_ptr_value[0x40];
extern F5_PTR_CELL(MeshPart) te4_cursor;
extern F5_PTR_CELL(u8) xform_rec_array_base_pp;
extern u32 g_dl_cur_rsp_mtx_ptr;
extern u32 g_dl_parent_rsp_mtx_ptr;
struct XformPart;
struct Mtx4x3;
extern void matrix_invert_scale_rsp_pack(struct XformPart *part, struct Mtx4x3 *parent_mtx, void *parent_rsp, struct Mtx4x3 *local_mtx, void *local_rsp);
extern void thng_build_dispatch();
extern void mtx_inverse_3x3(void *, void *);
extern void math_scalar_util_3(void *, void *, void *);
extern void rsp_matrix_pack(void *, void *);
extern f32 g_dl_viewport_width_f;
extern f32 lvlscene_divisor_f;
extern u16 g_dl_viewport_width;
extern u16 g_dl_viewport_height;
extern u32 dl_segment_addr_stack[];
extern s16 g_dl_rsp_param_vec3_s16[3];
extern f32 g_dl_cam_near_z;
extern f32 g_dl_cam_far_z;
extern u32 g_dl_segment_light_list;
extern f32 g_dl_persp_z_coef;
extern f32 g_dl_persp_z_bias;
extern VpStruct g_dl_viewport;
extern u32 bucket_ring_cursor;
extern u32 packed_proj_mtx_handle_w;
extern void perspective_matrix_build(void *mtx, f32 fovy, f32 aspect, f32 near_p, f32 far_p);
extern void sprite_render_dispatch(SpriteListRec *ctx, u8 is_hi);
extern ViStampPair g_vi_prev_timestamp;
typedef struct DlStreamState {
    u32 ptr;
    s32 rem;
    u32 total;
    u32 stage_buf;
    s32 stage_len;
    u8 mode;
} DlStreamState;
typedef struct VtxHashEntry {
    u16 idx;
    u16 gen;
} VtxHashEntry;
typedef struct SegBuckets {
    u32 opaque[64];
    u32 xlu[32];
} SegBuckets;
typedef struct Mtx4x4 {
    f32 matrix[4][4];
} Mtx4x4;
typedef struct DrawNode {
    u32 next;
    u32 dl;
} DrawNode;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    s32 f_0xC;
} LinkEntry; /* 0x10 */
typedef struct LinkNode {
    u32 next;
    LinkEntry entry;
} LinkNode; /* 0x14 */
extern DlStreamState dl_chunk_cursor_p;
extern VtxHashEntry dl_vertex_slot_hash_hash_entries[];
extern SegBuckets g_dl_seg_buckets[];
extern Mtx4x4 matrix_scale_diagonal_block;
extern DrawNode g_dl_xlu_sprite_draw_nodes[];
extern LinkNode child_link_walk_entries[];
extern u32 g_vi_retrace_timestamp;
extern u32 g_vi_ticks_per_frame;
extern f32 vi_time_ratio_sample(void);
extern DlCmdState dl_cmd_state_block;
extern u32 texmat_table;
extern s32 dl_arena_owner;
extern u32 inst_rec_tbl;
extern void rsp_light_record_pack(void *pLightPack_v, void *pLightSrc_v, u8 packDirFlagByte);
extern u16 g_dl_prim_depth_z;
extern u32 render_state_operand_sel_tbl_a[];
extern u32 render_state_operand_sel_tbl_b[];
extern u8 tex_state_id_edc;
extern s8 g_dl_tex_cur_fmt;
extern u8 g_dl_modrgba_reset_latch;
extern u8 dl_tex_blend_mode;
extern Gfx *rsp_othermode_cond_write(Gfx *, u32, u32, F5_PTR_CELL(Gfx) *);
extern Gfx *dl_instance_material_state_emit(Gfx *, u16, u32, u32, F5_PTR_CELL(Gfx) *, s32);
extern Gfx *rsp_othermode_state_write(Gfx *, u32, u32, F5_PTR_CELL(Gfx) *);
extern u8 g_dl_stamp_gen_tag;
extern F5_PTR_CELL(u8) stamp_table_heads_ptr[];
extern s32 g_dl_prim_depth_word;
extern u32 stamp_tag_sweep();
extern void dl_quad_emit(s16 x0, s16 y0, s16 x1, s16 y1, f32 sx, f32 sy, s32 flags);
extern u32 stamp_table_heads[];
extern s32 stamp_tag_cursor_a;
extern s32 stamp_tag_cursor_b;
extern u32 emit_base_statics_ptr_w;
extern u32 dl_renderer_table_second[];
extern u32 dl_renderer_table_first[];
extern void child_link_walk(HobNode *pChildObj, Gfx *linkValuePtr, void *pTransform_v, u8 condFlagByte, void *entryFieldCPtr);
extern void bucket_record_emit();
extern void hob_model_dl_emit();
extern void actor_node_builder();
extern s32 commit_generation_counter;
extern f32 vec3_normalize();
struct Rs3dMtxF;
extern void walk_sprite_rec_chain(HobNode *obj, struct Rs3dMtxF *mtx, u8 *pOutFlag2Byte, u8 *pOutFlag3Byte, u8 *pOutFlag4Byte, u8 *pOutFlag5Byte, u16 *pOutMinIdxWord, u16 *pOutMaxIdxWord);
extern Gfx * texmat_cell_consumer();
extern void math_scalar_util_4();
extern void math_scalar_util_5();
extern f32 three_component_dot_product(F5Vec3fPadded *a, F5Vec3fPadded *b);
extern f32 vec2_cross_product(F5Vec3fPadded *a, F5Vec3fPadded *b);
extern f32 math_sin(f32 x);
extern f32 __cosf(f32 x);
extern u8 resource_mgr_msgq_buf[];
extern u32 vi_latch_cfg_entries[];
extern s32 g_dl_emit_stat_count;
extern u16 tex_hash_table_byte_size;
extern void osCreateMesgQueue();
extern void tex_desc_relay(TexRelayArg *arg0, s32 arg1);
extern void dl_color_bytes_store(u8 color_byte_at_33, u8 color_byte_at_34, u8 color_byte_at_35);
extern void coldtbl_init(u16 arg0, u16 arg1, s32 arg2);
extern s32 g_vi_coldtbl_work_buf_ptr;
extern void mix_tweak_word_pair_zero(void);
extern void vi_mode_record_setup(s16, s16, u16, u16, s32, s32, s32, s32, s32, s32, s32, void *, s32, s32);
extern void fb_display_mode_reinit_cycle(void);
extern void heap_tertiary_region_ptr_zero(void);
extern unsigned char g_heap_tertiary_inhibit_flag;
extern f32 matrix_identity_init();
extern unsigned char g_coldtbl_tex_state_alt_flag;
extern unsigned char g_coldtbl_clear_pass_en;
extern unsigned char dl_append_rect_arg_b;
extern unsigned char dl_append_rect_arg_a;
extern s32 render_state_cmd_operand_a;
extern s32 render_state_cmd_operand_b;
extern u32 g_vi_frame_delta_ticks;
extern f32 g_dl_tex_coord_scale;
extern void xform_rec_vec3_transform();
extern u8 g_dl_othermode_sel_flag;

void dl_parity_buffer_set_activate(void) {
    s32 paritySlotIdx;

    paritySlotIdx = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    g_dl_lane_head_ptr_slots[paritySlotIdx] = (s32) &g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity];
    dl_lane_a_chunk_head_ptrs[paritySlotIdx] = (s32) &dl_parity_pool_a_head_ptrs[coldtbl_ptr.dl_parity];
    dl_lane_b_chunk_head_ptrs[paritySlotIdx] = (s32) &dl_parity_pool_b_head_ptrs[coldtbl_ptr.dl_parity];
    g_dl_lane_tail_ptr_slots[paritySlotIdx] = (s32) &(&g_dl_parity_chunk_tails)[coldtbl_ptr.dl_parity];
    g_dl_pool_a_lane_tail_ptr_slots[paritySlotIdx] = (s32) &(&g_dl_parity_pool_a_tails)[coldtbl_ptr.dl_parity];
}

/* --- member 1: cblift_guarded_deref_host --- */


static __inline__ void dl_freelist_prepend_chain(DisplayListChunk *head) {
    if (head != 0) {
        DisplayListChunk *tail = head;
        s32 cnt = 1;
        while (tail->next != (F5Ptr32)0) {
            tail = F5_PTR(DisplayListChunk, tail->next);
            cnt++;
        }
        tail->next = dl_arena_freelist_pp;
        if (dl_arena_freelist_pp != (F5Ptr32)0) {
            F5_PTR(DisplayListChunk, dl_arena_freelist_pp)->prev = (F5Ptr32)(u32)tail;
        }
        dl_arena_freelist_pp = (F5Ptr32)(u32)head;
        head->prev = (F5Ptr32)0;
        dl_free_chunk_count_w += cnt;
    }
}

void cblift_guarded_deref_host(void) {
    u8 p;
    if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || ++dl_mutex_recursion_count == 1) {
        osRecvMesg(&resource_mgr_port, 0, 1);
        dl_mutex_recursion_count = 1;
        dl_mutex_owner_tcb_w = (u32)(F5_RUNNING_THREAD());
    }
    dl_freelist_prepend_chain((DisplayListChunk *)g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity]);
    dl_freelist_prepend_chain((DisplayListChunk *)dl_parity_pool_a_head_ptrs[coldtbl_ptr.dl_parity]);
    dl_freelist_prepend_chain((DisplayListChunk *)dl_parity_pool_b_head_ptrs[coldtbl_ptr.dl_parity]);
    p = coldtbl_ptr.dl_parity;
    g_dl_parity_chunk_heads[p] = dl_parity_pool_a_head_ptrs[p] = dl_parity_pool_b_head_ptrs[p] = 0;
    dl_parity_buffer_set_activate();
    if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || --dl_mutex_recursion_count == 0) {
        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */
        dl_mutex_owner_tcb_w = 0;
        __sync_synchronize();
        osSendMesg(&resource_mgr_port, 0, 0);
    }
}

/* --- member 2: dl_chunk_pop --- */


DisplayListChunk *dl_chunk_pop(void) {
    DisplayListChunk *c;

    if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || ++dl_mutex_recursion_count == 1) {
        osRecvMesg(&resource_mgr_port, 0, 1);
        dl_mutex_recursion_count = 1;
        dl_mutex_owner_tcb_w = (u32)(F5_RUNNING_THREAD());
    }
    c = F5_PTR(DisplayListChunk, dl_arena_freelist_pp);
    if (c == 0) {
        coldtbl_reclaim_one();
        c = F5_PTR(DisplayListChunk, dl_arena_freelist_pp);
    }
    if (c == 0) {
        c = F5_PTR(DisplayListChunk, 0x80000000u); /* [pc_port H12/T253] empty pop -> phys0 alias chunk (retail lw 0(0) tolerated) */
    }
    dl_arena_freelist_pp = F5_PTR(DisplayListChunk, dl_arena_freelist_pp ? dl_arena_freelist_pp : 0x80000000u)->next; /* [pc_port H12/T253] guest next@+0, phys0 alias when empty */
    if (dl_arena_freelist_pp != (F5Ptr32)0) {
        F5_PTR(DisplayListChunk, dl_arena_freelist_pp)->prev = (F5Ptr32)0;
    }
    dl_free_chunk_count_w--;
    if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || --dl_mutex_recursion_count == 0) {
        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */
        dl_mutex_owner_tcb_w = 0;
        __sync_synchronize();
        osSendMesg(&resource_mgr_port, 0, 0);
    }
    return c;
}

/* --- member 3: dl_inflight_batch_freelist_drain --- */


typedef struct InflightDlBatch {
    u32 next;
    u32 count;
    u32 list_a[64];
    u32 list_b[64];
} InflightDlBatch;


static __inline__ void dl_inflight_freelist_prepend_chain(DisplayListChunk *head) {
    if (head != 0) {
        DisplayListChunk *tail = head;
        s32 cnt = 1;
        while (tail->next != (F5Ptr32)0) {
            tail = F5_PTR(DisplayListChunk, tail->next);
            cnt++;
        }
        tail->next = dl_arena_freelist_pp;
        if (dl_arena_freelist_pp != (F5Ptr32)0) {
            F5_PTR(DisplayListChunk, dl_arena_freelist_pp)->prev = (F5Ptr32)(u32)tail;
        }
        dl_free_chunk_count_w += cnt;
        dl_arena_freelist_pp = (F5Ptr32)(u32)head;
        head->prev = (F5Ptr32)0;
    }
}

void dl_inflight_batch_freelist_drain(void) {
    InflightDlBatch *rec = (InflightDlBatch *)inflight_rec_list_head_pp;
    if (rec != 0) {
        if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || ++dl_mutex_recursion_count == 1) {
            osRecvMesg(&resource_mgr_port, 0, 1);
            dl_mutex_recursion_count = 1;
            dl_mutex_owner_tcb_w = (u32)(F5_RUNNING_THREAD());
        }
        while (rec != 0) {
            u32 i;
            for (i = 0; i < rec->count; i++) {
                dl_inflight_freelist_prepend_chain(F5_PTR(DisplayListChunk, rec->list_a[i]));
                dl_inflight_freelist_prepend_chain(F5_PTR(DisplayListChunk, rec->list_b[i]));
            }
            {
                InflightDlBatch *next = F5_PTR(InflightDlBatch, rec->next);
                heap_free(rec);
                rec = next;
            }
        }
        if ((void *)dl_mutex_owner_tcb_w != (void *)F5_RUNNING_THREAD() || --dl_mutex_recursion_count == 0) {
            dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */
            dl_mutex_owner_tcb_w = 0;
            __sync_synchronize();
            osSendMesg(&resource_mgr_port, 0, 0);
        }
        inflight_rec_list_tail_pp = 0;
        inflight_rec_list_head_pp = 0;
    }
}

/* --- member 4: desc_chunk_list_append --- */

typedef struct DescChunk
{
  u32 next;
  u32 count;
  u32 head_a_words[64];
  u32 head_b_words[64];
} DescChunk;

void desc_chunk_list_append(HobNode *descItemPtr)
{
  u32 secondDescWord;
  if (descItemPtr->flags & 0x10)
  {
    DescChunk *tail;
    u32 idx;
    coldtbl_instance_row_flush(&descItemPtr->u2c.slot.inst_slot_idx);
    descItemPtr->flags &= ~0x18U;
    if (inflight_rec_list_head_pp == 0)
    {
      DescChunk *c = heap_alloc(0x208, 0);
      inflight_rec_list_tail_pp = (u32)c;
      inflight_rec_list_head_pp = (u32)c;
      c->count = 0;
      c->next = 0;
    }
    if (((DescChunk *)inflight_rec_list_tail_pp)->count >= 0x40)
    {
      DescChunk *c = heap_alloc(0x208, 0);
      DescChunk *old = (DescChunk *)inflight_rec_list_tail_pp;
      inflight_rec_list_tail_pp = (u32)c;
      c->count = 0;
      old->next = (u32)c;
      c->next = 0;
    }
    tail = (DescChunk *)inflight_rec_list_tail_pp;
    idx = tail->count;
    tail->head_a_words[idx] = descItemPtr->opaque_chunk_head;
    secondDescWord = descItemPtr->xlu_chunk_head;
    tail->count = idx + 1;
    tail->head_b_words[idx] = secondDescWord;
  }
}

/* --- member 5: dl_second_ctx_chunk_append --- */

Gfx *dl_second_ctx_chunk_append(Gfx *entryGfxPtr) {
    s32 _lane;
    DisplayListChunk *_chunk;
    F5_PTR_CELL(DisplayListChunk) *_slot;
    Gfx *cmds;

    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    _chunk = dl_chunk_pop();
    if (F5_PTR_LOAD(dl_lane_a_chunk_head_ptrs[_lane], DisplayListChunk) == 0) {
        F5_PTR_STORE(dl_lane_a_chunk_head_ptrs[_lane], DisplayListChunk, _chunk);
        _chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_pool_a_lane_tail_ptr_slots[_lane], DisplayListChunk);
        _tail->next = (F5Ptr32)(u32)_chunk;
        _chunk->prev = (F5Ptr32)(u32)_tail;
    }
    cmds = _chunk->cmds;
    dl_chunk_cursor_p.ptr = (u32)cmds;
    _slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_pool_a_lane_tail_ptr_slots[_lane];
    _chunk->next = (F5Ptr32)0;
    dl_chunk_cursor_p.rem = 0x100;
    dl_chunk_cursor_p.stage_len = 0;
    dl_chunk_cursor_p.total = 0;
    F5_PTR_STORE(_slot, DisplayListChunk, _chunk);
    dl_chunk_cursor_p.mode = 0;
    {
        volatile Gfx *_g = (volatile Gfx *)entryGfxPtr;
        entryGfxPtr++;
        _g->words.dl_cmd_word = F5_G_SET_STREAM_ADDR;
        _g->words.dl_arg_word = (u32)(F5_PTR(Gfx, dl_chunk_cursor_p.ptr) - 1);
    }
    return entryGfxPtr;
}
/* --- member 6: dl_stream_chunk_copy --- */


void dl_stream_chunk_copy(void *pChunkData, u32 chunkLenWord, s32 flushModeWord) {
    s32 len;
    len = (chunkLenWord + 7) & 0x1F8;
    if (flushModeWord == 4) {
        goto do_flush;
    }
    {
        s32 flag = 0;
        if (flushModeWord == 1 || dl_chunk_cursor_p.mode == 1 || (dl_chunk_cursor_p.mode == 3 && flushModeWord == 2)) {
            flag = 1;
        }
        {
            s32 m = (dl_chunk_cursor_p.mode == 1) & (flushModeWord == 1);
            s32 inv = (m == 0);
            if (flag & -inv) {
                goto do_flush;
            }
        }
        if (dl_chunk_cursor_p.stage_buf == 0) {
            dl_chunk_cursor_p.stage_buf = (u32)heap_alloc(0x400, 0);
        }
        c_memcpy(F5_PTR(u8, dl_chunk_cursor_p.stage_buf) + dl_chunk_cursor_p.stage_len, pChunkData, len);
        dl_chunk_cursor_p.stage_len += len;
        return;
    }
do_flush:
    dl_chunk_cursor_p.total += len;
    dl_chunk_cursor_p.mode = flushModeWord;
    if (dl_chunk_cursor_p.rem == 0) {
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        DisplayListChunk *chunk = dl_chunk_pop();
        F5_PTR_CELL(DisplayListChunk) *slot;
        if (F5_PTR_LOAD(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = F5_PTR(DisplayListChunk, *F5_PTR(u32, g_dl_pool_a_lane_tail_ptr_slots[lane]));
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        slot = F5_PTR_LOAD(&g_dl_pool_a_lane_tail_ptr_slots[lane], F5_PTR_CELL(DisplayListChunk));
        dl_chunk_cursor_p.ptr = (u32)chunk->cmds;
        chunk->next = (F5Ptr32)0;
        dl_chunk_cursor_p.rem = 0x100;
        *(u32 *)slot = (u32)chunk;
    }
    if (dl_chunk_cursor_p.rem - len >= 0) {
        c_memcpy(F5_PTR(u8, dl_chunk_cursor_p.ptr), pChunkData, len);
        dl_chunk_cursor_p.rem -= len;
        dl_chunk_cursor_p.ptr += len;
    } else {
        s32 lane;
        DisplayListChunk *chunk;
        F5_PTR_CELL(DisplayListChunk) *slot;
        s32 r = dl_chunk_cursor_p.rem;
        c_memcpy(F5_PTR(u8, dl_chunk_cursor_p.ptr), pChunkData, r);
        pChunkData = &((u8 *)pChunkData)[dl_chunk_cursor_p.rem];
        len -= dl_chunk_cursor_p.rem;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = F5_PTR(DisplayListChunk, *F5_PTR(u32, g_dl_pool_a_lane_tail_ptr_slots[lane]));
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        slot = F5_PTR_LOAD(&g_dl_pool_a_lane_tail_ptr_slots[lane], F5_PTR_CELL(DisplayListChunk));
        chunk->next = (F5Ptr32)0;
        dl_chunk_cursor_p.ptr = (u32)chunk->cmds;
        *(u32 *)slot = (u32)chunk;
        c_memcpy(chunk->cmds, pChunkData, len);
        dl_chunk_cursor_p.rem = 0x100 - len;
        dl_chunk_cursor_p.ptr += len;
    }
    {
        len = dl_chunk_cursor_p.stage_len;
        if (len != 0) {
        s32 off;
        dl_chunk_cursor_p.stage_len = 0;
        off = 0;
        if (len > 0) {
            do {
                s32 chunk_sz = (len <= 0x100) ? len : 0x100;
                dl_stream_chunk_copy(F5_PTR(u8, dl_chunk_cursor_p.stage_buf) + off, chunk_sz, 4);
                len -= chunk_sz;
                off += chunk_sz;
                dl_chunk_cursor_p.mode = flushModeWord;
            } while (len > 0);
        }
        heap_free(F5_PTR(void, dl_chunk_cursor_p.stage_buf));
        dl_chunk_cursor_p.stage_buf = 0;
        }
    }
}

/* --- member 7: dl_group_open_vertex_hash_reserve --- */


#define DL_CHECK_WM(cur, wm) \
    if ((cur) >= *(wm)) { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        F5_PTR_CELL(DisplayListChunk) *_slot; \
        (cur)->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_tail_ptr_slots[_lane]; \
        (cur) = _chunk->cmds; \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, _chunk->cmds + 31); \
        F5_PTR_STORE(_slot, DisplayListChunk, _chunk); \
    }

Gfx *dl_group_open_vertex_hash_reserve(Gfx *pGfxCur, HobNode *pDispObj, F5_PTR_CELL(Gfx) *ppGfxWatermark) {
    if (pDispObj->flags & 0x100) {
        dl_cmd_cursor_b_pp.stride_half = 1;
    } else {
        dl_cmd_cursor_b_pp.stride_half = 0;
    }
    DL_CHECK_WM(pGfxCur, ppGfxWatermark);
    F5_PTR_STORE(&dl_cmd_cursor_b_pp.group_gfx, Gfx, pGfxCur);
    pGfxCur++;
    if (pDispObj->render_flags & 0x102) {
        DL_CHECK_WM(pGfxCur, ppGfxWatermark);
        dl_cmd_cursor_b_pp.tail_gfx = (u32)(pGfxCur);
        pGfxCur++;
        dl_cmd_cursor_b_pp.vtx_slot_mask = 0;
        dl_cmd_cursor_b_pp.has_tail = 1;
    } else {
        dl_cmd_cursor_b_pp.has_tail = 0;
    }
    dl_cmd_cursor_b_pp.vtx_count = 0;
    dl_cmd_cursor_b_pp.vtx_base = (u32)(dl_cmd_cursor_b_pp.vtx_buf);
    return pGfxCur;
}

/* --- member 8: dl_prim_group_flush --- */


void dl_prim_group_flush(void) {
    s32 stride = 8;

    if (dl_cmd_cursor_b_pp.stride_half != 0) {
        stride = 2;
    }
    dl_stream_chunk_copy((void *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base), stride * dl_cmd_cursor_b_pp.vtx_count, 1);
    {
        u32 n = (((dl_cmd_cursor_b_pp.vtx_count * (dl_cmd_cursor_b_pp.stride_half ? 2 : 8)) + 7) & 0x1F8) - 1;
        Gfx *_g = F5_PTR(Gfx, dl_cmd_cursor_b_pp.group_gfx);
        _g->words.dl_cmd_word = (0x01117000U | ((dl_cmd_cursor_b_pp.stride_half & 3) << 22)) |
                 ((dl_cmd_cursor_b_pp.vtx_count * (dl_cmd_cursor_b_pp.stride_half ? 2 : 8)) ? (n & 0xFF) : 0);
        _g->words.dl_arg_word = (u32)dl_cmd_cursor_b_pp.vtx_count << 24;
    }
    if (dl_cmd_cursor_b_pp.has_tail != 0) {
        *(u32 *)&F5_PTR_LOAD(&dl_cmd_cursor_b_pp.tail_gfx, Gfx)->words.dl_cmd_word = (dl_cmd_cursor_b_pp.vtx_slot_mask & 0xFFFFU) | 0x05000000U;
        F5_PTR_LOAD(&dl_cmd_cursor_b_pp.tail_gfx, Gfx)->words.dl_arg_word = (dl_cmd_cursor_b_pp.vtx_slot_mask & 0xFFFF0000U) | 0x18;
    }
    vtx_cache_gen_w++;
    if (vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
}


/* --- member 9: dl_vertex_slot_hash_lookup --- */


typedef struct 
{
  u32 w0;
  u32 w1;
} Vtx;

Gfx *dl_vertex_slot_hash_lookup(Gfx *pGfxCur, Vtx **pOutVtxPtrArr, u8 *pOutSlotIdxArr, u8 vertCountWord, u16 *pVertIdxArr, HobNode *pDispObj, F5_PTR_CELL(Gfx) *ppGfxEnd)
{
  u8 buf[64];
  u8 *bp = buf;
  u32 i;
  u8 k;
  u32 miss_cnt = 0;
  for (i = 0; i < vertCountWord; i++)
  {
    u16 idx = pVertIdxArr[i] & 0x7FFF;
    u8 slot = ((u8 *)tex_hash_tbl_pp)[idx];
    if ((dl_vertex_slot_hash_hash_entries[slot].gen == vtx_cache_gen_w) && (dl_vertex_slot_hash_hash_entries[slot].idx == idx))
    {
      bp[i] = slot;
    }
    else
    {
      bp[i] = 0xFF;
      miss_cnt++;
    }
  }

  if (((u8) miss_cnt) != 0)
  {
    s32 flushed;
    if ((32 - dl_cmd_cursor_b_pp.vtx_count) < ((u8) miss_cnt))
    {
      dl_prim_group_flush();
      pGfxCur = dl_group_open_vertex_hash_reserve(pGfxCur, pDispObj, ppGfxEnd);
      if (!(pDispObj->flags & 0x100000))
      {
        pGfxCur = othermode_flag22e_assign_wrapper(pGfxCur, pDispObj, ppGfxEnd);
      }
      flushed = 1;
    } else {
      flushed = 0;
    }
    for (k = 0; k < vertCountWord; k++)
    {
      if ((buf[k] == 0xFF) || flushed)
      {
        u16 *ep = &pVertIdxArr[k];
        u16 idx = *ep & 0x7FFF;
        u8 s = dl_cmd_cursor_b_pp.vtx_count;
        ((u8 *)tex_hash_tbl_pp)[idx] = s;
        dl_vertex_slot_hash_hash_entries[s].idx = idx;
        dl_vertex_slot_hash_hash_entries[s].gen = vtx_cache_gen_w;
        pOutVtxPtrArr[k] = &F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base)[s];
        pOutSlotIdxArr[k] = s;
        if (*ep & 0x8000)
        {
          dl_cmd_cursor_b_pp.vtx_slot_mask |= 1 << dl_cmd_cursor_b_pp.vtx_count;
        }
        dl_cmd_cursor_b_pp.vtx_count++;
      }
      else
      {
        pOutSlotIdxArr[k] = buf[k];
        pOutVtxPtrArr[k] = &F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base)[buf[k]];
      }
    }

  }
  else
  {
    for (k = 0; k < vertCountWord; k++)
    {
      pOutSlotIdxArr[k] = buf[k];
      pOutVtxPtrArr[k] = &F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base)[buf[k]];
    }

  }
  return pGfxCur;
}

/* --- member 10: dl_group_open_both_ctx --- */


Gfx *dl_group_open_both_ctx(Gfx *pGfxCur) {
    s32 lane;
    DisplayListChunk *chunk;
    F5_PTR_CELL(DisplayListChunk) *slot;

    { F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
    DL_CHECK_WM(pGfxCur, wm);
    }
    F5_PTR_STORE(&dl_cmd_cursor_b_pp.group_gfx, Gfx, pGfxCur);
    pGfxCur++;
    dl_cmd_cursor_b_pp.vtx_count = 0;
    dl_cmd_cursor_b_pp.has_tail = 0;

    lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    chunk = dl_chunk_pop();
    if (F5_PTR_LOAD(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk) == 0) {
        F5_PTR_STORE(dl_lane_a_chunk_head_ptrs[lane], DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_pool_a_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_pool_a_lane_tail_ptr_slots[lane];
    chunk->next = (F5Ptr32)0;
    {
        Gfx *p = chunk->cmds;
        dl_cmd_cursor_b_pp.vtx_base = (u32)(p);
    }
    *(u32 *)slot = (u32)chunk;
    return pGfxCur;
}

/* --- member 11: dl_cmd_append --- */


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


#define DL_CHECK_N(n) \
    { \
        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + (n) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
            Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx); \
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark; \
            s32 _lane; \
            DisplayListChunk *_chunk; \
            _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
            _cur->words.dl_arg_word = 0; \
            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
            _chunk = dl_chunk_pop(); \
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
                _chunk->prev = (F5Ptr32)0; \
            } else { \
                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx); \
                _tail->next = (F5Ptr32)(u32)_chunk; \
                _chunk->prev = (F5Ptr32)(u32)_tail; \
            } \
            _chunk->next = (F5Ptr32)0; \
            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]); \
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *)_chunk); \
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds); \
        } \
    }

#define PACK_RGBA5551(r, g, b) \
    ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E))

void dl_cmd_append(u8 do_pass1, u8 do_pass0) {
    RectCmd fallback[5];
    s32 custom_color;
    s32 pass;
    RectCmd *cmds;

    cmds = (RectCmd *)ushort_tbl_p;
    if (cmds == 0) {
        cmds = fallback;
        fallback[0].flags = 0x83;
        fallback[0].x0 = rec_edge_lo_a;
        fallback[0].y0 = rec_span_lo_b;
        fallback[0].x1 = rec_edge_hi_a;
        fallback[0].y1 = rec_span_hi_b;
    }

    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = G_RDPPIPESYNC;
        p->words.dl_arg_word = 0;
    }
    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = F5_G_SOML_RENDERMODE;
        p->words.dl_arg_word = 0x0F0A4000U;
    }
    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = F5_G_SOMH_CYCLETYPE;
        p->words.dl_arg_word = 0x00300000U;
    }

    custom_color = 0;
    for (pass = 0; pass < 2; pass++) {
        RectCmd *cmd = cmds;
        if (pass == 0) {
            if (do_pass0 == 0) {
                continue;
            }
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_SETCIMG_RGBA16 | ((coldtbl_ptr.w - 1) & 0xFFF);
                p->words.dl_arg_word = coldtbl_ptr.seg_base;
            }
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = G_SETFILLCOLOR;
                p->words.dl_arg_word = F5_FILL_DEPTH_FAR;
            }
        } else {
            if (do_pass1 == 0) {
                continue;
            }
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = G_RDPPIPESYNC;
                p->words.dl_arg_word = 0;
            }
            DL_CHECK_N(0);
            g_dl_fb_patch_cmd_ptrs[g_dl_fb_patch_cmd_count++] = (u32)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_SETCIMG_RGBA16 | ((coldtbl_ptr.w - 1) & 0xFFF);
                p->words.dl_arg_word = 0;
            }
            if (!(cmds->flags & 4)) {
                u32 c;
                DL_CHECK_N(0);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = G_SETFILLCOLOR;
                    c = PACK_RGBA5551(coldtbl_ptr.fill_r, coldtbl_ptr.fill_g, coldtbl_ptr.fill_b);
                    p->words.dl_arg_word = ((c | 1) << 16) | (c | 1);
                }
            }
        }

        for (;; cmd++) {
            if ((cmd->flags >> pass) & 1) {
                u16 x0, y0, x1, y1;
                if (pass == 1) {
                    if (cmd->flags & 4) {
                        u32 c;
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETFILLCOLOR;
                            custom_color = 1;
                            c = PACK_RGBA5551(cmd->r, cmd->g, cmd->b);
                            p->words.dl_arg_word = ((c | 1) << 16) | (c | 1);
                        }
                    } else if (custom_color != 0) {
                        u32 c;
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETFILLCOLOR;
                            custom_color = 0;
                            c = PACK_RGBA5551(coldtbl_ptr.fill_r, coldtbl_ptr.fill_g, coldtbl_ptr.fill_b);
                            p->words.dl_arg_word = ((c | 1) << 16) | (c | 1);
                        }
                    }
                }
                x0 = (rec_edge_lo_a < cmd->x0) ? cmd->x0 : rec_edge_lo_a;
                y0 = (rec_span_lo_b < cmd->y0) ? cmd->y0 : rec_span_lo_b;
                x1 = (cmd->x1 < rec_edge_hi_a) ? cmd->x1 : rec_edge_hi_a;
                y1 = (cmd->y1 < rec_span_hi_b) ? cmd->y1 : rec_span_hi_b;
                DL_CHECK_N(1);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = 0;
                    p->words.dl_arg_word = 0;
                }
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = G_FILLRECT | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2);
                    p->words.dl_arg_word = ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2);
                }
            }
            if (cmd->flags & 0x80) {
                break;
            }
        }
    }

    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = G_RDPPIPESYNC;
        p->words.dl_arg_word = 0;
    }
}
/* --- member 12: frame_bucket_splicer --- */


#define DL_REFILL(wm, cur) \
    { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        (cur)->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, &_chunk->cmds[31]); \
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *)_chunk); \
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds); \
    }

#define DL_CHECK_N_WM(n) \
    { \
        F5_PTR_CELL(Gfx) *_wm; \
        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + (n) >= F5_PTR_LOAD((_wm = &dl_capacity_watermark), Gfx)) { \
            DL_REFILL(_wm, F5_PTR_GET(dl_write_cursor_ptr, Gfx)); \
        } \
    }

#define DL_EMIT_AND_CHECK(w0_expr, w1_expr, n) \
    { \
        Gfx *_cur = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx); \
        _cur->words.dl_cmd_word = (w0_expr); \
        _cur->words.dl_arg_word = (w1_expr); \
        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + (n) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark; \
            DL_REFILL(_wm, F5_PTR_GET(dl_write_cursor_ptr, Gfx)); \
        } \
    }

void frame_bucket_splicer(void) {
    Gfx *p;
    if (rect_supply_tbl_pp == 0) {
        return;
    }
    DL_CHECK_N_WM(0);
    DL_EMIT_AND_CHECK(G_RDPPIPESYNC, 0, 0);
    DL_EMIT_AND_CHECK(F5_G_SOML_RENDERMODE, 0x0F0A4000U, 0);
    DL_EMIT_AND_CHECK(F5_G_SOMH_CYCLETYPE, 0x00300000U, 0);
    DL_EMIT_AND_CHECK(G_SETFILLCOLOR, 0x00010001U, 1);
    {
        Gfx *_p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        _p->words.dl_cmd_word = 0;
        _p->words.dl_arg_word = 0;
    }
    DL_EMIT_AND_CHECK(G_FILLRECT | (((coldtbl_ptr.w - 1) & 0x3FF) << 14) | ((rect_supply_tbl_pp & 0x3FF) << 2), 0, 1);
    {
        Gfx *_p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        _p->words.dl_cmd_word = 0;
        _p->words.dl_arg_word = 0;
    }
    {
        Gfx *_p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        _p->words.dl_cmd_word = G_FILLRECT | (((coldtbl_ptr.w - 1) & 0x3FF) << 14) | (((coldtbl_ptr.h - 1) & 0x3FF) << 2);
        _p->words.dl_arg_word = ((coldtbl_ptr.h - rect_supply_tbl_pp) & 0x3FF) << 2;
    }
}
/* --- member 13: ring_cursor_zeroer --- */


void ring_cursor_zeroer(void) {
    rec_edge_lo_a = 0;
    coldtbl_ptr.owner_thread = F5_RUNNING_THREAD();
    rec_span_lo_b = 0;
    dl_cursor_snapshot = 0;
    rec_edge_hi_a = coldtbl_ptr.w - 1;
    rec_span_hi_b = coldtbl_ptr.h - 1;
    cblift_guarded_deref_host();
    ring_write_cursor = (u32)coldtbl_ptr.u78_view.dl_parity_ptr[coldtbl_ptr.dl_parity];
    child_link_cursor = (u32)g_dl_child_link_bufs[coldtbl_ptr.dl_parity];
    child_link_ring_count = 0;
    dl_segment_count = 0;
    stamp_index = 0;
    g_dl_renderer_table_cursor = 0;
    child_link_frame_count = 0;
    frame_seg_counter = 0;
    mem_zero_dcache(g_dl_seg_buckets, 0x600);
    g_dl_fb_patch_cmd_count = 0;
    g_dl_segment_stack_count = 0;
    g_dl_xform_rec_counter.w = 0;
    g_dl_saved_xform_parent = -1;
    te4_state_cell_p = -1;
    tier0_bucket_ptr.ptr = 0;
    coldtbl_age_pump();
}

/* --- member 14: dl_frame_consume --- */


typedef struct StampNode {
    u32 next;
    u32 dl_start_addr;
    u32 mtx_a;
    u32 mtx_b;
    u32 desc;
} StampNode;


void dl_frame_consume(void) {
    s32 lane;
    DisplayListChunk *chunk;
    u8 state_a;
    u8 state_b;
    u8 state_c;
    s32 seg_idx;
    s32 bucket_idx;

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
        Gfx *cmds;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], Gfx);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], Gfx, (Gfx *)chunk);
        cmds = chunk->cmds;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, cmds);
    }

    {
        Gfx *snap = (Gfx *)dl_cursor_snapshot;
        if (snap != 0) {
            snap->words.dl_cmd_word = F5_G_DL_BRANCH;
            snap->words.dl_arg_word = (u32)chunk;
        } else {
            Gfx *cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
            dl_cursor_snapshot_w = (u32)cur;
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, cur + 1);
            cur->words.dl_cmd_word = F5_G_DL_CALL;
            cur->words.dl_arg_word = (u32)dl_frame_consume_ptr_value;
        }
    }

    mtx_slot_cache_b_w = 0xFFFFFFFFU;
    mtx_slot_cache_a_w = 0xFFFFFFFFU;
    seg_idx = 0;
    state_c = 0;
    if (dl_segment_count > 0) {
        do {
            s32 rec_idx;
            s32 inner_idx;
            u16 bound;

            rec_idx = dl_seg_record_table[seg_idx].rec_start;
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_G_DL_CALL;
                p->words.dl_arg_word = s_pc_dl_seg_records[rec_idx].dl_start_addr - 8;
            }

            inner_idx = dl_seg_record_table[seg_idx].a_start;
            rec_idx++;
            if (inner_idx < dl_seg_record_table[seg_idx].a_end) {
                do {
                    DL_CHECK_N(0);
                    {
                        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                        p->words.dl_cmd_word = F5_G_DL_CALL;
                        p->words.dl_arg_word = s_pc_dl_renderer_table[inner_idx] - 8;
                    }
                    inner_idx++;
                } while ((s32)inner_idx < (s32)dl_seg_record_table[seg_idx].a_end);
            }

            state_b = 0;
            state_a = 0;
            if (rec_idx < dl_seg_record_table[seg_idx].rec_end) {
                do {
                    if (!(F5_PTR(SegDesc, s_pc_dl_seg_records[rec_idx].desc)->render_flags & 0x10)) {
                        dl_record_subwalk(rec_idx, &state_a, &state_b, &state_c);
                    }
                    bound = dl_seg_record_table[seg_idx].rec_end;
                    rec_idx++;
                } while ((s32)rec_idx < (s32)bound);
            }

            {
                rec_idx = 63;
                do {
                    StampNode *node = F5_PTR(StampNode, g_dl_seg_buckets[seg_idx].opaque[rec_idx]);
                    bucket_idx = rec_idx - 1;
                if (node != 0) {
                    do {
                    SegDesc *desc;
                    if (node->mtx_a != 0 && node->mtx_a != mtx_slot_cache_a_w) {
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_MOVEMEM_MTX_MAIN;
                            mtx_slot_cache_a_w = node->mtx_a;
                            p->words.dl_arg_word = mtx_slot_cache_a_w & 0xFFFFFF;
                        }
                    }
                    if (node->mtx_b != 0 && node->mtx_b != mtx_slot_cache_b_w) {
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_MOVEMEM_MTX_SEC;
                            mtx_slot_cache_b_w = node->mtx_b;
                            p->words.dl_arg_word = mtx_slot_cache_b_w & 0xFFFFFF;
                        }
                    }
                    desc = F5_PTR(SegDesc, node->desc);
                    if (desc->render_flags & 0x1000) {
                        if (state_a == 0) {
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_MW_VTX_OFF_XY;
                                p->words.dl_arg_word = (rsp_current_matrix_coeff_words[0] << 16) | (u16)rsp_current_matrix_coeff_words[1];
                            }
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_MW_VTX_OFF_Z;
                                p->words.dl_arg_word = rsp_current_matrix_coeff_words[2] << 16;
                            }
                            state_a = 1;
                        }
                        if (!(desc->render_flags & 0x1000)) {
                            goto clear_a;
                        }
                    } else {
clear_a:
                        if (state_a != 0) {
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_MW_VTX_OFF_XY;
                                p->words.dl_arg_word = 0;
                            }
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = F5_MW_VTX_OFF_Z;
                                p->words.dl_arg_word = 0;
                            }
                            state_a = 0;
                        }
                    }

                    if (desc->scissor_rect != 0) {
                        /* [pc_port] Bypass per-sector portal scissor in widescreen/high-FPS:
                         * sector_frustum_dl writes NDC rects in 16:9 space, which dl_scissor_state_cmd_emit
                         * maps into 4:3 N64 pixels; RT64 only expands full-width scissors to 16:9, so
                         * sub-width portal rects get clamped to 4:3 (chopping off floor/wall sectors on
                         * the left/right edges at certain camera angles) and lag 120 FPS interpolation.
                         * Signal Naboo DMEM 0x120=1 so opaque sector draws enable Z_CMP=1 (since Factor 5
                         * relies on portal scissors + Z_CMP=0 on N64) to prevent behind-wall/under-floor
                         * sectors from painting over foreground geometry.
                         * When bypass is active and state_b is already 1, skip redundant re-emits so
                         * dl_segment_addr_stack (256 entries) never overflows on deep sector lists. */
                        int bypass = (pc_physics_fps_mode() >= 60 || pc_max_fps_cap() > pc_physics_fps_mode() || pc_widescreen_enabled());
                        if (!bypass || state_b == 0) {
                            u32 sr = bypass ? (u32)&g_dl_default_scissor_rect : desc->scissor_rect;
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), sr));
                            if (bypass) {
                                DL_CHECK_N(0);
                                {
                                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                    p->words.dl_cmd_word = 0xBC000120U;
                                    p->words.dl_arg_word = 1;
                                }
                            }
                            state_b = 1;
                        }
                    } else if (state_b != 0) {
                        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u32)&g_dl_default_scissor_rect));
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = 0xBC000120U;
                            p->words.dl_arg_word = 0;
                        }
                        state_b = 0;
                    }

                    DL_CHECK_N(1);
                    if (desc->render_flags & 1) {
                        Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                        p[0].words.dl_cmd_word = F5_MW_COLOR_MOD_EVEN;
                        p[0].words.dl_arg_word = (desc->color_r << 24) | (desc->color_g << 16) | (desc->color_b << 8) | desc->color_a;
                        p[1].words.dl_cmd_word = F5_MW_COLOR_MOD_ODD;
                        p[1].words.dl_arg_word = (desc->color_r << 24) | (desc->color_g << 16) | (desc->color_b << 8) | desc->color_a;
                    } else {
                        Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                        p[0].words.dl_cmd_word = F5_MW_COLOR_MOD_EVEN;
                        p[0].words.dl_arg_word = 0xFFFFFFFFU;
                        p[1].words.dl_cmd_word = F5_MW_COLOR_MOD_ODD;
                        p[1].words.dl_arg_word = 0xFFFFFFFFU;
                    }
                    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 2);
                    DL_CHECK_N(0);

                    if ((desc->render_flags & 0x10) && coldtbl_ptr.alt_othermode_en != 0) {
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETENVCOLOR;
                            p->words.dl_arg_word = desc->color_a | 0xFFFFFF00U;
                        }
                    } else if (desc->render_flags & 0x400) {
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETENVCOLOR;
                            p->words.dl_arg_word = (desc->alpha_byte << 24) | (desc->alpha_byte << 16) | (desc->alpha_byte << 8) | 0xFF;
                        }
                    } else {
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = G_SETENVCOLOR;
                            p->words.dl_arg_word = 0xFFFFFFFFU;
                        }
                    }

                    if (!(desc->flags & 0x100000)) {
                        if (!(desc->render_flags & 8)) {
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, seal_tail_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), desc));
                        } else {
                            DL_CHECK_N(0);
                            {
                                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                p->words.dl_cmd_word = 0x013B0000U;
                                p->words.dl_arg_word = G_SETCIMG;
                            }
                        }
                    }

                    DL_CHECK_N(0);
                    {
                        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                        p->words.dl_cmd_word = F5_G_DL_CALL;
                        p->words.dl_arg_word = node->dl_start_addr - 8;
                    }

                    node = F5_PTR(StampNode, node->next);
                    } while (node != 0);
                }
                    rec_idx = bucket_idx;
                } while (rec_idx >= 0);
            }

            rec_idx = dl_seg_record_table[seg_idx].rec_start + 1;
            if (rec_idx < dl_seg_record_table[seg_idx].rec_end) {
                do {
                    if (F5_PTR(SegDesc, s_pc_dl_seg_records[rec_idx].desc)->render_flags & 0x10) {
                        dl_record_subwalk(rec_idx, &state_a, &state_b, &state_c);
                    }
                    rec_idx++;
                } while ((s32)rec_idx < (s32)dl_seg_record_table[seg_idx].rec_end);
            }

            if (state_b != 0) {
                F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u32)&g_dl_default_scissor_rect));
                DL_CHECK_N(0);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = 0xBC000120U;
                    p->words.dl_arg_word = 0;
                }
            }
            if (state_c != 0) {
                DL_CHECK_N(0);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = F5_MW_OTHERMODE_COND;
                    p->words.dl_arg_word = 0;
                }
            }

            inner_idx = dl_seg_record_table[seg_idx].b_start;
            if (inner_idx < dl_seg_record_table[seg_idx].b_end) {
                do {
                    DL_CHECK_N(0);
                    {
                        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                        p->words.dl_cmd_word = F5_G_DL_CALL;
                        p->words.dl_arg_word = s_pc_dl_renderer_table[inner_idx] - 8;
                    }
                    inner_idx++;
                } while ((s32)inner_idx < (s32)dl_seg_record_table[seg_idx].b_end);
            }

            {
                rec_idx = 31;
                do {
                    StampNode *node = F5_PTR(StampNode, g_dl_seg_buckets[seg_idx].xlu[rec_idx]);
                    bucket_idx = rec_idx - 1;
                if (node != 0) {
                    do {
                        DL_CHECK_N(0);
                        {
                            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                            p->words.dl_cmd_word = F5_G_DL_CALL;
                            p->words.dl_arg_word = node->dl_start_addr - 8;
                        }
                        node = F5_PTR(StampNode, node->next);
                    } while (node != 0);
                }
                    rec_idx = bucket_idx;
                } while (rec_idx >= 0);
            }

            seg_idx++;
        } while (seg_idx < dl_segment_count);
    }

    DL_CHECK_N(0);
    dl_cursor_snapshot = (u32)F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
}
/* --- member 15: dl_record_subwalk --- */


void dl_record_subwalk(s32 rec_idx, u8 *state_a, u8 *state_b, u8 *state_c) {
    SegDesc *desc;

    if (s_pc_dl_seg_records[rec_idx].mtx_a != 0 && mtx_slot_cache_a_w != s_pc_dl_seg_records[rec_idx].mtx_a) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MOVEMEM_MTX_MAIN;
            mtx_slot_cache_a_w = s_pc_dl_seg_records[rec_idx].mtx_a;
            p->words.dl_arg_word = mtx_slot_cache_a_w & 0xFFFFFF;
        }
    }

    if (s_pc_dl_seg_records[rec_idx].mtx_b != 0 && mtx_slot_cache_b_w != s_pc_dl_seg_records[rec_idx].mtx_b) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_G_MOVEMEM_MTX_SEC;
            mtx_slot_cache_b_w = s_pc_dl_seg_records[rec_idx].mtx_b;
            p->words.dl_arg_word = mtx_slot_cache_b_w & 0xFFFFFF;
        }
    }

    desc = F5_PTR(SegDesc, s_pc_dl_seg_records[rec_idx].desc);
    if ((desc->render_flags & 0x1000) && *state_a == 0) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_MW_VTX_OFF_XY;
            p->words.dl_arg_word = (rsp_current_matrix_coeff_words[0] << 16) | (u16)rsp_current_matrix_coeff_words[1];
        }
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_MW_VTX_OFF_Z;
            p->words.dl_arg_word = rsp_current_matrix_coeff_words[2] << 16;
        }
        *state_a = 1;
    }
    if (!(desc->render_flags & 0x1000) && *state_a != 0) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_MW_VTX_OFF_XY;
            p->words.dl_arg_word = 0;
        }
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_MW_VTX_OFF_Z;
            p->words.dl_arg_word = 0;
        }
        *state_a = 0;
    }

    if (desc->scissor_rect != 0) {
        int bypass = (pc_physics_fps_mode() >= 60 || pc_max_fps_cap() > pc_physics_fps_mode() || pc_widescreen_enabled());
        if (!bypass || *state_b == 0) {
            u32 sr = bypass ? (u32)&g_dl_default_scissor_rect : desc->scissor_rect;
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), sr));
            if (bypass) {
                DL_CHECK_N(0);
                {
                    Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    p->words.dl_cmd_word = 0xBC000120U;
                    p->words.dl_arg_word = 1;
                }
            }
            *state_b = 1;
        }
    } else if (*state_b != 0) {
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u32)&g_dl_default_scissor_rect));
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = 0xBC000120U;
            p->words.dl_arg_word = 0;
        }
        *state_b = 0;
    }

    DL_CHECK_N(1);
    if (desc->render_flags & 1) {
        Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        p[0].words.dl_cmd_word = F5_MW_COLOR_MOD_EVEN;
        p[0].words.dl_arg_word = (desc->color_r << 24) | (desc->color_g << 16) | (desc->color_b << 8) | desc->color_a;
        p[1].words.dl_cmd_word = F5_MW_COLOR_MOD_ODD;
        p[1].words.dl_arg_word = (desc->color_r << 24) | (desc->color_g << 16) | (desc->color_b << 8) | desc->color_a;
    } else {
        Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        p[0].words.dl_cmd_word = F5_MW_COLOR_MOD_EVEN;
        p[0].words.dl_arg_word = 0xFFFFFFFFU;
        p[1].words.dl_cmd_word = F5_MW_COLOR_MOD_ODD;
        p[1].words.dl_arg_word = 0xFFFFFFFFU;
    }
    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 2);
    DL_CHECK_N(0);

    if (desc->render_flags & 0x400) {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = G_SETENVCOLOR;
        p->words.dl_arg_word = (desc->alpha_byte << 24) | (desc->alpha_byte << 16) | (desc->alpha_byte << 8) | desc->color_a;
    } else {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = G_SETENVCOLOR;
        p->words.dl_arg_word = 0xFF;
    }

    if (desc->render_flags & 0x10) {
        if (*state_c == 0) {
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = F5_MW_OTHERMODE_COND;
                p->words.dl_arg_word = 1;
            }
            *state_c = 1;
        }
        if (coldtbl_ptr.alt_othermode_en != 0) {
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = G_SETFOGCOLOR;
                p->words.dl_arg_word = (coldtbl_ptr.color_rgb[0] << 24) | (coldtbl_ptr.color_rgb[1] << 16) | (coldtbl_ptr.color_rgb[2] << 8) | desc->color_a;
            }
        }
    } else if (*state_c != 0) {
        DL_CHECK_N(0);
        {
            Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            p->words.dl_cmd_word = F5_MW_OTHERMODE_COND;
            p->words.dl_arg_word = 0;
        }
        *state_c = 0;
    }

    if (!(desc->flags & 0x100000)) {
        if (!(desc->render_flags & 8)) {
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, seal_tail_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), desc));
        } else {
            DL_CHECK_N(0);
            {
                Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                p->words.dl_cmd_word = 0x013B0000U;
                p->words.dl_arg_word = G_SETCIMG;
            }
        }
    }

    DL_CHECK_N(0);
    {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = F5_G_DL_CALL;
        p->words.dl_arg_word = s_pc_dl_seg_records[rec_idx].dl_start_addr - 8;
    }
}
/* --- member 16: dl_frame_seal --- */

typedef struct GfxDlFrameSeal {
    u32 dl_cmd_word;
    u32 dl_arg_word;
} GfxDlFrameSeal;


typedef struct DisplayListChunkDlFrameSeal {
    u32 next;
    u32 prev;
    GfxDlFrameSeal cmds[31];
} DisplayListChunkDlFrameSeal;


void dl_frame_seal(void) {
    F5_PTR_CELL(GfxDlFrameSeal) *wm;
    GfxDlFrameSeal *p;
    g_pc_frame_tick++;
    g_pc_cam_pass_idx = 0U;
    dl_frame_consume();
    F5_PTR_STORE(&dl_write_cursor_ptr, GfxDlFrameSeal, (GfxDlFrameSeal *)dl_cursor_snapshot);
    frame_bucket_splicer();
    wm = (F5_PTR_CELL(GfxDlFrameSeal) *)&dl_capacity_watermark;
    if (F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal) >= F5_PTR_LOAD(wm, GfxDlFrameSeal)) {
        GfxDlFrameSeal *cur = F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal);
        s32 lane;
        DisplayListChunkDlFrameSeal *chunk;
        cur->dl_cmd_word = F5_G_JUMP_CHUNK;
        cur->dl_arg_word = 0;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunkDlFrameSeal) == 0) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunkDlFrameSeal, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunkDlFrameSeal *tail = (DisplayListChunkDlFrameSeal *)F5_PTR_LOAD(F5_PTR_LOAD(&g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(GfxDlFrameSeal)), GfxDlFrameSeal);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, GfxDlFrameSeal, &chunk->cmds[31]);
        F5_PTR_STORE(F5_PTR_LOAD(&g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(GfxDlFrameSeal)), GfxDlFrameSeal, (GfxDlFrameSeal *)chunk);
        F5_PTR_STORE(&dl_write_cursor_ptr, GfxDlFrameSeal, chunk->cmds);
    }
    p = F5_PTR_FIELD_POSTINC(dl_write_cursor_ptr, GfxDlFrameSeal);
    p->dl_cmd_word = G_RDPFULLSYNC;
    p->dl_arg_word = 0;
    F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal)->dl_cmd_word = G_ENDDL;
    F5_PTR_LOAD(&dl_write_cursor_ptr, GfxDlFrameSeal)->dl_arg_word = 0;
}

/* --- member 17: present_barrier_and_frame_record_drain --- */


void present_barrier_and_frame_record_drain(void)
{
  s32 i;
  if (coldtbl_ptr.rsp_done_msg_pending != 0)
  {
    osRecvMesg(&present_barrier_and_frame_record_drain_msgq, 0, 1);
    coldtbl_ptr.rsp_done_msg_pending = 0;
  }
  present_head_barrier();
  if (coldtbl_ptr.park_msg_pending != 0)
  {
    osRecvMesg(&present_barrier_msgq, 0, 1);
    coldtbl_ptr.park_msg_pending = 0;
  }
  frame_record_table_scan(0xFF);
  do
  {
    dc0_lock_round();
    i = 0;
    vi_mutex_acquire();
    for (i = 0; i < vi_frame_record_table.count; i++)
    {
      unsigned short cur = vi_frame_record_table.states[i];
      if ((cur != 0) && (cur != 5))
      {
        break;
      }
    }

    sync_release_pair_post_b();
    if (i == vi_frame_record_table.count)
    {
      coldtbl_ptr.dc0_retry_flag = 0;
      break;
    }
  }
  while (1);
}

/* --- member 18: frame_post_seal_gc --- */


void frame_post_seal_gc(u8 mode) {
    u8 msg_b;
    if (coldtbl_ptr.rsp_done_msg_pending != 0) {
        osRecvMesg(((u8 *)(&present_barrier_and_frame_record_drain_msgq)), 0, 1);
    }
    present_head_barrier();
    dl_inflight_batch_freelist_drain();
    if (scene_seal_handle_p != 0) {
        F5_CALL_VOID_FN(scene_seal_handle_p);
    }
    msg_b = coldtbl_ptr.park_msg_pending;
    if (g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity] != 0) {
        if (msg_b != 0) {
            osRecvMesg(((u8 *)(&present_barrier_msgq)), 0, 1);
        }
        frame_record_table_scan(mode);
        coldtbl_ptr.sealed_frame_pending = 1;
    } else {
        coldtbl_ptr.park_msg_pending = coldtbl_ptr.rsp_done_msg_pending = 0;
        frame_record_table_scan(mode);
    }
    while (g_vi_reset_halt_flag != 0) {
    }
    coldtbl_ptr.dl_parity ^= 1;
    dl_vertex_slot_hash_hash_entries[g_dl_vtx_hash_gc_cursor++].gen = 0;
    if (g_dl_vtx_hash_gc_cursor >= 0x20) {
        g_dl_vtx_hash_gc_cursor = 0;
    }
}

/* --- member 19: scene_node_meshpart_xform_walk --- */

typedef struct Mtx64 {
    u8 raw[0x40];
} Mtx64;


typedef struct XformSceneNode {
    u32 sibling;
    u32 child;
    u32 part_head;
} XformSceneNode;


static s32 g_pc_seg_split_active = 0;
static u32 g_pc_seg_cam_slot = 0;
static f32 g_pc_world_stack[32][12];
static s32 g_pc_world_depth = 0;

static inline u32 pc_mix_naboo_mtx_id(u32 seg, u32 key) {
    u32 h = key ^ ((seg + 1U) * 0x9E3779B1U);
    h ^= h >> 16;
    h *= 0x85EBCA6BU;
    h ^= h >> 13;
    h *= 0xC2B2AE35U;
    h ^= h >> 16;
    if (h == 0U || h >= 0xFFFFFFFEU) {
        h = 1U;
    }
    return h;
}

static void pc_mtx4x3_to_model16(const f32 *w, f32 out[16]) {
    s32 row;
    for (row = 0; row < 3; row++) {
        out[row * 4 + 0] = w[0 * 3 + row];
        out[row * 4 + 1] = w[1 * 3 + row];
        out[row * 4 + 2] = w[2 * 3 + row];
        out[row * 4 + 3] = 0.0f;
    }
    out[12] = 256.0f * w[9];
    out[13] = 256.0f * w[10];
    out[14] = 256.0f * w[11];
    out[15] = 1.0f;
}

static s32 pc_is_identity_3x3(const f32 *m) {
    s32 r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            f32 d = m[r * 3 + c] - ((r == c) ? 1.0f : 0.0f);
            if (d < 0.0f) {
                d = -d;
            }
            if (d > 1e-4f) {
                return 0;
            }
        }
    }
    return 1;
}

static void pc_build_cam_view_proj(const f32 *v, const f32 p[4][4], f32 outV[16], f32 outP[16]) {
    s32 i;
    for (i = 0; i < 3; i++) {
        outV[i * 4 + 0] =  v[0 * 3 + i];
        outV[i * 4 + 1] = -v[1 * 3 + i];
        outV[i * 4 + 2] = -v[2 * 3 + i];
        outV[i * 4 + 3] =  0.0f;
    }
    outV[12] =  256.0f * v[9];
    outV[13] = -256.0f * v[10];
    outV[14] = -256.0f * v[11];
    outV[15] =  1.0f;

    for (i = 0; i < 16; i++) {
        outP[i] = 0.0f;
    }
    outP[0]  =  p[0][0];
    outP[5]  =  p[1][1];
    outP[10] = -p[2][2];
    outP[11] = -1.0f;
    outP[14] =  256.0f * p[2][3];
}

/* [pc_port] Per-meshpart world-position discontinuity tracker for 120+ FPS
 * RT64 transform interpolation. Actors/props that teleport or reappear after
 * a visibility gap reuse the same part_pp address. Bumping a generation
 * counter mixed into the RT64 transform ID on any large position jump or
 * multi-frame visibility gap prevents RT64 from interpolating objects across
 * cuts or warps. */
typedef struct {
    u32 key;
    u32 frame_seq;
    u32 gen;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    u8 has_vel;
} PcXformHistEntry;

#define PC_XFORM_HIST_SIZE 1024U
#define PC_XFORM_HIST_MASK (PC_XFORM_HIST_SIZE - 1U)

static PcXformHistEntry g_pc_xform_hist[PC_XFORM_HIST_SIZE];

static u32 pc_xform_discontinuity_gen(u32 hist_key, f32 wx, f32 wy, f32 wz) {
    u32 fseq = g_pc_frame_tick;
    u32 idx = (hist_key ^ (hist_key >> 11) ^ (hist_key >> 22)) & PC_XFORM_HIST_MASK;
    u32 probe;
    PcXformHistEntry *slot = NULL;
    for (probe = 0; probe < 8U; probe++) {
        PcXformHistEntry *e = &g_pc_xform_hist[(idx + probe) & PC_XFORM_HIST_MASK];
        if (e->key == hist_key) {
            slot = e;
            break;
        }
        if (e->key == 0U || (fseq - e->frame_seq) > 8U) {
            if (slot == NULL) {
                slot = e;
            }
        }
    }
    if (slot == NULL) {
        slot = &g_pc_xform_hist[idx];
    }
    if (slot->key == hist_key) {
        if (slot->frame_seq != fseq) {
            f32 dx = wx - slot->x;
            f32 dy = wy - slot->y;
            f32 dz = wz - slot->z;
            f32 dist_sq = dx * dx + dy * dy + dz * dz;
            s32 jumped = 0;
            if ((fseq - slot->frame_seq) > 2U) {
                jumped = 1;
            } else if (slot->has_vel) {
                f32 dvx = dx - slot->vx;
                f32 dvy = dy - slot->vy;
                f32 dvz = dz - slot->vz;
                f32 dv_sq = dvx * dvx + dvy * dvy + dvz * dvz;
                f32 prev_sq = slot->vx * slot->vx + slot->vy * slot->vy + slot->vz * slot->vz;
                /* Teleport / warp: sudden displacement much larger than prior speed. */
                if (dist_sq > (2.0f * 2.0f) && dv_sq > (prev_sq * 16.0f + 4.0f)) {
                    jumped = 1;
                }
            } else if (dist_sq > (10.0f * 10.0f)) {
                jumped = 1;
            }
            if (jumped) {
                slot->gen++;
                slot->has_vel = 0;
            } else {
                slot->vx = dx;
                slot->vy = dy;
                slot->vz = dz;
                slot->has_vel = 1;
            }
            slot->x = wx;
            slot->y = wy;
            slot->z = wz;
            slot->frame_seq = fseq;
        }
    } else {
        slot->key = hist_key;
        slot->frame_seq = fseq;
        slot->gen = 0U;
        slot->x = wx;
        slot->y = wy;
        slot->z = wz;
        slot->vx = 0.0f;
        slot->vy = 0.0f;
        slot->vz = 0.0f;
        slot->has_vel = 0;
    }
    return slot->gen;
}

/* [pc_port] Per-segment camera-cut detector so 120+ FPS RT64 camera
 * interpolation never lerps across a hard cutscene camera cut. */
typedef struct {
    u32 frame_seq;
    u32 gen;
    f32 cx, cy, cz;
    f32 fx, fy, fz;
    u8 valid;
} PcCamHistEntry;

static PcCamHistEntry g_pc_cam_hist[8];

static u32 pc_cam_cut_gen(u32 seg_idx, const f32 *v) {
    u32 slot_idx = seg_idx & 7U;
    PcCamHistEntry *e = &g_pc_cam_hist[slot_idx];
    u32 fseq = g_pc_frame_tick;
    /* v is inv(cam_pose_scaled), so its 3x3 rows have length 1/S and
     * v[9..11] = -(R^T / S) * cam_pos. Normalize by row norm^2 to recover
     * unscaled world camera position and unit forward direction. */
    f32 s2 = v[6] * v[6] + v[7] * v[7] + v[8] * v[8];
    f32 inv_s2 = (s2 > 1e-12f) ? (1.0f / s2) : 1.0f;
    f32 inv_s = (s2 > 1e-12f) ? (1.0f / sqrtf(s2)) : 1.0f;
    f32 cx = -(v[0] * v[9] + v[3] * v[10] + v[6] * v[11]) * inv_s2;
    f32 cy = -(v[1] * v[9] + v[4] * v[10] + v[7] * v[11]) * inv_s2;
    f32 cz = -(v[2] * v[9] + v[5] * v[10] + v[8] * v[11]) * inv_s2;
    f32 fx = v[6] * inv_s;
    f32 fy = v[7] * inv_s;
    f32 fz = v[8] * inv_s;
    if (e->valid) {
        if (e->frame_seq != fseq) {
            f32 dx = cx - e->cx;
            f32 dy = cy - e->cy;
            f32 dz = cz - e->cz;
            f32 dist_sq = dx * dx + dy * dy + dz * dz;
            f32 fdot = fx * e->fx + fy * e->fy + fz * e->fz;
            if (dist_sq > (4.0f * 4.0f) || fdot < 0.5f || (fseq - e->frame_seq) > 2U) {
                e->gen++;
            }
            e->cx = cx;
            e->cy = cy;
            e->cz = cz;
            e->fx = fx;
            e->fy = fy;
            e->fz = fz;
            e->frame_seq = fseq;
        }
    } else {
        e->valid = 1;
        e->frame_seq = fseq;
        e->gen = 0U;
        e->cx = cx;
        e->cy = cy;
        e->cz = cz;
        e->fx = fx;
        e->fy = fy;
        e->fz = fz;
    }
    return e->gen;
}

void scene_node_meshpart_xform_walk(XformSceneNode *node, void *parent_mtx, void *parent_rsp, XformCtx *ctx) {
    u8 local_rsp[0x40];
    u8 local_mtx[0x40];
    f32 local_world[12];
    f32 model16[16];
    do {
        F5_PTR_CELL(MeshPart) *part_pp = (F5_PTR_CELL(MeshPart) *)(u32)node->part_head;
        u32 pc_part_mtx_key = (u32)(unsigned long long)part_pp;
        matrix_invert_scale_rsp_pack(part_pp, parent_mtx, parent_rsp, local_mtx, local_rsp);
        if (g_pc_seg_split_active) {
            const f32 *part_m = (const f32 *)((const u8 *)part_pp + 4);
            u32 mtx_key = pc_part_mtx_key;
            math_scalar_util_3(g_pc_world_stack[g_pc_world_depth], part_m, local_world);
            {
                u32 hist_key = (((u32)dl_segment_count + 1U) << 28) ^ mtx_key;
                u32 gen = pc_xform_discontinuity_gen(hist_key, local_world[9], local_world[10], local_world[11]);
                mtx_key ^= gen * 0x9E3779B9U;
            }
            pc_part_mtx_key = mtx_key;
            pc_mtx4x3_to_model16(local_world, model16);
            pc_gfx_tag_matrix_split((u32)ring_write_cursor & 0xFFFFFFU,
                                    pc_mix_naboo_mtx_id((u32)dl_segment_count, mtx_key),
                                    g_pc_seg_cam_slot, model16, 0);
        }
        if (F5_PTR_LOAD(part_pp, MeshPart) != 0) {
            s32 first = 1;
            if (F5_PTR_LOAD(part_pp, MeshPart)->render_flags & 0x1000) {
                matrix_invert_scale_rsp_pack(part_pp, ctx->inv_scale_mtx, (void *)0, scene_node_meshpart_xform_ptr_value, (void *)0);
                if (g_pc_seg_split_active) {
                    const f32 *part_m = (const f32 *)((const u8 *)part_pp + 4);
                    if (pc_is_identity_3x3(part_m)) {
                        pc_mtx4x3_to_model16(part_m, model16);
                        pc_gfx_tag_matrix_split((u32)ring_write_cursor & 0xFFFFFFU,
                                                pc_mix_naboo_mtx_id((u32)dl_segment_count, pc_part_mtx_key),
                                                g_pc_seg_cam_slot, model16, 1);
                    }
                }
            }
            F5_PTR_SET(te4_cursor, MeshPart, F5_PTR_LOAD(part_pp, MeshPart));
            while (F5_PTR_GET(te4_cursor, MeshPart) != 0) {
                if (!(F5_PTR_GET(te4_cursor, MeshPart)->render_flags & 8) && !(F5_PTR_GET(te4_cursor, MeshPart)->flags & 0x100000) && (F5_PTR_GET(te4_cursor, MeshPart)->draw_enable != 0 || ctx->force_draw != 0)) {
                    u32 flags_c;
                    F5_BE_U32_HI16_AND_EQ(F5_PTR_GET(te4_cursor, MeshPart)->packed_xform, 0xF000U);
                    if (first != 0) {
                        s32 cnt = g_dl_xform_rec_counter.w;
                        if (cnt < (s32)coldtbl_ptr.xform_count) {
                            c_memcpy(F5_PTR_GET(xform_rec_array_base_pp, u8) + cnt * 0x30, local_rsp, 0x30);
                            g_dl_xform_rec_counter.w = cnt + 1;
                        } else if (cnt > 0) {
                            cnt = cnt - 1;
                        }
                        first = 0;
                        F5_BE_U32_HI16_OR_EQ(F5_PTR_GET(te4_cursor, MeshPart)->packed_xform, cnt);
                    } else {
                        F5_BE_U32_HI16_OR_EQ(F5_PTR_GET(te4_cursor, MeshPart)->packed_xform, g_dl_xform_rec_counter.w - 1);
                    }
                    flags_c = F5_PTR_GET(te4_cursor, MeshPart)->render_flags;
                    F5_PTR_GET(te4_cursor, MeshPart)->xform_parent = (flags_c & 2) ? (u16)g_dl_saved_xform_parent :
                                               ((flags_c & 0x100) ? (u16)te4_state_cell_p : -1);
                }
                thng_build_dispatch(local_mtx, F5_PTR_GET(te4_cursor, MeshPart));
                F5_PTR_SET(te4_cursor, MeshPart, F5_PTR(struct MeshPart, F5_PTR_GET(te4_cursor, MeshPart)->next));
            }
        } else {
            if (g_dl_xform_rec_counter.w < (s32)coldtbl_ptr.xform_count) {
                c_memcpy(F5_PTR_GET(xform_rec_array_base_pp, u8) + g_dl_xform_rec_counter.w * 0x30, local_rsp, 0x30);
                g_dl_xform_rec_counter.w++;
            }
        }
        g_dl_cur_rsp_mtx_ptr = (u32)F5_PTR_FIELD_POSTINC(ring_write_cursor, Mtx64);
        te4_state_cell_p = g_dl_xform_rec_counter.h.lo - 1;
        if (node->child != 0) {
            Mtx64 *saved_parent_mtx = (Mtx64 *)g_dl_parent_rsp_mtx_ptr;
            Mtx64 *saved_cur_mtx = (Mtx64 *)g_dl_cur_rsp_mtx_ptr;
            u16 saved_state = (u16)te4_state_cell_p;
            u16 saved_parent_idx = (u16)g_dl_saved_xform_parent;
            g_dl_parent_rsp_mtx_ptr = ring_write_cursor - 0x40;
            g_dl_saved_xform_parent = te4_state_cell_p;
            g_dl_cur_rsp_mtx_ptr = 0;
            te4_state_cell_p = -1;
            {
                s32 saved_split_active = g_pc_seg_split_active;
                if (g_pc_seg_split_active) {
                    if (g_pc_world_depth + 1 < 32) {
                        s32 wi;
                        g_pc_world_depth++;
                        for (wi = 0; wi < 12; wi++) {
                            g_pc_world_stack[g_pc_world_depth][wi] = local_world[wi];
                        }
                    } else {
                        g_pc_seg_split_active = 0;
                    }
                }
                scene_node_meshpart_xform_walk(F5_PTR(XformSceneNode, node->child), local_mtx, local_rsp, ctx);
                if (saved_split_active && g_pc_seg_split_active) {
                    g_pc_world_depth--;
                }
                g_pc_seg_split_active = saved_split_active;
            }
            g_dl_parent_rsp_mtx_ptr = (u32)saved_parent_mtx;
            g_dl_cur_rsp_mtx_ptr = (u32)saved_cur_mtx;
            te4_state_cell_p = saved_state;
            g_dl_saved_xform_parent = saved_parent_idx;
        }
        node = F5_PTR(XformSceneNode, node->sibling);
    } while (node != 0);
}

/* --- member 20: matrix_invert_scale_rsp_pack --- */

typedef struct XformPart {
    u32 pad_0;
    f32 matrix[4][3];
} XformPart;

typedef struct Mtx4x3 {
    f32 matrix[4][3];
} Mtx4x3;


void matrix_invert_scale_rsp_pack(XformPart *part, Mtx4x3 *parent_mtx, void *parent_rsp, Mtx4x3 *local_mtx, void *local_rsp) {
    u8 tmp[0x40];
    Mtx4x4 scaled;
    void *m = part->matrix;
    s32 i;
    if (local_rsp != 0) {
        if (parent_rsp != 0) {
            mtx_inverse_3x3(tmp, m);
            math_scalar_util_3(tmp, parent_rsp, local_rsp);
        } else {
            mtx_inverse_3x3(local_rsp, m);
        }
    }
    math_scalar_util_3(parent_mtx, m, local_mtx);
    for (i = 0; i < 3; i++) {
        scaled.matrix[0][i] = local_mtx->matrix[0][i] * matrix_scale_diagonal_block.matrix[0][0];
        scaled.matrix[1][i] = local_mtx->matrix[1][i] * matrix_scale_diagonal_block.matrix[1][1];
        scaled.matrix[2][i] = local_mtx->matrix[2][i] * matrix_scale_diagonal_block.matrix[2][2];
        scaled.matrix[3][i] = local_mtx->matrix[2][i];
    }
    scaled.matrix[0][3] = local_mtx->matrix[3][0] * matrix_scale_diagonal_block.matrix[0][0];
    scaled.matrix[1][3] = local_mtx->matrix[3][1] * matrix_scale_diagonal_block.matrix[1][1];
    scaled.matrix[2][3] = local_mtx->matrix[3][2] * matrix_scale_diagonal_block.matrix[2][2] + matrix_scale_diagonal_block.matrix[2][3];
    scaled.matrix[3][3] = local_mtx->matrix[3][2];
    rsp_matrix_pack((Mtx4x4 *)ring_write_cursor, &scaled);
    pc_gfx_tag_matrix((u32)ring_write_cursor & 0xFFFFFFU, pc_mix_naboo_mtx_id((u32)dl_segment_count, (u32)(unsigned long long)part));
}

/* --- member 21: dl_scissor_state_cmd_emit --- */


Gfx *dl_scissor_state_cmd_emit(Gfx *cur, f32 *rect) {
    F5_PTR_CELL(Gfx) *wm;
    s32 x0 = (s32)(g_dl_viewport_width_f * (rect[0] + 1.0f) * 0.5f - 1.0f);
    s32 x1 = (s32)(g_dl_viewport_width_f * (rect[1] + 1.0f) * 0.5f + 1.0f);
    s32 y0 = (s32)(lvlscene_divisor_f * (rect[2] + 1.0f) * 0.5f - 1.0f);
    s32 y1 = (s32)(lvlscene_divisor_f * (rect[3] + 1.0f) * 0.5f + 1.0f);
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    /* [pc_port] RDP G_SETSCISSOR lrx/lry are exclusive; retail clamped to
     * width-1 / height-1 (hidden in CRT overscan), leaving a 1-N64-pixel
     * (3-10 host px) unrendered sliver on the right/bottom edges of high-res
     * PC viewports. Allow full viewport width/height when it fits 10.2 fixed. */
    {
        s32 max_x = ((s32)g_dl_viewport_width <= 1023) ? (s32)g_dl_viewport_width : 1023;
        s32 max_y = ((s32)g_dl_viewport_height <= 1023) ? (s32)g_dl_viewport_height : 1023;
        if (x1 > max_x) {
            x1 = max_x;
        }
        if (y1 > max_y) {
            y1 = max_y;
        }
    }
    wm = &dl_capacity_watermark;
    if (cur >= F5_PTR_LOAD(wm, Gfx)) {
        s32 lane;
        DisplayListChunk *chunk;
        cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        cur->words.dl_arg_word = 0;
        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
        cur = chunk->cmds;
    }
    if (coldtbl_ptr.dup_fb_flag != 0 && g_dl_segment_stack_count < PC_DL_SEG_STACK_CAP) {
        dl_segment_addr_stack[g_dl_segment_stack_count++] = (u32)cur;
    }
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = G_SETSCISSOR | (((s32)((f32)x0 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)y0 * 4.0f) & 0xFFF);
        _p->words.dl_arg_word = (((s32)((f32)x1 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)y1 * 4.0f) & 0xFFF);
    }
    return cur;
}
/* --- member 22: dl_segment_begin --- */
typedef struct CanvasCtx {
    /* 0x00 */ u32 head;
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
} CanvasCtx;



#define DL_EMIT_GLOBAL(w0_val, w1_val) { \
    Gfx *_p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx); \
    _p->words.dl_cmd_word = (w0_val); \
    _p->words.dl_arg_word = (w1_val); \
}

#define DL_CHECK_CUR0() { \
    if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark; \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]); \
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *)_chunk); \
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds); \
    } \
}

void dl_segment_begin(CanvasCtx *pCamArg) {
    f32 mtx[4][4];
    f32 near_p;
    f32 far_p;
    f32 sum;
    u32 norm;
    u16 w;
    u16 h;
    u16 cx;
    u16 cy;
    s32 half_w;
    s32 half_h;
    f32 fw;
    f32 fh;
    f32 z0;
    f32 z1;
    f32 c0;
    f32 c1;
    f32 fogNearNdc;
    f32 diff;
    f32 fogFarNdc;

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        DisplayListChunk *chunk = dl_chunk_pop();
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
            chunk->prev = (F5Ptr32)0;
        } else {
            DisplayListChunk *tail = (DisplayListChunk *)F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], Gfx);
            tail->next = (F5Ptr32)(u32)chunk;
            chunk->prev = (F5Ptr32)(u32)tail;
        }
        chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], Gfx, (Gfx *)chunk);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, chunk->cmds);
    }

    {
        u16 (*tbl)[6] = (u16 (*)[6])dl_seg_record_table;
        u16 *rec = tbl[dl_segment_count];
        u16 seg_idx = frame_seg_counter;
        if (seg_idx >= PC_DL_SEG_RECORDS_CAP) {
            seg_idx = PC_DL_SEG_RECORDS_CAP - 1;
        }
        rec[0] = seg_idx;
        s_pc_dl_seg_records[(s16)seg_idx].dl_start_addr = (u32)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        s_pc_dl_seg_records[(s16)seg_idx].mtx_a = 0;
        s_pc_dl_seg_records[(s16)seg_idx].mtx_b = 0;
        if (frame_seg_counter < PC_DL_SEG_RECORDS_CAP) {
            frame_seg_counter = seg_idx + 1;
        }
        s_pc_dl_seg_records[(s16)seg_idx].desc = (u32)(0);
    }

    DL_EMIT_GLOBAL(G_RDPPIPESYNC, 0);
    DL_EMIT_GLOBAL(F5_MW_VTX_OFF_XY, 0);
    DL_EMIT_GLOBAL(F5_MW_VTX_OFF_Z, 0);
    DL_EMIT_GLOBAL(0x0100F007U, (u32)&g_dl_rsp_param_vec3_s16 & 0xFFFFFFU);

    near_p = pCamArg->near_z;
    far_p = pCamArg->far_z;
    /* [pc_port widescreen] Pull the perspective near clip plane closer in
     * widescreen. On N64, near_z is pushed far out to preserve 16-bit Z-buffer
     * precision while close walls beside the camera sit outside the 4:3 FOV.
     * In 16:9 widescreen those walls enter the extended horizontal wings and
     * get sliced open by the near plane. RT64 uses a 32-bit float depth
     * buffer, so scaling near_p by 0.1x removes edge near-clip holes while
     * fog distances remain consistent (recomputed below from near_p). */
    if (pc_widescreen_enabled() && far_p > near_p && near_p > 0.003f) {
        near_p *= 0.1f;
        if (near_p < 0.003f) {
            near_p = 0.003f;
        }
    }
    sum = near_p + far_p;
    g_dl_cam_near_z = near_p;
    g_dl_cam_far_z = far_p;
    if (sum > 2.0f) {
        norm = (u16)(u32)(131072.0f / sum);
        if (norm == 0) {
            norm = 1;
        }
    } else {
        norm = 0xFFFF;
    }
    DL_EMIT_GLOBAL(F5_MW_PERSPNORM, norm);

    w = pCamArg->width;
    h = pCamArg->height;
    {
        s32 sw = (s16)w;
        s32 sh = (s16)h;
        fw = (f32)sw;
        fh = (f32)sh;
        cx = pCamArg->half_width;
        half_w = sw >> 1;
        rec_edge_lo_a = cx - half_w;
        cy = pCamArg->half_height;
        half_h = sh >> 1;
    }
    rec_span_lo_b = cy - half_h;
    rec_edge_hi_a = cx + half_w - 1;
    rec_span_hi_b = cy + half_h - 1;
    g_dl_viewport_width = w;
    g_dl_viewport_width_f = fw;
    g_dl_viewport_height = h;
    lvlscene_divisor_f = fh;
    g_dl_segment_light_list = (u32)pCamArg->light_list;
    perspective_matrix_build(
        matrix_scale_diagonal_block.matrix,
        pCamArg->fov,
        (fw / fh) * ((f32)coldtbl_ptr.full_h / (f32)coldtbl_ptr.w) * coldtbl_ptr.aspect,
        near_p,
        far_p
    );

    {
        g_dl_persp_z_coef = matrix_scale_diagonal_block.matrix[2][2];
        g_dl_persp_z_bias = matrix_scale_diagonal_block.matrix[2][3] * 256.0f;
        g_dl_viewport.vp.vtrans[0] = g_dl_viewport.vp.vscale[0] = g_dl_viewport_width * 2;
        g_dl_viewport.vp.vtrans[1] = g_dl_viewport.vp.vscale[1] = g_dl_viewport_height * 2;
        DL_EMIT_GLOBAL(0x0101300FU, (u32)&g_dl_viewport & 0xFFFFFFU);
    }

    if (coldtbl_ptr.grad_start < g_dl_cam_near_z) {
        z0 = g_dl_cam_near_z * 256.0f;
    } else {
        z0 = coldtbl_ptr.grad_start * 256.0f;
    }
    z0 = (g_dl_persp_z_coef * z0 + g_dl_persp_z_bias) / z0;
    if (z0 < -1.0f) {
        c0 = -1.0f;
    } else if (z0 > 1.0f) {
        c0 = 1.0f;
    } else {
        c0 = z0;
    }
    fogNearNdc = (c0 + 1.0f) * 0.5f;

    if (coldtbl_ptr.grad_end < g_dl_cam_near_z) {
        z1 = g_dl_cam_near_z * 256.0f;
    } else {
        z1 = coldtbl_ptr.grad_end * 256.0f;
    }
    z1 = (g_dl_persp_z_coef * z1 + g_dl_persp_z_bias) / z1;
    if (z1 < -1.0f) {
        c1 = -1.0f;
    } else if (z1 > 1.0f) {
        c1 = 1.0f;
    } else {
        c1 = z1;
    }
    fogFarNdc = (c1 + 1.0f) * 0.5f;

    if ((fogFarNdc <= fogNearNdc) || (fogFarNdc - fogNearNdc < 0.0001f)) {
        fogNearNdc = fogFarNdc - 0.0001f;
    }
    diff = fogFarNdc - fogNearNdc;

    {
        f32 inv1 = 0.5f / diff;
        f32 inv2 = (0.5f - fogNearNdc) / diff;
        Gfx *p0 = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        Gfx *p1;
        p0->words.dl_cmd_word = F5_MW_FOG_MUL;
        p0->words.dl_arg_word = (s32)(inv1 * F5_FX16_SCALE_F);
        p1 = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p1->words.dl_cmd_word = F5_MW_FOG_OFF;
        p1->words.dl_arg_word = (s32)(inv2 * F5_FX16_SCALE_F);
    }
    DL_EMIT_GLOBAL(G_SETFOGCOLOR, ((u32)coldtbl_ptr.color_rgb[0] << 24) | ((u32)coldtbl_ptr.color_rgb[1] << 16) | ((u32)coldtbl_ptr.color_rgb[2] << 8) | 0xFFU);

    F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_scissor_state_cmd_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), ((u8 *)(&g_dl_default_scissor_rect))));

    {
        u8 eff_pass1 = (coldtbl_ptr.pass_cmd_en != 0) ? coldtbl_ptr.do_pass1 : 0;
        u8 eff_pass0 = (coldtbl_ptr.pass_cmd_en != 0) ? coldtbl_ptr.do_pass0 : 0;
        u8 forced_black_clear = 0;
        /* [pc_port widescreen] On the very first segment of a frame
         * (g_dl_fb_patch_cmd_count == 0 — NOT subsequent compositing passes
         * like mode5 HUD or attract logo layers after frame_counter_reset()),
         * if no color clear is scheduled, force a pure-black color clear so
         * 16:9 widescreen left/right wings never retain stale page-flip tiles
         * (e.g. title screen Start -> Back) or sliding-in menu text trails. */
        if (dl_segment_count == 0 && g_dl_fb_patch_cmd_count == 0 &&
            pc_widescreen_enabled() && ushort_tbl_p == 0 && eff_pass1 == 0) {
            eff_pass1 = 1;
            forced_black_clear = 1;
        }
        if (eff_pass1 != 0 || eff_pass0 != 0) {
            if (forced_black_clear) {
                u8 saved_r = coldtbl_ptr.fill_r;
                u8 saved_g = coldtbl_ptr.fill_g;
                u8 saved_b = coldtbl_ptr.fill_b;
                coldtbl_ptr.fill_r = 0;
                coldtbl_ptr.fill_g = 0;
                coldtbl_ptr.fill_b = 0;
                dl_cmd_append(eff_pass1, eff_pass0);
                coldtbl_ptr.fill_r = saved_r;
                coldtbl_ptr.fill_g = saved_g;
                coldtbl_ptr.fill_b = saved_b;
            } else {
                dl_cmd_append(eff_pass1, eff_pass0);
            }
        }
    }

    DL_CHECK_CUR0();
    DL_EMIT_GLOBAL(G_SETZIMG, coldtbl_ptr.seg_base + 0x80000000U);

    /* [pc_port] Clear the depth buffer to far (0xFFFC) on segment 0 when portal
     * scissors are bypassed (widescreen / high-FPS) so Z_CMP=1 world sector draws
     * never collide with the previous frame's Z-buffer. Triggers RT64's native
     * clearDepthOnly fast path (full widescreen depth clear). */
    if (dl_segment_count == 0 && coldtbl_ptr.seg_base != 0 && coldtbl_ptr.w > 0 && coldtbl_ptr.h > 0 &&
        (pc_physics_fps_mode() >= 60 || pc_max_fps_cap() > pc_physics_fps_mode() || pc_widescreen_enabled())) {
        u32 z_addr = coldtbl_ptr.seg_base;
        u32 cw = (u32)coldtbl_ptr.w;
        u32 ch = (u32)coldtbl_ptr.h;
        u32 lrx = ((cw - 1U) & 0x3FFU) << 2;
        u32 lry = ((ch - 1U) & 0x3FFU) << 2;
        DL_CHECK_CUR0();
        DL_EMIT_GLOBAL(((cw - 1U) & 0xFFFU) | 0xFF100000U, z_addr);
        DL_CHECK_CUR0();
        DL_EMIT_GLOBAL(0xBA000A01U, 0x00300000U);
        DL_CHECK_CUR0();
        DL_EMIT_GLOBAL(0xF7000000U, 0xFFFCFFFCU);
        DL_CHECK_CUR0();
        DL_EMIT_GLOBAL(0xF6000000U | (lrx << 12) | lry, 0x00000000U);
        DL_CHECK_CUR0();
        DL_EMIT_GLOBAL(0xE7000000U, 0x00000000U);
        DL_CHECK_CUR0();
        DL_EMIT_GLOBAL(0xBA000A01U, 0x00000000U);
    }

    DL_CHECK_CUR0();
    g_dl_fb_patch_cmd_ptrs[g_dl_fb_patch_cmd_count++] = (u32)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    DL_EMIT_GLOBAL(((coldtbl_ptr.w - 1) & 0xFFF) | F5_G_SETCIMG_RGBA16, 0);

    DL_CHECK_CUR0();
    if (coldtbl_ptr.dup_fb_flag != 0 && g_dl_segment_stack_count < PC_DL_SEG_STACK_CAP) {
        dl_segment_addr_stack[g_dl_segment_stack_count++] = (u32)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    }

    {
        s32 sc_x1 = rec_edge_hi_a;
        s32 sc_y1 = rec_span_hi_b;
        if (sc_x1 == (s32)g_dl_viewport_width - 1 && (s32)g_dl_viewport_width <= 1023) {
            sc_x1 = (s32)g_dl_viewport_width;
        }
        if (sc_y1 == (s32)g_dl_viewport_height - 1 && (s32)g_dl_viewport_height <= 1023) {
            sc_y1 = (s32)g_dl_viewport_height;
        }
        DL_EMIT_GLOBAL(
            0xED000000U | (((s32)((f32)rec_edge_lo_a * 4.0f) & 0xFFF) << 12) | ((s32)((f32)rec_span_lo_b * 4.0f) & 0xFFF),
            (((s32)((f32)sc_x1 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)sc_y1 * 4.0f) & 0xFFF)
        );
    }

    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = G_ENDDL;
    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0;

    if (F5_PTR(void, pCamArg->head) != 0) {
        if (coldtbl_ptr.pos_scale_en != 0) {
            s32 i;
            mem_zero_dcache(mtx, 0x40);
            for (i = 0; i < 3; i++) {
                mtx[i][i] = matrix_scale_diagonal_block.matrix[i][i] * ((i == 2) ? 0.03125f : F5_INV_FX8_F);
            }
            mtx[3][2] = 0.03125f;
            mtx[2][3] = matrix_scale_diagonal_block.matrix[2][3];
            rsp_matrix_pack((u8 *)ring_write_cursor, mtx);
            pc_gfx_tag_matrix((u32)ring_write_cursor & 0xFFFFFFU, pc_mix_naboo_mtx_id((u32)dl_segment_count, 0x10000001U));
            bucket_ring_cursor = (u32)ring_write_cursor;
            ring_write_cursor += 0x40;
        }
        rsp_matrix_pack((u8 *)ring_write_cursor, matrix_scale_diagonal_block.matrix);
        pc_gfx_tag_matrix((u32)ring_write_cursor & 0xFFFFFFU, pc_mix_naboo_mtx_id((u32)dl_segment_count, 0x10000002U));
        {
            u8 *cur = (u8 *)ring_write_cursor;
            packed_proj_mtx_handle_w = (u32)cur;
            g_dl_parent_rsp_mtx_ptr = (u32)cur;
            g_dl_cur_rsp_mtx_ptr = 0;
            ring_write_cursor = (u32)(cur + 0x40);
        }
        {
            f32 seg_v[16];
            f32 seg_p[16];
            s32 k;
            u32 cam_pass = g_pc_cam_pass_idx++;
            u32 cam_gen = pc_cam_cut_gen(cam_pass, (const f32 *)pCamArg->mtx);
            pc_build_cam_view_proj((const f32 *)pCamArg->mtx, matrix_scale_diagonal_block.matrix, seg_v, seg_p);
            g_pc_seg_cam_slot = pc_gfx_set_camera_segment(
                pc_mix_naboo_mtx_id((u32)dl_segment_count, (0x70000000U + cam_pass) ^ (cam_gen * 0x9E3779B9U)), seg_v, seg_p);
            for (k = 0; k < 12; k++) {
                g_pc_world_stack[0][k] = 0.0f;
            }
            g_pc_world_stack[0][0] = 1.0f;
            g_pc_world_stack[0][4] = 1.0f;
            g_pc_world_stack[0][8] = 1.0f;
            g_pc_world_depth = 0;
            g_pc_seg_split_active = 1;
            scene_node_meshpart_xform_walk(F5_PTR(void, pCamArg->head), pCamArg->mtx, 0, pCamArg);
            g_pc_seg_split_active = 0;
        }
    }

    dl_seg_record_table[dl_segment_count].rec_end = frame_seg_counter;
    sprite_render_dispatch(pCamArg, 0);
    sprite_render_dispatch(pCamArg, 1);
    dl_segment_count++;
    coldtbl_ptr.frame_counter++;
    if (coldtbl_ptr.frame_counter == 0) {
        coldtbl_ptr.frame_counter = 1;
    }
}

/* --- member 23: vi_count_timing_ratio_delta --- */


f32 vi_count_timing_ratio_delta(void) {
    u8 idx;
    f32 ratio;
    if (g_vi_prev_timestamp.prev == -1) {
        return 0.0f;
    }
    ratio = (f32)(u32)(g_vi_retrace_timestamp - g_vi_prev_timestamp.prev) / (f32)g_vi_ticks_per_frame;
    for (idx = 0; vi_frame_record_table.states[idx] != 5; idx++) {
    }
    if (vi_frame_record_table.flags[idx] - vi_frame_record_table.limit >= 2) {
        ratio += vi_time_ratio_sample() * 0.001f * (f32)(vi_frame_record_table.flags[idx] - vi_frame_record_table.limit);
    } else {
        ratio += vi_time_ratio_sample() * 0.001f;
    }
    return ratio;
}

/* --- member 24: cblift_guarded_assign_site --- */


Gfx *cblift_guarded_assign_site(Gfx *cur, MeshDesc *desc, F5_PTR_CELL(Gfx) *wm, u8 mode) {
    dl_cmd_state_block.slot_count = 0;
    dl_cmd_state_block.has_stamp_pair = 0;
    dl_cmd_state_block.mode_byte = mode;
    F5_PTR_STORE(&dl_cmd_state_block.self_ptr, DlCmdState, &dl_cmd_state_block);
    if (!(desc->flags & 0x100000)) {
        s32 n;
        if (desc->render_flags & 0x102) {
            n = 4;
            dl_cmd_state_block.has_stamp_pair = 1;
            dl_cmd_state_block.stamp_pair_u.words.val_210 = 0;
            dl_cmd_state_block.stamp_pair_u.words.val_20c = 0;
        } else {
            n = 2;
        }
        if (cur + n > F5_PTR_LOAD(wm, Gfx)) {
            s32 lane;
            DisplayListChunk *chunk;
            cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            cur->words.dl_arg_word = 0;
            lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            chunk = dl_chunk_pop();
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
                chunk->prev = (F5Ptr32)0;
            } else {
                DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
                tail->next = (F5Ptr32)(u32)chunk;
                chunk->prev = (F5Ptr32)(u32)tail;
            }
            chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
            cur = chunk->cmds;
        }
        dl_cmd_state_block.dl_start = (u32)(cur);
        cur += n;
        dl_cmd_state_block.cmd_buf_ptr = (u32)(dl_cmd_state_block.attr_buf);
    } else {
        if (cur >= F5_PTR_LOAD(wm, Gfx)) {
            s32 lane;
            DisplayListChunk *chunk;
            cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            cur->words.dl_arg_word = 0;
            lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            chunk = dl_chunk_pop();
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
                chunk->prev = (F5Ptr32)0;
            } else {
                DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
                tail->next = (F5Ptr32)(u32)chunk;
                chunk->prev = (F5Ptr32)(u32)tail;
            }
            chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(wm, Gfx, &chunk->cmds[31]);
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
            cur = chunk->cmds;
        }
        dl_cmd_state_block.dl_start = (u32)(cur);
        cur++;
        dl_cmd_state_block.cmd_buf_ptr = (u32)(0);
    }
    return cur;
}
/* --- member 25: dl_matrix_cmd_pair_emit --- */


void dl_matrix_cmd_pair_emit(MeshDesc *pMeshDesc) {
    s32 idx;
    s32 stride;
    u8 count;

    idx = 0;
    stride = 4;
    if (dl_cmd_state_block.mode_byte != 0) {
        stride = 2;
    }
    count = dl_cmd_state_block.slot_count;
    if (((void *)F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr)) != 0) {
        if (dl_cmd_state_block.has_stamp_pair != 0) {
            {
                Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start);
                _g[0].words.dl_cmd_word = F5_MW_BONE_LIGHT_MASK_LO;
                _g[0].words.dl_arg_word = dl_cmd_state_block.stamp_pair_u.words.val_20c;
            }
            {
                Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start);
                _g[1].words.dl_cmd_word = F5_MW_BONE_LIGHT_MASK_HI;
                _g[1].words.dl_arg_word = dl_cmd_state_block.stamp_pair_u.words.val_210;
            }
            idx = 2;
        }
        if (!(pMeshDesc->render_flags & 4)) {
            dl_stream_chunk_copy(((void *)F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr)), count * 4, 3);
            {
                u32 _sz = (((count * 4) + 7) & 0x1F8) - 1;
                Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start) + idx;
                _g->words.dl_cmd_word = 0x01038000 | (((count * 4) != 0) ? (_sz & 0xFF) : 0);
                _g->words.dl_arg_word = 0;
            }
            dl_stream_chunk_copy(((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)), stride * count, 2);
            {
                u32 _sz = (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) + 7) & 0x1F8) - 1;
                Gfx *_g = (F5_PTR(Gfx, dl_cmd_state_block.dl_start) + idx) + 1;
                _g->words.dl_cmd_word = (dl_cmd_state_block.mode_byte ? 0x01A48000 : 0x01248000) |
                         (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) != 0) ? (_sz & 0xFF) : 0);
                _g->words.dl_arg_word = count << 24;
            }
        } else {
            dl_stream_chunk_copy(((void *)F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr)), count, 3);
            {
                u32 _sz = ((count + 7) & 0x1F8) - 1;
                Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start) + idx;
                _g->words.dl_cmd_word = 0x01038000 | ((count != 0) ? (_sz & 0xFF) : 0);
                _g->words.dl_arg_word = 0;
            }
            dl_stream_chunk_copy(((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)), stride * count, 2);
            {
                u32 _sz = (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) + 7) & 0x1F8) - 1;
                Gfx *_g = (F5_PTR(Gfx, dl_cmd_state_block.dl_start) + idx) + 1;
                _g->words.dl_cmd_word = (dl_cmd_state_block.mode_byte ? 0x01E48000 : 0x01648000) |
                         (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) != 0) ? (_sz & 0xFF) : 0);
                _g->words.dl_arg_word = count << 24;
            }
        }
        return;
    }
    dl_stream_chunk_copy(((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)), stride * count, 2);
    {
        u32 _sz = (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) + 7) & 0x1F8) - 1;
        Gfx *_g = F5_PTR(Gfx, dl_cmd_state_block.dl_start);
        _g->words.dl_cmd_word = (dl_cmd_state_block.mode_byte ? 0x01A48000 : 0x01248000) |
                 (((dl_cmd_state_block.mode_byte ? (count * 2) : (count * 4)) != 0) ? (_sz & 0xFF) : 0);
        _g->words.dl_arg_word = (count | 0x80) << 24;
    }
}
/* --- member 26: dl_tri_quad_vertex_slot_emit --- */

typedef union {
    struct {
        u32 dl_cmd_word_u32;
        u32 vertex_slots_word_u32;
    } words;
    u8 force_bytes[8];
} DlVertexEmitGfx;

typedef struct {
    u8 b[4];
} Unaligned4;

typedef struct {
    u8 b[8];
} Unaligned8;


typedef struct {
    u16 tex_flags;
    u16 inst_idx;
} TriQuadTexMatEntry;


typedef struct {
    s16 tex_u;
    s16 tex_v;
} UvPair;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

typedef struct {
    s8 x;
    s8 y;
    s8 z;
} TriQuadVec3b;

static __inline__ s8 clamp_n16(u32 raw) {
    s16 sv = (s16) raw;
    if (sv < 0x100) {
        if (sv < -0x100) {
            return -0x80;
        }
        return (s8) ((raw << 16) >> 17);
    }
    return 0x7F;
}

static __inline__ s8 clamp_n8(s8 *p) {
    s8 v = *p;
    if (v < 0x40) {
        if (v < -0x3F) {
            return -0x80;
        }
        return (s8) (((u8) *p) << 1);
    }
    return 0x7F;
}

DlVertexEmitGfx *dl_tri_quad_vertex_slot_emit(DlVertexEmitGfx *pDlCursor, MeshSubDesc *pMat, u16 *pVertIdx, u16 *pNormIdx, void *pVertColorData, UvPair *pUvPairs, MeshDesc *pGeom, u32 *pMtxWords, u8 alphaFlagByte) {
    u8 vtx_slots[64];
    void *vtx_ptrs[16];
    u8 *norm_ptrs[16];
    u16 tmp_n1[32];
    u16 tmp_n2[32];
    u16 tmp_n3[32];
    union {
        u32 w;
        u8 b[4];
    } tri_idx;
    s32 base_idx;

    s32 n_verts;
    s32 arg8_v;
    s32 n_norms;
    u32 flags0;
    s32 n_norms_b;
    s32 has_alpha;
    s32 is_quad;
    s32 has_uv;
    s32 per_vtx_col;
    DlVertexEmitGfx *dl_cur;
    s32 cmd_qwords;
    s32 i;

    flags0 = pMat->flags;
    arg8_v = alphaFlagByte;
    n_verts = 3;
    if (flags0 & 8) {
        n_verts = 4;
    }
    n_norms = 1;
    if (flags0 & 0x30) {
        n_norms = n_verts;
    }

    pDlCursor = dl_vertex_slot_hash_lookup(pDlCursor, vtx_ptrs, vtx_slots, n_verts, pVertIdx, pGeom, pMtxWords);
    dl_cur = pDlCursor;

    {
        u8 **np = norm_ptrs;
        u8 *idx_p;
        s32 *base_p;
        n_norms_b = (u8) n_norms;
        idx_p = tri_idx.b;
        base_p = &base_idx;
        if ((dl_cmd_state_block.slot_count + n_norms_b) >= 0x41) {
            dl_matrix_cmd_pair_emit(pGeom);
            dl_cur = cblift_guarded_assign_site(pDlCursor, pGeom, pMtxWords, dl_cmd_state_block.mode_byte);
        }
        {
            s32 off = dl_cmd_state_block.slot_count * 4;
            idx_p[1] = (u8) off;
            if (n_norms_b == 1) {
                idx_p[3] = (u8) off;
                idx_p[2] = (u8) off;
                tri_idx.b[0] = (u8) off;
            } else {
                idx_p[2] = (u8) (off + 4);
                idx_p[3] = (u8) (off + 8);
                if (n_norms_b == 3) {
                    tri_idx.b[0] = (u8) off;
                } else {
                    tri_idx.b[0] = (u8) (off + 12);
                }
            }
        }
        *base_p = dl_cmd_state_block.slot_count;

        {
        u32 no_norms = pGeom->flags & 0x100000;
        is_quad = flags0 & 8;
        per_vtx_col = flags0 & 0x10;
        has_uv = flags0 & 4;
        has_alpha = flags0 & 2;

        if (!no_norms) {
            u32 j = 0;
            while (j < (u32) n_norms_b) {
                u32 idx = j + dl_cmd_state_block.slot_count;
                if (!(pGeom->render_flags & 4)) {
                    *np = F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr) + (idx * 4);
                } else {
                    *np = F5_PTR(u8, dl_cmd_state_block.cmd_buf_ptr) + idx;
                }
                np++;
                if (pVertIdx[j] & 0x8000) {
                    dl_cmd_state_block.stamp_pair_u.pair[idx >> 5] |= 1U << (idx & 0x1F);
                }
                j++;
            }
        }
        }
    }

    pDlCursor = dl_cur;
    {
        s32 cur_215 = dl_cmd_state_block.slot_count;
        dl_cmd_state_block.slot_count = (u8) (n_norms_b + cur_215);
    }

    if (dl_cmd_cursor_b_pp.stride_half == 0) {
        if (pGeom->flags & 1) {
            s32 vbase = pGeom->verts;
            for (i = 0; i < n_verts; i++) {
                Vec3f *src = F5_PTR(Vec3f, vbase + ((pVertIdx[i] & 0x7FFF) * 12));
                s16 *dst = (s16 *) vtx_ptrs[i];
                dst[0] = (s16) (s32) (src->x * 256.0f);
                dst[1] = (s16) (s32) (src->y * 256.0f);
                dst[2] = (s16) (s32) (src->z * 256.0f);
            }
        } else if (pGeom->flags & 0x80) {
            s32 vbase = pGeom->verts;
            for (i = 0; i < n_verts; i++) {
                c_memcpy(vtx_ptrs[i], F5_PTR(void, vbase + ((pVertIdx[i] & 0x7FFF) * 6)), 6);
            }
        } else {
            s32 vbase = pGeom->verts;
            if (n_verts != 0) {
                u16 *p2 = pVertIdx;
                void **vp = vtx_ptrs;
                i = n_verts;
                do {
                    Unaligned8 *src = F5_PTR(Unaligned8, ((*p2++ & 0x7FFF) * 8) + vbase);
                    *(Unaligned8 *) *vp++ = *src;
                } while (--i != 0);
            }
        }
    } else {
        u16 *dst = (u16 *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base);
        for (i = 0; i < n_verts; i++) {
            dst[vtx_slots[i]] = pVertIdx[i] & 0x7FFF;
        }
    }

    if (!(pGeom->flags & 0x100000)) {
        u32 fc = pGeom->render_flags;
        if (!(fc & 4) && (flags0 & 0x40)) {
            u32 flags2 = pGeom->flags;
            if (flags0 & 0x20) {
                if (flags2 & 2) {
                    for (i = 0; i < n_verts; i++) {
                        Vec3f *src = F5_PTR(Vec3f, (pNormIdx[i] * 12) + pGeom->norms);
                        u8 slot = vtx_slots[i];
                        u8 *dst = norm_ptrs[i];
                        u32 nx = (u32) (s32) (src->x * 256.0f);
                        tmp_n1[0] = (u16) nx;
                        tmp_n1[1] = (u16) (s32) (src->y * 256.0f);
                        tmp_n1[2] = (u16) (s32) (src->z * 256.0f);
                        dst[0] = (u8) clamp_n16(nx);
                        dst[1] = (u8) clamp_n16(tmp_n1[1]);
                        dst[2] = (u8) clamp_n16(tmp_n1[2]);
                        dst[3] = (u8) (slot * 8);
                    }
                } else if (fc & 0x80) {
                    for (i = 0; i < n_verts; i++) {
                        u16 nidx = pNormIdx[i];
                        u8 slot = vtx_slots[i];
                        s8 *src = F5_PTR(s8, (nidx * 3) + pGeom->norms);
                        u8 *dst = norm_ptrs[i];
                        dst[0] = (u8) clamp_n8(&src[0]);
                        dst[1] = (u8) clamp_n8(&src[1]);
                        dst[2] = (u8) clamp_n8(&src[2]);
                        dst[3] = (u8) (slot * 8);
                    }
                } else {
                    for (i = 0; i < n_verts; i++) {
                        u16 nidx = pNormIdx[i];
                        u8 slot = vtx_slots[i];
                        u16 *src = F5_PTR(u16, (nidx * 8) + pGeom->norms);
                        u8 *dst = norm_ptrs[i];
                        dst[0] = (u8) clamp_n16(src[0]);
                        dst[1] = (u8) clamp_n16(src[1]);
                        dst[2] = (u8) clamp_n16(src[2]);
                        dst[3] = (u8) (slot * 8);
                    }
                }
            } else {
                if (flags2 & 2) {
                    Vec3f *src = F5_PTR(Vec3f, (*pNormIdx * 12) + pGeom->norms);
                    u8 slot = vtx_slots[0];
                    u8 *dst0;
                    u32 nx = (u32) (s32) (src->x * 256.0f);
                    tmp_n2[0] = (u16) nx;
                    tmp_n2[1] = (u16) (s32) (src->y * 256.0f);
                    tmp_n2[2] = (u16) (s32) (src->z * 256.0f);
                    dst0 = norm_ptrs[0];
                    dst0[0] = (u8) clamp_n16(nx);
                    dst0[1] = (u8) clamp_n16(tmp_n2[1]);
                    dst0[2] = (u8) clamp_n16(tmp_n2[2]);
                    dst0[3] = (u8) (slot * 8);
                } else if (fc & 0x80) {
                    s8 *src = F5_PTR(s8, (*pNormIdx * 3) + pGeom->norms);
                    u8 slot = vtx_slots[0];
                    u8 *dst0 = norm_ptrs[0];
                    dst0[0] = (u8) clamp_n8(&src[0]);
                    dst0[1] = (u8) clamp_n8(&src[1]);
                    dst0[2] = (u8) clamp_n8(&src[2]);
                    dst0[3] = (u8) (slot * 8);
                } else {
                    u16 *src = F5_PTR(u16, (*pNormIdx * 8) + pGeom->norms);
                    u16 halfVal = src[0];
                    u8 slot = vtx_slots[0];
                    u8 *dst0 = norm_ptrs[0];
                    dst0[0] = (u8) clamp_n16(halfVal);
                    dst0[1] = (u8) clamp_n16(src[1]);
                    dst0[2] = (u8) clamp_n16(src[2]);
                    dst0[3] = (u8) (slot * 8);
                }
                if (per_vtx_col != 0) {
                    for (i = 1; i < n_verts; i++) {
                        *(Unaligned4 *) norm_ptrs[i] = *(Unaligned4 *) norm_ptrs[0];
                        norm_ptrs[i][3] = (u8) (vtx_slots[i] * 8);
                    }
                }
            }
        } else {
            for (i = 0; i < n_norms; i++) {
                u8 *dst = norm_ptrs[i];
                if (flags0 & 0x40) {
                    *dst = (u8) (vtx_slots[i] * 8);
                } else {
                    *dst = 0xFF;
                }
            }
        }
    }

    cmd_qwords = 2;
    if (has_uv != 0) {
        cmd_qwords = 4;
    }
    if ((u32) *pMtxWords < (u32) (dl_cur + cmd_qwords)) {
        s32 lane;
        F5_PTR_CELL(void) *head_p;
        u8 *chunk;
        *(u32 *) dl_cur = F5_G_JUMP_CHUNK;
        *(u32 *) &dl_cur->force_bytes[4] = 0;
        lane = dl_arena_owner != F5_RUNNING_THREAD();
        chunk = (u8 *) dl_chunk_pop();
        head_p = (F5_PTR_CELL(void) *)g_dl_lane_head_ptr_slots[lane];
        if (F5_PTR_LOAD(head_p, void) == NULL) {
            F5_PTR_STORE(head_p, void, chunk);
            F5_PTR_STORE(chunk + 4, void, NULL);
        } else {
            F5_PTR_CELL(void) *tail = F5_PTR_LOAD(F5_PTR_LOAD(&g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(F5_PTR_CELL(void))), F5_PTR_CELL(void));
            F5_PTR_STORE(tail, void, chunk);
            F5_PTR_STORE(chunk + 4, void, tail);
        }
        *(u32 *) chunk = 0;
        pDlCursor = (DlVertexEmitGfx *) (chunk + 8);
        *pMtxWords = (u32) (chunk + 0x100);
        F5_PTR_STORE(F5_PTR_LOAD(&g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(F5_PTR_CELL(void))), F5_PTR_CELL(void), (F5_PTR_CELL(void) *)chunk);
    }

    {
        pDlCursor[1].words.dl_cmd_word_u32 =
            ((u32)tri_idx.b[0] << 24) | ((u32)tri_idx.b[1] << 16) |
            ((u32)tri_idx.b[2] << 8)  |  (u32)tri_idx.b[3];
        pDlCursor[0].words.vertex_slots_word_u32 = (((vtx_slots[0] * 0x28) + 0x600) << 16) | ((vtx_slots[1] * 0x28) + 0x600);
        {
            u32 w3_hi = ((vtx_slots[2] * 0x28) + 0x600) << 16;
            u8 last_slot;
            pDlCursor[1].words.vertex_slots_word_u32 = w3_hi;
            if (is_quad != 0) {
                pDlCursor[0].words.dl_cmd_word_u32 = arg8_v | F5_G_TRI2;
                last_slot = vtx_slots[3];
            } else {
                pDlCursor[0].words.dl_cmd_word_u32 = arg8_v | F5_G_TRI1;
                last_slot = vtx_slots[0];
            }
            pDlCursor[1].words.vertex_slots_word_u32 = w3_hi | ((last_slot * 0x28) + 0x600);
        }

        if (has_uv != 0) {
            InstRec *inst;
            u32 *uv_dst;
            u32 w0 = pDlCursor[0].words.dl_cmd_word_u32;
            u16 tm_idx = *(u16 *)&pMat->texmat_idx;
            if ((u32)tm_idx >= coldtbl_ptr.texmat_count) {
                pc_warn_oob_material("dl_mesh_prim_emit", (u32)tm_idx, coldtbl_ptr.texmat_count);
                tm_idx = 0;
            }
            pDlCursor[0].words.dl_cmd_word_u32 = w0 | 0x200;
            inst = &((InstRec *)inst_rec_tbl)[((TriQuadTexMatEntry *)texmat_table)[tm_idx].inst_idx];
            uv_dst = (u32 *) &pDlCursor[2];
            if (inst->flags & F5_TEX_FLAG_ENVMAP) {
                pDlCursor[0].words.dl_cmd_word_u32 = w0 | 0xA00;
                for (i = 0; i < n_verts; i++) {
                    s32 nidx = i & -((flags0 & 0x20) != 0);
                    s8 *dst = (s8 *) uv_dst++;
                    if (pGeom->flags & 2) {
                        s32 off = nidx * 2;
                        Vec3f *src = F5_PTR(Vec3f, ((*(u16 *)&((u8 *)pNormIdx)[off]) * 12) + pGeom->norms);
                        u8 slot = vtx_slots[i];
                        u32 nx = (u32) (s32) (src->x * 256.0f);
                        tmp_n3[0] = (u16) nx;
                        tmp_n3[1] = (u16) (s32) (src->y * 256.0f);
                        tmp_n3[2] = (u16) (s32) (src->z * 256.0f);
                        dst[0] = clamp_n16(nx);
                        dst[1] = clamp_n16(tmp_n3[1]);
                        {
                            u32 r2 = tmp_n3[2];
                            s16 sv2 = (s16) r2;
                            if (sv2 < 0x100) {
                                if (sv2 >= -0x100) {
                                    dst[2] = (s8) ((r2 << 16) >> 17);
                                } else {
                                    dst[2] = -0x80;
                                }
                            } else {
                                dst[2] = 0x7F;
                            }
                        }
                        dst[3] = (s8) (slot * 8);
                        *(u32 *)dst = ((u32)(u8)dst[0] << 24) | ((u32)(u8)dst[1] << 16) |
                                      ((u32)(u8)dst[2] << 8)  |  (u32)(u8)dst[3];
                    } else if (pGeom->render_flags & 0x80) {
                        s32 off = nidx * 2;
                        s8 *src = F5_PTR(s8, ((*(u16 *)&((u8 *)pNormIdx)[off]) * 3) + pGeom->norms);
                        u8 slot = vtx_slots[i];
                        dst[0] = clamp_n8(&src[0]);
                        dst[1] = clamp_n8(&src[1]);
                        dst[2] = clamp_n8(&src[2]);
                        dst[3] = (s8) (slot * 8);
                        *(u32 *)dst = ((u32)(u8)dst[0] << 24) | ((u32)(u8)dst[1] << 16) |
                                      ((u32)(u8)dst[2] << 8)  |  (u32)(u8)dst[3];
                    } else {
                        s32 off = nidx * 2;
                        u16 *src = F5_PTR(u16, ((*(u16 *)&((u8 *)pNormIdx)[off]) * 8) + pGeom->norms);
                        u16 halfVal = src[0];
                        u8 slot = vtx_slots[i];
                        dst[0] = clamp_n16(halfVal);
                        dst[1] = clamp_n16(src[1]);
                        dst[2] = clamp_n16(src[2]);
                        dst[3] = (s8) (slot * 8);
                        *(u32 *)dst = ((u32)(u8)dst[0] << 24) | ((u32)(u8)dst[1] << 16) |
                                      ((u32)(u8)dst[2] << 8)  |  (u32)(u8)dst[3];
                    }
                }
            } else if (inst->flags & F5_TEX_FLAG_UV_PRESCALED) {
                for (i = 0; i < n_verts; i++) {
                    uv_dst[i] = ((u32) pUvPairs[i].tex_u << 16) | (u16) pUvPairs[i].tex_v;
                }
            } else {
                f32 us = (f32) (inst->w - 1) * 0.0078125f;
                f32 vs = (f32) (inst->h - 1) * 0.0078125f;
                for (i = 0; i < n_verts; i++) {
                    s16 *uv = &pUvPairs[i].tex_v;
                    u32 u = (u32) ((f32) uv[-1] * us) << 16;
                    *uv_dst++ = u | ((u32) ((f32) uv[0] * vs) & 0xFFFF);
                }
            }
        }
    }

    pDlCursor += cmd_qwords;
    {
        u16 *col16 = (u16 *) ((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)) + base_idx;
        u32 *col32 = (u32 *) ((void *)F5_PTR(struct DlCmdState, dl_cmd_state_block.self_ptr)) + base_idx;
        if (has_alpha != 0) {
            u32 *src = (u32 *) pVertColorData;
            col32[0] = src[0];
            if (per_vtx_col != 0) {
                for (i = 1; i < n_verts; i++) {
                    col32[i] = src[i];
                }
            } else if (flags0 & 0x20) {
                for (i = 1; i < n_verts; i++) {
                    col32[i] = col32[0];
                }
            }
        } else if (dl_cmd_state_block.mode_byte != 0) {
            u8 *src = (u8 *) pVertColorData;
            col16[0] = (u16) (((src[0] >> 3) << 11) | ((src[1] >> 2) << 5) | (src[2] >> 3));
            if (per_vtx_col != 0) {
                for (i = 1; i < n_verts; i++) {
                    u8 *c = src + (i * 4);
                    col16[i] = (u16) (((c[0] >> 3) << 11) | ((c[1] >> 2) << 5) | (c[2] >> 3));
                }
            } else if (flags0 & 0x20) {
                for (i = 1; i < n_verts; i++) {
                    col16[i] = col16[0];
                }
            }
        } else {
            u32 *src = (u32 *) pVertColorData;
            col32[0] = src[0] | 0xFF000000U;
            if (per_vtx_col != 0) {
                for (i = 1; i < n_verts; i++) {
                    col32[i] = src[i] | 0xFF000000U;
                }
            } else if (flags0 & 0x20) {
                for (i = 1; i < n_verts; i++) {
                    col32[i] = col32[0];
                }
            }
        }
    }
    return pDlCursor;
}
/* --- member 27: dl_mesh_prim_emit --- */


#define DL_CHECK_CUR_WM(cur, wm) \
    if ((cur) >= *(wm)) { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        (cur)->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, &_chunk->cmds[31]); \
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk, _chunk); \
        (cur) = _chunk->cmds; \
    }

Gfx *dl_mesh_prim_emit(Gfx *cur, MeshSubDesc *desc, HobNode *geom_ctx, u32 *prev_mode_cell, F5_PTR_CELL(Gfx) *wm) {
    F5ColorRGBA clr_buf[16];
    u16 vtx_buf[32];
    u16 nrm_buf[32];
    F5ColorRGBA aux_buf[16];
    MeshSubDesc emit_desc;
    u32 odd_tail;
    u32 layout = desc->layout;
    u32 vtx_stream = (u32)((u8 *)desc + ((layout >> 16) & 0xFC));
    u32 nrm_stream = (u32)((u8 *)desc + ((layout & 0xFC0) >> 4));
    u32 clr_stream = (u32)((u8 *)desc + ((layout >> 10) & 0xFC));
    u32 aux_stream = (u32)((u32 *)desc + (layout & 0x3F));
    u32 flags;
    u32 n_verts;
    u32 limit;
    u32 i;
    s32 batch_cnt;

    if ((*prev_mode_cell ^ desc->flags) & 0x80) {
        DL_CHECK_CUR_WM(cur, wm);
        if (desc->flags & 0x80) {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
            _p->words.dl_arg_word = 0xFFFFDFFFU;
        } else {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_SETGEOMETRYMODE;
            _p->words.dl_arg_word = 0x2000;
        }
    }
    if (desc->flags & 2) {
        if (!(geom_ctx->flags & 0x10000) && coldtbl_ptr.alt_othermode_en != 0) {
            DL_CHECK_CUR_WM(cur, wm);
            {
                Gfx *_p = cur++;
                _p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                _p->words.dl_arg_word = ((F5ColorRGBA *)clr_stream)->a;
            }
        }
    }
    *prev_mode_cell = desc->flags;
    flags = desc->flags;
    if (flags & 0x800) {
        n_verts = ((u8 *)&desc->texmat_idx)[2];
        emit_desc.flags = flags | 8;
        emit_desc.texmat_idx = desc->texmat_idx;
        batch_cnt = (((n_verts + 1) >> 1) - 1) & 0xFF;
        vtx_buf[0] = *(u16 *)vtx_stream;
        clr_buf[0] = *(F5ColorRGBA *)clr_stream;
        if (flags & 0x40) {
            nrm_buf[0] = *(u16 *)nrm_stream;
        }
        if (desc->flags & 4) {
            aux_buf[0] = *(F5ColorRGBA *)aux_stream;
        }
        for (i = 0; i < (n_verts & 0xFFFE); i += 2) {
                vtx_buf[1] = *(u16 *)(vtx_stream + ((i + 1) << 1));
                vtx_buf[2] = *(u16 *)(vtx_stream + ((i + 2) << 1));
                vtx_buf[3] = *(u16 *)(vtx_stream + ((i + 3) << 1));
                if (desc->flags & 0x10) {
                    clr_buf[1] = *(F5ColorRGBA *)(clr_stream + ((i + 1) << 2));
                    clr_buf[2] = *(F5ColorRGBA *)(clr_stream + ((i + 2) << 2));
                    clr_buf[3] = *(F5ColorRGBA *)(clr_stream + ((i + 3) << 2));
                }
                if ((desc->flags & 0x60) == 0x60) {
                    nrm_buf[1] = *(u16 *)(nrm_stream + ((i + 1) << 1));
                    nrm_buf[2] = *(u16 *)(nrm_stream + ((i + 2) << 1));
                    nrm_buf[3] = *(u16 *)(nrm_stream + ((i + 3) << 1));
                }
                if (desc->flags & 4) {
                    aux_buf[1] = *(F5ColorRGBA *)(aux_stream + ((i + 1) << 2));
                    aux_buf[2] = *(F5ColorRGBA *)(aux_stream + ((i + 2) << 2));
                    aux_buf[3] = *(F5ColorRGBA *)(aux_stream + ((i + 3) << 2));
                }
                cur = dl_tri_quad_vertex_slot_emit(cur, &emit_desc, vtx_buf, nrm_buf, clr_buf, aux_buf, geom_ctx, wm, batch_cnt);
                batch_cnt = 0;
        }
        if (n_verts & 1) {
            vtx_buf[1] = *(u16 *)(vtx_stream + (n_verts << 1));
            vtx_buf[2] = *(u16 *)(vtx_stream + ((n_verts + 1) << 1));
            if (desc->flags & 0x10) {
                clr_buf[1] = *(F5ColorRGBA *)(clr_stream + (n_verts << 2));
                clr_buf[2] = *(F5ColorRGBA *)(clr_stream + ((n_verts + 1) << 2));
            }
            if ((desc->flags & 0x60) == 0x60) {
                nrm_buf[1] = *(u16 *)(nrm_stream + (n_verts << 1));
                nrm_buf[2] = *(u16 *)(nrm_stream + ((n_verts + 1) << 1));
            }
            if (desc->flags & 4) {
                aux_buf[1] = *(F5ColorRGBA *)(aux_stream + (n_verts << 2));
                aux_buf[2] = *(F5ColorRGBA *)(aux_stream + ((n_verts + 1) << 2));
            }
            cur = dl_tri_quad_vertex_slot_emit(cur, desc, vtx_buf, nrm_buf, clr_buf, aux_buf, geom_ctx, wm, 0);
        }
        return cur;
    } else {
        return dl_tri_quad_vertex_slot_emit(cur, desc, (void *)vtx_stream, (void *)nrm_stream, (void *)clr_stream, (void *)aux_stream, geom_ctx, wm, 0);
    }
}
/* --- member 28: dl_chunk_light_chain_emit --- */


typedef struct LightRecord {
    u8 bytes[24];
} LightRecord;

typedef struct LightNode {
    u32 next;
} LightNode;


#define DL_CHECK_CUR1(cur) \
    { \
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark; \
        if ((cur) >= F5_PTR_LOAD(_wm, Gfx)) { \
            s32 _lane; \
            DisplayListChunk *_chunk; \
            (cur)->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
            (cur)->words.dl_arg_word = 0; \
            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
            _chunk = dl_chunk_pop(); \
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
                _chunk->prev = (F5Ptr32)0; \
            } else { \
                DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
                _tail->next = (F5Ptr32)(u32)_chunk; \
                _chunk->prev = (F5Ptr32)(u32)_tail; \
            } \
            _chunk->next = (F5Ptr32)0; \
            F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]); \
            F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk, _chunk); \
            (cur) = _chunk->cmds; \
        } \
    }

Gfx *dl_chunk_light_chain_emit(Gfx *cur, MeshDesc *desc) {
    u8 is_lit = (desc->render_flags & 0x102) != 0;
    s32 span_base;
    s32 row_iter;
    s32 loop_idx;
    LightRecord *rec;
    LightRecord *batch_base;
    LightNode *node;

    if (tier0_bucket_ptr.ptr == 0 || tier0_bucket_ptr.count >= 10) {
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        DisplayListChunk *chunk = dl_chunk_pop();
        F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *tbl = (F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *)dl_lane_b_chunk_head_ptrs;
        F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *head_pp = &tbl[lane];
        DisplayListChunk *old_head;
        if (F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) != 0) {
            F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk)->prev = (F5Ptr32)(u32)chunk;
        }
        old_head = F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk);
        tier0_bucket_ptr.ptr = (u32)chunk->cmds;
        tier0_bucket_ptr.count = 0;
        F5_PTR_STORE(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, chunk);
        chunk->next = (F5Ptr32)(u32)old_head;
    }

    node = F5_PTR(struct LightNode, desc->light_list);
    span_base = 0;
    row_iter = 0;
    loop_idx = 0;
    batch_base = &F5_PTR(LightRecord, tier0_bucket_ptr.ptr)[tier0_bucket_ptr.count];
    rec = batch_base;

    do {
        if (node != 0) {
            do {
                if (row_iter >= 24) {
                    goto done;
                }
                if (!(desc->render_flags & 0x800) || loop_idx != 1) {
                    if (tier0_bucket_ptr.count >= 10) {
                        Gfx *p;
                        u32 cmd_w0;
                        u32 span_bytes;
                        s32 lane;
                        DisplayListChunk *chunk;
                        F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *head_pp;
                        DisplayListChunk *old_head;
                        DL_CHECK_CUR1(cur);
                        p = cur++;
                        cmd_w0 = (((span_base * 24 + 0xB00) & 0xFFF) << 8) | 0x01300000U;
                        p->words.dl_cmd_word = cmd_w0;
                        span_bytes = (row_iter - span_base) * 24;
                        {
                            u32 masked = (span_bytes & 0x1F8) - 1;
                            if (span_bytes != 0) {
                                p->words.dl_cmd_word = cmd_w0 | (masked & 0xFF);
                            }
                        }
                        p->words.dl_arg_word = (row_iter << 24) | ((u32)batch_base & 0xFFFFFF);
                        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                        chunk = dl_chunk_pop();
                        head_pp = (F5_PTR_CELL(F5_PTR_CELL(DisplayListChunk)) *)&dl_lane_b_chunk_head_ptrs[lane];
                        if (F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) != 0) {
                            F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk)->prev = (F5Ptr32)(u32)chunk;
                        }
                        old_head = F5_PTR_LOAD(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk);
                        tier0_bucket_ptr.ptr = (u32)chunk->cmds;
                        tier0_bucket_ptr.count = 0;
                        F5_PTR_STORE(F5_PTR_LOAD(head_pp, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, chunk);
                        chunk->next = (F5Ptr32)(u32)old_head;
                        batch_base = (LightRecord *)chunk->cmds;
                        rec = batch_base;
                        span_base = row_iter;
                    }
                    rsp_light_record_pack(rec, node, is_lit);
                    rec++;
                    row_iter++;
                    tier0_bucket_ptr.count++;
                }
                node = F5_PTR(LightNode, node->next);
            } while (node != 0);
        }
        node = (LightNode *)g_dl_segment_light_list;
        loop_idx++;
    } while (loop_idx < 2);
done:

    if (row_iter > 0) {
        Gfx *p;
        u32 cmd_w0;
        u32 span_bytes;
        DL_CHECK_CUR1(cur);
        p = cur++;
        cmd_w0 = (((span_base * 24 + 0xB00) & 0xFFF) << 8) | 0x01300000U;
        p->words.dl_cmd_word = cmd_w0;
        span_bytes = (row_iter - span_base) * 24;
        {
            u32 masked = (span_bytes & 0x1F8) - 1;
            if (span_bytes != 0) {
                p->words.dl_cmd_word = cmd_w0 | (masked & 0xFF);
            }
        }
        p->words.dl_arg_word = (row_iter << 24) | ((u32)batch_base & 0xFFFFFF);
    } else {
        Gfx *p;
        DL_CHECK_CUR1(cur);
        p = cur++;
        p->words.dl_cmd_word = 0x013B0000U;
        p->words.dl_arg_word = 0;
    }
    return cur;
}
/* --- member 29: rsp_light_record_pack --- */
typedef struct RspLightSource {
    u32 next;
    s8 enabled;
    u8 pad_5[0x0F];
    f32 dir[3];
    f32 col[3];
    u8 pad_2c[0x08];
    f32 prim_dir[3];
    f32 sec_dir[3];
    f32 atten_range;
} RspLightSource;
typedef union {
    struct {
        s16 prim_dir_x, prim_dir_y, prim_dir_z, reserved6;
        s16 dx, dy, dz, reservedE;
        u8 red, green, blue, type;
        u32 atten;
    } l;
    u32 raw[6];
} LightPack;


void rsp_light_record_pack(void *pLightPack_v, void *pLightSrc_v, u8 packDirFlagByte) {
    LightPack *pLightPack = (LightPack *)pLightPack_v;
    RspLightSource *pLightSrc = (RspLightSource *)pLightSrc_v;
    switch ((*(u8 *)&pLightSrc->enabled)) {
    case F5_LIGHT_AMBIENT:
        pLightPack->l.type = 0;
        break;
    case F5_LIGHT_DIRECTIONAL:
        pLightPack->l.type = 1;
        pLightPack->l.prim_dir_x = (s16)(pLightSrc->prim_dir[0] * F5_S16_MAX_F);
        pLightPack->l.prim_dir_y = (s16)(pLightSrc->prim_dir[1] * F5_S16_MAX_F);
        pLightPack->l.prim_dir_z = (s16)(pLightSrc->prim_dir[2] * F5_S16_MAX_F);
        pLightPack->l.reserved6 = 0;
        if (packDirFlagByte != 0) {
            pLightPack->l.dx = (s16)(pLightSrc->sec_dir[0] * F5_S16_MAX_F);
            pLightPack->l.dy = (s16)(pLightSrc->sec_dir[1] * F5_S16_MAX_F);
            pLightPack->l.dz = (s16)(pLightSrc->sec_dir[2] * F5_S16_MAX_F);
            pLightPack->l.reservedE = 0;
        }
        break;
    case F5_LIGHT_POINT:
    case F5_LIGHT_POINT_OMNI:
        pLightPack->l.type = ((*(u8 *)&pLightSrc->enabled) == 5) ? 4 : 3;
        pLightPack->l.prim_dir_x = (s16)(pLightSrc->prim_dir[0] * 256.0f);
        pLightPack->l.prim_dir_y = (s16)(pLightSrc->prim_dir[1] * 256.0f);
        pLightPack->l.prim_dir_z = (s16)(pLightSrc->prim_dir[2] * 256.0f);
        pLightPack->l.reserved6 = 0;
        if (packDirFlagByte != 0) {
            pLightPack->l.dx = (s16)(pLightSrc->sec_dir[0] * 256.0f);
            pLightPack->l.dy = (s16)(pLightSrc->sec_dir[1] * 256.0f);
            pLightPack->l.dz = (s16)(pLightSrc->sec_dir[2] * 256.0f);
            pLightPack->l.reservedE = 0;
        }
        pLightPack->l.atten = (u32)(-F5_FX16_SCALE_F / pLightSrc->atten_range);
        break;
    }
    pLightPack->l.red = (u8)(u32)(pLightSrc->col[0] * 255.0f);
    pLightPack->l.green = (u8)(u32)(pLightSrc->col[1] * 255.0f);
    pLightPack->l.blue = (u8)(u32)(pLightSrc->col[2] * 255.0f);
}

/* --- member 30: rsp_render_state_block_build --- */


Gfx *rsp_render_state_block_build(Gfx *cur, u32 flags, u8 *out_ff, u8 *out_7f) {
    u32 set_bits;
    u32 clr_bits;

    {
        Gfx *_p = cur++;
        set_bits = 0;
        clr_bits = 0;
        _p->words.dl_cmd_word = G_RDPPIPESYNC;
        _p->words.dl_arg_word = 0;
    }

    if (flags & 0x200000) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SOMH_TEXTPERSP;
            _p->words.dl_arg_word = 0;
        }
        set_bits = 0x1000;
    } else {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SOMH_TEXTPERSP;
            _p->words.dl_arg_word = 0x80000;
        }
        clr_bits = 0x1000;
    }

    if (!(flags & 0x8000)) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SOMH_TEXTFILT;
            _p->words.dl_arg_word = 0x2000;
        }
    } else {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SOMH_TEXTFILT;
            _p->words.dl_arg_word = 0;
        }
    }

    if (flags & 0x80000) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SOML_ZSRCSEL;
            _p->words.dl_arg_word = 4;
        }
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_SETPRIMDEPTH;
            _p->words.dl_arg_word = (u32)F5_BE_SUBWORD_U16(g_dl_prim_depth_word, g_dl_prim_depth_z) << 16;
        }
        clr_bits |= 1;
    } else {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SOML_ZSRCSEL;
            _p->words.dl_arg_word = 0;
        }
        set_bits |= 1;
    }

    {
        u32 idx_a = flags & 0x1C00000;
        u32 val_a = (idx_a != 0) ? render_state_operand_sel_tbl_a[(idx_a >> 22) - 1] : coldtbl_ptr.othermode_def_a;
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SOMH_RGBDITHER;
            _p->words.dl_arg_word = val_a;
        }
    }

    {
        u32 idx_b = flags & 0xE000000;
        u32 val_b = (idx_b != 0) ? render_state_operand_sel_tbl_b[(idx_b >> 25) - 1] : coldtbl_ptr.othermode_def_b;
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_G_SOMH_ALPHADITHER;
            _p->words.dl_arg_word = val_b;
        }
    }

    if (!(flags & 0x10000) && coldtbl_ptr.alt_othermode_en != 0) {
        set_bits |= 0x10000;
        tex_state_id_edc = 0x82;
    } else {
        clr_bits |= 0x10000;
        tex_state_id_edc = 1;
    }

    if (set_bits != 0) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_SETGEOMETRYMODE;
            _p->words.dl_arg_word = set_bits;
        }
    }
    if (clr_bits != 0) {
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
            _p->words.dl_arg_word = ~clr_bits;
        }
    }

    switch (flags & 0x30000000) {
    case F5_RENDER_AA_FULL:
        coldtbl_ptr.othermode_state = 1;
        break;
    case F5_RENDER_AA_REDUCED:
        coldtbl_ptr.othermode_state = 2;
        break;
    case F5_RENDER_AA_OFF:
        coldtbl_ptr.othermode_state = 0;
        break;
    default:
        coldtbl_ptr.othermode_state = coldtbl_ptr.default_othermode_state;
        break;
    }

    *out_7f = 0x7F;
    *out_ff = 0xFF;
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = F5_MW_POST_LIGHT_TINT;
        _p->words.dl_arg_word = 0xFFFFFFFFU;
        g_dl_tex_cur_fmt = -1;
        g_dl_modrgba_reset_latch = 0;
    }
    return cur;
}
/* --- member 31: bucket_dl_emit --- */


typedef struct TexMatEntryBucketDlEmit {
    u16 flags;
    u16 mat_id;
} TexMatEntryBucketDlEmit;


#define DL_CHECK_CUR_N_WM(cur, n, wm) \
    if ((cur) + (n) >= *(wm)) { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        F5_PTR_CELL(DisplayListChunk) *_slot; \
        (cur)->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_tail_ptr_slots[_lane]; \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, &_chunk->cmds[31]); \
        F5_PTR_STORE(_slot, DisplayListChunk, _chunk); \
        (cur) = _chunk->cmds; \
    }

Gfx *bucket_dl_emit(Gfx *cur, u16 mat_idx, u32 mode_flags, u32 emit_opts, u8 *memo_a, u8 *memo_b, u32 passthru_b, F5_PTR_CELL(Gfx) *wm, s32 pass_hi) {
    DL_CHECK_CUR_N_WM(cur, 1, wm);
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = 0;
        _p->words.dl_arg_word = 0;
    }
    {
        Gfx *_p = cur++;
        _p->words.dl_cmd_word = F5_G_RDPPIPESYNC_TAG;
        _p->words.dl_arg_word = mat_idx | (pass_hi << 16);
    }
    if ((u32)mat_idx >= coldtbl_ptr.texmat_count) {
        pc_warn_oob_material("bucket_dl_emit", (u32)mat_idx, coldtbl_ptr.texmat_count);
        mat_idx = 0;
    }
    if ((((TexMatEntryBucketDlEmit *)texmat_table)[mat_idx].flags & 1) && !(emit_opts & 4)) {
        cur = dl_instance_material_state_emit(cur, ((TexMatEntryBucketDlEmit *)texmat_table)[mat_idx].mat_id, emit_opts, passthru_b, wm, 0);
        if (*memo_a != tex_state_id_edc || *memo_b != dl_tex_blend_mode) {
            cur = rsp_othermode_cond_write(cur, mode_flags, emit_opts, wm);
            *memo_a = tex_state_id_edc;
            *memo_b = dl_tex_blend_mode;
        }
    } else {
        dl_tex_blend_mode = 0;
        if (*memo_a != tex_state_id_edc || *memo_b != 0) {
            DL_CHECK_CUR_N_WM(cur, 0, wm);
            {
                Gfx *_p = cur++;
                _p->words.dl_cmd_word = F5_G_SOML_ALPHACOMPARE;
                _p->words.dl_arg_word = 0;
            }
            cur = rsp_othermode_cond_write(cur, mode_flags, emit_opts, wm);
            *memo_a = tex_state_id_edc;
            *memo_b = 0;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = 0xFCFFFFFFU;
            _p->words.dl_arg_word = 0xFFFE793CU;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = G_TEXTURE;
            _p->words.dl_arg_word = 0;
        }
        g_dl_tex_cur_fmt = -1;
        if (g_dl_modrgba_reset_latch != 0) {
            DL_CHECK_CUR_N_WM(cur, 0, wm);
            {
                Gfx *_p = cur++;
                _p->words.dl_cmd_word = F5_MW_POST_LIGHT_TINT;
                _p->words.dl_arg_word = 0xFFFFFFFFU;
            }
            g_dl_modrgba_reset_latch = 0;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        {
            Gfx *_p = cur++;
            _p->words.dl_cmd_word = F5_MW_PENDING_SUBDL;
            _p->words.dl_arg_word = 0;
        }
    }
    return cur;
}
/* --- member 32: material_stamp_pair_emit --- */


typedef struct TexMatEntryMaterialStampPairEmit {
    u16 flags;
    u16 mat_id;
} TexMatEntryMaterialStampPairEmit;


#define DL_EMIT_CUR(cur, w0v, w1v) \
    { \
        Gfx *_p = (cur)++; \
        _p->words.dl_cmd_word = (w0v); \
        _p->words.dl_arg_word = (w1v); \
    }

Gfx *material_stamp_pair_emit(Gfx *cur, u16 mat_idx, u32 mode_flags, u32 emit_opts, u8 *state_memo, u32 passthru_b, F5_PTR_CELL(Gfx) *wm, s32 pass_hi) {
    emit_opts |= 1;
    DL_CHECK_CUR_N_WM(cur, 1, wm);
    DL_EMIT_CUR(cur, 0, 0);
    DL_EMIT_CUR(cur, F5_G_RDPPIPESYNC_TAG, mat_idx | (pass_hi << 16));
    if ((u32)mat_idx >= coldtbl_ptr.texmat_count) {
        pc_warn_oob_material("material_stamp_pair_emit", (u32)mat_idx, coldtbl_ptr.texmat_count);
        mat_idx = 0;
    }
    if ((((TexMatEntryMaterialStampPairEmit *)texmat_table)[mat_idx].flags & 1) && !(emit_opts & 4)) {
        cur = dl_instance_material_state_emit(cur, ((TexMatEntryMaterialStampPairEmit *)texmat_table)[mat_idx].mat_id, emit_opts, passthru_b, wm, 0);
        if (*state_memo != tex_state_id_edc) {
            cur = rsp_othermode_state_write(cur, mode_flags, emit_opts, wm);
            *state_memo = tex_state_id_edc;
        }
    } else {
        if (!(tex_state_id_edc & 0x80)) {
            tex_state_id_edc = 1;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        DL_EMIT_CUR(cur, F5_G_SOML_ALPHACOMPARE, 0);
        if (*state_memo != tex_state_id_edc) {
            cur = rsp_othermode_state_write(cur, mode_flags, emit_opts, wm);
            *state_memo = tex_state_id_edc;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        if (!(mode_flags & 0x10000) && coldtbl_ptr.alt_othermode_en != 0) {
            DL_EMIT_CUR(cur, 0xFCFFFFFFU, 0xFFFE7638U);
        } else {
            DL_EMIT_CUR(cur, 0xFCFFFFFFU, 0xFFFE793CU);
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        DL_EMIT_CUR(cur, G_TEXTURE, 0);
        g_dl_tex_cur_fmt = -1;
        if (g_dl_modrgba_reset_latch != 0) {
            DL_CHECK_CUR_N_WM(cur, 0, wm);
            DL_EMIT_CUR(cur, F5_MW_POST_LIGHT_TINT, 0xFFFFFFFFU);
            g_dl_modrgba_reset_latch = 0;
        }
        DL_CHECK_CUR_N_WM(cur, 0, wm);
        DL_EMIT_CUR(cur, F5_MW_PENDING_SUBDL, 0);
    }
    return cur;
}

/* --- member 33: sprite_layer_tile_dl_emit --- */


typedef struct StampLayerTexMatEntry
{
  u16 flags;
  u16 mat_id;
} StampLayerTexMatEntry;


typedef struct StampLayerNode
{
  u32 next;
  union
  {
    struct
    {
      u16 x;
      u16 y;
    } pos;
    u32 xy;
  } u;
} StampLayerNode;

void sprite_layer_tile_dl_emit(SpriteLayerRec *pLayer, SpriteListRec *pSpriteCtx)
{
  u16 out_bytes;
  u32 prev_color_slot;
  s32 tile_id;
  u32 max_mat;
  u32 state_mode;
  CoordPair *coords_ptr;
  u8 *tail_ptr;
  u32 next_mat;
  f32 w;
  f32 base_x;
  f32 base_y;
  f32 h;
  f32 qx;
  f32 qy;
  f32 qx_end;
  f32 qy_end;
  u32 min_mat;
  StampLayerNode *node;
  StampLayerNode *cursor;
  f32 row;
  f32 col;
  u32 slot_idx;
  u32 mat;
  s32 idx;
  Gfx *dl_start;
  F5ColorRGBA *col_ptr;
  u32 mat_id;
  coords_ptr = (void *) 0;
  h = 0.0f;
  w = 0.0f;
  if (pLayer->flags & 0x200)
  {
    pLayer->shadow_col.a = (pLayer->colors[0].a * pLayer->alpha) >> 8;
  }
  idx = 0;
  cursor = (StampLayerNode *) stamp_tag_sweep();
  min_mat = 0xFFFFU;
  max_mat = 0;
  prev_color_slot = 0xFFFFFFFFU;
  tail_ptr = &((u8 *) (&out_bytes))[1];
  for (row = 0.0f; row < ((f32) pLayer->h); row += 1.0f)
  {
    for (col = 0.0f; col < ((f32) pLayer->w); col += 1.0f)
    {
      tile_id = F5_PTR(u16, pLayer->tiles)[idx] & F5_TILE_MASK;
      if (tile_id != F5_TILE_EMPTY)
      {
        if ((u32)tile_id >= coldtbl_ptr.texmat_count)
        {
          pc_warn_oob_material("sprite_layer_tile_dl_emit.scan", (u32)tile_id, coldtbl_ptr.texmat_count);
          idx++;
          continue;
        }
        if (((StampLayerTexMatEntry *)texmat_table)[tile_id].flags & 1)
        {
          mat = ((StampLayerTexMatEntry *)texmat_table)[tile_id].mat_id + 1;
        }
        else
        {
          mat = 0;
        }
        if (mat < min_mat)
        {
          min_mat = mat;
        }
        if (max_mat < mat)
        {
          max_mat = mat;
        }
        if (g_dl_emit_stat_count != 0 &&
            (u32)cursor >= emit_base_statics_ptr_w + (u32)g_dl_emit_stat_count * 8U)
        {
          idx++;
          continue;
        }
        node = cursor++;
        node->u.pos.x = (u32) col;
        node->u.pos.y = (u32) row;
        if (F5_PTR_GET(stamp_table_heads_ptr[1], u8)[mat] == g_dl_stamp_gen_tag)
        {
          node->next = (u32)F5_PTR_IDX_LOAD(F5_PTR_GET(stamp_table_heads_ptr[0], u8), mat, StampLayerNode);
        }
        else
        {
          node->next = 0;
          F5_PTR_GET(stamp_table_heads_ptr[1], u8)[mat] = g_dl_stamp_gen_tag;
        }
        F5_PTR_IDX_STORE(F5_PTR_GET(stamp_table_heads_ptr[0], u8), mat, StampLayerNode, node);
      }
      idx++;
    }

  }

  {
    F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
    s32 _lane;
    DisplayListChunk *_chunk;
    _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    _chunk = dl_chunk_pop();
    if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
    {
      F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
      _chunk->prev = (F5Ptr32)0;
    }
    else
    {
      DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
      _tail->next = (F5Ptr32)(u32)_chunk;
      _chunk->prev = (F5Ptr32)(u32)_tail;
    }
    _chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
    F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
  }
  ;
  dl_start = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
  state_mode = 0x210000;
  if (!(pLayer->flags & 4))
  {
    state_mode |= 0x230000;
  }
  if (!(pLayer->flags & 8))
  {
    state_mode |= 0x40000;
  }
  if (pLayer->flags & 0x20)
  {
    state_mode |= 0x8000;
  }
  state_mode |= pLayer->flags & 0x1C00000;
  state_mode |= pLayer->flags & 0xE000000;
  if (pLayer->flags & 0xC)
  {
    f32 depth = pLayer->depth;
    u32 *cfg_p = ((u32 *)(&g_dl_prim_depth_word));
    f32 scale;
    if (depth < g_dl_cam_near_z)
    {
      scale = g_dl_cam_near_z * 256.0f;
    }
    else
    {
      scale = depth * 256.0f;
    }
    scale = ((g_dl_persp_z_coef * scale) + g_dl_persp_z_bias) / scale;
    {
      f32 c = -1.0f;
      if (!(scale < (-1.0f)))
      {
        if (scale > 1.0f)
        {
          c = 1.0f;
        }
        else
        {
          c = scale;
        }
      }
      *cfg_p = ((u32) (((c * 511.0f) + 511.0f) * 32.0f)) & 0xFFFFU;
    }
    state_mode |= 0x80000;
  }
  F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), state_mode, (u8 *) (&out_bytes), tail_ptr));
  if (!(pLayer->flags & 0x40))
  {
    if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
    {
      Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
      F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
      s32 _lane;
      DisplayListChunk *_chunk;
      _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
      _cur->words.dl_arg_word = 0;
      _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
      _chunk = dl_chunk_pop();
      if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
      {
        F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
        _chunk->prev = (F5Ptr32)0;
      }
      else
      {
        DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
        _tail->next = (F5Ptr32)(u32)_chunk;
        _chunk->prev = (F5Ptr32)(u32)_tail;
      }
      _chunk->next = (F5Ptr32)0;
      F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
      F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
      F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
    }
    ;
    if (pLayer->flags & 2)
    {
      Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
      p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
      p->words.dl_arg_word = (((((u32) pLayer->colors[0].r) << 24) | (((u32) pLayer->colors[0].g) << 16)) | (((u32) pLayer->colors[0].b) << 8)) | ((u32) pLayer->colors[0].a);
    }
    else
    {
      Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
      p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
      p->words.dl_arg_word = 0xFFFFFFFFU;
    }
  }
  base_x = (pLayer->pos_x + ((f32) pSpriteCtx->origin_x)) * 4.0f;
  base_y = (pLayer->pos_y + ((f32) pSpriteCtx->origin_y)) * 4.0f;
  if (pLayer->flags & 0x10)
  {
    coords_ptr = F5_PTR(CoordPair, pLayer->coords);
  }
  else
  {
    idx = 0;
    while (F5_PTR(u16, pLayer->tiles)[idx] == 0xFFFF)
    {
      idx++;
    }

    u16 first_tid = F5_PTR(u16, pLayer->tiles)[idx] & F5_TILE_MASK;
    if ((u32)first_tid >= coldtbl_ptr.texmat_count)
    {
      pc_warn_oob_material("sprite_layer_tile_dl_emit.grid_init", (u32)first_tid, coldtbl_ptr.texmat_count);
      first_tid = 0;
    }
    mat_id = ((StampLayerTexMatEntry *)texmat_table)[first_tid].mat_id;
    w = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].w << 2)) * pLayer->scale_x;
    h = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].h << 2)) * pLayer->scale_y;
    if (pLayer->flags & 0x2000)
    {
      base_x += w * ((f32) (pLayer->w - 1));
    }
    if (pLayer->flags & 0x4000)
    {
      base_y += h * ((f32) (pLayer->h - 1));
    }
  }
  if (!(pLayer->flags & 1))
  {
    if (pLayer->flags & 0x400)
    {
      Gfx *p;
      if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
      {
        Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
        s32 _lane;
        DisplayListChunk *_chunk;
        _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        _cur->words.dl_arg_word = 0;
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        _chunk = dl_chunk_pop();
        if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
        {
          F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
          _chunk->prev = (F5Ptr32)0;
        }
        else
        {
          DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
          _tail->next = (F5Ptr32)(u32)_chunk;
          _chunk->prev = (F5Ptr32)(u32)_tail;
        }
        _chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
      }
      ;
      p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
      p->words.dl_cmd_word = F5_MW_OTHERMODE_COND;
      p->words.dl_arg_word = 1;
    }
    if (g_dl_renderer_table_cursor < PC_DL_RENDERER_TABLE_CAP)
    {
      s_pc_dl_renderer_table[(s16) (g_dl_renderer_table_cursor++)] = (u32)dl_start;
    }
    /* [pc_port widescreen] Corner-anchored HUD layers override to left/right
     * viewport edges; fullscreen pause/inventory sepia snapshot tiles stretch
     * edge-to-edge 1:1 instead of squishing into the 4:3 center. */
    if (pLayer->flags & F5_LAYER_PC_ANCHOR_LEFT) {
        g_pc_quad_stretch_hint = 2;
    } else if (pLayer->flags & F5_LAYER_PC_ANCHOR_RIGHT) {
        g_pc_quad_stretch_hint = 3;
    } else if (!(pLayer->flags & 0x10) &&
        (pLayer->flags & 0x400002U) == 0x400002U &&
        pLayer->colors[0].r == 0x80 &&
        pLayer->colors[0].g == 0x5D &&
        pLayer->colors[0].b == 0x40 &&
        base_x <= 0.0f && base_y <= 0.0f &&
        (base_x + w * (f32)pLayer->w) >= (f32)(coldtbl_ptr.w << 2) - 4.0f &&
        (base_y + h * (f32)pLayer->h) >= (f32)(coldtbl_ptr.h << 2) - 4.0f) {
        g_pc_quad_stretch_hint = 1;
    } else {
        g_pc_quad_stretch_hint = 0;
    }
    for (mat = min_mat; mat <= max_mat; mat++)
    {
      next_mat = mat + 1;
      if (F5_PTR_GET(stamp_table_heads_ptr[1], u8)[mat] == g_dl_stamp_gen_tag)
      {
        node = F5_PTR_IDX_LOAD(F5_PTR_GET(stamp_table_heads_ptr[0], u8), mat, StampLayerNode);
        idx = node->u.pos.x + (node->u.pos.y * pLayer->w);
        tile_id = F5_PTR(u16, pLayer->tiles)[idx] & F5_TILE_MASK;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, bucket_dl_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u16) tile_id, state_mode, 2, tail_ptr, (u8 *) (&out_bytes), 0, &dl_capacity_watermark, 0));
        while (node != NULL)
        {
          if (pLayer->flags & 0x10)
          {
            mat_id = ((StampLayerTexMatEntry *)texmat_table)[tile_id].mat_id;
            idx = node->u.pos.x + (node->u.pos.y * pLayer->w);
            w = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].w << 2)) * pLayer->scale_x;
            qx = base_x + ((((f32) coords_ptr[idx].x) * pLayer->scale_x) * 4.0f);
            qy = base_y + ((((f32) coords_ptr[idx].y) * pLayer->scale_y) * 4.0f);
            h = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].h << 2)) * pLayer->scale_y;
            qx_end = qx + w;
            qy_end = qy + h;
            if (pLayer->flags & 0x40)
            {
              slot_idx = F5_PTR(u16, pLayer->tiles)[idx] >> 14;
              if (slot_idx != prev_color_slot)
              {
                col_ptr = &pLayer->colors[slot_idx];
                if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                {
                  Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                  F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                  s32 _lane;
                  DisplayListChunk *_chunk;
                  _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
                  _cur->words.dl_arg_word = 0;
                  _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                  _chunk = dl_chunk_pop();
                  if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                  {
                    F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                  }
                  else
                  {
                    DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                  }
                  _chunk->next = (F5Ptr32)0;
                  F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                  F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                  F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
                }
                ;
                {
                  Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                  p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                  p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) pLayer->colors[0].a);
                }
                prev_color_slot = slot_idx;
              }
            }
          }
          else
          {
            /* [pc_port] Compute tile end edges directly from base + step*(n+1)
             * so adjacent tiles share exact float32 coordinates with zero 1-px seams. */
            f32 nx = (f32) node->u.pos.x;
            if (pLayer->flags & 0x2000)
            {
              qx = base_x + ((-w) * nx);
              qx_end = base_x + ((-w) * (nx - 1.0f));
            }
            else
            {
              qx = base_x + (w * nx);
              qx_end = base_x + (w * (nx + 1.0f));
            }
            {
              f32 ny = (f32) node->u.pos.y;
              if (pLayer->flags & 0x4000)
              {
                qy = base_y + ((-h) * ny);
                qy_end = base_y + ((-h) * (ny - 1.0f));
              }
              else
              {
                qy = base_y + (h * ny);
                qy_end = base_y + (h * (ny + 1.0f));
              }
            }
          }
          dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), pLayer->scale_x, pLayer->scale_y, pLayer->flags);
          node = F5_PTR(StampLayerNode, node->next);
        }

      }
    }
    g_pc_quad_stretch_hint = 0;

    if (pLayer->flags & 0x400)
    {
      Gfx *p;
      if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
      {
        Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
        s32 _lane;
        DisplayListChunk *_chunk;
        _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        _cur->words.dl_arg_word = 0;
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        _chunk = dl_chunk_pop();
        if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
        {
          F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
          _chunk->prev = (F5Ptr32)0;
        }
        else
        {
          DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
          _tail->next = (F5Ptr32)(u32)_chunk;
          _chunk->prev = (F5Ptr32)(u32)_tail;
        }
        _chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
        F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
      }
      ;
      p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
      p->words.dl_cmd_word = F5_MW_OTHERMODE_COND;
      p->words.dl_arg_word = 0;
    }
  }
  else
  {
    if (pLayer->flags & 0x1000)
    {
      if (g_dl_renderer_table_cursor < PC_DL_RENDERER_TABLE_CAP)
      {
        s_pc_dl_renderer_table[(s16) (g_dl_renderer_table_cursor++)] = (u32)dl_start;
      }
    }
    else
    {
      idx = 0;
      if (pLayer->flags & 0xC)
      {
        idx = (s32) ((pLayer->depth * 256.0f) * F5_INV_FX10_F);
        idx = (idx < 0) ? (0) : ((idx >= 32) ? (31) : (idx));
      }
      if (stamp_index < PC_XLU_SPRITE_DRAW_CAP)
      {
        DrawNode *base = PC_XLU_SPRITE_DRAW_NODES;
        DrawNode *dn = &base[stamp_index];
        DrawNode *prev = F5_PTR(DrawNode, g_dl_seg_buckets[dl_segment_count].xlu[idx]);
        g_dl_seg_buckets[dl_segment_count].xlu[idx] = (u32)dn;
        base[stamp_index++].dl = (u32)dl_start;
        dn->next = (u32)prev;
      }
    }
    if (pLayer->flags & F5_LAYER_PC_ANCHOR_LEFT) {
        g_pc_quad_stretch_hint = 2;
    } else if (pLayer->flags & F5_LAYER_PC_ANCHOR_RIGHT) {
        g_pc_quad_stretch_hint = 3;
    } else {
        g_pc_quad_stretch_hint = 0;
    }
    for (mat = min_mat; mat <= max_mat; mat++)
    {
      next_mat = mat + 1;
      if (F5_PTR_GET(stamp_table_heads_ptr[1], u8)[mat] == g_dl_stamp_gen_tag)
      {
        node = F5_PTR_IDX_LOAD(F5_PTR_GET(stamp_table_heads_ptr[0], u8), mat, StampLayerNode);
        idx = node->u.pos.x + (node->u.pos.y * pLayer->w);
        tile_id = F5_PTR(u16, pLayer->tiles)[idx] & F5_TILE_MASK;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, material_stamp_pair_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), (u16) tile_id, state_mode, 2, tail_ptr, 0, &dl_capacity_watermark, 0));
        while (node != NULL)
        {
          f32 quad_sx = pLayer->scale_x;
          f32 quad_sy = pLayer->scale_y;
          if (pLayer->flags & 0x10)
          {
            f32 tx;
            f32 ty;
            mat_id = ((StampLayerTexMatEntry *)texmat_table)[tile_id].mat_id;
            idx = node->u.pos.x + (node->u.pos.y * pLayer->w);
            if (((InstRec *)inst_rec_tbl)[mat_id].flags & 0x00040000U)
            {
              quad_sx = pLayer->scale_x * 0.5f;
              quad_sy = pLayer->scale_y * 0.5f;
            }
            w = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].w << 2)) * quad_sx;
            tx = ((f32) coords_ptr[idx].x) * pLayer->scale_x;
            ty = ((f32) coords_ptr[idx].y) * pLayer->scale_y;
            h = ((f32) (((InstRec *)inst_rec_tbl)[mat_id].h << 2)) * quad_sy;
            tx *= 4.0f;
            ty *= 4.0f;
            qx = base_x + tx;
            qy = base_y + ty;
            if (((InstRec *)inst_rec_tbl)[mat_id].flags & 0x00040000U)
            {
              qx -= 4.0f * pLayer->scale_x;
              qy -= 4.0f * pLayer->scale_y;
            }
            qx_end = qx + w;
            qy_end = qy + h;
            if (pLayer->flags & 0x40)
            {
              slot_idx = F5_PTR(u16, pLayer->tiles)[idx] >> 14;
              if (slot_idx != prev_color_slot)
              {
                col_ptr = &pLayer->colors[slot_idx];
                if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                {
                  Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                  F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                  s32 _lane;
                  DisplayListChunk *_chunk;
                  _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
                  _cur->words.dl_arg_word = 0;
                  _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                  _chunk = dl_chunk_pop();
                  if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
                  {
                    F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                  }
                  else
                  {
                    DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                  }
                  _chunk->next = (F5Ptr32)0;
                  F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
                  F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
                  F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
                }
                ;
                {
                  Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                  p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
                  p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) ((pLayer->flags & 0x800) ? (col_ptr->a) : (pLayer->colors[0].a)));
                }
                prev_color_slot = slot_idx;
              }
            }
          }
          else
          {
            /* [pc_port] Compute tile end edges directly from base + step*(n+1)
             * so adjacent tiles share exact float32 coordinates with zero 1-px seams. */
            f32 nx = (f32) node->u.pos.x;
            if (pLayer->flags & 0x2000)
            {
              qx = base_x + ((-w) * nx);
              qx_end = base_x + ((-w) * (nx - 1.0f));
            }
            else
            {
              qx = base_x + (w * nx);
              qx_end = base_x + (w * (nx + 1.0f));
            }
            {
              f32 ny = (f32) node->u.pos.y;
              if (pLayer->flags & 0x4000)
              {
                qy = base_y + ((-h) * ny);
                qy_end = base_y + ((-h) * (ny - 1.0f));
              }
              else
              {
                qy = base_y + (h * ny);
                qy_end = base_y + (h * (ny + 1.0f));
              }
            }
          }
          if (pLayer->flags & 0x100)
          {
            if (pLayer->flags & 0x10)
            {
              slot_idx = F5_PTR(u16, pLayer->tiles)[idx] >> 14;
            }
            else
            {
              slot_idx = 0;
            }
            col_ptr = &pLayer->colors[slot_idx];
            if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
              Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
              F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
              s32 _lane;
              DisplayListChunk *_chunk;
              _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
              _cur->words.dl_arg_word = 0;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
              {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
              F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
            }
            ;
            {
              Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
              p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
              p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) pLayer->colors[0].a);
            }
            dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), quad_sx, quad_sy, pLayer->flags);
            col_ptr = &pLayer->shadow_col;
            if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
              Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
              F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
              s32 _lane;
              DisplayListChunk *_chunk;
              _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
              _cur->words.dl_arg_word = 0;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
              {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
              F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
            }
            ;
            {
              Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
              p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
              p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) col_ptr->a);
            }
            {
              f32 sdx1 = pc_snap_shadow_qpx(pLayer->shadow_dx, pLayer->scale_x);
              f32 sdy1 = pc_snap_shadow_qpx(pLayer->shadow_dy, pLayer->scale_y);
              qx += sdx1;
              qy += sdy1;
              dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) (qx_end + sdx1)), (s16) ((s32) (qy_end + sdy1)), quad_sx, quad_sy, pLayer->flags);
            }
          }
          else
            if (pLayer->flags & 0x80)
          {
            s32 sh_a;
            f32 sdx = pc_snap_shadow_qpx(pLayer->shadow_dx, pLayer->scale_x);
            f32 sdy = pc_snap_shadow_qpx(pLayer->shadow_dy, pLayer->scale_y);
            col_ptr = &pLayer->shadow_col;
            if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
              Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
              F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
              s32 _lane;
              DisplayListChunk *_chunk;
              _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
              _cur->words.dl_arg_word = 0;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
              {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
              F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
            }
            ;
            if (pLayer->flags & 0x800)
            {
              slot_idx = (pLayer->flags & 0x10) ? (F5_PTR(u16, pLayer->tiles)[idx] >> 14) : (0);
              sh_a = ((pLayer->colors + slot_idx)->a * pLayer->alpha) >> 8;
            }
            else
            {
              sh_a = col_ptr->a;
            }
            {
              Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
              p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
              p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) sh_a);
            }
            qx += sdx;
            qy += sdy;
            dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) (qx_end + sdx)), (s16) ((s32) (qy_end + sdy)), quad_sx, quad_sy, pLayer->flags);
            if (pLayer->flags & 0x10)
            {
              slot_idx = F5_PTR(u16, pLayer->tiles)[idx] >> 14;
            }
            else
            {
              slot_idx = 0;
            }
            col_ptr = &pLayer->colors[slot_idx];
            if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
              Gfx *_cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
              F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
              s32 _lane;
              DisplayListChunk *_chunk;
              _cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
              _cur->words.dl_arg_word = 0;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == NULL)
              {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
              F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
            }
            ;
            {
              Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
              p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
              p->words.dl_arg_word = (((((u32) col_ptr->r) << 24) | (((u32) col_ptr->g) << 16)) | (((u32) col_ptr->b) << 8)) | ((u32) ((pLayer->flags & 0x800) ? (col_ptr->a) : (pLayer->colors[0].a)));
            }
            qx -= sdx;
            qy -= sdy;
            dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), quad_sx, quad_sy, pLayer->flags);
          }
          else
          {
            dl_quad_emit((s16) ((s32) qx), (s16) ((s32) qy), (s16) ((s32) qx_end), (s16) ((s32) qy_end), quad_sx, quad_sy, pLayer->flags);
          }
          node = F5_PTR(StampLayerNode, node->next);
        }

      }
    }
    g_pc_quad_stretch_hint = 0;

  }
  F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = G_ENDDL;
  F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0;
}
/* --- member 34: sprite_render_dispatch --- */


void sprite_render_dispatch(SpriteListRec *ctx, u8 is_hi) {
    SpriteLayerRec *node;
    if (is_hi != 0) {
        node = ((SpriteLayerRec *)F5_PTR(void, ctx->list_hi));
    } else {
        node = ((SpriteLayerRec *)F5_PTR(void, ctx->list_lo));
    }
    if (node != 0) {
        if (is_hi != 0) {
            dl_seg_record_table[dl_segment_count].b_start = g_dl_renderer_table_cursor;
        } else {
            dl_seg_record_table[dl_segment_count].a_start = g_dl_renderer_table_cursor;
        }
        while (node != 0) {
            sprite_layer_tile_dl_emit(node, ctx);
            node = F5_PTR(struct SpriteLayerRec, node->next);
        }
        if (is_hi != 0) {
            dl_seg_record_table[dl_segment_count].b_end = g_dl_renderer_table_cursor;
        } else {
            dl_seg_record_table[dl_segment_count].a_end = g_dl_renderer_table_cursor;
        }
    } else {
        if (is_hi != 0) {
            dl_seg_record_table[dl_segment_count].b_end = 0;
            dl_seg_record_table[dl_segment_count].b_start = 0;
        } else {
            dl_seg_record_table[dl_segment_count].a_end = 0;
            dl_seg_record_table[dl_segment_count].a_start = 0;
        }
    }
}

/* --- member 35: dl_quad_emit --- */

void dl_quad_emit(s16 x0, s16 y0, s16 x1, s16 y1, f32 sx, f32 sy, s32 flags) {
    s16 clip_w = (s16)(coldtbl_ptr.w << 2);
    s16 clip_h = (s16)(coldtbl_ptr.h << 2);
    s32 u0;
    s32 val;
    u32 *gfx;

    if (x1 < 0 || y1 < 0) {
        return;
    }
    if (x0 >= clip_w || y0 >= clip_h) {
        return;
    }

    if (x0 < 0) {
        s32 res;
        if (flags & 0x2000) {
            res = (s16)(((x1 - 4) * 8) / sx);
        } else {
            res = (s16)((-x0 * 8) / sx);
        }
        u0 = res;
        x0 = 0;
    } else {
        s32 res;
        if (flags & 0x2000) {
            s32 x0_4 = x0 + 4;
            res = (s16)(((x1 - x0_4) * 8) / sx);
        } else {
            res = 0;
        }
        u0 = res;
    }

    if (y0 < 0) {
        s32 res;
        if (flags & 0x4000) {
            res = (s16)(((y1 - 4) * 8) / sy);
        } else {
            res = (s16)((-y0 * 8) / sy);
        }
        val = res;
        y0 = 0;
    } else {
        s32 res;
        if (flags & 0x4000) {
            s32 y0_4 = y0 + 4;
            res = (s16)(((y1 - y0_4) * 8) / sy);
        } else {
            res = 0;
        }
        val = res;
    }

    if (x1 > clip_w) {
        x1 = clip_w;
    }
    if (y1 > clip_h) {
        y1 = clip_h;
    }

    {
        u32 cur = ((u32 *)(&dl_write_cursor_ptr))[0];
        u32 *wm_q = ((u32 *)(&dl_capacity_watermark));
        if (cur + 8 >= *wm_q) {
            u32 *p = (u32 *)cur;
            s32 lane;
            DisplayListChunk *chunk;
            p[0] = F5_G_JUMP_CHUNK;
            p[1] = 0;
            lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            chunk = dl_chunk_pop();
            if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == 0) {
                F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
                chunk->prev = (F5Ptr32)0;
            } else {
                DisplayListChunk *tail = (DisplayListChunk *)*(u32 *)g_dl_lane_tail_ptr_slots[lane];
                tail->next = (F5Ptr32)(u32)chunk;
                chunk->prev = (F5Ptr32)(u32)tail;
            }
            chunk->next = (F5Ptr32)0;
            *wm_q = (u32)chunk + 0x100;
            *(u32 *)g_dl_lane_tail_ptr_slots[lane] = (u32)chunk;
            ((u32 *)(&dl_write_cursor_ptr))[0] = (u32)chunk + 8;
        }
    }

    gfx = (u32 *)((u32 *)(&dl_write_cursor_ptr))[0];
    pc_gfx_tag_texrect_stretch((u32)gfx & 0xFFFFFFU, g_pc_quad_stretch_hint);
    {
        u32 hi = (x1 & 0xFFF) << 12;
        u32 lo = (y1 & 0xFFF) | 0xE4000000U;
        gfx[0] = hi | lo;
    }
    gfx[1] = ((x0 & 0xFFF) << 12) | (y0 & 0xFFF);
    gfx[2] = (u0 << 16) | (val & 0xFFFF);
    gfx[3] = ((flags & 0x2000) ? ((u32)(-1024.0f / sx) << 16) : ((u32)(1024.0f / sx) << 16))
           | ((flags & 0x4000) ? ((u32)(-1024.0f / sy) & 0xFFFF) : ((u32)(1024.0f / sy) & 0xFFFF));
    ((u32 *)(&dl_write_cursor_ptr))[0] += 0x10;
}

/* --- member 36: stamp_tag_sweep --- */


u32 stamp_tag_sweep(void)
{
  u32 i;
  g_dl_stamp_gen_tag++;
  if (g_dl_stamp_gen_tag == 0)
  {
    g_dl_stamp_gen_tag = 1;
  }
  for (i = 0; i < coldtbl_ptr.stamp_sweep_count; i++)
  {
    F5_PTR(u8, stamp_table_heads_ptr[1])[stamp_tag_cursor_a++] = 0;
    F5_PTR(u8, stamp_table_heads[1])[stamp_tag_cursor_b++] = 0;
    if (stamp_tag_cursor_a == coldtbl_ptr.stamp_count)
    {
      stamp_tag_cursor_a = 0;
    }
    if (stamp_tag_cursor_b == coldtbl_ptr.stamp_count)
    {
      stamp_tag_cursor_b = 0;
    }
  }
  return emit_base_statics_ptr_w;
}
/* --- member 37: stamp_bucket_writer --- */


typedef struct StampLink {
    u32 next;
    u32 rec;
} StampLink;

typedef struct TexMatEntryStampBucketWriter {
    u16 flags;
    u16 mat_id;
} TexMatEntryStampBucketWriter;


typedef struct StampBucketTbl {
    u32 heads;
    u32 tags;
} StampBucketTbl;


void stamp_bucket_writer(HobNode *obj, u8 *out_opaque, u8 *out_alpha) {
    StampLink *cursor = stamp_tag_sweep();
    MeshChunk *chunk;
    *out_alpha = 0;
    *out_opaque = 0;
    for (chunk = ((MeshChunk *)F5_PTR(void, obj->desc)); chunk != 0; chunk = F5_PTR(struct MeshChunk, chunk->next)) {
        MeshPrim *prim = F5_PTR(MeshPrim, chunk->prims);
        u32 i;
        for (i = 0; i < chunk->prim_count; i++) {
            /* [pc_port] Capacity bound: retail invariant is stamped prims
             * per object <= emit bucket capacity (g_dl_emit_stat_count);
             * pc ogeo chunk prim_count can exceed it on attract-restart
             * meshes (7680 vs 1152 measured), overrunning the bucket into
             * the next heap block header -> crash in heap_alloc. Stop
             * stamping at capacity (excess prims still render via DL). */
            if (!(prim->flags & 0x100)) {
                if (g_dl_emit_stat_count != 0 &&
                    (u32)cursor >= emit_base_statics_ptr_w + g_dl_emit_stat_count * 8u)
                    return;
                s32 slot = prim->mat_idx;
                StampLink *link;
                u8 *sb_tags;
                if ((u32)slot >= coldtbl_ptr.texmat_count) {
                    pc_warn_oob_material("stamp_bucket_writer", (u32)slot, coldtbl_ptr.texmat_count);
                    slot = 0;
                } else if (((TexMatEntryStampBucketWriter *)texmat_table)[slot].flags & 1) {
                    slot = ((TexMatEntryStampBucketWriter *)texmat_table)[slot].mat_id + 1;
                } else {
                    slot = 0;
                }
                link = cursor++;
                link->rec = (u32)prim;
                if (prim->flags & 2) {
                    sb_tags = F5_PTR(u8, stamp_table_heads[1]);
                    if (sb_tags[slot] == g_dl_stamp_gen_tag) {
                        link->next = (u32)F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], slot, StampLink);
                    } else {
                        link->next = 0;
                        sb_tags[slot] = g_dl_stamp_gen_tag;
                    }
                    F5_PTR_IDX_STORE((u32)stamp_table_heads[0], slot, StampLink, link);
                    *out_alpha = 1;
                } else {
                    sb_tags = F5_PTR(u8, stamp_table_heads_ptr[1]);
                    if (sb_tags[slot] == g_dl_stamp_gen_tag) {
                        link->next = (u32)F5_PTR_IDX_LOAD((u32)stamp_table_heads_ptr[0], slot, StampLink);
                    } else {
                        link->next = 0;
                        sb_tags[slot] = g_dl_stamp_gen_tag;
                    }
                    F5_PTR_IDX_STORE((u32)stamp_table_heads_ptr[0], slot, StampLink, link);
                    *out_opaque = 1;
                }
            }
            prim = (MeshPrim *)((u8 *)prim + ((prim->stride_word & 0x3F000000) >> 22));
        }
    }
}

/* --- member 38: tile_stream_emit --- */


typedef struct StampLinkTileStreamEmit
{
  u32 next;
  u32 rec;
} StampLinkTileStreamEmit;
typedef struct TexMatEntryTileStreamEmit
{
  u16 flags;
  u16 mat_id;
} TexMatEntryTileStreamEmit;


typedef struct StampBucketTblTileStreamEmit
{
  u32 heads;
  u32 tags;
} StampBucketTblTileStreamEmit;

void tile_stream_emit(void *ctxWord, HobNode *obj, u8 hasOpaqueFlag, void *pFallbackObj)
{
  u8 has_opaque;
  u8 has_xlu;
  u8 memo_a;
  u8 memo_b;
  u32 prev_mode;
  u32 pad_flag;
  u32 obj_flags;
  F5_PTR_CELL(Gfx) wm;
  Gfx *cur;
  s32 prev_mat;
  u32 slot;
  StampLinkTileStreamEmit *link;
  MeshPrim *prim;
  u32 mat_idx;
  obj->frame_id = coldtbl_ptr.frame_counter;
  {
    u32 flags = obj->flags;
    if (flags & 8)
    {
      s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
      obj->xlu_chunk_head = (u32)(0);
      obj->flags = flags | 0x10;
      obj->opaque_chunk_head = (u32)(0);
      g_dl_lane_head_ptr_slots[lane] = (u32)&obj->opaque_chunk_head;
      g_dl_lane_tail_ptr_slots[lane] = (u32)((Gfx **)&dl_renderer_table_second[lane]);
      dl_lane_a_chunk_head_ptrs[lane] = (u32)&obj->xlu_chunk_head;
      g_dl_pool_a_lane_tail_ptr_slots[lane] = (u32)((Gfx **)&dl_renderer_table_first[lane]);
    }
  }
  stamp_bucket_writer(obj, &has_opaque, &has_xlu);
  obj_flags = obj->flags;
  pad_flag = (obj_flags & 8) ? ((u32) (&obj->u2c.slot.inst_slot_idx)) : (0);
  if (has_opaque != 0)
  {
    DisplayListChunk *chunk;
    {
      F5_PTR_CELL(Gfx) *wm_p = &wm;
      s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
      chunk = dl_chunk_pop();
      if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk)) == 0)
      {
        F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
      }
      else
      {
        DisplayListChunk *tail = (DisplayListChunk *) F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(Gfx));
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
      }
      cur = chunk->cmds;
      chunk->next = (F5Ptr32)0;
      F5_PTR_STORE(wm_p, Gfx, &chunk->cmds[31]);
      F5_PTR_STORE(&obj->dl_opaque, Gfx, cur);
      F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(Gfx), (F5_PTR_CELL(Gfx) *) chunk);
    }
    if (hasOpaqueFlag != 0)
    {
      child_link_walk(obj, cur, ctxWord, 0, (pFallbackObj != 0) ? (pFallbackObj) : (obj));
    }
    cur = dl_second_ctx_chunk_append(cur);
    if (obj->flags & 0x100)
    {
      Gfx *p = cur++;
      p->words.dl_cmd_word = F5_MW_VTX_BASE_ADDR;
      p->words.dl_arg_word = obj->moveword_arg;
    }
    cur = rsp_render_state_block_build(cur, obj_flags, &memo_a, &memo_b);
    {
      prev_mat = -1;
      for (slot = 0; slot < coldtbl_ptr.stamp_count; slot++)
      {
        if (F5_PTR(u8, stamp_table_heads_ptr[1])[slot] == g_dl_stamp_gen_tag)
        {
          link = F5_PTR_IDX_LOAD((u32)stamp_table_heads_ptr[0], slot, StampLinkTileStreamEmit);
          prim = F5_PTR(MeshPrim, link->rec);
          mat_idx = prim->mat_idx;
          if ((u32)mat_idx >= coldtbl_ptr.texmat_count)
          {
            pc_warn_oob_material("tile_stream_emit.opaque", (u32)mat_idx, coldtbl_ptr.texmat_count);
            mat_idx = 0;
          }
          {
            InstRec *inst = &((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].mat_id];
          }
          if (mat_idx != prev_mat)
          {
            cur = bucket_dl_emit(cur, mat_idx, obj_flags, ((prim->flags & 4) == 0) << 2, &memo_b, &memo_a, pad_flag, &wm, prim->flags >> 16);
            if (prev_mat != (-1))
            {
              if ((obj->render_flags & 0x200) && (((((TexMatEntryTileStreamEmit *)texmat_table)[prev_mat].flags & 1) && (((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[prev_mat].mat_id].flags & 0x8000)) || ((((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].flags & 1) && (((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].mat_id].flags & 0x8000))))
              {
                dl_prim_group_flush();
                cur = dl_group_open_vertex_hash_reserve(cur, obj, &wm);
                if (!(obj->flags & 0x100000))
                {
                  dl_matrix_cmd_pair_emit(obj);
                  cur = cblift_guarded_assign_site(cur, obj, &wm, dl_cmd_state_block.mode_byte);
                }
              }
            }
            else
            {
              cur = dl_group_open_vertex_hash_reserve(cur, obj, &wm);
              cur = cblift_guarded_assign_site(cur, obj, &wm, coldtbl_ptr.cblift_mode);
              prev_mode = ~prim->flags;
            }
            prev_mat = mat_idx;
          }
          do
          {
            cur = dl_mesh_prim_emit(cur, F5_PTR(MeshPrim, link->rec), obj, &prev_mode, &wm);
            link = F5_PTR(StampLinkTileStreamEmit, link->next);
          }
          while (link != 0);
        }
      }

    }
    dl_prim_group_flush();
    dl_matrix_cmd_pair_emit(obj);
    cur->words.dl_cmd_word = G_ENDDL;
    cur->words.dl_arg_word = 0;
  }
  else
  {
    F5_PTR_STORE(&obj->dl_opaque, Gfx, 0);
  }
  if (has_xlu != 0)
  {
    DisplayListChunk *chunk;
    {
      F5_PTR_CELL(Gfx) *wm_p = &wm;
      s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
      chunk = dl_chunk_pop();
      if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk)) == 0)
      {
        F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
      }
      else
      {
        DisplayListChunk *tail = (DisplayListChunk *) F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(Gfx));
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
      }
      cur = chunk->cmds;
      chunk->next = (F5Ptr32)0;
      F5_PTR_STORE(wm_p, Gfx, &chunk->cmds[31]);
      F5_PTR_STORE(&obj->dl_xlu, Gfx, cur);
      F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], F5_PTR_CELL(Gfx), (F5_PTR_CELL(Gfx) *) chunk);
    }
    if (hasOpaqueFlag != 0)
    {
      child_link_walk(obj, cur, ctxWord, 1, (pFallbackObj != 0) ? (pFallbackObj) : (obj));
    }
    cur = dl_second_ctx_chunk_append(cur);
    if (obj->flags & 0x100)
    {
      Gfx *p = cur++;
      p->words.dl_cmd_word = F5_MW_VTX_BASE_ADDR;
      p->words.dl_arg_word = obj->moveword_arg;
    }
    cur = rsp_render_state_block_build(cur, obj_flags, &memo_a, &memo_b);
    {
      prev_mat = -1;
      for (slot = 0; slot < coldtbl_ptr.stamp_count; slot++)
      {
        if (F5_PTR(u8, stamp_table_heads[1])[slot] == g_dl_stamp_gen_tag)
        {
          link = F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], slot, StampLinkTileStreamEmit);
          prim = F5_PTR(MeshPrim, link->rec);
          mat_idx = prim->mat_idx;
          if ((u32)mat_idx >= coldtbl_ptr.texmat_count)
          {
            pc_warn_oob_material("tile_stream_emit.xlu", (u32)mat_idx, coldtbl_ptr.texmat_count);
            mat_idx = 0;
          }
          {
            InstRec *inst = &((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].mat_id];
          }
          if (mat_idx != prev_mat)
          {
            cur = material_stamp_pair_emit(cur, mat_idx, obj_flags, ((prim->flags & 4) == 0) << 2, &memo_b, pad_flag, &wm, prim->flags >> 16);
            if (prev_mat != (-1))
            {
              if ((((obj->render_flags >> 9) & 1) & (prev_mat != (-1))) && (((((TexMatEntryTileStreamEmit *)texmat_table)[prev_mat].flags & 1) && (((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[prev_mat].mat_id].flags & 0x8000)) || ((((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].flags & 1) && (((InstRec *)inst_rec_tbl)[((TexMatEntryTileStreamEmit *)texmat_table)[mat_idx].mat_id].flags & 0x8000))))
              {
                dl_prim_group_flush();
                cur = dl_group_open_vertex_hash_reserve(cur, obj, &wm);
                if (!(obj->flags & 0x100000))
                {
                  dl_matrix_cmd_pair_emit(obj);
                  cur = cblift_guarded_assign_site(cur, obj, &wm, dl_cmd_state_block.mode_byte);
                }
              }
            }
            else
            {
              cur = dl_group_open_vertex_hash_reserve(cur, obj, &wm);
              cur = cblift_guarded_assign_site(cur, obj, &wm, 0);
              prev_mode = ~prim->flags;
            }
            prev_mat = mat_idx;
          }
          do
          {
            cur = dl_mesh_prim_emit(cur, F5_PTR(MeshPrim, link->rec), obj, &prev_mode, &wm);
            link = F5_PTR(StampLinkTileStreamEmit, link->next);
          }
          while (link != 0);
        }
      }

    }
    dl_prim_group_flush();
    dl_matrix_cmd_pair_emit(obj);
    cur->words.dl_cmd_word = G_ENDDL;
    cur->words.dl_arg_word = 0;
  }
  else
  {
    F5_PTR_STORE(&obj->dl_xlu, Gfx, 0);
  }
  dl_parity_buffer_set_activate();
}
/* --- member 39: thng_build_dispatch --- */


void thng_build_dispatch(s32 ctxHandleWord, HobNode *thngRec) {
    u32 recFlagsWord;
    u32 recFlagsWordB;
    u32 thngFlagsWord;
    u32 stateWord;
    HobNode *pHobNode;

    thngFlagsWord = thngRec->flags;
    if (thngFlagsWord & 4) {
        pHobNode = F5_PTR_GET(thngRec->target, HobNode);
        if (commit_generation_counter == pHobNode->frame_id) {
emit_cached_dl:
            if (pHobNode->dl_opaque != 0) {
                child_link_walk(pHobNode, pHobNode->dl_opaque, F5_PTR(void, ctxHandleWord), 0U, thngRec);
            }
            if (pHobNode->dl_xlu != 0) {
                child_link_walk(pHobNode, pHobNode->dl_xlu, F5_PTR(void, ctxHandleWord), 1U, thngRec);
            }
            return;
        }
        recFlagsWord = pHobNode->flags;
        if (recFlagsWord & 0x10) {
            goto emit_cached_dl;
        }
        g_dl_prim_depth_word = 0x7FE0;
        if (recFlagsWord & 0x40000000) {
            bucket_record_emit(ctxHandleWord, (s32)pHobNode);
        } else if (recFlagsWord & 0x200) {
            hob_model_dl_emit(ctxHandleWord, (s32)pHobNode);
        } else if (recFlagsWord & 0x800) {
            actor_node_builder(ctxHandleWord, (s32)pHobNode);
        } else {
            tile_stream_emit(F5_PTR(void, ctxHandleWord), pHobNode, 1U, thngRec);
        }
        F5_BE_U32_HI16_OR_EQ(pHobNode->u2c.state_word, 0x2000U);
    } else if ((thngFlagsWord & 0x18) == 0x18) {
        pHobNode = thngRec;
        goto emit_cached_dl;
    } else {
        stateWord = thngRec->u2c.state_word;
        if (F5_BE_U32_HI16_MASK(stateWord, 0x2000U)) {
            *(s32 *)&thngRec->u2c.state_word = F5_BE_U32_HI16_CLEAR(stateWord, 0x2000U);
            if (commit_generation_counter == thngRec->frame_id) {
                pHobNode = F5_PTR_GET(thngRec->target, HobNode);
                goto emit_cached_dl;
            }
        }
        recFlagsWordB = thngRec->flags;
        g_dl_prim_depth_word = 0x7FE0;
        if (recFlagsWordB & 0x40000000) {
            bucket_record_emit(ctxHandleWord, (s32)thngRec);
            return;
        }
        if (recFlagsWordB & 0x200) {
            hob_model_dl_emit(ctxHandleWord, (s32)thngRec);
            return;
        }
        if (recFlagsWordB & 0x800) {
            actor_node_builder(ctxHandleWord, (s32)thngRec);
        } else {
            tile_stream_emit(F5_PTR(void, ctxHandleWord), thngRec, 1U, 0);
        }
    }
}

/* --- member 40: child_link_walk --- */


typedef struct {
    f32 matrix[3][3];
    f32 pos[3];
} Transform;

void child_link_walk(HobNode *pChildObj, Gfx *linkValuePtr, void *pTransform_v, u8 condFlagByte, void *entryFieldCPtr) {
    s32 linkValueWord = (s32)linkValuePtr;
    s32 entryFieldCWord = (s32)entryFieldCPtr;
    Transform *pTransform = (Transform *)pTransform_v;
    f32 tmp[16];
    f32 mtx[4][4];
    s32 i;
    f32 val;
    s32 idx;
    DlSegRec *entry;
    s32 role;
    u32 cond;

    cond = condFlagByte;
    if (cond != 0) {
        cond = (((s32)pChildObj->render_flags) & 0x2000) ? 0 : cond;
    }
    if (cond != 0) {
        if (child_link_frame_count < PC_CHILD_LINK_WALK_CAP) {
            pChildObj->dl_xlu = linkValueWord;
            if (((s32)pChildObj->flags) & 0x1000) {
                val = (f32)(s32)pChildObj->xlu_sort_bucket;
            } else {
                val = pTransform->pos[2] * 256.0f * F5_INV_FX9_F;
            }
            i = (s32)val;
            idx = (i < 0) ? 0 : ((i >= F5_XLU_SORT_BUCKET_COUNT) ? F5_XLU_SORT_BUCKET_MAX : i);
            {
                LinkNode *base = PC_CHILD_LINK_WALK_ENTRIES;
                u16 next_cnt = child_link_frame_count + 1;
                u8 *latch_base = (u8 *)g_dl_seg_buckets;
                s32 idx_off = idx * 4;
                s32 flags = ((s32)pChildObj->render_flags);
                union {
                    F5Ptr32 p;
                    u16 h;
                }
                *head = (void *)(latch_base + (idx_off + dl_segment_count * 0x180));
                LinkNode *prev = F5_PTR(LinkNode, head->p);
                LinkNode *node = &base[child_link_frame_count];
                entry = (DlSegRec *)&base[child_link_frame_count].entry;
                head->p = (F5Ptr32)(u32)node;
                child_link_frame_count = next_cnt;
                entry->dl_start_addr = linkValueWord;
                entry->mtx_a = ring_write_cursor;
                node->next = (u32)prev;
                if (!(flags & 2)) {
                    if (flags & 0x100) {
                        role = g_dl_cur_rsp_mtx_ptr;
                    } else {
                        role = 0;
                    }
                } else {
                    role = g_dl_parent_rsp_mtx_ptr;
                }
                entry->mtx_b = role;
                entry->desc = (u32)F5_PTR(SegDesc, entryFieldCWord);
            }
        } else {
            return;
        }
    } else if (frame_seg_counter < PC_DL_SEG_RECORDS_CAP) {
        s32 cur;
        s32 flags2;
        entry = &s_pc_dl_seg_records[frame_seg_counter];
        cur = ring_write_cursor;
        flags2 = ((s32)pChildObj->render_flags);
        pChildObj->dl_opaque = linkValueWord;
        frame_seg_counter++;
        entry->dl_start_addr = linkValueWord;
        entry->mtx_a = cur;
        if (!(flags2 & 2)) {
            if (flags2 & 0x100) {
                role = g_dl_cur_rsp_mtx_ptr;
            } else {
                role = 0;
            }
        } else {
            role = g_dl_parent_rsp_mtx_ptr;
        }
        entry->mtx_b = role;
        entry->desc = (u32)F5_PTR(SegDesc, entryFieldCWord);
    } else {
        return;
    }

    if ((((s32)pChildObj->flags) & 0x2000) && child_link_ring_count < PC_CHILD_LINK_RING_CAP()) {
        s32 cur_c;
        s32 cnt;
        for (i = 0; i < 3; i++) {
            tmp[0] = pTransform->matrix[0][i];
            tmp[1] = pTransform->matrix[1][i];
            tmp[2] = pTransform->matrix[2][i];
            vec3_normalize(tmp);
            mtx[0][i] = tmp[0];
            mtx[1][i] = tmp[1];
            mtx[2][i] = tmp[2];
            mtx[3][i] = 0.0f;
        }
        mtx[3][3] = 0.0f;
        mtx[0][3] = pTransform->pos[0];
        mtx[1][3] = pTransform->pos[1];
        mtx[2][3] = pTransform->pos[2];
        rsp_matrix_pack(child_link_cursor, mtx);
        pc_gfx_tag_matrix((u32)child_link_cursor & 0xFFFFFFU, pc_mix_naboo_mtx_id((u32)dl_segment_count, (u32)entryFieldCWord ^ 0x20000000U));
        cur_c = child_link_cursor;
        cnt = child_link_ring_count;
        entry->mtx_b = cur_c;
        cur_c += 0x40;
        child_link_ring_count = cnt + 1;
        child_link_cursor = cur_c;
    }
}

/* --- member 41: bucket_record_emit --- */


typedef struct 
{
  u16 flags;
  u16 mat_id;
} TexMatEntryBucketRecordEmit;


typedef struct 
{
  u8 b[8];
} VtxBytes;
typedef struct 
{
  f32 width;
  f32 height;
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  u16 mat_idx;
  u16 flags;
  VtxBytes vtx;
} SpriteRec;
typedef struct StampLinkBucketRecordEmit
{
  u32 next;
  u32 rec;
} StampLinkBucketRecordEmit;
typedef struct 
{
  u32 heads;
  u32 tags;
} StampBucketTblBucketRecordEmit;

inline static Gfx *dl_alloc_chunk_out(F5_PTR_CELL(Gfx) *wm)
{
  s32 _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
  DisplayListChunk *_chunk = dl_chunk_pop();
  Gfx *_cmds;
  if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == 0)
  {
    F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
    _chunk->prev = (F5Ptr32)0;
  }
  else
  {
    DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
    _tail->next = (F5Ptr32)(u32)_chunk;
    _chunk->prev = (F5Ptr32)(u32)_tail;
  }
  _cmds = _chunk->cmds;
  _chunk->next = (F5Ptr32)0;
  F5_PTR_STORE(wm, Gfx, &_chunk->cmds[31]);
  F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
  F5_PTR_SET(dl_write_cursor_ptr, Gfx, _cmds);
  return _cmds;
}

inline static void dl_alloc_chunk_glob(F5_PTR_CELL(Gfx) *wm)
{
  s32 _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
  DisplayListChunk *_chunk = dl_chunk_pop();
  if ((F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk)) == 0)
  {
    F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk);
    _chunk->prev = (F5Ptr32)0;
  }
  else
  {
    DisplayListChunk *_tail = (DisplayListChunk *) (F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], Gfx));
    _tail->next = (F5Ptr32)(u32)_chunk;
    _chunk->prev = (F5Ptr32)(u32)_tail;
  }
  _chunk->next = (F5Ptr32)0;
  F5_PTR_STORE(wm, Gfx, &_chunk->cmds[31]);
  F5_PTR_STORE(g_dl_lane_tail_ptr_slots[_lane], Gfx, (Gfx *) _chunk);
  F5_PTR_SET(dl_write_cursor_ptr, Gfx, _chunk->cmds);
}

inline static void dl_check_glob_fn(void)
{
  if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
  {
    Gfx *_c = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
    _c->words.dl_cmd_word = F5_G_JUMP_CHUNK;
    _c->words.dl_arg_word = 0;
    dl_alloc_chunk_glob(_wm);
  }
}

inline static void vtx_flush(void)
{
  u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
  u32 masked = (span_bytes & 0x1F8) - 1;
  Gfx *p = dl_cmd_cursor_b_pp.group_gfx;
  u32 w0;
  if (span_bytes != 0)
  {
    w0 = (masked & 0xFF) | 0x01117000U;
  }
  else
  {
    w0 = 0x01117000U;
  }
  p->words.dl_cmd_word = w0;
  p->words.dl_arg_word = (((u32) dl_cmd_cursor_b_pp.vtx_count) << 24) | (((u32) dl_cmd_cursor_b_pp.vtx_base) & 0xFFFFFFU);
  vtx_cache_gen_w++;
  if (vtx_cache_gen_w == 0)
  {
    vtx_cache_gen_w = 1;
  }
}

inline static Gfx *vtx_push(Gfx *dl, u16 *out_idx, VtxBytes *src)
{
  if ((0x20 - dl_cmd_cursor_b_pp.vtx_count) <= 0)
  {
    u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
    u32 masked = (span_bytes & 0x1F8) - 1;
    Gfx *p = dl_cmd_cursor_b_pp.group_gfx;
    u32 w0;
    if (span_bytes != 0)
    {
      w0 = (masked & 0xFF) | 0x01117000U;
    }
    else
    {
      w0 = 0x01117000U;
    }
    p->words.dl_cmd_word = w0;
    p->words.dl_arg_word = (((u32) dl_cmd_cursor_b_pp.vtx_count) << 24) | (((u32) dl_cmd_cursor_b_pp.vtx_base) & 0xFFFFFFU);
    vtx_cache_gen_w++;
    if (vtx_cache_gen_w == 0)
    {
      vtx_cache_gen_w = 1;
    }
    dl = dl_group_open_both_ctx(dl);
  }
  ((VtxBytes *) dl_cmd_cursor_b_pp.vtx_base)[dl_cmd_cursor_b_pp.vtx_count] = *src;
  *out_idx = dl_cmd_cursor_b_pp.vtx_count++;
  return dl;
}

inline static void emit_sprite_quad(SpriteRec *rec, u16 *vtx_idx_p, s32 inst_idx, u8 tri_flags)
{
  if ((F5_PTR_GET(dl_write_cursor_ptr, Gfx) + 4) > F5_PTR_GET(dl_capacity_watermark, Gfx))
  {
    Gfx *_c = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
    _c->words.dl_cmd_word = F5_G_JUMP_CHUNK;
    _c->words.dl_arg_word = 0;
    dl_alloc_chunk_glob(_wm);
  }
  if (rec->flags & 0x200)
  {
    Gfx *out = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    u32 v5 = (((*vtx_idx_p) * 5) & 0xFFU) << 8;
    u32 w0_base = tri_flags | 0x05000000U;
    out[0].words.dl_cmd_word = v5 | w0_base;
    out[0].words.dl_arg_word = 0x15;
    out[1].words.dl_cmd_word = ((coldtbl_ptr.color_rgb[0] << 24) | (coldtbl_ptr.color_rgb[1] << 16)) | (coldtbl_ptr.color_rgb[2] << 8);
    out[1].words.dl_arg_word = (((u32) (rec->width * 256.0f)) << 16) | (((u32) (rec->height * 256.0f)) & 0xFFFFU);
    out[2].words.dl_cmd_word = (((InstRec *)inst_rec_tbl)[inst_idx].w << 21) | (((InstRec *)inst_rec_tbl)[inst_idx].h << 5);
    out[2].words.dl_arg_word = (((ProjMtx *)packed_proj_mtx_handle_w)->pair1_hi << 16) | ((ProjMtx *)packed_proj_mtx_handle_w)->pair1_lo;
    out[3].words.dl_cmd_word = (((ProjMtx *)packed_proj_mtx_handle_w)->pair2_hi << 16) | ((ProjMtx *)packed_proj_mtx_handle_w)->pair2_lo;
    out[3].words.dl_arg_word = (((rec->red << 24) | (rec->green << 16)) | (rec->blue << 8)) | rec->alpha;
  }
  else
  {
    Gfx *out = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    u32 v5 = (((*vtx_idx_p) * 5) & 0xFFU) << 8;
    u32 w0_base = tri_flags | 0x05000000U;
    out[0].words.dl_cmd_word = v5 | w0_base;
    out[0].words.dl_arg_word = 0x15;
    out[1].words.dl_cmd_word = ((coldtbl_ptr.color_rgb[0] << 24) | (coldtbl_ptr.color_rgb[1] << 16)) | (coldtbl_ptr.color_rgb[2] << 8);
    out[1].words.dl_arg_word = (((u32) (rec->width * 256.0f)) << 16) | (((u32) (rec->height * 256.0f)) & 0xFFFFU);
    out[2].words.dl_cmd_word = (((InstRec *)inst_rec_tbl)[inst_idx].w << 21) | (((InstRec *)inst_rec_tbl)[inst_idx].h << 5);
    out[2].words.dl_arg_word = (((ProjMtx *)packed_proj_mtx_handle_w)->pair1_hi << 16) | ((ProjMtx *)packed_proj_mtx_handle_w)->pair1_lo;
    out[3].words.dl_cmd_word = (((ProjMtx *)packed_proj_mtx_handle_w)->pair2_hi << 16) | ((ProjMtx *)packed_proj_mtx_handle_w)->pair2_lo;
    out[3].words.dl_arg_word = 0xFFFFFFFFU;
  }
  F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 4);
}

void bucket_record_emit(s32 emitFlagsWord, HobNode *obj)
{
  u8 has_b_opaque;
  u8 has_b_alpha;
  u8 has_a_opaque;
  u8 has_a_alpha;
  u16 min_bucket;
  u16 max_bucket;
  u8 memo_b;
  u8 memo_a;
  u16 vtx_idx;
  u32 mode_flags;
  u32 obj_flags;
  u32 i;
  s32 bi;
  s32 prev_mat;
  s32 inst_idx;
  StampLinkBucketRecordEmit *link;
  SpriteRec *rec;
  u8 tri_flags;
  obj->frame_id = coldtbl_ptr.frame_counter;
  obj_flags = obj->flags;
  if (obj_flags & 8)
  {
    s32 lane;
    lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    obj->xlu_chunk_head = 0;
    obj->opaque_chunk_head = 0;
    obj->flags = obj_flags | 0x10;
    g_dl_lane_head_ptr_slots[lane] = (u32)&obj->opaque_chunk_head;
    g_dl_lane_tail_ptr_slots[lane] = (u32)((DisplayListChunk **)&dl_renderer_table_second[lane]);
    dl_lane_a_chunk_head_ptrs[lane] = (u32)&obj->xlu_chunk_head;
    g_dl_pool_a_lane_tail_ptr_slots[lane] = (u32)((DisplayListChunk **)&dl_renderer_table_first[lane]);
  }
  mode_flags = obj->flags | 0x280000;
  walk_sprite_rec_chain(obj, F5_PTR(void, emitFlagsWord), &has_b_opaque, &has_b_alpha, &has_a_opaque, &has_a_alpha, &min_bucket, &max_bucket);
  if ((has_b_alpha != 0) || (has_b_opaque != 0))
  {
    Gfx *cmds;
    {
      cmds = dl_alloc_chunk_out(&dl_capacity_watermark);
    }
    child_link_walk(obj, cmds, F5_PTR(void, emitFlagsWord), 0, obj);
    {
      Gfx *c = rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), mode_flags, &memo_b, &memo_a);
      F5_PTR_SET(dl_write_cursor_ptr, Gfx, c);
      if (c >= F5_PTR_GET(dl_capacity_watermark, Gfx))
      {
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
        c->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        c->words.dl_arg_word = 0;
        dl_alloc_chunk_glob(_wm);
      }
    }
    {
      Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
      p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
      p->words.dl_arg_word = 0xFFFFDFFFU;
    }
    if (has_b_opaque != 0)
    {
      F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_group_open_both_ctx(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
      for (i = 0; i < coldtbl_ptr.stamp_count; i++)
      {
        if (F5_PTR(u8, stamp_table_heads_ptr[1])[i] == g_dl_stamp_gen_tag)
        {
          link = F5_PTR_IDX_LOAD((u32)stamp_table_heads_ptr[0], i, StampLinkBucketRecordEmit);
          F5_PTR_SET(dl_write_cursor_ptr, Gfx, bucket_dl_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), F5_PTR(SpriteRec, link->rec)->mat_idx, mode_flags, 2, &memo_a, &memo_b, 0, &dl_capacity_watermark, 0));
          inst_idx = i - 1;
          do
          {
            rec = F5_PTR(SpriteRec, link->rec);
            if (!(rec->flags & 3))
            {
              F5_PTR_SET(dl_write_cursor_ptr, Gfx, vtx_push(F5_PTR_GET(dl_write_cursor_ptr, Gfx), &vtx_idx, &rec->vtx));
              {
                u16 fl = rec->flags;
                tri_flags = (fl >> 10) & 1;
                if (fl & 0x800)
                {
                  tri_flags |= 2;
                }
                if (fl & 0x1000)
                {
                  tri_flags |= 4;
                }
              }
              emit_sprite_quad(rec, &vtx_idx, inst_idx, tri_flags);
            }
            link = F5_PTR(StampLinkBucketRecordEmit, link->next);
          }
          while (link != 0);
        }
      }

      vtx_flush();
    }
    if (has_b_alpha != 0)
    {
      dl_check_glob_fn();
      {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = F5_G_MOVEMEM_MTX_MAIN;
        p->words.dl_arg_word = ((coldtbl_ptr.pos_scale_en != 0) ? (bucket_ring_cursor) : ((u32) packed_proj_mtx_handle_w)) & 0xFFFFFFU;
      }
      F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_group_open_both_ctx(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
      for (i = 0; i < coldtbl_ptr.stamp_count; i++)
      {
        if (F5_PTR(u8, stamp_table_heads_ptr[1])[i] == g_dl_stamp_gen_tag)
        {
          link = F5_PTR_IDX_LOAD((u32)stamp_table_heads_ptr[0], i, StampLinkBucketRecordEmit);
          F5_PTR_SET(dl_write_cursor_ptr, Gfx, bucket_dl_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), F5_PTR(SpriteRec, link->rec)->mat_idx, mode_flags, 0xA, &memo_a, &memo_b, 0, &dl_capacity_watermark, 0));
          do
          {
            SpriteRec *rec = F5_PTR(SpriteRec, link->rec);
            if (rec->flags & 3)
            {
              F5_PTR_SET(dl_write_cursor_ptr, Gfx, texmat_cell_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), rec, emitFlagsWord));
            }
            link = F5_PTR(StampLinkBucketRecordEmit, link->next);
          }
          while (link != 0);
        }
      }

      vtx_flush();
    }
    dl_check_glob_fn();
    {
      Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
      p->words.dl_cmd_word = G_RDPPIPESYNC;
      p->words.dl_arg_word = 0;
    }
    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = G_ENDDL;
    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0;
  }
  else
  {
    obj->dl_opaque = 0;
  }
  if ((has_a_alpha != 0) || (has_a_opaque != 0))
  {
    Gfx *cmds;
    {
      cmds = dl_alloc_chunk_out(&dl_capacity_watermark);
    }
    child_link_walk(obj, cmds, F5_PTR(void, emitFlagsWord), 1, obj);
    {
      Gfx *c = rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), mode_flags, &memo_b, &memo_a);
      F5_PTR_SET(dl_write_cursor_ptr, Gfx, c);
      if (c >= F5_PTR_GET(dl_capacity_watermark, Gfx))
      {
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
        c->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        c->words.dl_arg_word = 0;
        dl_alloc_chunk_glob(_wm);
      }
    }
    {
      Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
      p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
      p->words.dl_arg_word = 0xFFFFDFFFU;
    }
    if (has_a_opaque != 0)
    {
      F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_group_open_both_ctx(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
      prev_mat = -1;
      for (bi = max_bucket; bi >= min_bucket; bi--)
      {
        if (F5_PTR(u8, stamp_table_heads[1])[bi] == g_dl_stamp_gen_tag)
        {
          link = F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], bi, StampLinkBucketRecordEmit);
          do
          {
            rec = F5_PTR(SpriteRec, link->rec);
            if (!(rec->flags & 3))
            {
              i = rec->mat_idx;
              if ((u32)i >= coldtbl_ptr.texmat_count)
              {
                pc_warn_oob_material("bucket_record_emit", (u32)i, coldtbl_ptr.texmat_count);
                i = 0;
              }
              if ((s32) i != prev_mat)
              {
                F5_PTR_SET(dl_write_cursor_ptr, Gfx, material_stamp_pair_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), i, mode_flags, 2, &memo_a, 0, &dl_capacity_watermark, 0));
                prev_mat = i;
              }
              F5_PTR_SET(dl_write_cursor_ptr, Gfx, vtx_push(F5_PTR_GET(dl_write_cursor_ptr, Gfx), &vtx_idx, &rec->vtx));
              inst_idx = ((TexMatEntryBucketRecordEmit *)texmat_table)[prev_mat].mat_id;
              {
                u16 fl = rec->flags;
                tri_flags = (fl >> 10) & 1;
                if (fl & 0x800)
                {
                  tri_flags |= 2;
                }
                if (fl & 0x1000)
                {
                  tri_flags |= 4;
                }
              }
              emit_sprite_quad(rec, &vtx_idx, inst_idx, tri_flags);
            }
            link = F5_PTR(StampLinkBucketRecordEmit, link->next);
          }
          while (link != 0);
        }
      }

      vtx_flush();
    }
    if (has_a_alpha != 0)
    {
      dl_check_glob_fn();
      {
        Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        p->words.dl_cmd_word = F5_G_MOVEMEM_MTX_MAIN;
        p->words.dl_arg_word = ((coldtbl_ptr.pos_scale_en != 0) ? (bucket_ring_cursor) : ((u32) packed_proj_mtx_handle_w)) & 0xFFFFFFU;
      }
      F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_group_open_both_ctx(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
      prev_mat = -1;
      for (bi = max_bucket; bi >= min_bucket; bi--)
      {
        if (F5_PTR(u8, stamp_table_heads[1])[bi] == g_dl_stamp_gen_tag)
        {
          link = F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], bi, StampLinkBucketRecordEmit);
          do
          {
            rec = F5_PTR(SpriteRec, link->rec);
            if (rec->flags & 3)
            {
              i = rec->mat_idx;
              if ((u32)i >= coldtbl_ptr.texmat_count)
              {
                pc_warn_oob_material("bucket_record_emit", (u32)i, coldtbl_ptr.texmat_count);
                i = 0;
              }
              if ((s32) i != prev_mat)
              {
                F5_PTR_SET(dl_write_cursor_ptr, Gfx, material_stamp_pair_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), i, mode_flags, 0xA, &memo_a, 0, &dl_capacity_watermark, 0));
                prev_mat = i;
              }
              F5_PTR_SET(dl_write_cursor_ptr, Gfx, texmat_cell_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), rec, emitFlagsWord));
            }
            link = F5_PTR(StampLinkBucketRecordEmit, link->next);
          }
          while (link != 0);
        }
      }

      vtx_flush();
    }
    dl_check_glob_fn();
    {
      Gfx *p = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
      p->words.dl_cmd_word = G_RDPPIPESYNC;
      p->words.dl_arg_word = 0;
    }
    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_cmd_word = G_ENDDL;
    F5_PTR_GET(dl_write_cursor_ptr, Gfx)->words.dl_arg_word = 0;
  }
  else
  {
    obj->dl_xlu = 0;
  }
  dl_parity_buffer_set_activate();
}
/* --- member 42: texmat_cell_consumer --- */


typedef struct VtxPos {
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad;
} VtxPos;


typedef struct TexMatRec {
    f32 width;
    f32 height;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u16 texmat_idx;
    u16 flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad16;
    s16 dir_x;
    s16 dir_y;
    s16 dir_z;
    s16 pad1E;
    f32 angle_deg;
    s16 pivot_x;
    s16 pivot_y;
} TexMatRec;

typedef struct TexMatEntryTexmatCellConsumer {
    u16 flags;
    u16 mat_id;
} TexMatEntryTexmatCellConsumer;


static __inline__ Gfx *emit_vtx(Gfx *dl, u16 *out_idx, VtxPos *src) {
    if (0x20 - dl_cmd_cursor_b_pp.vtx_count <= 0) {
        u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
        u32 masked = (span_bytes & 0x1F8) - 1;
        Gfx *p = F5_PTR(Gfx, dl_cmd_cursor_b_pp.group_gfx);
        u32 w0;
        if (span_bytes != 0) {
            w0 = (masked & 0xFF) | 0x01117000U;
        } else {
            w0 = 0x01117000U;
        }
        p->words.dl_cmd_word = w0;
        p->words.dl_arg_word = ((u32)dl_cmd_cursor_b_pp.vtx_count << 24) | ((u32)dl_cmd_cursor_b_pp.vtx_base & 0xFFFFFFU);
        vtx_cache_gen_w++;
        if (vtx_cache_gen_w == 0) {
            vtx_cache_gen_w = 1;
        }
        dl = dl_group_open_both_ctx(dl);
    }
    ((VtxPos *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base))[dl_cmd_cursor_b_pp.vtx_count] = *src;
    *out_idx = dl_cmd_cursor_b_pp.vtx_count++;
    return dl;
}


#define DL_CHECK_4(cur, wm, end) \
    if ((end) > *(wm)) { \
        s32 _lane; \
        DisplayListChunk *_chunk; \
        F5_PTR_CELL(DisplayListChunk) *_slot; \
        (cur)->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
        (cur)->words.dl_arg_word = 0; \
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD(); \
        _chunk = dl_chunk_pop(); \
        if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk) == 0) { \
            F5_PTR_STORE(g_dl_lane_head_ptr_slots[_lane], DisplayListChunk, _chunk); \
            _chunk->prev = (F5Ptr32)0; \
        } else { \
            DisplayListChunk *_tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[_lane], DisplayListChunk); \
            _tail->next = (F5Ptr32)(u32)_chunk; \
            _chunk->prev = (F5Ptr32)(u32)_tail; \
        } \
        _slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_tail_ptr_slots[_lane]; \
        (cur) = _chunk->cmds; \
        _chunk->next = (F5Ptr32)0; \
        F5_PTR_STORE((wm), Gfx, _chunk->cmds + 31); \
        F5_PTR_STORE(_slot, DisplayListChunk, _chunk); \
    }

Gfx *texmat_cell_consumer(Gfx *dl, TexMatRec *rec, void *mtx) {
    u16 idx[32];
    VtxPos vtx[8];
    F5Vec3fPadded pos_xf;
    F5Vec3fPadded pos_in;
    F5Vec3fPadded dir_xf;
    F5Vec3fPadded dir_in;
    f32 cos_a;
    f32 sin_a;
    f32 w;
    f32 h;
    f32 w0;
    f32 h0;
    u16 flags;

    pos_in.x = (f32)rec->pos_x * F5_INV_FX8_F;
    pos_in.y = (f32)rec->pos_y * F5_INV_FX8_F;
    pos_in.z = (f32)rec->pos_z * F5_INV_FX8_F;
    math_scalar_util_4(mtx, &pos_in, &pos_xf);

    if (coldtbl_ptr.pos_scale_en != 0) {
        pos_xf.x *= 256.0f;
        pos_xf.y *= 256.0f;
        pos_xf.z *= 32.0f;
    }

    flags = rec->flags;
    if (flags & 2) {
        dir_in.x = (f32)rec->dir_x * F5_INV_FX8_F;
        dir_in.y = (f32)rec->dir_y * F5_INV_FX8_F;
        dir_in.z = (f32)rec->dir_z * F5_INV_FX8_F;
        math_scalar_util_5(mtx, &dir_in, &dir_xf);
        dir_xf.z = 0.0f;
        if (dir_xf.x == dir_xf.z && dir_xf.y == dir_xf.z) {
            return dl;
        }
        vec3_normalize(&dir_xf);
        pos_in.x = 0.0f;
        pos_in.z = 0.0f;
        pos_in.y = -1.0f;
        cos_a = three_component_dot_product(&pos_in, &dir_xf);
        sin_a = sqrtf(1.0f - cos_a * cos_a);
        if (vec2_cross_product(&pos_in, &dir_xf) > 0.0f) {
            sin_a = -sin_a;
        }
    } else {
        f32 angle = 0.0f;
        if (flags & 1) {
            angle += rec->angle_deg * F5_DEG2RAD_F;
        }
        if (flags & 0x400) {
            angle += F5_HALF_PI_F;
        }
        sin_a = math_sin(angle);
        cos_a = __cosf(angle);
    }

    vtx[0].pos_z = (s16)(s32)(pos_xf.z * 256.0f);
    w = rec->width;
    w0 = w * ((f32)rec->pivot_x * F5_INV_FX8_F + 0.5f);
    h = rec->height;
    h0 = h * ((f32)rec->pivot_y * F5_INV_FX8_F + 0.5f);

    vtx[0].pos_x = (s16)(s32)((pos_xf.x - w0 * cos_a - h0 * sin_a) * 256.0f);
    vtx[0].pos_y = (s16)(s32)((pos_xf.y + w0 * sin_a - h0 * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[0], &vtx[0]);

    vtx[0].pos_x = (s16)(s32)((pos_xf.x + (w - w0) * cos_a - h0 * sin_a) * 256.0f);
    vtx[0].pos_y = (s16)(s32)((pos_xf.y - (w - w0) * sin_a - h0 * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[1], &vtx[0]);

    vtx[0].pos_x = (s16)(s32)((pos_xf.x + (w - w0) * cos_a + (h - h0) * sin_a) * 256.0f);
    vtx[0].pos_y = (s16)(s32)((pos_xf.y - (w - w0) * sin_a + (h - h0) * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[2], &vtx[0]);

    vtx[0].pos_x = (s16)(s32)((pos_xf.x - w0 * cos_a + (h - h0) * sin_a) * 256.0f);
    vtx[0].pos_y = (s16)(s32)((pos_xf.y + w0 * sin_a + (h - h0) * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[3], &vtx[0]);

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
        DL_CHECK_WM(dl, wm);
    }

    if (rec->flags & 0x200) {
        Gfx *gp = dl++;
        gp->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
        gp->words.dl_arg_word = ((u32)rec->red << 24) | ((u32)rec->green << 16) | ((u32)rec->blue << 8) | (u32)rec->alpha;
    } else {
        Gfx *gp = dl++;
        gp->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
        gp->words.dl_arg_word = 0xFFFFFFFFU;
    }

    {
        F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
        DL_CHECK_WM(dl, wm);
    }

    {
        Gfx *gp = dl++;
        f32 z;
        f32 z_scaled;
        f32 clamped;

        gp->words.dl_cmd_word = G_SETPRIMDEPTH;
        z = pos_xf.z;
        if (coldtbl_ptr.pos_scale_en != 0) {
            z *= 0.03125f;
        }
        if (z < g_dl_cam_near_z) {
            z_scaled = g_dl_cam_near_z * 256.0f;
        } else {
            z_scaled = z * 256.0f;
        }
        z_scaled = (g_dl_persp_z_coef * z_scaled + g_dl_persp_z_bias) / z_scaled;
        clamped = (z_scaled < -1.0f) ? -1.0f : ((z_scaled > 1.0f) ? 1.0f : z_scaled);
        gp->words.dl_arg_word = (u32)((clamped * 511.0f + 511.0f) * 32.0f) << 16;
    }

    {
        u16 tmi = rec->texmat_idx;
        if ((u32)tmi >= coldtbl_ptr.texmat_count) {
            pc_warn_oob_material("texmat_cell_consumer", (u32)tmi, coldtbl_ptr.texmat_count);
            tmi = 0;
        }
        InstRec *ir = &((InstRec *)inst_rec_tbl)[((TexMatEntryTexmatCellConsumer *)texmat_table)[tmi].mat_id];
        s32 tex_w = ir->w << 5;
        s32 tex_h = ir->h << 5;
        {
            Gfx *end = dl + 4;
            F5_PTR_CELL(Gfx) *wm = &dl_capacity_watermark;
            DL_CHECK_4(dl, wm, end);
        }
        dl[0].words.dl_cmd_word = 0xB4000600U;
        dl[1].words.dl_cmd_word = 0;
        dl[0].words.dl_arg_word = (((idx[0] * 0x28) + 0x600) << 16) | ((idx[1] * 0x28) + 0x600);
        dl[1].words.dl_arg_word = (((idx[2] * 0x28) + 0x600) << 16) | ((idx[3] * 0x28) + 0x600);
        dl[2].words.dl_cmd_word = 0;
        dl[2].words.dl_arg_word = tex_w << 16;
        dl[3].words.dl_cmd_word = (tex_w << 16) | tex_h;
        dl[3].words.dl_arg_word = tex_h;
        dl += 4;
    }

    return dl;
}
/* --- member 43: walk_sprite_rec_chain --- */
typedef struct Rs3dMtxF {
    f32 m[4][4];
} Rs3dMtxF;


typedef struct StampBucketLink {
    u32 next;
    u32 rec;
} StampBucketLink;


typedef struct {
    u16 flags;
    u16 mat_id;
} StampTexMatEntry;

typedef struct {
    u32 heads;
    u32 tags;
} StampBucketTable;


void walk_sprite_rec_chain(HobNode *obj, Rs3dMtxF *mtx, u8 *pOutFlag2Byte, u8 *pOutFlag3Byte, u8 *pOutFlag4Byte, u8 *pOutFlag5Byte, u16 *pOutMinIdxWord, u16 *pOutMaxIdxWord) {
    StampBucketLink *cursor;
    ColdTblSpriteRec *rec;
    u8 *sb_tags_a;
    u8 *sb_tags_b;

    cursor = stamp_tag_sweep();
    *pOutFlag4Byte = 0;
    *pOutFlag5Byte = 0;
    *pOutFlag2Byte = 0;
    *pOutFlag3Byte = 0;
    *pOutMinIdxWord = 0xFFFF;
    *pOutMaxIdxWord = 0;

    for (rec = ((ColdTblSpriteObj *)obj)->rec_head_u.first_rec; rec != 0; rec = F5_PTR(struct ColdTblSpriteRec, rec->next)) {
        u16 flags = rec->flags;
        s32 idx;
        StampBucketLink *link;
        if ((flags & 0x100) != 0) {
            F5Vec3fPadded spritePos;
            f32 d;
            u32 count;

            if ((flags & 3) != 0) {
                *pOutFlag5Byte = 1;
            } else {
                *pOutFlag4Byte = 1;
            }
            spritePos.x = (f32)rec->pos_x * F5_INV_FX8_F;
            spritePos.y = (f32)rec->pos_y * F5_INV_FX8_F;
            spritePos.z = (f32)rec->pos_z * F5_INV_FX8_F;
            d = mtx->m[1][2] * spritePos.x + mtx->m[1][3] * spritePos.y + mtx->m[2][0] * spritePos.z + mtx->m[2][3];
            count = coldtbl_ptr.stamp_count;
            idx = (s32)((f32)(s32)d * 256.0f / (F5_FX15_SCALE_F / (f32)count));
            {
                                s32 clamped;
                if (idx >= 0) {
                    if ((u32)idx >= count) {
                        clamped = count - 1;
                    } else {
                        clamped = idx;
                    }
                } else {
                    clamped = 0;
                }
                idx = clamped;
            }
            if (idx < *pOutMinIdxWord) {
                *pOutMinIdxWord = (u16)idx;
            }
            if ((s32)*pOutMaxIdxWord < idx) {
                *pOutMaxIdxWord = (u16)idx;
            }
            if (g_dl_emit_stat_count != 0 &&
                (u32)cursor >= emit_base_statics_ptr_w + (u32)g_dl_emit_stat_count * 8U) {
                rec = F5_PTR(SpriteRec, rec->next);
                continue;
            }
            link = cursor++;
            link->rec = (u32)rec;
            sb_tags_a = F5_PTR(u8, stamp_table_heads[1]);
            if (sb_tags_a[idx] == g_dl_stamp_gen_tag) {
                link->next = (u32)F5_PTR_IDX_LOAD((u32)stamp_table_heads[0], idx, StampBucketLink);
            } else {
                link->next = 0;
                sb_tags_a[idx] = g_dl_stamp_gen_tag;
            }
            F5_PTR_IDX_STORE((u32)stamp_table_heads[0], idx, StampBucketLink, link);
        } else {
            if ((flags & 3) != 0) {
                *pOutFlag3Byte = 1;
            } else {
                *pOutFlag2Byte = 1;
            }
            idx = rec->mat_idx;
            if ((u32)idx >= coldtbl_ptr.texmat_count) {
                pc_warn_oob_material("walk_sprite_rec_chain", (u32)idx, coldtbl_ptr.texmat_count);
                idx = 0;
            } else if ((((StampTexMatEntry *)texmat_table)[idx].flags & 1) != 0) {
                idx = ((StampTexMatEntry *)texmat_table)[idx].mat_id + 1;
            } else {
                idx = 0;
            }
            if (g_dl_emit_stat_count != 0 &&
                (u32)cursor >= emit_base_statics_ptr_w + (u32)g_dl_emit_stat_count * 8U) {
                rec = F5_PTR(SpriteRec, rec->next);
                continue;
            }
            link = cursor++;
            link->rec = (u32)rec;
            sb_tags_b = (u8 *)((StampBucketTable *)stamp_table_heads_ptr)->tags;
            if (sb_tags_b[idx] == g_dl_stamp_gen_tag) {
                link->next = (u32)F5_PTR_IDX_LOAD(F5_PTR_GET(stamp_table_heads_ptr[0], u8), idx, StampBucketLink);
            } else {
                link->next = 0;
                sb_tags_b[idx] = g_dl_stamp_gen_tag;
            }
            F5_PTR_IDX_STORE(F5_PTR_GET(stamp_table_heads_ptr[0], u8), idx, StampBucketLink, link);
        }
    }
}

/* --- member 44: hob_model_dl_emit --- */
/* MATCHING TIER-1 C FUNCTION: hob_model_dl_emit (profile=gcc295_w32_o2_r4k_asn64) */
typedef struct 
{
  u16 flags;
  u16 mat_id;
} HobTexMatEntry;
typedef struct 
{
  u32 flags;
  u8 w;
  u8 h;
  u8 pad6[0x22];
} HobTexInstRec;
typedef struct 
{
  u16 m00_int;
  u8 pad2[8];
  u16 m11_int;
  u8 padC[0x14];
  u16 m00_frac;
  u8 pad22[8];
  u16 m11_frac;
} HobProjMtx;
typedef struct HobTriNode
{
  u32 prim_flags;
  u32 pad4;
  F5Ptr32 next;
  u32 vtx_seg_addr;
  u32 tex_seg_a;
  u32 tex_seg_b;
  u8 tri_data[1];
} HobTriNode;
typedef struct 
{
  u8 pad0[8];
  u32 flags;
  u8 padC[0x14];
  union {
      F5Ptr32 v;
      F5Ptr32 m;
  } model_u;
  u32 pts_ptr;
  u8 pad28[8];
  s32 frame_id;
  u8 pad34[8];
  F5Ptr32 opaque_chunk_head;
  F5Ptr32 xlu_chunk_head;
} HobBuilderObj;
static __inline__ Gfx *dl_chunk_new_inl(F5_PTR_CELL(void) *end_out) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *chunk = dl_chunk_pop();
    F5_PTR_CELL(DisplayListChunk) *head = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_head_ptr_slots[lane];
    if (F5_PTR_LOAD(head, DisplayListChunk) == 0) {
        F5_PTR_STORE(head, DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, lane, F5_PTR_CELL(void)), void);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(end_out, Gfx, &chunk->cmds[31]);
    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, lane, F5_PTR_CELL(void)), void, (void *)chunk);
    return chunk->cmds;
}
void hob_model_dl_emit(s32 pTransform, HobBuilderObj *obj)
{
  HobBuilderModel *model;
  u32 obj_flags;
  u32 mode_flags;
  HobTexInstRec *rec;
  Gfx *cur;
  s32 is_mat;
  s32 _lane;
  DisplayListChunk *_chunk;
  u8 memo_b;
  u8 memo_a;
  u32 prev_a;
  u32 prev_b;
  u32 prev_c;
  if (F5_PTR(HobBuilderModel, obj->model_u.v)->color_a == 0)
  {
    return;
  }
  obj->frame_id = coldtbl_ptr.frame_counter;
  obj_flags = obj->flags;
  if (obj_flags & 8)
  {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    obj->flags = obj_flags | 0x10;
    obj->xlu_chunk_head = (F5Ptr32)0;
    obj->opaque_chunk_head = (F5Ptr32)0;
    ((F5Ptr32 *)g_dl_lane_head_ptr_slots)[lane] = (F5Ptr32)(u32)&obj->opaque_chunk_head;
    ((F5Ptr32 *)g_dl_lane_tail_ptr_slots)[lane] = (F5Ptr32)(u32)(&((F5Ptr32 *)dl_renderer_table_second)[lane]);
    ((F5Ptr32 *)dl_lane_a_chunk_head_ptrs)[lane] = (F5Ptr32)(u32)&obj->xlu_chunk_head;
    ((F5Ptr32 *)g_dl_pool_a_lane_tail_ptr_slots)[lane] = (F5Ptr32)(u32)(&((F5Ptr32 *)dl_renderer_table_first)[lane]);
  }
  cur = dl_chunk_new_inl((F5_PTR_CELL(void) *)&dl_capacity_watermark);
  mode_flags = obj->flags | 0x280000;
  model = F5_PTR(HobBuilderModel, obj->model_u.v);
  if ((u32)model->mat_idx >= coldtbl_ptr.texmat_count)
  {
    pc_warn_oob_material("hob_model_dl_emit", (u32)model->mat_idx, coldtbl_ptr.texmat_count);
    return;
  }
  rec = &((HobTexInstRec *)inst_rec_tbl)[((HobTexMatEntry *)texmat_table)[model->mat_idx].mat_id];
  if (model->particle_count & 0x1F)
  {
    return;
  }
  is_mat = (rec->flags & 0xAC000000U) != 0;
  child_link_walk(obj, cur, F5_PTR(void, pTransform), is_mat, obj);
  cur = rsp_render_state_block_build(cur, mode_flags, &memo_b, &memo_a);
  if (is_mat != 0)
  {
    cur = material_stamp_pair_emit(cur, model->mat_idx, mode_flags, 0xA, &memo_a, 0, &dl_capacity_watermark, 0);
  }
  else
  {
    cur = bucket_dl_emit(cur, model->mat_idx, mode_flags, 0xA, &memo_a, &memo_b, 0, &dl_capacity_watermark, 0);
  }
  if (model->u5C.clip_box_count != 0)
  {
    {
      if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
      {
        F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
        cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        cur->words.dl_arg_word = 0;
        {
          F5_PTR_CELL(Gfx) *_wm_loc;
          _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
          _chunk = dl_chunk_pop();
          _wm_loc = _wm;
          if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
          {
            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
            _chunk->prev = (F5Ptr32)0;
          }
          else
          {
            DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
            _tail->next = (F5Ptr32)(u32)_chunk;
            _chunk->prev = (F5Ptr32)(u32)_tail;
          }
          _chunk->next = (F5Ptr32)0;
          F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
          F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
          cur = _chunk->cmds;
        }
        ;
      }
    }
    ;
    {
      u32 sz = model->u5C.clip_box_count * 16;
      Gfx *_p = cur++;
      u32 n = (sz & 0x1F0) - 1;
      u32 w0;
      if (sz != 0)
      {
        w0 = (n & 0xFF) | 0x010C2800U;
      }
      else
      {
        w0 = 0x010C2800U;
      }
      _p->words.dl_cmd_word = w0;
      _p->words.dl_arg_word = model->clip_boxes_ptr & 0xFFFFFFU;
    }
  }
  if (model->u0.flags & 1)
  {
    if (model->u0.flags & 2)
    {
      HobTriNode *node;
      prev_b = 0;
      prev_a = 0;
      prev_c = 0;
      if (model->u0.flags & 8)
      {
        {
          if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
          {
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
            cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            cur->words.dl_arg_word = 0;
            {
              F5_PTR_CELL(Gfx) *_wm_loc;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              _wm_loc = _wm;
              if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
              {
                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
              cur = _chunk->cmds;
            }
            ;
          }
        }
        ;
        {
          Gfx *_p = cur++;
          _p->words.dl_cmd_word = 0x010C000FU;
          _p->words.dl_arg_word = ((u32) model->bounds_box) & 0xFFFFFFU;
        }
      }
      if (model->u0.flags & 0x4000)
      {
        {
          if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
          {
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
            cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            cur->words.dl_arg_word = 0;
            {
              F5_PTR_CELL(Gfx) *_wm_loc;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              _wm_loc = _wm;
              if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
              {
                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
              cur = _chunk->cmds;
            }
            ;
          }
        }
        ;
        {
          Gfx *_p = cur++;
          _p->words.dl_cmd_word = 0x010C180FU;
          _p->words.dl_arg_word = ((u32) model->spawn_box) & 0xFFFFFFU;
        }
      }
      for (node = F5_PTR(HobTriNode, model->chunk_list_head); node != 0; node = F5_PTR(HobTriNode, node->next))
      {
        if (node->prim_flags != 0)
        {
          if (node->tex_seg_a != prev_a)
          {
            {
              if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
              {
                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
                cur->words.dl_arg_word = 0;
                {
                  F5_PTR_CELL(Gfx) *_wm_loc;
                  _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                  _chunk = dl_chunk_pop();
                  _wm_loc = _wm;
                  if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                  {
                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                  }
                  else
                  {
                    DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                  }
                  _chunk->next = (F5Ptr32)0;
                  F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                  F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                  cur = _chunk->cmds;
                }
                ;
              }
            }
            ;
            {
              Gfx *_p = cur++;
              _p->words.dl_cmd_word = 0x010380FFU;
              _p->words.dl_arg_word = node->tex_seg_a & 0xFFFFFFU;
            }
            prev_a = node->tex_seg_a;
          }
          if (node->tex_seg_b != prev_b)
          {
            {
              if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
              {
                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
                cur->words.dl_arg_word = 0;
                {
                  F5_PTR_CELL(Gfx) *_wm_loc;
                  _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                  _chunk = dl_chunk_pop();
                  _wm_loc = _wm;
                  if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                  {
                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                  }
                  else
                  {
                    DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                  }
                  _chunk->next = (F5Ptr32)0;
                  F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                  F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                  cur = _chunk->cmds;
                }
                ;
              }
            }
            ;
            {
              Gfx *_p = cur++;
              _p->words.dl_cmd_word = 0x010480FFU;
              _p->words.dl_arg_word = node->tex_seg_b & 0xFFFFFFU;
            }
            prev_b = node->tex_seg_b;
          }
          if (node->vtx_seg_addr != prev_c)
          {
            {
              if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
              {
                F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
                cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
                cur->words.dl_arg_word = 0;
                {
                  F5_PTR_CELL(Gfx) *_wm_loc;
                  _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                  _chunk = dl_chunk_pop();
                  _wm_loc = _wm;
                  if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                  {
                    F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                    _chunk->prev = (F5Ptr32)0;
                  }
                  else
                  {
                    DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                    _tail->next = (F5Ptr32)(u32)_chunk;
                    _chunk->prev = (F5Ptr32)(u32)_tail;
                  }
                  _chunk->next = (F5Ptr32)0;
                  F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                  F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                  cur = _chunk->cmds;
                }
                ;
              }
            }
            ;
            {
              Gfx *_p = cur++;
              _p->words.dl_cmd_word = 0x010B00FFU;
              _p->words.dl_arg_word = node->vtx_seg_addr & 0xFFFFFFU;
            }
            prev_c = node->vtx_seg_addr;
          }
          {
            if ((cur + 2) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
            {
              F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
              cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
              cur->words.dl_arg_word = 0;
              {
                F5_PTR_CELL(Gfx) *_wm_loc;
                _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
                _chunk = dl_chunk_pop();
                _wm_loc = _wm;
                if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
                {
                  F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                  _chunk->prev = (F5Ptr32)0;
                }
                else
                {
                  DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                  _tail->next = (F5Ptr32)(u32)_chunk;
                  _chunk->prev = (F5Ptr32)(u32)_tail;
                }
                _chunk->next = (F5Ptr32)0;
                F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
                cur = _chunk->cmds;
              }
              ;
            }
          }
          ;
          {
            cur[0].words.dl_cmd_word = (((u32) (model->step_dt * 4096.0f)) & 0xFFFFU) | 0x05000000U;
            cur[0].words.dl_arg_word = ((node->vtx_seg_addr & 0xFFFFFFU) << 8) | 0x27U;
            cur[1].words.dl_cmd_word = (u32) node->tri_data;
            cur[1].words.dl_arg_word = (u32) node;
            cur[2].words.dl_cmd_word = (model->vel_x << 16) | model->vel_y;
            cur[2].words.dl_arg_word = (model->vel_z << 16) | model->u0.h.flags_lo;
            cur += 3;
          }
        }
      }

    }
    {
      HobTriNode *node;
      {
        {
          if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
          {
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
            cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            cur->words.dl_arg_word = 0;
            {
              F5_PTR_CELL(Gfx) *_wm_loc;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              _wm_loc = _wm;
              if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
              {
                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
              cur = _chunk->cmds;
            }
            ;
          }
        }
        ;
        {
          u32 sz = model->color_lut_count * 4;
          Gfx *_p = cur++;
          u32 n = ((sz + 7) & 0x1F8) - 1;
          u32 w0;
          if (sz != 0)
          {
            w0 = (n & 0xFF) | 0x01038000U;
          }
          else
          {
            w0 = 0x01038000U;
          }
          _p->words.dl_cmd_word = w0;
          _p->words.dl_arg_word = model->color_lut_ptr & 0xFFFFFFU;
        }
      }
      {
        {
          if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
          {
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
            cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            cur->words.dl_arg_word = 0;
            {
              F5_PTR_CELL(Gfx) *_wm_loc;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              _wm_loc = _wm;
              if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
              {
                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
              cur = _chunk->cmds;
            }
            ;
          }
        }
        ;
        {
          u32 sz = model->size_lut_count * 4;
          Gfx *_p = cur++;
          u32 n = ((sz + 7) & 0x1F8) - 1;
          u32 w0;
          if (sz != 0)
          {
            w0 = (n & 0xFF) | 0x01048000U;
          }
          else
          {
            w0 = 0x01048000U;
          }
          _p->words.dl_cmd_word = w0;
          _p->words.dl_arg_word = model->size_lut_ptr & 0xFFFFFFU;
        }
      }
      for (node = F5_PTR(HobTriNode, model->chunk_list_head); node != 0; node = F5_PTR(HobTriNode, node->next))
      {
        if (node->prim_flags != 0)
        {
          if ((cur + 5) > F5_PTR_GET(dl_capacity_watermark, Gfx))
          {
            F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
            cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            cur->words.dl_arg_word = 0;
            {
              F5_PTR_CELL(Gfx) *_wm_loc;
              _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
              _chunk = dl_chunk_pop();
              _wm_loc = _wm;
              if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
              {
                F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
                _chunk->prev = (F5Ptr32)0;
              }
              else
              {
                DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
                _tail->next = (F5Ptr32)(u32)_chunk;
                _chunk->prev = (F5Ptr32)(u32)_tail;
              }
              _chunk->next = (F5Ptr32)0;
              F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
              F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
              cur = _chunk->cmds;
            }
            ;
          }
          {
            cur[0].words.dl_cmd_word = (((u32) (model->fade_dist * 256.0f)) & 0xFFFFU) | 0x05010000U;
            cur[0].words.dl_arg_word = (((u32) (model->fade_dist_scaled * 256.0f)) << 16) | 0x24U;
            cur[1].words.dl_cmd_word = (u32) node->tri_data;
            cur[1].words.dl_arg_word = (((model->color_r << 24) | (model->color_g << 16)) | (model->color_b << 8)) | model->color_a;
            cur[2].words.dl_cmd_word = (((HobProjMtx *)packed_proj_mtx_handle_w)->m00_int << 16) | ((HobProjMtx *)packed_proj_mtx_handle_w)->m11_int;
            cur[2].words.dl_arg_word = (((HobProjMtx *)packed_proj_mtx_handle_w)->m00_frac << 16) | ((HobProjMtx *)packed_proj_mtx_handle_w)->m11_frac;
            cur[3].words.dl_cmd_word = (rec->w << 21) | (rec->h << 5);
            cur[3].words.dl_arg_word = (((u32) (model->quad_w * 256.0f)) << 16) | (((u32) (model->quad_h * 256.0f)) & 0xFFFFU);
            cur[4].words.dl_cmd_word = node->prim_flags;
            cur[4].words.dl_arg_word = model->u5C.b.clip_box_count_u8;
            cur += 5;
          }
        }
      }

    }
  }
  else
  {
    {
      {
        if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
          F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
          cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
          cur->words.dl_arg_word = 0;
          {
            F5_PTR_CELL(Gfx) *_wm_loc;
            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            _chunk = dl_chunk_pop();
            _wm_loc = _wm;
            if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
            {
              F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
              _chunk->prev = (F5Ptr32)0;
            }
            else
            {
              DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
              _tail->next = (F5Ptr32)(u32)_chunk;
              _chunk->prev = (F5Ptr32)(u32)_tail;
            }
            _chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
            cur = _chunk->cmds;
          }
          ;
        }
      }
      ;
      {
        u32 sz = model->color_lut_count * 4;
        Gfx *_p = cur++;
        u32 n = ((sz + 7) & 0x1F8) - 1;
        u32 w0;
        if (sz != 0)
        {
          w0 = (n & 0xFF) | 0x01038000U;
        }
        else
        {
          w0 = 0x01038000U;
        }
        _p->words.dl_cmd_word = w0;
        _p->words.dl_arg_word = model->color_lut_ptr & 0xFFFFFFU;
      }
    }
    {
      {
        if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
          F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
          cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
          cur->words.dl_arg_word = 0;
          {
            F5_PTR_CELL(Gfx) *_wm_loc;
            _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            _chunk = dl_chunk_pop();
            _wm_loc = _wm;
            if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
            {
              F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
              _chunk->prev = (F5Ptr32)0;
            }
            else
            {
              DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
              _tail->next = (F5Ptr32)(u32)_chunk;
              _chunk->prev = (F5Ptr32)(u32)_tail;
            }
            _chunk->next = (F5Ptr32)0;
            F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
            F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
            cur = _chunk->cmds;
          }
          ;
        }
      }
      ;
      {
        u32 sz = model->size_lut_count * 4;
        Gfx *_p = cur++;
        u32 n = ((sz + 7) & 0x1F8) - 1;
        u32 w0;
        if (sz != 0)
        {
          w0 = (n & 0xFF) | 0x01048000U;
        }
        else
        {
          w0 = 0x01048000U;
        }
        _p->words.dl_cmd_word = w0;
        _p->words.dl_arg_word = model->size_lut_ptr & 0xFFFFFFU;
      }
    }
    if (F5_PTR_GET(dl_capacity_watermark, Gfx) < (cur + 5))
    {
      F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
      cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
      cur->words.dl_arg_word = 0;
      {
        F5_PTR_CELL(Gfx) *_wm_loc;
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        _chunk = dl_chunk_pop();
        _wm_loc = _wm;
        if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
        {
          F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
          _chunk->prev = (F5Ptr32)0;
        }
        else
        {
          DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
          _tail->next = (F5Ptr32)(u32)_chunk;
          _chunk->prev = (F5Ptr32)(u32)_tail;
        }
        _chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
        F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
        cur = _chunk->cmds;
      }
      ;
    }
    {
      cur[0].words.dl_cmd_word = ((((model->particle_count >> 5) & 0xFFU) << 16) | 0x05000000U) | (((u32) (model->fade_dist * 256.0f)) & 0xFFFFU);
      cur[0].words.dl_arg_word = (((u32) (model->fade_dist_scaled * 256.0f)) << 16) | 0x24U;
      cur[1].words.dl_cmd_word = obj->pts_ptr;
      cur[1].words.dl_arg_word = (((model->color_r << 24) | (model->color_g << 16)) | (model->color_b << 8)) | model->color_a;
      cur[2].words.dl_cmd_word = (((HobProjMtx *)packed_proj_mtx_handle_w)->m00_int << 16) | ((HobProjMtx *)packed_proj_mtx_handle_w)->m11_int;
      cur[2].words.dl_arg_word = (((HobProjMtx *)packed_proj_mtx_handle_w)->m00_frac << 16) | ((HobProjMtx *)packed_proj_mtx_handle_w)->m11_frac;
      cur[3].words.dl_cmd_word = (rec->w << 21) | (rec->h << 5);
      cur[3].words.dl_arg_word = (((u32) (model->quad_w * 256.0f)) << 16) | (((u32) (model->quad_h * 256.0f)) & 0xFFFFU);
      cur[4].words.dl_cmd_word = 0xFFFFFFFFU;
      cur[4].words.dl_arg_word = model->u5C.b.clip_box_count_u8;
      cur += 5;
    }
  }
  {
    if (cur >= F5_PTR_GET(dl_capacity_watermark, Gfx))
    {
      F5_PTR_CELL(Gfx) *_wm = &dl_capacity_watermark;
      cur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
      cur->words.dl_arg_word = 0;
      {
        F5_PTR_CELL(Gfx) *_wm_loc;
        _lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        _chunk = dl_chunk_pop();
        _wm_loc = _wm;
        if (F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk) == 0)
        {
          F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_head_ptr_slots, _lane, F5_PTR_CELL(DisplayListChunk)), DisplayListChunk, _chunk);
          _chunk->prev = (F5Ptr32)0;
        }
        else
        {
          DisplayListChunk *_tail = (DisplayListChunk *)F5_PTR_LOAD(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void);
          _tail->next = (F5Ptr32)(u32)_chunk;
          _chunk->prev = (F5Ptr32)(u32)_tail;
        }
        _chunk->next = (F5Ptr32)0;
        F5_PTR_STORE(_wm_loc, Gfx, &_chunk->cmds[31]);
        F5_PTR_STORE(F5_PTR_IDX_LOAD(g_dl_lane_tail_ptr_slots, _lane, F5_PTR_CELL(void)), void, (void *)_chunk);
        cur = _chunk->cmds;
      }
      ;
    }
  }
  ;
  {
    Gfx *_p = cur++;
    _p->words.dl_cmd_word = G_RDPPIPESYNC;
    _p->words.dl_arg_word = 0;
  }
  cur->words.dl_cmd_word = G_ENDDL;
  cur->words.dl_arg_word = 0;
  dl_parity_buffer_set_activate();
}

/* --- member 45: actor_node_builder --- */
typedef struct Vtx8 {
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad;
} Vtx8;


typedef union DlChunkPtrU_anb {
    F5Ptr32 p;
    u32 u;
} DlChunkPtrU_anb;
typedef union GfxPtrU_anb {
    F5Ptr32 p;
    u32 u;
} GfxPtrU_anb;
typedef struct TexMatEntryActorNodeBuilder {
    u16 flags;
    u16 inst_idx;
} TexMatEntryActorNodeBuilder;


static __inline__ Gfx *dl_alloc_chunk(F5_PTR_CELL(Gfx) *wm) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *chunk = dl_chunk_pop();
    F5_PTR_CELL(DisplayListChunk) *tail_slot;
    if (F5_PTR_LOAD(g_dl_lane_head_ptr_slots[lane], DisplayListChunk) == NULL) {
        F5_PTR_STORE(g_dl_lane_head_ptr_slots[lane], DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    tail_slot = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_tail_ptr_slots[lane];
    chunk->next = (F5Ptr32)0;
    ((GfxPtrU_anb *)wm)->p = (F5Ptr32)(u32)&chunk->cmds[31];
    ((DlChunkPtrU_anb *)tail_slot)->p = (F5Ptr32)(u32)chunk;
    return chunk->cmds;
}

static __inline__ void actor_vtx_flush(void) {
    u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
    u32 masked = (span_bytes & 0x1F8) - 1;
    Gfx *p = F5_PTR(Gfx, dl_cmd_cursor_b_pp.group_gfx);
    u32 w0;
    if (span_bytes != 0) {
        w0 = (masked & 0xFF) | 0x01117000U;
    } else {
        w0 = 0x01117000U;
    }
    p->words.dl_cmd_word = w0;
    p->words.dl_arg_word = ((u32)dl_cmd_cursor_b_pp.vtx_count << 24) | ((u32)dl_cmd_cursor_b_pp.vtx_base & 0xFFFFFFU);
    vtx_cache_gen_w++;
    if (vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
}

static __inline__ Gfx *actor_vtx_push(Gfx *dl, u16 *out_idx, Vtx8 *src) {
    if (0x20 - dl_cmd_cursor_b_pp.vtx_count <= 0) {
        actor_vtx_flush();
        dl = dl_group_open_both_ctx(dl);
    }
    ((Vtx8 *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base))[dl_cmd_cursor_b_pp.vtx_count] = *src;
    *out_idx = dl_cmd_cursor_b_pp.vtx_count++;
    return dl;
}

void actor_node_builder(void *walkCtxPtr, HobNode *pActorNode) {
    u16 vtx_idx[32];
    Vtx8 vtx_buf[8];
    u8 memoB;
    u8 memoA;
    Gfx *dl;
    SpriteDesc *desc;
    InstRec *inst;
    s32 is_alpha;
    f32 half_w;
    f32 half_h;
    s32 tw;
    s32 th;

    pActorNode->frame_id = coldtbl_ptr.frame_counter;
    if (pActorNode->flags & 8) {
        s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        pActorNode->flags |= 0x10;
        pActorNode->xlu_chunk_head = NULL;
        pActorNode->opaque_chunk_head = NULL;
        g_dl_lane_head_ptr_slots[lane] = (u32)&pActorNode->opaque_chunk_head;
        g_dl_lane_tail_ptr_slots[lane] = (u32)((DisplayListChunk **)&dl_renderer_table_second[lane]);
        dl_lane_a_chunk_head_ptrs[lane] = (u32)&pActorNode->xlu_chunk_head;
        g_dl_pool_a_lane_tail_ptr_slots[lane] = (u32)((DisplayListChunk **)&dl_renderer_table_first[lane]);
    }

    dl = dl_alloc_chunk(&dl_capacity_watermark);
    desc = ((SpriteDesc *)pActorNode->desc);
    if ((u32)desc->mat_idx >= coldtbl_ptr.texmat_count) {
        pc_warn_oob_material("actor_node_builder", (u32)desc->mat_idx, coldtbl_ptr.texmat_count);
        return;
    }
    inst = &((InstRec *)inst_rec_tbl)[((TexMatEntryActorNodeBuilder *)texmat_table)[desc->mat_idx].inst_idx];
    is_alpha = (inst->flags & F5_TEX_FLAG_XLU_MASK) != 0;
    child_link_walk(pActorNode, dl, walkCtxPtr, is_alpha, pActorNode);
    dl = rsp_render_state_block_build(dl, pActorNode->flags, &memoB, &memoA);
    if (is_alpha != 0) {
        dl = material_stamp_pair_emit(dl, desc->mat_idx, pActorNode->flags, 0xA, &memoA, 0, &dl_capacity_watermark, 0);
    } else {
        dl = bucket_dl_emit(dl, desc->mat_idx, pActorNode->flags, 0xA, &memoA, &memoB, 0, &dl_capacity_watermark, 0);
    }

    if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        dl->words.dl_arg_word = 0;
        dl = dl_alloc_chunk(&dl_capacity_watermark);
    }
    {
        Gfx *p = dl++;
        p->words.dl_cmd_word = G_CLEARGEOMETRYMODE;
        p->words.dl_arg_word = 0xFFFFDFFFU;
    }

    half_w = desc->width * 0.5f * 256.0f;
    half_h = desc->height * 0.5f * 256.0f;
    vtx_buf[0].pos_y = 0;
    dl = dl_group_open_both_ctx(dl);

    vtx_buf[0].pos_z = (s16)(s32)half_h;
    vtx_buf[0].pos_x = (s16)(s32)-half_w;
    dl = actor_vtx_push(dl, &vtx_idx[0], &vtx_buf[0]);

    vtx_buf[0].pos_x = (s16)(s32)half_w;
    vtx_buf[0].pos_z = (s16)(s32)half_h;
    dl = actor_vtx_push(dl, &vtx_idx[1], &vtx_buf[0]);

    vtx_buf[0].pos_x = (s16)(s32)half_w;
    vtx_buf[0].pos_z = (s16)(s32)-half_h;
    dl = actor_vtx_push(dl, &vtx_idx[2], &vtx_buf[0]);

    vtx_buf[0].pos_x = (s16)(s32)-half_w;
    vtx_buf[0].pos_z = (s16)(s32)-half_h;
    dl = actor_vtx_push(dl, &vtx_idx[3], &vtx_buf[0]);

    if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        dl->words.dl_arg_word = 0;
        dl = dl_alloc_chunk(&dl_capacity_watermark);
    }
    {
        Gfx *p = dl++;
        p->words.dl_cmd_word = F5_G_SETPRIMCOLOR_LOD;
        p->words.dl_arg_word = ((u32)desc->r << 24) | ((u32)desc->g << 16) | ((u32)desc->b << 8) | desc->a;
    }

    tw = inst->w << 5;
    th = inst->h << 5;
    if (dl + 4 > F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        dl->words.dl_arg_word = 0;
        dl = dl_alloc_chunk(&dl_capacity_watermark);
    }
    dl[0].words.dl_cmd_word = 0xB4000600U;
    dl[1].words.dl_cmd_word = 0;
    dl[0].words.dl_arg_word = (((vtx_idx[0] * 0x28) + 0x600) << 16) | ((vtx_idx[1] * 0x28) + 0x600);
    dl[1].words.dl_arg_word = (((vtx_idx[2] * 0x28) + 0x600) << 16) | ((vtx_idx[3] * 0x28) + 0x600);
    dl[2].words.dl_cmd_word = 0xFFF0FFF0U;
    dl[2].words.dl_arg_word = ((tw - 0x10) << 16) | 0xFFF0U;
    dl[3].words.dl_cmd_word = ((tw - 0x10) << 16) | ((th - 0x10) & 0xFFFFU);
    dl[3].words.dl_arg_word = 0xFFF00000U | ((th - 0x10) & 0xFFFFU);
    dl += 4;

    actor_vtx_flush();

    if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->words.dl_cmd_word = F5_G_JUMP_CHUNK;
        dl->words.dl_arg_word = 0;
        dl = dl_alloc_chunk(&dl_capacity_watermark);
    }
    {
        Gfx *p = dl++;
        p->words.dl_cmd_word = G_RDPPIPESYNC;
        p->words.dl_arg_word = 0;
    }
    dl->words.dl_cmd_word = G_ENDDL;
    dl->words.dl_arg_word = 0;
    dl_parity_buffer_set_activate();
}
/* --- member 46: coldtbl_init_caller --- */



s32 coldtbl_init_caller(s16 widthWord, s16 heightWord, s16 heightExtraAWord, s16 heightExtraBWord, s32 extraWord, ArenaNode *pArenaNodes, u32 arenaBytes, s32 *pStreamPairArr, s32 texelBaseWord, s32 palDeltaBytes, s32 fbBaseWord, s32 fbOffsetWord, u32 flagsWord, u16 texMatCountWord, u16 texChanIdWord, u16 texHashBytes, u16 emitStatCountWord, u16 xformCountWord, s32 initArgWord)
{
  TexRelayArg relay = {0};
  u32 i;
  ArenaNode *cur;
  ArenaNode *prev;
  ArenaNode *end;
  float defaultF38Float;
  u32 uk;
  s32 sk;
  void *xform_tmp;
  osCreateMesgQueue(((u8 *)(&resource_mgr_port)), resource_mgr_msgq_buf, 1);
  osSendMesg(((u8 *)(&resource_mgr_port)), 0, 0);
  dl_mutex_recursion_count = 0;
  dl_mutex_owner_tcb_w = 0;
  coldtbl_ptr.w = widthWord;
  coldtbl_ptr.h = heightWord;
  coldtbl_ptr.owner_thread = 0;
  coldtbl_ptr.full_h = (heightWord + heightExtraAWord) + heightExtraBWord;
  if (!(flagsWord & 0x200))
  {
    coldtbl_ptr.seg_base = extraWord;
  }
  else
  {
    coldtbl_ptr.seg_base = 0;
  }
  coldtbl_ptr.default_othermode_state = coldtbl_ptr.othermode_state = (flagsWord & 1) ? (1) : ((flagsWord & 2) ? (2) : (0));
  coldtbl_ptr.fb_slot_sel = (flagsWord >> 2) & 1;
  coldtbl_ptr.status_mask_sel_d = (flagsWord >> 5) & 1;
  coldtbl_ptr.status_mask_sel_b = (flagsWord >> 3) & 1;
  coldtbl_ptr.status_mask_sel_c = (flagsWord >> 4) & 1;
  coldtbl_ptr.interlace_flag = (flagsWord >> 6) & 1;
  coldtbl_ptr.dup_fb_flag = (flagsWord >> 7) & 1;
  coldtbl_ptr.mode_code_u8 = (flagsWord >> 8) & 1;
  coldtbl_ptr.texel_base = texelBaseWord;
  coldtbl_ptr.pal_base = texelBaseWord + palDeltaBytes;
  coldtbl_ptr.aspect = 1.3333334f;
  coldtbl_ptr.othermode_def_a = 0x40;
  coldtbl_ptr.othermode_def_b = 0;
  coldtbl_ptr.init_state = 0;
  coldtbl_ptr.alt_othermode_en = 0;
  coldtbl_ptr.tex_rec_seq = 0;
  rect_supply_tbl_pp = 0;
  coldtbl_ptr.texmat_count = texMatCountWord;
  texmat_table = (u32)(heap_alloc(coldtbl_ptr.texmat_count * 0x14, 0));
  mem_zero_dcache((void *)texmat_table, coldtbl_ptr.texmat_count * 0x14);
  relay.flags &= ~1;
  { static const TexChan default_ch = { { F5_BE_BYTES32(0x6d61745fU), F5_BE_BYTES32(0x64656661U), F5_BE_BYTES32(0x756c7400U) } }; relay.ch = default_ch; }
  tex_desc_relay(&relay, 0);
  coldtbl_ptr.stamp_count = coldtbl_ptr.texmat_count + 1;
  coldtbl_ptr.stamp_sweep_count = (coldtbl_ptr.stamp_count / 0xFFU) + 2;
  F5_PTR_IDX_STORE(stamp_table_heads_ptr, 0, u8, (u8 *)heap_alloc(coldtbl_ptr.stamp_count * 4, 0));
  F5_PTR_IDX_STORE(stamp_table_heads_ptr, 1, u8, (u8 *)heap_alloc(coldtbl_ptr.stamp_count, 0));
  stamp_table_heads[0] = (u32)heap_alloc(coldtbl_ptr.stamp_count * 4, 0);
  stamp_table_heads[1] = (u32)heap_alloc(coldtbl_ptr.stamp_count, 0);
  /* [pc_port widescreen] Expand xform / InstNode / emit-stat / child-link pools
   * in 8MB Expansion Pak mode so wide FOV views never hit retail 4:3 capacities.
   * Keep retail sizes in 4MB mode so tight 4MB levels (e.g. l12 Mine Car) do not
   * lose ~108 KB of guest heap headroom and OOM during FX spawning. */
  if (boot_type_flag_w > 0x400000) {
    if (xformCountWord < 1024) {
      xformCountWord = 1024;
    }
    if (initArgWord < 1536) {
      initArgWord = 1536;
    }
    if (emitStatCountWord < 2048) {
      emitStatCountWord = 2048;
    }
  }
  xform_tmp = heap_alloc(xformCountWord * 0x30, 0);
  coldtbl_ptr.dl_parity = 0;
  defaultF38Float = 400.0f;
  coldtbl_ptr.xform_count = xformCountWord;
  F5_PTR_STORE(&xform_rec_array_base_pp, void, xform_tmp);
  {
    s32 a70 = pStreamPairArr[0];
    s32 a71 = pStreamPairArr[1];
    coldtbl_ptr.fill_r = 0;
    coldtbl_ptr.fill_g = 0;
    coldtbl_ptr.fill_b = 0;
    coldtbl_ptr.pass_cmd_en = 1;
    coldtbl_ptr.do_pass0 = ((flagsWord >> 9) ^ 1) & 1;
    coldtbl_ptr.do_pass1 = 1;
    ushort_tbl_p = 0;
    coldtbl_ptr.u78_view.words.stream_pair_0 = a70;
    coldtbl_ptr.u78_view.words.stream_pair_1 = a71;
  }
  dl_color_bytes_store(0xFF, 0xFF, 0xFF);
  coldtbl_ptr.grad_start = defaultF38Float;
  coldtbl_ptr.rsp_done_msg_pending = 0;
  coldtbl_ptr.rsp_task_active = coldtbl_ptr.rsp_done_msg_pending;
  coldtbl_ptr.park_msg_pending = coldtbl_ptr.rsp_task_active;
  vi_latch_cfg_entries[10] = fbBaseWord;
  coldtbl_ptr.grad_end = 720.0f;
  vi_latch_cfg_entries[11] = (fbBaseWord - 0x10) + ((unsigned long long) fbOffsetWord);
  g_dl_stamp_gen_tag = 1;
  coldtbl_ptr.park_msg_flag = coldtbl_ptr.park_msg_pending;
  coldtbl_ptr.rsp_task_state = 0;
  for (i = 0; i < coldtbl_ptr.stamp_count; i++)
  {
    F5_PTR(u8, stamp_table_heads_ptr[1])[i] = 0;
  }

  for (i = 0; i < coldtbl_ptr.stamp_count; i++)
  {
    F5_PTR(u8, stamp_table_heads[1])[i] = 0;
  }

  stamp_tag_cursor_b = 0;
  stamp_tag_cursor_a = 0;
  coldtbl_init(texChanIdWord, texChanIdWord, initArgWord);
  cur = pArenaNodes;
  prev = 0;
  end = (ArenaNode *) (((u8 *) cur) + ((arenaBytes / 0x108U) * 0x108));
  dl_free_chunk_count_w = 0;
  for (; cur < end; cur++)
  {
    cur->prev = (u32)(prev);
    prev = cur;
    dl_free_chunk_count_w++;
    cur->next = (u32)(cur + 1);
  }
  cur[-1].next = 0;
  F5_PTR_STORE((&dl_arena_freelist_pp), ArenaNode, pArenaNodes);
  for (uk = 0; uk < 2; uk++)
  {
    dl_parity_pool_b_head_ptrs[uk] = 0;
    dl_parity_pool_a_head_ptrs[uk] = 0;
    g_dl_parity_chunk_heads[uk] = 0;
  }

  inflight_rec_list_tail_pp = 0;
  inflight_rec_list_head_pp = 0;
  coldtbl_ptr.frame_counter = 1;
  emit_base_statics_ptr_w = (u32)heap_alloc(emitStatCountWord << 3, 0);
  g_dl_emit_stat_count = emitStatCountWord;
  tex_hash_tbl_pp = (u32)heap_alloc((unsigned long) texHashBytes, 0);
  tex_hash_table_byte_size = texHashBytes;
  mem_zero_dcache((void *)tex_hash_tbl_pp, tex_hash_table_byte_size);
  for (sk = 31; sk >= 0; sk--)
  {
    dl_vertex_slot_hash_hash_entries[sk].gen = 0;
  }

  vtx_cache_gen_w = 1;
  g_dl_vtx_hash_gc_cursor = 0;
  g_vi_prev_timestamp.prev = -1;
  g_vi_prev_timestamp.delta = 0;
  coldtbl_ptr.dc0_retry_flag = 0;
  ushort_tbl_p = 0;
  g_dl_child_link_bufs[0] = (u32)heap_alloc((u32)PC_CHILD_LINK_RING_CAP() * 0x40, 0);
  g_dl_child_link_bufs[1] = (u32)heap_alloc((u32)PC_CHILD_LINK_RING_CAP() * 0x40, 0);
  return 1;
}
/* --- member 47: dl_chunk_new --- */


Gfx *dl_chunk_new(F5_PTR_CELL(Gfx) *end_out) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *chunk = dl_chunk_pop();
    F5_PTR_CELL(DisplayListChunk) *head = (F5_PTR_CELL(DisplayListChunk) *)g_dl_lane_head_ptr_slots[lane];
    if (F5_PTR_LOAD(head, DisplayListChunk) == 0) {
        F5_PTR_STORE(head, DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(g_dl_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
    F5_PTR_STORE(end_out, Gfx, &chunk->cmds[31]);
    return chunk->cmds;
}

/* --- member 48: vi_mode_apply_with_coldtbl --- */


void vi_mode_apply_with_coldtbl(
    s16 width, s16 height, u16 vTop, u16 vBot,
    void *fbPtrsAddr, s32 depthBufAddr, s32 dlArenaAddr, s32 dlArenaSize,
    void *coldTblAddr, s32 texPoolSize, s32 vtxPoolSize, s32 mtxPoolSize,
    s32 auxPoolSize, u32 modeFlags, u8 fieldOffsetWord,
    u16 cfgParam0, u16 cfgParam1, u16 cfgParam2, u16 cfgParam3, u16 cfgParam4, s32 cfgExtra) {
    u8 bit12;
    g_dl_viewport.vp.vtrans[2] = 0x1FF;
    g_dl_viewport.vp.vscale[2] = 0x1FF;
    mix_tweak_word_pair_zero();
    bit12 = (modeFlags >> 12) & 1;
    coldtbl_ptr.sealed_frame_pending = 0;
    coldtbl_ptr.cblift_mode = bit12;
    coldtbl_ptr.pos_scale_en = bit12;
    vi_mode_record_setup(
        width, height, (u16)vTop, (u16)vBot,
        (modeFlags >> 2) & 1, (modeFlags >> 3) & 1, (modeFlags >> 4) & 1,
        (modeFlags >> 5) & 1, (modeFlags >> 6) & 1, (modeFlags >> 7) & 1,
        (modeFlags >> 8) & 1, F5_PTR(void, fbPtrsAddr), fieldOffsetWord, 0);
    coldtbl_init_caller(
        width, height, (s16)vTop, (s16)vBot,
        depthBufAddr, F5_PTR(void, dlArenaAddr), dlArenaSize, F5_PTR(void, coldTblAddr), texPoolSize, vtxPoolSize, mtxPoolSize, auxPoolSize, modeFlags,
        cfgParam0, cfgParam1, cfgParam2, cfgParam3, cfgParam4, cfgExtra);
    g_vi_coldtbl_work_buf_ptr = heap_alloc(0x1280, 0x80);
}

/* --- member 49: vi_mode_reinit_with_coldtbl --- */


void vi_mode_reinit_with_coldtbl(
    s16 width, s16 height, u16 vTop, u16 vBot,
    void *fbPtrsAddr, s32 depthBufAddr, s32 dlArenaAddr, s32 dlArenaSize,
    void *coldTblAddr, s32 texPoolSize, s32 vtxPoolSize, s32 mtxPoolSize,
    s32 auxPoolSize, u32 modeFlags, u8 fieldOffsetWord,
    u16 cfgParam0, u16 cfgParam1, u16 cfgParam2, u16 cfgParam3, u16 cfgParam4, s32 cfgExtra) {
    u8 bit12;
    present_barrier_and_frame_record_drain();
    fb_display_mode_reinit_cycle();
    dc0_lock_round();
    mix_tweak_word_pair_zero();
    bit12 = (modeFlags >> 12) & 1;
    coldtbl_ptr.sealed_frame_pending = 0;
    coldtbl_ptr.cblift_mode = bit12;
    coldtbl_ptr.pos_scale_en = bit12;
    vi_mode_record_setup(
        width, height, (u16)vTop, (u16)vBot,
        (modeFlags >> 2) & 1, (modeFlags >> 3) & 1, (modeFlags >> 4) & 1,
        (modeFlags >> 5) & 1, (modeFlags >> 6) & 1, (modeFlags >> 7) & 1,
        (modeFlags >> 8) & 1, F5_PTR(void, fbPtrsAddr), fieldOffsetWord, 1);
    coldtbl_init_caller(
        width, height, (s16)vTop, (s16)vBot,
        depthBufAddr, F5_PTR(void, dlArenaAddr), dlArenaSize, F5_PTR(void, coldTblAddr), texPoolSize, vtxPoolSize, mtxPoolSize, auxPoolSize, modeFlags,
        cfgParam0, cfgParam1, cfgParam2, cfgParam3, cfgParam4, cfgExtra);
}

/* --- member 50: dc0_retry_wait --- */
void dc0_retry_wait(void) {
    while (coldtbl_ptr.sealed_frame_pending != 0) {
        dc0_lock_round();
    }
    coldtbl_ptr.dc0_retry_flag = 1;
    heap_tertiary_region_ptr_zero();
}

/* --- member 51: tertiary_heap_gate_flag_set_one --- */

void tertiary_heap_gate_flag_set_one(void)

{
  g_heap_tertiary_inhibit_flag = 1;
  return;
}

/* --- member 52: frame_counter_reset --- */

void frame_counter_reset(void)

{
  dl_frame_consume();
  dl_segment_count = 0;
  stamp_index = 0;
  g_dl_renderer_table_cursor = 0;
  child_link_frame_count = 0;
  frame_seg_counter = 0;
  mem_zero_dcache(((s32)&(*(s32 *)g_dl_seg_buckets)),0x600);
  return;
}

/* --- member 53: node_pending_pair_clear --- */

void node_pending_pair_clear(HobNode *node)
{
  node->u2c.state_word = F5_PACK_BE_U16_PAIR(0, 0xffff);
  node->frame_id = 0;
  return;
}

/* --- member 54: record_emit_driver --- */
typedef struct Rs3dEmitRecordWordView {
    u8 _pad[8];
    s32 flags_or_olst;
} Rs3dEmitRecordWordView;

void record_emit_driver(s32 emitRecordPtrWord) {
    u8 mtx_buf[64];

    g_dl_prim_depth_word = 0x7FE0;
    F5_PTR(Rs3dEmitRecordWordView, emitRecordPtrWord)->flags_or_olst = (s32) ((F5_PTR(Rs3dEmitRecordWordView, emitRecordPtrWord)->flags_or_olst | 8) & ~0x10);
    matrix_identity_init((s32) mtx_buf);
    tile_stream_emit(mtx_buf, F5_PTR(void, emitRecordPtrWord), 0U, 0);
}
/* --- member 55: dl_color_store_and_coldtbl_gradient_set --- */


void dl_color_store_and_coldtbl_gradient_set(s32 redByte, s32 greenByte, s32 blueByte, f32 gradStart, f32 gradSpanDivisor) {
    dl_color_bytes_store(redByte & 0xFF, greenByte & 0xFF, blueByte & 0xFF);
    {
        ColdTblState *pState = &coldtbl_ptr;
        pState->grad_start = gradStart;
    }
    {
        ColdTblState *pState = &coldtbl_ptr;
        pState->grad_end = (f32) (((32.0f) / gradSpanDivisor) + gradStart);
    }
}

/* --- member 56: coldtbl_gradient_range_set --- */

void coldtbl_gradient_range_set(f32 gradientStartF, f32 gradientEndF) {
    (((ColdTblState *)&coldtbl_ptr)->grad_start) = gradientStartF;
    (((ColdTblState *)&coldtbl_ptr)->grad_end) = gradientEndF;
}

/* --- member 57: dl_color_bytes_store --- */


void dl_color_bytes_store(u8 color_byte_at_33, u8 color_byte_at_34, u8 color_byte_at_35) {
    coldtbl_ptr.color_rgb[0] = color_byte_at_33;
    coldtbl_ptr.color_rgb[1] = color_byte_at_34;
    coldtbl_ptr.color_rgb[2] = color_byte_at_35;
}

/* --- member 58: tex_alt_state_flag_set --- */

void tex_alt_state_flag_set(u8 alt_state_byte)

{
  g_coldtbl_tex_state_alt_flag = alt_state_byte;
  return;
}

/* --- member 59: color_rgb_bytes_store --- */


void color_rgb_bytes_store(s8 color_byte_at_2c, s8 color_byte_at_2d, s8 color_byte_at_2e) {
    coldtbl_ptr.fill_r = color_byte_at_2c;
    coldtbl_ptr.fill_g = color_byte_at_2d;
    coldtbl_ptr.fill_b = color_byte_at_2e;
}

/* --- member 60: dl_clear_pass_enable_set --- */

void dl_clear_pass_enable_set(u8 stored_byte)

{
  g_coldtbl_clear_pass_en = stored_byte;
  return;
}

/* --- member 61: dl_append_rect_arg_b_set --- */

void dl_append_rect_arg_b_set(u8 stored_byte)

{
  dl_append_rect_arg_b = stored_byte;
  return;
}

/* --- member 62: dl_append_rect_arg_a_set --- */

void dl_append_rect_arg_a_set(u8 stored_byte)

{
  dl_append_rect_arg_a = stored_byte;
  return;
}

/* --- member 63: dl_ushort_table_ptr_set --- */

void dl_ushort_table_ptr_set(u32 ushort_table_addr)

{
  ushort_tbl_p = ushort_table_addr;
  return;
}

/* --- member 64: canvas_scale_word_store --- */

void canvas_scale_word_store(u32 stored_word)

{
  rect_supply_tbl_pp = stored_word;
  return;
}

/* --- member 65: render_state_operand_a_select_from_table --- */

void render_state_operand_a_select_from_table(s32 operandSelIdx) {
    render_state_cmd_operand_a = (((s32 *)render_state_operand_sel_tbl_a))[operandSelIdx & 0xFF];
}

/* --- member 66: render_state_operand_b_select_from_table --- */

void render_state_operand_b_select_from_table(s32 operandSelIdx) {
    render_state_cmd_operand_b = (((s32 *)render_state_operand_sel_tbl_b))[operandSelIdx & 0xFF];
}

/* --- member 67: sample_frame_time_ratios --- */

void sample_frame_time_ratios(f32 *outRatiosFloatPtr) {
    f32 v;
    vi_mutex_acquire();
    outRatiosFloatPtr[0] = vi_time_ratio_sample() * 0.001f;
    if (coldtbl_ptr.sealed_frame_pending != 0) {
        v = vi_count_timing_ratio_delta();
    } else {
        v = (f32)g_vi_frame_delta_ticks / (f32)g_vi_ticks_per_frame;
    }
    outRatiosFloatPtr[1] = v;
    sync_release_pair_post_b();
}

/* --- member 68: audio_callback_slot_claim --- */


s32 audio_callback_slot_claim(s32 val) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (coldtbl_ptr.u64_view.slot_vals[i] == 0) {
            coldtbl_ptr.u64_view.slot_vals[i] = val;
            return 1;
        }
    }
    return 0;
}
/* --- member 69: coldtbl_f64_slots_zero_first_match --- */


void coldtbl_f64_slots_zero_first_match(s32 slotValueToClear) {
    s32 slotIdx;
    for (slotIdx = 0; slotIdx < 2; slotIdx++) {
        if (coldtbl_ptr.u64_view.slot_vals[slotIdx] == slotValueToClear) {
            coldtbl_ptr.u64_view.slot_vals[slotIdx] = 0;
            break;
        }
    }
}

/* --- member 70: coldtbl_record_bytes_total --- */

int coldtbl_record_bytes_total(void)

{
  return dl_free_chunk_count_w * 0x108;
}

/* --- member 71: logo_float_table_fill --- */
void logo_float_table_fill(f32 *floatTablePtr, f32 roleValue) {
    g_dl_tex_coord_scale = roleValue;
    g_dl_rsp_param_vec3_s16[0] = (s16) (s32) (floatTablePtr[0] * 256.0f);
    g_dl_rsp_param_vec3_s16[1] = (s16) (s32) (floatTablePtr[1] * 256.0f);
    g_dl_rsp_param_vec3_s16[2] = (s16) (s32) (floatTablePtr[2] * 256.0f);
}

/* --- member 72: coldtbl_sync_acquire_gate --- */

void coldtbl_sync_acquire_gate(void)

{
  if ((dl_mutex_owner_tcb_w != F5_RUNNING_THREAD()) ||
     (dl_mutex_recursion_count = dl_mutex_recursion_count + 1, dl_mutex_recursion_count == 1)) {
    osRecvMesg(((s32)&resource_mgr_port),0,1);
    dl_mutex_recursion_count = 1;
    dl_mutex_owner_tcb_w = (u32)(F5_RUNNING_THREAD());
  }
  return;
}

/* --- member 73: coldtbl_sync_release_gate --- */
void coldtbl_sync_release_gate(void) {
    if ((dl_mutex_owner_tcb_w != F5_RUNNING_THREAD()) || (--dl_mutex_recursion_count == 0)) {
        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */
        dl_mutex_owner_tcb_w = 0;
        __sync_synchronize();
        osSendMesg(((s32 *)(&resource_mgr_port)), 0, 0);
    }
}

/* --- member 74: frame_time_delta_latch --- */

void frame_time_delta_latch(void) {
    if (g_vi_prev_timestamp.prev == -1) {
        g_vi_prev_timestamp.delta = 0;
    } else {
        g_vi_prev_timestamp.delta = g_vi_retrace_timestamp - g_vi_prev_timestamp.prev;
    }
    g_vi_prev_timestamp.prev = g_vi_retrace_timestamp;
}

/* --- member 75: coldtbl_f64_slots_zero_all --- */


void coldtbl_f64_slots_zero_all(void) {
    s32 slotIdx;
    for (slotIdx = 1; slotIdx >= 0; slotIdx--) {
        coldtbl_ptr.u64_view.slot_vals[slotIdx] = 0;
    }
}
/* --- member 76: seal_tail_consumer --- */


Gfx *seal_tail_consumer(Gfx *dlEmitChanArg, MeshDesc *sealArgPtrArg) {
    if (F5_PTR(struct LightNode, sealArgPtrArg->light_list) != 0 || g_dl_segment_light_list != 0) {
        XformRec *xform = &F5_PTR_LOAD(&xform_rec_array_base_pp, XformRec)[sealArgPtrArg->xform_idx & 0xFFF];
        XformRec *xform2;
        F5_PTR_CELL(void) *cur;
        if (sealArgPtrArg->render_flags & 0x102) {
            xform2 = &F5_PTR_LOAD(&xform_rec_array_base_pp, XformRec)[sealArgPtrArg->xform_idx2];
        } else {
            xform2 = 0;
        }
        if (!(sealArgPtrArg->render_flags & 0x800)) {
            cur = (F5_PTR_CELL(void) *)g_dl_segment_light_list;
            while (cur != 0) {
                xform_rec_vec3_transform(cur, xform, xform2);
                cur = (F5_PTR_CELL(void) *)F5_PTR_LOAD(cur, void);
            }
        }
        cur = (F5_PTR_CELL(void) *)F5_PTR(struct LightNode, sealArgPtrArg->light_list);
        while (cur != 0) {
            xform_rec_vec3_transform(cur, xform, xform2);
            cur = (F5_PTR_CELL(void) *)F5_PTR_LOAD(cur, void);
        }
    }
    return dl_chunk_light_chain_emit(dlEmitChanArg, sealArgPtrArg);
}

/* --- member 77: othermode_flag22e_assign_wrapper --- */

void *othermode_flag22e_assign_wrapper(void *fwd_a,void *fwd_b,F5_PTR_CELL(void) *fwd_c)

{
  dl_matrix_cmd_pair_emit(fwd_b);
  return cblift_guarded_assign_site(fwd_a,fwd_b,fwd_c,g_dl_othermode_sel_flag);
}

/* --- member 78: resolve_tex_hash_keys_to_slot_indices --- */

u8 resolve_tex_hash_keys_to_slot_indices(u8 *dst, u16 *src, u8 count) {
    u32 misses = 0;
    u32 i;
    for (i = 0; i < count; i++) {
        u16 key = src[i] & 0x7FFF;
        u8 idx = (F5_PTR_LOAD((&tex_hash_tbl_pp), u8))[key];
        if (dl_vertex_slot_hash_hash_entries[idx].gen == vtx_cache_gen_w &&
            dl_vertex_slot_hash_hash_entries[idx].idx == key) {
            dst[i] = idx;
        } else {
            dst[i] = 0xFF;
            misses++;
        }
    }
    return misses;
}

/* --- member 79: bump_vertex_cache_generation --- */

void bump_vertex_cache_generation(void) {
    if (++vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
}

/* --- member 80: coldtbl_ctrl_block_init --- */

void coldtbl_ctrl_block_init(void) {
    osCreateMesgQueue(((s32 *)(&resource_mgr_port)), ((s32 *)resource_mgr_msgq_buf), 1);
    osSendMesg(((s32 *)(&resource_mgr_port)), 0, 0);
    dl_mutex_recursion_count = 0;
    dl_mutex_owner_tcb_w = 0;
}

/* --- member 81: dl_chunk_arena_init --- */

typedef struct DlArenaGfx {
    u32 w0;
    u32 w1;
} DlArenaGfx;

typedef struct DlArenaChunk {
    u32 next;
    u32 prev;
    DlArenaGfx cmds[32];
} DlArenaChunk;


void dl_chunk_arena_init(DlArenaChunk *base, u32 bytes)
{
    DlArenaChunk *cur;
    DlArenaChunk *end;
    DlArenaChunk *prev;
    u32 i;

    cur = base;
    dl_free_chunk_count_w = 0;
    end = base + (bytes / sizeof(DlArenaChunk));
    prev = 0;
    while (cur < end) {
        cur->prev = (u32)prev;
        prev = cur;
        dl_free_chunk_count_w++;
        cur->next = (u32)(cur + 1);
        cur++;
    }
    cur[-1].next = 0;
    F5_PTR_STORE((&dl_arena_freelist_pp), DlArenaChunk, base);
    for (i = 0; i < 2; i++) {
        dl_parity_pool_b_head_ptrs[i] = 0;
        dl_parity_pool_a_head_ptrs[i] = 0;
        g_dl_parity_chunk_heads[i] = 0;
    }
}

/* --- member 82: free_list_pair_unlink --- */
typedef struct FreeNode {
    F5Ptr32 next;
    F5Ptr32 prev;
} FreeNode;

void free_list_pair_unlink(FreeNode *pHead) {
    FreeNode *pOldFreeHead;
    FreeNode *pTail;
    s32 nodeCount;

    pTail = pHead;
    if (pHead != NULL) {
        nodeCount = 1;
        if (pHead->next != (F5Ptr32)0) {
            do {
                pTail = F5_PTR(FreeNode, pTail->next);
                nodeCount += 1;
            } while (pTail->next != (F5Ptr32)0);
        }
        pOldFreeHead = F5_PTR(FreeNode, dl_arena_freelist_pp);
        pTail->next = (F5Ptr32)(u32)pOldFreeHead;
        if (pOldFreeHead != NULL) {
            pOldFreeHead->prev = (F5Ptr32)(u32)pTail;
        }
        dl_arena_freelist_pp = (F5Ptr32)(u32)pHead;
        pHead->prev = (F5Ptr32)0;
        dl_free_chunk_count_w += nodeCount;
    }
}

/* --- member 83: append_dl_chunk_to_lane_list_and_return_cmds --- */


Gfx *append_dl_chunk_to_lane_list_and_return_cmds(void) {
    s32 lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
    DisplayListChunk *chunk = dl_chunk_pop();
    F5_PTR_CELL(DisplayListChunk) *head = (F5_PTR_CELL(DisplayListChunk) *)dl_lane_a_chunk_head_ptrs[lane];
    if (F5_PTR_LOAD(head, DisplayListChunk) == 0) {
        F5_PTR_STORE(head, DisplayListChunk, chunk);
        chunk->prev = (F5Ptr32)0;
    } else {
        DisplayListChunk *tail = F5_PTR_LOAD(g_dl_pool_a_lane_tail_ptr_slots[lane], DisplayListChunk);
        tail->next = (F5Ptr32)(u32)chunk;
        chunk->prev = (F5Ptr32)(u32)tail;
    }
    chunk->next = (F5Ptr32)0;
    F5_PTR_STORE(g_dl_pool_a_lane_tail_ptr_slots[lane], DisplayListChunk, chunk);
    return chunk->cmds;
}

/* --- member 84: dl_chunk_pop_head_link_return_cmds --- */

int * dl_chunk_pop_head_link_return_cmds(void)

{
  s32 otherLane;
  int *chunkPtr;
  u32 *headSlotPtr;
  int *oldHeadPtr;
  int linkVal;
  int headTblBase;
  
  otherLane = dl_arena_owner != F5_RUNNING_THREAD();
  chunkPtr = (int *)dl_chunk_pop();
  headTblBase = (int)&dl_lane_b_chunk_head_ptrs;
  headSlotPtr = (u32 *)((u32)otherLane * 4 + headTblBase);
  linkVal = *(int *)*headSlotPtr;
  if (linkVal != 0) {
    F5_PTR_STORE((u32)linkVal + 4, int, chunkPtr);
  }
  oldHeadPtr = (int *)*headSlotPtr;
  linkVal = *oldHeadPtr;
  *oldHeadPtr = (int)chunkPtr;
  *chunkPtr = linkVal;
  return chunkPtr + 2;
}

/* --- member 85: reset_inflight_record_list --- */

void reset_inflight_record_list(void) {
    inflight_rec_list_tail_pp = 0;
    inflight_rec_list_head_pp = 0;
}

/* --- member 86: clamp_perspective_z_to_ndc --- */


f32 clamp_perspective_z_to_ndc(f32 perspZValue) {
    if (perspZValue < g_dl_cam_near_z) {
        perspZValue = g_dl_cam_near_z * 256.0f;
    } else {
        perspZValue = perspZValue * 256.0f;
    }
    perspZValue = ((g_dl_persp_z_coef * perspZValue) + g_dl_persp_z_bias) / perspZValue;
    if (perspZValue < -1.0f) {
        return -1.0f;
    }
    return (perspZValue > 1.0f) ? 1.0f : perspZValue;
}

/* --- member 87: quantize_perspective_z_to_depth16 --- */

s32 quantize_perspective_z_to_depth16(f32 perspZFloat) {
    f32 scaled;
    f32 v;
    if (perspZFloat < g_dl_cam_near_z) {
        scaled = g_dl_cam_near_z * 256.0f;
    } else {
        scaled = perspZFloat * 256.0f;
    }
    scaled = ((g_dl_persp_z_coef * scaled) + g_dl_persp_z_bias) / scaled;
    if (scaled < -1.0f) {
        v = -1.0f;
    } else if (scaled > 1.0f) {
        v = 1.0f;
    } else {
        v = scaled;
    }
    return (u32)(((v * 511.0f) + 511.0f) * 32.0f) & 0xFFFF;
}

/* --- member 88: quantize_perspective_z_return_tail --- */

void quantize_perspective_z_return_tail(void) {

}

/* --- member 89: tex_hash_table_alloc_and_reset --- */
void tex_hash_table_alloc_and_reset(s32 size)
{
  s32 hashSlotIdx;
  void *hashTblPtr = heap_alloc(size, 0);
  tex_hash_tbl_pp = (u32)hashTblPtr;
  tex_hash_table_byte_size = size;
  mem_zero_dcache(hashTblPtr, tex_hash_table_byte_size);
  for (hashSlotIdx = 31; hashSlotIdx >= 0; hashSlotIdx--)
  {
    dl_vertex_slot_hash_hash_entries[hashSlotIdx].gen = 0;
  }


  vtx_cache_gen_w = 1;
  g_dl_vtx_hash_gc_cursor = 0;


}

/* --- member 90: advance_vertex_hash_cursor_and_clear_slot_gen --- */
void advance_vertex_hash_cursor_and_clear_slot_gen(void) {
    u8 idx = g_dl_vtx_hash_gc_cursor++;
    dl_vertex_slot_hash_hash_entries[idx].gen = 0;
    if (g_dl_vtx_hash_gc_cursor >= 0x20) {
        g_dl_vtx_hash_gc_cursor = 0;
    }
}
/* --- member 91: dl_prim_flush_then_group_open_vertex_hash_reserve --- */

void dl_prim_flush_then_group_open_vertex_hash_reserve(u32 forwardedArg1,u32 forwardedArg2,u32 forwardedArg3)

{
  dl_prim_group_flush();
  dl_group_open_vertex_hash_reserve(forwardedArg1,forwardedArg2,forwardedArg3);
  return;
}

/* --- member 92: emit_dl_link_command_and_bump_vtx_gen --- */


void emit_dl_link_command_and_bump_vtx_gen(void) {
    u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
    Gfx *p = F5_PTR(Gfx, dl_cmd_cursor_b_pp.group_gfx);
    u32 masked = (span_bytes & 0x1F8) - 1;
    u32 w0;
    if (span_bytes != 0) {
        w0 = (masked & 0xFF) | 0x01117000U;
    } else {
        w0 = 0x01117000U;
    }
    p->words.dl_cmd_word = w0;
    p->words.dl_arg_word = ((u32)dl_cmd_cursor_b_pp.vtx_count << 24) | ((u32)dl_cmd_cursor_b_pp.vtx_base & 0xFFFFFFU);
    vtx_cache_gen_w++;
    if (vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
}
/* --- member 93: dl_vertex_raw8_append --- */


typedef struct Raw8 {
    u8 b[8];
} Raw8;


Gfx *dl_vertex_raw8_append(Gfx *dl, s16 *out_idx, Raw8 *src) {
    if (0x20 - dl_cmd_cursor_b_pp.vtx_count <= 0) {
        u32 span_bytes = dl_cmd_cursor_b_pp.vtx_count * 8;
        u32 masked = (span_bytes & 0x1F8) - 1;
        Gfx *p = F5_PTR(Gfx, dl_cmd_cursor_b_pp.group_gfx);
        u32 w0;
        if (span_bytes != 0) {
            w0 = (masked & 0xFF) | 0x01117000U;
        } else {
            w0 = 0x01117000U;
        }
        p->words.dl_cmd_word = w0;
        p->words.dl_arg_word = ((u32)dl_cmd_cursor_b_pp.vtx_count << 24) | ((u32)dl_cmd_cursor_b_pp.vtx_base & 0xFFFFFFU);
        vtx_cache_gen_w++;
        if (vtx_cache_gen_w == 0) {
            vtx_cache_gen_w = 1;
        }
        dl = dl_group_open_both_ctx(dl);
    }
    ((Raw8 *)F5_PTR(Gfx, dl_cmd_cursor_b_pp.vtx_base))[dl_cmd_cursor_b_pp.vtx_count] = *src;
    *out_idx = dl_cmd_cursor_b_pp.vtx_count++;
    return dl;
}
/* --- member 94: stamp_index_reset --- */

void stamp_index_reset(void)

{
  dl_segment_count = 0;
  stamp_index = 0;
  g_dl_renderer_table_cursor = 0;
  child_link_frame_count = 0;
  frame_seg_counter = 0;
  mem_zero_dcache(((s32)&(*(s32 *)g_dl_seg_buckets)),0x600);
  return;
}

/* --- member 95: dl_slot_reserve_and_stamp_offsets --- */


void *dl_slot_reserve_and_stamp_offsets(void *pDlCursor, u8 *pOffsetStamps, u8 slotCountWord, s32 *pOutBaseSlot, s32 *pOutOffsets, u16 *pSlotFlagWords, HobNode *pDispObj, void *pDlLimit) {
    u32 i;

    if ((s32)(dl_cmd_state_block.slot_count + slotCountWord) >= 0x41) {
        dl_matrix_cmd_pair_emit(pDispObj);
        pDlCursor = cblift_guarded_assign_site(pDlCursor, pDispObj, pDlLimit, dl_cmd_state_block.mode_byte);
    }
    {
        u32 base = dl_cmd_state_block.slot_count * 4;
        pOffsetStamps[1] = base;
        if (slotCountWord == 1) {
            pOffsetStamps[3] = base;
            pOffsetStamps[2] = base;
            pOffsetStamps[0] = base;
        } else {
            pOffsetStamps[2] = base + 4;
            pOffsetStamps[3] = base + 8;
            if (slotCountWord == 3) {
                pOffsetStamps[0] = base;
            } else {
                pOffsetStamps[0] = base + 0xC;
            }
        }
    }
    *pOutBaseSlot = dl_cmd_state_block.slot_count;
    if (!(pDispObj->flags & 0x100000)) {
        for (i = 0; i < slotCountWord; i++) {
            u32 idx = i + dl_cmd_state_block.slot_count;
            if (!(pDispObj->render_flags & 4)) {
                *pOutOffsets = ((s32)dl_cmd_state_block.cmd_buf_ptr) + idx * 4;
            } else {
                *pOutOffsets = ((s32)dl_cmd_state_block.cmd_buf_ptr) + idx;
            }
            pOutOffsets++;
            if (pSlotFlagWords[i] & 0x8000) {
                dl_cmd_state_block.stamp_pair_u.pair[idx >> 5] |= 1 << (idx & 0x1F);
            }
        }
    }
    dl_cmd_state_block.slot_count += slotCountWord;
    return pDlCursor;
}

/* --- member 96: pack_color_from_s8_triplet --- */
void pack_color_from_s8_triplet(s8 *dst, s8 *src, u8 a)
{
  s8 v;
  u8 uv0;
  v = src[0];
  uv0 = (u8) src[0];
  dst[0] = (v >= 0x40) ? (0x7F) : ((v < (-0x3F)) ? (-0x80) : (((unsigned short) uv0) * 2));
  {
    u8 uv1 = (u8) src[1];
    v = src[1];
    dst[1] = (v >= 0x40) ? (0x7F) : ((v < (-0x3F)) ? (-0x80) : (((unsigned short) uv1) * 2));
  }
  {
    u8 uv2 = (u8) src[2];
    v = src[2];
    dst[2] = (v >= 0x40) ? (0x7F) : ((v < (-0x3F)) ? (-0x80) : (((unsigned short) uv2) * 2));
  }
  dst[3] = a * 8;
}

/* --- member 97: pack_color_from_u16_triplet --- */

void pack_color_from_u16_triplet(s8 *dst, u16 *src, u8 a) {
    u16 x0 = src[0];
    if ((s16)x0 < 0x100) {
        dst[0] = ((s16)x0 < -0x100) ? -0x80 : (s8)((u32)(x0 << 16) >> 17);
    } else {
        dst[0] = 0x7F;
    }
    x0 = src[1];
    if ((s16)x0 < 0x100) {
        dst[1] = ((s16)x0 < -0x100) ? -0x80 : (s8)((u32)(x0 << 16) >> 17);
    } else {
        dst[1] = 0x7F;
    }
    x0 = src[2];
    if ((s16)x0 < 0x100) {
        dst[2] = ((s16)x0 < -0x100) ? -0x80 : (s8)((u32)(x0 << 16) >> 17);
    } else {
        dst[2] = 0x7F;
    }
    dst[3] = a * 8;
}

/* --- member 98: pack_color_from_f32_triplet --- */

static inline s8 clamp_s8(s32 v)
{
  if ((v >> 16) < 0x100)
  {
    if ((v >> 16) < -0x100)
      return -0x80;
    return (s8) ((u32) v >> 17);
  }
  return 0x7F;
}

void pack_color_from_f32_triplet(s8 *dst, f32 *src, u8 a)
{
  u16 tmp[32];

  tmp[0] = (s32) (src[0] * 256.0f);
  tmp[1] = (s32) (src[1] * 256.0f);
  tmp[2] = (s32) (src[2] * 256.0f);

  dst[0] = clamp_s8(((s16) tmp[0]) << 16);
  dst[1] = clamp_s8(((s16) tmp[1]) << 16);
  dst[2] = clamp_s8(((s16) tmp[2]) << 16);
  dst[3] = a * 8;
}

/* --- member 99: xform_rec_vec3_transform --- */


void xform_rec_vec3_transform(LightXformRec *xformRec, f32 *srcVec, f32 *dstVec) {
    u8 type = xformRec->type;
    switch (type) {
    case F5_LIGHT_DIRECTIONAL:
        {
        f32 *p1 = xformRec->dir;
        f32 *p2 = xformRec->xformed_vec;
        math_scalar_util_5(srcVec, p1, p2);
        vec3_normalize(p2);
        if (dstVec != NULL) {
            f32 *p3 = xformRec->xformed_alt;
            math_scalar_util_5(dstVec, p1, p3);
            vec3_normalize(p3);
        }
        break;
    }
    case F5_LIGHT_POINT:
    case F5_LIGHT_POINT_OMNI:
        {
        f32 *p1 = xformRec->pos;
        f32 a, b, c, d, s;
        math_scalar_util_4(srcVec, p1, xformRec->xformed_vec);
        d = xformRec->radius;
        a = srcVec[0];
        b = srcVec[3];
        c = srcVec[6];
        s = d * d * ((a * a) + (b * b) + (c * c));
        xformRec->radius_sq = s;
        if (s < 0.0001f) {
            xformRec->radius_sq = 0.0001f;
        }
        if (dstVec != NULL) {
            math_scalar_util_4(dstVec, p1, xformRec->xformed_alt);
        }
        break;
    }
    }
}

/* --- member 100: thng_record_builder_dispatch --- */

void thng_record_builder_dispatch(s32 builderCtxPtrWord, HobNode *thingRec, s32 tileEmitExtraArgWord)
{
  u32 thingFlagsWord;
  g_dl_prim_depth_word = 0x7FE0;
  thingFlagsWord = thingRec->flags;
  if (thingFlagsWord & 0x40000000)
  {
    bucket_record_emit(builderCtxPtrWord, thingRec);
    return;
  }
  if (thingFlagsWord & 0x200)
  {
    hob_model_dl_emit(builderCtxPtrWord, thingRec);
    return;
  }
  if (thingFlagsWord & 0x800)
  {
    actor_node_builder(F5_PTR(void, builderCtxPtrWord), thingRec);
    return;
  }
  tile_stream_emit(F5_PTR(void, builderCtxPtrWord), thingRec, 1U, F5_PTR(void, tileEmitExtraArgWord));
}

/* --- member 101: reset_stamp_table_heads_and_cursors --- */



void reset_stamp_table_heads_and_cursors(void) {
    u32 i;
    g_dl_stamp_gen_tag = 1;
    for (i = 0; i < coldtbl_ptr.stamp_count; i++) {
        F5_PTR(u8, stamp_table_heads_ptr[1])[i] = 0;
    }
    for (i = 0; i < coldtbl_ptr.stamp_count; i++) {
        F5_PTR(u8, stamp_table_heads[1])[i] = 0;
    }
    stamp_tag_cursor_b = 0;
    stamp_tag_cursor_a = 0;
}
