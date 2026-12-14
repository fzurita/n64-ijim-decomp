/* ijim_v2 — L2 RDP backend — REAL paraLLEl-RDP adapter contract (lane rdpLinkS21).
 *
 * This header is the C-facing seam between the substrate (rdp_intf staging ring,
 * dev_window DPC window, VI latch model, mem accessors) and the REAL renderer:
 *   parallel-rdp @1cecd04 CommandProcessor (parallel-rdp/rdp_device.hpp),
 *   driven over Granite/Vulkan. [cs37][R3] BACKEND TRUTH ON THIS BOX: unless
 *   the caller pinned VK_DRIVER_FILES itself, arm_common() pins the sanctioned
 *   lavapipe SOFTWARE ICD (/usr/share/vulkan/icd.d/lvp_icd.json) when readable
 *   -- i.e. default = lavapipe, NOT "the GPU". The RTX 5090 path DOES work via
 *   Microsoft Direct3D12/dozen, but only under an explicit caller pin of BOTH
 *   DRIRC_CONFIGDIR=$HOME/.config/gc25-drirc AND VK_DRIVER_FILES=<dzn icd>
 *   (lane legs measured ARM rc=0, device 'Microsoft Direct3D12 (NVIDIA GeForce
 *   RTX 5090)'). Without that overlay dozen emits its own verbatim refusal:
 *   "[ERROR]: 8-bit storage for SSBOs is not supported! ...". See
 *   third_party/prdp_patches/README.md for provenance + pinning law.
 *
 * ARMING LAW: every entry point here refuses with IJIM_RDP_BE_E_DISARMED unless
 * ijim_rdp_be_arm_*() was called by an EXPLICIT opt-in argv flag in app/main.c.
 * Default boots never call this module at all (byte-identical stdout law);
 * test_task_intf's scanout_ready()==0 semantics are untouched.
 *
 * GUEST-PERTURBATION LAW: the renderer's RDRAM view is a SEPARATE scratch
 * ijim_mem_t instance owned by the caller (smoke path) or, later, the real
 * guest store once organic DPC plumbing lands. Nothing in the unarmed default
 * path may touch g_mem through this seam.
 */
#ifndef IJIM_V2_RDP_BE_H
#define IJIM_V2_RDP_BE_H

#include <stdint.h>
#include "l2_substrate/mem.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Named refusal codes (stable; printed verbatim by [rl21] witness lines). */
#define IJIM_RDP_BE_OK            0
#define IJIM_RDP_BE_E_DISARMED  (-1)  /* arm never called / build-time stub    */
#define IJIM_RDP_BE_E_DEVICE    (-2)  /* Vulkan device/instance failure        */
#define IJIM_RDP_BE_E_UNSUPPORTED (-3)/* device_is_supported()==false          */
#define IJIM_RDP_BE_E_ARGS      (-4)
#define IJIM_RDP_BE_E_RANGE     (-5)  /* DPC range unreadable / unaligned      */
#define IJIM_RDP_BE_E_SINK      (-6)  /* PNG write / WSI surface failure       */
#define IJIM_RDP_BE_E_INTERNAL  (-7)
/* [cs37] One or more scanout-relevant VI words carry NO witness (neither the
 * caller attested guest authorship nor the substrate witness log corroborates
 * it): the adapter refuses to invent NTSC geometry and declines the frame.
 * ijim_rdp_be_last_note() names every missing word; last_reg_manifest() gives
 * the full per-register decision table. */
#define IJIM_RDP_BE_E_UNPROVEN_GEOMETRY (-8)

/* [cs37] VI MMIO word-index identity (zero invention): the indices below are
 * simultaneously (a) ares n64/vi/io.cpp readWord/writeWord `address ==` blocks
 * (0 CONTROL, 1 DRAM_ADDRESS/ORIGIN, 2 H_WIDTH, 4 V_CURRENT_LINE[DEVICE-
 * GENERATED read-synthesis bit(0)=io.field bit(1,9)=io.vcounter io.cpp:33-38 —
 * see the struct-tail note for who supplies it to us], 6 V_SYNC
 * halfLinesPerField,
 * 9 H_VIDEO packed h_start/h_end, 10 V_VIDEO packed v_start/v_end,
 * 12 X_SCALE xscale/xsubpixel, 13 Y_SCALE yscale/ysubpixel),
 * (b) parallel-rdp@1cecd04 rdp_common.hpp enum class VIRegister ordering, and
 * (c) l2_substrate/vi.h prog[]/prog_seen shadow map (contUnmappedS17).
 * Scanout-geometry roles cited from pinned video_interface.cpp: ORIGIN ->
 * vi_offset (:383 blank gate), WIDTH -> fb pitch, HSTART+XSCALE -> x window /
 * h_res (:249-336), VSTART(+VCurrentLine) -> y window / v_res (:186-221),
 * VSYNC -> NTSC/PAL timing branch ONLY (:195-197), CONTROL -> colorDepth +
 * filter mode. Register installation is WITNESS-GATED (Mission A law):
 * witnessed => installed VERBATIM including legitimate zero values;
 * unwitnessed => named refusal, never a silent upstream default.
 * ZERO-INIT LAW: callers must memset/{init} this struct; absent have_* bits
 * mean "no attestation", never "false-but-authored". */
