/* pc_savestate.c — Save states (Semantic World Snapshots IJWORLD1 + legacy VM IJPCSTAT). */
#define _GNU_SOURCE
#include "pc_savestate.h"
#include "pc_worldsnap.h"
#include "pc_gfx.h"
#include "pc_hle.h"
#include "pc_persistence.h"

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#else
#include <unistd.h>
#endif

/* Exported by pc_hle_thread.c and pc_hle_spdma.c (same pc_substrate archive). */
extern uint64_t pc_hle_fiber_code_anchor(void);
extern int pc_hle_thread_state_save(uint8_t **out_buf, size_t *out_len);
extern int pc_hle_thread_state_load(const uint8_t *buf, size_t len);
extern uint64_t pc_hle_virtual_tick(void);
extern int pc_spdma_state_rw(int save, void *buf, unsigned int *io_len);

#define PC_STATE_MAGIC   "IJPCSTAT"
#define PC_STATE_VERSION 1u
#ifdef _WIN32
#define PC_STATE_PLATFORM 2u /* win_x64 */
#else
#define PC_STATE_PLATFORM 1u /* linux_x64 */
#endif

typedef struct {
    char     magic[8];
    uint32_t version;
    uint32_t platform;
    uint32_t ram_bytes;
    uint32_t vi_ticks;
    uint64_t virt_tick;
    uint64_t code_anchor;
    char     elf_sha256[64];
    uint32_t payload_len;
    uint32_t payload_crc32;
    uint32_t reserved[4];
} pc_state_file_hdr_t;

typedef struct {
    uint32_t boot_len;
    uint32_t spdma_len;
    uint32_t thread_len;
    uint32_t mem_region_count;
    uint32_t cop0_compare;
    uint32_t cop0_fcr31;
    uint32_t cop0_gp;
    uint32_t cop0_status;
} pc_state_payload_hdr_t;

typedef struct {
    uint32_t va;
    uint32_t len;
} pc_mem_region_t;

/* All fixed guest memory regions outside RDRAM (0x80000000). */
static const pc_mem_region_t kFixedRegions[] = {
    /* Main KUSEG .main.data + .bss_4006*..0x40081d4c + headroom */
    { 0x40044C00u, 0x0003F400u },
    /* Overlay KUSEG .ovl.data + BSS..0x410be618 + headroom */
    { 0x410B49B0u, 0x0000F650u },
    /* SP DMEM/IMEM (KUSEG shadow used by pc_hle_spdma.c + KSEG1 view) */
    { 0x44000000u, 0x00001000u },
    { 0x44100000u, 0x00001000u },
    { 0xA4000000u, 0x00002000u },
    /* Hardware MMIO register pages (KSEG1) */
    { 0xA4040000u, 0x00000040u }, /* SP */
    { 0xA4080000u, 0x00000020u }, /* SP PC */
    { 0xA4100000u, 0x00000040u }, /* DPC */
    { 0xA4300000u, 0x00000020u }, /* MI */
    { 0xA4400000u, 0x00000040u }, /* VI */
    { 0xA4500000u, 0x00000020u }, /* AI */
    { 0xA4600000u, 0x00000040u }, /* PI */
    { 0xA4800000u, 0x00000020u }, /* SI */
    /* KUSEG MMIO mirrors (0x44xxxxxx) */
    { 0x44040000u, 0x00000040u },
    { 0x44080000u, 0x00000020u },
    { 0x44300000u, 0x00000020u },
    { 0x44400000u, 0x00000040u },
    { 0x44500000u, 0x00000020u },
    { 0x44600000u, 0x00000040u },
    { 0x44800000u, 0x00000020u },
};

static pc_savestate_hooks_t g_hooks;

/* Thread-safe request + completion queue (draw thread <-> scheduler thread). */
static pthread_mutex_t g_req_mu = PTHREAD_MUTEX_INITIALIZER;
static volatile int g_req_pending_flag;
static int  g_req_kind;        /* 0=none, 1=save, 2=load */
static int  g_req_slot = -1;
static char g_req_path[1024];

