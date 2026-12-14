/* ijim_v2 — L2 RDP backend — named-refusal STUB (lane rdpLinkS21 [rl21]).
 *
 * Built ONLY when configure-time detection disabled the real renderer (missing
 * pinned tree / Vulkan SDK). Keeps every consumer linkable and honest: armed
 * calls refuse with a NAMED code; nothing is faked, no scanout ever reported.
 */
#include "ijim_rdp_be.h"
#include "rdp_be_smoke.h"   /* [cs37] R1 link-completeness: frozen caller uses this */
#include <stdio.h>          /* [turboHotkeyTHK789] flip witness line               */
#include <stdlib.h>         /* [turboHotkeyTHK789] getenv NOPACE parity snapshot   */

int ijim_rdp_be_arm_png(const char *frames_dir) { (void) frames_dir; return IJIM_RDP_BE_E_DISARMED; }
int ijim_rdp_be_arm_wsi(void) { return IJIM_RDP_BE_E_DISARMED; }
int ijim_rdp_be_arm_wsi_ext(const ijim_rdp_be_ext_wsi_t *ext)
{
    (void)ext;
    return IJIM_RDP_BE_E_DISARMED;
}
void ijim_rdp_be_wsi_notify_resize(unsigned w, unsigned h) { (void)w; (void)h; }
void ijim_rdp_be_wsi_poll_pad(uint16_t *buttons_out, int8_t *sx_out, int8_t *sy_out)
{
    if (buttons_out) *buttons_out = 0u;
    if (sx_out) *sx_out = 0;
    if (sy_out) *sy_out = 0;
}
int ijim_rdp_be_armed(void) { return 0; }
const char *ijim_rdp_be_sink_name(void) { return ""; }

/* ==== [turboHotkeyTHK789] TURBO STATE MIRROR (stub build) ===================
 * Under the stub there is NO WSI window, so the Direct-VK half has nothing to
 * rebind (apply = honest no-op) and no Xlib pump can ever reach flip(). The
 * front-end SDL posture, however, still exists in stub builds (window comes
 * from SDL, not from us): keep canonical state + witness HERE TOO so the F8
 * hotkey toggles field pacing and SDL-side vsync identically configured. Plain
 * int suffices: single engine/pump thread writes, same-thread reads. */
static int g_turbo_runtime_stub;    /* 0/1; header law block is the contract   */

/* Pure seam mirrors of the REAL adapter's tables (identical OR-law literals)
 * so the turbo_hotkey_thk789 ctest leaf passes identically in BOTH backend
 * configurations. The coalescer lambda itself only exists in the REAL TU. */
uint64_t thk789_coalesce_min_interval_ns(int env_nopace, int turbo)
{
    return (env_nopace || turbo) ? 33000000ull : 16000000ull;
}

int thk789_want_unlocked_present(int env_novsync, int turbo)
{
    return (env_novsync || turbo) ? 1 : 0;
}

int ijim_rdp_be_turbo_active(void) { return g_turbo_runtime_stub; }

void ijim_rdp_be_turbo_flip(void)
{
    const int old = g_turbo_runtime_stub;
    const int nxt = old ? 0 : 1;
    g_turbo_runtime_stub = nxt;
    fprintf(stderr, "[thk789] turbo %s->%s (nopace now=%d)\n",
            old ? "ON" : "OFF", nxt ? "ON" : "OFF",
            (nxt || getenv("IJIM_PLAY566_NOPACE")) ? 1 : 0);
    fflush(stderr);
}

void ijim_rdp_be_turbo_set(int on)
{
    if ((g_turbo_runtime_stub ? 1 : 0) == (on ? 1 : 0)) return;
    ijim_rdp_be_turbo_flip();
}

/* ==== [ownerMenuUiOUM829] MENU C API STUB MIRRORS =========================
 * Under the stub there is NO WSI window and the menu surface is never active,
 * so every accessor answers honest-inert. Static storage keeps the types
 * linkable for the interactive front-end (which gates on menu_active()). */
#include "ijim_menu_ui_law.h"
static ijim_menu_ui  g_menu_ui_stub;
static ijim_bindings g_menu_bind_stub;
static ijim_storage  g_menu_store_stub;
static int g_menu_speed_stub = IJIM_SPEED_1X;

