/* MATCHING TIER-1 C FUNCTION: adler32 @ 0x410af6b0 (488 B, profile=kmc_o3_asn64) */
/* zlib v1.0.4: adler32.c (adler32, iso:adler32) */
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
struct internal_state {
    int dummy;
};
extern uLongf *get_crc_table (void);
uLong adler32(adler, buf, len)
    uLong adler;
    const Bytef *buf;
    uInt len;
    {
    unsigned long s1 = adler & 0xffff;
    unsigned long s2 = (adler >> 16) & 0xffff;
    int k;
    if (buf == 0) {
        return 1L;
    }
    while (len > 0) {
        k = len < 5552 ? len : 5552;
        len -= k;
        while (k >= 16) {
            {
                s1 += buf[0];
                s2 += s1;
            };
            {
                s1 += buf[0 +1];
                s2 += s1;
            };
            ;
            {
                s1 += buf[0 +2];
                s2 += s1;
            };
            {
                s1 += buf[0 +2 +1];
                s2 += s1;
            };;; {s1 += buf[0 +4]; s2 += s1;}; {s1 += buf[0 +4 +1]; s2 += s1;};; {s1 += buf[0 +4 +2]; s2 += s1;}; {s1 += buf[0 +4 +2 +1]; s2 += s1;};;;; {s1 += buf[8]; s2 += s1;}; {s1 += buf[8 +1]; s2 += s1;};; {s1 += buf[8 +2]; s2 += s1;}; {s1 += buf[8 +2 +1]; s2 += s1;};;; {s1 += buf[8 +4]; s2 += s1;}; {s1 += buf[8 +4 +1]; s2 += s1;};; {s1 += buf[8 +4 +2]; s2 += s1;}; {s1 += buf[8 +4 +2 +1]; s2 += s1;};;;;;
     buf += 16;
            k -= 16;
        }
        if (k != 0) do {
            s1 += *buf++;
     s2 += s1;
        } while (--k);
        s1 %= 65521L;
        s2 %= 65521L;
    }
    return (s2 << 16) | s1;
}

