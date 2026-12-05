#include "common.h"

#define F64_TO_U32(out,val,threshold) {f64 d=(val);if(!((threshold)<=d))out=(s32)d;else out=(s32)(d-(threshold))|0x80000000;}
extern s32 poolGetItem(s32, u16);
s32 fontTextWidth(void *, void *, u8, f32, u8);
extern void drawMenuBoxEdges(s32, s32, s32, s32, s32);
extern void drawQuadEdges(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 gGameState[];
extern u8 stream_state[];
extern s32 D_800ADF80;
extern u8 D_80000002[];
extern u8 D_80000004[];
extern u8 *gSelectState;
extern f64 D_800A55E8;
extern f64 D_800A55F0;
extern f64 D_800A55F8;
extern f64 D_800A5600;
extern f64 D_800A5608;
extern f64 D_800A5610;
extern f64 D_800A5618;
extern f64 D_800A5620;
extern f64 D_800A5628;
extern f64 D_800A5630;
extern f64 D_800A5638;

typedef struct MenuListSub
{
  struct MenuListSub *next;
  u16 fontId;
  u8 pad6[4];
  s8 tableIdx;
  u8 pad11[5];
  f32 width;
  f32 height;
} MenuListSub;

typedef struct MenuListItem
{
  u8 pad0[8];
  u16 fontId;
  s16 x;
  u16 y;
  s8 tableIdx;
  u8 pad15[5];
  f32 scale;
  u8 pad24[16];
  MenuListSub *subs;
  u8 pad44[33];
  u8 subCount;
} MenuListItem;

typedef struct SelectBar
{
  u16 x;
  u16 y;
  f32 value;
  u8 index;
} SelectBar;

extern SelectBar *gSelectBuffer;

#ifdef PORT
#define ID_PTR(x) ((void *)(uintptr_t)(x))
#else
#define ID_PTR(x) ((void *)(x))
#endif

/* Draws one row of the menu list box for `item` (a list entry with its own
 * font, position and value bar). mode 0 draws the bar for the main item at
 * gSelectBuffer; any other mode draws the bar for the selected sub-entry and
 * places the box according to the menu layout bytes at gSelectState+0x238/0x239. */
void drawMenuItemBox(MenuListItem *item, s32 mode)
{
  u32 scratch[2];
  s32 result;
  s32 font;
  u32 boxheight;
  u8 *table;
  s32 x;
  s32 xend;
  s32 top;
  s32 extent;
  s32 gap;
  s32 height;
  s32 y;
  s32 center;
  s32 offset;
  s32 width = 0;
  u32 h;
  u32 c;
  u32 w;
  u8 i;
  u8 count;
  u32 subHeight;
  MenuListSub *node;

  font = poolGetItem(*((s32 *) (stream_state + 0x807A)), item->fontId);
  table = gSelectState + (item->tableIdx * 2);
  result = fontTextWidth((void *)(gSelectState + ((table[0xd0] * 4) + 0xe4)), ID_PTR(font), table[0xd1], item->scale, 0);
  extent = result + 24;
  offset = item->x;
  do {center=offset; if(offset<0){offset=0;center=-center-result;}} while(0); offset=center;
  x = offset - 12;
  xend = x + extent;
  top = item->y - 8;
  boxheight = 32;
  drawQuadEdges(D_800ADF80, (u16) x, (u16) top, (u16) x, (u16) (top + boxheight), (u16) xend, (u16) (top + boxheight), (u16) xend, (u16) top);
  if (!(mode & 255))
  {
    gap = gSelectBuffer->x - xend;
    F64_TO_U32(w, (((f64) gSelectBuffer->value) - D_800A55E8) * D_800A55F0, D_800A55F8);
    width = w;
    {f64 d=((f64) gSelectBuffer->value) * D_800A5600;if(!(D_800A5608<=d))h=(s32)d;else {h=(s32)(d-D_800A5608);h|=0x80000000;}}
    height = h;
    { SelectBar *p = gSelectBuffer; u32 n = p->index; y = p->y + ((*((u16 *) (*((u8 **) (stream_state + 0x32F2)) + 34))) * n); }
    F64_TO_U32(c, (double) (((f64) ((u16) y)) + (((f64) ((u16) height)) * D_800A5610)), D_800A5618);
    drawMenuBoxEdges(D_800ADF80, (u16) (x + extent), (u16) (top + (boxheight >> 1)), (u16) ((gap + (x + extent)) - 4), (u16) c);
    drawQuadEdges(D_800ADF80, (u16) (gSelectBuffer->x - 3), (u16) (y - 3), (u16) (gSelectBuffer->x - 3), (u16) ((y + height) + 2), (u16) ((gSelectBuffer->x + width) + 2), (u16) ((y + height) + 2), (u16) ((gSelectBuffer->x + width) + 2), (u16) (y - 3));
  }
  else
  {

    gap = 356 - xend;
    i = 0;
    count = item->subCount;
    node = item->subs;
    if (count)
    {
      do
      {
        if (i == gSelectState[0x239])
        {
          font = poolGetItem(*((s32 *) (stream_state + 0x807A)), node->fontId);
          table = gSelectState + (node->tableIdx * 2);
          width = fontTextWidth((void *)(gSelectState + ((table[0xd0] * 4) + 0xe4)), ID_PTR(font), table[0xd1], node->width, 0);
          break;
        }
        ++i;
        node = node->next;
      }
      while (i < count);
    }
    F64_TO_U32(subHeight, ((f64) node->height) * D_800A5620, D_800A5628);
    height = subHeight;
    if (gSelectState[0x238] == 0)
    {
      y = (gSelectState[0x239] * 20) + 280;
    }
    else
      if (gSelectState[0x238] == 1)
    {
      if (x || boxheight)
      {
        y = (gSelectState[0x239] * 20) + 260;
      }
      else
      {
        y = (gSelectState[0x239] * 20) + 260;
      }
    }
    else
    {
      y = (gSelectState[0x239] * 20) + 292;
    }
    F64_TO_U32(c, ((f64) ((u16) y)) + (((f64) ((u16) height)) * D_800A5630), D_800A5638);
    drawMenuBoxEdges(D_800ADF80, (u16) (x + extent), (u16) (top + (boxheight >> 1)), (u16) ((gap + (x + extent)) - 4), (u16) c);
    drawQuadEdges(D_800ADF80, 352, (u16) (y - 4), 352, (u16) ((y + height) + 4), (u16) (width + 360), (u16) ((y + height) + 4), (u16) (width + 360), (u16) (y - 4));
  }
}
