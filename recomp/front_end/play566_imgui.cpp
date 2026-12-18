/* ijim_v2 — Dear ImGui + SDL3 host UI implementation.
 *
 * Renders the Game menu bar, Controls/Gamepad & Storage settings windows,
 * Emulation Speed / Fullscreen controls, and live bottom Status Bar via Dear
 * ImGui on BOTH:
 *   - Direct-VK WSI (imgui_impl_sdl3 + imgui_impl_vulkan, zero readback)
 *   - SDL3 Renderer (imgui_impl_sdl3 + imgui_impl_sdlrenderer3)
 *
 * Host presentation chrome ONLY: zero guest-visible state is derived here.
 */
#include "play566_imgui.h"
#include "ijim_gamedata_law.h"
#include "play566_interact.h"   /* [saveEepromAndStatesUi] req queue + prefs */
#include "sbp806_strip_law.h"

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <mutex>

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#ifdef IJIM_IMGUI_HAVE_VULKAN
#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES
#endif
#include <vulkan/vulkan.h>
#include <SDL3/SDL_vulkan.h>
#include "imgui_impl_vulkan.h"
#endif

namespace {

enum UiBackendMode {
    MODE_NONE = 0,
    MODE_SDLRENDERER = 1,
    MODE_VULKAN = 2
};

struct ImGuiState {
    std::recursive_mutex mtx;
    UiBackendMode mode = MODE_NONE;
    SDL_Window   *win = nullptr;
    SDL_Renderer *ren = nullptr;

    std::atomic<bool> vk_inited{false};
    uint32_t          vk_fmt = 0;
#ifdef IJIM_IMGUI_HAVE_VULKAN
    VkInstance              vk_inst = VK_NULL_HANDLE;
    VkDevice                vk_dev = VK_NULL_HANDLE;
    VkRenderPass            vk_compat_rp = VK_NULL_HANDLE;
    PFN_vkGetInstanceProcAddr pfn_gipa = nullptr;
    PFN_vkCreateRenderPass    pfn_create_rp = nullptr;
    PFN_vkDestroyRenderPass   pfn_destroy_rp = nullptr;
#endif
    bool              has_draw_data = false;
    float             ui_scale = 1.0f;
    float             want_ui_scale = 1.0f;

    /* Insets in framebuffer pixels (top menu bar + bottom stats bar). */
    std::atomic<unsigned> top_inset_px{22u};
    std::atomic<unsigned> bottom_inset_px{24u};
    std::atomic<bool>     ui_active{false};
    std::atomic<bool>     want_kbd{false};

    /* Open windows / modal states */
    bool show_controls = false;
    bool show_storage  = false;
    bool show_states   = false;
    bool show_about    = false;   /* [menuParity] Help>About (pc_port parity) */
    bool show_stats    = true;
    /* [saveEepromAndStatesUi] floating toast + manual state path */
    char     toast_msg[192] = {};
    int      toast_error = 0;
    uint64_t toast_until_ms = 0;
    char     manual_path[1024] = {};
    bool     manual_path_loaded = false;
    int  capture_act   = -1;          /* 0..IJIM_ACT_COUNT-1 or -1 */
    char storage_edit[512] = {};
    bool storage_edit_loaded = false;
    char storage_status[160] = {};
    char controls_status[160] = {};

    /* Local rolling rate rings for SDL3 Renderer path (when Direct-VK counters
     * aren't running). */
    sbp806_rate_ring sdl_ring_vi   = {};
    sbp806_rate_ring sdl_ring_host = {};
    uint64_t         sdl_last_field = 0;

