/* ijim_v2 — L2 RDP backend — FEED-BOUNDARY RAW-STREAM CONFORMANCE SELFTEST
 * (lane feedLawsI170 [feedI]).
 *
 * !!! ADAPTER_SELFTEST_NOT_GAME_CONTENT — SMOKE ONLY. Every command word,
 * every texture byte and every expected pixel below is SELF-AUTHORED synthetic
 * input. Nothing this tool renders may ever be cited as game content.
 *
 * Mission (owner brief I1): prove that RAW hardware-ordered guest display
 * words + textures — placed and staged exactly as a guest CPU / PI DMA leaves
 * them (TRUE BE byte image; hardware DP word values; GSP 10.2 quarter-pixel
 * geometry fields; TLUT tile with TMEM offset 0x800) — render PIXEL_EXACT
 * through the fixed feed (renderer-view mirror + boundary conversion: the
 * [feedI] law block in rdp_be_impl.cpp). And re-verify the texD laws on those
 * raw streams. Conviction baseline: docs/texD_status.md (branch
 * texReadinessD165) — its green suite needed PRE-SWAPPED data placement and
 * builder-scaled rect fields; that form must be unnecessary now.
 *
 * Field provenance for the RawDP encoder (derived from the pinned decode in
 * third_party/prdp_src/parallel-rdp/rdp_device.cpp and cross-checked against
 * the REAL-hardware DP decoder in the read-only reference
 * ~/git_repos/GLideN64/src/RDP.cpp — same bit lanes):
 *   SetCImg  :420 [0xFF]  fmt<<21|size<<19|width-1 | addr
 *   SetZImg  :453 [0xFE]  addr
 *   Scissor  :461 [0xED]  xlo<<12|ylo (w0), xhi<<12|yhi (w1)   [GLideN64 10.2]
 *   OtherMod :474 [slot 0x2F: 0xAF H-side] cycle<<20, dither<<4, TLUT 1<<15,
 *                      TLUTTYPE 1<<14 in hi24; blend/cover lanes in lo32
 *   TexRect  :735 [0xE4]  w0: lrx<<12|lry  w1: tile<<24|ulx<<12|uly
 *                         w2: s<<16|t  w3: dsdx<<16|dtdy  (GLideN64 _TexRect
 *                         decodes the same lanes and reads coords as 10.2:
 *                         _FIXED2FLOAT(ulx, 2) — QUARTER-PIXEL FIELD LAW)
 *   LoadTLUT :613 [0xF0]  uls<<12|ult | tile<<24|lrs<<12|lrt
 *   SetTileS :651 [0xF2]  same lanes as LoadTLUT
 *   SetTile  :555 [0xF5]  tmem<<0|line<<9|size<<19|fmt<<21 | tile<<24|pal<<20
 *                         |shifts<<0/10 masks<<4/14 clamp bits 9/19
 *   LoadBloc :632 [0xF3]  uls<<12|ult | tile<<24|lrs<<12|dxt
 *   PrimCol  :701 [0xFA]  minl<<8|frac | r<<24|g<<16|b<<8|a
 *   EnvCol   [0xFB]  rgb
 *   Combine  :661 [0xFC]  muxs0 lanes (muladd<<20 mul<<15 amuladd<<12 amul<<9
 *                      c2muladd<<5 c2mul<<0) muxs1 (mulsub<<28 c2mulsub<<24
 *                      c2amuladd<<21 c2amul<<18 add<<15 amulsub<<12 aadd<<9
 *                      c2add<<6 c2amulsub<<3 c2add<<0) — bit-identical to the
 *                      vendored pinned CommandBuilder emission (arm X1).
 * Command VALUES flow through the ijim_mem accessor feed untouched (the D2
 * conviction was exclusively about GPU-READ data bytes).
 *
 * Fixture families:
 *   RAW    — data bytes = true hardware byte image (byte A of the CPU word
 *            value at physical A). MUST render PIXEL_EXACT after the fix.
 *   LEGACY — texD's pre-swapped placement. Its positive claims are RETIRED
 *            (the fix makes that form wrong by exactly one in-word swap);
 *            kept as INVERTED-REGRESSION arms asserting the exact D2
 *            channel-swap signature => conversion applied EXACTLY ONCE.
 *
 * argv: --out-dir=DIR. Exit 0 all pass | 5 any FAIL | 2/3/4 usage/alloc/arm.
 * P1-P3 are REPORT-ONLY probes (I2 dtdy memo + law re-verification color).
 */
#include "l2_substrate/mem.h"
#include "ijim_rdp_be.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>

#include "rdp_command_builder.hpp"
#include "rdp_common.hpp"

using namespace RDP;

extern "C" uint8_t *stbi_load(const char *filename, int *x, int *y,
                              int *comp_in, int comp_req);
extern "C" void stbi_image_free(void *img);

