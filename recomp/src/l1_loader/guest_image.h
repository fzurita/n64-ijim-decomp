/* ijim_v2 — L1 authentic guest image loader
 *
 * Reads the canonical retail .z64 header and consumes the byte-exact
 * rom_build/build/ijim_game.elf PROGRAM-HEADER METADATA read-only. This layer does
 * NOT copy game code out of rom_build and does NOT import any Ghidra lift; it only
 * exposes the segment map (VAs / sizes / file offsets) that the L2 substrate will
 * later DMA organically in Phase 1b.
 *
 * Ground facts (re-verified 2026-11-20, recompV2FeasibilityP0 §1b):
 *   entry            0x40000400   (console EP 0x80000400 in KUSEG form)
 *   main LOAD        0x40000400   filesz 0x4CC30
 *   overlay .ovl.text 0x41000000 filesz 0xB49B0
 *   overlay .ovl.data 0x410b49b0 filesz 0x9CB0   (text+data = 0xBE660 ~ PI-DMA 0xBE620)
 *   retail ROM md5   70de1eab508596b6bbefd168b5d07194
 */
#ifndef IJIM_V2_GUEST_IMAGE_H
#define IJIM_V2_GUEST_IMAGE_H

#include <stdint.h>

#define IJIM_OVERLAY_WINDOW_LO 0x41000000u
#define IJIM_OVERLAY_WINDOW_HI 0x41100000u

typedef struct {
    uint32_t vaddr;     /* segment virtual address (KUSEG form as linked) */
    uint32_t filesz;    /* bytes present in the file */
    uint32_t memsz;     /* bytes resident in memory (>= filesz) */
    uint32_t file_off;  /* offset of the segment inside the source file */
    int      is_overlay;/* 1 if vaddr falls in the 0x41______ overlay window */
} ijim_seg_t;

/* Parse the ELF32 (big-endian MIPS) program headers of elf_path read-only.
 * Fills segs[] (up to max) with PT_LOAD segments and *entry_out with e_entry.
 * Returns 0 on success, negative on error. No bytes are written outside the
 * caller-supplied arrays; the ELF file is opened read-only. */
int ijim_guest_load_elf_metadata(const char *elf_path,
                                ijim_seg_t *segs, int max,
                                int *n_out, uint32_t *entry_out);

/* Populate the built-in retail USA PT_LOAD segment descriptors and entry point
 * (pure structural metadata, zero retail code/data bytes) so runtime launch
 * requires only the user-supplied retail .z64 ROM. Returns 0 on success. */
int ijim_guest_default_retail_metadata(ijim_seg_t *segs, int max,
                                       int *n_out, uint32_t *entry_out);

/* Read the first 8 bytes of a .z64 (PI_BSBAD magic + reset entry) read-only.
 * Returns 0 on success. */
int ijim_guest_rom_header(const char *z64_path,
                         uint32_t *magic_out, uint32_t *entry_out);

#endif /* IJIM_V2_GUEST_IMAGE_H */
