/* ijim_v2 — [playInteractivePLAY566] INTERACTIVE SDL window + live pad front-end.
 *
 * WHAT THIS IS: the owner-facing "watch the engine drive itself" surface. One
 * SDL2 window presents the REAL scanout stage's post-VI-filter RGBA buffer at
 * every law-driven VI coincidence raise (the SAME feed->scanout sequence the
 * captureHarnessAI228 fieldcap camera runs — pixels shown are the pixels we
 * measure), while a live keyboard/game-controller snapshot answers the SI pad
 * device-model query seam (si.h [trigPipelineT186] contract, buttons ONLY;
 * sticks stay centre-declared per si.c law). Wall-clock pacing rides the
 * SIMULATED-CLOCK LAW's declared INTERACTIVE-mode exception: host time paces
 * HOW OFTEN the step loop iterates; zero guest-visible cell is ever computed
 * from host time.
 *
 * DEFAULT-OFF DOUBLE GATE (pin-invariance):
 *   build gate  — the whole front-end compiles into ijim_v2_exec only under
 *                 -DIJIM_PLAY566_SDL=ON (default OFF); with it off, main.c's
 *                 guarded call sites precompile away entirely.
 *   runtime gate — even in an ON build EVERY entry point is inert unless the
 *                 operator env IJIM_PLAY566_INTERACTIVE=1 is present. No
 *                 deterministic leg sets it. Inert path = one cached-int test
 *                 per site, zero registrations, zero bytes on the hashed
 *                 stdout stream (EVERY emission of this module is STDERR).
 *
 * NO RUNG-3: no authored game data, no substituted logic. Input flows through
 * the existing ijim_si_set_pad_input_source seam exactly like the sanctioned
 * timeline harness does; frames come from the real renderer via the FG553
 * pre-encode write-gate tap (the identical bytes the PNG encoder would write).
 *
 * PLACEMENT LAW: lives in <root>/front_end/, OUTSIDE the src/ governance-scan
 * root, because G-CLOCK-PURE certifies SUBSTRATE sources and this opt-in
 * presentation shell legitimately reads CLOCK_MONOTONIC for its declared
 * INTERACTIVE iteration pacing while contributing ZERO objects to pinned
 * (gate-OFF) builds. See front_end/README.md for the full rationale.
 */
#ifndef IJIM_PLAY566_INTERACT_H
#define IJIM_PLAY566_INTERACT_H

#include <stdint.h>
#include "l2_substrate/mem.h"
#include "l2_substrate/si.h"

/* Arm from the composition root if (and only if) the operator asked for it.
 * mem feeds the RDRAM source binding; si receives the pad input source when
 * pad_seam_owned==0 (a --pad-timeline leg owns the seam -> input registration
 * is REFUSED loudly, window/pixels still proceed). Returns:
 *    0  INERT (runtime knob unset / compiled without SDL support) — nothing
 *       was registered and no side effect happened at all;
 *    1  ARMED (window open or opening, observers installed);
 *   <0 named refusal (loud stderr), engine continues its normal headless life.
 * Never writes a guest byte; never touches the hashed stdout stream. */
int play566_arm_if_requested(ijim_mem_t *mem, ijim_si_state_t *si,
                             int pad_seam_owned);

/* Between-bodies pump (step-loop top boundary): SDL event poll + live pad
 * snapshot + present of any staged field + INTERACTIVE wall-clock pacing.
 * *quit_out is set to 1 when the owner asked to stop (SDL_QUIT / window close
 * / Ctrl+C routed by SDL's own signal handler into SDL_QUIT). Inert world:
 * single cached-int test, returns immediately, *quit_out stays 0. */
void play566_pump(int *quit_out);

/* [titleMenuQuitCureTMQ810] Mid-body owner-quit service (called from the
 * composition root's charge-settle clock-service edge ONLY while an
 * interactive session is armed): throttled event drain + pad liveness sample
 * through the SAME host-side handles the pacing naps already use, returning 1
 * once the owner asked to stop (window close / ESC via poll_pad / Ctrl-C).
 * Inert world (state != ARMED): single cached test, zero side effects, 0.
 * Lets quit propagate through resident-shape states that starve the
 * between-bodies pump, WITHOUT depending on guest-thread cooperation. */
