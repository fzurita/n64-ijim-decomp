/* MATCHING TIER-1 GROUP TU (4 fns): gsm_param_block_rescale_stage + gsm_subframes_accumulate_stage + gsm_decode + gsm_frame_bits_decode
   union 0x410b2eb0..0x410b43ac (5372 B, profile=kmc_o3_asn64, single link slot at head VMA) */
#include "f5_ovl_ui_types.h"

/* --- member 0 (head): gsm_param_block_rescale_stage --- */


extern void gsm_subframe_synthesis_decode(GsmSynthCtx *, s32, s32);

extern void gsm_lpc_weighting_filter(s16, s16, s16 *, void *);
extern void gsm_synthesis_filter_add(void *, s16, s16, void *);
extern void bzero(u8 *, s32);

void gsm_param_block_rescale_stage(GsmSynthCtx *pCtx, const GsmLarParamSrc *pSrcBlock, s32 stageWordA, s32 stageWordB) {
    GsmLarParamDst *dst = &pCtx->entries[pCtx->idx];

    dst->larp_0 = (s16)(((((pSrcBlock->larc_0 - 0x20) << 10) * 0x3333 + 0x4000) >> 15) * 2);
    dst->larp_1 = (s16)(((((pSrcBlock->larc_1 - 0x20) << 10) * 0x3333 + 0x4000) >> 15) * 2);
    dst->larp_2 = (s16)(((((pSrcBlock->larc_2 << 10) - 0x5000) * 0x3333 + 0x4000) >> 15) * 2);
    dst->larp_3 = (s16)(((((pSrcBlock->larc_3 << 10) - 0x2C00) * 0x3333 + 0x4000) >> 15) * 2);
    dst->larp_4 = (s16)(((((pSrcBlock->larc_4 << 10) - 0x20BC) * 0x4B17 + 0x4000) >> 15) * 2);
    dst->larp_5 = (s16)(((((pSrcBlock->larc_5 << 10) - 0x1200) * 0x4444 + 0x4000) >> 15) * 2);
    dst->larp_6 = (s16)((((((pSrcBlock->larc_6 - 4) << 10) + 0x2AA) * 0x7ADE + 0x4000) >> 15) * 2);
    dst->larp_7 = (s16)(((((pSrcBlock->larc_7 << 10) - 0x710) * 0x740C + 0x4000) >> 15) * 2);
    gsm_subframe_synthesis_decode(pCtx, stageWordA, stageWordB);
    pCtx->idx ^= 1;
}

/* --- member 1: gsm_subframes_accumulate_stage --- */


void gsm_subframes_accumulate_stage(s32 gsmHandleArg, s32 paramBlockArg1, s16 *samplePtrA, s16 *samplePtrB, s16 *samplePtrC, s16 *samplePtrD, s32 sampleOffsetArg, s32 rescaleArg7) {
    u8 buf[80];
    s32 i;

    for (i = 0; i < 4; i++) {
        gsm_lpc_weighting_filter(*samplePtrD, *samplePtrC, ((u32)sampleOffsetArg), buf);
        gsm_synthesis_filter_add(F5_PTR(void, gsmHandleArg), *samplePtrA, *samplePtrB, buf);
        samplePtrB++;
        samplePtrA++;
        samplePtrD++;
        samplePtrC++;
        sampleOffsetArg += 0x1A;
    }
    gsm_param_block_rescale_stage(F5_PTR(GsmSynthCtx, gsmHandleArg), F5_PTR(const GsmLarParamSrc, paramBlockArg1), gsmHandleArg, rescaleArg7);
}

/* --- member 2: gsm_decode --- */


static inline void Gsm_Decoder(
    void *S,
    s16 *LARcr,
    s16 *Ncr,
    s16 *bcr,
    s16 *Mcr,
    s16 *xmaxcr,
    s16 *xMcr,
    void *s)
{
    s32 j;
    s16 erp[40];

    for (j = 0; j <= 3; j++, xmaxcr++, bcr++, Ncr++, Mcr++, xMcr += 13) {
        gsm_lpc_weighting_filter(*xmaxcr, *Mcr, xMcr, erp);
        gsm_synthesis_filter_add(S, *Ncr, *bcr, erp);
    }

    gsm_param_block_rescale_stage((GsmSynthCtx *)S, (const GsmLarParamSrc *)LARcr, (s32)S, (s32)s);
}

