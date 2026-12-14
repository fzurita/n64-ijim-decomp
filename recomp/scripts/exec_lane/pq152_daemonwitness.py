#!/usr/bin/env python3
"""padQWakeS152 [pq152] disclosed DBG-ONLY corpus variant generator.

Produces an INSTRUMENTED COPY of gen/recomp/ijim_game.c into a build-local path
(committed gen/** is NEVER touched; default builds never run this script) with
EXACTLY ONE first-inside-body witness call per named guest body:

    RECOMP_FUNC void NAME(uint8_t* rdram, recomp_context* ctx) {
        ijim_pq152_daemonwit_enter((void*)ctx, IDX);  /*[pq152-daemonwit]*/  <-- inserted
        ... untouched ROM-lifted body ...

This is the SAME mechanism [is24]/[vp108]/[jp127]/[rsi134]/[tw141] established
(docs/joyPadPollS127_impl_2026-11-22.md, docs/renderWits134_impl_2026-11-22.md,
docs/timerWakeS141_impl_2026-11-23.md): entry-first, zero control-flow edits,
zero memory-semantics edits, bodies copied byte-for-byte, and EXACTLY ONE
insertion per function or the script fails rc=1 so a silent miss can never
masquerade as an executed-but-absent witness.

WHY these bodies (the stranded pad/event daemon of docs/../att149 static report
+ docs/timerWakeS141_impl_2026-11-23.md §4): the ROM's OWN quiesce site
`event_gate_idle_stop_thread` @0x40003234 (the image's only osStopThread site)
stopped tcb 0x40054580 while it was parked inside `ai_dma_handshake_once_service`
(= osContInit), and the paired restart `event_gate_reset_start_thread`
@0x40003290 has no witness of ever running, so everything posterior to
osContInit's boot-delay park (SI access queue, __osEepromTimerQ, the whole pad
chain) never executed. The question this instrument answers in ONE leg:
WHO called the stop, did the restart run, and where is that caller now.

    0  event_gate_idle_stop_thread       0x40003234  THE STOP SITE (matched
        rom_build/src/matching/main/event_gate_idle_stop_thread.c: waits the
        daemon's in-service latch 0x40054D51, sets 0x40054D52=1,
        os_stop_thread(0x40054580)). Caller identity (ra) + both latches + the
        daemon's state/qcell/saved-pc are snapshotted here.
    1  event_gate_reset_start_thread     0x40003290  THE RESTART SITE (matched
        event_gate_reset_start_thread.c: 0x40054D52=0; os_start_thread(0x40054580)).
        Its exec_count is the mission's decisive number.
    2  os_stop_thread                    0x40041CD0  libultra osStopThread twin:
        records a0 + word(a0+0x10) state BEFORE (1 STOPPED/2 RUNNABLE/4 RUNNING/
        8 WAITING) + ra + running tcb.
    3  os_start_thread                   0x40041B80  libultra osStartThread twin:
        the ONLY primitive that can revive a STOPPED thread. Rows whose a0 is the
        daemon tcb discriminate "spawned" (ra inside guest_proc0_80002ef4) from
        "restarted" (ra=0x400032B0, the return site of jal 0x40041B80 @0x400032A8).
    4  guest_raw5_800058f8               0x400058F8  DRIVE WRAPPER B: matched
        main/guest_raw5_800058f8.c is `stop; work(guest_raw3_80005ae0); restart`
        (with a `case 2: if (arg1>=4) return 10;` EARLY RETURN that skips the
        restart). a0==0 falls back to the device selector word 0x40056B5C.
    5  guest_raw6_80005858               0x40005858  DRIVE WRAPPER A: same
        bracket around drive_workbuf_copy_tag_dispatch. Both wrappers are the
        only callers of the stop/restart pair outside thread_entry_loop_2.
    6  guest_raw3_80005ae0               0x40005AE0  wrapper B's inner work
    7  drive_workbuf_copy_tag_dispatch   0x40005A08  wrapper A's inner work
    8  thread_entry_loop_2               0x40005520  the third caller of BOTH
        sites (per the static census it is also the daemon's own service-loop
        callee): if the restart only lives behind the daemon's own loop, a
        stopped daemon can never restart itself -> self-referential quiesce.
    9  pad_gate_msgq_init                0x400032BC  the daemon creator leg
        (docs/joyPadPollS127_impl_2026-11-22.md: runs early, ~823,582)
    10 guest_proc0_80002ef4              0x40002EF4  osCreateThread(entry
        0x40002D8C, pri 0x76) @0x80002F70 + osStartThread(0x40054580) @0x80002F78
    11 event_gate_service_daemon         0x40002D8C  the daemon body (entry only)
    12 ai_dma_handshake_once_service     0x4003BF80  osContInit: parks FIRST in
        the 500 ms boot-delay recv (0x8003C048) and creates __osEepromTimerQ as
        its LAST statement (jal msgq_init @0x8003C0D4)
    13 msgq_init                          0x4003C430 osCreateMesgQueue: every
        create is recorded; a0 == 0x40068558 (__osEepromTimerQ) is THE creation
        event whose absence this lane is built around.
    14 joybus_status_cmd_table_fill      0x4003C1C0  __osPackRequestData = the
        first body POSTERIOR to osContInit's boot-delay park (must stay 0 while
        the daemon is stranded)
    15 __osSiGetAccess        0x40040F90  __osSiGetAccess (SI access
        queue 0x4006AD38 take) - the gate every SI transaction crosses
    16 si_dma_resp_query_txn             0x4003BA88  __osEepStatus (matched
        libultra/io/conteepwrite/__osEepStatus.c) - the device-status query the
        EEPROM busy-wait retries
    17 guest_int3_8003b470               0x4003B470  osEepromRead (matched
        conteepread/osEepromRead.c: `while (sdata.status & 0x80)
        __osEepStatus(mq,&sdata);` = the 151,776-arm storm of
        docs/eepSerialS129_impl_2026-11-22.md)
    18 guest_int4_8003b250               0x4003B250  osEepromLongRead block loop
    19 thread_int4_8003b2e0              0x4003B2E0  osEepromLongWrite block loop
        - holds the __osEepromTimerQ pacing park (osSetTimer @0x8003B388,
        osRecvMesg(0x40068558) @0x8003B39C)
    20 guest_int3_8003b790               0x4003B790  osEepromWrite
    21 ai_system_dma_set                 0x400411C0  the SI register programmer:
        the 151,776-exec storm body this lane must adjudicate (ours-to-serve vs
        correct-under-stranding)
    22 sync_acquire                      0x400408E0  osRecvMesg twin: per-queue
        park attribution with ra + running tcb (WHERE each strand happened)
    23 sync_release                      0x40040A80  osSendMesg twin: the wake
        gate mtqueue->next != 0 is replicated for the watched queues
    24 si_pad_read_txn_cycle             0x4003E560  downstream pad body
    25 joybus_readpad_cmd_cycle          0x4003BD60  downstream pad body
    26 poll_mode_progress                0x41000000  renderer-mode gate
    27 eeprom_save_buffer_load 0x41004BDC downstream asset gate
    28 eeprom_max_level_unlock_save         0x41004300  downstream asset gate
    29 eeprom_async_writer_thread               0x41004D78  downstream asset gate
    30 res_load_by_name                  0x410006C0  downstream asset gate
    31 os_thread_yield                   0x40044BB0  the stop site's own spin
        (`while (latch51) osYieldThread();`) - COUNT ONLY (hot body: bumps a
        scalar, snapshots and prints are deliberately declined)
    32 os_thread_suspend_park            0x4003CCEC  the PARK primitive
        (__osEnqueueAndYield twin): COUNT + watched-mq tallies only (hot)
    33 guest_proc0_80041efc              0x40041EFC  __osTimerInterrupt twin (the
        service that posts the pacing/boot-delay messages)
    34 guest_raw8_80040e60               0x40040E60  osSetTimer twin (which timer
        nodes got armed, for whom: a0 = node, and the mq/msg it will post to)
    35 os_event_message_post             0x4003CC04  EVENT_TAB poster: records a0
        (the event slot offset) so "was event 24 (tab+0x18) posted" is answered
        directly rather than inferred.

    36 main_fn_40003200                  0x40003200  THE FRAME-OPEN TOKEN POSTER
        ([frameOpenTokenPosterFOTP751]: sole releaser of mq 0x40054560 per the
        matched body `if (!tbl_slot_b_40054d52) sync_release(&ro_w_40054560,0,0)`;
        reached ONLY through the callback-table dispatch because its address is an
        IMMEDIATE argument at ram 0x80002F80 (`lui $a0,0x4000` + delay-slot
        `addiu $a0,$a0,0x3200`) to jal audio_callback_slot_claim @0x80002F84 —
        zero BE-u32 pointer cells and zero j/jal targets exist for it ROM-wide).
    37 thread_entry_loop_7               0x40020D7C  the VI/frame daemon whose
        TAIL loop calls both cells of the claimed-callback table @0x40050E94, i.e.
        the poster's ONLY dispatcher; spawned by the single immediate occurrence of
        its entry address at ram 0x8001FEDC (`lui $6,0x4002/addiu $6,$6,0x0d7c`).
    38 audio_callback_slot_claim         0x40017458  the registration call itself
        (exactly ONE caller ROM-wide = 0x80002F84), so slot0 must hold the poster.

Indices MUST match the PQ152_K_* enum in src/app/main.c. Witness callbacks +
UNCAPPED counters are unconditional there; all snapshots and the EXIT SUMMARY
readout compile only under -DIJIM_PQ152_DAEMONWIT, so the DEFAULT product binary
is byte-unaffected and a zero count is always an EXPLICIT zero, never a silent
absence (ring/spool law: instruments state their own caps).

Usage: pq152_daemonwitness.py <in_ijim_game.c> <out_ijim_game.c>
"""
import sys

