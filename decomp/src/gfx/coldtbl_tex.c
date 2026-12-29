/* MATCHING TIER-1 GROUP TU (33 fns): texture_rec_fill_from_format + tex_subdl_emitter + dl_timg_texture_load_commands_emit + free_list_pair_push + coldtbl_find_instance + coldtbl_reclaim_one + inst_bucket_insert + dl_instance_material_state_emit + coldtbl_instance_row_flush + obj_texture_instance_coldtbl_register + texture_upload_mip_levels_swizzled + coldtbl_init + alloc_texture_records + tex_subdl_cmd_writer + tex_desc_relay + get_palette_texel_cursor_gap + texmat_inst_palette_fill_from_format + texmat_link_consumer_a + texmat_link_consumer_b + texture_mip_chain_upload_with_extra_level + dl_advance_cursor_by_count_refilling + dl_cursor_refill_prev_chunk_when_past_end + instance_notify_ctx_ptr_store + coldtbl_instance_flush_and_clear_obj_flag + tex_record_alloc_gate + palette_entry_alloc_and_fill + inst_rec_pool_free_list_build + instpool_pop + instance_row_store_and_notify + coldtbl_age_pump + inst_node_has_tex_state_for_mode + inst_node_alloc_from_freelist_link_at_head + coldtbl_evict_unlink
   union 0x40019da0..0x4001fb58 (23992 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"

extern void * dl_chunk_new();
extern F5Ptr32 palette_table;
extern u32 dl_cursor_refill_prev_chunk_when_past_end();
extern void os_writeback_dcache(void *, s32);
extern void * heap_alloc(u32, u32);
extern void mem_zero_dcache(void *ptr, u32);
extern void inst_rec_pool_free_list_build();
extern u32 inst_entry_ptrs;
extern u16 inst_rec_count;
extern u32 inst_node_pool_pp;
extern u32 inst_node_freelist_pp;
extern u32 inst_rec_tbl;
extern ColdTblState coldtbl_ptr;
extern u32 os_running_thread;
extern u32 g_dl_lane_head_ptr_slots[2];
extern u32 g_dl_parity_chunk_heads[2];
extern u32 g_coldtbl_tex_notify_ctx_ptr;
extern u8 tex_state_id_edc;
extern u16 instpool_pop();
typedef struct PoolEntry {
    u16 next;
    u16 node_idx;
} PoolEntry;
extern PoolEntry tex_instance_chain_entries[];
extern void instance_row_store_and_notify(InstRec *rec, s32 val, u32 a2, u32 a3, u8 flag);
extern void coldtbl_sync_acquire_gate();
extern void free_list_pair_unlink();
extern void coldtbl_sync_release_gate();
extern u32 g_dl_lane_tail_ptr_slots[2];
extern u8 dl_tex_blend_mode;
extern Gfx * tex_subdl_cmd_writer(Gfx *cur, u16 rec_idx, s32 mode, u8 *out_state, F5Ptr32 *wm);
extern u8 g_dl_modrgba_reset_latch;
extern s8 g_dl_tex_cur_fmt;
extern f32 g_dl_tex_coord_scale;
extern u16 inst_rec_tbl_w;
extern u8 g_coldtbl_tex_state_alt_flag;
extern u32 texmat_table;
extern u16 palette_entry_count_h;
extern u16 palette_entry_count;
extern u16 inst_rec_alloc_cursor;
extern s32 texel_rewind_cur;
extern u32 ci_palette_rewind_cur;
extern s32 string_compare_max_len_bound(s8 *, s8 *, s32);
extern void record_name_field_copy(s8 *, s8 *, s32);
extern u8 tex_subdl_cmd_writer_table[];
extern Gfx pair_table[];
extern void tex_record_alloc_gate();
extern void osRecvMesg(s32, s32, s32);
extern void osSendMesg(s32, s32, s32);
extern void coldtbl_evict_unlink();

/* --- member 0 (head): texture_rec_fill_from_format --- */
typedef struct 
{
  u8 red;
  u8 green;
  u8 blue;
} Color3;
u16 *texture_rec_fill_from_format(u16 *dst, s32 fmt, u8 *src, s16 pixelCountWord, Color3 *key)
{
  s32 count = pixelCountWord;
 do { } while (0);
  if (fmt < 0)
  {
    if (count > 0)
    {
      do
      {
        if (src[3] != 0)
        {
          *dst = F5_BE16(((((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)) | ((src[2] >> 2) & 0x3E)) | 1);
        }
        else
        {
          *dst = F5_BE16((((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)) | ((src[2] >> 2) & 0x3E));
        }
        count--;
        dst++;
        src += 4;
      }
      while (count != 0);
    }
  }
  else
    if (fmt & 0x40000000)
  {
    u8 kr = key->red;
    u8 kg = key->green;
    u8 kb = key->blue;
    if (count > 0)
    {
      do
      {
        u8 sb = src[2];
        if ((kr == src[0]) && (kg == src[1]))
        {
          if (kb == sb)
          {
            goto key_match;
          }
        }
        *dst = F5_BE16(((((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)) | ((sb >> 2) & 0x3E)) | 1);
        goto next_px;
        key_match:
        *dst = F5_BE16(((u8) ((kb >> 2) & 0x3E)) | (((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)));

        next_px:
        count--;

        dst++;
        src += 3;
      }
      while (count != 0);
    }
  }
  else
    if (count > 0)
  {
    do
    {
      count--;
      *dst = F5_BE16(((((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)) | ((src[2] >> 2) & 0x3E)) | 1);
      src += 3;
      dst++;
    }
    while (count != 0);
  }
  return dst;
}

/* --- member 1: tex_subdl_emitter --- */
/* MATCHING TIER-1 C FUNCTION: tex_subdl_emitter (profile=gcc295_w32_o2_r4k_cop1_gas1) */
typedef union TexSubdlGfx
{
  struct 
  {
    u32 w0;
    u32 w1;
  } words;
  long long force_align;
} TexSubdlGfx;
typedef struct TexSubdlInstRec
{
  u32 flags;
  u8 w;
  u8 h;
  u16 pal_id;
  u32 tex_off;
  F5Ptr32 dl_ptr;
  u8 levels;
  u8 p0;
  u8 p1;
  u8 p2;
  u8 pad_15[0x03];
  u8 name[16];
} TexSubdlInstRec;
inline static s32 get_shift_s(TexSubdlInstRec *rec, s8 sh)
{
  return (rec->flags & F5_TEX_FLAG_SHIFT_S_HALF) ? ((sh - 1) & 0xF) : (sh);
}

inline static s32 get_shift_t(TexSubdlInstRec *rec, s8 sh)
{
  return (rec->flags & F5_TEX_FLAG_SHIFT_T_HALF) ? ((sh - 1) & 0xF) : (sh);
}

inline static u32 make_tile_w1(u32 tile, u32 pal_ct, u32 maskt, s32 shiftt, u32 cs, u32 masks, s32 shifts)
{
  return (((((((tile & 7) << 24) | pal_ct) | ((maskt & 0xF) << 14)) | ((shiftt & 0xF) << 10)) | cs) | ((masks & 0xF) << 4)) | (shifts & 0xF);
}

inline static u32 make_tile_w1_mf(u32 tile, u32 pal_ct, u32 maskt, s32 shiftt, u32 cs, u32 masks, s32 shifts)
{
  return (((((((tile & 7) << 24) | pal_ct) | ((maskt & 0xF) << 14)) | ((shiftt & 0xF) << 10)) | cs) | ((masks & 0xF) << 4)) | (shifts & 0xF);
}

inline static u32 make_tile_w1_full(u32 tile, u32 cmt, u32 maskt, s32 shiftt, u32 cms, u32 masks, s32 shifts)
{
  return (((((((tile & 7) << 24) | ((cmt & 3) << 18)) | ((maskt & 0xF) << 14)) | ((shiftt & 0xF) << 10)) | ((cms & 3) << 8)) | ((masks & 0xF) << 4)) | (shifts & 0xF);
}

inline static u32 make_tile_w1_t1(u32 cmt, u32 maskt, s32 shiftt, u32 cms, u32 masks, s32 shifts)
{
  u32 _c = (cmt & 3) << 18;
  u32 _m = ((maskt & 0xF) << 14) | 0x01000000U;
  return ((((_c | _m) | ((shiftt & 0xF) << 10)) | ((cms & 3) << 8)) | ((masks & 0xF) << 4)) | (shifts & 0xF);
}

TexSubdlGfx *tex_subdl_emitter(TexSubdlGfx *cur, TexSubdlInstRec *rec, s32 shift, u32 startLvl, u8 loadPal, u16 *pTmem, u32 *pTexOff, F5Ptr32 *wm)
{
  u32 tex_off;
  u32 clamp_s;
  u32 clamp_t;
  u8 mask_s;
  u8 mask_t;
  u16 tmem;
  u32 lvl;
  u32 w;
  u16 h;
  u16 w_orig;
  if (((rec->flags >> 5) & 1) & (startLvl == 1))
  {
    return cur;
  }
  tex_off = *pTexOff;
  tmem = *pTmem;
  if (rec->flags & F5_TEX_FLAG_WRAP_S)
  {
    clamp_s = (rec->flags >> 23) & 1;
    lvl = (((s32) rec->w) >> shift) - 1;
    mask_s = 0;
    while (lvl != 0)
    {
      lvl >>= 1;
      mask_s++;
    }

  }
  else
  {
    clamp_s = 2;
    mask_s = 0;
  }
  if (rec->flags & F5_TEX_FLAG_WRAP_T)
  {
    clamp_t = (rec->flags >> 22) & 1;
    lvl = (((s32) rec->h) >> shift) - 1;
    mask_t = 0;
    while (lvl != 0)
    {
      lvl >>= 1;
      mask_t++;
    }

  }
  else
  {
    clamp_t = 2;
    mask_t = 0;
  }
  if (startLvl != 0)
  {
    if (rec->flags & F5_TEX_FLAG_AUX_ALPHA_I4)
    {
      goto case4_body;
    }
    if (rec->flags & F5_TEX_FLAG_AUX_ALPHA_I8)
    {
      goto case5_body;
    }
  }
  switch (rec->flags & F5_TEX_FMT_MASK)
  {
    case F5_TEX_FMT_CI4:
      if (loadPal != 0)
    {
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = G_RDPLOADSYNC;
        _g->words.w1 = 0;
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = 0xFD100000U;
        _g->words.w1 = ((u32 *)palette_table)[rec->pal_id];
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = G_RDPTILESYNC;
        _g->words.w1 = 0;
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = 0xF50001F0U;
        _g->words.w1 = F5_G_DL_BRANCH;
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = G_LOADTLUT;
        _g->words.w1 = 0x0703C000U;
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = F5_G_SOMH_TEXTLUT;
        _g->words.w1 = 0x8000U;
      }
      ;
    }
      w = ((((s32) rec->w) >> shift) + 0xF) & 0xFFF0;
      h = ((s32) rec->h) >> shift;
      w_orig = ((s32) rec->w) >> shift;
      if (rec->flags & F5_TEX_FLAG_LOD_DETAIL)
    {
      TexSubdlGfx *_g;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      _g = cur++;
      _g->words.w0 = (0xF5400000U | (((w >> 4) & 0x1FF) << 9)) | (tmem & 0x1FF);
      _g->words.w1 = ((((((startLvl & 7) << 24) | 0xF00000U) | ((mask_t & 0xF) << 14)) | (((rec->flags & F5_TEX_FLAG_WRAP_T) ? (0xF) : (0)) << 10)) | ((mask_s & 0xF) << 4)) | ((rec->flags & F5_TEX_FLAG_WRAP_S) ? (0xF) : (0));
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = G_SETTILESIZE;
        _g->words.w1 = (((startLvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
      }
      ;
      startLvl += 1;
    }
      lvl = startLvl;
      if (lvl < ((u32) (rec->levels + startLvl)))
    {
      do
      {
        TexSubdlGfx *_g;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_RDPLOADSYNC;
          _g->words.w1 = 0;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = 0xFD500000U;
          _g->words.w1 = tex_off;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = 0xF5500000U | (tmem & 0x1FF);
          _g->words.w1 = 0x07080200U;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          s32 _c;
          _g->words.w0 = G_LOADBLOCK;
          _c = (((s32) (w * h)) >> 2) - 1;
          if (_c >= 0x800)
          {
            _c = 0x7FF;
          }
          _g->words.w1 = ((_c & 0xFFF) << 12) | F5_G_DL_BRANCH;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        _g = cur++;
        _g->words.w0 = (0xF5400000U | (((w >> 4) & 0x1FF) << 9)) | (tmem & 0x1FF);
        {
          s32 _t = get_shift_s(rec, shift);
          s32 _s = _t;
          s32 _s2 = _s;
          u32 _fl = rec->flags;
          s8 _sh = shift;
          TexSubdlGfx *_g2;
          do {
              if (_fl & 0x1000) {
                  _t = (_sh - 1) & 0xF;
                  _s2 = _s;
              } else {
                  _t = _sh;
              }
              _g2 = _g;
          } while (0);
          _g2->words.w1 = make_tile_w1(lvl, (clamp_t << 18) | 0xF00000U, mask_t, _s2, clamp_s << 8, mask_s, _t);
        }
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        rec->dl_ptr = (F5Ptr32)(u32)cur;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_SETTILESIZE;
          _g->words.w1 = (((lvl & 7) << 24) | ((((w_orig - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
        }
        ;
        tex_off += ((s32) (w * h)) >> 1;
        tmem += ((s32) (w * h)) >> 4;
        w = ((w >> 1) + 0xF) & 0xFFF0;
        h >>= 1;
        w_orig >>= 1;
        lvl++;
        shift++;
        mask_s--;
        mask_t--;
      }
      while (lvl < ((u32) (rec->levels + startLvl)));
    }
      break;

    case F5_TEX_FMT_I4:
      case4_body:
    h = ((s32) rec->h) >> shift;

      if ((rec->flags & (F5_TEX_FLAG_HAS_ALPHA | F5_TEX_FLAG_CHROMA_KEY)) && (!(rec->flags & F5_TEX_FLAG_XLU_INTENSITY)))
    {
      w = ((((s32) rec->w) >> shift) + 7) & 0xFFF8;
      lvl = startLvl;
      if (lvl < ((u32) (rec->levels + startLvl)))
      {
        do
        {
          TexSubdlGfx *_g;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_RDPLOADSYNC;
            _g->words.w1 = 0;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = 0xF5700000U | (tmem & 0x1FF);
            _g->words.w1 = 0x07080200U;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = 0xFD700000U;
            _g->words.w1 = tex_off;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            s32 _c;
            _g->words.w0 = G_LOADBLOCK;
            _c = (((s32) (w * h)) >> 1) - 1;
            if (_c >= 0x800)
            {
              _c = 0x7FF;
            }
            _g->words.w1 = ((_c & 0xFFF) << 12) | F5_G_DL_BRANCH;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          _g = cur++;
          _g->words.w0 = (0xF5680000U | (((w >> 3) & 0x1FF) << 9)) | (tmem & 0x1FF);
          {
            s32 _t = get_shift_s(rec, shift);
          s32 _s = _t;
          s32 _s2 = _s;
          u32 _fl = rec->flags;
          s8 _sh = shift;
          TexSubdlGfx *_g2;
          do {
              if (_fl & 0x1000) {
                  _t = (_sh - 1) & 0xF;
                  _s2 = _s;
              } else {
                  _t = _sh;
              }
              _g2 = _g;
          } while (0);
          _g2->words.w1 = make_tile_w1(lvl, clamp_t << 18, mask_t, _s2, clamp_s << 8, mask_s, _t);
          }
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          rec->dl_ptr = (F5Ptr32)(u32)cur;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_SETTILESIZE;
            _g->words.w1 = (((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
          }
          ;
          tex_off += w * h;
          tmem += ((s32) (w * h)) >> 3;
          w = ((w >> 1) + 7) & 0xFFF8;
          h >>= 1;
          lvl++;
          shift++;
          mask_s--;
          mask_t--;
        }
        while (lvl < ((u32) (rec->levels + startLvl)));
      }
    }
    else
    {
      w = ((((s32) rec->w) >> shift) + 0xF) & 0xFFF0;
      if (rec->flags & F5_TEX_FLAG_LOD_DETAIL)
      {
        TexSubdlGfx *_g;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        _g = cur++;
        _g->words.w0 = (0xF5800000U | (((w >> 4) & 0x1FF) << 9)) | (tmem & 0x1FF);
        _g->words.w1 = (((((startLvl & 7) << 24) | ((mask_t & 0xF) << 14)) | (((rec->flags & F5_TEX_FLAG_WRAP_T) ? (0xF) : (0)) << 10)) | ((mask_s & 0xF) << 4)) | ((rec->flags & F5_TEX_FLAG_WRAP_S) ? (0xF) : (0));
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_SETTILESIZE;
          _g->words.w1 = (((startLvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
        }
        ;
        startLvl += 1;
      }
      lvl = startLvl;
      if (lvl < ((u32) (rec->levels + startLvl)))
      {
        do
        {
          TexSubdlGfx *_g;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_RDPLOADSYNC;
            _g->words.w1 = 0;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = 0xFD900000U;
            _g->words.w1 = tex_off;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = 0xF5900000U | (tmem & 0x1FF);
            _g->words.w1 = 0x07080200U;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            s32 _c;
            _g->words.w0 = G_LOADBLOCK;
            _c = (((s32) (w * h)) >> 2) - 1;
            if (_c >= 0x800)
            {
              _c = 0x7FF;
            }
            _g->words.w1 = ((_c & 0xFFF) << 12) | F5_G_DL_BRANCH;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          _g = cur++;
          _g->words.w0 = (0xF5800000U | (((w >> 4) & 0x1FF) << 9)) | (tmem & 0x1FF);
          {
            s32 _t = get_shift_s(rec, shift);
          s32 _s = _t;
          s32 _s2 = _s;
          u32 _fl = rec->flags;
          s8 _sh = shift;
          TexSubdlGfx *_g2;
          do {
              if (_fl & 0x1000) {
                  _t = (_sh - 1) & 0xF;
                  _s2 = _s;
              } else {
                  _t = _sh;
              }
              _g2 = _g;
          } while (0);
          _g2->words.w1 = make_tile_w1(lvl, clamp_t << 18, mask_t, _s2, clamp_s << 8, mask_s, _t);
          }
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          rec->dl_ptr = (F5Ptr32)(u32)cur;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_SETTILESIZE;
            _g->words.w1 = (((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
          }
          ;
          tex_off += ((s32) (w * h)) >> 1;
          tmem += ((s32) (w * h)) >> 4;
          w = ((w >> 1) + 0xF) & 0xFFF0;
          h >>= 1;
          lvl++;
          shift++;
          mask_s--;
          mask_t--;
        }
        while (lvl < ((u32) (rec->levels + startLvl)));
      }
    }
      if (loadPal != 0)
      {
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = F5_G_SOMH_TEXTLUT;
          _g->words.w1 = 0;
        }
      }
      break;

    case F5_TEX_FMT_CI8:
      if (loadPal != 0)
    {
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = G_RDPLOADSYNC;
        _g->words.w1 = 0;
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = 0xFD100000U;
        _g->words.w1 = ((u32 *)palette_table)[rec->pal_id];
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = G_RDPTILESYNC;
        _g->words.w1 = 0;
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = 0xF5000100U;
        _g->words.w1 = F5_G_DL_BRANCH;
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = G_LOADTLUT;
        _g->words.w1 = 0x073FC000U;
      }
      ;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = F5_G_SOMH_TEXTLUT;
        _g->words.w1 = 0x8000U;
      }
      ;
    }
      w = ((((s32) rec->w) >> shift) + 7) & 0xFFF8;
      h = ((s32) rec->h) >> shift;
      lvl = startLvl;
      if (lvl < ((u32) (rec->levels + startLvl)))
    {
      do
      {
        TexSubdlGfx *_g;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_RDPLOADSYNC;
          _g->words.w1 = 0;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = 0xF5500000U | (tmem & 0x1FF);
          _g->words.w1 = 0x07080200U;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = 0xFD500000U;
          _g->words.w1 = tex_off;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          s32 _c;
          _g->words.w0 = G_LOADBLOCK;
          _c = (((s32) (w * h)) >> 1) - 1;
          if (_c >= 0x800)
          {
            _c = 0x7FF;
          }
          _g->words.w1 = ((_c & 0xFFF) << 12) | F5_G_DL_BRANCH;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        _g = cur++;
        _g->words.w0 = (0xF5480000U | (((w >> 3) & 0x1FF) << 9)) | (tmem & 0x1FF);
        {
          s32 _t = get_shift_s(rec, shift);
          s32 _s = _t;
          s32 _s2 = _s;
          u32 _fl = rec->flags;
          s8 _sh = shift;
          TexSubdlGfx *_g2;
          do {
              if (_fl & 0x1000) {
                  _t = (_sh - 1) & 0xF;
                  _s2 = _s;
              } else {
                  _t = _sh;
              }
              _g2 = _g;
          } while (0);
          _g2->words.w1 = make_tile_w1(lvl, clamp_t << 18, mask_t, _s2, clamp_s << 8, mask_s, _t);
        }
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        rec->dl_ptr = (F5Ptr32)(u32)cur;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_SETTILESIZE;
          _g->words.w1 = (((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
        }
        ;
        tex_off += w * h;
        tmem += ((s32) (w * h)) >> 3;
        w = ((w >> 1) + 7) & 0xFFF8;
        h >>= 1;
        lvl++;
        shift++;
        mask_s--;
        mask_t--;
      }
      while (lvl < ((u32) (rec->levels + startLvl)));
    }
      break;

    case F5_TEX_FMT_I8:
      case5_body:
    h = ((s32) rec->h) >> shift;

      if ((rec->flags & (F5_TEX_FLAG_HAS_ALPHA | F5_TEX_FLAG_CHROMA_KEY)) && (!(rec->flags & F5_TEX_FLAG_XLU_INTENSITY)))
    {
      w = ((((s32) rec->w) >> shift) + 3) & 0xFFFC;
      lvl = startLvl;
      if (lvl < ((u32) (rec->levels + startLvl)))
      {
        do
        {
          TexSubdlGfx *_g;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_RDPLOADSYNC;
            _g->words.w1 = 0;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = 0xF5700000U | (tmem & 0x1FF);
            _g->words.w1 = 0x07080200U;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = 0xFD700000U;
            _g->words.w1 = tex_off;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            s32 _c;
            _g->words.w0 = G_LOADBLOCK;
            _c = (w * h) - 1;
            if (_c >= 0x800)
            {
              _c = 0x7FF;
            }
            _g->words.w1 = ((_c & 0xFFF) << 12) | F5_G_DL_BRANCH;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          _g = cur++;
          _g->words.w0 = (0xF5700000U | (((w >> 2) & 0x1FF) << 9)) | (tmem & 0x1FF);
          {
            s32 _t = get_shift_s(rec, shift);
            s32 _s = _t;
            _t = get_shift_t(rec, shift);
            _g->words.w1 = make_tile_w1_mf(lvl, clamp_t << 18, mask_t, _s, clamp_s << 8, mask_s, _t);
          }
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          rec->dl_ptr = (F5Ptr32)(u32)cur;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_SETTILESIZE;
            _g->words.w1 = (((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
          }
          ;
          tex_off += (w * h) * 2;
          tmem += ((s32) (w * h)) >> 2;
          w = ((w >> 1) + 3) & 0xFFFC;
          h >>= 1;
          lvl++;
          shift++;
          mask_s--;
          mask_t--;
        }
        while (lvl < ((u32) (rec->levels + startLvl)));
      }
    }
    else
    {
      w = ((((s32) rec->w) >> shift) + 7) & 0xFFF8;
      lvl = startLvl;
      if (lvl < ((u32) (rec->levels + startLvl)))
      {
        do
        {
          TexSubdlGfx *_g;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_RDPLOADSYNC;
            _g->words.w1 = 0;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = 0xF5900000U | (tmem & 0x1FF);
            _g->words.w1 = 0x07080200U;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = 0xFD900000U;
            _g->words.w1 = tex_off;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            s32 _c;
            _g->words.w0 = G_LOADBLOCK;
            _c = (((s32) (w * h)) >> 1) - 1;
            if (_c >= 0x800)
            {
              _c = 0x7FF;
            }
            _g->words.w1 = ((_c & 0xFFF) << 12) | F5_G_DL_BRANCH;
          }
          ;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          _g = cur++;
          _g->words.w0 = (0xF5880000U | (((w >> 3) & 0x1FF) << 9)) | (tmem & 0x1FF);
          {
            s32 _t = get_shift_s(rec, shift);
          s32 _s = _t;
          s32 _s2 = _s;
          u32 _fl = rec->flags;
          s8 _sh = shift;
          TexSubdlGfx *_g2;
          do {
              if (_fl & 0x1000) {
                  _t = (_sh - 1) & 0xF;
                  _s2 = _s;
              } else {
                  _t = _sh;
              }
              _g2 = _g;
          } while (0);
          _g2->words.w1 = make_tile_w1(lvl, clamp_t << 18, mask_t, _s2, clamp_s << 8, mask_s, _t);
          }
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          rec->dl_ptr = (F5Ptr32)(u32)cur;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_SETTILESIZE;
            _g->words.w1 = (((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
          }
          ;
          tex_off += w * h;
          tmem += ((s32) (w * h)) >> 3;
          w = ((w >> 1) + 7) & 0xFFF8;
          h >>= 1;
          lvl++;
          shift++;
          mask_s--;
          mask_t--;
        }
        while (lvl < ((u32) (rec->levels + startLvl)));
      }
    }
      if (loadPal != 0)
      {
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = F5_G_SOMH_TEXTLUT;
          _g->words.w1 = 0;
        }
      }
      break;

    case F5_TEX_FMT_RGBA16:
      w = ((((s32) rec->w) >> shift) + 3) & 0xFFFC;
      h = ((s32) rec->h) >> shift;
      if (rec->flags & F5_TEX_FLAG_LOD_DETAIL)
    {
      TexSubdlGfx *_g;
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      _g = cur++;
      _g->words.w0 = (0xF5100000U | (((w >> 2) & 0x1FF) << 9)) | (tmem & 0x1FF);
      _g->words.w1 = (((((startLvl & 7) << 24) | ((mask_t & 0xF) << 14)) | (((rec->flags & F5_TEX_FLAG_WRAP_T) ? (0xF) : (0)) << 10)) | ((mask_s & 0xF) << 4)) | ((rec->flags & F5_TEX_FLAG_WRAP_S) ? (0xF) : (0));
      if (cur >= (TexSubdlGfx *)(*wm))
      {
        cur->words.w0 = F5_G_JUMP_CHUNK;
        cur->words.w1 = 0;
        cur = dl_chunk_new(wm);
      }
      ;
      {
        TexSubdlGfx *_g = cur++;
        _g->words.w0 = G_SETTILESIZE;
        _g->words.w1 = (((startLvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
      }
      ;
      startLvl += 1;
    }
      lvl = startLvl;
      if (lvl < ((u32) (rec->levels + startLvl)))
    {
      do
      {
        TexSubdlGfx *_g;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_RDPLOADSYNC;
          _g->words.w1 = 0;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = 0xF5100000U | (tmem & 0x1FF);
          _g->words.w1 = 0x07080200U;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = 0xFD100000U;
          _g->words.w1 = tex_off;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          s32 _c;
          _g->words.w0 = G_LOADBLOCK;
          _c = (w * h) - 1;
          if (_c >= 0x800)
          {
            _c = 0x7FF;
          }
          _g->words.w1 = ((_c & 0xFFF) << 12) | F5_G_DL_BRANCH;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        _g = cur++;
        _g->words.w0 = (0xF5100000U | (((w >> 2) & 0x1FF) << 9)) | (tmem & 0x1FF);
        {
          s32 _t = get_shift_s(rec, shift);
          s32 _s = _t;
          _t = get_shift_t(rec, shift);
          _g->words.w1 = make_tile_w1_full(lvl, clamp_t, mask_t, _s, clamp_s, mask_s, _t);
        }
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        rec->dl_ptr = (F5Ptr32)(u32)cur;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_SETTILESIZE;
          _g->words.w1 = (((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
        }
        ;
        if (rec->flags & F5_TEX_FLAG_DUAL_TILE)
        {
          TexSubdlGfx *_g;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          _g = cur++;
          _g->words.w0 = (0xF5100000U | (((w >> 2) & 0x1FF) << 9)) | (tmem & 0x1FF);
          {
            s32 _t = get_shift_s(rec, shift);
            s32 _s = _t;
            _t = get_shift_t(rec, shift);
            _g->words.w1 = make_tile_w1_t1(clamp_t, mask_t, _s, clamp_s, mask_s, _t);
          }
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_SETTILESIZE;
            _g->words.w1 = (0x01000000U | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
          }
          ;
        }
        tex_off += (w * h) * 2;
        tmem += ((s32) (w * h)) >> 2;
        w = ((w >> 1) + 3) & 0xFFFC;
        h >>= 1;
        lvl++;
        mask_s--;
        mask_t--;
        shift++;
      }
      while (lvl < ((u32) (rec->levels + startLvl)));
    }
      if (loadPal != 0)
      {
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = F5_G_SOMH_TEXTLUT;
          _g->words.w1 = 0;
        }
      }
      break;

    case F5_TEX_FMT_RGBA32:
      w = ((((s32) rec->w) >> shift) + 3) & 0xFFFC;
      h = ((s32) rec->h) >> shift;
      lvl = startLvl;
      if (lvl < ((u32) (rec->levels + startLvl)))
    {
      do
      {
        TexSubdlGfx *_g;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_RDPLOADSYNC;
          _g->words.w1 = 0;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = 0xF5180000U | (tmem & 0x1FF);
          _g->words.w1 = 0x07080200U;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = 0xFD180000U;
          _g->words.w1 = tex_off;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        {
          TexSubdlGfx *_g = cur++;
          s32 _c;
          _g->words.w0 = G_LOADBLOCK;
          _c = (w * h) - 1;
          if (_c >= 0x800)
          {
            _c = 0x7FF;
          }
          _g->words.w1 = ((_c & 0xFFF) << 12) | F5_G_DL_BRANCH;
        }
        ;
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        _g = cur++;
        _g->words.w0 = (0xF5180000U | (((w >> 2) & 0x1FF) << 9)) | (tmem & 0x1FF);
        {
          s32 _t = get_shift_s(rec, shift);
          s32 _s = _t;
          _t = get_shift_t(rec, shift);
          _g->words.w1 = make_tile_w1_full(lvl, clamp_t, mask_t, _s, clamp_s, mask_s, _t);
        }
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        ;
        rec->dl_ptr = (F5Ptr32)(u32)cur;
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = G_SETTILESIZE;
          _g->words.w1 = (((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
        }
        ;
        if (rec->flags & F5_TEX_FLAG_DUAL_TILE)
        {
          TexSubdlGfx *_g;
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          _g = cur++;
          _g->words.w0 = (0xF5180000U | (((w >> 2) & 0x1FF) << 9)) | (tmem & 0x1FF);
          {
            s32 _t = get_shift_s(rec, shift);
            s32 _s = _t;
            _t = get_shift_t(rec, shift);
            _g->words.w1 = make_tile_w1_t1(clamp_t, mask_t, _s, clamp_s, mask_s, _t);
          }
          if (cur >= (TexSubdlGfx *)(*wm))
          {
            cur->words.w0 = F5_G_JUMP_CHUNK;
            cur->words.w1 = 0;
            cur = dl_chunk_new(wm);
          }
          ;
          {
            TexSubdlGfx *_g = cur++;
            _g->words.w0 = G_SETTILESIZE;
            _g->words.w1 = (0x01000000U | ((((w - 1) * 4) & 0xFFF) << 12)) | (((h - 1) * 4) & 0xFFF);
          }
          ;
        }
        tex_off += (w * h) * 2;
        tmem += ((s32) (w * h)) >> 2;
        w = ((w >> 1) + 3) & 0xFFFC;
        h >>= 1;
        lvl++;
        mask_s--;
        mask_t--;
        shift++;
      }
      while (lvl < ((u32) (rec->levels + startLvl)));
    }
      if (loadPal != 0)
      {
        if (cur >= (TexSubdlGfx *)(*wm))
        {
          cur->words.w0 = F5_G_JUMP_CHUNK;
          cur->words.w1 = 0;
          cur = dl_chunk_new(wm);
        }
        {
          TexSubdlGfx *_g = cur++;
          _g->words.w0 = F5_G_SOMH_TEXTLUT;
          _g->words.w1 = 0;
        }
      }
      break;

  }

  *pTmem = tmem;
  *pTexOff = tex_off;
  return cur;
}

/* --- member 2: dl_timg_texture_load_commands_emit --- */


static __inline__ u32 skip_dl(u32 dl, u32 *end, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dl = dl_cursor_refill_prev_chunk_when_past_end(dl, end) + 8;
    }
    return dl;
}

#define EMIT_TIMG(dl, end, cmd, addr) { \
    u32 _ptr = (dl); \
    u32 _end = *(end); \
    if (_ptr >= _end) { \
        u32 _prev = *(u32 *)(_end - 0x100); \
        _ptr = _prev + 8; \
        *(end) = _prev + 0x100; \
    } \
    (dl) = _ptr; \
    *(s32 *)(dl) = (cmd); \
    *(s32 *)((dl) + 4) = (addr); \
    (dl) += 8; \
    os_writeback_dcache((void *)_ptr, 0x10); \
}

u32 dl_timg_texture_load_commands_emit(u32 dl, InstRec *rec, s32 mip, u32 start_lv, u8 load_pal, u16 *tmem, s32 *tex_off_p, s32 pal_addr, u32 *dl_end) {
    s32 tex_off;
    u16 tmem_off;
    u32 lv;
    u16 stride;
    u32 h;
    s32 area;

    if (((rec->flags >> 5) & 1) & (start_lv == 1)) {
        return dl;
    }
    tex_off = *tex_off_p;
    tmem_off = *tmem;
    if (start_lv != 0) {
        if (rec->flags & F5_TEX_FLAG_AUX_ALPHA_I4) {
            goto do_case4;
        }
        if (rec->flags & F5_TEX_FLAG_AUX_ALPHA_I8) {
            goto do_case5;
        }
    }

    switch (rec->flags & F5_TEX_FMT_MASK) {
    case F5_TEX_FMT_CI4:
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
            if (pal_addr != 0) {
                u32 _ptr = dl;
                u32 _end = *dl_end;
                if (_ptr >= _end) {
                    u32 _prev = *(u32 *)(_end - 0x100);
                    _ptr = _prev + 8;
                    *dl_end = _prev + 0x100;
                }
                dl = _ptr;
                *(s32 *)dl = 0xFD100000;
                *(s32 *)(dl + 4) = pal_addr;
                os_writeback_dcache((void *)_ptr, 0x10);
            }
            dl = skip_dl(dl + 8, dl_end, 4);
        }
        stride = (((s32)rec->w >> mip) + 0xF) & 0xFFF0;
        h = ((s32)rec->h >> mip) & 0xFFFF;
        if (rec->flags & F5_TEX_FLAG_LOD_DETAIL) {
            dl = skip_dl(dl, dl_end, 2);
        }
        for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
            dl = skip_dl(dl, dl_end, 1);
            EMIT_TIMG(dl, dl_end, 0xFD500000, tex_off);
            dl = skip_dl(dl, dl_end, 4);
            area = stride * h;
            stride = (((u32)stride >> 1) + 0xF) & 0xFFF0U;
            tex_off += area >> 1;
            tmem_off = (tmem_off + (area >> 4)) & 0xFFFF;
            h = (h >> 1) & 0xFFFF;
        }
        break;

    case F5_TEX_FMT_I4:
    do_case4:
        h = ((s32)rec->h >> mip) & 0xFFFF;
        if ((rec->flags & (F5_TEX_FLAG_HAS_ALPHA | F5_TEX_FLAG_CHROMA_KEY)) && !(rec->flags & F5_TEX_FLAG_XLU_INTENSITY)) {
            stride = (((s32)rec->w >> mip) + 7) & 0xFFF8;
            for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
                dl = skip_dl(dl, dl_end, 2);
                EMIT_TIMG(dl, dl_end, 0xFD700000, tex_off);
                dl = skip_dl(dl, dl_end, 3);
                tex_off += (s32)(stride * h);
                tmem_off = (tmem_off + ((s32)(stride * h) >> 3)) & 0xFFFF;
                stride = ((stride >> 1) + 7) & ~7;
                h = (h >> 1) & 0xFFFF;
            }
        } else {
            if (rec->flags & F5_TEX_FLAG_LOD_DETAIL) {
                dl = skip_dl(dl, dl_end, 2);
            }
            stride = (((s32)rec->w >> mip) + 0xF) & 0xFFF0;
            for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
                dl = skip_dl(dl, dl_end, 1);
                EMIT_TIMG(dl, dl_end, 0xFD900000, tex_off);
                dl = skip_dl(dl, dl_end, 4);
                area = stride * h;
                stride = ((stride >> 1) + 0xF) & ~0xF;
                tex_off += area >> 1;
                tmem_off = (tmem_off + (area >> 4)) & 0xFFFF;
                h = (h >> 1) & 0xFFFF;
            }
        }
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
        }
        break;

    case F5_TEX_FMT_CI8:
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
            if (pal_addr != 0) {
                u32 _ptr = dl;
                u32 _end = *dl_end;
                if (_ptr >= _end) {
                    u32 _prev = *(u32 *)(_end - 0x100);
                    _ptr = _prev + 8;
                    *dl_end = _prev + 0x100;
                }
                dl = _ptr;
                *(s32 *)dl = 0xFD100000;
                *(s32 *)(dl + 4) = pal_addr;
                os_writeback_dcache((void *)_ptr, 0x10);
            }
            dl = skip_dl(dl + 8, dl_end, 4);
        }
        stride = (((s32)rec->w >> mip) + 7) & 0xFFF8;
        h = ((s32)rec->h >> mip) & 0xFFFF;
        for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
            dl = skip_dl(dl, dl_end, 2);
            EMIT_TIMG(dl, dl_end, 0xFD500000, tex_off);
            dl = skip_dl(dl, dl_end, 3);
            tex_off += (s32)(stride * h);
            tmem_off = (tmem_off + ((s32)(stride * h) >> 3)) & 0xFFFF;
            stride = ((stride >> 1) + 7) & ~7;
            h = (h >> 1) & 0xFFFF;
        }
        break;

    case F5_TEX_FMT_I8:
    do_case5:
        { u32 flags = rec->flags;
        h = ((s32)rec->h >> mip) & 0xFFFF;
        if ((flags & (F5_TEX_FLAG_HAS_ALPHA | F5_TEX_FLAG_CHROMA_KEY)) && !(flags & F5_TEX_FLAG_XLU_INTENSITY)) {
            stride = (((s32)rec->w >> mip) + 3) & 0xFFFC;
            for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
                dl = skip_dl(dl, dl_end, 2);
                EMIT_TIMG(dl, dl_end, 0xFD700000, tex_off);
                dl = skip_dl(dl, dl_end, 3);
                area = stride * h;
                stride = ((stride >> 1) + 3) & ~3;
                tex_off += area * 2;
                tmem_off = (tmem_off + (area >> 2)) & 0xFFFF;
                h = (h >> 1) & 0xFFFF;
            }
        } else {
            stride = (((s32)rec->w >> mip) + 7) & 0xFFF8;
            for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
                dl = skip_dl(dl, dl_end, 2);
                EMIT_TIMG(dl, dl_end, 0xFD900000, tex_off);
                dl = skip_dl(dl, dl_end, 3);
                tex_off += (s32)(stride * h);
                tmem_off = (tmem_off + ((s32)(stride * h) >> 3)) & 0xFFFF;
                stride = ((stride >> 1) + 7) & ~7;
                h = (h >> 1) & 0xFFFF;
            }
        }
        }
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
        }
        break;

    case F5_TEX_FMT_RGBA16:
        stride = (((s32)rec->w >> mip) + 3) & 0xFFFC;
        h = ((s32)rec->h >> mip) & 0xFFFF;
        if (rec->flags & F5_TEX_FLAG_LOD_DETAIL) {
            dl = skip_dl(dl, dl_end, 2);
        }
        for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
            dl = skip_dl(dl, dl_end, 2);
            EMIT_TIMG(dl, dl_end, 0xFD100000, tex_off);
            dl = skip_dl(dl, dl_end, 3);
            area = stride * h;
            stride = ((stride >> 1) + 3) & ~3;
            tex_off += area * 2;
            tmem_off = (tmem_off + (area >> 2)) & 0xFFFF;
            h = (h >> 1) & 0xFFFF;
        }
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
        }
        break;

    case F5_TEX_FMT_RGBA32:
        stride = (((s32)rec->w >> mip) + 3) & 0xFFFC;
        h = ((s32)rec->h >> mip) & 0xFFFF;
        for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
            dl = skip_dl(dl, dl_end, 2);
            EMIT_TIMG(dl, dl_end, 0xFD180000, tex_off);
            dl = skip_dl(dl, dl_end, 3);
            if (rec->flags & F5_TEX_FLAG_DUAL_TILE) {
                dl = skip_dl(dl, dl_end, 2);
            }
            area = stride * h;
            stride = ((stride >> 1) + 3) & ~3;
            tex_off += area * 2;
            tmem_off = (tmem_off + (area >> 2)) & 0xFFFF;
            h = (h >> 1) & 0xFFFF;
        }
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
        }
        break;
    }

    *tmem = tmem_off;
    *tex_off_p = tex_off;
    return dl;
}

/* --- member 3: free_list_pair_push --- */


void free_list_pair_push(u32 count) {
    u32 i;
    inst_node_pool_pp = (u32)heap_alloc(count * sizeof(InstNode), 0);
    mem_zero_dcache((InstNode **)inst_entry_ptrs, inst_rec_count * 4);
    inst_node_freelist_pp = (u32)inst_node_pool_pp;
    ((InstNode *)inst_node_pool_pp)[0].prev = (u32)(0);
    for (i = 1; i < count; i++) {
        ((InstNode *)inst_node_pool_pp)[i].prev = (u32)&((InstNode *)inst_node_pool_pp)[i - 1];
        ((InstNode *)inst_node_pool_pp)[i - 1].next = (u32)&((InstNode *)inst_node_pool_pp)[i];
    }
    ((InstNode *)inst_node_pool_pp)[i - 1].next = (u32)(0);
    inst_rec_pool_free_list_build();
}

/* --- member 4: coldtbl_find_instance --- */

#ifdef PC_PORT
extern void pc_warn_oob_material(const char *where, u32 idx, u32 limit);
#endif

InstNode *coldtbl_find_instance(u16 rec_idx, s32 mode, u16 *head_idx_p, u8 force_pin) {
#ifdef PC_PORT
    /* PC_PORT: Retail N64 relies on physical RDRAM reads not faulting if a
     * sentinel (0xFFFF) or out-of-range rec_idx ever reaches coldtbl_find_instance;
     * on PC x86-64/Win64 indexing inst_entry_ptrs[0xFFFF] faults or corrupts state. */
    if ((u32)rec_idx >= inst_rec_count) {
        pc_warn_oob_material("coldtbl_find_instance", (u32)rec_idx, inst_rec_count);
        return 0;
    }
#endif
    InstNode *cur = (InstNode *)((F5Ptr32 *)inst_entry_ptrs)[rec_idx];
    while (cur != 0) {
        if (cur->mode_bits == (mode & 3)) {
            u8 st = cur->tex_state;
            if (((st & 0x7F) == 2 && (tex_state_id_edc & 0x80)) ||
                (st == cur->tex_state_copy && !(tex_state_id_edc & 0x80))) {
                cur->age = 0;
                if (head_idx_p != 0) {
                    s32 lane = (coldtbl_ptr.owner_thread != F5_RUNNING_THREAD());
                    F5Ptr32 *arr = (F5Ptr32 *)g_dl_lane_head_ptr_slots;
                    void *head_target = &g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity];
                    if ((void *)arr[lane] != head_target || force_pin != 0) {
                        u16 slot = instpool_pop();
                        InstRec *rec;
                        tex_instance_chain_entries[slot].next = *head_idx_p;
                        *head_idx_p = slot;
                        tex_instance_chain_entries[slot].node_idx = (u16)(cur - (InstNode *)inst_node_pool_pp);
                        cur->pinned++;
                        rec = &((InstRec *)inst_rec_tbl)[rec_idx];
                        if (g_coldtbl_tex_notify_ctx_ptr != 0 && (rec->flags & (F5_TEX_FLAG_DYNAMIC_CACHE | F5_TEX_FLAG_NOTIFY_CB))) {
                            instance_row_store_and_notify(rec, &F5_PTR(u8, cur->block_ptr)[8], cur, 0, 1);
                        }
                    }
                }
                return cur;
            }
        }
        cur = F5_PTR(struct InstNode, cur->next);
    }
    return 0;
}

/* --- member 5: coldtbl_reclaim_one --- */


void coldtbl_reclaim_one(void) {
    u32 i;
    InstNode *best = 0;
    coldtbl_sync_acquire_gate();
    for (i = 0; i < inst_rec_count; i++) {
        InstNode *cur = (InstNode *)((F5Ptr32 *)inst_entry_ptrs)[i];
        while (cur != 0) {
#ifdef PC_PORT
            /* On N64 RDRAM physical address 0 is readable RAM so evicting an unbacked node
             * (block_ptr == 0) is benign; on PC x86-64 dereferencing NULL faults. */
            if (cur->age != 0 && cur->pinned == 0 && cur->block_ptr != 0 && (best == 0 || cur->age >= best->age)) {
#else
            if (cur->age != 0 && cur->pinned == 0 && (best == 0 || cur->age >= best->age)) {
#endif
                best = cur;
            }
            cur = F5_PTR(struct InstNode, cur->next);
        }
    }
    if (best != 0) {
        InstRec *rec = &((InstRec *)inst_rec_tbl)[best->rec_idx];
        if (rec->flags & F5_TEX_FLAG_DYNAMIC_CACHE) {
            rec->u_name.cached_view.cached_ptr = 0;
        }
        free_list_pair_unlink(F5_PTR(void, best->block_ptr));
        if (best->prev != 0) {
            F5_PTR(struct InstNode, best->prev)->next = best->next;
        } else {
            ((F5Ptr32 *)inst_entry_ptrs)[best->rec_idx] = (F5Ptr32)(u32)best->next;
        }
        if (best->next != 0) {
            F5_PTR(struct InstNode, best->next)->prev = best->prev;
        }
        best->next = (InstNode *)inst_node_freelist_pp;
        if (inst_node_freelist_pp != 0) {
            ((InstNode *)inst_node_freelist_pp)->prev = (u32)best;
        }
        best->prev = (u32)(0);
        inst_node_freelist_pp = (u32)(best);
    }
    coldtbl_sync_release_gate();
}

/* --- member 6: inst_bucket_insert --- */


static __inline__ InstNode *alloc_node(u16 rec_idx) {
    InstNode *n = (InstNode *)inst_node_freelist_pp;
    if (n != 0) {
        InstNode *head;
        inst_node_freelist_pp = (u32)F5_PTR(struct InstNode, n->next);
        if (inst_node_freelist_pp != 0) {
            ((InstNode *)inst_node_freelist_pp)->prev = (u32)(0);
        }
        head = (InstNode *)((F5Ptr32 *)inst_entry_ptrs)[rec_idx];
        n->next = (u32)head;
        if (head != 0) {
            head->prev = (u32)n;
        }
        ((F5Ptr32 *)inst_entry_ptrs)[rec_idx] = (F5Ptr32)(u32)n;
    }
    return n;
}

InstNode *inst_bucket_insert(u16 rec_idx, s32 mode, u16 *head_idx_p, u8 force_pin) {
#ifdef PC_PORT
    /* PC_PORT: Guard sentinel / OOB rec_idx before indexing inst_entry_ptrs[] or
     * inst_rec_tbl[] (see coldtbl_find_instance comment). */
    if ((u32)rec_idx >= inst_rec_count) {
        pc_warn_oob_material("inst_bucket_insert", (u32)rec_idx, inst_rec_count);
        return 0;
    }
#endif
    InstNode *node = alloc_node(rec_idx);
    if (node == 0) {
        coldtbl_reclaim_one();
        node = alloc_node(rec_idx);
    }
    if (node != 0) {
        s32 lane;
        F5Ptr32 *head_save_p;
        F5Ptr32 *tail_save_p;
        F5Ptr32 saved_head;
        F5Ptr32 saved_tail;
        F5Ptr32 end_p;
        InstRec *rec;

        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        if (head_idx_p != 0 && (((void *)g_dl_lane_head_ptr_slots[lane] != &g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity]) | (force_pin != 0))) {
            u16 slot = instpool_pop();
            tex_instance_chain_entries[slot].next = *head_idx_p;
            *head_idx_p = slot;
            tex_instance_chain_entries[slot].node_idx = (u16)(node - (InstNode *)inst_node_pool_pp);
            node->pinned = 1;
        } else {
            node->pinned = 0;
        }
        node->block_ptr = (F5Ptr32)0;
        {
            s32 l2 = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            head_save_p = (F5Ptr32 *)&g_dl_lane_head_ptr_slots[l2];
            saved_head = *head_save_p;
            tail_save_p = (F5Ptr32 *)&g_dl_lane_tail_ptr_slots[l2];
            saved_tail = *tail_save_p;
            *head_save_p = (F5Ptr32)(u32)&node->block_ptr;
        }
        {
            F5Ptr32 tail_tmp;
            *tail_save_p = (F5Ptr32)(u32)&tail_tmp;
            tex_subdl_cmd_writer(dl_chunk_new(&end_p), rec_idx, mode, &node->tex_state_copy, &end_p);
        }
        node->age = 0;
        node->rec_idx = rec_idx;
        *head_save_p = saved_head;
        *tail_save_p = saved_tail;
        node->mode_bits = mode & 3;
        node->tex_state = tex_state_id_edc;
        node->accum_w_save = dl_tex_blend_mode;
        rec = &((InstRec *)inst_rec_tbl)[rec_idx];
        if (g_coldtbl_tex_notify_ctx_ptr != 0 && (rec->flags & (F5_TEX_FLAG_DYNAMIC_CACHE | F5_TEX_FLAG_NOTIFY_CB))) {
            instance_row_store_and_notify(rec, &F5_PTR(u8, node->block_ptr)[8], node, 0, node->pinned == 1);
        }
    }
    return node;
}

/* --- member 7: dl_instance_material_state_emit --- */


Gfx *dl_instance_material_state_emit(Gfx *pGfxCur, u16 instIdxWord, s32 instKeyBWord, s32 instKeyCWord, F5Ptr32 *ppGfxLimit, u8 stateModeWord) {
    InstNode *inst;

#ifdef PC_PORT
    /* PC_PORT: Guard sentinel (0xFFFF) / OOB instIdxWord before acquiring the
     * coldtbl gate and indexing inst_rec_tbl[] (retail N64 RDRAM reads do not fault). */
    if ((u32)instIdxWord >= inst_rec_count) {
        pc_warn_oob_material("dl_instance_material_state_emit", (u32)instIdxWord, inst_rec_count);
        return pGfxCur;
    }
#endif
    coldtbl_sync_acquire_gate();
    inst = coldtbl_find_instance(instIdxWord, instKeyBWord, F5_PTR(u16, instKeyCWord), 0);
    if (inst == 0) {
        inst = inst_bucket_insert(instIdxWord, instKeyBWord, F5_PTR(u16, instKeyCWord), 0);
        if (inst == 0) {
            goto done;
        }
    }

    if (stateModeWord == 0) {
        InstRec *rec = &((InstRec *)inst_rec_tbl)[instIdxWord];
        if (pGfxCur >= (Gfx *)*ppGfxLimit) {
            pGfxCur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            pGfxCur->words.dl_arg_word = 0;
            pGfxCur = dl_chunk_new(ppGfxLimit);
        }
        if (rec->flags & F5_TEX_FLAG_MAT_TINT) {
            {
                Gfx *_g = pGfxCur++;
                _g->words.dl_cmd_word = F5_MW_POST_LIGHT_TINT;
                _g->words.dl_arg_word = (rec->p0 << 24) | (rec->p1 << 16) | (rec->p2 << 8) | 0xFF;
            }
            g_dl_modrgba_reset_latch = 1;
        } else if (g_dl_modrgba_reset_latch != 0) {
            {
                Gfx *_g = pGfxCur++;
                _g->words.dl_cmd_word = F5_MW_POST_LIGHT_TINT;
                _g->words.dl_arg_word = -1;
            }
            g_dl_modrgba_reset_latch = 0;
        }

        if (g_dl_tex_cur_fmt != rec->fmt) {
            if (pGfxCur >= (Gfx *)*ppGfxLimit) {
                pGfxCur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
                pGfxCur->words.dl_arg_word = 0;
                pGfxCur = dl_chunk_new(ppGfxLimit);
            }
            {
                Gfx *_g = pGfxCur++;
                _g->words.dl_cmd_word = (((rec->fmt - 1) & 7) << 11) | 0xBB000002U;
                _g->words.dl_arg_word = 0;
            }
            g_dl_tex_cur_fmt = rec->fmt;
        }

        if (rec->flags & F5_TEX_FLAG_ENVMAP) {
            if (pGfxCur >= (Gfx *)*ppGfxLimit) {
                pGfxCur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
                pGfxCur->words.dl_arg_word = 0;
                pGfxCur = dl_chunk_new(ppGfxLimit);
            }
            {
                Gfx *_g = pGfxCur++;
                _g->words.dl_cmd_word = F5_MW_CALCST_SCALE;
                _g->words.dl_arg_word = ((s32)((f32)rec->w * g_dl_tex_coord_scale * 32.0f) << 16) |
                         (s32)((f32)rec->h * g_dl_tex_coord_scale * 32.0f);
            }
        }

        if (pGfxCur >= (Gfx *)*ppGfxLimit) {
            pGfxCur->words.dl_cmd_word = F5_G_JUMP_CHUNK;
            pGfxCur->words.dl_arg_word = 0;
            pGfxCur = dl_chunk_new(ppGfxLimit);
        }
        {
            Gfx *_g = pGfxCur++;
            _g->words.dl_cmd_word = F5_MW_PENDING_SUBDL;
            _g->words.dl_arg_word = (u32)inst->block_ptr;
        }
    } else {
        Gfx *p = pGfxCur;
        u32 i;
        for (i = 0; i < 2; i++) {
            p = ((Gfx *)dl_cursor_refill_prev_chunk_when_past_end(p, ppGfxLimit)) + 1;
        }
        p->words.dl_arg_word = (u32)inst->block_ptr;
        pGfxCur = p;
    }

    tex_state_id_edc = inst->tex_state;
    dl_tex_blend_mode = inst->accum_w_save;
done:
    coldtbl_sync_release_gate();
    return pGfxCur;
}
/* --- member 8: coldtbl_instance_row_flush --- */


void coldtbl_instance_row_flush(u16 *coldSlotPtr) {
    s32 *instRecPtr;
    s32 *pChainEntry;
        void *nodeRecNotifyPtr;
    InstNode *nodeRecPtr;

    if (*coldSlotPtr != 0xFFFF) {
        coldtbl_sync_acquire_gate();
        pChainEntry = &(((s32 *)tex_instance_chain_entries))[*coldSlotPtr];
        do {
            nodeRecPtr = (InstNode *)(((((ColdTblChainEntry *)pChainEntry)->node_idx) * 0x18) + inst_node_pool_pp);
            nodeRecPtr->pinned--;
            if (nodeRecPtr->pinned == 0) {
                ((InstNode *)(((((ColdTblChainEntry *)pChainEntry)->node_idx) * 0x18) + inst_node_pool_pp))->age = 0;
                nodeRecNotifyPtr = (void *)(((((ColdTblChainEntry *)pChainEntry)->node_idx) * 0x18) + inst_node_pool_pp);
                instRecPtr = inst_rec_tbl + (((InstNode *)nodeRecNotifyPtr)->rec_idx * 0x28);
                if ((g_coldtbl_tex_notify_ctx_ptr != 0) && (*instRecPtr & 0x20080)) {
                    instance_row_store_and_notify(instRecPtr, 0, nodeRecNotifyPtr, 1, 1);
                }
            }
            if ((*(u16 *)(pChainEntry)) == 0xFFFF) {
                break;
            }
            pChainEntry = &(((s32 *)tex_instance_chain_entries))[(*(u16 *)(pChainEntry))];
        } while (1);
        (*(u16 *)(pChainEntry)) = (u16) inst_rec_tbl_w;
        inst_rec_tbl_w = *coldSlotPtr;
        *coldSlotPtr = 0xFFFF;
        coldtbl_sync_release_gate();
    }
}

/* --- member 9: obj_texture_instance_coldtbl_register --- */
typedef struct TexRegisterRenderNode {
    u32 pad_00;
    u32 pad_04;
    u32 dl_cmd;
    s32 flags;
    u32 pad_10;
    u32 color;
    u32 pad_18;
    u32 alloc_byte_view;
    u32 owner;
    u32 verts;
    u8 pad_28[0x06];
    u16 inst_head;
    u8 pad_30[0x14];
} TexRegisterRenderNode;
typedef struct TexMatSlot {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 inst_idx;
} TexMatSlot;


void obj_texture_instance_coldtbl_register(TexRegisterRenderNode *obj) {
    u8 saved_state;
    ColdTblFlaggedTexOwner *sub_b;
    ColdTblTexOwner *sub_a;
    s32 mode;
    u16 tex_idx;
    s32 rec_idx;
    u16 *head_p;

    coldtbl_sync_acquire_gate();
    saved_state = tex_state_id_edc;
    if (!(obj->dl_cmd & F5_RNODE_FLAG_ALT_STATE_SKIP) && g_coldtbl_tex_state_alt_flag != 0) {
        tex_state_id_edc = 0x82;
    } else {
        tex_state_id_edc = 1;
    }
    sub_b = 0;
    sub_a = 0;
    mode = 2;
    if (obj->dl_cmd & F5_RNODE_FLAG_TEX_MODE_B) {
        sub_a = F5_PTR(ColdTblTexOwner, obj->owner);
        tex_idx = sub_a->tex_idx;
    } else if (obj->dl_cmd & (F5_RNODE_FLAG_TEX_MODE_C_ALT | F5_RNODE_FLAG_TEX_MODE_C)) {
        sub_b = F5_PTR(ColdTblFlaggedTexOwner, obj->owner);
        tex_idx = sub_b->tex_idx;
    }
    rec_idx = ((TexMatSlot *)texmat_table)[tex_idx].inst_idx;
    {
        InstRec *tbl = (InstRec *)inst_rec_tbl;
        InstRec *rec = &tbl[rec_idx];
        if ((rec->flags) & F5_TEX_FLAG_XLU_MASK) {
            mode = 3;
        }
    }
    if (sub_a != 0 || (sub_b != 0 && (sub_b->flags & 1))) {
        mode |= 8;
    }
    head_p = &obj->inst_head;
    if (coldtbl_find_instance((u16)rec_idx, mode, head_p, 1) == 0) {
        inst_bucket_insert((u16)rec_idx, mode, head_p, 1);
    }
    obj->dl_cmd |= F5_RNODE_FLAG_TEX_REGISTERED;
    tex_state_id_edc = saved_state;
    coldtbl_sync_release_gate();
}

/* --- member 10: texture_upload_mip_levels_swizzled --- */

u8 *texture_upload_mip_levels_swizzled(u8 *dst, u32 flags, u32 w, u32 h, u32 levels, F5Ptr32 *src_ptrs, u8 *pal_key) {
    u32 lv;
    u32 y;
    u32 x;
    u32 swiz;
    u16 stride;
    u32 last16 = 0;
    u32 key_s0;
    u8 *src;
    u32 off;

    if (((flags >> 5) & 1) & (levels == 1)) {
        return dst;
    }

    switch (flags & 7) {
    case F5_TEX_FMT_I4:
        if ((s32)flags < 0) {
            stride = (w + 7) & 0xFFF8;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; (s32)x < stride; x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & 0xFFF8;
            }
        } else if (flags & 0x40000000) {
            stride = (w + 7) & 0xFFF8;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                key_s0 = pal_key[0] & 0xF0;
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        u8 raw = (x & 1) ? ((*src++ & 0xF) * 16) : (*src & 0xF0);
                        u8 *p;
                        u32 out;
                        last16 = raw;
                        p = &dst[x ^ swiz];
                        out = last16;
                        if (last16 != (u16)key_s0) {
                            out = last16 | 0xF;
                        }
                        *p = out;
                    }
                    for (; (s32)x < stride; x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & 0xFFF8;
            }
        } else {
            stride = (w + 0xF) & 0xFFF0;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 4;
                    for (x = 0; x < ((w + 1) >> 1); x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; (s32)x < (u16)(stride >> 1); x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += (u16)(stride >> 1);
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 0xF) & 0xFFF0;
            }
        }
        return dst;

    case F5_TEX_FMT_CI4:
        stride = (w + 0xF) & 0xFFF0;
        for (lv = 0; lv < levels; lv++) {
            src = (u8 *)src_ptrs[lv];
            for (y = 0; y < h; y++) {
                swiz = (y & 1) * 4;
                for (x = 0; x < ((w + 1) >> 1); x++) {
                    dst[x ^ swiz] = *src++;
                }
                for (; (s32)x < (u16)(stride >> 1); x++) {
                    dst[x ^ swiz] = 0;
                }
                dst += (u16)(stride >> 1);
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 0xF) & 0xFFF0;
        }
        return dst;

    case F5_TEX_FMT_I8:
        if ((s32)flags < 0) {
            stride = (w + 3) & 0xFFFC;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p = dst + (x ^ swiz) * 2;
                        p[0] = *src++;
                        p[1] = *src++;
                    }
                    for (; (s32)x < stride; x++) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        *p = 0;
                    }
                    dst += stride * 2;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 3) & 0xFFFC;
            }
        } else if (flags & 0x40000000) {
            key_s0 = pal_key[0];
            stride = (w + 3) & 0xFFFC;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p = dst + (x ^ swiz) * 2;
                        p[0] = *src;
                        p[1] = (key_s0 != *src) ? 0xFF : 0;
                        src++;
                    }
                    for (; (s32)x < stride; x++) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        *p = 0;
                    }
                    dst += stride * 2;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 3) & 0xFFFC;
            }
        } else {
            stride = (w + 7) & 0xFFF8;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; (s32)x < stride; x++) {
                        dst[x ^ swiz] = src[-1];
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & 0xFFF8;
            }
        }
        return dst;

    case F5_TEX_FMT_CI8:
        stride = (w + 7) & 0xFFF8;
        for (lv = 0; lv < levels; lv++) {
            src = (u8 *)src_ptrs[lv];
            for (y = 0; y < h; y++) {
                swiz = (y & 1) * 4;
                for (x = 0; x < w; x++) {
                    dst[x ^ swiz] = *src++;
                }
                for (; (s32)x < stride; x++) {
                    dst[x ^ swiz] = 0;
                }
                dst += stride;
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 7) & 0xFFF8;
        }
        return dst;

    case F5_TEX_FMT_RGBA16:
        stride = (w + 3) & 0xFFFC;
        for (lv = 0; lv < levels; lv++) {
            src = (u8 *)src_ptrs[lv];
            if ((flags & ((u32)1 << 31))) {
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w;) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        u8 b0, b1;
                        u32 val;
                        x++;
                        b0 = src[0];
                        b1 = src[1];
                        src += 2;
                        val = (b0 >> 7) | ((b0 << 9) | (b1 << 1));
                        last16 = F5_BE16(val & 0xFFFF);
                        *p = F5_BE16(val);
                    }
                    for (; (s32)x < stride; x++) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        *p = last16;
                    }
                    dst += stride * 2;
                }
            } else if (flags & 0x40000000) {
                u32 tmp_k = ((pal_key[0] << 8) & 0xF800) | ((pal_key[1] * 8) & 0x7C0);
                s32 key16 = ((pal_key[2] >> 2) & 0x3E) | tmp_k;
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w;) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        u8 b0, b1;
                        x++;
                        b0 = src[0];
                        b1 = src[1];
                        src += 2;
                        last16 = ((b0 << 9) | (b1 << 1)) & 0xFFFF;
                        *p = F5_BE16(last16 | (last16 != key16));
                    }
                    {
                        {
                            u32 nz = (last16 != key16);
                            last16 = (u16)F5_BE16(last16 | nz);
                        }
                        for (; (s32)x < stride; x++) {
                            u16 *p = &((u16 *)dst)[x ^ swiz];
                            *p = last16;
                        }
                    }
                    dst += stride * 2;
                }
            } else {
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w;) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        u8 b0, b1;
                        u32 val;
                        x++;
                        b0 = src[0];
                        b1 = src[1];
                        src += 2;
                        val = (b0 << 9) | (b1 << 1) | 1;
                        last16 = F5_BE16(val & 0xFFFF);
                        *p = F5_BE16(val);
                    }
                    for (; (s32)x < stride; x++) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        *p = last16;
                    }
                    dst += stride * 2;
                }
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 3) & 0xFFFC;
        }
        return dst;

    case F5_TEX_FMT_RGBA32:
        stride = (w + 3) & 0xFFFC;
        for (lv = 0; lv < levels; lv++) {
            src = (u8 *)src_ptrs[lv];
            if ((flags & ((u32)1 << 31))) {
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 b0;
                        u8 *p;
                        off = (x ^ swiz) * 4;
                        b0 = *src++;
                        p = dst + off;
                        p[0] = b0;
                        p[1] = *src++;
                        p[2] = *src++;
                        p += 3;
                        *p = *src++;
                    }
                    for (; (s32)x < stride; x++) {
                        u32 *p = (u32 *)(dst + (x ^ swiz) * 4);
                        *p = 0;
                    }
                    dst += stride * 4;
                }
            } else if (flags & 0x40000000) {
                u8 k0;
                u8 k2;
                key_s0 = pal_key[1];
                k0 = pal_key[0];
                k2 = pal_key[2];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 b0;
                        u8 *p;
                        off = (x ^ swiz) * 4;
                        b0 = *src++;
                        p = dst + off;
                        p[0] = b0;
                        p[1] = *src++;
                        p[2] = *src++;
                        p += 3;
                        *p = (src[0] == k0 && src[1] == key_s0 && src[2] == k2) ? 0 : 0xFF;
                    }
                    for (; (s32)x < stride; x++) {
                        u32 *p = (u32 *)(dst + (x ^ swiz) * 4);
                        *p = 0;
                    }
                    dst += stride * 4;
                }
            } else {
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 b0;
                        u8 *p;
                        off = (x ^ swiz) * 4;
                        b0 = *src++;
                        p = dst + off;
                        p[0] = b0;
                        p[1] = *src++;
                        p[2] = *src++;
                        p += 3;
                        *p = 0xFF;
                    }
                    for (; (s32)x < stride; x++) {
                        u32 *p = (u32 *)(dst + (x ^ swiz) * 4);
                        *p = F5_BE_BYTES32(0xFF);
                    }
                    dst += stride * 4;
                }
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 3) & 0xFFFC;
        }
        return dst;
    }

    return dst;
}

