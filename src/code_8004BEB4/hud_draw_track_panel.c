#include "common.h"

typedef struct { s32 a; u8 pad[0x30]; u16 flags; } TextObj;
typedef struct { u8 pad[0x22]; u16 track; } RaceInfo;
typedef struct { u8 pad[0x178]; s32 gfx; } Ctx;
extern TextObj gOverlayRectA;
extern Ctx *gCamera;
extern u8 gLeaderFlag;
extern u8 gOverlayMode;
extern u8 D_800C81FE;
extern u8 D_800C81FF;
extern s8 D_800C8308;
extern s32 gSelectStepHandle;
extern char gIdentityMtx[];
extern s32 D_800D0664;
extern RaceInfo *gRecords;
extern u32 gFrameCounter;
extern u16 D_800B6610[];
extern u16 D_800A1814[];
extern u8 panel_gap;
extern s32 D_800A1798;
extern s32 D_800A5EAC;
extern void *gCarEntryTable;
s32 view_set_rect(s32, s32);
s32 view_get_ctx_id(s32);
s32 *gfx_get_dl(s32);
s32 gfx_set_dl(s32, s32 *);
s32 gfx_push_mtx(s32, s32);
s32 font_draw_text(s32, s32, s16, s32, void *, s32);
s32 fontTextWidth(void *, void *, u8, f32, u8);
s32 view_gfx_setup(s32);
s32 mtx_pool_alloc(void);
Ctx *findObjectById(s32);
void *poolGetItem(s32, s32);
s32 drawEntryQuad(s32, s16, s32, s32, s32);
s32 drawResultsScreenForState(s32);
s32 input_get_buttons(s32);
s32 input_clear_flags(s32, s32);
void guMtxF2L(f32 (*)[4], s32);
void guMtxIdent(void *);
void guOrthoF(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);

/* Track-records HUD panel. Returns 0 when the panel is hidden (or the frame counter is still below 25).
 * While it is up, draws the backing quad and the right-aligned status text, and sets D_800C8308 when
 * a start button dismisses it or the car entry is done. Returns 1 on the record-beaten path. */
