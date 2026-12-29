/* MATCHING TIER-1 C FUNCTION: osSpTaskYielded @ 0x40041af0 (128 B, profile=ido53_o1_mul) */
/* libultra: src/io/sptaskyielded.c (osSpTaskYielded) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

extern s32 __osSpGetStatus();
typedef struct OSTask_t {
 u32 type;
 u32 flags;
 u32 ucode_boot;
 u32 ucode_boot_size;
 u32 ucode;
 u32 ucode_size;
 u32 ucode_data;
 u32 ucode_data_size;
 u32 dram_stack;
 u32 dram_stack_size;
 u32 output_buff;
 u32 output_buff_size;
 u32 data_ptr;
 u32 data_size;
 u32 yield_data_ptr;
 u32 yield_data_size;
} OSTask_t;
typedef union {
    OSTask_t t;
    long long int force_structure_alignment;
} OSTask;
s32 osSpTaskYielded(OSTask *taskRecPtr) {
    s32 taskStatusWord;
    s32 yieldedBit;

    taskStatusWord = __osSpGetStatus();
    if (taskStatusWord & 0x100) {
        yieldedBit = 1;
    } else {
        yieldedBit = 0;
    }
    if (taskStatusWord & 0x80) {
        taskRecPtr->t.flags = (s32) (taskRecPtr->t.flags | yieldedBit);
        taskRecPtr->t.flags = (s32) (taskRecPtr->t.flags & ~2);
    }
    return yieldedBit;
}
