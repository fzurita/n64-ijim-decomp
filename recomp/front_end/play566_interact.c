/* ijim_v2 — [playInteractivePLAY566] INTERACTIVE SDL window + live pad front-end.
 * See play566_interact.h for the law comments (double default-off gate,
 * STDERR-only emissions, RUNG-1/2 posture, declared INTERACTIVE exception to
 * the SIMULATED-CLOCK LAW). Lane playInteractivePLAY566, 2026-11-29.
 */
#include "play566_interact.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

#include "dev_window/ijim_devwin.h"
#include "ijim_gamedata_law.h"   /* [saveEepromAndStatesUi] ui_prefs + paths */
#include "l2_substrate/rdp_backend/ijim_rdp_be.h"
#include "rsp_exec/ijim_rspexec.h"

#ifdef IJIM_PLAY566_BUILT
#include <SDL3/SDL.h>
#ifdef IJIM_IMGUI_HAVE_VULKAN
#include <vulkan/vulkan.h>
#include <SDL3/SDL_vulkan.h>
#endif
#include "ijim_stick_map.h"     /* [analogStickPathSTIK593] host->wire law  */
#include "ijim_pad_merge.h"     /* [gamepadWsiParityCureGWPC825] merge law  */
#include "ijim_gamedata_law.h"  /* [ownerMenuUiOUM829] title/speed/bindings */
#include "ijim_window_layout_law.h" /* aspect-preserving letterbox fit      */
#include "play566_imgui.h"      /* Dear ImGui + SDL3 menu & stats UI        */
#include "play566_audio.h"      /* [menuParity] live gain/mute setters      */
#endif

/* OSContPad.button CONT_* bit values (libultra PR/os_cont.h; layout law as
 * cited in src/l2_substrate/si.h and mirrored from the read-only hardware
 * reference ~/git_repos/ares/ares/n64/controller/gamepad/gamepad.cpp read()
 * bit(16..31) map). Buttons via the [trigPipelineT186] seam; sticks via the
 * sibling [analogStickPathSTIK593] seam (si.h wire law: out[2]=s8 X right+,
 * out[3]=s8 Y down+). Host->wire mapping law lives in ijim_stick_map.h. */
#define P566_A       0x8000u
#define P566_B       0x4000u
#define P566_Z       0x2000u   /* os_cont.h calls this CONT_G                 */
#define P566_START   0x1000u
#define P566_UP      0x0800u
#define P566_DOWN    0x0400u
#define P566_LEFT    0x0200u
#define P566_RIGHT   0x0100u
#define P566_L       0x0020u
#define P566_R       0x0010u
#define P566_CU      0x0008u   /* ares gamepad.cpp:190-195 read(): bit(19)=Cup */
#define P566_CD      0x0004u   /*                                   bit(18)   */
#define P566_CL      0x0002u   /*                                   bit(17)   */
#define P566_CR      0x0001u   /*                                   bit(16)   */

typedef struct {
    int      state;              /* 0 inert | 1 armed | -1 refused            */
    int      reg_attempts;       /* must stay 0 in every off-world run        */
    uint32_t mask;               /* live CONT_* snapshot (same-thread access) */
    unsigned pad_edges, pad_edge_drop;
    /* [analogStickPathSTIK593] live stick displacement (wire-domain s8,
     * X right+ / Y down+) sampled at the SAME cadence as the button mask. */
    volatile int8_t stick_x, stick_y;
    unsigned stick_edges, stick_edge_drop;
    double   stick_dz;           /* axial deadzone fraction (arm-time env)   */
    int      stick_demo;         /* 1 = declared synthetic demo displacement */
    int8_t   stick_demo_x, stick_demo_y;
    int      pad_seam_other;   /* 1 = button seam owned by timeline (don't re-assert btn) */
    int      stick_seam_other; /* 1 = stick seam owned by timeline (don't clobber stick) */
    unsigned key_evs;              /* SDL KEYDOWN witnesses (chain proof)    */
    char     refuse[160];
    /* camera side (mirrors captureHarnessAI228 fc_on_raise sequencing)      */
    uint64_t kick_fed, feed_brackets, feed_cmds, feed_refused, evicted;
    ijim_si_state_t *si;             /* saved at arm for the reply witness   */
    uint64_t fields_raised, scan_ok, scan_refused, frames_presented;
    unsigned cur_w, cur_h;
    /* pacing (declared INTERACTIVE exception; host clock paces ITERATIONS
     * only — zero guest-visible cell is ever derived from it)                */
    uint64_t        t_first_field_ns;/* anchored at first observed raise      */
    int             pace_off;
    long            reanchors;
} play566_st_t;
static play566_st_t g_p;

/* [kbdLayoutKeycode] Held-keycode set (layout-translated SDL keycodes from
 * KEY_DOWN/KEY_UP events). SDL_GetKeyboardState is POSITIONAL (scancodes):
 * on QWERTZ the keycap-Z sends scancode 28 (US-Y), so letter-bound actions
 * (Z=duck) never fire from the keycap. sample_input() additionally matches
 * bindings' printable key_x11 slots (ASCII == SDLK_ for letters) against
 * this set, making letter actions layout-independent. WASD stays positional
 * via the kbdUncond skip law. */
static uint8_t g_held_keycode[1024];

/* ---------------------------------------------------------------------------
 * [saveEepromAndStatesUi] STATE REQUEST QUEUE + UI-PREFS SINGLETON.
 * Compiled in EVERY gate state (common section): the queue is one kind int +
 * two fixed buffers; take/has refuse while the module never armed (g_p.state
 * != 1), preserving the inertness law byte-for-byte on headless legs. */
static int  g_state_req_kind;
static char g_state_req_path[1024];
static char g_state_req_label[128];

int play566_post_state_req(int kind, const char *path, const char *label)
{
	if (kind != PLAY566_STATE_REQ_SAVE && kind != PLAY566_STATE_REQ_LOAD &&
	    kind != PLAY566_STATE_REQ_EEP_SAVE)
		return 0;
	/* Clear kind first so a concurrent main-thread reader cannot observe
	 * half-written buffers while an SDL dialog worker thread posts. */
	__atomic_store_n(&g_state_req_kind, PLAY566_STATE_REQ_NONE, __ATOMIC_RELEASE);
	snprintf(g_state_req_path, sizeof g_state_req_path, "%s", path ? path : "");
	snprintf(g_state_req_label, sizeof g_state_req_label, "%s", label ? label : "");
	__atomic_store_n(&g_state_req_kind, kind, __ATOMIC_RELEASE);
	return 1;
}

int play566_has_state_req(void)
{
	const int k = __atomic_load_n(&g_state_req_kind, __ATOMIC_ACQUIRE);
	return (g_p.state == 1 && k != PLAY566_STATE_REQ_NONE) ? 1 : 0;
}

int play566_take_state_req(char *path_out, size_t path_cap,
                           char *label_out, size_t label_cap)
{
	const int kind = __atomic_load_n(&g_state_req_kind, __ATOMIC_ACQUIRE);
	if (g_p.state != 1 || kind == PLAY566_STATE_REQ_NONE)
		return PLAY566_STATE_REQ_NONE;
	if (path_out && path_cap > 0)
		snprintf(path_out, path_cap, "%s", g_state_req_path);
	if (label_out && label_cap > 0)
		snprintf(label_out, label_cap, "%s", g_state_req_label);
	g_state_req_path[0] = '\0';
	g_state_req_label[0] = '\0';
	__atomic_store_n(&g_state_req_kind, PLAY566_STATE_REQ_NONE, __ATOMIC_RELEASE);
	return kind;
}

void play566_notify_toast(const char *msg, int is_error)
{
#ifdef IJIM_PLAY566_BUILT
	play566_imgui_notify(msg, is_error);
#else
	(void)msg; (void)is_error;   /* inert: no ImGui surface exists */
#endif
}

#ifndef IJIM_PLAY566_BUILT
/* Non-SDL stub halves (the BUILT halves live beside the pacing anchors):
 * queue/prefs above are shared; only the pacing resync is SDL-shaped. */
void play566_note_state_loaded(uint64_t vi_frames)
{
	if (vi_frames > 0ull) g_p.fields_raised = vi_frames;
}
#endif

/* UI-prefs singleton: lazy load from <cfg_dir>/ui_prefs.cfg. */
static ijim_ui_prefs g_ui_prefs;
static int g_ui_prefs_loaded;

struct ijim_ui_prefs *play566_ui_prefs(void)
{
	if (!g_ui_prefs_loaded) {
		char dir[600];
		char path[720];
		ijim_cfg_dir(dir, sizeof dir);
		snprintf(path, sizeof path, "%s/ui_prefs.cfg", dir);
		(void)ijim_ui_prefs_load(path, &g_ui_prefs);  /* defaults on absence */
		g_ui_prefs_loaded = 1;
	}
	return &g_ui_prefs;
}

void play566_ui_prefs_save_now(void)
{
	char dir[600];
	char path[720];
	ijim_cfg_dir(dir, sizeof dir);
	ijim_cfg_ensure_dir(dir);
	snprintf(path, sizeof path, "%s/ui_prefs.cfg", dir);
	(void)ijim_ui_prefs_save(path, play566_ui_prefs());
}

int play566_ui_set_slot(int slot)
{
	ijim_ui_prefs *p = play566_ui_prefs();
	if (slot < 0) slot = 0;
	if (slot > 9) slot = 9;
	p->state_slot = slot;
	play566_ui_prefs_save_now();
	return slot;
}

/* ---------------------------------------------------------------------------
 * [playPosturePW571 PW-A] PRESENTATION POSTURE RESOLUTION (law in the header).
 * Compiled in BOTH gate states so the ctest truth table is config-symmetric:
 * the decision is pure env-reading with no SDL/window dependency, and the
 * non-BUILT TU still owns the arm-time refusal path that must not silently
 * mutate the backend's memo gate.
 *
 * WHY the decision lives HERE and not in the backend: the memo gate itself is
 * rdp_be_impl.cpp's (lane dirtyRegionDR572's bulk-copy territory). This front
 * end is the only component that KNOWS the run is an owner-facing interactive
 * session, so it resolves the posture and publishes it through the EXISTING
 * IJIM_PERF570_MEMO contract before calling the backend arm. Zero edits to
 * rdp_be_impl.cpp were needed for the default flip. */
static int pw571_env_asked(const char *v)
{
    return (v && v[0] != '\0' && v[0] != '0') ? 1 : 0;   /* sentinel hygiene */
}

int pw571_posture_from_env(int interactive)
{
    const char *memo  = getenv("IJIM_PERF570_MEMO");
    const char *exact = getenv("IJIM_PW571_EXACT");

    if (!interactive) {
        /* Non-interactive world (deterministic / camera / pin legs): NOTHING
         * changes vs pre-PW571. EXACT unless somebody explicitly opted into
         * the memo gate by hand, which is still a legal deliberate act. */
        return pw571_env_asked(memo) ? PW571_POSTURE_MEMO_FAST
                                    : PW571_POSTURE_EXACT;
    }
    /* Interactive world: MEMO_FAST is the official PLAY default now. */
    if (pw571_env_asked(exact))
        return PW571_POSTURE_EXACT;      /* --exact escape hatch WINS       */
    if (memo && (memo[0] == '\0' || memo[0] == '0'))
        return PW571_POSTURE_EXACT;      /* explicit engine-level disable   */
    return PW571_POSTURE_MEMO_FAST;
}

const char *pw571_posture_name(int posture)
{
    return posture == PW571_POSTURE_MEMO_FAST ? "MEMO_FAST" : "EXACT";
}

/* Publish the resolved posture through the EXISTING IJIM_PERF570_MEMO
 * contract that rdp_be_impl.cpp's arm_common() reads exactly once at arm
 * time. Returns the posture published, or -1 if setenv failed (loud: the
 * caller must not assume its decision took effect). Pure env I/O — no SDL,
 * no window, no guest state — so the ctest leaf can drive the whole
 * truth table without a display. */
int pw571_publish_posture(int interactive)
{
    const int p = pw571_posture_from_env(interactive);
#ifdef _WIN32
    if (_putenv_s("IJIM_PERF570_MEMO",
                  p == PW571_POSTURE_MEMO_FAST ? "1" : "0") != 0)
        return -1;
#else
    if (setenv("IJIM_PERF570_MEMO",
               p == PW571_POSTURE_MEMO_FAST ? "1" : "0", 1) != 0)
        return -1;
#endif
    return p;
}

/* [playPosturePW571 PW-E] Compile-time renderer build state, straight from the
 * configure verdict (PUBLIC define on the ijim_rdp_backend target). Outside the
 * IJIM_PLAY566_BUILT guard so SDL-OFF builds expose it too and the ctest leaf
 * can assert the plumbing in BOTH configs. Caveat stated honestly: a TU built
 * WITHOUT ijim_rdp_backend linked cannot see the define and would report STUB;
 * every consumer of this file (src/app play binary + the PLAY566/PERF570/PW571
 * test leaves) links that library, which is what makes the two-way answer sound. */
const char *pw571_rdp_buildstate(void)
{
#ifdef IJIM_RDP_BE_BUILT_REAL
    return "REAL";
#else
    return "STUB";
#endif
}

