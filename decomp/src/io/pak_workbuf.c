/* MATCHING TIER-1 GROUP TU (8 fns): pak_workbuf_eeprom_format_verify + set_engine_event_callback + pak_workbuf_write_gated_dispatch + pak_workbuf_read_gated_dispatch + invoke_engine_event_cb_if_set + pak_workbuf_globals_bind + drive_workbuf_copy_tag_dispatch + drive_workbuf_read_crc_verify_copy
   union 0x40005520..0x40005b98 (1656 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"
#include "types.h"

/* --- member 0 (head): pak_workbuf_eeprom_format_verify --- */

extern PakCfg pak_eeprom_cfg_block;
extern u32 engine_event_cb_pp;
extern u8 g_pak_workbuf_initialized;
extern s32 g_pak_eeprom_entry_stride;
extern u32 g_pak_io_workbuf_ptr;
extern s32 g_pak_dispatch_mode;
extern s32 pak_resp_queue_h_w;
extern u8 g_pak_eeprom_present;
extern u8 pak_workbuf_eeprom_format_flag[];
extern void c_memcpy(void *, void *, s32);
extern void pak_workbuf_globals_bind(void);
extern void *heap_alloc(u32, s32);
extern void heap_free(void *);
extern void event_gate_idle_stop_thread(void);
extern void event_gate_reset_start_thread(void);
extern s32 osEepromProbe(s32);
extern u32 adler32(u32, void *, u32);
extern s32 osEepromLongRead(void *, u8, void *, int);
#ifdef PC_PORT
/* PC_PORT: On MIPS O32, callers pass the event code in $a0 and retail
 * invoke_engine_event_cb_if_set(void) tail-calls engine_event_cb_pp with $a0
 * still live. On x86-64 the unprototyped 0-arg wrapper drops the argument. */
extern s32 invoke_engine_event_cb_if_set(s32);
#else
extern s32 invoke_engine_event_cb_if_set();
#endif
extern s32 bcmp(void *, void *, s32);
extern void mem_zero_dcache(void *, s32);
extern s32 osEepromLongWrite(void *, u8, void *, int);

extern s32 drive_workbuf_copy_tag_dispatch();
extern s32 drive_workbuf_read_crc_verify_copy();
extern s32 pad_motor_ramp_tick_all_channels_msgq;
extern s32 pad_type_entries;
extern s32 g_pad_connected_bitmask;
extern s32 g_pak_pad_bitmask_ptr;
extern s32 g_pak_pad_status_ptr;
extern s32 drive_payload_data_len;

