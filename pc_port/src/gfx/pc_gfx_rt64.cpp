// pc_gfx_rt64.cpp — RT64 graphics backend (PC_PORT_RT64=ON).
//
// Phase-1 compile path: constructs the RT64 Application over the guest
// memory mirror and submits display lists through the real
// RT64::Application::processDisplayLists entry point. Runtime frame
// display (window/Vulkan device bring-up against a live RT64 core whose
// RDRAM/DMEM/IMEM register block is wired to the mirror MMIO shadow) is
// Phase 2: pc_gfx_init() reports setup failure loudly instead of
// degrading to the stub, so an unwired RT64 can never masquerade as
// rendering.
#include "pc_gfx.h"
#include "pc_guestmem.h"
#include "pc_config.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <unordered_map>
#include <vector>
#include <climits>
#include <atomic>
#include <mutex>
#include <thread>
#include <chrono>

#ifdef PC_PORT_RT64_OFFLINE
#include <SDL3/SDL.h>
#endif

#include "hle/rt64_application.h"
#include "gbi/rt64_gbi_f3d.h"
#include "gbi/rt64_gbi_f3dex.h"
#include "gbi/rt64_gbi_f3dex2.h"
#include "gbi/rt64_gbi_f3dzex2.h"
#include "gbi/rt64_gbi_naboo.h"
#include "gbi/rt64_gbi_rdp.h"

/* X11 capture is Linux-only surface (MinGW sysroot has no Xlib).
 * Under _WIN32 the capture entry returns -1 loudly; write_png uses the
 * unconditional self-contained stored-block writer below so host PNG
 * emission never collides with matched guest zlib symbols. */
#ifndef _WIN32
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#undef Success /* Xlib macro would break SetupResult::Success below */
#endif

extern "C" int pc_spdma_task_snapshot(int, uint32_t *, uint32_t *, uint32_t *);

/* [pcWinDeploy] MinGW has no setenv declaration (probe-verified);
 * _putenv("NAME=value") is the CRT spelling. Only reached in offline
 * builds, but defined unconditionally on WIN32 for parity. */
