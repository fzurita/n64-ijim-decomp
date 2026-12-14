#!/usr/bin/env python3
"""viPumpS108 [vp108] disclosed DBG-ONLY corpus variant generator.

Produces an INSTRUMENTED COPY of gen/recomp/ijim_game.c into a build-local
path (committed gen/** is NEVER touched; default builds never run this
script) with EXACTLY ONE first-inside-body witness call per named function:

    RECOMP_FUNC void NAME(uint8_t* rdram, recomp_context* ctx) {
        ijim_vp108_*((void*)ctx, ...);   /*[vp108-*-wit]*/   <-- inserted
        ... untouched ROM-lifted body ...

Functions and tags:
    os_event_message_post                     -> ijim_vp108_post_enter
    task_record_rsp_gated_dual_pi_xfer        -> ijim_vp108_wit_enter("TL")
    rsp_status_poll_busy_gate                 -> ijim_vp108_wit_enter("BG")
    fb_vi_flip_latch                          -> ijim_vp108_wit_enter("FL")
    vi_slot_claim_dispatch  [dp125]           -> ijim_vp108_wit_enter("SC")
    fb_framebuffer_vaddr_install_locked       -> ijim_vp108_wit_enter("I") [dp125-B]
                                                (present-REQUEST locus)

The witnesses (defined unconditionally in src/app/main.c, is24 precedent)
count body entries and, while the [cs75] capture-seam sentinel is armed,
print {tag, count, tick, $a0, $ra-at-entry}. Entry-first: no guest statement
is reordered, zero control-flow edits, zero memory-semantics edits; the bodies
themselves are copied byte-for-byte. EXACTLY ONE insertion per function or the
script fails (rc=1) so a silent miss can never masquerade as an
executed-but-absent witness.

Usage: vp108_postwitness.py <in_ijim_game.c> <out_ijim_game.c>
"""
import sys

WITS = [
    ('os_event_message_post',
     '    ijim_vp108_post_enter((void*)ctx); /*[vp108-postwit]*/\n'),
    ('task_record_rsp_gated_dual_pi_xfer',
     '    ijim_vp108_wit_enter((void*)ctx, "TL"); /*[vp108-wit]*/\n'),
    ('rsp_status_poll_busy_gate',
     '    ijim_vp108_wit_enter((void*)ctx, "BG"); /*[vp108-wit]*/\n'),
    ('fb_vi_flip_latch',
     '    ijim_vp108_wit_enter((void*)ctx, "FL"); /*[vp108-wit]*/\n'),
    ('vi_slot_claim_dispatch',   # [dp125] FFF8 launch-permit decision body
     '    ijim_vp108_wit_enter((void*)ctx, "SC"); /*[vp108-wit]*/\n'),
    ('fb_framebuffer_vaddr_install_locked',  # [dp125-B] present-REQUEST locus
     '    ijim_vp108_wit_enter((void*)ctx, "I"); /*[vp108-wit]*/\n'),
]

def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    src_path, dst_path = argv[1], argv[2]
    out = ['/* [vp108] build-local DBG-only instrumented variant (see tool docstring) */\n',
           'void ijim_vp108_post_enter(void *ctx);\n',
           'void ijim_vp108_wit_enter(void *ctx, const char *tag);\n']
    counts = {fn: 0 for fn, _ in WITS}
    with open(src_path) as f:
        for line in f:
            out.append(line)
            for fn, call in WITS:
                if (line.startswith('RECOMP_FUNC void ' + fn + '(uint8_t* rdram')
                        and line.rstrip().endswith('{')):
                    out.append(call)
                    counts[fn] += 1
                    break
    with open(dst_path, 'w') as f:
        f.writelines(out)
    total = sum(counts.values())
    print("[vp108-postwitness] insertions=" + " ".join(
        f"{fn}={c}" for fn, c in counts.items()))
    bad = {fn: c for fn, c in counts.items() if c != 1}
    if bad:
        print(f"[vp108-postwitness] ERROR expected exactly 1 insertion each, "
              f"got {counts}")
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
