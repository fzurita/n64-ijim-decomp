#ifndef IJIM_F5_CONSTANTS_H
#define IJIM_F5_CONSTANTS_H

/* ============================================================================
 * 1. N64 Controller Button Masks (libultra OSContPad) & Factor 5 Stick Bits
 * ============================================================================ */
#ifndef A_BUTTON
#define A_BUTTON            0x8000
#define B_BUTTON            0x4000
#define Z_TRIG              0x2000
#define START_BUTTON        0x1000
#define U_JPAD              0x0800
#define D_JPAD              0x0400
#define L_JPAD              0x0200
#define R_JPAD              0x0100
#define L_TRIG              0x0020
#define R_TRIG              0x0010
#define U_CBUTTONS          0x0008
#define D_CBUTTONS          0x0004
#define L_CBUTTONS          0x0002
#define R_CBUTTONS          0x0001
#endif

/* Virtual analog-stick directional bits synthesized by pad_buttons_with_stick_read */
#define F5_PAD_STICK_DOWN   0x100000
#define F5_PAD_STICK_UP     0x200000
#define F5_PAD_STICK_RIGHT  0x400000
#define F5_PAD_STICK_LEFT   0x800000
#define F5_PAD_LEFT         (F5_PAD_STICK_LEFT  | L_JPAD)
#define F5_PAD_RIGHT        (F5_PAD_STICK_RIGHT | R_JPAD)
#define F5_PAD_UP           (F5_PAD_STICK_UP    | U_JPAD)
#define F5_PAD_DOWN         (F5_PAD_STICK_DOWN  | D_JPAD)

/* ============================================================================
 * 2. N64 Hardware MMIO, MIPS Segments, CP0/FPU Control & libultra Constants
 * ============================================================================ */
#ifndef K0BASE
#define K0BASE              0x80000000
#define K1BASE              0xA0000000
#define K2BASE              0xC0000000
#define KDM_TO_PHYS_MASK    0x1FFFFFFF
#endif

#ifndef SR_CU1
#define SR_IE               0x00000001
#define SR_EXL              0x00000002
#define SR_IMASK            0x0000FF00
#define SR_CU1              0x20000000
#endif

#ifndef FPCSR_FS
#define FPCSR_FS            0x01000000
#define FPCSR_EV            0x00000800
#endif

#ifndef OS_PM_64K
#define OS_PM_64K           0x0001E000
#endif

#ifndef OS_VI_NTSC_CLOCK
#define OS_VI_NTSC_CLOCK    48681812
#define OS_VI_PAL_CLOCK     49656530
#define OS_VI_MPAL_CLOCK    48628316
#endif

#ifndef OS_IM_ALL
#define OS_IM_CART          0x00000800
#define OS_IM_PI            0x00100401
#define RCP_IMASK           0x003F0000
#define OS_IM_ALL           0x003FFF01
#endif

