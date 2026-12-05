#include "common.h"

extern int gRecordArena;
s32 flag_test_bit0();
s32 initRaceSession();
s32 resetRecordTableState();
void *poolAllocNode();
extern void *gRecordList;
extern char gOrderState[];

/* Builds the table for the record list gRecordList. Each 0x1c-byte record holds two
 * counts (countA, countB) and a flags word (recFlags); a record whose +0xC word is zero
 * ends the list. Sums the slots needed, allocates one block (0xd4-byte header plus 4
 * bytes per slot), points each record's data into it, and publishes it at gOrderState+0x23d0. */
void *buildRecordTableList(void)
{
  s32 countA, countB, recFlags, slotCount, flaggedCount, n;
  void *rec, *recList, *table, *cursor, *listEntry, *entry;
  s32 arena;

  if (flag_test_bit0(gOrderState + 0x7320) != 0) goto initDone;
  initRaceSession();
initDone:
  recList = gRecordList;
  arena = gRecordArena;
  slotCount = 0;
  flaggedCount = 0;
  if (*((s32 *) ((char *) recList + 0xc)) == 0) goto allocTable;
  rec = recList;
sumLoop:
  countA = *((s32 *) ((char *) rec));
  countB = *((s32 *) ((char *) rec + 4));
  recFlags = *((s32 *) ((char *) rec + 8));
  slotCount += countA * 2 + countB;
  if (recFlags & 1) flaggedCount += countA;
  if (recFlags & 2) flaggedCount += countB;
  rec += 0x1c;
  if (*((s32 *) ((char *) rec + 0xc)) != 0) goto sumLoop;
allocTable:
  table = poolAllocNode(arena, slotCount * 4 + 0xd4);
  resetRecordTableState(table);
  *((s32 *) ((char *) table + 0x18)) = flaggedCount;
  cursor = table + 0xd4;
  if (*((s32 *) ((char *) recList + 0xc)) == 0) goto publish;
  listEntry = recList;
  entry = table;
fillLoop:
  *((void **) ((char *) entry + 0x1c)) = cursor;
  cursor += *((s32 *) ((char *) listEntry)) * 4;
  *((void **) ((char *) entry + 0x48)) = cursor;
  n = (flaggedCount + *((s32 *) ((char *) listEntry)) * 4) - flaggedCount;
  cursor += n;
  *((void **) ((char *) entry + 0x74)) = cursor;
  n = *((s32 *) ((char *) listEntry + 4));
  listEntry += 0x1c;
  entry += 4;
  cursor += n * 4;
  if (*((s32 *) ((char *) listEntry + 0xc)) != 0) goto fillLoop;
publish:
  *((void **) ((char *) table + 0xd0)) = recList;
  *((void **) (gOrderState + 0x23d0)) = table;
  return table;
}
