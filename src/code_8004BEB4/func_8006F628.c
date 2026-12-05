#include "common.h"

void reset_time_records(void);
void unpackAllRecords(void);
void streamResetControl(void);
void streamResetChannel(void);
void glyphResetAllRecords(void);
extern s32 gRaceFlags;
extern u8 stream_state[];

/* Race stream reset: writes three marker bytes into the stream state block
   (+0x701F..+0x7021), sets race flag 0x8000, resets the stream channels and
   the time records, then runs the final per-slot pass. */
/* Resets the race stream: writes three marker bytes into the stream state, sets the race flag 0x8000, resets the stream control and glyph records, the time records, and runs the final per-slot pass. */ void resetRaceStream(void)
{
    stream_state[0x701F] = 0x44;
    stream_state[0x7020] = 0x45;
    stream_state[0x7021] = 0x1D;
    gRaceFlags |= 0x8000;
    glyphResetAllRecords();
    streamResetControl();
    streamResetChannel();
    reset_time_records();
    unpackAllRecords();
}
