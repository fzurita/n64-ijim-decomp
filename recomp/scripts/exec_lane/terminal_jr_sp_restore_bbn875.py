#!/usr/bin/env python3
"""[bbn875-termjr-sp] terminal-jr $ra frame-restore materializer (babylonFrontierCureBBN875).

DEFECT CLASS (measured root cause of frontier wall t=4,355,879,040,
DENY-WINDOW-UNMODELED width=32@addr32=0x2F000020, docs/babylonFrontierCureBBN875_impl_2026-12-06.md):
when a guest function's declared extent ends AT a `jr $ra` (the classic symbol-split
pattern where a cu17/manual anchor or ovl island clone owns the bytes from pc+4
onward), the pinned emitter truncates the PRIMARY body exactly after the emitted
    // 0xPC: jr          $ra
    return;
pair -- the delay-slot instruction @pc+4 (`addiu $sp,$sp,+K`, the frame restore) is
materialized ONLY inside the continuation clone, which ordinary host-C returns never
execute. Hardware ALWAYS executes the delay slot before fetch transfer, so every
ordinary C return from such a primary body leaks -K off ctx->r29 (caller $sp).
Tonight's instance: link_word_tile_cell_lookup leaked -0x20 per call; three laps of
sithCollision_SearchForSurfaceCollisions's tile loop put the spilled arg1 reload at 0x4104CB08
(`lw $a0,0xF4($sp)`) onto residue cell 0x2F000020 -> DENY window.

RULE (zero hardcoded addresses; ISA truth + ELF bytes gate every patch):
For each RECOMP_FUNC primary body (anchor-family names `(cu17|manual)_anchor_*` are
skipped -- they are continuation fragments whose sp era belongs to their own entry):
  A. collect frame-allocation deltas K from in-body comments `addiu $sp, $sp, -K`;
  B. if any statement `ctx->r29 = ADD32(ctx->r29, (+)?K)` for K in A exists anywhere
     in the body, skip the whole body (epilogue restore already materialized);
     if restores exist but this site is still bare -> REFUSE line (human review), rc=2;
  C. every site whose comment line `// 0xPC: jr          $ra` is IMMEDIATELY followed
     by a lone `return;` line must satisfy, else REFUSE rc=2:
       - guest ELF word @PC decodes exactly as `jr $ra` (0x03E00008);
       - guest ELF word @PC+4 decodes as addiu/ori-space op with rs=rt=$sp and
         0 < imm < 0x8000 (positive stack dealloc);
       - that imm K is an element of A (single-element alloc-minus-restore set);
     then insert immediately above the `return;`:
       /* [bbn875-termjr-sp] ... */  ctx->r29 = ADD32(ctx->r29, 0XK);
ELF base is DERIVED from PT_LOAD headers (p_vaddr-p_offset), never hardcoded; every
site read re-verifies its segment coverage or the stage aborts rc=2.

Idempotence: a site whose preceding line carries `[bbn875-termjr-sp]` counts as
already-injected (NO-OP). --check closes the stage porcelain-style: it recomputes the
census over FINAL text and exits RED(1) on drift/missing injection, GREEN with count
otherwise (--expect N pins it in regen_pipeline.sh). Pure insertion between a comment
line and `return;`: adds zero instruction-comment lines and zero charge calls, so the
ax237 census invariant (charged+dead == insn comments) is untouched. Seat = LAST
corpus-writing stage (after fkJ5 BATCH D): BATCH D's materialized-install replay must
see exactly its historical pre-my-text, and this rule anchors on final adjacency.
"""
import argparse, re, struct, sys, os

JR_RA = 0x03E00008
MARK = "[bbn875-termjr-sp]"
ANCHOR_RE = re.compile(r"^(?:cu17|manual)_anchor_[0-9A-Fa-f]{8}$")
HEAD_RE = re.compile(r"RECOMP_FUNC void (\w+)\(")
JRC_RE = re.compile(r"\s*// 0x([0-9A-F]{8}): jr\s+\$ra\s*$")
ALLOC_C = re.compile(r": addiu\s+\$sp, \$sp, -(0[xX][0-9A-Fa-f]+|\d+)")
REST_S = re.compile(r"ADD32\(ctx->r29, \+?(0[Xx][0-9A-Fa-f]+)\)")


