#!/usr/bin/env python3
"""captionSkipCauseCS562 [cs562-backedge] disclosed transform #16:
MISBOUND BACK-EDGE REBIND for the present_mempak_boot_screen extent family.

DEFECT (root cause of the caption-loop 407x acc-pacing divergence;
docs/captionSkipCauseCS562_impl_2026-11-29.md): the second-pass label emitter
recycles the NAME L_41098FE8 onto the FIRST BLOCK of every manual_funcs anchor
whose extract starts ABOVE branch-target 0x41098FE8 (same FI300 label-slot
family; the FI300 emitter repair covers only targets INSIDE the copy).  In the
17 bodies listed in EXPECT (su409_anchor_41098FF0 + sixteen tf411 anchors, all
extracts with vram > 0x41098FE8 inside [0x41098FF0,0x41099304]) the guest
back-edge

    0x410992AC  beq $s7,$zero,L_41098FE8

therefore `goto`s the copy's own head, SILENTLY ELIDING the 21-instruction
caption wait block 0x41098FE8..0x4109903C (jal dc0_retry_wait / ring cursor
zeroer / dl build / jal frame_post_seal_gc) from the loop cycle.

MEASURED EVIDENCE (this lane, era-pinned lineage):
  * OUR SIDE (cs562_regcap1, charge-observer [csCS562] capture):
    LH(0x41099040)=330, BE(0x410992AC)=330 taken-with-$s7==0, WB(0x41098FE8)=2
    -- the loop cycles 328x INSIDE tf411_anchor_41099040 without the wait
    block; acc cell 0x8004D068 races ~407 acc-steps/VI-field.
  * RETAIL GROUND TRUTH (Ares cs562_retail1, epoch pins reproduce:
    boot Count 18,253,993 / osContInit 19,742,103): caption loop runs ~330
    iterations and the wait block executes on 328 VI-FIELDS; every back-edge
    register row shows $s7==0 (282/282); median back-edge Count delta 782,181
    ticks ~ 1 field/step.  Registers at the branch are IDENTICAL posture both
    sides -- the divergence is pure corpus control flow, zero game state.
  * ROM/asm byte truth: campaign
    rom_build/asm/nonmatchings/overlay/present_mempak_boot_screen.s
    (0x410992AC branches to 0x41098FE8; no other writer of that edge).

MECHANISM (zero authored data, zero guest pokes): each misbound
    goto L_41098FE8;
becomes the ESTABLISHED cross-extent tail-transfer primitive
    IJIM_TAIL_EDGE_PC(0X41098FE8u);
which hands the successor PC to the tramp driver drain (src/exec_core/
ijim_exec_tramp.c) exactly like the [bm252-seam] bridges.  The successor key
0x41098FE8 is installed by the cp26 layer from gen/recomp/intra_alias.toml as
an INTERIOR alias of present_mempak_boot_screen (14-containment cohort, exact
TAIL-TIE 0x41099304 -> R1/tt88 provenance priority binds the ELF body; word
anchor `// 0x41098FE8:` and label L_41098FE8 exist there genuinely), so the
drain's total set/clear chokepoint arms ijim_resume_target and the containing
body's cp26 prologue routes to the real wait-block head IN THE SAME REGISTER
ERA.  Hardware semantics restored: branch = fetch-stream re-placement at the
true word.  Correctly-bound copies (main elf body, six cu17 anchors, seven
tf411 anchors starting below 0x41098FE8) keep their genuine in-body gotos and
are NOT touched.

SEAT: LAST (after transform #15 delay_commit_cover_dc537 --1check): needs the
FINAL emitted shape (tj16 [es6-jalink-v2] r31 witnesses, ax237 charge lines,
ll520/fkJ2 dispatch prologues all present) for its region census, and touches
only the 17 in-list goto lines.  Fail-closed: the measured misbound-body set
MUST equal EXPECT exactly (label-name != bound block pc, MEASURED from the
label's first following charge/guest-word comment); mixed cured/raw state,
count drift, or census drift abort rc=1.  --check verifies the installed
state (expect N tagged tail edges, zero residual misbound gotos).

Usage: backedge_rebind_cs562.py --apply ijim_game.c
       backedge_rebind_cs562.py --check [--expect 17] ijim_game.c
Exit 0 ok; exit 1 refusal(s).
"""
import re, sys

