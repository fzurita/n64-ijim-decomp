/* pc_gfx_stub.c — placeholder graphics surface until RT64 is wired
 * (PC_PORT_RT64=ON). Counts submitted display lists so bring-up logs show
 * the HLE submission path firing; renders nothing itself.
 *
 * [pcPortPhase2n] pc_gfx_capture_png now dumps the presented guest VI
 * framebuffer (fieldcap-style readback): VI_ORIGIN/VI_WIDTH mirror
 * cells (0xA4400004/0xA4400008, written by fb_vi_flip_latch =
 * __osViSwapContext from comRegs.width) select the scanout buffer in
 * guest RAM; pixels are RGB565-ish 16bpp in the mirror and are
 * expanded to RGB888 PNG (stored-deflate, no zlib dependency).
 * HONEST LIMIT: the stub executes no RDP, so the framebuffer holds
 * only guest-CPU writes (mode clears); DL-drawn pixels require the
 * RT64 backend. The dump still proves scanout/origin cycling and
 * buffer contents bit-exactly. */
#include "pc_gfx.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VI_ORIGIN_REG_VA     0xA4400004u
#define VI_WIDTH_REG_VA      0xA4400008u
#define PC_KSEG0_BASE_VA     0x80000000u
#define PC_KSEG_PHYS_MASK    0x1FFFFFFFu
#define PC_RDRAM_8MB_LIMIT   0x00800000u
#define PC_FB_SCAN_LIMIT     0x02000000ull
#define PNG_CRC32_INIT       0xFFFFFFFFu
#define PNG_CRC32_POLY       0xEDB88320u
#define PNG_ADLER32_MOD      65521u
#define PNG_ZLIB_MAX_BLOCK   65535u
#define PNG_ZLIB_HEADER_CMF  0x78u
#define PNG_ZLIB_HEADER_FLG  0x01u
#define RGB565_RB_MASK       0x1Fu
#define RGB565_G_MASK        0x3Fu
#define U8_MASK              0xFFu

static unsigned g_submitted;

int pc_gfx_init(void)
{
    fprintf(stderr, "[pc_gfx] STUB backend (RT64 not wired; PC_PORT_RT64=OFF)\n");
    return 0;
}

void pc_gfx_submit_dl(uint32_t dram_phys, size_t dram_len)
{
    (void)dram_phys;
    (void)dram_len;
    g_submitted++;
}


unsigned pc_gfx_submitted_count(void) {
    return g_submitted;
}

/* [ws2Window] Stub has no window: fullscreen refused loudly by return
 * code (caller logs); window_id 0 = "no window". */
int pc_gfx_set_fullscreen(int on) {
    (void)on;
    return -1;
}
uint32_t pc_gfx_window_id(void) {
    return 0;
}
int pc_gfx_set_window_size(int width, int height) {
    (void)width;
    (void)height;
    return -1;
}
int pc_gfx_set_window_pos(int x, int y) {
    (void)x;
    (void)y;
    return -1;
}
int pc_gfx_readback_fb_to_rdram(uint32_t fb_front_addr, uint32_t fb_back_addr, uint16_t width, uint16_t height) {
    (void)fb_front_addr;
    (void)fb_back_addr;
    (void)width;
    (void)height;
    return 0;
}
void pc_gfx_set_game_refresh_rate(unsigned hz) {
    (void)hz;
}
void pc_gfx_apply_fps_config(int physics_fps, int max_fps) {
    (void)physics_fps;
    (void)max_fps;
}
void pc_gfx_apply_widescreen_config(int mode) {
    (void)mode;
}
int pc_widescreen_enabled(void) {
    return 0;
}
float pc_widescreen_aspect_scale(void) {
    return 1.0f;
}
uint64_t pc_gfx_presented_count(void) {
    return g_submitted;
}
unsigned pc_gfx_display_refresh_hz(void) {
    return 0;
}
void pc_gfx_tag_matrix(uint32_t phys, uint32_t matrix_id) {
    (void)phys;
    (void)matrix_id;
}
uint32_t pc_gfx_set_camera_segment(uint32_t cam_id, const float *view16, const float *proj16) {
    (void)cam_id;
    (void)view16;
    (void)proj16;
    return 0u;
}
void pc_gfx_tag_matrix_split(uint32_t phys, uint32_t matrix_id, uint32_t cam_slot,
                             const float *model16, int is_world_offset) {
    (void)phys;
    (void)matrix_id;
    (void)cam_slot;
    (void)model16;
    (void)is_world_offset;
}
void pc_gfx_tag_texrect_stretch(uint32_t dl_phys, int mode) {
    (void)dl_phys;
    (void)mode;
}

