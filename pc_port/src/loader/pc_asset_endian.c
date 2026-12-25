/* pc_asset_endian.c — Centralized, format-aware big-endian -> host-endian
 * asset-boundary converter for the native PC port.
 *
 * Architecture:
 *   - PI-DMA (boot_main.c) delivers raw big-endian ROM bytes verbatim, so
 *     zlib/inflate.c decompresses DEFLATE streams natively, libjpeg/f5jpeg.c
 *     decodes JPEG streams natively, and raw byte/texel/sample streams need
 *     zero per-function workarounds in make_compat_copies.py.
 *   - Structured binary assets are converted ONCE, cleanly, at the exact
 *     load boundary via GNU ld --wrap hooks:
 *       1. spawn_boot_asset_tasks           -> root DriveDirEntry[] table
 *       2. drive_dma_read_slot_request /
 *          drive_dma_remainder_chunk_pump   -> volume 8B hdr + DirNode[] TOC
 *       3. res_load_by_name                 -> named resources by format
 *       4. drive_ring_post_read             -> direct readers (txt_*, idx, ...)
 *       5. rom_block_read_wait              -> direct ROM block readers
 */
#define _GNU_SOURCE
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

/* ---------------- format enums & sentinel constants ---------------------- */

typedef enum PcSoundProjGroupType {
    PC_SPROJ_GROUP_SONG = 0,
    PC_SPROJ_GROUP_FX   = 1
} PcSoundProjGroupType;

#define PC_ASSET_END_U32           0xFFFFFFFFu
#define PC_ASSET_END_U16           0xFFFFu
#define PC_SEQ_PAT_LOOP            0xFFFEu
#define PC_SEQ_NOTE_END            0xFFu
#define PC_TEX_FMT_CI4             0u
#define PC_TEX_FLAG_COMPRESSED     0x0100u
#define PC_TEX_FLAG_HI_PAL_W0      0x0200u
#define PC_TEX_FLAG_HI_PAL_W1      0x0010u
#define PC_INST_FLAG_UV_PRESCALED  0x2000u
#define PC_INST_REC_STRIDE         0x28u
#define PC_JPEG_FMT_RGBA5551       2u
#define PC_OGEO_HDR_ENT_COUNT_MASK 0x3Fu
#define PC_OGEO_ENT_SKIP_FLAG      0x8000u

/* ---------------- scalar swap helpers ------------------------------------ */

static inline uint16_t rd16be(const uint8_t *src)
{
    return (uint16_t)(((uint16_t)src[0] << 8) | src[1]);
}

static inline uint32_t rd32be(const uint8_t *src)
{
    return ((uint32_t)src[0] << 24) | ((uint32_t)src[1] << 16) |
           ((uint32_t)src[2] << 8)  | (uint32_t)src[3];
}

static inline void swap16_at(uint8_t *base, size_t sz, size_t off)
{
    if (off + 2 > sz) {
        return;
    }
    uint16_t v;
    memcpy(&v, base + off, 2);
    v = __builtin_bswap16(v);
    memcpy(base + off, &v, 2);
}

static inline void swap32_at(uint8_t *base, size_t sz, size_t off)
{
    if (off + 4 > sz) {
        return;
    }
    uint32_t v;
    memcpy(&v, base + off, 4);
    v = __builtin_bswap32(v);
    memcpy(base + off, &v, 4);
}

static inline void swap16_span(uint8_t *base, size_t sz, size_t off, size_t count)
{
    for (size_t i = 0; i < count && off + (i + 1) * 2 <= sz; i++)
        swap16_at(base, sz, off + i * 2);
}

static inline void swap32_span(uint8_t *base, size_t sz, size_t off, size_t count)
{
    for (size_t i = 0; i < count && off + (i + 1) * 4 <= sz; i++)
        swap32_at(base, sz, off + i * 4);
}

static int trace_enabled(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("PC_ASSET_TRACE");
        v = (e && e[0] == '1') ? 1 : 0;
    }
    return v;
}

/* ---------------- guest mirror globals (from data_symbols.S) ------------- */

typedef struct {
    uint8_t  name[24];
    int32_t  entry_state_s32;
    uint32_t blob_off;
} pc_drive_dir_entry_t; /* sizeof == 0x20 */

typedef struct {
    int32_t  file_off;
    int32_t  raw_size;
    uint32_t stored_size;
    uint8_t  flags;
    uint8_t  pad_d;
    uint16_t size;
    uint8_t  name[16];
} pc_dir_node_t; /* sizeof == 0x20 */

typedef struct {
    uint8_t  mount_load_byte_f0;
    uint8_t  pad_1[0x1F];
    uint32_t image_buf;
    uint32_t blob_base;
    uint32_t node_count;
    uint16_t read_inhibit;
    uint8_t  active;
    uint8_t  pad_2f;
} pc_drive_slot_t; /* sizeof == 0x30 */

typedef struct {
    uint8_t  active;
    uint8_t  pad_1[3];
    uint32_t file;
    int32_t  slot_idx;
} pc_drive_handle_t; /* sizeof == 0x0C */

extern uint32_t         drive_dir_entry_count;
extern uint32_t         drive_dir_table_base;
extern uint32_t         drive_blob_data_base;
extern pc_drive_slot_t  drive_slot_entries[2];
extern pc_drive_handle_t drive_handle_table[16];
extern int32_t          drive_ring_active_slot;
extern uint8_t          drive_dir_seg_count[];
extern uint16_t         drive_xfer_str_count;
extern uint32_t         world_ptr;
extern uint8_t          g_hud_tex_decomp_scratch_buf;

extern int32_t drive_entry_stored_size(int32_t slot, const char *name);

/* Reconstruct full path (e.g. "level/l00/wrld" or "txt_frontend") from a
 * live drive handle by walking its DriveSlot TOC cleanly (lock-free, works
 * for both sync and async opens). */
/* [pcPortPerf] Per-fd cache keyed on (image_buf, file): eliminates O(idx)
 * DirNode tree scan on sequential reads from the same open ROM handle.
 * File-static so save-state restore can invalidate stale cached paths. */
static struct {
    uint32_t image_buf;
    uint32_t file;
    char path[96];
    uint8_t len;
} s_fd_cache[16];

static int fd_resolve_path(int32_t fd, char *out, size_t out_sz)
{
    if (fd < 0 || fd >= 16) {
        return 0;
    }
    const pc_drive_handle_t *h = &drive_handle_table[fd];
    if (!h->active || h->slot_idx < 0 || h->slot_idx >= 2) {
        return 0;
    }
    const pc_drive_slot_t *ds = &drive_slot_entries[h->slot_idx];
    if (!ds->active || !ds->image_buf || !h->file) {
        return 0;
    }
    if (h->file < ds->image_buf) {
        return 0;
    }
    if (s_fd_cache[fd].file == h->file && s_fd_cache[fd].image_buf == ds->image_buf &&
        s_fd_cache[fd].len > 0) {
        size_t n = s_fd_cache[fd].len;
        if (n >= out_sz) {
            n = out_sz - 1;
        }
        memcpy(out, s_fd_cache[fd].path, n);
        out[n] = '\0';
        return 1;
    }
    uint32_t idx = (h->file - ds->image_buf) / sizeof(pc_dir_node_t);
    if (idx >= ds->node_count) {
        return 0;
    }

    const pc_dir_node_t *nodes = (const pc_dir_node_t *)(uintptr_t)ds->image_buf;
    const char *parts[8];
    uint32_t end_stack[8];
    int depth = 0;

    for (uint32_t i = 0; i <= idx; i++) {
        while (depth > 0 && i >= end_stack[depth - 1])
            depth--;
        if (i == idx) {
            size_t pos = 0;
            for (int d = 0; d < depth; d++) {
                size_t n = strnlen(parts[d], 16);
                if (pos + n + 2 >= out_sz) {
                    break;
                }
                memcpy(out + pos, parts[d], n);
                pos += n;
                out[pos++] = '/';
            }
            size_t n = strnlen((const char *)nodes[i].name, 16);
            if (pos + n + 1 < out_sz) {
                memcpy(out + pos, nodes[i].name, n);
                pos += n;
            }
            out[pos] = '\0';
            if (pos > 0 && pos < sizeof(s_fd_cache[fd].path)) {
                s_fd_cache[fd].image_buf = ds->image_buf;
                s_fd_cache[fd].file = h->file;
                memcpy(s_fd_cache[fd].path, out, pos + 1);
                s_fd_cache[fd].len = (uint8_t)pos;
            }
            return 1;
        }
        if (nodes[i].flags & 0x80) {
            if (depth < 8) {
                parts[depth] = (const char *)nodes[i].name;
                end_stack[depth] = i + ((uint32_t)nodes[i].size >> 5);
                depth++;
            }
        }
    }
    return 0;
}

/* ---------------- 1. Root directory table & mounted TOC ------------------ */

extern void __real_spawn_boot_asset_tasks(void);
void __wrap_spawn_boot_asset_tasks(void)
{
    __real_spawn_boot_asset_tasks();
    if (drive_dir_table_base && drive_dir_entry_count > 0 &&
        drive_dir_entry_count <= 64) {
        uint8_t *base = (uint8_t *)(uintptr_t)drive_dir_table_base;
        size_t total = (size_t)drive_dir_entry_count * sizeof(pc_drive_dir_entry_t);
        for (uint32_t i = 0; i < drive_dir_entry_count; i++) {
            size_t off = (size_t)i * sizeof(pc_drive_dir_entry_t);
            swap32_at(base, total, off + 0x18); /* entry_state_s32 */
            swap32_at(base, total, off + 0x1C); /* blob_off */
        }
        if (trace_enabled())
            fprintf(stderr, "[pc_asset] root DriveDirEntry[%u] converted @0x%08x\n",
                    drive_dir_entry_count, drive_dir_table_base);
    }
}

typedef struct {
    uint32_t cart_addr;
    uint8_t *buf;
    uint32_t len;
} pc_dma_slot_rec_t;

static pc_dma_slot_rec_t g_dma_slots[8];
static pthread_mutex_t   g_dma_mu = PTHREAD_MUTEX_INITIALIZER;

extern int32_t __real_drive_dma_read_slot_request(uint32_t cart, uint8_t *buf, uint32_t len);
int32_t __wrap_drive_dma_read_slot_request(uint32_t cart, uint8_t *buf, uint32_t len)
{
    int32_t slot = __real_drive_dma_read_slot_request(cart, buf, len);
    if (slot >= 0 && slot < 8) {
        pthread_mutex_lock(&g_dma_mu);
        g_dma_slots[slot].cart_addr = cart;
        g_dma_slots[slot].buf       = buf;
        g_dma_slots[slot].len       = len;
        pthread_mutex_unlock(&g_dma_mu);
    }
    return slot;
}

extern void __real_drive_dma_remainder_chunk_pump(int32_t slot);
void __wrap_drive_dma_remainder_chunk_pump(int32_t slot)
{
    __real_drive_dma_remainder_chunk_pump(slot);
    if (slot < 0 || slot >= 8) {
        return;
    }

    pc_dma_slot_rec_t rec;
    pthread_mutex_lock(&g_dma_mu);
    rec = g_dma_slots[slot];
    g_dma_slots[slot].buf = NULL;
    pthread_mutex_unlock(&g_dma_mu);
    if (!rec.buf || rec.len == 0) {
        return;
    }

    /* Case A: 8-byte volume header read in drive_mount_load */
    if (rec.len == 8 && drive_dir_table_base && drive_dir_entry_count > 0) {
        const pc_drive_dir_entry_t *ents =
            (const pc_drive_dir_entry_t *)(uintptr_t)drive_dir_table_base;
        for (uint32_t i = 0; i < drive_dir_entry_count; i++) {
            if (rec.cart_addr == drive_blob_data_base + ents[i].blob_off) {
                swap32_span(rec.buf, 8, 0, 2);
                if (trace_enabled()) {
                    uint32_t d_off, d_sz;
                    memcpy(&d_off, rec.buf, 4);
                    memcpy(&d_sz,  rec.buf + 4, 4);
                    fprintf(stderr, "[pc_asset] volume hdr '%.*s' -> d_off=0x%x d_sz=0x%x\n",
                            24, ents[i].name, d_off, d_sz & 0x7FFFFFFFu);
                }
                return;
            }
        }
    }

    /* Case B: mounted volume TOC (DirNode[]) read in drive_mount_load */
    for (int s = 0; s < 2; s++) {
        if (drive_slot_entries[s].active &&
            drive_slot_entries[s].image_buf == (uint32_t)(uintptr_t)rec.buf &&
            drive_slot_entries[s].node_count * sizeof(pc_dir_node_t) == rec.len) {
            uint32_t n = drive_slot_entries[s].node_count;
            for (uint32_t i = 0; i < n; i++) {
                size_t off = (size_t)i * sizeof(pc_dir_node_t);
                swap32_at(rec.buf, rec.len, off + 0x00); /* file_off */
                swap32_at(rec.buf, rec.len, off + 0x04); /* raw_size */
                swap32_at(rec.buf, rec.len, off + 0x08); /* stored_size */
                /* +0x0C flags (u8), +0x0D pad_d (u8) raw */
                swap16_at(rec.buf, rec.len, off + 0x0E); /* size (u16) */
                /* +0x10..+0x1F name[16] raw */
            }
            if (trace_enabled())
                fprintf(stderr, "[pc_asset] TOC slot=%d DirNode[%u] converted @0x%08x\n",
                        s, n, drive_slot_entries[s].image_buf);
            return;
        }
    }
}

/* ---------------- 2. Format-specific asset converters -------------------- */

