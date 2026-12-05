#include "common.h"

typedef struct {
    u8 data[5][0x2A];
    s16 vals[5];
    u8 count;
    u8 pad;
} Rec;
typedef struct {
    u8 pad0[4];
    u8 obj[6];
    Rec recs[4];
    u8 pad1[0x3A4 - 0x382];
    f32 x3A4;
} Mgr;
extern Mgr *gRaceCtx;
void memset(void *, s32, s32);
void strCpy(void *, void *);
s32 fontTextWidth(void *, void *, u8, f32, u8);

/* Clears the value slots of the four records, then fills each of the `count` entries of every
 * record: decodes the entry into a scratch buffer and stores fontTextWidth's result in vals. */
/* Clears the value slots of the four records, then stores the pixel width of each text entry in vals. */ void raceRecordsMeasureWidths(void)
{
    u8 textBuf[0x2A];
    u8 recIdx;
    u8 entryIdx;
    Mgr *unusedMgr;
    s16 unusedWidth;

    memset(textBuf, 0, 0x2A);
    for (recIdx = 0; recIdx < 4; recIdx++) {
        for (entryIdx = 0; entryIdx < 5; entryIdx++) {
            gRaceCtx->recs[recIdx].vals[entryIdx] = 0;
        }
    }
    for (recIdx = 0; recIdx < 4; recIdx++) {
        for (entryIdx = 0; entryIdx < gRaceCtx->recs[recIdx].count; entryIdx++) {
            strCpy(textBuf, gRaceCtx->recs[recIdx].data[entryIdx]);
            gRaceCtx->recs[recIdx].vals[entryIdx] = fontTextWidth((void *)(gRaceCtx->pad0 + 4), (void *)(textBuf), (u8)(1), (f32)(gRaceCtx->x3A4), (u8)(0));
        }
    }
}