    /* Pending actions accumulated while drawing widgets */
    play566_imgui_actions_t pending = {};
};

static ImGuiState g_ui;

static uint64_t now_monotonic_ns(void)
{
    return SDL_GetTicksNS();
}

static void save_bindings_disk(const ijim_bindings *bd, char *status, size_t cap)
{
    char dir[600];
    ijim_cfg_dir(dir, sizeof dir);
    ijim_cfg_ensure_dir(dir);
    char path[720];
    snprintf(path, sizeof path, "%s/bindings.cfg", dir);
    if (ijim_bindings_save(path, bd) == 0)
        snprintf(status, cap, "Saved to %s", path);
    else
        snprintf(status, cap, "Failed to save %s", path);
}

static void save_storage_disk(const ijim_storage *st, char *status, size_t cap)
{
    char dir[600];
    ijim_cfg_dir(dir, sizeof dir);
    ijim_cfg_ensure_dir(dir);
    char path[720];
    snprintf(path, sizeof path, "%s/storage.cfg", dir);
    if (ijim_storage_save(path, st) == 0)
        snprintf(status, cap, "Saved (applies immediately to saves & states)");
    else
        snprintf(status, cap, "Failed to save %s", path);
}

/* ---- [saveEepromAndStatesUi] states helpers ------------------------------ */
static void ensure_states_dir_live(void)
{
    char d[600];
    ijim_storage_states_dir(ijim_rdp_be_menu_storage(), d, sizeof d);
    ijim_cfg_ensure_dir(d);
}

static bool slot_file_info(int slot, char *path_out, size_t cap,
                           char *when_out, size_t wcap, long long *size_out)
{
    char path[1024];
    ijim_storage_slot_path(ijim_rdp_be_menu_storage(), slot, path, sizeof path);
    if (path_out) snprintf(path_out, cap, "%s", path);
    SDL_PathInfo info = {};
    if (!SDL_GetPathInfo(path, &info)) return false;
    if (size_out) *size_out = (long long)info.size;
    if (when_out && wcap) {
        std::time_t t = (std::time_t)SDL_NS_TO_SECONDS(info.modify_time);
        std::tm tmv = {};
#ifdef _WIN32
        localtime_s(&tmv, &t);
#else
        localtime_r(&t, &tmv);
#endif
        std::strftime(when_out, wcap, "%Y-%m-%d %H:%M", &tmv);
    }
    return true;
}

static void post_slot_req(int kind, int slot)
{
    char path[1024];
    char label[64];
    ijim_storage_slot_path(ijim_rdp_be_menu_storage(), slot, path, sizeof path);
    snprintf(label, sizeof label, "Slot %d", slot);
    (void)play566_post_state_req(kind, path, label);
}

static const char *base_name_of(const char *p)
{
    const char *s = p;
    for (const char *q = p; *q; q++)
        if (*q == '/' || *q == '\\') s = q + 1;
    return s;
}

static void append_ck_if_missing(char *buf, size_t cap)
{
    const char *b = base_name_of(buf);
    size_t n = strlen(b);
    if (n >= 3 && strcmp(b + n - 3, ".ck") == 0) return;
    strncat(buf, ".ck", cap - strlen(buf) - 1);
}

/* SDL3 dialog callbacks: may fire on the main thread; mutex-guarded so a
 * platform delivery racing build_frame cannot tear g_ui. */
static void SDLCALL save_dialog_cb(void *userdata, const char *const *filelist,
                                   int filter)
{
    (void)userdata; (void)filter;
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (!filelist || !filelist[0]) return;   /* cancelled */
    char path[1024];
    snprintf(path, sizeof path, "%s", filelist[0]);
    append_ck_if_missing(path, sizeof path);
    char label[128];
    snprintf(label, sizeof label, "%s", base_name_of(path));
    (void)play566_post_state_req(PLAY566_STATE_REQ_SAVE, path, label);
}

static void SDLCALL load_dialog_cb(void *userdata, const char *const *filelist,
                                   int filter)
{
    (void)userdata; (void)filter;
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (!filelist || !filelist[0]) return;
    char label[128];
    snprintf(label, sizeof label, "%s", base_name_of(filelist[0]));
    (void)play566_post_state_req(PLAY566_STATE_REQ_LOAD, filelist[0], label);
}

static void SDLCALL folder_dialog_cb(void *userdata, const char *const *filelist,
                                     int filter)
{
    (void)userdata; (void)filter;
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (!filelist || !filelist[0]) return;
    ijim_storage *st = ijim_rdp_be_menu_storage();
    snprintf(st->data_dir, sizeof st->data_dir, "%s", filelist[0]);
    snprintf(g_ui.storage_edit, sizeof g_ui.storage_edit, "%s", filelist[0]);
    g_ui.storage_edit_loaded = true;
    save_storage_disk(st, g_ui.storage_status, sizeof g_ui.storage_status);
}

static void open_states_dialog(bool save)
{
    if (!g_ui.win) return;
    ensure_states_dir_live();
    char dir[608];
    ijim_storage_states_dir(ijim_rdp_be_menu_storage(), dir, sizeof dir - 2);
    size_t dn = strlen(dir);
    if (dn > 0 && dir[dn - 1] != '/' && dir[dn - 1] != '\\' && dn + 2 < sizeof dir) {
#ifdef _WIN32
        dir[dn] = '\\';
#else
        dir[dn] = '/';
#endif
        dir[dn + 1] = '\0';
    }
    static const SDL_DialogFileFilter filts[2] = {
        { "Save states (*.ck)", "ck" },
        { "All files", "*" }
    };
    if (save)
        SDL_ShowSaveFileDialog(save_dialog_cb, nullptr, g_ui.win, filts, 2, dir);
    else
        SDL_ShowOpenFileDialog(load_dialog_cb, nullptr, g_ui.win, filts, 2, dir, false);
}

static void draw_toast(bool is_fs)
{
    if (!g_ui.toast_msg[0]) return;
    uint64_t now = SDL_GetTicks();
    if (now >= g_ui.toast_until_ms) { g_ui.toast_msg[0] = '\0'; return; }
    const float remain = (float)(g_ui.toast_until_ms - now) / 3000.0f;
    ImVec4 col = g_ui.toast_error ? ImVec4(0.95f, 0.45f, 0.35f, 1.0f)
                                  : ImVec4(0.45f, 0.92f, 0.50f, 1.0f);
    col.w = remain < 0.25f ? remain * 4.0f : 1.0f;
    const float s = g_ui.ui_scale;
    const ImVec2 disp = ImGui::GetIO().DisplaySize;
    const float top_y = is_fs ? (10.0f * s) : (ImGui::GetFrameHeight() + 10.0f * s);
    ImGui::SetNextWindowPos(ImVec2(disp.x - 10.0f * s, top_y),
                            ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.85f * col.w);
    const ImGuiWindowFlags tf = ImGuiWindowFlags_NoInputs |
        ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##ijim_toast", nullptr, tf))
        ImGui::TextColored(col, "%s", g_ui.toast_msg);
    ImGui::End();
}

static void draw_states_window(void)
{
    if (!g_ui.show_states) return;
    if (!g_ui.manual_path_loaded) {
        char path[1024];
        ijim_storage_slot_path(ijim_rdp_be_menu_storage(),
                               play566_ui_prefs()->state_slot,
                               path, sizeof path);
        snprintf(g_ui.manual_path, sizeof g_ui.manual_path, "%s", path);
        g_ui.manual_path_loaded = true;
    }
    const float s = g_ui.ui_scale;
    ImGui::SetNextWindowSize(ImVec2(600.0f * s, 420.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Save States", &g_ui.show_states,
                      ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    char sdir[600];
    ijim_storage_states_dir(ijim_rdp_be_menu_storage(), sdir, sizeof sdir);
    ImGui::Text("States folder: %s", sdir);
    ImGui::Separator();
    const int active = play566_ui_prefs()->state_slot;
    if (ImGui::BeginTable("slots_tbl", 4,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("Slot", ImGuiTableColumnFlags_WidthFixed, 78.0f * s);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Bytes", ImGuiTableColumnFlags_WidthFixed, 86.0f * s);
        ImGui::TableSetupColumn("Actions", ImGuiTableColumnFlags_WidthFixed, 190.0f * s);
        ImGui::TableHeadersRow();
        for (int s = 0; s < 10; s++) {
            char path[1024], when[64] = "";
            long long sz = 0;
            const bool have = slot_file_info(s, path, sizeof path,
                                             when, sizeof when, &sz);
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%s Slot %d", s == active ? ">" : " ", s);
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(have ? when : "(empty)");
            ImGui::TableSetColumnIndex(2);
            if (have) ImGui::Text("%lld", sz);
            ImGui::TableSetColumnIndex(3);
            ImGui::PushID(s);
            if (ImGui::Button("Save")) {
                play566_ui_set_slot(s);
                post_slot_req(PLAY566_STATE_REQ_SAVE, s);
            }
            ImGui::SameLine();
            if (ImGui::Button("Load")) {
                play566_ui_set_slot(s);
                post_slot_req(PLAY566_STATE_REQ_LOAD, s);
            }
            ImGui::SameLine();
            if (ImGui::Button("Delete")) {
                if (have) (void)SDL_RemovePath(path);
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    ImGui::TextUnformatted("Manual file path:");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputText("##manual_path", g_ui.manual_path, sizeof g_ui.manual_path);
    if (ImGui::Button("Save to Path")) {
        char label[128];
        snprintf(label, sizeof label, "%s", base_name_of(g_ui.manual_path));
        (void)play566_post_state_req(PLAY566_STATE_REQ_SAVE,
                                     g_ui.manual_path, label);
    }
    ImGui::SameLine();
    if (ImGui::Button("Load from Path")) {
        char label[128];
        snprintf(label, sizeof label, "%s", base_name_of(g_ui.manual_path));
        (void)play566_post_state_req(PLAY566_STATE_REQ_LOAD,
                                     g_ui.manual_path, label);
    }
    ImGui::SameLine();
    if (ImGui::Button("Browse Save...")) open_states_dialog(true);
    ImGui::SameLine();
    if (ImGui::Button("Browse Load...")) open_states_dialog(false);
    ImGui::End();
}

static float compute_ui_scale(SDL_Window *win)
{
    if (!win) return 1.0f;
    float ds = SDL_GetWindowDisplayScale(win);
    float pd = SDL_GetWindowPixelDensity(win);
    if (ds <= 0.0f) ds = 1.0f;
    if (pd <= 0.0f) pd = 1.0f;
    float s = ds / pd;
    return (s < 0.5f) ? 1.0f : s;
}

static void load_ui_font(ImGuiIO &io)
{
    static const char *kFonts[] = {
#ifdef _WIN32
        "C:\\Windows\\Fonts\\segoeui.ttf",
        "C:\\Windows\\Fonts\\arial.ttf",
#else
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf",
#endif
    };
    for (size_t i = 0; i < sizeof(kFonts) / sizeof(kFonts[0]); i++) {
        FILE *fp = fopen(kFonts[i], "rb");
        if (fp) {
            fclose(fp);
            if (io.Fonts->AddFontFromFileTTF(kFonts[i], 15.0f) != nullptr)
                return;
        }
    }
    io.Fonts->AddFontDefaultVector();
}

static void apply_clean_style(float scale)
{
    ImGuiStyle &style = ImGui::GetStyle();
    style = ImGuiStyle();
    ImGui::StyleColorsDark();
    style.WindowRounding    = 4.0f;
    style.FrameRounding     = 3.0f;
    style.PopupRounding     = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.WindowBorderSize  = 1.0f;
    style.FramePadding      = ImVec2(6.0f, 3.0f);
    style.ItemSpacing       = ImVec2(8.0f, 4.0f);
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.11f, 0.12f, 0.15f, 0.98f);
    style.Colors[ImGuiCol_WindowBg]  = ImVec4(0.09f, 0.10f, 0.13f, 0.96f);
    style.ScaleAllSizes(scale);
    style.FontSizeBase = 15.0f;
    style.FontScaleDpi = scale;
}

static void draw_controls_window(const play566_imgui_frame_info_t *info)
{
    if (!g_ui.show_controls) return;
    const float s = g_ui.ui_scale;
    ImGui::SetNextWindowSize(ImVec2(540.0f * s, 540.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Controls & Gamepad", &g_ui.show_controls,
                      ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }

    ijim_bindings *bd = ijim_rdp_be_menu_bindings();
    ImGui::Text("Connected Gamepad: %s",
                (info && info->pad_name && info->pad_name[0])
                    ? info->pad_name : "None (plug in anytime)");

    int dev = bd->device;
    ImGui::TextUnformatted("Active Input Mode:");
    ImGui::SameLine();
    if (ImGui::RadioButton("Gamepad + Keyboard", &dev, IJIM_DEV_GAMEPAD)) {
        bd->device = IJIM_DEV_GAMEPAD;
        save_bindings_disk(bd, g_ui.controls_status, sizeof g_ui.controls_status);
    }
    ImGui::SameLine();
    if (ImGui::RadioButton("Keyboard Only", &dev, IJIM_DEV_KEYBOARD)) {
        bd->device = IJIM_DEV_KEYBOARD;
        save_bindings_disk(bd, g_ui.controls_status, sizeof g_ui.controls_status);
    }

    ImGui::Separator();
    if (g_ui.capture_act >= 0 && g_ui.capture_act < IJIM_ACT_COUNT) {
        ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.25f, 1.0f),
                           "Listening for [%s]: press a key, gamepad button, trigger, or right stick (ESC cancels)...",
                           ijim_bind_action_name(g_ui.capture_act));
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

        for (int a = 0; a < IJIM_ACT_COUNT; a++) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(ijim_bind_action_name(a));

            ImGui::TableSetColumnIndex(1);
            char desc[96];
            const int sc0 = bd->b[a].key_sdl[0];
            const int sc1 = bd->b[a].key_sdl[1];
            const char *k0 = (sc0 >= 0 && sc0 < SDL_SCANCODE_COUNT)
                                 ? SDL_GetScancodeName((SDL_Scancode)sc0) : nullptr;
            const char *k1 = (sc1 >= 0 && sc1 < SDL_SCANCODE_COUNT)
                                 ? SDL_GetScancodeName((SDL_Scancode)sc1) : nullptr;
            const int pb = bd->b[a].pad_btn;
            const char *pn = (pb >= 0 && pb < SDL_GAMEPAD_BUTTON_COUNT)
                                 ? SDL_GetGamepadStringForButton((SDL_GamepadButton)pb)
                                 : ijim_pad_virtual_name(pb);
            snprintf(desc, sizeof desc, "%s%s%s%s%s",
                     (k0 && k0[0]) ? k0 : "-",
                     (k1 && k1[0]) ? " / " : "",
                     (k1 && k1[0]) ? k1 : "",
                     (pn && pn[0]) ? "  |  Pad: " : "",
                     (pn && pn[0]) ? pn : "");
            ImGui::TextUnformatted(desc);

            ImGui::TableSetColumnIndex(2);
            ImGui::PushID(a);
            const bool armed = (g_ui.capture_act == a);
            if (ImGui::Button(armed ? "Cancel" : "Rebind", ImVec2(-1.0f, 0.0f))) {
                g_ui.capture_act = armed ? -1 : a;
                g_ui.controls_status[0] = '\0';
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::TextDisabled("Analog Stick: Gamepad Left Stick or WASD / Numpad (2/4/6/8)");
    if (ImGui::Button("Reset Defaults")) {
        ijim_bindings_default(bd);
        g_ui.capture_act = -1;
        save_bindings_disk(bd, g_ui.controls_status, sizeof g_ui.controls_status);
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) {
        g_ui.capture_act = -1;
        g_ui.show_controls = false;
    }
    if (g_ui.controls_status[0]) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.55f, 0.90f, 0.55f, 1.0f), "%s", g_ui.controls_status);
    }
    ImGui::End();
}

static void draw_storage_window(void)
{
    if (!g_ui.show_storage) return;
    ijim_storage *st = ijim_rdp_be_menu_storage();
    if (!g_ui.storage_edit_loaded) {
        ijim_storage_dir_resolved(st, g_ui.storage_edit, sizeof g_ui.storage_edit);
        g_ui.storage_edit_loaded = true;
    }

    const float s = g_ui.ui_scale;
    ImGui::SetNextWindowSize(ImVec2(540.0f * s, 230.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Storage Settings", &g_ui.show_storage,
                      ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }

    ImGui::TextUnformatted("Game Data Directory (EEPROM saves):");
    ImGui::SetNextItemWidth(-96.0f * s);
    ImGui::InputText("##data_dir", g_ui.storage_edit, sizeof g_ui.storage_edit);
    ImGui::SameLine();
    if (ImGui::Button("Browse...")) {
        char def[600];
        ijim_storage_dir_resolved(st, def, sizeof def);
        SDL_ShowOpenFolderDialog(folder_dialog_cb, nullptr, g_ui.win, def, false);
    }

    ijim_storage preview = {};
    snprintf(preview.data_dir, sizeof preview.data_dir, "%s", g_ui.storage_edit);
    char eep_path[600];
    ijim_storage_eep_path(&preview, eep_path, sizeof eep_path);
    char states_path[600];
    ijim_storage_states_dir(&preview, states_path, sizeof states_path);
    FILE *ef = fopen(eep_path, "rb");
    const bool exists = (ef != nullptr);
    if (ef) fclose(ef);
    ImGui::Text("EEPROM file: %s", eep_path);
    ImGui::Text("Save states folder: %s", states_path);
    ImGui::TextColored(exists ? ImVec4(0.50f, 0.92f, 0.55f, 1.0f)
                              : ImVec4(0.85f, 0.78f, 0.45f, 1.0f),
                       "%s", exists ? "Found on disk" : "Not present yet (will start blank)");

    ImGui::Spacing();
    if (ImGui::Button("Save")) {
        snprintf(st->data_dir, sizeof st->data_dir, "%s", g_ui.storage_edit);
        save_storage_disk(st, g_ui.storage_status, sizeof g_ui.storage_status);
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset Default")) {
        st->data_dir[0] = '\0';
        ijim_storage_default_dir(g_ui.storage_edit, sizeof g_ui.storage_edit);
        save_storage_disk(st, g_ui.storage_status, sizeof g_ui.storage_status);
    }
    ImGui::SameLine();
    if (ImGui::Button("Save EEPROM Now")) {
        /* [saveEepromAndStatesUi] Migrate current cartridge save to the
         * currently configured directory in one click (main.c flushes). */
        (void)play566_post_state_req(PLAY566_STATE_REQ_EEP_SAVE, "", "EEPROM");
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) {
        g_ui.show_storage = false;
    }
    if (g_ui.storage_status[0]) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.55f, 0.90f, 0.55f, 1.0f), "%s", g_ui.storage_status);
    }
    ImGui::End();
}

/* [menuParity] Help>About window (mirrors pc_port About text). */
static void draw_about_window(void)
{
    if (!g_ui.show_about) return;
    const float s = g_ui.ui_scale;
    ImGui::SetNextWindowSize(ImVec2(450.0f * s, 250.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("About", &g_ui.show_about, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::TextUnformatted("Indiana Jones and the Infernal Machine");
    ImGui::TextWrapped("Native static-recompilation port (N64Recomp + paraLLEl-RDP) "
                       "with SDL3 + Dear ImGui host chrome. Virtual time is "
                       "guest-integral; wall clock only paces presentation.");
    ImGui::TextDisabled("Menus mirror the shipped pc_port app (Game/States/Help).");
    ImGui::Separator();
    ImGui::TextDisabled("Hotkeys: F5 quick save, F7 quick load, F6 cycle slot, "
                        "Ctrl+0-9 select slot, Ctrl+S/L state files, F8 fast-forward (2x), F11 fullscreen, P pause.");
    if (ImGui::Button("Close")) g_ui.show_about = false;
    ImGui::End();
}

static void draw_ui_widgets(const play566_imgui_frame_info_t *info)
{
    if (std::fabs(g_ui.want_ui_scale - g_ui.ui_scale) > 0.01f) {
        g_ui.ui_scale = (g_ui.want_ui_scale >= 0.5f) ? g_ui.want_ui_scale : 1.0f;
        apply_clean_style(g_ui.ui_scale);
    }
    const float s = g_ui.ui_scale;
    ImGuiIO &io = ImGui::GetIO();
    const float fb_scale_y = (io.DisplayFramebufferScale.y > 0.0f)
                                 ? io.DisplayFramebufferScale.y : 1.0f;

    float top_h_logical = 0.0f;
    float bot_h_logical = 0.0f;
    bool menu_open = false;

    const int cur_speed = info ? info->speed_mult : ijim_rdp_be_menu_speed();
    const bool turbo_on = info ? (info->turbo_on != 0) : (ijim_rdp_be_turbo_active() != 0);
    const bool is_fs    = (info && info->fullscreen != 0) ||
                          (g_ui.win && (SDL_GetWindowFlags(g_ui.win) & SDL_WINDOW_FULLSCREEN) != 0);

    /* 1. Top Main Menu Bar (hidden in fullscreen) */
    if (!is_fs && ImGui::BeginMainMenuBar()) {
        top_h_logical = ImGui::GetWindowHeight();
        if (ImGui::BeginMenu("Game")) {
            menu_open = true;
            if (ImGui::MenuItem("Controls / Gamepad...")) {
                g_ui.show_controls = true;
                g_ui.capture_act = -1;
            }
            if (ImGui::MenuItem("Storage...")) {
                g_ui.show_storage = true;
                g_ui.storage_edit_loaded = false;
                g_ui.storage_status[0] = '\0';
            }
            if (ImGui::BeginMenu("Emulation Speed")) {
                if (ImGui::MenuItem("1x (60 Hz)", nullptr, cur_speed == IJIM_SPEED_1X && !turbo_on))
                    g_ui.pending.request_set_speed = IJIM_SPEED_1X;
                if (ImGui::MenuItem("2x (120 Hz)", "F8", cur_speed == IJIM_SPEED_2X && !turbo_on))
                    g_ui.pending.request_set_speed = IJIM_SPEED_2X;
                if (ImGui::MenuItem("4x (240 Hz)", nullptr, cur_speed == IJIM_SPEED_4X && !turbo_on))
                    g_ui.pending.request_set_speed = IJIM_SPEED_4X;
                if (ImGui::MenuItem("Unlimited (Turbo)", nullptr, turbo_on || cur_speed == IJIM_SPEED_UNLIMITED))
                    g_ui.pending.request_set_speed = IJIM_SPEED_UNLIMITED;
                ImGui::EndMenu();
            }
            if (ImGui::MenuItem("Fullscreen", "F11", is_fs))
                g_ui.pending.request_toggle_fullscreen = 1;
            /* [menuParity] pc_port Settings parity items */
            if (ImGui::MenuItem("Pause", "P", info && info->paused))
                g_ui.pending.request_pause = 1;
            ImGui::Separator();
            {
                int vol = info ? info->volume : 100;
                if (vol < 0) vol = 100;
                ImGui::Text("Volume: %d%%", vol);
                ImGui::SetNextItemWidth(180.0f * s);
                if (ImGui::SliderInt("##vol", &vol, 0, 150, "%d%%"))
                    g_ui.pending.request_volume = vol;
                bool mute = info && info->mute;
                if (ImGui::Checkbox("Mute", &mute))
                    g_ui.pending.request_mute = mute ? 1 : 0;
            }
            {
                bool wide = info && info->widescreen;
                if (ImGui::MenuItem("Widescreen Window (16:9)", nullptr, wide))
                    g_ui.pending.request_widescreen = wide ? 0 : 1;
                /* recomp substrate is 8 MiB RDRAM unconditionally
                 * (IJIM_RDRAM_SIZE); shown for pc_port menu parity. */
                ImGui::BeginDisabled(true);
                ImGui::MenuItem("8 MiB RAM (Expansion Pak, always on)", nullptr, true);
                ImGui::EndDisabled();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Show Stats Bar", nullptr, &g_ui.show_stats)) {
                /* [saveEepromAndStatesUi] persist immediately */
                play566_ui_prefs()->show_stats = g_ui.show_stats ? 1 : 0;
                play566_ui_prefs_save_now();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "ESC"))
                g_ui.pending.request_quit = 1;
            ImGui::EndMenu();
        }

        /* [saveEepromAndStatesUi] Top-level States menu */
        if (ImGui::BeginMenu("States")) {
            menu_open = true;
            const int active = play566_ui_prefs()->state_slot;
            char lbl[64];
            snprintf(lbl, sizeof lbl, "Quick Save (Slot %d)", active);
            if (ImGui::MenuItem(lbl, "F5"))
                post_slot_req(PLAY566_STATE_REQ_SAVE, active);
            snprintf(lbl, sizeof lbl, "Quick Load (Slot %d)", active);
            if (ImGui::MenuItem(lbl, "F7"))
                post_slot_req(PLAY566_STATE_REQ_LOAD, active);
            if (ImGui::BeginMenu("Select Slot")) {
                for (int s = 0; s < 10; s++) {
                    char when[64] = "";
                    long long sz = 0;
                    const bool have = slot_file_info(s, nullptr, 0,
                                                     when, sizeof when, &sz);
                    char item[96];
                    if (have)
                        snprintf(item, sizeof item, "Slot %d  [%s]", s, when);
                    else
                        snprintf(item, sizeof item, "Slot %d  (empty)", s);
                    if (ImGui::MenuItem(item, nullptr, s == active)) {
                        const int ns = play566_ui_set_slot(s);
                        char pth[1024];
                        ijim_storage_slot_path(ijim_rdp_be_menu_storage(), ns,
                                               pth, sizeof pth);
                        snprintf(g_ui.manual_path, sizeof g_ui.manual_path,
                                 "%s", pth);
                        char msg[64];
                        snprintf(msg, sizeof msg, "Active slot: Slot %d", ns);
                        snprintf(g_ui.toast_msg, sizeof g_ui.toast_msg, "%s", msg);
                        g_ui.toast_error = 0;
                        g_ui.toast_until_ms = SDL_GetTicks() + 3000;
                    }
                }
                ImGui::EndMenu();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Save State to File...", "Ctrl+S"))
                open_states_dialog(true);
            if (ImGui::MenuItem("Load State from File...", "Ctrl+L"))
                open_states_dialog(false);
            if (ImGui::MenuItem("Manage Slots & Files..."))
                g_ui.show_states = true;
            ImGui::EndMenu();
        }

        /* [menuParity] Help menu (pc_port parity) */
        if (ImGui::BeginMenu("Help")) {
            menu_open = true;
            if (ImGui::MenuItem("About..."))
                g_ui.show_about = true;
            ImGui::EndMenu();
        }

        {
            const char *spd_badge = turbo_on ? "[TURBO]"
                                  : (cur_speed == IJIM_SPEED_4X) ? "[4x]"
                                  : (cur_speed == IJIM_SPEED_2X) ? "[2x]" : nullptr;
            const float spd_w = spd_badge ? (ImGui::CalcTextSize(spd_badge).x + 12.0f * s) : 0.0f;
            if (info && info->paused) {
                const char *badge = "[PAUSED]";
                const float bw = ImGui::CalcTextSize(badge).x + 12.0f * s;
                ImGui::SetCursorPosX(ImGui::GetWindowWidth() - bw - spd_w);
                ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.20f, 1.0f), "%s", badge);
            }
            if (spd_badge) {
                ImGui::SetCursorPosX(ImGui::GetWindowWidth() - spd_w);
                ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.20f, 1.0f), "%s", spd_badge);
            }
        }
        ImGui::EndMainMenuBar();
    }

    /* 2. Settings Dialogs */
    draw_controls_window(info);
    draw_storage_window();
    draw_states_window();
    draw_about_window();
    draw_toast(is_fs);

    /* 3. Bottom Docked Status Bar (hidden in fullscreen) */
    if (g_ui.show_stats && !is_fs) {
        const float bar_h = ImGui::GetFrameHeight() + 4.0f * s;
        const ImVec2 disp = io.DisplaySize;
        if (disp.x > 0.0f && disp.y > top_h_logical + bar_h) {
            ImGui::SetNextWindowPos(ImVec2(0.0f, disp.y - bar_h), ImGuiCond_Always);
            ImGui::SetNextWindowSize(ImVec2(disp.x, bar_h), ImGuiCond_Always);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f * s, 3.0f * s));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1.0f, 1.0f));
            const ImGuiWindowFlags sflags =
                ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus |
                ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoScrollWithMouse;
            if (ImGui::Begin("##ijim_status_bar", nullptr, sflags)) {
                bot_h_logical = bar_h;
                ijim_rdp_be_stats_t st = {};
                ijim_rdp_be_get_stats(&st);

                double host_fps = st.host_fps;
                double vi_rate  = st.vi_rate;
                unsigned field  = st.field;
                const char *deint = sbp806_deint_name(st.deint_kind);

                if (info && !info->direct_vk) {
                    host_fps = sbp806_ring_rate(&g_ui.sdl_ring_host);
                    vi_rate  = sbp806_ring_rate(&g_ui.sdl_ring_vi);
                    field    = (unsigned)(info->fields_raised ? info->fields_raised - 1ull : 0ull);
                }

                const unsigned gw = info ? info->game_w : 0u;
                const unsigned gh = info ? info->game_h : 0u;
                const char *backend_tag = (info && info->direct_vk) ? "VK" : "SDL3";
                const char *pad_tag = (info && info->pad_name && info->pad_name[0]) ? "PAD" : "KBD";

                /* Fixed-width columns so BOB/WEAVE or digit-count changes
                 * never shift adjacent status bar items horizontally. */
                if (ImGui::BeginTable("##ijim_status_cols", 8,
                                      ImGuiTableFlags_SizingFixedFit |
                                      ImGuiTableFlags_NoSavedSettings)) {
                    ImGui::TableSetupColumn("fps",   ImGuiTableColumnFlags_WidthFixed, 72.0f * s);
                    ImGui::TableSetupColumn("vi",    ImGuiTableColumnFlags_WidthFixed, 82.0f * s);
                    ImGui::TableSetupColumn("field", ImGuiTableColumnFlags_WidthFixed, 68.0f * s);
                    ImGui::TableSetupColumn("res",   ImGuiTableColumnFlags_WidthFixed, 76.0f * s);
                    ImGui::TableSetupColumn("deint", ImGuiTableColumnFlags_WidthFixed, 185.0f * s);
                    ImGui::TableSetupColumn("speed", ImGuiTableColumnFlags_WidthFixed, 60.0f * s);
                    ImGui::TableSetupColumn("be",    ImGuiTableColumnFlags_WidthFixed, 44.0f * s);
                    ImGui::TableSetupColumn("inp",   ImGuiTableColumnFlags_WidthStretch);
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0); ImGui::Text("FPS %5.1f", host_fps);
                    ImGui::TableSetColumnIndex(1); ImGui::Text("VI/s %5.1f", vi_rate);
                    ImGui::TableSetColumnIndex(2); ImGui::Text("f%u", field);
                    ImGui::TableSetColumnIndex(3); ImGui::Text("%ux%u", gw, gh);
                    ImGui::TableSetColumnIndex(4);
                    ImGui::Text("%-5s (W%llu/B%llu/P%llu)", deint,
                                (unsigned long long)st.weave_presents,
                                (unsigned long long)st.bob_presents,
                                (unsigned long long)st.raw_presents);
                    ImGui::TableSetColumnIndex(5);
                    ImGui::TextUnformatted(turbo_on ? "TURBO" : ijim_speed_label(cur_speed));
                    ImGui::TableSetColumnIndex(6); ImGui::TextUnformatted(backend_tag);
                    ImGui::TableSetColumnIndex(7); ImGui::TextUnformatted(pad_tag);
                    ImGui::EndTable();
                }
            }
            ImGui::End();
            ImGui::PopStyleVar(3);
        }
    }

    g_ui.top_inset_px.store((unsigned)(top_h_logical * fb_scale_y + 0.5f),
                            std::memory_order_relaxed);
    g_ui.bottom_inset_px.store((unsigned)(bot_h_logical * fb_scale_y + 0.5f),
                               std::memory_order_relaxed);
    const bool any_modal = g_ui.show_controls || g_ui.show_storage || g_ui.show_states || g_ui.show_about;
    g_ui.ui_active.store(menu_open || any_modal || io.WantCaptureMouse || io.WantTextInput,
                         std::memory_order_relaxed);
    g_ui.want_kbd.store(io.WantTextInput || g_ui.capture_act >= 0,
                        std::memory_order_relaxed);
}