#ifdef _WIN32
static inline int setenv(const char *name_, const char *value_, int overwrite_)
{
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
#endif

namespace {
constexpr uint32_t PC_KSEG0_BASE_VA       = 0x80000000u;
constexpr uint32_t PC_KSEG_PHYS_MASK      = 0x1FFFFFFFu;
constexpr uint32_t PC_RDRAM_8MB_LIMIT     = 0x00800000u;
constexpr uint32_t VI_STATUS_REG_VA       = 0xA4400000u;
constexpr uint32_t VI_ORIGIN_REG_VA       = 0xA4400004u;
constexpr uint32_t VI_WIDTH_REG_VA        = 0xA4400008u;
constexpr uint32_t VI_H_START_REG_VA      = 0xA4400024u;
constexpr uint32_t VI_V_START_REG_VA      = 0xA4400028u;
constexpr uint32_t VI_ORIGIN_ADDR_MASK    = 0x00FFFFFFu;
constexpr uint32_t VI_WIDTH_MASK          = 0x00000FFFu;
constexpr uint32_t VI_STATUS_TYPE_MASK    = 3u;
constexpr uint32_t VI_STATUS_TYPE_16BPP   = 2u;
constexpr uint32_t GBI_F3DEX2_ENDDL_WORD  = 0xDF000000u;
constexpr uint32_t SMOKE_FB_PHYS_ADDR     = 0x00100000u;
constexpr uint32_t SMOKE_FB_KSEG0_VA      = 0x80100000u;
constexpr uint32_t VI_SCALE_1X_FX10       = 0x00000400u;
constexpr uint16_t RGB5551_WHITE          = 0xFFFFu;
constexpr uint16_t RGB5551_BLACK          = 0x0000u;
constexpr uint16_t RGB5551_RED            = 0xF800u;
constexpr uint16_t RGB5551_GREEN          = 0x07C0u;
constexpr uint16_t RGB5551_BLUE           = 0x003Fu;
constexpr uint16_t RGB5551_CYAN           = 0x7FFFu;

std::unique_ptr<RT64::Application> g_app;
std::recursive_mutex g_gfx_mu;
std::atomic<bool> g_gfx_closing{false};
#ifdef PC_PORT_RT64_OFFLINE
/* Track seen VI (origin, width, status, hRegion, vRegion) tuples so we notify
 * RT64's VIHistory on mode transitions and new framebuffer origins without
 * spawning a wall-clock 100ms background refresher thread. */
struct ViModeTuple {
    uint32_t origin, width, status, hreg, vreg;
};
ViModeTuple g_vi_seen[16];
unsigned g_vi_seen_n = 0;
uint32_t g_vi_last_mode_w = 0, g_vi_last_mode_s = 0, g_vi_last_mode_h = 0, g_vi_last_mode_v = 0;

void maybe_sync_offline_vi()
{
    if (!g_app)
        return;
    uint32_t origin = *(const volatile uint32_t *)pc_guest_ptr(VI_ORIGIN_REG_VA) & VI_ORIGIN_ADDR_MASK;
    uint32_t width  = *(const volatile uint32_t *)pc_guest_ptr(VI_WIDTH_REG_VA) & VI_WIDTH_MASK;
    uint32_t status = *(const volatile uint32_t *)pc_guest_ptr(VI_STATUS_REG_VA);
    uint32_t hreg   = *(const volatile uint32_t *)pc_guest_ptr(VI_H_START_REG_VA);
    uint32_t vreg   = *(const volatile uint32_t *)pc_guest_ptr(VI_V_START_REG_VA);
    if ((status & VI_STATUS_TYPE_MASK) < VI_STATUS_TYPE_16BPP || width == 0)
        return;
    bool mode_changed = (width != g_vi_last_mode_w || status != g_vi_last_mode_s ||
                         hreg != g_vi_last_mode_h || vreg != g_vi_last_mode_v);
    bool origin_new = true;
    for (unsigned i = 0; i < g_vi_seen_n; i++) {
        if (g_vi_seen[i].origin == origin && g_vi_seen[i].width == width &&
            g_vi_seen[i].status == status && g_vi_seen[i].hreg == hreg &&
            g_vi_seen[i].vreg == vreg) {
            origin_new = false;
            break;
        }
    }
    if (mode_changed || origin_new) {
        if (mode_changed) {
            g_vi_last_mode_w = width;
            g_vi_last_mode_s = status;
            g_vi_last_mode_h = hreg;
            g_vi_last_mode_v = vreg;
            g_vi_seen_n = 0;
        }
        if (g_vi_seen_n < 16)
            g_vi_seen[g_vi_seen_n++] = {origin, width, status, hreg, vreg};
        g_app->updateScreen();
    }
}
#endif
unsigned g_submitted = 0;
unsigned g_dl_walked = 0;
unsigned g_dl_skipped_null_gbi = 0;

struct GbiUcodeCand {
    uint32_t text, data;
};
GbiUcodeCand g_gbi_tried[32];
unsigned g_gbi_ntried = 0;
int g_gbi_force_done = -1; /* -1 untried, 0 env-off/failed, 1 forced */
std::atomic<unsigned> g_last_game_hz{0};

void reset_persistent_gfx_state_locked()
{
    g_gbi_ntried = 0;
    g_gbi_force_done = -1;
    g_last_game_hz.store(0u, std::memory_order_relaxed);
#ifdef PC_PORT_RT64_OFFLINE
    g_vi_seen_n = 0;
    g_vi_last_mode_w = g_vi_last_mode_s = g_vi_last_mode_h = g_vi_last_mode_v = 0;
#endif
    RT64::GBI_F5NABOO::resetPersistentState();
}

/* Phase 2b hleGBI seam: processDisplayLists (HLE) asserts a GBI selected
 * by matching the RSP ucode CRC. Our direct submit bypasses the RSP task
 * path that normally calls loadUCodeGBI, so try loading it from the
 * OSSptask header the game DMA'd into DMEM (task window at DMEM 0xFC0;
 * ucode@+16, ucode_data@+24). Returns true when a GBI is live.
 * spDmaGbi: words are read HOST-NATIVE, not BE. The DMEM mirror is
 * populated by the boot poller's SP-DMA service with a byte-transparent
 * copy from the RDRAM mirror, and this port's mirror representation is
 * swap32 (host-native guest values) on both sides -- the same
 * representation RT64 itself loads DL w0 words with in
 * rt64_interpreter.cpp. The original BE read assumed a hardware-byte
 * DMEM window that never existed in this port. */
bool ensure_gbi()
{
    if (!g_app || !g_app->interpreter)
        return false;
    if (g_app->interpreter->hleGBI != nullptr)
        return true;
    /* DMEM task window: DMEM mirror base 0x44000000 (phys 0x04000000,
     * pc_gfx_init) + 0xFC0. The pre-spDmaGbi literal 0x44100FC0 named
     * the IMEM window (base 0x44100000) -- the task header DMA'd by
     * osSpTaskLoad to SPmem 0x04000FC0 lands in DMEM, so the old read
     * could never see it even once SP DMAs were serviced. */
    uint8_t *dmem = static_cast<uint8_t *>(pc_guest_ptr(0x44000FC0u));
    auto rd32 = [](const uint8_t *p) {
        uint32_t v;
        memcpy(&v, p, 4);
        return v;
    };
    /* Candidates: every distinct OSTask header snapshotted by the SP
     * DMA service at load time (pc_hle_spdma.c), newest first, plus
     * the live DMEM window as fallback. Audio and gfx loads alternate
     * through DMEM+0xFC0, so the live window usually holds the audio
     * (MusyX) header at DL-submit time (spDmaGbi boot evidence).
     * Each distinct (text,data) pair is attempted once. */
    GbiUcodeCand cands[10];
    unsigned ncand = 0;
    int snap_count = 0;
    {
        uint32_t ty[16], tx[16], da[16];
        while (snap_count < 16 &&
               pc_spdma_task_snapshot(snap_count, &ty[snap_count],
                                      &tx[snap_count], &da[snap_count]))
            snap_count++;
        for (int i = snap_count - 1; i >= 0 && ncand < 9; i--) {
            GbiUcodeCand c{tx[i] & 0x1FFFFFFFu, da[i] & 0x1FFFFFFFu};
            if (c.text == 0)
                continue;
            bool dup = false;
            for (unsigned j = 0; j < ncand; j++)
                if (cands[j].text == c.text && cands[j].data == c.data)
                    dup = true;
            if (!dup)
                cands[ncand++] = c;
        }
    }
    {
        GbiUcodeCand c{rd32(dmem + 16) & 0x1FFFFFFFu, rd32(dmem + 24) & 0x1FFFFFFFu};
        if (c.text != 0) {
            bool dup = false;
            for (unsigned j = 0; j < ncand; j++)
                if (cands[j].text == c.text && cands[j].data == c.data)
                    dup = true;
            if (!dup && ncand < 10)
                cands[ncand++] = c;
        }
    }
    /* nabooGbi: an explicitly set IJIM_FORCE_GBI wins over the hash DB
     * (A/B control: force-F3D vs DB-Naboo on the same binary). Unset,
     * the DB stay authoritative (IJ now hits via rt64_naboo.patch). */
    const char *forceEnv = std::getenv("IJIM_FORCE_GBI");
    bool forceEnvSet = forceEnv && forceEnv[0];
    if (!forceEnvSet)
    for (unsigned i = 0; i < ncand; i++) {
        bool seen = false;
        for (unsigned j = 0; j < g_gbi_ntried; j++)
            if (g_gbi_tried[j].text == cands[i].text && g_gbi_tried[j].data == cands[i].data)
                seen = true;
        if (seen)
            continue;
        if (g_gbi_ntried < 32)
            g_gbi_tried[g_gbi_ntried++] = cands[i];
        std::fprintf(stderr,
                     "[pc_gfx] ensure_gbi try: ucode=0x%x ucode_data=0x%x "
                     "-> loadUCodeGBI\n",
                     cands[i].text, cands[i].data);
        g_app->interpreter->loadUCodeGBI(cands[i].text, cands[i].data, true);
        if (g_app->interpreter->hleGBI != nullptr) {
            std::fprintf(stderr, "[pc_gfx] GBI SELECTED ucode=%u (RT64 GBIUCode)\n",
                         (unsigned)g_app->interpreter->hleGBI->ucode);
            return true;
        }
    }
    /* spDmaGbi force-select fallback (env IJIM_FORCE_GBI=F3D|F3DEX|
     * F3DEX2|F3DZEX2, default OFF): IJ's Factor5 "Naboo" ucode is a
     * custom F3D-family dialect absent from RT64's hash DB (hash miss
     * proven; DL opcode census maps onto classic F3D + standard RDP
     * opcodes). Force-populate the named GBI cache slot exactly as
     * getGBIForUCode does on a DB hit (RDP setup + variant setup +
     * rsp->setGBI + resetFromTask), so DLs walk under that dialect.
     * The DB path above stays authoritative whenever it hits. */
    {
        if (g_gbi_force_done < 0) {
            const char *e = std::getenv("IJIM_FORCE_GBI");
            g_gbi_force_done = 0;
            if (e && e[0]) {
                RT64::GBIUCode uc = RT64::GBIUCode::Unknown;
                if (!std::strcmp(e, "F3D")) {
                    uc = RT64::GBIUCode::F3D;
                }
                else if (!std::strcmp(e, "F3DEX")) uc = RT64::GBIUCode::F3DEX;
                else if (!std::strcmp(e, "F3DEX2")) uc = RT64::GBIUCode::F3DEX2;
                else if (!std::strcmp(e, "F3DZEX2")) uc = RT64::GBIUCode::F3DZEX2;
                else if (!std::strcmp(e, "NABOO")) uc = RT64::GBIUCode::F5NABOO;
                if (uc != RT64::GBIUCode::Unknown) {
                    RT64::GBI &gbi =
                        g_app->interpreter->gbiManager.gbiCache[(uint32_t)uc];
                    if (gbi.ucode == RT64::GBIUCode::Unknown) {
                        gbi.ucode = uc;
                        RT64::GBI_RDP::setup(&gbi, true);
                        switch (uc) {
                        case RT64::GBIUCode::F3D: RT64::GBI_F3D::setup(&gbi);
                        break;
                        case RT64::GBIUCode::F3DEX: RT64::GBI_F3DEX::setup(&gbi);
                        break;
                        case RT64::GBIUCode::F3DEX2: RT64::GBI_F3DEX2::setup(&gbi);
                        break;
                        case RT64::GBIUCode::F3DZEX2: RT64::GBI_F3DZEX2::setup(&gbi);
                        break;
                        case RT64::GBIUCode::F5NABOO: RT64::GBI_F5NABOO::setup(&gbi);
                        break;
                        default:
                            break;
                        }
                    }
                    g_app->interpreter->hleGBI = &gbi;
                    if (g_app->interpreter->state && g_app->interpreter->state->rsp)
                        g_app->interpreter->state->rsp->setGBI(&gbi);
                    if (gbi.resetFromTask)
                        gbi.resetFromTask(g_app->interpreter->state);
                    std::fprintf(stderr,
                                 "[pc_gfx] GBI FORCE-SELECTED via IJIM_FORCE_GBI=%s "
                                 "ucode=%u (hash DB miss; census-based dialect choice)\n",
                                 e, (unsigned)uc);
                    g_gbi_force_done = 1;
                } else {
                    std::fprintf(stderr,
                                 "[pc_gfx] IJIM_FORCE_GBI=%s unknown (want F3D|F3DEX|F3DEX2|F3DZEX2)\n", e);
                }
            }
        }
        if (g_gbi_force_done == 1 &&
            g_app->interpreter->hleGBI != nullptr)
            return true;
    }
    return false;
}

/* Self-contained zlib-shaped surface for write_png: CRC32 (PNG) + Adler32 +
 * stored-block (uncompressed) zlib stream. Used unconditionally on Linux and
 * Windows so host PNG writing never shadows or calls matched guest zlib. */
constexpr uint32_t PNG_CRC32_POLY      = 0xEDB88320u;
constexpr uint32_t PNG_CRC32_INIT      = 0xFFFFFFFFu;
constexpr uint32_t PNG_ADLER32_MOD     = 65521u;
constexpr unsigned PNG_ZLIB_MAX_BLOCK  = 65535u;
constexpr uint8_t  PNG_ZLIB_HEADER_CMF = 0x78u;
constexpr uint8_t  PNG_ZLIB_HEADER_FLG = 0x01u;
constexpr uint8_t  PNG_ZLIB_BLOCK_MORE = 0x00u;
constexpr uint8_t  PNG_ZLIB_BLOCK_LAST = 0x01u;

static uint32_t pc_png_adler32(uint32_t adler, const uint8_t *buf, size_t len)
{
    uint32_t a = adler & 0xFFFFu, b = (adler >> 16) & 0xFFFFu;
    for (size_t i = 0; i < len; i++) {
        a = (a + buf[i]) % PNG_ADLER32_MOD;
        b = (b + a) % PNG_ADLER32_MOD;
    }
    return (b << 16) | a;
}
static uint32_t pc_png_crc32(uint32_t crc, const unsigned char *buf, size_t len)
{
    static uint32_t tab[256];
    static bool init = false;
    if (!init) {
        for (uint32_t n = 0; n < 256; n++) {
            uint32_t c = n;
            for (int k = 0; k < 8; k++)
                c = (c & 1u) ? (PNG_CRC32_POLY ^ (c >> 1)) : (c >> 1);
            tab[n] = c;
        }
        init = true;
    }
    uint32_t c = crc ^ PNG_CRC32_INIT;
    for (size_t i = 0; i < len; i++)
        c = tab[(c ^ buf[i]) & 0xFFu] ^ (c >> 8);
    return c ^ PNG_CRC32_INIT;
}
static size_t pc_png_compress_bound(size_t sourceLen)
{
    return sourceLen + (sourceLen / PNG_ZLIB_MAX_BLOCK + 1u) * 5u + 6u;
}
static int pc_png_compress(unsigned char *dest, size_t *destLen,
                           const unsigned char *source, size_t sourceLen)
{
    size_t cap = pc_png_compress_bound(sourceLen);
    if (!dest || !destLen || *destLen < cap || !source)
        return -1;
    unsigned char *out = dest;
    *out++ = PNG_ZLIB_HEADER_CMF;
    *out++ = PNG_ZLIB_HEADER_FLG;
    size_t left = sourceLen;
    const unsigned char *src = source;
    do {
        unsigned blk = left > PNG_ZLIB_MAX_BLOCK ? PNG_ZLIB_MAX_BLOCK : (unsigned)left;
        bool last = (blk == left);
        *out++ = last ? PNG_ZLIB_BLOCK_LAST : PNG_ZLIB_BLOCK_MORE;
        *out++ = (unsigned char)(blk & 0xFFu);
        *out++ = (unsigned char)((blk >> 8) & 0xFFu);
        unsigned nlen = (~blk) & 0xFFFFu;
        *out++ = (unsigned char)(nlen & 0xFFu);
        *out++ = (unsigned char)((nlen >> 8) & 0xFFu);
        memcpy(out, src, blk);
        out += blk;
        src += blk;
        left -= blk;
    } while (left > 0);
    uint32_t ad = pc_png_adler32(1u, source, sourceLen);
    *out++ = (unsigned char)((ad >> 24) & 0xFFu);
    *out++ = (unsigned char)((ad >> 16) & 0xFFu);
    *out++ = (unsigned char)((ad >> 8) & 0xFFu);
    *out++ = (unsigned char)(ad & 0xFFu);
    *destLen = (size_t)(out - dest);
    return 0;
}

/* Minimal PNG writer (zlib stored-block, filter 0 rows) for X11 captures. */
bool write_png(const char *path, const uint8_t *rgb, int width, int height)
{
    FILE *f = fopen(path, "wb");
    if (!f)
        return false;
    auto put32 = [&](uint32_t val) {
        uint8_t bytes[4] = {(uint8_t)(val >> 24), (uint8_t)(val >> 16),
                            (uint8_t)(val >> 8), (uint8_t)val};
        fwrite(bytes, 1, 4, f);
    };
    auto chunk = [&](const char *type, const uint8_t *data, size_t len) {
        put32((uint32_t)len);
        fwrite(type, 1, 4, f);
        fwrite(data, 1, len, f);
        uint32_t crc = pc_png_crc32(0u, (const unsigned char *)type, 4);
        if (len > 0 && data != nullptr)
            crc = pc_png_crc32(crc, data, len);
        put32(crc);
    };
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    fwrite(sig, 1, 8, f);
    uint8_t ihdr[13];
    ihdr[0] = ihdr[1] = ihdr[2] = ihdr[3] = 0;
    ihdr[3] = (uint8_t)width;
    ihdr[2] = (uint8_t)(width >> 8);
    ihdr[1] = (uint8_t)(width >> 16);
    ihdr[0] = (uint8_t)(width >> 24);
    ihdr[7] = (uint8_t)height;
    ihdr[6] = (uint8_t)(height >> 8);
    ihdr[5] = (uint8_t)(height >> 16);
    ihdr[4] = (uint8_t)(height >> 24);
    memcpy(ihdr + 8, "\x08\x02\x00\x00\x00", 5);
    chunk("IHDR", ihdr, 13);
    std::vector<uint8_t> raw((size_t)(width * 3 + 1) * height);
    for (int y = 0; y < height; y++) {
        raw[(size_t)y * (width * 3 + 1)] = 0;
        memcpy(&raw[(size_t)y * (width * 3 + 1) + 1],
               rgb + (size_t)y * width * 3, (size_t)width * 3);
    }
    size_t bound = pc_png_compress_bound(raw.size());
    std::vector<uint8_t> comp(bound);
    if (pc_png_compress(comp.data(), &bound, raw.data(), raw.size()) != 0) {
        fclose(f);
        return false;
    }
    chunk("IDAT", comp.data(), bound);
    chunk("IEND", nullptr, 0);
    fclose(f);
    return true;
}

/* Guest-physical base of the mirror. spDmaGbi: this must be the
 * KSEG0 window (VA 0x80000000, memfd offset = phys), NOT the KUSEG
 * window (VA 0x40000000, memfd offset = phys + 0x40000000). The two
 * windows are distinct cells in this port's guestmem, and everything
 * RT64 reads by physical offset -- sealed DL chunks and their vertex/
 * matrix buffers (KSEG0 heap, guest VAs 0x800xxxxx), the VI
 * framebuffer -- lives in the KSEG0 cells. With the KUSEG base RT64
 * read the zeroed alias cells (boot census: 454,656 submitted DL
 * words, every opcode byte 0). Main-segment static data (ucode
 * text/data at KUSEG VAs 0x400xxxxx) is alias-copied into the phys
 * window by the loader so phys-indexed reads see it (see
 * pc_loader.c spDmaGbi note). */
uint8_t *mirror_phys_base()
{
    return static_cast<uint8_t *>(pc_guest_ptr(0x80000000u));
}
} // namespace

int pc_gfx_init(void)
{
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        g_gfx_closing.store(false);
        g_submitted = 0;
        g_dl_walked = 0;
        g_dl_skipped_null_gbi = 0;
        reset_persistent_gfx_state_locked();
    }
#ifdef PC_PORT_RT64_OFFLINE
    /* rt64Offline: force a non-display SDL video driver BEFORE any SDL
     * video init (RT64's ApplicationWindow calls SDL_InitSubSystem).
     * "offscreen" was probe-verified 2026-12-12: windows exist but are
     * never mapped to a display, SDL_Vulkan_CreateSurface yields a
     * VK_EXT_headless_surface, and no DISPLAY/X connection is needed.
     * The dummy driver cannot create Vulkan windows (probe rc3).
     * Forcing (overwrite=1): an ambient SDL_VIDEODRIVER=x11 must never
     * put a frame on the user's screen in offline builds. */
    setenv("SDL_VIDEODRIVER", "offscreen", 1);
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    std::fprintf(stderr,
                 "[pc_gfx-offline] forced SDL_VIDEODRIVER=offscreen "
                 "(env + hint) before RT64 setup; DISPLAY=%s\n",
                 std::getenv("DISPLAY") ? std::getenv("DISPLAY") : "(unset)");
#endif
    RT64::Application::Core core{};
    uint8_t *base = mirror_phys_base();
    core.RDRAM = base; /* KSEG0 window: phys-offset cells (see mirror_phys_base) */
    core.DMEM = static_cast<uint8_t *>(pc_guest_ptr(0x44000000u)); // phys 0x04000000
    core.IMEM = static_cast<uint8_t *>(pc_guest_ptr(0x44100000u)); // phys 0x04100000
    // Phase 2a fix: register doors are guest VAs dereferenced directly
    // through the mirror (identity VA map), not offsets from phys base.
    core.MI_INTR_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA430000Cu));
    core.DPC_START_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4100000u));
    core.DPC_END_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4100004u));
    core.DPC_CURRENT_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4100008u));
    core.DPC_STATUS_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA410000Cu));
    core.DPC_CLOCK_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4100010u));
    core.DPC_BUFBUSY_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4100014u));
    core.DPC_PIPEBUSY_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4100018u));
    core.DPC_TMEM_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA410001Cu));
    core.VI_STATUS_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400000u));
    core.VI_ORIGIN_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400004u));
    core.VI_WIDTH_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400008u));
    core.VI_INTR_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA440000Cu));
    core.VI_V_CURRENT_LINE_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400010u));
    core.VI_TIMING_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400014u));
    core.VI_V_SYNC_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400018u));
    core.VI_H_SYNC_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA440001Cu));
    core.VI_LEAP_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400020u));
    core.VI_H_START_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400024u));
    core.VI_V_START_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400028u));
    core.VI_V_BURST_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA440002Cu));
    core.VI_X_SCALE_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400030u));
    core.VI_Y_SCALE_REG = static_cast<uint32_t *>(pc_guest_ptr(0xA4400034u));
    /* spDmaGbi: must be non-null. RT64 State asserts non-null and
     * Application::processDisplayLists unconditionally calls
     * state->spInterrupt() after every DL walk, which calls
     * checkInterrupts() -- a null pointer segfaults (PC=0) on the
     * first walked DL. The port has no host interrupt-delivery
     * callback (the boot poller synthesizes completions directly),
     * so a no-op is the faithful stand-in. */
    static void (*const noop_check_interrupts)() = []() {};
    core.checkInterrupts = noop_check_interrupts;

    RT64::ApplicationConfiguration appConfig{};
    appConfig.appId = "ijim_pc_port";
