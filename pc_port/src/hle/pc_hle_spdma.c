/* pc_hle_spdma.c — SP DMA service for the PC port (spDmaGbi lane).
 *
 * Class (§L): unserviced device-DMA register writes. The matched
 * __osSpRawStartDma (pi_dma_read_write_issue_if_idle) writes
 * SP_MEM_ADDR/SP_DRAM_ADDR then kicks RD_LEN (+8 = DRAM->SPmem) or
 * WR_LEN (+0xC = SPmem->DRAM) with len-1, and osSpTaskLoad spins on
 * __osSpDeviceBusy. In the mirror nothing consumed the len cells, so
 * the OSTask header never reached DMEM+0xFC0, ucode_boot never reached
 * IMEM, and RT64's ensure_gbi() could never select a GBI (DL walks=0).
 *
 * Why not poller-only servicing: the guest issues up to three SP DMAs
 * back-to-back (task header, ucode_boot, game custom DMEM block) with
 * fire-and-forget register writes; a 200us poller observes only the
 * last write of each burst (measured). Hardware serializes via the
 * DMA-busy bits the guest polls before issuing. The faithful host
 * equivalent is synchronous servicing at the issuer: pc_port_boot
 * links with --wrap=pi_dma_read_write_issue_if_idle (CMake), so after
 * the real issuer writes the registers the DMA is performed here,
 * before the issuer returns -- exactly the completion the guest's
 * busy-spin then observes. The boot poller keeps calling
 * pc_spdma_service_pending() as a backstop for any direct register
 * pokes that bypass the issuer.
 *
 * Byte order: raw copy. Hardware SP DMA is byte-transparent and both
 * the RDRAM mirror and the DMEM/IMEM mirrors use this port's swap32
 * (host-native guest-value) representation -- the same one RT64 loads
 * DL words with (native w0 loads in rt64_interpreter.cpp). SP mem
 * decode: bit12 of SP_MEM_ADDR set = IMEM, clear = DMEM, offset =
 * addr & 0xFFF (osSpTaskLoad uses 0x04000FC0 / 0x04001000; the game
 * custom loader uses 0x04000000).
 */
#define _GNU_SOURCE
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "pc_guestmem.h"
#include "pc_config.h"

#define REG32(va) (*(volatile uint32_t *)(uintptr_t)(va))
#define SP_MEM_ADDR 0xA4040000u
#define SP_DRAM_ADDR 0xA4040004u
#define SP_RD_LEN 0xA4040008u
#define SP_WR_LEN 0xA404000Cu
#define SP_STATUS 0xA4040010u
#define DMEM_VA_BASE 0x44000000u /* phys 0x04000000 */
#define IMEM_VA_BASE 0x44100000u /* phys 0x04100000 */

static pthread_mutex_t s_lock = PTHREAD_MUTEX_INITIALIZER;
static unsigned s_rd, s_wr, s_refused;

/* OSTask header snapshots (spDmaGbi): every task-modifying load DMAs
 * its OSTask to DMEM+0xFC0, but audio (MusyX) and gfx loads alternate
 * through the same window, so DMEM+0xFC0 at DL-submit time usually
 * holds the *audio* header. Snapshot each distinct (type, ucode,
 * ucode_data) triple at DMA time so the gfx side can try them all.
 * Ring of the last 8 distinct triples, newest last. */
#define SPDMAGBI_SNAP_MAX 8
static uint32_t s_snap[SPDMAGBI_SNAP_MAX][3];
static unsigned s_snap_n;

int pc_spdma_task_snapshot(int idx, uint32_t *type, uint32_t *text,
                           uint32_t *data)
{
    pthread_mutex_lock(&s_lock);
    int ok = idx >= 0 && (unsigned)idx < s_snap_n;
    if (ok) {
        *type = s_snap[idx][0];
        *text = s_snap[idx][1];
        *data = s_snap[idx][2];
    }
    pthread_mutex_unlock(&s_lock);
    return ok ? 1 : 0;
}