#ifdef IJIM_IMGUI_HAVE_VULKAN
static void check_vk_err(VkResult err)
{
    if (err != VK_SUCCESS)
        fprintf(stderr, "[imgui-vk] VkResult=%d\n", (int)err);
}

static PFN_vkVoidFunction imgui_vk_loader(const char *func_name, void *user_data)
{
    VkInstance inst = reinterpret_cast<VkInstance>(user_data);
    if (!g_ui.pfn_gipa) return nullptr;
    return g_ui.pfn_gipa(inst, func_name);
}

static VkRenderPass create_compat_render_pass(VkDevice dev, VkFormat fmt)
{
    if (!g_ui.pfn_create_rp) return VK_NULL_HANDLE;
    VkAttachmentDescription att = {};
    att.format         = fmt;
    att.samples        = VK_SAMPLE_COUNT_1_BIT;
    att.loadOp         = VK_ATTACHMENT_LOAD_OP_LOAD;
    att.storeOp        = VK_ATTACHMENT_STORE_OP_STORE;
    att.stencilLoadOp  = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    att.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    att.initialLayout  = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    att.finalLayout    = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference color_ref = {};
    color_ref.attachment = 0;
    color_ref.layout     = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass = {};
    subpass.pipelineBindPoint    = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments    = &color_ref;

    VkRenderPassCreateInfo ci = {};
    ci.sType           = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    ci.attachmentCount = 1;
    ci.pAttachments    = &att;
    ci.subpassCount    = 1;
    ci.pSubpasses      = &subpass;

    VkRenderPass rp = VK_NULL_HANDLE;
    if (g_ui.pfn_create_rp(dev, &ci, nullptr, &rp) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    return rp;
}
#endif

} /* anonymous namespace */

