/* [ws3Saves] Opt-in cartridge EEPROM + Controller Pak persistence.
 *
 * Protocol authority (retail libultra Tier-1, read-only reference):
 *  - EEPROM (joybus ch4): conteepprobe.c/conteeplong{read,write}.c/
 *    conteep{read,write}.c/__osEepStatus in conteepwrite.c.
 *    INFO cmd 0x00/0xFF -> {typeh,typel,status}; decoded type =
 *    typel<<8|typeh; 0x8000 = 4Kbit (512B), 0xC000 = 16Kbit (2048B).
 *    READ cmd 0x04 tx{cmd,addr} rx8; WRITE cmd 0x05 tx{cmd,addr,data8}
 *    rx1=status byte (0x80 while busy). Ares cartridge/joybus.cpp:9-49
 *    is the device model mirrored here.
 *  - Controller Pak (joybus ch0): contramread.c/contramwrite.c/crc.c.
 *    INFO -> {0x05,0x00,status}; status 0x01=pak present, 0x02=absent
 *    (ares gamepad.cpp status arm). READ cmd 0x02 tx{cmd,addr2} rx33
 *    (32 data + dataCRC); WRITE cmd 0x03 tx{cmd,addr2,data32} rx1
 *    (dataCRC). addr2 = (block<<5)|addressCRC(block); no-pak/bad-CRC
 *    answers carry dataCRC^0xFF with zeroed data (ares gamepad.cpp
 *    read/write pak arms), which libultra maps to ret 1 (no pak).
 *
 * Enable law: INERT by default. Persistence turns on only when
 * IJIM_EEPROM_PATH / IJIM_PAK_PATH is set to a path (the literal
 * values "off"/"none"/"0" force-disable that device), or IJIM_SAVES=1
 * selects both defaults under the shipped app's data dir convention
 * ($XDG_DATA_HOME/ijim_pc_port, else ~/.local/share/ijim_pc_port; Windows:
 * %LOCALAPPDATA%/ijim_pc_port — kept separate from recomp's ijim dir).
 * IJIM_EEP_SIZE=512|2048 overrides the EEPROM device size (default:
 * existing file size when 512/2048, else 512 — IJ's cart is 4Kbit).
 *
 * Files: raw EEPROM image (512B/2048B, block addr * 8) and raw
 * Controller Pak image (32768B, block addr * 32). Writes are atomic
 * (tmp sibling + rename). A wrong-sized pre-existing file refuses
 * loudly and leaves that device disabled (no-pak/no-eeprom answers,
 * exactly the pre-ws3Saves bytes). */
#ifndef PC_PERSISTENCE_H
#define PC_PERSISTENCE_H

#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PC_PERSIST_EEP_MAX 2048u
#define PC_PERSIST_PAK_SIZE 32768u
/* EEPROM write busy: status polls reporting busy after a write.
 * Retail device is busy ~6ms (ares queueInsert 187500*6 cycles);
 * pc_port virtual time does not advance while a guest thread spins
 * on SI status polls, so expiry is by poll count (guest loops until
 * ready either way; the count is not guest-observable beyond the
 * busy bit sequence). */
#define PC_PERSIST_EEP_BUSY_POLLS 4u

enum pc_persist_census_kind {
    PC_PERSIST_C_INFO = 0,
    PC_PERSIST_C_READ_BUTTONS,
    PC_PERSIST_C_PAK_READ,
    PC_PERSIST_C_PAK_WRITE,
    PC_PERSIST_C_EEP_STATUS,
    PC_PERSIST_C_EEP_READ,
    PC_PERSIST_C_EEP_WRITE,
    PC_PERSIST_C_OTHER,
    PC_PERSIST_C_NKINDS
};

/* Lazy singleton; parses env on first use. Safe to call repeatedly. */
void pc_persist_init_once(void);
/* Enable EEPROM by default in interactive mode (call before init_once). */
void pc_persist_set_interactive_default(int on);
/* Clear transient EEPROM busy counter (called on save-state load). */
void pc_persist_reset_busy(void);
/* Monotonic counter of completed EEPROM block writes (for UI save toast). */
uint64_t pc_persist_eep_write_count(void);
/* [menuParity] Storage-window introspection + explicit flush. */
const char *pc_persist_eep_path(void);   /* "" when disabled */
const char *pc_persist_pak_path(void);   /* "" when disabled */
void pc_persist_default_data_dir(char *buf, unsigned len);
int  pc_persist_flush_now(void);         /* 0 ok, -1 any enabled flush failed */
int pc_persist_eep_enabled(void);
int pc_persist_pak_enabled(void);
uint32_t pc_persist_eep_size(void); /* 0 when disabled, else 512/2048 */

/* EEPROM device. status returns 1 while busy (and burns one busy
 * poll), else 0. read returns 0 ok (8 bytes), -1 busy (out filled
 * 0xFF per ares) or out-of-range (out filled 0xFF). write returns
 * 0 stored (device now busy), 1 busy (store ignored, ares law),
 * -1 out-of-range (ignored). Writes flush atomically. */
int pc_persist_eep_busy_poll(void);
int pc_persist_eep_read(uint8_t addr, uint8_t out[8]);
int pc_persist_eep_write(uint8_t addr, const uint8_t data[8]);

/* Controller Pak device (ch0). read/write return 1 on success
 * (out[32] / stored), 0 when no pak or address-CRC mismatch
 * (caller answers with the no-pak CRC^FF semantics). */
int pc_persist_pak_read(const uint8_t addr2[2], uint8_t out[32]);
int pc_persist_pak_write(const uint8_t addr2[2], const uint8_t data[32]);

/* libultra __osContAddressCrc (crc.c): 5-bit CRC over the 16-bit
 * block address. Exported for the unit harness. */
uint8_t pc_persist_address_crc(uint16_t block_addr);
/* libultra __osContDataCrc (crc.c): 33 rounds over 32 data bytes. */
uint8_t pc_persist_data_crc(const uint8_t data[32]);

/* PIF census: counted in boot_main's pif_service_buffer for every
 * packet on channels 0..4. Printed at exit iff IJIM_PIF_CENSUS=1. */
void pc_persist_census_hit(int channel, int kind);
void pc_persist_census_print(void);

#ifdef __cplusplus
}
#endif

#endif /* PC_PERSISTENCE_H */