static int  g_res_ready;
static int  g_res_error;
static char g_res_msg[256];

static uint32_t crc32_calc(const uint8_t *data, size_t len)
{
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++)
            crc = (crc >> 1) ^ (0xEDB88320u & (uint32_t)-(int32_t)(crc & 1u));
    }
    return ~crc;
}

static void ensure_parent_dir(const char *path)
{
    char buf[1024];
    size_t len = strlen(path);
    if (len == 0 || len >= sizeof(buf))
        return;
    memcpy(buf, path, len + 1);
    for (char *p = buf + 1; *p; p++) {
        if (*p == '/' || *p == '\\') {
#ifdef _WIN32
            if (p == buf + 2 && buf[1] == ':')
                continue;
#endif
            char sep = *p;
            *p = 0;
#ifdef _WIN32
            _mkdir(buf);
#else
            mkdir(buf, 0777);
#endif
            *p = sep;
        }
    }
}

static int atomic_write_file(const char *path, const uint8_t *data, size_t len)
{
    char tmp[1088];
    if (strlen(path) + 5 >= sizeof(tmp))
        return -1;
    snprintf(tmp, sizeof(tmp), "%s.tmp", path);
    ensure_parent_dir(path);
    FILE *f = fopen(tmp, "wb");
    if (!f)
        return -1;
    if (fwrite(data, 1, len, f) != len || fflush(f) != 0) {
        fclose(f);
        remove(tmp);
        return -1;
    }
    if (fclose(f) != 0) {
        remove(tmp);
        return -1;
    }
#ifdef _WIN32
    if (!MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING)) {
        remove(tmp);
        return -1;
    }
#else
    if (rename(tmp, path) != 0) {
        unlink(tmp);
        return -1;
    }
#endif
    return 0;
}

void pc_savestate_register_hooks(const pc_savestate_hooks_t *hooks)
{
    if (hooks)
        g_hooks = *hooks;
    else
        memset(&g_hooks, 0, sizeof(g_hooks));
}

void pc_state_slot_path(const char *data_dir, int slot, char *out, unsigned out_sz)
{
    if (!out || !out_sz) {
        return;
    }
    if (slot < 0) {
        slot = 0;
    }
    if (slot > 9) {
        slot = 9;
    }
    char dir[512];
    if (data_dir && data_dir[0])
        snprintf(dir, sizeof(dir), "%s", data_dir);
    else
        pc_persist_default_data_dir(dir, sizeof(dir));
    snprintf(out, out_sz, "%s/states/slot_%d.ck", dir, slot);
}

static const char *const kWsLevelNames[17] = {
    "Canyonlands",
    "Babylon",
    "Tian Shan",
    "Shambala Sanctuary",
    "Palawan Lagoon",
    "Palawan Volcano",
    "Palawan Temple",
    "Jeep Trek",
    "Teotihuacan",
    "Olmec's Valley",
    "V.I.P. Freighter",
    "Nub's Tomb",
    "Infernal Machine",
    "King Solomon's Mines",
    "Return to Peru",
    "Aetherium",
    "Peru (Bonus)",
};

const char *pc_worldsnap_level_name(uint32_t level_id)
{
    if (level_id < 17u)
        return kWsLevelNames[level_id];
    return "Unknown Level";
}

int pc_worldsnap_peek_header(const char *path, pc_worldsnap_hdr_t *out_hdr)
{
    if (!path || !path[0]) {
        return 0;
    }
    FILE *f = fopen(path, "rb");
    if (!f) {
        return 0;
    }
    pc_worldsnap_hdr_t hdr;
    size_t got = fread(&hdr, 1, sizeof(hdr), f);
    fclose(f);
    if (got != sizeof(hdr) || memcmp(hdr.magic, PC_WORLDSNAP_MAGIC, 8) != 0 ||
        hdr.version != PC_WORLDSNAP_VERSION || hdr.level_id >= 17u)
        return 0;
    hdr.level_name[sizeof(hdr.level_name) - 1] = '\0';
    if (out_hdr) {
        *out_hdr = hdr;
    }
    return 1;
}

