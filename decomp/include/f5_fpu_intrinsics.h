/*
 * f5_fpu_intrinsics.h -- the only inline asm allowed in Tier-1 matching C (AGENTS.md section K, exception K1-I).
 *
 * Why this exists: with stock gcc 2.95.x and the game's flags, plain sqrtf() always emits
 *     sqrt.s; c.eq.s; bc1t; jal sqrtf      (errno fallback; -fno-math-errno has no effect in 2.95.1)
 * Retail has 38 sqrt.s sites in matched functions and none of them has that fallback. In 13 of the 29
 * affected functions, adding -ffast-math alone breaks the match, so those TUs were not fast-math either.
 * The only stock-compiler route to a bare sqrt.s is therefore a one-instruction asm helper like the one
 * below, which was almost certainly in Factor 5's own math header. fabsf() as a builtin also emits abs.s,
 * but it schedules differently from retail in all 5 abs.s functions tested, while this asm form matches.
 * (Empirically verified against retail GCC 2.95.1 output.)
 *
 * Rules: do not add volatile, clobbers, extra constraints, register pinning or any other instruction.
 * Anything beyond these two helpers is still banned by section K (K1-K4).
 */
#ifndef F5_FPU_INTRINSICS_H
#define F5_FPU_INTRINSICS_H

#if defined(__mips__) || defined(_MIPS_SZPTR)
static __inline__ float sqrtf(float x) {
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static __inline__ float fabsf(float x) {
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
#else
extern float sqrtf(float x);
extern float fabsf(float x);
#endif

#endif /* F5_FPU_INTRINSICS_H */