#ifdef IJIM_PLAY566_BUILT
/* ---------------------------------------------------------------------------
 * [playPerfPERF570-P0] STAGE ATTRIBUTION (_DBG diagnostic class; sentinel
 * IJIM_PLAY570_STAGE=1, default OFF => zero behaviour change, zero emissions).
 * Splits wall time between VI raises into named stages so optimization targets
 * are MEASURED, never guessed: dpc_feed (kick-ring walk through ijim_rdp_be_
 * dpc_range), rdp_scanout (paraLLEl rasterize+VI-filter+readback+gate handoff),
 * gate_copy (RGBA->staging memcpy), tex_upload (SDL_UpdateTexture),
 * render_present (RenderClear/Copy/Present incl SDL's vsync wait), input_pump
 * (event drain + keyboard/pad sampling outside pacing naps), pace_nap
 * (real-time grid sleep — 0 under --fast), window_title. Everything NOT in a
 * named bucket is guest/MIPS/green-thread execution by subtraction and is
 * reported as guest_exec_resid. Observation-only: host clock paces NOTHING
 * here (pacing itself remains the declared INTERACTIVE exception); no guest-
 * visible cell derives from these timers. Emission law: STDERR-only.
 * ------------------------------------------------------------------------- */
typedef struct { const char *name; uint64_t ns; unsigned long calls; } perf_stage_t;
static int             g_st_on = 0;
static perf_stage_t    g_stg[] = {
    { "dpc_feed", 0, 0 },        /* kick-ring walk via ijim_rdp_be_dpc_range   */
    { "rdp_scanout", 0, 0 },     /* ijim_rdp_be_scanout() call (parent)        */
    { "gate_copy", 0, 0 },       /*   sub: RGBA->staging memcpy (in gate cb)   */
    { "tex_upload", 0, 0 },      /*   sub: SDL_UpdateTexture                   */
    { "render_present", 0, 0 },  /*   sub: RenderClear/Copy/Present (+vsync)   */
    { "window_title", 0, 0 },    /*   sub: SDL_SetWindowTitle                  */
    { "pump_total", 0, 0 },      /* whole play566_pump() body                  */
    { "pace_nap", 0, 0 },        /* real-time grid sleep (0 under --fast)      */
    { "field_span_total", 0, 0 },/* raise-entry K -> raise-entry K+1 wall      */
};
enum { ST_FEED=0, ST_SCAN, ST_GATECP, ST_UPLO, ST_PRES, ST_TITLE,
       ST_PUMP, ST_PACE, ST_SPAN, ST_N };
static uint64_t        g_prev_raise_ns = 0;   /* entry stamp of last raise      */
static uint64_t        g_span_min = ~0ull, g_span_max = 0;

static uint64_t perf570_now(void)
{ return SDL_GetTicksNS(); }
static void perf570_add(int idx, uint64_t t0)
{ if (g_st_on) { g_stg[idx].ns += perf570_now() - t0; g_stg[idx].calls++; } }


/* ---- SDL3 + Dear ImGui surface -------------------------------------------*/
static SDL_Window   *g_win;
static SDL_Renderer *g_ren;
static SDL_Texture  *g_tex;          /* recreated on dims change (mode law)  */
static SDL_Gamepad  *g_pad;
static uint8_t      *g_stage;        /* RGBA staging copied out of the gate  */
static unsigned      g_stage_cap;
static int           g_frame_ready;  /* staged bytes awaiting present        */
static unsigned      g_ready_w, g_ready_h;
static int           g_quit;
static int           g_paused;   /* [menuParity] Game>Pause (engine-thread only) */
static int           g_direct_vk;    /* 1 = direct Vulkan WSI swapchain (zero readback) */
static int           g_fullscreen;   /* 1 = SDL3 fullscreen active           */
static int           g_win_size_dirty;
static uint64_t      g_win_size_dirty_ms;
static uint64_t      g_last_ui_present_ns;
static uint64_t      g_pace_anchor_ns;
static uint64_t      g_pace_anchor_field;
static uint64_t      g_pace_last_per;
static int           g_pace_was_unpaced;

/* [saveEepromAndStatesUi] Live-load pacing resync (BUILT half): dropping the
 * anchor forces pace_after_field() to start a fresh grid at the restored
 * field count — no stall (anchor 0) and no race (fields synced). */
void play566_note_state_loaded(uint64_t vi_frames)
{
	g_pace_anchor_ns = 0ull;
	g_pace_anchor_field = 0ull;
	g_pace_was_unpaced = 1;
	if (vi_frames > 0ull) g_p.fields_raised = vi_frames;
}

/* [saveEepromAndStatesUi] Quick-save/load slot path + toast label helpers. */
static void play566_slot_req(int kind)
{
	char path[1024];
	char label[64];
	const int slot = play566_ui_prefs()->state_slot;
	ijim_storage_slot_path(ijim_rdp_be_menu_storage(), slot,
	                       path, sizeof path);
	snprintf(label, sizeof label, "Slot %d", slot);
	(void)play566_post_state_req(kind, path, label);
}

static void play566_slot_select(int slot)
{
	char msg[64];
	const int s = play566_ui_set_slot(slot);
	snprintf(msg, sizeof msg, "Active slot: Slot %d", s);
	play566_notify_toast(msg, 0);
}

/* [playableDrive] Wall-clock input-poll rate limiter (10 ms => <=100 Hz):
 * Under F8 turbo / unpaced bursts, guest basic blocks execute far faster than
 * real time, so counter-only throttling floods the windowing system with
 * event polls on the main CPU thread. Gating non-nap poll sites by monotonic
 * SDL3 ticks guarantees <=10 ms F8/ESC/input latency across Linux & Windows. */
static uint64_t g_last_input_poll_ns;
#define PLAY566_POLL_MIN_NS 10000000ull
static int play566_input_poll_due(void)
{
    uint64_t now = SDL_GetTicksNS();
    if (g_last_input_poll_ns != 0ull &&
        now >= g_last_input_poll_ns &&
        (now - g_last_input_poll_ns) < PLAY566_POLL_MIN_NS)
        return 0;
    g_last_input_poll_ns = now;
    return 1;
}

/* ---- [titleMenuQuitCureTMQ810] resident-shape census (_DBG class ----------
 * sentinel IJIM_DBG_TMQ810; unset => zero stderr bytes, behavior identical).
 * The owner defect: WM_DELETE latches platform.quit correctly in the title-
 * menu era ([wda802-xclose] fires -> QUIT) yet no "[play566] OWNER-QUIT
 * accepted" ever prints and fields keep running — i.e. something between the
 * latch site and main.c's done-goto stops executing. These counters separate
 * the two candidate shapes WITHOUT a debugger: step_top (strong-defined in
 * src/app/main.c at BOUNDARY 1) frozen while tick advances = the between-
 * bodies driver starved by a resident chain; tailx advancing meanwhile names
 * ijim_exec_tramp_run's successor drain as that chain. Weak fallbacks here so
 * the standalone test_play566_inertness link shape (no main.o) still builds. */
uint64_t tmq810_step_top_count(void);
uint64_t tmq810_tail_xfer_count(void);
#if defined(__GNUC__) || defined(__clang__)
__attribute__((weak)) uint64_t tmq810_step_top_count(void) { return ~0ull; }
__attribute__((weak)) uint64_t tmq810_tail_xfer_count(void) { return ~0ull; }
#endif
static int tmq810_dbg_on(void)
{
    static int s = -1;
    if (s < 0) s = getenv("IJIM_DBG_TMQ810") ? 1 : 0;
    return s;
}
static unsigned long long g_tmq810_pump_calls;   /* play566_pump() entries     */
static unsigned long long g_tmq810_quit_reports;/* pump calls setting quit_out */

static void sample_input(void);   /* fwd: pacing slices refresh the pad mask */

static void play566_toggle_fullscreen(void)
{
    g_fullscreen = g_fullscreen ? 0 : 1;
    if (g_win)
        SDL_SetWindowFullscreen(g_win, g_fullscreen ? true : false);
}

static void play566_apply_speed(int mult)
{
    ijim_rdp_be_menu_set_speed(mult);
    if (g_ren) {
        const int vsync = ijim_rdp_be_turbo_active() ? 0 : 1;
        if (!SDL_SetRenderVSync(g_ren, vsync))
            fprintf(stderr, "[thk789] SDL_SetRenderVSync refused err='%s'\n",
                    SDL_GetError());
    }
}

static void play566_tick_imgui(void)
{
    play566_imgui_frame_info_t info;
    memset(&info, 0, sizeof info);
    info.game_w           = g_p.cur_w ? g_p.cur_w : g_ready_w;
    info.game_h           = g_p.cur_h ? g_p.cur_h : g_ready_h;
    info.fields_raised    = g_p.fields_raised;
    info.frames_presented = g_p.frames_presented;
    info.direct_vk        = g_direct_vk;
    info.fullscreen       = g_fullscreen;
    info.turbo_on         = ijim_rdp_be_turbo_active();
    info.speed_mult       = ijim_rdp_be_menu_speed();
    info.paused           = g_paused;
    info.volume           = play566_audio_gain();
    info.mute             = play566_audio_mute();
    info.widescreen       = play566_ui_prefs()->widescreen;
    info.pad_name         = g_pad ? SDL_GetGamepadName(g_pad) : NULL;
    info.device_name      = ijim_rdp_be_device_name();

    play566_imgui_actions_t act;
    play566_imgui_build_frame(&info, &act);
    if (act.request_quit) {
        fprintf(stderr, "[quit-trace] ImGui Exit menu fields=%llu host_ms=%llu\n",
                (unsigned long long)g_p.fields_raised,
                (unsigned long long)SDL_GetTicks());
        g_quit = 1;
    }
    if (act.request_toggle_fullscreen)
        play566_toggle_fullscreen();
    if (act.request_set_speed >= 0)
        play566_apply_speed(act.request_set_speed);
    /* [menuParity] pause / widescreen / volume / mute (pc_port parity) */
    if (act.request_pause) {
        g_paused = g_paused ? 0 : 1;
        if (!g_paused) g_pace_was_unpaced = 1;   /* re-anchor pacing grid */
        fprintf(stderr, "[play566] PAUSE %s (menu)\n", g_paused ? "ON" : "OFF");
    }
    if (act.request_widescreen >= 0) {
        play566_ui_prefs()->widescreen = act.request_widescreen ? 1 : 0;
        if (g_win) {
            const int nw = act.request_widescreen ? 1280 : 640;
            const int nh = act.request_widescreen ? 720 : 526;
            SDL_SetWindowSize(g_win, nw, nh);
            play566_ui_prefs()->win_w = nw;
            play566_ui_prefs()->win_h = nh;
            play566_ui_prefs_save_now();
            g_win_size_dirty = 0;
        } else {
            play566_ui_prefs_save_now();
        }
    }
    if (act.request_volume >= 0) {
        play566_audio_set_gain(act.request_volume);
        play566_ui_prefs()->volume = act.request_volume;
        play566_ui_prefs_save_now();
    }
    if (act.request_mute >= 0) {
        play566_audio_set_mute(act.request_mute);
        play566_ui_prefs()->mute = act.request_mute;
        play566_ui_prefs_save_now();
    }
}

/* One SDL3 event drain pass (used by BOTH Direct-VK SDL3+Vulkan+ImGui AND
 * SDL3 Renderer+ImGui paths). Safe from between-bodies pump, midbody quit
 * service, and pacing sleep slices (touches host-side handles only). */
