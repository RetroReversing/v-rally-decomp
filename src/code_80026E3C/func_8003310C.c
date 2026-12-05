#include "common.h"

s32 interpRouteLevelRamp(void *);
s32 track_resample_path(void *);
extern s32 gSnapIndex;
extern char gRouteIdTable[];

/* For each object in the circular list starting at arg0 (linked via +0x5C), looks up
 * the object's id (+0x8C) among the 12 rows of the current table at gRouteIdTable. A match
 * runs interpRouteLevelRamp on the object; no match runs track_resample_path. */
/* Walks the circular car list and matches each car's id against the 12 rows of gRouteIdTable for the current snap index; a match runs interpRouteLevelRamp, no match runs track_resample_path. */ void updateCarRouteList(void *listHead)
{
    void *car;
    void *firstCar;
    s16 rowIdx;
    s32 rowOffset;

    car = listHead;
    firstCar = listHead;
    do
    {
        rowIdx = 0;
        do
        {
            rowOffset = (((s32)(rowIdx << 16)) >> 13) + (gSnapIndex << 5);
            if (*(u16 *)(gRouteIdTable + rowOffset) == *(u16 *)((char *)car + 0x8C))
            {
                interpRouteLevelRamp(car);
                break;
            }
            rowIdx++;
        } while (rowIdx < 12);
        if (rowIdx == 12)
        {
            track_resample_path(car);
        }
        car = *(void **)((char *)car + 0x5C);
    } while (car != firstCar && car != NULL);
}