/* --- member 11: coldtbl_init --- */


void coldtbl_init(u16 n_recs, u16 n_pals, u32 n_nodes) {
    s32 i;
    inst_rec_count = n_recs;
    palette_entry_count_h = n_pals;
    inst_rec_tbl = (u32)heap_alloc(inst_rec_count * sizeof(InstRec), 0);
    palette_table = (F5Ptr32)(u32)heap_alloc(palette_entry_count_h * 4, 0);
    inst_entry_ptrs = (u32)heap_alloc(inst_rec_count * 4, 0);
    mem_zero_dcache((InstRec *)inst_rec_tbl, inst_rec_count * sizeof(InstRec));
    mem_zero_dcache((u32 *)palette_table, palette_entry_count_h * 4);
    for (i = 0; i < (s32)inst_rec_count; i++) {
        ((InstRec *)inst_rec_tbl)[i].flags = 0xFFFFFFFFU;
    }
    palette_entry_count = 0;
    inst_rec_alloc_cursor = 0;
    texel_rewind_cur = coldtbl_ptr.texel_base;
    ci_palette_rewind_cur = coldtbl_ptr.pal_base;
    free_list_pair_push(n_nodes);
}

/* --- member 12: alloc_texture_records --- */

typedef struct TexMatEntry {
    u16 f_0;
    u16 mat_id;
} TexMatEntry;