unsigned pc_spdma_rd_count(void) { return s_rd; }
unsigned pc_spdma_wr_count(void) { return s_wr; }
unsigned pc_spdma_refused_count(void) { return s_refused; }

/* --- [ws1Audio] MusyX RSP audio task (OSTask type 2) native HLE ---------
 *
 * Retail contract (Tier-1 bodies, rom_match/rom_build/src/matching/):
 *  - hwStartRSPTask (musyx/runtime/hardware_dsp.c:157-175): builds
 *    msx_hw_ostask{type=2, ucode=msx_hw_ucode (0x1000 B), ucode_data
 *    0x800 B, data_ptr=voice_rec_tbl_pp, data_size=cnt} and launches it
 *    via SAL_START_TASK(hooks.startTask). ai_done_rsp_task_launch_loop
 *    (main/gfx/vi_fb_mode.c:529-541) osSpTaskLoad/StartGo's it.
 *  - pc_port previously never executed the MusyX ucode: __wrap_
 *    __osSpSetStatus only submitted type-1 (gfx) tasks to RT64 and
 *    posted SP-done (tab[4]) for everything else. The CPU-side guest
 *    mixer (hwMixerUpdate -> hwBuildMixerRecords, hardware_studio.c:
 *    690-877) builds VOICE_REC records in DRAM, but the samples were
 *    only ever mixed by the RSP microcode -- which never ran -- so the
 *    AI ring buffers (zeroed by hwDaemonThread, hardware_cache.c:36-39)
 *    stayed silent forever.
 *  - Record layout (include/musyx_types.h:1415-1430 VOICE_REC, :1028-1051
 *    VOICE_SUB, stride 2600 = 0xA28 as allocated at hardware_dsp.c:263):
 *    per record cnt subs, out_buf = 0x300 B AI buffer (192 stereo
 *    frames); per sub vol[4]/delta[4] Q16 ramps (hardware_studio.c:
 *    548-589: vol = level<<16, delta = per-sample ramp over 0xC0),
 *    pitch (ratio pitch/4096 output samples, :357 smpCount), pos_frac
 *    Q16 source fraction (:591), src0/src1 segment pointers built by
 *    hwBuildVoiceSubRec (:424-527): compType 0 = PCM16 (src byte addr
 *    = sample<<1, src*_lo = sample&3, seg_cnt=0), compType 3 =
 *    ADPCM (40 B frames at +0x100 header, src*_lo = sample&0x3F,
 *    seg_cnt>0).
 *
 * This HLE translates that contract natively at type-2 StartGo:
 * master records (out_buf!=0) mix subs into out_buf in AI word law
 * (host u32, L=(w>>16), R=w&0xFFFF -- same law the interactive sink
 * reads). ADPCM subs and studio-buffer passes are counted and
 * reported (IJIM_MUSYX_TRACE=1); PCM16 subs (incl. src1 loop segment)
 * are fully mixed. Env IJIM_MUSYX_HLE=0 disables (pre-ws1Audio
 * behaviour: completion post only). Guest-invisible otherwise: the
 * guest CPU never reads AI buffer contents back (AI HW drains them),
 * and records are read-only here. */
#include <stdlib.h>
#define MSX_REC_BYTES 2600u
#define MSX_SUB_BYTES 80u
#define MSX_SUBS_MAX 32u
#define MSX_FRAMES 192u /* 0xC0 samples per record / 0x300 B AI buffer */
static unsigned s_msx_tasks, s_msx_recs, s_msx_subs, s_msx_pcm_subs,
    s_msx_adpcm_subs, s_msx_studio_subs, s_msx_nonzero_frames,
    s_msx_out_frames, s_msx_refused, s_msx_volnz;
static int32_t s_msx_maxabs;

