#include "common.h"

typedef struct 
{
  s32 time;
  s16 pad;
  char name[10];
} Rec64F98;
typedef struct 
{
  u8 pad[0x2C];
  Rec64F98 rec[1][4];
} Tbl64F98;
typedef struct 
{
  u8 pad[0x20];
  u16 x20;
  u16 x22;
} Mgr64F98;
typedef struct 
{
  u8 pad[6];
  s16 x;
  s16 y;
  u8 pad2;
  u8 b;
  u8 c;
  u8 d;
  u8 e;
} Win64F98;
void formatRaceTime(u16, char *);
char *poolGetItem(s32, s32);void *textObjGet(u32);
void group_set_color(Win64F98 *, u8, u8, u8, u8);
void draw_palette_sprite(void *, s16, s16, void *);void text_obj_set_enabled(u32);void text_obj_set_disabled(u32);
void memset(char *, s32, s32);
void appendString(char *, char *);
void format_to_buffer(char *, char *, s32, char *);
extern u8 *gSelectState;
extern char gBestTimeRowFmt[];
extern s16 gGapPrefix;
extern s8 gGapNul;
extern char gGapSuffix[];
extern Mgr64F98 *gRecords;
extern Rec64F98 gBestTimeRecords[][4];
extern s32 gSelectStepHandle;
extern Tbl64F98 *gRoomTable[];
/* Fills the best-times screen: three rows of names, then times and gaps to the
 * leader, then the track name and the next screen. Uses the built-in records
 * when the flag at gSelectState[0x245] is clear, otherwise the saved table. */
void drawBestTimesScreen(void)
{
  char lineBuf[16];
  char *gapText;
  Win64F98 *textWin;
  Win64F98 *gapWin;
  u8 row;
  s32 rowTime;
  s32 leaderTime;
  s32 nextScreen;
  Tbl64F98 **slotTbl;
  memset(lineBuf, 0, 15);
  leaderTime = 0;
  if (gSelectState[0x245] == 0)
  {
    textWin = textObjGet(0x10);
    for (row = 0; row < 3; row++)
    {
      char *name = gBestTimeRecords[gRecords->x20][row].name;
      format_to_buffer(lineBuf, gBestTimeRowFmt, row + 1, name);
      draw_palette_sprite((void *)(textWin), (s16)(textWin->x), (s16)(textWin->y + (row * 22)), (void *)(lineBuf));
    }

    textWin = textObjGet(0x12);
    gapWin = textObjGet(0x11);
    for (row = 0, gapText = lineBuf; row < 3; row++)
    {
      rowTime = gBestTimeRecords[gRecords->x20][row].time;
      memset(lineBuf, 0, 15);
      formatRaceTime(rowTime, lineBuf);
      draw_palette_sprite((void *)(textWin), (s16)(textWin->x), (s16)(textWin->y + (row * 22)), (void *)(lineBuf));
      if (row == 0)
      {
        leaderTime = rowTime;
      }
      else
      {
        s32 prefix8;
        s32 prefix16;
        memset(lineBuf, 0, 15);
        prefix16 = gGapPrefix;
        prefix8 = gGapNul;
        do { *((s16 *) lineBuf) = prefix16; lineBuf[2] = prefix8; } while (0);
        formatRaceTime(rowTime - leaderTime, lineBuf + 2);
        appendString(gapText, gGapSuffix);
        draw_palette_sprite((void *)(gapWin), (s16)(gapWin->x), (s16)(gapWin->y + ((row - 1) * 22)), (void *)(gapText));
      }
    }

    textWin = textObjGet(0x13);
    group_set_color(textWin, textWin->b, textWin->c, textWin->d, textWin->e);
    draw_palette_sprite((void *)(textWin), (s16)(textWin->x), (s16)(textWin->y), (void *)(poolGetItem(gSelectStepHandle, gRecords->x20 + 0x1CD)));
    text_obj_set_disabled(0x15);
    nextScreen = 0x14;
  }
  else
  {
    textWin = textObjGet(0x10);
    for (row = 0; row < 3; row++)
    {
      format_to_buffer(lineBuf, gBestTimeRowFmt, row + 1, gRoomTable[gSelectState[0x23C]]->rec[gRecords->x22][row].name);
      draw_palette_sprite((void *)(textWin), (s16)(textWin->x), (s16)(textWin->y + (row * 22)), (void *)(lineBuf));
    }

    textWin = textObjGet(0x12);
    gapWin = textObjGet(0x11);
    for (row = 0, slotTbl = gRoomTable, gapText = lineBuf; row < 3; row++)
    {
      rowTime = slotTbl[gSelectState[0x23C]]->rec[gRecords->x22][row].time;
      formatRaceTime(rowTime, lineBuf);
      draw_palette_sprite((void *)(textWin), (s16)(textWin->x), (s16)(textWin->y + (row * 22)), (void *)(lineBuf));
      if (row == 0)
      {
        leaderTime = rowTime;
      }
      else
      {
        s32 prefix16;
        s32 prefix8;
        memset(lineBuf, 0, 15);
        prefix16 = gGapPrefix;
        prefix8 = gGapNul;
        do { *((s16 *) lineBuf) = prefix16; lineBuf[2] = prefix8; } while (0);
        formatRaceTime(rowTime - leaderTime, lineBuf + 2);
        appendString(gapText, gGapSuffix);
        draw_palette_sprite((void *)(gapWin), (s16)(gapWin->x), (s16)(gapWin->y + ((row - 1) * 22)), (void *)(gapText));
      }
    }

    textWin = textObjGet(0x13);
    group_set_color(textWin, textWin->b, textWin->c, textWin->d, textWin->e);
    draw_palette_sprite((void *)(textWin), (s16)(textWin->x), (s16)(textWin->y), (void *)(poolGetItem(gSelectStepHandle, gRecords->x22 + 0x21A)));
    text_obj_set_disabled(0x14);
    nextScreen = 0x15;
  }
  text_obj_set_enabled(nextScreen);
}