int pc_state_peek_header(const char *path, uint32_t *vi_out, uint32_t *ram_out)
{
    if (!path || !path[0]) {
        return 0;
    }
    pc_worldsnap_hdr_t whdr;
    if (pc_worldsnap_peek_header(path, &whdr)) {
        if (vi_out) {
            *vi_out = whdr.cur_frame;
        }
        if (ram_out) {
            *ram_out = 0u;
        }
        return 2; /* 2 = cross-version Semantic World Snapshot (IJWORLD1) */
    }
    FILE *f = fopen(path, "rb");
    if (!f) {
        return 0;
    }
    pc_state_file_hdr_t hdr;
    size_t got = fread(&hdr, 1, sizeof(hdr), f);
    fclose(f);
    if (got != sizeof(hdr) || memcmp(hdr.magic, PC_STATE_MAGIC, 8) != 0 ||
        hdr.version != PC_STATE_VERSION)
        return 0;
    if (vi_out) {
        *vi_out = hdr.vi_ticks;
    }
    if (ram_out) {
        *ram_out = hdr.ram_bytes;
    }
    return 1; /* 1 = legacy VM snapshot (IJPCSTAT) */
}

int pc_savestate_save_file(const char *path, char *err_buf, size_t err_sz)
{
    if (!path || !path[0]) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "empty path");
        }
        return -1;
    }
    if (!g_hooks.boot_state_save || !g_hooks.get_ram_bytes) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "save state hooks not registered");
        }
        return -1;
    }

    uint32_t ram_bytes = g_hooks.get_ram_bytes();
    if (ram_bytes != 0x400000u && ram_bytes != 0x800000u) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "unexpected RAM size 0x%x", ram_bytes);
        }
        return -1;
    }

    uint8_t *boot_buf = NULL, *thr_buf = NULL, *spdma_buf = NULL;
    size_t boot_len = 0, thr_len = 0;
    unsigned int spdma_len = 0;
    int rc = -1;

    if (g_hooks.boot_state_save(&boot_buf, &boot_len) != 0) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "boot state capture failed");
        }
        goto cleanup;
    }
    if (pc_spdma_state_rw(1, NULL, &spdma_len) != 0 || spdma_len == 0) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "spdma size query failed");
        }
        goto cleanup;
    }
    spdma_buf = (uint8_t *)malloc(spdma_len);
    if (!spdma_buf || pc_spdma_state_rw(1, spdma_buf, &spdma_len) != 0) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "spdma state capture failed");
        }
        goto cleanup;
    }
    if (pc_hle_thread_state_save(&thr_buf, &thr_len) != 0) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "fiber scheduler capture failed");
        }
        goto cleanup;
    }

    const uint32_t nfixed = (uint32_t)(sizeof(kFixedRegions) / sizeof(kFixedRegions[0]));
    const uint32_t nregions = 1u + nfixed; /* RDRAM + fixed KUSEG/MMIO regions */
    size_t mem_bytes = ram_bytes;
    for (uint32_t i = 0; i < nfixed; i++)
        mem_bytes += kFixedRegions[i].len;

    size_t payload_len = sizeof(pc_state_payload_hdr_t)
                       + boot_len + spdma_len + thr_len
                       + (size_t)nregions * sizeof(pc_mem_region_t)
                       + mem_bytes;
    size_t file_len = sizeof(pc_state_file_hdr_t) + payload_len;
    uint8_t *file_buf = (uint8_t *)malloc(file_len);
    if (!file_buf) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "out of memory (%zu B)", file_len);
        }
        goto cleanup;
    }

    uint8_t *payload = file_buf + sizeof(pc_state_file_hdr_t);
    uint8_t *p = payload;

    pc_state_payload_hdr_t ph;
    memset(&ph, 0, sizeof(ph));
    ph.boot_len = (uint32_t)boot_len;
    ph.spdma_len = (uint32_t)spdma_len;
    ph.thread_len = (uint32_t)thr_len;
    ph.mem_region_count = nregions;
    ph.cop0_compare = pc_hle_get_compare();
    ph.cop0_fcr31 = pc_hle_fcr31_peek();
    ph.cop0_gp = pc_hle_get_gp();
    ph.cop0_status = pc_hle_status_get();
    memcpy(p, &ph, sizeof(ph));
    p += sizeof(ph);

    memcpy(p, boot_buf, boot_len);
    p += boot_len;
    memcpy(p, spdma_buf, spdma_len);
    p += spdma_len;
    memcpy(p, thr_buf, thr_len);
    p += thr_len;

    /* Region 0: RDRAM */
    pc_mem_region_t r0 = { 0x80000000u, ram_bytes };
    memcpy(p, &r0, sizeof(r0));
    p += sizeof(r0);
    memcpy(p, (const void *)(uintptr_t)r0.va, r0.len);
    p += r0.len;

    /* Regions 1..N: KUSEG data/BSS + RCP DMEM/IMEM + MMIO */
    for (uint32_t i = 0; i < nfixed; i++) {
        memcpy(p, &kFixedRegions[i], sizeof(pc_mem_region_t));
        p += sizeof(pc_mem_region_t);
        memcpy(p, (const void *)(uintptr_t)kFixedRegions[i].va, kFixedRegions[i].len);
        p += kFixedRegions[i].len;
    }

    pc_state_file_hdr_t fh;
    memset(&fh, 0, sizeof(fh));
    memcpy(fh.magic, PC_STATE_MAGIC, 8);
    fh.version = PC_STATE_VERSION;
    fh.platform = PC_STATE_PLATFORM;
    fh.ram_bytes = ram_bytes;
    fh.vi_ticks = g_hooks.get_vi_ticks ? g_hooks.get_vi_ticks() : 0u;
    fh.virt_tick = pc_hle_virtual_tick();
    fh.code_anchor = pc_hle_fiber_code_anchor();
    if (g_hooks.get_elf_sha256) {
        char hex65[65];
        memset(hex65, 0, sizeof(hex65));
        g_hooks.get_elf_sha256(hex65);
        memcpy(fh.elf_sha256, hex65, 64);
    }
    fh.payload_len = (uint32_t)payload_len;
    fh.payload_crc32 = crc32_calc(payload, payload_len);
    memcpy(file_buf, &fh, sizeof(fh));

    if (atomic_write_file(path, file_buf, file_len) != 0) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "write failed: %s", path);
        }
        free(file_buf);
        goto cleanup;
    }
    free(file_buf);
    fprintf(stderr, "[pc_savestate] SAVED %s (%.2f MiB, vi=%u, tick=%llu, thr=%zu B)\n",
            path, (double)file_len / (1024.0 * 1024.0), fh.vi_ticks,
            (unsigned long long)fh.virt_tick, thr_len);
    rc = 0;

