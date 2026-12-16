/* ijim_v2 app — [trigPipelineT186] DECLARED SYNTHETIC INPUT TRIGGER timeline.
 *                 [analogPadGrammarAPG892] adds DECLARED ANALOG stick columns.
 *
 * OWNER-SANCTIONED EXEMPTED FAMILY (dispatch 2026-11-23): labeled synthetic
 * button triggers and declared stick displacements are explicitly exempted
 * under organic-first law; every event emitted by this module is a DECLARED
 * data artifact {start_tick,end_tick,buttons_bitmask[,stick_src_x,stick_src_y]}
 * loaded verbatim from an operator-supplied FILE. This module authors NO game
 * logic: it answers two mechanical questions — "which declared spans cover
 * guest tick T" and "what declared deflection do they carry" — for the
 * device-model query seams installed by main.c (l2 si.c si_pad_channel_answer
 * is the sole consumer of both results). It also authors NO transport: the
 * analog path into the pad sample already exists as the SI seam
 * [analogStickPathSTIK593]; this lane only feeds it from the file.
 *
 * TIMELINE GRAMMAR v2 (one event per line; '#' starts a comment; blank ok).
 * Fields are WHITESPACE-separated; every numeric field is BASE-0, so a leading
 * '0' means OCTAL and '0x' means HEX (same law as v1 — no exceptions):
 *
 *     START_TICK  END_TICK  BUTTONS  [@SRC_X,SRC_Y]  [free-form label...]
 *
 *   - START/END: base-0 integers, guest ticks; window is HALF-OPEN [START,END),
 *                END > START strictly. Unchanged from v1.
 *   - BUTTONS:   base-0 u16 libultra OSContPad.button mask (os_cont.h CONT_*:
 *                A=0x8000 B=0x4000 Z=0x2000 START=0x1000 U/D/L/R=0x0800..0x0100,
 *                low byte = C-buttons + R(0x20=L,0x10=R)). Unchanged from v1.
 *   - @SRC_X,SRC_Y  OPTIONAL ANALOG SPEC (the grammar-v2 addition). ONE
 *                whitespace-free field introduced by the RESERVED sigil '@':
 *                  * DOMAIN AND ORIENTATION ARE THE REFERENCE EMULATOR'S OWN
 *                    INPUT-NODE DOMAIN, i.e. exactly what
 *                    gold lp2_lane .input scripts write and what ares' Gamepad::
 *                    read() consumes: s16 axis counts in [-32767,+32767] with
 *                    X POSITIVE = RIGHT and Y POSITIVE = UP. Declaring gold
 *                    numbers VERBATIM reproduces gold bytes; the Y negation
 *                    that turns an up-positive node count into the si.h
 *                    down-positive wire byte happens inside the mapping law
 *                    below, exactly where ares performs it. There is no other
 *                    sign flip anywhere on this path.
 *                  * |axis| > PADTRIG_AXIS_SRC_MAX is LOUD-refused (never
 *                    clamped into acceptance).
 *                  * The spec is recognised ONLY when the first field after
 *                    BUTTONS begins with '@'. That character can begin no
 *                    legal v1 field (verified: zero '@' outside comments in
 *                    all 22 shipped drive timelines), so EVERY grammar-v1 row
 *                    keeps its exact v1 meaning — its trailing text stays the
 *                    free-form label — by CONSTRUCTION, not by luck. Once the
 *                    '@' arm is entered it is all-or-nothing: a malformed or
 *                    out-of-domain analog spec is LOUD-refused, never demoted
 *                    to a label.
 *   - Overlapping windows OR their button masks. Overlapping ANALOG spans sum
 *                in the DECLARED SOURCE domain (each axis saturating at
 *                +-PADTRIG_AXIS_SRC_MAX) and the summed deflection then goes
 *                through the device law ONCE, so the answer is always one
 *                physically reportable stick position. A lone declaration
 *                therefore reproduces its own mapped value bit-for-bit (that
 *                is what the pinned tables certify); opposing declarations
 *                cancel arithmetically, which is operator-authored behaviour,
 *                not invented behaviour. At most 64 events. END > START.
 *
 * MAPPING LAW (declared source pair -> N64 wire pair) lives in ONE function,
 * ijim_padtrig_axis_law(), and is a TRANSCRIPTION of the reference emulator's
 * own gamepad scaling — NOT a linear s16->s8 guess:
 *   ares/n64/controller/gamepad/gamepad.cpp:354,372-409 (Gamepad::read():
 *     cardinalMax=85 :372, diagonalMax=69 :373, innerDeadzone=7 :374,
 *     saturationRadius derived from those three :375 (= 100.69684917241085),
 *     operating range :379-380, deadzone+response curve :383-384, radial
 *     revise :386-390, octagonal gate :392-397, cardinal clamp :399-401,
 *     precision epsilon :403-405, packing byte(0)=s8(-ay)/byte(1)=s8(+ax)
 *     :408-409, wire order via comm():191-195)
 *   ares/ares/node/input/axis.hpp:8-10,12-21,23-29,31-48,50-53,55-57
 * Consequences that are MEASURED LAW, not defects: an |axis| below ~2581 reads
 * as CENTRE (the emulator's axial deadzone of 7 over the ±saturationRadius
 * operating range), full travel maps to +-85 cardinally and to (+-69,+-69) on
 * a true diagonal, and the Y sign is negated onto the wire by the same step
 * ares uses. The table is hand-pinned in tests/test_si_padtrigger_analog.c.
 *
 * INERTNESS LAW: if no file is supplied (no --pad-timeline argv, no
 * IJIM_PAD_TIMELINE env), nothing in this file is even called; the SI device
 * keeps its NULL input sources and answers today's literal idle constants.
 * A timeline that declares NO analog spec additionally leaves the SI STICK
 * seam NULL (ijim_padtrig_has_axis() returns 0), so reply bytes out[2]/out[3]
 * keep the historical centre constants {0x00,0x00} authored by si.c alone.
 * A PARSE ERROR is LOUD ([fre] SI-TRIG REFUSE on stderr) and disables the
 * trigger world entirely (never silently half-load choreography).
 */
