/* MATCHING TIER-1 C FUNCTION: active_chain_node_record_table_build @ 0x41074660 (688 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "sith_types.h"
#include "sith_world_types.h"
/* imp_v108: prof=gcc295_fpfix_o2_r4k_asn64_fnoalias size=688/688 ex=652/688 dw=12 */


extern void *heap_alloc(u32 size, u16 flags);
extern void mem_zero_dcache(s32 arg0, s32 arg1);
extern f32 vec3_normalize(f32 *v);

void active_chain_node_record_table_build(SithThing *pChainNode) {
    SithActiveChainNodeTable *table;
    SithThing *prev;
    SithThing *node;
    u32 i;

    if (((SithActiveChainNodeTable *)pChainNode->pUserBlock) == NULL) {
        table = (SithActiveChainNodeTable *)heap_alloc(0x85CU, 0U);
        pChainNode->pUserBlock = table;
        mem_zero_dcache((s32)table, 0x85C);
        prev = pChainNode;
        node = F5_PTR(SithThing, prev->pAttachedThing);
        i = 0;
        table->tailPosOffset = 0;
        table->strikeSnapShot = 0;
        if (node != NULL) {
            f32 c1 = -0.045f;
            f32 c2 = F5_INV_FX8_F;
            SithActiveChainNodeRec *rec = table->entries;
            do {
                if (node->attachFlags & SITH_ATTACH_TAIL) {
                    f32 val;

                    rec->prevAttachOffset = c1;
                    table->entries[i].nextAttachOffset = c1;
                    table->entries[i].table_x = table->entries[i].table_y = table->entries[i].table_z = 0.0f;
                    if (i == 0) {
                        table->entries[0].attach_off_z = ((f32)node->attachOffZ * c2) - 0.02f;
                        table->entries[0].prevAttachOffset = 0.0f;
                        table->entries[0].table_x = 40.0f;
                        table->entries[0].probeUpOffset = 0.055f;
                    } else if (i == 1) {
                        table->entries[1].attach_off_z = ((f32)-prev->attachOffZ * c2) + ((f32)node->attachOffZ * c2);
                        table->entries[1].table_x = 25.0f;
                        table->entries[1].probeUpOffset = 0.103f;
                    } else if (i == 2) {
                        table->entries[2].attach_off_z = ((f32)-prev->attachOffZ * c2) + ((f32)node->attachOffZ * c2);
                        table->entries[2].table_x = 10.0f;
                        table->entries[2].probeUpOffset = 0.118f;
                    } else {
                        table->entries[i].attach_off_z = ((f32)-prev->attachOffZ * c2) + ((f32)node->attachOffZ * c2);
                        table->entries[i].probeUpOffset = 0.12f;
                    }
                    val = rec->prevAttachOffset + table->entries[i].nextAttachOffset;
                    table->entries[i].segmentDist = (val < 0.0f) ? (val = -val) : val;
                    table->entries[i].total_attach_off = val;
                    table->entries[i].dir[0] = prev->orient.rvec.y;
                    table->entries[i].dir[1] = prev->orient.lvec.y;
                    table->entries[i].dir[2] = 0.0f;
                    vec3_normalize(rec->dir);
                    {
                        f32 *v = rec++->nextDir;
                        table->entries[i].nextDir[0] = node->orient.rvec.y;
                        table->entries[i].nextDir[1] = node->orient.lvec.y;
                        table->entries[i].nextDir[2] = 0.0f;
                        vec3_normalize(v);
                    }
                    i++;
                    if (i >= 26) {
                        break;
                    }
                    prev = node;
                    table->count += 1;
                }
                node = F5_PTR(SithThing, node->pNextAttachedThing);
            } while (node != NULL);
        }
    }
}