static const uint8_t *msx_ptr(uint32_t p)
{
    if (p == 0)
        return NULL;
    if (p >= 0x40000000u)
        return (const uint8_t *)(uintptr_t)p;
    return (const uint8_t *)(uintptr_t)(0x80000000u | (p & 0x1FFFFFFFu));
}
static uint32_t msx_u32(const uint8_t *b, unsigned off)
{
    uint32_t v;
    memcpy(&v, b + off, 4);
    return v;
}
static uint16_t msx_u16(const uint8_t *b, unsigned off)
{
    uint16_t v;
    memcpy(&v, b + off, 2);
    return v;
}

/* PCM16 source sample with src0->src1 segment concatenation. */
static int32_t msx_pcm_sample(const uint8_t *src0, uint32_t n0, uint32_t lo0,
                              const uint8_t *src1, uint32_t n1, uint32_t lo1,
                              uint32_t idx)
{
    if (src0 != NULL && idx < n0) {
        int16_t v;
        memcpy(&v, src0 + (size_t)(idx + lo0) * 2u, 2);
        return v;
    }
    if (src1 != NULL) {
        uint32_t j = idx - n0 + lo1;
        if (idx >= n0 && j < n1) {
            int16_t v;
            memcpy(&v, src1 + (size_t)j * 2u, 2);
            return v;
        }
    }
    return 0;
}