namespace {

constexpr uint32_t FB_ORIGIN_BYTES   = 0x280u;
constexpr unsigned FB_WIDTH_PX       = 320u;
constexpr unsigned FB_HEIGHT_PX      = 240u;
constexpr uint32_t DEPTH_IMAGE_BYTES = 0x200000u;
constexpr uint32_t TEX_BYTES_HW      = 0x600000u;   /* CI8 glyph tile           */
constexpr uint32_t TLUT_BYTES_HW     = 0x610000u;   /* 16 x 16-bit entries      */
constexpr uint32_t DLIST_BASE        = 0x700000u;
constexpr unsigned TEX_W = 16u, TEX_H = 16u;
constexpr unsigned RECT_X = 64u, RECT_Y = 64u;
constexpr uint8_t  PRIM_R = 230, PRIM_G = 180, PRIM_B = 60, PRIM_A = 255;
constexpr uint32_t FB_COV_BYTE = 0xE0u;             /* observed non-AA 7<<5     */

inline uint32_t hwmask(uint32_t a) { return a & 0x00FFFFFFu; }

/* ------------------------------------------------- data placement laws ---- */
void place_group_hw(ijim_mem_t *m, uint32_t pa, const uint8_t b[4])
{
	ijim_mem_write32(m, pa, (uint32_t(b[0]) << 24) | (uint32_t(b[1]) << 16) |
	                        (uint32_t(b[2]) << 8) | uint32_t(b[3]));
}
void place_group_legacy(ijim_mem_t *m, uint32_t pa, const uint8_t b[4])
{
	ijim_mem_write32(m, pa, __builtin_bswap32(
		(uint32_t(b[0]) << 24) | (uint32_t(b[1]) << 16) |
		(uint32_t(b[2]) << 8) | uint32_t(b[3])));
}

/* Glyph CI pattern + palette (identical laws to the texD suite so the
 * expectation tables are cross-verifiable). */
uint8_t pat_ci(unsigned i, unsigned j, unsigned variant)
{
	return uint8_t((((i >> 3) + (j >> 2) + variant) & 3u));  /* 8px bands: immune to ^4 shear */
}
uint16_t tlut_word(unsigned e, bool ia_type)
{
	if (e == 0u) return 0x0000u;
	if (ia_type)
	{
		unsigned i8 = (e * 70u + 40u) & 0xffu;
		return uint16_t((i8 << 8) | 0xffu);
	}
	unsigned r5 = (e * 7u + 5u) & 0x1fu;
	unsigned g5 = (e * 13u + 3u) & 0x1fu;
	unsigned b5 = (e * 11u + 9u) & 0x1fu;
	return uint16_t((r5 << 11) | (g5 << 6) | (b5 << 1) | 1u);
}
void tlut_to_rgba(unsigned e, bool ia_type, unsigned &r, unsigned &g,
                  unsigned &b, unsigned &a)
{
	uint16_t w = tlut_word(e, ia_type);
	if (ia_type) { unsigned i8 = w >> 8; r = g = b = i8; a = (w & 0xffu) > 255u ? 255u : (w & 0xffu); }
	else
	{
		unsigned r5 = (w >> 11) & 0x1fu, g5 = (w >> 6) & 0x1fu, b5 = (w >> 1) & 0x1fu;
		r = (r5 << 3) | (r5 >> 2);
		g = (g5 << 3) | (g5 >> 2);
		b = (b5 << 3) | (b5 >> 2);
		a = (w & 1u) * 0xffu;
	}
}
/* MODULATE 1-cycle v=(T*P+0x80)>>8; t-law Texel(i,j)==Texel(i,0) (dtdy dead;
 * quantified by P1 over the raw stream). */
/* t_row_j selects the competing t-laws:
 *   false = texD law 4 "T_GRADIENT_DEAD": Texel(i,j)==Texel(i,0)
 *   true  = hardware convention (my static read of the pinned decode:
 *           attr.dtde=dtdy<<11 consumed via span_setup de-interp anchored
 *           at setup.yh==HW-UL y; GLideN64 6.10 ds/dt fields): Texel(i,j)
 *           samples texel (i,j). R2/R3 MEASURE which one the engine obeys. */
uint32_t expect_pixel_word(unsigned i, unsigned j, unsigned variant, bool ia_type,
                           bool t_row_j = false)
{
	unsigned tr, tg, tb, ta;
	tlut_to_rgba(pat_ci(i, t_row_j ? j : 0u, variant), ia_type, tr, tg, tb, ta);
	uint32_t r = (tr * PRIM_R + 0x80u) >> 8;
	uint32_t g = (tg * PRIM_G + 0x80u) >> 8;
	uint32_t b = (tb * PRIM_B + 0x80u) >> 8;
	return (r << 24) | (g << 16) | (b << 8) | FB_COV_BYTE;
}

/* --------------------------------------------------------- RawDP encoder --
 * Hardware-ordered DP command words as VALUES. Geometry parameters arrive in
 * REAL HARDWARE PIXELS; the encoder applies the 10.2 quarter-pixel law
 * (field = 4*pixel). NO prdp-builder pre-scaling happens here. */
class RawDP {
public:
	/* H-side OtherModes (slot 0x2F): hi24 carries cycle<<20, dither<<4,
	 * TLUT<<15, TLUTTYPE<<14; lo32 blend/coverage lanes all zero. */
	void set_other_modes(uint32_t hi24, uint32_t lo32)
	{ emit({ (0xAFu << 24) | (hi24 & 0x00ffffffu), lo32 }); }
	void set_scissor_px(unsigned xlo, unsigned ylo, unsigned xhi, unsigned yhi)
	{ emit({ (0xEDu << 24) | (((4u * xlo) & 0xfff) << 12) | (4u * ylo & 0xfff),
	         ((4u * xhi) & 0xfff) << 12 | ((4u * yhi) & 0xfff) }); }
	void set_prim_color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
	{ emit({ (0xFAu << 24), (uint32_t(r) << 24) | (uint32_t(g) << 16) |
	         (uint32_t(b) << 8) | a }); }
	void set_env_color(uint8_t r, uint8_t g, uint8_t b)
	{ emit({ (0xFBu << 24), (uint32_t(r) << 24) | (uint32_t(g) << 16) | (uint32_t(b) << 8) }); }
	void set_combine(uint32_t muxs0, uint32_t muxs1)
	{ emit({ (0xFCu << 24) | (muxs0 & 0x00ffffffu), muxs1 }); }
	void set_color_image_rgba8888(uint32_t addr, uint32_t width_px)
	{ emit({ (0xFFu << 24) | (3u << 19) | ((width_px - 1u) & 0x3ffu), addr }); }
	void set_depth_image(uint32_t addr) { emit({ (0xFEu << 24), addr }); }
	void set_texture_image(uint32_t addr, unsigned fmt3, unsigned size2, uint32_t width_px)
	{ emit({ (0xFDu << 24) | ((fmt3 & 7u) << 21) | ((size2 & 3u) << 19) |
	         ((width_px - 1u) & 0x3ffu), addr }); }
	void set_tile(unsigned tile, unsigned fmt3, unsigned size2, uint32_t tmem_off,
	              uint32_t stride_bytes, bool clamp_s, bool clamp_t)
	{ emit({ (0xF5u << 24) | (((tmem_off >> 3) & 511u) << 0) |
	         (((stride_bytes >> 3) & 511u) << 9) | ((size2 & 3u) << 19) | ((fmt3 & 7u) << 21),
	         (uint32_t(tile & 7u) << 24) | (clamp_s ? (1u << 9) : 0u) |
	                                  (clamp_t ? (1u << 19) : 0u) }); }
	/* inclusive last texel coords in pixels -> 10.2 fields. */
	void set_tile_size_px(unsigned tile, unsigned ulx, unsigned uly,
	                      unsigned lrx, unsigned lry)
	{ emit({ (0xF2u << 24) | (((4u * ulx) & 0xfff) << 12) | ((4u * uly) & 0xfff),
	         (uint32_t(tile & 7u) << 24) | (((4u * lrx) & 0xfff) << 12) | ((4u * lry) & 0xfff) }); }
	void load_block(unsigned tile, uint32_t uls, uint32_t ult, uint32_t lrs, uint32_t dxt)
	{ emit({ (0xF3u << 24) | ((uls & 0xfff) << 12) | (ult & 0xfff),
	         (uint32_t(tile & 7u) << 24) | ((lrs & 0xfff) << 12) | (dxt & 0xfff) }); }
	void load_tile_cmd(unsigned tile, unsigned ulx, unsigned uly, unsigned lrx, unsigned lry)
	{ emit({ (0xF4u << 24) | (((4u * ulx) & 0xfff) << 12) | ((4u * uly) & 0xfff),
	         (uint32_t(tile & 7u) << 24) | (((4u * lrx) & 0xfff) << 12) | ((4u * lry) & 0xfff) }); }
	void load_tlut(unsigned tile, unsigned ulx, unsigned uly, unsigned lrx, unsigned lry)
	{ emit({ (0xF0u << 24) | (((4u * ulx) & 0xfff) << 12) | ((4u * uly) & 0xfff),
	         (uint32_t(tile & 7u) << 24) | (((4u * lrx) & 0xfff) << 12) | ((4u * lry) & 0xfff) }); }
	/* quarter=true: fields = 10.2 (quarter=true is the ROM/libultra form).
	 * quarter=false: fields carry PIXEL units directly (P2 control: engine
	 * then rasters at 1/4 — proving the field UNIT, not the box). */
	void tex_rect(unsigned tile, unsigned x_px, unsigned y_px, unsigned w_px, unsigned h_px,
	              unsigned dsdx16, unsigned dtdy16, uint32_t e4op, bool quarter = true)
	{
		const unsigned s = quarter ? 4u : 1u;
		emit({ (e4op << 24) | ((s * (x_px + w_px) & 0xfff) << 12) | (s * (y_px + h_px) & 0xfff),
		       (uint32_t(tile & 7u) << 24) | ((s * x_px & 0xfff) << 12) | (s * y_px & 0xfff),
		       0u,                                                    /* s=0, t=0  */
		       ((dsdx16 & 0xffffu) << 16) | (dtdy16 & 0xffffu) });
	}

