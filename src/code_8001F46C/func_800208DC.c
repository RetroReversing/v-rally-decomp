#include "common.h"

typedef struct { s32 x, y, z, pad[2]; } VRFuncRec;
typedef struct { u8 pad00[8]; void *src[4]; VRFuncRec dst[4]; } VRFuncTable;
typedef struct { u8 pad00[0x38]; f32 x, y, z; } VRFuncSrc;

/* Copies the x, y, z position of each of the four source records at obj+0x88 into its destination record, truncated to integers. */
void copySourcePosToDstRecords(u8 *obj)
{
    VRFuncTable *posTable;
    VRFuncSrc *srcPos;
    VRFuncRec *dstPos;
    u32 index;

    index = 0;
    do {
        posTable = *(VRFuncTable **)(obj + 0x88);
        srcPos = (VRFuncSrc *)posTable->src[index];
        dstPos = &posTable->dst[index];
        dstPos->x = srcPos->x;
        dstPos->y = srcPos->y;
        index++;
        dstPos->z = srcPos->z;
    } while (index < 4);
}
