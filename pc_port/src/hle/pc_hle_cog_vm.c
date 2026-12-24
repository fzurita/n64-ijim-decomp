/* pc_hle_cog_vm.c — Native C implementation of the retail 53-opcode Sith COG
 * bytecode virtual machine (cog_program_step @ 0x41029cb0 + ovl_island_41029dd0
 * + ovl_island_4102a8e8 + cog_param_push/pop + tile_block_advance_refcount).
 *
 * Transcribed faithfully from rom_match/rom_build/asm/nonmatchings/overlay/:
 *   - cog_program_step.s
 *   - ovl_island_41029dd0.s (53 opcodes 0x00..0x34 + RET @ 0x4102a7a0)
 *   - ovl_island_4102a8e8.s (14 argument poppers + symref deref + var store)
 *   - cog_param_push.s / cog_param_pop.s
 *   - tile_block_advance_refcount.s
 *
 * Overrides the weak no-op stub in pc_hle_closure_stubs.c. */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

extern uint32_t world_ptr;
extern uint8_t *tile_slot_acquire_refcount(int32_t cog_id, int32_t blk_idx);
extern void tile_refcount_dec(int32_t cog_id, int32_t blk_idx);
extern void cog_message_pair_enqueue(void *rec);
extern void *alloc_thing_from_world_template_entry(int32_t template_id);
extern void *sithTemplate_CacheLoadByIndex(int32_t cache_id);

static inline float u32_to_f32(uint32_t u)
{
    float f;
    memcpy(&f, &u, sizeof(f));
    return f;
}

static inline uint32_t f32_to_u32(float f)
{
    uint32_t u;
    memcpy(&u, &f, sizeof(u));
    return u;
}

/* Exact-ABI 404-verb dispatch table (generated from 0x4004A820 + compiled C defs). */
#include "pc_hle_cog_verbs_gen.inc"

/* Retail return-type lookup table @ 0x4004A500 (16 bytes indexed by sig >> 60). */
typedef enum CogValType {
    COG_TYPE_NONE   = 0,
    COG_TYPE_SYMREF = 2,
    COG_TYPE_FLOAT  = 3,
    COG_TYPE_INT    = 4,
    COG_TYPE_STRING = 5,
    COG_TYPE_VECTOR = 6
} CogValType;

typedef enum CogArgKind {
    COG_ARG_INT       = 1,
    COG_ARG_FLOAT     = 2,
    COG_ARG_THING     = 3,
    COG_ARG_TEMPLATE  = 4,
    COG_ARG_SECTOR    = 5,
    COG_ARG_SURFACE   = 6,
    COG_ARG_KEYFRAME  = 7,
    COG_ARG_INT_ALT8  = 8,
    COG_ARG_COG       = 9,
    COG_ARG_INT_ALT10 = 10,
    COG_ARG_VECTOR    = 11,
    COG_ARG_MODEL     = 12,
    COG_ARG_AICLASS   = 13,
    COG_ARG_STRING    = 14
} CogArgKind;

typedef enum CogOpcode {
    COG_OP_NOP             = 0x00,
    COG_OP_PUSH_INTS       = 0x01,
    COG_OP_PUSH_FLOATS     = 0x02,
    COG_OP_NOP_03          = 0x03,
    COG_OP_ARRAY_INDEX     = 0x04,
    COG_OP_CALL_VERB       = 0x05,
    COG_OP_ASSIGN          = 0x06,
    COG_OP_PUSH_VEC_IMM    = 0x07,
    COG_OP_ADD             = 0x08,
    COG_OP_SUB             = 0x09,
    COG_OP_MUL             = 0x0A,
    COG_OP_DIV             = 0x0B,
    COG_OP_MOD             = 0x0C,
    COG_OP_LOGICAL_NOT     = 0x0D,
    COG_OP_NEG             = 0x0E,
    COG_OP_CMP_GT          = 0x0F,
    COG_OP_CMP_LT          = 0x10,
    COG_OP_CMP_EQ          = 0x11,
    COG_OP_CMP_LE          = 0x12,
    COG_OP_CMP_GE          = 0x13,
    COG_OP_LOGICAL_AND     = 0x14,
    COG_OP_LOGICAL_OR      = 0x15,
    COG_OP_CMP_NE          = 0x16,
    COG_OP_BIT_AND         = 0x17,
    COG_OP_BIT_OR          = 0x18,
    COG_OP_NOP_19          = 0x19,
    COG_OP_JZ              = 0x1A,
    COG_OP_JNZ             = 0x1B,
    COG_OP_JMP             = 0x1C,
    COG_OP_RET             = 0x1D,
    COG_OP_CALL            = 0x1E,
    COG_OP_INC_STACK       = 0x1F,
    COG_OP_DEC_STACK       = 0x20,
    COG_OP_INC_VAR         = 0x21,
    COG_OP_SET_VAR_IMM32   = 0x22,
    COG_OP_SET_VAR_IMM8    = 0x23,
    COG_OP_PUSH_INT16      = 0x24,
    COG_OP_PUSH_SYM        = 0x25,
    COG_OP_PUSH_BIT        = 0x26,
    COG_OP_PUSH_INT16_REP  = 0x27,
    COG_OP_PUSH_4_S8       = 0x28,
    COG_OP_PUSH_4_SYM      = 0x29,
    COG_OP_PUSH_SYM_INT16  = 0x2A,
    COG_OP_PUSH_2_SYM      = 0x2B,
    COG_OP_PUSH_3_SYM      = 0x2C,
    COG_OP_PUSH_VEC_ZERO   = 0x2D,
    COG_OP_PUSH_VEC_ONE    = 0x2E,
    COG_OP_PUSH_2_S8       = 0x2F,
    COG_OP_PUSH_3_S8       = 0x30,
    COG_OP_ASSIGN_INDEXED  = 0x31,
    COG_OP_STORE_REG       = 0x32,
    COG_OP_LOAD_REG        = 0x33,
    COG_OP_DEC_VAR         = 0x34
} CogOpcode;

