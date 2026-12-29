/* MATCHING TIER-1 GROUP TU (2 fns): lldiv + ldiv
   union 0x40044780..0x40044904 (388 B, profile=ido53_o2_mul, single link slot at head VMA) */
/* --- member 0 (head): lldiv --- */
/* ultralib: src/libc/ldiv.c (iso:lldiv, BUILD_VERSION=9) */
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
extern int rand(void);
extern void srand(unsigned);
extern int abs(int);
extern long labs(long);
extern div_t div(int,int);
extern ldiv_t ldiv(long,long);
extern lldiv_t lldiv(long long, long long);
extern int atoi(const char *);
extern long atol(const char *);
extern long strtol(const char *,char **,int);
extern unsigned long strtoul(const char *,char **,int);
extern char *itoa(int,char *,int);
extern char *ltoa(long,char *,int);
extern char *ultoa(unsigned long,char *,int);
extern double atof(const char *);
extern double strtod(const char *,char **);
extern void qsort(void *,size_t,size_t,int (*)(const void *,const void *));
extern void *bsearch(const void *,const void *,size_t,size_t,int (*)(const void *,const void *));
extern void *malloc(size_t);
extern void *calloc(size_t,size_t);
extern void *realloc(void *,size_t);
extern void free(void *);
extern void exit(int);
extern void abort(void);
extern ldiv_t ldiv(long num, long denom);
lldiv_t lldiv(long long num, long long denom) {
    lldiv_t ret;
    ret.quot = num / denom;
    ret.rem = num - denom * ret.quot;
    if (ret.quot < 0 && ret.rem > 0) {
        ret.quot += 1;
        ret.rem -= denom;
    }
    return ret;
}


/* --- member 1: ldiv --- */
/* ultralib: src/libc/ldiv.c (iso:ldiv, BUILD_VERSION=9) */
ldiv_t ldiv(long num, long denom) {
    ldiv_t ret;
    ret.quot = num / denom;
    ret.rem = num - denom * ret.quot;
    if (ret.quot < 0 && ret.rem > 0) {
        ret.quot += 1;
        ret.rem -= denom;
    }
    return ret;
}

