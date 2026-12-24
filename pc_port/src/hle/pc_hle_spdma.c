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
#define SP_MEM_ADDR             0xA4040000u
#define SP_DRAM_ADDR            0xA4040004u
#define SP_RD_LEN               0xA4040008u
#define SP_WR_LEN               0xA404000Cu
#define SP_STATUS               0xA4040010u
#define DMEM_VA_BASE            0x44000000u /* phys 0x04000000 */
#define IMEM_VA_BASE            0x44100000u /* phys 0x04100000 */
#define SP_MEM_OFFSET_MASK      0x0FFFu
#define SP_MEM_IMEM_BIT         0x1000u
#define SP_MEM_WINDOW_SIZE      0x1000u
#define SP_OSTASK_DMEM_OFF      0x0FC0u
#define SP_OSTASK_MIN_BYTES     0x0020u
#define SP_STATUS_BUSY_MASK     0x001Cu
#define PC_HOST_STACK_BASE      0x1F800000u
#define PC_HOST_STACK_END       0x30000000u
#define PC_KUSEG_BASE_VA        0x40000000u
#define PC_KSEG0_BASE_VA        0x80000000u
#define PC_KSEG1_BASE_VA        0xA0000000u
#define PC_KSEG_PHYS_MASK       0x1FFFFFFFu
#define PC_RDRAM_8MB_LIMIT      0x00800000u
#define PC_INVALID_ADDR_U32     0xFFFFFFFFu
#define MSX_Q15_ROUND           0x4000
#define MSX_RESTART_IDX_MASK    0x7FFFu
#define MSX_RESTART_ABS_FLAG    0x8000u

typedef enum PcSpDmaDir {
    PC_SP_DMA_READ  = 0,
    PC_SP_DMA_WRITE = 1
} PcSpDmaDir;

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

unsigned pc_spdma_rd_count(void) {
    return s_rd;
}
unsigned pc_spdma_wr_count(void) {
    return s_wr;
}
unsigned pc_spdma_refused_count(void) {
    return s_refused;
}

/* --- [ws1Audio] MusyX v2 RSP audio task (OSTask type 2) native HLE ------
 *
 * Complete native implementation of the MusyX v2 RSP audio microcode
 * matching Factor 5's retail VOICE_REC / VOICE_SUB / STUDIO_OBJ_N64 /
 * STUDIO_HALF contract (decomp/include/musyx_types.h, hardware_studio.c,
 * hardware_dsp.c, hardware_cache.c) and the MusyX v2 math specification:
 *   - Per-record state load/save (base_vol[4], subframe_740_last4[4],
 *     last_sample[32][4], aux_buf[4][4]) with 3% DC-offset decay.
 *   - Full voice stage: 4-bit MusyX ADPCM (BE16 codebook + 40-byte frame
 *     pairs, 8-tap predictor residuals) and PCM16, 4-tap polyphase
 *     RESAMPLE_LUT[64*4], end_point/restart_point loop handling, and
 *     4-channel Q16 envelope ramp mixing into L/R/cc0/e50 subframes.
 *   - Optional studio-to-studio sends (mixer_cmd / cb_mask) and delay+FIR4
 *     reverb/SFX stage (studio_obj_h / STUDIO_OBJ_N64).
 *   - Studio L/R/cc0 writeback + final interleave_stage_v2 studio mixdown
 *     and Dolby Pro Logic surround fold (ptr_1c) into the 0x300 B AI stereo
 *     output buffer (host u32 words: (L << 16) | R).
 *
 * Endianness law in pc_port:
 *   - CPU-authored structs (VOICE_REC, VOICE_SUB, STUDIO_OBJ_N64,
 *     STUDIO_HALF, MIX_CMD_N64): host little-endian.
 *   - RSP-private scratch/state/studio/reverb buffers: only zeroed by CPU,
 *     exclusively read/written by this HLE -> host little-endian int16_t.
 *   - ROM-DMA'd ADPCM codebook (adpcm_table_ptr, 128x s16) & ADPCM frames
 *     (40 B chunks from sound/samp): big-endian bytes (decoded as BE16).
 *   - PCM16 voices: CPU-decoded streams (GSM speech in RAM) are host-LE.
 *
 * Env:
 *   IJIM_MUSYX_HLE=0        disables HLE (completion post only).
 *   IJIM_MUSYX_TRACE=1      periodic stats + first PCMPROOF dump.
 *   IJIM_MUSYX_DUMP_RAW=<p> optional diagnostic raw S16LE stereo PCM dump. */
#include <stdlib.h>

#define MSX_REC_BYTES       2600u
#define MSX_SUB_BYTES       80u
#define MSX_SUBS_MAX        32u
#define MSX_FRAMES          192u /* 0xC0 samples per subframe / 0x300 B AI buf */
#define MSX_SAMPLE_BUF_SIZE 512u /* 0x200 samples per voice decode window */

