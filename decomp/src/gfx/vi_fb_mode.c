/* MATCHING TIER-1 GROUP TU (24 fns): fb_mode_apply_tweak_words + vi_mode_record_setup + frame_record_table_scan + vi_slot_claim_dispatch + vi_framebuffer_best_slot_install_loop + ai_done_rsp_task_launch_loop + vring_slot_broadcast_and_vi_latch_arm + attract_state_word_set_a + attract_state_word_set_b + fb_display_mode_reinit_cycle + dc0_lock_round + vi_ready_slot_fetch + coldtbl_wh_frame_size_bytes + vi_mutex_acquire + sync_release_pair_post_b + vi_slot_claim_wait_value + present_head_barrier + mix_tweak_word_pair_zero + fb_reinit_then_dc0_lock_sequence + post_vi_ring_type2_msg + vi_free_slot_wait_value + vi_mutex_static_init + msg_delivery_launch_poll_cycle + rs3d_overlay_park_dispatch_daemon
   union 0x4001fb60..0x40021a38 (7896 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"
#include "f5_main_ext_types.h"
#include "types.h"
#ifdef PC_PORT
/* N64 shares unified RDRAM between CPU and VI; PC renders on GPU via RT64 and needs pc_gfx readback. */
#include "pc_gfx.h"
#endif

/* --- member 0 (head): fb_mode_apply_tweak_words --- */


typedef struct FbModeBlock {
    u32 words[0x14];
} FbModeBlock;

extern volatile u32 mix_tweak_word_b_w;
extern volatile u32 mix_tweak_word_a_w;
extern ColdTblState coldtbl_ptr;
#ifdef PC_PORT
/* N64 links 2 static VI mode slots in BSS; PC expands to 4 for widescreen/high-res VI modes. */
extern FbModeBlock g_vi_configured_modes[4];
#else
extern FbModeBlock g_vi_configured_modes[2];
#endif
extern FbModeBlock fb_mode_block;
extern FbModeBlock fb_mode_block_first;

extern void osViSetMode();
extern void osViSetSpecialFeatures();