/* gamesave: PakCfg (32 B) */
static void swap_gamesave(uint8_t *buf, size_t sz)
{
    if (sz < 0x10) {
        return;
    }
    /* +0x00 u32 f0 ("NIJE" magic - check if byte or word),
     * +0x04 s32 eeprom_data_size, +0x08 u32 entry_data_size,
     * +0x0C u16 fc, +0x0E u16 entry_count */
    swap32_at(buf, sz, 0x00);
    swap32_at(buf, sz, 0x04);
    swap32_at(buf, sz, 0x08);
    swap16_at(buf, sz, 0x0C);
    swap16_at(buf, sz, 0x0E);
}

/* fonts/*: 256 x GlyphDesc (8 B: u16 offset, 6 x u8) + 10 B tail + raw pixels */
static void swap_font(uint8_t *buf, size_t sz)
{
    for (size_t i = 0; i < 256 && i * 8 + 2 <= sz; i++)
        swap16_at(buf, sz, i * 8);
}

/* backdrop/*: JPEG (FF D8) raw; non-JPEG = 16 B TextPageDim header + raw texels */
static void swap_backdrop(uint8_t *buf, size_t sz)
{
    if (sz >= 2 && buf[0] == 0xFF && buf[1] == 0xD8)
        return; /* JPEG: libjpeg/f5jpeg reads raw BE bytes natively */
    if (sz < 16)
        return;
    swap32_at(buf, sz, 0x00); /* flags */
    swap32_at(buf, sz, 0x04); /* unk / pad */
    swap16_at(buf, sz, 0x08); /* w */
    swap16_at(buf, sz, 0x0A); /* h */
    /* +0x0C..+0x0F: Rs3dTexRes color-key RGB bytes (c, d, e, f) — leave raw */
}

/* sound/sdir: SDIR_DATA[n] (28 B each) terminated by id == 0xFFFF */
static void swap_sound_sdir(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 2 <= sz) {
        uint16_t id = rd16be(buf + off);
        if (id == 0xFFFFu)
            break;
        if (off + 28 > sz)
            break;
        swap16_at(buf, sz, off + 0x00); /* id */
        swap16_at(buf, sz, off + 0x02); /* ref_cnt */
        swap32_at(buf, sz, off + 0x04); /* offset */
        swap32_at(buf, sz, off + 0x08); /* addr */
        swap32_at(buf, sz, off + 0x0C); /* header.info */
        swap32_at(buf, sz, off + 0x10); /* header.length */
        swap32_at(buf, sz, off + 0x14); /* header.loopOffset */
        swap32_at(buf, sz, off + 0x18); /* header.loopLength */
        off += 28;
    }
}

/* sound/pool: POOL_DATA header + macro/curve/keymap/layer MEM_DATA chains */
static void swap_sound_pool(uint8_t *buf, size_t sz)
{
    if (sz < 16) {
        return;
    }
    uint32_t macro_off  = rd32be(buf + 0x00);
    uint32_t curve_off  = rd32be(buf + 0x04);
    uint32_t keymap_off = rd32be(buf + 0x08);
    uint32_t layer_off  = rd32be(buf + 0x0C);
    swap32_span(buf, sz, 0, 4);

    /* 1. macro chain: MEM_DATA hdr (8 B) + MSTEP[] (u32 para[2]) */
    size_t cur = macro_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) {
            break;
        }
        if (nxt < 8 || cur + nxt > sz) {
            break;
        }
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        swap32_span(buf, sz, cur + 8, (nxt - 8) / 4);
        cur += nxt;
    }

    /* 2. curve chain: MEM_DATA hdr (8 B) + payload.
     * MusyX stores 8-byte ADSR tables (nxt == 16) in LE in ROM and
     * synthmacros.c:1206-1209 unconditionally byte-swaps all 4 u16 fields;
     * swap them here so synthmacros.c's bswap yields host-LE on x86_64.
     * 128-byte volume curves (nxt == 136) are raw u8[128]. */
    cur = curve_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) {
            break;
        }
        if (nxt < 8 || cur + nxt > sz) {
            break;
        }
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        if (nxt == 16u) {
            swap16_span(buf, sz, cur + 8, 4);
        }
        cur += nxt;
    }

    /* 3. keymap chain: MEM_DATA hdr (8 B) + 128 x KEYMAP (8 B each) */
    cur = keymap_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) {
            break;
        }
        if (nxt < 8 || cur + nxt > sz) {
            break;
        }
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        for (size_t p = cur + 8; p + 8 <= cur + nxt; p += 8) {
            swap16_at(buf, sz, p + 0); /* id */
            /* +2 transpose (s8), +3 panning (u8) raw */
            swap16_at(buf, sz, p + 4); /* prioOffset */
            /* +6..+7 reserved raw */
        }
        cur += nxt;
    }

    /* 4. layer chain: MEM_DATA hdr (8 B) + u32 num + num x LAYER (12 B each) */
    cur = layer_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) {
            break;
        }
        if (nxt < 12 || cur + nxt > sz) {
            break;
        }
        uint32_t num = rd32be(buf + cur + 8);
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        swap32_at(buf, sz, cur + 8);
        for (uint32_t i = 0; i < num; i++) {
            size_t p = cur + 12 + (size_t)i * 12;
            if (p + 12 > cur + nxt) {
                break;
            }
            swap16_at(buf, sz, p + 0); /* id */
            /* +2 keyLow, +3 keyHigh, +4 transpose, +5 volume raw */
            swap16_at(buf, sz, p + 6); /* prioOffset */
            /* +8 panning, +9..+11 reserved raw */
        }
        cur += nxt;
    }
}

/* Helper: mark swapped byte ranges to prevent double-swapping shared tables */
static void swap_u16_list_until_ffff(uint8_t *buf, uint8_t *vis, size_t sz, uint32_t off)
{
    size_t p = off;
    while (p + 2 <= sz) {
        if (vis[p]) {
            break;
        }
        uint16_t v = rd16be(buf + p);
        vis[p] = 1;
        if (v == 0xFFFFu) {
            break;
        }
        swap16_at(buf, sz, p);
        p += 2;
    }
}

/* sound/proj: GROUP_DATA chain + ID lists + FX_DATA/FX_TAB + PAGE_N64 + MIDISETUP_N64 */
static void swap_sound_proj(uint8_t *buf, size_t sz)
{
    uint8_t *vis = calloc(sz ? sz : 1, 1);
    if (!vis) {
        return;
    }

    size_t off = 0;
    while (off + 4 <= sz) {
        uint32_t nxt = rd32be(buf + off);
        if (nxt == 0xFFFFFFFFu) {
            break;
        }
        if (off + 32 > sz || nxt <= off || nxt > sz) {
            break;
        }

        uint16_t gtype  = rd16be(buf + off + 0x06);
        uint32_t mac_o  = rd32be(buf + off + 0x08);
        uint32_t smp_o  = rd32be(buf + off + 0x0C);
        uint32_t crv_o  = rd32be(buf + off + 0x10);
        uint32_t kmp_o  = rd32be(buf + off + 0x14);
        uint32_t lyr_o  = rd32be(buf + off + 0x18);

        swap32_at(buf, sz, off + 0x00); /* nextOff */
        swap16_at(buf, sz, off + 0x04); /* id */
        swap16_at(buf, sz, off + 0x06); /* type */
        swap32_span(buf, sz, off + 0x08, 5);

        swap_u16_list_until_ffff(buf, vis, sz, mac_o);
        swap_u16_list_until_ffff(buf, vis, sz, smp_o);
        swap_u16_list_until_ffff(buf, vis, sz, crv_o);
        swap_u16_list_until_ffff(buf, vis, sz, kmp_o);
        swap_u16_list_until_ffff(buf, vis, sz, lyr_o);

        if (gtype == PC_SPROJ_GROUP_FX) {
            /* FX group: tableOff -> FX_DATA { u16 num, u16 res, FX_TAB fx[num] } */
            uint32_t tbl_o = rd32be(buf + off + 0x1C);
            swap32_at(buf, sz, off + 0x1C);
            if ((size_t)tbl_o + 4 <= sz && !vis[tbl_o]) {
                uint16_t num = rd16be(buf + tbl_o);
                vis[tbl_o] = 1;
                swap16_at(buf, sz, tbl_o + 0);
                swap16_at(buf, sz, tbl_o + 2);
                for (uint32_t i = 0; i < num; i++) {
                    size_t fp = tbl_o + 4 + (size_t)i * 10; /* sizeof(FX_TAB) == 10 */
                    if (fp + 10 > sz) {
                        break;
                    }
                    swap16_at(buf, sz, fp + 0); /* id */
                    swap16_at(buf, sz, fp + 2); /* macro */
                    /* +4..+9: 6 x u8 raw */
                }
            }
        } else if (gtype == PC_SPROJ_GROUP_SONG && off + 40 <= sz) {
            /* Song group: normpageOff, drumpageOff, midiSetupOff */
            uint32_t norm_o = rd32be(buf + off + 0x1C);
            uint32_t drum_o = rd32be(buf + off + 0x20);
            uint32_t midi_o = rd32be(buf + off + 0x24);
            swap32_span(buf, sz, off + 0x1C, 3);

            uint32_t pages[2] = { norm_o, drum_o };
            for (int k = 0; k < 2; k++) {
                size_t p = pages[k];
                if (p == 0 || p >= nxt || vis[p]) {
                    continue;
                }
                vis[p] = 1;
                while (p + 6 <= nxt) {
                    uint8_t idx = buf[p + 4]; /* PAGE_N64.index */
                    swap16_at(buf, sz, p + 0); /* macro */
                    p += 6;
                    if (idx == PC_SEQ_NOTE_END) {
                        break;
                    }
                }
            }
            if (midi_o != 0 && midi_o < nxt && !vis[midi_o]) {
                vis[midi_o] = 1;
                size_t p = midi_o;
                while (p + 84 <= nxt) {
                    uint16_t sid = rd16be(buf + p);
                    if (sid == PC_ASSET_END_U16) {
                        break;
                    }
                    swap16_at(buf, sz, p + 0); /* songId */
                    swap16_at(buf, sz, p + 2); /* reserved */
                    /* +4..+83: 16 x 5 u8 channel defaults raw */
                    p += 84;
                }
            }
        }
        off = nxt;
    }
    free(vis);
}

/* sound/s_XXX: MusyX ARR_N64 song file (verified against musyx/runtime/seq.c) */
static void swap_sound_song(uint8_t *buf, size_t sz)
{
    if (sz < 24) {
        return;
    }
    uint32_t tTab   = rd32be(buf + 0x00);
    uint32_t pTab   = rd32be(buf + 0x04);
    /* tmTab (+0x08) points to 38 raw u8 MIDI channel indices — DO NOT swap! */
    uint32_t mTrack = rd32be(buf + 0x0C);
    /* +0x10 info (bpm), +0x14 loopPoint */
    swap32_span(buf, sz, 0, 6);

    uint8_t *vis = calloc(sz ? sz : 1, 1);
    if (!vis) {
        return;
    }

    int32_t max_pat = -1;

    /* tTab: 38 x u32 track offsets -> TENTRY_N64[] (12 B each, end pattern==0xFFFF) */
    if (tTab && tTab + 38 * 4 <= sz) {
        for (int i = 0; i < 38; i++) {
            uint32_t toff = rd32be(buf + tTab + i * 4);
            swap32_at(buf, sz, tTab + i * 4);
            if (toff && toff < sz && !vis[toff]) {
                vis[toff] = 1;
                size_t p = toff;
                while (p + 12 <= sz) {
                    uint16_t pat = rd16be(buf + p + 8);
                    swap32_at(buf, sz, p + 0); /* time */
                    /* +4 prgChange (u8), +5 velocity (u8) raw */
                    swap16_at(buf, sz, p + 6); /* pad (u16) */
                    swap16_at(buf, sz, p + 8); /* pattern (u16) */
                    if (pat == 0xFFFFu) {
                        break;
                    } else if (pat == 0xFFFEu) {
                        /* Loop-back terminator entry: *(u16 *)&te->transpose is u16 target index */
                        swap16_at(buf, sz, p + 10);
                        break;
                    } else {
                        if ((int32_t)pat > max_pat)
                            max_pat = (int32_t)pat;
                        /* +10 transpose (s8), +11 velocityAdd (s8) raw */
                    }
                    p += 12;
                }
            }
        }
    }

    /* mTrack: MTRACK_DATA_N64[] (u32 time, u32 bpm), terminated by time==0xFFFFFFFF */
    if (mTrack && mTrack < sz) {
        size_t p = mTrack;
        while (p + 4 <= sz) {
            uint32_t t = rd32be(buf + p);
            if (t == 0xFFFFFFFFu) {
                break;
            }
            if (p + 8 > sz) {
                break;
            }
            swap32_at(buf, sz, p + 0);
            swap32_at(buf, sz, p + 4);
            p += 8;
        }
    }

    /* pTab: pattern offset table -> u32[n_pats] -> SEQ_PATTERN { u32 headerLen,
     * u32 pitchBend (raw byte stream), u32 modulation (raw byte stream),
     * NOTE_DATA noteData[] starting at +12 } */
    if (pTab && pTab < sz && max_pat >= 0) {
        size_t n_slots = (size_t)(max_pat + 1);
        for (size_t idx = 0; idx < n_slots && (size_t)pTab + (idx + 1) * 4 <= sz; idx++) {
            uint32_t poff = rd32be(buf + pTab + idx * 4);
            swap32_at(buf, sz, pTab + idx * 4);
            if (poff >= 24 && (size_t)poff + 12 <= sz && !vis[poff]) {
                vis[poff] = 1;
                swap32_span(buf, sz, poff, 3); /* headerLen, pitchBend, modulation */
                size_t np = poff + 12;
                while (np + 4 <= sz) {
                    uint8_t k = buf[np + 2];
                    uint8_t v = buf[np + 3];
                    swap16_at(buf, sz, np + 0); /* NOTE_DATA.time */
                    if (k == 0xFFu && v == 0xFFu)
                        break;
                    if (((k & 0x80u) && (v == 0u || v == 1u || (v & 0x80u))) || (k == 0u && v == 0u)) {
                        np += 4;
                    } else {
                        swap16_at(buf, sz, np + 4); /* NOTE_DATA.length */
                        np += 6;
                    }
                }
            }
        }
    }
    free(vis);
}

