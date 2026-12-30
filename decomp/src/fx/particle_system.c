/* MATCHING TIER-1 GROUP TU (5 fns): particle_lut_build + particle_system_alloc + record_table64_age_sweep + record_table64_insert + simple_quad_node_build
   union 0x41024660..0x41025e04 (6052 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_ai_types.h"
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_types.h"

/* --- member 0 (head): particle_lut_build --- */


extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache();
extern f32 math_ease_in_out_quad(f32);
extern f32 vec3_normalize(f32 *);
extern s32 rand_next(void);

extern void node_pending_pair_clear(RenderNode *node);
extern void obj_texture_instance_coldtbl_register(RenderNode *node);
extern f32 __cosf(f32 x);
extern f32 math_sin(f32 x);
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern void heap_free();
extern void coldtbl_instance_flush_and_clear_obj_flag();
extern u32 world_ptr;
extern f32 frame_dt;
extern F5_PTR_CELL(s32) g_sithRender_pActiveCameraCtx;
extern void matrix_scale_init(void *, f32, f32, f32);
extern void rot_matrix_angle_scaled_call(void *, f32);
extern void math_scalar_util_3(void *, void *, void *);
extern void vec3_add_inplace(void *, f32, f32, f32);

Rs3dParticleLut *particle_lut_build(void) {
    Mtx4f randUnitVec;
    Rs3dParticleLut *tbl = heap_alloc(sizeof(Rs3dParticleLut), 0);
    s32 i;
    f32 tmp;

    mem_zero_dcache(tbl, sizeof(Rs3dParticleLut));

    for (i = 0; i < 64; i++) {
        (tbl->cool_fade_colors + i)->r = 255 - i * 3;
        (tbl->cool_fade_colors + i)->g = 255 - i * 3;
        (tbl->cool_fade_colors + i)->b = 255;
        if (i >= 51) {
            (tbl->cool_fade_colors + i)->a = 255 - (i - 50) * 19;
        } else {
            (tbl->cool_fade_colors + i)->a = 255;
        }

        (tbl->warm_fade_colors + i)->r = 255;
        (tbl->warm_fade_colors + i)->g = 255 - i * 2;
        (tbl->warm_fade_colors + i)->b = 255 - i * 2;
        if (i >= 41) {
            (tbl->warm_fade_colors + i)->a = 255 - (i - 40) * 11;
        } else {
            (tbl->warm_fade_colors + i)->a = 255;
        }

        (tbl->white_ease_colors + i)->r = 255;
        (tbl->white_ease_colors + i)->g = 255;
        (tbl->white_ease_colors + i)->b = 255;
        tmp = 1.0f - ((f32)i / 63.0f);
        (tbl->white_ease_colors + i)->a = (u8)(math_ease_in_out_quad(tmp) * 255.0f);

        (tbl->white_pulse_colors + i)->r = 255;
        (tbl->white_pulse_colors + i)->g = 255;
        (tbl->white_pulse_colors + i)->b = 255;
        if (i >= 33) {
            (tbl->white_pulse_colors + i)->a = (u8)((f32)(63 - i) * 255.0f * 0.03125f);
        } else {
            (tbl->white_pulse_colors + i)->a = (u8)((f32)i * 255.0f * 0.03125f);
        }
    }

    for (i = 0; i < 64; i++) {
        tbl->shrink_size_lut[i].v = 0x6000 - i * 0x82;
        tbl->shrink_size_lut[i].u = 0x6000 - i * 0x82;
        tbl->expand_size_lut[i].v = 0x1000 + i * 0x145;
        tbl->expand_size_lut[i].u = 0x1000 + i * 0x145;
        tbl->small_shrink_lut[i].v = 0x800 - i * 0x18;
        tbl->small_shrink_lut[i].u = 0x800 - i * 0x18;
    }

    i = 0;
    tbl->step_size_lut[0].v = 0x800;
    tbl->step_size_lut[0].u = 0x800;
    tbl->step_size_lut[1].v = 0x600;
    tbl->step_size_lut[1].u = 0x600;
    tbl->step_size_lut[2].v = 0x400;
    tbl->step_size_lut[2].u = 0x400;
    tbl->step_size_lut[3].v = 0x200;
    tbl->step_size_lut[3].u = 0x200;

    do {
        f32 r, vy;

        randUnitVec.m[0] = ((f32)rand_next() * 0.00003051f) - 0.5f;
        randUnitVec.m[1] = ((f32)rand_next() * 0.00003051f) - 0.5f;
        randUnitVec.m[2] = 0.0f;
        vec3_normalize(randUnitVec.m);
        randUnitVec.m[0] *= (f32)rand_next() * 0.00003051f * 0.14f;
        randUnitVec.m[1] *= (f32)rand_next() * 0.00003051f * 0.14f;
        r = (f32)rand_next() * 0.00003051f;
        tmp = (f32)i * 0.03125f;
        tmp -= 0.4f;
        randUnitVec.m[2] = r * 0.25f;

        (tbl->gravity_accel_lut + i)->x = 0;
        (tbl->gravity_accel_lut + i)->y = 0;
        (tbl->rise_vel_lut + i)->x = 0;
        (tbl->rise_vel_lut + i)->y = 0;
        (tbl->radial_vel_lut + i)->x = (s16)(randUnitVec.m[0] * 4096.0f);
        (tbl->radial_vel_lut + i)->y = (s16)(randUnitVec.m[1] * 4096.0f);
        (tbl->radial_vel_lut + i)->z = (s16)(randUnitVec.m[2] * 4096.0f);
        (tbl->gravity_accel_lut + i)->z = (s16)(-tmp * 4096.0f);
        (tbl->rise_vel_lut + i)->z = (s16)((((f32)rand_next() * 0.00003051f) + 0.5f) * 450.0f);

        randUnitVec.m[0] = ((f32)rand_next() * 0.00003051f) - 0.5f;
        randUnitVec.m[1] = ((f32)rand_next() * 0.00003051f) - 0.5f;
        randUnitVec.m[2] = ((f32)rand_next() * 0.00003051f) - 0.5f;
        vec3_normalize(randUnitVec.m);
        tmp = ((f32)rand_next() * 0.00003051f * 0.15f) + 0.02f;
        randUnitVec.m[0] *= tmp;
        randUnitVec.m[1] *= tmp;
        randUnitVec.m[2] *= tmp;
        (tbl->sphere_vel_lut + i)->x = (s16)(randUnitVec.m[0] * 4096.0f);
        (tbl->sphere_vel_lut + i)->y = (s16)(randUnitVec.m[1] * 4096.0f);
        (tbl->sphere_vel_lut + i)->z = (s16)(randUnitVec.m[2] * 4096.0f);
        randUnitVec.m[0] *= 0.2f;
        randUnitVec.m[1] *= 0.2f;
        randUnitVec.m[2] *= 0.2f;
        (tbl->slow_sphere_vel_lut + i)->x = (s16)(randUnitVec.m[0] * 4096.0f);
        (tbl->slow_sphere_vel_lut + i)->y = (s16)(randUnitVec.m[1] * 4096.0f);
        (tbl->slow_sphere_vel_lut + i)->z = (s16)(randUnitVec.m[2] * 4096.0f);

        randUnitVec.m[0] = (((f32)rand_next() * 0.00003051f) - 0.5f) * 0.8f;
        randUnitVec.m[1] = ((f32)rand_next() * 0.00003051f * -2.0f) - 0.8f;
        randUnitVec.m[2] = ((f32)rand_next() * 0.00003051f * 0.8f) + 0.2f;
        (tbl->splash_vel_lut + i)->x = (s16)(randUnitVec.m[0] * 300.0f);
        (tbl->splash_vel_lut + i)->y = (s16)(randUnitVec.m[1] * 300.0f);
        (tbl->splash_vel_lut + i)->z = (s16)(randUnitVec.m[2] * 300.0f);

        randUnitVec.m[0] = ((f32)rand_next() * 0.00003051f) - 0.5f;
        randUnitVec.m[1] = ((f32)rand_next() * 0.00003051f) - 0.5f;
        randUnitVec.m[2] = 0.0f;
        vec3_normalize(randUnitVec.m);
        randUnitVec.m[0] *= (f32)rand_next() * 0.00003051f * 0.2f;
        vy = randUnitVec.m[1] * ((f32)rand_next() * 0.00003051f * 0.2f);
        (tbl->disc_vel_lut + i)->x = (s16)(randUnitVec.m[0] * 4096.0f);
        (tbl->disc_vel_lut + i)->z = (s16)(randUnitVec.m[2] * 4096.0f);
        randUnitVec.m[1] = vy;
        (tbl->disc_vel_lut + i)->y = (s16)(vy * 4096.0f);
        i++;
    } while (i < 0x20);

    return tbl;
}

