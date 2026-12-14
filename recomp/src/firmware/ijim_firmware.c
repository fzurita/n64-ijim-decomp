/* ijim_v2 — BOOT FIRMWARE POSSESSION layer — implementation (lane
 * pifBootRomAdoptW1). See ijim_firmware.h for the law; every cited line below
 * points into the read-only reference tree ~/git_repos/ares.
 */
#include "firmware/ijim_firmware.h"

#include "gates/sha256.h" /* compiled into ijim_substrate via gates/gates.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============ [tvSeedS115] console-boot platform identity derivation =======
 * Pure host-side mapping law (no guest execution, no device register, no game
 * data): derives the osTvType boot word from the CART IMAGE'S OWN HEADER so
 * libultra takes its correct regional branch. Full evidence chain in the
 * header comment at ijim_firmware.h ("console-boot platform identity"). */
int ijim_fw_os_tv_type_from_region_letter(uint8_t region_letter,
                                          uint32_t *out_value)
{
    if (!out_value) return -1;
    switch (region_letter) {
        /* NTSC country codes — mupen64plus-core src/main/rom.c
         * rom_country_code_to_system_type() "NTSC codes" arm. */
        case '7': case 'A': case 'E': case 'J':
            *out_value = IJIM_FW_OSTV_NTSC;
            return 0;
        /* PAL country codes — same function's "PAL codes" arm. */
        case 'D': case 'F': case 'I': case 'P':
        case 'S': case 'U': case 'X': case 'Y':
            *out_value = IJIM_FW_OSTV_PAL;
            return 0;
        default:
            /* Undocumented region letter: refuse, never invent platform
             * identity (substrate named-refusal doctrine). */
            return -1;
    }
}

/* ============================ names ======================================= */
const char *ijim_fw_err_name(ijim_fw_err_t e)
{
    switch (e) {
    case IJIM_FW_OK:                     return "FW-OK";
    case IJIM_FW_ERR_MANIFEST_UNREADABLE:return "FW-MANIFEST-UNREADABLE";
    case IJIM_FW_ERR_MANIFEST_PARSE:     return "FW-MANIFEST-PARSE";
    case IJIM_FW_ERR_FILE_UNREADABLE:    return "FW-FILE-UNREADABLE";
    case IJIM_FW_ERR_SIZE_MISMATCH:      return "FW-SIZE-MISMATCH";
    case IJIM_FW_ERR_DIGEST_MISMATCH:    return "FW-DIGEST-MISMATCH";
    case IJIM_FW_ERR_NOT_SELECTED:       return "FW-NOT-SELECTED";
    case IJIM_FW_ERR_OUT_OF_IMAGE:       return "FW-OUT-OF-IMAGE";
    case IJIM_FW_ERR_ALIGN:              return "FW-ALIGN";
    default:                             return "FW-?";
    }
}

const char *ijim_fw_region_name(ijim_fw_region_t r)
{
    return r == IJIM_FW_REGION_NTSC ? "NTSC"
         : r == IJIM_FW_REGION_PAL  ? "PAL" : "?";
}

/* ============================ state ======================================= */
typedef struct {
    int      present;                 /* manifest block parsed               */
    char     path[1024];
    char     sha256[IJIM_FW_SHA_HEXLEN + 1];
    uint32_t size_bytes;
} manifest_entry_t;

static char            MANIFEST_RAW[1u << 20];       /* manifest text cap    */
static manifest_entry_t ENTRY[IJIM_FW_REGION_COUNT]; /* parsed expectations  */
static int             MANIFEST_OK;

static uint8_t         IMAGE[IJIM_FW_IMAGE_BYTES];   /* published image only */
static int             SERVING;
static ijim_fw_region_t SERVING_REGION;
static char            SERVING_SHA[IJIM_FW_SHA_HEXLEN + 1];
static uint64_t        N_SERVED;

void ijim_fw_reset(void)
{
    memset(MANIFEST_RAW, 0, sizeof(MANIFEST_RAW));
    memset(ENTRY, 0, sizeof(ENTRY));
    memset(IMAGE, 0, sizeof(IMAGE));
    memset(SERVING_SHA, 0, sizeof(SERVING_SHA));
    MANIFEST_OK = 0;
    SERVING = 0;
    SERVING_REGION = IJIM_FW_REGION_NTSC; /* meaningless while !SERVING      */
    N_SERVED = 0;
}