extern "C" {

/* [saveEepromAndStatesUi] imgui.ini lives in the config dir (never the
 * working dir). Static buffer: ImGui holds the pointer for the context's
 * whole life. */
static char g_imgui_ini_path[720];

static void setup_ini_and_prefs(ImGuiIO &io)
{
    char dir[600];
    ijim_cfg_dir(dir, sizeof dir);
    ijim_cfg_ensure_dir(dir);
    ijim_cfg_imgui_ini_path(g_imgui_ini_path, sizeof g_imgui_ini_path);
    io.IniFilename = g_imgui_ini_path;
    g_ui.show_stats = play566_ui_prefs()->show_stats != 0;
}

int play566_imgui_init_sdlrenderer(SDL_Window *win, SDL_Renderer *ren)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode != MODE_NONE) return 1;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    setup_ini_and_prefs(io);
    g_ui.ui_scale = g_ui.want_ui_scale = compute_ui_scale(win);
    load_ui_font(io);
    apply_clean_style(g_ui.ui_scale);
    if (!ImGui_ImplSDL3_InitForSDLRenderer(win, ren)) {
        ImGui::DestroyContext();
        return 0;
    }
    if (!ImGui_ImplSDLRenderer3_Init(ren)) {
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        return 0;
    }
    g_ui.mode = MODE_SDLRENDERER;
    g_ui.win  = win;
    g_ui.ren  = ren;
    g_ui.has_draw_data = false;
    fprintf(stderr, "[play566-imgui] ARMED backend=SDL3_Renderer (Dear ImGui %s)\n",
            IMGUI_VERSION);
    return 1;
}

