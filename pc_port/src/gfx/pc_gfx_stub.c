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


unsigned pc_gfx_submitted_count(void) { return g_submitted; }

/* [ws2Window] Stub has no window: fullscreen refused loudly by return
 * code (caller logs); window_id 0 = "no window". */
int pc_gfx_set_fullscreen(int on) { (void)on; return -1; }
uint32_t pc_gfx_window_id(void) { return 0; }
int pc_gfx_set_window_size(int w, int h) { (void)w; (void)h; return -1; }
int pc_gfx_readback_fb_to_rdram(uint32_t fb_front_addr, uint32_t fb_back_addr, uint16_t w, uint16_t h) {
    (void)fb_front_addr; (void)fb_back_addr; (void)w; (void)h;
    return 0;
}
void pc_gfx_set_game_refresh_rate(unsigned hz) { (void)hz; }
void pc_gfx_apply_fps_config(int physics_fps, int max_fps) { (void)physics_fps; (void)max_fps; }
void pc_gfx_apply_widescreen_config(int mode) { (void)mode; }
int pc_widescreen_enabled(void) { return 0; }
float pc_widescreen_aspect_scale(void) { return 1.0f; }
uint64_t pc_gfx_presented_count(void) { return g_submitted; }
unsigned pc_gfx_display_refresh_hz(void) { return 0; }
void pc_gfx_tag_matrix(uint32_t phys, uint32_t matrix_id) { (void)phys; (void)matrix_id; }
uint32_t pc_gfx_set_camera_segment(uint32_t cam_id, const float *view16, const float *proj16) {
    (void)cam_id; (void)view16; (void)proj16;
    return 0u;
}
void pc_gfx_tag_matrix_split(uint32_t phys, uint32_t matrix_id, uint32_t cam_slot,
                             const float *model16, int is_world_offset) {
    (void)phys; (void)matrix_id; (void)cam_slot; (void)model16; (void)is_world_offset;
}
void pc_gfx_tag_texrect_stretch(uint32_t dl_phys, int stretch) {
    (void)dl_phys; (void)stretch;
}

void pc_gfx_shutdown(void) {}

/* ---- PNG writer (stored DEFLATE blocks; no zlib link needed) ---- */
static uint32_t png_crc32(const unsigned char *p, size_t n)
{
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; i++) {
        c ^= p[i];
        for (int k = 0; k < 8; k++)
            c = (c >> 1) ^ (0xEDB88320u & (uint32_t)-(int)(c & 1));
    }
    return c ^ 0xFFFFFFFFu;
}

static void put_be32(unsigned char *p, uint32_t v)
{
    p[0] = (v >> 24) & 0xFF; p[1] = (v >> 16) & 0xFF;
    p[2] = (v >> 8) & 0xFF;  p[3] = v & 0xFF;
}

