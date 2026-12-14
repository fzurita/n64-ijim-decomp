/* ijim_v2 — Gate harness implementation (CODE-AWARE).
 *
 * NEEDLES ARE BUILT AS CHAR ARRAYS, not contiguous string literals, so that this
 * detector file never trips its own scan. The planted fixtures under
 * tests/fixtures/ DO contain the contiguous literals and are scanned only by
 * the explicit *_fixture() entry points.
 *
 * CODE-AWARE SCANNING (gateScanPrecisionW1): before matching any banned token,
 * each file is passed through ijim_lex_transform() which blanks comments and
 * (for the identifier-shaped gates) string/char literal interiors. A banned
 * token that appears ONLY in a comment or a string literal therefore does NOT
 * trip the gate; a banned token in real code DOES. Malformed input (unterminated
 * comment/literal) is recorded as a lex error and forces a loud FAIL rather than
 * a silent skip. See docs/GATE_SEMANTICS.md.
 */
#include "gates/gates.h"
#include "gates_lex.h"
#include "sha256.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

/* The lexer and SHA-256 engine are compiled into THIS translation unit by
 * textual inclusion (unity-style). They are deliberately NOT listed in
 * src/CMakeLists.txt: this lane's write boundary is the src/gates directory
 * only, and gates.c is already a member of the ijim_substrate target. Do NOT
 * add gates_lex.c / sha256.c to CMake separately — that would duplicate
 * symbols. The public headers (gates_lex.h, sha256.h) let the battery test
 * call these symbols directly against the linked library. */
#include "gates_lex.c"
#include "sha256.c"

const char *ijim_gate_verdict_str(ijim_gate_verdict_t v) {
    switch (v) {
        case IJIM_GATE_PASS:          return "PASS";
        case IJIM_GATE_FAIL:          return "FAIL";
        case IJIM_GATE_NA_NO_WITNESS: return "N-A-NO-WITNESS";
        default:                      return "?";
    }
}

/* --- runtime-built needles (no contiguous literal in this source) ---------- */
static const char N_KNOB[]  = { 'g','e','t','e','n','v','(','"','I','M','_','\0' };

static const char N_SIG_CALL[]  = { 's','i','g','n','a','l','(','\0' };
static const char N_SIGACT[]    = { 's','i','g','a','c','t','i','o','n','\0' };
static const char N_SIGSEGV[]   = { 'S','I','G','S','E','G','V','\0' };
static const char N_SIGBUS[]    = { 'S','I','G','B','U','S','\0' };
static const char N_SIGFPE[]    = { 'S','I','G','F','P','E','\0' };
static const char N_SIGABRT[]   = { 'S','I','G','A','B','R','T','\0' };
static const char N_PARKDEAD[]  = { 'I','M','_','P','A','R','K','D','E','A','D','\0' };

static const char N_GETTIMEOFDAY[] = { 'g','e','t','t','i','m','e','o','f','d','a','y','\0' };
static const char N_CLOCKGETTIME[] = { 'c','l','o','c','k','_','g','e','t','t','i','m','e','\0' };
static const char N_CLKREAL[]      = { 'C','L','O','C','K','_','R','E','A','L','T','I','M','E','\0' };
static const char N_CLKMONO[]      = { 'C','L','O','C','K','_','M','O','N','O','T','O','N','I','C','\0' };

/* Return the needle set + strip_strings policy for a gate kind. */
static const char *const *needles_for(ijim_gate_kind_t kind, int *n, int *strip_strings) {
    static const char *knob[]    = { N_KNOB };
    static const char *signal_[] = { N_SIG_CALL, N_SIGACT, N_SIGSEGV, N_SIGBUS,
                                    N_SIGFPE, N_SIGABRT, N_PARKDEAD };
    static const char *clock_[]  = { N_GETTIMEOFDAY, N_CLOCKGETTIME, N_CLKREAL, N_CLKMONO };
    switch (kind) {
        case IJIM_GATEKIND_KNOB:   *n = 1; *strip_strings = 0; return knob;
        case IJIM_GATEKIND_SIGNAL: *n = 7; *strip_strings = 1; return signal_;
        case IJIM_GATEKIND_CLOCK:  *n = 4; *strip_strings = 1; return clock_;
    }
    *n = 0; *strip_strings = 1; return clock_; /* unreachable */
}

