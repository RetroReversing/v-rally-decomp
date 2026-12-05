#include "common.h"

typedef struct { s16 pad0; s16 idx; s32 pad4[3]; u8 *tbl; } Hdr;
typedef struct { void *next; s16 x; u16 y; u8 a; u8 b; u8 c; u8 pad; } Node;
typedef struct { s32 pad0; u16 id; s16 pad6; s16 pad8; s8 k; s8 padb; s32 padc; f32 v; } RecA;
typedef struct { s32 pad0; s32 pad4; u16 id; s16 pada; s16 padc; s8 k; s8 padf; s32 pad10; f32 v; } RecB;
s32 fontTextWidth(void *, void *, u8, f32, u8);
s32 poolGetItem(s32, u16);void *selectGetEntry(u32);void *textObjGet(u32);
Node *poolAlloc(s32, s32);
extern u8 *gSelectState;
extern char stream_state[];

/* Creates a list entry at (xPos, rowCount) for the text block with id textId, and appends it to
 * the list at gSelectState+0x24/+0x28, bumping the count at +0x2C. Each of the textCount text
 * records and the rowCount records at the base x is measured with fontTextWidth into a running
 * max, which is computed here but not stored. */
void selectAddTextList(s32 xPos, u16 rowCount, u8 textId, u8 textCount)
{
  Node *entry;
  Hdr *hdr;
  RecA *textRec;
  RecB *rowRec;
  u16 baseX;
  s16 maxW;
  s8 idx;
  s16 textW;
  u8 *fontCfg;

  entry = poolAlloc(1, 0xC);
  hdr = *(Hdr **)(stream_state + 0x325A);
  baseX = xPos - hdr->tbl[hdr->idx * 20 + 0xD];
  maxW = 0;
  entry->b = textCount;
  entry->y = rowCount;
  entry->a = textId;
  entry->x = baseX;
  if (textCount != 0) {
    textRec = textObjGet((u8)(textId));
    for (idx = 0; idx < textCount; idx++) {
      s32 poolItem = poolGetItem(*(s32 *)(stream_state + 0x807A), textRec->id);
      fontCfg = gSelectState + textRec->k * 2;
      #ifdef PORT
      textW = fontTextWidth((void *)(gSelectState + (fontCfg[0xD0] * 4 + 0xE4)), (void *)(uintptr_t)(poolItem), (u8)(fontCfg[0xD1]), (f32)(textRec->v), (u8)(0));
#else
      textW = fontTextWidth((void *)(gSelectState + (fontCfg[0xD0] * 4 + 0xE4)), (void *)(poolItem), (u8)(fontCfg[0xD1]), (f32)(textRec->v), (u8)(0));
#endif
      if (textW > maxW) maxW = textW;
    }
  }
  rowRec = selectGetEntry((u16)(baseX));
  for (idx = 0; idx < rowCount; idx++) {
    s32 poolItem = poolGetItem(*(s32 *)(stream_state + 0x807A), rowRec->id);
    fontCfg = gSelectState + rowRec->k * 2;
    #ifdef PORT
    textW = fontTextWidth((void *)(gSelectState + (fontCfg[0xD0] * 4 + 0xE4)), (void *)(uintptr_t)(poolItem), (u8)(fontCfg[0xD1]), (f32)(rowRec->v), (u8)(0));
#else
    textW = fontTextWidth((void *)(gSelectState + (fontCfg[0xD0] * 4 + 0xE4)), (void *)(poolItem), (u8)(fontCfg[0xD1]), (f32)(rowRec->v), (u8)(0));
#endif
    if (textW > maxW) maxW = textW;
  }
  entry->c = 0;
  if (*(void **)(gSelectState + 0x28) != 0) {
    *(void **)*(void **)(gSelectState + 0x28) = entry;
  } else {
    *(void **)(gSelectState + 0x24) = entry;
  }
  *(void **)(gSelectState + 0x28) = entry;
  *(s32 *)(gSelectState + 0x2C) += 1;
}
