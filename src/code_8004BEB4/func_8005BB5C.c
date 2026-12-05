#include "common.h"

extern char D_800A5344[];
extern char D_800A5354[];
extern u8 *gSelectState;
extern char stream_state[];
void appendString(u8 *, u8 *);
s32 getTexturePack(u8 *, s32);
void resolvePath(u8 *);

/* Fills the four selection slots: for each slot, reads the 5-character name of the
 * matching entry in the record table, formats it with D_800A5354, and stores the
 * result in gSelectState. */
/* Fills the four selection slots: for each slot, reads the 5-character name of the matching entry in the record table, formats it with D_800A5354, and stores the texture pack id in gSelectState. */ void loadMenuSlotTextures(void)
{
  u8 nameBuf[16];
  u8 *name;
  u8 *recEntry;
  u8 *recName;
  u8 *selState;
  u8 ch;
  u8 slot;
  resolvePath(D_800A5344);
  slot = 0;
  name = nameBuf;
  do
  {
    recEntry = *((u8 **) (stream_state + 0x32F2));
    recEntry = recEntry + ((recEntry + slot)[0x32] * 0x28);
    recName = (*((u8 **) (stream_state + 0x103AA))) + ((*((u16 *) (recEntry + 0x4E))) * 0x2C4);
    for (ch = 0; ch < 5; ch++)
    {
      name[ch] = recName[ch];
    }

    name[ch] = 0;
    appendString(name, D_800A5354);
    *((s32 *) (((selState = gSelectState) + (slot * 4)) + 0x184)) = getTexturePack(name, 0);
    slot++;
  }
  while (slot < 4);
}
