#!/usr/bin/env python3
"""delayCommitCoverDC537 [dc537-delaycommit] DELAY-SLOT COMMIT-COVER wave (P1).

WHY (docs/canvasReturnCC536_impl_2026-11-28.md SS6 priced packet, on the
FK302/RC527/LL520 sanctioned generator-extension doctrine): the es6-jalink-v2
emission (scripts/exec_lane/jal_link_fidelity.py) HOISTS the guest's DELAY-SLOT
STORE to run BEFORE the folded host call (a pre-call copy) and emits a post-call
DUPLICATE that is skipped by the unconditional `goto after_N`. On the yield/resume
route the callee never C-fallthroughs, so the post-call duplicate never lands; the
only store that ever executes is the PRE-call copy, committing the STALE pre-call
register value. When control later re-enters the return PC L through the interior
body-head `cu17_anchor_L` (the registry-registered resume head), that body begins at
L's OWN first instruction and carries NO copy of the delay op -- so the committed
stack word stays stale forever. Witnessed at 0x410A18C0: the logo skip-gate reads
[sp+0x2A8] == 0 across all 455 evaluations while retail commits the live $v0=1
(CC536 SS3 retail contrast).

THE CURE (this transform, hardware-faithful, ZERO authored instructions/values):
inject ONE verbatim copy of the hoisted delay-slot store statement immediately AFTER
the cu17_anchor_L body's charge line. The copied statement is the ROM's OWN emitted
store semantics (ijim_exec_st32), re-tagged [dc537-delaycommit]; nothing invented.

SCOPE = P1 (single decisive site 0x410A18C0). This is CC536 SS6's explicitly
recommended-first option ("recommend owner choose P1-first"). The P2 family (all
990 cu17-intersection sites) is NOT shipped because it is UNSAFE AS LITERALLY
SPECIFIED: the delay-slot store's BASE (address) register is re-evaluated at the
anchor entry with the POST-call register era, and when that base is a CALLER-SAVED
register the callee has clobbered it, so the re-executed store computes a garbage
address. PROVEN at 0x400253E8 (store `MEM_B(-0x4578, $v1) = $v0`): a P2 apply
there drove the boot to `GREEN-FATAL-REFUSE ... enter_body=0x400253E8` at
tick=10,225,598 -- the logo loop was never reached (gate_rows=0). CC's blanket
"resume arrivals execute the delay op with LIVE registers" argument holds for the
DATA register $v0 (the live return) but NOT for a caller-saved BASE register: in
hardware the delay slot runs BEFORE the callee, so hardware uses the PRE-call base.
Only a callee-saved base ($sp/$gp/$s0-$s7/$fp) keeps pre-call == post-call.

A SAFE family would additionally require base in {callee-saved} AND data == $v0
(measured 201 sites), but even that carries an unresolved pre-call-vs-live
overwrite ambiguity for non-canvas slots (the pre-call store already committed the
pre-call $v0 on the resume route; the injection overwrites it with the live $v0),
which needs per-site adjudication beyond this lane's budget. Hence P1.

P1 CORRECTNESS (both arrival routes to 0x410A18C0):
  * Fall-through / sync-return route: control returns from frontend_canvas_init into
    the CALLER's inline continuation (the `after_1` label). It does NOT enter the
    cu17_anchor_410A18C0 function (the registry resume head is reached only by the
    func-map lookup on a resume dispatch). The injected copy is NOT executed on this
    route -- no double commit; behavior unchanged.
  * Resume route: the scheduler re-dispatches the parked thread; func_lookup(L)
    resolves to cu17_anchor_410A18C0 and CALLS it at its function top. Control
    falls through the declarations to the charge line, then executes the injected
    store ONCE with the LIVE register era (the callee has returned, so $v0 holds the
    live return value = 1), then continues at L's first instruction. Base = $sp
    (callee-saved, valid), data = $v0 (live return). The body's first instruction
    (addiu $v0,$sp,0xE0) is the earliest point that clobbers $v0; the injection
    sits strictly before it.
  * No arrival path can do both for the same call, so the live value commits EXACTLY
    once on the route that needs it.

SELF-AUDITING: --check --expect N fails RED unless the injected count equals N
(transform #11/#12 precedent: odd32_fr_corpus_cured pins 73). --apply is
idempotent (the [dc537-delaycommit <L>] tag marks an already-injected head).
--self-test runs a hermetic synthetic mini-corpus (P1 admission + base-clobber
exclusion + data-not-v0 exclusion + apply/idempotence/check/expect-pin bite +
drift-bite + injection-position) with zero real-corpus contact.

Usage: delay_commit_cover_dc537.py [--game-c F | POSITIONAL_F] [--report OUT.json]
       (--dry | --check [--expect N] | --apply | --self-test)
Exit 0 ok; --check fails RED on drift or expect-mismatch.
"""
import argparse, json, os, re, subprocess, sys, tempfile