LABEL = "L_41098FE8"
TARGET = 0x01098FE8            # low28 of guest 0x41098FE8
TAG = "/*[cs562-backedge] misbound-label repair -> cp26 interior alias 0x41098FE8*/"

EXPECT = {  # 17 bodies whose L_41098FE8 label is MEASURED misbound (2026-11-29)
    "su409_anchor_41098FF0",
    "tf411_anchor_41098FF8", "tf411_anchor_41099018", "tf411_anchor_41099028",
    "tf411_anchor_41099030", "tf411_anchor_41099038", "tf411_anchor_41099040",
    "tf411_anchor_41099048", "tf411_anchor_41099050", "tf411_anchor_41099058",
    "tf411_anchor_4109914C", "tf411_anchor_410991CC", "tf411_anchor_41099238",
    "tf411_anchor_41099244", "tf411_anchor_4109925C", "tf411_anchor_41099280",
    "tf411_anchor_4109929C",
}

def regions(lines):
    """[(name, start, end)] body regions by RECOMP_FUNC boundaries."""
    heads = [(i, m.group(1)) for i, l in enumerate(lines)
             if (m := re.match(r"RECOMP_FUNC void ([A-Za-z0-9_]+)\(uint8_t", l))]
    heads.append((len(lines), None))
    return [(n, s, heads[k + 1][0]) for k, (s, n) in enumerate(heads[:-1])]

def misbound_names(lines):
    """Bodies whose LABEL definition binds a block != 0x41098FE8 (measured)."""
    out = {}
    for name, s, e in regions(lines):
        lab = next((k for k in range(s, e) if lines[k].strip() == f"{LABEL}:"), None)
        if lab is None:
            continue
        bound = None
        for k in range(lab + 1, min(lab + 8, e)):
            m = re.search(r"charge\(\d+u, 0x([0-9A-Fa-f]{8})u\)", lines[k])
            if not m:
                m = re.match(r"\s*// (0x[0-9A-Fa-f]{8}):", lines[k])
            if m:
                bound = int(m.group(1), 16) & 0x1FFFFFFF
                break
        if bound is not None and bound != TARGET:
            out[name] = bound
    return out

