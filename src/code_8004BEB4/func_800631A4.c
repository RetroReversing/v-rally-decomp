#include "common.h"

extern void *gSelectState;
extern s32 gSelectBuffer;
extern void selectUpdateMenuFromRecords();
extern void selectDrawCountLabel();
extern void select_arm_if_clear();
extern s32 selectResetText(s32, s32);
extern void heapFreeBlock(s32);

/* Resets the select-screen state: frees the heap block held in gSelectBuffer if any,
   runs the two teardown calls, and installs two callbacks in the select state. */
/* Resets the select screen: frees the heap block in gSelectBuffer if any, runs the two teardown calls, resets the select text, and installs the menu and label callbacks in the select state. */ s32 selectResetScreenState(s32 textSlot, s32 textValue)
{
    select_arm_if_clear();
    if (gSelectBuffer != 0) {
        heapFreeBlock(gSelectBuffer);
        gSelectBuffer = 0;
    }
    selectResetText(textSlot, textValue);
    *(void (**)())((s8 *)gSelectState + 0x288) = selectUpdateMenuFromRecords;
    *(void (**)())((s8 *)gSelectState + 0x28C) = selectDrawCountLabel;
    return 0;
}
