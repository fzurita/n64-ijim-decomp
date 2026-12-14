# W51 — gcc-2.95.2 fpfix patch reconstruction: BUILD.md

Reconstructed cleanly from upstream FSF `gcc-core-2.95.2.tar.gz`.

## Source tarball (verified before use)

- `gcc-core-2.95.2.tar.gz` (upstream FSF tarball)
- md5 (measured): `2112ab0eaf621186a6c87a1a8c96c9b6`
- Expected (measured match): `../MD5SUMS.txt`
  line 3 (`2112ab0e… gcc-core-2.95.2.tar.gz`). **MATCH.**
- Extracts to `gcc-2.95.2/` (gcc core only: `gcc/`, `libiberty/`, `include/`, `texinfo/`, …).

## Patch provenance (per hunk)

Documentary source: `docs/cmatch_v27_impl_2026-11-18.md` lines 32–35 (root cause +
fix summary). The original build tree embedded in the shipped binary's `__FILE__`
strings (build-directory paths)
no longer exists on this host (checked 2026-12-11: absent), hence reconstruction.

| # | File (pristine line) | Change | Class |
|---|---|---|---|
| 1 | `gcc/config/i386/xm-i386.h:33` | `#define HOST_BITS_PER_LONG 32` → `64` | **DOCUMENTED-EXACT** — v27 doc §2.1 quotes this exact define/value; pristine site verified. |
| 2a | `gcc/config/mips/mips.c:5412-5413` (`mips_output_double`) | `value_long[0]` → `value_long[0] & 0xffffffffUL`, same for `[1]` | **DOCUMENTED-EXACT** — doc quotes `& 0xffffffffUL` print masks in `mips_output_double`; site is the unique `%08lx` double-print. |
| 2b | `gcc/config/mips/mips.c:5431` (`mips_output_float`) | `value_long` → `value_long & 0xffffffffUL` | **DOCUMENTED-EXACT** — same, float site. |
| 3 | `include/obstack.h:420,428,431,432` | Cast-increment macros rewritten store-then-advance | **RECONSTRUCTED** (documented class, lost spelling) — see below. In-patch comment labels it. |

### Hunk 3 detail (reconstruction)

The v27 doc says only "GCC 14 `obstack.h` compatibility". The exact original
spelling is unrecoverable (build dir gone). The failure class is exact and was
reproduced on first build (attempt a1): GCC 14 rejects the 1999 GNU extension
`*((void **)__o->next_free)++ = datum` with `error: lvalue required as increment
operand` at `include/obstack.h:420` (also 428, and the `_fast` variants 431–432).

Fix applied (semantics-preserving): store through the cast pointer, then advance
`next_free` by the element size in bytes — which is what the cast-increment did
under the old GNU extension:
- `obstack_ptr_grow`: `*((void **)__o->next_free) = datum; __o->next_free += sizeof (void *);`
- `obstack_int_grow`: analogous with `sizeof (int)`.
- `obstack_ptr_grow_fast` / `obstack_int_grow_fast`: statement-expression forms
  with a temp (single evaluation of `h`). **Unused in-tree** (grep over
  `gcc/`+`libiberty/` .c files: 0 call sites) — included only so the header is
  self-consistent; whether the original builder touched these two lines is unknown.

### Recipe-level accommodations (NOT patch hunks; reconstruction-added, labeled)

These are build-invocation choices only; the `.patch` contains none of them.

1. **Explicit `--build/--host=i386-pc-linux-gnu`.** The 2.95.2 `config.guess`
   predates x86_64 and exits 1 with no output on this host (verified:
   `sh config.guess` → rc=1). Passing explicit triplets selects the same host
   config the original used — verified in `build/gcc/Makefile`:
   `build_xm_file= … $(srcdir)/config/i386/xm-i386.h …`, i.e. our patched
   `xm-i386.h` is the one compiled in.
2. **Host `CFLAGS` demotions** (`-std=gnu89 -fcommon` + `-Wno-error=` for
   `implicit-int`, `implicit-function-declaration`, `int-conversion`,
   `return-mismatch`, `incompatible-pointer-types`, `builtin-declaration-mismatch`).
   Without them GCC 14.2 turns configure's own conftest (`main(){return(0);}`)
   into `error: return type defaults to 'int'` → `C compiler cannot create
   executables` (observed, attempt 1).
3. **`make cc1 CFLAGS=…` override** (same flag set + `-g -O2`): `gcc/Makefile`
   hard-sets `CFLAGS = -g`, discarding the configure-time env value. Without
   `-std=gnu89`, GCC 14 default C17 inline semantics emit no external copy of
   the non-static `__inline is_reserved_word` (`gcc/c-gperf.h:179`) →
   `undefined reference to 'is_reserved_word'` at link (observed, attempt a3).
   `-fcommon` covers GCC≥10 `-fno-common` against 1999 tentative definitions.
