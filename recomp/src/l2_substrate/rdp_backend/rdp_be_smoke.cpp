/* ijim_v2 — L2 RDP backend — TOOL-INTEGRATION SMOKE staging (lane rdpLinkS21).
 *
 * !!! NOT GAME CONTENT !!! See rdp_be_smoke.h for the full law. This file
 * contains NO rasterization and NO invented opcodes: every word reaching the
 * guest-memory scratch comes from upstream RDP::CommandBuilder, whose scene
 * configuration below is transcribed from upstream rdp_bench.cpp main_inner()
 * lines ~84-115 (viewport/color-image/scissor/tile/combiner setup) and whose
 * triangle vertices are transcribed verbatim from rdp_bench.cpp
 * generate_input_primitive(). Frame-to-frame variation = the bench's own
 * `(iter & 3)` color-image-address rotation idiom.
 */
#include "rdp_be_smoke.h"
#include "ijim_rdp_be.h"

#include <cstring>
#include <vector>

#include "rdp_command_builder.hpp"
#include "rdp_common.hpp"

using namespace RDP;

namespace {

constexpr uint32_t FB_ORIGIN_BYTES   = 0x280u;      /* matches latched geometry */
constexpr unsigned FB_WIDTH_PX       = 320u;        /* matches latched geometry */
constexpr uint32_t DEPTH_IMAGE_BYTES = 0x200000u;   /* bench-style depth slot   */
constexpr uint32_t TILE_SOURCE_BYTES = 0x600000u;   /* load-tile source region  */

struct StagedCmd
{
	uint32_t pa;
	std::vector<uint32_t> words;
};

class ScratchStager : public CommandListenerInterface
{
public:
	ScratchStager(ijim_mem_t *m, uint32_t base_pa) : m_(m), cursor_(base_pa) {}

	void set_vi_register(VIRegister, uint32_t) override {}    /* we latch our own */
	void signal_complete() override {}
	void end_frame() override {}
	void eof() override {}
	void update_rdram(const void *, size_t, size_t) override {}
	void update_hidden_rdram(const void *, size_t, size_t) override {}

	void command(Op, uint32_t num_words, const uint32_t *words) override
	{
		StagedCmd rec;
		rec.pa = cursor_;
		for (uint32_t i = 0; i < num_words; i++)
		{
			ijim_mem_write32(m_, cursor_ + 4u * i, words[i]);  /* accessor law */
			rec.words.push_back(words[i]);
		}
		cursor_ += num_words * 4u;
		cmds_.push_back(std::move(rec));
	}

	uint32_t start_pa() const { return cmds_.empty() ? 0u : cmds_.front().pa; }
	uint32_t end_pa() const { return cursor_; }
	const std::vector<StagedCmd> &cmds() const { return cmds_; }

private:
	ijim_mem_t *m_;
	uint32_t cursor_;
	std::vector<StagedCmd> cmds_;
};

/* VERBATIM transcription of rdp_bench.cpp generate_input_primitive() @1cecd04. */
InputPrimitive bench_input_primitive()
{
	InputPrimitive prim = {};
	for (auto &vert : prim.vertices)
	{
		vert.z = 0.5f;
		vert.w = 1.0f;
	}
	prim.vertices[0].x = -1.0f;
	prim.vertices[0].y = -1.0f;
	prim.vertices[1].x = -1.0f;
	prim.vertices[1].y = +3.0f;
	prim.vertices[2].x = +3.0f;
	prim.vertices[2].y = -1.0f;
	prim.vertices[0].u = 0.0f;
	prim.vertices[0].v = 0.0f;
	prim.vertices[1].u = 0.0f;
	prim.vertices[1].v = 500.0f;
	prim.vertices[2].u = 500.0f;
	prim.vertices[2].v = 0.0f;
	prim.vertices[0].color[0] = 1.0f;
	prim.vertices[1].color[1] = 1.0f;
	prim.vertices[2].color[2] = 1.0f;
	return prim;
}

} /* anonymous namespace */

