#include "common.h"

/* Registers flag 0xA on the main object's flag slots, then initialises its sub-state. */
s32 initObjectSubState(s32);
s32 objSetFlagSlot(s32, s32);
extern s32 gMainObj;

void resetMainObjectFlags(void) {
    objSetFlagSlot(gMainObj, 0xA);
    initObjectSubState(gMainObj);
}