#ifdef PC_PORT_RT64_OFFLINE
    appConfig.developerMode = false; // no ImGui inspector in offline mode
    appConfig.offlineMode = true;    // headless swap chain + readback, no present
#else
#ifdef PC_PORT_INTERACTIVE
    // [ws2Window] RT64 inspector ON and SOLE ImGui-context owner: our
    // chrome draws inside Inspector::newFrame via
    // pc_interactive_draw_overlay() (rt64_ws2window.patch), on RT64's
    // state thread between NewFrame and Render. The old dual-context
    // design (chrome SDL_Renderer window + inspector Vulkan context,
    // process-global current-context slot stomped from two threads ->
    // SEGV-BT, PCINTERACTIVE_FINDINGS SS4.3) is retired: exactly one
    // window (RT64's), one context, one drawing thread.
    appConfig.developerMode = true;
#else
    appConfig.developerMode = true; // Phase 2a: enables RT64 ImGui inspector
#endif
#endif
    g_app = std::make_unique<RT64::Application>(core, appConfig);
#if defined(_WIN32) && defined(__MINGW32__)
    /* Linux-hosted MinGW cross-builds compile prebuilt DXIL libraries with
     * dxc-linux 1.8.0.4461, which cannot be linked at runtime by upstream
     * RT64's older dxcompiler.dll. Default to Vulkan (which uses RT64's
     * built-in re-spirv SPIR-V linker with zero DXC version coupling) unless
     * explicitly overridden via IJIM_RT64_API=d3d12. */
    {
        const char *api_env = std::getenv("IJIM_RT64_API");
        if (!api_env || std::strcmp(api_env, "d3d12") != 0) {
            g_app->appConfig.useConfigurationFile = false;
            g_app->userConfig.graphicsAPI = RT64::UserConfiguration::GraphicsAPI::Vulkan;
        }
    }
