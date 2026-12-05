#include "common.h"

/* Sets the +0x41 flag byte of the select list's head node (the node at selectGetEntry(index)) to 1. */
extern void *selectGetEntry(u32 index);

void select_set_head_flag(u32 index) {
    ((s8 *)selectGetEntry(index))[0x41] = 1;
}
