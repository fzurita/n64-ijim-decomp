#!/usr/bin/env python3
"""initScaleS24 [is24] disclosed DBG-ONLY corpus variant generator.

Produces an INSTRUMENTED COPY of gen/recomp/ijim_game.c into a build-local path
(committed gen/** is NEVER touched; default builds never run this script).
Witness globals/functions are DEFINED unconditionally in src/app/main.c, so the
instrumented corpus links against them without any other source change.

Modes (exactly one):
  --probes   : thread-lifecycle witnesses. Inserts a single call immediately
               after the opening brace of each of:
                 os_create_thread   -> ijim_is24_probe_create(ctx)
                 os_start_thread    -> ijim_is24_probe_start(ctx)
                 os_thread_cleanup  -> ijim_is24_probe_cleanup(ctx)
               Each prints {tick, tcb=a0(r4), id=r5, entry=a2(r6), pri=a3(r7),
               stackword=[sp+0x10], ra-at-entry(r31)=creator-jal-PC+8 when set
               by the [es6-jalink-v2] marker}. Bounded: <= ~20 lines total.
  --icount   : guest-instruction retirement census. Inserts `++g_is24_ir;`
               immediately AFTER every emitted instruction address comment
               (`// 0xADDR: mnem ...`). One increment per executed copy of a
               guest instruction site (delay-slot duplicates live at distinct
               host positions and count exactly when their copy executes).
               Printed once at exit by main.c as [IS24-ICOUNT].

Both modes are print/count-only: zero control-flow, zero memory-semantics edits.
Usage: is24_instrument.py <in_ijim_game.c> <out_ijim_game.c> (--probes|--icount)
"""
import re
import sys

FUNC_RE = re.compile(r'^RECOMP_FUNC void ([A-Za-z_]\w*)\(uint8_t\* rdram')
ADDR_RE = re.compile(r'^\s*// (0x[0-9A-Fa-f]+): ')

PROBE_NAMES = {
    'os_create_thread':  'ijim_is24_probe_create',
    'os_start_thread':   'ijim_is24_probe_start',
    'os_thread_cleanup': 'ijim_is24_probe_cleanup',
}


def main(argv):
    args = [a for a in argv[1:] if not a.startswith('--')]
    mode_probes = '--probes' in argv
    mode_icount = '--icount' in argv
    if len(args) != 2 or (mode_probes == mode_icount):
        print(__doc__)
        return 2
    src_path, dst_path = args
    out = ['/* [is24] build-local DBG-only instrumented variant (see tool docstring) */\n']
    if mode_icount:
        out.append('extern unsigned long long g_is24_ir;\n')
    if mode_probes:
        out += ['void ijim_is24_probe_create(void *ctx);\n',
                'void ijim_is24_probe_start(void *ctx);\n',
                'void ijim_is24_probe_cleanup(void *ctx);\n']
    pending_probe = None
    n_probes = 0
    n_counters = 0
    with open(src_path) as f:
        for line in f:
            m = FUNC_RE.match(line)
            if m and mode_probes and m.group(1) in PROBE_NAMES and \
               line.rstrip().endswith('{'):
                # Definitions are single-line "RECOMP_FUNC void NAME(...) {" —
                # witness goes first inside the body, before any guest stmt.
                fn = PROBE_NAMES[m.group(1)]
                out.append(line)
                out.append(f'    {fn}((void*)ctx); /*[is24-probe {m.group(1)}]*/\n')
                n_probes += 1
                continue
            out.append(line)
            if mode_icount and ADDR_RE.match(line):
                out.append('    ++g_is24_ir; /*[is24-ic]*/\n')
                n_counters += 1
    with open(dst_path, 'w') as f:
        f.writelines(out)
    tag = 'probes' if mode_probes else 'icount'
    print(f"[is24-instrument] mode={tag} probes_inserted={n_probes} counters_inserted={n_counters}")
    if mode_probes and n_probes != len(PROBE_NAMES):
        print(f"[is24-instrument] ERROR expected {len(PROBE_NAMES)} probes got {n_probes}")
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
