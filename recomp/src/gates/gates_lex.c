/* ijim_v2 — code-aware C lexer implementation. See gates_lex.h for contract.
 * COMPILED VIA TEXTUAL INCLUSION from gates.c (unity-style). Do NOT add this
 * file to CMakeLists separately — that would duplicate symbols. */
#include "gates_lex.h"

const char *ijim_lex_code_str(ijim_lex_code_t c) {
    switch (c) {
        case IJIM_LEX_OK:                       return "OK";
        case IJIM_LEX_UNTERMINATED_BLOCK_COMMENT: return "UNTERMINATED_BLOCK_COMMENT";
        case IJIM_LEX_UNTERMINATED_STRING:      return "UNTERMINATED_STRING";
        case IJIM_LEX_UNTERMINATED_CHAR:        return "UNTERMINATED_CHAR";
        case IJIM_LEX_RAW_NEWLINE_IN_STRING:    return "RAW_NEWLINE_IN_STRING";
        case IJIM_LEX_RAW_NEWLINE_IN_CHAR:      return "RAW_NEWLINE_IN_CHAR";
        default:                                return "?";
    }
}

typedef enum { M_CODE, M_LINE, M_BLOCK, M_STRING, M_CHAR } mode_t_;

void ijim_lex_transform(const char *in, size_t len, int strip_strings,
                        char *out, ijim_lex_report_t *report) {
    if (report) { report->code = IJIM_LEX_OK; report->error_line = 0; }

    mode_t_ m = M_CODE;
    size_t i = 0;
    int line = 1;
    int err_recorded = 0;

    /* Record the first malformed construct only (keeps the report stable).
     * NOTE: the macro parameter is named `ecode`, NOT `code`, because the
     * preprocessor would otherwise substitute it into `report->code`. */
    #define RECORD(ecode) do {                                  \
        if (!err_recorded && report) {                          \
            report->code = (ecode);                             \
            report->error_line = line;                          \
        }                                                     \
        err_recorded = 1;                                       \
    } while (0)

    while (i < len) {
        char c = in[i];

        switch (m) {
        case M_CODE:
            if (c == '/' && i + 1 < len && in[i+1] == '/') {
                out[i] = ' '; out[i+1] = ' ';
                m = M_LINE; i += 2; continue;
            }
            if (c == '/' && i + 1 < len && in[i+1] == '*') {
                out[i] = ' '; out[i+1] = ' ';
                m = M_BLOCK; i += 2; continue;
            }
            if (c == '"') { out[i] = '"'; m = M_STRING; i++; continue; }
            if (c == '\'') { out[i] = '\''; m = M_CHAR; i++; continue; }
            out[i] = c;
            if (c == '\n') line++;
            i++;
            continue;

        case M_LINE:
            if (c == '\n') { out[i] = '\n'; line++; m = M_CODE; i++; continue; }
            out[i] = ' '; i++; continue;

        case M_BLOCK:
            if (c == '*' && i + 1 < len && in[i+1] == '/') {
                out[i] = ' '; out[i+1] = ' ';
                m = M_CODE; i += 2; continue;
            }
            if (c == '\n') { out[i] = '\n'; line++; i++; continue; }
            out[i] = ' '; i++; continue;

        case M_STRING:
            if (c == '\\') {
                /* Escape: the backslash consumes the next character. A
                 * backslash-newline is a legal line continuation (NOT raw). */
                if (i + 1 < len) {
                    if (in[i+1] == '\n') {
                        if (strip_strings) { out[i] = ' '; out[i+1] = ' '; }
                        else               { out[i] = '\\'; out[i+1] = '\n'; }
                        line++;
                    } else {
                        if (strip_strings) { out[i] = ' '; out[i+1] = ' '; }
                        else               { out[i] = '\\'; out[i+1] = in[i+1]; }
                    }
                    i += 2;
                } else {
                    /* trailing backslash at EOF: unterminated string */
                    out[i] = strip_strings ? ' ' : '\\';
                    i++;
                }
                continue;
            }
            if (c == '"') { out[i] = '"'; m = M_CODE; i++; continue; }
            if (c == '\n') {
                /* Raw newline inside a string literal: illegal C. Record loud,
                 * then RECOVER by ending the literal so the rest is scanned. */
                RECORD(IJIM_LEX_RAW_NEWLINE_IN_STRING);
                out[i] = '\n'; line++; m = M_CODE; i++; continue;
            }
            out[i] = strip_strings ? ' ' : c;
            i++;
            continue;

        case M_CHAR:
            if (c == '\\') {
                if (i + 1 < len) {
                    if (in[i+1] == '\n') {
                        if (strip_strings) { out[i] = ' '; out[i+1] = ' '; }
                        else               { out[i] = '\\'; out[i+1] = '\n'; }
                        line++;
                    } else {
                        if (strip_strings) { out[i] = ' '; out[i+1] = ' '; }
                        else               { out[i] = '\\'; out[i+1] = in[i+1]; }
                    }
                    i += 2;
                } else {
                    out[i] = strip_strings ? ' ' : '\\';
                    i++;
                }
                continue;
            }
            if (c == '\'') { out[i] = '\''; m = M_CODE; i++; continue; }
            if (c == '\n') {
                RECORD(IJIM_LEX_RAW_NEWLINE_IN_CHAR);
                out[i] = '\n'; line++; m = M_CODE; i++; continue;
            }
            out[i] = strip_strings ? ' ' : c;
            i++;
            continue;
        }
    }

    /* EOF: if we are still inside a comment/literal, it was never closed.
     * This is the silent-skip trap: a naive scanner would treat the whole tail
     * as comment and MISS any real construct after the opener. We record it so
     * the gate fails loud. */
    if (m == M_BLOCK) RECORD(IJIM_LEX_UNTERMINATED_BLOCK_COMMENT);
    else if (m == M_STRING) RECORD(IJIM_LEX_UNTERMINATED_STRING);
    else if (m == M_CHAR)   RECORD(IJIM_LEX_UNTERMINATED_CHAR);

    out[len] = '\0';
    #undef RECORD
}
