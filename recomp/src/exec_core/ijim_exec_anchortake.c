/* ijim_v2 — anchor take-hop POLICY KERNEL implementation. See header for law.
 * Pure logic: no globals, no I/O, no clock reads — exhaustively unit-testable
 * (tests/exec_core/test_ec_anchortake.c pins every row of every table below). */
#include "exec_core/ijim_exec_anchortake.h"

int ijim_atk_rcp_term_pending(uint32_t pending_ip)
{
    return (pending_ip & IJIM_ATK_IP2_BIT) ? 1 : 0;
}

int ijim_atk_gate_open(ijim_atk_gate_t g)
{
    /* Mirror of ijim_exec_cp0_interrupt_acceptable() (ijim_exec_cp0.c:414-423):
     * IM-gate first, then IE, then EXL/ERL exclusion. Deliberately IDENTICAL
     * operand order so a future divergence is a lint-visible accident.       */
    const uint32_t im = (g.status_reg >> 8) & 0xFFu;
    if (!(g.pending_ip & im))          return 0;
    if (!(g.status_reg & 0x1u))        return 0;   /* IE                      */
    if (g.status_reg & 0x2u)           return 0;   /* EXL                     */
    if (g.status_reg & 0x4u)           return 0;   /* ERL                     */
    return 1;
}

int ijim_atk_attempt_needed(ijim_atk_gate_t g, int owned, int slice_active,
                            int busy, int green_on)
{
    if (!green_on)      return 0;   /* frozen-tree host model owns long bodies  */
    if (busy)           return 0;   /* one nested delivery at a time            */
    if (!slice_active)  return 0;   /* boot walk / helper charge sites excluded */
    if (!owned)         return 0;   /* rs4 OWNERSHIP-MATCH LAW (main.c [rs4])   */
    if (!ijim_atk_rcp_term_pending(g.pending_ip)) return 0;  /* lane scope     */
    return ijim_atk_gate_open(g);
}

/* [cw287] EXPLOSION-CONTROL SEAM GATE: an anchor may RECEIVE a take only where
 * the corpus was demand-census-expanded (candidate law #1): the PC must be a
 * registered extract-present seam head from the compile-time table (sorted,
 * unique by generator construction — gen_seamlaw.py asserts registry membership
 * fail-closed). Outside the table the probe behaves exactly as pre-law: today's
 * between-bodies seams keep sole sampling authority at those positions.       */
int ijim_atk_seam_present(const uint32_t *seams, unsigned n, uint32_t pc)
{
    unsigned lo = 0u, hi = n;
    while (lo < hi) {                        /* binary search sorted-unique table */
        const unsigned mid = lo + (hi - lo) / 2u;
        if (seams[mid] == pc) return 1;
        if (seams[mid] < pc) lo = mid + 1u; else hi = mid;
    }
    return 0;
}

/* Full staged-attempt predicate: attempt-needed AND seam-admitted. The single
 * conjunction the composition-root glue consults at every region-entry anchor;
 * unit-pinned rows in tests/exec_core/test_ec_anchortake.c (LAW-F).          */
int ijim_atk_attempt_admitted(ijim_atk_gate_t g, int owned, int slice_active,
                              int busy, int green_on,
                              const uint32_t *seams, unsigned n, uint32_t pc)
{
    if (!ijim_atk_attempt_needed(g, owned, slice_active, busy, green_on))
        return 0;
    return ijim_atk_seam_present(seams, n, pc);
}

/* ---- [cy289 candidateLaw2CY289] A2-INPLACE policy surface (LAW-G) --------- */
int ijim_atk_term_fresh(uint32_t pending_ip, uint32_t served_mask)
{
    return ((pending_ip & ~served_mask) & 0xFFFFu) ? 1 : 0;
}

uint32_t ijim_atk_served_advance(uint32_t served, uint32_t delivered_terms,
                                 uint32_t still_pending)
{
    /* release-before-mark: an acked term frees its mask bit the moment the
     * live pending word drops it; newly-delivered terms join the mask ONLY
     * while they remain pending (ack-inside-nesting needs no mask at all).  */
    return (served | delivered_terms) & still_pending & 0xFFFFu;
}

int ijim_atk_headroom_ok(unsigned long avail_bytes, unsigned long floor_bytes)
{
    return avail_bytes >= floor_bytes ? 1 : 0;
}

int ijim_atk_a2_admitted(ijim_atk_gate_t g, int owned, int slice_active,
                         int busy, int green_on,
                         const uint32_t *seams, unsigned n, uint32_t pc,
                         uint32_t served_mask,
                         unsigned long stack_avail, unsigned long stack_floor)
{
    if (!ijim_atk_attempt_admitted(g, owned, slice_active, busy, green_on,
                                   seams, n, pc))
        return 0;
    /* release-before-mark computed LIVE: mask bits whose terms the pending
     * word already dropped were ACKED (cp0 clear path) and cannot block a
     * later raise of the same term.                                  */
    if (!ijim_atk_term_fresh(g.pending_ip, served_mask & g.pending_ip))
        return 0;
    return ijim_atk_headroom_ok(stack_avail, stack_floor);
}

ijim_atk_resume_mode_t ijim_atk_resume_mode(int d, int eret_done, int switched)
{
    if (d <= 0)             return IJIM_ATK_RS_NONE;   /* classify owns these  */
    if (eret_done || switched) return IJIM_ATK_RS_PAD; /* machine era consumed  */
    return IJIM_ATK_RS_INPLACE;                   /* mode-(ii): plain C return   */
}

void ijim_atk_save(ijim_atk_shadow_t *s, uint32_t owner_tcb,
                   const recomp_context *machine)
{
    s->key = owner_tcb;
    memcpy(&s->saved, machine, sizeof(recomp_context));
    s->saves++;
}

int ijim_atk_restore(const ijim_atk_shadow_t *s_, uint32_t owner_tcb_now,
                     recomp_context *machine)
{
    ijim_atk_shadow_t *s = (ijim_atk_shadow_t *)s_;   /* counters only        */
    if (s->key == 0u || s->key != owner_tcb_now) {     /* identity moved: NEVER */
        s->key_refusals++;                             /* mix register eras    */
        return 0;
    }
    memcpy(machine, &s->saved, sizeof(recomp_context));
    s->restores++;
    return 1;
}

ijim_atk_outcome_t ijim_atk_classify(int d)
{
    if (d < 0) {
        /* -1 unmapped victim / -2 named refusal: escalate loudly.            */
        return IJIM_ATK_OUT_REFUSE;
    }
    if (d == 0) {
        /* Gate closed under us between predicate and take: the LEVEL stays
         * pending and the next anchor re-samples it (ares cpu.cpp:129-134
         * level-resample law).                                                */
        return IJIM_ATK_OUT_NOTHING;
    }
    /* d > 0: handler chain ran to completion inside this nested call. [cw287]
     * shipped posture resumes via the step-driver dispatch loop (fresh-edge on
     * demand-census seam heads). [cy289 A2-INPLACE amendment] For completion
     * mode-(ii) specifically (NO terminal rfe executed AND no guest thread-
     * switch — ijim_atk_resume_mode), the hardware-faithful resume is IN PLACE:
     * shadow-era restore + probe return, owner continuing at its taken PC.
     * cs_FA's measured corruption came from UNTABLED anchors without the G1/G2
     * served-term/status-era guards this route adds (audit I6/I7/I8); organic
     * RFE / thread-switch shapes keep the pad route unchanged.               */
    return IJIM_ATK_OUT_HANDOFF;
}