extern u8 get_disk_complete_flag(void);
extern void coldtbl_f64_slots_zero_all(void);
extern void frame_record_table_scan(u8 val);
extern void vi_framebuffer_best_slot_install_loop();
extern void ai_done_rsp_task_launch_loop();
extern void dc0_lock_round();
extern u32 vi_slot_claim_wait_value(u8 nonblock);
extern void present_head_barrier();
extern void vi_mutex_static_init();
extern void rs3d_overlay_park_dispatch_daemon();
extern void mem_zero_dcache(void *, s32);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osStartThread(void *);
extern void os_writeback_dcache(void *, s32);
extern u8 vi_mode_record_table[4];
extern u8 vi_mode_record_table_first[4];
extern u8 vi_mode_record_table_second[4];
extern u8 vi_mode_record_table_third[4];
extern u8 vi_mode_record_table_fourth[4];
extern u8 vi_mode_record_table_fifth[4];
extern s32 vi_mode_record_thread_stack;
extern s32 vi_fb_slot_thread;
extern s32 vi_mode_record_thread;
extern s32 g_dl_seg_buckets;
extern s32 ai_done_rsp_thread;
extern FrameRecTbl vi_frame_record_table;
extern void vi_mutex_acquire();
extern void sync_release_pair_post_b();
extern void osViSwapBuffer();
extern EngineMsgPacket g_vi_gfx_task_msg;
typedef struct ViLatchCfg {
    u32 type;
    u32 flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 pad_1c[5];
    u32 data_ptr;
} ViLatchCfg;
extern ViLatchCfg vi_latch_cfg_entries;
typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;
typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;
typedef struct {
    u32 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;
typedef struct {
    u32 origin;
    u32 yScale;
    u16 vStartHi;
    u16 vStartLo;
    u32 vBurst;
    u32 vIntr;
} ViFieldRegs;
typedef struct {
    u32 type;
    u32 comRegs[9];
    ViFieldRegs fldRegs[2];
} ViMode;
extern OSViMode vi_display_mode_tables[];
extern ViMode vi_mode_block;
extern s32 ai_done_response_ring;
extern void heap_tertiary_region_ptr_zero(void);
extern void frame_time_delta_latch(void);
extern void vring_slot_broadcast_and_vi_latch_arm();
extern s32 osSendMesg();
extern void osCreateMesgQueue();
extern void osViSetEvent(void *arg0, s32 arg1, u32 arg2);
extern s32 osRecvMesg();
extern u32 osViGetCurrentField(void);
extern u64 osGetTime(void);
extern volatile u8 g_vi_retrace_wait_pending;
extern s32 l7_service_gate;
extern volatile u8 g_vi_reset_halt_flag;
extern s32 vi_framebuffer_best_slot_msgq_buf;
extern volatile s32 l7_audio_cmd_worker_port;
extern s32 l7_audio_cmd_worker_buf;
extern s32 audio_cmd_ring_lock;
extern volatile u8 g_vi_current_field;
extern volatile s32 g_vi_retrace_timestamp;
extern u8 ai_done_rsp_msgq_first;
extern s32 ai_done_rsp_msgq_buf_second[];
extern u8 present_barrier_and_frame_record_drain_msgq[];
extern s32 ai_done_rsp_msgq_buf_first[];
extern u8 ai_done_rsp_msgq[];
extern s32 ai_done_rsp_msgq_buf[];
extern s32 ai_done_rsp_last_msg_payload;
extern u8 ai_done_rsp_flag;
extern s32 ai_done_rsp_pending_task_ptr;
extern u32 g_rsp_active_gfx_task_ptr;
extern void osSetEventMesg();
extern void osSpTaskYield(void);
extern void osSpTaskLoad(void *);
extern void osSpTaskStartGo();
extern void msg_delivery_launch_poll_cycle();
extern s32 osSpTaskYielded(void *);
extern u16 g_dl_fb_patch_cmd_count;
extern u32 g_dl_fb_patch_cmd_ptrs[];
extern u16 g_dl_segment_stack_count;
extern u32 dl_segment_addr_stack[];
extern u32 dl_cursor_snapshot_w;
extern u8 gspF5Indi_Naboo_ucode_start[];
extern u8 gspF5Indi_Naboo_ucode_data[];
extern void osInvalDCache(void);
extern EngineMsgPacket vi_ring_type2_msg_msgq;
extern s32 audio_cmd_ring_lock_buf;
extern s32 __osSpDeviceBusy(void);
extern s32 __osSpRawStartDma(s32, s32, s32, s32);
extern s32 rs3d_park_event_msgq;
extern s32 rs3d_overlay_park_msgq_buf;
extern s32 present_barrier_msgq;
extern s32 present_barrier_msgq_buf;
extern u32 scene_bundle_arm_p;

void fb_mode_apply_tweak_words(void) {
    if (mix_tweak_word_b_w & 1) {
        coldtbl_ptr.fb_slot_sel = 0;
    }
    if (mix_tweak_word_b_w & 8) {
        coldtbl_ptr.mode_code_u8 = 0;
    }
    if (mix_tweak_word_a_w & 1) {
        coldtbl_ptr.fb_slot_sel = 1;
    }
    if (mix_tweak_word_a_w & 8) {
        coldtbl_ptr.mode_code_u8 = 1;
    }
    if ((mix_tweak_word_b_w | mix_tweak_word_a_w) & 9) {
        FbModeBlock *blk;
        if (coldtbl_ptr.mode_code_u8 == 0 || coldtbl_ptr.dup_fb_flag != 0) {
            blk = (coldtbl_ptr.fb_slot_sel != 0) ? &g_vi_configured_modes[0] : &g_vi_configured_modes[1];
        } else {
            blk = (coldtbl_ptr.fb_slot_sel != 0) ? &fb_mode_block : &fb_mode_block_first;
        }
        osViSetMode(blk);
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & 2)) {
            osViSetSpecialFeatures((coldtbl_ptr.status_mask_sel_d != 0) ? 1 : 2);
        }
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & 4)) {
            osViSetSpecialFeatures((coldtbl_ptr.status_mask_sel_b != 0) ? 0x40 : 0x80);
        }
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & 0x10)) {
            osViSetSpecialFeatures((coldtbl_ptr.status_mask_sel_c != 0) ? 0x10 : 0x20);
        }
    }
    if (mix_tweak_word_b_w & 2) {
        osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
        coldtbl_ptr.status_mask_sel_d = 0;
    }
    if (mix_tweak_word_b_w & 4) {
        osViSetSpecialFeatures(OS_VI_DITHER_FILTER_OFF);
        coldtbl_ptr.status_mask_sel_b = 0;
    }
    if (mix_tweak_word_b_w & 0x10) {
        osViSetSpecialFeatures(OS_VI_DIVOT_OFF);
        coldtbl_ptr.status_mask_sel_c = 0;
    }
    if (mix_tweak_word_a_w & 2) {
        osViSetSpecialFeatures(OS_VI_GAMMA_ON);
        coldtbl_ptr.status_mask_sel_d = 1;
    }
    if (mix_tweak_word_a_w & 4) {
        osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
        coldtbl_ptr.status_mask_sel_b = 1;
    }
    if (mix_tweak_word_a_w & 0x10) {
        osViSetSpecialFeatures(OS_VI_DIVOT_ON);
        coldtbl_ptr.status_mask_sel_c = 1;
    }
    mix_tweak_word_b_w = mix_tweak_word_a_w = 0;
}
/* --- member 1: vi_mode_record_setup --- */

