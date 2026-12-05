#include "common.h"

void text_obj_set_disabled(u32);
void text_obj_set_enabled(u32);

/* Clears the text objects first..first+count-1 (through text_obj_set_disabled), then
 * calls text_obj_set_enabled for the object at first+offset. */
/* Disables the numObjs text objects starting at firstObj, then enables the object at firstObj + activeOffset. */ void textObjSetRange(int firstObj, int numObjs, int activeOffset) {
    int k;
    for (k = 0; k < numObjs; k++) {
        text_obj_set_disabled(firstObj + k);
    }
    text_obj_set_enabled(firstObj + activeOffset);
}
