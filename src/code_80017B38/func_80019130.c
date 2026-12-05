#include "common.h"

s32 objCreate();
s32 rebaseWords();
s32 rebaseRecords();
s32 heapCallHandler();
s32 heapQueryFreeSize();
s32 resolvePath();
s32 streamLoadEntryFlush();
s32 order_state_reset();
extern s32 gFreeHeap1;
extern s32 gFreeHeap2;
extern s32 gSceneHeapBlock;
extern u8 D_8009BBBC;
extern s32 D_8009D4E8;
extern s32 gRebaseWordBase;
extern char D_800A4190[];
extern char gOrderState[];
extern char stream_state[];

/* Scene resource setup: resolves the level path, sets up the scene heap bases and
 * free-heap sizes, and creates the stream object with a size picked from the level
 * setting at stream_state+0x7678. Then rebases the pointer table at entries (its
 * count is the u16 at +4) and each record it points to. Returns entries. */
void *sceneResourceSetup(u8 *entries)
{
    s32 i;
    u8 *rec;
    u8 *hdr;
    u8 *table;
    s32 streamSetting;

    table = entries;
    resolvePath(D_800A4190);
    gRebaseWordBase = streamLoadEntryFlush(gSceneHeapBlock, gOrderState + 0x23D8);
    D_8009D4E8 = streamLoadEntryFlush(gSceneHeapBlock, stream_state + 0x5B82);
    order_state_reset();
    gFreeHeap1 = heapQueryFreeSize(1);
    gFreeHeap2 = heapCallHandler(2);
    if (D_8009BBBC == 0) {
        streamSetting = *(u8 *)(stream_state + 0x7678);
        switch (streamSetting) {
        case 0: *(s32 *)(gOrderState + 0x72F4) = objCreate(1, 0xF618, 0xD6D8, 1, 6); break;
        case 1: *(s32 *)(gOrderState + 0x72F4) = objCreate(1, 0xFA00, 0xD6D8, 1, 6); break;
        case 2: *(s32 *)(gOrderState + 0x72F4) = objCreate(1, 0xFA00, 0xD6D8, 1, 6); break;
        case 3: *(s32 *)(gOrderState + 0x72F4) = objCreate(1, 0xFA00, 0xC350, 1, 6); break;
        default: goto skip;
        }

    }
skip:
    rebaseWords(table, 1, gRebaseWordBase);
    rec = *(u8 **)table;
    rebaseWords(rec, *(u16 *)(table + 4), gRebaseWordBase);
    hdr = table;
    for (i = 0; i < (s32)*(u16 *)(hdr + 4); i++) {
        rebaseRecords(rec);
        rec += 8;
    }
    return table;
}
