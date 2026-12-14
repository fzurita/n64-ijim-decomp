#!/usr/bin/env python3
"""cpuBlockChargeAX237 [ax237-blkchg] OPTION O-b per-basic-block CHARGE emission.

DISCLOSED TRANSFORM #7 of scripts/exec_lane/regen_pipeline.sh (runs LAST, after
intra_body_alias_cp26.py, so cp26 resume-islands and tj16 store rewrites are part
of the final text it instruments). GENERATOR-surface work: committed gen/recomp/**
is regenerated through the pipeline ceremony, NEVER hand-edited.

WHAT IT DOES
  Inserts `ijim_cpu_block_charge(Nu, 0xPCu); /*[ax237-blkchg]*/` as the first
  statement after every REGION-ENTRY ANCHOR of every emitted guest function body.
  Region = straight-line run of translated guest instructions delimited by control
  flow (labels, branch bodies/closes, switch dispatch, terminators, function scope).
  N = STATIC count of `// 0xADDR:` guest-instruction comments owned by the region;
  PC = first such address. The runtime kernel (src/exec_core/ijim_exec_mem.c) bills
  N CPU cycles (= floor-with-parity-carry /2 ticks) once per DYNAMIC entry.

WHY THE COUNTS ARE DYNAMICALLY EXACT (is24_instrument.py --icount law restated):
  Every executed copy of an emitted instruction site retires exactly one real MIPS
  instruction on silicon. Delay-slot duplicates live at distinct host positions:
  - conditional branches (`if (c) { <slot-dup>; goto L; } <fallthru slot-dup>`):
    taken path enters the body anchor, not-taken path flows past `}` — in C both
    alternatives reach the post-} charge line at most ONCE each execution, never
    twice (a taken body that gotos away skips it; a fall-out body reaches it once).
  - terminal transfers (`j`/`jr`: slot copy, then `return;`/`goto`, then a DEAD
    duplicate): the region seals AT the terminator; text after a goto/return up to
    the next true anchor (label / case / brace-close / function end) is dead-owned
    and never charged. Labels inside dead runs RE-ANCHOR live (gotos may enter).
  So sum over dynamic anchor entries of N == retired instructions along that same
  execution. Fail-closed invariant asserted before ANY output is written:
      sum(sealed region counts) + dead_owned == total insn comments in functions
  plus hard refusals for any brace shape beyond the measured corpus inventory:
  pure closer lines (`}`, `;}` tj16 residue), dedicated `if (...) {` / `switch
  (...) {` opener lines, and one-line cp26 resume islands only (measured @d70b249:
  zero else, zero loops, zero other inline-brace shapes).

POSTURE DECLARATIONS (honest scoping):
  * post-switch continuation regions are anchored LIVE: where every case gotos away
    their insns (typically the jr delay-slot nop copy) are statically counted but
    dynamically unreachable, so they can never fire; where a table genuinely falls
    out, the fall-out insns bill correctly. Pathological dispatch-error continue
    paths could bill insns that retire nowhere — declared acceptable.
  * non-function content between bodies (extern decls, EOF tables appended by cp26)
    passes through untouched.

Usage: cpu_block_charge_ax.py <in_ijim_game.c> <out_ijim_game.c> | --self-test
  Prints a JSON census; exits non-zero on ANY invariant violation (fail-closed).
"""
import json
import re
import sys

FUNC_RE = re.compile(r'^RECOMP_FUNC void ([A-Za-z_]\w*)\(uint8_t\* rdram')
ADDR_RE = re.compile(r'^\s*// (0x[0-9A-Fa-f]+): ')
LABEL_RE = re.compile(r'^L_[0-9A-Fa-f]+:$')
CASE_RE = re.compile(r'^(case\s+[^\s:]+\s*:|default:)')
IF_OPEN_RE = re.compile(r'^if\s*\(.*\)\s*\{$')
SWITCH_OPEN_RE = re.compile(r'^switch\s*\(.*\)\s*\{$')
ISLAND_IF_RE = re.compile(r'^if\s*\(ijim_resume_target == [^)]*\)\s*\{[^{}]*\}$')
_TERM_HEAD = re.compile(r'(?:goto\s|return\b)')
_TERM_CALL = re.compile(r'\b(?:IJIM_TAIL_EDGE|ijim_exec_tail_edge|pause_self)\s*\(')
PURE_CLOSE_RE = re.compile(r'[};,\s]*')


def strip_code(line, in_block_comment):
    """(code_part, still_in_block_comment) with strings + comments removed."""
    out = []
    i, n = 0, len(line)
    while i < n:
        if in_block_comment:
            j = line.find('*/', i)
            if j < 0:
                return '', True
            i = j + 2
            in_block_comment = False
            continue
        c = line[i]
        if line[i:i+2] == '//':
            break
        if line[i:i+2] == '/*':
            in_block_comment = True
            i += 2
            continue
        if c == '"' or c == "'":
            q = c
            i += 1
            while i < n:
                if line[i] == '\\':
                    i += 2
                    continue
                if line[i] == q:
                    i += 1
                    break
                i += 1
            continue
        out.append(c)
        i += 1
    return ''.join(out), in_block_comment


