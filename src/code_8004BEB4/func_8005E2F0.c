#include "common.h"

extern char *gRecords;
void selectStateReset(int a);
void selectSetItem(int a, int b);

/* Resets the select state, runs selectSetItem(3, 1), and clears the 16-bit value at gRecords+0x22. */
/* Resets the select state, sets select item 3 to 1, and clears the 16-bit value at gRecords+0x22. */ int selectResetDefaults(void) {
    selectStateReset(1);
    selectSetItem(3, 1);
    *(short *)(gRecords + 0x22) = 0;
    return 0;
}
