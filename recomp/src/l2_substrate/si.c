/* ijim_v2 — L2 SI controller state machine — implementation.
 *
 * Tick-derived only; no host time-of-day or host-monotonic read.
 * Pad payloads enter ONLY via the injected responder; with none attached the
 * model completes honestly with pad_present == 0 and writes nothing
 * (zero-fabrication boundary — see si.h).
 */
#include "l2_substrate/si.h"
#include "l2_substrate/events.h"
#include "l2_substrate/ijim_memwatch.h" /* [mwsMWS725] DMA-landing belt (inert) */
#include <string.h>                 /* [eep129] memset (fresh cells)        */
#include <stdio.h>                  /* [persistedCartInitQA478] capture-file
                                   * seed (fopen/fread) + STDERR-only ledger */

void ijim_si_init(ijim_si_state_t *st, ijim_mem_t *mem) {
    if (!st) return;
    st->mem = mem;
    st->phase = IJIM_SI_IDLE;
    st->dram_paddr = 0;
    st->len = 0;
    st->complete_tick = 0;
    st->dir = IJIM_SI_PAD_READ;
    st->pad_present = 0;
    st->done_mq = NULL;
    st->responder = NULL;
    st->responder_ctx = NULL;
    st->pif_active = 0;
    st->pif_dir = IJIM_SI_PAD_READ;
    st->pif_dram_pa = 0;
    st->pif_ram_off = 0;
    st->pif_complete_tick = 0;
    st->pif_completions = 0;
    st->pif_ram = NULL;
    st->eep_size = 0;             /* [eep129] absent = honest-echo default */
    st->eep_busy_until = 0;
    /* [persistedCartInitQA478] ledger + init-source defaults: silent,
     * zero-fill, no counters.  Every field is initialised because
     * ijim_si_init does not memset the whole struct. */
    st->eep_init_source = 0u;
    st->eep_status_arms = 0u;
    st->eep_read_arms = 0u;
    st->eep_write_arms = 0u;
    st->eep_write_accepted = 0u;
    st->eep_write_busy_refused = 0u;
    st->eep_bytes_written = 0u;
    st->eep_first_write_tick = 0u;
    st->eep_last_write_tick = 0u;
    st->eep_ledger_every = 0u;
    st->eep_ledger_next = 0u;
    st->pad_present_mask = 0;     /* [contPortModel] no pad until attached */
    st->pad_tx_answered = 0;
    st->pad_tx_nodevice = 0;
    st->pad_tx_unhandled = 0;
    st->pad_btn_fn = NULL;        /* [trigPipelineT186] honest all-idle default */
    st->pad_btn_ctx = NULL;
    st->pad_stick_fn = NULL;      /* [analogStickPathSTIK593] centre-declared   */
    st->pad_stick_ctx = NULL;    /* (law: NULL => out[2]=out[3]=0x00 verbatim)  */
    st->pad_btn_reply_seq = 0;
    st->pad_btn_reply_tick = 0;
    st->pad_btn_reply_off = 0;
    st->pad_btn_reply_pa = 0;
    st->pad_btn_reply[0] = st->pad_btn_reply[1] = 0;
    st->pad_btn_reply[2] = st->pad_btn_reply[3] = 0;
}

/* [eep129] see si.h law comment. Device-owning attach; cells zero-filled
 * (fresh 93LCxx/4KI2C default per ares mn::Memory::allocate fill-0). */
int ijim_si_attach_cart_eeprom(ijim_si_state_t *st, uint32_t size_bytes)
{
    if (!st) return -1;
    if (size_bytes != 0u && size_bytes != 512u && size_bytes != 2048u)
        return -1;                       /* ares joybus.cpp:4 only these fit */
    st->eep_size = size_bytes;
    st->eep_busy_until = 0;
    if (size_bytes) memset(st->eep_cells, 0, sizeof st->eep_cells);
    return 0;
}

/* ---- [persistedCartInitQA478] capture-derived initial-content seam -------
 * See si.h for the law.  Rung-2 plumbing: the bytes come from a READ-ONLY
 * capture file produced by the reference emulator (Ares persisted this
 * exact cart's 512-byte EEPROM); we move them into the device's INITIAL
 * STATE and author nothing.  The DEFAULT path (this function never called)
 * stays the [eep129] zero-fill, byte-identical to every banked leg.
 *
 * Size discipline: the file must be EXACTLY st->eep_size bytes.  We measure
 * it (fseek/ftell) BEFORE touching the cells, and only a full, exact read
 * commits.  On every refusal the cells are left untouched, so a bad operand
 * can never half-seed a leg. */
