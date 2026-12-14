/* ijim_v2 — L1 ROM image ingestion implementation.
 *
 * Read-only .z64 access + RFC 1321 MD5 integrity gate. The MD5 here is written
 * from the RFC 1321 reference (public specification), not copied from any
 * third-party emulator tree. Self-tested in tests/test_pi.c against the RFC's
 * own vectors ("" and "abc") before the ROM gate is trusted.
 */
#include "l1_loader/rom_image.h"

#include <string.h>

/* ---------------- MD5 (RFC 1321) ---------------- */

typedef struct {
    uint32_t a, b, c, d;
    uint64_t bitlen;
    uint8_t  buf[64];
    size_t   buflen;
} md5_ctx_t;

static const uint32_t MD5_K[64] = {
    0xd76aa478u, 0xe8c7b756u, 0x242070dbu, 0xc1bdceeeu,
    0xf57c0fafu, 0x4787c62au, 0xa8304613u, 0xfd469501u,
    0x698098d8u, 0x8b44f7afu, 0xffff5bb1u, 0x895cd7beu,
    0x6b901122u, 0xfd987193u, 0xa679438eu, 0x49b40821u,
    0xf61e2562u, 0xc040b340u, 0x265e5a51u, 0xe9b6c7aau,
    0xd62f105du, 0x02441453u, 0xd8a1e681u, 0xe7d3fbc8u,
    0x21e1cde6u, 0xc33707d6u, 0xf4d50d87u, 0x455a14edu,
    0xa9e3e905u, 0xfcefa3f8u, 0x676f02d9u, 0x8d2a4c8au,
    0xfffa3942u, 0x8771f681u, 0x6d9d6122u, 0xfde5380cu,
    0xa4beea44u, 0x4bdecfa9u, 0xf6bb4b60u, 0xbebfbc70u,
    0x289b7ec6u, 0xeaa127fau, 0xd4ef3085u, 0x04881d05u,
    0xd9d4d039u, 0xe6db99e5u, 0x1fa27cf8u, 0xc4ac5665u,
    0xf4292244u, 0x432aff97u, 0xab9423a7u, 0xfc93a039u,
    0x655b59c3u, 0x8f0ccc92u, 0xffeff47du, 0x85845dd1u,
    0x6fa87e4fu, 0xfe2ce6e0u, 0xa3014314u, 0x4e0811a1u,
    0xf7537e82u, 0xbd3af235u, 0x2ad7d2bbu, 0xeb86d391u
};

static const uint8_t MD5_S[64] = {
    7, 12, 17, 22,  7, 12, 17, 22,  7, 12, 17, 22,  7, 12, 17, 22,
    5,  9, 14, 20,  5,  9, 14, 20,  5,  9, 14, 20,  5,  9, 14, 20,
    4, 11, 16, 23,  4, 11, 16, 23,  4, 11, 16, 23,  4, 11, 16, 23,
    6, 10, 15, 21,  6, 10, 15, 21,  6, 10, 15, 21,  6, 10, 15, 21
};

static inline uint32_t rotl32(uint32_t x, uint32_t c) {
    return (x << c) | (x >> (32u - c));
}

static void md5_compress(md5_ctx_t *m, const uint8_t blk[64]) {
    uint32_t M[16];
    for (int i = 0; i < 16; i++)
        M[i] = (uint32_t)blk[4*i] | ((uint32_t)blk[4*i+1] << 8) |
               ((uint32_t)blk[4*i+2] << 16) | ((uint32_t)blk[4*i+3] << 24);

    uint32_t a = m->a, b = m->b, c = m->c, d = m->d;
    for (int i = 0; i < 64; i++) {
        uint32_t f, g;
        if (i < 16)      { f = (b & c) | (~b & d);          g = (uint32_t)i; }
        else if (i < 32) { f = (d & b) | (~d & c);          g = (5u*(uint32_t)i + 1u) % 16u; }
        else if (i < 48) { f = b ^ c ^ d;                   g = (3u*(uint32_t)i + 5u) % 16u; }
        else             { f = c ^ (b | ~d);                g = (7u*(uint32_t)i) % 16u; }
        uint32_t tmp = d; d = c; c = b;
        b = b + rotl32(a + f + MD5_K[i] + M[g], MD5_S[i]);
        a = tmp;
    }
    m->a += a; m->b += b; m->c += c; m->d += d;
}

