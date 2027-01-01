/* MATCHING TIER-1 GROUP TU (7 fns): hwStartRSPTask + hwSealStudioRec + hwInitMixerBufs + hwFreeMixerBufs + hwYieldWait + hwSelectVoiceBuf + hwSelectVoiceRecBuf
   union 0x40031ac0..0x40032344 (2180 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "types.h"

/* --- member 0 (head): hwStartRSPTask --- */
/* musyx: hardware.c (hwStartRSPTask, iso:hwStartRSPTask, n64_ijim) */


extern SAL_HOOKS_N64 msx_hw_hooks;
extern u32 active_ctr_ptr_pp;
extern u32 voice_rec_tbl_pp;
extern OSTASK_N64 msx_hw_ostask;
extern u8 msx_hw_ucode_boot_start[];
#ifdef PC_PORT
/* PC_PORT: On N64 MIPS, heap_tertiary_region_lazy_build sits immediately after
 * msx_hw_ucode_boot_start in .text and was referenced as a u8[] end-address symbol.
 * Declaring it as u8[] conflicts with void heap_tertiary_region_lazy_build(void)
 * under LTO, and pc_hle_spdma does not use ucode_boot_size. */
extern void heap_tertiary_region_lazy_build(void);
#else
extern u8 heap_tertiary_region_lazy_build[];
#endif
extern u8 msx_hw_ucode[];
extern u8 msx_hw_ucode_data[];
extern void os_writeback_dcache();
extern u8 msx_hw_task_started;

extern u8 salAuxFrame;
extern u32 mixer_scratch_pp;
extern u32 msx_hw_studio_mix_bufs[4];
extern u32 msx_hw_studio_bufs[4];
extern s32 msx_hw_studio_sample_pos[];
extern u16 active_ctr_limit_h;
extern u32 msx_hw_cur_buf_aligned;
extern u32 msx_hw_cur_buf_ptr;
extern u8 audio_voice_count_is_24_flag;
extern u16 per_tick_audio_budget_h;
extern u32 voice_rate_factor_h;
extern u32 voice_rec_src_tbl_pp[2];
extern u16 msx_hw_cnt_tab[2];
extern void osYieldThread(void);
extern u32 hw_yield_ptr_value;

void hwStartRSPTask(void) {
  u16 cnt = *((u16 *)active_ctr_ptr_pp);
  void *tbl = (void *)voice_rec_tbl_pp;
  if (cnt != 0) {
    msx_hw_ostask.type = 2;
    msx_hw_ostask.flags = 0;
    msx_hw_ostask.ucode_boot = (u32)(msx_hw_ucode_boot_start);
#ifdef PC_PORT
    msx_hw_ostask.ucode_boot_size = 0;
#else
    msx_hw_ostask.ucode_boot_size = (u32)(heap_tertiary_region_lazy_build - msx_hw_ucode_boot_start);
#endif
    msx_hw_ostask.ucode = (u32)(msx_hw_ucode);
    msx_hw_ostask.ucode_size = 0x1000;
    msx_hw_ostask.ucode_data = (u32)(msx_hw_ucode_data);
    msx_hw_ostask.ucode_data_size = 0x800;
    msx_hw_ostask.data_ptr = (u32)(tbl);
    msx_hw_ostask.data_size = cnt;
    os_writeback_dcache(tbl, cnt * 2600);
    SAL_START_TASK(msx_hw_hooks, &msx_hw_ostask);
    msx_hw_task_started = 1;
  }
}


/* --- member 1: hwSealStudioRec --- */


#define CUR (((VOICE_REC *)voice_rec_tbl_pp)[*((u16 *)active_ctr_ptr_pp)])

void hwSealStudioRec(u32 outBuf, PAIR *srcPairs, u32 studioMask, u8 studio, u16 sealFlags, void *mixerCmd, u8 cbMask, void *auxBuf, u8 cbRemMask) {
    if (CUR.cnt == 0) {
        CUR.sub[0].src0_len = 0;
        CUR.sub[0].studio_buf = srcPairs[(studio * 2) + salAuxFrame].dl_cmd_word_or_studio_voice_word;
    } else {
        CUR.sub[CUR.cnt - 1].studio_buf = srcPairs[(studio * 2) + salAuxFrame].dl_cmd_word_or_studio_voice_word;
    }
    if (outBuf != 0) {
        CUR.out_buf = outBuf;
        CUR.seal_flags = sealFlags;
        CUR.src_pairs = (u32)srcPairs;
        CUR.mixer_scratch_u.mixer_scratch_h = mixer_scratch_pp;
    } else {
        CUR.seal_flags = 0;
    }
    CUR.mixer_cmd = F5_PTR_ADDR(mixerCmd);
    CUR.cb_mask = cbMask;
    CUR.cb_rem_mask = cbRemMask;
    CUR.aux_buf = F5_PTR_ADDR(auxBuf);
    CUR.mix_buf = (F5Ptr32)msx_hw_studio_mix_bufs[studio];
    CUR.studio_mask = (F5Ptr32)studioMask;
    if ((CUR.studio_obj_u.studio_obj_h = msx_hw_studio_bufs[studio]) != 0) {
        s32 v = msx_hw_studio_sample_pos[studio];
        msx_hw_studio_sample_pos[studio] = v + 0xC0;
        CUR.seal_idx = v / 0xC0;
        if (msx_hw_studio_sample_pos[studio] == ((STUD_INFO *)(*(F5Ptr32 *)&msx_hw_studio_bufs[studio]))->num_samples) {
            msx_hw_studio_sample_pos[studio] = 0;
        }
    }
    (*((u16 *)active_ctr_ptr_pp))++;
    if (*((u16 *)active_ctr_ptr_pp) < active_ctr_limit_h) {
        msx_hw_cur_buf_aligned = (u32)((u32)&CUR.sub[0] & ~0xF);
        msx_hw_cur_buf_ptr = (u32)(&CUR.sub[0]);
        CUR.cnt = 0;
    }
}

