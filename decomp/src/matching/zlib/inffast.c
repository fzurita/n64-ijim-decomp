/* MATCHING TIER-1 C FUNCTION: inflate_fast @ 0x410b1a60 (888 B, profile=kmc_o3_asn64) */
/* zlib v1.0.4: inffast.c (inflate_fast, iso:inflate_fast) */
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
extern struct inflate_blocks_state;
typedef struct inflate_blocks_state inflate_blocks_statef;
extern inflate_blocks_statef * inflate_blocks_new ( z_streamp z, check_func c, uInt w);
extern int inflate_blocks ( inflate_blocks_statef *, z_streamp , int);
extern void inflate_blocks_reset ( inflate_blocks_statef *, z_streamp , uLongf *);
extern int inflate_blocks_free ( inflate_blocks_statef *, z_streamp , uLongf *);
extern void inflate_set_dictionary ( inflate_blocks_statef *s, const Bytef *d, uInt n);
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
extern int inflate_fast ( uInt, uInt, inflate_huft *, inflate_huft *, inflate_blocks_statef *, z_streamp );
struct inflate_codes_state {
    int dummy;
};
int inflate_fast(bl, bd, tl, td, s, z)
uInt bl, bd;
inflate_huft *tl;
inflate_huft *td;
inflate_blocks_statef *s;
z_streamp z;
{
  inflate_huft *t;
  uInt e;
  uLong b;
  uInt k;
  Bytef *p;
  uInt n;
  Bytef *q;
  uInt m;
  uInt ml;
  uInt md;
  uInt c;
  uInt d;
  Bytef *r;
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
  ml = inflate_mask[bl];
  md = inflate_mask[bd];
  do {
    {
        while(k<(20)) {
            b|=((uLong)(n--,*p++))<<k;
            k+=8;
        }
    }
    if ((e = (t = tl + ((uInt)b & ml))->word.what.Exop) == 0)
    {
      {
          b>>=(t->word.what.Bits);
          k-=(t->word.what.Bits);
      }
      ;
      *q++ = (Byte)t->more.Base;
      m--;
      continue;
    }
    do {
      {
          b>>=(t->word.what.Bits);
          k-=(t->word.what.Bits);
      }
      if (e & 16)
      {
        e &= 15;
        c = t->more.Base + ((uInt)b & inflate_mask[e]);
        {
            b>>=(e);
            k-=(e);
        }
        ;
        {
            while(k<(15)) {
                b|=((uLong)(n--,*p++))<<k;
                k+=8;
            }
        };
        e = (t = td + ((uInt)b & md))->word.what.Exop;
        do {
          {
              b>>=(t->word.what.Bits);
              k-=(t->word.what.Bits);
          }
          if (e & 16)
          {
            e &= 15;
            {
                while(k<(e)) {
                    b|=((uLong)(n--,*p++))<<k;
                    k+=8;
                }
            }
            d = t->more.Base + ((uInt)b & inflate_mask[e]);
            {
                b>>=(e);
                k-=(e);
            }
            ;
            m -= c;
            if ((uInt)(q - F5_PTR_LOAD(&s->window, Bytef)) >= d)
            {
              r = q - d;
              *q++ = *r++;
              c--;
              *q++ = *r++;
              c--;
            }
            else
            {
              e = d - (uInt)(q - F5_PTR_LOAD(&s->window, Bytef));
              r = F5_PTR_LOAD(&s->end, Bytef) - e;
              if (c > e)
              {
                c -= e;
                do {
                  *q++ = *r++;
                } while (--e);
                r = F5_PTR_LOAD(&s->window, Bytef);
              }
            }
            do {
              *q++ = *r++;
            } while (--c);
            break;
          }
          else if ((e & 64) == 0)
            e = (t = F5_PTR_LOAD(&t->more.Next, inflate_huft) + ((uInt)b & inflate_mask[e]))->word.what.Exop;
          else
          {
            ;
            {
                n+=(c=k>>3);
                p-=c;
                k&=7;
            }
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
            return (-3);
          }
        } while (1);
        break;
      }
      if ((e & 64) == 0)
      {
        if ((e = (t = F5_PTR_LOAD(&t->more.Next, inflate_huft) + ((uInt)b & inflate_mask[e]))->word.what.Exop) == 0)
        {
          {
              b>>=(t->word.what.Bits);
              k-=(t->word.what.Bits);
          }
          ;
          *q++ = (Byte)t->more.Base;
          m--;
          break;
        }
      }
      else if (e & 32)
      {
        ;
        {
            n+=(c=k>>3);
            p-=c;
            k&=7;
        }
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
        return 1;
      }
      else
      {
        ;
        {
            n+=(c=k>>3);
            p-=c;
            k&=7;
        }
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
        return (-3);
      }
    } while (1);
  } while (m >= 258 && n >= 10);
  {
      n+=(c=k>>3);
      p-=c;
      k&=7;
  }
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
  return 0;
}