/* *_HMT: HmtFile { u16 tex_count, u16 pad, u32 hmt_table, TexRef[tex_count] }
 *        + HmtTable { u16 count, u16 pad, HmtEntry[count] } */
static void swap_hmt(uint8_t *buf, size_t sz)
{
    if (sz < 8) {
        return;
    }
    uint16_t tex_count = rd16be(buf + 0);
    uint32_t hmt_tbl   = rd32be(buf + 4);
    swap16_at(buf, sz, 0);
    swap16_at(buf, sz, 2);
    swap32_at(buf, sz, 4);

    /* TexRef[tex_count]: 0x14 B each (u16 flags, u16 hmt_idx, char name[16]) */
    for (uint32_t i = 0; i < tex_count; i++) {
        size_t off = 8 + (size_t)i * 0x14;
        if (off + 0x14 > sz) {
            break;
        }
        swap16_at(buf, sz, off + 0);
        swap16_at(buf, sz, off + 2);
        /* +4..+19 name[16] raw */
    }

    /* HmtTable @ hmt_tbl: u16 count, u16 pad, HmtEntry[count] (0x38 B each) */
    if (hmt_tbl && hmt_tbl + 4 <= sz) {
        uint16_t hc = rd16be(buf + hmt_tbl);
        swap16_at(buf, sz, hmt_tbl + 0);
        swap16_at(buf, sz, hmt_tbl + 2);
        for (uint32_t i = 0; i < hc; i++) {
            size_t off = hmt_tbl + 4 + (size_t)i * 0x38;
            if (off + 0x38 > sz) {
                break;
            }
            /* +0x00..+0x27: 10 x u32 (ptrs[8], palette/hmt_tbl_fld, name_ptr) */
            swap32_span(buf, sz, off, 10);
            swap16_at(buf, sz, off + 0x28); /* tile_w */
            swap16_at(buf, sz, off + 0x2A); /* tile_h */
            /* +0x2C mips (s8), +0x2D..+0x2F pad raw */
            swap32_at(buf, sz, off + 0x30); /* flags */
            /* +0x34..+0x37 F5ColorRGBA raw */
        }
    }
}

/* *_HOB recursive node + submesh + polygon converter */
static void swap_hob_submesh_list(uint8_t *buf, uint8_t *vis, size_t sz, uint32_t off)
{
    while (off >= 4 && off + 0x2C <= sz) {
        if (vis[off]) {
            break;
        }
        vis[off] = 1;
        uint32_t next  = rd32be(buf + off + 0x00);
        uint32_t sub5  = rd32be(buf + off + 0x20);
        /* prev word at off - 4 */
        if (!vis[off - 4]) {
            vis[off - 4] = 1;
            swap32_at(buf, sz, off - 4);
        }
        /* Rs3dHobGeomNode / RenderNode header (0x00..0x2B):
         *   +0x00..+0x13: 5 x u32
         *   +0x14..+0x17: F5ColorRGBA (4 x u8 raw)
         *   +0x18..+0x1B: u32
         *   +0x1C..+0x1D: 2 x u8 raw (pad, xlu_sort_bucket)
         *   +0x1E..+0x1F: s16 xform_idx2
         *   +0x20..+0x2B: 3 x u32 (sub5, verts, norms) */
        swap32_span(buf, sz, off + 0x00, 5);
        swap32_at(buf, sz, off + 0x18);
        swap16_at(buf, sz, off + 0x1E);
        swap32_span(buf, sz, off + 0x20, 3);

        /* Rs3dHobSpriteStagerSub chain */
        uint32_t p = sub5;
        while (p && p + 16 <= sz && !vis[p]) {
            vis[p] = 1;
            uint32_t p_nxt = rd32be(buf + p + 0x00);
            uint32_t p_q   = rd32be(buf + p + 0x08);
            uint32_t p_cnt = rd32be(buf + p + 0x0C);
            swap32_span(buf, sz, p, 4);

            if (p_q && p_q < sz && !vis[p_q]) {
                vis[p_q] = 1;
                uint32_t q = p_q;
                for (uint32_t j = 0; j < p_cnt && q + 12 <= sz; j++) {
                    uint32_t w0   = rd32be(buf + q + 0);
                    uint32_t w1   = rd32be(buf + q + 4);
                    uint32_t step = (w1 & 0x3F000000u) >> 22;
                    if (step < 12 || q + step > sz) {
                        break;
                    }
                    /* Self-describing MeshSubDesc layout (main/gfx/dl_renderer.c dl_mesh_prim_emit):
                     *   vtx_off = (w1 >> 16) & 0xFC  -> u16[nv] vertex indices
                     *   nrm_off = (w1 & 0xFC0) >> 4  -> u16[nn] normal indices (if w0 & 0x40)
                     *   clr_off = (w1 >> 10) & 0xFC  -> F5ColorRGBA[] (raw u8)
                     *   aux_off = (w1 & 0x3F) << 2   -> UvPair[nv] = s16[2*nv] (if w0 & 4)
                     *   q+8..q+9  = u16 tex_id (bswap16 for hob_sprite_id_stager)
                     *   q+10      = strip count byte when (w0 & 0x800) (keep raw!) */
                    uint32_t nv = (w0 & 0x800u) ? ((uint32_t)buf[q + 10] + 2u)
                                                : ((w0 & 8u) ? 4u : 3u);
                    uint32_t vtx_off = (w1 >> 16) & 0xFCu;
                    uint32_t nrm_off = (w1 & 0xFC0u) >> 4;
                    uint32_t aux_off = (w1 & 0x3Fu) << 2;

                    swap32_at(buf, sz, q + 0); /* flags */
                    swap32_at(buf, sz, q + 4); /* layout */
                    swap16_at(buf, sz, q + 8); /* u16 tex_id */
                    /* Keep q+10..q+11 raw (strip n_verts byte lives at q+10) */

                    if (vtx_off >= 12 && vtx_off + nv * 2 <= step)
                        swap16_span(buf, sz, q + vtx_off, nv);
                    if ((w0 & 0x40u) && nrm_off >= 12 && nrm_off != vtx_off) {
                        uint32_t nn = (w0 & 0x20u) ? nv : 1u;
                        if (nrm_off + nn * 2 <= step)
                            swap16_span(buf, sz, q + nrm_off, nn);
                    }
                    if ((w0 & 4u) && aux_off >= 12 && aux_off + nv * 4 <= step)
                        swap16_span(buf, sz, q + aux_off, nv * 2);
                    q += step;
                }
            }
            p = p_nxt;
        }
        off = next;
    }
}

static void swap_hob_node_tree(uint8_t *buf, uint8_t *vis, size_t sz, uint32_t off)
{
    while (off && off + 0x78 <= sz) {
        if (vis[off]) {
            break;
        }
        vis[off] = 1;
        uint32_t nxt   = rd32be(buf + off + 0x00);
        uint32_t child = rd32be(buf + off + 0x04);
        uint32_t sub   = rd32be(buf + off + 0x0C);
        /* Node: 0x00..0x77 = 30 x u32/f32 words (ptrs, 4x3 mat, flags, pivot, scale, quat, trans) */
        swap32_span(buf, sz, off, 30);
        if (sub) {
            swap_hob_submesh_list(buf, vis, sz, sub);
        }
        if (child) {
            swap_hob_node_tree(buf, vis, sz, child);
        }
        off = nxt;
    }
}

static void swap_hob(uint8_t *buf, size_t sz)
{
    if (sz < 8) {
        return;
    }
    uint16_t count    = rd16be(buf + 0);
    uint32_t meta_sz  = rd32be(buf + 4);
    swap16_at(buf, sz, 0);
    swap16_at(buf, sz, 2);
    swap32_at(buf, sz, 4);

    uint8_t *vis = calloc(sz ? sz : 1, 1);
    if (!vis) {
        return;
    }

    for (uint32_t i = 0; i < count; i++) {
        size_t moff = 8 + (size_t)i * 0x74;
        if (moff + 0x74 > sz) {
            break;
        }
        /* +0x00..+0x0F name[16] raw */
        uint32_t p_node = rd32be(buf + moff + 0x10);
        uint32_t p_f14  = rd32be(buf + moff + 0x14);
        uint32_t p_f18  = rd32be(buf + moff + 0x18);
        /* +0x28 p_f28: 10-byte ASCII submesh name table -> RAW! */
        uint32_t p_f2c  = rd32be(buf + moff + 0x2C);
        uint32_t p_f30  = rd32be(buf + moff + 0x30);
        uint32_t p_f58  = rd32be(buf + moff + 0x58);

        swap32_span(buf, sz, moff + 0x10, 10); /* +0x10..+0x37 */
        swap16_at(buf, sz, moff + 0x38);       /* flags_u16 */
        swap16_at(buf, sz, moff + 0x3A);       /* objs_word */
        swap32_span(buf, sz, moff + 0x3C, 14); /* +0x3C..+0x73 */

        /* f14: Sub14/HobJointRelocList { u16 countA, u16 countB, {u32 flags, u32 src}[countA] }
         * Total size is exactly 4 + countA * 8 bytes (entries start at +4;
         * walk_hmt_member_records views +8+8*j as reloc_offset = entries[j].src). */
        if (p_f14 && p_f14 + 4 <= sz && !vis[p_f14]) {
            vis[p_f14] = 1;
            uint16_t cA = rd16be(buf + p_f14);
            swap16_at(buf, sz, p_f14 + 0);
            swap16_at(buf, sz, p_f14 + 2);
            swap32_span(buf, sz, p_f14 + 4, (size_t)cA * 2);
        }

        /* f18: StrOffList { u16 count, u16 pad, count NUL-terminated u32 runs } */
        if (p_f18 && p_f18 + 4 <= sz && !vis[p_f18]) {
            vis[p_f18] = 1;
            uint16_t sc = rd16be(buf + p_f18);
            swap16_at(buf, sz, p_f18 + 0);
            swap16_at(buf, sz, p_f18 + 2);
            size_t p = p_f18 + 4;
            for (uint32_t k = 0; k < sc && p + 4 <= sz; k++) {
                while (p + 4 <= sz) {
                    uint32_t v = rd32be(buf + p);
                    swap32_at(buf, sz, p);
                    p += 4;
                    if (v == 0) {
                        break;
                    }
                }
            }
        }

        /* f2c: chain of 3 x u32 records terminated by word0 == 0 */
        if (p_f2c && p_f2c + 4 <= sz && !vis[p_f2c]) {
            vis[p_f2c] = 1;
            size_t p = p_f2c;
            while (p + 4 <= sz) {
                uint32_t w0 = rd32be(buf + p);
                if (w0 == 0) {
                    break;
                }
                if (p + 12 > sz) {
                    break;
                }
                swap32_span(buf, sz, p, 3);
                p += 12;
            }
        }

        /* f30 / f58: float/u32 bounds (p_f58 is 32 B: u32 zero, f32 min[3], f32 max[3], u32 end) */
        if (p_f30 && p_f30 + 4 <= sz && !vis[p_f30]) {
            vis[p_f30] = 1;
            swap32_at(buf, sz, p_f30);
        }
        if (p_f58 && p_f58 + 28 <= sz && !vis[p_f58]) {
            vis[p_f58] = 1;
            swap32_span(buf, sz, p_f58, (p_f58 + 32 <= sz) ? 8 : 7);
        }

        if (p_node)
            swap_hob_node_tree(buf, vis, sz, p_node);
    }

    /* Vertex/normal geometry tail [meta_sz, sz): s16 triples -> bswap16 */
    if (meta_sz >= 8 && meta_sz < sz) {
        swap16_span(buf, sz, meta_sz, (sz - meta_sz) / 2);
    }
    free(vis);
}

/* ---------------- 2b. Level asset converters (level/lXX/* & level/*) ----- */

/* level/lXX/wrld (590 B = 0x24E B, verified across all 17 retail levels) */
static void swap_level_wrld(uint8_t *buf, size_t sz)
{
    swap32_span(buf, sz, 0x00, 4);    /* 0x00..0x0F: vert, norm, surf, pnts counts */
    swap16_span(buf, sz, 0x10, 22);   /* 0x10..0x3B: 22 u16 counts + max_id */
    swap32_span(buf, sz, 0x3C, 4);    /* 0x3C..0x4B: 4 f32 world scale/bounds */
    swap16_span(buf, sz, 0x4C, 108);  /* 0x4C..0x123: u16/s16 indices/maps/kthg[10] */
    /* 0x124..0x12D: u8 texmat_ids_idx[10] -> raw */
    if (sz > 0x12E)
        swap16_span(buf, sz, 0x12E, (sz - 0x12E) / 2); /* Rs3dWpBoundsS16[24] (6 x s16) */
}

/* level/lXX/esrf: Rs3dTileArg[] (8 B: u32 pad0, u16 flags, u8 key_fld, u8 idx_fld) */
static void swap_level_esrf(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 8 <= sz; off += 8) {
        swap32_at(buf, sz, off + 0);
        swap16_at(buf, sz, off + 4);
        /* +6 key_fld (u8), +7 idx_fld (u8) raw */
    }
}

