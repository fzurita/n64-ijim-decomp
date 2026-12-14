#!/usr/bin/env python3
"""directJShellOwnerBRG878 [brg878-jshellseat] SHADOWED-SHELL OWNER RESEAT.

WHY (the wall this cures): press-era legs stop at t=4,356,840,168 rc=47 with
  [exec-raise] STIMULUS-FAKE-REACHED-REFUSE zero-extent synthesized static
  shell static_9_41029D0C entered ...
Root cause family: for out-of-range direct `j`/branch targets the pinned fork
synthesizes a tool_synthesized_static placeholder named static_<n>_<PC>;
gen_registry seats that NAME at exact key PC; exec_core resolves pc->body by
EXACT canonical key ONLY (src/exec_core/ijim_exec_funcs.c ijim_exec_func_lookup
-- declared extents participate nowhere in resolution). When PC lies INSIDE an
already-lifted faithful body whose emitted text carries the real compiled words
for PC (label L_<PC> over genuine per-word comments), the shadowless shell's
exact-key row still OUTRANKS the word-carrying extent owner. Every organic
arrival at PC (cross-body tail edges lowered by [tj16-tailxfer], e.g. handler
tails j@0x41029DFC / j@0x4102Axxx -> 0x41029D0C) dies on the refusal stub.
This is NOT a materializer extent hole and NOT a shell-extent defect: the
words exist inside the elected carrier; only registry SEATING picked the wrong
owner. Prior art already cured ten sibling cells of exactly this class
([bs259-handoff]/[bm252-seam] WIRING shape); this stage closes the remaining
corpus-wide census of live shadowed slots under one general rule.

LAW (zero authored address literals; decision inputs are registry name-hexes,
symbols.csv/config_used.toml extents, guest-ELF instruction words, ISA opcode
encodings, and cp26 ed77/tt88 election semantics copied verbatim):
  1. Extents: cp26/#19 loader semantics VERBATIM (elf_sym + manual_funcs +
     config size overrides, origins included).
  2. Candidates: registry rows {key,"NAME",FN} with NAME==FN matching
     ^static_[0-9]+_([0-9A-Fa-f]{8})$ where hex == canon(key), AND whose current
     body is the strict zero-extent refusal-stub shape written by
     scripts/exec_lane/shell_refusals.py phase 2 (commented seats wired by
     other lanes stay OUTSIDE this law's scope), OR carry OUR OWN wiring
     marker (idempotent replay universe), OR are UNATTRIBUTED pre-attribution-
     era bare wirings of exactly this slot+elected-carrier (banner + four-line
     comment-less trampoline + comment-less dispatch pair): those undergo an
     ATTRIBUTION MIGRATION onto rule-owned text (identical control flow), so
     materialized and fresh-regen worlds converge byte-equal and the expect
     pin stays world-invariant.
  3. Owner election: contained extents -> cp26 R1 provenance-priority + tt88
     exact TAIL-TIE arbitration verbatim (#19 elect() semantics). SOLO/R1-tt88
     wins seat; ambiguous/tail-mismatch elections DISCLOSED (non-fatal census).
  4. Carrier proof: the elected single-region body must contain EXACTLY ONE
     genuine compiled-word comment `// 0x<PC>:` (anchor-drift law) -- those are
     the emitter's faithful per-word bindings of the cell. Zero words -> slot
     stays a loud refusal (disclosed; there IS no lawful owner yet).
  5. Consumer ISA verification: every identifiable consumer of the slot in the
     corpus text (nearest preceding `// 0xPC: j|jal|beq|bne|blez|bgtz ... L_PC`
     before each IJIM_TAIL_EDGE_PC(0X PC u) line resolving to this shell) is
     re-decoded from the GUEST ELF image bound by elf_path in the emit TOML:
     direct-j/jal absolute-index form or pc-relative branch form must equal the
     canonical slot value. Any mismatch DISCLOSES the slot and skips seating
     (fail-closed). Guest bytes read ONLY through the matched ELF sections.
  6. Seat shape = the promoted [bs259-handoff]/[bm252-seam] WIRING shape, i.e.
     exactly what cp26 interior-key law means for "PC := interior word with
     live register era", expressed through the slot's own stub function so the
     registry ROW (and both corpus counters main.c prints) never move: the
     zero-extent refusal body becomes
         extern uint32_t ijim_resume_target;
         ijim_resume_target = 0x<PC>u;
         <carrier>(rdram, ctx);
         return;
     and the carrier gains a prologue dispatch line consuming that key (appended
     after the last existing resume-target check, else a fresh MARK block after
     leading declarations -- #19 placement law verbatim), goto-ing label L_<PC>
     (reused if present, else inserted above the unique word-anchor comment).
     No ROM/ELF words are copied into the shell; control transfers to the SHARED
     carrier code path -- hardware truth for PC-only fetch transfer.
  7. Any candidate inside the owner-reserved section-F window 0x410B48A0..
     0x410B4910 ABORTS this stage LOUDLY on BOTH apply and check paths.

Placement: LAST corpus-writing regen transform (#20, after bfu877-handlertable):
pure in-place rewrite of texts NO earlier stage revisits + appends disjoint from
every prior anchor, so materialization and fresh-regen byte states agree.
Idempotent (wiring marker + presence checks make reruns true NO-OPs);
SELF-AUDITING --check --expect N over an independently recomputed law census.

Usage: direct_j_shell_owner_brg878.py [--game-c F] [--registry-c F]
        [--symbols F] [--config F] [--report OUT.json]
        [--apply | --check --expect N]
Exit 0 ok/applied/check-green; exit 1 refusals violating fail-loud law or
check mismatch; hard sys.exit on reserved-window collision.
"""
import argparse, csv, json, re, struct, sys

