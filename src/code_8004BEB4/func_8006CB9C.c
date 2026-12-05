#include "common.h"

s32 findRecordByInitials(u8 *);
extern s32 D_800ADF70;
extern char D_800C3A50[];
extern u16 gRaceRankKeys[];

/* For each of 4 groups of 3 entries, reads an entry's status (from findRecordByInitials) and writes a 16-bit value into gRaceRankKeys: 0xFFFF for status 5, otherwise the clamped distance to D_800ADF70 with the sign in bit 0 and the status in the top bits. */
/* Builds gRaceRankKeys for 4 groups of 3 race records: 0xFFFF for status 5, else a clamped distance key with sign in bit 0 and the status in the top bits. */ void buildRaceRankKeys(void) {
    s32 recStatus;
    s32 slotIdx;
    s32 recOff;
    u8 slot;
    u8 group;
    s32 key;
    u16 *keys;

    keys = gRaceRankKeys;
    group = 0;
    do {
        slot = 0;
        do {
            slotIdx = slot;
            recOff = slotIdx << 4;
            recStatus = findRecordByInitials((u8 *)(recOff + D_800C3A50));
            if ((recStatus & 0xFF) == 5) {
                keys[slotIdx] = 0xFFFF;
            } else {
                key = D_800ADF70 - *(s32 *)(D_800C3A50 + recOff);
                if (key >= 0) {
                    if (key >= 0x4000) {
                        key = 0x3FFE;
                    }
                    key &= ~1;
                } else {
                    key = -key;
                    if (key >= 0x4000) {
                        key = 0x3FFE;
                    }
                    key |= 1;
                }
                keys[slot] = key | ((recStatus & 0xFF) << 14);
            }
            slot++;
        } while (slot < 3);
        group++;
    } while (group < 4);
}
