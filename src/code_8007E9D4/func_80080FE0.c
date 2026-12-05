#include "common.h"

s32 heap_alloc_granule();

/* Allocates from the given heap with fixed alignment and range-mask parameters. */
/* Allocates a stream block of the given size from heapHandle with 8-byte alignment and the fixed range mask. */ void heapAllocStreamBlock(s32 heapHandle, s32 size) {
    heap_alloc_granule(heapHandle, size, 8, 0x14, 1);
}