int ijim_si_eep_init_from_file(ijim_si_state_t *st, const char *path)
{
    if (!st || !path || path[0] == '\0') return -1;
    if (st->eep_size == 0u) return -1;          /* no device to seed      */
    if (st->eep_size > sizeof st->eep_cells) return -1; /* geometry law  */

    FILE *f = fopen(path, "rb");
    if (!f) return -2;                          /* cannot open            */
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return -5; }
    long sz = ftell(f);
    if (sz < 0) { fclose(f); return -5; }
    if ((uint64_t)sz != (uint64_t)st->eep_size) { fclose(f); return -3; }
    if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return -5; }
    uint8_t tmp[sizeof st->eep_cells];
    size_t got = fread(tmp, 1u, (size_t)st->eep_size, f);
    fclose(f);
    if (got != (size_t)st->eep_size) return -4; /* short read             */

    memcpy(st->eep_cells, tmp, (size_t)st->eep_size);
    st->eep_init_source = 1u;
    return 0;
}

const uint8_t *ijim_si_eep_data(const ijim_si_state_t *st, uint32_t *size_out)
{
    if (size_out) *size_out = 0u;
    if (!st || st->eep_size == 0u) return NULL;
    if (size_out) *size_out = st->eep_size;
    return st->eep_cells;
}

/* Arm/disarm the aggregate STDERR ledger (0 = off).  First row lands at
 * `every_ticks`, purely tick-derived (SIMULATED-CLOCK law). */
void ijim_si_eep_set_ledger(ijim_si_state_t *st, uint64_t every_ticks)
{
    if (!st) return;
    st->eep_ledger_every = every_ticks;
    st->eep_ledger_next = every_ticks;
}

void ijim_si_eep_ledger_snapshot(const ijim_si_state_t *st,
                                 uint32_t *source_out,
                                 uint64_t *status_out, uint64_t *read_out,
                                 uint64_t *write_arms_out,
                                 uint64_t *write_accepted_out,
                                 uint64_t *write_busy_refused_out,
                                 uint64_t *bytes_out,
                                 uint64_t *first_tick_out,
                                 uint64_t *last_tick_out)
{
    if (!st) return;
    if (source_out)            *source_out            = st->eep_init_source;
    if (status_out)            *status_out            = st->eep_status_arms;
    if (read_out)              *read_out              = st->eep_read_arms;
    if (write_arms_out)        *write_arms_out        = st->eep_write_arms;
    if (write_accepted_out)    *write_accepted_out   = st->eep_write_accepted;
    if (write_busy_refused_out)*write_busy_refused_out= st->eep_write_busy_refused;
    if (bytes_out)             *bytes_out             = st->eep_bytes_written;
    if (first_tick_out)        *first_tick_out         = st->eep_first_write_tick;
    if (last_tick_out)         *last_tick_out          = st->eep_last_write_tick;
}

/* [contPortModel] declare controller-port occupancy (see si.h law). */
int ijim_si_attach_pad(ijim_si_state_t *st, uint32_t present_mask)
{
    if (!st) return -1;
    if (present_mask & ~0x0Fu) return -1;   /* only four controller ports  */
    st->pad_present_mask = present_mask;
    return 0;
}

void ijim_si_set_pad_responder(ijim_si_state_t *st,
                               ijim_si_pad_responder_t fn, void *ctx) {
    if (!st) return;
    st->responder = fn;
    st->responder_ctx = ctx;
}

/* [trigPipelineT186] Install/remove the DECLARED synthetic button source
 * (see si.h contract). Harness-side owner: src/app/pad_trigger.c timeline. */
void ijim_si_set_pad_input_source(ijim_si_state_t *st,
                                  ijim_si_pad_buttons_fn fn, void *ctx) {
    if (!st) return;
    st->pad_btn_fn = fn;
    st->pad_btn_ctx = ctx;
}

/* [analogStickPathSTIK593] Install/remove the DECLARED analog stick source
 * (si.h contract). Sibling of the button seam; NULL restores the exact
 * centre-declared constants (byte-inert default). */
void ijim_si_set_pad_stick_source(ijim_si_state_t *st,
                                   ijim_si_pad_stick_fn fn, void *ctx) {
    if (!st) return;
    st->pad_stick_fn = fn;
    st->pad_stick_ctx = ctx;
}

uint64_t ijim_si_pad_last_read_reply(const ijim_si_state_t *st,
                                     uint64_t *tick_out, uint32_t *pa_out,
                                     uint32_t *off_out, uint8_t bytes_out[4]) {
    if (!st) return 0;
    if (tick_out) *tick_out = st->pad_btn_reply_tick;
    if (pa_out)   *pa_out   = st->pad_btn_reply_pa;
    if (off_out)  *off_out  = st->pad_btn_reply_off;
    if (bytes_out) {
        bytes_out[0] = st->pad_btn_reply[0]; bytes_out[1] = st->pad_btn_reply[1];
        bytes_out[2] = st->pad_btn_reply[2]; bytes_out[3] = st->pad_btn_reply[3];
    }
    return st->pad_btn_reply_seq;
}

