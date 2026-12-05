#include "common.h"

extern void *createMenuObject(void *, u16, s32, s32, u16);
#define gObj (*(Obj **)(stream_state + 0x32F2))
#define gItem (*(Item **)(stream_state + 0x7CD6))
typedef struct 
{
  s16 x;
  s16 y;
  u16 w;
  u16 h;
} Rect;
typedef struct 
{
  u8 pad[12];
  s32 id;
} Item;
typedef struct 
{
  u8 pad[14];
  u16 mode;
  u16 pad10;
  u16 flags;
} Obj;
typedef struct 
{
  u16 v[10];
} LayoutTbl;
extern void copy_item_label(void *, void *);
extern u8 stream_state[];
extern Rect D_8009FFD8;
extern LayoutTbl gStatRows[];
extern u8 D_800A4C30[];
extern u8 D_800A4C38[];
extern u8 D_800A4C40[];
extern u8 D_800A4C48[];
extern u8 D_800A4C50[];
extern u8 D_800A4C58[];
extern u8 D_800A4C60[];

/* Builds the HUD/menu widgets for the current menu mode from the screen rect
 * D_8009FFD8, using the layout table row for that mode. Each widget is created
 * with createMenuObject, decorated with a label, and tagged with an id. Mode 1
 * and 2 build the item rows (mode 2 splits the rect when flags&1 is set); when
 * skip_footer is 0 and a mode is active it also adds the footer widgets. */
void buildMenuWidgets(u8 skip_footer)
{
  Obj *obj = gObj;
  s32 x = D_8009FFD8.x;
  s32 y;
  s32 w;
  s32 h;
  u8 mode = obj->mode;
  u8 layout_idx = mode - 1;
  Item *item;
  Rect r;
  y = D_8009FFD8.y;
  w = (s16) D_8009FFD8.w;
  h = (s16) D_8009FFD8.h;
  if (mode != 0)
  {
    /* shared result pointer */
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    item = createMenuObject(&r, 5, gStatRows[layout_idx].v[0], gStatRows[layout_idx].v[1], 2);
    copy_item_label(item, D_800A4C30);
    item->id = 0;
  }
  switch (mode)
  {
    case 1:
    {
      Rect *p;
      p = &r;
      p->x = x;
      p->y = y;
      p->w = w;
      p->h = h;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[2], gStatRows[layout_idx].v[3], 2);
      copy_item_label(item, D_800A4C38);
      item->id = 1;
      gItem = item;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[4], gStatRows[layout_idx].v[5], 2);
      copy_item_label(item, D_800A4C40);
      item->id = 2;
      break;
    }

    case 2:
      if (obj->flags & 1)
    {
      Rect *p;
      s16 x2 = x + 0x20;
      s16 w2 = w - 0x38;
      s32 hh = h / 2;
      s16 h2;
      h = hh - 1;
      h2 = h;
      p = &r;
      p->x = x2;
      p->y = y;
      p->w = w2;
      p->h = h2;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[2], gStatRows[layout_idx].v[3], mode);
      copy_item_label(item, D_800A4C38);
      item->id = 1;
      gItem = item;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[4], gStatRows[layout_idx].v[5], mode);
      copy_item_label(item, D_800A4C40);
      {
      s16 next_y = y + hh + 1;
      item->id = 2;
      p->x = x2;
      p->y = next_y;
      p->w = w2;
      p->h = h2;
      }
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[2], gStatRows[layout_idx].v[3], mode);
      copy_item_label(item, D_800A4C48);
      item->id = 3;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[4], gStatRows[layout_idx].v[5], mode);
    }
    else
    {
      Rect *p;
      s16 horizontal_height;
      s32 hw = w / 2;
      s16 w2 = hw - 1;
      s16 y2 = y;
      p = &r;
      p->x = x;
      p->y = y2;
      horizontal_height = h;
      p->w = w2;
      p->h = horizontal_height;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[2], gStatRows[layout_idx].v[3], mode);
      copy_item_label(item, D_800A4C38);
      item->id = 1;
      gItem = item;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[4], gStatRows[layout_idx].v[5], mode);
      copy_item_label(item, D_800A4C40);
      item->id = 2;
      p->x = x + hw + 1;
      p->y = y;
      p->w = w2;
      p->h = horizontal_height;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[2], gStatRows[layout_idx].v[3], mode);
      copy_item_label(item, D_800A4C48);
      item->id = 3;
      item = createMenuObject(p, 0, gStatRows[layout_idx].v[4], gStatRows[layout_idx].v[5], mode);
    }
      copy_item_label(item, D_800A4C50);
      item->id = 4;
      break;

  }

  if (!(mode != 0))
  {
    return;
  }
  if (!(skip_footer == 0))
  {
    return;
  }
  {
    r = D_8009FFD8;
    item = createMenuObject(&r, 5, gStatRows[layout_idx].v[6], gStatRows[layout_idx].v[7], 2);
    copy_item_label(item, D_800A4C58);
    item->id = (mode * 2) | 1;
    {
      extern u8 D_8009FFDA[];
#ifdef PORT
      r = *((Rect *) (D_8009FFDA - 2));
#else
      r = *((Rect *) ((u32)D_8009FFDA - 2U));
#endif
    }
    if ((gObj->mode == 2) && (gObj->flags & 1))
    {
      r.x += 0x18;
      r.w -= 0x30;
    }
    item = createMenuObject(&r, 0, gStatRows[layout_idx].v[8], gStatRows[layout_idx].v[9], 2);
    copy_item_label(item, D_800A4C60);
    item->id = (mode * 2) + 2;
  }
}
