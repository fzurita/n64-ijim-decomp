/* ijim_rspexec IPU: pinned-faithful instruction slot execution.
 *
 * Port law: every semantic below is transcribed from the cited bodies in
 * interpreter-ipu.cpp (line refs per operation), the major dispatch
 * interpreter.cpp:49-117, the SPECIAL/REGIMM/SCC/VU maps in
 * interpreter.cpp:118-257, and the decode validity maps in decoder.cpp.
 * Vector-unit execution (COP2/LWC2/SWC2 datapath) is OUT OF SCOPE for this
 * lane and REFUSES by name (provenance row vec.execution) — fabricating an
 * accumulator result would be Rung-3 material.
 *
 * Pinned quirks deliberately mirrored (frozen fork = authoritative):
 *  - SPECIAL_INVALID executes as SRLV(rd, rs, rs) (interpreter-ipu.cpp:
 *    182-184 + interpreter.cpp:119-186 map).
 *  - BGEZAL/BLTZAL set $ra UNCONDITIONALLY, condition or not
 *    (interpreter-ipu.cpp:28-31, 45-48).
 *  - INVALID() is an empty body (interpreter.cpp:394): a silent no-op slot.
 *  - emux X* helpers are inert with homebrewMode=false (falsify_replay
 *    README DIFF LEDGER D4): observed as no-ops.
 *  - $zero hard-wired 0 (rsp.cpp:115); u12 PC/RA wrap (rsp.hpp:352-355).
 */
#include "rsp_exec/ijim_rspexec.h"
#include "rsp_exec/ijim_rspexec_internal.h"

/* ---- helpers (all arithmetic in 32-bit guest space) -------------------- */
static uint32_t s32_(uint32_t v) { return v; }            /* bit-preserving */
#define R(n)      (RX_GPR[n])
#define SETR(n, v) do { if ((n) != 0) RX_GPR[n] = (v); } while (0) /* rsp.cpp:115 */
#define SIMM16(i) ((int32_t)(int16_t)((i) & 0xFFFFu))
#define UIMM16(i) ((uint32_t)((i) & 0xFFFFu))
#define ADDR(rs,imm) (R(rs) + (uint32_t)SIMM16(imm))   /* rs.u32 + imm       */
#define U12(v)   ((v) & 0xFFFu)                        /* rsp.hpp:352 u12    */

static void take(uint32_t target)
{
    /* rsp.hpp:355 take(u12): nextpc = u12(target); DelaySlot armed.
     * Two-stage deferral (rsp.cpp:94-104): our step() runs pc+4 first,
     * then the target. */
    RX_DELAY_TARGET = U12(target);
    RX_DELAY_PENDING = 1;
}