static __inline__ u16 alloc_pal(u32 paletteWord, u32 texFormatWord, u8 *pPaletteBuf) {
    if (!(paletteWord & 0xF0000000U)) {
        return (u16)paletteWord;
    }
    {
        s32 n_entries;
        u16 p;
        if ((texFormatWord & 7) == 0) {
            n_entries = 0x10;
        } else if ((texFormatWord & 7) == 1) {
            n_entries = 0x100;
        } else {
            return 0xFFFF;
        }
        p = palette_entry_count++;
        if (texFormatWord & 0x10000) {
            return p;
        }
        ci_palette_rewind_cur -= (n_entries * 2);
        ((u32 *)palette_table)[p] = ci_palette_rewind_cur;
        texture_rec_fill_from_format(ci_palette_rewind_cur, texFormatWord, paletteWord, n_entries, pPaletteBuf);
        return p;
    }
}

u16 alloc_texture_records(u32 *pTexWordArr, u32 paletteWord, u16 texWidthWord, u16 texHeightWord, u32 texFormatWord, u8 texFmtByteWord, u8 mipLevelsWord, u8 *pPaletteBuf, s8 *pRecNameStr) {
    s32 s0;
    u16 idx;
    InstRec *rec;
    u32 off;

    if (!(texFormatWord & 0x100)) {
        for (s0 = 0; s0 < inst_rec_count; s0++) {
            if (((InstRec *)inst_rec_tbl)[s0].flags != 0xFFFFFFFFU && string_compare_max_len_bound(((InstRec *)inst_rec_tbl)[s0].u_name.name, pRecNameStr, 0x10) == 0) {
                return (u16)s0;
            }
        }
    }

    idx = inst_rec_alloc_cursor++;
    rec = &((InstRec *)inst_rec_tbl)[idx];
    rec->fmt = texFmtByteWord;
    rec->flags = texFormatWord;
    rec->w = (u8)texWidthWord;
    rec->h = (u8)texHeightWord;
    rec->aux_off = 0;
    rec->levels = mipLevelsWord;
    record_name_field_copy(rec->u_name.name, pRecNameStr, 0x10);
    if (pPaletteBuf != 0) {
        rec->p0 = pPaletteBuf[0];
        rec->p1 = pPaletteBuf[1];
        rec->p2 = pPaletteBuf[2];
    }

    off = texel_rewind_cur;
    if (!(texFormatWord & F5_TEX_FLAG_ALIAS_TEX)) {
        rec->tex_off = off;
        if (!(texFormatWord & F5_TEX_FLAG_DYNAMIC_CACHE)) {
            off = texture_upload_mip_levels_swizzled(off, texFormatWord, texWidthWord, texHeightWord, texFmtByteWord, pTexWordArr, pPaletteBuf);
            if (texFormatWord & F5_TEX_FLAG_AUX_ALPHA_I4) {
                off = texture_upload_mip_levels_swizzled(off, 4, (u32)texWidthWord >> mipLevelsWord, (u32)texHeightWord >> mipLevelsWord, 1, pTexWordArr + 1, 0);
            } else if (texFormatWord & F5_TEX_FLAG_AUX_ALPHA_I8) {
                off = texture_upload_mip_levels_swizzled(off, 5, (u32)texWidthWord >> mipLevelsWord, (u32)texHeightWord >> mipLevelsWord, 1, pTexWordArr + 1, 0);
            } else if (texFormatWord & F5_TEX_FLAG_AUX_LAYER) {
                off = texture_upload_mip_levels_swizzled(off, texFormatWord, (u32)texWidthWord >> mipLevelsWord, (u32)texHeightWord >> mipLevelsWord, 1, pTexWordArr + 1, 0);
            }
            off = (off + 0xF) & ~0xF;
        }
        texel_rewind_cur = off;
        rec->pal_id = alloc_pal(paletteWord, texFormatWord, pPaletteBuf);
    } else {
        u16 mid = ((TexMatEntry *)texmat_table)[*pTexWordArr].mat_id;
        rec->tex_off = ((InstRec *)inst_rec_tbl)[mid].tex_off;
        rec->pal_id = ((InstRec *)inst_rec_tbl)[mid].pal_id;
    }
    return idx;
}