void vi_mode_record_setup(
    s16 width, s16 height, u16 vTop, u16 vBot,
    u8 fbSlotSelFlag, u8 statusMaskSelB, u8 statusMaskSelC, u8 statusMaskSelD,
    u8 interlaceFlag, u8 dupFbFlag, u8 fieldSelFlag, F5_PTR_CELL(void) *fbPtrs,
    u8 fieldOffsetWord, u8 skipThreadSpawnFlag
) {
    OSViMode modes[4];
    void *fb0;
    s32 fbSize;
    s32 palOff;
    u16 bot;
    f32 scale;
    f32 invScale;
    u16 i;
    u16 *vs;

    vi_frame_record_table.states[2] = 0;
    vi_frame_record_table.states[1] = 0;
    vi_frame_record_table.states[0] = 0;
    {
        u32 *fbAddrs = (u32 *)fbPtrs;
        vi_frame_record_table.addrs[0] = fbAddrs[0];
        if (dupFbFlag != 0) {
            vi_frame_record_table.addrs[1] = fbAddrs[0];
        } else {
            vi_frame_record_table.addrs[1] = fbAddrs[1];
        }
    }
    {
        void *fb2 = F5_PTR_IDX_LOAD(fbPtrs, 2, void);
        vi_frame_record_table.addrs[2] = (u32)fb2;
        if (fb2 != 0) {
        vi_frame_record_table.count = 3;
    } else {
        vi_frame_record_table.count = 2;
        }
    }
    vi_frame_record_table.def_val = (fieldOffsetWord + fbSlotSelFlag) - fbSlotSelFlag;
    vi_frame_record_table.limit = 0;
    vi_mutex_static_init();

    if (skipThreadSpawnFlag == 0) {
        coldtbl_f64_slots_zero_all();
        osCreateThread(&vi_fb_slot_thread, 0, vi_framebuffer_best_slot_install_loop, 0, &vi_mode_record_thread_stack, 0x75);
        osStartThread(&vi_fb_slot_thread);
        osCreateThread(&ai_done_rsp_thread, 0, ai_done_rsp_task_launch_loop, 0, &g_dl_seg_buckets, 0x7A);
        osStartThread(&ai_done_rsp_thread);
        osCreateThread(&vi_mode_record_thread, 0, rs3d_overlay_park_dispatch_daemon, 0, (u8 *)((OSViMode *)g_vi_configured_modes) - 0x5B10, 0x7A);
        osStartThread(&vi_mode_record_thread);
    }

    fb0 = vi_slot_claim_wait_value(0);
    fbSize = width * height * 2;
    mem_zero_dcache(fb0, fbSize);
    os_writeback_dcache(fb0, fbSize);
#ifdef PC_PORT
    /* N64 VI blanks/clips cleanly at hardware scanout; on PC RT64 host scanout can expose
     * stale pixels in secondary FB slots on mode switch (e.g. x=399 under 400x448 scissor). */
    {
        u32 si;
        for (si = 0; si < vi_frame_record_table.count; si++) {
            void *fbi = F5_PTR(void, vi_frame_record_table.addrs[si]);
            if (fbi != 0 && fbi != fb0) {
                mem_zero_dcache(fbi, fbSize);
                os_writeback_dcache(fbi, fbSize);
            }
        }
    }
#endif
    present_head_barrier();
    frame_record_table_scan(0xFF);

    if (get_disk_complete_flag() == 1) {
        scale = 0.84f;
        invScale = 1.1904762f;
        palOff = 0x17;
        bot = (vBot != 0) ? (vBot + 2) : vBot;
    } else {
        palOff = 0;
        scale = 1.0f;
        invScale = 1.0f;
        bot = vBot;
    }

    if (interlaceFlag != 0) {
        modes[1] = vi_display_mode_tables[vi_mode_record_table_fifth[get_disk_complete_flag()]];
        modes[0] = vi_display_mode_tables[vi_mode_record_table_fourth[get_disk_complete_flag()]];
        modes[3] = vi_display_mode_tables[vi_mode_record_table_third[get_disk_complete_flag()]];
        modes[2] = vi_display_mode_tables[vi_mode_record_table_second[get_disk_complete_flag()]];

        for (i = 0; i < 4; i++) {
            vs = (u16 *)&modes[i].fldRegs[0].vStart;
            F5_U32_HI16(vs) += (u32)((f32)vTop * invScale);
            F5_U32_LO16(vs) -= (u32)((f32)bot * invScale);
            F5_U32_HI16(vs) -= palOff * 2;
            F5_U32_LO16(vs) += palOff * 2;
            vs = (u16 *)&modes[i].fldRegs[1].vStart;
            F5_U32_HI16(vs) += (u32)((f32)vTop * invScale);
            F5_U32_LO16(vs) -= (u32)((f32)bot * invScale);
            modes[i].fldRegs[0].origin = width * 2;
            modes[i].fldRegs[1].origin = width * 4;
            modes[i].comRegs.xScale = (width << 10) / 640;
            F5_U32_HI16(vs) -= palOff * 2;
            F5_U32_LO16(vs) += palOff * 2;
            modes[i].fldRegs[0].yScale &= 0xFFFF0000;
            modes[i].fldRegs[1].yScale &= 0xFFFF0000;

            if (dupFbFlag != 0) {
                modes[i].comRegs.width = width * 2;
                modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((u32)(vTop + vBot) >> 1))));
                modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((u32)(vTop + vBot) >> 1))));
            } else {
                modes[i].comRegs.width = width;
                modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((u32)(vTop + vBot) >> 1))));
                modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((u32)(vTop + vBot) >> 1))));
            }
        }
    } else {
        modes[1] = vi_display_mode_tables[vi_mode_record_table_first[get_disk_complete_flag()]];
        modes[3] = modes[1];
        modes[0] = vi_display_mode_tables[vi_mode_record_table[get_disk_complete_flag()]];
        modes[2] = modes[0];

        for (i = 0; i < 4; i++) {
            vs = (u16 *)&modes[i].fldRegs[0].vStart;
            F5_U32_HI16(vs) += (u16)(u32)((f32)vTop * invScale) * 2;
            F5_U32_LO16(vs) -= (u16)(u32)((f32)bot * invScale) * 2;
            F5_U32_HI16(vs) -= palOff * 2;
            F5_U32_LO16(vs) += palOff * 2;
            vs = (u16 *)&modes[i].fldRegs[1].vStart;
            F5_U32_HI16(vs) += (u16)(u32)((f32)vTop * invScale) * 2;
            F5_U32_LO16(vs) -= (u16)(u32)((f32)bot * invScale) * 2;
            F5_U32_HI16(vs) -= palOff * 2;
            F5_U32_LO16(vs) += palOff * 2;

            modes[i].fldRegs[1].origin = modes[i].fldRegs[0].origin = (vTop != 0) ? (width * 2) : 0;
            modes[i].comRegs.width = width;
            modes[i].comRegs.xScale = (width << 10) / 640;
            modes[i].fldRegs[1].yScale = modes[i].fldRegs[0].yScale = (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - (vTop + vBot))));
        }
        if (width > 320) {
            modes[0].comRegs.ctrl &= ~0x100;
            modes[2].comRegs.ctrl &= ~0x100;
        }
    }

    dc0_lock_round();
    for (i = 0; i < 4; i++) {
        ((OSViMode *)g_vi_configured_modes)[i] = modes[i];
    }

    {
        OSViMode *sel;
        if ((fieldSelFlag == 0) || (dupFbFlag != 0)) {
            sel = (fbSlotSelFlag != 0) ? &((OSViMode *)g_vi_configured_modes)[0] : &((OSViMode *)g_vi_configured_modes)[1];
        } else {
            sel = (fbSlotSelFlag != 0) ? &((OSViMode *)g_vi_configured_modes)[2] : &((OSViMode *)g_vi_configured_modes)[3];
        }
        osViSetMode(sel);
    }
    osViSetSpecialFeatures(statusMaskSelB != 0 ? 0x40 : 0x80);
    osViSetSpecialFeatures(statusMaskSelC != 0 ? 0x10 : 0x20);
    osViSetSpecialFeatures(statusMaskSelD != 0 ? 0x01 : 0x02);
}

