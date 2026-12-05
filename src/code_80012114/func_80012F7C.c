#include "common.h"

extern u8 gEmptyNodeCount;
extern u8 D_800ADFEC[];
extern u8 *D_800AE004;

/* For each node in the manager's node list, collects the 0x34-byte entries that
   fall inside its bounding box (x in 34..3C, z in 44..48) into the node's list at
   +0x7C, linked through +0x24. Then counts the nodes that got no entries into
   gEmptyNodeCount. */
void linkNodeEntriesInBox(void *carObj) {
    u8 *node;
    u8 *nodeMgr;
    u8 *entryTable;
    u8 *countSrc;
    u8 *listHead;
    u8 *entry;
    u8 *entryBase;
    u8 *firstHit;
    u16 i;
    u16 anyFlag;
    s32 keepGoing;

    nodeMgr = *(u8 **)((u8 *)carObj + 0x8C);
    entryTable = D_800AE004;
    countSrc = D_800ADFEC;
    gEmptyNodeCount = 0;
    listHead = *(u8 **)(nodeMgr + 0x28);
    anyFlag = 0;
    if (entryTable == NULL) goto reset;
    {
        entryBase = *(u8 **)entryTable;
        node = listHead;
        while (1) {
            if (node == NULL) {
                anyFlag = 0;
                break;
            }
            for (i = 0; i < *(u16 *)(*(u8 **)(countSrc + 0x18) + 4); i++) {
                entry = (u8 *)(i * 0x34);
                entry += (u32)entryBase;
                if (*(s32 *)(entry + 0xC) > *(s32 *)(node + 0x34) &&
                    *(s32 *)(entry + 0xC) < *(s32 *)(node + 0x3C) &&
                    *(s32 *)(entry + 0x14) > *(s32 *)(node + 0x44) &&
                    *(s32 *)(entry + 0x14) < *(s32 *)(node + 0x48)) {
                    if (*(u8 **)(node + 0x7C) == NULL) {
                        *(u8 **)(node + 0x7C) = entry;
                    } else {
                        *(u8 **)(*(u8 **)(node + 0x7C) + 0x24) = entry;
                        *(u8 **)(*(u8 **)(*(u8 **)(node + 0x7C) + 0x24) + 0x24) = NULL;
                    }
                }
            }
            if (anyFlag == 0) {
                anyFlag = 1;
            }
            firstHit = *(u8 **)(node + 0x7C);
            if (firstHit != NULL && *(u8 **)(firstHit + 0x24) == NULL) {
                *(u8 **)(firstHit + 0x24) = firstHit;
            }
            node = *(u8 **)(node + 0x5C);
            { s32 flag = anyFlag ^ 1; s32 different = listHead != node; keepGoing = different | flag; }
            if (keepGoing == 0) {
                break;
            }
        }
reset:
        anyFlag = 0;
    }
    gEmptyNodeCount = 0;
    node = listHead;
    while (1) {
        if (node == NULL) break;
        if (*(u8 **)(node + 0x7C) == NULL) {
            gEmptyNodeCount++;
        }
        if (anyFlag == 0) {
            anyFlag = 1;
        }
        node = *(u8 **)(node + 0x5C);
        { s32 flag = anyFlag ^ 1; s32 different = listHead != node; keepGoing = different | flag; }
        if (keepGoing == 0) {
            break;
        }
    }
}