cleanup:
    free(boot_buf);
    free(spdma_buf);
    free(thr_buf);
    return rc;
}

int pc_savestate_load_file(const char *path, char *err_buf, size_t err_sz)
{
    if (!path || !path[0]) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "empty path");
        }
        return -1;
    }
    if (!g_hooks.boot_state_load || !g_hooks.get_ram_bytes) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "save state hooks not registered");
        }
        return -1;
    }

    FILE *f = fopen(path, "rb");
    if (!f) {
        if (err_buf) {
            snprintf(err_buf, err_sz, "not found");
        }
        return -1;
    }
    pc_state_file_hdr_t fh;
    if (fread(&fh, 1, sizeof(fh), f) != sizeof(fh)) {
        fclose(f);
        if (err_buf) {
            snprintf(err_buf, err_sz, "truncated header");
        }
        return -1;
    }
    if (memcmp(fh.magic, PC_STATE_MAGIC, 8) != 0) {
        fclose(f);
        if (err_buf) {
            snprintf(err_buf, err_sz, "not a pc_port save state");
        }
        return -1;
    }
    if (fh.version != PC_STATE_VERSION) {
        fclose(f);
        if (err_buf) {
            snprintf(err_buf, err_sz, "unsupported state version %u", fh.version);
        }
        return -1;
    }
    if (fh.platform != PC_STATE_PLATFORM) {
        fclose(f);
        if (err_buf) {
            snprintf(err_buf, err_sz, "wrong OS/ABI platform");
        }
        return -1;
    }
    uint32_t cur_ram = g_hooks.get_ram_bytes();
    if (fh.ram_bytes != cur_ram) {
        fclose(f);
        if (err_buf) snprintf(err_buf, err_sz, "RAM mismatch (%u MiB vs %u MiB)",
                              fh.ram_bytes >> 20, cur_ram >> 20);
        return -1;
    }
    if (fh.code_anchor != pc_hle_fiber_code_anchor()) {
        fclose(f);
        if (err_buf) {
            snprintf(err_buf, err_sz, "incompatible build (code address changed)");
        }
        return -1;
    }
    if (g_hooks.get_elf_sha256) {
        char cur_hex[65];
        memset(cur_hex, 0, sizeof(cur_hex));
        g_hooks.get_elf_sha256(cur_hex);
        if (cur_hex[0] && fh.elf_sha256[0] &&
            memcmp(fh.elf_sha256, cur_hex, 64) != 0) {
            fclose(f);
            if (err_buf) {
                snprintf(err_buf, err_sz, "incompatible game ELF digest");
            }
            return -1;
        }
    }
    if (fh.payload_len < sizeof(pc_state_payload_hdr_t) || fh.payload_len > 64u * 1024u * 1024u) {
        fclose(f);
        if (err_buf) {
            snprintf(err_buf, err_sz, "bad payload size %u", fh.payload_len);
        }
        return -1;
    }

    uint8_t *payload = (uint8_t *)malloc(fh.payload_len);
    if (!payload) {
        fclose(f);
        if (err_buf) {
            snprintf(err_buf, err_sz, "out of memory");
        }
        return -1;
    }
    if (fread(payload, 1, fh.payload_len, f) != fh.payload_len) {
        fclose(f);
        free(payload);
        if (err_buf) {
            snprintf(err_buf, err_sz, "truncated payload");
        }
        return -1;
    }
    fclose(f);

    if (crc32_calc(payload, fh.payload_len) != fh.payload_crc32) {
        free(payload);
        if (err_buf) {
            snprintf(err_buf, err_sz, "CRC-32 mismatch (corrupted file)");
        }
        return -1;
    }

    /* Validate internal payload offsets before mutating ANY live memory! */
    pc_state_payload_hdr_t ph;
    memcpy(&ph, payload, sizeof(ph));
    size_t off = sizeof(ph);
    if (off + ph.boot_len > fh.payload_len) {
        free(payload);
        return -1;
    }
    const uint8_t *boot_ptr = payload + off;
    off += ph.boot_len;
    if (off + ph.spdma_len > fh.payload_len) {
        free(payload);
        return -1;
    }
    const uint8_t *spdma_ptr = payload + off;
    off += ph.spdma_len;
    if (off + ph.thread_len > fh.payload_len) {
        free(payload);
        return -1;
    }
    const uint8_t *thr_ptr = payload + off;
    off += ph.thread_len;

    const uint32_t nfixed = (uint32_t)(sizeof(kFixedRegions) / sizeof(kFixedRegions[0]));
    if (ph.mem_region_count != 1u + nfixed) {
        free(payload);
        if (err_buf) {
            snprintf(err_buf, err_sz, "region table mismatch");
        }
        return -1;
    }
    size_t mem_off = off;
    for (uint32_t i = 0; i < ph.mem_region_count; i++) {
        if (mem_off + sizeof(pc_mem_region_t) > fh.payload_len) {
            free(payload);
            return -1;
        }
        pc_mem_region_t mr;
        memcpy(&mr, payload + mem_off, sizeof(mr));
        mem_off += sizeof(mr);
        uint32_t exp_va  = (i == 0) ? 0x80000000u : kFixedRegions[i - 1].va;
        uint32_t exp_len = (i == 0) ? cur_ram     : kFixedRegions[i - 1].len;
        if (mr.va != exp_va || mr.len != exp_len || mem_off + mr.len > fh.payload_len) {
            free(payload);
            if (err_buf) {
                snprintf(err_buf, err_sz, "region #%u mismatch", i);
            }
            return -1;
        }
        mem_off += mr.len;
    }

    /* Restore fiber scheduler + active fiber stacks first (can still fail cleanly
     * if a fixed stack slot cannot be mapped, before touching guest RAM). */
    if (pc_hle_thread_state_load(thr_ptr, ph.thread_len) != 0) {
        free(payload);
        if (err_buf) {
            snprintf(err_buf, err_sz, "fiber stack restore failed");
        }
        return -1;
    }

    /* Commit guest memory + host subsystem state. */
    mem_off = off;
    for (uint32_t i = 0; i < ph.mem_region_count; i++) {
        pc_mem_region_t mr;
        memcpy(&mr, payload + mem_off, sizeof(mr));
        mem_off += sizeof(mr);
        memcpy((void *)(uintptr_t)mr.va, payload + mem_off, mr.len);
        mem_off += mr.len;
    }

    pc_hle_set_compare(ph.cop0_compare);
    pc_hle_fcr31_exchange(ph.cop0_fcr31);
    pc_hle_set_gp(ph.cop0_gp);
    pc_hle_status_set(ph.cop0_status);

    unsigned int slen = ph.spdma_len;
    pc_spdma_state_rw(0, (void *)spdma_ptr, &slen);
    g_hooks.boot_state_load(boot_ptr, ph.boot_len);
    pc_persist_reset_busy();
    pc_gfx_reset_state();

    if (g_hooks.post_load_hook)
        g_hooks.post_load_hook();

    fprintf(stderr, "[pc_savestate] LOADED %s (vi=%u, tick=%llu)\n",
            path, fh.vi_ticks, (unsigned long long)fh.virt_tick);
    free(payload);
    return 0;
}