typedef struct {                    /* one latched VI frame, truthfully sourced */
    uint32_t control;               /* latched VI_CONTROL word                  */
    uint32_t origin_bytes;          /* latched VI_ORIGIN (physical byte addr)   */
    uint32_t width_px;              /* latched VI_WIDTH (framebuffer stride px) */
    uint32_t v_sync;                /* latched VI_V_SYNC word                   */
    int      have_h_start;          /* remaining fields valid iff have_* != 0   */
    uint32_t h_start_reg;           /* raw guest-authored VI_H_VIDEO/H_START    */
    int      have_v_start;
    uint32_t v_start_reg;           /* raw guest-authored VI_V_VIDEO/V_START    */
    int      have_x_scale;
    uint32_t x_scale_reg;           /* raw guest-authored VI_X_SCALE            */
    int      have_y_scale;
    uint32_t y_scale_reg;           /* raw guest-authored VI_Y_SCALE            */
    /* [cs37] caller attestations for the four words legacy callers could not
     * express. 0 = caller asserts nothing (production corroboration via the
     * LIVE dev_window VI-write access witness may still prove the word);
     * nonzero = composition root personally witnessed the guest write.
     * Production installs attestation OR live-witness corroboration;
     * ijim_rdp_be_scanout_selftest runs where no MMIO traffic exists at all. */
    int      have_control;
    int      have_origin;
    int      have_width;
    int      have_v_sync;
    /* [viFieldParityFeedVIF612] VI MMIO word 4 V_CURRENT_LINE: DEVICE-GENERATED
     * vertical state (ares n64/vi/io.cpp readWord idx4 synthesizes bit(0)=io.field,
     * bit(1,9)=io.vcounter at :33-38; nothing guest-authored exists to install).
     * Upstream folds regs.v_current_line&1 into serrate_select every interlaced
     * scanout (parallel-rdp@1cecd04 video_interface.cpp:184,:857-858 + shaders/
     * vi_scale.frag:98-100), so while this pair went uninstalled upstream pinned
     * select=int(0==0)=1 and one fixed raster parity was DISCARDED pre-blend on
     * every SERRATE frame — the combed-capture root cause (docs/
     * combParityAutopsyCPA610_impl_2026-11-30.md). Composition roots now attest
     * the LIVE output of the substrate's own simulated scanline machine
     * (src/dev_window/ijim_devwin.h :: ijim_devwin_vi_vcurrent_line_peek, whose
     * g_vi_ctr_field toggle law transcribes ares n64/vi/vi.cpp:81-91); have_=1 is
     * caller attestation OF THAT MODELED WORD, never a claim about guest writes.
     * Unattested => same named refusal as geometry words; no silent default in
     * production. */
    uint32_t v_current_line_reg;
    int      have_v_current_line;
} ijim_rdp_be_vi_t;

/* [viFieldParityFeedVIF612] Feature marker: defined iff THIS header carries the
 * word-4 members above. Out-of-fence feed points (app/main.c seams, dev_window/
 * ijim_fieldcap.c) gate their fills on it so they compile inert against any
 * pre-feed header revision instead of breaking the tree mid-fence; once this
 * header lands, every consumer lights up together. */
#define IJIM_RDP_BE_VI_WORD4_FEED 1

/* --- arming (exactly one sink; mutually exclusive) ------------------------- */
/* Headless offscreen: scanout images written as PNG under frames_dir. */
int ijim_rdp_be_arm_png(const char *frames_dir);
/* Real WSI window (Xlib on Linux, Win32 on Windows): zero-readback GPU swapchain present. */
int ijim_rdp_be_arm_wsi(void);
/* Poll live keyboard->N64 pad state from the active WSI window (buttons + stick). */
void ijim_rdp_be_wsi_poll_pad(uint16_t *buttons_out, int8_t *sx_out, int8_t *sy_out);

/* Live host-presentation stats snapshot for external UI (Dear ImGui status bar).
 * Pure observation-only read of the existing sbp806 / wdi791 / thk789 atomics;
 * zero guest-visible state touched. */
typedef struct {
    double   host_fps;
    double   vi_rate;
    unsigned field;
    int      deint_kind;     /* 0=PROG 1=WEAVE 2=BOB 3=RAW */
    uint64_t weave_presents;
    uint64_t bob_presents;
    uint64_t raw_presents;
    int      turbo_on;
    int      speed_mult;     /* enum ijim_speed */
} ijim_rdp_be_stats_t;
void ijim_rdp_be_get_stats(ijim_rdp_be_stats_t *out);

/* External SDL3 + Dear ImGui Vulkan WSI callbacks (keeps ijim_rdp_backend 100%
 * free of SDL3 and ImGui dependencies while allowing zero-readback Direct-VK
 * presentation with native Dear ImGui menu bar + stats bar). */
typedef struct {
    void     *vk_instance;      /* VkInstance       */
    void     *vk_phys_dev;      /* VkPhysicalDevice */
    void     *vk_device;        /* VkDevice         */
    void     *vk_queue;         /* VkQueue          */
    uint32_t  queue_family;
    uint32_t  swapchain_vk_format; /* VkFormat of swapchain color attachment */
    void     *vk_cmd;           /* VkCommandBuffer (set in render_ui_vk) */
    uint32_t  min_image_count;
    uint32_t  image_count;
    unsigned  fb_w, fb_h;
} ijim_rdp_be_ext_vk_t;

typedef struct {
    void *user;
    unsigned (*get_instance_extensions)(void *user, const char **out_exts, unsigned cap);
    uint64_t (*create_surface)(void *user, void *vk_instance, void *vk_phys_dev);
    void     (*get_size)(void *user, unsigned *w_out, unsigned *h_out);
    void     (*set_window_title)(void *user, const char *title);
    void     (*set_fullscreen)(void *user, int on);
    void     (*get_ui_insets)(void *user, unsigned *top_px, unsigned *bottom_px);
    int      (*ui_needs_present)(void *user);
    void     (*pre_render_ui_vk)(void *user, const ijim_rdp_be_ext_vk_t *vk);
    void     (*render_ui_vk)(void *user, const ijim_rdp_be_ext_vk_t *vk);
    void     (*shutdown_ui_vk)(void *user);
} ijim_rdp_be_ext_wsi_t;

/* Arm Direct-VK WSI backed by an externally owned window (SDL3+ImGui). */
int  ijim_rdp_be_arm_wsi_ext(const ijim_rdp_be_ext_wsi_t *ext);
/* Notify Granite WSI of an external window resize. */
void ijim_rdp_be_wsi_notify_resize(unsigned w, unsigned h);
/* Direct speed setter for external ImGui menu (syncs turbo when UNLIMITED). */
void ijim_rdp_be_menu_set_speed(int mult);

/* ==== [turboHotkeyTHK789] RUNTIME TURBO (owner "hotkey to enable those flags
 * real time", 2026-12-03): one shared flag makes the IJIM_PLAY566_NOPACE /
 * IJIM_PLAY570_NOVSYNC equivalents true at runtime, no relaunch. Canonical
 * state lives HERE (REAL adapter; stub mirrors it so SDL-only links keep the
 * feature); consumers OR it into their env snapshots: effective = env_initial ||
 * turbo. Flip sites are window-input pumps ONLY (Xlib F8 press-edge, Win32 F8,
 * SDL KEYDOWN F8) — headless legs have neither keymap nor event queue, so they
 * are unreachable by construction and stay deterministic. Initial state is 0:
 * env vars remain authoritative AT START (Zero-Knob law); the hotkey only ever
 * ADDS a bypass on top. Exactly one stderr witness line per flip:
 *   "[thk789] turbo OFF->ON (nopace now=<0|1>)" (owner ticker format literal).
 * [turboToggleOffStallTTO794] flip records intent ONLY; the Direct-VK present
 * mode is reconciled by the WSI-owner render thread at its own frame boundary
 * (post-wsl3dUltra begin/end_frame ownership), never cross-thread mid-present. */
