/* MATCHING TIER-1 GROUP TU (10 fns): __ull_rshift + __ull_rem + __ull_div + __ll_lshift + __ll_rem + __ll_div + __ll_mul + __ull_divremi + __ll_mod + __ll_rshift
   union 0x4003e180..0x4003e440 (704 B, profile=ido53_o1_m3, single link slot at head VMA) */
/* --- member 0 (head): __ull_rshift --- */
/* ultralib: src/libc/ll.c (iso:__ull_rshift, BUILD_VERSION=9) */
extern unsigned long long __ull_rem(unsigned long long dividend, unsigned long long divisor);
extern unsigned long long __ull_div(unsigned long long dividend, unsigned long long divisor);
extern unsigned long long __ll_lshift(unsigned long long value, unsigned long long shift);
extern unsigned long long __ll_rem(unsigned long long dividend, long long divisor);
extern long long __ll_div(long long dividend, long long divisor);
extern unsigned long long __ll_mul(unsigned long long lhs, unsigned long long rhs);
extern void __ull_divremi(unsigned long long* div, unsigned long long* rem, unsigned long long dividend, unsigned short divisor);
extern long long __ll_mod(long long dividend, long long divisor);
extern long long __ll_rshift(long long value, long long shift);
extern unsigned long long __ull_rshift(unsigned long long value, unsigned long long shift);
unsigned long long __ull_rshift(unsigned long long value, unsigned long long shift) {
    return value >> shift;
}


/* --- member 1: __ull_rem --- */
/* ultralib: src/libc/ll.c (iso:__ull_rem, BUILD_VERSION=9) */
unsigned long long __ull_rem(unsigned long long dividend, unsigned long long divisor) {
    return dividend % divisor;
}


/* --- member 2: __ull_div --- */
/* ultralib: src/libc/ll.c (iso:__ull_div, BUILD_VERSION=9) */
unsigned long long __ull_div(unsigned long long dividend, unsigned long long divisor) {
    return dividend / divisor;
}


/* --- member 3: __ll_lshift --- */
/* ultralib: src/libc/ll.c (iso:__ll_lshift, BUILD_VERSION=9) */
unsigned long long __ll_lshift(unsigned long long value, unsigned long long shift) {
    return value << shift;
}


/* --- member 4: __ll_rem --- */
/* ultralib: src/libc/ll.c (iso:__ull_rem, BUILD_VERSION=9) */
unsigned long long __ll_rem(unsigned long long dividend, long long divisor) {
    return dividend % divisor;
}


/* --- member 5: __ll_div --- */
/* ultralib: src/libc/ll.c (iso:__ll_div, BUILD_VERSION=9) */
long long __ll_div(long long dividend, long long divisor) {
    return dividend / divisor;
}


/* --- member 6: __ll_mul --- */
/* ultralib: src/libc/ll.c (iso:__ll_mul, BUILD_VERSION=9) */
unsigned long long __ll_mul(unsigned long long lhs, unsigned long long rhs) {
    return lhs * rhs;
}


/* --- member 7: __ull_divremi --- */
/* ultralib: src/libc/ll.c (iso:__ull_divremi, BUILD_VERSION=9) */
void __ull_divremi(unsigned long long* div, unsigned long long* rem, unsigned long long dividend, unsigned short divisor) {
    *div = dividend / divisor;
    *rem = dividend % divisor;
}


/* --- member 8: __ll_mod --- */
/* ultralib: src/libc/ll.c (iso:__ll_mod, BUILD_VERSION=9) */
long long __ll_mod(long long dividend, long long divisor) {
    long long tmp = dividend % divisor;
    if ((tmp < 0 && divisor > 0) || (tmp > 0 && divisor < 0)) {
        tmp += divisor;
    }
    return tmp;
}


/* --- member 9: __ll_rshift --- */
/* ultralib: src/libc/ll.c (iso:__ll_rshift, BUILD_VERSION=9) */
long long __ll_rshift(long long value, long long shift) {
    return value >> shift;
}

