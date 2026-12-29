/* MATCHING TIER-1 GROUP TU (3 fns): memcpy + strlen + strchr
   union 0x40041d90..0x40041e24 (148 B, profile=ido53_o2_mul, single link slot at head VMA) */
#include "types.h"

/* --- member 0 (head): memcpy --- */
/* ultralib: src/libc/string.c (iso:memcpy, BUILD_VERSION=9) */
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;
typedef volatile unsigned long long vu64;
typedef volatile signed char vs8;
typedef volatile short vs16;
typedef volatile int vs32;
typedef volatile long long vs64;
typedef unsigned int size_t;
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
extern char* strchr(const char* s, int c);
void* memcpy(void* s1, const void* s2, size_t n) {
    char* su1 = (char*)s1;
    const char* su2 = (const char*)s2;
    while (n > 0) {
        *su1 = *su2;
        su1++;
        su2++;
        n--;
    }
    return (void*)s1;
}


/* --- member 1: strlen --- */

s32 strlen(u8 *stringPtr)
{
  u8 *scanPtr;
  u8 nextCharByte;
  scanPtr = stringPtr;
  if ((*stringPtr) != 0)
  {
    do
    {
      nextCharByte = (scanPtr[1]) ^ 0;
      scanPtr += 1;
    }
    while (nextCharByte != 0);
  }
  return scanPtr - stringPtr;
}

/* --- member 2: strchr --- */
/* ultralib: src/libc/string.c (iso:strchr, BUILD_VERSION=9) */
char* strchr(const char* s, int c) {
    const char ch = c;
    while (*s != ch) {
        if (*s == 0) {
            return 0;
        }
        s++;
    }
    return (char*)s;
}

