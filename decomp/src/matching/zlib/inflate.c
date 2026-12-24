/* MATCHING TIER-1 GROUP TU (7 fns): inflateReset + inflateEnd + inflateInit2_ + inflateInit_ + inflate + inflateSetDictionary + inflateSync
   union 0x410af8a0..0x410b02f0 (2640 B, profile=kmc_o3_asn64, single link slot at head VMA) */
/* --- member 0 (head): inflateReset --- */
/* zlib v1.0.4: inflate.c (inflateReset, iso:inflateReset) */
#include "types.h"
typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned int uLong;
typedef Byte Bytef;
typedef char charf;
typedef int intf;
typedef uInt uIntf;
typedef uLong uLongf;
typedef void *voidpf;
typedef void *voidp;
typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void (*free_func) (voidpf opaque, voidpf address);
extern struct internal_state;
typedef struct z_stream_s {
    unsigned int next_in;
    uInt avail_in;
    uLong total_in;
    unsigned int next_out;
    uInt avail_out;
    uLong total_out;
    unsigned int msg;
    unsigned int state;
    F5_FPTR_CELL(alloc_func) zalloc;
    F5_FPTR_CELL(free_func) zfree;
    unsigned int opaque;
    int data_type;
    uLong adler;
    uLong reserved;
} z_stream;
typedef z_stream *z_streamp;
extern const char * zlibVersion (void);
extern int deflate (z_streamp strm, int flush);
extern int deflateEnd (z_streamp strm);
extern int inflate (z_streamp strm, int flush);
extern int inflateEnd (z_streamp strm);
extern int deflateSetDictionary (z_streamp strm, const Bytef *dictionary, uInt dictLength);
extern int deflateCopy (z_streamp dest, z_streamp source);
extern int deflateReset (z_streamp strm);
extern int deflateParams (z_streamp strm, int level, int strategy);
extern int inflateSetDictionary (z_streamp strm, const Bytef *dictionary, uInt dictLength);
extern int inflateSync (z_streamp strm);
extern int inflateReset (z_streamp strm);
extern int compress (Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen);
extern int uncompress (Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen);
typedef voidp gzFile;
extern gzFile gzopen (const char *path, const char *mode);
extern gzFile gzdopen (int fd, const char *mode);
extern int gzread (gzFile file, voidp buf, unsigned len);
extern int gzwrite (gzFile file, const voidp buf, unsigned len);
extern int gzflush (gzFile file, int flush);
extern int gzclose (gzFile file);
extern const char * gzerror (gzFile file, int *errnum);
extern uLong adler32 (uLong adler, const Bytef *buf, uInt len);
extern uLong crc32 (uLong crc, const Bytef *buf, uInt len);
extern int deflateInit_ (z_streamp strm, int level, const char *version, int stream_size);
extern int inflateInit_ (z_streamp strm, const char *version, int stream_size);
extern int deflateInit2_ (z_streamp strm, int level, int method, int windowBits, int memLevel, int strategy, const char *version, int stream_size);
extern int inflateInit2_ (z_streamp strm, int windowBits, const char *version, int stream_size);
extern uLongf *get_crc_table (void);
extern int errno;
extern void *memcpy(void *, const void *, unsigned int);
extern int memcmp(const void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern void *calloc(unsigned int, unsigned int);
extern void free(void *);
typedef unsigned char uch;
typedef uch uchf;
typedef unsigned short ush;
typedef ush ushf;
typedef unsigned int ulg;
extern u32 z_errmsg[10];
extern void *c_memcpy(void *, const void *, unsigned int);
typedef uLong (*check_func) (uLong check, const Bytef *buf, uInt len);
extern voidpf zcalloc (voidpf opaque, unsigned items, unsigned size);
extern void zcfree (voidpf opaque, voidpf ptr);
extern struct inflate_blocks_state;
typedef struct inflate_blocks_state inflate_blocks_statef;
extern inflate_blocks_statef * inflate_blocks_new ( z_streamp z, check_func c, uInt w);
extern int inflate_blocks ( inflate_blocks_statef *, z_streamp , int);
extern void inflate_blocks_reset ( inflate_blocks_statef *, z_streamp , uLongf *);
extern int inflate_blocks_free ( inflate_blocks_statef *, z_streamp , uLongf *);
extern void inflate_set_dictionary ( inflate_blocks_statef *s, const Bytef *d, uInt n);
struct inflate_blocks_state {
    int dummy;
};
struct internal_state {
  enum {
      METHOD,
      FLAG,
      DICT4,
      DICT3,
      DICT2,
      DICT1,
      DICT0,
      BLOCKS,
      CHECK4,
      CHECK3,
      CHECK2,
      CHECK1,
      DONE,
      BAD
  }
    mode;
  union {
    uInt method;
    struct {
      uLong was;
      uLong need;
    } check;
    uInt marker;
  } sub;
  int nowrap;
  uInt wbits;
  F5_PTR_CELL(inflate_blocks_statef) blocks;
};
int inflateReset(z)
z_streamp z;
{
  uLong c;
  if (z == 0 || (struct internal_state *)z->state == 0)
    return (-2);
  z->total_in = z->total_out = 0;
  z->msg = 0;
  ((struct internal_state *)z->state)->mode = ((struct internal_state *)z->state)->nowrap ? BLOCKS : METHOD;
  inflate_blocks_reset(F5_PTR_GET(((struct internal_state *)z->state)->blocks, inflate_blocks_statef), z, &c);
  ;
  return 0;
}


/* --- member 1: inflateEnd --- */
/* zlib v1.0.4: inflate.c (inflateEnd, iso:inflateEnd) */
int inflateEnd(z)
z_streamp z;
{
  uLong c;
  if (z == 0 || (struct internal_state *)z->state == 0 || z->zfree == 0)
    return (-2);
  if (F5_PTR_GET(((struct internal_state *)z->state)->blocks, inflate_blocks_statef) != 0)
    inflate_blocks_free(F5_PTR_GET(((struct internal_state *)z->state)->blocks, inflate_blocks_statef), z, &c);
  (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)((struct internal_state *)z->state));
  z->state = 0;
  ;
  return 0;
}


