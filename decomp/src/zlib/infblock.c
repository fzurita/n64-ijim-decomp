/* MATCHING TIER-1 GROUP TU (5 fns): inflate_blocks_reset + inflate_blocks_new + inflate_blocks + inflate_blocks_free + inflate_set_dictionary
   union 0x410b02f0..0x410b121c (3884 B, profile=kmc_o3_asn64, single link slot at head VMA) */
/* --- member 0 (head): inflate_blocks_reset --- */
/* zlib v1.0.4: infblock.c (inflate_blocks_reset, iso:inflate_blocks_reset) */
#include "types.h"
#define STORED_BLOCK  0
#define STATIC_TREES  1
#define DYN_TREES     2
#define INVALID_BLOCK 3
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
extern struct inflate_codes_state;
typedef struct inflate_codes_state inflate_codes_statef;
extern inflate_codes_statef *inflate_codes_new ( uInt, uInt, inflate_huft *, inflate_huft *, z_streamp );
extern int inflate_codes ( inflate_blocks_statef *, z_streamp , int);
extern void inflate_codes_free ( inflate_codes_statef *, z_streamp );
typedef enum {
      TYPE,
      LENS,
      STORED,
      TABLE,
      BTREE,
      DTREE,
      CODES,
      DRY,
      DONE,
      BAD
  }
inflate_block_mode;
struct inflate_blocks_state {
  inflate_block_mode mode;
  union {
    uInt left;
    struct {
      uInt table;
      uInt index;
      F5_PTR_CELL(uIntf) blens;
      uInt bb;
      F5_PTR_CELL(inflate_huft) tb;
    } trees;
    struct {
      F5_PTR_CELL(inflate_huft) tl;
      F5_PTR_CELL(inflate_huft) td;
      F5_PTR_CELL(inflate_codes_statef) codes;
    } decode;
  } sub;
  uInt last;
  uInt bitk;
  uLong bitb;
  F5_PTR_CELL(Bytef) window;
  F5_PTR_CELL(Bytef) end;
  F5_PTR_CELL(Bytef) read;
  F5_PTR_CELL(Bytef) write;
  F5_FPTR_CELL(check_func) checkfn;
  uLong check;
};
extern uInt inflate_mask[17];
extern int inflate_flush ( inflate_blocks_statef *, z_streamp , int);
struct internal_state {
    int dummy;
};
struct inflate_codes_state {
    int dummy;
};
extern uInt border[19];
void inflate_blocks_reset(s, z, c)
inflate_blocks_statef *s;
z_streamp z;
uLongf *c;
{
  if (s->checkfn != 0)
    *c = s->check;
  if (s->mode == BTREE || s->mode == DTREE)
    (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)(F5_PTR_LOAD(&s->sub.trees.blens, uIntf)));
  if (s->mode == CODES)
  {
    inflate_codes_free(F5_PTR_LOAD(&s->sub.decode.codes, inflate_codes_statef), z);
    inflate_trees_free(F5_PTR_LOAD(&s->sub.decode.td, inflate_huft), z);
    inflate_trees_free(F5_PTR_LOAD(&s->sub.decode.tl, inflate_huft), z);
  }
  s->mode = TYPE;
  s->bitk = 0;
  s->bitb = 0;
  F5_PTR_STORE(&s->read, Bytef, F5_PTR_STORE(&s->write, Bytef, F5_PTR_LOAD(&s->window, Bytef)));
  if (s->checkfn != 0)
    z->adler = s->check = (*F5_FPTR_GET(s->checkfn, check_func))(0L, 0, 0);
  ;
}


