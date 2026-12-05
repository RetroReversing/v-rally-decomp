#include "common.h"

#define PTR_AT(p,o) (*(u8 **)((u8 *)(p)+(o)))
#define W32_AT(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define H16_AT(p,o) (*(u16 *)((u8 *)(p)+(o)))
extern u8 gOrderState[];
extern u8 stream_state[];
typedef struct 
{
  u8 pad[0x44];
} Ent;
void objLoadSlotTables(void *, s32);
void init_car_from_record(void *, void *);
void func_800234E0(void);
/* Re-seeds the node list of one race-state slot (the 0x73F0 node table) from the
   entry array, flagging each entry as dirty. State 7 also clears the per-node
   status bits; the other states only update the entries they own. */
void raceReseedNodes(Ent *entries)
{
  long long new_var;
  u8 *node = 0;
  u8 *entry;
  u8 *rec = PTR_AT(stream_state, 0x32F2);
  u16 state = H16_AT(rec, 0x1E);
  u8 slot = ((u8 *) entries)[0x114];
  u8 i;
  if (state != 7)
  {
    if (state == 0)
    {
      s32 layout = H16_AT(rec, 0x1A);
      if (layout == 1)
      {
        Ent *slotEnt = &entries[slot];
        if (H16_AT(slotEnt, 8) & 0x800)
        {
          if (slot == 0)
          {
            node = PTR_AT(PTR_AT(gOrderState, 0x73F0), 0);
          }
          else
            if (slot == layout)
          {
            node = PTR_AT(PTR_AT(gOrderState, 0x73F0), 4);
            node = PTR_AT(node, 0);
          }
          entry = (u8 *) (&entries[slot]);
          objLoadSlotTables(node, W32_AT(entry, 0));
          init_car_from_record(node, entry + 0x1C);
          W32_AT(PTR_AT(node, 0x88), 0) = W32_AT(entry, 0x18);
          if (W32_AT(PTR_AT(node, 0x48), 0) != 7)
          {
            *((u8 *) (stream_state + 0x80BE)) = 1;
          }
          H16_AT(entry, 8) = (H16_AT(entry, 8) | 0x400) & 0xFDFF;
          node = PTR_AT(node, 4);
          W32_AT(PTR_AT(node, 0x5C), 0x6C) = 0;
          W32_AT(PTR_AT(node, 0x30), 0x6C) = 0;
          return;
        }
        if (slot == 0)
        {
          node = PTR_AT(PTR_AT(gOrderState, 0x73F0), 0);
          node = PTR_AT(node, 4);
        }
        else
          if (slot == layout)
        {
          node = PTR_AT(PTR_AT(gOrderState, 0x73F0), 4);
        }
        entry = (u8 *) (&entries[slot]);
        objLoadSlotTables(node, W32_AT(entry, 0));
        init_car_from_record(node, entry + 0x1C);
        W32_AT(PTR_AT(node, 0x88), 0) = W32_AT(entry, 0x18);
        W32_AT(node, 0x14) &= ~0x10;
        H16_AT(entry, 8) |= 0x400;
        W32_AT(PTR_AT(node, 0x5C), 0x6C) = 1;
        W32_AT(PTR_AT(node, 0x30), 0x6C) = 1;
      }
      else
        if (slot == 0)
      {
        node = PTR_AT(PTR_AT(gOrderState, 0x73F0), 0);
        for (i = 0; i < H16_AT(entries, 0x110); i++)
        {
          entry = (u8 *) (&entries[i]);
          objLoadSlotTables(node, W32_AT(entry, 0));
          init_car_from_record(node, entry + 0x1C);
          H16_AT(entry, 8) = (H16_AT(entry, 8) | 0x400) & 0xFDFF;
          node = PTR_AT(node, 4);
        }

      }
    }
    else
      if (slot == 0)
    {
      node = PTR_AT(PTR_AT(gOrderState, 0x73F0), 0);
      i = 0;
      do
      {
        entry = (u8 *) (&entries[i]);
        objLoadSlotTables(node, W32_AT(entry, 0));
        init_car_from_record(node, entry + 0x1C);
        i++;
        H16_AT(entry, 0xA) = 4;
        H16_AT(entry, 0xC) = 0;
        H16_AT(entry, 8) = (H16_AT(entry, 8) | 0x400) & 0xFDFF;
        node = PTR_AT(node, 4);
      }
      while (i < 4U);
    }
  }
  else
  {
    if (slot == 0)
    {
      node = PTR_AT(PTR_AT(gOrderState, 0x73F0), 0);
      for (i = 0; i < H16_AT(entries, 0x110); i++)
      {
        entry = (u8 *) (&entries[i]);
        objLoadSlotTables(node, W32_AT(entry, 0));
        init_car_from_record(node, entry + 0x1C);
        H16_AT(entry, 0xA) = 4;
        H16_AT(entry, 0xC) = 0;
        H16_AT(entry, 8) = (H16_AT(entry, 8) | 0x400) & 0xFDFF;
        W32_AT(node, 0x14) &= ~0x20;
        W32_AT(node, 0x14) &= ~0x40;
        W32_AT(node, 0x14) &= ~0x80;
        W32_AT(node, 0x14) &= ~0x100;
        W32_AT(node, 0x14) &= ~0x200;
        state = 0x10;
        W32_AT(node, 0x14) &= ~state;
        W32_AT(PTR_AT(node, 0x6C), 0x34) = 0;
        node = PTR_AT(node, 4);
      }

    }
    func_800234E0();
  }
}
