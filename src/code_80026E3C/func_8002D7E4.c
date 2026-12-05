#include "common.h"

/* Counts the leading bits of value that equal its top bit (the run of leading 1s if value is
   negative, else of leading 0s) and stores the count in *count. */
/* Counts the leading bits of bits that equal its top bit (leading 1s if negative, else leading 0s) and stores the count in *outRunLength. */ void countLeadingBitRun(s32 bits, s32 *outRunLength) {
    s32 runLength;
    u32 bitMask;

    runLength = 0;
    bitMask = 0x80000000;
    if (bits < 0) {
loop_1:
        if (bitMask & bits) {
            bitMask = bitMask >> 1;
            runLength += 1;
            if (bitMask == 0) {

            } else {
                goto loop_1;
            }
        }
    } else {
loop_4:
        if (!(bits & bitMask)) {
            bitMask = bitMask >> 1;
            runLength += 1;
            if (bitMask != 0) {
                goto loop_4;
            }
        }
    }
    *outRunLength = runLength;
}
