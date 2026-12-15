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
#include "imgui.h"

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
    if (!name_ || !value_) return -1;
    if (!overwrite_ && std::getenv(name_)) return 0;
    size_t ln_ = std::strlen(name_), lv_ = std::strlen(value_);
    if (ln_ + lv_ + 2u > sizeof buf_) return -1;
    memcpy(buf_, name_, ln_);
    buf_[ln_] = '=';
    memcpy(buf_ + ln_ + 1u, value_, lv_ + 1u);
    return _putenv(buf_);
}
static inline int unsetenv(const char *name_) {
    char buf_[512];
    size_t ln_ = std::strlen(name_);
    if (!name_ || ln_ + 2u > sizeof buf_) return -1;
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
#include <cstring>
#include <mutex>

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


// [ws2Window] Cross-thread overlay state. Written ONLY by the overlay
// draw (RT64 state thread), read by poll (main thread), and vice
// versa for request flags. No locks on ImGui objects ever cross.
std::atomic<bool> g_ui_capture{false};       // pad frozen while true
std::atomic<bool> g_fullscreen{false};       // intent state (env-persisted)
std::atomic<int> g_fs_pending{-1};           // -1 none, 0 off, 1 on
std::atomic<uint64_t> g_last_overlay_ns{0};  // stale-overlay watchdog
std::atomic<unsigned> g_overlay_frames{0};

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

double dz_axis(double v, double dz) {
    double a = std::fabs(v);
    if (a <= dz) return 0.0;
    if (a > 1.0) a = 1.0;
    double r = (a - dz) / (1.0 - dz);
    return (v < 0.0) ? -r : r;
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
        X *= t; Y *= t;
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
uint32_t test_window_id() { return pc_gfx_window_id(); }
void push_key(SDL_Scancode sc, bool down) {
    if (sc == SDL_SCANCODE_SPACE) g_test_space_held = down;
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
    m.motion.x = x; m.motion.y = y;
    m.motion.windowID = wid;
    SDL_PushEvent(&m);
    SDL_Event e{};
    e.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
    e.button.button = SDL_BUTTON_LEFT;
    e.button.x = x; e.button.y = y; e.button.clicks = 1;
    e.button.windowID = wid;
    SDL_PushEvent(&e);
    std::fprintf(stderr, "[pc-interactive-test] pushed %s (%.0f,%.0f) +motion win=%u\n",
                 down ? "DOWN" : "UP", x, y, wid);
}
unsigned long long test_delay_ms() {
    const char *d = std::getenv("IJIM_PCINTERACTIVE_TEST_DELAY_MS");
    if (d && d[0]) return std::strtoull(d, nullptr, 10);
    return 150ull;
}
void test_hooks(uint64_t vi_fields) {
    if (!g_test_t0_ns) g_test_t0_ns = SDL_GetTicksNS();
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
        if (stage == 0 && ms >= D) { push_click(24, 10, true); stage = 1; }
        else if (stage == 1 && ms >= D + 170) { push_click(24, 10, false); stage = 2; }
        else if (stage == 2 && ms >= D + 550) { push_click(24, 38, true); stage = 3; }
        else if (stage == 3 && ms >= D + 750) { push_click(24, 38, false); stage = 4; unsetenv("IJIM_PCINTERACTIVE_TEST_MENU_QUIT"); }
    }
    if (std::getenv("IJIM_PCINTERACTIVE_TEST_SETTINGS_FS")) {
        static int stage = 0;
        if (stage == 0 && ms >= D) { push_click(83, 10, true); stage = 1; }
        else if (stage == 1 && ms >= D + 500) { push_click(83, 10, false); stage = 2; }
        else if (stage == 2 && ms >= D + 1200) { push_click(110, 162, true); stage = 3; }
        else if (stage == 3 && ms >= D + 1400) { push_click(110, 162, false); stage = 4; }
        else if (stage == 4 && ms >= D + 2200) { push_key(SDL_SCANCODE_F11, true); stage = 5; }
        else if (stage == 5 && ms >= D + 2400) {
            push_key(SDL_SCANCODE_F11, false); stage = 6;
            unsetenv("IJIM_PCINTERACTIVE_TEST_SETTINGS_FS");
        }
    }
    if (std::getenv("IJIM_PCINTERACTIVE_TEST_MENU_HOLD")) {
        static int stage = 0;
        if (stage == 0 && ms >= D) {
            g_test_space_held = true; stage = 1;
            std::fprintf(stderr, "[pc-interactive-test] MENU_HOLD latch SPACE held (expect FREEZE once Settings opens)\n");
        }
        else if (stage == 1 && ms >= D + 800) { push_click(83, 10, true); stage = 2; }
        else if (stage == 2 && ms >= D + 1000) { push_click(83, 10, false); stage = 3; }
        else if (stage == 3 && ms >= D + 4000) { push_key(SDL_SCANCODE_ESCAPE, true); stage = 4; }
        else if (stage == 4 && ms >= D + 4200) { push_key(SDL_SCANCODE_ESCAPE, false); stage = 5; }
        else if (stage == 5 && ms >= D + 4600) {
            // Move synthetic mouse off the menu bar, then click in
            // the game area: ImGui menus close on click-outside
            // (ESC alone does not close them in this version; leg
            // evidence menuhold4). Thaw must follow within a frame.
            SDL_Event m{};
            m.type = SDL_EVENT_MOUSE_MOTION;
            m.motion.x = 400; m.motion.y = 300;
            m.motion.windowID = test_window_id();
            SDL_PushEvent(&m);
            std::fprintf(stderr, "[pc-interactive-test] MENU_HOLD motion away to (400,300)\n");
            stage = 6;
        }
        else if (stage == 6 && ms >= D + 4800) { push_click(400, 300, true); stage = 7; }
        else if (stage == 7 && ms >= D + 5000) { push_click(400, 300, false); stage = 8; }
        else if (stage == 8 && ms >= D + 5800) {
            g_test_space_held = false; stage = 9;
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
void latch_pad_state() {
    uint16_t btn = 0;
    int8_t ksx = 0, ksy = 0;
    {
        int nk = 0;
        const bool *kb = SDL_GetKeyboardState(&nk);
        if (kb) {
            // Actions: ijim_bindings_default SDL slots, remappable via
            // config key_<button> scancodes ([ws5Pack]; alt aliases
            // J / LCTRL / LSHIFT preserved from the shipped defaults).
            const pc_config_t *cfg = pc_config_get();
            auto kd = [&](int sc) {
                return sc >= 0 && sc < nk && kb[sc];
            };
            if (kd(cfg->bind[PC_BIND_A]) || key_down(kb, nk, SDL_SCANCODE_J)) btn |= BIT_A;
            if (kd(cfg->bind[PC_BIND_B]) || key_down(kb, nk, SDL_SCANCODE_LCTRL)) btn |= BIT_B;
            if (kd(cfg->bind[PC_BIND_Z]) || key_down(kb, nk, SDL_SCANCODE_LSHIFT)) btn |= BIT_Z;
            if (kd(cfg->bind[PC_BIND_START])) btn |= BIT_START;
            if (kd(cfg->bind[PC_BIND_L])) btn |= BIT_L;
            if (kd(cfg->bind[PC_BIND_R])) btn |= BIT_R;
            // Arrows = D-pad (never stick).
            if (key_down(kb, nk, SDL_SCANCODE_UP)) btn |= BIT_DUP;
            if (key_down(kb, nk, SDL_SCANCODE_DOWN)) btn |= BIT_DDOWN;
            if (key_down(kb, nk, SDL_SCANCODE_LEFT)) btn |= BIT_DLEFT;
            if (key_down(kb, nk, SDL_SCANCODE_RIGHT)) btn |= BIT_DRIGHT;
            // C-buttons: ; , . / defaults (scancode law,
            // play566_interact.c), remappable via config key_c*.
            if (kd(cfg->bind[PC_BIND_CU])) btn |= BIT_CU;
            if (kd(cfg->bind[PC_BIND_CL])) btn |= BIT_CL;
            if (kd(cfg->bind[PC_BIND_CD])) btn |= BIT_CD;
            if (kd(cfg->bind[PC_BIND_CR])) btn |= BIT_CR;
            // Configured stick keys + numpad = stick only (never
            // D-pad bits), mag 85.
            int sx = 0, sy = 0;
            if (kd(cfg->bind[PC_BIND_STICK_RIGHT]) || key_down(kb, nk, SDL_SCANCODE_KP_6)) sx += KBD_MAG;
            if (kd(cfg->bind[PC_BIND_STICK_LEFT]) || key_down(kb, nk, SDL_SCANCODE_KP_4)) sx -= KBD_MAG;
            if (kd(cfg->bind[PC_BIND_STICK_UP]) || key_down(kb, nk, SDL_SCANCODE_KP_8)) sy += KBD_MAG;
            if (kd(cfg->bind[PC_BIND_STICK_DOWN]) || key_down(kb, nk, SDL_SCANCODE_KP_2)) sy -= KBD_MAG;
            ksx = (int8_t)sx; ksy = (int8_t)sy;
            if (g_test_space_held) btn |= BIT_A; // test-hook injection (see above)
        }
    }
    uint16_t pbtn = 0;
    double phx = 0.0, phy = 0.0;
    const bool have_pad = g_pad != nullptr;
    if (have_pad) {
        // ijim_bindings_default pad slots (SDL3 standard mapping).
        auto pb = [&](SDL_GamepadButton b) { return SDL_GetGamepadButton(g_pad, b); };
        const pc_config_t *cfg = pc_config_get();
        auto pbc = [&](int idx) {
            return pb((SDL_GamepadButton)cfg->pad_bind[idx]);
        };
        if (pbc(PC_BIND_A)) pbtn |= BIT_A;
        if (pbc(PC_BIND_B) || pb(SDL_GAMEPAD_BUTTON_WEST)) pbtn |= BIT_B; // +WEST alias law
        if (pbc(PC_BIND_Z)) pbtn |= BIT_Z;
        if (pbc(PC_BIND_START)) pbtn |= BIT_START;
        if (pbc(PC_BIND_L)) pbtn |= BIT_L;
        if (pbc(PC_BIND_R)) pbtn |= BIT_R;
        if (pbc(PC_BIND_CU)) pbtn |= BIT_DUP;
        if (pbc(PC_BIND_CD)) pbtn |= BIT_DDOWN;
        if (pbc(PC_BIND_CL)) pbtn |= BIT_DLEFT;
        if (pbc(PC_BIND_CR)) pbtn |= BIT_DRIGHT;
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
        if (psx != 0 || psy != 0) { sx = psx; sy = psy; }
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
    if (capture) { nb2 = 0; sx = 0; sy = 0; }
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
    g_snap_sx = sx; g_snap_sy = sy; g_snap_have = 1;
    g_snap_seq++;
}

void open_first_gamepad() {
    if (g_pad) return;
    int n = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    for (int i = 0; ids && i < n; i++) {
        g_pad = SDL_OpenGamepad(ids[i]);
        if (g_pad) {
            snprintf(g_pad_name, sizeof g_pad_name, "%s",
                     SDL_GetGamepadStringForType(SDL_GetGamepadType(g_pad))
                         ? SDL_GetGamepadStringForType(SDL_GetGamepadType(g_pad)) : "(gamepad)");
            const char *nm = SDL_GetGamepadName(g_pad);
            if (nm && nm[0]) snprintf(g_pad_name, sizeof g_pad_name, "%s", nm);
            std::fprintf(stderr, "[pc-interactive] gamepad opened: %s (id=%u)\n",
                         g_pad_name, (unsigned)ids[i]);
            break;
        }
    }
    if (ids) SDL_free(ids);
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
    if (last_ns && now - last_ns < 250000000ull) return;
    last_ns = now;
    if (g_pad) {
        SDL_JoystickID my = SDL_GetGamepadID(g_pad); // instance ID (SDL3)
        int n = 0;
        SDL_JoystickID *ids = SDL_GetGamepads(&n);
        bool present = false;
        for (int i = 0; ids && i < n; i++)
            if (ids[i] == my) { present = true; break; }
        if (ids) SDL_free(ids);
        if (!present) {
            std::fprintf(stderr, "[pc-interactive] gamepad removed (id=%u); closing\n",
                         (unsigned)my);
            SDL_CloseGamepad(g_pad);
            g_pad = nullptr;
            g_pad_name[0] = 0;
        }
    }
    if (!g_pad) open_first_gamepad();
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
    if (!rate_hz) rate_hz = 32006;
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

void apply_clean_style() {
    ImGui::StyleColorsDark();
    ImGuiStyle &st = ImGui::GetStyle();
    st.WindowRounding = 4.0f; st.FrameRounding = 3.0f; st.PopupRounding = 4.0f;
    st.ScrollbarRounding = 4.0f; st.WindowBorderSize = 1.0f;
    st.FramePadding = ImVec2(6, 3); st.ItemSpacing = ImVec2(8, 4);
    st.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.11f, 0.12f, 0.15f, 0.98f);
    st.Colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.10f, 0.13f, 0.96f);
}

void draw_controls_window() {
    if (!g_show_controls) return;
    ImGui::SetNextWindowSize(ImVec2(460, 300), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Controls", &g_show_controls, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End(); return;
    }
    ImGui::Text("Gamepad: %s", g_pad ? g_pad_name : "None (plug in anytime)");
    ImGui::Separator();
    ImGui::TextUnformatted("Keyboard (SDL scancodes, layout-independent):");
    ImGui::TextDisabled("Arrows        D-Pad");
    ImGui::TextDisabled("WASD / Numpad Left stick (magnitude 85)");
    ImGui::TextDisabled("Space/J       A        K/LCtrl   B");
    ImGui::TextDisabled("Shift/Z       Z        Return    Start");
    ImGui::TextDisabled("Q / E         L / R");
    ImGui::TextDisabled("; , . /       C-Up/Left/Down/Right");
    ImGui::Separator();
    ImGui::TextUnformatted("Gamepad (standard mapping):");
    ImGui::TextDisabled("South/East+West/North/Start  A/B/Z/Start");
    ImGui::TextDisabled("Shoulders L/R, D-Pad, Left stick");
    ImGui::Separator();
    ImGui::TextDisabled("Precedence: IJIM_PAD_SCRIPT > gamepad > keyboard stick; buttons OR.");
    ImGui::TextDisabled("While any menu is open or hovered, pad input is frozen (UI capture).");
    if (ImGui::Button("Close")) g_show_controls = false;
    ImGui::End();
}

void draw_about_window() {
    if (!g_show_about) return;
    ImGui::SetNextWindowSize(ImVec2(420, 210), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("About", &g_show_about, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End(); return;
    }
    ImGui::TextUnformatted("pc_port interactive mode (pcInteractive + ws2Window)");
    ImGui::TextWrapped("Native matched-source build with SDL3/ImGui host chrome "
                       "as a single-window overlay on RT64's game window, live "
                       "keyboard/gamepad input and AI audio sink. Virtual time "
                       "is guest-integral; wall clock only paces presentation.");
    ImGui::TextDisabled("Menus mirror the shipped recomp app (File/Settings/Help).");
    if (ImGui::Button("Close")) g_show_about = false;
    ImGui::End();
}

// [ws2Window] The chrome body. Runs ONLY inside RT64 Inspector::
// newFrame (state thread, inspectorMutex held, between ImGui::
// NewFrame() and endFrame()). Must never call NewFrame/Render or any
// SDL renderer present. Reads/writes only atomics across threads.
void draw_frame_overlay() {
    static bool styled = false; // draw thread only
    if (!styled) { styled = true; apply_clean_style(); }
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
    if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
        if (g_show_controls || g_show_about) {
            g_show_controls = false; g_show_about = false;
            std::fprintf(stderr, "[pc-interactive] ESC closed dialog\n");
        } else if (popup_at_start) {
            std::fprintf(stderr, "[pc-interactive] ESC consumed by open popup (no quit)\n");
        } else {
            g_quit.store(true);
            std::fprintf(stderr, "[pc-interactive] ESC quit requested (overlay)\n");
        }
    }
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Quit", "Esc")) {
                g_quit.store(true);
                std::fprintf(stderr, "[pc-interactive] File>Quit clicked (overlay)\n");
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Settings")) {
            bool paused = g_paused.load();
            if (ImGui::MenuItem("Pause", nullptr, paused)) {
                g_paused.store(!paused);
                std::fprintf(stderr, "[pc-interactive] pause %s\n", paused ? "OFF" : "ON");
            }
            ImGui::Separator();
            int gain = g_gain_pct.load();
            ImGui::Text("Volume: %d%%", gain);
            if (ImGui::SliderInt("##vol", &gain, 0, 150, "%d%%")) g_gain_pct.store(gain);
            if (ImGui::IsItemDeactivatedAfterEdit()) config_save_from_settings();
            bool mute = g_mute.load();
            if (ImGui::MenuItem("Mute", nullptr, mute)) {
                g_mute.store(!mute);
                config_save_from_settings();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Fullscreen", "F11", g_fullscreen.load()))
                request_fullscreen(!g_fullscreen.load());
            {   // [ws5Pack] persisted window/RAM prefs
                pc_config_t *cfg = pc_config_mut();
                bool wide = cfg->widescreen != 0;
                if (ImGui::MenuItem("Widescreen Window (16:9)", nullptr, wide)) {
                    cfg->widescreen = wide ? 0 : 1;
                    if (cfg->widescreen)
                        pc_gfx_set_window_size(1280, 720);
                    pc_config_save();
                }
                bool ram8 = cfg->ram_mb == 8;
                if (ImGui::MenuItem("8 MiB RAM (next boot)", nullptr, ram8)) {
                    cfg->ram_mb = ram8 ? 4 : 8;
                    pc_config_save();
                }
                ImGui::Separator();
                // Minimal binding editors: SDL3 scancode ints for the
                // two most-remapped actions; full table lives in the
                // config file (key_<button> / pad_<button>).
                int bind_a = cfg->bind[PC_BIND_A];
                ImGui::InputInt("Key A scancode", &bind_a);
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    cfg->bind[PC_BIND_A] = bind_a;
                    pc_config_save();
                }
                int bind_b = cfg->bind[PC_BIND_B];
                ImGui::InputInt("Key B scancode", &bind_b);
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    cfg->bind[PC_BIND_B] = bind_b;
                    pc_config_save();
                }
                if (ImGui::MenuItem("Save Settings"))
                    config_save_from_settings();
            }
            ImGui::Separator();
            ImGui::MenuItem("Show Status Bar", nullptr, &g_show_stats);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("Controls...")) g_show_controls = true;
            if (ImGui::MenuItem("About...")) g_show_about = true;
            ImGui::EndMenu();
        }
        if (g_paused.load()) {
            const char *badge = "[PAUSED]";
            float bw = ImGui::CalcTextSize(badge).x + 12.0f;
            ImGui::SetCursorPosX(ImGui::GetWindowWidth() - bw);
            ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.20f, 1.0f), "%s", badge);
        }
        ImGui::EndMainMenuBar();
    }
    draw_controls_window();
    draw_about_window();
    if (g_show_stats) {
        float bar_h = ImGui::GetFrameHeight() + 4.0f;
        ImVec2 disp = io.DisplaySize;
        if (disp.x > 0 && disp.y > bar_h + 24.0f) {
            ImGui::SetNextWindowPos(ImVec2(0, disp.y - bar_h), ImGuiCond_Always);
            ImGui::SetNextWindowSize(ImVec2(disp.x, bar_h), ImGuiCond_Always);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8, 3));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1, 1));
            const ImGuiWindowFlags sf = ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNav |
                ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoScrollWithMouse;
            if (ImGui::Begin("##pcinteractive_status", nullptr, sf)) {
                ImGui::Text("VI f%llu  gfx_submits=%u  %s  %s  %s",
                            (unsigned long long)g_vi.load(), g_submits.load(),
                            g_paused.load() ? "PAUSED" : "RUNNING",
                            g_pad ? "PAD" : "KBD",
                            g_audio_on.load() ? "AUDIO" : "no-audio");
            }
            ImGui::End();
            ImGui::PopStyleVar(3);
        }
    }
    // UI-capture verdict for the poll thread's pad freeze: any popup
    // (menu open incl. Settings) OR menu-bar hover OR dialog OR text
    // input / keyboard capture (slider focused etc.).
    const bool popup_open = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId |
                                                       ImGuiPopupFlags_AnyPopupLevel);
    const float mb_h = ImGui::GetFrameHeightWithSpacing();
    const bool hover_menubar = io.MousePos.x >= 0.0f &&
                               io.MousePos.x <= io.DisplaySize.x &&
                               io.MousePos.y >= 0.0f && io.MousePos.y < mb_h;
    const bool cap = popup_open || hover_menubar || g_show_controls ||
                     g_show_about || io.WantTextInput || io.WantCaptureKeyboard;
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
    if (!g_armed.load()) return;
    draw_frame_overlay();
}

