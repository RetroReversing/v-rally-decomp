#include "common.h"

s32 streamReleaseList(s32);
s32 heapReleaseBlock(s32);
extern s32 gStreamList;

/* Releases the stream list and its heap block, then clears the handle. */
/* Releases the stream list, frees its heap block, and clears the gStreamList handle. */ void freeStreamListHandle(void) {
    streamReleaseList(gStreamList);
    heapReleaseBlock(gStreamList);
    gStreamList = 0;
}
