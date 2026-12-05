#include "common.h"

s32 itemUpdateAll();
s32 gameRunEntryList();
s32 resolvePath();
s32 streamLoadEntryFlush();
s32 strCpy();
extern u8 gStreamReady;
extern char D_800A476C[];
extern char gOrderState[];
extern char stream_state[];

/* Copies the two name strings from the job record (+0x98 into the order state,
   +0xE4 into the stream state). If no stream is ready, opens the stream from +0x4C
   and resolves the path at +0x130 before starting it; otherwise calls itemUpdateAll. */
/* Copies the job's two name strings into the order and stream state, then opens the stream from the job's path if none is ready; otherwise it runs the item update. */ void jobStartStream(s32 job)
{
    s32 stream;

    strCpy(gOrderState + 0x23D8, job + 0x98);
    strCpy(stream_state + 0x5B82, job + 0xE4);
    if (gStreamReady == 0) {
        stream = streamLoadEntryFlush(1, job + 0x4C);
        resolvePath(job + 0x130);
        gameRunEntryList(stream, D_800A476C);
    } else {
        itemUpdateAll();
    }
}
