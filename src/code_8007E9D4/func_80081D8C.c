#include "common.h"

extern char gOrderState[];
extern char stream_state[];

/* Syncs the stream position with the order state. A position above zero is added to the
 * order's base at +0x8ACC; a pending seek (+0x3116) is applied by setting the position from it
 * and the remaining length from the seek target (+0x311A). A negative position is clamped to zero. */
void streamSyncPosition(void)
{
    s32 pending;

    if (*(s32 *)(stream_state + 0x3092) > 0) {
        *(s32 *)(gOrderState + 0x8ACC) = *(s32 *)(gOrderState + 0x8ACC) + *(s32 *)(stream_state + 0x3092);
    }
    pending = *(s32 *)(stream_state + 0x3116);
    if (pending > 0) {
        *(s32 *)(stream_state + 0x3116) = 0;
        *(s32 *)(stream_state + 0x3092) = pending + *(s32 *)(gOrderState + 0x8ACC);
        *(s32 *)(stream_state + 0x308E) = *(s32 *)(stream_state + 0x311A) - *(s32 *)(gOrderState + 0x8ACC);
        return;
    }
    if (*(s32 *)(stream_state + 0x3092) < 0) {
        *(s32 *)(stream_state + 0x3092) = 0;
    }
}