static const uint8_t kCogRetTypeTable[16] = {
    COG_TYPE_NONE, COG_TYPE_INT, COG_TYPE_FLOAT, COG_TYPE_NONE,
    COG_TYPE_NONE, COG_TYPE_NONE, COG_TYPE_NONE, COG_TYPE_NONE,
    COG_TYPE_NONE, COG_TYPE_NONE, COG_TYPE_NONE, COG_TYPE_VECTOR,
    COG_TYPE_NONE, COG_TYPE_NONE, COG_TYPE_NONE, COG_TYPE_NONE
};

/* Global COG float scratch register bank @ 0x4004A4C0 (16 floats). */
#define COG_GLOBAL_REGS       ((float *)(uintptr_t)0x4004A4C0u)
/* Fallback zero vector @ 0x4004A510 (3 floats, guest 32-bit address). */
#define COG_ZERO_VEC_VA       0x4004A510u
/* Verb table @ 0x4004A820 (404 entries x 12 bytes: u32 sig_hi, u32 sig_lo, u32 fn). */
#define COG_VERB_TABLE_VA     0x4004A820u
#define COG_VERB_COUNT        404u
#define COG_VERB_ENTRY_STRIDE 12u
/* Cleared to 0 after every COG verb call (g_thing_template_cand_count @ 0x400807E2). */
#define COG_CAND_COUNT_VA     0x400807E2u

#define COG_STACK_CAPACITY    16
#define COG_STEP_GUARD_LIMIT  200000u
#define COG_TEMPLATE_ID_TAG   0x80u
#define COG_BOOL_TRUE         0xFFFFFFFFu
#define COG_STRIDE_THING      0x1FCu
#define COG_STRIDE_SECTOR     0x40u
#define COG_STRIDE_SURFACE    0x08u
#define COG_STRIDE_KEYFRAME   0x38u
#define COG_STRIDE_AICLASS    0xD30u

typedef struct CogCallFrame {
    uint8_t bytes[8];
} CogCallFrame;

typedef struct CogVmRec {
    uint8_t      flags0;        /* +0x00 */
    uint8_t      sym_count;     /* +0x01 */
    uint16_t     cog_id;        /* +0x02 */
    uint8_t      state_byte4;   /* +0x04 (saved/restored with exec frame) */
    int8_t       running;       /* +0x05 (1 while active) */
    uint16_t     pc;            /* +0x06 */
    uint8_t      exec_tail[4];  /* +0x08..0x0B (saved/restored with exec frame) */
    uint8_t      pad_0C[4];     /* +0x0C..0x0F */
    int8_t       call_depth;    /* +0x10 */
    int8_t       stack_top;     /* +0x11 */
    uint8_t      pad_12[7];     /* +0x12..0x18 */
    uint8_t      saved_type;    /* +0x19 */
    uint8_t      pad_1A[2];     /* +0x1A..0x1B */
    uint32_t     saved_val;     /* +0x1C */
    uint8_t      pad_20[0x20];  /* +0x20..0x3F */
    CogCallFrame call_stack[4]; /* +0x40..0x5F */
    uint8_t      sym_types[1];  /* +0x60: variable-length symbol type table */
} CogVmRec;

typedef struct CogModelMgr {
    uint8_t  pad_00[0x08];
    uint32_t offs_va;  /* +0x08: u16[] offset table */
    uint32_t base_va;  /* +0x0C: model record base */
} CogModelMgr;

