/* MATCHING TIER-1 GROUP TU (3 fns): tex_desc_load_register + texmat_link_consumer_c + sine_ramp_triple_compute
   union 0x41000760..0x41000b2c (972 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): tex_desc_load_register --- */


extern char g_backdrop_res_path_fmt;
extern char g_texdesc_auto_name_fmt;
extern u16 texdesc_severed_count;
extern s32 sprintf(char *, const char *, ...);
extern void * res_load_by_name(char *);
extern void mem_zero_dcache(void *, s32);
extern s32 tex_desc_relay(void *, void *);
extern void heap_free(void *);

extern u8 *texture_upload_mip_levels_swizzled(s32, s32, u16, u16, s32, F5Ptr32 *, u8 *);
extern s32 dl_timg_texture_load_commands_emit(void *, void *, s32, s32, s32, s16 *, s32 *, s32, F5Ptr32 *);
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern f32 math_sin(f32 arg0);

s32 tex_desc_load_register(char *name1, char *name2, u32 flags)
{
  char buf[0x40];
  char idbuf[0x40];
  TexDesc desc;
  SithCollWpBlockPad sub;
  Rs3dTexRes *res1;
  Rs3dTexRes *res2;
  u32 bpp;
  u32 kind;
  u8 *p;
  s32 ret;
  sprintf(buf, &g_backdrop_res_path_fmt, name1);
  res1 = res_load_by_name(buf);
  kind = res1->flags & F5_TEX_FMT_MASK;
  bpp = 0x10;
  if (kind != 0)
  {
    bpp = (kind == 1) << 8;
  }
  mem_zero_dcache(&sub, 0x14);
  mem_zero_dcache(&desc, 0x38);
  sprintf(idbuf, &g_texdesc_auto_name_fmt, texdesc_severed_count++);
  desc.tile_w = res1->w;
  desc.tile_h = res1->h;
  desc.mips = 1;
  F5_PTR_STORE(&(desc.name_ptr), char, idbuf);
  desc.flags = res1->flags | flags;
  desc.color.r = res1->c;
  desc.color.g = res1->d;
  desc.color.b = res1->e;
  desc.color.a = 0xFF;
  ;
  if (((((res1->flags & F5_TEX_FMT_MASK) == F5_TEX_FMT_I4) || ((res1->flags & F5_TEX_FMT_MASK) == F5_TEX_FMT_I8)) || ((res1->flags & F5_TEX_FMT_MASK) == F5_TEX_FMT_RGBA16)) || ((res1->flags & F5_TEX_FMT_MASK) == F5_TEX_FMT_RGBA32))
  {
    p = res1->data;
  }
  else
  {
    u8 *base = res1->data;
    F5_PTR_STORE(&(desc.palette), u8, base);
    if (((s32) res1->flags) < 0)
    {
      p = base + (bpp << 2);
    }
    else
    {
      p = base + (bpp * 3);
    }
  }
  F5_PTR_STORE(&(desc.pixels), u8, p);
  if (name2 != 0)
  {
    sprintf(buf, &g_backdrop_res_path_fmt, name2);
    res2 = res_load_by_name(buf);
    (F5_PTR_LOAD(&(desc.pixels), u8)) + 0;
    desc.aux_pixels = (u32)res2->data;
    desc.flags |= F5_TEX_FLAG_AUX_ALPHA_I4;
  }
  else
  {
    res2 = 0;
  }
  ret = tex_desc_relay(&sub, &desc);
  if (res2 != 0)
  {
    heap_free(res2);
  }
  heap_free(res1);
  return ret;
}
/* --- member 1: texmat_link_consumer_c --- */


s32 texmat_link_consumer_c(char *name, u16 idx, s32 texDataOffArg) {
    char buf[0x40];
    s16 s;
    F5Ptr32 ptr;
    s32 val;
    F5Ptr32 p2;
    Rs3dTexmatResHeader *res;
    s32 ret;
    InstRec *rec;

    sprintf(buf, &g_backdrop_res_path_fmt, name);
    res = res_load_by_name(buf);
    ptr = (F5Ptr32)(u32)&res->data;
    ret = texture_upload_mip_levels_swizzled(texDataOffArg, res->flags, res->w, res->h, 1, &ptr, 0);
    rec = &((InstRec *)inst_rec_tbl)[((TexMatSlot *)texmat_table)[idx].inst_idx];
    rec->tex_off = texDataOffArg;
    if (F5_PTR(void, rec->dl_ptr) != 0) {
        u8 *ptr2 = F5_PTR(void, rec->dl_ptr);
        p2 = (F5Ptr32)(u32)(ptr2 + 0xF8);
        s = 0;
        val = texDataOffArg;
        dl_timg_texture_load_commands_emit(ptr2, rec, 0, 0, 1, &s, &val, 0, &p2);
    }
    heap_free(res);
    return ret;
}

/* --- member 2: sine_ramp_triple_compute --- */
/* @rodata_f32 0x3d03126f=kSineRampTriple_LowChannelBias 0x3e666666=kSineRampTriple_MidChannelBias 0x3f000000=kRodata_sine_ramp_triple_compute_half_f32 0x3f466666=kSineRampTriple_MidChannelSpan 0x3f77ced9=kSineRampTriple_LowChannelSpan 0x40f00000=kRodata_sine_ramp_triple_compute_7p5_f32 */

void sine_ramp_triple_compute(s32 *outFullChanPtr, s32 *outMidChanPtr, s32 *outLowChanPtr, f32 sinePhaseFloat) {
    f32 sineRamp01Float;
    f32 sineRampScaledHiFloat;
    f32 sineRampScaledMidFloat;

    sineRamp01Float = (math_sin(sinePhaseFloat * 7.5f) * 0.5f) + 0.5f;
    sineRampScaledMidFloat = sineRamp01Float * 0.775f;
    sineRampScaledHiFloat = sineRamp01Float * 0.968f;
    *outLowChanPtr = 0xFF;
    *outMidChanPtr = 0xFF;
    *outFullChanPtr = 0xFF;
    *outMidChanPtr = (s32) ((f32) *outMidChanPtr * (sineRampScaledMidFloat + 0.225f));
    *outLowChanPtr = (s32) ((f32) *outLowChanPtr * (sineRampScaledHiFloat + 0.032f));
}
