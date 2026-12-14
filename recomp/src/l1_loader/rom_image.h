/* ijim_v2 — L1 ROM image ingestion: read-only .z64 byte stream + DUALSPAN
 * mapping + whole-file MD5 integrity gate.
 *
 * L1 territory: the ONLY place v2 opens the retail ROM byte stream. The L2 PI
 * device model consumes ROM bytes exclusively through this handle; no L2 module
 * opens files itself. Read-only: this layer never writes to the ROM path and
 * never mutates the legacy repo (assets flow IN, nothing flows back — README).
 *
 * DUALSPAN LAW (campaign doctrine; overlay anchor MEASURED organically by lane
 * v2RiskR1TlbTraceS1, docs/v2RiskR1TlbTraceS1_impl_2026-11-20.md §4.1:
 * first gameplay overlay chunk arms at PI_PBUS 0x1004dc30 => file_off 0x4DC30):
 *   main image : file_off = ram - 0x7FFFF400
 *   overlay    : file_off = 0x4DC30 + (ram - 0x81000000)
 *
 * Integrity: the retail ROM md5 is 70de1eab508596b6bbefd168b5d07194
 * (ground fact also quoted in guest_image.h). ijim_rom_open() refuses any image
 * whose whole-file MD5 does not match the caller-supplied expected digest, so
 * no device model can ever run against an unverified image.
 */
#ifndef IJIM_V2_ROM_IMAGE_H
#define IJIM_V2_ROM_IMAGE_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#define IJIM_ROM_MD5_HEXLEN 32

typedef struct {
    FILE *f;                    /* read-only handle (opened "rb") */
    long  size;                 /* byte size of the image */
    char  md5_hex[33];          /* whole-file MD5, lowercase hex, computed at open */
} ijim_rom_t;

/* RFC 1321 MD5 over a memory buffer -> lowercase hex out[33].
 * Used for the ROM integrity gate; self-tested against the RFC vectors. */
void ijim_md5_hex(const void *data, size_t len, char out[33]);

/* Open the ROM read-only and verify its whole-file MD5 against expected_md5_hex.
 * expected_md5_hex may be NULL only in tests that deliberately skip the gate;
 * production callers MUST pass the retail digest. Returns 0 on success:
 *   -2 cannot open, -3 size read, -4 digest mismatch (image REFUSED).
 * On refusal the handle is left closed and zeroed. */
int ijim_rom_open(ijim_rom_t *rom, const char *path, const char *expected_md5_hex);

/* Read len bytes at file_off from the attached image into dst.
 * Returns 0 on success, -1 unattached, -2 range beyond EOF, -3 short read. */
int ijim_rom_read(const ijim_rom_t *rom, uint32_t file_off, void *dst, uint32_t len);

void ijim_rom_close(ijim_rom_t *rom);

/* DUALSPAN mapping helpers (pure arithmetic, cited above). These convert a GUEST
 * RAM address to the ROM file offset that backs it in each span. The PI device
 * model derives its file offset from the cart bus address (see pi.h); these
 * helpers exist so callers/tests can cross-check the two derivations. */
static inline uint32_t ijim_dualspan_main_file_off(uint32_t ram_addr) {
    return ram_addr - 0x7FFFF400u;
}
static inline uint32_t ijim_dualspan_overlay_file_off(uint32_t ram_addr) {
    return 0x4DC30u + (ram_addr - 0x81000000u);
}

#endif /* IJIM_V2_ROM_IMAGE_H */