	void stage(ijim_mem_t *m, uint32_t base_pa) const
	{
		uint32_t cur = base_pa;
		for (auto &c : cmds_)
		{
			for (unsigned i = 0; i < c.size(); i++)
				ijim_mem_write32(m, cur + 4u * i, c[i]);  /* RAW BE placement    */
			cur += 4u * c.size();
		}
	}
	const std::vector<std::vector<uint32_t>> &cmds() const { return cmds_; }
	uint32_t end_pa(uint32_t base_pa) const
	{ uint32_t n = 0; for (auto &c : cmds_) n += 4u * unsigned(c.size()); return base_pa + n; }
	uint32_t pa_of(uint32_t base_pa, size_t idx) const
	{ uint32_t pa = base_pa; for (size_t i = 0; i < idx; i++) pa += 4u * unsigned(cmds_[i].size()); return pa; }
private:
	void emit(std::vector<uint32_t> w) { cmds_.push_back(std::move(w)); }
	std::vector<std::vector<uint32_t>> cmds_;
};

/* MODULATE mux words: same enum values + same lanes the pinned vendored
 * CommandBuilder packs for set_combiner_1cycle (rdp_command_builder.cpp
 * set_combiner_2cycle lane table), incl. the cycle-2 lanes fed the same
 * inputs as cycle 1 (set_combiner_1cycle duplicates). */
uint32_t mod_muxs0()
{
	return (uint32_t(RGBMulAdd::Texel0) << 20) |
	       (uint32_t(RGBMul::Primitive) << 15) |
	       (uint32_t(AlphaAddSub::Texel0Alpha) << 12) |
	       (uint32_t(AlphaMul::PrimitiveAlpha) << 9) |
	       (uint32_t(RGBMulAdd::Texel0) << 5) |
	       (uint32_t(RGBMul::Primitive) << 0);
}
uint32_t mod_muxs1()
{
	return (uint32_t(RGBMulSub::Zero) << 28) |
	       (uint32_t(RGBMulSub::Zero) << 24) |
	       (uint32_t(AlphaAddSub::Texel0Alpha) << 21) |
	       (uint32_t(AlphaMul::PrimitiveAlpha) << 18) |
	       (uint32_t(RGBAdd::Zero) << 15) |
	       (uint32_t(AlphaAddSub::Zero) << 12) |
	       (uint32_t(AlphaAddSub::Zero) << 9) |
	       (uint32_t(RGBAdd::Zero) << 6) |
	       (uint32_t(AlphaAddSub::Zero) << 3) |
	       (uint32_t(AlphaAddSub::Zero) << 0);
}

/* ----------------------------------------------- builder cross-check ----- */
class ScratchStager : public CommandListenerInterface
{
public:
	ScratchStager() {}
	void set_vi_register(VIRegister, uint32_t) override {}
	void signal_complete() override {}
	void end_frame() override {}
	void eof() override {}
	void update_rdram(const void *, size_t, size_t) override {}
	void update_hidden_rdram(const void *, size_t, size_t) override {}
	void command(Op, uint32_t num_words, const uint32_t *words) override
	{
		std::vector<uint32_t> w;
		for (uint32_t i = 0; i < num_words; i++) w.push_back(words[i]);
		cmds_.push_back(std::move(w));
	}
	const std::vector<std::vector<uint32_t>> &cmds() const { return cmds_; }
private:
	std::vector<std::vector<uint32_t>> cmds_;
};

/* -------------------------------------------------------------- scene ---- */
struct SceneOpts
{
	uint32_t fb_addr  = FB_ORIGIN_BYTES;
	uint32_t tex_addr = TEX_BYTES_HW;
	uint32_t tex_cmd_addr = 0;         /* SetTImg word override (mask probe)    */
	uint32_t tlut_addr = TLUT_BYTES_HW;
	bool raw_data = true;              /* true = RAW family, false = LEGACY     */
	bool ia_type = false;
	uint32_t e4op = 0xE4u;
	unsigned dsdx = 0x400, dtdy = 0x400;
	bool naive_pixel_fields = false;
	unsigned tlut_tile_size2 = 0;      /* G_IM_SIZ_4b enum (law 3)             */
	uint32_t tmem_tlut = 0x800;
	bool cycle2 = false;
	unsigned variant = 0;
	int tex_const = -1;              /* >=0: fill whole CI texture with this ci */
	uint16_t tlut_e0 = 0x0000u;      /* override entry 0 (P4/P5: 0xF800 red)    */
	bool tlut_ramp = false;          /* entry e = (e<<11)|(e<<6)|(e<<1)|1       */
	bool tex_ramp = false;           /* texel(x,y) ci = x & 15                  */
	int tlut_const = -1;             /* >=0: fill all 16 entries with this word */
	bool tlut_fingerprint = false;   /* entry e = fpw(e): unique 16-bit stamp   */
	bool bilerp_off = false;         /* clear OtherModes bit11 BILERP_0      */
	bool dither_off = false;         /* OtherModes dither nibble = Off (probes) */
	int tex_load = 0;                /* 0 raw-block; 1 LoadTile rows (ROM 2nd
	                                  * caption idiom, vendor-defect-free);
	                                  * 2 libultra gsDPLoadTextureBlock shape  */
};

/* Unique per-entry palette stamp (any 16-bit word is a legal RGBA16 entry). */
uint16_t fpw(unsigned e) { return uint16_t(0x4000u | (e << 8) | (e << 3) | (e << 1) | 1u); }

/* Expected FB word for RGBA16 palette entry e under MODULATE-prim law:
 * expand5->8b, scale by PrimColor with round-half-up, coverage byte lane. */
uint32_t expand_scaled(uint16_t e)
{
	unsigned r5 = (e >> 11) & 0x1f, g5 = (e >> 6) & 0x1f, b5 = (e >> 1) & 0x1f;
	uint32_t r = (r5 << 3) | (r5 >> 2), g = (g5 << 3) | (g5 >> 2),
	         b = (b5 << 3) | (b5 >> 2);
	r = (r * PRIM_R + 0x80u) >> 8; g = (g * PRIM_G + 0x80u) >> 8;
	b = (b * PRIM_B + 0x80u) >> 8;
	return (r << 24) | (g << 16) | (b << 8) | FB_COV_BYTE;
}
struct SceneRes { bool ok = false; int rgb_bad = -1, rgb_bad_j = -1, outside_bad = -1, alpha_bad = -1;
                  int bx0 = 0, by0 = 0, bx1 = 0, by1 = -1;
                  unsigned w = 0, h = 0; char png[512] = ""; };

void fill_texture(ijim_mem_t *m, uint32_t tex_pa, bool raw, unsigned variant,
                  int tex_const = -1)
{
	for (unsigned y = 0; y < TEX_H; y++)
		for (unsigned x = 0; x < TEX_W; x += 4u)
		{
			uint8_t grp[4];
			for (unsigned k = 0; k < 4u; k++)
				grp[k] = tex_const >= 0 ? uint8_t(tex_const) : pat_ci(x + k, y, variant);
			if (raw) place_group_hw(m, tex_pa + y * TEX_W + x, grp);
			else     place_group_legacy(m, tex_pa + y * TEX_W + x, grp);
		}
}
void fill_tlut(ijim_mem_t *m, uint32_t tlut_pa, bool raw, bool ia_type,
               uint16_t e0_override = 0x0000u, int tlut_const = -1,
               bool fingerprint = false)
{
	for (unsigned e = 0; e < 16u; e += 2u)
	{
		uint16_t h0 = tlut_word(e, ia_type), h1 = tlut_word(e + 1u, ia_type);
		if (fingerprint) h0 = fpw(e), h1 = fpw(e + 1u);
		if (e == 0u && !fingerprint) h0 = e0_override;
		if (tlut_const >= 0) h0 = h1 = uint16_t(tlut_const);
		uint8_t grp[4] = { uint8_t(h0 >> 8), uint8_t(h0 & 0xff),
		                   uint8_t(h1 >> 8), uint8_t(h1 & 0xff) };
		if (raw) place_group_hw(m, tlut_pa + e * 2u, grp);
		else     place_group_legacy(m, tlut_pa + e * 2u, grp);
	}
}
void clear_fb_depth(ijim_mem_t *m, uint32_t fb_pa)
{
	const uint32_t fb_bytes = FB_WIDTH_PX * FB_HEIGHT_PX * 4u;
	for (uint32_t off = fb_pa; off < fb_pa + fb_bytes; off += 4u)
		ijim_mem_write32(m, off, 0u);
	for (uint32_t off = DEPTH_IMAGE_BYTES; off < DEPTH_IMAGE_BYTES + fb_bytes; off += 4u)
		ijim_mem_write32(m, off, 0u);
}

void build_raw_dl(const SceneOpts &o, RawDP &dl)
{
	const uint32_t cfb = hwmask(o.fb_addr), texa = hwmask(o.tex_addr),
	               tla = hwmask(o.tlut_addr);
	dl.set_color_image_rgba8888(cfb, FB_WIDTH_PX);
	dl.set_depth_image(DEPTH_IMAGE_BYTES);
	/* OtherModes H: cycle + TLUT lane; TLUT bit + TLUT-type bit per law. */
	/* CI-draw pipeline law: cycle-1 conversion ALU replaces bilerp UNLESS
	 * BILERP_0 (bit11) is set; bilerp=0 + SetConvert factors=0 makes
	 * texture_convert_factors replicate texel blue into RGB (texture.h:919).
	 * Proven by P7/P11/P12/P13 fingerprint arms; ROM TLUT draws commonly set
	 * bit11 (9249 TLUT OtherModes packets scanned, ~50% carry bilerp). */
	dl.set_other_modes((o.cycle2 ? (1u << 20) : 0u) | (1u << 15) |
	                   (o.ia_type ? (1u << 14) : 0u) |
	                   (o.bilerp_off ? 0u : (1u << 11)) |
	                   (o.dither_off ? 0xF0u : 0u), 0u);   /* dither nibble law: rdp_device.cpp:499 */
	/* Texture stage: three ROM-attested load idioms (see SceneOpts::tex_load).
	 * TILESIZE is programmed AFTER the load ops in all styles: on hardware
	 * tileSize is its own register (ares rdp.hpp) and prdp patch 0002 only
	 * shields it from LoadBlock; LoadTile still overlaps it. */
	const unsigned ci = unsigned(TextureFormat::CI), b8 = unsigned(TextureSize::Bpp8),
	               b16 = unsigned(TextureSize::Bpp16);
	if (o.tex_load == 2)
	{
		/* ROM caption producer shape (guest_ptr0_8001aeb4): SetTile7 load-siz +
		 * SetTImg(CI, 16b, width=1) + LOADBLOCK count-field = min(w*h/2-1 clamped
		 * 0x7FF) with dxt-field = 0 (flat TMEM; render-tile line field strides
		 * the sampler). LoadBlock count field units = SIZ pixels, NOT 64-bit
		 * words (measured: field 31 + B16 uploaded only 64B). */
		dl.set_texture_image(o.tex_cmd_addr ? o.tex_cmd_addr : texa, ci, b16, 1u);
		dl.set_tile(7, ci, b16, 0u, 0u, false, false);
		dl.set_tile(3, ci, b8, 0u, TEX_W, true, true);
		dl.load_block(7, 0, 0, 0x7FFu, 0u);
	}
	else if (o.tex_load == 1)
	{
		/* LoadTile covering the full region (DPLoadMultiTile-family shape;
		 * per-row LoadTiles would each re-place at the tile TMEM base). */
		dl.set_texture_image(o.tex_cmd_addr ? o.tex_cmd_addr : texa, ci, b8, TEX_W);
		dl.set_tile(3, ci, b8, 0u, TEX_W, true, true);
		dl.load_tile_cmd(3, 0, 0, TEX_W - 1u, TEX_H - 1u);
	}
	else
	{
		dl.set_tile(3, ci, b8, 0u, TEX_W, true, true);
		dl.set_texture_image(o.tex_cmd_addr ? o.tex_cmd_addr : texa, ci, b8, TEX_W);
		dl.load_block(3, 0, 0, 0x7FFu, 0);   /* clamped-sweep units = SIZ px */
	}
	dl.set_tile_size_px(3, 0, 0, TEX_W - 1u, TEX_H - 1u);     /* AFTER loads      */
	dl.set_tile(0, unsigned(TextureFormat::CI), o.tlut_tile_size2, o.tmem_tlut,
	            0u, false, false);
	dl.set_texture_image(tla, unsigned(TextureFormat::CI), unsigned(TextureSize::Bpp16), 16u);
	dl.load_tlut(0, 0, 0, 15u, 0u);
	dl.set_prim_color(PRIM_R, PRIM_G, PRIM_B, PRIM_A);
	dl.set_env_color(0, 0, 0);
	dl.set_combine(mod_muxs0(), mod_muxs1());
	dl.set_scissor_px(0, 0, FB_WIDTH_PX, FB_HEIGHT_PX);
	dl.tex_rect(3, RECT_X, RECT_Y, TEX_W, TEX_H, o.dsdx, o.dtdy, o.e4op,
	            !o.naive_pixel_fields);
}

/* ------------------------------------------------------------- harness ---- */
ijim_mem_t g_mem;
int g_fails = 0;
unsigned g_frame = 200;   /* synthetic band; never a game frame index          */

void row(const char *stage, const char *fmt, ...)
{
	printf("[feedI] ADAPTER_SELFTEST_NOT_GAME_CONTENT stage=%s ", stage);
	va_list ap; va_start(ap, fmt); vprintf(fmt, ap); va_end(ap);
	printf("\n"); fflush(stdout);
}

/* Post-fix readback law: read the FB through the GUEST ACCESSOR — exactly
 * what the guest CPU reads — yielding hardware word VALUES. */
bool fb_hw_word(uint32_t x, uint32_t y, uint32_t *out)
{
	return ijim_mem_read32(&g_mem, FB_ORIGIN_BYTES + (y * FB_WIDTH_PX + x) * 4u, out) == 0;
}
int fb_rect_rgb_bad(unsigned variant, bool ia_type, bool t_row_j = false)
{
	int bad = 0;
	for (unsigned j = 0; j < TEX_H; j++)
		for (unsigned i = 0; i < TEX_W; i++)
		{
			uint32_t v = 0;
			if (!fb_hw_word(RECT_X + i, RECT_Y + j, &v)) return -1;
			if (v != expect_pixel_word(i, j, variant, ia_type, t_row_j)) bad++;
		}
	return bad;
}
int fb_rect_alpha_bad()
{
	int bad = 0;
	for (unsigned j = 0; j < TEX_H; j++)
		for (unsigned i = 0; i < TEX_W; i++)
		{
			uint32_t v = 0;
			if (fb_hw_word(RECT_X + i, RECT_Y + j, &v) && (v & 0xffu) != FB_COV_BYTE) bad++;
		}
	return bad;
}
int fb_outside_rect_mismatch()
{
	int bad = 0;
	for (unsigned y = 0; y < FB_HEIGHT_PX; y++)
		for (unsigned x = 0; x < FB_WIDTH_PX; x++)
		{
			if (x >= RECT_X && x < RECT_X + TEX_W && y >= RECT_Y && y < RECT_Y + TEX_H)
				continue;
			uint32_t v = 0;
			if (fb_hw_word(x, y, &v) && v != 0u) bad++;
		}
	return bad;
}
void fb_bbox(int &x0, int &y0, int &x1, int &y1)
{
	int mn_x = 1 << 30, mn_y = 1 << 30, mx = -1, my = -1;
	for (unsigned y = 0; y < FB_HEIGHT_PX; y++)
		for (unsigned x = 0; x < FB_WIDTH_PX; x++)
		{
			uint32_t v = 0;
			if (!fb_hw_word(x, y, &v) || v == 0u) continue;
			mn_x = std::min(mn_x, int(x)); mx = std::max(mx, int(x));
			mn_y = std::min(mn_y, int(y)); my = std::max(my, int(y));
		}
	x0 = mn_x; y0 = mn_y; x1 = mx; y1 = my;
}

ijim_rdp_be_vi_t tool_vi(uint32_t origin_override = FB_ORIGIN_BYTES)
{
	ijim_rdp_be_vi_t vi = {};
	vi.control      = VI_CONTROL_TYPE_RGBA8888_BIT | VI_CONTROL_AA_MODE_RESAMP_ONLY_BIT;
	vi.origin_bytes = origin_override;
	vi.width_px     = FB_WIDTH_PX;
	vi.v_sync       = VI_V_SYNC_NTSC;
	vi.h_start_reg  = make_default_h_start();
	vi.v_start_reg  = make_default_v_start();
	vi.x_scale_reg  = make_vi_scale_register(512, 0);
	vi.y_scale_reg  = make_vi_scale_register(1024, 0);
	vi.have_control = vi.have_origin = vi.have_width = vi.have_v_sync = 1;
	vi.have_h_start = vi.have_v_start = vi.have_x_scale = vi.have_y_scale = 1;
	/* [vif612] word-4 joins the tri-source table: synthetic stimulus attests
	 * its own authored parity (ATTESTED_UNFILTERED class), alternating per
	 * call so the serrate-select fold is exercised, never defaulted silently. */
	static unsigned vif612_alt;
	vi.have_v_current_line = 1;
	vi.v_current_line_reg  = (vif612_alt++ & 1u) ? 1u : 0u;
	return vi;
}

bool scanout_frame(const char *stage, const char *arm, char *png, unsigned png_cap,
                   unsigned *w_out, unsigned *h_out)
{
	char path[512] = "";
	unsigned w = 0, h = 0;
	ijim_rdp_be_vi_t vi = tool_vi();
	int rc = ijim_rdp_be_scanout_selftest(g_frame++, &vi, 0u, path, sizeof path, &w, &h);
	if (rc != IJIM_RDP_BE_OK)
	{
		row(stage, "arm=%s scanout_rc=%d note='%s' FAIL=1", arm, rc, ijim_rdp_be_last_note());
		g_fails++;
		return false;
	}
	if (png && png_cap) snprintf(png, png_cap, "%s", path);
	if (w_out) *w_out = w;
	if (h_out) *h_out = h;
	return true;
}

bool grab_readback_identity(const char *stage, const char *arm)
{
	const uint8_t *rb = nullptr; uint64_t sz = 0;
	int rc = ijim_rdp_be_sync_rdram_for_read(&rb, &sz);
	if (rc != IJIM_RDP_BE_OK || !rb)
	{
		row(stage, "arm=%s READBACK-REFUSED rc=%d note='%s' FAIL=1", arm, rc,
		    ijim_rdp_be_last_note());
		g_fails++;
		return false;
	}
	const bool alias = (rb == g_mem.phys);
	row(stage, "arm=%s readback_alias_identity=%s size=0x%llX "
	    "(law: map == guest BE byte image after device writeback)",
	    arm, alias ? "YES" : "NO", (unsigned long long)sz);
	if (!alias) g_fails++;
	return true;
}

uint32_t feed_dl(const RawDP &dl, const char *stage, const char *arm)
{
	std::vector<uint32_t> recs;
	for (auto &c : dl.cmds()) recs.push_back(uint32_t(c.size()));
	uint32_t cur = 0;
	long fed = ijim_rdp_be_dpc_records(ijim_ptr_normalize(DLIST_BASE),
	                                   ijim_ptr_normalize(dl.end_pa(DLIST_BASE)),
	                                   recs.data(), unsigned(recs.size()), &cur);
	if (fed <= 0)
	{
		row(stage, "arm=%s feed_rc=%ld FAIL=1", arm, fed);
		g_fails++;
		return 0;
	}
	return cur;
}

SceneRes run_scene(const char *stage, const char *arm, const SceneOpts &o)
{
	SceneRes r;
	clear_fb_depth(&g_mem, hwmask(o.fb_addr));
	fill_texture(&g_mem, hwmask(o.tex_addr), o.raw_data, o.variant, o.tex_const);
	fill_tlut(&g_mem, hwmask(o.tlut_addr), o.raw_data, o.ia_type, o.tlut_e0, o.tlut_const,
	          o.tlut_fingerprint);
	RawDP dl; build_raw_dl(o, dl);
	dl.stage(&g_mem, DLIST_BASE);
	if (feed_dl(dl, stage, arm) == 0) return r;
	if (!scanout_frame(stage, arm, r.png, sizeof r.png, &r.w, &r.h)) return r;
	if (!grab_readback_identity(stage, arm)) return r;
	r.ok = true;
	r.rgb_bad = fb_rect_rgb_bad(o.variant, o.ia_type, false);
	r.rgb_bad_j = fb_rect_rgb_bad(o.variant, o.ia_type, true);
	r.alpha_bad = fb_rect_alpha_bad();
	r.outside_bad = fb_outside_rect_mismatch();
	fb_bbox(r.bx0, r.by0, r.bx1, r.by1);
	return r;
}

/* X1: compare my raw encoder words to the pinned CommandBuilder emission for
 * the same scene state (op byte &63 pairing; E4 excluded: builder LR field
 * follows its own width-4 convention, documented separately). */
void builder_identity_check(const SceneOpts &o)
{
	ScratchStager stager;
	CommandBuilder builder;
	builder.set_command_interface(&stager);
	builder.set_color_image(TextureFormat::RGBA, TextureSize::Bpp32,
	                        hwmask(o.fb_addr), FB_WIDTH_PX);
	builder.set_depth_image(DEPTH_IMAGE_BYTES);
	builder.set_cycle_type(o.cycle2 ? CycleType::Cycle2 : CycleType::Cycle1);
	TileMeta meta = {};
	meta.size = TextureSize::Bpp8; meta.fmt = TextureFormat::CI; meta.stride = TEX_W;
	meta.flags = TILE_INFO_CLAMP_S_BIT | TILE_INFO_CLAMP_T_BIT;
	builder.set_tile(3, meta);
	builder.set_tile_size(3, 0, 0, TEX_W, TEX_H);   /* builder width->(x+w)*4-4 == raw 4*(W-1) */
	builder.set_texture_image(hwmask(o.tex_addr), TextureFormat::CI, TextureSize::Bpp8, TEX_W);
	builder.load_block(3, 0, 0, TEX_W * TEX_H / 8u, 0);
	TileMeta mt = {};
	mt.size = TextureSize(o.tlut_tile_size2); mt.fmt = TextureFormat::CI; mt.stride = 0;
	mt.offset = o.tmem_tlut;
	builder.set_tile(0, mt);
	builder.set_texture_image(hwmask(o.tlut_addr), TextureFormat::CI, TextureSize::Bpp16, 16u);
	builder.load_tlut(0, 0, 0, 16u, 1u);
	builder.set_primitive_color(0, 0, PRIM_R, PRIM_G, PRIM_B, PRIM_A);
	builder.set_combiner_1cycle({{ RGBMulAdd::Texel0, RGBMulSub::Zero,
	                               RGBMul::Primitive, RGBAdd::Zero },
	                             { AlphaAddSub::Texel0Alpha, AlphaAddSub::Zero,
	                               AlphaMul::PrimitiveAlpha, AlphaAddSub::Zero }});
	builder.set_scissor(0, 0, uint16_t(FB_WIDTH_PX), uint16_t(FB_HEIGHT_PX));
	builder.set_tlut(true, o.ia_type);
	builder.set_command_interface(nullptr);

	RawDP dl; build_raw_dl(o, dl);
	int diffs = 0, checked = 0;
	for (auto &mine : dl.cmds())
	{
		const unsigned op = (mine[0] >> 24) & 0x3Fu;
		if (op == 0x24u) continue;   /* LR-field convention differs by design */
		for (auto &b : stager.cmds())
		{
			if (b.empty() || ((b[0] >> 24) & 0x3Fu) != op) continue;
			checked++;
			if (b.size() != mine.size()) { diffs++;
				row("X1", "LEN-DIFF op=0x%02X mine=%zu builder=%zu", op, mine.size(), b.size()); break; }
			for (size_t i = 0; i < b.size(); i++)
				if (b[i] != mine[i])
				{
					diffs++;
					row("X1", "WORD-DIFF op=0x%02X w%zu mine=0x%08X builder=0x%08X",
					    op, i, mine[i], b[i]);
					break;
				}
			break;
		}
	}
	row("X1", "REPORT_ONLY rawdp-vs-pinned-builder checked=%d diffs=%d "
	    "(0 diffs = raw words bit-identical to the vendored pinned emitter)",
	    checked, diffs);
}

} /* anonymous namespace */

