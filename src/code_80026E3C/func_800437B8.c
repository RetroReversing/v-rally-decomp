#include "common.h"

s32 getCounterValue(void *);
s32 named_entry_set_value(void **, u8 *, s32);
s32 ai_drive_compute(void *, void *);
s32 race_reset(void);
s32 input_clear_flags(s32, s32);
extern s32 sDirectKey;
extern void *D_800AE44C;
extern s32 gGameState;
extern s32 gOrderState;
extern void *gRecords;
extern void **gCarList;
extern s32 gRaceState;

/* Per-car AI tick. Runs the driver into ctrl unless the car already has flag 0x80 set, clamps
   the ctrl byte at +4, and sets flag 0x80. When the race stage says the race is over for
   every car, it resets the race state. */
/* Per-car AI tick: runs the driver into ctrl unless the car already has flag 0x80, clamps ctrl's byte at +4, sets flag 0x80, and resets the race when every car is done. */ void aiCarUpdate(void *car, void *ctrl)
{
  s32 finishedBit;
  s32 flags;
  s32 lane;
  s32 expectedCount;
  s32 extraCount;
  s32 hit = 0;
  u16 raceStage;
  s32 remaining;
  void *cfg;
  void *node;
  void *records;
  void *cur;
  if (!((*((s32 *) (((char *) car) + 0x14))) & 0x80))
  {
    if ((*(*((s32 **) (((char *) car) + 0x48)))) < 4)
    {
      node = *(*((void ***) (((char *) (&gOrderState)) + 0x72FC)));
      if (node != NULL)
      {
        loop_3:
        if ((*((s32 *) (((char *) node) + 0x24))) != car)
        {
          node = *((void **) (((char *) node) + 4));
          if (node != NULL)
          {
            goto loop_3;
          }
        }

      }
      named_entry_set_value((void **)(node + 0x28), (u8 *)(&sDirectKey), 2);
      *((s32 *) (((char *) (*((void **) (((char *) car) + 0x50)))) + 4)) = 1;
      cfg = *((void **) (((char *) car) + 0x50));
      if ((*((s32 *) (((char *) cfg) + 0))) < 2)
      {
        *((s32 *) (((char *) cfg) + 0)) = 2;
      }
    }
  }
  ai_drive_compute(car, ctrl);
  if (((u8) (*((u8 *) (((char *) ctrl) + 4)))) >= 0x81U)
  {
    *((u8 *) (((char *) ctrl) + 4)) = 0x80U;
  }
  *((s32 *) (((char *) car) + 0x14)) = (s32) ((*((s32 *) (((char *) car) + 0x14))) | 0x80);
  if ((*(*((s32 **) (((char *) car) + 0x48)))) < 4)
  {
    records = gRecords;
    raceStage = *((u16 *) (((char *) records) + 0x1E));
    if (((raceStage == 0) | (raceStage == 5)) != 0)
    {
      cur = *gCarList;
      remaining = 1;
      if (cur != NULL)
      {
        do
        {
          if ((*(*((s32 **) (((char *) cur) + 0x48)))) < 4)
          {
            remaining &= -(((*((s32 *) (((char *) cur) + 0x14))) & 0x80) != 0);
          }
          cur = *((void **) (((char *) cur) + 4));
        }
        while (cur != NULL);
      }
      if (remaining != 0)
      {
        goto block_34;
      }
    }
    else
    {
      cur = *gCarList;
      remaining = *((u16 *) (((char *) records) + 0xE));
      extraCount = 0;
      if (cur != NULL)
      {
        do
        {
          if ((*(*((s32 **) (((char *) cur) + 0x48)))) < 4)
          {
            lane = getCounterValue(cur);
            flags = *((s32 *) (((char *) cur) + 0x14));
            finishedBit = flags & 0x100;
            remaining -= finishedBit != 0;
            if ((((finishedBit == 0) && (((u32) (lane + 5)) < 0xBU)) && ((*((s32 *) (((char *) (*((void **) (((char *) cur) + 0x6C)))) + 0x10))) == 0)) && (flags & 0x200))
            {
              extraCount += 1;
              remaining -= 1;
            }
          }
          cur = *((void **) (((char *) cur) + 4));
        }
        while (cur != NULL);
      }
      if (remaining == 0)
      {
        if ((*(*((s32 **) (((char *) car) + 0x48)))) < 4)
        {
          D_800AE44C = (void *) ((*((void **) (((char *) (&gGameState)) + 0x706C))) + 1);
        }
        node = *((void **) (((char *) (&gGameState)) + 0x706C));
        expectedCount = (*((u16 *) (((char *) gRecords) + 0xE))) * 0x64;
        if ((node == expectedCount) || (node == (expectedCount + 1)))
        {
          hit = 1;
        }
        if (((hit & 0xFF) != 0) && (extraCount != (*((u16 *) (((char *) gRecords) + 0xE)))))
        {
          block_34:
          gRaceState = 0;
          race_reset();

          input_clear_flags(0, 0x1000);
          input_clear_flags(0, 0x8000);
        }
      }
    }
  }
}
