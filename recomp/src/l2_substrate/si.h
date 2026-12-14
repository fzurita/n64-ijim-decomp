/* ijim_v2 — L2 SI (Serial Interface / Joybus) — controller state machine
 * WITHOUT invented input payloads.
 *
 * What is modeled: the SI transfer state machine (idle -> dma-active ->
 * complete), RDRAM-side address resolution through the single translation
 * chokepoint ijim_mem_translate(), tick-derived transfer completion
 * (SIMULATED-CLOCK LAW), and IJIM_OS_EVENT_SI delivery.
 *
 * ZERO-FABRICATION BOUNDARY (docs/LAYERING.md): NO pad/controller payload is
 * EVER invented in src/. Pad-side bytes enter the model ONLY through an
 * explicitly injected responder (ijim_si_set_pad_responder). With no
 * responder attached:
 *   - PAD -> RDRAM (controller read): the transfer completes with
 *     pad_present == 0 and ZERO bytes written to RDRAM. The event still
 *     posts (the bus transaction happened); the payload is honestly absent
 *     rather than fabricated. TODO(SI-pif-block): the real PIF answer/checksum
 *     block structure is not modeled.
 *   - RDRAM -> PAD (Controller Pak write): REFUSED (-4) — the guest's real
 *     bytes would be read from RDRAM but there is nowhere honest to deliver
 *     them.
 * Any stimulus used in tests is SYNTHETIC TEST INSTRUMENTATION declared in
 * the test file itself (never a src/ default).
 *
 * Named unknowns (TODO markers per the tlb.c:44/:62 R1b discipline):
 *   - TODO(SI-joybus-timing): real joybus is ~2.4 Mbps with per-command
 *     microframe structure; IJIM_SI_* constants below are deterministic
 *     shape placeholders, not measured cycle counts.
 *   - TODO(SI-pif-boot): the PIF boot ROM / channel-3 boot phase is out of
 *     scope here.
 *   - TODO(SI-multi-channel): the 3 joybus channels (pad/pak/flashram) are
 *     not distinguished; one logical pad.
 */
#ifndef IJIM_V2_SI_H
#define IJIM_V2_SI_H

#include <stddef.h>
#include <stdint.h>
#include "l2_substrate/mem.h"
#include "l2_substrate/mesgq.h"

/* Substrate timing placeholders — see TODO(SI-joybus-timing). */
#define IJIM_SI_DMA_BASE_TICKS     8u
#define IJIM_SI_DMA_BYTES_PER_TICK 1u

/* Largest joybus block this model stages (joybus payloads are 16/32/64-byte
 * blocks; 4096 is a generous cap, larger requests are refused). */
#define IJIM_SI_STAGE_MAX 4096u

typedef enum {
    IJIM_SI_IDLE = 0,
    IJIM_SI_DMA_ACTIVE = 1    /* transfer registered, awaiting completion tick */
} ijim_si_phase_t;

/* Pad transfer direction. */
#define IJIM_SI_PAD_READ  0   /* pad -> RDRAM  (controller read)  */
#define IJIM_SI_PAD_WRITE 1   /* RDRAM -> pad  (Controller Pak write) */

/* Pad-side responder — the ONLY path by which pad bytes ever enter this
 * model (see header zero-fabrication boundary).
 *  - PAD_READ: responder fills to_dram[0..len); returns 0 on an answer,
 *    nonzero = no answer (pad_present stays 0, nothing written).
 *  - PAD_WRITE: from_dram carries the guest's real bytes read from RDRAM;
 *    responder returns 0 if accepted. */
typedef int (*ijim_si_pad_responder_t)(void *ctx, int dir,
                                      const uint8_t *from_dram,
                                      uint8_t *to_dram, uint32_t len);

/* ---- [trigPipelineT186] Declared synthetic button-trigger seam ------------
 * Contract: fn(ctx, channel, now_tick) returns a libultra OSContPad.button mask
 * (os_cont.h CONT_* bits — A=0x8000 B=0x4000 Z=0x2000 START=0x1000, d-pad
 * U/D/L/R=0x0800/0x0400/0x0200/0x0100; C-buttons+R+L in the low byte). The
 * device maps it out[0]=mask>>8, out[1]=mask&0xFF, mirroring ares
 * gamepad.cpp comm():190-195 (n32 >>24..>>0 with read() bit layout :354-433),
 * so matched-corpus osContGetReadData (@0x4003BDEC, rom_build
 * .../contreaddata/osContGetReadData.c) copies the reply word UNMODIFIED into
 * OSContPad.button. Sticks stay centre-declared (out[2]=out[3]=0): this seam
 * carries buttons ONLY. Passing NULL (the default when no timeline file is
 * supplied) restores the exact historical all-idle constants. Timing model is
 * untouched: estimateTiming keys on device PRESENCE only, never on content. */