static const int16_t kMsxResampleLut[64 * 4] = {
    (int16_t)0x0c39, (int16_t)0x66ad, (int16_t)0x0d46, (int16_t)0xffdf,
    (int16_t)0x0b39, (int16_t)0x6696, (int16_t)0x0e5f, (int16_t)0xffd8,
    (int16_t)0x0a44, (int16_t)0x6669, (int16_t)0x0f83, (int16_t)0xffd0,
    (int16_t)0x095a, (int16_t)0x6626, (int16_t)0x10b4, (int16_t)0xffc8,
    (int16_t)0x087d, (int16_t)0x65cd, (int16_t)0x11f0, (int16_t)0xffbf,
    (int16_t)0x07ab, (int16_t)0x655e, (int16_t)0x1338, (int16_t)0xffb6,
    (int16_t)0x06e4, (int16_t)0x64d9, (int16_t)0x148c, (int16_t)0xffac,
    (int16_t)0x0628, (int16_t)0x643f, (int16_t)0x15eb, (int16_t)0xffa1,
    (int16_t)0x0577, (int16_t)0x638f, (int16_t)0x1756, (int16_t)0xff96,
    (int16_t)0x04d1, (int16_t)0x62cb, (int16_t)0x18cb, (int16_t)0xff8a,
    (int16_t)0x0435, (int16_t)0x61f3, (int16_t)0x1a4c, (int16_t)0xff7e,
    (int16_t)0x03a4, (int16_t)0x6106, (int16_t)0x1bd7, (int16_t)0xff71,
    (int16_t)0x031c, (int16_t)0x6007, (int16_t)0x1d6c, (int16_t)0xff64,
    (int16_t)0x029f, (int16_t)0x5ef5, (int16_t)0x1f0b, (int16_t)0xff56,
    (int16_t)0x022a, (int16_t)0x5dd0, (int16_t)0x20b3, (int16_t)0xff48,
    (int16_t)0x01be, (int16_t)0x5c9a, (int16_t)0x2264, (int16_t)0xff3a,
    (int16_t)0x015b, (int16_t)0x5b53, (int16_t)0x241e, (int16_t)0xff2c,
    (int16_t)0x0101, (int16_t)0x59fc, (int16_t)0x25e0, (int16_t)0xff1e,
    (int16_t)0x00ae, (int16_t)0x5896, (int16_t)0x27a9, (int16_t)0xff10,
    (int16_t)0x0063, (int16_t)0x5720, (int16_t)0x297a, (int16_t)0xff02,
    (int16_t)0x001f, (int16_t)0x559d, (int16_t)0x2b50, (int16_t)0xfef4,
    (int16_t)0xffe2, (int16_t)0x540d, (int16_t)0x2d2c, (int16_t)0xfee8,
    (int16_t)0xffac, (int16_t)0x5270, (int16_t)0x2f0d, (int16_t)0xfedb,
    (int16_t)0xff7c, (int16_t)0x50c7, (int16_t)0x30f3, (int16_t)0xfed0,
    (int16_t)0xff53, (int16_t)0x4f14, (int16_t)0x32dc, (int16_t)0xfec6,
    (int16_t)0xff2e, (int16_t)0x4d57, (int16_t)0x34c8, (int16_t)0xfebd,
    (int16_t)0xff0f, (int16_t)0x4b91, (int16_t)0x36b6, (int16_t)0xfeb6,
    (int16_t)0xfef5, (int16_t)0x49c2, (int16_t)0x38a5, (int16_t)0xfeb0,
    (int16_t)0xfedf, (int16_t)0x47ed, (int16_t)0x3a95, (int16_t)0xfeac,
    (int16_t)0xfece, (int16_t)0x4611, (int16_t)0x3c85, (int16_t)0xfeab,
    (int16_t)0xfec0, (int16_t)0x4430, (int16_t)0x3e74, (int16_t)0xfeac,
    (int16_t)0xfeb6, (int16_t)0x424a, (int16_t)0x4060, (int16_t)0xfeaf,
    (int16_t)0xfeaf, (int16_t)0x4060, (int16_t)0x424a, (int16_t)0xfeb6,
    (int16_t)0xfeac, (int16_t)0x3e74, (int16_t)0x4430, (int16_t)0xfec0,
    (int16_t)0xfeab, (int16_t)0x3c85, (int16_t)0x4611, (int16_t)0xfece,
    (int16_t)0xfeac, (int16_t)0x3a95, (int16_t)0x47ed, (int16_t)0xfedf,
    (int16_t)0xfeb0, (int16_t)0x38a5, (int16_t)0x49c2, (int16_t)0xfef5,
    (int16_t)0xfeb6, (int16_t)0x36b6, (int16_t)0x4b91, (int16_t)0xff0f,
    (int16_t)0xfebd, (int16_t)0x34c8, (int16_t)0x4d57, (int16_t)0xff2e,
    (int16_t)0xfec6, (int16_t)0x32dc, (int16_t)0x4f14, (int16_t)0xff53,
    (int16_t)0xfed0, (int16_t)0x30f3, (int16_t)0x50c7, (int16_t)0xff7c,
    (int16_t)0xfedb, (int16_t)0x2f0d, (int16_t)0x5270, (int16_t)0xffac,
    (int16_t)0xfee8, (int16_t)0x2d2c, (int16_t)0x540d, (int16_t)0xffe2,
    (int16_t)0xfef4, (int16_t)0x2b50, (int16_t)0x559d, (int16_t)0x001f,
    (int16_t)0xff02, (int16_t)0x297a, (int16_t)0x5720, (int16_t)0x0063,
    (int16_t)0xff10, (int16_t)0x27a9, (int16_t)0x5896, (int16_t)0x00ae,
    (int16_t)0xff1e, (int16_t)0x25e0, (int16_t)0x59fc, (int16_t)0x0101,
    (int16_t)0xff2c, (int16_t)0x241e, (int16_t)0x5b53, (int16_t)0x015b,
    (int16_t)0xff3a, (int16_t)0x2264, (int16_t)0x5c9a, (int16_t)0x01be,
    (int16_t)0xff48, (int16_t)0x20b3, (int16_t)0x5dd0, (int16_t)0x022a,
    (int16_t)0xff56, (int16_t)0x1f0b, (int16_t)0x5ef5, (int16_t)0x029f,
    (int16_t)0xff64, (int16_t)0x1d6c, (int16_t)0x6007, (int16_t)0x031c,
    (int16_t)0xff71, (int16_t)0x1bd7, (int16_t)0x6106, (int16_t)0x03a4,
    (int16_t)0xff7e, (int16_t)0x1a4c, (int16_t)0x61f3, (int16_t)0x0435,
    (int16_t)0xff8a, (int16_t)0x18cb, (int16_t)0x62cb, (int16_t)0x04d1,
    (int16_t)0xff96, (int16_t)0x1756, (int16_t)0x638f, (int16_t)0x0577,
    (int16_t)0xffa1, (int16_t)0x15eb, (int16_t)0x643f, (int16_t)0x0628,
    (int16_t)0xffac, (int16_t)0x148c, (int16_t)0x64d9, (int16_t)0x06e4,
    (int16_t)0xffb6, (int16_t)0x1338, (int16_t)0x655e, (int16_t)0x07ab,
    (int16_t)0xffbf, (int16_t)0x11f0, (int16_t)0x65cd, (int16_t)0x087d,
    (int16_t)0xffc8, (int16_t)0x10b4, (int16_t)0x6626, (int16_t)0x095a,
    (int16_t)0xffd0, (int16_t)0x0f83, (int16_t)0x6669, (int16_t)0x0a44,
    (int16_t)0xffd8, (int16_t)0x0e5f, (int16_t)0x6696, (int16_t)0x0b39,
    (int16_t)0xffdf, (int16_t)0x0d46, (int16_t)0x66ad, (int16_t)0x0c39
};

typedef struct {
    int16_t left[MSX_FRAMES];
    int16_t right[MSX_FRAMES];
    int16_t cc0[MSX_FRAMES];
    int16_t e50[MSX_FRAMES];
    int32_t base_vol[4];
    int16_t subframe_740_last4[4];
} msx_state_t;

static unsigned s_msx_tasks, s_msx_recs, s_msx_subs, s_msx_pcm_subs,
    s_msx_adpcm_subs, s_msx_studio_subs, s_msx_sfx_recs, s_msx_cmd_recs,
    s_msx_nonzero_frames, s_msx_out_frames, s_msx_refused, s_msx_volnz;
static int32_t s_msx_maxabs;

static inline int16_t msx_clamp_s16(int32_t sample)
{
    if (sample < -32768) {
        return -32768;
    }
    if (sample > 32767) {
        return 32767;
    }
    return (int16_t)sample;
}

