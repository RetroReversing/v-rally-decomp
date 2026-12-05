#include "common.h"

extern u8 stream_state[];
extern u8 gOrderState[];
extern u8 gNameSky[];
extern u8 gNameGround[];
s32 func_8000A188(void *, void *, s32, s32, s32);
s32 getTexturePack(void *, s32);
void *findObjectById(s32);
void *listAppendDefaultNode(void *, s32, void *);
s32 strCmp(void *, void *);

/* For each entry of the per-object list (count from the table at stream_state), reads the entry's name
 * and stores the object's value into the matching slot (the "A" or "B" list, chosen by name), then
 * sends the update to the object found by id. obj is the object being updated. */
void objUpdateSkyGroundEntries(u8 *obj)
{
    u8 *objBase;
    u8 *targetSlot;
    u8 *entryNode;
    u8 *entryName;
    s32 texValue;
    s32 objId;
    u32 entryIdx;
    u32 entryCount;
    u8 entryCount8;

    objBase = obj;
    targetSlot = NULL;
    entryCount8 = *(u8 *)(*(u8 **)&stream_state[0x32F2] + 0xF);
    entryNode = **(u8 ***)&gOrderState[0x6D94];
    entryIdx = 1;
    if (entryCount8 != 0) {
        entryName = objBase + 0x4C;
        entryCount = entryCount8;
        objId = 1;
        do {
            texValue = getTexturePack(objBase + 0x98, 0);
            if (strCmp(entryName, gNameSky) == 0) {
                targetSlot = listAppendDefaultNode(entryNode + 0xC, 0, objBase);
                *(s32 *)(entryNode + 0x40) = *(s32 *)(objBase + 0x128);
            } else if (strCmp(entryName, gNameGround) == 0) {
                targetSlot = listAppendDefaultNode(entryNode + 0x44, 1, objBase);
                *(s32 *)(entryNode + 0x78) = *(s32 *)(objBase + 0x128);
            }
            *(s32 *)(targetSlot + 0xC) = texValue;
            func_8000A188(*(void **)((u8 *)findObjectById(objId) + 0x178), targetSlot, *(objBase + 0x12B), 0, 0);
            objId += 2;
            entryIdx += 1;
            entryNode = *(u8 **)(entryNode + 4);
        } while (entryCount >= entryIdx);
    }
}
