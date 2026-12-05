#include "common.h"

#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define P(p,o) (*(void **)((u8 *)(p)+(o)))
#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define SH(p,o) (*(s16 *)((u8 *)(p)+(o)))
void streamAddTexturePack(void *);
void stream_free_all_blocks(void);
void *selectGetEntry(u32);
void *textObjGet(u32);
void selectSetupEntry(s32, s32);
void loadMenuSlotTextures(void);
void clearSelectSlots(void);
void refreshHeapStatus(void);
s32 heapFreeBlock(void *);
s32 resolvePath(u8 *);
void recordSetByte9(void *, s32, s8);
extern u8 *gSelectState;
extern u8 gMenuSpritePath[];
extern u8 gGrillePlatPath[];
extern u8 *gLeague;

typedef struct 
{
  u8 pad0[0x32];
  u8 idx[0x16];
  struct 
  {
    u8 pad[6];
    u8 b6;
    u8 b7;
    u8 pad2[0x20];
  } e[4];
} RS;
extern u8 *gRecords;
extern u8 *D_800D0658;
static inline s16 normalize_field(s32 x) { x=(u32)x<<16; x=(s32)x>>16; return x; }

/* Rebuilds the per-slot entry lists for the four slots of the current car: drops entries
   whose flag bit 8 is set (unlinking them and releasing the node), renumbers the rest,
   refreshes the slot counters, and updates the HUD object's state. */
void rebuildCarEntryLists(void)
{
  u8 *carTable;
  u8 *leagueEntry;
  u8 *slotCounts;
  u8 *slotIdxs;
  u8 *league;
  u8 *selState;
  u8 *node;
  u8 *prev;
  u8 *list;
  u8 *idxPtr;
  u8 *cntPtr;
  u16 yOff;
  s8 slotNo;
  s8 entryNo;
  s32 count;
  u8 carIdx;
  stream_free_all_blocks();
  clearSelectSlots();
  loadMenuSlotTextures();
  slotNo = 0;
  B(gSelectState, 0x22B) = B(gSelectState, 0x228);
  carIdx = ((RS *) gRecords)->e[((RS *) gRecords)->idx[(s8) B(gSelectState, 0x228)]].b7;
  B(gSelectState, 0x237) = carIdx;
  league = gLeague;
  leagueEntry = P(league, 0x10) + (SH(league, 2) * 0x14);
  B(gSelectState, 0x238) = H(D_800D0658 + (carIdx * 0x2C4), 0x14);
  selState = gSelectState;
  slotCounts = selState + 0x23D;
  carTable = D_800D0658;
  slotIdxs = selState + 0x241;
  B(selState, 0x23D) = 4;
  B(selState, 0x23E) = 8;
  B(selState, 0x23F) = 4;
  B(selState, 0x240) = 4;
  B(selState, 0x241) = 0;
  B(selState, 0x242) = 4;
  B(selState, 0x243) = 0xC;
  B(selState, 0x244) = 0x10;
  do
  {
    list = selectGetEntry(slotNo);
    node = P(list, 0x28);
    entryNo = 0;
    count = slotCounts[slotNo];
    yOff = H(node, 8);
    prev = 0;
    if (count > 0)
    {
      idxPtr = slotIdxs + slotNo;
      cntPtr = slotCounts + slotNo;
      do
      {
        B(node, 0x22) = (*idxPtr) + entryNo;
        if (H(carTable + ((((s8) (*idxPtr)) + entryNo) * 0x2C4), 0x10) & 8)
        {
          if (prev == 0)
          {
            prev = node;
            node = P(node, 0);
            P(list, 0x28) = node;
            heapFreeBlock(prev);
            prev = 0;
          }
          else
          {
            P(prev, 0) = P(node, 0);
            heapFreeBlock(node);
            node = P(prev, 0);
          }
          do
          {
            *cntPtr -= 1;
            B(list, 0x4C) -= 1;
          }
          while (0);
        }
        else
        {
          H(node, 8) = normalize_field(yOff);
          yOff += 0x14;
          prev = node;
          node = P(node, 0);
        }
        entryNo++;
      }
      while (entryNo < count);
    }
    if (slotCounts[slotNo] == 0)
    {
      B(selectGetEntry(slotNo), 0x41) = 0;
      recordSetByte9(gLeague, (B(P(gLeague, 0x10) + (SH(gLeague, 2) * 0x14), 0xD) + slotNo) & 0xFFFF, 0);
      if (B(gSelectState, 0x238) == slotNo)
      {
        {
          u8 *rs = gRecords;
          rs += (rs + ((s8) B(gSelectState, 0x228)))[0x32] * 40;
          H(rs, 0x4E) = 4;
        }
        B(gSelectState, 0x238) = H(D_800D0658, 0xB24);
      }
    }
    selectSetupEntry(B(leagueEntry, 0xD) + slotNo, slotCounts[slotNo]);
    slotNo++;
  }
  while (slotNo < 4);
  {
    u8 *a2 = P(gLeague, 0x10);
    s32 m2 = B(gSelectState, 0x238);
    B(a2 + (SH(gLeague, 2) * 0x14), 0xE) = B(a2 + (SH(gLeague, 2) * 0x14), 0xD) + m2;
    refreshHeapStatus();
  }
  B(gSelectState, 0x2BD) = 1;
  resolvePath(gMenuSpritePath);
  streamAddTexturePack(gGrillePlatPath);
  node = textObjGet(0x38);
  H(node, 4) = ((*((s8 *) (gSelectState + 0x228))) == 0) ? (3) : (0x98);
}