/* Compiled strip_strings policy, exposed for config<->behavior cross-check. */
int ijim_gate_strip_strings_policy(ijim_gate_kind_t kind) {
    int n = 0, strip = 1;
    (void)needles_for(kind, &n, &strip);
    return strip;
}

/* Count non-overlapping occurrences of needle in a NUL-terminated buffer. */
static long count_substr(const char *buf, const char *needle) {
    size_t nl = strlen(needle);
    if (nl == 0) return 0;
    long n = 0;
    const char *p = buf;
    while ((p = strstr(p, needle)) != NULL) { n++; p += nl; }
    return n;
}

#define SCAN_MAX_BYTES (8u * 1024u * 1024u) /* src/app/main.c exceeded 2 MiB; avoid silent tail truncation */

/* Read a file fully (capped) into a NUL-terminated malloc buffer. Caller frees. */
static char *read_file_capped(const char *path, size_t *len_out) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0) { fclose(f); return NULL; }
    size_t cap = (size_t)sz;
    if (cap > SCAN_MAX_BYTES) cap = SCAN_MAX_BYTES;
    char *buf = (char *)malloc(cap + 1);
    if (!buf) { fclose(f); return NULL; }
    size_t got = fread(buf, 1, cap, f);
    buf[got] = '\0';
    fclose(f);
    if (len_out) *len_out = got;
    return buf;
}

/* Only C translation-unit sources are in scope for these C-doctrine gates.
 * Narrowing to .c/.h also keeps the lexer off binary artifacts (.pyc etc.) that
 * would otherwise trip spurious "unterminated literal" errors on random bytes. */
static int is_c_source(const char *name) {
    size_t l = strlen(name);
    if (l >= 2 && strcmp(name + l - 2, ".c") == 0) return 1;
    if (l >= 2 && strcmp(name + l - 2, ".h") == 0) return 1;
    return 0;
}

/* Should the directory entry be skipped during a clean-tree scan?
 * The detector's own directory ("gates") is excluded: a linter does not lint
 * its own rule definitions (its needle identifiers legitimately contain the
 * tokens it searches for). The substrate (l1_loader + l2_substrate + exec_core)
 * is the subject under test. "fixtures" is excluded so planted violations never
 * leak into a production-tree scan (belt-and-suspenders: fixtures also live
 * under tests/, outside the src/ scan root). */
static int skip_path(const char *name) {
    return (strcmp(name, ".git") == 0) ||
           (strcmp(name, "build") == 0) ||
           (strcmp(name, "fixtures") == 0) ||
           (strcmp(name, "gates") == 0);
}

/* --- witness accumulator -------------------------------------------------- */
typedef struct { char *rel; char sha[65]; } wpair_t;
typedef struct { wpair_t *a; size_t n, cap; } wlist_t;

static void wpush(wlist_t *wl, const char *rel, const char *sha) {
    if (wl->n == wl->cap) {
        size_t nc = wl->cap ? wl->cap * 2 : 16;
        wpair_t *na = (wpair_t *)realloc(wl->a, nc * sizeof(wpair_t));
        if (!na) return;
        wl->a = na; wl->cap = nc;
    }
    wl->a[wl->n].rel = strdup(rel);
    memcpy(wl->a[wl->n].sha, sha, 65);
    wl->n++;
}

static int cmp_rel(const void *x, const void *y) {
    const wpair_t *a = (const wpair_t *)x;
    const wpair_t *b = (const wpair_t *)y;
    return strcmp(a->rel, b->rel);
}

