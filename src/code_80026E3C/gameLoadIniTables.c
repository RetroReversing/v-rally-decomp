#include "common.h"

extern char D_800A4C94[];
extern char D_800A4CA0[];
extern char D_800A4CAC[];
extern char stream_state[];
extern int D_800C355C;
s32 text_load_and_parse();
s32 stream_reset_state_bytes();
void *poolAlloc();
s32 memset();

/* Resets the stream state block, then allocates and zeroes one buffer of
 * 0x2C4 bytes per entry for the ten entries that have a nonzero count. */
/* Resets the stream state block, loads the GAME.INI tables, then allocates and zeroes one buffer of 0x2C4 bytes per entry for the ten entries that have a nonzero count. */ void gameLoadIniTables(void)
{
  u32 entryIdx;
  char *slotBase;
  slotBase = stream_state + 0x10332;
  memset(slotBase, 0, 0x7C);
  text_load_and_parse(D_800A4C94, D_800A4CA0);
  for (entryIdx = 0; entryIdx < 10; entryIdx++)
  {
    if ((*((u16 *) ((slotBase + 0x3E) + (entryIdx * 2)))) != 0)
    {
      *((void **) ((slotBase + 0x54) + (entryIdx * 4))) = poolAlloc(1, (*((u16 *) ((slotBase + 0x3E) + (entryIdx * 2)))) * 0x2C4);
      memset(*((void **) ((slotBase + 0x54) + (entryIdx * 4))), 0, (*((u16 *) ((slotBase + 0x3E) + (entryIdx * 2)))) * 0x2C4);
    }
  }

  text_load_and_parse(D_800A4C94, D_800A4CAC);
  D_800C355C = 0;
  stream_reset_state_bytes();
}
