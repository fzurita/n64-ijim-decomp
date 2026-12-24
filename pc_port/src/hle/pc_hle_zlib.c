/* pc_hle_zlib.c — HLE zlib shim (prototype; see pc_hle_zlib.h).
 *
 * Per-call protocol:
 *   1. read the guest-layout (0x38) z_stream fields from guestmem,
 *   2. copy next_in/avail_in/next_out/avail_out into the side-table host
 *      z_stream (pointers via the identity-mirror translation),
 *   3. call host libz,
 *   4. write back next_in/avail_in/total_in/next_out/avail_out/total_out,
 *      msg (as guest VA of host msg string if any), adler.
 * The guest `state` word carries (slot_index + 1) as a token; the host
 * z_stream + mode live in the side table, never in guestmem. Guest
 * zalloc/zfree/opaque fields are ignored (host calloc/free are used);
 * the retail call sites never read them back.
 *
 * Host libz symbols share names with these exports (inflate, ...), so
 * host entry points are resolved once via dlopen("libz.so.1") handles:
 * dlsym on an explicit libz handle always returns libz's own symbols,
 * never this shim's. (Calling the bare names here would recurse.)
 *
 * Single-caller evidence: inst_rec_table_author_family runs only on the
 * drive ring worker thread, so the side table is unsynchronised by
 * design (documented residual if a second caller ever appears).
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <zlib.h>
#include "pc_hle_zlib.h"

/* <zlib.h> macros would rewrite host Init calls into ours; we call the
 * dlopen-resolved host symbols directly and never use those macros. */
#undef inflateInit2
#undef deflateInit2
#undef inflateInit
#undef deflateInit

#define PC_ZSTREAM_SIZE 0x38u
#define PC_ZMAX_STREAMS 16

typedef struct {
    uint32_t next_in;    /* +0x00 */
    uint32_t avail_in;   /* +0x04 */
    uint32_t total_in;   /* +0x08 */
    uint32_t next_out;   /* +0x0C */
    uint32_t avail_out;  /* +0x10 */
    uint32_t total_out;  /* +0x14 */
    uint32_t msg;        /* +0x18 */
    uint32_t state;      /* +0x1C token = slot+1 */
    uint32_t zalloc;     /* +0x20 (ignored) */
    uint32_t zfree;      /* +0x24 (ignored) */
    uint32_t opaque;     /* +0x28 (unused by shim) */
    int32_t  data_type;  /* +0x2C */
    uint32_t adler;      /* +0x30 */
    uint32_t reserved;   /* +0x34 */
} guest_zstream_t;

_Static_assert(sizeof(guest_zstream_t) == PC_ZSTREAM_SIZE,
               "guest z_stream layout must stay 0x38 bytes");

typedef struct {
    int in_use;
    int is_deflate;
    z_stream zs;
} pc_zslot_t;

static pc_zslot_t g_slots[PC_ZMAX_STREAMS];

/* ---- host libz entry points (dlopen-resolved, see header note) ---- */
typedef int (*pc_inflateInit2_fn)(z_streamp, int, const char *, int);
typedef int (*pc_deflateInit2_fn)(z_streamp, int, int, int, int, int,
                                  const char *, int);
typedef int (*pc_inflate_fn)(z_streamp, int);
typedef int (*pc_end_fn)(z_streamp);
typedef int (*pc_reset_fn)(z_streamp);
typedef int (*pc_sync_fn)(z_streamp);
typedef int (*pc_setdict_fn)(z_streamp, const Bytef *, uInt);
typedef const char *(*pc_version_fn)(void);

static pc_inflateInit2_fn  h_inflateInit2_;
static pc_deflateInit2_fn  h_deflateInit2_;
static pc_inflate_fn       h_inflate;
static pc_inflate_fn       h_deflate;
static pc_end_fn           h_inflateEnd;
static pc_end_fn           h_deflateEnd;
static pc_reset_fn         h_inflateReset;
static pc_reset_fn         h_deflateReset;
static pc_sync_fn          h_inflateSync;
static pc_setdict_fn       h_inflateSetDictionary;
static pc_version_fn       h_zlibVersion;
static int                 g_host_ready; /* 1 ok, -1 failed */