static void drain_events(const char *site)
{
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        play566_imgui_process_event(&ev);
        switch (ev.type) {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            fprintf(stderr, "[quit-trace] %s site=%s fields=%llu pump_calls=%llu host_ms=%llu\n",
                    ev.type == SDL_EVENT_QUIT ? "SDL_EVENT_QUIT" : "WINDOW_CLOSE_REQUESTED",
                    site ? site : "?",
                    (unsigned long long)g_p.fields_raised,
                    (unsigned long long)g_tmq810_pump_calls,
                    (unsigned long long)SDL_GetTicks());
            if (!g_quit && tmq810_dbg_on())
                fprintf(stderr, "[tmq810-dbg] QUIT-LATCH site=%s via=SDL_EVENT_QUIT "
                        "pump_calls=%llu\n", site, g_tmq810_pump_calls);
            g_quit = 1;
            break;
        case SDL_EVENT_WINDOW_RESIZED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            if (g_win) {
                const SDL_WindowFlags wf = SDL_GetWindowFlags(g_win);
                if (!g_fullscreen &&
                    (wf & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MINIMIZED)) == 0) {
                    int ww = 0, wh = 0;
                    SDL_GetWindowSize(g_win, &ww, &wh);
                    if (ww >= 320 && ww <= 7680 && wh >= 240 && wh <= 4320) {
                        ijim_ui_prefs *up = play566_ui_prefs();
                        if (up->win_w != ww || up->win_h != wh) {
                            up->win_w = ww;
                            up->win_h = wh;
                            g_win_size_dirty = 1;
                            g_win_size_dirty_ms = SDL_GetTicks();
                        }
                    }
                }
            }
            if (g_direct_vk && g_win) {
                int pw = 0, ph = 0;
                SDL_GetWindowSizeInPixels(g_win, &pw, &ph);
                if (pw > 0 && ph > 0)
                    ijim_rdp_be_wsi_notify_resize((unsigned)pw, (unsigned)ph);
            }
            break;
        case SDL_EVENT_KEY_DOWN:
            if (ev.key.key >= 0 && ev.key.key < 1024)
                g_held_keycode[ev.key.key] = 1u;
            if (ev.key.key == SDLK_ESCAPE) {
                if (!play566_imgui_handle_escape()) {
                    fprintf(stderr, "[quit-trace] ESC imgui-declined fields=%llu host_ms=%llu\n",
                            (unsigned long long)g_p.fields_raised,
                            (unsigned long long)SDL_GetTicks());
                    g_quit = 1;
                }
            } else if (ev.key.key == SDLK_F11 && !ev.key.repeat) {
                play566_toggle_fullscreen();
            } else if (ev.key.key == SDLK_F8 && !ev.key.repeat) {
                const int cur = ijim_rdp_be_menu_speed();
                const int nxt = (cur == IJIM_SPEED_2X && !ijim_rdp_be_turbo_active())
                                    ? IJIM_SPEED_1X : IJIM_SPEED_2X;
                play566_apply_speed(nxt);
            } else if (!ev.key.repeat && play566_imgui_handle_key_capture(ev.key.scancode)) {
                /* consumed by Controls rebind listener */
            } else if (!ev.key.repeat &&
                       !play566_imgui_want_capture_keyboard()) {
                /* [saveEepromAndStatesUi] Live save-state hotkeys. F5 quick
                 * save, F7 quick load, F6/Shift+F6 cycle slot, Ctrl+0..9
                 * select slot, Ctrl+S/Ctrl+L file dialogs. The rebind
                 * capture above wins while armed (want_capture covers it). */
                const int slot = play566_ui_prefs()->state_slot;
                if (ev.key.key == SDLK_P) {
                    /* [menuParity] pause hotkey (pc_port parity; menu item
                     * carries the same "P" shortcut label) */
                    g_paused = g_paused ? 0 : 1;
                    if (!g_paused) g_pace_was_unpaced = 1;
                    fprintf(stderr, "[play566] PAUSE %s (hotkey)\n", g_paused ? "ON" : "OFF");
                } else if (ev.key.key == SDLK_F5) {
                    play566_slot_req(PLAY566_STATE_REQ_SAVE);
                } else if (ev.key.key == SDLK_F7) {
                    play566_slot_req(PLAY566_STATE_REQ_LOAD);
                } else if (ev.key.key == SDLK_F6) {
                    play566_slot_select((ev.key.mod & SDL_KMOD_SHIFT)
                                        ? (slot + 9) % 10 : (slot + 1) % 10);
                } else if ((ev.key.mod & SDL_KMOD_CTRL) &&
                           ev.key.key == SDLK_S) {
                    play566_imgui_open_save_dialog();
                } else if ((ev.key.mod & SDL_KMOD_CTRL) &&
                           ev.key.key == SDLK_L) {
                    play566_imgui_open_load_dialog();
                } else if ((ev.key.mod & SDL_KMOD_CTRL) &&
                           ev.key.key >= SDLK_0 && ev.key.key <= SDLK_9) {
                    play566_slot_select((int)(ev.key.key - SDLK_0));
                }
            }
            if (g_p.key_evs < 64u) {
                g_p.key_evs++;
                sample_input();
                fprintf(stderr, "[pad566] KEYEV dn sc=%u mask_now=0x%04X\n",
                        (unsigned)ev.key.scancode, (unsigned)g_p.mask);
            }
            break;
        case SDL_EVENT_KEY_UP:
            if (ev.key.key >= 0 && ev.key.key < 1024)
                g_held_keycode[ev.key.key] = 0u;
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            if (!g_pad) {
                g_pad = SDL_OpenGamepad(ev.gdevice.which);
                if (g_pad)
                    fprintf(stderr, "[play566] CONTROLLER bound: '%s'\n",
                            SDL_GetGamepadName(g_pad));
            }
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            if (g_pad && ev.gdevice.which == SDL_GetGamepadID(g_pad)) {
                SDL_CloseGamepad(g_pad);
                g_pad = NULL;
                fprintf(stderr, "[play566] CONTROLLER removed\n");
            }
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            (void)play566_imgui_handle_pad_capture((int)ev.gbutton.button);
            break;
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
            if (play566_imgui_want_capture_keyboard()) {
                const int ax = (int)ev.gaxis.axis;
                const int v  = (int)ev.gaxis.value;
                if (ax == SDL_GAMEPAD_AXIS_LEFT_TRIGGER && v > 18000)
                    (void)play566_imgui_handle_pad_capture(IJIM_PAD_LTRIGGER);
                else if (ax == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER && v > 18000)
                    (void)play566_imgui_handle_pad_capture(IJIM_PAD_RTRIGGER);
                else if (ax == SDL_GAMEPAD_AXIS_RIGHTY && v < -20000)
                    (void)play566_imgui_handle_pad_capture(IJIM_PAD_RSTICK_U);
                else if (ax == SDL_GAMEPAD_AXIS_RIGHTY && v > 20000)
                    (void)play566_imgui_handle_pad_capture(IJIM_PAD_RSTICK_D);
                else if (ax == SDL_GAMEPAD_AXIS_RIGHTX && v < -20000)
                    (void)play566_imgui_handle_pad_capture(IJIM_PAD_RSTICK_L);
                else if (ax == SDL_GAMEPAD_AXIS_RIGHTX && v > 20000)
                    (void)play566_imgui_handle_pad_capture(IJIM_PAD_RSTICK_R);
            }
            break;
        default:
            break;
        }
    }
    if (g_win_size_dirty && (SDL_GetTicks() - g_win_size_dirty_ms) >= 400u) {
        g_win_size_dirty = 0;
        play566_ui_prefs_save_now();
    }
    if (g_direct_vk)
        play566_tick_imgui();
}

/* FIELD-GRANULARITY INTERACTIVE pacing (L1 post-mortem fix): the old design
 * slept at EVERY between-bodies pump (~22k pumps/field) with a field-grid
 * anchor — every pump past 0.5 s behind re-anchored +1 s, an unbounded drift
 * storm (measured reanchors=1970780 of ~4M steps). The grid is defined in
 * FIELDS, so it may only be enforced once per FIELD EVENT: called exactly
 * once per observed VI raise, we sleep until t_first_field + K*(1/60). If the
 * engine cannot sustain 60 fields/s wall (common here: lavapipe software RDP),
 * ONE bounded re-anchor per field keeps latency sane without racing ahead.
 * Host clock paces HOST SLEEP only — zero guest-visible cell derives from it
 * (declared INTERACTIVE exception, SIMULATED-CLOCK LAW). Event drain + input
 * sample run inside sleep slices so the window stays responsive mid-field. */
static void pace_after_field(void)
{
    /* [turboHotkeyTHK789] env NOPACE snapshot OR live runtime turbo (F8). The
     * pacer is re-queried EVERY field event, so a flip takes effect on the very
     * next field — no relaunch needed. */
    if (g_p.pace_off || ijim_rdp_be_turbo_active() ||
        g_p.fields_raised == 0ull) {
        g_pace_was_unpaced = 1;
        return; /* pre-first or turbo: fast */
    }
    /* [ownerMenuUiOUM829] Speed multiplier from the Game menu (1x/2x/4x;
     * unlimited rides the turbo early-return above). The field-grid period
     * shrinks by the multiplier so 2x advances 2 fields per 60 Hz present
     * and 4x advances 4. SIMULATED-CLOCK LAW: this changes ONLY the host
     * wall-clock pacing target (the declared INTERACTIVE exception); zero
     * guest-visible cell derives from it. 1x == the historical 1e9/60.
     *
     * Anchor relative to (g_pace_anchor_ns, g_pace_anchor_field) rather than
     * field 0: SDL3's SDL_GetTicksNS() starts at 0 on SDL_Init(), so clamping
     * t_first_field_ns - early to 0 after a Turbo/4x burst previously left
     * target permanently > n + 0.5s and skipped every subsequent nap! */
    const uint64_t per = ijim_speed_pace_per_ns(ijim_rdp_be_menu_speed());
    if (per == 0ull) {
        g_pace_was_unpaced = 1;
        return;
    }
    uint64_t n = SDL_GetTicksNS();
    if (g_pace_anchor_ns == 0ull || g_pace_was_unpaced ||
        per != g_pace_last_per || g_p.fields_raised < g_pace_anchor_field) {
        g_pace_anchor_ns    = n;
        g_pace_anchor_field = g_p.fields_raised;
        g_pace_last_per     = per;
        g_pace_was_unpaced  = 0;
        if (g_p.fields_raised > 1ull) g_p.reanchors++;
        return;                            /* start fresh grid at this field */
    }
    uint64_t target = g_pace_anchor_ns
                    + (g_p.fields_raised - g_pace_anchor_field) * per;
    if (target > n + 500000000ull || n > target + 500000000ull) {
        g_pace_anchor_ns    = n;
        g_pace_anchor_field = g_p.fields_raised;
        g_p.reanchors++;
        return;                            /* >0.5s drift: clean re-anchor   */
    }
    for (;;) {
        drain_events("nap");                       /* live quit/hotplug/input */
        sample_input();
        if (ijim_rdp_be_turbo_active() || g_quit) break; /* turbo/quit cuts nap */
        n = SDL_GetTicksNS();
        if (target <= n) break;
        uint64_t d = target - n;
        if (d > 20000000ull) d = 20000000ull;      /* <=20 ms per slice       */
        SDL_DelayNS(d);
    }
}

/* FG553 pre-encode write-gate tap: receives the RAW post-scanout RGBA buffer
 * — byte-for-byte what the PNG encoder would have written (see ijim_rdp_be.h
 * law). Copy into staging for display, then return 0 so NO file is written
 * (the interactive leg keeps zero PNG churn; every displayed frame still
 * rides the [play566] FIELD stderr witness). */
static int play566_gate(const ijim_rdp_be_gate_img_t *img, void *user)
{
    (void)user;
    const size_t need = (size_t)img->w * img->h * 4u;
    if (need > g_stage_cap) {
        uint8_t *nb = (uint8_t *)realloc(g_stage, need);
        if (!nb) return 0;                        /* honest skip, never crash */
        g_stage = nb; g_stage_cap = (unsigned)need;
    }
    const uint64_t t_cp0 = g_st_on ? perf570_now() : 0;      /* [perf570] */
    memcpy(g_stage, img->rgba, need);
    perf570_add(ST_GATECP, t_cp0);                           /* [perf570] */
    g_ready_w = img->w; g_ready_h = img->h;
    g_frame_ready = 1;
    return 0;                                      /* skip encode/write        */
}

static void present_staged(void); /* fwd: present inside on_raise on SDL3 path */

/* VI coincidence raise observer (same seam fieldcap registers): feed every
 * DPC bracket the ROM produced since the last field through the modelled RDP
 * walker, THEN scan out. Sequence mirrors captureHarnessAI228 fc_on_raise
 * (feedWallCF372 CF1 order: feed -> scanout). Observation posture identical;
 * our only extra writes are SDL host-side uploads. */
