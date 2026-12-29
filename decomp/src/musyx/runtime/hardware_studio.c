/* MATCHING TIER-1 GROUP TU (19 fns): hwInitObjTables + hwFreeObjTables + hwInitStudioVolume + hwAdvanceVoicePos + hwBuildVoiceSubRec + hwBuildStudioMixCmd + hwBuildMixerRecords + hwSyncVoicePos + hwMixerUpdate + hwRegisterMixerUpdate + hwFrameDone + hwResetVoice + hwActivateVoice + hwAddVoiceToStudio + hwRemoveVoiceFromStudio + hwSetStudioVolume + hwDeactivateStudio + hwAddStudioCallback + hwRemoveStudioCallback
   union 0x40032520..0x40034620 (8448 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "types.h"

/* --- member 0 (head): hwInitObjTables --- */
/* musyx: hardware.c (hwInitObjTables) */
/* @rodata_f64 0x41f0000000000000=kRodata_hwInitObjTables_two32_f64 */
/* @rodata_f32 0x42700000=kRodata_hwInitObjTables_60_f32 0x43400000=kRodata_hwInitObjTables_192_f32 0x3f000000=kRodata_hwInitObjTables_half_f32 0x4f000000=kHwInitObjTables_UintToFloatBias */


extern u16 voice_obj_count_h;
extern u32 msx_hw_obj_tbl;
extern u32 obj_rec_tbl_pp;
extern SAL_HOOKS_N64 msx_hw_hooks;
extern u8 salFrame;
extern u16 active_ctr_limit_h;
extern u32 voice_rate_factor_h;
extern u32 msx_hw_studio_vols;
extern u32 voice_cycle_count_w;
extern u32 voice_disp_countdown_w;
extern u32 mix_tscale_num_w;
extern u8 msx_hw_studio_head[];
extern u8 msx_hw_studio_state[];
extern u32 msx_hw_studio_voice_bufs[2][4];
extern u32 hw_obj_tables_table[];
extern u32 msx_hw_studio_aux_bufs[4];


extern void mem_zero_dcache(void *, s32);
extern void os_writeback_dcache();
extern void os_inval_dcache(void *, s32);
extern void hwInitStudioVolume(u8 studio, u8 val);

extern u8 msx_hw_cb_mask[];
extern volatile u8 msx_hw_cb_rem_mask[];
extern f32 hwPitchLookup();
extern f64 hwTruncF64(f64);
extern u32 msx_hw_cur_buf_ptr;
extern u32 msx_hw_cur_buf_aligned;
extern u32 active_ctr_ptr_pp;
extern u32 voice_rec_tbl_pp;
extern void *dcache_create_dirty_range(void *, void *);
extern void hwFetchStreamSegments(void *, void *, u32, void *);
extern void * hwAllocSampleBlock(u32 key);
extern void hwStepVoiceAdsr(HW_VOICE *, u16, u8 *);
extern u32 msx_hw_cb_tab[4][4];
extern u8 salAuxFrame;
extern void hwSealStudioRec(u32 a0, void *a1, u32 a2, u8 studio, u16 a4, void *a5, u8 a6, void *a7, u8 a8);
extern volatile const f64 kHwSyncVoicePos_TwoPow31;
extern u32 mixer_pre_update_cb_pp;
extern u32 mixer_post_update_cb_pp;
extern u8 msx_hw_ai_buf_idx;
extern u16 audio_voice_count_h;
extern u16 mix_stopped_sentinel_h;
extern u16 per_tick_audio_budget_h;
extern u8 cast_walk_enable_latch;
extern u32 audio_voice_dma_buffer_ptrs[24];
extern u16 voice_slots_left_h;
extern void hwIRQEnterCritical(void);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void hwWaitRspDone(void);
extern void hwResetDmaQueue(void);
extern void hwTickSampleCache(void);
extern void hwSelectVoiceBuf(u8);
extern void seqHandle(void);
extern void synthHandle(void);
extern void hwStartSampleDma(void);
extern void hwStreamFlushVoices(void);
extern void hwSelectVoiceRecBuf(u8);
extern void hwYieldWait(void);
extern void hwStartRSPTask(void);
extern void hwStreamUpdate(void);
extern void hwIRQLeaveCritical(void);
extern s32 hw_register_mixer_ptr_value;
extern void hwRemoveVoiceFromStudio(u8 v);
extern void hwInitVoiceAdsr();