typedef struct CogWorldHeader {
    uint8_t  pad_00[0x08];
    uint32_t surfaces_va;   /* +0x08 */
    uint32_t sectors_va;    /* +0x0C */
    uint32_t keyframes_va;  /* +0x10 */
    uint32_t things_va;     /* +0x14 */
    uint32_t cogs_va;       /* +0x18 */
    uint32_t cog_offs_va;   /* +0x1C */
    uint8_t  pad_20[0x04];
    uint32_t aiclasses_va;  /* +0x24 */
    uint8_t  pad_28[0x18];
    uint16_t surface_cnt;   /* +0x40 */
    uint16_t sector_cnt;    /* +0x42 */
    uint8_t  pad_44[0x04];
    uint16_t model_cnt;     /* +0x48 */
    uint16_t keyframe_cnt;  /* +0x4A */
    uint16_t thing_cnt;     /* +0x4C */
    uint8_t  pad_4E[0x06];
    uint16_t template_cnt;  /* +0x54 */
    uint16_t cog_cnt;       /* +0x56 */
    uint16_t aiclass_cnt;   /* +0x58 */
    uint8_t  pad_5A[0x0E];
    uint32_t model_mgr_va;  /* +0x68 */
} CogWorldHeader;

typedef struct CogVmState {
    CogVmRec *rec;       /* SithCog record base */
    uint32_t *blk_words; /* current 128-byte (32-word) bytecode block */
    uint16_t  pc;        /* word PC */
    int32_t   cur_blk;   /* current block index (pc >> 5), -1 if none */
    uint32_t *s_vals;    /* 16-word value stack (lives on <2GiB thread stack!) */
    uint8_t  *s_types;   /* 16-byte type stack */
    uint32_t *sym_vals;  /* symbol value array inside rec */
    uint8_t  *sym_types; /* symbol type array at rec->sym_types (+0x60) */
} CogVmState;

static inline uint32_t vm_fetch(CogVmState *vm)
{
    int32_t blk = (int32_t)(vm->pc >> 5);
    if (blk != vm->cur_blk) {
        uint16_t cog_id = vm->rec->cog_id;
        if (vm->cur_blk >= 0) {
            tile_refcount_dec((int32_t)cog_id, vm->cur_blk);
        }
        vm->blk_words = (uint32_t *)tile_slot_acquire_refcount((int32_t)cog_id, blk);
        vm->cur_blk = blk;
    }
    uint32_t word = vm->blk_words[vm->pc & 31u];
    vm->pc = (uint16_t)(vm->pc + 1u);
    vm->rec->pc = vm->pc;
    return word;
}

static inline void vm_push_scalar(CogVmState *vm, uint8_t type, uint32_t val)
{
    int8_t sp = vm->rec->stack_top;
    if (sp >= COG_STACK_CAPACITY) {
        return;
    }
    vm->s_types[sp] = type;
    vm->s_vals[sp] = val;
    vm->rec->stack_top = (int8_t)(sp + 1);
}

static inline void vm_push_float(CogVmState *vm, float f)
{
    vm_push_scalar(vm, COG_TYPE_FLOAT, f32_to_u32(f));
}

static inline void vm_push_vec(CogVmState *vm, float x, float y, float z)
{
    int8_t sp = vm->rec->stack_top;
    if (sp >= COG_STACK_CAPACITY) {
        return;
    }
    if (sp + 3 > COG_STACK_CAPACITY) {
        /* Matches cog_param_push.s guard (never overruns 16-slot stack). */
        return;
    }
    vm->s_types[sp + 0] = COG_TYPE_VECTOR;
    vm->s_types[sp + 1] = COG_TYPE_VECTOR;
    vm->s_types[sp + 2] = COG_TYPE_VECTOR;
    vm->s_vals[sp + 0] = f32_to_u32(x);
    vm->s_vals[sp + 1] = f32_to_u32(y);
    vm->s_vals[sp + 2] = f32_to_u32(z);
    vm->rec->stack_top = (int8_t)(sp + 3);
}

static inline void vm_pop_raw(CogVmState *vm, uint8_t *out_type, uint32_t *out_val)
{
    int8_t sp = vm->rec->stack_top;
    if (sp <= 0) {
        *out_type = COG_TYPE_NONE;
        *out_val = 0;
        return;
    }
    sp = (int8_t)(sp - 1);
    uint8_t type = vm->s_types[sp];
    uint32_t val = vm->s_vals[sp];
    if (type == COG_TYPE_VECTOR) {
        if (sp >= 2) {
            sp = (int8_t)(sp - 2);
            /* Return 32-bit guest pointer to the 3 floats on our <2GiB stack! */
            val = (uint32_t)(uintptr_t)&vm->s_vals[sp];
        } else {
            sp = 0;
            val = COG_ZERO_VEC_VA;
        }
    }
    vm->rec->stack_top = sp;
    *out_type = type;
    *out_val = val;
}

