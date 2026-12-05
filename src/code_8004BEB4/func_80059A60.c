#include "common.h"

typedef struct Style
{
  struct Style *next;
  u16 id;
  s16 x;
  s16 y;
  u8 pad0A;
  u8 r;
  u8 g;
  u8 b;
  u8 a;
  u8 pad0F[0x1A - 0xF];
  u8 visible;
  u8 mode;
} Style;
typedef struct Widget
{
  struct Widget *next;
  u8 sub[0x24];
  Style *styles;
  u8 pad2C[0x41 - 0x2C];
  u8 active;
  u8 mode;
  u8 pad43[0x4D - 0x43];
  u8 nstyles;
  u8 useStyleMode;
} Widget;
typedef struct Group
{
  struct Group *next;
  u16 w0;
  u16 w1;
  u8 b8;
  s8 b9;
  u8 active;
} Group;
typedef struct Task
{
  u8 pad[0x10];
  void *arg;
  void (*fn)(void *);
} Task;
typedef struct Menu
{
  Style *styles;
  u8 pad4[4];
  s32 nstyles;
  Widget *widgets;
  u8 pad10[4];
  s32 nwidgets;
  Group *groups;
  u8 pad1C[4];
  s32 ngroups;
  Group *groups2;
  u8 pad28[4];
  s32 ngroups2;
  u8 pad30[0x222 - 0x30];
  s16 f222;
  u8 pad224[0x232 - 0x224];
  u8 f232;
  s8 f233;
  u8 pad234[0x249 - 0x234];
  u8 f249;
  u8 pad24A;
  s8 f24B;
  u8 pad24C;
  u8 f24D;
  u8 pad24E[0x28C - 0x24E];
  void (*callback)(void);
  u8 pad290[0x2BD - 0x290];
  s8 f2BD;
} Menu;
extern u8 *gSelectState;
#define MENU ((Menu *)gSelectState)
extern Task *gMenuTaskSlots[];
extern void *gCamera;
extern u8 stream_state[];
struct N { int p0; struct N *next; int p8; int key; };
extern struct N *findObjectById(int);
extern void stream_draw_entry(void *, s32, s16, s16);
extern void menuDrawSlotStrip(void);
extern void menuDrawSelectEntry(u8 *, s32);
extern void *textObjGet(u32);
extern void *selectGetEntry(u32);
typedef struct { u8 pad0[0xA]; s8 group; } GroupOwner;
extern void group_set_color(GroupOwner *, u8, u8, u8, u8);
extern s32 poolGetItem(s32 *, s32);
typedef struct { u8 p[0xA]; s8 idx; u8 q; u8 t; u8 s; u8 r; u8 pad; f32 w10; f32 f14; u16 h18; } Arg;
void draw_palette_sprite(void *, s16, s16, void *);

/* Picks the current text context from the call slot: slots 0 and 1 use
 * `primary`, slot 4 uses `last`, anything else uses `other`. */
static __inline__ void set_group_ctx(u8 idx,s32 primary,s32 last,s32 other) {
if(idx==0) { gCamera=findObjectById(primary); }
else if(idx==1) { gCamera=findObjectById(primary); }
else if(idx==4) { gCamera=findObjectById(last); }
else { gCamera=findObjectById(other); }
}

/* Per-frame menu draw. Runs the five task slots (skipping slot 1 while
 * MENU->f24D is set), the menu callback, then draws the style sprites, the
 * widget and group text, and counts down the menu timers. */