#endif
    auto res = g_app->setup(0);
    if (res != RT64::Application::SetupResult::Success) {
        std::fprintf(stderr,
                     "[pc_gfx] RT64 setup FAILED (result %d); refusing to "
                     "fall back to stub rendering\n",
                     static_cast<int>(res));
        g_app.reset();
        return -1;
    }
    std::fprintf(stderr, "[pc_gfx] RT64 backend initialised\n");
    if (g_app->appWindow && g_app->appWindow->sdlWindow) {
        SDL_SetWindowTitle(g_app->appWindow->sdlWindow, "Ziggurat64");
    }
#ifndef PC_PORT_RT64_OFFLINE
    // [60fps/120fps] Apply user physics/render FPS config (variable up to 120 FPS).
    pc_gfx_apply_fps_config(pc_physics_fps_mode(), pc_max_fps_cap());
    // [widescreen] Apply saved aspect ratio preference (0=4:3, 1=Expand, 2=16:9).
    pc_gfx_apply_widescreen_config(pc_config_get()->widescreen);
    // Phase 2a: bring up RT64's ImGui inspector (SDL3 platform backend +
    // Vulkan renderer); the IJIM overlay is drawn from
    // Inspector::newFrame (vendored patch, see FINDINGS). [ws2Window]
    // interactive builds take the same path: the inspector context is
    // the single shared chrome context (single-window merge).
    g_app->processDeveloperShortcut(RT64::Application::DeveloperShortcut::Inspector);
#else
    // [widescreen] Apply requested aspect ratio in offline captures too when set.
    if (pc_config_get()->widescreen != 0) {
        pc_gfx_apply_widescreen_config(pc_config_get()->widescreen);
    }
    {
        /* Offline window-absence proof: report the live SDL driver and
         * window geometry. Under the offscreen driver the window is an
         * SDL object only — nothing is mapped on any display. */
        int ww = 0, wh = 0;
        if (g_app->appWindow && g_app->appWindow->sdlWindow)
            SDL_GetWindowSize(g_app->appWindow->sdlWindow, &ww, &wh);
        std::fprintf(stderr,
                     "[pc_gfx-offline] live SDL video driver=%s "
                     "window=%dx%d swapchain=%ux%u (never mapped; "
                     "headless surface, presents disabled)\n",
                     SDL_GetCurrentVideoDriver(),
                     ww, wh,
                     g_app->swapChain ? g_app->swapChain->getWidth() : 0,
                     g_app->swapChain ? g_app->swapChain->getHeight() : 0);
    }
#endif
    // The offline smoke frame is opt-in. Its scratch framebuffer/DL at phys
    // 0x100000 (0x80100000) overlaps the live guest heap, so writing it by
    // default corrupts heap metadata and stalls later asset loads. Gate the
    // diagnostic behind IJIM_OFFLINE_SMOKE=1 so normal boot/capture runs stay
    // non-destructive.
    const bool offline_smoke = std::getenv("IJIM_OFFLINE_SMOKE") &&
                               std::getenv("IJIM_OFFLINE_SMOKE")[0] == '1';
    if (offline_smoke) {
        // Phase 2a smoke frame: sane VI registers + an ENDDL-only display
        // list at phys 0x100000 (the address main.c submits), so the smoke's
        // submission walks a valid empty DL and presents a clear frame.
        *core.VI_STATUS_REG = 0;
        *core.VI_ORIGIN_REG = SMOKE_FB_PHYS_ADDR;
        *core.VI_WIDTH_REG = 640u;
        *core.VI_V_SYNC_REG = 525u;
        *core.VI_X_SCALE_REG = VI_SCALE_1X_FX10;
        *core.VI_Y_SCALE_REG = VI_SCALE_1X_FX10;
        {
            uint32_t *dl = static_cast<uint32_t *>(pc_guest_ptr(SMOKE_FB_KSEG0_VA));
            dl[0] = GBI_F3DEX2_ENDDL_WORD;
            dl[1] = 0;
        }
    }
#ifdef PC_PORT_RT64_OFFLINE
    if (offline_smoke) {
        /* The shared init above leaves VI_STATUS=0 (BLANK) and zero
         * H/V regions, which RT64's VI::visible()/fbSize() reject.
         * Give the smoke VI a real 16bpp window: type=2 (16-bit),
         * hStart=100/hEnd=500, vStart=20/vEnd=500 (fbSize 640x240 at
         * 1.0 x/y scale; see rt64_vi.h bitfields). */
        *core.VI_STATUS_REG = VI_STATUS_TYPE_16BPP;
        *core.VI_H_START_REG = (100u << 16) | 500u;
        *core.VI_V_START_REG = (20u << 16) | 500u;
        /* Smoke-leg pattern: fill the 640x480x16bpp guest framebuffer at
         * phys 0x100000 with four solid quadrants + fine checkerboard so
         * an offline capture provably carries distinct colors through
         * the RT64 readback path (scratch-FB upload when no DL wrote a
         * framebuffer; see FINDINGS for the rasterization caveat). */
        uint16_t *fb = reinterpret_cast<uint16_t *>(pc_guest_ptr(SMOKE_FB_KSEG0_VA));
        for (int y = 0; y < 480; y++)
            for (int x = 0; x < 640; x++) {
                uint16_t v;
                if (y < 64 && x >= 256 && x < 384)
                    v = ((x + y) & 1) ? RGB5551_WHITE : RGB5551_BLACK;
                else if (y < 240)
                    v = (x < 320) ? RGB5551_RED : RGB5551_GREEN;
                else
                    v = (x < 320) ? RGB5551_BLUE : RGB5551_CYAN;
                fb[y * 640 + x] = (uint16_t)__builtin_bswap16(v);
            }
        std::fprintf(stderr,
                     "[pc_gfx-offline] smoke FB pattern written "
                     "(640x480x16bpp @phys 0x100000)\n");
        /* spDmaGbi rasterization proof (IJIM_SMOKE_RASTER=1): overwrite
         * the DL head (pattern fill clobbered the ENDDL above) with a
         * classic F3D+RDP sequence -- SETCIMG to the FB, SETFILLCOLOR
         * magenta, FILLRECT, FULLSYNC, ENDDL(F3D 0xB8). With
         * IJIM_FORCE_GBI=F3D the smoke submit walks it and the capture
         * must show a magenta rectangle that the scratch-FB quadrant
         * pattern does not contain; without a GBI the submit skips and
         * the capture shows pattern only. Decisive A/B for "DL walks
         * rasterize" vs "scratch upload only". */
        if (std::getenv("IJIM_SMOKE_RASTER") &&
            std::getenv("IJIM_SMOKE_RASTER")[0] == '1') {
            uint32_t *dl = static_cast<uint32_t *>(pc_guest_ptr(SMOKE_FB_KSEG0_VA));
            dl[0] = 0xFF000000u | (2u << 19) | 639u;  /* SETCIMG 16bpp w=640 */
            dl[1] = SMOKE_FB_PHYS_ADDR;                /* FB phys */
            dl[2] = 0xF7000000u;                       /* SETFILLCOLOR */
            dl[3] = 0xF83FF83Fu;                       /* magenta 5551 x2 */
            dl[4] = 0xF6000000u | (1920u << 12) | 1440u; /* FILLRECT lr */
            dl[5] = (640u << 12) | 480u;               /* FILLRECT ul */
            dl[6] = 0xE9000000u;                       /* FULLSYNC */
            dl[7] = 0;
            dl[8] = 0xB8000000u;                       /* ENDDL (F3D) */
            dl[9] = 0;
            std::fprintf(stderr,
                         "[pc_gfx-offline] synthetic raster DL written "
                         "(SETCIMG/SETFILLCOLOR/FILLRECT/FULLSYNC/ENDDL)\n");
        }
    }
    /* [pcPortPerf] Disable RT64's 1 kHz idle compute keepalive in offline mode
     * (prevents RT64 Idle thread from contending on WorkloadQueue::workerMutex). */
    g_app->userConfig.idleWorkActive = false;
    g_app->updateUserConfig(false);
    g_vi_seen_n = 0;
    g_vi_last_mode_w = g_vi_last_mode_s = g_vi_last_mode_h = g_vi_last_mode_v = 0;
#endif
    return 0;
}

/* nabooTexload: common submit body factored out of pc_gfx_submit_dl
 * (census_words = the mirror words; memory_base/start_off = RT64's
 * processDisplayLists addressing; dram_phys = log tag). Behavior is
 * byte-identical to the pre-refactor submit (fix7 leg: 364 submits,
 * captures match the titleRaster baseline family). */
static std::atomic<int> g_widescreen_mode{0};
static std::atomic<float> g_widescreen_aspect_scale{1.0f};

