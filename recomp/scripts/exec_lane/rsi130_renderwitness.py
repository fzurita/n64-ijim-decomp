#!/usr/bin/env python3
"""renderWitS134 [rsi134] disclosed DBG-ONLY corpus variant generator.

Produces an INSTRUMENTED COPY of gen/recomp/ijim_game.c into a build-local path
(committed gen/** is NEVER touched; default builds never run this script) with
EXACTLY ONE first-inside-body witness call per named renderer-pipeline body:

    RECOMP_FUNC void NAME(uint8_t* rdram, recomp_context* ctx) {
        ijim_rsi130_renderwit_enter((void*)ctx, IDX);  /*[rsi130-renderwit]*/  <-- inserted
        ... untouched ROM-lifted body ...

Names/indices (addresses re-derived from gen/recomp/symbols.csv at authoring
time; unlike the jp127 precedent this script ALSO VALIDATES every (name,VMA)
pair against the sibling symbols.csv AT BUILD TIME and fails rc=1 on any
mismatch or missing body, so a silently-renamed stage can never masquerade as
a zero-execution one). Matching for insertion itself is on NAME only.

idx map (semantics: ${IJIM_RUNS}/renderStageIntelRuns/report.md §1; MUST match
g_rsi130_wit_name[] in src/app/main.c):

     0 scene_frame_step_seal_pred      0x410005F4   menu/camera-only render entry
     1 mode5_render_pump               0x410004A8   full per-frame pump driver
     2 poll_mode_progress              0x41000000   scene state machine/frame loop
     3 sithRender_RenderScene              0x41053808   PVS / visibility production
     4 select_sector_resolution        0x4101F0E0   resolution scaler (rectsup arm)
     5 boot_blank_frames_render       0x41004E9C   boot fill-only DL generator
     6 object_layer_clone_scaled       0x41003698   WORLD-OBJECT geometry bridge
     7 layer_record_dispatch           0x41002324   record dispatch hub
     8 tile_stream_emit                0x400113D8   triangle stream emitter
     9 actor_node_builder              0x40015BF4   per-actor node builder
    10 bucket_record_emit              0x40012100   bucket record emit
    11 hob_model_dl_emit                  0x40014878   builder variant
    12 dl_mesh_prim_emit               0x4000D6AC   triangle batch emitter
    13 thread_entry_loop_5             0x4000C4AC   REAL per-triangle word writer
    14 thread_entry_loop_6             0x4000F350   tri/state loop variant
    15 rsp_render_state_block_build    0x4000E46C   RSP render-state block
    16 dl_record_subwalk               0x40009A98   per-record DL word emitter
    17 dl_scissor_state_cmd_emit       0x4000B044   scissor cmd emit
    18 frame_bucket_splicer            0x40008010   FULL-FIELD FILLRECT writer
    19 dl_chunk_light_chain_emit       0x4000DC78   light chain emit
    20 material_stamp_pair_emit        0x4000ED38   material stamp emit
    21 bucket_dl_emit                  0x4000E728   bucket DL emit
    22 dl_segment_begin                0x4000B2DC   segment begin / cursor init
    23 dl_frame_consume                0x400086F0   consume records -> subwalk
    24 dl_frame_seal                   0x4000A86C   seal: sentinel+sync+endlist
    25 frame_post_seal_gc              0x4000AAB4   post-seal GC
    26 dc0_retry_wait                  0x40017148   prior-DPC spin wait
    27 ring_cursor_zeroer              0x400085D4   reset write cursor
    28 vi_slot_claim_dispatch          0x40020CA4   VI slot claim
    29 fb_vi_flip_latch                0x40042BF0   VI register pusher/flip
    30 display_mode_params_install_and_vi_start 0x400422F0
    31 fb_framebuffer_vaddr_install_locked      0x40042BA0

Witnesses + counters are defined ONLY inside #ifdef IJIM_RSI130_RENDERWIT in
src/app/main.c (strongest byte-inertness: a default binary carries NO rsi130
code at all); their COUNTS are uncapped and the EXIT SUMMARY compiles only into
the variant, so a zero count is always an EXPLICIT zero ("name=0 first=-"),
never a silent absence (ring/spool law). Entry-first: no guest statement is
reordered, zero control-flow edits, zero memory-semantics edits; bodies copied
byte-for-byte. ZERO new getenv()/product knobs (build-time option only).
EXACTLY ONE insertion per function or the script fails (rc=1) so a silent miss
can never masquerade as an executed-but-absent witness.

Usage: rsi130_renderwitness.py <in_ijim_game.c> <out_ijim_game.c>
"""
import os
import sys

