#ifndef IJIM_TYPES_H
#define IJIM_TYPES_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef enum { _F5_PTR32_MAX = 0xFFFFFFFFU } F5Ptr32; /* 4B unsigned guest VA handle: ILP32==LP64 size/align, zero-extends on LP64, distinct TBAA set on GCC 2.95.1 */
typedef enum { _F5_PTR32B_MAX = 0xFFFFFFFFU } F5Ptr32B; /* second distinct 4B guest VA handle alias set (for nested ptr-to-ptr TBAA) */
typedef enum { _F5_S32L_MIN = -2147483647 - 1, _F5_S32L_MAX = 2147483647 } F5S32Long; /* 4B signed int (ILP32==LP64, distinct TBAA set for retail 'long' fields) */
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef unsigned char byte;
typedef signed char sbyte;
typedef unsigned short word;
typedef unsigned int dword;
typedef unsigned long long qword;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int int3;
typedef unsigned int uint3;
typedef void *pointer;
typedef char *string;
typedef int (*code)();

#ifndef NULL
#define NULL ((void *)0)
#endif

/* libultra PR/os_system.h TV type constants (osTvType) */
#ifndef OS_TV_PAL
#define OS_TV_PAL  0
#define OS_TV_NTSC 1
#define OS_TV_MPAL 2
#endif

/* LP64-safe 4-byte guest pointer-cell accessors.
 * On N64 MIPS (ILP32, sizeof(void*) == 4), these expand to native pointer-cell
 * operations preserving exact GCC 2.95.1 TBAA alias sets and POSTINCREMENT codegen.
 * On LP64 hosts (sizeof(void*) == 8), these read/write exactly 4 bytes (zero-extended
 * to 64-bit pointer) with zero adjacent-word corruption and zero strict-aliasing UB. */
