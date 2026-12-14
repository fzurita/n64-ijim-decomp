/* ijim_v2 [dev161] — controller-PORT model: byte-format validation.
 *
 * WHY THIS TEST EXISTS: on the real boot legs the guest never reaches
 * __osPackRequestData (it sits downstream of the 500 ms boot-delay park the
 * pad daemon never exits), so the controller-channel responder is never
 * exercised end-to-end.  That makes the reply bytes UNVERIFIED by boots.
 * This test drives the SAME production path (ijim_si_pif_dma_start ->
 * ijim_si_poll -> si_pif_dma_finish -> si_eep_serial_answer ->
 * si_pad_channel_answer) with a command block shaped exactly the way the
 * matched-corpus libultra __osPackRequestData packs it, and asserts every
 * reply byte against its cited source.
 *
 * Byte-format citations (all READ-ONLY references, semantics mirrored only):
 *   ares n64/controller/gamepad/gamepad.cpp:173-187  status reply
 *       0x05 = gamepad id, 0x00 = type low, 0x02 = PAK ABSENT
 *   ares n64/controller/gamepad/gamepad.cpp:190-202 + read():354-433
 *       all-buttons-released + centred stick => n32 0x00000000
 *   ares n64/pif/hle.cpp:170  EMPTY PORT => recv-count byte := 0x80|recv,
 *       and NO data bytes written  (silence is NOT the hardware behaviour)
 *   ares n64/pif/hle.cpp:228-236  ch<4 timing 22000 (present) / 18000 (empty)
 *   matched corpus rom_build/src/matching/libultra/io/controller/
 *       __osPackRequestData.c   request block layout
 *       __osContGetInitData.c   errno = (rxsize & 0xC0) >> 4
 *
 * SYNTHETIC TEST INSTRUMENTATION: the command blocks below are authored HERE
 * to stand in for the guest's own packing; src/ invents none of it.
 */
#include "test_util.h"
#include "l2_substrate/mem.h"
#include "l2_substrate/tlb.h"
#include "l2_substrate/si.h"
#include "l2_substrate/mesgq.h"
#include "l2_substrate/events.h"
#include <string.h>
#include <stdlib.h>

#define PIF_BLK 0x7BCu          /* the 64B command block window */

/* Pack the 64B command block the way __osPackRequestData does:
 * 4 x __OSContRequesFormat{0xff,1,3,cmd,ff,ff,ff,ff} then 0xfe. */
static void pack_request_block(uint8_t *blk, uint8_t cmd)
{
    memset(blk, 0x00, 64);
    for (int i = 0; i < 4; i++) {
        uint8_t *s = blk + (size_t)i * 8u;
        s[0] = 0xFFu;   /* dummy      */
        s[1] = 0x01u;   /* txsize     */
        s[2] = 0x03u;   /* rxsize     */
        s[3] = cmd;     /* cmd        */
        s[4] = 0xFFu;   /* typeh slot */
        s[5] = 0xFFu;   /* typel slot */
        s[6] = 0xFFu;   /* status slot*/
        s[7] = 0xFFu;   /* dummy1     */
    }
    blk[32] = 0xFEu;    /* end of packets */
}

/* Run one READ64B (PIF->RDRAM) over a prepared command block and return the
 * answered block as read back OUT OF RDRAM (i.e. what the guest would see). */
static void run_read_phase(ijim_si_state_t *st, ijim_mem_t *mem,
                          uint32_t dram_va, uint64_t arm_tick)
{
    CHECK(ijim_si_pif_dma_start(st, IJIM_SI_PAD_READ, dram_va, PIF_BLK,
                                arm_tick) == 0, "padport: READ64B armed");
    uint64_t due = st->pif_complete_tick;
    CHECK(due > arm_tick, "padport: completion horizon is tick-derived");
    while (st->pif_active) CHECK(ijim_si_poll(st, due) == 1, "padport: READ completes");
}

static void test_status_reply_port1_present(void)
{
    printf("[padport] port1 PRESENT: status reply = {0x05,0x00,0x02}\n");
    ijim_mem_t mem; ijim_mem_init(&mem); ijim_tlb_reset();
    ijim_si_state_t st; ijim_si_init(&st, &mem);
    uint8_t *pif = calloc(0x800u, 1u);
    CHECK(pif != NULL, "padport: pif ram alloc");
    ijim_si_bind_pif_ram(&st, pif);
    CHECK(ijim_si_attach_pad(&st, 0x1u) == 0, "padport: mask 0x1 accepted");

    pack_request_block(pif + PIF_BLK, 0x00u);
    const uint32_t va = 0x40200000u;
    run_read_phase(&st, &mem, va, 1000ull);

    uint8_t rb[64];
    for (int i = 0; i < 64; i++) {
        uint8_t b = 0; CHECK(ijim_mem_read8(&mem, va + (uint32_t)i, &b) == 0, "rb read");
        rb[i] = b;
    }
    /* channel 0 (port 1) reply slots are block bytes 4,5,6 */
    CHECK(rb[4] == 0x05u, "ch0 typeh == 0x05 gamepad (ares gamepad.cpp:174)");
    CHECK(rb[5] == 0x00u, "ch0 typel == 0x00        (ares gamepad.cpp:175)");
    CHECK(rb[6] == 0x02u, "ch0 status == 0x02 PAK ABSENT (ares gamepad.cpp:183)");
    /* ports 2-4 (ch1..3) recv-count bytes carry the no-device marker 0x80|3 */
    CHECK(rb[10] == 0x83u, "ch1 recv-count == 0x80|3 no-device (ares hle.cpp:170)");
    CHECK(rb[18] == 0x83u, "ch2 recv-count == 0x80|3 no-device (ares hle.cpp:170)");
    CHECK(rb[26] == 0x83u, "ch3 recv-count == 0x80|3 no-device (ares hle.cpp:170)");
    /* and __osContGetInitData reads those as errno 8 => channel skipped */
    CHECK(((rb[10] & 0xC0u) >> 4) == 8u, "ch1 errno==8 => pad NOT counted");
    CHECK(((rb[4]  & 0xC0u) >> 4) == 0u, "ch0 errno==0 => pad counted");
    CHECK(st.pad_tx_answered == 1ull, "one ch<4 command answered");
    CHECK(st.pad_tx_nodevice == 3ull, "three ch<4 ports marked no-device");
    CHECK(st.pad_tx_unhandled == 0ull, "zero unhandled ch<4 commands");
    free(pif);
}

