#include "common.h"

extern u8 stream_state[];
void streamReleaseEntry(s32);
void listUnlinkFree(void *, void *);

/* Frees every node on the list owned by stream slot (slot & 0xFF): releases the
 * node's block through streamReleaseEntry, unlinks it and frees it. */
/* Frees every node on the list owned by stream slot (slot & 0xFF): releases each node's block through streamReleaseEntry, unlinks it, and frees it. */ /* Frees every node on the list owned by stream slot (slot & 0xFF): releases each node's block through streamReleaseEntry, unlinks it, and frees it. */ void freeStreamSlotNodes(s32 slot) {
    void *slotRec;
    void *item;
    void *unlinked;

    slotRec = *(void **)(stream_state + 0x5A72 + (slot & 255) * 4);
    item = **(void ***)((u8 *)slotRec + 16);
    if (item) {
        do {
            streamReleaseEntry(*(s32 *)((u8 *)item + 0xA4));
            unlinked = item;
            item = *(void **)((u8 *)item + 4);
            listUnlinkFree(unlinked, *(void **)((u8 *)slotRec + 16));
        } while (item);
    }
}