/* level/lXX/sect: SithSectorRec[] (64 B = 0x40 B) */
static void swap_level_sect(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0x40 <= sz; off += 0x40) {
        swap16_at(buf, sz, off + 0x00);       /* flags */
        swap16_at(buf, sz, off + 0x02);       /* surfBaseIdx */
        /* +0x04..+0x0B: numSurfs (u8), ambient RGB, tint RGBA raw */
        swap16_span(buf, sz, off + 0x0C, 22); /* +0x0C..+0x37: indices, bbox, center, thrust, packed */
        swap32_at(buf, sz, off + 0x38);       /* pFirstThingInSector */
        swap16_at(buf, sz, off + 0x3C);       /* shadow idx_u16 */
        /* +0x3E..+0x3F: pad3E, shadow count_fld (u8) raw */
    }
}

/* level/lXX/port: self-delimiting portal records (17/17 retail levels verified) */
static void swap_level_port(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 6 <= sz) {
        uint8_t flags = buf[off];
        /* +0 flags (u8), +1 f1 (u8) raw */
        swap16_at(buf, sz, off + 2);
        swap16_at(buf, sz, off + 4);
        if (flags == 0) {
            off += 6;
        } else {
            size_t p = off + 6;
            while (p + 2 <= sz) {
                uint16_t v = rd16be(buf + p);
                swap16_at(buf, sz, p);
                p += 2;
                if (v & 0x8000u)
                    break;
            }
            off = p;
        }
    }
}

/* Single SithThing (0x1FC = 508 B), shared by level/lXX/thng and level/tmpl CacheSlot */
static void swap_sith_thing_one(uint8_t *buf, size_t sz, size_t off)
{
    if (off + 0x1FC > sz) {
        return;
    }
    swap32_at(buf, sz, off + 0x000);        /* flags */
    /* +0x004..+0x009: 6 x u8 (type, state_5, controlType, moveStatus, p_anim_byte, f9) raw */
    swap16_at(buf, sz, off + 0x00A);        /* idx */
    swap16_at(buf, sz, off + 0x00C);        /* cogLinkIdx */
    /* +0x00E..+0x00F: flags_u8_field_e, actor_fld raw */
    swap16_at(buf, sz, off + 0x010);        /* from_template_u16 */
    /* +0x012..+0x013: mode_code_u8, message_ex_u8 raw */
    swap32_at(buf, sz, off + 0x014);        /* timer_14 */
    /* +0x018..+0x023: pad/bytes raw */
    swap32_span(buf, sz, off + 0x024, 27);  /* +0x024..+0x08F: inSector..orient..pos..aux88..puppetEntries */
    /* +0x090..+0x093: 4 x u8 (render_flags, anim_frame_seq, alpha_scale, state_byte) raw */
    swap32_span(buf, sz, off + 0x094, 2);   /* +0x094..+0x09B: u32 bits[2] hidden-submesh mask */
    /* +0x09C..+0x09F: 4 x u8 (cur_tint_rgb[3], alpha) raw */
    swap32_span(buf, sz, off + 0x0A0, 3);   /* +0x0A0..+0x0AB: field_A0, ctx_fld, pSelf */
    /* +0x0AC..+0x0AF: pad_AC, diff_x/y/z raw */
    swap32_at(buf, sz, off + 0x0B0);        /* light_color_vec_flt */
    swap16_span(buf, sz, off + 0x0B4, 2);   /* movesize, other_fld */
    /* +0x0B8..+0x0BB: finished_anim + pad raw */
    swap16_span(buf, sz, off + 0x0BC, 2);   /* attachFlags, surfDistScaled */
    swap32_at(buf, sz, off + 0x0C0);        /* surfIdx */
    swap16_span(buf, sz, off + 0x0C4, 3);   /* attachOffX/Y/Z */
    swap32_span(buf, sz, off + 0x0CC, 14);  /* +0x0CC..+0x103: count_s32..pShadowNodes */
    /* +0x104..+0x173 is a type-specific union keyed by SithThing.type (+0x004):
     *   type==3  (WEAPON):    +0x104..+0x127 9x u32/f32, +0x128 u16 explodeTemplateIdx, +0x12A u8 ricochetCount
     *   type==6  (EXPLOSION): +0x104..+0x107 2x u16 (flags, child_tmpl_id),
     *                         +0x108..+0x14B 17x u32/f32 (timers, damage, from_pos/to_pos, spawned_ptr),
     *                         +0x14C..+0x16F 18x u16 (sprite_tmpl_id, sub_actor_id, child_template_ids[16])
     *   type==11 (PARTICLE):  +0x104..+0x11F 7x u32/f32, +0x120 u8 particleStyle raw, +0x124..+0x137 5x u32/f32
     *   type==13 (SPRITE):    +0x104 u32 pOwnerThing, +0x108..+0x10F u8 color/joint bytes raw, +0x110..+0x137 10x u32/f32
     *   default  (ACTOR/PLAYER/etc.): +0x104..+0x137 13x u32/f32, +0x138..+0x13F 4x s16 head limits,
     *                         +0x140..+0x14B 3x f32 fireOffset, +0x14C u16 explodeTemplateIdx,
     *                         +0x14E s16 slotId, +0x150 u32 parent, +0x156 s16 aiArmedModeState,
     *                         +0x15C..+0x16F 5x f32 secWeapon timers */
    enum {
        ASSET_THING_WEAPON    = 3,
        ASSET_THING_EXPLOSION = 6,
        ASSET_THING_PARTICLE  = 11,
        ASSET_THING_SPRITE    = 13
    };
    switch (buf[off + 4]) {
    case ASSET_THING_WEAPON:
        swap32_span(buf, sz, off + 0x104, 9);   /* +0x104..+0x127 */
        swap16_at(buf, sz, off + 0x128);        /* explodeTemplateIdx */
        /* +0x12A ricochetCount (u8), +0x12B pad raw */
        swap32_span(buf, sz, off + 0x12C, 3);   /* +0x12C..+0x137 */
        break;
    case ASSET_THING_EXPLOSION:
        swap16_span(buf, sz, off + 0x104, 2);   /* flags_u16, child_template_id_u16 */
        swap32_span(buf, sz, off + 0x108, 17);  /* +0x108..+0x14B: timers, damage, from/to pos, ptr */
        swap16_span(buf, sz, off + 0x14C, 18);  /* +0x14C..+0x16F: sprite_tmpl, sub_actor, child_tmpls[16] */
        break;
    case ASSET_THING_PARTICLE:
        swap32_span(buf, sz, off + 0x104, 7);   /* +0x104..+0x11F */
        /* +0x120 particleStyle (u8) raw */
        swap32_span(buf, sz, off + 0x124, 5);   /* +0x124..+0x137 */
        break;
    case ASSET_THING_SPRITE:
        swap32_at(buf, sz, off + 0x104);        /* pOwnerThing */
        /* +0x108..+0x10F jointIdx / RGBA color bytes raw */
        swap32_span(buf, sz, off + 0x110, 10);  /* +0x110..+0x137 */
        break;
    default:
        swap32_span(buf, sz, off + 0x104, 13);  /* +0x104..+0x137: flags2..eyeOffset */
        swap16_span(buf, sz, off + 0x138, 4);   /* +0x138..+0x13F: 4 x s16 head angle limits */
        swap32_span(buf, sz, off + 0x140, 3);   /* +0x140..+0x14B: fireOffset */
        swap16_at(buf, sz, off + 0x14C);        /* explodeTemplateIdx */
        swap16_at(buf, sz, off + 0x14E);        /* slotId */
        swap32_at(buf, sz, off + 0x150);        /* parent */
        /* +0x154..+0x155: flags_u8, puppet_mode_view raw */
        swap16_at(buf, sz, off + 0x156);        /* aiArmedModeState */
        /* +0x158..+0x15B: aiState, pad, base_fwd_fld, pad raw */
        swap32_span(buf, sz, off + 0x15C, 5);   /* +0x15C..+0x16F: secWeapon timers */
        break;
    }
    /* +0x170..+0x173: selected/cur/deselectedWeaponID, weaponSwapRefNum raw */
    swap32_span(buf, sz, off + 0x174, 30);  /* +0x174..+0x1EB: weaponVec..phys..v_d_z */
    /* +0x1EC..+0x1F3: motionFlags, pad, p_obj_byte, numEntries, curEntryIdx, pad raw */
    swap32_span(buf, sz, off + 0x1F4, 2);   /* +0x1F4 id_s32, +0x1F8 pAIControl */
}

static void swap_level_thng(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0x1FC <= sz; off += 0x1FC)
        swap_sith_thing_one(buf, sz, off);
}

/* level/lXX/pthg: Rs3dGateHdr[] (0x3C = 60 B); +0x18..+0x3B is embedded Rs3dInstOwner */
static void swap_level_pthg(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0x3C <= sz; off += 0x3C) {
        swap32_span(buf, sz, off + 0x00, 8); /* 6 x f32 + 2 x u32 */
        /* +0x20..+0x23: 4 x u8 raw */
        swap32_span(buf, sz, off + 0x24, 2); /* u32 bits[2] */
        /* +0x2C..+0x2F: 4 x u8 tint/alpha raw */
        swap32_span(buf, sz, off + 0x30, 3); /* 3 x u32 */
    }
}

/* level/lXX/ptry: EvSlotRes[] (4 B: s16 idx, u8 flags, u8 prio) */
static void swap_level_ptry(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 4 <= sz; off += 4)
        swap16_at(buf, sz, off);
}

/* level/lXX/ktrk: Rs3dPagedAnimItem[] (0x38 = 56 B) */
static void swap_level_ktrk(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0x38 <= sz; off += 0x38) {
        /* +0x00..+0x03: f0, hdr_words, f2, fps (4 x u8) raw */
        swap16_span(buf, sz, off + 0x04, 2); /* frame_cnt, mask */
        swap32_span(buf, sz, off + 0x08, 3); /* bone_bits[2], hdr_ptr */
        swap16_at(buf, sz, off + 0x14);      /* rom_off_words */
        /* +0x16..+0x31: marker frames/IDs (u8[]) raw */
        swap16_at(buf, sz, off + 0x32);      /* byte_count */
        swap32_at(buf, sz, off + 0x34);      /* cache_addr */
    }
}

/* level/lXX/sprt: 28 B (0x1C) sprite records */
static void swap_level_sprt(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0x1C <= sz; off += 0x1C) {
        /* +0x00 flags (u8), +0x01 entry_key_byte (u8) raw */
        swap16_at(buf, sz, off + 0x02);      /* tex_idx */
        /* +0x04..+0x07: 4 x u8 (tint RGB + alpha_byte at +0x07) raw */
        swap32_span(buf, sz, off + 0x08, 5); /* +0x08..+0x1B: width, height, pos[3] (5 x f32) */
    }
}

/* level/lXX/clnk: SithLinkRec[] (6 B: u16 id, u16 mask, u8 cog_idx, u8 link_id) */
static void swap_level_clnk(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 6 <= sz; off += 6) {
        swap16_span(buf, sz, off, 2); /* id, mask; leave cog_idx/link_id raw u8 */
    }
}

/* level/lXX/sndc: SithSoundClassEntry[] (0x11C = 284 B: 141 x u16 + u8 lookup_key_u8 + u8 pad) */
static void swap_level_sndc(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0x11C <= sz; off += 0x11C)
        swap16_span(buf, sz, off, 141);
}

/* level/lXX/snde: self-delimiting SndRec[] (17/17 retail levels verified) */
static void swap_level_snde(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 6 <= sz) {
        uint8_t cnt = buf[off + 1];
        /* +0 sound_flags_byte, +1 f6_idx raw */
        swap16_at(buf, sz, off + 2); /* store_handle_u16 */
        /* +4 min_duration_float, +5 duration_float raw */
        swap16_span(buf, sz, off + 6, cnt);
        off += 6 + (size_t)cnt * 2;
    }
}

/* level/lXX/aicl: SithAiClassTableEntry[] (0xD30 = 3376 B) */
static void swap_level_aicl(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0xD30 <= sz; off += 0xD30) {
        swap32_span(buf, sz, off + 0x000, 11);  /* +0x000..+0x02B: 11 x u32/f32 */
        /* +0x02C..+0x02F: numInstincts, idx, lookup_key_u8, pad (4 x u8) raw */
        swap32_span(buf, sz, off + 0x030, 832); /* 16 x 0xD0 instinct tables (all u32/f32) */
    }
}

/* level/lXX/invt: SlotDescRec[] (16 B: 6 x u16 + u32 void_ptr) */
static void swap_level_invt(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 16 <= sz; off += 16) {
        swap16_span(buf, sz, off + 0x00, 6);
        swap32_at(buf, sz, off + 0x0C);
    }
}

/* level/lXX/cgsc: self-delimiting COG script headers (17/17 retail levels verified) */
static void swap_level_cgsc(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 8 <= sz) {
        uint8_t n_msgs = buf[off + 6];
        swap32_at(buf, sz, off + 0); /* offset */
        swap16_at(buf, sz, off + 4); /* words */
        /* +6 n_msgs (u8), +7 pad (u8) raw */
        swap16_span(buf, sz, off + 8, (size_t)n_msgs * 2);
        off += 8 + (size_t)n_msgs * 4;
    }
}

/* level/lXX/cogp: self-delimiting COG instances (17/17 retail levels verified) */
static void swap_level_cogp(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 0x60 <= sz) {
        uint8_t n_vars = buf[off + 1];
        /* +0 flags_u8 (u8), +1 n_vars (u8) raw */
        swap16_at(buf, sz, off + 0x02); /* script_id */
        swap16_at(buf, sz, off + 0x1A); /* key_1a */
        /* +0x60..+0x60+n_vars-1: variable type tag bytes raw */
        size_t val_off = 0x60 + (((size_t)n_vars + 3u) & ~3u);
        if (off + 0x60 + (size_t)n_vars > sz) {
            break;
        }
        size_t i = 0;
        while (i < n_vars) {
            uint8_t vtype = buf[off + 0x60 + i];
            if (vtype == 5u) {
                /* COG_TYPE_STRING: inline ASCII bytes spanning this slot plus
                 * any immediately following type-0 continuation slots — leave raw. */
                i++;
                while (i < n_vars && buf[off + 0x60 + i] == 0u) {
                    i++;
                }
            } else {
                swap32_at(buf, sz, off + val_off + i * 4u);
                i++;
            }
        }
        off += val_off + (size_t)n_vars * 4u;
    }
}