int  ijim_rdp_be_turbo_active(void);       /* 0/1 canonical runtime turbo      */
void ijim_rdp_be_turbo_flip(void);         /* toggle + witness (+deferred vsync)*/
void ijim_rdp_be_turbo_set(int on);        /* [oum829] absolute set (menu)     */

/* ==== [ownerMenuUiOUM829] OWNER GAME-MENU HOST STATE ======================
 * The in-canvas Game menu's shared host state (UI model + bindings + storage
 * + speed + fullscreen) lives in the RDP backend TU (it draws the overlay in
 * the WSI present path and owns the Xlib window). The front-end reaches it
 * through these C accessors; the pure law lives in
 * front_end/ijim_menu_ui_law.h + front_end/ijim_gamedata_law.h.
 * All accessors are safe in EVERY posture: stub/headless builds and non-WSI
 * sinks answer with honest defaults and never crash. Host-only: no guest cell
 * observes any of this; pinned legs never arm the interactive surface that
 * drives these. */
struct ijim_menu_ui;
struct ijim_bindings;
struct ijim_storage;

/* The live UI model singleton (never NULL; static storage). */
struct ijim_menu_ui *ijim_rdp_be_menu_ui(void);
/* Current speed selection (enum ijim_speed). */
int ijim_rdp_be_menu_speed(void);
/* The live bindings table (never NULL). */
struct ijim_bindings *ijim_rdp_be_menu_bindings(void);
/* The live storage config (never NULL). */
struct ijim_storage *ijim_rdp_be_menu_storage(void);
/* Effective EEPROM image path (storage law; never NULL, static buffer). */
const char *ijim_rdp_be_menu_eep_path(void);
/* [saveEepromAndStatesUi + saveLoadCorruptFix] Live-load mirror invalidation:
 * the ckpt restore memcpy bypasses the mem-write choke point, so no store
 * observer fired for the restored 8 MiB. This bumps the PERF570 store epoch
 * (forces a full mirror resync on next submit), marks EVERY DR572 granule
 * dirty + forces the next entry through the legacy full copy, re-anchors
 * any guardbind/ablate shadow wholesale from live phys, bumps the load
 * generation (render worker drops its weave holds), and resets the wdi791
 * interlace weave record so a state loaded from another scene can never
 * weave one old-scene field with one new-scene field. Waits for the render
 * worker to go idle first. Call from the main/between-bodies thread only
 * (the same thread that owns g_wdi_prev); no-op in the stub build. Call
 * AFTER ijim_rdp_be_prepare_live_load() + the restore. */
void ijim_rdp_be_invalidate_rdram_mirror(void);
/* [saveLoadCorruptFix] Pre-live-load drain: flushes the host-side pending
 * DPC batch into the processor on the PRE-load timeline, drains the prdp
 * command ring (timeline signal+wait), and parks the render worker idle,
 * so no pre-load executor races or survives the 8 MiB restore memcpy.
 * Call from the main/between-bodies thread BEFORE the ckpt restore;
 * no-op in the stub build. */
void ijim_rdp_be_prepare_live_load(void);
/* 1 => ESC must NOT quit right now (menu open / capture armed / waiting for
 * the ESC release edge after a menu-close). */
int ijim_rdp_be_menu_esc_suppressed(void);
/* Apply a menu action code (enum ijim_menu_act). Shared by the Xlib pump and
 * the SDL pump. Performs state transitions + persistence + platform side
 * effects that the backend owns (Xlib fullscreen property, turbo sync, quit
 * latch). Caller handles its own platform extras (SDL fullscreen call,
 * g_quit). */
void ijim_rdp_be_menu_apply(int act);
/* Feed a captured gamecontroller button (SDL controller index) while a
 * binding capture is armed. 1 = consumed, 0 = nothing armed. */
int ijim_rdp_be_menu_pad_capture(int pad_btn);
/* 1 => a binding capture is armed (returns action index) else -1. */
int ijim_rdp_be_menu_capture_active(void);
/* 1 => currently fullscreen (shared fs state machine). */
int ijim_rdp_be_menu_fullscreen(void);
/* Compose the menu overlay raster (bar + open panel) for a given window size
 * into rgba (w*h*4 bytes, RGBA8, row0=top). No-op when the menu surface is
 * inactive. Used by the SDL readback path for CPU compositing. */
void ijim_rdp_be_menu_compose(uint8_t *rgba, unsigned w, unsigned h);
/* 1 => the menu surface is active this session (interactive ship posture,
 * capture posture NOT armed — same gate family as the SBP806 strip). */
int ijim_rdp_be_menu_active(void);

/* ==== [ownerUiRegressionFixOUR832] WINDOW CHROME LAW (host-only) ==========
 * The owner-facing window is THREE DISJOINT VERTICAL REGIONS, each owning its
 * own pixels: [menu bar][game viewport][stats band] (+ a dropdown band while
 * the menu is open, which INSETS the game viewport instead of covering it —
 * the OUM829 opaque-dropdown overlay is retired). These accessors let the SDL
 * readback front-end provision its window and route pointer events through
 * the SAME gate truth + hit law the WSI path uses. All safe in every posture
 * (stub/headless answer honest defaults; capture legs keep everything inert).
 *
 * ijim_rdp_be_chrome_decide_once: decides the menu+strip gates ONCE from the
 * interactive/capture posture (idempotent — the arm_wsi decide sites and this
 * accessor share the frozen verdict; first caller wins, later calls only
 * report). The SDL front-end calls it BEFORE SDL_CreateWindow so the window
 * height provisions the bar band exactly when the menu is active. Returns the
 * bar band height (0 => menu inactive).
 * ijim_rdp_be_window_chrome: reports the active band heights (*bar_h,
 * *strip_h; 0 => band absent).
 * ijim_rdp_be_menu_drop_h: current dropdown band height (0 closed; the panel
 * law's height for the open screen) under the menu lock.
 * ijim_rdp_be_menu_pointer_sdl: SDL-path pointer event routed through the
 * layout law: (win_w, win_h) = the SDL window's client extent, (x, y) =
 * window-space coordinates, press=1 => ButtonPress hit-test + apply,
 * press=0 => hover update. Mouse stays host-only (never reaches guest pad). */
unsigned ijim_rdp_be_chrome_decide_once(void);
void ijim_rdp_be_window_chrome(unsigned *bar_h, unsigned *strip_h);
unsigned ijim_rdp_be_menu_drop_h(void);
void ijim_rdp_be_menu_pointer_sdl(int win_w, int win_h, int x, int y,
                                  int press);