s32 gsm_decode(void *pGsmState, u8 *c, void *pOutFrameWord) {
    s16 LARc[8], Nc[4], Mc[4], bc[4], xmaxc[4], xmc[13 * 4];
    s32 i;

    LARc[0] = ((c[0] & 0xF) << 2) | (c[1] >> 6);
    LARc[1] = c[1] & 0x3F;
    LARc[2] = c[2] >> 3;
    LARc[3] = ((c[2] & 0x7) << 2) | (c[3] >> 6);
    LARc[4] = (c[3] >> 2) & 0xF;
    LARc[5] = ((c[3] & 0x3) << 2) | (c[4] >> 6);
    LARc[6] = (c[4] >> 3) & 0x7;
    LARc[7] = c[4] & 0x7;

    for (i = 0; i < 4; i++) {
        Nc[i] = c[5 + i * 7] >> 1;
        bc[i] = ((c[5 + i * 7] & 0x1) << 1) | (c[6 + i * 7] >> 7);
        Mc[i] = (c[6 + i * 7] >> 5) & 0x3;
        xmaxc[i] = ((c[6 + i * 7] & 0x1F) << 1) | (c[7 + i * 7] >> 7);
        xmc[i * 13 + 0] = (c[7 + i * 7] >> 4) & 0x7;
        xmc[i * 13 + 1] = (c[7 + i * 7] >> 1) & 0x7;
        xmc[i * 13 + 2] = ((c[7 + i * 7] & 0x1) << 2) | (c[8 + i * 7] >> 6);
        xmc[i * 13 + 3] = (c[8 + i * 7] >> 3) & 0x7;
        xmc[i * 13 + 4] = c[8 + i * 7] & 0x7;
        xmc[i * 13 + 5] = c[9 + i * 7] >> 5;
        xmc[i * 13 + 6] = (c[9 + i * 7] >> 2) & 0x7;
        xmc[i * 13 + 7] = ((c[9 + i * 7] & 0x3) << 1) | (c[10 + i * 7] >> 7);
        xmc[i * 13 + 8] = (c[10 + i * 7] >> 4) & 0x7;
        xmc[i * 13 + 9] = (c[10 + i * 7] >> 1) & 0x7;
        xmc[i * 13 + 10] = ((c[10 + i * 7] & 0x1) << 2) | (c[11 + i * 7] >> 6);
        xmc[i * 13 + 11] = (c[11 + i * 7] >> 3) & 0x7;
        xmc[i * 13 + 12] = c[11 + i * 7] & 0x7;
    }

    Gsm_Decoder(pGsmState, LARc, Nc, bc, Mc, xmaxc, xmc, pOutFrameWord);
    return 0;
}

/* --- member 3: gsm_frame_bits_decode --- */


static __inline__ void decode_subframes(AudStreamU *pStream, s16 *hdrArr, s16 *aArr, s16 *cArr, s16 *bArr, s16 *dArr, s16 *eArr, u8 *pcmOutBuf) {
    u8 buf[80];
    s32 i;

    for (i = 0; i < 4; ) {
        gsm_lpc_weighting_filter(*dArr, *bArr, eArr, buf);
        gsm_synthesis_filter_add(pStream, *aArr, *cArr, buf);
        i++;
        cArr++;
        aArr++;
        dArr++;
        bArr++;
        eArr += 13;
    }
    gsm_param_block_rescale_stage((GsmSynthCtx *)pStream, (const GsmLarParamSrc *)hdrArr, (s32)pStream, (s32)pcmOutBuf);
}

#ifdef PC_PORT
#define GSM_RING_WORD(w) __builtin_bswap32(w)
#else
#define GSM_RING_WORD(w) (w)
#endif

