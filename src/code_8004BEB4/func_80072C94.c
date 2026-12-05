#include "common.h"

/* Resets the two slot tables (gCarEntryTable = active, gSlotTable = source) and
 * copies the source slot for slotIdx into the active table when the mode asks
 * for it. Then clears the object's flags and hands the object to the scheduler. */
void raceResetObjSlot(void *obj, u8 slotIdx)
{
  extern s32 obj_reset_records(s32);
  extern s32 activateStreamEntry(void);
  extern s32 updateStreamPlayFlags(void *);
  extern s32 list_for_each(s32, void *, ...);
  extern s32 nodeListForEach(s32, void *, s32);
  extern s32 memcpy(s32, s32, s32);
  extern void *gCarEntryTable;
  extern void *gSlotTable;
  extern void *gRecords;
  extern s32 gSlotSampleA;
  extern s32 gSlotSampleB;
  extern s32 gSlotSampleC;
  extern s32 D_8009CE98;
  extern s32 D_8009CE9C;
  extern s32 D_8009CEA0;
  extern s32 gOrderState;
  extern s32 stream_state;
  extern void objSetStateFromMode(void);
  extern void setObjDirectValue(void);
  u8 i;
  u16 mode;
  u16 count;
  s32 *table = gCarEntryTable;
  s32 *mgr;
  s32 *a;
  s32 *b;
  s32 len;
  *((s8 *) (((char *) table) + 0x114)) = 0;
  mgr = gSlotTable;
  *((s8 *) (((char *) mgr) + 0x114)) = 0;
  mode = *((u16 *) (((char *) gRecords) + 0x1E));
  if (!mode)
  {
    if ((*((u16 *) (((char *) gRecords) + 0x1A))) == 1)
    {
      i = (u8) slotIdx;
      a = (s32 *) (((char *) table) + (i * 0x44));
      b = (s32 *) (((char *) mgr) + (i * 0x44));
      *((u16 *) (((char *) a) + 0xC)) = 0;
      len = *((u16 *) (((char *) b) + 0xE));
      *((u16 *) (((char *) a) + 0xA)) = 4;
      *((u16 *) (((char *) a) + 0xE)) = len;
      memcpy(a[0], b[0], ((*((s32 *) (((char *) b) + 0x10))) + 3) & (-4));
      memcpy(a[1], b[1], ((*((s32 *) (((char *) b) + 0x14))) + 3) & (-4));
      {
        struct Copy40
        {
          s32 w[10];
        };
        *((struct Copy40 *) (((char *) a) + 0x1C)) = *((struct Copy40 *) (((char *) b) + 0x1C));
      }
      len = *((s32 *) (((char *) b) + 0x18));
      if (len)
      {
        *(*((s32 **) (((char *) obj) + 0x88))) = len;
        *((s32 *) (((char *) a) + 0x18)) = *((s32 *) (((char *) b) + 0x18));
      }
      *((u16 *) (((char *) a) + 8)) = ((*((u16 *) (((char *) a) + 8))) & 0xFBFF) | 0xA00;
      *((u16 *) (((char *) b) + 0xC)) = 0;
      *((u16 *) (((char *) b) + 0xA)) = 3;
      if (((*((u32 *) (((char *) obj) + 0x14))) & 0x4000) && ((*((u16 *) (((char *) gRecords) + 0xE))) == 2))
      {
        i = *(((u8 *) (*((void **) (((char *) obj) + 0x48)))) + 3);
        if (i)
        {
          u32 len = i * 12;
          gSlotSampleA = *((s32 *) (((char *) (&gSlotSampleA)) + len));
          gSlotSampleB = *((s32 *) (((char *) (&gSlotSampleB)) + len));
          gSlotSampleC = *((s32 *) (((char *) (&gSlotSampleC)) + len));
        }
        else
        {
          D_8009CE98 = gSlotSampleA;
          D_8009CE9C = gSlotSampleB;
          D_8009CEA0 = gSlotSampleC;
        }
      }
    }
    else
    {
      count = *((u16 *) (((char *) table) + 0x110));
      {
        for (i = 0; i < (*((u16 *) (((char *) table) + 0x110))); i++)
        {
          a = (s32 *) (((char *) table) + (i * 0x44));
          *((u16 *) (((char *) a) + 0xA)) = 4;
          if (1)
          {
            *((u16 *) (((char *) a) + 0xC)) = 0;
            *((u16 *) (((char *) a) + 8)) = ((*((u16 *) (((char *) a) + 8))) & 0xFBFF) | 0x200;
          }
        }

      }
    }
  }
  else
  {
    count = *((u16 *) (((char *) table) + 0x110));
    for (i = 0; i < (*((u16 *) (((char *) table) + 0x110))); i++)
    {
      a = (s32 *) (((char *) table) + (i * 0x44));
      *((u16 *) (((char *) a) + 0xA)) = 4;
      *((u16 *) (((char *) a) + 0xC)) = 0;
      *((u16 *) (((char *) a) + 8)) = ((*((u16 *) (((char *) a) + 8))) & 0xFBFF) | 0x200;
    }

  }
  list_for_each(*((s32 *) (((char *) (&gOrderState)) + 0x73F0)), objSetStateFromMode);
  {
    u32 x = *((u32 *) (((char *) obj) + 0x14));
    x &= ~0x20;
    x &= ~0x40;
    x &= ~0x80;
    x &= ~0x100;
    x &= ~0x200;
    *((u32 *) (((char *) obj) + 0x14)) = x;
  }
  obj_reset_records(*(*((s32 **) (((char *) obj) + 0x38))));
  *((u32 *) (((char *) obj) + 0x14)) &= ~0x10;
  { s32 *obj2 = *((s32 **) (((char *) obj) + 0x6C));
  *((s32 *) (((char *) obj2) + 0x34)) = 0;
  updateStreamPlayFlags(obj2); }
  activateStreamEntry();
  nodeListForEach(*((s32 *) (((char *) (&gOrderState)) + 0x72FC)), setObjDirectValue, 3);
  i = (u8) slotIdx;
  a = (s32 *) (((char *) table) + (i * 0x44));
  if ((*((u16 *) (((char *) a) + 0xE))) < 0x65)
  {
    *((s32 *) (((char *) (*((void **) (((char *) obj) + 0x48)))) + 0x20)) = 4;
  }
}
