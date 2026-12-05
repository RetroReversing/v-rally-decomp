#include "common.h"

extern char stream_state[];
extern char *gSelectState;
extern char *gRecords;
void leagueSetFlag14(void *);

/* Clears the stream's current item timer and the select-state flag, marks the league entry as set, and returns the record's base index: +9 when that entry's type is 2, +4 otherwise. */
/* Finishes the current select item: clears its timer and the select-state flag, marks the league entry as set, and returns the record base index (+9 for type-2 entries, else +4). */ s32 selectFinishItem(void)
{
    char *curItem;
    char *selState;

    curItem = *(char **)(stream_state + 0x32F2);
    selState = gSelectState;
    *(s16 *)(curItem + 0x22) = 0;
    *(s8 *)(selState + 0x245) = 0;
    leagueSetFlag14(*(void **)(stream_state + 0x325A));
    if (*(s16 *)(*(char **)(stream_state + 0x325A) + 2) == 2) {
        return *(u16 *)(gRecords + 0x20) + 9;
    }
    return *(u16 *)(gRecords + 0x20) + 4;
}