typedef uint32_t (*ijim_si_pad_buttons_fn)(void *ctx, uint32_t channel,
                                           uint64_t now_tick);

/* ---- [analogStickPathSTIK593] Declared analog stick displacement seam -----
 * Sibling of the button seam (orthogonal install: a timeline may own buttons
 * while the interactive front-end owns sticks). Contract: fn(ctx, channel,
 * now_tick) returns the stick displacement PACKED as u16:
 *     low  byte = stick X (s8, POSITIVE = RIGHT)
 *     high byte = stick Y (s8, POSITIVE = DOWN)
 * WIRE LAW (derived, lane doc SK-A): the joybus READ_DATA reply is the n32 of
 * ares gamepad.cpp read() emitted MSB-first via comm():188-193
 * (output[i]=data>>(24-8i)), so out[2]=data.byte(1)=s8(+ax) and
 * out[3]=data.byte(0)=s8(-ay) — i.e. X right-positive, Y down-positive
 * (ares' Y-Axis node is up-positive; the device negates it onto the wire).
 * Matched-corpus confirmation: __OSContReadFormat (rom_build
 * .../contreaddata/osContGetReadData.c) reads the same 4 bytes as
 * {u16 button BE, s8 stick_x, s8 stick_y}; the game's own consumers
 * pad_analog_x_raw_float @0x41001f74 / pad_analog_y_raw_float @0x41001fd4
 * divide the s8 by 128.0f, and pad_buttons_with_stick_read @0x41001e34 maps
 * x>0.45→RIGHT / y>0.45→DOWN, pinning both signs. Legal magnitude envelope:
 * the N64 octagonal stick gate, cardinal 85 / diagonal 69-per-axis (ares
 * gamepad.cpp:374-401); the SEAM trusts the installed source to honour it
 * (front_end/ijim_stick_map.h enforces it host-side).
 * DEFAULT INERTNESS: fn==NULL (every default boot, every pinned leg, every
 * timeline-only run) => out[2]=out[3]=0x00, the exact historical centre
 * constants — byte-identical to the pre-stick-seam world by construction.
 * Guest values EMERGE from device state via this query only; nothing here ever
 * pokes guest memory, and no displacement is authored that the source did not
 * report. Timing model untouched: estimateTiming keys on device PRESENCE. */
typedef uint16_t (*ijim_si_pad_stick_fn)(void *ctx, uint32_t channel,
                                          uint64_t now_tick);

