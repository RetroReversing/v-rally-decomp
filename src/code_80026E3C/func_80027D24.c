#include "common.h"

extern char gOrderState[];
extern char stream_state[];

/* Moves the state byte `cur` 30/128 of the way toward `target`, then caps it
 * at the limit stored in gOrderState. Results below 2 snap to 0. */
s32 stepStateTowardTarget(u32 cur, u32 target) {
    u8 newState;
    u8 maxState;

    newState = cur + (((target - cur) * 0x1E) >> 7);
    if (newState < 2) {
        return 0;
    }
    maxState = gOrderState[0x18B4 + *(u16 *) (*(char **) (stream_state + 0x32F2) + 0x16)];
    if (maxState < newState) {
        newState = maxState;
    }
    return newState;
}