static void refresh_widescreen_aspect_scale_locked()
{
    const int mode = g_widescreen_mode.load(std::memory_order_relaxed);
    float scale = 1.0f;
    if (mode == 2) {
        scale = (16.0f / 9.0f) / (4.0f / 3.0f);
    } else if (mode == 1) {
        float winAspect = 16.0f / 9.0f;
        if (g_app && g_app->swapChain && g_app->swapChain->getWidth() > 0 && g_app->swapChain->getHeight() > 0) {
            winAspect = float(g_app->swapChain->getWidth()) / float(g_app->swapChain->getHeight());
        } else if (g_app && g_app->appWindow && g_app->appWindow->sdlWindow) {
            int ww = 0, wh = 0;
            SDL_GetWindowSize(g_app->appWindow->sdlWindow, &ww, &wh);
            if (ww > 0 && wh > 0) {
                winAspect = float(ww) / float(wh);
            }
        }
        scale = winAspect / (4.0f / 3.0f);
        if (scale < 1.0f) {
            scale = 1.0f;
        }
        if (scale > 3.0f) {
            scale = 3.0f;
        }
    }
    g_widescreen_aspect_scale.store(scale, std::memory_order_relaxed);
}

static void submit_span(const uint32_t *census_words, uint8_t *memory_base,
                        uint32_t start_off, uint32_t dram_phys, size_t dram_len)
{
    if (g_gfx_closing.load())
        return;
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app)
        return;
    refresh_widescreen_aspect_scale_locked();
    g_submitted++;
    /* spDmaGbi evidence (IJIM_DL_CENSUS=1): opcode histogram over
     * submitted DL words (native mirror loads, same read RT64 does).
     * Used to identify the guest DL dialect when the ucode hash is
     * not in RT64's DB and a GBI must be force-selected. */
    static const bool s_dl_census =
        std::getenv("IJIM_DL_CENSUS") && std::getenv("IJIM_DL_CENSUS")[0] == '1';
    if (s_dl_census) {
        static unsigned opc[512];
        static unsigned words;
        const uint32_t *p = census_words;
        if (g_submitted <= 3) {
            std::fprintf(stderr, "[pc_gfx-census] submit #%u phys=0x%x len=0x%zx first words:", g_submitted, dram_phys, dram_len);
            for (size_t i = 0; i + 8 <= dram_len && i < 64; i += 4)
                std::fprintf(stderr, " %08x", p[i / 4]);
            std::fprintf(stderr, "\n");
        }
        for (size_t i = 0; i + 8 <= dram_len; i += 8) {
            uint32_t w0 = p[i / 4];
            opc[(w0 >> 24) & 0xFF]++;
            opc[((w0 & 0xFF) | 0x100)]++; /* BE-byte-order hypothesis */
            words++;
            /* nabooGbi: MOVEWORD (0xBC) low24 offset histogram + B5/E4
             * operand samples (Naboo handler semantics evidence). */
            if ((w0 >> 24) == 0xBC) {
                static std::unordered_map<uint32_t, unsigned> mw;
                unsigned c = ++mw[w0 & 0xFFFFFFu];
                if (c == 1 && mw.size() <= 64)
                    std::fprintf(stderr, "[naboo] MOVEWORD new offset 0x%06x w1=0x%08x (submit #%u)\n",
                                 w0 & 0xFFFFFFu, p[i / 4 + 1], g_submitted);
                if (g_submitted % 100 == 0 && i + 8 >= dram_len) {
                    std::fprintf(stderr, "[naboo] MOVEWORD offsets after %u submits:", g_submitted);
                    for (auto &kv : mw)
                        std::fprintf(stderr, " %03x:%u", kv.first, kv.second);
                    std::fprintf(stderr, "\n");
                }
            }
            /* [IJIM_TEXDIAG nabooTexload] follow BC->0x58C pendingCall
             * subDLs (the texrect texture-setup streams): histogram +
             * dump first pairs per distinct target. */
            if (std::getenv("IJIM_TEXDIAG") && std::getenv("IJIM_TEXDIAG")[0] == '1' &&
                (w0 >> 24) == 0xBC && (w0 & 0xFFFu) == 0x58Cu) {
                static std::unordered_map<uint32_t, unsigned> subseen;
                static unsigned subhist[256];
                static unsigned nsubdump;
                uint32_t tgt = p[i / 4 + 1];
                unsigned c = ++subseen[tgt];
                uint32_t hva = (tgt >= 0x80000000u) ? tgt : 0x80000000u + (tgt & 0x1FFFFFFFu);
                const uint32_t *q = reinterpret_cast<const uint32_t *>(
                    pc_guest_cptr(hva));
                if (c == 1 && nsubdump < 12) {
                    nsubdump++;
                    std::fprintf(stderr, "[texdiag-sub] pendingCall=0x%08x pairs:", tgt);
                    for (int k = 0; k < 20; k++)
                        std::fprintf(stderr, " %08x/%08x", q[2 * k], q[2 * k + 1]);
                    std::fprintf(stderr, "\n");
                }
                for (int k = 0; k < 512; k++) {
                    subhist[(q[2 * k] >> 24) & 0xFF]++;
                    if (q[2 * k] == 0xB8000000u) {
                        break;
                    }
                }
                if (g_submitted % 100 == 0 && i + 8 >= dram_len) {
                    std::fprintf(stderr, "[texdiag-sub] after %u submits distinct=%zu subhist:", g_submitted, subseen.size());
                    for (int o = 0; o < 256; o++)
                        if (subhist[o]) {
                            std::fprintf(stderr, " %02x:%u", o, subhist[o]);
                        }
                    std::fprintf(stderr, "\n");
                }
            }
            /* [IJIM_TEXDIAG] 06 DL-call targets outside the span. */
            if (std::getenv("IJIM_TEXDIAG") && std::getenv("IJIM_TEXDIAG")[0] == '1' &&
                (w0 >> 24) == 0x06) {
                static std::unordered_map<uint32_t, unsigned> dlseen;
                static unsigned dlhist[256];
                uint32_t tgt = p[i / 4 + 1];
                unsigned c = ++dlseen[tgt];
                uint32_t hva = (tgt >= 0x40000000u) ? tgt : 0x80000000u + (tgt & 0x1FFFFFFFu);
                const uint32_t *q = reinterpret_cast<const uint32_t *>(pc_guest_cptr(hva));
                if (c == 1) {
                    std::fprintf(stderr, "[texdiag-06] target=0x%08x hva=0x%08x pairs:", tgt, hva);
                    for (int k = 0; k < 12; k++)
                        std::fprintf(stderr, " %08x/%08x", q[2 * k], q[2 * k + 1]);
                    std::fprintf(stderr, "\n");
                }
                for (int k = 0; k < 512; k++) {
                    dlhist[(q[2 * k] >> 24) & 0xFF]++;
                    if (q[2 * k] == 0xB8000000u) {
                        break;
                    }
                }
                if (g_submitted % 100 == 0 && i + 8 >= dram_len) {
                    std::fprintf(stderr, "[texdiag-06] after %u submits distinct=%zu hist:", g_submitted, dlseen.size());
                    for (int o = 0; o < 256; o++)
                        if (dlhist[o]) {
                            std::fprintf(stderr, " %02x:%u", o, dlhist[o]);
                        }
                    std::fprintf(stderr, "\n");
                }
            }
            if (((w0 >> 24) == 0xB5 || (w0 >> 24) == 0xE4 || (w0 >> 24) == 0xE5 ||
                 (w0 >> 24) == 0x06 || (w0 >> 24) == 0xB8 || (w0 >> 24) == 0xBA ||
                 (w0 >> 24) == 0xBB || (w0 >> 24) == 0x01) ) {
                static unsigned nsamp_op[256];
                unsigned opc8 = (w0 >> 24) & 0xFF;
                if (nsamp_op[opc8] < 6 && i + 40 <= dram_len) {
                    nsamp_op[opc8]++;
                    std::fprintf(stderr, "[naboo] sample op=%02x w0=%08x w1=%08x next=%08x %08x %08x %08x (submit #%u)\n",
                                 (w0 >> 24) & 0xFF, w0, p[i / 4 + 1], p[i / 4 + 2], p[i / 4 + 3], p[i / 4 + 4], p[i / 4 + 5], g_submitted);
                }
            }
        }
        if (g_submitted % 100 == 0) {
            std::fprintf(stderr, "[pc_gfx-census] after %u submits (%u words):", g_submitted, words);
            for (int o = 0; o < 256; o++)
                if (opc[o])
                    std::fprintf(stderr, " %02x:%u", o, opc[o]);
            std::fprintf(stderr, " | lowbyte:");
            for (int o = 0x100; o < 0x200; o++)
                if (opc[o])
                    std::fprintf(stderr, " %02x:%u", o & 0xFF, opc[o]);
            std::fprintf(stderr, "\n");
        }
    }
    if (g_app) {
        // Phase 2b: walk the DL for real when a GBI can be selected from
        // the game's uploaded RSP ucode; otherwise skip loudly (the
        // Phase-2a null-hleGBI assert is never taken). IJIM_RT64_SUBMIT_DL=0
        // forces present-only for A/B evidence.
        static const bool force_present_only = []() {
            const char *e = std::getenv("IJIM_RT64_SUBMIT_DL");
            return e && e[0] == '0';
        }();
        if (!force_present_only && ensure_gbi()) {
            /* [rt64Render] Mirror runtime-mutated .main.bss graphics globals
             * (g_dl_viewport @0x40056bf0 16B, g_dl_rsp_param_vec3_s16 @0x400542b8 8B)
             * into the KSEG0 phys window so RT64's RDRAM reads see live guest writes. */
            memcpy(pc_guest_ptr(0x80056bf0u), pc_guest_cptr(0x40056bf0u), 16);
            memcpy(pc_guest_ptr(0x800542b8u), pc_guest_cptr(0x400542b8u), 8);
            g_dl_walked++;
            if (g_dl_walked <= 5 || g_dl_walked % 100 == 0)
                std::fprintf(stderr,
                             "[pc_gfx] DL walk #%u phys=0x%x len=0x%zx gbi=%u\n",
                             g_dl_walked, dram_phys, dram_len,
                             (unsigned)g_app->interpreter->hleGBI->ucode);
            /* [doorStarve IJIM_DOOR_DIAG] walk-duration census: the
             * doorStarve anatomy needs max/mean walk ms vs the poller
             * 200us cadence. Env-gated, default off. */
            static const bool door_diag =
                std::getenv("IJIM_DOOR_DIAG") &&
                std::getenv("IJIM_DOOR_DIAG")[0] == '1';
            struct timespec t0{}, t1{};
            if (door_diag)
                clock_gettime(CLOCK_MONOTONIC, &t0);
            uint32_t end_off = (dram_len > 0) ? (start_off + (uint32_t)dram_len) : 0u;
#ifdef PC_PORT_RT64_OFFLINE
            maybe_sync_offline_vi();
#endif
            g_app->processDisplayLists(memory_base, start_off, end_off, true);
            if (door_diag) {
                clock_gettime(CLOCK_MONOTONIC, &t1);
                static unsigned dn, db0, db1, db2, db3;
                static double dsum, dmax;
                double ms = (t1.tv_sec - t0.tv_sec) * 1e3 +
                            (t1.tv_nsec - t0.tv_nsec) * 1e-6;
                dn++;
                dsum += ms;
                if (ms > dmax) {
                    dmax = ms;
                }
                if (ms < 1) {
                    db0++;
                } else if (ms < 5) {
                    db1++;
                }
                else if (ms < 20) db2++;
                else if (ms < 100) db3++;
                if ((dn % 100u) == 0)
                    std::fprintf(stderr,
                        "[door-diag] walks=%u mean=%.3fms max=%.3fms "
                        "hist(<1ms=%u 1-5=%u 5-20=%u 20-100=%u >100=%u) "
                        "last=%.3fms len=%zu submit#%u\n",
                        dn, dsum / dn, dmax, db0, db1, db2, db3,
                        dn - db0 - db1 - db2 - db3, ms, dram_len, g_submitted);
            }
        } else {
            if (++g_dl_skipped_null_gbi <= 5)
                std::fprintf(stderr,
                             "[pc_gfx] DL skip #%u: no GBI selected yet "
                             "(phys=0x%x len=0x%zx)\n",
                             g_dl_skipped_null_gbi, dram_phys, dram_len);
        }
        // updateScreen presents via the plume present queue; on this host
        // the picked Vulkan device (Mesa Dozen/dzn on the RTX 5090) aborts
        // in vkQueueSubmit (Invalid queue) — see FINDINGS seam list.
        // Gate behind env until plume queue-family selection is fixed.
        // Offline builds never take this path (captures drive updateScreen
        // themselves and the present thread copies instead of presenting).
#ifndef PC_PORT_RT64_OFFLINE
        {
            // [pcInteractive] windowed present gate: legacy IJIM_RT64_PRESENT=1
            // OR interactive mode arming IJIM_PCINTERACTIVE_PRESENT=1 (set by
            // pc_interactive_init; suppressed under the offscreen driver).
            const char *e = std::getenv("IJIM_RT64_PRESENT");
            bool present = e && e[0] == '1';
#ifdef PC_PORT_INTERACTIVE
            if (!present) {
                const char *ip = std::getenv("IJIM_PCINTERACTIVE_PRESENT");
                present = ip && ip[0] == '1';
            }
#endif
            if (present) {
                g_app->updateScreen();
            }
        }
#endif
    }
}