#ifndef SP_DMEM_START
#define SP_DMEM_START           0x04000000
#define SP_IMEM_START           0x04001000
#define SP_BASE_REG             0x04040000
#define SP_MEM_ADDR_REG         0x04040000
#define SP_DRAM_ADDR_REG        0x04040004
#define SP_RD_LEN_REG           0x04040008
#define SP_WR_LEN_REG           0x0404000C
#define SP_STATUS_REG           0x04040010
#define SP_PC_REG               0x04080000
#define VI_BASE_REG             0x04400000
#define VI_CONTROL_REG          (VI_BASE_REG + 0x00)
#define VI_ORIGIN_REG           (VI_BASE_REG + 0x04)
#define VI_WIDTH_REG            (VI_BASE_REG + 0x08)
#define VI_INTR_REG             (VI_BASE_REG + 0x0C)
#define VI_CURRENT_REG          (VI_BASE_REG + 0x10)
#define VI_BURST_REG            (VI_BASE_REG + 0x14)
#define VI_V_SYNC_REG           (VI_BASE_REG + 0x18)
#define VI_H_SYNC_REG           (VI_BASE_REG + 0x1C)
#define VI_LEAP_REG             (VI_BASE_REG + 0x20)
#define VI_H_START_REG          (VI_BASE_REG + 0x24)
#define VI_V_START_REG          (VI_BASE_REG + 0x28)
#define VI_V_BURST_REG          (VI_BASE_REG + 0x2C)
#define VI_X_SCALE_REG          (VI_BASE_REG + 0x30)
#define VI_Y_SCALE_REG          (VI_BASE_REG + 0x34)
#define AI_BASE_REG             0x04500000
#define AI_DRAM_ADDR_REG        (AI_BASE_REG + 0x00)
#define AI_LEN_REG              (AI_BASE_REG + 0x04)
#define AI_CONTROL_REG          (AI_BASE_REG + 0x08)
#define AI_STATUS_REG           (AI_BASE_REG + 0x0C)
#define AI_DACRATE_REG          (AI_BASE_REG + 0x10)
#define AI_BITRATE_REG          (AI_BASE_REG + 0x14)
#define PI_BASE_REG             0x04600000
#define PI_DRAM_ADDR_REG        (PI_BASE_REG + 0x00)
#define PI_CART_ADDR_REG        (PI_BASE_REG + 0x04)
#define PI_RD_LEN_REG           (PI_BASE_REG + 0x08)
#define PI_WR_LEN_REG           (PI_BASE_REG + 0x0C)
#define PI_STATUS_REG           (PI_BASE_REG + 0x10)
#define PI_BSD_DOM1_LAT_REG     (PI_BASE_REG + 0x14)
#define PI_BSD_DOM1_PWD_REG     (PI_BASE_REG + 0x18)
#define PI_BSD_DOM1_PGS_REG     (PI_BASE_REG + 0x1C)
#define PI_BSD_DOM1_RLS_REG     (PI_BASE_REG + 0x20)
#define PI_BSD_DOM2_LAT_REG     (PI_BASE_REG + 0x24)
#define PI_BSD_DOM2_PWD_REG     (PI_BASE_REG + 0x28)
#define PI_BSD_DOM2_PGS_REG     (PI_BASE_REG + 0x2C)
#define PI_BSD_DOM2_RLS_REG     (PI_BASE_REG + 0x30)
#define SI_BASE_REG             0x04800000
#define SI_DRAM_ADDR_REG        (SI_BASE_REG + 0x00)
#define SI_PIF_ADDR_RD64B_REG   (SI_BASE_REG + 0x04)
#define SI_PIF_ADDR_WR64B_REG   (SI_BASE_REG + 0x10)
#define SI_STATUS_REG           (SI_BASE_REG + 0x18)
#define LEO_BASE_REG            0x05000000
#define LEO_C2_BUFF_REG         (LEO_BASE_REG + 0x000)
#define LEO_SECTOR_BUFF_REG     (LEO_BASE_REG + 0x400)
#define LEO_STATUS_REG          (LEO_BASE_REG + 0x508)
#define LEO_BM_CTL_REG          (LEO_BASE_REG + 0x510)
#define LEO_BM_CTL_START        0x80000000
#define LEO_BM_CTL_RESET        0x10000000
#define LEO_BM_CTL_CLR_MECHA    0x01000000
#define PI_DOM1_ADDR2           0x10000000
#define PIF_RAM_START           0x1FC007C0
#define PIF_RAM_END             0x1FC007FF
#endif

