/* pc_guestmem.h — guest virtual-address mirror for the HLE PC port.
 *
 * Matched C dereferences guest VAs directly (`(u8 *)(padctl_ptr + 0xea)` where
 * padctl_ptr holds a guest VA). Instead of rewriting ~2,400 source files, the
 * port reserves the guest VA range [0x40000000, 0xC0000000) and backs it with
 * one sparse memfd indexed by *physical* address:
 *
 *   KUSEG  [0x40000000,0x80000000)  -> memfd offset 0x40000000 (phys identity)
 *   KSEG0  [0x80000000,0xA0000000)  -> memfd offset 0x00000000 (phys = VA & 0x1FFFFFFF)
 *   KSEG1  [0xA0000000,0xC0000000)  -> memfd offset 0x00000000 (uncached alias)
 *
 * The same memfd mapped twice makes KSEG0/KSEG1 alias the same RAM pages,
 * exactly like the hardware. The backing file is sparse: pages allocate on
 * first touch. KUSEG below 0x40000000 is left unmapped (loud fault if used;
 * this title's text/data live at >= 0x40000000 and RAM is reached via KSEG).
 *
 * MMIO windows (RCP 0x43000000-0x46000000 etc.) currently land in the sparse
 * backing like RAM — writes become shadow-register stores. Trapping them
 * (mprotect + SIGSEGV dispatch) is phase 2; see pc_port/README.md.
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Byteswap applied to a ROM segment while loading it into the mirror. */
typedef enum {
    PC_SWAP_NONE = 0,   /* text/code-shaped data already host-ordered (rare) */
    PC_SWAP_BE32,       /* big-endian 32-bit words -> host (default for data) */
    PC_SWAP_BE16,       /* big-endian 16-bit halves -> host */
} pc_swap_mode_t;

/* On Linux 6.10+, brk ASLR can randomize [heap] up to +1 GiB above end_data,
 * colliding with the fixed [0x20000000,0x30000000) fiber stack pool or the
 * [0x40000000,0xC0000000) guest VA mirror. Call at the top of main() before
 * allocating; if brk landed too high, disables ASLR and re-execs once. */
void pc_guestmem_ensure_low_brk(char **argv);

/* Reserve + back the guest VA space. Returns 0 on success. */
int pc_guestmem_init(void);

/* Identity translation guest VA -> host pointer (valid after init).
 * KSEG0/KSEG1/KUSEG VAs are used verbatim as host pointers via the mirror. */
static inline void *pc_guest_ptr(uint32_t va) {
    return (void *)(uintptr_t)va;
}
static inline const void *pc_guest_cptr(uint32_t va) {
    return (const void *)(uintptr_t)va;
}

/* Physical address (VA & 0x1FFFFFFF) for a guest VA in any segment. */
static inline uint32_t pc_phys_of(uint32_t va) {
    return va & 0x1FFFFFFFu;
}

/* Load `size` bytes from `rom_path` at `rom_offset` into the mirror at
 * `guest_va`, applying `swap` word/half swaps (the PC-format conversion:
 * ROM data is big-endian, host reads are little-endian). Returns 0 on ok. */
int pc_load_segment(const char *rom_path, uint64_t rom_offset,
                    uint32_t guest_va, size_t size, pc_swap_mode_t swap);

/* Zero the whole physical space (sparse pages read back zero by construction;
 * this drops dirty pages by punching holes where the kernel supports it). */
void pc_guestmem_zero(void);

#ifdef __cplusplus
}
#endif