struct ijim_menu_ui *ijim_rdp_be_menu_ui(void) { return &g_menu_ui_stub; }
int ijim_rdp_be_menu_speed(void) { return g_menu_speed_stub; }
void ijim_rdp_be_menu_set_speed(int mult)
{
    if (mult != IJIM_SPEED_UNLIMITED && mult != IJIM_SPEED_1X &&
        mult != IJIM_SPEED_2X && mult != IJIM_SPEED_4X)
        mult = IJIM_SPEED_1X;
    g_menu_speed_stub = mult;
    ijim_rdp_be_turbo_set(mult == IJIM_SPEED_UNLIMITED ? 1 : 0);
}
void ijim_rdp_be_get_stats(ijim_rdp_be_stats_t *out)
{
    if (!out) return;
    out->host_fps = 0.0;
    out->vi_rate = 0.0;
    out->field = 0u;
    out->deint_kind = 0;
    out->weave_presents = 0ull;
    out->bob_presents = 0ull;
    out->raw_presents = 0ull;
    out->turbo_on = g_turbo_runtime_stub ? 1 : 0;
    out->speed_mult = g_menu_speed_stub;
}
struct ijim_bindings *ijim_rdp_be_menu_bindings(void)
{
    if (g_menu_bind_stub.b[0].key_x11[0] == 0)
        ijim_bindings_default(&g_menu_bind_stub);
    return &g_menu_bind_stub;
}
struct ijim_storage *ijim_rdp_be_menu_storage(void) { return &g_menu_store_stub; }
const char *ijim_rdp_be_menu_eep_path(void) { return ""; }
/* [saveEepromAndStatesUi] stub: no mirror, no weave hold — honest no-op. */
void ijim_rdp_be_invalidate_rdram_mirror(void) { }
/* [saveLoadCorruptFix] stub: no worker, no queue — honest no-op. */
void ijim_rdp_be_prepare_live_load(void) { }
int ijim_rdp_be_menu_esc_suppressed(void) { return 0; }
int ijim_rdp_be_menu_capture_active(void) { return -1; }
int ijim_rdp_be_menu_fullscreen(void) { return 0; }
int ijim_rdp_be_menu_active(void) { return 0; }
int ijim_rdp_be_menu_pad_capture(int pad_btn) { (void)pad_btn; return 0; }
void ijim_rdp_be_menu_compose(uint8_t *rgba, unsigned w, unsigned h)
{ (void)rgba; (void)w; (void)h; }
void ijim_rdp_be_menu_apply(int act) { (void)act; }
/* [ownerUiRegressionFixOUR832] window-chrome law stub mirrors: under the stub
 * there is NO window and the chrome gates are never armed, so every accessor
 * answers the honest inert default (bar/strip/drop absent; pointer events
 * land on an inactive menu law and do nothing). */
unsigned ijim_rdp_be_chrome_decide_once(void) { return 0u; }
void ijim_rdp_be_window_chrome(unsigned *bar_h, unsigned *strip_h)
{
    if (bar_h) *bar_h = 0u;
    if (strip_h) *strip_h = 0u;
}
unsigned ijim_rdp_be_menu_drop_h(void) { return 0u; }
void ijim_rdp_be_menu_pointer_sdl(int win_w, int win_h, int x, int y,
                                  int press)
{ (void)win_w; (void)win_h; (void)x; (void)y; (void)press; }
const char *ijim_rdp_be_device_name(void) { return ""; }
const char *ijim_rdp_be_last_note(void) { return "REAL RDP RENDERER NOT BUILT AT CONFIGURE TIME"; }
int ijim_rdp_be_set_frame_name_prefix(const char *prefix, const char *provenance)
{
    (void) prefix; (void) provenance;
    return IJIM_RDP_BE_E_DISARMED;   /* stub: REAL RENDERER NOT BUILT AT CONFIGURE TIME */
}
void ijim_rdp_be_note_written_regions(const uint32_t *w, unsigned nw,
                                      const ijim_rdp_be_region_t *r, unsigned nr)
{
    (void) w; (void) nw; (void) r; (void) nr;   /* stub: nothing armed to note */
}
const char *ijim_rdp_be_content_token(void)
{
    return "NOT_APPLICABLE(stub_build_no_renderer)";
}
#if defined(IJIM_SP140_SCANOUTPROV)
/* [sp140] Symbol-parity mirrors for the false-null instruments. Under the stub
 * there is no renderer and therefore NO MEASURED WRITTEN SURFACE at all, so the
 * honest answer is a NAMED refusal that itself says the absence/mis-sampling
 * question is undecided -- never a silent "looks absent". */
void ijim_rdp_be_set_measured_writer_probe(ijim_rdp_be_written_probe probe,
                                           void *ctx,
                                           const char *provenance)
{
    (void) probe; (void) ctx; (void) provenance;
    /* stub: there is no renderer and therefore no device-written surface to
     * reconcile against; queries stay uninstalled by construction. */
}
void ijim_rdp_be_note_capture_candidacy(unsigned capture_ordinal,
                                        int panel_current,
                                        const char *provenance)
{
    (void) capture_ordinal; (void) panel_current; (void) provenance;
}
#if defined(IJIM_VI146_TIEDSCANOUT)
/* [vi146] Symbol-parity mirror: under the stub no latch-tied scanout ever runs,
 * so there is nothing to bind a guest tick to; accept-and-drop keeps the STUB
 * config linkable exactly like the sp140 mirrors above. */