/* --- member 1: inflate_blocks_new --- */
/* zlib v1.0.4: infblock.c (inflate_blocks_new, inl_prev:inflate_blocks_new) */
static __inline__ void inflate_blocks_reset_local ( inflate_blocks_statef *, z_streamp , uLongf *);
static __inline__ void inflate_blocks_reset_local(s, z, c)
inflate_blocks_statef *s;
z_streamp z;
uLongf *c;
{
  if (s->checkfn != 0)
    *c = s->check;
  if (s->mode == BTREE || s->mode == DTREE)
    (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)(F5_PTR_LOAD(&s->sub.trees.blens, uIntf)));
  if (s->mode == CODES)
  {
    inflate_codes_free(F5_PTR_LOAD(&s->sub.decode.codes, inflate_codes_statef), z);
    inflate_trees_free(F5_PTR_LOAD(&s->sub.decode.td, inflate_huft), z);
    inflate_trees_free(F5_PTR_LOAD(&s->sub.decode.tl, inflate_huft), z);
  }
  s->mode = TYPE;
  s->bitk = 0;
  s->bitb = 0;
  F5_PTR_STORE(&s->read, Bytef, F5_PTR_STORE(&s->write, Bytef, F5_PTR_LOAD(&s->window, Bytef)));
  if (s->checkfn != 0)
    z->adler = s->check = (*F5_FPTR_GET(s->checkfn, check_func))(0L, 0, 0);
  ;
}
inflate_blocks_statef *inflate_blocks_new(z, c, w)
z_streamp z;
check_func c;
uInt w;
{
  inflate_blocks_statef *s;
  if ((s = (inflate_blocks_statef *)(*F5_FPTR_GET((z)->zalloc, alloc_func))((voidpf)(unsigned long)(z)->opaque, (1), (sizeof(struct inflate_blocks_state)))) == 0)
    return s;
  if (F5_PTR_STORE(&s->window, Bytef, (Bytef *)(*F5_FPTR_GET((z)->zalloc, alloc_func))((voidpf)(unsigned long)(z)->opaque, (1), (w))) == 0)
  {
    (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)(s));
    return 0;
  }
  F5_PTR_STORE(&s->end, Bytef, F5_PTR_LOAD(&s->window, Bytef) + w);
  F5_FPTR_SET(s->checkfn, check_func, c);
  s->mode = TYPE;
  ;
  inflate_blocks_reset_local(s, z, &s->check);
  return s;
}


