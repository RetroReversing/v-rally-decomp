#include "common.h"

s32 heapFreeBlock(s32 block);
void osDestroyThread(void);

/* Destroys the current thread, then frees the heap block passed in. Returns 1. */
s32 threadExitAndFreeBlock(s32 block) {
    osDestroyThread();
    heapFreeBlock(block);
    return 1;
}