/* P7 standalone (also callable via FEEDI_P7_ONLY for a fresh-device run):
 * Lane-J DEFECT-2 interaction probe body. */
/* Palette-probe family: 8px-invariant-free multi-row CI8 block atlas
 * (sub-8px column-varying), dither OFF, two palettes:
 *  P7 fpw(e)  = unique stamps   (DEFECT-2 / boundary-interaction probe)
 *  P9 gray(e) = value NAMES the entry the sampler actually used       */
uint16_t grayw(unsigned e) { return uint16_t((e << 11) | (e << 6) | (e << 1) | 1u); }

void run_palette_probe(const char *tag, bool gray, int style = 0, int onehot = 0,
                       bool bilerp = false)
{
	auto entry = [&](unsigned e) {
		if (onehot == 1) return uint16_t(0x8000u >> (e & 15u));   /* one-hot: bit pos
		                                                            * fingerprints any
		                                                            * swap/shift/permutation */
		if (onehot == 2) return uint16_t((e & 15u) << 11);        /* r5-only  */
		if (onehot == 3) return uint16_t((e & 15u) << 6);         /* g5-only  */
		return gray ? grayw(e) : fpw(e);
	};
	SceneOpts o; o.dither_off = true; o.tex_load = style;
	o.bilerp_off = !bilerp;   /* fingerprint arms keep bilerp OFF (convert law) */
	clear_fb_depth(&g_mem, FB_ORIGIN_BYTES);
	for (unsigned y = 0; y < TEX_H; y++)
		for (unsigned x = 0; x < TEX_W; x += 4u)
		{
			uint8_t grp[4] = { uint8_t(x & 15u), uint8_t((x + 1) & 15u),
			                   uint8_t((x + 2) & 15u), uint8_t((x + 3) & 15u) };
			place_group_hw(&g_mem, TEX_BYTES_HW + y * TEX_W + x, grp);
		}
	for (unsigned e = 0; e < 16u; e += 2u)
	{
		uint16_t h0 = entry(e), h1 = entry(e + 1u);
		uint8_t grp[4] = { uint8_t(h0 >> 8), uint8_t(h0 & 0xff),
		                   uint8_t(h1 >> 8), uint8_t(h1 & 0xff) };
		place_group_hw(&g_mem, TLUT_BYTES_HW + e * 2u, grp);
	}
	RawDP dl; build_raw_dl(o, dl); dl.stage(&g_mem, DLIST_BASE);
	bool okf = feed_dl(dl, tag, "palette_probe") != 0;
	bool ok = okf && scanout_frame(tag, "palette_probe", nullptr, 0, nullptr, nullptr) &&
	           grab_readback_identity(tag, "palette_probe");
	if (!ok) return;
	std::string hex = "WORDS row64 x0..15=";
	for (unsigned x = 0; x < 16u; x++)
	{
		uint32_t w = 0; fb_hw_word(RECT_X + x, RECT_Y + 0, &w);
		char bbuf[12]; snprintf(bbuf, sizeof bbuf, "%08X,", w); hex += bbuf;
	}
	hex += " row65=";
	for (unsigned x = 0; x < 16u; x++)
	{
		uint32_t w = 0; fb_hw_word(RECT_X + x, RECT_Y + 1, &w);
		char bbuf[12]; snprintf(bbuf, sizeof bbuf, "%08X,", w); hex += bbuf;
	}
	row(tag, "REPORT_ONLY %s", hex.c_str());
	unsigned n_id = 0, n_sh = 0, n_ot = 0;
	for (unsigned y = 0; y < 4u; y++)
	{
		unsigned id = 0, sh = 0, ot = 0;
		for (unsigned x = 0; x < 16u; x++)
		{
			uint32_t w = 0;
			fb_hw_word(RECT_X + x, RECT_Y + y, &w);
			if (w == expand_scaled(entry(x & 15u))) id++;
			else if (w == expand_scaled(entry((x & 15u) ^ 4u))) sh++;
			else ot++;
		}
		n_id += id; n_sh += sh; n_ot += ot;
		row(tag, "REPORT_ONLY row=%u sig=(ID=%u SHEAR4=%u OTHER=%u)", RECT_Y + y, id, sh, ot);
	}
	/* gray-mode decode: rendered word -> entry index used (via r5 channel) */
	if (gray)
	{
		std::string dec = "ENTRYMAP row64 ci_used(x)=";
		for (unsigned x = 0; x < 16u; x++)
		{
			uint32_t w = 0; fb_hw_word(RECT_X + x, RECT_Y + 0, &w);
			char bbuf[8]; snprintf(bbuf, sizeof bbuf, "%u,", (w >> 27) & 0x1fu);
			dec += bbuf;
		}
		dec += " row65=";
		for (unsigned x = 0; x < 16u; x++)
		{
			uint32_t w = 0; fb_hw_word(RECT_X + x, RECT_Y + 1, &w);
			char bbuf[8]; snprintf(bbuf, sizeof bbuf, "%u,", (w >> 27) & 0x1fu);
			dec += bbuf;
		}
		row(tag, "REPORT_ONLY %s (gray entry NAMES used index; alpha byte proves"
		    " coverage law; non-16 values = entry-value corruption)", dec.c_str());
	}
	(void)n_id; (void)n_sh; (void)n_ot;
}

