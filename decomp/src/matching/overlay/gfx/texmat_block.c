/* MATCHING TIER-1 GROUP TU (14 fns): font_loader + texmat_block_entries_instantiate + text_string_layout_build + font_desc_constructor + glyph_advance_deltas_apply + text_object_alloc_init + rgb_palette_triple_reader + copy_bytes_0_to_8_to_offset_28 + text_object_canvas_pos_set + obj_scaled_float_pair_store + font_glyph_is_present + caption_advance_for_char + caption_advance_for_tile_id + caption_tile_id_for_char
   union 0x41006ee0..0x410077dc (2300 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_ovl_rs3d_types.h"
#include "types.h"
#include "sith_world_types.h"

/* --- member 0 (head): font_loader --- */


extern char g_font_res_path_fmt[];
extern char g_font_glyph_name_fmt[];
extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache();
extern s32 sprintf(char *, char *, ...);
extern void * res_load_by_name();
extern void c_memcpy(void *, void *, s32);
extern char *name_table_entry_walk(void *, char *);
extern s32 tex_desc_relay(void *, TexDesc *);
extern void heap_free(void *);

extern u8 *texture_upload_mip_levels_swizzled(s32, s32, u8, u8, s32, F5Ptr32 *, u8 *);
extern s32 dl_timg_texture_load_commands_emit(void *, void *, s32, s32, s32, s16 *, s32 *, s32, F5Ptr32 *);
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern s32 get_string_length(u8 *arg0);
extern s32 canvas_display_mode_cfg_block;

FontObj *font_loader(char *name, u8 lang, s32 flags) {
    char name_buf[0x40];
    TexDesc tex_arg;
    u8 tex_ctx[0x40];
    FontObj *font;
    u8 *raw;
    s32 base_tex;
    u16 i;

    font = (FontObj *)heap_alloc(0x30, 0);
    mem_zero_dcache(font, 0x30);
    mem_zero_dcache(tex_ctx, 0x14);
    mem_zero_dcache(&tex_arg, 0x38);
    font->glyphs = (u32)(GlyphDesc *)heap_alloc(0x80A, 0);
    sprintf(name_buf, g_font_res_path_fmt, name, lang);
    raw = res_load_by_name(name_buf);
    c_memcpy(F5_PTR(GlyphDesc, font->glyphs), raw, 0x80A);
    base_tex = 0xFFFF;
    name_table_entry_walk(font, name_buf);
    font->flags = flags;
    tex_arg.flags = 0x20000104;
    tex_arg.mips = 1;
    tex_arg.name_ptr = name_buf;
    if (flags & 1) {
        tex_arg.flags = 0x20020104;
    }
    for (i = 0; i < 0x100; i++) {
        GlyphDesc *g = &F5_PTR(GlyphDesc, font->glyphs)[i];
        if (g->advance != -1) {
            s32 tid;
            sprintf(name_buf, g_font_glyph_name_fmt, name, lang, i);
            tex_arg.tile_w = g->width;
            tex_arg.tile_h = g->height;
            tex_arg.pixels = raw + (g->offset + 0x80A);
            tid = tex_desc_relay(tex_ctx, &tex_arg);
            font->tex_bytes += (((g->width + 7) & 0xFFF8) * g->height) >> 1;
            if (base_tex == 0xFFFF) {
                base_tex = tid;
                g->tex_delta = 0;
            } else {
                g->tex_delta = tid - base_tex;
            }
        }
    }
    font->base_tex = base_tex;
    heap_free(raw);
    return font;
}

/* --- member 1: texmat_block_entries_instantiate --- */


s32 texmat_block_entries_instantiate(Rs3dLoBlkArg *texBlockPtr, s32 texOffsetWord) {
    s16 s;
    F5Ptr32 ptr;
    s32 val;
    F5Ptr32 p2;
    u8 *res;
    u16 i;

    res = res_load_by_name(texBlockPtr);
    for (i = 0; i < 0x100; i++) {
        Rs3dLoBlkEntry *entry = (Rs3dLoBlkEntry *)(res + i * 8);
        if (entry->flag != -1) {
            InstRec *rec;
            RgbTailRecord *subs = &F5_PTR(Rs3dLoBlkSub, texBlockPtr->subs)[i];
            ptr = (F5Ptr32)(u32)(res + (entry->off + 0x80A));
            rec = &((InstRec *)inst_rec_tbl)[((TexMatSlot *)texmat_table)[(u16)(subs->g + texBlockPtr->base_idx)].inst_idx];
            rec->tex_off = texOffsetWord;
            texOffsetWord = texture_upload_mip_levels_swizzled(texOffsetWord, 4, entry->w, entry->h, 1, &ptr, 0);
            if (F5_PTR(void, rec->dl_ptr) != 0) {
                u8 *ptr2 = F5_PTR(void, rec->dl_ptr);
                p2 = (F5Ptr32)(u32)(ptr2 + 0xF8);
                s = 0;
                val = rec->tex_off;
                dl_timg_texture_load_commands_emit(ptr2, rec, 0, 0, 1, &s, &val, 0, &p2);
            }
        }
    }
    heap_free(res);
    return texOffsetWord;
}

