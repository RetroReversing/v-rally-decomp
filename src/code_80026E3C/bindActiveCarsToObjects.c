#include "common.h"

void *findObjectById(s32);
s32 setObjectFieldById(void *, s32);
extern void **gCarList;
extern s32 stream_state;

/* Walks the car list gCarList. For each car whose word at +0x48 (dereferenced) is below 4, calls
 * setObjectFieldById with the next odd and even ids. Then clears word +0x24 of object 0 and of the object
 * whose id is (stream byte +0xF) * 2 + 1. */
/* For each car in gCarList whose first field (via a double pointer at +0x48) is below 4, points the field at +0x24 of the next odd and even object ids at the car, then clears +0x24 of object 0 and of the object whose id is slotIndex * 2 + 1. */ void bindActiveCarsToObjects(void) {
    s32 oddIdArg;
    s32 oddId;
    s32 evenId;
    u8 slotIndex;
    void *car;

    car = *gCarList;
    if (car != NULL) {
        evenId = 0;
        oddId = 1;
        do {
            if (**((s32 **) ((s8 *) car + 0x48)) < 4) {
                evenId += 2;
                oddIdArg = oddId;
                oddId += 2;
                setObjectFieldById(car, oddIdArg);
                setObjectFieldById(car, evenId);
            }
            car = *((void **) ((s8 *) car + 4));
        } while (car != NULL);
    }
    slotIndex = *((u8 *) ((s8 *) (*((void **) ((s8 *) &stream_state + 0x32F2))) + 0xF));
    *((s32 *) ((s8 *) findObjectById(0) + 0x24)) = 0;
    *((s32 *) ((s8 *) findObjectById((slotIndex * 2) | 1) + 0x24)) = 0;
}