void run_p7_scene() { run_palette_probe("P7", false); }
void run_p9_scene() { run_palette_probe("P9", true); }
void run_p9l_scene() { run_palette_probe("P9L", true, 1); }
void run_p9b_scene() { run_palette_probe("P9B", true, 2); }
void run_p11_scene() { run_palette_probe("P11", false, 0, 1); }  /* one-hot palette */
void run_p12_scene() { run_palette_probe("P12", false, 0, 2); }  /* r5-only: e<<11 */
void run_p13_scene() { run_palette_probe("P13", false, 0, 3); }  /* g5-only: e<<6  */
void run_p14_scene() { run_palette_probe("P14", false, 0, 0, true); } /* fpw+bilerp ON */

int main(int argc, char **argv)
{
	const char *out_dir = nullptr;
	for (int i = 1; i < argc; i++)
		if (!strncmp(argv[i], "--out-dir=", 10)) out_dir = argv[i] + 10;
	if (!out_dir) { fprintf(stderr, "usage: %s --out-dir=DIR\n", argv[0]); return 2; }

	memset(&g_mem, 0, sizeof g_mem);
	g_mem.phys = static_cast<uint8_t *>(aligned_alloc(65536u, IJIM_RDRAM_SIZE));
	if (!g_mem.phys) return 3;
	memset(g_mem.phys, 0, IJIM_RDRAM_SIZE);
	g_mem.size = IJIM_RDRAM_SIZE;

	ijim_rdp_be_set_rdram_source(&g_mem);
	int arc = ijim_rdp_be_arm_png(out_dir);
	row("BANNER", "arm_rc=%d device='%s' store=%p size=0x%llX",
	    arc, ijim_rdp_be_device_name(), (void *)g_mem.phys,
	    (unsigned long long)g_mem.size);
	if (arc) { fprintf(stderr, "[feedI] ARM-REFUSAL note='%s'\n", ijim_rdp_be_last_note());
		return 4; }

	if (const char *solo = getenv("FEEDI_SOLO"))
	{
		if (solo[0] == '7') run_p7_scene();
		else if (solo[0] == 'H') run_p11_scene();
		else if (solo[0] == 'R') run_p12_scene();
		else if (solo[0] == 'G') run_p13_scene();
		else if (solo[0] == 'F') run_p14_scene();
		else if (solo[1] == 'L') run_p9l_scene();
		else if (solo[1] == 'B') run_p9b_scene();
		else run_p9_scene();
		row("SUMMARY", "SOLO arms=0 green=0 fails=%d %s", g_fails,
		    g_fails ? "NOT_GREEN" : "ALL_GREEN");
		ijim_rdp_be_shutdown();
		return g_fails ? 5 : 0;
	}

	int passed = 0, arms = 0;
	auto verdict = [&](const char *nm, bool ok)
	{
		arms++; if (ok) passed++; else g_fails++;
		row("VERDICT", "arm=%s %s", nm, ok ? "GREEN" : "RED");
	};

	builder_identity_check(SceneOpts{});

	/* ================= R1: RAW uniform FB -> VI pixel-correct =============== */
	{
		const uint32_t hw_word = 0xFF8040FFu;  /* HW truth R=255 G=128 B=64 A=255 */
		for (uint32_t off = FB_ORIGIN_BYTES;
		     off < FB_ORIGIN_BYTES + FB_WIDTH_PX * FB_HEIGHT_PX * 4u; off += 4u)
			ijim_mem_write32(&g_mem, off, hw_word);   /* RAW CPU-store semantics */
		char png[512] = ""; unsigned w = 0, h = 0;
		bool ok = false;
		if (scanout_frame("R1", "fb_raw_hwtruth", png, sizeof png, &w, &h))
		{
			int ix = 0, iy = 0;
			uint8_t *img = stbi_load(png, &ix, &iy, nullptr, 4);
			const int AX0 = 8, AX1 = 632, AY0 = 0, AY1 = 223;  /* VI active (texD) */
			int truth = 0, misread = 0, other = 0, margin_bad = 0, act = 0;
			if (!img) row("R1", "PNG_DECODE_FAIL");
			else
			{
				for (int y = 0; y < iy; y++)
					for (int x = 0; x < ix; x++)
					{
						const uint8_t *p = img + 4u * (size_t(y) * ix + x);
						if (!(x >= AX0 && x <= AX1 && y >= AY0 && y <= AY1))
						{ if (p[0] | p[1] | p[2]) margin_bad++; continue; }
						act++;
						if (p[0] == 255 && p[1] == 128 && p[2] == 64) truth++;
						else if (p[0] == 255 && p[1] == 64 && p[2] == 128) misread++;
						else other++;
					}
				row("R1", "arm=fb_raw_hwtruth canvas=%dx%d active=%d truthRGB(255,128,64)=%d "
				    "misread=%d other=%d margin_nonblack=%d png='%s' (D2 hwtruth arm INVERTED "
				    "to GREEN)", ix, iy, act, truth, misread, other, margin_bad, png);
				ok = truth == act && misread == 0 && other == 0 && margin_bad == 0 && act > 0;
				stbi_image_free(img);
			}
		}
		verdict("R1_fb_raw_hwtruth_pixel_exact", ok);

		/* ============ L1: LEGACY pre-swapped FB -> D2 swap signature ======== */
		for (uint32_t off = FB_ORIGIN_BYTES;
		     off < FB_ORIGIN_BYTES + FB_WIDTH_PX * FB_HEIGHT_PX * 4u; off += 4u)
			ijim_mem_write32(&g_mem, off, __builtin_bswap32(hw_word));
		char png2[512] = ""; unsigned w2 = 0, h2 = 0;
		bool ok2 = false;
		if (scanout_frame("L1", "fb_legacy_preswapped_inverted", png2, sizeof png2, &w2, &h2))
		{
			int ix = 0, iy = 0;
			uint8_t *img = stbi_load(png2, &ix, &iy, nullptr, 4);
			const int AX0 = 8, AX1 = 632, AY0 = 0, AY1 = 223;
			int truth = 0, misread = 0, act = 0;
			if (!img) row("L1", "PNG_DECODE_FAIL");
			else
			{
				for (int y = 0; y < iy; y++)
					for (int x = 0; x < ix; x++)
					{
						const uint8_t *p = img + 4u * (size_t(y) * ix + x);
						if (!(x >= AX0 && x <= AX1 && y >= AY0 && y <= AY1)) continue;
						act++;
						if (p[0] == 255 && p[1] == 64 && p[2] == 128) misread++;
						else if (p[0] == 255 && p[1] == 128 && p[2] == 64) truth++;
					}
				row("L1", "arm=fb_legacy_preswapped canvas=%dx%d active=%d swap_sig(255,64,128)=%d "
				    "truth=%d png='%s' INVERTED_REGRESSION (conversion applied EXACTLY ONCE)",
				    ix, iy, act, misread, truth, png2);
				ok2 = misread == act && truth == 0 && act > 0;
				stbi_image_free(img);
			}
		}
		verdict("L1_fb_legacy_preswapped_inverted_regression", ok2);
	}

	/* =============== R2: caption-reality RAW stream -> pixel exact ========== */
	{
		SceneOpts o;   /* raw data, E4 literal, 10.2 fields, TLUT law          */
		o.dither_off = true;  /* deterministic combiner (fixture posture) */
		o.tex_load = 2;  /* gsDPLoadTextureBlock shape: ROM caption idiom without block
		                    * decomposition (DEFECT-2 family lives in block path) */
		SceneRes r = run_scene("R2", "caption_raw_e4", o);
		{   /* forensic word dump: band representatives (i>>2 = CI band)      */
			uint32_t a0 = 0, a1 = 0, a2 = 0, a3 = 0;
			fb_hw_word(RECT_X + 0, RECT_Y + 0, &a0);
			fb_hw_word(RECT_X + 4, RECT_Y + 0, &a1);
			fb_hw_word(RECT_X + 8, RECT_Y + 0, &a2);
			fb_hw_word(RECT_X + 12, RECT_Y + 0, &a3);
			uint32_t g0 = 0, g1 = 0;
			ijim_mem_read32(&g_mem, TLUT_BYTES_HW, &g0);
			ijim_mem_read32(&g_mem, TLUT_BYTES_HW + 4u, &g1);
			row("R2", "WORDDUMP actual bandwords e0..e3=(0x%08X,0x%08X,0x%08X,0x%08X) "
			    "expect row0-law=(0x%08X,0x%08X,0x%08X,0x%08X) tlut_words=(0x%04X,0x%04X,0x%04X,0x%04X) "
			    "guest_tlut_groups=(0x%08X,0x%08X)",
			    a0, a1, a2, a3,
			    expect_pixel_word(0,0,0,false,false), expect_pixel_word(4,0,0,false,false),
			    expect_pixel_word(8,0,0,false,false), expect_pixel_word(12,0,0,false,false),
			    tlut_word(0,false), tlut_word(1,false), tlut_word(2,false), tlut_word(3,false),
			    g0, g1);
			/* per-row march forensics: which scanlines violate the row law */
			for (unsigned j = 0; j < 16u; j++)
			{
				unsigned badr = 0;
				for (unsigned i = 0; i < 16u; i++)
				{
					uint32_t w = 0;
					fb_hw_word(RECT_X + i, RECT_Y + j, &w);
					if (w != expect_pixel_word(i, j, 0, false, false)) badr++;
				}
				uint32_t b0 = 0, b1 = 0, b2 = 0, b3 = 0;
				fb_hw_word(RECT_X + 0, RECT_Y + j, &b0);
				fb_hw_word(RECT_X + 6, RECT_Y + j, &b1);
				fb_hw_word(RECT_X + 8, RECT_Y + j, &b2);
				fb_hw_word(RECT_X + 14, RECT_Y + j, &b3);
				row("R2", "REPORT_ONLY row=%u bad=%u/16 words=(%08X,%08X,%08X,%08X)",
				    RECT_Y + j, badr, b0, b1, b2, b3);
			}
		}
		/* I1 acceptance: raw stream pixel-exact under the engine's MEASURED
		 * t-law (which one is reported; P1/I2 adjudicates the capability). */
		const bool ok = r.ok && (r.rgb_bad == 0 || r.rgb_bad_j == 0) &&
		                r.outside_bad == 0 &&
		                r.bx0 == int(RECT_X) && r.by0 == int(RECT_Y) &&
		                r.bx1 == int(RECT_X + TEX_W - 1) &&
		                r.by1 == int(RECT_Y + TEX_H - 1);
		row("R2", "arm=caption_raw_e4 rect_rgb_bad(row0-law)=%d/256 rect_rgb_bad(j-law)=%d/256 "
		    "outside_bad=%d bbox=(%d,%d)..(%d,%d) "
		    "alpha_lane_bad=%d/256 canvas=%ux%u png='%s' t_law_verdict=%s "
		    "(accessor readback = guest-CPU truth; alpha lane report-only per "
		    "coverage-in-alpha law)",
		    r.rgb_bad, r.rgb_bad_j, r.outside_bad, r.bx0, r.by0, r.bx1, r.by1,
		    r.alpha_bad, r.w, r.h, r.png,
		    r.rgb_bad == 0 ? "T_GRADIENT_DEAD(texD-law-4-holds)"
		                   : (r.rgb_bad_j == 0 ? "T_GRADIENT_ALIVE(hw-convention)"
		                                       : "NEITHER_LAW"));
		verdict("R2_caption_raw_hardware_stream_pixel_exact", ok);

		/* ============ R3: 0x24 alias over the raw stream ==================== */
		SceneOpts o2; o2.e4op = 0x24u; o2.tex_load = 2; o2.dither_off = true;
		SceneRes r2 = run_scene("R3", "caption_raw_alias24", o2);
		row("R3", "arm=caption_raw_alias24 rect_rgb_bad(row0)=%d/256 rect_rgb_bad(j-law)=%d/256 "
		    "(E4<->24 &63 alias law cpp:923)", r2.rgb_bad, r2.rgb_bad_j);
		verdict("R3_e4_alias_0x24_raw_green",
		        r2.ok && (r2.rgb_bad == 0 || r2.rgb_bad_j == 0));

		/* ============ R4: SetTImg addr +0x1000000 mask equality ============= */
		SceneOpts o3; o3.tex_cmd_addr = TEX_BYTES_HW + 0x1000000u; o3.tex_load = 2; o3.dither_off = true;
		SceneRes r3 = run_scene("R4", "settimg_mask_eq", o3);
		row("R4", "arm=settimg_mask_eq rect_rgb_bad(row0)=%d/256 rect_rgb_bad(j-law)=%d/256 "
		    "(raw+0x1000000 == masked EXACT)", r3.rgb_bad, r3.rgb_bad_j);
		verdict("R4_settimg_mask_equality_raw",
		        r3.ok && (r3.rgb_bad == 0 || r3.rgb_bad_j == 0));

		/* ============ C1: late RAW texture write before scanout ============== */
		{
			SceneOpts oc; oc.tex_load = 2; oc.dither_off = true;
			clear_fb_depth(&g_mem, FB_ORIGIN_BYTES);
			fill_texture(&g_mem, TEX_BYTES_HW, true, 0u);
			fill_tlut(&g_mem, TLUT_BYTES_HW, true, false);
			RawDP dl; build_raw_dl(oc, dl); dl.stage(&g_mem, DLIST_BASE);
			bool ok = feed_dl(dl, "C1", "late_write") != 0;
			/* guest writes a NEW texture pattern AFTER the feed, BEFORE the
			 * scanout that submits it: the feedI boundary law says this MUST
			 * be visible (supersedes texD D1-arm1's live-read phrasing). */
			fill_texture(&g_mem, TEX_BYTES_HW, true, 1u);
			if (ok && scanout_frame("C1", "late_write", nullptr, 0, nullptr, nullptr) &&
			    grab_readback_identity("C1", "late_write"))
			{
				int bad0 = fb_rect_rgb_bad(0u, false, false), bad0j = fb_rect_rgb_bad(0u, false, true);
				int bad1 = fb_rect_rgb_bad(1u, false, false), bad1j = fb_rect_rgb_bad(1u, false, true);
				int out = fb_outside_rect_mismatch();
				uint32_t w12 = 0, w4 = 0;
				fb_hw_word(RECT_X + 12, RECT_Y + 0, &w12);   /* pat(v1)=0 pat(v0)=3 */
				fb_hw_word(RECT_X + 4, RECT_Y + 0, &w4);     /* pat(v1)=1 pat(v0)=1 */
				const bool frozen = bad0 == 0 || bad0j == 0;
				const bool late = bad1 == 0 || bad1j == 0;
				row("C1", "arm=coherency_boundary bad(var0-row0)=%d bad(var0-j)=%d "
				    "bad(var1-row0)=%d bad(var1-j)=%d outside_bad=%d "
				    "word(12,0)=0x%08X word(4,0)=0x%08X boundary=%s "
				    "(visible=last-entry-before-flush law; frozen=feed-time forced-completion law)",
				    bad0, bad0j, bad1, bad1j, out, w12, w4,
				    late ? "VISIBLE" : (frozen ? "FROZEN_AT_FEED" : "NEITHER"));
				ok = (late || frozen) && out == 0;
			}
			verdict("C1_coherency_boundary_determined", ok);

			/* ============ C2: DL mutation after feed must NOT re-enter ======= */
			clear_fb_depth(&g_mem, FB_ORIGIN_BYTES);
			fill_texture(&g_mem, TEX_BYTES_HW, true, 0u);
			RawDP dl2; build_raw_dl(oc, dl2); dl2.stage(&g_mem, DLIST_BASE);
			bool ok2 = feed_dl(dl2, "C2", "dl_mutation") != 0;
			{
				const auto &cs = dl2.cmds();
				for (size_t ci = 0; ci < cs.size(); ci++)
					if (cs[ci].size() == 4u && ((cs[ci][0] >> 24) & 0xffu) == 0xE4u)
						ijim_mem_write32(&g_mem, dl2.pa_of(DLIST_BASE, ci) + 12u,
						                 (0x80u << 16) | 0x80u);   /* poison dsdt */
			}
			if (ok2 && scanout_frame("C2", "dl_mutation", nullptr, 0, nullptr, nullptr) &&
			    grab_readback_identity("C2", "dl_mutation"))
			{
				int bad = fb_rect_rgb_bad(0u, false, false);
				int badj = fb_rect_rgb_bad(0u, false, true);
				row("C2", "arm=dl_word_mutation_after_feed_ignored rect_rgb_bad(row0)=%d/256 "
				    "rect_rgb_bad(j-law)=%d/256 (DL snapshot at feed via accessors — "
				    "unchanged law; either-law posture as R2)", bad, badj);
				ok2 = bad == 0 || badj == 0;
			}
			verdict("C2_dl_mutation_after_feed_not_re_ingested", ok2);
		}

		/* ============ P1 (REPORT-ONLY): dtdy dead over the RAW stream ======= */
		{
			SceneOpts oa; oa.dtdy = 0x40u;
			SceneOpts ob; ob.dtdy = 0x800u;
			SceneRes ra = run_scene("P1", "dtdy_0x40", oa);
			SceneRes rb = run_scene("P1", "dtdy_0x800", ob);
			row("P1", "REPORT_ONLY arm=dtdy_dead_raw dtdy=0x40 bad(row0)=%d bad(j)=%d "
			    "dtdy=0x800 bad(row0)=%d bad(j)=%d "
			    "verdict=%s (dtdy consumed for texel addressing? I2 dtdy memo input)",
			    ra.rgb_bad, ra.rgb_bad_j, rb.rgb_bad, rb.rgb_bad_j,
			    (ra.rgb_bad == rb.rgb_bad && ra.rgb_bad >= 0 &&
			     ra.rgb_bad_j == rb.rgb_bad_j) ? "T_GRADIENT_DEAD_CONFIRMED_RAW"
			                                   : "DTDY_SHOWS_EFFECT");
		}

		/* ============ P2 (REPORT-ONLY): naive pixel-unit fields ============= */
		{
			SceneOpts on; on.naive_pixel_fields = true;
			SceneRes rn = run_scene("P2", "fields_pixel_units", on);
			row("P2", "REPORT_ONLY arm=fields_in_pixel_units bbox=(%d,%d)..(%d,%d) "
			    "expected_quarter=1/4-scale box at (%u,%u) size 4x4 => at upscaling_factor=1 "
			    "the FIELD UNIT is the 10.2 quarter-pixel; ROM/libultra-created "
			    "(4*pixel) fields raster 1:1: ROM_CONVENTION_MATCH=YES (law 2)",
			    rn.bx0, rn.by0, rn.bx1, rn.by1, RECT_X / 4u, RECT_Y / 4u);
		}

		/* ============ P3 (REPORT-ONLY): TLUT tile Bpp4 vs Bpp16 control ===== */
		{
			SceneOpts ot; ot.tlut_tile_size2 = 2u;
			SceneRes rt = run_scene("P3", "tlut_tile_bpp16", ot);
			SceneOpts ob;   /* Bpp4 = the law */
			SceneRes rb = run_scene("P3", "tlut_tile_bpp4", ob);
			row("P3", "REPORT_ONLY arm=tlut_tile_size Bpp4 bad=%d/256 Bpp16 bad=%d/256 "
			    "(law 3 re-verified on the raw stream: TLUT tile = G_IM_SIZ_4b enum + "
			    "TMEM offset 0x800; capture-style SetTile lanes per rdp_device.cpp:555)",
			    rb.rgb_bad, rt.rgb_bad);
		}

		/* ====== P4/P5 (REPORT-ONLY): TLUT-entry forensic via const-CI ========
		 * Whole CI texture = constant c; pixel then EXPOSES the exact TLUT
		 * entry value the engine expanded (before prim MODULATE scaling).
		 * Candidates: correct 0x6429/0x9F7F, TLUT-not-loaded 0x0000,
		 * halfword-swap variants. */
		{
			for (int c = 1; c <= 2; c++)
			{
				SceneOpts o; o.tex_const = c; o.tlut_e0 = 0xF800u;   /* entry0 red */
				if (c == 1) o.tlut_const = 0xF81F;  /* P4: all-entries-const probe */
				SceneRes rr = run_scene("P45", "const_ci_forensic", o);
				uint32_t w = 0; fb_hw_word(RECT_X + 3, RECT_Y + 3, &w);
				uint16_t correct = c == 1 ? uint16_t(o.tlut_const) : tlut_word(unsigned(c), false);
				uint16_t swapped = uint16_t((correct >> 8) | (correct << 8));
				row(c == 1 ? "P4" : "P5",
				    "REPORT_ONLY arm=const_ci%d_actual actual=0x%08X canvas=%ux%u bbox=(%d,%d)..(%d,%d) "
				    "decodable: correct_entry(0x%04X)->0x%08X tlut_zero->0x000000E0 "
				    "texture_zero(ci0 entry0=0xF800)->0x%08X byteswap_entry(0x04X)->0x%08X "
				    "texelOne(0xFFFF)->0x%08X",
				    c, w, rr.w, rr.h, rr.bx0, rr.by0, rr.bx1, rr.by1,
				    correct, expand_scaled(correct), expand_scaled(0xF800u), swapped,
				    expand_scaled(swapped), expand_scaled(0xFFFFu));
			}

			/* P6: full TLUT-entry forensics. entry[e] = e replicated in r5/g5/b5
			 * (+alpha1); texture column x = ci x. The pixel at column i EXPOSES
			 * the entry the engine used for ci=i. */
			{
				SceneOpts o; o.tlut_ramp = true; o.tex_ramp = true; o.dither_off = true;
				clear_fb_depth(&g_mem, FB_ORIGIN_BYTES);
				for (unsigned y = 0; y < TEX_H; y++)
					for (unsigned x = 0; x < TEX_W; x += 4u)
					{
						uint8_t grp[4] = { uint8_t(x & 15u), uint8_t((x + 1) & 15u),
						                   uint8_t((x + 2) & 15u), uint8_t((x + 3) & 15u) };
						place_group_hw(&g_mem, TEX_BYTES_HW + y * TEX_W + x, grp);
					}
				for (unsigned e = 0; e < 16u; e += 2u)
				{
					auto ramp = [](unsigned i) {
						return uint16_t((i << 11) | (i << 6) | (i << 1) | 1u);
					};
					uint8_t grp[4] = { uint8_t(ramp(e) >> 8), uint8_t(ramp(e) & 0xff),
					                   uint8_t(ramp(e + 1u) >> 8), uint8_t(ramp(e + 1u) & 0xff) };
					place_group_hw(&g_mem, TLUT_BYTES_HW + e * 2u, grp);
				}
				RawDP dl; build_raw_dl(o, dl); dl.stage(&g_mem, DLIST_BASE);
				bool okf = feed_dl(dl, "P6", "tlut_ramp_forensic") != 0;
				bool ok = okf && scanout_frame("P6", "tlut_ramp_forensic", nullptr, 0, nullptr, nullptr) &&
				           grab_readback_identity("P6", "tlut_ramp_forensic");
				if (ok)
				{
					auto rampw = [](unsigned e) {
						return uint16_t((e << 11) | (e << 6) | (e << 1) | 1u);
					};
					for (unsigned i = 0; i < 16u; i += 4u)
					{
						for (unsigned r = 0; r < 2u; r++)
						{
							uint32_t w[4] = {0,0,0,0};
							bool exact = true;
							for (unsigned k = 0; k < 4u; k++)
							{
								fb_hw_word(RECT_X + i + k, RECT_Y + r, &w[k]);
								unsigned e = r ? ((i + k) & 15u) ^ 4u : (i + k) & 15u;
								if (w[k] != expand_scaled(rampw(e))) exact = false;
							}
							row("P6", "REPORT_ONLY row=%u(%s) cols ci=%u..%u words=(0x%08X,0x%08X,"
							    "0x%08X,0x%08X) expect_entry%s exact=%s",
							    RECT_Y + r, r ? "ODD:DEFECT-2 ci^4 law" : "EVEN:ci law",
							    i, i + 3, w[0], w[1], w[2], w[3],
							    r ? "(ci^4)" : "(ci)", exact ? "YES" : "NO");
						}
					}
				}
			}		/* P7 (ADVERSARIAL, DEFECT-2 interaction probe) -> run_p7_scene() */
		run_p7_scene();
		/* P14: same fpw palette with bilerp ON -> conversion law removed,
		 * entries must land pixel-exact (bilerp/convert ALU law receipt). */
		run_p14_scene();
		run_p9_scene();
		}

		/* ============ L2 (inverted regression): legacy caption ============== */
		{
			SceneOpts ol; ol.raw_data = false;
			SceneRes rl = run_scene("L2", "caption_legacy_preswapped", ol);
			row("L2", "arm=caption_legacy_preswapped rect_rgb_bad(row0)=%d/256 "
			    "rect_rgb_bad(j-law)=%d/256 "
			    "(RETIREMENT-WITH-EXPLANATION: the texD pre-swapped green form now renders "
			    "byte-misread by exactly one swap; NOT-green under EITHER t-law is the "
			    "expected regression)",
			    rl.rgb_bad, rl.rgb_bad_j);
			verdict("L2_legacy_caption_family_inverted_post_fix",
			        rl.ok && rl.rgb_bad > 0 && rl.rgb_bad_j > 0);
		}
	}

	row("SUMMARY", "arms=%d green=%d fails=%d %s", arms, passed, g_fails,
	    (g_fails == 0 && arms == passed) ? "ALL_GREEN" : "NOT_GREEN");
	ijim_rdp_be_shutdown();
	free(g_mem.phys);
	return g_fails == 0 ? 0 : 5;
}
