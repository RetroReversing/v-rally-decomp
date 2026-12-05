#include "common.h"

/* Frees the two heap blocks owned by item: the sub-block at +0x78 (its inner block at +0x1C is freed first), then the block at +0x78. */
void heapFreeBlock(void *);

void itemFreeSubBlocks(void *item) {
    heapFreeBlock(*(void **)(*(char **)((char *)item + 0x78) + 0x1C));
    heapFreeBlock(*(void **)((char *)item + 0x78));
}
