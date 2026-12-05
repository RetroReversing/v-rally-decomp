#include "common.h"

/* Derives two complementary 0..50 values from the s16 at +6 of the record at arg0->+0x78:
 * level = min(value / 40, 50); the record gets 50 - level at +0x14 and +0x17, and
 * 50 + level at +0x16. */
/* Derives two complementary 0..50 levels from the s16 at record+6 (rawValue / 40, capped at 50) and writes them into the record that car+0x78 points to. */ void updateCarRecordLevels(void *car)
{
  s32 level;
  s32 rawValue;
  s8 inverse;
  void *record;

  record = *((void **) (((char *) car) + 0x78));
  rawValue = *((s16 *) (((char *) record) + 6));
  level = rawValue / 40;
  if (level >= 0x33)
  {
    level = 0x32;
  }
  inverse = 0x32 - level;
  *((s8 *) (((char *) record) + 0x14)) = inverse;
  *((s8 *) (((char *) (*((void **) (((char *) car) + 0x78)))) + 0x17)) = inverse;
  *((s8 *) (((char *) (*((void **) (((char *) car) + 0x78)))) + 0x16)) = (s8) (level + 0x32);
}
