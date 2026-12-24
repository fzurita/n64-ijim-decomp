/* pc_loader.h — ELF data-layer loader for the native matched-source port.
 *
 * Loads the corrected guest ELF (ijim_game_corrected.elf; Muse
 * rommatch_elf_build, fallback rom_match/rom_build/build/ijim_game.elf)
 * into the pc_guestmem mirror:
 *   .main.data / .ovl.data  -> mirror at guest VA, BE32->host swap, then
 *                              printable-string census repair (byte objects
 *                              scrambled by the word swap are restored).
 *   .main.text / .ovl.text  -> SKIPPED: guest code bytes are never loaded;
 *                              host-compiled matched code is resident and
 *                              guest text VAs resolve through the fnptr
 *                              table (gen_fnptr_table.py -> pc_fnptr_table.c).
 *   .bss_*                  -> zeroed in the mirror (sparse pages already
 *                              read zero; explicit memset keeps reload sane).
 *
 * Descriptor shadow conversion (W43 data-layer model): per-struct
 * descriptors convert statically-located instances from guest layout to
 * host layout in a shadow arena at PC_SHADOW_BASE (distinct VA range
 * inside the mirror's KUSEG phys space). Pointer fields widen 4->8,
 * fnptr fields resolve guest-VA -> host symbol, u32 handles copy as-is
 * (identity arena). Runtime-allocated instances are born host-layout
 * from pristine allocators and need no conversion (see FINDINGS
 * descriptor table for implemented vs deferred).
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Shadow arena inside the mirror: phys 0x0E000000..0x0F000000 maps at
 * KUSEG 0x4E000000. Unused by the guest image (main ends ~0x410C0000). */
#define PC_SHADOW_BASE 0x4E000000u
#define PC_SHADOW_SIZE 0x01000000u /* 16 MiB */

typedef struct {
    uint32_t guest_va;
    uint32_t size;
    int is_data;      /* 1: PROGBITS data (load+swap), 0: text (skip) */
    int is_bss;
    char name[32];
} pc_elf_section_t;

typedef struct {
    uint32_t sections;
    uint32_t data_bytes_loaded;
    uint32_t strings_repaired;
    uint32_t bss_bytes_zeroed;
    uint32_t fnptr_fixups;
    uint32_t fnptr_unresolved;
    uint32_t descriptors_applied;
    uint32_t shadow_bytes_used;
    uint32_t entry_va;
} pc_loader_stats_t;

/* Parse ELF + load all alloc sections. Returns section count or -1. */
int pc_loader_load_elf(const char *elf_path, pc_elf_section_t *secs,
                       int max_secs, pc_loader_stats_t *stats);

/* [ws5Pack] Build-time section & symbol metadata (tools/gen_embedded_elf.py):
 * ZERO retail code/data bytes are embedded; section payloads are extracted
 * directly from the user-supplied retail .z64 ROM buffer at rom_off.
 * Returns section count, or -1 if metadata or ROM is unavailable. */
typedef struct {
    uint32_t guest_va, size, rom_off;
    uint8_t kind; /* 0=text 1=data 2=bss */
    char name[32];
} pc_embedded_section_t;
typedef struct {
    uint32_t guest_va;
    const char *name;
} pc_embedded_fn_t;
extern const unsigned int pc_embedded_blob_len;
extern const char pc_embedded_elf_sha256[];
extern const pc_embedded_section_t pc_embedded_sections[];
extern const unsigned int pc_embedded_sections_count;
extern const pc_embedded_fn_t pc_embedded_fns[];
extern const unsigned int pc_embedded_fns_count;
int pc_loader_load_embedded(const uint8_t *rom, size_t rom_size,
                            pc_elf_section_t *secs, int max_secs,
                            pc_loader_stats_t *stats);
int pc_loader_has_embedded(void);

/* Guest-VA -> host fnptr table (generated). Lookup 0 if unknown. */
void *pc_fnptr_lookup(uint32_t guest_va);
uint32_t pc_fnptr_table_count(void);
uint32_t pc_fnptr_table_resolved(void);
uint32_t pc_fnptr_table_total(void);

/* Descriptor engine: convert one static instance. Returns shadow VA or 0. */
uint32_t pc_loader_convert_instance(const char *desc_name, uint32_t guest_va,
                                    uint32_t count);

#ifdef __cplusplus
}
#endif