int play566_imgui_init_vulkan(SDL_Window *win)
{
#ifndef IJIM_IMGUI_HAVE_VULKAN
    (void)win;
    return 0;
#else
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode != MODE_NONE) return 1;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    setup_ini_and_prefs(io);
    g_ui.ui_scale = g_ui.want_ui_scale = compute_ui_scale(win);
    load_ui_font(io);
    apply_clean_style(g_ui.ui_scale);
    if (!ImGui_ImplSDL3_InitForVulkan(win)) {
        ImGui::DestroyContext();
        return 0;
    }
    g_ui.mode = MODE_VULKAN;
    g_ui.win  = win;
    g_ui.ren  = nullptr;
    g_ui.vk_inited.store(false, std::memory_order_release);
    g_ui.vk_fmt = 0;
    g_ui.vk_dev = VK_NULL_HANDLE;
    g_ui.vk_compat_rp = VK_NULL_HANDLE;
    g_ui.has_draw_data = false;
    fprintf(stderr, "[play566-imgui] ARMED backend=SDL3_Vulkan (Dear ImGui %s)\n",
            IMGUI_VERSION);
    return 1;
#endif
}

void play566_imgui_vk_shutdown(void)
{
#ifdef IJIM_IMGUI_HAVE_VULKAN
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.vk_inited.load(std::memory_order_acquire)) {
        ImGui_ImplVulkan_Shutdown();
        g_ui.vk_inited.store(false, std::memory_order_release);
        g_ui.has_draw_data = false;
    }
    if (g_ui.vk_compat_rp != VK_NULL_HANDLE && g_ui.vk_dev != VK_NULL_HANDLE && g_ui.pfn_destroy_rp) {
        g_ui.pfn_destroy_rp(g_ui.vk_dev, g_ui.vk_compat_rp, nullptr);
        g_ui.vk_compat_rp = VK_NULL_HANDLE;
    }
    g_ui.vk_inst = VK_NULL_HANDLE;
    g_ui.vk_dev = VK_NULL_HANDLE;
    g_ui.vk_fmt = 0;
