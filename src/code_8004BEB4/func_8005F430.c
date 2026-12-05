#include "common.h"

extern char *gSelectState;
void select_group_set_value(int group, int value);

/* Clears selection group 0 and the gSelectState+0x24D flag (the counterpart of func_80070FB0). */
int clearSelectionState(void) {
    select_group_set_value(0, 0);
    *(char *)(gSelectState + 0x24D) = 0;
    return 0;
}
