/* [trigPipelineT186] Declared synthetic-input timeline engine — see pad_trigger.h
 * for the law comments (sanctioned exempted family; declared artifacts only;
 * loud-refuse, never half-load). Pure data over an operator-supplied file:
 * no clock reads (the CALLER supplies guest tick per SIMULATED-CLOCK LAW),
 * no guest state access, no stdout writes (refusals print via caller-provided
 * buffer; main.c owns all emission). Deterministic by construction: parsing
 * is order-preserving and mask/stick queries are plain linear scans.
 *
 * [analogPadGrammarAPG892] GRAMMAR v2 adds ONE optional field per row — a
 * '@'-sigilled ANALOG spec — plus the MAPPING LAW that turns a declared
 * emulator-node deflection into the N64 wire pair the pre-existing SI seam
 * [analogStickPathSTIK593] consumes. Scope discipline (survey inputTruthAnalog-
 * SurveyITAS893): this lane authors NO transport (si.c si_pad_channel_answer +
 * ijim_si_set_pad_stick_source already move stick bytes) and invents NO scale
 * conversion (ijim_padtrig_axis_law below transcribes the reference emulator's
 * own Gamepad::read() chain; the host-side sibling front_end/ijim_stick_map.h
 * covers SDL [-1,1] axes and was NOT applicable to declared s16 counts — the
 * campaign's only prior handling of those columns was scripts/renderLoopQuies-
 * cenceRDM889_lane/frame_input_bridge.py, which REFUSES them outright with rc=3
 * precisely because grammar v1 had no path). Recognition is sigil-gated on
 * purpose: '@' cannot begin any grammar-v1 field, so no legacy row can be
 * silently reinterpreted, and once the analog arm is entered there is nothing
 * left to guess (malformed => whole-world refusal). The digital accessor
 * ijim_padtrig_mask_at() is UNTOUCHED by this lane, which is what makes the
 * zero-drift leg proof measurable rather than merely asserted. */
#include "pad_trigger.h"

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t start, end;          /* half-open [start,end) guest ticks   */
    uint32_t buttons;             /* OSContPad.button CONT_* mask         */
    char     label[48];           /* free-form tag (receipt banner only)  */
    int      has_axis;            /* 1 = row declares an ANALOG spec      */
    int      src_x, src_y;        /* as DECLARED (emulator node domain)   */
    int      wire_x, wire_y;      /* after the mapping law (seam domain)  */
} padtrig_ev_t;

static padtrig_ev_t g_ev[PADTRIG_MAX_EVENTS];
static unsigned     g_n;
static unsigned     g_axis_n;      /* how many of g_ev[] carry analog     */
static int          g_loaded;      /* 0 fresh | 1 armed | -1 REFUSED       */

/* ---- MAPPING LAW ----------------------------------------------------------
 * Transcription of the READ-ONLY reference emulator's gamepad scaling, cited
 * line-by-line in pad_trigger.h:
 *   ares/n64/controller/gamepad/gamepad.cpp :354 (Gamepad::read), :372-376
 *   (constants + derived saturationRadius), :378-380 (operating range),
 *   :382-384 (deadzone + response curve), :386-390 (radial revise), :392-397
 *   (octagonal gate), :399-401 (cardinal clamp), :403-405 (precision epsilon),
 *   :408-409 (packing byte(0)=s8(-ay), byte(1)=s8(+ax)).
 *   ares/ares/node/input/axis.hpp :8-10 setOperatingRange, :12-21
 *   processDeadzoneAndResponseCurve, :23-29 revisePosition, :31-48
 *   applyGateBoundaries, :50-53 clampAxisToNearestBoundary, :55-57
 *   counteractPrecisionError.
 * Expression order and double literals are preserved so the arithmetic lands
 * on the same IEEE-764 doubles the emulator produces before its truncating
 * s8 casts. Nothing here is a hard-baked linear map. */