int play566_service_midbody_quit(void);

/* Tear down + print the [play566] SUMMARY line (STDERR). Safe in every state
 * including never-armed (no-op). Called once at main()'s done: label. */
void play566_shutdown(void);

/* Pad device-model query callback (si.h contract: OSContPad CONT_* mask for
 * channel/now_tick; sticks ride the sibling seam below, NOT this one).
 * Exposed for the inertness selftest: with the module inactive it answers
 * honest idle (0) for EVERY channel regardless of any host key state. */
uint32_t play566_buttons(void *ctx, uint32_t channel, uint64_t now_tick);

/* [analogStickPathSTIK593] Analog stick device-model query callback
 * (si.h [analogStickPathSTIK593] contract: u16 packed low=X s8 right+,
 * high=Y s8 down+). Inert/non-armed answer is 0 = centred idle for every
 * channel. Mapping law: front_end/ijim_stick_map.h. */
uint16_t play566_stick(void *ctx, uint32_t channel, uint64_t now_tick);

/* Selftest observability: 0 = never armed (inert), 1 = armed, -1 = refused.
 * Also reports how many arm attempts observed registrations (must be 0 in an
 * off-world run). */
int play566_state(void);

/* ---------------------------------------------------------------------------
 * [playPosturePW571 PW-A] PRESENTATION POSTURE RESOLUTION (owner decision
 * 2026-11-29: the fast/memo posture is the OFFICIAL PLAY mode; byte-exact is
 * preserved for every evidence path).
 *
 * Two postures exist for how the RDP adapter entry refreshes the renderer view:
 *   PW571_POSTURE_EXACT      legacy unconditional full-store resync at every
 *                           adapter entry. Reproduces reference presentation
 *                           byte-exactly (PERF570 camera A/B: 0 of 643 frames
 *                           differ). Measured ~2.98 fields/s world rate.
 *   PW571_POSTURE_MEMO_FAST  the PERF570 mirror-memo skip (IJIM_PERF570_MEMO).
 *                           Measured 14.28 fields/s (~4x). Presentation
 *                           DIVERGES from the scored reference in
 *                           render-active eras; see
 *                           docs/playPosturePW571_impl_2026-11-29.md for the
 *                           measured cost table.
 *
 * RESOLUTION LAW (pure, no side effects — ctest-assertable truth table):
 *   interactive == 0  ->  EXACT unless IJIM_PERF570_MEMO is explicitly set
 *                        non-zero (a deliberate opt-in still works; nothing
 *                        that never arms the interactive front-end changes).
 *   interactive != 0  ->  MEMO_FAST by default; EXACT when the escape hatch
 *                        IJIM_PW571_EXACT=1 is present, or when
 *                        IJIM_PERF570_MEMO is explicitly '0'/empty.
 *   Escape hatch WINS over a conflicting IJIM_PERF570_MEMO=1: --exact means
 *   byte-exact, full stop.
 * Sentinel hygiene everywhere: '0' and empty string mean "not asked for".
 *
 * play566_arm_if_requested() calls pw571_publish_posture_() BEFORE arming the
 * RDP backend, which is what actually publishes IJIM_PERF570_MEMO into the
 * process environment for the backend's arm-time gate to read. Deterministic /
 * camera / pin legs never reach that call (they never set
 * IJIM_PLAY566_INTERACTIVE), so they stay EXACT automatically. */
#define PW571_POSTURE_EXACT      0
#define PW571_POSTURE_MEMO_FAST  1

/* Pure decision function: interactive flag in, posture constant out. */
int pw571_posture_from_env(int interactive);

/* Human-readable posture name (static storage). */
const char *pw571_posture_name(int posture);

