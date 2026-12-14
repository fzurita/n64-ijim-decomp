/* ijim_v2 — lane rspInterpS70 [ri70]: execution-contract SCAFFOLDING for the
 * title's byte-pinned custom RSP ucode (gspF5Indi_Naboo//Indiana Jones CRC
 * class, GLideN64 GBI.cpp:77 key 0x6859BF8E matched only under WORD-SWAPPED
 * input over the pinned window; spec audit [sa66] verdicts C1-C5 banked in
 * docs/ri70_execution_contract.md).
 *
 * THIS MODULE IS COMPILE-ONLY SCAFFOLDING: pure functions over caller-owned
 * byte windows, const identity tables, named TRAP tokens, and the cop0 $0-$F
 * mirror description. It owns NO engine state, touches no bus, executes no
 * instruction, and is linked by NOTHING except its own unit suites. The
 * implementation lane wires these pieces into src/rsp_exec per the contract.
 *
 * Zero-fabrication law: every constant here is either a MEASURED ROM digest
 * (asserted by tests/rsp_ucode against IJIM_Z64_PATH) or carries a citation
 * comment to the read-only reference (~/git_repos/ares/ares/n64/**,
 * ~/opt/ultralib/include/PR/rcp.h) or an explicit DECLARED tag.
 */
#ifndef IJIM_V2_RSP_UCODE_H
#define IJIM_V2_RSP_UCODE_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ===================== pinned image identity ([sa66] C1) ================
 * Region md5 over ROM file bytes [IJIM_RI70_UCODE_OFF, +SIZE):
 *   4d01bdd1c8e13aa45128816de7e73803   (ALGORITHM: RFC 1321 MD5, FILE VALUE)
 * Dispatch-vector blob md5 over [TBL_OFF,+TBL_SIZE):
 *   2b8520a78336aa926b52c52fedfef3ee   (unique copy in full ROM)
 * Boot relocation hop: cart-side file 0x37DB0 -> guest staging ptr
 * 0x400371B0 (task-record captured words, ijim_rspexec_task.c header).     */
#define IJIM_RI70_UCODE_OFF   0x37DB0u
#define IJIM_RI70_UCODE_SIZE  0x3CA0u
#define IJIM_RI70_TBL_OFF     0x48210u
#define IJIM_RI70_TBL_SIZE    0xECu
#define IJIM_RI70_BOOT_STAGING_VA 0x400371B0u /* relocated boot-image source */

extern const char IJIM_RI70_UCODE_MD5[33];
extern const char IJIM_RI70_TBL_MD5[33];

/* Break sites as offsets INTO the pinned region image ([sa66] C4).
 * Uniform word shape at each break B:
 *   B-0x10  ori rt,$0,K      (major 0x0D, rs=0)
 *   B-0x0C  mtc0 rt->c0$4    ((w>>21)&31==4, ctrl==4; ares decoder.cpp:221)
 *   B-0x08  nop ;  B-0x04  nop ;  B+0x00  BREAK (0x0000000D, funct 0x0d)
 * K values are SP_STATUS WRITE-bit patterns (rcp.h pair law; ares rsp/io.cpp
 * :131-146): 0x1000 = SET_SIG1 (YIELDED), 0x4000 = SET_SIG2 (TASKDONE,
 * rcp.h bit14). Consumer rule C4: key completion on SIG2-at-halt; a bare
 * BREAK is never completion (ares interpreter-ipu.cpp:54-58 BREAK() sets
 * halted+BROKE and raises MI IRQ only if interruptOnBreak — no signal).     */
enum { IJIM_RI70_BREAK_YIELD = 0, IJIM_RI70_BREAK_DONE_A, IJIM_RI70_BREAK_DONE_B };
extern const uint32_t IJIM_RI70_BREAK_IMAGE_OFF[3]; /* {0x1104,0x1FD8,0x2C64} */
#define IJIM_RI70_SIG_SET_YIELDED 0x1000u  /* write bits: set signal1        */
#define IJIM_RI70_SIG_SET_TASKDONE 0x4000u /* write bits: set signal2 (bit14)*/