void pc_gfx_submit_dl(uint32_t dram_phys, size_t dram_len)
{
    const uint32_t *words = static_cast<const uint32_t *>(
        pc_guest_cptr(0x80000000u + (dram_phys & 0x1FFFFFFFu)));
    submit_span(words, mirror_phys_base(), dram_phys, dram_phys, dram_len);
}

unsigned pc_gfx_submitted_count(void)
{
    return g_submitted;
}

int pc_gfx_capture_png(const char *prefix, unsigned seq)
{
    if (g_gfx_closing.load() || !g_app || !prefix)
        return -1;
#ifdef PC_PORT_RT64_OFFLINE
    /* rt64Offline readback: drive one updateScreen, wait for the present
     * thread's offline copy of the final swap-chain image, convert
     * BGRA->RGB, census the content and write the PNG. No X11, no guest
     * VI mirror read, no present anywhere in this path. */
    {
        uint64_t before = 0;
        {
            std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
            if (g_gfx_closing.load() || !g_app)
                return -1;
            before = g_app->offlineCaptureSeq();
            g_app->requestOfflineCapture();
            g_app->updateScreen();
        }
        std::vector<uint8_t> bgra;
        uint32_t w = 0, h = 0;
        /* titleRaster: capture wait is env-tunable (default 15s). Under
         * workload flood the present thread can stall >15s; a shorter
         * bound keeps the 1s capture cadence honest instead of letting
         * one wait swallow a minute of guest time. */
        int captureTimeoutMs = 15000;
        if (const char *te = std::getenv("IJIM_CAPTURE_TIMEOUT_MS"))
            captureTimeoutMs = std::atoi(te);
        if (!g_app->waitOfflineCapture(before, bgra, w, h, captureTimeoutMs)) {
            std::fprintf(stderr,
                         "[pc_gfx-offline] capture seq=%u: no readback "
                         "within %dms (before=%llu)\n",
                         seq, captureTimeoutMs, (unsigned long long)before);
            return -1;
        }
        if (bgra.size() != (size_t)w * h * 4) {
            std::fprintf(stderr,
                         "[pc_gfx-offline] capture seq=%u: size mismatch "
                         "%zu vs %ux%u\n",
                         seq, bgra.size(), w, h);
            return -1;
        }
        /* [fbPresent] IJIM_FBRAW_DUMP=1: dump guest RAM at the VI
         * framebuffer (fbAddress = origin - width*pixelBytes) next to
         * the PNG, for offline stride-reinterpretation tests. */
        if (const char *fd = std::getenv("IJIM_FBRAW_DUMP"); fd && fd[0] == '1') {
            uint32_t viOrigin = *(const volatile uint32_t *)pc_guest_ptr(0xA4400004u);
            uint32_t viWidth = *(const volatile uint32_t *)pc_guest_ptr(0xA4400008u);
            uint32_t viStatus = *(const volatile uint32_t *)pc_guest_ptr(0xA4400000u);
            uint32_t pixBytes = ((viStatus & 3u) == 3u) ? 4u : 2u;
            uint32_t rowBytes = viWidth * pixBytes;
            if (viOrigin >= rowBytes && rowBytes > 0) {
                uint32_t fbAddr = viOrigin - rowBytes;
                const uint32_t dumpBytes = 0x80000u;
                char rpath[1024];
                snprintf(rpath, sizeof(rpath), "%s_%03u.rawfb", prefix, seq);
                FILE *rf = fopen(rpath, "wb");
                if (rf) {
                    const uint8_t *src = (const uint8_t *)pc_guest_cptr(0x80000000u + fbAddr);
                    fwrite(src, 1, dumpBytes, rf);
                    fclose(rf);
                }
                std::fprintf(stderr,
                             "[fbraw] seq=%u VI(origin=0x%08x width=%u status=0x%x) fbAddr=0x%x dump=%s (%u bytes)\n",
                             seq, viOrigin, viWidth, viStatus, fbAddr, rpath, dumpBytes);
            }
        }
        std::vector<uint8_t> rgb((size_t)w * h * 3);
        /* Fast generation-stamped open-addressed color census (replaces
         * 921,600 std::unordered_map inserts per capture while keeping exact
         * distinct_colors and dominant pixel counts). */
        struct ColorSlot {
            uint32_t key;
            uint32_t count;
            uint32_t gen;
        };
        static std::vector<ColorSlot> color_tab;
        static uint32_t color_gen = 0;
        if (color_tab.empty())
            color_tab.resize(1u << 18); /* 262,144 slots = 3 MiB */
        if (++color_gen == 0) {
            std::memset(color_tab.data(), 0, color_tab.size() * sizeof(ColorSlot));
            color_gen = 1;
        }
        size_t mask = color_tab.size() - 1;
        size_t distinct = 0;
        uint32_t dominant = 0, dominant_count = 0;
        const size_t npix = (size_t)w * h;
        const uint8_t *src_bgra = bgra.data();
        uint8_t *dst_rgb = rgb.data();
        for (size_t i = 0; i < npix; i++) {
            uint8_t b = src_bgra[i * 4 + 0];
            uint8_t g = src_bgra[i * 4 + 1];
            uint8_t r = src_bgra[i * 4 + 2];
            dst_rgb[i * 3 + 0] = r;
            dst_rgb[i * 3 + 1] = g;
            dst_rgb[i * 3 + 2] = b;
            uint32_t key = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
            if (distinct * 2 >= color_tab.size()) {
                std::vector<ColorSlot> grown(color_tab.size() * 2);
                size_t gmask = grown.size() - 1;
                for (const auto &s : color_tab) {
                    if (s.gen != color_gen) {
                        continue;
                    }
                    size_t idx = ((size_t)s.key * 2654435761u) & gmask;
                    while (grown[idx].gen == color_gen)
                        idx = (idx + 1) & gmask;
                    grown[idx] = s;
                }
                color_tab.swap(grown);
                mask = gmask;
            }
            size_t idx = ((size_t)key * 2654435761u) & mask;
            while (color_tab[idx].gen == color_gen && color_tab[idx].key != key)
                idx = (idx + 1) & mask;
            if (color_tab[idx].gen != color_gen) {
                color_tab[idx].key = key;
                color_tab[idx].count = 1;
                color_tab[idx].gen = color_gen;
                distinct++;
                if (1 > dominant_count) {
                    dominant_count = 1;
                    dominant = key;
                }
            } else {
                uint32_t c = ++color_tab[idx].count;
                if (c > dominant_count) {
                    dominant_count = c;
                    dominant = key;
                }
            }
        }
        char path[1024];
        snprintf(path, sizeof(path), "%s_%03u.png", prefix, seq);
        bool ok = write_png(path, rgb.data(), (int)w, (int)h);
        std::fprintf(stderr,
                     "[pc_gfx-offline] capture seq=%u %s %ux%u -> %s "
                     "distinct_colors=%zu dominant=0x%06x (%.2f%%) "
                     "submitted=%u walked=%u VI(origin=0x%08x width=%u status=0x%x)\n",
                     seq, ok ? "OK" : "FAIL", w, h, path,
                     distinct, dominant,
                     100.0 * (double)dominant_count / ((double)w * h),
                     g_submitted, g_dl_walked,
                     *(const volatile uint32_t *)pc_guest_ptr(0xA4400004u),
                     *(const volatile uint32_t *)pc_guest_ptr(0xA4400008u),
                     *(const volatile uint32_t *)pc_guest_ptr(0xA4400000u));
        return ok ? 0 : -1;
    }
#endif
    // Phase 2b present seam test: updateScreen drives plume's present
    // queue (Phase 2a abort: vkQueueSubmit Invalid queue on dzn).
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        if (g_gfx_closing.load() || !g_app)
            return -1;
        g_app->updateScreen();
    }

