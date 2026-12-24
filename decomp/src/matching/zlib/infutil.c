/* MATCHING TIER-1 C FUNCTION: inflate_flush @ 0x410b2820 (416 B, profile=kmc_o3_asn64) */
/* zlib v1.0.4: infutil.c (inflate_flush, iso:inflate_flush) */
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
extern uInt inflate_mask[17];
int inflate_flush(s, z, r)
inflate_blocks_statef *s;
z_streamp z;
int r;
{
  uInt n;
  Bytef *p;
  Bytef *q;
  p = (Bytef *)z->next_out;
  q = F5_PTR_LOAD(&s->read, Bytef);
  n = (uInt)((q <= F5_PTR_LOAD(&s->write, Bytef) ? F5_PTR_LOAD(&s->write, Bytef) : F5_PTR_LOAD(&s->end, Bytef)) - q);
  if (n > z->avail_out) {
      n = z->avail_out;
  }
  if (n && r == (-5)) {
      r = 0;
  }
  z->avail_out -= n;
  z->total_out += n;
  if (s->checkfn != 0)
    z->adler = s->check = (*F5_FPTR_GET(s->checkfn, check_func))(s->check, q, n);
  c_memcpy(p, q, n);
  p += n;
  q += n;
  if (q == F5_PTR_LOAD(&s->end, Bytef))
  {
    q = F5_PTR_LOAD(&s->window, Bytef);
    if (F5_PTR_LOAD(&s->write, Bytef) == F5_PTR_LOAD(&s->end, Bytef))
      F5_PTR_STORE(&s->write, Bytef, F5_PTR_LOAD(&s->window, Bytef));
    n = (uInt)(F5_PTR_LOAD(&s->write, Bytef) - q);
    if (n > z->avail_out) {
        n = z->avail_out;
    }
    if (n && r == (-5)) {
        r = 0;
    }
    z->avail_out -= n;
    z->total_out += n;
    if (s->checkfn != 0)
      z->adler = s->check = (*F5_FPTR_GET(s->checkfn, check_func))(s->check, q, n);
    c_memcpy(p, q, n);
    p += n;
    q += n;
  }
  z->next_out = (unsigned int)(unsigned long)p;
  F5_PTR_STORE(&s->read, Bytef, q);
  return r;
}