static uint8_t *msx_ptr(uint32_t guest_addr)
{
    if (guest_addr == 0)
        return NULL;
    if (guest_addr >= PC_KUSEG_BASE_VA && guest_addr < PC_KSEG1_BASE_VA)
        return (uint8_t *)pc_guest_ptr(guest_addr);
    if (guest_addr < PC_RDRAM_8MB_LIMIT)
        return (uint8_t *)pc_guest_ptr(PC_KSEG0_BASE_VA | guest_addr);
    return NULL;
}

static inline uint32_t msx_u32(const uint8_t *buf, unsigned off)
{
    uint32_t val;
    memcpy(&val, buf + off, 4);
    return val;
}

static inline uint16_t msx_u16(const uint8_t *buf, unsigned off)
{
    uint16_t val;
    memcpy(&val, buf + off, 2);
    return val;
}

static inline int16_t msx_s16(const uint8_t *buf, unsigned off)
{
    int16_t val;
    memcpy(&val, buf + off, 2);
    return val;
}

static inline void msx_put_s16(uint8_t *buf, unsigned off, int16_t val)
{
    memcpy(buf + off, &val, 2);
}

static inline int32_t msx_dot4(const int16_t *lhs, const int16_t *rhs)
{
    int32_t accu = 0;
    for (unsigned i = 0; i < 4u; ++i)
        accu = msx_clamp_s16(accu + (((int32_t)lhs[i] * (int32_t)rhs[i]) >> 15));
    return accu;
}

static inline int32_t msx_rdot(size_t count, const int16_t *lhs, const int16_t *rhs)
{
    int32_t accu = 0;
    rhs += count;
    while (count != 0) {
        accu += (int32_t)(*(lhs++)) * (int32_t)(*(--rhs));
        --count;
    }
    return accu;
}

static inline int16_t msx_adpcm_predict_sample(uint8_t byte, uint8_t mask,
                                             unsigned lshift, unsigned rshift)
{
    int16_t sample = (int16_t)((uint16_t)(byte & mask) << lshift);
    return (int16_t)(sample >> (rshift & 15u));
}

static void msx_adpcm_compute_residuals(int16_t *dst, const int16_t *src,
                                        const int16_t *cb_entry,
                                        const int16_t *last_samples,
                                        size_t count)
{
    const int16_t *const book1 = cb_entry;
    const int16_t *const book2 = cb_entry + 8;
    const int32_t l1 = last_samples[0];
    const int32_t l2 = last_samples[1];
    for (size_t i = 0; i < count; ++i) {
        int32_t accu = (int32_t)((uint32_t)(int32_t)src[i] << 11);
        accu += (int32_t)book1[i] * l1 + (int32_t)book2[i] * l2 +
                msx_rdot(i, book2, src);
        dst[i] = msx_clamp_s16(accu >> 11);
    }
}

static void msx_adpcm_predict_frame(int16_t *dst, const uint8_t *src,
                                    const uint8_t *nibbles, unsigned rshift)
{
    /* ADPCM frame initial samples come raw from big-endian ROM (sound/samp). */
    dst[0] = (int16_t)(((uint16_t)src[0] << 8) | src[1]);
    dst[1] = (int16_t)(((uint16_t)src[2] << 8) | src[3]);
    dst += 2;
    for (unsigned i = 1; i < 16u; ++i) {
        uint8_t byte = nibbles[i];
        *(dst++) = msx_adpcm_predict_sample(byte, 0xf0u, 8u, rshift);
        *(dst++) = msx_adpcm_predict_sample(byte, 0x0fu, 12u, rshift);
    }
}

static void msx_adpcm_decode_frames(int16_t *dst, const uint8_t *src,
                                    size_t src_cap, const int16_t *table,
                                    uint8_t count, uint8_t skip_samples)
{
    int16_t frame[32];
    const uint8_t *const src_end = src + src_cap;
    const uint8_t *nibbles = src + 8;
    int jump_gap = 0;

    if (skip_samples >= 32u) {
        jump_gap = 1;
        nibbles += 16;
        src += 4;
    }

    for (unsigned i = 0; i < count; ++i) {
        if (src + 4 > src_end || nibbles + 16 > src_end) {
            memset(dst, 0, 32u * sizeof(int16_t));
            dst += 32;
            continue;
        }
        uint8_t c2 = nibbles[0];
        /* 8 predictor books x 16 s16 = 128 entries; mask book index safely. */
        const int16_t *book = table + (c2 & 0x70u);
        unsigned rshift = c2 & 0x0fu;

        msx_adpcm_predict_frame(frame, src, nibbles, rshift);

        dst[0] = frame[0];
        dst[1] = frame[1];
        msx_adpcm_compute_residuals(dst +  2, frame +  2, book, dst,      6);
        msx_adpcm_compute_residuals(dst +  8, frame +  8, book, dst +  6, 8);
        msx_adpcm_compute_residuals(dst + 16, frame + 16, book, dst + 14, 8);
        msx_adpcm_compute_residuals(dst + 24, frame + 24, book, dst + 22, 8);

        if (jump_gap) {
            nibbles += 8;
            src += 32;
        }
        jump_gap = !jump_gap;
        nibbles += 16;
        src += 4;
        dst += 32;
    }
}

static void msx_dma_cat8(uint8_t *dst, size_t dst_cap, const uint8_t *catsrc)
{
    uint32_t ptr1  = msx_u32(catsrc, 0);
    uint32_t ptr2  = msx_u32(catsrc, 4);
    uint16_t size1 = msx_u16(catsrc, 8);
    uint16_t size2 = msx_u16(catsrc, 10);
    size_t c1 = size1 > dst_cap ? dst_cap : (size_t)size1;
    const uint8_t *p1 = msx_ptr(ptr1);
    if (p1 && c1)
        memcpy(dst, p1, c1);
    else if (c1)
        memset(dst, 0, c1);

    if (size2 != 0 && c1 < dst_cap) {
        size_t rem = dst_cap - c1;
        size_t c2 = size2 > rem ? rem : (size_t)size2;
        const uint8_t *p2 = msx_ptr(ptr2);
        if (p2 && c2)
            memcpy(dst + c1, p2, c2);
        else if (c2)
            memset(dst + c1, 0, c2);
    }
}

static void msx_dma_cat16_le(int16_t *dst, size_t dst_samples,
                             const uint8_t *catsrc)
{
    uint32_t ptr1  = msx_u32(catsrc, 0);
    uint32_t ptr2  = msx_u32(catsrc, 4);
    uint16_t size1 = msx_u16(catsrc, 8);
    uint16_t size2 = msx_u16(catsrc, 10);
    size_t c1 = (size_t)(size1 >> 1);
    if (c1 > dst_samples) {
        c1 = dst_samples;
    }
    const uint8_t *p1 = msx_ptr(ptr1);
    if (p1 && c1)
        memcpy(dst, p1, c1 * 2u);
    else if (c1)
        memset(dst, 0, c1 * 2u);

    if (size2 != 0 && c1 < dst_samples) {
        size_t rem = dst_samples - c1;
        size_t c2 = (size_t)(size2 >> 1);
        if (c2 > rem) {
            c2 = rem;
        }
        const uint8_t *p2 = msx_ptr(ptr2);
        if (p2 && c2)
            memcpy(dst + c1, p2, c2 * 2u);
        else if (c2)
            memset(dst + c1, 0, c2 * 2u);
    }
}