/* --- member 2: frame_record_table_scan --- */


void frame_record_table_scan(u8 val) {
    s32 i;
    vi_mutex_acquire();
    for (i = 0; i < vi_frame_record_table.count; i++) {
        if (vi_frame_record_table.states[i] == 2) {
            s32 j;
            vi_frame_record_table.flags[i] = (val == 0xFF) ? vi_frame_record_table.def_val : val;
            for (j = 0; j < vi_frame_record_table.count; j++) {
                if (vi_frame_record_table.states[j] == 5) {
                    if (vi_frame_record_table.limit < vi_frame_record_table.flags[j] - 1) {
                        vi_frame_record_table.states[i] = 3;
                        vi_frame_record_table.counters[i] = 0;
                        goto done;
                    }
                    break;
                }
            }
            osViSwapBuffer(vi_frame_record_table.addrs[i]);
            vi_frame_record_table.states[i] = 4;
            break;
        }
    }
done:
    sync_release_pair_post_b();
}

/* --- member 3: vi_slot_claim_dispatch --- */


void vi_slot_claim_dispatch(void) {
    if (coldtbl_ptr.sealed_frame_pending != 0) {
        s32 slot;
        s32 i = 0;
        if (vi_frame_record_table.count != 0) {
            do {
                if (vi_frame_record_table.states[i] == 0) {
                    vi_frame_record_table.states[i] = 1;
                    heap_tertiary_region_ptr_zero();
                    slot = vi_frame_record_table.addrs[i];
                    goto found;
                }
                i++;
            } while (i < vi_frame_record_table.count);
        }
        slot = 0;
    found:
        if (slot != 0) {
            coldtbl_ptr.sealed_frame_pending = 0;
            frame_time_delta_latch();
            vring_slot_broadcast_and_vi_latch_arm(slot);
            g_vi_gfx_task_msg.kind = 1;
            g_vi_gfx_task_msg.msg_ptr_u.ptr = (u32)&vi_latch_cfg_entries;
            osSendMesg(&ai_done_response_ring, &g_vi_gfx_task_msg, 0);
        }
    }
}