int ijim_si_raw_start_dma(ijim_si_state_t *st, int dir, uint32_t dram_vaddr,
                          uint32_t len, uint64_t now_tick, ijim_mq *done_mq) {
    if (!st || !st->mem || len == 0u || len > IJIM_SI_STAGE_MAX) return -1;
    if (st->phase != IJIM_SI_IDLE) return -1;   /* one transfer at a time */
    if (dir == IJIM_SI_PAD_WRITE && !st->responder) return -4; /* honest refusal */

    /* RDRAM-side window: the single translation chokepoint. */
    uint32_t pa = 0;
    if (ijim_mem_translate(dram_vaddr, &pa) != 0) return -2;
    if ((uint64_t)pa + (uint64_t)len > (uint64_t)IJIM_RDRAM_SIZE) return -3;

    st->dram_paddr = pa;
    st->len = len;
    st->dir = dir;
    st->pad_present = 0;
    st->complete_tick = now_tick + IJIM_SI_DMA_BASE_TICKS
                      + (uint64_t)len / IJIM_SI_DMA_BYTES_PER_TICK;
    st->done_mq = done_mq;
    st->phase = IJIM_SI_DMA_ACTIVE;
    return 0;
}

static int si_pif_dma_finish(ijim_si_state_t *st, uint64_t now_tick); /* fwd */

int ijim_si_poll(ijim_si_state_t *st, uint64_t now_tick)
{
    if (!st) return 0;
    /* [persistedCartInitQA478] aggregate EEPROM ledger (STDERR ONLY; stdout
     * XNORM byte-inert by law; observation only — nothing below feeds a
     * control path or alters a tick).  Printed from the poll entry so it
     * survives whatever exit the run takes (the frontier path never reaches
     * main.c's done-phase block).  Cadence is SIMULATED-TICK derived. */
    if (st->eep_ledger_every != 0u && now_tick >= st->eep_ledger_next) {
        fprintf(stderr,
            "[eep478] LEDGER t=%llu init_src=%u status_arms=%llu read_arms=%llu"
            " wr_arms=%llu wr_accepted=%llu wr_busy_refused=%llu bytes_written=%llu"
            " first_wr_t=%llu last_wr_t=%llu size=%u\n",
            (unsigned long long)now_tick, (unsigned)st->eep_init_source,
            (unsigned long long)st->eep_status_arms,
            (unsigned long long)st->eep_read_arms,
            (unsigned long long)st->eep_write_arms,
            (unsigned long long)st->eep_write_accepted,
            (unsigned long long)st->eep_write_busy_refused,
            (unsigned long long)st->eep_bytes_written,
            (unsigned long long)st->eep_first_write_tick,
            (unsigned long long)st->eep_last_write_tick,
            (unsigned)st->eep_size);
        st->eep_ledger_next = now_tick + st->eep_ledger_every;
    }
    /* [dp125] PIF ROMDMA advances independently of the (zero-caller) pad DMA
     * machine below; both are one-at-a-time at the device (ares serializes). */
    if (st->pif_active && st->pif_complete_tick <= now_tick) {
        if (si_pif_dma_finish(st, now_tick)) return 1;
    }
    if (!st || st->phase != IJIM_SI_DMA_ACTIVE) return 0;
    if (st->complete_tick > now_tick) return 0;

    const uint32_t len = st->len;
    uint8_t stage[IJIM_SI_STAGE_MAX];

    if (st->dir == IJIM_SI_PAD_READ) {
        if (st->responder) {
            /* Pad bytes come from the injected responder ONLY. */
            if (st->responder(st->responder_ctx, IJIM_SI_PAD_READ,
                             NULL, stage, len) == 0) {
                st->pad_present = 1;
                /* Deliver into RDRAM byte-wise (joybus is byte-granular;
                 * writes route through the mem swizzle like any byte write). */
                for (uint32_t i = 0; i < len; i++) {
                    if (ijim_mem_write8(st->mem, st->dram_paddr + i, stage[i]) != 0)
                        return 0;   /* stay active; refuse to half-deliver */
                }
                /* [mwsMWS725] SI pad-DMA landing belt (WR8 seam already saw
                 * every byte; this is the helper-boundary assertion). */
                ijim_mws_test_range(NULL, st->dram_paddr,
                                    st->dram_paddr + len, "SIP");
            }
            /* else: responder said "no answer" -> pad_present stays 0. */
        }
        /* No responder: pad_present stays 0, ZERO bytes written. Honest. */
    } else { /* IJIM_SI_PAD_WRITE */
        for (uint32_t i = 0; i < len; i++) {
            if (ijim_mem_read8(st->mem, st->dram_paddr + i, &stage[i]) != 0)
                return 0;
        }
        (void) st->responder(st->responder_ctx, IJIM_SI_PAD_WRITE,
                             stage, NULL, len);
        st->pad_present = 1;
    }

    st->phase = IJIM_SI_IDLE;
    if (st->done_mq) {
        (void) ijim_mq_send(st->done_mq, (void *)(uintptr_t)IJIM_OS_EVENT_SI,
                           IJIM_MESG_NOBLOCK);
    }
    return 1;
}