static void play566_on_raise(uint64_t ordinal, uint64_t tick)
{
    const uint64_t field = ordinal - 1u;           /* capseam K->K-1 law      */
    if (g_p.fields_raised == 0ull)
        g_p.t_first_field_ns = SDL_GetTicksNS();
    g_p.fields_raised++;

    /* [perf570] P0 attribution: raise-entry-to-entry wall + stage stamps.   */
    const uint64_t t_raise = g_st_on ? perf570_now() : 0;
    if (g_st_on && g_prev_raise_ns != 0ull) {
        const uint64_t sp = t_raise - g_prev_raise_ns;
        g_stg[ST_SPAN].ns += sp; g_stg[ST_SPAN].calls++;
        if (sp < g_span_min) g_span_min = sp;
        if (sp > g_span_max) g_span_max = sp;
    }
    g_prev_raise_ns = t_raise;

    const uint32_t *io   = ijim_devwin_vi_io_view();
    const unsigned  mask = ijim_devwin_vi_io_written_mask();

    ijim_rdp_be_vi_t vi;
    memset(&vi, 0, sizeof vi);
    vi.control      = io[0];
    vi.origin_bytes = io[1] & 0x00FFFFFFu;
    vi.width_px     = io[2] & 0x00000FFFu;
    vi.v_sync       = io[6];
    vi.h_start_reg  = io[9];
    vi.v_start_reg  = io[10];
    vi.x_scale_reg  = io[12];
    vi.y_scale_reg  = io[13];
    vi.have_control = (mask >> 0)  & 1u;
    vi.have_origin  = (mask >> 1)  & 1u;
    vi.have_width   = (mask >> 2)  & 1u;
    vi.have_v_sync  = (mask >> 6)  & 1u;
    vi.have_h_start = (mask >> 9)  & 1u;
    vi.have_v_start = (mask >> 10) & 1u;
    vi.have_x_scale = (mask >> 12) & 1u;
    vi.have_y_scale = (mask >> 13) & 1u;
#if defined(IJIM_RDP_BE_VI_WORD4_FEED)
    /* [wsiDeintArmingAutopsyCureWDA802] SHIP-PATH WORD-4 FEED (owner half-black
     * scanline autopsy 2026-12-03): this front-end built VI words 0..13 but never
     * word 4, so fpb786_select_bob's anchor attestation failed EVERY field and
     * BOTH deinterlacers (FPB786 bob + shipped WEAVE default) stayed inert under
     * the owner's finger while every census/selftest posture (which fills word 4
     * directly: ijim_fieldcap.c:1181, feedI/rdp_be_causal selftests) stayed green.
     * Feed law VERBATIM per main.c organic pick ([of92]): attest the substrate's
     * OWN simulated scanline machine via pure-observer devwin peeks (ic15/vif612
     * law: no advance, no billing, zero guest writes), gated by ctr_live() —
     * unattested stays have_=0 (NO GUESSING preserved). Rung-2 plumbing of REAL
     * device-window state between existing seams; presentation pixels only. */
    vi.have_v_current_line = ijim_devwin_vi_ctr_live() ? 1 : 0;
    vi.v_current_line_reg = ijim_devwin_vi_vcurrent_line_peek();
#endif

    /* [perf570] dpc_feed stage window ---------------------------------------*/
    const uint64_t t_feed0 = g_st_on ? perf570_now() : 0;
    /* [fastDefaultGuardbind] Single rd_view_in() across this field's kick
     * drain + scanout (zero guest CPU writes occur between kicks). */
    ijim_rdp_be_dpc_batch_begin();
    /* [play566] incremental kick feed (ring-guard law per bracketResumeBRK565) */
    {
        ijim_rspexec_async_sync();
        const uint64_t kt = ijim_rspexec_dpc_kick_total();
        /* [saveLoadFreezeFix TRACE] env-gated feed-cursor witness: names the
         * kt-vs-kick_fed relation every field (post-load starvation trace). */
        { static int ktr = -1; if (ktr < 0) ktr = getenv("IJIM_DBG_KICKTRACE") ? 1 : 0;
          if (ktr) fprintf(stderr, "[kicktrace] f=%llu tick=%llu kt=%llu kick_fed=%llu delta=%lld\n",
                           (unsigned long long)field, (unsigned long long)tick,
                           (unsigned long long)kt, (unsigned long long)g_p.kick_fed,
                           (long long)kt - (long long)g_p.kick_fed); }
        /* [saveLoadFreezeFix] Live-load cursor resync: rx_dpc_ckpt_load
         * restores the producer total C_KICKS to the savepoint value and
         * zeroes the kick ring, but this host cursor is not part of the
         * checkpoint. Without resync, kt < kick_fed for as many fields as
         * the save->load span originally took to emit (measured 754 fields
         * Linux llvmpipe / 659 fields owner Windows): no bracket feeds, the
         * presented frame never advances. kt<cursor can only mean a restore
         * rewound the producer (ring contents are gone either way), so
         * re-anchor to kt exactly like the eviction clamp below. */
        if (kt < g_p.kick_fed) {
            fprintf(stderr, "[saveLoadFreezeFix] KICKRESYNC site=play566-sdl kt=%llu kick_fed=%llu f=%llu tick=%llu\n",
                    (unsigned long long)kt, (unsigned long long)g_p.kick_fed,
                    (unsigned long long)field, (unsigned long long)tick);
            g_p.kick_fed = kt;
        }
        if (kt > g_p.kick_fed) {
            const uint64_t ring = (uint64_t)ijim_rspexec_dpc_kick_ring();
            if (ring != 0u && kt - g_p.kick_fed > ring) {
                g_p.evicted += kt - g_p.kick_fed - ring;
                g_p.kick_fed = kt - ring;
            }
            for (uint64_t k = g_p.kick_fed; k < kt; k++) {
                uint32_t ks = 0, ke = 0;
                if (ijim_rspexec_dpc_kick_get(k, &ks, &ke) != 0) {
                    g_p.evicted++; continue;
                }
                if (ke <= ks) continue;
                /* [bfc742 WIRING COMPLETION, dgl775+ODKF776] FETCH-IMMEDIACY
                 * on the INTERACTIVE feed (Linux loop): adopt the operand bytes
                 * the DPC model latched at this bracket's DPC_END instant
                 * instead of walk-time reads of heap bytes the RSP may already
                 * have overwritten. BFC742 cured the fieldcap (ijim_fieldcap.c
                 * fc_feed_new_kicks) and main.c sites but MISSED this one, so
                 * under IJIM_PLAY566_INTERACTIVE the walker consumed STALE ring
                 * bytes -- root cause of the f856/f857 scatter: word pair
                 * [FFFFFFFF,FFFF0000] (guest 0x40751D10, RSP-overwritten) mis-
                 * framed as SetColorImage base 0x007F0000. Pattern is verbatim
                 * per the fieldcap law incl. uncertified(nwords==0)->legacy
                 * fallback. */
                const uint32_t *kw = NULL; unsigned knw = 0;
                ijim_rspexec_dpc_kick_get_captured(k, &kw, &knw);
                ijim_rdp_be_span_overlay_t ov;
                ov.words = kw; ov.base_vaddr = ks; ov.nwords = knw;
                uint32_t dcur = 0;
                long n = kw ? ijim_rdp_be_dpc_range_ex(ks, ke, &dcur, &ov)
                            : ijim_rdp_be_dpc_range(ks, ke, &dcur);
                if (n > 0) { g_p.feed_brackets++; g_p.feed_cmds += (unsigned)n; }
                else         g_p.feed_refused++;
            }
            g_p.kick_fed = kt;
        }
    }
    perf570_add(ST_FEED, t_feed0);

    char png[256] = "";
    unsigned w = 0, h = 0;
    const uint64_t t_scan0 = g_st_on ? perf570_now() : 0;   /* [perf570] */
    const int rc = ijim_rdp_be_scanout((unsigned)field, &vi,
                                       png, sizeof png, &w, &h);
    ijim_rdp_be_dpc_batch_end();
    perf570_add(ST_SCAN, t_scan0);                           /* [perf570] */
    if (rc == IJIM_RDP_BE_OK) {
        g_p.scan_ok++;
        if (w > 0u && h > 0u) { g_p.cur_w = w; g_p.cur_h = h; }
    } else {
        g_p.scan_refused++;
    }
    if (!g_direct_vk)
        play566_imgui_note_sdl_vi(g_p.fields_raised);
    if (play566_input_poll_due()) {
        drain_events("field");
        sample_input();
    }
    if (!g_direct_vk)
        present_staged();
    fprintf(stderr, "[play566] FIELD f=%llu tick=%llu scan_rc=%d dims=%ux%u "
            "io={ctrl=0x%08X orig=0x%06X hwidth=%u} new_brk=%llu cum_tri=%llu\n",
            (unsigned long long)field, (unsigned long long)tick, rc, w, h,
            io[0], io[1] & 0xFFFFFFu, io[2] & 0xFFFu,
            (unsigned long long)g_p.feed_brackets,
            (unsigned long long)ijim_rdp_be_tri_enqueue_total());
    /* [tmq810-dbg] independent host-side beat sampled from the VI-raise
     * observer (which demonstrably keeps running through the title-menu-era
     * wall): step_top/tailx/pump_calls frozen-vs-advancing here NAMES which
     * driver starved the owner-quit consumer. Sentinel-off => zero bytes.   */
    if (tmq810_dbg_on() && ((field & 255u) == 255u))
        fprintf(stderr, "[tmq810-dbg] CROSS f=%llu tick=%llu step_top=%llu "
                "tailx=%llu pump_calls=%llu quit_latched=%d\n",
                (unsigned long long)field, (unsigned long long)tick,
                (unsigned long long)tmq810_step_top_count(),
                (unsigned long long)tmq810_tail_xfer_count(),
                g_tmq810_pump_calls, g_quit);
    /* GRID NAP LAST: staged pixels for THIS field get presented by the next
     * between-bodies pump right around t_first_field + K*(1/60). */
    /* [turboHotkeyTHK789] FIELD-GRANULARITY INPUT LIVENESS UNDER TURBO: with
     * the grid naps skipped, event/keymap sampling would fall back to the
     * body-divisor pump stack alone — whose density scales with BODY rate, and
     * under dzn-heavy uncapped frames bodies stretch so far apart that hotkey
     * edges go unreadable (measured: zero polls across two injected presses).
     * Every observed VI field IS a guaranteed >=~15 Hz host-side beat, so we
     * take one full event+keymap pass here while turbo is active. Same engine
     * thread as every other WSI/Xlib touch (no new concurrency); turbo-OFF legs
     * evaluate one relaxed atomic and change nothing whatsoever. */
    /* (field-granularity input+ImGui drain already ran above via
     * play566_input_poll_due() for both Direct-VK and SDL3 Renderer paths,
     * turbo ON and OFF alike.) */
    {   /* [perf570] pace window */
        const uint64_t t_pace0 = g_st_on ? perf570_now() : 0;
        pace_after_field();
        perf570_add(ST_PACE, t_pace0);
    }
}

/* [gamepadWsiParityCureGWPC825] Read the bound SDL3 gamepad into the
 * merge-law inputs: a CONT_* button mask driven by the live bindings table
 * plus raw left-stick host axes (SDL3 LEFTX/LEFTY are right+/down+, matching
 * N64 wire signs). Shared by BOTH Direct-VK and SDL3 Renderer paths. */
static int gwpc825_pad_input_held(SDL_Gamepad *pad, int code)
{
    if (!pad || code < 0) return 0;
    if (code < SDL_GAMEPAD_BUTTON_COUNT)
        return SDL_GetGamepadButton(pad, (SDL_GamepadButton)code) ? 1 : 0;
    switch (code) {
    case IJIM_PAD_LTRIGGER:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 16384;
    case IJIM_PAD_RTRIGGER:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 16384;
    case IJIM_PAD_RSTICK_U:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) < -14746;
    case IJIM_PAD_RSTICK_D:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) > 14746;
    case IJIM_PAD_RSTICK_L:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) < -14746;
    case IJIM_PAD_RSTICK_R:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) > 14746;
    default:
        return 0;
    }
}

static void gwpc825_read_pad(uint16_t *pad_btn_out, double *hx_out, double *hy_out)
{
    const ijim_bindings *bd = ijim_rdp_be_menu_bindings();
    if (!g_pad || bd->device == IJIM_DEV_KEYBOARD)
    { *pad_btn_out = 0u; *hx_out = 0.0; *hy_out = 0.0; return; }
    uint16_t b = 0u;
    static const uint16_t act_bit[IJIM_ACT_COUNT] = {
        P566_A, P566_B, P566_Z, P566_START, P566_L,
        P566_R, P566_UP, P566_DOWN, P566_LEFT, P566_RIGHT,
        P566_CU, P566_CD, P566_CL, P566_CR
    };
    for (int a = 0; a < IJIM_ACT_COUNT; a++) {
        if (gwpc825_pad_input_held(g_pad, bd->b[a].pad_btn))
            b |= act_bit[a];
    }
    /* Keep historical X/WEST -> B secondary convenience when B is default EAST. */
    if (bd->b[IJIM_ACT_B].pad_btn == SDL_GAMEPAD_BUTTON_EAST &&
        SDL_GetGamepadButton(g_pad, SDL_GAMEPAD_BUTTON_WEST))
        b |= P566_B;
    *pad_btn_out = b;
    *hx_out = (double)SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFTX) / 32768.0;
    *hy_out = (double)SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFTY) / 32768.0;
}

static void sample_input(void)
{
    uint32_t b = 0u;
    int8_t kbd_sx = 0, kbd_sy = 0;
    const ijim_bindings *bd = ijim_rdp_be_menu_bindings();
    if (!play566_imgui_want_capture_keyboard()) {
        int nk = 0;
        const bool *kb = SDL_GetKeyboardState(&nk);
        static const uint32_t act_bit[IJIM_ACT_COUNT] = {
            P566_A, P566_B, P566_Z, P566_START, P566_L,
            P566_R, P566_UP, P566_DOWN, P566_LEFT, P566_RIGHT,
            P566_CU, P566_CD, P566_CL, P566_CR
        };
        /* [kbdUncond] UNCONDITIONAL split: WASD bound to a D-action row
         * contributes the STICK only (below), never the D-pad bit; arrows
         * keep their D-bit via this same loop and never feed the stick. */
        for (int a = 0; a < IJIM_ACT_COUNT; a++) {
            const int s0 = bd->b[a].key_sdl[0];
            const int s1 = bd->b[a].key_sdl[1];
            /* [kbdLayoutKeycode] Keycode fallback: printable key_x11 slots
             * equal SDLK_ codes for letters (layout-translated). Range-gated
             * (special keysyms >1024 ride scancodes only) and skip-law-gated
             * (WASD never re-enters as D-pad via the keycode path). */
            const int kx0 = bd->b[a].key_x11[0];
            const int kx1 = bd->b[a].key_x11[1];
            const int kc_hit =
                (kx0 >= 32 && kx0 < 1024 && g_held_keycode[kx0] &&
                 !ijim_kbd_dir_skip_x11(a, kx0)) ||
                (kx1 >= 32 && kx1 < 1024 && g_held_keycode[kx1] &&
                 !ijim_kbd_dir_skip_x11(a, kx1));
            if ((s0 >= 0 && s0 < nk && kb[s0] &&
                 !ijim_kbd_dir_skip_sdl(a, s0)) ||
                (s1 >= 0 && s1 < nk && kb[s1] &&
                 !ijim_kbd_dir_skip_sdl(a, s1)) ||
                kc_hit)
                b |= act_bit[a];
        }
        /* [kbdUncond] arrows = D-pad bits only (loop above, never here);
         * numpad + WASD = stick only. */
        const int r_held = (SDL_SCANCODE_KP_6  < nk && kb[SDL_SCANCODE_KP_6])  ||
                           (SDL_SCANCODE_D     < nk && kb[SDL_SCANCODE_D]);
        const int l_held = (SDL_SCANCODE_KP_4  < nk && kb[SDL_SCANCODE_KP_4])  ||
                           (SDL_SCANCODE_A     < nk && kb[SDL_SCANCODE_A]);
        const int u_held = (SDL_SCANCODE_KP_8  < nk && kb[SDL_SCANCODE_KP_8])  ||
                           (SDL_SCANCODE_W     < nk && kb[SDL_SCANCODE_W]);
        const int d_held = (SDL_SCANCODE_KP_2  < nk && kb[SDL_SCANCODE_KP_2])  ||
                           (SDL_SCANCODE_S     < nk && kb[SDL_SCANCODE_S]);
        if (r_held) kbd_sx = (int8_t)(kbd_sx + IJIM_STICK_KBD_MAG);
        if (l_held) kbd_sx = (int8_t)(kbd_sx - IJIM_STICK_KBD_MAG);
        /* [kbdYFlip] wire Y is FORWARD-positive (SD3 empirics;
         * ares gamepad.cpp:408 byte(0)=s8(-ay)): up/W => +, down/S => -. */
        if (u_held) kbd_sy = (int8_t)(kbd_sy + IJIM_STICK_KBD_MAG);
        if (d_held) kbd_sy = (int8_t)(kbd_sy - IJIM_STICK_KBD_MAG);
    }
    uint16_t pad_btn = 0u;
    double phx = 0.0, phy = 0.0;
    gwpc825_read_pad(&pad_btn, &phx, &phy);
    ijim_pad_src_t src;
    src.kbd_btn = (uint16_t)b;
    src.kbd_sx = kbd_sx; src.kbd_sy = kbd_sy;
    src.have_pad = (g_pad && bd->device != IJIM_DEV_KEYBOARD) ? 1 : 0;
    src.pad_btn = pad_btn; src.pad_hx = phx; src.pad_hy = phy;
    src.stick_demo = g_p.stick_demo;
    src.demo_x = g_p.stick_demo_x; src.demo_y = g_p.stick_demo_y;
    src.dz = g_p.stick_dz;
    uint16_t mb = 0u; int8_t mx = 0, my = 0;
    ijim_pad_merge(&src, &mb, &mx, &my);
    g_p.mask = (uint32_t)mb;
    g_p.stick_x = mx;
    g_p.stick_y = my;
}

