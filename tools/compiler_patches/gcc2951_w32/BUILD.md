# gcc-2.95.1-w32 host-port patch: BUILD.md

This patch builds **unmodified FSF GCC 2.95.1** (`mips-elf` target) as a native
Linux x86_64 host binary (`$TOOLCHAIN_DIR/gcc2951_w32/cc1`) whose
generated MIPS assembly is **100% byte-identical** to the original 32-bit Win32
`cc1.exe` used by Factor 5 for *Indiana Jones and the Infernal Machine* (N64).

Every hunk in `gcc-2.95.1-w32.patch` is strictly an x86_64 / modern-GCC
host-porting fix; **zero** semantic compiler changes are made to GCC 2.95.1's
code generation.

## Source tarball (verified before use)

- Pristine FSF tarball: `gcc-core-2.95.1.tar.gz`
- Expected MD5: `0d07c1f539061bd2d63e748dbf74c119` (recorded in `../MD5SUMS.txt`)
- Extracts to `gcc-2.95.1/`

## Patch summary (7 files, 149 lines — pure host porting)

| # | File | Purpose |
|---|---|---|
| 1 | `gcc/config/i386/xm-i386.h` | Set `HOST_BITS_PER_LONG 64` for LP64 host, while pinning `HOST_BITS_PER_WIDE_INT 32` and `HOST_WIDE_INT int` so RTL `INTVAL` / constant folding match 32-bit Win32 `cc1.exe` bit-for-bit. |
| 2 | `gcc/real.h` | Replace raw 8-byte `bcopy` from `CONST_DOUBLE_LOW` (which overflows into pointer padding on LP64 when `HOST_WIDE_INT` is 32-bit) with explicit `CONST_DOUBLE_LOW` / `CONST_DOUBLE_HIGH` extraction. Crucially names the internal union local `_real_extract_u` (not `u`) so it never shadows an outer `union real_extract u;` in `varasm.c` or `mips.md` (which previously caused GCC 14 to miscompile `-0.0f` / `-0.0` constant pools into `+0.0f` / `+0.0`). |
| 3 | `gcc/emit-rtl.c` | Store `CONST_DOUBLE_LOW` / `CONST_DOUBLE_HIGH` explicitly when `sizeof u == 2 * sizeof(HOST_WIDE_INT)` instead of `bcopy` across LP64 `rtx` slots. |
| 4 | `gcc/varasm.c` | Use `REAL_VALUE_FROM_CONST_DOUBLE` in `decode_rtx_const` and `output_constant_pool` instead of raw `bcopy` from `CONST_DOUBLE_LOW`. |
| 5 | `gcc/config/mips/mips.c` | Mask `value_long` print values with `& 0xffffffffUL` in `mips_output_double` and `mips_output_float` so LP64 sign extension does not print 16-hex-digit `.word` constants. |
| 6 | `gcc/config/mips/mips.md` | Use `REAL_VALUE_FROM_CONST_DOUBLE` in `consttable_sf` and `consttable_df` instead of raw `bcopy`. |
| 7 | `include/obstack.h` | Rewrite legacy GNU cast-as-lvalue increment macros (`obstack_ptr_grow`, `obstack_int_grow`, `_fast` variants) as store-then-advance for GCC 14 compatibility. |

## Critical host `CFLAGS` requirement (`-fwrapv -fno-strict-aliasing`)

Building 1999 GCC 2.95.1 with modern GCC (e.g. GCC 14 `-O2`) **requires
`-fwrapv -fno-strict-aliasing`** in host `CFLAGS`:

- Without `-fwrapv`, GCC 14 assumes signed integer overflow is undefined
  behavior in `gcc/cse.c:5884`:
  ```c
  else if (code == PLUS && GET_CODE (const_arg1) == CONST_INT
           && INTVAL (const_arg1) < 0 && - INTVAL (const_arg1) >= 0)
  ```
  and folds `-INTVAL(const_arg1) >= 0` to unconditionally `true` when
  `INTVAL(const_arg1) < 0`. On `0x80000000` (`INT_MIN`), `-INT_MIN` wraps to
  `-2147483648 < 0` in 32-bit two's complement, so real 32-bit GCC 2.95.1
  leaves `PLUS(x, 0x80000000)` as `addu`, whereas an un-wrapped GCC-14 host
  build rewrites it to `MINUS(x, -0x80000000)` (`subu`). GCC 2.95.2 later added
  an explicit comment at this exact line warning about aggressive host
  optimizers miscompiling it.
- `-fno-strict-aliasing` prevents GCC 14 from miscompiling 1999 RTL/tree
  type-punning inside `cc1`.

## Exact build recipe (verified on Debian GCC 14.2.0, x86_64)

```bash
mkdir -p work build
tar -xzf gcc-core-2.95.1.tar.gz -C work
patch -d work -p1 < gcc-2.95.1-w32.patch

export CFLAGS="-std=gnu89 -fcommon -fwrapv -fno-strict-aliasing \
  -Wno-error=implicit-int -Wno-error=implicit-function-declaration \
  -Wno-error=int-conversion -Wno-error=return-mismatch \
  -Wno-error=incompatible-pointer-types -Wno-error=builtin-declaration-mismatch"

cd build
../work/gcc-2.95.1/configure \
  --target=mips-elf \
  --build=i386-pc-linux-gnu \
  --host=i386-pc-linux-gnu \
  --enable-languages=c \
  --disable-nls

make -C libiberty -j3
make -C gcc cc1 -j3 "CFLAGS=-g -O2 $CFLAGS"
```

Install `build/gcc/cc1` to `$TOOLCHAIN_DIR/gcc2951_w32/cc1` (or run `tools/setup_toolchain.sh`).

## Verification

1. **Bit-identity against real 32-bit Win32 `cc1.exe`:** Tested on `-0.0f`,
   `-0.0`, `+0.0f`, `0x80000000` add/sub, and general float constant pools
   across `-O0`, `-O1`, and `-O2` — emitted `.s` is **byte-identical** to
   32-bit Win32 MinGW `cc1.exe` (`4bb3f5ff89208629183a83b7d3639c26`).
2. **Full ROM build verification:** All **2,276 / 2,276** Factor 5 functions
   in *Indiana Jones and the Infernal Machine (USA)* compile with this `cc1`
   (alongside 130 Nintendo `libultra` functions on IDO 5.3 and 33 `zlib`/`gsm`
   functions on KMC) and link to the exact 33,554,432-byte retail ROM
   (`md5 70de1eab508596b6bbefd168b5d07194`, 0 differing bytes).