void hwInitObjTables(u16 count, u32 freq) {
    u16 i;
    u16 j;

    voice_obj_count_h = count;
    obj_rec_tbl_pp = (u32)(msx_hw_obj_tbl = (u32)SAL_MALLOC(((SAL_HOOKS_N64 *)(&msx_hw_hooks))[0], voice_obj_count_h * 0x60, 0));
    salFrame = 0;
    for (i = 0; i < voice_obj_count_h; i++) {
        ((HW_VOICE *)msx_hw_obj_tbl)[i].active = 0;
        ((HW_VOICE *)msx_hw_obj_tbl)[i].mask_studio = 0xFF;
        ((HW_VOICE *)msx_hw_obj_tbl)[i].channel = 0xFF;
        ((HW_VOICE *)msx_hw_obj_tbl)[i].studio = 0xFF;
    }
    msx_hw_studio_vols = (u32)SAL_MALLOC(((SAL_HOOKS_N64 *)(&msx_hw_hooks))[0], voice_rate_factor_h * 16, 0);
    for (i = 0; i < voice_rate_factor_h * 2; i += 2) {
        ((STUDIO_HALF *)msx_hw_studio_vols)[i].buf = (u32)SAL_MALLOC(((SAL_HOOKS_N64 *)(&msx_hw_hooks))[0], 0x900, 0);
        mem_zero_dcache((void *)((STUDIO_HALF *)msx_hw_studio_vols)[i].buf, 0x900);
        os_writeback_dcache((void *)((STUDIO_HALF *)msx_hw_studio_vols)[i].buf, 0x900);
        ((STUDIO_HALF *)msx_hw_studio_vols)[i + 1].buf = (u32)&((u8 *)((STUDIO_HALF *)msx_hw_studio_vols)[i].buf)[0x480];
    }
    os_writeback_dcache((STUDIO_HALF *)msx_hw_studio_vols, voice_rate_factor_h * 16);
    {
        f32 t = (f32)freq / 60.0f / 192.0f + 0.5f;
        voice_cycle_count_w = (u32)t;
    }
    voice_disp_countdown_w = voice_cycle_count_w;
    mix_tscale_num_w = voice_disp_countdown_w * 192;
    for (i = 0; i < voice_rate_factor_h; i++) {
        msx_hw_studio_head[i] = 0xFF;
        msx_hw_studio_state[i] = 0;
    }
    for (i = 0; i < voice_rate_factor_h; i++) {
        ((F5Ptr32 *)msx_hw_studio_voice_bufs)[i] = (F5Ptr32)(u32)SAL_MALLOC(((SAL_HOOKS_N64 *)(&msx_hw_hooks))[0], active_ctr_limit_h * 8, 0);
        hw_obj_tables_table[i] = (u32)&((u8 *)(((F5Ptr32 *)msx_hw_studio_voice_bufs)[i]))[active_ctr_limit_h * 4];
        for (j = 0; j < active_ctr_limit_h; j++) {
            F5_PTR(F5Ptr32B, ((F5Ptr32 *)msx_hw_studio_voice_bufs)[i])[j] = (F5Ptr32B)(u32)SAL_MALLOC(((SAL_HOOKS_N64 *)(&msx_hw_hooks))[0], voice_rate_factor_h * 0x30, 0);
            F5_PTR(F5Ptr32B, hw_obj_tables_table[i])[j] = (F5Ptr32B)(u32)&F5_PTR_AT(u8, ((F5Ptr32 *)msx_hw_studio_voice_bufs)[i], j)[voice_rate_factor_h * 0x18];
        }
        msx_hw_studio_aux_bufs[i] = (u32)SAL_MALLOC(((SAL_HOOKS_N64 *)(&msx_hw_hooks))[0], 0x68, 0);
        os_inval_dcache((void *)msx_hw_studio_aux_bufs[i], 0x68);
    }
    hwInitStudioVolume(0, 0x7F);
}

/* --- member 1: hwFreeObjTables --- */
/* musyx: hardware.c (hwFreeObjTables, iso:hwFreeObjTables, n64_ijim) */


void hwFreeObjTables(void) {
  u16 i;
  u16 j;
  SAL_FREE(msx_hw_hooks, (void *)msx_hw_obj_tbl);
  for (i = 0; i < voice_rate_factor_h; ++i) {
    SAL_FREE(msx_hw_hooks, (void *)((STUDIO_VOL_N64 *)msx_hw_studio_vols)[i].buf);
    for (j = 0; j < active_ctr_limit_h; ++j) {
      SAL_FREE(msx_hw_hooks, F5_PTR_AT(void, ((F5Ptr32 *)msx_hw_studio_voice_bufs)[i], j));
    }
    SAL_FREE(msx_hw_hooks, F5_PTR(void, ((F5Ptr32 *)msx_hw_studio_voice_bufs)[i]));
    SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_aux_bufs[i]);
  }
  SAL_FREE(msx_hw_hooks, (STUDIO_VOL_N64 *)msx_hw_studio_vols);
}


/* --- member 2: hwInitStudioVolume --- */
/* musyx: hardware.c (hwInitStudioVolume) */
/* @rodata_f32 0x46fffe00=kRodata_hwInitStudioVolume_32767_f32 */


