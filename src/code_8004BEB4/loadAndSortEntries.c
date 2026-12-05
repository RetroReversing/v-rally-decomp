#include "common.h"

extern int gSortTableBase;
void quickSortEntries(int lo, int hi);

/* Stores the first word of hdr as the sort table base, then quicksorts entries 0 to the u16 count at +4, minus one. */
void loadAndSortEntries(int *hdr) {
    gSortTableBase = hdr[0];
    quickSortEntries(0, ((unsigned short *)hdr)[2] - 1);
}