/* --- member 13: tex_subdl_cmd_writer --- */


#define DL_CHECK_END(cur, wm) \
    if ((cur) >= (Gfx *)*(wm)) { \
        (cur)->words.dl_cmd_word = F5_G_JUMP_CHUNK; \
        (cur)->words.dl_arg_word = 0; \
        (cur) = dl_chunk_new((wm)); \
    }

#define EMIT_GFX(cur, hi, lo) \
    { \
        Gfx *_g = (cur)++; \
        _g->words.dl_cmd_word = (hi); \
        _g->words.dl_arg_word = (lo); \
    }

Gfx *tex_subdl_cmd_writer(Gfx *cur, u16 rec_idx, s32 mode, u8 *out_state, F5Ptr32 *wm) {
    u16 timgAddrOutWord = 0;
    InstRec *rec = &((InstRec *)inst_rec_tbl)[rec_idx];
    u32 texOffWord = rec->tex_off;
    u32 tbl_idx;
    u8 st;

    cur = tex_subdl_emitter(cur, rec, 0, 0, 1, &timgAddrOutWord, &texOffWord, wm);
    if (rec->flags & (F5_TEX_FLAG_AUX_LAYER | F5_TEX_FLAG_AUX_ALPHA_I4 | F5_TEX_FLAG_AUX_ALPHA_I8)) {
        cur = tex_subdl_emitter(cur, rec, rec->levels, 1, 0, &timgAddrOutWord, &texOffWord, wm);
    }
    DL_CHECK_END(cur, wm);
    EMIT_GFX(cur, F5_G_SOMH_TEXTLOD, ((rec->flags & (F5_TEX_FLAG_MIPMAP | F5_TEX_FLAG_LOD_DETAIL | F5_TEX_FLAG_LOD_SHARPEN)) != 0) << 16);
    DL_CHECK_END(cur, wm);
    if (rec->flags & F5_TEX_FLAG_LOD_DETAIL) {
        cur->words.dl_cmd_word = F5_G_SOMH_TEXTDETAIL;
        cur->words.dl_arg_word = 0x40000U;
    } else if (rec->flags & F5_TEX_FLAG_LOD_SHARPEN) {
        cur->words.dl_cmd_word = F5_G_SOMH_TEXTDETAIL;
        cur->words.dl_arg_word = 0x20000U;
    } else {
        cur->words.dl_cmd_word = F5_G_SOMH_TEXTDETAIL;
        cur->words.dl_arg_word = 0;
    }
    cur++;
    tbl_idx = ((rec->flags & (F5_TEX_FLAG_MIPMAP | F5_TEX_FLAG_LOD_DETAIL)) != 0) * 4;
    if (rec->flags & (F5_TEX_FLAG_HAS_ALPHA | F5_TEX_FLAG_XLU_INTENSITY)) {
        tbl_idx = (tbl_idx | 2) & 0xFFFF;
    }
    if (rec->flags & F5_TEX_FLAG_AUX_LAYER) {
        tbl_idx |= 0x10;
    }
    if (rec->flags & (F5_TEX_FLAG_AUX_ALPHA_I4 | F5_TEX_FLAG_AUX_ALPHA_I8)) {
        tbl_idx |= 0xA;
    }
    if (mode & 1) {
        tbl_idx |= 1;
    }
    if (mode & 2) {
        tbl_idx |= 0x80;
    }
    DL_CHECK_END(cur, wm);
    if (rec->flags & (F5_TEX_FLAG_CHROMA_KEY | F5_TEX_FLAG_ALPHA_CUT_LO)) {
        u32 lo;
        EMIT_GFX(cur, F5_G_SOML_ALPHACOMPARE, 1);
        dl_tex_blend_mode = 1;
        tbl_idx |= 0x20;
        DL_CHECK_END(cur, wm);
        lo = (rec->flags & F5_TEX_FLAG_ALPHA_CUT_LO) ? 0x3F : 0x80;
        EMIT_GFX(cur, G_SETBLENDCOLOR, lo);
    } else {
        EMIT_GFX(cur, F5_G_SOML_ALPHACOMPARE, 0);
        dl_tex_blend_mode = 0;
    }
    st = tex_subdl_cmd_writer_table[tbl_idx & 0x3F];
    *out_state = st;
    if (!(tex_state_id_edc & 0x80)) {
        tex_state_id_edc = st;
        if ((st & 0x7F) != 2) {
            if (rec->flags & F5_TEX_FLAG_AUX_LAYER) {
                tbl_idx |= 0x40;
            }
            if (rec->flags & (F5_TEX_FLAG_AUX_LAYER | F5_TEX_FLAG_AUX_ALPHA_I4 | F5_TEX_FLAG_AUX_ALPHA_I8)) {
                tex_state_id_edc = 2;
                *out_state = 2;
            }
        }
    } else {
        tbl_idx |= 0x40;
    }
    DL_CHECK_END(cur, wm);
    cur->words = pair_table[tbl_idx].words;
    cur++;
    cur->words.dl_cmd_word = G_ENDDL;
    cur->words.dl_arg_word = 0xFFFFFFFFU;
    return cur;
}

