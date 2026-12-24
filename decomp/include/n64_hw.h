#ifndef IJIM_N64_HW_H
#define IJIM_N64_HW_H

/*
 * Standard N64 R4300 MIPS memory-mapped RCP I/O helpers (KSEG1 uncached).
 */
#ifndef KSEG1
#define KSEG1 0xA0000000
#endif

#ifndef IO_READ
#define IO_READ(addr)        (*(vu32 *)((u32)(addr) | KSEG1))
#endif

#ifndef IO_WRITE
#define IO_WRITE(addr, data) (*(vu32 *)((u32)(addr) | KSEG1) = (u32)(data))
#endif

#endif /* IJIM_N64_HW_H */