/* ---- [dp125] PIF ROMDMA body (ares n64/si/dma.cpp + n64/pif/io.cpp:30-45) */

/* ares n64/pif/hle.cpp:195-240 estimateTiming(), re-evaluated over the
 * MODELLED command block (PF.ram 0x7BC..0x7FF; ares ram.allocate(0x40) at
 * pif.cpp:14 IS this 64B block). Zero-fabrication: every byte below comes
 * from devwin's already-modeled PF.ram (power-on 0xFF fill, ares pif.cpp:40);
 * the controller branch takes ONLY the no-device arm (22000 never applies:
 * this substrate attaches no pad to ROMDMA — honest-absence law, si.h). */
static uint32_t si_pif_estimate_cycles(const uint8_t *blk /* 64 bytes */,
                                      uint32_t pad_mask)
{
    uint32_t cycles = 13600u, short_cmds = 0u, offset = 0u, channel = 0u;
    while (offset < 64u && channel < 5u) {
        uint8_t send = blk[offset++ & 63u];
        if (send == 0xFEu) { short_cmds++; break; }        /* end of packets */
        if (send == 0x00u) { short_cmds++; channel++; continue; }
        if (send == 0xFD)  { short_cmds++; channel++; continue; } /* reset   */
        if (send == 0xFFu) { short_cmds++; continue; }          /* padding   */
        uint8_t recv = blk[offset++ & 63u];
        send &= 0x3Fu; recv &= 0x3Fu;
        offset += send;                        /* payload bytes (untouched)  */
        offset += recv;                        /* reply  bytes (untouched)   */
        /* [contPortModel] ares n64/pif/hle.cpp:228-236: a controller
         * channel with a device attached costs 22000 cycles, an EMPTY
         * controller channel 18000, and the CART channel 20000 (:234).
         * [siPakLadderCR458 PROVENANCE AUDIT] The previous cart value
         * 18000 traced by git pickaxe to its ONLY touching commit
         * 84cfff022 ([contPortModel]), whose message justifies moving
         * ONLY the controller terms and explicitly declines to justify
         * the cart number itself -- no capture, ROM-body or Ares receipt
         * ever sanctioned 18000 there (docs/siPakLadderCR458_impl_2026-11-27.md
         * provenance table: UNSOURCED-ASSUMPTION -> aligned to the
         * hardware reference).  Quantitatively this term shifts one
         * PIF ROMDMA READ by ~6 ticks under CPK=1042; it is shipped as
         * ground-truth alignment, NOT as the blackout cure (see impl doc
         * class verdict + STOP_AND_SPEC for IJIM_SI_PIF_CYCLES_PER_TICK). */
        if (channel < 4u)
            cycles += (pad_mask & (1u << channel)) ? 22000u : 18000u;
        else
            cycles += 20000u;   /* ares hle.cpp:234 ground truth */
        channel++;
    }
    cycles += 1420u * short_cmds;
    return cycles;
}

void ijim_si_bind_pif_ram(ijim_si_state_t *st, uint8_t *ram0x800)
{
    if (!st) return;
    st->pif_ram = ram0x800;
}

uint64_t ijim_si_pif_completions(const ijim_si_state_t *st)
{
    return st ? st->pif_completions : 0;
}

int ijim_si_pif_dma_start(ijim_si_state_t *st, int dir, uint32_t dram_vaddr,
                          uint32_t pif_masked_off, uint64_t now_tick)
{
    if (!st || !st->mem || !st->pif_ram) return -1;
    if (st->pif_active) return -1;             /* ares serializes SI_DMA      */
    if (dir != IJIM_SI_PAD_READ && dir != IJIM_SI_PAD_WRITE) return -1;
    /* devwin law-checked >=0x7BC; assert again (never trust one boundary). */
    if (pif_masked_off < 0x7BCu ||
        (uint64_t)pif_masked_off + IJIM_SI_PIF_DMA_BYTES > 0x800u) return -1;

    uint32_t pa = 0;
    if (ijim_mem_translate(dram_vaddr, &pa) != 0) return -2;
    if ((uint64_t)pa + IJIM_SI_PIF_DMA_BYTES > (uint64_t)IJIM_RDRAM_SIZE)
        return -3;

    st->pif_dir = dir;
    st->pif_dram_pa = pa;
    st->pif_ram_off = pif_masked_off;
    /* Latency (ares si/io.cpp queueInsert delays, cycle domain):
     *   WRITE: 4065*3 = 12195 cycles (si/io.cpp:102 declared literal)
     *   READ : estimateTiming()*3 cycles (si/io.cpp:83-84, block-evaluated) */
    uint64_t cycles = (dir == IJIM_SI_PAD_WRITE)
        ? 4065ull * 3ull
        : (uint64_t)si_pif_estimate_cycles(&st->pif_ram[0x7BCu],
                                          st->pad_present_mask) * 3ull;
    uint64_t ticks = cycles / IJIM_SI_PIF_CYCLES_PER_TICK;
    if (ticks == 0u) ticks = 1u;
    st->pif_complete_tick = now_tick + ticks;
    st->pif_active = 1;
    return 0;
}