/* --- member 14: tex_desc_relay --- */


s32 tex_desc_relay(s32 texRecordKindWord, s32 texDescWord) {
    ColdTblState *pState = &coldtbl_ptr;
    s32 seq = (u16) pState->tex_rec_seq++;
    tex_record_alloc_gate(seq, texRecordKindWord, texDescWord);
    return seq;
}
/* --- member 15: get_palette_texel_cursor_gap --- */

s32 get_palette_texel_cursor_gap(void) {
    return ci_palette_rewind_cur - texel_rewind_cur;
}

/* --- member 16: texmat_inst_palette_fill_from_format --- */

void texmat_inst_palette_fill_from_format(u16 texmatIdx, s32 srcPixels, s32 pixelCount) {
    u16 palId;
    void *texmatEntryPtr;
    void *instRecPtr;

    texmatEntryPtr = ((texmatIdx & 0xFFFF) * 4) + texmat_table;
    if ((*(u16 *)(texmatEntryPtr)) & 1) {
        instRecPtr = inst_rec_tbl + ((((TexMatSlot *)texmatEntryPtr)->inst_idx) * 0x28);
        palId = (((InstRec *)instRecPtr)->pal_id);
        if (palId != 0xFFFF) {
            texture_rec_fill_from_format(((u16 *)((u32 *)palette_table)[palId]), (*(s32 *)(instRecPtr)), F5_PTR(u8, srcPixels), (s32) (s16) pixelCount, 0);
        }
    }
}