s32 pak_workbuf_eeprom_format_verify(void *pInitData, void *eventCbPtrWord)
{
  u32 adlerWorkArr[16];
  s32 r;
  s32 i;
  u8 *entry;
  u32 crc;
  engine_event_cb_pp = (u32)eventCbPtrWord;
  c_memcpy(&pak_eeprom_cfg_block, pInitData, 0x20);
  g_pak_workbuf_initialized = 1;
  pak_workbuf_globals_bind();
  g_pak_eeprom_entry_stride = pak_eeprom_cfg_block.entry_data_size + 8;
  g_pak_io_workbuf_ptr = (u32)heap_alloc(pak_eeprom_cfg_block.entry_data_size + 0x108, 0x80);
  g_pak_dispatch_mode = (pak_eeprom_cfg_block.eeprom_data_size != 0) ? (1) : (2);
  event_gate_idle_stop_thread();
  g_pak_eeprom_present = 0 != osEepromProbe(pak_resp_queue_h_w);
  event_gate_reset_start_thread();
  if (pak_eeprom_cfg_block.eeprom_data_size == 0)
  {
    goto ret1;
  }
  {
    if (g_pak_eeprom_present == 0)
    {
      invoke_engine_event_cb_if_set(8);
      return 0;
    }
    if (g_pak_eeprom_present != 1)
    {
      goto ret1;
    }
    adlerWorkArr[1] = (((u32) ((u16) pak_eeprom_cfg_block.entry_data_size)) << 16) | pak_eeprom_cfg_block.entry_count;
    adlerWorkArr[0] = adler32(adler32(0, 0, 0), &adlerWorkArr[1], 4);
    retry:
    event_gate_idle_stop_thread();

    r = osEepromLongRead(((u32)pak_resp_queue_h_w), 0, pak_workbuf_eeprom_format_flag, 8);
    event_gate_reset_start_thread();
    if (r != 0)
    {
      if (invoke_engine_event_cb_if_set(9) == 1)
      {
        goto retry;
      }
      if (pak_workbuf_eeprom_format_flag)
      {
        g_pak_eeprom_present = 0;
        g_pak_dispatch_mode = 2;
        return 0;
      }
      else
      {
        g_pak_eeprom_present = 0;
        g_pak_dispatch_mode = 2;
        return 0;
      }
    }
    if (bcmp(adlerWorkArr, pak_workbuf_eeprom_format_flag, 8) == 0)
    {
      goto ret1;
    }
    {
      s32 t = invoke_engine_event_cb_if_set(8);
      if (t == 1)
      {
        goto retry;
      }
      if (t != 2)
      {
        return 0;
      }
    }
    if (((u32) pak_eeprom_cfg_block.eeprom_data_size) < ((u32) ((pak_eeprom_cfg_block.entry_count * g_pak_eeprom_entry_stride) + 8)))
    {
      invoke_engine_event_cb_if_set(2);
      return 0;
    }
    {
      u8 *buf;
      buf = (u8 *) heap_alloc(pak_eeprom_cfg_block.eeprom_data_size, 8);
      mem_zero_dcache(buf, pak_eeprom_cfg_block.eeprom_data_size);
      for (i = 0; i < ((s32) pak_eeprom_cfg_block.entry_count); i++)
      {
        entry = &buf[(i * (pak_eeprom_cfg_block.entry_data_size + 8)) + 8];
        crc = adler32(adler32(0, 0, 0), entry + 8, pak_eeprom_cfg_block.entry_data_size);
        *((u32 *) entry) = crc;
      }

      send_loop:
      event_gate_idle_stop_thread();

      if (osEepromLongWrite(((u32)pak_resp_queue_h_w), 0, buf, pak_eeprom_cfg_block.eeprom_data_size) != 0)
      {
        event_gate_reset_start_thread();
        if (invoke_engine_event_cb_if_set(9) == 1)
        {
          goto send_loop;
        }
        g_pak_eeprom_present = 0;
        g_pak_dispatch_mode = 2;
        heap_free(buf);
        return 0;
      }
      else
      {
        r = osEepromLongWrite(((u32)pak_resp_queue_h_w), 0, adlerWorkArr, 8);
        event_gate_reset_start_thread();
        if (r == 0)
        {
          goto retry_free;
        }
      }
      if (invoke_engine_event_cb_if_set(9) == 1)
      {
        goto send_loop;
      }
      g_pak_eeprom_present = 0;
      g_pak_dispatch_mode = 2;
      heap_free(buf);
      return 0;
      retry_free:
      heap_free(buf);
      goto retry;
    }
  }
  ret1:
  return 1;

}

/* --- member 1: set_engine_event_callback --- */

void set_engine_event_callback(s32 event_callback_value) {
    engine_event_cb_pp = event_callback_value;
}

/* --- member 2: pak_workbuf_write_gated_dispatch --- */


s32 pak_workbuf_write_gated_dispatch(s32 dispatchMode, u32 case2GateWord, s32 eepromBlockScale, s32 unusedBufPtrArg, s32 srcDataPtr, s32 copyLenBytes) {
    s32 ret = 0;

    if (dispatchMode == 0) {
        dispatchMode = g_pak_dispatch_mode;
    }
    event_gate_idle_stop_thread();
    switch (dispatchMode) {
    case SAVE_DEV_EEPROM:
        ret = drive_workbuf_copy_tag_dispatch(eepromBlockScale, srcDataPtr, copyLenBytes);
        break;
    case SAVE_DEV_MEMPAK:
        if (case2GateWord >= 4) {
            return 10;
        }
        break;
    default:
        ret = 1;
        break;
    }
    event_gate_reset_start_thread();
    return ret;
}

/* --- member 3: pak_workbuf_read_gated_dispatch --- */