#define PADTRIG_CARDINAL_MAX   85.0   /* gamepad.cpp:372 */
#define PADTRIG_DIAGONAL_MAX   69.0   /* gamepad.cpp:373 */
#define PADTRIG_INNER_DEADZONE  7.0   /* gamepad.cpp:374 */
#define PADTRIG_OFFSET          0.0   /* gamepad.cpp:376 */

/* gamepad.cpp:375 — saturation radius DERIVED from the three constants above. */
static double padtrig_saturation_radius(void)
{
    return (PADTRIG_INNER_DEADZONE + PADTRIG_DIAGONAL_MAX +
            sqrt(pow(PADTRIG_INNER_DEADZONE + PADTRIG_DIAGONAL_MAX, 2.0) -
                 2.0 * sqrt(2.0) * PADTRIG_DIAGONAL_MAX * PADTRIG_INNER_DEADZONE))
           / sqrt(2.0);
}

/* axis.hpp:12-21 (called with cardinalMax := saturationRadius, exactly as
 * gamepad.cpp:383-384 passes it). */
static double padtrig_deadzone_curve(double position, double inner_deadzone,
                                     double cmax, double offset)
{
    double la = fabs(position - offset);
    if (la <= inner_deadzone) {
        position = offset;                       /* axial deadzone -> centre   */
    } else {
        la = (la - inner_deadzone) * cmax / (cmax - inner_deadzone) / la;
        position = (position - offset) * la + offset;
    }
    return position;
}

/* axis.hpp:23-29 */
static double padtrig_revise(double position, double length,
                             double sat_r, double offset)
{
    if (length > sat_r) {
        length = sat_r / length;
        position = (position - offset) * length + offset;
    }
    return position;
}

/* axis.hpp:31-48 — octagonal gate; NOTE the :32 guard skips the gate whenever
 * either axis sits exactly on the offset (a pure cardinal deflection), which is
 * reproduced here because it changes results at the apexes. */
static void padtrig_gate_boundaries(double inner_deadzone, double cmax,
                                    double dmax, double px, double py,
                                    double offset, double *ox, double *oy)
{
    (void) inner_deadzone;                  /* unused by the cited body */
    if (px != offset && py != offset) {
        double slope = (py - offset) / (px - offset);
        double edgex = copysign(cmax / (fabs(slope) + (cmax - dmax) / dmax), px);
        double edgey = copysign(fmin(fabs(edgex * slope),
                               cmax / (1.0 / fabs(slope) + (cmax - dmax) / dmax)), py);
        edgex = edgey / slope;
        double dist_edge = hypot(edgex, edgey);
        double length    = hypot(px - offset, py - offset);
        if (length > dist_edge) {
            px = edgex + offset;
            py = edgey + offset;
        }
    }
    *ox = px; *oy = py;
}

/* axis.hpp:50-53 */
static double padtrig_clamp_axis(double position, double offset, double cmax)
{
    if (fabs(position - offset) > cmax)
        position = copysign(cmax, position - offset) + offset;
    return position;
}

/* axis.hpp:55-57 */
static double padtrig_precision_epsilon(double position)
{
    return copysign(fabs(position) + 1e-09, position);
}

