#include "common.h"

void *selectGetEntry(u32);
s32 group_set_color();
void draw_palette_sprite(void *, s16, s16, void *);
s32 hud_draw_stats_panel();
s32 race_render_scene();
extern void *gRecords;

/* Draws every node of list 1 with its item's colour and position, then runs the two
 * finishing draw calls. The node's flag byte at +0x42 picks a fixed colour and size. */
/* Draws every node of list 1 with its item's colour and position, then runs the two finishing draw calls. The node's flag byte at +0x42 picks a fixed colour and size. */ void drawSelectListNodes(void)
{
  s32 slot;
  void *listNode;
  void *item;

  listNode = selectGetEntry(1);
  slot = 0;
  if (((u16 *) (((char *) gRecords) + 0xE))[0] != 0)
  {
    do
    {
      item = *((void **) (((char *) listNode) + 0x28));
      if (*((u8 *) (((char *) listNode) + 0x42)) != 0)
      {
        group_set_color(item, 0xDC, 0xDC, 0xE, *((u8 *) (((char *) item) + 0xE)));
      }
      else
      {
        group_set_color(item, *((u8 *) (((char *) item) + 0xB)), *((u8 *) (((char *) item) + 0xC)), *((u8 *) (((char *) item) + 0xD)), *((u8 *) (((char *) item) + 0xE)));
      }
      draw_palette_sprite((void *)(item), (s16)(*((s16 *) (((char *) item) + 6))), (s16)(*((s16 *) (((char *) item) + 8))), (void *)(((char *) gRecords) + (((((u8 *) (((char *) gRecords) + (slot & 0xFF)))[0x32]) * 0x28) + 0x44)));
      slot += 1;
      listNode = *((void **) listNode);
    } while ((u8) slot < *((u16 *) (((char *) gRecords) + 0xE)));
  }
  race_render_scene();
  hud_draw_stats_panel();
}
