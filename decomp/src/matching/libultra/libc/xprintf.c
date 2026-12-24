/* MATCHING TIER-1 GROUP TU (2 fns): _Putfld + _Printf
   union 0x40043000..0x40043cb8 (3256 B, profile=ido53_o3_mul, single link slot at head VMA) */
/* ultralib: src/libc/xprintf.c (premerged 2 fns, BUILD_VERSION=9) */
typedef unsigned size_t;
void *memccpy(void *,void *,int,size_t);
void *memchr(void *,int,size_t);
int memcmp(const void *,const void *,size_t);
void *memcpy(void *,const void *,size_t);
int memicmp(void *,void *,size_t);
void *memmove(void *,void *,size_t);
void *memset(void *,int,size_t);
void movmem(void *,void *,unsigned);
void setmem(void *,unsigned,int);
char *stpcpy(char *,const char *);
char *strcat(char *,const char *);
char *strchr(const char *,int);
int strcmp(const char *,const char *);
char *strcpy(char *,const char *);
size_t strcspn(const char *,const char *);
char *strdup(const char *);
char *strerror(int);
int stricmp(const char *,const char *);
size_t strlen(const char *);
char *strlwr(char *);
char *strncat(char *,const char *,size_t);
int strncmp(const char *,const char *,size_t);
char *strncpy(char *,const char *,size_t);
int strnicmp(const char *,const char *,size_t);
char *strnset(char *,int,size_t);
char *strpbrk(const char *,const char *);
char *strrchr(const char *,int);
char *strrev(char *);
char *strset(char *,int);
size_t strspn(const char *,const char *);
char *strstr(const char *,const char *);
char *strtok(char *,const char *);
char *strupr(char *);
typedef char *va_list;
typedef struct DIV_T {
 int quot;
 int rem;
} div_t;
typedef struct LDIV_T {
 long quot;
 long rem;
} ldiv_t;
typedef struct lldiv_t
{
    long long quot;
    long long rem;
} lldiv_t;
int rand(void);
void srand(unsigned);
int abs(int);
long labs(long);
div_t div(int,int);
ldiv_t ldiv(long,long);
lldiv_t lldiv(long long, long long);
int atoi(const char *);
long atol(const char *);
long strtol(const char *,char **,int);
unsigned long strtoul(const char *,char **,int);
char *itoa(int,char *,int);
char *ltoa(long,char *,int);
char *ultoa(unsigned long,char *,int);
double atof(const char *);
double strtod(const char *,char **);
void qsort(void *,size_t,size_t,int (*)(const void *,const void *));
void *bsearch(const void *,const void *,size_t,size_t,int (*)(const void *,const void *));
void *malloc(size_t);
void *calloc(size_t,size_t);
void *realloc(void *,size_t);
void free(void *);
void exit(int);
void abort(void);
typedef double ldouble;
typedef struct {
              union {
                  long long ll;
                  ldouble ld;
    } v;
              unsigned int s;
              int n0;
               int nz0;
               int n1;
               int nz1;
               int n2;
               int nz2;
               int prec;
               int width;
               size_t nchar;
               unsigned int flags;
               char qual;
} _Pft;
int _Printf(void* pfn(void*,const char*,size_t), void *arg, const char *fmt, va_list ap);
void _Litob(_Pft *px, char code);
void _Ldtob(_Pft* px, char code);
#ident "$Revision: 1.34 $"
#ident "$Revision: 1.5 $"
#ident "$Revision: 1.23 $"
static char spaces[] = "                                ";
static char zeroes[] = "00000000000000000000000000000000";
static void _Putfld(_Pft *px, va_list *pap, char code, char *ac);
int _Printf(void* pfn(void*,const char*,size_t), void *arg, const char *fmt, va_list ap) {
    _Pft x;
    x.nchar = 0;
    while (1) {
        const char *s;
        char c;
        const char *t;
        static const char fchar[] = {' ', '+', '-', '#', '0', '\0'};
        static const unsigned int fbit[] = {1, 2, 4, 8, 16, 0};
        char ac[32];
        s = fmt;
        for (c = *s; c != 0 && c != '%';) {
            c = *++s;
        }
        if (0 < (s - fmt)) {
            if ((arg = (*pfn)(arg, fmt, s - fmt)) != 0) {
                x.nchar += (s - fmt);
            } else {
                return x.nchar;
            }
        }
        ;
        if (c == 0) {
            return x.nchar;
        }
        fmt = ++s;
        for (x.flags = 0; (t = strchr(fchar, *s)) != 0; s++) {
            x.flags |= fbit[t - fchar];
        }
        if (*s == '*') {
            x.width = ((int *)(((__builtin_classof(int) == 1 && __builtin_alignof(int) == sizeof(double)) ? ((((long)ap & 0x1) ? (ap = (char *)((long)ap + 7), (char *)((long)ap - 6 - 0x10)) : (((long)ap & 0x2) ? (ap = (char *)((long)ap + 10), (char *)((long)ap - 24 - 0x10)) : (((ap) = (char *)(((unsigned int)(((char *)ap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)ap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int))))))) : (((ap) = (char *)(((unsigned int)(((char *)ap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)ap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int)))))))[-1];
            if (x.width < 0) {
                x.width = -x.width;
                x.flags |= 4;
            }
            s++;
        } else
            for (x.width = 0; ((*s >= '0' && *s <= '9')); ++s) {
                if (x.width < 999) {
                    x.width = x.width * 10 + *s - '0';
                }
            }
            ;
        if (*s != '.') {
            x.prec = -1;
        } else if (*++s == '*') {
            x.prec = ((int *)(((__builtin_classof(int) == 1 && __builtin_alignof(int) == sizeof(double)) ? ((((long)ap & 0x1) ? (ap = (char *)((long)ap + 7), (char *)((long)ap - 6 - 0x10)) : (((long)ap & 0x2) ? (ap = (char *)((long)ap + 10), (char *)((long)ap - 24 - 0x10)) : (((ap) = (char *)(((unsigned int)(((char *)ap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)ap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int))))))) : (((ap) = (char *)(((unsigned int)(((char *)ap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)ap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int)))))))[-1];
            ++s;
        } else
            for (x.prec = 0; ((*s >= '0' && *s <= '9')); s++) {
                if (x.prec < 999)
                    x.prec = x.prec * 10 + *s - '0';
            }
        x.qual = strchr("hlL", *s) ? *s++ : '\0';
        if (x.qual == 'l' && *s == 'l') {
            x.qual = 'L';
            ++s;
        }
        _Putfld(&x, &ap, *s, ac);
        x.width -= x.n0 + x.nz0 + x.n1 + x.nz1 + x.n2 + x.nz2;
       {
            if (!(x.flags & 4)) {
                int i, j;
                if (0 < (x.width))
                {
                    i, j = x.width;
                    for (; 0 < j; j -= i)
                    {
                        i = ((sizeof(spaces) - 1)) < (unsigned int)j ? (int)((sizeof(spaces) - 1)) : j;
                        if (0 < (i)) {
                            if ((arg = (*pfn)(arg, spaces, i)) != 0) {
                                x.nchar += (i);
                            } else {
                                return x.nchar;
                            }
                        }
                        ;
                    }
                }
            }
            if (0 < (x.n0)) {
                if ((arg = (*pfn)(arg, ac, x.n0)) != 0) {
                    x.nchar += (x.n0);
                } else {
                    return x.nchar;
                }
            }
            ;
            if (0 < (x.nz0)) {
                int i, j = (x.nz0); for (; 0 < j; j -= i) {
                    i = ((sizeof(spaces) - 1)) < (unsigned int)j ? (int)((sizeof(spaces) - 1)) : j; if (0 < (i)) {
                        if ((arg = (*pfn)(arg, zeroes, i)) != 0) {
                            x.nchar += (i);
                        } else {
                            return x.nchar;
                        }
                    };
                }
            }
            if (0 < (x.n1)) {
                if ((arg = (*pfn)(arg, (char *)(unsigned int)x.s, x.n1)) != 0) {
                    x.nchar += (x.n1);
                } else {
                    return x.nchar;
                }
            }
            ;
            if (0 < (x.nz1)) {
                int i, j = (x.nz1); for (; 0 < j; j -= i) {
                    i = ((sizeof(spaces) - 1)) < (unsigned int)j ? (int)((sizeof(spaces) - 1)) : j; if (0 < (i)) {
                        if ((arg = (*pfn)(arg, zeroes, i)) != 0) {
                            x.nchar += (i);
                        } else {
                            return x.nchar;
                        }
                    };
                }
            }
            ;
            if (0 < (x.n2)) {
                if ((arg = (*pfn)(arg, (char *)(unsigned int)x.s + x.n1, x.n2)) != 0) {
                    x.nchar += (x.n2);
                } else {
                    return x.nchar;
                }
            }
            ;
            if (0 < (x.nz2)) {
                int i, j = (x.nz2); for (; 0 < j; j -= i) {
                    i = ((sizeof(spaces) - 1)) < (unsigned int)j ? (int)((sizeof(spaces) - 1)) : j; if (0 < (i)) {
                        if ((arg = (*pfn)(arg, zeroes, i)) != 0) {
                            x.nchar += (i);
                        } else {
                            return x.nchar;
                        }
                    };
                }
            }
            ;
            if (x.flags & 4) {
                if (0 < (x.width)) {
                    int i, j = (x.width); for (; 0 < j; j -= i) {
                        i = ((sizeof(spaces) - 1)) < (unsigned int)j ? (int)((sizeof(spaces) - 1)) : j; if (0 < (i)) {
                            if ((arg = (*pfn)(arg, spaces, i)) != 0) {
                                x.nchar += (i);
                            } else {
                                return x.nchar;
                            }
                        };
                    }
                }
                ;
            }
        }
        fmt = s + 1;
    }
    return 0;
}
static void _Putfld(_Pft *px, va_list *pap, char code, char *ac) {
    px->n0 = px->nz0 = px->n1 = px->nz1 = px->n2 =
        px->nz2 = 0;
    switch (code) {
        case 'c':
            ac[px->n0++] = ((int *)(((__builtin_classof(int) == 1 && __builtin_alignof(int) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int)))))))[-1];
            break;
        case 'd':
        case 'i':
            if (px->qual == 'l') {
                px->v.ll = ((long *)(((__builtin_classof(long) == 1 && __builtin_alignof(long) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(long)) > 4 ? (__builtin_alignof(long)) : 4) - 1)) & -((__builtin_alignof(long)) > 4 ? (__builtin_alignof(long)) : 4)) + (((unsigned int)(((char *)sizeof(long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(long))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(long)) > 4 ? (__builtin_alignof(long)) : 4) - 1)) & -((__builtin_alignof(long)) > 4 ? (__builtin_alignof(long)) : 4)) + (((unsigned int)(((char *)sizeof(long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(long)))))))[-1];
            } else if (px->qual == 'L') {
                px->v.ll = ((long long *)(((__builtin_classof(long long) == 1 && __builtin_alignof(long long) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(long long)) > 4 ? (__builtin_alignof(long long)) : 4) - 1)) & -((__builtin_alignof(long long)) > 4 ? (__builtin_alignof(long long)) : 4)) + (((unsigned int)(((char *)sizeof(long long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(long long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(long long))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(long long)) > 4 ? (__builtin_alignof(long long)) : 4) - 1)) & -((__builtin_alignof(long long)) > 4 ? (__builtin_alignof(long long)) : 4)) + (((unsigned int)(((char *)sizeof(long long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(long long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(long long)))))))[-1];
            } else {
                px->v.ll = ((int *)(((__builtin_classof(int) == 1 && __builtin_alignof(int) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int)))))))[-1];
            }
            if (px->qual == 'h') {
                px->v.ll = (short)px->v.ll;
            }
            if (px->v.ll < 0) {
                ac[px->n0++] = '-';
            } else if (px->flags & 2) {
                ac[px->n0++] = '+';
            } else if (px->flags & 1) {
                ac[px->n0++] = ' ';
            }
            px->s = (unsigned int)&ac[px->n0];
            _Litob(px, code);
            break;
        case 'x':
        case 'X':
        case 'u':
        case 'o':
            if (px->qual == 'l') {
                px->v.ll = ((long *)(((__builtin_classof(long) == 1 && __builtin_alignof(long) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(long)) > 4 ? (__builtin_alignof(long)) : 4) - 1)) & -((__builtin_alignof(long)) > 4 ? (__builtin_alignof(long)) : 4)) + (((unsigned int)(((char *)sizeof(long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(long))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(long)) > 4 ? (__builtin_alignof(long)) : 4) - 1)) & -((__builtin_alignof(long)) > 4 ? (__builtin_alignof(long)) : 4)) + (((unsigned int)(((char *)sizeof(long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(long)))))))[-1];
            } else if (px->qual == 'L') {
                px->v.ll = ((long long *)(((__builtin_classof(long long) == 1 && __builtin_alignof(long long) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(long long)) > 4 ? (__builtin_alignof(long long)) : 4) - 1)) & -((__builtin_alignof(long long)) > 4 ? (__builtin_alignof(long long)) : 4)) + (((unsigned int)(((char *)sizeof(long long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(long long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(long long))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(long long)) > 4 ? (__builtin_alignof(long long)) : 4) - 1)) & -((__builtin_alignof(long long)) > 4 ? (__builtin_alignof(long long)) : 4)) + (((unsigned int)(((char *)sizeof(long long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(long long)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(long long)))))))[-1];
            } else {
                px->v.ll = ((int *)(((__builtin_classof(int) == 1 && __builtin_alignof(int) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4) - 1)) & -((__builtin_alignof(int)) > 4 ? (__builtin_alignof(int)) : 4)) + (((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(int)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(int)))))))[-1];
            }
            if (px->qual == 'h') {
                px->v.ll = (unsigned short)px->v.ll;
            } else if (px->qual == 0) {
                px->v.ll = (unsigned int)px->v.ll;
            }
            if (px->flags & 8) {
                ac[px->n0++] = '0';
                if (code == 'x' || code == 'X') {
                    ac[px->n0++] = code;
                }
            }
            px->s = (unsigned int)&ac[px->n0];
            _Litob(px, code);
            break;
        case 'e':
        case 'f':
        case 'g':
        case 'E':
        case 'G':
            px->v.ld = px->qual == 'L' ? ((ldouble *)(((__builtin_classof(ldouble) == 1 && __builtin_alignof(ldouble) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(ldouble)) > 4 ? (__builtin_alignof(ldouble)) : 4) - 1)) & -((__builtin_alignof(ldouble)) > 4 ? (__builtin_alignof(ldouble)) : 4)) + (((unsigned int)(((char *)sizeof(ldouble)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(ldouble)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(ldouble))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(ldouble)) > 4 ? (__builtin_alignof(ldouble)) : 4) - 1)) & -((__builtin_alignof(ldouble)) > 4 ? (__builtin_alignof(ldouble)) : 4)) + (((unsigned int)(((char *)sizeof(ldouble)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(ldouble)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(ldouble)))))))[-1] : ((double *)(((__builtin_classof(double) == 1 && __builtin_alignof(double) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(double)) > 4 ? (__builtin_alignof(double)) : 4) - 1)) & -((__builtin_alignof(double)) > 4 ? (__builtin_alignof(double)) : 4)) + (((unsigned int)(((char *)sizeof(double)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(double)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(double))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(double)) > 4 ? (__builtin_alignof(double)) : 4) - 1)) & -((__builtin_alignof(double)) > 4 ? (__builtin_alignof(double)) : 4)) + (((unsigned int)(((char *)sizeof(double)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(double)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(double)))))))[-1];
            if ((((unsigned short *)&(px->v.ld))[0] & 0x8000))
                ac[px->n0++] = '-';
            else if (px->flags & 2)
                ac[px->n0++] = '+';
            else if (px->flags & 1)
                ac[px->n0++] = ' ';
            px->s = (unsigned int)&ac[px->n0];
            _Ldtob(px, code);
            break;
        case 'n':
            if (px->qual == 'h') {
                *((unsigned short **)(((__builtin_classof(unsigned short *) == 1 && __builtin_alignof(unsigned short *) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(unsigned short *)) > 4 ? (__builtin_alignof(unsigned short *)) : 4) - 1)) & -((__builtin_alignof(unsigned short *)) > 4 ? (__builtin_alignof(unsigned short *)) : 4)) + (((unsigned int)(((char *)sizeof(unsigned short *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(unsigned short *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(unsigned short *))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(unsigned short *)) > 4 ? (__builtin_alignof(unsigned short *)) : 4) - 1)) & -((__builtin_alignof(unsigned short *)) > 4 ? (__builtin_alignof(unsigned short *)) : 4)) + (((unsigned int)(((char *)sizeof(unsigned short *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(unsigned short *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(unsigned short *)))))))[-1] = px->nchar;
            } else if (px->qual == 'l') {
                *((unsigned long **)(((__builtin_classof(unsigned long *) == 1 && __builtin_alignof(unsigned long *) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(unsigned long *)) > 4 ? (__builtin_alignof(unsigned long *)) : 4) - 1)) & -((__builtin_alignof(unsigned long *)) > 4 ? (__builtin_alignof(unsigned long *)) : 4)) + (((unsigned int)(((char *)sizeof(unsigned long *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(unsigned long *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(unsigned long *))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(unsigned long *)) > 4 ? (__builtin_alignof(unsigned long *)) : 4) - 1)) & -((__builtin_alignof(unsigned long *)) > 4 ? (__builtin_alignof(unsigned long *)) : 4)) + (((unsigned int)(((char *)sizeof(unsigned long *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(unsigned long *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(unsigned long *)))))))[-1] = px->nchar;
            } else if (px->qual == 'L') {
                *((unsigned long long **)(((__builtin_classof(unsigned long long *) == 1 && __builtin_alignof(unsigned long long *) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(unsigned long long *)) > 4 ? (__builtin_alignof(unsigned long long *)) : 4) - 1)) & -((__builtin_alignof(unsigned long long *)) > 4 ? (__builtin_alignof(unsigned long long *)) : 4)) + (((unsigned int)(((char *)sizeof(unsigned long long *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(unsigned long long *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(unsigned long long *))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(unsigned long long *)) > 4 ? (__builtin_alignof(unsigned long long *)) : 4) - 1)) & -((__builtin_alignof(unsigned long long *)) > 4 ? (__builtin_alignof(unsigned long long *)) : 4)) + (((unsigned int)(((char *)sizeof(unsigned long long *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(unsigned long long *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(unsigned long long *)))))))[-1] = px->nchar;
            } else {
                *((unsigned int **)(((__builtin_classof(unsigned int *) == 1 && __builtin_alignof(unsigned int *) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(unsigned int *)) > 4 ? (__builtin_alignof(unsigned int *)) : 4) - 1)) & -((__builtin_alignof(unsigned int *)) > 4 ? (__builtin_alignof(unsigned int *)) : 4)) + (((unsigned int)(((char *)sizeof(unsigned int *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(unsigned int *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(unsigned int *))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(unsigned int *)) > 4 ? (__builtin_alignof(unsigned int *)) : 4) - 1)) & -((__builtin_alignof(unsigned int *)) > 4 ? (__builtin_alignof(unsigned int *)) : 4)) + (((unsigned int)(((char *)sizeof(unsigned int *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(unsigned int *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(unsigned int *)))))))[-1] = px->nchar;
            }
            break;
        case 'p':
            px->v.ll = (long)((void **)(((__builtin_classof(void *) == 1 && __builtin_alignof(void *) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(void *)) > 4 ? (__builtin_alignof(void *)) : 4) - 1)) & -((__builtin_alignof(void *)) > 4 ? (__builtin_alignof(void *)) : 4)) + (((unsigned int)(((char *)sizeof(void *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(void *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(void *))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(void *)) > 4 ? (__builtin_alignof(void *)) : 4) - 1)) & -((__builtin_alignof(void *)) > 4 ? (__builtin_alignof(void *)) : 4)) + (((unsigned int)(((char *)sizeof(void *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(void *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(void *)))))))[-1];
            px->s = (unsigned int)&ac[px->n0];
            _Litob(px, 'x');
            break;
        case 's':
            px->s = (unsigned int)((char **)(((__builtin_classof(char *) == 1 && __builtin_alignof(char *) == sizeof(double)) ? ((((long)*pap & 0x1) ? (*pap = (char *)((long)*pap + 7), (char *)((long)*pap - 6 - 0x10)) : (((long)*pap & 0x2) ? (*pap = (char *)((long)*pap + 10), (char *)((long)*pap - 24 - 0x10)) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(char *)) > 4 ? (__builtin_alignof(char *)) : 4) - 1)) & -((__builtin_alignof(char *)) > 4 ? (__builtin_alignof(char *)) : 4)) + (((unsigned int)(((char *)sizeof(char *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(char *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(char *))))))) : (((*pap) = (char *)(((unsigned int)(((char *)*pap) + ((__builtin_alignof(char *)) > 4 ? (__builtin_alignof(char *)) : 4) - 1)) & -((__builtin_alignof(char *)) > 4 ? (__builtin_alignof(char *)) : 4)) + (((unsigned int)(((char *)sizeof(char *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4))), (((char *)*pap) - ((((unsigned int)(((char *)sizeof(char *)) + ((4) > 4 ? (4) : 4) - 1)) & -((4) > 4 ? (4) : 4)) - sizeof(char *)))))))[-1];
            px->n1 = strlen((char *)(unsigned int)px->s);
            if (px->prec >= 0 && px->prec < px->n1) {
                px->n1 = px->prec;
            }
            break;
        case '%':
            ac[px->n0++] = '%';
            break;
        default:
            ac[px->n0++] = code;
            break;
    }
}