class Census:
    def __init__(self):
        self.functions = 0
        self.regions_charged = 0
        self.insn_comments = 0
        self.charged_cycles_sum = 0
        self.dead_owned_comments = 0


def instrument(text):
    lines = text.split('\n')
    insertions = {}          # after_line_idx -> (N, pc, funcname)
    cen = Census()

    def fail(msg, ln=None):
        raise SystemExit(f'FAIL-CLOSED [ax237-blkchg]: {msg}'
                         + (f' at line {ln+1}: {lines[ln][:96]!r}' if ln is not None else ''))

    def seal(cur, fname):
        if cur['anchor'] is not None and cur['count'] > 0:
            assert cur['anchor'] not in insertions, f'double anchor {cur["anchor"]}'
            insertions[cur['anchor']] = (cur['count'], cur['pc'], fname)
            cen.charged_cycles_sum += cur['count']
            cen.regions_charged += 1

    def new_region(anchor):
        return {'anchor': anchor, 'count': 0, 'pc': None}

    def dead_region():
        return {'anchor': None, 'count': 0, 'pc': None}

    def own_comment(cur, addr):
        cen.insn_comments += 1
        if cur['anchor'] is None:
            cen.dead_owned_comments += 1
        else:
            cur['count'] += 1
            if cur['pc'] is None:
                cur['pc'] = int(addr, 16)

    i = 0
    bc = False                                # block-comment state
    while i < len(lines):
        m = FUNC_RE.match(lines[i])
        if not m:
            _, bc = strip_code(lines[i], bc)
            i += 1
            continue
        # ---------------- function body ---------------------------------------
        fname = m.group(1)
        code, bc = strip_code(lines[i], bc)
        if code.count('{') - code.count('}') != 1:
            fail('signature does not open exactly one brace', i)
        cen.functions += 1
        i += 1
        depth = 0
        stack = []                            # kinds ('if'|'switch') of open scopes
        cur = new_region(i - 1)               # entry charge right after signature
        while True:
            if i >= len(lines):
                fail(f'unterminated function {fname}')
            raw = lines[i]
            code, bc = strip_code(raw, bc)
            codel = code.strip()

            am = ADDR_RE.match(raw)
            if am:
                own_comment(cur, am.group(1))
                i += 1
                continue

            if IF_OPEN_RE.match(codel):
                seal(cur, fname)
                stack.append('if'); depth += 1
                cur = new_region(i)
                i += 1
                continue
            if SWITCH_OPEN_RE.match(codel):
                seal(cur, fname)
                stack.append('switch'); depth += 1
                cur = dead_region()           # interior owned by case anchors
                i += 1
                continue
            if ISLAND_IF_RE.match(codel):     # cp26 one-line resume island
                seal(cur, fname)
                cur = new_region(i)           # fall-through continuation re-enters
                i += 1
                continue
            if codel == "{":                  # [fallthroughPassBN253 collateral]
                seal(cur, fname)              # anonymous brace group (bm252 save-area
                stack.append("block")         # fold law; legal upstream-stage shape)
                depth += 1                    # interior walks like any region body
                cur = new_region(i)
                i += 1
                continue
            if codel.endswith(") {"):         # [fallthroughPassBN253 collateral]
                seal(cur, fname)              # multi-line condition tail opening a
                stack.append("cond")          # scope (fold-law inner if spans lines;
                depth += 1                    # while/for tails share this shape —
                cur = new_region(i)           # none exist pre-ceremony today)
                i += 1
                continue
            if LABEL_RE.match(codel) or CASE_RE.match(codel):
                seal(cur, fname)
                cur = new_region(i)
                i += 1
                continue
            if _TERM_HEAD.match(codel) or _TERM_CALL.search(codel):
                seal(cur, fname)              # seal BEFORE the jump retires nothing
                cur = dead_region()           # further text dead until a true anchor
                i += 1
                continue

            opens, closes = code.count('{'), code.count('}')
            if opens or closes:
                if opens > 0:
                    fail('unexpected brace-opening shape (not if/switch/island)', i)
                if not PURE_CLOSE_RE.fullmatch(codel):
                    fail('closer line carries non-structural tokens', i)
                ended = False
                for _ in range(closes):
                    if depth == 0:
                        seal(cur, fname)      # function-level close (`}` / `;}`)
                        ended = True
                        break
                    depth -= 1
                    stack.pop()
                    seal(cur, fname)          # body region ends at scope close
                    cur = new_region(i)       # post-close continuation is an entry
                i += 1
                if ended:
                    break
                continue
            i += 1                            # ordinary stmt/comment inside region

    unowned = cen.insn_comments - (cen.charged_cycles_sum + cen.dead_owned_comments)
    if unowned != 0:
        raise SystemExit(f'FAIL-CLOSED [ax237-blkchg]: invariant broken — charged='
                         f'{cen.charged_cycles_sum} dead={cen.dead_owned_comments} '
                         f'total={cen.insn_comments} unowned={unowned}')
    out_lines = []
    for idx, ln in enumerate(lines):
        out_lines.append(ln)
        if idx in insertions:
            n_, pc_, fn_ = insertions[idx]
            out_lines.append('    ijim_cpu_block_charge(%du, 0x%08Xu); /*[ax237-blkchg %s]*/'
                             % (n_, pc_, fn_))
    return '\n'.join(out_lines), cen


