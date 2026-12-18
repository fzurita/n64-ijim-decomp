/* MATCHING TIER-1 C FUNCTION: actor_input_poll_tick @ 0x41050990 (456 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "sith_ai_types.h"


extern void arm_poll_timer(f32 arg0);
extern void hud_quick_slots_input_update(SithThing *);
extern void sithPlayerControls_Process(SithThing *, f32);
extern void sithWeapon_ProcessWeaponControls(SithThing *);
extern void jonesCog_EndLevelFunc(s32);
extern f32 actor_input_float_table[];
extern s32 mode_cell_ptr;
extern f32 frame_dt;
extern s8 sithCog_cutsceneSkipCountdown;
extern f32 time_accum_f;
extern u8 title_timeout_flag;
extern u8 g_attract_input_abort_flag;
extern u8 sithCamera_bCutsceneCamActive;
extern EngineGameState g_engine_game_state;
extern u32 g_sithCog_pUiControlCog;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern u8 sithCamera_bCutsceneDisabled;
extern s32 sithPlayerControls_stickTiltMag;

void actor_input_poll_tick(void) {
    SithThing *actor = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    s32 sweepIdx;

    sithPlayerControls_stickTiltMag = 0;
    sithWeapon_ProcessWeaponControls(actor);
    if (title_timeout_flag != 0) {
        if (sithCamera_bCutsceneCamActive == 0) {
#ifdef PC_PORT
            if (sithCog_cutsceneSkipCountdown == -1 && (((ActorInputModeLatch *)(g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u))->cutscene_skip_latch == 0 || ((ActorInputModeLatch *)(g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u))->mode_code_u8 != 0x1D) /* [pc_port H13/T254] NULL latch -> phys0 alias (retail lbu 4/5(0)) */) {
#else
            if (sithCog_cutsceneSkipCountdown == -1 && (((ActorInputModeLatch *)g_sithCog_pUiControlCog)->cutscene_skip_latch == 0 || ((ActorInputModeLatch *)g_sithCog_pUiControlCog)->mode_code_u8 != 0x1D)) {
#endif
                if (time_accum_f > actor_input_float_table[mode_cell_ptr] || g_attract_input_abort_flag != 0) {
                    arm_poll_timer(1.0f);
                }
            }
            return;
        }
    }
    if (mode_cell_ptr == 0xC && g_engine_game_state.alt_mode_flag == 0) {
        if (time_accum_f > 10.0f && sithCamera_bCutsceneCamActive == 0) {
            for (sweepIdx = 0; sweepIdx < 0xA; sweepIdx++) {
                g_engine_game_state.bitfield10[(mode_cell_ptr * 10 + sweepIdx) >> 3] |= 1 << ((mode_cell_ptr * 10 + sweepIdx) & 7);
            }
            jonesCog_EndLevelFunc(0);
        }
    } else if (sithCamera_bCutsceneDisabled == 0 && !(actor->flags2U.flags2 & 0x200000) && !(actor->flagsU.flags & 0x200)) {
        sithPlayerControls_Process(actor, frame_dt);
        hud_quick_slots_input_update(actor);
    }
}