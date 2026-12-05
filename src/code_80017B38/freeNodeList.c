#include "common.h"

s32 releaseNodeObjects(s32);
s32 listUnlinkFree(s32, s32 *);

/* Frees every node in the list headed by *head, one node at a time, until the head is empty. */
/* Frees every node in the list headed by listHead, one node at a time (releasing its objects first), until the head is empty. */ void freeNodeList(s32 *listHead)
{
    s32 nodeAddr;

    if (*listHead != 0) {
        do {
            nodeAddr = *listHead;
            releaseNodeObjects(nodeAddr);
            listUnlinkFree(nodeAddr, listHead);
        } while (*listHead != 0);
    }
}