/* [contPortModel] N64 controller-channel (joybus ch 0..3) device answer.
 * OWNER-SANCTIONED DEVICE MODEL (2026-11-23): a standard N64 gamepad is
 * PRESENT in controller port 1 (joybus channel 0), with NO expansion pak;
 * ports 2-4 are EMPTY.  Semantics are MIRRORED, not copied, from the
 * read-only hardware reference ~/git_repos/ares/ares/n64/ :
 *
 *   pif/hle.cpp:120-181 joyRun()  per-channel walk; a channel whose port
 *       has NO device gets its recv-count byte rewritten to 0x80|recv and
 *       ZERO data bytes written (:170); a present device's reply bytes are
 *       written into the recv slots (:172-176).
 *   pif/hle.cpp:81-118 joyParse()  0xFE end-of-packets, 0xFF alignment
 *       padding, 0x00 channel-skip, 0xFD channel-reset (already the law of
 *       the walker this function is called from).
 *   controller/gamepad/gamepad.cpp:168-202 Gamepad::comm()
 *       status  input[0] in {0x00,0xFF}, send==1, recv>=3
 *             -> {0x05, 0x00, status}   0x05 = gamepad id (:174)
 *                                       0x00 = type low byte (:175)
 *                                       status 0x02 = PAK ABSENT (:183)
 *       read    input[0] == 0x01, recv>=4
 *             -> 4 bytes of Gamepad::read() (:190-195)
 *   controller/gamepad/gamepad.cpp:354-433 Gamepad::read(): with every
 *       button released and the stick centred the returned n32 is
 *       0x00000000 (byte0 = s8(-ay) = 0, byte1 = s8(+ax) = 0, bits
 *       16..31 all zero), so the all-idle reply is {00,00,00,00}.
 *
 * Reply SHAPE ground truth (what the GUEST expects back), matched corpus:
 *   rom_build/src/matching/libultra/io/controller/__osPackRequestData.c
 *     __OSContRequesFormat{dummy=0xff, txsize=1, rxsize=3, cmd, typeh,
 *     typel, status, dummy1} repeated __osMaxControllers times, then 0xfe.
 *   rom_build/src/matching/libultra/io/controller/__osContGetInitData.c
 *     errno  = (rxsize & 0xC0) >> 4      <- the 0x80 no-device marker
 *                                          (ares :170) becomes errno 8
 *     type   = typel << 8 | typeh
 *     status = status
 *     bit i of the returned pattern is set ONLY when errno == 0.
 *
 * ZERO-FABRICATION NOTE: this function writes ONLY into the same PF.ram
 * command-block recv slots the EEPROM responder above already writes, and
 * those bytes ride the SAME READ64B copy-back in si_pif_dma_finish(). It
 * touches no guest register, no T_CONTEXT, no message queue and no timer.
 * Byte PROVENANCE: identity bytes are DEVICE CONSTANTS derived above; button
 * content enters ONLY through the owner-sanctioned DECLARED trigger seam
 * [trigPipelineT186] (st->pad_btn_fn, harness timeline; see si.h contract),
 * and stick displacement ONLY through its declared sibling
 * [analogStickPathSTIK593] (st->pad_stick_fn, interactive front-end; see
 * si.h wire law). With both seams uninstalled (fn==NULL — every default boot
 * and every leg that supplies no timeline file and no interactive window) the
 * read arm answers EXACTLY the historical constants below: behavior is
 * byte-identical to the pre-seam world by construction. When the stick seam
 * IS installed, the bytes EMERGE from the declared device source only —
 * never authored here, never poked into guest memory.
 *
 * Returns  1 = reply written into out[];
 *          0 = port empty (caller applies the ares :170 no-device marker);
 *         -1 = occupied port, no arm matched (counted LOUD, nothing faked).
 */