#define READ_BITS(dst, n) \
    if (rem > (n)) { \
        (dst) = cur & ((1 << (n)) - 1); \
        cur >>= (n); \
        rem -= (n); \
    } else { \
        s32 _r = rem; \
        bit_pos += 0x20; \
        (dst) = cur & ((1 << _r) - 1); \
        cur = GSM_RING_WORD(ring[(bit_pos >> 5) & mask]); \
        if (_r != (n)) { \
            (dst) |= (cur & ((1 << ((n) - _r)) - 1)) << _r; \
        } \
        cur >>= ((n) - _r); \
        rem = _r + (0x20 - (n)); \
    }

s32 gsm_frame_bits_decode(AudStreamU *pStream, u8 *pcmOutBuf) {
    s16 hdr[8];
    s16 a[4];
    s16 b[4];
    s16 c[4];
    s16 d[4];
    s16 e[52];
    u32 *ring;
    s32 bit_pos;
    u32 cur;
    s32 rem;
    s32 i;
    s32 mask = 0x3FF;

    bit_pos = pStream->g.bit_pos_s32;
    ring = pStream->g.bit_ring_ptr_u32;
    cur = GSM_RING_WORD(ring[(bit_pos >> 5) & 0x3FF]) >> (bit_pos & 0x1F);
    rem = 0x20 - (bit_pos & 0x1F);

    if (pStream->g.frame_bits_a_s16 == 0 && pStream->g.frame_bits_b_s16 == 0) {
        s32 flag;
        if (rem > 1) {
            flag = cur & 1;
            cur >>= 1;
            rem--;
        } else {
            flag = cur & ((1 << rem) - 1);
            bit_pos += 0x20;
            cur = GSM_RING_WORD(ring[(bit_pos >> 5) & 0x3FF]);
            if (rem != 1) {
                flag |= (cur & ((1 << (1 - rem)) - 1)) << rem;
            }
            cur >>= (1 - rem);
            rem += 0x1F;
        }
        if (flag != 0) {
            READ_BITS(pStream->g.frame_bits_b_s16, 4);
            pStream->g.frame_bits_b_s16++;
        } else {
            READ_BITS(pStream->g.frame_bits_a_s16, 7);
            pStream->g.frame_bits_a_s16++;
        }
    }

    if (pStream->g.frame_bits_b_s16 != 0) {
        bzero(pcmOutBuf, 0x140);
        pStream->g.frame_bits_b_s16--;
    } else {
        READ_BITS(hdr[0], 6);
        READ_BITS(hdr[1], 6);
        READ_BITS(hdr[2], 5);
        READ_BITS(hdr[3], 5);
        READ_BITS(hdr[4], 4);
        READ_BITS(hdr[5], 4);
        READ_BITS(hdr[6], 3);
        READ_BITS(hdr[7], 3);

        for (i = 0; i < 4; i++) {
            READ_BITS(a[i], 7);
            READ_BITS(c[i], 2);
            READ_BITS(b[i], 2);
            READ_BITS(d[i], 6);
            READ_BITS(e[i * 13 + 0], 3);
            READ_BITS(e[i * 13 + 1], 3);
            READ_BITS(e[i * 13 + 2], 3);
            READ_BITS(e[i * 13 + 3], 3);
            READ_BITS(e[i * 13 + 4], 3);
            READ_BITS(e[i * 13 + 5], 3);
            READ_BITS(e[i * 13 + 6], 3);
            READ_BITS(e[i * 13 + 7], 3);
            READ_BITS(e[i * 13 + 8], 3);
            READ_BITS(e[i * 13 + 9], 3);
            READ_BITS(e[i * 13 + 10], 3);
            READ_BITS(e[i * 13 + 11], 3);
            READ_BITS(e[i * 13 + 12], 3);
        }

        pStream->g.frame_bits_a_s16--;
        decode_subframes(pStream, hdr, a, c, b, d, e, pcmOutBuf);
    }

    pStream->g.bit_pos_s32 = (bit_pos & ~0x1F) + (0x20 - rem);
    return 0;
}