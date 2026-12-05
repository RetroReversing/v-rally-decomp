#include "common.h"

extern u8 *gRecords;

/* Copies per-object timing from the current record: a derived value into obj+0x7A, and obj+0x0E from the sub-object's table entry (+6 or +0x10 depending on the mode word). */
/* Copies per-object timing from the current stream record: a derived value into obj+0x7A, and obj+0x0E from the sub-object's table entry, chosen by the mode word. */ void syncObjTimingFromRecord(void *object) {
    u8 *obj = object;
    u8 *objState = *(u8 **)(*(u8 **)(obj+0xA8)+0x24);
    u8 *record;
    s32 timingValue;
    if (objState != 0) {
        record = gRecords;
        record = record + (*(u16*)(obj+0x76) + record)[0x32]*0x28;
        record = record + *(u16*)(obj+0x78);
        timingValue = record[0x44];
        if (timingValue < 0x41) *(s16*)(obj+0x7A) = timingValue-0x16; else *(s16*)(obj+0x7A) = timingValue-0x41;
        if (*(s32*)(*(u8 **)(objState+0x6C)+8) == 1) {
            *(s16*)(obj+0xE) = *(u16*)(*(u8 **)(*(u8 **)(obj+0xA8)+0x178)+0xA) + 6;
        } else {
            *(s16*)(obj+0xE) = *(u16*)(*(u8 **)(*(u8 **)(obj+0xA8)+0x178)+0xA) + 0x10;
        }
    }
}