static void msx_load_samples_pcm16(const uint8_t *sub, int16_t *samples,
                                   unsigned *segbase, unsigned *offset)
{
    uint8_t  u8_3e  = sub[0x3e];
    uint16_t u16_40 = msx_u16(sub, 0x40);
    uint16_t u16_42 = msx_u16(sub, 0x42);
    unsigned count = ((unsigned)u16_40 + (unsigned)u8_3e + 3u) & ~3u;
    if (count > MSX_SAMPLE_BUF_SIZE) {
        count = MSX_SAMPLE_BUF_SIZE;
    }

    *segbase = MSX_SAMPLE_BUF_SIZE - count;
    *offset  = u8_3e;

    msx_dma_cat16_le(samples + *segbase, count, sub + 0x24);
    if (u16_42 != 0 && *segbase > 0)
        msx_dma_cat16_le(samples, *segbase, sub + 0x30);
}

static void msx_load_samples_adpcm(const uint8_t *sub, int16_t *samples,
                                   unsigned *segbase, unsigned *offset)
{
    /* Max 0x200 decoded samples = 16 frames = 8x40 B = 320 B; add margin. */
    uint8_t buffer[512];
    int16_t adpcm_table[128];

    uint8_t u8_3c = sub[0x3c];
    uint8_t u8_3d = sub[0x3d];
    uint8_t u8_3e = sub[0x3e];
    uint8_t u8_3f = sub[0x3f];
    uint32_t adpcm_table_ptr = msx_u32(sub, 0x40);
    const uint8_t *tbl_raw = msx_ptr(adpcm_table_ptr);

    if (tbl_raw) {
        /* ADPCM codebook is DMA'd raw big-endian from ROM (sound/samp). */
        for (unsigned k = 0; k < 128u; ++k)
            adpcm_table[k] = (int16_t)(((uint16_t)tbl_raw[k * 2u] << 8) |
                                       tbl_raw[k * 2u + 1u]);
    } else {
        memset(adpcm_table, 0, sizeof(adpcm_table));
    }

    if (u8_3c > (MSX_SAMPLE_BUF_SIZE >> 5))
        u8_3c = (uint8_t)(MSX_SAMPLE_BUF_SIZE >> 5);
    unsigned count = (unsigned)u8_3c << 5;
    *segbase = MSX_SAMPLE_BUF_SIZE - count;
    *offset  = u8_3e & 0x1fu;

    memset(buffer, 0, sizeof(buffer));
    msx_dma_cat8(buffer, sizeof(buffer), sub + 0x24);
    msx_adpcm_decode_frames(samples + *segbase, buffer, sizeof(buffer),
                            adpcm_table, u8_3c, u8_3e);

    if (u8_3d != 0) {
        uint8_t max_d = (uint8_t)(*segbase >> 5);
        if (u8_3d > max_d) {
            u8_3d = max_d;
        }
        if (u8_3d != 0) {
            memset(buffer, 0, sizeof(buffer));
            msx_dma_cat8(buffer, sizeof(buffer), sub + 0x30);
            msx_adpcm_decode_frames(samples, buffer, sizeof(buffer),
                                    adpcm_table, u8_3d, u8_3f);
        }
    }
}

static void msx_load_base_vol(int32_t *base_vol, const uint8_t *addr)
{
    if (!addr) {
        base_vol[0] = base_vol[1] = base_vol[2] = base_vol[3] = 0;
        return;
    }
    for (unsigned k = 0; k < 4u; ++k) {
        uint16_t hi = msx_u16(addr, k * 2u);
        uint16_t lo = msx_u16(addr, 8u + k * 2u);
        base_vol[k] = (int32_t)(((uint32_t)hi << 16) | (uint32_t)lo);
    }
}

static void msx_save_base_vol(const int32_t *base_vol, uint8_t *addr)
{
    if (!addr) {
        return;
    }
    for (unsigned k = 0; k < 4u; ++k)
        msx_put_s16(addr, k * 2u, (int16_t)((uint32_t)base_vol[k] >> 16));
    for (unsigned k = 0; k < 4u; ++k)
        msx_put_s16(addr, 8u + k * 2u, (int16_t)(base_vol[k] & 0xFFFF));
}

static void msx_update_base_vol(int32_t *base_vol, uint32_t voice_mask,
                                const uint8_t *last_sample_ptr,
                                uint8_t mask_15, const uint8_t *ptr_24)
{
    if (voice_mask != 0 && last_sample_ptr != NULL) {
        uint32_t mask = 1u;
        for (unsigned i = 0; i < MSX_SUBS_MAX; ++i, mask <<= 1) {
            if ((voice_mask & mask) == 0) {
                continue;
            }
            for (unsigned k = 0; k < 4u; ++k)
                base_vol[k] += msx_s16(last_sample_ptr, i * 8u + k * 2u);
        }
    }
    if (mask_15 != 0 && ptr_24 != NULL) {
        uint32_t mask = 1u;
        for (unsigned i = 0; i < 4u; ++i, mask <<= 1) {
            if ((mask_15 & mask) == 0) {
                continue;
            }
            for (unsigned k = 0; k < 4u; ++k)
                base_vol[k] += msx_s16(ptr_24, i * 8u + k * 2u);
        }
    }
    /* Apply 3% DC-offset decay matching MusyX ucode (0xF850 / 0x10000).
     * Divide toward zero rather than arithmetic right shift so small negative
     * residuals (-32..-1) decay all the way to 0 instead of sticking at -32
     * and feeding a permanent DC bias into the reverb circular buffer. */
    for (unsigned k = 0; k < 4u; ++k)
        base_vol[k] = (int32_t)(((int64_t)base_vol[k] * 0x0000f850LL) / 65536LL);
}

static void msx_init_subframes_v2(msx_state_t *st)
{
    int16_t vol_l   = msx_clamp_s16(st->base_vol[0]);
    int16_t vol_r   = msx_clamp_s16(st->base_vol[1]);
    int16_t vol_cc0 = msx_clamp_s16(st->base_vol[2]);
    int16_t vol_e50 = msx_clamp_s16(st->base_vol[3]);
    for (unsigned i = 0; i < MSX_FRAMES; ++i) {
        st->left[i]  = vol_l;
        st->right[i] = vol_r;
        st->cc0[i]   = vol_cc0;
        st->e50[i]   = vol_e50;
    }
}

static inline void msx_mix_sample(int16_t *dst, int16_t sample, int16_t hgain)
{
    *dst = msx_clamp_s16((int32_t)*dst + (((int32_t)sample * (int32_t)hgain + MSX_Q15_ROUND) >> 15));
}