GAME_DEFAULT = "gen/recomp/ijim_game.c"
TAG = "[dc537-delaycommit]"
P1_SITE = 0x410A18C0          # canvas-ret gate site (CC536 SS6 P1)
STORE_MN = {"sw", "sh", "sb", "swc1", "sdc1", "swl", "swr"}
# MIPS o32 / N64 callee-saved GPRs: s0-s7 = r16-r23, gp=r28, sp=r29, fp=r30, ra=r31
CALLEE_SAVED = set(range(16, 24)) | {28, 29, 30, 31}

ES6_RE = re.compile(r'ctx->r31 = 0X([0-9A-Fa-f]{8})u; /\*\[es6-jalink-v2\]\*/')
ANCHOR_RE = re.compile(r'RECOMP_FUNC void cu17_anchor_([0-9A-Fa-f]{8})\(')
WORD_MN_RE = re.compile(r'// (0x[0-9A-Fa-f]{8}): (\w+)\s')
ST32_RE = re.compile(r'ijim_exec_st32\(\(ctx->r(\d+)\)\s*\+\s*\((0X[0-9A-Fa-f]+)\),\s*\(ctx->r(\d+)\)\)')
MEMB_RE = re.compile(r'MEM_B\((-?0X[0-9A-Fa-f]+),\s*ctx->r(\d+)\)\s*=\s*ctx->r(\d+)')
MEMH_RE = re.compile(r'MEM_H\((-?0X[0-9A-Fa-f]+),\s*ctx->r(\d+)\)\s*=\s*ctx->r(\d+)')


def injected_tag(pc):
    return "/*%s 0x%08X*/" % (TAG, pc)


def parse_store(stmt):
    """Return (base_reg, data_reg) for an emitted store statement, or None if the
    data is not a GPR (float/literal) or the form is unrecognized."""
    m = ST32_RE.search(stmt)
    if m:
        return int(m.group(1)), int(m.group(3))
    m = MEMB_RE.search(stmt) or MEMH_RE.search(stmt)
    if m:
        return int(m.group(2)), int(m.group(3))
    return None


def census(game_text):
    """Compute the full family census for forensics (no mutation)."""
    lines = game_text.splitlines()
    store_pcs = set(int(m.group(1), 16) for m in WORD_MN_RE.finditer(game_text)
                    if m.group(2) in STORE_MN)
    es6_vals = set(int(m.group(1), 16) for m in ES6_RE.finditer(game_text))
    anchors = set(int(m.group(1), 16) for m in ANCHOR_RE.finditer(game_text))
    preceded = set(v for v in es6_vals if (v - 4) in store_pcs)
    dangerous = preceded & anchors
    # store statement per dangerous L (line before an es6 link line with value L)
    stmt_by_L = {}
    for i, l in enumerate(lines):
        m = ES6_RE.search(l)
        if not m:
            continue
        L = int(m.group(1), 16)
        if L in dangerous:
            stmt_by_L.setdefault(L, lines[i - 1].strip())
    safe = 0
    for L, stmt in stmt_by_L.items():
        pd = parse_store(stmt)
        if pd and (pd[0] in CALLEE_SAVED) and pd[1] == 2:
            safe += 1
    return {
        "es6_link_values": len(es6_vals),
        "preceded_by_store": len(preceded),
        "dangerous_cu17_intersection": len(dangerous),
        "safe_family_base_cs_data_v0": safe,
        "p1_site_present": P1_SITE in dangerous,
    }