static void present_staged(void)
{
    if (!g_ren) return;
    int do_ui_refresh = 0;
    if (!g_frame_ready) {
        if (!play566_imgui_needs_present() && g_p.frames_presented > 0ull)
            return;
        const uint64_t now = perf570_now();
        if (g_last_ui_present_ns != 0ull && (now - g_last_ui_present_ns) < 16000000ull)
            return;
        do_ui_refresh = 1;
    }
    if (g_frame_ready) {
        if (!g_tex || g_ready_w != g_p.cur_w || g_ready_h != g_p.cur_h) {
            if (g_tex) SDL_DestroyTexture(g_tex);
            g_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ABGR8888,
                                      SDL_TEXTUREACCESS_STREAMING,
                                      (int)g_ready_w, (int)g_ready_h);
            g_p.cur_w = g_ready_w; g_p.cur_h = g_ready_h;
            fprintf(stderr, "[play566] MODE dims=%ux%u (texture recreated)\n",
                    g_ready_w, g_ready_h);
        }
        if (g_tex) {
            const uint64_t t_up0 = g_st_on ? perf570_now() : 0;
            SDL_UpdateTexture(g_tex, NULL, g_stage, (int)(g_ready_w * 4u));
            perf570_add(ST_UPLO, t_up0);
        }
    }
    {
        const uint64_t t_pr0 = g_st_on ? perf570_now() : 0;
        play566_tick_imgui();
        unsigned top_px = 0u, bot_px = 0u;
        play566_imgui_get_insets(&top_px, &bot_px);

        int ox = 0, oy = 0;
        SDL_GetCurrentRenderOutputSize(g_ren, &ox, &oy);
        if (ox <= 0) ox = 640;
        if (oy <= 0) oy = 480;

        SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
        SDL_RenderClear(g_ren);

        if (g_tex && g_p.cur_w > 0u && g_p.cur_h > 0u) {
            const unsigned avail_h = ((unsigned)oy > top_px + bot_px)
                                         ? ((unsigned)oy - top_px - bot_px)
                                         : (unsigned)oy;
            const unsigned game_y0 = ((unsigned)oy > top_px + bot_px) ? top_px : 0u;
            int fx = 0, fy = 0;
            unsigned fw = 0, fh = 0;
            if (ijim_layout_fit((unsigned)ox, avail_h, g_p.cur_w, g_p.cur_h,
                                &fx, &fy, &fw, &fh)) {
                SDL_FRect dst;
                dst.x = (float)fx;
                dst.y = (float)(game_y0 + (unsigned)fy);
                dst.w = (float)fw;
                dst.h = (float)fh;
                if (dst.w > 0.0f && dst.h > 0.0f)
                    SDL_RenderTexture(g_ren, g_tex, NULL, &dst);
            }
        }

        play566_imgui_render_sdlrenderer(g_ren);
        SDL_RenderPresent(g_ren);
        g_last_ui_present_ns = perf570_now();
        perf570_add(ST_PRES, t_pr0);
    }
    if (g_frame_ready) {
        g_frame_ready = 0;
        g_p.frames_presented++;
        play566_imgui_note_sdl_present(g_p.frames_presented);
        if ((g_p.frames_presented % 30ull) == 1ull) {
            const uint64_t t_tt0 = g_st_on ? perf570_now() : 0;
            if (g_win)
                SDL_SetWindowTitle(g_win, IJIM_WINDOW_TITLE_EXACT);
            perf570_add(ST_TITLE, t_tt0);
        }
    }
    (void)do_ui_refresh;
}

/* [playPerfPERF570-P2 PUMP-THROTTLE] Measured L5 ladder: the full-event pass
 * at EVERY between-bodies boundary cost 2.7 us x 18.2M calls = 19.8% of ride
 * wall while doing nothing observable (idle SDL_PollEvent + keyboard-state
 * scan + 10 controller-button reads). The window needs events sampled at well
 * under human-perceptible rates, not once per scheduler body: one full pass
 * every IJIM_PUMP_EVERY boundaries (~660 Hz at measured pump cadence) keeps
 * quit/hotplug/press latency sub-millisecond HOST wall. Present is attempted
 * every pump because it early-outs on a flag byte (free when no new field).
 * INTERACTIVE-only surface: this file arms only behind the PLAY566 double
 * gate; deterministic legs never execute a single line here. */
#define PERF570_PUMP_EVERY 4096u
void play566_pump(int *quit_out)
{
    if (g_p.state != 1) return;                    /* runtime double-gate     */
    /* [menuParity] PAUSE: freeze guest stepping (this engine thread stops
     * advancing between bodies) while events/menu stay live in a drain
     * loop. Unpause re-anchors pacing (g_pace_was_unpaced). Wall time
     * spent paused never enters guest-visible state. */
    if (g_paused) {
        while (g_paused && !g_quit) {
            drain_events("pause");
            present_staged();
            if (!g_paused || g_quit) break;
            SDL_Delay(10);
        }
        g_pace_was_unpaced = 1;
        if (g_quit) *quit_out = 1;
        if (g_paused) return;   /* quit latched while paused */
    }
    {   /* [menuParity] apply persisted volume/mute/widescreen once */
        static int s_prefs_applied = 0;
        if (!s_prefs_applied) {
            s_prefs_applied = 1;
            ijim_ui_prefs *pf = play566_ui_prefs();
            if (pf->volume >= 0) play566_audio_set_gain(pf->volume);
            if (pf->mute) play566_audio_set_mute(1);
            if (pf->widescreen && g_win)
                SDL_SetWindowSize(g_win, 1280, 720);
        }
    }
    g_tmq810_pump_calls++;                         /* [tmq810 probe] only this
                                                    * caller feeds quit_out   */
    const uint64_t t_pm0 = g_st_on ? perf570_now() : 0;  /* [perf570] pump    */
    /* [inputArmOrderIAO603] COMPOSITION-ORDER GUARD — ASSERTION, NOT REPAIR.
     * STIK593's pump used to SILENTLY RE-INSTALL the front-end's pad
     * sources here every pass to compensate for the composition root
     * installing them BEFORE ijim_si_init() zeroed them (the arm-before-init
     * defect).  That repair is RETIRED: the arm call now lives after
     * si_init + bind_pif_ram + the [trigPipelineT186] timeline registration
     * (main.c IAO603 block), so the seams must still carry our fns from
     * here to eternity.  If they ever don't, a future reorder (or a runtime
     * re-init) has re-introduced the silent-wipe class — we abort LOUD with
     * the named violation instead of healing it, because silent self-healing
     * is exactly what hid this bug for a whole boot budget.  Cost: two
     * pointer compares per pump (identical to the retired repair's own
     * guard compares).  pad_seam_other==1 means the timeline owns the button
     * seam (env- or argv-supplied), so only the stick seam is ours to guard. */
    if (g_p.si) {
        const int iao_stick_lost = (!g_p.stick_seam_other &&
                                    g_p.si->pad_stick_fn != play566_stick);
        const int iao_btn_lost   = (!g_p.pad_seam_other &&
                                  g_p.si->pad_btn_fn != play566_buttons);
        if (iao_stick_lost || iao_btn_lost) {
            fprintf(stderr, "[iao603] ORDER-VIOLATION pad_stick_fn=%s(want SET) "
                    "pad_btn_fn=%s(want %s) — pad seam clobbered AFTER the "
                    "composition-root install; refusing silent re-assert "
                    "(docs/inputArmOrderIAO603_impl_2026-11-30.md)\n",
                    g_p.si->pad_stick_fn ? "SET" : "(nil)",
                    g_p.si->pad_btn_fn ? "SET" : "(nil)",
                    g_p.pad_seam_other ? "timeline's" : "SET");
            abort();
        }
    }
    static unsigned s_pump_n = 0;
    /* [turboHotkeyTHK789] INPUT-LIVENESS UNDER TURBO: PERF570's 4096-boundary
     * throttle was survivable because REALTIME pacing naps sampled events every
     * <=20 ms slice anyway. With turbo skipping those naps, DIRECT-VK sampling
     * would collapse to one poll per ~4096 giant RDP bodies (= minutes apart on
     * dzn), so hotkey edges AND quit latency degrade exactly when the owner is
     * riding uncapped. Turbo-active tightens ONLY the sampling mask (16x); the
     * counter arithmetic and turbo-OFF posture stay byte-identical to tonight's
     * proven law. */
    if ((((s_pump_n++) & (PERF570_PUMP_EVERY - 1u)) == 0u || g_frame_ready) &&
        play566_input_poll_due()) {
        drain_events("pump");
        sample_input();
    }
    present_staged();                              /* no-op if field already
                                                    * presented at its grid
                                                    * instant by the pacer    */
    perf570_add(ST_PUMP, t_pm0);
    if (g_quit) { g_tmq810_quit_reports++; *quit_out = 1; }
}

/* [titleMenuQuitCureTMQ810] MID-BODY OWNER-QUIT SERVICE — see header law.
 * The two beats that used to be the ONLY consumers of platform.quit (main.c
 * between-bodies pump; realtime pacing naps inside a VI raise) both go dark
 * when one guest stream holds the machine while device time free-runs (owner
 * X-button defect 2026-12-03: WM_DELETE latched, [wda802-xclose] -> QUIT
 * printed, no accepted line ever followed). This service runs from the
 * composition root's charge-settle edge, which demonstrably keeps beating in
 * exactly that state (it is what pumps the VI raises whose FIELD witnesses
 * kept printing). Drain+sample touch host-side handles only — same declared
 * safety law as the nap-loop drain ("Safe from BOTH the between-bodies pump
 * and the pacing sleep slices"). Throttle mirrors PERF570_PUMP_EVERY with the
 * THK789 turbo mask twin so default legs pay one masked counter increment per
 * quantum; once latched the answer short-circuits without further drains. */
int play566_service_midbody_quit(void)
{
    if (g_p.state != 1) return 0;                     /* runtime double-gate */
    if (g_quit) return 1;                             /* sticky, cheap       */
    static unsigned s_q_n = 0u;
    if (((s_q_n++ & (PERF570_PUMP_EVERY - 1u)) != 0u)) return 0; /* throttled */
    if (!play566_input_poll_due()) return 0;          /* <=100 Hz wall cap   */
    drain_events("midbody");
    sample_input();                                   /* ESC + F8 liveness   */
    if (g_quit)
        fprintf(stderr, "[quit-trace] midbody service latched g_quit fields=%llu host_ms=%llu\n",
                (unsigned long long)g_p.fields_raised,
                (unsigned long long)SDL_GetTicks());
    return g_quit;
}

uint32_t play566_buttons(void *ctx, uint32_t channel, uint64_t now_tick)
{
    (void)ctx;
    if (channel != 0u || g_p.state != 1) return 0u;   /* honest idle          */
    static uint32_t last = 0xFFFFFFFFu;
    const uint32_t m = g_p.mask;
    if (m != last) {
        last = m;
        if (g_p.pad_edges < 512u) {
            g_p.pad_edges++;
            fprintf(stderr, "[pad566] EDGE tick=%llu ch=0 btn=0x%04X wire={%02X,%02X}\n",
                    (unsigned long long)now_tick, (unsigned)m,
                    (unsigned)(m >> 8), (unsigned)(m & 0xFFu));
        } else g_p.pad_edge_drop++;
    }
    return m;
}

/* [analogStickPathSTIK593] Declared analog stick source for the SI seam
 * (si.h contract: low byte = X s8 right+, high byte = Y s8 down+). Returns
 * the last sampled wire-domain displacement. state!=1 or channel!=0 => 0
 * (centred idle, never a stale value). */
uint16_t play566_stick(void *ctx, uint32_t channel, uint64_t now_tick)
{
    (void)ctx;
    if (channel != 0u || g_p.state != 1) return 0u;
    const int8_t x = g_p.stick_x, y = g_p.stick_y;
    const uint16_t w = (uint16_t)(((uint16_t)(uint8_t)y << 8) | (uint8_t)x);
    static uint16_t last = 0u;
    static int have_last = 0;
    const int changed = have_last ? (w != last) : (w != 0u);
    last = w;
    have_last = 1;
    if (changed) {
        if (g_p.stick_edges < 512u) {
            g_p.stick_edges++;
            fprintf(stderr, "[stick593] MOVE tick=%llu ch=0 x=%d y=%d "
                    "wire={%02X,%02X} src=%s\n",
                    (unsigned long long)now_tick, (int)x, (int)y,
                    (unsigned)(uint8_t)x, (unsigned)(uint8_t)y,
                    g_p.stick_demo ? "DEMO(synth)" :
                    (g_pad ? "PAD" : "KBD(synth)"));
        } else g_p.stick_edge_drop++;
    }
    return w;
}