static void msx_mix_subframes(int16_t *dst, const int16_t *src, int16_t hgain)
{
    for (unsigned i = 0; i < MSX_FRAMES; ++i)
        msx_mix_sample(&dst[i], src[i], hgain);
}

static void msx_mix_fir4(int16_t *dst, const int16_t *src, int16_t hgain,
                         const int16_t *hcoeffs)
{
    int32_t h[4];
    for (unsigned k = 0; k < 4u; ++k)
        h[k] = ((int32_t)hgain * (int32_t)hcoeffs[k]) >> 15;
    for (unsigned i = 0; i < MSX_FRAMES; ++i) {
        int32_t val = (h[0] * src[i] + h[1] * src[i + 1] +
                       h[2] * src[i + 2] + h[3] * src[i + 3]) >> 15;
        dst[i] = msx_clamp_s16((int32_t)dst[i] + val);
    }
}

static void msx_mix_voice_samples(msx_state_t *st, const uint8_t *sub,
                                  const int16_t *samples, unsigned segbase,
                                  unsigned offset, uint8_t *last_sample_out)
{
    const uint16_t pitch_q16     = msx_u16(sub, 0x20);
    const uint16_t pitch_shift   = msx_u16(sub, 0x22); /* Q4.12 */
    const uint16_t end_point     = msx_u16(sub, 0x48);
    const uint16_t restart_point = msx_u16(sub, 0x4a);
    const uint16_t u16_4e        = msx_u16(sub, 0x4e);

    int32_t sample_idx  = (int32_t)(segbase + offset + u16_4e);
    int32_t sample_end  = (int32_t)(segbase + end_point);
    int32_t sample_rst  = (int32_t)((restart_point & MSX_RESTART_IDX_MASK) +
                                    (((restart_point & MSX_RESTART_ABS_FLAG) != 0) ? 0u : segbase));

    uint32_t pitch_accu = pitch_q16;
    uint32_t pitch_step = (uint32_t)pitch_shift << 4;

    int32_t env[4], env_step[4];
    for (unsigned k = 0; k < 4u; ++k) {
        env[k]      = (int32_t)msx_u32(sub, k * 4u);
        env_step[k] = (int32_t)msx_u32(sub, 0x10u + k * 4u);
    }
    if (env[0] || env[1] || env[2] || env[3] ||
        env_step[0] || env_step[1] || env_step[2] || env_step[3])
        s_msx_volnz++;

    int16_t *dsts[4] = { st->left, st->right, st->cc0, st->e50 };
    int16_t v4[4] = { 0, 0, 0, 0 };

    for (unsigned i = 0; i < MSX_FRAMES; ++i) {
        const int16_t *lut = kMsxResampleLut + ((pitch_accu & 0xfc00u) >> 8);
        sample_idx += (int32_t)(pitch_accu >> 16);
        pitch_accu = (pitch_accu & 0xffffu) + pitch_step;

        if (sample_idx >= sample_end)
            sample_idx = sample_rst + (sample_idx - sample_end);

        int16_t v = 0;
        if (sample_idx >= 0 && sample_idx + 4 <= (int32_t)MSX_SAMPLE_BUF_SIZE) {
            v = msx_clamp_s16(msx_dot4(samples + sample_idx, lut));
        } else if (sample_idx >= 0 && sample_idx < (int32_t)MSX_SAMPLE_BUF_SIZE) {
            int16_t tmp[4] = { 0, 0, 0, 0 };
            for (int t = 0; t < 4 && sample_idx + t < (int32_t)MSX_SAMPLE_BUF_SIZE; ++t)
                tmp[t] = samples[sample_idx + t];
            v = msx_clamp_s16(msx_dot4(tmp, lut));
        }

        for (unsigned k = 0; k < 4u; ++k) {
            int32_t gain = env[k] >> 16;
            int32_t accu = ((int32_t)v * gain) >> 15;
            v4[k] = msx_clamp_s16(accu);
            dsts[k][i] = msx_clamp_s16(accu + (int32_t)dsts[k][i]);
            env[k] += env_step[k];
        }
    }

    if (last_sample_out) {
        for (unsigned k = 0; k < 4u; ++k)
            msx_put_s16(last_sample_out, k * 2u, v4[k]);
    }
}

static uint32_t msx_voice_stage(msx_state_t *st, const uint8_t *voices,
                                uint8_t *last_sample_base)
{
    /* Empty voice stage when first sub has src0_len == 0 (hwSealStudioRec). */
    if (msx_u16(voices, 0x24u + 8u) == 0)
        return msx_u32(voices, 0x44u);

    uint32_t output_ptr = 0;
    for (unsigned i = 0; i < MSX_SUBS_MAX; ++i) {
        const uint8_t *sub = voices + i * MSX_SUB_BYTES;
        int16_t samples[MSX_SAMPLE_BUF_SIZE];
        unsigned segbase = 0, offset = 0;
        memset(samples, 0, sizeof(samples));
        s_msx_subs++;

        if (sub[0x3c] == 0) {
            s_msx_pcm_subs++;
            msx_load_samples_pcm16(sub, samples, &segbase, &offset);
        } else {
            s_msx_adpcm_subs++;
            msx_load_samples_adpcm(sub, samples, &segbase, &offset);
        }
        msx_mix_voice_samples(st, sub, samples, segbase, offset,
                              last_sample_base ? (last_sample_base + i * 8u) : NULL);

        output_ptr = msx_u32(sub, 0x44u);
        if (output_ptr != 0) {
            s_msx_studio_subs++;
            break;
        }
    }
    return output_ptr;
}