/* --- member 1: particle_system_alloc --- */


void *particle_system_alloc(u8 *pBaseBuf, s32 sysTypeCode, u16 entryIdxU16, s32 allocSizeBytes) {
    Rs3dParticleSys *sys;
    RenderNode *node;
    Rs3dParticleChunk *chunk;
    Rs3dParticleState *states;
    s32 n_chunks;
    s32 chunk_bytes;
    s32 state_bytes;
    s32 total;
    s32 i;
    s32 k;
    u32 idx_val;

    sys = heap_alloc(0xF0, 0);
#ifdef PC_PORT
    /* PC_PORT: Retail 4MB N64 had slightly more free guest heap headroom because
     * PC widescreen render buffers consume additional bytes from the 4MB arena;
     * in dense FX levels like l12 (Mine Car), heap_alloc can return NULL in 4MB
     * mode. Guard NULL here instead of faulting inside mem_zero_dcache (the
     * caller sithParticle_Initalize already handles a NULL return cleanly). */
    if (sys == NULL) {
        return NULL;
    }
#endif
    mem_zero_dcache(sys, 0xF0);
    n_chunks = (allocSizeBytes + 0x1F) >> 5;
    sys->chunks = (u32)heap_alloc(n_chunks * sizeof(Rs3dParticleChunk), 0);
    sys->states = (u32)heap_alloc(n_chunks << 8, 0);
#ifdef PC_PORT
    /* PC_PORT: Guard partial 4MB heap exhaustion on chunks/states so
     * mem_zero_dcache never receives NULL, freeing any partial allocation. */
    if (sys->chunks == 0 || sys->states == 0) {
        if (sys->states != 0) {
            heap_free(F5_PTR(void, sys->states));
        }
        if (sys->chunks != 0) {
            heap_free(F5_PTR(void, sys->chunks));
        }
        heap_free(sys);
        return NULL;
    }
#endif
    mem_zero_dcache(F5_PTR(Rs3dParticleChunk, sys->chunks), n_chunks * sizeof(Rs3dParticleChunk));
    mem_zero_dcache(F5_PTR(Rs3dParticleState, sys->states), n_chunks << 8);
    sys->node_list_head = (u32)(&sys->first_node);
    node = &sys->node;
    sys->type = sysTypeCode;
    sys->first_node = (u32)node;
    node->owner = (u32)sys;
    node->dl_cmd = F5_RNODE_CMD_PARTICLE_SYS;
    node->alloc_byte_view.b.xlu_sort_bucket = F5_XLU_SORT_BUCKET_MAX;

    switch (sysTypeCode) {
    case PARTICLE_SYS_RADIAL_FOUNTAIN:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = F5_PTR(Rs3dParticleChunk, sys->chunks);
        for (i = 0; i < 32; i++) {
            s32 vx = (s16)((rand_next() & 0xFF) - 0x7F);
            chunk->vels[i].vx = vx;
            chunk->vels[i].vy = (rand_next() & 0xFF) - 0x7F;
        }
        chunk->states = (u32)states;
        chunk->lut_a = (u32)(pBaseBuf + 0x140);
        chunk->lut_b = (u32)(pBaseBuf + 0x240);
        chunk->next = (u32)NULL;
        chunk->free_head = -1;
        for (i = 0; i < 32; i++) {
            states[i].life = (u32)(4096.0f / (((f32)rand_next() * 0.00003051f * 1.7f) + 0.8f));
        }
        sys->flags = 0x663;
        sys->emit_w = 0x40;
        sys->emit_h = 0x40;
        sys->vel_table_a = (u32)(pBaseBuf + 0x840);
        sys->vel_table_b = (u32)(pBaseBuf + 0xC40);
        sys->scaleY = 0.01f;
        sys->scaleX = 0.01f;
        sys->rate_base = 8.0f;
        sys->rate_scaled = 10.666667f;
        break;

    case PARTICLE_SYS_WEATHER_STREAM:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = NULL;
        for (k = 0; k < n_chunks; k++) {
            chunk = &F5_PTR(Rs3dParticleChunk, sys->chunks)[k];
            for (i = 0; i < 32; i++) {
                chunk->vels[i].vx = (rand_next() & 0x1FF) - 0xFF;
                chunk->vels[i].vy = (rand_next() & 0x1FF) - 0xFF;
            }
            chunk->states = (u32)(&states[k * 32]);
            chunk->lut_a = (u32)(pBaseBuf + 0x140);
            chunk->lut_b = (u32)(pBaseBuf + 0x240);
            chunk->next = (u32)(chunk + 1);
            chunk->free_head = -1;
        }
        chunk->next = (u32)NULL;
        for (i = 0; i < n_chunks * 32; i++) {
            states[i].life = (u32)(4096.0f / (((f32)rand_next() * 0.00003051f) + 0.9f));
        }
        sys->flags = 0x4663;
        sys->emit_w = 0x40;
        sys->emit_h = 0x40;
        sys->vel_table_a = (u32)(pBaseBuf + 0x940);
        sys->vel_table_b = (u32)(pBaseBuf + 0xC40);
        sys->scaleY = 0.01f;
        sys->scaleX = 0.01f;
        sys->rate_base = 127.0f;
        sys->rate_scaled = 169.33334f;
        sys->rand_mask_x = 0x1FF;
        sys->rand_mask_y = 0x1FF;
        sys->rand_mask_z = 0x1F;
        sys->bias_x = -0x100;
        sys->bias_y = -0x100;
        sys->bias_z = -0x14;
        break;

    case PARTICLE_SYS_SPHERE_BURST:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = F5_PTR(Rs3dParticleChunk, sys->chunks);
        for (i = 0; i < 32; i++) {
            chunk->vels[i].vx = (rand_next() & 0x3F) - 0x1F;
            chunk->vels[i].vy = (rand_next() & 0x3F) - 0x1F;
        }
        chunk->states = (u32)states;
        chunk->lut_a = (u32)(pBaseBuf + 0x340);
        chunk->free_head = -1;
        chunk->next = (u32)NULL;
        for (i = 0; i < 32; i++) {
            Rs3dParticleState *st = &states[i];
            s32 val = (s32)(4096.0f / (((f32)rand_next() * 0.00003051f * 0.5f) + 0.15f));
            if (val > 0) {
                st->life = (val > 0x7FFF) ? 0x7FFF : val;
            } else {
                st->life = 1;
            }
        }
        sys->flags = 0x263;
        sys->emit_w = 0x40;
        sys->emit_h = 0x40;
        sys->vel_table_a = (u32)(pBaseBuf + 0x840);
        sys->vel_table_b = (u32)(pBaseBuf + 0xC40);
        sys->scaleY = 0.005f;
        sys->scaleX = 0.005f;
        sys->rate_base = 8.0f;
        sys->rate_scaled = 10.666667f;
        break;

    case PARTICLE_SYS_SPLASH:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = F5_PTR(Rs3dParticleChunk, sys->chunks);
        for (i = 0; i < 32; i++) {
            chunk->vels[i].vy = rand_next() & 0x1F;
        }
        chunk->states = (u32)states;
        chunk->lut_a = (u32)(pBaseBuf + 0x540);
        chunk->free_head = -1;
        chunk->next = (u32)NULL;
        for (i = 0; i < 32; i++) {
            states[i].life = (u32)(4096.0f / (((f32)rand_next() * 0.00003051f * 0.4f) + 0.15f));
        }
        sys->flags = 0x263;
        sys->emit_w = 0x40;
        sys->emit_h = 0x40;
        sys->vel_table_a = (u32)(pBaseBuf + 0xA40);
        sys->scaleY = 0.005f;
        sys->scaleX = 0.005f;
        sys->rate_base = 31.0f;
        sys->rate_scaled = 41.333336f;
        sys->vel_table_b = (u32)(pBaseBuf + 0xC40);
        break;

    case PARTICLE_SYS_DISC_SPRAY:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = NULL;
        for (k = 0; k < n_chunks; k++) {
            chunk = &F5_PTR(Rs3dParticleChunk, sys->chunks)[k];
            for (i = 0; i < 32; i++) {
                chunk->vels[i].vx = (rand_next() & 0x3F) - 0x20;
                chunk->vels[i].vy = (rand_next() & 0x3F) - 0x20;
            }
            chunk->states = (u32)(&states[k * 32]);
            chunk->lut_a = (u32)(pBaseBuf + 0x640);
            chunk->next = (u32)(chunk + 1);
            chunk->free_head = -1;
        }
        chunk->next = (u32)NULL;
        for (i = 0; i < n_chunks * 32; i++) {
            states[i].seed_phase = rand_next() & 0xFF;
            states[i].life = (u32)(4096.0f / (((f32)rand_next() * 0.00003051f * 0.7f) + 0.3f));
        }
        sys->flags = 0x263;
        sys->emit_w = 0x40;
        sys->emit_h = 0x40;
        sys->vel_table_a = (u32)(pBaseBuf + 0xA40);
        sys->scaleY = 0.006f;
        sys->scaleX = 0.006f;
        sys->rate_base = 127.0f;
        sys->rate_scaled = 169.33334f;
        sys->vel_table_b = (u32)(pBaseBuf + 0xC40);
        break;

    case PARTICLE_SYS_SPARK_PUFF:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = F5_PTR(Rs3dParticleChunk, sys->chunks);
        chunk->states = (u32)states;
        chunk->lut_a = (u32)(pBaseBuf + 0x440);
        chunk->free_head = -1;
        chunk->next = (u32)NULL;
        for (i = 0; i < 32; i++) {
            chunk->vels[i].vx = (rand_next() & 0xF) - 8;
            chunk->vels[i].vy = (rand_next() & 0xF) - 8;
            chunk->vels[i].vz = (rand_next() & 0xF) - 8;
            chunk->vels[i].flags = rand_next() & 0xC;
        }
        for (i = 0; i < 32; i++) {
            states[i].life = (u32)(4096.0f / (((f32)rand_next() * 0.00003051f * 0.9f) + 1.0f));
        }
        sys->flags = 0x223;
        sys->emit_w = 0x40;
        sys->emit_h = 4;
        sys->vel_table_a = (u32)(pBaseBuf + 0x840);
        sys->vel_table_b = (u32)(pBaseBuf + 0xF40);
        sys->scaleY = 0.025f;
        sys->scaleX = 0.025f;
        sys->rate_base = 10.0f;
        sys->rate_scaled = 13.333334f;
        break;

    case PARTICLE_SYS_RISING_MIST:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = F5_PTR(Rs3dParticleChunk, sys->chunks);
        chunk->states = (u32)states;
        chunk->lut_a = (u32)(pBaseBuf + 0x440);
        chunk->free_head = -1;
        chunk->next = (u32)NULL;
        for (i = 0; i < 32; i++) {
            chunk->vels[i].vx = (rand_next() & 0xF) - 8;
            chunk->vels[i].vy = (rand_next() & 0xF) - 8;
            chunk->vels[i].vz = rand_next() & 0x3F;
        }
        for (i = 0; i < 32; i++) {
            states[i].life = (u32)(4096.0f / (((f32)rand_next() * 0.00003051f * 0.4f) + 1.0f));
        }
        sys->flags = 0x263;
        sys->emit_w = 0x40;
        sys->emit_h = 0x40;
        sys->vel_table_a = (u32)(pBaseBuf + 0x940);
        sys->vel_table_b = (u32)(pBaseBuf + 0xE40);
        sys->scaleY = 0.03f;
        sys->scaleX = 0.03f;
        sys->rate_base = 24.0f;
        sys->rate_scaled = 32.0f;
        break;

    case PARTICLE_SYS_SHOCKWAVE_RING:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = F5_PTR(Rs3dParticleChunk, sys->chunks);
        for (i = 0; i < 32; i++) {
            f32 angle = (f32)rand_next() * 0.00003051f * 360.0f * F5_DEG2RAD_F;
            f32 partSpeed = ((f32)rand_next() * 0.00003051f * 45.0f) + 175.0f;
            chunk->vels[i].vx = (s16)(s32)(math_sin(angle) * partSpeed);
            chunk->vels[i].vy = (s16)(s32)(__cosf(angle) * partSpeed);
        }
        chunk->states = (u32)states;
        chunk->free_head = -1;
        chunk->next = (u32)NULL;
        for (i = 0; i < 32; i++) {
            states[i].life = (u32)(4096.0f / (((f32)rand_next() * 0.00003051f * 1.9f) + 7.0f));
        }
        sys->flags = 0x63;
        sys->emit_w = 0x40;
        sys->emit_h = 0x40;
        sys->vel_table_a = (u32)(pBaseBuf + 0x840);
        sys->vel_table_b = (u32)(pBaseBuf + 0xC40);
        sys->scaleY = 0.01f;
        sys->scaleX = 0.01f;
        sys->rate_base = 12.0f;
        sys->rate_scaled = 16.0f;
        break;

    case PARTICLE_SYS_RISING_SMOKE:
        states = F5_PTR(Rs3dParticleState, sys->states);
        chunk = F5_PTR(Rs3dParticleChunk, sys->chunks);
        for (i = 0; i < 32; i++) {
            chunk->vels[i].vx = (rand_next() & 0x7F) - 0x40;
            chunk->vels[i].vy = (rand_next() & 0x7F) - 0x40;
            chunk->vels[i].vz = rand_next() & 0x7F;
        }
        chunk->states = (u32)states;
        chunk->lut_a = (u32)(pBaseBuf + 0x740);
        chunk->free_head = -1;
        chunk->next = (u32)NULL;
        for (i = 0; i < 32; i++) {
            states[i].life = (u32)(4096.0f / (((f32)rand_next() * 0.00003051f * 0.5f) + 1.4f));
        }
        sys->flags = 0x263;
        sys->emit_w = 0x40;
        sys->emit_h = 0x40;
        sys->vel_table_a = (u32)(pBaseBuf + 0xB40);
        sys->vel_table_b = (u32)(pBaseBuf + 0xD40);
        sys->scaleY = 0.005f;
        sys->scaleX = 0.005f;
        sys->rate_base = 10.0f;
        sys->rate_scaled = 13.333334f;
        break;
    }

    idx_val = F5_PTR(Rs3dParticleSysWpEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries)[F5_PTR(s16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->mat_indices)[entryIdxU16]].tex_idx;
    sys->cur_block = (u32)F5_PTR(Rs3dParticleChunk, sys->chunks);
    sys->tex_idx = idx_val;
    node_pending_pair_clear(node);
    obj_texture_instance_coldtbl_register(node);
    return sys;
}
/* --- member 2: record_table64_age_sweep --- */