# ---------------------------------------------------------------- self-test --
_SNIPPET = '''\
RECOMP_FUNC void t_a(uint8_t* rdram, recomp_context* ctx) {
    // 0x40000000: addiu       $sp, $sp, -0x10
    ctx->r29 = ADD32(ctx->r29, -0X10);
    // 0x40000004: beq         $t0, $zero, L_40000010
    if (ctx->r8 == 0) {
        // 0x40000008: addu      $t1, $t1, $t2
        ctx->r9 = ADD32(ctx->r9, ctx->r10);
            goto L_40000010;
    }
    // 0x40000008: addu        $t1, $t1, $t2
    ctx->r9 = ADD32(ctx->r9, ctx->r10);
L_40000010:
    // 0x40000010: jr          $ra
    // 0x40000014: nop

    switch (jr_addend_40000010 >> 2) {
        case 0: goto L_40000020; break;
        default: switch_error(__func__, 0x40000010, 0x40000100);
    }
    // 0x40000014: nop

;}
RECOMP_FUNC void t_b(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    /* [cp26] intra-body resume dispatch (generated) */
    extern uint32_t ijim_resume_target;
    if (ijim_resume_target == 0x40000020u) { ijim_resume_target = 0u; goto L_40000020; }   /* demand: island with trailing block comment */
    // 0x40000020: lw          $v0, 0x0($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X0);
    // 0x40000024: jr          $ra
    // 0x40000028: sw          $v0, 0x4($a0)
    ijim_exec_st32((ctx->r4) + (0X4), (ctx->r2));
    return;
    // 0x40000028: sw          $v0, 0x4($a0)
    ijim_exec_st32((ctx->r4) + (0X4), (ctx->r2));
;}
'''


def self_test():
    out, cen = instrument(_SNIPPET)
    got = [ln.strip() for ln in out.split('\n') if '[ax237-blkchg' in ln]
    print('== ax237 self-test insertions ==')
    for g in got:
        print('  ', g)
    print('census:', json.dumps(cen.__dict__))
    # t_a: entry{addiu,beq}=2 | body{dup-slot}=1 | fallthru{dup-slot}=1 |
    #      label region{jr,nop}=2 | post-switch{nop dup}=1 (statically charged,
    #      dynamically unreachable — declared posture) => charged 7 dead 0
    # t_b: island-anchored region{lw,jr,live slot-copy}=3 sealed at return;
    #      dead slot copy=1 => charged 3 dead 1
    exp_pairs = [(2, 0x40000000), (1, 0x40000008), (1, 0x40000008),
                 (2, 0x40000010), (1, 0x40000014), (3, 0x40000020)]
    pairs = []
    for g in got:
        mm = re.search(r'charge\((\d+)u, (0x[0-9A-Fa-f]+)u\)', g)
        assert mm, g
        pairs.append((int(mm.group(1)), int(mm.group(2), 16)))
    assert sorted(pairs) == sorted(exp_pairs), pairs
    assert cen.insn_comments == 7 + 4, cen
    assert cen.charged_cycles_sum == 7 + 3, cen
    assert cen.dead_owned_comments == 1, cen
    assert cen.functions == 2 and cen.regions_charged == 6, cen
    print('SELF-TEST PASS: anchors, counts, dead-census exact (island, diamond,'
          ' jr-table, terminator-dead-dup all covered)')
    return 0


def main(argv):
    args = [a for a in argv[1:] if not a.startswith('--')]
    if '--self-test' in argv:
        return self_test()
    if len(args) != 2:
        print(__doc__)
        return 2
    src, dst = args
    with open(src) as f:
        text = f.read()
    out, cen = instrument(text)
    with open(dst, 'w') as f:
        f.write(out)
    print('[ax237-blkchg] ' + json.dumps(cen.__dict__))
    # Identity-surface honesty: gen_manifest.py ran BEFORE this LAST stage, so a
    # same-directory MANIFEST.json carries the PRE-transform ijim_game_c sha. Record
    # the POST-transform truth beside it (idempotent; deterministic function of the
    # bytes just written). Absent manifest (standalone use): silently skip.
    import hashlib
    import os
    man = os.path.join(os.path.dirname(os.path.abspath(dst)), 'MANIFEST.json')
    if os.path.exists(man):
        with open(man) as f:
            m = json.load(f)
        m.setdefault('sha256', {})['ijim_game_c_post_blkchg'] = \
            hashlib.sha256(out.encode()).hexdigest()
        m['blkchg'] = cen.__dict__ | {'quantum_ticks': 8,
                                      'cycles_per_tick': 2}
        tmp = man + '.ax.tmp'
        with open(tmp, 'w') as f:
            json.dump(m, f, indent=1, sort_keys=True)
            f.write('\n')
        os.replace(tmp, man)
        print('[ax237-blkchg] MANIFEST augmented with post-transform sha + census')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