void drawMenuFrame(void)
{
  u8 i;
  u8 j;
  u8 count;
  s32 entryIdx;
  Style *style;
  Widget *widget;
  Group *group;
  u8 *widgetFlags;
  if (MENU->f232 && (MENU->f233 >= 0))
  {
    stream_draw_entry(findObjectById(0), (u16)MENU->f233, 0, 0);
  }
  if (MENU->f249)
  {
    for (i = 0; i < 5; i++)
    {
      if (gMenuTaskSlots[i] == NULL)
      {
        continue;
      }
      set_group_ctx(i,2,1,1);
      if ((i != 1) || (!MENU->f24D))
      {
        gMenuTaskSlots[(unsigned int) i]->fn(gMenuTaskSlots[i]->arg);
      }
    }
  }
  if (MENU->callback)
  {
    MENU->callback();
  }
  if (MENU->f249 && (MENU->f222 >= 0))
  {
    menuDrawSlotStrip();
  }
  if (MENU->nstyles && MENU->f249)
  {
    count = MENU->nstyles;
    style = MENU->styles;
    for (i = 0; i < count; i++, style = style->next) { if (style->visible) { menuDrawSelectEntry((u8 *)style, style->mode); } }
  }
  if (MENU->nwidgets)
  {
    count = MENU->nwidgets;
    widget = MENU->widgets;
    for (i = 0; i < count; i++, widget = widget->next)
    {
      widgetFlags = (u8 *)widget + 0x41;
      if (*widgetFlags)
      {
        menuDrawSelectEntry(widget->sub, widget->mode);
        if ((!widget->useStyleMode) || widget->mode)
        {
          style = widget->styles;
          for (j = 0; j < widget->nstyles; style = style->next, j++)
          {
            if (style->visible)
            {
              u8 highlight;
              if (widget->useStyleMode) { highlight = style->mode; } else { highlight = widgetFlags[1]; }
              if (highlight)
              {
                group_set_color((GroupOwner *)style, 220, 220, 14, 255);
              }
              else
              {
                group_set_color((GroupOwner *)style, style->r, style->g, style->b, style->a);
              }
              #ifdef PORT
              draw_palette_sprite((void *)((Arg *)style), (s16)(style->x), (s16)((u16)((u16)style->y)), (void *)(uintptr_t)(poolGetItem((s32 *)(uintptr_t)*((s32 *) (stream_state + 0x807A)), style->id)));
#else
              draw_palette_sprite((void *)((Arg *)style), (s16)(style->x), (s16)((u16)((u16)style->y)), (void *)(poolGetItem((s32 *)*((s32 *) (stream_state + 0x807A)), style->id)));
#endif
            }
          }
        }
      }
    }
  }
  if (MENU->ngroups)
  {
    count = MENU->ngroups;
    group = MENU->groups;
    for (i = 0; i < count; i++)
    {
      if (group->active)
      {
        MENU->f24D = 0;
        style = textObjGet(group->b9);
        for (j = 0; j < group->b8; j++, style = style->next)
        {
          menuDrawSelectEntry((u8 *)style, style->mode);
        }
        widget = selectGetEntry(group->w0);
        menuDrawSelectEntry(widget->sub, widget->mode);
        entryIdx = group->w1;
        widget = selectGetEntry((u16)entryIdx);
        menuDrawSelectEntry(widget->sub, widget->mode);
        MENU->f24D = 1;
      }
    }
  }
  if (MENU->ngroups2)
  {
    count = MENU->ngroups2;
    group = MENU->groups2;
    for (i = 0; i < count; i++)
    {
      if (group->active)
      {
        MENU->f24D = 0;
        if (group->b9)
        {
          style = textObjGet(group->b8);
          for (j = 0; j < group->b9; j++, style = style->next)
          {
            menuDrawSelectEntry((u8 *)style, style->mode);
          }
        }
        widget = selectGetEntry(group->w0);
        for (j = 0; j < group->w1; j++, widget = widget->next)
        {
          menuDrawSelectEntry(widget->sub, widget->mode);
        }
        MENU->f24D = 1;
      }
    }
  }
  if (MENU->f24B >= 0)
  {
    MENU->f24B--;
  }
  if ((MENU->f2BD >= 0) && MENU->f249)
  {
    MENU->f249--;
  }
}
