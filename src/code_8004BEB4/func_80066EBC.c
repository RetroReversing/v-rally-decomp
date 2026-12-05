#include "common.h"

extern char stream_state[];
s32 select_draw_results_table();

/* Looks up the current select entry (from stream_state+0x325A, indexed by its
 * word at +2, 20-byte entries in the table at +0x10) and passes the value at
 * entry+0xE through the state's lookup table at stream_state+0x32F2 (+0x32).
 * Values of 2 or more pass -1. */
/* Looks up the current select entry and passes its mapped value to select_draw_results_table; values of 2 or more pass -1. */ void drawCurrentSelectEntry(void) {
    char *entry;
    u8 kind;
    s8 drawArg;

    entry = *(char **)(stream_state + 0x325A);
    kind = *(u8 *)(*(char **)(entry + 0x10) + *(s16 *)(entry + 2) * 20 + 0xE);
    if (kind < 2) {
        drawArg = *(u8 *)(*(char **)(stream_state + 0x32F2) + kind + 0x32);
    } else {
        drawArg = -1;
    }
    select_draw_results_table(drawArg);
}
