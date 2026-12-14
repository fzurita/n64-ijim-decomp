/* ijim_v2 — BOOT FIRMWARE POSSESSION layer (lane pifBootRomAdoptW1).
 *
 * WHAT THIS IS: the ONE place in ijim_v2 that may hold vendor PIF boot-firmware
 * bytes (N64 PIF-NUS internal boot ROM: IPL1+IPL2 for the VR4300, region-
 * specific). This lane obtained them under the owner authorization of
 * 2026-11-20 ("Feel free to obtain the NTSC/PAL boot ROM dumps."); full
 * provenance + digest corroboration lives in docs/FIRMWARE_PROVENANCE.md.
 * The images sit OUTSIDE version control (path arrives from a build cache
 * variable -> test argv; ZERO new environment variables — G-KNOB-ZERO law).
 *
 * WHAT IT LICENSES: answering the PIF-ROM window read exactly as the cited
 * read-only reference answers it (~/git_repos/ares n64/pif/io.cpp readInt:
 * `address &= 0x7ff; address <= 0x7bf -> rom.read<Word>` under the lsb memory
 * model included by n64/memory/memory.hpp: little-endian assembly of the raw
 * image bytes — identical arithmetic to ijim_devwin.c's load32). Nothing more:
 * PIF RAM, the PIF command/HLE dispatch, romLockout state transitions, CIC
 * seeding and SI-DMA remain refused by their EXISTING named gate classes —
 * possessing firmware bytes licenses answering exactly what the images cover.
 *
 * WIRING: this layer sits BEHIND the existing named refusal gate. Callers
 * (tests/firmware/fw_walk_glue.c) first ask ijim_devwin; only a
 * DENY-MISSING-INPUT read outcome on the PIF-ROM window (the class this image
 * covers) is offered to ijim_fw_rom_word(); every other outcome — and every
 * write — propagates unchanged. With no image selected, the gate keeps
 * refusing by name.
 *
 * INTEGRITY LAW (mission rule 6): a selection loads the file into scratch,
 * enforces size == 1984 (ares n64/pif/pif.cpp:12 rom.allocate(0x7c0)) ==
 * manifest-declared size, computes SHA-256 and compares against the manifest
 * expectation. ONLY a full match publishes. Nothing partially validated is
 * ever cached; scratch is scrubbed on both paths. Region selection is
 * EXPLICIT (NTSC or PAL) with NO silent fallback: selecting one region never
 * consults or serves the other's bytes.
 */
#ifndef IJIM_FIRMWARE_H
#define IJIM_FIRMWARE_H

#include <stdint.h>

#define IJIM_FW_IMAGE_BYTES   0x7C0u  /* 1984: ares n64/pif/pif.cpp:12
                                       * rom.allocate(0x7c0); PIF-NUS boot ROM
                                       * (IPL1+IPL2), NOT the 4032-byte
                                       * cartridge IPL3. */
#define IJIM_FW_ROM_MASK      0x7FFu  /* ares n64/pif/io.cpp:2 address &= 0x7ff */
#define IJIM_FW_ROM_LAST_WORD 0x7BFu  /* ares n64/pif/io.cpp:3 address<=0x7bf  */
#define IJIM_FW_SHA_HEXLEN    64

typedef enum {
    IJIM_FW_REGION_NTSC = 0,   /* manifest pif.ntsc.rom (ares pif.cpp:38
                                * Region::PAL()?"pif.pal.rom":"pif.ntsc.rom") */
    IJIM_FW_REGION_PAL  = 1,
    IJIM_FW_REGION_COUNT = 2
} ijim_fw_region_t;

typedef enum {
    IJIM_FW_OK = 0,
    IJIM_FW_ERR_MANIFEST_UNREADABLE,
    IJIM_FW_ERR_MANIFEST_PARSE,      /* schema violated / duplicate region */
    IJIM_FW_ERR_FILE_UNREADABLE,     /* declared path could not be read    */
    IJIM_FW_ERR_SIZE_MISMATCH,       /* observed != declared != 1984       */
    IJIM_FW_ERR_DIGEST_MISMATCH,     /* SHA-256 over bytes != manifest     */
    IJIM_FW_ERR_NOT_SELECTED,        /* no verified image published        */
    IJIM_FW_ERR_OUT_OF_IMAGE,        /* masked addr in RAM hole (>0x7bf)   */
    IJIM_FW_ERR_ALIGN                /* non-word masked offset             */
} ijim_fw_err_t;

const char *ijim_fw_err_name(ijim_fw_err_t e);
const char *ijim_fw_region_name(ijim_fw_region_t r);

/* Parse the strict manifest (schema ijim_v2.hw_firmware.manifest.v1; the
 * parser accepts exactly the `"region": "NTSC"|"PAL"` blocks with forward
 * `"path"`/`"size_bytes"`/`"sha256"` keys). Returns 0 on success. This does
 * NOT read the firmware files and publishes nothing. */
