/* ijim_v2 — self-contained SHA-256 (FIPS 180-4).
 *
 * The gate harness needs a deterministic content digest to back every PASS with
 * a WITNESS of exactly which files were consumed (the campaign's "no silent
 * green" rule: a PASS with no witness digest is impossible). We cannot link
 * OpenSSL in this hermetic, network-free, -j1 substrate, so a compact
 * public-domain-style SHA-256 lives here. Correctness is pinned by the battery
 * in tests/test_gates_codeaware.c against the two canonical FIPS vectors
 * ("" and "abc"); if those match, the primitive is trusted.
 *
 * This file lives under src/gates/ and is therefore EXCLUDED from the gate's own
 * tree scan (skip_path("gates")) — a linter does not lint its own rule engine.
 */
#ifndef IJIM_SHA256_H
#define IJIM_SHA256_H

#include <stddef.h>

/* Compute the SHA-256 of data[0..len) and write 64 lowercase hex chars + NUL
 * into out_hex (which must be at least 65 bytes). */
void ijim_sha256_hex(const void *data, size_t len, char out_hex[65]);

#endif /* IJIM_SHA256_H */
