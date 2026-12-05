#include "common.h"

typedef struct
{
  u8 pad[0x14];
  u16 count;
  u8 rest[0x2AE];
} RecordGroup;
extern u8 stream_state[];
void build_record_entry_alt(s32, s32);
void build_record_entry(s32, s32);
void record_fill_split_times(s32);
void fillSplitSlotRecords(s32);
void fillRow16Records(void);
void buildResultsRows(void);

/* Builds the record table at startup: for each of the 8 groups, one entry per
 * group count (alt builder), then the 4 fixed kinds (4, 5, 6 and 3 entries),
 * 12 split-time blocks, 4 follow-up blocks, and the final two passes. */
/* Builds the startup record table: per-group entries, fixed record kinds, split-time blocks, follow-up blocks and the final results rows. */ void buildRecordTable(void)
{
  s32 groupIdx = 0;
  s32 entryIdx;
  do
  {
    s32 group = groupIdx & 0xff;
    entryIdx = 0;
    if ((*(RecordGroup **)(stream_state + 0x10386))[group].count != 0)
    {
      unsigned short entryCount;
      do
      {
        build_record_entry_alt(group, entryIdx & 0xff);
        entryCount = group;
        entryCount = (*((RecordGroup **) (stream_state + 0x10386)))[entryCount].count;
        entryIdx++;
      }
      while (((u32) (entryIdx & 0xff)) < ((u32) entryCount));
    }
    groupIdx++;
  }
  while (((u32) (groupIdx & 0xff)) < 8);
  for (entryIdx = 0; ((u32) (entryIdx & 0xff)) < 4; entryIdx++)
  {
    build_record_entry(1, entryIdx & 0xff);
  }

  for (entryIdx = 0; ((u32) (entryIdx & 0xff)) < 5; entryIdx++)
  {
    build_record_entry(2, entryIdx & 0xff);
  }

  for (entryIdx = 0; ((u32) (entryIdx & 0xff)) < 6; entryIdx++)
  {
    build_record_entry(3, entryIdx & 0xff);
  }

  for (entryIdx = 0; ((u32) (entryIdx & 0xff)) < 3; entryIdx++)
  {
    build_record_entry(4, entryIdx & 0xff);
  }

  for (groupIdx = 0; ((u32) (groupIdx & 0xff)) < 12; groupIdx++)
  {
    record_fill_split_times(groupIdx & 0xff);
  }

  for (groupIdx = 0; ((u32) (groupIdx & 0xff)) < 4; groupIdx++)
  {
    fillSplitSlotRecords(groupIdx & 0xff);
  }

  fillRow16Records();
  buildResultsRows();
}