/* --- member 4: vi_framebuffer_best_slot_install_loop --- */


void vi_framebuffer_best_slot_install_loop(void) {
    s32 i;
    s32 j;
    s32 best;

    osCreateMesgQueue(&l7_service_gate, &vi_framebuffer_best_slot_msgq_buf, 1);
    osViSetEvent(&l7_service_gate, 0, 1);
    osCreateMesgQueue(&l7_audio_cmd_worker_port, &l7_audio_cmd_worker_buf, 1);

    for (;;) {
        osRecvMesg(&l7_service_gate, 0, 1);
        if (g_vi_reset_halt_flag != 0) {
            continue;
        }

        {
            u32 field = osViGetCurrentField();
            s32 t;
            g_vi_current_field = field;
            t = (s32)osGetTime();
            g_vi_retrace_timestamp = t;
        }
        if (mix_tweak_word_b_w != 0 || mix_tweak_word_a_w != 0) {
            fb_mode_apply_tweak_words();
        }
        osRecvMesg(&audio_cmd_ring_lock, 0, 1);

        vi_frame_record_table.limit++;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == 4) {
                for (j = 0; j < vi_frame_record_table.count; j++) {
                    if (vi_frame_record_table.states[j] == 5) {
                        vi_frame_record_table.states[j] = 0;
                        break;
                    }
                }
                vi_frame_record_table.states[i] = 5;
                vi_frame_record_table.limit = 0;
            }
        }

        best = -1;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == 3) {
                vi_frame_record_table.counters[i]++;
                if (best == -1) {
                    best = i;
                } else if (vi_frame_record_table.counters[best] < vi_frame_record_table.counters[i]) {
                    best = i;
                }
            }
        }

        if (best != -1) {
            for (j = 0; j < vi_frame_record_table.count; j++) {
                if (vi_frame_record_table.states[j] == 5) {
                    if (vi_frame_record_table.limit < vi_frame_record_table.flags[j] - 1) {
                        goto skip_swap;
                    }
                    break;
                }
            }
            vi_frame_record_table.states[best] = 4;
            osViSwapBuffer(vi_frame_record_table.addrs[best]);
        }
skip_swap:
        vi_slot_claim_dispatch();
        osSendMesg(&audio_cmd_ring_lock, 0, 0);
        if (g_vi_retrace_wait_pending != 0) {
            osSendMesg(&l7_audio_cmd_worker_port, 0, 1);
        }
        for (i = 0; i < 2; i++) {
            if (coldtbl_ptr.u64_view.cbs[i] != 0) {
                ((F5ColdCallback)(u32)coldtbl_ptr.u64_view.cbs[i])();
            }
        }
    }
}

