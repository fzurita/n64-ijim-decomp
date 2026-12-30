// pc_interactive.cpp — [pcInteractive + ws2Window] single-window SDL3
// chrome overlay + live keyboard/gamepad input + AI audio sink.
//
// ws2Window architecture (ONE window, ONE ImGui context, owner-thread
// discipline — see WS2WINDOW_FINDINGS.md):
//   * The ONLY SDL window is RT64's Vulkan game window and the ONLY
//     ImGui context is RT64 Inspector's (created by
//     processDeveloperShortcut(Inspector) in RT64::Application, which
//     interactive builds now enable instead of suppress). Our menus
//     draw inside Inspector::newFrame() via the extern "C" callback
//     pc_interactive_draw_overlay() below (rt64_ws2window.patch),
//     i.e. on RT64's state/workload thread between ImGui::NewFrame()
//     and Inspector::endFrame()/Render(), under the same
//     inspectorMutex the state thread holds across that span.
//   * This module's poll thread (boot main/fiber thread) NEVER calls
//     ImGui: it pumps SDL events without consuming them
//     (SDL_PumpEvents; RT64's SDL event filter owns consumption into
//     the inspector context), reconciles gamepad hotplug from state
//     APIs, applies fullscreen window calls, and latches pad
//     snapshots. Cross-thread hand-off is atomics only (quit, pause,
//     volume/mute, fullscreen intent, UI-capture freeze, counters).
//   * The pre-ws2Window design (own SDL_Renderer chrome window + own
//     context) is retired: two contexts share Dear ImGui's
//     process-global current-context slot, and concurrent NewFrame
//     from two threads corrupted draw data (SEGV-BT,
//     PCINTERACTIVE_FINDINGS SS4.3). Single context by construction
//     makes that species impossible: there is no second context for
//     the slot to point at.
//   * Degraded mode (loud, not silent): when RT64 present is
//     suppressed (offscreen driver default, IJIM_PCINTERACTIVE_PRESENT
//     unset) the present/state threads never frame, so the overlay
//     never draws and menus are unavailable; pad latch + quit hooks
//     still work. Force IJIM_PCINTERACTIVE_PRESENT=1 for overlay
//     under the offscreen driver (headless Vulkan surface frames).
//
// Input laws mirror the shipped recomp app (play566 menus,
// ijim_pad_merge precedence, ijim_stick_map gate, scancode keymap)
// without linking recomp-coupled code. Audio sink is observe-only.
// Host-only code; source-first test exempt (no matched-C counterpart).
#include "pc_interactive.h"
#include "pc_guestmem.h"
#include "pc_gfx.h"
#include "pc_config.h" /* [ws5Pack] user config */

#include <SDL3/SDL.h>
#include <SDL3/SDL_filesystem.h> /* [menuParity] SDL_Mkdir for states dir */
#include "imgui.h"

#include <cmath>
#include <cstring>
/* [pcWinDeploy] MinGW declares neither setenv nor unsetenv
 * (probe-verified). _putenv("NAME=value") is the CRT spelling;
 * unsetenv empties via _putenv("NAME="), which every caller's
 * `getenv(...) && [0]=='1'` / presence-then-clear usage here treats
 * identically. (The master winport.h force-include is NOT used for
 * pc_port: it pollutes guest matched TUs — see pcWinDeploy FINDINGS.) */
#ifdef _WIN32
static inline int setenv(const char *name_, const char *value_, int overwrite_) {
    char buf_[1024];
    if (!name_ || !value_) {
        return -1;
    }
    if (!overwrite_ && std::getenv(name_)) {
        return 0;
    }
    size_t ln_ = std::strlen(name_), lv_ = std::strlen(value_);
    if (ln_ + lv_ + 2u > sizeof buf_) {
        return -1;
    }
    memcpy(buf_, name_, ln_);
    buf_[ln_] = '=';
    memcpy(buf_ + ln_ + 1u, value_, lv_ + 1u);
    return _putenv(buf_);
}
static inline int unsetenv(const char *name_) {
    char buf_[512];
    size_t ln_ = std::strlen(name_);
    if (!name_ || ln_ + 2u > sizeof buf_) {
        return -1;
    }
    memcpy(buf_, name_, ln_);
    buf_[ln_] = '=';
    buf_[ln_ + 1u] = 0;
    return _putenv(buf_);
}
#endif

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <ctime>
#include <mutex>
#include <sys/stat.h>
#include "pc_persistence.h" /* [menuParity] storage window paths/flush */
#include "pc_savestate.h"   /* [pcState] live save/load state requests + slot metadata */
#include "pc_worldsnap.h"   /* [worldSnap] cross-version semantic world snapshot metadata */