/* --- member 2: text_string_layout_build --- */
/* match_v116: prof=gcc295_fpfix_o2_r4k_asn64 size=652/652 ex=652/652 dw=0 */


f32 text_string_layout_build(u8 *pStringBytes, f32 xPosFracFloat, f32 yPosFracFloat, Rs3dLoTexmatGlyphArg *pGlyphCtx, Rs3dLoTexmatBlockArg *pOutCtx, s32 layoutFlagsWord) {
    Rs3dLoGlyph *glyphs;
    s16 *out_idx;
    Rs3dLoPos2s *out_base;
    f32 x;
    f32 y;
    f32 base_x;
    s32 count;
    s32 line_start;
    s32 len;
    s32 i;
    u8 ch;
    f32 shift;
    s16 ishift;
    Rs3dLoGlyph *g;

    glyphs = F5_PTR(Rs3dLoGlyph, pGlyphCtx->glyphs_ptr);
    out_idx = F5_PTR(s16, pOutCtx->out_idx);
    out_base = F5_PTR(Rs3dLoPos2s, pOutCtx->out_pos);

    if (!(layoutFlagsWord & 0x10)) {
        x = (xPosFracFloat - 0.5f) * 512.0f;
        y = (yPosFracFloat - 0.5f) * 224.0f;
    } else {
        x = 0.0f;
        y = 0.0f;
    }

    count = 0;
    line_start = 0;
    base_x = x;
    len = get_string_length(pStringBytes);
    for (i = 0; i <= len; i++) {
        ch = pStringBytes[i];
        if (ch == '\n' || ch == '\0') {
            if (layoutFlagsWord & 5) {
                if (layoutFlagsWord & 1) {
                    ishift = (s16)((x - base_x) * 0.5f);
                } else {
                    ishift = (s16)(x - base_x);
                }
                {
                    s32 k;
                    for (k = line_start; k < count; k++) {
                        out_base[k].x -= ishift;
                    }
                }
            }
            line_start = count;
            if (ch != '\0') {
                x = base_x;
                y += (f32)(glyphs[0x101].line_height + pGlyphCtx->line_spacing);
            }
        } else {
            g = &glyphs[ch];
            if (g->y_offset != -1) {
                out_idx[count] = g->tile_delta + pGlyphCtx->out_idx_word;
                if (layoutFlagsWord & 0x20) {
                    out_base[count].x = (s16)(s32)(x + (f32)(pGlyphCtx->char_spacing - g->width) * 0.5f);
                } else {
                    out_base[count].x = (s16)(s32)x;
                }
                {
                    Rs3dLoGlyph *g2 = &glyphs[ch];
                    out_base[count].y = (s16)(s32)(y - (f32)g2->y_offset);
                }
                count++;
            }
            {
                s32 sp = pGlyphCtx->char_spacing;
                if (!(layoutFlagsWord & 0x20)) {
                    Rs3dLoGlyph *g3 = &glyphs[ch];
                    x += (f32)(g3->width + sp);
                } else {
                    x += (f32)sp;
                }
            }
        }
    }

    pOutCtx->count = count;
    return x;
}
/* --- member 3: font_desc_constructor --- */

void font_desc_constructor(FontObj *font, s8 char_spacing, s8 line_spacing)
{
  font->char_spacing = char_spacing;
  font->line_spacing = line_spacing;
}

/* --- member 4: glyph_advance_deltas_apply --- */

void glyph_advance_deltas_apply(FontObj *font, u8 *glyphDeltaStreamPtr) {
    u8 *p = glyphDeltaStreamPtr;
    while (*p != 0) {
        GlyphDesc *entry = &F5_PTR(GlyphDesc, font->glyphs)[*p];
        u8 cur = entry->y_offset;
        u8 delta = p[1];
        p += 2;
        entry->y_offset = (u8)(cur + delta);
    }
}

/* --- member 5: text_object_alloc_init --- */


TextObjExt *text_object_alloc_init(s32 glyphSlotCountArg, u8 altFieldFlagArg, s32 field38ByteArg, s32 field39ByteArg) {
    u32 entryArrayBaseAddr;
    s32 allocSizeBytes;
    u32 entryRecAddr;
    TextObjExt *textObj;

    allocSizeBytes = (glyphSlotCountArg * 6) + sizeof(TextObjExt);
    textObj = (TextObjExt *)heap_alloc(allocSizeBytes, 0U);
    mem_zero_dcache(textObj, allocSizeBytes);
    entryArrayBaseAddr = (u32)(textObj + 1);
    textObj->glyph_cap = (s16)glyphSlotCountArg;
    entryRecAddr = entryArrayBaseAddr + (glyphSlotCountArg * 4);
    textObj->coord_buf = entryArrayBaseAddr;
    textObj->tile_buf = entryRecAddr;
    textObj->h = 1;
    textObj->tiles = entryRecAddr;
    textObj->coords = entryArrayBaseAddr;
    textObj->flags = 0x51;
    textObj->r = 0xFF;
    textObj->g = 0xFF;
    textObj->b = 0xFF;
    textObj->a = 0xFF;
    textObj->scale_y = 1.0f;
    textObj->scale_x = 1.0f;
    if (altFieldFlagArg & 0xFF) {
        textObj->flags = 0x291;
        textObj->shadow_dx = (s8)field38ByteArg;
        textObj->shadow_dy = (s8)field39ByteArg;
        textObj->shadow_alpha = 0xBE;
    }
    return textObj;
}

