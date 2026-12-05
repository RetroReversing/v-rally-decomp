#include "common.h"

extern void raceInterpRoutePoint(void *, s32, s16, void *);

/* Spreads a level ramp from the table's start byte to its end byte across the route points, one step per point, and interpolates each point through raceInterpRoutePoint. */
void interpRouteLevelRamp(void *obj)
{
  s32 pointIdx;
  s32 rampStep;
  s32 nextIdx;
  char *entryBase;
  u8 startLevel;
  u8 endLevel;
  s32 rampValue;
  s32 rampLevel;
  void *rampTable;

  rampTable = *((void **) (((char *) obj) + 0x78));
  pointIdx = *((u16 *) (((char *) obj) + 0x88));
  startLevel = *((u8 *) (((char *) rampTable) + 0x14));
  endLevel = *((u8 *) (((char *) rampTable) + 0x17));
  rampStep = ((s32) (endLevel - startLevel)) / ((s32) (pointIdx - 1));
  rampLevel = startLevel;
  rampValue = rampLevel;
  nextIdx = 0;
  if (pointIdx == 0)
  {
    goto block_3;
  }
  rampValue = (rampLevel << 2) + rampLevel;
  loop_2:
  pointIdx = nextIdx & 0xFFFF;
#ifdef PORT
  raceInterpRoutePoint(obj, pointIdx, (s16) rampLevel, (void *) (((*((char **) (((char *) (*((void **) (((char *) obj) + 0x78)))) + 0x1C))) + (pointIdx * 0xC)) + 6));
#else
  raceInterpRoutePoint(obj, pointIdx, (s16) rampLevel, (void *) (((*((s32 *) (((char *) (*((void **) (((char *) obj) + 0x78)))) + 0x1C))) + (pointIdx * 0xC)) + 6));
#endif
  nextIdx += 1;
  entryBase = ((char *) (*((void **) (((char *) obj) + 0x78)))) + 0x1C;
#ifdef PORT
  *((s16 *) (((char *) ((*((char **) entryBase)) + (pointIdx * 0xC))) + 4)) = (s16) (rampValue * 2);
#else
  *((s16 *) (((char *) ((pointIdx * 0xC) + (*((s32 *) entryBase)))) + 4)) = (s16) (rampValue * 2);
#endif
  rampValue += (rampStep << 2) + rampStep;
  if (((u32) (nextIdx & 0xFFFF)) < ((u16) (*((u16 *) (((char *) obj) + 0x88)))))
  {
    rampLevel += rampStep;
    goto loop_2;
  }
  block_3:
  return;
}