/* Resolve AND PUBLISH the posture into the process environment via the
 * existing IJIM_PERF570_MEMO contract that the RDP backend's arm_common()
 * reads once at arm time. Returns the posture published, or -1 if the
 * setenv failed (caller must not assume its decision took effect).
 * Pure env I/O: no SDL, no window, no guest state — ctest-drivable. */
int pw571_publish_posture(int interactive);

/* [playPosturePW571 PW-E] Compile-time renderer build state as "REAL" or
 * "STUB", read from IJIM_RDP_BE_BUILT_REAL — the same verdict configure prints
 * as '[lf110] RDP_BACKEND_BUILD_STATE'. The play banner echoes it because
 * src/app/main.c only prints that line when argv carries a --rdp-* flag, so a
 * plain PLAY boot used to say nothing about whether a real paraLLEl-RDP was even
 * linked in (a silently-downgraded STUB build opens the window and renders
 * NOTHING REAL). Complements, and must not be confused with, the runtime
 * '[pw571] BACKEND state=ARMED|DISARMED' witness: compile-time presence and
 * actual device arm are two different facts. */
const char *pw571_rdp_buildstate(void);

/* [playPerfPERF570-P3] Present-policy bitflags returned by
 * p570_renderer_flags_from_env() (SDL3 removed SDL_RENDERER_ACCELERATED /
 * SDL_RENDERER_PRESENTVSYNC; these stable policy bits drive SDL_SetRenderVSync
 * and preserve the PERF570 ctest truth table). */
#define IJIM_P570_FLAG_ACCEL  0x2u
#define IJIM_P570_FLAG_VSYNC  0x4u

/* ---------------------------------------------------------------------------
 * [saveEepromAndStatesUi] LIVE SAVE-STATE REQUEST QUEUE (ImGui -> main.c).
 * The ImGui layer (play566_imgui.cpp) and the keyboard hotkeys post requests
 * here; main.c drains them at the between-bodies boundary (the ONLY safe
 * point: no guest stream live). Inert mode (front-end not armed): post is a
 * no-op-ish record that take() immediately refuses — take/has return NONE/0
 * whenever the module never armed, so headless legs can never consume one. */
enum {
	PLAY566_STATE_REQ_NONE    = 0,
	PLAY566_STATE_REQ_SAVE    = 1,
	PLAY566_STATE_REQ_LOAD    = 2,
	PLAY566_STATE_REQ_EEP_SAVE = 3
};

#ifdef __cplusplus
extern "C" {
#endif

/* Post a request (kind/path/label copied). Latest wins if one is pending.
 * Returns 1 if recorded, 0 if refused (inert / bad kind). */
int play566_post_state_req(int kind, const char *path, const char *label);
/* Cheap pending test (single cached-int read) for the step loop. */
int play566_has_state_req(void);
/* Drain: copies path/label when non-NULL, clears pending, returns kind
 * (PLAY566_STATE_REQ_NONE when nothing pending or inert). */
int play566_take_state_req(char *path_out, size_t path_cap,
                           char *label_out, size_t label_cap);
/* Floating toast (forwards to play566_imgui_notify; inert when ImGui off). */
void play566_notify_toast(const char *msg, int is_error);
/* After a successful live load: resets wall-clock pacing anchors and syncs
 * the host field counter so pacing neither stalls nor races across the
 * time jump. vi_frames = restored guest VI frame count. */
void play566_note_state_loaded(uint64_t vi_frames);

/* [saveEepromAndStatesUi] UI-prefs singleton (<cfg_dir>/ui_prefs.cfg):
 * lazy-loaded on first access, shared by ImGui and the hotkeys so the
 * active slot + stats-bar toggle have ONE owner. set_slot clamps 0..9,
 * persists atomically, returns the clamped slot. */
struct ijim_ui_prefs;
struct ijim_ui_prefs *play566_ui_prefs(void);
int play566_ui_set_slot(int slot);
void play566_ui_prefs_save_now(void);

#ifdef __cplusplus
}
#endif

#endif /* IJIM_PLAY566_INTERACT_H */