/* --- member 2: inflate_blocks --- */
/* zlib v1.0.4: infblock.c (inflate_blocks, iso:inflate_blocks) */
int inflate_blocks(s, z, r)
inflate_blocks_statef *s;
z_streamp z;
int r;
{
  uInt t;
  uLong b;
  uInt k;
  Bytef *p;
  uInt n;
  Bytef *q;
  uInt m;
  {
      {
          p=(Bytef *)z->next_in;
          n=z->avail_in;
          b=s->bitb;
          k=s->bitk;
      }
      {
          q=F5_PTR_LOAD(&s->write, Bytef);
          m=(uInt)(uInt)(q<F5_PTR_LOAD(&s->read, Bytef)?F5_PTR_LOAD(&s->read, Bytef)-q-1:F5_PTR_LOAD(&s->end, Bytef)-q);
      }
  }
  while (1)
      switch (s->mode)
  {
    case TYPE:
      {
          while(k<(3)) {
              {
                  if(n) {
                      r=0;
                  } else {
                      {
                          {
                              s->bitb=b;
                              s->bitk=k;
                          }
                          {
                              z->avail_in=n;
                              z->total_in+=p-(Bytef *)z->next_in;
                              z->next_in=(unsigned int)(unsigned long)p;
                          }
                          {
                              F5_PTR_STORE(&s->write, Bytef, q);
                          }
                      }
                      return inflate_flush(s,z,r);
                  }
              };
              b|=((uLong)(n--,*p++))<<k;
              k+=8;
          }
      }
      t = (uInt)b & 7;
      s->last = t & 1;
      switch (t >> 1)
      {
        case STORED_BLOCK:
          ;
          {
              b>>=(3);
              k-=(3);
          }
          t = k & 7;
          {
              b>>=(t);
              k-=(t);
          }
          s->mode = LENS;
          break;
        case STATIC_TREES:
          ;
          {
            uInt bl, bd;
            F5_PTR_CELL(inflate_huft) tl;
            F5_PTR_CELL(inflate_huft) td;
            inflate_trees_fixed(&bl, &bd, &tl, &td);
            F5_PTR_STORE(&s->sub.decode.codes, inflate_codes_statef, inflate_codes_new(bl, bd, F5_PTR_GET(tl, inflate_huft), F5_PTR_GET(td, inflate_huft), z));
            if (F5_PTR_LOAD(&s->sub.decode.codes, inflate_codes_statef) == 0)
            {
              r = (-4);
              {
                  {
                      {
                          s->bitb=b;
                          s->bitk=k;
                      }
                      {
                          z->avail_in=n;
                          z->total_in+=p-(Bytef *)z->next_in;
                          z->next_in=(unsigned int)(unsigned long)p;
                      }
                      {
                          F5_PTR_STORE(&s->write, Bytef, q);
                      }
                  }
                  return inflate_flush(s,z,r);
              }
            }
            F5_PTR_STORE(&s->sub.decode.tl, inflate_huft, 0);
            F5_PTR_STORE(&s->sub.decode.td, inflate_huft, 0);
          }
          {
              b>>=(3);
              k-=(3);
          }
          s->mode = CODES;
          break;
        case DYN_TREES:
          ;
          {
              b>>=(3);
              k-=(3);
          }
          s->mode = TABLE;
          break;
        case INVALID_BLOCK:
          {
              b>>=(3);
              k-=(3);
          }
          s->mode = BAD;
          ;
          r = (-3);
          {
              {
                  {
                      s->bitb=b;
                      s->bitk=k;
                  }
                  {
                      z->avail_in=n;
                      z->total_in+=p-(Bytef *)z->next_in;
                      z->next_in=(unsigned int)(unsigned long)p;
                  }
                  {
                      F5_PTR_STORE(&s->write, Bytef, q);
                  }
              }
              return inflate_flush(s,z,r);
          }
      }
      break;
    case LENS:
      {
          while(k<(32)) {
              {
                  if(n) {
                      r=0;
                  } else {
                      {
                          {
                              s->bitb=b;
                              s->bitk=k;
                          }
                          {
                              z->avail_in=n;
                              z->total_in+=p-(Bytef *)z->next_in;
                              z->next_in=(unsigned int)(unsigned long)p;
                          }
                          {
                              F5_PTR_STORE(&s->write, Bytef, q);
                          }
                      }
                      return inflate_flush(s,z,r);
                  }
              };
              b|=((uLong)(n--,*p++))<<k;
              k+=8;
          }
      }
      if ((((~b) >> 16) & 0xffff) != (b & 0xffff))
      {
        s->mode = BAD;
        ;
        r = (-3);
        {
            {
                {
                    s->bitb=b;
                    s->bitk=k;
                }
                {
                    z->avail_in=n;
                    z->total_in+=p-(Bytef *)z->next_in;
                    z->next_in=(unsigned int)(unsigned long)p;
                }
                {
                    F5_PTR_STORE(&s->write, Bytef, q);
                }
            }
            return inflate_flush(s,z,r);
        }
      }
      s->sub.left = (uInt)b & 0xffff;
      b = k = 0;
      ;
      s->mode = s->sub.left ? STORED : (s->last ? DRY : TYPE);
      break;
    case STORED:
      if (n == 0)
        {
            {
                {
                    s->bitb=b;
                    s->bitk=k;
                }
                {
                    z->avail_in=n;
                    z->total_in+=p-(Bytef *)z->next_in;
                    z->next_in=(unsigned int)(unsigned long)p;
                }
                {
                    F5_PTR_STORE(&s->write, Bytef, q);
                }
            }
            return inflate_flush(s,z,r);
        }
      {
          if(m==0) {
              {
                  if(q==F5_PTR_LOAD(&s->end, Bytef)&&F5_PTR_LOAD(&s->read, Bytef)!=F5_PTR_LOAD(&s->window, Bytef)) {
                      q=F5_PTR_LOAD(&s->window, Bytef);
                      m=(uInt)(uInt)(q<F5_PTR_LOAD(&s->read, Bytef)?F5_PTR_LOAD(&s->read, Bytef)-q-1:F5_PTR_LOAD(&s->end, Bytef)-q);
                  }
              }
              if(m==0) {
                  {
                      {
                          F5_PTR_STORE(&s->write, Bytef, q);
                      }
                      r=inflate_flush(s,z,r);
                      {
                          q=F5_PTR_LOAD(&s->write, Bytef);
                          m=(uInt)(uInt)(q<F5_PTR_LOAD(&s->read, Bytef)?F5_PTR_LOAD(&s->read, Bytef)-q-1:F5_PTR_LOAD(&s->end, Bytef)-q);
                      }
                  }
                  {
                      if(q==F5_PTR_LOAD(&s->end, Bytef)&&F5_PTR_LOAD(&s->read, Bytef)!=F5_PTR_LOAD(&s->window, Bytef)) {
                          q=F5_PTR_LOAD(&s->window, Bytef);
                          m=(uInt)(uInt)(q<F5_PTR_LOAD(&s->read, Bytef)?F5_PTR_LOAD(&s->read, Bytef)-q-1:F5_PTR_LOAD(&s->end, Bytef)-q);
                      }
                  }
                  if(m==0) {
                      {
                          {
                              s->bitb=b;
                              s->bitk=k;
                          }
                          {
                              z->avail_in=n;
                              z->total_in+=p-(Bytef *)z->next_in;
                              z->next_in=(unsigned int)(unsigned long)p;
                          }
                          {
                              F5_PTR_STORE(&s->write, Bytef, q);
                          }
                      }
                      return inflate_flush(s,z,r);
                  }
              }
          }
          r=0;
      }
      t = s->sub.left;
      if (t > n) {
          t = n;
      }
      if (t > m) {
          t = m;
      }
      c_memcpy(q, p, t);
      p += t;
      n -= t;
      q += t;
      m -= t;
      if ((s->sub.left -= t) != 0)
        break;
      ;
      s->mode = s->last ? DRY : TYPE;
      break;
    case TABLE:
      {
          while(k<(14)) {
              {
                  if(n) {
                      r=0;
                  } else {
                      {
                          {
                              s->bitb=b;
                              s->bitk=k;
                          }
                          {
                              z->avail_in=n;
                              z->total_in+=p-(Bytef *)z->next_in;
                              z->next_in=(unsigned int)(unsigned long)p;
                          }
                          {
                              F5_PTR_STORE(&s->write, Bytef, q);
                          }
                      }
                      return inflate_flush(s,z,r);
                  }
              };
              b|=((uLong)(n--,*p++))<<k;
              k+=8;
          }
      }
      s->sub.trees.table = t = (uInt)b & 0x3fff;
      if ((t & 0x1f) > 29 || ((t >> 5) & 0x1f) > 29)
      {
        s->mode = BAD;
        ;
        r = (-3);
        {
            {
                {
                    s->bitb=b;
                    s->bitk=k;
                }
                {
                    z->avail_in=n;
                    z->total_in+=p-(Bytef *)z->next_in;
                    z->next_in=(unsigned int)(unsigned long)p;
                }
                {
                    F5_PTR_STORE(&s->write, Bytef, q);
                }
            }
            return inflate_flush(s,z,r);
        }
      }
      t = 258 + (t & 0x1f) + ((t >> 5) & 0x1f);
      if (t < 19)
        t = 19;
      if (F5_PTR_STORE(&s->sub.trees.blens, uIntf, (uIntf*)(*F5_FPTR_GET((z)->zalloc, alloc_func))((voidpf)(unsigned long)(z)->opaque, (t), (sizeof(uInt)))) == 0)
      {
        r = (-4);
        {
            {
                {
                    s->bitb=b;
                    s->bitk=k;
                }
                {
                    z->avail_in=n;
                    z->total_in+=p-(Bytef *)z->next_in;
                    z->next_in=(unsigned int)(unsigned long)p;
                }
                {
                    F5_PTR_STORE(&s->write, Bytef, q);
                }
            }
            return inflate_flush(s,z,r);
        }
      }
      {
          b>>=(14);
          k-=(14);
      }
      s->sub.trees.index = 0;
      ;
      s->mode = BTREE;
    case BTREE:
      while (s->sub.trees.index < 4 + (s->sub.trees.table >> 10))
      {
        {
            while(k<(3)) {
                {
                    if(n) {
                        r=0;
                    } else {
                        {
                            {
                                s->bitb=b;
                                s->bitk=k;
                            }
                            {
                                z->avail_in=n;
                                z->total_in+=p-(Bytef *)z->next_in;
                                z->next_in=(unsigned int)(unsigned long)p;
                            }
                            {
                                F5_PTR_STORE(&s->write, Bytef, q);
                            }
                        }
                        return inflate_flush(s,z,r);
                    }
                };
                b|=((uLong)(n--,*p++))<<k;
                k+=8;
            }
        }
        (F5_PTR_LOAD(&s->sub.trees.blens, uIntf))[border[s->sub.trees.index++]] = (uInt)b & 7;
        {
            b>>=(3);
            k-=(3);
        }
      }
      while (s->sub.trees.index < 19)
        (F5_PTR_LOAD(&s->sub.trees.blens, uIntf))[border[s->sub.trees.index++]] = 0;
      s->sub.trees.bb = 7;
      t = inflate_trees_bits(F5_PTR_LOAD(&s->sub.trees.blens, uIntf), &s->sub.trees.bb,
                             (F5_PTR_CELL(inflate_huft) *)&s->sub.trees.tb, z);
      if (t != 0)
      {
        r = t;
        if (r == (-3))
          s->mode = BAD;
        {
            {
                {
                    s->bitb=b;
                    s->bitk=k;
                }
                {
                    z->avail_in=n;
                    z->total_in+=p-(Bytef *)z->next_in;
                    z->next_in=(unsigned int)(unsigned long)p;
                }
                {
                    F5_PTR_STORE(&s->write, Bytef, q);
                }
            }
            return inflate_flush(s,z,r);
        }
      }
      s->sub.trees.index = 0;
      ;
      s->mode = DTREE;
    case DTREE:
      while (t = s->sub.trees.table,
             s->sub.trees.index < 258 + (t & 0x1f) + ((t >> 5) & 0x1f))
      {
        inflate_huft *h;
        uInt i, j, c;
        t = s->sub.trees.bb;
        {
            while(k<(t)) {
                {
                    if(n) {
                        r=0;
                    } else {
                        {
                            {
                                s->bitb=b;
                                s->bitk=k;
                            }
                            {
                                z->avail_in=n;
                                z->total_in+=p-(Bytef *)z->next_in;
                                z->next_in=(unsigned int)(unsigned long)p;
                            }
                            {
                                F5_PTR_STORE(&s->write, Bytef, q);
                            }
                        }
                        return inflate_flush(s,z,r);
                    }
                };
                b|=((uLong)(n--,*p++))<<k;
                k+=8;
            }
        }
        h = F5_PTR_LOAD(&s->sub.trees.tb, inflate_huft) + ((uInt)b & inflate_mask[t]);
        t = h->word.what.Bits;
        c = h->more.Base;
        if (c < 16)
        {
          {
              b>>=(t);
              k-=(t);
          }
          (F5_PTR_LOAD(&s->sub.trees.blens, uIntf))[s->sub.trees.index++] = c;
        }
        else
        {
          i = c == 18 ? 7 : c - 14;
          j = c == 18 ? 11 : 3;
          {
              while(k<(t + i)) {
                  {
                      if(n) {
                          r=0;
                      } else {
                          {
                              {
                                  s->bitb=b;
                                  s->bitk=k;
                              }
                              {
                                  z->avail_in=n;
                                  z->total_in+=p-(Bytef *)z->next_in;
                                  z->next_in=(unsigned int)(unsigned long)p;
                              }
                              {
                                  F5_PTR_STORE(&s->write, Bytef, q);
                              }
                          }
                          return inflate_flush(s,z,r);
                      }
                  };
                  b|=((uLong)(n--,*p++))<<k;
                  k+=8;
              }
          }
          {
              b>>=(t);
              k-=(t);
          }
          j += (uInt)b & inflate_mask[i];
          {
              b>>=(i);
              k-=(i);
          }
          i = s->sub.trees.index;
          t = s->sub.trees.table;
          if (i + j > 258 + (t & 0x1f) + ((t >> 5) & 0x1f) ||
              (c == 16 && i < 1))
          {
            s->mode = BAD;
            ;
            r = (-3);
            {
                {
                    {
                        s->bitb=b;
                        s->bitk=k;
                    }
                    {
                        z->avail_in=n;
                        z->total_in+=p-(Bytef *)z->next_in;
                        z->next_in=(unsigned int)(unsigned long)p;
                    }
                    {
                        F5_PTR_STORE(&s->write, Bytef, q);
                    }
                }
                return inflate_flush(s,z,r);
            }
          }
          c = c == 16 ? (F5_PTR_LOAD(&s->sub.trees.blens, uIntf))[i - 1] : 0;
          do {
            (F5_PTR_LOAD(&s->sub.trees.blens, uIntf))[i++] = c;
          } while (--j);
          s->sub.trees.index = i;
        }
      }
      inflate_trees_free(F5_PTR_LOAD(&s->sub.trees.tb, inflate_huft), z);
      s->sub.trees.tb = 0;
      {
        uInt bl, bd;
        F5_PTR_CELL(inflate_huft) tl;
        F5_PTR_CELL(inflate_huft) td;
        inflate_codes_statef *c;
        bl = 9;
        bd = 6;
        t = s->sub.trees.table;
        t = inflate_trees_dynamic(257 + (t & 0x1f), 1 + ((t >> 5) & 0x1f),
                                  F5_PTR_LOAD(&s->sub.trees.blens, uIntf), &bl, &bd, &tl, &td, z);
        if (t != 0)
        {
          if (t == (uInt)(-3))
            s->mode = BAD;
          r = t;
          {
              {
                  {
                      s->bitb=b;
                      s->bitk=k;
                  }
                  {
                      z->avail_in=n;
                      z->total_in+=p-(Bytef *)z->next_in;
                      z->next_in=(unsigned int)(unsigned long)p;
                  }
                  {
                      F5_PTR_STORE(&s->write, Bytef, q);
                  }
              }
              return inflate_flush(s,z,r);
          }
        }
        ;
        if ((c = inflate_codes_new(bl, bd, F5_PTR_GET(tl, inflate_huft), F5_PTR_GET(td, inflate_huft), z)) == 0)
        {
          inflate_trees_free(F5_PTR_GET(td, inflate_huft), z);
          inflate_trees_free(F5_PTR_GET(tl, inflate_huft), z);
          r = (-4);
          {
              {
                  {
                      s->bitb=b;
                      s->bitk=k;
                  }
                  {
                      z->avail_in=n;
                      z->total_in+=p-(Bytef *)z->next_in;
                      z->next_in=(unsigned int)(unsigned long)p;
                  }
                  {
                      F5_PTR_STORE(&s->write, Bytef, q);
                  }
              }
              return inflate_flush(s,z,r);
          }
        }
        (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)(F5_PTR_LOAD(&s->sub.trees.blens, uIntf)));
        F5_PTR_SET(s->sub.decode.codes, inflate_codes_statef, c);
        s->sub.decode.tl = tl;
        s->sub.decode.td = td;
      }
      s->mode = CODES;
    case CODES:
      {
          {
              s->bitb=b;
              s->bitk=k;
          }
          {
              z->avail_in=n;
              z->total_in+=p-(Bytef *)z->next_in;
              z->next_in=(unsigned int)(unsigned long)p;
          }
          {
              F5_PTR_STORE(&s->write, Bytef, q);
          }
      }
      if ((r = inflate_codes(s, z, r)) != 1)
        return inflate_flush(s, z, r);
      r = 0;
      inflate_codes_free(F5_PTR_LOAD(&s->sub.decode.codes, inflate_codes_statef), z);
      inflate_trees_free(F5_PTR_LOAD(&s->sub.decode.td, inflate_huft), z);
      inflate_trees_free(F5_PTR_LOAD(&s->sub.decode.tl, inflate_huft), z);
      {
          {
              p=(Bytef *)z->next_in;
              n=z->avail_in;
              b=s->bitb;
              k=s->bitk;
          }
          {
              q=F5_PTR_LOAD(&s->write, Bytef);
              m=(uInt)(uInt)(q<F5_PTR_LOAD(&s->read, Bytef)?F5_PTR_LOAD(&s->read, Bytef)-q-1:F5_PTR_LOAD(&s->end, Bytef)-q);
          }
      }
      ;
      if (!s->last)
      {
        s->mode = TYPE;
        break;
      }
      if (k > 7)
      {
       
        k -= 8;
        n++;
        p--;
      }
      s->mode = DRY;
    case DRY:
      {
          {
              F5_PTR_STORE(&s->write, Bytef, q);
          }
          r=inflate_flush(s,z,r);
          {
              q=F5_PTR_LOAD(&s->write, Bytef);
              m=(uInt)(uInt)(q<F5_PTR_LOAD(&s->read, Bytef)?F5_PTR_LOAD(&s->read, Bytef)-q-1:F5_PTR_LOAD(&s->end, Bytef)-q);
          }
      }
      if (F5_PTR_LOAD(&s->read, Bytef) != F5_PTR_LOAD(&s->write, Bytef))
        {
            {
                {
                    s->bitb=b;
                    s->bitk=k;
                }
                {
                    z->avail_in=n;
                    z->total_in+=p-(Bytef *)z->next_in;
                    z->next_in=(unsigned int)(unsigned long)p;
                }
                {
                    F5_PTR_STORE(&s->write, Bytef, q);
                }
            }
            return inflate_flush(s,z,r);
        }
      s->mode = DONE;
    case DONE:
      r = 1;
      {
          {
              {
                  s->bitb=b;
                  s->bitk=k;
              }
              {
                  z->avail_in=n;
                  z->total_in+=p-(Bytef *)z->next_in;
                  z->next_in=(unsigned int)(unsigned long)p;
              }
              {
                  F5_PTR_STORE(&s->write, Bytef, q);
              }
          }
          return inflate_flush(s,z,r);
      }
    case BAD:
      r = (-3);
      {
          {
              {
                  s->bitb=b;
                  s->bitk=k;
              }
              {
                  z->avail_in=n;
                  z->total_in+=p-(Bytef *)z->next_in;
                  z->next_in=(unsigned int)(unsigned long)p;
              }
              {
                  F5_PTR_STORE(&s->write, Bytef, q);
              }
          }
          return inflate_flush(s,z,r);
      }
    default:
      r = (-2);
      {
          {
              {
                  s->bitb=b;
                  s->bitk=k;
              }
              {
                  z->avail_in=n;
                  z->total_in+=p-(Bytef *)z->next_in;
                  z->next_in=(unsigned int)(unsigned long)p;
              }
              {
                  F5_PTR_STORE(&s->write, Bytef, q);
              }
          }
          return inflate_flush(s,z,r);
      }
  }
}


/* --- member 3: inflate_blocks_free --- */
/* zlib v1.0.4: infblock.c (inflate_blocks_free, inl_prev:inflate_blocks_free) */
int inflate_blocks_free(s, z, c)
inflate_blocks_statef *s;
z_streamp z;
uLongf *c;
{
  inflate_blocks_reset(s, z, c);
  (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)(F5_PTR_LOAD(&s->window, Bytef)));
  (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)(s));
  ;
  return 0;
}

/* --- member 4: inflate_set_dictionary --- */
void inflate_set_dictionary(inflate_blocks_statef *s, const Bytef *d, uInt n) {
    c_memcpy(F5_PTR_GET(s->window, Bytef), d, n);
    F5_PTR_SET(s->read, Bytef, F5_PTR_SET(s->write, Bytef, F5_PTR_GET(s->window, Bytef) + n));
}
