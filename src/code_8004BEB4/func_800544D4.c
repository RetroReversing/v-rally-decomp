#include "common.h"

extern char *gRecords;
extern u8 gOrderState[]; extern char stream_state[];
extern s32 strCmp(const u8*,const u8*);

/* For each active stream slot, find the record in gRecords whose name matches the slot's name
 * (records are 40 bytes, name at +0x44), then add 7 to that record's counter in gOrderState
 * and to the shared counter at 0x2545. */
void raceBumpSlotCounters(void) {
    s32 slotByteOff, counterOff;
    u32 slot, recIdx, rec, slotNameOff;

    slot = 0;
    do {
        slotByteOff = (slot & 255) << 6;
        if (*(u8 *)(stream_state + 0x33AE + slotByteOff) == 1) {
            recIdx = 0;
            slotNameOff = slotByteOff;
            for (;;) {
                rec = recIdx & 255;
                if (strCmp((u8 *)(((rec * 5) << 3) + 0x44 + gRecords), (u8 *)(slotNameOff + stream_state + 0x33A8)) == 0) {
                    break;
                }
                if (rec >= 4U) {
                    break;
                }
                recIdx++;
            }
            counterOff = (recIdx & 255) * 5;
            gOrderState[0x2531 + counterOff] += 7;
            gOrderState[0x2545] += 7;
        }
        slot++;
    } while ((slot & 255) < 4U);
}
