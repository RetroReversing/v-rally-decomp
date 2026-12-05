#include "common.h"

#ifdef PORT
extern u8 *gMainObj;
void objSetFlagSlot(void *, s32);
void init_obj_state(void *);
#else
extern s32 gMainObj;
#endif

/* Resets the main object: sets its flag slot 9, then re-initialises its state. */
void obj_main_reset(void) {
    objSetFlagSlot(gMainObj, 9);
    init_obj_state(gMainObj);
}
