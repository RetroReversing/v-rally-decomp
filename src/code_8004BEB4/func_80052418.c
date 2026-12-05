#include "common.h"

typedef struct E { u8 *text; u16 count; u8 pad[14]; u16 n; s32 *vals; } E;
typedef struct R { u8 a[14]; u16 n; s32 v; } R;
extern u16 D_800ADFD0; extern u8 D_800A5028; extern s32 gSnapIndex; extern E *g_rec_val; extern s32 *gTextLines,*D_800AFA60;
extern E *textRecordBias(void); extern void format_to_buffer(u8*,u8*,u8*); extern s32 getTexturePack(u8*,s32); extern s32 upcaseStringInPlace(u8*); extern s32 *poolAlloc(s32,s32);
extern void textTableSwapTagEntries(u16),orderRouTextLinesFirst(u16),orderTaggedTextLinesFirst(u16),textTableReportRteEntries(u16),orderMoveTaggedEntriesFront(u16);

/* Loads the text table for the current block: each 20-byte record's text is
 * parsed into its value (a leading '0' marks an entry whose count is
 * reduced by one), then an index table 0..count-1 is built. Finally, when the
 * mode is in range and the flag is set, the matching setup routine runs. */
E *text_table_load(void)
{
  E *tbl;
  u8 *line;
  R *rec;
  s32 i, stride;
  u8 num[16];
  stride = D_800ADFD0 * 13;
  tbl = textRecordBias();
  line = tbl->text;
  rec = (R *)line;
  for (i = 0; i < tbl->count; rec++, i++, line += 0x14)
  {
    if ((*line == '0') & (*line < ':'))
    {
      format_to_buffer(num, &D_800A5028, line + 2);
      rec->n--;
    }
    else
      format_to_buffer(num, &D_800A5028, line);
    rec->v = getTexturePack(num, stride);
    upcaseStringInPlace(line);
  }
  gTextLines = (s32 *)tbl->text;
  D_800AFA60 = poolAlloc(1, tbl->count * 2);
  for (i = 0; i < tbl->count; i++)
    ((u16 *)D_800AFA60)[i] = i;
  if (g_rec_val->n == 1 && (u32)gSnapIndex < 8U)
  {
    switch (gSnapIndex)
    {
    case 1: textTableSwapTagEntries(tbl->count); break;
    case 4: orderRouTextLinesFirst(tbl->count); break;
    case 5: orderTaggedTextLinesFirst(tbl->count); break;
    case 6: textTableReportRteEntries(tbl->count); break;
    case 0: case 2: case 3: case 7: orderMoveTaggedEntriesFront(tbl->count); break;
    }
  }
  return tbl;
}