/* --- member 2: inflateInit2_ --- */
extern voidpf zcalloc(voidpf, unsigned, unsigned);
extern void zcfree(voidpf, voidpf);
extern uLong adler32(uLong, const Bytef *, uInt);
extern inflate_blocks_statef *inflate_blocks_new(z_streamp, check_func, uInt);
int inflateInit2_(z, w, version, stream_size)
z_streamp z;
int w;
const char *version;
int stream_size;
{
  if (version == 0 || version[0] != "f5"[0] ||
      stream_size != sizeof(z_stream))
      return (-6);
  if (z == 0)
    return (-2);
  z->msg = 0;
  if (z->zalloc == 0)
  {
    F5_FPTR_SET(z->zalloc, alloc_func, zcalloc);
    z->opaque = 0;
  }
  if (z->zfree == 0) {
      F5_FPTR_SET(z->zfree, free_func, zcfree);
  }
  if ((z->state = (unsigned int)(unsigned long)(struct internal_state *)
       (*F5_FPTR_GET((z)->zalloc, alloc_func))((voidpf)(unsigned long)(z)->opaque, (1), (sizeof(struct internal_state)))) == 0)
    return (-4);
  F5_PTR_SET(((struct internal_state *)z->state)->blocks, inflate_blocks_statef, 0);
  ((struct internal_state *)z->state)->nowrap = 0;
  if (w < 0)
  {
    w = - w;
    ((struct internal_state *)z->state)->nowrap = 1;
  }
  if (w < 8 || w > 15)
  {
    inflateEnd(z);
    return (-2);
  }
  ((struct internal_state *)z->state)->wbits = (uInt)w;
  if ((F5_PTR_SET(((struct internal_state *)z->state)->blocks, inflate_blocks_statef,
      inflate_blocks_new(z, ((struct internal_state *)z->state)->nowrap ? 0 : adler32, (uInt)1 << w)))
      == 0)
  {
    inflateEnd(z);
    return (-4);
  }
  ;
  inflateReset(z);
  return 0;
}