static void msx_sfx_stage_v2(msx_state_t *st, uint32_t sfx_ptr_va, uint16_t idx)
{
    const uint8_t *sfx = msx_ptr(sfx_ptr_va);
    if (!sfx) {
        return;
    }

    uint32_t cbuffer_va     = msx_u32(sfx, 0x00u);
    uint32_t cbuffer_length = msx_u32(sfx, 0x04u);
    uint16_t tap_count      = msx_u16(sfx, 0x08u);
    int16_t  fir4_hgain     = msx_s16(sfx, 0x0au);
    uint16_t sfx_gains[2]   = { msx_u16(sfx, 0x3cu), msx_u16(sfx, 0x3eu) };
    int16_t  fir4_hcoeffs[4];
    for (unsigned k = 0; k < 4u; ++k)
        fir4_hcoeffs[k] = msx_s16(sfx, 0x40u + k * 2u);

    uint8_t *cbuf = msx_ptr(cbuffer_va);
    if (!cbuf || cbuffer_length < MSX_FRAMES)
        return;
    if (tap_count > 8u) {
        tap_count = 8u;
    }
    s_msx_sfx_recs++;

    int16_t buffer[MSX_FRAMES + 4];
    int16_t *subframe = buffer + 4;
    int16_t delayed[MSX_FRAMES];
    memset(subframe, 0, MSX_FRAMES * sizeof(int16_t));

    const uint32_t pos = ((uint32_t)idx * MSX_FRAMES) % cbuffer_length;

    for (unsigned t = 0; t < tap_count; ++t) {
        uint32_t delay = msx_u32(sfx, 0x0cu + t * 4u);
        int16_t  gain  = msx_s16(sfx, 0x2cu + t * 2u);
        int64_t  dpos  = (int64_t)pos - (int64_t)delay;
        while (dpos <= 0)
            dpos += (int64_t)cbuffer_length;
        uint32_t upos = (uint32_t)(dpos % (int64_t)cbuffer_length);
        uint32_t dlen = MSX_FRAMES;
        if (upos + MSX_FRAMES > cbuffer_length) {
            dlen = cbuffer_length - upos;
            memcpy(delayed + dlen, cbuf, (MSX_FRAMES - dlen) * sizeof(int16_t));
        }
        if (dlen > 0)
            memcpy(delayed, cbuf + (size_t)upos * 2u, dlen * sizeof(int16_t));
        msx_mix_subframes(subframe, delayed, gain);
    }

    for (unsigned i = 0; i < MSX_FRAMES; ++i) {
        int16_t sample   = subframe[i];
        int16_t wet_main = (int16_t)(((int64_t)sample * (int64_t)sfx_gains[0]) >> 16);
        int16_t wet_aux  = (int16_t)(((int64_t)sample * (int64_t)sfx_gains[1]) >> 16);
        st->left[i]  = msx_clamp_s16((int32_t)st->left[i]  + wet_main);
        st->right[i] = msx_clamp_s16((int32_t)st->right[i] + wet_main);
        st->cc0[i]   = msx_clamp_s16((int32_t)st->cc0[i]   + wet_aux);
    }

    memcpy(buffer, st->subframe_740_last4, 4u * sizeof(int16_t));
    memcpy(st->subframe_740_last4, subframe + MSX_FRAMES - 4u, 4u * sizeof(int16_t));
    msx_mix_fir4(st->e50, buffer + 1, fir4_hgain, fir4_hcoeffs);

    if (pos + MSX_FRAMES <= cbuffer_length) {
        memcpy(cbuf + (size_t)pos * 2u, st->e50, MSX_FRAMES * sizeof(int16_t));
    } else {
        uint32_t dlen = cbuffer_length - pos;
        memcpy(cbuf + (size_t)pos * 2u, st->e50, dlen * sizeof(int16_t));
        memcpy(cbuf, st->e50 + dlen, (MSX_FRAMES - dlen) * sizeof(int16_t));
    }
}