4. **Build `libiberty` before `cc1`**: `make cc1` inside `build/gcc/` alone
   fails the link with `cannot find ../libiberty/libiberty.a` (observed, a2).
5. **Parallelism `-j4`** per campaign memory law.

No other source edits were needed. `diff -rq` pristine-vs-work shows exactly
the 3 patched files (no generated files leaked into the source tree; the build
is out-of-tree VPATH).

## Exact recipe (validation-proven verbatim, 2026-12-11)

```sh
mkdir validate && cd validate
tar xzf /path/to/gcc-core-2.95.2.tar.gz
patch -p1 < ../gcc-2.95.2-fpfix.patch        # run from dir CONTAINING gcc-2.95.2/
mkdir build && cd build
export CFLAGS="-std=gnu89 -fcommon -Wno-error=implicit-int -Wno-error=implicit-function-declaration -Wno-error=int-conversion -Wno-error=return-mismatch -Wno-error=incompatible-pointer-types -Wno-error=builtin-declaration-mismatch"
../gcc-2.95.2/configure --target=mips-elf --build=i386-pc-linux-gnu \
    --host=i386-pc-linux-gnu --enable-languages=c --disable-nls
make -C libiberty -j4
make -C gcc cc1 -j4 CFLAGS="-g -O2 -std=gnu89 -fcommon -Wno-error=implicit-int -Wno-error=implicit-function-declaration -Wno-error=int-conversion -Wno-error=return-mismatch -Wno-error=incompatible-pointer-types -Wno-error=builtin-declaration-mismatch"
# product: build/gcc/cc1 ; version probe: echo 'int x;' | ./cc1 -quiet -version -o /dev/null -
```

Host compiler: GCC 14.2.0 (Debian 14.2.0-19) — the same version the shipped
fpfix cc1 reports (`compiled by GNU C version 14.2.0`), consistent with a
same-host reconstruction. Target config: `mips-elf` via `gcc/config/mips/elf.h`
(tm.h); configure banner: `Links are now set up to build a cross-compiler for
mips-mips-elf from i386-pc-linux-gnu.`

Invocation shape used for tests mirrors `rom_build/tools/sn64_cc_wrap.py:1302`:
`cc1 -quiet -G 0 <profile cc_flags> in.i -o out.s` (here fed plain `.c`, no
includes needed), profile flags `-O2 -mips2 -mcpu=r4000 -mgas
-msplit-addresses -mno-abicalls -fno-pic -fstrict-aliasing`.

## Build-attempt history (honest log)

- a1: link-stage compile error only in obstack.h cast-increment (4 macros) →
  reconstructed hunk 3.
- a2: all objects compile; link fails `../libiberty/libiberty.a` missing →
  recipe step 4.
- a3: link fails `undefined reference to is_reserved_word` (C17 inline) →
  recipe step 3 (`-std=gnu89` via make override).
- a4: **rc=0**, cc1 built. Fresh-extract validation rebuild (validate/): **rc=0**
  at every step. See `build_log_tail.txt`.

One host-build caveat seen in a4's log: GCC 14 emits
`-Waggressive-loop-optimizations` (UB note) for 1999 `reload1.c` code when
building cc1 itself. This is a builder-side caveat on the reconstructed binary;
the behavioural battery below (byte-identical to shipped across three flag
sets) is the witness available. The original builder's exact optimization
flags are unknown.

## Behavioural validation (vs shipped fpfix cc1, md5 c28ee742…)

Test inputs in `test/` (`fp.c`, `fp2.c`):

- `fp.c`: `1.059463143f`, `4294967296.0`, `1.5f`, `1.5` return functions →
  clean `li.s $f0,1.05946314334869384766e0`, `li.d $f0,4.29496729600000000000e9`, …
- `fp2.c`: global/struct FP initializers forcing `.word` pool emission through
  `mips_output_float/double` (`0x41f00000`, `0x3ff80000`, `0x3f879c7d`, … —
  exactly 8 hex digits, no 64-bit garbage) plus static `li.s/li.d` pi cases.

Results: reconstructed cc1 output **byte-identical** to shipped fpfix cc1 on
both files, at `-O2 -mcpu=r4000` and at `-O0` / `-O2 -mgas` (no-r4000) variants.
Stock (non-fpfix) control on the same input: corrupt `$LCn` pools
(`0x00000000`, garbage `1.326e-314` comment) — the pre-fix species.
`-version` output identical modulo builder path (target string `mips-elf`,
compiler `2.95.2 19991024 (release)`, host GCC 14.2.0).

Binaries are NOT byte-identical (expected: different build paths/`__FILE__`
strings and builder flags): reconstructed validate cc1 md5 `2d9a2056…`,
first-build cc1 md5 `4a0715a0…`, shipped fpfix cc1 md5 `c28ee742…`
(per `compiler_patches/MD5SUMS.txt`). Fidelity claim is behavioural + source,
not binary identity.
