#include "common.h"

extern s32 gMainObj;
s32 objSetFlagSlot(s32, s32);
s32 copyObjStateToCtrl(s32, s32);

/* Clears flag slot 0 of the main object, then calls copyObjStateToCtrl with index and the main object. */
/* Clears flag slot 0 of the main object, then copies the main object's state into the control block for the given index. */ void resetMainObjForIndex(s32 index) {
    objSetFlagSlot(gMainObj, 0);
    copyObjStateToCtrl(index, gMainObj);
}
