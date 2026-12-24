/* [ws3Saves] See pc_persistence.h for protocol + enable law. */
#include "pc_persistence.h"
#include "pc_config.h" /* [ws5Pack] config tier */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#include <io.h>
#else
#include <unistd.h>
#endif

typedef struct {
    int init_done;
    int interactive_default;
    int eep_enabled;
    int pak_enabled;
    char eep_path[560];
    char pak_path[560];
    uint32_t eep_size;
    uint8_t eep[PC_PERSIST_EEP_MAX];
    uint8_t pak[PC_PERSIST_PAK_SIZE];
    unsigned eep_busy_polls;
    uint64_t eep_write_count;
    unsigned long census[5][PC_PERSIST_C_NKINDS];
} pc_persist_t;

static pc_persist_t g_persist;

static int path_is_off(const char *v)
{
    return !strcmp(v, "off") || !strcmp(v, "none") || !strcmp(v, "0");
}

/* mkdir -p for the parent dir of path (best effort; failure is
 * reported by the caller's open). Handles both '/' and '\\' on Windows. */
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
                continue; /* skip Windows drive prefix like C:\ */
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

/* Atomic flush: write <path>.tmp, fflush, atomically replace <path>. */
static int atomic_flush(const char *path, const uint8_t *data, size_t len)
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

static long file_size_of(const char *path)
{
    struct stat st;
    if (stat(path, &st) != 0)
        return -1;
    return (long)st.st_size;
}

/* Load len bytes from path into dst. Returns 0 ok (missing file =>
 * zero-filled, created on first flush), -1 wrong size, -2 IO error. */
static int load_image(const char *path, uint8_t *dst, size_t len)
{
    memset(dst, 0, len);
    long sz = file_size_of(path);
    if (sz < 0)
        return 0;
    if ((size_t)sz != len)
        return -1;
    FILE *f = fopen(path, "rb");
    if (!f)
        return -2;
    size_t got = fread(dst, 1, len, f);
    fclose(f);
    return got == len ? 0 : -2;
}

static void default_data_dir(char *buf, size_t len)
{
    const char *xdg = getenv("XDG_DATA_HOME");
    if (xdg && xdg[0]) {
        snprintf(buf, len, "%s/ijim_pc_port", xdg);
        return;
    }
#ifdef _WIN32
    const char *local = getenv("LOCALAPPDATA");
    if (local && local[0]) {
        snprintf(buf, len, "%s/ijim_pc_port", local);
        return;
    }
    const char *home = getenv("USERPROFILE");
    if (!home || !home[0])
        home = getenv("HOME");
#else
    const char *home = getenv("HOME");
#endif
    if (!home || !home[0])
        home = ".";
    snprintf(buf, len, "%s/.local/share/ijim_pc_port", home);
}

static void census_atexit(void)
{
    const char *e = getenv("IJIM_PIF_CENSUS");
    if (e && e[0] == '1')
        pc_persist_census_print();
}

void pc_persist_set_interactive_default(int on)
{
    g_persist.interactive_default = on ? 1 : 0;
}

void pc_persist_reset_busy(void)
{
    g_persist.eep_busy_polls = 0;
}

uint64_t pc_persist_eep_write_count(void)
{
    return g_persist.eep_write_count;
}

