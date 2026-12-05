#include "common.h"

void heapFreeBlock(s32);

/* Frees the 12 heap blocks listed in the table at obj+0x38 (block i at table+0x30+i*4),
 * skipping empty slots and a missing table. */
void objFreeTableBlocks(void *obj)
{
    s32 i;
    void *blockTable;
    s32 block;

    for (i = 0; i < 12; i++) {
        blockTable = *(void **)((char *)obj + 0x38);
        if (blockTable != 0) {
            block = *(s32 *)((char *)blockTable + i * 4 + 0x30);
            if (block != 0) {
                heapFreeBlock(block);
            }
        }
    }
}
