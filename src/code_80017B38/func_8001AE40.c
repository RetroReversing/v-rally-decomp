#include "common.h"

extern char gOrderState[];
extern char *D_800C3518;
extern char D_15DB10[];
extern char D_BB9470[];
extern s32 D_8009CE70;
extern s32 D_8009CE74;
extern s32 D_8009D4E8;
extern s32 gRebaseWordBase;

void mesh_build_slot_data(char *entry);
void poolObjSetupRegions(char *obj);
void assignRenderSlots(s32 arg);
void trackEmitPathPoints(s32 arg);
void heap_free_stub(s32 ptr);
void resetAndBuildEntryTable(char *base, s32 size, s32 flag);

/* Takes a snapshot of the list: for each 0x3C-byte entry, sets flag bit 2 while the
   entry is processed, then restores the original flags. Then records the frame
   statistics from the current frame header and runs the per-frame update and
   sound/cleanup calls. */
void entryListFrameUpdate(char *entryList)
{
  s32 pad[2];
  char *entry;
  s32 index;
  s32 *flags;
  s32 savedFlags;
  s32 frameTime;
  s32 count;
  entry = *((char **) entryList);
  index = 0;
  count = *((u16 *) (entryList + 4));
  if (count > 0)
  {
    flags = (s32 *) (entry + 0x10);
    do
    {
      savedFlags = *flags;
      if (savedFlags & 1)
      {
        *flags = savedFlags | 2;
      }
      mesh_build_slot_data(entry);
      *flags = savedFlags;
      flags = (s32 *) (((char *) flags) + 0x3C);
      index += 1;
      entry += 0x3C;
    }
    while (index < (*((u16 *) (entryList + 4))));
  }
  frameTime = *((u16 *) ((*((char **) (gOrderState + 0x72F4))) + 0x7A));
  D_8009CE70 = ((*((s32 *) ((*((char **) (gOrderState + 0x72F4))) + 0x14))) - (*((s32 *) ((*((char **) (gOrderState + 0x72F4))) + 0x10)))) >> 3;
  D_8009CE74 = frameTime;
  poolObjSetupRegions(*((char **) (gOrderState + 0x72F4)));
  assignRenderSlots(*((s32 *) (D_800C3518 + 0x24)));
  trackEmitPathPoints(*((s32 *) (D_800C3518 + 0x24)));
  heap_free_stub(gRebaseWordBase);
  heap_free_stub(D_8009D4E8);
  index = D_BB9470 - D_15DB10;
  resetAndBuildEntryTable(D_15DB10, index, 1);
}
