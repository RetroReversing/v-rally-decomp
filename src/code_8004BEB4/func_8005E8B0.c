#include "common.h"

extern char gOrderState[];
extern char stream_state[];
extern void *gSelectState;
s32 slotSetSelected(s32 a, s32 b, void *c);
s32 reconcileRecordOrder(void);

/* Advances the select step counter while it is below the order's slot count, marking the
 * next slot as selected; once the counter is 2 or more, sets the select timer to 60. */
/* Advances the select step counter while it is below the order's slot count, marking the next slot as selected; once the counter is 2 or more, sets the select timer to 60. */ s32 selectStepSlotOrStartTimer(s32 slot)
{
    void *selectRec;
    u16 stepCount;
    u16 nextStep;

    selectRec = *(void **)(stream_state + 0x32F2);
    stepCount = *(u16 *)((char *)selectRec + 0xE);
    if ((u32)stepCount < *(u8 *)(gOrderState + 0x7D50)) {
        nextStep = stepCount + 1;
        *(u16 *)((char *)selectRec + 0xE) = nextStep;
        slotSetSelected(slot, (nextStep & 0xFFFF) - 1, selectRec);
        reconcileRecordOrder();
    } else if ((u32)stepCount < 2) {
        *(s16 *)((char *)gSelectState + 0x220) = 0x3C;
    }
    return 0;
}
