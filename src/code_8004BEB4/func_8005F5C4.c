#include "common.h"

/* Record tables for the three classes (stride 40 bytes per record). */
#define RECORDS_A ((Rec5F *) (&stream_state + 0x37A2))
#define RECORDS_B ((Rec5F *) (&stream_state + 0x38A2))
#define RECORDS_C ((Rec5F *) (&stream_state + 0x3862))
typedef struct Obj5F
{
  u8 p[6];
  s16 x;
  s16 y;
  u8 pA;
  u8 b;
  u8 c;
  u8 d;
  u8 e;
} Obj5F;
typedef struct Rec5F
{
  s32 time;
  u8 pad[2];
  char name[10];
} Rec5F;
extern u8 gSummaryPctA;
extern u8 gSummaryPctB;
extern u8 gSummaryPctC;
extern char sPercentFormat[];
extern char sRecordNameFormat[];
extern char sGapSuffix[];
extern s16 sGapPrefix;
extern s8 D_800A5506;
extern u8 stream_state;
extern Rec5F D_800C3A50[];
extern Rec5F D_800C3B50[];
extern Rec5F D_800C3B10[];void *textObjGet(u32);
extern void formatRaceTime(s32, char *);
extern void group_set_color(Obj5F *, u8, u8, u8, s32);
void draw_palette_sprite(void *, s16, s16, void *);
extern void select_draw_results_table(s32);
extern void memset(char *, s32, s32);
extern void appendString(char *, char *);
extern void format_to_buffer(char *, char *, ...);
/* Draws the best-times screen: for each of the three record classes, the names,
 * times and gaps to the best time; then the three stat values and their average. */
void drawBestTimesResults(void)
{
  char label[16];
  s32 time = 0;
  s32 bestTime = 0;
  u8 classIdx = 0;
  char *text = label;
  u8 row;
  Obj5F *textObj;
  Obj5F *gapObj;
  do
  {
    textObj = textObjGet((classIdx * 4) + 5);
    memset(label, 0, 15);
    row = 0;
    do
    {
      if (classIdx == 0)
      {
        format_to_buffer(label, sRecordNameFormat, row + 1, RECORDS_A[row].name);
      }
      else
        if (classIdx == 1)
      {
        format_to_buffer(label, sRecordNameFormat, row + 1, RECORDS_B[row].name);
      }
      else
        if (classIdx == 2)
      {
        format_to_buffer(label, sRecordNameFormat, row + 1, RECORDS_C[row].name);
      }
      group_set_color(textObj, textObj->b, textObj->c, textObj->d, textObj->e);
      draw_palette_sprite((void *)(textObj), (s16)(textObj->x), (s16)(textObj->y + (row * 22)), (void *)(label));
      row++;
    }
    while (row < 3);
    textObj = textObjGet((classIdx * 4) + 7);
    gapObj = textObjGet((classIdx * 4) + 6);
    row = 0;
    do
    {
      if (classIdx == 0)
      {
        time = D_800C3A50[row].time;
      }
      else
        if (classIdx == 1)
      {
        time = D_800C3B50[row].time;
      }
      else
        if (classIdx == 2)
      {
        time = D_800C3B10[row].time;
      }
      memset(label, 0, 15);
      formatRaceTime(time, label);
      draw_palette_sprite((void *)(textObj), (s16)(textObj->x), (s16)(textObj->y + (row * 22)), (void *)(label));
      if (row == 0)
      {
        bestTime = time;
      }
      else
      {
        memset(label, 0, 15);
        {
          s32 prefix = sGapPrefix;
          s32 nul = D_800A5506;
          do { *((s16 *) label) = prefix; } while (0);
          label[2] = nul;
        }
        formatRaceTime(time - bestTime, label + 2);
        appendString(text, sGapSuffix);
        draw_palette_sprite((void *)(gapObj), (s16)(gapObj->x), (s16)(gapObj->y + ((row - 1) * 22)), (void *)(text));
      }
      row++;
    }
    while (row < 3);
    classIdx++;
  }
  while (classIdx < 3);
  textObj = textObjGet(17);
  group_set_color(textObj, textObj->b, textObj->c, textObj->d, textObj->e);
  memset(label, 0, 15);
  format_to_buffer(label, sPercentFormat, gSummaryPctA);
  draw_palette_sprite((void *)(textObj), (s16)(textObj->x), (s16)(textObj->y), (void *)(label));
  textObj = textObjGet(18);
  group_set_color(textObj, textObj->b, textObj->c, textObj->d, textObj->e);
  memset(label, 0, 15);
  format_to_buffer(label, sPercentFormat, gSummaryPctB);
  draw_palette_sprite((void *)(textObj), (s16)(textObj->x), (s16)(textObj->y), (void *)(label));
  textObj = textObjGet(19);
  group_set_color(textObj, textObj->b, textObj->c, textObj->d, textObj->e);
  memset(label, 0, 15);
  format_to_buffer(label, sPercentFormat, gSummaryPctC);
  draw_palette_sprite((void *)(textObj), (s16)(textObj->x), (s16)(textObj->y), (void *)(label));
  textObj = textObjGet(20);
  group_set_color(textObj, textObj->b, textObj->c, textObj->d, textObj->e);
  memset(label, 0, 15);
  format_to_buffer(label, sPercentFormat, ((gSummaryPctA + gSummaryPctB) + gSummaryPctC) / 3);
  draw_palette_sprite((void *)(textObj), (s16)(textObj->x), (s16)(textObj->y), (void *)(label));
  select_draw_results_table(-1);
}