/* ============================ manifest ==================================== */
/* Strict-subset parser. The manifest is OUR artifact
 * ($IJIM_RUNS/hw_firmware/hw_firmware_manifest.json, schema
 * ijim_v2.hw_firmware.manifest.v1); we require the EXACT token form
 * `"region": "NTSC"` / `"region": "PAL"` (exactly one each), and for each
 * region the FORWARD-nearest `"path": "`, `"size_bytes":` and `"sha256": "`
 * keys. Anything else in the JSON (corroboration records, notes) is inert to
 * this parser. A duplicate region token is a parse failure — two NTSC blocks
 * could disagree, and we refuse to choose. */
static long count_token(const char *hay, const char *tok)
{
    long n = 0;
    const char *p = hay;
    size_t tl = strlen(tok);
    while ((p = strstr(p, tok)) != NULL) { n++; p += tl; }
    return n;
}

static const char *find_key_after(const char *from, const char *key)
{
    const char *p = strstr(from, key);
    if (!p) return NULL;
    return p + strlen(key);
}

static int parse_hex64(const char *s, char *out) /* -> 0 ok */
{
    for (int i = 0; i < IJIM_FW_SHA_HEXLEN; i++) {
        char c = s[i];
        int ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
        if (!ok) return -1;
        out[i] = c;
    }
    out[IJIM_FW_SHA_HEXLEN] = 0;
    return s[IJIM_FW_SHA_HEXLEN] == '"' ? 0 : -1;
}

static int parse_entry(const char *region_tok, ijim_fw_region_t region)
{
    manifest_entry_t *e = &ENTRY[region];
    const char *p = find_key_after(region_tok, "\"path\": \"");
    if (!p) return -1;
    const char *q = strchr(p, '"');
    if (!q || q - p == 0 || q - p >= (long)sizeof(e->path)) return -1;
    memcpy(e->path, p, (size_t)(q - p));
    e->path[q - p] = 0;

    p = find_key_after(q, "\"size_bytes\":");
    if (!p) return -1;
    char *endp = NULL;
    unsigned long sz = strtoul(p, &endp, 10);
    if (endp == p) return -1;
    e->size_bytes = (uint32_t)sz;

    p = find_key_after(endp, "\"sha256\": \"");
    if (!p) return -1;
    if (parse_hex64(p, e->sha256) != 0) return -1;
    e->present = 1;
    return 0;
}

int ijim_fw_load_manifest(const char *manifest_path)
{
    ijim_fw_reset();
    FILE *f = fopen(manifest_path, "rb");
    if (!f) return -1;
    size_t got = fread(MANIFEST_RAW, 1, sizeof(MANIFEST_RAW) - 1, f);
    fclose(f);
    MANIFEST_RAW[got] = 0;
    if (got == 0 || got >= sizeof(MANIFEST_RAW) - 1) return -1; /* truncated cap */

    static const char *tok[IJIM_FW_REGION_COUNT] = {
        "\"region\": \"NTSC\"", "\"region\": \"PAL\""
    };
    for (int r = 0; r < IJIM_FW_REGION_COUNT; r++) {
        if (count_token(MANIFEST_RAW, tok[r]) != 1) return -1;
        const char *at = strstr(MANIFEST_RAW, tok[r]);
        if (parse_entry(at, (ijim_fw_region_t)r) != 0) return -1;
        /* cross-check region name agreement with the block token */
        if ((r == (int)IJIM_FW_REGION_NTSC) !=
            (strstr(ENTRY[r].path, "ntsc") != NULL)) return -1;
        if ((r == (int)IJIM_FW_REGION_PAL) !=
            (strstr(ENTRY[r].path, "pal") != NULL)) return -1;
    }
    MANIFEST_OK = 1;
    return 0;
}