#ifndef IJIM_V2_APP_PAD_TRIGGER_H
#define IJIM_V2_APP_PAD_TRIGGER_H

#include <stdint.h>

#define PADTRIG_MAX_EVENTS   512u

/* Declared ANALOG source domain: the reference emulator's s16 input-node count
 * range (ares axis.hpp:61-62 _minimum/_maximum band, written by the gold LP-2
 * scripted-input files as [-32767,+32767]). An |axis| above this is refused. */
#define PADTRIG_AXIS_SRC_MAX 32767

/* Device cardinal apex in WIRE units after the mapping law (ares
 * gamepad.cpp:372 cardinalMax = 85.0; diagonal vertex 69 per :373). */
#define PADTRIG_WIRE_CARDINAL_MAX 85
#define PADTRIG_WIRE_DIAGONAL_MAX 69
#define PADTRIG_WIRE_MAX          PADTRIG_WIRE_CARDINAL_MAX

/* Load+validate the timeline file. Returns #events (>=0) on success, or a
 * negative code with err[] filled with a human-readable refusal reason.
 * -1 missing/bad path, -2 unreadable file, -3 malformed content/refusal.
 * On ANY -3 the module holds ZERO events (the whole trigger world is off). */
int ijim_padtrig_load(const char *path, char *err, unsigned err_n);

/* OR of all declared masks whose half-open span covers `tick` (0 = none).
 * UNTOUCHED by grammar v2 — this is what makes zero-drift measurable. */
uint32_t ijim_padtrig_mask_at(uint64_t tick);

/* [analogPadGrammarAPG892] Deflection of every ANALOG span covering `tick`,
 * mapped through the device law and packed into the shape the existing SI seam
 * [analogStickPathSTIK593] demands (si.h): low byte = stick X (s8, +RIGHT),
 * high byte = stick Y (s8, +DOWN). 0x0000 == centred stick. NEVER called when
 * no analog spec was declared — main.c leaves the SI stick seam NULL then, so
 * the historical centre constants stay authored by si.c alone. */
uint16_t ijim_padtrig_stick_at(uint64_t tick);

/* 1 iff at least one LOADED event carries an ANALOG spec; 0 if the loaded
 * timeline is digital-only (grammar v1 shape); -1 when REFUSED or never
 * loaded. main.c installs the SI stick source ONLY on a 1 return. */
int ijim_padtrig_has_axis(void);

/* THE MAPPING LAW as ONE pure function (declared node-domain pair -> wire
 * pair), shared by loader, query, and the pinned-table test. Transcribed from
 * ares/n64/controller/gamepad/gamepad.cpp:354-409 plus axis.hpp:8-57 (see the
 * header citation block above): operating range -> deadzone/response curve ->
 * radial saturation -> octagonal gate -> cardinal clamp -> precision epsilon,
 * then the emulator's own packing signs (+ax, -ay). Inputs outside
 * +-PADTRIG_AXIS_SRC_MAX are clamped to the domain edge FIRST (this entry
 * point is total; the PARSER refuses such declarations instead of clamping).
 * Certified rows include (+32767,0)->(+85,0), (-32767,0)->(-85,0),
 * (0,+32767)->(0,-85), (+32767,+32767)->(+69,-69), (+1,0)->(0,0) [deadzone]. */
void ijim_padtrig_axis_law(int src_x, int src_y, int *wire_x, int *wire_y);

/* Accessors for the DECLARED-EVENTS receipt banner (indices < load count). */
unsigned ijim_padtrig_count(void);
void ijim_padtrig_get(unsigned i, uint64_t *start, uint64_t *end,
                      uint32_t *buttons, const char **label);

/* Receipt accessors for the ANALOG half of event `i`. *has == 0 means the row
 * is digital-only (all other outputs zeroed); has == 1 fills both the declared
 * SOURCE pair (as written in the file, emulator node orientation) and the
 * WIRE pair after the mapping law. Out-of-range index => has == 0, everything
 * zeroed. Never mutates state. */
void ijim_padtrig_get_axis(unsigned i, int *has, int *src_x, int *src_y,
                           int *wire_x, int *wire_y);

/* Index of the declared event whose BUTTONS equals `buttons16` exactly, or -1.
 * Used by the consumer-store signature witness (main.c PAD-SIG-W): a guest
 * store carrying EXACTLY a declared mask is attributed to that artifact.
 * Returns -1 whenever no timeline is loaded (signature arm is inert). */
int ijim_padtrig_event_of_mask(uint32_t buttons16);

#endif /* IJIM_V2_APP_PAD_TRIGGER_H */
