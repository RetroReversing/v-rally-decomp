#include "common.h"

typedef struct { s32 w0; s32 w1; s32 w2; s32 w3; } Chunk;
extern void *gSelectState;
extern s32 gSelectBuffer;
extern char gStageRecords[];
extern char stream_state[];
s32 select_copy_entry_label();
s32 select_arm_if_clear();
s32 heapFreeBlock();
void init_stage_screen();
void drawSelectEntryList();
void select_shutdown_pending_stub();

/* Enters the stage select screen: copies the stream's 0xA0-byte record block into
 * gStageRecords, clears the select flag and the counter, frees the pending resource if any,
 * and installs the screen's three handlers. Returns 1. */
/* Enters the stage select screen: copies the stream's record block into gStageRecords, clears the select flag and counter, frees any pending buffer, and installs the screen's handlers. */ s32 enterStageSelect(s32 menu, s32 slot)
{
  char *streamBase;
  Chunk *srcRec;
  Chunk *dstRec;

  dstRec = (Chunk *)gStageRecords;
  streamBase = *(char **)(stream_state + 0x32F2);
  srcRec = (Chunk *)(streamBase + 0x44);
  do {
    *dstRec = *srcRec;
    srcRec++;
    dstRec++;
  } while (srcRec != (Chunk *)(streamBase + 0xE4));
  *(s8 *)((char *)gSelectState + 0x245) = 0;
  *(s16 *)(*(char **)(stream_state + 0x32F2) + 0x20) = 0;
  select_arm_if_clear();
  if (gSelectBuffer != 0) {
    heapFreeBlock(gSelectBuffer);
    gSelectBuffer = 0;
  }
  select_copy_entry_label(menu, slot);
  *(void **)((char *)gSelectState + 0x288) = init_stage_screen;
  *(void **)((char *)gSelectState + 0x28C) = drawSelectEntryList;
  *(void **)((char *)gSelectState + 0x290) = select_shutdown_pending_stub;
  return 1;
}
