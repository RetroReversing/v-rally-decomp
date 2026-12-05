#include "common.h"

extern char stream_state[];
extern signed char gSlotRecParamB;
extern signed char gSlotRecParamA;
extern unsigned char gSlotUsedMask;
extern unsigned char gSlotPickCount;
extern unsigned char gSlotGroup;

u64 osGetTime();
s32 rand_next15();
s32 rand_seed();

/* Picks a random slot not yet set in gSlotUsedMask, marks it used and returns its index. After
 * three picks the mask is cleared and gSlotGroup toggles between 0 and 1. Also reloads the two
 * parameter bytes from the current stream record. */
s32 pickRandomUnusedSlot(void)
{
    u8 *streamRec;
    u8 *maskPtr;
    u8 pickCount;
    s32 rnd;
    s32 rndAdj;
    s32 slot;
    s32 bit;

    rand_seed((u32)osGetTime());
    streamRec = *(u8 **)(stream_state + 0x32F2);
    gSlotRecParamB = *(u16 *)(streamRec + 0x12);
    gSlotRecParamA = *(u16 *)(streamRec + 0xE);
    if (gSlotUsedMask == 0xFF) {
        gSlotUsedMask = 0x14;
    }
    do {
        rnd = rand_next15();
        rndAdj = rnd;
        if (rnd < 0) {
            rndAdj = rnd + 7;
        }
        slot = rnd - ((rndAdj >> 3) * 8);
        bit = 1 << (slot & 0xFF);
    } while ((gSlotUsedMask & bit) == bit);
    maskPtr = &gSlotUsedMask;
    pickCount = gSlotPickCount + 1;
    *maskPtr = *maskPtr | (1 << (slot & 0xFF));
    gSlotPickCount = pickCount;
    if ((pickCount & 0xFF) == 3) {
        gSlotPickCount = 0;
        gSlotGroup = gSlotGroup + 1;
        if (gSlotGroup == 2) {
            gSlotGroup = 0;
        }
    }
    return slot & 0xFF;
}
