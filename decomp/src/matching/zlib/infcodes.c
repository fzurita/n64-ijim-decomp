/* MATCHING TIER-1 GROUP TU (3 fns): inflate_codes_new + inflate_codes + inflate_codes_free
   union 0x410b1220..0x410b1a58 (2104 B, profile=kmc_o3_asn64, single link slot at head VMA) */
/* --- member 0 (head): inflate_codes_new --- */
/* zlib v1.0.4: infcodes.c (inflate_codes_new, iso:inflate_codes_new) */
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
  enum {
      START,
      LEN,
      LENEXT,
      DIST,
      DISTEXT,
      COPY,
      LIT,
      WASH,
      END,
      BADCODE
  }
    mode;
  uInt len;
  union {
    struct {
      F5_PTR_CELL(inflate_huft) tree;
      uInt need;
    } code;
    uInt lit;
    struct {
      uInt get;
      uInt dist;
    } copy;
  } sub;
  Byte lbits;
  Byte dbits;
  F5_PTR_CELL(inflate_huft) ltree;
  F5_PTR_CELL(inflate_huft) dtree;
};
inflate_codes_statef *inflate_codes_new(bl, bd, tl, td, z)
uInt bl, bd;
inflate_huft *tl;
inflate_huft *td;
z_streamp z;
{
  inflate_codes_statef *c;
  if ((c = (inflate_codes_statef *)
       (*F5_FPTR_GET((z)->zalloc, alloc_func))((voidpf)(unsigned long)(z)->opaque, (1), (sizeof(struct inflate_codes_state)))) != 0)
  {
    c->mode = START;
    c->lbits = (Byte)bl;
    c->dbits = (Byte)bd;
    F5_PTR_SET(c->ltree, inflate_huft, tl);
    F5_PTR_SET(c->dtree, inflate_huft, td);
    ;
  }
  return c;
}


/* --- member 1: inflate_codes --- */
/* zlib v1.0.4: infcodes.c (inflate_codes, iso:inflate_codes) */
int inflate_codes(s, z, r)
inflate_blocks_statef *s;
z_streamp z;
int r;
{
  uInt j;
  inflate_huft *t;
  uInt e;
  uLong b;
  uInt k;
  Bytef *p;
  uInt n;
  Bytef *q;
  uInt m;
  Bytef *f;
  inflate_codes_statef *c = F5_PTR_LOAD(&s->sub.decode.codes, inflate_codes_statef);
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
      switch (c->mode)
  {
    case START:
      if (m >= 258 && n >= 10)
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
        r = inflate_fast(c->lbits, c->dbits, F5_PTR_GET(c->ltree, inflate_huft), F5_PTR_GET(c->dtree, inflate_huft), s, z);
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
        if (r != 0)
        {
          c->mode = r == 1 ? WASH : BADCODE;
          break;
        }
      }
      c->sub.code.need = c->lbits;
      c->sub.code.tree = c->ltree;
      c->mode = LEN;
    case LEN:
      j = c->sub.code.need;
      {
          while(k<(j)) {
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
      t = F5_PTR_GET(c->sub.code.tree, inflate_huft) + ((uInt)b & inflate_mask[j]);
      {
          b>>=(t->word.what.Bits);
          k-=(t->word.what.Bits);
      }
      e = (uInt)(t->word.what.Exop);
      if (e == 0)
      {
        c->sub.lit = t->more.Base;
        ;
        c->mode = LIT;
        break;
      }
      if (e & 16)
      {
        c->sub.copy.get = e & 15;
        c->len = t->more.Base;
        c->mode = LENEXT;
        break;
      }
      if ((e & 64) == 0)
      {
        c->sub.code.need = e;
        F5_PTR_SET(c->sub.code.tree, inflate_huft, F5_PTR_LOAD(&t->more.Next, inflate_huft));
        break;
      }
      if (e & 32)
      {
        ;
        c->mode = WASH;
        break;
      }
      c->mode = BADCODE;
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
    case LENEXT:
      j = c->sub.copy.get;
      {
          while(k<(j)) {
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
      c->len += (uInt)b & inflate_mask[j];
      {
          b>>=(j);
          k-=(j);
      }
      c->sub.code.need = c->dbits;
      c->sub.code.tree = c->dtree;
      ;
      c->mode = DIST;
    case DIST:
      j = c->sub.code.need;
      {
          while(k<(j)) {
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
      t = F5_PTR_GET(c->sub.code.tree, inflate_huft) + ((uInt)b & inflate_mask[j]);
      {
          b>>=(t->word.what.Bits);
          k-=(t->word.what.Bits);
      }
      e = (uInt)(t->word.what.Exop);
      if (e & 16)
      {
        c->sub.copy.get = e & 15;
        c->sub.copy.dist = t->more.Base;
        c->mode = DISTEXT;
        break;
      }
      if ((e & 64) == 0)
      {
        c->sub.code.need = e;
        F5_PTR_SET(c->sub.code.tree, inflate_huft, F5_PTR_LOAD(&t->more.Next, inflate_huft));
        break;
      }
      c->mode = BADCODE;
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
    case DISTEXT:
      j = c->sub.copy.get;
      {
          while(k<(j)) {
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
      c->sub.copy.dist += (uInt)b & inflate_mask[j];
      {
          b>>=(j);
          k-=(j);
      }
      ;
      c->mode = COPY;
    case COPY:
      f = (uInt)(q - F5_PTR_LOAD(&s->window, Bytef)) < c->sub.copy.dist ?
          F5_PTR_LOAD(&s->end, Bytef) - (c->sub.copy.dist - (q - F5_PTR_LOAD(&s->window, Bytef))) :
          q - c->sub.copy.dist;
      while (c->len)
      {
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
        {
            *q++=(Byte)(*f++);
            m--;
        }
        if (f == F5_PTR_LOAD(&s->end, Bytef))
          f = F5_PTR_LOAD(&s->window, Bytef);
        c->len--;
      }
      c->mode = START;
      break;
    case LIT:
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
      {
          *q++=(Byte)(c->sub.lit);
          m--;
      }
      c->mode = START;
      break;
    case WASH:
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
      c->mode = END;
    case END:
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
    case BADCODE:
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


/* --- member 2: inflate_codes_free --- */
/* zlib v1.0.4: infcodes.c (inflate_codes_free, iso:inflate_codes_free) */
void inflate_codes_free(c, z)
inflate_codes_statef *c;
z_streamp z;
{
  (*F5_FPTR_GET((z)->zfree, free_func))((voidpf)(unsigned long)(z)->opaque, (voidpf)(c));
  ;
}

