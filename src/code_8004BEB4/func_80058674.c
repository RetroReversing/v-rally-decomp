#include "common.h"

void AddObjectEntry(void);
extern u32 gSelectStepMode;

/* If selection step mode is less than 2 (mode 0 or 1), calls AddObjectEntry. */
/* Adds the object to the select list only while the select step mode is 0 or 1. */ void addObjectEntryInSelectMode(void) {
    if (gSelectStepMode < 2U) {
        AddObjectEntry();
    }
}
