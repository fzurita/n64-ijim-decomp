/* MATCHING TIER-1 GROUP TU (12 fns): pad_edge_filter_per_channel + pad_button_states_reset + pad_is_connected + input_held_buttons + input_pressed_buttons + pad_wait_all_released + pad_buttons_clear_mask + pad_stick_x_get + pad_stick_y_get + pad_buttons_with_stick_read + pad_analog_x_raw_float + pad_analog_y_raw_float
   union 0x41001c60..0x41002034 (980 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): pad_edge_filter_per_channel --- */

extern int input_held_buttons();
extern s32 accumulator_reset_held_word;
extern s32 g_pad_pressed_buttons;

extern s16 pad_slot_hardware_records;
extern u32 pad_buttons_with_stick_read(u8 padSlotIdx);
extern s32 pad_records_pump();
extern f32 pad_analog_x_raw_float(u8 padSlotIndexByte);
extern f32 pad_analog_y_raw_float(u8 padSlotIndexByte);
extern EngineGameState g_engine_game_state;
extern u8 title_timeout_flag;
extern u8 g_attract_input_abort_flag;
extern void sndFXStartEx(s32, s32, s32, s32);
extern u8 g_no_controller_flag;

void pad_edge_filter_per_channel(void)

{
  u32 cur_buttons;
  u32 prev_buttons;
  u32 *cur_state_ptr;
  u32 port_index;
  u32 *edge_state_ptr;
  
  port_index = 0;
  cur_state_ptr = (u32 *)&accumulator_reset_held_word;
  edge_state_ptr = (u32 *)&g_pad_pressed_buttons;
  do {
    cur_buttons = input_held_buttons(port_index & 0xff);
    prev_buttons = *cur_state_ptr;
    *cur_state_ptr = cur_buttons;
    cur_state_ptr = cur_state_ptr + 1;
    port_index = port_index + 1;
    *edge_state_ptr = cur_buttons & ~prev_buttons;
    edge_state_ptr = edge_state_ptr + 1;
  } while (port_index < 4);
  return;
}

/* --- member 1: pad_button_states_reset --- */

void pad_button_states_reset(void)

{
  int array_byte_off;
  u32 clear_index;

  clear_index = 0;
  do {
    array_byte_off = clear_index * 4;
    clear_index = clear_index + 1 & 0xff;
    *(u32 *)(((u8 *)(&g_pad_pressed_buttons)) + array_byte_off) = 0;
    *(u32 *)(((u8 *)(&accumulator_reset_held_word)) + array_byte_off) = 0;
  } while (clear_index < 4);
  return;
}

/* --- member 2: pad_is_connected --- */


s32 pad_is_connected(u32 index)

{
  return ((struct Rs3dPadProbeStatusRec *)((index & 0xff) * 6 + (s32)&pad_slot_hardware_records))->status == 1;
}

/* --- member 3: input_held_buttons --- */

int input_held_buttons(u32 button_bits)

{
  return pad_buttons_with_stick_read(button_bits & 0xff);
}

/* --- member 4: input_pressed_buttons --- */

s32 input_pressed_buttons(s32 button_index_byte) {
    return (&g_pad_pressed_buttons)[button_index_byte & 0xFF];
}

/* --- member 5: pad_wait_all_released --- */

void pad_wait_all_released(u8 arg_flag_1)
{
  unsigned short poll_result;
  while (poll_result = pad_buttons_with_stick_read(arg_flag_1), poll_result != 0)
  {
    pad_records_pump();
#ifdef PC_PORT
    /* PC_PORT: pad_records_pump() only copies cached SI replies under an uncontended
     * mutex; on N64 interrupts preempt this loop so the pad daemon polls new button
     * state, whereas on PC's cooperative fiber scheduler holding a button would spin
     * forever without yielding to the pad event daemon fiber. */
    {
      extern void osYieldThread(void);
      osYieldThread();
    }
#endif
  }

  return;
}

/* --- member 6: pad_buttons_clear_mask --- */

void pad_buttons_clear_mask(u32 array_slot_index,u32 clear_mask_bits,u8 arg_flag_3)

{
  int array_byte_off;
  
  array_byte_off = array_slot_index & 0xff;
  (&g_pad_pressed_buttons)[array_byte_off] &= ~clear_mask_bits;
  if (arg_flag_3 != 0) {
    (&accumulator_reset_held_word)[array_byte_off] &= ~clear_mask_bits;
  }
  return;
}

/* --- member 7: pad_stick_x_get --- */

f32 pad_stick_x_get(u8 byte_arg)

{
  return pad_analog_x_raw_float(byte_arg);
}

/* --- member 8: pad_stick_y_get --- */

f32 pad_stick_y_get(u8 byte_arg)

{
  return pad_analog_y_raw_float((u32)byte_arg);
}

/* --- member 9: pad_buttons_with_stick_read --- */


u32 pad_buttons_with_stick_read(u8 padSlotIdx) {
    u32 btns = 0;

    if (((Rs3dPadBtnSlot *)(&pad_slot_hardware_records))[padSlotIdx].mode_code_u8 == 1) {
        btns = ((Rs3dPadBtnSlot *)(&pad_slot_hardware_records))[padSlotIdx].pad_held_buttons_getter_tbl_word;
    }
    if (pad_analog_x_raw_float(padSlotIdx) < -0.45f) {
        btns |= F5_PAD_STICK_LEFT;
    }
    if (pad_analog_x_raw_float(padSlotIdx) > 0.45f) {
        btns |= F5_PAD_STICK_RIGHT;
    }
    if (pad_analog_y_raw_float(padSlotIdx) < -0.45f) {
        btns |= F5_PAD_STICK_DOWN;
    }
    if (pad_analog_y_raw_float(padSlotIdx) > 0.45f) {
        btns |= F5_PAD_STICK_UP;
    }
    if (g_engine_game_state.pad_ready_flag != 0) {
        return 0;
    }
    if (title_timeout_flag != 0) {
        if (btns != 0) {
            if (g_attract_input_abort_flag == 0) {
                sndFXStartEx(0x2F6, 0x50, 0x40, 0);
            }
            g_attract_input_abort_flag = 1;
        }
        return 0;
    }
    return btns;
}
/* --- member 10: pad_analog_x_raw_float --- */
/* @rodata_f32 0x3c000000=kRodata_pad_analog_x_raw_float_0p0078125_f32 */


f32 pad_analog_x_raw_float(u8 padSlotIndexByte) {
    if ((g_no_controller_flag != 0) || (title_timeout_flag != 0)) {
        return 0.0f;
    }
    return (f32) (s32) ((Rs3dPadAnalogXSlot *)&pad_slot_hardware_records)[padSlotIndexByte].analog_x_raw_s8 * 0.0078125f;
}
/* --- member 11: pad_analog_y_raw_float --- */
/* @rodata_f32 0x3c000000=kPadAnalogY_Inv128Scale */


f32 pad_analog_y_raw_float(u8 padSlotIndexByte) {
    if ((g_no_controller_flag != 0) || (title_timeout_flag != 0)) {
        return 0.0f;
    }
    return (f32) (s32) ((Rs3dPadAnalogYSlot *)&pad_slot_hardware_records)[padSlotIndexByte].analog_y_raw_s8 * 0.0078125f;
}