RESERVED_LO, RESERVED_HI = 0x410B48A0, 0x410B4910
TAG = "[brg878-jshellseat]"
MARK = ("/* [brg878-jshellseat] shadowed zero-extent shell reseated to its "
        "extent-owner carrier (generated; see direct_j_shell_owner_brg878.py) */")
ROW_RE = re.compile(r'^    \{\s*0x([0-9A-Fa-f]{8})u?,\s*"([^"]+)",\s*'
                    r'([A-Za-z0-9_]+)\s*\},', re.M)
NAME_RE = re.compile(r"^static_[0-9]+_([0-9A-Fa-f]{8})$")
REFUSAL_BANNER = ("/* IJIM_V2_SHELL_REFUSALS_APPLIED: zero-extent synthesized "
                  "static -> loud named refusal. */\n")


def canon(v): return 0x40000000 | (v & 0x1FFFFFFF)


ap = argparse.ArgumentParser()
ap.add_argument("--game-c", default="gen/recomp/ijim_game.c")
ap.add_argument("--registry-c", default="gen/recomp/registry_table.c")
ap.add_argument("--symbols", default="gen/recomp/symbols.csv")
ap.add_argument("--config", default="gen/recomp/config_used.toml")
ap.add_argument("--report", default=None)
ap.add_argument("--apply", action="store_true")
ap.add_argument("--check", action="store_true")
ap.add_argument("--expect", type=int, default=None)
a = ap.parse_args()

# ---- extents (cp26/#19 loader semantics verbatim, origins included) --------
cfg_txt = open(a.config).read()
cfg_sizes = {m.group(1): int(m.group(2), 16)
             for m in re.finditer(r'\{ name = "([^"]+)", size = (0x[0-9A-Fa-f]+) \}', cfg_txt)}