void ijim_rdp_be_note_capture_latch(unsigned capture_ordinal,
                                    long long guest_tick,
                                    const char *tick_source)
{
    (void) capture_ordinal; (void) guest_tick; (void) tick_source;
}
#endif /* IJIM_VI146_TIEDSCANOUT */
const char *ijim_rdp_be_false_null_summary(void)
{
    return "captures_classified=0 measured_basis=NO(stub_build_no_renderer)"
           " written_windows=0 unwritten_windows=0 structured_windows=0"
           " uniform_or_zero_windows=0 hist_incomplete_windows=0"
           " panel_current_captures=0 verdict=NO_MEASURED_WRITTEN_BASIS"
           "(cannot_distinguish_absence_from_mis_sampling) distinguishes=no";
}
#endif /* IJIM_SP140_SCANOUTPROV */
#ifdef IJIM_RHS148_RETENTION
/* [rh148] Symbol-parity mirror: under the stub no scanout ever runs, so there
 * is no captured window whose selection basis could mislead; accept-and-drop
 * keeps the STUB config linkable exactly like the sp140/vi146 mirrors above. */
void ijim_rdp_be_set_selection_basis(const char *verbatim)
{
    (void) verbatim;
}
#endif /* IJIM_RHS148_RETENTION */
void ijim_rdp_be_set_rdram_source(ijim_mem_t *m) { (void) m; }
/* [frameGateFG553] stub parity: no PNG sink exists, so a gate can never be
 * consulted; accept-and-ignore keeps the STUB build linkable for consumers
 * that register unconditionally after a successful arm (arm always refuses
 * first on this build, so the setter is unreachable-by-design here). */
void ijim_rdp_be_set_write_gate(ijim_rdp_be_write_gate_fn fn, void *user)
{
    (void) fn; (void) user;
}
void ijim_rdp_be_set_fast_interactive(int on) { (void) on; }
int ijim_rdp_be_encode_rgba_png_file(const uint8_t *rgba, unsigned w, unsigned h,
                                     const char *path)
{
    (void) rgba; (void) w; (void) h; (void) path;
    return IJIM_RDP_BE_E_DISARMED;
}

long ijim_rdp_be_dpc_range(uint32_t s, uint32_t e, uint32_t *c)
{
    (void) s; (void) e; (void) c;
    return IJIM_RDP_BE_E_DISARMED;   /* stub: REAL RENDERER NOT BUILT AT CONFIGURE TIME */
}
void ijim_rdp_be_dpc_batch_begin(void) {}
void ijim_rdp_be_dpc_batch_end(void)   {}

/* [bfc742] Link-parity mirror of the overlay entry point: same honest refusal
 * as ijim_rdp_be_dpc_range above (the overlay can only certify bytes into a
 * walk that a stub build never performs). */
long ijim_rdp_be_dpc_range_ex(uint32_t s, uint32_t e, uint32_t *c,
                              const ijim_rdp_be_span_overlay_t *ov)
{
    (void) s; (void) e; (void) c; (void) ov;
    return IJIM_RDP_BE_E_DISARMED;
}

/* [cs37] R1 LINK FIX: this symbol has a real definition ONLY in rdp_be_impl.cpp
 * and is called by the frozen composition root (src/app/main.c smoke driver),
 * so WITHOUT it every non-REAL configure fails to link. Honest named refusal,
 * identical convention to ijim_rdp_be_dpc_range above. */
long ijim_rdp_be_dpc_records(uint32_t s, uint32_t e, const uint32_t *r,
                             unsigned n, uint32_t *c)
{
    (void) s; (void) e; (void) r; (void) n; (void) c;
    return IJIM_RDP_BE_E_DISARMED;   /* stub: REAL RENDERER NOT BUILT AT CONFIGURE TIME */
}

/* [stopLoudVH389 VH2] Symbol-parity mirrors. The stub NEVER walks and never
 * halts (both walkers refuse E_DISARMED before touching any span), so the
 * honest answers are the zeroed ones: no halt was reported, none ever can be.
 * main.c's kickTruncVH rollup gate reads the totals on EVERY leg including
 * stub builds -- they must link and stay byte-silent there. */
void ijim_rdp_be_last_walk_stop(ijim_rdp_walk_stop_info_t *out)
{
    if (!out) return;
    out->halted = 0; out->cls = ""; out->stop_va = 0u;
    out->unfed_words = 0ull; out->unfed_cmds_min = 0ull; out->stop_op6 = 0u;
}

