#include "common.h"

extern char *gRecords;

/* Per-slot status update. Bit 4 of the status word at +0x80 is cleared when the play mode (gRecords+0xE)
 * allows the slot to run (mode 1, or mode 2+ with the record's flags 0x880000 set); otherwise bit 4 is set.
 * On the first allowed pass the slot adds its linked slot's time offset to +0x7A and sets its started flag at +0x78. */
/* Per-slot HUD sprite update: clears bit 4 of the status word while the play mode allows the slot to run, else sets it; on first run adds the linked slot's time offset and sets the started flag. */ void hudSpriteUpdateState(char *slot) {
    u16 playMode;
    char *linkedSlot;

    playMode = *(u16 *)(gRecords + 0xE);
    if ((playMode >= 2 && (*(s32 *)(*(char **)(slot + 0xA8) + 0x20) & 0x880000)) || playMode == 1) {
        if (*(u16 *)(slot + 0x78) == 0) {
            linkedSlot = *(char **)(*(char **)(slot + 0xA8) + 0x24);
            if (linkedSlot != NULL) {
                *(u16 *)(slot + 0x7A) += *(s32 *)(*(char **)(linkedSlot + 0x78) + 0x60);
            }
            *(u16 *)(slot + 0x78) = 1;
        }
        *(s32 *)(slot + 0x80) &= ~4;
    } else {
        *(s32 *)(slot + 0x80) |= 4;
    }
}
