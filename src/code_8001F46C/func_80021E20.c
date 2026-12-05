#include "common.h"

extern int D_800C6ED0;
s32 streamReleaseEntry();
s32 heapFreeBlock();
extern char gOrderState[], stream_state[];

/* Releases an object's heap blocks, including its entry table and, for low stream slots, the seven sub-tables under it. */
void objFreeHeapBlocks(void *obj)
{
    u8 i, subIdx;
    void *entryTable, *subEntry;
    entryTable = **(void ***)((char *)obj + 0x38);
    if (obj == **(void ***)(gOrderState + 0x73f0))
    {
        streamReleaseEntry(D_800C6ED0);
    }
    if (*(u16 *)((char *)*(void **)(stream_state + 0x32f2) + 0xe) < 3U)
    {
        heapFreeBlock(*(void **)((char *)entryTable + 0x10));
        i = 0;
        heapFreeBlock(*(void **)entryTable);
        do
        {
            subIdx = i;
#ifdef PORT
            subEntry = (void *)((char *)entryTable + subIdx * 4);
#else
            subEntry = (void *)((u32)(subIdx * 4) + (u32)entryTable);
#endif
            heapFreeBlock(*(void **)((char *)subEntry + 0x38));
            i++;
            streamReleaseEntry(*(s32 *)((char *)subEntry + 0x1c));
        } while (i < 7);
    }
    heapFreeBlock(entryTable);
}