void record_table64_age_sweep(ParticleAgeSweepTable *recordTablePtr) {
    s32 i;
    for (i = 0; i < 64; i++) {
        void *p = recordTablePtr->entries[i];
        if (p != NULL) {
            if (recordTablePtr->ages[i]++ >= 9) {
                coldtbl_instance_flush_and_clear_obj_flag((u8 *)recordTablePtr->entries[i] + 0xA0);
                heap_free(F5_PTR_IDX_LOAD(recordTablePtr->entries[i], 0x3A, void));
                heap_free(F5_PTR_IDX_LOAD(recordTablePtr->entries[i], 0x39, void));
                heap_free(recordTablePtr->entries[i]);
                recordTablePtr->entries[i] = NULL;
                recordTablePtr->ages[i] = 0;
            }
        }
    }
}

/* --- member 3: record_table64_insert --- */

void record_table64_insert(void *new_rec_ptr)
{
  s32 slot_idx;
  ParticleAgeSweepTable *tbl;

  if (new_rec_ptr != NULL) {
    tbl = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->age_sweep_u32, ParticleAgeSweepTable);
    for (slot_idx = 0; slot_idx < 64; slot_idx++) {
      if (tbl->entries[slot_idx] == NULL) {
        tbl->entries[slot_idx] = new_rec_ptr;
        return;
      }
    }
    coldtbl_instance_flush_and_clear_obj_flag((u8 *)tbl->entries[0] + 0xa0);
    heap_free(F5_PTR_IDX_LOAD(tbl->entries[0], 0x3A, void));
    heap_free(F5_PTR_IDX_LOAD(tbl->entries[0], 0x39, void));
    heap_free(tbl->entries[0]);
    tbl->entries[0] = new_rec_ptr;
    tbl->ages[0] = 0;
  }
}