static int si_pad_channel_answer(ijim_si_state_t *st, uint32_t channel,
                                uint8_t send, uint8_t recv,
                                const uint8_t *in, uint8_t *out,
                                uint64_t now_tick)
{
    if (channel >= 4u) return -1;                  /* cart channel: not ours */
    if (!(st->pad_present_mask & (1u << channel)))
        return 0;                                  /* empty port -> :170 arm */

    /* status / presence probe -- ares gamepad.cpp:173-187 */
    if ((in[0] == 0x00u || in[0] == 0xFFu) && send == 1u && recv >= 3u) {
        out[0] = 0x05u;                            /* typeh: gamepad  :174   */
        out[1] = 0x00u;                            /* typel           :175   */
        out[2] = 0x02u;                            /* status: PAK ABSENT :183*/
        return 1;
    }

    /* button + stick read -- ares gamepad.cpp:190-202. Wire order is the n32
     * of Gamepad::read() emitted MSB-first (comm(): output[i]=data>>(24-8i)):
     * out[0]=btn-hi {bit7 A,6 B,5 Z,4 Start,3 Up,2 Down,1 Left,0 Right},
     * out[1]=btn-lo {C-U..C-R + R,L per read() bit(16..21)}, out[2]=X,
     * out[3]=Y. That word layout is IDENTICAL to libultra's OSContPad.button
     * CONT_* mask (os_cont.h CONT_A=0x8000 …), which matched-corpus
     * osContGetReadData copies raw -- so the declared-mask maps straight onto
     * the reply bytes. fn==NULL keeps every byte at today's idle constant. */
    if (in[0] == 0x01u && recv >= 4u) {
        uint32_t m = st->pad_btn_fn
                     ? st->pad_btn_fn(st->pad_btn_ctx, channel, now_tick) : 0u;
        out[0] = (uint8_t)(m >> 8);                /* button word hi (A/B/Z/  */
        out[1] = (uint8_t)(m & 0xFFu);             /*  Start/Dpad | C/Low R,L)*/
        /* [analogStickPathSTIK593] stick displacement seam (si.h wire law:
         * out[2]=s8 X right+, out[3]=s8 Y down+; ares read() byte(1)/byte(0)
         * MSB-first). fn==NULL keeps BOTH bytes at the exact historical centre
         * constant 0x00 — the pre-stick-seam world, byte-identical by
         * construction (same inertness argument as the button seam above). */
        uint16_t s = st->pad_stick_fn
                     ? st->pad_stick_fn(st->pad_stick_ctx, channel, now_tick)
                     : 0u;
        out[2] = (uint8_t)(s & 0xFFu);             /* stick X (0x00 centred    */
        out[3] = (uint8_t)(s >> 8);                /*  when seam uninstalled)   */
        /* Observation-only witness record (si.h getter; nothing reads it here). */
        if (channel == 0u) {
            if (st->pad_btn_reply_seq < UINT64_MAX) st->pad_btn_reply_seq++;
            st->pad_btn_reply_tick = now_tick;
            st->pad_btn_reply_pa = st->pif_dram_pa;
            st->pad_btn_reply_off = (uint32_t)(out - (st->pif_ram +
                                                      st->pif_ram_off));
            st->pad_btn_reply[0] = out[0]; st->pad_btn_reply[1] = out[1];
            st->pad_btn_reply[2] = out[2]; st->pad_btn_reply[3] = out[3];
        }
        return 1;
    }

    return -1;   /* pak read/write etc.: NOT modelled -- never fabricate    */
}

/* [eep129] cartridge serial-EEPROM device answer over the command block.
 * Boot-ROM command-stream scanner shape = the SAME parser already certified
 * above in si_pif_estimate_cycles (ares n64/pif/hle.cpp:206-238): per-command
 * {send,recv,send bytes in,recv slots out} with 0x00/0xFD channel ops and
 * 0xFF padding. libultra's __osEepStatus/__osPackEepReadData packs (campaign
 * matched corpus rom_build/src/matching/libultra/io/conteep{write,read,
 * probe}.c) put four 0x00 channel ops ahead of the serial command, so the
 * eep arms fire at channel >= 4; controller-channel arms (channel < 4) stay
 * on the existing honest-absence law (no pad is attached to ROMDMA).
 * Device arms verbatim from ares n64/cartridge/joybus.cpp:
 *   status  input[0] in {0x00,0xFF}, send==1, recv==3  (:9-28)
 *           -> out {0x00, 512?0x80:0xC0, busy?0x80:0x00}
 *   read    input[0]==0x04, send>=2, recv>=1           (:30-36)
 *           -> out[i] = busy||oob ? 0xFF : cells[input[1]*8+i]
 *   write   input[0]==0x05, send>=2, recv>=1           (:38-49)
 *           -> out[0] = busy?0x80:0x00; store cells; start 6ms busy
 * Writes land in devwin's PF.ram slots (the boot ROM copies device answers
 * into PIF RAM; the READ-phase copy-back below then moves them to RDRAM —
 * hardware-visible order identical for the guest: commands were stored by
 * the preceding WRITE64B, answered before this READ64B completes). */
