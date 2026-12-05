#include "common.h"

typedef struct SelectLine {
    struct SelectLine *next;
    u16 xStart;
    u16 xEnd;
    u8 slotCount;
    s8 textIdx;
    u8 flag;
} SelectLine;
typedef struct { char pad[0xD]; u8 base; char pad2[6]; } TextTableEntry;
typedef struct { s16 pad0; s16 idx; char pad4[0xC]; TextTableEntry *table; } SelectCtx;
typedef struct { char pad[4]; u16 textId; s16 pad6; s16 colWidth; s8 fontSel; char padB[5]; f32 scale; } TextObj;
typedef struct { char pad[8]; u16 textId; s16 padA; s16 colWidth; s8 fontSel; char padF[5]; f32 scale; } SelectEntry;
typedef struct { char pad[0x18]; void *head; void *tail; s32 count; char pad24[0xAC]; u8 fontPairs[0x14][2]; } SelectState;

void *poolAlloc(s32, s32);void *textObjGet(u32);void *selectGetEntry(u32);
s32 poolGetItem(s32, u16);
s32 fontTextWidth(void *, void *, u8, f32, u8);
extern SelectState *gSelectState;
extern u8 stream_state[];
extern s32 gSelectStepHandle;
#define SELECT_CTX (*(SelectCtx **)(stream_state + 0x325A))
#define FONT_TABLE(m, s) ((u8 *)(m) + ((m)->fontPairs[s][0] * 4 + 0xE4))
#ifdef PORT
#define ID_PTR(x) ((void *)(uintptr_t)(x))
#else
#define ID_PTR(x) ((void *)(x))
#endif

/* Appends a select line to the gSelectState list. The line covers x from xStart to xEnd
 * (relative to the table base) and holds textIdx's text in slotCount glyph slots. Its
 * width bounds are the widest and narrowest of those slots and the two end entries. */
void selectAddLine(s32 xStart, s32 xEnd, u8 slotCount, s8 textIdx)
{
    SelectLine *line;
    TextObj *textObj;
    SelectEntry *entry;
    SelectState *state;
    s16 maxWidth, minWidth, width;
    s8 i;
    s32 id;

    line = poolAlloc(1, 12);
    minWidth = 240;
    line->xStart = xStart - SELECT_CTX->table[SELECT_CTX->idx].base;
    maxWidth = 0;
    line->xEnd = xEnd - SELECT_CTX->table[SELECT_CTX->idx].base;
    line->slotCount = slotCount;
    line->textIdx = textIdx;
    textObj = textObjGet((s8)(textIdx));
    for (i = 0; i < line->slotCount; i++) {
        id = poolGetItem(gSelectStepHandle, textObj->textId);
        state = gSelectState;
        width = fontTextWidth((void *)(FONT_TABLE(state, textObj->fontSel)), ID_PTR(id), (u8)(state->fontPairs[textObj->fontSel][1]), (f32)(textObj->scale), (u8)(0));
        if (width > maxWidth) maxWidth = width;
        if (textObj->colWidth < minWidth) minWidth = textObj->colWidth;
    }
    entry = selectGetEntry((u16)(line->xStart));
    id = poolGetItem(gSelectStepHandle, entry->textId);
    state = gSelectState;
    width = fontTextWidth((void *)(FONT_TABLE(state, entry->fontSel)), ID_PTR(id), (u8)(state->fontPairs[entry->fontSel][1]), (f32)(entry->scale), (u8)(0));
    if (width > maxWidth) maxWidth = width;
    if (entry->colWidth < minWidth) minWidth = textObj->colWidth;
    entry = selectGetEntry((u16)(line->xEnd));
    id = poolGetItem(gSelectStepHandle, entry->textId);
    state = gSelectState;
    width = fontTextWidth((void *)(FONT_TABLE(state, entry->fontSel)), ID_PTR(id), (u8)(state->fontPairs[entry->fontSel][1]), (f32)(entry->scale), (u8)(0));
    if (width > maxWidth) maxWidth = width;
    if (entry->colWidth < minWidth) minWidth = textObj->colWidth;
    if (maxWidth > minWidth) {
        line->flag = 0;
    } else {
        line->flag = 0;
    }
    if (gSelectState->tail != NULL) {
        ((SelectLine *)gSelectState->tail)->next = line;
    } else {
        gSelectState->head = line;
    }
    gSelectState->tail = line;
    gSelectState->count++;
}
