/* ijim_v2 [siPakLadderCR458] — SI peripheral-response fidelity laws.
 *
 * WHY THIS TEST EXISTS: the callerCadenceLO452 early-window autopsy localized
 * a 71.5M-tick EEPROM repair ladder (park q=0x40054D80 x772 at +84/beat,
 * __osEepromTimerQ retries x127, revival t=94,204,385) whose per-page period
 * is ~563,6xx ticks == libultra conteeplongwrite.c's own ROM-authored
 * ((12000*((62500000*3/4)/15625))/(1000000/15625)) = 562,500-tick inter-page
 * timer wait on OUR live guest counter (46,875,000 ticks/s; second receipt:
 * ijim_exec_cp0.h pins 0x0165A0BC = 23,437,500 ticks = 500 ms). This lane
 * shipped exactly two device-fidelity fixes and this file pins BOTH plus the
 * inertness claim of one of them against regressions in either direction:
 *
 *   LAW F1  CART-CHANNEL TERM. Ares n64/pif/hle.cpp estimateTiming() gives
 *           the cartridge joybus channel 20000 cycles (:234). The substrate
 *           previously used 18000 with NO provenance receipt (git pickaxe:
 *           the only commit ever touching it is contPortModel 84cfff022,
 *           which explicitly declined to justify the number). Pinned as
 *           block-evaluated READ64B latencies so any revert is convicted.
 *   LAW F2  EEPROM WRITE-BUSY WINDOW. Device law ~6 ms internal cycle per
 *           ares n64/cartridge/joybus.cpp write arm ("queueInsert(
 *           EEPROM_Write, 187'500*6); //6ms"). In the banked peripheral
 *           cycle domain (DEVWIN_AI/VI_CYCLES_PER_TICK = 4, PI_ANSWER fitted
 *           4.0079; devwin annotates SYSTEM_HZ/CPT = 46'875'000 Hz) that is
 *           1,125,000/4 = 281,250 guest ticks -- NOT the old 360 computed
 *           from the superseded "60,000 ticks/s" VI law.
 *   LAW F3  INERTNESS UNDER LIBULTRA PACING. osEepromLongWrite spaces pages
 *           by >= 562,500 ticks, which exceeds BUSY+latency, so no status
 *           query of the NEXT page can observe busy: fixing F2 must not add
 *           poll rounds to the ladder cadence. Machine-verifies the ship
 *           note "timing-inert at current guest pacing".
 *
 * Every transaction runs the FULL production double-DMA shape the matched
 * corpus libultra uses (__osSiRawStartDma(1) WRITE64B packing RDRAM->PF.ram,
 * then __osSiRawStartDma(0) READ64B whose completion runs si_eep_serial_answer
 * and copies answered bytes back), because the DEVICE ANSWERS AT READ
 * COMPLETION (si.c [eep129] law) — timing anchors are READ completions.
 *
 * SYNTHETIC TEST INSTRUMENTATION: command blocks are authored HERE standing
 * in for the guest's own libultra packing (layouts mirrored from matched
 * corpus rom_build/src/matching/libultra/io/conteepwrite/{__osEepStatus.c,
 * __osPackEepWriteData.c} and conteepread/__osPackEepReadData.c; controller
 * layout from controller/__osPackRequestData.c). No product constant is
 * re-derived inside src/ by this file.
 *
 * MUTANTS (env SI_CR458_MUTANT=1|2|3): each plants ONE wrong EXPECTATION in
 * THIS file (rig arming always uses pristine constants), so pristine product
 * convicts exactly one intended line per mutant run.
 */
#include "test_util.h"
#include "l2_substrate/mem.h"
#include "l2_substrate/tlb.h"
#include "l2_substrate/si.h"
#include "l2_substrate/events.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PIF_BLK 0x7BCu

/* Pristine arithmetic used by RIG ARMING only (never mutated). LAW NOTE
 * (measured, not assumed): estimateTiming charges the 18000/22000/CART terms
 * ONLY to channels whose slot carries a REAL command; pure 0x00 skip-channels
 * cost just one short_cmd (1420) each. So both eeprom blocks here walk to
 * cycles = 13600 + CART(20000) + 5*1420 = 40,700 => *3/1042 floor = 117 t. */
#define LAT_EEP_P   117ull
#define BUSY_PAD_P  281250ull /* 6 ms @ 46,875,000 ticks/s == 1'125'000/4    */

