#include "common.h"

s32 tallyRoomPlayerPoints();
s32 tallyGroupPoints();
s32 raceBumpSlotCounters();
s32 scoreActiveEntries();
s32 updateRecordAchievements();
s32 hiscore_refresh_all();
s32 carStatePackRecord();
s32 saveRaceToPak();
s32 memset();
extern char gOrderState[];

/* Clears the 0x19-byte per-race tally block at gOrderState+0x2530, then runs the
 * per-race bookkeeping passes (points, flags and totals) in the order the race end needs. */
void clearRaceData(void) {
    memset(gOrderState + 0x2530, 0, 0x19);
    tallyRoomPlayerPoints();
    tallyGroupPoints();
    raceBumpSlotCounters();
    scoreActiveEntries();
    hiscore_refresh_all();
    updateRecordAchievements();
    carStatePackRecord();
    saveRaceToPak();
}