/* [nativeX11MenusHalogenNXM836] Did THIS process build a REAL X11 chrome
 * window tree, and is it still alive? Returns 1 = tree live, 0 = never built /
 * inert, -1 = BUILT AND DESTROYED (the NXM834 failure signature: the WSI arm
 * refused after open(), the platform destructor tore the tree down, and the
 * front-end fell back to SDL2 — so the owner sees in-swapchain bands while
 * the log still shows a [nxm836-win] line). The SDL fallback site reads this
 * and says so OUT LOUD instead of letting the two logs contradict each other.
 * A log line the X server contradicts is worse than no log. */
int ijim_rdp_be_chrome_native_state(void);

int ijim_rdp_be_armed(void);        /* 0 = fully inert                          */
const char *ijim_rdp_be_sink_name(void);   /* "png" | "wsi" | ""                */

/* Bind the memory instance whose accessors source ALL guest bytes seen by the
 * renderer (DPC command span reads + framebuffer base pointer). The backend
 * takes m->phys as its RDRAM view (m->size bytes). Caller keeps ownership. */
void ijim_rdp_be_set_rdram_source(ijim_mem_t *m);

/* ==== [frameGateFG553 FG3] PRE-ENCODE PIXEL-WRITE GATE ===================
 * Owner-directed cost fix 2026-11-28: tonight's camera deep legs wrote ~4.4k
 * PNG fields each and a post-boot png_to_rgb24.py pass converted them ALL,
 * while JV classified nearly all of them BLACK-FLOOR-NON-DISCRIMINATING
 * (docs/titleArtLiftTL549_impl_2026-11-28.md SS7: global max channel == 1
 * across ALL 4,589 frames of TL_deep_ladder_b4). This seam lets the capture
 * consumer (the ONLY one today: the captureHarnessAI228 fieldcap seam, which
 * owns the per-field black/change census) decide per frame WHETHER the PNG is
 * encoded at all, from the RAW post-scanout RGBA buffer — i.e. the gate sees
 * the exact bytes the encoder would have written, before the ~tens-of-ms
 * encode, not after.
 *
 * LAW:
 *  - The hook is consulted ONLY on the PNG-sink scanout path, ONLY when a
 *    gate was explicitly registered here, and ONLY after the VideoInterface
 *    stage produced a non-empty image (the existing empty-image named
 *    refusal is UNCHANGED and never reaches a gate call).
 *  - img->rgba points at the live colors buffer (row stride w*4 bytes, RGBA8,
 *    the identical buffer handed to stbi_write_png on the save path). Valid
 *    for the duration of the callback ONLY; the gate must copy anything it
 *    keeps. The gate MUST NOT write the buffer or the guest store.
 *  - Return 1 => proceed exactly as today (encode + write + FILENAME-
 *    PROVENANCE line). Return 0 => skip encode/write; the scanout still
 *    succeeds (rc stays IJIM_RDP_BE_OK, dims echo unchanged) and echoes an
 *    EMPTY png_path, so the [fieldcap] FIELD witness prints out='' for a
 *    gated frame — the census file the gate itself owns is the surviving
 *    evidence for that field. A [fg553] GATE-SKIP stderr line rides every
 *    skip (never a silent no-file).
 *  - Registration is process-lifetime (set once at capture-arm time); NULL
 *    installs the legacy unconditional writer (the two rdp_be self-test
 *    binaries and every other arm_png consumer never register one, so their
 *    behavior is byte-identical to pre-FG553).
 *  - Decision math (thresholds, change metric, mask, continuity K) is NOT
 *    the backend's business: it lives with the census owner in
 *    src/dev_window/ijim_fieldcap.c [frameGateFG553]. */
typedef struct {
    uint32_t       frame_index;   /* scanout frame/field index (same as path) */
    uint32_t       w, h;          /* image dims in px                         */
    const uint8_t *rgba;          /* row-major RGBA8, w*4 bytes per row       */
} ijim_rdp_be_gate_img_t;

typedef int (*ijim_rdp_be_write_gate_fn)(const ijim_rdp_be_gate_img_t *img,
                                         void *user);
void ijim_rdp_be_set_write_gate(ijim_rdp_be_write_gate_fn fn, void *user);

/* [perfRealtime] Interactive fast-presentation mode: skips per-field diagnostic
 * RDRAM histograms and multi-line stderr witness spam, and reuses a persistent
 * VIScanoutBuffer via scanout_async_buffer. Default OFF (0) for all headless,
 * camera, pin, and selftest runs so their stderr/artifact contracts stay
 * byte-identical. */
void ijim_rdp_be_set_fast_interactive(int on);

/* [playPerfPERF570-P0] Print the backend-side stage-attribution ladder to
 * stderr when the IJIM_PLAY570_STAGE sentinel was active at arm time; strict
 * no-op otherwise. Observation-only diagnostic (_DBG class). */
void ijim_rdp_be_perf570_dump(void);

/* [dirtyRegionDR572] Precise dirty-region import receipts: prints ONE
 * "[dr572] SUMMARY" line (plus SURVEY histograms when IJIM_DR572_SURVEY was
 * active at arm time) to stderr at backend shutdown / process exit. Emission-
 * guarded: silent unless the REAL backend armed with its observer installed.
 * STUB build mirror is an honest empty body (no renderer, nothing to report).
 * Observation-only diagnostic (_DBG class). */
void ijim_rdp_be_dr572_dump(void);

/* [dirtyRegionDR572] Pure policy math shared VERBATIM between the REAL impl
 * and its ctest leaf (config-symmetric: header-inline, zero linkage surface).
 * The impl's granule marking, device-writer op table, and env-sentinel
 * polarity are EXACTLY these functions; the leaf asserts their contract. */
#define IJIM_RDP_BE_DR572_GRAN_SHIFT 6u   /* 64 words = 256 B import granule   */
static inline uint32_t ijim_rdp_be_dr572_granule_of_word(uint32_t word_idx)
{
    return word_idx >> IJIM_RDP_BE_DR572_GRAN_SHIFT;
}
/* Conservative device-FB-writer class over the pinned Op dispatch space
 * (funcs[64], parallel-rdp rdp_device.cpp enqueue_command_direct): triangles
 * 0x08-0x0f, TextureRectangle/_Flip 0x24/0x25, FillRectangle 0x36 WRITE FB;
 * SyncLoad/SyncPipe/SyncTile/SyncFull 0x26..0x29 may flush_and_signal a
 * queued batch mid-walk (op_sync_full precedent). Everything else — Nops,
 * setters, image-pointer registers, TLUT/tile loaders (targets are hidden
 * RDRAM / TMEM buffers, never the imported view) — is NOT a writer. */
