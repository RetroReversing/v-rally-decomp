#include "common.h"

typedef void (*SpriteHook)(void *);
void add_label_sprites(s32,s32,s32,SpriteHook,u8*,u16,u8*);
extern char stream_state[];
void update_time_display(void *);

/* Adds the time label sprite for the current object, placing it by the object's position
 * (+8/+A/+C of its record at +0x178) and by the label mode (+0xE of the stream
 * block). Mode 1 and mode 2 use different offsets; mode 2 also depends on the
 * flag word at +0x12 and on the object type at +0xC of the current state. */
void hudAddTimeLabel(s32 obj, u8 *labelCtx)
{
  char *state;
  char *rec;
  char *stream;
  s32 temp_t3;
  s32 y;
  s32 x;
  s32 baseX;
  s16 temp_v1;
  s16 temp_t0;
  s32 mode;
  state = *((char **) (stream_state + 0x7CD6));
  rec = *((char **) (state + 0x178));
  x = *((s16 *) (rec + 8));
  temp_v1 = *((s16 *) (rec + 0xA));
  temp_t0 = *((s16 *) (rec + 0xC));
  stream = *((char **) (stream_state + 0x32F2));
  baseX = x + 0x14;
  y = temp_v1 + 6;
  temp_t3 = temp_t0 - 0x10;
  mode = *((u16 *) (stream + 0xE));
  switch (mode)
  {
    case 1:
      if ((*((u16 *) (stream + 0x1E))) != 0)
      {
        return;
      }
      x = temp_t0 - 0x4A;
      add_label_sprites((s32)(obj), x, y, &update_time_display, (labelCtx), 0, 0);
      return;
    case 2:
      if ((*((u16 *) (stream + 0x1E))) != 0)
      {
        return;
      }
      if ((*((u16 *) (stream + 0x12))) & 1)
      {
        x += 0x18;
        add_label_sprites((s32)(obj), x, y, &update_time_display, (labelCtx), 0, 0);
        return;
      }
      else if ((*((s32 *) (state + 0xC))) == 3)
      {
        x = baseX + temp_t3;
        x = x - 0x48;
        add_label_sprites((s32)(obj), x, y, &update_time_display, (labelCtx), 0, 0);
        return;
      }
      else
      {
        x += 0x2C;
      }
      break;
    default:
      return;
  }
  add_label_sprites((s32)(obj), x, y, &update_time_display, (labelCtx), 0, 0);
}
