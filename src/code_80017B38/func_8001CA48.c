#include "common.h"

extern s32 gMainObj;
s32 objSetFlagSlot(s32, s32);
s32 objInitTransform(s32, s32);

/* Clears flag slot 4 of the main object, then initialises the main object's transform from srcObj. */
void initMainObjTransform(s32 srcObj) {
    objSetFlagSlot(gMainObj, 4);
    objInitTransform(srcObj, gMainObj);
}
