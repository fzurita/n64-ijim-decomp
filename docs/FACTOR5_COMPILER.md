# Factor 5 Retail Compiler Forensics (`GCC 2.95.1` Win32)

One of the highest-leverage lessons from this decompilation — directly
applicable to other Factor 5 N64 titles (*Rogue Squadron*, *Battle for Naboo*) —
is establishing the **exact retail compiler** before matching at scale.

## The Three Retail Compilers in IJIM (USA)

Every single one of the **2,439** C functions in *Indiana Jones and the Infernal
Machine* (USA) compiles byte-identically using just **three** authentic retail
toolchains across **six** build profiles:

| Compiler | Functions | Scope | Profile(s) |
|---|---|---|---|
| **Unmodified FSF GCC 2.95.1** (32-bit Win32 host semantics) | **2,276** | All Factor 5 engine, Sith, RS3D, UI, MusyX, and `libjpeg` code | `gcc2951_w32_o2_r4k_asn64` (`-O2 -mips2 -mcpu=r4000 -mgas -msplit-addresses -mno-abicalls -fno-pic -fstrict-aliasing`) |
| **SGI IDO 5.3** | **130** | Precompiled Nintendo `libultra` library | `ido53_o1_mul` (103), `ido53_o1_m3` (10), `ido53_o2_mul` (13), `ido53_o3_mul` (5) |
| **KMC GCC 2.7.2** | **33** | Precompiled `zlib` and `gsm` audio codecs | `kmc_o3_asn64` (`-O3 -mips2 -funsigned-char`) |

## Why Earlier Waves Appeared to Need Many Compilers

During early matching, running a 64-bit LP64 Linux build of GCC 2.95.2/egcs
produced subtle mismatches on floating-point pools, signed `0x80000000`
arithmetic, and `-0.0f` constants, making it look like different functions used
different compilers. Forensic comparison against authentic 32-bit Win32
`cc1.exe` revealed that **Factor 5 used unmodified FSF GCC 2.95.1 on 32-bit
Windows**, and every apparent divergence came from **four host-porting bugs**
when compiling 1999 GCC 2.95.1 on modern 64-bit Linux (GCC 14):

1. **`HOST_WIDE_INT` width (32-bit vs. 64-bit):**
   On 64-bit Linux, stock GCC 2.95.1 widens `HOST_WIDE_INT` to 64 bits, changing
   RTL `INTVAL` constant folding and shift/mask decisions relative to 32-bit
   Win32. Pinning `HOST_BITS_PER_LONG 64` while keeping `HOST_BITS_PER_WIDE_INT
   32` (`HOST_WIDE_INT int`) restores exact 32-bit RTL semantics.
2. **LP64 `CONST_DOUBLE` extraction & `-0.0f` union shadowing (`gcc/real.h`):**
   Naive LP64 `bcopy` from `CONST_DOUBLE_LOW` reads padding bytes between
   32-bit `HOST_WIDE_INT` slots. Worse, naming the helper union local `u` inside
   the macro shadowed an outer `union real_extract u;` in `varasm.c` / `mips.md`,
   causing GCC 14 to silently fold `-0.0f` / `-0.0` constant pools into `+0.0f`!
   Naming the internal union `_real_extract_u` fixed every `-0.0f` constant pool
   across the entire ROM.
3. **Host GCC 14 UB miscompilation of `gcc/cse.c:5884` (`-fwrapv` required!):**
   1999 `gcc/cse.c:5884` checks `INTVAL(const_arg1) < 0 && -INTVAL(const_arg1) >= 0`.
   Under modern GCC 14 `-O2`, signed overflow is assumed impossible, so GCC 14
   folds `-INT_MIN >= 0` to unconditionally `true`, causing `cc1` to emit `subu`
   instead of `addu` for `0x80000000`! Building `cc1` with **`-fwrapv
   -fno-strict-aliasing`** restores exact 32-bit Win32 `cc1.exe` behavior.
4. **Assembler/wrapper quirks (`decomp/tools/sn64_cc_wrap.py`):**
   - Factor 5 used SN Systems' `asn64` assembler semantics (`cop1` delay NOP
     insertion, `li.s`/`li.d` constant-pool rodata materialization, and
     non-hoisted `divu`/`remu` macro expansion with `break 7,0` for KMC).
   - Once `gcc2951_w32` was properly host-ported, all 2,276 Factor 5 functions
     consolidated cleanly onto **one single GCC 2.95.1 profile**, and all 2,439
     functions compiled 1:1 into **252 unified retail `.o` TUs** with zero
     per-function slicing.

See [`tools/compiler_patches/gcc2951_w32/BUILD.md`](../tools/compiler_patches/gcc2951_w32/BUILD.md) for the exact 7-file, 149-line patch and verification recipe.