static int mkdir_p_simple(const char *p)
{
    char tmp[512];
    snprintf(tmp, sizeof tmp, "%s", p);
    for (char *s = tmp + 1; *s; s++) {
        if (*s == '/' || *s == '\\') {
#ifdef _WIN32
            if (s == tmp + 2 && tmp[1] == ':') continue; /* skip drive root */
            *s = '\0'; _mkdir(tmp); *s = '/';
#else
            *s = '\0'; mkdir(tmp, 0775); *s = '/';
#endif
        }
    }
#ifdef _WIN32
    if (_mkdir(tmp) != 0 && errno != EEXIST) return -1;
#else
    if (mkdir(tmp, 0775) != 0 && errno != EEXIST) return -1;
#endif
    return 0;
}

/* [playPerfPERF570-P3 PACING HONESTY] Present-policy decision, factored out as
 * a pure env->flags function so the ctest leaf can assert the contract without
 * opening a window. DEFAULT preserves tonight's proven posture exactly
 * (ACCELERATED | PRESENTVSYNC). Sentinel IJIM_PLAY570_NOVSYNC=1 drops
 * PRESENTVSYNC: measured render_present avg was 1.5 ms/field at 14 f/s world
 * rate — harmless there — but SDL's FIFO present blocks up to one compositor
 * vblank each call, which would become a serializer if world rate approached
 * 60 f/s. With vsync dropped, SDL_RenderPresent returns after submit and the
 * WM composites latest-only (drop-latest DISPLAY RATE decouples from world
 * rate; our staging is already single-slot newest-wins, so no stale frames
 * queue). INTERACTIVE-surface only: deterministic legs never reach here. */
unsigned p570_renderer_flags_from_env(void);
unsigned p570_renderer_flags_from_env(void)
{
    const char *nv = getenv("IJIM_PLAY570_NOVSYNC");
    unsigned f = IJIM_P570_FLAG_ACCEL;
    if (!nv || nv[0] == '\0' || nv[0] == '0')
        f |= IJIM_P570_FLAG_VSYNC;
    return f;
}

#ifdef IJIM_IMGUI_HAVE_VULKAN
static unsigned ext_wsi_get_extensions(void *user, const char **out_exts, unsigned cap)
{
    (void)user;
    Uint32 cnt = 0;
    const char *const *exts = SDL_Vulkan_GetInstanceExtensions(&cnt);
    if (!exts || cnt == 0u) return 0u;
    unsigned n = (cnt < cap) ? (unsigned)cnt : cap;
    for (unsigned i = 0u; i < n; i++) out_exts[i] = exts[i];
    return n;
}
static uint64_t ext_wsi_create_surface(void *user, void *vk_instance, void *vk_phys_dev)
{
    (void)user; (void)vk_phys_dev;
    if (!g_win) return 0ull;
    VkSurfaceKHR surf = VK_NULL_HANDLE;
    if (!SDL_Vulkan_CreateSurface(g_win, (VkInstance)vk_instance, NULL, &surf)) {
        fprintf(stderr, "[play566] SDL_Vulkan_CreateSurface failed: %s\n", SDL_GetError());
        return 0ull;
    }
    return (uint64_t)(uintptr_t)surf;
}
static void ext_wsi_get_size(void *user, unsigned *w_out, unsigned *h_out)
{
    (void)user;
    int pw = 640, ph = 526;
    if (g_win) SDL_GetWindowSizeInPixels(g_win, &pw, &ph);
    if (w_out) *w_out = (pw > 0) ? (unsigned)pw : 640u;
    if (h_out) *h_out = (ph > 0) ? (unsigned)ph : 480u;
}
static void ext_wsi_get_insets(void *user, unsigned *top_px, unsigned *bottom_px)
{
    (void)user;
    play566_imgui_get_insets(top_px, bottom_px);
}
static int ext_wsi_needs_present(void *user)
{
    (void)user;
    return play566_imgui_needs_present();
}
static void ext_wsi_pre_render_vk(void *user, const ijim_rdp_be_ext_vk_t *vk)
{
    (void)user;
    play566_imgui_vk_pre_render(vk);
}
static void ext_wsi_render_vk(void *user, const ijim_rdp_be_ext_vk_t *vk)
{
    (void)user;
    play566_imgui_vk_render(vk);
}
static void ext_wsi_shutdown_vk(void *user)
{
    (void)user;
    play566_imgui_vk_shutdown();
}
#endif

static void open_initial_gamepad(void)
{
    int cnt = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&cnt);
    if (ids) {
        if (cnt > 0 && !g_pad) {
            g_pad = SDL_OpenGamepad(ids[0]);
            if (g_pad)
                fprintf(stderr, "[play566] CONTROLLER bound at arm: '%s'\n",
                        SDL_GetGamepadName(g_pad));
        }
        SDL_free(ids);
    }
}

