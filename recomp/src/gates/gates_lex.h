/* ijim_v2 — code-aware C lexer for the static compliance gates.
 *
 * WHY THIS EXISTS
 * --------------
 * The v2 static gates (G-KNOB-ZERO, G-SIGNAL-ZERO, G-CLOCK-PURE) originally
 * matched banned tokens against RAW SOURCE TEXT. That means a *comment* or a
 * *string literal* that merely MENTIONS a forbidden construct (e.g. a header
 * note "upstream would SIGSEGV here") trips the gate identically to actually
 * implementing it. That is a measurement defect: it forces authors to write
 * around vocabulary instead of writing truthfully, and it trains people to
 * ignore a red gate. This lexer strips comments and (optionally) string/char
 * literal interiors BEFORE token matching, so the gates see CODE, not prose.
 *
 * WHAT IT DOES
 * ------------
 * ijim_lex_transform() walks the input as a small state machine over the C
 * lexical modes and writes an output buffer of the SAME LENGTH in which:
 *   - line comments   (slash-slash ... newline)  -> spaces (newline preserved)
 *   - block comments  (slash-star ... star-slash) -> spaces (newline preserved)
 *   - string interiors ("...")      -> spaces IF strip_strings != 0
 *   - char  interiors ('...')       -> spaces IF strip_strings != 0
 * Code bytes (everything outside those modes) are copied through unchanged, so
 * a needle's byte offsets inside real code are preserved and a needle can never
 * be "reassembled" across a stripped region.
 *
 * The delimiters themselves (the quotes) are KEPT; only the interior is
 * blanked. None of the SIGNAL/CLOCK needles contain a quote, so keeping the
 * delimiter is harmless and keeps the buffer visually aligned with the source.
 *
 * MODE CORRECTNESS (the cases a naive prefix test gets wrong):
 *   - a slash-slash inside a block comment is just text (block mode only exits
 *     on star-slash).
 *   - a slash-star inside a line comment is just text (line mode only exits on
 *     newline).
 *   - a slash-slash or slash-star inside a string/char literal is just text
 *     (literal mode only exits on the matching unescaped delimiter).
 *   - Escape sequences inside literals: "\\"" and "\\\\" do NOT terminate the
 *     literal; a backslash consumes the next character.
 *   - A backslash-newline inside a literal is a legal line-continuation and is
 *     NOT flagged as malformed.
 *
 * LOUD-FAIL (the anti-silent-skip contract)
 * ----------------------------------------
 * A malformed construct is recorded in the report and the caller MUST treat it
 * as a hard gate failure. This is the class of bug that has repeatedly burned
 * this campaign: an unterminated block comment that, if naively "skipped to
 * EOF", would silently hide every real construct that followed it. Here:
 *   - unterminated block comment at EOF -> IJIM_LEX_UNTERMINATED_BLOCK_COMMENT
 *   - unterminated string at EOF        -> IJIM_LEX_UNTERMINATED_STRING
 *   - unterminated char at EOF          -> IJIM_LEX_UNTERMINATED_CHAR
 *   - a raw (non-escaped) newline inside a string/char literal (illegal in C,
 *     since C has no multi-line string literals) -> RAW_NEWLINE_* ; the lexer
 *     RECOVERS by treating the newline as ending the literal so the rest of
 *     the file is still scanned (never silently skipped), but the error is
 *     recorded so the gate fails loud.
 *
 * FALSE-POSITIVE BIAS
 * -------------------
 * This lexer is deliberately conservative in the SAFE direction: when it cannot
 * prove a region is prose, it leaves the bytes as code so a banned token there
 * still trips. It never invents a "this was only a comment" excuse. The only
 * thing it removes is text it can PROVE is a comment or (when asked) a literal.
 */
#ifndef IJIM_GATES_LEX_H
#define IJIM_GATES_LEX_H

#include <stddef.h>

typedef enum {
    IJIM_LEX_OK = 0,
    IJIM_LEX_UNTERMINATED_BLOCK_COMMENT,
    IJIM_LEX_UNTERMINATED_STRING,
    IJIM_LEX_UNTERMINATED_CHAR,
    IJIM_LEX_RAW_NEWLINE_IN_STRING,
    IJIM_LEX_RAW_NEWLINE_IN_CHAR
} ijim_lex_code_t;

typedef struct {
    ijim_lex_code_t code;   /* OK, or the FIRST malformed construct seen */
    int error_line;         /* 1-based line of that construct (0 when OK) */
} ijim_lex_report_t;

/* Transform in[0..len) into out (out must be at least len+1 bytes; the result
 * is NUL-terminated and has the same visible length as the input). When
 * strip_strings != 0, string/char literal INTERIORS are blanked too; when 0,
 * literals are still lexed (so their contents are not mistaken for comments)
 * but their bytes are preserved. report is always written. */
void ijim_lex_transform(const char *in, size_t len, int strip_strings,
                        char *out, ijim_lex_report_t *report);

const char *ijim_lex_code_str(ijim_lex_code_t c);

#endif /* IJIM_GATES_LEX_H */
