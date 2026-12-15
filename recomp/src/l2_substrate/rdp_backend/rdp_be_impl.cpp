/* ijim_v2 — L2 RDP backend — REAL paraLLEl-RDP adapter (lane rdpLinkS21 [rl21]).
 *
 * Links parallel-rdp@1cecd04 CommandProcessor onto a real Vulkan device via
 * Granite@cf71dee WSI and drives it from substrate data only:
 *   - DPC_START..DPC_END spans read through ijim_mem_read32() (mem chokepoint),
 *   - VI register words sourced from our latched witness geometry,
 *   - two sinks: headless offscreen -> PNG, or a real Xlib VkSurface window.
 *
 * NO hand-written rasterization exists in this file: pixels come exclusively
 * from RDP::CommandProcessor::scanout*(). The only embedded GPU programs are
 * upstream's own glslc-generated blit SPIR-V (see upstream_blit_shaders.inc
 * attribution).
 *
 * NOTE ON THE BLIT PATH + platform classes: structurally modeled on upstream
 * integration_example.cpp (MIT, Themaister); the SPIR-V blobs are verbatim.
 */
#include "ijim_rdp_be.h"
#include "vi_canvas_height_law.h" /* [cl122] pure effective-serrate disclosure law */
#include "l2_substrate/ijim_memwatch.h" /* [mwsMWS725] inert boundary seams */

#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>   /* [dr572] std::min in the precise repair loop          */
#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include <unistd.h>   /* access() for the interim-ICD pin check                */
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#include "global_managers_init.hpp"
#ifdef _WIN32
#include "filesystem.hpp"       /* [winRecompFix] exe-relative "rdp" backend */
#include "os_filesystem.hpp"    /* [winRecompFix] Granite::OSFilesystem      */
#include "path_utils.hpp"       /* [winRecompFix] Granite::Path helpers      */
#endif
#include "thread_group.hpp"       /* [pwlc727] concrete Granite::ThreadGroup* is a
                                   * Context::SystemHandles field type (context.hpp:320);
                                   * the GRANITE_THREAD_GROUP() downcast needs it complete.
                                   * Bare name = upstream's own spelling (application.cpp:26),
                                   * exported PUBLIC by granite-threading. */
#include "thread_id.hpp"
#include "context.hpp"
#include "device.hpp"
#include "wsi.hpp"

#include "rdp_device.hpp"

extern "C" {
#include "l2_substrate/vi.h"      /* register-map citations for this seam only */
#include "dev_window/ijim_devwin.h" /* [cs37] live VI-write witness            */
}

#include <dlfcn.h>

using namespace Vulkan;

extern "C" int stbi_write_png(char const *filename, int w, int h, int comp,
                              const void *data, int stride_in_bytes);

/* ------------------------------------------------------------------ loader */
static PFN_vkGetInstanceProcAddr g_gipa = nullptr;

/* ---------------------------------------------------------------------------
 * [winRealArmWRA596 HUNK D] PAIRED ALIGNED ALLOCATOR for the renderer-view
 * mirror buffers (st.rd_view / st.rd_snap).
 *
 * WHY A HELPER PAIR RATHER THAN A RAW CALL: the mirror must be 64 KiB-aligned
 * because it is handed to Vulkan's VK_EXT_external_memory_host import path
 * (arm_common's alignment law on g_src_mem->phys is the same one), and the
 * release side MUST be the allocator's own partner. mingw-w64 declares NO
 * posix_memalign at all (measured by WGB583 with a two-line probe on this
 * exact toolchain, docs/winGpuBackendWGB583_impl_2026-11-29.md §L3), and no
 * Windows allocator hands back a pointer that plain free() accepts:
 * _aligned_malloc pairs ONLY with _aligned_free, VirtualAlloc memory pairs
 * ONLY with VirtualFree. So the pairing law can only be honoured by making
 * BOTH halves of the pair visible together, here, in this file.
 *
 * LINUX INERTNESS — MEASURED, NOT ASSUMED (control builds, same path, REAL
 * config): this helper pair is NOT machine-code-inert on Linux. The POSIX
 * branch performs the identical posix_memalign / std::free calls with the
 * identical 65536u constant, so the SEMANTICS are unchanged, but routing the
 * four call sites through a helper rather than calling posix_memalign inline
 * does move codegen: arm_common's frame shrinks 0x4a8 -> 0x498 and its .cold
 * landing pad loses two operator-delete/unwind blocks. Measured by building
 * base vs (HEAD minus WR-F1) at one path: .text SIZE delta 0, and only
 * arm_common(+.cold) and scanout_common differ semantically; every other
 * function is byte-identical. Hunks A/B/C and WR-B contribute ZERO Linux
 * code (pure #ifdef _WIN32), which that same control build confirms.
 * Era #17 is unaffected regardless: the pinned canonical .text is the
 * RDP-OFF build, which this lane reproduces byte-exactly (151b5478...).
 *
 * DRIVER-SIDE ALIGNMENT FACT (docs/winWsiProbeWWSP587 §3, measured on the
 * RTX 5090 Windows driver): minImportedHostPointerAlignment = 4096, so the
 * 64 KiB law we already keep over-satisfies the import requirement by 16x.
 * ------------------------------------------------------------------ */
#ifdef _WIN32
static int rd_alloc_aligned(void **pp, size_t bytes)
{
	/* mingw declares no posix_memalign; _aligned_malloc is the paired twin of
	 * _aligned_free (both from the UCRT, declared via stdlib.h/malloc.h). */
	void *q = _aligned_malloc(bytes, 65536u);
	if (!q)
		return ENOMEM;
	*pp = q;
	return 0;
}
static void rd_free_aligned(void *p) { _aligned_free(p); }
#else
static int rd_alloc_aligned(void **pp, size_t bytes)
{ return posix_memalign(pp, 65536u, bytes); }
static void rd_free_aligned(void *p) { std::free(p); }
#endif

/* ------------------------------------------------- upstream blit SPIR-V blobs */
#include "upstream_blit_shaders.inc"
/* [fieldPresentBobFPB786] parity-aware serrate BOB presentation law (pure) +
 * lane-authored bob-blit fragment variants (generated; see gen script header). */
#include "fpb786_bob_law.h"
#include "fpb786_bob_shaders.inc"
/* [weaveDeinterlaceDefaultWDI791] WEAVE presentation policy (pure law header:
 * mode selector + pairing gate + aligned row map) + lane-authored SPIR-V
 * variants for the two WSI blit sites. Default policy; FPB bob remains as the
 * unpaired fallback and the IJIM_DEINT_MODE=bob posture. */
#include "wdi791_weave_law.h"
#include "wdi791_weave_shaders.inc"
/* [statusBarPresentSBP806] PURE law + lane-authored bitmap font for the thin
 * host-side STATUS STRIP presented beneath the rendered game window chrome
 * (owner comfort feature 2026-12-03). Vulkan-free/X11-free: gate truth table,
 * rolling rate rings, honest-units formatter, CPU band rasterizer. Guest side:
 * ZERO — every value printed here is read from existing host counters. */
#include "sbp806_strip_law.h"
/* [ownerMenuUiOUM829] PURE owner Game-menu law headers (host-only chrome):
 * gamedata law (title string, speed table, bindings.cfg/storage.cfg, fs state
 * machine) + menu UI law (hit-test + rasterizer reusing the SBP806 font).
 * The menu overlay is drawn in-canvas exactly like the status strip: reserved
 * top band + opaque dropdown, capture-inert under the same gate family. */
#include "ijim_gamedata_law.h"
#include "ijim_menu_ui_law.h"
/* [ownerUiRegressionFixOUR832] PURE disjoint-band window layout law: the
 * window is [menu bar][dropdown band][game viewport][stats band], each band
 * owning its own pixels; the game image is NEVER covered by UI pixels and is
 * uniform-scale (letterbox) fitted inside its inset viewport so it is never
 * squashed. Both WSI present finalizers and both input pumps derive every
 * rect from this header (single source of truth for draw vs hit-test). */
#include "ijim_window_layout_law.h"
/* [nativeX11MenusNXM834] PURE child-window layout law (OWNER DESIGN OVERRIDE
 * 2026-12-04, verbatim: "We did the menus wrong, we didn't use x windows to
 * build the menus, they are still rendered as part of the view port."): the
 * menu bar and the stats bar are REAL X11 CHILD WINDOWS of the top-level
 * frame (own XIDs, own event streams, own core-X11 drawing), and the Vulkan
 * swapchain surface lives on the GAME child window. The three child rects
 * derive from the SAME disjoint-band law above, so window geometry and
 * hit-test geometry can never disagree. */
#include "ijim_xwin_child_layout_law.h"

/* ---------------------------------------------------------------------------
 * [playPerfPERF570-P0] BACKEND STAGE ATTRIBUTION (_DBG diagnostic class).
 * Sentinel IJIM_PLAY570_STAGE=1 read once per arm_common; default OFF => every
 * site below collapses to one bool branch (zero syscalls, zero emissions).
 * Lexical law note: this file lives INSIDE the G-CLOCK-PURE scan root, whose
 * needles are gettimeofday/clock_gettime/CLOCK_REALTIME/CLOCK_MONOTONIC — we
 * therefore time with std::chrono::steady_clock only. Observation-only: these
 * totals feed nothing but ijim_rdp_be_perf570_dump()'s stderr ladder; no guest
 * value derives from them. Buckets nest: view_in ⊃ {quiesce_flush, wait, map,
 * writeback}; dpc_range_total ⊃ its own view_in; scanout_common ⊃ {scan_sync,
 * quiesce parts via rd_view_out, install+emissions+census as residual}. */
static bool g_p570_on = false;
struct P570Acc { const char *name; uint64_t ns; unsigned long calls; };
static P570Acc p570_viewin   = { "BE rd_view_in_total",       0, 0 };
static P570Acc p570_bswap    = { "BE rd_view_in_mirror_copy", 0, 0 };
static P570Acc p570_qflush   = { "BE quiesce processor_flush",0, 0 };
static P570Acc p570_qwait    = { "BE quiesce wait_timeline",  0, 0 };
static P570Acc p570_qmap     = { "BE quiesce begin_read_map", 0, 0 };
static P570Acc p570_writebk  = { "BE rd_writeback_word_scan", 0, 0 };
static P570Acc p570_dpc      = { "BE dpc_range_total",        0, 0 };
static P570Acc p570_scanall  = { "BE scanout_common_total",   0, 0 };
static P570Acc p570_scansync = { "BE processor_scanout_sync", 0, 0 };
static P570Acc p570_wsi_beg  = { "BE wsi_begin_frame",        0, 0 };
static P570Acc p570_wsi_scan = { "BE wsi_processor_scanout",  0, 0 };
static P570Acc p570_wsi_end  = { "BE wsi_submit_end_frame",   0, 0 };
static inline uint64_t p570_now()
{
	return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
	    std::chrono::steady_clock::now().time_since_epoch()).count());
}

/* ---------------------------------------------------------------------------
 * [playPerfPERF570-P2 MIRROR-MEMO] rd_view_in() re-copies/swizzles ALL 8 MiB
 * of guest RDRAM on EVERY adapter entry that may submit (one per DPC bracket:
 * measured L5 ladder 156,020 entries x 901 us = 140.6 s = 56% of full-ride
 * wall on lavapipe). The copy is idempotent: if NO store touched RDRAM since
 * the last sync, copying again cannot change ANY byte.
 * CURE (Rung-2 pure plumbing, zero new engine instrumentation): subscribe to
 * the EXISTING chokepoint write observer (mem.h contract: every successful
 * write at ALL widths, synchronously inside ijim_mem_write*_impl) chained
 * ahead of any prior owner, and skip the re-copy while (a) we still OWN the
 * observer slot (verified against the extern storage each time — a later
 * setter disables memoization permanently, never silently goes stale) and
 * (b) the observed store epoch has not advanced since our last full copy.
 * Device->guest propagation paths (rd_writeback) update view/snap/guest in
 * lockstep and are unaffected; gpu_pending still forces quiesce FIRST exactly
 * as before. Output state after a skipped re-entry is byte-identical to the
 * output of the full loop it replaces (same invariant rd_view[i]==rd_snap[i]
 * ==bswap(guest[i]) established by the preceding full copy + no stores since). */
static volatile uint64_t g_store_epoch = 0ull;      /* bumped per observed store */
/* [saveLoadCorruptFix] Live-load generation: bumped by
 * ijim_rdp_be_invalidate_rdram_mirror (main thread, after the render worker
 * is idle). render_worker_loop stamps its weave holds with the generation
 * sampled at job dequeue and drops the holds when the generation changed,
 * so no post-load field can weave against a pre-load-scene.texture. */
static std::atomic<uint64_t> g_load_gen{0};
static uint64_t          g_mirror_epoch = 0ull;     /* epoch at last full copy   */
static uint64_t          g_mirror_timeline = 0ull;  /* renderer batch counter    */
                                          /* (signal_timeline) at last full copy */
static uint64_t          g_mirror_prop_synced = 0ull; /* rd_propagated_words     */
                                          /* (device->guest landed total) at
                                          * the last full copy: any growth means
                                          * device wrote into the coherent view */
static bool              g_mirror_synced_once = false;
static bool              g_mirror_memo_alive = false;  /* we own the slot       */
static unsigned long     g_mirror_skips = 0ull;        /* diagnostic tally      */
static ijim_mem_write_obs_fn g_mirror_prev_observer = nullptr;
extern "C" ijim_mem_write_obs_fn ijim_mem_write_observer; /* mem.c storage      */

static void mirror_store_watch(uint32_t vaddr_view, unsigned width_bits,
                               uint32_t old_v, uint32_t new_v)
{
	g_store_epoch++;
	if (g_mirror_prev_observer)
		g_mirror_prev_observer(vaddr_view, width_bits, old_v, new_v);
}
struct P570Scope
{
	P570Acc &a; uint64_t t0;
	explicit P570Scope(P570Acc &x) : a(x), t0(g_p570_on ? p570_now() : 0u) {}
	~P570Scope() { if (g_p570_on) { a.ns += p570_now() - t0; a.calls++; } }
};
extern "C" void ijim_rdp_be_perf570_dump(void)
{
	if (!g_p570_on) return;
	P570Acc *all[] = { &p570_viewin, &p570_bswap, &p570_qflush, &p570_qwait,
	                   &p570_qmap, &p570_writebk, &p570_dpc, &p570_scanall,
	                   &p570_scansync, &p570_wsi_beg, &p570_wsi_scan, &p570_wsi_end };
	for (P570Acc *a : all)
		fprintf(stderr, "[perf570] STAGE name=%s calls=%lu total_s=%.3f "
		        "avg_us=%.1f\n", a->name, a->calls, a->ns / 1e9,
		        a->calls ? a->ns / 1e3 / (double)a->calls : 0.0);
	fprintf(stderr, "[perf570] MIRROR memo_skips=%lu store_epoch=%llu "
	        "mirror_epoch=%llu synced_timeline=%llu memo_alive=%d slot_owner=%s\n",
	        g_mirror_skips, (unsigned long long)g_store_epoch,
	        (unsigned long long)g_mirror_epoch,
	        (unsigned long long)g_mirror_timeline,
	        g_mirror_memo_alive ? 1 : 0,
	        (ijim_mem_write_observer == (ijim_mem_write_obs_fn)mirror_store_watch)
	            ? "MIRROR_TRACKER" : (ijim_mem_write_observer ? "OTHER" : "NONE"));
	fflush(stderr);
}

/* ===========================================================================
 * [dirtyRegionDR572 BEGIN] PRECISE DIRTY-REGION IMPORT at the rdp_be<->prdp
 * adapter boundary. Replaces the per-bracket FULL-FRAMEBUFFER resync (the
 * p570_bswap stage measured at 56-76% of ride wall by playPerfPERF570 §P0)
 * with content-equivalent incremental re-import. NO pixel semantics change is
 * attempted; the ship criterion is byte-equality of the view buffer's final
 * content at EVERY adapter entry against what the legacy full copy produces.
 *
 * WHY PERF570'S MEMO DIVERGED AND WHY THIS IS DIFFERENT (mechanism found by
 * this lane reading the PINNED tree; [stp664 2026-12-01]: the inline posture
 * described below was then-FORCED by @arm's now-RETIRED
 * PARALLEL_RDP_SINGLE_THREADED_COMMAND pin; commands now flow through the
 * library CommandRing+WorkerThread where op_sync_full submits run on the
 * worker thread INSTEAD — still real rasterization submits landing device
 * words into the imported host buffer between adapter entries without moving
 * any memo guard, so every statement below holds under BOTH postures):
 * single_threaded_processing made enqueue_command_inner call
 * enqueue_command_direct INLINE (rdp_device.cpp:868-874), so an RDP SyncFull
 * word INSIDE a display-list bracket executes renderer.flush_and_signal()
 * (op_sync_full, rdp_device.cpp:263-266) -- a REAL rasterization submit whose
 * FB/depth words land in the imported host buffer BETWEEN our adapter entries.
 * Such internal submits do NOT advance CommandProcessor::signal_timeline()
 * (only the public signal_timeline() method bumps timeline_value), never set
 * rd_gpu_pending (explicit-flush sites only), and pre-date any writeback, so
 * ALL THREE PERF570 memo guards (store epoch / timeline / propagated_words)
 * sit frozen across them. Legacy's unconditional stomp erases those device
 * outputs before the next batch reads them -- THAT discard is the load-bearing
 * serialization semantics. A skip-guard above the boundary cannot see it; a
 * REPAIR below the boundary can: at every entry we restore the invariant
 *     view[i] == snap[i] == bswap(guest[i])   for all i < rd_words
 * from two precisely-known halves:
 *   (G) guest-side deltas: every successful store passes through THE choke-
 *       point observer (mem.h contract; statically verified this lane: PI DMA
 *       pi.c:203/206, SI si.c:249/592, exec-core EC_W* ijim_exec_mem.c:1479-
 *       1481, direct SD paths -- ALL resolve to mem_fast.h *_impl bodies, the
 *       sole writers of m->phys outside init memset); marked into 256 B
 *       granules via stamp+generation bitmap with a dedup dirty LIST, then
 *       span-copied (bytes proportional to actual stores).
 *   (D) device-side deltas: invisible to CPU-side counters, but exactly the
 *       words where view[i] != snap[i] while snap[i] is still the expected
 *       guest value. Whenever ANY potentially-writing command was enqueued
 *       since the last sync (draws/fills/texrects/syncs seen by OUR walkers'
 *       enqueue funnel -- superset conservative), a compare-only repair pass
 *       restores view:=snap over UNMARKED words (reads 2x8 MiB, stores ~zero)
 *       instead of legacy's rewrite-all (touches ~24 MiB + RFO traffic).
 *       When no writing op ran (static/cutscene brackets), the pass skips
 *       entirely. Belt: IJIM_DR572_VERIFY=1 re-checks whole-window equality
 *       after every precise sync and takes an honest repair + tallies +
 *       disables precision loudly on repeat violations.
 * Soundness gates honored: quiesce protocol byte-identical (pending trigger
 * untouched); rd_writeback EXPORT direction UNTOUCHED (no new arena writes --
 * poisonWriterWTR568 hazard law); HOST_IMPORT_COHERENT confirmed at first
 * quiesce or precise never arms (COPY_FALLBACK keeps legacy semantics); write
 * observer slot ownership re-checked every entry (a later setter disables
 * precision permanently, loudly, mirroring perf570's discipline); first sync
 * per arm always takes the full copy. MEMO posture (IJIM_PERF570_MEMO=1)
 * BYPASSES this machinery entirely so PERF570's documented experimental knob
 * behaves bit-identically. Observation sentinels (_DBG class): SURVEY runs the
 * legacy copies while classifying who dirtied what (the DR-A receipt engine);
 * VERIFY cross-audits production precision. Zero cost when off: one bool each.
 * ======================================================================== */
#define DR_GRAN_SHIFT IJIM_RDP_BE_DR572_GRAN_SHIFT /* 64 words = 256 B granule */
#define DR_GRAN_WORDS (1u << DR_GRAN_SHIFT)
static uint32_t g_dr_scan_cap = 60000;         /* survey classification budget */
static bool g_dr_survey = false, g_dr_verify = false, g_dr_ever_armed = false;

/* Per-arm state (dies with the arm like the feedI mirror buffers). */
static uint32_t *g_dr_stamp = nullptr;         /* n_gran generation stamps     */
static unsigned   g_dr_ngran = 0;
static uint32_t   g_dr_gen = 1;                /* current mark generation      */
static std::vector<uint32_t> g_dr_list;        /* granules marked in gen       */
static bool g_dr_slot_alive = false;           /* we still own the observer    */
static bool g_dr_coherent_confirmed = false;   /* first quiesce proved map==view */
static volatile bool g_dr_dev_active = false;  /* potential writer enqueued    */
static bool g_dr_first_sync_done = false;      /* force full copy once per arm */
static ijim_mem_write_obs_fn g_dr_prev_observer = nullptr;

/* Process-lifetime tallies (survive reset for shutdown receipts). */
static unsigned long long dr_entries = 0, dr_fastpath = 0, dr_scanrepair = 0;
static unsigned long long dr_words_span_copied = 0, dr_words_repaired = 0;
static unsigned long long dr_fullcopy_taken = 0;          /* incl forced/verify */
static unsigned long long dr_disable_loud = 0;            /* VERIFY trips       */
static unsigned long long dr_retakes = 0;                 /* cooperative wraps  */
static unsigned long long dr_violations_total = 0;        /* VERIFY misses      */
static unsigned long long dr_max_dirty_grans = 0, dr_max_dirty_words = 0;
static unsigned long long dr_sum_dirty_grans = 0;
/* Survey classification (legacy-posture observation): */
static unsigned long long dr_svy_scanned = 0, dr_svy_diff_words = 0;
static unsigned long long dr_svy_marked_diff = 0, dr_svy_unmarked_diff = 0;
static unsigned long long dr_svy_redflag_entries = 0;     /* diff ∧ ¬mark ∧ ¬dev */
static unsigned long long dr_svy_hist_grans[24];          /* log2 bucketed      */
static unsigned long long dr_svy_hist_unmarked[24];
struct DrSample { unsigned long long ordinal; uint32_t word_addr; int dev_act; };
static DrSample dr_samples[24];
static unsigned   dr_nsamp = 0;

/* [dirtyRegionDR572 FBSPAN] Sentinel-gated WRITE-BACK DESTINATION-SPAN census
 * (_DBG class, IJIM_DR572_FBSPAN=1, default OFF => one bool branch per landed
 * word). FACT-ONLY INSTRUMENT BY DESIGN: it reports what a quiesce+writeback
 * pass ACTUALLY touched and how that compares against the framebuffer anchors
 * our own enqueue funnel last saw latched -- NO clamping, NO truncation, NO
 * refusal. Masking bogus anchor programming would hide the real defect
 * (cs37[R9] doctrine: the address-mask seam is RECORDED, not papered over;
 * poisonWriterWTR568 §6 attributes the root cause upstream in display-list
 * word attribution, so this tap exists to feed THAT question, not answer it).
 * The mini-anchor shadow here mirrors only SetColorImage(0x3f)/SetMaskImage
 * (0x3e) masked addresses from OUR walkers' enqueue funnel (same law WTR568's
 * pw_shadow_update reads); it works standalone (no PW568 sentinel required),
 * and cross-reads their richer register shadow when both sentinels are on. */
#define DR_FBSPAN_NEAR_WORDS (2u * 1024u * 1024u / 4u) /* >= any plausible N64
                                                        * FB+z extent at the
                                                        * largest modes: a
                                                        * proximity heuristic
                                                        * for ATTENTION ONLY    */
static bool g_dr_fbspan = false;
/* [bdr773FBWIRE] ARMING GAP CLOSED (_DBG class): dirtyRegionDR572's FBSPAN
 * landing-span census documented IJIM_DR572_FBSPAN=1 since its inception but
 * g_dr_fbspan had NO write site in EITHER generation (git grep receipt BDR773
 * 2026-12-02: declared + read, never assigned => silent no-op knob, exactly
 * the escape-hatch failure class the orchestrator banked same-day). Memoized
 * presence-test init shared by BOTH propagation entries: legacy rd_writeback
 * span rows AND the fastDefaultGuardbind production apply loop (GBHIT window
 * census over this lane's three forensic spans). Observation-only.          */
static void fbspan_arm_init(void)
{
	static int done = -1;
	if (done < 0)
	{
		done = 1;
		g_dr_fbspan = getenv("IJIM_DR572_FBSPAN") != nullptr;
		if (g_dr_fbspan)
			fprintf(stderr, "[dr572] FBSPAN armed (BDR773 wiring fix):"
			        " landed-span fact rows + guardbind-apply window"
			        " census (POOL/SLAB/PHDL) on\n");
	}
}
static uint64_t dr_wbsp_lo, dr_wbsp_hi, dr_wbsp_cnt;      /* per-call window   */
static unsigned long long dr_wbsp_events = 0, dr_wbsp_words_total = 0;
static unsigned long long dr_wbsp_notnear = 0, dr_wbsp_noanchor = 0;
static unsigned long long dr_wbsp_minlo = ~0ull, dr_wbsp_maxhi = 0;
/* Mini render-target shadow (word indices into the mirror == PA>>2): */
static struct { bool valid; uint32_t addr_masked; uint32_t w0; } dr_anchor[2];
/* 0=color(0x3f) 1=depth/mask(0x3e) */

static inline void dr_mark_word(unsigned widx)
{
	unsigned g = widx >> DR_GRAN_SHIFT;
	if (g >= g_dr_ngran) return;               /* defensive clamp              */
	if (g_dr_stamp[g] != g_dr_gen)
	{
		g_dr_stamp[g] = g_dr_gen;
		g_dr_list.push_back(g);
	}
}

/* Chokepoint write observer: mark every granule the store's physical span
 * touches, then chain any prior owner. Pure marking -- mutates no guest byte
 * and no engine counter. */
static void dr572_store_watch(uint32_t vaddr_view, unsigned width_bits,
                              uint32_t old_v, uint32_t new_v)
{
	uint32_t p;
	if (g_dr_stamp && ijim_mem_translate(vaddr_view, &p) == 0)
	{
		const uint32_t bytes = (width_bits >> 3u) ? (width_bits >> 3u) : 1u;
		for (unsigned w = (p >> 2u); w <= ((p + bytes - 1u) >> 2u); w++)
			dr_mark_word(w);
	}
	if (g_dr_prev_observer)
		g_dr_prev_observer(vaddr_view, width_bits, old_v, new_v);
}

/* Conservative device-writer class from the walker enqueue funnel: draws,
 * fills, textrects (write FB), plus the four sync ops which can flush_and_
 * signal a queued batch MID-WALK (op_sync_full precedent). Setters, tile/TLUT
 * loaders (target hidden/TMEM buffers, not the imported RDRAM view), Nop and
 * image-pointer registers are NOT writers. Superset policy: over-marking costs
 * one compare pass; under-marking is a soundness bug (SURVEY hunts it). */
static inline bool dr_op_may_write_fb(unsigned op6)
{
	return ijim_rdp_be_dr572_op_may_write_fb(op6) != 0;   /* header law table  */
}
static void dr572_note_enq(unsigned op6, const uint32_t *words, unsigned nw)
{
	if (dr_op_may_write_fb(op6))
		g_dr_dev_active = true;
	/* [FBSPAN] mini-anchor shadow: verbatim masked addresses of the last
	 * latched render targets seen in OUR stream (facts for the span report;
	 * zero behavior effect). */
	int slot = (op6 == 0x3Fu) ? 0 : (op6 == 0x3Eu ? 1 : -1);
	if (slot >= 0 && nw >= 2u)
	{
		dr_anchor[slot].valid        = true;
		dr_anchor[slot].addr_masked  = words[1] & 0xFFFFFFu;
		dr_anchor[slot].w0           = words[0];
	}
}

static inline void dr_clear_marks(void)
{
	g_dr_list.clear();
	g_dr_gen++;
	if (g_dr_gen == 0u)                         /* generation wrapped           */
	{
		if (g_dr_stamp) std::memset(g_dr_stamp, 0, g_dr_ngran * sizeof(uint32_t));
		g_dr_gen = 1u;
	}
}

extern "C" void ijim_rdp_be_dr572_dump(void)
{
	if (!g_dr_ever_armed) return;               /* backend never armed with BE  */
	static bool dr_emitted = false;             /* one SUMMARY per process      */
	if (dr_emitted) return;
	dr_emitted = true;
	fprintf(stderr, "[dr572] SUMMARY entries=%llu fastpath=%llu scanrepair=%llu "
	        "fullcopy=%llu words_span_copied=%llu words_device_repaired=%llu "
	        "max_dirty_grans=%llu sum_dirty_grans=%llu disable_loud=%llu "
	        "retakes=%llu violations=%llu slot_owner=%s coherent=%d dev_active=%d\n",
	        dr_entries, dr_fastpath, dr_scanrepair, dr_fullcopy_taken,
	        dr_words_span_copied, dr_words_repaired, dr_max_dirty_grans,
	        dr_sum_dirty_grans, dr_disable_loud, dr_retakes, dr_violations_total,
	        (ijim_mem_write_observer == (ijim_mem_write_obs_fn)dr572_store_watch)
	            ? "DR572_TRACKER" : (ijim_mem_write_observer ? "OTHER" : "NONE"),
	        g_dr_coherent_confirmed ? 1 : 0, g_dr_dev_active ? 1 : 0);
	if (g_dr_fbspan)
		fprintf(stderr, "[dr572] FBSPANSUMMARY events=%llu words_total=%llu "
		        "notnear=%llu noanchor=%llu overall_pa_lo=0x%07X "
		        "overall_pa_hi=0x%07X (report-only: NO span was clamped, "
		        "truncated or refused)\n",
		        dr_wbsp_events, dr_wbsp_words_total, dr_wbsp_notnear,
		        dr_wbsp_noanchor,
		        (unsigned)((dr_wbsp_minlo == ~0ull ? 0ull : dr_wbsp_minlo) * 4ull),
		        (unsigned)(dr_wbsp_maxhi * 4ull));
	if (g_dr_survey)
	{
		fprintf(stderr, "[dr572] SURVEY scanned=%llu diff_words=%llu marked_diff=%llu "
		        "unmarked_diff=%llu redflag_entries(diff&&!mark&&!dev)=%llu "
		        "cap=%u\n",
		        dr_svy_scanned, dr_svy_diff_words, dr_svy_marked_diff,
		        dr_svy_unmarked_diff, dr_svy_redflag_entries, g_dr_scan_cap);

		for (unsigned b = 0; b < 24u; b++)
			if (dr_svy_hist_grans[b])
				fprintf(stderr, "[dr572] HIST granules bucket<%llu: n=%llu\n",
				        (b == 0) ? 0ull : (1ull << (b - 1)), dr_svy_hist_grans[b]);
		for (unsigned b = 0; b < 24u; b++)
			if (dr_svy_hist_unmarked[b])
				fprintf(stderr, "[dr572] HIST unmarked_words bucket<%llu: n=%llu\n",
				        (b == 0) ? 0ull : (1ull << (b - 1)), dr_svy_hist_unmarked[b]);
		for (unsigned s = 0; s < dr_nsamp; s++)
			fprintf(stderr, "[dr572] SAMPLE entry=%llu word_addr=0x%06X dev_active=%d\n",
			        dr_samples[s].ordinal, dr_samples[s].word_addr,
			        dr_samples[s].dev_act);
	}
	fflush(stderr);
}

/* Receipt pair emitted exactly once per process (shutdown seam OR atexit,
 * whichever fires first). Self-guarding members keep sentinel-off boots quiet. */
static void dr572_emit_receipts_once(void)
{
	static bool receipts_done = false;
	if (receipts_done) return;
	receipts_done = true;
	ijim_rdp_be_perf570_dump();
	ijim_rdp_be_dr572_dump();
}
/* [dirtyRegionDR572 END] */

/* --------------------------------------------------------- WSI platforms    */
namespace {

/* Local ABI mirror of VkXlibSurfaceCreateInfoKHR (Vulkan spec struct 1000004000):
 * we deliberately do NOT include <vulkan/vulkan_xlib.h> because it hard-includes
 * <X11/Xlib.h>, which is not installed here. Layout is fixed public API. */
constexpr VkStructureType IK_STR_XLIB_SURFACE_CREATE_INFO =
		static_cast<VkStructureType>(1000004000);
struct IjimVkXlibSurfaceCreateInfo
{
	VkStructureType sType;
	const void *pNext;
	VkFlags flags;
	void *display;            /* Display*                                        */
	unsigned long window;     /* Window                                          */
};
typedef VkResult (*PFN_vkCreateXlibSurfShim)(VkInstance,
                                             const IjimVkXlibSurfaceCreateInfo *,
                                             const VkAllocationCallbacks *,
                                             VkSurfaceKHR *);

/* [viTitleBarVTB783] Game-name segment of the OWNER-SPEC window title
 * (orchestrator amendment 2026-12-03): "<name> | <NN.N> VI/s | f<frame>", pipes
 * literal U+007C, no "Native Vulkan" tail. UTF-8 matters for the name bytes, so
 * _NET_WM_NAME(UTF8_STRING) is set alongside legacy WM_NAME on every push. The
 * Win32 CreateWindowExA startup literal below keeps its historical text verbatim
 * (untested-platform byte-stability); live pushes overwrite it with the owner
 * format via the platform hook, so both platforms converge on this one string. */
static const char ijim_base_window_title[] = IJIM_WINDOW_TITLE_EXACT;

/* ==== [turboHotkeyTHK789] CANONICAL RUNTIME TURBO STATE =====================
 * Owner feature 2026-12-03 ("add a hotkey to enable those flags real time"):
 * ONE process-global flag carries the runtime NOPACE/NOVSYNC-equivalent so an
 * F8 press-edge in ANY window input pump retargets BOTH the front-end field
 * pacer (front_end/play566_interact.c pace_after_field) AND this TU's WSI
 * present coalescer (+ live swapchain present mode) without a relaunch.
 * Pattern mandated by brief: every consumer keeps reading its own env snapshot
 * and ORs this flag in — effective = env_initial || g_turbo_runtime — so every
 * census/battery leg that exports IJIM_PLAY566_NOPACE/IJIM_PLAY570_NOVSYNC
 * behaves bit-identically whether or not turbo code exists. relaxed atomics:
 * writers are the single engine/pump thread; readers tolerate one-frame lag.
 * Headless unreachability: flip() has NO arm path from clocks, timers, guests,
 * or stdout-fed scripts — only poll_pad/drain_events sites that require a live
 * display connection (Xlib keymap) or SDL event queue; automated legs run with
 * DISPLAY unset behind dummy drivers where neither exists. */
static std::atomic<int> g_turbo_runtime{0};   /* 0/1; see header law block     */

/* Env snapshots cached once per process, mirroring each original read site's
 * predicate EXACTLY: coalescer @should_coalesce_interactive_present used
 * getenv(...)?1:0 ; WSI arm sites used (nv && nv[0] && nv[0]!='0'). */
static int thk789_env_nopace_initial(void)    /* IJIM_PLAY566_NOPACE at start  */
{
	static const int v = getenv("IJIM_PLAY566_NOPACE") ? 1 : 0;
	return v;
}
static bool thk789_env_novsync_initial(void)  /* IJIM_PLAY570_NOVSYNC at start */
{
	static const bool v = [] {
		const char *nv = getenv("IJIM_PLAY570_NOVSYNC");
		return nv && nv[0] != '\0' && nv[0] != '0';
	}();
	return v;
}

/* Pure seam for the ctest leaf (turbo_hotkey_thk789): the coalescer's minimum
 * inter-present interval as a function of (env NOPACE, runtime turbo). Kept as
 * the SINGLE source of truth the lambda itself calls — table law: any-nonzero
 * => 33 ms (the historical NOPACE=1 posture), both-zero => 16 ms (60 Hz cap). */
extern "C" uint64_t thk789_coalesce_min_interval_ns(int env_nopace, int turbo);
extern "C" uint64_t thk789_coalesce_min_interval_ns(int env_nopace, int turbo)
{
	return (env_nopace || turbo) ? 33000000ull : 16000000ull;
}

/* Pure seam: should the swapchain present UNLOCKED (vsync-off equivalent)?
 * Same OR-law; drives BOTH nothing at arm time (arm keeps its verbatim env
 * reads so boot-time behavior is byte-identical) and the LIVE rebind below. */
extern "C" int thk789_want_unlocked_present(int env_novsync, int turbo);
extern "C" int thk789_want_unlocked_present(int env_novsync, int turbo)
{
	return (env_novsync || turbo) ? 1 : 0;
}

/* ==== [ownerMenuUiOUM829] OWNER GAME-MENU HOST STATE ======================
 * The single live instance of the in-canvas Game menu. Host-only chrome: no
 * guest cell observes any value here; the overlay is composed on the render
 * worker under g_menu_mtx and mutated by the input pump on the engine
 * thread (recursive mutex: the pump holds x_mtx while converting keysyms
 * and menu_apply re-enters x_mtx for the fullscreen property write).
 * ACTIVE iff the interactive ship posture is requested AND the dense capture
 * camera is NOT armed — the same gate FAMILY as [statusBarPresentSBP806]
 * (deliberately independent of the IJIM_STATUSBAR opt-out: the owner asked
 * for the menu, not the stats row). Pinned/headless legs never export
 * IJIM_PLAY566_INTERACTIVE => menu inert by construction, zero bytes. */
static ijim_menu_ui  g_menu_ui;
static ijim_bindings g_menu_bind;
static ijim_storage  g_menu_store;
static ijim_fs_state g_menu_fs;
static int g_menu_speed = IJIM_SPEED_1X;   /* enum ijim_speed               */
static int g_menu_active = -1;             /* decided once at arm_wsi       */
static bool g_menu_cfg_loaded = false;
static std::recursive_mutex g_menu_mtx;
static bool g_menu_dirty = true;           /* overlay raster needs compose   */
static std::vector<uint8_t> g_menu_raster; /* composed RGBA overlay bytes    */
static unsigned g_menu_overlay_w = 0, g_menu_overlay_h = 0;
static Vulkan::ImageHandle g_menu_overlay_img;
static char g_menu_eep_path[600];

/* ==== [nativeX11MenusNXM834] NATIVE X11 CHROME-WINDOW POSTURE globals ======
 * OWNER DESIGN OVERRIDE 2026-12-04: the menu bar + stats bar are REAL X11
 * windows (XlibPlatform children of the top-level frame), NOT bands composited
 * into the game swapchain. When the chrome gates are ACTIVE, XlibPlatform
 * creates the three-child tree [menu|game|stats] and moves the Vulkan surface
 * onto the GAME child; these atomics carry the top-level frame extent + the
 * posture flag to the render-worker-side witness compositor (which then
 * composes the FULL top-level frame instead of the swapchain-only frame).
 * Written once at arm (open) and on every top-level ConfigureNotify (pump
 * thread); read by the render worker. Observation-only: no guest value. */
static std::atomic<unsigned> g_nxm834_top_w{0}, g_nxm834_top_h{0};
static std::atomic<int> g_nxm834_native{0};   /* 1 => three-child tree live   */
/* [nativeX11MenusHalogenNXM836] Sticky BUILT-ONCE flag. g_nxm834_native is
 * reset to 0 by the destructor, so after a teardown it is indistinguishable
 * from "chrome was never wanted". This flag NEVER clears: 0 means the process
 * genuinely never built a native chrome tree; once set it stays, so
 * ijim_rdp_be_chrome_native_state() can report -1 = BUILT AND DESTROYED —
 * the exact NXM834 failure signature the owner must see instead of a log
 * implying windows that no longer exist. */
static std::atomic<int> g_nxm836_built_once{0};

static void menu_load_cfg_locked(void)
{
	if (g_menu_cfg_loaded)
		return;
	g_menu_cfg_loaded = true;
	/* The static global is zero-initialized; the UI law's sentinel for
	 * "no capture armed" / "no hover" is -1, so initialize explicitly
	 * (a zero capture_act would otherwise boot with row-A capture armed). */
	ijim_menu_ui_init(&g_menu_ui);
	char dir[600];
	ijim_cfg_dir(dir, sizeof dir);
	ijim_cfg_ensure_dir(dir);
	char p[720];
	snprintf(p, sizeof p, "%s/bindings.cfg", dir);
	const int brc = ijim_bindings_load(p, &g_menu_bind);
	snprintf(p, sizeof p, "%s/storage.cfg", dir);
	const int src = ijim_storage_load(p, &g_menu_store);
	ijim_storage_eep_path(&g_menu_store, g_menu_eep_path, sizeof g_menu_eep_path);
	fprintf(stderr, "[oum829-menu] cfg dir=%s bindings_rc=%d storage_rc=%d "
	        "eep=%s class=host-chrome NOT_GAME_CONTENT\n",
	        dir, brc, src, g_menu_eep_path);
	/* [oum829 _DBG] D-class force-open for the screenshot leg: opens a named
	 * menu screen at boot so the open-dropdown render is capturable without a
	 * mouse. Never set on owner/ship legs. */
	if (const char *fo = getenv("IJIM_DBG_OUM829_OPEN"); fo && fo[0])
	{
		if (strcmp(fo, "main") == 0) g_menu_ui.screen = IJIM_UI_MAIN;
		else if (strcmp(fo, "gamepad") == 0) g_menu_ui.screen = IJIM_UI_GAMEPAD;
		else if (strcmp(fo, "storage") == 0)
		{
			g_menu_ui.screen = IJIM_UI_STORAGE;
			g_menu_ui.path_edit = 1;
			snprintf(g_menu_ui.path_buf, sizeof g_menu_ui.path_buf,
			         "/path/to/gamedata");
		}
		fprintf(stderr, "[oum829-menu] _DBG force-open screen=%s\n", fo);
	}
	fflush(stderr);
}

static void menu_save_bindings_locked(void)
{
	char dir[600];
	ijim_cfg_dir(dir, sizeof dir);
	ijim_cfg_ensure_dir(dir);
	char p[720];
	snprintf(p, sizeof p, "%s/bindings.cfg", dir);
	if (ijim_bindings_save(p, &g_menu_bind) != 0)
		fprintf(stderr, "[oum829-menu] bindings.cfg save FAILED (in-memory kept)\n");
	else
		fprintf(stderr, "[oum829-menu] bindings.cfg saved\n");
	fflush(stderr);
}

static void menu_save_storage_locked(void)
{
	char dir[600];
	ijim_cfg_dir(dir, sizeof dir);
	ijim_cfg_ensure_dir(dir);
	char p[720];
	snprintf(p, sizeof p, "%s/storage.cfg", dir);
	if (ijim_storage_save(p, &g_menu_store) != 0)
		fprintf(stderr, "[oum829-menu] storage.cfg save FAILED (in-memory kept)\n");
	else
	{
		ijim_storage_eep_path(&g_menu_store, g_menu_eep_path, sizeof g_menu_eep_path);
		fprintf(stderr, "[oum829-menu] storage.cfg saved; eep=%s "
		        "(applies next save/load)\n", g_menu_eep_path);
	}
	fflush(stderr);
}

/* Turbo<->menu sync after an F8 flip: turbo ON reads as "unlimited" in the
 * menu; turbo OFF lands back on 1x. Called from turbo_flip OUTSIDE any
 * caller-held menu lock (recursive mutex makes either order safe). */
static void menu_sync_turbo(int turbo_now)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	g_menu_speed = turbo_now ? IJIM_SPEED_UNLIMITED : IJIM_SPEED_1X;
	g_menu_dirty = true;
}

/* [ownerUiRegressionFixOUR832] The CURRENT compositor-space layout for
 * HIT-TESTING: window extent as the platform reports it, bar/drop/strip band
 * heights from the armed gates + the live menu state (under the recursive
 * menu lock). The render worker derives its DRAW bands from the SAME
 * ijim_layout_compute() law over the same inputs, so a click's hit bands and
 * the drawn bands can never disagree (single source of truth: the pure law
 * header). Caller does NOT hold g_menu_mtx (taken here; recursive-safe).
 * The SBP806 gate globals live in their own section BELOW this point, so the
 * strip terms ride the two snapshot accessors declared with them. */
static int sbp806_gate_active_snapshot(void);
static unsigned sbp806_strip_px_snapshot(void);
/* [nativeX11MenusNXM834] forward accessor for the ACTIVE chrome band heights
 * (the SBP806 gate globals live further down this TU; same forward-declaration
 * idiom as the two snapshot accessors above). Defined in the sbp806 section.
 * open() uses it to decide whether the three-child tree is born at all. */
static unsigned nxm834_chrome_heights(unsigned *bar_h, unsigned *strip_h);
static ijim_window_layout menu_layout_for(unsigned win_w, unsigned win_h)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	menu_load_cfg_locked();
	const unsigned bar = (g_menu_active == 1) ? IJIM_MENU_BAR_H : 0u;
	const unsigned drop = (g_menu_active == 1) ? ijim_menu_panel_h(&g_menu_ui) : 0u;
	const unsigned strip = (sbp806_gate_active_snapshot() == 1)
	                       ? sbp806_strip_px_snapshot() : 0u;
	return ijim_layout_compute(win_w, win_h, bar, drop, strip);
}

/* [ownerUiRegressionFixOUR832] CHROME-REFUSAL WITNESS (orchestrator forensic
 * drop item 3: the OUM829 overlay gate failed SILENTLY — menu_on stays false,
 * nothing is drawn, and NOT ONE LOG LINE says so; the owner reported "no menu
 * bar visible anywhere" with zero diagnostics). Every chrome refusal now
 * prints ONE stderr line PER STATE CHANGE (never per-frame spam; the witness
 * is render-worker-thread-local state). A refusal means the gate is ON but
 * the band could not be provisioned/drawn — the exact silent-failure class
 * this lane exists to kill. */
static void our832_menu_refusal_witness(const char *refusal,
                                        unsigned win_w, unsigned win_h,
                                        unsigned bar_px, unsigned drop_px)
{
	static const char *s_last = "\x01-init";   /* sentinel: force first print */
	if (s_last == refusal || (s_last && refusal && strcmp(s_last, refusal) == 0))
		return;
	s_last = refusal;
	fprintf(stderr,
	        "[our832-chrome] menu refusal=%s win=%ux%u bar=%u drop=%u "
	        "class=presentation-chrome NOT_GAME_CONTENT\n",
	        refusal ? refusal : "(none)", win_w, win_h, bar_px, drop_px);
	fflush(stderr);
}
static void our832_strip_refusal_witness(const char *refusal,
                                         unsigned win_w, unsigned win_h,
                                         unsigned strip_px)
{
	static const char *s_last = "\x01-init";
	if (s_last == refusal || (s_last && refusal && strcmp(s_last, refusal) == 0))
		return;
	s_last = refusal;
	fprintf(stderr,
	        "[our832-chrome] strip refusal=%s win=%ux%u strip_px=%u "
	        "class=presentation-chrome NOT_GAME_CONTENT\n",
	        refusal ? refusal : "(none)", win_w, win_h, strip_px);
	fflush(stderr);
}

/* Compose the overlay raster if dirty, for the given swapchain extent.
 * Render-worker side; takes the menu lock across rasterize AND upload so the
 * pump can never mutate the buffer mid-create_image (create_image copies).
 * [ownerUiRegressionFixOUR832] returns the COMPOSED overlay height
 * (BAR_H + open-panel px; 0 => nothing composed / chrome bows out) so the
 * present path can feed the exact drawn height into ijim_layout_compute —
 * draw bands and hit bands derive from one number. */
static unsigned menu_compose_overlay(Vulkan::Device &dev, unsigned sw, unsigned sh)
{
	if (g_menu_active != 1)
		return 0u;
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	menu_load_cfg_locked();
	const unsigned panel_h = ijim_menu_panel_h(&g_menu_ui);
	const unsigned oh = IJIM_MENU_BAR_H + panel_h;
	if (oh > sh)
		return 0u;                     /* degenerate: chrome bows out          */
	g_menu_raster.resize((size_t)sw * oh * 4u);
	ijim_menu_render_ctx ctx = {};
	ctx.bind = &g_menu_bind;
	ctx.eep_path = g_menu_eep_path;
	ctx.speed = g_menu_speed;
	ctx.fullscreen = g_menu_fs.fullscreen;
	ijim_menu_rasterize(&g_menu_ui, &ctx, g_menu_raster.data(), sw, oh);
	/* [oum829 _DBG] D-class overlay raster dump: IJIM_DBG_OUM829_DUMPDIR
	 * writes the composed bar(+dropdown) as a PPM (P6) so the menu render
	 * is capturable WITHOUT a screenshot tool and WITHOUT touching the
	 * capture-camera streams. Throttled to the first few composes. */
	if (const char *dd = getenv("IJIM_DBG_OUM829_DUMPDIR"); dd && dd[0])
	{
		static int s_dump_n = 0;
		if (s_dump_n < 4)
		{
			char path[600];
			snprintf(path, sizeof path, "%s/oum829_overlay_%d_%ux%u.ppm",
			         dd, s_dump_n, sw, oh);
			if (FILE *df = fopen(path, "wb"))
			{
				fprintf(df, "P6\n%u\n%u\n255\n", sw, oh);
				for (unsigned yy = 0; yy < oh; yy++)
					for (unsigned xx = 0; xx < sw; xx++)
					{
						const uint8_t *px = &g_menu_raster[((size_t)yy * sw + xx) * 4u];
						fputc(px[0], df); fputc(px[1], df); fputc(px[2], df);
					}
				fclose(df);
			}
			s_dump_n++;
		}
	}
	Vulkan::ImageCreateInfo info = Vulkan::ImageCreateInfo::immutable_2d_image(
	    sw, oh, VK_FORMAT_R8G8B8A8_UNORM);
	/* [ownerUiRegressionFixOUR832] TRANSFER_SRC usage: the _DBG capture hook
	 * (orchestrator-mandated engine-side screenshot) reads THIS texture back
	 * to a CPU buffer through Granite's own copy_image_to_buffer primitive —
	 * proof the menu band pixels are exactly the composed raster. Sampled
	 * usage is unchanged; the flag only widens permitted operations. */
	info.usage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
	Vulkan::ImageInitialData initial = {};
	initial.data = g_menu_raster.data();
	g_menu_overlay_img = dev.create_image(info, &initial);
	g_menu_overlay_w = sw;
	g_menu_overlay_h = oh;
	g_menu_dirty = false;
	return oh;
}


struct PlatformBase : public Vulkan::WSIPlatform
{
	VkPhysicalDevice seen_gpu = VK_NULL_HANDLE;
	VkInstance seen_inst = VK_NULL_HANDLE;   /* captured from create_surface     */
	unsigned width = 640, height = 480;
	bool quit = false;

	std::vector<const char *> get_instance_extensions() override = 0;
	VkSurfaceKHR create_surface(VkInstance instance, VkPhysicalDevice gpu) override = 0;

	uint32_t get_surface_width() override { return width; }
	uint32_t get_surface_height() override { return height; }

	const VkApplicationInfo *get_application_info() override
	{
		static const VkApplicationInfo info = { VK_STRUCTURE_TYPE_APPLICATION_INFO,
		                                        nullptr,
		                                        "ijim_v2-rl21", 0,
		                                        "ijim_v2", 0,
		                                        VK_API_VERSION_1_1 };
		return &info;
	}

	bool alive(Vulkan::WSI &) override { return !quit; }
	void poll_input() override {}
	void poll_input_async(Granite::InputTrackerHandler *) override {}
	virtual void poll_pad(uint16_t *buttons, int8_t *sx, int8_t *sy)
	{
		if (buttons) *buttons = 0u;
		if (sx) *sx = 0;
		if (sy) *sy = 0;
	}
	/* [viTitleBarVTB783] Host-chrome-only title update (owner spec:
	 * "Indiana Jones and the Infernal Machine | <NN.N> VI/s | f<frame>").
	 * Default NO-OP: HeadlessPlatform (every headless leg) never renders a
	 * title and never observes a call anyway (sink guard at the call site). */
	virtual void set_window_title(const char *) {}
	/* [ownerMenuUiOUM829] Host-chrome fullscreen toggle (F11 / menu).
	 * Default NO-OP (headless). Platforms that own a real window override. */
	virtual void set_fullscreen(int /*on*/) {}
	/* [nativeX11MenusNXM834] OWNER DESIGN OVERRIDE: true => this platform
	 * owns REAL X11 chrome windows (menu bar + stats bar as separate X
	 * windows; the Vulkan surface lives on the GAME child). The WSI present
	 * paths then draw NO chrome bands into the swapchain (the game blit fills
	 * it) and the witness compositor frames the FULL top-level extent.
	 * Default false: Win32/Headless keep the OUR832 in-swapchain band law
	 * byte-identical (the owner's path is the X11/Direct-VK stack). */
	virtual bool chrome_native_x_windows() const { return false; }
	/* [nativeX11MenusHalogenNXM836] Post-present server-side tree recheck.
	 * NO-OP by default (Win32/Headless own no X tree). XlibPlatform overrides
	 * to re-assert XQueryTree + map_state==IsViewable for its chrome children
	 * after the first real present. */
	virtual void nxm836_first_present_recheck(void) {}
	/* [oum829] Current windowed geometry for the fullscreen save. Default
	 * reports the creation size; Xlib reports its ConfigureNotify-tracked
	 * position so a restore lands where the owner had the window. */
	virtual void window_geom(int *x, int *y, unsigned *w, unsigned *h)
	{
		if (x) *x = 64;
		if (y) *y = 64;
		if (w) *w = width;
		if (h) *h = height;
	}
	/* External UI (SDL3 + Dear ImGui) hooks: default false/no-op so Xlib/Win32/
	 * Headless keep their exact pre-existing paths. */
	virtual bool is_external_ui() const { return false; }
	virtual void get_ext_ui_insets(unsigned *top_px, unsigned *bottom_px)
	{
		if (top_px) *top_px = 0u;
		if (bottom_px) *bottom_px = 0u;
	}
	virtual bool ext_ui_needs_present() const { return false; }
	virtual void ext_pre_render_ui_vk(const ijim_rdp_be_ext_vk_t &) {}
	virtual void ext_render_ui_vk(const ijim_rdp_be_ext_vk_t &) {}
	virtual void ext_shutdown_ui_vk() {}
	virtual void notify_external_resize(unsigned w, unsigned h)
	{
		if (w > 0u && h > 0u) { width = w; height = h; resize = true; }
	}
};

/* Offscreen sink: real device via VK_EXT_headless_surface (no display server).
 * [wra596 hunk B / WR-B] Under _WIN32 this platform asks for NOTHING and makes
 * NO surface: the NVIDIA Windows driver stack does not implement
 * VK_EXT_headless_surface (measured vkCreateInstance = -7 with that ask, entry
 * point resolves NULL — docs/winWsiProbeWWSP587 §1), and arm_common() no
 * longer routes the PNG sink through WSI at all, so these two overrides are
 * the structural statement that the Windows requested-extension set is EMPTY.
 * The gate leaf tests/wra596_win_arm_posture_law_selftest.py asserts exactly
 * that, per-hunk, so a refactor that re-adds a headless ask on the Windows
 * side fails CI rather than silently re-breaking the arm. POSIX branch below is
 * the pre-existing text, verbatim. */
struct HeadlessPlatform : PlatformBase
{
	std::vector<const char *> get_instance_extensions() override
	{
#ifdef _WIN32
		return {};                               /* zero instance extensions     */
#else
		return { VK_KHR_SURFACE_EXTENSION_NAME, VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME };
#endif
	}

	VkSurfaceKHR create_surface(VkInstance instance, VkPhysicalDevice gpu) override
	{
#ifdef _WIN32
		(void)instance; (void)gpu;
		return VK_NULL_HANDLE;                   /* no surface exists on this path */
#else
		seen_gpu = gpu;
		seen_inst = instance;
		auto pfn = reinterpret_cast<PFN_vkCreateHeadlessSurfaceEXT>(
				g_gipa(instance, "vkCreateHeadlessSurfaceEXT"));
		if (!pfn)
			return VK_NULL_HANDLE;
		VkHeadlessSurfaceCreateInfoEXT ci = { VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT,
		                                      nullptr, 0 };
		VkSurfaceKHR surface = VK_NULL_HANDLE;
		if (pfn(instance, &ci, nullptr, &surface) != VK_SUCCESS)
			return VK_NULL_HANDLE;
		return surface;
#endif
	}
};

/* External SDL3 + Dear ImGui Vulkan WSI platform: delegates window/surface/UI
 * callbacks back to front_end/ so ijim_rdp_backend takes zero SDL3 or ImGui
 * compile/link dependency while presenting zero-readback Direct-VK + ImGui. */
struct ExternalWsiPlatform : PlatformBase
{
	ijim_rdp_be_ext_wsi_t cb = {};
	std::atomic<unsigned> ext_w{640u}, ext_h{480u};
	std::atomic<bool>     ext_resize{false};

	explicit ExternalWsiPlatform(const ijim_rdp_be_ext_wsi_t &ext) : cb(ext)
	{
		unsigned w = 640u, h = 480u;
		if (cb.get_size)
			cb.get_size(cb.user, &w, &h);
		if (w == 0u) w = 640u;
		if (h == 0u) h = 480u;
		width = w;
		height = h;
		ext_w.store(w, std::memory_order_relaxed);
		ext_h.store(h, std::memory_order_relaxed);
	}

	std::vector<const char *> get_instance_extensions() override
	{
		std::vector<const char *> exts;
		if (cb.get_instance_extensions)
		{
			const char *tmp[32] = {};
			const unsigned n = cb.get_instance_extensions(cb.user, tmp, 32u);
			for (unsigned i = 0u; i < n && i < 32u; i++)
				if (tmp[i]) exts.push_back(tmp[i]);
		}
		return exts;
	}

	VkSurfaceKHR create_surface(VkInstance instance, VkPhysicalDevice gpu) override
	{
		seen_gpu = gpu;
		seen_inst = instance;
		if (!cb.create_surface)
			return VK_NULL_HANDLE;
		const uint64_t h = cb.create_surface(cb.user,
		                                     reinterpret_cast<void *>(instance),
		                                     reinterpret_cast<void *>(gpu));
		return reinterpret_cast<VkSurfaceKHR>(static_cast<uintptr_t>(h));
	}

	uint32_t get_surface_width() override
	{
		if (ext_resize.exchange(false, std::memory_order_acq_rel))
			resize = true;
		width = ext_w.load(std::memory_order_relaxed);
		return width ? width : 640u;
	}

	uint32_t get_surface_height() override
	{
		height = ext_h.load(std::memory_order_relaxed);
		return height ? height : 480u;
	}

	void notify_external_resize(unsigned w, unsigned h) override
	{
		if (w == 0u || h == 0u)
			return;
		ext_w.store(w, std::memory_order_relaxed);
		ext_h.store(h, std::memory_order_relaxed);
		ext_resize.store(true, std::memory_order_release);
		resize = true;
	}

	void set_window_title(const char *t) override
	{
		if (cb.set_window_title && t)
			cb.set_window_title(cb.user, t);
	}

	void set_fullscreen(int on) override
	{
		if (cb.set_fullscreen)
			cb.set_fullscreen(cb.user, on);
	}

	bool is_external_ui() const override { return true; }

	void get_ext_ui_insets(unsigned *top_px, unsigned *bottom_px) override
	{
		if (cb.get_ui_insets)
			cb.get_ui_insets(cb.user, top_px, bottom_px);
		else
		{
			if (top_px) *top_px = 0u;
			if (bottom_px) *bottom_px = 0u;
		}
	}

	bool ext_ui_needs_present() const override
	{
		return cb.ui_needs_present ? (cb.ui_needs_present(cb.user) != 0) : false;
	}

	void ext_pre_render_ui_vk(const ijim_rdp_be_ext_vk_t &vk) override
	{
		if (cb.pre_render_ui_vk)
			cb.pre_render_ui_vk(cb.user, &vk);
	}

	void ext_render_ui_vk(const ijim_rdp_be_ext_vk_t &vk) override
	{
		if (cb.render_ui_vk)
			cb.render_ui_vk(cb.user, &vk);
	}

	void ext_shutdown_ui_vk() override
	{
		if (cb.shutdown_ui_vk)
			cb.shutdown_ui_vk(cb.user);
	}
};

/* Window sink: Xlib VkSurface via a MINIMAL dlopen'd Xlib ABI shim (this box
 * has libX11.so.6 but NO X11 dev headers, so we take zero compile-time dep).
 * Only scalar-only entry points are declared; window creation passes every
 * struct-requiring attribute as CopyFromParent(0); event inspection reads the
 * documented LP64 XEvent offsets for ClientMessage close requests only.
 * ABI constants are literal values from X.h/Xproto.h (stable): InputOutput=1,
 * StructureNotifyMask=(1L<<17), ClientMessage=33. Missing display/symbols/
 * extension => named refusal captured verbatim in g_note (PNG sink unaffected). */
struct XlibPlatform : PlatformBase
{
	typedef void *DispH;                 /* opaque Display*                     */
	struct Fns
	{
		void *h = nullptr;
		DispH (*open_display)(const char *) = nullptr;
		int (*close_display)(DispH) = nullptr;
		unsigned long (*default_root)(DispH) = nullptr;
		int (*default_screen)(DispH) = nullptr;
		int (*default_depth)(DispH, int) = nullptr;
		void *(*default_visual)(DispH, int) = nullptr;
		unsigned long (*create_colormap)(DispH, unsigned long, void *, int) = nullptr;
		int (*free_colormap)(DispH, unsigned long) = nullptr;
		long (*set_error_handler)(void (*)(void *)) = nullptr;
		int (*sync)(DispH) = nullptr;
		unsigned long (*create_window)(DispH, unsigned long, int, int, int, int,
		                               unsigned, unsigned, unsigned, void *,
		                               unsigned, void *) = nullptr;
		void (*map_raised)(DispH, unsigned long) = nullptr;
		int (*move_window)(DispH, unsigned long, int, int) = nullptr;
		/* [oum829] fullscreen restore needs move+resize in one request */
		int (*move_resize)(DispH, unsigned long, int, int, unsigned, unsigned) = nullptr;
		/* [oum829] keycode -> keysym for binding capture + typed path entry */
		unsigned long (*keycode_to_keysym)(DispH, unsigned int, int) = nullptr;
		int (*store_name)(DispH, unsigned long, const char *) = nullptr; /* [vtb783] XStoreName */
		int (*change_property)(DispH, unsigned long, unsigned long, unsigned long,
		                       int, int, const unsigned char *, int) = nullptr;
		int (*flush)(DispH) = nullptr;
		int (*destroy_window)(DispH, unsigned long) = nullptr;
		int (*set_wm_protocols)(DispH, unsigned long, unsigned long *, int) = nullptr;
		unsigned long (*intern_atom)(DispH, const char *, int) = nullptr;
		int (*select_input)(DispH, unsigned long, long) = nullptr;
		int (*pending)(DispH) = nullptr;
		int (*next_event)(DispH, void *) = nullptr;
		int (*query_keymap)(DispH, char[32]) = nullptr;
		unsigned char (*keysym_to_keycode)(DispH, unsigned long) = nullptr;
		/* [nativeX11MenusNXM834] CORE-X11 DRAWING + FONT entries for the real
		 * chrome windows (owner directive: the menu/stats windows draw with
		 * Xlib GC primitives — no extra Vulkan swapchains). All resolved via
		 * the same dlsym'd libX11.so.6 handle; the chrome path refuses loudly
		 * (NXM834_X11_WINDOWS_INFEASIBLE) if any REQUIRED symbol is missing —
		 * never a silent band fallback. */
		void *(*create_gc)(DispH, unsigned long, unsigned long, void *) = nullptr;
		int (*free_gc)(DispH, void *) = nullptr;                    /* optional */
		int (*set_foreground)(DispH, void *, unsigned long) = nullptr;
		int (*fill_rectangle)(DispH, unsigned long, void *, int, int,
		                      unsigned, unsigned) = nullptr;
		int (*set_font)(DispH, void *, unsigned long) = nullptr;
		int (*draw_string)(DispH, unsigned long, void *, int, int,
		                   const char *, int) = nullptr;
		void *(*load_query_font)(DispH, const char *) = nullptr;
		void (*free_font)(DispH, void *) = nullptr;                 /* optional */
		/* [nativeX11MenusNXM834] runtime tree cross-check (orchestrator
		 * acceptance law: trust query_tree(), never a log line): XQueryTree
		 * verifies the children are really in the server's tree under the
		 * top-level before the engine claims they exist. */
		int (*query_tree)(DispH, unsigned long, unsigned long *,
		                  unsigned long *, unsigned long **, unsigned *) = nullptr;
		/* [nativeX11MenusHalogenNXM836] XGetWindowAttributes: the ONLY way to
		 * read a window's SERVER-SIDE map_state. NXM834's cross-check proved
		 * tree MEMBERSHIP only — a created-but-never-mapped (or since-unmapped)
		 * child passes XQueryTree while the owner sees nothing. NXM836 asserts
		 * map_state == IsViewable(2) per child, so "VIEWABLE" in our log means
		 * the X SERVER says viewable. LP64 mirror offsets PINNED by the
		 * Phase-0 receipt scripts/nxm836_lane/probe_offsets.c compiled against
		 * the real X11 headers: width@8 height@12 map_installed@88
		 * map_state@92 (IsUnmapped=0 IsUnviewable=1 IsViewable=2). */
		int (*get_window_attrs)(DispH, unsigned long, void *) = nullptr;
		void (*x_free)(void *) = nullptr;
	} fn;

	DispH dpy = nullptr;
	unsigned long win = 0;
	unsigned long wm_delete = 0;
	unsigned long wm_protocols_atom = 0;   /* [wda802] ICCCM envelope atom     */
	unsigned long net_wm_name = 0;    /* [vtb783] _NET_WM_NAME atom (UTF-8 leg) */
	unsigned long utf8_atom = 0;      /* [vtb783] UTF8_STRING type atom         */
	unsigned long colormap = 0;
	bool x_err_installed = false;
	std::recursive_mutex x_mtx;  /* [wsl3dUltra] serialize X11 ops vs render_thr
	                             * [oum829] recursive: the pump holds it while
	                             * converting keysyms and the fullscreen property
	                             * write re-enters from menu_apply. */
	bool f8_down_prev = false;        /* [turboHotkeyTHK789] F8 edge state      */
	/* [oum829] window-geometry tracking for fullscreen save/restore + swapchain
	 * recreate on ConfigureNotify (Granite polls should_resize()). */
	int last_x = 64, last_y = 64;

	/* ==== [nativeX11MenusNXM834] REAL X11 CHROME-WINDOW TREE =================
	 * OWNER DESIGN OVERRIDE 2026-12-04: when the menu/strip gates are ACTIVE,
	 * `win` becomes a pure top-level CONTAINER and three REAL child windows
	 * own the pixels:
	 *   menu_win  — menu bar (+ open dropdown INSIDE this window): own XID,
	 *               ButtonPressMask(1<<2)|ButtonRelease(1<<3)|
	 *               PointerMotion(1<<6)|Exposure(1<<15), core-X11 GC drawing.
	 *   game_win  — the GAME window: the Vulkan swapchain surface is created
	 *               HERE (never on the top-level), so chrome can never cover
	 *               the game image; ButtonPress selects DISMISS delivery.
	 *   stats_win — stats bar: own XID, ButtonPress|Exposure, core-X11 GC
	 *               drawing at <=4 Hz from the SBP806 law.
	 * chrome_native => the tree is live; the destructor tears it down and the
	 * present paths skip the in-swapchain chrome bands entirely. */
	unsigned long menu_win = 0;
	unsigned long game_win = 0;
	unsigned long stats_win = 0;
	void *menu_gc = nullptr;
	void *stats_gc = nullptr;
	void *xfont = nullptr;              /* XFontStruct* from XLoadQueryFont   */
	unsigned long xfont_fid = 0;        /* fid@8  (Xlib.h:1031-1048 mirror)   */
	int xfont_ascent = 0;               /* ascent@88                          */
	int xfont_cellw = 6;                /* per_char['A'].width@80+4 (monospace)*/
	bool chrome_native = false;         /* three-child tree live              */
	unsigned long wm_frame = 0;         /* [nxm836] XQueryTree(top).parent: the
	                                   * WM frame that WRAPS our top-level — the
	                                   * identity anchor that joins the engine's
	                                   * log to what an independent X client
	                                   * (python-xlib query_tree) actually sees
	                                   * on screen. NXM834 logged only its own
	                                   * XIDs, so a recycled-XID SDL fallback
	                                   * window could masquerade as the tree. */
	unsigned top_w = 0, top_h = 0;      /* top-level frame extent             */
	unsigned cur_menu_h = 0;            /* applied child geometry (change det.)*/
	unsigned cur_game_y = 0, cur_game_h = 0;
	unsigned cur_stats_h = 0;
	bool menu_x_dirty = true;           /* pump-thread redraw requests        */
	bool stats_x_dirty = true;
	uint64_t stats_x_epoch_ns = 0;      /* stats X redraw throttle (<=4 Hz)   */
	sbp806_rate_ring stats_ring_host = {};  /* pump-local rate rings (the     */
	sbp806_rate_ring stats_ring_vi = {};    /* present thread owns its own)   */
	long last_x_err_seen = 0;           /* trapped async X errors (witness)   */

	static std::string g_note;   /* last named refusal, verbatim where possible */
	static long g_x_err_trap;    /* async protocol errors trapped (see open())  */

	~XlibPlatform() override
	{
		if (dpy)
		{
			/* [nativeX11MenusNXM834] tear the chrome tree down FIRST (children
			 * + their GCs + the font), then the top-level frame. XDestroyWindow
			 * on the parent would implicitly destroy the children, but explicit
			 * teardown keeps the resource order honest. */
			if (chrome_native)
			{
				/* TEARDOWN witness: any later inspection that shows these XIDs
				 * as BadDrawable has its explanation IN the log — the tree died
				 * with this platform instance (e.g. an arm_wsi refusal followed
				 * by the front-end's declared SDL2 fallback). A log line can
				 * never imply a tree the X server no longer shows. */
				fprintf(stderr,
				        "[nxm834-win] TEARDOWN top=0x%lx menu=0x%lx "
				        "game=0x%lx stats=0x%lx (platform destroyed — these "
				        "XIDs no longer exist) class=host-chrome "
				        "NOT_GAME_CONTENT\n",
				        win, menu_win, game_win, stats_win);
				fflush(stderr);
			}
			if (fn.free_gc)
			{
				if (menu_gc) fn.free_gc(dpy, menu_gc);
				if (stats_gc) fn.free_gc(dpy, stats_gc);
			}
			if (xfont && fn.free_font)
				fn.free_font(dpy, xfont);
			if (fn.destroy_window)
			{
				if (menu_win) fn.destroy_window(dpy, menu_win);
				if (game_win) fn.destroy_window(dpy, game_win);
				if (stats_win) fn.destroy_window(dpy, stats_win);
			}
			menu_gc = stats_gc = nullptr;
			menu_win = game_win = stats_win = 0;
			xfont = nullptr;
			if (win && fn.destroy_window)
				fn.destroy_window(dpy, win);
			if (colormap && fn.free_colormap)
				fn.free_colormap(dpy, colormap);
			if (fn.close_display)
				fn.close_display(dpy);
		}
		g_nxm834_native.store(0, std::memory_order_relaxed);
	}

	bool load_symbols(std::string &err)
	{
		fn.h = dlopen("libX11.so.6", RTLD_NOW | RTLD_GLOBAL);
		if (!fn.h)
		{
			err = dlerror();
			return false;
		}
		auto get = [&](const char *n, void **slot) {
			*slot = dlsym(fn.h, n);
			if (!*slot)
				err += std::string("missing symbol ") + n + "; ";
		};
		get("XOpenDisplay", (void **)&fn.open_display);
		get("XCloseDisplay", (void **)&fn.close_display);
		get("XDefaultRootWindow", (void **)&fn.default_root);
		get("XDefaultScreen", (void **)&fn.default_screen);
		get("XDefaultDepth", (void **)&fn.default_depth);
		get("XDefaultVisual", (void **)&fn.default_visual);
		get("XCreateColormap", (void **)&fn.create_colormap);
		get("XFreeColormap", (void **)&fn.free_colormap);
		get("XSetErrorHandler", (void **)&fn.set_error_handler);
		get("XSync", (void **)&fn.sync);
		get("XCreateWindow", (void **)&fn.create_window);
		get("XMapRaised", (void **)&fn.map_raised);
		fn.move_window = reinterpret_cast<int (*)(DispH, unsigned long, int, int)>(dlsym(fn.h, "XMoveWindow"));
		fn.store_name = reinterpret_cast<int (*)(DispH, unsigned long, const char *)>(dlsym(fn.h, "XStoreName"));   /* [vtb783] optional-symbol idiom per move_window law */
		fn.move_resize = reinterpret_cast<int (*)(DispH, unsigned long, int, int, unsigned, unsigned)>(dlsym(fn.h, "XMoveResizeWindow"));   /* [oum829] fullscreen restore */
		fn.keycode_to_keysym = reinterpret_cast<unsigned long (*)(DispH, unsigned int, int)>(dlsym(fn.h, "XKeycodeToKeysym"));   /* [oum829] capture/typing */
		fn.change_property = reinterpret_cast<int (*)(DispH, unsigned long, unsigned long, unsigned long,
		                                              int, int, const unsigned char *, int)>(dlsym(fn.h, "XChangeProperty"));
		fn.flush = reinterpret_cast<int (*)(DispH)>(dlsym(fn.h, "XFlush"));
		get("XDestroyWindow", (void **)&fn.destroy_window);
		get("XSetWMProtocols", (void **)&fn.set_wm_protocols);
		get("XInternAtom", (void **)&fn.intern_atom);
		get("XSelectInput", (void **)&fn.select_input);
		get("XPending", (void **)&fn.pending);
		get("XNextEvent", (void **)&fn.next_event);
		fn.query_keymap = reinterpret_cast<int (*)(DispH, char[32])>(dlsym(fn.h, "XQueryKeymap"));
		fn.keysym_to_keycode = reinterpret_cast<unsigned char (*)(DispH, unsigned long)>(dlsym(fn.h, "XKeysymToKeycode"));
		/* [nativeX11MenusNXM834] core-X11 chrome drawing entries (same
		 * optional-symbol dlsym idiom as move_window/store_name above). */
		fn.create_gc = reinterpret_cast<void *(*)(DispH, unsigned long, unsigned long, void *)>(dlsym(fn.h, "XCreateGC"));
		fn.free_gc = reinterpret_cast<int (*)(DispH, void *)>(dlsym(fn.h, "XFreeGC"));
		fn.set_foreground = reinterpret_cast<int (*)(DispH, void *, unsigned long)>(dlsym(fn.h, "XSetForeground"));
		fn.fill_rectangle = reinterpret_cast<int (*)(DispH, unsigned long, void *, int, int, unsigned, unsigned)>(dlsym(fn.h, "XFillRectangle"));
		fn.set_font = reinterpret_cast<int (*)(DispH, void *, unsigned long)>(dlsym(fn.h, "XSetFont"));
		fn.draw_string = reinterpret_cast<int (*)(DispH, unsigned long, void *, int, int, const char *, int)>(dlsym(fn.h, "XDrawString"));
		fn.load_query_font = reinterpret_cast<void *(*)(DispH, const char *)>(dlsym(fn.h, "XLoadQueryFont"));
		fn.free_font = reinterpret_cast<void (*)(DispH, void *)>(dlsym(fn.h, "XFreeFont"));
		get("XQueryTree", (void **)&fn.query_tree);
		/* [nativeX11MenusHalogenNXM836] REQUIRED for the viewability assert:
		 * without it the engine could only prove tree membership, never that a
		 * child is actually mapped-and-viewable. Missing => loud refusal at
		 * child-creation (never a silent weaker check). */
		fn.get_window_attrs = reinterpret_cast<int (*)(DispH, unsigned long, void *)>(
		    dlsym(fn.h, "XGetWindowAttributes"));
		get("XFree", (void **)&fn.x_free);
		return err.empty();
	}

	bool open(unsigned w, unsigned h)
	{
		std::string err;
		if (!load_symbols(err))
		{
			g_note = "xlib-shim: " + err;
			return false;
		}
		dpy = fn.open_display(nullptr);          /* honors DISPLAY env           */
		if (!dpy)
		{
			g_note = "xlib-shim: XOpenDisplay(NULL) returned NULL (no display server?)";
			return false;
		}
		/* Trap async protocol errors instead of letting libX11's default handler
		 * abort() the whole emulator (attempt 1 died BadMatch in X_CreateWindow). */
		if (fn.set_error_handler)
		{
			fn.set_error_handler(+[](void *) { g_x_err_trap++; });
			x_err_installed = true;
		}
		const int scr = fn.default_screen ? fn.default_screen(dpy) : 0;
		void *vis = fn.default_visual(dpy, scr);
		const int depth = fn.default_depth(dpy, scr);
		colormap = vis && fn.create_colormap
		         ? fn.create_colormap(dpy, root_of(), vis, 0 /* AllocNone */) : 0;
		unsigned long attrs[18] = {};            /* XSetWindowAttributes mirror   */
		attrs[1]  = 0;                           /* background_pixel = black      */
		attrs[3]  = colormap;                    /* colormap                        */
		attrs[4]  = 0;                           /* border_pixel                    */
		attrs[11] = (1L << 17) | 0x8000L;        /* event_mask StructNotify|Exposure*/
		int wx = 64, wy = 64;
		bool explicit_pos = false;
		if (const char *pos = getenv("SDL_VIDEO_WINDOW_POS"))
		{
			int px = 0, py = 0;
			if (sscanf(pos, "%d,%d", &px, &py) == 2)
			{
				wx = px;
				wy = py;
				explicit_pos = true;
			}
		}
		win = fn.create_window(dpy, root_of(), wx, wy, int(w), int(h),
		                       0 /*border_width*/, unsigned(depth),
		                       1 /*InputOutput*/, vis,
		                       (1UL<<1) | (1UL<<10) | (1UL<<13) | (1UL<<11),
		                       attrs);
		if (fn.sync)
			fn.sync(dpy);
		if (!win || g_x_err_trap)
		{
			char buf[96];
			snprintf(buf, sizeof buf,
			         "xlib-shim: XCreateWindow failed (win=%lu trapped_async_errs=%ld)",
			         win, g_x_err_trap);
			g_note = buf;
			return false;
		}
		width = w; height = h;
		wm_delete = fn.intern_atom(dpy, "WM_DELETE_WINDOW", 0);
		wm_protocols_atom = fn.intern_atom(dpy, "WM_PROTOCOLS", 0);  /* [wda802] */
		net_wm_name = fn.intern_atom(dpy, "_NET_WM_NAME", 0);   /* [vtb783] */
		utf8_atom   = fn.intern_atom(dpy, "UTF8_STRING", 0);    /* [vtb783] */
		fn.set_wm_protocols(dpy, win, &wm_delete, 1);
		if (explicit_pos && fn.change_property)
		{
			/* ICCCM §4.1.2.3 WM_NORMAL_HINTS (18 32-bit values; Xlib format=32
			 * takes long[]): set USPosition|PPosition so XWayland/Weston honors
			 * SDL_VIDEO_WINDOW_POS instead of clamping to root (0,0) above an
			 * offset secondary monitor. */
			const unsigned long a_hints = fn.intern_atom(dpy, "WM_NORMAL_HINTS", 0);
			const unsigned long a_size  = fn.intern_atom(dpy, "WM_SIZE_HINTS", 0);
			if (a_hints && a_size)
			{
				long hints[18] = {};
				hints[0] = (1L << 0) | (1L << 2); /* USPosition | PPosition */
				hints[1] = wx;
				hints[2] = wy;
				hints[3] = static_cast<long>(w);
				hints[4] = static_cast<long>(h);
				fn.change_property(dpy, win, a_hints, a_size, 32, 0 /*PropModeReplace*/,
				                   reinterpret_cast<const unsigned char *>(hints), 18);
			}
		}
		fn.map_raised(dpy, win);
		if (explicit_pos && fn.move_window)
			fn.move_window(dpy, win, wx, wy);
		/* [wsiDeintArmingAutopsyCureWDA802] OWNER X-BUTTON CURE (symptom #2:
		 * window-close click did nothing while ESC/Ctrl-C quit fine). Root
		 * cause: the create-window attrs mirror put the intended event mask at
		 * index 11 = do_not_propagate_mask (XSetWindowAttributes order:
		 * bg_pixmap0 bg_px1 bd_pixmap2 bd_px3 bit_grav4 win_grav5 backing_store6
		 * planes7 pixel8 save_under9 EVENT_MASK10 dont_propagate11 override12
		 * colormap13 cursor14), so the REAL event_mask slot stayed 0 — this
		 * client selected NOTHING. A WM close-button press delivers an ICCCM
		 * ClientMessage (WM_DELETE_WINDOW) via XSendEvent, which Xlib hands only
		 * to clients having selected ClientMessageMask(1<<23) on the window:
		 * our poll_input() parse of type==33 could therefore never fire, no mat-
		 * ter that set_wm_protocols() correctly advertises the protocol. ESC kept
		 * working because poll_pad reads XK_Escape through XQueryKeymap ROOT-WIDE
		 * state (no event selection needed) — exactly the owner symptom pair.
		 * Cure = one explicit XSelectInput (the dlsym'd fn.select_input existed
		 * unused since FPB era) selecting the ORIGINAL intent words from the
		 * mis-slotted attr (StructureNotify 1<<17 | Exposure 1<<15) plus KeyPress
		 * (1<<0)/KeyRelease(1<<1) for future edge input and ClientMessage(1<<23)
		 * for THIS fix. Quit semantics unchanged: delivery -> poll_input sets
		 * platform.quit -> ijim_rdp_be_wsi_pump()==0 -> front-end g_quit -> the
         * SAME [play566] OWNER-QUIT latch main.c already runs for ESC. SDL-owned
		 * windows are untouched (SDL selects its own masks; drain_events routes
		 * them through SDL_QUIT, not this path). Host-side presentation layer
		 * ONLY: zero guest-visible machine effect. */
		if (fn.select_input)
			fn.select_input(dpy, win, (1L << 0) | (1L << 1) | (1L << 15)
			                        | (1L << 17) | (1L << 23)
			                        /* [ownerUiRegressionFixOUR832] OWNER DEFECT
			                         * #1 ROOT-CAUSE CURE — the menu was
			                         * UNCLICKABLE on the owner's Direct-VK path.
			                         * The OUM829 mask selected (1<<3)|(1<<4)
			                         * under a comment calling them
			                         * "ButtonPress|ButtonRelease": per X.h those
			                         * bits are ButtonReleaseMask|EnterWindowMask
			                         * — ButtonPressMask is (1<<2) and was NEVER
			                         * selected, so the server delivered NO
			                         * ButtonPress events, poll_input()'s type==4
			                         * branch never ran, menu_handle_button never
			                         * fired, and every owner click on the "Game"
			                         * label died in the X server's event filter
			                         * (the OUM829 evidence legs had force-opened
			                         * the menu via IJIM_DBG_OUM829_OPEN and
			                         * unit-tested the PURE hit table — neither
			                         * ever exercised X delivery, which is exactly
			                         * why this shipped broken). Correct mask now:
			                         * ButtonPress(1<<2)|ButtonRelease(1<<3)|
			                         * PointerMotion(1<<6) for the menu bar's
			                         * mouse hit-testing. Host-only consumption:
			                         * the guest pad reads XQueryKeymap/SDL pad
			                         * state, NEVER mouse, so mouse can never
			                         * leak into guest pad state. */
			                        | (1L << 2) | (1L << 3) | (1L << 6));
		last_x = wx; last_y = wy;   /* [oum829] fullscreen save baseline */
		set_window_title(ijim_base_window_title);   /* [vtb783] honest from birth;
		                                             * rate/frame segments attach on
		                                             * the first closed window. */
		/* [nativeX11MenusNXM834] OWNER DESIGN OVERRIDE 2026-12-04 (verbatim:
		 * "We did the menus wrong, we didn't use x windows to build the menus,
		 * they are still rendered as part of the view port."): when the chrome
		 * gates are ACTIVE, `win` becomes a pure top-level CONTAINER and THREE
		 * REAL child windows own the pixels — [menu bar][game + Vulkan surface]
		 * [stats bar]. Chrome INERT (every headless/era/bare-default leg): the
		 * single-window posture stays byte-identical to pre-NXM834 (the surface
		 * rides `win`, chrome_native stays false). A child-creation failure is
		 * a LOUD named refusal (NXM834_X11_WINDOWS_INFEASIBLE in g_note) — the
		 * owner law: a loud failure beats a quiet band-substitution. */
		{
			unsigned bar_h = 0u, strip_h = 0u;
			nxm834_chrome_heights(&bar_h, &strip_h);
			if (bar_h || strip_h)
			{
				if (!nxm834_create_children(w, h, bar_h, strip_h))
					return false;
			}
		}
		if (fn.flush)
			fn.flush(dpy);
		return true;
	}

	unsigned long root_of() { return fn.default_root(dpy); }

	/* [viTitleBarVTB783] Set BOTH ICCCM surfaces of the name: legacy WM_NAME via
	 * XStoreName and modern _NET_WM_NAME typed UTF8_STRING via the already-shimmed
	 * change_property (same dlsym'd entry point the winpos WM_NORMAL_HINTS leg
	 * uses). Async protocol errors land in the trapped g_x_err_trap counter —
	 * they cannot abort the emulator. */
	void set_window_title(const char *t) override
	{
		if (!dpy || !win || !t)
			return;
		std::lock_guard<std::recursive_mutex> lk(x_mtx);
		if (fn.store_name)
			fn.store_name(dpy, win, t);
		if (fn.change_property && net_wm_name && utf8_atom)
			fn.change_property(dpy, win, net_wm_name, utf8_atom,
			                   8 /*format bits*/, 0 /*PropModeReplace*/,
			                   reinterpret_cast<const unsigned char *>(t),
			                   int(strlen(t)));
		if (fn.flush)
			fn.flush(dpy);
	}

	/* [oum829] EWMH fullscreen: _NET_WM_STATE replace with/without
	 * _NET_WM_STATE_FULLSCREEN. On exit, XMoveResizeWindow back to the
	 * windowed geometry the menu law saved. ConfigureNotify then updates
	 * width/height + resize_pending so Granite recreates the swapchain at
	 * the new extent on the next begin_frame. Async errors land in the
	 * trapped g_x_err_trap counter (never abort). XA_ATOM type atom is
	 * interned lazily (id 4 in the X predefs; we intern by name). */
	void set_fullscreen(int on) override
	{
		if (!dpy || !win)
			return;
		std::lock_guard<std::recursive_mutex> lk(x_mtx);
		static unsigned long a_state = 0, a_fs = 0, a_atom = 0;
		if (!a_state)
		{
			a_state = fn.intern_atom(dpy, "_NET_WM_STATE", 0);
			a_fs = fn.intern_atom(dpy, "_NET_WM_STATE_FULLSCREEN", 0);
			a_atom = fn.intern_atom(dpy, "ATOM", 0);
		}
		if (a_state && a_fs && a_atom && fn.change_property)
		{
			if (on)
			{
				const unsigned long v[1] = { a_fs };
				fn.change_property(dpy, win, a_state, a_atom, 32,
				                   0 /*PropModeReplace*/,
				                   reinterpret_cast<const unsigned char *>(v), 1);
			}
			else
				fn.change_property(dpy, win, a_state, a_atom, 32, 0, nullptr, 0);
		}
		if (!on && fn.move_resize && g_menu_fs.have_saved)
			fn.move_resize(dpy, win, g_menu_fs.saved_x, g_menu_fs.saved_y,
			             (unsigned)g_menu_fs.saved_w, (unsigned)g_menu_fs.saved_h);
		if (fn.flush)
			fn.flush(dpy);
		fprintf(stderr, "[oum829-menu] xlib fullscreen=%d\n", on ? 1 : 0);
		fflush(stderr);
	}

	void window_geom(int *x, int *y, unsigned *w, unsigned *h) override
	{
		if (x) *x = last_x;
		if (y) *y = last_y;
		/* [nativeX11MenusNXM834] the fullscreen save/restore geometry is the
		 * TOP-LEVEL frame's (the window the WM manages and moves), never the
		 * game child's extent. */
		if (w) *w = chrome_native ? top_w : width;
		if (h) *h = chrome_native ? top_h : height;
	}

	std::vector<const char *> get_instance_extensions() override
	{
		/* literal: VK_KHR_XLIB_SURFACE_EXTENSION_NAME is header-gated behind
		 * VK_USE_PLATFORM_XLIB_KHR, which would hard-include <X11/Xlib.h>. */
		static const char xlib_ext[] = "VK_KHR_xlib_surface";
		return { VK_KHR_SURFACE_EXTENSION_NAME, xlib_ext };
	}

	VkSurfaceKHR create_surface(VkInstance instance, VkPhysicalDevice gpu) override
	{
		seen_gpu = gpu;
		seen_inst = instance;
		auto pfn = reinterpret_cast<PFN_vkCreateXlibSurfShim>(
				g_gipa(instance, "vkCreateXlibSurfaceKHR"));
		/* [nativeX11MenusNXM834] OWNER LAW (brief requirement 4): the Vulkan
		 * surface is created on the GAME CHILD window, NEVER on the top-level
		 * frame, so the chrome windows can sit above/below without ever
		 * overlapping the game image. Chrome INERT => the single-window
		 * posture: the surface rides `win` exactly as pre-NXM834. */
		const unsigned long surf_win = (chrome_native && game_win) ? game_win : win;
		if (!pfn || !surf_win)
			return VK_NULL_HANDLE;
		IjimVkXlibSurfaceCreateInfo ci = { IK_STR_XLIB_SURFACE_CREATE_INFO,
		                                   nullptr, 0, dpy, surf_win };
		VkSurfaceKHR surface = VK_NULL_HANDLE;
		if (pfn(instance, &ci, nullptr, &surface) != VK_SUCCESS)
			return VK_NULL_HANDLE;
		return surface;
	}

	void poll_input() override
	{
		if (!dpy) return;
		std::lock_guard<std::recursive_mutex> lk(x_mtx);
		while (fn.pending(dpy))
		{
			alignas(8) unsigned long ev[32] = {};    /* >= documented XEvent size */
			fn.next_event(dpy, ev);
			const int type = *reinterpret_cast<int *>(&ev[0]);
			if (type == 33 /* ClientMessage */)     /* message_type @ byte 40   */
			{
				/* [wsiDeintArmingAutopsyCureWDA802] BUG #2 of the X-button
				 * pair: this parsed ONE word at byte 40 — which per the event
				 * layout IS the message_type slot, ALWAYS WM_PROTOCOLS for an
				 * ICCCM §4.2.4 protocol message — and compared it against the
				 * WM_DELETE_WINDOW atom: never equal, so even a DELIVERED close
				 * request fell on the floor. Correct law (XClientMessageEvent LP64:
				 * type@0 serial@8 send_event(Bool=int)@16+pad display@24 window@32
				 * message_type@40 format(int)@48+pad data.l[0]@56): match envelope
				 * mt==WM_PROTOCOLS at ev[5] AND verb data.l[0]==WM_DELETE at ev[7].
				 * DISCLOSURE: my first cure cut read ev[8]=byte64=l[1]; tonight's
				 * scripted-injector receipt (injector ok=1, engine survived 60s)
				 * proved that off-by-one dead before ship. Both original bugs
				 * coexist to produce owner symptom #2 while ESC kept working via
				 * the XQueryKeymap path in poll_pad(). */
				const unsigned long mt = *reinterpret_cast<unsigned long *>(&ev[5]);
				const unsigned long verb = *reinterpret_cast<unsigned long *>(&ev[7]);
				fprintf(stderr, "[wda802-xclose] xlib-clientmessage type=%d "
				        "mt=%lu verb=%lu wm_delete=%lu -> %s law=witness NOT_GAME_CONTENT\n",
				        type, mt, verb, wm_delete,
				        (mt == wm_protocols_atom && verb == wm_delete) ? "QUIT" : "ignored");
				fflush(stderr);
				if (mt == wm_protocols_atom && verb == wm_delete)
					quit = true;
			}
			/* ---- [oum829] MENU INPUT EVENTS (host-only chrome) ------------
			 * LP64 X event layouts (documented, stable):
			 *   XKeyEvent:      state@80/32, keycode@84/32  => ev[10]
			 *   XButtonEvent:   x@64/32, y@68/32 => ev[8]; button@84/32 => ev[10] hi
			 *   XConfigureEvent: x@40,y@44 => ev[5]; width@48,height@52 => ev[6]
			 * Mouse is consumed HERE and never reaches the guest pad (which
			 * reads XQueryKeymap only). Key handling defers to the menu law
			 * when the menu surface is active; otherwise KeyPress/Release are
			 * ignored (ESC/F8 keep riding the XQueryKeymap poll unchanged). */
			else if (type == 2 /* KeyPress */)
			{
				const unsigned keycode = (unsigned)(ev[10] >> 32);
				const unsigned state = (unsigned)(ev[10] & 0xFFFFFFFFu);
				menu_handle_key(keycode, state);
			}
			else if (type == 4 /* ButtonPress */)
			{
				const int x = (int)(int32_t)(ev[8] & 0xFFFFFFFFu);
				const int y = (int)(int32_t)(ev[8] >> 32);
				const unsigned button = (unsigned)(ev[10] >> 32);
				/* [nativeX11MenusNXM834] REAL-WINDOW ROUTING: ev[4] is the
				 * window the server delivered the event to (XButtonEvent LP64:
				 * window@32, x,y@64/68 window-relative, state|button@80/84 —
				 * verified against Xlib.h on-host). Menu-window clicks resolve
				 * in MENU-WINDOW space through the pure ijim_menu_hit law —
				 * coordinates are window-relative, so NO cross-window hit-test
				 * math against the game surface exists at all (owner brief:
				 * "that whole class of bug disappears"). Game/stats-window
				 * clicks (or exposed top-level space) dismiss an open menu —
				 * real menu-bar behavior — or stay inert. */
				const unsigned long ev_win =
				    *reinterpret_cast<unsigned long *>(&ev[4]);
				if (chrome_native && ev_win == menu_win)
					nxm834_menu_button(button, x, y);
				else
					nxm834_dismiss_or_inert(ev_win);
			}
			else if (type == 6 /* MotionNotify */)
			{
				const int x = (int)(int32_t)(ev[8] & 0xFFFFFFFFu);
				const int y = (int)(int32_t)(ev[8] >> 32);
				const unsigned long ev_win =
				    *reinterpret_cast<unsigned long *>(&ev[4]);
				if (chrome_native && ev_win == menu_win)
					nxm834_menu_motion(x, y);
			}
			else if (type == 12 /* Expose */)
			{
				/* [nativeX11MenusNXM834] the chrome windows own their own
				 * expose streams: each repaint request marks its window dirty
				 * for the pump-thread core-X11 painter. */
				const unsigned long ev_win =
				    *reinterpret_cast<unsigned long *>(&ev[4]);
				if (ev_win == menu_win)
					menu_x_dirty = true;
				else if (ev_win == stats_win)
					stats_x_dirty = true;
			}
			else if (type == 22 /* ConfigureNotify */)
			{
				/* [nativeX11MenusNXM834] dispatch by the CONFIGURED window
				 * (XConfigureEvent LP64: event@32=ev[4], window@40=ev[5] —
				 * both window IDs, never geometry). We select StructureNotify
				 * only on the top-level, so in practice every configure that
				 * reaches us IS the top-level's; the child guard is the honest
				 * witness, not an assumption. */
				const unsigned long cfg_win =
				    *reinterpret_cast<unsigned long *>(&ev[5]);
				if (chrome_native && cfg_win != win)
				{
					fprintf(stderr,
					        "[nxm834-geom] stray ConfigureNotify win=0x%lx "
					        "(top=0x%lx) ignored class=host-chrome "
					        "NOT_GAME_CONTENT\n", cfg_win, win);
					fflush(stderr);
					continue;
				}
				/* [ownerUiRegressionFixOUR832] ROOT-CAUSE CURE — the OUM829
				 * ConfigureNotify parse was OFF BY ONE WORD and corrupted the
				 * swapchain extent on EVERY configure (which fires at MAP under
				 * XWayland/Weston): per the authoritative Xlib.h (verified on
				 * this host: deps_ares/prefix/usr/include/X11/Xlib.h:765-777)
				 * XConfigureEvent is  type@0 serial@8 send_event@16 display@24
				 * EVENT@32 window@40 x@48 y@52 width@56 height@60 — the OUM829
				 * comment missed the LEADING `Window event` field and read
				 * x,y from ev[5] (actually the window ID) and width,height from
				 * ev[6] (actually x,y = the window's POSITION). Result: every
				 * ConfigureNotify loaded the window's POSITION into width/
				 * height, resize=true recreated the swapchain AT THE POSITION
				 * SIZE, and the whole presentation geometry collapsed:
				 *   - the 640x480 canvas was squashed into a position-sized
				 *     swapchain => the owner's "copyright screen in a ~512x430
				 *     area with black borders" WAS their window's position, and
				 *     "text no longer looks right" was aspect distortion;
				 *   - the menu/strip bands drew at the corrupted scale => the
				 *     owner saw "no menu bar anywhere, no stats strip";
				 *   - drawn bands (swapchain space) vs hit bands (window space)
				 *     desynchronized => clicks landed wrong (with the
				 *     ButtonPress mask defect on top, clicks were 100% dead).
				 * Correct LP64 words: ev[6] = x|y<<32, ev[7] = width|height<<32
				 * (ev[4]=event, ev[5]=window — both window IDs, never geometry).
				 * XButtonEvent (ev[8]=x|y, ev[10]=state|button) and XKeyEvent
				 * (ev[10]=state|keycode) parses were re-verified against the
				 * same header and are CORRECT as shipped. */
				const int nx = (int)(int32_t)(ev[6] & 0xFFFFFFFFu);
				const int ny = (int)(int32_t)(ev[6] >> 32);
				const unsigned nw = (unsigned)(ev[7] & 0xFFFFFFFFu);
				const unsigned nh = (unsigned)(ev[7] >> 32);
				last_x = nx; last_y = ny;
				if (chrome_native)
				{
					/* [nativeX11MenusNXM834] the top-level was configured:
					 * reposition + resize ALL THREE children from the pure
					 * child-layout law (requirement 5) and let the GAME
					 * child's extent drive the swapchain recreate. The
					 * ev[6]/ev[7] parse above is the OUR832 off-by-one cure
					 * — x,y are the POSITION words, width,height the SIZE
					 * words; a child's configure never reaches here (guard
					 * above), so no child can ever mistake a position for a
					 * size. */
					top_w = nw; top_h = nh;
					g_nxm834_top_w.store(nw, std::memory_order_relaxed);
					g_nxm834_top_h.store(nh, std::memory_order_relaxed);
					nxm834_apply_layout();
				}
				else if (nw > 0u && nh > 0u && (nw != width || nh != height))
				{
					fprintf(stderr,
					        "[our832-geom] ConfigureNotify win=%ux%u (was %ux%u)"
					        " pos=(%d,%d) -> swapchain recreate law=ev[6]/ev[7] "
					        "NOT_GAME_CONTENT\n",
					        nw, nh, width, height, nx, ny);
					fflush(stderr);
					width = nw; height = nh;
					resize = true;           /* [oum829] Granite WSIPlatform
					                        * member: begin_frame() sees
					                        * should_resize() and recreates
					                        * the swapchain at the new extent */
					std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
					g_menu_dirty = true;     /* overlay re-fits new extent   */
				}
			}
		}
		/* ==== [nativeX11MenusNXM834] CHROME MAINTENANCE (pump thread owns
		 * ALL X ops — single-threaded X ownership, no cross-thread Xlib):
		 *  1. re-apply the child layout when the menu state changed the
		 *     dropdown depth (open/close INSETS the game window — the law's
		 *     dropdown-insets-game rule, now with a real resize),
		 *  2. repaint the menu window on its dirty/expose requests,
		 *  3. repaint the stats window at <=4 Hz from the SBP806 law,
		 *  4. witness any trapped async X error exactly once (never silent). */
		if (chrome_native)
		{
			nxm834_apply_layout();
			if (menu_x_dirty || g_menu_dirty)
				menu_x_paint();
			stats_x_paint();
			nxm834_x_err_witness();
		}
	}

	/* [oum829] KeyPress handler for the menu surface. Shift index selects
	 * the shifted keysym so typed paths get uppercase. Capture mode binds
	 * the pressed keysym to the armed action; the storage screen types into
	 * the path buffer; F11 toggles fullscreen; ESC closes/cancels and arms
	 * the release-gate so the XQueryKeymap ESC-quit cannot fire this key. */
	void menu_handle_key(unsigned keycode, unsigned state)
	{
		if (g_menu_active != 1 || !fn.keycode_to_keysym)
			return;
		const int shift_idx = (state & (1u << 0)) ? 1 : 0; /* ShiftMask */
		const unsigned long ks = fn.keycode_to_keysym(dpy, keycode, shift_idx);
		std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
		menu_load_cfg_locked();
		if (g_menu_ui.capture_act >= 0)
		{
			if (ks == 0xFF1Bu /* XK_Escape */)
			{
				g_menu_ui.capture_act = -1;
				g_menu_ui.esc_wait_release = 1;
			}
			else if (ks >= 0x20u)
			{
				g_menu_bind.b[g_menu_ui.capture_act].key_x11[0] = (int32_t)ks;
				menu_save_bindings_locked();
				g_menu_ui.capture_act = -1;
			}
			g_menu_dirty = true;
			return;
		}
		if (g_menu_ui.screen == IJIM_UI_STORAGE && g_menu_ui.path_edit)
		{
			if (ks == 0xFF08u /* BackSpace */)
			{
				size_t n = strlen(g_menu_ui.path_buf);
				if (n) g_menu_ui.path_buf[n - 1] = '\0';
			}
			else if (ks == 0xFF0Du /* Return */)
			{
				snprintf(g_menu_store.data_dir, sizeof g_menu_store.data_dir,
				         "%s", g_menu_ui.path_buf);
				menu_save_storage_locked();
				g_menu_ui.path_edit = 0;
			}
			else if (ks == 0xFF1Bu /* Escape */)
			{
				g_menu_ui.path_edit = 0;
				g_menu_ui.esc_wait_release = 1;
			}
			else if (ks >= 0x20u && ks < 0x7Fu &&
			         strlen(g_menu_ui.path_buf) < sizeof(g_menu_ui.path_buf) - 2u)
			{
				const size_t n = strlen(g_menu_ui.path_buf);
				g_menu_ui.path_buf[n] = (char)ks;
				g_menu_ui.path_buf[n + 1] = '\0';
			}
			g_menu_dirty = true;
			return;
		}
		if (ks == 0xFFBEu /* XK_F11 */)
		{
			ijim_rdp_be_menu_apply(IJIM_UIACT_FULLSCREEN);
			return;
		}
		if (ks == 0xFF1Bu /* Escape */ && g_menu_ui.screen != IJIM_UI_CLOSED)
		{
			g_menu_ui.screen = IJIM_UI_CLOSED;
			g_menu_ui.capture_act = -1;
			g_menu_ui.path_edit = 0;
			g_menu_ui.hover = -1;
			g_menu_ui.esc_wait_release = 1;
			g_menu_dirty = true;
		}
	}

	/* ==== [nativeX11MenusNXM834] REAL X11 CHROME-WINDOW METHODS =============
	 * OWNER DESIGN OVERRIDE 2026-12-04: the menu bar and stats bar are REAL
	 * child windows with their own XIDs, event streams and core-X11 drawing.
	 * The old top-level-space layout hit-test (menu_handle_button/motion with
	 * menu_layout_for over the swapchain extent) is RETIRED on this path:
	 * menu-window clicks arrive WINDOW-RELATIVE and resolve through the pure
	 * ijim_menu_hit / ijim_menu_hover_at menu-space laws — the whole class of
	 * cross-window hit-test math against the game surface is gone.
	 * DEFINITIONS live in the nxm834 section below render_worker_loop (they
	 * read the SBP806/WDI/FPB globals declared further down this TU, same
	 * forward-reference discipline as the sbp806 snapshot accessors). */
	bool chrome_native_x_windows() const override { return chrome_native; }
	bool nxm834_create_children(unsigned w, unsigned h,
	                            unsigned bar_h, unsigned strip_h);
	/* [nativeX11MenusHalogenNXM836] SERVER-SIDE tree + viewability verifier.
	 * Asserts, by XQueryTree + XGetWindowAttributes (never by our own book-
	 * keeping), that every intended chrome child is (a) enumerated under our
	 * top-level and (b) map_state == IsViewable(2); records the wrapping WM
	 * frame; prints a per-window identity line the independent python-xlib
	 * query_tree dump can be joined against line-for-line. `phase` labels the
	 * call site (post-map / first-present / recheck). Returns false AND sets
	 * g_note with a NXM836_X11_WINDOWS_INFEASIBLE reason on any shortfall. */
	bool nxm836_verify_tree(const char *phase, unsigned bar_h,
	                        unsigned strip_h);
	/* [nxm836] one-shot re-verification from the pump after the first real
	 * present, so "live" is asserted while frames are actually on screen. */
	void nxm836_first_present_recheck(void);
	ijim_xwin_child_layout nxm834_children_now(void);
	void nxm834_apply_layout(void);
	void nxm834_menu_button(unsigned button, int x, int y);
	void nxm834_menu_motion(int x, int y);
	void nxm834_dismiss_or_inert(unsigned long src_win);
	void menu_x_paint(void);
	void stats_x_paint(void);
	void nxm834_x_err_witness(void);
	void poll_pad(uint16_t *buttons, int8_t *sx, int8_t *sy) override
	{
		uint16_t b = 0u;
		int8_t x = 0, y = 0;
		if (dpy && fn.query_keymap && fn.keysym_to_keycode)
		{
			std::lock_guard<std::recursive_mutex> lk(x_mtx);
			char km[32] = {};
			fn.query_keymap(dpy, km);
			auto held = [&](unsigned long sym) -> bool {
				unsigned char kc = fn.keysym_to_keycode(dpy, sym);
				return kc != 0u && ((km[kc >> 3] & (1 << (kc & 7))) != 0);
			};
			/* [turboHotkeyTHK789] OWNER HOTKEY: F8 press-EDGE toggles TURBO
			 * (NOPACE+NOVSYNC equivalents live — see ijim_rdp_be.h law block).
			 * Edge, not level: poll_pad runs every ~<=20 ms pacing slice and
			 * a held-level check would machine-gun flips across one keystroke.
			 * XK_F8 == 0xFFC5 (keysymdef F1..F12 run 0xFFBE..0xFFC9; the
			 * dispatch brief's candidate 0xFFC0 is actually XK_F3 — corrected
			 * by receipt before binding). No collision with this map's keys
			 * (Esc/Return/space/jkz qewasd ,.;/ KP2468 Ctrl_L Shift_L) nor
			 * with the SDL-side pad scancodes. Like every other binding here
			 * this reads the SERVER keymap via XQueryKeymap, so it fires while
			 * our window exists regardless of focus — same declared idiom as
			 * the existing global Escape-quits rule, kept for symmetry. */
			{
				static const bool thk_dbg = getenv("IJIM_DBG_THK789_EDGES") != nullptr;
				const bool f8_now = held(0xFFC5u /* XK_F8 */);
				if (thk_dbg)
				{
					static unsigned s_poll_n = 0;
					if ((s_poll_n++ & 255u) == 0u)
						fprintf(stderr, "[thk789-dbg] poll heartbeat n=%u f8=%d\n",
						        s_poll_n, f8_now ? 1 : 0);
				}
				if (f8_now && !f8_down_prev)
					ijim_rdp_be_turbo_flip();
				if (f8_now != f8_down_prev && thk_dbg)
					fprintf(stderr, "[thk789-dbg] xlib f8 %s seen t_host=%lld\n",
					        f8_now ? "DOWN" : "UP  ",
					        (long long)(std::chrono::duration_cast<
					            std::chrono::milliseconds>(
					            std::chrono::steady_clock::now().time_since_epoch())
					            .count()));
				f8_down_prev = f8_now;
			}
			/* [oum829] ESC quit rides the XQueryKeymap level as before, but
			 * the menu law can OWN the escape key (menu open / capture armed /
			 * release-gate armed right after a menu-close) — then it must NOT
			 * quit. The release-gate clears the moment ESC is seen up. */
			if (held(0xFF1Bu /* XK_Escape */) && !ijim_rdp_be_menu_esc_suppressed())
				quit = true;
			if (!held(0xFF1Bu))
			{
				std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
				g_menu_ui.esc_wait_release = 0;
			}
			/* [oum829] The ten remappable core actions are driven by the
			 * live bindings table. The shipped defaults reproduce the
			 * historical hardcoded keysym map EXACTLY (see
			 * ijim_bindings_default), so a fresh install with no
			 * bindings.cfg is byte-identical to the pre-menu poll. C-buttons
			 * and the numpad keyboard-sim stick stay hardcoded below (the
			 * v1 remap set is A/B/Z/START/L/R/d-pad; full C-button +
			 * analog-curve remap is the declared next-lane spec). */
			{
				std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
				menu_load_cfg_locked();
				static const uint16_t act_bit[IJIM_ACT_COUNT] = {
					0x8000u, 0x4000u, 0x2000u, 0x1000u, 0x0020u,
					0x0010u, 0x0800u, 0x0400u, 0x0200u, 0x0100u,
					0x0008u, 0x0004u, 0x0002u, 0x0001u
				};
				/* [kbdUncond] UNCONDITIONAL split: 'w'/'a'/'s'/'d' bound
				 * to a D-action row contribute the STICK only (below),
				 * never the D-pad bit; arrows keep their D-bit via this
				 * loop (this poller never fed arrows to the stick). */
				for (int a = 0; a < IJIM_ACT_COUNT; a++)
				{
					const int32_t k0 = g_menu_bind.b[a].key_x11[0];
					const int32_t k1 = g_menu_bind.b[a].key_x11[1];
					if ((k0 != IJIM_BIND_NONE && held((unsigned long)k0) &&
					     !ijim_kbd_dir_skip_x11(a, k0)) ||
					    (k1 != IJIM_BIND_NONE && held((unsigned long)k1) &&
					     !ijim_kbd_dir_skip_x11(a, k1)))
						b |= act_bit[a];
				}
			}
			if (held(0xFFB6u /* KP_6 */) || held('d')) x = (int8_t)(x + 64);
			if (held(0xFFB4u /* KP_4 */) || held('a')) x = (int8_t)(x - 64);
			/* [kbdYFlip] wire Y FORWARD-positive (SD3; ares :408). */
			if (held(0xFFB8u /* KP_8 */) || held('w')) y = (int8_t)(y + 64);
			if (held(0xFFB2u /* KP_2 */) || held('s')) y = (int8_t)(y - 64);
		}
		if (buttons) *buttons = b;
		if (sx) *sx = x;
		if (sy) *sy = y;
	}
};

std::string XlibPlatform::g_note;   /* static member lives in this TU          */
long XlibPlatform::g_x_err_trap;    /* trapped async X protocol errors         */

#ifdef _WIN32
/* [perfRealtime] Native Windows Win32 Vulkan WSI platform (zero SDL2 dep,
 * zero GPU->CPU readback): presents paraLLEl-RDP's VkImage directly to an
 * RTX/Vulkan swapchain via VK_KHR_win32_surface + live Win32 keyboard input. */
struct IjimVkWin32SurfaceCreateInfo
{
	VkStructureType sType;
	const void *pNext;
	VkFlags flags;
	HINSTANCE hinstance;
	HWND hwnd;
};
typedef VkResult (VKAPI_PTR *PFN_vkCreateWin32SurfShim)(VkInstance,
                                                        const IjimVkWin32SurfaceCreateInfo *,
                                                        const VkAllocationCallbacks *,
                                                        VkSurfaceKHR *);

struct Win32Platform : PlatformBase
{
	HINSTANCE hinst = nullptr;
	HWND hwnd = nullptr;
	bool f8_down_prev = false;   /* [turboHotkeyTHK789] F8 edge state          */
	static std::string g_note;

	static LRESULT CALLBACK wnd_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
	{
		Win32Platform *self = reinterpret_cast<Win32Platform *>(GetWindowLongPtrA(h, GWLP_USERDATA));
		if (msg == WM_CLOSE || msg == WM_DESTROY)
		{
			if (self) self->quit = true;
			if (msg == WM_CLOSE) { DestroyWindow(h); return 0; }
			return 0;
		}
		if (msg == WM_SIZE && self)
		{
			unsigned nw = LOWORD(lp), nh = HIWORD(lp);
			if (nw > 0 && nh > 0) { self->width = nw; self->height = nh; }
		}
		return DefWindowProcA(h, msg, wp, lp);
	}

	~Win32Platform() override
	{
		if (hwnd)
		{
			SetWindowLongPtrA(hwnd, GWLP_USERDATA, 0);
			DestroyWindow(hwnd);
			hwnd = nullptr;
		}
	}

	bool open(unsigned w, unsigned h)
	{
		hinst = GetModuleHandleA(nullptr);
		static bool cls_reg = false;
		static const char cls_name[] = "IjimV2NativeVulkanWnd";
		if (!cls_reg)
		{
			WNDCLASSA wc = {};
			wc.lpfnWndProc = wnd_proc;
			wc.hInstance = hinst;
			wc.lpszClassName = cls_name;
			wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
			if (!RegisterClassA(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
			{
				g_note = "win32-wsi: RegisterClassA failed";
				return false;
			}
			cls_reg = true;
		}
		RECT rc = { 0, 0, (LONG)w, (LONG)h };
		DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE;
		AdjustWindowRect(&rc, style, FALSE);
		hwnd = CreateWindowExA(0, cls_name,
		                       "Indiana Jones and the Infernal Machine — Native Vulkan (perfRealtime)",
		                       style, CW_USEDEFAULT, CW_USEDEFAULT,
		                       rc.right - rc.left, rc.bottom - rc.top,
		                       nullptr, nullptr, hinst, nullptr);
		if (!hwnd)
		{
			g_note = "win32-wsi: CreateWindowExA failed";
			return false;
		}
		SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
		ShowWindow(hwnd, SW_SHOW);
		UpdateWindow(hwnd);
		width = w; height = h;
		return true;
	}

	std::vector<const char *> get_instance_extensions() override
	{
		static const char win32_ext[] = "VK_KHR_win32_surface";
		return { VK_KHR_SURFACE_EXTENSION_NAME, win32_ext };
	}

	VkSurfaceKHR create_surface(VkInstance instance, VkPhysicalDevice gpu) override
	{
		seen_gpu = gpu;
		seen_inst = instance;
		auto pfn = reinterpret_cast<PFN_vkCreateWin32SurfShim>(
				g_gipa(instance, "vkCreateWin32SurfaceKHR"));
		if (!pfn || !hwnd)
			return VK_NULL_HANDLE;
		IjimVkWin32SurfaceCreateInfo ci = {
			static_cast<VkStructureType>(1000009000), /* VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR */
			nullptr, 0, hinst, hwnd
		};
		VkSurfaceKHR surface = VK_NULL_HANDLE;
		if (pfn(instance, &ci, nullptr, &surface) != VK_SUCCESS)
			return VK_NULL_HANDLE;
		return surface;
	}

	/* [viTitleBarVTB783] Same owner-spec chrome on the native Windows sink
	 * (SetWindowTextA from user32, already a compile-time dep here). NOTE: not
	 * runtime-verified in this Linux lane — chrome-only blast radius by design. */
	void set_window_title(const char *t) override
	{
		if (hwnd && t)
			SetWindowTextA(hwnd, t);
	}

	void poll_input() override
	{
		MSG msg;
		while (hwnd && PeekMessageA(&msg, hwnd, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessageA(&msg);
		}
		if (hwnd && GetForegroundWindow() == hwnd && (GetAsyncKeyState(VK_ESCAPE) & 0x8000))
			quit = true;
	}

	void poll_pad(uint16_t *buttons, int8_t *sx, int8_t *sy) override
	{
		uint16_t b = 0u;
		int8_t x = 0, y = 0;
		if (hwnd && GetForegroundWindow() == hwnd)
		{
			auto held = [](int vk) -> bool { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
			/* [turboHotkeyTHK789] F8 press-edge TURBO toggle, symmetric to the
			 * Xlib binding above (VK_F8 == 0x77 winuser.h). GetForegroundWindow
			 * gate inherited from this platform's existing input law. Chrome-
			 * symmetric like VTB783's SetWindowTextA: compiles into the win tree,
			 * NOT runtime-verified from this Linux lane — declared untested. */
			{
				const bool f8_now = held(0x77 /* VK_F8 */);
				if (f8_now && !f8_down_prev)
					ijim_rdp_be_turbo_flip();
				f8_down_prev = f8_now;
			}
			if (held(VK_ESCAPE)) quit = true;
			if (held(VK_RETURN)) b |= 0x1000u; /* START */
			if (held(VK_SPACE) || held('J')) b |= 0x8000u; /* A */
			if (held('K') || held(VK_LCONTROL)) b |= 0x4000u; /* B */
			if (held(VK_LSHIFT) || held('Z')) b |= 0x2000u; /* Z */
			if (held('Q')) b |= 0x0020u; /* L */
			if (held('E')) b |= 0x0010u; /* R */
			/* [kbdUncond] UNCONDITIONAL split: WASD drive the STICK only
			 * (below), never these D-pad bits; arrows = D-bits only (this
			 * poller never fed arrows to the stick). Hardcoded rows here
			 * (no bindings loop on this platform), via the shared VK
			 * predicate. */
			if (held(VK_UP)    || (held('W') && !ijim_kbd_dir_skip_vk(IJIM_ACT_DUP,   'W'))) b |= 0x0800u;
			if (held(VK_DOWN)  || (held('S') && !ijim_kbd_dir_skip_vk(IJIM_ACT_DDOWN, 'S'))) b |= 0x0400u;
			if (held(VK_LEFT)  || (held('A') && !ijim_kbd_dir_skip_vk(IJIM_ACT_DLEFT, 'A'))) b |= 0x0200u;
			if (held(VK_RIGHT) || (held('D') && !ijim_kbd_dir_skip_vk(IJIM_ACT_DR,    'D'))) b |= 0x0100u;
			if (held(VK_OEM_1))      b |= 0x0008u; /* ; CU */
			if (held(VK_OEM_PERIOD)) b |= 0x0004u; /* . CD */
			if (held(VK_OEM_COMMA))  b |= 0x0002u; /* , CL */
			if (held(VK_OEM_2))      b |= 0x0001u; /* / CR */
			if (held(VK_NUMPAD6) || held('D')) x = (int8_t)(x + 64);
			if (held(VK_NUMPAD4) || held('A')) x = (int8_t)(x - 64);
			/* [kbdYFlip] wire Y FORWARD-positive (SD3; ares :408). */
			if (held(VK_NUMPAD8) || held('W')) y = (int8_t)(y + 64);
			if (held(VK_NUMPAD2) || held('S')) y = (int8_t)(y - 64);
		}
		if (buttons) *buttons = b;
		if (sx) *sx = x;
		if (sy) *sy = y;
	}
};

std::string Win32Platform::g_note;
#endif /* _WIN32 */

} /* anonymous namespace */

/* ------------------------------------------------------------------- state */
namespace {

/* [wra596 WR-F1 -> sdp673A PROMOTED] WEAVE-MATCHED SCANOUT COMPOSITE IS THE
 * SHIPPED DEFAULT (owner directive 2026-12-01: promote measured-closer-to-Ares
 * postures out of opt-in sentinels into shipped behavior).
 *
 * HISTORY. wra596 originally armed this posture ONLY leg-scoped via env after
 * owner ruling 2026-11-30 (docs/governance/presentationPostureAdjudication_2026-11-30.md):
 * copyrightEraBandCEBA592 had measured our captures as single-parity combs with
 * permanently empty even raster rows while every golden oracle field from f61
 * onward is full-height both-parities-lit — a HOST presentation-policy gap in
 * RDP::ScanoutOptions (pinned member defaults blend_previous_frame=false /
 * persist_frame_on_invalid_input=false vs BOTH TRUE in the harness that produced
 * the gold corpus: ares HEADLESS main.cpp:465 weave ON -> vulkan.cpp:181;
 * vulkan.cpp:176 persist=true unconditional). That ruling deferred the shipped
 * flip pending a separate decision; the December measurement campaign settled it:
 * WPI657 proved ignition authenticity (carry-forward xfer=1.000, adj-row MAD 5.17
 * near gold's 6.31, dup-fracs at noise floor) and structural equality to the GOLD
 * signature (dead_row_fraction 0.0125 == gold vi_native 0.0125); STP664 leg5
 * paired MAE median 13.7484 -> 10.6657 (-22%) with both-lit 39/40 under real
 * ring-driven content; PLR666 PLR-C adopted WEAVE_ARMED x RING_RELEASED as the
 * appearance-scoring posture on those numbers. The sentinel read is DELETED here:
 * no compat shim, no env fallback. Posture truth rides the per-frame VI_FILTERS
 * witness line, which reads the ACTUAL struct members (WRA-8 law keeps it truthful).
 * Do NOT reintroduce a knob or re-pin these two members without retiring/amending
 * tests/test_win_rdp_arm_posture_wra596.c WRA-7 first — that cell pins the OLD
 * sentinel shape and its retirement is orchestrator-owned. */

enum Sink { SINK_NONE = 0, SINK_PNG, SINK_WSI };

struct BackendState
{
	Sink sink = SINK_NONE;
	std::unique_ptr<Vulkan::WSI> wsi;
#ifdef _WIN32
	/* [wra596 hunk A] PNG-sink device provider WITHOUT WSI. NVIDIA's
	 * Windows driver does not implement VK_EXT_headless_surface (measured
	 * vkCreateInstance VK_ERROR_EXTENSION_NOT_PRESENT = -7, and the entry
	 * point itself resolves NULL — docs/winWsiProbeWWSP587 §1), while
	 * offscreen render->readback with ZERO instance and ZERO device
	 * extensions is PROVEN on that same driver (§3, bad_pixels=0/4096).
	 * Granite's Context is the door that needs no surface:
	 * init_instance_and_device() passes VK_NULL_HANDLE for gpu AND surface
	 * (Granite/vulkan/context.cpp:186-195) and its queue selection applies
	 * the present-support law only when a surface exists (context.cpp:996-
	 * 1001). POSIX builds never compile this member; every Linux pin is
	 * byte-safe by construction. */
	Vulkan::ContextHandle ctx;
	Vulkan::DeviceHandle dev;
#endif
	std::shared_ptr<PlatformBase> platform;   /* outlives WSI teardown order care */
	std::unique_ptr<RDP::CommandProcessor> processor;
	std::string device_name;                  /* from VkPhysicalDeviceProperties */
	std::string note;                         /* last named-refusal detail       */
	std::string reg_manifest;                 /* [cs37] last install decision    */
	char png_dir[512] = "";
	/* [sg116 concern#3 hygiene] Organic artifact must not masquerade as smoke
	 * output: the organic seam sets its own prefix (disclosed via setter);
	 * the historical constant remains the DEFAULT so smoke-era legs are
	 * unaffected until someone opts in. */
	char name_prefix[33] = "rl21smoke";
	std::string name_provenance;      /* who authorized the current prefix     */
	/* [sg116 concern#1] honest content qualifier for THIS leg's acceptance test;
	 * read beside (never instead of) images_produced. */
	std::string sg_content_token = "NOT_APPLICABLE(no_scanout_attempted_yet)";
	/* [sg116 concern#2] Caller-REPORTED observation inputs: guest-authored DL
	 * SETCIMG words and caller-derived candidate written spans (from the
	 * organic seam's own WIN-DERIVE walk). The backend masks addresses with
	 * &0xFFFFFF here ONLY because that is the pinned upstream framebuffer
	 * addressing law (see [R9] disclosure in arm_common) -- it NEVER
	 * substitutes, offset-pokes, or re-anchors any address to force an
	 * intersection. Reconciliation outcome is a printed fact, nothing else. */
	std::vector<uint32_t> sg_written_bases;   /* masked SETCIMG class points    */
	struct SgRegion { uint32_t pa_masked; uint32_t len_bytes; };
	std::vector<SgRegion> sg_regions;         /* masked candidate spans         */
#if defined(IJIM_SP140_SCANOUTPROV)
	/* [sp140] PULL QUERY for CALLER-MEASURED device-writer statistics (see
	 * ijim_rdp_be.h): the composition root owns the exhaustive pre-feed vs
	 * timeline-synced post-feed byte-diff, we own the sampled-window geometry,
	 * and each side computes only what it has authority over. No span list is
	 * copied, so no cap can silently under-count an intersection. Read-only by
	 * construction -- the answers reach emissions and the ledger ONLY. */
	ijim_rdp_be_written_probe sp_probe = nullptr;
	void *sp_probe_ctx = nullptr;
	std::string sp_probe_prov;                /* who measured, verbatim         */
	/* Provenance label of the NEXT scanout attempt (composition root owns the
	 * panel-current question; we only echo it verbatim). */
	unsigned sp_capture_ordinal = 0;          /* 0 == caller did not say        */
	int sp_panel_current = -1;                /* -1 UNKNOWN / 0 no / 1 yes      */
	std::string sp_capture_prov;              /* verbatim provenance text       */
#if defined(IJIM_VI146_TIEDSCANOUT)
	/* [vi146] Guest-latch-event binding of the NEXT attempt (consume-once, same
	 * discipline as the three fields above). guest_tick arrives ALREADY derived
	 * from the simulated scheduling clock by the composition root (witness
	 * frame * IJIM_TICKS_PER_VI_FRAME); this module never reads a clock here and
	 * NEVER authors a tick itself. vi146_guest_tick < 0 => print UNKNOWN. */
	long long vi146_guest_tick = -1;          /* -1 == UNKNOWN(this attempt)     */
	std::string vi146_tick_source;            /* verbatim derivation law text   */
#endif
#endif
	uint32_t last_dpc_current = 0;
	unsigned last_w = 0, last_h = 0;
	bool in_frame = false;                    /* begin/end_frame pairing guard  */
	/* [bracketResumeBRK565] PENDING-BRACKET RESUME state — the DP FETCH-STATE
	 * MIRROR. Retail law (Ares n64/rdp/io.cpp:78-86 + trace ares_tri_f860
	 * iter=926): a DPC_END window that ends mid-command does NOT abandon that
	 * command; the DP's fetch position sits INSIDE the bracket and the next
	 * forward DPC_END write makes it RESUME the same bracket. Our command-
	 * framed walker has no byte-fetch state, so the equivalent is: remember
	 * the base of the command that TAIL-TRUNCATION refused, and when a later
	 * walk is a forward extension of that halted window (start lands strictly
	 * inside the pending bracket AND end advances past the halted window),
	 * walk from the COMMAND BASE instead — enqueueing the whole command from
	 * its real header exactly once (its words were NEVER partially enqueued:
	 * the halted walk refuses whole commands, so resume cannot duplicate).
	 * Per-ARM state (lives in BackendState, cleared at reset_state): this is
	 * DP fetch state, not the process-lifetime honesty ledger — a re-armed
	 * cold DP has nothing pending. Redirect NEVER fires for a walk start at
	 * or before the command base (a guest START re-kick of the whole list
	 * must re-walk the whole window like the retail 159-pair poll loop) nor
	 * when end fails to advance the halted window. A start mid-command with
	 * NO matching pending still gets the pre-existing honest halt — never a
	 * silently mis-framed garbage enqueue.
	 * [walkMonotonicCureWMCA602 S1/S2 AMENDMENT, 2026-11-30]: the RESUME
	 * action above ("walk from the COMMAND BASE") is RETIRED. Lane
	 * dlistFramingAutopsyDLFA598 proved on fresh boots that rewinding the
	 * tiling base behind its own request start (-0x78 measured) re-tiles
	 * THROUGH LIVE PIXEL DATA and re-phases every downstream boundary —
	 * the proximate cause of the f856 anchor SetColorImage misframe
	 * (docs/dlistFramingAutopsyDLFA598_impl_2026-11-30.md §DF-B2/§DF-C1).
	 * The reference carries NO such state: ~/git_repos/ares/ares/n64/vulkan/
	 * vulkan.cpp:82-148 Vulkan::render() (READ-ONLY cite) fetches each word
	 * ONCE into a persistent buffer, decodes strictly forward, keeps the
	 * trailing PARTIAL COMMAND queued across calls (:126-129 "keep data
	 * around for next processing call"), and clamps current=end (:128) —
	 * monotonic; rewind-rephase is structurally unrepresentable there.
	 * Our lawful equivalent is carried IN THIS STRUCTURE: the ALREADY-
	 * FETCHED head words of the refused command plus its framed length; a
	 * forward extension TOPS UP the queue from newly visible memory and
	 * enqueues the whole command exactly once at its true base WITHOUT ever
	 * pointing the walker below the request start. */
	struct PendingTail {
		bool     valid = false;
		uint32_t cmd_base = 0;    /* normalized base of the refused command   */
		uint32_t window_end = 0;  /* span end of the walk that halted there;
		                           * [wmca602] also the EXCLUSIVE end address
		                           * covered by `words` (invariant: words
		                           * holds verbatim values for EVERY byte
		                           * range [cmd_base,window_end) at 4B step) */
		unsigned op6 = 0;         /* [wmca602] dispatch key framed at halt    */
		unsigned nwords_total = 0;/* [wmca602] full frame per DP length law   */
		std::vector<uint32_t> words; /* [wmca602 S2] sticky partial-command
		                              * queue (Ares render() persistent-buffer
		                              * analogue; captured AT HALT TIME so a
		                              * later heap rewrite under the bracket
		                              * cannot leak into the command)       */
	} pending_tail;
	/* Last-walk resume disclosure (consumers + selftests read this beside the
	 * stopLoudVH389 per-walk verdict; reset at each walk ENTRY). */
	uint32_t last_walk_base = 0;
	bool     last_walk_resumed = false;
	/* [feedI -> perfRealtime] UNIFIED ZERO-COPY RDRAM:
	 * Because mem_fast.h stores m->phys in host-native 32-bit word order (XOR-3
	 * byte / XOR-2 half), g_src_mem->phys IS already in paraLLEl-RDP's exact
	 * native RDRAM layout. CommandProcessor binds g_src_mem->phys directly
	 * (matching ares/n64/vulkan/vulkan.cpp:54): zero 8 MiB mirror allocation,
	 * zero 8 MiB bswap copies, zero 8 MiB writeback scans, and zero per-bracket
	 * signal_timeline() stalls. */
	uint32_t *rd_view = nullptr;              /* non-owning alias to g_src_mem->phys */
	uint32_t *rd_snap = nullptr;              /* unused in unified zero-copy mode    */
	bool     rd_view_owned = false;           /* false => never free rd_view         */
	uint64_t rd_words = 0;                    /* word count of RDRAM                 */
	bool     rd_gpu_pending = false;          /* explicit signal_completion pending  */
	bool     in_dpc_batch = false;            /* [fastDefaultGuardbind] batch scope  */
	bool     batch_in_synced = false;         /* rd_view_in() done for current batch */
	uint64_t rd_propagated_words = 0;         /* legacy counter (0 in unified mode)  */
	RDP::VIScanoutBuffer scanout_buf[2];      /* persistent async scanout staging    */
	unsigned scanout_slot = 0;                /* slot index                          */
	bool     fast_interactive = false;        /* skip per-field hist/stderr in play  */
	/* [perfRealtime] Dedicated async render worker for fast_interactive mode:
	 * overlaps scanout_async_buffer + fence wait + begin_frame_context 100%
	 * with the next field's guest CPU execution. Main thread always waits for
	 * !render_busy before touching st.processor or presenting via SDL. */
	std::thread             render_thr;
	std::mutex              render_mtx;
	std::condition_variable render_cv;
	bool                    render_stop = false;
	std::atomic<bool>       render_busy{false};
	unsigned                job_frame_index = 0;
	RDP::ScanoutOptions     job_opts{};
	int                     fpb_job_parity = -1; /* [fieldPresentBobFPB786] armed
	                                              * fresh-row parity for the async
	                                              * PNG worker's bob pass; -1 = off */
	int                     wdi_job_weave_png = 0;/* [wdi791] 1 => async PNG
	                                              * worker weaves from its retained
	                                              * prior-field buffer (paired)  */
	int                     wdi_job_weave_wsi = 0;/* [wdi791] 1 => fast-WSI worker
	                                              * weaves from its retained prior-
	                                              * field ImageHandle (paired)    */
	std::vector<uint8_t>    ready_rgba;
	unsigned                ready_w = 0, ready_h = 0, ready_frame = 0;
	bool                    ready_valid = false;
	/* [wslFastRealtime] SINK_WSI display-presentation coalescing state
	 * (strictly host-side display presentation in fast_interactive WSI mode;
	 * zero guest-clock/RDRAM/DPC-feed effect). */
	uint64_t                wsi_dpc_seq = 0;
	uint64_t                wsi_last_present_dpc_seq = 0;
	uint64_t                wsi_last_present_ns = 0;
	uint32_t                wsi_last_present_ctrl = 0;
	uint32_t                wsi_last_present_orig = 0;
	uint32_t                wsi_last_present_width = 0;
	bool                    wsi_has_presented = false;
	uint64_t                wsi_prev_scanout_dpc_seq = 0;
	bool                    wsi_dpc_dirty_since_wait = false;
	unsigned                wsi_idle_dpc_fields = 0;
	std::vector<uint32_t>   trunc_scratch;    /* reused across dpc_range_impl */
	std::vector<uint32_t>   dpc_batch_words;  /* [wsl3dUltra] packed batch buf */
	int                     wsi_job_fpb_armed = 0;
	int                     wsi_job_fpb_p = -1;
	bool                    wsi_job_pending_note = false;
	unsigned                wsi_job_done_frame = 0;
	uint32_t                wsi_job_w = 0;
	uint32_t                wsi_job_h = 0;
	/* [feedI END] */
} st;

	/* [perfRealtime] Note: fast_interactive render worker runs on one thread. */

/* ---------------------------------------------------------------------------
 * [viTitleBarVTB783] PRESENTATION-RATE TITLE-BAR CHROME (owner feature request
 * 2026-12-03, format amended same morning to "<name> | <NN.N> VI/s | f<frame>").
 * Counts COMPLETED swapchain presentations only: called exactly once per
 * displayed field at each scanout_common site that finalizes with
 * st.wsi->end_frame() (fast-interactive WSI branch AND plain WSI tail).
 * Rate estimator: presentation intervals closed inside a wall window of at
 * least 500 ms => title pushes are inherently <= 2 Hz (XStoreName etiquette);
 * the closing present re-anchors the next window so no interval is counted
 * twice or dropped. Segment 3 prints the SAME counter the owner-visible
 * "[play566] FIELD f=" lines print (scanout_common's frame_index operand),
 * not this lane's own tally.
 * SIMULATED-CLOCK LAW: host wall-clock decorates HOST chrome text ONLY. It
 * feeds no guest cell, no pacing decision, no simulation input; the hook runs
 * strictly AFTER the present and its result gates nothing (fire-and-forget).
 * Timed with std::chrono::steady_clock per the G-CLOCK-PURE lexical law of
 * this file (:131) — monotonic semantics identical to CLOCK_MONOTONIC.
 * Headless legs (IJIM_WINDOW=null / SINK_PNG / HeadlessPlatform): sink guard
 * makes every call an early return touching nothing; zero stdout/stderr by
 * construction, so XNORM streams cannot move. */
static uint64_t g_vtb783_anchor_ns = 0;   /* first present of open window      */
static unsigned g_vtb783_seen = 0;        /* presents in window incl. anchor    */

static inline uint64_t vtb783_now_ns(void)
{
	return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
	    std::chrono::steady_clock::now().time_since_epoch()).count());
}

static void vtb783_note_presented_field(unsigned frame_index)
{
	if (st.sink != SINK_WSI || !st.platform)
		return;                                /* headless: zero work            */
	const uint64_t now = vtb783_now_ns();
	if (g_vtb783_seen == 0)                    /* window opens on first present  */
	{
		g_vtb783_anchor_ns = now;
		g_vtb783_seen = 1;
		return;
	}
	g_vtb783_seen++;
	const uint64_t elapsed = now - g_vtb783_anchor_ns;
	if (elapsed < 500000000ull)                /* keep measuring until >= 0.5 s  */
		return;
	/* [ownerMenuUiOUM829] OWNER DIRECTIVE 2026-12-04: the title bar shows
	 * ONLY the game title. The "<name> | NN.N VI/s | f<frame>" decoration
	 * this ticker used to push is RETIRED — the window already carries the
	 * exact base title from birth (set_window_title(ijim_base_window_title)
	 * in XlibPlatform::open / the SDL caption), so the rate/frame segments
	 * are simply no longer pushed. The rate estimator above stays as the
	 * honest measurement it always was (still consumed by nothing on the
	 * title path; the SBP806 strip remains the live stats surface). */
	(void)frame_index;
	g_vtb783_anchor_ns = now;                  /* this present starts next window */
	g_vtb783_seen = 1;
}

ijim_mem_t *g_src_mem = nullptr;             /* accessor-sourced guest bytes    */
/* ---- [yra760ABLATE STATE] (lane yieldResumeAlignYRA760; declared here so
 * BOTH rd_view_in()'s upload hook and the CommandProcessor bind site below
 * can reach it; vendored code untouched — pure OUR glue). MODES: presence-any
 * = FULL ABLATION (frozen boot snapshot bound; stale GPU reads DECLARED cost);
 * value "ro" = READ-PASSTHROUGH (bound shadow re-uploaded from LIVE guest phys
 * at every adapter-entry bracket via rd_view_in(), so renderer READS see fresh
 * game bytes while renderer WRITES land only in the shadow and can never reach
 * guest RAM — isolates the write channel from the frozen-read confound; note
 * legitimate device->guest raster propagation is ALSO severed in both modes by
 * design, which is exactly what stands convicted if drift stays gone).      */
static std::vector<uint8_t> yra_abl_shadow;
static uint8_t *yra_abl_bind = nullptr;            /* non-null => armed        */
static bool      yra_abl_ro  = false;              /* true => live uploads     */
static uint64_t  yra_abl_uploads = 0ull;
/* ---- [rdplg760] RENDER-DESTINATION LOW-BAND GUARD (P-A cure attempt) -----
 * Lane yieldResumeAlignYRA760; owner-promoted 2026-12-02 to ARMED-BY-DEFAULT
 * (kill-switch IJIM_DBG_YRA760_NO_GUARDBIND presence = off; legacy opt-in var
 * IJIM_DBG_YRA760_GUARDBIND retained as a no-op-compatible explicit request).
 * Mechanism under investigation (convicted by ablation captures ABL + RO per
 * orchestrator adjudication): paraLLEl-RDP pixel writes reaching guest OS/scheduler
 * cells through the direct RDRAM binding. The fbf729 DERIVED-TARGET LAW block
 * proves setter-BASE validation alone cannot prove safety (raster index wraps
 * the whole arena), so this guard has TWO tiers over two DIFFERENT observation
 * points:
 *   Tier 1 (funnel): refuse-to-feed SetColorImage(0x3f)/SetMaskImage(0x3e)
 *          setters whose masked base lands below the legal-FB floor — exact
 *          precedent shape of pw_oor_should_drop above (which covers only the
 *          ABOVE-arena side and stays sentinel-separate).
 *   Tier 2 (guarded bind): binds the processor to a shadow (as in ro mode),
 *          re-uploads LIVE phys at every rd_view_in() bracket, and after each
 *          quiesce diffs shadow-vs-last-upload (= exactly what the DEVICE wrote,
 *          post-composition, post-wrap -- the final destination words); all
 *          diffed words are copied back into guest phys EXCEPT those whose PA
 *          falls inside the forbidden low band, which are REFUSED with named
 *          rows. This is selective restoration of the write channel, i.e. an
 *          ablation superset that keeps legitimate pixel traffic alive.
 * cs37[R9] law (block above pw_oor_should_drop): address-validation compiled
 * INTO THIS BOUNDARY requires owner approval -> OWNER APPROVAL RECEIVED AND
 * SATISFIED (orchAdjudicationPacket_2026-12-02 Decision item 1, verbatim:
 * "Promote GUARDBIND to default-on.", 2026-12-02). Both tiers are now COMPILED
 * IN AND ARMED BY DEFAULT with no env set; the sole way to disarm is the named
 * kill-switch IJIM_DBG_YRA760_NO_GUARDBIND (presence), whose activation prints
 * an unmistakable KILL-SWITCH banner so posture is readable from any log.
 * Behavioral efficacy was certified pre-promotion on combo lineage dd76f79a
 * (H2 full-posture crossing + organic-cap census leg, AMENDMENT-15).
 * FORBIDDEN BAND evidence (family rule, NOT victim-cell special-casing):
 *   [0, RDPLG_LOW_OS_HI=0x100000) holds the retail kernel/static segments — our
 *   matched corpus fixes __osRunningThread et al. at PA 0x47xxx (rom_build/
 *   include/variables.h names); measured framebuffer floors across EVERY capture
 *   of this wall sit at PA >= 0x62xxxx, and any plausible FB/z extent (>= ~600
 *   KiB at hwidth 1024) cannot fit between the static end (~0x49xxx+) and 1 MiB.
 *   A renderer destination below 1 MiB is therefore pathological BY MEASUREMENT
 *   in this game, whatever lives there. Above-arena addresses stay pwW568's beat
 *   (+ fcl740 arena remask normalizes feed words anyway).                          */
#define RDPLG_LOW_OS_HI 0x00100000u
/* Capture-E discriminator window (orchestrator-greenlit): PA span covering the
 * phantom-setter cell pair cmd_va=0x40671860/−4 plus ONE page margin each side
 * so neighbor-page planting cannot hide at an edge. Declared coverage:
 * [RDPLG_DLW_LO,RDPLG_DLW_HI) = [0x00671400,0x00671D00) == 2304 B.           */
#define RDPLG_DLW_LO 0x00671400u
#define RDPLG_DLW_HI 0x00671D00u
static bool      yra_gb_mode = false;              /* tier2 guarded-bind armed */
static std::vector<uint8_t> yra_gb_base;           /* bytes as last uploaded   */
static uint64_t  yra_gb_applied = 0ull, yra_gb_refused = 0ull, yra_gb_rows = 0ull;
static uint64_t  rdplg_dlw_applied = 0ull, rdplg_dlw_rows = 0ull;
static uint64_t  rdplg_first_bad_gen = 0ull;       /* upload-gen of 1st drop   */
/* ---- [rdplg760 SPAN VALIDATOR] destination-membership legality (cure seat)
 * Orchestrator-endorsed design: test EVERY device-composed word against the
 * union of spans composed from OUR OWN latch shadow of the setter/scissor
 * commands the same funnel feeds to the vendored device -- catches wrong-base
 * AND wrong-width overruns alike because legitimacy is judged on destinations,
 * not composition terms. Extents are deliberately OVER-APPROXIMATED (worst-case
 * 4 B/px, scissor field order made irrelevant by max(), x2 slack): false POSI-
 * TIVES (refusing legitimate traffic) are the expensive error class here, and
 * every refusal still prints its full live latch set so capture F reads the
 * composition truth for free. Band floor stays as BACKSTOP with precedence:
 * sub-band words refuse even if somehow inside a span => zero regression vs
 * captures D/E at scheduler cells; only mid-band outcomes change (the A/B).   */
/* [dgl775GEOM] The two descriptor fields the PINNED vendored device itself
 * decodes from an image setter (rdp_device.cpp@bcaf0a7bb2 op_set_color_image
 * :421-426: fmt=(w0>>21)&7, size=(w0>>19)&3, pitch_px=(w0&1023)+1) are latched
 * alongside the base. Legitimate raster destinations are bounded by the buffer
 * the SETTER declared, so the validator must know them; fcl740_feed_words keeps
 * words[0] verbatim through normalization, so these facts reach the device and
 * this shadow from the SAME guest-authored bytes.                     */
struct RdplgImg { bool valid; uint32_t addr; unsigned pitch_px; unsigned px_bits; };
static RdplgImg  rdplg_latch[2];                   /* 0=color(0x3f) 1=zmask   */
static RdplgImg  rdplg_batch_hist[32];             /* earlier targets in batch*/
static unsigned  rdplg_batch_nhist = 0u;
static uint64_t  yra_gb_refused_pages[32];         /* 2048-bit 4KiB page mask */
static struct { bool valid; unsigned lo_px, hi_rows; } rdplg_scis;
static uint64_t  rdplg_ovl_both = 0ull, rdplg_band_only_would = 0ull,
                 rdplg_spanonly = 0ull;
/* Locked-sequence parcels (AMENDMENT-13/14 adjudication): (a) SPECIAL-family
 * programming (Special_Full/Special_Load op6 0x1F/0x1E family) can legally
 * establish render targets through register-array paths my taps do NOT model
 * => any sighting flips SPAN UNCERTAINTY (membership fail-open) until a DIRECT
 * image setter re-establishes known spans -- refuse-on-empty would fabricate
 * legality knowledge we demonstrably lack. (b) LATCH-PENDING self-witness: the
 * FIRST applied word taken under each fail-open reason prints one row (fleet
 * clause), so bounded-price survival is always witnessed, never silent.
 * (c) TOPBYTE CENSUS: masked-op class matches (&0x3f) recorded by FULL top
 * byte (disclosed FE/FF-vs-BE/BF collision) so capture G decides the full-byte
 * decode from data instead of my guessing opcode tables blind.               */
static bool      rdplg_unprog = false;
static uint64_t  rdplg_unprog_events = 0ull, rdplg_failopen_empty = 0ull,
                 rdplg_failopen_spec = 0ull;
static int       rdplg_pending_printed[2];           /* per reason            */
struct RdplgTb { uint32_t topbyte; uint64_t n; };
static struct RdplgTb rdplg_census[8]; static unsigned rdplg_ncens;
static void rdplg_census_note(uint32_t tb)
{
	for (unsigned i = 0; i < rdplg_ncens; i++)
		if (rdplg_census[i].topbyte == tb) { rdplg_census[i].n++; return; }
	if (rdplg_ncens < 8u) { rdplg_census[rdplg_ncens].topbyte = tb;
	                        rdplg_census[rdplg_ncens].n = 1ull;
	                        rdplg_ncens++; }
}
/* ---- [dgl775GEOM BEGIN] REAL DISPLAY-BUFFER GEOMETRY LATCH ----------------
 * RETIRES the scis_valid==0 blind fallback (RDPLG_DEF_EXT_BYTES, constant 1 MiB
 * past every latched base), which BDR773 certified as LEGALIZING out-of-
 * allocation device paint (PHDL lands from gen=5, SLAB contamination at gens
 * 767-769, all under scis_valid=0; DL heap only 0x48000 past a latched color
 * base -- "no constant clamp separates legal from poison", docs/
 * babylonDepthsRideBDR773_addendum). Two compounding defects closed together:
 * (1) MIS-TAPPED SCISSOR: our SetScissor tap tested op6 0x17 ("std RDP top
 * byte 0xD7" comment), but THIS feed's command space is macro-byte>>2 and this
 * title's GBI vocabulary fixes scissor at 0xED (&0x3F = 0x2D -- in-tree law
 * table src/app/main.c:25357 {0xed,"G_SETSCISSOR_RECT"}, retired-alias history
 * :25368-25372 proving 0xF7 is FillColor NOT scissor; corroborated by pinned
 * vendored dispatch rdp_device.cpp@bcaf0a7bb2 funcs[64], set_scissor slot 0x2D,
 * same enum line 4695 of THIS file already uses for SyncFull 0x29). Consequence:
 * rdplg_scis.valid was FALSE for the WHOLE boot and EVERY guardbind apply rode
 * the 1 MiB fallback -- the mechanistic explanation of the BDR census.
 * (2) NO TRUE EXTENT existed per latched image. Each setter itself programs the
 * buffer pitch (pinned op_set_color_image :421-426 size=(w0>>19)&3,
 * pitch_px=(w0&1023)+1; fcl740_feed_words passes words[0] VERBATIM so device and
 * this shadow read identical guest-authored bytes), and the VI geometry frame
 * (origin/width/control/v_video) was already cs37-witness-proven and installed
 * VERBATIM into the device each scanout -- both facts now reach the validator.
 * Extent law: reachable_bytes(base) = (lines_budget-1)*pitch_b + x_bound_b +
 * one page slop, lines_budget = proven VI vertical span (+declared blanking
 * slop; disclosed constant 664 before any v-video latch), x_bound bounded by
 * decoded scissor hi when latched else full row. The existing arena-wrap idiom
 * stays because it reproduces the vendored shader law PA_index=
 * (base+y*pitch+x)&(arena_pow2_mask) exactly (shaders/memory_interfacing.h
 * @bcaf0a7bb2 :42-44, cited by fcl740 below). Hardware-truth cites (READ-ONLY,
 * nothing copied): Ares n64/vi/io.cpp control bits(0,1)=pixel depth, origin
 * bits(0,23), width bits(0,11); n64/vi/vi.cpp refresh() address=dramAddress+
 * row*width*bpp (depth 2->2B, 3->4B); parallel-rdp video_interface.cpp@1cecd04
 * :186/:194 VV decode v_start=(w>>16)&0x3ff, v_end=w&0x3ff. NOTE (P3/P4 gate):
 * enabling a CORRECTLY decoded fullscreen scissor under the OLD worst-case law
 * ((lo_px+1)*4*(hi_rows+1)*2) would evaluate >= ~2.9 MB -> arena clamp -> FULL-
 * ARENA fail-open, strictly worse than the fallback being retired; therefore
 * tap-fix and extent-law ship atomically.                                     */
struct DglFbGeom { bool valid; uint32_t origin_pa; unsigned width_px;
                   unsigned bpp_bytes; unsigned v_span_lines; };
static DglFbGeom dgl_geom;                          /* last VERBATIM install    */
static uint64_t  dgl_vi_installs = 0ull;            /* success-path installs    */
#define DGL_LINES_SLOP     64u       /* declared blanking/allocation-headroom   */
#define DGL_LINES_UNPROVEN 664u      /* budget when V_V_VIDEO never latched     */
#define DGL_EXT_SLOP_BYTES 4096ull   /* one page of declared headroom           */
#define DGL_SCIS_CAP       2048u     /* sane ceiling on decoded scissor extents */
/* [dgl775CENSUS] FULL accepted-command top-byte histogram (always-on family
 * census; capacity-bounded like its setter-only predecessor, which stays byte-
 * for-byte intact for offline joiners). Overflow is COUNTED, never silent. This
 * instrument certifies WHICH command mix actually flows: the BDR-era table
 * recorded only op6 {0x3E,0x3F} classes, so scissor bytes were invisible to it
 * BY DESIGN and the mis-tap could not self-report.                            */
#define DGL_CENSUS_CAP 96u
static struct { uint32_t tb; uint64_t n; } dgl_cens[DGL_CENSUS_CAP];
static unsigned dgl_cens_n = 0u; static uint64_t dgl_cens_overflow = 0ull;
static inline void dgl_census_note(uint32_t tb)
{
	for (unsigned i = 0; i < dgl_cens_n; i++)
		if (dgl_cens[i].tb == tb) { dgl_cens[i].n++; return; }
	if (dgl_cens_n < DGL_CENSUS_CAP)
	{ dgl_cens[dgl_cens_n].tb = tb; dgl_cens[dgl_cens_n].n = 1ull; dgl_cens_n++; }
	else dgl_cens_overflow++;
}
/* fwd: defined with the fcl740 normalization law block further down.         */
static inline uint32_t fcl740_hw_image_addr(uint32_t w1);
static inline bool fcl740_is_image_setter(unsigned op6);
static inline uint64_t fcl740_rdram_mask(void);
static int rdplg_armed(void);                      /* fwd: tier1 memoization   */
/* VI geometry latch: called ONLY on install_latched_vi_registers SUCCESS, where
 * every word below has already passed the cs37 witness gate and went into the
 * device verbatim -- this shadow can never know more than the device does.   */
static void dgl_note_vi_install(const ijim_rdp_be_vi_t *vi)
{
	dgl_vi_installs++;
	const unsigned depth = vi->control & 3u;          /* ares io.cpp bits(0,1)  */
	const unsigned bpp   = depth == 2u ? 2u : 4u;     /* ares vi.cpp refresh(): */
	                                                  /* depth==2 ->2B, ==3 ->4B;*/
	                                                  /* reserved encodings take */
	                                                  /* the 4B over-approx      */
	const int32_t vend   = (int32_t)(vi->v_start_reg & 0x3FFu);
	const int32_t vstart = (int32_t)((vi->v_start_reg >> 16) & 0x3FFu);
	dgl_geom.valid        = true;
	dgl_geom.origin_pa    = (uint32_t)(((uint64_t)vi->origin_bytes & 0x3FFFFFFull)
	                                   & fcl740_rdram_mask());
	dgl_geom.width_px     = vi->width_px & 0xFFFu;
	dgl_geom.bpp_bytes    = bpp;
	dgl_geom.v_span_lines = (vend > vstart && vend <= 1023)
	                      ? (unsigned)(vend - vstart) : 0u;
	if (dgl_vi_installs == 1ull)
		fprintf(stderr, "[dgl775] GEOMLATCH origin=0x%06X width_px=%u"
		        " control=0x%08X(bpp=%u) v_video=0x%08X(vstart=%d vend=%d"
		        " span=%u) law=\"VI words VERBATIM post-cs37-proof\""
		        " cites=ares n64/vi/{io,v}.cpp + prdp video_interface.cpp:186,194\n",
		        dgl_geom.origin_pa, dgl_geom.width_px, vi->control, bpp,
		        vi->v_start_reg, vstart, vend, dgl_geom.v_span_lines);
}
/* Vertical-line budget for allocation bounds: proven VI vertical window when
 * latched (+declared slop), disclosed constant otherwise -- never unbounded.  */
static inline unsigned dgl_lines_budget(void)
{
	return dgl_geom.v_span_lines ? dgl_geom.v_span_lines + DGL_LINES_SLOP
	                             : DGL_LINES_UNPROVEN;
}
/* True per-descriptor reachable extent in bytes from its base. pitch/bpp are
 * the fields the SETTER itself programmed (see struct RdplgImg note above); a
 * zero-pitch z slot inherits the live color buffer's row advance (the device
 * rasterizes depth on the color geometry -- pinned set_depth_framebuffer carries
 * NO independent stride), then VI width, then max programmable 1024, each step
 * a DISCLOSED over-approximation. Row reach is (lines-1)*pitch_b plus either
 * the decoded scissor x-bound or one full row.                                */
static inline uint64_t dgl_ext_bytes_for(const RdplgImg &s)
{
	unsigned pitch_px = s.pitch_px;
	const unsigned pxb  = s.px_bits ? s.px_bits : 32u;
	const unsigned bppr = (pxb + 7u) / 8u;            /* >=1 B/px, I4 rounds up  */
	if (!pitch_px && rdplg_latch[0].valid && &s != &rdplg_latch[0])
		pitch_px = rdplg_latch[0].pitch_px;
	if (!pitch_px && dgl_geom.valid)
		pitch_px = dgl_geom.width_px;
	if (!pitch_px)
		pitch_px = 1024u;
	const uint64_t pitch_b = ((uint64_t)pitch_px * pxb + 7ull) / 8ull;
	uint64_t lines = dgl_lines_budget();
	if (rdplg_scis.valid && (uint64_t)rdplg_scis.hi_rows < lines)
		lines = rdplg_scis.hi_rows;           /* scissor tightens INSIDE alloc  */
	const uint64_t rows_done = lines - 1ull;
	const uint64_t last_row  = rdplg_scis.valid
	    ? (uint64_t)(rdplg_scis.lo_px + 1u) * bppr      /* bounded by real xhi    */
	    : pitch_b;                            /* unknown x -> full row          */
	return rows_done * pitch_b + last_row + DGL_EXT_SLOP_BYTES;
}
/* [dgl775GEOM END] */
static inline void rdplg_note_latch(uint64_t va, const uint32_t *words,
                                    unsigned nw)
{
	if (!rdplg_armed() || nw < 2u)
		return;                            /* unarmed: memoized bool + return  */
	const unsigned tb8   = (words[0] >> 24) & 0xFFu;   /* FULL top byte census */
	const unsigned op6   = tb8 & 0x3Fu;
	dgl_census_note(tb8);                /* [dgl775CENSUS] ALL accepted cmds   */
	if (op6 == 0x3Fu || op6 == 0x3Eu)
	{
		rdplg_census_note(tb8);            /* FE/FF-vs-BE/BF collision data    */
		/* LATCH WHAT THE DEVICE ACTUALLY SEES: the fcl740 normalization law
		 * (base = n26(w1) & (RDRAM_SIZE-1)) applies downstream in feed words;
		 * raw garbage setters that tier1/pw_oor DROP never reach this call --
		 * we are invoked only from ACCEPTED enqueue paths, exactly right: a
		 * withheld phantom must not legalize its own bogus span.             */
		RdplgImg &slot = rdplg_latch[op6 == 0x3Fu ? 0 : 1];
		const uint32_t new_addr = fcl740_is_image_setter(op6)
		    ? fcl740_hw_image_addr(words[1]) : (words[1] & 0xFFFFFFu);
		if (slot.valid && slot.addr != new_addr && rdplg_batch_nhist < 32u)
		{
			bool dup = false;
			for (unsigned h = 0u; h < rdplg_batch_nhist; h++)
				if (rdplg_batch_hist[h].addr == slot.addr) { dup = true; break; }
			if (!dup)
				rdplg_batch_hist[rdplg_batch_nhist++] = slot;
		}
		slot.valid = true;
		slot.addr  = new_addr;
		if (op6 == 0x3Fu)
		{
			/* [dgl775GEOM] pitch/format fields EXACTLY as the pinned device
			 * decodes them (rdp_device.cpp@bcaf0a7bb2 op_set_color_image):
			 * size=(w0>>19)&3 -> I4/I8/(fmt?IA88:RGBA5551)/RGBA8888,
			 * pitch_px=(w0&1023)+1 row advance in pixels.                   */
			const unsigned size_f = (words[0] >> 19) & 3u;
			slot.px_bits  = size_f == 0u ? 4u : size_f == 1u ? 8u
			                : size_f == 2u ? 16u : 32u;
			slot.pitch_px = (words[0] & 1023u) + 1u;
		}
		else
		{
			/* SetMaskImage carries NO stride field (device reads addr word
			 * only); depth rasterizes on the color buffer's row advance.    */
			slot.px_bits  = 16u;           /* Z is u16 in this model          */
			slot.pitch_px = rdplg_latch[0].pitch_px;
		}
		rdplg_unprog = false;              /* direct setter re-establishes     */
	}
	else if (op6 == 0x1Eu || op6 == 0x1Fu) /* Special_Load / Special_Full family */
	{
		/* [dgl775UNPROG] Fail-open RETIRED (observation kept): the PINNED
		 * vendored dispatch table funcs[64] (rdp_device.cpp@bcaf0a7bb2
		 * :903-931) maps BOTH slots to nullptr -- these opcodes are INERT in
		 * the device we actually run and can never program render targets;
		 * the banked BDR census corroborates zero occurrences all boot
		 * (special_prog=0). AMENDMENT-13/14 uncertainty is thereby resolved
		 * by vendored ground truth, so rdplg_unprog stays FALSE for good
		 * and the membership fail-open it guarded closes.                    */
		rdplg_unprog_events++;
	}
	else if (op6 == 0x2Du)               /* SetScissor: G_SETSCISSOR_RECT 0xED */
	{                                    /* (&0x3F=0x2D), main.c:25357 law +  */
	                                     /* pinned funcs[64] slot 0x2D. The   */
	                                     /* legacy 0x17/"0xD7" identity was   */
	                                     /* WRONG and starved this latch all   */
	                                     /* boot -- see dgl775GEOM block.      */
		/* GBI.h:258 GScs packing: w0=(xl<<16)|xh, w1=(yh<<16)|yl as raw s16
		 * pixel halves; order-agnostic max per axis (legacy precedent),
		 * negatives clamp to 0, absurd values saturate at DGL_SCIS_CAP so a
		 * phantom giant scissor cannot re-inflate spans past allocation.     */
		const int32_t x0 = (int16_t)((words[0] >> 16) & 0xFFFFu);
		const int32_t x1 = (int16_t)( words[0]        & 0xFFFFu);
		const int32_t y0 = (int16_t)((words[1] >> 16) & 0xFFFFu);
		const int32_t y1 = (int16_t)( words[1]        & 0xFFFFu);
		int32_t xm = x0 > x1 ? x0 : x1, ym = y0 > y1 ? y0 : y1;
		if (xm < 0) xm = 0;
		if (ym < 0) ym = 0;
		rdplg_scis.valid   = true;
		rdplg_scis.lo_px   = ((unsigned)xm > DGL_SCIS_CAP ? DGL_SCIS_CAP
		                          : (unsigned)xm) + 1u;
		rdplg_scis.hi_rows = ((unsigned)ym > DGL_SCIS_CAP ? DGL_SCIS_CAP
		                          : (unsigned)ym) + 1u;
	}
}
static bool rdplg_pa_in_latched(uint32_t pa, int *which)
{
	if (!rdplg_latch[0].valid && !rdplg_latch[1].valid)
		return true;                       /* boot grace pre-first-setter      */
	if (rdplg_unprog)
		return true;                       /* special-family uncertainty       */
	const uint64_t arena = g_src_mem ? (uint64_t)g_src_mem->size : 0x800000ull;
	/* [dgl775GEOM] Per-candidate TRUE extents: each latched image is bounded by
	 * the allocation its own setter programmed (pitch x line budget), replacing
	 * both the constant 1 MiB no-scissor fallback and the worst-case-bpp ×2-
	 * slack scissor formula (see dgl775GEOM block for why they retire as a
	 * unit). Arena-wrap idiom preserved verbatim -- it mirrors the vendored
	 * power-of-two write mask exactly.                                       */
	for (int s = 0; s < 2; s++)
	{
		if (!rdplg_latch[s].valid)
			continue;
		uint64_t ext = dgl_ext_bytes_for(rdplg_latch[s]);
		if (ext > arena) ext = arena;                  /* wrap: full cover*/
		const uint64_t lo = rdplg_latch[s].addr, hi = lo + ext;
		if ((hi <= arena && pa >= lo && (uint64_t)pa < hi) ||
		    (hi >  arena && ((uint64_t)pa >= lo ||
		                     (uint64_t)pa < hi - arena)))
		{
			if (which) *which = s;
			return true;
		}
	}
	for (unsigned h = 0u; h < rdplg_batch_nhist; h++)
	{
		if (!rdplg_batch_hist[h].valid)
			continue;
		uint64_t ext = dgl_ext_bytes_for(rdplg_batch_hist[h]);
		if (ext > arena) ext = arena;
		const uint64_t lo = rdplg_batch_hist[h].addr, hi = lo + ext;
		if ((hi <= arena && pa >= lo && (uint64_t)pa < hi) ||
		    (hi >  arena && ((uint64_t)pa >= lo ||
		                     (uint64_t)pa < hi - arena)))
		{
			if (which) *which = 2;
			return true;
		}
	}
	return false;
}

/* ==== [bfc742 BEGIN] FETCH-IMMEDIACY SPAN OVERLAY READS ====================
 * Reference law (READ-ONLY cites): ~/git_repos/ares/ares/n64/rdp/io.cpp:78-87
 * runs flushCommands()->render() INLINE in the DPC_END write, and the GPU-accel
 * bridge fetches EXACTLY [current,end) whole pairs at THAT instant
 * (n64/vulkan/vulkan.cpp:94-109). Our production feed batches consumption to
 * the VI-field boundary, so walk-time reads can observe a LATER heap generation
 * than the modelled DP DMA'd (DLFA598 §DF-A receipted live rewrites under open
 * brackets at f856). When a caller supplies a producer-captured overlay, every
 * framed word inside its coverage comes from those as-of-END bytes; everything
 * outside falls back to today's exact ijim_mem_read32 path. Zero policy: no
 * command is added, removed, reordered, clamped or suppressed by this seam --
 * only the INSTANT of reading each operand changes, toward hardware fidelity.
 * Witness class (_DBG sentinel IJIM_DBG_BFC742_CAPTURE, presence-gated, one
 * memoized bool per covered read): live-compares captured vs current bytes and
 * counts divergences — that counter IS the organic race measurement.        */
static int bfc_witness_on(void)
{
	static int on = -1;
	if (on < 0) on = getenv("IJIM_DBG_BFC742_CAPTURE") ? 1 : 0;
	return on;
}
static uint64_t g_bfc_checked, g_bfc_diffs, g_bfc_outside;

/* Same success convention as ijim_mem_read32 (0 == ok). ov->base_vaddr MUST
 * already be ijim_ptr_normalize()-d by the caller of dpc_range_ex internals. */
static inline bool bfc_ov_covers(const ijim_rdp_be_span_overlay_t *ov,
                                 uint32_t norm_va)
{
	return ov && ov->words && ov->nwords != 0u
	    && norm_va >= ov->base_vaddr
	    && (uint64_t)(norm_va - ov->base_vaddr) + 4ull
	        <= (uint64_t)ov->nwords * 4ull
	    && !(norm_va & 3u);
}
static int bfc_word_at(const ijim_rdp_be_span_overlay_t *ov,
                       uint32_t va, uint32_t *out)
{
	if (bfc_ov_covers(ov, va))
	{
		*out = ov->words[(va - ov->base_vaddr) >> 2];
		if (bfc_witness_on())
		{
			uint32_t live = 0u;
			const int rc = g_src_mem ? ijim_mem_read32(g_src_mem, va, &live)
			                         : -1;
			g_bfc_checked++;
			if (rc != 0 || live != *out)
			{
				g_bfc_diffs++;
				if (g_bfc_diffs <= 16ull)
					fprintf(stderr, "[bfc742] CAPDIFF va=0x%08X captured=%08X"
					        " live=%08X live_rc=%d checked=%llu diffs=%llu\n",
					        (unsigned)va, (unsigned)*out, (unsigned)live, rc,
					        (unsigned long long)g_bfc_checked,
					        (unsigned long long)g_bfc_diffs);
			}
			if ((g_bfc_checked % 65536ull) == 0ull)
				fprintf(stderr, "[bfc742] CAPAGG checked=%llu diffs=%llu\n",
				        (unsigned long long)g_bfc_checked,
				        (unsigned long long)g_bfc_diffs);
		}
		return 0;
	}
	if (ov && ov->words && ov->nwords != 0u && bfc_witness_on())
		g_bfc_outside++;
	return ijim_mem_read32(g_src_mem, va, out);
}
/* ==== [bfc742 END] ========================================================== */

/* ==== [stopLoudVH389 VH2] KICK-WALK HALT DISCLOSURE STATE =================
 * THE DEFECT THIS STATE BLOCK CLOSES (Lane opCoverPU387 demand row PU-D2,
 * docs/opCoverPU387_impl_2026-11-26.md §PU2.3): both production walkers
 * (dpc_range self-framing + dpc_records caller-framed) could stop BEFORE the
 * span end and STILL hand back a positive command count; every consumer that
 * reads success as "count > 0" (the per-kick FEED stdout row at main.c, the
 * devwin fc_feed_new_kicks bracket census) then called a TRUNCATED kick a
 * success, and two of the four range-path stop arms were not even named in
 * st.note. This block makes mid-kick truncation INDEPENDENTLY VISIBLE at the
 * point of consumption with zero feed-semantics change: what is enqueued,
 * when brackets are consumed, cur advancement law, note grammar for the
 * pre-existing WALKER-STOP class, and every return-code convention stay
 * bit-identical (texReadyAG walker cells pin them).
 * PROCESS-LIFETIME like g_sg_reconcile_hits above -- deliberately NOT fields
 * of BackendState, because shutdown/re-arm must never erase the honesty
 * ledger ("did ANY walk here truncate?" survives resets). The per-call last-
 * stop fields reset at each walk ENTRY so a stale halt can never brand a
 * later COMPLETE walk partial. Zero new getenv sentinels: this reports a
 * condition the walker already knew; it only lacked an outcome channel.   */
struct WalkStopInfo                       /* POD mirror of the public struct */
{
	bool halted;                           /* last completed walk stopped early */
	const char *cls = "";                  /* stable literal class name or ""  */
	uint32_t stop_va = 0;                  /* first NEVER-enqueued word address */
	uint64_t unfed_words = 0;              /* words from stop_va to span end    */
	uint64_t unfed_cmds_min = 0;           /* >=1 offender; EXACT on records    */
	uint32_t stop_op6 = 0xFFFFFFFFu;       /* dispatch key at stop_va (NA sentinel) */
};
static WalkStopInfo g_walk_stop;           /* last completed walk verdict      */
static unsigned long long g_walk_halts_total = 0;   /* kicks whose walk ended early */
static unsigned long long g_walk_tri_halts = 0;     /* HALTED-AT-TRIANGLE-SPACE     */
static unsigned long long g_walk_invalid_halts = 0; /* HALTED-AT-INVALID-IN-DP      */
static unsigned long long g_walk_tail_halts = 0;    /* HALTED-AT-TAIL-TRUNCATION    */
static unsigned long long g_walk_unread_halts = 0;  /* HALTED-AT-UNREADABLE         */
static unsigned long long g_walk_rec_overrun_halts = 0; /* RECORD-OVERRUN/UNREADABLE */
static unsigned long long g_walk_unfed_words_total = 0;
/* [bracketResumeBRK565] CONTENT THROUGHPUT tallies (process-lifetime, same
 * residence reason as the honesty ledger above): the honest answer to
 * "how many RDP render-group triangles did OUR walker actually ENQUEUE"
 * (op6 0x08..0x0f at the enqueue site) and "how many were recovered by
 * bracket RESUME instead of being abandoned". The FEED{} line's tags{}
 * census describes only the FIRST bracket of a field, so in retail's
 * one-triangle-per-bracket streaming pattern it under-counts by design;
 * these two counters are EXACT at the enqueue point. Consumed by the
 * stderr-only [fieldcap] BRK565-CENSUS line and by selftests; stdout/XNORM
 * untouched. */
static unsigned long long g_walk_tri_enq_total = 0;
static unsigned long long g_brk565_resume_total = 0;

/* Record one early stop. Called ONLY where bytes genuinely remain unenqueued
 * (unfed_bytes > 0): a walk that consumed the whole span and then tripped the
 * boundary check with cur == end is COMPLETE, not truncated, and MUST NOT be
 * counted nor have its note stamped (the pre-change default arm could stamp a
 * spurious WALKER-STOP note off the harmless one-word over-read past `end`;
 * suppressing THAT is strictly more truthful and no consumer read notes for
 * complete walks -- texReadyAG asserts notes only in real-halt cells). */
static void walk_halt_record(const char *cls, uint32_t op6, uint32_t stop_va,
                             uint64_t unfed_bytes, uint64_t cmds_min,
                             std::string note_text)
{
	g_walk_stop.halted       = true;
	g_walk_stop.cls          = cls;
	g_walk_stop.stop_va      = stop_va;
	g_walk_stop.unfed_words  = unfed_bytes / 4u;
	g_walk_stop.unfed_cmds_min = cmds_min;
	g_walk_stop.stop_op6     = op6;
	if (!note_text.empty())
		st.note = std::move(note_text);
	g_walk_halts_total++;
	g_walk_unfed_words_total += unfed_bytes / 4u;
	if      (!strcmp(cls, "TRIANGLE-SPACE"))    g_walk_tri_halts++;
	else if (!strcmp(cls, "INVALID-IN-DP"))     g_walk_invalid_halts++;
	else if (!strcmp(cls, "TAIL-TRUNCATION"))   g_walk_tail_halts++;
	else if (!strcmp(cls, "UNREADABLE"))        g_walk_unread_halts++;
	else                                        g_walk_rec_overrun_halts++;
}

/* [rdpBuildAX394] extern "C" LINKAGE CURE (REAL-config link failure, base tip
 * 4dae74014): this band sits INSIDE the file-wide `namespace { ... }` opened at
 * line 323 and closed only at the "public C API" boundary below, so as written
 * these two accessors received INTERNAL linkage and were dead-stripped at -O2.
 * The STUB mirror (rdp_be_stub.c, plain C) exported them, so STUB-config suites
 * stayed green while any REAL-config full build died at
 *   undefined reference to `ijim_rdp_be_walk_halt_totals' (main.c kickvh rollup
 * + death gate) and `ijim_rdp_be_last_walk_stop' (of92 feed-done witness).
 * Tagging extern "C" in place restores the header's extern "C" contract
 * (functions with language linkage C have external linkage even inside an
 * anonymous namespace, [dcl.link]); bodies byte-identical; zero behavior change. */
extern "C" void ijim_rdp_be_last_walk_stop(ijim_rdp_walk_stop_info_t *out)
{
	if (!out) return;
	out->halted         = g_walk_stop.halted ? 1 : 0;
	out->cls            = g_walk_stop.cls;
	out->stop_va        = g_walk_stop.stop_va;
	out->unfed_words    = g_walk_stop.unfed_words;
	out->unfed_cmds_min = g_walk_stop.unfed_cmds_min;
	out->stop_op6       = g_walk_stop.stop_op6;
}

extern "C" void ijim_rdp_be_walk_halt_totals(ijim_rdp_walk_halt_totals_t *out)
{
	if (!out) return;
	out->kicks_halted     = g_walk_halts_total;
	out->tri_space        = g_walk_tri_halts;
	out->invalid_dp       = g_walk_invalid_halts;
	out->tail_truncation  = g_walk_tail_halts;
	out->unreadable       = g_walk_unread_halts;
	out->records_path     = g_walk_rec_overrun_halts;
	out->unfed_words_total = g_walk_unfed_words_total;
}

/* [bracketResumeBRK565] LAST-WALK RESUME verdict (range walker only): the
 * BASE the last completed ijim_rdp_be_dpc_range() actually walked from, and
 * whether the pending-bracket redirect fired (bracket RESUMED from the
 * refused command base instead of being abandoned at the mid-command window
 * start). Consumers (ijim_fieldcap fc_feed_new_kicks census) consult this
 * IMMEDIATELY after the walk, beside ijim_rdp_be_last_walk_stop(); the fields
 * reset at every walk ENTRY so a stale resume can never brand a later walk.
 * STUB config answers base=0 resumed=0 (no walker can run there). */
extern "C" void ijim_rdp_be_last_walk_resume(uint32_t *out_base, int *out_resumed)
{
	if (out_base)    *out_base    = st.last_walk_base;
	if (out_resumed) *out_resumed = st.last_walk_resumed ? 1 : 0;
}

/* [bracketResumeBRK565] EXACT process-lifetime content-throughput tallies
 * (see the tally law above the walk): triangles enqueued by the range
 * walker at the rasterizer boundary, and brackets RECOVERED by resume
 * instead of abandoned. STUB config answers 0 (no walker can run). */
extern "C" unsigned long long ijim_rdp_be_tri_enqueue_total(void)
{
	return g_walk_tri_enq_total;
}
extern "C" unsigned long long ijim_rdp_be_bracket_resume_total(void)
{
	return g_brk565_resume_total;
}
/* ==== [stopLoudVH389 VH2] END HALT DISCLOSURE STATE ======================= */

/* [sg116 concern#2] Process-lifetime tally of legs whose sampled origin region
 * organically intersected a reported written surface. Deliberately NOT part of
 * BackendState so shutdown/reset cannot erase the honesty ledger: the answer to
 * "has ANY leg here ever sampled a written base?" must survive resets. */
unsigned g_sg_reconcile_hits = 0;

#if defined(IJIM_SP140_SCANOUTPROV)
/* [sp140] Process-lifetime capture ledger (sibling of g_sg_reconcile_hits for
 * the SAME reason: reset_state()/shutdown() must not be able to erase the
 * evidence that answers "has any window we sampled ever been demonstrably
 * written, and what did it read?"). One record per classified PNG capture. */
struct SpCaptureRec
{
	uint32_t origin;                 /* masked sampled origin                  */
	uint64_t win_lo, win_hi;         /* sampled nominal window [lo,hi)         */
	unsigned long long meas_bytes_in_window; /* device-written bytes INSIDE it */
	unsigned long long hw_total, hw_nonzero, distinct; /* exact hist (ps==2)   */
	int have_hist;                   /* 0 => sampler refused (see token)       */
	int panel_current;               /* -1/0/1 as labelled by composition root */
};
std::vector<SpCaptureRec> g_sp_captures;
bool     g_sp_meas_basis_seen = false;      /* ANY leg reported measured spans */
#endif

/* ---- [cs37] Mission A: measured-or-refused VI register installation -------
 * One decision row per scanout-relevant MMIO word (see ijim_rdp_be.h for the
 * tri-source word-index identity + geometry-role citations). PROOF SOURCES:
 *   attested[bit]   caller personally asserts guest authored the word
 *                   (production: composition root; selftest: tool constants);
 *   substrate[bit]  our own witness log proves a real guest MMIO write
 *                   (l2_substrate/vi.c note_reg sets prog_seen bit == word idx
 *                   ONLY from genuine dev-window writes — never synthesized).
 * Rules (Mission A law): proven => install VERBATIM incl. legitimate zero;
 * unproven & opt-in default allowed => upstream constant + disclosure tag in
 * manifest; unproven otherwise => REFUSE whole frame (named refusal, zero
 * partial VI state mutation). No silent NTSC default exists on any path. */
struct ViWordProbe
{
	RDP::VIRegister reg;
	unsigned      bit;          /* MMIO word index == witness bit index        */
	const char   *name;         /* stable disclosure token                     */
	uint32_t      value;        /* candidate word sourced from caller struct   */
	int           attested;     /* caller-declared witness bit                 */
	bool          has_default;  /* an UPSTREAM-authored constant exists        */
	uint32_t      upstream_default;
};

uint32_t vi_word_value(const ijim_rdp_be_vi_t *vi, unsigned bit)
{
	switch (bit)
	{
	case 0:  return vi->control;
	case 1:  return vi->origin_bytes;
	case 2:  return vi->width_px;
	case 4:  return vi->v_current_line_reg;   /* [vif612] device-modeled word */
	case 6:  return vi->v_sync;
	case 9:  return vi->h_start_reg;
	case 10: return vi->v_start_reg;
	case 12: return vi->x_scale_reg;
	default: return vi->y_scale_reg;   /* 13 */
	}
}

int vi_word_attested(const ijim_rdp_be_vi_t *vi, unsigned bit)
{
	switch (bit)
	{
	case 0:  return vi->have_control;
	case 1:  return vi->have_origin;
	case 2:  return vi->have_width;
	case 4:  return vi->have_v_current_line;  /* [vif612] attestation class */
	case 6:  return vi->have_v_sync;
	case 9:  return vi->have_h_start;
	case 10: return vi->have_v_start;
	case 12: return vi->have_x_scale;
	default: return vi->have_y_scale;  /* 13 */
	}
}

/* Word-index identity guard: our tri-source mapping assumption must hold for
 * the pinned library or every proof/witness correspondence is meaningless. */
static_assert(static_cast<unsigned>(RDP::VIRegister::Count) == 14u,
              "VIRegister enumeration drifted from cited 14-word MMIO map");

/* Corroboration source: the dev_window LIVE access witness ring — ACCEPTED
 * WRITES ONLY. A bit for word i is set iff a guest write to VI-window register
 * index i was DISPATCHED AND ACCEPTED (a->rc == IJIM_DEVWIN_OK). [cs37b][F1]
 * The ring also records REFUSED traffic verbatim (devwin witnesses the dispatch
 * result: witness(..., rc, win, ...) in ijim_devwin.c), so without this filter
 * any DENIED store would forge a SUBSTRATE proof and convert an honest -8
 * UNPROVEN_GEOMETRY refusal into a VERBATIM install of garbage geometry.
 * Reachable non-OK rcs on a window==VI WRITE record today (enumerated from
 * dispatch() + vi_write() return paths, not guessed):
 *   DENY_ALIGN        - ga&3 != 0 inside the VI window (checked post-classify)
 *   DENY_WIDTH        - sub-word width (byte/half lanes are declared UNKNOWN)
 *   DENY_UNKNOWN_REG  - vi_write idx > 13 (offsets 0x38/0x3C after its &0x3f)
 * Never reachable here by construction: NOT_DEVICE / UNMAPPED / WINDOW_UNMODELED
 * (those classify to other windows), OUT_OF_RANGE / READONLY / MISSING_INPUT /
 * RSP_EXEC / UNMODELED_STATE / UNMODELED_EFFECT (no branch exists on the VI
 * write path today). We therefore test the CLOSED positive condition
 * rc == OK rather than enumerating denials, which stays safe if new refusals
 * are ever added upstream.
 * Word decode mirrors devwin's own indexing ((phys - window_base) & 0x3f)>>2
 * instead of masking phys directly: raw low-9-bit masking alias-mapped far
 * offsets (e.g. +0x204 -> word 1) that vi_write itself never treats as word 1.
 * Ring law (ijim_devwin.c WIT[]): capacity IJIM_DEVWIN_WITNESS_CAP entries,
 * first-come-retained; once access_count() exceeds CAP only OLDEST records are
 * retrievable, so saturation makes proofs UNDER-inclusive (never false). That
 * lossy state is disclosed in the manifest, not trusted silently. */
unsigned substrate_vi_write_bits(bool *ring_saturated_out = nullptr)
{
	const int n = ijim_devwin_access_count();
	if (ring_saturated_out)
		*ring_saturated_out = (n > IJIM_DEVWIN_WITNESS_CAP);
	unsigned m = 0;
	const int lim = n < IJIM_DEVWIN_WITNESS_CAP ? n : IJIM_DEVWIN_WITNESS_CAP;
	for (int i = 0; i < lim; i++)
	{
		const ijim_devwin_access_t *a = ijim_devwin_access_get(i);
		if (!a || !a->is_write || a->window != (int)IJIM_DEVW_WIN_VI)
			continue;
		if (a->rc != (int)IJIM_DEVWIN_OK)      /* [cs37b][F1] refused traffic    */
			continue;                          /* proves NOTHING               */
		const unsigned off = a->phys - 0x04400000u;   /* VI window base          */
		const unsigned word = (off & 0x3Fu) >> 2;     /* same decode as vi_write */
		if (word < static_cast<unsigned>(RDP::VIRegister::Count))
			m |= 1u << word;
	}
	return m;
}

/* [cs37b][F2] VCurrentLine disclosure clause. Upstream consumes VI register
 * word 4 (video_interface.cpp:185/:321 reading its zero-initialized array), but
 * our substrate DECLINES to model V_CURRENT_LINE at all (devwin.h: TODO
 * (VI-vertical-regs); reads refuse DENY_UNMODELED_STATE) and we never install
 * word 4, so upstream's own zero-init stands: every scanline-synced register
 * modulation evaluates at line 0 for the whole frame (cosmetic timing-domain
 * effect; NOT part of the geometry decode gate {0,1,2,6,9,10,12,13}). This
 * used to be an undisclosed silent default; it is now printed on EVERY frame's
 * manifest instead. ares reference semantics (vi/io.cpp readWord idx4 -> v counters
 * derived from live vertical state) confirm there is no honest constant to
 * install in lieu of measured state — zero-with-disclosure beats invention.
 * [vif612 SCOPE NARROWED, TEXT KEPT VERBATIM FOR AUDIT CONTINUITY:] since the
 * viFieldParityFeedVIF612 word-4 feed landed, this LEGACY string is emitted
 * ONLY on whole-frame-refusal manifests (word 4 unattested or the frame died
 * on another word). On SUCCESS paths the per-word decision loop installs word 4
 * like any witnessed word and the terminating clause becomes the MODELED /
 * UPSTREAM_DEFAULT_OPTIN decode below, whose parity+serrate_select fields let
 * auditors watch select ALTERNATE across consecutive SERRATE fields — the exact
 * quantity whose pinning produced combed captures (docs/
 * combParityAutopsyCPA610_impl_2026-11-30.md; cure docs/
 * viFieldParityFeedVIF612_impl_2026-11-30.md). */
const char *vcurrentline_disclosure_clause()
{
	return " VCURRENTLINE(word4)=DEFAULT_ZERO_DISCLOSED(consequence=upstream"
	       " per-scanline modulation pinned to line 0;"
	       " substrate refuses to model V_CURRENT_LINE[TODO(VI-vertical-regs)])";
}

/* [vif612] Success-path word-4 decode clause. Prints what was ACTUALLY pushed
 * plus the upstream fold it drives: video_interface.cpp:184 stores raw&1,
 * :857 field_state=(v_current_line==0), :858 serrate_select=int(field_state),
 * shaders/vi_scale.frag:98-100 then keeps raster rows with
 * (coord.y&select_mask)==select. A composition root feeding the live devwin
 * scanline machine therefore alternates `parity` AND `serrate_select` every
 * interlaced field; guard leaf tests/vifieldparity_vif612_guard.py joins these
 * fields against consecutive frames and rejects constants/inversions by name. */
std::string vcurrentline_installed_clause(const ViWordProbe &w4, bool optin)
{
	char buf[224];
	if (optin)
		snprintf(buf, sizeof buf,
		         " VCURRENTLINE(word4)=UPSTREAM_DEFAULT_OPTIN(0x00000000,"
		         "parity=0,serrate_select=1(PARITY-PINNED this frame))");
	else
		snprintf(buf, sizeof buf,
		         " VCURRENTLINE(word4)=MODELED(raw=0x%08X,parity=%u,"
		         "serrate_select=int(v_current_line==0)=%d,"
		         "feed=devwin_scanline_machine(live io.field analog;"
		         "law=ares n64/vi/vi.cpp:81-91))",
		         w4.value, w4.value & 1u, (w4.value & 1u) ? 0 : 1);
	return std::string(buf);
}

void build_vi_probes(const ijim_rdp_be_vi_t *vi, ViWordProbe p[9])
{
	static const struct { RDP::VIRegister reg; unsigned bit; const char *nm;
	                      bool dflt; uint32_t dv; } meta[9] = {
		{ RDP::VIRegister::Control,  0,  "CONTROL", false, 0u },
		{ RDP::VIRegister::Origin,   1,  "ORIGIN",  false, 0u },
		{ RDP::VIRegister::Width,    2,  "WIDTH",   false, 0u },
		/* [vif612] Word 4 joins the tri-source table. No guest-authored
		 * constant exists for it anywhere (ares io.cpp:33-38 SYNTHESIZES reads
		 * from device state), so has_default=true/dv=0 ONLY reopens the
		 * selftest tool's explicit --allow-defaults opt-in channel with an
		 * HONEST label (UPSTREAM_DEFAULT_OPTIN => parity-pinned disclosure);
		 * production passes mask=0 and must attest modeled state or refuse. */
		{ RDP::VIRegister::VCurrentLine, 4, "VCURRENTLINE", true, 0u },
		{ RDP::VIRegister::VSync,    6,  "VSYNC",   true,  RDP::VI_V_SYNC_NTSC },
		{ RDP::VIRegister::HStart,   9,  "HSTART",  true,  RDP::make_default_h_start() },
		{ RDP::VIRegister::VStart,  10,  "VSTART",  true,  RDP::make_default_v_start() },
		{ RDP::VIRegister::XScale,  12,  "XSCALE",  true,  RDP::make_vi_scale_register(512, 0) },
		{ RDP::VIRegister::YScale,  13,  "YSCALE",  true,  RDP::make_vi_scale_register(1024, 0) },
	};
	for (unsigned i = 0; i < 9u; i++)
	{
		p[i].reg = meta[i].reg;
		p[i].bit = meta[i].bit;
		p[i].name = meta[i].nm;
		p[i].value = vi_word_value(vi, meta[i].bit);
		p[i].attested = vi_word_attested(vi, meta[i].bit);
		p[i].has_default = meta[i].dflt;
		p[i].upstream_default = meta[i].dv;
	}
}

/* Installs-or-refuses atomically. allow_default_mask bits only ever come from
 * the selftest tool's --allow-defaults argv flag (production passes 0). */
int install_latched_vi_registers(const ijim_rdp_be_vi_t *vi,
                                 unsigned allow_default_mask,
                                 std::string &manifest_out,
                                 unsigned *proof_mask_out)
{
	ViWordProbe p[9];
	build_vi_probes(vi, p);
	bool ring_lossy = false;
	const unsigned substrate = substrate_vi_write_bits(&ring_lossy);
	unsigned proofs = 0, refused = 0;
	std::string man;
	char buf[128];
	if (ring_lossy)
		man += " [DEVWIN_WITNESS_RING_SATURATED=LOSSY_UNDERAPPROVED]";

	for (const auto &w : p)
	{
		const bool corrob = ((substrate >> w.bit) & 1u) != 0u;
		const bool proven = w.attested || corrob;
		if (proven)
			proofs |= 1u << w.bit;
		else if (((allow_default_mask >> w.bit) & 1u) && w.has_default)
			;                                    /* explicit opt-in below       */
		else
			refused |= 1u << w.bit;
	}
	if (refused)
	{
		/* Whole-frame refusal: mutate NOTHING on the processor. */
		for (const auto &w : p)
		{
			const bool corrob = ((substrate >> w.bit) & 1u) != 0u;
			const bool r = ((refused >> w.bit) & 1u) != 0u;
			const char *why = r ? "REFUSED_UNWITNESSED"
			                : (corrob && w.attested ? "ATTESTED+WITNESS_ACCEPTED"
			           : (corrob ? "WITNESS_ACCEPTED" : "ATTESTED_UNFILTERED"));
			snprintf(buf, sizeof buf, " %s=%s(pending=0x%08X)", w.name, why,
			         w.value);
			man += buf;
		}
		man += vcurrentline_disclosure_clause();   /* [cs37b][F2] always shown  */
		manifest_out = man;
		if (proof_mask_out)
			*proof_mask_out = proofs;
		snprintf(buf, sizeof buf,
		         "IJIM_RDP_E_UNPROVEN_GEOMETRY missing_words=0x%X proofed=0x%X",
		         refused, proofs);
		st.note = buf;                       /* verbatim in last_note()          */
		return IJIM_RDP_BE_E_UNPROVEN_GEOMETRY;
	}

	for (const auto &w : p)
	{
		const bool corrob = ((substrate >> w.bit) & 1u) != 0u;
		if (((allow_default_mask >> w.bit) & 1u) && !(w.attested || corrob))
		{
			st.processor->set_vi_register(w.reg, w.upstream_default);
			snprintf(buf, sizeof buf, " %s=UPSTREAM_DEFAULT_OPTIN(0x%08X)",
			         w.name, w.upstream_default);
		}
		else
		{
			st.processor->set_vi_register(w.reg, w.value);   /* VERBATIM incl 0 */
			snprintf(buf, sizeof buf, " %s=VERBATIM(%s):0x%08X", w.name,
			         (w.attested && corrob) ? "ATTESTED_UNFILTERED+WITNESS_ACCEPTED"
			                : (corrob ? "WITNESS_ACCEPTED"
			                          : "ATTESTED_UNFILTERED"),
			         w.value);
		}
		man += buf;
	}
	/* [vif612] Success path terminates with the word-4 DECODE (installed value
	 * + the serrate_select fold it drives), not the legacy DEFAULT_ZERO text:
	 * something WAS installed this attempt. optin branch fires only via the
	 * selftest tool's --allow-defaults bit 4. */
	for (const auto &w : p)
		if (w.bit == 4u)
		{
			const bool w4optin = ((allow_default_mask >> 4) & 1u) &&
			                     !((proofs >> 4) & 1u);
			man += vcurrentline_installed_clause(w, w4optin);
			break;
		}
	manifest_out = man;
	if (proof_mask_out)
		*proof_mask_out = proofs;
	return IJIM_RDP_BE_OK;
}

static inline void render_wait_idle()
{
	if (!st.render_busy.load(std::memory_order_acquire))
		return;
	std::unique_lock<std::mutex> lk(st.render_mtx);
	st.render_cv.wait(lk, [] { return !st.render_busy.load(std::memory_order_relaxed); });
}

/* ---------------------------------------------------------------------------
 * [fieldPresentBobFPB786] SERRATE-MODE PARITY-AWARE BOB PRESENTATION PASS.
 * Owner desktop symptom: visible FLICKER/shimmer in interlaced presentation.
 * Reference mechanism cured against (READ-ONLY semantic sources): Ares labels
 * every scanout via ares n64/vi/vi.cpp:165-166 setProgressive(0)/setInterlace(
 * !io.field) + node/video/screen.cpp:188 (_progressive=false,_interlace=true),
 * so the downstream compositor BOBS each parity-labeled field instead of
 * presenting raw combs. Our WSI presents untagged progressive frames at ~field
 * rate, so we perform the equivalent bob OURSELVES post-device-output pre-
 * present: fresh-parity raster lines pass through UNTOUCHED; absent-parity
 * lines become bitwise duplicates of their adjacent fresh-parity neighbor
 * ("copies, never invents"). Progressive presentation stays BIT-IDENTICAL:
 * armed ONLY under effective serrate (guest CONTROL bit6 AND !upscale_deinterlacing,
 * video_interface.cpp@1cecd04:727 — same law as cl122's disclosure helper) with
 * an ATTESTED device-generated VI word4 whose bit(0)=io.field supplies the exact
 * anchor upstream itself folds into serrate_select (:184,:857-858 + shaders/
 * vi_scale.frag:98-100); unattested => untouched plain path, NEVER a guessed
 * parity (a wrong-anchor bob would relocate the flicker, not kill it). Four
 * application points = exactly the pixel-producing finalizers this adapter owns:
 * the two scanout_common WSI blit sites (the ones vtb783_note_presented_field
 * observes — GPU variants from scripts/fpb786_lane/fpb786_bob.frag) and the two
 * CPU readback producers (sync PNG colors + async worker ready_rgba feeding the
 * FG553 gate/camera census), CPU twin of the identical row map. Vendored
 * parallel-rdp/granite untouched. Zero-Knob Direct Cure: compiled in under
 * serrate mode unconditionally (presentation-posture correction, same exemption
 * family as the Vulkan backend posture); no env gate. Law math lives in
 * fpb786_bob_law.h pinned by tests/test_fpb786_bob_law.c. */
struct Fpb786BobSel { int armed; int p; };    /* p valid iff armed            */

static Fpb786BobSel fpb786_select_bob(const ijim_rdp_be_vi_t *vi,
                                      const RDP::ScanoutOptions &opts)
{
	Fpb786BobSel s = { 0, -1 };
	if (!ijim_vi_effective_serrate(
	        (vi->control & RDP::VI_CONTROL_SERRATE_BIT) ? 1 : 0,
	        opts.upscale_deinterlacing ? 1 : 0))
		return s;                        /* progressive frame: never touched     */
	if (!vi->have_v_current_line)
		return s;                        /* anchor unattested: NO GUESSING       */
	s.armed = 1;
	s.p = ijim_fpb786_fresh_row_parity(vi->v_current_line_reg);
	return s;
}

static std::atomic<uint64_t> g_fpb786_frames{0};   /* paths presented bobbed   */
static std::atomic<uint64_t> g_fpb786_rows{0};     /* absent rows duplicated    */

/* CPU twin of the bob-blit fragment for RGBA8 readback buffers. Every copy
 * source is itself a fresh-parity row, which this pass never rewrites (law-
 * header invariant, unit-tested), so the map is order-independent. */
static void fpb786_apply_cpu(uint8_t *rgba, unsigned w, unsigned h, int p)
{
	const size_t stride = (size_t)w * 4u;
	for (unsigned r = 0; r < h; r++)
		if ((r & 1u) != (unsigned)p)
			memcpy(rgba + (size_t)r * stride,
			       rgba + (size_t)ijim_fpb786_bob_src_row((int)r, h, p) * stride,
			       stride);
	g_fpb786_frames.fetch_add(1, std::memory_order_relaxed);
	g_fpb786_rows.fetch_add(h / 2u, std::memory_order_relaxed);
}

/* Generated SPIR-V variant picker for the two WSI blit sites. nullptr => the
 * (height, parity) combo has no baked blob: caller keeps the untouched upstream
 * passthrough program (conservative fallback, disclosed by absence of the
 * [fpb786] witness line). Only serrate canvas heights are eligible. */
static const uint32_t *fpb786_frag_blob(unsigned h, int p, size_t *sz)
{
	if ((h != 480u && h != 576u) || (p != 0 && p != 1))
	{
		*sz = 0;
		return nullptr;
	}
	if (h == 480u)
	{
		*sz = (p == 0) ? sizeof(fpb786_frag_serrate_480_0)
		               : sizeof(fpb786_frag_serrate_480_1);
		return (p == 0) ? fpb786_frag_serrate_480_0 : fpb786_frag_serrate_480_1;
	}
	*sz = (p == 0) ? sizeof(fpb786_frag_serrate_576_0)
	               : sizeof(fpb786_frag_serrate_576_1);
	return (p == 0) ? fpb786_frag_serrate_576_0 : fpb786_frag_serrate_576_1;
}

/* ==== [turboHotkeyTHK789 -> turboToggleOffStallTTO794] LIVE VSYNC APPLY ======
 * THK789 called st.wsi->set_present_mode() straight from the window-input pump
 * (ijim_rdp_be_turbo_flip). That was sound against its base 2a7643fc3, where the
 * engine thread owned begin/end_frame inline. Since wsl3dUltra (fbaf7753a) the
 * fast-interactive Direct-VK posture renders+presents on render_worker_loop
 * below, so a pump-thread set_present_mode is an UNSYNCHRONIZED cross-thread
 * mutation of Granite WSI plain members (present_mode/current_present_mode/
 * active_present_mode), can race the worker into update_framebuffer's blocking
 * drain+recreate mid-frame, and end_frame even clears has_acquired_swapchain_index
 * BEFORE vkQueuePresentKHR — the flag lies about quiescence. x_mtx only covers
 * Xlib ops; nothing guarded this. TTO794 relocates the apply to THIS thread —
 * the one that owns the WSI — at a frame boundary where it holds no acquired
 * index by construction (previous iteration finished end_frame incl. any
 * deferred rebuild; next acquire happens only inside our own begin_frame).
 * Idempotent per law: set_present_mode equal to current mode is a pure no-op
 * inside Granite, so calling every rendered frame costs one compare. Turbo flips
 * now land within <=1 rendered/coalesced frame instead of mid-present; env arm
 * sites stay verbatim. */
static void thk789_apply_live_vsync(void)
{
	if (!st.wsi)                    /* PNG sink / headless / WIN_NOSURFACE path */
		return;
	const int unlocked = thk789_want_unlocked_present(
		thk789_env_novsync_initial() ? 1 : 0,
		g_turbo_runtime.load(std::memory_order_relaxed));
	st.wsi->set_present_mode(unlocked ? Vulkan::PresentMode::UnlockedMaybeTear
	                                  : Vulkan::PresentMode::SyncToVBlank);
}

/* ---------------------------------------------------------------------------
 * [weaveDeinterlaceDefaultWDI791] SERRATE-MODE WEAVE PRESENTATION POLICY
 * (shipped default per OWNER DIRECTIVE 2026-12-03, replacing the FPB786 bob
 * as default; bob stays as the structural fallback). Full-resolution temporal
 * deinterlace: own-parity rows pass through untouched; opposite-parity rows
 * take the PRIOR PRESENTED FIELD's real painted content at the identical
 * buffer row (aligned serrate canvases under the pairing gate). Applied at the
 * same four finalizers as the FPB bob, selected per-frame by the ONE decision
 * computed in scanout_common; unpaired serrate frames (first field after a
 * scene/video-mode change, origin alternation, parity non-flip) bob-fall-back
 * (never blank, never invented). Progressive frames remain BIT-IDENTICAL:
 * this code is armed only where fpb786_select_bob arms (effective serrate +
 * attested VI word4). Anchor + mode law headers: wdi791_weave_law.h +
 * fpb786_bob_law.h, pinned by tests/test_wdi791_weave_law.c and the amended
 * tests/test_fpb786_bob_law.c.
 *
 * docs/env_knobs-style knob record (read site is THIS function):
 *   IJIM_DEINT_MODE = {unset|""|"weave" => WEAVE (compiled-in shipped default)
 *                      | "bob" => FPB786 bob posture}
 *     Class: presentation-posture policy selector (Vulkan-backend exemption
 *     family; Zero-Knob Direct Cure: default compiled in, no launch-script
 *     changes anywhere). Unrecognized non-empty value: one stderr notice at
 *     read site + shipped default WEAVE. Effects: serrate presentation pixels
 *     ONLY; never guest state, pacing, or the progressive path.
 *
 * Ares semantic reference (read-only, copied nothing): ares
 * n64/vulkan/vulkan.cpp:181-182 blend_previous_frame=weaveDeinterlacing /
 * upscale_deinterlacing=!weave; system.cpp:33 "Weave Deinterlacing" (their
 * default false -> ours true by owner order); n64/vi/vi.cpp:195,:213 row
 * parity (dy&1)==!io.field. */
static int wdi791_deint_mode(void)
{
	static int cached = -1;
	if (cached < 0)
	{
		int rec = 1;
		const char *v = getenv("IJIM_DEINT_MODE");
		cached = wdi791_mode_parse(v, &rec);
		if (!rec)
			fprintf(stderr, "[wdi791] DEINT-MODE-UNKNOWN value='%s' "
			        "law=weave-default; recognized={weave,bob} NOT_GAME_CONTENT\n",
			        v ? v : "");
	}
	return cached;
}

/* Pairing state: the last PRESENTED armed serrate field, recorded at each
 * finalizer exactly when that finalizer commits its present (fast-interactive
 * paths record at submit, i.e. only fields the coalescer did NOT skip — the
 * same sites that call note_interactive_present / set st.last_w/h).
 * [interlaceGateFix fix 2] Fields the coalescer DOES skip now also advance
 * this record via wdi791_note_coalesced() (no tally bump): parity toggles per
 * guest field, so a skipped field made the next present evaluate against a
 * stale predecessor (parity non-flip class). Updated on the scanout_common
 * (main) thread only. Progressive/unarmed presents clear validity: the weave
 * chain restarts at the next serrate field's bob fallback. */
static wdi791_prev_field_t g_wdi_prev = {};

/* Prior-presented-field texture/buffer holds. Per-active-path storage: exactly
 * one of these four is live in any run (sink+fast_interactive pick one
 * finalizer pair), and each owner thread (main vs render worker) owns its own
 * hold — no cross-thread sharing. Lifetime extension is the FPB-era contract:
 * field N's texture/buffer stays retained until field N+1's blit/fill that
 * samples it has been submitted. */
static Vulkan::ImageHandle   g_wdi_tail_prev;     /* plain-WSI tail hold (main) */
static std::vector<uint8_t>  g_wdi_png_prev;      /* sync-PNG CPU hold (main)   */
static unsigned              g_wdi_png_prev_w = 0, g_wdi_png_prev_h = 0;

static std::atomic<uint64_t> g_wdi791_weave_frames{0}; /* presents woven        */
static std::atomic<uint64_t> g_wdi791_weave_rows{0};   /* prior-field rows used */
static std::atomic<uint64_t> g_wdi791_fallback_bob{0}; /* unpaired bob fallbacks */

/* ==== [wsiDeintArmingAutopsyCureWDA802] PRESENT-TALLY (permanent witness) ===
 * Owner-facing defect 2026-12-03: BOTH deinterlacers (FPB786 bob + shipped
 * WEAVE default) ran ZERO times in interactive play sessions while every
 * census/selftest receipt stayed green — the instrument postures fill VI
 * word-4 directly, the ship posture never did (play566_interact.c feed gap).
 * Counters alone could not convict because NOTHING ever printed them. This is
 * a clean-exit stderr tally over ALL FOUR finalizers: serrate-present commits
 * vs weave/bob draws; passthrough = effective-serrate presents that reached
 * NEITHER policy (raw single-field comb = the owner's half-black scanlines).
 * Semantics: "commit" = a scanout_common terminal present-finalize branch was
 * taken (refusals/encoder fails return earlier and count zero); weave/bob are
 * read from the SAME atomics the draw sites bump (worker-thread-safe relaxed).
 * Pure observation: reads counters only; zero machine state touched. PECL atexit
 * law: static-destructor emission survives tick_cap_stop->exit(50)/exit(44).
 * Quiet when this process never finalized a present (stubs/selftests silent). */
static std::atomic<uint64_t> g_wdi802_serrate_presents{0}; /* serrate commits  */
static std::atomic<uint64_t> g_wdi802_commits{0};          /* all fin. commits */
struct Wdi802Tally {
	~Wdi802Tally()
	{
		const uint64_t commits = g_wdi802_commits.load(std::memory_order_relaxed);
		if (!commits)
			return;
		const uint64_t wv = g_wdi791_weave_frames.load(std::memory_order_relaxed);
		const uint64_t bb = g_fpb786_frames.load(std::memory_order_relaxed);
		const uint64_t ser = g_wdi802_serrate_presents.load(std::memory_order_relaxed);
		const uint64_t raw = wv + bb < ser ? ser - (wv + bb) : 0ull;
		fprintf(stderr, "[wdi802] PRESENT-TALLY weave=%llu bob=%llu "
		        "passthrough=%llu law=witness NOT_GAME_CONTENT\n",
		        (unsigned long long)wv, (unsigned long long)bb,
		        (unsigned long long)raw);
		fprintf(stderr, "[wdi802] TALLY-CONTEXT serrate_presents=%llu "
		        "presents_total=%llu weave_rows=%llu bob_rows=%llu "
		        "fallback_bob=%llu mode=%s law=witness NOT_GAME_CONTENT\n",
		        (unsigned long long)ser, (unsigned long long)commits,
		        (unsigned long long)g_wdi791_weave_rows.load(std::memory_order_relaxed),
		        (unsigned long long)g_fpb786_rows.load(std::memory_order_relaxed),
		        (unsigned long long)g_wdi791_fallback_bob.load(std::memory_order_relaxed),
		        wdi791_deint_mode() == WDI791_MODE_BOB ? "bob" : "weave");
		fflush(stderr);
	}
};
static Wdi802Tally g_wdi802_tally;

/* Generated SPIR-V weave-variant picker for the two WSI blit sites (mirrors
 * fpb786_frag_blob eligibility exactly: serrate heights only; nullptr => the
 * caller falls back to the bob blob / passthrough chain). */
static const uint32_t *wdi791_weave_frag_blob(unsigned h, int p, size_t *sz)
{
	if ((h != 480u && h != 576u) || (p != 0 && p != 1))
	{
		*sz = 0;
		return nullptr;
	}
	if (h == 480u)
	{
		*sz = (p == 0) ? sizeof(wdi791_frag_weave_480_0)
		               : sizeof(wdi791_frag_weave_480_1);
		return (p == 0) ? wdi791_frag_weave_480_0 : wdi791_frag_weave_480_1;
	}
	*sz = (p == 0) ? sizeof(wdi791_frag_weave_576_0)
	               : sizeof(wdi791_frag_weave_576_1);
	return (p == 0) ? wdi791_frag_weave_576_0 : wdi791_frag_weave_576_1;
}

/* CPU twin of the weave-blit fragment for RGBA8 readback buffers.
 * [wsiFieldPhaseAlignmentFPW805] PHASE-CORRECTED pair geometry (see the
 * wdi791_weave.frag header comment for the full derivation): the two serrate
 * fields sit HALF A LINE out of phase, so dest row r must read the phase-
 * matched row rp = r ^ 1, with the source ownership swapped -- own-parity
 * dest rows take the PRIOR field's fresh row r^1, other-parity dest rows take
 * THIS field's own fresh row r^1. Every consumed row is a FRESH row of its
 * source field (dest own-parity r reads prior[r^1] whose parity equals the
 * prior field's fresh parity; dest other-parity r reads cur[r^1] whose parity
 * equals this field's fresh parity), so no discarded/stale row is consumed
 * and nothing is invented. `cur` is a caller-supplied snapshot of THIS
 * field's RAW scanout (pre-weave), which is also what must be retained as
 * the next field's prior (its fresh rows sit at this field's fresh parity). */
static void wdi791_apply_cpu_weave(uint8_t *rgba, const uint8_t *prev,
                                   const uint8_t *cur,
                                   unsigned w, unsigned h, int p)
{
	const size_t stride = (size_t)w * 4u;
	for (unsigned r = 0; r < h; r++)
	{
		const unsigned rp = r ^ 1u;
		const uint8_t *src = ((r & 1u) == (unsigned)p)
		    ? (prev + (size_t)rp * stride)
		    : (cur + (size_t)rp * stride);
		memcpy(rgba + (size_t)r * stride, src, stride);
	}
	g_wdi791_weave_frames.fetch_add(1, std::memory_order_relaxed);
	g_wdi791_weave_rows.fetch_add(h / 2u, std::memory_order_relaxed);
}

/* Record the field this finalizer just committed for the next field's pairing
 * gate; clear the chain when this frame was NOT an armed serrate present.
 * w/h may be 0 (unknown at fast-path submit time): audit-only fields.
 * [wsiDeintArmingAutopsyCureWDA802] additionally feeds the permanent exit
 * tally: every terminal finalize-branch commit counts presents_total, and
 * effective-serrate commits (independent of ANCHOR arming — an unfunded
 * have_v_current_line must still count as a raw passthrough present) feed
 * serrate_presents. Observation only; ordering vs draw-site counter bumps is
 * irrelevant because both sides use relaxed atomics read once at exit. */
static void wdi791_note_presented(const ijim_rdp_be_vi_t *vi, int armed, int p,
                                  unsigned w, unsigned h, int serrate_eff)
{
	g_wdi802_commits.fetch_add(1, std::memory_order_relaxed);
	if (serrate_eff)
		g_wdi802_serrate_presents.fetch_add(1, std::memory_order_relaxed);
	if (!armed)
	{
		g_wdi_prev.valid = 0;
		g_wdi_prev.valid2 = 0;
		return;
	}
	/* Chain shift FIRST: "two presents back" = whatever valid N-1 held. */
	if (g_wdi_prev.valid)
	{
		g_wdi_prev.origin2 = g_wdi_prev.origin;
		g_wdi_prev.valid2  = 1;
	}
	else
		g_wdi_prev.valid2  = 0;
	g_wdi_prev.valid   = 1;
	g_wdi_prev.parity  = p;
	g_wdi_prev.w       = w;
	g_wdi_prev.h       = h;
	g_wdi_prev.origin  = vi->origin_bytes;
	g_wdi_prev.control = vi->control;
	g_wdi_prev.width   = vi->width_px;
}

/* [interlaceGateFix fix 2] Advance the pairing record for a field the
 * interactive coalescer SKIPPED (the two early returns in scanout_common).
 * Parity toggles per guest field, so without this the next presented field
 * evaluated against the last PRESENTED field and failed the parity-flip
 * clause whenever an odd number of fields was skipped (isolated bob class
 * measured by the interlace hunt). Same chain shift as wdi791_note_presented
 * but WITHOUT the wdi802 tally bumps: a coalesced field is not a present and
 * must not inflate presents_total/serrate_presents. The retained
 * texture/buffer holds live on the render worker; their
 * immediate-predecessor parity veto ([resizeWeaveCorruptionFix]) is the
 * final guard: after an odd skip the hold is same-parity (2-fields-old),
 * so the worker bobs that one field and re-anchors instead of weaving
 * absent rows. */
static void wdi791_note_coalesced(const ijim_rdp_be_vi_t *vi, int armed, int p)
{
	if (!armed)
	{
		g_wdi_prev.valid = 0;
		g_wdi_prev.valid2 = 0;
		return;
	}
	if (g_wdi_prev.valid)
	{
		g_wdi_prev.origin2 = g_wdi_prev.origin;
		g_wdi_prev.valid2  = 1;
	}
	else
		g_wdi_prev.valid2  = 0;
	g_wdi_prev.valid   = 1;
	g_wdi_prev.parity  = p;
	g_wdi_prev.w       = 0u;   /* unknown at coalesce time: audit only */
	g_wdi_prev.h       = 0u;
	g_wdi_prev.origin  = vi->origin_bytes;
	g_wdi_prev.control = vi->control;
	g_wdi_prev.width   = vi->width_px;
}

/* [saveEepromAndStatesUi] Live-load mirror invalidation. MAIN-THREAD ONLY:
 * g_wdi_prev is owned by the scanout_common (main) thread (see its record
 * comment above), and this is called from main.c's between-bodies boundary
 * on that same thread — no lock exists or is needed. g_store_epoch uses the
 * same plain volatile bump the store-watch path already uses (:215). */
extern "C" void ijim_rdp_be_invalidate_rdram_mirror(void)
{
	/* [saveLoadCorruptFix] The ckpt restore memcpy'd 8 MiB of RDRAM behind
	 * the mem-write choke point: NO store observer fired, so every import
	 * mechanism keyed on observed stores is blind to the restored bytes.
	 * Force every posture back to ground truth:
	 *  - unified zero-copy (default): processor bound DIRECTLY to phys, so
	 *    restored bytes are already visible — nothing to copy; the epoch /
	 *    generation bumps below are the (only) needed actions there.
	 *  - guardbind / RDPABLATE shadow binds: shadow+base are stale copies;
	 *    re-anchor wholesale from live phys (worker idle first: the shadow
	 *    is the bound surface the render worker may be sampling).
	 *  - DR572 precise import (opt-in): mark EVERY granule dirty AND force
	 *    the next entry through the legacy full copy (first-sync flag), so
	 *    the restored RDRAM is span-imported wholesale, never skipped.
	 *  - legacy PERF570 mirror: epoch bump forces the memo to miss and the
	 *    unconditional full copy to run (rd_view_in fallback copies all). */
	render_wait_idle();
	g_store_epoch++;
	if (g_dr_stamp && g_dr_ngran)
	{
		dr_clear_marks();
		g_dr_list.reserve(g_dr_ngran);
		for (unsigned g = 0; g < g_dr_ngran; g++)
		{
			g_dr_stamp[g] = g_dr_gen;
			g_dr_list.push_back(g);
		}
	}
	g_dr_first_sync_done = false;
	if (yra_abl_bind && g_src_mem && g_src_mem->phys)
	{
		memcpy(yra_abl_bind, g_src_mem->phys, (size_t)g_src_mem->size);
		if (yra_gb_mode && yra_gb_base.size() == (size_t)g_src_mem->size)
		{
			memcpy(yra_gb_base.data(), g_src_mem->phys,
			       (size_t)g_src_mem->size);
			memset(yra_gb_refused_pages, 0, sizeof yra_gb_refused_pages);
		}
	}
	g_load_gen.fetch_add(1, std::memory_order_acq_rel);
	memset(&g_wdi_prev, 0, sizeof g_wdi_prev);
	fprintf(stderr, "[saveLoadCorruptFix] invalidate_rdram_mirror: epoch=%llu "
	        "load_gen=%llu dr_grans_marked=%u gb_shadow=%d\n",
	        (unsigned long long)g_store_epoch,
	        (unsigned long long)g_load_gen.load(std::memory_order_relaxed),
	        g_dr_ngran, (yra_abl_bind != nullptr) ? 1 : 0);
}

/* ==== [statusBarPresentSBP806] THIN STATUS STRIP under the rendered game ====
 * Owner comfort feature 2026-12-03: a dashboard row inside the window below
 * the game viewport showing HOST-FPS (swapchain end_frame completions per host
 * second), VI/S (scanout_common display-feed entries per host second — the
 * same cadence family the [vtb783] title ticker estimates; coalesced fields
 * count in VI/S but not in HOST-FPS, and that visible gap IS the truth),
 * FIELD f<N> (the play566/[vtb783] frame operand), DEINT classification of the
 * LAST present {WEAVE|BOB|RAW|PROG} + running W/B/P tallies read from the
 * [wdi802]-era atomics, TURBO ON/OFF ([turboHotkeyTHK789] F8 state) and the
 * live swapchain extent. Law/format/font/rasterization are pure-C in
 * sbp806_strip_law.h (unit test tests/test_sbp806_strip_law.c); THIS block is
 * counter plumbing + one sampled texture + one extra fullscreen-triangle draw
 * into the reserved bottom band.
 * GATE (decided ONCE in ijim_rdp_be_arm_wsi before XCreateWindow, so window
 * height provisioning and draw behaviour can never disagree): ACTIVE iff
 * IJIM_STATUSBAR != "0" AND capture posture NOT armed (IJIM_FIELDCAPI228_DIR
 * unset/empty — presented-window pixels are sibling lanes' acceptance evidence)
 * AND st.fast_interactive (headless / verification / PNG legs byte-identical
 * to pre-lane by construction: strip code paths never execute). Diagnostic-
 * class escape IJIM_DBG_SBP806_NOGUARD=1 bypasses ONLY the capture guard, for
 * the mandated positive-control leg proving the guard does real work.
 * SIMULATED-CLOCK LAW: steady_clock feeds this chrome text only ([vtb783]
 * declared exception family); no guest cell or pacing decision observes it.
 * NO FABRICATED VALUES: every printed number is a load() of an existing
 * counter computed elsewhere; ring windows are honest trailing spans.        */
static std::atomic<uint64_t> g_sbp806_host_presents{0}; /* end_frame completes */
static std::atomic<uint64_t> g_sbp806_vi_feed{0};       /* scanout feed entries */
static std::atomic<unsigned> g_sbp806_cur_field{0};     /* latest fed field idx */
static std::atomic<int> g_sbp806_deint_kind{SBP806_DEINT_PROG};
static int g_sbp806_active = -1;              /* 1/-0 decided once at arm_wsi  */
static unsigned g_sbp806_strip_px = 0;        /* live band height (0 => off)   */
static bool g_sbp806_dbg_noguard = false;     /* D-class control-leg flag      */
static sbp806_rate_ring g_sbp806_ring_host = {}; /* compose-thread-owned rings */
static sbp806_rate_ring g_sbp806_ring_vi   = {};
static uint64_t g_sbp806_epoch_ns = 0;        /* last band compose time        */
static Vulkan::ImageHandle g_sbp806_band_img; /* RGBA8 sampled band texture    */

/* [ownerUiRegressionFixOUR832] last composed strip raster copy (witness only:
 * the full-frame _DBG compositor reads the EXACT band pixels the present drew;
 * written solely by the compose thread at <=4 Hz, read solely by the same
 * thread inside the witness dump — no cross-thread exposure). */
static std::vector<uint8_t> g_sbp806_last_band;
static unsigned g_sbp806_last_band_w = 0, g_sbp806_last_band_h = 0;

/* [ownerUiRegressionFixOUR832] full-frame witness sentinel (D-class _DBG):
 * IJIM_DBG_OUR832_DUMPDIR=<dir> arms the witness compositor in the WSI fast
 * path. Cached once per process (thk789_env snapshot idiom); UNSET => the
 * witness code paths never execute and zero bytes/overhead ride any leg. */
static int our832_witness_sentinel(void)
{
	static int s = -1;
	if (s < 0)
	{
		const char *d = getenv("IJIM_DBG_OUR832_DUMPDIR");
		s = (d && d[0] != '\0') ? 1 : 0;
	}
	return s;
}

/* [ownerUiRegressionFixOUR832] GPU image -> CPU RGBA8 readback. OUR code
 * wrapped around Granite's OWN command-buffer primitives — the identical
 * primitive sequence Granite's renderer/utils/image_utils.cpp
 * save_image_to_cpu_buffer uses (create CachedHost TRANSFER_DST buffer ->
 * copy_image_to_buffer -> COPY->HOST barrier -> submit+fence -> map). That
 * helper lives in the Granite RENDERER library, which this build deliberately
 * does NOT link (GRANITE_RENDERER OFF is the lane CMake law: "parallel-rdp
 * links vulkan+stb+global only") — so the primitive dance lives HERE instead.
 * Vendored tree untouched.
 * LAYOUT CONTRACT: callers invoke this while the image sits in the state
 * create_image left it (SHADER_READ_ONLY_OPTIMAL — the menu overlay is
 * fresh-composed every frame BEFORE begin_frame samples anything; the strip
 * band image is only ever sampled to SHADER_READ_ONLY by render passes), so
 * the single SHADER_READ_ONLY->TRANSFER_SRC barrier below is the
 * deterministic transition. HONEST FAILURE: returns false and the caller
 * prints a witness line — never a silent downgrade. */
static bool our832_gpu_readback_rgba(Vulkan::Device &dev,
                                     const Vulkan::Image &img,
                                     std::vector<uint8_t> &out,
                                     unsigned *out_w, unsigned *out_h)
{
	const Vulkan::ImageCreateInfo &ci = img.get_create_info();
	const unsigned w = ci.width, h = ci.height;
	if (!w || !h || ci.format != VK_FORMAT_R8G8B8A8_UNORM)
		return false;
	const size_t rowb = (size_t)w * 4u;
	Vulkan::BufferCreateInfo bi;
	bi.size = rowb * h;
	bi.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
	bi.domain = Vulkan::BufferDomain::CachedHost;
	Vulkan::BufferHandle buf = dev.create_buffer(bi, nullptr);
	if (!buf)
		return false;
	auto cmd = dev.request_command_buffer(Vulkan::CommandBuffer::Type::Generic);
	cmd->image_barrier(img,
	                   VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
	                   VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
	                   VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
	                   VK_ACCESS_MEMORY_READ_BIT,
	                   VK_PIPELINE_STAGE_2_COPY_BIT,
	                   VK_ACCESS_TRANSFER_READ_BIT);
	VkBufferImageCopy copy = {};
	copy.bufferOffset = 0;
	copy.bufferRowLength = 0;          /* tightly packed rows */
	copy.bufferImageHeight = 0;
	copy.imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 };
	copy.imageOffset = { 0, 0, 0 };
	copy.imageExtent = { (int)w, (int)h, 1 };
	cmd->copy_image_to_buffer(*buf, img, 1, &copy);
	cmd->barrier(VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_TRANSFER_WRITE_BIT,
	             VK_PIPELINE_STAGE_2_HOST_BIT, VK_ACCESS_HOST_READ_BIT);
	Vulkan::Fence fence;
	dev.submit(cmd, &fence);
	fence->wait();   /* engine idiom: Fence is IntrusivePtr<FenceHolder> */
	out.resize(rowb * h);
	void *m = dev.map_host_buffer(*buf, Vulkan::MEMORY_ACCESS_READ_BIT);
	if (!m)
		return false;
	memcpy(out.data(), m, out.size());
	dev.unmap_host_buffer(*buf, Vulkan::MEMORY_ACCESS_READ_BIT);
	if (out_w) *out_w = w;
	if (out_h) *out_h = h;
	return true;
}

/* [ownerUiRegressionFixOUR832] snapshot accessors for the layout law's
 * hit-test side (declared with menu_layout_for in the menu section above,
 * which precedes this block): the pump reads the armed gate + band height
 * without touching the compose-thread-owned state. */
static int sbp806_gate_active_snapshot(void) { return g_sbp806_active; }
static unsigned sbp806_strip_px_snapshot(void) { return g_sbp806_strip_px; }

/* Called from arm_wsi BEFORE plat->open(): resolves the gate against the same
 * env truth sources ijim_fieldcap.c uses to self-arm, caches the verdict and
 * the band height, and prints one stderr witness line in every case. */
static unsigned sbp806_arm_decide(void)
{
	const char *sb  = getenv("IJIM_STATUSBAR");
	const char *fc  = getenv("IJIM_FIELDCAPI228_DIR");
	const char *ngd = getenv("IJIM_DBG_SBP806_NOGUARD");
	g_sbp806_dbg_noguard = ngd && ngd[0] != '\0' && strcmp(ngd, "0") != 0;
	const char *pi = getenv("IJIM_PLAY566_INTERACTIVE"); /* same predicate that
		arms play566_interact.c (:795); readable BEFORE window creation, unlike
		st.fast_interactive which only gets set after arming on ship boots     */
	const int posture_req = (pi && pi[0] != '\0' && pi[0] != '0') ||
	                        st.fast_interactive ? 1 : 0;
	const int r = sbp806_gate_decide(sb && strcmp(sb, "0") == 0 ? 1 : 0,
	                                 (fc && fc[0] != '\0') ? 1 : 0,
	                                 posture_req,
	                                 g_sbp806_dbg_noguard ? 1 : 0);
	g_sbp806_active = (r == SBP806_ACTIVE) ? 1 : 0;
	g_sbp806_strip_px = g_sbp806_active ? SBP806_STRIP_PX : 0u;
	fprintf(stderr, "[sbp806] STATUSBAR decision=%s reason=0x%x strip_px=%u "
	        "fast=%d capture=%d noguard=%d class=presentation-chrome "
	        "NOT_GAME_CONTENT\n",
	        g_sbp806_active ? "ON" : "INERT", r, g_sbp806_strip_px,
	        posture_req, (fc && fc[0] != '\0') ? 1 : 0,
	        g_sbp806_dbg_noguard ? 1 : 0);
	fflush(stderr);
	return g_sbp806_strip_px;
}

/* [nativeX11MenusNXM834] ACTIVE chrome band heights (forward-declared with
 * the sbp806 snapshot accessors; defined here because the SBP806 gate globals
 * live in this section). open() uses this to decide whether the three-child
 * tree is born; the pump's layout re-application reads the same gates. */
static unsigned nxm834_chrome_heights(unsigned *bar_h, unsigned *strip_h)
{
	if (bar_h)
		*bar_h = (g_menu_active == 1) ? IJIM_MENU_BAR_H : 0u;
	if (strip_h)
		*strip_h = (g_sbp806_active == 1) ? g_sbp806_strip_px : 0u;
	return (*bar_h) | (*strip_h);
}

static inline void sbp806_note_host_present(void)
{
	if (g_sbp806_active == 1 || (st.platform && st.platform->is_external_ui()))
		g_sbp806_host_presents.fetch_add(1, std::memory_order_relaxed);
}
static inline void sbp806_note_vi_feed(unsigned frame_index)
{
	if (g_sbp806_active == 1 || (st.platform && st.platform->is_external_ui()))
	{
		g_sbp806_vi_feed.fetch_add(1, std::memory_order_relaxed);
		g_sbp806_cur_field.store(frame_index, std::memory_order_relaxed);
	}
}
/* [gammaDitherFix] VI gamma-dither phase seed. Upstream parallel-rdp seeds
 * vi_scale.frag's reseed_noise(x, y, frame_count) with VideoInterface::
 * frame_count, which merely counts this PROCESS's scanout() calls. Ares
 * gold runs from power-on, so gold's phase at presented field F is F; a
 * checkpoint-resumed (or late-armed) host here restarted at 0 and every
 * partial-gamma-dither bit decorrelated from gold (measured: attract
 * corpus bits fit fc=219 at field 4802 == scanouts since resume, gold bits
 * fit fc=5053 at frame 5053 == absolute). Seeding with the ABSOLUTE
 * presented-field ordinal (frame_index, restored across checkpoints by the
 * fieldcap ordinal law) makes our phase the from-power-on count, exactly
 * Ares' posture — same algorithm, same coords, phase aligned to power-on.
 * Guest gamma-dither bit off => shader path never reads the noise => output
 * byte-identical to legacy (regression gate). Call on the executing thread
 * immediately before each processor scanout site. */
static inline void gdither_seed_frame(unsigned frame_index)
{
	if (st.processor)
		st.processor->set_vi_frame_count((uint32_t)frame_index);
	if (frame_index < 3u || (frame_index % 1000u) == 0u)
		fprintf(stderr, "[gdither] seed frame_count=%u (absolute presented-field ordinal; Ares from-power-on phase)\n",
		        frame_index);
}
static inline void sbp806_note_deint(int kind)
{
	if (g_sbp806_active == 1 || (st.platform && st.platform->is_external_ui()))
		g_sbp806_deint_kind.store(kind, std::memory_order_relaxed);
}

static std::mutex g_ext_stats_mtx;
static sbp806_rate_ring g_ext_stats_ring_host = {};
static sbp806_rate_ring g_ext_stats_ring_vi = {};

extern "C" void ijim_rdp_be_get_stats(ijim_rdp_be_stats_t *out)
{
	if (!out) return;
	const uint64_t now = vtb783_now_ns();
	std::lock_guard<std::mutex> lk(g_ext_stats_mtx);
	sbp806_ring_push(&g_ext_stats_ring_host, now,
	                 g_sbp806_host_presents.load(std::memory_order_relaxed));
	sbp806_ring_push(&g_ext_stats_ring_vi, now,
	                 g_sbp806_vi_feed.load(std::memory_order_relaxed));
	out->host_fps       = sbp806_ring_rate(&g_ext_stats_ring_host);
	out->vi_rate        = sbp806_ring_rate(&g_ext_stats_ring_vi);
	out->field          = g_sbp806_cur_field.load(std::memory_order_relaxed);
	out->deint_kind     = g_sbp806_deint_kind.load(std::memory_order_relaxed);
	out->weave_presents = g_wdi791_weave_frames.load(std::memory_order_relaxed);
	out->bob_presents   = g_fpb786_frames.load(std::memory_order_relaxed);
	const uint64_t ser  = g_wdi802_serrate_presents.load(std::memory_order_relaxed);
	out->raw_presents   = (ser > out->weave_presents + out->bob_presents)
	                      ? ser - (out->weave_presents + out->bob_presents) : 0ull;
	out->turbo_on       = g_turbo_runtime.load(std::memory_order_relaxed) != 0 ? 1 : 0;
	out->speed_mult     = g_menu_speed;
}

/* Recompose the band texture at <= ~4 Hz from LIVE counter loads. Runs on the
 * thread that records the present (render worker in fast posture, main on the
 * plain tail) — same device-ownership discipline as every per-frame scanout()
 * image creation on that thread. Must be called OUTSIDE any open render pass
 * (create_image stages its own initial copy through a private submit). */
static void sbp806_compose_if_due(Vulkan::Device &dev, unsigned w, unsigned h,
                                  unsigned win_w, unsigned win_h)
{
	if (g_sbp806_active != 1 || w == 0u || h == 0u)
		return;
	const uint64_t now = vtb783_now_ns();
	if (g_sbp806_band_img && now - g_sbp806_epoch_ns < SBP806_REFRESH_MIN_NS)
		return;
	sbp806_ring_push(&g_sbp806_ring_host, now,
	                 g_sbp806_host_presents.load(std::memory_order_relaxed));
	sbp806_ring_push(&g_sbp806_ring_vi, now,
	                 g_sbp806_vi_feed.load(std::memory_order_relaxed));
	sbp806_metrics m = {};
	m.host_fps       = sbp806_ring_rate(&g_sbp806_ring_host);
	m.vi_rate        = sbp806_ring_rate(&g_sbp806_ring_vi);
	m.field          = g_sbp806_cur_field.load(std::memory_order_relaxed);
	m.deint_kind     = g_sbp806_deint_kind.load(std::memory_order_relaxed);
	m.weave_presents = g_wdi791_weave_frames.load(std::memory_order_relaxed);
	m.bob_presents   = g_fpb786_frames.load(std::memory_order_relaxed);
	const uint64_t ser = g_wdi802_serrate_presents.load(std::memory_order_relaxed);
	m.raw_presents   = (ser > m.weave_presents + m.bob_presents)
	                   ? ser - (m.weave_presents + m.bob_presents) : 0ull;
	m.turbo_on       = g_turbo_runtime.load(std::memory_order_relaxed) != 0;
	m.win_w          = win_w;   /* FULL swapchain extent incl. the band        */
	m.win_h          = win_h;
	static std::vector<uint8_t> scratch;   /* recorder-thread-owned raster buf */
	scratch.resize((size_t)w * h * 4u);
	sbp806_compose_band(scratch.data(), w, h, &m);
	/* [ownerUiRegressionFixOUR832] witness copy of the EXACT band pixels this
	 * present will draw (sentinel-gated; compose is <=4 Hz so the copy is
	 * noise). The full-frame witness compositor reads this buffer. */
	if (our832_witness_sentinel())
	{
		g_sbp806_last_band = scratch;
		g_sbp806_last_band_w = w;
		g_sbp806_last_band_h = h;
	}
	Vulkan::ImageCreateInfo info = Vulkan::ImageCreateInfo::immutable_2d_image(
	    w, h, VK_FORMAT_R8G8B8A8_UNORM);
	/* [ownerUiRegressionFixOUR832] TRANSFER_SRC usage: _DBG capture hook
	 * reads this band texture back (see the menu overlay's twin comment). */
	info.usage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
	Vulkan::ImageInitialData initial = {};
	initial.data = scratch.data();
	g_sbp806_band_img = dev.create_image(info, &initial);
	g_sbp806_epoch_ns = now;
	if (const char *dd = getenv("IJIM_DBG_SBP806_DUMPDIR"); dd && dd[0])
	{
		char path[512];
		snprintf(path, sizeof path, "%s/sbp806_band_%llu.rgba", dd,
		         (unsigned long long)(now / 1000000ull));
		if (FILE *f = fopen(path, "wb"))
		{
			fwrite(scratch.data(), 1, scratch.size(), f);
			fclose(f);
			snprintf(path, sizeof path, "%s/sbp806_band_%llu.txt", dd,
			         (unsigned long long)(now / 1000000ull));
			if (FILE *g = fopen(path, "w"))
			{
				char line[SBP806_MAX_CHARS + 1];
				sbp806_format_line(&m, line, sizeof line);
				fprintf(g, "%ux%u %s\n", w, h, line);
				fclose(g);
			}
		}
	}
}

/* [ownerUiRegressionFixOUR832 _DBG class] FULL-FRAME WITNESS COMPOSITOR.
 * Sentinel IJIM_DBG_OUR832_DUMPDIR=<dir> arms it; UNSET => the sentinel check
 * is one cached bool and NOTHING below ever executes (zero bytes, zero
 * overhead on every scored leg — same D-class discipline as the OUM829/SBP806
 * dump knobs).
 *
 * WHY: the owner-facing verification standard demands FULL-FRAME window
 * evidence (menu bar + game + stats bar, no crops), and under WSLg's Weston
 * NO X-side capture route exists (measured 2026-12-04: XGetImage BadMatches
 * on the window, its frame parent AND the root; XComposite redirect refused —
 * the compositor holds the pixels). So the witness re-renders the frame the
 * engine itself owns:
 *   1. CPU-readback of THIS frame's scanout through the engine's own proven
 *      machinery (scanout_async_buffer + fence + map_host_buffer — the exact
 *      call shape the non-WSI worker branch runs),
 *   2. the FPB786 bob CPU-twin row map when the deint path is armed (the law
 *      loop inlined WITHOUT the presentation tallies, so witness legs never
 *      pollute the census counters; the GPU present may WEAVE — same pairing
 *      law, FPW805 phase parity, regenerated blobs verified byte-equal to the
 *      FPW805 shader source),
 *   3. the menu band from g_menu_raster (the EXACT texture the present drew)
 *      and the stats band from g_sbp806_last_band (the EXACT strip texture),
 *   4. composed through the SAME ijim_layout_compute law + ijim_layout_fit
 *      letterbox the present path uses, written as one P6 PPM of the full
 *      window extent, plus one stderr band-geometry witness line.
 * THROTTLE: every 4th present, cap 400 dumps (evidence legs are short).
 * DISCLOSURE: the witness game band is the CPU twin of the presented GPU
 * band; band geometry, menu raster and strip raster are the presented
 * objects themselves. NOT_GAME_CONTENT. */
static void our832_witness_maybe_dump(Vulkan::Device &dev,
                                      unsigned fidx,
                                      const ijim_window_layout &L,
                                      bool menu_on, bool sbp_w_on,
                                      int wsi_fpb_armed, int wsi_fpb_p,
                                      const RDP::ScanoutOptions &jopts)
{
	if (!our832_witness_sentinel())
		return;
	static int s_present_n = 0;
	static int s_dump_seq = 0;
	s_present_n++;
	if ((s_present_n & 3) != 0 || s_dump_seq >= 400)
		return;
	const char *dir = getenv("IJIM_DBG_OUR832_DUMPDIR");
	if (!dir || !dir[0])
		return;
	/* [nativeX11MenusNXM834] OWNER DESIGN OVERRIDE: on the real-X11-chrome
	 * posture the witness frames the FULL TOP-LEVEL extent — the combined
	 * surface of the three REAL windows ([menu bar][game][stats]) — composing
	 * the SAME law rasters the X windows paint (g_menu_raster is the menu
	 * law's output, g_sbp806_last_band the strip law's output, the scanout
	 * readback the game window's presented frame). X-side capture is dead
	 * under WSLg (measured: BadMatch even on OUR OWN plain X windows —
	 * Phase-0 probe receipt 2026-12-04), so this engine-side compositor is
	 * the acceptance pixel channel. The mechanism-(b) posture keeps the
	 * swapchain-extent layout exactly as shipped. */
	const bool wit_native =
	    g_nxm834_native.load(std::memory_order_relaxed) != 0;
	ijim_window_layout Lw = L;
	if (wit_native)
	{
		const unsigned tw = g_nxm834_top_w.load(std::memory_order_relaxed);
		const unsigned th = g_nxm834_top_h.load(std::memory_order_relaxed);
		if (tw && th)
			Lw = menu_layout_for(tw, th);
	}
	const unsigned sw = Lw.win_w, sh = Lw.win_h;
	if (sw == 0u || sh == 0u)
		return;

	/* 1. CPU readback of this frame's scanout (worker-thread-owned buffer). */
	static std::vector<uint8_t> wit_rgba;
	gdither_seed_frame(fidx); /* [gammaDitherFix] */
	st.processor->scanout_async_buffer(st.scanout_buf[0], jopts);
	unsigned cw = 0, ch = 0;
	const uint8_t *src_rgba = nullptr;
	if (st.scanout_buf[0].width && st.scanout_buf[0].height &&
	    st.scanout_buf[0].fence && st.scanout_buf[0].buffer)
	{
		st.scanout_buf[0].fence->wait();
		st.scanout_buf[0].fence.reset();
		void *mapped = dev.map_host_buffer(*st.scanout_buf[0].buffer,
		                                   Vulkan::MEMORY_ACCESS_READ_BIT);
		if (mapped)
		{
			cw = st.scanout_buf[0].width;
			ch = st.scanout_buf[0].height;
			wit_rgba.resize((size_t)cw * ch * 4u);
			memcpy(wit_rgba.data(), mapped, wit_rgba.size());
			dev.unmap_host_buffer(*st.scanout_buf[0].buffer,
			                      Vulkan::MEMORY_ACCESS_READ_BIT);
			src_rgba = wit_rgba.data();
		}
	}
	/* 2. FPB786 bob CPU twin (no tally pollution; law = fpb786_apply_cpu's
	 *    row map, order-independent because every copy source is a fresh-
	 *    parity row this pass never rewrites). */
	if (src_rgba && wsi_fpb_armed && wsi_fpb_p >= 0 &&
	    (ch == 480u || ch == 576u))
	{
		const size_t stride = (size_t)cw * 4u;
		for (unsigned r = 0; r < ch; r++)
			if ((r & 1u) != (unsigned)wsi_fpb_p)
				memcpy(wit_rgba.data() + (size_t)r * stride,
				       wit_rgba.data() + (size_t)ijim_fpb786_bob_src_row(
					       (int)r, ch, wsi_fpb_p) * stride,
				       stride);
	}

	/* 3. Compose the full window frame through the SAME law. */
	std::vector<uint8_t> frame((size_t)sw * sh * 4u, 0);
	if ((menu_on || wit_native) && g_menu_overlay_img &&
	    g_menu_overlay_w == sw && g_menu_overlay_h <= sh)
	{
		const unsigned mh = g_menu_overlay_h;
		for (unsigned y = 0; y < mh; y++)
			memcpy(&frame[((size_t)y * sw) * 4u],
			       &g_menu_raster[((size_t)y * g_menu_overlay_w) * 4u],
			       (size_t)sw * 4u);
	}
	if (Lw.valid && src_rgba && cw && ch)
	{
		int fx = 0, fy = 0;
		unsigned fw = 0, fh = 0;
		if (ijim_layout_fit(sw, Lw.game.h, cw, ch, &fx, &fy, &fw, &fh))
			for (unsigned y = 0; y < fh; y++)
				for (unsigned x = 0; x < fw; x++)
				{
					const unsigned sy = (unsigned)((long)y * (long)ch / (long)fh);
					const unsigned sx = (unsigned)((long)x * (long)cw / (long)fw);
					const uint8_t *sp = src_rgba + ((size_t)sy * cw + sx) * 4u;
					uint8_t *dp = &frame[((size_t)(Lw.game.y + fy + (int)y) * sw +
					                      (fx + (int)x)) * 4u];
					dp[0] = sp[0]; dp[1] = sp[1]; dp[2] = sp[2]; dp[3] = 255u;
				}
	}
	if ((sbp_w_on || wit_native) &&
	    g_sbp806_last_band_w == sw && g_sbp806_last_band_h > 0u &&
	    g_sbp806_last_band.size() >= (size_t)sw * g_sbp806_last_band_h * 4u)
	{
		const unsigned off = (unsigned)Lw.strip.y;
		for (unsigned y = 0; y < g_sbp806_last_band_h && off + y < sh; y++)
			memcpy(&frame[((size_t)(off + y) * sw) * 4u],
			       &g_sbp806_last_band[((size_t)y * sw) * 4u],
			       (size_t)sw * 4u);
	}

	/* 3b. [our832] POST-FRAME GPU readback attempt (capture-hook twin): the
	 * right-after-compose readback races Granite's cross-queue staging model
	 * (initial data lands via the TRANSFER queue + a pending Generic-queue
	 * semaphore wait; measured 2026-12-04: right-after-compose readbacks came
	 * back all-zero while the CPU rasters held content). This attempt runs
	 * AFTER the frame's render pass sampled both textures on the graphics
	 * queue — if THIS readback carries content, the staging race is proven
	 * and the CPU-raster witness above is the reliable band-pixel channel.
	 * Honest either way: failures print, never silent. */
	{
		std::vector<uint8_t> gpx;
		unsigned gw = 0, gh = 0;
		char gpath[600];
		const char *gdir = getenv("IJIM_DBG_OUR832_DUMPDIR");
		if (gdir && gdir[0] && g_menu_overlay_img &&
		    our832_gpu_readback_rgba(dev, *g_menu_overlay_img, gpx, &gw, &gh))
		{
			snprintf(gpath, sizeof gpath,
			         "%s/our832_post_overlay_%05d_%ux%u.png",
			         gdir, s_dump_seq, gw, gh);
			if (stbi_write_png(gpath, (int)gw, (int)gh, 4, gpx.data(),
			                   (int)(gw * 4u)) != 0)
			{
				/* content census: non-transparent-nonzero pixel fraction */
				unsigned nz = 0;
				for (size_t i = 0; i + 3 < gpx.size(); i += 4)
					if (gpx[i] || gpx[i + 1] || gpx[i + 2])
						nz++;
				fprintf(stderr,
				        "[our832-capture] post-overlay-readback seq=%d %ux%u "
				        "nonzero_px=%u/%zu -> %s class=witness "
				        "NOT_GAME_CONTENT\n",
				        s_dump_seq, gw, gh, nz, gpx.size() / 4, gpath);
				fflush(stderr);
			}
		}
		else if (gdir && gdir[0] && g_menu_overlay_img)
		{
			fprintf(stderr,
			        "[our832-capture] post-overlay-readback FAILED seq=%d "
			        "class=witness NOT_GAME_CONTENT\n", s_dump_seq);
			fflush(stderr);
		}
	}
	/* 4. Write the PNG (the engine's own stbi encoder — the orchestrator's
	 * capture-hook format) + the band-geometry witness line. */
	char path[600];
	snprintf(path, sizeof path, "%s/our832_fullframe_%05d_f%u_%ux%u.png",
	         dir, s_dump_seq, fidx, sw, sh);
	s_dump_seq++;
	if (stbi_write_png(path, (int)sw, (int)sh, 4, frame.data(),
	                   (int)(sw * 4u)) != 0)
	{
		fprintf(stderr,
		        "[our832-witness] frame=%u dump=%d win=%ux%u bands "
		        "bar=[0,%u) drop=[%u,%u) game=[%u,%u) strip=[%u,%u) "
		        "canvas=%ux%u fpb_armed=%d p=%d menu_on=%d strip_on=%d "
		        "native_xwin=%d file=%s class=witness NOT_GAME_CONTENT\n",
		        fidx, s_dump_seq - 1, sw, sh,
		        Lw.bar.h, Lw.bar.y, Lw.drop.y + (int)Lw.drop.h,
		        Lw.game.y, Lw.game.y + (int)Lw.game.h,
		        Lw.strip.y, Lw.strip.y + (int)Lw.strip.h,
		        cw, ch, wsi_fpb_armed, wsi_fpb_p,
		        menu_on ? 1 : 0, sbp_w_on ? 1 : 0, wit_native ? 1 : 0, path);
		fflush(stderr);
	}
	else
	{
		fprintf(stderr,
		        "[our832-witness] FULLFRAME-ENCODE-FAIL frame=%u path=%s "
		        "class=witness NOT_GAME_CONTENT\n", fidx, path);
		fflush(stderr);
	}
}

/* ==== [nativeX11MenusNXM834] REAL X11 CHROME-WINDOW IMPLEMENTATION =========
 * Definitions live HERE (below render_worker_loop's preceding sections)
 * because they read the SBP806/WDI/FPB/turbo globals and vtb783_now_ns, all
 * declared above this point; the declarations ride XlibPlatform's class body.
 *
 * DRAWING CHOICE (owner brief requirement 3, "evaluate core X11 first"):
 * core-X11 GC drawing — XFillRectangle bands + XDrawString rows with the
 * server's core "fixed" font (XLoadQueryFont, fid@8 mirror verified
 * on-host: Phase-0 probe receipt 2026-12-04: fid loaded, ascent=11, cell
 * width=6 monospace, XDrawString clean). Chosen OVER a hand-mirrored XImage
 * + XPutImage blit of the law raster because every primitive here is correct
 * by construction (a wrong mirror field would silently skew pixels — the
 * exact silent-failure class this codebase's laws exist to kill), and OVER
 * Vulkan-rendered chrome because it needs zero extra swapchains and the
 * windows are genuinely separate X windows with their own event streams.
 * The row table below mirrors ijim_menu_ui_law.h's ijim_menu_rasterize row
 * draws (same strings/order/hover/marker law); the engine-side witness
 * compositor still rasterizes the SAME pure law, so any table drift is
 * visible in the witness PNG beside the window. */

bool XlibPlatform::nxm836_verify_tree(const char *phase, unsigned bar_h,
                                      unsigned strip_h)
{
	const char *ph = phase ? phase : "?";
	if (!dpy || !win)
	{
		g_note = "nxm836: X11_WINDOWS_INFEASIBLE(verify_tree: no display/top-level)";
		return false;
	}
	if (!fn.query_tree || !fn.get_window_attrs || !fn.x_free)
	{
		char buf[192];
		snprintf(buf, sizeof buf,
		         "nxm836: X11_WINDOWS_INFEASIBLE(verify_tree: XQueryTree=%d "
		         "XGetWindowAttributes=%d XFree=%d — cannot prove viewability "
		         "against the X server)",
		         fn.query_tree ? 1 : 0, fn.get_window_attrs ? 1 : 0,
		         fn.x_free ? 1 : 0);
		g_note = buf;
		return false;
	}
	std::lock_guard<std::recursive_mutex> lk(x_mtx);
	if (fn.sync)
		fn.sync(dpy);

	/* map_state reader: LP64 XWindowAttributes mirror, offsets PINNED by the
	 * Phase-0 receipt (scripts/nxm836_lane/probe_offsets.c against the real
	 * X11 headers): width@8 height@12 map_installed@88 map_state@92.
	 * Buffer sized 160B > sizeof(XWindowAttributes)=136. */
	auto read_map_state = [&](unsigned long w, int *out_w, int *out_h) -> int {
		unsigned char attrs[160] = {};
		if (!fn.get_window_attrs(dpy, w, attrs))
			return -1;
		if (out_w)
			*out_w = *reinterpret_cast<const int *>(attrs + 8);
		if (out_h)
			*out_h = *reinterpret_cast<const int *>(attrs + 12);
		return *reinterpret_cast<const int *>(attrs + 92);
	};
	/* [nativeX11MenusHalogenNXM836] SETTLE POLL — the measured WSLg law.
	 * Under Xwayland a top-level's map_state does NOT flip to IsViewable
	 * inside XMapWindow + XSync: Xwayland must round-trip the Wayland
	 * surface through commit -> configure -> map first. Measured on THIS
	 * host by scripts/nxm836_lane/mapstate_selfproof.c (receipt
	 * $IJIM_RUNS/nxm836Runs/mapstate_selfproof.txt: settles ~50 ms).
	 * Asserting with ZERO retries reads IsUnmapped and refuses a tree that is
	 * about to become perfectly viewable — which is exactly what the first
	 * NXM836 live leg did. Children settle BEHIND the parent (they sit at
	 * IsUnviewable until the parent is viewable), so the parent is settled
	 * first and the children then settle essentially immediately. */
	auto settle_viewable = [&](unsigned long w, int budget_ms) -> int {
		for (int t = 0; t <= budget_ms; t += 25)
		{
			if (fn.sync)
				fn.sync(dpy);
			if (read_map_state(w, nullptr, nullptr) == 2 /*IsViewable*/)
				return t;
			std::this_thread::sleep_for(std::chrono::milliseconds(25));
		}
		return -1;
	};
	const int top_settle_ms = settle_viewable(win, 3000);
	fprintf(stderr,
	        "[nxm836-verify] %s top=0x%lx settle_to_IsViewable=%dms "
	        "(WSLg Xwayland async-map law) class=host-chrome NOT_GAME_CONTENT\n",
	        ph, win, top_settle_ms);
	fflush(stderr);

	unsigned long root_ret = 0, parent_ret = 0;
	unsigned long *kids = nullptr;
	unsigned nkids = 0;
	if (!fn.query_tree(dpy, win, &root_ret, &parent_ret, &kids, &nkids))
	{
		char buf[192];
		snprintf(buf, sizeof buf,
		         "nxm836: X11_WINDOWS_INFEASIBLE(%s: XQueryTree(top=0x%lx) "
		         "FAILED — the X server refuses our own top-level)", ph, win);
		g_note = buf;
		return false;
	}
	auto in_tree = [&](unsigned long w) {
		for (unsigned i = 0; i < nkids; i++)
			if (kids[i] == w)
				return true;
		return false;
	};
	/* Record the WM frame (XQueryTree.parent of our top-level). Under WSLg this
	 * is the Weston decoration frame; it is the identity anchor that lets a
	 * human join our log to the window they are LOOKING AT. */
	wm_frame = parent_ret;

	struct Slot { const char *name; unsigned long id; unsigned want; };
	Slot slots[3] = {
		{ "menu", menu_win, 1u },
		{ "game", game_win, 1u },
		{ "stats", stats_win, strip_h > 0u ? 1u : 0u },
	};
	int bad = 0;
	char why[256] = {};
	for (const Slot &s : slots)
	{
		if (!s.want)
			continue;
		int cw = 0, ch = 0;
		/* settle the CHILD too (they go IsUnviewable -> IsViewable behind the
		 * parent; the parent is already settled above, so this is normally
		 * the first or second poll). */
		const int csettle = settle_viewable(s.id, 1500);
		const int ms = s.id ? read_map_state(s.id, &cw, &ch) : -1;
		const bool tree = s.id && in_tree(s.id);
		fprintf(stderr,
		        "[nxm836-verify] %s %s_win=0x%lx in_tree=%d map_state=%d "
		        "(%s) geom=%dx%d settle_to_IsViewable=%dms "
		        "law=XQueryTree+XGetWindowAttributes "
		        "class=host-chrome NOT_GAME_CONTENT\n",
		        ph, s.name, s.id, tree ? 1 : 0, ms,
		        ms == 2 ? "IsViewable" : (ms == 1 ? "IsUnviewable"
		                    : (ms == 0 ? "IsUnmapped" : "QUERY-FAILED")),
		        cw, ch, csettle);
		if (!tree || ms != 2 /*IsViewable*/)
		{
			bad++;
			snprintf(why + strlen(why), sizeof why - strlen(why),
			         " %s{in_tree=%d map_state=%d settle=%dms}", s.name,
			         tree ? 1 : 0, ms, csettle);
		}
	}
	int top_ms = read_map_state(win, nullptr, nullptr);
	fprintf(stderr,
	        "[nxm836-verify] %s top=0x%lx map_state=%d wm_frame=0x%lx "
	        "nchildren=%u class=host-chrome NOT_GAME_CONTENT\n",
	        ph, win, top_ms, wm_frame, nkids);
	fflush(stderr);
	if (fn.x_free && kids)
		fn.x_free(kids);
	if (bad || top_ms != 2)
	{
		char buf[384];
		snprintf(buf, sizeof buf,
		         "nxm836: X11_WINDOWS_INFEASIBLE(%s: %d chrome child(ren) not "
		         "in-tree-and-IsViewable:%s top_map_state=%d) — refusing to "
		         "report windows the X server does not show",
		         ph, bad, why, top_ms);
		g_note = buf;
		return false;
	}
	return true;
}

void XlibPlatform::nxm836_first_present_recheck(void)
{
	if (!chrome_native)
		return;
	static bool done = false;
	if (done)
		return;
	done = true;
	unsigned bar = 0u, strip = 0u;
	nxm834_chrome_heights(&bar, &strip);
	/* Loud, late, POST-FRAME proof: the tree is still the X server's tree and
	 * every child is still IsViewable while real pixels are on screen. A
	 * teardown between creation and first present (the NXM834 failure class)
	 * is caught HERE, not discovered by the owner's eyes. */
	if (!nxm836_verify_tree("first-present", bar, strip))
	{
		fprintf(stderr, "[nxm836-verify] FATAL first-present recheck FAILED: %s\n",
		        g_note.c_str());
		fflush(stderr);
	}
}

bool XlibPlatform::nxm834_create_children(unsigned w, unsigned h,
                                          unsigned bar_h, unsigned strip_h)
{
	/* Required core-X11 drawing symbols — a missing one is a LOUD named
	 * refusal (NXM834_X11_WINDOWS_INFEASIBLE), never a silent band fallback
	 * (owner law: a loud failure beats a quiet substitution). */
	if (!fn.create_gc || !fn.set_foreground || !fn.fill_rectangle ||
	    !fn.set_font || !fn.draw_string || !fn.load_query_font ||
	    !fn.move_resize || !fn.map_raised || !fn.destroy_window)
	{
		g_note = "nxm834: X11_WINDOWS_INFEASIBLE(missing core-X11 drawing "
		         "symbols in libX11.so.6)";
		return false;
	}
	const ijim_xwin_child_layout C =
	    ijim_xwin_children_compute(w, h, bar_h, 0u, strip_h);
	const int scr = fn.default_screen ? fn.default_screen(dpy) : 0;
	void *vis = fn.default_visual(dpy, scr);
	const int depth = fn.default_depth(dpy, scr);
	unsigned long attrs[18] = {};            /* bg/bd black, colormap below */
	attrs[3] = colormap;
	const long err0 = g_x_err_trap;
	/* GAME window first (the Vulkan surface lives HERE — requirement 4), then
	 * the menu bar, then the stats bar. */
	game_win = fn.create_window(dpy, win, C.game.x, C.game.y,
	                            int(C.game.w), int(C.game.h), 0,
	                            unsigned(depth), 1 /*InputOutput*/, vis,
	                            (1UL << 15) /*Exposure*/ | (1UL << 2) /*ButtonPress: DISMISS*/,
	                            attrs);
	menu_win = fn.create_window(dpy, win, C.menu.x, C.menu.y,
	                            int(C.menu.w), int(C.menu.h), 0,
	                            unsigned(depth), 1, vis,
	                            /* OWNER LAW (requirement 2): ButtonPressMask is
	                             * (1L<<2) — the last lane selected (1<<3)|
	                             * (1<<4) = ButtonRelease|EnterWindow and
	                             * NOTHING was ever clickable. Plus
	                             * PointerMotion(1<<6) for dropdown hover and
	                             * Exposure(1<<15) for the repaint stream. */
	                            (1UL << 2) | (1UL << 3) | (1UL << 6) | (1UL << 15),
	                            attrs);
	if (strip_h > 0u)
		stats_win = fn.create_window(dpy, win, C.stats.x, C.stats.y,
		                             int(C.stats.w), int(C.stats.h), 0,
		                             unsigned(depth), 1, vis,
		                             (1UL << 15) | (1UL << 2), attrs);
	if (fn.sync)
		fn.sync(dpy);
	if (!game_win || !menu_win || (strip_h > 0u && !stats_win) ||
	    g_x_err_trap != err0)
	{
		char buf[256];
		snprintf(buf, sizeof buf,
		         "nxm834: X11_WINDOWS_INFEASIBLE(XCreateWindow child: "
		         "top=0x%lx menu=0x%lx game=0x%lx stats=0x%lx "
		         "trapped_errs=%ld)",
		         win, menu_win, game_win, stats_win, g_x_err_trap);
		g_note = buf;
		return false;
	}
	/* Belt-and-suspenders event masks (the WDA802 lesson: one explicit
	 * XSelectInput is the reliable final state regardless of which slot the
	 * create-window mask parameter lands in). */
	if (fn.select_input)
	{
		fn.select_input(dpy, menu_win,
		                (1L << 2) | (1L << 3) | (1L << 6) | (1L << 15));
		fn.select_input(dpy, game_win, (1L << 15) | (1L << 2));
		if (stats_win)
			fn.select_input(dpy, stats_win, (1L << 15) | (1L << 2));
	}
	fn.map_raised(dpy, game_win);
	fn.map_raised(dpy, menu_win);
	if (stats_win)
		fn.map_raised(dpy, stats_win);
	if (fn.sync)
		fn.sync(dpy);
	/* [nativeX11MenusNXM836] RUNTIME TREE + VIEWABILITY CROSS-CHECK.
	 * NXM834 shipped an XQueryTree membership check; that is NOT enough. The
	 * orchestrator's measured failure (2026-12-04) was a tree that WAS created
	 * and then DESTROYED (arm_wsi rc=-3 -> front-end SDL2 fallback -> our
	 * destructor), leaving a [nxm834-win] log line whose XIDs were all
	 * BadDrawable while the window the owner actually saw was the SDL one
	 * (which had RECYCLED our font's XID 0x600008). Membership alone also
	 * passes for a child that was never mapped. So NXM836 asserts, against the
	 * SERVER, for every child: (a) enumerated under our top-level by
	 * XQueryTree, and (b) XGetWindowAttributes.map_state == IsViewable(2).
	 * It also records XQueryTree(top).parent = the WM frame that wraps us —
	 * the identity anchor that lets the engine log be joined to what an
	 * independent X client sees on screen. Any shortfall is a LOUD named
	 * refusal: the engine never reports windows the X server does not show. */
	if (!nxm836_verify_tree("post-map", bar_h, strip_h))
		return false;
	menu_gc = fn.create_gc(dpy, menu_win, 0, nullptr);
	if (strip_h > 0u)
		stats_gc = fn.create_gc(dpy, stats_win, 0, nullptr);
	if (!menu_gc || (strip_h > 0u && !stats_gc))
	{
		g_note = "nxm834: X11_WINDOWS_INFEASIBLE(XCreateGC failed)";
		return false;
	}
	xfont = fn.load_query_font(dpy, "fixed");
	if (!xfont) xfont = fn.load_query_font(dpy, "9x15");
	if (!xfont) xfont = fn.load_query_font(dpy, "6x13");
	if (!xfont)
	{
		g_note = "nxm834: X11_WINDOWS_INFEASIBLE(no loadable core font "
		         "(fixed/9x15/6x13) — XDrawString chrome impossible)";
		return false;
	}
	/* XFontStruct LP64 mirror (Xlib.h:1031-1048 verified on-host): fid@8,
	 * min_char@20, max_char@24, per_char ptr@80 (XCharStruct = lb,rb,width,
	 * asc,desc,attrs = 12 bytes), ascent@88, descent@92. Phase-0 probe
	 * receipt: this exact mirror parsed "fixed" cleanly (fid/ascent/cellw). */
	const unsigned char *fp = reinterpret_cast<const unsigned char *>(xfont);
	xfont_fid = *reinterpret_cast<const unsigned long *>(fp + 8);
	xfont_ascent = *reinterpret_cast<const int *>(fp + 88);
	{
		const unsigned mn = *reinterpret_cast<const unsigned *>(fp + 20);
		const unsigned mx = *reinterpret_cast<const unsigned *>(fp + 24);
		const unsigned char *pc =
		    *reinterpret_cast<const unsigned char *const *>(fp + 80);
		if (pc && 'A' >= mn && 'A' <= mx)
		{
			const short cw = *reinterpret_cast<const short *>(
			    pc + (size_t)'A' * 12u + 4u);   /* XCharStruct.width */
			if (cw > 0)
				xfont_cellw = cw;
		}
	}
	fn.set_font(dpy, menu_gc, xfont_fid);
	if (stats_gc)
		fn.set_font(dpy, stats_gc, xfont_fid);
	chrome_native = true;
	top_w = w; top_h = h;
	cur_menu_h = C.menu.h;
	cur_game_y = (unsigned)C.game.y;
	cur_game_h = C.game.h;
	cur_stats_h = C.stats.h;
	width = C.game.w;       /* swapchain extent = the GAME child's extent */
	height = C.game.h;
	g_nxm834_top_w.store(w, std::memory_order_relaxed);
	g_nxm834_top_h.store(h, std::memory_order_relaxed);
	g_nxm834_native.store(1, std::memory_order_relaxed);
	g_nxm836_built_once.store(1, std::memory_order_relaxed); /* sticky */
	/* PRIMARY EVIDENCE WITNESS (verification standard): every XID + geometry
	 * of the three real windows, so xwininfo -tree can be joined against the
	 * engine's own view in one place.
	 * [nativeX11MenusHalogenNXM836] TWO identity fixes vs the NXM834 line:
	 *  (1) `wm_frame=0x%lx` — the XQueryTree PARENT of our top-level, i.e.
	 *      the WM frame the owner actually sees wrapping us. NXM834 logged
	 *      only its own XIDs, so when the tree was destroyed and the SDL2
	 *      fallback window RECYCLED our font's XID, nothing in the log could
	 *      be joined to the visible window. Now the join key is explicit.
	 *  (2) the font is labelled FONT_XID=...(font,NOT-a-window) — NXM834's
	 *      `font=fid:0x600008` read a CORRECT XFontStruct.fid (offset 8,
	 *      re-pinned by scripts/nxm836_lane/probe_offsets.c) but was
	 *      indistinguishable from a WINDOW id in a tree dump, which is how
	 *      it got mis-read as "the log's font IS the real top-level". The
	 *      label kills that ambiguity permanently. */
	fprintf(stderr,
	        "[nxm836-win] top=0x%lx %ux%u wm_frame=0x%lx "
	        "menu=0x%lx %ux%u+%d+%d game=0x%lx %ux%u+%d+%d "
	        "stats=0x%lx %ux%u+%d+%d FONT_XID=0x%lx(font,NOT-a-window) "
	        "asc=%d cellw=%d law=ijim_xwin_children_compute "
	        "class=host-chrome NOT_GAME_CONTENT\n",
	        win, top_w, top_h, wm_frame,
	        menu_win, C.menu.w, C.menu.h, C.menu.x, C.menu.y,
	        game_win, C.game.w, C.game.h, C.game.x, C.game.y,
	        stats_win, C.stats.w, C.stats.h, C.stats.x, C.stats.y,
	        xfont_fid, xfont_ascent, xfont_cellw);
	fflush(stderr);
	if (fn.flush)
		fn.flush(dpy);
	return true;
}

ijim_xwin_child_layout XlibPlatform::nxm834_children_now(void)
{
	unsigned bar = 0u, drop = 0u, strip = 0u;
	{
		std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
		menu_load_cfg_locked();
		bar = (g_menu_active == 1) ? IJIM_MENU_BAR_H : 0u;
		drop = (g_menu_active == 1) ? ijim_menu_panel_h(&g_menu_ui) : 0u;
		strip = (sbp806_gate_active_snapshot() == 1)
		        ? sbp806_strip_px_snapshot() : 0u;
	}
	return ijim_xwin_children_compute(top_w, top_h, bar, drop, strip);
}

void XlibPlatform::nxm834_apply_layout(void)
{
	if (!chrome_native || !dpy)
		return;
	/* Requirement 5: on every top-level configure (and after any menu-state
	 * change that moved the dropdown depth), reposition + resize ALL THREE
	 * children from the pure law. XMoveResizeWindow is honored under
	 * WSLg/Weston (measured 2026-12-04). The GAME child's extent drives the
	 * swapchain recreate — the dropdown-insets-game law with a real resize. */
	const ijim_xwin_child_layout C = nxm834_children_now();
	bool changed = false;
	if (C.menu.w != top_w || C.menu.h != cur_menu_h)
	{
		fn.move_resize(dpy, menu_win, C.menu.x, C.menu.y, C.menu.w, C.menu.h);
		cur_menu_h = C.menu.h;
		changed = true;
		menu_x_dirty = true;
	}
	if (C.game.w != top_w || (unsigned)C.game.y != cur_game_y ||
	    C.game.h != cur_game_h)
	{
		fn.move_resize(dpy, game_win, C.game.x, C.game.y, C.game.w, C.game.h);
		cur_game_y = (unsigned)C.game.y;
		cur_game_h = C.game.h;
		changed = true;
	}
	if (stats_win && (C.stats.w != top_w || C.stats.h != cur_stats_h))
	{
		fn.move_resize(dpy, stats_win, C.stats.x, C.stats.y, C.stats.w,
		              C.stats.h);
		cur_stats_h = C.stats.h;
		changed = true;
		stats_x_dirty = true;
	}
	if (!changed)
		return;
	if (C.game.w && C.game.h &&
	    (C.game.w != width || C.game.h != height))
	{
		fprintf(stderr,
		        "[nxm834-geom] top=%ux%u menu_h=%u game=%ux%u@y=%u "
		        "stats_h=%u -> swapchain recreate law=game-child-extent "
		        "valid=%u class=host-chrome NOT_GAME_CONTENT\n",
		        top_w, top_h, cur_menu_h, C.game.w, C.game.h,
		        (unsigned)C.game.y, cur_stats_h, C.valid);
		fflush(stderr);
		width = C.game.w;
		height = C.game.h;
		resize = true;   /* Granite begin_frame() recreates at the new extent */
	}
	g_menu_dirty = true;
	if (fn.flush)
		fn.flush(dpy);
}

void XlibPlatform::nxm834_menu_button(unsigned button, int x, int y)
{
	if (g_menu_active != 1 || button != 1u /* left */)
		return;
	int act = IJIM_UIACT_NONE, screen = 0;
	{
		std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
		menu_load_cfg_locked();
		/* MENU-WINDOW-SPACE pure law (requirement 2): coordinates arrive
		 * window-relative — the bar band is [0, BAR_H), dropdown rows start
		 * at BAR_H+PAD. No cross-window hit-test math exists at all. */
		act = ijim_menu_hit(&g_menu_ui, x, y);
		screen = g_menu_ui.screen;
	}
	fprintf(stderr,
	        "[nxm834-hit] win=menu(0x%lx) click=(%d,%d) menu_h=%u screen=%d "
	        "act=%d law=ijim_menu_hit-window-space class=host-chrome "
	        "NOT_GAME_CONTENT\n",
	        menu_win, x, y, cur_menu_h, screen, act);
	fflush(stderr);
	if (act != IJIM_UIACT_NONE)
		ijim_rdp_be_menu_apply(act);
}

void XlibPlatform::nxm834_menu_motion(int x, int y)
{
	if (g_menu_active != 1)
		return;
	std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
	const int hv = ijim_menu_hover_at(&g_menu_ui, x, y);
	if (hv != g_menu_ui.hover)
	{
		g_menu_ui.hover = hv;
		g_menu_dirty = true;
		menu_x_dirty = true;
	}
}

void XlibPlatform::nxm834_dismiss_or_inert(unsigned long src_win)
{
	{
		std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
		if (g_menu_active != 1 || g_menu_ui.screen == IJIM_UI_CLOSED)
			return;
	}
	/* Real menu-bar behavior (the OUR832 law, preserved with real windows):
	 * a click on the GAME window, the STATS window or exposed top-level space
	 * dismisses an open menu. Inert while closed — and the guest pad never
	 * sees any of it (mouse stays host-only, ijim_pad_merge untouched). */
	fprintf(stderr,
	        "[nxm834-dismiss] win=0x%lx click dismisses open menu "
	        "law=IJIM_UIACT_DISMISS class=host-chrome NOT_GAME_CONTENT\n",
	        src_win);
	fflush(stderr);
	ijim_rdp_be_menu_apply(IJIM_UIACT_DISMISS);
}

void XlibPlatform::menu_x_paint(void)
{
	menu_x_dirty = false;
	g_menu_dirty = false;
	if (!chrome_native || !menu_win || !menu_gc || !dpy)
		return;
	unsigned bar = IJIM_MENU_BAR_H, drop = 0u;
	{
		std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
		menu_load_cfg_locked();
		drop = (g_menu_active == 1) ? ijim_menu_panel_h(&g_menu_ui) : 0u;
		const unsigned w = top_w;
		const unsigned oh = bar + drop;
		if (w == 0u || oh == 0u)
			return;
		/* Background: a real menu-bar window owns its WHOLE surface (the band
		 * mechanism's unpainted right-of-panel artifact cannot exist here). */
		fn.set_foreground(dpy, menu_gc, MENU_BG);
		fn.fill_rectangle(dpy, menu_win, menu_gc, 0, 0, w, oh);
		/* The "Game" label (the law's bar text; accent while open). */
		fn.set_foreground(dpy, menu_gc,
		                  g_menu_ui.screen != IJIM_UI_CLOSED ? MENU_SEL
		                                                     : MENU_FG);
		fn.draw_string(dpy, menu_win, menu_gc, 6, xfont_ascent + 3,
		              "Game", 4);
		/* Bottom hairline under the bar (the law's separator). */
		fn.set_foreground(dpy, menu_gc, 0x3a4250u);
		fn.fill_rectangle(dpy, menu_win, menu_gc, 0, bar - 1, w, 1);
		if (g_menu_active != 1 || g_menu_ui.screen == IJIM_UI_CLOSED)
			return;
		/* Dropdown panel — INSIDE this window (the law's dropdown-insets-game
		 * rule: this window grows downward, the game window below shrinks;
		 * no UI pixel ever lands on a game pixel). */
		const unsigned pw = IJIM_MENU_PANEL_W < w ? IJIM_MENU_PANEL_W : w;
		unsigned y = bar + IJIM_MENU_PAD;
		char buf[160];
		/* Row painter: highlight + marker-prefixed text. Mirrors the law's
		 * row geometry: row k at bar+PAD+16k, text at PAD+2, full-width
		 * hover highlight (ijim_menu_row paints bw-wide), baseline y+12. */
		auto paint_row = [&](unsigned ry, const char *text, int hovered,
		                     const char *marker, uint32_t fg)
		{
			if (hovered)
			{
				fn.set_foreground(dpy, menu_gc, MENU_HL);
				fn.fill_rectangle(dpy, menu_win, menu_gc, 0, ry, w,
				                  IJIM_MENU_ROW_H);
			}
			char line[160];
			snprintf(line, sizeof line, "%s%s", marker ? marker : "   ", text);
			fn.set_foreground(dpy, menu_gc, fg);
			fn.draw_string(dpy, menu_win, menu_gc, IJIM_MENU_PAD + 2,
			              (int)ry + 12, line, (int)strlen(line));
		};
		/* ROW TABLE — mirrors ijim_menu_ui_law.h ijim_menu_rasterize's row
		 * draws (same strings, same order, same hover/marker law; row counts
		 * pinned per screen by ijim_menu_rows()). */
		if (g_menu_ui.screen == IJIM_UI_MAIN)
		{
			paint_row(y, "Gamepad settings...", g_menu_ui.hover == 0, NULL, MENU_FG);
			y += IJIM_MENU_ROW_H;
			paint_row(y, "Storage settings...", g_menu_ui.hover == 1, NULL, MENU_FG);
			y += IJIM_MENU_ROW_H;
			for (int s = 0; s < 4; s++)
			{
				const int mult = (s == 0) ? IJIM_SPEED_1X
				               : (s == 1) ? IJIM_SPEED_2X
				               : (s == 2) ? IJIM_SPEED_4X : IJIM_SPEED_UNLIMITED;
				snprintf(buf, sizeof buf, "Emulation speed: %s",
				         ijim_speed_label(mult));
				paint_row(y, buf, g_menu_ui.hover == s + 2,
				          g_menu_speed == mult ? "> " : "   ", MENU_FG);
				y += IJIM_MENU_ROW_H;
			}
			paint_row(y, g_menu_fs.fullscreen ? "Disable full screen (F11)"
			                                  : "Enable full screen (F11)",
			          g_menu_ui.hover == 6, NULL, MENU_FG);
			y += IJIM_MENU_ROW_H;
			paint_row(y, "Exit", g_menu_ui.hover == 7, NULL, MENU_FG);
			return;
		}
		if (g_menu_ui.screen == IJIM_UI_GAMEPAD)
		{
			paint_row(y, "Device: Keyboard", g_menu_ui.hover == 0,
			          g_menu_bind.device == IJIM_DEV_KEYBOARD ? "> " : "   ",
			          MENU_FG);
			y += IJIM_MENU_ROW_H;
			paint_row(y, "Device: Gamepad", g_menu_ui.hover == 1,
			          g_menu_bind.device == IJIM_DEV_GAMEPAD ? "> " : "   ",
			          MENU_FG);
			y += IJIM_MENU_ROW_H;
			for (int a = 0; a < IJIM_ACT_COUNT; a++)
			{
				char row[128];
				char desc[64] = "--";
				ijim_bind_describe(&g_menu_bind.b[a], desc, sizeof desc);
				snprintf(row, sizeof row, "%-6s %s",
				         ijim_bind_action_name(a), desc);
				paint_row(y, row, g_menu_ui.hover == a + 2,
				          g_menu_ui.capture_act == a ? "> " : "   ", MENU_FG);
				y += IJIM_MENU_ROW_H;
			}
			if (g_menu_ui.capture_act >= 0)
			{
				snprintf(buf, sizeof buf,
				         "PRESS KEY OR PAD BUTTON FOR %s (ESC CANCELS)",
				         ijim_bind_action_name(g_menu_ui.capture_act));
				fn.set_foreground(dpy, menu_gc, MENU_WARN);
				fn.draw_string(dpy, menu_win, menu_gc, IJIM_MENU_PAD + 2,
				              (int)y + 12, buf, (int)strlen(buf));
				y += IJIM_MENU_ROW_H;
			}
			paint_row(y, "< Back", g_menu_ui.hover == 12, NULL, MENU_FG);
			return;
		}
		if (g_menu_ui.screen == IJIM_UI_STORAGE)
		{
			char cur[560];
			snprintf(cur, sizeof cur, "Current: %s",
			         g_menu_eep_path[0] ? g_menu_eep_path : "(none)");
			paint_row(y, cur, 0, NULL, MENU_FG);
			y += IJIM_MENU_ROW_H;
			char fld[560];
			snprintf(fld, sizeof fld, "New dir: %s%s",
			         g_menu_ui.path_buf[0] ? g_menu_ui.path_buf
			                               : "(type path)",
			         g_menu_ui.path_edit ? "_" : "");
			paint_row(y, fld, g_menu_ui.hover == 1,
			          g_menu_ui.path_edit ? "> " : "   ", MENU_FG);
			y += IJIM_MENU_ROW_H;
			paint_row(y, "ENTER saves - applies next save/load",
			          g_menu_ui.hover == 2, NULL, MENU_FG);
			y += IJIM_MENU_ROW_H;
			paint_row(y, "< Back", g_menu_ui.hover == 3, NULL, MENU_FG);
		}
		(void)pw;
	}
	if (fn.flush)
		fn.flush(dpy);
}

void XlibPlatform::stats_x_paint(void)
{
	if (!chrome_native || !stats_win || !stats_gc || !dpy)
		return;
	if (g_sbp806_active != 1)
		return;
	const uint64_t now = vtb783_now_ns();
	if (!stats_x_dirty && now - stats_x_epoch_ns < SBP806_REFRESH_MIN_NS)
		return;
	stats_x_epoch_ns = now;
	stats_x_dirty = false;
	/* Pump-local rate rings fed from the SAME live counters the present
	 * thread's rings read (the present thread owns its own ring instances
	 * for the witness band — no shared mutable state between threads). */
	sbp806_ring_push(&stats_ring_host, now,
	                 g_sbp806_host_presents.load(std::memory_order_relaxed));
	sbp806_ring_push(&stats_ring_vi, now,
	                 g_sbp806_vi_feed.load(std::memory_order_relaxed));
	sbp806_metrics m = {};
	m.host_fps       = sbp806_ring_rate(&stats_ring_host);
	m.vi_rate        = sbp806_ring_rate(&stats_ring_vi);
	m.field          = g_sbp806_cur_field.load(std::memory_order_relaxed);
	m.deint_kind     = g_sbp806_deint_kind.load(std::memory_order_relaxed);
	m.weave_presents = g_wdi791_weave_frames.load(std::memory_order_relaxed);
	m.bob_presents   = g_fpb786_frames.load(std::memory_order_relaxed);
	const uint64_t ser = g_wdi802_serrate_presents.load(std::memory_order_relaxed);
	m.raw_presents   = (ser > m.weave_presents + m.bob_presents)
	                   ? ser - (m.weave_presents + m.bob_presents) : 0ull;
	m.turbo_on       = g_turbo_runtime.load(std::memory_order_relaxed) != 0;
	m.win_w          = top_w;   /* FULL top-level extent (the law's WIN term) */
	m.win_h          = top_h;
	char line[SBP806_MAX_CHARS + 1];
	const unsigned len = sbp806_format_line(&m, line, sizeof line);
	const unsigned w = top_w, h = cur_stats_h;
	if (w == 0u || h == 0u || len == 0u)
		return;
	const int baseline = (int)(h / 2u + (unsigned)xfont_ascent / 2u);
	fn.set_foreground(dpy, stats_gc,
	                  (SBP806_COL_BG_R << 16) | (SBP806_COL_BG_G << 8) |
	                  SBP806_COL_BG_B);
	fn.fill_rectangle(dpy, stats_win, stats_gc, 0, 0, w, h);
	fn.set_foreground(dpy, stats_gc,
	                  (SBP806_COL_FG_R << 16) | (SBP806_COL_FG_G << 8) |
	                  SBP806_COL_FG_B);
	fn.draw_string(dpy, stats_win, stats_gc, 6, baseline, line, (int)len);
	if (m.turbo_on)
	{
		/* The law's amber re-strike over the "TURBO ON" run. */
		const char *hit = strstr(line, "TURBO ON");
		if (hit)
		{
			const unsigned idx = (unsigned)(hit - line);
			fn.set_foreground(dpy, stats_gc,
			                  (SBP806_COL_HI_R << 16) |
			                  (SBP806_COL_HI_G << 8) | SBP806_COL_HI_B);
			fn.draw_string(dpy, stats_win, stats_gc,
			              6 + (int)(idx * (unsigned)xfont_cellw), baseline,
			              hit, (int)strlen(hit));
		}
	}
	if (fn.flush)
		fn.flush(dpy);
}

void XlibPlatform::nxm834_x_err_witness(void)
{
	if (g_x_err_trap != last_x_err_seen)
	{
		last_x_err_seen = g_x_err_trap;
		fprintf(stderr,
		        "[nxm834-chrome] trapped async X errors=%ld top=0x%lx "
		        "menu=0x%lx game=0x%lx stats=0x%lx class=host-chrome "
		        "NOT_GAME_CONTENT\n",
		        g_x_err_trap, win, menu_win, game_win, stats_win);
		fflush(stderr);
	}
}

/* [newspaperPresentBisect] TRUE PRESENT READBACK (_DBG class, env-gated).
 * IJIM_DBG_PRESENTCAP_DIR=<dir> arms it; IJIM_DBG_PRESENTCAP_LO/HI bound the
 * presented-field ordinal range captured (defaults 4990..5020 inclusive).
 * Unlike our832_witness_maybe_dump (a CPU twin re-rendered from the scanout
 * texture, which by construction cannot observe a GPU blit defect), this
 * copies the ACTUAL swapchain image inside the present command buffer —
 * after end_render_pass, before vkQueuePresent — so the PNG carries exactly
 * what the executed present program wrote (viewport fit, sampler law,
 * weave/bob/passthrough fragment as compiled for THIS device), minus only
 * compositor/display scaling. UNSET => one cached-bool check, zero overhead.
 * The caller submits with a fence and drains via presentcap_drain. */
static int presentcap_wanted(unsigned fidx)
{
	static int s_armed = -1;
	static unsigned s_lo = 4990u, s_hi = 5020u;
	if (s_armed < 0)
	{
		const char *d = getenv("IJIM_DBG_PRESENTCAP_DIR");
		s_armed = (d && d[0] != '\0') ? 1 : 0;
		if (const char *v = getenv("IJIM_DBG_PRESENTCAP_LO"))
			s_lo = (unsigned)strtoul(v, nullptr, 10);
		if (const char *v = getenv("IJIM_DBG_PRESENTCAP_HI"))
			s_hi = (unsigned)strtoul(v, nullptr, 10);
	}
	return s_armed && fidx >= s_lo && fidx <= s_hi;
}

static bool presentcap_copy_into_cmd(Vulkan::CommandBuffer &cmd,
                                     Vulkan::Device &dev,
                                     Vulkan::BufferHandle &stage,
                                     unsigned *out_w, unsigned *out_h,
                                     VkFormat *out_fmt)
{
	Vulkan::ImageView &sv = dev.get_swapchain_view();
	const Vulkan::Image &img = sv.get_image();
	const VkFormat fmt = sv.get_format();
	if (fmt != VK_FORMAT_R8G8B8A8_UNORM && fmt != VK_FORMAT_B8G8R8A8_UNORM &&
	    fmt != VK_FORMAT_R8G8B8A8_SRGB && fmt != VK_FORMAT_B8G8R8A8_SRGB)
	{
		fprintf(stderr, "[presentcap] SKIP unsupported swapchain fmt=%d "
		        "class=witness NOT_GAME_CONTENT\n", (int)fmt);
		fflush(stderr);
		return false;
	}
	const unsigned w = img.get_width(), h = img.get_height();
	if (!w || !h)
		return false;
	Vulkan::BufferCreateInfo bi;
	bi.size = (size_t)w * h * 4u;
	bi.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
	bi.domain = Vulkan::BufferDomain::CachedHost;
	stage = dev.create_buffer(bi, nullptr);
	if (!stage)
		return false;
	const VkImageLayout slay = img.get_swapchain_layout();
	cmd.image_barrier(img, slay, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
	                  VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
	                  VK_ACCESS_MEMORY_READ_BIT,
	                  VK_PIPELINE_STAGE_2_COPY_BIT,
	                  VK_ACCESS_TRANSFER_READ_BIT);
	VkBufferImageCopy copy = {};
	copy.imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 };
	copy.imageExtent = { (int)w, (int)h, 1 };
	cmd.copy_image_to_buffer(*stage, img, 1, &copy);
	cmd.image_barrier(img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, slay,
	                  VK_PIPELINE_STAGE_2_COPY_BIT,
	                  VK_ACCESS_TRANSFER_READ_BIT,
	                  VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
	                  VK_ACCESS_MEMORY_READ_BIT);
	if (out_w) *out_w = w;
	if (out_h) *out_h = h;
	if (out_fmt) *out_fmt = fmt;
	return true;
}

static void presentcap_drain(Vulkan::Device &dev,
                             Vulkan::BufferHandle &stage,
                             unsigned fidx, unsigned w, unsigned h,
                             VkFormat fmt)
{
	const char *dir = getenv("IJIM_DBG_PRESENTCAP_DIR");
	if (!dir || !stage || !w || !h)
		return;
	void *mapped = dev.map_host_buffer(*stage, Vulkan::MEMORY_ACCESS_READ_BIT);
	if (!mapped)
	{
		fprintf(stderr, "[presentcap] MAP-FAIL field=%u class=witness "
		        "NOT_GAME_CONTENT\n", fidx);
		fflush(stderr);
		return;
	}
	const bool bgra = (fmt == VK_FORMAT_B8G8R8A8_UNORM ||
	                   fmt == VK_FORMAT_B8G8R8A8_SRGB);
	std::vector<uint8_t> rgba((size_t)w * h * 4u);
	const uint8_t *src = static_cast<const uint8_t *>(mapped);
	if (bgra)
	{
		for (size_t i = 0; i + 3 < (size_t)w * h * 4u; i += 4)
		{
			rgba[i + 0] = src[i + 2];
			rgba[i + 1] = src[i + 1];
			rgba[i + 2] = src[i + 0];
			rgba[i + 3] = src[i + 3];
		}
	}
	else
		memcpy(rgba.data(), src, rgba.size());
	dev.unmap_host_buffer(*stage, Vulkan::MEMORY_ACCESS_READ_BIT);
	char path[600];
	snprintf(path, sizeof path, "%s/presentcap_f%u_%ux%u_fmt%d.png",
	         dir, fidx, w, h, (int)fmt);
	if (stbi_write_png(path, (int)w, (int)h, 4, rgba.data(),
	                   (int)(w * 4u)) != 0)
	{
		fprintf(stderr, "[presentcap] field=%u %ux%u fmt=%d bgra_swap=%d "
		        "file=%s law=swapchain-image-copy-pre-present "
		        "class=witness NOT_GAME_CONTENT\n",
		        fidx, w, h, (int)fmt, bgra ? 1 : 0, path);
	}
	else
		fprintf(stderr, "[presentcap] ENCODE-FAIL field=%u path=%s\n", fidx, path);
	fflush(stderr);
}

static void render_worker_loop()
{
	/* [perfRealtime] Register this worker as Granite thread 0 (strictly
	 * serialized with main thread via render_wait_idle, so no concurrent
	 * Vulkan::Device command-pool access ever occurs). */
	Util::register_thread_index(0);
	/* [weaveDeinterlaceDefaultWDI791] Per-worker-run prior-field holds: fresh on
	 * every (re-)start (render_worker_stop at reset_state bounds their
	 * lifetime), so no pairing state can leak across re-arms. Only one of the
	 * two is ever touched in a run (WSI vs PNG-gate worker branches). */
	Vulkan::ImageHandle  wdi_prev_img;
	int                  wdi_prev_img_par = -1;
	std::vector<uint8_t> wdi_prev_buf;
	int                  wdi_prev_buf_par = -1;
	unsigned             wdi_prev_bw = 0, wdi_prev_bh = 0;
	/* [saveLoadCorruptFix] Live-load generation stamped on the holds above:
	 * sampled at every job dequeue; a change (invalidate ran while this
	 * worker was idle between jobs) drops both holds so this job bobs and
	 * re-anchors instead of weaving against a pre-load-scene field. */
	uint64_t             wdi_hold_gen = 0;
	for (;;)
	{
		unsigned fidx = 0;
		RDP::ScanoutOptions jopts;
		int bpar = -1;                     /* [fieldPresentBobFPB786] job anchor */
		int wsi_fpb_armed = 0;
		int wsi_fpb_p = -1;
		int wdi_job_wsi = 0;               /* [wdi791] paired-weave job flags   */
		int wdi_job_png = 0;
		bool is_wsi_job = false;
		{
			std::unique_lock<std::mutex> lk(st.render_mtx);
			st.render_cv.wait(lk, [] {
				return st.render_stop || st.render_busy.load(std::memory_order_relaxed);
			});
			if (st.render_stop) break;
			fidx          = st.job_frame_index;
			jopts         = st.job_opts;
			bpar          = st.fpb_job_parity;
			wsi_fpb_armed = st.wsi_job_fpb_armed;
			wsi_fpb_p     = st.wsi_job_fpb_p;
			wdi_job_wsi   = st.wdi_job_weave_wsi;
			wdi_job_png   = st.wdi_job_weave_png;
			is_wsi_job    = (st.sink == SINK_WSI && st.wsi != nullptr);
		}
		/* [saveLoadCorruptFix] Drop weave holds across a live load: the
		 * retained prior field belongs to the pre-load scene. Bob/re-anchor
		 * this job (both WSI texture and PNG buffer holds). */
		{
			const uint64_t jgen = g_load_gen.load(std::memory_order_acquire);
			if (jgen != wdi_hold_gen)
			{
				wdi_prev_img.reset();
				wdi_prev_img_par = -1;
				wdi_prev_buf.clear();
				wdi_prev_buf_par = -1;
				wdi_prev_bw = wdi_prev_bh = 0;
				wdi_hold_gen = jgen;
			}
		}
		if (is_wsi_job)
		{
			/* [resizeWeaveCorruptionFix] A pending surface resize (drag)
			 * invalidates the retained prior-field texture as an immediate
			 * predecessor: drop the hold so this job bobs and re-anchors.
			 * should_resize() is cleared by Granite when the swapchain is
			 * recreated inside begin_frame() below. */
			if (st.platform && st.platform->should_resize())
			{
				wdi_prev_img.reset();
				wdi_prev_img_par = -1;
			}
			/* [turboToggleOffStallTTO794] reconcile live present mode HERE —
			 * WSI-owner thread, index-free frame boundary (see law comment at
			 * thk789_apply_live_vsync). No-op unless a turbo flip is pending. */
			thk789_apply_live_vsync();
			/* [ownerUiRegressionFixOUR832] DISJOINT-BAND LAYOUT (owner law:
			 * "three disjoint vertical regions that each own their own pixels;
			 * the game image must NEVER be covered by UI pixels"). Compose the
			 * chrome rasters OUTSIDE any render pass (create_image stages
			 * through a private submit), then derive EVERY band rect from the
			 * pure ijim_layout_compute() law:
			 *   [menu bar][dropdown band][game viewport][stats band]
			 * The game viewport is INSET by exactly bar+drop rows (dropdown
			 * open) or bar rows (closed) — the OUM829 "opaque dropdown drawn
			 * OVER the game image rows" mechanism is RETIRED: no UI pixel can
			 * land on a game pixel, and the game blit is uniform-scale fitted
			 * (letterboxed) inside its band so the N64 image is never squashed
			 * either. Degenerate extents bow ALL chrome out (valid=0 => the
			 * game fills the window, the pre-chrome posture). */
			VkViewport sband_w = {};
			bool sbp_w_on = false;
			VkViewport menu_vp = {};
			bool menu_on = false;
			ijim_window_layout lay = ijim_layout_compute(0u, 0u, 0u, 0u, 0u);
			if (st.platform && st.platform->is_external_ui())
			{
				/* External SDL3 + Dear ImGui UI owns chrome: skip all legacy
				 * CPU-rasterized bitmap overlays and reserve disjoint insets
				 * for the ImGui menu bar and bottom status bar. */
				const unsigned sw = st.platform->get_surface_width();
				const unsigned sh = st.platform->get_surface_height();
				unsigned top_px = 0u, bot_px = 0u;
				st.platform->get_ext_ui_insets(&top_px, &bot_px);
				lay = ijim_layout_compute(sw, sh, top_px, 0u, bot_px);
			}
			else if (st.platform)
			{
				const unsigned sw = st.platform->get_surface_width();
				const unsigned sh = st.platform->get_surface_height();
				unsigned bar_px = 0u, drop_px = 0u, strip_px = 0u;
				/* [nativeX11MenusNXM834] OWNER DESIGN OVERRIDE: on the
				 * real-X11-chrome posture the menu bar + stats bar are REAL
				 * X windows owning their own pixels — the game swapchain is
				 * CHROME-FREE (the game blit fills it; the game image can
				 * never be covered by UI pixels because the chrome pixels
				 * live in sibling windows). The compose calls below KEEP
				 * running: they feed the witness compositor + the GPU
				 * capture hook (the engine-side pixel channel — X-side
				 * capture is dead under WSLg, measured). */
				const bool native_x =
				    st.platform->chrome_native_x_windows();
				if (g_sbp806_active == 1)
				{
					/* [statusBarPresentSBP806] stats band: compose <=4 Hz from
					 * the live counter rings; the band owns its own rows. */
					sbp806_compose_if_due(st.wsi->get_device(), sw,
					                      g_sbp806_strip_px, sw, sh);
					strip_px = native_x ? 0u : g_sbp806_strip_px;
				}
				if (g_menu_active == 1)
				{
					/* [ownerMenuUiOUM829->OUR832] menu bar+dropdown raster:
					 * composed height = BAR_H + open-panel px; the returned
					 * height is the EXACT drawn drop depth fed to the law. */
					const unsigned oh = menu_compose_overlay(
						st.wsi->get_device(), sw, sh);
					if (native_x)
					{
						/* The real menu WINDOW owns these pixels now. */
						bar_px = drop_px = 0u;
					}
					else if (oh > 0u && g_menu_overlay_img &&
					    g_menu_overlay_w == sw)
					{
						bar_px = IJIM_MENU_BAR_H;
						drop_px = oh - IJIM_MENU_BAR_H;
						our832_menu_refusal_witness(nullptr, sw, sh,
						                            bar_px, drop_px);
					}
					else
					{
						/* [our832] item-3 cure: NEVER silent again — name the
						 * refusal class on the state change. */
						our832_menu_refusal_witness(
						    oh == 0u ? "compose-degenerate(oh>sh)"
						    : !g_menu_overlay_img ? "no-overlay-image"
						    : "overlay-width-mismatch",
						    sw, sh, 0u, 0u);
					}
				}
				/* [ownerUiRegressionFixOUR832 _DBG CAPTURE HOOK —
				 * orchestrator-mandated engine-side screenshot for the
				 * owner's Direct-VK path]: GPU readback of the EXACT band
				 * textures this present is about to draw, written as PNGs
				 * through the engine's own stbi encoder. Runs at the ONE
				 * deterministic layout point — right after compose, BEFORE
				 * begin_frame samples anything (the overlay is fresh-composed
				 * every frame; the strip band image is last sampled to
				 * SHADER_READ_ONLY by the previous frame's pass). X-side
				 * capture is DEAD on this WSLg/Weston stack (measured:
				 * GetImage BadMatches on window+frame+root, Composite
				 * redirect refused — the compositor holds the pixels), so
				 * this hook is the ONLY way the owner's path gets verifiable
				 * pixels. UNSET sentinel => zero bytes, zero overhead. */
				if (our832_witness_sentinel())
				{
					static int s_gpu_n = 0;
					s_gpu_n++;
					if ((s_gpu_n & 3) == 0 && s_gpu_n / 4 <= 400)
					{
						const char *wdir = getenv("IJIM_DBG_OUR832_DUMPDIR");
						if (wdir && wdir[0])
						{
							std::vector<uint8_t> px;
							unsigned pw = 0, ph = 0;
							char gpath[600];
							const int seq = s_gpu_n / 4;
							bool ok = g_menu_overlay_img &&
							          our832_gpu_readback_rgba(st.wsi->get_device(),
							                                   *g_menu_overlay_img,
							                                   px, &pw, &ph);
							if (ok)
							{
								snprintf(gpath, sizeof gpath,
								         "%s/our832_gpu_overlay_%05d_%ux%u.png",
								         wdir, seq, pw, ph);
								ok = stbi_write_png(gpath, (int)pw, (int)ph, 4,
								                     px.data(),
								                     (int)(pw * 4u)) != 0;
							}
							if (ok)
							{
								fprintf(stderr,
								        "[our832-capture] gpu-overlay-readback "
								        "seq=%d %ux%u -> %s class=witness "
								        "NOT_GAME_CONTENT\n",
								        seq, pw, ph, gpath);
							}
							else
							{
								fprintf(stderr,
								        "[our832-capture] overlay-readback "
								        "FAILED seq=%d (image=%p) class=witness "
								        "NOT_GAME_CONTENT\n",
								        seq, (void *)g_menu_overlay_img.get());
							}
							fflush(stderr);
							px.clear();
							pw = ph = 0;
							ok = g_sbp806_band_img &&
							     our832_gpu_readback_rgba(st.wsi->get_device(),
							                              *g_sbp806_band_img,
							                              px, &pw, &ph);
							if (ok)
							{
								snprintf(gpath, sizeof gpath,
								         "%s/our832_gpu_strip_%05d_%ux%u.png",
								         wdir, seq, pw, ph);
								ok = stbi_write_png(gpath, (int)pw, (int)ph, 4,
								                     px.data(),
								                     (int)(pw * 4u)) != 0;
							}
							if (ok)
							{
								fprintf(stderr,
								        "[our832-capture] gpu-strip-readback "
								        "seq=%d %ux%u -> %s class=witness "
								        "NOT_GAME_CONTENT\n",
								        seq, pw, ph, gpath);
							}
							else
							{
								fprintf(stderr,
								        "[our832-capture] strip-readback "
								        "FAILED seq=%d (image=%p) class=witness "
								        "NOT_GAME_CONTENT\n",
								        seq, (void *)g_sbp806_band_img.get());
							}
							fflush(stderr);
						}
					}
				}
				lay = ijim_layout_compute(sw, sh, bar_px, drop_px, strip_px);
				if (!lay.valid &&
				    (g_menu_active == 1 || g_sbp806_active == 1))
				{
					/* [our832] item-3 cure: chrome requested but the window
					 * cannot hold the bands — bowing out is honest, doing it
					 * SILENTLY is not. */
					our832_menu_refusal_witness(
					    "layout-degenerate(chrome bows out)", sw, sh,
					    bar_px, drop_px);
					our832_strip_refusal_witness(
					    "layout-degenerate(chrome bows out)", sw, sh,
					    strip_px);
				}
				if (lay.valid)
				{
					if (bar_px > 0u)
					{
						menu_vp.x = 0.f;
						menu_vp.y = 0.f;
						menu_vp.width = (float)sw;
						menu_vp.height = (float)(lay.bar.h + lay.drop.h);
						menu_vp.minDepth = 0.f;
						menu_vp.maxDepth = 1.f;
						menu_on = true;   /* bar+drop bands: menu-owned pixels */
					}
					if (strip_px > 0u)
					{
						sband_w.x = 0.f;
						sband_w.y = (float)lay.strip.y;
						sband_w.width = (float)sw;
						sband_w.height = (float)lay.strip.h;
						sband_w.minDepth = 0.f;
						sband_w.maxDepth = 1.f;
						sbp_w_on = true;  /* stats band: strip-owned pixels    */
					}
				}
				/* !valid => chrome bows out: game fills the window (degenerate
				 * extents keep the pre-chrome posture honestly). */
			}
			bool began = false;
			{
				P570Scope s_b(p570_wsi_beg);
				began = st.wsi->begin_frame();
			}
			if (began)
			{
				Vulkan::ImageHandle image;
				{
					P570Scope s_sc(p570_wsi_scan);
					gdither_seed_frame(fidx); /* [gammaDitherFix] */
					image = st.processor->scanout(jopts);
				}
				{
					P570Scope s_e(p570_wsi_end);
					Vulkan::ResourceLayout vertex_layout = {};
					Vulkan::ResourceLayout fragment_layout = {};
					fragment_layout.output_mask = 1 << 0;
					fragment_layout.sets[0].sampled_image_mask = 1 << 0;
					const uint32_t *fs = fragment_spirv;
					size_t fs_sz = sizeof(fragment_spirv);
					bool wdi_wsi_draw = false;
					if (image && wsi_fpb_armed)
					{
						/* [weaveDeinterlaceDefaultWDI791] WEAVE-first program
						 * pick (still inside s_e, upstream of the single
						 * request_program call site per the FPB merge-seam
						 * law): paired+held => weave blob with the prior field
						 * bound at binding 1; else the FPB bob blob; else the
						 * untouched passthrough. */
						size_t bsz = 0;
						const uint32_t *blob = nullptr;
						/* [resizeWeaveCorruptionFix] Immediate-predecessor parity
						 * is REQUIRED: the phase-corrected weave samples the
						 * prior texture at r^1, which is a FRESH row only when
						 * the hold's parity is opposite this field's. A
						 * same-parity hold (post-coalesce / post-failed-present
						 * 2-fields-old partner) samples the prior's ABSENT
						 * rows — alpha-0, and black where upstream blend never
						 * filled them — producing the owner-visible alternate
						 * black scanlines. Bob safely instead; the next
						 * consecutive field re-anchors and weaves. */
						if (wdi_job_wsi && wdi_prev_img &&
						    wdi_prev_img_par == (wsi_fpb_p ^ 1) &&
						    wdi_prev_img->get_height() == image->get_height() &&
						    wdi_prev_img->get_width() == image->get_width())
						{
							blob = wdi791_weave_frag_blob(image->get_height(),
							                              wsi_fpb_p, &bsz);
							if (blob != nullptr)
							{
								fragment_layout.sets[0].sampled_image_mask |= 1 << 1;
								wdi_wsi_draw = true;
							}
						}
						if (!wdi_wsi_draw)
							blob = fpb786_frag_blob(image->get_height(),
							                        wsi_fpb_p, &bsz);
						if (blob != nullptr)
						{
							fs = blob;
							fs_sz = bsz;
							if (wdi_wsi_draw)
							{
								g_wdi791_weave_frames.fetch_add(1,
								                                std::memory_order_relaxed);
								g_wdi791_weave_rows.fetch_add(image->get_height() / 2u,
								                              std::memory_order_relaxed);
							}
							else
							{
								g_fpb786_frames.fetch_add(1, std::memory_order_relaxed);
								g_fpb786_rows.fetch_add(image->get_height() / 2u,
								                        std::memory_order_relaxed);
								/* [interlaceGateFix fix 5] fallback witness:
								 * bob drawn while weave posture selected. */
								if (wdi791_deint_mode() == WDI791_MODE_WEAVE)
									g_wdi791_fallback_bob.fetch_add(1, std::memory_order_relaxed);
							}
						}
					}
					auto *program = st.wsi->get_device().request_program(
							vertex_spirv, sizeof(vertex_spirv), fs, fs_sz,
							&vertex_layout, &fragment_layout);
					auto &vkdev = st.wsi->get_device();
					auto cmd = vkdev.request_command_buffer();
					auto rp = vkdev.get_swapchain_render_pass(Vulkan::SwapchainRenderPass::ColorOnly);
					ijim_rdp_be_ext_vk_t ext_vk = {};
					const bool ext_ui = st.platform && st.platform->is_external_ui();
					if (ext_ui)
					{
						const auto &qi = vkdev.get_queue_info();
						ext_vk.vk_instance         = reinterpret_cast<void *>(vkdev.get_instance());
						ext_vk.vk_phys_dev         = reinterpret_cast<void *>(vkdev.get_physical_device());
						ext_vk.vk_device           = reinterpret_cast<void *>(vkdev.get_device());
						ext_vk.vk_queue            = reinterpret_cast<void *>(qi.queues[Vulkan::QUEUE_INDEX_GRAPHICS]);
						ext_vk.queue_family        = qi.family_indices[Vulkan::QUEUE_INDEX_GRAPHICS];
						ext_vk.swapchain_vk_format = static_cast<uint32_t>(vkdev.get_swapchain_view().get_format());
						ext_vk.vk_cmd              = reinterpret_cast<void *>(cmd->get_command_buffer());
						ext_vk.min_image_count     = 2u;
						ext_vk.image_count         = 3u;
						ext_vk.fb_w                = st.platform->get_surface_width();
						ext_vk.fb_h                = st.platform->get_surface_height();
						st.platform->ext_pre_render_ui_vk(ext_vk);
					}
					cmd->begin_render_pass(rp);
					VkViewport vp = cmd->get_viewport();
					/* Sync external-UI disjoint layout against the ACTUAL
					 * acquired swapchain viewport (post begin_frame) so a
					 * resize frame never uses pre-recreate surface extents. */
					if (ext_ui && vp.width > 0.f && vp.height > 0.f)
					{
						unsigned top_px = 0u, bot_px = 0u;
						st.platform->get_ext_ui_insets(&top_px, &bot_px);
						lay = ijim_layout_compute((unsigned)vp.width,
						                          (unsigned)vp.height,
						                          top_px, 0u, bot_px);
					}
					/* [ownerUiRegressionFixOUR832] GAME viewport = the layout's
					 * game band, disjoint from every UI band by construction.
					 * The swapchain extent equals the platform extent by
					 * construction (Granite sizes it from the surface); should
					 * a driver clamp ever disagree, ALL bands bow out and the
					 * game fills the swapchain (the pre-chrome posture) — the
					 * layout never claims pixels it does not own. */
					VkViewport gvp = vp;
					if (lay.valid &&
					    (float)lay.game.y >= vp.y - 0.5f &&
					    (float)(lay.game.y + (int)lay.game.h) <=
					        vp.y + vp.height + 0.5f)
					{
						gvp.x = 0.f;
						gvp.y = (float)lay.game.y;
						gvp.width = vp.width;
						gvp.height = (float)lay.game.h;
					}
					else
					{
						lay.valid = 0u;
						menu_on = false;
						sbp_w_on = false;
					}
					cmd->set_program(program);
					cmd->set_opaque_state();
					cmd->set_depth_test(false, false);
					cmd->set_cull_mode(VK_CULL_MODE_NONE);
					if (image)
					{
						/* [ownerUiRegressionFixOUR832] UNIFORM-SCALE (letterbox)
						 * fit of the N64 canvas inside the game band: the image
						 * is never squashed (aspect preserved) and never
						 * covered (the fit rect lives strictly inside the band,
						 * whose unused sides show the swapchain's black clear).
						 * Exact-aspect extents yield the exact band rect =>
						 * byte-identical blit geometry to the pre-OUR832 sites. */
						const bool deint_blob_on = (fs != fragment_spirv);
						int fx = 0, fy = 0;
						unsigned fw = 0, fh = 0;
						VkViewport bvp = gvp;
						if (ijim_layout_fit((unsigned)gvp.width,
						                    (unsigned)gvp.height,
						                    image->get_width(),
						                    image->get_height(),
						                    &fx, &fy, &fw, &fh))
						{
							bvp.x = gvp.x + (float)fx;
							bvp.y = gvp.y + (float)fy;
							bvp.width = (float)fw;
							bvp.height = (float)fh;
						}
						/* SAMPLER LAW: the row-exact FPB/WDI deinterlace
						 * compositors keep the shipped LinearClamp posture at
						 * exact 1:1 (samplers agree to fp epsilon there) and
						 * switch to NearestClamp under any non-1:1 fit, so
						 * bilinear filtering can never smear neighbouring
						 * parity rows into the woven result. Progressive
						 * passthrough stays LinearClamp always (unchanged). */
						const auto gsampler =
						    ijim_layout_need_nearest(deint_blob_on, fw, fh,
						                             image->get_width(),
						                             image->get_height())
						    ? Vulkan::StockSampler::NearestClamp
						    : Vulkan::StockSampler::LinearClamp;
						cmd->set_texture(0, 0, image->get_view(), gsampler);
						if (wdi_wsi_draw)   /* [wdi791] prior-field temporal partner */
							cmd->set_texture(0, 1, wdi_prev_img->get_view(),
							                 gsampler);
						cmd->set_viewport(bvp);
						cmd->draw(3);
						st.wsi_job_w = image->get_width();
						st.wsi_job_h = image->get_height();
					}
					/* [statusBarPresentSBP806] Classification of THIS present, read
					 * off the program that was actually selected above (fs differs
					 * from the passthrough blob iff a bob/weave variant drew): no
					 * extra state, zero edits inside the FPB/WDI pick blocks. */
					sbp806_note_deint(!image || !wsi_fpb_armed ? SBP806_DEINT_PROG
					                  : wdi_wsi_draw          ? SBP806_DEINT_WEAVE
					                  : fs != fragment_spirv   ? SBP806_DEINT_BOB
					                                           : SBP806_DEINT_RAW);
					if (sbp_w_on && g_sbp806_band_img)
					{
						Vulkan::ResourceLayout slay = {};
						slay.output_mask = 1 << 0;
						slay.sets[0].sampled_image_mask = 1 << 0;
						auto *sprog = st.wsi->get_device().request_program(
								vertex_spirv, sizeof(vertex_spirv),
								fragment_spirv, sizeof(fragment_spirv),
								&vertex_layout, &slay);
						cmd->set_program(sprog);
						cmd->set_texture(0, 0, g_sbp806_band_img->get_view(),
						                 Vulkan::StockSampler::LinearClamp);
						cmd->set_viewport(sband_w);
						cmd->draw(3);   /* same fullscreen triangle, band viewport */
					}
					/* [ownerUiRegressionFixOUR832] Draw the menu bar (+ open
					 * dropdown) into its OWN bands [0, bar+drop): the game
					 * blit above lives strictly below them, so this is a
					 * band-owned draw, NOT an overlay over game pixels (the
					 * OUM829 mechanism the owner rejected). Same passthrough
					 * program + fullscreen-triangle-with-viewport idiom as
					 * the status strip. */
					if (menu_on && g_menu_overlay_img)
					{
						Vulkan::ResourceLayout mlay = {};
						mlay.output_mask = 1 << 0;
						mlay.sets[0].sampled_image_mask = 1 << 0;
						auto *mprog = st.wsi->get_device().request_program(
								vertex_spirv, sizeof(vertex_spirv),
								fragment_spirv, sizeof(fragment_spirv),
								&vertex_layout, &mlay);
						cmd->set_program(mprog);
						cmd->set_texture(0, 0, g_menu_overlay_img->get_view(),
						                 Vulkan::StockSampler::NearestClamp);
						cmd->set_viewport(menu_vp);
						cmd->draw(3);
					}
					if (ext_ui)
					{
						ext_vk.vk_cmd = reinterpret_cast<void *>(cmd->get_command_buffer());
						st.platform->ext_render_ui_vk(ext_vk);
					}
					cmd->end_render_pass();
					/* [newspaperPresentBisect] true present readback: copy the
					 * swapchain image (this cmd, pre-present) when armed for
					 * this field; fence-wait before end_frame so the drain
					 * reads completed GPU work. Unarmed => untouched path. */
					{
						Vulkan::BufferHandle pcap_stage;
						unsigned pcap_w = 0, pcap_h = 0;
						VkFormat pcap_fmt = VK_FORMAT_UNDEFINED;
						if (presentcap_wanted(fidx) &&
						    presentcap_copy_into_cmd(*cmd,
						                             st.wsi->get_device(),
						                             pcap_stage, &pcap_w,
						                             &pcap_h, &pcap_fmt))
						{
							Vulkan::Fence pfence;
							st.wsi->get_device().submit(cmd, &pfence);
							pfence->wait();
							presentcap_drain(st.wsi->get_device(), pcap_stage,
							                 fidx, pcap_w, pcap_h, pcap_fmt);
						}
						else
							st.wsi->get_device().submit(cmd);
					}
					st.wsi->end_frame();
					sbp806_note_host_present(); /* [sbp806] HOST-FPS source counts
					                           * REAL swapchain completions only  */
					/* [ownerUiRegressionFixOUR832 _DBG] full-frame witness dump
					 * (sentinel-gated; see the compositor's law comment). Runs
					 * AFTER the present: the witness readback is a SECOND scanout
					 * finalization of the same frame state through the engine's
					 * own async-buffer machinery — evidence legs only. */
					our832_witness_maybe_dump(st.wsi->get_device(), fidx, lay,
					                          menu_on, sbp_w_on, wsi_fpb_armed,
					                          wsi_fpb_p, jopts);
					/* [nativeX11MenusHalogenNXM836] POST-PRESENT TREE RECHECK:
					 * one-shot, self-guarded. NXM834 proved its tree only at
					 * CREATION; the owner-visible failure was a tree that died
					 * afterwards (arm refusal -> SDL2 fallback -> destructor)
					 * while the creation log still implied it was alive. This
					 * re-asserts XQueryTree + map_state==IsViewable for all
					 * three chrome children AFTER a real frame has been
					 * presented, so "LIVE" is a claim about the moment the
					 * owner is looking at pixels, not about a call that
					 * returned earlier. */
					if (st.platform)
						st.platform->nxm836_first_present_recheck();
				}
				/* [wdi791] Retain THIS field's texture one extra cycle for the
				 * next paired field's weave; clear the hold on non-armed presents
				 * (progressive frame breaks the serrate chain). */
				if (wsi_fpb_armed && image)
				{
					wdi_prev_img = image;
					wdi_prev_img_par = wsi_fpb_p;
				}
				else
				{
					wdi_prev_img.reset();
					wdi_prev_img_par = -1;
				}
				st.wsi_job_done_frame = fidx;
				st.wsi_job_pending_note = true;
			}
			else
			{
				/* [resizeWeaveCorruptionFix] begin_frame failed (swapchain
				 * recreate / out-of-date): this field was never scanout, so
				 * the retained hold is NOT its immediate predecessor.
				 * Drop it; the next field bobs and re-anchors. */
				wdi_prev_img.reset();
				wdi_prev_img_par = -1;
			}
			{
				std::lock_guard<std::mutex> lk(st.render_mtx);
				st.render_busy.store(false, std::memory_order_release);
			}
			st.render_cv.notify_one();
			continue;
		}
		Vulkan::Device *dev = nullptr;
#ifdef _WIN32
		dev = st.wsi ? &st.wsi->get_device() : st.dev.get();
#else
		dev = st.wsi ? &st.wsi->get_device() : nullptr;
#endif
		gdither_seed_frame(fidx); /* [gammaDitherFix] */
		st.processor->scanout_async_buffer(st.scanout_buf[0], jopts);
		unsigned fw = st.scanout_buf[0].width;
		unsigned fh = st.scanout_buf[0].height;
		if (fw && fh && st.scanout_buf[0].fence && st.scanout_buf[0].buffer && dev)
		{
			st.scanout_buf[0].fence->wait();
			st.scanout_buf[0].fence.reset();
			const uint8_t *rgba = static_cast<const uint8_t *>(
				dev->map_host_buffer(*st.scanout_buf[0].buffer, Vulkan::MEMORY_ACCESS_READ_BIT));
			if (rgba)
			{
				const size_t nbytes = (size_t)fw * (size_t)fh * 4u;
				st.ready_rgba.resize(nbytes);
				std::memcpy(st.ready_rgba.data(), rgba, nbytes);
				/* [fieldPresentBobFPB786] serrate bob BEFORE publication so the
				 * FG553 gate/camera census measures exactly what is presented.
				 * Height guard mirrors the WSI-side blob-eligibility rule.
				 * [weaveDeinterlaceDefaultWDI791] WEAVE-first: paired job with a
				 * dimension-matched retained prior-field buffer weaves; anything
				 * else keeps the FPB bob fill. Non-armed => untouched. */
				if (bpar >= 0 && (fh == 480u || fh == 576u))
				{
					/* [resizeWeaveCorruptionFix] Same immediate-predecessor
					 * parity law as the WSI site: weave only from an
					 * opposite-parity hold (its r^1 rows are fresh rows);
					 * a same-parity stale hold bobs safely. */
					if (wdi_job_png && wdi_prev_bw == fw && wdi_prev_bh == fh &&
					    wdi_prev_buf_par == (bpar ^ 1) &&
					    wdi_prev_buf.size() == nbytes)
					{
						/* [wsiFieldPhaseAlignmentFPW805] Snapshot THIS field's
						 * RAW scanout before the phase-corrected weave rewrites
						 * every row; the snapshot is both the weave's `cur`
						 * source and the retained prior for the next field
						 * (its fresh rows sit at THIS field's fresh parity,
						 * exactly what the next field's shifted read consumes). */
						std::vector<uint8_t> cur_snapshot = st.ready_rgba;
						wdi791_apply_cpu_weave(st.ready_rgba.data(),
						                       wdi_prev_buf.data(),
						                       cur_snapshot.data(), fw, fh, bpar);
						wdi_prev_buf = std::move(cur_snapshot);
						wdi_prev_buf_par = bpar;
						wdi_prev_bw = fw; wdi_prev_bh = fh;
					}
					else
					{
						fpb786_apply_cpu(st.ready_rgba.data(), fw, fh, bpar);
						g_wdi791_fallback_bob.fetch_add(1, std::memory_order_relaxed);
						wdi_prev_buf.assign(st.ready_rgba.begin(),
						                    st.ready_rgba.end());
						wdi_prev_buf_par = bpar;
						wdi_prev_bw = fw; wdi_prev_bh = fh;
					}
				}
				else if (wdi_prev_bw || wdi_prev_bh || !wdi_prev_buf.empty())
				{
					wdi_prev_buf.clear();
					wdi_prev_buf_par = -1;
					wdi_prev_bw = wdi_prev_bh = 0;   /* chain broken: re-anchor */
				}
				st.ready_w     = fw;
				st.ready_h     = fh;
				st.ready_frame = fidx;
				st.ready_valid = true;
				dev->unmap_host_buffer(*st.scanout_buf[0].buffer, Vulkan::MEMORY_ACCESS_READ_BIT);
			}
		}
		st.processor->begin_frame_context();
		{
			std::lock_guard<std::mutex> lk(st.render_mtx);
			st.render_busy.store(false, std::memory_order_release);
		}
		st.render_cv.notify_one();
	}
}

static void render_worker_stop()
{
	render_wait_idle();
	if (st.render_thr.joinable())
	{
		{
			std::lock_guard<std::mutex> lk(st.render_mtx);
			st.render_stop = true;
		}
		st.render_cv.notify_one();
		st.render_thr.join();
		st.render_stop = false;
	}
	st.ready_valid = false;
	st.ready_w = st.ready_h = st.ready_frame = 0;
	st.ready_rgba.clear();
}

void reset_state()
{
	/* Stop async render worker and destroy persistent scanout staging buffers
	 * BEFORE the device/processor dies. */
	render_worker_stop();
	/* [weaveDeinterlaceDefaultWDI791] Drop the pairing record and BOTH
	 * main-thread one-cycle holds BEFORE any device/WSI teardown releases the
	 * held scanout texture (worker-thread holds die with the stopped thread). */
	g_wdi_prev.valid = 0;
	g_wdi_prev.valid2 = 0;
	g_wdi_tail_prev.reset();
	g_wdi_png_prev.clear();
	g_wdi_png_prev_w = g_wdi_png_prev_h = 0;
	st.scanout_buf[0] = RDP::VIScanoutBuffer{};
	st.scanout_buf[1] = RDP::VIScanoutBuffer{};
	st.scanout_slot = 0;
	st.processor.reset();
	/* [perf570-P2] hand the write-observer slot back exactly as we found it. */
	if (g_mirror_memo_alive &&
	    ijim_mem_write_observer == (ijim_mem_write_obs_fn)mirror_store_watch)
		ijim_mem_set_write_observer(g_mirror_prev_observer);
	g_mirror_memo_alive = false;
	g_mirror_prev_observer = nullptr;
	g_mirror_synced_once = false;
	/* [dirtyRegionDR572] per-arm lifetime: hand the chained slot back too and
	 * retire the stamp store with the mirror buffers it indexes. */
	if (g_dr_slot_alive &&
	    ijim_mem_write_observer == (ijim_mem_write_obs_fn)dr572_store_watch)
		ijim_mem_set_write_observer(g_dr_prev_observer);
	g_dr_slot_alive = false;
	g_dr_prev_observer = nullptr;
	std::free(g_dr_stamp);
	g_dr_stamp = nullptr;
	g_dr_ngran = 0;
	g_dr_list.clear();
	g_dr_gen = 1;
	g_dr_coherent_confirmed = false;
	g_dr_first_sync_done = false;
	g_dr_dev_active = false;
	/* [feedI -> perfRealtime] In unified zero-copy mode st.rd_view aliases
	 * g_src_mem->phys (non-owning); detach before paired free so free(NULL)
	 * is a no-op while preserving the paired rd_free_aligned contract. */
	if (!st.rd_view_owned) st.rd_view = nullptr;
	rd_free_aligned(st.rd_view); rd_free_aligned(st.rd_snap);
	st.rd_view = st.rd_snap = nullptr;
	st.rd_view_owned = false;
	st.rd_words = 0;
	st.rd_gpu_pending = false;
	st.in_dpc_batch = false;
	st.batch_in_synced = false;
	st.fast_interactive = false;
	st.wsi_dpc_seq = 0;
	st.wsi_last_present_dpc_seq = 0;
	st.wsi_last_present_ns = 0;
	st.wsi_last_present_ctrl = 0;
	st.wsi_last_present_orig = 0;
	st.wsi_last_present_width = 0;
	st.wsi_has_presented = false;
	st.wsi_prev_scanout_dpc_seq = 0;
	st.wsi_dpc_dirty_since_wait = false;
	st.wsi_idle_dpc_fields = 0;
	st.dpc_batch_words.clear();
	st.wsi_job_fpb_armed = 0;
	st.wsi_job_fpb_p = -1;
	st.wdi_job_weave_wsi = 0;   /* [wdi791] job scalars reset with the family */
	st.wdi_job_weave_png = 0;
	st.wsi_job_pending_note = false;
	st.wsi_job_done_frame = 0;
	st.wsi_job_w = 0;
	st.wsi_job_h = 0;
	/* [statusBarPresentSBP806] The band texture references the device that is
	 * about to die below; drop it + fresh rate rings so a re-arm can never
	 * sample a stale handle or inherit an old window's cadence.              */
	g_sbp806_band_img.reset();
	memset(&g_sbp806_ring_host, 0, sizeof g_sbp806_ring_host);
	memset(&g_sbp806_ring_vi, 0, sizeof g_sbp806_ring_vi);
	{
		std::lock_guard<std::mutex> lk(g_ext_stats_mtx);
		memset(&g_ext_stats_ring_host, 0, sizeof g_ext_stats_ring_host);
		memset(&g_ext_stats_ring_vi, 0, sizeof g_ext_stats_ring_vi);
	}
	g_sbp806_epoch_ns = 0;
	/* [feedI END] */
	if (st.in_frame && st.wsi) { st.wsi->end_frame(); st.in_frame = false; }
	if (st.platform && st.platform->is_external_ui())
	{
		if (st.wsi)
			st.wsi->get_device().wait_idle();
		st.platform->ext_shutdown_ui_vk();
	}
	if (st.wsi) st.wsi->teardown();
	st.wsi.reset();
#ifdef _WIN32
	/* [wra596 hunk C] No-WSI teardown order: the processor is already gone
	 * (st.processor.reset() at the top of this function), so the Device may
	 * die now, and the Context (instance) after the Device that was created
	 * from it — and all of it before the platform handle those objects were
	 * captured from goes away. in_frame can never be true on this path (it is
	 * set only inside the SINK_WSI swapchain block), so the guard above
	 * self-skips and no end_frame() is attempted on a WSI we never made. */
	st.dev.reset();
	st.ctx.reset();
#endif
	st.platform.reset();
	st.device_name.clear();
	st.sink = SINK_NONE;
	/* [bracketResumeBRK565] DP fetch state retires with the arm: a cold DP
	 * has no half-fetched bracket (see BackendState::pending_tail law). */
	st.pending_tail = BackendState::PendingTail{};
	st.last_walk_base = 0;
	st.last_walk_resumed = false;
	/* [sg116] naming hygiene state returns to the historical smoke constant
	 * on teardown so a later arm never inherits an organic seam's prefix. */
	snprintf(st.name_prefix, sizeof st.name_prefix, "%s", "rl21smoke");
	st.name_provenance.clear();
	/* [sg116] per-leg observation inputs do not outlive the arm either. */
	st.sg_written_bases.clear();
	st.sg_regions.clear();
	st.sg_content_token = "NOT_APPLICABLE(disarmed_after_last_attempt_"
	                      "see_preceding_CANVAS-CONTENT_lines_verbatim)";
#if defined(IJIM_SP140_SCANOUTPROV)
	/* [sp140] The caller's measured-writer query and any pending candidacy label
	 * retire with the arm (the composition root uninstalls them explicitly too,
	 * because its snapshot buffers are freed before shutdown). The
	 * process-lifetime LEDGER g_sp_captures deliberately does NOT -- see its law
	 * comment. */
	st.sp_probe = nullptr;
	st.sp_probe_ctx = nullptr;
	st.sp_probe_prov.clear();
	st.sp_capture_ordinal = 0;
	st.sp_panel_current = -1;
	st.sp_capture_prov.clear();
#if defined(IJIM_VI146_TIEDSCANOUT)
	st.vi146_guest_tick = -1;                 /* [vi146] reset to UNKNOWN        */
	st.vi146_tick_source.clear();
#endif
#endif
}

int fill_device_name()
{
	if (!st.platform || st.platform->seen_gpu == VK_NULL_HANDLE)
		return IJIM_RDP_BE_E_DEVICE;
	VkInstance inst = st.platform->seen_inst;
	auto pfn = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(
			g_gipa(inst, "vkGetPhysicalDeviceProperties"));
	if (!pfn)
		return IJIM_RDP_BE_E_INTERNAL;
	VkPhysicalDeviceProperties props = {};
	pfn(st.platform->seen_gpu, &props);
	char buf[256];
	/* driverVersion encoding is vendor-specific: report raw hex verbatim. */
	snprintf(buf, sizeof buf, "%s (driverVer=0x%08X api=%u.%u)", props.deviceName,
	         props.driverVersion, VK_VERSION_MAJOR(props.apiVersion), VK_VERSION_MINOR(props.apiVersion));
	st.device_name = buf;
	return IJIM_RDP_BE_OK;
}

/* ===========================================================================
 * [feedI BEGIN] FEED-BOUNDARY BYTE-ORDER CONFORMANCE (lane feedLawsI170).
 * Conviction source: texReadinessD165 D2 (docs/texD_status.md on that branch):
 * the guest store holds the TRUE hardware byte image (mem.c:96-99 put_be32,
 * mem.h:99-101 identity swizzles: CPU/DMA word VALUE V at phys P =>
 * phys[P+0]=V>>24 .. phys[P+3]=V), while the pinned renderer consumes the
 * buffer bound at arm time as a HOST-native 32-bit word array whose WORD
 * VALUE equals the hardware word value (shaders/memory_interfacing.h:62
 * vram8[i^3], :74 vram16[i^1], :86-91 vram32 direct + >>24/16/8/0 color
 * split; tmem_update.comp texture/TLUT uploads; extract_vram.comp scanout).
 * Binding the guest image directly byte-reverses every 32-bit quantity the
 * GPU touches: D2 measured FB (255,64,128)-for-(255,128,64) at 140000/140000
 * active px and LoadBlock+TLUT 256/256 bad.
 *
 * CURE (feed copy site, Rung-2 pure plumbing of ROM-authored bytes): bind a
 * backend-owned mirror RD_VIEW with rd_view[i] == bswap32(guest_native_u32[i])
 * (== hardware word VALUE), resynced guest->view at every adapter entry that
 * can submit or observe GPU work, and propagating only SNAPSHOT-DIFFERING
 * words (= device writes) back view->guest in true BE byte form at forced
 * device completion inside those same entries. The mapping is
 * address-preserving (in-word swap), so every address law (SetCIMG/SetTImg
 * &0xFFFFFF masks rdp_device.cpp:426/457/546, VI origin video_interface.cpp:184)
 * applies UNCHANGED. Display-list words never pass through the mirror: they
 * are already reassembled to hardware word values by the ijim_mem_read32
 * accessors at feed (below the DPC entries), which is why the D2 conviction
 * is exclusively about GPU-READ data (textures/TLUT/FB), not command words.
 *
 * COHERENCY-LAW CHANGE, DISCLOSED: texture/TLUT bytes reach the view at the
 * LAST adapter entry before the flush that submits their batch, not at GPU
 * execution time (the direct-binding live-read property of texD D1 arm 1 is
 * superseded). Guest games quiesce in-flight buffers via DPC sync before
 * mutation, and every completion path here already forces device waits
 * (of106-P0 trio; Lane C completion primitives; ares forceSynchronize
 * posture), so no well-formed stream observes the stricter boundary.
 * view->guest writes likewise land only at device completion. Snapshot-diff
 * propagation + per-word re-anchor make propagation idempotent and guarantee
 * a later guest CPU write is never overwritten by a stale mirror word.
 * In copy-fallback mode (host import refused) begin_read_rdram() exposes
 * prdp's internal RDRAM copy; rd_view_out() consumes THAT map, so device
 * writes still reach the guest and CPU->GPU still rides the pre-flush mirror.
 * ======================================================================== */

/* Force device completion of everything submitted so far and hand back the
 * CPU-visible renderer map (== rd_view under HOST_IMPORT_COHERENT; prdp's
 * internal copy under COPY_FALLBACK). Same cited trio as of106-P0. */
uint32_t *rd_quiesce()
{
	{ P570Scope s(p570_qflush); st.processor->flush(); }   /* rdp_device.cpp:1045 [perf570] */
	{ P570Scope s(p570_qwait);                             /* hpp:129-130                   */
	  st.processor->wait_for_timeline(st.processor->signal_timeline()); }
	P570Scope s(p570_qmap);
	uint32_t *m = static_cast<uint32_t *>(st.processor->begin_read_rdram()); /* cpp:997-1003 */
	/* [perf570] One-shot truth of WHICH RDRAM image the renderer hands back:
	 * HOST_IMPORT_COHERENT (map == our bound view) vs COPY_FALLBACK (prdp's
	 * internal copy). Decides whether rd_writeback's view-landing write is a
	 * no-op re-store or the ONLY path by which device FB words reach the view. */
	static bool printed = false;
	if (!printed)
	{
		printed = true;
		fprintf(stderr, "[perf570] MAPMODE coherent=%d map=%p bound_view=%p\n",
		        m == reinterpret_cast<const uint32_t *>(st.rd_view) ? 1 : 0,
		        (void *)m, (void *)st.rd_view);
		fflush(stderr);
	}
	/* [dirtyRegionDR572] Precise import may ONLY run once we have PROVEN the
	 * renderer hands back our very bound view (HOST_IMPORT_COHERENT). Under
	 * COPY_FALLBACK the expected content of clean words is not snap anymore,
	 * so precision never arms. Checked every quiesce until first proof. */
	if (!g_dr_coherent_confirmed && m &&
	    m == reinterpret_cast<const uint32_t *>(st.rd_view))
		g_dr_coherent_confirmed = true;
	/* [mwsMWS725] PRIMARY device-landing boundary: everything enqueued since
	 * the previous boundary is GPU-COMPLETE here (flush + wait_for_timeline),
	 * so a span diff with zero CPU-seam events in this window carries the
	 * W3 signature AUTHOR=device-direct-candidate. Inert until armed. */
	ijim_mws_test_boundary(g_src_mem ? g_src_mem->phys : nullptr, "QUES", 0);
	return m;
}

/* Propagate device writes (words differing from the last rd_view_in snapshot)
 * into the guest store as true BE bytes, re-anchoring each propagated word so
 * a repeat never clobbers a newer guest CPU write. Call only with GPU quiesced. */
/* [pwW568] RENDERER WRITE-BACK CO-INSTRUMENT (_DBG IJIM_DBG_PW568, presence-only
 * sentinel, memoized per kbGetenvMemo329 because this sits inside the 2 M-word
 * propagation loop). WHY IT EXISTS: rd_writeback() is the ONLY writer into
 * g_src_mem->phys that bypasses BOTH exec_core's store seam AND the L2
 * ijim_mem_write_observer chokepoint, so the main.c span tap [pwW568] BUSWR
 * cannot see it; without this co-tap an honest "no seam saw the burst" could be
 * mis-read as "nothing wrote". Span = audioPoolOnsetONSET569's SPAN
 * [0x800C3480..0x800C3A80) expressed as mirror WORD indices (the mirror covers
 * the whole 8 MiB from RDRAM base, so index == PA >> 2): 0x30D20..0x30E9F.
 * Rows carry the device-view word AND its guest-visible big-endian value (the
 * latter is what a CPU read would show, i.e. directly comparable to the banked
 * poison 0x39180DE0), plus which adapter entry triggered the propagation.
 * Observation only: prints BEFORE the store changes nothing. Tick is NOT read
 * here — this module never reads a clock on this path (SIMULATED-CLOCK LAW);
 * rows join to ticks through the leg's fieldcap FIELD ordinals instead, and are
 * labelled tick-less for that reason. */
static constexpr uint64_t PW_RDWB_LO = 0x000C3480ull / 4ull;   /* 0x30D20 */
static constexpr uint64_t PW_RDWB_HI = 0x000C3A7Cull / 4ull;   /* 0x30E9F */
static uint64_t g_pw_rdwb_hits, g_pw_rdwb_rows, g_pw_rdwb_dropped;
constexpr uint64_t PW_RDWB_CAP = 256;

/* ======================================================================
 * [ordr586] INTRA-FRAME ORDERING PROBE  (_DBG sentinel IJIM_DBG_ORDR586)
 * ----------------------------------------------------------------------
 * WHY: RSPF579 left `retail_survives_because` OPEN and named the ONE closing
 * measurement -- the intra-frame ORDERING between (E1) display-list
 * CONSUMPTION at the OOR anchor PA 0x751D10 and (E2) the aliased framebuffer
 * WRITE-BACK landing on that same PA.  This block measures BOTH instants on
 * OUR core with a single monotonic sequence so the order is read directly off
 * `seq`, never inferred from a clock (SIMULATED-CLOCK LAW: no clock read here).
 *
 * ADDITIVE / OBSERVE-ONLY: prints BEFORE any store it annotates; touches no
 * guest cell, no device word, no ordering, no existing counter.  Every prior
 * witness token (FBSPAN, PW568 RDWB, dlwa_trace, dr572) is left byte-intact.
 *
 * Anchor: PA 0x751D10  ==  VA 0x40751D10 (handle form; PA = VA & 0x1FFFFFFF
 * via the engine canonicalizer n()).  Mirror word index = PA/4 = 0x1D4744.
 *
 * E1 = the dlist walk/enqueue READS the word at the anchor (dlist
 *      consumption at the anchor).  Tagged with the framing op6 of the
 *      command that contains it, and flagged OOR_HEAD when the anchor is the
 *      command head with op6==0x3F (SetColorImage) -- the poison-enabling
 *      consumption class.
 * E2 = the renderer write-back LANDS a CHANGED word on the anchor (the
 *      aliased framebuffer write-back at the anchor), with prev value so a
 *      re-feed of a just-written value is visible.
 * SCANOUT marker = scanout_common entry stamps the VI frame_index so the
 *      ordered stream segments by frame (frame_ctx = last scanout seen; the
 *      E1/E2 of a frame precede its own scanout marker, so frame_ctx is the
 *      PREVIOUS delivered frame -- labelled as such, never silently re-based).
 * ==================================================================== */
static constexpr uint64_t ORDR_ANCHOR_PA  = 0x00751D10ull;
static constexpr uint64_t ORDR_ANCHOR_IDX = ORDR_ANCHOR_PA / 4ull;   /* 0x1D4744 */
static uint64_t g_ordr_seq = 0;        /* monotonic ordering sequence          */
static unsigned g_ordr_frame_ctx = 0;  /* last scanout frame_index (context)   */
static uint64_t g_ordr_e1 = 0, g_ordr_e2 = 0;
static uint64_t g_ordr_e1_oor_head = 0;   /* anchor read as SetColorImage head */
static uint64_t g_ordr_e1_rows = 0, g_ordr_e2_rows = 0;
static uint64_t g_ordr_scanout_marks = 0;
constexpr uint64_t ORDR_ROW_CAP = 2048;

static int ordr_on(void)
{
	static int on = -1;
	if (on < 0)
		on = ijim_rdp_be_dr572_sentinel_on(getenv("IJIM_DBG_ORDR586")) ? 1 : 0;
	return on;
}

/* E1: dlist walk/enqueue read of the anchor word.  va = normalized handle VA. */
static void ordr_note_e1(uint32_t va, uint32_t val, unsigned op6,
                        bool is_head, const char *path)
{
	if (!ordr_on())
		return;
	if ((uint64_t)(va & 0x1FFFFFFFu) != ORDR_ANCHOR_PA)
		return;
	g_ordr_seq++;
	g_ordr_e1++;
	const bool oor_head = is_head && op6 == 0x3Fu;
	if (oor_head)
		g_ordr_e1_oor_head++;
	if (++g_ordr_e1_rows <= ORDR_ROW_CAP)
		fprintf(stderr, "[ordr586] seq=%llu E1_DLREAD frame_ctx=%u pa=0x%07llX "
		        "va=0x%08X val=0x%08X op6=0x%02X %s path=%s\n",
		        (unsigned long long)g_ordr_seq, g_ordr_frame_ctx,
		        (unsigned long long)(va & 0x1FFFFFFFu), (unsigned)va,
		        (unsigned)val, op6,
		        oor_head ? "OOR_HEAD(SetColorImage)" : (is_head ? "head" : "payload"),
		        path ? path : "?");
}

/* E2: renderer write-back landing a changed word on the anchor. */
static void ordr_note_e2(uint64_t idx, uint32_t val, uint32_t prev,
                        const char *path)
{
	if (!ordr_on())
		return;
	if (idx != ORDR_ANCHOR_IDX)
		return;
	g_ordr_seq++;
	g_ordr_e2++;
	if (++g_ordr_e2_rows <= ORDR_ROW_CAP)
		fprintf(stderr, "[ordr586] seq=%llu E2_WB frame_ctx=%u pa=0x%07llX "
		        "guest_reads=0x%08X prev=0x%08X path=%s\n",
		        (unsigned long long)g_ordr_seq, g_ordr_frame_ctx,
		        (unsigned long long)(idx * 4ull), (unsigned)val,
		        (unsigned)prev, path ? path : "?");
}

/* [pwW568] fwd decls (definitions below, beside the teardown tally): the ring
 * feeds the first-hit context dump inside rd_writeback(). */
/* [dirtyRegionDR572 FBSPAN] landed-span reporter (definition follows the PW568
 * register-shadow block so it can cross-read g_pw_reg when both sentinels run). */
static void dr572_wb_span_note(const char *path);
/* [pwW568-COUNTERFACTUAL] The ONLY experiment in this lane, and it is explicitly
 * NOT a cure: cs37[R9] requires owner approval before any address-validation is
 * compiled into this boundary, and playPerfPERF570 proved the bulk mirror paths
 * here are load-bearing semantics. Armed ONLY by an extra opt-in sentinel
 * (IJIM_DBG_PW568_OOR_DROP=1) that NO pinned/rp2 leg ever sets, it answers the
 * narrow causal question "does refusing to feed upstream a SetColorImage /
 * SetMaskImage whose masked anchor lies beyond the guest arena eliminate the
 * MusyX-pool poison burst?" If yes, the anchor is the enabling cause; if no,
 * the chain lies elsewhere and my §0 headline needs revision. Dropped commands
 * are printed so nothing is hidden. */
static uint64_t g_pw_oor_dropped = 0ull;   /* [pwW568] cf-experiment withholdings */

static int pw_oor_drop_armed(void)
{
	static int on = -1;
	if (on < 0) on = getenv("IJIM_DBG_PW568_OOR_DROP") ? 1 : 0;
	return on;
}

static bool pw_oor_should_drop(uint64_t va, const uint32_t *words, unsigned nw)
{
	if (!pw_oor_drop_armed() || nw < 2u)
		return false;
	const unsigned op6 = (words[0] >> 24) & 0x3Fu;
	if (op6 != 0x3Fu && op6 != 0x3Eu)
		return false;                       /* not a framebuffer anchor setter  */
	const uint64_t arena = g_src_mem ? (uint64_t)g_src_mem->size : 0x00800000ull;
	const uint64_t anchor = (uint64_t)(words[1] & 0xFFFFFFu);
	if (anchor + 4ull <= arena)
		return false;
	fprintf(stderr, "[pwW568] OOR-DROP cfm=0x%02X va=0x%llX words=[%08X,%08X]"
	        " masked_addr=0x%06X arena=0x%llX -- COUNTERFACTUAL DIAGNOSTIC,"
	        " command withheld from the RDP device\n",
	        op6, (unsigned long long)va, (unsigned)words[0], (unsigned)words[1],
	        (unsigned)anchor, (unsigned long long)arena);
	g_pw_oor_dropped++;
	return true;
}

/* ---- [rdplg760 TIER 1] low-band SETTER refusal at our enqueue funnel -----
 * Mirrors pw_oor_should_drop exactly (same decode law as the dr_anchor shadow:
 * op6=(w0>>24)&0x3f, setter classes 0x3f color / 0x3e mask-z, masked base =
 * w1 & 0xFFFFFF) but guards the BELOW-floor side. Refusal WITHHOLDS the setter
 * from the device (register keeps its prior value): on retail hardware such a
 * program never happened (the Ares oracle world does not poison these cells),
 * so withholding is the closest-to-retail action available to us at this
 * boundary — and every withholding prints, per cs37[R9]'s nothing-hidden rule.
 * Row cap 64 then counted-only; totals always dumped by the dtor below.       */
static int rdplg_armed(void)
{
	static int on = -1;
	if (on < 0)
	{
		const char *off = getenv("IJIM_DBG_YRA760_NO_GUARDBIND");
		const char *exp = getenv("IJIM_DBG_YRA760_GUARDBIND");
		const char *abl = getenv("IJIM_DBG_YRA760_RDPABLATE");
		/* [dgl775+ODKEF776 P3 FLIP, owner-blessed brief 2026-12-02] The guard
		 * stack RETIRES default-arm: with f856/f857 root-caused to stale RSP-
		 * overwritten kick bytes (cured by fetch-immediacy wiring in BOTH
		 * play566 loops) and certified unnecessary by pure zero-copy survival
		 * legs (P1A rc=50 clean to tick cap, evicted=0, zero refusals),
		 * GUARDBIND becomes an OPT-IN diagnostic: armed ONLY under explicit
		 * IJIM_DBG_YRA760_GUARDBIND presence. NO_GUARDBIND literal stays as a
		 * compat-inert KILL-switch (wins over any explicit request; archived
		 * capture scripts keep their meaning). RDPABLATE precedence unchanged
		 * where GUARDBIND is explicitly requested. Default path now binds the
		 * processor DIRECTLY to guest phys exactly like pre-promotion engines,
		 * and prints NOTHING unless asked -- bare runs carry zero rdplg760
		 * banners (negative-control contract). Prior owner promotion text is
		 * preserved verbatim below this block for audit continuity.        */
		on = (off && off[0]) ? 0 : ((exp && exp[0]) ? 1 : 0);
		(void) abl;                          /* consulted only when exp set     */
	}
	return on;
}
static uint64_t g_rdplg_setter_dropped = 0ull, g_rdplg_setter_rows = 0ull;
static bool rdplg_lowband_should_drop(uint64_t va, const uint32_t *words,
                                      unsigned nw)
{
	if (!rdplg_armed() || nw < 2u)
		return false;
	const unsigned op6 = (words[0] >> 24) & 0x3Fu;
	if (op6 != 0x3Fu && op6 != 0x3Eu)
		return false;                       /* not a framebuffer anchor setter  */
	const uint32_t anchor = words[1] & 0xFFFFFFu;
	if (anchor >= RDPLG_LOW_OS_HI)
		return false;
	g_rdplg_setter_dropped++;
	const uint64_t gen = yra_abl_uploads;      /* bracket ordering for the fork */
	if (rdplg_first_bad_gen == 0ull)
		rdplg_first_bad_gen = gen ? gen : 1ull;
	if (++g_rdplg_setter_rows <= 64ull)
	{
		fprintf(stderr, "[rdplg760] LOWBAND-DROP cfm=0x%02X cmd_va=0x%llX"
		        " words=[%08X,%08X] masked_addr=0x%06X floor=0x%06X gen=%llu"
		        " -- setter withheld from RDP device (GUARDBIND tier1)\n",
		        op6, (unsigned long long)va, (unsigned)words[0],
		        (unsigned)words[1], anchor, RDPLG_LOW_OS_HI,
		        (unsigned long long)gen);
		/* (i) authorship forensics: freeze the neighborhood around the offending
		 * command FROM THE GUEST IMAGE (translated PA into g_src_mem->phys) so
		 * the phantom's surrounding words survive even if the buffer is rewritten
		 * next frame. Never deref the walker's own vector past its framing.
		 * First 8 drops only; row volume stays bounded.                        */
		if (g_rdplg_setter_rows <= 8ull && nw >= 2u && g_src_mem)
		{
			uint32_t cpa = 0u;
			if (ijim_mem_translate((uint32_t)va, &cpa) == 0 &&
			    cpa >= 32u &&
			    (uint64_t)(cpa + 96u) <= (uint64_t)g_src_mem->size)
			{
				const uint32_t *gp =
					reinterpret_cast<const uint32_t *>(g_src_mem->phys);
				char ctx[16 * 9 + 1];
				size_t co = 0;                 /* each snprintf must OVERWRITE
				                                * the prior segment's NUL: the
				                                * first fixed-stride draft left
				                                * ctx[8]=='\0' and every CTX
				                                * row printed ONE word (caught
				                                * via standalone repro).       */
				for (int k = 0; k < 16 && co + 9u < sizeof(ctx); k++)
					co += (size_t)snprintf(ctx + co, sizeof(ctx) - co,
					                       "%s%08X", k ? "," : "",
					                       gp[(cpa - 32u) / 4u + (unsigned)k]);
				fprintf(stderr, "[rdplg760] CTX cmd_pa=0x%08X pa-0x20..+0x3C=[%s]\n",
				        cpa, ctx);
			}
			else
				fprintf(stderr, "[rdplg760] CTX cmd_va=0x%llX"
				                " translate/out-of-image -- no context\n",
				        (unsigned long long)va);
		}
	}
	else if (g_rdplg_setter_rows == 65ull)
		fprintf(stderr, "[rdplg760] LOWBAND-DROP rows suppressed beyond 64"
		        " (totals still printed at exit)\n");
	return true;
}

/* PECL law: witness totals must survive tick_cap_stop->exit(50): atexit'd.   */
struct RdplgSummary {
	~RdplgSummary()
	{
		if (!rdplg_armed())
			return;
		fprintf(stderr, "[rdplg760] SUMMARY tier1_setter_drops=%llu"
		        " tier2_mode=%d applied_words=%llu band_refused_words=%llu"
		        " wb_rows_printed=%llu dlw_applied=%llu"
		        " first_bad_feed_gen=%llu uploads=%llu"
		        " cls_both=%llu cls_lowband_inspan=%llu cls_out_of_span=%llu"
		        " latch_color=0x%08X/%d latch_zmask=0x%08X/%d scissor=%u,%u/%d\n",
		        (unsigned long long)g_rdplg_setter_dropped, yra_gb_mode ? 1 : 0,
		        (unsigned long long)yra_gb_applied,
		        (unsigned long long)yra_gb_refused,
		        (unsigned long long)yra_gb_rows,
		        (unsigned long long)rdplg_dlw_applied,
		        (unsigned long long)rdplg_first_bad_gen,
		        (unsigned long long)yra_abl_uploads,
		        (unsigned long long)rdplg_ovl_both,
		        (unsigned long long)rdplg_band_only_would,
		        (unsigned long long)rdplg_spanonly,
		        rdplg_latch[0].valid ? rdplg_latch[0].addr : 0xDEADu,
		        rdplg_latch[0].valid ? 1 : 0,
		        rdplg_latch[1].valid ? rdplg_latch[1].addr : 0xDEADu,
		        rdplg_latch[1].valid ? 1 : 0,
		        rdplg_scis.valid ? rdplg_scis.lo_px : 0xFFFFFu,
		        rdplg_scis.valid ? rdplg_scis.hi_rows : 0xFFFFFu,
		        rdplg_scis.valid ? 1 : 0);
		fprintf(stderr, "[rdplg760] SUMMARY2 special_prog=%llu"
		        " failopen_empty_words=%llu failopen_special_words=%llu"
		        " setter_topbyte_census=[",
		        (unsigned long long)rdplg_unprog_events,
		        (unsigned long long)rdplg_failopen_empty,
		        (unsigned long long)rdplg_failopen_spec);
		for (unsigned i = 0; i < rdplg_ncens; i++)
			fprintf(stderr, "%s%02llX:%llu", i ? "," : "",
			        (unsigned long long)rdplg_census[i].topbyte,
			        (unsigned long long)rdplg_census[i].n);
		fputc(']', stderr);
		fputc('\n', stderr);
		/* [dgl775] geometry-latch + full-command census receipts. */
		fprintf(stderr, "[dgl775] GEOMLAW vi_installs=%llu origin=0x%06X"
		        " width_px=%u bpp=%u v_span=%u lines_budget=%u scissor_valid=%d"
		        " ext_law=\"(lines-1)*pitch_b+x_bound+4KiB\""
		        " cites=main.c:25357 GBI law + prdp funcs[64] slot 0x2D\n",
		        (unsigned long long)dgl_vi_installs,
		        dgl_geom.valid ? dgl_geom.origin_pa : 0xDEADu,
		        dgl_geom.width_px, dgl_geom.bpp_bytes,
		        dgl_geom.v_span_lines, dgl_lines_budget(),
		        rdplg_scis.valid ? 1 : 0);
		fprintf(stderr, "[dgl775] CMDCENS overflowed=%llu topbytes=[",
		        (unsigned long long)dgl_cens_overflow);
		for (unsigned i = 0; i < dgl_cens_n; i++)
			fprintf(stderr, "%s%02X:%llu", i ? "," : "",
			        (unsigned)dgl_cens[i].tb,
			        (unsigned long long)dgl_cens[i].n);
		fputc(']', stderr);
		fputc('\n', stderr);
	}
};
static RdplgSummary g_rdplg_summary;

static void pw_note_enqueue(uint64_t va, const uint32_t *words, unsigned nw,
                            const char *path);
static void pw_dump_enq_ring(void);
static void pw_dump_reg_shadow(void);         /* fwd: render-target shadow dump  */

void rd_writeback(const uint32_t *map, const char *path)
{
	P570Scope s(p570_writebk);   /* [perf570] observation-only */
	if (!map)
		return;
	static int pw_on = -1;              /* presence-only memo (never unset in-proc) */
	if (pw_on < 0) pw_on = getenv("IJIM_DBG_PW568") ? 1 : 0;
	fbspan_arm_init();   /* [bdr773FBWIRE] arm once; see helper by g_dr_fbspan */
	if (g_dr_fbspan) { dr_wbsp_lo = ~0ull; dr_wbsp_hi = 0; dr_wbsp_cnt = 0; }
	uint32_t *g = reinterpret_cast<uint32_t *>(g_src_mem->phys);  /* byte image as words */
	for (uint64_t i = 0; i < st.rd_words; i++)
	{
		const uint32_t v = map[i];
		if (v != st.rd_snap[i])
		{
			if (g_dr_fbspan)            /* [FBSPAN] landed-span census (facts)  */
			{
				if (i < dr_wbsp_lo) dr_wbsp_lo = i;
				if (i > dr_wbsp_hi) dr_wbsp_hi = i;
				dr_wbsp_cnt++;
			}
			if (pw_on && i >= PW_RDWB_LO && i <= PW_RDWB_HI)
			{
				g_pw_rdwb_hits++;
				if (++g_pw_rdwb_rows <= PW_RDWB_CAP)
				{
					/* LABEL LAW (this lane corrected a misread of my own first
					 * leg): `view` is the DEVICE word in HARDWARE order, which
					 * is EXACTLY the value the guest will read after the store
					 * below (the store writes __builtin_bswap32(view) as a
					 * host-native u32 into the big-endian byte image, so the
					 * two swaps cancel). `stored_host_native` is printed only
					 * to make the byte-level effect auditable — it is NOT a
					 * guest-visible number. */
					fprintf(stderr, "[pwW568] RDWB pa=0x%07X idx=0x%llX"
					        " device_word=0x%08X guest_reads=0x%08X"
					        " stored_host_native=0x%08X prev_snapshot=0x%08X"
					        " path=%s cum_propagated=%llu\n",
					        (unsigned)(i * 4ull), (unsigned long long)i, (unsigned)v,
					        (unsigned)v,
					        (unsigned)__builtin_bswap32(v), (unsigned)st.rd_snap[i],
					        path ? path : "?",
					        (unsigned long long)(st.rd_propagated_words + 1));
					if (g_pw_rdwb_hits == 1ull)
					{
						pw_dump_reg_shadow();  /* who latched this framebuffer   */
						pw_dump_enq_ring();    /* the stream that asked for them */
					}
				}
				else
					g_pw_rdwb_dropped++;
			}
			ordr_note_e2(i, v, st.rd_snap[i], path);   /* [ordr586] E2 anchor  */
			g[i] = __builtin_bswap32(v);   /* slot value such that put_be32 bytes result */
			st.rd_snap[i] = v;
			/* [perf570-MIRROR-SOUNDNESS] Land the device value into the VIEW
			 * buffer too. Under COPY_FALLBACK (begin_read_rdram returns prdp's
			 * internal copy, NOT rd_view) renderer FB/depth writes never reach
			 * our view buffer on their own. Legacy code papered over that
			 * silently: the NEXT unconditional full rd_view_in() recomputed
			 * view[i]=bswap(g[i])==v from the just-propagated guest word. With
			 * memoized skips that repair step can be elided, letting the next
			 * submit read pre-device-write texels/FB words (measured A/B camera
			 * pair L8/L9: pixel divergence exactly in render-active eras
			 * f164-499 / f800+, static eras clean). Writing it here is
			 * idempotent under the legacy path (a following full copy computes
			 * the same value from the propagated guest word). */
			/* [perf570-X2 bisect v3] Do NOT land device values into the bound
			 * view here. Under HOST_IMPORT_COHERENT (measured coherent=1 on this
			 * host) map==view so the write is a self-store; experiment L13 vs
			 * L8 showed any behavior delta at this site moves pixels beyond the
			 * memo skip itself (Granite imported-buffer semantics). Legacy left
			 * view untouched between full copies; we now reproduce that exactly. */
			st.rd_propagated_words++;
		}
	}
	/* [dirtyRegionDR572 FBSPAN] one fact-line per non-empty landing event. */
	if (g_dr_fbspan && dr_wbsp_cnt)
		dr572_wb_span_note(path);
	/* [dirtyRegionDR572] A completed quiesce+writeback absorbed every device
	 * output that was outstanding into guest+snapshot: no unobserved writer
	 * state remains, so the conservative repair trigger resets here. (The !map
	 * early-return above deliberately does NOT reset -- nothing proved done.) */
	g_dr_dev_active = false;
}
/* [pwW568] ENQUEUE-STREAM RING: once a device-write-back hit proves the GPU put
 * pixels where MusyX keeps its node list, the actionable question is WHICH
 * framed commands were handed to parallel-rdp immediately before that landing.
 * This is a bounded ring over the two enqueue_command sites in this file, each
 * entry {source VA, dispatch head word, framed length, feed path}. Recorded ONLY
 * while IJIM_DBG_PW568 is present (memoized presence test, same kbGetenvMemo329
 * discipline as the propagation tap), so an unarmed run pays nothing. Printed by
 * the FIRST district hit in rd_writeback(), which is what ties a pixel landing to
 * the byte stream that asked for it. */
struct PwEnqRec { uint64_t va; uint32_t head; unsigned nw; const char *path;
                  uint32_t pay[8]; unsigned npay; };
static constexpr unsigned PW_ENQ_RING = 24u;
static PwEnqRec   g_pw_enq[PW_ENQ_RING];
static uint64_t   g_pw_enq_n;                    /* monotone record count       */

static void pw_shadow_update(uint64_t va, const uint32_t *words, unsigned nw,
                             unsigned op6);   /* fwd: render-target shadow below */

static void pw_note_enqueue(uint64_t va, const uint32_t *words, unsigned nw,
                            const char *path)
{
	static int pw_on = -1;
	if (pw_on < 0) pw_on = getenv("IJIM_DBG_PW568") ? 1 : 0;
	if (!pw_on)
		return;
	const unsigned slot = (unsigned)(g_pw_enq_n % PW_ENQ_RING);
	PwEnqRec &r = g_pw_enq[slot];
	r.va    = va;
	r.head  = words[0];
	r.nw    = nw;
	r.path  = path;
	r.npay  = nw < 8u ? nw : 8u;                 /* payload snapshot, exact     */
	for (unsigned k = 0; k < r.npay; k++) r.pay[k] = words[k];
	g_pw_enq_n++;
	pw_shadow_update(va, words, nw, (words[0] >> 24) & 0x3Fu);
}

/* [fcl740 BEGIN] HARDWARE-FAITHFUL RDP IMAGE-BASE MASK + RDRAM MIRROR AT OUR
 * BOUNDARY (BRANCH_RDP_MASKING cure, compiled in directly per Zero-Knob Direct
 * law: NO env knob, NO clamp, NO drop, vendored parallel-rdp UNTOUCHED).
 *
 * THE DEFECT WE FIX: our DPC feed hands the guest SetColorImage(0x3f)/
 * SetMaskImage(0x3e) pair to the renderer verbatim and lets the VENDORED
 * handlers derive the framebuffer origin as `addr = words[1] & 0xffffff`
 * (pinned third_party/prdp_src/parallel-rdp/rdp_device.cpp op_set_color_image
 * :421-426 and op_set_mask_image; BOTH read ONLY words[0..1], so substituting a
 * normalized 2-word copy at handoff is sufficient and loses nothing).
 * A real RDP takes the image base from the FULL command operand masked to n26
 * and then wraps EVERY framebuffer write by a power-of-two AND-mask inside
 * physical RDRAM; there is no truncation of the base to 24 bits first and there
 * is NO fault/bus-error path. READ-ONLY ground truth (Ares):
 *   ~/git_repos/ares/ares/n64/rdp/render.cpp:548  set.color.dramAddress   = n26(op >> 0)
 *   ~/git_repos/ares/ares/n64/rdp/render.cpp:540  set.mask.dramAddress    = n26(op >> 0)
 *   ~/git_repos/ares/ares/n64/memory/lsb/writable.hpp:19-22  maskWord = bit::round(size)-1 & ~3
 *   ~/git_repos/ares/ares/n64/memory/lsb/writable.hpp:64     *(u32*)&data[address & maskWord ^ 0] = value
 * Our old latch kept only bits [0:23] of word1, so the dual {FFFFFFFF,FFFF0000}
 * latched bogus base 0xFF0000 where hardware gets n26(0xFFFF0000)=0x03FF0000 ->
 * mirrored 0x003F0000 into an 8 MiB arena. That mis-phased width-1024 RGBA8888
 * raster is what re-covered CPU-owned MusyX pool cells with pixel-domain poison
 * (ASR739 verdict; f856 frontier).
 *
 * EXACTNESS (this is not an approximation): the vendored shader-side law is
 * PA_index = (base_index + stride*y + x) & (RDRAM_SIZE >> bpp_log2) - 1
 * (pinned parallel-rdp/shaders/memory_interfacing.h:42-44 RDRAM_MASK_8/16/32,
 * used at :63/:72/:91 ...), i.e. one final AND-mask by a POWER OF TWO over the
 * same arena we mirror into. For a power-of-two M both reductions agree:
 *   ((w1 & 0x3FFFFFF) & (M-1) + d) & (M-1)  ==  (n26(w1) + d) & (M-1)  for all d.
 * So pre-reducing the ORIGIN modulo the arena reproduces Ares'
 * `address & maskWord` write-wrap exactly for every subsequent raster write, and
 * because our arena is IJIM_RDRAM_SIZE = 0x00800000 < 2^24 the reduced origin
 * still fits the 24-bit field the vendored handler reads -- zero information is
 * lost on the way down. cs37[R9] owner-gate LIFTED CONDITIONALLY by the
 * orchestrator for this branch only (brief f856CureLaneFCL740 §"ORCHESTRATOR
 * AUTHORIZATION"), justified by positive Ares evidence, mirroring observed
 * semantics rather than inventing validation: nothing is refused or withheld. */

/* Guest physical extent the RDP mirrors inside: mem.h IJIM_RDRAM_SIZE is a
 * compile-time power of two (0x00800000); g_src_mem->size carries it verbatim
 * (mem.c:57-60 aligned_alloc(IJIM_RDRAM_SIZE)/m->size = IJIM_RDRAM_SIZE). */
static inline uint64_t fcl740_rdram_mask(void)
{
	const uint64_t arena = g_src_mem ? (uint64_t)g_src_mem->size : 0x00800000ull;
	return (arena && !(arena & (arena - 1ull))) ? (arena - 1ull) : 0x007FFFFFull;
}

/* The hardware image base: n26 of the command operand, mirrored into RDRAM. */
static inline uint32_t fcl740_hw_image_addr(uint32_t w1)
{
	return (uint32_t)(((uint64_t)w1 & 0x3FFFFFFull) & fcl740_rdram_mask());
}

/* Process-lifetime latch-law tally (ALWAYS ON: three increments per framebuffer
 * setter, no getenv on the hot path; reported in shutdown receipt AND carried
 * cumulatively on every [fbf729] FBSET row so an abnormal exit cannot hide it). */
static uint64_t g_fcl740_img_latches, g_fcl740_img_remasked, g_fcl740_img_oor_legacy;

/* Is this framed command a colour/mask-image origin setter? */
static inline bool fcl740_is_image_setter(unsigned op6)
{
	return op6 == 0x3Fu || op6 == 0x3Eu;
}

/* Build the word vector we actually hand to the renderer. Returns `words`
 * unchanged for everything except the two image-origin setters, for which it
 * fills `scratch` with {raw words[0], hardware image base}: the COMMAND stays
 * intact (fmt/size/width come from raw words[0]), only its ORIGIN becomes the
 * one hardware would have latched. Witnesses (pwW568/ordr586/dlwa576/fbf729/
 * dr572) keep reading the RAW guest bytes, so no instrument loses facts. */
static const uint32_t *fcl740_feed_words(uint32_t (*scratch)[2],
                                         const uint32_t *words, unsigned nw,
                                         unsigned op6, unsigned *feed_nw)
{
	*feed_nw = nw;
	if (!fcl740_is_image_setter(op6) || nw < 2u)
		return words;                       /* untouched: same pointer        */
	g_fcl740_img_latches++;
	const uint32_t legacy = words[1] & 0xFFFFFFu;      /* what we used to feed */
	const uint32_t hw     = fcl740_hw_image_addr(words[1]);
	if (legacy != hw)
		g_fcl740_img_remasked++;           /* mask-width was the mechanism    */
	if ((uint64_t)legacy + 4ull > (fcl740_rdram_mask() + 1ull))
		g_fcl740_img_oor_legacy++;         /* family count under OLD law      */
	(*scratch)[0] = words[0];                          /* verbatim header      */
	(*scratch)[1] = hw;
	*feed_nw = 2u;          /* both handlers read only words[0..1]            */
	return *scratch;                                   /* 2-word framed setter */
}

static void fcl740_emit_receipt_if_seen(void)
{
	static bool emitted = false;
	if (emitted || g_fcl740_img_latches == 0ull)
		return;
	emitted = true;
	fprintf(stderr, "[fcl740] LATCHLAW image_setters=%llu remasked_n26_mirror=%llu"
	        " oor_under_old_24bit_mask=%llu law=\"base=n26(w1)&(RDRAM_SIZE-1)\""
	        " cites=ares render.cpp:548,540 + memory/lsb/writable.hpp:64\n",
	        (unsigned long long)g_fcl740_img_latches,
	        (unsigned long long)g_fcl740_img_remasked,
	        (unsigned long long)g_fcl740_img_oor_legacy);
}
/* [fcl740 END] */

/* [fbf729 BEGIN] TERMINAL-FRAME FRAMEBUFFER-SETTER WITNESS (_DBG class:
 * IJIM_DBG_FBF729, presence-gated, default OFF => one memoized bool test per
 * framed command; zero behaviour change, observation-only).
 *
 * WHY THIS EXISTS: in the unified zero-copy posture the legacy write-back
 * witnesses are structurally DEAD -- rd_view_owned == false short-circuits
 * rd_view_out(), so PW568's RDWB rows and DR572's FBSPAN cfb(addr,width,fmt)
 * line never print, and pw_dump_reg_shadow() is reachable only from inside
 * rd_writeback(). That leaves NOTHING in the tree that prints the framebuffer
 * triple the renderer latches at the instant a color/depth setter is handed
 * to it. Lane frameBufferOriginForensicsFBF729 must decide whether the
 * MusyX-pool poison target is guest-programmed or adapter-authored, and that
 * triple IS the measurand.
 *
 * LAW: facts only. Never mutates a command, never clamps or drops a setter,
 * never pokes guest memory (it reads the words the walker already framed).
 *
 * Derived-target law echoed for the offline join (READ-ONLY cites into the
 * pinned renderer; no constant authored here):
 *   latch  rdp_device.cpp:426        addr = words[1] & 0xffffff
 *   index  rdp_renderer.cpp:2162/2169  addr_index = fb.addr >> bpp_log2
 *   raster memory_interfacing.h:296/354 index = addr_index + fb_width*y + x
 *   wrap   memory_interfacing.h:42-44   index &= (RDRAM_SIZE >> bpp_log2) - 1
 *   size   rdp_renderer.cpp:1984/2092  spec const 0 = rdram_size == our arena
 * so the reachable byte-PA set is ((addr + width*(1<<bpp_log2)*y) &
 * (arena-1)) over the rasterized y range: a width-1024 RGBA8888 target
 * advances 4096 B per line and re-covers the WHOLE 8 MiB arena every 2048
 * lines, i.e. such a latch makes every PA in [0,arena) a legal write target. */
static void dlwa_dump_at_anchor(uint64_t anchor_va, const uint32_t *words,
                               unsigned nw);   /* fwd: [dlwa576] framing dump  */
static unsigned long long g_fbf729_fbset_n = 0;
static unsigned long long g_fbf729_oor_dumped = 0;
static void fbf729_note_fb_setter(uint64_t va, const uint64_t walk_lo,
                                  const uint64_t walk_hi, const uint32_t *words,
                                  unsigned nw, const char *path)
{
	static int on = -1;
	if (on < 0)
		on = getenv("IJIM_DBG_FBF729") ? 1 : 0;
	if (!on || nw < 2u)
		return;
	const unsigned op6 = (words[0] >> 24) & 0x3Fu;
	if (op6 != 0x3Fu && op6 != 0x3Eu)
		return;
	g_fbf729_fbset_n++;
	const uint32_t w0 = words[0], w1 = words[1];
	const uint64_t masked = (uint64_t)(w1 & 0xFFFFFFu);
	const unsigned fmt    = (w0 >> 21) & 7u;
	const unsigned size   = (w0 >> 19) & 3u;
	const unsigned width  = (w0 & 1023u) + 1u;
	/* bytes-per-pixel exponent from the latched size field:
	 * 0=I4,1=I8 -> 1 B index; 2=RGBA5551/IA88 -> 2 B; 3=RGBA8888 -> 4 B.
	 * The depth target is always 16-bit in this renderer. */
	unsigned bpp_log2 = (size == 3u) ? 2u : ((size == 2u || op6 == 0x3Eu) ? 1u : 0u);
	const uint64_t arena = g_src_mem ? (uint64_t)g_src_mem->size : 0x00800000ull;
	const uint64_t bpl   = (uint64_t)width << bpp_log2;
	const bool oor = (masked + 4ull > arena);
	fprintf(stderr, "[fbf729] FBSET %llu %s va=0x%llX win=[0x%llX..0x%llX) w0=%08X w1=%08X"
	        " masked_addr=0x%06X fmt=%u size=%u width=%u bpp=%u"
	        " bytes_per_line=%llu arena=0x%llX lines_to_wrap=%llu oor=%d"
	        " hw_addr=0x%06X hw_oor=%d remask=%d latches_so_far=%llu"
	        " oor_legacy_total=%llu path=%s\n",
	        g_fbf729_fbset_n, (op6 == 0x3Fu) ? "CIMG" : "ZIMG",
	        (unsigned long long)va, (unsigned long long)walk_lo,
	        (unsigned long long)walk_hi, w0, w1, (unsigned)masked,
	        fmt, size, width, 1u << bpp_log2,
	        (unsigned long long)bpl, (unsigned long long)arena,
	        bpl ? (unsigned long long)(arena / bpl) : 0ull,
	        oor ? 1 : 0,
	        /* [fcl740] what the renderer ACTUALLY got under the hardware law
	         * n26(w1) & (RDRAM_SIZE-1), plus running tallies so an abnormal exit
	         * cannot hide the census (masked_addr/oor above stay RAW-byte facts). */
	        (unsigned)fcl740_hw_image_addr(w1),
	        ((uint64_t)fcl740_hw_image_addr(w1) + 4ull > arena) ? 1 : 0,
	        ((uint32_t)(w1 & 0xFFFFFFu) != fcl740_hw_image_addr(w1)) ? 1 : 0,
	        (unsigned long long)g_fcl740_img_latches,
	        (unsigned long long)g_fcl740_img_oor_legacy,
	        path);
	/* The first out-of-range latch is the deciding frame: hand the framing dump
	 * to the existing [dlwa576] instrument (walk base/end, per-command tiling
	 * trace, prev-command adjacency, raw walk-range words) so the mis-frame is
	 * adjudicable byte-for-byte instead of asserted. Same gate as upstream
	 * (IJIM_DBG_DLWA576); observation only. */
	if (oor && g_fbf729_oor_dumped == 0ull)
	{
		g_fbf729_oor_dumped = 1ull;
		dlwa_dump_at_anchor(va, words, nw);
	}
}
/* [fbf729 END] */

/* Newest-last dump of whatever the ring still holds. */
static void pw_dump_enq_ring(void)
{
	const uint64_t have = g_pw_enq_n < PW_ENQ_RING ? g_pw_enq_n : PW_ENQ_RING;
	const uint64_t first = g_pw_enq_n - have;
	fprintf(stderr, "[pwW568] ENQRING recorded=%llu shown=%llu "
	        "last_dpc_current=0x%llX\n",
	        (unsigned long long)g_pw_enq_n, (unsigned long long)have,
	        (unsigned long long)st.last_dpc_current);
	for (uint64_t k = first; k < g_pw_enq_n; k++)
	{
		const PwEnqRec &r = g_pw_enq[k % PW_ENQ_RING];
		char pay[8 * 12 + 1];
		unsigned used = 0;
		pay[0] = 0;
		for (unsigned q = 0; q < r.npay; q++)
		{
			const int n = snprintf(pay + used, sizeof pay - used, "%s%08X",
			                       q ? "," : "", (unsigned)r.pay[q]);
			if (n < 0 || (unsigned)n >= sizeof pay - used) break;
			used += (unsigned)n;
		}
		fprintf(stderr, "[pwW568]  ENQ#%llu va=0x%llX op6=0x%02X"
		        " nwords=%u words=[%s] path=%s\n",
		        (unsigned long long)k, (unsigned long long)r.va,
		        (unsigned)((r.head >> 24) & 0x3Fu), r.nw, pay,
		        r.path ? r.path : "?");
	}
}

/* [pwW568] RENDER-TARGET REGISTER SHADOW. The command ring above is bounded, but
 * parallel-rdp latches its framebuffers in STATE: triangles inherit whatever
 * base an earlier SetColorImage/SetMaskImage established. So every framed command
 * whose dispatch key is one of those setters updates this always-current shadow
 * (pinned law, third_party/prdp_src/parallel-rdp/rdp_device.cpp:
 *   op_set_color_image :421 -- fmt=(w0>>21)&7 size=(w0>>19)&3 width=(w0&1023)+1
 *                          addr=words[1]&0xffffff -> set_color_framebuffer
 *   op_set_mask_image  :     addr=words[1]&0xffffff -> set_depth_framebuffer
 *   op_fill_rectangle  :     solid-color rect writer), and rd_writeback() prints
 * it on the FIRST district hit. That converts "the GPU put pixels in the MusyX
 * pool" into "this command, at this VA, with this framebuffer base, did". */
struct PwRegShadow { bool valid; unsigned op6; uint32_t w0, w1; unsigned nw;
                     uint64_t va, enq_ord; uint64_t win_lo, win_hi; };
static const char *const g_pw_reg_name[3] = {
	"set_color_image(0x3f)", "set_mask_image_depth(0x3e)", "fill_rectangle(0x36)" };
static PwRegShadow g_pw_reg[3];
/* The framed DPC window the shadow-establishing command was walked from, so a
 * suspicious anchor can be judged against the bracket we were actually feeding. */
static uint64_t    g_pw_walk_lo, g_pw_walk_hi;
/* FAMILY CENSUS (AGENTS "Family Question" law): upstream masks framebuffer
 * addresses to 24 bits (rdp_device.cpp op_set_color_image / op_set_mask_image:
 * addr = words[1] & 0xffffff) while our guest-visible store is only
 * IJIM_RDRAM_SIZE bytes -- the seam [cs37][R9] recorded but deliberately did not
 * paper over. Count EVERY latched anchor that lands beyond the arena, and name
 * the FIRST one loudly, so the finding is a measured family, not an anecdote. */
static uint64_t    g_pw_anchor_oor_color, g_pw_anchor_oor_depth;
static PwRegShadow g_pw_anchor_oor_first;
static const char *g_pw_anchor_oor_first_kind = nullptr;

/* [dlwa576] DISPLAY-LIST WORD ATTRIBUTION trace. When the PW568 OOR-anchor
 * detector fires we need the BYTE-LEVEL framing that produced the bogus
 * SetColorImage, to adjudicate H-A (the game really programs these words at a
 * genuine command boundary) vs H-B (our dpc_range walker mis-frames and reads
 * mid-command / padding bytes as a command header). We record every command the
 * CURRENT ijim_rdp_be_dpc_range walk framed (va, op6, nwords) plus the ACTUAL
 * (post-resume) walk base/end, and on the first OOR anchor dump the whole walk
 * range as raw words with command-start markers so the tiling can be verified by
 * hand against the F3DEX-family RDP command contract (ares n64/rdp/render.cpp
 * uses the SAME 6-bit opcode mask op>>56&0x3f, so the mask itself is NOT the
 * defect; only the framing can be). Gated behind IJIM_DBG_DLWA576: zero cost
 * when unarmed (one memoized getenv), zero behaviour change. */
struct DlwaTraceRec { uint32_t va; unsigned op6; unsigned nw; };
static DlwaTraceRec g_dlwa_trace[192];
static unsigned     g_dlwa_trace_n;
static uint32_t     g_dlwa_walk_base, g_dlwa_walk_end;
static int dlwa_armed(void)
{
	static int on = -1;
	if (on < 0) on = getenv("IJIM_DBG_DLWA576") ? 1 : 0;
	return on;
}
static void dlwa_trace_reset(uint32_t base, uint32_t end)
{
	g_dlwa_trace_n = 0; g_dlwa_walk_base = base; g_dlwa_walk_end = end;
}
static void dlwa_trace_push(uint32_t va, unsigned op6, unsigned nw)
{
	if (g_dlwa_trace_n < sizeof g_dlwa_trace / sizeof g_dlwa_trace[0])
	{
		g_dlwa_trace[g_dlwa_trace_n].va  = va;
		g_dlwa_trace[g_dlwa_trace_n].op6 = op6;
		g_dlwa_trace[g_dlwa_trace_n].nw  = nw;
		g_dlwa_trace_n++;
	}
}
static void dlwa_dump_at_anchor(uint64_t anchor_va, const uint32_t *words,
                               unsigned nw)
{
	if (!dlwa_armed() || !g_src_mem)
		return;
	fprintf(stderr, "[dlwa576] === OOR-ANCHOR FRAMING DUMP ===\n");
	fprintf(stderr, "[dlwa576] walk base=0x%08X end=0x%08X orig_win=[0x%llX..0x%llX)"
	        " anchor=0x%llX off_base=0x%llX off_win=0x%llX anchor_words=[%08X,%08X]"
	        " anchor_nwords=%u\n",
	        g_dlwa_walk_base, g_dlwa_walk_end,
	        (unsigned long long)g_pw_walk_lo, (unsigned long long)g_pw_walk_hi,
	        (unsigned long long)anchor_va,
	        (unsigned long long)(anchor_va - (uint64_t)g_dlwa_walk_base),
	        (unsigned long long)(anchor_va - g_pw_walk_lo),
	        nw >= 1u ? (unsigned)words[0] : 0u,
	        nw >= 2u ? (unsigned)words[1] : 0u, nw);
	fprintf(stderr, "[dlwa576] framing trace (%u cmds this walk):\n", g_dlwa_trace_n);
	for (unsigned i = 0; i < g_dlwa_trace_n; i++)
		fprintf(stderr, "[dlwa576]   #%u va=0x%08X op6=0x%02X nwords=%u end=0x%08X\n",
		        i, g_dlwa_trace[i].va, g_dlwa_trace[i].op6, g_dlwa_trace[i].nw,
		        g_dlwa_trace[i].va + g_dlwa_trace[i].nw * 4u);
	/* Preceding-command adjacency check: is the anchor exactly at the previous
	 * command's end? A mis-frame shows as a gap/overlap here. */
	if (g_dlwa_trace_n >= 2u)
	{
		const DlwaTraceRec &p = g_dlwa_trace[g_dlwa_trace_n - 2u];
		const uint32_t p_end = p.va + p.nw * 4u;
		fprintf(stderr, "[dlwa576] prev cmd #%u va=0x%08X op6=0x%02X nw=%u end=0x%08X"
		        " -> anchor delta=%+lld bytes (%s)\n",
		        g_dlwa_trace_n - 2u, p.va, p.op6, p.nw, p_end,
		        (long long)((int64_t)anchor_va - (int64_t)p_end),
		        ((int64_t)anchor_va == (int64_t)p_end) ? "TILED" : "MISALIGNED");
	}
	/* Raw walk-range words with markers: C=command start, *=anchor, .=payload. */
	fprintf(stderr, "[dlwa576] raw walk-range words (C=cmd start, *=anchor, .=payload):\n");
	unsigned shown = 0;
	for (uint32_t va = g_dlwa_walk_base; va + 4u <= g_dlwa_walk_end && shown < 256u;
	     va += 4u, shown++)
	{
		uint32_t w = 0;
		if (ijim_mem_read32(g_src_mem, va, &w) != 0)
		{
			fprintf(stderr, "[dlwa576]   ? 0x%08X: READFAIL\n", va);
			break;
		}
		char mark = '.';
		for (unsigned i = 0; i < g_dlwa_trace_n; i++)
			if (g_dlwa_trace[i].va == va) { mark = 'C'; break; }
		if ((uint64_t)va == anchor_va) mark = '*';
		fprintf(stderr, "[dlwa576]   %c 0x%08X: %08X\n", mark, va, w);
	}
	fflush(stderr);
}

static void pw_shadow_update(uint64_t va, const uint32_t *words, unsigned nw,
                             unsigned op6)
{
	int slot = -1;
	if (op6 == 0x3Fu)      slot = 0;            /* color framebuffer           */
	else if (op6 == 0x3Eu) slot = 1;            /* depth framebuffer           */
	else if (op6 == 0x36u) slot = 2;            /* fill rectangle              */
	if (slot < 0 || nw < 2u)
		return;
	PwRegShadow &r = g_pw_reg[slot];
	r.valid   = true;
	r.op6     = op6;
	r.w0      = words[0];
	r.w1      = words[1];
	r.nw      = nw;
	r.va      = va;
	r.enq_ord = g_pw_enq_n - 1ull;               /* ring index just recorded    */
	r.win_lo  = g_pw_walk_lo;
	r.win_hi  = g_pw_walk_hi;
	const uint64_t arena = g_src_mem ? (uint64_t)g_src_mem->size : 0x00800000ull;
	const uint64_t anchor = (uint64_t)(words[1] & 0xFFFFFFu);
	if ((slot == 0 || slot == 1) && anchor + 4ull > arena)
	{
		uint64_t &cnt = (slot == 0) ? g_pw_anchor_oor_color : g_pw_anchor_oor_depth;
		cnt++;
		if (cnt == 1ull)
		{
			g_pw_anchor_oor_first = r;
			g_pw_anchor_oor_first_kind = g_pw_reg_name[slot];
			fprintf(stderr, "[pwW568] ANCHOR-OOR-FIRST kind=%s enq=%llu"
			        " va=0x%llX window=[0x%llX..0x%llX) words=[%08X,%08X]"
			        " masked_addr=0x%06X arena=0x%llX fmt=%u size=%u width=%u\n",
			        g_pw_reg_name[slot], (unsigned long long)r.enq_ord,
			        (unsigned long long)r.va, (unsigned long long)r.win_lo,
			        (unsigned long long)r.win_hi, (unsigned)r.w0, (unsigned)r.w1,
			        (unsigned)anchor, (unsigned long long)arena,
			        (unsigned)((words[0] >> 21) & 7u),
			        (unsigned)((words[0] >> 19) & 3u),
			        (unsigned)((words[0] & 1023u) + 1u));
			dlwa_dump_at_anchor(va, words, nw);   /* [dlwa576] byte-level framing */
		}
	}
}

static void pw_dump_reg_shadow(void)
{
	fprintf(stderr, "[pwW568] REGSHADOW (last render-target setters latched "
	        "before the landing)\n");
	for (unsigned s = 0; s < 3u; s++)
	{
		const PwRegShadow &r = g_pw_reg[s];
		if (!r.valid)
		{
			fprintf(stderr, "[pwW568]  %-28s never_seen\n", g_pw_reg_name[s]);
			continue;
		}
		if (s == 0u)
			fprintf(stderr, "[pwW568]  %-28s enq=%llu va=0x%llX win=[0x%llX..0x%llX)"
			        " words=[%08X,%08X] fb_addr=0x%06X fmt=%u size=%u width=%u\n",
			        g_pw_reg_name[s], (unsigned long long)r.enq_ord,
			        (unsigned long long)r.va, (unsigned long long)r.win_lo,
			        (unsigned long long)r.win_hi,
			        (unsigned)r.w0, (unsigned)r.w1,
			        (unsigned)(r.w1 & 0xFFFFFFu), (unsigned)((r.w0 >> 21) & 7u),
			        (unsigned)((r.w0 >> 19) & 3u), (unsigned)((r.w0 & 1023u) + 1u));
		else if (s == 1u)
			fprintf(stderr, "[pwW568]  %-28s enq=%llu va=0x%llX win=[0x%llX..0x%llX)"
			        " words=[%08X,%08X] z_addr=0x%06X\n",
			        g_pw_reg_name[s], (unsigned long long)r.enq_ord,
			        (unsigned long long)r.va, (unsigned long long)r.win_lo,
			        (unsigned long long)r.win_hi,
			        (unsigned)r.w0, (unsigned)r.w1,
			        (unsigned)(r.w1 & 0xFFFFFFu));
		else
			fprintf(stderr, "[pwW568]  %-28s enq=%llu va=0x%llX win=[0x%llX..0x%llX)"
			        " words=[%08X,%08X]\n",
			        g_pw_reg_name[s], (unsigned long long)r.enq_ord,
			        (unsigned long long)r.va, (unsigned long long)r.win_lo,
			        (unsigned long long)r.win_hi,
			        (unsigned)r.w0, (unsigned)r.w1);
	}
	fprintf(stderr, "[pwW568] ANCHOROOR color_beyond_arena=%llu"
	        " depth_beyond_arena=%llu%s%s\n",
	        (unsigned long long)g_pw_anchor_oor_color,
	        (unsigned long long)g_pw_anchor_oor_depth,
	        g_pw_anchor_oor_first_kind ? " first=" : "",
	        g_pw_anchor_oor_first_kind ? g_pw_anchor_oor_first_kind : "");
}

/* [dirtyRegionDR572 FBSPAN] One ATTENTION line per writeback landing event:
 * what range actually changed vs the render-target anchors OUR funnel latched.
 * Pure report; changes NO behavior, clamps NOTHING. NOT_NEAR_ANCHOR means the
 * landed span starts more than DR_FBSPAN_NEAR_WORDS from EVERY valid anchor --
 * an attention heuristic on provenance, not a correctness verdict (a legitimate
 * draw far from any recent setter would also flag). Reads WTR568's richer
 * shadow when their sentinel ran too (identical masked-address law). */
static void dr572_wb_span_note(const char *path)
{
	const uint64_t arena_words = st.rd_words;
	uint64_t near_dist = ~0ull;
	bool any_anchor = false;
	for (int s = 0; s < 2; s++)
	{
		if (!dr_anchor[s].valid) continue;
		any_anchor = true;
		const uint64_t aw = ((uint64_t)dr_anchor[s].addr_masked >> 2u);
		const uint64_t d = (aw > dr_wbsp_lo) ? (aw - dr_wbsp_lo)
		                                     : (dr_wbsp_lo - aw);
		if (d < near_dist) near_dist = d;
	}
	const bool notnear = any_anchor && (near_dist > DR_FBSPAN_NEAR_WORDS);
	dr_wbsp_events++; dr_wbsp_words_total += dr_wbsp_cnt;
	if (notnear) dr_wbsp_notnear++;
	if (!any_anchor) dr_wbsp_noanchor++;
	if (dr_wbsp_lo < dr_wbsp_minlo) dr_wbsp_minlo = dr_wbsp_lo;
	if (dr_wbsp_hi > dr_wbsp_maxhi) dr_wbsp_maxhi = dr_wbsp_hi;
	const uint32_t cw = dr_anchor[0].valid
	    ? ((dr_anchor[0].w0 & 1023u) + 1u) : 0u;
	fprintf(stderr, "[dr572] WBSPAN path=%s words=%llu pa=[0x%07X..0x%07X]"
	        " cfb(addr=0x%06X w_px=%u fmt=%u size=%u seen=%d)"
	        " z(addr=0x%06X seen=%d) near_anchor_words=%llu%s%s\n",
	        path ? path : "?", (unsigned long long)dr_wbsp_cnt,
	        (unsigned)(dr_wbsp_lo * 4ull), (unsigned)(dr_wbsp_hi * 4ull),
	        dr_anchor[0].valid ? (unsigned)dr_anchor[0].addr_masked : 0u,
	        (unsigned)cw,
	        dr_anchor[0].valid ? (unsigned)((dr_anchor[0].w0 >> 21) & 7u) : 0u,
	        dr_anchor[0].valid ? (unsigned)((dr_anchor[0].w0 >> 19) & 3u) : 0u,
	        dr_anchor[0].valid ? 1 : 0,
	        dr_anchor[1].valid ? (unsigned)dr_anchor[1].addr_masked : 0u,
	        dr_anchor[1].valid ? 1 : 0,
	        any_anchor ? (unsigned long long)near_dist : ~0ull,
	        notnear ? " FLAG=NOT_NEAR_ANCHOR" : "",
	        !any_anchor ? " FLAG=NO_ANCHOR_SEEN_YET" : "");
	(void) arena_words;   /* span bounds are arena-bounded by loop law: an
	                       * out-of-arena DESTINATION is structurally impossible
	                       * here; the OUT-OF-ARENA hazard lives in the ANCHOR's
	                       * programmed extent, reported via WTR568's
	                       * ANCHOROOR census and the addr fields above. */
}

/* [pwW568] teardown tally: printed by a TU-local destructor so absence gets a
 * COUNTED receipt (not silence) on any normal process exit, without adding a
 * single symbol to the backend's public C API. */
namespace {
struct PwRdwbTallyAtExit {
	~PwRdwbTallyAtExit()
	{
		if (!getenv("IJIM_DBG_PW568"))
			return;
		fprintf(stderr, "[pwW568] RDWBTALLY hits=%llu rows=%llu dropped=%llu"
		        " span_idx=[0x%llX..0x%llX] anchor_oor_color=%llu"
		        " anchor_oor_depth=%llu oor_withheld_cf=%llu\n",
		        (unsigned long long)g_pw_rdwb_hits,
		        (unsigned long long)g_pw_rdwb_rows,
		        (unsigned long long)g_pw_rdwb_dropped,
		        (unsigned long long)PW_RDWB_LO, (unsigned long long)PW_RDWB_HI,
		        (unsigned long long)g_pw_anchor_oor_color,
		        (unsigned long long)g_pw_anchor_oor_depth,
		        (unsigned long long)g_pw_oor_dropped);
		fflush(stderr);
	}
};
PwRdwbTallyAtExit g_pw_rdwb_tally_at_exit;
}

/* State-touching halves live BELOW BackendState (visibility law); declared
 * INSIDE this namespace so they share identity with their definitions. */
static void dr572_survey_scan(void);
static bool dr572_take_entry(void);

/* [perfRealtime] UNIFIED ZERO-COPY RDRAM:
 * g_src_mem->phys is stored in host-native 32-bit word order (XOR-3/XOR-2) and
 * bound directly into CommandProcessor. No 8 MiB mirror copy, no 8 MiB snap
 * scan, and no per-bracket signal_timeline() fence storm. */
/* [rdplg760 TIER 2] Selective writeback: after a completed device batch, every
 * byte the DEVICE wrote into the shadow (= diff vs the exact bytes we uploaded
 * at bracket entry; composition and arena-wrap already resolved by the device
 * itself, unlike tier-1's base-only view) is copied back into guest phys —
 * raw same-layout words, exactly what the unified direct bind would have left
 * there — EXCEPT words whose PA sits in the forbidden low band, which are
 * discarded with named rows. Base bookkeeping syncs on EVERY handled word so
 * one device intent counts once across repeated apply passes.                  */
static void yra_gb_apply_diffs(void)
{
	if (!yra_gb_mode || !yra_abl_bind || !g_src_mem)
		return;
	fbspan_arm_init();   /* [bdr773FBWIRE] production-path census entry      */
	/* [bdr773GBHIT] _DBG window census over THIS lane's three forensic spans:
	 * every APPLIED device word landing inside POOL (coldtbl instance-pool
	 * era), SLAB (retail-zero contamination slab certified by BDR773 blob
	 * diff), or PHDL (phantom-DL span of WTR568/YRA760 lineage) is counted
	 * and sampled per call; rows printed once per call with any hit, capped
	 * 32/class. Carries the membership CONTEXT (scissor validity, latch addrs)
	 * that OUT_OF_SPAN refuse-rows already show but APPLIED rows never did. */
	struct Gbh { uint32_t lo, hi; const char *nm; unsigned n, emitted;
	             uint32_t s_pa[6], s_v[6]; } gbh[3] =
	  { { 0x0014C000u, 0x00170000u, "POOL", 0, 0, {}, {} },
	    { 0x0045B800u, 0x00462800u, "SLAB", 0, 0, {}, {} },
	    { 0x00671400u, 0x00671D00u, "PHDL", 0, 0, {}, {} } };
	const uint32_t *sh = reinterpret_cast<const uint32_t *>(yra_abl_bind);
	uint32_t *bs = reinterpret_cast<uint32_t *>(yra_gb_base.data());
	uint32_t *gp = reinterpret_cast<uint32_t *>(g_src_mem->phys);
	const uint64_t nw = g_src_mem->size / 4u;
	/* [fastDefaultGuardbind] Page-granularity SIMD memcmp fast-skip: ~98% of
	 * the 8 MiB arena is untouched by the GPU in any batch; skipping clean
	 * 4 KiB pages avoids scalar per-word branches across all 2M words while
	 * remaining bit-identical on every modified word.                        */
	for (uint64_t p = 0; p < nw; p += 1024u)
	{
		const uint64_t chunk = (nw - p < 1024u) ? (nw - p) : 1024u;
		if (memcmp(sh + p, bs + p, (size_t)(chunk * 4u)) == 0)
			continue;
		const uint64_t page = p >> 10u;
		for (uint64_t i = p; i < p + chunk; i++)
		{
			const uint32_t v = sh[i];
			if (v == bs[i])
				continue;
			const uint32_t pa = (uint32_t)(i * 4u);
			const bool     lowband = pa < RDPLG_LOW_OS_HI;
			int            spanw = -1;
			const bool     inspan = rdplg_pa_in_latched(pa, &spanw);
			if (lowband || !inspan)
			{
				if (page < 2048u)
					yra_gb_refused_pages[page >> 6u] |= (1ull << (page & 63u));
				/* Classification for the promotion-overlap adjudication: BOTH =
				 * span-validator and band agree; LOWBAND_INSPAN = band-backstop
				 * kills what spans accepted (zero-regression guarantee vs captures
				 * D/E); OUT_OF_SPAN = NEW deaths the band alone would have missed. */
				if (lowband && inspan)       rdplg_band_only_would++;
				else if (!lowband && !inspan) rdplg_spanonly++;
				else                          rdplg_ovl_both++;
				yra_gb_refused++;
				if (++yra_gb_rows <= 64ull)
					fprintf(stderr, "[rdplg760] WB-REFUSE cls=%s pa=0x%08X"
					        " guest_now=0x%08X device_word=0x%08X floor=0x%06X"
					        " color=0x%08X zmask=0x%08X xh=%u yh=%u gen=%llu"
					        " -- device write discarded (GUARDBIND tier2)\n",
					        (lowband && inspan) ? "LOWBAND_INSPAN"
					            : (lowband ? "BOTH" : "OUT_OF_SPAN"),
					        pa, gp[pa >> 2], v, RDPLG_LOW_OS_HI,
					        rdplg_latch[0].valid ? rdplg_latch[0].addr : 0xDEADu,
					        rdplg_latch[1].valid ? rdplg_latch[1].addr : 0xDEADu,
					        rdplg_scis.valid ? rdplg_scis.lo_px : 0xFFFFFu,
					        rdplg_scis.valid ? rdplg_scis.hi_rows : 0xFFFFFu,
					        (unsigned long long)yra_abl_uploads);
				else if (yra_gb_rows == 65ull)
					fprintf(stderr, "[rdplg760] WB-REFUSE rows suppressed beyond"
					                " 64 (totals still printed at exit)\n");
			}
			else
			{
				const uint32_t old_guest = gp[i];
				gp[i] = v;
				yra_gb_applied++;
				if (g_dr_fbspan)   /* [bdr773GBHIT] applied-word window sample */
					for (int wk = 0; wk < 3; wk++)
						if (pa >= gbh[wk].lo && pa < gbh[wk].hi)
						{
							if (gbh[wk].n < 6u)
							{ gbh[wk].s_pa[gbh[wk].n] = pa;
							  gbh[wk].s_v[gbh[wk].n] = v; }
							gbh[wk].n++;
						}
				/* (ii) discriminator audit: EVERY device-applied word landing on the
				 * phantom-DL span (±1 page margin, declared [0x00671400,0x00671D00))
				 * prints old->new with bracket-gen so H-B "plant-by-our-scatter"
				 * gets positively dated against rdplg_first_bad_gen. Cap 64 rows,
				 * total always in SUMMARY.                                          */
				if (pa >= RDPLG_DLW_LO && pa < RDPLG_DLW_HI)
				{
					rdplg_dlw_applied++;
					if (++rdplg_dlw_rows <= 64ull)
						fprintf(stderr, "[rdplg760] DLW-APPLY pa=0x%08X"
						        " guest_old=0x%08X device_word=0x%08X gen=%llu"
						        " -- device write INTO phantom-DL span\n",
						        pa, old_guest, v,
						        (unsigned long long)yra_abl_uploads);
					else if (rdplg_dlw_rows == 65ull)
						fprintf(stderr, "[rdplg760] DLW-APPLY rows suppressed"
						                " beyond 64 (total still printed)\n");
				}
				/* LATCH-PENDING self-witness (fleet clause): first applied word per
				 * fail-open reason prints exactly one row.                        */
				{
					int rsn = -1;
					if (!rdplg_latch[0].valid && !rdplg_latch[1].valid)
						rsn = 0;               /* empty union                      */
					else if (rdplg_unprog)
						rsn = 1;               /* special-family uncertainty       */
					if (rsn >= 0)
					{
						(rsn ? rdplg_failopen_spec : rdplg_failopen_empty)++;
						if (!rdplg_pending_printed[rsn])
						{
							rdplg_pending_printed[rsn] = 1;
							fprintf(stderr, "[rdplg760] LATCH-PENDING reason=%s"
							        " applying pa=0x%08X device_word=0x%08X"
							        " gen=%llu (fail-open by adjudication;"
							        " totals in SUMMARY)\n",
							        rsn ? "SPECIAL_UNCERTAIN" : "EMPTY_UNION",
							        pa, v,
							        (unsigned long long)yra_abl_uploads);
						}
					}
				}
			}
			bs[i] = v;                          /* intent consumed: applied OR cut  */
		}
	}
	if (g_dr_fbspan)   /* [bdr773GBHIT] one fact row per watched span w/ hits */
		for (int wk = 0; wk < 3; wk++)
			if (gbh[wk].n && gbh[wk].emitted < 32u)
			{
				gbh[wk].emitted++;
				fprintf(stderr, "[dr572] GBHIT w=%s applied_hits=%u"
				        " gen=%llu scis_valid=%d(xlo_px=%u yhi_rows=%u)"
				        " color=0x%06X zmask=0x%06X samples=",
				        gbh[wk].nm, gbh[wk].n,
				        (unsigned long long)yra_abl_uploads,
				        rdplg_scis.valid ? 1 : 0,
				        rdplg_scis.valid ? rdplg_scis.lo_px : 0xFFFFFu,
				        rdplg_scis.valid ? rdplg_scis.hi_rows : 0xFFFFFu,
				        rdplg_latch[0].valid ? rdplg_latch[0].addr : 0xDEADu,
				        rdplg_latch[1].valid ? rdplg_latch[1].addr : 0xDEADu);
				for (unsigned q = 0u; q < (gbh[wk].n < 6u ? gbh[wk].n : 6u); q++)
					fprintf(stderr, " {0x%X:%08X}", gbh[wk].s_pa[q],
					        gbh[wk].s_v[q]);
				fputc('\n', stderr);
			}
}

void rd_view_in()
{
	if (st.in_dpc_batch && st.batch_in_synced && !st.rd_gpu_pending)
		return;
	if (st.fast_interactive && st.in_dpc_batch && !st.rd_gpu_pending &&
	    yra_abl_bind == nullptr && !st.rd_view_owned)
	{
		st.batch_in_synced = true;
		return;
	}
	P570Scope s_total(p570_viewin);
	render_wait_idle();
	if (st.rd_gpu_pending)
	{
		(void)rd_quiesce();
		st.rd_gpu_pending = false;
	}
	if (st.in_dpc_batch)
		st.batch_in_synced = true;
	if (yra_abl_bind != nullptr)
	{
		/* [yra760ABLATE/rdplg760] bound memory is the shadow, not guest phys:
		 * quiesced above, so all submitted device work is complete and race-
		 * free here (DPC-wait law parks host between brackets; RO capture
		 * empirically clean). GUARDBIND first re-admits legal device writes
		 * into guest phys (band-excepted), then both refresh modes re-anchor
		 * the shadow from LIVE guest bytes (unified layout law = direct host
		 * word order, plain memcpy, no bswap); FULL ablation deliberately
		 * never refreshes (frozen snapshot by design). */
		if (yra_gb_mode)
		{
			yra_gb_apply_diffs();
			rdplg_batch_nhist = 0u;             /* field targets drained            */
			P570Scope s_copy(p570_bswap);
			/* [fastDefaultGuardbind] Dirty-page-only re-anchor: after
			 * yra_gb_apply_diffs(), yra_gb_base matches yra_abl_bind everywhere
			 * and differs from g_src_mem->phys ONLY on pages modified by the
			 * guest CPU since the last sync OR pages where a GPU write was
			 * refused (yra_gb_refused_pages). Skipping clean pages cuts memory
			 * write bandwidth ~10-40x while keeping shadow+base byte-identical
			 * to a full 8 MiB memcpy.                                         */
			const uint8_t *gp = static_cast<const uint8_t *>(g_src_mem->phys);
			uint8_t *sh = yra_abl_bind;
			uint8_t *bs = yra_gb_base.data();
			const size_t sz = static_cast<size_t>(g_src_mem->size);
			for (size_t off = 0; off < sz; off += 4096u)
			{
				const size_t chunk = (sz - off < 4096u) ? (sz - off) : 4096u;
				const size_t page = off >> 12u;
				bool dirty = (page >= 2048u) ||
				    ((yra_gb_refused_pages[page >> 6u] & (1ull << (page & 63u))) != 0ull) ||
				    (memcmp(gp + off, bs + off, chunk) != 0);
				if (dirty)
				{
					memcpy(sh + off, gp + off, chunk);
					memcpy(bs + off, gp + off, chunk);
					if (page < 2048u)
						yra_gb_refused_pages[page >> 6u] &= ~(1ull << (page & 63u));
				}
			}
			if ((++yra_abl_uploads) == 1ull ||
			    (yra_abl_uploads % 20000ull) == 0ull)
				fprintf(stderr, "[rdplg760] uploads=%llu live phys->shadow+"
				                "base re-anchor after selective writeback\n",
				        (unsigned long long)yra_abl_uploads);
		}
		else if (yra_abl_ro)
		{
			P570Scope s_copy(p570_bswap);
			memcpy(yra_abl_bind, g_src_mem->phys, (size_t)g_src_mem->size);
			if ((++yra_abl_uploads) == 1ull ||
			    (yra_abl_uploads % 20000ull) == 0ull)
				fprintf(stderr, "[yra760abl] uploads=%llu live phys->shadow"
				                " re-anchor (RO passthrough)\n",
				        (unsigned long long)yra_abl_uploads);
		}
		return;
	}
	if (!st.rd_view_owned)
		return;
	/* Legacy mirror fallback (unreachable when unified zero-copy is active). */
	P570Scope s_copy(p570_bswap);
	const uint32_t *g = reinterpret_cast<const uint32_t *>(g_src_mem->phys);
	for (uint64_t i = 0; i < st.rd_words; i++)
	{
		const uint32_t v = __builtin_bswap32(g[i]);
		st.rd_view[i] = v;
		st.rd_snap[i] = v;
	}
}

void rd_view_out()
{
	if (yra_abl_bind != nullptr && yra_gb_mode)
	{
		/* [rdplg760] explicit-completion boundary: drain device intent now so
		 * a guest CPU read behind DPC-wait sees every legal word already in
		 * phys; forbidden-band words stay discarded. */
		yra_gb_apply_diffs();
		st.rd_gpu_pending = false;
		return;
	}
	if (!st.rd_view_owned)
	{
		st.rd_gpu_pending = false;
		return;
	}
	const uint32_t *m = rd_quiesce();
	rd_writeback(m, "rd_view_out");
	st.rd_gpu_pending = false;
	g_mirror_synced_once = false;
}
/* [feedI END] */

/* ===========================================================================
 * [dirtyRegionDR572 STATE HALF] BackendState-visible pieces (law block above
 * the WSI banner). Placed here because they deref st.rd_view/rd_snap/rd_words
 * and g_src_mem, which are declared between the two halves. */

/* DR-A receipt engine: classify every word-diff since last sync into guest-
 * MARKED vs UNMARKED (=device-or-bypass) while the legacy copy still runs
 * unobserved-semantics. Pure observation; never mutates view/snap/guest. */
static void dr572_survey_scan(void)
{
	if (!g_dr_survey || dr_svy_scanned >= g_dr_scan_cap) return;
	if (ijim_mem_write_observer != (ijim_mem_write_obs_fn)dr572_store_watch)
		return;                                  /* marks unavailable            */
	const uint32_t *gv = reinterpret_cast<const uint32_t *>(g_src_mem->phys);
	unsigned long long marked_diff = 0, unmarked_diff = 0;
	for (uint64_t i = 0; i < st.rd_words; i++)
	{
		const uint32_t want = __builtin_bswap32(gv[i]);
		if (st.rd_view[i] == want) continue;
		const unsigned gran = static_cast<unsigned>(i >> DR_GRAN_SHIFT);
		if (gran < g_dr_ngran && g_dr_stamp[gran] == g_dr_gen)
			marked_diff++;
		else
		{
			unmarked_diff++;
			if (dr_nsamp < 24u)
			{
				dr_samples[dr_nsamp].ordinal   = dr_svy_scanned;
				dr_samples[dr_nsamp].word_addr = static_cast<uint32_t>(i * 4u);
				dr_samples[dr_nsamp].dev_act   = g_dr_dev_active ? 1 : 0;
				dr_nsamp++;
			}
		}
	}
	const unsigned long long ng = g_dr_list.size();
	unsigned b0 = 0; while (b0 < 23u && (1ull << b0) <= ng) b0++;
	dr_svy_hist_grans[b0]++;
	unsigned b1 = 0; while (b1 < 23u && (1ull << b1) <= unmarked_diff) b1++;
	dr_svy_hist_unmarked[b1]++;
	dr_svy_scanned++; dr_svy_diff_words += marked_diff + unmarked_diff;
	dr_svy_marked_diff += marked_diff; dr_svy_unmarked_diff += unmarked_diff;
	if (unmarked_diff && !g_dr_dev_active) dr_svy_redflag_entries++;
	if (ng > dr_max_dirty_grans) dr_max_dirty_grans = ng;
	if (marked_diff > dr_max_dirty_words) dr_max_dirty_words = marked_diff;
	dr_sum_dirty_grans += ng;
	if ((dr_svy_scanned % 20000ull) == 0ull)
		fprintf(stderr, "[dr572] SURVEY-PROGRESS scanned=%llu unmarked_total=%llu "
		        "redflags=%llu max_grans=%llu\n",
		        dr_svy_scanned, dr_svy_unmarked_diff, dr_svy_redflag_entries,
		        dr_max_dirty_grans);
	fflush(stderr);
}

/* Whole-window equality audit used by VERIFY after a precise sync. Returns
 * count of words violating view==bswap(guest) AND repairs them in place (the
 * honest full-copy content), so shipped-leg content is never knowingly stale. */
static uint64_t dr572_verify_window(bool did_repair)
{
	const uint32_t *gv = reinterpret_cast<const uint32_t *>(g_src_mem->phys);
	uint64_t bad = 0;
	for (uint64_t i = 0; i < st.rd_words; i++)
	{
		const uint32_t want = __builtin_bswap32(gv[i]);
		if (st.rd_view[i] != want)
		{
			if (bad < 8ull)
			{
				const unsigned gr = static_cast<unsigned>(i >> DR_GRAN_SHIFT);
				const int marked = (gr < g_dr_ngran && g_dr_stamp[gr] == g_dr_gen)
				                       ? 1 : 0;
				fprintf(stderr, "[dr572] VIOLATION word=0x%llX view=0x%08X "
				        "want=0x%08X snap=0x%08X entry=%llu repair=%d dev=%d"
				        " gran_marked=%d\n",
				        (unsigned long long)(i * 4u), st.rd_view[i], want,
				        st.rd_snap[i], dr_entries, did_repair ? 1 : 0,
				        g_dr_dev_active ? 1 : 0, marked);
			}
			st.rd_view[i] = st.rd_snap[i] = want;
			bad++;
		}
	}
	return bad;
}

static bool dr_precise_ok(void)
{
	static int prec_gate = -1;                 /* memoized sentinel latch       */
	if (prec_gate < 0)
		prec_gate = ijim_rdp_be_dr572_sentinel_on(getenv("IJIM_DR572_PRECISE"))
		            ? 1 : 0;
	if (!prec_gate)
		return false; /* [SAFETY GATE] Precise import is an OPT-IN lane
	                   * experiment ONLY. Full-ride pixel A/B PROVED that any
	                   * conditional import -- and even a completion-wait added
	                   * ahead of the plain legacy copy (CAM_waitreplica_diag:
	                   * identical divergent ordinal set 165..177 vs reference)
	                   * -- changes guest-visible outcomes: pinned parallel-rdp
	                   * executes submitted batches on host workers whose
	                   * overlap with adapter-entry duration feeds back into
	                   * rasterizer INPUT visibility, so the per-bracket full
	                   * re-import is schedule-load-bearing, not redundant.
	                   * Default posture stays byte-identical to master tip. */
	if (!g_dr_coherent_confirmed || !g_dr_stamp) return false;
	if (ijim_mem_write_observer != (ijim_mem_write_obs_fn)dr572_store_watch)
	{
		/* [dirtyRegionDR572 COOPERATIVE RE-TAKE] The L2 observer slot is a
		 * single global and several _DBG lanes (pwW568 BUSWR, mgMG507, EA19
		 * dispatchers, tcbLinkPoisonS10 lineage) install it at FE startup,
		 * AFTER backend arm, WITHOUT chaining what they displace. Permanently
		 * disabling precision there (the perf570-memo discipline) would make
		 * precise import unreachable on exactly the instrumented legs where
		 * its data matters most, AND silently blind our store marking to any
		 * later legitimate owner. Instead we WRAP: the newer owner's function
		 * becomes our chained predecessor, so EVERY store still reaches them
		 * with identical arguments and synchronous-before-store ordering --
		 * their tallies cannot observe a semantic difference, only an extra
		 * upstream marker. Re-take is idempotent per foreign owner (we print
		 * loudly for the first few transitions, then stay quiet-but-counted). */
		g_dr_prev_observer = ijim_mem_write_observer;   /* may be NULL        */
		ijim_mem_set_write_observer(dr572_store_watch);
		if (!g_dr_slot_alive) { g_dr_slot_alive = true; }
		dr_retakes++;
		/* Stores committed while the foreign owner held the slot alone were
		 * never MARKED; force this entry through the honest legacy full copy
		 * so the precise baseline restarts from provably-fresh content. */
		g_dr_first_sync_done = false;
		if (dr_retakes <= 8ull)
			fprintf(stderr, "[dr572] OBSERVER RETAKE #%llu wrapped prior owner"
			        "=%p (their tap stays LIVE via chain; stores reach them"
			        " unchanged)\n", dr_retakes, (void *)g_dr_prev_observer);
	}
	if (g_dr_survey && dr_svy_scanned < g_dr_scan_cap)
		return false;                            /* observation window active    */
	return true;
}

/* Returns TRUE when the precise path completed the entry's re-sync; FALSE
 * means fall through to the legacy unconditional full copy. */
static bool dr572_take_entry(void)
{
	if (!dr_precise_ok()) return false;
	if (!g_dr_first_sync_done)                  /* first sync always full copy  */
		return false;
	dr_entries++;
	P570Scope s_copy(p570_bswap);               /* same bucket => ladder stays
	                                             * directly comparable          */
	/* [FIX-2 race barrier] Lavapipe executes submitted Vulkan batches on host
	 * WORKER threads that write FB words into our bound coherent view while
	 * this FE thread runs (perf570 MIRROR-SOUNDNESS v2 comment documents the
	 * same phenomenon). The VERIFY audit caught filler landing INTO my pass:
	 * repair restored word i before the late batch wrote it, so a conditional
	 * compare-copy is only byte-deterministic against a QUIET device. Wait
	 * for already-submitted work WITHOUT submitting anything new (exact pair
	 * rd_quiesce uses minus flush()/begin_read_rdram(): no new pipeline op,
	 * no map transition -- pure completion wait). Legacy never needs this:
	 * its unconditional whole-window store wins every word by construction
	 * ("copy last"), and its per-entry stomp erases late filler UNABSORBED;
	 * repairing to snap after the wait reproduces exactly that outcome value
	 * for every word (late device word -> restored to guest/snap value, not
	 * exported), which is the legacy-visible semantics. */
	if (st.processor)
	{
		const uint64_t tl_now = st.processor->signal_timeline();
		st.processor->wait_for_timeline(tl_now);
	}
	const uint32_t *gv = reinterpret_cast<const uint32_t *>(g_src_mem->phys);
	uint64_t repaired = 0, spanw = 0;

	/* (D) device-side repair: compare-only restore over unmarked words.
	 * [FIX after VERIFY caught 92 violations / fill-residue class] This pass
	 * runs on EVERY precise entry, NOT gated by g_dr_dev_active. Evidence:
	 * parallel-rdp mutates the bound rd_view through paths that enqueue NO
	 * display-list command observable at our funnels -- renderer-internal
	 * image<->imported-buffer transfers (perf570 comment names them
	 * COPY_FALLBACK semantics) fire during flush/read transitions, so an
	 * enqueue-time op table CANNOT be a complete writer attribution. The
	 * legacy posture survives this only because its unconditional full
	 * re-import silently wipes any unattributed mutation before anyone reads
	 * it; a precise import must instead REPAIR against the same ground truth
	 * every entry. Cost shape: read-mostly compare of ~2 M words (~cache-warm,
	 * branch-predicted equal) vs the legacy bswap+STORE loop we replace. */
	const bool dr_did_repair = true;
	if (true)
	{
		dr_scanrepair++;
		uint64_t i = 0;
		while (i < st.rd_words)
		{
			const unsigned gran = static_cast<unsigned>(i >> DR_GRAN_SHIFT);
			const uint64_t gend = std::min<uint64_t>(
			    st.rd_words, (uint64_t)(gran + 1u) << DR_GRAN_SHIFT);
			if (gran < g_dr_ngran && g_dr_stamp[gran] == g_dr_gen)
			{ i = gend; continue; }             /* marked: L1 rewrites it below */
			for (; i < gend; i++)
			{
				const uint32_t v = st.rd_view[i];
				if (v != st.rd_snap[i]) { st.rd_view[i] = st.rd_snap[i]; repaired++; }
			}
		}
	}
	else
		dr_fastpath++;

	/* (G) guest-side span import: bytes proportional to actual stores. */
	for (size_t k = 0; k < g_dr_list.size(); k++)
	{
		const uint64_t w0 = (uint64_t)g_dr_list[k] << DR_GRAN_SHIFT;
		const uint64_t w1 = std::min<uint64_t>(st.rd_words, w0 + DR_GRAN_WORDS);
		for (uint64_t i = w0; i < w1; i++)
		{
			const uint32_t v = __builtin_bswap32(gv[i]);
			st.rd_view[i] = v;
			st.rd_snap[i] = v;
		}
		spanw += w1 - w0;
	}

	const bool audit_bad = g_dr_verify && dr572_verify_window(dr_did_repair) > 0ull;
	if (audit_bad)
	{
		dr_violations_total++;
		if (dr_violations_total >= 8ull)
		{
			g_dr_slot_alive = false;            /* soundness tripped: go legacy */
			fprintf(stderr, "[dr572] PRECISE DISABLED reason=VERIFY_VIOLATIONS=%llu "
			        "(whole-window equality broken despite repair passes)\n",
			        dr_violations_total);
		}
	}

	dr_words_span_copied += spanw;
	dr_words_repaired    += repaired;
	if (g_dr_list.size() > dr_max_dirty_grans)
		dr_max_dirty_grans = g_dr_list.size();
	dr_sum_dirty_grans += g_dr_list.size();
	dr_clear_marks();
	g_dr_dev_active = false;
	/* Keep the perf570 epoch diagnostic coherent under precise mode too.
	 * (g_mirror_timeline deliberately left stale: CommandProcessor's only
	 * timeline accessor ENQUEUES an op -- never probe it for diagnostics.) */
	g_mirror_epoch = g_store_epoch;
	return true;
}
/* [dirtyRegionDR572 STATE HALF END] */

int arm_common(std::shared_ptr<PlatformBase> plat)
{
	if (st.sink != SINK_NONE)
		return IJIM_RDP_BE_E_ARGS;               /* already armed                */
	if (!g_src_mem || !ijim_mem_ready(g_src_mem))
		return IJIM_RDP_BE_E_ARGS;               /* set_rdram_source first       */
	if ((reinterpret_cast<uintptr_t>(g_src_mem->phys) & 0xFFFFu) != 0u)
		return IJIM_RDP_BE_E_ARGS;               /* external-host-memory alignment law (integration_example.cpp:457 comment) */
	if ((g_src_mem->size & 3u) != 0u)
		return IJIM_RDP_BE_E_ARGS;               /* [feedI] word-mirror sizing   */

	/* [perf570-P0] Latch the stage-attribution sentinel per arm (_DBG class:
	 * getenv IJIM_PLAY570_STAGE unset/empty/'0' => every timer site below is a
	 * single false branch, zero clock syscalls, zero emissions). */
	{ const char *sv = getenv("IJIM_PLAY570_STAGE");
	  g_p570_on = (sv && sv[0] != '\0' && sv[0] != '0'); }

	/* [sdp673A] The former [wra596 WR-F1] LEG-SCOPED sentinel latch was REMOVED here
	 * when the weave-matched scanout presentation posture became the SHIPPED
	 * DEFAULT (owner directive 2026-12-01; history + receipts at the declaration
	 * site above and the application site near opts.blend_previous_frame below).
	 * No env read survives; posture truth rides every frame's VI_FILTERS witness
	 * line (blend_previous_frame=true now appears unconditionally). */

	/* [stp664] The forced PARALLEL_RDP_SINGLE_THREADED_COMMAND=1 setenv was RETIRED
	 * here on 2026-12-01: without it the library drives its own CommandRing +
	 * WorkerThread path, exactly how Ares runs this vendored renderer (its
	 * n64/vulkan/vulkan.cpp sets neither var). Measured basis (GDP661 joint
	 * arms; GKA663 single-knob attribution): ring driving ALONE returns the
	 * dead title artwork at full strength (absent glyph windows 0->102/118/
	 * 102 lit px @thr80; band y415..435 lum 1,619->276,776, cols@80 0->214;
	 * LOW-thi painted 0->2,111 of 23,902) and improves appearance vs Ares
	 * fields (paired MAE median 16.90->13.75, brightness share x0.353->
	 * x0.516), while guest STDOUT stayed byte-equal to control through
	 * 299.9M ticks and all six frozen era #17 rp2 literals reproduced
	 * verbatim. Zero-Knob Direct: no sentinel guards that release either.
	 *
	 * [sdp673B] The SECOND inherited benchmark-authority override, the forced
	 * PARALLEL_RDP_FORCE_SYNC_SHADER="1" setenv ("recommended by upstream
	 * rdp_bench main_inner()", rl21/of106 lineage -- the same appeal-to-authority
	 * justification STP664 adjudicated for its twin), is RETIRED HERE TOO on
	 * 2026-12-01: Ares sets NEITHER variable, so after this line's deletion our
	 * arm_common() publishes NO determinism env vars and matches the reference
	 * core's construction posture completely. Decided on MAGNITUDE, not authority
	 * (owner ruling: match-Ares ⇒ yes unless fabricated data/logic). Receipts
	 * (docs/glueDriveParityGDP661_impl, docs/glueKnobAttributionGKA663 GKA-A/B,
	 * docs/singleThreadPinRetireSTP664 STP-D, plus THIS lane's zero-boot raw-byte
	 * differ over archived same-box captures, receipts filed by lane
	 * shippedDefaultsPromotionSDP673): releasing ONLY the fsync pin under identical
	 * driving moves exactly 25 of 212 saved frames, ALL inside the fade band
	 * f167..f196 where SAME-posture twins already drift run-to-run up to 3,347
	 * differing bytes/frame -- observed single-knob deltas are <=549 B/frame with
	 * max abs channel delta 88, i.e. strictly INSIDE tonight's declared LSB-dither
	 * envelope; title-tail band f197..f211 and every other field stay BIT-IDENTICAL
	 * under the pure axis. Appearance does not regress: fixed-pairing MAE median
	 * 13.7497 (fsync-released aggregate) vs 13.7484 shipped, window-join mean
	 * 12.350 equal, five-verdict tallies invariant {EXACT 0, CONTENT-EQUAL 3}.
	 * Guest stdout byte-equal through 299.9M ticks on every fsync-released leg
	 * ever booted (XNORM 6379e72f...497676 incl. GDP_P_FSYNC/P_ALL, CCC_B2_FSYNC);
	 * era #17 inert because the renderer never initializes inside the frozen rp2
	 * window (zero banner lines, zero cache writes -- TSP/GKA/STP triple receipt),
	 * re-measured verbatim on THIS posture by sdp673_rp2_gate boot. Do NOT re-add
	 * without re-adjudicating those magnitude receipts against the declared twin
	 * drift envelope. */

	/* INTERIM RENDERER PIN (rdp_intf.h doctrine, parallelRdpFeasibilityP2 §6/§8),
	 * [cs37][R3] wording corrected to match measurement: this box runs under WSL
	 * where the physical-GPU ICD is Dozen (Microsoft Direct3D12 translation,
	 * API 1.2). Bare dozen FAILS paraLLEl-RDP ("[ERROR]: 8-bit storage for SSBOs
	 * is not supported! ..."), but the GPU path DOES arm when the caller pins
	 * BOTH DRIRC_CONFIGDIR=$HOME/.config/gc25-drirc (dzn driver overlay) AND
	 * VK_DRIVER_FILES=<dzn_icd.json> - lane legs recorded ARM rc=0 on
	 * 'Microsoft Direct3D12 (NVIDIA GeForce RTX 5090)'. Absent any caller pin we
	 * fall back to the sanctioned lavapipe SOFTWARE ICD below: default =
	 * lavapipe unless the caller pins; GPU verified under pin. */
	if (!getenv("VK_DRIVER_FILES"))
	{
		static const char lvp[] = "/usr/share/vulkan/icd.d/lvp_icd.json";
		if (access(lvp, R_OK) == 0)
			setenv("VK_DRIVER_FILES", lvp, 1);
	}
#ifndef _WIN32
	/* [perfRealtime] On high-core-count CPUs (e.g. 32 vCPUs), llvmpipe's
	 * default nproc threads create heavy barrier/wakeup contention on tiny
	 * 640x480 N64 frames. Pinning LP_NUM_THREADS=8 (unless caller set it)
	 * boosts steady-state llvmpipe throughput from ~48 f/s to >61 f/s. */
	if (!getenv("LP_NUM_THREADS"))
		setenv("LP_NUM_THREADS", "8", 0);
#endif

	g_gipa = Vulkan::Context::init_loader(nullptr) ? Vulkan::Context::get_instance_proc_addr() : nullptr;
	if (!g_gipa)
		return IJIM_RDP_BE_E_DEVICE;

	/* [perfRealtime] Mount persistent Vulkan pipeline cache directory so
	 * Granite saves & reloads cache://pipeline_cache.bin across runs,
	 * eliminating multi-second shader compilation stalls after first boot. */
	if (!getenv("GRANITE_DEFAULT_CACHE_DIRECTORY"))
	{
#ifdef _WIN32
		const char *base = getenv("LOCALAPPDATA");
		if (base && base[0])
		{
			std::string cdir = std::string(base) + "\\ijim_v2_vk_cache";
			_mkdir(cdir.c_str());
			_putenv_s("GRANITE_DEFAULT_CACHE_DIRECTORY", cdir.c_str());
		}
#else
		const char *home = getenv("HOME");
		if (home && home[0])
		{
			std::string croot = std::string(home) + "/.cache";
			mkdir(croot.c_str(), 0755);
			std::string cbase = croot + "/ijim_v2_vk_cache";
			mkdir(cbase.c_str(), 0755);
			const char *vkdf = getenv("VK_DRIVER_FILES");
			const char *sub = (vkdf && strstr(vkdf, "dzn")) ? "/dzn" : "/default";
			std::string cdir = cbase + sub;
			mkdir(cdir.c_str(), 0755);
			setenv("GRANITE_DEFAULT_CACHE_DIRECTORY", cdir.c_str(), 0);
		}
#endif
	}
	/* [pwlc727] THREAD_GROUP bit ADDED to the manager-feature mask. It is a hard
	 * precondition of the async shader/pipeline compile workers: with Fossilize
	 * compiled in (see rdp_backend/CMakeLists.txt law block), Granite's
	 * Device::init_pipeline_state() REFUSES to start without it --
	 *   "Thread group system handle must be provided to use Fossilize."
	 * (Granite/vulkan/device_fossilize.cpp:687-690) -> no precreation, stalls
	 * stay inline. Worker count is CAPPED AT 8 rather than upstream's
	 * hardware_concurrency()-1 (=31 on this 32-vCPU WSL box, +16 background):
	 * same bounded-co-tenancy posture this file already takes for llvmpipe
	 * (LP_NUM_THREADS=8 above), because play legs share this host with other
	 * lanes' boots. Upstream override GRANITE_NUM_WORKER_THREADS still wins
	 * (global_managers.cpp:222) -- zero new knobs authored here. */
	Granite::Global::init(Granite::Global::MANAGER_FEATURE_FILESYSTEM_BIT |
	                      Granite::Global::MANAGER_FEATURE_THREAD_GROUP_BIT,
	                      8u /* max worker threads, see comment above */);
	Context::SystemHandles handles = {};
	handles.filesystem = GRANITE_FILESYSTEM();
	handles.thread_group = GRANITE_THREAD_GROUP();

#ifdef _WIN32
	/* [winRecompFix] EXE-RELATIVE RDP SHADER BACKEND (Windows only).
	 * Upstream Renderer::init_renderer() registers the "rdp" filesystem
	 * protocol from the compile-time PARALLEL_RDP_SHADER_DIR only when no
	 * "rdp" backend exists yet. On WIN32 patch 0009 bakes that define as
	 * deploy-relative "shaders" (CWD-relative), which resolves under
	 * play_indy.bat's `cd /d "%~dp0"` and under a plain Explorer
	 * double-click, but NOT under a shortcut/other launcher whose CWD is
	 * not the exe dir. Pre-register <exe-dir>/shaders here — after
	 * Global::init (filesystem exists) and before the first
	 * RDP::CommandProcessor (whose ctor runs init_renderer) — so the
	 * upstream guard keeps this backend for every launch style. When the
	 * exe-relative directory is absent we register nothing and upstream's
	 * CWD-relative fallback applies unchanged. Linux builds compile none
	 * of this block (the absolute source-tree path is valid there). */
	if (!GRANITE_FILESYSTEM()->get_backend("rdp"))
	{
		std::string exe_dir =
		        Granite::Path::basedir(Granite::Path::get_executable_path());
		std::string shader_dir = Granite::Path::join(exe_dir, "shaders");
		DWORD attr = GetFileAttributesA(shader_dir.c_str());
		if (!exe_dir.empty() && attr != INVALID_FILE_ATTRIBUTES &&
		    (attr & FILE_ATTRIBUTE_DIRECTORY))
		{
			GRANITE_FILESYSTEM()->register_protocol(
			        "rdp", std::make_unique<Granite::OSFilesystem>(shader_dir));
			fprintf(stderr, "[winRecompFix] rdp shader backend = exe-relative '%s'\n",
			        shader_dir.c_str());
		}
		else
			fprintf(stderr, "[winRecompFix] no exe-relative shaders dir at '%s' "
			        "(upstream CWD-relative fallback applies)\n",
			        shader_dir.c_str());
	}
#endif

	st.platform = std::move(plat);
#ifdef _WIN32
	/* [wra596 hunk A/B] NO-WSI arming for the Windows PNG sink.
	 *
	 * WHY: the historical Windows arm died at instance creation —
	 *   [rl21] ARM sink=png rc=-2 device=''   +   "[ERROR]: Failed to create
	 *   Vulkan instance."
	 * because HeadlessPlatform asked for VK_EXT_headless_surface and the NVIDIA
	 * Windows driver stack does not implement it (vkCreateInstance ->
	 * VK_ERROR_EXTENSION_NOT_PRESENT = -7; the vkCreateHeadlessSurfaceEXT entry
	 * point itself resolves NULL). Granite hard-fails every REQUESTED missing
	 * instance extension (Granite/vulkan/context.cpp:590-592) while every
	 * extension IT adds is conditional — so asking for nothing adds nothing.
	 *
	 * WHAT REPLACES IT: Vulkan::Context::init_instance_and_device() passes
	 * VK_NULL_HANDLE for BOTH gpu and surface (context.cpp:186-195), and the
	 * present-queue law that WSI::init_surface_swapchain enforces
	 * (Granite/vulkan/wsi.cpp:283, :300-312) is applied only when a surface
	 * exists (context.cpp:996-1001 find_vacant_queue). So there is no surface,
	 * no swapchain, and no present-queue requirement anywhere on this path —
	 * which is exactly right, because the PNG sink never presents: pixels come
	 * from CPU-side RDP::CommandProcessor::scanout_sync() straight into
	 * stbi_write_png. parallel-rdp contains ZERO references to surfaces,
	 * swapchains or WSI; it consumes a Vulkan::Device& and nothing else.
	 *
	 * DRIVER-SIDE PROOF BEFORE THIS WAS WRITTEN (docs/winWsiProbeWWSP587 §3,
	 * leg wsc_win_offscreen, RTX 5090): instance with 0 extensions + device
	 * with 0 extensions + render-pass clear + host-visible readback =
	 * bad_pixels=0/4096 and a PNG byte-identical to the lavapipe control.
	 *
	 * Device::set_context() is the same wiring WSI::init_device() performs
	 * (wsi.cpp:163-179): it pulls instance/gpu/device/table/queue_info/
	 * mem_props/gpu_props/features out of the Context, then builds stock
	 * samplers, pipeline cache, timeline semaphores and frame contexts.
	 *
	 * seen_gpu/seen_inst are filled from the Context (not from a
	 * create_surface() callback that never runs here) so fill_device_name()
	 * below keeps its existing capture fields and prints unchanged. */
	if (st.platform->get_instance_extensions().empty())
	{
		st.ctx = Util::make_handle<Vulkan::Context>();
		st.ctx->set_application_info(st.platform->get_application_info());
		st.ctx->set_num_thread_indices(1);           /* same posture as init_simple(1,...) */
		st.ctx->set_system_handles(handles);
		if (!st.ctx->init_instance_and_device(nullptr, 0u, nullptr, 0u, 0u))
		{
			reset_state();
			st.note = "WIN_NOSURFACE_INSTANCE_INIT_REFUSED(zero_ext_ask)";
			return IJIM_RDP_BE_E_DEVICE;
		}
		st.dev = Util::make_handle<Vulkan::Device>();
		st.dev->set_context(*st.ctx);
		st.platform->seen_gpu  = st.ctx->get_gpu();
		st.platform->seen_inst = st.ctx->get_instance();
	}
	else
	{
		st.wsi.reset(new Vulkan::WSI);
		st.wsi->set_platform(st.platform.get());
		st.wsi->set_backbuffer_srgb(false);
		const char *nv = getenv("IJIM_PLAY570_NOVSYNC");
		if (nv && nv[0] != '\0' && nv[0] != '0')
			st.wsi->set_present_mode(Vulkan::PresentMode::UnlockedMaybeTear);
		if (!st.wsi->init_simple(1, handles))
		{
			reset_state();
			return IJIM_RDP_BE_E_DEVICE;
		}
	}
#else
	st.wsi.reset(new Vulkan::WSI);
	st.wsi->set_platform(st.platform.get());
	st.wsi->set_backbuffer_srgb(false);          /* scanout output is UNORM      */
	{
		const char *nv = getenv("IJIM_PLAY570_NOVSYNC");
		if (nv && nv[0] != '\0' && nv[0] != '0')
			st.wsi->set_present_mode(Vulkan::PresentMode::UnlockedMaybeTear);
	}
	if (!st.wsi->init_simple(1, handles))
	{
		reset_state();
		return IJIM_RDP_BE_E_DEVICE;
	}
#endif
	if (fill_device_name() != IJIM_RDP_BE_OK)
	{
		reset_state();
		return IJIM_RDP_BE_E_DEVICE;
	}

#ifdef _WIN32
	auto &dev = st.wsi ? st.wsi->get_device() : *st.dev; /* [wra596+perfRealtime] */
#else
	auto &dev = st.wsi->get_device();
#endif
	/* [cs37][R9 DISCLOSURE - no guard added, deliberate] Upstream rdp_device.cpp
	 * (@1cecd04 ~lines 426/457) masks DMA/framebuffer addresses & 0xFFFFFF, i.e.
	 * it can index up to 16 MiB while we hand it an 8 MiB guest-visible store
	 * (IJIM_RDRAM_SIZE), and neither side bounds-checks the difference before
	 * touching phys. We do NOT patch the pinned tree (lane law) and cannot
	 * enlarge g_src_mem (the CALLER owns that buffer; faking a bigger size would
	 * lie about guest memory). A cheap adapter-side gate was evaluated and
	 * rejected as misleading: refusing to arm every existing 8 MiB scratch user
	 * would break tests without removing the upstream mask itself. This seam is
	 * therefore recorded, not papered over: any future organic stream that could
	 * drive >=16 MiB addresses must first get an owner-approved fix either in
	 * the pin bump or in the substrate's own address validation layer. */
	/* Hidden RDRAM size matches upstream CommandBuilder's own default. */
	/* [feedI BEGIN] Allocate + zero the renderer-view mirror and bind IT, not
	 * the guest byte image (law block above). 64 KiB alignment satisfies the
	 * same external-host-memory import law asserted for g_src_mem->phys. */
	/* [perfRealtime] UNIFIED ZERO-COPY RDRAM BINDING:
	 * g_src_mem->phys is 64 KiB-aligned AND stored in host-native 32-bit word
	 * order (XOR-3/XOR-2), matching paraLLEl-RDP and Ares vulkan.cpp:54 directly.
	 * No separate rd_view/rd_snap allocation, no 8 MiB bswap copies, and no
	 * ijim_mem_write_observer hook on every guest CPU store. */
	st.rd_words = g_src_mem->size / 4u;
	st.rd_view = reinterpret_cast<uint32_t *>(g_src_mem->phys);
	st.rd_view_owned = false;
	st.rd_snap = nullptr;
	st.rd_gpu_pending = false;
	const bool ext_host_ok = dev.get_device_features().supports_external_memory_host;
#ifndef _WIN32
	/* [wslFastRealtime] On WSL2 Mesa Dozen (Direct3D12), vkGetImageMemoryRequirements2
	 * reports prefersDedicatedAllocation=VK_TRUE, causing Granite's DeviceAllocator
	 * to issue dedicated vkAllocateMemory/vkFreeMemory (D3DKMTCreateAllocation2 +
	 * MapGpuVirtualAddress + MakeResident + FreeGpuVirtualAddress + DestroyAllocation2
	 * over the WSL2 VMBus) for EVERY transient vi.scanout() image on EVERY field
	 * (~9s of ioctls over 1,200 fields). When requiresDedicatedAllocation is FALSE,
	 * clearing prefersDedicatedAllocation lets Granite suballocate transient images
	 * from its persistent slab allocator with zero per-field D3DKMT alloc/free storms. */
	if (st.device_name.find("Direct3D12") != std::string::npos)
	{
		static PFN_vkGetImageMemoryRequirements2 s_dzn_orig_req2 = nullptr;
		auto wrapped = +[](VkDevice d, const VkImageMemoryRequirementsInfo2 *info,
		                   VkMemoryRequirements2 *reqs)
		{
			s_dzn_orig_req2(d, info, reqs);
			for (VkBaseOutStructure *p = reinterpret_cast<VkBaseOutStructure *>(reqs->pNext);
			     p; p = p->pNext)
			{
				if (p->sType == VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS)
				{
					auto *dr = reinterpret_cast<VkMemoryDedicatedRequirements *>(p);
					static bool logged = false;
					if (!logged)
					{
						logged = true;
						fprintf(stderr, "[wslFastRealtime] dzn GetImageMemoryRequirements2: "
						        "prefersDedicated=%u requiresDedicated=%u -> suballoc=%u\n",
						        (unsigned)dr->prefersDedicatedAllocation,
						        (unsigned)dr->requiresDedicatedAllocation,
						        (!dr->requiresDedicatedAllocation) ? 1u : 0u);
					}
					if (!dr->requiresDedicatedAllocation)
						dr->prefersDedicatedAllocation = VK_FALSE;
				}
			}
		};
		VolkDeviceTable &tbl = const_cast<VolkDeviceTable &>(dev.get_device_table());
		if (tbl.vkGetImageMemoryRequirements2 &&
		    tbl.vkGetImageMemoryRequirements2 != wrapped)
		{
			s_dzn_orig_req2 = tbl.vkGetImageMemoryRequirements2;
			tbl.vkGetImageMemoryRequirements2 = wrapped;
		}
	}
	/* [perfRealtime] Mesa Dozen (WSL2 Direct3D12) miscompiles paraLLEl-RDP's
	 * specialized compute shaders into DXIL (measured mae=47.47 tile scatter
	 * plus 3.4s pipeline compile stalls). Auto-enable ubershader on dzn unless
	 * caller explicitly set PARALLEL_RDP_UBERSHADER (verified mae=0.000000
	 * bit-identical to llvmpipe!). */
	if (st.device_name.find("Direct3D12") != std::string::npos &&
	    !getenv("PARALLEL_RDP_UBERSHADER"))
	{
		setenv("PARALLEL_RDP_UBERSHADER", "1", 0);
		fprintf(stderr, "[feedI] VIEW-LAW dzn_ubershader=1 (Mesa Direct3D12 detected -> "
		        "PARALLEL_RDP_UBERSHADER=1 for bit-exact DXIL compute)\n");
	}
#endif
	fprintf(stderr, "[feedI] VIEW-LAW unified_zero_copy=1 ext_host=%d renderer_view=%p guest_store=%p "
	        "words=%llu law=direct_host_word_order(XOR-3/XOR-2); zero mirror copy\n",
	        ext_host_ok ? 1 : 0, (void *)st.rd_view, (void *)g_src_mem->phys,
	        (unsigned long long)st.rd_words);
	/* [pwlc727 BEGIN] PIPELINE-WARM COMPILE AT ARM TIME (candidate F1+F2, ONE
	 * mechanism). WHY HERE AND NOW: this point is AFTER device + ubershader
	 * decision and BEFORE the first RDP::CommandProcessor exists, therefore
	 * before any VI raise can reach rdp_scanout(). Upstream's async compile
	 * machine (Device::begin_shader_caches -> init_pipeline_state, Granite/
	 * vulkan/device_fossilize.cpp:679+) does two jobs on worker threads:
	 *   (a) RECORD: every pipeline create-info Granite hashes (register_
	 *       compute_pipeline/register_graphics_pipeline from command_buffer.cpp
	 *       :1135/:1535) is appended to cache://fossilize/db.foz, keyed by
	 *       GRANITE'S OWN deterministic hash of program+layout+spec-constants --
	 *       NOT by driver or API version, so keys are stable across launches;
	 *   (b) REPLAY/PRECREATE: on the next launch db.foz entries are re-created
	 *       through vkCreate*Pipelines(..., device.pipeline_cache, ...) and
	 *       published via Program::add_pipeline(hash) into exactly the slot that
	 *       CommandBuffer::flush_compute_pipeline()'s get_pipeline(
	 *       pipeline_state.hash) reads later (device_fossilize.cpp:368).
	 * wait_shader_caches() then BLOCKS until stage Pipelines==100, which is the
	 * mission's deciding requirement: the multi-hundred-ms DXIL compiles move
	 * OUT of field spans INTO arm time. First-ever session has no db yet, so it
	 * still pays once while recording; steady-state play sessions never do.
	 * Pixel posture is untouched: identical create-infos, identical pipelines,
	 * only WHO/WHEN calls vkCreate* changes. stderr-only banner; zero stdout. */
	{
		const char *cdir = getenv("GRANITE_DEFAULT_CACHE_DIRECTORY");
		auto t_k0 = std::chrono::steady_clock::now();
		dev.begin_shader_caches();
		auto t_k1 = std::chrono::steady_clock::now();
		dev.wait_shader_caches();
		auto t_k2 = std::chrono::steady_clock::now();
		fprintf(stderr, "[pwlc727] SHADER-CACHE stage=arm_begin_wait kicked_us=%llu waited_us=%llu "
		        "cache_dir=%s law=fossilize_precreation_blocks_before_first_vi_raise "
		        "(no db yet => records this session; replay counts print upstream as "
		        "'Fossilize replay completed!')\n",
		        (unsigned long long)std::chrono::duration_cast<std::chrono::microseconds>(t_k1 - t_k0).count(),
		        (unsigned long long)std::chrono::duration_cast<std::chrono::microseconds>(t_k2 - t_k1).count(),
		        (cdir && cdir[0]) ? cdir : "<unset>");
	}
	/* [pwlc727 END] */
	/* [yra760ABLATE] (_DBG class, sentinel IJIM_DBG_YRA760_RDPABLATE = any |
	 * "ro", lane yieldResumeAlignYRA760) DECISIVE-ABLATION POSTURE for the sole
	 * known writer into guest RDRAM that bypasses BOTH host store seams
	 * (own-header law :1956; unified zero-copy binds g_src_mem->phys directly).
	 * Armed, paraLLEl-RDP is bound to a PRIVATE SHADOW of phys instead: pixel/
	 * TMEM-side writes land in the shadow and can NEVER reach guest RAM, so if
	 * the __osRunningThread poison signature vanishes under ablation the channel
	 * is convicted by subtraction; if it persists the last posture-invariant
	 * suspect dies too. MODES: full = frozen boot snapshot (GPU READS stale =>
	 * progressive visual garbage, owner-visible by design); ro = READ-
	 * PASSTHROUGH, shadow re-uploaded from LIVE phys at every rd_view_in()
	 * bracket so reads stay fresh and ONLY the write channel is severed (the
	 * sharper confound-closer per orchestrator adjudication of capture ABL).
	 * Both modes NOT pin-comparable; diagnostic legs only. Vendored code
	 * untouched — purely OUR constructor-call site + OUR glue hook. */
	uint8_t *yra_bind_base = static_cast<uint8_t *>(g_src_mem->phys);
	const char *yra_abl_env  = getenv("IJIM_DBG_YRA760_RDPABLATE");
	const bool   yra_abl_set = (yra_abl_env && yra_abl_env[0]);
	/* OWNER PROMOTION 2026-12-02 item 1: guard stack ARMED-BY-DEFAULT. The
	 * single shared predicate rdplg_armed() decides tier1+tier2 together, so
	 * no world ever runs one tier without the other (previously both envs had
	 * to agree by construction). Kill-switch shape declared in AMENDMENT-16:
	 * dedicated NO_ opt-out chosen instead of reusing the legacy var because
	 * every archived capture script sets the OLD positive sentinel; inverting
	 * its meaning would silently turn those replayed legs OFF.             */
	/* [dgl775+ODKEF776 P3 FLIP 2026-12-02, owner-blessed] The above promotion's
	 * premise ("unguarded bare run replays the f857 poison death") died with
	 * the stale-kick-byte root cause (fetch-immediacy wired into BOTH play566
	 * loops; ring raised; scissor tap corrected). Predicate is now OPT-IN per
	 * rdplg_armed()'s own block; promotion text kept verbatim above for audit. */
	yra_gb_mode = rdplg_armed() != 0;
	if (yra_gb_mode || yra_abl_set)
	{
		/* Precedence GUARDBIND > RDPABLATE(ro|full): guarded-bind is a strict
		 * superset (selective writeback restores what ablation severs). Both
		 * armed at once prints a declared conflict note; ablate loses.     */
		yra_abl_ro   = !yra_gb_mode && yra_abl_set &&
		               strcmp(yra_abl_env, "ro") == 0;
		yra_abl_shadow.resize(static_cast<size_t>(g_src_mem->size));
		memcpy(yra_abl_shadow.data(), g_src_mem->phys,
		       static_cast<size_t>(g_src_mem->size));
		if (yra_gb_mode)
		{
			yra_gb_base = yra_abl_shadow;       /* same primed bytes          */
			memset(yra_gb_refused_pages, 0, sizeof yra_gb_refused_pages);
			rdplg_batch_nhist = 0u;
			if (yra_abl_env && yra_abl_env[0])
				fprintf(stderr, "[rdplg760] CONFLICT: RDPABLATE also set ->"
				                " GUARDBIND wins (declared precedence)\n");
		}
		yra_abl_bind = yra_abl_shadow.data();   /* 4KiB-aligned via vector    */
		yra_bind_base = yra_abl_bind;
		if (yra_gb_mode)
			fprintf(stderr, "[rdplg760] GUARDBIND armed-OPT-IN(explicit"
			                " IJIM_DBG_YRA760_GUARDBIND):"
			                " processor bound to shadow=%zuB of guest phys %p;"
			                " live uploads + selective writeback every bracket;"
			                " device words landing PA<0x%06X refused+named;"
			                " NOT pin-comparable; tier1 setter guard ACTIVE;"
			                " DLW applied-audit span=[0x%08X,0x%08X)"
			                " (+/-1 page around phantom cell pair);"
			                " volume caps 64/class + CTX first 8 drops;"
			                " totals always via SUMMARY at exit\n",
			        yra_abl_shadow.size(), g_src_mem->phys, RDPLG_LOW_OS_HI,
			        RDPLG_DLW_LO, RDPLG_DLW_HI);
		else
			fprintf(stderr, "[yra760abl] RDRAM binding ABLATED mode=%s:"
			                " processor bound to shadow=%zuB (%s) of guest"
			                " phys %p; renderer WRITES cannot reach guest"
			                " RAM%s\n",
			        yra_abl_ro ? "ro" : "full", yra_abl_shadow.size(),
			        yra_abl_ro ? "live re-uploads at every rd_view_in bracket"
			                   : "frozen boot snapshot, reads stale by design",
			        g_src_mem->phys,
			        yra_abl_ro ? "" : "; visuals stale-by-design");
	}
	else if (getenv("IJIM_DBG_YRA760_NO_GUARDBIND") != nullptr)
	{
		/* [dgl775+ODKEF776 P3 FLIP] Reachable ONLY via the kill-switch now --
		 * a BARE run is legitimately unarmed-direct-bind and prints NOTHING
		 * (negative-control contract: zero rdplg760 banners on bare runs);
		 * the explicit NO_ sentinel keeps its loud-banner contract from the
		 * promotion era so archived replay scripts stay self-describing.   */
		fprintf(stderr, "[rdplg760] POSTURE-KILLSWITCH: guard stack OFF ("
		                "IJIM_DBG_YRA760_NO_GUARDBIND present; since the"
		                " dgl775 flip the engine default is UNARMED direct-bind,"
		                " GUARDBIND is OPT-IN via IJIM_DBG_YRA760_GUARDBIND)"
		                " -- processor bound DIRECTLY to guest phys %p;"
		                " unvalidated device writes CAN reach the"
		                " scheduler-cell band; zero refusal/census ledgers"
		                " will flush at exit\n",
		        static_cast<void *>(g_src_mem->phys));
	}
	st.processor.reset(new RDP::CommandProcessor(
			dev, static_cast<void *>(yra_bind_base), 0, g_src_mem->size, 2u * 1024u * 1024u,
			RDP::CommandProcessorFlags{}));
	/* [feedI END] */
	if (!st.processor->device_is_supported())
	{
		reset_state();
		return IJIM_RDP_BE_E_UNSUPPORTED;
	}
	return IJIM_RDP_BE_OK;
}

} /* anonymous namespace */

/* -------------------------------------------------------------- public C API */
extern "C" {

void ijim_rdp_be_set_rdram_source(ijim_mem_t *m)
{
	g_src_mem = m;
}

/* [frameGateFG553 FG3] Pre-encode pixel-write gate (contract in
 * ijim_rdp_be.h). NULL = legacy unconditional writer (every non-fieldcap
 * arm_png consumer keeps today's exact behavior). Consulted ONLY on the
 * PNG-sink scanout path after a non-empty VideoInterface image; the gate
 * itself decides thresholds/masks/continuity and owns its census file. */
static ijim_rdp_be_write_gate_fn g_fg553_gate      = nullptr;
static void                     *g_fg553_gate_user = nullptr;

/* [instrumentDebtSweepIDS670 PROPOSED] Standalone RGBA->PNG file encode for the
 * below-floor retention class. Deliberately bypasses g_fg553_gate / sink state:
 * what it writes is NEVER part of any scored set. */
int ijim_rdp_be_encode_rgba_png_file(const uint8_t *rgba, unsigned w, unsigned h,
                                     const char *path)
{
	if (!rgba || !path || !w || !h) return IJIM_RDP_BE_E_SINK;
	errno = 0;
	if (!stbi_write_png(path, int(w), int(h), 4, rgba, int(w) * 4))
	{
		fprintf(stderr, "[ids670bf] ENCODE-FAIL path='%s' %ux%u errno=%d(%s)\n",
		        path, w, h, errno, strerror(errno));
		return IJIM_RDP_BE_E_SINK;
	}
	return IJIM_RDP_BE_OK;
}

void ijim_rdp_be_set_write_gate(ijim_rdp_be_write_gate_fn fn, void *user)
{
	g_fg553_gate      = fn;
	g_fg553_gate_user = user;
}

void ijim_rdp_be_set_fast_interactive(int on)
{
	st.fast_interactive = (on != 0);
}

int ijim_rdp_be_arm_png(const char *frames_dir)
{
	int rc = arm_common(std::make_shared<HeadlessPlatform>());
	if (rc != IJIM_RDP_BE_OK)
		return rc;
	snprintf(st.png_dir, sizeof st.png_dir, "%s", frames_dir ? frames_dir : ".");
	st.sink = SINK_PNG;
	return IJIM_RDP_BE_OK;
}

/* [oum829] Menu gate decision, called from arm_wsi BEFORE window creation
 * so the top bar band is provisioned exactly when ACTIVE (same law as
 * sbp806_arm_decide). Returns the top-band px to add to the window height
 * (0 when inert). Placed here (after the `st` singleton) because it reads
 * st.fast_interactive. */
static unsigned menu_arm_decide(void)
{
	const char *fc = getenv("IJIM_FIELDCAPI228_DIR");
	const char *pi = getenv("IJIM_PLAY566_INTERACTIVE");
	const int posture = (pi && pi[0] != '\0' && pi[0] != '0') ||
	                     st.fast_interactive ? 1 : 0;
	const int capture = (fc && fc[0] != '\0') ? 1 : 0;
	g_menu_active = (posture && !capture) ? 1 : 0;
	fprintf(stderr, "[oum829-menu] MENU decision=%s fast=%d capture=%d "
	        "class=presentation-chrome NOT_GAME_CONTENT\n",
	        g_menu_active ? "ON" : "INERT", posture, capture);
	fflush(stderr);
	return g_menu_active ? IJIM_MENU_BAR_H : 0u;
}

int ijim_rdp_be_arm_wsi(void)
{
#ifdef _WIN32
	auto plat = std::make_shared<Win32Platform>();
	if (!plat->open(640, 480u + sbp806_arm_decide() + menu_arm_decide())) /* [statusBarPresentSBP806]+[oum829]
		    gate decided BEFORE window creation: band height is provisioned ONLY
		    when ACTIVE, so provisioning and draw behaviour can never disagree   */
	{
		st.note = Win32Platform::g_note;
		return IJIM_RDP_BE_E_SINK;
	}
	int rc = arm_common(plat);
	if (rc == IJIM_RDP_BE_OK)
		st.sink = SINK_WSI;
	else if (Win32Platform::g_note.size() > st.note.size())
		st.note = Win32Platform::g_note;
	return rc;
#else
	auto plat = std::make_shared<XlibPlatform>();
	if (!plat->open(640, 480u + sbp806_arm_decide() + menu_arm_decide())) /* [statusBarPresentSBP806]+[oum829]
		    gate decided BEFORE window creation: band height is provisioned ONLY
		    when ACTIVE, so provisioning and draw behaviour can never disagree   */
	{
		st.note = XlibPlatform::g_note;        /* verbatim named refusal         */
		return IJIM_RDP_BE_E_SINK;             /* shared_ptr frees plat          */
	}
	int rc = arm_common(plat);
	if (rc == IJIM_RDP_BE_OK)
		st.sink = SINK_WSI;                      /* shared_ptr frees plat on failure */
	else if (XlibPlatform::g_note.size() > st.note.size())
		st.note = XlibPlatform::g_note;
	return rc;
#endif
}

int ijim_rdp_be_arm_wsi_ext(const ijim_rdp_be_ext_wsi_t *ext)
{
	if (!ext || !ext->get_instance_extensions || !ext->create_surface)
	{
		st.note = "EXT_WSI_ARGS_MISSING";
		return IJIM_RDP_BE_E_ARGS;
	}
	/* External SDL3 + Dear ImGui owns all chrome: keep legacy bitmap overlays
	 * inert while loading bindings/storage config for shared state access. */
	g_sbp806_active = 0;
	g_sbp806_strip_px = 0u;
	g_menu_active = 0;
	{
		std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
		menu_load_cfg_locked();
	}
	auto plat = std::make_shared<ExternalWsiPlatform>(*ext);
	int rc = arm_common(plat);
	if (rc == IJIM_RDP_BE_OK)
		st.sink = SINK_WSI;
	return rc;
}

void ijim_rdp_be_wsi_notify_resize(unsigned w, unsigned h)
{
	if (st.platform)
		st.platform->notify_external_resize(w, h);
}

const char *ijim_rdp_be_last_note(void)
{
	return st.note.empty() ? "" : st.note.c_str();
}

/* [sg116 concern#3] Opt-in artifact naming for PNG legs. argv-gated callers
 * only (organic feed seam labels its own files); charset is validated so a
 * caller cannot smuggle separators into the sink path. Returns E_ARGS on a
 * rejected prefix and changes NOTHING in that case. */
int ijim_rdp_be_set_frame_name_prefix(const char *prefix, const char *provenance)
{
	if (!prefix || !*prefix || strlen(prefix) >= sizeof st.name_prefix)
	{
		st.note = "SG116_NAME-PREFIX-REJECT(empty/too-long)";
		return IJIM_RDP_BE_E_ARGS;
	}
	for (const char *p = prefix; *p; p++)
		if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
		      (*p >= '0' && *p <= '9') || *p == '_' || *p == '-'))
		{
			st.note = "SG116_NAME-PREFIX-REJECT(charset=[A-Za-z0-9_-] only)";
			return IJIM_RDP_BE_E_ARGS;
		}
	snprintf(st.name_prefix, sizeof st.name_prefix, "%s", prefix);
	st.name_provenance = provenance && *provenance
	    ? std::string(provenance) : std::string("CALLER_UNLABELED");
	return IJIM_RDP_BE_OK;
}

int ijim_rdp_be_armed(void) { return st.sink != SINK_NONE ? 1 : 0; }

/* [nativeX11MenusHalogenNXM836] 1 = native X11 chrome tree LIVE,
 * 0 = never built (chrome inert / non-X11 platform),
 * -1 = BUILT AND DESTROYED (arm refused after open(), platform dtor ran).
 * The SDL2 fallback site prints this so a dead tree can never masquerade as
 * a live one in the log. */
int ijim_rdp_be_chrome_native_state(void)
{
	if (g_nxm834_native.load(std::memory_order_relaxed) != 0)
		return 1;
	return g_nxm836_built_once.load(std::memory_order_relaxed) != 0 ? -1 : 0;
}

/* [sg116 concern#2] Observation INPUTS for origin/written reconciliation. The
 * caller hands over (a) raw DL SETCIMG words it already witnessed verbatim and
 * (b) candidate written spans IT derived from guest-authored DL geometry.
 * Masking (&0xFFFFFF) happens here solely as upstream FB-address arithmetic
 * (arm_common [R9] citation); nothing stored influences any register, address,
 * or command -- read-only by construction. Caps keep emissions bounded. */
void ijim_rdp_be_note_written_regions(const uint32_t *dl_cimg_words,
                                      unsigned n_words,
                                      const ijim_rdp_be_region_t *regions,
                                      unsigned n_regions)
{
	st.sg_written_bases.clear();
	st.sg_regions.clear();
	for (unsigned i = 0; i < n_words && st.sg_written_bases.size() < 16u; i++)
		if (dl_cimg_words)
			st.sg_written_bases.push_back(dl_cimg_words[i] & 0x00FFFFFFu);
	for (unsigned i = 0; i < n_regions && st.sg_regions.size() < 16u; i++)
		if (regions)
			st.sg_regions.push_back({ regions[i].pa_masked & 0x00FFFFFFu,
			                          regions[i].len_bytes });
}

/* [sg116 concern#1] Last leg's content qualifier text ("" never; defaults say
 * NOT_APPLICABLE(<why>)). Emitted verbatim beside images_produced tallies. */
const char *ijim_rdp_be_content_token(void)
{
	return st.sg_content_token.c_str();
}

#if defined(IJIM_SP140_SCANOUTPROV)
/* [sp140-C] Install/clear the caller's EXACT measured-writer query. The backend
 * never walks guest memory itself here: it hands the composition root its own
 * sampled window ([win_lo,win_hi), computed from the VERBATIM installed VI words
 * exactly as the sg116 reconciliation does) and receives exact counts back.
 * Nothing stored in these three fields can reach a register, command or
 * allocation -- they are read by RECONCILE_MEASURED/CAPTURE_CLASS only. */
void ijim_rdp_be_set_measured_writer_probe(ijim_rdp_be_written_probe probe,
                                           void *ctx,
                                           const char *provenance)
{
	st.sp_probe = probe;
	st.sp_probe_ctx = ctx;
	st.sp_probe_prov = provenance ? provenance : "";
}

/* [sp140-D] Verbatim echo of the composition root's own provenance claim about
 * the NEXT scanout attempt (which candidate this is / whether it IS the
 * harness-time panel-current latch). The backend has no opinion on which buffer
 * "should" be sampled and picks NOTHING: it labels what it is told and prints
 * UNLABELLED when not told. */
void ijim_rdp_be_note_capture_candidacy(unsigned capture_ordinal,
                                        int panel_current,
                                        const char *provenance)
{
	st.sp_capture_ordinal = capture_ordinal;
	st.sp_panel_current = panel_current;
	st.sp_capture_prov = provenance ? provenance : "";
}

#if defined(IJIM_VI146_TIEDSCANOUT)
/* [vi146-A] Verbatim echo of the composition root's guest-LATCH-EVENT binding
 * for the NEXT attempt (see ijim_rdp_be.h law): which ordinal this capture is
 * and the SIMULATED-CLOCK tick of the latch boundary whose committed words drive
 * the geometry. This module never reads a clock on this path and authors no tick
 * value itself; a negative tick prints as named UNKNOWN, never a guess. */
void ijim_rdp_be_note_capture_latch(unsigned capture_ordinal,
                                    long long guest_tick,
                                    const char *tick_source)
{
	/* capture_ordinal intentionally unused here: candidacy already carries the
	 * per-attempt ordinal through sp_capture_ordinal (one label channel per
	 * attempt); keeping the parameter makes caller sites self-documenting. */
	(void) capture_ordinal;
	st.vi146_guest_tick = guest_tick;
	st.vi146_tick_source = tick_source ? tick_source : "";
}
#endif /* IJIM_VI146_TIEDSCANOUT */

/* [sp140-E] THE QUESTION THIS LANE EXISTS TO ANSWER, as one machine-checkable
 * line: across every classified capture in this process, were there windows we
 * SAMPLED THAT WERE DEMONSTRABLY WRITTEN, and did they read uniform/zero? */
const char *ijim_rdp_be_false_null_summary(void)
{
	static std::string out;
	const size_t n = g_sp_captures.size();
	unsigned written_windows = 0, unwritten_windows = 0, structured = 0;
	unsigned uniform_or_zero = 0, hist_incomplete = 0;
	size_t pc_captures = 0;
	char perwin[320]; size_t ppos = 0;
	perwin[0] = '\0';
	for (size_t i = 0; i < n; i++)
	{
		const SpCaptureRec &r = g_sp_captures[i];
		if (r.panel_current == 1) pc_captures++;
		if (r.meas_bytes_in_window > 0ull)
		{
			written_windows++;
			if (!r.have_hist) hist_incomplete++;
			else if (r.distinct > 1ull) structured++;
			else uniform_or_zero++;
		}
		else if (g_sp_meas_basis_seen) unwritten_windows++;
		if (ppos + 96u < sizeof perwin)
			ppos += (size_t)snprintf(perwin + ppos, sizeof perwin - ppos,
			                         "%s[0x%06X:w%lluB/nz_hw=%llu/dist=%llu/pc%d]",
			                         ppos ? "," : "", r.origin,
			                         r.meas_bytes_in_window, r.hw_nonzero,
			                         r.distinct, r.panel_current);
	}
	const char *verdict;
	if (n == 0u || !g_sp_meas_basis_seen)
		verdict = "NO_MEASURED_WRITTEN_BASIS(cannot_distinguish_absence_from_mis_sampling)";
	else if (structured > 0u)
		verdict = "CONTENT_CANDIDATE_PRESENT(structured_written_windows>0 ->"
		          " run pixel_admission.py on that artifact) distinguishes=yes";
	else if (written_windows > 0u && hist_incomplete == 0u)
		verdict = "NOTHING_RENDERED_IN_WRITTEN_WINDOWS(every_measured_written_"
		          "window_reads_uniform_or_zero) distinguishes=yes";
	else if (written_windows > 0u)
		verdict = "PARTIAL(written_windows_exist_but_histogram_incomplete)"
		          " distinguishes=partial";
	else
		verdict = "ALL_SAMPLED_WINDOWS_UNWRITTEN(mis_sampling_possible;"
		          " absence_NOT_established) distinguishes=no";
	char buf[704];
	snprintf(buf, sizeof buf,
	         "captures_classified=%zu measured_basis=%s written_windows=%u"
	         " unwritten_windows=%u structured_windows=%u uniform_or_zero_windows=%u"
	         " hist_incomplete_windows=%u ever_intersected_this_process=%u"
	         " panel_current_captures=%zu verdict=%s per_window='%s%s'",
	         n, g_sp_meas_basis_seen ? "YES(exhaustive caller diff spans fed)" : "NO",
	         written_windows, unwritten_windows, structured, uniform_or_zero,
	         hist_incomplete, g_sg_reconcile_hits, pc_captures,
	         verdict, perwin,
	         (n > 0u && ppos == 0u) ? "(UNSIGNED)" : "");
	out = buf;
	return out.c_str();
}
#endif /* IJIM_SP140_SCANOUTPROV */

#if defined(IJIM_RHS148_RETENTION)
/* [rh148] ringHoldS148 selection-store basis (see ijim_rdp_be.h law): the
 * composition root installs ONE verbatim sentence naming whether the SELECTION
 * of sampled windows rode a saturated witness store. Stored pointer contract:
 * caller-owned STATIC storage valid until process exit (main.c
 * g_rh148_selbasis); we only ever print it during the same seam. Printed next
 * to every CAPTURE_CLASS row so no coverage/blindness row can be read without
 * its retention disclosure. */
static const char *g_rh148_selection_basis = nullptr;
void ijim_rdp_be_set_selection_basis(const char *verbatim)
{
	g_rh148_selection_basis = verbatim ? verbatim : "";
}
#endif /* IJIM_RHS148_RETENTION */

const char *ijim_rdp_be_sink_name(void)
{
	switch (st.sink)
	{
	case SINK_PNG: return "png";
	case SINK_WSI: return "wsi";
	default:       return "";
	}
}

const char *ijim_rdp_be_device_name(void)
{
	return st.device_name.empty() ? "" : st.device_name.c_str();
}

static long dpc_range_impl(uint32_t start_vaddr, uint32_t end_vaddr,
                           uint32_t *out_current,
                           const ijim_rdp_be_span_overlay_t *ov_in)
{
	P570Scope s_p570(p570_dpc);   /* [perf570] observation-only total window */
	/* [stopLoudVH389] Fresh per-walk verdict FIRST, before any guard-return:
	 * a refused call must never leave the PREVIOUS kick's halt attributed to
	 * itself, and a COMPLETE walk must never inherit the prior partial one. */
	g_walk_stop = WalkStopInfo{};
	/* [bracketResumeBRK565] Resume-disclosure fields fresh at the SAME entry
	 * point (a refused walk must never report the previous walk's resume). */
	st.last_walk_base = 0;
	st.last_walk_resumed = false;
	if (st.sink == SINK_NONE || !st.processor)
		return IJIM_RDP_BE_E_DISARMED;
	if (!(st.fast_interactive && st.in_dpc_batch))
		render_wait_idle();
	if (!g_src_mem || end_vaddr <= start_vaddr)
		return IJIM_RDP_BE_E_ARGS;

	uint32_t cur = ijim_ptr_normalize(start_vaddr);
	uint32_t end = ijim_ptr_normalize(end_vaddr);
	g_pw_walk_lo = cur; g_pw_walk_hi = end;  /* [pwW568] framed-window capture    */
	dlwa_trace_reset(cur, end);             /* [dlwa576] fresh framing trace     */
	if ((cur | end) & 3u)
		return IJIM_RDP_BE_E_RANGE;              /* DPC spans are u32-aligned   */

	/* [bfc742] Normalize the producer-captured overlay base ONCE alongside
	 * cur/end so every covered read indexes it alias-invariantly. */
	ijim_rdp_be_span_overlay_t ovm;
	const ijim_rdp_be_span_overlay_t *ov = nullptr;
	if (ov_in && ov_in->words && ov_in->nwords != 0u)
	{
		ovm = *ov_in;
		ovm.base_vaddr = ijim_ptr_normalize(ovm.base_vaddr);
		ov = &ovm;
	}

	/* [bracketResumeBRK565] Disclosure field: the ACTUAL base this walk
	 * starts from. Entry-fresh already set at the g_walk_stop reset point.
	 * [wmca602 S1] It is NEVER rewritten by resume anymore: monotonic law —
	 * a continuation completes its pending command from the sticky queue,
	 * it does not move the tiling cursor behind the request start. */
	st.last_walk_base = cur;

	/* [bracketResumeBRK565 → wmca602 S1/S2] MONOTONIC STICKY-TAIL RESUME
	 * (see BackendState::pending_tail law + its wmca602 amendment): this
	 * walk is a FORWARD EXTENSION of the window whose walk halted on
	 * TAIL-TRUNCATION inside a framed command. Historical BRK565 behavior
	 * REWOUND the tiling base to the pending command's base — receipted as
	 * `walk base=0x40751C58 vs orig_win=[CD0..D80)` (-0x78) on dlfaFrameRuns
	 * fatal boots — and re-tiled through live pixel data, re-phasing every
	 * downstream boundary until one landed an OOR SetColorImage head on
	 * PA 0x751D10 (f856 wall). The reference never rewinds (ares' Vulkan
	 * bridge keeps the partial tail IN A QUEUE; see the pending_tail
	 * citation). New law: detect the extension EXACTLY like before, but
	 * complete the PENDING COMMAND from its stored head words topped up by
	 * freshly visible memory below, then continue tiling AFTER it — the
	 * walker cursor NEVER sits below the request start cur. Guard conditions
	 * unchanged (both required):
	 *   end > window_end          -- genuinely forward, else nothing grew
	 *   cmd_base < cur <= window_end -- start lands STRICTLY inside the
	 *                                pending bracket (a whole-list re-kick
	 *                                starts at or before cmd_base and must
	 *                                re-walk unredirected, exactly like the
	 *                                retail 159-pair poll on [0x74f000,
	 *                                0x74f0f8); a brand-new list starts
	 *                                outside and keeps its honest halt)
	 * The refused command was NEVER partially enqueued (the walker enqueues
	 * whole framed commands), so completing from the queue cannot duplicate. */
	bool sticky_fired = false;
	if (st.pending_tail.valid && end > st.pending_tail.window_end &&
	    cur > st.pending_tail.cmd_base && cur <= st.pending_tail.window_end)
	{
		if (!st.fast_interactive || g_brk565_resume_total < 16ull)
			fprintf(stderr, "[brk565] BRACKET-RESUME walk request [0x%x,0x%x) starts"
			        " inside pending bracket base=0x%x (halted window end=0x%x):"
			        " monotonic sticky-tail completion, no rewind\n",
			        cur, end, st.pending_tail.cmd_base, st.pending_tail.window_end);
		else if (g_brk565_resume_total == 16ull)
			fprintf(stderr, "[brk565] interactive stderr chatter suppressed beyond 16 (totals preserved)\n");
		st.last_walk_resumed = true; /* disclosure still fires; last_walk_base
		                              * STAYS at the request start (S1 law). */
		g_brk565_resume_total++;
		sticky_fired = true;
	}

	/* [feedI] Mirror guest->view before this window can be submitted (law block). */
	rd_view_in();

	long commands = 0;
	std::vector<uint32_t> &trunc_words = st.trunc_scratch; /* [wslFastRealtime] reused */
	trunc_words.clear();
	unsigned trunc_op6 = 0, trunc_nw = 0;
	bool     trunc_armed = false;      /* coverage of [base,end) succeeded    */
	bool     sticky_rearmed = false;   /* queue extended again (still partial)*/
	bool     walk_finished = false;    /* sticky path resolved the whole kick */
	if (sticky_fired)
	{
		auto &pt = st.pending_tail;
		std::vector<uint32_t> q = pt.words;       /* values captured at halt  */
		const uint32_t sbase  = pt.cmd_base;
		const unsigned sop6   = pt.op6;
		const unsigned snwords = pt.nwords_total;
		const uint32_t want_end = sbase + snwords * 4u;
		uint32_t next_addr = sbase + (uint32_t)q.size() * 4u;
		bool readfail = false;
		/* Top up ONLY from newly visible memory: bytes below `end` are what
		 * the DP would consume during THIS trigger; anything past end stays
		 * for a later extension (ares fetches exactly [current,end) pairs,
		 * vulkan.cpp:104-119). The invariant makes next_addr == old
		 * window_end here. */
		while ((unsigned)q.size() < snwords && next_addr < end)
		{
			uint32_t wv = 0;
			if (bfc_word_at(ov, next_addr, &wv) != 0) /* [bfc742] overlay-aware */
				{ readfail = true; break; }
			q.push_back(wv);
			next_addr += 4u;
		}
		if (readfail)
		{
			/* Bytes genuinely remain unfed and untranslatable: honest stop,
			 * queue dropped (same law as the pre-existing UNREADABLE arm —
			 * invalid/unreadable bytes do not become framable when the
			 * window grows). */
			if (next_addr < end)
				walk_halt_record("UNREADABLE", sop6, next_addr,
				                 (uint64_t)(end - next_addr), 1ull,
				                 "WALKER-STOP sticky-topup unreadable-word at 0x" +
				                 std::to_string(next_addr) +
				                 " reason=mem-read-fail unfed_bytes=" +
				                 std::to_string(end - next_addr));
			st.pending_tail = BackendState::PendingTail{};
			cur = next_addr;                       /* AT the offender        */
			walk_finished = true;
		}
		else if ((unsigned)q.size() == snwords)
		{
			/* COMPLETE: enqueue the WHOLE bracket exactly once through the
			 * same gates as any framed command, then keep tiling AFTER it. */
			if (!st.fast_interactive || g_brk565_resume_total <= 16ull)
				fprintf(stderr, "[brk565-sticky] COMPLETE base=0x%08X op6=0x%02X"
				        " nwords=%u enqueued_once next=0x%08X\n",
				        sbase, sop6, snwords, want_end);
			if (ordr_on())
				for (unsigned k = 0; k < snwords; k++)
					ordr_note_e1(sbase + 4u * k, q[k], sop6, k == 0u,
					             "sticky-tail-feed");
			if (!pw_oor_should_drop(sbase, q.data(), snwords) &&
			    !rdplg_lowband_should_drop(sbase, q.data(), snwords))
			{
				/* [fcl740] hardware image-base law at our boundary (see block):
				 * only the ORIGIN word of a colour/mask setter is normalized;
				 * every witness below still reads the RAW framed words. */
				uint32_t fcl740_cmd[2];
				unsigned fcl740_n = snwords;
				const uint32_t *feed = fcl740_feed_words(&fcl740_cmd, q.data(),
				                                        snwords, sop6, &fcl740_n);
				dlwa_trace_push(sbase, sop6, snwords);
				if (st.fast_interactive && st.in_dpc_batch)
				{
					st.dpc_batch_words.push_back(fcl740_n);
					st.dpc_batch_words.insert(st.dpc_batch_words.end(), feed, feed + fcl740_n);
				}
				else
				{
					st.processor->enqueue_command(fcl740_n, feed);
				}
				pw_note_enqueue(sbase, q.data(), snwords, "sticky-tail-feed");
				rdplg_note_latch(sbase, q.data(), snwords);
				fbf729_note_fb_setter(sbase, g_pw_walk_lo, g_pw_walk_hi, q.data(), snwords, "sticky-tail-feed");
				dr572_note_enq(sop6, q.data(), snwords);
			}
			if (sop6 >= 0x08u && sop6 <= 0x0Fu)
				g_walk_tri_enq_total++;
			commands++;
			cur = want_end;                        /* monotonic continue      */
			st.pending_tail = BackendState::PendingTail{}; /* queue consumed  */
		}
		else
		{
			/* STILL PARTIAL: this whole requested window went into the
			 * queue. Ares law vulkan.cpp:126-129 — keep data around for the
			 * next call and clamp current=end. Nothing inside [cur,end) was
			 * refused, so NO halt is stamped (the kick consumed its span). */
			pt.words      = std::move(q);
			pt.window_end = end;                   /* coverage invariant kept */
			sticky_rearmed = true;
			cur = end;                             /* logical fetch point     */
			walk_finished = true;
		}
	}

	if (!walk_finished)
	for (;;)
	{
		uint32_t w0 = 0;
		if (bfc_word_at(ov, cur, &w0) != 0) /* [bfc742] overlay-aware head read  */
		{                              /* untranslatable: stop honest         */
			/* [stopLoudVH389] Was SILENT (no note at all): a read failure on
			 * a LATER command still returned the earlier positive count, so
			 * the FEED row printed OK over the hole. Name it now. */
			if (cur < end)
				walk_halt_record("UNREADABLE", 0xFFFFFFFFu, cur,
				                 (uint64_t)(end - cur), 1ull,
				                 "WALKER-STOP unreadable-word at 0x" +
				                 std::to_string(cur) +
				                 " reason=mem-read-fail unfed_bytes=" +
				                 std::to_string(end - cur));
			break;
		}
		/* [texReadyAG FIX-1] DP COMMAND-SPACE length law (was: builder-stream
		 * heuristic `2 + (ob<0x80 ? ((ob>>5)&3)*2 : 0)`, which framed the 4-word
		 * TextureRectangle family as a single pair and handed a 2-element word
		 * vector to handlers that read words[1..3] (rdp_device.cpp:735-822) --
		 * mis-framing plus out-of-bounds reads for every 0xE4-class byte).
		 * The command space THIS walker's stream must speak is the one
		 * enqueue_command_direct dispatches: op = (words[0]>>24) & 63
		 * (rdp_device.cpp:923-924, funcs[64] table at :901-921). Lengths are
		 * the hardware/ucode-output RDP-special-group law -- every special is
		 * ONE 64-bit pair EXCEPT TextureRectangle/Flip which carry the s/t and
		 * dSdT pairs too (ares n64/rdp/render.cpp fetchRectangle consumes op +
		 * ONE more u64 for the rectangle + ... == 4 u32 words; pinned builder
		 * iface->command(Op::TextureRectangle, 4, cmd) rdp_command_builder.cpp
		 * :577 and (_flip, 4) :600; ALL other specials are (:*, 2, *) per
		 * rdp_command_builder.cpp :69-747 and the ares single-pair case bodies
		 * render.cpp:303-550). Guest GBI bytes 0xE4/0xE5... share this space by
		 * the &0x3F identity (GLideN64 src/GBI.h:241-267). */
		const unsigned op6 = (w0 >> 24) & 0x3Fu; /* == dispatch key             */
		unsigned nwords = 0;
		bool stop_honest = false;
		switch (op6)
		{
		case 0x24: case 0x25:                     /* TextureRectangle / _Flip  */
			nwords = 4u;
			break;
		case 0x00:                                /* Nop (funcs[0]==nullptr)   */
		case 0x26: case 0x27: case 0x28: case 0x29:        /* syncs            */
		case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f:
		case 0x30: case 0x32: case 0x33: case 0x34: case 0x35:
		case 0x36: case 0x37: case 0x38: case 0x39: case 0x3a: case 0x3b:
		case 0x3c: case 0x3d: case 0x3e: case 0x3f:
			nwords = 2u;
			break;
		/* [triangleSpaceTS564] RDP RENDER GROUP: the eight triangle variants
		 * 0x08..0x0f. LAYER DECISION = B (see docs/triangleSpaceTS564_impl_
		 * 2026-11-29.md): this DPC feed is the RSP's ALREADY-CONVERTED output
		 * (it speaks RDP space -- FILLRECT 0xF6 / SETCIMG 0xFF are not GBI
		 * bytes), so the triangle that arrives here is the RSP's converted
		 * render-group form, NOT a raw CPU GBI triangle. The walker's job is
		 * to frame it and hand it to enqueue_command, which dispatches via the
		 * parallel-rdp funcs[64] table (rdp_device.cpp:908-909) to the real
		 * rasterizer handlers. Lengths are DERIVED, not invented, from ares'
		 * own fetch sequence in n64/rdp/render.cpp (header 1 u64 + fetchEdge
		 * 3 + fetchShade 8 + fetchTexture 8 + fetchZBuffer 2), cross-checked
		 * against parallel-rdp rdp_command_builder.cpp:340-483 (the 44-word
		 * ShadeTextureZBufferTriangle) and the observed real bytes captured
		 * this lane at f852 VA 0x4074F000 (w00=0xcf000250 ... w43=dzdy,
		 * w44 = next 0xcf header => 44-word boundary confirmed).
		 *   0x08 Unshaded              = 1+3        =  4 u64 =  8 words
		 *   0x09 Unshaded_Zbuffer      = 1+3+2      =  6 u64 = 12 words
		 *   0x0a Texture               = 1+3+8      = 12 u64 = 24 words
		 *   0x0b Texture_Zbuffer       = 1+3+8+2    = 14 u64 = 28 words
		 *   0x0c Shaded               = 1+3+8       = 12 u64 = 24 words
		 *   0x0d Shaded_Zbuffer       = 1+3+8+2     = 14 u64 = 28 words
		 *   0x0e Shaded_Texture       = 1+3+8+8     = 20 u64 = 40 words
		 *   0x0f Shaded_Texture_Zbuffer= 1+3+8+8+2  = 22 u64 = 44 words
		 * This is the renderer's own job on ROM-authored display-list data
		 * (AGENTS.md lawful implementation zone L-RP1..4); every vertex/color/
		 * texel originates from the ROM's DL, none authored here. NOT Rung-3. */
		case 0x08: nwords =  8u; break;   /* Unshaded_Triangle            */
		case 0x09: nwords = 12u; break;   /* Unshaded_Zbuffer_Triangle    */
		case 0x0a: nwords = 24u; break;   /* Texture_Triangle             */
		case 0x0b: nwords = 28u; break;   /* Texture_Zbuffer_Triangle     */
		case 0x0c: nwords = 24u; break;   /* Shaded_Triangle              */
		case 0x0d: nwords = 28u; break;   /* Shaded_Zbuffer_Triangle      */
		case 0x0e: nwords = 40u; break;   /* Shaded_Texture_Triangle      */
		case 0x0f: nwords = 44u; break;   /* Shaded_Texture_Zbuffer_Tri   */
		default:
			/* 0x01-0x07 / 0x10-0x23 / 0x31 are invalid in the DP space
			 * (ares invalidOperation cases): refuse by stopping here, never
			 * silently mis-frame. The triangle render group 0x08-0x0f is now
			 * framed above ([triangleSpaceTS564]); anything still landing here
			 * is a genuine non-DP op and keeps the honest stop. */
			{
				const std::string note = "WALKER-STOP unknown/triangle-space op6=0x" +
				          [op6]{ std::string h; for (unsigned v = op6; v; v >>= 4)
				                     h.insert(0, 1, "0123456789abcdef"[v & 0xFu]);
				                 return h.empty() ? std::string("0") : h; }() +
				          " at 0x" + std::to_string(cur) +
				          " reason=no-DP-space-length";
				/* [ts564-ANATOMY _DBG PROBE] Owner-sanctioned diagnostic
				 * (AGENTS.md: _DBG getenv probes are the permitted getenv
				 * class). Dumps the RAW guest words at the halt VA so the
				 * pre-implementation anatomy leg captures the real converted
				 * triangle bytes for framing derivation vs ares render.cpp.
				 * Gated: zero effect unless IJIM_DBG_TS564_DUMP is set. */
				if (cur < end && getenv("IJIM_DBG_TS564_DUMP"))
				{
					unsigned dump_n = 0;
					for (unsigned i = 0; i < 48u && cur + 4u * i < end; i++)
					{
						uint32_t dw = 0;
						if (ijim_mem_read32(g_src_mem, cur + 4u * i, &dw) != 0) break;
						fprintf(stderr, "[ts564-dump] op6=0x%x va=0x%x w%02u=0x%08x\n",
						        op6, cur + 4u * i, i, dw);
						dump_n++;
					}
					fprintf(stderr, "[ts564-dump] END op6=0x%x va=0x%x words=%u\n",
					        op6, cur, dump_n);
				}
				/* [stopLoudVH389] Same honest halt, now NAMED BY CLASS into an
				 * outcome channel a consumer cannot ignore. Only when bytes
				 * genuinely remain (cur < end): the harmless over-read one
				 * word past `end` on a fully-consumed span used to stamp a
				 * spurious note here -- suppressed as strictly more truthful
				 * (no consumer ever read notes for complete walks). Note text
				 * stays byte-identical for this class (piwAL witnesses cite
				 * it; texReadyAG walker_honest_stop_0x31 strstr-pins it). */
				if (cur < end)
					walk_halt_record((op6 >= 0x08u && op6 <= 0x0Fu)
					                 ? "TRIANGLE-SPACE" : "INVALID-IN-DP",
					                 op6, cur, (uint64_t)(end - cur), 1ull,
					                 note);
				stop_honest = true;
			}
			break;                               /* cur stays AT the offending op */
		}
		if (stop_honest)
			break;                               /* honest halt out of the walk  */
		if (cur + nwords * 4u > end)
		{                                        /* truncated tail: refuse rest */
			/* [stopLoudVH389] A span ending mid-command is truncation too:
			 * previously SILENT and reported through as plain success whenever
			 * any earlier command had gone out. */
			if (cur < end)
			{
				if (st.fast_interactive)
					walk_halt_record("TAIL-TRUNCATION", op6, cur,
					                 (uint64_t)(end - cur), 1ull, std::string());
				else
					walk_halt_record("TAIL-TRUNCATION", op6, cur,
					                 (uint64_t)(end - cur), 1ull,
					                 "WALKER-STOP tail-truncation op6=0x" +
					                 [op6]{ std::string h; for (unsigned v = op6; v; v >>= 4)
					                            h.insert(0, 1, "0123456789abcdef"[v & 0xFu]);
					                        return h.empty() ? std::string("0") : h; }() +
					                 " at 0x" + std::to_string(cur) +
					                 " reason=span-end-inside-command unfed_bytes=" +
					                 std::to_string(end - cur));
			}
			/* [wmca602 S2] Sticky partial-command queue: capture the head
			 * words the DP fetch would already have consumed off the bus —
			 * verbatim values over [base,end) (pure host-side reads bounded
			 * by the framed length; zero guest-visible effect; mirrors the
			 * ares Vulkan bridge reading exactly [current,end) pairs into
			 * its persistent buffer BEFORE decoding, vulkan.cpp:104-119
			 * READ-ONLY cite). Capturing AT HALT TIME is the fidelity point:
			 * a later heap rewrite under this bracket (which DID happen at
			 * f856 per DLFA §DF-A) must not leak fresh pixel bytes into a
			 * command the hardware already fetched. If coverage fails the
			 * queue cannot be trusted and nothing arms — the honest
			 * UNREADABLE law simply re-applies on the next attempt. */
			if (cur < end)
			{
				trunc_op6 = op6; trunc_nw = nwords;
				trunc_words.clear();
				trunc_words.push_back(w0);
				bool cov_ok = true;
				for (uint32_t va = cur + 4u; va < end; va += 4u)
				{
					uint32_t wv = 0;
					if (bfc_word_at(ov, va, &wv) != 0) /* [bfc742] overlay-aware */
						{ cov_ok = false; break; }
					trunc_words.push_back(wv);
				}
				trunc_armed = cov_ok;
			}
			break;
		}
		uint32_t words_stack[64];
		std::vector<uint32_t> words_heap;
		const uint32_t *words_ptr = words_stack;
		bool ok = true;
		{
			uint32_t off = cur & 0x1FFFFFFFu;
			/* [wslFastRealtime] Zero-copy fast path when the entire framed
			 * command lies inside the captured-at-END overlay and the capdiff
			 * witness is unarmed: point directly into ov->words with zero
			 * per-word bfc_word_at() calls and zero memcpy. */
			if (ov && ov->words && ov->nwords != 0u && !bfc_witness_on() &&
			    !(cur & 3u) && cur >= ov->base_vaddr &&
			    (uint64_t)(cur - ov->base_vaddr) + (uint64_t)nwords * 4ull
			        <= (uint64_t)ov->nwords * 4ull)
			{
				words_ptr = ov->words + ((cur - ov->base_vaddr) >> 2);
			}
			else
			{
				uint32_t *wp = words_stack;
				if (nwords > 64u) { words_heap.resize(nwords); wp = words_heap.data(); }
				wp[0] = w0;
				words_ptr = wp;
				if (!ov && g_src_mem->phys && off + nwords * 4u <= g_src_mem->size)
				{
					if (nwords > 1u)
						std::memcpy(wp + 1, g_src_mem->phys + off + 4u, (nwords - 1u) * 4u);
				}
				else
				{
					for (unsigned i = 1; i < nwords; i++)
					{
						if (bfc_word_at(ov, cur + 4u * i, &wp[i]) != 0) { ok = false; break; } /* [bfc742] */
					}
				}
			}
		}
		if (!ok)
		{
			/* [stopLoudVH389] Command head framed but a payload word
			 * untranslatable: never enqueued -- name it (was SILENT). */
			if (cur < end)
				walk_halt_record("UNREADABLE", op6, cur,
				                 (uint64_t)(end - cur), 1ull,
				                 "WALKER-STOP unreadable-word at 0x" +
				                 std::to_string(cur) +
				                 " reason=payload-read-fail unfed_bytes=" +
				                 std::to_string(end - cur));
			break;
		}
		/* [ordr586] E1: capture any read of the anchor word within this framed
		 * command BEFORE the OOR-drop gate, so the consumption instant is
		 * recorded even if the command is later withheld.  words[] is fully
		 * populated here (read above); the head is words[0] at `cur`. */
		if (ordr_on())
		{
			for (unsigned k = 0; k < nwords; k++)
				ordr_note_e1(cur + 4u * k, words_ptr[k], op6, k == 0u,
				             "dpc-span-walk");
		}
		if (!pw_oor_should_drop(cur, words_ptr, nwords) &&
		    !rdplg_lowband_should_drop(cur, words_ptr, nwords))
		{
			/* [fcl740] hardware image-base law (see block above): normalize the
			 * colour/mask-image ORIGIN word before handoff; witnesses below
			 * keep seeing the RAW framed guest bytes. */
			uint32_t fcl740_cmd[2];
			unsigned fcl740_n = nwords;
			const uint32_t *feed = fcl740_feed_words(&fcl740_cmd, words_ptr,
			                                         nwords, op6, &fcl740_n);
			dlwa_trace_push(cur, op6, nwords);   /* [dlwa576] framed cmd recorded */
			if (st.fast_interactive)
			{
				st.dpc_batch_words.push_back(fcl740_n);
				st.dpc_batch_words.insert(st.dpc_batch_words.end(), feed, feed + fcl740_n);
			}
			else
			{
				st.processor->enqueue_command(fcl740_n, feed);
			}
			/* [perfRealtime] In non-interactive fieldcap mode, wait on SyncFull
			 * so FBPROBE CPU readbacks see completed pixels. In fast_interactive
			 * mode, scanout_async_buffer already orders all queued commands on
			 * the Vulkan timeline and overlaps GPU work with the next field's CPU. */
			if (!st.fast_interactive && op6 == 0x29u)
			{
				st.processor->wait_for_timeline(st.processor->signal_timeline());
				if (yra_gb_mode)
					yra_gb_apply_diffs();
				/* [mwsMWS725] IN-BRACKET GPU landing point (the SyncFull
				 * flush_and_signal the DR572 law block names): words land
				 * between adapter entries; check right here so attribution
				 * brackets ONE command group, not one whole field. */
				ijim_mws_test_boundary(g_src_mem ? g_src_mem->phys : nullptr,
				                       "ENQS", 0);
			}
			pw_note_enqueue(cur, words_ptr, nwords, "dpc-span-walk");
			rdplg_note_latch(cur, words_ptr, nwords);
			fbf729_note_fb_setter(cur, g_pw_walk_lo, g_pw_walk_hi, words_ptr, nwords, "dpc-span-walk");
			dr572_note_enq(op6, words_ptr, nwords);
		}
		/* [bracketResumeBRK565] EXACT triangle-enqueue tally at the ONE
		 * point a framed render-group command actually reaches the
		 * rasterizer (see the throughput-tally law above). */
		if (op6 >= 0x08u && op6 <= 0x0Fu)
			g_walk_tri_enq_total++;
		cur += nwords * 4u;
		commands++;
	}

	/* [bracketResumeBRK565] Arm or clear the pending-bracket resume for the
	 * NEXT walk. Set ONLY on a genuine TAIL-TRUNCATION halt (stopLoudVH389
	 * law: g_walk_stop is stamped ONLY where bytes genuinely remain unenqueued,
	 * so a walk that consumed its span and tripped the boundary check with
	 * cur == end is COMPLETE and correctly clears the pending bracket).
	 * stop_va of that class IS the refused command's base. Any other outcome
	 * (complete walk, INVALID-IN-DP, UNREADABLE, TRIANGLE-SPACE) clears:
	 * invalid or untranslatable bytes do not become framable when the window
	 * grows, and a completed bracket must never linger as resumable. */
	if (sticky_rearmed)
	{
		/* [wmca602] Queue already extended IN PLACE above (still partial).
		 * Nothing inside this kick was refused, so no halt class fired and
		 * the pending bracket must survive with its grown coverage. */
	}
	else if (g_walk_stop.halted && !strcmp(g_walk_stop.cls, "TAIL-TRUNCATION")
	         && trunc_armed)
	{
		st.pending_tail.valid       = true;
		st.pending_tail.cmd_base    = ijim_ptr_normalize(g_walk_stop.stop_va);
		st.pending_tail.window_end  = end;
		st.pending_tail.op6         = trunc_op6;
		st.pending_tail.nwords_total = trunc_nw;
		st.pending_tail.words.swap(trunc_words);
	}
	else if (st.pending_tail.valid)
	{
		st.pending_tail.valid = false;
		st.pending_tail.words.clear();
	}

	if (!st.in_dpc_batch && !st.dpc_batch_words.empty())
	{
		render_wait_idle();
		st.processor->enqueue_command_batch(st.dpc_batch_words.data(),
		                                    st.dpc_batch_words.size());
		st.dpc_batch_words.clear();
	}

	st.last_dpc_current = cur;
	if (out_current)
		*out_current = cur;
	if (commands == 0)
		return IJIM_RDP_BE_E_RANGE;
	st.wsi_dpc_seq++;
	return commands;
}

/* Public entries ([bfc742]): the legacy signature forwards with NO overlay —
 * byte-identical walk-time-read behavior for every existing caller (smoke
 * seams, causal selftest, stub builds). _ex adopts producer-captured bytes. */
long ijim_rdp_be_dpc_range(uint32_t start_vaddr, uint32_t end_vaddr,
                           uint32_t *out_current)
{
	return dpc_range_impl(start_vaddr, end_vaddr, out_current, nullptr);
}

static inline void dpc_batch_flush(void)
{
	if (!st.dpc_batch_words.empty() && st.processor)
	{
		render_wait_idle();
		st.processor->enqueue_command_batch(st.dpc_batch_words.data(),
		                                    st.dpc_batch_words.size());
		st.dpc_batch_words.clear();
	}
}

/* [saveLoadCorruptFix] Pre-live-load drain, MAIN THREAD ONLY, called from
 * the app_ui_state_service LOAD branch BEFORE ckpt_do_load's 8 MiB restore
 * memcpy. Without it, three pre-load executors race the restore:
 * (1) the render worker (scanout/present sampling RDRAM + DL words),
 * (2) our host-side dpc_batch_words queue (pre-load DL words enqueued into
 *     the processor AFTER the restore, rasterizing the drifted scene's
 *     commands against restored RDRAM/TMEM), and
 * (3) the prdp CommandRing (async worker executing queued pre-load words
 *     while/after phys is memcpy'd — torn TMEM tile loads copied from
 *     half-restored RDRAM persist as wrong textures).
 * Flush (2) into the processor on the PRE-load timeline, drain (3) via a
 * timeline signal+wait, and park (1) via render_wait_idle. No double-
 * execution concern: the restore overwrites RDRAM wholesale afterwards,
 * and the restored guest re-emits its DL stream from the save point. */
void ijim_rdp_be_prepare_live_load(void)
{
	render_wait_idle();
	dpc_batch_flush();
	if (st.processor)
		st.processor->wait_for_timeline(st.processor->signal_timeline());
	st.in_dpc_batch = false;
	st.batch_in_synced = false;
	render_wait_idle();
}

void ijim_rdp_be_dpc_batch_begin(void)
{
	st.in_dpc_batch = true;
	st.batch_in_synced = false;
}

void ijim_rdp_be_dpc_batch_end(void)
{
	if (!(st.fast_interactive && st.sink == SINK_WSI &&
	      st.render_busy.load(std::memory_order_acquire) &&
	      st.dpc_batch_words.size() <= 262144u))
		dpc_batch_flush();
	st.in_dpc_batch = false;
	st.batch_in_synced = false;
}

long ijim_rdp_be_dpc_range_ex(uint32_t start_vaddr, uint32_t end_vaddr,
                              uint32_t *out_current,
                              const ijim_rdp_be_span_overlay_t *ov)
{
	return dpc_range_impl(start_vaddr, end_vaddr, out_current, ov);
}

long ijim_rdp_be_dpc_records(uint32_t start_vaddr, uint32_t end_vaddr,
                             const uint32_t *records, unsigned num_records,
                             uint32_t *out_current)
{
	g_walk_stop = WalkStopInfo{};     /* [stopLoudVH389] fresh verdict at ENTRY  */
	if (st.sink == SINK_NONE || !st.processor)
		return IJIM_RDP_BE_E_DISARMED;
	if (!g_src_mem || !records || num_records == 0u || end_vaddr <= start_vaddr)
		return IJIM_RDP_BE_E_ARGS;

	uint32_t cur = ijim_ptr_normalize(start_vaddr);
	const uint32_t end = ijim_ptr_normalize(end_vaddr);
	g_pw_walk_lo = cur; g_pw_walk_hi = end;  /* [pwW568] framed-window capture    */
	if ((cur | end) & 3u)
		return IJIM_RDP_BE_E_RANGE;

	/* [feedI] Mirror guest->view before this window can be submitted (law block). */
	rd_view_in();

	long commands = 0;
	for (unsigned r = 0; r < num_records; r++)
	{
		const uint32_t nwords = records[r];
		if (nwords == 0u || cur + nwords * 4u > end)
		{                                        /* span overrun: stop honest   */
			/* [stopLoudVH389] Caller-framed path: here the number of records
			 * that will NEVER be enqueued is EXACTLY known (this offender +
			 * everything queued behind it) -- report it instead of letting a
			 * positive partial count masquerade as a full feed. */
			walk_halt_record("RECORD-OVERRUN", 0xFFFFFFFFu, cur,
			                 (uint64_t)(end >= cur ? end - cur : 0u),
			                 (unsigned long long)(num_records - r),
			                 "WALKER-STOP record-span-overrun at 0x" +
			                 std::to_string(cur) +
			                 " reason=record-exceeds-span records_never_enqueued=" +
			                 std::to_string(num_records - r));
			break;
		}
		std::vector<uint32_t> words(nwords);
		bool ok = true;
		for (uint32_t i = 0; i < nwords; i++)
		{
			if (ijim_mem_read32(g_src_mem, cur + 4u * i, &words[i]) != 0) { ok = false; break; }
		}
		if (!ok)
		{
			/* [stopLoudVH389] Was SILENT: name it with the exact remaining
			 * record count, same law as RECORD-OVERRUN above. */
			walk_halt_record("RECORD-UNREADABLE", 0xFFFFFFFFu, cur,
			                 (uint64_t)(end >= cur ? end - cur : 0u),
			                 (unsigned long long)(num_records - r),
			                 "WALKER-STOP record-unreadable-word at 0x" +
			                 std::to_string(cur) +
			                 " reason=mem-read-fail records_never_enqueued=" +
			                 std::to_string(num_records - r));
			break;
		}
		/* [ordr586] E1 in the caller-framed record path (same law as above). */
		if (ordr_on())
		{
			const unsigned op6r = (words[0] >> 24) & 0x3Fu;
			for (unsigned k = 0; k < nwords; k++)
				ordr_note_e1(cur + 4u * k, words[k], op6r, k == 0u,
				             "record-span-feed");
		}
		if (!pw_oor_should_drop(cur, words.data(), nwords) &&
		    !rdplg_lowband_should_drop(cur, words.data(), nwords))
		{
			/* [fcl740] same hardware image-base law on the caller-framed path. */
			uint32_t fcl740_cmd[2];
			unsigned fcl740_n = nwords;
			const unsigned fcl740_op6 = (words[0] >> 24) & 0x3Fu;
			const uint32_t *feed = fcl740_feed_words(&fcl740_cmd, words.data(),
			                                         nwords, fcl740_op6, &fcl740_n);
			st.processor->enqueue_command(fcl740_n, feed);
			pw_note_enqueue(cur, words.data(), nwords, "record-span-feed");
			rdplg_note_latch(cur, words.data(), nwords);
			fbf729_note_fb_setter(cur, g_pw_walk_lo, g_pw_walk_hi, words.data(), nwords, "record-span-feed");
			dr572_note_enq((words[0] >> 24) & 0x3Fu, words.data(),
			               nwords);             /* [dr572] writer account
			                                   * (actual enqueues only) */
		}
		cur += nwords * 4u;
		commands++;
	}

	if (!st.in_dpc_batch && !st.dpc_batch_words.empty())
	{
		render_wait_idle();
		st.processor->enqueue_command_batch(st.dpc_batch_words.data(),
		                                    st.dpc_batch_words.size());
		st.dpc_batch_words.clear();
	}

	st.last_dpc_current = cur;
	if (out_current)
		*out_current = cur;
	if (commands == 0)
		return IJIM_RDP_BE_E_RANGE;
	st.wsi_dpc_seq++;
	return commands;
}

/* [of106-P0 READBACK-SYNC] See header for the law + cites. This performs NO
 * guest write and fabricates NOTHING: it only forces GPU completion of what
 * the organic feed already enqueued and maps the same imported pages for
 * honest host reads. */
extern "C" int ijim_rdp_be_sync_rdram_for_read(const uint8_t **out_map,
                                               uint64_t *out_size)
{
	if (st.sink == SINK_NONE || !st.processor)
		return IJIM_RDP_BE_E_DISARMED;
	/* [feedI BEGIN] Full-law sequence (see block above arm_common):
	 *  1) rd_view_in(): capture every guest write since the last entry as the
	 *     bytes the submitted batch will read (drains any pending batch first);
	 *  2) rd_quiesce(): the of106-P0 cited trio (flush + wait_for_timeline
	 *     (signal_timeline()) + begin_read_rdram, rdp_device.cpp:1045,
	 *     hpp:129-130, cpp:997-1003) — device completion, CPU-visible map;
	 *  3) rd_writeback(): land every device-written word in the guest store in
	 *     TRUE BE byte form.
	 * The map handed back is now the GUEST STORE ITSELF (post-writeback):
	 * map==g_src_mem->phys alias identity preserved, and byte-diff observers
	 * ([of106] FBDIFF) see device changes exactly as the guest CPU would read
	 * them (16-bit lane VALUES within a 32-bit word are the hardware-ordered
	 * bytes rather than prdp-view bytes — disclosed convention shift,
	 * docs/feedI_status.md). */
	dpc_batch_flush();
	rd_view_in();
	const uint32_t *vmap = rd_quiesce();
	if (st.rd_view_owned)
	{
		if (!vmap)
		{
			st.note = "begin_read_rdram() returned null (no imported RDRAM buffer?)";
			return IJIM_RDP_BE_E_INTERNAL;
		}
		rd_writeback(vmap, "sync_rdram_for_read");
	}
	st.rd_gpu_pending = false;
	if (out_map)  *out_map  = g_src_mem->phys;
	if (out_size) *out_size = g_src_mem->size;
	/* [mwsMWS725] RDSYNC boundary (post rd_view_in + rd_quiesce sequence). */
	ijim_mws_test_boundary(g_src_mem ? g_src_mem->phys : nullptr, "QUES", 0);
	return IJIM_RDP_BE_OK;
	/* [feedI END] */
}

/* ---- [dpcC BEGIN] real-completion primitives (see ijim_rdp_be.h law) -----
 * signal: flush() then signal_timeline() -- the MetaSignalTimeline op is
 * ENCODED INTO THE COMMAND STREAM itself (rdp_device.cpp:1053-1065), so the
 * returned token retires iff and when the GPU retires every display-list op
 * enqueued before it. This IS the device's work-finished boundary; no clock
 * of any kind participates. wait: rdp_device.cpp:1067-1074 parks the calling
 * host thread on the worker's timeline predicate -- structurally the same
 * posture as ares' cpu.forceSynchronize() behind every DPC register read
 * (io.cpp:8,:14,:20,:36). completions_retired counts DISTINCT token
 * retirements (double-waits on one or an older token never double-count). */
static uint64_t dpc_retired_highwater;
static uint64_t dpc_retired_count;

extern "C" uint64_t ijim_rdp_be_signal_completion(void)
{
	if (st.sink == SINK_NONE || !st.processor)
		return 0;                                   /* named refusal shape   */
	/* [feedI] Mirror first (drains an older pending batch, never the not-yet
	 * flushed current window), then the token op is ENCODED INTO THE STREAM
	 * over the mirror state as of this entry. */
	rd_view_in();
	st.processor->flush();                          /* rdp_device.cpp:1045    */
	st.rd_gpu_pending = true;                       /* [feedI] batch in flight */
	return st.processor->signal_timeline();         /* cpp:1053-1065          */
}

extern "C" int ijim_rdp_be_wait_completion(uint64_t token)
{
	if (token == 0ull) return IJIM_RDP_BE_E_ARGS;
	if (st.sink == SINK_NONE || !st.processor) return IJIM_RDP_BE_E_DISARMED;
	st.processor->wait_for_timeline(token);         /* cpp:1067-1074          */
	/* [feedI] Once the token retired, every write submitted by the flush that
	 * precedes it (and anything flushed since) is complete: propagate device
	 * writes to the guest store before the guest can observe them. */
	if (st.rd_gpu_pending)
		rd_view_out();
	if (token > dpc_retired_highwater)
	{
		dpc_retired_highwater = token;
		dpc_retired_count++;
	}
	return IJIM_RDP_BE_OK;
}

extern "C" uint64_t ijim_rdp_be_completions_retired(void)
{
	return dpc_retired_count;                       /* monotone, process life */
}
/* [dpcC END] */

/* ---------------------------------------------------------------------------
 * [sg116] STAGE-ATTRIBUTION PRE-DECODE MIRROR (sinkGuardS116 concern #3).
 * sinkGateS114 hazard L-A: today EVERY downstream refusal collapses into ONE
 * generic empty-image note, so once G-HSTART-NONDEGEN commits, a first-run
 * failure inside vram_fetch/aa/divot/scale would print identically to the
 * current degenerate-latch refusal and a CORRECT pump repair could be judged
 * a failure (false RED). This mirror re-computes, from the SAME caller-proven
 * guest words we install VERBATIM, exactly which upstream decode gate
 * (parallel-rdp@1cecd04 video_interface.cpp) predicts as firing BEFORE we ask
 * upstream to decode. Pure arithmetic on already-installed values: it reads no
 * GPU state, mutates nothing, and substitutes NO geometry -- if our prediction
 * ever disagrees with upstream's actual response, upstream's verbatim response
 * still stands; only the NOTE wording gains an attribution tag. Cites:
 *   is_pal            :197   (v_sync&0x3ff > VI_V_SYNC_NTSC+25)
 *   v_end/v_start clamp + v_res :199-210 (VI_V_END_{PAL,NTSC} rdp_common.hpp:386-388)
 *   h offsets         :254-255 (VI_H_OFFSET_{PAL,NTSC} rdp_common.hpp:379-380)
 *   clamps+h_res agg. :257-287,:335 (post-clamp h_end-h_start bounding box)
 *   vi_offset null    :1226-1231        blank-pair rule :1253-1262
 *   h_res/h_start return :1271-1293     degenerate(v_res<=0) cleared-canvas
 *                       path :1297+:1324-1360 via scale_stage :725-733 (:730-731
 *                       canvas = 640 x ((is_pal?VI_V_RES_PAL:VI_V_RES_NTSC)>>!serrate))
 * ------------------------------------------------------------------------- */
struct SgStagePred
{
	const char *gate;      /* first-firing named gate, or ALL_PREDICT_PASS     */
	int offset_zero, h_res, h_start, v_res, pal, blank_type;
};

SgStagePred predict_stage_gates(const ijim_rdp_be_vi_t *vi)
{
	SgStagePred g = {};
	unsigned v_sync = vi->v_sync & 0x3FFu;
	g.pal = (int)(v_sync > (RDP::VI_V_SYNC_NTSC + 25));             /* cpp:197  */
	int v_end = (int)(vi->v_start_reg & 0x3FFu);                   /* cpp:194  */
	int v_start = (int)((vi->v_start_reg >> 16) & 0x3FFu);         /* cpp:186  */
	int v_end_max = g.pal ? (int)RDP::VI_V_END_PAL:(int)RDP::VI_V_END_NTSC;/*cpp:200*/
	if (v_end > v_end_max) v_end = v_end_max;                      /* cpp:201  */
	if (v_start > v_end_max) v_start = v_end_max;                  /* cpp:203  */
	g.v_res = (v_end - v_start) >> 1;                              /* cpp:210  */
	int hs = (int)((vi->h_start_reg >> 16) & 0x3FFu);              /* cpp:302  */
	int he = (int)(vi->h_start_reg & 0x3FFu);                      /* cpp:303  */
	const int hoff = g.pal ? (int)RDP::VI_H_OFFSET_PAL : (int)RDP::VI_H_OFFSET_NTSC;
	hs -= hoff;                                                    /* cpp:254  */
	he -= hoff;                                                    /* cpp:255  */
	if (hs < 0) hs = 0;                    /* left clamp semantics  cpp:257-   */
	if (he > RDP::VI_SCANOUT_WIDTH)          /* 262; right clamp           :264- */
		he = RDP::VI_SCANOUT_WIDTH;                                 /*      268 */
	g.h_start = hs;                                                /* cpp:333  */
	g.h_res = he - hs;                                             /* cpp:335  */
	g.offset_zero = ((vi->origin_bytes & 0xFFFFFFu) == 0u) ? 1 : 0;/* cpp:1226 */
	g.blank_type = ((vi->control & RDP::VI_CONTROL_TYPE_MASK) ==
	               RDP::VI_CONTROL_TYPE_BLANK_BIT) ? 1 : 0;         /* cpp:1253 */
	if (g.offset_zero)                       g.gate = "OFFSET_ZERO";        /* :1226-1231 */
	else if (g.blank_type)                   g.gate = "BLANK_TYPE_FIELD(pair-rule leg-dependent :1253-1262)";
	else if (g.h_res <= 0)                   g.gate = "H_RES_NONPOSITIVE";  /* :1271      */
	else if (g.h_start >= RDP::VI_SCANOUT_WIDTH) g.gate = "H_START_GE_CANVAS_W";/* :1271 */
	else                                     g.gate = "ALL_PREDICT_PASS";
	return g;
}

/* Shared commit+scanout core behind both public entries. path_tag discloses
 * which surface drove the frame ("production" | "selftest"). Zero pixel or
 * geometry values are authored here: every word reaching set_vi_register is a
 * caller-proven guest/shadow word or an explicitly opted-in upstream constant,
 * and pixels come exclusively from RDP::CommandProcessor::scanout*(). */
static int scanout_common(unsigned frame_index, const ijim_rdp_be_vi_t *vi,
                          unsigned allow_default_mask, const char *path_tag,
                          char *png_path, unsigned png_path_cap,
                          unsigned *w_out, unsigned *h_out)
{
	P570Scope s_all(p570_scanall);   /* [perf570] observation-only total */
	if (st.sink == SINK_NONE || !st.processor)
		return IJIM_RDP_BE_E_DISARMED;
	if (st.fast_interactive && st.sink == SINK_WSI && st.wsi && vi &&
	    st.wsi_has_presented && st.last_w && st.last_h)
	{
		const bool busy = st.render_busy.load(std::memory_order_acquire);
		const bool same_ctrl_w = (vi->control == st.wsi_last_present_ctrl &&
		                          vi->width_px == st.wsi_last_present_width);
		const bool field_had_dpc = (st.wsi_dpc_seq != st.wsi_prev_scanout_dpc_seq);
		const unsigned next_idle = field_had_dpc ? 0u : (st.wsi_idle_dpc_fields + 1u);
		const bool idle_drain_due = (!field_had_dpc && st.wsi_dpc_dirty_since_wait &&
		                             next_idle >= 4u);
		static int s_nopace_fast = -1;
		if (s_nopace_fast < 0)
			s_nopace_fast = getenv("IJIM_PLAY566_NOPACE") ? 1 : 0;
		const int turbo_now = g_turbo_runtime.load(std::memory_order_relaxed);
		const int wdi_ff_fast = (turbo_now != 0 ||
		                         ijim_rdp_be_menu_speed() != IJIM_SPEED_1X) ? 1 : 0;
		const bool keep_weave_field =
			!wdi_ff_fast && !s_nopace_fast &&
			wdi791_deint_mode() == WDI791_MODE_WEAVE &&
			(vi->control & RDP::VI_CONTROL_SERRATE_BIT) != 0u;
		const uint64_t now_ns = p570_now();
		const uint64_t dt_ns = now_ns - st.wsi_last_present_ns;
		const uint64_t min_interval_ns =
			thk789_coalesce_min_interval_ns(s_nopace_fast, turbo_now);
		const bool want_skip =
			!keep_weave_field &&
			!(vi->width_px >= 512u && (vi->control & RDP::VI_CONTROL_SERRATE_BIT)) &&
			same_ctrl_w &&
			!idle_drain_due &&
			st.dpc_batch_words.size() <= 262144u &&
			(dt_ns < min_interval_ns || (busy && (s_nopace_fast || turbo_now)));
		if (want_skip)
		{
			P570Scope s_ss(p570_scansync);
			sbp806_note_vi_feed(frame_index);
			/* [menuCoalesceFix] advance pairing record for this skipped
			 * field (was missing here: parity non-flip guaranteed bob on
			 * the next present). Armed/parity recomputed inline (fpb_sel
			 * is computed later in this function; upscale always false). */
			{
				const int e_armed = (ijim_vi_effective_serrate(
				        (vi->control & RDP::VI_CONTROL_SERRATE_BIT) ? 1 : 0, 0) &&
				    vi->have_v_current_line) ? 1 : 0;
				wdi791_note_coalesced(vi, e_armed,
				    e_armed ? ijim_fpb786_fresh_row_parity(vi->v_current_line_reg) : -1);
			}
			st.wsi_prev_scanout_dpc_seq = st.wsi_dpc_seq;
			if (field_had_dpc) {
				st.wsi_dpc_dirty_since_wait = true;
				st.wsi_idle_dpc_fields = 0u;
			} else {
				st.wsi_idle_dpc_fields = next_idle;
			}
			if (!busy)
				dpc_batch_flush();
			vtb783_note_presented_field(frame_index);
			if (w_out) *w_out = st.last_w;
			if (h_out) *h_out = st.last_h;
			if (png_path && png_path_cap) png_path[0] = '\0';
			return IJIM_RDP_BE_OK;
		}
	}
	render_wait_idle();
	/* [mwsMWS725] FIELD boundary: one scanout == one presented field; carries
	 * frame_index so DEVWINDOW rows join to field ordinals offline. */
	ijim_mws_test_boundary(g_src_mem ? g_src_mem->phys : nullptr, "SCAN",
	                       (uint64_t)frame_index);
	if (!vi)
		return IJIM_RDP_BE_E_ARGS;
	/* [ordr586] VI-frame marker: stamp the delivered frame_index so the
	 * ordered E1/E2 stream segments by frame.  E1/E2 of a frame precede its
	 * own marker, so their frame_ctx is the PREVIOUS delivered frame. */
	if (ordr_on())
	{
		g_ordr_frame_ctx = frame_index;
		g_ordr_scanout_marks++;
		fprintf(stderr, "[ordr586] seq=%llu SCANOUT frame=%u path=%s "
		        "(E1=%llu E2=%llu OOR_HEAD=%llu)\n",
		        (unsigned long long)g_ordr_seq, frame_index,
		        path_tag ? path_tag : "?",
		        (unsigned long long)g_ordr_e1, (unsigned long long)g_ordr_e2,
		        (unsigned long long)g_ordr_e1_oor_head);
	}
	/* [sg116] fresh qualifier per attempt; only the PNG sampler below can
	 * upgrade it past NOT_APPLICABLE. */
	st.sg_content_token = "NOT_APPLICABLE(png_content_sampler_not_reached_"
	                      "this_attempt(sink_or_earlier_refusal))";

	unsigned proofs = 0;
	std::string manifest;
	const int irc = install_latched_vi_registers(vi, allow_default_mask,
	                                             manifest, &proofs);
	if (!st.fast_interactive)
		fprintf(stderr, "[cs37] REGWIT frame=%u path=%s allow_default=0x%X proofed=0x%X "
		        "rc=%d manifest='%s' NOT_GAME_CONTENT\n",
		        frame_index, path_tag, allow_default_mask, proofs, irc, manifest.c_str());
	st.reg_manifest = manifest;
	if (irc != IJIM_RDP_BE_OK)
		return irc;                            /* refusal precedes any mutation */
	dgl_note_vi_install(vi);   /* [dgl775GEOM] shadow of what JUST went VERBATIM
	                            * into the device: origin/width/control/v_video */

	/* [feedI] Guest->view before this frame's flush/VI decode (law block). */
	rd_view_in();
	if (!st.fast_interactive)
		st.processor->flush();

	/* [sg116] Stage-attribution pre-decode mirror: emitted AFTER install was
	 * proven OK (Mission A refusal would have returned above), BEFORE upstream
	 * decode. OBSERVATION ONLY -- nothing here feeds back into any register. */
	const SgStagePred pred = st.fast_interactive ? SgStagePred{} : predict_stage_gates(vi);
	if (!st.fast_interactive)
	{
		fprintf(stderr, "[sg116] STAGE-GATE frame=%u path=%s predicted_first_gate=%s "
		        "(offset_zero=%d h_res=%d h_start=%d v_res=%d pal=%d blank_type=%d) "
		        "v_degenerate_clear_risk=%s law=predicted-from-installed-VERBATIM-words"
		        "(video_interface.cpp@1cecd04 :197,:210,:254-255,:257-268,:333-335,"
		        ":1226-1231,:1253-1262,:1271-1293) NOT_A_SUBSTITUTION\n",
		        frame_index, path_tag, pred.gate, pred.offset_zero, pred.h_res,
		        pred.h_start, pred.v_res, pred.pal, pred.blank_type,
		        (pred.offset_zero || pred.blank_type || pred.h_res <= 0 ||
		         pred.h_start >= RDP::VI_SCANOUT_WIDTH) ? "N/A(gate-fires-first)"
		            : (pred.v_res <= 0 ? "YES(cpp:1297+:1324-1360 scale_stage returns "
		                                     "CLEARED canvas -> MUST be read together with "
		                                     "CANVAS_CONTENT, never images_produced alone)"
		                              : "NO"));
	}

	/* [sg116 concern#4] FILTER-SUPPRESSION REMOVAL. The previous statement was
	 * `RDP::ScanoutOptions opts = {};`, whose aggregate init ZEROED seven bools
	 * whose pinned member defaults are TRUE (video_interface.hpp@1cecd04 :64
	 * upscale_deinterlacing, :68-73 vi.{aa,scale,serrate,dither_filter,
	 * divot_filter,gamma_dither}), silently STRIPPING guest-latched CONTROL
	 * bits where VideoInterface applies them (video_interface.cpp@1cecd04
	 * :1231 !vi.serrate -> clear SERRATE; :1237-1238 !aa/!scale -> drop
	 * META_AA/META_SCALE; :1246-1250 !gamma_dither/!divot_filter/!dither_filter
	 * -> clear GAMMA_DITHER/DIVOT/DITHER_FILTER enable bits). That was an
	 * undisclosed HOST presentation policy inside a faithful path. Member
	 * defaults now stand EXPLICITLY (no brace-init), so every filter decision
	 * downstream is made by the guest-authored CONTROL word we installed
	 * VERBATIM -- disclosed on stderr per frame below. Should a future leg
	 * ever need a host-side override it must appear as
	 * VI_FILTERS=HOST_DEFAULT(<which>) in that same emission; none exists now. */
	RDP::ScanoutOptions opts;   /* pinned MEMBER DEFAULTS verbatim (see above) */
	/* [serrateSG410] SERRATE-ADOPTION CURE (DEVICE-MODEL-GAP, zero-knob direct).
	 * The guest authors the serrate mode honestly: rt_camC io_refresh AUTHOR-
	 * ITATIVE column f149..f160 carries CONTROL=0x3246 (bit6 SERRATE SET),
	 * VI_V_SYNC hlpf 524 (EVEN = interlaced timing), VI_WIDTH 640 and the
	 * exact retail serrate banks 0x749500/0x749A00 (sg_serrate_join.py).
	 * But with the pinned member default upscale_deinterlacing==true the
	 * upstream law (video_interface.cpp@1cecd04:727) forces serrate_eff=0
	 * for EVERY frame, so our scanout canvas stayed 640x240 on fields where
	 * our own modelled registers demanded 640x480 serration -- a host-side
	 * consumption gap, NOT a guest-authoring gap (the bits ARE present).
	 * Ares honors the RAW bit6 (n64/vi/vi.cpp:165-166 setInterlace/set-
	 * Progressive on io.serrate) and the immutable gold banks were rendered
	 * with upscale_deinterlacing=false (cl122's own SCANOUT_OPTIONS_DELTA
	 * disclosure, ares HEADLESS main.cpp:393). Setting the member false
	 * makes serrate_eff == guest bit6, so the canvas follows the guest's own
	 * serration request exactly as the reference does. Boot fields (bit6=0)
	 * are UNAFFECTED: serrate_eff stays 0 -> 240, the 55 byte-exact GOLDMATCH
	 * rows never move (identity pairing preserved). This SUPERSEDES the cl122
	 * D1 "never chase" ruling
	 * for the serrate-adoption purpose: that ruling predates any observed
	 * guest serrate authoring (bankFaithLB census 0/142) and was about
	 * LABELING honesty; the orchestrator brief for this lane directs closing
	 * the adoption gap once the bits are proven present. Disclosed on every
	 * emission below via the actual-member VI_FILTERS line. */
	opts.upscale_deinterlacing = false;   /* [serrateSG410] honor guest bit6 */
	/* [sdp673A PROMOTED SHIPPED DEFAULT] Weave-matched two-field composite scanout:
	 * these two RDP::ScanoutOptions members take the golden-corpus-documented values
	 * UNCONDITIONALLY (history + full receipts at the declaration-site law comment
	 * where g_wra596_weave_match used to live). With them set, upstream
	 * video_interface.cpp@1cecd04 :920-985 draws vi_blend_fields.frag over every
	 * unpainted raster line taking texelFetch(prev_scanout_image, SAME coord), so
	 * alternate scanlines carry previous-field content exactly as in the reference
	 * core's capture posture (ares HEADLESS main.cpp:465 weave ON -> vulkan.cpp:181
	 * blend_previous_frame=true; vulkan.cpp:176 persist_frame_on_invalid_input=true
	 * unconditional). The OFF-era single-parity comb presentation is retired by owner
	 * directive 2026-12-01 on measured grounds (both-lit ignition with authentic
	 * carry-forward per WPI657; dead_row_fraction lands at GOLD's own 0.0125; paired
	 * MAE median vs Ares fields -22% per STP664 leg5 / PLR666 PLR-C). The former
	 * sentinel writes are DELETED -- no compat shim, no env fallback. Every frame's
	 * VI_FILTERS witness below prints the ACTUAL member values (WRA-8 truth law). */
	opts.blend_previous_frame = true;          /* [sdp673A] gold-posture composite  */
	opts.persist_frame_on_invalid_input = true;/* [sdp673A] ares vulkan.cpp:176 pair */
	/* [fieldPresentBobFPB786] one per-frame bob decision for ALL FOUR pixel-
	 * producing finalizers below (two WSI blits, sync PNG colors, async worker). */
	const Fpb786BobSel fpb_sel = fpb786_select_bob(vi, opts);
	/* [wsiDeintArmingAutopsyCureWDA802] Effective-serrate truth for the exit
	 * tally: SAME law as inside fpb786_select_bob (cl122 disclosure helper),
	 * evaluated independently of anchor arming so unfed-anchor passthroughs
	 * are visible. Witness only — no behavior keys off this value. */
	const int wdi802_serrate_eff = ijim_vi_effective_serrate(
	        (vi->control & RDP::VI_CONTROL_SERRATE_BIT) ? 1 : 0,
	        opts.upscale_deinterlacing ? 1 : 0);
	/* [weaveDeinterlaceDefaultWDI791] one WEAVE-vs-BOB decision for the same
	 * four finalizers. WEAVE (shipped default) is permitted per field only if
	 * the mode selector says so AND the PAIRING GATE proves flipped fresh
	 * parity + identical latched CONTROL/WIDTH vs the previous serrate field
	 * ([interlaceGateFix] origin NOT consulted, ares vulkan.cpp:181-182
	 * posture). Unpaired => bob fallback (never blank, never invented).
	 * Progressive frames: fpb_sel unarmed => this whole block inert. GPU
	 * sites additionally verify their per-path prior-field hold
	 * validity/dims AND immediate-predecessor parity before weaving
	 * ([resizeWeaveCorruptionFix]: a same-parity hold is a stale
	 * 2-fields-old partner whose sampled r^1 rows are its ABSENT rows —
	 * alpha-0 black scanlines — so the worker must bob, not weave). */
	const int wdi_mode = wdi791_deint_mode();
	/* [resizeWeaveCorruptionFix] A window-surface extent change (drag-resize:
	 * swapchain recreate + a burst of coalesced/failed presents) breaks the
	 * weave chain exactly like a video-mode change: the retained prior-field
	 * texture no longer denotes the immediate predecessor of the next field.
	 * Invalidate the pairing record on extent change so the first post-resize
	 * field takes the safe bob fallback and re-anchors the chain. */
	if (st.platform)
	{
		static unsigned s_wdi_last_sw = 0u, s_wdi_last_sh = 0u;
		const unsigned sw = st.platform->get_surface_width();
		const unsigned sh = st.platform->get_surface_height();
		if ((s_wdi_last_sw != 0u || s_wdi_last_sh != 0u) &&
		    (sw != s_wdi_last_sw || sh != s_wdi_last_sh))
		{
			g_wdi_prev.valid = 0;
			g_wdi_prev.valid2 = 0;
		}
		s_wdi_last_sw = sw;
		s_wdi_last_sh = sh;
	}
	const uint32_t wdi_row_bytes =
	    ((vi->control & 3u) == 3u ? 4u : 2u) * vi->width_px; /* coalescer pitch law */
	const int wdi_paired = fpb_sel.armed ? wdi791_pair_gate(
	    &g_wdi_prev, fpb_sel.p, vi->origin_bytes, vi->control, vi->width_px,
	    wdi_row_bytes) : 0;
	/* [ffBobLatch] Fast-forward posture latch: at speed != 1x or turbo, the
	 * coalescer necessarily skips fields (33ms min-interval under turbo,
	 * fields arriving 2-4x faster under speed multipliers), so weave chains
	 * break every field or two and presentation visibly toggles bob<->weave.
	 * Latch BOB for the whole FF regime (consistent half-resolution, no
	 * toggling, no stale-partner weave); weave resumes untouched at 1x. */
	const int wdi_ff = (g_turbo_runtime.load(std::memory_order_relaxed) != 0 ||
	                    ijim_rdp_be_menu_speed() != IJIM_SPEED_1X) ? 1 : 0;
	const int wdi_weave = wdi_ff ? 0 : wdi791_use_weave(wdi_mode, wdi_paired);
	/* [perfRealtime] Fast interactive scanout paths:
	 *  - Fast-VI (interactive software Vulkan / opt-in IJIM_FAST_VI=1; never
	 *    armed in fieldcap/verification mode) skips AA/divot/dither VI shaders.
	 *  - SINK_WSI: direct zero-readback GPU swapchain blit (no CPU readback,
	 *    no SDL_UpdateTexture round-trip).
	 *  - SINK_PNG + gate: async render worker overlaps scanout with next CPU field. */
	if (st.fast_interactive)
	{
		/* Opt-in Fast-VI (IJIM_FAST_VI=1 only; default OFF because measured
		 * A/B on llvmpipe showed default full-VI is faster AND full-fidelity). */
		static int fast_vi_env = -1;
		if (fast_vi_env < 0)
		{
			const char *fv = getenv("IJIM_FAST_VI");
			fast_vi_env = (fv && fv[0] != '\0' && fv[0] != '0') ? 1 : 0;
		}
		if (fast_vi_env)
		{
			opts.vi.aa            = false;
			opts.vi.dither_filter = false;
			opts.vi.divot_filter  = false;
			opts.vi.gamma_dither  = false;
		}
	}
	auto should_coalesce_interactive_present = [&]() -> bool {
		const bool field_had_dpc = (st.wsi_dpc_seq != st.wsi_prev_scanout_dpc_seq);
		st.wsi_prev_scanout_dpc_seq = st.wsi_dpc_seq;
		if (field_had_dpc) {
			st.wsi_dpc_dirty_since_wait = true;
			st.wsi_idle_dpc_fields = 0u;
		} else {
			st.wsi_idle_dpc_fields++;
		}
		if (!st.wsi_has_presented || !st.last_w || !st.last_h)
			return false;
		/* [menuCoalesceFix] Menu/text geometry class (serrate, width>=512:
		 * SELECT LEVEL hw512, title/menus hw1024): present EVERY field so
		 * weave chains stay consecutive and text keeps all lines. Bob
		 * fallbacks here drop alternate text lines (36/70 title rows,
		 * selectLevelPassthrough census) — the user's combed-text defect.
		 * Register-gated only (VI_WIDTH + serrate bit); 3D classes
		 * (hw400/448) coalesce exactly as before. */
		if (vi->width_px >= 512u && (vi->control & RDP::VI_CONTROL_SERRATE_BIT))
			return false;
		const bool same_ctrl_w = (vi->control == st.wsi_last_present_ctrl &&
		                          vi->width_px == st.wsi_last_present_width);
		const bool idle_drain_due = (!field_had_dpc && st.wsi_dpc_dirty_since_wait &&
		                             st.wsi_idle_dpc_fields >= 4u);
		if (!same_ctrl_w || idle_drain_due)
		{
			/* [wslFastRealtime] True RDP idle transition (>=4 consecutive
			 * DPC-free fields, e.g. f141..f148 before mode switch) or
			 * video-mode transition (e.g. f149 512x240 -> 640x480): drain any
			 * in-flight FenceExecutor GPU->RDRAM writeback BEFORE the guest
			 * CPU can free and reuse the old framebuffer RDRAM for heap/zlib
			 * buffers at >200 VI/s. Requiring >=4 consecutive idle fields
			 * prevents stalling the GPU pipeline on every alternating odd
			 * field of 20-30 fps interlaced 3D gameplay (4,960 stalls / 38 s
			 * measured on Windows Canyonlands!). */
			if (st.processor && st.wsi_dpc_dirty_since_wait)
			{
				render_wait_idle();
				dpc_batch_flush();
				st.processor->wait_for_timeline(st.processor->signal_timeline());
				st.wsi_dpc_dirty_since_wait = false;
			}
			if (!same_ctrl_w)
				return false;
		}
		static int s_nopace_env = -1;
		if (s_nopace_env < 0)
			s_nopace_env = getenv("IJIM_PLAY566_NOPACE") ? 1 : 0;
		/* Present every consecutive interlaced (serrate) field at 1x speed
		 * when WEAVE mode is active — including 3D / in-game pause menu
		 * widths (hw400/448). Skipping one field of an even/odd pair leaves
		 * wdi_prev_img_par at the same parity as the next present, forcing
		 * continuous bob<->weave switching and flickering in the pause menu
		 * and gameplay. Fast-forward/turbo (wdi_ff / s_nopace_env) latches
		 * steady BOB and keeps coalescing intact. */
		if (!wdi_ff && !s_nopace_env &&
		    wdi_mode == WDI791_MODE_WEAVE &&
		    (vi->control & RDP::VI_CONTROL_SERRATE_BIT))
			return false;
		const uint64_t now_ns = p570_now();
		const uint64_t dt_ns = now_ns - st.wsi_last_present_ns;
		const bool ext_ui_busy = st.platform && st.platform->ext_ui_needs_present();
		if (!ext_ui_busy &&
		    vi->origin_bytes == st.wsi_last_present_orig &&
		    st.wsi_dpc_seq == st.wsi_last_present_dpc_seq &&
		    dt_ns < 100000000ull)
			return true;
		if ((vi->control & 0x40u) && dt_ns < 33000000ull)
		{
			const uint32_t bpp = ((vi->control & 3u) == 3u) ? 4u : 2u;
			const uint32_t row_bytes = vi->width_px * bpp;
			if (row_bytes != 0u &&
			    (vi->origin_bytes + row_bytes == st.wsi_last_present_orig ||
			     st.wsi_last_present_orig + row_bytes == vi->origin_bytes))
				return true;
		}
		/* [turboHotkeyTHK789] env snapshot || runtime turbo (owner hotkey
		 * "enable those flags real time"): legs exporting IJIM_PLAY566_NOPACE
		 * keep taking the identical historical 33 ms branch whether or not the
		 * hotkey exists; only an interactive F8 press-edge moves this mid-run. */
		const uint64_t min_interval_ns = thk789_coalesce_min_interval_ns(
			s_nopace_env, g_turbo_runtime.load(std::memory_order_relaxed));
		if (dt_ns < min_interval_ns)
			return true;
		return false;
	};
	auto note_interactive_present = [&]() {
		st.wsi_has_presented = (st.last_w && st.last_h);
		st.wsi_last_present_ns = p570_now();
		st.wsi_last_present_dpc_seq = st.wsi_dpc_seq;
		st.wsi_last_present_ctrl = vi->control;
		st.wsi_last_present_orig = vi->origin_bytes;
		st.wsi_last_present_width = vi->width_px;
	};
	if (st.fast_interactive && st.sink == SINK_WSI && st.wsi)
	{
		P570Scope s_ss(p570_scansync);
		sbp806_note_vi_feed(frame_index); /* [sbp806] VI/S counts every field fed
		                                   * to display incl. coalesced ones     */
		/* Harvest finished worker metadata non-blockingly when idle. */
		if (!st.render_busy.load(std::memory_order_acquire) && st.wsi_job_pending_note)
		{
			if (st.wsi_job_w && st.wsi_job_h)
			{
				st.last_w = st.wsi_job_w;
				st.last_h = st.wsi_job_h;
			}
			vtb783_note_presented_field(st.wsi_job_done_frame);
			st.wsi_job_pending_note = false;
		}
		/* Check display coalescing BEFORE render_wait_idle() so coalesced
		 * turbo fields never stall CPU+RSP waiting on the previous GPU present. */
		if (should_coalesce_interactive_present())
		{
			if (!st.render_busy.load(std::memory_order_acquire) ||
			    st.dpc_batch_words.size() > 262144u)
				dpc_batch_flush();
			/* [interlaceGateFix fix 2] advance pairing record for this
			 * skipped field (no tally bump) so the next present evaluates
			 * against the correct predecessor. */
			wdi791_note_coalesced(vi, fpb_sel.armed, fpb_sel.p);
			vtb783_note_presented_field(frame_index);
			if (w_out) *w_out = st.last_w;
			if (h_out) *h_out = st.last_h;
			if (png_path && png_path_cap) png_path[0] = '\0';
			return IJIM_RDP_BE_OK;
		}
		render_wait_idle();
		dpc_batch_flush();
		if (st.wsi_job_pending_note)
		{
			if (st.wsi_job_w && st.wsi_job_h)
			{
				st.last_w = st.wsi_job_w;
				st.last_h = st.wsi_job_h;
			}
			vtb783_note_presented_field(st.wsi_job_done_frame);
			st.wsi_job_pending_note = false;
		}
		if (!st.render_thr.joinable())
		{
			st.render_stop = false;
			st.render_thr = std::thread(render_worker_loop);
		}
		{
			std::lock_guard<std::mutex> lk(st.render_mtx);
			st.job_frame_index  = frame_index;
			st.job_opts         = opts;
			st.wsi_job_fpb_armed = fpb_sel.armed;
			st.wsi_job_fpb_p     = fpb_sel.p;
			st.wdi_job_weave_wsi = wdi_weave; /* [wdi791] paired-weave job flag */
			st.render_busy.store(true, std::memory_order_release);
		}
		st.render_cv.notify_one();
		if (st.last_w == 0u || st.last_h == 0u)
		{
			render_wait_idle();
			if (st.wsi_job_pending_note)
			{
				if (st.wsi_job_w && st.wsi_job_h)
				{
					st.last_w = st.wsi_job_w;
					st.last_h = st.wsi_job_h;
				}
				vtb783_note_presented_field(st.wsi_job_done_frame);
				st.wsi_job_pending_note = false;
			}
		}
		note_interactive_present();
		wdi791_note_presented(vi, fpb_sel.armed, fpb_sel.p, 0u, 0u,
		                      wdi802_serrate_eff); /* [wdi791][wdi802-tally] */
		if (w_out) *w_out = st.last_w;
		if (h_out) *h_out = st.last_h;
		if (png_path && png_path_cap) png_path[0] = '\0';
		return (st.last_w && st.last_h) ? IJIM_RDP_BE_OK : IJIM_RDP_BE_E_SINK;
	}
	if (st.fast_interactive && st.sink == SINK_PNG && g_fg553_gate != nullptr)
	{
		unsigned fw = st.last_w, fh = st.last_h;
		{
			P570Scope s_ss(p570_scansync);
			dpc_batch_flush();
			if (st.ready_valid)
			{
				fw = st.ready_w;
				fh = st.ready_h;
				st.last_w = fw;
				st.last_h = fh;
				ijim_rdp_be_gate_img_t gimg;
				gimg.frame_index = st.ready_frame;
				gimg.w           = st.ready_w;
				gimg.h           = st.ready_h;
				gimg.rgba        = st.ready_rgba.data();
				(void)g_fg553_gate(&gimg, g_fg553_gate_user);
				st.ready_valid = false;
			}
			if (should_coalesce_interactive_present())
			{
				/* [interlaceGateFix fix 2] advance pairing record for this
				 * skipped field (no tally bump). */
				wdi791_note_coalesced(vi, fpb_sel.armed, fpb_sel.p);
				if (w_out) *w_out = st.last_w;
				if (h_out) *h_out = st.last_h;
				if (png_path && png_path_cap) png_path[0] = '\0';
				return IJIM_RDP_BE_OK;
			}
			if (!st.render_thr.joinable())
			{
				st.render_stop = false;
				st.render_thr = std::thread(render_worker_loop);
			}
			{
				std::lock_guard<std::mutex> lk(st.render_mtx);
				st.job_frame_index = frame_index;
				st.job_opts        = opts;
				/* [fieldPresentBobFPB786] carry THIS field's bob anchor to the
				 * worker (Rung-2 plumbing of device-generated VI state already
				 * computed at this site; -1 => pass OFF for this job). */
				st.fpb_job_parity  = fpb_sel.armed ? fpb_sel.p : -1;
				st.wdi_job_weave_png = wdi_weave; /* [wdi791] paired-weave flag */
				st.render_busy.store(true, std::memory_order_release);
			}
			st.render_cv.notify_one();
			note_interactive_present();
			wdi791_note_presented(vi, fpb_sel.armed, fpb_sel.p, 0u, 0u,
			                      wdi802_serrate_eff); /* [wdi791][wdi802-tally] */
		}
		if (fw == 0u || fh == 0u)
		{
			render_wait_idle();
			if (st.ready_valid)
			{
				fw = st.ready_w;
				fh = st.ready_h;
				ijim_rdp_be_gate_img_t gimg;
				gimg.frame_index = st.ready_frame;
				gimg.w           = st.ready_w;
				gimg.h           = st.ready_h;
				gimg.rgba        = st.ready_rgba.data();
				(void)g_fg553_gate(&gimg, g_fg553_gate_user);
				st.ready_valid = false;
			}
			if (fw == 0u || fh == 0u)
				return IJIM_RDP_BE_E_SINK;
		}
		if (png_path && png_path_cap) png_path[0] = '\0';
		st.last_w = fw; st.last_h = fh;
		if (w_out) *w_out = fw;
		if (h_out) *h_out = fh;
		return IJIM_RDP_BE_OK;
	}
	/* [cl122] EFFECTIVE-serrate provenance computed ONCE from the ACTUAL struct
	 * we hand downstream. Upstream law video_interface.cpp@1cecd04:727 declares
	 *   serrate_eff = ((CONTROL & VI_CONTROL_SERRATE_BIT[bit6]) != 0) && !opts.upscale_deinterlacing
	 * and :731 shifts the base V-res by int(!serrate_eff). Shifting on the
	 * GUEST-ONLY bit6 (the pre-cl122 defect) over-predicts "->480"/"->576" in
	 * states where reality stays halved because our pinned member default
	 * upscale_deinterlacing==true (video_interface.hpp:64) forces serrate_eff=0.
	 * Pure helper vi_canvas_height_law.h + full truth-table unit test
	 * tests/test_vi_canvas_height_law.c. DISCLOSURE ONLY -- no option value or
	 * register is touched here. */
	const int cl_bit6 = (vi->control & RDP::VI_CONTROL_SERRATE_BIT) ? 1 : 0;
	const int cl_upscale = opts.upscale_deinterlacing ? 1 : 0;
	const int cl_eff_ser = ijim_vi_effective_serrate(cl_bit6, cl_upscale);
	const unsigned cl_base_res = pred.pal ? (unsigned)RDP::VI_V_RES_PAL
	                                      : (unsigned)RDP::VI_V_RES_NTSC;
	const int cl_canvas_h = (int)ijim_vi_nominal_scanout_height(cl_base_res,
	                                                            cl_eff_ser);
	{
		const unsigned aa_mode = (vi->control & RDP::VI_CONTROL_AA_MODE_MASK) >> 8;
		static const char *aa_names[4] = { "RESAMP_EXTRA_ALWAYS", "RESAMP_EXTRA",
		                                   "RESAMP_ONLY", "RESAMP_REPLICATE" };
		fprintf(stderr, "[sg116] VI_FILTERS=GUEST_FORWARDED(opts.vi.*=true hpp:68-73,"
		        " upscale_deinterlacing=%s (hpp:64 default true; serrateSG410 adoption"
		        " set false so serrate_eff==guest bit6); persist_frame_on_invalid_input="
		        "%s blend_previous_frame=%s crop_rect.enable=false downscale_"
		        "steps=0 export_scanout=false ==member defaults) "
		        "guest_CONTROL=0x%08X aa_mode=%u(%s) meta_aa_would_set=%d "
		        "meta_scale_would_set=%d serrate_bit=%d divot_bit=%d "
		        "gamma_dither_bit=%d dither_filter_bit=%d strip=NONE "
		        "host_overrides=%s(applied at cpp:1231,:1237-1238,:1246-1250)\n",
		        (opts.upscale_deinterlacing ? "true" : "false"),
		        /* [wra596 WR-F1] these two were HARD-CODED "false" literals
		         * before; with the leg-scoped posture switch able to set them
		         * true, a literal would become a lie on the witness stream.
		         * They now read the ACTUAL struct, which renders the exact
		         * same bytes ("false"/"false") in the default OFF state. */
		        (opts.persist_frame_on_invalid_input ? "true" : "false"),
		        (opts.blend_previous_frame ? "true" : "false"),
		        vi->control, aa_mode, aa_names[aa_mode & 3u],
		        (int)((aa_mode < RDP::VI_CONTROL_AA_MODE_RESAMP_ONLY_BIT) && opts.vi.aa),
		        (int)((aa_mode < RDP::VI_CONTROL_AA_MODE_RESAMP_REPLICATE_BIT) && opts.vi.scale),
		        (int)((vi->control & RDP::VI_CONTROL_SERRATE_BIT) != 0u),
		        (int)((vi->control & RDP::VI_CONTROL_DIVOT_ENABLE_BIT) != 0u),
		        (int)((vi->control & RDP::VI_CONTROL_GAMMA_DITHER_ENABLE_BIT) != 0u),
		        (int)((vi->control & RDP::VI_CONTROL_DITHER_FILTER_ENABLE_BIT) != 0u),
		        (opts.upscale_deinterlacing ? "NONE" : "SG410_UPSCALE_DEINT_OFF"));
		/* Canvas-size + scaling provenance labels [sg116]: nothing here chooses
		 * a branch -- both constants and the guest inputs that select between
		 * them are printed as-measured (master may move NTSC/PAL cadence under
		 * us via another lane; this line follows whatever the words say). */
		/* Canvas-size + scaling provenance labels [sg116]: nothing here chooses
		 * a branch -- both constants and the guest inputs that select between
		 * them are printed as-measured (master may move NTSC/PAL cadence under
		 * us via another lane; this line follows whatever the words say).
		 * [cl122] the shift term is now the upstream EFFECTIVE serrate with all
		 * three arithmetic inputs printed, so the "-> <v>" result is auditable
		 * and can never over-predict by assuming the guest bit alone decides. */
		fprintf(stderr, "[sg116] CANVAS_PROVENANCE w=UPSTREAM_CONST(VI_SCANOUT_WIDTH"
		        "=640)(rdp_common.hpp:383 via scale_stage cpp:730) h=(is_pal?"
		        "VI_V_RES_PAL=576:VI_V_RES_NTSC=480)>>int(!effective_serrate)"
		        "*scaling_factor -> %d (law=video_interface.cpp@1cecd04:727-732"
		        " [cl122]; inputs: CONTROL=0x%08X bit6=%d"
		        " opt.upscale_deinterlacing=%d effective_serrate=%d;"
		        " selection_inputs: guest VSync&0x3FF=%u is_pal=%d per cpp:197"
		        " threshold VI_V_SYNC_NTSC+25=%u) scaling_factor=HOST_DEFAULT(1)"
		        "(CommandProcessorFlags{} at arm + scanout_sync default arg "
		        "rdp_device.hpp:153 -- LABELLED host choice, never silently "
		        "chosen) png_encoding=HOST_CHOICE(RGBA8 comp=4 stbi_write_png)\n",
		        cl_canvas_h, vi->control, cl_bit6, cl_upscale, cl_eff_ser,
		        vi->v_sync & 0x3FFu, pred.pal, RDP::VI_V_SYNC_NTSC + 25);
		/* [cl122] Deliverable B -- SCANOUT_OPTIONS_DELTA DISCLOSURE. The immutable
		 * gold banks were produced by the ares headless harness whose presentation-
		 * policy defaults are documented at ares HEADLESS main.cpp:393
		 * (upscale_deinterlacing=false) and :465 (blend_previous_frame=true), plus
		 * ares n64/vulkan/vulkan.cpp:181-183 (persist_frame_on_invalid_input=true).
		 * OUR ScanoutOptions carries parallel-rdp's OWN pinned member defaults
		 * (video_interface.hpp@1cecd04 :64 upscale_deinterlacing=true, :59
		 * blend_previous_frame=false, :54 persist_frame_on_invalid_input=false).
		 * Decision D1 ruling: we DISCLOSE this delta on every emission and NEVER
		 * chase it -- altering renderer presentation policy toward the answer is
		 * tuning. The gold column below is DOCUMENTATION OF ANOTHER CODEBASE'S
		 * DEFAULTS (semantics quoted only); it feeds this print ONLY and applies
		 * to nothing. "ours" side reads THE ACTUAL STRUCT handed to
		 * CommandProcessor::scanout_sync below -- no hard-coded ours-values. */
		struct ClOptRow { const char *member; int ours; int gold_documented; };
		const ClOptRow cl_delta_rows[] = {
		    { "upscale_deinterlacing", opts.upscale_deinterlacing ? 1 : 0, 0 },
		    { "blend_previous_frame", opts.blend_previous_frame ? 1 : 0, 1 },
		    { "persist_frame_on_invalid_input",
		      opts.persist_frame_on_invalid_input ? 1 : 0, 1 },
		};
		char cl_delta[256]; size_t cl_pos = 0; unsigned cl_ndiff = 0;
		cl_delta[0] = '\0';
		for (size_t ri = 0;
		     ri < sizeof cl_delta_rows / sizeof cl_delta_rows[0]; ri++)
		{
			const ClOptRow &row = cl_delta_rows[ri];
			char seg[128];
			if (row.ours == row.gold_documented)
				continue;
			cl_ndiff++;
			snprintf(seg, sizeof seg, "%s%s:%s->%s", cl_pos ? "; " : "",
			         row.member, row.ours ? "true" : "false",
			         row.gold_documented ? "true" : "false");
			if (cl_pos + strlen(seg) + 16u >= sizeof cl_delta)
			{
				if (cl_pos + 14u < sizeof cl_delta)
					snprintf(cl_delta + cl_pos, sizeof cl_delta - cl_pos,
					         "%s(TRUNCATED)", cl_pos ? " " : "");
				break;
			}
			memcpy(cl_delta + cl_pos, seg, strlen(seg));
			cl_pos += strlen(seg);
			cl_delta[cl_pos] = '\0';
		}
		fprintf(stderr, "[cl122] SCANOUT_OPTIONS_DELTA vs GOLD_HARNESS{%s} "
		        "diff_members=%u/%zu derived_from=ACTUAL_STRUCT(RDP::"
		        "ScanoutOptions opts handed to CommandProcessor::scanout_sync in "
		        "scanout_common) gold_column=documentation-of-another-codebase-"
		        "defaults(ares HEADLESS main.cpp:393 upscale_deinterlacing=false,"
		        ":465 blend_previous_frame=true; ares n64/vulkan/vulkan.cpp:"
		        "181-183 persist_frame_on_invalid_input=true; SEMANTICS QUOTED "
		        "ONLY -- NOT applied here; option VALUES UNTOUCHED per decision "
		        "D1 disclose-dont-chase) host_policy_disclosed=yes\n",
		        cl_delta, cl_ndiff,
		        sizeof cl_delta_rows / sizeof cl_delta_rows[0]);
	}

	/* [sg116 concern#2] Origin<->written-region reconciliation. PURE
	 * OBSERVATION: compares the guest-latched ORIGIN's nominal sampling extent
	 * against caller-REPORTED written surfaces and prints the verdict. On a
	 * DISJOINT verdict we report and move on -- NEVER substitute, offset-poke,
	 * or re-anchor addresses to force an intersection (that would be
	 * host-authored geometry). Masking is the upstream FB addressing law
	 * (arm_common [R9]), applied identically to both sides of the comparison.
	 * Computed values are also stashed for the CANVAS_CONTENT sampler below. */
	const uint32_t sg_base = vi->origin_bytes & 0xFFFFFFu;
	const int sg_ps = (((vi->control & RDP::VI_CONTROL_TYPE_MASK) |
	                    RDP::VI_CONTROL_TYPE_RGBA5551_BIT) ==
	                   RDP::VI_CONTROL_TYPE_RGBA8888_BIT) ? 4 : 2; /* cpp:390 */
	int sg_rows = 0; const char *sg_basis = "none";
	const uint64_t sg_pitch =
	    (uint64_t)(vi->width_px ? vi->width_px : 0u) * (unsigned)sg_ps;
	uint64_t sg_extent = 0;
	bool sg_intersect = false;
	char sg_wbuf[256]; sg_wbuf[0] = '\0';
	{
		/* [cl122] shares the ONE effective-serrate canvas-height computation
		 * above (pre-cl122 this block re-derived it from the GUEST-ONLY bit6,
		 * the same over-prediction family member); fallback rows basis only. */
		const int sg_canvas_h = cl_canvas_h;
		if (pred.v_res > 0) { sg_rows = pred.v_res; sg_basis = "decoded_v_res"; }
		else                { sg_rows = sg_canvas_h;
		                      sg_basis = "canvas_height_constant_fallback"; }
		sg_extent = sg_pitch * (uint64_t)(sg_rows > 0 ? sg_rows : 0);
		char clamp_note[48]; clamp_note[0] = '\0';
		if (g_src_mem && ijim_mem_ready(g_src_mem) &&
		    (uint64_t)sg_base < g_src_mem->size &&
		    sg_extent > g_src_mem->size - (uint64_t)sg_base)
		{
			sg_extent = g_src_mem->size - (uint64_t)sg_base;
			snprintf(clamp_note, sizeof clamp_note, "%s", "(clamped_to_store_tail)");
		}
		bool hit_region = false, hit_point = false;
		for (const auto &r : st.sg_regions)
			if (r.pa_masked < (uint64_t)sg_base + sg_extent &&
			    (uint64_t)sg_base < (uint64_t)r.pa_masked + r.len_bytes)
				hit_region = true;
		for (uint32_t b : st.sg_written_bases)
			if (b >= sg_base && b < sg_base + (uint32_t)sg_extent)
				hit_point = true;
		sg_intersect = hit_region || hit_point;
		if (sg_intersect) g_sg_reconcile_hits++;
		size_t wpos = 0;
		for (uint32_t b : st.sg_written_bases)
			if (wpos + 12u < sizeof sg_wbuf)
				wpos += (size_t)snprintf(sg_wbuf + wpos, sizeof sg_wbuf - wpos,
				                         "%s0x%06X", wpos ? "," : "", b);
		fprintf(stderr, "[sg116] ORIGIN-RECONCILE frame=%u sampled=0x%06X"
		        "(masked from raw=0x%08X) ps=%d pitch_px=%u rows=%d(basis=%s)"
		        " extent=%lluB%s written_bases=[%s] candidate_regions_n=%zu "
		        "verdict=%s ever_intersected_this_process=%u law="
		        "OBSERVATION_ONLY(no-substitution no-offset-poke no-re-anchor;"
		        " mask=&0xFFFFFF per upstream FB addressing arm_common[R9])\n",
		        frame_index, sg_base, vi->origin_bytes, sg_ps, vi->width_px,
		        sg_rows, sg_basis, (unsigned long long)sg_extent, clamp_note,
		        sg_wbuf, st.sg_regions.size(),
		        (st.sg_written_bases.empty() && st.sg_regions.empty())
		            ? "NO-WRITTEN-BASIS-REPORTED"
		            : (sg_intersect ? "INTERSECT" : "DISJOINT"),
		        g_sg_reconcile_hits);
	}
#if defined(IJIM_SP140_SCANOUTPROV)
	/* [sp140-A] MEASURED-writer reconciliation of THE VERY WINDOW this frame is
	 * about to publish. The sg116 verdict above answers "does my sampled window
	 * touch a span the caller POINTED AT"; that is weaker than what every
	 * zero-content measurement actually needs, which is "how many bytes INSIDE
	 * my window did the device DEMONSTRABLY WRITE". If that number is zero, the
	 * artifact we are about to emit cannot tell 'nothing was rendered' from 'we
	 * looked at the other double-buffer', and CAPTURE_CLASS below names that
	 * refusal instead of letting a blank PNG masquerade as an absence proof.
	 * OBSERVATION ONLY: nothing computed here mutates an address, register,
	 * command or allocation; masking law identical on both sides (&0xFFFFFF). */
	const uint64_t sp_win_lo = sg_base;
	const uint64_t sp_win_hi = (uint64_t)sg_base + sg_extent;
	ijim_rdp_be_written_stats_t sp_st = {};
	bool sp_have_basis = false;
	if (st.sp_probe)
		sp_have_basis = (st.sp_probe(st.sp_probe_ctx, sp_win_lo, sp_win_hi,
		                             &sp_st) == 0);
	if (!sp_have_basis)
		memset(&sp_st, 0, sizeof sp_st);      /* refusal carries NO invented  */
	const unsigned long long sp_mbw =                 /* written bytes inside   */
		sp_have_basis ? sp_st.bytes_in_window : 0ull;
	const unsigned long long sp_ovl_spans =
		sp_have_basis ? sp_st.spans_touching_window : 0ull;
	if (sp_have_basis) g_sp_meas_basis_seen = true;
	const char *sp_verdict = !sp_have_basis
	    ? "NO-MEASURED-WRITTEN-BASIS"
	    : (sp_mbw ? "INTERSECT" : "DISJOINT");
	fprintf(stderr, "[sp140] RECONCILE_MEASURED frame=%u capture=%u"
	        " panel_current=%d(%s) sampled_origin=0x%06X(masked from raw=0x%08X)"
	        " sampled_window=[0x%llX,+0x%llX) ps=%d pitch_px=%u rows=%d(basis=%s)"
	        " device_written_bytes_whole_store=%llu"
	        " device_written_spans_whole_store=%llu"
	        " spans_touching_sampled_window=%llu bytes_in_sampled_window=%llu"
	        " overlap_verdict=%s ever_intersected_this_process=%u"
	        " written_query='%s' span_walk=EXHAUSTIVE_NO_CAP(per-query full-store"
	        " diff, nothing truncated) provenance='%s'"
	        " law=MEASURED-DIFF-OBSERVATION-ONLY(the caller's exhaustive pre-feed"
	        " vs timeline-synced post-feed byte-diff of this SAME bound RDRAM view"
	        " intersected with our own sampled window; no substitution,"
	        " no re-anchor, no fabricated FB content)\n",
	        frame_index, st.sp_capture_ordinal, st.sp_panel_current,
	        st.sp_panel_current == 1 ? "PANEL_CURRENT_LATCH"
	            : (st.sp_panel_current == 0 ? "ADDITIONAL_DISTINCT_ORIGIN"
	                                        : "UNLABELLED_BY_COMPOSITION_ROOT"),
	        sg_base, vi->origin_bytes,
	        (unsigned long long)sp_win_lo,
	        (unsigned long long)(sp_win_hi > sp_win_lo ? sp_win_hi - sp_win_lo : 0),
	        sg_ps, vi->width_px, sg_rows, sg_basis,
	        sp_st.total_changed_bytes, sp_st.total_spans, sp_ovl_spans, sp_mbw,
	        sp_verdict, g_sg_reconcile_hits,
	        st.sp_probe ? (st.sp_probe_prov.empty() ? "ANONYMOUS"
	                        : st.sp_probe_prov.c_str())
	                   : "NONE(installed by nobody -> every verdict undecided)",
	        st.sp_capture_prov.empty() ? "UNLABELLED" : st.sp_capture_prov.c_str());
	/* Consume-once provenance label: a later attempt whose caller said nothing
	 * must print UNLABELLED_BY_COMPOSITION_ROOT, never inherit this attempt's
	 * panel-current claim (stale-label false-provenance class). The values this
	 * attempt used live on in these locals for CAPTURE_CLASS below. */
	const unsigned sp_ord = st.sp_capture_ordinal;
	const int sp_pc = st.sp_panel_current;
	st.sp_capture_ordinal = 0;
	st.sp_panel_current = -1;
	st.sp_capture_prov.clear();
#if defined(IJIM_VI146_TIEDSCANOUT)
	/* [vi146-B] THE ORCHESTRATOR-MANDATED TICK-STAMP BINDING: one machine-
	 * readable row per capture attempt binding (frame ordinal, capture ordinal)
	 * to the guest tick of the VI latch event used for selection, plus sampled
	 * origin and reconcile overlap verdict. The tick arrives pre-derived from
	 * the SIMULATED scheduling clock by the composition root (committed witness
	 * frame * IJIM_TICKS_PER_VI_FRAME -- exactly the boundary law
	 * ijim_vi_advance() latches on); this file reads no host time anywhere. A
	 * negative tick prints UNKNOWN with the caller's verbatim reason instead of
	 * any plausible number. OBSERVATION ONLY: reaches emissions alone. */
	fprintf(stderr, "[vi146] LATCH-TICK frame=%u capture=%u %s"
	        " sampled_origin=0x%06X overlap_verdict=%s bytes_in_sampled_window=%llu"
	        " content_semantics=SUPERSET_OF_CONTENT_AT_LATCH(post-feed-replay:"
	        "KICKS-ring-carries-no-tick-stamps-rsp_exec/ijim_rspexec_dpc.c:36)"
	        " law=TICK-SOURCED-FROM-SCHEDULED-CLOCK-ONLY(no-host-wall-clock;"
	        "UNKNOWN-printed-as-named-refusal)\n",
	        frame_index, sp_ord,
	        (st.vi146_guest_tick >= 0ll)
	            ? (("guest_tick=" + std::to_string(st.vi146_guest_tick)
	                + "(source=" + (st.vi146_tick_source.empty()
	                                    ? "UNSPECIFIED" : st.vi146_tick_source)
	                + ")").c_str())
	            : (("guest_tick=UNKNOWN(reason="
	                + (st.vi146_tick_source.empty()
	                      ? "note-not-supplied-this-attempt"
	                      : st.vi146_tick_source)
	                + ")").c_str()),
	        sg_base, sp_verdict, sp_mbw);
	st.vi146_guest_tick = -1;
	st.vi146_tick_source.clear();
#endif
#endif

	if (st.sink == SINK_PNG)
	{
		std::vector<RDP::RGBA> colors;
		unsigned w = 0, h = 0;
		fprintf(stderr, "[cs37] VIWORDS frame=%u ctrl=0x%08X origin=0x%X width=%u vsync=0x%08X "
		        "hstart_raw=0x%08X(v%d) vstart_raw=0x%08X(v%d) xscale=0x%08X(v%d) "
		        "yscale=0x%08X(v%d) attest(c=%d o=%d w=%d vs=%d)\n",
		        frame_index, vi->control, vi->origin_bytes, vi->width_px, vi->v_sync,
		        vi->h_start_reg, vi->have_h_start, vi->v_start_reg, vi->have_v_start,
		        vi->x_scale_reg, vi->have_x_scale, vi->y_scale_reg, vi->have_y_scale,
		        vi->have_control, vi->have_origin, vi->have_width, vi->have_v_sync);
		{ P570Scope s_ss(p570_scansync);   /* [perf570] raster+VI-filter+readback */
		  gdither_seed_frame(frame_index); /* [gammaDitherFix] */
		  st.processor->scanout_sync(colors, w, h, opts); }
		/* [feedI] Device work for this frame is complete after scanout_sync;
		 * land FB/depth writes in the guest store BEFORE the canvas-content
		 * sampler below reads g_src_mem->phys, so it observes exactly what the
		 * guest CPU would now read (true BE bytes of the rendered words). */
		rd_view_out();
		/* [frc629-C1] FRAME RETIREMENT (lane frameRetirementCureFRC629): advance Granite's
		 * OWN frame-context ring ONCE PER DELIVERED FIELD so the uniform blocks this
		 * field's submits bound actually return. Delegated entirely to vendor code we
		 * already link -- RDP::CommandProcessor::begin_frame_context()
		 * (parallel-rdp/rdp_device.cpp:169: flush(); drain_command_ring(); then
		 * Vulkan::Device::next_frame_context()) -> device.cpp:2479 end_frame_nolock()
		 * pushes a fence covering this context's submits -> :2496 FrameContext::begin() on
		 * the reused slot waits its fences (:2738-2745) and recycles every ubo block it
		 * held via managers.ubo.recycle_block() (:2763). Before this line the PNG-sink path
		 * advanced the ring ZERO times per leg: the only such callers here live on the
		 * window branch below (st.wsi->begin_frame()/end_frame(), :4437/:4467), which
		 * SINK_PNG returns past at :4430-4433. Measured consequence (allocationTraceATR627,
		 * 204 fields): BufferPool free list permanently empty, EXACTLY ZERO free events,
		 * ~81.6 MiB/field of 256 KiB ubo-pool blocks pinned forever. PRESENTATION IS
		 * UNTOUCHED -- no swapchain acquire/present, no WSI frame begun (st.in_frame stays
		 * false); this is the same frontend entry point Ares drives once per frame
		 * (ares/n64/vulkan/vulkan.cpp:152). Placed AFTER rd_view_out() so guest FB/depth
		 * landing happens first and no word the guest CPU reads can be reordered;
		 * scanout_sync() has already waited its readback fence, so retirement adds no stall. */
		st.processor->begin_frame_context();
		/* [sg116 concern#1] CONTENT-BEARING ACCEPTANCE -------------------
		 * The historical acceptance test is colors.empty()||w==0||h==0 -- dims
		 * only, so an upstream cleared canvas would masquerade as a successful
		 * image once geometry commits (false-GREEN hazard G-VRES-BLACKCANVAS).
		 * We add an honest discriminator computed from data this adapter already
		 * has authority to read: the guest RDRAM region its own latched VI words
		 * point at, classified against caller-reported written surfaces.
		 * CHOICE ON REFUSAL: we still WRITE whatever artifact upstream produced
		 * (refusing to write hides diagnostic value) -- the content token rides
		 * beside images_produced everywhere so absence-of-content can never be
		 * read as success alone. Frame-boundary law stands verbatim: no
		 * framebuffer swap has ever occurred and no rendered frame may be
		 * claimed until pixel evidence exists. */
		{
			static uint32_t cnt[65536];   /* exact 16bpp histogram bins      */
			std::string tok;
			bool have_basis = !st.sg_written_bases.empty() ||
			                  !st.sg_regions.empty();
			bool sampled_ok = false, all_zero = true;
			unsigned long long px_total = 0, nz_px = 0, distinct = 0;
			uint32_t dom_v = 0; unsigned long long dom_c = 0;
			if (!g_src_mem || !ijim_mem_ready(g_src_mem))
				tok = "CANVAS_CONTENT_BLANK(rdram_source_not_bound)";
			else if ((uint64_t)sg_base >= g_src_mem->size)
			{
				char b[96];
				snprintf(b, sizeof b,
				         "CANVAS_CONTENT_BLANK(origin_outside_store_class"
				         "(base=0x%06X,size=0x%llX))", sg_base,
				         (unsigned long long)g_src_mem->size);
				tok = b;
			}
			else if (sg_pitch == 0u || sg_extent == 0u)
				tok = "CANVAS_CONTENT_BLANK(no_sample_basis_width_or_rows_zero)";
			else if (sg_ps != 2)
				tok = "NOT_APPLICABLE(pixel_size_4_histogram_sketch_unimplemented"
				      "_never_observed_on_this_route)";
			else
			{
				uint64_t bytes = sg_extent;
				const uint64_t room = g_src_mem->size - (uint64_t)sg_base;
				if (bytes > room) bytes = room;
				bytes -= bytes % 2u;
				memset(cnt, 0, sizeof cnt);
				const uint8_t *p = g_src_mem->phys;
				for (uint64_t i = 0; i < bytes; i += 2u)
				{
					uint16_t hw = 0u;
					memcpy(&hw, p + ((sg_base + i) ^ 2u), 2u);
					cnt[hw]++;
				}
				sampled_ok = true;
				px_total = bytes / 2u;
				for (unsigned v = 0; v < 65536u; v++)
				{
					if (!cnt[v]) continue;
					distinct++;
					if (v) { nz_px += cnt[v]; }
					else   { /* zero bin counted below via all_zero */ }
					if (!dom_c || cnt[v] > dom_c ||
					    (cnt[v] == dom_c && v < dom_v))
						{ dom_v = v; dom_c = cnt[v]; }
				}
				all_zero = (nz_px == 0ull);
			}
			if (sampled_ok)
				fprintf(stderr, "[sg116] SAMPLED_REGION_HIST frame=%u base=0x%06X "
				        "halfwords=%llu nonzero_hw=%llu distinct_values=%llu "
				        "dominant=0x%04X x%llu store_ptr=%p size=0x%llX "
				        "(exact full-region histogram over the sampled nominal "
				        "region of the bound RDRAM view)\n",
				        frame_index, sg_base, px_total, nz_px, distinct,
				        dom_v, dom_c, (void *)(g_src_mem ? g_src_mem->phys : nullptr),
				        g_src_mem ? (unsigned long long)g_src_mem->size : 0ull);
			if (tok.empty())
			{
				char b[320];
				if (!have_basis)
					tok = "NOT_APPLICABLE(no_written_basis_reported)";
				else if (!sg_intersect)
				{
					snprintf(b, sizeof b,
					         "SAMPLED_ORIGIN_NOT_WRITTEN(sampled=0x%06X,"
					         "written_bases=[%s])", sg_base, sg_wbuf);
					tok = b;
					if (all_zero)
						tok += "+CANVAS_CONTENT_BLANK(sampled_region_all_zero)";
				}
				else if (all_zero)
					tok = "CANVAS_CONTENT_BLANK(written_base_reads_all_zero)"
					      "+CONTENT_CLASS=ZERO_FILLED_NOT_GAME_ART";
				else if (distinct == 1ull)
				{
					snprintf(b, sizeof b,
					         "CANVAS_CONTENT=WRITTEN_REGION_SAMPLED(1/%llu "
					         "distinct/total)+CONTENT_CLASS=CLEAR_FILL_NOT_GAME_ART"
					         "(uniform_value=0x%04X,count=%llu)",
					         px_total, dom_v, dom_c);
					tok = b;
				}
				else
				{
					snprintf(b, sizeof b,
					         "CANVAS_CONTENT=WRITTEN_REGION_SAMPLED(%llu/%llu "
					         "distinct/total)+CONTENT_CLASS=MIXED_UNKNOWN_CONTENT"
					         "(distinct=%llu) -- NOT certifiable as game art by "
					         "this discriminator either",
					         distinct, px_total, distinct);
					tok = b;
				}
			}
#if defined(IJIM_SP140_SCANOUTPROV)
			/* [sp140-B] DECISIVE per-capture class: the exact histogram over the
			 * sampled window COMBINED WITH the measured written bytes inside that
			 * same window. Three outcomes are distinguishable and are named so a
			 * downstream scorer never has to guess:
			 *   FALSE_NULL_RISK_SAMPLED_WINDOW_UNWRITTEN -> mis-sampling hazard;
			 *       this PNG proves NOTHING about absence.
			 *   ABSENCE_ATTRIBUTABLE_NOT_MISSAMPLING     -> the device wrote here
			 *       and it reads all-zero/uniform-fill: nothing was rendered INTO
			 *       the buffer we looked at (a real negative result).
			 *   CONTENT_CANDIDATE_ROUTE_TO_PIXEL_ADMISSION-> non-uniform content
			 *       inside a demonstrably written window: run pixel_admission.py.
			 * Appended to sg_content_token so it rides every existing consumer
			 * ([of92] FRAME / FEED-DONE lines) without retiring any sg116 token. */
			char sp_ctok[224]; sp_ctok[0] = '\0';
			const int sp_hist = sampled_ok ? 1 : 0;
			if (!sp_have_basis)
				snprintf(sp_ctok, sizeof sp_ctok, "%s",
				         "SP140_UNDECIDED(no_measured_written_basis_reported)");
			else if (sp_mbw == 0ull)
				snprintf(sp_ctok, sizeof sp_ctok,
				         "FALSE_NULL_RISK_SAMPLED_WINDOW_UNWRITTEN(measuredbasis_"
				         "store_spans=%llu store_written=%lluB wrote_0B_of_window_"
				         "%lluB_at_0x%06X; THIS_PNG_SUPPORTS_NO_ABSENCE_CLAIM)",
				         sp_st.total_spans, sp_st.total_changed_bytes,
				         (unsigned long long)(sp_win_hi > sp_win_lo
				                                 ? sp_win_hi - sp_win_lo : 0),
				         sg_base);
			else if (!sampled_ok)
				snprintf(sp_ctok, sizeof sp_ctok,
				         "SP140_PARTIAL(window_written_%llubut_histogram_refused)",
				         sp_mbw);
			else if (all_zero)
				snprintf(sp_ctok, sizeof sp_ctok,
				         "ABSENCE_ATTRIBUTABLE_NOT_MISSAMPLING(written=%lluB"
				         " reads_all_zero halfwords=%llu)",
				         sp_mbw, px_total);
			else if (distinct == 1ull)
				snprintf(sp_ctok, sizeof sp_ctok,
				         "ABSENCE_ATTRIBUTABLE_NOT_MISSAMPLING(written=%lluB"
				         " uniform_fill_only distinct=1 dominant=0x%04X x%llu"
				         " halfwords=%llu)",
				         sp_mbw, dom_v, dom_c, px_total);
			else
				snprintf(sp_ctok, sizeof sp_ctok,
				         "CONTENT_CANDIDATE_ROUTE_TO_PIXEL_ADMISSION(written=%lluB"
				         " distinct=%llu/%llu_halfwords)",
				         sp_mbw, distinct, px_total);
			tok += "+";
			tok += sp_ctok;
#endif
			st.sg_content_token = tok;
			fprintf(stderr, "[sg116] CANVAS-CONTENT frame=%u %s images_produced"
			        "_semantics_unchanged(read_alongside_only) law=absence-of-"
			        "content-cannot-masquerade-as-success\n", frame_index,
			        st.sg_content_token.c_str());
#if defined(IJIM_SP140_SCANOUTPROV)
			{
				SpCaptureRec rec = {};
				rec.origin = sg_base;
				rec.win_lo = sp_win_lo; rec.win_hi = sp_win_hi;
				rec.meas_bytes_in_window = sp_mbw;
				rec.hw_total = px_total; rec.hw_nonzero = nz_px;
				rec.distinct = distinct; rec.have_hist = sp_hist;
				rec.panel_current = sp_pc;
				g_sp_captures.push_back(rec);
				fprintf(stderr, "[sp140] CAPTURE_CLASS frame=%u capture=%u"
				        " panel_current=%d sampled_origin=0x%06X window=[0x%llX,"
				        "+0x%llX) bytes_in_sampled_window=%llu overlapping_spans=%llu"
				        " halfwords=%llu nonzero_halfwords=%llu distinct_values=%llu"
				        " histogram_complete=%s class=%s ledger_total=%zu"
				        " law=written-and-uniform-is-absence-not-blindness;"
				        "unwritten-window-is-blindness-not-absence\n",
				        frame_index, sp_ord, sp_pc,
				        sg_base, (unsigned long long)rec.win_lo,
				        (unsigned long long)(rec.win_hi > rec.win_lo
				                               ? rec.win_hi - rec.win_lo : 0),
				        sp_mbw, sp_ovl_spans, px_total, nz_px, distinct,
				        sampled_ok ? "YES(exact)" : "NO(sampler-refused)", sp_ctok,
				        g_sp_captures.size());
#if defined(IJIM_RHS148_RETENTION)
				/* [rh148] Adjacent retention disclosure: which store this
				 * row's SAMPLED WINDOW was selected from, saturated or not.
				 * Existing CAPTURE_CLASS contract bytes untouched; refusal
				 * information rides the named companion line. */
				fprintf(stderr, "[ringHoldS148] SELECTION_BASIS frame=%u"
				        " capture=%u basis='%s'\n",
				        frame_index, sp_ord,
				        g_rh148_selection_basis ? g_rh148_selection_basis
				            : "UNNAMED(composition_root_installed_no_basis;"
				              "selection_store_state_UNKNOWN_refuse_absence_"
				              "claims_from_this_row)");
#endif
			}
#endif
		}
		if (colors.empty() || w == 0u || h == 0u)
		{
			/* [sg116] Stage-attributed named refusal. Distinct stage classes
			 * so a post-pump-repair FIRST-RUN failure can never print like
			 * today's degenerate-latch refusal (false-RED hazard L-A):
			 *   <predicted gate name>  upstream geometry gate fired exactly as
			 *                          our VERBATIM-word mirror predicted
			 *   DOWNSTREAM_STAGE_EXEC  ALL_PREDICT_PASS yet upstream still
			 *                          returned empty -> vram_fetch/aa_fetch/
			 *                          divot/scale territory (first exercise
			 *                          post-fix); NOT the latch refusal
			 * Attribution is a NOTE refinement only: rc stays E_SINK and
			 * upstream's response remains the authority. */
			const bool predicted_refusal =
				std::string(pred.gate) != "ALL_PREDICT_PASS";
			char buf[256];
			snprintf(buf, sizeof buf,
			         "SG116_SCANOUT_EMPTY_ATTRIBUTED=%s(predicted h_res=%d "
			         "h_start=%d v_res=%d offset_zero=%d blank_type=%d)",
			         predicted_refusal ? pred.gate : "DOWNSTREAM_STAGE_EXEC",
			         pred.h_res, pred.h_start, pred.v_res, pred.offset_zero,
			         pred.blank_type);
			fprintf(stderr, "[sg116] SCANOUT-EMPTY frame=%u %s\n",
			        frame_index, buf);
			st.note = std::string("VideoInterface::scanout returned empty image ")
			          + buf + " [cs37: registers were installed "
			          "VERBATIM-as-proven; this is upstream geometry response, "
			          "not an adapter substitution; pre-decode mirror cites "
			          "video_interface.cpp@1cecd04]";
			return IJIM_RDP_BE_E_SINK;
		}
		char path[600];
		int need = snprintf(path, sizeof path, "%s/%s_%03u.png", st.png_dir,
		                    st.name_prefix, frame_index);
		if (need < 0 || static_cast<size_t>(need) >= sizeof path)
		{
			/* [sg116] path-truncation class: refuse loudly instead of silently
			 * retargeting to a clipped path (silent-failure family). */
			st.note = "SG116_ARTIFACT_PATH_TRUNCATED(refused: frames_dir+prefix+"
			          "index exceed char[600]; no file written)";
			fprintf(stderr, "[sg116] PATH-TRUNCATE frame=%u dir_len=%zu wanted=%d "
			        "cap=%zu refusal=ARTIFACT_PATH_TRUNCATED\n",
			        frame_index, strlen(st.png_dir), need, sizeof path);
			return IJIM_RDP_BE_E_SINK;
		}
		/* [fieldPresentBobFPB786] serrate-mode fill on the readback buffer BEFORE
		 * every downstream consumer (FG553 gate census, stbi PNG encode): absent-
		 * parity rows become [weaveDeinterlaceDefaultWDI791] the PRIOR presented
		 * field's real content at the same row when paired (WEAVE, shipped
		 * default), else bitwise duplicates of their same-block fresh-parity
		 * neighbor (bob). CPU twins of the WSI-side programs; law headers
		 * wdi791_weave_law.h + fpb786_bob_law.h + unit tests. Non-serrate/
		 * unattested frames never enter here: progressive artifacts stay
		 * BIT-IDENTICAL. */
		if (fpb_sel.armed && !colors.empty() && (h == 480u || h == 576u))
		{
			bool wdi_png_wove = false;
			std::vector<uint8_t> cur_snapshot;
			if (wdi_weave && g_wdi_png_prev.size() == (size_t)w * h * 4u &&
			    g_wdi_png_prev_w == w && g_wdi_png_prev_h == h)
			{
				/* [wsiFieldPhaseAlignmentFPW805] Snapshot the RAW field before
				 * the phase-corrected weave; the snapshot is the retained prior
				 * (its fresh rows sit at THIS field's fresh parity). */
				const uint8_t *cd0 = reinterpret_cast<const uint8_t *>(colors.data());
				cur_snapshot.assign(cd0, cd0 + (size_t)w * h * 4u);
				wdi791_apply_cpu_weave(
				    reinterpret_cast<uint8_t *>(colors.data()),
				    g_wdi_png_prev.data(), cur_snapshot.data(), w, h, fpb_sel.p);
				wdi_png_wove = true;
			}
			else
			{
				fpb786_apply_cpu(reinterpret_cast<uint8_t *>(colors.data()),
				                 w, h, fpb_sel.p);
				if (wdi_mode == WDI791_MODE_WEAVE)
					g_wdi791_fallback_bob.fetch_add(1, std::memory_order_relaxed);
			}
			/* [wdi791] Hold THIS field for the next pairing. With the phase-
			 * corrected weave we hold the RAW snapshot (pre-weave); on the bob
			 * path the fill only touches absent rows so the buffer itself is
			 * already the right hold. */
			if (wdi_png_wove)
				g_wdi_png_prev = std::move(cur_snapshot);
			else
			{
				const uint8_t *cd = reinterpret_cast<const uint8_t *>(colors.data());
				g_wdi_png_prev.assign(cd, cd + (size_t)w * h * 4u);
			}
			g_wdi_png_prev_w = w; g_wdi_png_prev_h = h;
			if (!st.fast_interactive)
			{
				if (wdi_png_wove)
					fprintf(stderr, "[wdi791] WEAVE-PNG frame=%u dims=%ux%u "
					        "fresh_parity=%d prior_field_rows=%u pairing="
					        "prev(parity=%d origin=0x%06X control=0x%08X width=%u) "
					        "law=owner_directive_2026-12-03(weave_default)+ares_"
					        "vulkan.cpp:181 NOT_GAME_CONTENT\n",
					        frame_index, w, h, fpb_sel.p, h / 2u,
					        g_wdi_prev.valid ? g_wdi_prev.parity : -1,
					        g_wdi_prev.valid ? g_wdi_prev.origin : 0u,
					        g_wdi_prev.valid ? g_wdi_prev.control : 0u,
					        g_wdi_prev.valid ? g_wdi_prev.width : 0u);
				else
					fprintf(stderr, "[fpb786] BOB-PNG frame=%u dims=%ux%u "
					        "fresh_parity=%d dup_rows=%u anchor=VI_word4.bit0=%u "
					        "law=video_interface.cpp@1cecd04:184,:857-858+shaders/"
					        "vi_scale.frag:98-100 NOT_GAME_CONTENT%s\n",
					        frame_index, w, h, fpb_sel.p, h / 2u,
					        vi->v_current_line_reg & 1u,
					        (wdi_mode == WDI791_MODE_WEAVE)
					            ? " [wdi791 note=unpaired-fallback-bob]" : "");
			}
		}
		else if (!fpb_sel.armed && !g_wdi_png_prev.empty())
		{
			g_wdi_png_prev.clear();       /* progressive field: chain broken   */
			g_wdi_png_prev_w = g_wdi_png_prev_h = 0;
		}
		/* [wsiDeintArmingAutopsyCureWDA802] Was: called ONLY `if
		 * (fpb_sel.armed)` — unarmed presents here never cleared the pairing
		 * record, deviating from this function's own documented law ("Progres-
		 * sive/unarmed presents clear validity", matching the WSI-tail site
		 * below) and blinding the exit tally to CPU-path passthroughs. Now
		 * unconditional; note_presented(armed=0) only clears g_wdi_prev. */
		wdi791_note_presented(vi, fpb_sel.armed, fpb_sel.p, w, h,
		                      wdi802_serrate_eff); /* [wdi791][wdi802-tally] */
		/* [frameGateFG553 FG3] Consult the consumer-registered pre-encode
		 * gate BEFORE any encode cost is paid (this is where tonight's
		 * ~4.5k-field PNG spend committed). Skip path: no encode, no file,
		 * no FILENAME-PROVENANCE line (it proves a path that exists), EMPTY
		 * caller echo, loud [fg553] GATE-SKIP stderr token, dims still
		 * reported, rc stays OK — the frame WAS scanned out; only its
		 * artifact is gated, and the gate's own census (ijim_fieldcap.c)
		 * carries the statistical evidence for the skipped pixels. */
		if (g_fg553_gate != nullptr)
		{
			ijim_rdp_be_gate_img_t gimg;
			gimg.frame_index = frame_index;
			gimg.w           = w;
			gimg.h           = h;
			gimg.rgba        = reinterpret_cast<const uint8_t *>(colors.data());
			const int gsv = g_fg553_gate(&gimg, g_fg553_gate_user);
			if (gsv != 1)
			{
				if (png_path && png_path_cap)
					png_path[0] = '\0';   /* gated: caller sees NO artifact */
				st.last_w = w; st.last_h = h;
				if (w_out) *w_out = w;
				if (h_out) *h_out = h;
				fprintf(stderr, "[fg553] GATE-SKIP frame=%u dims=%ux%u "
				        "pixel_encode=SKIPPED evidence=CENSUS(fieldcap) "
				        "law=pre-encode-gate;legacy-writer=gate-unregistered\n",
				        frame_index, w, h);
				return IJIM_RDP_BE_OK;
			}
		}
		if (png_path && png_path_cap)
		{
			int echo = snprintf(png_path, png_path_cap, "%s", path);
			if (echo < 0 || static_cast<unsigned>(echo) >= png_path_cap)
				/* artifact WAS written; only the caller-visible echo clipped. */
				fprintf(stderr, "[sg116] PATH-TRUNCATE frame=%u target=caller_echo_buf "
				        "wanted=%d cap=%u note=CALLER_ECHO_TRUNCATED(artifact_ok)\n",
				        frame_index, echo, png_path_cap);
		}
		fprintf(stderr, "[sg116] FILENAME-PROVENANCE frame=%u path='%s' "
		        "prefix='%s' origin=%s\n", frame_index, path, st.name_prefix,
		        st.name_provenance.empty() ? "SMOKE_DEFAULT(legacy rl21smoke "
		                                    "constant; tool-integration only)"
		                                   : st.name_provenance.c_str());
		if (!stbi_write_png(path, int(w), int(h), 4, colors.data(), int(w) * 4))
		{
			/* [sg116] encoder-failure class: previously E_SINK with an EMPTY
			 * note (semi-silent). errno here is best-effort: it reflects the
			 * first libc failure visible in this process after the call. */
			st.note = std::string("SG116_ENCODER_FAIL(stbi_write_png rc=0; ")
			          + "path='" + path + "' dims=" + std::to_string(w) + "x"
			          + std::to_string(h) + " comp=4 errno="
			          + std::to_string(errno) + "(" + strerror(errno) + "); "
			          + "check dir existence/ENOSPC before blaming geometry)";
			fprintf(stderr, "[sg116] ENCODER-FAIL frame=%u path='%s' %ux%u "
			        "errno=%d(%s)\n", frame_index, path, w, h, errno,
			        strerror(errno));
			return IJIM_RDP_BE_E_SINK;
		}
		st.last_w = w; st.last_h = h;
		if (w_out) *w_out = w;
		if (h_out) *h_out = h;
		return IJIM_RDP_BE_OK;
	}

	/* WSI: present upstream's blit of the filtered scanout image. */
	sbp806_note_vi_feed(frame_index); /* [statusBarPresentSBP806] VI/S feed note */
	st.wsi->begin_frame();
	st.in_frame = true;
	gdither_seed_frame(frame_index); /* [gammaDitherFix] */
	Vulkan::ImageHandle image = st.processor->scanout(opts);

	Vulkan::ResourceLayout vertex_layout = {};
	Vulkan::ResourceLayout fragment_layout = {};
	fragment_layout.output_mask = 1 << 0;
	fragment_layout.sets[0].sampled_image_mask = 1 << 0;
	/* [fieldPresentBobFPB786] variant selection as the fast-interactive WSI
	 * branch above; [weaveDeinterlaceDefaultWDI791] WEAVE-first: paired +
	 * dims-matched hold => weave blob (prior field bound at binding 1),
	 * else bob blob, else untouched passthrough. */
	const uint32_t *fs_tail = fragment_spirv;
	size_t fs_tail_sz = sizeof(fragment_spirv);
	bool fpb_wsi_bob = false;
	bool wdi_wsi_weave = false;
	unsigned fpb_wsi_h = 0;
	if (image && fpb_sel.armed)
	{
		size_t bsz = 0;
		const uint32_t *blob = nullptr;
		if (wdi_weave && g_wdi_tail_prev &&
		    g_wdi_tail_prev->get_height() == image->get_height() &&
		    g_wdi_tail_prev->get_width() == image->get_width())
		{
			blob = wdi791_weave_frag_blob(image->get_height(), fpb_sel.p, &bsz);
			if (blob != nullptr)
			{
				fragment_layout.sets[0].sampled_image_mask |= 1 << 1;
				wdi_wsi_weave = true;
			}
		}
		if (!wdi_wsi_weave)
			blob = fpb786_frag_blob(image->get_height(), fpb_sel.p, &bsz);
		if (blob != nullptr)
		{
			fs_tail = blob;
			fs_tail_sz = bsz;
			fpb_wsi_h = image->get_height();
			if (wdi_wsi_weave)
			{
				g_wdi791_weave_frames.fetch_add(1, std::memory_order_relaxed);
				g_wdi791_weave_rows.fetch_add(fpb_wsi_h / 2u,
				                              std::memory_order_relaxed);
			}
			else
			{
				fpb_wsi_bob = true;
				g_fpb786_frames.fetch_add(1, std::memory_order_relaxed);
				g_fpb786_rows.fetch_add(fpb_wsi_h / 2u, std::memory_order_relaxed);
				/* [interlaceGateFix fix 5] fallback witness (cf. sync-PNG
				 * site): bob drawn while weave posture selected. */
				if (wdi_mode == WDI791_MODE_WEAVE)
					g_wdi791_fallback_bob.fetch_add(1, std::memory_order_relaxed);
			}
		}
	}
	auto *program = st.wsi->get_device().request_program(
			vertex_spirv, sizeof(vertex_spirv), fs_tail, fs_tail_sz,
			&vertex_layout, &fragment_layout);

	/* [ownerUiRegressionFixOUR832] same DISJOINT-BAND layout law as the
	 * fast-interactive WSI branch: compose the chrome rasters outside any
	 * render pass, derive every band rect from ijim_layout_compute, letterbox
	 * fit the game into its inset band. The tail path serves the owner's
	 * posture only when fast_interactive was never set; the menu band rides
	 * the same law so draw geometry and hit-test geometry never diverge on
	 * ANY WSI path. */
	VkViewport sband_t = {};
	bool sbp_t_on = false;
	VkViewport menu_vp_t = {};
	bool menu_t_on = false;
	ijim_window_layout lay_t = ijim_layout_compute(0u, 0u, 0u, 0u, 0u);
	if (st.platform && st.platform->is_external_ui())
	{
		const unsigned sw = st.platform->get_surface_width();
		const unsigned sh = st.platform->get_surface_height();
		unsigned top_px = 0u, bot_px = 0u;
		st.platform->get_ext_ui_insets(&top_px, &bot_px);
		lay_t = ijim_layout_compute(sw, sh, top_px, 0u, bot_px);
	}
	else if (st.platform)
	{
		const unsigned sw = st.platform->get_surface_width();
		const unsigned sh = st.platform->get_surface_height();
		unsigned bar_px = 0u, drop_px = 0u, strip_px = 0u;
		if (g_sbp806_active == 1)
		{
			sbp806_compose_if_due(st.wsi->get_device(), sw,
			                      g_sbp806_strip_px, sw, sh);
			strip_px = g_sbp806_strip_px;
		}
		if (g_menu_active == 1)
		{
			const unsigned oh = menu_compose_overlay(
				st.wsi->get_device(), sw, sh);
			if (oh > 0u && g_menu_overlay_img && g_menu_overlay_w == sw)
			{
				bar_px = IJIM_MENU_BAR_H;
				drop_px = oh - IJIM_MENU_BAR_H;
				our832_menu_refusal_witness(nullptr, sw, sh, bar_px, drop_px);
			}
			else
			{
				our832_menu_refusal_witness(
				    oh == 0u ? "compose-degenerate(oh>sh)"
				    : !g_menu_overlay_img ? "no-overlay-image"
				    : "overlay-width-mismatch",
				    sw, sh, 0u, 0u);
			}
		}
		lay_t = ijim_layout_compute(sw, sh, bar_px, drop_px, strip_px);
		if (!lay_t.valid && (g_menu_active == 1 || g_sbp806_active == 1))
		{
			our832_menu_refusal_witness(
			    "layout-degenerate(chrome bows out)", sw, sh, bar_px, drop_px);
			our832_strip_refusal_witness(
			    "layout-degenerate(chrome bows out)", sw, sh, strip_px);
		}
		if (lay_t.valid)
		{
			if (bar_px > 0u)
			{
				menu_vp_t.x = 0.f;
				menu_vp_t.y = 0.f;
				menu_vp_t.width = (float)sw;
				menu_vp_t.height = (float)(lay_t.bar.h + lay_t.drop.h);
				menu_vp_t.minDepth = 0.f;
				menu_vp_t.maxDepth = 1.f;
				menu_t_on = true;
			}
			if (strip_px > 0u)
			{
				sband_t.x = 0.f;
				sband_t.y = (float)lay_t.strip.y;
				sband_t.width = (float)sw;
				sband_t.height = (float)lay_t.strip.h;
				sband_t.minDepth = 0.f;
				sband_t.maxDepth = 1.f;
				sbp_t_on = true;
			}
		}
	}
	auto &vkdev_t = st.wsi->get_device();
	auto cmd = vkdev_t.request_command_buffer();
	auto rp = vkdev_t.get_swapchain_render_pass(Vulkan::SwapchainRenderPass::ColorOnly);
	ijim_rdp_be_ext_vk_t ext_vk_t = {};
	const bool ext_ui_t = st.platform && st.platform->is_external_ui();
	if (ext_ui_t)
	{
		const auto &qi = vkdev_t.get_queue_info();
		ext_vk_t.vk_instance         = reinterpret_cast<void *>(vkdev_t.get_instance());
		ext_vk_t.vk_phys_dev         = reinterpret_cast<void *>(vkdev_t.get_physical_device());
		ext_vk_t.vk_device           = reinterpret_cast<void *>(vkdev_t.get_device());
		ext_vk_t.vk_queue            = reinterpret_cast<void *>(qi.queues[Vulkan::QUEUE_INDEX_GRAPHICS]);
		ext_vk_t.queue_family        = qi.family_indices[Vulkan::QUEUE_INDEX_GRAPHICS];
		ext_vk_t.swapchain_vk_format = static_cast<uint32_t>(vkdev_t.get_swapchain_view().get_format());
		ext_vk_t.vk_cmd              = reinterpret_cast<void *>(cmd->get_command_buffer());
		ext_vk_t.min_image_count     = 2u;
		ext_vk_t.image_count         = 3u;
		ext_vk_t.fb_w                = st.platform->get_surface_width();
		ext_vk_t.fb_h                = st.platform->get_surface_height();
		st.platform->ext_pre_render_ui_vk(ext_vk_t);
	}
	cmd->begin_render_pass(rp);
	VkViewport vp = cmd->get_viewport();
	if (ext_ui_t && vp.width > 0.f && vp.height > 0.f)
	{
		unsigned top_px = 0u, bot_px = 0u;
		st.platform->get_ext_ui_insets(&top_px, &bot_px);
		lay_t = ijim_layout_compute((unsigned)vp.width,
		                            (unsigned)vp.height,
		                            top_px, 0u, bot_px);
	}
	/* game band from the law; disagreeing driver clamp bows ALL chrome out */
	VkViewport gvp_t = vp;
	if (lay_t.valid &&
	    (float)lay_t.game.y >= vp.y - 0.5f &&
	    (float)(lay_t.game.y + (int)lay_t.game.h) <= vp.y + vp.height + 0.5f)
	{
		gvp_t.x = 0.f;
		gvp_t.y = (float)lay_t.game.y;
		gvp_t.width = vp.width;
		gvp_t.height = (float)lay_t.game.h;
	}
	else
	{
		lay_t.valid = 0u;
		menu_t_on = false;
		sbp_t_on = false;
	}
	cmd->set_program(program);
	cmd->set_opaque_state();
	cmd->set_depth_test(false, false);
	cmd->set_cull_mode(VK_CULL_MODE_NONE);
	if (image)
	{
		const bool deint_blob_on_t = (fs_tail != fragment_spirv);
		int fx = 0, fy = 0;
		unsigned fw = 0, fh = 0;
		VkViewport bvp = gvp_t;
		if (ijim_layout_fit((unsigned)gvp_t.width, (unsigned)gvp_t.height,
		                    image->get_width(), image->get_height(),
		                    &fx, &fy, &fw, &fh))
		{
			bvp.x = gvp_t.x + (float)fx;
			bvp.y = gvp_t.y + (float)fy;
			bvp.width = (float)fw;
			bvp.height = (float)fh;
		}
		const auto gsampler =
		    ijim_layout_need_nearest(deint_blob_on_t, fw, fh,
		                             image->get_width(), image->get_height())
		    ? Vulkan::StockSampler::NearestClamp
		    : Vulkan::StockSampler::LinearClamp;
		cmd->set_texture(0, 0, image->get_view(), gsampler);
		if (wdi_wsi_weave)   /* [wdi791] prior-field temporal partner */
			cmd->set_texture(0, 1, g_wdi_tail_prev->get_view(), gsampler);
		cmd->set_viewport(bvp);
		cmd->draw(3);
		st.last_w = image->get_width();
		st.last_h = image->get_height();
	}
	/* [statusBarPresentSBP806] present classification off the SELECTED program */
	sbp806_note_deint(!image || !fpb_sel.armed ? SBP806_DEINT_PROG
	                  : wdi_wsi_weave          ? SBP806_DEINT_WEAVE
	                  : fs_tail != fragment_spirv ? SBP806_DEINT_BOB
	                                             : SBP806_DEINT_RAW);
	if (sbp_t_on && g_sbp806_band_img)
	{
		Vulkan::ResourceLayout slay = {};
		slay.output_mask = 1 << 0;
		slay.sets[0].sampled_image_mask = 1 << 0;
		auto *sprog = st.wsi->get_device().request_program(
				vertex_spirv, sizeof(vertex_spirv),
				fragment_spirv, sizeof(fragment_spirv),
				&vertex_layout, &slay);
		cmd->set_program(sprog);
		cmd->set_texture(0, 0, g_sbp806_band_img->get_view(),
		                 Vulkan::StockSampler::LinearClamp);
		cmd->set_viewport(sband_t);
		cmd->draw(3);
	}
	/* [ownerUiRegressionFixOUR832] menu bar+dropdown into their OWN bands
	 * (disjoint from the game blit above — band-owned pixels, not overlay). */
	if (menu_t_on && g_menu_overlay_img)
	{
		Vulkan::ResourceLayout mlay_t = {};
		mlay_t.output_mask = 1 << 0;
		mlay_t.sets[0].sampled_image_mask = 1 << 0;
		auto *mprog_t = st.wsi->get_device().request_program(
				vertex_spirv, sizeof(vertex_spirv),
				fragment_spirv, sizeof(fragment_spirv),
				&vertex_layout, &mlay_t);
		cmd->set_program(mprog_t);
		cmd->set_texture(0, 0, g_menu_overlay_img->get_view(),
		                 Vulkan::StockSampler::NearestClamp);
		cmd->set_viewport(menu_vp_t);
		cmd->draw(3);
	}
	if (ext_ui_t)
	{
		ext_vk_t.vk_cmd = reinterpret_cast<void *>(cmd->get_command_buffer());
		st.platform->ext_render_ui_vk(ext_vk_t);
	}
	cmd->end_render_pass();
	st.wsi->get_device().submit(cmd);
	st.wsi->end_frame();
	sbp806_note_host_present();   /* [sbp806] HOST-FPS completion             */
	st.in_frame = false;
	vtb783_note_presented_field(frame_index);   /* [vtb783] chrome after present;
	                                             * observes only, gates nothing. */
	/* [wdi791] pairing record + one-cycle texture hold (prior field kept alive
	 * until the next blit that samples it has been submitted). */
	const wdi791_prev_field_t wdi_prev_shown = g_wdi_prev; /* audit snapshot */
	wdi791_note_presented(vi, fpb_sel.armed && image ? 1 : 0, fpb_sel.p,
	                      image ? image->get_width() : 0u,
	                      image ? image->get_height() : 0u,
	                      wdi802_serrate_eff); /* [wdi791][wdi802-tally] */
	if (fpb_sel.armed && image)
		g_wdi_tail_prev = image;
	else
		g_wdi_tail_prev.reset();
	if (wdi_wsi_weave)                      /* [weaveDeinterlaceDefaultWDI791] */
		fprintf(stderr, "[wdi791] WEAVE-WSI frame=%u canvas_h=%u fresh_parity=%d "
		        "prior_field_rows=%u pairing=prev(parity=%d origin=0x%06X "
		        "control=0x%08X width=%u) law=owner_directive_2026-12-03("
		        "weave_default)+ares_vulkan.cpp:181 NOT_GAME_CONTENT\n",
		        frame_index, fpb_wsi_h, fpb_sel.p, fpb_wsi_h / 2u,
		        wdi_prev_shown.valid ? wdi_prev_shown.parity : -1,
		        wdi_prev_shown.valid ? wdi_prev_shown.origin : 0u,
		        wdi_prev_shown.valid ? wdi_prev_shown.control : 0u,
		        wdi_prev_shown.valid ? wdi_prev_shown.width : 0u);
	else if (fpb_wsi_bob)                   /* [fieldPresentBobFPB786] witness */
		fprintf(stderr, "[fpb786] BOB-WSI frame=%u canvas_h=%u fresh_parity=%d "
		        "dup_rows=%u anchor=VI_word4.bit0=%u law=video_interface.cpp@"
		        "1cecd04:184,:857-858+shaders/vi_scale.frag:98-100 NOT_GAME_CONTENT%s\n",
		        frame_index, fpb_wsi_h, fpb_sel.p, fpb_wsi_h / 2u,
		        vi->v_current_line_reg & 1u,
		        (wdi_mode == WDI791_MODE_WEAVE)
		            ? " [wdi791 note=unpaired-fallback-bob]" : "");
	/* [feedI] Drain the frame's device work and land FB/depth words in the
	 * guest store (WSI path mirrors the PNG-sink rd_view_out above). */
	rd_view_out();
	if (w_out) *w_out = st.last_w;
	if (h_out) *h_out = st.last_h;
	if (png_path && png_path_cap)
		png_path[0] = '\0';                      /* window mode wrote no file    */
	return IJIM_RDP_BE_OK;
}

/* PRODUCTION entry (main.c seam): proofs = caller attestation OR substrate
 * witness-log corroboration; upstream defaults NEVER permitted (mask pinned 0). */
int ijim_rdp_be_scanout(unsigned frame_index, const ijim_rdp_be_vi_t *vi,
                        char *png_path, unsigned png_path_cap,
                        unsigned *w_out, unsigned *h_out)
{
	return scanout_common(frame_index, vi, 0u, "production",
	                      png_path, png_path_cap, w_out, h_out);
}

/* [cs37] ADAPTER SELFTEST entry — feeds the SAME install+flush+scanout core with
 * (a) proofs taken from CALLER-DECLARED have_* bits only (in a selftest process
 * the substrate witness log is by definition empty — nothing game-side is
 * claimed), and (b) an explicit argv-sourced allow_default_mask so Mission-A
 * refusal behavior vs opt-in defaulting can both be exercised. Every emitted
 * line carries the ADAPTER_SELFTEST_NOT_GAME_CONTENT label at the driver level. */
int ijim_rdp_be_scanout_selftest(unsigned frame_index, const ijim_rdp_be_vi_t *vi,
                                 unsigned allow_upstream_default_mask,
                                 char *png_path, unsigned png_path_cap,
                                 unsigned *w_out, unsigned *h_out)
{
	return scanout_common(frame_index, vi, allow_upstream_default_mask, "selftest",
	                      png_path, png_path_cap, w_out, h_out);
}

const char *ijim_rdp_be_last_reg_manifest(void)
{
	return st.reg_manifest.empty() ? "" : st.reg_manifest.c_str();
}

int ijim_rdp_be_wsi_pump(void)
{
	if (st.sink != SINK_WSI || !st.platform)
		return 0;
	st.platform->poll_input();
	return st.platform->quit ? 0 : 1;
}

/* ==== [turboHotkeyTHK789] FLIP IMPLEMENTATION (see law block near           */
/* ijim_base_window_title for the full contract) ==============================
 * Callers are window input pumps ONLY. [turboToggleOffStallTTO794]: the pump
 * thread no longer touches Granite WSI here at all — since wsl3dUltra moved
 * begin/end_frame onto render_worker_loop, a pump-thread set_present_mode was
 * a cross-thread race on plain WSI members with a lying quiescence flag
 * (end_frame clears has_acquired_swapchain_index BEFORE vkQueuePresentKHR).
 * Flip now just records the intent in g_turbo_runtime (+ exact owner ticker
 * witness below); the WSI-owner thread reconciles present mode at its own
 * index-free frame boundary via thk789_apply_live_vsync near that loop.
 * Vendored tree stays byte-frozen; public API only. */
extern "C" void ijim_rdp_be_turbo_flip(void)
{
	const int old = g_turbo_runtime.load(std::memory_order_relaxed);
	const int nxt = old ? 0 : 1;
	g_turbo_runtime.store(nxt, std::memory_order_relaxed);
	const bool dbg = getenv("IJIM_DBG_THK789_EDGES") != nullptr;
	if (dbg)
		fprintf(stderr, "[thk789-dbg] flip ENTER %s->%s wsi=%d vsync-apply deferred to WSI-owner\n",
		        old ? "ON" : "OFF", nxt ? "ON" : "OFF", st.wsi ? 1 : 0);
	/* Owner ticker line — format EXACT per dispatch brief; nopace now reports
	 * the EFFECTIVE pacing-bypass state (env_initial OR turbo), so a leg that
	 * booted WITH IJIM_PLAY566_NOPACE=1 honestly keeps showing now=1 when an
	 * owner turns turbo OFF. stderr only: stdout/XNORM streams untouched. */
	fprintf(stderr, "[thk789] turbo %s->%s (nopace now=%d)\n",
	        old ? "ON" : "OFF", nxt ? "ON" : "OFF",
	        (nxt | thk789_env_nopace_initial()) ? 1 : 0);
	fflush(stderr);
	/* [oum829] keep the Game menu's speed selection in sync with the hotkey:
	 * turbo ON reads as "unlimited", turbo OFF lands back on 1x. */
	menu_sync_turbo(nxt);
}

extern "C" int ijim_rdp_be_turbo_active(void)
{
	return g_turbo_runtime.load(std::memory_order_relaxed);
}

/* [oum829] absolute turbo set (menu picks "unlimited" => 1, 1x/2x/4x => 0).
 * Delegates to flip when the value actually changes so the owner witness
 * line + deferred vsync apply stay the single flip path. */
extern "C" void ijim_rdp_be_turbo_set(int on)
{
	if ((ijim_rdp_be_turbo_active() ? 1 : 0) == (on ? 1 : 0))
		return;
	ijim_rdp_be_turbo_flip();
}

/* ==== [ownerMenuUiOUM829] MENU C API (see ijim_rdp_be.h law block) ====== */
extern "C" struct ijim_menu_ui *ijim_rdp_be_menu_ui(void)
{
	return &g_menu_ui;
}

extern "C" int ijim_rdp_be_menu_speed(void)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	return g_menu_speed;
}
extern "C" void ijim_rdp_be_menu_set_speed(int mult)
{
	if (mult != IJIM_SPEED_UNLIMITED && mult != IJIM_SPEED_1X &&
	    mult != IJIM_SPEED_2X && mult != IJIM_SPEED_4X)
		mult = IJIM_SPEED_1X;
	{
		std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
		g_menu_speed = mult;
		g_menu_dirty = true;
	}
	ijim_rdp_be_turbo_set(mult == IJIM_SPEED_UNLIMITED ? 1 : 0);
}

extern "C" struct ijim_bindings *ijim_rdp_be_menu_bindings(void)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	menu_load_cfg_locked();
	return &g_menu_bind;
}

extern "C" struct ijim_storage *ijim_rdp_be_menu_storage(void)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	menu_load_cfg_locked();
	return &g_menu_store;
}

extern "C" const char *ijim_rdp_be_menu_eep_path(void)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	menu_load_cfg_locked();
	return g_menu_eep_path;
}

extern "C" int ijim_rdp_be_menu_esc_suppressed(void)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	return (g_menu_ui.screen != IJIM_UI_CLOSED || g_menu_ui.capture_act >= 0 ||
	        g_menu_ui.esc_wait_release) ? 1 : 0;
}

extern "C" int ijim_rdp_be_menu_capture_active(void)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	return g_menu_ui.capture_act;
}

extern "C" int ijim_rdp_be_menu_fullscreen(void)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	return g_menu_fs.fullscreen;
}

extern "C" int ijim_rdp_be_menu_active(void)
{
	return g_menu_active == 1 ? 1 : 0;
}

/* ==== [ownerUiRegressionFixOUR832] WINDOW CHROME LAW implementations ======
 * See ijim_rdp_be.h law block. The SDL readback front-end provisions its
 * window + routes pointer events through these; the WSI path keeps its own
 * decide-once-at-arm sites (same predicates, same frozen-verdict law). */
extern "C" unsigned ijim_rdp_be_chrome_decide_once(void)
{
	if (g_menu_active != -1 && g_sbp806_active != -1)
		return (g_menu_active == 1) ? IJIM_MENU_BAR_H : 0u;
	/* first decision in this process: identical predicates to the arm_wsi
	 * decide sites (witness lines ride along — one verdict, one print). */
	sbp806_arm_decide();
	return menu_arm_decide();
}

extern "C" void ijim_rdp_be_window_chrome(unsigned *bar_h, unsigned *strip_h)
{
	if (bar_h)
		*bar_h = (g_menu_active == 1) ? IJIM_MENU_BAR_H : 0u;
	if (strip_h)
		*strip_h = (g_sbp806_active == 1) ? g_sbp806_strip_px : 0u;
}

extern "C" unsigned ijim_rdp_be_menu_drop_h(void)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	if (g_menu_active != 1)
		return 0u;
	return ijim_menu_panel_h(&g_menu_ui);
}

extern "C" void ijim_rdp_be_menu_pointer_sdl(int win_w, int win_h, int x,
                                             int y, int press)
{
	if (g_menu_active != 1)
		return;
	const ijim_window_layout L = menu_layout_for((unsigned)win_w,
	                                             (unsigned)win_h);
	std::lock_guard<std::recursive_mutex> mlk(g_menu_mtx);
	menu_load_cfg_locked();
	if (press)
	{
		const int act = ijim_menu_hit_layout(&g_menu_ui, x, y, &L);
		if (act != IJIM_UIACT_NONE)
			ijim_rdp_be_menu_apply(act);
	}
	else
	{
		const int hv = ijim_menu_hover_layout(&g_menu_ui, x, y, &L);
		if (hv != g_menu_ui.hover)
		{
			g_menu_ui.hover = hv;
			g_menu_dirty = true;
		}
	}
}

/* Feed a captured gamecontroller button while a binding capture is armed. */
extern "C" int ijim_rdp_be_menu_pad_capture(int pad_btn)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	if (g_menu_ui.capture_act < 0)
		return 0;
	g_menu_bind.b[g_menu_ui.capture_act].pad_btn = (int16_t)pad_btn;
	menu_save_bindings_locked();
	g_menu_ui.capture_act = -1;
	g_menu_dirty = true;
	return 1;
}

/* SDL-path CPU composite helper: rasterize the overlay into the caller's
 * buffer (w*h*4). No-op when inactive. */
extern "C" void ijim_rdp_be_menu_compose(uint8_t *rgba, unsigned w, unsigned h)
{
	if (g_menu_active != 1 || !rgba || w == 0u || h == 0u)
		return;
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	menu_load_cfg_locked();
	const unsigned panel_h = ijim_menu_panel_h(&g_menu_ui);
	const unsigned oh = IJIM_MENU_BAR_H + panel_h;
	if (oh > h)
		return;
	ijim_menu_render_ctx ctx = {};
	ctx.bind = &g_menu_bind;
	ctx.eep_path = g_menu_eep_path;
	ctx.speed = g_menu_speed;
	ctx.fullscreen = g_menu_fs.fullscreen;
	ijim_menu_rasterize(&g_menu_ui, &ctx, rgba, w, oh);
}

/* The shared menu action application (locked). Both the Xlib pump (via the
 * XlibPlatform handlers) and the SDL front-end (via ijim_rdp_be_menu_apply)
 * funnel here so state transitions + persistence + backend-owned platform
 * side effects happen exactly once per click. */
static void menu_apply_locked(int act)
{
	menu_load_cfg_locked();
	/* [ownerUiRegressionFixOUR832] click-delivery witness: ONE line per
	 * applied action naming the action code, the screen transition and the
	 * speed state — the receipt that proves a REAL server input event (XTEST
	 * or the owner's mouse) traversed X delivery -> pump -> hit-test ->
	 * apply. Host-chrome observation only; zero guest-visible effect; the
	 * gate keeps it unreachable on every pinned/headless leg (no input
	 * pump exists there). */
	const int screen_before = g_menu_ui.screen;
	const int speed_before = g_menu_speed;
	switch (act)
	{
	case IJIM_UIACT_TOGGLE_BAR:
		g_menu_ui.screen = (g_menu_ui.screen == IJIM_UI_CLOSED) ? IJIM_UI_MAIN
		                                                       : IJIM_UI_CLOSED;
		g_menu_ui.capture_act = -1;
		g_menu_ui.path_edit = 0;
		g_menu_ui.hover = -1;
		break;
	case IJIM_UIACT_OPEN_GAMEPAD:
		g_menu_ui.screen = IJIM_UI_GAMEPAD;
		g_menu_ui.hover = -1;
		break;
	case IJIM_UIACT_OPEN_STORAGE:
		g_menu_ui.screen = IJIM_UI_STORAGE;
		g_menu_ui.hover = -1;
		g_menu_ui.path_edit = 0;
		break;
	case IJIM_UIACT_SPEED_1X:
	case IJIM_UIACT_SPEED_2X:
	case IJIM_UIACT_SPEED_4X:
	case IJIM_UIACT_SPEED_UNL:
	{
		const int mult = (act == IJIM_UIACT_SPEED_1X) ? IJIM_SPEED_1X
		               : (act == IJIM_UIACT_SPEED_2X) ? IJIM_SPEED_2X
		               : (act == IJIM_UIACT_SPEED_4X) ? IJIM_SPEED_4X
		                                             : IJIM_SPEED_UNLIMITED;
		g_menu_speed = mult;
		const int want_turbo = ijim_speed_is_turbo(mult);
		if ((ijim_rdp_be_turbo_active() ? 1 : 0) != want_turbo)
			ijim_rdp_be_turbo_set(want_turbo);
		break;
	}
	case IJIM_UIACT_FULLSCREEN:
	{
		int x = 64, y = 64;
		unsigned w = 640, h = 480;
		if (st.platform)
			st.platform->window_geom(&x, &y, &w, &h);
		ijim_fs_toggle(&g_menu_fs, x, y, (int)w, (int)h);
		if (st.platform)
			st.platform->set_fullscreen(g_menu_fs.fullscreen);
		break;
	}
	case IJIM_UIACT_EXIT:
		if (st.platform)
			st.platform->quit = true;
		break;
	case IJIM_UIACT_DEV_KBD:
		g_menu_bind.device = IJIM_DEV_KEYBOARD;
		menu_save_bindings_locked();
		break;
	case IJIM_UIACT_DEV_PAD:
		g_menu_bind.device = IJIM_DEV_GAMEPAD;
		menu_save_bindings_locked();
		break;
	case IJIM_UIACT_BACK:
		g_menu_ui.screen = IJIM_UI_MAIN;
		g_menu_ui.capture_act = -1;
		g_menu_ui.path_edit = 0;
		g_menu_ui.hover = -1;
		break;
	case IJIM_UIACT_ESCAPE_CLOSE:
		g_menu_ui.screen = IJIM_UI_CLOSED;
		g_menu_ui.capture_act = -1;
		g_menu_ui.path_edit = 0;
		g_menu_ui.hover = -1;
		g_menu_ui.esc_wait_release = 1;
		break;
	case IJIM_UIACT_DISMISS:
		/* [ownerUiRegressionFixOUR832] mouse dismissal (click outside the
		 * menu+dropdown bands, or empty bar space): close like ESC but with
		 * NO release-gate — a mouse click carries no physical hold for the
		 * XQueryKeymap ESC-quit latch to confuse. */
		g_menu_ui.screen = IJIM_UI_CLOSED;
		g_menu_ui.capture_act = -1;
		g_menu_ui.path_edit = 0;
		g_menu_ui.hover = -1;
		break;
	default:
		if (act >= IJIM_UIACT_CAPTURE_BASE &&
		    act < IJIM_UIACT_CAPTURE_BASE + IJIM_ACT_COUNT)
			g_menu_ui.capture_act = act - IJIM_UIACT_CAPTURE_BASE;
		else if (act == IJIM_UIACT_PATH_FIELD)
			g_menu_ui.path_edit = 1;
		break;
	}
	fprintf(stderr,
	        "[our832-menu] act=%d screen %d->%d speed %d->%d capture_act=%d "
	        "class=host-chrome NOT_GAME_CONTENT\n",
	        act, screen_before, g_menu_ui.screen, speed_before, g_menu_speed,
	        g_menu_ui.capture_act);
	fflush(stderr);
	g_menu_dirty = true;
}

extern "C" void ijim_rdp_be_menu_apply(int act)
{
	std::lock_guard<std::recursive_mutex> lk(g_menu_mtx);
	menu_apply_locked(act);
}

void ijim_rdp_be_wsi_poll_pad(uint16_t *buttons_out, int8_t *sx_out, int8_t *sy_out)
{
	if (st.sink != SINK_WSI || !st.platform)
	{
		if (buttons_out) *buttons_out = 0u;
		if (sx_out) *sx_out = 0;
		if (sy_out) *sy_out = 0;
		return;
	}
	st.platform->poll_pad(buttons_out, sx_out, sy_out);
}

void ijim_rdp_be_wsi_quit(void)
{
	if (st.platform)
		st.platform->quit = true;
}

void ijim_rdp_be_shutdown(void)
{
	/* [dr572][perf570-compat] Receipts before teardown (once-per-process
	 * guard lives in dr572_emit_receipts_once near the BE dump definitions).
	 * The perf570 hook additionally covers non-interactive (fieldcap/rp2)
	 * legs that never traverse the play566 FE ladder site. */
	dr572_emit_receipts_once();
	fcl740_emit_receipt_if_seen();   /* [fcl740] latch-law census (also carried
	                                  * cumulatively on every FBSET row) */
	reset_state();
	g_src_mem = nullptr;
}

} /* extern C */
