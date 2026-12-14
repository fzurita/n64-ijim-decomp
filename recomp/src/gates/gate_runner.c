/* ijim_v2 — Gate runner: prints the shadow-first gate table.
 *
 * Usage: gate_runner <v2_root>
 *
 * Static gates scan <v2_root>/src (compiled code). Fixture gates scan the
 * planted files under <v2_root>/tests/fixtures to prove each detector's FAIL
 * direction fires. Witness gates report N-A-NO-WITNESS (Phase 1a = zero boots).
 * The LEGACY-BASELINE row quotes today's measured legacy facts as the v2
 * starting line (docs/recovery_dossier_2026-11-20.md Receipt 1).
 */
#include "gates/gates.h"

#include <stdio.h>
#include <string.h>

static void row(const char *gate, ijim_gate_verdict_t v, const char *note) {
    printf("  %-22s %-15s %s\n", gate, ijim_gate_verdict_str(v), note);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <v2_root>\n", argv[0]);
        return 2;
    }
    const char *root = argv[1];

    char srcdir[4096]; snprintf(srcdir, sizeof(srcdir), "%s/src", root);

    char fx_knob[4096]; snprintf(fx_knob, sizeof(fx_knob),
        "%s/tests/fixtures/knob_violation.c", root);
    char fx_sig[4096];  snprintf(fx_sig, sizeof(fx_sig),
        "%s/tests/fixtures/signal_violation.c", root);
    char fx_clk[4096];  snprintf(fx_clk, sizeof(fx_clk),
        "%s/tests/fixtures/clock_violation.c", root);

    int c = 0;

    printf("ijim_v2 GATE HARNESS (shadow-first)  root=%s\n", root);
    printf("  %-22s %-15s %s\n", "GATE", "VERDICT", "NOTE");
    printf("  ---------------------------------------------------------------\n");

    /* Real-tree static gates. */
    ijim_gate_verdict_t kz = ijim_gate_knob_zero(srcdir, &c);
    row("G-KNOB-ZERO", kz, kz == IJIM_GATE_PASS ? "0 IM_* getenv in src (by construction)" : "IM_* getenv present");

    ijim_gate_verdict_t sz = ijim_gate_signal_zero(srcdir, &c);
    row("G-SIGNAL-ZERO", sz, sz == IJIM_GATE_PASS ? "0 signal-catch/park in src" : "signal-catch/park present");

    ijim_gate_verdict_t cp = ijim_gate_clock_pure(srcdir, &c);
    row("G-CLOCK-PURE", cp, cp == IJIM_GATE_PASS ? "0 wall-clock API in src" : "wall-clock API present");

    /* Deliberate-FAIL fixtures (each MUST report FAIL = detector fired). */
    int fk = 0;
    ijim_gate_verdict_t kzfx = ijim_gate_knob_zero_fixture(fx_knob, &fk);
    row("G-KNOB-ZERO[fixture]", kzfx, kzfx == IJIM_GATE_FAIL ? "FAIL-direction FIRED (planted knob)" : "fixture did NOT fire (gate broken)");

    int fs = 0;
    ijim_gate_verdict_t szfx = ijim_gate_signal_zero_fixture(fx_sig, &fs);
    row("G-SIGNAL-ZERO[fixture]", szfx, szfx == IJIM_GATE_FAIL ? "FAIL-direction FIRED (planted handler)" : "fixture did NOT fire (gate broken)");

    int fc = 0;
    ijim_gate_verdict_t cpfx = ijim_gate_clock_pure_fixture(fx_clk, &fc);
    row("G-CLOCK-PURE[fixture]", cpfx, cpfx == IJIM_GATE_FAIL ? "FAIL-direction FIRED (planted wall-clock)" : "fixture did NOT fire (gate broken)");

    /* Witness gates. */
    row("G-OSTASK-FLOOR", ijim_gate_ostask_floor(), "awaiting authentic-execution OSTask witness (zero boots here)");
    ijim_gate_verdict_t vip = ijim_gate_vi_plausible();
    row("G-VI-PLAUSIBLE", vip, vip == IJIM_GATE_PASS
        ? "REAL witness: VI latch log all-plausible (driven in tests/test_vi.c)"
        : (vip == IJIM_GATE_FAIL ? "REAL witness: implausible latch recorded"
                                : "N-A in this process (witness driven in tests/test_vi.c)"));
    ijim_gate_verdict_t dov = ijim_gate_dma_overlay();
    row("G-DMA-OVERLAY", dov, dov == IJIM_GATE_PASS
        ? "REAL witness: unclamped TLB-routed overlay DMA + same-span reload (tests/test_pi.c)"
        : (dov == IJIM_GATE_FAIL ? "REAL witness: clamp/overlay/reload condition violated"
                                : "N-A in this process (witness driven in tests/test_pi.c)"));
    row("G-THREAD-LIVENESS", ijim_gate_thread_liveness(), "awaiting picks>0 census from real execution");

    /* Legacy baseline (documented starting line; quoted, not computed here). */
    printf("  ---------------------------------------------------------------\n");
    printf("  LEGACY-BASELINE (2026-11-20, recovery_dossier Receipt 1):\n");
    printf("    boot worker: SKIP entry=0x40036d0c (not on allow-list)\n");
    printf("    IM_GREENS slots picks=0: 39 of 43\n");
    printf("    presenter roots=0 records=0 (f5-present tick=9150)\n");
    printf("    content frames matching Ares: 0 / 9\n");

    /* Exit 0 always: shadow-first, report-only. The test harness asserts verdicts. */
    return 0;
}