/* --- member 5: ai_done_rsp_task_launch_loop --- */


void ai_done_rsp_task_launch_loop(void) {
    EngineMsgPacket *msg;

    ai_done_rsp_msgq_first = 0x81;
    osCreateMesgQueue(((u8 *)(&ai_done_response_ring)), (s32)ai_done_rsp_msgq_buf_second, 8);
    osSetEventMesg(OS_EVENT_SP, ((u8 *)(&ai_done_response_ring)), (s32)&ai_done_rsp_msgq_first);
    osCreateMesgQueue(present_barrier_and_frame_record_drain_msgq, (s32)ai_done_rsp_msgq_buf_first, 1);
    osCreateMesgQueue(ai_done_rsp_msgq, (s32)ai_done_rsp_msgq_buf, 1);
    ai_done_rsp_last_msg_payload = 0;
    ai_done_rsp_flag = 0;
    ai_done_rsp_pending_task_ptr = 0;
    coldtbl_ptr.rsp_task2_pending = 0;

    while (1) {
        osRecvMesg(((u8 *)(&ai_done_response_ring)), &msg, 1);
        if (g_vi_reset_halt_flag != 0) {
            continue;
        }
        switch (msg->kind) {
        case RSP_SCHED_MSG_GFX_TASK:
            if (coldtbl_ptr.rsp_task_active == 0 && coldtbl_ptr.rsp_task2_pending == 0) {
                g_rsp_active_gfx_task_ptr = msg->msg_ptr_u.ptr_s;
                ai_done_rsp_flag = 1;
                coldtbl_ptr.rsp_task_active = 1;
                msg_delivery_launch_poll_cycle();
            } else {
                ai_done_rsp_last_msg_payload = msg->msg_ptr_u.ptr_s;
            }
            break;
        case RSP_SCHED_MSG_AUDIO_TASK:
            if (coldtbl_ptr.rsp_task2_pending == 0) {
                coldtbl_ptr.rsp_task2_pending = 1;
                if (coldtbl_ptr.rsp_task_active != 0) {
                    osSpTaskYield();
                    ai_done_rsp_pending_task_ptr = msg->msg_ptr_u.ptr_s;
                } else {
                    coldtbl_ptr.rsp_task_state = 2;
                    coldtbl_ptr.rsp_task_active = 1;
                    osSpTaskLoad(F5_PTR(void, msg->msg_ptr_u.ptr_s));
                    osSpTaskStartGo(msg->msg_ptr_u.ptr_s);
                }
            }
            break;
        case RSP_SCHED_MSG_SP_DONE:
            if (ai_done_rsp_pending_task_ptr != 0) {
                u32 res;
                do {
                    res = osSpTaskYielded(&vi_latch_cfg_entries);
                } while (res >= 2U);
                osSpTaskLoad((void *)((u32)ai_done_rsp_pending_task_ptr));
                osSpTaskStartGo(ai_done_rsp_pending_task_ptr);
                ai_done_rsp_pending_task_ptr = 0;
                if (res == 0) {
                    coldtbl_ptr.rsp_task_state = 0;
                } else {
                    coldtbl_ptr.rsp_task_state = 1;
                }
            } else {
                if (coldtbl_ptr.rsp_task_state == 1) {
                    coldtbl_ptr.rsp_task2_pending = 0;
                    osSendMesg(ai_done_rsp_msgq, 0, 1);
                    msg_delivery_launch_poll_cycle();
                    coldtbl_ptr.rsp_task_state = 0;
                    continue;
                }
                if (coldtbl_ptr.rsp_task_state == 0) {
                    if (ai_done_rsp_flag != 0) {
                        ai_done_rsp_flag = 0;
                        osSendMesg(present_barrier_and_frame_record_drain_msgq, 0, 0);
                    }
                    if (coldtbl_ptr.rsp_task2_pending != 0) {
                        coldtbl_ptr.rsp_task2_pending = 0;
                        osSendMesg(ai_done_rsp_msgq, 0, 0);
                    }
                } else {
                    coldtbl_ptr.rsp_task2_pending = 0;
                    osSendMesg(ai_done_rsp_msgq, 0, 0);
                    coldtbl_ptr.rsp_task_state = 0;
                }
                if (ai_done_rsp_last_msg_payload != 0) {
                    g_rsp_active_gfx_task_ptr = ai_done_rsp_last_msg_payload;
                    ai_done_rsp_last_msg_payload = 0;
                    msg_delivery_launch_poll_cycle();
                    ai_done_rsp_flag = 1;
                } else {
                    coldtbl_ptr.rsp_task_active = 0;
                }
            }
            break;
        }
    }
}

