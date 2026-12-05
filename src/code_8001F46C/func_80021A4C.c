#include "common.h"

extern char *gRecords;
extern char stream_state[];

/* For the first four slots, adds the car's per-tick distance (the value at +0x84 of the
   object at +0x88, divided by 9000) to the u16 at +0x52 of the slot's gRecords entry. */
/* For the first four race slots, adds the car's per-tick distance (from its +0x88 object, divided by 9000) to the record's distance counter at +0x52. */ void addCarRecordDistance(void *car)
{
  s32 slot;
  s32 distanceStep;
  void *recordEntry;

  slot = *(*((s32 **) (((char *) car) + 0x48)));
  if (slot < 4)
  {
    distanceStep = (*((s32 *) (((char *) (*((void **) (((char *) car) + 0x88)))) + 0x84))) / 9000;
    recordEntry = gRecords + ((*((u8 *) (((char *) (gRecords + slot)) + 0x32))) * 0x28);
    *((u16 *) (((char *) recordEntry) + 0x52)) += distanceStep;
  }
}