/* 0x4102ad24: dereference symbol-ref (COG_TYPE_SYMREF) */
static inline void vm_deref_sym(CogVmState *vm, uint8_t *type, uint32_t *val)
{
    if (*type != COG_TYPE_SYMREF) {
        return;
    }
    uint32_t idx = *val;
    uint8_t sym_type = vm->sym_types[idx];
    uint32_t sym_val = vm->sym_vals[idx];
    *type = sym_type;
    if (sym_type == COG_TYPE_STRING || sym_type == COG_TYPE_VECTOR) {
        *val = (uint32_t)(uintptr_t)&vm->sym_vals[idx];
    } else {
        *val = sym_val;
    }
}

/* 0x4102a8e8: pop int */
static int32_t vm_pop_int(CogVmState *vm)
{
    uint8_t type;
    uint32_t val;
    vm_pop_raw(vm, &type, &val);
    vm_deref_sym(vm, &type, &val);
    if (type == COG_TYPE_INT) {
        return (int32_t)val;
    }
    if (type == COG_TYPE_FLOAT) {
        return (int32_t)u32_to_f32(val);
    }
    return -1;
}

/* 0x4102a928: pop float */
static float vm_pop_float(CogVmState *vm)
{
    uint8_t type;
    uint32_t val;
    vm_pop_raw(vm, &type, &val);
    vm_deref_sym(vm, &type, &val);
    if (type == COG_TYPE_FLOAT) {
        return u32_to_f32(val);
    }
    if (type == COG_TYPE_INT) {
        return (float)(int32_t)val;
    }
    return 0.0f;
}

/* 0x4102a974: pop string ptr */
static uint32_t vm_pop_str(CogVmState *vm)
{
    uint8_t type;
    uint32_t val;
    vm_pop_raw(vm, &type, &val);
    vm_deref_sym(vm, &type, &val);
    return (type == COG_TYPE_STRING) ? val : 0u;
}

/* 0x4102a9a4: pop vector ptr */
static uint32_t vm_pop_vec(CogVmState *vm)
{
    uint8_t type;
    uint32_t val;
    vm_pop_raw(vm, &type, &val);
    vm_deref_sym(vm, &type, &val);
    return (type == COG_TYPE_VECTOR) ? val : COG_ZERO_VEC_VA;
}

/* 0x4102a9d8: pop raw symref */
static uint32_t vm_pop_symref(CogVmState *vm)
{
    uint8_t type;
    uint32_t val;
    vm_pop_raw(vm, &type, &val);
    return (type == COG_TYPE_SYMREF) ? val : 0u;
}

/* 0x4102aa00..0x4102ad1c: world handle resolvers */
static uint32_t vm_pop_arg_by_nibble(CogVmState *vm, uint32_t nib)
{
    const CogWorldHeader *world = (const CogWorldHeader *)(uintptr_t)world_ptr;
    switch ((CogArgKind)nib) {
    case COG_ARG_INT:
    case COG_ARG_INT_ALT8:
    case COG_ARG_INT_ALT10:
        return (uint32_t)vm_pop_int(vm);
    case COG_ARG_FLOAT:
        return f32_to_u32(vm_pop_float(vm));
    case COG_ARG_THING:
        {
        int32_t id = vm_pop_int(vm);
        if (((uint32_t)id >> 24) == COG_TEMPLATE_ID_TAG) {
            return (uint32_t)(uintptr_t)alloc_thing_from_world_template_entry(id);
        }
        if (id >= 0 && (uint32_t)id < world->thing_cnt) {
            return world->things_va + (uint32_t)id * COG_STRIDE_THING;
        }
        return 0u;
    }
    case COG_ARG_TEMPLATE:
        {
        int32_t id = vm_pop_int(vm);
        if (id >= 0 && (uint32_t)id < world->template_cnt) {
            return (uint32_t)(uintptr_t)sithTemplate_CacheLoadByIndex(id);
        }
        return 0u;
    }
    case COG_ARG_SECTOR:
        {
        int32_t id = vm_pop_int(vm);
        if (id >= 0 && (uint32_t)id < world->sector_cnt) {
            return world->sectors_va + (uint32_t)id * COG_STRIDE_SECTOR;
        }
        return 0u;
    }
    case COG_ARG_SURFACE:
        {
        int32_t id = vm_pop_int(vm);
        if (id >= 0 && (uint32_t)id < world->surface_cnt) {
            return world->surfaces_va + (uint32_t)id * COG_STRIDE_SURFACE;
        }
        return 0u;
    }
    case COG_ARG_KEYFRAME:
        {
        int32_t id = vm_pop_int(vm);
        if (id >= 0 && (uint32_t)id < world->keyframe_cnt) {
            return world->keyframes_va + (uint32_t)id * COG_STRIDE_KEYFRAME;
        }
        return 0u;
    }
    case COG_ARG_COG:
        {
        int32_t id = vm_pop_int(vm);
        if (id >= 0 && (uint32_t)id < world->cog_cnt) {
            const uint16_t *offs = (const uint16_t *)(uintptr_t)world->cog_offs_va;
            return world->cogs_va + offs[id];
        }
        return 0u;
    }
    case COG_ARG_VECTOR:
        return vm_pop_vec(vm);
    case COG_ARG_MODEL:
        {
        int32_t id = vm_pop_int(vm);
        if (id >= 0 && (uint32_t)id < world->model_cnt) {
            const CogModelMgr *mgr = (const CogModelMgr *)(uintptr_t)world->model_mgr_va;
            const uint16_t *offs = (const uint16_t *)(uintptr_t)mgr->offs_va;
            return mgr->base_va + offs[id];
        }
        return 0u;
    }
    case COG_ARG_AICLASS:
        {
        int32_t id = vm_pop_int(vm);
        if (id >= 0 && (uint32_t)id < world->aiclass_cnt) {
            return world->aiclasses_va + (uint32_t)id * COG_STRIDE_AICLASS;
        }
        return 0u;
    }
    case COG_ARG_STRING:
        return vm_pop_str(vm);
    default:
        return 0u;
    }
}

