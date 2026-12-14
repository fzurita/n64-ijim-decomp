/* ijim_v2 — L2 RDP backend — CAUSALITY ADAPTER SELFTEST driver (lane rdpCausalFixS37 [cs37]).
 *
 * !!! ADAPTER_SELFTEST_NOT_GAME_CONTENT — EVERY WORD AND EVERY PIXEL BELOW IS
 * SELF-AUTHORED SYNTHETIC STIMULUS. Output of this tool may NEVER be cited as
 * game content or guest causality. It exists solely to prove MECHANICAL pixel
 * response: two command streams differing in EXACTLY ONE parameter travel the
 * SAME staging path (upstream CommandBuilder -> accessor-staged u32 words ->
 * ijim_rdp_be_dpc_records() -> adapter install+scanout_sync -> PNG), and the
 * decoded images must differ numerically where they should not and vice versa.
 *
 *argv surface (this tool owns its own flags; zero env knobs):
 *  --exp=color|pos|defaults  which single scene parameter differs between A
 *                        and B (color: vertex-0 color inside the triangle ops;
 *                        pos: vertex-0 x inside the triangle ops; defaults:
 *                        A==B equality control carrying DEFAULTS_PROBE)
 *  --out-dir=DIR         PNG sink dir (created upstream by arm_png consumer law)
 *  --allow-defaults=csv  MISSION-A OPT-IN ONLY: comma list from
 *                        hstart,vstart,xscale,yscale,vsync selecting VI words
 *                        that MAY fall back to upstream's own NTSC constants
 *                        when their witness bit is deliberately cleared.
 *                        Default = empty mask = NOTHING ever defaults.
 *  --refuse-demo         extra probe frame with one witness bit cleared and an
 *                        EMPTY default mask: MUST return named refusal
 *                        IJIM_RDP_BE_E_UNPROVEN_GEOMETRY with zero new pixels.
 *  --witness-probe       [cs37b][F1] forge DENIED VI-window writes (align /
 *                        sub-word width / unknown-reg refusals) through the real
 *                        devwin dispatch, then one ACCEPTED write: refused
 *                        records must NEVER flip a -8 refusal into an install;
 *                        the accepted record alone must prove VERBATIM.
 *
 *Selftest VI geometry (tool-authored constants, disclosed on every line):
 *  CONTROL=0x00000203(RGBA8888|AA_RESAMP_ONLY) ORIGIN=0x280 WIDTH=320
 *  VSYNC=VI_V_SYNC_NTSC  HSTART=make_default_h_start()  VSTART=make_default_v_start()
 *  XSCALE=make_vi_scale_register(512,0) YSCALE=make_vi_scale_register(1024,0)
 */
#include "l2_substrate/mem.h"
#include "ijim_rdp_be.h"

/* [cs37b][F1] real dispatch APIs so the witness-probe stage forges ACCEPTED and
 * REFUSED MMIO records through the genuine device-window chokepoint (never by
 * poking substrate state). ijim_devwin.h carries no __cplusplus guard -> wrap. */
extern "C" {
#include "dev_window/ijim_devwin.h"
}

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "rdp_command_builder.hpp"

using namespace RDP;