namespace {

// libultra CONT_* wire bits (front_end/play566_interact.c P566_* law).
constexpr uint16_t BIT_A = 0x8000, BIT_B = 0x4000, BIT_Z = 0x2000,
                   BIT_START = 0x1000, BIT_DUP = 0x0800, BIT_DDOWN = 0x0400,
                   BIT_DLEFT = 0x0200, BIT_DRIGHT = 0x0100, BIT_L = 0x0020,
                   BIT_R = 0x0010, BIT_CU = 0x0008, BIT_CD = 0x0004,
                   BIT_CL = 0x0002, BIT_CR = 0x0001;
// ijim_stick_map.h gate law constants.
constexpr double STICK_CARDINAL = 85.0, STICK_DIAGONAL = 69.0;
constexpr double STICK_DZ = 7.0 / 85.0;
constexpr int KBD_MAG = 85; // IJIM_STICK_KBD_MAG (full cardinal deflection)

std::atomic<bool> g_armed{false};
std::atomic<bool> g_paused{false};
std::atomic<bool> g_quit{false};
std::atomic<int> g_gain_pct{100}; // IJIM_AUDIO_GAIN / menu slider
std::atomic<bool> g_mute{false};
/* [menuParity] emulation speed: 1/2/4 = fields per 60 Hz present, 0 = turbo */
std::atomic<int> g_speed_mult{1};
std::atomic<bool> g_audio_flush_req{false};
std::atomic<int> g_device_mode{0}; /* 0=gamepad+keyboard, 1=keyboard only */
/* [menuParity] live status-bar rates (poll-thread written, draw-thread read) */
std::atomic<int> g_fps_x10{0};
std::atomic<int> g_sim_fps_x10{0};
std::atomic<int> g_virate_x10{0};
std::atomic<int> g_res_w{0}, g_res_h{0};
std::atomic<bool> g_fps_cfg_pending{false};
std::atomic<int> g_wide_cfg_pending{-1};
std::atomic<int> g_wide_resize_pending{0};

static void apply_fps_to_rt64() {
    /* Defer to pc_interactive_poll() so we never mutate RT64 userConfig
     * synchronously from inside Inspector::newFrame() / State::inspect(). */
    g_fps_cfg_pending.store(true);
}

static void set_emulation_speed(int nxt) {
    const int prev = g_speed_mult.exchange(nxt);
    apply_fps_to_rt64();
    if (prev != nxt) {
        g_audio_flush_req.store(true);
    }
}

static void apply_widescreen_to_rt64(int mode, bool resize_window) {
    if (resize_window) {
        g_wide_resize_pending.store(1);
    }
    g_wide_cfg_pending.store(mode);
}


// [ws2Window] Cross-thread overlay state. Written ONLY by the overlay
// draw (RT64 state thread), read by poll (main thread), and vice
// versa for request flags. No locks on ImGui objects ever cross.
std::atomic<bool> g_ui_capture{false};       // pad frozen while true
std::atomic<bool> g_fullscreen{false};       // intent state (env-persisted)
std::atomic<int> g_fs_pending{-1};           // -1 none, 0 off, 1 on
bool g_win_size_dirty = false;               // poll thread only
uint64_t g_win_size_dirty_ms = 0;            // poll thread only
std::atomic<uint64_t> g_last_overlay_ns{0};  // stale-overlay watchdog
std::atomic<unsigned> g_overlay_frames{0};
std::atomic<float> g_viewport_inset_top{0.0f};
std::atomic<float> g_viewport_inset_bottom{0.0f};

// [ws5Pack] persist the Settings-facing slice; called on the draw
// thread only (menu edits), writes pc_config struct + atomic file.
void config_save_from_settings() {
    pc_config_t *c = pc_config_mut();
    c->volume = g_gain_pct.load();
    c->mute = g_mute.load() ? 1 : 0;
    c->fullscreen = g_fullscreen.load() ? 1 : 0;
    pc_config_save();
}

std::atomic<uint64_t> g_vi{0};
std::atomic<uint32_t> g_submits{0};

SDL_Gamepad *g_pad = nullptr; // poll thread only
char g_pad_name[128] = "";

// Latched pad snapshot (written at interactive_poll on the main thread,
// read at SI service on guest threads; mutex makes the latch atomic).
std::mutex g_pad_mu;
uint16_t g_snap_btn = 0;
int8_t g_snap_sx = 0, g_snap_sy = 0;
int g_snap_have = 0;
unsigned long long g_snap_seq = 0;

// Overlay widget state. Touched ONLY on the draw thread.
bool g_show_controls = false, g_show_about = false, g_show_stats = true;
bool g_show_storage = false, g_show_states = false, g_show_rt64_editor = false;
int  g_state_slot = 0; /* active quick save/load slot 0..9 */
/* [menuParity] toast + storage/states window scratch (draw thread only) */
char g_toast_msg[192] = {};
int  g_toast_error = 0;
uint64_t g_toast_until_ms = 0;
char g_storage_edit[512] = {};
bool g_storage_edit_loaded = false;
char g_storage_status[160] = {};
char g_controls_status[160] = {};
char g_manual_state_path[640] = {};
bool g_manual_state_loaded = false;
uint64_t g_eep_writes_seen = 0;
uint64_t g_eep_toast_arm_ms = 0;
/* [menuParity] live state-request queue (UI post -> boot_main drain).
 * kind atomic; path/label mutex-guarded (latest wins, recomp law). */

constexpr uint32_t PC_KSEG0_BASE_VA       = 0x80000000u;
constexpr uint32_t PC_KSEG_PHYS_MASK      = 0x1FFFFFFFu;
constexpr uint32_t PC_RDRAM_8MB_LIMIT     = 0x00800000u;
constexpr uint32_t AUDIO_STAGE_MAX_BYTES  = 0x40000u;
constexpr uint32_t U16_LOW_MASK           = 0xFFFFu;
constexpr int32_t  AUDIO_SAMPLE_CLAMP_MAX = 32767;
constexpr int32_t  AUDIO_SAMPLE_CLAMP_MIN = -32768;

double dz_axis(double val, double deadzone) {
    double mag = std::fabs(val);
    if (mag <= deadzone) {
        return 0.0;
    }
    if (mag > 1.0) {
        mag = 1.0;
    }
    double scaled = (mag - deadzone) / (1.0 - deadzone);
    return (val < 0.0) ? -scaled : scaled;
}

// ijim_stick_map(): host axes (SDL x right+, y down+) -> wire (x right+,
// y FORWARD+), octagonal gate, Y negated at output (ares byte0=s8(-ay)).
void stick_map(double hx, double hy, int8_t *xo, int8_t *yo) {
    double X = dz_axis(hx, STICK_DZ) * STICK_CARDINAL;
    double Y = dz_axis(hy, STICK_DZ) * STICK_CARDINAL;
    double mx = std::fabs(X), my = std::fabs(Y);
    double hi = mx > my ? mx : my, lo = mx > my ? my : mx;
    double denom = STICK_DIAGONAL * hi + (STICK_CARDINAL - STICK_DIAGONAL) * lo;
    if (denom > STICK_DIAGONAL * STICK_CARDINAL) { // 5865
        double t = (STICK_DIAGONAL * STICK_CARDINAL) / denom;
        X *= t;
        Y *= t;
    }
    auto clamp85 = [](double v) {
        return v > STICK_CARDINAL ? STICK_CARDINAL
               : v < -STICK_CARDINAL ? -STICK_CARDINAL : v;
    };
    *xo = (int8_t)std::lround(clamp85(X));
    *yo = (int8_t)std::lround(-clamp85(Y));
}

bool key_down(const bool *kb, int nk, SDL_Scancode sc) {
    return (int)sc < nk && kb[sc];
}

// Fullscreen intent: called from the draw thread (menu/F11). The SDL
// window call itself is deferred to the poll thread, which performs
// it via pc_gfx_set_fullscreen() on RT64's window. Persistence hook
// for WS5 config: IJIM_PC_FULLSCREEN env is written back here.
void request_fullscreen(bool on) {
    g_fullscreen.store(on);
    g_fs_pending.store(on ? 1 : 0);
    setenv("IJIM_PC_FULLSCREEN", on ? "1" : "0", 1);
    pc_config_mut()->fullscreen = on ? 1 : 0;
    pc_config_save(); // [ws5Pack] persist across launches
    std::fprintf(stderr, "[pc-interactive] fullscreen %s requested "
                         "(applying on poll thread; IJIM_PC_FULLSCREEN=%d)\n",
                 on ? "ON" : "OFF", on ? 1 : 0);
}

// Verification hooks (env-gated, INERT by default; offscreen legs only):
//   IJIM_PCINTERACTIVE_TEST_KEYS=1            latch-inject SPACE (see below)
//   IJIM_PCINTERACTIVE_TEST_MENU_QUIT=1       clicks File -> Quit
//   IJIM_PCINTERACTIVE_TEST_SETTINGS_FS=1     open Settings, click
//                                             Fullscreen item, then F11
//   IJIM_PCINTERACTIVE_TEST_MENU_HOLD=1       hold latch-SPACE while
//                                             Settings popup open (freeze
//                                             proof), ESC to close
//   IJIM_PCINTERACTIVE_TEST_PAUSE_AT=<vi>     pause on at vi, off +240 fields
//   IJIM_PCINTERACTIVE_TEST_DELAY_MS=<n>      base stage offset (default 150)
// SDL3 synthetic key events do not update SDL_GetKeyboardState
// (R-W3), so KEYS/MENU_HOLD inject at the latch (g_test_space_held);
// mouse clicks DO reach the ImGui backend through RT64's event
// filter (events are targeted at the RT64 window ID). Both paths are
// labelled in logs; the real-key path is the same latch code fed by
// SDL_GetKeyboardState after SDL_PumpEvents().
uint64_t g_test_t0_ns = 0;
bool g_test_keys_done = false;
bool g_test_space_held = false; // poll thread only
uint32_t test_window_id() {
    return pc_gfx_window_id();
}
void push_key(SDL_Scancode sc, bool down) {
    if (sc == SDL_SCANCODE_SPACE) {
        g_test_space_held = down;
    }
    SDL_Event e{};
    e.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    e.key.scancode = sc;
    e.key.key = SDL_GetKeyFromScancode(sc, SDL_KMOD_NONE, false);
    e.key.mod = SDL_KMOD_NONE;
    e.key.repeat = false;
    e.key.windowID = test_window_id();
    SDL_PushEvent(&e);
    std::fprintf(stderr, "[pc-interactive-test] pushed KEY %s scancode=%d win=%u\n",
                 down ? "DOWN" : "UP", (int)sc, e.key.windowID);
}
void push_click(float x, float y, bool down) {
    uint32_t wid = test_window_id();
    SDL_Event m{};
    m.type = SDL_EVENT_MOUSE_MOTION;
    m.motion.x = x;
    m.motion.y = y;
    m.motion.windowID = wid;
    SDL_PushEvent(&m);
    SDL_Event e{};
    e.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
    e.button.button = SDL_BUTTON_LEFT;
    e.button.x = x;
    e.button.y = y;
    e.button.clicks = 1;
    e.button.windowID = wid;
    SDL_PushEvent(&e);
    std::fprintf(stderr, "[pc-interactive-test] pushed %s (%.0f,%.0f) +motion win=%u\n",
                 down ? "DOWN" : "UP", x, y, wid);
}
unsigned long long test_delay_ms() {
    const char *d = std::getenv("IJIM_PCINTERACTIVE_TEST_DELAY_MS");
    if (d && d[0]) {
        return std::strtoull(d, nullptr, 10);
    }
    return 150ull;
}
void test_hooks(uint64_t vi_fields) {
    if (!g_test_t0_ns) {
        g_test_t0_ns = SDL_GetTicksNS();
    }
    uint64_t ms = (SDL_GetTicksNS() - g_test_t0_ns) / 1000000ull;
    const unsigned long long D = test_delay_ms();
    if (std::getenv("IJIM_PCINTERACTIVE_TEST_KEYS")) {
        if (!g_test_keys_done && ms >= D) {
            g_test_space_held = true;
            std::fprintf(stderr, "[pc-interactive-test] latch SPACE held (injection)\n");
            g_test_keys_done = true;
        } else if (g_test_keys_done && vi_fields >= 3900) {
            g_test_space_held = false;
            g_test_keys_done = false;
            unsetenv("IJIM_PCINTERACTIVE_TEST_KEYS");
        }
    }
    if (std::getenv("IJIM_PCINTERACTIVE_TEST_MENU_QUIT")) {
        // Press/release must land in SEPARATE frames for ImGui menu hit logic.
        static int stage = 0;
        if (stage == 0 && ms >= D) {
            push_click(24, 10, true);
            stage = 1;
        }
        else if (stage == 1 && ms >= D + 170) {
            push_click(24, 10, false);
            stage = 2;
        }
        else if (stage == 2 && ms >= D + 550) {
            push_click(24, 38, true);
            stage = 3;
        }
        else if (stage == 3 && ms >= D + 750) {
            push_click(24, 38, false);
            stage = 4;
            unsetenv("IJIM_PCINTERACTIVE_TEST_MENU_QUIT");
        }
    }
    if (std::getenv("IJIM_PCINTERACTIVE_TEST_SETTINGS_FS")) {
        static int stage = 0;
        if (stage == 0 && ms >= D) {
            push_click(83, 10, true);
            stage = 1;
        }
        else if (stage == 1 && ms >= D + 500) {
            push_click(83, 10, false);
            stage = 2;
        }
        else if (stage == 2 && ms >= D + 1200) {
            push_click(110, 162, true);
            stage = 3;
        }
        else if (stage == 3 && ms >= D + 1400) {
            push_click(110, 162, false);
            stage = 4;
        }
        else if (stage == 4 && ms >= D + 2200) {
            push_key(SDL_SCANCODE_F11, true);
            stage = 5;
        }
        else if (stage == 5 && ms >= D + 2400) {
            push_key(SDL_SCANCODE_F11, false);
            stage = 6;
            unsetenv("IJIM_PCINTERACTIVE_TEST_SETTINGS_FS");
        }
    }
    if (std::getenv("IJIM_PCINTERACTIVE_TEST_MENU_HOLD")) {
        static int stage = 0;
        if (stage == 0 && ms >= D) {
            g_test_space_held = true;
            stage = 1;
            std::fprintf(stderr, "[pc-interactive-test] MENU_HOLD latch SPACE held (expect FREEZE once Settings opens)\n");
        }
        else if (stage == 1 && ms >= D + 800) {
            push_click(83, 10, true);
            stage = 2;
        }
        else if (stage == 2 && ms >= D + 1000) {
            push_click(83, 10, false);
            stage = 3;
        }
        else if (stage == 3 && ms >= D + 4000) {
            push_key(SDL_SCANCODE_ESCAPE, true);
            stage = 4;
        }
        else if (stage == 4 && ms >= D + 4200) {
            push_key(SDL_SCANCODE_ESCAPE, false);
            stage = 5;
        }
        else if (stage == 5 && ms >= D + 4600) {
            // Move synthetic mouse off the menu bar, then click in
            // the game area: ImGui menus close on click-outside
            // (ESC alone does not close them in this version; leg
            // evidence menuhold4). Thaw must follow within a frame.
            SDL_Event m{};
            m.type = SDL_EVENT_MOUSE_MOTION;
            m.motion.x = 400;
            m.motion.y = 300;
            m.motion.windowID = test_window_id();
            SDL_PushEvent(&m);
            std::fprintf(stderr, "[pc-interactive-test] MENU_HOLD motion away to (400,300)\n");
            stage = 6;
        }
        else if (stage == 6 && ms >= D + 4800) {
            push_click(400, 300, true);
            stage = 7;
        }
        else if (stage == 7 && ms >= D + 5000) {
            push_click(400, 300, false);
            stage = 8;
        }
        else if (stage == 8 && ms >= D + 5800) {
            g_test_space_held = false;
            stage = 9;
            unsetenv("IJIM_PCINTERACTIVE_TEST_MENU_HOLD");
            std::fprintf(stderr, "[pc-interactive-test] MENU_HOLD done (latch released)\n");
        }
    }
    if (const char *pa = std::getenv("IJIM_PCINTERACTIVE_TEST_PAUSE_AT")) {
        unsigned long long at = std::strtoull(pa, nullptr, 10);
        static uint64_t pause_on_ns = 0;
        if (at && vi_fields >= at && !g_paused.load()) {
            g_paused.store(true);
            pause_on_ns = SDL_GetTicksNS();
            std::fprintf(stderr, "[pc-interactive-test] PAUSE ON at vi=%llu\n", (unsigned long long)vi_fields);
        } else if (at && g_paused.load() && pause_on_ns &&
                   SDL_GetTicksNS() - pause_on_ns >= 4000000000ull) {
            g_paused.store(false);
            unsetenv("IJIM_PCINTERACTIVE_TEST_PAUSE_AT"); // one-shot hook
            std::fprintf(stderr, "[pc-interactive-test] PAUSE OFF after 4s wall at vi=%llu (frozen during pause)\n", (unsigned long long)vi_fields);
        }
    }
}

// Sample keyboard (scancodes) + first gamepad into the latch.
// Keyboard split (unconditional, shipped law): arrows = D-pad bits only;
// WASD + numpad 8426 = stick only; letter actions layout-independent.
// [ws2Window] UI-capture freeze: when the overlay reports capture
// (menu popup open / menu-bar hover / dialog open / text input) the
// merged snapshot is forced to zero — keyboard AND gamepad AND the
// test latch injection — and the transition is logged once.
static const char *pc_pad_virtual_name(int code) {
    switch (code) {
    case PC_PAD_LTRIGGER:
        return "LT";
    case PC_PAD_RTRIGGER:
        return "RT";
    case PC_PAD_RSTICK_U:
        return "R-Stick Up";
    case PC_PAD_RSTICK_D:
        return "R-Stick Down";
    case PC_PAD_RSTICK_L:
        return "R-Stick Left";
    case PC_PAD_RSTICK_R:
        return "R-Stick Right";
    default:
        return nullptr;
    }
}

static bool pc_pad_input_held(SDL_Gamepad *pad, int code) {
    if (!pad || code < 0) {
        return false;
    }
    if (code < (int)SDL_GAMEPAD_BUTTON_COUNT)
        return SDL_GetGamepadButton(pad, (SDL_GamepadButton)code);
    switch (code) {
    case PC_PAD_LTRIGGER:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 16384;
    case PC_PAD_RTRIGGER:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 16384;
    case PC_PAD_RSTICK_U:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) < -14746;
    case PC_PAD_RSTICK_D:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) > 14746;
    case PC_PAD_RSTICK_L:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) < -14746;
    case PC_PAD_RSTICK_R:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) > 14746;
    default:
        return false;
    }
}

