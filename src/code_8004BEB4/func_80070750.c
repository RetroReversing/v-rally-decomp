#include "common.h"

extern unsigned char D_800B0D96;
extern unsigned char D_800B0D97;
void *textObjGet(u32);
s32 group_set_color();
void draw_palette_sprite(void *, s16, s16, void *);
s32 format_to_buffer();
extern char D_800A5CDC[];

/* Sets the colour of text object 5 from its stored RGBA bytes, then formats the
   sum of the two counters D_800B0D96 and D_800B0D97 into a string and draws it at
   the object's stored position. */
/* Sets the colour of text object 5 from its stored RGBA bytes, then formats the sum of the two counters D_800B0D96 and D_800B0D97 as a percent string and draws it at the object's stored position. */ void selectDrawPercentLabel(void)
{
  s8 buf[5];
  void *labelObj;

  labelObj = textObjGet(5);
  group_set_color(labelObj, *((u8 *) (((char *) labelObj) + 0xB)), *((u8 *) (((char *) labelObj) + 0xC)), *((u8 *) (((char *) labelObj) + 0xD)), (s32) (*((u8 *) (((char *) labelObj) + 0xE))));
  buf[4] = 0;
  format_to_buffer(buf, &D_800A5CDC, D_800B0D96 + D_800B0D97);
  draw_palette_sprite((void *)(labelObj), (s16)(*((s16 *) (((char *) labelObj) + 6))), (s16)(*((s16 *) (((char *) labelObj) + 8))), (void *)(buf));
}
