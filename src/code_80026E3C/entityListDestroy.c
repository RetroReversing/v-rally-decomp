#include "common.h"

extern void *gEntList;
extern s32 *gHudSpritePool;
extern unsigned char gDarkMode;
s32 streamReleaseEntry();
s32 heapFreeBlock();
s32 listUnlinkFree();
s32 heapReleaseBlock();

/* Tears down the entity list: frees its first two child objects, and when the
   list is empty and dark mode is off, releases each queued entry in gHudSpritePool
   (its entity at +0xC) before freeing the queue head. */
void entityListDestroy(void) {
    void **queueHead;
    void *queueEntry;

    if (*(s32 *)gEntList) {
        streamReleaseEntry(*(s32 *)gEntList);
    }
    if (*(u16 *)((char *)gEntList + 4) == 0 && gDarkMode == 0) {
        queueHead = (void **)gHudSpritePool;
        if (queueHead[0] != 0) {
            do {
                queueEntry = queueHead[1];
                streamReleaseEntry(*(s32 *)(*(char **)(((char *)queueEntry) + 0xC) + 0xA4));
                heapFreeBlock(*(void **)(((char *)queueEntry) + 0xC));
                listUnlinkFree(queueEntry, queueHead);
            } while (queueHead[0] != 0);
        }
        heapReleaseBlock(queueHead);
    }
    if (*(void **)((char *)gEntList + 0x10)) {
        heapFreeBlock(*(void **)((char *)gEntList + 0x10));
    }
    if (*(void **)((char *)gEntList + 0x14)) {
        heapFreeBlock(*(void **)((char *)gEntList + 0x14));
    }
    heapFreeBlock(gEntList);
}