void latch_pad_state() {
    uint16_t btn = 0;
    int8_t ksx = 0, ksy = 0;
    {
        int nk = 0;
        const bool *kb = SDL_GetKeyboardState(&nk);
        if (kb) {
            // Actions: exact recomp ijim_bindings_default SDL slots, remappable
            // via config key_<button> scancodes (alt aliases J / LCTRL / Z).
            const pc_config_t *cfg = pc_config_get();
            auto kd = [&](int sc) {
                return sc >= 0 && sc < nk && kb[sc];
            };
            if (kd(cfg->bind[PC_BIND_A]) || key_down(kb, nk, SDL_SCANCODE_J)) {
                btn |= BIT_A;
            }
            if (kd(cfg->bind[PC_BIND_B]) || key_down(kb, nk, SDL_SCANCODE_LCTRL)) {
                btn |= BIT_B;
            }
            if (kd(cfg->bind[PC_BIND_Z]) || key_down(kb, nk, SDL_SCANCODE_Z)) {
                btn |= BIT_Z;
            }
            if (kd(cfg->bind[PC_BIND_START])) {
                btn |= BIT_START;
            }
            if (kd(cfg->bind[PC_BIND_L])) {
                btn |= BIT_L;
            }
            if (kd(cfg->bind[PC_BIND_R])) {
                btn |= BIT_R;
            }
            // D-pad (remappable, defaults to arrow keys).
            if (kd(cfg->bind[PC_BIND_DUP])) {
                btn |= BIT_DUP;
            }
            if (kd(cfg->bind[PC_BIND_DDOWN])) {
                btn |= BIT_DDOWN;
            }
            if (kd(cfg->bind[PC_BIND_DLEFT])) {
                btn |= BIT_DLEFT;
            }
            if (kd(cfg->bind[PC_BIND_DRIGHT])) {
                btn |= BIT_DRIGHT;
            }
            // C-buttons: ; . , / defaults, remappable via config key_c*.
            if (kd(cfg->bind[PC_BIND_CU])) {
                btn |= BIT_CU;
            }
            if (kd(cfg->bind[PC_BIND_CD])) {
                btn |= BIT_CD;
            }
            if (kd(cfg->bind[PC_BIND_CL])) {
                btn |= BIT_CL;
            }
            if (kd(cfg->bind[PC_BIND_CR])) {
                btn |= BIT_CR;
            }
            // Analog stick: WASD + Numpad (2/4/6/8), mag 85 (recomp parity).
            int sx = 0, sy = 0;
            if (key_down(kb, nk, SDL_SCANCODE_D) || key_down(kb, nk, SDL_SCANCODE_KP_6)) {
                sx += KBD_MAG;
            }
            if (key_down(kb, nk, SDL_SCANCODE_A) || key_down(kb, nk, SDL_SCANCODE_KP_4)) {
                sx -= KBD_MAG;
            }
            if (key_down(kb, nk, SDL_SCANCODE_W) || key_down(kb, nk, SDL_SCANCODE_KP_8)) {
                sy += KBD_MAG;
            }
            if (key_down(kb, nk, SDL_SCANCODE_S) || key_down(kb, nk, SDL_SCANCODE_KP_2)) {
                sy -= KBD_MAG;
            }
            ksx = (int8_t)sx;
            ksy = (int8_t)sy;
            if (g_test_space_held) {
                btn |= BIT_A; // test-hook injection (see above)
            }
        }
    }
    uint16_t pbtn = 0;
    double phx = 0.0, phy = 0.0;
    /* [menuParity] Keyboard Only device mode: gamepad ignored entirely */
    const bool have_pad = g_pad != nullptr && g_device_mode.load() == 0;
    if (have_pad) {
        // ijim_bindings_default pad slots (SDL3 standard mapping + virtual
        // triggers and right-stick C-buttons, matching recomp).
        const pc_config_t *cfg = pc_config_get();
        auto pbc = [&](int idx) {
            return pc_pad_input_held(g_pad, cfg->pad_bind[idx]);
        };
        if (pbc(PC_BIND_A)) {
            pbtn |= BIT_A;
        }
        if (pbc(PC_BIND_B) || SDL_GetGamepadButton(g_pad, SDL_GAMEPAD_BUTTON_WEST)) {
            pbtn |= BIT_B; // +WEST alias law
        }
        if (pbc(PC_BIND_Z)) {
            pbtn |= BIT_Z;
        }
        if (pbc(PC_BIND_START)) {
            pbtn |= BIT_START;
        }
        if (pbc(PC_BIND_L)) {
            pbtn |= BIT_L;
        }
        if (pbc(PC_BIND_R)) {
            pbtn |= BIT_R;
        }
        if (pbc(PC_BIND_DUP)) {
            pbtn |= BIT_DUP;
        }
        if (pbc(PC_BIND_DDOWN)) {
            pbtn |= BIT_DDOWN;
        }
        if (pbc(PC_BIND_DLEFT)) {
            pbtn |= BIT_DLEFT;
        }
        if (pbc(PC_BIND_DRIGHT)) {
            pbtn |= BIT_DRIGHT;
        }
        if (pbc(PC_BIND_CU)) {
            pbtn |= BIT_CU;
        }
        if (pbc(PC_BIND_CD)) {
            pbtn |= BIT_CD;
        }
        if (pbc(PC_BIND_CL)) {
            pbtn |= BIT_CL;
        }
        if (pbc(PC_BIND_CR)) {
            pbtn |= BIT_CR;
        }
        phx = (double)SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFTX) / 32768.0;
        phy = (double)SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFTY) / 32768.0;
    }
    // ijim_pad_merge law: buttons OR; stick uses gamepad when deflected,
    // otherwise falls back to keyboard WASD/Numpad so keyboard movement
    // keeps working even when a gamepad is connected.
    int8_t sx = ksx, sy = ksy;
    if (have_pad) {
        int8_t psx = 0, psy = 0;
        stick_map(phx, phy, &psx, &psy);
        if (psx != 0 || psy != 0) {
            sx = psx;
            sy = psy;
        }
    }
    uint16_t nb2 = (uint16_t)(btn | pbtn);
    // [ws2Window] input isolation: UI capture freezes guest pad input.
    const bool capture = g_ui_capture.load();
    static bool was_capture = false; // poll thread only
    if (capture != was_capture) {
        was_capture = capture;
        std::fprintf(stderr, "[pc-interactive] pad %s (ui_capture=%d raw_btn=0x%04x)\n",
                     capture ? "FREEZE" : "THAW", capture ? 1 : 0, nb2);
    }
    if (capture) {
        nb2 = 0;
        sx = 0;
        sy = 0;
    }
    {
        static uint16_t last_logged = 0xFFFFu;
        if (nb2 != last_logged) {
            last_logged = nb2;
            std::fprintf(stderr, "[pc-interactive] latch btn=0x%04x (kbd=0x%04x pad=0x%04x have_pad=%d frozen=%d)\n",
                         nb2, btn, pbtn, have_pad ? 1 : 0, capture ? 1 : 0);
        }
    }
    std::lock_guard<std::mutex> lk(g_pad_mu);
    g_snap_btn = nb2;
    g_snap_sx = sx;
    g_snap_sy = sy;
    g_snap_have = 1;
    g_snap_seq++;
}

void open_first_gamepad() {
    if (g_pad) {
        return;
    }
    int n = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    for (int i = 0; ids && i < n; i++) {
        g_pad = SDL_OpenGamepad(ids[i]);
        if (g_pad) {
            snprintf(g_pad_name, sizeof g_pad_name, "%s",
                     SDL_GetGamepadStringForType(SDL_GetGamepadType(g_pad))
                         ? SDL_GetGamepadStringForType(SDL_GetGamepadType(g_pad)) : "(gamepad)");
            const char *nm = SDL_GetGamepadName(g_pad);
            if (nm && nm[0]) {
                snprintf(g_pad_name, sizeof g_pad_name, "%s", nm);
            }
            std::fprintf(stderr, "[pc-interactive] gamepad opened: %s (id=%u)\n",
                         g_pad_name, (unsigned)ids[i]);
            break;
        }
    }
    if (ids) {
        SDL_free(ids);
    }
}

// [ws2Window] Hotplug reconcile WITHOUT consuming SDL events: at most
// every 250 ms wall (poll thread), compare the open pad's instance ID
// against SDL_GetGamepads(); close on disappearance, open the first
// available otherwise. No reprobe storm: the cadence gate bounds
// SDL_GetGamepads calls, and open attempts only happen when the list
// is non-empty or a pad vanished. SDL_PumpEvents (called before this
// in poll) keeps SDL's internal device state current.
void reconcile_gamepad() {
    static uint64_t last_ns = 0; // poll thread only
    uint64_t now = SDL_GetTicksNS();
    if (last_ns && now - last_ns < 250000000ull) {
        return;
    }
    last_ns = now;
    if (g_pad) {
        SDL_JoystickID my = SDL_GetGamepadID(g_pad); // instance ID (SDL3)
        int n = 0;
        SDL_JoystickID *ids = SDL_GetGamepads(&n);
        bool present = false;
        for (int i = 0; ids && i < n; i++)
            if (ids[i] == my) {
                present = true;
                break;
            }
        if (ids) {
            SDL_free(ids);
        }
        if (!present) {
            std::fprintf(stderr, "[pc-interactive] gamepad removed (id=%u); closing\n",
                         (unsigned)my);
            SDL_CloseGamepad(g_pad);
            g_pad = nullptr;
            g_pad_name[0] = 0;
        }
    }
    if (!g_pad) {
        open_first_gamepad();
    }
}

// ---------- audio sink (observe-only; play566_audio law) ----------
std::atomic<bool> g_audio_on{false};
SDL_AudioStream *g_stream = nullptr;
uint32_t g_stream_rate = 0;
bool g_stream_resumed = false;
bool g_dev_failed = false;
uint64_t g_open_ns = 0;
unsigned long long g_feeds = 0, g_bytes = 0, g_qdrop = 0;

bool audio_try_open(uint32_t rate_hz) {
    if (!rate_hz) {
        rate_hz = 32006;
    }
    SDL_AudioSpec spec{};
    spec.freq = (int)rate_hz;
    spec.format = SDL_AUDIO_S16;
    spec.channels = 2;
    g_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
                                         &spec, nullptr, nullptr);
    if (!g_stream) {
        g_dev_failed = true;
        std::fprintf(stderr, "[pc-interactive-audio] DEVICE-OPEN REFUSED rate=%u err=%s\n",
                     rate_hz, SDL_GetError());
        return false;
    }
    g_stream_rate = rate_hz;
    g_open_ns = SDL_GetTicksNS();
    g_stream_resumed = false; // preroll law: resume after ~120ms queued
    std::fprintf(stderr, "[pc-interactive-audio] DEV OPENED want=%uHz S16 stereo (preroll)\n", rate_hz);
    return true;
}

std::atomic<float> g_ui_scale{1.0f};
float g_applied_ui_scale = 0.0f; // draw thread only

static float ui_s() {
    return g_applied_ui_scale > 0.0f ? g_applied_ui_scale : 1.0f;
}

static float compute_ui_scale_for_win(SDL_Window *win) {
    if (!win) {
        return 1.0f;
    }
    float ds = SDL_GetWindowDisplayScale(win);
    float pd = SDL_GetWindowPixelDensity(win);
    if (ds <= 0.0f) {
        ds = 1.0f;
    }
    if (pd <= 0.0f) {
        pd = 1.0f;
    }
    float s = ds / pd;
    return (s < 0.5f) ? 1.0f : s;
}

void apply_clean_style(float scale) {
    ImGuiStyle &st = ImGui::GetStyle();
    st = ImGuiStyle();
    ImGui::StyleColorsDark();
    st.WindowRounding = 4.0f;
    st.FrameRounding = 3.0f;
    st.PopupRounding = 4.0f;
    st.ScrollbarRounding = 4.0f;
    st.WindowBorderSize = 1.0f;
    st.FramePadding = ImVec2(6.0f, 3.0f);
    st.ItemSpacing = ImVec2(8.0f, 4.0f);
    st.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.11f, 0.12f, 0.15f, 0.98f);
    st.Colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.10f, 0.13f, 0.96f);
    st.ScaleAllSizes(scale);
    st.FontSizeBase = 15.0f;
    st.FontScaleDpi = scale;
}

/* [menuParity] slot/data-dir law (mirrors recomp ijim_storage_*):
 * <data_dir>/states/slot_<N>.ck, N clamped 0..9. Data dir = dirname of
 * the configured EEPROM path, else the persistence default data dir. */
void pc_data_dir_resolved(char *buf, unsigned len)
{
    const pc_config_t *cfg = pc_config_get();
    if (cfg->eeprom_path[0]) {
        snprintf(buf, len, "%s", cfg->eeprom_path);
        char *s = strrchr(buf, '/');
#ifdef _WIN32
        char *s2 = strrchr(buf, '\\');
        if (s2 && (!s || s2 > s)) {
            s = s2;
        }
#endif
        if (s) {
            *s = 0;
        }
        if (buf[0]) {
            return;
        }
    }
    char def[512];
    pc_persist_default_data_dir(def, sizeof(def));
    snprintf(buf, len, "%s", def);
}