/* Deterministic witness: SHA-256 over the sorted concatenation of
 * "<relpath>:<file-sha>\n" lines. Sensitive to WHICH files were consumed and
 * their exact contents; independent of filesystem readdir order. */
static void finalize_witness(ijim_scan_result_t *res, wlist_t *wl) {
    if (wl->n == 0) { res->witness_hex[0] = '\0'; return; }
    qsort(wl->a, wl->n, sizeof(wpair_t), cmp_rel);
    size_t total = 0;
    for (size_t i = 0; i < wl->n; i++) total += strlen(wl->a[i].rel) + 65 + 2;
    char *blob = (char *)malloc(total + 1);
    if (!blob) { res->witness_hex[0] = '\0'; return; }
    size_t off = 0;
    for (size_t i = 0; i < wl->n; i++) {
        int w = snprintf(blob + off, total + 1 - off, "%s:%s\n", wl->a[i].rel, wl->a[i].sha);
        if (w > 0) off += (size_t)w;
    }
    ijim_sha256_hex(blob, off, res->witness_hex);
    free(blob);
}

static void wfree(wlist_t *wl) {
    for (size_t i = 0; i < wl->n; i++) free(wl->a[i].rel);
    free(wl->a);
    wl->a = NULL; wl->n = wl->cap = 0;
}

/* --- code-aware single-file scan into a result ------------------------------ */
static void scan_file_into(const char *path, const char *rel,
                          const char *const *needles, int nn, int strip_strings,
                          ijim_scan_result_t *res, wlist_t *wl) {
    size_t len = 0;
    char *buf = read_file_capped(path, &len);
    if (!buf) return;                 /* unreadable: not counted as consumed */

    res->files_scanned++;

    char sha[65];
    ijim_sha256_hex(buf, len, sha);

    char *code = (char *)malloc(len + 1);
    if (!code) { wpush(wl, rel, sha); free(buf); return; }
    ijim_lex_report_t rep;
    ijim_lex_transform(buf, len, strip_strings, code, &rep);

    for (int i = 0; i < nn; i++) res->hits += count_substr(code, needles[i]);

    if (rep.code != IJIM_LEX_OK) {
        res->lex_errors++;
        if (res->lex_error_line == 0) {
            res->lex_error_line = rep.error_line;
            snprintf(res->lex_error_path, sizeof(res->lex_error_path), "%s", rel);
        }
    }
    free(code);
    wpush(wl, rel, sha);
    free(buf);
}