typedef struct {
    ijim_mem_t *mem;              /* RDRAM instance (set at init) */
    ijim_si_phase_t phase;
    uint32_t dram_paddr;          /* RDRAM-side window base, PHYSICAL (chokepoint) */
    uint32_t len;
    uint64_t complete_tick;       /* tick-derived */
    int      dir;                 /* IJIM_SI_PAD_READ / IJIM_SI_PAD_WRITE */
    int      pad_present;         /* last transfer got real pad bytes (0 = honest absence) */
    ijim_mq *done_mq;
    ijim_si_pad_responder_t responder;
    void     *responder_ctx;
    /* ---- [dp125] PIF ROMDMA (SI_PIF_ADDRESS_READ64B / WRITE64B arms).
     * ares n64/si/io.cpp:78-86,96-103 arm {dmaBusy=1,dmaState,pchState} and
     * queue the BODY n64/si/dma.cpp dmaRead()/dmaWrite() ->
     * n64/pif/io.cpp:30-45 (64B move between the PIF RAM command block and
     * RDRAM) then {dmaBusy=0,pchState=0,dmaState=0,interrupt=1,
     * mi.raise(SI)}. The latches stay devwin's (register truth); the MOVE +
     * completion counter live here, exactly like pi.c owns the cart DMA.
     * pif_active is ONE at a time (ares queueInsert SI_DMA serializes ioBusy
     * arms at the device; busy here refuses a second arm loudly). */
    int      pif_active;
    int      pif_dir;             /* IJIM_SI_PAD_READ = PIF->RDRAM (64B rd)   */
    uint32_t pif_dram_pa;         /* RDRAM-side base, PHYSICAL (chokepoint)   */
    uint32_t pif_ram_off;         /* masked PIF RAM offset (>=0x7BC law-checked) */
    uint64_t pif_complete_tick;   /* tick-derived (see si_pif_delay_ticks)    */
    uint64_t pif_completions;     /* monotone; MI_SI edge consumes (main.c)   */
    uint8_t *pif_ram;             /* devwin PF.ram view (bound, never owned)  */
    /* ---- [eep129] cartridge serial EEPROM device (ares n64/cartridge/
     * joybus.cpp:3-49 law). eep_size==0 = device ABSENT = every existing
     * honest-echo path byte-identical (zero-fabrication default). When a
     * cart device is ATTACHED (main.c wires it from the cart, never from
     * ROM contents): status/read/write serial arms answer from device state;
     * cells are save MEDIA whose fresh-device default is zero fill (ares mn
     * Memory::allocate fill-0; the save file, when present, is USER data). */
    uint32_t eep_size;                    /* 0 absent | 512 (4Kbit) | 2048 (16Kbit) */
    uint8_t  eep_cells[2048];             /* NVRAM cells (device-owned)             */
    uint64_t eep_busy_until;              /* tick domain; write cycle ~6ms          */
    /* ---- [persistedCartInitQA478] capture-derived INITIAL-CONTENT seam +
     * repair-storm ledger.  OBSERVATION ONLY: no counter below feeds any
     * control path, no timing constant is touched, and the guest-visible
     * device law (ares n64/cartridge/joybus.cpp:3-49) is unchanged.
     * eep_init_source records HOW the cells were seeded at composition time:
     *   0 = zero-fill (the [eep129] fresh-device default; today's world)
     *   1 = loaded verbatim from an operator-declared CAPTURE file
     *       (ijim_si_eep_init_from_file; bytes are reference-emulator
     *        persistence, never authored here — see lane doc).
     * The write-arm counters answer the ONE question this seam exists for:
     * does the guest's osEepromLongWrite repair storm (batteryTruthBE470:
     * PARK 22,128,463 -> FIN 94,204,385 on empty NVRAM) still happen when
     * the cart already holds a valid save?  eep_ledger_every == 0 keeps the
     * ledger SILENT (default); >0 emits one aggregate [eep478] LEDGER row
     * to STDERR every <every> SIMULATED ticks (SIMULATED-CLOCK law: the
     * cadence is tick-derived, never host wall-clock), so a frontier death
     * cannot swallow the census the way it swallowed LO's done-print.     */
    uint32_t eep_init_source;             /* 0 zero-fill | 1 capture file  */
    uint64_t eep_status_arms;             /* status cmd (0x00/0xFF,1,3)    */
    uint64_t eep_read_arms;               /* read  cmd (0x04) served       */
    uint64_t eep_write_arms;              /* write cmd (0x05) seen         */
    uint64_t eep_write_accepted;          /* writes actually stored         */
    uint64_t eep_write_busy_refused;      /* writes dropped while busy     */
    uint64_t eep_bytes_written;           /* cumulative bytes stored       */
    uint64_t eep_first_write_tick;        /* tick of first accepted write  */
    uint64_t eep_last_write_tick;         /* tick of last accepted write   */
    uint64_t eep_ledger_every;            /* 0 = ledger OFF (default)     */
    uint64_t eep_ledger_next;             /* next ledger print tick       */
    /* ---- [contPortModel] N64 controller-channel device (joybus ch 0..3).
     * OWNER-SANCTIONED DEVICE MODEL 2026-11-23: a standard N64 gamepad is
     * PRESENT in controller port 1 (= joybus channel 0); ports 2-4 are EMPTY.
     * mask bit i set == a device occupies port i+1.  mask==0 reproduces the
     * pre-model honest-absence world exactly (every ch<4 command then takes
     * the ares pif/hle.cpp:170 no-device arm).  Device identity ONLY: absent a
     * declared input source (trigPipelineT186 seam below) every reply is the
     * all-idle/centred-stick shape (si_pad_channel_answer law). */
    uint32_t pad_present_mask;            /* bit0=port1 ... bit3=port4            */
    uint64_t pad_tx_answered;             /* ch<4 cmds answered with pad bytes    */
    uint64_t pad_tx_nodevice;             /* ch<4 cmds marked 0x80|recv (empty)   */
    uint64_t pad_tx_unhandled;            /* ch<4 cmds no arm matched (LOUD)      */
    /* ---- [trigPipelineT186] DECLARED SYNTHETIC TRIGGER SOURCE -------------
     * Owner-sanctioned exempted family (dispatch 2026-11-23): labeled synthetic
     * button triggers supplied by the HARNESS (src/app/pad_trigger.c parses the
     * timeline file; every press is a declared {tick,buttons} artifact). This
     * query + the wire mapping in si_pad_channel_answer are the ONLY cells into
     * which press state is ever authored. fn==NULL (default; no timeline file)
     * => answers carry EXACTLY the historical idle constants (byte-inert). */
    ijim_si_pad_buttons_fn pad_btn_fn;    /* NULL = today's literal idle path     */
    void     *pad_btn_ctx;
    /* ---- [analogStickPathSTIK593] DECLARED analog stick displacement seam ----
     * Sibling of the button seam above; orthogonal ownership (a timeline may own
     * buttons while the interactive front-end owns sticks). fn==NULL (every
     * default boot / pinned leg) => out[2]/out[3] answer EXACTLY the historical
     * centre constants 0x00,0x00 — byte-inert by construction. See si.h
     * contract below for the wire encoding law. */
    ijim_si_pad_stick_fn pad_stick_fn;    /* NULL = centre-declared (law)       */
    void     *pad_stick_ctx;
    /* Observation-only witness record of the LAST ch0 button-read answer
     * (harness stderr banner via ijim_si_pad_last_read_reply). No guest cell,
     * register or timing surface reads these fields. */
    uint64_t  pad_btn_reply_seq;          /* monotone; one per answered read      */
    uint64_t  pad_btn_reply_tick;         /* answer tick (device domain)          */
    uint32_t  pad_btn_reply_off;          /* byte offset inside the 64B block     */
    uint32_t  pad_btn_reply_pa;           /* RDRAM PA the block rode back into    */
    uint8_t   pad_btn_reply[4];           /* {btn_hi, btn_lo, x, y} as answered   */
} ijim_si_state_t;

