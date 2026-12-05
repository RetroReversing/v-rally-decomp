#include "common.h"

#ifdef PORT
extern u8 *gSelectState;
#else
extern s32 gSelectState;
#endif
void *textObjGet(u32 index);

/* Returns the select state word for an object: its slot number (byte +0xA, scaled by 4) indexes the table at gSelectState + 0xE4. */
s32 selectGetObjState(u32 objIndex) {
    #ifdef PORT
    return *(s32 *)(gSelectState + (*(s8 *)((s8 *)textObjGet(objIndex) + 0xA) * 4) + 0xE4);
#else
    return *(s32 *)((s8 *)((*(s8 *)((s8 *)textObjGet(objIndex) + 0xA) * 4) + gSelectState) + 0xE4);
#endif
}
