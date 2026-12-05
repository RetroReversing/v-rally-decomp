#include "common.h"

/* Allocates size bytes from the heap at 0x40 alignment, using 0x14-shifted granules and the 0x428 mask (see heap_alloc_granule). */
s32 heap_alloc_granule();

/* Allocates allocSize bytes from heapBlock, aligned to 0x40, with the 0x14-shift granule and 0x428 mask. */ void heapAllocAligned64(s32 heapBlock, s32 allocSize) {
    heap_alloc_granule(heapBlock, allocSize, 0x40, 0x14, 0x428);
}