/* ---- [trigPipelineT186] Declared synthetic button-trigger seam ------------
 * Contract: fn(ctx, channel, now_tick) returns a libultra OSContPad.button mask
 * (os_cont.h CONT_* bits — A=0x8000 B=0x4000 Z=0x2000 START=0x1000, d-pad
 * U/D/L/R=0x0800/0x0400/0x0200/0x0100; C-buttons+R+L in the low byte). The
 * device maps it out[0]=mask>>8, out[1]=mask&0xFF, mirroring ares
 * gamepad.cpp comm():190-195 (n32 >>24..>>0 with read() bit layout :354-433),
 * so matched-corpus osContGetReadData (@0x4003BDEC, rom_build
 * .../contreaddata/osContGetReadData.c) copies the reply word UNMODIFIED into
 * OSContPad.button. Sticks stay centre-declared (out[2]=out[3]=0): this seam
 * carries buttons ONLY. Passing NULL (the default when no timeline file is
 * supplied) restores the exact historical all-idle constants. Timing model is
 * untouched: estimateTiming keys on device PRESENCE only, never on content. */
typedef uint32_t (*ijim_si_pad_buttons_fn)(void *ctx, uint32_t channel,
                                           uint64_t now_tick);
void ijim_si_set_pad_input_source(ijim_si_state_t *st,
                                  ijim_si_pad_buttons_fn fn, void *ctx);

/* [analogStickPathSTIK593] Install/remove the DECLARED analog stick source
 * (see the stick-seam contract above). Independent of the button seam: both
 * may be installed at once (interactive front-end) or neither (default boot).
 * Passing NULL restores the centre-declared constants out[2]=out[3]=0x00. */
void ijim_si_set_pad_stick_source(ijim_si_state_t *st,
                                   ijim_si_pad_stick_fn fn, void *ctx);

/* Observation-only witness getter: copies the last ch0 button-read answer
 * ({btn_hi,btn_lo,x,y}, answer tick, RDRAM PA and block offset). Returns the
 * monotone sequence counter (0 = none yet). Never mutates state. */
uint64_t ijim_si_pad_last_read_reply(const ijim_si_state_t *st,
                                     uint64_t *tick_out, uint32_t *pa_out,
                                     uint32_t *off_out, uint8_t bytes_out[4]);

void ijim_si_init(ijim_si_state_t *st, ijim_mem_t *mem);

/* Attach the ONLY sanctioned source of pad-side bytes (see header). Passing
 * NULL removes it (back to honest-absence behavior). */
void ijim_si_set_pad_responder(ijim_si_state_t *st,
                               ijim_si_pad_responder_t fn, void *ctx);

