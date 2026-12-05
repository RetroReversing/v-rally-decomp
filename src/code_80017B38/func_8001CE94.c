#include "common.h"

extern s32 gShadeMode;
extern s32 gGameState;
extern s32 stream_state;

/* Fills the three shade words in the shade table from obj. In shade mode 2, when the
 * stream's current entry has the same mode value, all three use the fixed value 0x82. */
/* Fills the three shade words in the shade table from obj; in shade mode 2, when the stream's current entry has the same mode, all three use the fixed value 0x82. */ void fillObjShadeWords(void *obj)
{
  register s32 shade;
  if ((gShadeMode == 2) && (((shade = (*((u16 *) (((char *) (*((void **) (((char *) (&stream_state)) + 0x32F2)))) + 0xE)))) == gShadeMode)))
  {
    shade = 0x82;
    *((s16 *) (((char *) (&gGameState)) + 0x6BE6)) = shade;
    *((s16 *) (((char *) (&gGameState)) + 0x6BE8)) = shade;
  }
  else
  {
    *((s16 *) (((char *) (&gGameState)) + 0x6BE6)) = (s16) (*((s32 *) (((char *) obj) + 0x90)));
    *((s16 *) (((char *) (&gGameState)) + 0x6BE8)) = (s16) (*((s32 *) (0xDC + ((char *) obj))));
    shade = *((s32 *) (((char *) obj) + 0x128));
  }
  *((s16 *) (((char *) (&gGameState)) + 0x6BEA)) = (s16) shade;
}
