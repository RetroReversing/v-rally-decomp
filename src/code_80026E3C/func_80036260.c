#include "common.h"

u64 osGetTime(void);
s32 rand_next15(void);
s32 rand_seed(s32);
extern u8 stream_state[];

/* Fills a table of random placement records, one 20-byte record per entry, with its
 * count taken from the table header at stream_state. Each record gets one of three size
 * classes (the bounds bytes at +1..+6), three random s16 positions (at +0, +2, +4) and a
 * random byte at +12. The random generator is seeded from the current time first. */
/* Fills numRecords 20-byte placement records (count from the table header in stream_state) with a random size class, three random s16 positions and a random byte; seeds the RNG from the current time first. */ void fillRandomPlacements(s16 *out)
{
  s32 rndX;
  s32 rndY;
  s32 rndZ;
  s32 temp_s3;
  s32 temp_v1;
  s32 sizeA = 0;
  s32 sizeB = 0;
  s32 numRecords;
  s32 hasMore;
  s32 rndByte;
  s8 *var_s0;
  s8 sizeLo;
  numRecords = *((s32 *) ((*((void **) (stream_state + 0x7E6E))) + 8));
  rand_seed((s32) osGetTime());
  if (!(numRecords--))
  {
    return;
  }
  ;
  do
  {
    ;
    switch (rand_next15() % 3)
    {
      case 0:
        sizeA = 0x50;
        sizeB = 0x8c;
        break;

      case 1:
        sizeA = 0x28;
        sizeB = 0x64;
        break;

      case 2:
        sizeA = 0x80;
        sizeB = 0xb4;
        break;

      case 3:
        sizeA = 0x64;
        sizeB = 0x82;
        break;

      default:
        break;

    }

    sizeLo = sizeA - 5;
    (((s8 *) out) + 12)[4] = sizeLo;
    (((s8 *) out) + 12)[5] = sizeLo;
    (((s8 *) out) + 12)[6] = sizeA + 5;
    (((s8 *) out) + 12)[1] = sizeB - 5;
    (((s8 *) out) + 12)[2] = sizeB - 5;
    (((s8 *) out) + 12)[3] = sizeB + 10;
    rndX = rand_next15();
    *out = rndX % 8191;
    rndY = rand_next15();
    *((s16 *) ((((s8 *) out) + 12) - 10)) = rndY % 2047;
    rndZ = rand_next15();
    *((s16 *) ((((s8 *) out) + 12) - 8)) = rndZ % 8191;
    rndByte = rand_next15();
    hasMore = numRecords--;
    (((s8 *) out) + 12)[0] = (rndByte % 50) + 20;
    var_s0 += 20;
    out += 10;
  }
  while (hasMore);
}
