/* MATCHING TIER-1 C FUNCTION: active_chain_node_record_table_build @ 0x41074660 (688 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "sith_types.h"
#include "sith_world_types.h"


extern void *heap_alloc(u32 size, u16 flags);
extern void mem_zero_dcache(s32 arg0, s32 arg1);
extern f32 vec3_normalize(f32 *v);

void active_chain_node_record_table_build(SithThing *pChainNode) {
    SithQuetzUserBlock *table;
    SithThing *prev;
    SithThing *node;
    u32 i;

    if (((SithQuetzUserBlock *)pChainNode->pUserBlock) == NULL) {
        table = (SithQuetzUserBlock *)heap_alloc(0x85CU, 0U);
        pChainNode->pUserBlock = table;
        mem_zero_dcache((s32)table, 0x85C);
        prev = pChainNode;
        node = F5_PTR(SithThing, prev->pAttachedThing);
        i = 0;
        table->strike.mode = 0;
        table->strike.numSnapShots = 0;
        if (node != NULL) {
            f32 c1 = -0.045f;
            f32 c2 = F5_INV_FX8_F;
            SithQuetzAttachInfo *rec = table->aAttachInfos;
            do {
                if (node->attachFlags & SITH_ATTACH_TAIL) {
                    f32 val;

                    rec->v_y = c1;
                    table->aAttachInfos[i].nextAttachOffsetY = c1;
                    table->aAttachInfos[i].attachRotPYR.x = table->aAttachInfos[i].attachRotPYR.y = table->aAttachInfos[i].attachRotPYR.z = 0.0f;
                    if (i == 0) {
                        table->aAttachInfos[0].attachOffsetZ = ((f32)node->attachOffZ * c2) - 0.02f;
                        table->aAttachInfos[0].v_y = 0.0f;
                        table->aAttachInfos[0].attachRotPYR.x = 40.0f;
                        table->aAttachInfos[0].v2_d_x = 0.055f;
                    } else if (i == 1) {
                        table->aAttachInfos[1].attachOffsetZ = ((f32)-prev->attachOffZ * c2) + ((f32)node->attachOffZ * c2);
                        table->aAttachInfos[1].attachRotPYR.x = 25.0f;
                        table->aAttachInfos[1].v2_d_x = 0.103f;
                    } else if (i == 2) {
                        table->aAttachInfos[2].attachOffsetZ = ((f32)-prev->attachOffZ * c2) + ((f32)node->attachOffZ * c2);
                        table->aAttachInfos[2].attachRotPYR.x = 10.0f;
                        table->aAttachInfos[2].v2_d_x = 0.118f;
                    } else {
                        table->aAttachInfos[i].attachOffsetZ = ((f32)-prev->attachOffZ * c2) + ((f32)node->attachOffZ * c2);
                        table->aAttachInfos[i].v2_d_x = 0.12f;
                    }
                    val = rec->v_y + table->aAttachInfos[i].nextAttachOffsetY;
                    table->aAttachInfos[i].segTotalLength = (val < 0.0f) ? (val = -val) : val;
                    table->aAttachInfos[i].remainingLen = val;
                    table->aAttachInfos[i].vecDirection.x = prev->orient.rvec.y;
                    table->aAttachInfos[i].vecDirection.y = prev->orient.lvec.y;
                    table->aAttachInfos[i].vecDirection.z = 0.0f;
                    vec3_normalize(&rec->vecDirection.x);
                    {
                        f32 *v = &rec++->vecDirectionNextAttach.x;
                        table->aAttachInfos[i].vecDirectionNextAttach.x = node->orient.rvec.y;
                        table->aAttachInfos[i].vecDirectionNextAttach.y = node->orient.lvec.y;
                        table->aAttachInfos[i].vecDirectionNextAttach.z = 0.0f;
                        vec3_normalize(v);
                    }
                    i++;
                    if (i >= 26) {
                        break;
                    }
                    prev = node;
                    table->numAttachInfos += 1;
                }
                node = F5_PTR(SithThing, node->pNextAttachedThing);
            } while (node != NULL);
        }
    }
}