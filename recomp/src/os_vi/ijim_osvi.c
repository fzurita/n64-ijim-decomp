/* ijim_v2 — L2 OS_VI (VI state SAMPLER) — implementation.  Lane viSamplerEmitW1.
 *
 * Reads ONLY through production accessors (src/l2_substrate/vi.c witness
 * accessors; src/dev_window/ijim_devwin.c MMIO dispatch) and authors no
 * register value itself — the header carries the per-field citation table.
 * NO host-time / wall-clock / PID read exists in this file (gate
 * G-CLOCK-PURE scans the src/ tree); the module never ADVANCES the simulated clock,
 * it only observes the tick value its caller's tick machinery produced.
 */
#include "os_vi/ijim_osvi.h"

#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dev_window/ijim_devwin.h"
#include "l2_substrate/clock.h"

/* Guest VI window addresses in the UNCACHED alias view libultra itself uses
 * (physical 0x0440_0000 + idx*4, window law cited at ijim_devwin.h:39 and
 * ijim_devwin.c:684-708; the ONE normalizer ijim_devwin_phys resolves every
 * alias view, ijim_devwin.c:403-410). */
#define OSVI_VI_CONTROL_ADDR     0xA4400000u /* idx0 */
#define OSVI_VI_DRAM_ADDR_ADDR   0xA4400004u /* idx1 VI_FRAME_BUFFER/DRAM_ADDRESS */
#define OSVI_VI_H_WIDTH_ADDR     0xA4400008u /* idx2 VI_H_WIDTH */
#define OSVI_VI_V_CURRENT_ADDR   0xA4400010u /* idx4 VI_V_CURRENT_LINE (refuses today) */

static void say(char *why, size_t cap, const char *fmt, ...)
    __attribute__((format(printf, 3, 4)));
static void say(char *why, size_t cap, const char *fmt, ...)
{
    if (!why || cap == 0) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(why, cap, fmt, ap);
    va_end(ap);
}

const char *ijim_osvi_rc_name(ijim_osvi_rc_t rc)
{
    switch (rc) {
    case IJIM_OSVI_RC_OK:                    return "OK";
    case IJIM_OSVI_REFUSE_R1_BULK_DUMP:      return "R1_BULK_DUMP";
    case IJIM_OSVI_REFUSE_R2_NON_TICK_KEY:   return "R2_NON_TICK_KEY";
    case IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM:return "R3_BAD_ADDRESS_FORM";
    case IJIM_OSVI_REFUSE_R4_FABRICATED_NO_SOURCE: return "R4_FABRICATED_VALUE_NO_SOURCE";
    case IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE:  return "R5_UNKNOWN_SHAPE";
    case IJIM_OSVI_REFUSE_R6_NO_FIXTURE_COVERAGE: return "R6_NO_FIXTURE_COVERAGE";
    case IJIM_OSVI_REFUSE_L_KEY_IDENTITY:    return "L-KEY-IDENTITY";
    case IJIM_OSVI_REFUSE_L_VCOUNT_RANGE:    return "L-VCOUNT-RANGE";
    case IJIM_OSVI_REFUSE_L_CHAIN:           return "L-CHAIN";
    case IJIM_OSVI_REFUSE_L_SOURCES_DIVERGE: return "L-VI-SOURCES-DIVERGE";
    case IJIM_OSVI_REFUSE_L_UNMODELED_SOURCE:return "L-UNMODELED-SOURCE";
    }
    return "L-?";
}

