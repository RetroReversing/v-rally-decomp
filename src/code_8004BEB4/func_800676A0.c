#include "common.h"

extern s32 selectOpenRecordSlot(s32, s32); extern s32 strCmp(u8 *, u8 *); extern s32 gRecordTimeScale; extern u8 *gSelectState; extern u8 *gRecords; extern s16 *gLeague; extern s16 D_800C6F12;

/* Name-entry letter picker: the stick moves the current letter (A-Z, wrapping),
   which is written at offset 3 of the entry. Once two letters are set, checks
   the name against the four league records; a match leaves the entry for a
   retry, no match clears league slot 1 and resets the league. */
/* Name-entry letter picker: the stick moves the current letter (A-Z, wrapping), written at offset 3 of the entry. Once two letters are set, checks the name against the four league records; a match leaves the entry for a retry, no match clears league slot 1 and resets the league. */ s32 updateNameEntryLetter(void)
{
    u8 *nameEntry = gSelectState + 0x280;
    u8 recIdx;
    if (*(s8 *)nameEntry > 0) {
        nameEntry[1]++;
        if ((s8)nameEntry[1] == 0x1a) nameEntry[1] = 0;
    } else if (*(s8 *)nameEntry < 0) {
        nameEntry[1]--;
        if ((s8)nameEntry[1] < 0) nameEntry[1] = 0x19;
    }
    nameEntry[0] = 0;
    (nameEntry + nameEntry[2])[3] = nameEntry[1] + 0x41;
    if (nameEntry[2] == 2) {
        recIdx = 0;
        do {
            if (strCmp(gRecords + (((((recIdx << 2) + recIdx)) << 3) + 0x44), nameEntry + 3) == 0) break;
            recIdx++;
        } while (recIdx < 4);
        if (recIdx == 4) {
            gLeague[1] = 0;
            selectOpenRecordSlot(0, 0);
        } else {
            D_800C6F12 = gRecordTimeScale * 2;
        }
        return 0;
    }
    nameEntry[2]++;
    return 0;
}