#ifdef _WIN32
    /* [pcWinDeploy] The X11 root-window grab below has no Windows
     * analogue in this build (no BitBlt capture seam exists yet).
     * Fail loudly rather than fabricate a capture; the offline RT64
     * readback path above is the Windows capture route (R-W5). */
    std::fprintf(stderr, "[pc_gfx] capture: X11 grab unavailable on "
                         "WIN32 (use the RT64 offline readback capture)\n");
    return -1;
#else
    Display *dpy = XOpenDisplay(nullptr);
    if (!dpy)
        return -1;
    // Tolerate X errors (BadMatch on some servers) instead of exiting.
    XSetErrorHandler([](Display *, XErrorEvent *) -> int { return 0; });
    Window root = DefaultRootWindow(dpy);
    // Prefer the largest top-level window (the SDL/RT64 window); fall
    // back to a root grab with a depth-correct plane mask.
    Window grab_win = root;
    int gx = 0, gy = 0;
    unsigned gw = (unsigned)DisplayWidth(dpy, 0),
             gh = (unsigned)DisplayHeight(dpy, 0);
    Window rret, pret;
    Window *children = nullptr;
    unsigned nchild = 0;
    if (XQueryTree(dpy, root, &rret, &pret, &children, &nchild) && children) {
        long best_area = 0;
        for (unsigned i = 0; i < nchild; i++) {
            Window w = children[i];
            XWindowAttributes attr;
            if (!XGetWindowAttributes(dpy, w, &attr) || attr.width < 50 ||
                attr.height < 50 || attr.map_state != IsViewable)
                continue;
            // Prefer RT64's SDL window (title "RT64", set in
            // rt64_application.cpp setup); raise it above other apps.
            char *wname = nullptr;
            XFetchName(dpy, w, &wname);
            bool is_rt64 = wname && strcmp(wname, "RT64") == 0;
            if (wname)
                XFree(wname);
            long area = (long)attr.width * attr.height;
            if (is_rt64)
                best_area = LONG_MAX;
            if (area > best_area || is_rt64) {
                best_area = area;
                grab_win = w;
                gw = (unsigned)attr.width;
                gh = (unsigned)attr.height;
                gx = 0;
                gy = 0;
                XRaiseWindow(dpy, w);
            }
        }
        XFree(children);
        XSync(dpy, False);
    }
    unsigned long plane_mask =
        (DefaultDepthOfScreen(DefaultScreenOfDisplay(dpy)) >= 32)
            ? 0xffffffffUL
            : ((1UL << DefaultDepthOfScreen(DefaultScreenOfDisplay(dpy))) - 1);
    XImage *img = XGetImage(dpy, grab_win, gx, gy, gw, gh, plane_mask,
                            ZPixmap);
    if (!img && grab_win != root)
        img = XGetImage(dpy, root, 0, 0, (unsigned)DisplayWidth(dpy, 0),
                        (unsigned)DisplayHeight(dpy, 0), plane_mask, ZPixmap);
    XCloseDisplay(dpy);
    if (!img) {
        std::fprintf(stderr, "[pc_gfx] capture: XGetImage failed\n");
        return -1;
    }
    int w = img->width, h = img->height;
    std::vector<uint8_t> rgb((size_t)w * h * 3);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            unsigned long px = XGetPixel(img, x, y);
            uint8_t *o = &rgb[((size_t)y * w + x) * 3];
            o[0] = (uint8_t)(px >> 16);
            o[1] = (uint8_t)(px >> 8);
            o[2] = (uint8_t)px;
        }
    XDestroyImage(img);
    char path[1024];
    snprintf(path, sizeof(path), "%s_%03u.png", prefix, seq);
    bool ok = write_png(path, rgb.data(), w, h);
    std::fprintf(stderr, "[pc_gfx] capture %s -> %s\n", ok ? "OK" : "FAIL",
                 path);
    return ok ? 0 : -1;
#endif /* !_WIN32 (X11 capture) */
}

void pc_gfx_shutdown(void)
{
    g_gfx_closing.store(true);
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_app) {
        g_app->end(); // stop workers before destroying queues/device
        g_app.reset();
    }
    reset_persistent_gfx_state_locked();
}

void pc_gfx_reset_state(void)
{
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    reset_persistent_gfx_state_locked();
}

/* [ws2Window] Single-game-window seams. The SDL window object lives in
 * RT64::Application::appWindow; plume owns the Vulkan surface on it.
 * Fullscreen uses SDL3 desktop-fullscreen mode (borderless native
 * resolution; exclusive modes left to the platform default because
 * swapchain recreation under exclusive modes is unproven on this
 * host's dzn device). Called only from the interactive poll thread
 * (main/fiber), never from the render thread. Result is verified by
 * readback of SDL_WINDOW_FULLSCREEN and logged either way: under the
 * offscreen driver the flag may not stick, which the caller treats as
 * evidence, not success. */
int pc_gfx_set_fullscreen(int on)
{
    SDL_Window *win = nullptr;
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        if (g_gfx_closing.load() || !g_app || !g_app->appWindow)
            return -1;
        win = g_app->appWindow->sdlWindow;
    }
    if (!win) {
        std::fprintf(stderr, "[pc_gfx] set_fullscreen(%d) REFUSED: no RT64 window\n", on);
        return -1;
    }
    bool mode_ok = true;
    if (on) {
        /* nullptr mode = desktop fullscreen (SDL3 semantics). */
        mode_ok = SDL_SetWindowFullscreenMode(win, nullptr);
    }
    bool call_ok = SDL_SetWindowFullscreen(win, on != 0);
    Uint32 flags = SDL_GetWindowFlags(win);
    bool stuck = on ? (flags & SDL_WINDOW_FULLSCREEN) != 0
                    : (flags & SDL_WINDOW_FULLSCREEN) == 0;
    int w = 0, h = 0;
    SDL_GetWindowSize(win, &w, &h);
    std::fprintf(stderr,
                 "[pc_gfx] set_fullscreen(on=%d) mode=%d call=%d flags=0x%x "
                 "stuck=%d size=%dx%d driver=%s err=%s\n",
                 on, mode_ok ? 1 : 0, call_ok ? 1 : 0, flags, stuck ? 1 : 0,
                 w, h, SDL_GetCurrentVideoDriver(),
                 call_ok ? "" : SDL_GetError());
    return (call_ok && stuck) ? 0 : -1;
}

uint32_t pc_gfx_window_id(void)
{
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app || !g_app->appWindow ||
        !g_app->appWindow->sdlWindow)
        return 0;
    return (uint32_t)SDL_GetWindowID(g_app->appWindow->sdlWindow);
}

/* [ws5Pack] Host-window resize (config window_width/height or the
 * widescreen 16:9 preference). Guest VI geometry is untouched. */
int pc_gfx_set_window_size(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return -1;
    }
    SDL_Window *win = nullptr;
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        if (g_gfx_closing.load() || !g_app || !g_app->appWindow)
            return -1;
        win = g_app->appWindow->sdlWindow;
    }
    if (!win) {
        return -1;
    }
    bool ok = SDL_SetWindowSize(win, width, height);
    std::fprintf(stderr, "[pc_gfx] set_window_size(%dx%d) ok=%d err=%s\n",
                 width, height, ok ? 1 : 0, ok ? "" : SDL_GetError());
    return ok ? 0 : -1;
}