s32 hud_draw_track_panel(void)
{
  f32 ortho[4][4];
  s32 list;
  s32 gfx;
  s32 *dl;
  s32 proj_mtx;
  s32 buttons;
  s32 text_w;
  s16 x;
  s32 panel_mode;
  s16 str_x;
  s32 all_set;
  u8 i;
  void *label;
  f32 scale;
  u16 *panel_flags;

  panel_flags = &gOverlayRectA.flags;
  all_set = 0;
  if (*panel_flags & 0x800)
    goto end1;
  gCamera = findObjectById(4);
  view_gfx_setup(gCamera->gfx);
  view_set_rect(gCamera->gfx, gCamera->gfx + 8);
  guMtxIdent(gIdentityMtx);
  gfx = view_get_ctx_id(gCamera->gfx);
  {
#ifdef PORT
    uintptr_t *d = (uintptr_t *)gfx_get_dl(gfx);
    d[0] = 0xDA380003;
    d[1] = (uintptr_t)gIdentityMtx;
    gfx_set_dl(gfx, (s32 *)(d + 2));
#else
    s32 *d = gfx_get_dl(gfx);
    d[0] = 0xDA380003;
    d[1] = (s32)gIdentityMtx;
    gfx_set_dl(gfx, d + 2);
#endif
  }
  proj_mtx = mtx_pool_alloc();
  guOrthoF(ortho, 0.0f, 320.0f, 240.0f, 0.0f, -1.0f, 10.0f, 1.0f);
  scale = 1.0f;
  guMtxF2L(ortho, proj_mtx);
  gfx_push_mtx(gfx, proj_mtx);
  dl = gfx_get_dl(gfx);
#ifdef PORT
  ((uintptr_t *)dl)[0] = 0xDE000000;
  ((uintptr_t *)dl)[1] = (uintptr_t)&D_800A1798;
  gfx_set_dl(gfx, (s32 *)((uintptr_t *)dl + 2));
#else
  dl[0] = 0xDE000000;
  dl[1] = (s32)&D_800A1798;
  gfx_set_dl(gfx, dl + 2);
#endif
  if (gLeaderFlag != 0) {
    if (gFrameCounter == D_800A1814[gRecords->track]) {
      gFrameCounter--;
      buttons = input_get_buttons(0);
      if (buttons & 0x8000) {
        input_clear_flags(0, buttons);
        gFrameCounter++;
      }
      if (D_800C81FF == 2) {
        buttons = input_get_buttons(1);
        if (buttons & 0x8000) {
          input_clear_flags(1, buttons);
          gFrameCounter++;
        }
      }
      drawResultsScreenForState(gfx);
      text_w = fontTextWidth((void *)(&gOverlayRectA), (void *)(&D_800A5EAC), (u8)(1), (f32)(1.0f), (u8)(1));
      list = D_800D0664;
      x = 0x131 - (panel_gap + text_w);
      drawEntryQuad(gfx, x, 0xDA, list, 0);
      font_draw_text(gOverlayRectA.a, gfx, x + panel_gap, 0xDC, &D_800A5EAC, 1);
      return 0;
    }
    panel_mode = gOverlayMode;
    if (panel_mode != 5) {
      if ((panel_mode ^ 2) == 0) {
        text_w = panel_gap + fontTextWidth((void *)((char *)panel_flags - 0x34), (void *)(poolGetItem(gSelectStepHandle, 0xD6)), (u8)(1), (f32)(scale), (u8)(1)) + 0x15;
      } else {
        text_w = panel_gap + fontTextWidth((void *)((char *)panel_flags - 0x34), (void *)(poolGetItem(gSelectStepHandle, 0xD7)), (u8)(1), (f32)(scale), (u8)(1)) + 0x15;
      }
    } else {
      all_set = 1;
      if (D_800C81FE < 8) {
        i = 0;
        do {
          all_set &= -(D_800B6610[i] != 0);
          i++;
        } while ((i < 8) & ((all_set & 0xFF) != 0));
      } else {
        i = 8;
        do {
          all_set &= -(D_800B6610[i] != 0);
          i++;
        } while ((i < 12) & ((all_set & 0xFF) != 0));
      }
      if (!(all_set & 0xFF))
        label = poolGetItem(gSelectStepHandle, 0xD5);
      else
        label = poolGetItem(gSelectStepHandle, 0xD7);
      text_w = panel_gap + fontTextWidth((void *)(&gOverlayRectA), (void *)(label), (u8)(1), (f32)(1.0f), (u8)(1)) + 0x15;
    }
    if (D_800A1814[gRecords->track] > gFrameCounter) {
      s32 box_x, text_x;
      list = D_800D0664;
      box_x = 0x140 - text_w;
      drawEntryQuad(gfx, box_x, 0xDA, list, 0);
      text_x = box_x + panel_gap;
      str_x = text_x;
      panel_mode = gOverlayMode;
      if (panel_mode != 5) {
        if ((panel_mode ^ 2) == 0)
          label = poolGetItem(gSelectStepHandle, 0xD6);
        else
          label = poolGetItem(gSelectStepHandle, 0xD7);
      } else if (!(all_set & 0xFF)) {
        label = poolGetItem(gSelectStepHandle, 0xD5);
      } else {
        label = poolGetItem(gSelectStepHandle, 0xD7);
      }
      font_draw_text(gOverlayRectA.a, gfx, str_x, 0xDC, label, 1);
    }
    buttons = input_get_buttons(0);
    if (buttons & 0x8000) {
      input_clear_flags(0, buttons);
      D_800C8308 = 1;
    }
    if (D_800C81FF == 2) {
      buttons = input_get_buttons(1);
      if (buttons & 0x8000) {
        input_clear_flags(1, buttons);
        D_800C8308 = 1;
      }
    }
end1:
    if (*(u16 *)((char *)gCarEntryTable + 0xC) == *(u16 *)((char *)gCarEntryTable + 0xE))
      D_800C8308 = 1;
    return 1;
  }
  if (gFrameCounter < 25)
    return 0;
  drawResultsScreenForState(gfx);
  panel_mode = gOverlayMode;
  if (panel_mode != 5) {
    if ((panel_mode ^ 2) == 0) {
      text_w = panel_gap + fontTextWidth((void *)((char *)panel_flags - 0x34), (void *)(poolGetItem(gSelectStepHandle, 0xD6)), (u8)(1), (f32)(scale), (u8)(1)) + 0x15;
    } else {
      text_w = panel_gap + fontTextWidth((void *)((char *)panel_flags - 0x34), (void *)(poolGetItem(gSelectStepHandle, 0xD7)), (u8)(1), (f32)(scale), (u8)(1)) + 0x15;
    }
  } else {
    all_set = 1;
    if (D_800C81FE < 8) {
      i = 0;
      do {
        all_set &= -(D_800B6610[i] != 0);
        i++;
      } while ((i < 8) & ((all_set & 0xFF) != 0));
    } else {
      i = 8;
      do {
        all_set &= -(D_800B6610[i] != 0);
        i++;
      } while ((i < 12) & ((all_set & 0xFF) != 0));
    }
    if (!(all_set & 0xFF))
      label = poolGetItem(gSelectStepHandle, 0xD5);
    else
      label = poolGetItem(gSelectStepHandle, 0xD7);
    text_w = panel_gap + fontTextWidth((void *)(&gOverlayRectA), (void *)(label), (u8)(1), (f32)(1.0f), (u8)(1)) + 0x15;
  }
  {
    s32 box_x, text_x;
    s32 d2 = D_800D0664;
    box_x = 0x140 - text_w;
    drawEntryQuad(gfx, box_x, 0xDA, d2, 0);
    text_x = box_x + panel_gap;
    str_x = text_x;
  }
  panel_mode = gOverlayMode;
  if (panel_mode != 5) {
    if ((panel_mode ^ 2) == 0)
      label = poolGetItem(gSelectStepHandle, 0xD6);
    else
      label = poolGetItem(gSelectStepHandle, 0xD7);
  } else if (!(all_set & 0xFF)) {
    label = poolGetItem(gSelectStepHandle, 0xD5);
  } else {
    label = poolGetItem(gSelectStepHandle, 0xD7);
  }
  font_draw_text(gOverlayRectA.a, gfx, str_x, 0xDC, label, 1);
  buttons = input_get_buttons(0);
  if (buttons & 0x8000) {
    input_clear_flags(0, buttons);
    D_800C8308 = 1;
  }
  if (D_800C81FF == 2) {
    buttons = input_get_buttons(1);
    if (buttons & 0x8000) {
      input_clear_flags(1, buttons);
      D_800C8308 = 1;
    }
  }
  if (*(u16 *)((char *)gCarEntryTable + 0xC) == *(u16 *)((char *)gCarEntryTable + 0xE))
    D_800C8308 = 1;
  return 0;
}
