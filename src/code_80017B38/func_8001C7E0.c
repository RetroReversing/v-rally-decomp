#include "common.h"

extern char gOrderState[];
extern char stream_state[];
extern s32 gSlotSampleA;
extern s32 gSlotSampleB;
extern s32 gSlotSampleC;

/* Saves three of the object's per-frame values (+0xDC, +0x128, +0x174) into the
 * gSlotSampleA/CE90/CE94 tables at the current slot, when the stream state matches one of
 * the three recording cases (the object's +0x90 type against the stream's track type). */
/* Copies the object's three per-frame values (+0xDC, +0x128, +0x174) into the gSlotSample tables at the current slot when the stream's track type matches one of the recording cases. */ void recordObjectSlotSample(void *obj) {
    s32 slotIndex;
    s32 *sampleA;
    s32 *sampleB;
    s32 *sampleC;
    slotIndex = *(s32 *)(*(char **)(*(char **)(gOrderState + 0x23D0) + 0x1C));
    slotIndex &= -(slotIndex != 6);
    if ((u32)slotIndex < 4) {
        if (*(u16 *)(*(char **)(stream_state + 0x32F2) + 0xE) == 2 &&
            !(*(u16 *)(*(char **)(stream_state + 0x32F2) + 0x12) & 1) &&
            *(s32 *)((char *)obj + 0x90) == 3) {
            sampleA = (s32 *)((char *)&gSlotSampleA + slotIndex * 12);
            sampleA[0] = *(s32 *)((char *)obj + 0xDC);
            sampleB = (s32 *)((char *)&gSlotSampleB + slotIndex * 12);
            sampleB[0] = *(s32 *)((char *)obj + 0x128);
            sampleC = (s32 *)((char *)&gSlotSampleC + slotIndex * 12);
            sampleC[0] = *(s32 *)((char *)obj + 0x174);
        } else if (*(u16 *)(*(char **)(stream_state + 0x32F2) + 0xE) == *(s32 *)((char *)obj + 0x90) &&
                   (*(u16 *)(*(char **)(stream_state + 0x32F2) + 0x12) & 1) &&
                   *(u16 *)(*(char **)(stream_state + 0x32F2) + 0xE) == 2) {
            sampleA = (s32 *)((char *)&gSlotSampleA + slotIndex * 12);
            sampleA[0] = *(s32 *)((char *)obj + 0xDC);
            sampleB = (s32 *)((char *)&gSlotSampleB + slotIndex * 12);
            sampleB[0] = *(s32 *)((char *)obj + 0x128);
            sampleC = (s32 *)((char *)&gSlotSampleC + slotIndex * 12);
            sampleC[0] = *(s32 *)((char *)obj + 0x174);
        } else if (*(u16 *)(*(char **)(stream_state + 0x32F2) + 0xE) == 1 &&
                   *(s32 *)((char *)obj + 0x90) == *(u16 *)(*(char **)(stream_state + 0x32F2) + 0xE)) {
            sampleA = (s32 *)((char *)&gSlotSampleA + slotIndex * 12);
            sampleA[0] = *(s32 *)((char *)obj + 0xDC);
            sampleB = (s32 *)((char *)&gSlotSampleB + slotIndex * 12);
            sampleB[0] = *(s32 *)((char *)obj + 0x128);
            sampleC = (s32 *)((char *)&gSlotSampleC + slotIndex * 12);
            sampleC[0] = *(s32 *)((char *)obj + 0x174);
        }
    }
}