/* --- member 3: inflateInit_ --- */
int inflateInit_(z, version, stream_size)
z_streamp z;
const char *version;
int stream_size;
{
  return inflateInit2_(z, 15, version, stream_size);
}

/* --- member 4: inflate --- */
/* zlib v1.0.4: inflate.c (inflate, iso:inflate) */
int inflate(z, f)
z_streamp z;
int f;
{
  int r;
  uInt b;
  if (z == 0 || (struct internal_state *)z->state == 0 || (Bytef *)z->next_in == 0 || f < 0)
    return (-2);
  r = (-5);
  while (1)
      switch (((struct internal_state *)z->state)->mode)
  {
    case METHOD:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      if (((((struct internal_state *)z->state)->sub.method = (z->avail_in--,z->total_in++,*(Bytef *)z->next_in++)) & 0xf) != 8)
      {
        ((struct internal_state *)z->state)->mode = BAD;
        ;
        ((struct internal_state *)z->state)->sub.marker = 5;
        break;
      }
      if ((((struct internal_state *)z->state)->sub.method >> 4) + 8 > ((struct internal_state *)z->state)->wbits)
      {
        ((struct internal_state *)z->state)->mode = BAD;
        ;
        ((struct internal_state *)z->state)->sub.marker = 5;
        break;
      }
      ((struct internal_state *)z->state)->mode = FLAG;
    case FLAG:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      b = (z->avail_in--,z->total_in++,*(Bytef *)z->next_in++);
      if (((((struct internal_state *)z->state)->sub.method << 8) + b) % 31)
      {
        ((struct internal_state *)z->state)->mode = BAD;
        ;
        ((struct internal_state *)z->state)->sub.marker = 5;
        break;
      }
      ;
      if (!(b & 0x20))
      {
        ((struct internal_state *)z->state)->mode = BLOCKS;
 break;
      }
      ((struct internal_state *)z->state)->mode = DICT4;
    case DICT4:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      ((struct internal_state *)z->state)->sub.check.need = (uLong)(z->avail_in--,z->total_in++,*(Bytef *)z->next_in++) << 24;
      ((struct internal_state *)z->state)->mode = DICT3;
    case DICT3:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      ((struct internal_state *)z->state)->sub.check.need += (uLong)(z->avail_in--,z->total_in++,*(Bytef *)z->next_in++) << 16;
      ((struct internal_state *)z->state)->mode = DICT2;
    case DICT2:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      ((struct internal_state *)z->state)->sub.check.need += (uLong)(z->avail_in--,z->total_in++,*(Bytef *)z->next_in++) << 8;
      ((struct internal_state *)z->state)->mode = DICT1;
    case DICT1:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      ((struct internal_state *)z->state)->sub.check.need += (uLong)(z->avail_in--,z->total_in++,*(Bytef *)z->next_in++);
      z->adler = ((struct internal_state *)z->state)->sub.check.need;
      ((struct internal_state *)z->state)->mode = DICT0;
      return 2;
    case DICT0:
      ((struct internal_state *)z->state)->mode = BAD;
      ;
      ((struct internal_state *)z->state)->sub.marker = 0;
      return (-2);
    case BLOCKS:
      r = inflate_blocks(F5_PTR_GET(((struct internal_state *)z->state)->blocks, inflate_blocks_statef), z, r);
      if (r == (-3))
      {
        ((struct internal_state *)z->state)->mode = BAD;
        ((struct internal_state *)z->state)->sub.marker = 0;
        break;
      }
      if (r != 1)
        return r;
      r = 0;
      inflate_blocks_reset(F5_PTR_GET(((struct internal_state *)z->state)->blocks, inflate_blocks_statef), z, &((struct internal_state *)z->state)->sub.check.was);
      if (((struct internal_state *)z->state)->nowrap)
      {
        ((struct internal_state *)z->state)->mode = DONE;
        break;
      }
      ((struct internal_state *)z->state)->mode = CHECK4;
    case CHECK4:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      ((struct internal_state *)z->state)->sub.check.need = (uLong)(z->avail_in--,z->total_in++,*(Bytef *)z->next_in++) << 24;
      ((struct internal_state *)z->state)->mode = CHECK3;
    case CHECK3:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      ((struct internal_state *)z->state)->sub.check.need += (uLong)(z->avail_in--,z->total_in++,*(Bytef *)z->next_in++) << 16;
      ((struct internal_state *)z->state)->mode = CHECK2;
    case CHECK2:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      ((struct internal_state *)z->state)->sub.check.need += (uLong)(z->avail_in--,z->total_in++,*(Bytef *)z->next_in++) << 8;
      ((struct internal_state *)z->state)->mode = CHECK1;
    case CHECK1:
      {
          if(z->avail_in==0) {
              return r;
          }
          r=0;
      }
      ((struct internal_state *)z->state)->sub.check.need += (uLong)(z->avail_in--,z->total_in++,*(Bytef *)z->next_in++);
      if (((struct internal_state *)z->state)->sub.check.was != ((struct internal_state *)z->state)->sub.check.need)
      {
        ((struct internal_state *)z->state)->mode = BAD;
        ;
        ((struct internal_state *)z->state)->sub.marker = 5;
        break;
      }
      ;
      ((struct internal_state *)z->state)->mode = DONE;
    case DONE:
      return 1;
    case BAD:
      return (-3);
    default:
      return (-2);
  }
}