static int write_png_rgb565(const char *path, const unsigned char *fb,
                            unsigned w, unsigned h, unsigned pitch_bytes)
{
    FILE *f = fopen(path, "wb");
    if (!f)
        return -1;
    static const unsigned char sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    fwrite(sig, 1, 8, f);
    /* Raw image: each scanline = filter byte 0 + RGB888 pixels. */
    size_t raw_stride = 1 + (size_t)w * 3;
    size_t raw_len = raw_stride * h;
    unsigned char *raw = malloc(raw_len);
    unsigned char *zbuf = malloc(raw_len + 11 + 5 * (raw_len / 65535 + 1));
    if (!raw || !zbuf) {
        free(raw); free(zbuf); fclose(f);
        return -1;
    }
    for (unsigned y = 0; y < h; y++) {
        unsigned char *dst = raw + y * raw_stride;
        const unsigned char *src = fb + (size_t)y * pitch_bytes;
        dst[0] = 0;
        for (unsigned x = 0; x < w; x++) {
            uint32_t px = ((uint32_t)src[x * 2] << 8) | src[x * 2 + 1];
            /* fb is host-endian in the mirror: guest wrote u16
             * values host-wise; the 16bpp pixel is the host u16. */
            px = ((uint32_t)src[x * 2 + 1] << 8) | src[x * 2];
            unsigned r = (px >> 11) & 0x1F, g = (px >> 5) & 0x3F, b = px & 0x1F;
            dst[1 + x * 3 + 0] = (r << 3) | (r >> 2);
            dst[1 + x * 3 + 1] = (g << 2) | (g >> 4);
            dst[1 + x * 3 + 2] = (b << 3) | (b >> 2);
        }
    }
    /* zlib stream: header 0x7801, stored blocks, Adler32. */
    size_t zo = 0;
    zbuf[zo++] = 0x78; zbuf[zo++] = 0x01;
    size_t off = 0;
    while (off < raw_len) {
        size_t blk = raw_len - off;
        if (blk > 65535)
            blk = 65535;
        int last = (off + blk == raw_len);
        zbuf[zo++] = last ? 1 : 0;
        zbuf[zo++] = blk & 0xFF; zbuf[zo++] = (blk >> 8) & 0xFF;
        zbuf[zo++] = (~blk) & 0xFF; zbuf[zo++] = ((~blk) >> 8) & 0xFF;
        memcpy(zbuf + zo, raw + off, blk);
        zo += blk;
        off += blk;
    }
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < raw_len; i++) {
        a = (a + raw[i]) % 65521;
        b = (b + a) % 65521;
    }
    uint32_t adler = (b << 16) | a;
    zbuf[zo++] = (adler >> 24) & 0xFF; zbuf[zo++] = (adler >> 16) & 0xFF;
    zbuf[zo++] = (adler >> 8) & 0xFF;  zbuf[zo++] = adler & 0xFF;

    unsigned char hdr[25];
    memcpy(hdr, "IHDR", 4);
    put_be32(hdr + 4, w);
    put_be32(hdr + 8, h);
    hdr[12] = 8;  /* bit depth */
    hdr[13] = 2;  /* truecolor RGB */
    hdr[14] = 0; hdr[15] = 0; hdr[16] = 0;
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
        uint32_t c = 0xFFFFFFFFu;
        const unsigned char *chunks[2] = {(const unsigned char *)"IDAT", zbuf};
        size_t lens[2] = {4, zo};
        for (int ci = 0; ci < 2; ci++)
            for (size_t i = 0; i < lens[ci]; i++) {
                c ^= chunks[ci][i];
                for (int k = 0; k < 8; k++)
                    c = (c >> 1) ^ (0xEDB88320u & (uint32_t)-(int)(c & 1));
            }
        put_be32(sz, c ^ 0xFFFFFFFFu);
        fwrite(sz, 1, 4, f);
    }
    put_be32(sz, 0);
    fwrite(sz, 1, 4, f);
    fwrite("IEND", 1, 4, f);
    put_be32(sz, png_crc32((const unsigned char *)"IEND", 4));
    fwrite(sz, 1, 4, f);
    free(raw); free(zbuf);
    fclose(f);
    return 0;
}

int pc_gfx_capture_png(const char *prefix, unsigned seq)
{
    volatile uint32_t *vi_origin =
        (volatile uint32_t *)(uintptr_t)0xA4400004u;
    volatile uint32_t *vi_width =
        (volatile uint32_t *)(uintptr_t)0xA4400008u;
    uint32_t origin = *vi_origin & 0x1FFFFFFFu;
    uint32_t width_reg = *vi_width;
    if (!prefix || origin == 0 || width_reg == 0 || width_reg > 4096)
        return -1;
    /* comRegs.width is the pixel pitch (libultra VI_WIDTH reg);
     * framebuffers are 16bpp in this game (fb_mode_cursor_reserve
     * sizes w*h*2). Height: 640-wide mode is 480p, else 240p. */
    unsigned w = width_reg;
    unsigned h = (w >= 640) ? 480 : 240;
    unsigned pitch = w * 2;
    if ((uint64_t)origin + (uint64_t)pitch * h > 0x2000000ull &&
        origin > 0x800000u)
        return -1;
    const unsigned char *fb =
        (const unsigned char *)(uintptr_t)(0x80000000u + origin);
    char path[1024];
    snprintf(path, sizeof(path), "%s_%03u.png", prefix, seq);
    int rc = write_png_rgb565(path, fb, w, h, pitch);
    if (rc == 0)
        fprintf(stderr,
                "[pc_gfx] STUB FB CAPTURE %s origin=0x%08x w=%u h=%u pitch=%u submits=%u\n",
                path, origin, w, h, pitch, g_submitted);
    return rc;
}
