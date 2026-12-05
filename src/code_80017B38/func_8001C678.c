#include "common.h"

extern unsigned char gDarkMode;
extern char gLodFmt200[];
extern char gLodFmt100[];
extern char gLodFmt50[];

s32 gameRunEntryList();
s32 resolvePath();
s32 *streamLoadEntryFlush();
s32 format_to_buffer();

/* Builds the LOD model file name from the format picked by gDarkMode (200, 100 or 50 detail)
   and the name at +0x4C, fetches the entry for slot 6, resolves the path at +0x98 and loads it
   into that entry. */
void loadLodModelForObj(s32 *obj) {
    s32 fileName[4];
    s32 mode;
    s32 *entry;
    s32 *objPath;

    mode = gDarkMode;
    objPath = obj;
    if (mode == 0) {
        format_to_buffer(fileName, gLodFmt200, (u8 *)objPath + 0x4C);
    } else {
        if (mode < 0) {
            format_to_buffer(fileName, gLodFmt50, (u8 *)objPath + 0x4C);
        } else if (mode < 3) {
            format_to_buffer(fileName, gLodFmt100, (u8 *)objPath + 0x4C);
        } else {
            format_to_buffer(fileName, gLodFmt50, (u8 *)objPath + 0x4C);
        }
    }
    entry = streamLoadEntryFlush(6, fileName);
    objPath = (s32 *)((u8 *)objPath + 0x98);
    resolvePath(objPath);
    gameRunEntryList(entry, objPath);
}
