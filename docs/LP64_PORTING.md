# Porting 32-Bit N64 Matched C to 64-Bit Hosts (LP64)

`pc_port/` compiles the **same 252 matched C translation units** that rebuild
the retail N64 ROM directly into native 64-bit x86_64 code. Doing this without
forking the decompilation required solving four structural problems that apply
to any future N64 source-level port.

## 1. Preserving Exact 32-Bit Struct Layouts (`F5_PTR` + Guest VA Mirror)

On N64 MIPS (ILP32), pointers inside structs (`SithThing`, `SithSector`,
`Rs3dWorld`, `OSThread`, etc.) are **4 bytes** and hold guest virtual addresses
in KUSEG (`0x40000000..0x41FFFFFF`) or KSEG0 (`0x80000000..0x807FFFFF`). On
x86_64 (LP64), a raw C pointer field would inflate to **8 bytes**, breaking
every struct offset against ROM data and DMA payloads.

**Solution:**
- Keep pointer fields in guest structs as **`u32`** (never raw host pointers).
- Dereference them through zero-overhead macros in `decomp/include/types.h`
  (`F5_PTR(addr, T)`, `F5_PTR_AT(base, off, T)`, `F5_ADDR(p)`):
  - On N64 MIPS (`!defined(IJIM_PC_PORT)`), `F5_PTR(a, T)` expands to `(T *)(u32)(a)` — **zero codegen change, 100% ROM match**.
  - On LP64 (`IJIM_PC_PORT`), `F5_PTR(a, T)` zero-extends `(uintptr_t)(u32)(a)` directly into a sparse memfd mirrored at `0x40000000`, `0x80000000`, and `0xA0000000` (`pc_port/src/pc_guestmem.c`)!
- **Watch out for signed 32-bit address extension (`movslq`/`cltq`):** Casting
  an `s32` guest address directly to a 64-bit pointer sign-extends `0x80xxxxxx`
  to `0xFFFFFFFF80xxxxxx` and segfaults! Always cast through `(u32)` / `F5_PTR`,
  and audit compiled `.o` files with `objdump -d` when cleaning pointer math.

## 2. GCC 2.95.1 Strict-Aliasing (TBAA) Barriers

Across the 252 matched TUs, ~90 pointer-punned field accesses remain (down from
>870 originally). Empirical per-site testing against GCC 2.95.1 proved why they
cannot be removed without breaking byte-exact ROM matching:

- **~65 TBAA reload / `sw $zero` barriers:** Under `-fstrict-aliasing`, GCC
  2.95.1 treats `*(u32 *)&thing->float_field = 0` or `*(s32 *)&struct->field`
  as a distinct alias class that forces a reload or emits integer `sw $zero`
  instead of floating-point `swc1 $f0` (`mtc1 $zero`).
- **9 packed multi-field `lw`/`lh` loads:** Reading two adjacent `s16` fields
  with one 32-bit load.
- **7 4-byte RGBA color copies** and **9 ABI/union aliasing sites**.
- On `pc_port`, compiling matched TUs with `-fno-strict-aliasing -fwrapv
  -fno-delete-null-pointer-checks` makes all of these completely well-defined on
  modern GCC 14.

## 3. Minimal Compatibility Overlays (`pc_port/src/matched_compat/`)

Only **37 of 252** matched TUs need a compatibility overlay for 64-bit/little-endian
execution (the other **215** compile verbatim from `decomp/src/matching/`).
Every overlay divergence is tagged inline (`[pc_port LP64]`, `[pc_port LE]`,
`[pc_port ABI]`, `[pc_port HLE]`) and falls into four clean classes:
- **Big-endian bitfield/byte-offset reads** (e.g., byte indexing into `u32` flags/colors).
- **Varargs / `s32`-vs-`f32` MIPS ABI promotion quirks** (e.g., `sithPathMove_SkipToFrame` float vs int register passing).
- **64-bit pointer arithmetic where local pointers hold guest addresses**.
- **Null-guard safety / host thread hooks** where N64 hardware tolerated unmapped reads or used MIPS COP0 registers.

## 4. Virtual Tick-Driven Execution (`pc_port`)

`pc_port` runs guest interrupts (VI/AI/SI/PI/SP) on a deterministic virtual
tick clock rather than wall-clock sleeps, achieving **~670× realtime** in stub
mode (140 virtual seconds in 0.21s wall time) and **100% deterministic
bit-identical frame captures** under RT64 offline mode.