/* --- member 17: texmat_link_consumer_a --- */

void texmat_link_consumer_a(u32 rec_key, u32 stored_val)
{
  u16 inst_idx = ((TexMatSlot *)texmat_table)[rec_key & 0xffff].inst_idx;
  ((InstRec *)inst_rec_tbl)[inst_idx].tex_off = stored_val;
  return;
}

/* --- member 18: texmat_link_consumer_b --- */


u32 texmat_link_consumer_b(u32 texmatIndexWord) {
    void *texmatRecPtr;
    void *instRecPtr;
    u16 paletteIndexWord;

    texmatRecPtr = (void *)(((texmatIndexWord & 0xFFFF) * 4) + texmat_table);
    if ((*(u16 *)texmatRecPtr) & 1) {
        instRecPtr = (void *)(inst_rec_tbl + ((((TexMatSlot *)texmatRecPtr)->inst_idx) * 0x28));
        paletteIndexWord = ((InstRec *)instRecPtr)->pal_id;
        if (paletteIndexWord != 0xFFFF) {
            return ((u32 *)palette_table)[paletteIndexWord];
        }
    }
    return 0;
}

/* --- member 19: texture_mip_chain_upload_with_extra_level --- */


s32 texture_mip_chain_upload_with_extra_level(s32 dst, u32 flags, u32 w, u32 h, u32 levels, s32 levelShift, F5Ptr32 *srcPtrs, void *palKey) {
    dst = (s32)texture_upload_mip_levels_swizzled(F5_PTR(u8, dst), flags, w, h, levels, srcPtrs, palKey);
    if (flags & F5_TEX_FLAG_AUX_ALPHA_I4) {
        dst = texture_upload_mip_levels_swizzled(((u32)dst), 4, w >> levelShift, h >> levelShift, 1, srcPtrs + 1, 0);
    } else if (flags & F5_TEX_FLAG_AUX_ALPHA_I8) {
        dst = texture_upload_mip_levels_swizzled(((u32)dst), 5, w >> levelShift, h >> levelShift, 1, srcPtrs + 1, 0);
    } else if (flags & F5_TEX_FLAG_AUX_LAYER) {
        dst = texture_upload_mip_levels_swizzled(((u32)dst), flags, w >> levelShift, h >> levelShift, 1, srcPtrs + 1, 0);
    }
    return dst;
}

