#include "common.h"

s32 ctrl_set_field();

typedef struct { s32 field; s32 value; } CtrlPair;

/* Applies each (field, value) pair in the table of `count` entries to the controller
 * context `ctx` via ctrl_set_field. */
void ctrlApplyFieldPairs(u8 ctx, u8 *table, u32 count) {
    u8 index;

    index = 0;
    if (count != 0) {
        do {
            ctrl_set_field(ctx, *(s32 *)(table + index * 8), *(s32 *)(table + index * 8 + 4));
            index++;
        } while (index < count);
    }
}
