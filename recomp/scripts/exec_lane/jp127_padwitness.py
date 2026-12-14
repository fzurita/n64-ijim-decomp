#!/usr/bin/env python3
"""joyPadPollS126->S127 [jp127] disclosed DBG-ONLY corpus variant generator.

Produces an INSTRUMENTED COPY of gen/recomp/ijim_game.c into a build-local path
(committed gen/** is NEVER touched; default builds never run this script) with
EXACTLY ONE first-inside-body witness call per named guest input-stack body:

    RECOMP_FUNC void NAME(uint8_t* rdram, recomp_context* ctx) {
        ijim_jp127_padwit_enter((void*)ctx, IDX);  /*[jp127-padwit]*/  <-- inserted
        ... untouched ROM-lifted body ...

Names/indices (addresses re-derived from gen/recomp/symbols.csv at authoring
time; the script matches on NAME only and fails if any name is missing):

    0  si_pad_read_txn_cycle             0x4003E560
    1  joybus_readpad_cmd_cycle          0x4003BD60
    2  joybus_pad_response_unpack        0x4003BDEC
    3  joybus_readpad_cmd_table_fill     0x4003BE94
    4  joybus_status_cmd_cycle           0x4003BCB0
    5  joybus_status_cmd_table_fill      0x4003C1C0
    6  pad_press_record_author           0x40002A50
    7  pad_controllers_reset_all         0x40002C94
    8  pad_records_pump                  0x40002F9C
    9  pad_gate_msgq_init               0x400032BC
    10 pad_pak_eeprom_sector_reset_attempt 0x4003EA1C
    11 sync_acquire                      0x400408E0  (the ROM's osRecvMesg twin:
        witness also tallies per-message-queue entries and how many found the
        queue EMPTY on the BLOCK path = "parked blocked on <mq>" evidence)
    12 event_gate_service_daemon         0x40002D8C  (owns joybus_*_cmd_cycle +
        joybus_pad_response_unpack: the pad service daemon)
    13 thread_entry_loop                 0x400026E0  (calls si_pad_read_txn_cycle)
    14 ai_system_dma_set                 0x400411C0  (the SI register programmer:
        stores SI_ADDR@A4800000 + PIF ADR idx1/idx4 — our devwin arm trigger)
    15 si_transfer_busy_test             0x40041270  (SI_STATUS busy probe = the
        SI-window READ records)
    16 guest_proc1_80036db0              0x40036DB0  (the pad_gate_msgq_init
        CALLER: the guest's pad-subsystem init leg)
    17 ai_dma_handshake_once_service     0x4003BF80  (holds the ROM timer wait
        the pad daemon parks in: sync_acquire at 0x4003C04C, return 0x4003C050)
    18 guest_raw8_80040e60               0x40040E60  (the timer-insert + walk)
    19 guest_proc0_80041efc              0x40041EFC  (timer-list service caller)
    20 timer_list_walk_guarded           0x400420E8  (__osTimerInterrupt twin)
    21 thread_int4_8003b2e0              0x4003B2E0  (the other timer-insert caller)
    22 __osSiGetAccess        0x40040F90  (SI access-queue take,
        queue 0x4006AD38: the gate every SI transaction crosses)
    23 __osSiRelAccess              0x40040FD4  (its give)

Witnesses are defined unconditionally in src/app/main.c (is24/vp108 precedent);
their COUNTS are uncapped, and their EXIT SUMMARY is compiled only into the
IJIM_JP127_PADWIT variant, so the DEFAULT product binary is byte-unaffected and
a zero count is always an EXPLICIT zero, never a silent absence (ring/spool law:
instruments state their own caps). Entry-first: no guest statement is reordered,
zero control-flow edits, zero memory-semantics edits; bodies copied byte-for-
byte. EXACTLY ONE insertion per function or the script fails (rc=1) so a silent
miss can never masquerade as an executed-but-absent witness.

Usage: jp127_padwitness.py <in_ijim_game.c> <out_ijim_game.c>
"""
import sys

# (function name, index) — index must match JP127_PADWIT_* in src/app/main.c.
WITS = [
    ('si_pad_read_txn_cycle', 0),
    ('joybus_readpad_cmd_cycle', 1),
    ('joybus_pad_response_unpack', 2),
    ('joybus_readpad_cmd_table_fill', 3),
    ('joybus_status_cmd_cycle', 4),
    ('joybus_status_cmd_table_fill', 5),
    ('pad_press_record_author', 6),
    ('pad_controllers_reset_all', 7),
    ('pad_records_pump', 8),
    ('pad_gate_msgq_init', 9),
    ('pad_pak_eeprom_sector_reset_attempt', 10),
    ('sync_acquire', 11),
    # [jp127] leg-2 additions: name the STATE GATE around the zero-execution
    # SI bodies (daemon that owns them, the thread loop that calls the txn
    # cycle, and the SI register programmer + its busy probe).
    ('event_gate_service_daemon', 12),
    ('thread_entry_loop', 13),
    ('ai_system_dma_set', 14),
    ('si_transfer_busy_test', 15),
    ('guest_proc1_80036db0', 16),
    # [jp127] leg-3 additions: the STATE GATE itself. Measured default leg shows
    # event_gate_service_daemon parked on its stack msgq with ra=0x4003C050,
    # i.e. INSIDE ai_dma_handshake_once_service's ROM timer wait; these rows
    # settle whether the ROM timer machinery runs at all, and whether the SI
    # access lock (queue 0x4006AD38) is ever taken.
    ('ai_dma_handshake_once_service', 17),
    ('guest_raw8_80040e60', 18),
    ('guest_proc0_80041efc', 19),
    ('timer_list_walk_guarded', 20),
    ('thread_int4_8003b2e0', 21),
    ('__osSiGetAccess', 22),
    ('__osSiRelAccess', 23),
]


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    src_path, dst_path = argv[1], argv[2]
    out = ['/* [jp127] build-local DBG-only instrumented variant (see tool docstring) */\n',
           'void ijim_jp127_padwit_enter(void *ctx, int idx);\n']
    counts = {fn: 0 for fn, _ in WITS}
    with open(src_path) as f:
        for line in f:
            out.append(line)
            for fn, idx in WITS:
                if (line.startswith('RECOMP_FUNC void ' + fn + '(uint8_t* rdram')
                        and line.rstrip().endswith('{')):
                    out.append('    ijim_jp127_padwit_enter((void*)ctx, %d);'
                               ' /*[jp127-padwit]*/\n' % idx)
                    counts[fn] += 1
                    break
    with open(dst_path, 'w') as f:
        f.writelines(out)
    print("[jp127-padwitness] insertions=" + " ".join(
        f"{fn}={c}" for fn, c in counts.items()))
    bad = {fn: c for fn, c in counts.items() if c != 1}
    if bad:
        print(f"[jp127-padwitness] ERROR expected exactly 1 insertion each, "
              f"got {counts}")
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
