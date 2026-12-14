/* ijim_v2 — Phase-1b ENTRY: measured/cited boot model (lane v2EntryWireW1).
 *
 * Establishes the guest initial register/CP0/memory state consumed by the
 * EntryPoint-successor walk. EVERY value is either (a) established from cited
 * evidence — the pinned retail ROM instruction stream (ijim.z64 md5
 * 70de1eab508596b6bbefd168b5d07194, EntryPoint at file offset 0x1000, 76 B,
 * DUAL-SPAN law file_off = ram - 0x7FFFF400), the measured faithful-emulation
 * fixture scripts/arestrace_lane/tables_primary1800b/tlb_writes.csv (writer
 * RA columns), or cited hardware references — or (b) declared UNKNOWN and
 * installed at a NEUTRAL value that the walk provably never consumes as an
 * input (each walk target's read-set was verified body-by-body against the
 * generated C).
 *
 * The pinned N64Recomp fork DOES NOT contain EntryPoint's own compiled body
 * (SHN_ABS symbol; fork analysis failure "Unhandled branch in EntryPoint at
 * 0x40000408", reproduced by this lane in gen-exp/), so the three CP0 writes
 * inside EntryPoint (0x8000040C/410/41C) cannot be executed as generated
 * code. This module installs their EFFECTS through the exec-core routed CP0
 * hooks where routed (Context reg4, Index reg0) and declares the Wired reg6
 * write (value 1 @0x8000040C) UNSATISFIABLE on this substrate: reg6 is
 * outside the measured routed set (ijim_exec_cp0.h) and ijim_exec_cp0_put()
 * refuses it — the lane PROVES that refusal instead of inventing a bypass.
 * Declared workaround (mission-sanctioned): the walk target — the first
 * observable CP0 TLBWI commit and its field-by-field comparison — does not
 * depend on Wired (Wired only bounds ares' Random/TLBWR range; the boot
 * stream seq 1..32 contains zero TLBWR ops).
 *
 * ROM-decoded EntryPoint transfer window (this lane's decode of the pinned
 * ROM, matches the fork's callees and the measured writer RA columns):
 *   0x80000400 lui $sp,0x803f / 0x80000404 ori $sp,0xfff0  => sp=0x803FFFF0
 *   0x80000408 addiu $t0,1 ; 0x8000040C mtc0 $t0,Wired(6)  [UNSATISFIABLE]
 *   0x80000410 mtc0 $zero,Context(4)                       [staged, reg4]
 *   0x80000414 jal 0x80000880 (entry_point_init_pass; ra=0x8000041C)
 *   0x8000041C mtc0 $zero,Index(0)                         [staged, reg0]
 *   0x80000420..430 a0=0x007FE000 a1=0x40000000 a2=0 a3=0x00400000
 *   0x80000434 jal 0x80000F08 (guest_proc4_80000f08; ra=0x8000043C)
 *   0x8000043C..444 lui/ori $t0=0x4000044C ; jr $t0        [registry transfer]
 */
#ifndef IJIM_V2_ENTRY_BOOTMODEL_H
#define IJIM_V2_ENTRY_BOOTMODEL_H

#include <stdint.h>

/* Canonical (KUSEG) initial register values installed by the boot model. */
#define IJIM_ENTRY_BOOT_SP        0x403FFFF0u /* ROM lui/ori (0x803FFFF0 canon) */
#define IJIM_ENTRY_BOOT_RA_PASS1  0x4000041Cu /* jal #0x880 return; == measured writer_ra seq 1-31 */
#define IJIM_ENTRY_BOOT_RA_MAP0   0x4000043Cu /* jal #0xF08 return; == measured writer_ra seq 32     */
#define IJIM_ENTRY_BOOT_ARG_PAGEMASK 0x007FE000u /* ROM 0x80000420/424 */
#define IJIM_ENTRY_BOOT_ARG_ENTRYHI  0x40000000u /* ROM 0x80000428     */
#define IJIM_ENTRY_BOOT_ARG_LO0PA    0x00000000u /* ROM 0x8000042C     */
#define IJIM_ENTRY_BOOT_ARG_LO1PA    0x00400000u /* ROM 0x80000430     */
#define IJIM_ENTRY_BOOT_JR_TARGET    0x4000044Cu /* ROM 0x8000043C..444 */

/* Boot-model provenance table entry (printed verbatim by the witness suite
 * and reproduced in the forensic report — one row per initial-state item). */
typedef struct {
    const char *item;       /* what it is (register / CP0 reg / memory)      */
    const char *value_hex;  /* installed value (hex text) or "UNKNOWN"       */
    int       known;        /* 0 = declared UNKNOWN, neutral install         */
    const char *cite;       /* evidence citation (ROM pc, fixture, ares)     */
} ijim_entry_bootstate_row_t;

/* Full table (terminator item=NULL). */
const ijim_entry_bootstate_row_t *ijim_entry_bootstate_table(void);

/* Install the boot model onto the bound context + routed CP0 (call AFTER
 * ijim_exec_init() + ijim_exec_context_bind()). `pass` selects the call
 * boundary: 0 = pre entry_point_init_pass (sets sp/ra/Context; Index not
 * yet written), 1 = pre guest_proc4_80000f08 (adds Index=0 + a0..a3 args).
 * Idempotent. Wired reg6 is NEVER staged (documented above). */
void ijim_entry_install_boot_state(int pass);

#endif /* IJIM_V2_ENTRY_BOOTMODEL_H */
