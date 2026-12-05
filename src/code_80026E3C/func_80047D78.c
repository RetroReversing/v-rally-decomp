#include "common.h"

s32 streamReleaseEntry(s32);
s32 listUnlinkFree(void *, void **);

/* Releases each node in the list headed by *head: the stream at +0xC is released, then the node is unlinked and freed. The next pointer is at +4. */
/* Releases each node in the list headed by *head: releases the stream at +0xC, then unlinks and frees the node. Next pointer is at +4. */ void releaseStreamList(void **head)
{
    void *node;
    void *curNode;

    if (head != NULL) {
        curNode = *head;
        if (curNode != NULL) {
            do {
                streamReleaseEntry(((s32 *) curNode)[3]);
                node = curNode;
                curNode = ((void **) curNode)[1];
                listUnlinkFree(node, head);
            } while (curNode != NULL);
        }
    }
}