/* [menuParity] toast + SDL dialogs (mirror recomp law) */
void pc_toast(const char *msg, int is_error)
{
    snprintf(g_toast_msg, sizeof(g_toast_msg), "%s", msg ? msg : "");
    g_toast_error = is_error ? 1 : 0;
    g_toast_until_ms = SDL_GetTicks() + 3000;
}
static void SDLCALL pc_folder_dialog_cb(void *, const char *const *filelist, int)
{
    if (!filelist || !filelist[0]) {
        return;
    }
    snprintf(g_storage_edit, sizeof(g_storage_edit), "%s", filelist[0]);
    g_storage_edit_loaded = true;
}
static const SDL_DialogFileFilter kStateDialogFilters[] = {
    { "Save states (*.ck)", "ck" },
    { "All files", "*" },
};
static const char *base_name_of(const char *path)
{
    const char *base = path;
    for (const char *cur = path; *cur; cur++)
        if (*cur == '/' || *cur == '\\') {
            base = cur + 1;
        }
    return base;
}
static void append_ck_if_missing(char *buf, size_t cap)
{
    const char *b = base_name_of(buf);
    size_t n = std::strlen(b);
    if (n >= 3 && std::strcmp(b + n - 3, ".ck") == 0) {
        return;
    }
    if (std::strlen(buf) + 4 <= cap)
        std::strncat(buf, ".ck", cap - std::strlen(buf) - 1);
}
static void SDLCALL pc_save_state_dialog_cb(void *, const char *const *filelist, int)
{
    if (!filelist || !filelist[0] || !filelist[0][0]) {
        return;
    }
    char path[640];
    snprintf(path, sizeof(path), "%s", filelist[0]);
    append_ck_if_missing(path, sizeof(path));
    pc_state_request_save(path, -1);
}
static void SDLCALL pc_load_state_dialog_cb(void *, const char *const *filelist, int)
{
    if (!filelist || !filelist[0] || !filelist[0][0]) {
        return;
    }
    pc_state_request_load(filelist[0], -1);
}
static SDL_Window *pc_ui_window(void)
{
    uint32_t id = pc_gfx_window_id();
    return id ? SDL_GetWindowFromID(id) : nullptr;
}
static void ensure_states_dir_live(char *sdir_out, size_t cap)
{
    char dir[512];
    pc_data_dir_resolved(dir, sizeof(dir));
    SDL_CreateDirectory(dir);
    char sdir[600];
    snprintf(sdir, sizeof(sdir), "%s/states", dir);
    SDL_CreateDirectory(sdir);
    if (sdir_out && cap) {
        snprintf(sdir_out, cap, "%s", sdir);
    }
}
static void open_states_dialog(bool save)
{
    SDL_Window *win = pc_ui_window();
    if (!win) {
        pc_toast("No window for file dialog", 1);
        return;
    }
    char def[608];
    ensure_states_dir_live(def, sizeof(def) - 2);
    size_t dn = std::strlen(def);
    if (dn > 0 && def[dn - 1] != '/' && def[dn - 1] != '\\' && dn + 2 < sizeof(def)) {
#ifdef _WIN32
        def[dn] = '\\';
#else
        def[dn] = '/';
#endif
        def[dn + 1] = '\0';
    }
    if (save)
        SDL_ShowSaveFileDialog(pc_save_state_dialog_cb, nullptr, win,
                               kStateDialogFilters, 2, def);
    else
        SDL_ShowOpenFileDialog(pc_load_state_dialog_cb, nullptr, win,
                               kStateDialogFilters, 2, def, false);
}
static bool slot_file_info(int slot, char *path_out, size_t cap,
                           char *when_out, size_t wcap, long long *size_out,
                           uint32_t *vi_out, uint32_t *ram_out,
                           pc_worldsnap_hdr_t *ws_out, int *kind_out)
{
    char dir[512], spath[640];
    pc_data_dir_resolved(dir, sizeof(dir));
    pc_state_slot_path(dir, slot, spath, sizeof(spath));
    if (path_out && cap) {
        snprintf(path_out, cap, "%s", spath);
    }
    if (kind_out) {
        *kind_out = 0;
    }
    SDL_PathInfo info{};
    if (!SDL_GetPathInfo(spath, &info)) {
        return false;
    }
    uint32_t svi = 0, sram = 0;
    int kind = pc_state_peek_header(spath, &svi, &sram);
    if (kind == 0) {
        return false;
    }
    if (kind == 2 && ws_out)
        pc_worldsnap_peek_header(spath, ws_out);
    if (kind_out) {
        *kind_out = kind;
    }
    if (size_out) {
        *size_out = (long long)info.size;
    }
    if (vi_out) {
        *vi_out = svi;
    }
    if (ram_out) {
        *ram_out = sram;
    }
    if (when_out && wcap) {
        std::time_t t = (std::time_t)SDL_NS_TO_SECONDS(info.modify_time);
        std::tm tmv{};
#ifdef _WIN32
        localtime_s(&tmv, &t);
#else
        localtime_r(&t, &tmv);
#endif
        std::strftime(when_out, wcap, "%Y-%m-%d %H:%M", &tmv);
    }
    return true;
}
static void select_state_slot(int slot, bool show_toast)
{
    if (slot < 0) {
        slot = 0;
    }
    if (slot > 9) {
        slot = 9;
    }
    g_state_slot = slot;
    pc_config_mut()->state_slot = slot;
    pc_config_save();
    char dir[512];
    pc_data_dir_resolved(dir, sizeof(dir));
    pc_state_slot_path(dir, slot, g_manual_state_path, sizeof(g_manual_state_path));
    g_manual_state_loaded = true;
    if (show_toast) {
        char mbuf[64];
        snprintf(mbuf, sizeof(mbuf), "Active slot: Slot %d", slot);
        pc_toast(mbuf, 0);
    }
}
static void trigger_slot_save(int slot)
{
    char dir[512], path[640];
    pc_data_dir_resolved(dir, sizeof(dir));
    pc_state_slot_path(dir, slot, path, sizeof(path));
    pc_state_request_save(path, slot);
}
static void trigger_slot_load(int slot)
{
    char dir[512], path[640];
    pc_data_dir_resolved(dir, sizeof(dir));
    pc_state_slot_path(dir, slot, path, sizeof(path));
    pc_state_request_load(path, slot);
}
static void draw_toast(bool is_fs)
{
    if (!g_toast_msg[0]) {
        return;
    }
    uint64_t now = SDL_GetTicks();
    if (now >= g_toast_until_ms) {
        g_toast_msg[0] = '\0';
        return;
    }
    const float remain = (float)(g_toast_until_ms - now) / 3000.0f;
    ImVec4 col = g_toast_error ? ImVec4(0.95f, 0.45f, 0.35f, 1.0f)
                               : ImVec4(0.45f, 0.92f, 0.50f, 1.0f);
    col.w = remain < 0.25f ? remain * 4.0f : 1.0f;
    const float s = ui_s();
    const ImVec2 disp = ImGui::GetIO().DisplaySize;
    const float top_y = is_fs ? (10.0f * s) : (ImGui::GetFrameHeight() + 10.0f * s);
    ImGui::SetNextWindowPos(ImVec2(disp.x - 10.0f * s, top_y), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.85f * col.w);
    const ImGuiWindowFlags tf = ImGuiWindowFlags_NoInputs |
        ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##pc_toast", nullptr, tf))
        ImGui::TextColored(col, "%s", g_toast_msg);
    ImGui::End();
}

/* [menuParity] capture-to-bind state (poll thread scans raw SDL state
 * while armed; draw thread owns the atomic). */
std::atomic<int> g_capture_act{-1};
/* [menuParity] poll->draw capture handoff (act index+1, key, pad; -1 none) */
std::atomic<int> g_cap_pending_act{-1};
std::atomic<int> g_cap_pending_key{-1};
std::atomic<int> g_cap_pending_pad{-1};
static const char *const kPcBindLabels[PC_BIND_COUNT] = {
    "A", "B", "Z", "START", "L", "R",
    "D-UP", "D-DOWN", "D-LEFT", "D-RIGHT",
    "C-UP", "C-DOWN", "C-LEFT", "C-RIGHT"
};

void draw_controls_window() {
    /* [menuParity] apply poll-thread capture result (draw-thread owned) */
    {
        const int p_act = g_cap_pending_act.exchange(-1);
        if (p_act >= 0 && p_act < PC_BIND_COUNT) {
            const int fk = g_cap_pending_key.load();
            const int fp = g_cap_pending_pad.load();
            pc_config_t *mcfg = pc_config_mut();
            if (fk >= 0) {
                mcfg->bind[p_act] = fk;
            }
            if (fp >= 0) {
                mcfg->pad_bind[p_act] = fp;
            }
            pc_config_save();
            snprintf(g_controls_status, sizeof(g_controls_status),
                     "Bound %s (saved)", kPcBindLabels[p_act]);
            g_capture_act.store(-1);
        }
    }
    if (!g_show_controls) {
        return;
    }
    const float s = ui_s();
    ImGui::SetNextWindowSize(ImVec2(540.0f * s, 540.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Controls & Gamepad", &g_show_controls, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::Text("Connected Gamepad: %s", g_pad ? g_pad_name : "None (plug in anytime)");
    const pc_config_t *cfg = pc_config_get();
    int dev = g_device_mode.load();
    ImGui::TextUnformatted("Active Input Mode:");
    ImGui::SameLine();
    if (ImGui::RadioButton("Gamepad + Keyboard", &dev, 0)) {
        g_device_mode.store(0);
        pc_config_mut()->device_mode = 0;
        pc_config_save();
        snprintf(g_controls_status, sizeof(g_controls_status), "Saved");
    }
    ImGui::SameLine();
    if (ImGui::RadioButton("Keyboard Only", &dev, 1)) {
        g_device_mode.store(1);
        pc_config_mut()->device_mode = 1;
        pc_config_save();
        snprintf(g_controls_status, sizeof(g_controls_status), "Saved");
    }
    ImGui::Separator();
    const int cap = g_capture_act.load();
    if (cap >= 0 && cap < PC_BIND_COUNT) {
        ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.25f, 1.0f),
                           "Listening for [%s]: press a key, gamepad button, trigger, or right stick (ESC cancels)...",
                           kPcBindLabels[cap]);
    } else {
        ImGui::TextDisabled("Click Rebind on any action to map a key, gamepad button, trigger, or right stick.");
    }
    if (ImGui::BeginTable("bindings_tbl", 3,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("N64 Action", ImGuiTableColumnFlags_WidthFixed, 92.0f * s);
        ImGui::TableSetupColumn("Current Binding", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Map", ImGuiTableColumnFlags_WidthFixed, 92.0f * s);
        ImGui::TableHeadersRow();
        for (int a = 0; a < PC_BIND_COUNT; a++) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(kPcBindLabels[a]);
            ImGui::TableSetColumnIndex(1);
            char desc[128];
            const int sc = cfg->bind[a];
            const char *kn = (sc >= 0 && sc < SDL_SCANCODE_COUNT)
                                 ? SDL_GetScancodeName((SDL_Scancode)sc) : nullptr;
            const int pb = cfg->pad_bind[a];
            const char *pn = (pb >= 0 && pb < (int)SDL_GAMEPAD_BUTTON_COUNT)
                                 ? SDL_GetGamepadStringForButton((SDL_GamepadButton)pb)
                                 : pc_pad_virtual_name(pb);
            /* shipped alt aliases (recomp parity): A=J, B=Left Ctrl, Z=Z */
            const char *alt = (a == PC_BIND_A) ? " / J"
                            : (a == PC_BIND_B) ? " / Left Ctrl"
                            : (a == PC_BIND_Z) ? " / Z" : "";
            snprintf(desc, sizeof(desc), "%s%s%s%s",
                     (kn && kn[0]) ? kn : "-", alt,
                     (pn && pn[0]) ? "  |  Pad: " : "",
                     (pn && pn[0]) ? pn : "");
            ImGui::TextUnformatted(desc);
            ImGui::TableSetColumnIndex(2);
            ImGui::PushID(a);
            const bool armed = (cap == a);
            if (ImGui::Button(armed ? "Cancel" : "Rebind", ImVec2(-1.0f, 0.0f))) {
                g_capture_act.store(armed ? -1 : a);
                g_controls_status[0] = '\0';
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    ImGui::TextDisabled("Analog Stick: Gamepad Left Stick or WASD / Numpad (2/4/6/8)");
    if (ImGui::Button("Reset Defaults")) {
        pc_config_reset_bindings();
        g_capture_act.store(-1);
        pc_config_save();
        snprintf(g_controls_status, sizeof(g_controls_status), "Defaults restored + saved");
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) {
        g_capture_act.store(-1);
        g_show_controls = false;
    }
    if (g_controls_status[0]) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.55f, 0.90f, 0.55f, 1.0f), "%s", g_controls_status);
    }
    ImGui::End();
}

void draw_storage_window() {
    if (!g_show_storage) {
        return;
    }
    if (!g_storage_edit_loaded) {
        pc_data_dir_resolved(g_storage_edit, sizeof(g_storage_edit));
        g_storage_edit_loaded = true;
    }
    const float s = ui_s();
    ImGui::SetNextWindowSize(ImVec2(560.0f * s, 260.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Storage Settings", &g_show_storage, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::TextUnformatted("Game Data Directory (EEPROM saves):");
    ImGui::SetNextItemWidth(-96.0f * s);
    ImGui::InputText("##data_dir", g_storage_edit, sizeof(g_storage_edit));
    ImGui::SameLine();
    if (ImGui::Button("Browse...")) {
        SDL_Window *win = pc_ui_window();
        if (win) {
            SDL_ShowOpenFolderDialog(pc_folder_dialog_cb, nullptr, win, g_storage_edit, false);
        }
        else {
            pc_toast("No window for folder dialog", 1);
        }
    }
    char eep_path[640], pak_path[640], states_path[640];
    snprintf(eep_path, sizeof(eep_path), "%s/eeprom.bin", g_storage_edit);
    snprintf(pak_path, sizeof(pak_path), "%s/controllerpak0.mpk", g_storage_edit);
    snprintf(states_path, sizeof(states_path), "%s/states", g_storage_edit);
    struct stat st{};
    const bool eep_exists = stat(eep_path, &st) == 0;
    const char *active_eep = pc_persist_eep_path();
    ImGui::Text("Active EEPROM: %s%s",
                active_eep[0] ? active_eep : "(disabled)",
                active_eep[0] ? " (live)" : "");
    ImGui::Text("EEPROM file: %s", eep_path);
    ImGui::Text("Pak file: %s", pak_path);
    ImGui::Text("Save states folder: %s", states_path);
    ImGui::TextColored(eep_exists ? ImVec4(0.50f, 0.92f, 0.55f, 1.0f)
                                   : ImVec4(0.85f, 0.78f, 0.45f, 1.0f),
                       "%s", eep_exists ? "Found on disk" : "Not present yet (will start blank)");
    ImGui::Spacing();
    if (ImGui::Button("Save")) {
        pc_config_t *mcfg = pc_config_mut();
        mcfg->saves_on = 1;
        mcfg->eeprom_path[0] = 0;
        snprintf(mcfg->eeprom_path, sizeof(mcfg->eeprom_path), "%s", eep_path);
        snprintf(mcfg->pak_path, sizeof(mcfg->pak_path), "%s", pak_path);
        pc_config_save();
        g_manual_state_loaded = false;
        snprintf(g_storage_status, sizeof(g_storage_status),
                 "Saved (paths apply next boot; EEPROM flushes live)");
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset Default")) {
        pc_config_mut()->eeprom_path[0] = '\0';
        pc_config_mut()->pak_path[0] = '\0';
        pc_config_save();
        g_manual_state_loaded = false;
        pc_persist_default_data_dir(g_storage_edit, sizeof(g_storage_edit));
        snprintf(g_storage_status, sizeof(g_storage_status), "Defaults restored + saved");
    }
    ImGui::SameLine();
    if (ImGui::Button("Save EEPROM Now")) {
        const int rc = pc_persist_flush_now();
        snprintf(g_storage_status, sizeof(g_storage_status), "%s",
                 rc == 0 ? "EEPROM+Pak flushed" : "Flush FAILED (check log)");
        pc_toast(g_storage_status, rc != 0);
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) {
        g_show_storage = false;
    }
    if (g_storage_status[0]) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.55f, 0.90f, 0.55f, 1.0f), "%s", g_storage_status);
    }
    ImGui::End();
}