void ijim_padtrig_axis_law(int src_x, int src_y, int *wire_x, int *wire_y)
{
    long cx = src_x, cy = src_y;
    if (cx >  PADTRIG_AXIS_SRC_MAX) cx =  PADTRIG_AXIS_SRC_MAX;   /* total fn */
    if (cx < -PADTRIG_AXIS_SRC_MAX) cx = -PADTRIG_AXIS_SRC_MAX;
    if (cy >  PADTRIG_AXIS_SRC_MAX) cy =  PADTRIG_AXIS_SRC_MAX;
    if (cy < -PADTRIG_AXIS_SRC_MAX) cy = -PADTRIG_AXIS_SRC_MAX;

    const double sr = padtrig_saturation_radius();
    const double off = PADTRIG_OFFSET;

    /* gamepad.cpp:378-380 — {-32767..+32767} -> {-saturationRadius..+...} */
    double ax = (double)cx * sr / 32767.0 + off;
    double ay = (double)cy * sr / 32767.0 + off;

    /* :382-384 axial deadzone + response curve */
    ax = padtrig_deadzone_curve(ax, PADTRIG_INNER_DEADZONE, sr, off);
    ay = padtrig_deadzone_curve(ay, PADTRIG_INNER_DEADZONE, sr, off);

    /* :386-390 radial saturation */
    double scaled = hypot(ax - off, ay - off);
    if (scaled > sr) {
        ax = padtrig_revise(ax, scaled, sr, off);
        ay = padtrig_revise(ay, scaled, sr, off);
    }

    /* :392-397 octagonal gate, :399-401 cardinal clamp, :403-405 epsilon */
    double gx = ax, gy = ay;
    padtrig_gate_boundaries(PADTRIG_INNER_DEADZONE, PADTRIG_CARDINAL_MAX,
                            PADTRIG_DIAGONAL_MAX, ax, ay, off, &gx, &gy);
    ax = padtrig_clamp_axis(gx, off, PADTRIG_CARDINAL_MAX);
    ay = padtrig_clamp_axis(gy, off, PADTRIG_CARDINAL_MAX);
    ax = padtrig_precision_epsilon(ax);
    ay = padtrig_precision_epsilon(ay);

    /* :408-409 packing: byte(1)=s8(+ax), byte(0)=s8(-ay). The si.h seam word is
     * {low = X right+, high = Y down+}, i.e. the SAME orientation ares' wire
     * bytes carry after that negation, so only the emulator's own sign shows
     * up here — no lane-local inversion. Cast truncates toward zero exactly as
     * the emulator's s8 casts do (magnitudes are <= 85, so no wrap). */
    int wx = (int)ax;
    int wy = -(int)ay;
    if (wire_x) *wire_x = wx;
    if (wire_y) *wire_y = wy;
}

/* ---- line scanner ---------------------------------------------------------
 * Fields are split on " \t\r\n" exactly as grammar v1 did with strtok(); the
 * residual after BUTTONS is kept VERBATIM so a legacy label survives byte-for-
 * byte (interior whitespace included). Nothing here defaults anything: every
 * unparseable shape ends in the caller's LOUD refusal. */
static char *scan_field(char **cur, size_t *n_out)
{
    char *s = *cur;
    s += strspn(s, " \t\r\n");
    size_t n = strcspn(s, " \t\r\n");
    *cur = s + n;
    if (n_out) *n_out = n;
    return n ? s : NULL;
}

/* Parse one base-0 unsigned field of known length (v1 law: FULL consumption,
 * errno clean, no leading garbage). Grammar-v1 parity is exact because this is
 * the SAME strtoull(base 0) call the v1 strtok path made; only the delimiter
 * NUL is unavailable, so termination is asserted by END POINTER POSITION rather
 * than a sentinel byte — and NO token-length cap is introduced, which would
 * have been a silent divergence on zero-padded numerics. */
static int parse_u64(const char *tok, size_t n, unsigned long long *out)
{
    if (!tok || n == 0) return -1;
    errno = 0;
    char *endp = NULL;
    unsigned long long v = strtoull(tok, &endp, 0);
    if (errno != 0 || !endp || endp != tok + n || endp == tok) return -1;
    *out = v;
    return 0;
}

/* Parse one signed axis of known length. Same strictness, plus the declared
 * DOMAIN check (|value| <= PADTRIG_AXIS_SRC_MAX) — out-of-domain is refused by
 * the loader, never clamped into acceptance. -2 = syntactically fine but
 * undeclarable, -1 = malformed. */
