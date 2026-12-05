#include "common.h"

s32 heapAllocFromHandle(s32, s32);
typedef struct VRALPoolObj { u8 pad00[0x10]; s32 start; s32 end; u8 pad18[0x58]; s32 array; u8 pad74[6]; u16 count; } VRALPoolObj;
/* Sets up a pool object's two regions: the block range start..end (sized in 8-byte units) and the array at +0x70 (count * 16 bytes). */
/* Sets up a pool object's block range (start..end, in 8-byte units) and its node array (count * 16 bytes). */ void poolObjSetupRegions(void *pool) {
    s32 start;
    s32 arrayBytes;
    start = ((VRALPoolObj *)pool)->start;
    arrayBytes = ((VRALPoolObj *)pool)->count * 0x10;
    heapAllocFromHandle(start, ((s32)(((VRALPoolObj *)pool)->end - start) >> 3) * 8);
    heapAllocFromHandle(((VRALPoolObj *)pool)->array, arrayBytes);
}
