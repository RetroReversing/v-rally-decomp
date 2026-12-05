#include "common.h"

extern u8 stream_state[];

/* Advances the frame counter at +4 of the record that ctx+0x6C points to. While the stream
 * state byte is 3, a counter that sits on a multiple of 3 is nudged up by one more. */
void timedNodeTickFrame(void *ctx)
{
    s32 frameCount;
    u8 *rec;
    u8 *rec2;

    rec = *(u8 **)((u8 *)ctx + 0x6C);
    *(s32 *)(rec + 4) = *(s32 *)(rec + 4) + 1;
    if (stream_state[0x7681] == 3) {
        rec2 = *(u8 **)((u8 *)ctx + 0x6C);
        frameCount = *(s32 *)(rec2 + 4);
        if (frameCount == (*(s32 *)(rec2 + 4) / 3) * 3) {
            *(s32 *)(rec2 + 4) = frameCount + 1;
        }
    }
}
