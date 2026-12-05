#include "common.h"

typedef struct Obj53 {
    u8 pad0[0xE];
    u16 e;
    u8 pad10[0xE];
    u16 state;
    u16 prevStep;
    u16 step;
    u8 pad24[6];
    u16 flags;
} Obj53;
extern u8 gOrderState[];
extern u8 stream_state[];
extern Obj53 *gRecords;
extern u8 D_800C365C[];
extern u8 D_800C7FA1;
extern u8 gLeaderFlag;
extern u8 gOverlayMode;
extern u8 D_800C81FF;
extern u16 D_800B5B52;
extern void update_records(void);
extern void update_split_deltas(void);
extern void pack_tile_rows(void);
extern void carStatePackRecord(void);
extern void saveRaceToPak(void);
extern void buildRaceResults(void);

/* Ends the current stage state: stores result m, sets the end-of-stage flags from
 * the record time, moves the record to state 8, and saves its step as prevStep. */
#define FINISH_STAGE(m)                                   \
    finRec = gRecords;                                 \
    stream_state[0x7F4F] = (m);                       \
    stream_state[0x7F51] = finRec->e;                      \
    if (stream_state[0x7CF3] < finRec->e) {                \
        stream_state[0x7F4E] = 1;                     \
    } else {                                        \
        stream_state[0x7F4E] = 0;                     \
    }                                               \
    finRec = gRecords;                                 \
    savedStep = finRec->prevStep;                                 \
    *(s32 *)(gOrderState + 0x8030) = 6;              \
    finRec->state = 8;                                   \
    finRec->prevStep = 0;                                   \
    finRec->step = savedStep;

/* Per-frame update of the stage state machine. Each state waits for a set step
 * count, then runs its finish routines, sets its record flag and stage counter,
 * and calls FINISH_STAGE with the result code. */
void raceStageStateUpdate(void)
{
    Obj53 *rec;
    Obj53 *finRec;
    u16 step;
    u16 savedStep;
    u8 i;
    u8 allDone;

    pack_tile_rows();
    saveRaceToPak();
    rec = gRecords;
    step = rec->step + 1;
    rec->step = step;
    switch (rec->state) {
    case 1:
        if (step == 4) {
            rec->flags |= 0x1000;
            update_records();
            buildRaceResults();
            update_split_deltas();
            carStatePackRecord();
            saveRaceToPak();
            if (D_800B5B52 == 0) {
                D_800B5B52++;
            }
            FINISH_STAGE(2);
        }
        break;
    case 2:
        if (step == 5) {
            rec->flags |= 0x2000;
            update_records();
            buildRaceResults();
            update_split_deltas();
            carStatePackRecord();
            saveRaceToPak();
            if (D_800B5B52 == 1) {
                D_800B5B52++;
            }
            FINISH_STAGE(3);
        }
        break;
    case 3:
        if (step == 6) {
            update_records();
            allDone = 1;
            i = 0;
            do {
                if (D_800C365C[i << 6] != 1) {
                    allDone = 0;
                }
                i++;
            } while (i < 3 && allDone);
            if (allDone) {
                gRecords->flags |= 0x4000;
            }
            if (D_800B5B52 == 2) {
                D_800B5B52++;
            }
            buildRaceResults();
            update_split_deltas();
            carStatePackRecord();
            saveRaceToPak();
            FINISH_STAGE(4);
        }
        break;
    case 4:
        if (step == 3) {
            update_records();
            buildRaceResults();
            update_split_deltas();
            carStatePackRecord();
            saveRaceToPak();
            FINISH_STAGE(8);
        }
        break;
    }
}
