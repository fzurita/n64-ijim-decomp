/* ijim_v2 [analogStickPathSTIK593] — analog stick seam + mapping law test.
 *
 * Certifies BOTH halves of the stick path on the SAME production code the
 * interactive front-end rides:
 *   (A) SI seam (src/l2_substrate/si.c read arm):
 *       - NULL stick source => reply bytes stay the EXACT historical centre
 *         constants {00,00} (byte-inertness regression: default boots and
 *         every pinned leg are unaffected by construction).
 *       - installed stick source => the packed u16 {low=X s8 right+,
 *         high=Y s8 down+} lands verbatim in reply bytes out[2]/out[3] and
 *         in the observation witness (ijim_si_pad_last_read_reply).
 *   (B) host->wire mapping law (front_end/ijim_stick_map.h):
 *       axial deadzone + octagonal gate (cardinal 85 / diagonal 69-per-axis,
 *       ares gamepad.cpp:374-401) with hand-computed expected constants —
 *       NOT re-derived by the code under test.
 *
 * Wire-law citations: si.h [analogStickPathSTIK593] contract (ares
 * gamepad.cpp comm():188-193 MSB-first; matched corpus osContGetReadData
 * __OSContReadFormat {u16 button, s8 stick_x, s8 stick_y}; game consumers
 * pad_analog_x_raw_float @0x41001f74 / pad_analog_y_raw_float @0x41001fd4
 * (/128.0f) and pad_buttons_with_stick_read @0x41001e34 (sign pin: x>0.45 ->
 * RIGHT, y>0.45 -> DOWN).
 *
 * SYNTHETIC TEST INSTRUMENTATION: the stick stub below is declared HERE,
 * never in src/ (zero-fabrication boundary, si.h header law).
 */
#include "test_util.h"
#include "l2_substrate/mem.h"
#include "l2_substrate/tlb.h"
#include "l2_substrate/si.h"
#include "l2_substrate/events.h"
#include "../front_end/ijim_stick_map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PIF_BLK 0x7BCu

static void pack_read_block(uint8_t *pif)
{   /* __osPackReadData-shaped single-controller READ block */
    memset(pif + PIF_BLK, 0x00, 64);
    uint8_t *s = pif + PIF_BLK;
    s[0] = 0xFFu; s[1] = 0x01u; s[2] = 0x04u; s[3] = 0x01u; /* cmd=read */
    s[4] = 0xFFu; s[5] = 0xFFu; s[6] = 0xFFu; s[7] = 0xFFu;
    s[8] = 0xFEu;
}
static void run_read(ijim_si_state_t *st, uint32_t va, uint64_t arm_tick)
{
    CHECK(ijim_si_pif_dma_start(st, IJIM_SI_PAD_READ, va, PIF_BLK, arm_tick)==0,
          "stickT: READ64B armed");
    uint64_t due = st->pif_complete_tick;
    while (st->pif_active) CHECK(ijim_si_poll(st, due) == 1, "stickT: READ completes");
}
static void read8(ijim_mem_t *mem, uint32_t va, uint8_t *rb, unsigned n)
{
    for (unsigned i = 0; i < n; i++) {
        uint8_t b = 0;
        CHECK(ijim_mem_read8(mem, va + i, &b) == 0, "stickT: readback");
        rb[i] = b;
    }
}

/* ---- synthetic TEST-STUB stick source (declared HERE, never in src/) ---- */
static uint16_t g_stick_word;     /* packed {y:hi, x:lo} answer              */
static uint64_t g_stick_last_tick;
static unsigned g_stick_calls;
static uint16_t stick_stub(void *c, uint32_t ch, uint64_t t)
{   (void)c; (void)ch; g_stick_last_tick = t; g_stick_calls++; return g_stick_word; }
static uint32_t btn_stub(void *c, uint32_t ch, uint64_t t)
{   (void)c; (void)ch; (void)t; return 0x8000u; }   /* CONT_A held          */

