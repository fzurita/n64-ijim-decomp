/* MATCHING TIER-1 GROUP TU (3 fns): _Genld + _Ldunscale + _Ldtob
   union 0x40043cc0..0x4004477c (2748 B, profile=ido53_o3_mul, single link slot at head VMA) */
/* ultralib: src/libc/xldtob.c (premerged 3 fns, BUILD_VERSION=9) */
typedef unsigned size_t;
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
#ident "$Revision: 1.23 $"
#ident "$Revision: 1.34 $"
#ident "$Revision: 1.5 $"
static short _Ldunscale(short* pex, ldouble* px);
static void _Genld(_Pft* px, char code, unsigned char* p, short nsig, short xexp);
static const ldouble pows[] = {10e0L, 10e1L, 10e3L, 10e7L, 10e15L, 10e31L, 10e63L, 10e127L, 10e255L};
void _Ldtob(_Pft* px, char code) {
    char buff[0x20];
    char *p;
    ldouble ldval;
    short err;
    short nsig;
    short xexp;
    p = buff;
    ldval = px->v.ld;
    if (px->prec < 0) {
        px->prec = 6;
    } else if (px->prec == 0 && (code == 'g' || code == 'G')) {
        px->prec = 1;
    }
    err = _Ldunscale(&xexp, &px->v.ld);
    if (err > 0) {
        memcpy((void *)(unsigned int)px->s, err == 2 ? "NaN" : "Inf", px->n1 = 3);
        return;
    } else if (err == 0) {
        nsig = 0;
        xexp = 0;
    } else {
        {
            int i;
            int n;
            if (ldval < 0) {
                ldval = -ldval;
            }
            if ((xexp = xexp * 30103 / 100000 - 4) < 0) {
                n = (((unsigned int)(-xexp) + ((4)-1)) & ~((4)-1)), xexp = -n;
                for (i = 0; n > 0; n >>= 1, i++) {
                    if (n & 1) {
                        ldval *= pows[i];
                    }
                }
            } else if (xexp > 0) {
                ldouble factor = 1;
                xexp &= ~3;
                for (n = xexp, i = 0; n > 0; n >>= 1, i++) {
                    if (n & 1) {
                        factor *= pows[i];
                    }
                }
                ldval /= factor;
            }
        }
        {
            int gen = px->prec + ((code == 'f') ? 10 + xexp : 6);
            if (gen > 0x13) {
                gen = 0x13;
            }
            for (*p++ = '0'; gen > 0 && 0 < ldval; p += 8) {
                int j;
                long lo = ldval;
                if ((gen -= 8) > 0) {
                    ldval = (ldval - lo) * 1e8;
                }
                for (p += 8, j = 8; lo > 0 && --j >= 0;) {
                    ldiv_t qr;
                    qr = ldiv(lo, 10);
                    *--p = qr.rem + '0', lo = qr.quot;
                }
                while (--j >= 0) {
                    *--p = '0';
                }
            }
            gen = p - &buff[1];
            for (p = &buff[1], xexp += 7; *p == '0'; p++) {
                --gen, --xexp;
            }
            nsig = px->prec + ((code == 'f') ? xexp + 1 : ((code == 'e' || code == 'E') ? 1 : 0));
            if (gen < nsig) {
                nsig = gen;
            }
            if (nsig > 0) {
                const char drop = nsig < gen && '5' <= p[nsig] ? '9' : '0';
                int n;
                for (n = nsig; p[--n] == drop;) {
                    --nsig;
                }
                if (drop == '9') {
                    ++p[n];
                }
                if (n < 0) {
                    --p, ++nsig, ++xexp;
                }
            }
        }
    }
    _Genld(px, code, p, nsig, xexp);
}
short _Ldunscale(short* pex, ldouble* px) {
    unsigned short* ps = (unsigned short*)px;
    short xchar = (ps[0] & (0x7fff & ~((1 << 4) - 1))) >> 4;
    if (xchar == ((1 << (15 - 4)) - 1)) {
        *pex = 0;
        return (ps[0] & ((1 << 4) - 1)) || ps[1] || ps[2] || ps[3] ? 2 : 1;
    } else if (xchar > 0) {
        ps[0] = (ps[0] & ~(0x7fff & ~((1 << 4) - 1))) | 0x3FF0;
        *pex = xchar - 0x3FE;
        return -1;
    } else if (xchar < 0) {
        return 2;
    } else {
        *pex = 0;
        return 0;
    }
}
void _Genld(_Pft* px, char code, unsigned char* p, short nsig, short xexp) {
    const unsigned char point = '.';
    if (nsig <= 0) {
        nsig = 1, p = "0";
    }
    if (code == 'f' || (code == 'g' || code == 'G') && xexp >= -4 && xexp < px->prec) {
        xexp++;
        if (code != 'f') {
            if (((px->flags & 8) == 0) && nsig < px->prec) {
                px->prec = nsig;
            }
            if ((px->prec -= xexp) < 0) {
                px->prec = 0;
            }
        }
        if (xexp <= 0) {
            ((unsigned char *)(unsigned int)px->s)[px->n1++] = '0';
            if (px->prec > 0 || (px->flags & 8)) {
                ((unsigned char *)(unsigned int)px->s)[px->n1++] = point;
            }
            if (px->prec < -xexp) {
                xexp = -px->prec;
            }
            px->nz1 = -xexp;
            px->prec += xexp;
            if (px->prec < nsig) {
                nsig = px->prec;
            }
            memcpy(&((unsigned char *)(unsigned int)px->s)[px->n1], p, px->n2 = nsig);
            px->nz2 = px->prec - nsig;
        } else if (nsig < xexp) {
            memcpy(&((unsigned char *)(unsigned int)px->s)[px->n1], p, nsig);
            px->n1 += nsig;
            px->nz1 = xexp - nsig;
            if (px->prec > 0 || (px->flags & 8)) {
                ((unsigned char *)(unsigned int)px->s)[px->n1] = point;
                px->n2++;
            }
            px->nz2 = px->prec;
        } else {
            memcpy(&((unsigned char *)(unsigned int)px->s)[px->n1], p, xexp);
            px->n1 += xexp;
            nsig -= xexp;
            if (px->prec > 0 || (px->flags & 8)) {
                ((unsigned char *)(unsigned int)px->s)[px->n1++] = point;
            }
            if (px->prec < nsig) {
                nsig = px->prec;
            }
            memcpy(&((unsigned char *)(unsigned int)px->s)[px->n1], &p[xexp], nsig);
            px->n1 += nsig;
            px->nz1 = px->prec - nsig;
        }
    } else {
        if (code == 'g' || code == 'G') {
            if (nsig < px->prec) {
                px->prec = nsig;
            }
            if (--px->prec < 0) {
                px->prec = 0;
            }
            code = (code == 'g') ? 'e' : 'E';
        }
        ((unsigned char *)(unsigned int)px->s)[px->n1++] = *p++;
        if (px->prec > 0 || (px->flags & 8)) {
            ((unsigned char *)(unsigned int)px->s)[px->n1++] = point;
        }
        if (px->prec > 0) {
            if (px->prec < --nsig) {
                nsig = px->prec;
            }
            memcpy(&((unsigned char *)(unsigned int)px->s)[px->n1], p, nsig);
            px->n1 += nsig;
            px->nz1 = px->prec - nsig;
        }
        p = &((unsigned char *)(unsigned int)px->s)[px->n1];
        *p++ = code;
        if (xexp >= 0) {
            *p++ = '+';
        } else {
            *p++ = '-';
            xexp = -xexp;
        }
        if (xexp >= 100) {
            if (xexp >= 1000) {
                *p++ = (xexp / 1000) + '0', xexp %= 1000;
            }
            *p++ = (xexp / 100) + '0', xexp %= 100;
        }
        *p++ = (xexp / 10) + '0', xexp %= 10;
        *p++ = xexp + '0';
        px->n2 = (size_t)p - ((size_t)(unsigned int)px->s + px->n1);
    }
    if ((px->flags & 0x14) == 0x10) {
        int n = px->n0 + px->n1 + px->nz1 + px->n2 + px->nz2;
        if (n < px->width) {
            px->nz0 = px->width - n;
        }
    }
}