void pc_gfx_shutdown(void) {
}

void pc_gfx_reset_state(void) {
}

/* ---- PNG writer (stored DEFLATE blocks; no zlib link needed) ---- */
static uint32_t png_crc32(const unsigned char *data, size_t len)
{
    uint32_t c = PNG_CRC32_INIT;
    for (size_t i = 0; i < len; i++) {
        c ^= data[i];
        for (int k = 0; k < 8; k++)
            c = (c >> 1) ^ (PNG_CRC32_POLY & (uint32_t)-(int)(c & 1u));
    }
    return c ^ PNG_CRC32_INIT;
}

static void put_be32(unsigned char *dst, uint32_t val)
{
    dst[0] = (val >> 24) & U8_MASK;
    dst[1] = (val >> 16) & U8_MASK;
    dst[2] = (val >> 8) & U8_MASK;
    dst[3] = val & U8_MASK;
}

static int write_png_rgb565(const char *path, const unsigned char *fb,
                            unsigned width, unsigned height, unsigned pitch_bytes)
{
    FILE *f = fopen(path, "wb");
    if (!f)
        return -1;
    static const unsigned char sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    fwrite(sig, 1, 8, f);
    /* Raw image: each scanline = filter byte 0 + RGB888 pixels. */
    size_t raw_stride = 1 + (size_t)width * 3;
    size_t raw_len = raw_stride * height;
    unsigned char *raw = malloc(raw_len);
    unsigned char *zbuf = malloc(raw_len + 11 + 5 * (raw_len / PNG_ZLIB_MAX_BLOCK + 1));
    if (!raw || !zbuf) {
        free(raw);
        free(zbuf);
        fclose(f);
        return -1;
    }
    for (unsigned y = 0; y < height; y++) {
        unsigned char *dst = raw + y * raw_stride;
        const unsigned char *src = fb + (size_t)y * pitch_bytes;
        dst[0] = 0;
        for (unsigned x = 0; x < width; x++) {
            /* fb is host-endian in the mirror: guest wrote u16
             * values host-wise; the 16bpp pixel is the host u16. */
            uint32_t px = ((uint32_t)src[x * 2 + 1] << 8) | src[x * 2];
            unsigned r = (px >> 11) & RGB565_RB_MASK;
            unsigned g = (px >> 5) & RGB565_G_MASK;
            unsigned b = px & RGB565_RB_MASK;
            dst[1 + x * 3 + 0] = (r << 3) | (r >> 2);
            dst[1 + x * 3 + 1] = (g << 2) | (g >> 4);
            dst[1 + x * 3 + 2] = (b << 3) | (b >> 2);
        }
    }
    /* zlib stream: header 0x7801, stored blocks, Adler32. */
    size_t zo = 0;
    zbuf[zo++] = PNG_ZLIB_HEADER_CMF;
    zbuf[zo++] = PNG_ZLIB_HEADER_FLG;
    size_t off = 0;
    while (off < raw_len) {
        size_t blk = raw_len - off;
        if (blk > PNG_ZLIB_MAX_BLOCK)
            blk = PNG_ZLIB_MAX_BLOCK;
        int last = (off + blk == raw_len);
        zbuf[zo++] = last ? 1 : 0;
        zbuf[zo++] = blk & U8_MASK;
        zbuf[zo++] = (blk >> 8) & U8_MASK;
        zbuf[zo++] = (~blk) & U8_MASK;
        zbuf[zo++] = ((~blk) >> 8) & U8_MASK;
        memcpy(zbuf + zo, raw + off, blk);
        zo += blk;
        off += blk;
    }
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < raw_len; i++) {
        a = (a + raw[i]) % PNG_ADLER32_MOD;
        b = (b + a) % PNG_ADLER32_MOD;
    }
    uint32_t adler = (b << 16) | a;
    zbuf[zo++] = (adler >> 24) & U8_MASK;
    zbuf[zo++] = (adler >> 16) & U8_MASK;
    zbuf[zo++] = (adler >> 8) & U8_MASK;
    zbuf[zo++] = adler & U8_MASK;

    unsigned char hdr[25];
    memcpy(hdr, "IHDR", 4);
    put_be32(hdr + 4, width);
    put_be32(hdr + 8, height);
    hdr[12] = 8;  /* bit depth */
    hdr[13] = 2;  /* truecolor RGB */
    hdr[14] = 0;
    hdr[15] = 0;
    hdr[16] = 0;
    unsigned char sz[4];
    put_be32(sz, 13);
    fwrite(sz, 1, 4, f);
    fwrite(hdr, 1, 17, f);
    put_be32(sz, png_crc32(hdr, 17));
    fwrite(sz, 1, 4, f);
    put_be32(sz, (uint32_t)zo);
    fwrite(sz, 1, 4, f);
    fwrite("IDAT", 1, 4, f);
    fwrite(zbuf, 1, zo, f);
    {
        /* CRC over "IDAT"+data: feed type then payload. */
        uint32_t c = PNG_CRC32_INIT;
        const unsigned char *chunks[2] = {(const unsigned char *)"IDAT", zbuf};
        size_t lens[2] = {4, zo};
        for (int ci = 0; ci < 2; ci++)
            for (size_t i = 0; i < lens[ci]; i++) {
                c ^= chunks[ci][i];
                for (int k = 0; k < 8; k++)
                    c = (c >> 1) ^ (PNG_CRC32_POLY & (uint32_t)-(int)(c & 1u));
            }
        put_be32(sz, c ^ PNG_CRC32_INIT);
        fwrite(sz, 1, 4, f);
    }
    put_be32(sz, 0);
    fwrite(sz, 1, 4, f);
    fwrite("IEND", 1, 4, f);
    put_be32(sz, png_crc32((const unsigned char *)"IEND", 4));
    fwrite(sz, 1, 4, f);
    free(raw);
    free(zbuf);
    fclose(f);
    return 0;
}