/* KSEG1 (uncached) MMIO register addresses for direct hardware I/O */
#ifndef SP_MEM_ADDR_K1
#define SP_MEM_ADDR_K1          ((u32)(SP_MEM_ADDR_REG | K1BASE))
#define SP_DRAM_ADDR_K1         ((u32)(SP_DRAM_ADDR_REG | K1BASE))
#define SP_RD_LEN_K1            ((u32)(SP_RD_LEN_REG | K1BASE))
#define SP_WR_LEN_K1            ((u32)(SP_WR_LEN_REG | K1BASE))
#define SP_STATUS_K1            ((u32)(SP_STATUS_REG | K1BASE))
#define VI_CURRENT_K1           ((u32)(VI_CURRENT_REG | K1BASE))
#define AI_DRAM_ADDR_K1         ((u32)(AI_DRAM_ADDR_REG | K1BASE))
#define AI_LEN_K1               ((u32)(AI_LEN_REG | K1BASE))
#define PI_STATUS_K1            ((u32)(PI_STATUS_REG | K1BASE))
#define SI_DRAM_ADDR_K1         ((u32)(SI_DRAM_ADDR_REG | K1BASE))
#define SI_PIF_ADDR_RD64B_K1    ((u32)(SI_PIF_ADDR_RD64B_REG | K1BASE))
#define SI_PIF_ADDR_WR64B_K1    ((u32)(SI_PIF_ADDR_WR64B_REG | K1BASE))
#endif

/* libultra OSThread.state flags (PR/os_thread.h) */
#ifndef OS_STATE_STOPPED
#define OS_STATE_STOPPED        (1 << 0)
#define OS_STATE_RUNNABLE       (1 << 1)
#define OS_STATE_RUNNING        (1 << 2)
#define OS_STATE_WAITING        (1 << 3)
#endif

#ifndef OS_VI_GAMMA_ON
#define OS_VI_GAMMA_ON          0x0001
#define OS_VI_GAMMA_OFF         0x0002
#define OS_VI_GAMMA_DITHER_ON   0x0004
#define OS_VI_GAMMA_DITHER_OFF  0x0008
#define OS_VI_DIVOT_ON          0x0010
#define OS_VI_DIVOT_OFF         0x0020
#define OS_VI_DITHER_FILTER_ON  0x0040
#define OS_VI_DITHER_FILTER_OFF 0x0080
#endif

#ifndef OS_EVENT_COUNTER
#define OS_EVENT_COUNTER    3
#define OS_EVENT_SP         4
#define OS_EVENT_SI         5
#define OS_EVENT_AI         6
#define OS_EVENT_VI         7
#define OS_EVENT_PI         8
#define OS_EVENT_DP         9
#define OS_EVENT_PRENMI     14
#endif

/* ============================================================================
 * 3. Factor 5 Naboo GBI / RSP / RDP Command Words
 * ============================================================================ */
#ifndef G_ENDDL
#define G_CLEARGEOMETRYMODE 0xB6000000U
#define G_SETGEOMETRYMODE   0xB7000000U
#define G_ENDDL             0xB8000000U
#define G_TEXTURE           0xBB000000U
#define G_TEXRECT           0xE4000000U
#define G_RDPLOADSYNC       0xE6000000U
#define G_RDPPIPESYNC       0xE7000000U
#define G_RDPTILESYNC       0xE8000000U
#define G_RDPFULLSYNC       0xE9000000U
#define G_SETSCISSOR        0xED000000U
#define G_SETPRIMDEPTH      0xEE000000U
#define G_LOADTLUT          0xF0000000U
#define G_SETTILESIZE       0xF2000000U
#define G_LOADBLOCK         0xF3000000U
#define G_SETTILE           0xF5000000U
#define G_FILLRECT          0xF6000000U
#define G_SETFILLCOLOR      0xF7000000U
#define G_SETFOGCOLOR       0xF8000000U
#define G_SETBLENDCOLOR     0xF9000000U
#define G_SETPRIMCOLOR      0xFA000000U
#define G_SETENVCOLOR       0xFB000000U
#define G_SETCOMBINE        0xFC000000U
#define G_SETTIMG           0xFD000000U
#define G_SETZIMG           0xFE000000U
#define G_SETCIMG           0xFF000000U
#endif