static inline int ijim_rdp_be_dr572_op_may_write_fb(unsigned op6)
{
    return (op6 >= 0x08u && op6 <= 0x0Fu) || op6 == 0x24u || op6 == 0x25u
        || op6 == 0x26u || op6 == 0x27u || op6 == 0x28u || op6 == 0x29u
        || op6 == 0x36u;
}
/* Env sentinel polarity, verbatim perf570 convention: unset/empty or leading
 * '0' means OFF; anything else ON. */
static inline int ijim_rdp_be_dr572_sentinel_on(const char *v)
{
    return v != NULL && v[0] != '\0' && v[0] != '0';
}

/* Feed one DPC_START..DPC_END guest range given EXPLICIT command framing:
 * records[i] = u32 word-count of the i-th command, packed back-to-back from
 * start_vaddr. [cs37][R7 CITATION FIX] Earlier prose here cited a nonexistent
 * parallel_imp.cpp:175/184 and claimed paraLLEl-RDP uses "its own" Op encoding
 * needing STEP-1 translation - FALSE against the pinned tree: rdp_common.hpp
 * (@1cecd04, enum class Op, ~lines 37-81, verified in-tree) uses the HARDWARE
 * display-list opcode values directly (Nop=0x00, FillTriangle=0x08, ...,
 * SetColorImage=0x3F), so builder-framed streams AND organic guest DLIST words
 * share ONE encoding and no translation seam is required. What explicit
 * framing DOES provide is per-command boundaries: enqueue_command() takes
 * per-command arrays of u32 words, not raw display-list blobs, so callers must
 * supply the lengths (ours come from upstream CommandBuilder framing or, later,
 * from an observed organic stream). ALL bytes are still read through
 * ijim_mem_read32() (mem-chokepoint law) and forwarded verbatim to
 * CommandProcessor::enqueue_command(); DPC_CURRENT advances by each record
 * length. Returns commands enqueued or named refusal. */
long ijim_rdp_be_dpc_records(uint32_t start_vaddr, uint32_t end_vaddr,
                             const uint32_t *records, unsigned num_records,
                             uint32_t *out_current);

/* [bfc742 BEGIN] FETCH-IMMEDIACY SPAN OVERLAY. A caller that latched a
 * bracket's operand bytes at the instant its DPC_END write closed them (the
 * law of the cited reference: ~/git_repos/ares/ares/n64/rdp/io.cpp:85
 * flushCommands->render runs INLINE in the END write; its GPU-accel bridge
 * fetches exactly [current,end) whole pairs there, n64/vulkan/vulkan.cpp:
 * 94-109) can hand those verbatim bytes to the walker as a read-only overlay.
 * While an overlay covers an address, the walker frames THAT word instead of
 * re-reading guest memory at WALK time (which in our batched-field posture
 * can be a later heap generation than the modelled DP would have DMA'd).
 * words==NULL or nwords==0 => plain walk-time reads (identical behavior to
 * today). base_vaddr uses the same alias form the caller passes as
 * start_vaddr. NOTHING else changes: framing table, halt classes, sticky-
 * tail resume, enqueue order, return contract all stay byte-identical. */
typedef struct ijim_rdp_be_span_overlay_s {
    const uint32_t *words;      /* captured operands, BE-guest values         */
    uint32_t        base_vaddr; /* VA of words[0] (same alias family as range)*/
    unsigned        nwords;     /* covered dwords (0 => no overlay effect)    */
} ijim_rdp_be_span_overlay_t;

/* Same function, same law, with the optional producer-captured bytes. The
 * legacy two-word entry below is UNCHANGED and forwards with ov=NULL. */
long ijim_rdp_be_dpc_range_ex(uint32_t start_vaddr, uint32_t end_vaddr,
                              uint32_t *out_current,
                              const ijim_rdp_be_span_overlay_t *ov);

/* Walker (legacy HW-DLIST length-law variant AND records paths alike).
 * [cs37][R5 HONESTY] The old header note claimed ZERO callers; that predates
 * the of92 organic-feed seam -- main.c FEED loop and devwin fc_feed_new_kicks
 * are live production consumers (opCoverPU387 §PU2.3 receipt).
 * [stopLoudVH389 RETURN CONTRACT - UNCHANGED ON PURPOSE] Returns commands
 * enqueued (>0) or a named negative refusal; a POSITIVE count may still be a
 * TRUNCATED walk. Consumers MUST consult ijim_rdp_be_last_walk_stop() below
 * before calling any kick COMPLETE -- printing "OK" off rc>0 alone is the
 * masking defect demand row PU-D2 exists to close. */
long ijim_rdp_be_dpc_range(uint32_t start_vaddr, uint32_t end_vaddr,
                           uint32_t *out_current);

/* [fastDefaultGuardbind] Per-field DPC feed batch scope: callers draining a
 * contiguous sequence of brackets (plus the immediately following scanout)
 * with ZERO guest CPU execution in between bracket them with begin/end so
 * rd_view_in() runs ONCE per batch instead of repeating full-RDRAM shadow
 * diff+re-anchor on every bracket. Standalone callers (tests, single-kick
 * feeds) leave the batch closed and keep per-call rd_view_in() semantics. */
void ijim_rdp_be_dpc_batch_begin(void);
void ijim_rdp_be_dpc_batch_end(void);

/* ==== [stopLoudVH389 VH2] KICK-WALK HALT OUTCOME CHANNEL ===================
 * Independent visibility for mid-kick truncation at the point of consumption:
 * every completed ijim_rdp_be_dpc_range()/ijim_rdp_be_dpc_records() call
 * leaves a verdict here naming whether the span was consumed COMPLETELY or
 * the walker HALTED early, with the class, the address of the first NEVER-
 * enqueued word, the exact unenqueued WORD count, and a lower bound on never-
 * enqueued COMMANDS (exact remainder count on the records path; >=1 offender
 * on the range path, where framing beyond the offender is by design refused
 * so its command boundaries are unknowable). Zero feed-semantics change: what
 * gets enqueued, when brackets are consumed, and every return code stay
 * bit-identical to pre-change behaviour. Classes (stable literals):
 *   ""                  last walk COMPLETE
 *   TRIANGLE-SPACE      op6 0x08-0x0F (hardware GBI bytes C8-CF) -- the exact
 *                       dark/partial-frame misread PU priced for unlock legs
 *   INVALID-IN-DP       no DP-space length law (ares invalidOperation set)
 *   TAIL-TRUNCATION     span ended inside a framed command
 *   UNREADABLE          guest word untranslatable mid-walk (range path)
 *   RECORD-OVERRUN /    caller-framed span/word stop; unfed_cmds_min is then
 *   RECORD-UNREADABLE   the EXACT count of records that never went out
 * Totals are PROCESS-LIFETIME (survive re-arm) so an armed death-flush ledger
 * can answer "did ANY kick truncate in this leg?" independent of whichever
 * consumer printed what. Unarmed legs never touch either getter: zero bytes.
 */
