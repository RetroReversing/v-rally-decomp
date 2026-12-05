#include "common.h"

extern u8 gOrderState, stream_state;
extern s32 inflateBlock(s32 *);
extern s32 appendOutputBytes(void *, s32, s32);

/* Inflates the deflate stream one block at a time until the last block, tracking the largest
 * block's output size. Returns the first error from inflateBlock; otherwise hands the total
 * output length to appendOutputBytes and returns 0. */
s32 inflateAllBlocks(void)
{
    s32 isLastBlock;
    s32 ret;
    u32 *blockOutLen;
    u32 blockOut;
    u32 maxBlockOut = 0;

    {
        u32 *totalOut = (u32 *)(&stream_state + 0x310A);
        blockOutLen = totalOut - 5;
        *totalOut = 0;
    }
    *(u32 *)(&stream_state + 0x3112) = 0;
    *(u32 *)(&stream_state + 0x310E) = 0;
    do {
        *blockOutLen = 0;
        ret = inflateBlock(&isLastBlock);
        if (ret) {
            return ret;
        }
        blockOut = *blockOutLen;
        if (maxBlockOut < blockOut) {
            maxBlockOut = blockOut;
        }
    } while (isLastBlock == 0);
    appendOutputBytes(&gOrderState + 0x8AE8, *(s32 *)(&stream_state + 0x310A), 0);
    return 0;
}
