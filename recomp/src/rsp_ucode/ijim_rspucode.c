/* ijim_v2 — [ri70] rsp_ucode scaffolding tables + pure functions. Header
 * carries the law; this file carries ONLY const data and total pure
 * functions (no state, no IO, no engine calls). See ijim_rspucode.h.       */
#include "rsp_ucode/ijim_rspucode.h"

#include <string.h>

const char IJIM_RI70_UCODE_MD5[33] = "4d01bdd1c8e13aa45128816de7e73803";
const char IJIM_RI70_TBL_MD5[33]   = "2b8520a78336aa926b52c52fedfef3ee";
const uint32_t IJIM_RI70_BREAK_IMAGE_OFF[3] = { 0x1104u, 0x1FD8u, 0x2C64u };
const uint32_t IJIM_RI70_GEOMGEN_TITLE_MODES[4] = { 15u, 18u, 24u, 27u };

/* ------------------------- cop0 $0-$F mirror ---------------------------
 * Citations verified against read-only ~/git_repos/ares (same laws as the
 * pinned frozen copies cited by ijim_rspexec_core.c PROV[] rows).          */
static const ijim_rspucode_cop0_desc COP0[IJIM_RSPUCODE_COP0_COUNT] = {
 {"SP_MEM_ADDR",   0, "ares n64/rsp/io.cpp:13-17 dma.current pbus|region",
                    "ares n64/rsp/io.cpp:84-88 latch bits(3,11)+bit12 region"},
 {"SP_DRAM_ADDR",  0, "ares n64/rsp/io.cpp:19-22 current.dramAddress",
                    "ares n64/rsp/io.cpp:90-93 latch bits(3,23) clamp :92"},
 {"SP_RD_LEN",     0, "ares n64/rsp/io.cpp:24-29 length/count/skip",
                    "ares n64/rsp/io.cpp:95-105 arm full.read+dmaTransferStart"},
 {"SP_WR_LEN",     0, "ares n64/rsp/io.cpp:24-29 length/count/skip",
                    "ares n64/rsp/io.cpp:107-118 arm full.write (+DP FIFO path)"},
 {"SP_STATUS",     0, "ares n64/rsp/io.cpp:31-49 compose +forceSynchronize",
                    "ares n64/rsp/io.cpp:120-148 pair law; halt-clear bit0&!bit1 :122; SET_SIG2=write-bit14 :141-142"},
 {"SP_DMA_FULL",   0, "ares n64/rsp/io.cpp:51-55 full.any()",
                    "ares n64/rsp/io.cpp:150-152 read-only no-op write"},
 {"SP_DMA_BUSY",   0, "ares n64/rsp/io.cpp:56-59 busy.any()",
                    "ares n64/rsp/io.cpp:154-156 read-only no-op write"},
 {"SP_SEMAPHORE",  0, "ares n64/rsp/io.cpp:61-66 read-then-set +forceSync",
                    "ares n64/rsp/io.cpp:158-162 write clears"},
 {"DPC_START",     1, "ares n64/rdp/io.cpp:3-8 start latch read",
                    "ares n64/rdp/io.cpp:73-76 latch only when !startValid; always startValid=1 (ucode gates with andi 0x400 on c0$B reads [sa66] C3)"},
 {"DPC_END",       1, "ares n64/rdp/io.cpp:10-14 end read",
                    "ares n64/rdp/io.cpp:78-86 end&~7; if startValid current=start,startValid=0; flushCommands"},
 {"DPC_CURRENT",   1, "ares n64/rdp/io.cpp CURRENT read (advances AT END-kick io.cpp:82)",
                    "RO (ares n64/rdp/io.cpp:99-118 RO block)"},
 {"DPC_STATUS",    1, "ares n64/rdp/io.cpp:19-32 bits incl ready bit7",
                    "ares n64/rdp/io.cpp:88-97 xfc source/freeze/flush/clock-reset"},
 {"DPC_CLOCK",     1, "ares n64/rdp/io.cpp CLOCK read",
                    "RO; reset via STATUS bit9 (io.cpp:96 window)"},
 {"DPC_BUFBUSY",   1, "ares n64/rdp/io.cpp:99-118 RO block",
                    "RO; our model answers 0 per DECLARED row dpc.pipeline_counters"},
 {"DPC_PIPEBUSY",  1, "ares n64/rdp/io.cpp:99-118 RO block",
                    "RO; our model answers 0 per DECLARED row dpc.pipeline_counters"},
 {"DPC_TMEMBUSY",  1, "ares n64/rdp/io.cpp:99-118 RO block",
                    "RO; our model answers 0 per DECLARED row dpc.pipeline_counters"},
};