typedef struct {
	int halted;                        /* 1 = last completed walk stopped early */
	const char *cls;                   /* stable literal class name, "" if none */
	uint32_t stop_va;                  /* first NEVER-enqueued word address     */
	unsigned long long unfed_words;    /* words from stop_va to span end        */
	unsigned long long unfed_cmds_min; /* commands known-never-enqueued         */
	uint32_t stop_op6;                 /* dispatch key at stop_va (""-class:NA) */
} ijim_rdp_walk_stop_info_t;
void ijim_rdp_be_last_walk_stop(ijim_rdp_walk_stop_info_t *out);

typedef struct {
	unsigned long long kicks_halted;      /* walks that ended before span end   */
	unsigned long long tri_space;         /* per-class subsets                  */
	unsigned long long invalid_dp;
	unsigned long long tail_truncation;
	unsigned long long unreadable;
	unsigned long long records_path;      /* RECORD-OVERRUN + RECORD-UNREADABLE */
	unsigned long long unfed_words_total;
} ijim_rdp_walk_halt_totals_t;
void ijim_rdp_be_walk_halt_totals(ijim_rdp_walk_halt_totals_t *out);
/* ==== [stopLoudVH389 VH2] END HALT OUTCOME CHANNEL ========================= */

/* ==== [bracketResumeBRK565] BRACKET-RESUME VERDICT =========================
 * Retail DPC resume law (ares n64/rdp/io.cpp:78-86 + measured Ares trace
 * ares_tri_f860 rdp_io.raw.txt iter=926 — banked by Lane triangleSpaceTS564,
 * run root cited in docs/bracketResumeBRK565_impl_2026-11-29.md §2:
 * unpaired FORWARD DPC_END writes stream one 44-word triangle per window
 * advance and the DP RESUMES the bracket that the previous window left
 * partial). The range walker mirrors it: a walk halted by TAIL-TRUNCATION
 * arms a pending bracket (refused command base + halted window end); a LATER
 * range walk that is a forward extension of that window (end advances past
 * the halted end AND start lands strictly INSIDE the pending bracket) walks
 * from the COMMAND BASE instead — the never-enqueued command goes out whole
 * from its real header, once, with no duplicate and no mid-command garbage.
 * Whole-list re-kicks (start at/before the base) and unrelated lists keep
 * their unredirected walk; a mid-command start with no matching pending
 * keeps the honest halt (never a silent mis-frame). STUB config: base=0,
 * resumed=0. out_* may be NULL. */
void ijim_rdp_be_last_walk_resume(uint32_t *out_base, int *out_resumed);
/* ==== [bracketResumeBRK565] END BRACKET-RESUME VERDICT ===================== */

/* [bracketResumeBRK565] EXACT process-lifetime throughput tallies: total
 * RDP render-group triangles (op6 0x08..0x0f) ENQUEUED by the range walker,
 * and total brackets RECOVERED by resume rather than abandoned. The FEED{}
 * tags{} census covers only a field's first bracket and under-counts in the
 * one-triangle-per-bracket streaming pattern; these counters do not. STUB
 * config returns 0. */
unsigned long long ijim_rdp_be_tri_enqueue_total(void);
unsigned long long ijim_rdp_be_bracket_resume_total(void);

/* Commit pending work (flush+idle) then run the VI filter/scanout for the given
 * latched geometry. PNG mode writes <frames_dir>/smoke<NNN>.png and copies the
 * path to png_path (cap bytes). w/h_out report the ACTUAL produced image size.
 * WSI mode presents instead (png_path unused).
 * [cs37] MISSION-A LAW: every scanout-relevant VI word installs VERBATIM iff
 * witness-proven (caller attestation or substrate corroboration); any unproven
 * word refuses the whole frame with IJIM_RDP_BE_E_UNPROVEN_GEOMETRY BEFORE any
 * processor mutation. No silent upstream default exists on this entry. */
/* [of106-P0 READBACK-SYNC] Complete ALL enqueued GPU display-list work and
 * hand back a HOST-READABLE alias of the imported RDRAM buffer, following
 * upstream's own dump pattern verbatim: flush() then
 * wait_for_timeline(signal_timeline()) then begin_read_rdram().
 * Cites pinned parallel-rdp @1cecd04: CommandProcessor::signal_timeline /
 * wait_for_timeline (parallel-rdp/rdp_device.hpp:129-130), usage pair at
 * rdp_device.cpp:878-879 (& :1089-1090), begin_read_rdram host map + doc
 * (rdp_device.cpp:997-1003). Without this completion-sync + read-transition,
 * ANY host-side framebuffer comparison races device writes and proves nothing.
 * Returns IJIM_RDP_BE_E_DISARMED under the named-refusal stub build. */
int ijim_rdp_be_sync_rdram_for_read(const uint8_t **out_map, uint64_t *out_size);

int ijim_rdp_be_scanout(unsigned frame_index, const ijim_rdp_be_vi_t *vi,
                        char *png_path, unsigned png_path_cap,
                        unsigned *w_out, unsigned *h_out);

/* [cs37] ADAPTER SELFTEST variant — synthetic-stimulus ONLY (the driver must
 * label its output ADAPTER_SELFTEST_NOT_GAME_CONTENT; zero game-content claims
 * permitted). allow_upstream_default_mask is the sole surviving channel to
 * upstream NTSC constants and reaches it exclusively through this tool's argv;
 * each defaulted word is disclosed in last_reg_manifest()/[cs37] REGWIT lines. */
int ijim_rdp_be_scanout_selftest(unsigned frame_index, const ijim_rdp_be_vi_t *vi,
                                 unsigned allow_upstream_default_mask,
                                 char *png_path, unsigned png_path_cap,
                                 unsigned *w_out, unsigned *h_out);