static int host_init(void)
{
    if (g_host_ready != 0)
        return g_host_ready > 0 ? 0 : -1;
    int flags = RTLD_NOW | RTLD_LOCAL;
#ifdef RTLD_DEEPBIND
    flags |= RTLD_DEEPBIND;
#endif
    void *h = NULL;
#ifdef LM_ID_NEWLM
    h = dlmopen(LM_ID_NEWLM, "libz.so.1", flags);
#endif
    if (!h)
        h = dlopen("libz.so.1", flags);
    if (!h)
        h = dlopen("libz.so", flags);
    if (!h) {
        g_host_ready = -1;
        return -1;
    }
    h_inflateInit2_ = (pc_inflateInit2_fn)dlsym(h, "inflateInit2_");
    h_deflateInit2_ = (pc_deflateInit2_fn)dlsym(h, "deflateInit2_");
    h_inflate = (pc_inflate_fn)dlsym(h, "inflate");
    h_deflate = (pc_inflate_fn)dlsym(h, "deflate");
    h_inflateEnd = (pc_end_fn)dlsym(h, "inflateEnd");
    h_deflateEnd = (pc_end_fn)dlsym(h, "deflateEnd");
    h_inflateReset = (pc_reset_fn)dlsym(h, "inflateReset");
    h_deflateReset = (pc_reset_fn)dlsym(h, "deflateReset");
    h_inflateSync = (pc_sync_fn)dlsym(h, "inflateSync");
    h_inflateSetDictionary = (pc_setdict_fn)dlsym(h, "inflateSetDictionary");
    h_zlibVersion = (pc_version_fn)dlsym(h, "zlibVersion");
    if (!h_inflateInit2_ || !h_inflate || !h_inflateEnd || !h_zlibVersion) {
        g_host_ready = -1;
        return -1;
    }
    g_host_ready = 1;
    return 0;
}

/* Identity-mirror translation: a 32-bit guest VA is the host pointer
 * (pc_guestmem maps [0x10000,0xC0000000) at those numeric addresses).
 * Non-PIE host heap pointers also fit < 4 GiB and round-trip the same
 * way. Sign-extended (kernel-half) values can never appear in a guest
 * u32 field, and cannot be mapped in user space — see FINDINGS. */
static void *guest_to_host(uint32_t va)
{
    return va ? (void *)(uintptr_t)va : NULL;
}
static uint32_t host_to_guest(const void *p)
{
    return (uint32_t)(uintptr_t)p;
}

static pc_zslot_t *slot_of(guest_zstream_t *g)
{
    if (!g || g->state == 0 || g->state > PC_ZMAX_STREAMS)
        return NULL;
    pc_zslot_t *s = &g_slots[g->state - 1];
    return s->in_use ? s : NULL;
}

static void sync_in(guest_zstream_t *g, pc_zslot_t *s)
{
    z_stream *z = &s->zs;
    z->next_in = (Bytef *)guest_to_host(g->next_in);
    z->avail_in = g->avail_in;
    z->next_out = (Bytef *)guest_to_host(g->next_out);
    z->avail_out = g->avail_out;
    /* total_in/total_out are host-maintained; guest copies are
     * write-back only (callers read deltas of guest total_out). */
}

static void sync_out(guest_zstream_t *g, pc_zslot_t *s)
{
    z_stream *z = &s->zs;
    g->next_in = host_to_guest(z->next_in);
    g->avail_in = z->avail_in;
    g->total_in = (uint32_t)z->total_in;
    g->next_out = host_to_guest(z->next_out);
    g->avail_out = z->avail_out;
    g->total_out = (uint32_t)z->total_out;
    g->msg = host_to_guest(z->msg);
    g->adler = (uint32_t)z->adler;
}