/* --- member 4: simple_quad_node_build --- */
/* @rodata_f32 0x437f0000=kSimpleQuadNode_Color255Scale 0x3dcccccd=kSimpleQuadNode_SizeScale */


s32 simple_quad_node_build(SithThing *quadObjPtr) {
    SithActorCombatState *actorState = (SithActorCombatState *)&quadObjPtr->flags2U.flags2;
    Rs3dParticleQuadNodeSub *particleQuadNodeSub = (F5_PTR_LOAD(&actorState->owner_eye_pos_flt, Rs3dParticleQuadNodeSub));
    f32 *m = particleQuadNodeSub->mtx;
    s32 *link = &particleQuadNodeSub->next;
    s32 c;
    f32 z;
    f32 s;
    s32 *head;
    s32 old;

    particleQuadNodeSub->life_step = frame_dt * actorState->pos.z;
    c = F5_PTR_LOAD(&wp_ctx_ptr, WpCtx)->tint_scale * 255.0f;
    particleQuadNodeSub->col[3] = 0xFF;
    particleQuadNodeSub->col[0] = c;
    particleQuadNodeSub->col[1] = c;
    particleQuadNodeSub->col[2] = c;
    s = actorState->turnRate * 0.1f;
    matrix_scale_init(m, s, s, s);
    rot_matrix_angle_scaled_call(m, actorState->pos.y);
    if (actorState->flags_view.flags & 2) {
        math_scalar_util_3(m, F5_PTR(void, actorState->util_3_s32 + 0x40), m);
        z = 0.0f;
        m[11] = z;
        m[10] = z;
        m[9] = z;
    }
    vec3_add_inplace(m, quadObjPtr->pos.x, quadObjPtr->pos.y, quadObjPtr->pos.z);
    head = F5_PTR_GET(g_sithRender_pActiveCameraCtx, s32);
    old = *head;
    *head = (s32)link;
    *link = old;
    return 1;
}