/* ijim_v2 — Dev-only deterministic emulator checkpoint save/load.
 * See ijim_ckpt.h for contract and doctrine boundaries. */
#include "app/ijim_ckpt.h"

#include "dev_window/ijim_devwin.h"
#include "exec_core/ijim_exec_cp0.h"
#include "exec_core/ijim_exec_mem.h"
#include "exec_core/ijim_exec_tlb.h"
#include "l2_substrate/pi.h"
#include "l2_substrate/tlb.h"
#include "os_green/ijim_os_green.h"
#include "os_sched/ijim_os_sched.h"
#include "rsp_exec/ijim_rspexec.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#endif

#define CKPT_MAGIC       "IJIMCKPT"
#define CKPT_MAGIC_LEN   8u
#define CKPT_MD5_LEN     32u
#define CKPT_HEADER_SIZE 80u
#define CKPT_NUM_CHUNKS  15u

#define CKPT_FNV_BASIS   0xcbf29ce484222325ull
#define CKPT_FNV_PRIME   0x100000001b3ull

static uint64_t fnv1a64(const uint8_t *buf, size_t n)
{
    uint64_t h = CKPT_FNV_BASIS;
    for (size_t i = 0; i < n; i++) {
        h ^= (uint64_t)buf[i];
        h *= CKPT_FNV_PRIME;
    }
    return h;
}

static void put_u32_le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
    p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static void put_u64_le(uint8_t *p, uint64_t v)
{
    put_u32_le(p, (uint32_t)(v & 0xFFFFFFFFu));
    put_u32_le(p + 4, (uint32_t)(v >> 32));
}

