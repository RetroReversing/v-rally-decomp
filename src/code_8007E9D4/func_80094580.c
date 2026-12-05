#include "common.h"

/* Command handler: when cmd == 2, appends val to the list at synth+0x1C and bumps the count at synth+0x14. */
int alSynCommandAppend(char *synth, int cmd, int val) {
    char *items = *(char **)(synth + 0x1C);
    if (cmd == 2) {
        int count = *(int *)(synth + 0x14);
        *(int *)(synth + 0x14) = count + 1;
        ((int *)items)[count] = val;
    }
    return 0;
}
