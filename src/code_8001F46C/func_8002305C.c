#include "common.h"

volatile long stream_run_entry_callbacks(s32);
extern s32 gRecordArena;
/* Runs the entry callbacks for each object pointer in the stream head table (gRecordArena), stopping after the first pass. */ void streamReleaseHead(void)
{
  s32 *cursor;
  int step;
  s32 obj;
  s32 count;
  count = 0;
  cursor = &gRecordArena;
  do
  {
    obj = *cursor;
    step = 4;
    step = 1;
    cursor += step;
    count += step;
    stream_run_entry_callbacks(obj);
  }
  while (count == 0);
}