/* ---------------- 3. res_load_by_name dispatcher ------------------------- */

extern void *pc_hle_current_thread_va(void);

/* Fiber-local res_load_by_name nesting depth (all fibers share one host pthread,
 * so a host __thread counter would leak across fiber switches and across
 * osDestroyThread() while a fiber is yielded inside res_load_by_name). */
#define PC_RESLOAD_SLOTS 64
static struct {
    uintptr_t tid;
    int depth;
} s_resload_depth[PC_RESLOAD_SLOTS];

static int resload_get_depth(void)
{
    uintptr_t tid = (uintptr_t)pc_hle_current_thread_va();
    if (!tid) {
        tid = 1;
    }
    for (int i = 0; i < PC_RESLOAD_SLOTS; i++) {
        if (s_resload_depth[i].tid == tid)
            return s_resload_depth[i].depth;
    }
    return 0;
}

static void resload_add_depth(int delta)
{
    uintptr_t tid = (uintptr_t)pc_hle_current_thread_va();
    if (!tid) {
        tid = 1;
    }
    int empty = -1;
    for (int i = 0; i < PC_RESLOAD_SLOTS; i++) {
        if (s_resload_depth[i].tid == tid) {
            s_resload_depth[i].depth += delta;
            if (s_resload_depth[i].depth <= 0) {
                s_resload_depth[i].depth = 0;
                s_resload_depth[i].tid = 0;
            }
            return;
        }
        if (empty < 0 && s_resload_depth[i].tid == 0)
            empty = i;
    }
    if (delta > 0 && empty >= 0) {
        s_resload_depth[empty].tid = tid;
        s_resload_depth[empty].depth = delta;
    }
}

void pc_asset_endian_on_thread_destroy(void *thread_va)
{
    uintptr_t tid = (uintptr_t)thread_va;
    if (!tid) {
        return;
    }
    for (int i = 0; i < PC_RESLOAD_SLOTS; i++) {
        if (s_resload_depth[i].tid == tid) {
            s_resload_depth[i].tid = 0;
            s_resload_depth[i].depth = 0;
            return;
        }
    }
}

static int dispatch_level_res(const char *leaf, uint8_t *buf, size_t sz)
{
    /* Pure u16/s16 tables */
    if (strcmp(leaf, "vert") == 0 || strcmp(leaf, "norm") == 0 ||
        strcmp(leaf, "trlc") == 0 || strcmp(leaf, "pvsl") == 0 ||
        strcmp(leaf, "olst") == 0 || strcmp(leaf, "omod") == 0 ||
        strcmp(leaf, "sshw") == 0 || strcmp(leaf, "psub") == 0 ||
        strcmp(leaf, "kmap") == 0 || strcmp(leaf, "kthg") == 0 ||
        strcmp(leaf, "vthg") == 0 || strcmp(leaf, "tmpm") == 0 ||
        strcmp(leaf, "invm") == 0 || strcmp(leaf, "cgso") == 0 ||
        strcmp(leaf, "cogo") == 0 || strcmp(leaf, "cp2s") == 0) {
        swap16_span(buf, sz, 0, sz / 2);
        return 1;
    }
    /* Pure u32/f32 tables */
    if (strcmp(leaf, "plst") == 0 || strcmp(leaf, "path") == 0 ||
        strcmp(leaf, "aimf") == 0) {
        swap32_span(buf, sz, 0, sz / 4);
        return 1;
    }
    /* Pure raw u8 tables */
    if (strcmp(leaf, "pupp") == 0)
        return 1;

    /* Structured mixed-width level tables */
    if (strcmp(leaf, "wrld") == 0) {
        swap_level_wrld(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "esrf") == 0) {
        swap_level_esrf(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "sect") == 0) {
        swap_level_sect(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "port") == 0) {
        swap_level_port(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "thng") == 0) {
        swap_level_thng(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "pthg") == 0) {
        swap_level_pthg(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "ptry") == 0) {
        swap_level_ptry(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "ktrk") == 0) {
        swap_level_ktrk(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "sprt") == 0) {
        swap_level_sprt(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "sndc") == 0) {
        swap_level_sndc(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "snde") == 0) {
        swap_level_snde(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "aicl") == 0) {
        swap_level_aicl(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "invt") == 0) {
        swap_level_invt(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "cgsc") == 0) {
        swap_level_cgsc(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "cogp") == 0) {
        swap_level_cogp(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "clnk") == 0) {
        swap_level_clnk(buf, sz);
        return 1;
    }
    return 0;
}

extern void pc_audit_note_unhandled_asset(const char *kind, const char *name);

static void pc_asset_swap_by_name(const char *name, uint8_t *buf, size_t sz)
{
    if (!name || !buf || sz == 0) {
        return;
    }

    size_t nlen = strlen(name);
    if (strcmp(name, "gamesave") == 0) {
        swap_gamesave(buf, sz);
    } else if (strncmp(name, "fonts/", 6) == 0) {
        swap_font(buf, sz);
    } else if (strncmp(name, "backdrop/", 9) == 0) {
        swap_backdrop(buf, sz);
    } else if (strcmp(name, "sound/sdir") == 0) {
        swap_sound_sdir(buf, sz);
    } else if (strcmp(name, "sound/pool") == 0) {
        swap_sound_pool(buf, sz);
    } else if (strcmp(name, "sound/proj") == 0) {
        swap_sound_proj(buf, sz);
    } else if (strncmp(name, "sound/s_", 8) == 0) {
        swap_sound_song(buf, sz);
    } else if (strcmp(name, "level/tpld") == 0) {
        swap16_span(buf, sz, 0, sz / 2);
    } else if (strncmp(name, "level/l", 7) == 0 && strchr(name + 7, '/') != NULL &&
               dispatch_level_res(strchr(name + 7, '/') + 1, buf, sz)) {
        /* Handled by dispatch_level_res */
    } else if (nlen >= 4 && strcmp(name + nlen - 4, "_HMT") == 0) {
        swap_hmt(buf, sz);
    } else if (nlen >= 4 && strcmp(name + nlen - 4, "_HOB") == 0) {
        swap_hob(buf, sz);
    } else {
        /* Loud diagnostic for any newly encountered asset format so no
         * silent endian mismatch can ever slip past bring-up testing. */
        fprintf(stderr, "[pc_asset] UNHANDLED res_load_by_name '%s' sz=%zu "
                        "head=%02x%02x%02x%02x %02x%02x%02x%02x %02x%02x%02x%02x %02x%02x%02x%02x\n",
                name, sz,
                sz > 0  ? buf[0]  : 0, sz > 1  ? buf[1]  : 0,
                sz > 2  ? buf[2]  : 0, sz > 3  ? buf[3]  : 0,
                sz > 4  ? buf[4]  : 0, sz > 5  ? buf[5]  : 0,
                sz > 6  ? buf[6]  : 0, sz > 7  ? buf[7]  : 0,
                sz > 8  ? buf[8]  : 0, sz > 9  ? buf[9]  : 0,
                sz > 10 ? buf[10] : 0, sz > 11 ? buf[11] : 0,
                sz > 12 ? buf[12] : 0, sz > 13 ? buf[13] : 0,
                sz > 14 ? buf[14] : 0, sz > 15 ? buf[15] : 0);
        pc_audit_note_unhandled_asset("res_load_by_name", name);
        return;
    }

    if (trace_enabled())
        fprintf(stderr, "[pc_asset] res_load_by_name '%s' sz=%zu converted\n", name, sz);
}

extern void *__real_res_load_by_name(char *name);
void *__wrap_res_load_by_name(char *name)
{
    resload_add_depth(+1);
    void *buf = __real_res_load_by_name(name);
    resload_add_depth(-1);
    if (buf && name) {
        int32_t sz = drive_entry_stored_size(drive_ring_active_slot, name);
        if (sz > 0)
            pc_asset_swap_by_name(name, (uint8_t *)buf, (size_t)sz);
    }
    return buf;
}

/* [decompcharge] Deterministic guest decompress-work charges.
 * rc bills retired guest instructions (1 tick / 2 insns); pc runs
 * the same code natively and cannot count insns, but the dominant
 * boot burst is asset decompression whose work is an exact
 * function of input sizes (jpeg pixels, LZ output bytes). Charge
 * those here; the pending ticks flush at driver quiescence
 * (pc_hle_charge_add). Ks are milli-ticks per unit, calibrated
 * against recomp milestones. IJIM_DECOMPCHARGE=0 disables. */
static int pc_decompcharge_on(void)
{
    /* Default OFF (measured 2026-12-15): jpeg charge calibrates the
     * task850 field exactly (K=6300 -> 877 == rc) yet voice-steal
     * victims and dropout windows are invariant to it (guest-CPU
     * scheduling feedback, not global phase). Opt-in via
     * IJIM_DECOMPCHARGE=1 for continued forensics. */
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("IJIM_DECOMPCHARGE");
        v = (e && e[0] == '1') ? 1 : 0;
    }
    return v;
}
static uint64_t pc_jpegcharge_k(void)
{
    static uint64_t k = 0;
    if (!k) {
        const char *e = getenv("IJIM_JPEGCHARGE_K");
        k = e ? strtoull(e, 0, 0) : 6300;
    }
    /* calibrated: pc task850 field 877 == rc 877 (rc ENTER-trace tick); K=0 -> 864 */
    return k;
}
static uint64_t pc_codeccharge_k(void)
{
    static uint64_t k = 0;
    if (!k) {
        const char *e = getenv("IJIM_CODECCHARGE_K");
        k = e ? strtoull(e, 0, 0) : 100;
    }
    return k;
}
extern void pc_hle_charge_add(uint64_t ticks);

/* ---------------- 4. LZ-compressed streams & level/ogeo lookup ----------- */

extern void __real_codec_backref_decompress(void *src, void *dst);
void __wrap_codec_backref_decompress(void *src, void *dst)
{
    size_t decomp_sz = 0;
    if (src) {
        const uint8_t *s = (const uint8_t *)src;
        decomp_sz = ((size_t)s[0] << 16) | ((size_t)s[1] << 8) | (size_t)s[2];
    }
    __real_codec_backref_decompress(src, dst);
    if (decomp_sz && pc_decompcharge_on())
        pc_hle_charge_add((uint64_t)decomp_sz * pc_codeccharge_k() / 1000ull); /* [decompcharge] */
    if (!dst) {
        return;
    }

    /* Exactly 3 callers exist in the retail game:
     *   1. paged_tex_record_load (src == &g_hud_tex_decomp_scratch_buf): raw BE texels
     *   2. sithTemplate_CacheLoadByIndex (dst inside world_ptr->cache_mgr): SithThing template (0x1FC B)
     *   3. mesh_omod_record_build (heap decomp buffer): level/ogeo polygon stream (pure u16[]) */
    if ((uintptr_t)src == (uintptr_t)&g_hud_tex_decomp_scratch_buf)
        return;

    uint32_t dst_va = (uint32_t)(uintptr_t)dst;
    if (world_ptr) {
        uint32_t cache_mgr = 0;
        memcpy(&cache_mgr, (const uint8_t *)(uintptr_t)world_ptr + 0xA0, 4);
        if (cache_mgr && dst_va >= cache_mgr && dst_va < cache_mgr + 0x121Cu) {
            swap_sith_thing_one((uint8_t *)dst, 0x1FC, 0);
            return;
        }
    }
    if (decomp_sz > 0)
        swap16_span((uint8_t *)dst, decomp_sz, 0, decomp_sz / 2);
}

/* Locate the matching Rs3dOmodHdr in world_ptr->mesh_mgr for a level/ogeo read */
static const uint8_t *find_omod_hdr_for_ogeo(uint32_t offset, uint32_t size)
{
    if (!world_ptr) {
        return NULL;
    }
    const uint8_t *w = (const uint8_t *)(uintptr_t)world_ptr;
    uint32_t mesh_mgr_va = 0;
    uint16_t count = 0;
    memcpy(&mesh_mgr_va, w + 0x68, 4);
    memcpy(&count, w + 0x48, 2);
    if (!mesh_mgr_va || count == 0) {
        return NULL;
    }

    const uint8_t *mm = (const uint8_t *)(uintptr_t)mesh_mgr_va;
    uint32_t olst_va = 0, omod_va = 0;
    memcpy(&olst_va, mm + 0x08, 4);
    memcpy(&omod_va, mm + 0x0C, 4);
    if (!olst_va || !omod_va) {
        return NULL;
    }

    const uint16_t *olst = (const uint16_t *)(uintptr_t)olst_va;
    const uint8_t  *omod = (const uint8_t *)(uintptr_t)omod_va;
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t *hdr = omod + olst[i];
        uint16_t h_sz = 0, h_lo = 0, h_hi = 0;
        memcpy(&h_sz, hdr + 0x10, 2);
        memcpy(&h_lo, hdr + 0x12, 2);
        memcpy(&h_hi, hdr + 0x14, 2);
        uint32_t h_off = ((((uint32_t)h_hi << 16) | h_lo) & 0x3FFFFFu) * 2u;
        if (h_off == offset && h_sz == size)
            return hdr;
    }
    return NULL;
}

/* Locate the matching Rs3dOmodHdr in world_ptr->mesh_mgr for a level/ogeo
 * vertex+normal tail read by mesh_vertex_slot_alloc (rom_block_read_wait). */
