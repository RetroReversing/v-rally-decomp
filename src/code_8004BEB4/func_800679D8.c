#include "common.h"

typedef struct {u8 pad0[2]; s16 index; u8 pad4[12]; u8 *items;} Table;
typedef struct {u8 pad0[13]; u8 a,b; u8 pad15[5];} Item;
typedef struct {u8 pad0[0x228]; s8 idx; u8 pad229[2]; u8 flag; u8 pad22c[0x54]; u8 clear0, clear1, clear2, copy[4];} SelectState;
extern u8 gLastInputPad; extern s16 D_800C6F12; extern SelectState *gSelectState; extern u8 *gRecords; extern Table *gLeague; extern void selectAddLine(s32,s32,s32,s32);

/* Loads the selected record into the select state, clears its fields, and marks the
   league entry at the current index as active. */
/* Starts name editing: copies the selected record's four name letters into the select state, clears the edit fields, marks the current league entry active, and adds the name-entry line. */ void beginNameEdit(void)
{
    u8 padMode;
    u8 *letters;
    u8 i;
    Table *leagueTable;
    Item *leagueEntry;

    padMode = gLastInputPad & 3;
    D_800C6F12 = 0;
    gLastInputPad = padMode;
    gSelectState->flag = padMode;
    {
        s8 idx = gSelectState->idx;
        u8 *base = gRecords;
        letters = base + (idx * 40 + 0x44);
    }
    gSelectState->clear2 = 0;
    gSelectState->clear1 = 0;
    gSelectState->clear0 = 0;
    i = 0;
    do {
        gSelectState->copy[i] = letters[i];
        i++;
    } while (i < 4);
    leagueTable = gLeague;
    leagueEntry = (Item *)((u8 *)leagueTable->items + leagueTable->index * 20);
    leagueEntry->b = leagueEntry->a;
    selectAddLine(10, 11, 2, 6);
}
