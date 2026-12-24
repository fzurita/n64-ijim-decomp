/* MATCHING TIER-1 GROUP TU (2 fns): sithParticle_Initalize + sithFX_UpdateAttachedEffect
   union 0x41075fb0..0x41076758 (1960 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"

typedef enum SithParticleFxStyle {
    SITH_PARTICLE_FX_COOL_BURST           = 1,
    SITH_PARTICLE_FX_WARM_PUFF            = 2,
    SITH_PARTICLE_FX_GRAVITY_SPRAY_SLOW   = 4,
    SITH_PARTICLE_FX_WARM_PUFF_5          = 5,
    SITH_PARTICLE_FX_WARM_PUFF_6          = 6,
    SITH_PARTICLE_FX_DISC_SHOCKWAVE       = 7,
    SITH_PARTICLE_FX_CONTINUOUS_FALL      = 9,
    SITH_PARTICLE_FX_SPHERE_SPARKS        = 10,
    SITH_PARTICLE_FX_GRAVITY_SPRAY_11     = 11,
    SITH_PARTICLE_FX_RISING_PLUME         = 12,
    SITH_PARTICLE_FX_GRAVITY_SPRAY        = 13,
    SITH_PARTICLE_FX_WATER_SPLASH         = 18,
    SITH_PARTICLE_FX_SPHERE_SPARKS_FAST20 = 20,
    SITH_PARTICLE_FX_GRAVITY_SPRAY_HIGH   = 21,
    SITH_PARTICLE_FX_GRAVITY_SPRAY_MED22  = 22,
    SITH_PARTICLE_FX_GRAVITY_SPRAY_MED23  = 23,
    SITH_PARTICLE_FX_GRAVITY_SPRAY_25     = 25,
    SITH_PARTICLE_FX_SPHERE_SPARKS_MED26  = 26,
    SITH_PARTICLE_FX_GRAVITY_SPRAY_27     = 27,
    SITH_PARTICLE_FX_RISING_PLUME_33      = 33,
    SITH_PARTICLE_FX_RISING_PLUME_34      = 34,
    SITH_PARTICLE_FX_WARM_PUFF_SLOW       = 40,
    SITH_PARTICLE_FX_WARM_PUFF_LARGE      = 50,
    SITH_PARTICLE_FX_RISING_PLUME_TALL    = 51,
    SITH_PARTICLE_FX_SPHERE_SPARKS_52     = 52,
    SITH_PARTICLE_FX_SPHERE_SPARKS_53     = 53,
    SITH_PARTICLE_FX_SPHERE_SPARKS_54     = 54,
    SITH_PARTICLE_FX_SPHERE_SPARKS_FAST55 = 55,
    SITH_PARTICLE_FX_SPHERE_SPARKS_56     = 56,
    SITH_PARTICLE_FX_SPHERE_SPARKS_57     = 57,
    SITH_PARTICLE_FX_SPHERE_SPARKS_MED58  = 58,
    SITH_PARTICLE_FX_SPHERE_SPARKS_59     = 59,
    SITH_PARTICLE_FX_RING_EXPAND          = 60
} SithParticleFxStyle;

/* --- member 0 (head): sithParticle_Initalize --- */
/* @rodata_f32 0x3f800000=kRodata_initialize_particle_thing_by_template_ty_one_f32_c,kSithFX_InitParticle_BaseTurnRate,kSithFX_InitParticle_BaseScaleZ,kRodata_initialize_particle_thing_by_template_ty_one_f32,kRodata_initialize_particle_thing_by_template_ty_one_f32_b 0x3e4ccccd=kRodata_initialize_particle_thing_by_template_ty_0p2_f32_d,kSithFX_InitParticle_DefaultTurnRate,kRodata_initialize_particle_thing_by_template_ty_0p2_f32,kRodata_initialize_particle_thing_by_template_ty_0p2_f32_b,kRodata_initialize_particle_thing_by_template_ty_0p2_f32_c 0x37ffefba=kSithFX_InitParticle_InvRandMaxA,kSithFX_InitParticle_InvRandMaxB,kRodata_initialize_particle_thing_by_template_ty_3p051eneg_05_f32_g,kRodata_initialize_particle_thing_by_template_ty_3p051eneg_05_f32_h,kSithFX_InitParticle_InvRandMaxC,kRodata_initialize_particle_thing_by_template_ty_3p051eneg_05_f32,kRodata_initialize_particle_thing_by_template_ty_3p051eneg_05_f32_b,kRodata_initialize_particle_thing_by_template_ty_3p051eneg_05_f32_c,kRodata_initialize_particle_thing_by_template_ty_3p051eneg_05_f32_d,kRodata_initialize_particle_thing_by_template_ty_3p051eneg_05_f32_e,kRodata_initialize_particle_thing_by_template_ty_3p051eneg_05_f32_f 0x3f000000=kSithFX_InitParticle_HalfScale,kRodata_initialize_particle_thing_by_template_ty_half_f32_b,kRodata_initialize_particle_thing_by_template_ty_half_f32 0x3dcccccd=kSithFX_InitParticle_SmallJitter,kRodata_initialize_particle_thing_by_template_ty_0p1_f32,kRodata_initialize_particle_thing_by_template_ty_0p1_f32_b,kRodata_initialize_particle_thing_by_template_ty_0p1_f32_c,kRodata_initialize_particle_thing_by_template_ty_0p1_f32_d 0x3ecccccd=kRodata_initialize_particle_thing_by_template_ty_0p4_f32_b,kRodata_initialize_particle_thing_by_template_ty_0p4_f32 0x3e800000=kRodata_initialize_particle_thing_by_template_ty_quarter_f32 0x3f400000=kSithFX_InitParticle_Case21TurnBase 0x3e99999a=kSithFX_InitParticle_Case51TurnBase,kRodata_initialize_particle_thing_by_template_ty_0p3_f32,kRodata_initialize_particle_thing_by_template_ty_0p3_f32_b 0x3fc00000=kSithFX_InitParticle_SplashTurnRateA,kSithFX_InitParticle_SplashTurnRateB,kRodata_initialize_particle_thing_by_template_ty_1p5_f32 0x43b40000=kSithFX_InitParticle_FullCircleDeg,kRodata_initialize_particle_thing_by_template_ty_360_f32,kRodata_initialize_particle_thing_by_template_ty_360_f32_b,kRodata_initialize_particle_thing_by_template_ty_360_f32_c,kRodata_initialize_particle_thing_by_template_ty_360_f32_d 0x3fcccccd=kRodata_initialize_particle_thing_by_template_ty_1p6_f32 0x3f333333=kRodata_initialize_particle_thing_by_template_ty_0p7_f32 0x40200000=kRodata_initialize_particle_thing_by_template_ty_2p5_f32 0x40800000=kRodata_initialize_particle_thing_by_template_ty_4_f32 0x3e19999a=kRodata_initialize_particle_thing_by_template_ty_0p15_f32 0x3f733333=kRodata_initialize_particle_thing_by_template_ty_0p95_f32 */


