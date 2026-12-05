#include "common.h"

#define FIELD(expr, type, offset) (*(type *)((s8 *)(expr) + (offset)))
extern s32 freeStreamSlotNodes(s32);
extern s32 clearSelectSlots();
extern s32 heapFreeBlock(void *);

/* Frees a list object and everything it owns. The object holds a u16 group count at +0 and
 * a pointer to the groups at +0x10 (0x14 bytes each). A group has its item count at +8,
 * an item array at +4 (0xC bytes each, with a block at +0 and a flag at +4) and a block
 * at +0 freed when its flag at +0xB is set. */
/* Frees a list and every group and item block it owns, clears the select slots, releases stream slot 0's nodes, then frees the list object. */ /* Frees a list and every group and item block it owns, then clears the select slots and frees the list object. */ void freeItemGroupList(void *list) {
    s32 groupCount;
    s32 items;
    void *itemPtr;
    void *groupPtr;
    void *groupArray;

    clearSelectSlots();
    groupCount = FIELD(list, u16, 0);
    groupArray = FIELD(list, void *, 0x10);
    if (groupCount != 0) {
        groupPtr = (s8 *)groupArray + 4;
        do {
            items = FIELD(groupPtr, u8, 8);
            if (items != 0) {
                itemPtr = (s8 *)FIELD(groupPtr, void *, 4) + 4;
                do {
                    items -= 1;
                    if (FIELD(itemPtr, u8, 4) != 0) {
                        heapFreeBlock(FIELD(itemPtr, void *, 0));
                    }
                    itemPtr = (s8 *)itemPtr + 0xC;
                } while (items != 0);
                heapFreeBlock(FIELD(groupPtr, void *, 4));
            }
            groupCount -= 1;
            if (FIELD(groupPtr, u8, 0xB) != 0) {
                heapFreeBlock(FIELD(groupPtr, void *, 0));
            }
            groupPtr = (s8 *)groupPtr + 0x14;
        } while (groupCount != 0);
        groupArray = FIELD(list, void *, 0x10);
    }
    heapFreeBlock(groupArray);
    heapFreeBlock(list);
    freeStreamSlotNodes(0);
}
