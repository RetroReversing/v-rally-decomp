#include "common.h"

typedef struct SortEntry { s16 data[16]; u16 key; } SortEntry;
extern SortEntry *gSortTableBase;
extern u16 *D_800AFA60;
extern SortEntry D_800C5E08;

/* Hoare partition step for the quicksort of gSortTableBase: the pivot is the sort
 * key of the entry at lo, keys are looked up through D_800AFA60. Swaps entries
 * until the scans cross and returns the split index. */
s32 sortPartitionEntries(s32 lo, s32 hi) {
s32 left;
s32 right;
s32 pivot;
left=lo-1;
right=hi+1;
pivot=D_800AFA60[gSortTableBase[lo].key];
for(;;) {
do { right--; } while(pivot<D_800AFA60[gSortTableBase[right].key]);
do { left++; } while(D_800AFA60[gSortTableBase[left].key]<pivot);
if(left>=right) break;
D_800C5E08=gSortTableBase[left];
gSortTableBase[left]=gSortTableBase[right];
gSortTableBase[right]=D_800C5E08;
}
return right;
}