# (function name, expected VMA from symbols.csv, index) — indices MUST match
# RSI130_WIT_N / g_rsi130_wit_name[] in src/app/main.c.
WITS = [
    ('scene_frame_step_seal_pred',                 0x410005F4, 0),
    ('mode5_render_pump',                          0x410004A8, 1),
    ('poll_mode_progress',                         0x41000000, 2),
    ('sithRender_RenderScene',                         0x41053808, 3),
    ('select_sector_resolution',                   0x4101F0E0, 4),
    ('boot_blank_frames_render',                  0x41004E9C, 5),
    ('object_layer_clone_scaled',                  0x41003698, 6),
    ('layer_record_dispatch',                      0x41002324, 7),
    ('tile_stream_emit',                           0x400113D8, 8),
    ('actor_node_builder',                         0x40015BF4, 9),
    ('bucket_record_emit',                         0x40012100, 10),
    ('hob_model_dl_emit',                             0x40014878, 11),
    ('dl_mesh_prim_emit',                          0x4000D6AC, 12),
    ('thread_entry_loop_5',                        0x4000C4AC, 13),
    ('thread_entry_loop_6',                        0x4000F350, 14),
    ('rsp_render_state_block_build',               0x4000E46C, 15),
    ('dl_record_subwalk',                          0x40009A98, 16),
    ('dl_scissor_state_cmd_emit',                  0x4000B044, 17),
    ('frame_bucket_splicer',                       0x40008010, 18),
    ('dl_chunk_light_chain_emit',                  0x4000DC78, 19),
    ('material_stamp_pair_emit',                   0x4000ED38, 20),
    ('bucket_dl_emit',                             0x4000E728, 21),
    ('dl_segment_begin',                           0x4000B2DC, 22),
    ('dl_frame_consume',                           0x400086F0, 23),
    ('dl_frame_seal',                              0x4000A86C, 24),
    ('frame_post_seal_gc',                         0x4000AAB4, 25),
    ('dc0_retry_wait',                             0x40017148, 26),
    ('ring_cursor_zeroer',                         0x400085D4, 27),
    ('vi_slot_claim_dispatch',                     0x40020CA4, 28),
    ('fb_vi_flip_latch',                           0x40042BF0, 29),
    ('display_mode_params_install_and_vi_start',   0x400422F0, 30),
    ('fb_framebuffer_vaddr_install_locked',        0x40042BA0, 31),
]


def validate_symbols(src_path):
    """Re-derive every (name,VMA) from the sibling symbols.csv; rc=1 on drift."""
    sym_path = os.path.join(os.path.dirname(os.path.abspath(src_path)),
                            'symbols.csv')
    if not os.path.isfile(sym_path):
        print(f"[rsi130-renderwitness] ERROR symbols.csv not found beside {src_path}")
        return False
    addrs = {}
    with open(sym_path) as f:
        for line in f:
            parts = line.rstrip('\n').split(',')
            if len(parts) >= 2:
                try:
                    addrs[parts[0]] = int(parts[1], 16)
                except ValueError:
                    pass
    bad = []
    for fn, vma, idx in WITS:
        got = addrs.get(fn)
        if got is None:
            bad.append(f"{fn}: ABSENT from symbols.csv")
        elif got != vma:
            bad.append(f"{fn}: symbols.csv VMA 0x{got:X} != expected 0x{vma:X}")
    if bad:
        print("[rsi130-renderwitness] ERROR symbol drift:\n  " + "\n  ".join(bad))
        return False
    # indices must be a dense 0..N-1 permutation (array/table contract).
    if sorted(idx for _, _, idx in WITS) != list(range(len(WITS))):
        print("[rsi130-renderwitness] ERROR WITS idx set is not a dense 0..N-1 range")
        return False
    return True


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    src_path, dst_path = argv[1], argv[2]
    if not validate_symbols(src_path):
        return 1
    out = ['/* [rsi130] build-local DBG-only instrumented variant (see tool docstring) */\n',
           'void ijim_rsi130_renderwit_enter(void *ctx, int idx);\n']
    counts = {fn: 0 for fn, _, _ in WITS}
    wits_by_name = {fn: idx for fn, _, idx in WITS}
    with open(src_path) as f:
        for line in f:
            out.append(line)
            if line.startswith('RECOMP_FUNC void ') and line.rstrip().endswith('{'):
                # RECOMP_FUNC void NAME(uint8_t* rdram, recomp_context* ctx) {
                head = line[len('RECOMP_FUNC void '):].rstrip()[:-1]
                name = head.split('(')[0].strip()
                idx = wits_by_name.get(name)
                if idx is not None and '(uint8_t* rdram' in line:
                    out.append('    ijim_rsi130_renderwit_enter((void*)ctx, %d);'
                               ' /*[rsi130-renderwit]*/\n' % idx)
                    counts[name] += 1
    with open(dst_path, 'w') as f:
        f.writelines(out)
    total = sum(counts.values())
    print(f"[rsi130-renderwitness] insertions_total={total}/{len(WITS)} " + " ".join(
        f"{fn}={c}" for fn, c in counts.items()))
    bad = {fn: c for fn, c in counts.items() if c != 1}
    if bad:
        print(f"[rsi130-renderwitness] ERROR expected exactly 1 insertion each, "
              f"got {counts}")
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
