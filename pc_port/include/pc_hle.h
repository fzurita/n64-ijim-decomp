/* pc_hle.h — high-level-emulation device/OS surface for the PC port.
 *
 * Functions here REPLACE guest bodies that cannot be compiled as-is:
 * COP0 accesses, libultra scheduler primitives backed by host threads, and
 * RCP register doors. Original bodies that ARE matched C compile natively
 * (pc_port matched-source glob); only ASM-only bodies land here as rewrites.
 * See pc_port/src/hle/ for implementations and tools/asm_inventory.csv for
 * the full rewrite queue.
 */
#pragma once

#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- COP0 Count/Compare (source: ASM rewrites) ----------------------------
 * os_get_count (asm/nonmatchings/main/os_get_count.s):
 *     mfc0 $2, $9 ; jr $ra        -> reads COP0 Count (cycle counter / 2).
 * __osSetCompare (its asm stub): mtc0 $4, $11 -> writes COP0 Compare.
 * HLE law: a monotonic host cycle counter, scaled so Count halving matches
 * hardware (Count increments every other CPU cycle). */
uint32_t pc_hle_status_get(void);
void pc_hle_status_set(uint32_t value);
uint32_t pc_hle_count(void);
void pc_hle_set_compare(uint32_t value);
uint32_t pc_hle_get_compare(void);

/* --- Timing ---------------------------------------------------------------
 * Host wall/monotonic seconds for OS timer queues (osSetTimer HLE phase 2). */
uint64_t pc_hle_now_us(void);

/* --- FPU control register (FCR31) -------------------------------------------
 * __osSetFpcCsr exchange: $v0 := FCR31; FCR31 := $a0. The host side
 * keeps a shadow FCR31 and syncs the rounding mode (bits 1:0) into the
 * host FP environment so native FP code observes the guest setting. */
uint32_t pc_hle_fcr31_exchange(uint32_t new_value);
uint32_t pc_hle_fcr31_peek(void);

/* --- gp ($26) ---------------------------------------------------------------
 * k0_load_80000020: $gp := 0x80000020 (small-data base). Native matched
 * C does not use gp-relative addressing; the value is kept for HLE doors
 * that read it and for asm-rewrite fidelity. */
void pc_hle_set_gp(uint32_t value);
uint32_t pc_hle_get_gp(void);

void pc_hle_token_spin_advance(void);
void pc_hle_virtual_tick_add(uint64_t n);
void pc_hle_cpucharge_flush(void);
void pc_hle_charge_add(uint64_t ticks);

#ifdef __cplusplus
}
#endif