static pc_zslot_t *slot_alloc(guest_zstream_t *g, int is_deflate)
{
    for (int i = 0; i < PC_ZMAX_STREAMS; i++) {
        if (!g_slots[i].in_use) {
            memset(&g_slots[i], 0, sizeof(g_slots[i]));
            g_slots[i].in_use = 1;
            g_slots[i].is_deflate = is_deflate;
            g->state = (uint32_t)(i + 1);
            return &g_slots[i];
        }
    }
    return NULL;
}

static int init_common(struct z_stream_s *strm, const char *version, int stream_size,
                       int is_deflate, int windowBits, int level,
                       int method, int memLevel, int strategy)
{
    guest_zstream_t *g = (guest_zstream_t *)strm;
    if (!g)
        return Z_STREAM_ERROR;
    /* Accept the retail stream_size (0x38) and the host sizeof. The
     * retail version string is "f5" (zlib 1.0.4 lineage cell); host libz
     * requires its own version string, so pass the host one instead.
     * Any non-NULL guest version pointer is accepted. */
    if (getenv("PC_HLE_ZLIB_LOG"))
        fprintf(stderr, "[pc_hle_zlib] init_common strm=%p version=%p stream_size=%d\n", (void*)strm, (const void*)version, stream_size);
    if (!version || (stream_size != (int)PC_ZSTREAM_SIZE &&
                     stream_size != (int)sizeof(z_stream)))
        return Z_VERSION_ERROR;
    if (host_init() != 0) {
        fprintf(stderr, "[pc_hle_zlib] host_init FAILED\n");
        return Z_STREAM_ERROR;
    }
    pc_zslot_t *s = slot_alloc(g, is_deflate);
    if (!s)
        return Z_MEM_ERROR;
    memset(&s->zs, 0, sizeof(s->zs));
    int rc;
    if (is_deflate) {
        if (!h_deflateInit2_)
            rc = Z_STREAM_ERROR;
        else
            rc = h_deflateInit2_(&s->zs, level, method, windowBits,
                                 memLevel, strategy, h_zlibVersion(),
                                 (int)sizeof(z_stream));
    } else {
        rc = h_inflateInit2_(&s->zs, windowBits, h_zlibVersion(),
                             (int)sizeof(z_stream));
    }
    if (getenv("PC_HLE_ZLIB_LOG"))
        fprintf(stderr, "[pc_hle_zlib] host init rc=%d version=%s w=%d hostfn=%p self=%p sizeofzs=%zu\n", rc, h_zlibVersion ? h_zlibVersion() : "?", windowBits, (void*)h_inflateInit2_, (void*)inflateInit2_, sizeof(z_stream));
    if (rc != Z_OK) {
        s->in_use = 0;
        g->state = 0;
        return rc;
    }
    g->msg = 0;
    g->data_type = 0;
    sync_out(g, s);
    if (getenv("PC_HLE_ZLIB_LOG"))
        fprintf(stderr, "[pc_hle_zlib] %sInit w=%d rc=%d state=%u\n",
                is_deflate ? "deflate" : "inflate", windowBits, rc, (unsigned)g->state);
    return Z_OK;
}

int inflateInit2_(struct z_stream_s *strm, int windowBits, const char *version,
                  int stream_size)
{
    return init_common(strm, version, stream_size, 0, windowBits, 0, 0, 0, 0);
}

int inflateInit_(struct z_stream_s *strm, const char *version, int stream_size)
{
    /* Guest inflateInit_.c: inflateInit2_(z, 0xf, version, stream_size). */
    return inflateInit2_(strm, 15, version, stream_size);
}

int deflateInit2_(struct z_stream_s *strm, int level, int method, int windowBits,
                  int memLevel, int strategy, const char *version,
                  int stream_size)
{
    return init_common(strm, version, stream_size, 1, windowBits, level,
                       method, memLevel, strategy);
}

