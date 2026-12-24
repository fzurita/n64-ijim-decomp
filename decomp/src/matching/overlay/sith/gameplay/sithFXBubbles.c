/* MATCHING TIER-1 GROUP TU (2 fns): sithFX_CreateBubble + sithFX_CreateWaterRipple
   union 0x41075ab0..0x41075fa4 (1268 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_world_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithFX_CreateBubble --- */
/* @rodata_f32 0x37ffefba=kRodata_sithFX_CreateBubble_3p051eneg_05_f32 0x3f333333=kSithFX_CreateBubble_RandSizeJitter 0x3f800000=kRodata_sithFX_CreateBubble_one_f32 0x3ba3d70a=kRodata_sithFX_CreateBubble_0p005_f32 0x3ccccccd=kRodata_sithFX_CreateBubble_0p025_f32 0x3d8f5c29=kSithFX_CreateBubble_FwdOffset 0x39800000=kRodata_sithFX_CreateBubble_0p000244141_f32 0x3eab020c=kRodata_sithFX_CreateBubble_0p334_f32 0x37ffefba=kRodata_sithFX_CreateBubble_3p051eneg_05_f32_b 0x3f000000=kSithFX_CreateBubble_RandVelCenter 0x40200000=kRodata_sithFX_CreateBubble_2p5_f32 0x3ca3d70a=kSithFX_CreateBubble_VelXYScale 0x3f0ccccd=kRodata_sithFX_CreateBubble_0p55_f32 0x40400000=kRodata_sithFX_CreateBubble_3_f32 */


extern void * sithTemplate_MasterFileGetTemplateByIndex();
extern s32 rand_next(void);
extern void * sithThing_CreateFromTemplate();
extern void * sithAnimate_StartSpriteSizeAnim(void *, void *, void *, f32);

extern f32 def_plane_nrm_x[];
extern f32 rdroid_xVector3[];
extern f32 rdroid_yVector3[];

void sithFX_CreateBubble(SithThing *pThing) {
    SithVec3Padded a;
    SithVec3Padded b;
    SithVec3Padded d;
    SithThing *tgt;
    SithThing *res;
    f32 valF;
    f32 v2;

    if (F5_PTR(SithFxSectorSub, pThing->inSector.pInSector) != 0 && !(F5_PTR(SithFxSectorSub, pThing->inSector.pInSector)->flags_u16 & 2)) {
        return;
    }
    tgt = sithTemplate_MasterFileGetTemplateByIndex(1);
    valF = ((f32)rand_next() * 3.051e-05f * 0.7f + 1.0f) * 0.005f;
    v2 = ((f32)rand_next() * 3.051e-05f * 0.7f + 1.0f) * 0.025f;
    a.z = 1.0f;
    b.z = 0.0f;
    a.x = valF;
    a.y = valF;
    b.x = v2;
    b.y = v2;
    res = sithThing_CreateFromTemplate(tgt, &pThing->pos.x, &tgt->orient.rvec.x, F5_PTR(SithFxSectorSub, pThing->inSector.pInSector), 0);
    if (res != 0) {
        f32 sc;
        f32 sc2;
        f32 jx, jy, jz;
        f32 t;
        d.x = pThing->orient.rvec.y * 0.07f;
        d.y = pThing->orient.lvec.y * 0.07f;
        d.z = pThing->orient.uvec.y * 0.07f;
        res->pos.x += d.x;
        res->pos.y += d.y;
        sc = (f32)(*(u16 *)&pThing->movesizeU.movesize) * F5_INV_FX12_F;
        res->pos.z = res->pos.z + d.z + sc;
        sc2 = sc * 0.334f;
        d.x = pThing->orient.rvec.x * sc2;
        d.y = pThing->orient.rvec.y * sc2;
        d.z = pThing->orient.rvec.z * sc2;
        if (rand_next() & 1) {
            res->pos.x += d.x;
            res->pos.y += d.y;
            res->pos.z += d.z;
        } else {
            res->pos.x -= d.x;
            res->pos.y -= d.y;
            res->pos.z -= d.z;
        }
        res->flagsU.flags |= SITH_TF_AIRDESTROYED;
        res->physVelX = (f32)rand_next() * 3.051e-05f - 0.5f;
        res->physVelY = (f32)rand_next() * 3.051e-05f - 0.5f;
        jz = (f32)rand_next() * 3.051e-05f * 2.5f;
        jx = res->physVelX * 0.02f;
        jy = res->physVelY * 0.02f;
        res->physVelX = jx;
        res->physVelY = jy;
        res->physVelZ = (jz + 0.55f) * 0.02f;
        t = (f32)rand_next() * 3.051e-05f;
        sithAnimate_StartSpriteSizeAnim(res, &a, &b, t + t + 3.0f);
    }
}
/* --- member 1: sithFX_CreateWaterRipple --- */
/* @rodata_f32 0x39800000=kSithFX_CreateWaterRipple_Inv4096Scale 0x3f800000=kSithFX_CreateWaterRipple_StartSizeZA,kSithFX_CreateWaterRipple_StartSizeZB,kSithFX_CreateWaterRipple_DurationSec 0x40800000=kRodata_sithFX_CreateWaterRipple_4_f32 0x3a83126f=kRodata_sithFX_CreateWaterRipple_0p001_f32 0x3e800000=kRodata_sithFX_CreateWaterRipple_quarter_f32 0x37ffefba=kSithFX_CreateWaterRipple_InvRandMax */