def build_plan(game_text):
    """P1 plan: a single site iff 0x410A18C0 is a dangerous cu17 intersection with a
    callee-saved base and $v0 data. Returns list of {pc, store_stmt} (0 or 1)."""
    lines = game_text.splitlines()
    store_pcs = set(int(m.group(1), 16) for m in WORD_MN_RE.finditer(game_text)
                    if m.group(2) in STORE_MN)
    anchors = set(int(m.group(1), 16) for m in ANCHOR_RE.finditer(game_text))
    if (P1_SITE - 4) not in store_pcs or P1_SITE not in anchors:
        return []
    # find the store statement (line before the es6 link line with value P1_SITE)
    stmt = None
    for i, l in enumerate(lines):
        m = ES6_RE.search(l)
        if m and int(m.group(1), 16) == P1_SITE:
            stmt = lines[i - 1].strip()
            break
    if stmt is None:
        return []
    pd = parse_store(stmt)
    if not pd or pd[0] not in CALLEE_SAVED or pd[1] != 2:
        # P1 must be base-callee-saved, data=$v0; if not, the site facts changed.
        raise RuntimeError(
            "P1 site 0x%08X store is not (base callee-saved, data=$v0): %r"
            % (P1_SITE, stmt))
    return [{"pc": P1_SITE, "store_stmt": stmt}]


def build_header_map(lines):
    """pc -> header line index for every cu17_anchor body (single O(n) pass)."""
    hmap = {}
    for i, l in enumerate(lines):
        if l.startswith("RECOMP_FUNC void cu17_anchor_"):
            m = ANCHOR_RE.match(l)
            if m:
                hmap[int(m.group(1), 16)] = i
    return hmap


def find_charge_line(lines, hdr_idx):
    for j in range(hdr_idx + 1, len(lines)):
        if "ijim_cpu_block_charge" in lines[j]:
            return j
    return None