int pc_spdma_exec_audio_task(uint32_t data_ptr, uint32_t data_size)
{
    static int enabled = -1, trace = -1;
    const uint8_t *tbl;
    uint32_t nrec, r;
    if (enabled < 0) {
        const char *e = getenv("IJIM_MUSYX_HLE");
        enabled = (e && e[0] == '0') ? 0 : 1;
    }
    if (trace < 0) {
        const char *e = getenv("IJIM_MUSYX_TRACE");
        trace = (e && e[0] == '1') ? 1 : 0;
    }
    if (!enabled)
        return 0;
    tbl = msx_ptr(data_ptr);
    nrec = data_size;
    if (tbl == NULL || nrec == 0 || nrec > 64u) {
        s_msx_refused++;
        if (trace)
            fprintf(stderr, "[musyx-hle] REFUSED data_ptr=0x%08x data_size=%u\n",
                    data_ptr, data_size);
        return 0;
    }
    s_msx_tasks++;
    for (r = 0; r < nrec; r++) {
        const uint8_t *rec = tbl + (size_t)r * MSX_REC_BYTES;
        uint32_t cnt = msx_u16(rec, 0);
        uint32_t out_buf = msx_u32(rec, 32);
        s_msx_recs++;
        if (cnt > MSX_SUBS_MAX)
            cnt = MSX_SUBS_MAX;
        {
            static int64_t accL[MSX_FRAMES], accR[MSX_FRAMES];
            uint32_t j, i;
            int have_out = out_buf != 0;
            if (have_out) {
                memset(accL, 0, sizeof(accL));
                memset(accR, 0, sizeof(accR));
            }
            for (j = 0; j < cnt; j++) {
                const uint8_t *sub = rec + 40u + j * MSX_SUB_BYTES;
                uint32_t vol0 = msx_u32(sub, 0), vol1 = msx_u32(sub, 4);
                uint32_t d0 = msx_u32(sub, 16), d1 = msx_u32(sub, 20);
                uint32_t pitch = msx_u16(sub, 34);
                uint32_t pos_frac = msx_u16(sub, 32);
                uint32_t src0 = msx_u32(sub, 36), src0seg2 = msx_u32(sub, 40);
                uint32_t src0len = msx_u16(sub, 44);
                uint32_t src1 = msx_u32(sub, 48);
                uint32_t src1len = msx_u16(sub, 56);
                uint32_t segcnt0 = sub[60];
                uint32_t lo0 = sub[62], lo1 = sub[63];
                uint32_t studio_buf = msx_u32(sub, 68);
                uint32_t samp = msx_u32(sub, 64);
                s_msx_subs++;
                if (trace && s_msx_subs <= 60u && j < 4u)
                    fprintf(stderr,
                            "[musyx-hle] task=%u rec=%u cnt=%u out=0x%08x sub=%u pitch=%u posfrac=%u segcnt0=%u src0=0x%08x len0=%u src1=0x%08x len1=%u lo=%u/%u studio=0x%08x samp=0x%08x vol=%d,%d,%d,%d\n",
                            s_msx_tasks, r, cnt, out_buf, j, pitch, pos_frac,
                            segcnt0, src0, src0len, src1, src1len, lo0, lo1,
                            studio_buf, samp,
                            (int)vol0, (int)vol1,
                            (int)msx_u32(sub, 8),
                            (int)msx_u32(sub, 12));
                if (studio_buf != 0) {
                    /* sub carries a studio-buffer send (hwSealStudioRec
                     * sets the first/last sub's studio_buf); the RSP
                     * mixes those into per-studio buffers consumed by
                     * the master record. Counted; direct-voice mixing
                     * below covers master subs (studio_buf==0 as set
                     * by hwBuildVoiceSubRec:593). */
                    s_msx_studio_subs++;
                    continue;
                }
                if (vol0 != 0 || vol1 != 0 || d0 != 0 || d1 != 0)
                    s_msx_volnz++;
                if (segcnt0 != 0) {
                    /* compType 3 ADPCM (hwBuildVoiceSubRec case 3):
                     * counted, not yet decoded (see FINDINGS residual:
                     * no CPU-side frame law in rom_match; in the stub
                     * leg these subs carry vol/delta==0 anyway). */
                    s_msx_adpcm_subs++;
                    continue;
                }
                if (pitch == 0 || (vol0 == 0 && vol1 == 0 && d0 == 0 && d1 == 0))
                    continue;
                {
                    const uint8_t *s0 = msx_ptr(src0);
                    const uint8_t *s1 = msx_ptr(src1);
                    uint32_t n0 = src0len / 2u, n1 = src1len / 2u;
                    uint32_t pos = pos_frac; /* Q16 source position */
                    uint32_t step = pitch << 4; /* pitch/4096 in Q16 */
                    if (s0 == NULL && s1 == NULL)
                        continue;
                    (void)src0seg2;
                    s_msx_pcm_subs++;
                    for (i = 0; i < MSX_FRAMES; i++) {
                        uint32_t idx = pos >> 16;
                        uint32_t frac = pos & 0xFFFFu;
                        int32_t a = msx_pcm_sample(s0, n0, lo0, s1, n1, lo1, idx);
                        int32_t b = msx_pcm_sample(s0, n0, lo0, s1, n1, lo1, idx + 1u);
                        int32_t v = a + (int32_t)(((int64_t)(b - a) * (int64_t)frac) >> 16);
                        /* Channel order (hwSetVolume, hw_init.c:732-734):
                         * outR at voice+0x3c = new[0] -> sub vol[0];
                         * outL at voice+0x3e = new[1] -> sub vol[1].
                         * Gain domain: vol = (s16 Q15 gain x level) << 16
                         * (hardware_studio.c:551) = real_gain x 2^31, so
                         * the sample product shifts >>31 (>>16 saturated
                         * every frame in the first PCMPROOF dump). */
                        int32_t gR = (int32_t)(vol0 + d0 * i);
                        int32_t gL = (int32_t)(vol1 + d1 * i);
                        if (have_out) {
                            accL[i] += (int64_t)v * gL >> 31;
                            accR[i] += (int64_t)v * gR >> 31;
                        }
                        pos += step;
                    }
                }
            }
            if (have_out) {
                uint8_t *dst = (uint8_t *)msx_ptr(out_buf);
                if (dst != NULL) {
                    /* first nonzero buffer: dump 32 frames as PCM proof */
                    static int dumped;
                    if (!dumped && (accL[0] != 0 || accL[17] != 0 || accR[17] != 0)) {
                        unsigned di;
                        dumped = 1;
                        fprintf(stderr, "[musyx-hle] PCMPROOF task=%u out=0x%08x frames:", s_msx_tasks, out_buf);
                        for (di = 0; di < 32u; di++) {
                            int64_t l = accL[di], rr = accR[di];
                            if (l > 32767) l = 32767; else if (l < -32768) l = -32768;
                            if (rr > 32767) rr = 32767; else if (rr < -32768) rr = -32768;
                            fprintf(stderr, " %d/%d", (int)(int16_t)l, (int)(int16_t)rr);
                        }
                        fprintf(stderr, "\n");
                    }
                    for (i = 0; i < MSX_FRAMES; i++) {
                        int64_t l = accL[i], rr = accR[i];
                        uint32_t w;
                        if (l > 32767) l = 32767; else if (l < -32768) l = -32768;
                        if (rr > 32767) rr = 32767; else if (rr < -32768) rr = -32768;
                        w = ((uint32_t)(uint16_t)(int16_t)l << 16) |
                            (uint32_t)(uint16_t)(int16_t)rr;
                        memcpy(dst + (size_t)i * 4u, &w, 4);
                        s_msx_out_frames++;
                        if (l != 0 || rr != 0) {
                            int32_t a1 = l < 0 ? (int32_t)-l : (int32_t)l;
                            int32_t a2 = rr < 0 ? (int32_t)-rr : (int32_t)rr;
                            if (a1 > s_msx_maxabs) s_msx_maxabs = a1;
                            if (a2 > s_msx_maxabs) s_msx_maxabs = a2;
                            s_msx_nonzero_frames++;
                        }
                    }
                }
            }
        }
    }
    if (trace && (s_msx_tasks <= 20u || (s_msx_tasks % 500u) == 0u))
        fprintf(stderr,
                "[musyx-hle] tasks=%u recs=%u subs=%u pcm=%u adpcm(skip)=%u studio(skip)=%u volnz=%u nonzero_frames=%u/%u maxabs=%d refused=%u\n",
                s_msx_tasks, s_msx_recs, s_msx_subs, s_msx_pcm_subs,
                s_msx_adpcm_subs, s_msx_studio_subs, s_msx_volnz, s_msx_nonzero_frames,
                s_msx_out_frames, (int)s_msx_maxabs, s_msx_refused);
    return 1;
}
unsigned pc_spdma_musyx_nonzero_frames(void) { return s_msx_nonzero_frames; }
unsigned pc_spdma_musyx_stats(unsigned kind)
{
    switch (kind) {
    case 0: return s_msx_tasks;
    case 1: return s_msx_subs;
    case 2: return s_msx_pcm_subs;
    case 3: return s_msx_adpcm_subs;
    case 4: return s_msx_studio_subs;
    default: return s_msx_refused;
    }
}