int pc_interactive_armed(void) { return g_armed.load() ? 1 : 0; }
int pc_interactive_paused(void) { return g_paused.load() ? 1 : 0; }
int pc_interactive_fullscreen(void) { return g_fullscreen.load() ? 1 : 0; }
int pc_interactive_ui_capture(void) { return g_ui_capture.load() ? 1 : 0; }
unsigned pc_interactive_overlay_frames(void) { return g_overlay_frames.load(); }

int pc_interactive_init(void) {
    if (g_armed.load()) return 1;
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
    open_first_gamepad();
    {   // [ws5Pack] env > config > default(100)
        const pc_config_t *cfg = pc_config_get();
        const char *g = std::getenv("IJIM_AUDIO_GAIN");
        int v = g ? std::atoi(g) : cfg->volume;
        g_gain_pct.store(v < 0 ? 0 : v > 150 ? 150 : v);
        const char *mu = std::getenv("IJIM_AUDIO_MUTE");
        if (mu ? (mu[0] == '1') : (cfg->mute != 0)) g_mute.store(true);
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
    if (!g_armed.load()) return 0;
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
        bool q = false;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) {
                q = true;
            } else if (wid && ev.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
                       (uint32_t)ev.window.windowID == wid) {
                std::fprintf(stderr, "[pc-interactive] RT64 window close requested\n");
                q = true;
            }
        }
        if (q) g_quit.store(true);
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
    *btn = g_snap_btn; *sx = g_snap_sx; *sy = g_snap_sy; *have = g_snap_have;
}

