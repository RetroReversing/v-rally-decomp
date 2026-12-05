#include "common.h"

#ifdef PORT
extern u8 *gOrderSlotTable;
#else
extern s32 gOrderSlotTable;
#endif

/* Copies four 32-bit values from the source record (offsets 0x90, 0xDC, 0x128, 0x174) into the
 * low byte of each of the four slots in gOrderSlotTable (fields at +0x40, +0x44, +0x48, +0x4C).
 * Does nothing if the table isn't allocated. */
void orderSlotsCopyFromRecord(void *record) {
    s32 slotOff;
    s32 slot;

#ifdef PORT
    if (gOrderSlotTable != 0) {
        slot = 0;
        do {
            slotOff = slot & 0xFF;
            *(s8 *)(gOrderSlotTable + slotOff + 0x40) = (s8) *(s32 *)((s8 *)record + 0x90);
            *(s8 *)(gOrderSlotTable + slotOff + 0x44) = (s8) *(s32 *)((s8 *)record + 0xDC);
            *(s8 *)(gOrderSlotTable + slotOff + 0x48) = (s8) *(s32 *)((s8 *)record + 0x128);
            slot += 1;
            *(s8 *)(gOrderSlotTable + slotOff + 0x4C) = (s8) *(s32 *)((s8 *)record + 0x174);
        } while ((u32) (slot & 0xFF) < 4U);
    }
#else
    if (gOrderSlotTable != 0) {
        slot = 0;
        do {
            slotOff = slot & 0xFF;
            *(s8 *)((s8 *)(gOrderSlotTable + slotOff) + 0x40) = (s8) *(s32 *)((s8 *)record + 0x90);
            *(s8 *)((s8 *)(gOrderSlotTable + slotOff) + 0x44) = (s8) *(s32 *)((s8 *)record + 0xDC);
            *(s8 *)((s8 *)(gOrderSlotTable + slotOff) + 0x48) = (s8) *(s32 *)((s8 *)record + 0x128);
            slot += 1;
            *(s8 *)((s8 *)(gOrderSlotTable + slotOff) + 0x4C) = (s8) *(s32 *)((s8 *)record + 0x174);
        } while ((u32) (slot & 0xFF) < 4U);
    }
#endif
}
