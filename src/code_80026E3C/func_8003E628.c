#include "common.h"

s32 hud_spawn_sprite_group();
extern char stream_state[];

/* For each entry in the stream state's active list (count at +0xE, entries from +1), when the entry's
 * state byte at +0x1E is not 7 and the entry's group record has flag 2 set, spawns a sprite group for it. */
/* For each entry in the stream state's active list, when the entry's state is not 7 and its group record has flag 2 set, spawns a sprite group for it. */ void streamSpawnFlaggedSprites(s32 arg0, s32 arg1)
{
  char *entryRec;
  s32 entryIdx;
  s32 n;
  u16 activeCount;
  if ((*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x1E))) != 7)
  {
    activeCount = *((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0xE));
    n = 1;
    if (activeCount != 0)
    {
      do
      {
        entryIdx = n & 0xFFFF;
        entryRec = (char *) ((*((void **) (stream_state + 0x32F2))) + ((*((u8 *) (((char *) ((*((void **) (stream_state + 0x32F2))) + entryIdx)) + 0x31))) * 0x28));
        if ((*((u8 *) (entryRec + 0x48))) & 2)
        {
          hud_spawn_sprite_group(arg0, arg1, entryIdx);
        }
        n += 1;
      }
      while (activeCount >= ((u32) (n & 0xFFFF)));
    }
  }
}