void draw_states_window() {
    if (!g_show_states) {
        return;
    }
    char dir[512];
    pc_data_dir_resolved(dir, sizeof(dir));
    if (!g_manual_state_loaded) {
        pc_state_slot_path(dir, g_state_slot, g_manual_state_path, sizeof(g_manual_state_path));
        g_manual_state_loaded = true;
    }
    const float s = ui_s();
    ImGui::SetNextWindowSize(ImVec2(620.0f * s, 450.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Save States", &g_show_states, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::Text("States folder: %s/states", dir);
    ImGui::TextDisabled("World Snapshots work across builds & OSes. Hotkeys: F5 save, F7/F9 load, F6 cycle slot, Ctrl+0-9 select.");
    ImGui::Separator();
    if (ImGui::BeginTable("states_tbl", 4,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("Slot", ImGuiTableColumnFlags_WidthFixed, 80.0f * s);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Size", ImGuiTableColumnFlags_WidthFixed, 82.0f * s);
        ImGui::TableSetupColumn("Actions", ImGuiTableColumnFlags_WidthFixed, 190.0f * s);
        ImGui::TableHeadersRow();
        for (int s = 0; s < 10; s++) {
            char spath[640], when[64] = "";
            long long sz = 0;
            uint32_t svi = 0, sram = 0;
            pc_worldsnap_hdr_t whdr{};
            int skind = 0;
            const bool exists = slot_file_info(s, spath, sizeof(spath),
                                               when, sizeof(when), &sz, &svi, &sram,
                                               &whdr, &skind);
            ImGui::TableNextRow();
            ImGui::PushID(s);
            ImGui::TableSetColumnIndex(0);
            char slbl[24];
            snprintf(slbl, sizeof(slbl), "Slot %d", s);
            if (ImGui::RadioButton(slbl, g_state_slot == s))
                select_state_slot(s, false);
            ImGui::TableSetColumnIndex(1);
            if (exists && skind == 2) {
                uint32_t sec = whdr.game_time_ms / 1000u;
                ImGui::Text("%s  %s (%u:%02u, HP %u)",
                            when, whdr.level_name, sec / 60u, sec % 60u, whdr.player_hp);
            } else if (exists) {
                ImGui::Text("%s  (legacy VM f%u, %u MiB)", when, svi, sram >> 20);
            } else {
                ImGui::TextDisabled("(empty)");
            }
            ImGui::TableSetColumnIndex(2);
            if (exists) {
                if (sz >= 1024LL * 1024LL)
                    ImGui::Text("%.1f MiB", (double)sz / (1024.0 * 1024.0));
                else
                    ImGui::Text("%.1f KiB", (double)sz / 1024.0);
            }
            ImGui::TableSetColumnIndex(3);
            if (ImGui::Button("Save")) {
                select_state_slot(s, false);
                trigger_slot_save(s);
            }
            ImGui::SameLine();
            if (!exists) {
                ImGui::BeginDisabled();
            }
            if (ImGui::Button("Load")) {
                select_state_slot(s, false);
                trigger_slot_load(s);
            }
            ImGui::SameLine();
            if (ImGui::Button("Delete")) {
                if (exists) {
                    (void)SDL_RemovePath(spath);
                }
            }
            if (!exists) {
                ImGui::EndDisabled();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    ImGui::TextUnformatted("Manual file path:");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputText("##manual_path", g_manual_state_path, sizeof(g_manual_state_path));
    if (ImGui::Button("Save to Path")) {
        if (g_manual_state_path[0]) {
            char path[640];
            snprintf(path, sizeof(path), "%s", g_manual_state_path);
            append_ck_if_missing(path, sizeof(path));
            pc_state_request_save(path, -1);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Load from Path")) {
        if (g_manual_state_path[0])
            pc_state_request_load(g_manual_state_path, -1);
    }
    ImGui::SameLine();
    if (ImGui::Button("Browse Save...")) {
        open_states_dialog(true);
    }
    ImGui::SameLine();
    if (ImGui::Button("Browse Load...")) {
        open_states_dialog(false);
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) {
        g_show_states = false;
    }
    ImGui::End();
}

void draw_about_window() {
    if (!g_show_about) {
        return;
    }
    const float s = ui_s();
    ImGui::SetNextWindowSize(ImVec2(460.0f * s, 250.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("About", &g_show_about, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::TextUnformatted("Ziggurat64 — Native PC Port");
    ImGui::TextWrapped("Unofficial open-source native PC port with RT64 graphics, "
                       "60/120 FPS support, widescreen, live keyboard/gamepad input, "
                       "and cross-version save states. Bring your own compatible N64 ROM.");
    ImGui::TextDisabled("Not affiliated with or endorsed by Lucasfilm Ltd., Disney, Factor 5, or Nintendo.");
    ImGui::Separator();
    ImGui::TextWrapped("Hotkeys: F5 quick save, F7/F9 quick load, F6 cycle slot, "
                       "Ctrl+0-9 select slot, Ctrl+S/L state files, F8 fast-forward (2x), F11 fullscreen, P pause.");
    if (ImGui::Button("Close")) {
        g_show_about = false;
    }
    ImGui::End();
}

// [ws2Window] The chrome body. Runs ONLY inside RT64 Inspector::
// newFrame (state thread, inspectorMutex held, between ImGui::
// NewFrame() and endFrame()). Must never call NewFrame/Render or any
// SDL renderer present. Reads/writes only atomics across threads.
void draw_frame_overlay() {
    const float want_scale = g_ui_scale.load(std::memory_order_relaxed);
    if (std::fabs(want_scale - g_applied_ui_scale) > 0.01f) {
        g_applied_ui_scale = (want_scale >= 0.5f) ? want_scale : 1.0f;
        apply_clean_style(g_applied_ui_scale);
    }
    const float s = ui_s();
    ImGuiIO &io = ImGui::GetIO();
    // Popup state carried from last frame: ESC while a menu popup is
    // open closes the popup (ImGui's own handling) and must NOT quit
    // (menu-hold leg evidence: unconditional ESC->quit fired under an
    // open Settings popup).
    const bool popup_at_start = ImGui::IsPopupOpen(
        nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel);
    // Global keys through the backend-fed key state. F11 toggles
    // fullscreen (applied on the poll thread). ESC: close dialogs if
    // any, else quit only when no popup is open (shipped ESC law).
    if (ImGui::IsKeyPressed(ImGuiKey_F11, false))
        request_fullscreen(!g_fullscreen.load());
    /* [menuParity] hotkeys (mirror recomp play566 hotkey law; capture wins) */
    if (!io.WantTextInput) {
        const int cap_act = g_capture_act.load();
        if (cap_act < 0) {
            if (!io.KeyCtrl && !io.KeyAlt && ImGui::IsKeyPressed(ImGuiKey_P, false)) {
                const bool p = g_paused.load();
                g_paused.store(!p);
                std::fprintf(stderr, "[pc-interactive] pause %s (hotkey)\n", p ? "OFF" : "ON");
            }
            if (ImGui::IsKeyPressed(ImGuiKey_F8, false)) {
                const int cur = g_speed_mult.load();
                const int nxt = (cur == 2) ? 1 : 2;
                set_emulation_speed(nxt);
                std::fprintf(stderr, "[pc-interactive] fast-forward %s -> speed=%dx (F8)\n",
                             nxt == 2 ? "ON" : "OFF", nxt);
            }
            if (ImGui::IsKeyPressed(ImGuiKey_F5, false)) {
                trigger_slot_save(g_state_slot);
            }
            if (ImGui::IsKeyPressed(ImGuiKey_F7, false) ||
                ImGui::IsKeyPressed(ImGuiKey_F9, false)) {
                trigger_slot_load(g_state_slot);
            }
            if (ImGui::IsKeyPressed(ImGuiKey_F6, false)) {
                select_state_slot(io.KeyShift ? ((g_state_slot + 9) % 10)
                                              : ((g_state_slot + 1) % 10), true);
            }
            if (io.KeyCtrl && !io.KeyAlt) {
                if (ImGui::IsKeyPressed(ImGuiKey_S, false))
                    open_states_dialog(true);
                else if (ImGui::IsKeyPressed(ImGuiKey_L, false))
                    open_states_dialog(false);
                else {
                    for (int d = 0; d < 10; d++) {
                        if (ImGui::IsKeyPressed((ImGuiKey)(ImGuiKey_0 + d), false)) {
                            select_state_slot(d, true);
                            break;
                        }
                    }
                }
            }
        }
    }
    {   /* Drain completed save/load result toast + EEPROM save toast */
        char smsg[256];
        int serr = 0;
        if (pc_state_poll_result(smsg, sizeof(smsg), &serr))
            pc_toast(smsg, serr);
        uint64_t ew = pc_persist_eep_write_count();
        uint64_t now_ms = SDL_GetTicks();
        if (ew != g_eep_writes_seen) {
            g_eep_writes_seen = ew;
            g_eep_toast_arm_ms = now_ms + 400;
        } else if (g_eep_toast_arm_ms && now_ms >= g_eep_toast_arm_ms) {
            g_eep_toast_arm_ms = 0;
            pc_toast("EEPROM saved", 0);
        }
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
        if (g_capture_act.load() >= 0) {
            g_capture_act.store(-1);
            std::fprintf(stderr, "[pc-interactive] ESC cancelled key capture\n");
        } else if (g_show_controls || g_show_about || g_show_storage || g_show_states || g_show_rt64_editor) {
            g_show_controls = false;
            g_show_about = false;
            g_show_storage = false;
            g_show_states = false;
            g_show_rt64_editor = false;
            g_capture_act.store(-1);
            std::fprintf(stderr, "[pc-interactive] ESC closed dialog\n");
        } else if (popup_at_start) {
            std::fprintf(stderr, "[pc-interactive] ESC consumed by open popup (no quit)\n");
        } else {
            g_quit.store(true);
            std::fprintf(stderr, "[pc-interactive] ESC quit requested (overlay)\n");
        }
    }
    const bool is_fs = g_fullscreen.load();
    float menubar_h = 0.0f;
    float statusbar_h = 0.0f;
    if (!is_fs && ImGui::BeginMainMenuBar()) {
        menubar_h = ImGui::GetWindowHeight();
        /* [menuParity] Game menu mirrors recomp layout + pc_port extras */
        if (ImGui::BeginMenu("Game")) {
            if (ImGui::MenuItem("Controls / Gamepad...")) {
                g_show_controls = true;
                g_capture_act.store(-1);
            }
            if (ImGui::MenuItem("Storage...")) {
                g_show_storage = true;
                g_storage_edit_loaded = false;
                g_storage_status[0] = '\0';
            }
            if (ImGui::BeginMenu("Emulation Speed")) {
                const int cur = g_speed_mult.load();
                if (ImGui::MenuItem("1x (60 Hz)", nullptr, cur == 1)) {
                    set_emulation_speed(1);
                }
                if (ImGui::MenuItem("2x (120 Hz)", "F8", cur == 2)) {
                    set_emulation_speed(2);
                }
                if (ImGui::MenuItem("4x (240 Hz)", nullptr, cur == 4)) {
                    set_emulation_speed(4);
                }
                if (ImGui::MenuItem("Unlimited (Turbo)", nullptr, cur == 0)) {
                    set_emulation_speed(0);
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Frame Rate")) {
                const int phys = pc_physics_fps_mode();
                const int maxf = pc_max_fps_cap();
                const unsigned disp_hz = pc_gfx_display_refresh_hz();
                if (ImGui::MenuItem("Physics: 60 FPS (Smooth)", nullptr, phys >= 60)) {
                    pc_set_physics_fps_mode(60);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (ImGui::MenuItem("Physics: 30 FPS (Retail)", nullptr, phys <= 30)) {
                    pc_set_physics_fps_mode(30);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Max Render FPS: 120 (Variable)", nullptr, maxf == 120)) {
                    pc_set_max_fps_cap(120);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (ImGui::MenuItem("Max Render FPS: 90", nullptr, maxf == 90)) {
                    pc_set_max_fps_cap(90);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (ImGui::MenuItem("Max Render FPS: 60", nullptr, maxf == 60)) {
                    pc_set_max_fps_cap(60);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (ImGui::MenuItem("Max Render FPS: 30", nullptr, maxf == 30)) {
                    pc_set_max_fps_cap(30);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (disp_hz > 0) {
                    ImGui::Separator();
                    ImGui::BeginDisabled();
                    char dlbl[48];
                    snprintf(dlbl, sizeof(dlbl), "Display Refresh: %u Hz", disp_hz);
                    ImGui::MenuItem(dlbl);
                    ImGui::EndDisabled();
                }
                ImGui::EndMenu();
            }
            if (ImGui::MenuItem("Fullscreen", "F11", g_fullscreen.load()))
                request_fullscreen(!g_fullscreen.load());
            {
                const bool paused = g_paused.load();
                if (ImGui::MenuItem("Pause", "P", paused)) {
                    g_paused.store(!paused);
                    std::fprintf(stderr, "[pc-interactive] pause %s\n", paused ? "OFF" : "ON");
                }
            }
            ImGui::Separator();
            {
                int gain = g_gain_pct.load();
                ImGui::Text("Volume: %d%%", gain);
                ImGui::SetNextItemWidth(180.0f * s);
                if (ImGui::SliderInt("##vol", &gain, 0, 150, "%d%%")) {
                    g_gain_pct.store(gain);
                }
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    config_save_from_settings();
                }
                bool mute = g_mute.load();
                if (ImGui::Checkbox("Mute", &mute)) {
                    g_mute.store(mute);
                    config_save_from_settings();
                }
            }
            {   // [ws5Pack] persisted window/RAM prefs
                pc_config_t *cfg = pc_config_mut();
                if (ImGui::BeginMenu("Aspect Ratio")) {
                    const int wmode = cfg->widescreen;
                    if (ImGui::MenuItem("Original (4:3)", nullptr, wmode == 0)) {
                        cfg->widescreen = 0;
                        apply_widescreen_to_rt64(0, false);
                        pc_config_save();
                    }
                    if (ImGui::MenuItem("Widescreen (Expand)", nullptr, wmode == 1)) {
                        const int curW = g_res_w.load();
                        const int curH = g_res_h.load();
                        const bool narrow = (wmode == 0) && (curW > 0 && curH > 0) && (curW * 10 < curH * 15);
                        cfg->widescreen = 1;
                        apply_widescreen_to_rt64(1, narrow);
                        pc_config_save();
                    }
                    if (ImGui::MenuItem("Widescreen (16:9)", nullptr, wmode == 2)) {
                        const int curW = g_res_w.load();
                        const int curH = g_res_h.load();
                        const bool narrow = (wmode == 0) && (curW > 0 && curH > 0) && (curW * 10 < curH * 15);
                        cfg->widescreen = 2;
                        apply_widescreen_to_rt64(2, narrow);
                        pc_config_save();
                    }
                    ImGui::EndMenu();
                }
                bool ram8 = cfg->ram_mb == 8;
                if (ImGui::MenuItem("8 MiB RAM (next boot)", nullptr, ram8)) {
                    cfg->ram_mb = ram8 ? 4 : 8;
                    pc_config_save();
                }
                bool verb = cfg->verbose != 0;
                if (ImGui::MenuItem("Verbose Logging", nullptr, verb)) {
                    cfg->verbose = verb ? 0 : 1;
                    pc_config_set_verbose(cfg->verbose);
                    pc_config_save();
                }
                if (ImGui::MenuItem("Save Settings"))
                    config_save_from_settings();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Show Stats Bar", nullptr, &g_show_stats)) {
                pc_config_mut()->show_stats = g_show_stats ? 1 : 0;
                pc_config_save();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "ESC")) {
                g_quit.store(true);
                std::fprintf(stderr, "[pc-interactive] Game>Exit clicked (overlay)\n");
            }
            ImGui::EndMenu();
        }
        /* [menuParity] Top-level States menu (mirrors recomp States menu) */
        if (ImGui::BeginMenu("States")) {
            char lbl[64];
            snprintf(lbl, sizeof(lbl), "Quick Save (Slot %d)", g_state_slot);
            if (ImGui::MenuItem(lbl, "F5")) {
                trigger_slot_save(g_state_slot);
            }
            snprintf(lbl, sizeof(lbl), "Quick Load (Slot %d)", g_state_slot);
            if (ImGui::MenuItem(lbl, "F7")) {
                trigger_slot_load(g_state_slot);
            }
            if (ImGui::BeginMenu("Select Slot")) {
                for (int s = 0; s < 10; s++) {
                    char when[64] = "";
                    pc_worldsnap_hdr_t whdr{};
                    int skind = 0;
                    const bool have = slot_file_info(s, nullptr, 0,
                                                     when, sizeof(when), nullptr,
                                                     nullptr, nullptr, &whdr, &skind);
                    char item[128];
                    if (have && skind == 2) {
                        uint32_t sec = whdr.game_time_ms / 1000u;
                        snprintf(item, sizeof(item), "Slot %d  [%s %u:%02u]",
                                 s, whdr.level_name, sec / 60u, sec % 60u);
                    } else if (have) {
                        snprintf(item, sizeof(item), "Slot %d  [%s]", s, when);
                    } else {
                        snprintf(item, sizeof(item), "Slot %d  (empty)", s);
                    }
                    if (ImGui::MenuItem(item, nullptr, s == g_state_slot))
                        select_state_slot(s, true);
                }
                ImGui::EndMenu();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Save State to File...", "Ctrl+S"))
                open_states_dialog(true);
            if (ImGui::MenuItem("Load State from File...", "Ctrl+L"))
                open_states_dialog(false);
            if (ImGui::MenuItem("Manage Slots & Files..."))
                g_show_states = true;
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About...")) {
                g_show_about = true;
            }
            ImGui::Separator();
            ImGui::MenuItem("RT64 Game Editor", nullptr, &g_show_rt64_editor);
            ImGui::EndMenu();
        }
        {
            float right_off = 0.0f;
            const int spd = g_speed_mult.load();
            if (spd != 1) {
                const char *badge = (spd == 0) ? "[TURBO]" : (spd == 4) ? "[4x]" : "[2x]";
                float bw = ImGui::CalcTextSize(badge).x + 12.0f * s;
                right_off += bw;
                ImGui::SetCursorPosX(ImGui::GetWindowWidth() - right_off);
                ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.20f, 1.0f), "%s", badge);
            }
            if (g_paused.load()) {
                const char *badge = "[PAUSED]";
                float bw = ImGui::CalcTextSize(badge).x + 12.0f * s;
                ImGui::SetCursorPosX(ImGui::GetWindowWidth() - bw - right_off);
                ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.20f, 1.0f), "%s", badge);
            }
        }
        ImGui::EndMainMenuBar();
    }
    draw_controls_window();
    draw_storage_window();
    draw_states_window();
    draw_about_window();
    draw_toast(is_fs);
    if (g_show_stats && !is_fs) {
        float bar_h = ImGui::GetFrameHeight() + 4.0f * s;
        ImVec2 disp = io.DisplaySize;
        if (disp.x > 0 && disp.y > bar_h + 24.0f * s) {
            statusbar_h = bar_h;
            ImGui::SetNextWindowPos(ImVec2(0, disp.y - bar_h), ImGuiCond_Always);
            ImGui::SetNextWindowSize(ImVec2(disp.x, bar_h), ImGuiCond_Always);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f * s, 3.0f * s));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1, 1));
            const ImGuiWindowFlags sf = ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNav |
                ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoScrollWithMouse;
            if (ImGui::Begin("##pcinteractive_status", nullptr, sf)) {
                /* [menuParity] fixed columns mirroring recomp status bar */
                const int spd = g_speed_mult.load();
                const char *spdlabel = (spd == 0) ? "TURBO" : (spd == 2) ? "2x" : (spd == 4) ? "4x" : "1x";
                if (ImGui::BeginTable("##pc_status_cols", 9,
                                      ImGuiTableFlags_SizingFixedFit |
                                      ImGuiTableFlags_NoSavedSettings)) {
                    ImGui::TableSetupColumn("fps",   ImGuiTableColumnFlags_WidthFixed, 80.0f * s);
                    ImGui::TableSetupColumn("sim",   ImGuiTableColumnFlags_WidthFixed, 72.0f * s);
                    ImGui::TableSetupColumn("vi",    ImGuiTableColumnFlags_WidthFixed, 80.0f * s);
                    ImGui::TableSetupColumn("field", ImGuiTableColumnFlags_WidthFixed, 88.0f * s);
                    ImGui::TableSetupColumn("res",   ImGuiTableColumnFlags_WidthFixed, 90.0f * s);
                    ImGui::TableSetupColumn("speed", ImGuiTableColumnFlags_WidthFixed, 58.0f * s);
                    ImGui::TableSetupColumn("be",    ImGuiTableColumnFlags_WidthFixed, 66.0f * s);
                    ImGui::TableSetupColumn("inp",   ImGuiTableColumnFlags_WidthFixed, 50.0f * s);
                    ImGui::TableSetupColumn("aud",   ImGuiTableColumnFlags_WidthStretch);
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("FPS %5.1f", g_fps_x10.load() / 10.0);
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("SIM %4.1f", g_sim_fps_x10.load() / 10.0);
                    ImGui::TableSetColumnIndex(2);
                    ImGui::Text("VI/s %4.1f", g_virate_x10.load() / 10.0);
                    ImGui::TableSetColumnIndex(3);
                    ImGui::Text("f%llu", (unsigned long long)g_vi.load());
                    ImGui::TableSetColumnIndex(4);
                    ImGui::Text("%dx%d", g_res_w.load(), g_res_h.load());
                    ImGui::TableSetColumnIndex(5);
                    ImGui::TextUnformatted(spdlabel);
                    ImGui::TableSetColumnIndex(6);
                    ImGui::TextUnformatted("RT64");
                    ImGui::TableSetColumnIndex(7);
                    ImGui::TextUnformatted(g_pad ? "PAD" : "KBD");
                    ImGui::TableSetColumnIndex(8);
                    ImGui::TextUnformatted(g_audio_on.load() ? "AUDIO" : "no-audio");
                    ImGui::EndTable();
                }
            }
            ImGui::End();
            ImGui::PopStyleVar(3);
        }
    }
    const float fb_scale_y = (io.DisplayFramebufferScale.y > 0.0f) ? io.DisplayFramebufferScale.y : 1.0f;
    g_viewport_inset_top.store(menubar_h * fb_scale_y, std::memory_order_relaxed);
    g_viewport_inset_bottom.store(statusbar_h * fb_scale_y, std::memory_order_relaxed);
    // UI-capture verdict for the poll thread's pad freeze: any popup
    // (menu open incl. Settings) OR menu-bar hover OR dialog OR text
    // input / keyboard capture (slider focused etc.).
    const bool popup_open = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId |
                                                       ImGuiPopupFlags_AnyPopupLevel);
    const float mb_h = ImGui::GetFrameHeightWithSpacing();
    const bool hover_menubar = !is_fs &&
                               io.MousePos.x >= 0.0f &&
                               io.MousePos.x <= io.DisplaySize.x &&
                               io.MousePos.y >= 0.0f && io.MousePos.y < mb_h;
    const bool cap = popup_open || hover_menubar || g_show_controls ||
                     g_show_about || g_show_storage || g_show_states ||
                     io.WantTextInput || io.WantCaptureKeyboard;
    {
        static int last_cap = -1; // draw thread only
        const int ci = cap ? 1 : 0;
        if (ci != last_cap) {
            last_cap = ci;
            std::fprintf(stderr, "[pc-interactive] overlay capture=%d popup=%d hover_mb=%d "
                                 "dialogs=%d%d want_text=%d want_kbd=%d mouse=(%.0f,%.0f)\n",
                         ci, popup_open ? 1 : 0, hover_menubar ? 1 : 0,
                         g_show_controls ? 1 : 0, g_show_about ? 1 : 0,
                         io.WantTextInput ? 1 : 0, io.WantCaptureKeyboard ? 1 : 0,
                         io.MousePos.x, io.MousePos.y);
        }
    }
    g_ui_capture.store(cap);
    g_last_overlay_ns.store(SDL_GetTicksNS());
    const unsigned n = ++g_overlay_frames;
    if (n == 1 || (n % 1800u) == 0)
        std::fprintf(stderr, "[pc-interactive] overlay frame #%u vi=%llu submits=%u capture=%d\n",
                     n, (unsigned long long)g_vi.load(), g_submits.load(), cap ? 1 : 0);
}

} // namespace

extern "C" {

/* [ws2Window] RT64 Inspector::newFrame callback (rt64_ws2window.patch).
 * The ONLY entry point that touches ImGui widgets. Strong symbol;
 * non-interactive builds get the no-op stub in pc_gfx_rt64.cpp. */
void pc_interactive_draw_overlay(void) {
    if (!g_armed.load()) {
        return;
    }
    draw_frame_overlay();
}

int pc_interactive_show_rt64_editor(void) {
    return g_show_rt64_editor ? 1 : 0;
}

void pc_interactive_viewport_insets(float *top_px, float *bottom_px) {
    if (top_px) *top_px = g_viewport_inset_top.load(std::memory_order_relaxed);
    if (bottom_px) *bottom_px = g_viewport_inset_bottom.load(std::memory_order_relaxed);
}

int pc_interactive_armed(void) {
    return g_armed.load() ? 1 : 0;
}
int pc_interactive_paused(void) {
    return g_paused.load() ? 1 : 0;
}
int pc_interactive_fullscreen(void) {
    return g_fullscreen.load() ? 1 : 0;
}
int pc_interactive_ui_capture(void) {
    return g_ui_capture.load() ? 1 : 0;
}
unsigned pc_interactive_overlay_frames(void) {
    return g_overlay_frames.load();
}

int pc_interactive_speed(void) {
    return g_speed_mult.load();
}




int pc_interactive_init(void) {
    if (g_armed.load()) {
        return 1;
    }
    const char *off = std::getenv("IJIM_AUDIO");
    const bool audio_wanted = !(off && off[0] == '0');
    // Subsystems only: NO window, NO renderer, NO ImGui context.
    // RT64 creates the single game window + inspector context in
    // pc_gfx_init (called after us by boot_main). SDL_InitSubSystem
    // is refcounted; RT64's window init re-enters safely.
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD |
                           (audio_wanted ? SDL_INIT_AUDIO : 0))) {
        std::fprintf(stderr, "[pc-interactive] SDL_InitSubSystem REFUSED err=%s "
                             "(continuing headless)\n", SDL_GetError());
        return 0;
    }
#ifdef _WIN32
    {
        float ds = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
        if (ds >= 0.5f) {
            g_ui_scale.store(ds, std::memory_order_relaxed);
        }
    }
#endif
    open_first_gamepad();
    {   // [ws5Pack] env > config > default(100)
        const pc_config_t *cfg = pc_config_get();
        const char *g = std::getenv("IJIM_AUDIO_GAIN");
        int v = g ? std::atoi(g) : cfg->volume;
        g_gain_pct.store(v < 0 ? 0 : v > 150 ? 150 : v);
        const char *mu = std::getenv("IJIM_AUDIO_MUTE");
        if (mu ? (mu[0] == '1') : (cfg->mute != 0)) {
            g_mute.store(true);
        }
        /* [menuParity] persisted UI state */
        g_show_stats = cfg->show_stats != 0;
        g_device_mode.store(cfg->device_mode ? 1 : 0);
        g_state_slot = (cfg->state_slot < 0) ? 0 : (cfg->state_slot > 9) ? 9 : cfg->state_slot;
        const char *sp = std::getenv("IJIM_PCINTERACTIVE_SPEED");
        const char *tb = std::getenv("IJIM_PCINTERACTIVE_TURBO");
        int sm = sp ? std::atoi(sp) : 1;
        if (tb && tb[0] == '1') {
            sm = 0;
        }
        if (sm != 0 && sm != 2 && sm != 4) {
            sm = 1;
        }
        g_speed_mult.store(sm);
    }
    g_audio_on.store(audio_wanted);
    // Fullscreen persistence hook (WS5): initial intent from env,
    // applied on first poll once the RT64 window exists.
    const char *fs = std::getenv("IJIM_PC_FULLSCREEN");
    if (fs && fs[0] == '1') {
        g_fullscreen.store(true);
        g_fs_pending.store(1);
    }
    g_armed.store(true);
    // Present-gate evidence seam: RT64 presents (and the inspector
    // state thread frames our overlay only) when
    // IJIM_PCINTERACTIVE_PRESENT=1. Under the offscreen driver there
    // is no display surface; the headless Vulkan surface CAN frame
    // (forced-present precedent, 120-field rc0 leg), so suppression
    // is the default but loudly logged as overlay-starved.
    const char *force = std::getenv("IJIM_PCINTERACTIVE_PRESENT");
    const char *drv = SDL_GetCurrentVideoDriver();
    if (!force) {
        bool offscreen = drv && std::strcmp(drv, "offscreen") == 0;
        setenv("IJIM_PCINTERACTIVE_PRESENT", offscreen ? "0" : "1", 1);
        std::fprintf(stderr, "[pc-interactive] RT64 present %s (driver=%s)\n",
                     offscreen ? "SUPPRESSED (offscreen driver; overlay starved until IJIM_PCINTERACTIVE_PRESENT=1 forces)"
                               : "ENABLED (IJIM_RT64_PRESENT-class windowed present)",
                     drv ? drv : "?");
    }
    std::fprintf(stderr, "[pc-interactive] ARMED single-window mode "
                         "(window=RT64 game window, context=RT64 inspector, "
                         "chrome=overlay callback) driver=%s gamepad=%s "
                         "audio=%d gain=%d%% fullscreen_env=%d\n",
                 drv ? drv : "?",
                 g_pad ? g_pad_name : "(none)",
                 audio_wanted ? 1 : 0, g_gain_pct.load(),
                 g_fullscreen.load() ? 1 : 0);
    return 1;
}

int pc_interactive_poll(uint64_t vi_fields, uint32_t gfx_submits) {
    if (!g_armed.load()) {
        return 0;
    }
    g_vi.store(vi_fields);
    g_submits.store(gfx_submits);
    test_hooks(vi_fields);
    // Drain the SDL3 event queue on every poll.
    // RT64's ApplicationWindow::sdlEventFilter is installed via
    // SDL_SetEventFilter and runs synchronously INSIDE SDL_PumpEvents() /
    // SDL_PushEvent() BEFORE an event enters the queue. Draining the queue
    // afterwards never steals events from RT64's inspector, whereas leaving
    // events un-drained caused gamepad/mouse motion to fill SDL3's 65k queue
    // and made SDL_PeepEvents linearly scan 65k nodes on every poll (freezing
    // the game in-game when moving around).
    {
        SDL_Event ev{};
        uint32_t wid = pc_gfx_window_id();
        static uint32_t s_scale_wid = 0;
        if (wid && wid != s_scale_wid) {
            if (SDL_Window *w = SDL_GetWindowFromID(wid)) {
                g_ui_scale.store(compute_ui_scale_for_win(w), std::memory_order_relaxed);
                s_scale_wid = wid;
            }
        }
        bool q = false;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) {
                q = true;
            } else if (wid && ev.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
                       (uint32_t)ev.window.windowID == wid) {
                if (!g_fullscreen.load() && g_fs_pending.load() < 0) {
                    if (SDL_Window *w = SDL_GetWindowFromID(wid)) {
                        const SDL_WindowFlags wf = SDL_GetWindowFlags(w);
                        if ((wf & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MINIMIZED | SDL_WINDOW_MAXIMIZED)) == 0) {
                            int wx = 0, wy = 0;
                            if (SDL_GetWindowPosition(w, &wx, &wy) &&
                                wx > -16000 && wy > -16000 && wx < 32000 && wy < 32000) {
                                pc_config_t *mc = pc_config_mut();
                                if (mc->has_pos != 3 || mc->pos_x != wx || mc->pos_y != wy) {
                                    mc->pos_x = wx;
                                    mc->pos_y = wy;
                                    mc->has_pos = 3;
                                    g_win_size_dirty = true;
                                }
                            }
                        }
                    }
                }
                std::fprintf(stderr, "[pc-interactive] RT64 window close requested\n");
                q = true;
            } else if (wid && (ev.type == SDL_EVENT_WINDOW_RESIZED ||
                               ev.type == SDL_EVENT_WINDOW_MOVED) &&
                       (uint32_t)ev.window.windowID == wid) {
                if (!g_fullscreen.load() && g_fs_pending.load() < 0) {
                    if (SDL_Window *w = SDL_GetWindowFromID(wid)) {
                        const SDL_WindowFlags wf = SDL_GetWindowFlags(w);
                        if ((wf & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MINIMIZED | SDL_WINDOW_MAXIMIZED)) == 0) {
                            pc_config_t *mc = pc_config_mut();
                            bool changed = false;
                            if (ev.type == SDL_EVENT_WINDOW_RESIZED) {
                                int ww = 0, wh = 0;
                                SDL_GetWindowSize(w, &ww, &wh);
                                if (ww >= 320 && ww <= 7680 && wh >= 240 && wh <= 4320) {
                                    if (mc->width != ww || mc->height != wh) {
                                        mc->width = ww;
                                        mc->height = wh;
                                        changed = true;
                                    }
                                }
                            }
                            int wx = 0, wy = 0;
                            if (SDL_GetWindowPosition(w, &wx, &wy) &&
                                wx > -16000 && wy > -16000 && wx < 32000 && wy < 32000) {
                                if (mc->has_pos != 3 || mc->pos_x != wx || mc->pos_y != wy) {
                                    mc->pos_x = wx;
                                    mc->pos_y = wy;
                                    mc->has_pos = 3;
                                    changed = true;
                                }
                            }
                            if (changed) {
                                g_win_size_dirty = true;
                                g_win_size_dirty_ms = SDL_GetTicks();
                            }
                        }
                    }
                }
            } else if (wid && (ev.type == SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED ||
                               ev.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) &&
                       (uint32_t)ev.window.windowID == wid) {
                if (SDL_Window *w = SDL_GetWindowFromID(wid)) {
                    g_ui_scale.store(compute_ui_scale_for_win(w), std::memory_order_relaxed);
                }
            } else if (wid && ev.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN &&
                       (uint32_t)ev.window.windowID == wid && g_fs_pending.load() < 0) {
                g_fullscreen.store(true);
            } else if (wid && ev.type == SDL_EVENT_WINDOW_LEAVE_FULLSCREEN &&
                       (uint32_t)ev.window.windowID == wid && g_fs_pending.load() < 0) {
                g_fullscreen.store(false);
            }
        }
        if (q) {
            g_quit.store(true);
        }
        if (g_win_size_dirty && (SDL_GetTicks() - g_win_size_dirty_ms) >= 400u) {
            g_win_size_dirty = false;
            pc_config_save();
        }
    }
    // Verification hook (offscreen legs): quit after N virtual fields.
    if (const char *q = std::getenv("IJIM_PCINTERACTIVE_QUIT_AFTER_FIELDS")) {
        unsigned long long n = std::strtoull(q, nullptr, 10);
        if (n && vi_fields >= n) {
            static bool logged = false;
            if (!logged) {
                logged = true;
                std::fprintf(stderr, "[pc-interactive] QUIT_AFTER_FIELDS=%llu reached at vi=%llu\n",
                             n, (unsigned long long)vi_fields);
            }
            g_quit.store(true);
        }
    }
    reconcile_gamepad();
    // Fullscreen apply (poll thread only; pending survives until the
    // RT64 window exists — pc_gfx_init runs after our init but
    // before the first poll in boot_main order).
    {
        int pend = g_fs_pending.load();
        if (pend >= 0) {
            if (pc_gfx_window_id() == 0) {
                static bool logged_wait = false;
                if (!logged_wait) {
                    logged_wait = true;
                    std::fprintf(stderr, "[pc-interactive] fullscreen ON pending; waiting for RT64 window\n");
                }
            } else {
                g_fs_pending.store(-1);
                int rc = pc_gfx_set_fullscreen(pend);
                std::fprintf(stderr, "[pc-interactive] fullscreen apply on=%d rc=%d "
                                     "(IJIM_PC_FULLSCREEN=%d persisted for WS5)\n",
                             pend, rc, pend);
            }
        }
        if (g_fps_cfg_pending.exchange(false)) {
            const int phys = pc_physics_fps_mode();
            const int mult = g_speed_mult.load();
            const int maxf = (mult == 1) ? pc_max_fps_cap() : phys;
            pc_gfx_apply_fps_config(phys, maxf);
        }
        {
            const int wmode = g_wide_cfg_pending.exchange(-1);
            if (wmode >= 0) {
                if (g_wide_resize_pending.exchange(0) != 0 && !g_fullscreen.load()) {
                    pc_gfx_set_window_size(1280, 720);
                    pc_config_t *mc = pc_config_mut();
                    mc->width = 1280;
                    mc->height = 720;
                    g_win_size_dirty = false;
                    pc_config_save();
                }
                pc_gfx_apply_widescreen_config(wmode);
            }
        }
    }
    // Stale-overlay watchdog: if capture was frozen but the overlay
    // has not framed for >2 s (inspector toggled off with F1, or
    // present suppressed mid-run), thaw rather than wedge the pad.
    if (g_ui_capture.load()) {
        uint64_t last = g_last_overlay_ns.load();
        if (last && SDL_GetTicksNS() - last > 2000000000ull) {
            g_ui_capture.store(false);
            std::fprintf(stderr, "[pc-interactive] overlay stale >2s; thawing pad capture "
                                 "(inspector off or present suppressed?)\n");
        }
    }
    /* [menuParity] Controls capture scan (raw SDL state, edge-detected;
     * result handed to the draw thread via atomics, applied there). */
    {
        static bool s_prev_key[512] = {};
        static bool s_prev_padbtn[32] = {};
        static bool s_prev_vpad[6] = {};
        const int cap_act = g_capture_act.load();
        int nk = 0;
        const bool *kb = SDL_GetKeyboardState(&nk);
        int found_key = -1;
        if (kb && nk > 0) {
            const int lim = nk < 512 ? nk : 512;
            for (int sc = 0; sc < lim; sc++) {
                if (sc != SDL_SCANCODE_ESCAPE && kb[sc] && !s_prev_key[sc]) {
                    found_key = sc;
                    break;
                }
            }
            for (int sc = 0; sc < lim; sc++)
                s_prev_key[sc] = kb[sc];
        }
        int found_pad = -1;
        if (g_pad) {
            for (int b = 0; b < (int)SDL_GAMEPAD_BUTTON_COUNT && b < 32; b++) {
                const bool dn = SDL_GetGamepadButton(g_pad, (SDL_GamepadButton)b);
                if (dn && !s_prev_padbtn[b]) {
                    found_pad = b;
                    break;
                }
            }
            for (int b = 0; b < (int)SDL_GAMEPAD_BUTTON_COUNT && b < 32; b++)
                s_prev_padbtn[b] = SDL_GetGamepadButton(g_pad, (SDL_GamepadButton)b);

            const bool vnow[6] = {
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 18000,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 18000,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHTY) < -20000,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHTY) > 20000,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHTX) < -20000,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHTX) > 20000,
            };
            static const int vcodes[6] = {
                PC_PAD_LTRIGGER, PC_PAD_RTRIGGER,
                PC_PAD_RSTICK_U, PC_PAD_RSTICK_D,
                PC_PAD_RSTICK_L, PC_PAD_RSTICK_R,
            };
            if (found_pad < 0) {
                for (int v = 0; v < 6; v++) {
                    if (vnow[v] && !s_prev_vpad[v]) {
                        found_pad = vcodes[v];
                        break;
                    }
                }
            }
            for (int v = 0; v < 6; v++)
                s_prev_vpad[v] = vnow[v];
        }
        if (cap_act >= 0 && cap_act < PC_BIND_COUNT &&
            (found_key >= 0 || found_pad >= 0)) {
            /* record pending capture for the draw thread to apply */
            g_cap_pending_key.store(found_key);
            g_cap_pending_pad.store(found_pad);
            g_cap_pending_act.store(cap_act);
        }
        /* [menuParity] status rates + window size (poll-thread, ~2 Hz) */
        static uint64_t s_rate_ns = 0;
        static uint64_t s_rate_vi = 0, s_rate_sub = 0, s_rate_pres = 0;
        const uint64_t now_ns = SDL_GetTicksNS();
        const uint64_t pres_now = pc_gfx_presented_count();
        if (vi_fields < s_rate_vi || gfx_submits < s_rate_sub || pres_now < s_rate_pres) {
            /* save-state rewind: re-baseline without unsigned underflow */
            s_rate_ns = now_ns;
            s_rate_vi = vi_fields;
            s_rate_sub = gfx_submits;
            s_rate_pres = pres_now;
        } else if (s_rate_ns && now_ns - s_rate_ns >= 500000000ull) {
            const double dt = (double)(now_ns - s_rate_ns) / 1e9;
            if (dt > 0) {
                const int sim_x10 = (int)(10.0 * (double)(gfx_submits - s_rate_sub) / dt);
                const uint64_t dpres = pres_now - s_rate_pres;
                g_virate_x10.store((int)(10.0 * (double)(vi_fields - s_rate_vi) / dt));
                g_sim_fps_x10.store(sim_x10);
                g_fps_x10.store(dpres > 0 ? (int)(10.0 * (double)dpres / dt) : sim_x10);
            }
            s_rate_ns = now_ns;
            s_rate_vi = vi_fields;
            s_rate_sub = gfx_submits;
            s_rate_pres = pres_now;
        } else if (!s_rate_ns) {
            s_rate_ns = now_ns;
            s_rate_vi = vi_fields;
            s_rate_sub = gfx_submits;
            s_rate_pres = pres_now;
        }
        if (SDL_Window *win = pc_ui_window()) {
            int ww = 0, wh = 0;
            SDL_GetWindowSize(win, &ww, &wh);
            if (ww > 0 && wh > 0) {
                g_res_w.store(ww);
                g_res_h.store(wh);
            }
        }
    }
    latch_pad_state();
    if (const char *shot = std::getenv("IJIM_PCINTERACTIVE_TEST_SHOT")) {
        static bool shot_done = false;
        if (!shot_done && g_overlay_frames.load() >= 30) {
            shot_done = true;
            std::fprintf(stderr, "[pc-interactive-test] SHOT unavailable in merged mode "
                                 "(no SDL_Renderer surface; windowed RT64 readback is "
                                 "offline-mode only) -> %s (overlay_frames=%u)\n",
                         shot, g_overlay_frames.load());
        }
    }
    return g_quit.load() ? 1 : 0;
}