/* ======================= cop0 $0-$F mirror table ========================
 * Decode key: major 0x10 with switch((insn>>21)&31): case 0 MFC0, case 4
 * MTC0 (MayHalt when rd<8 && (rd&7)==4) — ares n64/rsp/decoder.cpp:217-221.
 * Routing: rd&8 ? rdp.readWord/writeWord((rd&7)<<2) : rsp.ioRead/ioWrite
 * ((rd&7)<<2) — ares n64/rsp/interpreter-scc.cpp:1-11; rt!=$zero guard
 * scc:5,:9. Citations below name the read/write laws in ares n64/rsp/io.cpp
 * ($0-$7) and n64/rdp/io.cpp ($8-$F); our port sites are
 * ijim_rspexec_cop0_read/write (ijim_rspexec_core.c:749-797).              */
typedef struct {
    const char *name;       /* canonical register name                      */
    int         rdp_window; /* 0 => ioRead/ioWrite route; 1 => rdp route     */
    const char *cite_r;     /* read-side law citation                       */
    const char *cite_w;     /* write-side law citation ("RO" allowed)       */
} ijim_rspucode_cop0_desc;
const ijim_rspucode_cop0_desc *ijim_rspucode_cop0(int idx); /* NULL idx>15   */
#define IJIM_RSPUCODE_COP0_COUNT 16

/* SP_STATUS special-cases carried by the contract (all CITED):
 *  - halt-clear transition on WRITE pattern bit0&&!bit1 -> engine RUNNING
 *    (ares rsp/io.cpp:122; our service site status_write_law +
 *    window_write32 reg==4 halt-clear branch, core.c:616-623).
 *  - running-PC READ answer is random() upstream => REFUSE-UNMODELED-STATE
 *    (ares rsp/io.cpp:171-177; port core.c:710-720).                        */

/* ============ dispatch classification ([sa66] C3 mechanism proof) =======
 * class(w0) = w0 >> 30. Low path (class 0): tag=byte3 of w0, handler half-
 * word at DMEM-resident blob offset 0xB6 + (tag<<1). High path (class 2,
 * tags B4..BF): blob offset 0xCC + ((tag-0xB4)<<1) (the "-0x9C(base)" form
 * cited in [sa66] C3). MoveMem subtable at blob offset 0xE4 (+i<<1, i<4).
 * Blob bytes = ROM[TBL_OFF,+TBL_SIZE) == resident DMEM[0x000,0xEC) after
 * the ucode's own data DMA; values are IMEM-band-tagged byte targets
 * (blob_off = value - 0x1000; PC folds via U12 per ares rsp.hpp:352).      */
int      ijim_rspucode_class(uint32_t w0);                 /* (w>>30)        */
uint32_t ijim_rspucode_low_addr(const uint8_t tbl[IJIM_RI70_TBL_SIZE], int tag, int *found);
uint32_t ijim_rspucode_high_addr(const uint8_t tbl[IJIM_RI70_TBL_SIZE], int tag, int *found);
uint32_t ijim_rspucode_movemem_sub(const uint8_t tbl[IJIM_RI70_TBL_SIZE], int i /*0..3*/);

/* Slot policy kinds — trap-not-improvise. UNRESOLVED_TRAP slots have an
 * audited handler target but NO characterized semantics yet: executing them
 * un-witnessed would be authorship by proxy, so the contract parks them on a
 * named token until the spec lane characterizes the body from banked asm.  */
typedef enum {
    IJIM_RSPUCODE_IMPL = 0,       /* organic execution under the interpreter */
    IJIM_RSPUCODE_IMPL_NOP_SINK,  /* audited skip-and-return sink @0x1060    */
    IJIM_RSPUCODE_IMPL_TITLE_MODES_ONLY, /* GEOMETRY_GEN: title modes only   */
    IJIM_RSPUCODE_UNRESOLVED_TRAP,/* B6/B7/BB naming cells                   */
    IJIM_RSPUCODE_NAMED_TRAP,     /* BE (never emitted)                      */
    IJIM_RSPUCODE_OUTSIDE_TABLE   /* any dispatch coordinate not enumerated  */
} ijim_rspucode_slot_kind_t;