manuals = {}
for m in re.finditer(r'\[\[input\.manual_funcs\]\][^\[]*?name = "([^"]+)"'
                     r'[^\[]*?vram = (0x[0-9A-Fa-f]+)\s*\nsize = (0x[0-9A-Fa-f]+)',
                     cfg_txt, re.S):
    manuals[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
sym_rows = list(csv.DictReader(open(a.symbols)))
ext = []
for r in sym_rows:
    v = int(r["vram"], 16); s = int(r["size"], 16) if r["size"] else 0
    n = r["name"]; org = r.get("origin", "") or ""
    if n in cfg_sizes: s = max(s, cfg_sizes[n])
    if n in manuals:   v, s = manuals[n]
    if s > 0: ext.append((canon(v), canon(v) + s, n, org))
for nm, (v, s) in manuals.items():
    if all(e[2] != nm for e in ext) and s > 0:
        ext.append((canon(v), canon(v) + s, nm, "manual_func"))
ext.sort()

game = open(a.game_c).read()
reg_txt = open(a.registry_c).read()


def contained_any(pc):
    return [e for e in ext if e[0] <= pc < e[1] - 3 and e[0] != pc]


def elect(cs):
    """cp26 ed77 R1 provenance-priority + tt88 TAIL-TIE arbitration verbatim."""
    names = sorted({c[2] for c in cs if c[2]})
    if not names:
        return None, "no-candidate"
    if len(names) == 1:
        return names[0], "SOLO"
    elf_c = {c[2]: c for c in cs if c[3] == "elf_sym"}
    syn_c = [c for c in cs if c[3] != "elf_sym"]
    if len(elf_c) == 1 and all(c[3] == "manual_func" for c in syn_c):
        e = next(iter(elf_c.values()))
        nested = all(e[0] <= m[0] and m[1] <= e[1] for m in syn_c)
        tied = all(m[1] == e[1] for m in syn_c)
        if nested and tied:
            return e[2], "R1-tt88"
        if nested:
            drift = sorted({m[1] for m in syn_c if m[1] != e[1]})
            return None, ("tail-mismatch containment %s (anchor tails %s vs %s"
                          " tail %08X)" % ([c[2] for c in cs],
                                           " ".join("%08X" % t for t in drift),
                                           e[2], e[1]))
    return None, "ambiguous containment %s" % names


def body_region(name, text=None):
    """(start,end) of the whole RECOMP_FUNC unit plus its text; None unless
    exactly one region. fk302 segment law: the next RECOMP_FUNC token bounds
    it; additionally the first column-0 closing brace (the only col-0 `}` in
    emitted bodies is the host-C function closer) caps UNBOUNDED last-function
    regions so trailing-file content can never masquerade as body text."""
    t = game if text is None else text
    hits = list(re.finditer(r'RECOMP_FUNC void ' + re.escape(name) +
                            r'\(uint8_t\* rdram, recomp_context\* ctx\) \{\n', t))
    if len(hits) != 1:
        return None, None
    m = hits[0]
    e = t.find("RECOMP_FUNC ", m.end())
    if e < 0:
        e = len(t)
    closer = re.compile(r"(?m)^\}").search(t, m.end(), e)
    if closer:
        e = closer.end()
    return (m.start(), e), t[m.start():e]


def our_seat_present(name, pc, text=None):
    """True iff OUR MARK line sits directly above this name's definition --
    anchored precisely so bloated/foreign regions cannot fake membership."""
    t = game if text is None else text
    pat = re.escape(MARK) + "\nRECOMP_FUNC void " + re.escape(name) + "\\("
    return bool(re.search(pat, t))


def generic_signal(name, pc, text=None):
    """Region of this slot-name carries an unadorned resume-target handoff of
    exactly THIS key (loose universe signal; carrier-agnostic)."""
    _sp, seg = body_region(name, text)
    return bool(seg) and ("ijim_resume_target = 0x%08Xu;" % pc) in seg


def legacy_generic_body(name, pc, carrier):
    """Unattributed pre-attribution-era wiring: REFUSAL_BANNER + EXACTLY the
    four-line bare trampoline (no comment lines inside). Commented foreign
    seats ([bs259-handoff]/[bm252-seam]) never match -> stay foreign."""
    old = (REFUSAL_BANNER +
           "RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {\n"
           "    extern uint32_t ijim_resume_target;\n"
           "    ijim_resume_target = 0x%08Xu;\n"
           "    %s(rdram, ctx);\n"
           "    return;\n}" % (name, pc, carrier))
    return game.count(old) == 1, old


LEGACY_DISPATCH_LINE = ("    if (ijim_resume_target == 0x%08Xu)"
                        " { ijim_resume_target = 0u; goto L_%08X; }\n")


# ---- guest ELF image (Tier-1 matched word authority bound by the TOML) -----
ELF_PATH = None
for m in re.finditer(r'^[ \t]*elf_path[ \t]*=[ \t]"([^"]*)"', cfg_txt, re.M):
    ELF_PATH = m.group(1); break
assert ELF_PATH, "[brg878-jshellseat] REFUSE: emit TOML carries no elf_path"
_edata = open(ELF_PATH, "rb").read()
assert _edata[:4] == b"\x7fELF" and _edata[4] == 1 and _edata[5] == 2, \
    "[brg878-jshellseat] REFUSE: guest ELF must be BE ELF32 (%s)" % ELF_PATH
_e_shoff = struct.unpack_from(">I", _edata, 32)[0]
_e_shentsize, _e_shnum = struct.unpack_from(">HH", _edata, 46)
SECS = []
for i in range(_e_shnum):
    o = _e_shoff + i * _e_shentsize
    sh_type = struct.unpack_from(">I", _edata, o + 4)[0]
    sh_addr, sh_off, sh_size = struct.unpack_from(">III", _edata, o + 12)
    if sh_type == 1:  # PROGBITS
        SECS.append((sh_addr, sh_off, sh_size))


def elf_word(pc):
    p = canon(pc)
    for sa, so, ss in SECS:
        if sa <= p < sa + ss:
            return struct.unpack_from(">I", _edata, so + (p - sa))[0]
    return None


def isa_consumer_ok(cpc, tgt_pc, w):
    """Direct-j/jal absolute-index or pc-relative branch form decoding to tgt."""
    c = canon(tgt_pc)
    op = w >> 26
    v = canon(cpc)
    if op in (2, 3):
        return (v & 0xF0000000) | ((w & 0x03FFFFFF) << 2) == c
    if op in (4, 5, 6, 7):
        imm = w & 0xFFFF
        off = (imm - 0x10000 if imm >= 0x8000 else imm) * 4
        return canon(v + 4 + off) == c
    return False


# ---- candidate universe -----------------------------------------------------
rows = [(int(m.group(1), 16), m.group(2), m.group(3)) for m in ROW_RE.finditer(reg_txt)]
key_count = {}
for k, n, f in rows:
    key_count[k] = key_count.get(k, 0) + 1


def stub_body_shape(name):
    pat = ("RECOMP_FUNC void " + re.escape(name) +
           r"\(uint8_t\* rdram, recomp_context\* ctx\) \{\n"
           r"    \(void\)rdram; \(void\)ctx;\n"
           r"    ijim_exec_raise\(IJIM_EXEC_RAISE_STIMULUS_UNSAFE,\n")
    return len(re.findall(pat, game)) == 1


consumers_by_shell = {}   # shell name -> [consumer_pc or None]
for m in re.finditer(r'IJIM_TAIL_EDGE_PC\(0X([0-9A-Fa-f]{8})u\);\s*'
                     r'/\*\[tj16-tailxfer\] edge -> ([^*]+)\*/', game):
    tgt = int(m.group(1), 16); sh = m.group(2).strip()
    window = game[max(0, m.start() - 900):m.start()]
    cons = re.findall(r'// 0x([0-9A-Fa-f]{8}): (?:j|jal|beq|bne|blez|bgtz)\b[^\n]*'
                      r'L_%08X\b' % tgt, window)
    consumers_by_shell.setdefault(sh, []).append(int(cons[-1], 16) if cons else None)

plan = []       # seatable law slots (pre-apply live stubs OR our own seats)
disclosed = []
for k, n, f in sorted(rows):
    mh = NAME_RE.match(n)
    if not mh or n != f or canon(int(mh.group(1), 16)) != canon(k):
        continue
    pc = canon(k)
    live_stub = stub_body_shape(n)
    ours_done = our_seat_present(n, pc)
    generic = generic_signal(n, pc)
    if not (live_stub or ours_done or generic):
        continue   # never such a slot at all
    ev = dict(pc="%08X" % pc, shell=n)
    if key_count[k] != 1:
        disclosed.append(dict(ev, why="duplicate registry keys=%d" % key_count[k]))
        continue
    if RESERVED_LO <= pc <= RESERVED_HI:
        sys.exit("[brg878-jshellseat] FATAL reserved-cell collision: candidate "
                 "0x%08X inside owner-reserved section-F window 0x%08X..0x%08X "
                 "-- STOP per owner reservation." % (pc, RESERVED_LO, RESERVED_HI))
    cs = contained_any(pc)
    carrier, note = elect(cs)
    if carrier is None:
        disclosed.append(dict(ev, why=note)); continue
    cspan, cseg = body_region(carrier)
    if cseg is None:
        disclosed.append(dict(ev, why="carrier regions!=1", carrier=carrier)); continue
    wa = "// 0x%08X:" % pc
    n_word = cseg.count(wa)
    if n_word == 0:
        disclosed.append(dict(ev, why="no compiled words in elected carrier",
                              carrier=carrier)); continue
    if n_word != 1:
        disclosed.append(dict(ev, why="anchor-drift word-comment count=%d" % n_word,
                              carrier=carrier)); continue
    if ours_done:
        mode = "mine"
    elif live_stub:
        mode = "stub"
    else:
        ok_leg, _old = legacy_generic_body(n, pc, carrier)
        if not ok_leg:
            disclosed.append(dict(ev, why="seat already attributed to another lane",
                                  carrier=carrier)); continue
        mode = "legacy"
    verified = bad = unknown = 0
    for cpc in consumers_by_shell.get(n, []):
        if cpc is None:
            unknown += 1; continue
        w = elf_word(cpc)
        if w is None or not isa_consumer_ok(cpc, pc, w):
            bad += 1
        else:
            verified += 1
    if bad:
        disclosed.append(dict(ev, why="ISA consumer verification failures=%d" % bad,
                              carrier=carrier, isa_verified=verified,
                              isa_unknown=unknown))
        continue
    elo, ehi = next(ee for ee in cs if ee[2] == carrier)[:2]
    plan.append(dict(pc=pc, name=n, carrier=carrier, election=note, elo=elo, ehi=ehi,
                     consumers=len(consumers_by_shell.get(n, [])),
                     isa_verified=verified, isa_unknown=unknown,
                     mode=mode, already_seated=(mode == "mine")))

# ---- check path --------------------------------------------------------------
if a.check:
    missing = []; n_mine = 0
    for p in sorted(plan, key=lambda x: x["pc"]):
        _sp, stub_seg = body_region(p["name"])
        wired = bool(stub_seg) and ("ijim_resume_target = 0x%08Xu;" % p["pc"]) in stub_seg \
            and ("%s(rdram, ctx);" % p["carrier"]) in stub_seg
        _cp, cseg = body_region(p["carrier"])
        disp = (("if (ijim_resume_target == 0x%08Xu)" % p["pc"]) in (cseg or "")
                and ("goto L_%08X;" % p["pc"]) in (cseg or ""))
        lab = bool(re.search(r"(?m)^L_%08X:\s*$" % p["pc"], cseg or ""))
        mine = TAG in (stub_seg or "")
        if not (wired and disp and lab):
            missing.append((p["pc"], p["carrier"], "wired=%s dispatch=%s label=%s"
                            % (wired, disp, lab)))
        elif mine:
            n_mine += 1
    exp_ok = (a.expect is None or n_mine == a.expect)
    print("[brg878-jshellseat] --check: law_seats=%d ours=%d missing=%d "
          "disclosed=%d expect=%s -> %s"
          % (len(plan), n_mine, len(missing), len(disclosed),
             "-" if a.expect is None else a.expect,
             "GREEN" if exp_ok and not missing else "RED"))
    for pc, car, why in missing[:40]:
        print("  MISSING 0x%08X %s %s" % (pc, car, why))
    sys.exit(0 if exp_ok and not missing else 1)

if not a.apply:
    print("[brg878-jshellseat] would seat %d cells; disclosed=%d; use --apply"
          % (len(plan), len(disclosed)))
    for p in plan:
        print("  seat 0x%08X shell=%s carrier=%s election=%s consumers=%d "
              "isa_verified=%d isa_unknown=%d"
              % (p["pc"], p["name"], p["carrier"], p["election"],
                 p["consumers"], p["isa_verified"], p["isa_unknown"]))
    for d in disclosed:
        print("  disclose %s" % json.dumps(d))
    sys.exit(0)


# ---- apply -------------------------------------------------------------------
def demand_str(p):
    return ("demand: %s shadowed zero-extent shell reseat: slot key lies inside "
            "extent %s [0x%08X,0x%08X) whose emitted text carries the unique "
            "faithful word-anchor binding of this cell (emitted per-instruction "
            "comment class anchored at pc=%08X); containment election %s; "
            "consumer class direct cross-body j/branch tail edges (%d measured, "
            "%d ISA-verified from guest ELF words, %d comment-less); stub hands "
            "off per cp26 interior-key wiring law promoted by bs259-handoff/"
            "bm252-seam" % (TAG, p["carrier"], p["elo"], p["ehi"],
                            p["pc"], p["election"], p["consumers"],
                            p["isa_verified"], p["isa_unknown"]))


newgame = game
label_actions = {}
seats_todo = [p for p in plan if not p["already_seated"]]
if not seats_todo:
    print("[brg878-jshellseat] apply NO-OP: %d law seats already installed "
          "(idempotent replay)" % len(plan))
    if a.report:
        json.dump(dict(tag=TAG, noop=True, seats=[], disclosed=disclosed),
                  open(a.report, "w"), indent=1)
    sys.exit(0)
for p in sorted(seats_todo, key=lambda x: -x["pc"]):   # position-independent order
    old_stub = ("RECOMP_FUNC void " + re.escape(p["name"]) +
                "(uint8_t* rdram, recomp_context* ctx) {\n"
                "    (void)rdram; (void)ctx;\n"
                "    ijim_exec_raise(IJIM_EXEC_RAISE_STIMULUS_UNSAFE,\n"
                '        "zero-extent synthesized static shell %s entered: '
                'guest control reached a "\n'
                '        "region the pinned fork resolved to NO compiled '
                'words");\n}') % p["name"]
    if p["mode"] == "stub":
        full_old = REFUSAL_BANNER + old_stub
    else:  # "legacy": pre-attribution-era unattributed wiring of THIS slot
        ok_leg, full_old = legacy_generic_body(p["name"], p["pc"], p["carrier"])
        assert ok_leg, ("legacy generic body vanished mid-run", p["name"])
        line = LEGACY_DISPATCH_LINE % (p["pc"], p["pc"])
        lcnt = newgame.count(line)
        assert lcnt == 1, ("bare legacy dispatch line count", p["pc"], lcnt)
        newgame = newgame.replace(line, "")
    new_body = (MARK + "\n"
                "RECOMP_FUNC void %s(uint8_t* rdram, recomp_context* ctx) {\n"
                "    /* %s zero-extent refusal replaced by WIRING into the "
                "faithful extent owner:\n     * %s\n     */\n"
                "    extern uint32_t ijim_resume_target;\n"
                "    ijim_resume_target = 0x%08Xu;\n"
                "    %s(rdram, ctx);\n"
                "    return;\n}") % (p["name"], TAG, demand_str(p), p["pc"],
                                     p["carrier"])
    cnt = newgame.count(full_old)
    assert cnt == 1, ("refusal-stub shape not found exactly once", p["name"], cnt)
    newgame = newgame.replace(full_old, new_body)

by_body = {}
for p in seats_todo:
    by_body.setdefault(p["carrier"], []).append(p)
for name in sorted(by_body):
    m = re.search(r'RECOMP_FUNC void ' + re.escape(name) +
                  r'\(uint8_t\* rdram, recomp_context\* ctx\) \{\n', newgame)
    assert m, name
    end = newgame.find("RECOMP_FUNC ", m.end())
    if end < 0:
        end = len(newgame)
    body = newgame[m.end():end]
    for p in sorted(by_body[name], key=lambda x: x["pc"]):
        lab = "L_%08X" % p["pc"]
        wa = "// 0x%08X:" % p["pc"]
        lines = body.splitlines(keepends=True)
        idxs = [i for i, l in enumerate(lines) if wa in l]
        assert len(idxs) == 1, (name, p["pc"], len(idxs))
        if re.search(r"(?m)^%s:\s*$" % lab, body):
            label_actions["%08X" % p["pc"]] = "reused-existing-label"
        else:
            lines.insert(idxs[0], "%s:\n" % lab)
            body = "".join(lines)
            label_actions["%08X" % p["pc"]] = "inserted-label"
    blines = body.splitlines(keepends=True)
    last_if = -1
    for i, l in enumerate(blines):
        if l.startswith("    if (ijim_resume_target == "):
            last_if = i
    disp = []
    if last_if < 0:
        kk = 0
        while kk < len(blines):
            s_ = blines[kk].strip()
            if s_ == "" or (s_ and not s_.startswith("//") and not s_.endswith(":")):
                kk += 1
            else:
                break
        disp.append("    %s\n" % MARK)
        insert_at_line = kk
    else:
        insert_at_line = last_if + 1
    for p in sorted(by_body[name], key=lambda x: x["pc"]):
        disp.append("    extern uint32_t ijim_resume_target;\n"
                    "    if (ijim_resume_target == 0x%08Xu) { ijim_resume_target = 0u;"
                    " goto L_%08X; }   /* %s */\n"
                    % (p["pc"], p["pc"], demand_str(p)))
    blines[insert_at_line:insert_at_line] = disp
    body_final = "".join(blines)
    newgame = newgame[:m.end()] + body_final + newgame[end:]

open(a.game_c, "w").write(newgame)

if a.report:
    json.dump(dict(tag=TAG,
                   seats=[dict(pc="%08X" % p["pc"], shell=p["name"],
                               carrier=p["carrier"], election=p["election"],
                               extent=["%08X" % p["elo"], "%08X" % p["ehi"]],
                               consumers=p["consumers"],
                               isa_verified=p["isa_verified"],
                               isa_unknown=p["isa_unknown"],
                               mode=p["mode"],
                               label=label_actions.get("%08X" % p["pc"]))
                        for p in sorted(seats_todo, key=lambda x: x["pc"])],
                   disclosed=disclosed), open(a.report, "w"), indent=1)
print("[brg878-jshellseat] applied seats=%d carriers=%d disclosed=%d "
      "(law universe incl pre-seated=%d)"
      % (len(seats_todo), len(by_body), len(disclosed), len(plan)))