/* Space-separated per-word decision table of the most recent scanout attempt:
 * "<NAME>=VERBATIM(ATTESTED_UNFILTERED|WITNESS_ACCEPTED|ATTESTED_UNFILTERED+WITNESS_ACCEPTED):0xWWWWWWWW |
 *  <NAME>=UPSTREAM_DEFAULT_OPTIN(0xV) | <NAME>=REFUSED_UNWITNESSED(pending=0xV)"
 * ... terminated by the word-4 decision clause ([cs37b][F2] lineage): while VI
 * _V_CURRENT_LINE goes UNMODELED the historical honest disclosure
 * "VCURRENTLINE(word4)=DEFAULT_ZERO_DISCLOSED(...)" still stands; once a
 * composition root attests modeled vertical state it becomes per-frame
 * "VCURRENTLINE(word4)=MODELED(raw=...,parity=<b>,serrate_select=int(
 * v_current_line==0)=<s>,feed=devwin_scanline_machine(law=ares
 * n64/vi/vi.cpp:81-91))" so auditors can watch select ALTERNATE across
 * consecutive SERRATE fields (docs/viFieldParityFeedVIF612_impl_*.md).
 * [cs37b][F1 TRUST ASYMMETRY] WITNESS_ACCEPTED means an INDEPENDENT fact: a
 * dev_window dispatch record whose rc == IJIM_DEVWIN_OK (refused stores -
 * DENY_ALIGN / DENY_WIDTH / DENY_UNKNOWN_REG on this window - prove NOTHING).
 * ATTESTED_UNFILTERED is NOT independent evidence: it is whatever value the
 * composition root asserted in ijim_rdp_be_vi_t::have_*, derived from the same
 * access stream through caller code we do not control (today's main.c feed does
 * not filter rc before shadowing). It is honored as declared trust, but it is
 * labelled distinctly and forever so no log reader can mistake self-assertion
 * for corroborated measurement. The library-side [cs37] REGWIT lines carry a
 * trailing NOT_GAME_CONTENT sentinel for downstream parsers. */
const char *ijim_rdp_be_last_reg_manifest(void);

/* WSI only: pump window events; returns 1 if window still open, 0 closed. */
int ijim_rdp_be_wsi_pump(void);
/* WSI only: ask the platform window to close at next pump. */
void ijim_rdp_be_wsi_quit(void);

/* GPU identity after successful arm ("NVIDIA GeForce RTX ..." etc.), else "". */
const char *ijim_rdp_be_device_name(void);

/* Detail text of the most recent named refusal ("" when none). */
const char *ijim_rdp_be_last_note(void);

/* [sg116 concern#3] Opt-in PNG artifact name prefix ("<prefix>_%03u.png"),
 * default remains the historical smoke constant so no existing leg changes.
 * Callers must disclose why they relabel (provenance string lands verbatim on
 * the [sg116] FILENAME-PROVENANCE stderr line). Charset [A-Za-z0-9_-], <=32.
 * Returns IJIM_RDP_BE_E_ARGS (state untouched) on rejection. */
int ijim_rdp_be_set_frame_name_prefix(const char *prefix, const char *provenance);

/* [instrumentDebtSweepIDS670 PROPOSED] Encode a caller-owned RGBA8 image straight
 * to PATH through the SAME stb encoder the sg116 sink uses. Independent of every
 * save/gate/sink decision (zero state touched): lets the capture harness keep a
 * clearly-labeled UNSCORED copy of frames its FG553 black floor refuses to score.
 * Returns IJIM_RDP_BE_OK or IJIM_RDP_BE_E_SINK. */
int ijim_rdp_be_encode_rgba_png_file(const uint8_t *rgba, unsigned w, unsigned h,
                                     const char *path);

/* [sg116 concern#2] OBSERVATION INPUTS ONLY for per-frame origin/written-region
 * reconciliation (see rdp_be_impl.cpp law comment): raw guest-authored DL
 * SETCIMG words + caller-derived candidate written spans (pa already masked to
 * the &0xFFFFFF framebuffer class by the caller or here -- identical law).
 * Consumed exclusively by the ORIGIN-RECONCILE emission; NEVER fed back into
 * any address, register, command, or allocation decision. */
typedef struct { uint32_t pa_masked; uint32_t len_bytes; } ijim_rdp_be_region_t;
void ijim_rdp_be_note_written_regions(const uint32_t *dl_cimg_words,
                                      unsigned n_words,
                                      const ijim_rdp_be_region_t *regions,
                                      unsigned n_regions);

#if defined(IJIM_VI146_TIEDSCANOUT) && !defined(IJIM_SP140_SCANOUTPROV)
#error "[vi146] IJIM_VI146_TIEDSCANOUT composes on top of IJIM_SP140_SCANOUTPROV: it rides the measured-writer probe and candidacy ledger instead of cloning them. Enable both flags or neither."
#endif

#if defined(IJIM_SP140_SCANOUTPROV)
/* ---- [sp140] scanout-origin / FALSE-NULL ELIMINATION instruments ----------
 * WHY these exist: the organic seam performs its ONE scanout at HARNESS time
 * (after all recorded display lists have been replayed back to back), so the
 * buffer the panel-current VI latch designates need not be the buffer the
 * device last wrote. A capture from an UNWRITTEN window proves nothing about
 * absence -- it only proves we looked away. The sg116 ORIGIN-RECONCILE verdict
 * answers "does my window touch a CANDIDATE span the caller pointed at"; these
 * entry points answer the harder question with MEASURED facts:
 *   bytes_in_sampled_window = |sampled window ∩ bytes the device DEMONSTRABLY
 *                             wrote (exhaustive pre-feed vs post-sync diff)|.
 * OBSERVATION ONLY by construction: no value reported here feeds any register,
 * address, command, allocation or substitution decision; nothing is invented,
 * re-anchored or offset-poked. All emissions carry the [sp140] tag. */

/* (1) EXACT measured-writer statistics for one sampled window. Computed by the
 * CALLER's own exhaustive byte-diff (the backend cannot see guest memory
 * history), which is why this is a PULL query instead of a pushed span list:
 * pushing would either cap the 122k+ single-byte spans this corpus produces
 * (silently under-counting the intersection -- exactly the false-absence class
 * this instrument exists to kill) or move VI-window geometry arithmetic out of
 * the backend where it does not belong. There is NO CAP anywhere on this path:
 * every figure below is a full-store exhaustive count. */
typedef struct {
    unsigned long long bytes_in_window;        /* exact overlap with [lo,hi)   */
    unsigned long long spans_touching_window;  /* distinct changed runs inside  */
    unsigned long long total_changed_bytes;    /* whole bound store, exact      */
    unsigned long long total_spans;            /* whole bound store, exact      */
} ijim_rdp_be_written_stats_t;

/* Returns 0 and fills *out on success; nonzero => honest refusal, and every
 * later attempt prints NO-MEASURED-WRITTEN-BASIS instead of a guess. */
typedef int (*ijim_rdp_be_written_probe)(void *ctx, uint64_t win_lo,
                                         uint64_t win_hi,
                                         ijim_rdp_be_written_stats_t *out);
/* Install (or clear with probe==NULL) the basis for THIS arm. provenance lands
 * verbatim on the RECONCILE_MEASURED line so nobody can wonder who measured it. */
