#include "common.h"

extern s32 gOrderState[];

/* Returns nonzero when the order-state word at gOrderState[4] differs from toggle (a zero toggle tests the word alone). */
/* Returns nonzero when the order-state word at gOrderState[4] differs from mask (a zero mask tests the word alone). */ s32 orderStateDiffers(s32 mask) {
    s32 delta;

    if (mask != 0) {
        delta = *(vs32 *)&gOrderState[4] ^ mask;
    } else {
        delta = *(vs32 *)&gOrderState[4];
    }
    return delta != 0;
}