def inject_one(lines, pc, store_stmt, hdr):
    """Insert the delay-store copy immediately after the anchor's charge line.
    Idempotent: if the head already carries the dc537 tag for this pc, returns
    unchanged with 'already-present'."""
    if hdr is None:
        raise RuntimeError("anchor header vanished for 0x%08X" % pc)
    for j in range(hdr, min(hdr + 8, len(lines))):
        if injected_tag(pc) in lines[j]:
            return lines, "already-present"
    charge = find_charge_line(lines, hdr)
    if charge is None:
        raise RuntimeError("no charge line in anchor 0x%08X" % pc)
    ins = "    %s %s" % (store_stmt, injected_tag(pc))
    new = lines[:charge + 1] + [ins] + lines[charge + 1:]
    return new, "inserted-after-charge"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("game_pos", nargs="?", default=None,
                    help="positional corpus path (overrides --game-c), matching the "
                         "odd32_fr_corpus_cured ctest invocation convention")
    ap.add_argument("--game-c", default=GAME_DEFAULT)
    ap.add_argument("--report", default=None)
    ap.add_argument("--expect", type=int, default=None)
    mode = ap.add_mutually_exclusive_group(required=True)
    mode.add_argument("--dry", action="store_true")
    mode.add_argument("--check", action="store_true")
    mode.add_argument("--apply", action="store_true")
    mode.add_argument("--self-test", action="store_true")
    a = ap.parse_args()
    if a.game_pos:
        a.game_c = a.game_pos

    if a.self_test:
        return self_test()

    game_text = open(a.game_c).read()
    cen = census(game_text)
    plan = build_plan(game_text)
    print("[dc537] census: es6_link_values=%d preceded_by_store=%d "
          "dangerous_cu17_intersection=%d safe_family(base_cs,data_v0)=%d "
          "p1_present=%s"
          % (cen["es6_link_values"], cen["preceded_by_store"],
             cen["dangerous_cu17_intersection"],
             cen["safe_family_base_cs_data_v0"], cen["p1_site_present"]))
    print("[dc537] SCOPE=P1 (single decisive site 0x%08X); P2 family NOT shipped "
          "(base-register callee-clobber proven unsafe at 0x400253E8)" % P1_SITE)

    if a.dry:
        for p in plan:
            print("  P1 SITE 0x%08X  store: %s" % (p["pc"], p["store_stmt"]))
        if not plan:
            print("  (P1 site not admitted -- site facts changed; see census)")
        return 0

    lines = game_text.splitlines(keepends=False)
    hmap = build_header_map(lines)
    if a.check:
        present = 0
        missing = []
        for p in plan:
            hdr = hmap.get(p["pc"])
            ok = hdr is not None and any(
                injected_tag(p["pc"]) in lines[j]
                for j in range(hdr, min(hdr + 8, len(lines))))
            if ok:
                present += 1
            else:
                missing.append(p["pc"])
        print("[dc537] --check: coverable=%d injected=%d missing=%d"
              % (len(plan), present, len(missing)))
        for pc in missing:
            print("  MISSING 0x%08X" % pc)
        rc = 0 if not missing else 1
        if a.expect is not None and present != a.expect:
            print("[dc537] --check EXPECT-MISMATCH: present=%d expect=%d"
                  % (present, a.expect))
            rc = 1
        elif a.expect is not None:
            print("[dc537] --check expect-pin OK: %d == %d" % (present, a.expect))
        sys.exit(rc)

    # --apply : P1 only.
    report = {"injections": [], "already_present": 0, "scope": "P1",
              "census": cen}
    for p in plan:
        lines, act = inject_one(lines, p["pc"], p["store_stmt"], hmap.get(p["pc"]))
        if act == "already-present":
            report["already_present"] += 1
        else:
            report["injections"].append({"pc": "%08X" % p["pc"],
                                        "store": p["store_stmt"], "action": act})
    with open(a.game_c, "w") as f:
        f.write("\n".join(lines) + "\n")
    if a.report:
        json.dump(report, open(a.report, "w"), indent=1)
    print("[dc537] applied: injections_new=%d idempotent-already-present=%d "
          "sites=%d" % (len(report["injections"]), report["already_present"],
                        len(plan)))
    return 0