static void post_req(int kind, const char *path, int slot)
{
    if (!path || !path[0]) {
        return;
    }
    pthread_mutex_lock(&g_req_mu);
    g_req_kind = kind;
    g_req_slot = slot;
    snprintf(g_req_path, sizeof(g_req_path), "%s", path);
    g_req_pending_flag = 1;
    pthread_mutex_unlock(&g_req_mu);
}

void pc_savestate_post_result(int is_error, const char *msg)
{
    if (msg && msg[0])
        fprintf(stderr, "[pc_savestate] %s%s\n", is_error ? "ERROR: " : "", msg);
    pthread_mutex_lock(&g_req_mu);
    g_res_error = is_error ? 1 : 0;
    snprintf(g_res_msg, sizeof(g_res_msg), "%s", msg ? msg : "");
    g_res_ready = 1;
    pthread_mutex_unlock(&g_req_mu);
}

void pc_savestate_notify_post_load(void)
{
    pc_persist_reset_busy();
    pc_gfx_reset_state();
    if (g_hooks.post_load_hook)
        g_hooks.post_load_hook();
}

void pc_state_request_save(const char *path, int slot)
{
    if (!path || !path[0]) {
        return;
    }
    /* Default to cross-version Semantic World Snapshots (IJWORLD1). */
    char err[192] = "";
    if (pc_worldsnap_request_save(path, slot, err, sizeof(err)) != 0) {
        char msg[256];
        if (slot >= 0)
            snprintf(msg, sizeof(msg), "Save Slot %d failed: %s", slot, err);
        else
            snprintf(msg, sizeof(msg), "Save failed: %s", err);
        pc_savestate_post_result(1, msg);
    }
}