static void md5_init(md5_ctx_t *m) {
    m->a = 0x67452301u; m->b = 0xefcdab89u;
    m->c = 0x98badcfeu; m->d = 0x10325476u;
    m->bitlen = 0; m->buflen = 0;
}

/* Append bytes WITHOUT message-bit accounting (padding path uses this). */
static void md5_append_raw(md5_ctx_t *m, const uint8_t *data, size_t len) {
    while (len > 0) {
        size_t take = 64u - m->buflen;
        if (take > len) take = len;
        memcpy(m->buf + m->buflen, data, take);
        m->buflen += take; data += take; len -= take;
        if (m->buflen == 64) { md5_compress(m, m->buf); m->buflen = 0; }
    }
}

static void md5_update(md5_ctx_t *m, const uint8_t *data, size_t len) {
    m->bitlen += (uint64_t)len * 8u;
    md5_append_raw(m, data, len);
}

static void md5_final(md5_ctx_t *m, char out[33]) {
    uint64_t bits = m->bitlen;
    uint8_t pad = 0x80u;
    md5_append_raw(m, &pad, 1);
    uint8_t zero = 0x00u;
    while (m->buflen != 56u) md5_append_raw(m, &zero, 1);
    uint8_t lenb[8];
    for (int i = 0; i < 8; i++) lenb[i] = (uint8_t)((bits >> (8*i)) & 0xFFu);
    md5_append_raw(m, lenb, 8);   /* fills to 64 and compresses the final block */

    static const char hex[] = "0123456789abcdef";
    uint32_t words[4] = { m->a, m->b, m->c, m->d };
    /* MD5 digests are the LITTLE-ENDIAN byte dump of the four state words:
     * each byte emitted high-nibble-first. */
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            uint8_t byte = (uint8_t)((words[i] >> (8*j)) & 0xFFu);
            out[i*8 + 2*j]     = hex[(byte >> 4) & 0xFu];
            out[i*8 + 2*j + 1] = hex[byte & 0xFu];
        }
    out[32] = '\0';
}

void ijim_md5_hex(const void *data, size_t len, char out[33]) {
    md5_ctx_t m;
    md5_init(&m);
    md5_update(&m, (const uint8_t *)data, len);
    md5_final(&m, out);
}

/* ---------------- ROM handle ---------------- */

int ijim_rom_open(ijim_rom_t *rom, const char *path, const char *expected_md5_hex) {
    if (!rom || !path) return -1;
    memset(rom, 0, sizeof(*rom));

    FILE *f = fopen(path, "rb");
    if (!f) return -2;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return -3; }
    long size = ftell(f);
    if (size <= 0) { fclose(f); return -3; }
    if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return -3; }

    /* Whole-file MD5 streamed through the same read-only handle. */
    md5_ctx_t m;
    md5_init(&m);
    uint8_t chunk[65536];
    size_t got;
    while ((got = fread(chunk, 1, sizeof(chunk), f)) > 0)
        md5_update(&m, chunk, got);
    char digest[33];
    md5_final(&m, digest);

    if (expected_md5_hex && strcmp(digest, expected_md5_hex) != 0) {
        /* Integrity gate: REFUSE the image. Never hand an unverified byte
         * stream to a device model. */
        fclose(f);
        return -4;
    }

    rom->f = f;
    rom->size = size;
    memcpy(rom->md5_hex, digest, 33);
    return 0;
}

int ijim_rom_read(const ijim_rom_t *rom, uint32_t file_off, void *dst, uint32_t len) {
    if (!rom || !rom->f || !dst) return -1;
    if ((uint64_t)file_off + (uint64_t)len > (uint64_t)rom->size) return -2;
    if (fseek(rom->f, (long)file_off, SEEK_SET) != 0) return -3;
    size_t got = fread(dst, 1, len, rom->f);
    return (got == len) ? 0 : -3;
}

void ijim_rom_close(ijim_rom_t *rom) {
    if (rom && rom->f) { fclose(rom->f); rom->f = NULL; rom->size = 0; rom->md5_hex[0] = '\0'; }
}