/* Shared helper for COG_OP_ASSIGN and COG_OP_ASSIGN_INDEXED */
static inline void vm_assign_sym(CogVmState *vm, uint32_t sym_idx)
{
    uint8_t old_type = vm->sym_types[sym_idx];
    uint8_t type;
    uint32_t val;
    vm_pop_raw(vm, &type, &val);
    vm_deref_sym(vm, &type, &val);
    if (type != COG_TYPE_VECTOR) {
        vm->sym_types[sym_idx] = type;
        vm->sym_vals[sym_idx] = val;
    } else if (old_type == COG_TYPE_VECTOR) {
        const uint32_t *src = (const uint32_t *)(uintptr_t)val;
        vm->sym_vals[sym_idx + 0] = src[0];
        vm->sym_vals[sym_idx + 1] = src[1];
        vm->sym_vals[sym_idx + 2] = src[2];
    }
}

/* Reentrant <2GiB guest-VA value stack pool inside committed KUSEG
 * [0x40000000,0x48000000) (0x47F80000..0x47F80400, 16 nested levels x 64 B = 1 KiB).
 * Committed RW on BOTH Linux and Windows (above RCP shadow MMIO 0x43..0x46xxxxxx).
 * Guarantees &vm.s_vals[sp] ALWAYS fits in a 32-bit guest VA even when
 * cog_program_step is invoked from a 64-bit host stack (e.g. FIBERS=0,
 * Win64 main thread, or unit tests). */
#define COG_VM_STACK_POOL_VA   0x47F80000u
#define COG_VM_MAX_NEST_DEPTH  16u
static uint32_t g_cog_vm_nest_depth = 0u;

