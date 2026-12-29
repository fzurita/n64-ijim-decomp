/* MATCHING TIER-1 GROUP TU (14 fns): mode_starter_boot_thread_entry + level_load_core_dispatch + fb_mode_cursor_reserve + vi_retrace_boot_gate_release_thread_entry + boot_devinit_latches_and_vi_period_seed + aux_completion_gate_acquire_once + boot_threads_spawn_then_yield_loop + mode_starter_task_entry_sndinit_dispatch + level_load_buffers_zero_init + tlb_pager_page_table_init + boot_config_zero_and_aux_pump_spawn + sndInit + snd_init_ai_freq_variant + snd_exit_if_active
   union 0x400360c0..0x400371a4 (4324 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"

/* --- member 0 (head): mode_starter_boot_thread_entry --- */


extern ModeCfg *display_mode_latch_ff_screen_cfg_ptr_getter(s32 arg0);
extern s32 exception_vector_install_entry(void);
extern void level_load_buffers_zero_init();
extern void osMapTLB(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 __osPiRawStartDma(s32 arg0, u32 arg1, void *arg2, u32 arg3);
extern u32 osPiGetStatus(void);
extern s32 fb_mode_cursor_reserve(u32 *pOutAvailPair, u32 *pOutAvail, s16 fbWidth, s16 fbHeight, u8 extraFbFlag);
extern void heap_region_init_reserve_desc_blocks(s32 arg0, void *arg1, void *arg2, s32 arg3);
extern void engine_task_roster_and_id_counter_zero(void);
extern void spawn_boot_asset_tasks(void);
extern void tv_boot_flag_latch_apply(void);
extern void vi_mode_apply_with_coldtbl(s16 a0, s16 a1, u16 a2, u16 a3, void *a4, s32 a5, s32 a6, s32 a7, void *a8, s32 a9, s32 a10, s32 a11, s32 a12, u32 a13, u8 a14, u16 a15, u16 a16, u16 a17, u16 a18, u16 a19, u16 a20);
extern void mode_starter_task_entry_sndinit_dispatch();
extern s32 engine_task_alloc_thunk(u32 queue_count_arg, s32 data_size_arg, u8 alloc_flags, void (*entry_cb)(void), const char *name);
extern void engine_task_start(s32 task);
extern s32 dslot_dev_base_w;
extern u8 level_load_inverted_mode_bit11_flag;
extern u32 mode_starter_fptr_pp;
extern u32 boot_type_flag_w;
extern u8 g_overlay_rom_start[];
extern u8 boot_thread_entry_byte_buffer[];
extern u8 mode_flag_first[];
extern u8 mode_last_msg_type[];
extern FbInfo fb0_base_w;
extern const char boot_thread_entry_buffer[];

extern s32 queue_sync_acquire_gate(s32);
extern void present_barrier_and_frame_record_drain(void);
extern void snd_exit_if_active();
extern s32 os_disable_interrupts(void);
extern void entry_point_init_pass(void);
extern void os_enable_interrupts(s32);
extern void heap_region_reinit_and_reserve_descs(s32, s32, u32, s32);
extern void vi_mode_reinit_with_coldtbl(s32, s32, u16, u16, FbInfo *, s32, s32, s32, s32 *, s32, s32, s32, s32, u32, u8, u16, u16, u16, u16, u16, u16);
extern void snd_init_ai_freq_variant(s32 frqSlot, u8 voiceCount, u8 musicVoices, u8 sfxVoices, u16 studioCount, s32 hwFlags, s32 rateFactor);
extern s32 engine_task_roster;
extern u32 scene_bundle_arm_p;
extern u32 scene_seal_handle_p;
extern u8 g_boot_snd_initialized;
extern void osCreateMesgQueue(s32, s32, s32);
extern void osSetEventMesg(s32, s32, s32);
extern s32 osRecvMesg();
extern void pad_pak_eeprom_reset_all_channels(void);
extern void osSetTime(u64);
extern s32 vi_ready_slot_fetch(s32 *, s16 *, s16 *);
extern void mem_fill_byte_fast(s32, s32, s32);
extern void osInvalDCache(void);
extern u64 osGetTime(void);
extern void osViSetMode(s32);
extern void osViBlack(u8);
extern void osSpTaskYield(void);
extern s32 vi_retrace_event_port;
extern s32 vi_retrace_event_msgq_buf;
extern volatile u8 g_vi_reset_halt_flag;
extern ColdTblState coldtbl_ptr;
extern u32 g_vi_ticks_per_frame;
extern s32 osTvType;
extern s32 g_vi_boot_blank_mode_pal;
extern s32 vi_display_mode_tables;
extern s32 g_vi_boot_blank_mode_mpal;
extern s32 __osGetSR(void);
extern void __osSetSR(s32);
extern void __osSetFpcCsr(s32);
extern s32 __osSiRawReadIo(s32, s32 *);
extern s32 __osSiRawWriteIo(s32, s32);
extern void os_writeback_dcache(void *, s32);
extern void osInvalICache(void *, s32);
extern void __osPiRawReadIo(s32, s32 *);
extern void bzero(void *, s32);
extern s32 g_boot_os_finalrom_flag;
extern s32 __osExceptionPreamble[4];
extern u64 g_boot_os_clock_rate;
extern s32 vi_period_seed_w;
extern s32 osResetType;
extern u8 osAppNMIBuffer[0x40];
extern s32 ai_done_rsp_msgq;
extern void osCreateThread(void *, s32, void *, void *, void *, s32);
extern s32 osStartThread();
extern s32 osCreateViManager();
extern s32 osYieldThread();
extern s32 boot_threads_then_yield_thread;
extern s32 boot_threads_then_yield_thread_stack;
extern s32 g_dl_emit_stat_count;
extern s32 boot_threads_then_yield_thread_first;
extern void pad_gate_msgq_init();
extern void sndSetHooks();
extern void sndInit(s32 synthHandleSlot, u8 voiceCountArg, u8 musicCountArg, u8 sfxCountArg, u16 aramSizeArg, s32 hwFlagsArg, s32 voiceRateFactorArg);
extern void osDestroyThread();
extern s32 hw_hooks_fn_table;
extern u32 os_running_thread;
extern s32 dl_arena_owner;
extern void tlb_pager_page_table_init();
extern void mem_zero_dcache(s32, s32);
extern s32 g_tlb_pager_lru_head;
extern s32 g_tlb_pager_lru_tail;
extern s32 g_tlb_pager_active_pages;
extern s32 g_tlb_pager_miss_count;
extern s32 g_tlb_pager_page_table;
extern s32 level_load_buffers_level_value;
extern s32 g_tlb_pager_pool_page_count;
extern s32 level_load_buffers_mode_value;
extern u8 level_load_buffers_buffer;
extern s32 boot_bss_clear();
extern u8 boot_bss_clear_len[];
extern s32 g_sith_puppet_strafe_right_anim;
extern s32 boot_config_zero_aux_thread;
extern s32 ai_done_rsp_msgq_buf;
extern void hwInit(s32 *, u16, u16, s32);
extern void dataInitStack(void);
extern void dataInit(void);
extern void seqInit(void);
extern void synthInit(s32);
extern void hwStreamClearVoices(void);
extern u8 cast_walk_enable_latch;
extern u8 msx_synthInfo_voiceNum;
extern u8 msx_synthInfo_maxMusic;
extern u8 msx_synthInfo_maxSFX;
extern s32 voice_rate_factor_h;
extern u8 synthIdleWaitActive;
extern void hwInitEx(s32 *, u16, u16, s32);
extern int hwExit();
extern unsigned char sndActive;

void mode_starter_boot_thread_entry(void)
{
  s32 fbModeReserveWord;
  s16 w;
  s16 h;
  u16 f3E;
  u16 f40;
  u32 n_pages;
  u32 i;
  u32 vaddr;
  u32 paddr;
  u32 len;
  mode_starter_fptr_pp = (u32)(display_mode_latch_ff_screen_cfg_ptr_getter(0));
  level_load_inverted_mode_bit11_flag = ((((ModeCfg *)mode_starter_fptr_pp)->mode_flags >> 11) ^ 1) & 1;
  dslot_dev_base_w = (((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 0x400) ? (K0BASE | 0x00400000U) : (boot_type_flag_w | K0BASE);
  if (level_load_inverted_mode_bit11_flag != 0)
  {
    exception_vector_install_entry();
    level_load_buffers_zero_init((ModeCfg *)mode_starter_fptr_pp);
  }
  else
  {
    len = (u32) boot_thread_entry_byte_buffer;
    n_pages = (len + 0x1FFFFU) >> 17;
    len = n_pages << 17;
    vaddr = 0x41000000U;
    i = 0;
    dslot_dev_base_w -= len;
    paddr = dslot_dev_base_w + K0BASE;
    for (; i < n_pages; i++)
    {
      osMapTLB(i + 1, 0x1E000, vaddr, paddr, paddr + 0x10000U, -1);
      paddr += 0x20000U;
      vaddr += 0x20000U;
    }

    __osPiRawStartDma(0, (u32) g_overlay_rom_start, (void *) ((u32)dslot_dev_base_w), (u32) boot_thread_entry_byte_buffer);
    while ((osPiGetStatus() & 3) != 0)
    {
    }

  }
  w = ((ModeCfg *)mode_starter_fptr_pp)->w;
  h = ((ModeCfg *)mode_starter_fptr_pp)->h;
  f3E = ((ModeCfg *)mode_starter_fptr_pp)->h_extra_a;
  f40 = ((ModeCfg *)mode_starter_fptr_pp)->h_extra_b;
  {
    void *heap_base = mode_last_msg_type;
    if (fb_mode_cursor_reserve(mode_flag_first, &fbModeReserveWord, w, h, ((((ModeCfg *)mode_starter_fptr_pp)->mode_flags >> 9) ^ 1) & 1) != 0)
    {
      heap_region_init_reserve_desc_blocks(1, mode_flag_first, heap_base, ((s32)fb0_base_w.pool_end));
    }
    else
    {
      heap_region_init_reserve_desc_blocks(0, 0, heap_base, fbModeReserveWord);
    }
  }
  engine_task_roster_and_id_counter_zero();
  spawn_boot_asset_tasks();
  tv_boot_flag_latch_apply();
  vi_mode_apply_with_coldtbl(w, h, f3E, f40, &fb0_base_w, ((s32)fb0_base_w.pool_end), ((s32)fb0_base_w.arena_base), (((ModeCfg *)mode_starter_fptr_pp)->arena_bytes + 0xF) & (~0xF), ((u8 *)&fb0_base_w.stream_pair_0), ((s32)fb0_base_w.texel_base), (((ModeCfg *)mode_starter_fptr_pp)->pal_delta + 0xF) & (~0xF), ((s32)fb0_base_w.fb_base), (((ModeCfg *)mode_starter_fptr_pp)->fb_offset + 0xF) & (~0xF), ((ModeCfg *)mode_starter_fptr_pp)->mode_flags, ((ModeCfg *)mode_starter_fptr_pp)->with_coldtbl_u8, ((ModeCfg *)mode_starter_fptr_pp)->texmat_count_word, ((ModeCfg *)mode_starter_fptr_pp)->texchan_id, ((ModeCfg *)mode_starter_fptr_pp)->texhash_bytes, ((ModeCfg *)mode_starter_fptr_pp)->emitstat_count_word, ((ModeCfg *)mode_starter_fptr_pp)->xform_count_word, ((ModeCfg *)mode_starter_fptr_pp)->emitstat_count);
  if (((ModeCfg *)mode_starter_fptr_pp)->sndinit_task_on != 0)
  {
    engine_task_start(engine_task_alloc_thunk(8, 0x2000, 10, mode_starter_task_entry_sndinit_dispatch, boot_thread_entry_buffer));
  }
  for (;;)
  {
  }

}
/* --- member 1: level_load_core_dispatch --- */

#define K0BASE ((u32)1 << 31)


void level_load_core_dispatch(ModeCfg *pModeCfg) {
    s32 fbHeapEndWord;
    u8 *p8;
    u8 *p10;
    u8 *p24;
    s32 task;
    s32 ie;
    s16 w;
    s16 h;
    u16 u3e;
    u16 u40;
    u32 arena;

    task = engine_task_roster;
    mode_starter_fptr_pp = (u32)(pModeCfg);
    scene_bundle_arm_p = 0;
    scene_seal_handle_p = 0;
    p8 = (u8 *)pModeCfg + 8;
    p24 = (u8 *)pModeCfg + 0x24;
    p10 = (u8 *)pModeCfg + 0x10;
    while (task != 0) {
        while (queue_sync_acquire_gate(task) != 0) {
        }
        task = F5_PTR(EngineTaskRec, task)->next;
    }
    present_barrier_and_frame_record_drain();
    snd_exit_if_active();
    if (level_load_inverted_mode_bit11_flag != 0) {
        dslot_dev_base_w = (((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 0x400) ? (s32)(K0BASE | 0x400000) : (boot_type_flag_w | (s32)K0BASE);
        ie = os_disable_interrupts();
        entry_point_init_pass();
        level_load_buffers_zero_init((ModeCfg *)mode_starter_fptr_pp);
        os_enable_interrupts(ie);
    }
    w = ((ModeCfg *)mode_starter_fptr_pp)->w;
    h = ((ModeCfg *)mode_starter_fptr_pp)->h;
    u3e = ((ModeCfg *)mode_starter_fptr_pp)->h_extra_a;
    u40 = ((ModeCfg *)mode_starter_fptr_pp)->h_extra_b;
    arena = (u32)mode_last_msg_type;
    if (fb_mode_cursor_reserve(((s32 *)mode_flag_first), &fbHeapEndWord, w, h, ((((ModeCfg *)((u8 *)p24 - 0x24))->mode_flags >> 9) ^ 1) & 1) != 0) {
        heap_region_reinit_and_reserve_descs(1, (s32)((s32 *)mode_flag_first), arena, fb0_base_w.pool_end);
    } else {
        heap_region_reinit_and_reserve_descs(0, 0, arena, fbHeapEndWord);
    }
    vi_mode_reinit_with_coldtbl(
        w, h, u3e, u40,
        &fb0_base_w, fb0_base_w.pool_end, fb0_base_w.arena_base,
        (((ModeCfg *)((u8 *)p24 - 0x24))->arena_bytes + 0xF) & ~0xF,
        &fb0_base_w.stream_pair_0, fb0_base_w.texel_base,
        (((ModeCfg *)((u8 *)p24 - 0x24))->pal_delta + 0xF) & ~0xF,
        fb0_base_w.fb_base,
        (((ModeCfg *)((u8 *)p24 - 0x24))->fb_offset + 0xF) & ~0xF,
        ((ModeCfg *)((u8 *)p24 - 0x24))->mode_flags, ((ModeCfg *)((u8 *)p8 - 8))->with_coldtbl_u8,
        ((ModeCfg *)((u8 *)p24 - 0x24))->texmat_count_word, ((ModeCfg *)((u8 *)p24 - 0x24))->texchan_id,
        ((ModeCfg *)((u8 *)p24 - 0x24))->texhash_bytes, ((ModeCfg *)((u8 *)p24 - 0x24))->emitstat_count_word,
        ((ModeCfg *)((u8 *)p24 - 0x24))->xform_count_word, ((ModeCfg *)((u8 *)p24 - 0x24))->emitstat_count);
    if (g_boot_snd_initialized != 0 && ((ModeCfg *)((u8 *)p10 - 0x10))->freq_args_lo.s10lo.a1 != 0) {
        snd_init_ai_freq_variant(((ModeCfg *)((u8 *)p10 - 0x10))->snd_freq, ((ModeCfg *)((u8 *)p10 - 0x10))->freq_args_lo.s10lo.a1, ((ModeCfg *)((u8 *)p10 - 0x10))->freq_args_lo.s10lo.a2, ((ModeCfg *)((u8 *)p10 - 0x10))->freq_args_lo.s10lo.a3, ((ModeCfg *)((u8 *)p10 - 0x10))->freq_args_mid.s10mid.a4, ((ModeCfg *)((u8 *)p10 - 0x10))->freq_variant_s32, ((ModeCfg *)((u8 *)p10 - 0x10))->freq_args_hi.s10hi.a6);
    }
}
/* --- member 2: fb_mode_cursor_reserve --- */


s32 fb_mode_cursor_reserve(u32 *pOutAvailPair, u32 *pOutAvail, s16 fbWidth, s16 fbHeight, u8 extraFbFlag) {
    u32 sz;
    u32 sz2;
    u32 pad_sz;
    u32 end;
    u32 cur;
    u32 rem;
    u32 avail;
    u32 a_10;
    u32 a_14;
    u32 a_18;
    u32 count;
    u32 val;
    ModeCfg *cfg;

    sz = (u32)(fbWidth * fbHeight) * 2;
    sz2 = (extraFbFlag != 0) ? sz : 0;
    sz2 = (sz2 + 0x3F) & ~0x3F;
    sz = (sz + 0x3F) & ~0x3F;

    cfg = (ModeCfg *)mode_starter_fptr_pp;
    end = dslot_dev_base_w;
    fb0_base_w.pool_end = end - sz2;

    count = (u32)cfg->xform_count_word << 6;
    a_10 = (cfg->arena_bytes + 0xF) & ~0xF;
    a_18 = (cfg->fb_offset + 0xF) & ~0xF;
    a_14 = (cfg->pal_delta + 0xF) & ~0xF;
    if (sz2 == 0) {
        fb0_base_w.fb_bases[0] = fb0_base_w.pool_end - sz;
        cur = 0;
        rem = 0;
    } else {
        u32 tmp = sz + 0x100000;
        fb0_base_w.fb_bases[0] = end - tmp;
        cur = 0x100000 - sz2;
        rem = end - 0x100000;
    }

    val = fb0_base_w.fb_bases[0] - sz;
    fb0_base_w.fb_bases[1] = val;
    if (((ModeCfg *)mode_starter_fptr_pp)->fb2_enable != 0) {
        fb0_base_w.fb_bases[2] = val - sz;
    } else {
        fb0_base_w.fb_bases[2] = 0;
    }

    if ((((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 0x80) != 0) {
        avail = fb0_base_w.fb_bases[0];
    } else {
        avail = fb0_base_w.fb_bases[2];
        if (avail == 0) {
            avail = fb0_base_w.fb_bases[1];
        }
    }

    if (count < cur) {
        fb0_base_w.stream_pair_0 = rem;
        rem += count;
        cur -= count;
    } else {
        avail -= count;
        fb0_base_w.stream_pair_0 = avail;
    }
    if (count < cur) {
        fb0_base_w.stream_pair_1 = rem;
        rem += count;
        cur -= count;
    } else {
        avail -= count;
        fb0_base_w.stream_pair_1 = avail;
    }
    if (a_10 < cur) {
        fb0_base_w.arena_base = rem;
        rem += a_10;
        cur -= a_10;
    } else {
        avail -= a_10;
        fb0_base_w.arena_base = avail;
    }
    if (a_14 < cur) {
        fb0_base_w.texel_base = rem;
        rem += a_14;
        cur -= a_14;
    } else {
        avail -= a_14;
        fb0_base_w.texel_base = avail;
    }
    if (a_18 < cur) {
        fb0_base_w.fb_base = rem;
        rem += a_18;
    } else {
        avail -= a_18;
        fb0_base_w.fb_base = avail;
    }

    if (rem != 0) {
        *pOutAvailPair = avail;
        pOutAvailPair[1] = rem - avail;
        return 1;
    }
    *pOutAvail = avail;
    return 0;
}

/* --- member 3: vi_retrace_boot_gate_release_thread_entry --- */
/* @rodata_f64 0x41f0000000000000=kRodata_vi_retrace_boot_gate_release_thread_entr_two32_f64 */
/* @rodata_f32 0x3ee66666=kRodata_vi_retrace_boot_gate_release_thread_entr_0p45_f32 */


void vi_retrace_boot_gate_release_thread_entry(void) {
    s16 w;
    s16 h;
    s32 buf0;
    s32 buf1;
    s16 y;
    u32 val;
    f32 elapsed;

    osCreateMesgQueue((s32)&vi_retrace_event_port, (s32)&vi_retrace_event_msgq_buf, 1);
    osSetEventMesg(0xE, (s32)&vi_retrace_event_port, 0);
    osRecvMesg((s32)&vi_retrace_event_port, 0, 1);
    g_vi_reset_halt_flag = 1;
    pad_pak_eeprom_reset_all_channels();
    osSetTime(0);
    if (!(((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 128)) {
        w = coldtbl_ptr.w;
        h = coldtbl_ptr.h;
        buf1 = vi_ready_slot_fetch(&buf0, &w, &h);
        for (y = 0; y < h; y += 2) {
                mem_fill_byte_fast(buf0 + (w * y * 2), 0, w * 2);
                mem_fill_byte_fast(buf1 + (w * y * 2), 0, w * 2);
                mem_fill_byte_fast(buf0 + (w * (h - y - 1) * 2), 0, w * 2);
                mem_fill_byte_fast(buf1 + (w * (h - y - 1) * 2), 0, w * 2);
                osInvalDCache();
                val = (u32)osGetTime();
                do {
                    elapsed = (f32)(u32)((u32)osGetTime() - val) / (f32)g_vi_ticks_per_frame;
                } while (!((0.45f / (f32)(h >> 1)) <= elapsed));
        }
    }
    switch (osTvType) {
    case OS_TV_PAL:
        osViSetMode((s32)&g_vi_boot_blank_mode_pal);
        break;
    case OS_TV_NTSC:
        osViSetMode((s32)&vi_display_mode_tables);
        break;
    case OS_TV_MPAL:
        osViSetMode((s32)&g_vi_boot_blank_mode_mpal);
        break;
    }
    osViBlack(1);
    osSpTaskYield();
    for (;;) {
    }
}

/* --- member 4: boot_devinit_latches_and_vi_period_seed --- */

#define K0BASE ((u32)(1U << 31))


void boot_devinit_latches_and_vi_period_seed(void) {
    s32 siIoWord;
    s32 piIoWord;
    u32 val;
    s32 *ptr;
    s32 *ptr2;
    s32 *v2;

    g_boot_os_finalrom_flag = 1;
    __osSetSR(__osGetSR() | 0x20000000);
    __osSetFpcCsr(0x01000800);
    while (__osSiRawReadIo(PIF_RAM_END - 3, &siIoWord) != 0) {
    }
    while (__osSiRawWriteIo(PIF_RAM_END - 3, siIoWord | 8) != 0) {
    }
    ptr = (s32 *)(K0BASE | 128);
    ptr[0] = __osExceptionPreamble[0];
    ptr[1] = __osExceptionPreamble[1];
    ptr[2] = __osExceptionPreamble[2];
    ptr[3] = __osExceptionPreamble[3];
    ptr2 = (s32 *)(K0BASE | 0x100);
    ptr2[0] = __osExceptionPreamble[0];
    ptr2[1] = __osExceptionPreamble[1];
    ptr2[2] = __osExceptionPreamble[2];
    ptr2[3] = __osExceptionPreamble[3];
    v2 = (s32 *)(K0BASE | 0x180);
    v2[0] = __osExceptionPreamble[0];
    v2[1] = __osExceptionPreamble[1];
    v2[2] = __osExceptionPreamble[2];
    v2[3] = __osExceptionPreamble[3];
    os_writeback_dcache((void *)K0BASE, 0x190);
    osInvalICache((void *)K0BASE, 0x190);
    piIoWord = 0;
    __osPiRawReadIo(4, &piIoWord);
    val = piIoWord & ~0xF;
    piIoWord = val;
    if (val != 0) {
        g_boot_os_clock_rate = val;
    }
    g_boot_os_clock_rate = g_boot_os_clock_rate * 3 / 4;
    if (osResetType == 0) {
        bzero(osAppNMIBuffer, 0x40);
    }
    if (osTvType == 0) {
        vi_period_seed_w = 0x02F5B2D2;
    } else if (osTvType == 2) {
        vi_period_seed_w = 0x02E6025C;
    } else {
        vi_period_seed_w = 0x02E6D354;
    }
}

/* --- member 5: aux_completion_gate_acquire_once --- */

void aux_completion_gate_acquire_once(void) {
    osRecvMesg(&ai_done_rsp_msgq, 0, 1);
}

/* --- member 6: boot_threads_spawn_then_yield_loop --- */

void boot_threads_spawn_then_yield_loop(void) {
    osCreateViManager(0xFE);
    osViBlack(1);
    osCreateThread(&boot_threads_then_yield_thread_first, 0, &vi_retrace_boot_gate_release_thread_entry, 0, &g_dl_emit_stat_count, 0x7F);
    osStartThread(&boot_threads_then_yield_thread_first);
    osCreateThread(&boot_threads_then_yield_thread, 0, &mode_starter_boot_thread_entry, 0, &boot_threads_then_yield_thread_stack, 9);
    osStartThread(&boot_threads_then_yield_thread);
loop_1:
    osYieldThread();
    goto loop_1;
}

/* --- member 7: mode_starter_task_entry_sndinit_dispatch --- */

void mode_starter_task_entry_sndinit_dispatch(s32 starterArg) {
    ModeCfg *modeCfg;
    ModeSndCfg *sndCfg;

    osDestroyThread((s32) &boot_threads_then_yield_thread);
    dl_arena_owner = F5_RUNNING_THREAD();
    pad_gate_msgq_init();
    modeCfg = (ModeCfg *)mode_starter_fptr_pp;
    if (modeCfg->freq_args_lo.s10lo.a1 != 0) {
        sndSetHooks((s32) &hw_hooks_fn_table);
        sndCfg = (ModeSndCfg *)&modeCfg->snd_freq;
        sndInit(modeCfg->snd_freq,
                sndCfg->voice_num,
                sndCfg->max_music,
                sndCfg->max_sfx,
                (s32)sndCfg->poly_count,
                sndCfg->freq_variant_s32,
                (s32)sndCfg->flags);
        g_boot_snd_initialized = 1;
    }
    {
        typedef void (*_f5_fn_t)(s32);
        F5_FPTR_LOAD(mode_starter_fptr_pp, _f5_fn_t)(starterArg);
    }
}

/* --- member 8: level_load_buffers_zero_init --- */


void level_load_buffers_zero_init(ModeCfg *modeCfgPtr) {
    u16 cnt;
    u16 cnt2;
    s32 base;

    cnt = modeCfgPtr->fill_rec_count;
    base = dslot_dev_base_w - (cnt * 8);
    cnt2 = modeCfgPtr->fill_rec_count2;
    level_load_buffers_mode_value = (s32)((u32)&(*(u32 *)g_overlay_rom_start) & KDM_TO_PHYS_MASK);
    g_tlb_pager_page_table = base;
    g_tlb_pager_pool_page_count = cnt2;
    level_load_buffers_level_value = (base - (cnt2 << 12)) + (s32)(1U << 31);
    tlb_pager_page_table_init((u32 *)((u32)base), cnt);
    dslot_dev_base_w = level_load_buffers_level_value | (s32)(1U << 31);
    mem_zero_dcache((s32)&level_load_buffers_buffer, 0x400);
    g_tlb_pager_lru_head = 0;
    g_tlb_pager_lru_tail = 0;
    g_tlb_pager_active_pages = 0;
    g_tlb_pager_miss_count = 0;
}

/* --- member 9: tlb_pager_page_table_init --- */
typedef struct TlbPageTableEntry {
    u32 a;
    u8 b;
    u8 pad[3];
} TlbPageTableEntry;

void tlb_pager_page_table_init(TlbPageTableEntry *p, u32 count) {
    u32 i;
    for (i = 0; i < count; i++) {
        p[i].a = 0x1d;
        p[i].b = 0;
    }
}

/* --- member 10: boot_config_zero_and_aux_pump_spawn --- */

void boot_config_zero_and_aux_pump_spawn(void) {
    boot_bss_clear(&g_sith_puppet_strafe_right_anim, (s32)boot_bss_clear_len);
    boot_devinit_latches_and_vi_period_seed();
    osCreateThread(&boot_config_zero_aux_thread, 0, &boot_threads_spawn_then_yield_loop, 0, &ai_done_rsp_msgq_buf, 0);
    osStartThread(&boot_config_zero_aux_thread);
}

/* --- member 11: sndInit --- */


void sndInit(s32 synthHandleSlot, u8 voiceCountArg, u8 musicCountArg, u8 sfxCountArg, u16 aramSizeArg, s32 hwFlagsArg, s32 voiceRateFactorArg) {
    s32 tmp;
    cast_walk_enable_latch = 0;
    if (voiceCountArg < 0x21U) {
        msx_synthInfo_voiceNum = voiceCountArg;
    } else {
        msx_synthInfo_voiceNum = 0x20;
    }
    msx_synthInfo_maxMusic = musicCountArg;
    msx_synthInfo_maxSFX = sfxCountArg;
    voice_rate_factor_h = voiceRateFactorArg;
    hwInit(&synthHandleSlot, msx_synthInfo_voiceNum, aramSizeArg, hwFlagsArg);
    tmp = synthHandleSlot;
    dataInitStack();
    dataInit();
    seqInit();
    synthIdleWaitActive = 0;
    synthInit(tmp);
    hwStreamClearVoices();
    cast_walk_enable_latch = 1;
}

/* --- member 12: snd_init_ai_freq_variant --- */


void snd_init_ai_freq_variant(s32 frqSlot, u8 voiceCount, u8 musicVoices, u8 sfxVoices, u16 studioCount, s32 hwFlags, s32 rateFactor) {
    s32 frqValue;
    cast_walk_enable_latch = 0;
    if (voiceCount < 0x21U) {
        msx_synthInfo_voiceNum = voiceCount;
    } else {
        msx_synthInfo_voiceNum = 0x20;
    }
    msx_synthInfo_maxMusic = musicVoices;
    msx_synthInfo_maxSFX = sfxVoices;
    voice_rate_factor_h = rateFactor;
    hwInitEx(&frqSlot, msx_synthInfo_voiceNum, studioCount, hwFlags);
    frqValue = frqSlot;
    dataInitStack();
    dataInit();
    seqInit();
    synthIdleWaitActive = 0;
    synthInit(frqValue);
    hwStreamClearVoices();
    cast_walk_enable_latch = 1;
}

/* --- member 13: snd_exit_if_active --- */

void snd_exit_if_active(void)

{
  if (sndActive != 0) {
    hwExit();
    sndActive = 0;
  }
  return;
}
