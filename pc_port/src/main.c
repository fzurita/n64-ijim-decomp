/* main.c — pc_port bring-up entry (scaffold milestone).
 *
 * Proves the port substrate pieces that exist today:
 *   1. guest VA mirror installs (pc_guestmem_init);
 *   2. a big-endian ROM segment loads byte-swapped into the mirror and
 *      reads back host-ordered through a KSEG0/KSEG1 alias;
 *   3. ASM-rewrite HLE functions link and run (os_get_count, COP0 compare);
 *   4. the graphics HLE surface initializes (stub until RT64 is wired).
 * Booting the game proper (matched-source entry + OS HLE scheduler) is the
 * next milestone — see pc_port/README.md roadmap. This binary is a
 * substrate smoke test, NOT the game.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pc_guestmem.h"
#include "pc_hle.h"
#include "pc_gfx.h"

extern int os_get_count(void);
extern void __osSetCompare(unsigned int);

int main(int argc, char **argv)
{
    pc_guestmem_ensure_low_brk(argv);
    const char *rom = NULL;
    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "--rom=", 6) == 0)
            rom = argv[i] + 6;
    }

    if (pc_guestmem_init() != 0) {
        fprintf(stderr, "[pc_port] guestmem init FAILED\n");
        return 1;
    }
    printf("[pc_port] guestmem mirror OK\n");

    if (rom) {
        /* Smoke-load 64 KiB of main-segment data at KUSEG 0x40001000 and
         * read it back through the KSEG1 alias of the same physical page. */
        if (pc_load_segment(rom, 0x1000, 0x40001000u, 0x10000, PC_SWAP_BE32) != 0) {
            fprintf(stderr, "[pc_port] segment load FAILED (%s)\n", rom);
            return 1;
        }
        const uint32_t *kseg1_word = pc_guest_cptr(0xA0001000u);
        const uint32_t *kseg0_word = pc_guest_cptr(0x80001000u);
        printf("[pc_port] segment word0 KSEG1=0x%08x KSEG0=0x%08x (alias %s)\n",
               *kseg1_word, *kseg0_word,
               *kseg1_word == *kseg0_word ? "OK" : "MISMATCH");
    } else {
        printf("[pc_port] no --rom= given; segment smoke skipped\n");
    }

    unsigned c1 = (unsigned)os_get_count();
    __osSetCompare(0xDEADBEEFu);
    unsigned c2 = (unsigned)os_get_count();
    printf("[pc_port] os_get_count %u -> %u (delta %u), compare=0x%08x\n",
           c1, c2, c2 - c1, pc_hle_get_compare());

    if (pc_gfx_init() != 0)
        return 1;
    pc_gfx_submit_dl(0x00100000u, 0x1000);
    printf("[pc_port] gfx submissions=%u (stub backend)\n",
           pc_gfx_submitted_count());
    /* rt64Offline smoke hook: PC_PORT_CAPTURE=<prefix> captures one frame
     * through pc_gfx_capture_png (offline RT64 readback in OFFLINE builds;
     * stub returns -1). Unset = historical behavior. */
    {
        const char *cap = getenv("PC_PORT_CAPTURE");
        if (cap) {
            int rc = pc_gfx_capture_png(cap, 0);
            printf("[pc_port] capture rc=%d prefix=%s\n", rc, cap);
            if (rc != 0) {
                pc_gfx_shutdown();
                return 1;
            }
        }
    }
    pc_gfx_shutdown();

    printf("[pc_port] SMOKE OK (substrate only; game boot is next milestone)\n");
    return 0;
}