/* Recursive tree walk collecting per-file witnesses. */
static void scan_tree_into(const char *root_rel, const char *const *needles, int nn,
                          int strip_strings, ijim_scan_result_t *res, wlist_t *wl) {
    DIR *d = opendir(root_rel);
    if (!d) return;
    struct dirent *e;
    while ((e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        if (skip_path(e->d_name)) continue;

        char child[4096];
        snprintf(child, sizeof(child), "%s/%s", root_rel, e->d_name);

        struct stat st;
        if (stat(child, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) {
            scan_tree_into(child, needles, nn, strip_strings, res, wl);
        } else if (S_ISREG(st.st_mode) && is_c_source(e->d_name)) {
            scan_file_into(child, child, needles, nn, strip_strings, res, wl);
        }
    }
    closedir(d);
}

/* --- public code-aware scan entry points ---------------------------------- */
ijim_scan_result_t ijim_scan_file(const char *path, ijim_gate_kind_t kind) {
    ijim_scan_result_t res;
    memset(&res, 0, sizeof(res));
    int nn = 0, strip = 1;
    const char *const *needles = needles_for(kind, &nn, &strip);
    wlist_t wl; memset(&wl, 0, sizeof(wl));
    scan_file_into(path, path, needles, nn, strip, &res, &wl);
    finalize_witness(&res, &wl);
    wfree(&wl);
    return res;
}

ijim_scan_result_t ijim_scan_tree(const char *root, ijim_gate_kind_t kind) {
    ijim_scan_result_t res;
    memset(&res, 0, sizeof(res));
    int nn = 0, strip = 1;
    const char *const *needles = needles_for(kind, &nn, &strip);
    wlist_t wl; memset(&wl, 0, sizeof(wl));
    scan_tree_into(root, needles, nn, strip, &res, &wl);
    finalize_witness(&res, &wl);
    wfree(&wl);
    return res;
}

/* --- static tree gates ----------------------------------------------------
 * Verdict mapping (the no-silent-green rule made structural):
 *   lex_errors > 0            -> FAIL  (malformed file makes the scan
 *                                      untrustworthy; fail loud, never skip)
 *   hits > 0                  -> FAIL  (a real banned construct lives in code)
 *   files_scanned == 0        -> N-A-NO-WITNESS  (nothing was consumed, so a
 *                                      PASS would be an unbacked green)
 *   otherwise                 -> PASS  (backed by a non-empty witness digest)
 * A PASS is therefore IMPOSSIBLE without a witness digest of consumed files. */
static ijim_gate_verdict_t verdict_from_scan(const ijim_scan_result_t *r) {
    if (r->lex_errors > 0) return IJIM_GATE_FAIL;
    if (r->hits > 0)       return IJIM_GATE_FAIL;
    if (r->files_scanned == 0 || r->witness_hex[0] == '\0')
        return IJIM_GATE_NA_NO_WITNESS;
    return IJIM_GATE_PASS;
}

ijim_gate_verdict_t ijim_gate_verdict_for_file(const char *path, ijim_gate_kind_t kind) {
    ijim_scan_result_t r = ijim_scan_file(path, kind);
    return verdict_from_scan(&r);
}

ijim_gate_verdict_t ijim_gate_knob_zero(const char *root, int *count_out) {
    ijim_scan_result_t r = ijim_scan_tree(root, IJIM_GATEKIND_KNOB);
    if (count_out) *count_out = (int)r.hits;
    return verdict_from_scan(&r);
}

ijim_gate_verdict_t ijim_gate_signal_zero(const char *root, int *count_out) {
    ijim_scan_result_t r = ijim_scan_tree(root, IJIM_GATEKIND_SIGNAL);
    if (count_out) *count_out = (int)r.hits;
    return verdict_from_scan(&r);
}

ijim_gate_verdict_t ijim_gate_clock_pure(const char *root, int *count_out) {
    ijim_scan_result_t r = ijim_scan_tree(root, IJIM_GATEKIND_CLOCK);
    if (count_out) *count_out = (int)r.hits;
    return verdict_from_scan(&r);
}

/* --- deliberate-FAIL fixtures (scan a planted file, expect hits) ---------- */

ijim_gate_verdict_t ijim_gate_knob_zero_fixture(const char *file, int *count_out) {
    ijim_scan_result_t r = ijim_scan_file(file, IJIM_GATEKIND_KNOB);
    if (count_out) *count_out = (int)r.hits;
    /* Fixture direction: a hit means the detector FIRED (correct FAIL). */
    return r.hits > 0 ? IJIM_GATE_FAIL : IJIM_GATE_PASS;
}

ijim_gate_verdict_t ijim_gate_signal_zero_fixture(const char *file, int *count_out) {
    ijim_scan_result_t r = ijim_scan_file(file, IJIM_GATEKIND_SIGNAL);
    if (count_out) *count_out = (int)r.hits;
    return r.hits > 0 ? IJIM_GATE_FAIL : IJIM_GATE_PASS;
}

ijim_gate_verdict_t ijim_gate_clock_pure_fixture(const char *file, int *count_out) {
    ijim_scan_result_t r = ijim_scan_file(file, IJIM_GATEKIND_CLOCK);
    if (count_out) *count_out = (int)r.hits;
    return r.hits > 0 ? IJIM_GATE_FAIL : IJIM_GATE_PASS;
}

/* --- witness gates --------------------------------------------------------
 * G-OSTASK-FLOOR and G-THREAD-LIVENESS stay N-A-NO-WITNESS: they require
 * authentic guest EXECUTION witnesses (real OSTask supply from a running
 * boot; a picks>0 thread census) and this lane runs zero boots
 * (N-A-BY-ZERO-BOOT literally). Do not fake green.
 *
 * G-VI-PLAUSIBLE and G-DMA-OVERLAY are REAL witnesses computed from the v2
 * device models exercised in host unit tests (tests/test_vi.c,
 * tests/test_pi.c). They read the models' witness logs: empty log ->
 * N-A-NO-WITNESS (this process never drove a device), non-empty -> verdict
 * computed from measured-derived expectations. Shadow-first: report, don't
 * block. */

#include "l2_substrate/pi.h"
#include "l2_substrate/vi.h"

ijim_gate_verdict_t ijim_gate_ostask_floor(void)    { return IJIM_GATE_NA_NO_WITNESS; }
ijim_gate_verdict_t ijim_gate_thread_liveness(void) { return IJIM_GATE_NA_NO_WITNESS; }

ijim_gate_verdict_t ijim_gate_vi_plausible(void) {
    const int n = ijim_vi_witness_count();
    if (n == 0) return IJIM_GATE_NA_NO_WITNESS;   /* no VI latch driven here */
    for (int i = 0; i < n; i++) {
        const ijim_vi_witness_t *w = ijim_vi_witness_get(i);
        if (!w) return IJIM_GATE_FAIL;            /* log inconsistency */
        if (!ijim_vi_plausible(w->width, w->origin)) return IJIM_GATE_FAIL;
    }
    return IJIM_GATE_PASS;
}

ijim_gate_verdict_t ijim_gate_dma_overlay(void) {
    const int n = ijim_pi_witness_count();
    if (n == 0) return IJIM_GATE_NA_NO_WITNESS;   /* no DMA driven here */

    int clamp_violations = 0;  /* len_moved != len_req (legacy 0x40000-clamp class) */
    int overlay_via_tlb  = 0;  /* destinations resolved through the TLB path */
    int c256 = 0, c4096 = 0, c16384 = 0;

    for (int i = 0; i < n; i++) {
        const ijim_pi_witness_t *w = ijim_pi_witness_get(i);
        if (!w) return IJIM_GATE_FAIL;
        if (w->len_moved != w->len_req) clamp_violations++;
        if (w->via_tlb) overlay_via_tlb++;
        if (w->len_moved == 256u)   c256++;
        if (w->len_moved == 4096u)  c4096++;
        if (w->len_moved == 16384u) c16384++;
    }

    /* Same-span reload witness: one ROM file offset DMA'd to two DIFFERENT
     * physical destinations (the R1 4.2 reload shape: 0x4dc30 at vi ~2,
     * ~61-421, ~431 into different top-RDRAM windows). */
    int same_span_reload = 0;
    for (int i = 0; i < n && !same_span_reload; i++) {
        const ijim_pi_witness_t *a = ijim_pi_witness_get(i);
        for (int j = i + 1; j < n; j++) {
            const ijim_pi_witness_t *b = ijim_pi_witness_get(j);
            if (a && b && a->rom_file_off == b->rom_file_off &&
                a->dest_pa != b->dest_pa) { same_span_reload = 1; break; }
        }
    }

    /* Verdict: unclamped (clamp==0), at least one overlay-window destination
     * resolved through the TLB chokepoint, the measured chunk-ladder classes
     * {256, 4 KiB, 16 KiB} all present, and a same-span reload seen. */
    if (clamp_violations == 0 && overlay_via_tlb > 0 &&
        c256 > 0 && c4096 > 0 && c16384 > 0 && same_span_reload)
        return IJIM_GATE_PASS;
    return IJIM_GATE_FAIL;
}