void pc_persist_init_once(void)
{
    if (g_persist.init_done)
        return;
    g_persist.init_done = 1;
    atexit(census_atexit);

    char def_dir[512];
    default_data_dir(def_dir, sizeof(def_dir));
    char def_eep[560], def_pak[560];
    snprintf(def_eep, sizeof(def_eep), "%s/eeprom.bin", def_dir);
    snprintf(def_pak, sizeof(def_pak), "%s/controllerpak0.mpk", def_dir);

    /* [ws5Pack] precedence env > config > interactive default > inert:
     * IJIM_SAVES (when set) beats config and interactive defaults; in
     * interactive mode EEPROM defaults ON (unless IJIM_SAVES=0 or
     * IJIM_EEPROM_PATH=off) while headless/stub stays inert. */
    const char *saves = getenv("IJIM_SAVES");
    const pc_config_t *cfg = pc_config_get();
    const int saves_on = saves ? (saves[0] == '1') : cfg->saves_on;
    const int eep_on = saves ? (saves[0] == '1')
                             : (cfg->saves_on || g_persist.interactive_default);

    /* --- EEPROM --- */
    const char *eep_env = getenv("IJIM_EEPROM_PATH");
    const char *eep_path = NULL;
    if (eep_env && eep_env[0] && !path_is_off(eep_env))
        eep_path = eep_env;
    else if (!eep_env && cfg->eeprom_path[0])
        eep_path = cfg->eeprom_path;
    else if (eep_on && !(eep_env && path_is_off(eep_env)))
        eep_path = def_eep;
    if (eep_path) {
        const char *sz_env = getenv("IJIM_EEP_SIZE");
        uint32_t want = 0;
        if (sz_env && !strcmp(sz_env, "512"))
            want = 512;
        else if (sz_env && !strcmp(sz_env, "2048"))
            want = 2048;
        long fsz = file_size_of(eep_path);
        if (!want)
            want = (fsz == 2048) ? 2048 : 512;
        if (fsz >= 0 && (uint32_t)fsz != want) {
            /* An existing file of the other legal size selects that
             * size unless IJIM_EEP_SIZE pinned one explicitly. */
            if (!sz_env && (fsz == 512 || fsz == 2048))
                want = (uint32_t)fsz;
            else {
                fprintf(stderr, "[ws3saves] IJIM_EEPROM_PATH=%s size %ld "
                                "!= device size %u: EEPROM DISABLED\n",
                        eep_path, fsz, want);
                eep_path = NULL;
            }
        }
        if (eep_path) {
            int rc = load_image(eep_path, g_persist.eep, want);
            if (rc != 0) {
                fprintf(stderr, "[ws3saves] EEPROM image %s load failed "
                                "(rc=%d): EEPROM DISABLED\n",
                        eep_path, rc);
            } else {
                g_persist.eep_enabled = 1;
                g_persist.eep_size = want;
                snprintf(g_persist.eep_path,
                         sizeof(g_persist.eep_path), "%s", eep_path);
                if (fsz < 0) {
                    /* Fresh device: materialise the zero image so the
                     * file exists for inspection/round-trip legs. */
                    atomic_flush(g_persist.eep_path, g_persist.eep, want);
                }
                fprintf(stderr, "[ws3saves] EEPROM enabled: %s (%u B, "
                                "type 0x%04x)\n",
                        g_persist.eep_path, want,
                        want == 2048 ? 0xC000 : 0x8000);
            }
        }
    }

    /* --- Controller Pak --- */
    const char *pak_env = getenv("IJIM_PAK_PATH");
    const char *pak_path = NULL;
    if (pak_env && pak_env[0] && !path_is_off(pak_env))
        pak_path = pak_env;
    else if (!pak_env && cfg->pak_path[0])
        pak_path = cfg->pak_path;
    else if (saves_on && !(pak_env && path_is_off(pak_env)))
        pak_path = def_pak;
    if (pak_path) {
        long fsz = file_size_of(pak_path);
        if (fsz >= 0 && fsz != (long)PC_PERSIST_PAK_SIZE) {
            fprintf(stderr, "[ws3saves] IJIM_PAK_PATH=%s size %ld != "
                            "32768: Pak DISABLED\n",
                    pak_path, fsz);
        } else {
            int rc = load_image(pak_path, g_persist.pak,
                                PC_PERSIST_PAK_SIZE);
            if (rc != 0) {
                fprintf(stderr, "[ws3saves] Pak image %s load failed "
                                "(rc=%d): Pak DISABLED\n",
                        pak_path, rc);
            } else {
                g_persist.pak_enabled = 1;
                snprintf(g_persist.pak_path,
                         sizeof(g_persist.pak_path), "%s", pak_path);
                if (fsz < 0)
                    atomic_flush(g_persist.pak_path, g_persist.pak,
                                 PC_PERSIST_PAK_SIZE);
                fprintf(stderr, "[ws3saves] Controller Pak enabled: %s "
                                "(32768 B)\n",
                        g_persist.pak_path);
            }
        }
    }
}

const char *pc_persist_eep_path(void)
{
    pc_persist_init_once();
    return g_persist.eep_enabled ? g_persist.eep_path : "";
}

const char *pc_persist_pak_path(void)
{
    pc_persist_init_once();
    return g_persist.pak_enabled ? g_persist.pak_path : "";
}

void pc_persist_default_data_dir(char *buf, unsigned len)
{
    if (!buf || !len) {
        return;
    }
    default_data_dir(buf, len);
}

int pc_persist_flush_now(void)
{
    pc_persist_init_once();
    int rc = 0;
    if (g_persist.eep_enabled &&
        atomic_flush(g_persist.eep_path, g_persist.eep, g_persist.eep_size) != 0)
        rc = -1;
    if (g_persist.pak_enabled &&
        atomic_flush(g_persist.pak_path, g_persist.pak, PC_PERSIST_PAK_SIZE) != 0)
        rc = -1;
    return rc;
}



int pc_persist_eep_enabled(void)
{
    pc_persist_init_once();
    return g_persist.eep_enabled;
}

int pc_persist_pak_enabled(void)
{
    pc_persist_init_once();
    return g_persist.pak_enabled;
}

uint32_t pc_persist_eep_size(void)
{
    pc_persist_init_once();
    return g_persist.eep_enabled ? g_persist.eep_size : 0;
}

int pc_persist_eep_busy_poll(void)
{
    pc_persist_init_once();
    if (!g_persist.eep_enabled)
        return 0;
    if (g_persist.eep_busy_polls > 0) {
        g_persist.eep_busy_polls--;
        return 1;
    }
    return 0;
}

int pc_persist_eep_read(uint8_t addr, uint8_t out[8])
{
    pc_persist_init_once();
    uint32_t base = (uint32_t)addr * 8u;
    if (!g_persist.eep_enabled || base + 8 > g_persist.eep_size ||
        g_persist.eep_busy_polls > 0) {
        memset(out, 0xFF, 8); /* ares busy/oob read fill */
        return -1;
    }
    memcpy(out, g_persist.eep + base, 8);
    return 0;
}

