/* MATCHING TIER-1 GROUP TU (6 fns): huft_build + inflate_trees_bits + inflate_trees_dynamic + inflate_trees_fixed + inflate_trees_free + falloc
   union 0x410b1de0..0x410b2814 (2612 B, profile=kmc_o3_asn64, single link slot at head VMA) */
/* --- member 0 (head): huft_build --- */
/* zlib v1.0.4: inftrees.c (huft_build, iso:huft_build) */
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
typedef struct inflate_huft_s inflate_huft;
struct inflate_huft_s {
  union {
    struct {
      Byte Exop;
      Byte Bits;
    } what;
    F5_PTR_CELL(Bytef) pad;
  } word;
  union {
    uInt Base;
    F5_PTR_CELL(inflate_huft) Next;
  } more;
};
extern int inflate_trees_bits ( uIntf *, uIntf *, F5_PTR_CELL(inflate_huft) *, z_streamp );
extern int inflate_trees_dynamic ( uInt, uInt, uIntf *, uIntf *, uIntf *, F5_PTR_CELL(inflate_huft) *, F5_PTR_CELL(inflate_huft) *, z_streamp );
extern int inflate_trees_fixed ( uIntf *, uIntf *, F5_PTR_CELL(inflate_huft) *, F5_PTR_CELL(inflate_huft) *);
extern int inflate_trees_free ( inflate_huft *, z_streamp );
extern char inflate_copyright[47];
struct internal_state {
    int dummy;
};
extern int huft_build ( uIntf *, uInt, uInt, uIntf *, uIntf *, F5_PTR_CELL(inflate_huft) *, uIntf *, z_streamp );
extern voidpf falloc ( voidpf, uInt, uInt);
extern uInt cplens[31];
extern uInt cplext[31];
extern uInt cpdist[30];
extern uInt cpdext[30];
extern int fixed_built;
extern inflate_huft fixed_mem[530];
extern uInt fixed_bl;
extern uInt fixed_bd;
extern u32 fixed_tl;
extern u32 fixed_td;
int huft_build(b, n, s, d, e, t, m, zs)
uIntf *b;
uInt n;
uInt s;
uIntf *d;
uIntf *e;
F5_PTR_CELL(inflate_huft) *t;
uIntf *m;
z_streamp zs;
{
  uInt a;
  uInt c[15 +1];
  uInt f;
  int g;
  int h;
  register uInt i;
  register uInt j;
  register int k;
  int l;
  register uIntf *p;
  inflate_huft *q;
  struct inflate_huft_s r;
  inflate_huft *u[15];
  uInt v[288];
  register int w;
  uInt x[15 +1];
  uIntf *xp;
  int y;
  uInt z;
  p = c;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  *p++ = 0;
  p = b;
  i = n;
  do {
    c[*p++]++;
  } while (--i);
  if (c[0] == n)
  {
    F5_PTR_SET(*t, inflate_huft, (inflate_huft *)0);
    *m = 0;
    return 0;
  }
  l = *m;
  for (j = 1; j <= 15; j++)
    if (c[j])
      break;
  k = j;
  if ((uInt)l < j)
    l = j;
  for (i = 15; i; i--)
    if (c[i])
      break;
  g = i;
  if ((uInt)l > i)
    l = i;
  *m = l;
  for (y = 1 << j; j < i; j++, y <<= 1)
    if ((y -= c[j]) < 0)
      return (-3);
  if ((y -= c[i]) < 0)
    return (-3);
  c[i] += y;
  x[1] = j = 0;
  p = c + 1;
  xp = x + 2;
  while (--i) {
    *xp++ = (j += *p++);
  }
  p = b;
  i = 0;
  do {
    if ((j = *p++) != 0)
      v[x[j]++] = i;
  } while (++i < n);
  x[0] = i = 0;
  p = v;
  h = -1;
  w = -l;
  u[0] = (inflate_huft *)0;
  q = (inflate_huft *)0;
  z = 0;
  for (; k <= g; k++)
  {
    a = c[k];
    while (a--)
    {
      while (k > w + l)
      {
        h++;
        w += l;
        z = g - w;
        z = z > (uInt)l ? l : z;
        if ((f = 1 << (j = k - w)) > a + 1)
        {
          f -= a + 1;
          xp = c + k;
          if (j < z)
            while (++j < z)
            {
              if ((f <<= 1) <= *++xp)
                break;
              f -= *xp;
            }
        }
        z = 1 << j;
        if ((q = (inflate_huft *)(*F5_FPTR_GET((zs)->zalloc, alloc_func))((voidpf)(unsigned long)(zs)->opaque, (z + 1), (sizeof(inflate_huft)))) == 0)
        {
          if (h)
            inflate_trees_free(u[0], zs);
          return (-4);
        }
        F5_PTR_SET(*t, inflate_huft, q + 1);
        F5_PTR_SET(*(t = &(q->more.Next)), inflate_huft, 0);
        u[h] = ++q;
        if (h)
        {
          x[h] = i;
          r.word.what.Bits = (Byte)l;
          r.word.what.Exop = (Byte)j;
          F5_PTR_SET(r.more.Next, inflate_huft, q);
          j = i >> (w - l);
          u[h-1][j] = r;
        }
      }
      r.word.what.Bits = (Byte)(k - w);
      if (p >= v + n)
        r.word.what.Exop = 128 + 64;
      else if (*p < s)
      {
        r.word.what.Exop = (Byte)(*p < 256 ? 0 : 32 + 64);
        r.more.Base = *p++;
      }
      else
      {
        r.word.what.Exop = (Byte)(e[*p - s] + 16 + 64);
        r.more.Base = d[*p++ - s];
      }
      f = 1 << (k - w);
      for (j = i >> w; j < z; j += f)
        q[j] = r;
      for (j = 1 << (k - 1); i & j; j >>= 1)
        i ^= j;
      i ^= j;
      while ((i & ((1 << w) - 1)) != x[h])
      {
        h--;
        w -= l;
      }
    }
  }
  return y != 0 && g != 1 ? (-5) : 0;
}


