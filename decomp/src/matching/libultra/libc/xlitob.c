/* MATCHING TIER-1 C FUNCTION: _Litob @ 0x40044910 (664 B, profile=ido53_o2_mul) */
/* ultralib: src/libc/xlitob.c (iso:_Litob, BUILD_VERSION=9) */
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
extern void *memccpy(void *,void *,int,size_t);
extern void *memchr(void *,int,size_t);
extern int memcmp(const void *,const void *,size_t);
extern void *memcpy(void *,const void *,size_t);
extern int memicmp(void *,void *,size_t);
extern void *memmove(void *,void *,size_t);
extern void *memset(void *,int,size_t);
extern void movmem(void *,void *,unsigned);
extern void setmem(void *,unsigned,int);
extern char *stpcpy(char *,const char *);
extern char *strcat(char *,const char *);
extern char *strchr(const char *,int);
extern int strcmp(const char *,const char *);
extern char *strcpy(char *,const char *);
extern size_t strcspn(const char *,const char *);
extern char *strdup(const char *);
extern char *strerror(int);
extern int stricmp(const char *,const char *);
extern size_t strlen(const char *);
extern char *strlwr(char *);
extern char *strncat(char *,const char *,size_t);
extern int strncmp(const char *,const char *,size_t);
extern char *strncpy(char *,const char *,size_t);
extern int strnicmp(const char *,const char *,size_t);
extern char *strnset(char *,int,size_t);
extern char *strpbrk(const char *,const char *);
extern char *strrchr(const char *,int);
extern char *strrev(char *);
extern char *strset(char *,int);
extern size_t strspn(const char *,const char *);
extern char *strstr(const char *,const char *);
extern char *strtok(char *,const char *);
extern char *strupr(char *);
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
extern int _Printf(void* pfn(void*,const char*,size_t), void *arg, const char *fmt, va_list ap);
extern void _Litob(_Pft *px, char code);
extern void _Ldtob(_Pft* px, char code);
extern char ldigs[17];
extern char udigs[17];
void _Litob(_Pft *px, char code) {
    char buff[0x18];
    const char *digs;
    int base;
    int i;
    unsigned long long ullval;
    digs = (code == 'X') ? udigs : ldigs;
    base = (code == 'o') ? 8 : ((code != 'x' && code != 'X') ? 10 : 16);
    i = 0x18;
    ullval = px->v.ll;
    if ((code == 'd' || code == 'i') && px->v.ll < 0) {
        ullval = -ullval;
    }
    if (ullval != 0 || px->prec != 0) {
        buff[--i] = digs[ullval % base];
    }
    px->v.ll = ullval / base;
    while (px->v.ll > 0 && i > 0) {
        lldiv_t qr = lldiv(px->v.ll, base);
        px->v.ll = qr.quot;
        buff[--i] = digs[qr.rem];
    }
    px->n1 = 0x18 - i;
    memcpy((void *)(unsigned int)px->s, buff + i, px->n1);
    if (px->n1 < px->prec) {
        px->nz0 = px->prec - px->n1;
    }
    if (px->prec < 0 && (px->flags & (16 | 4)) == 16) {
        if ((i = px->width - px->n0 - px->nz0 - px->n1) > 0) {
            px->nz0 += i;
        }
    }
}

