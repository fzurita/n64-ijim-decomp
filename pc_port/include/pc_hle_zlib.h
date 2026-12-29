/* pc_hle_zlib.h — HLE zlib shim over the guest-layout z_stream.
 *
 * Prototype (layoutMigration lane, 2026-12-12). The matched corpus carries
 * its own zlib 1.0.4 TUs in guest layout: a 56-byte (0x38) z_stream with
 * 32-bit fields (next_in@+0x00, avail_in@+0x04, total_in@+0x08,
 * next_out@+0x0C, avail_out@+0x10, total_out@+0x14, msg@+0x18,
 * state@+0x1C, zalloc@+0x20, zfree@+0x24, opaque@+0x28,
 * data_type@+0x2C, adler@+0x30, reserved@+0x34). The only non-zlib caller
 * in the matched build is inst_rec_table_author_family (inflateInit_ /
 * inflate(flush=1) / inflateEnd on a DriveRingSlot-embedded stream);
 * adler32 is called by three drive/pak TUs and is served by host libz.
 *
 * This shim keeps guest-layout fields in guestmem (the caller-visible
 * storage is exactly 0x38 bytes, so the T50 buf48-alias class cannot
 * occur) and drives a host z_stream kept in a side table keyed by a
 * small token stored in the guest `state` word. Guest buffer pointers
 * are 32-bit guest VAs; under the pc_guestmem identity mirror they are
 * valid host pointers verbatim (zero-extended), so no staging copies
 * are needed for the actual caller (heap_alloc'd ring buffers).
 *
 * Linkage: defining inflate/inflateInit2_/inflateEnd/... here collides
 * by name with host libz on purpose (static definition wins over the
 * shared library for the matched_game archive references). adler32 and
 * crc32 are NOT defined here; host libz provides them once the guest
 * zlib TUs are excluded by CMake (PC_PORT_HLE_ZLIB=ON).
 */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

struct z_stream_s;
/* Guest-layout signatures (match store TU declarations). */
int inflateInit2_(struct z_stream_s *strm, int windowBits, const char *version,
                  int stream_size);
int inflateInit_(struct z_stream_s *strm, const char *version, int stream_size);
int inflate(struct z_stream_s *strm, int flush);
int inflateEnd(struct z_stream_s *strm);
int inflateReset(struct z_stream_s *strm);
int inflateSync(struct z_stream_s *strm);
int inflateSetDictionary(struct z_stream_s *strm, const unsigned char *dictionary,
                         unsigned int dictLength);
int deflateInit2_(struct z_stream_s *strm, int level, int method, int windowBits,
                  int memLevel, int strategy, const char *version,
                  int stream_size);
int deflate(struct z_stream_s *strm, int flush);
int deflateEnd(struct z_stream_s *strm);
int deflateReset(struct z_stream_s *strm);
const char *zlibVersion(void);

#ifdef __cplusplus
}
#endif