#endif
}

void play566_imgui_shutdown(void)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode == MODE_NONE) return;
    if (g_ui.mode == MODE_SDLRENDERER) {
        ImGui_ImplSDLRenderer3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
    } else if (g_ui.mode == MODE_VULKAN) {
#ifdef IJIM_IMGUI_HAVE_VULKAN
        if (g_ui.vk_inited.load(std::memory_order_acquire)) {
            ImGui_ImplVulkan_Shutdown();
            g_ui.vk_inited.store(false, std::memory_order_release);
        }
#endif
        ImGui_ImplSDL3_Shutdown();
    }
    ImGui::DestroyContext();
    g_ui.mode = MODE_NONE;
    g_ui.win  = nullptr;
    g_ui.ren  = nullptr;
    g_ui.has_draw_data = false;
    g_ui.show_controls = false;
    g_ui.show_storage  = false;
    g_ui.show_states   = false;
    g_ui.capture_act   = -1;
}

void play566_imgui_process_event(const SDL_Event *ev)
{
    if (!ev) return;
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode == MODE_NONE) return;
    if (g_ui.win && (ev->type == SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED ||
                     ev->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)) {
        g_ui.want_ui_scale = compute_ui_scale(g_ui.win);
    }
    ImGui_ImplSDL3_ProcessEvent(ev);
}