/* --- member 6: rgb_palette_triple_reader --- */

void rgb_palette_triple_reader(TextObjExt *obj, u8 *src_bytes)
{
  obj->r = src_bytes[0];
  obj->g = src_bytes[1];
  obj->b = src_bytes[2];
}

/* --- member 7: copy_bytes_0_to_8_to_offset_28 --- */

void copy_bytes_0_to_8_to_offset_28(TextObjExt *dst, u8 *src) {
    dst->r  = src[0];
    dst->g  = src[1];
    dst->b  = src[2];
    dst->r2 = src[3];
    dst->g2 = src[4];
    dst->b2 = src[5];
    dst->r3 = src[6];
    dst->g3 = src[7];
    dst->b3 = src[8];
}

/* --- member 8: text_object_canvas_pos_set --- */
/* @rodata_f32 0x43a00000=kRodata_text_object_canvas_pos_set_320_f32 0x43600000=kRodata_text_object_canvas_pos_set_224_f32 */


void text_object_canvas_pos_set(void *textObjPtrWord, f32 canvasXFloat, f32 canvasYFloat) {
    ((LayerRec *)(textObjPtrWord))->scale_x = (f32) ((canvasXFloat * (f32) (s16)((ModeGfxCfg *)&canvas_display_mode_cfg_block)->w) / (320.0f));
    ((LayerRec *)(textObjPtrWord))->scale_y = (f32) ((canvasYFloat * (f32) ((struct SithDisplayHeightView *)(&canvas_display_mode_cfg_block))->height) / (224.0f));
}
/* --- member 9: obj_scaled_float_pair_store --- */
/* @rodata_f32 0x3f000000=kRodata_obj_scaled_float_pair_store_half_f32 0x43600000=kRodata_obj_scaled_float_pair_store_224_f32 0x44000000=kRodata_obj_scaled_float_pair_store_512_f32 */

void obj_scaled_float_pair_store(TextObjExt *obj, f32 arg_float_2, f32 arg_float_3)
{
  f32 scaled_y = (arg_float_3 - 0.5f) * 224.0f;
  obj->x = (arg_float_2 - 0.5f) * 512.0f;
  obj->y = scaled_y;
}

/* --- member 10: font_glyph_is_present --- */

s32 font_glyph_is_present(FontObj *owner_rec_ptr, s32 entry_idx_byte)
{
  s8 *indexed_entry_ptr;
  return (~((indexed_entry_ptr = F5_PTR(s8, owner_rec_ptr->glyphs + ((entry_idx_byte & 0xFF) * 8)))[4])) != 0;
}

/* --- member 11: caption_advance_for_char --- */


int caption_advance_for_char(int caption_res_blk_ptr,u32 glyph_char_code)

{
  int entry_addr;
  
  entry_addr = (int)&F5_PTR(GlyphDesc, F5_PTR(FontObj, caption_res_blk_ptr)->glyphs)[glyph_char_code & 0xff];
  if (((GlyphDesc *)((u32)entry_addr))->advance != -1) {
    return (int)*(s8 *)&((GlyphDesc *)((u32)entry_addr))->y_offset;
  }
  return 0;
}

/* --- member 12: caption_advance_for_tile_id --- */


s32 caption_advance_for_tile_id(CaptionCtx *captionCtxPtr, u16 tileIdWord) {
    u32 i;
    for (i = 0; i < 0x100; i++) {
        Rs3dLoCapEntry *rec = &F5_PTR(Rs3dLoCapEntry, captionCtxPtr->font_obj_or_cap_entry_ptr)[i];
        if (rec->glyph_valid != -1 && (rec->tile_delta + captionCtxPtr->tile_base) == tileIdWord) {
            return rec->char_advance;
        }
    }
    return 0;
}
/* --- member 13: caption_tile_id_for_char --- */

u16 caption_tile_id_for_char(void *fontCtxPtr, s32 charCodeWord) {
    GlyphDesc *glyphEntryPtr;

    glyphEntryPtr = &F5_PTR(GlyphDesc, ((FontObj *)fontCtxPtr)->glyphs)[charCodeWord & 0xFF];
    if (glyphEntryPtr->advance != -1) {
        return ((*(u8 *)&glyphEntryPtr->tex_delta) + (((FontObj *)fontCtxPtr)->base_tex)) & 0xFFFF;
    }
    return (((FontObj *)fontCtxPtr)->base_tex);
}