const ijim_rspucode_cop0_desc *ijim_rspucode_cop0(int idx)
{
    if (idx < 0 || idx >= IJIM_RSPUCODE_COP0_COUNT) return 0;
    return &COP0[idx];
}

/* --------------------------- dispatch ---------------------------------- */
int ijim_rspucode_class(uint32_t w0) { return (int)(w0 >> 30); }

static uint32_t hw_at(const uint8_t tbl[IJIM_RI70_TBL_SIZE], unsigned byte_off)
{
    /* big-endian halfword in the resident DMEM[0,0xEC) blob */
    return ((uint32_t)tbl[byte_off] << 8) | (uint32_t)tbl[byte_off + 1u];
}

uint32_t ijim_rspucode_low_addr(const uint8_t tbl[IJIM_RI70_TBL_SIZE], int tag, int *found)
{
    unsigned off = 0xB6u + (unsigned)tag * 2u;      /* lhu v0,0xB6(v1) law   */
    if (found) *found = (off + 1u < IJIM_RI70_TBL_SIZE && tag <= 0x0A);
    if (off + 1u >= IJIM_RI70_TBL_SIZE) return 0;
    return hw_at(tbl, off);
}

uint32_t ijim_rspucode_high_addr(const uint8_t tbl[IJIM_RI70_TBL_SIZE], int tag, int *found)
{
    if (tag < 0xB4 || tag > 0xBF) { if (found) *found = 0; return 0; }
    unsigned off = 0xCCu + (unsigned)(tag - 0xB4) * 2u; /* CC+(t-B4)*2 law   */
    if (found) *found = (off + 1u < IJIM_RI70_TBL_SIZE);
    return hw_at(tbl, off);
}

uint32_t ijim_rspucode_movemem_sub(const uint8_t tbl[IJIM_RI70_TBL_SIZE], int i)
{
    if (i < 0 || i > 3) return 0;
    return hw_at(tbl, 0xE4u + (unsigned)i * 2u);     /* subtable @E4         */
}

/* Slot table: tags, two-source/lane-only names ([sa66] C3 GLideN64 agreement
 * set marked "+"; B6/B7/BB name-unresolved), kinds, tokens, audited targets.
 * Targets are MEASURED halfwords from ROM[TBL_OFF,+0xEC) (asserted by test).
 *
 * [dr71] MISSION-D ADJUDICATION (evidence: docs/rspDrainS71_impl_2026-11-22.md
 * §Mission D; raw-byte walk artifact $IJIM_RUNS/rspDrainRuns/mission_d.txt):
 * B6 (handler IMEM 0x1A6C = ROM file 0x3881C) and B7 (0x1A64 = file 0x38814)
 * are PREFIX-TRUNCATED ENTRY POINTS into the SAME straight-line audited block
 * whose other entries are already IJIM_RSPUCODE_IMPL: every one of them is
 * `j IMEM 0x1060` (the audited SP_MEM_ADDR/SP_DRAM_ADDR/SP_RD_LEN upload
 * helper at file 0x37E10, i.e. fully-cited DMA law) with a distinct delay-slot
 * ALU word (B7 file 0x38818 = 0x02B4A825 OR, B6 file 0x38820 = 0x02B4A824 AND),
 * followed by the shared tail that reaches MOVEWORD+(BC, already IMPL) at file
 * 0x38824. Effect classes inside both walks: DMEM load/store + j to the
 * audited helper ONLY -- NO cop0 write, NO DP packet authorship, NO unmodelled
 * opcode. They were additionally DISPATCH-WITNESSED once each under capture-
 * class replay of the pinned bytes while the epoch still closed SIG2-complete
 * (tests/rsp_exec/test_rx_drain PART 1). Naming stays UNRESOLVED (no invented
 * domain meaning); their trap_token strings are RETAINED as observer
 * vocabulary because src/rsp_exec keeps monitoring those coordinates whether
 * or not this table calls them traps. BB (0x1A7C) STAYS TRAPPING: same block,
 * but ZERO dispatch hits in the corpus, so its settling quantity is exactly
 * "first witnessed dispatch landing on IMEM 0x1A7C"; BE stays a provenance
 * trap ("never emitted by title" -- a hit would mean our corpus is incomplete,
 * which is precisely when parking beats executing).                          */