/* ================================ capture ================================ */
ijim_osvi_rc_t ijim_osvi_capture(ijim_osvi_sample_t *out,
                                 const ijim_vi_witness_t *w,
                                 uint64_t sample_tick,
                                 char *why, size_t why_cap)
{
    if (!out) { say(why, why_cap, "R5_UNKNOWN_SHAPE: null out"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    memset(out, 0, sizeof(*out));
    if (!w) { say(why, why_cap, "R5_UNKNOWN_SHAPE: null witness entry"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }

    /* KEY LAW: the record key is the engine's OWN delivered-refresh counter,
     * and the sample instant must be that frame's tick-clock boundary.
     * A host wall-clock number cannot satisfy this identity against the
     * simulated clock (clock.h:7,21; SIMULATED-CLOCK LAW) — REFUSE (R2). */
    if (w->frame < 1) {
        say(why, why_cap, "R5_UNKNOWN_SHAPE: witness frame %" PRIu64 " < 1", w->frame);
        return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE;
    }
    if ((sample_tick % IJIM_TICKS_PER_VI_FRAME) != 0 ||
        (sample_tick / IJIM_TICKS_PER_VI_FRAME) != w->frame) {
        say(why, why_cap, "R2_NON_TICK_KEY: sample_tick=%" PRIu64
            " is not the tick boundary of frame %" PRIu64, sample_tick, w->frame);
        return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY;
    }

    /* ADDRESS FORM: no mask, no launder — refuse the sign-extension/KSEG0
     * trap and misalignment instead of hiding it (SCHEMA_NOTES.md sec.2;
     * sdr_schema.json:34). The witness origin is already physical via the
     * ijim_mem_translate chokepoint (vi.c:37-42). */
    if (w->origin > (uint32_t)IJIM_OSVI_ORIGIN_MAX) {
        say(why, why_cap, "R3_BAD_ADDRESS_FORM: origin 0x%x outside physical 0..0xFFFFFF",
            w->origin);
        return IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM;
    }
    if ((w->origin & 7u) != 0u) {
        say(why, why_cap, "R3_BAD_ADDRESS_FORM: origin 0x%x not 8-byte aligned", w->origin);
        return IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM;
    }
    if (w->width > (uint32_t)IJIM_OSVI_WIDTH_MAX) {
        say(why, why_cap, "R3_BAD_ADDRESS_FORM: width %u exceeds n12 0..0xFFF", w->width);
        return IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM;
    }

    /* --- production device-window reads (existing accessors only) --------- */
    uint32_t ctrl = 0, io_dram = 0, io_width = 0, vcur = 0;
    ijim_devwin_rc_t rc = ijim_devwin_read32(OSVI_VI_CONTROL_ADDR, &ctrl);
    if (rc != IJIM_DEVWIN_OK) {
        say(why, why_cap, "L-UNMODELED-SOURCE: VI_CONTROL read refused (%s)",
            ijim_devwin_rc_name(rc));
        return IJIM_OSVI_REFUSE_L_UNMODELED_SOURCE;
    }
    rc = ijim_devwin_read32(OSVI_VI_DRAM_ADDR_ADDR, &io_dram);
    if (rc != IJIM_DEVWIN_OK) {
        say(why, why_cap, "L-UNMODELED-SOURCE: VI_DRAM_ADDRESS read refused (%s)",
            ijim_devwin_rc_name(rc));
        return IJIM_OSVI_REFUSE_L_UNMODELED_SOURCE;
    }
    rc = ijim_devwin_read32(OSVI_VI_H_WIDTH_ADDR, &io_width);
    if (rc != IJIM_DEVWIN_OK) {
        say(why, why_cap, "L-UNMODELED-SOURCE: VI_H_WIDTH read refused (%s)",
            ijim_devwin_rc_name(rc));
        return IJIM_OSVI_REFUSE_L_UNMODELED_SOURCE;
    }

    /* SOURCE CONSISTENCY (L-VI-SOURCES-DIVERGE): a guest that HAS programmed
     * the panel through MMIO must agree with the latched witness; on
     * disagreement we refuse instead of choosing a story (header). */
    if ((io_dram != 0u || io_width != 0u) &&
        (io_dram != w->origin || io_width != w->width)) {
        say(why, why_cap, "L-VI-SOURCES-DIVERGE: MMIO io[1]=0x%x io[2]=%u vs "
            "latched origin=0x%x width=%u", io_dram, io_width, w->origin, w->width);
        return IJIM_OSVI_REFUSE_L_SOURCES_DIVERGE;
    }

    /* VCOUNT + FIELD sourcing (declared law table in the header). */
    rc = ijim_devwin_read32(OSVI_VI_V_CURRENT_ADDR, &vcur);
    if (rc == IJIM_DEVWIN_OK) {
        /* A later lane modeled the vertical counter: decode the cited layout
         * {bit0 field, bits1-9 vcounter} (ares n64/vi/io.cpp:32-38). */
        out->vcount      = (vcur >> 1) & 0x1FFu;
        out->vcount_src  = IJIM_OSVI_VSRC_REGFILE;
        out->field       = (int)(vcur & 1u);
        out->field_src   = IJIM_OSVI_FSRC_VFIELD;
    } else if (rc == IJIM_DEVWIN_DENY_UNMODELED_STATE) {
        /* DECLARED frame-boundary law: the sample instant is this frame's
         * tick boundary (checked above); the engine has no within-frame
         * vertical state (TODO(VI-vertical-regs) vi.h:37-39;
         * TODO(DEVWIN-RCP-TIMING) ijim_devwin.c:31-35) and the VI_V_CURRENT
         * register-file word is the cited power-on 0 with write-mask 0
         * (devwin REG_TABLE row VI_V_CURRENT_LINE; ares vi/vi.cpp:228-234). */
        out->vcount     = 0;
        out->vcount_src = IJIM_OSVI_VSRC_FRAMEZERO;
        /* field = VI_CONTROL bit6 serrate (the interlace CONFIGURATION):
         * ares n64/vi/vi.hpp:39, io.cpp:5-16, vi.cpp:166 (all cited header). */
        out->field      = (int)((ctrl >> 6) & 1u);
        out->field_src  = IJIM_OSVI_FSRC_SERRATE;
    } else {
        say(why, why_cap, "L-UNMODELED-SOURCE: VI_V_CURRENT read refused with "
            "undecided code %s (only DENY-UNMODELED-STATE has a declared law)",
            ijim_devwin_rc_name(rc));
        return IJIM_OSVI_REFUSE_L_UNMODELED_SOURCE;
    }

    /* RANGE LAW (sdr_schema.json:36): scored by range only cross-side, but
     * ours-side it is a hard structural law: 0 <= vcount <= 524. */
    if (out->vcount > IJIM_OSVI_VCOUNT_MAX) {
        say(why, why_cap, "L-VCOUNT-RANGE: vcount %" PRIu64 " outside 0..524", out->vcount);
        return IJIM_OSVI_REFUSE_L_VCOUNT_RANGE;
    }

    out->tick_value  = w->frame;      /* kind "vi_frame": key == frame (L law) */
    out->vi_frame    = w->frame;
    out->origin_phys = w->origin;
    out->width_px    = w->width;
    return IJIM_OSVI_RC_OK;
}

/* =============================== serialize =============================== */
int ijim_osvi_format(const ijim_osvi_sample_t *s, char *buf, size_t cap)
{
    if (!s || !buf) return -1;
    int n = snprintf(buf, cap,
        "{\"schema_version\":%u,\"record_type\":\"vi_sample\","
        "\"tick_key\":{\"kind\":\"vi_frame\",\"value\":%" PRIu64 "},"
        "\"vi_frame\":%" PRIu64 ",\"origin_phys\":%" PRIu64 ","
        "\"width_px\":%" PRIu64 ",\"vcount\":%" PRIu64 ",\"field\":%d}",
        (unsigned)IJIM_OSVI_SCHEMA_VERSION,
        s->tick_value, s->vi_frame, s->origin_phys, s->width_px,
        s->vcount, s->field);
    if (n < 0 || (size_t)n >= cap) return -1;
    return n;
}

int ijim_osvi_serialize(const ijim_osvi_sample_t *recs, int n,
                        char *buf, size_t cap)
{
    if (n < 0 || (n > 0 && (!recs || !buf))) return -1;
    size_t off = 0;
    char line[256];
    for (int i = 0; i < n; i++) {
        int ln = ijim_osvi_format(&recs[i], line, sizeof(line));
        if (ln < 0) return -2;
        if (off + (size_t)ln + 2 > cap) return -1; /* +1 LF +1 NUL headroom */
        memcpy(buf + off, line, (size_t)ln);
        off += (size_t)ln;
        buf[off++] = '\n';
    }
    buf[off] = '\0';
    return (int)off;
}

/* =============================== line check ============================== */
/* Minimal fixed-schema JSON-line parser. Grammar accepted (and required) is
 * exactly what ijim_osvi_format emits PLUS tolerance for extra members —
 * mirroring sdr_validator.py, which ignores unknown members except the
 * host-derived (R2) and bulk-payload (R1) name lists (sdr_validator.py:62-64,
 * 108-111). Strictness we ADD is L-* only. */
typedef struct {
    const char *p;
} cur_t;

static void skip_ws(cur_t *c) { while (*c->p == ' ' || *c->p == '\t') c->p++; }

static int expect(cur_t *c, char ch) { skip_ws(c); if (*c->p != ch) return 0; c->p++; return 1; }

/* Read a quoted string into out (cap bytes, truncated flag on overflow). */
static int read_str(cur_t *c, char *out, size_t cap, int *truncated)
{
    skip_ws(c);
    if (*c->p != '"') return 0;
    c->p++;
    size_t k = 0;
    while (*c->p && *c->p != '"') {
        if (*c->p == '\\' && c->p[1]) c->p++; /* consume escape char + next */
        if (k + 1 < cap) out[k++] = *c->p;
        else *truncated = 1;
        c->p++;
    }
    out[k] = '\0';
    if (*c->p != '"') return 0;
    c->p++;
    return 1;
}

/* Read a JSON integer (optionally negative) strictly. */
static int read_int(cur_t *c, long long *out)
{
    skip_ws(c);
    char *end = NULL;
    long long v = strtoll(c->p, &end, 10);
    if (end == c->p) return 0;
    const char *q = end;
    while (*q == ' ' || *q == '\t') q++;
    if (*q != ',' && *q != '}' && *q != '\0') return 0; /* trailing garbage */
    c->p = q;
    *out = v;
    return 1;
}

/* member value categories */
typedef enum { MV_NONE = 0, MV_INT, MV_STR, MV_OBJ } mv_t;

ijim_osvi_rc_t ijim_osvi_line_check(const char *line, char *why, size_t why_cap)
{
    static const char *HOST_MEMBERS[] = { "host_wallclock", "wallclock",
        "host_time", "unix_ts", "pid", NULL };   /* sdr_validator.py:62-64 */
    static const char *BULK_MEMBERS[] = { "payload_b64", "raw_bytes",
        "bytes_hex_dump", "dump", NULL };        /* sdr_validator.py:108-111 */

    if (!line) { say(why, why_cap, "R5_UNKNOWN_SHAPE: null line"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    cur_t c = { line };
    if (!expect(&c, '{')) { say(why, why_cap, "R5_UNKNOWN_SHAPE: line is not a JSON object"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }

    int seen_schema = 0, seen_rtype = 0, seen_tk = 0, seen_frame = 0,
        seen_origin = 0, seen_width = 0, seen_vc = 0, seen_field = 0;
    long long schema_v = -1, tk_value = -1, vi_frame = -1, origin = 0,
              width = -1, vcount = -1, field = -9;
    char tk_kind[32] = ""; char rtype[64] = "";
    int tk_value_is_int = 0;

    skip_ws(&c);
    if (*c.p == '}') { say(why, why_cap, "R5_UNKNOWN_SHAPE: empty object"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }

    for (;;) {
        char key[64]; int trunc = 0;
        if (!read_str(&c, key, sizeof(key), &trunc))
            { say(why, why_cap, "R5_UNKNOWN_SHAPE: member key parse"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
        if (!expect(&c, ':'))
            { say(why, why_cap, "R5_UNKNOWN_SHAPE: ':' after key %s", key); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
        skip_ws(&c);

        /* Host-derived and bulk-payload member NAMES refuse regardless of
         * value (this is where planted host-time / bulk-dump defects die). */
        for (int i = 0; HOST_MEMBERS[i]; i++)
            if (strcmp(key, HOST_MEMBERS[i]) == 0) {
                say(why, why_cap, "R2_NON_TICK_KEY: host-derived member '%s' present", key);
                return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY;
            }
        for (int i = 0; BULK_MEMBERS[i]; i++)
            if (strcmp(key, BULK_MEMBERS[i]) == 0) {
                say(why, why_cap, "R1_BULK_DUMP: payload-shaped member '%s' present", key);
                return IJIM_OSVI_REFUSE_R1_BULK_DUMP;
            }

        mv_t kind = MV_NONE; long long iv = 0; char sv[64] = ""; int st = 0;
        if (*c.p == '{') {
            kind = MV_OBJ;
            if (*c.p != '{') return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE;
            c.p++;
            if (strcmp(key, "tick_key") != 0) {
                /* unknown nested object: skip to matching brace (tolerated member) */
                int depth = 1;
                while (*c.p && depth > 0) { depth += (*c.p == '{') - (*c.p == '}'); if (*c.p) c.p++; }
                if (depth != 0) { say(why, why_cap, "R5_UNKNOWN_SHAPE: unbalanced braces"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
            } else {
                for (;;) {
                    char ik[32]; int it = 0;
                    if (!read_str(&c, ik, sizeof(ik), &it) || !expect(&c, ':'))
                        { say(why, why_cap, "R2_NON_TICK_KEY: tick_key member parse"); return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY; }
                    skip_ws(&c);
                    if (*c.p == '"') { if (!read_str(&c, tk_kind, sizeof(tk_kind), &it))
                        { say(why, why_cap, "R2_NON_TICK_KEY: tick_key.kind string parse"); return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY; } }
                    else if (!read_int(&c, &tk_value))
                        { say(why, why_cap, "R2_NON_TICK_KEY: tick_key.value int parse"); return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY; }
                    else tk_value_is_int = 1;
                    skip_ws(&c);
                    if (*c.p == ',') { c.p++; continue; }
                    if (*c.p == '}') { c.p++; break; }
                    say(why, why_cap, "R2_NON_TICK_KEY: tick_key object structure"); return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY;
                }
            }
        } else if (*c.p == '"') {
            kind = MV_STR;
            if (!read_str(&c, sv, sizeof(sv), &st))
                { say(why, why_cap, "R5_UNKNOWN_SHAPE: string value parse for %s", key); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
        } else {
            kind = MV_INT;
            if (!read_int(&c, &iv))
                { say(why, why_cap, "R5_UNKNOWN_SHAPE: int value parse for %s", key); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
        }

        if (strcmp(key, "schema_version") == 0) { seen_schema = 1; if (kind != MV_INT) { say(why, why_cap, "R5_UNKNOWN_SHAPE: schema_version not int"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; } schema_v = iv; }
        else if (strcmp(key, "record_type") == 0)  { seen_rtype = 1; if (kind != MV_STR) { say(why, why_cap, "R5_UNKNOWN_SHAPE: record_type not string"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; } snprintf(rtype, sizeof(rtype), "%s", sv); }
        else if (strcmp(key, "tick_key") == 0)     { seen_tk = 1; if (kind != MV_OBJ) { say(why, why_cap, "R2_NON_TICK_KEY: tick_key not an object"); return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY; } }
        else if (strcmp(key, "vi_frame") == 0)     { seen_frame = 1; if (kind != MV_INT) { say(why, why_cap, "R5_UNKNOWN_SHAPE: vi_frame not int"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; } vi_frame = iv; }
        else if (strcmp(key, "origin_phys") == 0)  { seen_origin = 1; if (kind != MV_INT) { say(why, why_cap, "R3_BAD_ADDRESS_FORM: origin_phys not int"); return IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM; } origin = iv; }
        else if (strcmp(key, "width_px") == 0)     { seen_width = 1; if (kind != MV_INT) { say(why, why_cap, "R3_BAD_ADDRESS_FORM: width_px not int"); return IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM; } width = iv; }
        else if (strcmp(key, "vcount") == 0)       { seen_vc = 1; if (kind != MV_INT) { say(why, why_cap, "R5_UNKNOWN_SHAPE: vcount not int"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; } vcount = iv; }
        else if (strcmp(key, "field") == 0)        { seen_field = 1; if (kind != MV_INT) { say(why, why_cap, "R5_UNKNOWN_SHAPE: field not int"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; } field = iv; }
        /* else: unknown member — tolerated EXCEPT the R1/R2 name lists above,
         * mirroring sdr_validator.py shape_check. */

        skip_ws(&c);
        if (*c.p == ',') { c.p++; continue; }
        if (*c.p == '}') { c.p++; break; }
        say(why, why_cap, "R5_UNKNOWN_SHAPE: trailing garbage at member boundary"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE;
    }
    skip_ws(&c);
    if (*c.p != '\0') { say(why, why_cap, "R5_UNKNOWN_SHAPE: trailing bytes after object"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }

    /* required-member law (sdr_validator.py:66-69 R5_UNKNOWN_SHAPE) */
    if (!seen_schema) { say(why, why_cap, "R5_UNKNOWN_SHAPE: missing schema_version"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (schema_v != (long long)IJIM_OSVI_SCHEMA_VERSION) { say(why, why_cap, "R5_UNKNOWN_SHAPE: schema_version=%lld != 1", schema_v); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (!seen_rtype)  { say(why, why_cap, "R5_UNKNOWN_SHAPE: missing record_type"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (strcmp(rtype, "vi_sample") != 0) { say(why, why_cap, "R5_UNKNOWN_SHAPE: record_type='%s' not vi_sample", rtype); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (!seen_tk)     { say(why, why_cap, "R2_NON_TICK_KEY: missing tick_key"); return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY; }
    if (strcmp(tk_kind, "vi_frame") != 0 && strcmp(tk_kind, "engine_tick") != 0)
        { say(why, why_cap, "R2_NON_TICK_KEY: tick_key.kind='%s' not tick-derived", tk_kind); return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY; }
    if (!tk_value_is_int || tk_value < 0) { say(why, why_cap, "R2_NON_TICK_KEY: tick_key.value missing/negative"); return IJIM_OSVI_REFUSE_R2_NON_TICK_KEY; }
    if (!seen_frame)  { say(why, why_cap, "R5_UNKNOWN_SHAPE: missing vi_frame"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (vi_frame < 1) { say(why, why_cap, "R5_UNKNOWN_SHAPE: vi_frame=%lld < 1", vi_frame); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (!seen_origin) { say(why, why_cap, "R5_UNKNOWN_SHAPE: missing origin_phys"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (origin < 0 || origin > (long long)IJIM_OSVI_ORIGIN_MAX)
        { say(why, why_cap, "R3_BAD_ADDRESS_FORM: origin_phys=%lld outside physical 0..0xFFFFFF "
           "(sign-extended/KSEG0 form on the wire)", origin); return IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM; }
    if ((origin & 7) != 0) { say(why, why_cap, "R3_BAD_ADDRESS_FORM: origin_phys=%lld not 8-byte aligned", origin); return IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM; }
    if (!seen_width)  { say(why, why_cap, "R5_UNKNOWN_SHAPE: missing width_px"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (width < 0 || width > (long long)IJIM_OSVI_WIDTH_MAX)
        { say(why, why_cap, "R3_BAD_ADDRESS_FORM: width_px=%lld outside n12 0..0xFFF", width); return IJIM_OSVI_REFUSE_R3_BAD_ADDRESS_FORM; }
    if (!seen_vc)     { say(why, why_cap, "R5_UNKNOWN_SHAPE: missing vcount"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (!seen_field)  { say(why, why_cap, "R5_UNKNOWN_SHAPE: missing field"); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }
    if (field != 0 && field != 1) { say(why, why_cap, "R5_UNKNOWN_SHAPE: field=%lld not in {0,1}", field); return IJIM_OSVI_REFUSE_R5_UNKNOWN_SHAPE; }

    /* L-KEY-IDENTITY (lane-declared): a vi_frame-keyed record's key IS its
     * frame; an off-by-one frame index against its own key dies here. */
    if (strcmp(tk_kind, "vi_frame") == 0 && vi_frame != tk_value)
        { say(why, why_cap, "L-KEY-IDENTITY: vi_frame=%lld != tick_key.value=%lld", vi_frame, tk_value); return IJIM_OSVI_REFUSE_L_KEY_IDENTITY; }

    /* L-VCOUNT-RANGE (lane-declared hardening of sdr_schema.json:36): */
    if (vcount < (long long)IJIM_OSVI_VCOUNT_MIN || vcount > (long long)IJIM_OSVI_VCOUNT_MAX)
        { say(why, why_cap, "L-VCOUNT-RANGE: vcount=%lld outside 0..524", vcount); return IJIM_OSVI_REFUSE_L_VCOUNT_RANGE; }

    return IJIM_OSVI_RC_OK;
}

/* =============================== chain check ============================= */
ijim_osvi_rc_t ijim_osvi_chain_check(const ijim_osvi_sample_t *recs, int n,
                                     uint64_t start_frame,
                                     char *why, size_t why_cap)
{
    if (n > 0 && !recs) { say(why, why_cap, "L-CHAIN: null records"); return IJIM_OSVI_REFUSE_L_CHAIN; }
    for (int i = 0; i < n; i++) {
        uint64_t want = start_frame + (uint64_t)i;
        if (recs[i].vi_frame != want) {
            if (i > 0 && recs[i].vi_frame == recs[i - 1].vi_frame)
                { say(why, why_cap, "L-CHAIN: DUPLICATE key %" PRIu64 " at index %d", recs[i].vi_frame, i); return IJIM_OSVI_REFUSE_L_CHAIN; }
            { say(why, why_cap, "L-CHAIN: key at index %d is %" PRIu64 ", want %" PRIu64
               " (silent truncation / reorder / skip is a refusal)", i, recs[i].vi_frame, want); return IJIM_OSVI_REFUSE_L_CHAIN; }
        }
        if (recs[i].tick_value != recs[i].vi_frame)
            { say(why, why_cap, "L-KEY-IDENTITY: index %d tick_value != vi_frame", i); return IJIM_OSVI_REFUSE_L_KEY_IDENTITY; }
    }
    return IJIM_OSVI_RC_OK;
}

/* ================================ fnv1a-64 =============================== */
uint64_t ijim_osvi_fnv1a64(const void *p, size_t n)
{
    /* Parameters per the FNV-1a 64-bit reference the schema's witness-algorithm
     * citation names (sdr_schema.json:57 -> emit_tables.py:15 fnv1a-64). */
    uint64_t h = 14695981039346656037ULL; /* FNV-1a 64-bit offset basis */
    const uint8_t *b = (const uint8_t *)p;
    for (size_t i = 0; i < n; i++) { h ^= (uint64_t)b[i]; h *= 1099511628211ULL; }
    return h;
}