/* ============================ select (integrity gate) ====================== */
ijim_fw_err_t ijim_fw_select(ijim_fw_region_t r)
{
    if (!MANIFEST_OK || !ENTRY[r].present) return IJIM_FW_ERR_MANIFEST_PARSE;

    /* Manifest-declared size must EQUAL the hardware window law (ares
     * n64/pif/pif.cpp:12 rom.allocate(0x7c0)). A manifest that declares a
     * different size is refused — the window extent is not manifest-
     * configurable. */
    if (ENTRY[r].size_bytes != IJIM_FW_IMAGE_BYTES)
        return IJIM_FW_ERR_SIZE_MISMATCH;

    FILE *f = fopen(ENTRY[r].path, "rb");
    if (!f) return IJIM_FW_ERR_FILE_UNREADABLE;
    uint8_t scratch[IJIM_FW_IMAGE_BYTES + 1]; /* +1: oversize detection      */
    size_t got = fread(scratch, 1, sizeof(scratch), f);
    fclose(f);
    if (got != IJIM_FW_IMAGE_BYTES) {
        memset(scratch, 0, sizeof(scratch));          /* never cache partials */
        return IJIM_FW_ERR_SIZE_MISMATCH;  /* truncated (got<1984) or bloated */
    }

    char hex[IJIM_FW_SHA_HEXLEN + 1];
    ijim_sha256_hex(scratch, IJIM_FW_IMAGE_BYTES, hex);
    if (strcmp(hex, ENTRY[r].sha256) != 0) {
        memset(scratch, 0, sizeof(scratch));          /* refuse loudly, name  */
        return IJIM_FW_ERR_DIGEST_MISMATCH;
    }

    /* Full match -> publish atomically; a prior region's image is dropped
     * wholesale first (explicit selection; NO mixed-region state). */
    memset(IMAGE, 0, sizeof(IMAGE));
    memcpy(IMAGE, scratch, IJIM_FW_IMAGE_BYTES);
    memset(scratch, 0, sizeof(scratch));              /* scrub scratch       */
    SERVING = 1;
    SERVING_REGION = r;
    memcpy(SERVING_SHA, hex, sizeof(SERVING_SHA));
    N_SERVED = 0;
    return IJIM_FW_OK;
}

/* ============================ serving ===================================== */
static uint32_t le32(const uint8_t *p)
{
    /* Same arithmetic as ijim_devwin.c load32 and the ares lsb model
     * (n64/memory/lsb/readable.hpp: load keeps raw file bytes on an LE host;
     * read<Word> = *(u32*)&data[address & maskWord ^ 0]). */
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

ijim_fw_err_t ijim_fw_rom_word(uint32_t phys, uint32_t *out)
{
    if (!out) return IJIM_FW_ERR_ALIGN;
    uint32_t a = phys & IJIM_FW_ROM_MASK;      /* ares pif/io.cpp:2          */
    if (a > IJIM_FW_ROM_LAST_WORD)             /* RAM hole: devwin answers   *
                                                * (ares pif/io.cpp:7-8)      */
        return IJIM_FW_ERR_OUT_OF_IMAGE;
    if (!SERVING) return IJIM_FW_ERR_NOT_SELECTED; /* gate keeps refusing    */
    if (a & 3u) return IJIM_FW_ERR_ALIGN;
    *out = le32(&IMAGE[a]);                    /* ares pif/io.cpp:5          *
                                                * rom.read<Word>(address)    */
    N_SERVED++;
    return IJIM_FW_OK;
}

/* ============================ witnesses ==================================== */
int ijim_fw_has_image(ijim_fw_region_t r)
{
    return MANIFEST_OK && ENTRY[r].present;
}
int ijim_fw_is_serving(void) { return SERVING; }
ijim_fw_region_t ijim_fw_serving_region(void) { return SERVING_REGION; }
const char *ijim_fw_served_sha256(void) { return SERVING ? SERVING_SHA : NULL; }
uint64_t ijim_fw_served_reads(void) { return N_SERVED; }

const char *ijim_fw_expect_path(ijim_fw_region_t r)
{
    return (MANIFEST_OK && ENTRY[r].present) ? ENTRY[r].path : NULL;
}
const char *ijim_fw_expect_sha256(ijim_fw_region_t r)
{
    return (MANIFEST_OK && ENTRY[r].present) ? ENTRY[r].sha256 : NULL;
}
uint32_t ijim_fw_expect_size(ijim_fw_region_t r)
{
    return (MANIFEST_OK && ENTRY[r].present) ? ENTRY[r].size_bytes : 0u;
}
