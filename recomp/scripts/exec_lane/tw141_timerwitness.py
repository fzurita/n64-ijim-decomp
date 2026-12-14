#!/usr/bin/env python3
"""timerWakeS141 [tw141] disclosed DBG-ONLY corpus variant generator.

Produces an INSTRUMENTED COPY of gen/recomp/ijim_game.c into a build-local path
(committed gen/** is NEVER touched; default builds never run this script) with
EXACTLY ONE first-inside-body witness call per named guest body:

    RECOMP_FUNC void NAME(uint8_t* rdram, recomp_context* ctx) {
        ijim_tw141_timerwit_enter((void*)ctx, IDX);  /*[tw141-timerwit]*/  <-- inserted
        ... untouched ROM-lifted body ...

This is the SAME mechanism [is24]/[vp108]/[jp127]/[rsi134] established (see
docs/joyPadPollS127_impl_2026-11-22.md §1, docs/renderWits134_impl_2026-11-22.md):
entry-first, zero control-flow edits, zero memory-semantics edits, bodies
copied byte-for-byte, and EXACTLY ONE insertion per function or the script
fails rc=1 so a silent miss can never masquerade as an executed-but-absent
witness.

WHY these bodies (the pacing-timer park wall of docs/eepChainS136_impl_2026-11-22.md
§5, adjudicated in docs/timerWakeS141_impl_2026-11-23.md): the wall question is
WHERE an OSTimer expiry disappears — L1 the Compare/Count domain of the re-arm
arithmetic, L2 the frame-exit/alias-resume pairing, or L3 a lost send-wake. The
set below covers the whole causal chain in ONE instrument:

    0  guest_raw8_80040e60            0x40040E60  ROM osSetTimer twin (arms
        OSTimer.when +0x10/+0x14, repute +0x08/+0x0C, mq +0x18, msg +0x1C)
    1  timer_list_walk_guarded        0x400420E8  sorted insert into __osTimerList
    2  guest_proc2_80042074           0x40042074  the arm-COMPARE helper: disables
        ints, osGetCount(), writes __osTimerTime, __osSetCompare(count + when)
    3  guest_proc1_80042270           0x40042270  __osSetCompare = mtc0 Compare
        (the ONLY architectural Compare write besides the ISR's ack RMW)
    4  guest_proc0_80041efc           0x40041EFC  the ROM timer-LIST SERVICE
        (__osTimerInterrupt twin): walks __osTimerList, fires expired timers via
        sync_release(mq,msg,0), re-arms compare, sets compare=0 on empty
    5  guest_proc0_8003c908           0x4003C908  the ISR dispatcher extent that
        contains the IP7 leg @L_4003C920 (mfc0/mtc0 Compare ack + event post 0x18)
    6  os_event_message_post          0x4003CC04  EVENT_TAB poster (slot = tab+a0)
    7  sync_release                   0x40040A80  osSendMesg twin (the POST)
    8  sync_acquire                   0x400408E0  osRecvMesg twin (the PARK)
    9  os_thread_pop                  0x4003CE34  wake step 1: dequeue a waiter
    10 os_start_thread                0x40041B80  wake step 2: make it runnable
    11 guest_proc1_80036db0           0x40036DB0  the boot-delay OSTimer arm site
    12 ai_dma_handshake_once_service  0x4003BF80  the pad/event daemon's timer wait
    13 event_gate_service_daemon      0x40002D8C  the pad/event service daemon
    14 thread_int4_8003b2e0           0x4003B2E0  osEepromLongWrite (the pacing
        loop that owns the park cell: write -> osSetTimer -> osRecvMesg)
    15 si_pad_read_txn_cycle          0x4003E560  downstream pad body (T4)
    16 joybus_readpad_cmd_cycle       0x4003BD60  downstream pad body (T4)
    17 eeprom_save_buffer_load 0x41004BDC  downstream gate (T4)
    18 eeprom_max_level_unlock_save      0x41004300  downstream gate (T4)
    19 eeprom_async_writer_thread            0x41004D78  downstream gate (T4)
    20 res_load_by_name               0x410006C0  downstream gate (T4)
    21 poll_mode_progress             0x41000000  the renderer-mode gate (T4)
    22 thread_entry_loop_15           0x400425D8  the ROM's TIMER/EVENT THREAD
        loop: sync_acquire(mq = 0xC($t0), msg = sp+0x2C, flags = 1 BLOCK) at
        0x4004262C, then in one branch jal 0x40041EFC (the timer service) at
        0x40042768. This is the ONLY caller of the timer service in the corpus,
        so L2 (does the service thread ever run again?) is read directly here.
    23 resume_site_40042634           0x40042634  that same loop's post-recv
        RESUME extent (a thread that parked inside the recv above re-enters
        here) — separates "never parked" from "parked and never woken".
    24 branch_head_40042620           0x40042620  that same loop's back-edge
        head (re-arms the recv) — counts loop iterations after the last raise.
    25 os_thread_suspend_park         0x4003CCEC  THE PARK PRIMITIVE (called by
        sync_acquire @0x40040940 with a0 = the queue, and by 8 other blocking
        sites; ra identifies the caller). Park counts taken here are exact,
        where the K_RECV BLOCK-path classification is only a proxy.
    26 resume_site_40040948           0x40040948  the WAKE RE-ENTRY of that park.
        Here the ROM itself re-tests word(mq+8) (message count, `lw $t2,0x8($t1)'
        @0x4004094C) and re-parks through L_40040914 when it is still 0. A sender
        increments that count BEFORE waking the waiter, so a re-entry with count
        0 is a SPURIOUS wake — the "pacing wait returned without its message"
        class. A thread that re-parks never passes sync_acquire's entry again,
        so nothing else in this instrument can see these cycles.
    27 resume_site_40040914           0x40040914  the re-park edge taken when
        that re-test fails.
    28 main_fn_4003c8d0               0x4003C8D0  the body that actually carries
        the IP7/Timer leg (mfc0/mtc0 Compare ack @0x4003C920 immediately followed
        by `jal 0x4003CC04; addiu $a0,0x18' = the OS_EVT_COP0 post). NOTE the
        sibling extent guest_proc0_8003c908 (index 5) does NOT carry the ack and
        measures ZERO — the two must not be conflated.
    29 os_thread_enqueue              0x4003CDEC  THE WAKE INSERT. The event
        post's wake tail is `os_thread_pop(mq)' then `os_thread_enqueue(
        __osRunQueue=0x400479F8, popped_tcb)' — a priority insert on word(tcb+4).
        It rewrites ONLY link cells (list+0, tcb+0, tcb+8), never word(tcb+0x10)
        (state) and not the parked tcb's mq link, so BOTH the state/qcell edge
        witness AND the os_start_thread witness are structurally BLIND to it;
        K_ENQ is the only direct witness of "was the popped waiter re-linked
        runnable, and where in the run list". Its wake is gated at 0x4003CC88
        (`lw $t3,0($t2); beq $t3,$zero,skip': head->next==0 SKIPS the tail).
    30 msgq_init                     0x4003C430  osCreateMesgQueue: stores
        &__osThreadTail (0x400479F0) into mq+0 (mtqueue) and mq+4 (fullqueue).
        THIS libultra generation terminates wait lists on that sentinel, so an
        mq that never passed through msgq_init has mtqueue==0, and the sender
        gate `if (mq->mtqueue->next != 0)' (matched sendmesg.c:576) can never
        fire for a sole waiter — the lost wake this lane adjudicates. Witness
        prints mtqueue BEFORE the create for the three watched queues.

Indices MUST match the TW141_K_* enum in src/app/main.c. Witness callbacks +
UNCAPPED counters are unconditional there; all snapshots and the EXIT SUMMARY
readout compile only under -DIJIM_TW141_TIMERWIT, so the DEFAULT product binary
is byte-unaffected and a zero count is always an EXPLICIT zero, never a silent
absence (ring/spool law: instruments state their own caps).

Usage: tw141_timerwitness.py <in_ijim_game.c> <out_ijim_game.c>
"""
import sys