typedef struct {
    int                  tag;         /* command byte (byte 3 of w0)         */
    const char          *name;        /* two-source or lane-only label; "UNRESOLVED" for naming cells */
    ijim_rspucode_slot_kind_t kind;
    const char          *trap_token;  /* non-NULL iff kind is a TRAP         */
    uint32_t             handler;     /* audited IMEM-band target            */
} ijim_rspucode_slot_t;

const ijim_rspucode_slot_t *ijim_rspucode_slot(int tag); /* NULL if outside
                                 * every audited table (=> catch-all token
                                 * via ijim_rspucode_outside_token())        */
const char *ijim_rspucode_outside_token(void);
#define IJIM_RSPUCODE_TAG_MAX 0xBFu    /* enumeration domain 0x00..0xBF      */
extern const int IJIM_RSPUCODE_TRAP_TOKEN_COUNT; /* distinct tokens in table */

/* GEOMETRY_GEN mode gate ([sa66] C5): ONLY these modes are title-authored:
 * {15,18,24,27}. Mode field extraction itself is NOT claimed here (the
 * caller supplies the already-decoded value); anything else MUST park on
 * TRAP-RSPCMD-GEOMGEN-OFFMODE. Non-title modes are Naboo-marked upstream —
 * staging them here would be inventing opcode meaning.                     */
int ijim_rspucode_geomgen_mode_implemented(uint32_t mode); /* 1|0           */
#define IJIM_RI70_GEOMGEN_TITLE_MODE_COUNT 4
extern const uint32_t IJIM_RI70_GEOMGEN_TITLE_MODES[4];

/* ============ task-record DMEM reader offsets ([sa66] C3/C5) ============
 * FC0 word0 (type-label ambiguity preserved per RSP-TASKTYPE-LAYOUT),
 * FD0 overlay DRAM address word (`lw $5,0xFD0($0)` <-> GLideN64 RSP.cpp
 * DMEM[0xFD0] probe), FD4/FD8/FDC further record fields read/written
 * in-blob. Reader body exists: ijim_rspexec_task_record_read reads raw[12]
 * @FC0; these constants let the implementation lane name fields without
 * renaming the NAMED UNKNOWN.                                             */
#define IJIM_RI70_REC_FC0 0xFC0u
#define IJIM_RI70_REC_FD0 0xFD0u
#define IJIM_RI70_REC_FD4 0xFD4u
#define IJIM_RI70_REC_FD8 0xFD8u
#define IJIM_RI70_REC_FDC 0xFDCu

/* ================= Mission-B timing ruling (contract §8) ================
 * No invented cycle accounting. Synchronous drain policy with a HARD named
 * instruction cap; DECLARED constant (no cited epoch length exists yet for
 * this ucode — first implementation leg must re-size from observed max
 * instructions-at-break and keep the cap as runaway guard only). Exhaustion
 * produces the named refusal token below via rx_refuse(); it NEVER silently
 * truncates an epoch.                                                       */
#define IJIM_RSPUCODE_STEP_CAP        (1u << 22) /* DECLARED slots          */
#define IJIM_RSPUCODE_STEP_CAP_TOKEN  "RSP-STEP-CAP"

/* ===================== break/SIG ordering verifier ======================
 * Pure check over the pinned region image bytes (IJIM_RI70_UCODE_SIZE):
 * verifies the uniform C4 word shape at image offset `brk_off` and returns
 * K (>0) or -1 on any structural mismatch.                                  */
int ijim_rspucode_sig_at_break(const uint8_t *img, uint32_t brk_off, uint32_t *k_out);

/* Minimal RFC 1321 MD5 digest to lowercase hex (ALGORITHM label in prints:
 * md5). Provided so identity assertions live inside the tested component.  */
void ijim_rspucode_md5_hex(const void *data, size_t len, char out[33]);

#ifdef __cplusplus
}
#endif
#endif /* IJIM_V2_RSP_UCODE_H */