void pc_state_request_load(const char *path, int slot)
{
    if (!path || !path[0]) {
        return;
    }
    /* Inspect magic so IJWORLD1 loads via Semantic World Snapshot while
     * legacy IJPCSTAT files still route to the VM snapshot loader. */
    char magic[8] = {0};
    FILE *f = fopen(path, "rb");
    if (!f) {
        char msg[256];
        if (slot >= 0)
            snprintf(msg, sizeof(msg), "Load Slot %d failed: not found", slot);
        else
            snprintf(msg, sizeof(msg), "Load failed: not found");
        pc_savestate_post_result(1, msg);
        return;
    }
    size_t got = fread(magic, 1, 8, f);
    fclose(f);
    if (got == 8 && memcmp(magic, PC_WORLDSNAP_MAGIC, 8) == 0) {
        char err[192] = "";
        if (pc_worldsnap_request_load(path, slot, err, sizeof(err)) != 0) {
            char msg[256];
            if (slot >= 0)
                snprintf(msg, sizeof(msg), "Load Slot %d failed: %s", slot, err);
            else
                snprintf(msg, sizeof(msg), "Load failed: %s", err);
            pc_savestate_post_result(1, msg);
        }
        return;
    }
    if (got == 8 && memcmp(magic, PC_STATE_MAGIC, 8) == 0) {
        post_req(2, path, slot);
        return;
    }
    {
        char msg[256];
        if (slot >= 0)
            snprintf(msg, sizeof(msg), "Load Slot %d failed: unrecognized save format", slot);
        else
            snprintf(msg, sizeof(msg), "Load failed: unrecognized save format");
        pc_savestate_post_result(1, msg);
    }
}