# (function name, index) — index must match TW141_K_* in src/app/main.c.
WITS = [
    ('guest_raw8_80040e60', 0),
    ('timer_list_walk_guarded', 1),
    ('guest_proc2_80042074', 2),
    ('guest_proc1_80042270', 3),
    ('guest_proc0_80041efc', 4),
    ('guest_proc0_8003c908', 5),
    ('os_event_message_post', 6),
    ('sync_release', 7),
    ('sync_acquire', 8),
    ('os_thread_pop', 9),
    ('os_start_thread', 10),
    ('guest_proc1_80036db0', 11),
    ('ai_dma_handshake_once_service', 12),
    ('event_gate_service_daemon', 13),
    ('thread_int4_8003b2e0', 14),
    ('si_pad_read_txn_cycle', 15),
    ('joybus_readpad_cmd_cycle', 16),
    ('eeprom_save_buffer_load', 17),
    ('eeprom_max_level_unlock_save', 18),
    ('eeprom_async_writer_thread', 19),
    ('res_load_by_name', 20),
    ('poll_mode_progress', 21),
    ('thread_entry_loop_15', 22),
    ('resume_site_40042634', 23),
    ('branch_head_40042620', 24),
    ('os_thread_suspend_park', 25),
    ('resume_site_40040948', 26),
    ('resume_site_40040914', 27),
    ('main_fn_4003c8d0', 28),
    ('os_thread_enqueue', 29),
    ('msgq_init', 30),
]


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    src_path, dst_path = argv[1], argv[2]
    out = ['/* [tw141] build-local DBG-only instrumented variant (see tool docstring) */\n',
           'void ijim_tw141_timerwit_enter(void *ctx, int idx);\n']
    counts = {fn: 0 for fn, _ in WITS}
    with open(src_path) as f:
        for line in f:
            out.append(line)
            for fn, idx in WITS:
                if (line.startswith('RECOMP_FUNC void ' + fn + '(uint8_t* rdram')
                        and line.rstrip().endswith('{')):
                    out.append('    ijim_tw141_timerwit_enter((void*)ctx, %d);'
                               ' /*[tw141-timerwit]*/\n' % idx)
                    counts[fn] += 1
                    break
    with open(dst_path, 'w') as f:
        f.writelines(out)
    print("[tw141-timerwitness] insertions=" + " ".join(
        f"{fn}={c}" for fn, c in counts.items()))
    bad = {fn: c for fn, c in counts.items() if c != 1}
    if bad:
        print(f"[tw141-timerwitness] ERROR expected exactly 1 insertion each, "
              f"got {counts}")
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