extern "C" int ijim_rdp_be_smoke_stage_frame(ijim_mem_t *scratch, uint32_t dlist_pa,
                                             unsigned frame_index,
                                             uint32_t *start_out, uint32_t *end_out,
                                             uint32_t *records_out, unsigned records_cap,
                                             unsigned *num_records_out,
                                             long *selfcheck_bad_out)
{
	if (!ijim_mem_ready(scratch) || (dlist_pa & 3u) != 0u)
		return IJIM_RDP_BE_E_ARGS;
	/* The display list must live above fb(0x280)/depth(0x20_0000)/tile-source
	 * (0x60_0000) regions and have 1 MiB of headroom inside the store. */
	if (dlist_pa < 0x700000u || dlist_pa + 0x100000u > scratch->size)
		return IJIM_RDP_BE_E_ARGS;

	const unsigned width = FB_WIDTH_PX, height = 240u;   /* bench-style extents  */
	auto prim = bench_input_primitive();

	/* [cs37][R6] FRAMEBUFFER CLEAR DISCIPLINE (previously ABSENT): upstream's
	 * model assumes the GUEST re-renders its whole framebuffer every frame;
	 * this bench scene does NOT cover the full window, so residual pixels and
	 * stale depth from previous scanout write-backs would leak across frames.
	 * That made any "inter-frame animation" observed before this commit
	 * SELF-COMPOSITING FEEDBACK, not pipeline liveness (review finding R6; all
	 * such pre-fix diffs are VOID). Zeroing the declared color+depth windows
	 * through the mem accessors makes each staged frame start from a clean
	 * slate. Tile-source region is left alone (load-tile reads constants). */
	const uint32_t fb_bytes = width * height * 4u;
	if (FB_ORIGIN_BYTES + fb_bytes > scratch->size ||
	    DEPTH_IMAGE_BYTES + fb_bytes > scratch->size)
		return IJIM_RDP_BE_E_RANGE;              /* store too small for layout  */
	for (uint32_t off = FB_ORIGIN_BYTES; off < FB_ORIGIN_BYTES + fb_bytes; off += 4u)
		ijim_mem_write32(scratch, off, 0u);
	for (uint32_t off = DEPTH_IMAGE_BYTES; off < DEPTH_IMAGE_BYTES + fb_bytes; off += 4u)
		ijim_mem_write32(scratch, off, 0u);

	ScratchStager stager(scratch, dlist_pa);
	CommandBuilder builder;
	builder.set_command_interface(&stager);

	/* Scene configuration: upstream rdp_bench main_inner() idiom; color image
	 * placed at OUR latched origin/format so scanout sees real RDP output.
	 * [cs37][R6] The old "(frame_index & 3u) * 0u" term was DEAD MATH that
	 * pretended a rotation idiom while provably staging an identical list on
	 * every frame; removed rather than dressed up. Stage truly varies nothing
	 * per frame now, which is HONEST: invariance here is by design. */
	builder.set_viewport({ 0, 0, float(width), float(height), 0, 1 });
	builder.set_color_image(TextureFormat::RGBA, TextureSize::Bpp32,
	                        FB_ORIGIN_BYTES, width);
	builder.set_depth_image(DEPTH_IMAGE_BYTES);
	builder.set_depth_write(true);
	builder.set_cycle_type(CycleType::Cycle2);
	builder.set_combiner_1cycle({{ RGBMulAdd::Shade, RGBMulSub::Texel0, RGBMul::LODFrac, RGBAdd::Zero },
	                             { AlphaAddSub::ShadeAlpha, AlphaAddSub::Zero, AlphaMul::Texel0Alpha, AlphaAddSub::Zero }});
	builder.set_scissor(0, 0, uint16_t(width), uint16_t(height));

	TileMeta meta = {};
	meta.size = TextureSize::Bpp32;
	meta.fmt = TextureFormat::RGBA;
	meta.stride = 32;
	meta.flags = TILE_INFO_CLAMP_S_BIT | TILE_INFO_CLAMP_T_BIT;
	builder.set_tile(0, meta);
	builder.set_tile_size(0, 0, 0, 16, 16);
	meta.offset = 2048;
	builder.set_tile(1, meta);
	builder.set_tile_size(1, 0, 0, 16, 16);

	for (unsigned count = 0; count < 3u; count++)     /* bench draws quads/frame */
		builder.draw_triangle(prim);
	builder.set_command_interface(nullptr);           /* detach before staging   */

	if (stager.cmds().empty())
		return IJIM_RDP_BE_E_INTERNAL;
	if (stager.cmds().size() > records_cap)
		return IJIM_RDP_BE_E_RANGE;                /* caller buffer too small     */

	/* [cs37][R5] Self-check EXTENDED (was: first word only + span sum, while
	 * rdp_be_smoke.h claimed command-boundary agreement with "our generic DPC
	 * walker" - an overclaim: no walker participates here). It NOW verifies
	 * EVERY staged u32 word re-read through ijim_mem_read32() at its declared
	 * offset, plus exact span-sum closure. That is what the header documents
	 * today. (ijim_rdp_be_dpc_range remains a separate legacy walker with zero
	 * callers; see its own header note.) */
	(void)frame_index;   /* [cs37][R6] retained in signature for ABI stability;
	                      * staging is deliberately frame-invariant by design. */
	long bad = 0;
	uint32_t cur = stager.start_pa();
	unsigned nrec = 0;
	for (const auto &rec : stager.cmds())
	{
		for (unsigned wi = 0; wi < rec.words.size(); wi++)
		{
			uint32_t w = 0;
			if (ijim_mem_read32(scratch, cur + 4u * wi, &w) != 0 ||
			    w != rec.words[wi])
				bad++;                             /* staging corruption          */
		}
		records_out[nrec++] = static_cast<uint32_t>(rec.words.size());
		cur += static_cast<uint32_t>(rec.words.size()) * 4u;
	}
	if (cur != stager.end_pa())
		bad++;

	*start_out = ijim_ptr_normalize(stager.start_pa());
	*end_out   = ijim_ptr_normalize(stager.end_pa());
	*num_records_out = nrec;
	if (selfcheck_bad_out)
		*selfcheck_bad_out = bad;
	return bad ? IJIM_RDP_BE_E_INTERNAL : IJIM_RDP_BE_OK;
}