/* Mutant-switched EXPECTATIONS (assertions only). */
static uint64_t EXP_STATUS_LAT;
static uint64_t EXP_BUSY_PAD;
static int       EXP_F3_BUSY;

static void load_expectations(void)
{
    const char *m = getenv("SI_CR458_MUTANT");
    unsigned mv = m ? (unsigned)strtoul(m, NULL, 0) : 0u;
    EXP_STATUS_LAT = 117ull;      /* (13600+CART20000+5*1420)*3/1042 floor   */
    EXP_BUSY_PAD   = 281250ull;
    EXP_F3_BUSY    = 0;
    if (mv == 1u) {               /* plant: pre-CR458 cart term 18000        */
        EXP_STATUS_LAT = 111ull;  /* (..CART18000..)*3/1042 floor            */
        printf("[cr458-mutant-1] planted: expect cart-channel 18000 latency\n");
    } else if (mv == 2u) {        /* plant: superseded 60 kHz-law busy pad   */
        EXP_BUSY_PAD = 360ull;
        printf("[cr458-mutant-2] planted: expect 6ms@60kHz busy window 360\n");
    } else if (mv == 3u) {        /* plant: claim next-page status is busy   */
        EXP_F3_BUSY = 1;
        printf("[cr458-mutant-3] planted: expect busy at +562500 gap\n");
    }
}

/* __osEepStatus block (__osEepStatus.c layout verbatim): four channel zeros,
 * request format {dummy=ff,txsize=1,rxsize=3,cmd=0,typeh,typel,status}, fe.
 * Walk: shorts=4+1(dummy ff), cart term; reply slots land at bytes 8,9,10;
 * count byte stays at 6 => errno reads 0. */
static void pack_status_block(uint8_t *blk)
{
    memset(blk, 0x00, 64);
    blk[4] = 0xFFu; blk[5] = 0x01u; blk[6] = 0x03u; blk[7] = 0x00u;
    blk[8] = 0xFFu; blk[9] = 0xFFu; blk[10] = 0xFFu; blk[11] = 0xFFu;
    blk[12] = 0xFEu;
}

/* __osPackEepWriteData-shaped: dummy ff, txsize 10 (cmd,address,data x8),
 * rxsize 1; single recv slot lands at byte 17. Tail beyond 18 never walked
 * (channel reaches 5 first). */
static void pack_write_block(uint8_t *blk, uint8_t addr, const uint8_t d[8])
{
    memset(blk, 0xFFu, 64);
    blk[0] = 0; blk[1] = 0; blk[2] = 0; blk[3] = 0;
    blk[4] = 0xFFu; blk[5] = 0x0Au; blk[6] = 0x01u; blk[7] = 0x05u;
    blk[8] = addr;
    for (int i = 0; i < 8; i++) blk[9 + i] = d[i];
}

/* read-shaped block: txsize=2 (cmd,address), rxsize=8; reply slots bytes
 * 9..16; walk shorts=4(zeros)+1(ff)=5, cart term => same LAT as status. */
static void pack_read_block(uint8_t *blk, uint8_t addr)
{
    memset(blk, 0xFFu, 64);
    blk[0] = 0; blk[1] = 0; blk[2] = 0; blk[3] = 0;
    blk[4] = 0xFFu; blk[5] = 0x02u; blk[6] = 0x08u; blk[7] = 0x04u;
    blk[8] = addr;
}

/* controller-request layout (__osPackRequestData.c): four stride-8 slots then
 * terminator (walk breaks BEFORE any real ch4 command => INVARIANT under this
 * lane's change). short_cmds = 8 padding bytes + terminator = 9. */
static void pack_request_status_all(uint8_t *blk)
{
    memset(blk, 0x00, 64);
    for (int i = 0; i < 4; i++) {
        uint8_t *s = blk + (size_t)i * 8u;
        s[0] = 0xFFu; s[1] = 0x01u; s[2] = 0x03u; s[3] = 0x00u;
        s[4] = 0xFFu; s[5] = 0xFFu; s[6] = 0xFFu; s[7] = 0xFFu;
    }
    blk[32] = 0xFEu;
}

#define CTRL_LAT_P ((uint64_t)((13600u+22000u+3u*18000u+9u*1420u)*3u)/1042u) /* 294 */

typedef struct { ijim_mem_t mem; ijim_si_state_t st; uint8_t *pif; } rig_t;

