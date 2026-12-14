/* ijim_v2 — L1 loader selftest: read the canonical rom_build ELF read-only and
 * verify the segment map matches the re-verified ground facts. No copy-out. */
#include "test_util.h"
#include "l1_loader/guest_image.h"

#include <stdio.h>

#ifndef IJIM_V2_ELF_PATH
#define IJIM_V2_ELF_PATH ""
#endif

static int find_seg(const ijim_seg_t *segs, int n, uint32_t vaddr) {
    for (int i = 0; i < n; i++) if (segs[i].vaddr == vaddr) return i;
    return -1;
}

int main(int argc, char **argv) {
    const char *elf = (argc >= 2) ? argv[1] : IJIM_V2_ELF_PATH;
    printf("[test_loader] ELF metadata ingestion (read-only): %s\n", elf);

    if (elf[0] == '\0') {
        printf("  SKIP: no ELF path provided (IJIM_V2_ELF_PATH unset, no argv[1])\n");
        return 0;
    }

    ijim_seg_t segs[16];
    int n = 0;
    uint32_t entry = 0;
    int rc = ijim_guest_load_elf_metadata(elf, segs, 16, &n, &entry);
    CHECK(rc == 0, "ELF metadata parsed");
    CHECK(entry == 0x40000400u, "entry == 0x40000400 (KUSEG console EP)");

    int main_i = find_seg(segs, n, 0x40000400u);
    CHECK(main_i >= 0, "main LOAD segment @0x40000400 present");
    if (main_i >= 0)
        CHECK(segs[main_i].filesz == 0x4CC30u, "main filesz == 0x4CC30");

    int ovt_i = find_seg(segs, n, 0x41000000u);
    CHECK(ovt_i >= 0, "overlay .ovl.text @0x41000000 present");
    if (ovt_i >= 0) {
        CHECK(segs[ovt_i].filesz == 0xB49B0u, "overlay text filesz == 0xB49B0");
        CHECK(segs[ovt_i].is_overlay == 1, "overlay flagged is_overlay");
    }

    int ovd_i = find_seg(segs, n, 0x410b49b0u);
    CHECK(ovd_i >= 0, "overlay .ovl.data @0x410b49b0 present");
    if (ovd_i >= 0) {
        CHECK(segs[ovd_i].filesz == 0x9CB0u, "overlay data filesz == 0x9CB0");
        CHECK(segs[ovd_i].is_overlay == 1, "overlay data flagged is_overlay");
    }

    if (ovt_i >= 0 && ovd_i >= 0) {
        uint32_t ovl_total = segs[ovt_i].filesz + segs[ovd_i].filesz;
        CHECK(ovl_total == 0xBE660u, "overlay text+data == 0xBE660 (~PI-DMA 0xBE620)");
    }

    TEST_RESULT();
}