void ijim_rdp_be_set_measured_writer_probe(ijim_rdp_be_written_probe probe,
                                           void *ctx,
                                           const char *provenance);

/* (2) Label the NEXT scanout attempt's provenance as seen by the composition
 * root: which capture ordinal this is and whether this candidate IS the
 * harness-time panel-current latch (1) or an additional honest enumeration of a
 * DISTINCT guest-committed origin (0). Verbatim echo into [sp140] emissions;
 * -1/"" means "caller did not say" and prints as UNKNOWN (never guessed). */
void ijim_rdp_be_note_capture_candidacy(unsigned capture_ordinal,
                                        int panel_current,
                                        const char *provenance);

/* (3) Process-lifetime ledger summary, e.g.
 * "captures_classified=3 measured_basis=YES written_windows=1
 *  unwritten_windows=2 structured_windows=0 verdict=...". Never empty;
 * NOT_APPLICABLE(<why>) until a capture has been classified. This is the
 * machine-checkable answer to "can we tell NOTHING was rendered apart from
 * WE SAMPLED THE WRONG BUFFER?". */
const char *ijim_rdp_be_false_null_summary(void);

#if defined(IJIM_VI146_TIEDSCANOUT)
/* (4) [vi146] Bind the NEXT scanout attempt to the GUEST VI LATCH EVENT whose
 * committed words drive its geometry: the composition root supplies the guest
 * tick of that latch boundary, derived SOLELY from the simulated scheduling
 * clock (witness frame * IJIM_TICKS_PER_VI_FRAME -- the exact
 * `frame = tick / TICKS_PER_VI_FRAME` law ijim_vi_advance() latches on; see
 * docs/viSyncS146_impl_2026-11-23.md). NO wall-clock value may ever be passed
 * here. Pass IJIM_VI146_TICK_UNKNOWN when the attempt's geometry has NO latch
 * event behind it (e.g. SHADOW_PROG_PENDING fallback): the emission then prints
 * guest_tick=UNKNOWN with the caller's verbatim source text instead of any
 * plausible number. Consume-once like note_capture_candidacy: an attempt whose
 * caller said nothing prints UNKNOWN(note-not-supplied-this-attempt), never a
 * stale label. The stored fields are read ONLY by the [vi146] LATCH-TICK
 * emission; they reach no register, address, command or allocation. */
#define IJIM_VI146_TICK_UNKNOWN ((long long)-1)
void ijim_rdp_be_note_capture_latch(unsigned capture_ordinal,
                                    long long guest_tick,
                                    const char *tick_source);
#endif /* IJIM_VI146_TIEDSCANOUT */
#endif /* IJIM_SP140_SCANOUTPROV */

#ifdef IJIM_RHS148_RETENTION
/* ---- [rh148] ringHoldS148 selection-store retention disclosure ------------
 * Install ONE VERBATIM sentence describing the STORE the composition root drew
 * its sampled-window SELECTION from (capacity, resident window, records
 * evicted, uncapped commit-event tallies, store_state token). Printed next to
 * every CAPTURE_CLASS row ([ringHoldS148] SELECTION_BASIS) and quoted beside
 * the FALSE_NULL_ELIMINATION verdict by the caller, so a coverage/blindness
 * row can never be read without knowing whether its selection basis rode a
 * SATURATED witness store or an UNCAPPED complete one. Pointer contract:
 * caller-owned static storage valid until process exit (main.c g_rh148_selbasis);
 * observation-only — reaches no register, address, command or allocation;
 * ZERO new getenv knobs. STUB config keeps symbol parity via named no-op. */
void ijim_rdp_be_set_selection_basis(const char *verbatim);
#endif /* IJIM_RHS148_RETENTION */

/* [sg116 concern#1] Content qualifier for the most recent scanout attempt:
 * CANVAS_CONTENT=WRITTEN_REGION_SAMPLED(<n>/<m>) [+CONTENT_CLASS=...] |
 * SAMPLED_ORIGIN_NOT_WRITTEN(...) [+CANVAS_CONTENT_BLANK(...)] |
 * CANVAS_CONTENT_BLANK(<why>) | NOT_APPLICABLE(<why>). Never empty. READ THIS
 * BESIDE images_produced -- a bare images_produced>=1 does NOT certify content. */
const char *ijim_rdp_be_content_token(void);

/* ---- [dpcC BEGIN] real-completion primitives for MI_DP semantics ---------
 * The pinned renderer DOES expose genuine work-retirement hooks today:
 * CommandProcessor::flush()/signal_timeline()/wait_for_timeline(index)
 * (parallel-rdp @1cecd04 parallel-rdp/rdp_device.hpp:129-131; usage pair
 * already proven in-tree at rdp_be_impl.cpp sync_rdram_for_read :1111-1112).
 * These two entry points expose exactly that pair so a composition root can
 * order an MI_DP raise on GPU-RETIRED display-list work instead of any host
 * clock approximation: signal AFTER feeding a kick's commands returns a token
 * that retires iff and when the device finishes them; wait blocks the CALLING
 * host thread until retirement (ares-parity posture: ares answers DPC reads by
 * cpu.forceSynchronize() at io.cpp:8,:14,:20,:36 — register-visible DP state
 * implies device synchronization). NO host timer, NO timeout, NO synthetic
 * completion exists on this path. completions_retired() counts DISTINCT token
 * retirements observed here (monotone), giving consumers a line-edge source
 * structurally identical to pi_completions()/sp_completions(). Remaining
 * DESIGN REQUEST upstream (not required for correctness): a NON-BLOCKING
 * completed-timeline query would let guest STATUS spin-waits observe busy bits
 * without a blocking host park; absent it, only the blocking posture exists.
 * Stub build keeps symbol parity with named refusals. */
uint64_t ijim_rdp_be_signal_completion(void);     /* 0 = refused/no sink      */
int      ijim_rdp_be_wait_completion(uint64_t token); /* 0 = retired          */
uint64_t ijim_rdp_be_completions_retired(void);
/* [dpcC END] */

void ijim_rdp_be_shutdown(void);

/* --- organic DPC capture hook (opt-in argv flag; default fully inert) ------
 * Scans the dev_window access witness for guest RDP-IO(DPC) writes and dumps
 * every DPC_START..DPC_END pair to out_path for future STEP-1 replay.
 * Observation ONLY; works even when no renderer is armed (pure witness scan). */
int ijim_rdp_capture_dpc(const char *out_path, unsigned *writes_out,
                         unsigned *ranges_out);

#ifdef __cplusplus
}
#endif

#endif /* IJIM_V2_RDP_BE_H */
