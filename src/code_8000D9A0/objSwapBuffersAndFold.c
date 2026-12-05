#include "common.h"

void objFoldCounters(int a);

/* Swaps the current and pending buffer words (+0x20 and +0x24) when a pending buffer is set,
 * then folds the counters for the current buffer. */
void objSwapBuffersAndFold(char *obj) {
    char *p = obj;
    if (*(int *)(p + 0x24)) {
        int t = *(int *)(p + 0x20);
        *(int *)(p + 0x20) = *(int *)(p + 0x24);
        *(int *)(p + 0x24) = t;
    }
    objFoldCounters(*(int *)(p + 0x20));
}