static const uint8_t *find_omod_hdr_for_ogeo_verts(uint32_t offset, uint32_t size)
{
    if (!world_ptr) {
        return NULL;
    }
    const uint8_t *w = (const uint8_t *)(uintptr_t)world_ptr;
    uint32_t mesh_mgr_va = 0;
    uint16_t count = 0;
    memcpy(&mesh_mgr_va, w + 0x68, 4);
    memcpy(&count, w + 0x48, 2);
    if (!mesh_mgr_va || count == 0) {
        return NULL;
    }

    const uint8_t *mm = (const uint8_t *)(uintptr_t)mesh_mgr_va;
    uint32_t olst_va = 0, omod_va = 0;
    memcpy(&olst_va, mm + 0x08, 4);
    memcpy(&omod_va, mm + 0x0C, 4);
    if (!olst_va || !omod_va) {
        return NULL;
    }

    const uint16_t *olst = (const uint16_t *)(uintptr_t)olst_va;
    const uint8_t  *omod = (const uint8_t *)(uintptr_t)omod_va;
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t *hdr = omod + olst[i];
        uint16_t h_voff = 0, h_vend = 0, h_lo = 0, h_hi = 0;
        memcpy(&h_voff, hdr + 0x0E, 2);
        memcpy(&h_vend, hdr + 0x10, 2);
        memcpy(&h_lo, hdr + 0x12, 2);
        memcpy(&h_hi, hdr + 0x14, 2);
        uint32_t h_off = ((((uint32_t)h_hi << 16) | h_lo) & 0x3FFFFFu) * 2u + (uint32_t)h_voff;
        uint32_t h_vsz = (((uint32_t)h_vend - (uint32_t)h_voff) + 1u) & 0xFFFEu;
        if (h_off == offset && h_vsz == size)
            return hdr;
    }
    return NULL;
}

/* Convert a level/ogeo buffer read inside mesh_omod_record_build using pOmodHdr */
static void swap_level_ogeo_buf(uint8_t *buf, size_t sz, const uint8_t *omod_hdr)
{
    uint16_t hdr_flags = 0, num_verts = 0, vtx_base_w = 0;
    memcpy(&hdr_flags, omod_hdr + 0x00, 2);
    memcpy(&num_verts, omod_hdr + 0x0C, 2);
    memcpy(&vtx_base_w, omod_hdr + 0x0E, 2);
    uint32_t n_ent = hdr_flags & PC_OGEO_HDR_ENT_COUNT_MASK;
    int flag6 = (hdr_flags >> 6) & 1;
    int flag7 = (hdr_flags >> 7) & 1;
    size_t stride = (flag6 == 0 && flag7 == 0) ? 6u : 8u;

    size_t cur = 0;
    for (uint32_t e = 0; e < n_ent; e++) {
        uint16_t eh = 0;
        memcpy(&eh, omod_hdr + 0x22 + (size_t)e * 0x16, 2);
        if (!(eh & PC_OGEO_ENT_SKIP_FLAG) && cur + 6 <= sz) {
            uint16_t n_polys = rd16be(buf + cur + 2);
            uint16_t comp_sz = rd16be(buf + cur + 4);
            swap16_span(buf, sz, cur, 3); /* f0, n_polys, comp_sz */
            cur += 6;
            if (comp_sz != 0) {
                /* LZ-compressed payload stays raw for codec_backref_decompress */
                cur += comp_sz;
            } else {
                for (uint32_t k = 0; k < n_polys && cur + 4 <= sz; k++) {
                    uint32_t lo16 = rd16be(buf + cur + 0);
                    uint32_t hi16 = rd16be(buf + cur + 2);
                    uint32_t nv = (lo16 | (hi16 << 16)) >> 27;
                    size_t rec_bytes = 4 + (size_t)nv * stride;
                    if (cur + rec_bytes > sz) {
                        rec_bytes = sz - cur;
                    }
                    swap16_span(buf, sz, cur, rec_bytes / 2);
                    cur += rec_bytes;
                }
            }
        }
    }
    /* Vertex geometry [vtx_base_w, vtx_base_w + num_verts * 6): s16[3] per vertex.
     * Trailing normals [vtx_base_w + num_verts * 6, sz): s8[3] raw bytes!
     * (mesh_omod_record_build always sets render_flags |= 0x80, so
     * dl_tri_quad_vertex_slot_emit reads s8[3] normals from pGeom->norms.) */
    if ((size_t)vtx_base_w < sz) {
        size_t vtx_bytes = (size_t)num_verts * 6u;
        size_t avail = sz - (size_t)vtx_base_w;
        if (vtx_bytes > avail) {
            vtx_bytes = avail;
        }
        swap16_span(buf, sz, vtx_base_w, vtx_bytes / 2u);
    }
}

/* ---------------- 5. Direct drive_ring_post_read wrapper ----------------- */

static int ends_with(const char *str, const char *suf)
{
    size_t sl = strlen(str), fl = strlen(suf);
    return sl >= fl && strcmp(str + sl - fl, suf) == 0;
}

extern uint8_t __real_drive_ring_post_read(void *async_reply, int32_t fd,
                                           int32_t offset, int32_t size, void *buf);
uint8_t __wrap_drive_ring_post_read(void *async_reply, int32_t fd,
                                    int32_t offset, int32_t size, void *buf)
{
    uint8_t ret = __real_drive_ring_post_read(async_reply, fd, offset, size, buf);
    if (resload_get_depth() > 0 || !buf || size <= 0)
        return ret;
    if (async_reply != NULL) {
        if (trace_enabled()) {
            char path[96] = "?";
            fd_resolve_path(fd, path, sizeof(path));
            fprintf(stderr, "[pc_asset] ASYNC drive_ring_post_read '%s' off=0x%x sz=%d\n",
                    path, offset, size);
        }
        return ret;
    }

    uint8_t *b = (uint8_t *)buf;
    size_t sz = (size_t)size;
    uint32_t bva = (uint32_t)(uintptr_t)buf;
    char path[96] = "?";
    fd_resolve_path(fd, path, sizeof(path));

    /* Case 1: txt_frontend / txt_game string table (drive_ring_xfer_request) */
    if (strncmp(path, "txt_", 4) == 0) {
        if (b == drive_dir_seg_count && offset == 0 && size == 0xC) {
            swap16_at(b, sz, 0x00); /* count */
            swap16_at(b, sz, 0x02); /* str_count */
            swap32_at(b, sz, 0x04); /* offsets[0] */
            swap32_at(b, sz, 0x08); /* offsets[1] */
            if (trace_enabled())
                fprintf(stderr, "[pc_asset] DriveDirSeg '%s' converted\n", path);
            return ret;
        }
        if (offset > 0) {
            /* Leading drive_xfer_str_count u16 offsets swapped; XOR stream raw! */
            swap16_span(b, sz, 0, drive_xfer_str_count);
            if (trace_enabled())
                fprintf(stderr, "[pc_asset] '%s' pool %u u16 offsets swapped (XOR stream raw)\n",
                        path, drive_xfer_str_count);
            return ret;
        }
    }

    /* Case 2: JPEG backdrops read directly by f5jpeg -> raw BE bytes! */
    if (strncmp(path, "backdrop/", 9) == 0 && sz >= 2 &&
        (offset > 0 || (b[0] == 0xFF && b[1] == 0xD8)))
        return ret;

    /* Case 3: level/toff & paged atlas idx 4-byte u32 offset reads */
    if (size == 4 && (strcmp(path, "level/toff") == 0 || strstr(path, "idx") != NULL)) {
        swap32_at(b, sz, 0);
        return ret;
    }

    /* Case 4: level/text compressed/uncompressed texture payloads -> raw BE */
    if (strcmp(path, "level/text") == 0)
        return ret;

    /* Case 5: level/ogeo inside mesh_omod_record_build (any thread/caller) */
    if (strcmp(path, "level/ogeo") == 0) {
        const uint8_t *omod_hdr = find_omod_hdr_for_ogeo((uint32_t)offset, (uint32_t)size);
        if (omod_hdr != NULL) {
            swap_level_ogeo_buf(b, sz, omod_hdr);
            return ret;
        }
    }

    /* Case 6: direct pnts / gsrf reads (mesh_entry_vertex_load & streaming) */
    if (ends_with(path, "/pnts")) {
        swap16_span(b, sz, 0, sz / 2);
        return ret;
    }
    if (ends_with(path, "/gsrf")) {
        swap32_span(b, sz, 0, sz / 4);
        return ret;
    }

    fprintf(stderr, "[pc_asset] UNHANDLED direct drive_ring_post_read '%s' off=0x%x sz=%d dst=0x%08x\n",
            path, offset, size, bva);
    pc_audit_note_unhandled_asset("drive_ring_post_read", path);
    return ret;
}

/* ---------------- 6. Direct rom_block_read_wait wrapper ------------------ */

extern void __real_rom_block_read_wait(int32_t romHandle, int32_t romOffsetBytes,
                                       int32_t byteCount, int32_t dstAddr);
void __wrap_rom_block_read_wait(int32_t romHandle, int32_t romOffsetBytes,
                                int32_t byteCount, int32_t dstAddr)
{
    __real_rom_block_read_wait(romHandle, romOffsetBytes, byteCount, dstAddr);
    if (byteCount <= 0 || dstAddr == 0) {
        return;
    }

    uint8_t *b = (uint8_t *)(uintptr_t)(uint32_t)dstAddr;
    size_t sz = (size_t)byteCount;
    char path[96] = "?";
    fd_resolve_path(romHandle, path, sizeof(path));

    if (strcmp(path, "level/text") == 0 && byteCount == 0x4C) {
        /* Rs3dReadBuf: 2 x u32 header words + 68 B raw BE palette/data.
         * When compressed (w1 & 0x100), swap u16 comp_size at off + 2. */
        swap32_span(b, sz, 0, 2);
        uint32_t w0, w1;
        memcpy(&w0, b + 0, 4);
        memcpy(&w1, b + 4, 4);
        if (w1 & PC_TEX_FLAG_COMPRESSED) {
            uint32_t fmt = (w0 >> 15) & 7u;
            int has_hi = ((w0 & PC_TEX_FLAG_HI_PAL_W0) != 0) || ((w1 & PC_TEX_FLAG_HI_PAL_W1) != 0);
            size_t off = (fmt == PC_TEX_FMT_CI4) ? (has_hi ? 0x48u : 0x38u) : 8u;
            swap16_at(b, sz, off + 2);
        }
        return;
    }
    if (ends_with(path, "/pvsd")) {
        /* Byte RLE stream for rle_zero_fill_writer -> raw */
        return;
    }
    if (strcmp(path, "level/tmpl") == 0) {
        /* LZ-compressed SithThing template -> raw (converted post-decompress) */
        return;
    }
    if (strcmp(path, "level/ogeo") == 0) {
        /* mesh_vertex_slot_alloc reads [vtx_off, vtx_end) from level/ogeo:
         *   [0, num_verts * 6)  = s16[3] collision vertices (bswap16)
         *   [num_verts * 6, sz) = s8[3] collision face normals (raw bytes!) */
        const uint8_t *omod_hdr = find_omod_hdr_for_ogeo_verts((uint32_t)romOffsetBytes, (uint32_t)byteCount);
        if (omod_hdr != NULL) {
            uint16_t num_verts = 0;
            memcpy(&num_verts, omod_hdr + 0x0C, 2);
            size_t vtx_bytes = (size_t)num_verts * 6u;
            if (vtx_bytes > sz) {
                vtx_bytes = sz;
            }
            swap16_span(b, sz, 0, vtx_bytes / 2u);
            return;
        }
        fprintf(stderr, "[pc_asset] WARN level/ogeo rom_block_read_wait unmatched off=0x%x sz=%d\n",
                romOffsetBytes, byteCount);
        swap16_span(b, sz, 0, sz / 2);
        return;
    }
    if (strcmp(path, "level/coll") == 0 ||
        strcmp(path, "level/keys") == 0 || ends_with(path, "/pnts")) {
        swap16_span(b, sz, 0, sz / 2);
        return;
    }
    if (strcmp(path, "level/koff") == 0 || strcmp(path, "level/cogs") == 0 ||
        ends_with(path, "/gsrf")) {
        swap32_span(b, sz, 0, sz / 4);
        return;
    }

    fprintf(stderr, "[pc_asset] UNHANDLED rom_block_read_wait '%s' off=0x%x sz=%d dst=0x%08x\n",
            path, romOffsetBytes, byteCount, (uint32_t)dstAddr);
    pc_audit_note_unhandled_asset("rom_block_read_wait", path);
}

/* ---------------- 7. Seamless 1-texel border padding for JPEG tile grids --
 * scene_bundle_build() splits 480x324 front backdrops into 12x9 independent
 * 40x36 RGBA16 tiles (and 240x162 back faces into 12x9 20x18 tiles) with
 * UV=[0 .. w-1] and no neighbor overlap. On upscaled HD displays with RT64
 * bilinear filtering, skipping the [w-1 .. w] inter-tile texel produces a
 * crisp 1px grid seam across every tile boundary (e.g. title artwork and
 * parchment menus).
 *
 * We pad each allocated tile to (cell_w + 4) x (cell_h + 2) (44x38 = 3344 B
 * <= 4096 B TMEM, 1672 texels <= 2048 LoadBlock limit), enable raw S10.5 UVs
 * (InstRec.flags |= 0x2000) with UV=[0.5 .. cell_w + 0.5] x [0.5 .. cell_h + 0.5],
 * and populate each tile's 1-pixel border from its decoded neighbors inside
 * __wrap_jpeg_decode_tile(). Zero edits to matching decomp sources. */

extern uint32_t texmat_table;
extern uint32_t inst_rec_tbl;
extern uint32_t os_running_thread;
extern void *heap_alloc(int32_t size, uint8_t flags);
extern void record_grid_emit_dispatch(void *node, uint32_t src_a, uint32_t src_b, uint8_t do_b);

#define TILEPAD_MAX_GRIDS 16
#define TILEPAD_MAX_TILES 108

