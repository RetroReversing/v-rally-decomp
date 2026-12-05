#include "common.h"

extern s32 gLookupTableHead;

/* Stores value into the global gLookupTableHead. */
/* Stores the head word of the lookup table at gLookupTableHead. */ void setLookupTableHead(s32 head) {
    gLookupTableHead = head;
}
