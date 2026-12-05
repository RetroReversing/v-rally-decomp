#include "common.h"

void AddObjectEntry(void);
extern s32 gSelectStepMode;

/* If selection step mode is 2, calls AddObjectEntry. */
/* When the select step is 2, appends the current object to the selection list. */ void selectStepAddObject(void) {
    if (gSelectStepMode == 2) {
        AddObjectEntry();
    }
}
