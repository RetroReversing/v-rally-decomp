#include "common.h"

extern char gOrderState[];
extern char stream_state[];

/* Updates the level stored for channel chan from dir: 0 zeroes it, a positive dir raises it
 * (up to 127) and a negative dir lowers it (down to -128), each step being at least 'step'
 * above or below the stored value. Stores the new level and returns it. */
/* Updates the level for a channel from direction: 0 zeroes it, positive raises it (max 127), negative lowers it (min -128); stores and returns the new level. */ s8 adjustChannelLevel(s32 unused, s32 direction, s32 channel) {
    s32 level;
    s32 stored;
    s32 stepSize;

    level = *((s32 *)((stream_state + 0x8062) + ((channel & 255) * 4)));
    if (level >= 151) {
        level = 25;
        stepSize = 20;
    } else if (level >= 101) {
        level = 30;
        stepSize = 20;
    } else {
        level = 35;
        stepSize = 20;
    }
    if (direction == 0) {
        level = 0;
    } else if (direction > 0) {
        stored = *((s32 *)((gOrderState + 0x58F8) + ((channel & 255) * 4)));
        if (stored >= level) {
            level = stored + stepSize;
        }
        if (level >= 128) {
            level = 127;
        }
    } else if (direction < 0) {
        stored = *((s32 *)((gOrderState + 0x58F8) + ((channel & 255) * 4)));
        level = -level;
        if (level >= stored) {
            level = stored - stepSize;
        }
        if (level < (-128)) {
            level = -128;
        }
    } else {
        level = 0;
    }
    *((s32 *)((gOrderState + 0x58F8) + ((channel & 255) * 4))) = level;
    return level;
}
