/* ijim_v2 — [tvSeedS115] console-boot platform-identity derivation selftest.
 * Pure logic; runs no guest code, reads no assets. Pins the region-letter ->
 * osTvType mapping law documented at src/firmware/ijim_firmware.h so a future
 * edit cannot silently move the enum or widen/narrow the letter set without a
 * cited reason. Consumer-side semantics citations (all legacy matched corpus):
 *   vi.c:557-562            0 -> PAL table, 2 -> MPAL table, else NTSC table
 *   os/initialize.c:588-594 0 -> 49'656'530, 2 -> 48'628'316, else 48'681'812
 *   boot_devinit_latches_and_vi_period_seed.c:57-65  same three constants hex
 *   guest_proc0_80002684.c:11-25  game classifier keys value == 1 first
 * Letter classification source: mupen64plus-core src/main/rom.c
 * rom_country_code_to_system_type() (public emulator practice for the same
 * header byte); placement NIJE@0x3B..0x3E per docs/rommatch1 lineage quoted in
 * the campaign status doc for this lane. */
#include "test_util.h"
#include "firmware/ijim_firmware.h"

int main(void) {
    printf("[test_boot_tvtype] cart-header region letter -> osTvType law\n");

    /* 1. Enum values are exactly the consumer-cited encoding. */
    CHECK(IJIM_FW_OSTV_PAL == 0u && IJIM_FW_OSTV_MPAL == 2u &&
          IJIM_FW_OSTV_NTSC == 1u, "enum {PAL=0, NTSC=1, MPAL=2} per consumers");

    /* 2. Documented NTSC letters all derive NTSC class. */
    const char ntsc_letters[] = {'7', 'A', 'E', 'J'};
    for (unsigned i = 0; i < sizeof ntsc_letters / sizeof ntsc_letters[0]; i++) {
        uint32_t v = 0xDEADu;
        int rc = ijim_fw_os_tv_type_from_region_letter(
            (uint8_t)ntsc_letters[i], &v);
        char msg[64]; snprintf(msg, sizeof msg, "NTSC letter '%c' -> 1", ntsc_letters[i]);
        CHECK(rc == 0 && v == IJIM_FW_OSTV_NTSC, msg);
    }

    /* 3. This cart's own decisive letter: header[0x3E]=='E' must yield 1 so
     * __osViInit selects the NTSC mode table (gold V_VISIBLE 0x002501FF). */
    { uint32_t v = 0xDEADu;
      CHECK(ijim_fw_os_tv_type_from_region_letter('E', &v) == 0 && v == 1u,
            "'E' (NIJE @0x3E of pinned md5 70de1eab ROM) -> NTSC word 1"); }

    /* 4. Documented PAL letters all derive PAL class. */
    const char pal_letters[] = {'D', 'F', 'I', 'P', 'S', 'U', 'X', 'Y'};
    for (unsigned i = 0; i < sizeof pal_letters / sizeof pal_letters[0]; i++) {
        uint32_t v = 0xDEADu;
        int rc = ijim_fw_os_tv_type_from_region_letter(
            (uint8_t)pal_letters[i], &v);
        char msg[64]; snprintf(msg, sizeof msg, "PAL letter '%c' -> 0", pal_letters[i]);
        CHECK(rc == 0 && v == IJIM_FW_OSTV_PAL, msg);
    }

    /* 5. Undocumented letters REFUSE (-1) and leave *out_value untouched —
     * platform identity is never guessed. Full byte sweep minus the 12
     * documented letters must refuse everywhere. */
    { unsigned char documented[12] = {'7','A','E','J','D','F','I','P','S','U','X','Y'};
      int refusals = 0, bad_accepts = 0;
      for (int b = 0; b < 256; b++) {
        int is_doc = 0;
        for (unsigned k = 0; k < 12; k++) if (documented[k] == (unsigned char)b) is_doc = 1;
        if (is_doc) continue;
        uint32_t v = 0xBEEFu;
        int rc = ijim_fw_os_tv_type_from_region_letter((uint8_t)b, &v);
        if (rc != -1) { bad_accepts++; continue; }
        if (v != 0xBEEFu) { bad_accepts++; continue; }   /* out clobbered! */
        refusals++;
      }
      CHECK(bad_accepts == 0 && refusals == 256 - 12,
            "all 244 undocumented bytes refuse with out-value untouched"); }

    /* 6. NULL out refuses without dereferencing. */
    CHECK(ijim_fw_os_tv_type_from_region_letter('E', 0) == -1,
          "NULL out_value refused");

    TEST_RESULT();
}