void ijim_rdp_be_walk_halt_totals(ijim_rdp_walk_halt_totals_t *out)
{
    if (!out) return;
    out->kicks_halted = 0ull; out->tri_space = 0ull; out->invalid_dp = 0ull;
    out->tail_truncation = 0ull; out->unreadable = 0ull;
    out->records_path = 0ull; out->unfed_words_total = 0ull;
}

/* [bracketResumeBRK565] Symbol-parity mirror: the stub walker never runs, so
 * it never resumes; honest answer is base=0 resumed=0 (see header law). */
void ijim_rdp_be_last_walk_resume(uint32_t *out_base, int *out_resumed)
{
    if (out_base)    *out_base    = 0u;
    if (out_resumed) *out_resumed = 0;
}

/* [bracketResumeBRK565] Symbol-parity mirrors: the stub walker enqueues no
 * triangles and resumes no brackets, so the honest answers are zero. */
unsigned long long ijim_rdp_be_tri_enqueue_total(void) { return 0ull; }
unsigned long long ijim_rdp_be_bracket_resume_total(void) { return 0ull; }

int ijim_rdp_be_scanout(unsigned i, const ijim_rdp_be_vi_t *vi,
                        char *p, unsigned cap, unsigned *w, unsigned *h)
{
    (void) i; (void) vi; (void) p; (void) cap; (void) w; (void) h;
    return IJIM_RDP_BE_E_DISARMED;
}

int ijim_rdp_be_wsi_pump(void) { return 0; }
void ijim_rdp_be_wsi_quit(void) {}
void ijim_rdp_be_shutdown(void) {}

/* [cs37] mirrors kept symbol-complete so stub configs link identically. */
int ijim_rdp_be_scanout_selftest(unsigned i, const ijim_rdp_be_vi_t *vi, unsigned m,
                                 char *p, unsigned cap, unsigned *w, unsigned *h)
{
    (void) i; (void) vi; (void) m; (void) p; (void) cap; (void) w; (void) h;
    return IJIM_RDP_BE_E_DISARMED;   /* stub: REAL RENDERER NOT BUILT AT CONFIGURE TIME */
}
const char *ijim_rdp_be_last_reg_manifest(void) { return ""; }

/* [cs37] R1 LINK FIX (sibling of dpc_records above): defined only in
 * rdp_be_smoke.cpp, which CMake compiles exclusively on the REAL path, yet the
 * frozen composition root calls it unguarded -> OFF-mode used to fail to LINK.
 * Honest named refusal: zero packets staged, nothing faked. */
int ijim_rdp_be_smoke_stage_frame(ijim_mem_t *scratch, uint32_t dlist_pa,
                                  unsigned frame_index,
                                  uint32_t *start_out, uint32_t *end_out,
                                  uint32_t *records_out, unsigned records_cap,
                                  unsigned *num_records_out,
                                  long *selfcheck_bad_out)
{
    (void) scratch; (void) dlist_pa; (void) frame_index; (void) start_out;
    (void) end_out; (void) records_out; (void) records_cap;
    (void) num_records_out; (void) selfcheck_bad_out;
    return IJIM_RDP_BE_E_DISARMED;   /* stub: REAL RENDERER NOT BUILT AT CONFIGURE TIME */
}

/* [of106-P0] Honest named refusal under the stub build: with no renderer armed
 * there is no GPU timeline and no imported buffer to map. */
int ijim_rdp_be_sync_rdram_for_read(const uint8_t **out_map, uint64_t *out_size)
{
    (void) out_map; (void) out_size;
    return IJIM_RDP_BE_E_DISARMED;   /* stub: REAL RENDERER NOT BUILT AT CONFIGURE TIME */
}

/* ---- [dpcC BEGIN] real-completion primitives — STUB mirrors --------------
 * No renderer => NO GPU timeline exists to retire anything. signal refuses by
 * returning token 0 (callers treat 0 as "no completion source installed");
 * wait refuses with a NAMED code; retired stays 0 forever. Nothing is faked:
 * there is never a phantom retirement that could drive an MI_DP edge. */
uint64_t ijim_rdp_be_signal_completion(void) { return 0ull; }
int      ijim_rdp_be_wait_completion(uint64_t token)
{
    (void) token;
    return IJIM_RDP_BE_E_DISARMED;   /* stub: NO GPU TIMELINE EXISTS         */
}
uint64_t ijim_rdp_be_completions_retired(void) { return 0ull; }
/* [dpcC END] */

/* [playPerfPERF570-P0] Named-refusal mirror under the stub build: no renderer,
 * therefore no backend stages exist to attribute; honest silence. */
void ijim_rdp_be_perf570_dump(void) { }

/* [dirtyRegionDR572] Named-refusal mirror under the stub build: no renderer,
 * no imported view, no write-observer posture ever armed; honest silence. */
void ijim_rdp_be_dr572_dump(void) { }
