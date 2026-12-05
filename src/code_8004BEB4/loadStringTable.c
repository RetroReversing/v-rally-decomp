#include "common.h"

extern void *poolAlloc(s32, s32);
extern void *resolvePath(void *);
extern u32 *streamLoadEntryFlush(s32, s32);
extern u8 gStringTablePath;

typedef struct
{
  u32 *src;
  u32 **tbl;
  u32 n;
} S;

/* Loads a string table file. Its first word is the big-endian string count, and the
 * NUL-terminated strings follow. Returns a pool-allocated S with a pointer to each string. */
/* Loads a string table file: reads the big-endian string count, then records a pointer to each NUL-terminated string that follows. Returns a pool-allocated table. */ void *loadStringTable(s32 fileIdx)
{
  S *strTable;
  u32 *fileData;
  u32 count;
  s32 i;
  s32 pad[2];
  char *strPtr;
  u32 x;

  strTable = poolAlloc(1, 12);
  resolvePath(&gStringTablePath);
  fileData = streamLoadEntryFlush(1, fileIdx);
  strTable->src = fileData;
  count = *fileData;
  count = (((count >> 24) | ((count >> 8) & 0xff00)) | ((count & 0xff00) << 8)) | (count << 24);
  strTable->n = count;
  strTable->tbl = poolAlloc(1, count * 4);
  strPtr = ((char *) strTable->src) + 4;
  i = 0;
  if (count)
  {
    do
    {
      { do { u32 **__repair_index_scope_base = strTable->tbl; s32 __repair_index_scope_offset = i; *(__repair_index_scope_base + __repair_index_scope_offset) = (u32 *)strPtr; } while (0); }
      while (*(strPtr++))
      {
        ;
      }

      i++;
    }
    while (((u32) i) < count);
  }
  return strTable;
}