/* --- member 20: dl_advance_cursor_by_count_refilling --- */

int dl_advance_cursor_by_count_refilling(int dlCursor,u32 dlEndPtr,u32 stepCount)

{
  u32 stepIdx;
  
  stepIdx = 0;
  if (stepCount != 0) {
    do {
      dlCursor = dl_cursor_refill_prev_chunk_when_past_end(dlCursor,dlEndPtr);
      dlCursor = dlCursor + 8;
      stepIdx = stepIdx + 1;
    } while (stepIdx < stepCount);
  }
  return dlCursor;
}

/* --- member 21: dl_cursor_refill_prev_chunk_when_past_end --- */

u32 dl_cursor_refill_prev_chunk_when_past_end(u32 dlCursor,u32 *dlEndPtr)

{
  int prevChunkPtr;
  
  if (*dlEndPtr <= dlCursor) {
    prevChunkPtr = *(int *)(*dlEndPtr - 0x100);
    dlCursor = prevChunkPtr + 8;
    *dlEndPtr = prevChunkPtr + 0x100;
  }
  return dlCursor;
}

/* --- member 22: instance_notify_ctx_ptr_store --- */

void instance_notify_ctx_ptr_store(u32 ctxWord)

{
  g_coldtbl_tex_notify_ctx_ptr = ctxWord;
  return;
}