int play566_imgui_handle_escape(void)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode == MODE_NONE) return 0;
    if (g_ui.capture_act >= 0) {
        g_ui.capture_act = -1;
        return 1;
    }
    if (g_ui.show_controls || g_ui.show_storage || g_ui.show_states || g_ui.show_about) {
        g_ui.show_controls = false;
        g_ui.show_storage  = false;
        g_ui.show_states   = false;
        g_ui.show_about    = false;
        return 1;
    }
    return 0;
}

int play566_imgui_handle_key_capture(SDL_Scancode sc)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode == MODE_NONE || g_ui.capture_act < 0 || g_ui.capture_act >= IJIM_ACT_COUNT)
        return 0;
    ijim_bindings *bd = ijim_rdp_be_menu_bindings();
    bd->b[g_ui.capture_act].key_sdl[0] = (int16_t)sc;
    bd->b[g_ui.capture_act].key_sdl[1] = (int16_t)IJIM_BIND_NONE;
    bd->b[g_ui.capture_act].key_x11[0] = IJIM_BIND_NONE;
    bd->b[g_ui.capture_act].key_x11[1] = IJIM_BIND_NONE;
    save_bindings_disk(bd, g_ui.controls_status, sizeof g_ui.controls_status);
    g_ui.capture_act = -1;
    return 1;
}

int play566_imgui_handle_pad_capture(int gamepad_btn)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode == MODE_NONE || g_ui.capture_act < 0 || g_ui.capture_act >= IJIM_ACT_COUNT)
        return 0;
    ijim_bindings *bd = ijim_rdp_be_menu_bindings();
    bd->b[g_ui.capture_act].pad_btn = (int16_t)gamepad_btn;
    save_bindings_disk(bd, g_ui.controls_status, sizeof g_ui.controls_status);
    g_ui.capture_act = -1;
    return 1;
}

void play566_imgui_build_frame(const play566_imgui_frame_info_t *info,
                               play566_imgui_actions_t *out_actions)
{
    if (out_actions) {
        memset(out_actions, 0, sizeof *out_actions);
        out_actions->request_set_speed = -1;
        out_actions->request_widescreen = -1;
        out_actions->request_volume = -1;
        out_actions->request_mute = -1;
    }
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode == MODE_NONE) return;
    if (g_ui.mode == MODE_VULKAN && !g_ui.vk_inited.load(std::memory_order_acquire))
        return;

    memset(&g_ui.pending, 0, sizeof g_ui.pending);
    g_ui.pending.request_set_speed = -1;
    g_ui.pending.request_widescreen = -1;
    g_ui.pending.request_volume = -1;
    g_ui.pending.request_mute = -1;

    if (g_ui.mode == MODE_SDLRENDERER) {
        ImGui_ImplSDLRenderer3_NewFrame();
    } else if (g_ui.mode == MODE_VULKAN) {
#ifdef IJIM_IMGUI_HAVE_VULKAN
        ImGui_ImplVulkan_NewFrame();
#endif
    }
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    draw_ui_widgets(info);

    ImGui::Render();
    g_ui.has_draw_data = true;

    if (out_actions) {
        *out_actions = g_ui.pending;
        out_actions->capture_active = (g_ui.capture_act >= 0) ? 1 : 0;
        out_actions->want_capture_keyboard = g_ui.want_kbd.load(std::memory_order_relaxed) ? 1 : 0;
        out_actions->modal_open = (g_ui.show_controls || g_ui.show_storage || g_ui.show_states || g_ui.show_about) ? 1 : 0;
    }
}

void play566_imgui_render_sdlrenderer(SDL_Renderer *ren)
{
    if (!ren) return;
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode != MODE_SDLRENDERER || !g_ui.has_draw_data) return;
    ImDrawData *dd = ImGui::GetDrawData();
    if (dd)
        ImGui_ImplSDLRenderer3_RenderDrawData(dd, ren);
}