static const ijim_rspucode_slot_t SLOTS[] = {
 {0x00, "SNOOP_RESUME",        IJIM_RSPUCODE_IMPL,           0,                              0x1020},
 {0x01, "MOVEMEM+SUBMODES",    IJIM_RSPUCODE_IMPL,           0,                              0x1C90},
 {0x02, "SET_DLIST_ADDR",      IJIM_RSPUCODE_IMPL,           0,                              0x1D18},
 {0x03, "NOP_SINK",            IJIM_RSPUCODE_IMPL_NOP_SINK,  0,                              0x1060},
 {0x04, "NOP_SINK",            IJIM_RSPUCODE_IMPL_NOP_SINK,  0,                              0x1060},
 {0x05, "GEOMETRY_GEN",        IJIM_RSPUCODE_IMPL_TITLE_MODES_ONLY, "TRAP-RSPCMD-GEOMGEN-OFFMODE", 0x1A5C},
 {0x06, "DL",                  IJIM_RSPUCODE_IMPL,           0,                              0x1750},
 {0x07, "BRANCHDL",            IJIM_RSPUCODE_IMPL,           0,                              0x1768},
 {0x08, "NOP_SINK",            IJIM_RSPUCODE_IMPL_NOP_SINK,  0,                              0x1060},
 {0x09, "NOP_SINK",            IJIM_RSPUCODE_IMPL_NOP_SINK,  0,                              0x1060},
 {0x0A, "NOP_SINK",            IJIM_RSPUCODE_IMPL_NOP_SINK,  0,                              0x1060},
 {0xB4, "QUAD+",               IJIM_RSPUCODE_IMPL,           0,                              0x1B40},
 {0xB5, "JUMPDL+",             IJIM_RSPUCODE_IMPL,           0,                              0x1068},
 {0xB6, "UNRESOLVED_B6",       IJIM_RSPUCODE_IMPL,           "TRAP-RSPCMD-B6-UNRESOLVED",    0x1A6C},
 {0xB7, "UNRESOLVED_B7",       IJIM_RSPUCODE_IMPL,           "TRAP-RSPCMD-B7-UNRESOLVED",    0x1A64},
 {0xB8, "ENDDL+",              IJIM_RSPUCODE_IMPL,           0,                              0x1774},
 {0xB9, "OTHERMODE+",          IJIM_RSPUCODE_IMPL,           0,                              0x17CC},
 {0xBA, "OTHERMODE2+",         IJIM_RSPUCODE_IMPL,           0,                              0x17DC},
 {0xBB, "UNRESOLVED_BB",       IJIM_RSPUCODE_UNRESOLVED_TRAP,"TRAP-RSPCMD-BB-UNRESOLVED",    0x1A7C},
 {0xBC, "MOVEWORD+",           IJIM_RSPUCODE_IMPL,           0,                              0x1A74},
 {0xBD, "NOP_SINK",            IJIM_RSPUCODE_IMPL_NOP_SINK,  0,                              0x1060},
 {0xBE, "NEVER_EMITTED",       IJIM_RSPUCODE_NAMED_TRAP,     "TRAP-RSPCMD-BE-NEVER-EMITTED", 0x1AF8},
 {0xBF, "TRI1+",               IJIM_RSPUCODE_IMPL,           0,                              0x1B20},
};
#define N_SLOTS ((int)(sizeof SLOTS / sizeof SLOTS[0]))

