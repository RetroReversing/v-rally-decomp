#include "common.h"

typedef struct RObj { char pad0[4]; struct RObj *next; char pad8[0x14 - 8]; s32 flags; char pad18[0x48 - 0x18]; s32 *pos; char pad4C[0x6C - 0x4C]; struct { s32 *times; s32 pad; s32 place; } *res; } RObj;
typedef struct REntry { char name[4]; s32 total; s32 diff; s32 rate; u8 pos; u8 idx; u8 b; u8 pad; RObj *obj; } REntry;
typedef struct RPlayer { char name[4]; s32 time; s32 pad; s32 c; char pad2[2]; u8 d; } RPlayer;
typedef struct RName { char name[10]; u16 v; char pad[0x28 - 12]; } RName;
typedef struct RCfg { char pad0[0xE]; u16 mode; char pad10[7]; u8 c17; char pad18[6]; u16 cls; char pad20[2]; u16 sel; char pad24[0x32 - 0x24]; u8 order[0x12]; RName names[4]; } RCfg;
typedef struct RRec { s32 time; u8 c4; u8 pad5; char name[4]; u8 cA; char padB[0x40 - 0xB]; } RRec;
typedef struct RData { char pad0[0x2C]; RRec recs[8]; s32 vals[8]; } RData;

extern RData *getRaceDataOffset(void);
extern void insertRaceRecord(s32, RData *, s32, REntry *, s32, s32);
extern void strCpy(char *, char *);
extern s32 gRecordTimeScale;
extern u8 gCurCount;
extern s32 gClassTotals[][8];
extern s32 D_800B560C[][8];
extern RObj **gCarList;
extern RCfg *gRecords;
extern REntry gResultsTable[4];
extern RPlayer D_800C7FF0;
s32 abs(s32);

/* Fills gResultsTable for the finished race, one entry per car in finish
 * order: total and rate from the lap times, the car's name, and the diff to
 * the leader. Also adds the class totals and the bonus for a tied last place,
 * and copies the local player's record into D_800C7FF0. */
void computeRaceResults(void) {
    RData *raceData;
    RObj *carObj;
    u8 carIdx;
    u8 lapIdx;
    s32 *timePtr;
    s32 totalTime;
    s32 finishPos;
    RCfg *recCfg;
    s32 lapCount;
    u8 resultIdx;
    s32 pickVal;
    s32 *classTotals;

    raceData = getRaceDataOffset();
    carObj = *gCarList;
    carIdx = 0;
    while (carObj != NULL) {
        classTotals = gClassTotals[0];
        lapIdx = 0;
        totalTime = 0;
        lapCount = gCurCount - 1;
        timePtr = carObj->res->times + 1;
        while (lapIdx < lapCount) {
            lapIdx++;
            totalTime += *timePtr++;
        }
        finishPos = carObj->res->place - 1;
        recCfg = gRecords;
        gResultsTable[(u8)finishPos].obj = carObj;
        strCpy(gResultsTable[(u8)finishPos].name, recCfg->names[recCfg->order[carIdx]].name);
        pickVal = gRecords->names[gRecords->order[carIdx]].v;
        gResultsTable[(u8)finishPos].idx = carIdx;
        gResultsTable[(u8)finishPos].total = totalTime;
        gResultsTable[(u8)finishPos].b = pickVal;
        if (totalTime != 0) {
            gResultsTable[(u8)finishPos].rate = (u32)(raceData->vals[gRecords->sel] * gRecordTimeScale * 3600) / (u32)(totalTime * 1000); } else {
            gResultsTable[(u8)finishPos].rate = 0;
        }
        {
        RCfg *c2 = gRecords;
        if (c2->cls != 5) {
            *(s32 *)((u8 *)(classTotals + c2->cls) + (carIdx << 5)) += totalTime;
            if (totalTime != 0) {
                s32 *classRates = classTotals + 4;
                *(s32 *)((u8 *)(classRates + c2->cls) + (carIdx << 5)) += raceData->vals[c2->sel];
            }
        }
        }
        gResultsTable[(u8)finishPos].pos = *carObj->pos;
        if (gResultsTable[(u8)finishPos].pos < 4 && gResultsTable[(u8)finishPos].total != 0 && !(carObj->flags & 0x200)) {
            insertRaceRecord(totalTime, raceData, gResultsTable[(u8)finishPos].b, &gResultsTable[(u8)finishPos], gRecords->c17, gResultsTable[(u8)finishPos].rate);
        }
        carObj = carObj->next;
        carIdx++;
    }
    for (resultIdx = 0; resultIdx < 4; resultIdx++) {
        if (gResultsTable[resultIdx].total != 0) {
            gResultsTable[resultIdx].diff = abs(gResultsTable[resultIdx].total - gResultsTable[0].total); } else {
            gResultsTable[resultIdx].diff = 0;
        }
    }
    if (gRecords->mode == 2 && (u32)gResultsTable[3].total < (u32)gResultsTable[2].total) {
        if (gRecords->cls != 5) {
            s32 *classTotalsRow = gClassTotals[0];
            *(s32 *)((u8 *)(classTotalsRow + gRecords->cls) + (gResultsTable[3].idx << 5)) += 15000;
            gResultsTable[3].total = 0;
            gResultsTable[3].rate = 0;
            gResultsTable[3].diff = 0;
        }
    }
    strCpy(D_800C7FF0.name, raceData->recs[gRecords->sel].name);
    D_800C7FF0.time = raceData->recs[gRecords->sel].time;
    D_800C7FF0.c = raceData->recs[gRecords->sel].cA;
    D_800C7FF0.d = raceData->recs[gRecords->sel].c4;
}