/* Naboo-specific RSP command words */
#define F5_G_MOVEMEM_ST_SUB          0x0100F007U
#define F5_G_MOVEMEM_VP              0x0101300FU
#define F5_G_MOVEMEM_MTX_MAIN        0x0105C03FU
#define F5_G_MOVEMEM_MTX_SEC         0x010E403FU
#define F5_G_SET_STREAM_ADDR         0x02000100U
#define F5_G_DL_CALL                 0x06000000U
#define F5_G_DL_BRANCH               0x07000000U
#define F5_G_TRI2                    0xB4000400U
#define F5_G_JUMP_CHUNK              0xB5000000U
#define F5_G_TRI1                    0xBF000000U
#define F5_G_RDPPIPESYNC_TAG         0xE7000001U
#define F5_G_SETPRIMCOLOR_LOD        0xFA008800U
#define F5_G_SETCIMG_RGBA16          0xFF100000U

/* Naboo geometry mode bits */
#define F5_G_ZBUFFER                 0x00000001U
#define F5_G_TEXTURE_ENABLE          0x00000002U
#define F5_G_NO_PERSP                0x00001000U
#define F5_G_CULL_BACK               0x00002000U
#define F5_G_FOG                     0x00010000U

/* Naboo 0xBC MOVEWORD DMEM-offset commands */
#define F5_MW_CALCST_SCALE           0xBC0000ECU
#define F5_MW_OTHERMODE_COND         0xBC00011CU
#define F5_MW_VTX_OFF_XY             0xBC000128U
#define F5_MW_VTX_OFF_Z              0xBC00012CU
#define F5_MW_PERSPNORM              0xBC00014CU
#define F5_MW_VTX_BASE_ADDR          0xBC000154U
#define F5_MW_COLOR_MOD_EVEN         0xBC000158U
#define F5_MW_COLOR_MOD_ODD          0xBC00015CU
#define F5_MW_FOG_MUL                0xBC000160U
#define F5_MW_FOG_OFF                0xBC000164U
#define F5_MW_PENDING_SUBDL          0xBC00058CU
#define F5_MW_POST_LIGHT_TINT        0xBC0005A8U
#define F5_MW_BONE_LIGHT_MASK_LO     0xBC0005B0U
#define F5_MW_BONE_LIGHT_MASK_HI     0xBC0005B4U

/* Naboo 0xBA / 0xB9 SETOTHERMODE command words */
#define F5_G_SOMH_CYCLETYPE          0xBA000A01U
#define F5_G_SOMH_TEXTPERSP          0xBA000C00U
#define F5_G_SOMH_TEXTDETAIL         0xBA000D01U
#define F5_G_SOMH_TEXTLOD            0xBA000F00U
#define F5_G_SOMH_TEXTLUT            0xBA001001U
#define F5_G_SOMH_TEXTFILT           0xBA001201U
#define F5_G_SOMH_RGBDITHER          0xBA001801U
#define F5_G_SOMH_ALPHADITHER        0xBA001A01U
#define F5_G_SOML_RENDERMODE         0xBA04001CU
#define F5_G_SOML_ZSRCSEL            0xBA041D00U
#define F5_G_SOML_ALPHACOMPARE       0xBA041E01U
#define F5_G_SOML_RENDERMODE_COND0   0xB904001CU
#define F5_G_SOML_RENDERMODE_COND1   0xB984001CU

/* Standard RDP otherMode values */
#ifndef G_CYC_1CYCLE
#define G_CYC_1CYCLE                 0x00000000U
#define G_CYC_2CYCLE                 0x00100000U
#define G_CYC_COPY                   0x00200000U
#define G_CYC_FILL                   0x00300000U
#define G_TP_NONE                    0x00000000U
#define G_TP_PERSP                   0x00080000U
#define G_TD_CLAMP                   0x00000000U
#define G_TD_SHARPEN                 0x00020000U
#define G_TD_DETAIL                  0x00040000U
#define G_TL_TILE                    0x00000000U
#define G_TL_LOD                     0x00010000U
#define G_TT_NONE                    0x00000000U
#define G_TT_RGBA16                  0x00008000U
#define G_TF_POINT                   0x00000000U
#define G_TF_BILERP                  0x00002000U
#define G_ZS_PIXEL                   0x00000000U
#define G_ZS_PRIM                    0x00000004U
#define G_AC_NONE                    0x00000000U
#define G_AC_THRESHOLD               0x00000001U
#endif
#define F5_FILL_DEPTH_FAR            0xFFFCFFFCU

