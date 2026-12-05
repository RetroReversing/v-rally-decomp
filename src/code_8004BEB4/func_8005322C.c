#include "common.h"

#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define M gRecords
extern u8 gOrderState[];
extern u8 stream_state[];
extern u8 *gRoomTable[];
void addChampionshipPoints(void);
void update_record_entries(void);
void buildRaceResultsTable(void);
extern u8 *gRecords;
/* Advances the record's frame counter at +0x22 and, when it reaches the entry's stored
   target at +0x14, marks the entry done, runs the refresh steps and resets the state. */
void advanceRaceRecordCounter(void)
{
  u8 *rec;
  u8 *doneFlags;
  u8 *entry;
  u8 **slotPtr;
  u16 slotIdx;
  u8 *rec2;
  u8 *orderTbl;
  u8 *entryCopy;
  u16 entryIdx;
  u16 frameCounter;
  s32 flagOff;
  rec = M;
  frameCounter = H(rec, 0x22);
  doneFlags = gOrderState + 0x7db0;
  slotIdx = H(rec, 0x1e);
  slotPtr = &gRoomTable[slotIdx];
  entryIdx = H(rec, 0x20);
  frameCounter++;
  flagOff = entryIdx * 2;
  H(rec, 0x22) = frameCounter;
  entry = (*slotPtr) + (entryIdx * 0x2c4);
  if (frameCounter == H(entry, 0x14))
  {
    *((s16 *) ((doneFlags + flagOff) + 0x10)) = 1;
    entryCopy = entry;
    H(entry, 0x10) |= 2;
    addChampionshipPoints();
    update_record_entries();
    buildRaceResultsTable();
    rec = M;
    rec2 = rec;
    stream_state[0x7f4f] = 5;
    stream_state[0x7f51] = H(rec2, 0xe);
    stream_state[0x7f50] = H(rec2, 0x20);
    entryIdx = H(rec2, 0x20);
    H(rec2, 0x1e) = 8;
    do
    {
      if (entryIdx < 8)
      {
        H(rec2, 0x22) = entryIdx;
      }
      else
      {
        switch (entryIdx)
        {
          case 8:
            H(rec2, 0x22) = 0;
            break;

          case 9:
            H(rec2, 0x22) = 3;
            break;

          case 10:
            H(rec2, 0x22) = 5;
            break;

          case 11:
            H(rec2, 0x22) = 6;
            break;

        }

      }
    }
    while (0);
    orderTbl = gOrderState + 0x8030;
    rec2 = orderTbl;
    *(s32 *)rec2 = 6;
    H(M, 0x20) = 0;
  }
}