static void test_read_reply_all_idle(void)
{
    printf("[padport] port1 read: all-released buttons + centred stick\n");
    ijim_mem_t mem; ijim_mem_init(&mem); ijim_tlb_reset();
    ijim_si_state_t st; ijim_si_init(&st, &mem);
    uint8_t *pif = calloc(0x800u, 1u);
    ijim_si_bind_pif_ram(&st, pif);
    CHECK(ijim_si_attach_pad(&st, 0x1u) == 0, "read: mask 0x1");

    /* __osPackRequestData-style block but with the READ command 0x01 and
     * rxsize 4 so the read arm matches. */
    memset(pif + PIF_BLK, 0x00, 64);
    uint8_t *s = pif + PIF_BLK;
    s[0] = 0xFFu; s[1] = 0x01u; s[2] = 0x04u; s[3] = 0x01u; /* cmd=read */
    s[4] = 0xFFu; s[5] = 0xFFu; s[6] = 0xFFu; s[7] = 0xFFu;
    s[8] = 0xFEu;

    const uint32_t va = 0x40201000u;
    run_read_phase(&st, &mem, va, 2000ull);
    uint8_t rb[16];
    for (int i = 0; i < 16; i++) {
        uint8_t b = 0; CHECK(ijim_mem_read8(&mem, va + (uint32_t)i, &b) == 0, "rb2 read");
        rb[i] = b;
    }
    /* reply slots start at block byte 4 (after send byte) */
    CHECK(rb[4] == 0x00u && rb[5] == 0x00u, "idle button word == 0x0000");
    CHECK(rb[6] == 0x00u && rb[7] == 0x00u, "stick X,Y == 0,0 centred");
    CHECK(st.pad_tx_answered == 1ull, "read answered once");
    CHECK(st.pad_tx_unhandled == 0ull, "no unhandled read");
    free(pif);
}

static void test_cart_channel_unregressed(void)
{
    printf("[padport] cart channel (ch4) EEPROM still answers with pad attached\n");
    ijim_mem_t mem; ijim_mem_init(&mem); ijim_tlb_reset();
    ijim_si_state_t st; ijim_si_init(&st, &mem);
    uint8_t *pif = calloc(0x800u, 1u);
    ijim_si_bind_pif_ram(&st, pif);
    CHECK(ijim_si_attach_cart_eeprom(&st, 512u) == 0, "cart: eep512 attached");
    CHECK(ijim_si_attach_pad(&st, 0x1u) == 0, "cart: pad mask 0x1");

    /* libultra packs four 0x00 channel ops ahead of the cart command. */
    memset(pif + PIF_BLK, 0x00, 64);
    uint8_t *b = pif + PIF_BLK;
    b[4] = 0x01u; b[5] = 0x03u; b[6] = 0x00u;  /* send=1 recv=3 cmd=status */
    b[10] = 0xFEu;

    const uint32_t va = 0x40202000u;
    run_read_phase(&st, &mem, va, 3000ull);
    uint8_t rb[16];
    for (int i = 0; i < 16; i++) {
        uint8_t x = 0; CHECK(ijim_mem_read8(&mem, va + (uint32_t)i, &x) == 0, "rb3 read");
        rb[i] = x;
    }
    /* cart status reply for 512B, not busy: {0x00,0x80,0x00} at bytes 7,8,9 */
    CHECK(rb[7] == 0x00u, "cart status[0] == 0x00");
    CHECK(rb[8] == 0x80u, "cart status[1] == 0x80 (512-byte type word)");
    CHECK(rb[9] == 0x00u, "cart status[2] == 0x00 (not busy)");
    CHECK(st.pad_tx_answered == 0ull && st.pad_tx_nodevice == 0ull,
          "cart-only block touches NO controller port (0x00 = channel skip)");
    free(pif);
}

static void test_mask_validation(void)
{
    printf("[padport] occupancy mask validation\n");
    ijim_si_state_t st; ijim_mem_t mem; ijim_mem_init(&mem);
    ijim_si_init(&st, &mem);
    CHECK(ijim_si_attach_pad(&st, 0x0u) == 0, "mask 0x0 accepted (no pads)");
    CHECK(ijim_si_attach_pad(&st, 0xFu) == 0, "mask 0xF accepted (four ports)");
    CHECK(ijim_si_attach_pad(&st, 0x10u) != 0, "mask 0x10 refused (only 4 ports)");
}

int main(void) {
    printf("=== [dev161] controller-port model byte-format validation ===\n");
    test_status_reply_port1_present();
    test_read_reply_all_idle();
    test_cart_channel_unregressed();
    test_mask_validation();
    printf("ALL PADPORT CHECKS DONE\n");
    TEST_RESULT();
}