/* --- member 2: hwInitMixerBufs --- */
/* musyx: hardware.c (hwInitMixerBufs) */
/* @rodata_f64 0x41f0000000000000=kRodata_hwInitMixerBufs_two32_f64,kRodata_hwInitMixerBufs_two32_f64_b */
/* @rodata_f32 0x42480000=kRodata_hwInitMixerBufs_50_f32 0x43400000=kRodata_hwInitMixerBufs_192_f32 0x4f000000=kRodata_hwInitMixerBufs_two31_f32,kRodata_hwInitMixerBufs_two31_f32_b 0x41c80000=kRodata_hwInitMixerBufs_25_f32 0x43400000=kRodata_hwInitMixerBufs_192_f32_b */

void mem_zero_dcache(void *ptr, u32 size);

void hwInitMixerBufs(u32 rate) {
    u32 i;

    msx_hw_task_started = 0;
    salAuxFrame = 0;
    if (audio_voice_count_is_24_flag == 0) {
        per_tick_audio_budget_h = (u16)((f32)rate / 50.0f / 192.0f) + 1;
    } else {
        per_tick_audio_budget_h = (u16)((f32)rate / 25.0f / 192.0f) + 1;
    }
    active_ctr_limit_h = per_tick_audio_budget_h * voice_rate_factor_h;
    voice_rec_src_tbl_pp[0] = (u32)SAL_MALLOC(msx_hw_hooks, active_ctr_limit_h * 0xA28, 0);
    voice_rec_src_tbl_pp[1] = (u32)SAL_MALLOC(msx_hw_hooks, active_ctr_limit_h * 0xA28, 0);
    msx_hw_cnt_tab[1] = 0;
    msx_hw_cnt_tab[0] = 0;
    for (i = 0; i < voice_rate_factor_h; i++) {
        msx_hw_studio_mix_bufs[i] = (u32)SAL_MALLOC(msx_hw_hooks, 0x118, 0);
        mem_zero_dcache((void *)msx_hw_studio_mix_bufs[i], 0x118);
        os_writeback_dcache((void *)msx_hw_studio_mix_bufs[i], 0x118);
    }
    mixer_scratch_pp = (u32)SAL_MALLOC(msx_hw_hooks, 0x180, 0);
    mem_zero_dcache((void *)mixer_scratch_pp, 0x180);
    os_writeback_dcache((void *)mixer_scratch_pp, 0x180);
}

/* --- member 3: hwFreeMixerBufs --- */
/* musyx: hardware.c (hwFreeMixerBufs, iso:hwFreeMixerBufs, n64_ijim) */


void hwFreeMixerBufs(void) {
  u32 i;
  SAL_FREE(msx_hw_hooks, (void *)mixer_scratch_pp);
  SAL_FREE(msx_hw_hooks, (void *)voice_rec_src_tbl_pp[0]);
  SAL_FREE(msx_hw_hooks, (void *)voice_rec_src_tbl_pp[1]);
  for (i = 0; i < voice_rate_factor_h; ++i) {
    SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_mix_bufs[i]);
  }
}


/* --- member 4: hwYieldWait --- */
/* musyx: hardware.c (hwYieldWait) */


void hwYieldWait(void) {
    if (msx_hw_task_started != 0) {
        SAL_CALL_VOID_CB(hw_yield_ptr_value);
        osYieldThread();
        msx_hw_task_started = 0;
    }
}

/* --- member 5: hwSelectVoiceBuf --- */
/* musyx: hardware.c (hwSelectVoiceBuf, iso:hwSelectVoiceBuf, n64_ijim) */


void hwSelectVoiceBuf(u8 i) {
  active_ctr_ptr_pp = (u32)(&msx_hw_cnt_tab[i]);
  *((u16 *)active_ctr_ptr_pp) = 0;
  voice_rec_tbl_pp = (u32)voice_rec_src_tbl_pp[i];
  msx_hw_cur_buf_aligned = (u32)((voice_rec_tbl_pp + 0x28) & ~0xF);
  msx_hw_cur_buf_ptr = (u32)voice_rec_tbl_pp + 0x28;
}


/* --- member 6: hwSelectVoiceRecBuf --- */
/* musyx: hardware.c (hwSelectVoiceRecBuf) */


void hwSelectVoiceRecBuf(s32 voiceIndexWord) {
    s32 voiceIndexWordMasked;

    voiceIndexWordMasked = voiceIndexWord & 0xFF;
    active_ctr_ptr_pp = (s32) &(((u16 *)msx_hw_cnt_tab))[voiceIndexWordMasked];
    voice_rec_tbl_pp = voice_rec_src_tbl_pp[voiceIndexWordMasked];
}
