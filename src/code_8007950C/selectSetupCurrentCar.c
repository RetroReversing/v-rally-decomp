#include "common.h"

void *selectGetEntry(u32);
s32 select_copy_entry_state(s32, s32);
s32 selectSetActiveSub(s32, u8);
s32 UpdateSelectedEntry(u8, void *);
s32 select_load_texture_pack();
extern void *gSelectState;
extern char stream_state[];

/* Sets up the select screen's selection for the player's current record: stores the
 * record's index, looks up how many entries share its class, then starts the screen's
 * display routines. */
/* Sets up the select screen's selection for the player's current car: stores its index and class position, then starts the screen's display routines. */ s32 selectSetupCurrentCar(s32 playerIdx) {
    char *records;
    char *entryRec;
    char *carRec;
    char *iter;
    char *selState;
    s32 position;
    u8 carIdx;
    u8 carSlot;
    u8 classId;

    *((u8 *)gSelectState + 0x2BC) = 4;
    *((u8 *)gSelectState + 0x245) = 1;
    selState = gSelectState;
    records = *(char **)(stream_state + 0x32F2);
    entryRec = records + *((s8 *)selState + 0x228);
    carRec = records + *(u8 *)(entryRec + 0x32) * 0x28;
    carSlot = *(u8 *)(carRec + 0x4F);
    carIdx = carSlot;
    classId = *(u8 *)(*(char **)(stream_state + 0x103AA) + carIdx * 0x2C4 + 0x15);
    if (classId == *(u8 *)(selState + 0x238)) {
        iter = *(char **)((char *)selectGetEntry((u8)(classId)) + 0x28);
        position = 0;
        if (*(u8 *)(iter + 0x22) != carIdx) {
            do {
                iter = *(char **)iter;
                position += 1;
            } while (*(u8 *)(iter + 0x22) != carIdx);
        }
        *((u8 *)gSelectState + 0x239) = position;
        *((u8 *)gSelectState + 0x237) = carSlot;
    } else {
        *(selState + 0x239) = 0;
        UpdateSelectedEntry(classId, selState);
    }
    select_load_texture_pack();
    *((u8 *)gSelectState + 0x2BD) = 1;
    entryRec = *(char **)(stream_state + 0x325A);
    select_copy_entry_state(playerIdx, *(u8 *)(*(char **)(entryRec + 0x10) + *(s16 *)(entryRec + 2) * 0x14 + 0xD) + 4);
    selectSetActiveSub(playerIdx, *((u8 *)gSelectState + 0x239));
    return 0;
}
