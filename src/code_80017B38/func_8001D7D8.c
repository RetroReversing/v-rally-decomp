#include "common.h"

void fontSetColor(void *, s32, s32, s32, u8);
extern s32 fontColorOverrideEnabled;
extern void *fontColorTarget;

/* If fontColorOverrideEnabled is set, applies the record's colour (r at +0x93, g at +0xDF,
 * b at +0x12B, a at +0x177) to the font item fontColorTarget. */
void applyRecordFontColor(void *record) {
    if (fontColorOverrideEnabled != 0) {
        fontSetColor(fontColorTarget, (s32)((u8)(*(u8 *)((char *)record + 0x93))), (s32)((u8)(*(u8 *)((char *)record + 0xDF))), (s32)((u8)(*(u8 *)((char *)record + 0x12B))), (u8)((s32) *(u8 *)((char *)record + 0x177)));
    }
}