/* Service every pending SP DMA kick (both len registers). */
void pc_spdma_service_pending(void)
{
    pthread_mutex_lock(&s_lock);
    for (int sdir = 0; sdir < 2; sdir++) {
        uint32_t lenreg_va = sdir == 0 ? SP_RD_LEN : SP_WR_LEN;
        uint32_t lenreg = REG32(lenreg_va);
        if (lenreg == 0)
            continue;
        uint32_t spmem = REG32(SP_MEM_ADDR);
        uint32_t dram_raw = REG32(SP_DRAM_ADDR);
        uint32_t len = (lenreg & 0xFFFu) + 1;
        uint32_t sp_off = spmem & 0xFFFu;
        int is_imem = (spmem & 0x1000u) != 0;
        uint32_t win_va = (is_imem ? IMEM_VA_BASE : DMEM_VA_BASE) + sp_off;
        /* PI destination law (boot_main PI service): KUSEG verbatim,
         * else KSEG0 phys; osVirtualToPhysical returns identity VA
         * for main-segment buffers, phys for KSEG0. */
        uint32_t dram_va = ((dram_raw >= 0x1F800000u && dram_raw < 0x30000000u) ||
                            (dram_raw >= 0x40000000u && dram_raw < 0x80000000u))
                               ? dram_raw
                               : 0x80000000u + (dram_raw & 0x1FFFFFFFu);
        uint64_t dram_limit = (dram_va >= 0x80000000u) ? 0xA0000000ull
                            : (dram_va >= 0x40000000u) ? 0x80000000ull
                                                       : 0x30000000ull;
        int ok = dram_raw != 0xFFFFFFFFu &&
                 (uint64_t)sp_off + len <= 0x1000u &&
                 (uint64_t)dram_va + len <= dram_limit;
        unsigned n = (sdir == 0 ? s_rd : s_wr) + 1;
        if (!ok) {
            s_refused++;
            fprintf(stderr,
                    "[spdma] REFUSED #%u dir=%s spmem=0x%08x dram_raw=0x%08x len=%u (out of SP window/mirror)\n",
                    n, sdir == 0 ? "rd" : "wr", spmem, dram_raw, len);
        } else {
            uint8_t *spp = (uint8_t *)pc_guest_ptr(win_va);
            uint8_t *drp = (uint8_t *)pc_guest_ptr(dram_va);
            if (sdir == 0)
                memcpy(spp, drp, len); /* DRAM -> DMEM/IMEM */
            else
                memcpy(drp, spp, len); /* DMEM/IMEM -> DRAM */
            if (n <= 5 || n % 200 == 0)
                if (pc_verbose()) fprintf(stderr,
                        "[spdma] #%u dir=%s %s+0x%x dram=0x%08x len=%u\n",
                        n, sdir == 0 ? "rd" : "wr",
                        is_imem ? "IMEM" : "DMEM", sp_off, dram_raw, len);
            if (sdir == 0 && !is_imem && sp_off == 0xFC0u && len >= 0x20u) {
                uint32_t tw[8];
                memcpy(tw, spp, sizeof(tw));
                /* snapshot (type@0, ucode@16, ucode_data@24) */
                int dup = 0;
                for (unsigned i = 0; i < s_snap_n; i++)
                    if (s_snap[i][0] == tw[0] && s_snap[i][1] == tw[4] &&
                        s_snap[i][2] == tw[6])
                        dup = 1;
                if (!dup) {
                    if (s_snap_n < SPDMAGBI_SNAP_MAX) {
                        s_snap[s_snap_n][0] = tw[0];
                        s_snap[s_snap_n][1] = tw[4];
                        s_snap[s_snap_n][2] = tw[6];
                        s_snap_n++;
                    } else {
                        memmove(&s_snap[0], &s_snap[1],
                                sizeof(s_snap) - sizeof(s_snap[0]));
                        s_snap[SPDMAGBI_SNAP_MAX - 1][0] = tw[0];
                        s_snap[SPDMAGBI_SNAP_MAX - 1][1] = tw[4];
                        s_snap[SPDMAGBI_SNAP_MAX - 1][2] = tw[6];
                    }
                }
                if (n <= 5 || !dup)
                    if (pc_verbose()) fprintf(stderr,
                            "[spdma] OSTask @DMEM+0xFC0: type=0x%x flags=0x%x ucode_boot=0x%x boot_size=0x%x ucode=0x%x ucode_size=0x%x ucode_data=0x%x data_size=0x%x%s\n",
                            tw[0], tw[1], tw[2], tw[3], tw[4], tw[5], tw[6], tw[7],
                            dup ? "" : " [snapshot]");
            }
        }
        if (sdir == 0) s_rd = n; else s_wr = n;
        REG32(lenreg_va) = 0;
        REG32(SP_STATUS) &= ~0x1Cu; /* DMA-busy bits: release guest spin */
    }
    pthread_mutex_unlock(&s_lock);
}

/* The linker --wrap entry point lives in boot_main.c (compiled only
 * into pc_port_boot): the substrate archive is also linked into
 * pc_port_smoke, which has no pi_dma issuer to wrap. It calls
 * pc_spdma_service_pending() after the real issue returns. */
