#include "common.h"

void reset_time_records(void);
void streamResetControl(void);
void streamResetChannel(void);
void glyphResetAllRecords(void);
void saveRaceToPak(void);
extern u8 stream_state[];

/* Writes the three-byte tag 'D' 'E' 0x1D into the stream state at +0x701F, runs
 * the reset steps (glyphResetAllRecords, streamResetControl, streamResetChannel, time records)
 * and saves the race to the controller pak. */
void race_reset_and_save(void) {
    *(s8 *)(stream_state + 0x701F) = 0x44;
    *(s8 *)(stream_state + 0x7020) = 0x45;
    *(s8 *)(stream_state + 0x7021) = 0x1D;
    glyphResetAllRecords();
    streamResetControl();
    streamResetChannel();
    reset_time_records();
    saveRaceToPak();
}