extern u8 g_sys_bLowMemSkipFx;
extern u8 g_sith_mempakExpansionEnabled;
extern s32 mode_cell_ptr;
extern u8 particle_thing_template_type_flag;
extern u32 world_ptr;

extern void sithThing_DestroyThing();
extern s32 rand_next(void);
extern void track_idx_stream_acquire_gate(s32, f32);
extern void *particle_system_alloc(s32, s32, u16, s32);
extern void thing_kind5_particle_alloc_set(u8 *, s32);

extern void sithThing_ExitSector(SithThing *);
extern void sithThing_EnterSector(SithThing *, s32, s32, s32);
extern void math_scalar_util_4(void *, void *, void *);
extern f32 frame_dt;

void sithParticle_Initalize(SithThing *pThing) {
    SithActorCombatState *pParticleSub104 = (SithActorCombatState *)&pThing->flags2U;
    s32 type = pParticleSub104->headPitchU.particleStyle;
    s32 streamTrackIdx = -1;
    s32 particleAllocCount = 0x20;
    SithPhysicsInfo *pSub184 = (SithPhysicsInfo *)&pThing->flags3U;

    pThing->flags2U.flags2 = 0;
    pParticleSub104->pos.y = 0.0f;
    pParticleSub104->pos.x = 0.0f;
    pParticleSub104->pos.z = 1.0f;
    pParticleSub104->timer_color_view.flags_f32 = 0.2f;
    pParticleSub104->turnRate = 1.0f;

    if (g_sys_bLowMemSkipFx != 0 && type != 9) {
        sithThing_DestroyThing(pThing);
        return;
    }

    switch (type) {
    case SITH_PARTICLE_FX_RING_EXPAND:
        pThing->msecLifeLeft = 0x2328;
        pSub184->flagsU.flags_u = 0;
        pParticleSub104->timer_color_view.flags_f32 = 1.0f;
        pParticleSub104->turnRate = (f32)rand_next() * 3.051e-05f * 0.5f + 0.5f;
        pParticleSub104->flags_view.flags |= 4;
        break;
    case SITH_PARTICLE_FX_WATER_SPLASH:
        pThing->msecLifeLeft = 0x1F4;
        break;
    case SITH_PARTICLE_FX_GRAVITY_SPRAY_SLOW:
        type = 0xD;
        pParticleSub104->turnRate = (f32)rand_next() * 3.051e-05f * 0.1f + 0.2f;
        goto case13_tail;
    case SITH_PARTICLE_FX_GRAVITY_SPRAY_MED22:
    case SITH_PARTICLE_FX_GRAVITY_SPRAY_MED23:
        {
            f32 randUnitScale = 3.051e-05f;
            pParticleSub104->turnRate = (f32)rand_next() * randUnitScale * 0.4f + 0.25f;
            pParticleSub104->pos.z = (f32)rand_next() * randUnitScale * 0.3f + 1.0f;
        }
        goto case11_head;
    case SITH_PARTICLE_FX_GRAVITY_SPRAY_HIGH:
        {
            f32 randUnitScale = 3.051e-05f;
            pParticleSub104->turnRate = (f32)rand_next() * randUnitScale * 0.5f + 0.75f;
            pParticleSub104->pos.z = (f32)rand_next() * randUnitScale * 0.3f + 1.0f;
        }
    case SITH_PARTICLE_FX_GRAVITY_SPRAY_11:
case11_head:
    case SITH_PARTICLE_FX_GRAVITY_SPRAY_25:
    case SITH_PARTICLE_FX_GRAVITY_SPRAY_27:
        type = 0xD;
    case SITH_PARTICLE_FX_GRAVITY_SPRAY:
case13_tail:
        pSub184->flagsU.flags_u = 0;
        pThing->msecLifeLeft = 0xBB8;
        pParticleSub104->timer_color_view.flags_f32 = 1.5f;
        pSub184->velocity.z = 0.0f;
        pParticleSub104->pos.y = (f32)rand_next() * 3.051e-05f * 360.0f;
        break;
    case SITH_PARTICLE_FX_CONTINUOUS_FALL:
        if (g_sith_mempakExpansionEnabled == 0 && mode_cell_ptr != 0) {
            type = -1;
            break;
        }
        particleAllocCount = 0x400;
        pSub184->flagsU.flags_u = 0;
        pThing->msecLifeLeft = 0;
        pParticleSub104->timer_color_view.flags_f32 = 1.5f;
        pSub184->velocity.z = 0.0f;
        break;
    case SITH_PARTICLE_FX_SPHERE_SPARKS_MED26:
    case SITH_PARTICLE_FX_SPHERE_SPARKS_MED58:
        pParticleSub104->turnRate = 1.5f;
        goto case10_tail;
    case SITH_PARTICLE_FX_WARM_PUFF_LARGE:
        pThing->msecLifeLeft = 0x7D0;
        pParticleSub104->pos.y = (f32)rand_next() * 3.051e-05f * 360.0f;
        pParticleSub104->pos.z = (f32)rand_next() * 3.051e-05f * 0.3f + 1.6f;
        (*(u32 *)&pSub184->flagsU.flags_u) = 0;
        pParticleSub104->turnRate = (f32)rand_next() * 3.051e-05f * 0.2f + 0.7f;
        type = 2;
        break;
    case SITH_PARTICLE_FX_RISING_PLUME_TALL:
        type = 0xC;
        pParticleSub104->turnRate = (f32)rand_next() * 3.051e-05f * 0.1f + 0.3f;
        pThing->msecLifeLeft = 0x384;
        *(u32 *)&pThing->flagsU.flags &= ~SITH_TF_DESTROYED;
        pParticleSub104->pos.z = (f32)rand_next() * 3.051e-05f * 0.2f + 2.5f;
        pParticleSub104->flags_view.flags |= 4;
        break;
    case SITH_PARTICLE_FX_RISING_PLUME_33:
    case SITH_PARTICLE_FX_RISING_PLUME_34:
        pParticleSub104->turnRate = 0.4f;
        type = 0xC;
        goto case12_tail;
    case SITH_PARTICLE_FX_RISING_PLUME:
        pThing->pos.x += ((f32)rand_next() * 3.051e-05f - 0.5f) * 0.2f;
        pThing->pos.y += ((f32)rand_next() * 3.051e-05f - 0.5f) * 0.2f;
        pThing->pos.z -= (f32)rand_next() * 3.051e-05f * 0.1f + 0.2f;
case12_tail:
        {
            u32 flags3;
            u32 thingFlagsSnapshot = pThing->flagsU.flags;
            pThing->state_5 = 0;
            *(F5S32Long *)&pThing->msecLifeLeft = 0x7D0;
            flags3 = (*(u32 *)&pParticleSub104->flags_view.flags);
            pThing->flagsU.flags = thingFlagsSnapshot & ~2U;
            pParticleSub104->flags_view.flags = flags3 | 4;
        }
        break;
    case SITH_PARTICLE_FX_SPHERE_SPARKS_FAST20:
    case SITH_PARTICLE_FX_SPHERE_SPARKS_FAST55:
        pParticleSub104->turnRate = 4.0f;
    case SITH_PARTICLE_FX_SPHERE_SPARKS:
    case SITH_PARTICLE_FX_SPHERE_SPARKS_52:
    case SITH_PARTICLE_FX_SPHERE_SPARKS_53:
    case SITH_PARTICLE_FX_SPHERE_SPARKS_54:
    case SITH_PARTICLE_FX_SPHERE_SPARKS_56:
    case SITH_PARTICLE_FX_SPHERE_SPARKS_57:
    case SITH_PARTICLE_FX_SPHERE_SPARKS_59:
case10_tail:
        type = 0xA;
        {
            f32 zeroCoord = 0.0f;
            pThing->msecLifeLeft = 0x2BC;
            pSub184->velocity.z = zeroCoord;
            pSub184->velocity.y = zeroCoord;
            pSub184->velocity.x = zeroCoord;
        }
        break;
    case SITH_PARTICLE_FX_DISC_SHOCKWAVE:
        streamTrackIdx = 0xA;
        particleAllocCount = 0x100;
        {
            f32 zeroCoord = 0.0f;
            pThing->msecLifeLeft = 0x44C;
            pSub184->velocity.z = zeroCoord;
            pSub184->velocity.y = zeroCoord;
            pSub184->velocity.x = zeroCoord;
        }
        break;
    case SITH_PARTICLE_FX_WARM_PUFF_SLOW:
        pThing->msecLifeLeft = 0x7D0;
        pParticleSub104->pos.y = (f32)rand_next() * 3.051e-05f * 360.0f;
        pParticleSub104->pos.z = (f32)rand_next() * 3.051e-05f + 1.0f;
        (*(u32 *)&pSub184->flagsU.flags_u) = 0;
        pParticleSub104->turnRate = (f32)rand_next() * 3.051e-05f * 0.1f + 0.15f;
        type = 2;
        break;
    case SITH_PARTICLE_FX_WARM_PUFF_5:
    case SITH_PARTICLE_FX_WARM_PUFF_6:
        type = 2;
    case SITH_PARTICLE_FX_WARM_PUFF:
        pThing->msecLifeLeft = 0x7D0;
        pParticleSub104->pos.y = (f32)rand_next() * 3.051e-05f * 360.0f;
        pParticleSub104->pos.z = (f32)rand_next() * 3.051e-05f + 1.0f;
        (*(u32 *)&pSub184->flagsU.flags_u) = 0;
        pParticleSub104->turnRate = (f32)rand_next() * 3.051e-05f * 0.1f + 0.95f;
        break;
    case SITH_PARTICLE_FX_COOL_BURST:
        pThing->msecLifeLeft = 0x5DC;
        pParticleSub104->pos.y = (f32)rand_next() * 3.051e-05f * 360.0f;
        particle_thing_template_type_flag = (particle_thing_template_type_flag ^ 1) & 1;
        if (particle_thing_template_type_flag != 0) {
            streamTrackIdx = 0;
        }
        break;
    default:
        type = -1;
        break;
    }

    if (streamTrackIdx != -1) {
        track_idx_stream_acquire_gate(streamTrackIdx, 1.0f);
    }
    if (type == -1) {
        sithThing_DestroyThing(pThing);
    } else {
        s32 res = particle_system_alloc(((s32)((WorldCtx *)world_ptr)->age_sweep_u32), type, pParticleSub104->color_bytes_view.flags_s32, particleAllocCount);
        if (res != 0) {
            thing_kind5_particle_alloc_set(pThing, res);
        }
    }
}
/* --- member 1: sithFX_UpdateAttachedEffect --- */
/* @rodata_f32 0x420c0000=kRodata_update_attached_thing_transform_35_f32 */