static int parse_axis(const char *tok, size_t n, int *out)
{
    if (!tok || n == 0) return -1;
    errno = 0;
    char *endp = NULL;
    long long v = strtoll(tok, &endp, 0);
    if (errno != 0 || !endp || endp != tok + n || endp == tok) return -1;
    if (v < -(long long)PADTRIG_AXIS_SRC_MAX || v > (long long)PADTRIG_AXIS_SRC_MAX)
        return -2;
    *out = (int)v;
    return 0;
}

/* Recognise the ANALOG spec '@SRC_X,SRC_Y' at res (which begins with '@').
 * All-or-nothing: returns #bytes consumed (>0) on a perfect match, or -1/-2 to
 * mean LOUD refusal (-1 shape, -2 domain). It NEVER falls back to "label". */
static long scan_analog(const char *res, size_t res_n, int *ax, int *ay)
{
    size_t i = 0;
    while (i < res_n && (res[i] == ' ' || res[i] == '\t')) i++;
    if (i >= res_n || res[i] != '@') return -1;
    size_t f0 = ++i;                                   /* after '@'          */
    while (i < res_n && res[i] != ',' && res[i] != ' ' && res[i] != '\t' &&
           res[i] != '\r' && res[i] != '\n') i++;
    size_t nx = i - f0;
    if (i >= res_n || res[i] != ',') return -1;         /* missing separator */
    size_t fy = ++i;
    while (i < res_n && res[i] != ' ' && res[i] != '\t' && res[i] != '\r' &&
           res[i] != '\n') i++;
    size_t ny = i - fy;
    if (parse_axis(res + f0, nx, ax) != 0) return -1;   /* bad first axis    */
    int r2 = parse_axis(res + fy, ny, ay);              /* stops at ws / EOL */
    if (r2 == -2) return -2;
    if (r2 != 0)   return -1;
    return (long)i;
}

static int padtrig_raw_wire_on(void)
{
    static int cached = -1;
    if (cached < 0) {
        const char *e = getenv("IJIM_PADTRIG_RAW_WIRE");
        cached = (e && e[0] == '1') ? 1 : 0;
    }
    return cached;
}