/* --- member 23: coldtbl_instance_flush_and_clear_obj_flag --- */

void coldtbl_instance_flush_and_clear_obj_flag(HobNode *objRec)
{
  coldtbl_sync_acquire_gate();
  coldtbl_instance_row_flush((u16 *)&objRec->u2c.slot.inst_slot_idx);
  objRec->flags &= 0xfffffbffU;
  coldtbl_sync_release_gate();
}

/* --- member 24: tex_record_alloc_gate --- */
typedef struct TexDesc {
    /* 0x00 */ u32 pixels;
    /* 0x04 */ u32 aux_pixels;
    /* 0x08 */ u32 pad_08;
    /* 0x0c */ u8 pad_0c[0xc];
    /* 0x18 */ u32 pad_18;
    /* 0x1c */ u8 pad_1c[0x4];
    /* 0x20 */ u32 palette;
    /* 0x24 */ u32 name_ptr;
    /* 0x28 */ u16 tile_w;
    /* 0x2a */ u16 tile_h;
    /* 0x2c */ s8 mips;
    /* 0x2d */ u8 fmt;
    /* 0x2e */ u8 pad_2e[0x2];
    /* 0x30 */ s32 flags;
    /* 0x34 */ F5ColorRGBA color;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3c */ s32 ref_count;
} TexDesc;

void tex_record_alloc_gate(s32 texmatIndex, TexMatSlot *texRecordOut, TexDesc *texDesc) {
    TexMatSlot *texmatEntry;

    if (texDesc != NULL) {
        texRecordOut->inst_idx = alloc_texture_records(texDesc, texDesc->palette, texDesc->tile_w, texDesc->tile_h, texDesc->flags, (s32)(u8)texDesc->mips, (s32)texDesc->fmt, &texDesc->color, texDesc->name_ptr);
        texRecordOut->flags |= 1;
    }
    texmatEntry = (TexMatSlot *)((u32)(texmatIndex * (s32)sizeof(TexMatSlot)) + (u32)texmat_table);
    texmatEntry->flags = (u16)(texRecordOut->flags | 2);
    texmatEntry->inst_idx = texRecordOut->inst_idx;
}

/* --- member 25: palette_entry_alloc_and_fill --- */


u16 palette_entry_alloc_and_fill(u32 palIdArg, u32 fmtFlags, void *palSrc) {
    if (!(palIdArg & 0xF0000000U)) {
        return (u16)palIdArg;
    }
    {
        s32 n_entries;
        u16 p;
        if ((fmtFlags & 7) == 0) {
            n_entries = 0x10;
        } else if ((fmtFlags & 7) == 1) {
            n_entries = 0x100;
        } else {
            return 0xFFFF;
        }
        p = palette_entry_count++;
        if (fmtFlags & 0x10000) {
            return p;
        }
        ci_palette_rewind_cur -= (n_entries * 2);
        ((u32 *)palette_table)[p] = ci_palette_rewind_cur;
        texture_rec_fill_from_format(ci_palette_rewind_cur, fmtFlags, palIdArg, n_entries, palSrc);
        return p;
    }
}

/* --- member 26: inst_rec_pool_free_list_build --- */

void inst_rec_pool_free_list_build(void) {
    u32 i;
    inst_rec_tbl_w = 0;
    for (i = 1; i < 0x800; i++) {
        tex_instance_chain_entries[i - 1].next = i;
    }
    tex_instance_chain_entries[i - 1].next = 0xFFFF;
}

/* --- member 27: instpool_pop --- */

u16 instpool_pop(void) {
    u16 poppedIndexWord;

    poppedIndexWord = inst_rec_tbl_w;
    inst_rec_tbl_w = tex_instance_chain_entries[poppedIndexWord].next;
    return poppedIndexWord;
}

/* --- member 28: instance_row_store_and_notify --- */


typedef void (*LatchObjCb)(u32, u32);
typedef struct LatchObj {
    F5_FPTR_CELL(LatchObjCb) cb;
    s32 msgq;
} LatchObj;


void instance_row_store_and_notify(InstRec *rec, s32 val, u32 notifyArg0, u32 notifyArg1, u8 flag) {
    if ((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq != 0) {
        osRecvMesg((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq, 0, 1);
    }
    if (rec->flags & F5_TEX_FLAG_DYNAMIC_CACHE) {
        rec->u_name.cached_view.cached_ptr = val;
    }
    if (flag != 0 && (rec->flags & F5_TEX_FLAG_NOTIFY_CB)) {
        F5_FPTR_GET((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->cb, LatchObjCb)(notifyArg0, notifyArg1);
    }
    if ((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq != 0) {
        osSendMesg((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq, 0, 0);
    }
}

/* --- member 29: coldtbl_age_pump --- */

void coldtbl_age_pump(void) {
    u16 entryAgeVal;
    u32 recIdx;
    void *nextEntryPtr;
    void *pNode;

    coldtbl_sync_acquire_gate();
    recIdx = 0;
    if (inst_rec_count != 0) {
        do {
            pNode = (void *)(*(u32 *)((recIdx * 4) + (inst_entry_ptrs)));
            if (pNode != NULL) {
                do {
                    nextEntryPtr = (void *)(*(F5Ptr32 *)(pNode));
                    if ((F5_PTR(InstNode, pNode)->pinned) == 0) {
                        entryAgeVal = (F5_PTR(InstNode, pNode)->age);
                        if (entryAgeVal < 0x384U) {
                            (F5_PTR(InstNode, pNode)->age) = (u16) (entryAgeVal + 1);
                        } else {
                            coldtbl_evict_unlink(pNode);
                        }
                    }
                    pNode = nextEntryPtr;
                } while (pNode != NULL);
            }
            recIdx += 1;
        } while (recIdx < (u16) inst_rec_count);
    }
    coldtbl_sync_release_gate();
}

/* --- member 30: inst_node_has_tex_state_for_mode --- */


s32 inst_node_has_tex_state_for_mode(u16 rec_idx, s32 mode) {
    InstNode *cur = (InstNode *)((F5Ptr32 *)inst_entry_ptrs)[rec_idx];
    while (cur != 0) {
        if (cur->mode_bits == (mode & 3)) {
            u8 st = cur->tex_state;
            if (((st & 0x7F) == 2 && (tex_state_id_edc & 0x80)) ||
                (st == cur->tex_state_copy && !(tex_state_id_edc & 0x80))) {
                return 1;
            }
        }
        cur = F5_PTR(struct InstNode, cur->next);
    }
    return 0;
}

/* --- member 31: inst_node_alloc_from_freelist_link_at_head --- */

InstNode *inst_node_alloc_from_freelist_link_at_head(u16 slotIndexValue) {
    u32 slotByteOffset;
    InstNode *freelistNext;
    InstNode *freelistNode;
    InstNode *entry;

    freelistNode = (InstNode *)inst_node_freelist_pp;
    if (freelistNode != NULL) {
        freelistNext = F5_PTR(InstNode, freelistNode->next);
        inst_node_freelist_pp = (u32)freelistNext;
        if (freelistNext != NULL) {
            freelistNext->prev = 0;
        }
        slotByteOffset = slotIndexValue * sizeof(F5Ptr32);
        entry = F5_PTR(InstNode, *(F5Ptr32 *)(slotByteOffset + inst_entry_ptrs));
        freelistNode->next = (u32)entry;
        if (entry != NULL) {
            entry->prev = (u32)freelistNode;
        }
        *(F5Ptr32 *)(slotByteOffset + inst_entry_ptrs) = (F5Ptr32)(u32)freelistNode;
    }
    return freelistNode;
}

/* --- member 32: coldtbl_evict_unlink --- */


void coldtbl_evict_unlink(InstNode *node) {
    InstRec *rec = &((InstRec *)inst_rec_tbl)[node->rec_idx];
    if (rec->flags & F5_TEX_FLAG_DYNAMIC_CACHE) {
        rec->u_name.cached_view.cached_ptr = 0;
    }
    free_list_pair_unlink(F5_PTR(void, node->block_ptr), rec);
    if (node->prev != 0) {
        F5_PTR(struct InstNode, node->prev)->next = node->next;
    } else {
        ((F5Ptr32 *)inst_entry_ptrs)[node->rec_idx] = (F5Ptr32)(u32)node->next;
    }
    if (node->next != 0) {
        F5_PTR(struct InstNode, node->next)->prev = node->prev;
    }
    node->next = (InstNode *)inst_node_freelist_pp;
    if (inst_node_freelist_pp != 0) {
        ((InstNode *)inst_node_freelist_pp)->prev = (u32)node;
    }
    node->prev = (u32)(0);
    inst_node_freelist_pp = (u32)(node);
}
