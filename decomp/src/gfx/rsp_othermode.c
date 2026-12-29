/* MATCHING TIER-1 GROUP TU (2 fns): rsp_othermode_cond_write + rsp_othermode_state_write
   union 0x400196f0..0x40019ba8 (1208 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"
#include "f5_main_types.h"

/* --- member 0 (head): rsp_othermode_cond_write --- */


extern ColdTblState coldtbl_ptr;
extern u8 dl_tex_blend_mode;
extern u8 tex_state_id_edc;
extern PAIR rsp_othermode_template_words_a[];
extern PAIR rsp_othermode_template_words_b[];

extern void * dl_chunk_new(void *);

#define DL_CHECK_END(cur, wm) \
    if ((cur) >= (PAIR *)*(wm)) { \
        (cur)->dl_cmd_word_or_studio_voice_word = F5_G_JUMP_CHUNK; \
        (cur)->dl_arg_word = 0; \
        (cur) = (PAIR *)dl_chunk_new((wm)); \
    }

#define EMIT_GFX(cur, hi, lo) \
    { \
        PAIR *_g = (cur)++; \
        _g->dl_cmd_word_or_studio_voice_word = (hi); \
        _g->dl_arg_word = (lo); \
    }

PAIR *rsp_othermode_cond_write(PAIR *cur, u32 flags, u32 mode, F5Ptr32 *wm) {
    u32 idx = 0;
    u32 mask;
    u32 w0, w4, c_w0, c_w1;
    if (!(flags & 0x10000)) {
        idx = (coldtbl_ptr.alt_othermode_en != 0) * 8;
    }
    mask = (dl_tex_blend_mode != 0) ? ~0x2000U : 0xFFFFFFFFU;
    if ((mode & 0xA) == 2) {
        idx |= 4;
    }
    if (coldtbl_ptr.othermode_state != 0) {
        idx |= 0x20;
        if (coldtbl_ptr.othermode_state == 2) {
            mask &= ~0x40U;
        }
    }
    if (flags & 0x20000) {
        idx |= 1;
    }
    if (flags & 0x40000) {
        idx |= 2;
    }
    DL_CHECK_END(cur, wm);
    if ((tex_state_id_edc & 0x7F) == 2) {
        EMIT_GFX(cur, F5_G_SOMH_CYCLETYPE, 0x100000U);
        if (!(flags & 0x10000) && coldtbl_ptr.alt_othermode_en != 0) {
            idx |= 0x18;
        } else {
            idx |= 0x10;
        }
    } else {
        EMIT_GFX(cur, F5_G_SOMH_CYCLETYPE, 0);
    }
    if ((cur + 1) >= (PAIR *)*wm) {
        cur->dl_cmd_word_or_studio_voice_word = F5_G_JUMP_CHUNK;
        cur->dl_arg_word = 0;
        cur = (PAIR *)dl_chunk_new(wm);
    }
    w4 = (rsp_othermode_template_words_b[idx].dl_arg_word & mask) | (rsp_othermode_template_words_a[idx].dl_arg_word & 0x20U);
    if (coldtbl_ptr.alt_othermode_en != 0 && !(mode & 2)) {
        w0 = rsp_othermode_template_words_a[idx].dl_cmd_word_or_studio_voice_word & mask;
        w4 = (w4 & 0xFCFFFFFFU) | 0x01000000U;
    } else {
        w0 = (rsp_othermode_template_words_b[idx].dl_cmd_word_or_studio_voice_word & mask) | (rsp_othermode_template_words_a[idx].dl_cmd_word_or_studio_voice_word & 0x20U);
    }
    c_w0 = rsp_othermode_template_words_a[idx].dl_cmd_word_or_studio_voice_word & mask;
    c_w1 = rsp_othermode_template_words_a[idx].dl_arg_word & mask;
    if (coldtbl_ptr.othermode_state == 1 && dl_tex_blend_mode != 0) {
        c_w0 |= 0x380U;
        c_w1 |= 0x380U;
    }
    cur[1].dl_cmd_word_or_studio_voice_word = F5_G_SOML_RENDERMODE_COND0;
    cur[1].dl_arg_word = c_w0 | c_w1;
    cur[0].dl_cmd_word_or_studio_voice_word = F5_G_SOML_RENDERMODE_COND1;
    cur[0].dl_arg_word = w0 | w4;
    return cur + 2;
}

/* --- member 1: rsp_othermode_state_write --- */


PAIR *rsp_othermode_state_write(PAIR *cur, u32 flags, u32 mode, F5Ptr32 *wm) {
    u32 idx = 0;
    if (!(flags & 0x10000)) {
        idx = (coldtbl_ptr.alt_othermode_en != 0) * 8;
    }
    if ((mode & 0xA) == 2) {
        idx |= 4;
    }
    if (coldtbl_ptr.othermode_state != 0) {
        idx |= 0x20;
    }
    if (flags & 0x20000) {
        idx |= 1;
    }
    if (flags & 0x40000) {
        idx |= 2;
    }
    DL_CHECK_END(cur, wm);
    if ((tex_state_id_edc & 0x7F) == 2) {
        EMIT_GFX(cur, F5_G_SOMH_CYCLETYPE, 0x100000U);
        if (!(flags & 0x10000) && coldtbl_ptr.alt_othermode_en != 0) {
            idx |= 0x18;
        } else {
            idx |= 0x10;
        }
    } else {
        EMIT_GFX(cur, F5_G_SOMH_CYCLETYPE, 0);
    }
    DL_CHECK_END(cur, wm);
    if (flags & 0x4000) {
        if (!(flags & 0x10000) && coldtbl_ptr.alt_othermode_en != 0) {
            EMIT_GFX(cur, F5_G_SOML_RENDERMODE, 0xC8104E50U);
        } else {
            EMIT_GFX(cur, F5_G_SOML_RENDERMODE, 0x504E50U);
        }
    } else {
        EMIT_GFX(cur, F5_G_SOML_RENDERMODE, rsp_othermode_template_words_b[idx].dl_cmd_word_or_studio_voice_word | rsp_othermode_template_words_b[idx].dl_arg_word);
    }
    return cur;
}