/* --- member 6: vring_slot_broadcast_and_vi_latch_arm --- */


typedef struct SlotRec {
    u32 dl_word0;
    u32 dl_word1;
} SlotRec;


void vring_slot_broadcast_and_vi_latch_arm(u32 val) {
    u32 i;
    u32 bits;
    for (i = 0; i < g_dl_fb_patch_cmd_count; i++) {
        ((SlotRec *)g_dl_fb_patch_cmd_ptrs[i])->dl_word1 = val;
    }
    bits = 0x02000000U | ((g_vi_current_field != 0) ? 0x03000000U : 0);
    for (i = 0; i < g_dl_segment_stack_count; i++) {
        ((SlotRec *)dl_segment_addr_stack[i])->dl_word1 &= ~0x03000000U;
        ((SlotRec *)dl_segment_addr_stack[i])->dl_word1 |= bits;
    }
    osInvalDCache();
    vi_latch_cfg_entries.ucode_boot = (u32)gspF5Indi_Naboo_ucode_start;
    vi_latch_cfg_entries.ucode = (u32)gspF5Indi_Naboo_ucode_start;
    vi_latch_cfg_entries.ucode_boot_size = 0x1000;
    vi_latch_cfg_entries.ucode_data = (u32)gspF5Indi_Naboo_ucode_data;
    coldtbl_ptr.rsp_done_msg_pending = 1;
    coldtbl_ptr.park_msg_pending = 1;
    vi_latch_cfg_entries.data_ptr = dl_cursor_snapshot_w - 8;
}

/* --- member 7: attract_state_word_set_a --- */

void attract_state_word_set_a(s32 stored_word)
{
  mix_tweak_word_a_w = stored_word;
}

/* --- member 8: attract_state_word_set_b --- */

void attract_state_word_set_b(s32 stored_word)
{
  mix_tweak_word_b_w = stored_word;
}

/* --- member 9: fb_display_mode_reinit_cycle --- */

void fb_display_mode_reinit_cycle(void) {
    ViMode *dst = &vi_mode_block;
    u8 *base = (u8 *)((ViMode *)g_vi_configured_modes);
    s32 offset;
    u16 *p;

    if (coldtbl_ptr.mode_code_u8 == 0 || coldtbl_ptr.dup_fb_flag != 0) {
        offset = -(coldtbl_ptr.fb_slot_sel == 0) & 0x50;
    } else {
        offset = (coldtbl_ptr.fb_slot_sel == 0) ? 0xF0 : 0xA0;
    }
    *dst = *(ViMode *)(base + offset);
    p = &vi_mode_block.fldRegs[0].vStartHi;
    F5_U32_LO16(p) = F5_U32_HI16(p);
    p += 10;
    F5_U32_LO16(p) = F5_U32_HI16(p);
    osViSetMode((u8 *)p - 0x44);
}
/* --- member 10: dc0_lock_round --- */

void dc0_lock_round(void) {
    g_vi_retrace_wait_pending = 1;
    osRecvMesg(&l7_audio_cmd_worker_port, 0, 1);
    g_vi_retrace_wait_pending = 0;
}

/* --- member 11: vi_ready_slot_fetch --- */


s32 vi_ready_slot_fetch(s32 *out_slot, u16 *out_w, u16 *out_h) {
    s32 i;
    for (i = 0; i < vi_frame_record_table.count; i++) {
        if (vi_frame_record_table.states[i] == 5) {
            *out_slot = vi_frame_record_table.addrs[i];
            *out_w = coldtbl_ptr.w;
            *out_h = coldtbl_ptr.h;
#ifdef PC_PORT
            /* On N64 unified RDRAM already holds the rendered framebuffer for CPU pause/sepia
             * snapshots; on PC the rendered frame lives in GPU VRAM so read it back via RT64. */
            pc_gfx_readback_fb_to_rdram((u32)vi_frame_record_table.addrs[i],
                                        (u32)vi_frame_record_table.addrs[1 - i],
                                        coldtbl_ptr.w, coldtbl_ptr.h);
#endif
            return vi_frame_record_table.addrs[1 - i];
        }
    }
    return 0;
}

/* --- member 12: coldtbl_wh_frame_size_bytes --- */