void sithFX_UpdateAttachedEffect(SithThing *thingPtr) {
    SithFxAttachInfo *attachSub = ((SithFxAttachInfo *)&thingPtr->flags2U.flags2);

    if (attachSub->flags_u32 & 1) {
        if (F5_PTR(SithFxAttachOwner, attachSub->ovl76_obj_ptr)->mode_code_u8 == 0 || F5_PTR(SithFxAttachOwner, attachSub->ovl76_obj_ptr)->enter_sector_s32 == 0) {
            sithThing_DestroyThing(thingPtr);
            return;
        }
        if (thingPtr->inSector.sectorIndex != F5_PTR(SithFxAttachOwner, attachSub->ovl76_obj_ptr)->enter_sector_s32) {
            sithThing_ExitSector(thingPtr);
            sithThing_EnterSector(thingPtr, F5_PTR(SithFxAttachOwner, attachSub->ovl76_obj_ptr)->enter_sector_s32, 1, 1);
        }
        math_scalar_util_4(&F5_PTR(SithFxAttachOwner, attachSub->ovl76_obj_ptr)->util_4_s32, attachSub->attachOffset, &thingPtr->pos.x);
        thingPtr->pos.x += F5_PTR(SithFxAttachOwner, attachSub->ovl76_obj_ptr)->posX;
        thingPtr->pos.y += F5_PTR(SithFxAttachOwner, attachSub->ovl76_obj_ptr)->posY;
        thingPtr->pos.z += F5_PTR(SithFxAttachOwner, attachSub->ovl76_obj_ptr)->posZ;
    }
    if (attachSub->flags_u32 & 4) {
        attachSub->rollAngle += frame_dt * 35.0f;
    }
}