int inflate(struct z_stream_s *strm, int flush)
{
    guest_zstream_t *g = (guest_zstream_t *)strm;
    pc_zslot_t *s = slot_of(g);
    if (!s || s->is_deflate || host_init() != 0)
        return Z_STREAM_ERROR;
    sync_in(g, s);
    int rc = h_inflate(&s->zs, flush);
    sync_out(g, s);
    if (getenv("PC_HLE_ZLIB_LOG"))
        fprintf(stderr, "[pc_hle_zlib] inflate flush=%d rc=%d total_in=%u total_out=%u avail_in=%u avail_out=%u\n",
                flush, rc, (unsigned)g->total_in, (unsigned)g->total_out,
                (unsigned)g->avail_in, (unsigned)g->avail_out);
    return rc;
}

int deflate(struct z_stream_s *strm, int flush)
{
    guest_zstream_t *g = (guest_zstream_t *)strm;
    pc_zslot_t *s = slot_of(g);
    if (!s || !s->is_deflate || !h_deflate || host_init() != 0)
        return Z_STREAM_ERROR;
    sync_in(g, s);
    int rc = h_deflate(&s->zs, flush);
    sync_out(g, s);
    return rc;
}

int inflateReset(struct z_stream_s *strm)
{
    guest_zstream_t *g = (guest_zstream_t *)strm;
    pc_zslot_t *s = slot_of(g);
    if (!s || s->is_deflate || !h_inflateReset)
        return Z_STREAM_ERROR;
    int rc = h_inflateReset(&s->zs);
    sync_out(g, s);
    return rc;
}

int deflateReset(struct z_stream_s *strm)
{
    guest_zstream_t *g = (guest_zstream_t *)strm;
    pc_zslot_t *s = slot_of(g);
    if (!s || !s->is_deflate || !h_deflateReset)
        return Z_STREAM_ERROR;
    int rc = h_deflateReset(&s->zs);
    sync_out(g, s);
    return rc;
}

int inflateSync(struct z_stream_s *strm)
{
    guest_zstream_t *g = (guest_zstream_t *)strm;
    pc_zslot_t *s = slot_of(g);
    if (!s || s->is_deflate || !h_inflateSync)
        return Z_STREAM_ERROR;
    sync_in(g, s);
    int rc = h_inflateSync(&s->zs);
    sync_out(g, s);
    return rc;
}

int inflateSetDictionary(struct z_stream_s *strm, const unsigned char *dictionary,
                         unsigned int dictLength)
{
    guest_zstream_t *g = (guest_zstream_t *)strm;
    pc_zslot_t *s = slot_of(g);
    if (!s || s->is_deflate || !h_inflateSetDictionary)
        return Z_STREAM_ERROR;
    sync_in(g, s);
    int rc = h_inflateSetDictionary(&s->zs, dictionary, dictLength);
    sync_out(g, s);
    return rc;
}

static int end_common(struct z_stream_s *strm, int is_deflate)
{
    guest_zstream_t *g = (guest_zstream_t *)strm;
    pc_zslot_t *s = slot_of(g);
    if (!s || s->is_deflate != is_deflate)
        return Z_STREAM_ERROR;
    int rc;
    if (is_deflate)
        rc = h_deflateEnd ? h_deflateEnd(&s->zs) : Z_STREAM_ERROR;
    else
        rc = h_inflateEnd(&s->zs);
    if (getenv("PC_HLE_ZLIB_LOG"))
        fprintf(stderr, "[pc_hle_zlib] %sEnd rc=%d total_in=%u total_out=%u\n",
                is_deflate ? "deflate" : "inflate", rc,
                (unsigned)g->total_in, (unsigned)g->total_out);
    s->in_use = 0;
    memset(&s->zs, 0, sizeof(s->zs));
    g->state = 0;
    g->msg = 0;
    return rc;
}

int inflateEnd(struct z_stream_s *strm)
{
    return end_common(strm, 0);
}

int deflateEnd(struct z_stream_s *strm)
{
    return end_common(strm, 1);
}

const char *zlibVersion(void)
{
    if (host_init() != 0 || !h_zlibVersion)
        return ZLIB_VERSION;
    return h_zlibVersion();
}