int main(void)
{
    /* 1) NULL stick source => EXACT historical centre constants (inertness). */
    {
        printf("[padstick] NULL stick-source byte-inertness regression\n");
        ijim_mem_t mem; ijim_mem_init(&mem); ijim_tlb_reset();
        ijim_si_state_t st; ijim_si_init(&st, &mem);
        uint8_t *pif = calloc(0x800u, 1u);
        ijim_si_bind_pif_ram(&st, pif);
        CHECK(ijim_si_attach_pad(&st, 0x1u) == 0, "stickT: mask 0x1");
        pack_read_block(pif);
        run_read(&st, 0x40201000u, 5000ull);
        uint8_t rb[8]; read8(&mem, 0x40201000u, rb, 8);
        CHECK(rb[4]==0x00 && rb[5]==0x00 && rb[6]==0x00 && rb[7]==0x00,
              "no-source reply BYTE-IDENTICAL to pre-stick-seam {00,00,00,00}");
        free(pif);
    }
    /* 2) button-only source (stick seam NULL) => sticks stay centre-declared. */
    {
        printf("[padstick] button-only source keeps sticks centred\n");
        ijim_mem_t mem; ijim_mem_init(&mem); ijim_tlb_reset();
        ijim_si_state_t st; ijim_si_init(&st, &mem);
        uint8_t *pif = calloc(0x800u, 1u);
        ijim_si_bind_pif_ram(&st, pif);
        CHECK(ijim_si_attach_pad(&st, 0x1u) == 0, "stickT: btn-only mask");
        ijim_si_set_pad_input_source(&st, btn_stub, NULL);
        pack_read_block(pif);
        run_read(&st, 0x40201000u, 6000ull);
        uint8_t rb[8]; read8(&mem, 0x40201000u, rb, 8);
        CHECK(rb[4]==0x80 && rb[5]==0x00, "CONT_A wire {80,00} intact");
        CHECK(rb[6]==0x00 && rb[7]==0x00, "sticks centre-declared (seam NULL)");
        free(pif);
    }
    /* 3) installed stick source => packed bytes land in out[2]/out[3] + witness */
    {
        printf("[padstick] stick seam carries displacement to reply + witness\n");
        ijim_mem_t mem; ijim_mem_init(&mem); ijim_tlb_reset();
        ijim_si_state_t st; ijim_si_init(&st, &mem);
        uint8_t *pif = calloc(0x800u, 1u);
        ijim_si_bind_pif_ram(&st, pif);
        CHECK(ijim_si_attach_pad(&st, 0x1u) == 0, "stickT: stick mask");
        /* x=+64 (right), host ay=-32 (up) => wire y=+32 [kbdSplitYFlip:
         * wire Y FORWARD-positive, SD3 FINDINGS3.md] => packed 0x2040 */
        g_stick_word = (uint16_t)(((uint16_t)(uint8_t)32 << 8) | (uint8_t)64);
        g_stick_calls = 0;
        ijim_si_set_pad_stick_source(&st, stick_stub, NULL);
        pack_read_block(pif);
        run_read(&st, 0x40201000u, 7000ull);
        uint8_t rb[8]; read8(&mem, 0x40201000u, rb, 8);
        CHECK(rb[6] == 0x40u, "reply byte[2] == stick X (+64 right)");
        CHECK(rb[7] == 0x20u, "reply byte[3] == stick Y (+32: host-up flipped FORWARD+)");
        CHECK(g_stick_calls >= 1u && g_stick_last_tick == st.pad_btn_reply_tick,
              "stick seam queried at the device ANSWER tick (simulated-clock)");
        uint64_t tk = 0; uint32_t pa = 0, off = 0; uint8_t gb[4] = {9,9,9,9};
        uint64_t seq = ijim_si_pad_last_read_reply(&st, &tk, &pa, &off, gb);
        CHECK(seq == 1ull, "witness getter counts one answered reply");
        CHECK(gb[2] == 0x40u && gb[3] == 0x20u,
              "witness getter echoes stick bytes {x,y} (y=+32 flipped)");
        free(pif);
    }
    /* 4) full-travel sign law [kbdSplitYFlip]: X=+85 right, host-up ->
     * wire Y=+85 FORWARD (SD3: wire -84 walked BACKWARD to camera). */
    {
        printf("[padstick] sign law: +X right, +Y FORWARD survive the wire\n");
        ijim_mem_t mem; ijim_mem_init(&mem); ijim_tlb_reset();
        ijim_si_state_t st; ijim_si_init(&st, &mem);
        uint8_t *pif = calloc(0x800u, 1u);
        ijim_si_bind_pif_ram(&st, pif);
        CHECK(ijim_si_attach_pad(&st, 0x1u) == 0, "stickT: sign mask");
        /* stub bypasses ijim_stick_map: word IS the wire pair (+85,+85) */
        g_stick_word = (uint16_t)(((uint16_t)(uint8_t)85 << 8) | (uint8_t)85);
        ijim_si_set_pad_stick_source(&st, stick_stub, NULL);
        pack_read_block(pif);
        run_read(&st, 0x40201000u, 8000ull);
        uint8_t rb[8]; read8(&mem, 0x40201000u, rb, 8);
        CHECK(rb[6] == 0x55u, "X=+85 -> 0x55 (right full)");
        CHECK(rb[7] == 0x55u, "host-up -> wire Y=+85 -> 0x55 (FORWARD full)");
        free(pif);
    }
    /* 5) mapping law table (hand-computed; dz = 7/85 default).
     *   v' = (|v|-dz)/(1-dz) per axis, X = v'*85, octagon: scale to
     *   69*hi + 16*lo <= 5865, round half away from zero.
     *   (0.5,0):   (0.5-0.0823529)/0.9176471 = 0.455128 -> *85 = 38.69 -> 39
     *   (0.08,0):  0.08 < 0.0823529 -> 0
     *   (0.09,0):  0.0083333 -> *85 = 0.708 -> 1
     *   (1,0):     1 -> 85; gate 69*85=5865 == 5865 -> 85
     *   (1,1):     85,85 -> gate 7225>5865 -> t=0.811765 -> 69.0 -> 69
     *   (0.707,0.707): 0.680556 -> 57.85 -> gate 4917<5865 -> 58
     */
    {
        printf("[padstick] host->wire mapping law table (dz=7/85)\n");
        int8_t x, y;
        const double dz = IJIM_STICK_DZ_DEFAULT;
        ijim_stick_map(0.0, 0.0, dz, &x, &y);
        CHECK(x == 0 && y == 0, "centre -> (0,0)");
        ijim_stick_map(1.0, 0.0, dz, &x, &y);
        CHECK(x == 85 && y == 0, "full right -> (85,0) cardinal max");
        ijim_stick_map(-1.0, 0.0, dz, &x, &y);
        CHECK(x == -85 && y == 0, "full left -> (-85,0)");
        /* [kbdSplitYFlip] host hy is SDL down+; wire Y is FORWARD+:
         * every Y expectation below is the negation of the pre-flip law
         * (derivation: ares gamepad.cpp:408 byte(0)=s8(-ay); SD3 wire
         * -84 = backward). Magnitudes/gate unchanged. */
        ijim_stick_map(0.0, -1.0, dz, &x, &y);
        CHECK(x == 0 && y == 85, "full up -> (0,+85) (up = FORWARD+ wire)");
        ijim_stick_map(0.0, 1.0, dz, &x, &y);
        CHECK(x == 0 && y == -85, "full down -> (0,-85) (down = backward wire)");
        ijim_stick_map(1.0, 1.0, dz, &x, &y);
        CHECK(x == 69 && y == -69, "full down-right diagonal -> (69,-69) corner");
        ijim_stick_map(-1.0, -1.0, dz, &x, &y);
        CHECK(x == -69 && y == 69, "full up-left diagonal -> (-69,+69)");
        ijim_stick_map(1.0, -1.0, dz, &x, &y);
        CHECK(x == 69 && y == 69, "right-up diagonal -> (69,+69)");
        ijim_stick_map(0.5, 0.0, dz, &x, &y);
        CHECK(x == 39 && y == 0, "half right -> (39,0)");
        ijim_stick_map(0.08, 0.0, dz, &x, &y);
        CHECK(x == 0 && y == 0, "0.08 below dz(0.0824) -> dead zero");
        ijim_stick_map(0.09, 0.0, dz, &x, &y);
        CHECK(x == 1 && y == 0, "just above dz -> 1 (no jump past gate)");
        ijim_stick_map(0.707, 0.707, dz, &x, &y);
        CHECK(x == 58 && y == -58, "45-deg down-right 0.707 -> (58,-58) inside gate");
        ijim_stick_map(0.707, -0.707, dz, &x, &y);
        CHECK(x == 58 && y == 58, "[kbdSplitYFlip] 45-deg up-right -> (58,+58) FORWARD");
        /* dz=0 passthrough: half right -> 42.5 -> lround -> 43 */
        ijim_stick_map(0.5, 0.0, 0.0, &x, &y);
        CHECK(x == 43 && y == 0, "dz=0 half right -> 43 (round half away)");
    }
    /* 6) guest-side interpretation constants (documentation assertions):
     * the game divides the s8 by 128.0f (pad_analog_x_raw_float) and pins
     * direction at |f|>0.45 (pad_buttons_with_stick_read). Our KBD fallback
     * magnitude 64 -> 0.5 > 0.45 registers as a firm direction hold. */
    {
        printf("[padstick] guest interpretation constants (0.45 threshold)\n");
        const float f64 = (float)64 / 128.0f;
        CHECK(f64 > 0.45f, "KBD_MAG 64 -> 0.5f clears guest 0.45 threshold");
        const float f38 = (float)39 / 128.0f;
        CHECK(f38 < 0.45f && f38 > 0.0f, "half-right 39 -> 0.305f (analog,   "
              "below the DIGITAL-synth threshold: movement uses the float)");
        const float f85 = (float)85 / 128.0f;
        CHECK(f85 < 1.0f, "cardinal max 85 -> 0.664f < 1.0f (wire range ok)");
    }
    printf("[padstick] ALL CHECKS DONE\n");
    TEST_RESULT();
}