/* --- member 5: inflateSetDictionary --- */
/* zlib v1.0.4: inflate.c (inflateSetDictionary, iso:inflateSetDictionary) */
int inflateSetDictionary(z, dictionary, dictLength)
z_streamp z;
const Bytef *dictionary;
uInt dictLength;
{
  uInt length = dictLength;
  if (z == 0 || (struct internal_state *)z->state == 0 || ((struct internal_state *)z->state)->mode != DICT0)
    return (-2);
  if (adler32(1L, dictionary, dictLength) != z->adler) {
      return (-3);
  }
  z->adler = 1L;
  if (length >= ((uInt)1<<((struct internal_state *)z->state)->wbits))
  {
    length = (1<<((struct internal_state *)z->state)->wbits)-1;
    dictionary += dictLength - length;
  }
  inflate_set_dictionary(F5_PTR_GET(((struct internal_state *)z->state)->blocks, inflate_blocks_statef), dictionary, length);
  ((struct internal_state *)z->state)->mode = BLOCKS;
  return 0;
}


/* --- member 6: inflateSync --- */
int inflateSync(z)
z_streamp z;
{
  uInt n;
  Bytef *p;
  uInt m;
  uLong r, w;
  if (z == 0 || (struct internal_state *)z->state == 0)
    return (-2);
  if (((struct internal_state *)z->state)->mode != BAD)
  {
    ((struct internal_state *)z->state)->mode = BAD;
    ((struct internal_state *)z->state)->sub.marker = 0;
  }
  if ((n = z->avail_in) == 0)
    return (-5);
  p = (Bytef *)z->next_in;
  m = ((struct internal_state *)z->state)->sub.marker;
  while (n && m < 4)
  {
    if (*p == (Byte)(m < 2 ? 0 : 0xff))
      m++;
    else if (*p)
      m = 0;
    else
      m = 4 - m;
    p++, n--;
  }
  z->total_in += p - (Bytef *)z->next_in;
  z->next_in = (unsigned int)(unsigned long)p;
  z->avail_in = n;
  ((struct internal_state *)z->state)->sub.marker = m;
  if (m != 4)
    return (-3);
  r = z->total_in;
  w = z->total_out;
  inflateReset(z);
  z->total_in = r;
  z->total_out = w;
  ((struct internal_state *)z->state)->mode = BLOCKS;
  return 0;
}