/* Strong definition overriding weak stub in pc_hle_closure_stubs.c */
void cog_program_step(void *rec_ptr)
{
    if (!rec_ptr) {
        return;
    }

    uint32_t stack_vals_fallback[COG_STACK_CAPACITY];
    uint8_t  stack_types[COG_STACK_CAPACITY];
    uint32_t *stack_vals;
    int used_pool = 0;

    if ((uintptr_t)stack_vals_fallback >= 0x10000ULL &&
        (uintptr_t)stack_vals_fallback < 0xC0000000ULL) {
        /* Already on a <3 GiB fiber stack (0x20000000..0x30000000) or guest window. */
        stack_vals = stack_vals_fallback;
    } else if (g_cog_vm_nest_depth < COG_VM_MAX_NEST_DEPTH) {
        stack_vals = (uint32_t *)(uintptr_t)(COG_VM_STACK_POOL_VA + g_cog_vm_nest_depth * 64u);
        g_cog_vm_nest_depth++;
        used_pool = 1;
    } else {
        stack_vals = stack_vals_fallback;
    }
    memset(stack_vals, 0, COG_STACK_CAPACITY * sizeof(uint32_t));
    memset(stack_types, 0, sizeof(stack_types));

    CogVmRec *rec = (CogVmRec *)rec_ptr;
    uint32_t sym_aligned = ((uint32_t)rec->sym_count + 3u) & ~3u;

    CogVmState vm;
    vm.rec = rec;
    vm.blk_words = NULL;
    vm.pc = rec->pc;
    vm.cur_blk = -1;
    vm.s_vals = stack_vals;
    vm.s_types = stack_types;
    vm.sym_types = rec->sym_types;
    vm.sym_vals = (uint32_t *)(rec->sym_types + sym_aligned);

    /* Restore 1 saved stack item across Sleep/yield (cog_program_step.s:28-33) */
    if (rec->stack_top == 1) {
        uint8_t saved_t = rec->saved_type;
        uint32_t saved_v = rec->saved_val;
        rec->stack_top = 0;
        vm_push_scalar(&vm, saved_t, saved_v);
    }

    uint32_t step_guard = 0;
    while (rec->running == 1) {
        if (++step_guard > COG_STEP_GUARD_LIMIT) {
            fprintf(stderr, "[cog-vm] runaway script cog_id=%u pc=%u; breaking\n",
                    (unsigned)rec->cog_id, (unsigned)vm.pc);
            rec->running = 0;
            break;
        }
        uint32_t w = vm_fetch(&vm);
        CogOpcode op = (CogOpcode)(w & 0x3Fu);

        switch (op) {
        case COG_OP_NOP:
        case COG_OP_NOP_03:
        case COG_OP_NOP_19:
            break;

        case COG_OP_PUSH_INTS:
            {
            uint32_t cnt = w >> 16;
            for (;;) {
                uint32_t imm = vm_fetch(&vm);
                vm_push_scalar(&vm, COG_TYPE_INT, imm);
                if (cnt == 0) {
                    break;
                }
                cnt--;
            }
            break;
        }

        case COG_OP_PUSH_FLOATS:
            {
            uint32_t cnt = w >> 16;
            for (;;) {
                uint32_t imm = vm_fetch(&vm);
                vm_push_scalar(&vm, COG_TYPE_FLOAT, imm);
                if (cnt == 0) {
                    break;
                }
                cnt--;
            }
            break;
        }

        case COG_OP_ARRAY_INDEX:
            {
            int32_t idx = vm_pop_int(&vm);
            uint32_t base_sym = vm_pop_symref(&vm);
            if (vm.sym_types[base_sym] == COG_TYPE_VECTOR) {
                idx *= 3;
            }
            vm_push_scalar(&vm, COG_TYPE_SYMREF, base_sym + (uint32_t)idx);
            break;
        }

        case COG_OP_CALL_VERB:
            {
            uint32_t verb_id = w >> 16;
            if (verb_id >= COG_VERB_COUNT) {
                break;
            }
            const uint32_t *entry = (const uint32_t *)(uintptr_t)(COG_VERB_TABLE_VA + verb_id * COG_VERB_ENTRY_STRIDE);
            uint64_t sig = ((uint64_t)entry[0] << 32) | (uint64_t)entry[1];
            uint64_t saved_sig = ((int32_t)(w << 16) < 0) ? 0ULL : sig;

            uint32_t args[COG_STACK_CAPACITY];
            memset(args, 0, sizeof(args));
            uint64_t tmp = sig;
            uint32_t argc = 0;
            while (argc < (uint32_t)COG_STACK_CAPACITY) {
                uint32_t nib = (uint32_t)(tmp & 0xFu);
                if (nib == 0u) {
                    break;
                }
                tmp >>= 4;
                args[argc++] = vm_pop_arg_by_nibble(&vm, nib);
            }

            uint32_t out_u = 0u;
            float out_f = 0.0f;
            cog_dispatch_verb(verb_id, (uint32_t)(uintptr_t)rec, args, &out_u, &out_f);

            *(uint16_t *)(uintptr_t)COG_CAND_COUNT_VA = 0;

            uint8_t ret_t = kCogRetTypeTable[saved_sig >> 60];
            if (ret_t == COG_TYPE_VECTOR) {
                if (out_u != 0u) {
                    const float *vp = (const float *)(uintptr_t)out_u;
                    vm_push_vec(&vm, vp[0], vp[1], vp[2]);
                } else {
                    vm_push_vec(&vm, 0.0f, 0.0f, 0.0f);
                }
            } else if (ret_t == COG_TYPE_FLOAT) {
                vm_push_float(&vm, out_f);
            } else if (ret_t != COG_TYPE_NONE) {
                vm_push_scalar(&vm, ret_t, out_u);
            }
            break;
        }

        case COG_OP_ASSIGN:
            vm_assign_sym(&vm, (w >> 16) & 0xFFu);
            break;

        case COG_OP_PUSH_VEC_IMM:
            {
            float x = u32_to_f32(vm_fetch(&vm));
            float y = u32_to_f32(vm_fetch(&vm));
            float z = u32_to_f32(vm_fetch(&vm));
            vm_push_vec(&vm, x, y, z);
            break;
        }

        case COG_OP_ADD: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_float(&vm, a + b);
            break;
        }
        case COG_OP_SUB: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_float(&vm, a - b);
            break;
        }
        case COG_OP_MUL: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_float(&vm, a * b);
            break;
        }
        case COG_OP_DIV:
            {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_float(&vm, (f32_to_u32(b) != 0u) ? (a / b) : 0.0f);
            break;
        }
        case COG_OP_MOD:
            {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            if (f32_to_u32(b) != 0u) {
                float q = a / b;
                float t = (float)(int32_t)q;
                vm_push_float(&vm, (q - t) * b);
            } else {
                vm_push_float(&vm, 0.0f);
            }
            break;
        }
        case COG_OP_LOGICAL_NOT: {
            int32_t a = vm_pop_int(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (a == 0) ? 1u : 0u);
            break;
        }
        case COG_OP_NEG: {
            float a = vm_pop_float(&vm);
            vm_push_float(&vm, -a);
            break;
        }
        case COG_OP_CMP_GT: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (!(a <= b)) ? COG_BOOL_TRUE : 0u);
            break;
        }
        case COG_OP_CMP_LT: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (a < b) ? COG_BOOL_TRUE : 0u);
            break;
        }
        case COG_OP_CMP_EQ: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (a == b) ? COG_BOOL_TRUE : 0u);
            break;
        }
        case COG_OP_CMP_LE: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (a <= b) ? COG_BOOL_TRUE : 0u);
            break;
        }
        case COG_OP_CMP_GE: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (a >= b) ? COG_BOOL_TRUE : 0u);
            break;
        }
        case COG_OP_LOGICAL_AND: {
            int32_t b = vm_pop_int(&vm);
            int32_t a = vm_pop_int(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (a != 0 && b != 0) ? 1u : 0u);
            break;
        }
        case COG_OP_LOGICAL_OR: {
            int32_t b = vm_pop_int(&vm);
            int32_t a = vm_pop_int(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, ((a | b) != 0) ? 1u : 0u);
            break;
        }
        case COG_OP_CMP_NE: {
            float b = vm_pop_float(&vm);
            float a = vm_pop_float(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (!(a == b)) ? COG_BOOL_TRUE : 0u);
            break;
        }
        case COG_OP_BIT_AND: {
            int32_t b = vm_pop_int(&vm);
            int32_t a = vm_pop_int(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(a & b));
            break;
        }
        case COG_OP_BIT_OR: {
            int32_t b = vm_pop_int(&vm);
            int32_t a = vm_pop_int(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(a | b));
            break;
        }

        case COG_OP_JZ:
            {
            int32_t cond = vm_pop_int(&vm);
            if (cond == 0) {
                vm.pc = (uint16_t)(w >> 16);
            }
            break;
        }
        case COG_OP_JNZ:
            {
            int32_t cond = vm_pop_int(&vm);
            if (cond != 0) {
                vm.pc = (uint16_t)(w >> 16);
            }
            break;
        }
        case COG_OP_JMP:
            vm.pc = (uint16_t)(w >> 16);
            break;

        case COG_OP_RET:
            {
            int8_t depth = rec->call_depth;
            if (depth == 0) {
                rec->running = 0;
            } else {
                depth = (int8_t)(depth - 1);
                rec->call_depth = depth;
                memcpy(&rec->state_byte4, &rec->call_stack[(uint8_t)depth], sizeof(CogCallFrame));
                vm.pc = rec->pc;
            }
            break;
        }

        case COG_OP_CALL:
            {
            rec->pc = vm.pc;
            cog_message_pair_enqueue(rec);
            vm.pc = (uint16_t)(w >> 16);
            break;
        }

        case COG_OP_INC_STACK: {
            vm_push_float(&vm, vm_pop_float(&vm) + 1.0f);
            break;
        }
        case COG_OP_DEC_STACK: {
            vm_push_float(&vm, vm_pop_float(&vm) - 1.0f);
            break;
        }

        case COG_OP_INC_VAR:
        case COG_OP_DEC_VAR:
            {
            int32_t delta = (op == COG_OP_INC_VAR) ? 1 : -1;
            uint32_t idx = (w >> 16) & 0xFFu;
            uint8_t type = vm.sym_types[idx];
            if (type == COG_TYPE_INT) {
                vm.sym_vals[idx] = (uint32_t)((int32_t)vm.sym_vals[idx] + delta);
            } else if (type == COG_TYPE_FLOAT) {
                vm.sym_vals[idx] = f32_to_u32(u32_to_f32(vm.sym_vals[idx]) + (float)delta);
            }
            break;
        }

        case COG_OP_SET_VAR_IMM32:
            {
            uint32_t idx = (w >> 16) & 0xFFu;
            int32_t imm = (int32_t)vm_fetch(&vm);
            uint8_t type = vm.sym_types[idx];
            if (type == COG_TYPE_INT) {
                vm.sym_vals[idx] = (uint32_t)imm;
            } else if (type == COG_TYPE_FLOAT) {
                vm.sym_vals[idx] = f32_to_u32((float)imm);
            }
            break;
        }

        case COG_OP_SET_VAR_IMM8:
            {
            uint32_t idx = (w >> 16) & 0xFFu;
            int32_t imm = (int32_t)(int8_t)((w >> 8) & 0xFFu);
            uint8_t type = vm.sym_types[idx];
            if (type == COG_TYPE_INT) {
                vm.sym_vals[idx] = (uint32_t)imm;
            } else if (type == COG_TYPE_FLOAT) {
                vm.sym_vals[idx] = f32_to_u32((float)imm);
            }
            break;
        }

        case COG_OP_PUSH_INT16:
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int16_t)(w >> 16));
            break;

        case COG_OP_PUSH_SYM:
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w >> 16) & 0xFFu);
            break;

        case COG_OP_PUSH_BIT:
            vm_push_scalar(&vm, COG_TYPE_INT, 1u << ((w >> 16) & 0x1Fu));
            break;

        case COG_OP_PUSH_INT16_REP:
            {
            int32_t cnt = (int32_t)(int8_t)((w >> 8) & 0xFFu);
            uint32_t val = (uint32_t)(int32_t)(int16_t)(w >> 16);
            do {
                vm_push_scalar(&vm, COG_TYPE_INT, val);
                cnt--;
            } while (cnt != 0);
            break;
        }

        case COG_OP_PUSH_4_S8:
            {
            uint32_t w2 = vm_fetch(&vm);
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)( w2        & 0xFFu));
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)((w2 >>  8) & 0xFFu));
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)((w2 >> 16) & 0xFFu));
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)((w2 >> 24) & 0xFFu));
            break;
        }

        case COG_OP_PUSH_4_SYM:
            {
            uint32_t w2 = vm_fetch(&vm);
            vm_push_scalar(&vm, COG_TYPE_SYMREF,  w2        & 0xFFu);
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w2 >>  8) & 0xFFu);
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w2 >> 16) & 0xFFu);
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w2 >> 24) & 0xFFu);
            break;
        }

        case COG_OP_PUSH_SYM_INT16:
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w >> 8) & 0xFFu);
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int16_t)(w >> 16));
            break;

        case COG_OP_PUSH_2_SYM:
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w >>  8) & 0xFFu);
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w >> 16) & 0xFFu);
            break;

        case COG_OP_PUSH_3_SYM:
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w >>  8) & 0xFFu);
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w >> 16) & 0xFFu);
            vm_push_scalar(&vm, COG_TYPE_SYMREF, (w >> 24) & 0xFFu);
            break;

        case COG_OP_PUSH_VEC_ZERO:
            vm_push_vec(&vm, 0.0f, 0.0f, 0.0f);
            break;

        case COG_OP_PUSH_VEC_ONE:
            vm_push_vec(&vm, 1.0f, 1.0f, 1.0f);
            break;

        case COG_OP_PUSH_2_S8:
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)((w >>  8) & 0xFFu));
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)((w >> 16) & 0xFFu));
            break;

        case COG_OP_PUSH_3_S8:
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)((w >>  8) & 0xFFu));
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)((w >> 16) & 0xFFu));
            vm_push_scalar(&vm, COG_TYPE_INT, (uint32_t)(int32_t)(int8_t)((w >> 24) & 0xFFu));
            break;

        case COG_OP_ASSIGN_INDEXED:
            {
            uint8_t val_t;
            uint32_t val_v;
            vm_pop_raw(&vm, &val_t, &val_v);
            uint32_t sym_idx = vm_pop_symref(&vm);
            if (val_t == COG_TYPE_VECTOR) {
                const float *vp = (const float *)(uintptr_t)val_v;
                vm_push_vec(&vm, vp[0], vp[1], vp[2]);
            } else {
                vm_push_scalar(&vm, val_t, val_v);
            }
            vm_assign_sym(&vm, sym_idx & 0xFFu);
            break;
        }

        case COG_OP_STORE_REG:
            {
            float f = vm_pop_float(&vm);
            COG_GLOBAL_REGS[(w >> 8) & 0xFu] = f;
            break;
        }

        case COG_OP_LOAD_REG:
            vm_push_float(&vm, COG_GLOBAL_REGS[(w >> 8) & 0xFu]);
            break;

        default:
            break;
        }
    }

    if (vm.cur_blk >= 0) {
        tile_refcount_dec((int32_t)rec->cog_id, vm.cur_blk);
    }

    /* Save 1 remaining stack item across Sleep/yield (cog_program_step.s:59-69) */
    if (rec->stack_top == 1) {
        uint8_t type;
        uint32_t val;
        vm_pop_raw(&vm, &type, &val);
        rec->stack_top = 1;
        rec->saved_type = type;
        rec->saved_val = val;
    }
    if (used_pool) {
        g_cog_vm_nest_depth--;
    }
}