#if defined(__mips__) || defined(_MIPS_SZPTR)
#define F5_PTR(T, h)                    ((T *)(u32)(h))
#define F5_PTR_AT(T, base, i)           ((T *)(u32)((u32 *)(u32)(base))[(i)])
#define F5_PTR_CELL(T)                  T *
#define F5_PTR_GET(cell, T)             (cell)
#define F5_PTR_SET(cell, T, v)          ((cell) = (v))
#define F5_PTR_POSTINC(cell, T)         ((cell)++)
#define F5_PTR_ADD(cell, T, n)          ((cell) += (n))
#define F5_PTR_FIELD_POSTINC(field, T)  ((*(T **)&(field))++)
#define F5_PTR_POSTINC_ADDR(addr, T)    ((*(T **)(addr))++)
#define F5_PTR_ADD_ADDR(addr, T, n)     ((*(T **)(addr)) += (n))
#define F5_PTR_LOAD(addr, T)            (*(T **)(addr))
#define F5_PTR_STORE(addr, T, v)        (*(T **)(addr) = (v))
#define F5_PTR_IDX_LOAD(base, i, T)     (((T **)(base))[(i)])
#define F5_PTR_IDX_STORE(base, i, T, v) (((T **)(base))[(i)] = (v))
#define F5_FPTR_LOAD(addr, FnPtrT)      (*(FnPtrT *)(addr))
#define F5_FPTR_CELL(FnPtrT)            FnPtrT
#define F5_FPTR_GET(cell, FnPtrT)       (cell)
#define F5_FPTR_SET(cell, FnPtrT, v)    ((cell) = (v))
#define F5_U32_HI16(p)                  (((u16 *)(p))[0])
#define F5_U32_LO16(p)                  (((u16 *)(p))[1])
#define F5_BE_SUBWORD_U16(w_sym, lo_sym) (lo_sym)
#define F5_U32_B0(p)                    (((u8 *)(p))[0])
#define F5_U32_B1(p)                    (((u8 *)(p))[1])
#define F5_U32_B2(p)                    (((u8 *)(p))[2])
#define F5_U32_B3(p)                    (((u8 *)(p))[3])
#define F5_U32_B3_MASK(p, m)            ((*(u32 *)(p)) & (m))
#define F5_BE_U32_HI16_MASK(w, m16)     ((w) & ((u32)(m16) << 16))
#define F5_BE_U32_HI16_CONST(v16)       ((u32)(v16) << 16)
#define F5_BE_U32_HI16_CLEAR(val, m16)  ((val) & ~((u32)(m16) << 16))
#define F5_BE_U32_HI16_AND_EQ(w, m16)   ((w) &= (((u32)(m16) << 16) | 0xFFFFU))
#define F5_BE_U32_HI16_OR_EQ(w, v16)    ((w) |= ((u32)(v16) << 16))
#define F5_BE_U32_B0_MASK(w, m8)        ((w) & ((u32)(m8) << 24))
#define F5_BE_U32_B0_CONST(v8)          ((u32)(v8) << 24)
#define F5_BE_BYTES32(v)                (v)
#define F5_U16_HI8(p)                   (((u8 *)(p))[0])
#define F5_U16_LO8(p)                   (((u8 *)(p))[1])
#define F5_PACK_MAT_NVERTS(mat, nv)     (((u32)(mat) << 16) | ((u32)(nv) << 8))
#define F5_PACK_MAT_ONLY(mat)           ((u32)(mat) << 16)
#define F5_PACK_BE_U16_PAIR(hi, lo)     (((u32)(u16)(hi) << 16) | (u32)(u16)(lo))
#define F5_COPY_TEX_HDR8(dst, src)      __builtin_memcpy((dst), (src), 8)
#define F5_BE16(x)                      (x)
#define F5_BE32(x)                      (x)
#define F5_BE32_ARRAY_SWAP(ptr, n)      do {} while (0)
#define F5_PHYS0_PTR(T, p)              ((T *)(p))
#define F5_PHYS0_GUARD(T, var)          do {} while (0)
#define F5_RET_ABI(narrowT, mipsT)      mipsT
#define F5_SMP_MB()                     do {} while (0)
#define F5_IDLE_FOREVER()               do { for (;;) {} } while (0)
#define F5_RUNNING_THREAD()             (os_running_thread)
#else
static __inline__ void *_f5_ptr32_load(const void *addr) {
    u32 v;
    __builtin_memcpy(&v, addr, 4);
    return (void *)(unsigned long)v;
}
static __inline__ void *_f5_ptr32_store(void *addr, const void *val) {
    u32 v = (u32)(unsigned long)val;
    __builtin_memcpy(addr, &v, 4);
    return (void *)val;
}
static __inline__ void *_f5_ptr32_postinc(void *cell, u32 stride) {
    u32 old, nxt;
    __builtin_memcpy(&old, cell, 4);
    nxt = old + stride;
    __builtin_memcpy(cell, &nxt, 4);
    return (void *)(unsigned long)old;
}
static __inline__ void *_f5_ptr32_add(void *cell, s32 delta) {
    u32 v;
    __builtin_memcpy(&v, cell, 4);
    v = (u32)((s32)v + delta);
    __builtin_memcpy(cell, &v, 4);
    return (void *)(unsigned long)v;
}
#define _F5_ADDR64(x)                   ((sizeof((0, (x))) == 4) ? (unsigned long)(u32)(unsigned long)(x) : (unsigned long)(x))
#define F5_PTR(T, h)                    ((T *)_F5_ADDR64(h))
#define F5_PTR_AT(T, base, i)           ((T *)(unsigned long)((const u32 *)_F5_ADDR64(base))[(i)])
#define F5_PTR_CELL(T)                  F5Ptr32
#define F5_PTR_GET(cell, T)             ((T *)(unsigned long)(u32)(cell))
#define F5_PTR_SET(cell, T, v)          ((T *)(unsigned long)((cell) = (F5Ptr32)(u32)(unsigned long)(v)))
#define F5_PTR_POSTINC(cell, T)         ((T *)_f5_ptr32_postinc((void *)&(cell), (u32)sizeof(T)))
#define F5_PTR_ADD(cell, T, n)          ((T *)_f5_ptr32_add((void *)&(cell), (s32)((n) * (s32)sizeof(T))))
#define F5_PTR_FIELD_POSTINC(field, T)  ((T *)_f5_ptr32_postinc((void *)&(field), (u32)sizeof(T)))
#define F5_PTR_POSTINC_ADDR(addr, T)    ((T *)_f5_ptr32_postinc((void *)_F5_ADDR64(addr), (u32)sizeof(T)))
#define F5_PTR_ADD_ADDR(addr, T, n)     ((T *)_f5_ptr32_add((void *)_F5_ADDR64(addr), (s32)((n) * (s32)sizeof(T))))
#define F5_PTR_LOAD(addr, T)            ((T *)_f5_ptr32_load((const void *)_F5_ADDR64(addr)))
#define F5_PTR_STORE(addr, T, v)        ((T *)_f5_ptr32_store((void *)_F5_ADDR64(addr), (const void *)_F5_ADDR64(v)))
#define F5_PTR_IDX_LOAD(base, i, T)     ((T *)_f5_ptr32_load((const u8 *)_F5_ADDR64(base) + (long)(i) * 4L))
#define F5_PTR_IDX_STORE(base, i, T, v) ((T *)_f5_ptr32_store((u8 *)_F5_ADDR64(base) + (long)(i) * 4L, (const void *)_F5_ADDR64(v)))
#define F5_FPTR_LOAD(addr, FnPtrT)      ((FnPtrT)(unsigned long)_f5_ptr32_load((const void *)_F5_ADDR64(addr)))
#define F5_FPTR_CELL(FnPtrT)            F5Ptr32
#define F5_FPTR_GET(cell, FnPtrT)       ((FnPtrT)(unsigned long)(u32)(cell))
#define F5_FPTR_SET(cell, FnPtrT, v)    ((FnPtrT)(unsigned long)((cell) = (F5Ptr32)(u32)(unsigned long)(v)))
#define F5_U32_HI16(p)                  (((u16 *)(p))[1])
#define F5_U32_LO16(p)                  (((u16 *)(p))[0])
#define F5_BE_SUBWORD_U16(w_sym, lo_sym) F5_U32_LO16(&(w_sym))
#define F5_U32_B0(p)                    (((u8 *)(p))[3])
#define F5_U32_B1(p)                    (((u8 *)(p))[2])
#define F5_U32_B2(p)                    (((u8 *)(p))[1])
#define F5_U32_B3(p)                    (((u8 *)(p))[0])
#define F5_U32_B3_MASK(p, m)            (((u8 *)(p))[3] & (m))
#define F5_BE_U32_HI16_MASK(w, m16)     ((u32)(w) & (u32)(u16)(m16))
#define F5_BE_U32_HI16_CONST(v16)       ((u32)(u16)(v16))
#define F5_BE_U32_HI16_CLEAR(val, m16)  ((u32)(val) & ~(u32)(u16)(m16))
#define F5_BE_U32_HI16_AND_EQ(w, m16)   ((w) &= (0xFFFF0000U | (u32)(u16)(m16)))
#define F5_BE_U32_HI16_OR_EQ(w, v16)    ((w) |= (u32)(u16)(v16))
#define F5_BE_U32_B0_MASK(w, m8)        ((u32)(w) & (u32)(u8)(m8))
#define F5_BE_U32_B0_CONST(v8)          ((u32)(u8)(v8))
#define F5_BE_BYTES32(v)                ((((u32)(v) & 0xFFU) << 24) | (((u32)(v) & 0xFF00U) << 8) | (((u32)(v) & 0xFF0000U) >> 8) | (((u32)(v) >> 24) & 0xFFU))
#define F5_U16_HI8(p)                   (((u8 *)(p))[1])
#define F5_U16_LO8(p)                   (((u8 *)(p))[0])
#define F5_PACK_MAT_NVERTS(mat, nv)     ((u32)(u16)(mat) | ((u32)(u8)(nv) << 16))
#define F5_PACK_MAT_ONLY(mat)           ((u32)(u16)(mat))
#define F5_PACK_BE_U16_PAIR(hi, lo)     (((u32)(u16)(lo) << 16) | (u32)(u16)(hi))
static __inline__ void _f5_copy_tex_hdr8(void *dst, const void *src) {
    u32 w0, w1;
    u16 h[2];
    __builtin_memcpy(&w0, (const u8 *)src + 0, 4);
    __builtin_memcpy(&w1, (const u8 *)src + 4, 4);
    h[0] = (u16)(w1 >> 16);
    h[1] = (u16)(w1 & 0xFFFFu);
    __builtin_memcpy((u8 *)dst + 0, &w0, 4);
    __builtin_memcpy((u8 *)dst + 4, h, 4);
}
#define F5_COPY_TEX_HDR8(dst, src)      _f5_copy_tex_hdr8((dst), (src))
#define F5_BE16(x)                      __builtin_bswap16((u16)(x))
#define F5_BE32(x)                      __builtin_bswap32((u32)(x))
static __inline__ void _f5_be32_array_swap(u32 *p, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        p[i] = __builtin_bswap32(p[i]);
    }
}
#define F5_BE32_ARRAY_SWAP(ptr, n)      _f5_be32_array_swap((u32 *)(ptr), (u32)(n))
static __inline__ void *_f5_phys0_ptr(unsigned long v) {
    return (void *)(v ? v : 0x80000000UL);
}
#define F5_PHYS0_PTR(T, p)              ((T *)_f5_phys0_ptr(_F5_ADDR64(p)))
#define F5_PHYS0_GUARD(T, var)          do { if ((var) == 0) (var) = F5_PTR(T, 0x80000000u); } while (0)
#define F5_RET_ABI(narrowT, mipsT)      narrowT
#define F5_SMP_MB()                     __sync_synchronize()
extern void pc_hle_idle_forever(void);
#define F5_IDLE_FOREVER()               pc_hle_idle_forever()
extern unsigned int pc_hle_running_thread(void);
#define F5_RUNNING_THREAD()             pc_hle_running_thread()
#endif

#include "f5_constants.h"

#endif
