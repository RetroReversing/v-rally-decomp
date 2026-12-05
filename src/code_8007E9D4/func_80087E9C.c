#include "common.h"

/* Steps a stream record's entry list: the top entry's time-to-live at +0x124 counts down (0xFF means
 * it never expires), and when it reaches zero the entry is dropped. If an entry is left, its
 * parameters are copied into the record. Returns the entry's word at +0xD4, or fallbackWord if none is left. */
s32 advanceStreamEntries(u8 *rec, s32 fallbackWord) {
    s32 topIdx;
    u8 *entryTtls;
    u8 ttl;
    u8 nextTtl;
    s32 *entryWords;
    u16 *entryHalves;
    u16 halfWord;
    topIdx = rec[0xD3] - 1;
    entryTtls = rec + topIdx;
    ttl = entryTtls[0x124];
    if (ttl != 0xFF) {
        nextTtl = ttl - 1;
        entryTtls[0x124] = nextTtl;
        if (nextTtl == 0) {
            rec[0xD3] = topIdx;
            topIdx = -1;
        }
    }
    if (topIdx >= 0) {
        #ifdef PORT
        entryWords = (s32 *)(rec + topIdx * 4);
#else
        entryWords = (s32 *)(topIdx * 4 + (s32)rec);
#endif
        fallbackWord = entryWords[0xD4 / 4];
        *(s32 *)(rec + 0x34) = entryWords[0xE8 / 4];
        *(s32 *)(rec + 0x30) = entryWords[0xFC / 4];
        rec[0xB4] = *(rec + topIdx + 0x129);
        *(f32 *)(rec + 0x6C) = (f32)*(rec + topIdx + 0x12E);
        #ifdef PORT
        entryHalves = (u16 *)(rec + topIdx * 2);
#else
        entryHalves = (u16 *)(topIdx * 2 + (s32)rec);
#endif
        halfWord = entryHalves[0x110 / 2];
        *(u16 *)(rec + 0x9A) = halfWord;
        *(u16 *)(rec + 0x9C) = entryHalves[0x11A / 2];
        *(f32 *)(rec + 0x20) = *(volatile f32 *)(rec + 0x6C) * *(f32 *)(rec + 0x68);
    }
    return fallbackWord;
}
