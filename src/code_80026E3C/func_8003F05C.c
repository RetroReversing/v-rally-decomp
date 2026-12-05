#include "common.h"

/* Per-frame update for a race HUD element, using the same layout as updateRacePlaceHud. While the
 * target's race timer (0x18) is 0x65 or more, it counts down the elements' display state. Below that,
 * it just decrements the timer. Then it looks up the element's track entry and sets its x offset to
 * minus half its width. */
/* Per-frame update for a race HUD element: counts down its display state while the race timer is high, then sets its x offset to minus half the width of its track entry. */ void raceHudElemUpdate(void *object) {
    u8 *hudObj = object;
    u8 *target;
    u8 *raceInfo;
    s32 flags;
    s32 raceTimer;
    u8 *trackEntries;
    u8 *trackEntry;
    s32 entryIndex;

    target = *(u8 **)(*(u8 **)(hudObj + 0xA8) + 0x24);
    if (target != 0) {
        flags = *(s32 *)(hudObj + 0x80) | 4;
        *(s32 *)(hudObj + 0x80) = flags;
        raceInfo = *(u8 **)(target + 0x70);
        raceTimer = *(s32 *)(raceInfo + 0x18);
        if (raceTimer >= 0x65) {
            *(s32 *)(hudObj + 0x80) = flags & ~4;
            *(s16 *)(hudObj + 0x7A) = *(s32 *)(*(u8 **)(target + 0x70) + 0x10);
            if (*(s32 *)(*(u8 **)(target + 0x70) + 0x14) == 2) {
                *(s32 *)(hudObj + 0xA0) |= 0x40;
            } else {
                *(s32 *)(hudObj + 0xA0) &= ~0x40;
            }
            *(s32 *)(*(u8 **)(target + 0x70) + 0x18) -= 1;
        } else {
            if (raceTimer > 0) {
                *(s32 *)(raceInfo + 0x18) = raceTimer - 1;
            }
        }
        trackEntries = *(u8 **)(hudObj + 0xA4);
        entryIndex = *(s16 *)(hudObj + 0x7A);
        trackEntry = *(u8 **)(*(u8 **)(trackEntries + 4) + entryIndex * 4);
        *(s16 *)(hudObj + 0x70) = -(*(u16 *)(trackEntry + 6) >> 1);
    }
}