static void msx_interleave_stage_v2(msx_state_t *st, uint16_t mask_16,
                                    uint32_t ptr_18_va, uint32_t ptr_1c_va,
                                    uint32_t output_va, unsigned task_no)
{
    const uint8_t *src_pairs = msx_ptr(ptr_18_va);
    uint8_t *scratch         = msx_ptr(ptr_1c_va);
    uint8_t *dst             = msx_ptr(output_va);
    int16_t subframe[MSX_FRAMES];
    memset(subframe, 0, sizeof(subframe));

    /* Initialize L/R from the previous surround scratch subframe (+v / -v)
     * matching MusyX v2 RSP interleave_stage_v2: the current studio's L/R
     * planes were already written to out_studio above and are mixed in once
     * via src_pairs[k] below (accumulating onto st->left/right here doubled
     * studio 0 by +6 dB and clipped peaks vs retail/recomp). */
    if (scratch) {
        for (unsigned i = 0; i < MSX_FRAMES; ++i) {
            int16_t v = msx_s16(scratch, i * 2u);
            st->left[i]  = v;
            st->right[i] = msx_clamp_s16(-(int32_t)v);
        }
    } else {
        memset(st->left, 0, sizeof(st->left));
        memset(st->right, 0, sizeof(st->right));
    }

    if (src_pairs) {
        uint16_t mask = 1u;
        for (unsigned k = 0; k < 8u; ++k, mask <<= 1) {
            if ((mask_16 & mask) == 0) {
                continue;
            }
            uint32_t buf_va = msx_u32(src_pairs, k * 8u);
            int16_t  hgain  = msx_s16(src_pairs, k * 8u + 4u);
            const uint8_t *sbuf = msx_ptr(buf_va);
            if (!sbuf) {
                continue;
            }
            for (unsigned i = 0; i < MSX_FRAMES; ++i) {
                msx_mix_sample(&st->left[i],  msx_s16(sbuf, i * 2u),                  hgain);
                msx_mix_sample(&st->right[i], msx_s16(sbuf, 2u * MSX_FRAMES + i * 2u), hgain);
                msx_mix_sample(&subframe[i],  msx_s16(sbuf, 4u * MSX_FRAMES + i * 2u), hgain);
            }
        }
    }

    if (dst) {
        static int dumped = 0;
        static FILE *raw_fp = NULL;
        static int raw_checked = 0;
        if (!raw_checked) {
            raw_checked = 1;
            const char *rp = getenv("IJIM_MUSYX_DUMP_RAW");
            if (rp && rp[0]) {
                raw_fp = fopen(rp, "wb");
            }
        }
        int has_nz = 0;
        int16_t raw_stereo[MSX_FRAMES * 2];
        for (unsigned i = 0; i < MSX_FRAMES; ++i) {
            int16_t l = st->left[i];
            int16_t r = st->right[i];
            uint32_t w = ((uint32_t)(uint16_t)l << 16) | (uint32_t)(uint16_t)r;
            memcpy(dst + (size_t)i * 4u, &w, 4);
            raw_stereo[i * 2u]     = l;
            raw_stereo[i * 2u + 1] = r;
            s_msx_out_frames++;
            if (l != 0 || r != 0) {
                has_nz = 1;
                int32_t abs_l = l < 0 ? -(int32_t)l : (int32_t)l;
                int32_t abs_r = r < 0 ? -(int32_t)r : (int32_t)r;
                if (abs_l > s_msx_maxabs) {
                    s_msx_maxabs = abs_l;
                }
                if (abs_r > s_msx_maxabs) {
                    s_msx_maxabs = abs_r;
                }
                s_msx_nonzero_frames++;
            }
        }
        if (raw_fp)
            fwrite(raw_stereo, sizeof(int16_t), MSX_FRAMES * 2u, raw_fp);
        if (!dumped && has_nz) {
            dumped = 1;
            fprintf(stderr, "[musyx-hle] PCMPROOF task=%u out=0x%08x frames:",
                    task_no, output_va);
            for (unsigned di = 0; di < 32u; ++di)
                fprintf(stderr, " %d/%d", (int)st->left[di], (int)st->right[di]);
            fprintf(stderr, "\n");
        }
    }

    if (scratch)
        memcpy(scratch, subframe, MSX_FRAMES * sizeof(int16_t));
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
        uint16_t sfx_index   = msx_u16(rec, 0x02u);
        uint32_t voice_mask  = msx_u32(rec, 0x04u);
        uint32_t state_va    = msx_u32(rec, 0x08u);
        uint32_t sfx_va      = msx_u32(rec, 0x0cu);
        uint32_t ptr_10      = msx_u32(rec, 0x10u);
        uint8_t  mask_14     = rec[0x14u];
        uint8_t  mask_15     = rec[0x15u];
        uint16_t mask_16     = msx_u16(rec, 0x16u);
        uint32_t ptr_18      = msx_u32(rec, 0x18u);
        uint32_t ptr_1c      = msx_u32(rec, 0x1cu);
        uint32_t ptr_20      = msx_u32(rec, 0x20u);
        uint32_t ptr_24      = msx_u32(rec, 0x24u);

        uint8_t *state_buf = msx_ptr(state_va);
        uint8_t *aux_buf   = msx_ptr(ptr_24);
        msx_state_t st;
        s_msx_recs++;

        if (state_buf) {
            msx_load_base_vol(st.base_vol, state_buf + 0x100u);
            memcpy(st.subframe_740_last4, state_buf + 0x110u, 4u * sizeof(int16_t));
        } else {
            memset(st.base_vol, 0, sizeof(st.base_vol));
            memset(st.subframe_740_last4, 0, sizeof(st.subframe_740_last4));
        }

        msx_update_base_vol(st.base_vol, voice_mask, state_buf, mask_15, aux_buf);
        msx_init_subframes_v2(&st);

        if (ptr_10 != 0 && mask_14 != 0) {
            /* Sub-studio send (hwBuildStudioMixCmd / MIX_CMD_N64, 24 B stride). */
            const uint8_t *cmds = msx_ptr(ptr_10);
            s_msx_cmd_recs++;
            if (cmds) {
                for (unsigned ci = 0; ci < 4u; ++ci) {
                    if (((mask_14 >> ci) & 1u) == 0) {
                        continue;
                    }
                    const uint8_t *cmd = cmds + ci * 24u;
                    int16_t vL  = (int16_t)(msx_u16(cmd, 0u) >> 1);
                    int16_t vR  = (int16_t)(msx_u16(cmd, 4u) >> 1);
                    int16_t vB  = (int16_t)(msx_u16(cmd, 6u) >> 1);
                    uint32_t sbuf_va = msx_u32(cmd, 16u);
                    const uint8_t *sbuf = msx_ptr(sbuf_va);
                    if (!sbuf) {
                        continue;
                    }
                    for (unsigned i = 0; i < MSX_FRAMES; ++i) {
                        int16_t sl = msx_s16(sbuf, i * 2u);
                        int16_t sr = msx_s16(sbuf, 2u * MSX_FRAMES + i * 2u);
                        int16_t sc = msx_s16(sbuf, 4u * MSX_FRAMES + i * 2u);
                        msx_mix_sample(&st.left[i],  sl, vL);
                        msx_mix_sample(&st.right[i], sr, vR);
                        msx_mix_sample(&st.cc0[i],   sc, vB);
                        msx_mix_sample(&st.e50[i],   (int16_t)(((int32_t)sl + (int32_t)sr) >> 1), vB);
                    }
                    if (aux_buf) {
                        msx_put_s16(aux_buf, ci * 8u + 0u, st.left[MSX_FRAMES - 1]);
                        msx_put_s16(aux_buf, ci * 8u + 2u, st.right[MSX_FRAMES - 1]);
                        msx_put_s16(aux_buf, ci * 8u + 4u, st.cc0[MSX_FRAMES - 1]);
                        msx_put_s16(aux_buf, ci * 8u + 6u, st.e50[MSX_FRAMES - 1]);
                    }
                }
            }
        }

        uint32_t output_va = msx_voice_stage(&st, rec + 0x28u, state_buf);
        if (sfx_va != 0)
            msx_sfx_stage_v2(&st, sfx_va, sfx_index);

        uint8_t *out_studio = msx_ptr(output_va);
        if (out_studio) {
            memcpy(out_studio,                   st.left,  MSX_FRAMES * sizeof(int16_t));
            memcpy(out_studio + 2u * MSX_FRAMES, st.right, MSX_FRAMES * sizeof(int16_t));
            memcpy(out_studio + 4u * MSX_FRAMES, st.cc0,   MSX_FRAMES * sizeof(int16_t));
        }

        if (state_buf) {
            msx_save_base_vol(st.base_vol, state_buf + 0x100u);
            memcpy(state_buf + 0x110u, st.subframe_740_last4, 4u * sizeof(int16_t));
        }

        if (mask_16 != 0 && ptr_20 != 0)
            msx_interleave_stage_v2(&st, mask_16, ptr_18, ptr_1c, ptr_20, s_msx_tasks);
    }
    if (trace && (s_msx_tasks <= 20u || (s_msx_tasks % 500u) == 0u))
        fprintf(stderr,
                "[musyx-hle] tasks=%u recs=%u subs=%u pcm=%u adpcm=%u studio=%u sfx=%u cmd=%u volnz=%u nonzero_frames=%u/%u maxabs=%d refused=%u\n",
                s_msx_tasks, s_msx_recs, s_msx_subs, s_msx_pcm_subs,
                s_msx_adpcm_subs, s_msx_studio_subs, s_msx_sfx_recs, s_msx_cmd_recs,
                s_msx_volnz, s_msx_nonzero_frames, s_msx_out_frames,
                (int)s_msx_maxabs, s_msx_refused);
    return 1;
}
unsigned pc_spdma_musyx_nonzero_frames(void) {
    return s_msx_nonzero_frames;
}
typedef enum MsxStatKind {
    MSX_STAT_TASKS       = 0,
    MSX_STAT_SUBS        = 1,
    MSX_STAT_PCM_SUBS    = 2,
    MSX_STAT_ADPCM_SUBS  = 3,
    MSX_STAT_STUDIO_SUBS = 4
} MsxStatKind;

unsigned pc_spdma_musyx_stats(unsigned kind)
{
    switch ((MsxStatKind)kind) {
    case MSX_STAT_TASKS:
        return s_msx_tasks;
    case MSX_STAT_SUBS:
        return s_msx_subs;
    case MSX_STAT_PCM_SUBS:
        return s_msx_pcm_subs;
    case MSX_STAT_ADPCM_SUBS:
        return s_msx_adpcm_subs;
    case MSX_STAT_STUDIO_SUBS:
        return s_msx_studio_subs;
    default:
        return s_msx_refused;
    }
}

/* [spdmaTiming] Retail SP DMA duration charge-at-kick (mirror of
 * recomp rx_dma_batch_cost: (len+8)/8*3 RSP cycles; RSP 62.5 MHz ->
 * pc ticks (937500/s) = cycles*3/200). The copy stays synchronous at
 * the issuer (guest busy-bit spins observe completion immediately,
 * as before); the duration is charged to the virtual clock at copy
 * time so later events land at retail ticks. Busy-bit gating was
 * tried and deadlocked the guest raw-register spin (no door to
 * advance through). IJIM_SPDMA_TIMING=0 disables; inert outside
 * virtual-clock mode (same gate as boot_main g_virtual_mode). */