typedef struct {
    int in_use;
    int cols;
    int rows;
    int cell_w;
    int cell_h;
    int pad_w;
    int pad_h;
    uint16_t inst_idx[TILEPAD_MAX_TILES];
    uint32_t tile_tex_off[TILEPAD_MAX_TILES];
    uint8_t  filled[TILEPAD_MAX_TILES];
    uint16_t *canvas; /* host-allocated (cols*cell_w) * (rows*cell_h) BE RGBA5551 */
} pc_tilepad_grid_t;

static pthread_mutex_t g_tilepad_mu = PTHREAD_MUTEX_INITIALIZER;
static pc_tilepad_grid_t g_tilepad_grids[TILEPAD_MAX_GRIDS];
static int g_tilepad_next_slot = 0;
static volatile uint32_t g_tilepad_build_owner = 0;

static void tilepad_write_tile_locked(const pc_tilepad_grid_t *grid, int col, int row)
{
    int cols = grid->cols;
    int rows = grid->rows;
    int total_w = cols * grid->cell_w;
    int total_h = rows * grid->cell_h;
    uint32_t dst_addr = grid->tile_tex_off[row * cols + col];
    if (!dst_addr || !grid->canvas) {
        return;
    }
    uint16_t *dst16 = (uint16_t *)(uintptr_t)dst_addr;
    int min_x = col * grid->cell_w;
    int max_x = min_x + grid->cell_w - 1;
    int min_y = row * grid->cell_h;
    int max_y = min_y + grid->cell_h - 1;

    for (int ty = 0; ty < grid->pad_h; ty++) {
        int sy0 = min_y + ty - 1;
        if (sy0 < 0) {
            sy0 = 0;
        }
        if (sy0 >= total_h) {
            sy0 = total_h - 1;
        }
        int nrow = sy0 / grid->cell_h;
        int row_base = ty * grid->pad_w;
        int swiz = (ty & 1) * 2;
        for (int tx = 0; tx < grid->pad_w; tx++) {
            int sx = min_x + tx - 1;
            int sy = sy0;
            if (sx < 0) {
                sx = 0;
            }
            if (sx >= total_w) {
                sx = total_w - 1;
            }
            int ncol = sx / grid->cell_w;
            if (!grid->filled[nrow * cols + ncol]) {
                if (sx < min_x) {
                    sx = min_x;
                }
                else if (sx > max_x) sx = max_x;
                if (sy < min_y) {
                    sy = min_y;
                }
                else if (sy > max_y) sy = max_y;
            }
            dst16[row_base + (tx ^ swiz)] = grid->canvas[sy * total_w + sx];
        }
    }
}

static int tilepad_upgrade_and_register_grid(const int16_t *tex_ids, int cols, int rows,
                                             int cell_w, int cell_h, int pad_w, int pad_h)
{
    int n = cols * rows;
    if (n <= 0 || n > TILEPAD_MAX_TILES || !texmat_table || !inst_rec_tbl) {
        return 0;
    }

    uint16_t tmp_inst[TILEPAD_MAX_TILES];
    uint32_t tmp_off[TILEPAD_MAX_TILES];
    const uint8_t *tmat = (const uint8_t *)(uintptr_t)texmat_table;
    uint8_t *irec = (uint8_t *)(uintptr_t)inst_rec_tbl;

    /* Count how many InstRecs still need padded buffers (shared b000..b107 may
     * already be upgraded by an earlier scene_bundle_build call). */
    int need_alloc = 0;
    for (int i = 0; i < n; i++) {
        uint16_t tid = (uint16_t)tex_ids[i];
        uint16_t inst_idx;
        memcpy(&inst_idx, tmat + (size_t)tid * 4u + 2u, 2);
        uint8_t *r = irec + (size_t)inst_idx * 0x28u;
        uint32_t rflags;
        memcpy(&rflags, r + 0x00, 4);
        if ((rflags & 7u) != 2u) {
            return 0;
        }
        tmp_inst[i] = inst_idx;
        if (!((rflags & 0x2000u) && r[4] == (uint8_t)pad_w && r[5] == (uint8_t)pad_h)) {
            need_alloc++;
        }
    }

    size_t canvas_px = (size_t)(cols * cell_w) * (size_t)(rows * cell_h);
    uint16_t *prealloc_canvas = (uint16_t *)calloc(canvas_px, sizeof(uint16_t));
    if (!prealloc_canvas) {
        return 0;
    }

    size_t tile_stride = (((size_t)pad_w * (size_t)pad_h * 2u) + 15u) & ~15u;
    uint32_t pool_cursor = 0;
    if (need_alloc > 0) {
        size_t total_bytes = (size_t)need_alloc * tile_stride + 16u;
        void *raw = heap_alloc((int32_t)total_bytes, 0u);
        if (!raw) {
            free(prealloc_canvas);
            return 0;
        }
        memset(raw, 0, total_bytes);
        pool_cursor = ((uint32_t)(uintptr_t)raw + 15u) & ~15u;
    }

    for (int i = 0; i < n; i++) {
        uint8_t *r = irec + (size_t)tmp_inst[i] * 0x28u;
        uint32_t rflags, roff;
        memcpy(&rflags, r + 0x00, 4);
        memcpy(&roff,   r + 0x08, 4);
        if (!((rflags & 0x2000u) && r[4] == (uint8_t)pad_w && r[5] == (uint8_t)pad_h)) {
            rflags |= 0x2000u;
            roff = pool_cursor;
            pool_cursor += (uint32_t)tile_stride;
            memcpy(r + 0x00, &rflags, 4);
            r[4] = (uint8_t)pad_w;
            r[5] = (uint8_t)pad_h;
            memcpy(r + 0x08, &roff, 4);
        }
        tmp_off[i] = roff;
    }

    pthread_mutex_lock(&g_tilepad_mu);
    int slot = -1;
    for (int s = 0; s < TILEPAD_MAX_GRIDS; s++) {
        if (g_tilepad_grids[s].in_use &&
            g_tilepad_grids[s].tile_tex_off[0] == tmp_off[0]) {
            /* If the exact same tile grid (all inst_idx + tile_tex_off + dims)
             * is already tracked (e.g. shared b000..b107), keep it as-is.
             * Otherwise the guest heap recycled tmp_off[0]: refresh this slot
             * in place instead of leaving stale inst_idx/filled/canvas data. */
            if (g_tilepad_grids[s].cols == cols && g_tilepad_grids[s].rows == rows &&
                g_tilepad_grids[s].cell_w == cell_w && g_tilepad_grids[s].cell_h == cell_h &&
                memcmp(g_tilepad_grids[s].inst_idx, tmp_inst, (size_t)n * sizeof(uint16_t)) == 0 &&
                memcmp(g_tilepad_grids[s].tile_tex_off, tmp_off, (size_t)n * sizeof(uint32_t)) == 0) {
                pthread_mutex_unlock(&g_tilepad_mu);
                free(prealloc_canvas);
                return 1;
            }
            slot = s;
            break;
        }
    }
    if (slot < 0) {
        for (int s = 0; s < TILEPAD_MAX_GRIDS; s++) {
            if (!g_tilepad_grids[s].in_use) {
                slot = s;
                break;
            }
        }
    }
    if (slot < 0) {
        slot = g_tilepad_next_slot;
        g_tilepad_next_slot = (g_tilepad_next_slot + 1) % TILEPAD_MAX_GRIDS;
    }
    pc_tilepad_grid_t *g = &g_tilepad_grids[slot];
    free(g->canvas);
    g->canvas = prealloc_canvas;
    g->in_use = 1;
    g->cols = cols;
    g->rows = rows;
    g->cell_w = cell_w;
    g->cell_h = cell_h;
    g->pad_w = pad_w;
    g->pad_h = pad_h;
    memcpy(g->inst_idx, tmp_inst, (size_t)n * sizeof(uint16_t));
    memcpy(g->tile_tex_off, tmp_off, (size_t)n * sizeof(uint32_t));
    memset(g->filled, 0, sizeof(g->filled));
    pthread_mutex_unlock(&g_tilepad_mu);
    return 1;
}

static void tilepad_patch_quad_uvs(uint8_t *quad_base, int n_quads, int cell_w, int cell_h)
{
    int16_t u0 = 16; /* 0.5 in S10.5 */
    int16_t v0 = 16;
    int16_t u1 = (int16_t)(cell_w * 32 + 16);
    int16_t v1 = (int16_t)(cell_h * 32 + 16);
    for (int i = 0; i < n_quads; i++) {
        int16_t *uv = (int16_t *)(quad_base + (size_t)i * 0x28u + 0x14u);
        for (int k = 0; k < 4; k++) {
            uv[k * 2 + 0] = (uv[k * 2 + 0] == 0) ? u0 : u1;
            uv[k * 2 + 1] = (uv[k * 2 + 1] == 0) ? v0 : v1;
        }
    }
}

extern void __real_record_emit_driver(int32_t emitRecordPtrWord);
void __wrap_record_emit_driver(int32_t emitRecordPtrWord)
{
    if (g_tilepad_build_owner != 0 && g_tilepad_build_owner == os_running_thread) {
        return; /* Deferred until after padded InstRec + quad UV patching. */
    }
    __real_record_emit_driver(emitRecordPtrWord);
}

extern void *__real_scene_bundle_build(int32_t pBundleNameStr, int32_t gridArgWord,
                                       uint16_t totalWidthWord, uint16_t totalHeightWord,
                                       uint16_t cellWidthWord, uint16_t cellHeightWord,
                                       uint8_t emitRecordFlagByte, int32_t nodeFlagsWord);
void *__wrap_scene_bundle_build(int32_t pBundleNameStr, int32_t gridArgWord,
                                uint16_t totalWidthWord, uint16_t totalHeightWord,
                                uint16_t cellWidthWord, uint16_t cellHeightWord,
                                uint8_t emitRecordFlagByte, int32_t nodeFlagsWord)
{
    int cols = (cellWidthWord > 0) ? (int)(totalWidthWord / cellWidthWord) : 0;
    int rows = (cellHeightWord > 0) ? (int)(totalHeightWord / cellHeightWord) : 0;
    int bw = cellWidthWord >> 1;
    int bh = cellHeightWord >> 1;
    int eligible = (cols > 0 && rows > 0 && cols * rows <= TILEPAD_MAX_TILES &&
                    cols * (int)cellWidthWord == (int)totalWidthWord &&
                    rows * (int)cellHeightWord == (int)totalHeightWord &&
                    (cellWidthWord & 3) == 0 && bw > 0 && (bw & 3) == 0 && bh > 0 &&
                    ((int)(cellWidthWord + 4) * (int)(cellHeightWord + 2)) <= 2048);

    if (!eligible) {
        return __real_scene_bundle_build(pBundleNameStr, gridArgWord,
                                         totalWidthWord, totalHeightWord,
                                         cellWidthWord, cellHeightWord,
                                         emitRecordFlagByte, nodeFlagsWord);
    }

    uint32_t prev_owner = g_tilepad_build_owner;
    g_tilepad_build_owner = os_running_thread;
    void *bundle = __real_scene_bundle_build(pBundleNameStr, gridArgWord,
                                             totalWidthWord, totalHeightWord,
                                             cellWidthWord, cellHeightWord,
                                             0u, nodeFlagsWord);
    g_tilepad_build_owner = prev_owner;

    if (bundle != NULL) {
        uint8_t *b = (uint8_t *)bundle;
        int n = cols * rows;
        if (tilepad_upgrade_and_register_grid((const int16_t *)(b + 0x3248), cols, rows,
                                              (int)cellWidthWord, (int)cellHeightWord,
                                              (int)cellWidthWord + 4, (int)cellHeightWord + 2)) {
            tilepad_patch_quad_uvs(b + 0x1088, n, (int)cellWidthWord, (int)cellHeightWord);
        }
        if (tilepad_upgrade_and_register_grid((const int16_t *)(b + 0x3320), cols, rows,
                                              bw, bh, bw + 4, bh + 2)) {
            tilepad_patch_quad_uvs(b + 0x2168, n, bw, bh);
        }
        if (emitRecordFlagByte != 0) {
            record_grid_emit_dispatch(bundle, (uint32_t)pBundleNameStr,
                                      (uint32_t)gridArgWord, 1u);
        }
        for (int j = 0; j < 2; j++) {
            for (int i = 0; i < 9; i++) {
                __real_record_emit_driver((int32_t)(uintptr_t)(b + 0x488 + j * 0x264 + i * 0x44));
            }
        }
    }
    return bundle;
}

/* ---------------- 8. JPEG decoded 16-bit tile byte-order converter -------
 * f5jpeg.c jpeg_decode_tile() writes out_fmt==4/5 as raw u8 bytes, and
 * out_fmt==2 (RGBA5551/ARGB1555) as host-LE u16 pixels. Convert out_fmt==2
 * tiles to big-endian bytes so 100% of textures in RDRAM use uniform raw
 * linear big-endian byte order for RT64 TMEM loads (and for coldtbl_tex.c
 * case-2 ARGB1555 byte readers when swizzle==0). */
