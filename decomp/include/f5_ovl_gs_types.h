#ifndef IJIM_F5_OVL_GS_TYPES_H
#define IJIM_F5_OVL_GS_TYPES_H

/* f5_ovl_gs_types.h -- struct types relocated verbatim from matched overlay
 * functions that still defined local byte-padded structs in their .c bodies
 * (lane pad_w3_final11). Field order, types and sizes are preserved exactly
 * from the original local definitions, except _gs_base_p_4004d0d8 below.
 * Unaccessed gap bytes keep honest u8 _pad[N] fields.
 * Primitive typedefs (u8/s8/u16/s16/u32/s32/f32/...) and NULL come from
 * f5_ovl_types.h via types.h.
 *
 * Wave16-W6 partition finish: the 13 offset-view _st_* structs were deleted.
 * Their sole gs-include store users migrated onto anchored canons
 * (title_letter_wheel_pose_set->HandleObj, title_artwork_intro_timers_reset->
 * TitleAnimCtx, logo_tex_name_special_flags_apply->HmtEntry); the
 * SithThingPosXView/74/78 spellings in sithPlayerControls_ProcessActivateAction come from
 * the identical sith_world_types.h copies (that TU never includes this
 * header), and no header embedded any _st_* type.
 * Wave19-W5: the remaining 7 attract_factor_letters_update defs deleted -- sole
 * users attract_gear_logo_update/b migrated to the f5_ovl_ui_types.h canons
 * (Wave18-W3, re-verified vs current store: zero effective gs users;
 * embed-checked, no header includes this header). */

#include "f5_ovl_types.h"

/* (defs deleted Wave19-W5; see header comment) */







#endif