int ijim_padtrig_load(const char *path, char *err, unsigned err_n)
{
    g_n = 0; g_axis_n = 0; g_loaded = 0;
    if (err && err_n) err[0] = '\0';
    if (!path || !path[0]) {
        if (err && err_n) snprintf(err, err_n, "empty timeline path");
        g_loaded = -1; return -1;
    }
    FILE *f = fopen(path, "r");
    if (!f) {
        if (err && err_n)
            snprintf(err, err_n, "cannot open '%s'", path);
        g_loaded = -1; return -2;
    }
    char line[256];
    unsigned ln = 0;
    while (fgets(line, sizeof line, f)) {
        ln++;
        char *p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '#' || *p == '\n' || *p == '\r' || *p == '\0') continue;
        char *hash = strchr(p, '#');
        if (hash) *hash = '\0';

        /* --- three mandatory fields, grammar-v1 law verbatim --------------- */
        char *cur = p;
        size_t ns = 0, ne = 0, nb = 0;
        char *tok_s = scan_field(&cur, &ns);
        char *tok_e = scan_field(&cur, &ne);
        char *tok_b = scan_field(&cur, &nb);
        if (!tok_b) {
            fclose(f);
            g_n = 0; g_axis_n = 0;          /* nothing half-installed, ever */
            if (err && err_n)
                snprintf(err, err_n, "line %u: expected START END BUTTONS "
                                      "[@SRC_X,SRC_Y] [label]", ln);
            g_loaded = -1; return -3;
        }
        unsigned long long s = 0, e = 0, b = 0;
        int bad = parse_u64(tok_s, ns, &s) || parse_u64(tok_e, ne, &e) ||
                  parse_u64(tok_b, nb, &b) || !(e > s) || b > 0xFFFFull;
        if (bad || g_n >= PADTRIG_MAX_EVENTS) {
            fclose(f);
            g_n = 0; g_axis_n = 0;          /* nothing half-installed, ever */
            if (err && err_n)
                snprintf(err, err_n,
                         "line %u: refused {start=%llu end=%llu buttons=0x%llX}"
                         " (need END>START, BUTTONS<=0xFFFF, <=%u events)",
                         ln, s, e, b, PADTRIG_MAX_EVENTS);
            g_loaded = -1; return -3;
        }

        /* --- residual after BUTTONS: ANALOG SPEC or LEGACY LABEL ---------- */
        char *res = cur;                       /* may be empty / all-space     */
        char *rs = res + strspn(res, " \t");   /* first non-blank residual     */
        size_t rl = strlen(rs);
        /* v1 got its label from strtok(NULL,"\r\n"), which TERMINATED at the
         * newline, so the trailing '\n' never reached the artifact: strip the
         * same four characters here or every shipped row would gain a byte. */
        while (rl > 0 && (rs[rl-1]==' '||rs[rl-1]=='\t'||rs[rl-1]=='\r'||
                          rs[rl-1]=='\n')) rl--;

        int has_axis = 0, ax = 0, ay = 0;
        const char *lab = rs; size_t lab_n = rl;
        if (rl > 0 && rs[0] == '@') {
            long used = scan_analog(rs, rl, &ax, &ay);
            if (used < 0) {
                char msg[96];
                size_t m = rl < sizeof msg - 1 ? rl : sizeof msg - 1;
                memcpy(msg, rs, m); msg[m] = '\0';
                fclose(f);
                g_n = 0; g_axis_n = 0;      /* nothing half-installed, ever */
                if (err && err_n)
                    snprintf(err, err_n,
                             "line %u: ANALOG SPEC REFUSED '%s' (%s: need "
                             "@SRC_X,SRC_Y with |axis|<=%d base-0 and no "
                             "spaces; trigger world DISABLED)",
                             ln, msg, (used == -2) ? "out of domain"
                                                   : "malformed",
                             PADTRIG_AXIS_SRC_MAX);
                g_loaded = -1; return -3;
            }
            has_axis = 1;
            char *after = rs + used;
            lab = after + strspn(after, " \t");
            lab_n = strlen(lab);
            while (lab_n > 0 && (lab[lab_n-1]==' '||lab[lab_n-1]=='\t'||
                                 lab[lab_n-1]=='\r'||lab[lab_n-1]=='\n')) lab_n--;
        }

        padtrig_ev_t *ev = &g_ev[g_n];
        ev->start = (uint64_t)s;
        ev->end   = (uint64_t)e;
        ev->buttons = (uint32_t)b;
        ev->label[0] = '\0';
        if (lab_n > 0) {                 /* v1 trim + 47-char truncate verbatim */
            if (lab_n >= sizeof ev->label) lab_n = sizeof ev->label - 1;
            memcpy(ev->label, lab, lab_n);
            ev->label[lab_n] = '\0';
        }
        ev->has_axis = has_axis;
        ev->src_x = ev->src_y = ev->wire_x = ev->wire_y = 0;
        if (has_axis) {
            ev->src_x = ax; ev->src_y = ay;
            if (padtrig_raw_wire_on()) {
                int wx = ax, wy = ay;
                if (wx >  85) wx =  85;
                if (wx < -85) wx = -85;
                if (wy >  85) wy =  85;
                if (wy < -85) wy = -85;
                ev->wire_x = wx;
                ev->wire_y = wy;
            } else {
                ijim_padtrig_axis_law(ax, ay, &ev->wire_x, &ev->wire_y);
            }
            g_axis_n++;
        }
        g_n++;
    }
    fclose(f);
    g_loaded = 1;
    return (int)g_n;
}