void hwInitStudioVolume(u8 studio, u8 val) {
    u8 *p = msx_hw_studio_state;
    msx_hw_cb_mask[studio] = 0;
    msx_hw_cb_rem_mask[studio] = 0;
    if (val != 0) {
        p[studio] = 2;
    } else {
        p[studio] = 1;
    }
    mem_zero_dcache(((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2].buf, 0x480);
    os_writeback_dcache(((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2].buf, 0x480);
    mem_zero_dcache(((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2 + 1].buf, 0x480);
    os_writeback_dcache(((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2 + 1].buf, 0x480);
    mem_zero_dcache((u8 *)msx_hw_studio_aux_bufs[studio] + 8, 0x60);
    os_writeback_dcache((u8 *)msx_hw_studio_aux_bufs[studio] + 8, 0x60);
    ((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2].vol = ((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2 + 1].vol = (s16)(hwPitchLookup((s32)val << 16) * F5_S16_MAX_F);
}

/* --- member 3: hwAdvanceVoicePos --- */
/* @rodata_f64 0x3f30000000000000=kRodata_hw_voice_advance_pos_loop_wrap_0p000244140625_f64 0x41f0000000000000=kRodata_hw_voice_advance_pos_loop_wrap_two32_f64,kRodata_hw_voice_advance_pos_loop_wrap_two32_f64_b,kHwAdvanceVoicePos_TwoPow32,kRodata_hw_voice_advance_pos_loop_wrap_two32_f64_c,kRodata_hw_voice_advance_pos_loop_wrap_two32_f64_d,kRodata_hw_voice_advance_pos_loop_wrap_two32_f64_e,kRodata_hw_voice_advance_pos_loop_wrap_two32_f64_f */

void hwAdvanceVoicePos(HW_VOICE *v, u16 step) {
    f64 adv = (f64)(v->pitch * step) * 0.000244140625;

    if (v->loopLength != 0 && (v->keyOn != 0 || v->loopMode == 0)) {
        if ((f64)(v->loopStart + v->loopLength) >= hwTruncF64(v->pos)) {
            f64 end = (f64)(v->loopStart + v->loopLength);
            f64 pos = v->pos;
            if (pos + adv < end) {
                v->pos = pos + adv;
                return;
            }
            adv -= end - pos;
            adv -= hwTruncF64(adv / (f64)v->loopLength) * (f64)v->loopLength;
            v->pos = (f64)v->loopStart + adv;
            return;
        }
    }
    if (v->pos + adv >= (f64)v->length) {
        v->pos = (f64)(v->length - 1);
    } else {
        v->pos += adv;
    }
}

/* --- member 4: hwBuildVoiceSubRec --- */
/* @rodata_f64 0x41e0000000000000=kRodata_hw_voice_subrecord_build_two31_f64,kHwBuildVoiceSubRec_TwoPow31 0x40f0000000000000=kRodata_hw_voice_subrecord_build_65536_f64 */


void hwBuildVoiceSubRec(u16 idx, u8 ch) {
    u32 src[16];
    u32 len[16];
    u32 padLen[16];
    u8 active;
    u32 posInt;
    u32 smpCount;
    u32 loopEnd;
    s32 loopModeOff;
    u32 loopStartOff;
    u8 src1_lo;
    u8 src2_lo;
    HW_VOICE *hv;
    VOICE_SUB *sub;

    {
        msx_hw_cur_buf_ptr += 0x50;
        hv = &((HW_VOICE *)obj_rec_tbl_pp)[idx];
        sub = &((VOICE_REC *)voice_rec_tbl_pp)[*((u16 *)active_ctr_ptr_pp)].sub[((VOICE_REC *)voice_rec_tbl_pp)[*((u16 *)active_ctr_ptr_pp)].cnt];
        msx_hw_cur_buf_aligned = (u32)(dcache_create_dirty_range((void *)msx_hw_cur_buf_aligned, (void *)msx_hw_cur_buf_ptr));
    }
    smpCount = ((u32)hv->pitch * 0xC0U + 0xFFFU) >> 12;
    src2_lo = 0;
    src1_lo = 0;
    smpCount += 6;
    posInt = (u32)hwTruncF64(hv->pos);
    loopEnd = hv->loopStart + hv->loopLength;
    active = 2;
    if (hv->loopLength != 0 && (hv->keyOn != 0 || hv->loopMode == 0) && posInt <= loopEnd) {
        if (posInt + smpCount > loopEnd) {
            if (posInt <= hv->loopStart) {
                src[0] = posInt;
                len[0] = (hv->loopStart - posInt) + hv->loopLength;
                len[1] = 0;
                loopStartOff = 0;
                loopModeOff = hv->loopStart - posInt;
            } else {
                u32 rem = loopEnd - posInt;
                u32 need = smpCount - rem;
                u32 ls = hv->loopStart;
                u32 offInLoop;
                if (hv->loopLength < need) {
                    offInLoop = posInt - ls;
                    goto lbl_full;
                } else {
                    offInLoop = posInt - ls;
                    if (need >= offInLoop) {
                    lbl_full:
                        src[0] = hv->loopStart;
                        len[0] = hv->loopLength;
                        len[1] = 0;
                        loopStartOff = offInLoop;
                        loopModeOff = 0;
                    } else {
                        src[0] = posInt;
                        len[0] = rem;
                        src[1] = hv->loopStart;
                        len[1] = need - 6;
                        loopStartOff = 0;
                        loopModeOff = 0;
                    }
                }
            }
        } else {
            loopStartOff = 0;
            loopModeOff = -1;
            src[0] = posInt;
            len[0] = smpCount - 6;
            len[1] = 0;
        }
    } else if (posInt + smpCount >= hv->length) {
        src[0] = posInt;
        len[0] = (hv->length - posInt) + 0x20;
        len[1] = 0;
        loopStartOff = 0;
        loopModeOff = -2;
        active = 0;
    } else {
        loopStartOff = 0;
        loopModeOff = -1;
        src[0] = posInt;
        len[0] = smpCount - 6;
        len[1] = 0;
    }
    padLen[0] = len[0] + 6;
    if (len[1] != 0) {
        padLen[1] = len[1] + 6;
    }
    if (hv->flags & 1) {
        switch (hv->compType) {
        case SND_COMP_ADPCM:
            if (len[1] != 0) {
                src2_lo = src[1] & 0x3F;
                hwFetchStreamSegments(&sub->src1_addr, (F5_PTR_LOAD(&hv->addr, u8)) + ((src[1] >> 6) * 0x28 + 0x100), ((((padLen[1] + (src2_lo & 0x1F) + 0x1F) >> 5) + (src2_lo >> 5) + 1) >> 1) * 0x28, (F5_PTR_LOAD(&hv->addr, u8)) + 0x100);
                sub->src1_lo = src2_lo;
                src2_lo &= 0x1F;
                sub->src1_seg_cnt = (padLen[1] + src2_lo + 0x1F) >> 5;
            } else {
                sub->src1_addr = 0;
                sub->src1_seg_cnt = 0;
            }
            src1_lo = src[0] & 0x3F;
            hwFetchStreamSegments(&sub->src0_addr, (F5_PTR_LOAD(&hv->addr, u8)) + ((src[0] >> 6) * 0x28 + 0x100), ((((padLen[0] + (src1_lo & 0x1F) + 0x1F) >> 5) + (src1_lo >> 5) + 1) >> 1) * 0x28, (F5_PTR_LOAD(&hv->addr, u8)) + 0x100);
            sub->samp_u.samp_addr = hwAllocSampleBlock((F5_PTR_LOAD(&hv->addr, u8)));
            goto lbl_case3_tail;
        case SND_COMP_PCM16:
            if (len[1] != 0) {
                src2_lo = src[1] & 3;
                hwFetchStreamSegments(&sub->src1_addr, (F5_PTR_LOAD(&hv->addr, u8)) + ((src[1] & 0xFFFC) << 1), ((src2_lo + padLen[1] + 3) & 0xFFFC) << 1, (F5_PTR_LOAD(&hv->addr, u8)));
                sub->samp_u.s.pad_len1 = padLen[1];
                sub->src1_lo = src2_lo;
            } else {
                sub->src1_addr = 0;
                sub->samp_u.s.pad_len1 = 0;
            }
            src1_lo = src[0] & 3;
            hwFetchStreamSegments(&sub->src0_addr, (F5_PTR_LOAD(&hv->addr, u8)) + ((src[0] & 0xFFFC) << 1), ((src1_lo + padLen[0] + 3) & 0xFFFC) << 1, (F5_PTR_LOAD(&hv->addr, u8)));
            goto lbl_case0_tail;
        }
    } else {
        switch (hv->compType) {
        case SND_COMP_ADPCM:
            if (len[1] != 0) {
                {
                    u32 w30;
                    u32 h38;
                    src2_lo = src[1] & 0x3F;
                    w30 = (u32)((F5_PTR_LOAD(&hv->addr, u8)) + ((src[1] >> 6) * 0x28 + 0x100));
                    h38 = ((((padLen[1] + (src2_lo & 0x1F) + 0x1F) >> 5) + (src2_lo >> 5) + 1) >> 1) * 0x28;
                    sub->src1_seg2_len = 0;
                    sub->src1_lo = src2_lo;
                    sub->src1_addr = w30;
                    sub->src1_len = h38;
                }
                src2_lo &= 0x1F;
                sub->src1_seg_cnt = (padLen[1] + src2_lo + 0x1F) >> 5;
            } else {
                sub->src1_addr = 0;
                sub->src1_seg_cnt = 0;
            }
            {
                u32 w24;
                u32 h2c;
                src1_lo = src[0] & 0x3F;
                w24 = (u32)((F5_PTR_LOAD(&hv->addr, u8)) + ((src[0] >> 6) * 0x28 + 0x100));
                h2c = ((((padLen[0] + (src1_lo & 0x1F) + 0x1F) >> 5) + (src1_lo >> 5) + 1) >> 1) * 0x28;
                sub->src0_seg2_len = 0;
                sub->src0_addr = w24;
                sub->src0_len = h2c;
                sub->samp_u.samp_addr = (u32)hv->addr;
            }
        lbl_case3_tail:
            sub->src0_lo = src1_lo;
            src1_lo &= 0x1F;
            sub->src0_seg_cnt = (padLen[0] + src1_lo + 0x1F) >> 5;
            break;
        case SND_COMP_PCM16:
            if (len[1] != 0) {
                u32 sz;
                u32 w30;
                src2_lo = src[1] & 3;
                sub->src1_seg2_len = 0;
                w30 = (u32)((F5_PTR_LOAD(&hv->addr, u8)) + ((src[1] & 0xFFFC) << 1));
                sz = ((src2_lo + padLen[1] + 3) & 0xFFFC) << 1;
                sub->src1_addr = w30;
                sub->src1_len = sz;
                sub->samp_u.s.pad_len1 = padLen[1];
                sub->src1_lo = src2_lo;
            } else {
                sub->src1_addr = 0;
                sub->samp_u.s.pad_len1 = 0;
            }
            {
                u32 sz;
                u32 w24;
                src1_lo = src[0] & 3;
                sub->src0_seg2_len = 0;
                w24 = (u32)((F5_PTR_LOAD(&hv->addr, u8)) + ((src[0] & 0xFFFC) << 1));
                sz = ((src1_lo + padLen[0] + 3) & 0xFFFC) << 1;
                sub->src0_addr = w24;
                sub->src0_len = sz;
            }
        lbl_case0_tail:
            {
                u16 h40 = padLen[0];
                sub->src0_seg_cnt = 0;
                sub->src0_lo = src1_lo;
                sub->samp_u.s.pad_len0 = h40;
            }
            break;
        }
    }
    sub->loop_off = loopStartOff;
    if (loopModeOff == -1) {
        sub->seg_end0 = 0x4000;
    } else if (loopModeOff == -2) {
        u32 v = src1_lo + (u16)len[0];
        u32 v2;
        sub->seg_end0 = v;
        v2 = src1_lo + (u16)len[0] - 0x20;
        sub->seg_end1 = v2;
    } else {
        u32 v = src1_lo + (u16)len[0];
        sub->seg_end0 = v;
        if (sub->src1_addr != 0) {
            sub->seg_end1 = (src2_lo + (u16)loopModeOff) | 0x8000;
        } else {
            sub->seg_end1 = src1_lo + (u16)loopModeOff;
        }
    }
    hv->channel = ch;
    hwStepVoiceAdsr(hv, 0xC0, &active);
    if (hv->active == 1) {
        s32 val = (s32)(hv->new[0] * hv->curLevel);
        s32 val2, v2, v3;
        sub->vol[0] = val << 16;
        val2 = (s32)(hv->new[1] * hv->curLevel);
        sub->vol[1] = val2 << 16;
        v2 = (s32)(hv->new[2] * hv->curLevel);
        sub->vol[2] = v2 << 16;
        v3 = (s32)(hv->new[3] * hv->curLevel);
        hv->old[0] = val;
        hv->old[1] = val2;
        hv->old[2] = v2;
        sub->delta[3] = 0;
        sub->delta[2] = 0;
        sub->delta[1] = 0;
        sub->delta[0] = 0;
        hv->old[3] = v3;
        sub->vol[3] = v3 << 16;
    } else {
        s32 o0, o1, o2, o3;
        s32 n0, n1, n2, n3;
        o0 = hv->old[0] << 16;
        sub->vol[0] = o0;
        o1 = hv->old[1] << 16;
        sub->vol[1] = o1;
        o2 = hv->old[2] << 16;
        sub->vol[2] = o2;
        o3 = hv->old[3] << 16;
        sub->vol[3] = o3;
        n0 = (s32)(hv->new[0] * hv->curLevel);
        sub->delta[0] = ((n0 << 16) - o0) / 0xC0;
        n1 = (s32)(hv->new[1] * hv->curLevel);
        sub->delta[1] = ((n1 << 16) - o1) / 0xC0;
        n2 = (s32)(hv->new[2] * hv->curLevel);
        sub->delta[2] = ((n2 << 16) - o2) / 0xC0;
        n3 = (s32)(hv->new[3] * hv->curLevel);
        hv->old[0] = n0;
        hv->old[1] = n1;
        hv->old[2] = n2;
        hv->old[3] = n3;
        sub->delta[3] = ((n3 << 16) - o3) / 0xC0;
    }
    sub->pitch = hv->pitch;
    sub->pos_frac = (u16)(u32)((hv->pos - hwTruncF64(hv->pos)) * 65536.0);
    sub->phase_step = (hv->pitch << 4) * padLen[0] + sub->pos_frac;
    sub->studio_buf = 0;
    ((VOICE_REC *)voice_rec_tbl_pp)[*((u16 *)active_ctr_ptr_pp)].cnt++;
    hwAdvanceVoicePos(hv, 0xC0);
    if ((hv->active = active) == 0) {
        HW_VOICE *p = &((HW_VOICE *)obj_rec_tbl_pp)[(u8)idx];
        if (p->studio != 0xFF) {
            if (p->next_in_studio != 0xFF) {
                ((HW_VOICE *)obj_rec_tbl_pp)[p->next_in_studio].prev_in_studio = p->prev_in_studio;
            }
            if (p->prev_in_studio != 0xFF) {
                ((HW_VOICE *)obj_rec_tbl_pp)[p->prev_in_studio].next_in_studio = p->next_in_studio;
            } else {
                msx_hw_studio_head[p->studio] = p->next_in_studio;
            }
            p->studio = 0xFF;
        }
    }
}

/* --- member 5: hwBuildStudioMixCmd --- */
/* @rodata_f32 0x477fff00=kRodata_hw_mixer_cmd_build_for_studio_65535_f32 0x4f000000=kHwBuildStudioMixCmd_UintToFloatBias,kRodata_hw_mixer_cmd_build_for_studio_two31_f32 0x3f3538ef=kRodata_hw_mixer_cmd_build_for_studio_0p7079_f32 */


void *hwBuildStudioMixCmd(u8 studio) {
    MIX_CMD_N64 *cmd;
    MIX_CFG_N64 *cfg;
    u8 i;
    s16 a;
    u16 b;
    s32 val;

    if (msx_hw_cb_mask[studio] != 0) {
        cmd = F5_PTR_IDX_LOAD(msx_hw_studio_voice_bufs[salFrame][studio], *((u16 *)active_ctr_ptr_pp), MIX_CMD_N64);
        for (i = 0; i < voice_rate_factor_h; i++) {
            if ((msx_hw_cb_mask[studio] >> i) & 1) {
                cfg = (MIX_CFG_N64 *)msx_hw_cb_tab[studio][i];
                a = (u16)(hwPitchLookup((s32)cfg->volL << 16) * F5_U16_MAX_F);
                b = (u16)(hwPitchLookup((s32)cfg->volR << 16) * F5_U16_MAX_F);
                val = a * 2;
                cmd->volL = val;
                cmd->volL2 = val;
                cmd->volR = val;
                cmd->volB = (s16)((f32)b * 0.7079f) * 2;
                if (cfg->useIIR == 1) {
                    cmd->coeff[0] = cfg->coeff[0];
                    cmd->coeff[1] = cfg->coeff[1];
                    cmd->coeff[2] = cfg->coeff[2];
                    cmd->coeff[3] = cfg->coeff[3];
                } else {
                    cmd->coeff[3] = 0;
                    cmd->coeff[2] = 0;
                    cmd->coeff[1] = 0;
                    cmd->coeff[0] = 0;
                }
                cmd->buf = (u32)(((STUDIO_HALF *)msx_hw_studio_vols)[(cfg->volB << 1) + (salAuxFrame ^ 1)].buf);
            }
            cmd++;
        }
        os_writeback_dcache(F5_PTR_IDX_LOAD(msx_hw_studio_voice_bufs[salFrame][studio], *((u16 *)active_ctr_ptr_pp), MIX_CMD_N64), voice_rate_factor_h * sizeof(MIX_CMD_N64));
        return F5_PTR_IDX_LOAD(msx_hw_studio_voice_bufs[salFrame][studio], *((u16 *)active_ctr_ptr_pp), MIX_CMD_N64);
    }
    return 0;
}

/* --- member 6: hwBuildMixerRecords --- */


void hwBuildMixerRecords(u32 outBuf) {
    u32 studio_mask[16];
    u16 s;
    u32 masterStudio = 0;
    u32 lastStudio = 0xFF;
    u32 flags;
    u8 v;

    for (s = 0; s < voice_rate_factor_h; s++) {
        if (msx_hw_studio_state[s] != 0) {
            lastStudio = s;
        }
        studio_mask[s] = 0;
    }
    for (s = 0; s < voice_obj_count_h; s++) {
        HW_VOICE *hv = &((HW_VOICE *)obj_rec_tbl_pp)[s];
        if (hv->mask_studio != 0xFF) {
            studio_mask[hv->mask_studio] |= 1 << hv->channel;
            hv->mask_studio = 0xFF;
        }
    }
    flags = 0;
    if (lastStudio != 0xFF) {
        v = 0;
        s = 0;
        do {
            if (msx_hw_studio_state[s] != 0) {
                ((VOICE_REC *)voice_rec_tbl_pp)[*((u16 *)active_ctr_ptr_pp)].cnt = 0;
                if (msx_hw_studio_state[s] == 2) {
                    flags = (u16)(flags | (1 << (s * 2 + salAuxFrame)));
                }
                {
                    u8 idx = msx_hw_studio_head[s];
                    while (idx != 0xFF) {
                        u8 next = ((HW_VOICE *)obj_rec_tbl_pp)[idx].next_in_studio;
                        if (((HW_VOICE *)obj_rec_tbl_pp)[idx].active != 0) {
                            hwBuildVoiceSubRec(idx, v);
                            v++;
                        }
                        idx = next;
                    }
                }
                if (s != lastStudio) {
                    hwSealStudioRec(0, (void *)msx_hw_studio_vols, studio_mask[s], (u8)s, 0, hwBuildStudioMixCmd((u8)s), msx_hw_cb_mask[s], (void *)msx_hw_studio_aux_bufs[s], ((u8 *)msx_hw_cb_rem_mask)[s]);
                    ((u8 *)msx_hw_cb_rem_mask)[s] = 0;
                } else {
                    masterStudio = s;
                }
            }
            s++;
        } while (s <= lastStudio);
    } else {
        masterStudio = 0;
    }
    hwSealStudioRec(outBuf, (void *)msx_hw_studio_vols, studio_mask[masterStudio], (u8)masterStudio, flags, hwBuildStudioMixCmd((u8)masterStudio), msx_hw_cb_mask[masterStudio], (void *)msx_hw_studio_aux_bufs[masterStudio], ((u8 *)msx_hw_cb_rem_mask)[masterStudio]);
    ((u8 *)msx_hw_cb_rem_mask)[masterStudio] = 0;
    salAuxFrame ^= 1;
}

/* --- member 7: hwSyncVoicePos --- */
/* musyx: hardware.c (hwSyncVoicePos) */


void hwSyncVoicePos(void) {
    s32 i;
    for (i = 0; i < voice_obj_count_h; i++) {
        if (((HW_VOICE *)obj_rec_tbl_pp)[i].active) {
            f64 d = ((HW_VOICE *)obj_rec_tbl_pp)[i].pos;
            f64 lim = kHwSyncVoicePos_TwoPow31;
            s32 r;
            ((HW_VOICE *)obj_rec_tbl_pp)[i].startOff = ((HW_VOICE *)obj_rec_tbl_pp)[i].curOff;
            if (!(d >= lim)) {
                r = (s32)d;
            } else {
                r = (s32)(d - lim) | (1U << 31);
            }
            ((HW_VOICE *)obj_rec_tbl_pp)[i].curOff = r;
        }
    }
}

/* --- member 8: hwMixerUpdate --- */
/* musyx: hardware.c (hwMixerUpdate) */


#define STEP_ONE() \
    idx = pos++; \
    if (cast_walk_enable_latch != 0 && --voice_disp_countdown_w == 0) { \
        voice_disp_countdown_w = voice_cycle_count_w; \
        seqHandle(); \
        synthHandle(); \
    } \
    hwBuildMixerRecords((void *)audio_voice_dma_buffer_ptrs[idx]); \
    cnt++;

void hwMixerUpdate(void) {
    s32 mask;
    u16 end_pos;
    u16 pos;
    u16 cnt;
    u16 idx;

    if (mixer_pre_update_cb_pp != 0) {
        SAL_CALL_VOID_CB(mixer_pre_update_cb_pp);
    }
    hwIRQEnterCritical();
    mask = os_disable_interrupts();
    end_pos = ((msx_hw_ai_buf_idx == 0) ? audio_voice_count_h : msx_hw_ai_buf_idx) - 1;
    os_enable_interrupts(mask);
    if (mix_stopped_sentinel_h != INVALID_IDX_U16) {
        hwWaitRspDone();
        hwResetDmaQueue();
        if (mixer_post_update_cb_pp != 0) {
            SAL_CALL_VOID_CB(mixer_post_update_cb_pp);
        }
        hwTickSampleCache();
        hwSelectVoiceBuf(salFrame);
        if (mix_stopped_sentinel_h != end_pos) {
            cnt = 0;
            hwSyncVoicePos();
            if (mix_stopped_sentinel_h < end_pos) {
                pos = mix_stopped_sentinel_h;
                while (pos < end_pos && cnt < per_tick_audio_budget_h) {
                    STEP_ONE();
                }
            } else {
                pos = mix_stopped_sentinel_h;
                while (pos < audio_voice_count_h && cnt < per_tick_audio_budget_h) {
                    STEP_ONE();
                }
                pos = 0;
                while (pos < end_pos && cnt < per_tick_audio_budget_h) {
                    STEP_ONE();
                }
            }
            hwStartSampleDma();
            mix_stopped_sentinel_h = pos;
            voice_slots_left_h -= cnt;
        }
        hwStreamFlushVoices();
        hwSelectVoiceRecBuf(salFrame ^ 1);
        hwYieldWait();
        hwStartRSPTask();
        salFrame ^= 1;
        if (cast_walk_enable_latch != 0) {
            hwStreamUpdate();
        }
    } else {
        mix_stopped_sentinel_h = end_pos;
    }
    hwIRQLeaveCritical();
}

/* --- member 9: hwRegisterMixerUpdate --- */
/* musyx: hardware.c (hwRegisterMixerUpdate) */


void hwRegisterMixerUpdate(void) {
    mix_stopped_sentinel_h = INVALID_IDX_U16;
    mixer_post_update_cb_pp = 0;
    mixer_pre_update_cb_pp = 0;
    SAL_REGISTER_MIXER(hw_register_mixer_ptr_value, &hwMixerUpdate);
}

/* --- member 10: hwFrameDone --- */
/* musyx: hardware.c (hwFrameDone, iso:hwFrameDone, n64_ijim) */


void hwFrameDone(void) {
  (*(volatile s16 *)(&voice_slots_left_h)) = audio_voice_count_h;
  while ((*(volatile s16 *)(&voice_slots_left_h)) > 0) {
#ifdef PC_PORT
    /* PC_PORT: On N64 hardware interrupts preempt this spin-wait so the MusyX mixer
     * thread decrements voice_slots_left_h to 0; on PC's cooperative fiber scheduler,
     * yield explicitly until the mixer thread drains the remaining voice slots. */
    extern void osYieldThread(void);
    osYieldThread();
#endif
  }
  SAL_FRAME_CB(msx_hw_hooks, hwMixerUpdate);
}


/* --- member 11: hwResetVoice --- */
/* musyx: hardware.c (hwResetVoice) */

void hwResetVoice(u16 voiceSlotIdx, u16 resetParamWord) {
    s32 voiceSlotIdxMasked;
    void *voiceRecBasePtr;

    voiceSlotIdxMasked = voiceSlotIdx & 0xFFFF;
    voiceRecBasePtr = obj_rec_tbl_pp + (voiceSlotIdxMasked * 0x60);
    if ((((HW_VOICE *)voiceRecBasePtr)->active) != 0) {
        ((HW_VOICE *)voiceRecBasePtr)->mask_studio = (u8)(((HW_VOICE *)voiceRecBasePtr)->studio);
        hwRemoveVoiceFromStudio(voiceSlotIdxMasked & 0xFF);
    }
    ((HW_VOICE *)voiceRecBasePtr)->flags = resetParamWord;
    ((HW_VOICE *)voiceRecBasePtr)->active = 0U;
    ((HW_VOICE *)voiceRecBasePtr)->pitch = 0x1000;
    ((HW_VOICE *)voiceRecBasePtr)->keyOn = 1;
    ((HW_VOICE *)voiceRecBasePtr)->old[0] = 0;
    ((HW_VOICE *)voiceRecBasePtr)->old[1] = 0;
    ((HW_VOICE *)voiceRecBasePtr)->old[2] = 0;
    ((HW_VOICE *)voiceRecBasePtr)->old[3] = 0;
    ((HW_VOICE *)voiceRecBasePtr)->new[0] = 0;
    ((HW_VOICE *)voiceRecBasePtr)->new[1] = 0;
    ((HW_VOICE *)voiceRecBasePtr)->new[2] = 0;
    ((HW_VOICE *)voiceRecBasePtr)->new[3] = 0;
}

/* --- member 12: hwActivateVoice --- */
/* musyx: hardware.c (hwActivateVoice) */

void hwActivateVoice(u32 slot_record_idx)
{
  HW_VOICE_N64 *voice;
  u32 maskedSlotIdx;
  maskedSlotIdx = slot_record_idx & 0xffff;
  voice = &((HW_VOICE_N64 *)obj_rec_tbl_pp)[maskedSlotIdx];
  hwInitVoiceAdsr(&((HW_VOICE_N64 *)obj_rec_tbl_pp)[slot_record_idx & 0xffff]);
  voice->active = 1;
  return;
}

/* --- member 13: hwAddVoiceToStudio --- */
/* musyx: hardware.c (hwAddVoiceToStudio, iso:hwAddVoiceToStudio, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


void hwAddVoiceToStudio(u8 v, u8 studio) {
  HW_VOICE_N64 *vp = &((HW_VOICE_N64 *)obj_rec_tbl_pp)[v];
  if (vp->studio == 0xFF) {
    vp->studio = studio;
    vp->next_in_studio = msx_hw_studio_head[vp->studio];
    if (vp->next_in_studio != 0xFF) {
      ((HW_VOICE_N64 *)obj_rec_tbl_pp)[vp->next_in_studio].prev_in_studio = v;
    }
    msx_hw_studio_head[vp->studio] = v;
    vp->prev_in_studio = 0xFF;
  }
}


/* --- member 14: hwRemoveVoiceFromStudio --- */
/* musyx: hardware.c (hwRemoveVoiceFromStudio, iso:hwRemoveVoiceFromStudio, n64_ijim) */


void hwRemoveVoiceFromStudio(u8 v) {
  HW_VOICE_N64 *vp = &((HW_VOICE_N64 *)obj_rec_tbl_pp)[v];
  if (vp->studio != 0xFF) {
    if (vp->next_in_studio != 0xFF) {
      ((HW_VOICE_N64 *)obj_rec_tbl_pp)[vp->next_in_studio].prev_in_studio = vp->prev_in_studio;
    }
    if (vp->prev_in_studio != 0xFF) {
      ((HW_VOICE_N64 *)obj_rec_tbl_pp)[vp->prev_in_studio].next_in_studio = vp->next_in_studio;
    } else {
      msx_hw_studio_head[vp->studio] = vp->next_in_studio;
    }
    vp->studio = 0xFF;
  }
}


/* --- member 15: hwSetStudioVolume --- */
/* musyx: hardware.c (hwSetStudioVolume) */
/* @rodata_f32 0x46fffe00=kRodata_hwSetStudioVolume_32767_f32 */


void hwSetStudioVolume(u8 studio, u8 val) {
    if (msx_hw_studio_state[studio] == 2) {
        if (val == 0) {
            msx_hw_studio_state[studio] = 1;
            return;
        }
        ((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2].vol = ((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2 + 1].vol = (s32)(hwPitchLookup((s32)val << 16) * F5_S16_MAX_F);
    } else if (val != 0) {
        msx_hw_studio_state[studio] = 2;
        ((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2].vol = ((STUDIO_HALF *)msx_hw_studio_vols)[studio * 2 + 1].vol = (s32)(hwPitchLookup((s32)val << 16) * F5_S16_MAX_F);
    }
}

/* --- member 16: hwDeactivateStudio --- */
/* musyx: hardware.c (hwDeactivateStudio) */


void hwDeactivateStudio(u32 studio_idx_byte)
{
  ((u8 *)msx_hw_studio_state)[studio_idx_byte & 0xff] = 0;
  return;
}

/* --- member 17: hwAddStudioCallback --- */
/* musyx: hardware.c (hwAddStudioCallback, iso:hwAddStudioCallback, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


u32 hwAddStudioCallback(u8 studio, void *cb) {
  u8 i;
  for (i = 0; i < voice_rate_factor_h && ((msx_hw_cb_mask[studio] >> i) & 1); ++i) {
  }
  if (i != voice_rate_factor_h) {
    msx_hw_cb_tab[studio][i] = (u32)cb;
    msx_hw_cb_mask[studio] |= (1 << i);
    return 1;
  }
  return 0;
}


/* --- member 18: hwRemoveStudioCallback --- */
/* musyx: hardware.c (hwRemoveStudioCallback, iso:hwRemoveStudioCallback, n64_ijim) */


u32 hwRemoveStudioCallback(u8 studio, void *cb) {
  u8 i;
  for (i = 0; i < voice_rate_factor_h; ++i) {
    if (((msx_hw_cb_mask[studio] >> i) & 1) && msx_hw_cb_tab[studio][i] == cb) {
      msx_hw_cb_mask[studio] &= ~(1 << i);
      ((u8 *)msx_hw_cb_rem_mask)[studio] |= (1 << i);
      return 1;
    }
  }
  return 0;
}