def main(argv):
    args = list(argv)
    mode = None
    expect = None
    if "--apply" in args:
        mode = "apply"; args.remove("--apply")
    elif "--check" in args:
        mode = "check"; args.remove("--check")
    if "--expect" in args:
        i = args.index("--expect"); expect = int(args[i + 1]); del args[i:i + 2]
    if not mode or len(args) != 1:
        sys.exit(__doc__.split("Usage:")[1])
    path = args[0]
    lines = open(path, errors="replace").read().split("\n")

    # idempotence / mixed-state guard: tags and raw misbound gotos never coexist
    # (STATEMENT shape only: a demand-provenance comment elsewhere may name both
    # tokens on one line — never count comments as installed tags)
    tagged = sum(1 for l in lines
                 if re.match(r"^\s*IJIM_TAIL_EDGE_PC\(0X41098FE8u\);\s*"
                             r"/\*\[cs562-backedge\]", l))
    mis = misbound_names(lines)
    # [regenNewElf] tj16-installed form (see below): counted per EXPECT body.
    tagged_tj16 = 0
    raw_gotos = 0
    for name, s, e in regions(lines):
        if name in EXPECT:
            tagged_tj16 += sum(1 for k in range(s, e)
                               if re.match(r"^\s*IJIM_TAIL_EDGE_PC\(0X41098FE8u\);\s*"
                                            r"/\*\[tj16-tailxfer\]", lines[k]))
            raw_gotos += sum(1 for k in range(s, e)
                             if re.match(rf"^\s*goto {LABEL};\s*$", lines[k]))

    if mode == "check":
        want = expect if expect is not None else len(EXPECT)
        if tagged and tagged_tj16:
            print("[cs562-backedge] CHECK FAIL mixed provenance: cs562-tagged and "
                  "tj16-tagged sites coexist", file=sys.stderr)
            sys.exit(1)
        if raw_gotos != 0 or len(mis) != len(EXPECT) or set(mis) != EXPECT or tagged + tagged_tj16 != want:
            print(f"[cs562-backedge] CHECK FAIL tagged={tagged}/{want} "
                  f"residual_misbound_gotos={raw_gotos} misbound_bodies={len(mis)}",
                  file=sys.stderr)
            sys.exit(1)
        print(f"[cs562-backedge] check OK: {tagged + tagged_tj16} tail edges installed, "
              f"0 residual misbound gotos")
        sys.exit(0)

    # apply: census must match EXPECT exactly (fail LOUD on corpus drift)
    if set(mis) != EXPECT or len(mis) != len(EXPECT):
        print("[cs562-backedge] REFUSE misbound-body census drift:", file=sys.stderr)
        print(f"  measured={len(mis)} expected={len(EXPECT)}", file=sys.stderr)
        for k in sorted(set(mis) ^ EXPECT):
            print(f"  DRIFT  {k} measured_bound={mis.get(k) and hex(mis[k])}",
                  file=sys.stderr)
        sys.exit(1)
    if tagged and tagged_tj16:
        print("[cs562-backedge] REFUSE mixed provenance: cs562-tagged and "
              "tj16-tagged sites coexist", file=sys.stderr)
        sys.exit(1)
    if tagged_tj16 and raw_gotos == 0:
        # [regenNewElf] create-static probe era: tj16 already installed the
        # tail edges (one per EXPECT body, census-verified above). No-op.
        if tagged_tj16 != len(EXPECT):
            print(f"[cs562-backedge] REFUSE incomplete tj16-installed state: "
                  f"{tagged_tj16} != {len(EXPECT)}", file=sys.stderr)
            sys.exit(1)
        print(f"[cs562-backedge] applied: 0 misbound `goto {LABEL};` "
              f"({tagged_tj16} tail edges already installed by tj16 "
              f"create-static path)")
        sys.exit(0)
    if tagged != 0:
        print("[cs562-backedge] REFUSE mixed state: tags already present with "
              "raw gotos still on site", file=sys.stderr)
        sys.exit(1)

    n = 0
    for name, s, e in regions(lines):
        if name not in EXPECT:
            continue
        for k in range(s, e):
            m = re.match(rf"^(\s*)goto {LABEL};\s*$", lines[k])
            if m:
                lines[k] = (f"{m.group(1)}IJIM_TAIL_EDGE_PC(0X41098FE8u); {TAG}")
                n += 1
    if n != raw_gotos:
        print(f"[cs562-backedge] REFUSE rewrite count {n} != measured gotos "
              f"{raw_gotos}", file=sys.stderr)
        sys.exit(1)
    if tagged_tj16 + n != len(EXPECT):
        print(f"[cs562-backedge] REFUSE installed total {tagged_tj16 + n} != "
              f"{len(EXPECT)} (partial-install state)", file=sys.stderr)
        sys.exit(1)
    open(path, "w").write("\n".join(lines))
    print(f"[cs562-backedge] applied: {n} misbound `goto {LABEL};` -> "
          f"IJIM_TAIL_EDGE_PC(0X41098FE8u) across {len(EXPECT)} bodies")

if __name__ == "__main__":
    main(sys.argv[1:])