uint32_t ijim_padtrig_mask_at(uint64_t tick)
{
    uint32_t m = 0u;
    for (unsigned i = 0; i < g_n; i++)
        if (tick >= g_ev[i].start && tick < g_ev[i].end) m |= g_ev[i].buttons;
    return m;
}

/* ANALOG fold: declared deflections of every covering span SUM IN THE SOURCE
 * DOMAIN (each axis saturating at the emulator's s16 band), then ONE pass
 * through the device law — so overlapping declarations produce a single
 * physically reportable stick position and a LONE declaration reproduces its
 * own mapped pair bit-for-bit (the property the pinned tables certify). */
uint16_t ijim_padtrig_stick_at(uint64_t tick)
{
    long sx = 0, sy = 0;
    int any = 0;
    for (unsigned i = 0; i < g_n; i++) {
        if (!g_ev[i].has_axis) continue;
        if (!(tick >= g_ev[i].start && tick < g_ev[i].end)) continue;
        sx += g_ev[i].src_x; sy += g_ev[i].src_y; any = 1;
    }
    if (!any) return 0u;
    if (sx >  PADTRIG_AXIS_SRC_MAX) sx =  PADTRIG_AXIS_SRC_MAX;
    if (sx < -PADTRIG_AXIS_SRC_MAX) sx = -PADTRIG_AXIS_SRC_MAX;
    if (sy >  PADTRIG_AXIS_SRC_MAX) sy =  PADTRIG_AXIS_SRC_MAX;
    if (sy < -PADTRIG_AXIS_SRC_MAX) sy = -PADTRIG_AXIS_SRC_MAX;
    int wx = 0, wy = 0;
    if (padtrig_raw_wire_on()) {
        wx = (int)sx; wy = (int)sy;
        if (wx >  85) wx =  85;
        if (wx < -85) wx = -85;
        if (wy >  85) wy =  85;
        if (wy < -85) wy = -85;
    } else {
        ijim_padtrig_axis_law((int)sx, (int)sy, &wx, &wy);
    }
    return (uint16_t)((((uint16_t)(uint8_t)(int8_t)wy) << 8) |
                       ((uint16_t)(uint8_t)(int8_t)wx));
}

int ijim_padtrig_has_axis(void)
{
    if (g_loaded != 1) return -1;
    return (g_axis_n > 0u) ? 1 : 0;
}

unsigned ijim_padtrig_count(void) { return g_n; }

void ijim_padtrig_get(unsigned i, uint64_t *start, uint64_t *end,
                      uint32_t *buttons, const char **label)
{
    if (i >= g_n) {
        if (start)   *start   = 0;
        if (end)     *end     = 0;
        if (buttons) *buttons = 0;
        if (label)   *label   = "";
        return;
    }
    if (start)   *start   = g_ev[i].start;
    if (end)     *end     = g_ev[i].end;
    if (buttons) *buttons = g_ev[i].buttons;
    if (label)   *label   = g_ev[i].label;
}

void ijim_padtrig_get_axis(unsigned i, int *has, int *src_x, int *src_y,
                           int *wire_x, int *wire_y)
{
    if (i >= g_n || !g_ev[i].has_axis) {
        if (has)    *has    = 0;
        if (src_x)  *src_x  = 0;
        if (src_y)  *src_y  = 0;
        if (wire_x) *wire_x = 0;
        if (wire_y) *wire_y = 0;
        return;
    }
    if (has)    *has    = 1;
    if (src_x)  *src_x  = g_ev[i].src_x;
    if (src_y)  *src_y  = g_ev[i].src_y;
    if (wire_x) *wire_x = g_ev[i].wire_x;
    if (wire_y) *wire_y = g_ev[i].wire_y;
}

int ijim_padtrig_event_of_mask(uint32_t buttons16)
{
    if (g_loaded != 1) return -1;
    for (unsigned i = 0; i < g_n; i++)
        if (g_ev[i].buttons == (buttons16 & 0xFFFFu)) return (int)i;
    return -1;
}