int pc_state_request_pending(void)
{
    return g_req_pending_flag;
}

void pc_state_service_pending(void)
{
    int kind = 0, slot = -1;
    char path[1024];
    pthread_mutex_lock(&g_req_mu);
    if (g_req_pending_flag) {
        kind = g_req_kind;
        slot = g_req_slot;
        snprintf(path, sizeof(path), "%s", g_req_path);
        g_req_kind = 0;
        g_req_pending_flag = 0;
    }
    pthread_mutex_unlock(&g_req_mu);
    if (!kind) {
        return;
    }

    char err[160] = {0};
    int rc = (kind == 1)
           ? pc_savestate_save_file(path, err, sizeof(err))
           : pc_savestate_load_file(path, err, sizeof(err));
    if (rc != 0)
        fprintf(stderr, "[pc_savestate] %s FAILED (%s): %s\n",
                kind == 1 ? "SAVE" : "LOAD", path, err[0] ? err : "error");
    uint32_t vi = g_hooks.get_vi_ticks ? g_hooks.get_vi_ticks() : 0u;

    pthread_mutex_lock(&g_req_mu);
    g_res_error = (rc != 0) ? 1 : 0;
    if (rc == 0) {
        if (slot >= 0)
            snprintf(g_res_msg, sizeof(g_res_msg), "%s Slot %d (f%u)",
                     kind == 1 ? "Saved" : "Loaded", slot, vi);
        else
            snprintf(g_res_msg, sizeof(g_res_msg), "%s state (f%u)",
                     kind == 1 ? "Saved" : "Loaded", vi);
    } else {
        if (slot >= 0)
            snprintf(g_res_msg, sizeof(g_res_msg), "%s Slot %d failed: %s",
                     kind == 1 ? "Save" : "Load", slot, err[0] ? err : "error");
        else
            snprintf(g_res_msg, sizeof(g_res_msg), "%s failed: %s",
                     kind == 1 ? "Save" : "Load", err[0] ? err : "error");
    }
    g_res_ready = 1;
    pthread_mutex_unlock(&g_req_mu);
}

int pc_state_poll_result(char *msg_out, unsigned msg_sz, int *is_error_out)
{
    int got = 0;
    pthread_mutex_lock(&g_req_mu);
    if (g_res_ready) {
        if (msg_out && msg_sz)
            snprintf(msg_out, msg_sz, "%s", g_res_msg);
        if (is_error_out)
            *is_error_out = g_res_error;
        g_res_ready = 0;
        got = 1;
    }
    pthread_mutex_unlock(&g_req_mu);
    return got;
}
