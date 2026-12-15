/* ijim_v2 — [gamepadWsiParityCureGWPC825] HOST-INPUT MERGE LAW (buttons+stick).
 *
 * Header-only (static inline) so BOTH interactive front-end input paths
 * (front_end/play566_interact.c: the SDL-window path AND the direct-VK WSI
 * path) and the ctest leaf (tests/test_gamepad_wsi_merge_gwpc825.c) compile
 * the SAME law — no drift between what we ship and what we certify. Same
 * discipline as ijim_stick_map.h (STIK593).
 *
 * WHY THIS EXISTS (owner defect 2026-12-04: "why are the sticks not wired"
 * after playing rot-twenty on the dzn direct-VK play path): sample_input()
 * has two branches. The SDL-window branch (g_direct_vk==0) already merges the
 * gamepad over the keyboard. The direct-VK branch (g_direct_vk==1, auto-selected
 * on this host: VK_DRIVER_FILES contains 'dzn' + a real DISPLAY) called ONLY
 * ijim_rdp_be_wsi_poll_pad() — an Xlib XQueryKeymap keyboard poll — so a
 * PHYSICAL GAMEPAD WAS NEVER READ there: buttons AND sticks dead for pad users.
 * This header factors the merge precedence out so the direct-VK branch can run
 * the SAME law over a live SDL gamecontroller pumped alongside the Xlib poll.
 *
 * PRECEDENCE LAW (unchanged from the proven SDL path — this is a RESTATEMENT,
 * not a new policy):
 *   BUTTONS: keyboard CONT_* bits  OR  gamepad CONT_* bits.  Both contribute;
 *            a pad press and a key press both light the same CONT_* bit.
 *   STICK:   declared DEMO override  >  live gamepad axes (ijim_stick_map)
 *            >  keyboard-simulated stick (SDL numpad / Xlib +/-64)  > centre.
 *            A BOUND gamepad's stick ALWAYS beats the keyboard-sim stick
 *            (pad > keyboard-fallback). Hot-plug law: have_pad==0 (pad removed)
 *            returns the keyboard/idle path, so the stick never freezes on a
 *            stale pad value.
 *
 * The struct carries ALREADY-MAPPED inputs: the keyboard->CONT_* mapping and
 * the SDL-button->CONT_* mapping live in the front-end (they are input-source
 * specific); this cell owns only the COMBINE + PRECEDENCE, which is what both
 * paths must agree on. */
#ifndef IJIM_PAD_MERGE_H
#define IJIM_PAD_MERGE_H

#include <stdint.h>
#include "ijim_stick_map.h"   /* [analogStickPathSTIK593] host->wire stick law */

typedef struct {
    uint16_t kbd_btn;           /* keyboard-derived CONT_* button mask         */
    int8_t   kbd_sx, kbd_sy;   /* keyboard-simulated stick (wire s8 pair)     */
    int      have_pad;           /* 1 = a physical gamecontroller is bound      */
    uint16_t pad_btn;            /* gamepad CONT_* button mask (already mapped) */
    double   pad_hx, pad_hy;    /* gamepad host axes [-1,1], SDL convention    */
    int      stick_demo;         /* 1 = declared synthetic demo override        */
    int8_t   demo_x, demo_y;    /* demo wire displacement (s8)                 */
    double   dz;                /* axial deadzone fraction (arm-time env)      */
} ijim_pad_src_t;

/* Combine + precedence. btn_out = kbd|pad; stick per the DEMO>pad>kbd law. */
static inline void ijim_pad_merge(const ijim_pad_src_t *s,
                                 uint16_t *btn_out,
                                 int8_t *sx_out, int8_t *sy_out)
{
    *btn_out = (uint16_t)(s->kbd_btn | (s->have_pad ? s->pad_btn : 0u));
    if (s->stick_demo) {
        *sx_out = s->demo_x;
        *sy_out = s->demo_y;
    } else if (s->have_pad) {
        int8_t px = 0, py = 0;
        ijim_stick_map(s->pad_hx, s->pad_hy, s->dz, &px, &py);
        if (px != 0 || py != 0) {
            *sx_out = px;
            *sy_out = py;
        } else {
            /* Gamepad stick is centered in deadzone: allow keyboard stick. */
            *sx_out = s->kbd_sx;
            *sy_out = s->kbd_sy;
        }
    } else {
        *sx_out = s->kbd_sx;
        *sy_out = s->kbd_sy;
    }
}

#endif /* IJIM_PAD_MERGE_H */