int play566_arm_if_requested(ijim_mem_t *mem, ijim_si_state_t *si,
                             int pad_seam_owned)
{
    const char *e = getenv("IJIM_PLAY566_INTERACTIVE");
    if (!e || e[0] == '\0' || e[0] == '0')
        return 0;                                   /* INERT — zero side effect*/
    g_p.reg_attempts++;
    if (getenv("IJIM_FIELDCAPI228_DIR")) {
        fprintf(stderr, "[play566] REFUSE reason=FIELDCAPI_ARMED — the dense "
                "capture camera owns the VI raise observer slot; run the "
                "interactive leg WITHOUT IJIM_FIELDCAPI228_DIR\n");
        g_p.state = -1; return -1;
    }
    const char *frames_dir = getenv("IJIM_PLAY566_FRAMES_DIR");
    char frames_dir_fallback[512];
    if (!frames_dir || !frames_dir[0]) {
#ifdef _WIN32
        const char *tmpd = getenv("TEMP");
        if (!tmpd || !tmpd[0]) tmpd = getenv("TMP");
        if (!tmpd || !tmpd[0]) tmpd = ".";
        snprintf(frames_dir_fallback, sizeof frames_dir_fallback,
                 "%s/play566_frames_fallback", tmpd);
        frames_dir = frames_dir_fallback;
#else
        (void)frames_dir_fallback;
        frames_dir = "/tmp/play566_frames_fallback";
#endif
    }
    if (mkdir_p_simple(frames_dir) != 0) {
        fprintf(stderr, "[play566] REFUSE reason=FRAMES_DIR_UNUSABLE dir='%s'\n",
                frames_dir);
        g_p.state = -1; return -1;
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        fprintf(stderr, "[play566] REFUSE reason=SDL3_INIT err='%s'\n",
                SDL_GetError());
        g_p.state = -1; return -1;
    }
    open_initial_gamepad();

    /* Direct zero-readback Vulkan WSI swapchain via SDL3 + Dear ImGui:
     * Opt-in via IJIM_PLAY566_DIRECT_VK=1, or automatic on Mesa D3D12 (dzn)
     * with a real display (not SDL_VIDEODRIVER=dummy) unless DIRECT_VK=0. */
    g_direct_vk = 0;
#ifdef IJIM_IMGUI_HAVE_VULKAN
    {
        const char *dvk = getenv("IJIM_PLAY566_DIRECT_VK");
        const char *drv = getenv("SDL_VIDEODRIVER");
        int want_dvk = 0;
        if (dvk && dvk[0]) {
            want_dvk = (dvk[0] != '0') ? 1 : 0;
        } else if (!drv || strcmp(drv, "dummy") != 0) {
#ifdef _WIN32
            want_dvk = 1;
#else
            const char *vkf = getenv("VK_DRIVER_FILES");
            const char *dpy = getenv("DISPLAY");
            const char *wld = getenv("WAYLAND_DISPLAY");
            if (((dpy && dpy[0]) || (wld && wld[0])) &&
                vkf && strstr(vkf, "dzn") != NULL)
                want_dvk = 1;
#endif
        }
        if (want_dvk && !ijim_rdp_be_armed()) {
            const ijim_ui_prefs *up0 = play566_ui_prefs();
            const int init_w = (up0->win_w >= 320 && up0->win_w <= 7680)
                                   ? up0->win_w : (up0->widescreen ? 1280 : 640);
            const int init_h = (up0->win_h >= 240 && up0->win_h <= 4320)
                                   ? up0->win_h : (up0->widescreen ? 720 : 526);
            g_win = SDL_CreateWindow(
                IJIM_WINDOW_TITLE_EXACT, init_w, init_h,
                SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
            if (g_win && play566_imgui_init_vulkan(g_win)) {
                ijim_rdp_be_ext_wsi_t ext;
                memset(&ext, 0, sizeof ext);
                ext.get_instance_extensions = ext_wsi_get_extensions;
                ext.create_surface          = ext_wsi_create_surface;
                ext.get_size                = ext_wsi_get_size;
                ext.get_ui_insets           = ext_wsi_get_insets;
                ext.ui_needs_present        = ext_wsi_needs_present;
                ext.pre_render_ui_vk        = ext_wsi_pre_render_vk;
                ext.render_ui_vk            = ext_wsi_render_vk;
                ext.shutdown_ui_vk          = ext_wsi_shutdown_vk;
                ijim_rdp_be_set_rdram_source(mem);
                const int wrc = ijim_rdp_be_arm_wsi_ext(&ext);
                if (wrc == IJIM_RDP_BE_OK) {
                    g_direct_vk = 1;
                    fprintf(stderr, "[play566] DIRECT-VK WSI armed via SDL3 + Dear ImGui "
                            "(zero GPU->CPU readback) device='%s'\n",
                            ijim_rdp_be_device_name());
                } else {
                    fprintf(stderr, "[play566] DIRECT-VK arm_wsi_ext rc=%d note='%s' "
                            "— falling back to SDL3 Renderer + Dear ImGui\n",
                            wrc, ijim_rdp_be_last_note());
                    play566_imgui_shutdown();
                    SDL_DestroyWindow(g_win);
                    g_win = NULL;
                }
            } else {
                if (g_win) { SDL_DestroyWindow(g_win); g_win = NULL; }
            }
        }
    }
#endif

    if (!g_direct_vk) {
        const ijim_ui_prefs *up0 = play566_ui_prefs();
        const int init_w = (up0->win_w >= 320 && up0->win_w <= 7680)
                               ? up0->win_w : (up0->widescreen ? 1280 : 640);
        const int init_h = (up0->win_h >= 240 && up0->win_h <= 4320)
                               ? up0->win_h : (up0->widescreen ? 720 : 526);
        g_win = SDL_CreateWindow(
            IJIM_WINDOW_TITLE_EXACT, init_w, init_h,
            SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
        g_ren = g_win ? SDL_CreateRenderer(g_win, NULL) : NULL;
        if (!g_win || !g_ren) {
            fprintf(stderr, "[play566] REFUSE reason=WINDOW_OR_RENDERER err='%s'\n",
                    SDL_GetError());
            if (g_ren) { SDL_DestroyRenderer(g_ren); g_ren = NULL; }
            if (g_win) { SDL_DestroyWindow(g_win); g_win = NULL; }
            SDL_Quit();
            g_p.state = -1; return -1;
        }
        const unsigned pflags = p570_renderer_flags_from_env();
        const int want_vsync = (pflags & IJIM_P570_FLAG_VSYNC) ? 1 : 0;
        (void)SDL_SetRenderVSync(g_ren, want_vsync);
        fprintf(stderr, "[play566] PRESENT flags=0x%X vsync=%s backend=SDL3_Renderer+ImGui\n",
                pflags, want_vsync ? "ON(default)" : "OFF(IJIM_PLAY570_NOVSYNC)");
        if (!play566_imgui_init_sdlrenderer(g_win, g_ren)) {
            fprintf(stderr, "[play566] WARN: ImGui SDL3 Renderer init failed\n");
        }
    }

    /* [playPosturePW571 PW-E / orchestrator Tier A] COMPILE-TIME BACKEND TRUTH.
     * The configure step already states its verdict ([lf110] RDP_BACKEND_BUILD_STATE)
     * and exports it as a PUBLIC define on the ijim_rdp_backend target
     * (src/l2_substrate/rdp_backend/CMakeLists.txt: IJIM_RDP_BE_BUILT_REAL=1), but
     * src/app/main.c only echoes it when argv carries a --rdp-* flag — so a plain
     * PLAY boot printed nothing at all about what renderer was compiled in
     * (orchestrator fact 2026-11-29). We echo it here instead, from our OWN TU,
     * stderr-only (never stdout: the PREFIX PROPERTY and every XNORM pin hash
     * stdout, so this cannot move a pin). This is the compile-time statement;
     * the '[pw571] BACKEND state=' line below is the separate runtime-arm truth. */
    fprintf(stderr, "[pw571] BUILDSTATE rdp=%s method=compile_time_define_IJIM_RDP_BE_BUILT_REAL "
            "law=CONFIGURE_TIME_TRUTH(echoed at boot; NOT inferred from filenames or options)\n",
            pw571_rdp_buildstate());

    /* [playPosturePW571 PW-A] Resolve the presentation posture and PUBLISH it
     * through the existing IJIM_PERF570_MEMO contract BEFORE the backend arm,
     * because arm_common() reads that env exactly once at arm time. We are
     * past the FIELDCAPI-exclusivity refusal, so a refused arm never mutates
     * the gate. If some other seam already armed the backend, the posture was
     * fixed at THAT arm and we report the env as found rather than claiming a
     * decision we could no longer make. */
    {
        const int pre_armed = ijim_rdp_be_armed();
        const int posture = pre_armed ? pw571_posture_from_env(1)
                                     : pw571_publish_posture(1);
        if (!pre_armed && posture < 0)
            fprintf(stderr, "[pw571] WARN reason=POSTURE_PUBLISH_FAILED "
                    "(setenv errno=%d) — backend will read whatever "
                    "IJIM_PERF570_MEMO already held\n", errno);
        fprintf(stderr, "[pw571] POSTURE %s%s (MEMO_FAST is the interactive PLAY "
                "default per owner decision 2026-11-29; --exact / "
                "IJIM_PW571_EXACT=1 selects the byte-exact reference posture "
                "every scored leg uses — MEASURED rate and fidelity cost of "
                "each live in docs/playPosturePW571_impl_2026-11-29.md)\n",
                pre_armed ? pw571_posture_name(posture)
                         : (posture >= 0 ? pw571_posture_name(posture)
                                       : "UNPUBLISHED"),
                pre_armed ? " PRE-FIXED_BY_EARLIER_ARM (reported only)" : "");
    }

    if (!ijim_rdp_be_armed()) {
        ijim_rdp_be_set_rdram_source(mem);          /* THE REAL guest RDRAM   */
        const int arc = ijim_rdp_be_arm_png(frames_dir);
        if (arc != IJIM_RDP_BE_OK) {
            fprintf(stderr, "[play566] NOTE reason=BACKEND_ARM_FAILED rc=%d "
                    "note='%s' — window+input proceed with NO pixels (STUB "
                    "build or Vulkan unavailable)\n", arc,
                    ijim_rdp_be_last_note());
        }
    }
    /* [playPosturePW571 PW-E] RUNTIME TRUTH WITNESS (authoritative): whether
     * this process actually holds a real paraLLEl-RDP adapter. The launcher's
     * pre-flight probe of the image bytes is only a heuristic; THIS line is
     * measured inside the running engine after the arm attempt, so the owner's
     * log always carries the honest statement of what rendered their session.
     * A STUB build (-DIJIM_ENABLE_RDP_BACKEND=ON silently downgraded because
     * third_party/prdp_src was not materialized where cmake ran) lands here
     * with armed=0 / no device and is labelled NO_REAL_RENDERER. */
    {
        const int be_armed = ijim_rdp_be_armed();
        const char *be_dev = be_armed ? ijim_rdp_be_device_name() : "";
        fprintf(stderr, "[pw571] BACKEND state=%s presentation=%s device='%s' "
                "law=RUNTIME_MEASURED(after ijim_rdp_be_arm_png)%s\n",
                be_armed ? "ARMED" : "DISARMED",
                be_armed ? "REAL_PARALLEL_RDP_ADAPTER" : "NO_REAL_RENDERER",
                be_dev && be_dev[0] ? be_dev : "<none>",
                be_armed ? "" : " — anything shown in the window is NOT the "
                               "scored presentation lineage");
    }
    (void)ijim_rdp_be_set_frame_name_prefix("p566",
        "[playInteractivePLAY566] interactive window leg; PNG writes are "
        "gate-skipped (display tap consumes the identical pre-encode RGBA)");
    ijim_rdp_be_set_write_gate(play566_gate, NULL);
    ijim_rdp_be_set_fast_interactive(1);
    ijim_devwin_set_vi_raise_observer(play566_on_raise);
    if (!pad_seam_owned && si) {
        ijim_si_set_pad_input_source(si, play566_buttons, NULL);
    } else {
        g_p.pad_seam_other = pad_seam_owned ? 1 : 0;
        fprintf(stderr, "[play566] NOTE pad-seam owned by another source — "
                "live input NOT registered (window/pixels only)\n");
    }
    /* [analogStickPathSTIK593] Install the stick seam INDEPENDENT of the
     * button-seam ownership (orthogonal siblings: a timeline may own buttons
     * while this front-end owns sticks). Interactive-only surface: pinned
     * legs never arm here, so no pinned behaviour can move. Posture envs
     * (interactive tuning only, documented in the lane doc SK-C):
     *   IJIM_PLAY566_STICK_DZ   axial deadzone fraction (default 7/85)
     *   IJIM_PLAY566_STICK_DEMO "x,y" declared synthetic wire displacement */
    if (si) {
        double dz = IJIM_STICK_DZ_DEFAULT;
        const char *dzv = getenv("IJIM_PLAY566_STICK_DZ");
        if (dzv && dzv[0]) {
            dz = atof(dzv);
            if (!(dz >= 0.0)) dz = IJIM_STICK_DZ_DEFAULT;   /* NaN-safe */
            if (dz > 0.9) dz = 0.9;
        }
        g_p.stick_dz = dz;
        const char *dm = getenv("IJIM_PLAY566_STICK_DEMO");
        if (dm && dm[0]) {
            int dx = 0, dy = 0;
            if (sscanf(dm, "%d,%d", &dx, &dy) == 2) {
                if (dx >  85) dx =  85;  if (dx < -85) dx = -85;
                if (dy >  85) dy =  85;  if (dy < -85) dy = -85;
                g_p.stick_demo_x = (int8_t)dx;
                g_p.stick_demo_y = (int8_t)dy;
                g_p.stick_demo = 1;
            }
        }
        if (!si->pad_stick_fn) {
            ijim_si_set_pad_stick_source(si, play566_stick, NULL);
        } else {
            g_p.stick_seam_other = 1;
            fprintf(stderr, "[play566] NOTE stick-seam owned by another source — "
                    "live stick NOT registered (timeline analog active)\n");
        }
    }
    g_p.pace_off = getenv("IJIM_PLAY566_NOPACE") ? 1 : 0;
    {   /* [perf570-P0] stage-attribution sentinel (_DBG class, default off) */
        const char *sv = getenv("IJIM_PLAY570_STAGE");
        g_st_on = (sv && sv[0] != '\0' && sv[0] != '0') ? 1 : 0;
    }
    g_p.si = si;                                    /* reply-witness binding  */
    g_p.state = 1;
    fprintf(stderr, "[play566] ARMED interactive=True engine=ijim_v2-substrate "
            "device='%s' frames_dir='%s' pacing=%s "
            "stick=modelled:STIK593(dz=%.4f demo=%s%s) "
            "Emission law: STDERR-only, zero stdout bytes.\n",
            ijim_rdp_be_device_name(), frames_dir,
            g_p.pace_off ? "OFF(fast)" : "REALTIME(60 fields/s)",
            g_p.stick_dz,
            g_p.stick_demo ? "YES(synth)" : "no",
            g_p.stick_demo ? "" : (g_pad ? " src=PAD" : " src=KBD-fallback"))
        ;
    return 1;
}

void play566_shutdown(void)
{
    if (g_p.state == 0) return;
    if (g_p.si) {
        /* Observation-only device truth: what the pad model ACTUALLY answered
         * on ch0 last (si.h getter). Non-zero btn bytes prove host presses
         * landed in the joybus reply the guest reads; non-zero bytes 3/4
         * prove [analogStickPathSTIK593] stick displacement landed (X=byte2
         * right+, Y=byte3 down+). */
        uint64_t rtick = 0, rseq = 0; uint32_t rpa = 0, roff = 0;
        uint8_t rb[4] = {0,0,0,0};
        rseq = ijim_si_pad_last_read_reply(g_p.si, &rtick, &rpa, &roff, rb);
        fprintf(stderr, "[play566] LASTPADREPLY seq=%llu tick=%llu pa=0x%X "
                "off=0x%X bytes={%02X,%02X,%02X,%02X}\n",
                (unsigned long long)rseq, (unsigned long long)rtick,
                rpa, roff, rb[0], rb[1], rb[2], rb[3]);
    }
    uint8_t rep[4] = {0,0,0,0};
    char replytxt[64] = "none";
    /* (reply witness printed above via the SI getter) */
    (void)rep; (void)replytxt;
    fprintf(stderr, "[play566] SUMMARY state=%d fields_raised=%llu scan_ok=%llu "
            "scan_refused=%llu presented=%llu feed_brackets=%llu feed_cmds=%llu "
            "feed_refused=%llu evicted=%llu pad_edges=%llu edge_drop=%u "
            "stick_edges=%u stick_edge_drop=%u "
            "key_evs=%u reanchors=%ld\n",
            g_p.state,
            (unsigned long long)g_p.fields_raised,
            (unsigned long long)g_p.scan_ok,
            (unsigned long long)g_p.scan_refused,
            (unsigned long long)g_p.frames_presented,
            (unsigned long long)g_p.feed_brackets,
            (unsigned long long)g_p.feed_cmds,
            (unsigned long long)g_p.feed_refused,
            (unsigned long long)g_p.evicted,
            (unsigned long long)g_p.pad_edges,
            g_p.pad_edge_drop, g_p.stick_edges, g_p.stick_edge_drop,
            g_p.key_evs, g_p.reanchors);
    fflush(stderr);
    /* [perf570-P0] stage ladder (only when the sentinel was armed). Shares are
     * of measured field-span wall; gate_copy/tex_upload/render_present/window_
     * title are NESTED inside their named parents (rdp_scanout / pump_total),
     * so never sum them with parents. guest_exec_resid = span minus the four
     * top-level windows = MIPS/green-thread/pump-plumbing by subtraction. */
    if (g_st_on) {
        static const int nested[ST_N] = { 0, 0, 1, 1, 1, 1, 0, 0, 0 };
        const uint64_t span_ns = g_stg[ST_SPAN].ns > 0ull ? g_stg[ST_SPAN].ns : 1ull;
        fprintf(stderr, "[perf570] LADDER fields_spanned=%lu "
                "span_total_s=%.3f min_ms=%.2f max_ms=%.2f world_fields_s=%.3f\n",
                (unsigned long)g_stg[ST_SPAN].calls, span_ns / 1e9,
                g_span_min == ~0ull ? 0.0 : g_span_min / 1e6,
                g_span_max / 1e6,
                g_stg[ST_SPAN].ns > 0ull
                    ? ((double)g_stg[ST_SPAN].calls + 1.0) * 1e9 / (double)span_ns
                    : 0.0);
        uint64_t top_used = 0;
        for (int i = 0; i < ST_N; i++) {
            if (!nested[i] && i != ST_SPAN) top_used += g_stg[i].ns;
            fprintf(stderr, "[perf570] STAGE name=%s calls=%lu total_s=%.3f "
                    "avg_us=%.1f pct_of_fieldspan=%.2f%s\n",
                    g_stg[i].name, g_stg[i].calls, g_stg[i].ns / 1e9,
                    g_stg[i].calls ? g_stg[i].ns / 1e3 / (double)g_stg[i].calls : 0.0,
                    100.0 * (double)g_stg[i].ns / (double)span_ns,
                    nested[i] ? " NOTE=nested-in-parent" : "");
        }
        fprintf(stderr, "[perf570] DERIVED guest_exec_resid_s=%.3f pct_of_"
                "fieldspan=%.2f law=SUBTRACTION(span-minus-top-level-windows;"
                "includes-between-raise-pumps+guest-MIPS+green-sched)\n",
                (span_ns - top_used) / 1e9,
                100.0 * (double)(span_ns - top_used) / (double)span_ns);
        ijim_rdp_be_perf570_dump();   /* nested BE rows follow the FE rows    */
    }
    if (g_p.state != 1) return;
    if (g_win_size_dirty) {
        g_win_size_dirty = 0;
        play566_ui_prefs_save_now();
    }
    ijim_rdp_be_set_write_gate(NULL, NULL);
    ijim_devwin_set_vi_raise_observer(NULL);
    ijim_rdp_be_shutdown();
    play566_imgui_shutdown();
    if (g_pad) { SDL_CloseGamepad(g_pad); g_pad = NULL; }
    if (g_tex) { SDL_DestroyTexture(g_tex); g_tex = NULL; }
    if (g_ren) { SDL_DestroyRenderer(g_ren); g_ren = NULL; }
    if (g_win) { SDL_DestroyWindow(g_win); g_win = NULL; }
    SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD);
    if (SDL_WasInit(0) == 0)
        SDL_Quit();
    g_direct_vk = 0;
    g_fullscreen = 0;
    g_p.state = 0;
}

#elif defined(_WIN32)
/* [perfRealtime] Native Windows Win32 Direct-Vulkan interactive front-end:
 * Zero SDL2 dependency, zero GPU->CPU readback! Arms Win32Platform WSI on
 * native RTX/Vulkan swapchain with live Win32 keyboard control + 60Hz pacing
 * (or uncapped via IJIM_PLAY566_NOPACE=1 / IJIM_PLAY570_NOVSYNC=1). Remains
 * 100% inert (returns 0, zero side effects) unless IJIM_PLAY566_INTERACTIVE=1. */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

static int           g_w_quit;
static LARGE_INTEGER g_w_freq, g_w_first;
static int           g_w_have_first;

static void win_sample_input(void)
{
    uint16_t b = 0u;
    int8_t sx = 0, sy = 0;
    ijim_rdp_be_wsi_poll_pad(&b, &sx, &sy);
    g_p.mask = (uint32_t)b;
    g_p.stick_x = sx;
    g_p.stick_y = sy;
}

static void win_pace_after_field(void)
{
    /* [turboHotkeyTHK789] same OR-law as POSIX pace_after_field above       */
    if (g_p.pace_off || ijim_rdp_be_turbo_active() ||
        !g_w_have_first || g_w_freq.QuadPart <= 0) return;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    const double target_s = (double)(g_p.fields_raised - 1ull) / 60.0;
    const double cur_s    = (double)(now.QuadPart - g_w_first.QuadPart) / (double)g_w_freq.QuadPart;
    /* [turboToggleOffStallTTO794] EARLY-surplus mirror of the POSIX fix at
     * pace_after_field (same defect family, Win32 twin): after a turbo/NOPACE
     * burst the legacy code slept every field out to the stale absolute grid
     * WITHOUT even the POSIX 2s clamp (unbounded stall). Rebaseline with THIS
     * site's own late-branch idiom (anchor=now, counter restart) whenever the
     * computed lead exceeds the same 0.5s grace. Interactive-posture-only,
     * host-side pacing bookkeeping; compile-declared like the rest of win_*. */
    if (target_s > cur_s + 0.5) {
        g_w_first = now;
        g_p.fields_raised = 1ull;
        g_p.reanchors++;
        return;
    }
    if (cur_s > target_s + 0.5) {
        g_w_first = now;
        g_p.fields_raised = 1ull;
        g_p.reanchors++;
        return;
    }
    while (cur_s < target_s && !g_w_quit) {
        if (!ijim_rdp_be_wsi_pump()) { fprintf(stderr, "[quit-trace] Win32 pace-loop wsi_pump return=0 fields=%llu\n", (unsigned long long)g_p.fields_raised); g_w_quit = 1; break; }
        win_sample_input();
        QueryPerformanceCounter(&now);
        const double rem = target_s - (double)(now.QuadPart - g_w_first.QuadPart) / (double)g_w_freq.QuadPart;
        if (rem <= 0.0) break;
        DWORD ms = (rem > 0.002) ? (DWORD)((rem - 0.001) * 1000.0) : 0u;
        if (ms > 15u) ms = 15u;
        Sleep(ms);
    }
}

static void win_play_on_raise(uint64_t field, uint64_t tick)
{
    (void)tick;
    if (g_p.state != 1) return;
    if (!g_w_have_first) {
        QueryPerformanceFrequency(&g_w_freq);
        QueryPerformanceCounter(&g_w_first);
        g_w_have_first = 1;
    }
    g_p.fields_raised++;

    const uint32_t *io   = ijim_devwin_vi_io_view();
    const unsigned  mask = ijim_devwin_vi_io_written_mask();
    ijim_rdp_be_vi_t vi;
    memset(&vi, 0, sizeof vi);
    vi.control      = io[0];
    vi.origin_bytes = io[1] & 0x00FFFFFFu;
    vi.width_px     = io[2] & 0x00000FFFu;
    vi.v_sync       = io[6];
    vi.h_start_reg  = io[9];
    vi.v_start_reg  = io[10];
    vi.x_scale_reg  = io[12];
    vi.y_scale_reg  = io[13];
    vi.have_control = (mask >> 0)  & 1u;
    vi.have_origin  = (mask >> 1)  & 1u;
    vi.have_width   = (mask >> 2)  & 1u;
    vi.have_v_sync  = (mask >> 6)  & 1u;
    vi.have_h_start = (mask >> 9)  & 1u;
    vi.have_v_start = (mask >> 10) & 1u;
    vi.have_x_scale = (mask >> 12) & 1u;
    vi.have_y_scale = (mask >> 13) & 1u;
#if defined(IJIM_RDP_BE_VI_WORD4_FEED)
    /* [wsiDeintArmingAutopsyCureWDA802] SHIP-PATH WORD-4 FEED (owner half-black
     * scanline autopsy 2026-12-03): this front-end built VI words 0..13 but never
     * word 4, so fpb786_select_bob's anchor attestation failed EVERY field and
     * BOTH deinterlacers (FPB786 bob + shipped WEAVE default) stayed inert under
     * the owner's finger while every census/selftest posture (which fills word 4
     * directly: ijim_fieldcap.c:1181, feedI/rdp_be_causal selftests) stayed green.
     * Feed law VERBATIM per main.c organic pick ([of92]): attest the substrate's
     * OWN simulated scanline machine via pure-observer devwin peeks (ic15/vif612
     * law: no advance, no billing, zero guest writes), gated by ctr_live() —
     * unattested stays have_=0 (NO GUESSING preserved). Rung-2 plumbing of REAL
     * device-window state between existing seams; presentation pixels only. */
    vi.have_v_current_line = ijim_devwin_vi_ctr_live() ? 1 : 0;
    vi.v_current_line_reg = ijim_devwin_vi_vcurrent_line_peek();
#endif

    ijim_rdp_be_dpc_batch_begin();
    ijim_rspexec_async_sync();
    const uint64_t kt = ijim_rspexec_dpc_kick_total();
    /* [saveLoadFreezeFix] Same live-load cursor resync as the SDL loop
     * above (producer total rewound by ckpt restore; host cursor not). */
    if (kt < g_p.kick_fed) {
        fprintf(stderr, "[saveLoadFreezeFix] KICKRESYNC site=play566-vk kt=%llu kick_fed=%llu f=%llu tick=%llu\n",
                (unsigned long long)kt, (unsigned long long)g_p.kick_fed,
                (unsigned long long)field, (unsigned long long)tick);
        g_p.kick_fed = kt;
    }
    if (kt > g_p.kick_fed) {
        const uint64_t ring = (uint64_t)ijim_rspexec_dpc_kick_ring();
        if (ring != 0u && kt - g_p.kick_fed > ring) {
            g_p.evicted += kt - g_p.kick_fed - ring;
            g_p.kick_fed = kt - ring;
        }
        for (uint64_t k = g_p.kick_fed; k < kt; k++) {
            uint32_t ks = 0, ke = 0;
            if (ijim_rspexec_dpc_kick_get(k, &ks, &ke) != 0) { g_p.evicted++; continue; }
            if (ke <= ks) continue;
            /* [bfc742 WIRING COMPLETION, dgl775+ODKF776] FETCH-IMMEDIACY on
             * the INTERACTIVE feed (Windows loop) -- same law, pattern and
             * uncertified->legacy fallback verbatim per ijim_fieldcap.c
             * fc_feed_new_kicks; see the Linux-loop comment block for the full
             * f856/f857 stale-ring-byte root cause this seam closes.       */
            const uint32_t *kw = NULL; unsigned knw = 0;
            ijim_rspexec_dpc_kick_get_captured(k, &kw, &knw);
            ijim_rdp_be_span_overlay_t ov;
            ov.words = kw; ov.base_vaddr = ks; ov.nwords = knw;
            uint32_t dcur = 0;
            long n = kw ? ijim_rdp_be_dpc_range_ex(ks, ke, &dcur, &ov)
                        : ijim_rdp_be_dpc_range(ks, ke, &dcur);
            if (n > 0) { g_p.feed_brackets++; g_p.feed_cmds += (unsigned)n; }
            else g_p.feed_refused++;
        }
        g_p.kick_fed = kt;
    }

    char png[64] = "";
    unsigned w = 0, h = 0;
    const int rc = ijim_rdp_be_scanout((unsigned)field, &vi, png, sizeof png, &w, &h);
    ijim_rdp_be_dpc_batch_end();
    if (rc == IJIM_RDP_BE_OK) { g_p.scan_ok++; g_p.frames_presented++; }
    else g_p.scan_refused++;
    if (!ijim_rdp_be_wsi_pump()) { fprintf(stderr, "[quit-trace] Win32 scanout-beat wsi_pump return=0 fields=%llu\n", (unsigned long long)g_p.fields_raised); g_w_quit = 1; }
    win_sample_input();
    win_pace_after_field();
}

void play566_pump(int *quit_out)
{
    if (g_p.state != 1) return;
    if (!ijim_rdp_be_wsi_pump()) { fprintf(stderr, "[quit-trace] Win32 play566_pump wsi_pump return=0 fields=%llu\n", (unsigned long long)g_p.fields_raised); g_w_quit = 1; }
    win_sample_input();
    if (g_w_quit && quit_out) *quit_out = 1;
}

/* [titleMenuQuitCureTMQ810] MID-BODY OWNER-QUIT SERVICE (Win32 twin — see the
 * POSIX body + header law). Same throttle idiom against the same edge. */
int play566_service_midbody_quit(void)
{
    if (g_p.state != 1) return 0;
    if (g_w_quit) return 1;
    static unsigned s_q_n = 0u;
    if (((s_q_n++ & (4096u - 1u)) != 0u)) return 0;
    if (!ijim_rdp_be_wsi_pump()) {
        fprintf(stderr, "[quit-trace] Win32 wsi_pump return=0 (close/quit) fields=%llu\n",
                (unsigned long long)g_p.fields_raised);
        g_w_quit = 1;
    }
    win_sample_input();
    return g_w_quit;
}

uint32_t play566_buttons(void *ctx, uint32_t channel, uint64_t now_tick)
{
    (void)ctx; (void)now_tick;
    if (channel != 0u || g_p.state != 1) return 0u;
    return g_p.mask;
}

uint16_t play566_stick(void *ctx, uint32_t channel, uint64_t now_tick)
{
    (void)ctx; (void)now_tick;
    if (channel != 0u || g_p.state != 1) return 0u;
    return (uint16_t)(((uint16_t)(uint8_t)g_p.stick_y << 8) | (uint8_t)g_p.stick_x);
}

int play566_arm_if_requested(ijim_mem_t *mem, ijim_si_state_t *si,
                             int pad_seam_owned)
{
    const char *e = getenv("IJIM_PLAY566_INTERACTIVE");
    if (!e || e[0] == '\0' || e[0] == '0') return 0;   /* INERT */
    g_p.reg_attempts++;
    if (getenv("IJIM_FIELDCAPI228_DIR")) {
        fprintf(stderr, "[play566] REFUSE reason=FIELDCAPI_ARMED\n");
        g_p.state = -1; return -1;
    }
    if (!ijim_rdp_be_armed()) {
        ijim_rdp_be_set_rdram_source(mem);
        const int arc = ijim_rdp_be_arm_wsi();
        if (arc != IJIM_RDP_BE_OK) {
            fprintf(stderr, "[play566] REFUSE reason=WIN32_WSI_ARM_FAILED rc=%d note='%s'\n",
                    arc, ijim_rdp_be_last_note());
            g_p.state = -1; return -1;
        }
    }
    ijim_rdp_be_set_fast_interactive(1);
    ijim_devwin_set_vi_raise_observer(win_play_on_raise);
    if (!pad_seam_owned && si)
        ijim_si_set_pad_input_source(si, play566_buttons, NULL);
    else
        g_p.pad_seam_other = pad_seam_owned ? 1 : 0;
    if (si)
        if (!si->pad_stick_fn) {
            ijim_si_set_pad_stick_source(si, play566_stick, NULL);
        } else {
            g_p.stick_seam_other = 1;
            fprintf(stderr, "[play566] NOTE stick-seam owned by another source — "
                    "live stick NOT registered (timeline analog active)\n");
        }
    g_p.pace_off = getenv("IJIM_PLAY566_NOPACE") ? 1 : 0;
    g_p.si = si;
    g_p.state = 1;
    g_w_quit = 0;
    g_w_have_first = 0;
    fprintf(stderr, "[play566] ARMED win32-direct-vulkan interactive=True device='%s' pacing=%s\n",
            ijim_rdp_be_device_name(), g_p.pace_off ? "OFF(fast)" : "REALTIME(60 fields/s)");
    return 1;
}

void play566_shutdown(void)
{
    if (g_p.state != 1) return;
    ijim_devwin_set_vi_raise_observer(NULL);
    ijim_rdp_be_shutdown();
    fprintf(stderr, "[play566] WIN32-SUMMARY fields=%llu scan_ok=%llu presented=%llu\n",
            (unsigned long long)g_p.fields_raised,
            (unsigned long long)g_p.scan_ok,
            (unsigned long long)g_p.frames_presented);
    g_p.state = 0;
}

#else  /* !IJIM_PLAY566_BUILT && !_WIN32 — guarded no-op TU keeps the link seam + test */

void play566_pump(int *quit_out) { (void)quit_out; }

/* [titleMenuQuitCureTMQ810] inert-world service: never armed => always "keep". */
int play566_service_midbody_quit(void) { return 0; }

uint32_t play566_buttons(void *ctx, uint32_t channel, uint64_t now_tick)
{
    (void)ctx; (void)channel; (void)now_tick;
    return 0u;                                      /* honest idle always     */
}

/* [analogStickPathSTIK593] non-BUILT stub: centred idle (0,0) always. */
uint16_t play566_stick(void *ctx, uint32_t channel, uint64_t now_tick)
{
    (void)ctx; (void)channel; (void)now_tick;
    return 0u;
}

int play566_arm_if_requested(ijim_mem_t *mem, ijim_si_state_t *si,
                             int pad_seam_owned)
{
    (void)mem; (void)si; (void)pad_seam_owned;
    const char *e = getenv("IJIM_PLAY566_INTERACTIVE");
    if (!e || e[0] == '\0' || e[0] == '0') return 0;   /* INERT               */
    fprintf(stderr, "[play566] REFUSE reason=COMPILED_OUT — this binary was "
            "built without -DIJIM_PLAY566_SDL=ON; engine continues headless "
            "as a normal leg\n");
    g_p.reg_attempts++;
    return -1;
}

void play566_shutdown(void) { }

#endif /* IJIM_PLAY566_BUILT */

int play566_state(void) { return g_p.state; }
