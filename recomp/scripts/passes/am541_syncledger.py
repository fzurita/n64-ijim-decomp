#!/usr/bin/env python3
"""attractSyncAM541 [am541] disclosed DBG-ONLY sync-ledger corpus variant generator.

Produces an INSTRUMENTED COPY of gen/recomp/ijim_game.c into a build-local path
(committed gen/** is NEVER touched; default builds never run this script) with
EXACTLY ONE first-inside-body witness call per named guest body:

    RECOMP_FUNC void NAME(uint8_t* rdram, recomp_context* ctx) {
        ijim_am541_syncwit_enter((void*)ctx, IDX);  /*[am541-syncwit]*/  <-- inserted
        ... untouched ROM-lifted body ...

This is the SAME mechanism [is24]/[vp108]/[jp127]/[rsi134]/[tw141]/[pq152]
established: entry-first, zero control-flow edits, zero memory-semantics edits,
bodies copied byte-for-byte, and EXACTLY ONE insertion per function or the script
fails rc=1 so a silent miss can never masquerade as an executed-but-absent witness.

WHY these bodies (the post-logo ALL-PARKED-NO-WAKER wall adjudicated in
docs/postLogoHandoffPH539_impl_2026-11-28.md, whose named next-lane hypothesis is
"instrument the sync_release side of sync_acquire(sync_base+0x2c/0x28) right after
scene_teardown_sync").  The matched Tier-1 C corpus (READ-ONLY PRIMARY AUTHORITY)
shows the post-logo forward path is attract-movie + drive-ring entangled through
libultra message queues (sync_acquire == osRecvMesg, sync_release == osSendMesg).
The set below covers the whole causal chain in ONE paired ledger:

     0  osRecvMesg (era rom-match-20261211 name; frozen-era: sync_acquire)
         0x400408E0  the ACQUIRE / PARK: a0=mq, a1=msg-slot, a2=flags.
         Blocks when mq->validCount==0.  Body word stream byte-identical to
         the frozen-era sync_acquire body (scan-verified [regenPromoteAdj]).
     1  osSendMesg (frozen-era: sync_release)
         0x40040A80  the RELEASE / POST: a0=mq, a1=msg, a2=flags.
         Increments validCount + wakes mtq.  Word stream likewise identical.
     2  drive_sync_wait_result       0x40005DC8  the drive-ring wait: a0=sync_base;
         body is osRecvMesg(sync_base+0x2c, sync_base+0x28, 1) then returns
         *(sync_base+0x28).  Witness records sync_base so the queue cell
         (sync_base+0x2c) is derived at arm time, NOT guessed.
     3  eeprom_async_writer_thread          0x41004D78  the pri-4 pump spawned by
         eeprom_async_task_start: a0=req_ptr (== &base_p_410b4f44).  Its loop head
         is drive_sync_wait_result(*req_ptr) -> sync_acquire(task_release_guard
         _c13c=0x4006C13C,0,1) -> SI reads -> heap_free -> sync_release(guard).
     4  drive_ring_xfer_request      0x41006100  the SYNCHRONOUS drive-dir ring
         transfer initiator (post_open->post_read->post_close) called from
         frontend_canvas_init:161 with &base_p_410baee8.
     5  eeprom_async_task_start         0x41004994  spawns eeprom_async_writer_thread via
         engine_task_alloc_thunk(4,0x400,9,&eeprom_async_writer_thread,&base_p_410b4f44)
         + engine_mutex_create()->0x4006C13C + engine_task_start.
     6  scene_teardown_sync          0x41098428  the logo-exit teardown (the
         attract teardown + era_ctx_destructor + drive_mount_release), the LAST
         lawful pipeline event band per PH539.
     7  eeprom_async_task_stop  0x410049F0  the teardown's attract-movie
         teardown (called from scene_teardown_sync:60) — the release-side of the
         attract-movie context the pump is coupled to.

Indices MUST match the AM541_K_* enum in src/app/main.c.  Witness callbacks +
UNCAPPED counters are unconditional there; all snapshots and the EXIT SUMMARY
readout compile only under -DIJIM_AM541_SYNCLEDGER, so the DEFAULT product binary
is byte-unaffected and a zero count is always an EXPLICIT zero, never a silent
absence (ring/spool law: instruments state their own caps).

Usage: am541_syncledger.py <in_ijim_game.c> <out_ijim_game.c>
"""
import sys

# (function name, index) — index must match AM541_K_* in src/app/main.c.
# [regenPromoteAdj] indices 0/1 rebind to the era rom-match-20261211 retail
# names for the IDENTICAL bodies (same VA+size, word streams scan-identical);
# enum names AM541_K_ACQUIRE/RELEASE and all ledger semantics unchanged.
WITS = [
    ('osRecvMesg', 0),
    ('osSendMesg', 1),
    ('drive_sync_wait_result', 2),
    ('eeprom_async_writer_thread', 3),
    ('drive_ring_xfer_request', 4),
    ('eeprom_async_task_start', 5),
    ('scene_teardown_sync', 6),
    ('eeprom_async_task_stop', 7),
]


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    src_path, dst_path = argv[1], argv[2]
    out = ['/* [am541] build-local DBG-only sync-ledger instrumented variant (see tool docstring) */\n',
           'void ijim_am541_syncwit_enter(void *ctx, int idx);\n']
    counts = {fn: 0 for fn, _ in WITS}
    with open(src_path) as f:
        for line in f:
            out.append(line)
            for fn, idx in WITS:
                if (line.startswith('RECOMP_FUNC void ' + fn + '(uint8_t* rdram')
                        and line.rstrip().endswith('{')):
                    out.append('    ijim_am541_syncwit_enter((void*)ctx, %d);'
                               ' /*[am541-syncwit]*/\n' % idx)
                    counts[fn] += 1
                    break
    with open(dst_path, 'w') as f:
        f.writelines(out)
    print("[am541-syncledger] insertions=" + " ".join(
        f"{fn}={c}" for fn, c in counts.items()))
    bad = {fn: c for fn, c in counts.items() if c != 1}
    if bad:
        print(f"[am541-syncledger] ERROR expected exactly 1 insertion each, "
              f"got {counts}")
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
