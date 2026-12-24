/* MATCHING TIER-1 C FUNCTION: aux88_link_record_init @ 0x41029050 (544 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"
/* @rodata_f32 0x4f000000=kAux88LinkRecordInit_UintToFloatBias,kRodata_aux88_link_record_init_two31_f32,kRodata_aux88_link_record_init_two31_f32_b */


#include "f5_ovl_types.h"


extern u8 sithPuppet_animMatrixFrameSeq;
extern u32 world_ptr;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;

extern s32 rand_next(void);
extern void dual_color_add_clamp(void *, void *, void *, void *);

void aux88_link_record_init(Rs3dAuxLinkInitArg *pLinkRec, SithThing *pLinkTarget, void *pAuxData) {
    u8 mode = pLinkRec->mode;
    s32 prev = pLinkRec->mesh_ptr;
    u8 flag;
    u32 mode_low;
    u8 coords[0x40];

    pLinkRec->mesh_ptr = 0;
    pLinkRec->mode = 0;
    pLinkRec->anim_block = 0;
    flag = sithPuppet_animMatrixFrameSeq;
    pLinkRec->link_target = pLinkTarget;
    pLinkRec->tint_a = 0xFF;
    pLinkRec->state_byte = 0;
    pLinkRec->mode = 0;
    pLinkRec->flag_byte = ~flag;

    mode_low = mode & 7;
    switch (mode_low) {
        case RD_THING_MODEL3:
            {
            WorldMeshMgr *w68 = F5_PTR(WorldMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr);
            s32 next = ((s32)w68->base) + F5_PTR(u16, w68->indices)[prev];
            pLinkRec->mode = (rand_next() & 0x18) | 1;
            pLinkRec->mesh_ptr = next;
            pLinkRec->anim_idx = 0;
            pLinkRec->state_byte = 0;
            pLinkRec->flag_byte = 0;
            pLinkRec->anim_val = 0;
            break;
        }
        case RD_THING_NONE:
            break;
        case RD_THING_SPRITE3:
            pLinkTarget->aux88U.aux88p = (u32)((prev * 0x1C + ((WorldCtx *)world_ptr)->rec1c_base));
            pLinkTarget->aux90U.aux90 = mode_low;
            break;
    }

    dual_color_add_clamp(pLinkRec, pAuxData, pLinkTarget, coords);
    pLinkRec->tint_r = (u8)(u32)((f32)coords[0] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale);
    pLinkRec->tint_g = (u8)(u32)((f32)coords[1] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale);
    pLinkRec->tint_b = (u8)(u32)((f32)coords[2] * F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale);
}