void play566_imgui_vk_pre_render(const ijim_rdp_be_ext_vk_t *vk)
{
#ifndef IJIM_IMGUI_HAVE_VULKAN
    (void)vk;
#else
    if (!vk || !vk->vk_device || vk->swapchain_vk_format == 0u) return;
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode != MODE_VULKAN) return;

    VkInstance inst = reinterpret_cast<VkInstance>(vk->vk_instance);
    VkDevice dev = reinterpret_cast<VkDevice>(vk->vk_device);
    VkFormat fmt = static_cast<VkFormat>(vk->swapchain_vk_format);
    if (!g_ui.vk_inited.load(std::memory_order_acquire)) {
        g_ui.pfn_gipa = reinterpret_cast<PFN_vkGetInstanceProcAddr>(
            SDL_Vulkan_GetVkGetInstanceProcAddr());
        if (!g_ui.pfn_gipa) {
            fprintf(stderr, "[play566-imgui] ERROR: SDL_Vulkan_GetVkGetInstanceProcAddr returned NULL\n");
            return;
        }
        g_ui.vk_inst = inst;
        g_ui.pfn_create_rp  = reinterpret_cast<PFN_vkCreateRenderPass>(g_ui.pfn_gipa(inst, "vkCreateRenderPass"));
        g_ui.pfn_destroy_rp = reinterpret_cast<PFN_vkDestroyRenderPass>(g_ui.pfn_gipa(inst, "vkDestroyRenderPass"));
        if (!ImGui_ImplVulkan_LoadFunctions(VK_API_VERSION_1_1, imgui_vk_loader, vk->vk_instance)) {
            fprintf(stderr, "[play566-imgui] ERROR: ImGui_ImplVulkan_LoadFunctions failed\n");
            return;
        }
        g_ui.vk_compat_rp = create_compat_render_pass(dev, fmt);
        if (g_ui.vk_compat_rp == VK_NULL_HANDLE) {
            fprintf(stderr, "[play566-imgui] ERROR: vkCreateRenderPass failed\n");
            return;
        }
        g_ui.vk_dev = dev;
        ImGui_ImplVulkan_InitInfo init = {};
        init.ApiVersion               = VK_API_VERSION_1_1;
        init.Instance                 = inst;
        init.PhysicalDevice           = reinterpret_cast<VkPhysicalDevice>(vk->vk_phys_dev);
        init.Device                   = dev;
        init.QueueFamily              = vk->queue_family;
        init.Queue                    = reinterpret_cast<VkQueue>(vk->vk_queue);
        init.DescriptorPoolSize       = 16;
        init.MinImageCount            = vk->min_image_count >= 2 ? vk->min_image_count : 2;
        init.ImageCount               = vk->image_count >= init.MinImageCount ? vk->image_count : init.MinImageCount;
        init.PipelineInfoMain.RenderPass  = g_ui.vk_compat_rp;
        init.PipelineInfoMain.Subpass     = 0;
        init.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
        init.CheckVkResultFn          = check_vk_err;
        if (ImGui_ImplVulkan_Init(&init)) {
            g_ui.vk_fmt = vk->swapchain_vk_format;
            g_ui.vk_inited.store(true, std::memory_order_release);
            fprintf(stderr, "[play566-imgui] Vulkan pipeline initialized (fmt=%u)\n",
                    (unsigned)fmt);
        } else {
            fprintf(stderr, "[play566-imgui] ERROR: ImGui_ImplVulkan_Init failed\n");
            if (g_ui.pfn_destroy_rp)
                g_ui.pfn_destroy_rp(dev, g_ui.vk_compat_rp, nullptr);
            g_ui.vk_compat_rp = VK_NULL_HANDLE;
            return;
        }
    } else if (g_ui.vk_fmt != vk->swapchain_vk_format) {
        VkRenderPass nrp = create_compat_render_pass(dev, fmt);
        if (nrp != VK_NULL_HANDLE) {
            if (g_ui.vk_compat_rp != VK_NULL_HANDLE && g_ui.pfn_destroy_rp)
                g_ui.pfn_destroy_rp(dev, g_ui.vk_compat_rp, nullptr);
            g_ui.vk_compat_rp = nrp;
            ImGui_ImplVulkan_PipelineInfo pinfo = {};
            pinfo.RenderPass  = g_ui.vk_compat_rp;
            pinfo.Subpass     = 0;
            pinfo.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
            ImGui_ImplVulkan_CreateMainPipeline(&pinfo);
            g_ui.vk_fmt = vk->swapchain_vk_format;
        }
    }

    /* Flush any pending texture uploads (font atlas on first frame) OUTSIDE
     * the swapchain render pass so vkQueueSubmit/vkDeviceWaitIdle never run
     * mid-pass. */
    if (g_ui.has_draw_data) {
        ImDrawData *dd = ImGui::GetDrawData();
        if (dd && dd->Textures != nullptr) {
            for (ImTextureData *tex : *dd->Textures) {
                if (tex->Status != ImTextureStatus_OK)
                    ImGui_ImplVulkan_UpdateTexture(tex);
            }
        }
    }
#endif
}

void play566_imgui_vk_render(const ijim_rdp_be_ext_vk_t *vk)
{
#ifndef IJIM_IMGUI_HAVE_VULKAN
    (void)vk;
#else
    if (!vk || !vk->vk_cmd) return;
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    if (g_ui.mode != MODE_VULKAN || !g_ui.vk_inited.load(std::memory_order_acquire) || !g_ui.has_draw_data)
        return;
    ImDrawData *dd = ImGui::GetDrawData();
    if (dd)
        ImGui_ImplVulkan_RenderDrawData(dd, reinterpret_cast<VkCommandBuffer>(vk->vk_cmd));
#endif
}

void play566_imgui_get_insets(unsigned *top_px, unsigned *bottom_px)
{
    if (top_px)    *top_px    = g_ui.top_inset_px.load(std::memory_order_relaxed);
    if (bottom_px) *bottom_px = g_ui.bottom_inset_px.load(std::memory_order_relaxed);
}

int play566_imgui_needs_present(void)
{
    return g_ui.ui_active.load(std::memory_order_relaxed) ? 1 : 0;
}

int play566_imgui_want_capture_keyboard(void)
{
    return g_ui.want_kbd.load(std::memory_order_relaxed) ? 1 : 0;
}

void play566_imgui_note_sdl_vi(uint64_t fields_raised)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    g_ui.sdl_last_field = fields_raised;
    sbp806_ring_push(&g_ui.sdl_ring_vi, now_monotonic_ns(), fields_raised);
}

void play566_imgui_notify(const char *msg, int is_error)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    snprintf(g_ui.toast_msg, sizeof g_ui.toast_msg, "%s", msg ? msg : "");
    g_ui.toast_error = is_error ? 1 : 0;
    g_ui.toast_until_ms = SDL_GetTicks() + 3000;
}

void play566_imgui_open_save_dialog(void)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    open_states_dialog(true);
}

void play566_imgui_open_load_dialog(void)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    open_states_dialog(false);
}

void play566_imgui_open_folder_dialog(void)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    char def[600];
    ijim_storage_dir_resolved(ijim_rdp_be_menu_storage(), def, sizeof def);
    SDL_ShowOpenFolderDialog(folder_dialog_cb, nullptr, g_ui.win, def, false);
}

void play566_imgui_note_sdl_present(uint64_t frames_presented)
{
    std::lock_guard<std::recursive_mutex> lk(g_ui.mtx);
    sbp806_ring_push(&g_ui.sdl_ring_host, now_monotonic_ns(), frames_presented);
}

} /* extern "C" */