static void rig_up(rig_t *r, uint32_t pad_mask)
{
    ijim_mem_init(&r->mem); ijim_tlb_reset();
    ijim_si_init(&r->st, &r->mem);
    r->pif = calloc(0x800u, 1u);
    CHECK(r->pif != NULL, "cr458: pif view alloc");
    memset(r->pif, 0xFFu, 0x800u);      /* power-on fill class (devwin law) */
    ijim_si_bind_pif_ram(&r->st, r->pif);
    CHECK(ijim_si_attach_cart_eeprom(&r->st, 512u) == 0, "cr458: eep512 on");
    CHECK(ijim_si_attach_pad(&r->st, pad_mask) == 0, "cr458: pad mask set");
}
static void rig_down(rig_t *r) { free(r->pif); }

/* One FULL transaction: stage block into RDRAM, WRITE64B at w_arm, then
 * READ64B armed at r_arm. Returns READ completion tick via out params. */
static int full_txn(rig_t *r, const uint8_t *blk64, uint32_t va,
                    uint64_t w_arm, uint64_t r_arm, uint64_t *due_r_out)
{
    for (unsigned i = 0; i < 64u; i++)
        if (ijim_mem_write8(&r->mem, va + i, blk64[i]) != 0) return -1;
    CHECK(r->st.pif_active == 0, "cr458: device idle before W (ares serializes)");
    CHECK(ijim_si_pif_dma_start(&r->st, IJIM_SI_PAD_WRITE, va, PIF_BLK,
                                w_arm) == 0, "cr458: WRITE64B armed");
    uint64_t due_w = r->st.pif_complete_tick;
    while (r->st.pif_active) CHECK(ijim_si_poll(&r->st, due_w) == 1, "W completes");
    CHECK(ijim_si_pif_dma_start(&r->st, IJIM_SI_PAD_READ, va, PIF_BLK,
                                r_arm) == 0, "cr458: READ64B armed");
    uint64_t due_r = r->st.pif_complete_tick;
    while (r->st.pif_active) CHECK(ijim_si_poll(&r->st, due_r) == 1, "R completes");
    if (due_r_out) *due_r_out = due_r;
    return 0;
}

static void fetch16(ijim_mem_t *mem, uint32_t va, uint8_t out[16])
{
    for (unsigned i = 0; i < 16u; i++) {
        uint8_t b = 0;
        CHECK(ijim_mem_read8(mem, va + i, &b) == 0, "cr458: reply byte read");
        out[i] = b;
    }
}

/* ---- LAW F1 ---------------------------------------------------------- */
static void law_f1(void)
{
    printf("[cr458] F1 cart-channel term == Ares hle.cpp:234 ground truth\n");
    const uint32_t va = 0x40200000u;
    static uint8_t blk[64], rb[16];

    rig_t r; rig_up(&r, 0u);
    pack_status_block(blk);
    uint64_t due_r = 0;
    CHECK(full_txn(&r, blk, va, 1000ull, 10000ull, &due_r) == 0, "F1 txn");
    CHECK(due_r - 10000ull == EXP_STATUS_LAT,
          "F1a eeprom STATUS READ latency carries CART=20000 (empty ports)");
    fetch16(&r.mem, va, rb);
    CHECK(((rb[6] & 0xC0u) >> 4) == 0u, "F1b errno==0 (count byte untouched)");
    CHECK(rb[9] == 0x80u, "F1c typel==0x80 => type word 0x8000 for 512B");
    CHECK((rb[10] & 0x80u) == 0u, "F1d idle device answers NOT busy");
    rig_down(&r);

    /* Control row: controller-only traffic has NO real ch4 command, so its
     * latency is INVARIANT under this lane's change (guards the ch<4 arms). */
    rig_up(&r, 0x1u);
    pack_request_status_all(blk);
    CHECK(full_txn(&r, blk, va + 0x1000u, 1000ull, 10000ull, &due_r) == 0,
          "F1 ctrl txn");
    CHECK(due_r - 10000ull == CTRL_LAT_P,
          "F1e controller-only walk invariant control (ch<4 arms intact)");
    rig_down(&r);
}

