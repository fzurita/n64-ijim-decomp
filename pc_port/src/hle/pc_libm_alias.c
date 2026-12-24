/* pc_libm_alias.c — SN/GNU libm underscored names -> host libm.
 *
 * Matched callers invoke __cosf/__sinf (SN libm naming). The matched
 * bodies (math_cos.c/math_sin.c) define them under the macro-renamed
 * names math_cos/math_sin after the T10 weak-pragma strip, so the
 * underscored entry points are satisfied here from host libm. */
#include <math.h>
#ifdef _WIN32
/* [pcWinDeploy] Legacy BSD string symbols the matched guest-libc TUs
 * reference (glibc provides them; MinGW-w64 does not link them).
 * Exact host equivalents; WIN32-only so Linux keeps glibc's. */
#include <stddef.h>
#include <string.h>
void bzero(void *s, size_t n) {
    memset(s, 0, n);
}
int bcmp(const void *a, const void *b, size_t n) {
    return memcmp(a, b, n);
}
void bcopy(const void *src, void *dst, size_t n) {
    memmove(dst, src, n);
}
#endif

float __cosf(float x);
float __sinf(float x);

float __cosf(float x) {
    return cosf(x);
}
float __sinf(float x) {
    return sinf(x);
}
float math_cos(float x) {
    return cosf(x);
}
float math_sin(float x) {
    return sinf(x);
}

/* sqrtf — bare-sqrt alias demanded by matched TUs (the F5 intrinsics
 * header route is stripped host-side, T8). Route through double sqrt
 * (the sqrt symbol, not sqrtf, so no self-recursion); float result is
 * the correctly rounded bare sqrt.s value for all practical inputs. */
float sqrtf(float x) {
    return (float)sqrt((double)x);
}