/* Start a joybus transfer. dram_vaddr resolves through the single
 * translation chokepoint. Returns 0 on success (transfer registered),
 * -1 bad args/busy, -2 address does not translate, -3 span beyond RDRAM,
 * -4 PAD_WRITE with no responder attached (refused, nothing fabricated). */
int ijim_si_raw_start_dma(ijim_si_state_t *st, int dir, uint32_t dram_vaddr,
                          uint32_t len, uint64_t now_tick, ijim_mq *done_mq);

/* Advance the state machine to now_tick; on completion performs the
 * pad-phase (responder, if any) and posts IJIM_OS_EVENT_SI.
 * Returns 1 if a transfer completed this call, else 0. */
int ijim_si_poll(ijim_si_state_t *st, uint64_t now_tick);

/* ---- [dp125] PIF ROMDMA (see struct comment for the cited law) ---------- */
#define IJIM_SI_PIF_DMA_BYTES 64u
/* Cycle->tick conversion constant (DECLARED substrate constant, PI-form law
 * per pi.h:45-47): IJIM_TICKS_PER_VI_FRAME=1000 @ 60Hz VI => 60,000 ticks/s;
 * ares core cycles 62.5e6/s => 1041.67 cycles/tick; rounded to 1042. */
#define IJIM_SI_PIF_CYCLES_PER_TICK 1042u

/* Bind devwin's 0x800 PIF RAM view (ijim_devwin_pif_ram_view()). The SI model
 * touches ONLY bytes 0x7BC..0x7FF (the command block); the <=0x7BF boot-ROM
 * region is UNPOSSSESSED and devwin refuses any arm whose masked 64B span
 * would touch it (DENY-MISSING-INPUT at arm time, BEFORE any latch changes). */
void ijim_si_bind_pif_ram(ijim_si_state_t *st, uint8_t *ram0x800);

/* ---- [eep129] cartridge serial EEPROM ----------------------------------
 * Attach a cart EEPROM device of size 512 (4Kbit, type word {0x00,0x80})
 * or 2048 (16Kbit, type word {0x00,0xC0}) bytes (ares joybus.cpp:13-27).
 * The command stream the guest packs into the PF.ram command block
 * (libultra __osEepPifRam at PIF-RAM last-64B window) is answered by the
 * device at READ-phase completion: status {0x00,size-type,0x00|0x80-busy}
 * (ares :9-28), read = cells[addr*8+i] (ares :30-36), write = store +
 * ~6ms busy (ares :38-49, 187'500*6 cycles "6ms"). Cells start as the
 * fresh-device zero fill; NOTHING else is ever invented (si.h boundary).
 * size other than {0,512,2048} is refused (-1); 0 detaches. */
/* [siPakLadderCR458 CLOCK-LAW FIX] The old value 360 converted 6 ms with a
 * SUPERSEDED 60,000-ticks/s VI law.  The live guest-visible counter runs at
 * 46,875,000 ticks/s, receipted twice over IN THE MATCHED CORPUS ITSELF:
 * libultra conteeplongwrite.c paces 12 ms as ((12000*((62500000*3/4)/15625))
 * /(1000000/15625)) = 562,500 ticks, and ijim_exec_cp0.h pins the guest boot
 * delay immediate 0x0165A0BC = 23,437,500 ticks = 500 ms -- both give
 * 46.875e6 ticks/s, and banked legs witness the timer firing ~563.6k ticks
 * later on the live counter (callerCadenceLO452 QLEDGER burst period).
 * Device law itself unchanged: ~6 ms internal write cycle per ares
 * n64/cartridge/joybus.cpp write arm ("queueInsert(EEPROM_Write,
 * 187'500*6); //6ms").  6 ms x 46.875 MHz = 281,250 ticks. */
#define IJIM_SI_EEP_WRITE_BUSY_TICKS 281250ull /* 6ms @ 46,875,000 ticks/s */
int ijim_si_attach_cart_eeprom(ijim_si_state_t *st, uint32_t size_bytes);