/* ---- LAW F2 + F3 ----------------------------------------------------- */
static void law_f2_f3(void)
{
    printf("[cr458] F2 busy window 6ms@46.875MHz=281250 | F3 pacing inertness\n");
    const uint32_t va = 0x40210000u;
    static const uint8_t pat[8] = {0xA5,0x5A,0xDE,0xAD,0x01,0x02,0x03,0xF0};
    static uint8_t blk[64], rb[16];

    rig_t r; rig_up(&r, 0u);

    /* Page write: device commits + arms busy AT THIS READ COMPLETION. */
    pack_write_block(blk, 0x00u, pat);
    uint64_t due_w1 = 0;
    CHECK(full_txn(&r, blk, va, 2000ull, 9000ull, &due_w1) == 0, "F2 page txn");
    CHECK(r.st.eep_busy_until == due_w1 + EXP_BUSY_PAD,
          "F2a write commit arms ~6ms busy on the live tick domain");

    /* STATUS completing one tick INSIDE the window observes busy */
    pack_status_block(blk);
    uint64_t due_s = 0;
    CHECK(full_txn(&r, blk, va, due_w1 + BUSY_PAD_P - LAT_EEP_P - 20ull,
                   due_w1 + BUSY_PAD_P - 1ull - LAT_EEP_P, &due_s) == 0,
          "F2 status-in-window txn");
    CHECK(due_s == due_w1 + BUSY_PAD_P - 1ull, "F2b in-window horizon exact");
    fetch16(&r.mem, va, rb);
    CHECK((rb[10] & 0x80u) != 0u, "F2c busy bit SET inside the 6ms cycle");

    /* data READ completing inside the window answers 0xFF fillers
     * (ares joybus read arm: !busy ? cell : 0xff); slots at bytes 9..15
     * of a 16-byte fetch (8th slot byte lives at 16, fetched separately). */
    uint8_t ff_ok = 1;
    pack_read_block(blk, 0x00u);
    uint64_t due_r = 0;
    CHECK(full_txn(&r, blk, va, due_w1 + BUSY_PAD_P - LAT_EEP_P - 20ull,
                   due_w1 + BUSY_PAD_P - 1ull - LAT_EEP_P, &due_r) == 0,
          "F2 read-in-window txn");
    for (int i = 0; i < 8; i++) {   /* recv slots live at block bytes 9..16 */
        uint8_t b = 0;
        CHECK(ijim_mem_read8(&r.mem, va + 9u + (uint32_t)i, &b) == 0,
              "cr458: filler byte read");
        if (b != 0xFFu) ff_ok = 0;
    }
    CHECK(ff_ok, "F2e busy-window reads answer 0xFF fillers (joybus law)");

    /* after the window: stored cells ride back (anti-echo proof) */
    static const uint8_t pat2[8] = {0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88};
    pack_write_block(blk, 0x01u, pat2);            /* page 1: no busy clash */
    uint64_t dummy = 0;
    CHECK(full_txn(&r, blk, va, due_w1 + 600000ull, due_w1 + 600000ull + 30ull,
                   &dummy) == 0, "F2 page2 txn");
    pack_read_block(blk, 0x01u);
    CHECK(full_txn(&r, blk, va, due_w1 + BUSY_PAD_P + 700000ull,
                   due_w1 + BUSY_PAD_P + 700000ull + 30ull, &due_r) == 0,
          "F2 post-busy read txn");
    int ok = 1;
    for (int i = 0; i < 8; i++) {
        uint8_t b = 0;
        CHECK(ijim_mem_read8(&r.mem, va + 9u + (uint32_t)i, &b) == 0,
              "cr458: cell byte read");
        if (b != pat2[i]) ok = 0;
    }
    CHECK(ok, "F2f post-busy read returns WRITTEN cells (device stores)");

    /* LAW F3: STATUS completing a FULL libultra NEXT-PAGE gap (+562,500 from
     * page-1's commit) must observe NOT busy -> fixing F2 adds zero poll
     * rounds to osEepromLongWrite cadence. */
    uint64_t anchor = due_r > dummy ? due_r : dummy;   /* last device commit */
    pack_status_block(blk);
    CHECK(full_txn(&r, blk, va, anchor + 562500ull - LAT_EEP_P - 20ull,
                   anchor + 562500ull - LAT_EEP_P, &due_s) == 0,
          "F3 next-page-gap txn");
    fetch16(&r.mem, va, rb);
    if (EXP_F3_BUSY)
        CHECK((rb[10] & 0x80u) != 0u, "F3 planted polarity check");
    else
        CHECK((rb[10] & 0x80u) == 0u,
              "F3 next-page status is NOT busy => pacing-inert fix");
    rig_down(&r);
}

int main(void)
{
    load_expectations();
    law_f1();
    law_f2_f3();
    printf("[si_fidelity_cr458] ALL LAWS RUN\n");
    TEST_RESULT();
}