s32 coldtbl_wh_frame_size_bytes(void) {
    return (*(s16 *)(((s16 *)(&coldtbl_ptr)))) * (((ColdTblState *)&coldtbl_ptr)->h) * 2;
}

/* --- member 13: vi_mutex_acquire --- */

void vi_mutex_acquire(void) {
    osRecvMesg(&audio_cmd_ring_lock, 0, 1);
}

/* --- member 14: sync_release_pair_post_b --- */

void sync_release_pair_post_b(void) {
    osSendMesg(&audio_cmd_ring_lock, 0, 0);
}

/* --- member 15: vi_slot_claim_wait_value --- */


u32 vi_slot_claim_wait_value(u8 nonblock) {
    for (;;) {
        s32 i;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == 0) {
                vi_frame_record_table.states[i] = 1;
                heap_tertiary_region_ptr_zero();
                return vi_frame_record_table.addrs[i];
            }
        }
        if (nonblock == 1) {
            break;
        }
        dc0_lock_round();
    }
    return 0;
}

/* --- member 16: present_head_barrier --- */


void present_head_barrier(void) {
    s32 i;
    for (i = 0; i < vi_frame_record_table.count; i++) {
        if (vi_frame_record_table.states[i] == 1) {
            vi_frame_record_table.states[i] = 2;
            break;
        }
    }
}

/* --- member 17: mix_tweak_word_pair_zero --- */

void mix_tweak_word_pair_zero(void) {
    mix_tweak_word_b_w = 0;
    mix_tweak_word_a_w = mix_tweak_word_b_w;
}

/* --- member 18: fb_reinit_then_dc0_lock_sequence --- */

void fb_reinit_then_dc0_lock_sequence(void)

{
  fb_display_mode_reinit_cycle();
  dc0_lock_round();
  return;
}

/* --- member 19: post_vi_ring_type2_msg --- */

void post_vi_ring_type2_msg(s32 msgPayload) {
    vi_ring_type2_msg_msgq.kind = 2;
    vi_ring_type2_msg_msgq.msg_ptr_u.ptr_s = msgPayload;
    osSendMesg(&ai_done_response_ring, &vi_ring_type2_msg_msgq, 1);
}

/* --- member 20: vi_free_slot_wait_value --- */


s32 vi_free_slot_wait_value(void) {
    while (1) {
        s32 slotIdx;
        for (slotIdx = 0; slotIdx < vi_frame_record_table.count; slotIdx++) {
            if (vi_frame_record_table.states[slotIdx] == 0) {
                return vi_frame_record_table.addrs[slotIdx];
            }
        }
        dc0_lock_round();
    }
}

/* --- member 21: vi_mutex_static_init --- */

void vi_mutex_static_init(void) {
    osCreateMesgQueue(&audio_cmd_ring_lock, &audio_cmd_ring_lock_buf, 1);
    osSendMesg(&audio_cmd_ring_lock, 0, 0);
}

/* --- member 22: msg_delivery_launch_poll_cycle --- */


void msg_delivery_launch_poll_cycle(void) {
    osSpTaskLoad((TaskDesc *)g_rsp_active_gfx_task_ptr);
    while (__osSpDeviceBusy() != 0) {
    }
    while (__osSpRawStartDma(1, SP_DMEM_START, ((TaskDesc *)g_rsp_active_gfx_task_ptr)->dma_dram_addr_u32, ((TaskDesc *)g_rsp_active_gfx_task_ptr)->dma_xfer_len_u32) == -1) {
    }
    osSpTaskStartGo((TaskDesc *)g_rsp_active_gfx_task_ptr);
}
/* --- member 23: rs3d_overlay_park_dispatch_daemon --- */


void rs3d_overlay_park_dispatch_daemon(void) {
    osCreateMesgQueue(&rs3d_park_event_msgq, &rs3d_overlay_park_msgq_buf, 1);
    osSetEventMesg(OS_EVENT_DP, &rs3d_park_event_msgq, 0);
    osCreateMesgQueue(&present_barrier_msgq, &present_barrier_msgq_buf, 1);
    while (1) {
        osRecvMesg(&rs3d_park_event_msgq, 0, 1);
        if (coldtbl_ptr.park_msg_pending != 0) {
            osSendMesg(&present_barrier_msgq, 0, 0);
        }
        coldtbl_ptr.park_msg_flag = 0;
        if (scene_bundle_arm_p != 0) {
            F5_CALL_VOID_FN(scene_bundle_arm_p);
        }
    }
}