void pc_interactive_audio_feed(uint32_t dram_phys, uint32_t len, uint32_t rate_hz) {
    if (!g_audio_on.load() || (dram_phys & 0x1FFFFFFFu) + len > 0x800000u) {
        if (g_audio_on.load()) g_qdrop++;
        return;
    }
    // Host-native word law (play566_audio.c correction): mirror cells
    // hold semantic AI words host-endian; emit L=(w>>16), R=(w&FFFF).
    const uint8_t *src = (const uint8_t *)pc_guest_ptr(0x80000000u + (dram_phys & 0x1FFFFFFFu));
    unsigned nw = len / 4u;
    if (!nw) return;
    static thread_local int16_t stage[0x40000 / 4 * 2];
    const int gain = g_mute.load() ? 0 : g_gain_pct.load();
    for (unsigned i = 0; i < nw; i++) {
        uint32_t w; std::memcpy(&w, src + 4u * i, 4u);
        long l = (long)(int16_t)(w >> 16) * gain / 100;
        long r = (long)(int16_t)(w & 0xFFFFu) * gain / 100;
        stage[2 * i] = (int16_t)(l > 32767 ? 32767 : l < -32768 ? -32768 : l);
        stage[2 * i + 1] = (int16_t)(r > 32767 ? 32767 : r < -32768 ? -32768 : r);
    }
    unsigned nb = nw * 4u;
    g_feeds++; g_bytes += nb;
    if (!g_stream && !g_dev_failed) {
        if (!audio_try_open(rate_hz)) return;
    } else if (g_stream && rate_hz && rate_hz != g_stream_rate) {
        SDL_AudioSpec ns{};
        ns.freq = (int)rate_hz; ns.format = SDL_AUDIO_S16; ns.channels = 2;
        if (SDL_SetAudioStreamFormat(g_stream, &ns, nullptr)) {
            if (g_feeds <= 64)
                std::fprintf(stderr, "[pc-interactive-audio] RATE %u->%u Hz (queue preserved)\n",
                             g_stream_rate, rate_hz);
            g_stream_rate = rate_hz;
        } else {
            SDL_DestroyAudioStream(g_stream); g_stream = nullptr; g_dev_failed = false;
            if (!audio_try_open(rate_hz)) return;
        }
    }
    if (!g_stream) return;
    int queued = SDL_GetAudioStreamQueued(g_stream);
    uint32_t cap = g_stream_rate * 4u * 2u; // 2s backlog cap, drop-new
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

void pc_interactive_shutdown(void) {
    if (!g_armed.load()) return;
    g_audio_on.store(false);
    if (g_stream) { SDL_DestroyAudioStream(g_stream); g_stream = nullptr; }
    std::fprintf(stderr, "[pc-interactive-audio] SUMMARY feeds=%llu bytes=%llu drop_bytes=%llu dev_failed=%d\n",
                 g_feeds, g_bytes, g_qdrop, g_dev_failed ? 1 : 0);
    // [ws2Window] No ImGui calls here: the inspector context is owned
    // and destroyed by RT64 in pc_gfx_shutdown(), which boot_main
    // calls BEFORE us. Touching ImGui after that was the old
    // teardown-crash species; by construction we cannot recur it.
    if (g_pad) { SDL_CloseGamepad(g_pad); g_pad = nullptr; }
    std::fprintf(stderr, "[pc-interactive] shutdown overlay_frames=%u latch_seq=%llu "
                         "fullscreen=%d ui_capture=%d\n",
                 g_overlay_frames.load(), g_snap_seq,
                 g_fullscreen.load() ? 1 : 0, g_ui_capture.load() ? 1 : 0);
    g_armed.store(false);
}

} // extern "C"
