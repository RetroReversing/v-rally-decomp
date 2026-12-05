#include "common.h"

/* Copies the object's state word (+0x90) into the state slot pointed to by ctrl+0x1C,
 * then sets the flag at ctrl's sub-block +0x6C: 0 when the state is 7, otherwise 1. */
void copyObjStateToCtrl(void *src, void *ctrl) {
    s32 state;

    state = *(s32 *)((s8 *)src + 0x90);
    *(*(s32 **)((s8 *)ctrl + 0x1C)) = state;
    if (state == 7) {
        *(s32 *)((s8 *)*(void **)((s8 *)ctrl + 0x30) + 0x6C) = 0;
        return;
    }
    *(s32 *)((s8 *)*(void **)((s8 *)ctrl + 0x30) + 0x6C) = 1;
}
