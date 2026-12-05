#include "common.h"

extern s32 gHeapBusy;
extern volatile s32 gHeapCallerRa;
extern s32 gHeapAllocators[], heapPanicFn, heapReentryFn;
extern u8 gOrderState[], stream_state[];
extern s32 gVoiceCount;

/* Frees a heap block, merging it with its free neighbours. A block whose flag at -10 is clear is handed to the
 * fallback free routine in stream_state. Returns 1 when the block is freed or was already free, and 0 when no
 * neighbour is left to check. */
s32 heapFreeMergeBlock(u8 *block) {
    u8 *nextBlock;
    u8 **linkSlot;
    u8 *prevBlock;

    if (!block[-10]) return (*(s32 (**)(u8 *))(stream_state + 0x7dda))(block);
    block -= 0x14;
    if (!block[10]) return 1;
    prevBlock = *(u8 **)block;
    block[10] = 0;
    block[11] = 0;
    nextBlock = *(u8 **)(block + 4);
    if (!prevBlock[10]) {
        prevBlock = *(u8 **)prevBlock;
        *(u8 **)block = prevBlock;
        *(u8 **)(prevBlock + 4) = block;
    }
    if (nextBlock && !nextBlock[10]) {
        linkSlot = (u8 **)(prevBlock + 4);
        block = nextBlock;
        *(u8 **)nextBlock = prevBlock;
        *linkSlot = block;
        nextBlock = *(u8 **)(block + 4);
    }
    {
        s32 one = 1;
        if (nextBlock) return one;
#ifdef PORT
        {
            long t = *(s8 *)(prevBlock + 8);
            prevBlock = (u8 *)t;
            if (t == one) block[-9] = 0;
            return 1;
        }
#else
        prevBlock = (u8 *)(s32) * (s8 *)(prevBlock + 8);
        if ((s32)prevBlock == one) block[-9] = 0;
        return 1;
#endif
    }
}