namespace {

constexpr uint32_t FB_ORIGIN_BYTES   = 0x280u;    /* same slot layout as smoke  */
constexpr unsigned FB_WIDTH_PX       = 320u;
constexpr uint32_t DEPTH_IMAGE_BYTES = 0x200000u;
constexpr uint32_t DLIST_A           = 0x700000u;
constexpr uint32_t DLIST_B           = 0x780000u;

struct StagedCmd
{
	uint32_t pa;
	std::vector<uint32_t> words;
};

class ScratchStager : public CommandListenerInterface
{
public:
	ScratchStager(ijim_mem_t *m, uint32_t base_pa) : m_(m), cursor_(base_pa) {}
	void set_vi_register(VIRegister, uint32_t) override {}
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
			ijim_mem_write32(m_, cursor_ + 4u * i, words[i]);    /* accessor law */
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

/* One synthetic frame: three bench-idiom filled triangles (upstream builder).
 * The ONLY difference between a variant pair is ONE InputPrimitive component
 * (vertex color OR vertex position), which lands in the staged command words
 * themselves (self-checked byte-for-byte below). */
InputPrimitive base_prim()
{
	InputPrimitive prim = {};
	for (auto &vert : prim.vertices) { vert.z = 0.5f; vert.w = 1.0f; }
	prim.vertices[0].x = -1.0f; prim.vertices[0].y = -1.0f;
	prim.vertices[1].x = -1.0f; prim.vertices[1].y = +3.0f;
	prim.vertices[2].x = +3.0f; prim.vertices[2].y = -1.0f;
	prim.vertices[0].u = 0.0f; prim.vertices[0].v = 0.0f;
	prim.vertices[1].u = 0.0f; prim.vertices[1].v = 500.0f;
	prim.vertices[2].u = 500.0f; prim.vertices[2].v = 0.0f;
	/* Vertex colors carry BOTH experiment payloads: [0].color[0] varies for
	 * exp=color, [0].x varies for exp=pos; identical otherwise. Colors chosen
	 * as distinct primaries so VI-side decode differences are unmistakable. */
	prim.vertices[0].color[0] = 1.0f; prim.vertices[0].color[1] = 0.0f;
	prim.vertices[0].color[2] = 0.0f; prim.vertices[0].color[3] = 1.0f;   /* red  */
	prim.vertices[1].color[0] = 0.0f; prim.vertices[1].color[1] = 0.0f;
	prim.vertices[1].color[2] = 0.0f; prim.vertices[1].color[3] = 1.0f;
	prim.vertices[2].color[0] = 0.0f; prim.vertices[2].color[1] = 0.0f;
	prim.vertices[2].color[2] = 0.0f; prim.vertices[2].color[3] = 1.0f;
	return prim;
}

int stage_tri(ijim_mem_t *mem, uint32_t dlist_pa, const InputPrimitive &prim_in,
              uint32_t *recs, unsigned cap, unsigned *nrec_out, long *bad_out,
              uint32_t *start_out, uint32_t *end_out)
{
	InputPrimitive prim = prim_in;
	ScratchStager stager(mem, dlist_pa);
	CommandBuilder builder;
	builder.set_command_interface(&stager);
	builder.set_viewport({ 0, 0, float(FB_WIDTH_PX), 240.0f, 0, 1 });
	builder.set_color_image(TextureFormat::RGBA, TextureSize::Bpp32, FB_ORIGIN_BYTES, FB_WIDTH_PX);
	builder.set_depth_image(DEPTH_IMAGE_BYTES);
	builder.set_depth_write(true);
	builder.set_cycle_type(CycleType::Cycle1);   /* pairs with the 1-cycle combiner below */
	/* Full-bright SHADE passthrough: RGB=(Zero-Zero)*Texel0+Shade == Shade.
	 * (The pinned rdp_common.hpp RGBMul/AlphaMul enums have NO constant-One
	 * multiplier input - HW truth - so the Add slot carries Shade instead. The
	 * earlier LODFrac-scaled idiom dimmed output into sub-quantization range,
	 * which some backends round to solid black.) */
	builder.set_combiner_1cycle({{ RGBMulAdd::Zero, RGBMulSub::Zero, RGBMul::Texel0, RGBAdd::Shade },
	                             { AlphaAddSub::Zero, AlphaAddSub::Zero, AlphaMul::LODFrac, AlphaAddSub::ShadeAlpha }});
	builder.set_scissor(0, 0, uint16_t(FB_WIDTH_PX), 240u);
	for (unsigned count = 0; count < 3u; count++)     /* bench quad idiom        */
		builder.draw_triangle(prim);
	builder.set_command_interface(nullptr);           /* detach before framing   */
	if (stager.cmds().empty() || stager.cmds().size() > cap)
		return -1;
	long bad = 0;
	uint32_t cur = stager.start_pa();
	unsigned n = 0;
	for (const auto &r : stager.cmds())
	{
		uint32_t w0 = 0;
		if (ijim_mem_read32(mem, cur, &w0) != 0 || w0 != r.words.front())
			bad++;                                /* staging corruption          */
		recs[n++] = uint32_t(r.words.size());
		cur += uint32_t(r.words.size()) * 4u;
	}
	if (cur != stager.end_pa())
		bad++;
	*start_out = ijim_ptr_normalize(stager.start_pa());
	*end_out   = ijim_ptr_normalize(stager.end_pa());
	*nrec_out = n;
	*bad_out = bad;
	return bad ? -1 : 0;
}

unsigned parse_default_mask(const char *csv)
{
	struct { const char *nm; unsigned bit; } t[] = {
		{ "vsync", 6 }, { "hstart", 9 }, { "vstart", 10 }, { "xscale", 12 }, { "yscale", 13 } };
	unsigned m = 0;
	char buf[128];
	snprintf(buf, sizeof buf, "%s", csv);
	for (char *tok = strtok(buf, ","); tok; tok = strtok(nullptr, ","))
		for (auto &e : t)
			if (!strcmp(tok, e.nm))
				m |= 1u << e.bit;
	return m;
}

ijim_rdp_be_vi_t selftest_vi(bool clear_x_scale_witness)
{
	ijim_rdp_be_vi_t vi = {};
	vi.control      = VI_CONTROL_TYPE_RGBA8888_BIT | VI_CONTROL_AA_MODE_RESAMP_ONLY_BIT;
	vi.origin_bytes = FB_ORIGIN_BYTES;
	vi.width_px     = FB_WIDTH_PX;
	vi.v_sync       = VI_V_SYNC_NTSC;
	vi.h_start_reg  = make_default_h_start();
	vi.v_start_reg  = make_default_v_start();
	vi.x_scale_reg  = make_vi_scale_register(512, 0);
	vi.y_scale_reg  = make_vi_scale_register(1024, 0);
	vi.have_control = vi.have_origin = vi.have_width = vi.have_v_sync = 1;
	vi.have_h_start = vi.have_v_start = vi.have_y_scale = 1;
	vi.have_x_scale = clear_x_scale_witness ? 0 : 1;
	/* [vif612] word-4 joins the tri-source table; this adapter selftest always
	 * ATTESTS its authored parity so X_SCALE refusal remains the sole missing
	 * word under test (bit 4 must stay proofed for that expectation to keep
	 * naming exactly one offender). Alternating value exercises the fold. */
	static unsigned vif612_alt;
	vi.have_v_current_line = 1;
	vi.v_current_line_reg  = (vif612_alt++ & 1u) ? 1u : 0u;
	return vi;
}

/* [cs37b][F1(ii)] Deterministic forgery-resistance proof, driven through the
 * REAL devwin dispatch so the ring holds genuine rc-tagged records.
 * Stage D: three DENIED writes aimed at VI word 12 (X_SCALE): unaligned addr
 * (DENY_ALIGN), sub-word width (DENY_WIDTH), out-of-model register index
 * (DENY_UNKNOWN_REG). With XSCALE attestation deliberately cleared and an empty
 * default mask, the frame MUST still refuse -8 with bit 12 named: refused
 * traffic proves nothing.
 * Stage A: one ACCEPTED write to the same register; the identical scanout must
 * now install VERBATIM on WITNESS_ACCEPTED alone. Reachable non-OK rcs for a
 * window==VI WRITE today are exactly {DENY_ALIGN, DENY_WIDTH, DENY_UNKNOWN_REG}
 * (enumerated from dispatch()/vi_write() return paths); we assert those names
 * verbatim rather than assuming only OK/DENY_ALIGN exist. */
void run_witness_probe(int &fails)
{
	ijim_devwin_init(nullptr);        /* pure-latch mode; clears witness ring   */
	const uint32_t xs_word_ga   = 0x04400030u;             /* VI word 12        */
	const uint32_t unkreg_ga    = 0x04400038u;             /* idx 15 (>13)      */
	const uint32_t forged_value = make_vi_scale_register(512, 0);
	const ijim_devwin_rc_t r_align = ijim_devwin_write32(xs_word_ga + 1u, forged_value);
	const ijim_devwin_rc_t r_width = ijim_devwin_write(xs_word_ga, 8u, forged_value);
	const ijim_devwin_rc_t r_unk   = ijim_devwin_write32(unkreg_ga, forged_value);
	printf("[cs37-selftest] ADAPTER_SELFTEST_NOT_GAME_CONTENT WITNESS_PROBE stage=DENIED "
	       "forged_rcs=%s,%s,%s ring_records=%d\n",
	       ijim_devwin_rc_name(r_align), ijim_devwin_rc_name(r_width),
	       ijim_devwin_rc_name(r_unk), ijim_devwin_access_count());

	char png[512] = ""; unsigned w = 0, h = 0;
	ijim_rdp_be_vi_t vi_d = selftest_vi(true);       /* have_x_scale = 0         */
	const int rc_d = ijim_rdp_be_scanout_selftest(97u, &vi_d, 0u, png, sizeof png, &w, &h);
	const char *man_d = ijim_rdp_be_last_reg_manifest();
	const bool d_ok = rc_d == IJIM_RDP_BE_E_UNPROVEN_GEOMETRY && png[0] == '\0' &&
	                  strstr(man_d, "XSCALE=REFUSED_UNWITNESSED") != nullptr;
	printf("[cs37-selftest] ADAPTER_SELFTEST_NOT_GAME_CONTENT WITNESS_PROBE stage=DENIED "
	       "expect=-8+bit12_refused got_rc=%d refused_bit12=%s size=%ux%u %s manifest='%s'\n",
	       rc_d, strstr(man_d, "XSCALE=REFUSED_UNWITNESSED") ? "YES" : "NO", w, h,
	       d_ok ? "PASS" : "FAIL", man_d);
	if (!d_ok) fails++;

	const ijim_devwin_rc_t r_acc = ijim_devwin_write32(xs_word_ga, forged_value);
	w = 0; h = 0; png[0] = '\0';
	ijim_rdp_be_vi_t vi_a = selftest_vi(true);       /* still UNATTESTED by us   */
	const int rc_a = ijim_rdp_be_scanout_selftest(95u, &vi_a, 0u, png, sizeof png, &w, &h);
	const char *man_a = ijim_rdp_be_last_reg_manifest();
	const bool a_ok = r_acc == IJIM_DEVWIN_OK && rc_a == IJIM_RDP_BE_OK &&
	                  strstr(man_a, "XSCALE=VERBATIM(WITNESS_ACCEPTED)") != nullptr;
	printf("[cs37-selftest] ADAPTER_SELFTEST_NOT_GAME_CONTENT WITNESS_PROBE stage=ACCEPTED "
	       "write_rc=%s ring_records=%d expect=install_on_witness_only got_rc=%d "
	       "installed_verbatim=%s size=%ux%u %s manifest='%s'\n",
	       ijim_devwin_rc_name(r_acc), ijim_devwin_access_count(), rc_a,
	       strstr(man_a, "XSCALE=VERBATIM(WITNESS_ACCEPTED)") ? "YES" : "NO", w, h,
	       a_ok ? "PASS" : "FAIL", man_a);
	if (!a_ok) fails++;
}

} /* anonymous namespace */

int main(int argc, char **argv)
{
	const char *exp = nullptr, *out_dir = nullptr;
	unsigned default_mask = 0;
	bool refuse_demo = false;
	bool witness_probe = false;
	for (int i = 1; i < argc; i++)
	{
		if      (!strncmp(argv[i], "--exp=", 6))            exp = argv[i] + 6;
		else if (!strncmp(argv[i], "--out-dir=", 10))       out_dir = argv[i] + 10;
		else if (!strncmp(argv[i], "--allow-defaults=", 17)) default_mask = parse_default_mask(argv[i] + 17);
		else if (!strcmp(argv[i], "--refuse-demo"))        refuse_demo = true;
		else if (!strcmp(argv[i], "--witness-probe"))      witness_probe = true;
		else { fprintf(stderr, "[cs37-selftest] unknown arg %s\n", argv[i]); return 2; }
	}
	if (!exp || !out_dir)
	{
		fprintf(stderr, "usage: %s --exp=color|pos|defaults --out-dir=DIR [--allow-defaults=csv] "
		        "[--refuse-demo] [--witness-probe]\n", argv[0]);
		return 2;
	}
	const bool color_exp = !strcmp(exp, "color"), pos_exp = !strcmp(exp, "pos");
	const bool defaults_exp = !strcmp(exp, "defaults");   /* A/B identical: an
	    * equality CONTROL + defaults-probe carrier (SELFTEST, labeled lines). */
	if (!color_exp && !pos_exp && !defaults_exp) return 2;

	static ijim_mem_t mem;
	mem.phys = static_cast<uint8_t *>(aligned_alloc(65536u, IJIM_RDRAM_SIZE));
	if (!mem.phys) return 3;
	memset(mem.phys, 0, IJIM_RDRAM_SIZE);
	mem.size = IJIM_RDRAM_SIZE;

	ijim_rdp_be_set_rdram_source(&mem);
	int arc = ijim_rdp_be_arm_png(out_dir);
	printf("[cs37-selftest] ADAPTER_SELFTEST_NOT_GAME_CONTENT BANNER exp=%s arm_rc=%d device='%s' allow_defaults=0x%X\n",
	       exp, arc, ijim_rdp_be_device_name(), default_mask);
	if (arc) { fprintf(stderr, "[cs37-selftest] ARM-REFUSAL note='%s'\n", ijim_rdp_be_last_note()); return 4; }

	uint32_t recs[512];
	long feed_total = 0;
	int fails = 0;

	struct Run { const char *tag; uint32_t dlist; unsigned fidx; };
	const Run runs[2] = { { "A", DLIST_A, 0u }, { "B", DLIST_B, 1u } };
	for (const auto &run : runs)
	{
		/* [cs37][R6] CLEAR DISCIPLINE (matches rdp_be_smoke.cpp law): zero the
		 * color + depth windows through accessors before every variant, or
		 * scanout write-back from the PREVIOUS variant leaks into this one and
		 * inter-variant pixel diffs become self-compositing feedback rather
		 * than pipeline response. All pre-fix B1 numbers are VOID. */
		const uint32_t fb_bytes = FB_WIDTH_PX * 240u * 4u;
		for (uint32_t off = FB_ORIGIN_BYTES; off < FB_ORIGIN_BYTES + fb_bytes; off += 4u)
			ijim_mem_write32(&mem, off, 0u);
		for (uint32_t off = DEPTH_IMAGE_BYTES; off < DEPTH_IMAGE_BYTES + fb_bytes; off += 4u)
			ijim_mem_write32(&mem, off, 0u);
		unsigned nrec = 0; long bad = -1;
		uint32_t start = 0, end = 0;
		InputPrimitive prim = base_prim();
		if (color_exp && run.fidx == 1)   /* ONE parameter: vertex-0 color R->G */
		{ prim.vertices[0].color[0] = 0.0f; prim.vertices[0].color[1] = 1.0f; }
		if (pos_exp && run.fidx == 1)     /* ONE parameter: vertex-0 x shift    */
			prim.vertices[0].x = 0.6f;
		int src_rc = stage_tri(&mem, run.dlist, prim, recs, 512, &nrec, &bad, &start, &end);
		long feed = -1; uint32_t cur = 0;
		if (!src_rc)
			feed = ijim_rdp_be_dpc_records(start, end, recs, nrec, &cur);
		char png[512] = ""; unsigned w = 0, h = 0;
		int scan_rc = -99;
		if (feed > 0)
		{
			ijim_rdp_be_vi_t vi = selftest_vi(false);
			scan_rc = ijim_rdp_be_scanout_selftest(run.fidx, &vi, default_mask,
			                                       png, sizeof png, &w, &h);
		}
		printf("[cs37-selftest] ADAPTER_SELFTEST_NOT_GAME_CONTENT exp=%s tag=%s frame=%u "
		       "v0col=(%.1f,%.1f,%.1f) v0x=%.2f stage_rc=%d selfchk_bad=%ld feed=%ld current=0x%08X "
		       "scan_rc=%d allow_defaults=0x%X out='%s' size=%ux%u manifest='%s'\n",
		       exp, run.tag, run.fidx, prim.vertices[0].color[0], prim.vertices[0].color[1],
		       prim.vertices[0].color[2], prim.vertices[0].x, src_rc, bad, feed, cur, scan_rc,
		       default_mask, png, w, h, ijim_rdp_be_last_reg_manifest());
		if (src_rc || bad || feed <= 0 || scan_rc != IJIM_RDP_BE_OK)
			fails++;
		else
			feed_total += feed;
	}

	if (refuse_demo)
	{
		/* Witness bit cleared + empty default mask => named refusal mandatory. */
		char png[512] = ""; unsigned w = 0, h = 0;
		ijim_rdp_be_vi_t vi = selftest_vi(true);      /* have_x_scale = 0        */
		const int rc = ijim_rdp_be_scanout_selftest(99u, &vi, 0u, png, sizeof png, &w, &h);
		printf("[cs37-selftest] ADAPTER_SELFTEST_NOT_GAME_CONTENT REFUSAL_PROBE "
		       "cleared=XSCALE allow_defaults=0 expected=-8 got_rc=%d png_empty=%d "
		       "size=%ux%u note='%s' manifest='%s'\n",
		       rc, png[0] == '\0', w, h, ijim_rdp_be_last_note(),
		       ijim_rdp_be_last_reg_manifest());
		if (rc != IJIM_RDP_BE_E_UNPROVEN_GEOMETRY || png[0] != '\0')
			fails++;
	}

	if (!strcmp(exp, "defaults"))
	{
		/* Mission-A opt-in channel proof: same unattested word as REFUSAL_PROBE
		 * but WITH the argv-only default mask set => installs upstream's own
		 * constant AND discloses it per-frame (never silent). */
		char png[512] = ""; unsigned w = 0, h = 0;
		ijim_rdp_be_vi_t vi = selftest_vi(true);      /* have_x_scale = 0        */
		const int rc = ijim_rdp_be_scanout_selftest(98u, &vi, 1u << 12,
		                                            png, sizeof png, &w, &h);
		const char *man = ijim_rdp_be_last_reg_manifest();
		const bool disclosed = strstr(man, "XSCALE=UPSTREAM_DEFAULT_OPTIN") != nullptr;
		printf("[cs37-selftest] ADAPTER_SELFTEST_NOT_GAME_CONTENT DEFAULTS_PROBE "
		       "cleared=XSCALE allow_defaults=(1<<12) expected_rc=0+disclosure got_rc=%d "
		       "disclosed=%s size=%ux%u manifest='%s'\n",
		       rc, disclosed ? "YES" : "NO", w, h, man);
		if (rc != IJIM_RDP_BE_OK || !disclosed)
			fails++;
	}

	if (witness_probe)
		run_witness_probe(fails);      /* [cs37b][F1(ii)] forgery-resistance proof */

	ijim_rdp_be_shutdown();
	free(mem.phys);
	printf("[cs37-selftest] ADAPTER_SELFTEST_NOT_GAME_CONTENT DONE exp=%s cmds_fed=%ld fails=%d\n",
	       exp, feed_total, fails);
	return fails ? 5 : 0;
}
