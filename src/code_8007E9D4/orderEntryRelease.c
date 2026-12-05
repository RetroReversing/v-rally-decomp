#include "common.h"

extern s32 gOrderState;
extern s32 threadExitAndFreeBlock(s32);
extern s32 listUnlinkFree(void *, void *);
extern s32 osSetIntState(s32);

/* Releases the order entry named by req's index: when its two counters match, frees its thread block and clears the handle, then unlinks req from the entry's list. Interrupts stay masked during the update. */
void orderEntryRelease(void *req) {
    s32 saved;
    s32 *entry;
    u8 *table;
    saved = osSetIntState(1);
    table = (u8 *)&gOrderState + 0x5910;
    entry = (s32 *)(table + ((u16 *)((u8 *)req + 0xC))[0] * 0x5C);
    if (entry[0] == entry[1]) {
        threadExitAndFreeBlock(entry[4]);
        entry[4] = 0;
    }
    listUnlinkFree(req, table + ((u16 *)((u8 *)req + 0xC))[0] * 0x5C);
    osSetIntState(saved);
}
