#include "common.h"

s32 text_load_and_parse();
s32 race_reset_and_save();
s32 unpackAllRecords();
s32 stream_header_is_valid();
s32 resetRaceStream();
s32 loadSaveIndexFromPak();
s32 stream_clear_scratch();
s32 buildRecordTable();
s32 stream_refresh_car_flags();
s32 pakBeginTransfer();
s32 waitSaveTaskReply();
s32 input_get_buttons();
s32 pad_port_disconnected();
s32 osEepromProbe();
extern s32 gRaceFlags;
extern s8 gSavePending;
extern char gTimesIniName[];
extern char gOrderState[];

/* Start-up for the save data: clears the pending flag and bit 15 of gRaceFlags, initialises
 * the save block, and probes the EEPROM. With no EEPROM it falls back to the default path
 * and returns 0; otherwise it loads and checks the save slots and returns 1. */
/* Start-up for the save data: clears the pending flag and bit 15 of gRaceFlags, initialises the save block and probes the EEPROM. Without an EEPROM it falls back to the default path and returns 0; otherwise it loads and checks the save slots and returns 1. */ s32 initSaveData(void) {
    gSavePending = 0;
    gRaceFlags &= 0xFFFF7FFF;
    text_load_and_parse(&gTimesIniName, 0);
    pakBeginTransfer();
    if (osEepromProbe(gOrderState + 0x5A38) != 1) {
        resetRaceStream();
        return 0;
    }
    waitSaveTaskReply();
    loadSaveIndexFromPak();
    if ((pad_port_disconnected(3) != 0) && (input_get_buttons(3) & 0xA000)) {
        stream_clear_scratch();
    }
    if (stream_header_is_valid() == 0) {
        race_reset_and_save();
    } else {
        buildRecordTable();
    }
    unpackAllRecords();
    stream_refresh_car_flags();
    return 1;
}
