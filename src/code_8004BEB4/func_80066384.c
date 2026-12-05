#include "common.h"

void *selectGetEntry(u32);
s32 group_set_color();
void draw_palette_sprite(void *, s16, s16, void *);
s32 hud_draw_stats_panel();
s32 race_render_scene();
extern char stream_state[];
static inline u16 *stream_count_ptr(char *stream)
{
  return (u16 *) (((char *) (*((void **) (stream + 0x32F2)))) + 0xE);
}

/* Draws list 1 the same way as draw_record_list, but only when the stream has at least one
 * record. Runs the two finishing draw calls first. */
/* Draws the select-screen entry list (list 1) the same way as draw_record_list, but only when the stream has at least one record. Runs the two finishing draw calls first. */ void drawSelectEntryList(void)
{
  s32 recIndex;
  void *entryNode;
  void *entryRec;
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;

  race_render_scene();
  hud_draw_stats_panel();
  entryNode = selectGetEntry(1);
  recIndex = 0;
  if (*stream_count_ptr(stream_state) == 0)
  {
    return;
  }
  do
  {
    entryRec = *((void **)((char *)entryNode + 0x28));
    if (*((u8 *)entryNode + 0x42) != 0)
    {
      red = 0xDC;
      green = 0xDC;
      blue = 0xE;
      alpha = *((u8 *)entryRec + 0xE);
      group_set_color(entryRec, red, green, blue, alpha);
    }
    else
    {
      red = *((u8 *)entryRec + 0xB);
      green = *((u8 *)entryRec + 0xC);
      blue = *((u8 *)entryRec + 0xD);
      alpha = *((u8 *)entryRec + 0xE);
      group_set_color(entryRec, red, green, blue, alpha);
    }
    draw_palette_sprite((void *)(entryRec), (s16)(*((s16 *)((char *)entryRec + 6))), (s16)(*((s16 *)((char *)entryRec + 8))),
                  (void *)(*((char **)(stream_state + 0x32F2)) + 0x44 + 0x28 * *((u8 *)*((char **)(stream_state + 0x32F2)) + (recIndex & 0xFF) + 0x32)));
    recIndex += 1;
    entryNode = *((void **)entryNode);
  } while ((u32)(recIndex & 0xFF) < (u32)*stream_count_ptr(stream_state));
}