/* ============================================================================
 * 4. Factor 5 Texture Instance Record Flags (InstRec.flags)
 * ============================================================================ */
#define F5_TEX_FMT_MASK              0x00000007U
#define F5_TEX_FLAG_DUAL_TILE        0x00000020U
#define F5_TEX_FLAG_ENVMAP           0x00000040U
#define F5_TEX_FLAG_NOTIFY_CB        0x00000080U
#define F5_TEX_FLAG_NO_DEDUP         0x00000100U
#define F5_TEX_FLAG_LOD_SHARPEN      0x00000200U
#define F5_TEX_FLAG_LOD_DETAIL       0x00000400U
#define F5_TEX_FLAG_SHIFT_S_HALF     0x00000800U
#define F5_TEX_FLAG_SHIFT_T_HALF     0x00001000U
#define F5_TEX_FLAG_UV_PRESCALED     0x00002000U
#define F5_TEX_FLAG_ALPHA_CUT_LO     0x00004000U
#define F5_TEX_FLAG_MAT_TINT         0x00008000U
#define F5_TEX_FLAG_EXT_PALETTE      0x00010000U
#define F5_TEX_FLAG_DYNAMIC_CACHE    0x00020000U
#define F5_TEX_FLAG_MIPMAP           0x00100000U
#define F5_TEX_FLAG_ALIAS_TEX        0x00200000U
#define F5_TEX_FLAG_MIRROR_T         0x00400000U
#define F5_TEX_FLAG_MIRROR_S         0x00800000U
#define F5_TEX_FLAG_WRAP_T           0x01000000U
#define F5_TEX_FLAG_WRAP_S           0x02000000U
#define F5_TEX_FLAG_AUX_ALPHA_I8     0x04000000U
#define F5_TEX_FLAG_AUX_ALPHA_I4     0x08000000U
#define F5_TEX_FLAG_AUX_LAYER        0x10000000U
#define F5_TEX_FLAG_XLU_INTENSITY    0x20000000U
#define F5_TEX_FLAG_CHROMA_KEY       0x40000000U
#define F5_TEX_FLAG_HAS_ALPHA        0x80000000U
#define F5_TEX_FLAG_XLU_MASK         (F5_TEX_FLAG_HAS_ALPHA | F5_TEX_FLAG_XLU_INTENSITY | F5_TEX_FLAG_AUX_ALPHA_I4 | F5_TEX_FLAG_AUX_ALPHA_I8)

/* RS3D RenderNode / HobNode translucent Z-sort buckets (0..63) and dl_cmd flags (+0x08) */
#define F5_XLU_SORT_BUCKET_COUNT     64
#define F5_XLU_SORT_BUCKET_MAX       0x3F
#define F5_RNODE_FLAG_TEX_MODE_B     0x00000200U
#define F5_RNODE_FLAG_TEX_REGISTERED 0x00000400U
#define F5_RNODE_FLAG_TEX_MODE_C     0x00000800U
#define F5_RNODE_FLAG_ALT_STATE_SKIP 0x00010000U
#define F5_RNODE_FLAG_TEX_MODE_C_ALT 0x40000000U
#define F5_RNODE_CMD_GROUP_SUB_A     0x00000084U
#define F5_RNODE_CMD_GROUP_SUB_B     0x00000088U
#define F5_RNODE_CMD_SHADOW_QUAD     0x00104009U
#define F5_RNODE_CMD_SHADOW_EMIT     0x00160008U
#define F5_RNODE_CMD_SCENE_QUAD      0x00168008U
#define F5_RNODE_CMD_SECTOR_GLOW     0x003D0000U
#define F5_RNODE_CMD_HOB_SUBMESH     0x04760009U
#define F5_RNODE_CMD_PARTICLE_SYS    0x09321200U