int pc_persist_eep_write(uint8_t addr, const uint8_t data[8])
{
    pc_persist_init_once();
    uint32_t base = (uint32_t)addr * 8u;
    if (!g_persist.eep_enabled || base + 8 > g_persist.eep_size)
        return -1;
    if (g_persist.eep_busy_polls > 0)
        return 1; /* busy: store ignored (ares) */
    memcpy(g_persist.eep + base, data, 8);
    g_persist.eep_busy_polls = PC_PERSIST_EEP_BUSY_POLLS;
    g_persist.eep_write_count++;
    if (atomic_flush(g_persist.eep_path, g_persist.eep,
                     g_persist.eep_size) != 0)
        fprintf(stderr, "[ws3saves] EEPROM flush FAILED: %s\n",
                g_persist.eep_path);
    return 0;
}

uint8_t pc_persist_address_crc(uint16_t block_addr)
{
    /* libultra __osContAddressCrc (crc.c member 0), verbatim shape. */
    uint8_t temp = 0;
    uint16_t addr = block_addr;
    for (int i = 0; i < 16; i++) {
        uint8_t tap = (temp & 0x10) ? 0x15 : 0;
        temp = (uint8_t)(temp << 1);
        temp |= (addr & 0x400) ? 1 : 0;
        addr = (uint16_t)(addr << 1);
        temp ^= tap;
    }
    return temp & 0x1F;
}

uint8_t pc_persist_data_crc(const uint8_t data[32])
{
    /* libultra __osContDataCrc (crc.c member 1), verbatim shape. */
    uint8_t temp = 0;
    for (int i = 0; i <= 32; i++) {
        for (int j = 7; j > -1; j--) {
            uint8_t mask = (temp & 0x80) ? 0x85 : 0;
            temp = (uint8_t)(temp << 1);
            if (i == 32) {
                temp &= 0xFF;
            } else {
                temp |= (data[i] & (1 << j)) ? 1 : 0;
            }
            temp ^= mask;
        }
    }
    return temp;
}

/* Decode addr2 (big-endian (block<<5)|crc) -> byte offset, or -1 on
 * address-CRC mismatch / out of the 32KiB device. */
static int pak_offset(const uint8_t addr2[2])
{
    uint16_t raw = ((uint16_t)addr2[0] << 8) | addr2[1];
    uint16_t block = raw >> 5;
    if (pc_persist_address_crc(block) != (raw & 0x1F))
        return -1;
    uint32_t off = (uint32_t)block * 32u; /* raw>>5 already block */
    /* Packet carries byte-address<<0? No: libultra sends the block
     * number in the high bits: address=(block<<5)|crc where the
     * caller's "address" is the 32-byte block index (contramread.c
     * __osPackRamReadData). Byte offset = block*32. */
    if (off + 32 > PC_PERSIST_PAK_SIZE)
        return -1;
    return (int)off;
}

int pc_persist_pak_read(const uint8_t addr2[2], uint8_t out[32])
{
    pc_persist_init_once();
    if (!g_persist.pak_enabled)
        return 0;
    int off = pak_offset(addr2);
    if (off < 0)
        return 0;
    memcpy(out, g_persist.pak + off, 32);
    return 1;
}

int pc_persist_pak_write(const uint8_t addr2[2], const uint8_t data[32])
{
    pc_persist_init_once();
    if (!g_persist.pak_enabled)
        return 0;
    int off = pak_offset(addr2);
    if (off < 0)
        return 0;
    memcpy(g_persist.pak + off, data, 32);
    if (atomic_flush(g_persist.pak_path, g_persist.pak,
                     PC_PERSIST_PAK_SIZE) != 0)
        fprintf(stderr, "[ws3saves] Pak flush FAILED: %s\n",
                g_persist.pak_path);
    return 1;
}

void pc_persist_census_hit(int channel, int kind)
{
    if (channel < 0 || channel > 4 || kind < 0 ||
        kind >= PC_PERSIST_C_NKINDS)
        return;
    g_persist.census[channel][kind]++;
}

void pc_persist_census_print(void)
{
    static const char *names[PC_PERSIST_C_NKINDS] = {
        "info", "read_buttons", "pak_read", "pak_write",
        "eep_status", "eep_read", "eep_write", "other",
    };
    fprintf(stderr, "[ws3saves-census] eep_enabled=%d pak_enabled=%d\n",
            g_persist.eep_enabled, g_persist.pak_enabled);
    for (int ch = 0; ch < 5; ch++) {
        unsigned long tot = 0;
        for (int k = 0; k < PC_PERSIST_C_NKINDS; k++)
            tot += g_persist.census[ch][k];
        if (!tot)
            continue;
        fprintf(stderr, "[ws3saves-census] ch%d total=%lu:", ch, tot);
        for (int k = 0; k < PC_PERSIST_C_NKINDS; k++)
            if (g_persist.census[ch][k])
                fprintf(stderr, " %s=%lu", names[k],
                        g_persist.census[ch][k]);
        fprintf(stderr, "\n");
    }
}