ijim_rspexec_rc_t rx_ipu_slot_dec(const rx_dec_t *d, uint32_t pc)
{
    const uint32_t insn = d->raw;
    const unsigned op   = d->op;
    const unsigned rs   = d->rs;
    const unsigned rt   = d->rt;
    const unsigned rd   = d->rd;
    const unsigned sa   = d->sa;
    const unsigned fn   = d->fn;
    const int32_t  imm  = d->simm;

    switch (op) {
    case 0x00: /* SPECIAL ------------------------------------------------ */
        switch (fn) {
        case 0x00: SETR(rd, s32_(R(rt) << sa)); break;             /* :126 */
        case 0x02: SETR(rd, (R(rt) >> sa)); break;                 /* :159 */
        case 0x03: SETR(rd, (uint32_t)((int32_t)R(rt) >> sa)); break; /* :150 */
        case 0x04: SETR(rd, s32_(R(rt) << (R(rs) & 31))); break;   /* :130 */
        case 0x06: SETR(rd, (R(rt) >> (R(rs) & 31))); break;       /* :162 */
        case 0x07: SETR(rd, (uint32_t)((int32_t)R(rt) >> (R(rs) & 31)));
                                                        break;     /* :154 */
        case 0x08: take(R(rs)); break;                             /* :74  */
        case 0x09: take(R(rs)); SETR(rd, U12(pc + 8)); break;      /* :69  */
        case 0x0d: /* BREAK (interpreter-ipu.cpp:54-58) */
            ijim_rspexec_break_raised();
            return IJIM_RSPEXEC_OK;
        case 0x20: case 0x21:
            SETR(rd, s32_(R(rs) + R(rt))); break;                  /* :8   */
        case 0x22: case 0x23:
            SETR(rd, s32_(R(rs) - R(rt))); break;                  /* :166 */
        case 0x24: SETR(rd, R(rs) & R(rt)); break;                 /* :12  */
        case 0x25: SETR(rd, R(rs) | R(rt)); break;                 /* :110 */
        case 0x26: SETR(rd, R(rs) ^ R(rt)); break;                 /* :174 */
        case 0x27: SETR(rd, ~(R(rs) | R(rt))); break;              /* :106 */
        case 0x2a: SETR(rd, ((int32_t)R(rs) < (int32_t)R(rt))); break; /* :134 */
        case 0x2b: SETR(rd, R(rs) < R(rt)); break;                 /* :146 */
        default: /* SPECIAL_INVALID = SRLV(rd, rs, rs) (:182-184) */
            SETR(rd, s32_(R(rs) << (R(rs) & 31))); break;
        }
        return IJIM_RSPEXEC_OK;

    case 0x01: { /* REGIMM: only BLTZ/BGEZ/BLTZAL/BGEZAL valid */
        int32_t v = (int32_t)R(rs);
        switch (rt) {
        case 0x00: if (v < 0)  take(d->btarget); break;            /* :41  */
        case 0x01: if (v >= 0) take(d->btarget); break;            /* :24  */
        case 0x10: if (v < 0)  take(d->btarget);
                   SETR(31, U12(pc + 8)); break;                   /* :45  */
        case 0x11: if (v >= 0) take(d->btarget);
                   SETR(31, U12(pc + 8)); break;                   /* :28  */
        default: break;                    /* INVALID: empty (interp:188-221) */
        }
        return IJIM_RSPEXEC_OK; }

    case 0x02: take(d->btarget); return IJIM_RSPEXEC_OK;           /* :60  */
    case 0x03: SETR(31, U12(pc + 8)); take(d->btarget);
               return IJIM_RSPEXEC_OK;                             /* :64  */
    case 0x04: if (R(rs) == R(rt)) take(d->btarget);
               return IJIM_RSPEXEC_OK;                             /* :20  */
    case 0x05: if (R(rs) != R(rt)) take(d->btarget);
               return IJIM_RSPEXEC_OK;                             /* :50  */
    case 0x06: if ((int32_t)R(rs) <= 0) take(d->btarget);
               return IJIM_RSPEXEC_OK;                             /* :37  */
    case 0x07: if ((int32_t)R(rs) > 0) take(d->btarget);
               return IJIM_RSPEXEC_OK;                             /* :33  */
    case 0x08: case 0x09:
        SETR(rt, s32_(R(rs) + (uint32_t)imm)); return IJIM_RSPEXEC_OK; /* :4 */
    case 0x0a: SETR(rt, ((int32_t)R(rs) < imm)); return IJIM_RSPEXEC_OK; /* :138 */
    case 0x0b: SETR(rt, (R(rs) < (uint32_t)(int32_t)imm));
               return IJIM_RSPEXEC_OK;                             /* :142 */
    case 0x0c: SETR(rt, R(rs) & UIMM16(insn)); return IJIM_RSPEXEC_OK; /* :16 */
    case 0x0d: SETR(rt, R(rs) | UIMM16(insn)); return IJIM_RSPEXEC_OK; /* :114 */
    case 0x0e: SETR(rt, R(rs) ^ UIMM16(insn)); return IJIM_RSPEXEC_OK; /* :178 */
    case 0x0f: SETR(rt, UIMM16(insn) << 16); return IJIM_RSPEXEC_OK; /* :94 */

    case 0x10: { /* SCC: field = insn>>21&31 (P3 §2 Correction 1 bitfield) */
        if (rs == 0x00) {              /* MFC0 (interpreter-scc.cpp:1-6) */
            uint32_t dv = ijim_rspexec_cop0_read(rd);
            if (rt) RX_GPR[rt] = dv;               /* scc:5 &rt != &r[0] */
            return IJIM_RSPEXEC_OK;
        }
        if (rs == 0x04) {              /* MTC0 (interpreter-scc.cpp:8-11) */
            ijim_rspexec_cop0_write(rd, R(rt));
            return IJIM_RSPEXEC_OK;
        }
        return IJIM_RSPEXEC_OK; }

    case 0x12:
        return rx_vu_slot(insn);

    case 0x20: SETR(rt, (uint32_t)(int8_t)rx_dmem_rd8_fast(R(rs) + (uint32_t)imm));
               return IJIM_RSPEXEC_OK;                   /* LB :78-80     */
    case 0x21: SETR(rt, (uint32_t)(int16_t)rx_dmem_rd16_fast(R(rs) + (uint32_t)imm));
               return IJIM_RSPEXEC_OK;                   /* LH :86-88     */
    case 0x23: SETR(rt, rx_dmem_rd32_fast(R(rs) + (uint32_t)imm));
               return IJIM_RSPEXEC_OK;                   /* LW :98-100    */
    case 0x24: SETR(rt, rx_dmem_rd8_fast(R(rs) + (uint32_t)imm));
               return IJIM_RSPEXEC_OK;                   /* LBU :82-84    */
    case 0x25: SETR(rt, rx_dmem_rd16_fast(R(rs) + (uint32_t)imm));
               return IJIM_RSPEXEC_OK;                   /* LHU :90-92    */
    case 0x27: SETR(rt, rx_dmem_rd32_fast(R(rs) + (uint32_t)imm));
               return IJIM_RSPEXEC_OK;                   /* LWU :102-104  */
    case 0x28: rx_dmem_wr8_fast(R(rs) + (uint32_t)imm, R(rt)); return IJIM_RSPEXEC_OK; /* :118 */
    case 0x29: rx_dmem_wr16_fast(R(rs) + (uint32_t)imm, R(rt)); return IJIM_RSPEXEC_OK; /* :122 */
    case 0x2b: rx_dmem_wr32_fast(R(rs) + (uint32_t)imm, R(rt)); return IJIM_RSPEXEC_OK; /* :170 */

    case 0x32: return rx_lwc2_slot(insn);  /* LWC2 vector loads (lane W1)   */
    case 0x3a: return rx_swc2_slot(insn);  /* SWC2 vector stores (lane W1)  */

    default:
        return IJIM_RSPEXEC_OK;
    }
}

ijim_rspexec_rc_t rx_ipu_slot(uint32_t insn)
{
    const uint32_t pc = RX_PC & 0xFFFu;
    rx_dec_t d;
    uint8_t op = (uint8_t)(insn >> 26);
    int32_t simm = SIMM16(insn);
    d.raw    = insn;
    d.op     = op;
    d.rs     = (uint8_t)((insn >> 21) & 31u);
    d.rt     = (uint8_t)((insn >> 16) & 31u);
    d.rd     = (uint8_t)((insn >> 11) & 31u);
    d.sa     = (uint8_t)((insn >>  6) & 31u);
    d.fn     = (uint8_t)(insn & 0x3Fu);
    d.is_vec = 0u;
    d.valid  = 1u;
    d.simm   = simm;
    d.btarget = (op == 0x02u || op == 0x03u)
                    ? ((insn << 2) & 0xFFFu)
                    : ((pc + 4u + (uint32_t)(simm << 2)) & 0xFFFu);
    return rx_ipu_slot_dec(&d, pc);
}
#undef R
#undef SETR
#undef SIMM16
#undef UIMM16
#undef ADDR
#undef U12