# (function name, index) — index must match PQ152_K_* in src/app/main.c.
WITS = [
    ('event_gate_idle_stop_thread', 0),
    ('event_gate_reset_start_thread', 1),
    ('os_stop_thread', 2),
    ('os_start_thread', 3),
    ('guest_raw5_800058f8', 4),
    ('guest_raw6_80005858', 5),
    ('guest_raw3_80005ae0', 6),
    ('drive_workbuf_copy_tag_dispatch', 7),
    ('thread_entry_loop_2', 8),
    ('pad_gate_msgq_init', 9),
    ('guest_proc0_80002ef4', 10),
    ('event_gate_service_daemon', 11),
    ('ai_dma_handshake_once_service', 12),
    ('msgq_init', 13),
    ('joybus_status_cmd_table_fill', 14),
    ('__osSiGetAccess', 15),
    ('si_dma_resp_query_txn', 16),
    ('guest_int3_8003b470', 17),
    ('guest_int4_8003b250', 18),
    ('thread_int4_8003b2e0', 19),
    ('guest_int3_8003b790', 20),
    ('ai_system_dma_set', 21),
    ('sync_acquire', 22),
    ('sync_release', 23),
    ('si_pad_read_txn_cycle', 24),
    ('joybus_readpad_cmd_cycle', 25),
    ('poll_mode_progress', 26),
    ('eeprom_save_buffer_load', 27),
    ('eeprom_max_level_unlock_save', 28),
    ('eeprom_async_writer_thread', 29),
    ('res_load_by_name', 30),
    ('os_thread_yield', 31),
    ('os_thread_suspend_park', 32),
    ('guest_proc0_80041efc', 33),
    ('guest_raw8_80040e60', 34),
    ('os_event_message_post', 35),
    # ---- [frameOpenTokenPosterFOTP751] observational extension (indices MUST
    # match the extended PQ152_K_* enum in src/app/main.c): the frame-open token
    # POSTER, its ONLY dispatcher, and its registration call.
    ('main_fn_40003200', 36),
    ('thread_entry_loop_7', 37),
    ('audio_callback_slot_claim', 38),
]


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    src_path, dst_path = argv[1], argv[2]
    out = ['/* [pq152] build-local DBG-only instrumented variant (see tool docstring) */\n',
           'void ijim_pq152_daemonwit_enter(void *ctx, int idx);\n']
    counts = {fn: 0 for fn, _ in WITS}
    with open(src_path) as f:
        for line in f:
            out.append(line)
            for fn, idx in WITS:
                if (line.startswith('RECOMP_FUNC void ' + fn + '(uint8_t* rdram')
                        and line.rstrip().endswith('{')):
                    out.append('    ijim_pq152_daemonwit_enter((void*)ctx, %d);'
                               ' /*[pq152-daemonwit]*/\n' % idx)
                    counts[fn] += 1
                    break
    with open(dst_path, 'w') as f:
        f.writelines(out)
    print("[pq152-daemonwitness] insertions=" + " ".join(
        f"{fn}={c}" for fn, c in counts.items()))
    bad = {fn: c for fn, c in counts.items() if c != 1}
    if bad:
        print(f"[pq152-daemonwitness] ERROR expected exactly 1 insertion each, "
              f"got {counts}")
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
