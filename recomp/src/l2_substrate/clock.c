/* ijim_v2 — L2 simulated clock implementation.
 *
 * Pure tick arithmetic. No host wall-clock API is referenced anywhere in this
 * file (enforced by gate G-CLOCK-PURE).
 */
#include "l2_substrate/clock.h"

void ijim_clock_init(ijim_clock_t *c) {
    if (c) c->tick = 0;
}

void ijim_clock_advance(ijim_clock_t *c, uint64_t ticks) {
    if (c) c->tick += ticks;
}

uint64_t ijim_clock_now(const ijim_clock_t *c) {
    return c ? c->tick : 0;
}

uint64_t ijim_vi_frame(const ijim_clock_t *c) {
    if (!c) return 0;
    return c->tick / IJIM_TICKS_PER_VI_FRAME;
}

double ijim_console_seconds(const ijim_clock_t *c) {
    /* console_s = vi_frame / 60  (SIMULATED-CLOCK LAW: derived from ticks). */
    return (double)ijim_vi_frame(c) / IJIM_CONSOLE_HZ;
}