static uint32_t get_u32_le(const uint8_t *p)
{
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static uint64_t get_u64_le(const uint8_t *p)
{
    return (uint64_t)get_u32_le(p) |
           ((uint64_t)get_u32_le(p + 4) << 32);
}

const char *ijim_ckpt_rc_name(ijim_ckpt_rc_t rc)
{
    switch (rc) {
    case IJIM_CKPT_OK:                return "OK";
    case IJIM_CKPT_ERR_ARG:           return "ERR-ARG";
    case IJIM_CKPT_ERR_IO:            return "ERR-IO";
    case IJIM_CKPT_ERR_MAGIC:         return "ERR-MAGIC";
    case IJIM_CKPT_ERR_VERSION:       return "ERR-VERSION";
    case IJIM_CKPT_ERR_MD5:           return "ERR-ROM-MD5-MISMATCH";
    case IJIM_CKPT_ERR_CHECKSUM:      return "ERR-CHECKSUM-CORRUPT";
    case IJIM_CKPT_ERR_TRUNCATED:     return "ERR-TRUNCATED";
    case IJIM_CKPT_ERR_MISSING_CHUNK: return "ERR-MISSING-CHUNK";
    case IJIM_CKPT_ERR_SUBSYSTEM:     return "ERR-SUBSYSTEM";
    }
    return "ERR-UNKNOWN";
}

int ijim_ckpt_parse_u64(const char *s, uint64_t *out)
{
    if (!s || !s[0] || !out) return -1;
    uint64_t acc = 0ull;
    for (const char *p = s; *p; p++) {
        if (*p < '0' || *p > '9') return -1;
        uint64_t d = (uint64_t)(*p - '0');
        if (acc > (UINT64_MAX - d) / 10ull) return -1;
        acc = acc * 10ull + d;
    }
    if (acc == 0ull) return -1;
    *out = acc;
    return 0;
}

typedef struct {
    char     tag[4];
    uint8_t *data;
    uint32_t len;
} ckpt_chunk_t;

static int append_chunk(uint8_t *dst, size_t cap, size_t *off,
                        const char tag[4], const void *data, size_t len)
{
    if (len > UINT32_MAX) return -1;
    if (*off + 8u + len > cap) return -1;
    memcpy(dst + *off, tag, 4u);
    put_u32_le(dst + *off + 4u, (uint32_t)len);
    if (len > 0u) memcpy(dst + *off + 8u, data, len);
    *off += 8u + len;
    return 0;
}

static int append_sub_chunk(uint8_t *dst, size_t cap, size_t *off,
                            const char tag[4], size_t len,
                            int (*save_fn)(void *, size_t))
{
    if (len > UINT32_MAX) return -1;
    if (*off + 8u + len > cap) return -1;
    memcpy(dst + *off, tag, 4u);
    put_u32_le(dst + *off + 4u, (uint32_t)len);
    if (save_fn(dst + *off + 8u, len) != 0) return -1;
    *off += 8u + len;
    return 0;
}

static int env_valid(const ijim_ckpt_env_t *env)
{
    if (!env || !env->rom_md5_hex || !env->mem || !env->mem->phys ||
        !env->clock || !env->ctx || !env->vi || !env->si || !env->app)
        return 0;
    if (strlen(env->rom_md5_hex) < CKPT_MD5_LEN) return 0;
    return 1;
}

ijim_ckpt_rc_t ijim_ckpt_save(const char *path, const ijim_ckpt_env_t *env)
{
    if (!path || !path[0] || !env_valid(env)) return IJIM_CKPT_ERR_ARG;

    /* Flush any live width-proxy slot into RDRAM before capturing RDRM. */
    ijim_exec_mem_flush_all();

    const size_t sz_rdrm = (size_t)IJIM_RDRAM_SIZE;
    const size_t sz_clck = sizeof(uint64_t);
    const size_t sz_cpux = sizeof(recomp_context);
    const size_t sz_cp0s = ijim_exec_cp0_ckpt_size();
    const size_t sz_tlbs = ijim_tlb_ckpt_size();
    const size_t sz_etlb = ijim_exec_tlb_ckpt_size();
    const size_t sz_blkf = ijim_exec_mem_ckpt_size();
    const size_t sz_devw = ijim_devwin_ckpt_size();
    const size_t sz_l2pi = ijim_pi_ckpt_size();
    const size_t sz_l2vi = ijim_vi_ckpt_size();
    const size_t sz_l2si = ijim_si_ckpt_size();
    const size_t sz_rspx = ijim_rspexec_ckpt_size();
    const size_t sz_ossc = ijim_os_sched_ckpt_size();
    const size_t sz_osgr = ijim_os_green_ckpt_size();
    const size_t sz_main = sizeof(ijim_ckpt_main_t);

    const size_t payload_sz =
        (8u + sz_rdrm) + (8u + sz_clck) + (8u + sz_cpux) + (8u + sz_cp0s) +
        (8u + sz_tlbs) + (8u + sz_etlb) + (8u + sz_blkf) + (8u + sz_devw) +
        (8u + sz_l2pi) + (8u + sz_l2vi) + (8u + sz_l2si) + (8u + sz_rspx) +
        (8u + sz_ossc) + (8u + sz_osgr) + (8u + sz_main);

    uint8_t *buf = (uint8_t *)malloc(CKPT_HEADER_SIZE + payload_sz);
    if (!buf) return IJIM_CKPT_ERR_IO;

    size_t off = CKPT_HEADER_SIZE;
    const size_t total_cap = CKPT_HEADER_SIZE + payload_sz;

    /* Copy CPU context with f_odd scrubbed (rebound on load). */
    recomp_context ctx_copy = *env->ctx;
    ctx_copy.f_odd = NULL;

    uint64_t tick_val = env->clock->tick;

    int rc = 0;
    if (rc == 0) rc = append_chunk(buf, total_cap, &off, "RDRM", env->mem->phys, sz_rdrm);
    if (rc == 0) rc = append_chunk(buf, total_cap, &off, "CLCK", &tick_val, sz_clck);
    if (rc == 0) rc = append_chunk(buf, total_cap, &off, "CPUX", &ctx_copy, sz_cpux);
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "CP0S", sz_cp0s, ijim_exec_cp0_ckpt_save);
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "TLBS", sz_tlbs, ijim_tlb_ckpt_save);
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "ETLB", sz_etlb, ijim_exec_tlb_ckpt_save);
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "BLKF", sz_blkf, ijim_exec_mem_ckpt_save);
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "DEVW", sz_devw, ijim_devwin_ckpt_save);
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "L2PI", sz_l2pi, ijim_pi_ckpt_save);
    if (rc == 0) {
        if (off + 8u + sz_l2vi > total_cap) rc = -1;
        else {
            memcpy(buf + off, "L2VI", 4u);
            put_u32_le(buf + off + 4u, (uint32_t)sz_l2vi);
            rc = ijim_vi_ckpt_save(env->vi, buf + off + 8u, sz_l2vi);
            off += 8u + sz_l2vi;
        }
    }
    if (rc == 0) {
        if (off + 8u + sz_l2si > total_cap) rc = -1;
        else {
            memcpy(buf + off, "L2SI", 4u);
            put_u32_le(buf + off + 4u, (uint32_t)sz_l2si);
            rc = ijim_si_ckpt_save(env->si, buf + off + 8u, sz_l2si);
            off += 8u + sz_l2si;
        }
    }
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "RSPX", sz_rspx, ijim_rspexec_ckpt_save);
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "OSSC", sz_ossc, ijim_os_sched_ckpt_save);
    if (rc == 0) rc = append_sub_chunk(buf, total_cap, &off, "OSGR", sz_osgr, ijim_os_green_ckpt_save);
    if (rc == 0) rc = append_chunk(buf, total_cap, &off, "MAIN", env->app, sz_main);

    if (rc != 0 || off != total_cap) {
        free(buf);
        return IJIM_CKPT_ERR_SUBSYSTEM;
    }

    const uint64_t csum = fnv1a64(buf + CKPT_HEADER_SIZE, payload_sz);

    /* Fill 80-byte header. */
    memset(buf, 0, CKPT_HEADER_SIZE);
    memcpy(buf + 0u, CKPT_MAGIC, CKPT_MAGIC_LEN);
    put_u32_le(buf + 8u,  IJIM_CKPT_VERSION);
    put_u32_le(buf + 12u, 0u);
    memcpy(buf + 16u, env->rom_md5_hex, CKPT_MD5_LEN);
    put_u64_le(buf + 48u, tick_val);
    put_u32_le(buf + 56u, CKPT_NUM_CHUNKS);
    put_u32_le(buf + 60u, 0u);
    put_u64_le(buf + 64u, (uint64_t)payload_sz);
    put_u64_le(buf + 72u, csum);

    /* [saveEepromAndStatesUi] Ensure parent directory exists (local
     * mkdir-p helper: keeps this TU link-clean for the standalone
     * test_ckpt leaf, which does not link ijim_gamedata_law_impl). */
    {
        const char *slash = NULL;
        for (const char *p = path; *p; p++)
            if (*p == '/' || *p == '\\') slash = p;
        if (slash && slash != path) {
            size_t n = (size_t)(slash - path);
            char *parent = (char *)malloc(n + 1u);
            if (!parent) { free(buf); return IJIM_CKPT_ERR_IO; }
            memcpy(parent, path, n);
            parent[n] = '\0';
            for (char *s = parent + 1; *s; s++) {
                if (*s == '/' || *s == '\\') {
#ifdef _WIN32
                    if (s == parent + 2 && parent[1] == ':') continue;
                    *s = '\0'; _mkdir(parent); *s = '/';
#else
                    *s = '\0'; mkdir(parent, 0775); *s = '/';
#endif
                }
            }
#ifdef _WIN32
            _mkdir(parent);
#else
            mkdir(parent, 0775);
#endif
            free(parent);
        }
    }

    /* Write atomically via `<path>.tmp` then rename. */
    size_t plen = strlen(path);
    char *tmp_path = (char *)malloc(plen + 8u);
    if (!tmp_path) { free(buf); return IJIM_CKPT_ERR_IO; }
    snprintf(tmp_path, plen + 8u, "%s.tmp", path);

    FILE *f = fopen(tmp_path, "wb");
    if (!f) {
        free(tmp_path);
        free(buf);
        return IJIM_CKPT_ERR_IO;
    }
    size_t nw = fwrite(buf, 1u, total_cap, f);
    int fl = fflush(f);
    int cl = fclose(f);
    free(buf);
    if (nw != total_cap || fl != 0 || cl != 0) {
        remove(tmp_path);
        free(tmp_path);
        return IJIM_CKPT_ERR_IO;
    }
