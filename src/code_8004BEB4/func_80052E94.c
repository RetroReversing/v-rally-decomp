#include "common.h"

s32 format_to_buffer(s32,void*,u16,u16,u16);
extern u32 gRecordTimeScale;
extern u8 gSkipWeightScale;
extern char gRaceTimeFormat;

/* Formats a race time for display. ticks become minutes, seconds and hundredths using
 * gRecordTimeScale ticks per second, then are printed with gRaceTimeFormat into outBuf.
 * Ticks are scaled by 2/3 when gSkipWeightScale is 0. */
void formatRaceTime(s32 ticks, s32 outBuf) {
    s32 scaledTicks = ticks;
    u32 ticksPerSec;
    u32 minutes, remTicks, sec, hundredths;

    if (gSkipWeightScale == 0) scaledTicks = (scaledTicks * 2) / 3;
    ticksPerSec = gRecordTimeScale;
    minutes = scaledTicks / (((ticksPerSec << 4) - ticksPerSec) << 2);
    remTicks = scaledTicks - ((((minutes << 4) - minutes) << 2) * ticksPerSec);
    sec = remTicks / ticksPerSec;
    remTicks -= sec * ticksPerSec; hundredths = (remTicks * 100) / ticksPerSec;
    format_to_buffer(outBuf, &gRaceTimeFormat, minutes & 0xffff, sec & 0xffff, hundredths & 0xffff);
}