extern void pc_hle_virtual_tick_add(uint64_t);
static uint64_t s_pending_charge; /* [spdmaTiming] deferred, flushed by driver */
/* [spdmaTiming] driver-quiescence flush (boot_main advance entry):
 * never bump tick inside the issuer fiber (park stamps assume
 * driver-owned tick steps; see boot_main [siTiming] incident). */
void pc_spdma_flush_charge(void)
{
    uint64_t n = __sync_lock_test_and_set(&s_pending_charge, 0);
    if (n) {
        pc_hle_virtual_tick_add(n);
    }
}
extern int pc_hle_token_enabled(void);
extern int pc_hle_virtual_inject_enabled(void);
static int pc_spdma_timing_on(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("IJIM_SPDMA_TIMING");
        v = (e && e[0] == '0') ? 0 : 1;
    }
    return v && pc_hle_token_enabled() && pc_hle_virtual_inject_enabled();
}

/* Service every pending SP DMA kick (both len registers). */
void pc_spdma_service_pending(void)
{
    pthread_mutex_lock(&s_lock);
    for (int sdir = PC_SP_DMA_READ; sdir <= PC_SP_DMA_WRITE; sdir++) {
        uint32_t lenreg_va = sdir == PC_SP_DMA_READ ? SP_RD_LEN : SP_WR_LEN;
        uint32_t lenreg = REG32(lenreg_va);
        if (lenreg == 0)
            continue;
        uint32_t spmem = REG32(SP_MEM_ADDR);
        uint32_t dram_raw = REG32(SP_DRAM_ADDR);
        uint32_t len = (lenreg & SP_MEM_OFFSET_MASK) + 1u;
        uint32_t sp_off = spmem & SP_MEM_OFFSET_MASK;
        int is_imem = (spmem & SP_MEM_IMEM_BIT) != 0;
        uint32_t win_va = (is_imem ? IMEM_VA_BASE : DMEM_VA_BASE) + sp_off;
        uint32_t dram_va = ((dram_raw >= PC_HOST_STACK_BASE && dram_raw < PC_HOST_STACK_END) ||
                            (dram_raw >= PC_KUSEG_BASE_VA && dram_raw < PC_KSEG0_BASE_VA))
                               ? dram_raw
                               : PC_KSEG0_BASE_VA + (dram_raw & PC_KSEG_PHYS_MASK);
        uint64_t dram_limit = (dram_va >= PC_KSEG0_BASE_VA) ? (uint64_t)PC_KSEG1_BASE_VA
                            : (dram_va >= PC_KUSEG_BASE_VA) ? (uint64_t)PC_KSEG0_BASE_VA
                                                            : (uint64_t)PC_HOST_STACK_END;
        int ok = dram_raw != PC_INVALID_ADDR_U32 &&
                 (uint64_t)sp_off + len <= SP_MEM_WINDOW_SIZE &&
                 (uint64_t)dram_va + len <= dram_limit;
        unsigned n = (sdir == PC_SP_DMA_READ ? s_rd : s_wr) + 1;
        if (!ok) {
            s_refused++;
            fprintf(stderr,
                    "[spdma] REFUSED #%u dir=%s spmem=0x%08x dram_raw=0x%08x len=%u (out of SP window/mirror)\n",
                    n, sdir == PC_SP_DMA_READ ? "rd" : "wr", spmem, dram_raw, len);
        } else {
            uint8_t *spp = (uint8_t *)pc_guest_ptr(win_va);
            uint8_t *drp = (uint8_t *)pc_guest_ptr(dram_va);
            if (sdir == PC_SP_DMA_READ)
                memcpy(spp, drp, len);
            else
                memcpy(drp, spp, len);
            if (pc_spdma_timing_on()) {
                uint64_t cyc = (uint64_t)((len + 8u) / 8u * 3u);
                uint64_t dt = cyc * 3u / 200u;
                if (dt) {
                    __sync_fetch_and_add(&s_pending_charge, dt);
                }
            }
            if (n <= 5 || n % 200 == 0)
                if (pc_verbose()) fprintf(stderr,
                        "[spdma] #%u dir=%s %s+0x%x dram=0x%08x len=%u\n",
                        n, sdir == PC_SP_DMA_READ ? "rd" : "wr",
                        is_imem ? "IMEM" : "DMEM", sp_off, dram_raw, len);
            if (sdir == PC_SP_DMA_READ && !is_imem && sp_off == SP_OSTASK_DMEM_OFF && len >= SP_OSTASK_MIN_BYTES) {
                uint32_t tw[8];
                memcpy(tw, spp, sizeof(tw));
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
        if (sdir == PC_SP_DMA_READ) {
            s_rd = n;
        } else {
            s_wr = n;
        }
        REG32(lenreg_va) = 0;
        REG32(SP_STATUS) &= ~SP_STATUS_BUSY_MASK;
    }
    pthread_mutex_unlock(&s_lock);
}

/* The linker --wrap entry point lives in boot_main.c (compiled only
 * into pc_port_boot): the substrate archive is also linked into
 * pc_port_smoke, which has no pi_dma issuer to wrap. It calls
 * pc_spdma_service_pending() after the real issue returns. */

/* [pc_port state] Save/restore SP DMA snapshot ring & counters. */
int pc_spdma_state_rw(int save, void *buf, unsigned int *io_len)
{
    typedef struct {
        uint32_t snap[SPDMAGBI_SNAP_MAX][3];
        uint32_t snap_n;
        uint32_t rd;
        uint32_t wr;
        uint32_t refused;
        uint64_t pending_charge;
    } spdma_wire_t;
    unsigned int need = (unsigned int)sizeof(spdma_wire_t);
    if (!buf) {
        if (io_len) {
            *io_len = need;
        }
        return 0;
    }
    if (!io_len || *io_len < need) {
        return -1;
    }
    spdma_wire_t w;
    pthread_mutex_lock(&s_lock);
    if (save) {
        memset(&w, 0, sizeof(w));
        memcpy(w.snap, s_snap, sizeof(s_snap));
        w.snap_n = s_snap_n;
        w.rd = s_rd;
        w.wr = s_wr;
        w.refused = s_refused;
        w.pending_charge = s_pending_charge;
        memcpy(buf, &w, sizeof(w));
    } else {
        memcpy(&w, buf, sizeof(w));
        memcpy(s_snap, w.snap, sizeof(s_snap));
        s_snap_n = w.snap_n <= SPDMAGBI_SNAP_MAX ? w.snap_n : SPDMAGBI_SNAP_MAX;
        s_rd = w.rd;
        s_wr = w.wr;
        s_refused = w.refused;
        s_pending_charge = w.pending_charge;
    }
    pthread_mutex_unlock(&s_lock);
    *io_len = need;
    return 0;
}
