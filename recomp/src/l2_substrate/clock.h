/* ijim_v2 — L2 simulated clock (SIMULATED-CLOCK LAW).
 *
 * The ONLY source of guest-visible time. It advances exclusively by explicit
 * tick injection from the scheduler / leg driver. It NEVER reads host wall
 * clock (no time-of-day or host-monotonic reads). VI cadence and console
 * seconds are DERIVED from ticks:
 *     vi_frame        = tick / TICKS_PER_VI_FRAME
 *     console_seconds = vi_frame / 60
 * This is what makes v2 runs tick-deterministic and comparable against Ares
 * state captures (the reason we keep a bespoke clock instead of upstream's
 * host-timer-driven timing — see docs/LAYERING.md).
 */
#ifndef IJIM_V2_CLOCK_H
#define IJIM_V2_CLOCK_H

#include <stdint.h>

/* Simulated model constant: ticks per VI frame. Chosen as a round number so the
 * VI cadence is exact under integer division; the absolute value is a substrate
 * knob of the simulation, not a host-time reading. */
#define IJIM_TICKS_PER_VI_FRAME 1000u

/* Nominal console frame rate used only to derive seconds from VI frames. */
#define IJIM_CONSOLE_HZ 60.0

typedef struct {
    uint64_t tick;
} ijim_clock_t;

void     ijim_clock_init(ijim_clock_t *c);
void     ijim_clock_advance(ijim_clock_t *c, uint64_t ticks);
uint64_t ijim_clock_now(const ijim_clock_t *c);

/* VI cadence derived from ticks (never host time). */
uint64_t ijim_vi_frame(const ijim_clock_t *c);
double   ijim_console_seconds(const ijim_clock_t *c);

#endif /* IJIM_V2_CLOCK_H */
