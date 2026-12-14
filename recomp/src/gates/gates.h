/* ijim_v2 — Gate harness (shadow-first).
 *
 * Emits the P0 gate names with PASS / FAIL / N-A-NO-WITNESS verdicts computed
 * from REAL data when available, else N-A-NO-WITNESS (never a silent green).
 * Every static gate also exposes a *_fixture() entry point that scans a planted
 * violation file and MUST report FAIL — proving the detector can actually fire
 * ("a gate that cannot fail is how we got here").
 *
 * Shadow-first: these report, they do not block. Promotion to blocking is a
 * Phase-1b ceremony per recompV2FeasibilityP0 §5b.8.
 */
#ifndef IJIM_V2_GATES_H
#define IJIM_V2_GATES_H

typedef enum {
    IJIM_GATE_PASS,
    IJIM_GATE_FAIL,
    IJIM_GATE_NA_NO_WITNESS
} ijim_gate_verdict_t;

const char *ijim_gate_verdict_str(ijim_gate_verdict_t v);

/* --- code-aware scan API (gateScanPrecisionW1) -----------------------------
 * The three static gates scan CODE, not prose: comments and (for the
 * identifier-shaped gates) string/char literal interiors are stripped before
 * banned-token matching. See docs/GATE_SEMANTICS.md for the full contract and
 * the per-gate strip_strings policy. */
typedef enum {
    IJIM_GATEKIND_KNOB,    /* getenv("IM_ ...  (string interior KEPT: the
                            * literal IS the construct) */
    IJIM_GATEKIND_SIGNAL,  /* signal( / sigaction / SIGSEGV / ... (strings STRIPPED) */
    IJIM_GATEKIND_CLOCK    /* gettimeofday / clock_gettime / CLOCK_* (strings STRIPPED) */
} ijim_gate_kind_t;

typedef struct {
    long hits;             /* banned-token occurrences found in CODE only */
    int  files_scanned;    /* number of C sources actually read + lexed */
    int  lex_errors;       /* malformed-construct count (unterminated comment/literal) */
    int  lex_error_line;   /* first offending line across the scan (0 if none) */
    char lex_error_path[512]; /* first offending file (empty if none) */
    char witness_hex[65];  /* SHA-256 over the ordered consumed-file digests */
} ijim_scan_result_t;

/* Code-aware scan of a single file. */
ijim_scan_result_t ijim_scan_file(const char *path, ijim_gate_kind_t kind);

/* Code-aware scan of a tree (skips .git/build/fixtures/gates; only .c/.h). */
ijim_scan_result_t ijim_scan_tree(const char *root, ijim_gate_kind_t kind);

/* Gate verdict for a SINGLE file, using the same no-silent-green mapping as the
 * tree gates (lex_error -> FAIL, hits -> FAIL, zero-consumed -> N-A-NO-WITNESS,
 * else PASS). Lets a caller assert the loud-fail rule on one file. */
ijim_gate_verdict_t ijim_gate_verdict_for_file(const char *path, ijim_gate_kind_t kind);

/* The COMPILED strip_strings policy for a gate kind (1 = string/char literal
 * interiors are blanked before matching, 0 = literals kept). Exposed so the
 * versioned config (src/gates/gate_semantics_v1.json) can be cross-checked
 * against actual behavior: a drift between config and code is a loud failure. */
int ijim_gate_strip_strings_policy(ijim_gate_kind_t kind);

/* --- static tree gates (scan a clean tree -> expect PASS) -------------------- */
ijim_gate_verdict_t ijim_gate_knob_zero(const char *root, int *count_out);
ijim_gate_verdict_t ijim_gate_signal_zero(const char *root, int *count_out);
ijim_gate_verdict_t ijim_gate_clock_pure(const char *root, int *count_out);

/* --- deliberate-FAIL fixtures (scan a planted file -> expect FAIL) --------- */
ijim_gate_verdict_t ijim_gate_knob_zero_fixture(const char *file, int *count_out);
ijim_gate_verdict_t ijim_gate_signal_zero_fixture(const char *file, int *count_out);
ijim_gate_verdict_t ijim_gate_clock_pure_fixture(const char *file, int *count_out);

/* --- stubbed Phase-1b witness gates (no witness yet -> N-A-NO-WITNESS) ------ */
ijim_gate_verdict_t ijim_gate_ostask_floor(void);
ijim_gate_verdict_t ijim_gate_vi_plausible(void);
ijim_gate_verdict_t ijim_gate_dma_overlay(void);
ijim_gate_verdict_t ijim_gate_thread_liveness(void);

#endif /* IJIM_V2_GATES_H */