void sithFX_CreateWaterRipple(SithThing *pThing) {
    SithVec3Padded vec;
    SithVec3Padded v2;
    SithVec3Padded v3;
    s32 tmp;
    f32 scale;
    SithThing *res;

#ifdef PC_PORT
    /* On N64 creating a water ripple for a thing with pInSector == NULL reads RDRAM physical 0;
     * on x86-64 dereferencing NULL faults. */
    if (pThing->inSector.pInSector == 0) {
        return;
    }
#endif
    if ((F5_PTR(SithFxSectorSub, pThing->inSector.pInSector)->flags_u16 & 2) && !(pThing->flags3U.flags3 & SITH_PF_ONWATERSURFACE)) {
        return;
    }
    if (F5_PTR(SithFxSectorSub, pThing->inSector.pInSector)->flags_u16 & 0x100) {
        return;
    }
    tmp = sithTemplate_MasterFileGetTemplateByIndex(0xE);
    scale = pThing->movesizeU.movesize * F5_INV_FX12_F;
    if (pThing->flags3U.flags3 & (SITH_PF_ONWATERSURFACE | SITH_PF_RAFT)) {
        vec.x = scale;
        vec.y = scale;
        vec.z = 1.0f;
        v2.x = scale * 4.0f;
        v2.y = scale * 4.0f;
        v2.z = 0.0f;
        v3.x = pThing->pos.x;
        v3.y = pThing->pos.y;
        v3.z = pThing->pos.z + (pThing->surfDistScaled * F5_INV_FX12_F + 0.001f);
    } else {
        vec.x = scale * 0.25f;
        vec.y = scale * 0.25f;
        vec.z = 1.0f;
        v2.x = scale + scale;
        v2.y = scale + scale;
        v2.z = 0.0f;
        v3.x = pThing->pos.x;
        v3.y = pThing->pos.y;
        v3.z = pThing->pos.z - (scale + scale);
    }
    res = sithThing_CreateFromTemplate(tmp, &v3, tmp + 0x40, F5_PTR(SithFxSectorSub, pThing->inSector.pInSector), 0);
    if (res != 0) {
        res->orient.rvec.y = def_plane_nrm_x[0];
        res->orient.lvec.y = def_plane_nrm_x[1];
        res->orient.uvec.y = def_plane_nrm_x[2];
        res->orient.rvec.x = rdroid_xVector3[0];
        res->orient.lvec.x = rdroid_xVector3[1];
        res->orient.uvec.x = rdroid_xVector3[2];
        res->orient.rvec.z = rdroid_yVector3[0];
        res->orient.lvec.z = rdroid_yVector3[1];
        res->orient.uvec.z = rdroid_yVector3[2];
        res->orient.lvec.z = -res->orient.lvec.z;
        sithAnimate_StartSpriteSizeAnim(res, &vec, &v2, (rand_next() * 3.051e-05f) * 2.0f + 1.0f);
    }
}