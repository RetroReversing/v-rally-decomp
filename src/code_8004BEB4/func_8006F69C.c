#include "common.h"

s32 stream_header_is_valid();
s32 resetRaceStream();
s32 crc32_compute();
s32 pakBeginTransfer();
s32 waitSaveTaskReply();
s32 pakReadBlock();
extern s32 gRaceFlags;
extern char gOrderState[];
extern char stream_state[];

/* Loads the save index from the controller pak when gRaceFlags bit 0x8000 is clear: reads its 64 eight-byte
 * entries from gOrderState+0x5A38 into stream_state+0x6E22, then checks the index checksum (over 0x1FC bytes)
 * against the stored value. On a mismatch it runs the recovery steps. Returns the last block read's result. */
/* Loads the save index from the controller pak unless the race stream is already active, then checks its checksum; on a mismatch it resets the race stream when the stream header check passes. */ /* Loads the save index from the controller pak unless the race stream is already active, verifies its checksum, and resets the race stream if the header is bad. */ s32 loadSaveIndexFromPak(void)
{
  s32 result;
  s32 headerInvalid;
  s32 i;
  s32 raceFlags;
  void *indexEntries;
  raceFlags = gRaceFlags & 0x8000;
  if (raceFlags == 0)
  {
    indexEntries = stream_state + 0x6E22;
    i = 0;
    pakBeginTransfer();
    do
    {
      result = pakReadBlock(gOrderState + 0x5A38, i & 0xFF, indexEntries + ((i & 0xFFFF) * 8));
      i += 1;
    }
    while (((u32) (i & 0xFFFF)) < 0x40U);
    waitSaveTaskReply();
    raceFlags = result;
    if (crc32_compute(indexEntries + 4, 0x1FC) != (*((s32 *) (stream_state + 0x6E22))))
    {
      raceFlags = result;
      headerInvalid = stream_header_is_valid();
      if (headerInvalid != 0)
      {
        resetRaceStream();
        ;
      }
    }
    return result;
  }
}