/* --- member 1: inflate_trees_bits --- */
/* zlib v1.0.4: inftrees.c (inflate_trees_bits, iso:inflate_trees_bits) */
int inflate_trees_bits(c, bb, tb, z)
uIntf *c;
uIntf *bb;
F5_PTR_CELL(inflate_huft) *tb;
z_streamp z;
{
  int r;
  r = huft_build(c, 19, 19, (uIntf*)0, (uIntf*)0, tb, bb, z);
  if (r == (-3))
    ;
  else if (r == (-5))
  {
    inflate_trees_free(F5_PTR_GET(*tb, inflate_huft), z);
    ;
    r = (-3);
  }
  return r;
}


/* --- member 2: inflate_trees_dynamic --- */
/* zlib v1.0.4: inftrees.c (inflate_trees_dynamic, iso:inflate_trees_dynamic) */
int inflate_trees_dynamic(nl, nd, c, bl, bd, tl, td, z)
uInt nl;
uInt nd;
uIntf *c;
uIntf *bl;
uIntf *bd;
F5_PTR_CELL(inflate_huft) *tl;
F5_PTR_CELL(inflate_huft) *td;
z_streamp z;
{
  int r;
  if ((r = huft_build(c, nl, 257, cplens, cplext, tl, bl, z)) != 0)
  {
    if (r == (-3))
      ;
    else if (r == (-5))
    {
      inflate_trees_free(F5_PTR_GET(*tl, inflate_huft), z);
      ;
      r = (-3);
    }
    return r;
  }
  if ((r = huft_build(c + nl, nd, 0, cpdist, cpdext, td, bd, z)) != 0)
  {
    if (r == (-3))
      ;
    else if (r == (-5)) {
      inflate_trees_free(F5_PTR_GET(*td, inflate_huft), z);
      ;
      r = (-3);
    }
    inflate_trees_free(F5_PTR_GET(*tl, inflate_huft), z);
    return r;
  }
  return 0;
}


/* --- member 3: inflate_trees_fixed --- */
/* zlib v1.0.4: inftrees.c (inflate_trees_fixed, iso:inflate_trees_fixed) */
#define fixed_bd root_bits_io_out_b_w
#define fixed_bl root_bits_io_out_a_w
#define fixed_td recs_tail_append_out_b_w
#define fixed_tl recs_tail_append_out_a_w
extern uInt fixed_bl;
extern uInt fixed_bd;
extern u32 fixed_tl;
extern u32 fixed_td;
int inflate_trees_fixed(bl, bd, tl, td)
uIntf *bl;
uIntf *bd;
F5_PTR_CELL(inflate_huft) *tl;
F5_PTR_CELL(inflate_huft) *td;
{
  if (!fixed_built)
  {
    int k;
    unsigned c[288];
    z_stream z;
    int f = 530;
    F5_FPTR_SET(z.zalloc, alloc_func, falloc);
    F5_FPTR_SET(z.zfree, free_func, 0);
    z.opaque = (unsigned int)(unsigned long)&f;
    for (k = 0; k < 144; k++)
      c[k] = 8;
    for (; k < 256; k++)
      c[k] = 9;
    for (; k < 280; k++)
      c[k] = 7;
    for (; k < 288; k++)
      c[k] = 8;
    fixed_bl = 7;
    huft_build(c, 288, 257, cplens, cplext, (F5_PTR_CELL(inflate_huft) *)&fixed_tl, &fixed_bl, &z);
    for (k = 0; k < 30; k++)
      c[k] = 5;
    fixed_bd = 5;
    huft_build(c, 30, 0, cpdist, cpdext, (F5_PTR_CELL(inflate_huft) *)&fixed_td, &fixed_bd, &z);
    ;
    fixed_built = 1;
  }
  *bl = fixed_bl;
  *bd = fixed_bd;
  F5_PTR_SET(*tl, inflate_huft, (inflate_huft *)(unsigned long)fixed_tl);
  F5_PTR_SET(*td, inflate_huft, (inflate_huft *)(unsigned long)fixed_td);
  return 0;
}


/* --- member 4: inflate_trees_free --- */
/* zlib v1.0.4: inftrees.c (inflate_trees_free, iso:inflate_trees_free) */
int inflate_trees_free(t, z)
inflate_huft *t;
z_streamp z;
{
  register inflate_huft *p, *q, *r;
  p = 0;
  q = t;
  while (q != 0)
  {
    r = F5_PTR_GET((q - 1)->more.Next, inflate_huft);
    F5_PTR_SET((q - 1)->more.Next, inflate_huft, p);
    p = q;
    q = r;
  }
  while (p != 0)
  {
    q = F5_PTR_GET((--p)->more.Next, inflate_huft);
    (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)(p));
    p = q;
  }
  return 0;
}


/* --- member 5: falloc --- */
/* zlib v1.0.4: inftrees.c (falloc, iso:falloc) */
voidpf falloc(q, n, s)
voidpf q;
uInt n;
uInt s;
{
  ;
  *(intf *)q -= n+s-s;
  return (voidpf)(fixed_mem + *(intf *)q);
}