/* ---- [persistedCartInitQA478] capture-derived EEPROM initial content ----
 * Seed the ALREADY-ATTACHED cart NVRAM cells VERBATIM from an operator-
 * declared file.  This is Rung-2 PLUMBING ONLY: it moves bytes that a
 * reference emulator (Ares) already produced and byte-verified
 * (docs/batteryTruthBE470_impl_2026-11-27.md §2, md5 5497d2af...) into
 * the device's INITIAL STATE.  Nothing is authored, hex-edited, checksummed
 * or guessed; the file is opened read-only and never written back.
 *
 * HARD-REFUSAL LAW: the file must be EXACTLY the declared media size
 * (st->eep_size).  A short/long/unreadable/no-device case refuses with a
 * distinct named code and leaves the cells EXACTLY as they were (the
 * zero-fill default), so a mis-declared operand can never half-seed a leg.
 *   0   seeded (eep_init_source := 1)
 *  -1   bad args (NULL st/path/empty path, or no device attached)
 *  -2   cannot open file (ENOENT-class)
 *  -3   size mismatch (file size != declared eep_size)
 *  -4   short read (opened, but bytes could not be fully read)
 *  -5   seek/size query failed
 * Call BEFORE any guest joybus traffic (composition-root only). */
int ijim_si_eep_init_from_file(ijim_si_state_t *st, const char *path);

/* [saveEepromAndStatesUi] Read-only EEPROM cells accessor for host-side
 * write-back (interactive front-end only). Returns st->eep_cells and
 * *size_out = st->eep_size; NULL/0 when no device is attached. */
const uint8_t *ijim_si_eep_data(const ijim_si_state_t *st, uint32_t *size_out);

/* Arm/disarm the [eep478] aggregate ledger (0 = off).  Rows are STDERR
 * ONLY; stdout XNORM stays byte-inert.  Counters are ALWAYS live. */
void ijim_si_eep_set_ledger(ijim_si_state_t *st, uint64_t every_ticks);

/* Snapshot the ledger counters for a witness print (any argument optional). */
void ijim_si_eep_ledger_snapshot(const ijim_si_state_t *st,
                                 uint32_t *source_out,
                                 uint64_t *status_out, uint64_t *read_out,
                                 uint64_t *write_arms_out,
                                 uint64_t *write_accepted_out,
                                 uint64_t *write_busy_refused_out,
                                 uint64_t *bytes_out,
                                 uint64_t *first_tick_out,
                                 uint64_t *last_tick_out);

/* ---- [contPortModel] N64 controller-channel device ----------------------
 * Declare which controller ports are OCCUPIED. present_mask bit i == a
 * standard N64 gamepad sits in port i+1 (joybus channel i).  mask 0x1 =
 * "gamepad in port 1, ports 2-4 empty" = the owner-specified configuration.
 * Values with bits above 0x0F are refused (-1): there are only four ports.
 * Occupancy is DEVICE IDENTITY, not input content: every reply this device
 * gives is the all-idle/centred-stick shape (si_pad_channel_answer). */
int ijim_si_attach_pad(ijim_si_state_t *st, uint32_t present_mask);

/* Arm a 64B PIF ROMDMA. dram_vaddr resolves through the single translation
 * chokepoint; pif_masked_off must already be law-checked >=0x7BC by the
 * caller (devwin). dir: IJIM_SI_PAD_READ = PIF->RDRAM (READ64B),
 * IJIM_SI_PAD_WRITE = RDRAM->PIF (WRITE64B). Latency is tick-derived from
 * ares queueInsert delays: WRITE arm 4065*3 cycles (si/io.cpp:102, declared
 * literal); READ arm pif.estimateTiming()*3 cycles (si/io.cpp:83-84) with the
 * hle.cpp:195-240 command-block parser re-evaluated here over the MODELLED
 * PF.ram bytes and the never-present-controller branch (controllers[channel]
 * ->device == false always: this substrate attaches no pad to ROMDMA, the
 * same honest-absence law as the pad responder above).
 * Returns 0 on success, -1 bad args/busy, -2 addr no translate, -3 span. */
int ijim_si_pif_dma_start(ijim_si_state_t *st, int dir, uint32_t dram_vaddr,
                          uint32_t pif_masked_off, uint64_t now_tick);

/* Monotone PIF-DMA completion count (ares si/dma.cpp body executions). */
uint64_t ijim_si_pif_completions(const ijim_si_state_t *st);

/* Dev-only checkpoint serialization of SI/PIF/EEPROM state (preserves live
 * host pointers: mem, done_mq, responder, pif_ram, pad_btn_*, pad_stick_*). */
size_t ijim_si_ckpt_size(void);
int    ijim_si_ckpt_save(const ijim_si_state_t *st, void *buf, size_t cap);
int    ijim_si_ckpt_load(ijim_si_state_t *st, const void *buf, size_t len);

#endif /* IJIM_V2_SI_H */