int ijim_fw_load_manifest(const char *manifest_path);

/* Drop manifest + published image + counters (tests use this to stand the
 * no-firmware baseline state up explicitly). */
void ijim_fw_reset(void);

/* Explicit per-region possession step: reads the region's declared file,
 * enforces size + digest, publishes ONLY on full match. No fallback to the
 * other region on ANY failure path. */
ijim_fw_err_t ijim_fw_select(ijim_fw_region_t r);

/* Answer a PIF-ROM window word from the published image.
 * `phys` must already be the caller's normalized PHYSICAL address (the
 * single-chokepoint law: use ijim_devwin_phys(); this layer never translates).
 * Masks a = phys & 0x7ff; a > 0x7bf (the RAM hole, ares pif/io.cpp:7) returns
 * IJIM_FW_ERR_OUT_OF_IMAGE — RAM is ijim_devwin's to answer. */
ijim_fw_err_t ijim_fw_rom_word(uint32_t phys, uint32_t *out);

/* --- witnesses ------------------------------------------------------------- */
int         ijim_fw_has_image(ijim_fw_region_t r);  /* manifest entry present */
int         ijim_fw_is_serving(void);
ijim_fw_region_t ijim_fw_serving_region(void);      /* valid iff serving      */
const char *ijim_fw_served_sha256(void);            /* NULL iff not serving   */
uint64_t    ijim_fw_served_reads(void);             /* window words answered  */

/* Manifest-parsed expectations (for battery generation; NULL if absent). */
const char *ijim_fw_expect_path(ijim_fw_region_t r);
const char *ijim_fw_expect_sha256(ijim_fw_region_t r);
uint32_t    ijim_fw_expect_size(ijim_fw_region_t r);

/* ---- [tvSeedS115] console-boot platform identity: osTvType derivation -----
 * On retail hardware the guest word at PA 0x300 (libultra `osTvType`; legacy
 * matched corpus rom_build/src/matching/libultra/io/vi.c:6
 * "#define osTvType sym_80000300") is authored by the PIF/IPL boot chain
 * BEFORE any game instruction runs (ares n64/pif/hle.cpp memSwapSecrets()
 * :47-51 + lockout handler :295-302 swap osInfo into system RAM; the N64Recomp
 * family runtime LibreComp does the same modeling service in recomp.cpp:512
 * "-524": "Initialize variables normally set by IPL3" writes osTvType/osRomBase/
 * osResetType/osMemSize from host code). Consumers inside THIS cart fix the
 * value enum: __osViInit (vi.c:557-562) selects mode tables on
 * 0=PAL / 2=MPAL / else=NTSC; osInitialize (os/initialize.c:588-594) sets
 * osViClock 49'656'530 / 48'628'316 / 48'681'812 for the same three branches;
 * the game's own classifier (rebuild/lifted/guest_proc0_80002684.c:11-25)
 * keys _DAT_80000300==1 as its first class, and the lifted twin
 * boot_devinit_latches_and_vi_period_seed.c:57-65 stores 0x2f5b2d2(PAL)/
 * 0x2e6025c(MPAL)/0x2e6d354(NTSC) — LibreComp independently writes literal 1
 * with comment "// NTSC", pinning the numeric encoding.
 * The letter->class map below transcribes the publicly documented N64
 * cartridge game-code region letters (last char of the 4-char game code at
 * header file offsets 0x3B..0x3E; this cart: "NIJE" @0x3B verified byte-wise
 * in docs/tvSeedS115_status_2026-11-22.md), classified per mupen64plus-core
 * src/main/rom.c rom_country_code_to_system_type(): PAL codes 'D'(0x44) 'F'
 * (0x46) 'I'(0x49) 'P'(0x50) 'S'(0x53) 'U'(0x55) 'X'(0x58) 'Y'(0x59); NTSC
 * codes '7'(0x37) 'A'(0x41) 'E'(0x45) 'J'(0x4a). No letter maps to MPAL(2):
 * that enum member exists only for consumer-completeness citation (vi.c:559)
 * and is NEVER derivable from a documented header letter here.
 * Unknown letters REFUSE (-1): platform identity is never guessed. */
#define IJIM_FW_OSTV_PAL   0u   /* __osViInit -> osViModePalLan1    branch    */
#define IJIM_FW_OSTV_NTSC  1u   /* __osViInit -> osViModeNtscLan1   branch    */
#define IJIM_FW_OSTV_MPAL  2u   /* __osViInit -> osViModeMpalLan1   branch    */

/* Map one raw cart-header byte (file offset 0x3E) to the osTvType word value
 * the retail boot chain would have authored. Returns 0 on success (*out_value
 * set), -1 for NULL out or an undocumented letter (named refusal, no guess). */
int ijim_fw_os_tv_type_from_region_letter(uint8_t region_letter,
                                          uint32_t *out_value);

#endif /* IJIM_FIRMWARE_H */