extern int32_t __real_jpeg_decode_tile(void *ctx, uint8_t *dst, uint8_t swizzle);
int32_t __wrap_jpeg_decode_tile(void *ctx, uint8_t *dst, uint8_t swizzle)
{
    if (swizzle != 0 && ctx != NULL && dst != NULL && inst_rec_tbl != 0) {
        const uint8_t *c = (const uint8_t *)ctx;
        uint8_t param_w = c[0];
        uint8_t param_h = c[1];
        uint8_t out_fmt = c[3];
        if (out_fmt == PC_JPEG_FMT_RGBA5551 && param_w > 0 && param_h > 0) {
            uint32_t dst_addr = (uint32_t)(uintptr_t)dst;
            int found_slot = -1, found_idx = -1;
            pthread_mutex_lock(&g_tilepad_mu);
            const uint8_t *irec = (const uint8_t *)(uintptr_t)inst_rec_tbl;
            for (int s = 0; s < TILEPAD_MAX_GRIDS && found_slot < 0; s++) {
                pc_tilepad_grid_t *g = &g_tilepad_grids[s];
                if (!g->in_use || g->cell_w != (int)param_w || g->cell_h != (int)param_h)
                    continue;
                int n = g->cols * g->rows;
                for (int i = 0; i < n; i++) {
                    if (g->tile_tex_off[i] == dst_addr) {
                        const uint8_t *r = irec + (size_t)g->inst_idx[i] * PC_INST_REC_STRIDE;
                        uint32_t rflags;
                        memcpy(&rflags, r + 0x00, 4);
                        /* Note: tier0_slot_pump() swaps r0->tex_off <-> r1->tex_off
                         * between two padded bundles on page flips, so check the
                         * InstRec's padded signature without requiring r->tex_off == dst_addr. */
                        if (rflags != PC_ASSET_END_U32 && (rflags & PC_INST_FLAG_UV_PRESCALED) &&
                            r[4] == (uint8_t)g->pad_w && r[5] == (uint8_t)g->pad_h) {
                            found_slot = s;
                            found_idx = i;
                        }
                        break;
                    }
                }
            }
            pthread_mutex_unlock(&g_tilepad_mu);

            if (found_slot >= 0) {
                size_t count = (size_t)param_w * (size_t)param_h;
                uint16_t tmp_tile[2048];
                if (count <= 2048u) {
                    int32_t ret = __real_jpeg_decode_tile(ctx, (uint8_t *)tmp_tile, swizzle);
                    if (ret != 0) {
                        if (pc_decompcharge_on()) {
                            pc_hle_charge_add((uint64_t)count * pc_jpegcharge_k() / 1000ull);
                        }
                        swap16_span((uint8_t *)tmp_tile, count * 2u, 0, count);
                        pthread_mutex_lock(&g_tilepad_mu);
                        pc_tilepad_grid_t *g = &g_tilepad_grids[found_slot];
                        if (g->in_use && g->canvas != NULL &&
                            g->tile_tex_off[found_idx] == dst_addr) {
                            int cols = g->cols;
                            int rows = g->rows;
                            int col = found_idx % cols;
                            int row = found_idx / cols;
                            int total_w = cols * g->cell_w;
                            if (found_idx == 0) {
                                memset(g->filled, 0, sizeof(g->filled));
                            }
                            /* Unswizzle decoded tile into flat host canvas. */
                            for (int y = 0; y < g->cell_h; y++) {
                                int swiz = (y & 1) * 2;
                                int src_row = y * g->cell_w;
                                uint16_t *canv_row = g->canvas + (size_t)(row * g->cell_h + y) * (size_t)total_w + (size_t)(col * g->cell_w);
                                for (int x = 0; x < g->cell_w; x++) {
                                    canv_row[x] = tmp_tile[src_row + (x ^ swiz)];
                                }
                            }
                            g->filled[found_idx] = 1;
                            /* Rewrite this tile and any already-filled 8-neighbors with exact 1px overlap. */
                            for (int dy = -1; dy <= 1; dy++) {
                                int ny = row + dy;
                                if (ny < 0 || ny >= rows) {
                                    continue;
                                }
                                for (int dx = -1; dx <= 1; dx++) {
                                    int nx = col + dx;
                                    if (nx < 0 || nx >= cols) {
                                        continue;
                                    }
                                    if (g->filled[ny * cols + nx]) {
                                        tilepad_write_tile_locked(g, nx, ny);
                                    }
                                }
                            }
                        }
                        pthread_mutex_unlock(&g_tilepad_mu);
                    }
                    return ret;
                }
            }
        }
    }

    int32_t ret = __real_jpeg_decode_tile(ctx, dst, swizzle);
    if (ret != 0 && ctx != NULL && pc_decompcharge_on()) {
        const uint8_t *c = (const uint8_t *)ctx;
        uint64_t px = (uint64_t)c[0] * (uint64_t)c[1];
        if (px) {
            pc_hle_charge_add(px * pc_jpegcharge_k() / 1000ull); /* [decompcharge] */
        }
    }
    if (ret != 0 && ctx != NULL && dst != NULL) {
        const uint8_t *c = (const uint8_t *)ctx;
        uint8_t param_w = c[0];
        uint8_t param_h = c[1];
        uint8_t out_fmt = c[3];
        if (out_fmt == PC_JPEG_FMT_RGBA5551 && param_w > 0 && param_h > 0) {
            size_t count = (size_t)param_w * (size_t)param_h;
            swap16_span(dst, count * 2u, 0, count);
        }
    }
    return ret;
}

/* [pc_port state] Save/restore asset endian-conversion host state:
 * full per-fiber s_resload_depth[] table, in-flight g_dma_slots[],
 * active g_tilepad_grids[] (metadata + canvases), and fd path cache reset.
 * Backward-compatible with legacy v1 payloads (136 B). */
#define PC_ASSET_WIRE_MAGIC_V2 0x41535432u /* "AST2" */

int pc_asset_endian_state_rw(int save, void *buf, unsigned int *io_len)
{
    typedef struct {
        int32_t in_res_load;
        uint32_t pad0;
        struct {
            uint32_t cart_addr;
            uint32_t len;
            uint64_t buf;
        } slots[8];
    } asset_wire_v1_t;

    typedef struct {
        int32_t  in_use;
        int32_t  cols;
        int32_t  rows;
        int32_t  cell_w;
        int32_t  cell_h;
        int32_t  pad_w;
        int32_t  pad_h;
        uint32_t canvas_bytes;
        uint16_t inst_idx[TILEPAD_MAX_TILES];
        uint32_t tile_tex_off[TILEPAD_MAX_TILES];
        uint8_t  filled[TILEPAD_MAX_TILES];
    } tilepad_wire_t;

    typedef struct {
        uint32_t magic;
        uint32_t tilepad_next_slot;
        uint32_t tilepad_build_owner;
        uint32_t pad0;
        struct {
            uint32_t cart_addr;
            uint32_t len;
            uint64_t buf;
        } slots[8];
        struct {
            uint64_t tid;
            int32_t  depth;
            int32_t  pad;
        } resload[PC_RESLOAD_SLOTS];
        tilepad_wire_t grids[TILEPAD_MAX_GRIDS];
    } asset_wire_v2_t;

    pthread_mutex_lock(&g_dma_mu);
    pthread_mutex_lock(&g_tilepad_mu);

    if (save) {
        size_t canvas_total = 0;
        for (int s = 0; s < TILEPAD_MAX_GRIDS; s++) {
            const pc_tilepad_grid_t *g = &g_tilepad_grids[s];
            if (g->in_use && g->canvas && g->cols > 0 && g->rows > 0 &&
                g->cell_w > 0 && g->cell_h > 0) {
                canvas_total += (size_t)(g->cols * g->cell_w) *
                                (size_t)(g->rows * g->cell_h) * sizeof(uint16_t);
            }
        }
        unsigned int need = (unsigned int)(sizeof(asset_wire_v2_t) + canvas_total);
        if (!buf) {
            if (io_len) {
                *io_len = need;
            }
            pthread_mutex_unlock(&g_tilepad_mu);
            pthread_mutex_unlock(&g_dma_mu);
            return 0;
        }
        if (!io_len || *io_len < need) {
            pthread_mutex_unlock(&g_tilepad_mu);
            pthread_mutex_unlock(&g_dma_mu);
            return -1;
        }
        asset_wire_v2_t w;
        memset(&w, 0, sizeof(w));
        w.magic = PC_ASSET_WIRE_MAGIC_V2;
        w.tilepad_next_slot = (uint32_t)g_tilepad_next_slot;
        w.tilepad_build_owner = g_tilepad_build_owner;
        for (int i = 0; i < 8; i++) {
            w.slots[i].cart_addr = g_dma_slots[i].cart_addr;
            w.slots[i].len = g_dma_slots[i].len;
            w.slots[i].buf = (uint64_t)(uintptr_t)g_dma_slots[i].buf;
        }
        for (int i = 0; i < PC_RESLOAD_SLOTS; i++) {
            w.resload[i].tid = (uint64_t)s_resload_depth[i].tid;
            w.resload[i].depth = s_resload_depth[i].depth;
        }
        uint8_t *tail = (uint8_t *)buf + sizeof(asset_wire_v2_t);
        for (int s = 0; s < TILEPAD_MAX_GRIDS; s++) {
            const pc_tilepad_grid_t *g = &g_tilepad_grids[s];
            if (!g->in_use) {
                continue;
            }
            tilepad_wire_t *gw = &w.grids[s];
            gw->in_use = 1;
            gw->cols = g->cols;
            gw->rows = g->rows;
            gw->cell_w = g->cell_w;
            gw->cell_h = g->cell_h;
            gw->pad_w = g->pad_w;
            gw->pad_h = g->pad_h;
            memcpy(gw->inst_idx, g->inst_idx, sizeof(gw->inst_idx));
            memcpy(gw->tile_tex_off, g->tile_tex_off, sizeof(gw->tile_tex_off));
            memcpy(gw->filled, g->filled, sizeof(gw->filled));
            if (g->canvas && g->cols > 0 && g->rows > 0 && g->cell_w > 0 && g->cell_h > 0) {
                size_t cb = (size_t)(g->cols * g->cell_w) *
                            (size_t)(g->rows * g->cell_h) * sizeof(uint16_t);
                gw->canvas_bytes = (uint32_t)cb;
                memcpy(tail, g->canvas, cb);
                tail += cb;
            }
        }
        memcpy(buf, &w, sizeof(w));
        pthread_mutex_unlock(&g_tilepad_mu);
        pthread_mutex_unlock(&g_dma_mu);
        *io_len = need;
        return 0;
    }

    /* Restore path: supports both v2 (AST2) and legacy v1 payloads */
    if (!buf || !io_len || *io_len < sizeof(asset_wire_v1_t)) {
        pthread_mutex_unlock(&g_tilepad_mu);
        pthread_mutex_unlock(&g_dma_mu);
        return -1;
    }
    uint32_t hdr_magic = 0;
    memcpy(&hdr_magic, buf, sizeof(hdr_magic));

    /* Always reset existing tilepad allocations before restoring */
    for (int s = 0; s < TILEPAD_MAX_GRIDS; s++) {
        free(g_tilepad_grids[s].canvas);
        memset(&g_tilepad_grids[s], 0, sizeof(g_tilepad_grids[s]));
    }
    g_tilepad_next_slot = 0;
    g_tilepad_build_owner = 0;
    memset(s_fd_cache, 0, sizeof(s_fd_cache));

    if (*io_len >= sizeof(asset_wire_v2_t) && hdr_magic == PC_ASSET_WIRE_MAGIC_V2) {
        asset_wire_v2_t w;
        memcpy(&w, buf, sizeof(w));
        memset(s_resload_depth, 0, sizeof(s_resload_depth));
        for (int i = 0; i < PC_RESLOAD_SLOTS; i++) {
            s_resload_depth[i].tid = (uintptr_t)w.resload[i].tid;
            s_resload_depth[i].depth = w.resload[i].depth;
        }
        for (int i = 0; i < 8; i++) {
            g_dma_slots[i].cart_addr = w.slots[i].cart_addr;
            g_dma_slots[i].len = w.slots[i].len;
            g_dma_slots[i].buf = (uint8_t *)(uintptr_t)w.slots[i].buf;
        }
        g_tilepad_next_slot = (int)(w.tilepad_next_slot % TILEPAD_MAX_GRIDS);
        g_tilepad_build_owner = w.tilepad_build_owner;

        const uint8_t *tail = (const uint8_t *)buf + sizeof(asset_wire_v2_t);
        size_t rem = (size_t)*io_len - sizeof(asset_wire_v2_t);
        for (int s = 0; s < TILEPAD_MAX_GRIDS; s++) {
            const tilepad_wire_t *gw = &w.grids[s];
            if (!gw->in_use) {
                continue;
            }
            if (gw->canvas_bytes > rem) {
                break;
            }
            pc_tilepad_grid_t *g = &g_tilepad_grids[s];
            g->in_use = 1;
            g->cols = gw->cols;
            g->rows = gw->rows;
            g->cell_w = gw->cell_w;
            g->cell_h = gw->cell_h;
            g->pad_w = gw->pad_w;
            g->pad_h = gw->pad_h;
            memcpy(g->inst_idx, gw->inst_idx, sizeof(g->inst_idx));
            memcpy(g->tile_tex_off, gw->tile_tex_off, sizeof(g->tile_tex_off));
            memcpy(g->filled, gw->filled, sizeof(g->filled));
            if (gw->canvas_bytes > 0) {
                g->canvas = (uint16_t *)malloc(gw->canvas_bytes);
                if (g->canvas) {
                    memcpy(g->canvas, tail, gw->canvas_bytes);
                } else {
                    g->in_use = 0;
                }
                tail += gw->canvas_bytes;
                rem -= gw->canvas_bytes;
            }
        }
    } else {
        asset_wire_v1_t w;
        memcpy(&w, buf, sizeof(w));
        memset(s_resload_depth, 0, sizeof(s_resload_depth));
        if (w.in_res_load > 0) {
            resload_add_depth(w.in_res_load);
        }
        for (int i = 0; i < 8; i++) {
            g_dma_slots[i].cart_addr = w.slots[i].cart_addr;
            g_dma_slots[i].len = w.slots[i].len;
            g_dma_slots[i].buf = (uint8_t *)(uintptr_t)w.slots[i].buf;
        }
    }

    pthread_mutex_unlock(&g_tilepad_mu);
    pthread_mutex_unlock(&g_dma_mu);
    return 0;
}
