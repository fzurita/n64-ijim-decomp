/* src/app/witness_buffer_wb550.h — [witnessBufferWB550] WB BATCHED-IO LAW LEAF.
 *
 * Pure decision kernel for the owner-requested throughput fix: heavy
 * instrumented legs ran at ~1.40 M t/s against 23-28 M t/s plain-engine
 * because the FRE witness macro forced a fflush(stdout) PER LINE (~400M
 * write() syscalls of ~60 B each across TL_deep's 25 GB stdout). The fix is
 * transport-side ONLY: stdout rides a big heap block buffer, and delivery
 * cadence is keyed to SIMULATED CLOCK at the campaign's pre-existing lawful
 * service boundaries — never host wall-clock (SIMULATED-CLOCK LAW).
 *
 * This header carries the three pure constants + the due-predicate so BOTH
 * the shipped composition root (src/app/main.c) and the ctest twin
 * (tests/test_witness_buffer_flush_law_wb550.c) evaluate the SAME law; the
 * test additionally demonstrates the buffering mechanics end-to-end on
 * tmpfile pairs. Zero guest state participates in any decision here.
 *
 * BYTE-IDENTITY ARGUMENT (the WB2 deliverable): stdio preserves emission
 * order WITHIN each stream regardless of flush policy, and declared-leg
 * capture sends stdout and stderr to SEPARATE files (tl-leg lineage:
 * `>"$LEGDIR/stdout.log" 2>"$LEGDIR/stderr.log"`), so per-stream bytes are
 * invariant to WHEN the bytes travel. Every place that swaps fd routing
 * mid-death ([termAJ370] death_ledger_flush dup2(2,1)) already brackets the
 * swap with explicit fflushes, so buffered bytes can never ride the wrong
 * fd. Proof-by-leg: A/B old-vs-new streams cmp byte-equal (impl doc).
 *
 * CRASH-LOSS SEMANTICS CHANGED DELIBERATELY AND ON PURPOSE: under the old
 * per-line policy a SIGKILL lost <=1 unwritten line of banner text; now it
 * can lose up to one buffer interval. Accepted this turn because twins
 * compare common prefixes and every cap/timeout/death path self-flush
 * (tick_cap_stop "deliver pre-cap bytes", death_ledger_flush leading pair,
 * every named-refusal exit site keeps its explicit fflush, and exit()
 * drains stdio on all normal exits). Disclosed in
 * docs/witnessBufferWB550_impl_2026-11-28.md.
 */
#ifndef IJIM_WITNESS_BUFFER_WB550_H
#define IJIM_WITNESS_BUFFER_WB550_H

#include <stdint.h>

/* Heap arena installed under stdout by main() via setvbuf(_IOFBF). Sized to
 * the dispatch brief (~32 MB); fill-driven glibc write() batches then carry
 * ~5e5 lines per syscall instead of one syscall per ~60 B line. If malloc
 * fails the install is skipped and libc defaults apply — throughput only,
 * correctness NEVER depends on the big buffer. */
#define WB_IO_STDOUT_BUF_BYTES (32u << 20)   /* 33,554,432 heap bytes */

/* STDERR POLICY (documented deviation inside the brief's own escape hatch):
 * stderr KEEPS the libc default (_IONBF, immediate). Receipts: measured
 * TL_deep_ptamladder stream volumes are stdout 25,186,315,800 B vs stderr
 * 31,748,602 B (~800:1) — the observation tax lives entirely on the FRE
 * stdout channel; live-tail tooling convention watches stderr DURING boots
 * (armed banners, [dwDW393]/[zjZJ504] witnesses, tickbound chatter); and
 * abort()/assert paths do NOT flush stdio, so buffering stderr would risk
 * losing the assert text that leg forensics grep for (tl_leg.sh assert.txt
 * / sigsegv.txt extraction). With _IONBF there is never anything pending on
 * stderr, so the boundary edge flushes STDOUT only. All pre-existing
 * fflush(stderr) sites stay as harmless belt-and-suspenders anchors. */

/* Sentinel meaning "this process has not flushed at a boundary yet": the
 * FIRST lawful boundary always delivers, so startup banners surface within
 * one boot-phase interval exactly like the old policy did. */
#define WB_IO_NEVER UINT64_C(0xFFFFFFFFFFFFFFFF)

/* Tick-keyed delivery cadence. The carrier hook is the maxTicksHO338
 * boundary sequence itself (tick_cap_check call sites: BOUNDARY 1 step-loop,
 * BOUNDARY 2 mid-body-quantum which fires once per charge-settle quantum =
 * IJIM_BLKCHG_QUANTUM_TICKS = 8 guest ticks, rs48-warp-chunk, idle-pump-jump,
 * devwin-mmio-charge, boot-preload-dma) — far denser than the <=~1e4-tick
 * requirement, so this INTERVAL gates how OFTEN those dense edges actually
 * pay an fflush, bounding live-tail staleness at ~47 ms wall even at the
 * heavy-instrument rate of ~1.4 M t/s (~2.6 ms at plain-engine rates) while
 * amortizing writes by ~7500x at the measured deep-leg density (~7 B/tick =>
 * ~450 KB accumulated per interval). Keyed ONLY to ijim_clock_now(): zero
 * host-time participation in any decision.
 * [winStdioFlushWP577] PLATFORM PARAMETER: on Windows host legs each due-edge
 * fflush is one WriteFile syscall whose cost is set by the CAPTURE DESTINATION
 * — measured 2026-11-29: stage dir Y:\ is SMB (\\unraid\cache_drive), tens of
 * ms per write regardless of size; rp2 operands fire ~2250 due-edges -> ~180 s
 * of pure flush tax against Linux's ~7 s total (legs wbase_rp2 218 s vs
 * rp2A ~7 s; microbench wp577_stdio_microbench.sh drain-write receipts). The
 * _WIN32 interval therefore runs 16x wider: same simulated-clock law, same
 * stream bytes (cadence never adds/reorders content — proven byte-equal legs
 * docs/winStdioFlushWP577_impl_2026-11-29.md), fewer but larger batches; the
 * unconditional safety points (tick_cap_stop pre-cap delivery, named refusals,
 * death_ledger_flush, VEH crash flush, exit() drain) are NOT gated by this
 * constant and still deliver at every real forensic event. Live-tail staleness
 * widens accordingly (<=~0.75 s wall-equivalent at the heavy-instrument rate);
 * accepted for host legs where streams are analysed post-hoc. */
#if defined(_WIN32)
#define WB_IO_FLUSH_INTERVAL_TICKS UINT64_C(1048576)   /* 16 x Linux cadence */
#else
#define WB_IO_FLUSH_INTERVAL_TICKS UINT64_C(65536)
#endif

/* Due predicate. The simulated clock is monotonic, so the unsigned delta is
 * exact; equal ticks are NOT due (no churn inside a shared-tick burst). */
static inline int wb_io_due(uint64_t now, uint64_t last)
{
    if (last == WB_IO_NEVER) return 1;                    /* first boundary */
    return (now - last) >= WB_IO_FLUSH_INTERVAL_TICKS;
}

#endif /* IJIM_WITNESS_BUFFER_WB550_H */