#ifdef _WIN32
    /* [saveEepromAndStatesUi] rename() refuses to overwrite on Windows;
     * MoveFileExA with REPLACE_EXISTING is the atomic overwrite. Returns
     * NONZERO on success (== 0 is error — opposite polarity to rename). */
    if (!MoveFileExA(tmp_path, path,
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        remove(tmp_path);
        free(tmp_path);
        return IJIM_CKPT_ERR_IO;
    }
#else
    if (rename(tmp_path, path) != 0) {
        remove(tmp_path);
        free(tmp_path);
        return IJIM_CKPT_ERR_IO;
    }
#endif
    free(tmp_path);
    return IJIM_CKPT_OK;
}

static const char *const REQUIRED_TAGS[CKPT_NUM_CHUNKS] = {
    "RDRM", "CLCK", "CPUX", "CP0S", "TLBS",
    "ETLB", "BLKF", "DEVW", "L2PI", "L2VI",
    "L2SI", "RSPX", "OSSC", "OSGR", "MAIN"
};

static int tag_index(const uint8_t tag[4])
{
    for (unsigned i = 0; i < CKPT_NUM_CHUNKS; i++)
        if (memcmp(tag, REQUIRED_TAGS[i], 4u) == 0) return (int)i;
    return -1;
}

ijim_ckpt_rc_t ijim_ckpt_load(const char *path, const ijim_ckpt_env_t *env,
                              uint64_t *saved_tick_out)
{
    if (!path || !path[0] || !env_valid(env)) return IJIM_CKPT_ERR_ARG;

    FILE *f = fopen(path, "rb");
    if (!f) return IJIM_CKPT_ERR_IO;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return IJIM_CKPT_ERR_IO; }
    long fsz_l = ftell(f);
    if (fsz_l < (long)CKPT_HEADER_SIZE) {
        fclose(f);
        return IJIM_CKPT_ERR_TRUNCATED;
    }
    if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return IJIM_CKPT_ERR_IO; }

    size_t fsz = (size_t)fsz_l;
    uint8_t *buf = (uint8_t *)malloc(fsz);
    if (!buf) { fclose(f); return IJIM_CKPT_ERR_IO; }
    size_t nr = fread(buf, 1u, fsz, f);
    fclose(f);
    if (nr != fsz) { free(buf); return IJIM_CKPT_ERR_IO; }

    /* 1. Header validation. */
    if (memcmp(buf + 0u, CKPT_MAGIC, CKPT_MAGIC_LEN) != 0) {
        free(buf);
        return IJIM_CKPT_ERR_MAGIC;
    }
    uint32_t ver = get_u32_le(buf + 8u);
    if (ver != IJIM_CKPT_VERSION) {
        free(buf);
        return IJIM_CKPT_ERR_VERSION;
    }
    if (memcmp(buf + 16u, env->rom_md5_hex, CKPT_MD5_LEN) != 0) {
        free(buf);
        return IJIM_CKPT_ERR_MD5;
    }
    uint64_t saved_tick    = get_u64_le(buf + 48u);
    uint32_t chunk_count   = get_u32_le(buf + 56u);
    uint64_t payload_bytes = get_u64_le(buf + 64u);
    uint64_t expected_csum = get_u64_le(buf + 72u);

    if (payload_bytes != (uint64_t)(fsz - CKPT_HEADER_SIZE)) {
        free(buf);
        return IJIM_CKPT_ERR_TRUNCATED;
    }
    uint64_t actual_csum = fnv1a64(buf + CKPT_HEADER_SIZE, (size_t)payload_bytes);
    if (actual_csum != expected_csum) {
        free(buf);
        return IJIM_CKPT_ERR_CHECKSUM;
    }

    /* 2. Pass 1: locate and size-validate ALL required chunks before mutating
     *    any live emulator state. */
    const uint8_t *chunk_ptr[CKPT_NUM_CHUNKS];
    uint32_t       chunk_len[CKPT_NUM_CHUNKS];
    int            chunk_seen[CKPT_NUM_CHUNKS];
    memset(chunk_ptr, 0, sizeof(chunk_ptr));
    memset(chunk_len, 0, sizeof(chunk_len));
    memset(chunk_seen, 0, sizeof(chunk_seen));

    size_t off = CKPT_HEADER_SIZE;
    for (uint32_t i = 0; i < chunk_count; i++) {
        if (off + 8u > fsz) { free(buf); return IJIM_CKPT_ERR_TRUNCATED; }
        const uint8_t *tag = buf + off;
        uint32_t clen = get_u32_le(buf + off + 4u);
        off += 8u;
        if (off + (size_t)clen > fsz) { free(buf); return IJIM_CKPT_ERR_TRUNCATED; }
        int idx = tag_index(tag);
        if (idx >= 0) {
            chunk_ptr[idx]  = buf + off;
            chunk_len[idx]  = clen;
            chunk_seen[idx] = 1;
        }
        off += (size_t)clen;
    }
    if (off != fsz) { free(buf); return IJIM_CKPT_ERR_TRUNCATED; }

    for (unsigned i = 0; i < CKPT_NUM_CHUNKS; i++) {
        if (!chunk_seen[i]) {
            free(buf);
            return IJIM_CKPT_ERR_MISSING_CHUNK;
        }
    }

    /* Validate fixed sizes before applying any mutation. */
    if (chunk_len[0]  != (uint32_t)IJIM_RDRAM_SIZE ||
        chunk_len[1]  != (uint32_t)sizeof(uint64_t) ||
        chunk_len[2]  != (uint32_t)sizeof(recomp_context) ||
        chunk_len[3]  != (uint32_t)ijim_exec_cp0_ckpt_size() ||
        chunk_len[4]  != (uint32_t)ijim_tlb_ckpt_size() ||
        chunk_len[5]  != (uint32_t)ijim_exec_tlb_ckpt_size() ||
        chunk_len[6]  != (uint32_t)ijim_exec_mem_ckpt_size() ||
        chunk_len[7]  != (uint32_t)ijim_devwin_ckpt_size() ||
        chunk_len[8]  != (uint32_t)ijim_pi_ckpt_size() ||
        chunk_len[9]  != (uint32_t)ijim_vi_ckpt_size() ||
        chunk_len[10] != (uint32_t)ijim_si_ckpt_size() ||
        chunk_len[11] != (uint32_t)ijim_rspexec_ckpt_size() ||
        chunk_len[12] != (uint32_t)ijim_os_sched_ckpt_size() ||
        chunk_len[13] != (uint32_t)ijim_os_green_ckpt_size() ||
        chunk_len[14] != (uint32_t)sizeof(ijim_ckpt_main_t)) {
        free(buf);
        return IJIM_CKPT_ERR_SUBSYSTEM;
    }

    /* 3. Pass 2: apply all chunks in dependency order. */
    memcpy(env->mem->phys, chunk_ptr[0], IJIM_RDRAM_SIZE);

    uint64_t tick_val = 0ull;
    memcpy(&tick_val, chunk_ptr[1], sizeof(tick_val));
    env->clock->tick = tick_val;

    memcpy(env->ctx, chunk_ptr[2], sizeof(recomp_context));
    env->ctx->f_odd = (uint32_t *)&env->ctx->f0;

    int rc = 0;
    if (rc == 0) rc = ijim_exec_cp0_ckpt_load(chunk_ptr[3], chunk_len[3]);
    if (rc == 0) rc = ijim_tlb_ckpt_load(chunk_ptr[4], chunk_len[4]);
    if (rc == 0) rc = ijim_exec_tlb_ckpt_load(chunk_ptr[5], chunk_len[5]);
    if (rc == 0) rc = ijim_exec_mem_ckpt_load(chunk_ptr[6], chunk_len[6]);
    if (rc == 0) rc = ijim_devwin_ckpt_load(chunk_ptr[7], chunk_len[7]);
    if (rc == 0) rc = ijim_pi_ckpt_load(chunk_ptr[8], chunk_len[8]);
    if (rc == 0) rc = ijim_vi_ckpt_load(env->vi, chunk_ptr[9], chunk_len[9]);
    if (rc == 0) rc = ijim_si_ckpt_load(env->si, chunk_ptr[10], chunk_len[10]);
    if (rc == 0) rc = ijim_rspexec_ckpt_load(chunk_ptr[11], chunk_len[11]);
    if (rc == 0) rc = ijim_os_sched_ckpt_load(chunk_ptr[12], chunk_len[12]);
    if (rc == 0) rc = ijim_os_green_ckpt_load(chunk_ptr[13], chunk_len[13]);
    if (rc == 0) memcpy(env->app, chunk_ptr[14], sizeof(ijim_ckpt_main_t));

    free(buf);
    if (rc != 0) return IJIM_CKPT_ERR_SUBSYSTEM;

    if (saved_tick_out) *saved_tick_out = saved_tick;
    return IJIM_CKPT_OK;
}