int pc_gfx_set_window_pos(int x, int y)
{
#ifdef PC_PORT_RT64_OFFLINE
    (void)x;
    (void)y;
    return 0;
#else
    if (x <= -16000 || y <= -16000 || x >= 32000 || y >= 32000) {
        return -1;
    }
    SDL_Window *win = nullptr;
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        if (g_gfx_closing.load() || !g_app || !g_app->appWindow) {
            return -1;
        }
        win = g_app->appWindow->sdlWindow;
    }
    if (!win) {
        return -1;
    }
    int ww = 640;
    int wh = 480;
    SDL_GetWindowSize(win, &ww, &wh);
    /* Verify the saved position lands visibly on a currently connected display
     * so unplugging a secondary monitor never strands the window off-screen. */
    int ndisp = 0;
    SDL_DisplayID *disps = SDL_GetDisplays(&ndisp);
    bool visible = false;
    if (disps && ndisp > 0) {
        for (int i = 0; i < ndisp; i++) {
            SDL_Rect b{};
            if (!SDL_GetDisplayUsableBounds(disps[i], &b)) {
                continue;
            }
            int ox0 = (x > b.x) ? x : b.x;
            int ox1 = (x + ww < b.x + b.w) ? (x + ww) : (b.x + b.w);
            if ((ox1 - ox0) >= 64 && y >= b.y - 8 && y < b.y + b.h - 32) {
                visible = true;
                break;
            }
        }
        SDL_free(disps);
    }
    if (!visible) {
        std::fprintf(stderr, "[pc_gfx] set_window_pos(%d,%d) skipped (off-screen on current displays)\n",
                     x, y);
        return -1;
    }
    bool ok = SDL_SetWindowPosition(win, x, y);
    std::fprintf(stderr, "[pc_gfx] set_window_pos(%d,%d) ok=%d err=%s\n",
                 x, y, ok ? 1 : 0, ok ? "" : SDL_GetError());
    return ok ? 0 : -1;
#endif
}

int pc_gfx_readback_fb_to_rdram(uint32_t fb_front_addr, uint32_t fb_back_addr, uint16_t width, uint16_t height)
{
    if (g_gfx_closing.load() || !fb_front_addr || width == 0 || height == 0) {
        return 0;
    }
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) {
        return 0;
    }
    const uint32_t fb_front_phys = fb_front_addr & PC_KSEG_PHYS_MASK;
    const uint32_t fb_back_phys = fb_back_addr ? (fb_back_addr & PC_KSEG_PHYS_MASK) : 0u;
    const uint64_t bytes = uint64_t(width) * uint64_t(height) * 2u;
    if (fb_front_phys >= PC_RDRAM_8MB_LIMIT || uint64_t(fb_front_phys) + bytes > PC_RDRAM_8MB_LIMIT)
        return 0;
    uint16_t *dst = static_cast<uint16_t *>(pc_guest_ptr(fb_front_addr));
    if (!dst) {
        return 0;
    }
    const bool ok = g_app->readbackFramebufferToRDRAM(fb_front_phys, fb_back_phys, width, height, dst);
    std::fprintf(stderr, "[pc_gfx] fb_readback_to_rdram front=0x%x back=0x%x %ux%u ok=%d\n",
                 fb_front_phys, fb_back_phys, (unsigned)width, (unsigned)height, ok ? 1 : 0);
    return ok ? 1 : 0;
}

void pc_gfx_set_game_refresh_rate(unsigned hz)
{
#ifndef PC_PORT_RT64_OFFLINE
    if (hz == 0) {
        return;
    }
    if (g_last_game_hz.load(std::memory_order_relaxed) == hz) {
        return;
    }
    if (g_gfx_closing.load()) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app || !g_app->state) {
        return;
    }
    g_app->state->setRefreshRate(static_cast<uint16_t>(hz));
    g_last_game_hz.store(hz, std::memory_order_relaxed);
    std::fprintf(stderr, "[pc_gfx] guest logical refresh rate -> %u Hz\n", hz);
#else
    (void)hz;
#endif
}

void pc_gfx_apply_fps_config(int physics_fps, int max_fps)
{
#ifndef PC_PORT_RT64_OFFLINE
    if (g_gfx_closing.load()) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) {
        return;
    }
    if (physics_fps <= 30) {
        physics_fps = 30;
    }
    else {
        physics_fps = 60;
    }
    if (max_fps < 30) {
        max_fps = 30;
    }
    if (max_fps > 120) {
        max_fps = 120;
    }
    if (max_fps <= physics_fps) {
        g_app->userConfig.refreshRate = RT64::UserConfiguration::RefreshRate::Original;
        g_app->userConfig.refreshRateTarget = max_fps;
    } else {
        g_app->userConfig.refreshRate = RT64::UserConfiguration::RefreshRate::Manual;
        g_app->userConfig.refreshRateTarget = max_fps;
    }
    g_app->updateUserConfig(false);
    std::fprintf(stderr, "[pc_gfx] fps config: physics=%d max_fps=%d mode=%s target=%d display=%uHz\n",
                 physics_fps, max_fps,
                 (g_app->userConfig.refreshRate == RT64::UserConfiguration::RefreshRate::Manual) ? "Manual" : "Original",
                 g_app->userConfig.refreshRateTarget,
                 g_app->detectedRefreshRate());
#else
    (void)physics_fps;
    (void)max_fps;
#endif
}

void pc_gfx_apply_widescreen_config(int mode)
{
    if (mode < 0) {
        mode = 0;
    }
    if (mode > 2) {
        mode = 2;
    }
    g_widescreen_mode.store(mode, std::memory_order_relaxed);
    if (g_gfx_closing.load()) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) {
        return;
    }
    if (mode == 1) {
        g_app->userConfig.aspectRatio = RT64::UserConfiguration::AspectRatio::Expand;
        g_app->userConfig.extAspectRatio = RT64::UserConfiguration::AspectRatio::Expand;
    } else if (mode == 2) {
        g_app->userConfig.aspectRatio = RT64::UserConfiguration::AspectRatio::Manual;
        g_app->userConfig.aspectTarget = 16.0 / 9.0;
        g_app->userConfig.extAspectRatio = RT64::UserConfiguration::AspectRatio::Expand;
    } else {
        g_app->userConfig.aspectRatio = RT64::UserConfiguration::AspectRatio::Original;
        g_app->userConfig.extAspectRatio = RT64::UserConfiguration::AspectRatio::Original;
    }
    g_app->updateUserConfig(true);
    refresh_widescreen_aspect_scale_locked();
    std::fprintf(stderr, "[pc_gfx] widescreen config: mode=%d (%s) aspectScale=%.3f\n",
                 mode, mode == 1 ? "Expand" : (mode == 2 ? "16:9" : "4:3"),
                 g_widescreen_aspect_scale.load(std::memory_order_relaxed));
}

int pc_widescreen_enabled(void)
{
    return g_widescreen_mode.load(std::memory_order_relaxed) != 0 ? 1 : 0;
}

float pc_widescreen_aspect_scale(void)
{
    return g_widescreen_aspect_scale.load(std::memory_order_relaxed);
}

uint64_t pc_gfx_presented_count(void)
{
    if (g_gfx_closing.load()) {
        return 0ull;
    }
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) {
        return 0ull;
    }
    return g_app->presentedFrameCount();
}

unsigned pc_gfx_display_refresh_hz(void)
{
    if (g_gfx_closing.load()) {
        return 0u;
    }
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) {
        return 0u;
    }
    return g_app->detectedRefreshRate();
}

void pc_gfx_tag_matrix(uint32_t phys, uint32_t matrix_id)
{
    RT64::GBI_F5NABOO::setMatrixTag(phys, matrix_id);
}

uint32_t pc_gfx_set_camera_segment(uint32_t cam_id, const float *view16, const float *proj16)
{
    return RT64::GBI_F5NABOO::setCameraSegment(cam_id, view16, proj16);
}

void pc_gfx_tag_matrix_split(uint32_t phys, uint32_t matrix_id, uint32_t cam_slot,
                             const float *model16, int is_world_offset)
{
    RT64::GBI_F5NABOO::setMatrixSplit(phys, matrix_id, cam_slot, model16, is_world_offset != 0);
}

void pc_gfx_tag_texrect_stretch(uint32_t dl_phys, int mode)
{
    RT64::GBI_F5NABOO::setTexRectMode(dl_phys, (uint8_t)mode);
}

/* [ws2Window] Weak no-op for the inspector overlay callback: the
 * rt64_ws2window.patch calls this unconditionally from
 * Inspector::newFrame. The real body in pc_interactive.cpp
 * (interactive builds) is a STRONG definition and wins wherever
 * pc_interactive.o is pulled (pc_port_boot references its init/poll
 * seams, so it always is there); the weak body satisfies the
 * reference in every other link (offline, pc_port_smoke) regardless
 * of static-archive ordering. Non-GNU fallbacks keep the strong
 * definition in non-interactive builds only. */
#if defined(__GNUC__) || defined(__clang__)
extern "C" __attribute__((weak)) void pc_interactive_draw_overlay(void) {
}
extern "C" __attribute__((weak)) int pc_interactive_show_rt64_editor(void) {
    return 0;
}
extern "C" __attribute__((weak)) void pc_interactive_viewport_insets(float *top_px, float *bottom_px) {
    if (top_px) *top_px = 0.0f;
    if (bottom_px) *bottom_px = 0.0f;
}
#elif !defined(PC_PORT_INTERACTIVE)
extern "C" void pc_interactive_draw_overlay(void) {
}
extern "C" int pc_interactive_show_rt64_editor(void) {
    return 0;
}
extern "C" void pc_interactive_viewport_insets(float *top_px, float *bottom_px) {
    if (top_px) *top_px = 0.0f;
    if (bottom_px) *bottom_px = 0.0f;
}
#endif