int pc_gfx_capture_png(const char *prefix, unsigned seq)
{
    volatile uint32_t *vi_origin =
        (volatile uint32_t *)(uintptr_t)VI_ORIGIN_REG_VA;
    volatile uint32_t *vi_width =
        (volatile uint32_t *)(uintptr_t)VI_WIDTH_REG_VA;
    uint32_t origin = *vi_origin & PC_KSEG_PHYS_MASK;
    uint32_t width_reg = *vi_width;
    if (!prefix || origin == 0 || width_reg == 0 || width_reg > 4096)
        return -1;
    /* comRegs.width is the pixel pitch (libultra VI_WIDTH reg);
     * framebuffers are 16bpp in this game (fb_mode_cursor_reserve
     * sizes w*h*2). Height: 640-wide mode is 480p, else 240p. */
    unsigned width = width_reg;
    unsigned height = (width >= 640) ? 480 : 240;
    unsigned pitch = width * 2;
    if ((uint64_t)origin + (uint64_t)pitch * height > PC_FB_SCAN_LIMIT &&
        origin > PC_RDRAM_8MB_LIMIT)
        return -1;
    const unsigned char *fb =
        (const unsigned char *)(uintptr_t)(PC_KSEG0_BASE_VA + origin);
    char path[1024];
    snprintf(path, sizeof(path), "%s_%03u.png", prefix, seq);
    int rc = write_png_rgb565(path, fb, width, height, pitch);
    if (rc == 0)
        fprintf(stderr,
                "[pc_gfx] STUB FB CAPTURE %s origin=0x%08x w=%u h=%u pitch=%u submits=%u\n",
                path, origin, width, height, pitch, g_submitted);
    return rc;
}