const ijim_rspucode_slot_t *ijim_rspucode_slot(int tag)
{
    for (int i = 0; i < N_SLOTS; i++)
        if (SLOTS[i].tag == tag) return &SLOTS[i];
    return 0;
}

static const char OUTSIDE_TOKEN[] = "TRAP-RSPCMD-TAG-OUTSIDE-AUDITED-DISPATCH";
const char *ijim_rspucode_outside_token(void) { return OUTSIDE_TOKEN; }

/* Distinct TRAP tokens authored in the table above + the catch-all:
 * GEOMGEN-OFFMODE, B6, B7, BB, BE, OUTSIDE = 6. */
const int IJIM_RSPUCODE_TRAP_TOKEN_COUNT = 6;

int ijim_rspucode_geomgen_mode_implemented(uint32_t mode)
{
    for (unsigned i = 0; i < IJIM_RI70_GEOMGEN_TITLE_MODE_COUNT; i++)
        if (IJIM_RI70_GEOMGEN_TITLE_MODES[i] == mode) return 1;
    return 0;
}

/* --------------------- C4 SIG-before-break verifier --------------------- */
static uint32_t be32_at(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

int ijim_rspucode_sig_at_break(const uint8_t *img, uint32_t brk_off, uint32_t *k_out)
{
    if (brk_off < 0x10u || brk_off + 4u > IJIM_RI70_UCODE_SIZE) return -1;
    const uint32_t brk = be32_at(img + brk_off);
    const uint32_t ori = be32_at(img + brk_off - 0x10u);
    const uint32_t mtw = be32_at(img + brk_off - 0x0Cu);
    const uint32_t n1  = be32_at(img + brk_off - 0x08u);
    const uint32_t n2  = be32_at(img + brk_off - 0x04u);
    if (brk != 0x0000000Du) return -1;                    /* SPECIAL funct d */
    if (n1 != 0u || n2 != 0u) return -1;                  /* nop padding     */
    unsigned rt_o = (ori >> 16) & 31u;
    if ((ori >> 26) != 0x0Du || ((ori >> 21) & 31u) != 0u || rt_o == 0u)
        return -1;                                        /* ori rt,$0,K     */
    if ((mtw >> 26) != 0x10u || ((mtw >> 21) & 31u) != 4u ||
        ((mtw >> 11) & 31u) != 4u || ((mtw >> 16) & 31u) != rt_o)
        return -1;                                        /* mtc0 $4, same rt*/
    if (k_out) *k_out = ori & 0xFFFFu;
    return 1;
}

/* ------------------------------ MD5 -------------------------------------
 * Compact RFC 1321 implementation (algorithm is standard; written here so
 * the identity assertions live inside this tested component).              */
typedef struct { uint32_t a,b,c,d; uint64_t bits; uint8_t buf[64]; size_t nl; } md5_ctx;

static const uint32_t MD5_K[64] = {
 0xd76aa478u,0xe8c7b756u,0x242070dbu,0xc1bdceeeu,0xf57c0fafu,0x4787c62au,0xa8304613u,0xfd469501u,
 0x698098d8u,0x8b44f7afu,0xffff5bb1u,0x895cd7beu,0x6b901122u,0xfd987193u,0xa679438eu,0x49b40821u,
 0xf61e2562u,0xc040b340u,0x265e5a51u,0xe9b6c7aau,0xd62f105du,0x02441453u,0xd8a1e681u,0xe7d3fbc8u,
 0x21e1cde6u,0xc33707d6u,0xf4d50d87u,0x455a14edu,0xa9e3e905u,0xfcefa3f8u,0x676f02d9u,0x8d2a4c8au,
 0xfffa3942u,0x8771f681u,0x6d9d6122u,0xfde5380cu,0xa4beea44u,0x4bdecfa9u,0xf6bb4b60u,0xbebfbc70u,
 0x289b7ec6u,0xeaa127fau,0xd4ef3085u,0x04881d05u,0xd9d4d039u,0xe6db99e5u,0x1fa27cf8u,0xc4ac5665u,
 0xf4292244u,0x432aff97u,0xab9423a7u,0xfc93a039u,0x655b59c3u,0x8f0ccc92u,0xffeff47du,0x85845dd1u,
 0x6fa87e4fu,0xfe2ce6e0u,0xa3014314u,0x4e0811a1u,0xf7537e82u,0xbd3af235u,0x2ad7d2bbu,0xeb86d391u };
static const uint8_t MD5_S[64] = {
 7,12,17,22, 7,12,17,22, 7,12,17,22, 7,12,17,22,
 5, 9,14,20, 5, 9,14,20, 5, 9,14,20, 5, 9,14,20,
 4,11,16,23, 4,11,16,23, 4,11,16,23, 4,11,16,23,
 6,10,15,21, 6,10,15,21, 6,10,15,21, 6,10,15,21 };

static void md5_block(md5_ctx *c, const uint8_t *p)
{
    uint32_t m[16];
    for (int i = 0; i < 16; i++)
        m[i] = (uint32_t)p[i*4] | ((uint32_t)p[i*4+1] << 8) |
               ((uint32_t)p[i*4+2] << 16) | ((uint32_t)p[i*4+3] << 24);
    uint32_t A=c->a,B=c->b,C=c->c,D=c->d;
    for (int i = 0; i < 64; i++) {
        uint32_t f; int g;
        if (i < 16)      { f = (B & C) | (~B & D);        g = i; }
        else if (i < 32) { f = (D & B) | (~D & C);        g = (5*i + 1) & 15; }
        else if (i < 48) { f = B ^ C ^ D;                 g = (3*i + 5) & 15; }
        else             { f = C ^ (B | ~D);              g = (7*i) & 15; }
        f += A + MD5_K[i] + m[g];
        A = D; D = C; C = B;
        B += (f << MD5_S[i]) | (f >> (32 - MD5_S[i]));
    }
    c->a += A; c->b += B; c->c += C; c->d += D;
}

void ijim_rspucode_md5_hex(const void *data, size_t len, char out[33])
{
    static const char hexd[] = "0123456789abcdef";
    md5_ctx c = { 0x67452301u, 0xefcdab89u, 0x98badcfeu, 0x10325476u, 0, {0}, 0 };
    const uint8_t *p = (const uint8_t *)data;
    c.bits = (uint64_t)len * 8u;
    while (len >= 64) { md5_block(&c, p); p += 64; len -= 64; c.nl += 64; }
    memcpy(c.buf, p, len);
    c.buf[len] = 0x80;
    memset(c.buf + len + 1, 0, 63 - len); /* total pad to <=56 handled below */
    if (len > 55) {
        /* zero the tail beyond what memset covered? memset above wrote past
         * into fixed 64-byte buf only when len<=63; handle both cases:     */
        memset(c.buf + len + 1, 0, 64 - (len + 1));
        md5_block(&c, c.buf);
        memset(c.buf, 0, 56);
    }
    for (int i = 0; i < 8; i++) c.buf[56+i] = (uint8_t)(c.bits >> (8*i));
    md5_block(&c, c.buf);
    uint32_t v[4] = { c.a, c.b, c.c, c.d };
    for (int i = 0; i < 16; i++) {
        uint8_t byte = (uint8_t)(v[i >> 2] >> (8 * (i & 3)));
        out[i*2] = hexd[byte >> 4]; out[i*2+1] = hexd[byte & 15];
    }
    out[32] = 0;
}