void pc_interactive_pad_state(uint16_t *btn, int8_t *sx, int8_t *sy, int *have) {
    std::lock_guard<std::mutex> lk(g_pad_mu);
    *btn = g_snap_btn;
    *sx = g_snap_sx;
    *sy = g_snap_sy;
    *have = g_snap_have;
}

void pc_interactive_audio_feed(uint32_t dram_phys, uint32_t len, uint32_t rate_hz) {
    if (!g_audio_on.load() || (dram_phys & PC_KSEG_PHYS_MASK) + len > PC_RDRAM_8MB_LIMIT) {
        if (g_audio_on.load()) {
            g_qdrop++;
        }
        return;
    }
    // Host-native word law (play566_audio.c correction): mirror cells
    // hold semantic AI words host-endian; emit L=(w>>16), R=(w&FFFF).
    const uint8_t *src = (const uint8_t *)pc_guest_ptr(PC_KSEG0_BASE_VA + (dram_phys & PC_KSEG_PHYS_MASK));
    unsigned nw = len / 4u;
    if (!nw) {
        return;
    }
    static thread_local int16_t stage[AUDIO_STAGE_MAX_BYTES / 4u * 2u];
    const int gain = g_mute.load() ? 0 : g_gain_pct.load();
    for (unsigned i = 0; i < nw; i++) {
        uint32_t w;
        std::memcpy(&w, src + 4u * i, 4u);
        long l = (long)(int16_t)(w >> 16) * gain / 100;
        long r = (long)(int16_t)(w & U16_LOW_MASK) * gain / 100;
        stage[2 * i] = (int16_t)(l > AUDIO_SAMPLE_CLAMP_MAX ? AUDIO_SAMPLE_CLAMP_MAX : l < AUDIO_SAMPLE_CLAMP_MIN ? AUDIO_SAMPLE_CLAMP_MIN : l);
        stage[2 * i + 1] = (int16_t)(r > AUDIO_SAMPLE_CLAMP_MAX ? AUDIO_SAMPLE_CLAMP_MAX : r < AUDIO_SAMPLE_CLAMP_MIN ? AUDIO_SAMPLE_CLAMP_MIN : r);
    }
    unsigned nb = nw * 4u;
    g_feeds++;
    g_bytes += nb;
    if (!g_stream && !g_dev_failed) {
        if (!audio_try_open(rate_hz)) {
            return;
        }
    } else if (g_stream && rate_hz && rate_hz != g_stream_rate) {
        SDL_AudioSpec ns{};
        ns.freq = (int)rate_hz;
        ns.format = SDL_AUDIO_S16;
        ns.channels = 2;
        if (SDL_SetAudioStreamFormat(g_stream, &ns, nullptr)) {
            if (g_feeds <= 64)
                std::fprintf(stderr, "[pc-interactive-audio] RATE %u->%u Hz (queue preserved)\n",
                             g_stream_rate, rate_hz);
            g_stream_rate = rate_hz;
        } else {
            SDL_DestroyAudioStream(g_stream);
            g_stream = nullptr;
            g_dev_failed = false;
            if (!audio_try_open(rate_hz)) {
                return;
            }
        }
    }
    if (!g_stream) {
        return;
    }
    if (g_audio_flush_req.exchange(false)) {
        SDL_PauseAudioStreamDevice(g_stream);
        SDL_ClearAudioStream(g_stream);
        g_stream_resumed = false;
        g_open_ns = SDL_GetTicksNS();
    }
    int queued = SDL_GetAudioStreamQueued(g_stream);
    const int spd = g_speed_mult.load();
    // During fast-forward (2x/4x/turbo), keep queued audio tightly capped (~120 ms)
    // so excess samples drop immediately instead of piling up a multi-second backlog.
    // At 1x normal speed, allow up to ~240 ms headroom above the 120 ms preroll,
    // and auto-resync if queued latency ever drifts past ~350 ms (e.g. OS stall).
    const uint32_t cap = (spd != 1)
        ? (g_stream_rate * 4u * 120u / 1000u)
        : (g_stream_rate * 4u * 240u / 1000u);
    const uint32_t resync_hi = g_stream_rate * 4u * 350u / 1000u;
    if (spd == 1 && queued > 0 && (uint32_t)queued > resync_hi) {
        SDL_PauseAudioStreamDevice(g_stream);
        SDL_ClearAudioStream(g_stream);
        g_stream_resumed = false;
        g_open_ns = SDL_GetTicksNS();
        queued = 0;
    }
    if ((uint64_t)(queued > 0 ? queued : 0) + nb > cap) {
        g_qdrop += nb;
        return;
    }
    if (!SDL_PutAudioStreamData(g_stream, stage, (int)nb)) {
        g_qdrop += nb;
        if (!g_dev_failed) {
            g_dev_failed = true;
            std::fprintf(stderr, "[pc-interactive-audio] QUEUE REFUSED err=%s\n", SDL_GetError());
        }
        return;
    }
    if (!g_stream_resumed) {
        int q = SDL_GetAudioStreamQueued(g_stream);
        uint32_t need = g_stream_rate * 4u * 120u / 1000u;
        uint64_t held_ms = (SDL_GetTicksNS() - g_open_ns) / 1000000ull;
        if ((q > 0 && (uint32_t)q >= need) || (held_ms >= 1000ull && q > 0)) {
            SDL_ResumeAudioStreamDevice(g_stream);
            g_stream_resumed = true;
            std::fprintf(stderr, "[pc-interactive-audio] PREROLL RESUME feeds=%llu queued=%dB held_ms=%llu\n",
                         g_feeds, q, (unsigned long long)held_ms);
        }
    }
    if (g_feeds <= 8ull || (g_feeds % 64ull) == 0)
        std::fprintf(stderr, "[pc-interactive-audio] FEED #%llu addr=0x%x len=%u rate=%u\n",
                     g_feeds, dram_phys, len, g_stream_rate);
}