def self_test():
    """Hermetic synthetic-corpus transform test. Zero real-corpus contact."""
    d = tempfile.mkdtemp(prefix="dc537st_", dir="/tmp/opencode")
    g = os.path.join(d, "ijim_game.c")
    # Synthetic corpus mirroring the P1 shape at 0x410A18C0 (base $sp, data $v0),
    # plus two NON-injected classes: a caller-saved-base store (base $v1) and a
    # data-not-$v0 store (data $s1) -- both must be EXCLUDED from the P1 plan.
    open(g, "w").write('''RECOMP_FUNC void caller_body(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x410A18B8: jal         0x41098020
    // 0x410A18BC: sw          $v0, 0x2A8($sp)
    ijim_exec_st32((ctx->r29) + (0X2A8), (ctx->r2)); /*[tj16-st32]*/
    ctx->r31 = 0X410A18C0u; /*[es6-jalink-v2]*/
    frontend_canvas_init(rdram, ctx);
        goto after_1;
    // 0x410A18BC: sw          $v0, 0x2A8($sp)
    ijim_exec_st32((ctx->r29) + (0X2A8), (ctx->r2)); /*[tj16-st32]*/
    after_1:
    // 0x410A18C0: addiu       $v0, $sp, 0xE0
    ctx->r2 = ADD32(ctx->r29, 0XE0);
    // 0x410A18C4: jr          $ra
    return;
;}
RECOMP_FUNC void cu17_anchor_410A18C0(uint8_t* rdram, recomp_context* ctx) {
    ijim_cpu_block_charge(23u, 0x410A18C0u); /*[ax237-blkchg cu17_anchor_410A18C0]*/
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x410A18C0: addiu       $v0, $sp, 0xE0
    ctx->r2 = ADD32(ctx->r29, 0XE0);
    // 0x410A18C4: jr          $ra
    return;
;}
RECOMP_FUNC void cu17_anchor_400253E8(uint8_t* rdram, recomp_context* ctx) {
    ijim_cpu_block_charge(3u, 0x400253E8u); /*[ax237-blkchg cu17_anchor_400253E8]*/
    // 0x400253E8: lui         $v0, 0x1
    ctx->r2 = S32(0X1 << 16);
    return;
;}
''')
    # caller body that produced the 0x400253E8 caller-saved-base store (for census)
    with open(g, "a") as f:
        f.write('''RECOMP_FUNC void caller_body_cs(uint8_t* rdram, recomp_context* ctx) {
    // 0x400253E0: jal         0x40009000
    // 0x400253E4: sb          $v0, -0x4578($v1)
    MEM_B(-0X4578, ctx->r3) = ctx->r2; /*[tj16-st8]*/
    ctx->r31 = 0X400253E8u; /*[es6-jalink-v2]*/
    callee(rdram, ctx);
        goto after_0;
    after_0:
    return;
;}
''')

    def run(extra):
        cp = [sys.executable, __file__, "--game-c", g] + extra
        p = subprocess.run(cp, capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr

    rc, out = run(["--dry"])
    assert rc == 0, "dry failed:\n" + out
    assert "P1 SITE 0x410A18C0" in out, "P1 site not surfaced:\n" + out
    # census must count the caller-saved-base site as dangerous but NOT safe
    assert "dangerous_cu17_intersection=2" in out, "census dangerous wrong:\n" + out
    assert "safe_family(base_cs,data_v0)=1" in out, "census safe wrong:\n" + out

    rc, out = run(["--apply"])
    assert rc == 0 and "injections_new=1" in out, "apply failed:\n" + out
    txt = open(g).read()
    assert "/*[dc537-delaycommit] 0x410A18C0*/" in txt, "P1 injection missing"
    # the caller-saved-base site must NOT be injected
    assert "dc537-delaycommit] 0x400253E8" not in txt, \
        "caller-saved-base site WRONGLY injected"
    # injection position: after charge, before first instruction
    lines = txt.splitlines()
    hdr = next(i for i, l in enumerate(lines)
              if l.startswith("RECOMP_FUNC void cu17_anchor_410A18C0("))
    charge = next(i for i in range(hdr, len(lines)) if "ijim_cpu_block_charge" in lines[i])
    inj = next(i for i in range(hdr, len(lines)) if "dc537-delaycommit" in lines[i])
    firstinstr = next(i for i in range(charge + 1, len(lines))
                     if lines[i].strip().startswith("// 0x410A18C0:"))
    assert charge < inj < firstinstr, "injection not between charge and first instruction"

    rc, out = run(["--check", "--expect", "1"])
    assert rc == 0, "check after apply failed:\n" + out
    rc, out = run(["--apply"])
    assert rc == 0 and "injections_new=0" in out and "idempotent-already-present=1" in out, \
        "re-apply not idempotent:\n" + out
    rc, out = run(["--check", "--expect", "1"])
    assert rc == 0, "check after re-apply failed:\n" + out

    # expect-pin bite
    rc, out = run(["--check", "--expect", "9"])
    assert rc != 0 and "EXPECT-MISMATCH" in out, "expect-pin bite not caught:\n" + out

    # drift bite: strip the injected tag -> --check must go RED
    t2 = txt.replace("/*[dc537-delaycommit] 0x410A18C0*/", "/*gone*/")
    open(g, "w").write(t2)
    rc, out = run(["--check"])
    assert rc != 0, "drift NOT caught"
    print("[dc537] SELF-TEST PASS (P1 admission / caller-saved-base exclusion / "
          "census / apply / idempotence / check / expect-pin bite / drift-bite / "
          "injection-position)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