static void si_eep_serial_answer(ijim_si_state_t *st, uint64_t now_tick)
{
    /* [contPortModel] the walker now serves BOTH device classes: the cart
     * serial EEPROM (channel 4) and the controller channels (0..3).  It
     * must therefore run when EITHER is modelled; each arm below is
     * individually guarded by its own device presence. */
    if (!st->pif_ram) return;
    if (!st->eep_size && st->pad_present_mask == 0u) return;
    uint8_t *blk = st->pif_ram + st->pif_ram_off;
    int busy = st->eep_busy_until != 0 && now_tick < st->eep_busy_until;
    uint32_t offset = 0u, channel = 0u;
    while (offset < IJIM_SI_PIF_DMA_BYTES && channel < 5u) {
        uint8_t send = blk[offset++];
        if (send == 0xFEu) break;                        /* end of packets  */
        if (send == 0x00u || send == 0xFDu) { channel++; continue; }
        if (send == 0xFFu) continue;                     /* padding         */
        if (offset >= IJIM_SI_PIF_DMA_BYTES) return;     /* truncated: stop */
        uint8_t recv = blk[offset++];
        uint32_t recv_cnt_off = offset - 1u;             /* [contPortModel]
                                                        * the recv-count byte
                                                        * ares :170 rewrites */
        send &= 0x3Fu; recv &= 0x3Fu;
        if ((uint32_t)send + (uint32_t)recv > IJIM_SI_PIF_DMA_BYTES - offset)
            return;                                      /* over-span: stop */
        const uint8_t *in  = blk + offset;               /* send bytes      */
        uint8_t *out = blk + offset + send;              /* recv slots      */
        offset += send + recv;
        /* [contPortModel] controller channels are answered by the pad
         * device model BEFORE the cart arms get a chance at them.  An EMPTY
         * port takes the ares pif/hle.cpp:170 arm: the recv-count byte
         * becomes 0x80|recv and NO data bytes are written, which libultra
         * __osContGetInitData reads as errno 8 for that channel. */
        if (channel < 4u) {
            if (send != 0u) {
                int pr = si_pad_channel_answer(st, channel, send, recv, in, out,
                                               now_tick);
                if (pr > 0) {
                    if (st->pad_tx_answered < UINT64_MAX) st->pad_tx_answered++;
                } else if (pr == 0) {
                    blk[recv_cnt_off] = (uint8_t)(0x80u | recv);
                    if (st->pad_tx_nodevice < UINT64_MAX) st->pad_tx_nodevice++;
                } else {
                    if (st->pad_tx_unhandled < UINT64_MAX) st->pad_tx_unhandled++;
                }
            }
            channel++;
            continue;
        }
        if (send == 0u || !st->eep_size) { channel++; continue; }   /* not cart */
        if ((in[0] == 0x00u || in[0] == 0xFFu) && send == 1u && recv == 3u) {
            /* [eep478] observation only */
            if (st->eep_status_arms < UINT64_MAX) st->eep_status_arms++;
            out[0] = 0x00u;
            out[1] = (st->eep_size == 512u) ? 0x80u : 0xC0u;
            out[2] = busy ? 0x80u : 0x00u;
        } else if (in[0] == 0x04u && send >= 2u && recv >= 1u) {
            uint32_t base = (uint32_t)in[1] * 8u;        /* ares :32        */
            if (st->eep_read_arms < UINT64_MAX) st->eep_read_arms++;
            for (uint32_t i = 0u; i < recv; i++)
                out[i] = (!busy && base + i < st->eep_size)
                             ? st->eep_cells[base + i] : 0xFFu;
        } else if (in[0] == 0x05u && send >= 2u && recv >= 1u) {
            /* [eep478] repair-storm ledger: every 0x05 write arm is counted
             * BEFORE the busy test, so the storm's RETRANSMITS are visible as
             * arms-minus-accepted.  Zero behaviour change: the store, the
             * busy window and the reply byte are byte-for-byte what they were. */
            uint64_t stored = 0u;
            if (st->eep_write_arms < UINT64_MAX) st->eep_write_arms++;
            out[0] = busy ? 0x80u : 0x00u;
            if (!busy) {
                uint32_t base = (uint32_t)in[1] * 8u;
                for (uint32_t i = 0u; i + 2u < (uint32_t)send &&
                                    base + i < st->eep_size; i++) {
                    st->eep_cells[base + i] = in[2 + i];
                    stored++;
                }
                st->eep_busy_until = now_tick + IJIM_SI_EEP_WRITE_BUSY_TICKS;
                busy = 1;                                /* ares :46-47     */
                if (st->eep_write_accepted < UINT64_MAX) st->eep_write_accepted++;
                if (st->eep_bytes_written < UINT64_MAX - stored)
                    st->eep_bytes_written += stored;
                if (st->eep_first_write_tick == 0u) st->eep_first_write_tick = now_tick;
                st->eep_last_write_tick = now_tick;
            } else {
                if (st->eep_write_busy_refused < UINT64_MAX)
                    st->eep_write_busy_refused++;
            }
        }
        channel++;
    }
}