/* ============================================================================
 * 5. Exact IEEE-754 Math & Fixed-Point Scale Constants
 * ============================================================================ */
#define F5_PI_F                      3.1415927f          /* 0x40490FDB */
#define F5_TWO_PI_F                  6.2831855f          /* 0x40C90FDB */
#define F5_HALF_PI_F                 1.5707964f          /* 0x3FC90FDB */
#define F5_QUARTER_PI_F              0.7853982f          /* 0x3F490FDB */
#define F5_INV_PI_F                  0.31830987f         /* 0x3EA2F983 */
#define F5_DEG2RAD_F                 0.017453292f        /* 0x3C8EFA35 */
#define F5_RAD2DEG_F                 57.29578f           /* 0x42652EE1 */
#define F5_SQRT2_F                   1.414213562f        /* 0x3FB504F3 */
#define F5_INV_SQRT2_F               0.70710677f         /* 0x3F3504F3 */
#define F5_INV_360_F                 0.0027777778f       /* 0x3B360B61 */

/* Exact power-of-two fixed-point scales (IEEE-754 bit-exact) */
#define F5_FX16_SCALE_F              65536.0f            /* 2^16 */
#define F5_FX15_SCALE_F              32768.0f            /* 2^15 */
#define F5_FX14_SCALE_F              16384.0f            /* 2^14 */
#define F5_FX13_SCALE_F              8192.0f             /* 2^13 */
#define F5_FX12_SCALE_F              4096.0f             /* 2^12 */
#define F5_FX8_SCALE_F               256.0f              /* 2^8 */
#define F5_FX5_SCALE_F               32.0f               /* 2^5 */
#define F5_INV_FX16_F                0.0000152587890625f /* 2^-16 */
#define F5_INV_FX15_F                0.000030517578f     /* 2^-15 */
#define F5_INV_FX14_F                0.00006103515625f   /* 2^-14 */
#define F5_INV_FX13_F                0.00012207031f      /* 2^-13 */
#define F5_INV_FX12_F                0.000244140625f     /* 2^-12 */
#define F5_INV_FX11_F                0.00048828125f      /* 2^-11 */
#define F5_INV_FX10_F                0.0009765625f       /* 2^-10 */
#define F5_INV_FX9_F                 0.001953125f        /* 2^-9 */
#define F5_INV_FX8_F                 0.00390625f         /* 2^-8 */
#define F5_INV_FX7_F                 0.0078125f          /* 2^-7 */
#define F5_INV_FX6_F                 0.015625f           /* 2^-6 */
#define F5_INV_FX5_F                 0.03125f            /* 2^-5 */
#define F5_INV_FX4_F                 0.0625f             /* 2^-4 */
#define F5_U8_MAX_F                  255.0f
#define F5_INV_U8_F                  0.003921569f        /* 0x3B808081 */
#define F5_S16_MAX_F                 32767.0f
#define F5_U16_MAX_F                 65535.0f

/* ============================================================================
 * 6. Common Sentinels
 * ============================================================================ */
#define F5_INVALID_U8                0xFF
#define F5_INVALID_U16               0xFFFF
#define F5_INVALID_U32               0xFFFFFFFFU
#define INVALID_IDX_U8               0xFF
#define INVALID_IDX_U16              0xFFFF
#define INVALID_HANDLE_U32           0xFFFFFFFF
#define MASK_14BIT                   0x3FFF
#define F5_TILE_EMPTY                0x3FFF
#define F5_TILE_MASK                 0x3FFF
#define MUSYX_MIDI_NONE              0xFF

#include "n64_hw.h"

#endif /* IJIM_F5_CONSTANTS_H */
