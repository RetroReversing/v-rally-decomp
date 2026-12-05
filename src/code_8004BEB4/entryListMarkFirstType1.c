#include "common.h"

/* Scans the owner's entry list (count at +0x50, entries at +0x68). Each 8-byte entry holds a
 * group pointer and an item index at +4. The group's items start at +0x1C, with a stride of
 * (size + 8). Retypes the first type-1 item found to type 6, then stops. */
void entryListMarkFirstType1(void *owner)
{
  u16 itemIdx;
  u16 entryIdx;
  int done;
  u16 found;
  u8 *entryList;
  u8 *groupItem;
  u8 *entry;
  u8 *entryGroup;
  u32 entryCount;
  entryCount = *((u32 *) (((u8 *) owner) + 0x50));
  if (entryCount != 0)
  {
    found = (entryIdx = 0);
    entryList = *((u8 **) (((u8 *) owner) + 0x68));
    done = (*((u32 *) (((u8 *) owner) + 0x50))) == 0;
    if (done)
    {
      return;
    }
    do
    {
      entry = (u8 *)(((entryIdx & 0xffff) * 8) + (s32)entryList);
      if ((*((s16 *) (entry + 4))) == 0)
      {
        entryGroup = *((u8 **) entry);
        itemIdx = 0;
        groupItem = entryGroup + 0x1c;
        if ((((u32) (*((s16 *) (entry + 4)))) < (*((u16 *) (entryGroup + 0x18)))) && (!found))
        {
          do
          {
            if ((*((u16 *) groupItem)) == 1)
            {
              found = 1;
              *((u16 *) groupItem) = 6;
            }
            itemIdx++;
            groupItem += (*((s32 *) (groupItem + 4))) + 8;
          }
          while ((((u32) (itemIdx & 0xffff)) < (*((u16 *) (entryGroup + 0x18)))) && (!found));
        }
      }
      entryIdx++;
    }
    while ((((u32) (entryIdx & 0xffff)) < (*((u32 *) (((u8 *) owner) + 0x50)))) && (!found));
  }
}
