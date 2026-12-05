#include "common.h"

s32 sortPartitionEntries(s32 lo, s32 hi);

/* Recursive quicksort over the entry index range [lo, hi] of gSortTableBase. */
/* Recursive quicksort over the entry index range [lo, hi] of the sort table gSortTableBase. */ void quickSortEntries(s32 lo, s32 hi) {
    s32 partition;

    if (lo < hi) {
        partition = sortPartitionEntries(lo, hi);
        quickSortEntries(lo, partition);
        quickSortEntries(partition + 1, hi);
    }
}
