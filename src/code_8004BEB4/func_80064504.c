#include "common.h"

void *selectGetEntry(u32);
s32 group_set_color();
void draw_palette_sprite(void *, s16, s16, void *);
s32 hud_draw_stats_panel();
s32 race_render_scene();
extern void *gRecords;

/* Walks the select list (list 1) and draws each item at the position stored in the item, using
 * the record name for each of the gRecords->count entries. Ends with two finishing draws. */
void drawSelectListItems(void)
{
  s32 idx;
  void *listNode;
  void *listItem;

  listNode = selectGetEntry(1);
  idx = 0;
  if (((u16 *) (((char *) gRecords) + 0xE))[0] != 0)
  {
    do
    {
      listItem = *((void **) (((char *) listNode) + 0x28));
      if (*((u8 *) (((char *) listNode) + 0x42)) != 0)
      {
        group_set_color(listItem, 0xDC, 0xDC, 0xE, *((u8 *) (((char *) listItem) + 0xE)));
      }
      else
      {
        group_set_color(listItem, *((u8 *) (((char *) listItem) + 0xB)), *((u8 *) (((char *) listItem) + 0xC)), *((u8 *) (((char *) listItem) + 0xD)), *((u8 *) (((char *) listItem) + 0xE)));
      }
      draw_palette_sprite((void *)(listItem), (s16)(*((s16 *) (((char *) listItem) + 6))), (s16)(*((s16 *) (((char *) listItem) + 8))), (void *)(((char *) gRecords) + (((((u8 *) (((char *) gRecords) + (idx & 0xFF)))[0x32]) * 0x28) + 0x44)));
      idx += 1;
      listNode = *((void **) listNode);
    } while ((u8) idx < *((u16 *) (((char *) gRecords) + 0xE)));
  }
  race_render_scene();
  hud_draw_stats_panel();
}
