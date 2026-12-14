/* ijim_v2 — [analogStickPathSTIK593] HOST->N64 analog stick mapping law.
 *
 * Header-only (static inline) so BOTH the interactive front-end
 * (front_end/play566_interact.c) and the ctest leaf
 * (tests/test_si_padstick.c) compile the SAME law — no drift between what we
 * ship and what we certify.
 *
 * WIRE TARGET (si.h [analogStickPathSTIK593] contract, receipts in
 * docs/analogStickPathSTIK593_impl_2026-11-30.md SK-A):
 *   stick X: s8, POSITIVE = RIGHT   (ares gamepad.cpp:409 read(): byte(1)=s8(+ax))
 *   stick Y: s8, POSITIVE = FORWARD (up-stick travel). CORRECTED 2026-12-09
 *            [kbdSplitYFlip]: ares gamepad.cpp:408 byte(0)=s8(-ay) and ares'
 *            Y-Axis is SDL down-positive (same convention as LEFTY), so an
 *            up-push (ay<0) lands POSITIVE on the wire. The earlier
 *            "Y-Axis up-positive => wire Y down+" receipt was inverted.
 *            Empirical confirmation: stick_dir_test/FINDINGS3.md (SD3) —
 *            wire_y=-84 held turns Indy 180° to face/walk TOWARD camera
 *            (backward); positive wire_y is the guest's forward.
 *   matched-corpus sign pin: pad_held_buttons_getter @0x41001e34 maps
 *   x>0.45->RIGHT, y>0.45->DOWN on the /128.0f float of the SAME bytes.
 *
 * DEVICE ENVELOPE (ares gamepad.cpp:374-401, READ-ONLY reference): the N64
 * stick gate is OCTAGONAL — cardinal max 85, diagonal max 69 per axis
 * (vertices (+-85,0),(0,+-85),(+-69,+-69)); ares' inner axial deadzone is
 * 7 units (~8.2% of 85). We reproduce the GATE exactly and the DEADZONE
 * ratio as a tunable; the response between deadzone and gate is LINEAR
 * (host-feel decision — the guest re-normalises /128 and applies its own
 * 0.45 direction threshold, so the curve shape in between is not a
 * device-law surface; documented in the lane doc SK-C).
 *
 * SDL SIGN SYMMETRY: LEFTX is right-positive (matches wire X, no inversion)
 * but LEFTY is DOWN-positive while wire Y is FORWARD/up-positive — exactly
 * ares' byte(0)=s8(-ay). Y IS therefore negated below [kbdSplitYFlip];
 * the former "no inversion on purpose" receipt was the SD3-proven defect
 * (frontend W walked backward). Unconditional correction, no env gate:
 * the guest law is empirical, not a preference. Timeline sources
 * (pad_trigger.c axis law wy=-ay on declared Ares-axis units) already
 * obey this and are NOT touched.
 */
#ifndef IJIM_STICK_MAP_H
#define IJIM_STICK_MAP_H

#include <math.h>
#include <stdint.h>

/* N64 octagonal gate constants (ares gamepad.cpp:374-375). */
#define IJIM_STICK_CARDINAL_MAX 85.0
#define IJIM_STICK_DIAGONAL_MAX 69.0
/* ares inner deadzone 7 over cardinal 85 (gamepad.cpp:376) — our default
 * deadzone expressed as a FRACTION of full host axis travel. */
#define IJIM_STICK_DZ_DEFAULT   (7.0 / 85.0)

/* Declared synthetic keyboard-fallback magnitude (s8 wire units): 85 =
 * FULL cardinal deflection (N64 gate IJIM_STICK_CARDINAL_MAX), so a held
 * WASD key runs at full sprint (owner directive 2026-12-11; was 64 ~50%
 * walk). Clears the guest's own 0.45*128=57.6 direction threshold
 * (pad_held_buttons_getter) by a wide margin. Diagonals sum per-axis
 * (85,85); the guest normalizes locomotion vectors. LABELLED SYNTHETIC
 * INPUT — same declared class as the [trigPipelineT186] timeline triggers. */
#define IJIM_STICK_KBD_MAG 85

/* Map one host axis through the axial deadzone and rescale to [0..1].
 * v in [-1,1]; dz in [0,0.9] (caller clamps). Returns [-1,1]. */
static inline double ijim_stick_dz_axis(double v, double dz)
{
    double a = fabs(v);
    if (a <= dz) return 0.0;
    if (a > 1.0) a = 1.0;
    double r = (a - dz) / (1.0 - dz);
    return (v < 0.0) ? -r : r;
}

/* Full host->wire mapping. hx/hy: host axes in [-1,1] with SDL convention
 * (x right+, y down+). dz: axial deadzone fraction (see DZ_DEFAULT).
 * Outputs the N64 wire bytes (x right+, y FORWARD+) inside the octagonal
 * gate [kbdSplitYFlip: Y negated at output = ares byte(0)=s8(-ay)]. */
static inline void ijim_stick_map(double hx, double hy, double dz,
                                 int8_t *x_out, int8_t *y_out)
{
    const double ax = ijim_stick_dz_axis(hx, dz);
    const double ay = ijim_stick_dz_axis(hy, dz);

    /* device units at full travel = cardinal max */
    double X = ax * IJIM_STICK_CARDINAL_MAX;
    double Y = ay * IJIM_STICK_CARDINAL_MAX;

    /* Octagonal gate. In the dominant 45-degree sector the boundary edge
     * runs between (85,0) and (69,69): 69*max + 16*min = 69*85 = 5865.
     * (69,69) check: 69*69+16*69 = 69*85 = 5865 EXACT; (85,0) check:
     * 69*85+0 = 5865 EXACT.) Scale the ray to the nearer boundary.
     * Equivalent to ares applyGateBoundaries()+clampAxisToNearestBoundary
     * for this octagon, written independently. */
    const double mx = fabs(X), my = fabs(Y);
    const double hi = (mx > my) ? mx : my;
    const double lo = (mx > my) ? my : mx;
    const double denom = 69.0 * hi + 16.0 * lo;
    if (denom > 5865.0) {
        const double t = 5865.0 / denom;
        X *= t;
        Y *= t;
    }
    /* final cardinal clamp (ares :400-401) — belt-and-braces after rounding */
    if (X >  IJIM_STICK_CARDINAL_MAX) X =  IJIM_STICK_CARDINAL_MAX;
    if (X < -IJIM_STICK_CARDINAL_MAX) X = -IJIM_STICK_CARDINAL_MAX;
    if (Y >  IJIM_STICK_CARDINAL_MAX) Y =  IJIM_STICK_CARDINAL_MAX;
    if (Y < -IJIM_STICK_CARDINAL_MAX) Y = -IJIM_STICK_CARDINAL_MAX;

    *x_out = (int8_t)lround(X);
    *y_out = (int8_t)lround(-Y);   /* [kbdSplitYFlip] wire Y = -host ay (ares :408) */
}

#endif /* IJIM_STICK_MAP_H */