def elf_loads(path):
    b = open(path, "rb").read()
    if b[:4] != b"\x7fELF":
        sys.exit(f"REFUSE {MARK}: guest image not ELF: {path}")
    big = b[5] == 2
    e = ">" if big else "<"
    if b[4] != 1:
        sys.exit(f"REFUSE {MARK}: only ELFCLASS32 supported")
    fmt = e + "HHIIIIIHHHHHHI"
    et, mach, ver, entry, phoff, shoff, flags, ehsize, phentsize, phnum, *rest = \
        struct.unpack_from(fmt, b, 16)
    loads = []
    for i in range(phnum):
        off = phoff + i * phentsize
        p_type, p_offset, p_vaddr, _p_paddr, p_filesz, p_memsz, p_flags, _pa = \
            struct.unpack_from(e + "IIIIIIII", b, off)
        if p_type == 1 and p_filesz:          # PT_LOAD
            loads.append((p_vaddr, p_vaddr + p_filesz, p_offset - p_vaddr, path))
    return b, big, loads


class Reader:
    def __init__(self, elf_path):
        self.b, self.big, self.loads = elf_loads(elf_path)

    def word(self, va):
        for lo, hi, skew, _ in self.loads:
            if lo <= va < hi:
                f = va + skew
                if 0 <= f and f + 4 <= len(self.b):
                    return (struct.unpack_from(">I", self.b, f)[0] if self.big
                            else struct.unpack_from("<I", self.b, f)[0])
        return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("game_c")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--expect", type=int, default=None)
    ap.add_argument("--config", default=None, help="emit TOML carrying elf_path")
    ap.add_argument("--elf", default=None, help="guest ELF override")
    a = ap.parse_args()
    if a.apply == a.check:
        sys.exit(f"REFUSE {MARK}: exactly one of --apply/--check required")

    elf = a.elf
    if not elf:
        cfg = a.config or os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                       "..", "..", "gen", "recomp", "config_used.toml")
        m = re.search(r'^\s*elf_path\s*=\s*"([^"]+)"', open(cfg).read(), re.M)
        if not m:
            sys.exit(f"REFUSE {MARK}: no elf_path in {cfg} and no --elf")
        elf = m.group(1)
    if not os.path.isfile(elf):
        sys.exit(f"REFUSE {MARK}: guest ELF missing: {elf}")
    rd = Reader(elf)

    lines = open(a.game_c, errors="replace").read().split("\n")
    heads = [(i, HEAD_RE.match(l).group(1)) for i, l in enumerate(lines)
             if HEAD_RE.match(l)]
    starts = [h[0] for h in heads]
    import bisect

    def body_end(i):
        j = bisect.bisect_right(starts, i)
        return starts[j] if j < len(starts) else len(lines)

    inserts, already, refuses, noframe = [], [], [], []
    for bi, (s, name) in enumerate(heads):
        if ANCHOR_RE.match(name):
            continue
        e = body_end(s)
        seg = lines[s:e]
        text = "\n".join(seg)
        allocs = set()
        for x in ALLOC_C.findall(text):
            allocs.add(int(x, 16) if x.lower().startswith("0x") else int(x))
        restores = {int(x, 16) for x in REST_S.findall(text)}
        # already-injected sites: [jr-comment][/*MARK*/][stmt][return;] quad
        consumed = set()
        for k in range(len(seg)):
            if MARK not in seg[k]:
                continue
            mj = JRC_RE.match(seg[k - 1]) if k >= 1 else None
            if (not mj or "ADD32(ctx->r29" not in seg[k + 1]
                    or seg[k + 2].strip() != "return;"):
                refuses.append((name, 0, "malformed-mark-quad"))
                continue
            already.append((name, int(mj.group(1), 16)))
            consumed.update(range(k - 1, k + 3))
        bare = []
        for k in range(len(seg) - 1):
            if k in consumed:
                continue
            m = JRC_RE.match(seg[k])
            if not m or seg[k + 1].strip() != "return;":
                continue
            bare.append((k, int(m.group(1), 16)))
        if not bare:
            continue
        diff = allocs - restores
        if not allocs:
            # island/fragment bodies: frame allocated outside this body -> K not
            # derivable in-body; DISCLOSED skip class (counted, printed), never silent.
            noframe += [(name, pc) for _, pc in bare]
            continue
        if restores and not diff:
            # restore exists elsewhere yet a bare site survived -> human review
            refuses += [(name, pc, "restore-present-but-site-bare") for _, pc in bare]
            continue
        if len(diff) != 1:
            refuses += [(name, pc, f"alloc-minus-restore={sorted(hex(v) for v in diff)}")
                        for _, pc in bare]
            continue
        K = next(iter(diff))
        for k, pc in bare:
            w1, w2 = rd.word(pc), rd.word(pc + 4)
            if w1 is None or w2 is None:
                refuses.append((name, pc, "elf-word-unreadable")); continue
            if w1 != JR_RA:
                refuses.append((name, pc, f"word@pc={w1:#010x}!=jr-$ra")); continue
            op = w2 >> 26; rt = (w2 >> 21) & 31; rs = (w2 >> 16) & 31; imm = w2 & 0xFFFF
            if op != 0x09 or rt != 29 or rs != 29 or not (0 < imm < 0x8000):
                refuses.append((name, pc, f"delay-slot {w2:#010x} not addiu $sp,$sp,+K"))
                continue
            if imm != K:
                refuses.append((name, pc, f"delay-imm {imm:#x} != body alloc {K:#x}"))
                continue
            inserts.append((s + k + 1, name, pc, K))

    for nm, pc, why in refuses:
        print(f"{MARK} REFUSE fn={nm} pc=0x{pc:08X}: {why}", file=sys.stderr)
    if refuses:
        sys.exit(2)

    would_apply = len(inserts)
    if a.check:
        n = len(already)
        # [regenNewElf] era-generic expect law: the site class is
        # "extent ends AT jr $ra (delay word outside)". In naming eras
        # whose ELF extents grew by one word over the delay slot, the
        # emitter materializes the restore inline and rule B skips those
        # bodies -- the class is extinct (already==0, would_apply==0),
        # which is GREEN-equivalent to already==expect. Partial states
        # (0 < already < expect, or any would_apply>0) stay RED.
        ok = would_apply == 0 and (a.expect is None or n == a.expect or n == 0)
        print(f"{MARK} CHECK injected={n} missing={would_apply}"
              f" skip-noframe={len(noframe)} expect={a.expect}"
              f" -> {'GREEN' if ok else 'RED'}")
        sys.exit(0 if ok else 1)

    # apply: insert bottom-up so earlier indices stay valid
    for idx, name, pc, K in sorted(inserts, reverse=True):
        comment = ("    /* [bbn875-termjr-sp] guest @0x%08X `jr $ra` delay slot"
                   " (@0x%08X addiu $sp,$sp,%d) executes before fetch transfer;"
                   " primary fragment owns the frame restore. */" % (pc, pc + 4, K))
        stmt = "    ctx->r29 = ADD32(ctx->r29, 0X%X);" % K
        lines[idx:idx] = [comment, stmt]
    open(a.game_c, "w").write("\n".join(lines))
    print(f"{MARK} APPLIED inserted={len(inserts)} already={len(already)}"
          f" skip-noframe={len(noframe)}")
    for nm_, pc_, K_ in [(n, p, K) for _i, n, p, K in sorted(inserts, key=lambda t: t[2])]:
        print(f"  site fn={nm_} jr@0x{pc_:08X} restore=+0x{K_:X}")
    for nm_, pc_ in noframe:
        print(f"  skip-noframe fn={nm_} jr@0x{pc_:08X}")


if __name__ == "__main__":
    main()
