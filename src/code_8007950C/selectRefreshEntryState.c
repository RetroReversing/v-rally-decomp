#include "common.h"

void *selectGetEntry(u32);
s32 selectSetupEntry();
s32 drawMenuItemBox();
s32 select_screen_draw();
s32 UpdateSelectedEntry();
s32 selectDrawTextOverlay();
extern void *gSelectState;
extern char stream_state[];

/* Refreshes the select state from the current stream entry: in mode 0 it takes the
   entry's range and the selected record's flag, otherwise it runs the alternate
   handler, then passes the state's flag to selectDrawTextOverlay. */
/* Refreshes the select state from the current stream entry: in mode 0 it takes the entry's range and the selected record's flag, otherwise it runs the alternate handler, then passes the state's flag to selectDrawTextOverlay. */ void selectRefreshEntryState(void)
{
    void *streamHdr;
    u8 *menuEntry;
    u8 *recEntry;
    u8 *recList;
    void *selRec;
    s32 selMode;
    void *selState;

    streamHdr = *(void **)(stream_state + 0x325A);
    menuEntry = *(u8 **)((u8 *)streamHdr + 0x10) + *(s16 *)((u8 *)streamHdr + 2) * 0x14;
    selState = gSelectState;
    selMode = *((u8 *)selState + 0x245);
    if (selMode == 0) {
        *((u8 *)gSelectState + 0x238) = menuEntry[0xE] - menuEntry[0xD];
        selectSetupEntry(menuEntry[0xE], *((u8 *)gSelectState + *((u8 *)gSelectState + 0x238) + 0x23D), selState);
        recList = *(u8 **)(stream_state + 0x32F2);
        recEntry = recList + *(u8 *)(recList + *(s8 *)((u8 *)gSelectState + 0x228) + 0x32) * 0x28;
        selRec = gSelectState;
        *((u8 *)selRec + 0x237) = *(u16 *)(recEntry + 0x4E);
        select_screen_draw(recEntry, selRec);
    } else {
        UpdateSelectedEntry(selMode, menuEntry, gSelectState);
        select_screen_draw();
        drawMenuItemBox(selectGetEntry(*((u8 *)gSelectState + 0x238)), 1);
    }
    selectDrawTextOverlay(*((u8 *)gSelectState + 0x237));
}