/* Called from ijim_si_poll: the due body move. ares pif/io.cpp:30-45 moves
 * 16 WORDS; byte-granular via the mem chokepoint is byte-identical for a
 * 64B block that never straddles (both sides are 4B-anchored: readAddress/
 * writeAddress &~1, dramAddress &~7 — declare: odd 2B anchors would differ
 * only in ares's own masked-word semantics, which we refuse to silently
 * extend; an unaligned dram arm is rejected at translate law anyway). */
static int si_pif_dma_finish(ijim_si_state_t *st, uint64_t now_tick)
{
    const uint8_t *src_ram = st->pif_ram + st->pif_ram_off;
    uint8_t *dst_ram = st->pif_ram + st->pif_ram_off;
    if (st->pif_dir == IJIM_SI_PAD_READ) {
        /* [eep129] device answers its command block BEFORE the move, so the
         * answered bytes ride the ordinary copy-back (no second write path).
         * eep_size==0: function returns at once; path byte-identical to the
         * pre-cure echo model. */
        si_eep_serial_answer(st, now_tick);
        for (uint32_t i = 0; i < IJIM_SI_PIF_DMA_BYTES; i++)
            if (ijim_mem_write8(st->mem, st->pif_dram_pa + i, src_ram[i]) != 0)
                return 0;                      /* stay active; no half-move  */
        /* [mwsMWS725] PIF ROMDMA landing belt (see pad-DMA note above). */
        ijim_mws_test_range(NULL, st->pif_dram_pa,
                            st->pif_dram_pa + IJIM_SI_PIF_DMA_BYTES, "SIF");
    } else {
        for (uint32_t i = 0; i < IJIM_SI_PIF_DMA_BYTES; i++) {
            uint8_t b = 0;
            if (ijim_mem_read8(st->mem, st->pif_dram_pa + i, &b) != 0) return 0;
            dst_ram[i] = b;
        }
        /* DECLARED GAP: ares dmaWrite also runs pif.mainHLE() (boot/HLE state
         * machine over the command block + CIC challenge). The PIF boot ROM
         * is UNPOSSSESSED in this substrate (devwin pif_window law, PF ROM
         * <=0x7BF refuses DENY_MISSING_INPUT); the 64B transfer + completion +
         * SI interrupt ARE modeled, mainHLE is NOT and remains named here. */
    }
    st->pif_active = 0;
    st->pif_completions++;   /* ares si/dma.cpp body-execution analogue       */
    return 1;
}

size_t ijim_si_ckpt_size(void)
{
    return sizeof(ijim_si_state_t);
}

int ijim_si_ckpt_save(const ijim_si_state_t *st, void *buf, size_t cap)
{
    if (!st || !buf || cap < sizeof(ijim_si_state_t)) return -1;
    ijim_si_state_t s = *st;
    /* Scrub all host pointers before persisting so checkpoint bytes are pure
     * deterministic guest/device state. */
    s.mem           = NULL;
    s.done_mq       = NULL;
    s.responder     = NULL;
    s.responder_ctx = NULL;
    s.pif_ram       = NULL;
    s.pad_btn_fn    = NULL;
    s.pad_btn_ctx   = NULL;
    s.pad_stick_fn  = NULL;
    s.pad_stick_ctx = NULL;
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int ijim_si_ckpt_load(ijim_si_state_t *st, const void *buf, size_t len)
{
    if (!st || !buf || len != sizeof(ijim_si_state_t)) return -1;
    ijim_mem_t              *mem           = st->mem;
    ijim_mq                 *done_mq       = st->done_mq;
    ijim_si_pad_responder_t  responder     = st->responder;
    void                    *responder_ctx = st->responder_ctx;
    uint8_t                 *pif_ram       = st->pif_ram;
    ijim_si_pad_buttons_fn   pad_btn_fn    = st->pad_btn_fn;
    void                    *pad_btn_ctx   = st->pad_btn_ctx;
    ijim_si_pad_stick_fn     pad_stick_fn  = st->pad_stick_fn;
    void                    *pad_stick_ctx = st->pad_stick_ctx;
    memcpy(st, buf, sizeof(*st));
    st->mem           = mem;
    st->done_mq       = done_mq;
    st->responder     = responder;
    st->responder_ctx = responder_ctx;
    st->pif_ram       = pif_ram;
    st->pad_btn_fn    = pad_btn_fn;
    st->pad_btn_ctx   = pad_btn_ctx;
    st->pad_stick_fn  = pad_stick_fn;
    st->pad_stick_ctx = pad_stick_ctx;
    return 0;
}
