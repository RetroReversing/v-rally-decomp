#include "common.h"

/* Frees a heap block by handing it back to the heap allocator. */
s32 heapFreeBlock(void *block);

void releaseHeapBlock(void *block) {
    heapFreeBlock(block);
}
