/* MATCHING TIER-1 GROUP TU (2 fns): sithTime_Reset + sithTime_Advance
   union 0x4106faf0..0x4106fb88 (152 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "types.h"
/* --- member 0 (head): sithTime_Reset --- */

extern f32 time_accum_f;
extern f32 sithTime_deltaMsecFloat;
extern f32 sithTime_invDeltaSeconds;
extern f32 gate_thresh_f;

extern f32 frame_dt;

void sithTime_Reset(void) {
    f32 z = 0.0f;
    sithTime_invDeltaSeconds = z;
    sithTime_deltaMsecFloat = z;
    time_accum_f = z;
    gate_thresh_f = z;
}

/* --- member 1: sithTime_Advance --- */
/* @rodata_f32 0x3a83126f=kRodata_sithTime_Advance_0p001_f32 0x3f800000=kRodata_sithTime_Advance_one_f32 0x447a0000=kSithTime_Advance_SecToMsecScale */

void sithTime_Advance(void) {
    f32 accumGateTimeFloat;
    f32 frameDtMsFloat;

    frameDtMsFloat = frame_dt * 1000.0f;
    accumGateTimeFloat = gate_thresh_f + frameDtMsFloat;
    sithTime_deltaMsecFloat = frameDtMsFloat;
    gate_thresh_f = accumGateTimeFloat;
    time_accum_f = accumGateTimeFloat * 0.001f;
    if (frame_dt != 0.0f) {
        sithTime_invDeltaSeconds = 1.0f / frame_dt;
        return;
    }
    sithTime_invDeltaSeconds = 0.0f;
}