void pc_interactive_audio_clear(void) {
    if (g_stream) {
        SDL_PauseAudioStreamDevice(g_stream);
        SDL_ClearAudioStream(g_stream);
        g_stream_resumed = false;
        g_open_ns = SDL_GetTicksNS();
    }
}

void pc_interactive_shutdown(void) {
    if (!g_armed.load()) {
        return;
    }
    if (g_win_size_dirty) {
        g_win_size_dirty = false;
        pc_config_save();
    }
    g_audio_on.store(false);
    if (g_stream) {
        SDL_DestroyAudioStream(g_stream);
        g_stream = nullptr;
    }
    std::fprintf(stderr, "[pc-interactive-audio] SUMMARY feeds=%llu bytes=%llu drop_bytes=%llu dev_failed=%d\n",
                 g_feeds, g_bytes, g_qdrop, g_dev_failed ? 1 : 0);
    // [ws2Window] No ImGui calls here: the inspector context is owned
    // and destroyed by RT64 in pc_gfx_shutdown(), which boot_main
    // calls BEFORE us. Touching ImGui after that was the old
    // teardown-crash species; by construction we cannot recur it.
    if (g_pad) {
        SDL_CloseGamepad(g_pad);
        g_pad = nullptr;
    }
    std::fprintf(stderr, "[pc-interactive] shutdown overlay_frames=%u latch_seq=%llu "
                         "fullscreen=%d ui_capture=%d\n",
                 g_overlay_frames.load(), g_snap_seq,
                 g_fullscreen.load() ? 1 : 0, g_ui_capture.load() ? 1 : 0);
    g_armed.store(false);
}

} // extern "C"
