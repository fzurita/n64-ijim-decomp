/* ijim_v2 — L1 authentic guest image loader (implementation)
 *
 * Read-only ingestion of the canonical retail .z64 header and the byte-exact
 * rom_build ELF program-header metadata. Big-endian MIPS ELF32 parsing only.
 * NO game code is copied out of rom_build; NO Ghidra lift is imported.
 */
#include "l1_loader/guest_image.h"

#include <stdio.h>
#include <string.h>

/* Minimal big-endian readers (host endianness independent). */
static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | (uint32_t)p[3];
}
static uint16_t be16(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

/* ELF32 constants (avoid pulling <elf.h> so this stays host-independent). */
#define EI_NIDENT   16
#define PT_LOAD     1
#define ELFCLASS32  1
#define ELFDATA2MSB 2   /* big-endian (MIPS) */

/* Offsets into the ELF32 header. */
#define E_TYPE     16
#define E_MACHINE  18
#define E_ENTRY    24
#define E_PHOFF    28
#define E_PHENT    42
#define E_PHNUM    44

/* Offsets into an ELF32 program header. */
#define PH_TYPE   0
#define PH_OFF    4
#define PH_VADDR  8
#define PH_FILESZ 16
#define PH_MEMSZ  20

static long slurp_at(FILE *f, long off, void *dst, size_t n) {
    if (fseek(f, off, SEEK_SET) != 0) return -1;
    size_t got = fread(dst, 1, n, f);
    return (got == n) ? (long)got : -1;
}

int ijim_guest_load_elf_metadata(const char *elf_path,
                                ijim_seg_t *segs, int max,
                                int *n_out, uint32_t *entry_out) {
    if (!elf_path || !segs || max <= 0 || !n_out || !entry_out) return -1;
    FILE *f = fopen(elf_path, "rb");
    if (!f) return -2;

    /* ELF32 header is 52 bytes; read the whole thing so e_phnum (offset 44) is valid. */
    uint8_t eh[52];
    if (slurp_at(f, 0, eh, sizeof(eh)) < 0) { fclose(f); return -3; }

    if (eh[0] != 0x7f || eh[1] != 'E' || eh[2] != 'L' || eh[3] != 'F') {
        fclose(f); return -4; /* not an ELF */
    }
    if (eh[4] != ELFCLASS32 || eh[5] != ELFDATA2MSB) {
        fclose(f); return -5; /* we only lift BE ELF32 (MIPS) */
    }

    uint32_t entry  = be32(eh + E_ENTRY);
    uint32_t phoff  = be32(eh + E_PHOFF);
    uint16_t phent  = be16(eh + E_PHENT);
    uint16_t phnum  = be16(eh + E_PHNUM);

    if (phent < 20 || phnum == 0) { fclose(f); return -6; }

    int n = 0;
    for (int i = 0; i < phnum; i++) {
        uint8_t ph[56];
        if (phent > sizeof(ph)) { fclose(f); return -7; }
        if (slurp_at(f, (long)(phoff + (uint32_t)i * phent), ph, phent) < 0) {
            fclose(f); return -8;
        }
        if (be32(ph + PH_TYPE) != PT_LOAD) continue;
        if (n >= max) break;

        ijim_seg_t *s = &segs[n];
        s->vaddr    = be32(ph + PH_VADDR);
        s->filesz   = be32(ph + PH_FILESZ);
        s->memsz    = be32(ph + PH_MEMSZ);
        s->file_off = be32(ph + PH_OFF);
        s->is_overlay = (s->vaddr >= IJIM_OVERLAY_WINDOW_LO &&
                         s->vaddr <  IJIM_OVERLAY_WINDOW_HI) ? 1 : 0;
        n++;
    }

    *n_out = n;
    *entry_out = entry;
    fclose(f);
    return 0;
}

int ijim_guest_default_retail_metadata(ijim_seg_t *segs, int max,
                                       int *n_out, uint32_t *entry_out) {
    if (!segs || max < 4 || !n_out || !entry_out) return -1;
    static const ijim_seg_t k_retail_usa_segs[4] = {
        { 0x40000400u, 0x0004cc30u, 0x0004cc30u, 0x00000400u, 0 },
        { 0x41000000u, 0x000b49b0u, 0x000b49b0u, 0x00050000u, 1 },
        { 0x40068580u, 0x00000000u, 0x00003a70u, 0x00008580u, 0 },
        { 0x410b49b0u, 0x00009cb0u, 0x00009cb0u, 0x001049b0u, 1 },
    };
    memcpy(segs, k_retail_usa_segs, sizeof(k_retail_usa_segs));
    *n_out = 4;
    *entry_out = 0x40000400u;
    return 0;
}

int ijim_guest_rom_header(const char *z64_path,
                         uint32_t *magic_out, uint32_t *entry_out) {
    if (!z64_path || !magic_out || !entry_out) return -1;
    FILE *f = fopen(z64_path, "rb");
    if (!f) return -2;
    uint8_t h[8];
    if (slurp_at(f, 0, h, 8) < 0) { fclose(f); return -3; }
    *magic_out = be32(h + 0);
    *entry_out = be32(h + 4);
    fclose(f);
    return 0;
}