s32 pak_workbuf_read_gated_dispatch(s32 dispatchMode, u32 case2GateWord, s32 workbufSectorIdx, void *dstBufPtr, s32 copyLenBytes) {
    s32 ret = 0;

    if (dispatchMode == 0) {
        dispatchMode = g_pak_dispatch_mode;
    }
    event_gate_idle_stop_thread();
    switch (dispatchMode) {
    case SAVE_DEV_EEPROM:
        ret = drive_workbuf_read_crc_verify_copy(workbufSectorIdx, dstBufPtr, copyLenBytes);
        break;
    case SAVE_DEV_MEMPAK:
        if (case2GateWord >= 4) {
            return 10;
        }
        break;
    default:
        ret = 1;
        break;
    }
    event_gate_reset_start_thread();
    return ret;
}

/* --- member 4: invoke_engine_event_cb_if_set --- */

#ifdef PC_PORT
/* PC_PORT: Retail N64 relied on MIPS $a0 surviving into engine_event_cb_pp
 * (eeprom_verify_status_classify(s32)); forward the event code explicitly. */
s32 invoke_engine_event_cb_if_set(s32 evt) {
    if (engine_event_cb_pp != 0) {
        return F5_FPTR_CAST(engine_event_cb_pp, F5S32FromS32Fn)(evt);
    }
    return 0;
}
#else
s32 invoke_engine_event_cb_if_set(void) {
    if (engine_event_cb_pp != 0) {
        return F5_CALL_S32_FN(engine_event_cb_pp);
    }
    return 0;
}
#endif

/* --- member 5: pak_workbuf_globals_bind --- */

void pak_workbuf_globals_bind(void)

{
  pak_resp_queue_h_w = ((s32)&pad_motor_ramp_tick_all_channels_msgq);
  g_pak_pad_bitmask_ptr = ((s32)&g_pad_connected_bitmask);
  g_pak_pad_status_ptr = &pad_type_entries;
  return;
}

/* --- member 6: drive_workbuf_copy_tag_dispatch --- */
typedef struct {
    s32 crc;
    s32 pad4;
} WorkHdr;
s32 drive_workbuf_copy_tag_dispatch(s32 eepromBlockScaleArg, void *srcDataPtr, s32 copyLenArg) {
    WorkHdr *hdr = (WorkHdr *)g_pak_io_workbuf_ptr;
    u8 *buf;
    u32 h;
    s32 crc;
    u8 n;
    mem_zero_dcache(hdr, g_pak_eeprom_entry_stride);
    buf = (u8 *)hdr + 8;
    c_memcpy(buf, srcDataPtr, copyLenArg);
    h = adler32(0, 0, 0);
    crc = (s32)adler32(h, buf, drive_payload_data_len);
    n = (u8)((u32)(eepromBlockScaleArg * g_pak_eeprom_entry_stride + 8) >> 3);
    hdr->crc = crc;
    osEepromLongWrite((void *)((u32)pak_resp_queue_h_w), n, (void *)g_pak_io_workbuf_ptr, g_pak_eeprom_entry_stride);
    return 0;
}

/* --- member 7: drive_workbuf_read_crc_verify_copy --- */


s32 drive_workbuf_read_crc_verify_copy(s32 workbufSectorIdxArg, s32 dstBufPtrArg, s32 copyLenBytesArg) {
    s32 workbufBaseAddr;
    s32 workbufDataPtr;

    osEepromLongRead(((u32)pak_resp_queue_h_w), ((u32)((workbufSectorIdxArg * g_pak_eeprom_entry_stride) + 8) >> 3) & 0xFF, g_pak_io_workbuf_ptr, g_pak_eeprom_entry_stride);
    workbufBaseAddr = g_pak_io_workbuf_ptr;
    workbufDataPtr = workbufBaseAddr + 8;
    if ((*(s32 *)((u32)workbufBaseAddr)) != adler32(adler32(0U, 0, 0), (void *)(u32)workbufDataPtr, drive_payload_data_len)) {
        return 4;
    }
    c_memcpy((void *)(u32)dstBufPtrArg, (void *)(u32)workbufDataPtr, copyLenBytesArg);
    return 0;
}
