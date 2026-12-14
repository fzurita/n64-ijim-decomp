/* MATCHING TIER-1 GROUP TU (2 fns): proutSprintf + sprintf
   union 0x40041400..0x4004147c (124 B, profile=ido53_o2_mul, single link slot at head VMA) */
/* libultra: src/libc/sprintf.c (proutSprintf, sprintf) */

typedef unsigned size_t;
typedef char *va_list;

extern void *memcpy(void *, const void *, size_t);
extern int _Printf(void *pfn(void *, const char *, size_t), void *arg, const char *fmt, va_list ap);

/* --- member 0 (head): proutSprintf --- */

void *proutSprintf(void *dst, const char *buf, size_t n) {
    return (char *)memcpy(dst, buf, n) + n;
}

/* --- member 1: sprintf --- */
/* ultralib: src/libc/sprintf.c (iso:sprintf, BUILD_VERSION=9) */

int sprintf(char *s, const char *fmt, ...) {
    int ans;
    va_list ap;
    (ap = ((va_list)&fmt + sizeof(fmt)));
    ans = _Printf(proutSprintf, s, fmt, ap);
    if (ans >= 0) {
        s[ans] = 0;
    }
    return ans;
}
