#include "common.h"

s32 heapQueryFreeSize(s32);
extern s32 gFreeHeap1;
extern s32 gFreeHeap2;
extern s32 gSceneHeapBlock;
extern char gOrderState[];
extern char stream_state[];

/* Refreshes the free-heap counters and the scene heap block pointer in the
 * order state, then clears the stream-state field at 0x5BA2. */
void refreshHeapStatus(void)
{
    gFreeHeap1 = heapQueryFreeSize(1);
    gFreeHeap2 = heapQueryFreeSize(2);
    *(s32 *)(gOrderState + 0x881C) = gSceneHeapBlock;
    gFreeHeap1 = heapQueryFreeSize(1);
    gFreeHeap2 = heapQueryFreeSize(2);
    *(s32 *)(stream_state + 0x5BA2) = -1;
}
