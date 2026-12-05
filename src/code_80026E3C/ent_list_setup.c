#include "common.h"

typedef struct Obj356
{
#ifdef PORT
  void *x;
#else
  s32 x;
#endif
  u16 mode;
  s8 b6;
  s8 b7;
  u32 n;
  s32 c;
  void *p;
  void *q;
  f32 f18;
  f32 f1c;
  f32 f20;
  f32 f24;
  f32 f28;
  f32 f2c;
  void *cb;
  void *cb2;
  f32 x38;
  f32 x3c;
  f32 x40;
} Obj356;
typedef struct
{
  char pad[0x118];
  f32 x;
  f32 y;
  f32 z;
} N356;
typedef struct
{
  char pad[0xE];
  u16 hE;
  char pad2[0xE];
  u16 h1E;
} R356;
extern s8 gStreamLastValue;
extern u8 gDarkMode[];
#define gDarkMode gDarkMode[0]
extern s32 gShadeMode;
extern Obj356 *gEntList;
extern N356 *gCamera;
extern R356 *gRecords;
void *getTexturePack(void *, s32);
void scatterListItems(void *);
void fillRandomPlacements(void *);
void buildResultsHudSprites(void *, Obj356 *);
N356 *findObjectById(s32);
void *poolAlloc(s32, s32);
void update_part_scroll(void);
void track_draw_visible_tris(void);
void smoke_update_particles(void);
void emitSpriteQuads(void);

/* Allocates and sets up the per-mode state object (gEntList) for the
 * current game state arg0; mode picks the layout and the work buffers. */
void ent_list_setup(char *arg0)
{
  N356 *ref_node;
  u32 count;
  u16 h1e;

  gEntList = poolAlloc(1, 0x44);
  gEntList->mode = gShadeMode;
  ref_node = findObjectById(1);
  gEntList->f18 = ref_node->x;
  gEntList->f18 = ref_node->y;
  gEntList->f20 = ref_node->z;
  gEntList->f24 = ref_node->x;
  gEntList->f24 = ref_node->y;
  gEntList->f2c = ref_node->z;
  gCamera = ref_node;
  gStreamLastValue = 0;
  switch (gEntList->mode)
  {
    case 0:
      gEntList->x = 0;
      gEntList->p = 0;
      gEntList->q = 0;
      if (gDarkMode == 0)
      {
        gEntList->x38 = *(s32 *) (arg0 + 0x420);
        gEntList->x3c = (f32) -*(s32 *) (arg0 + 0x46C) * 0.1f;
        gEntList->x40 = *(s32 *) (arg0 + 0x4B8);
        buildResultsHudSprites(arg0, gEntList);
      }
      break;
    case 3:
      count = *(s32 *) (arg0 + 0xDC) - 50;
      gEntList->n = count;
      if ((u32) (gDarkMode - 1) < 2 || (h1e = gRecords->h1E) == 5 || (h1e != 0 && h1e < 5))
        gEntList->n = gEntList->n / 3;
      else if (gDarkMode == 3)
        gEntList->n = count >> 2;
      gEntList->b7 = *(s32 *) (arg0 + 0x128);
      gEntList->cb = smoke_update_particles;
      gEntList->x = 0;
      gEntList->cb2 = emitSpriteQuads;
      gEntList->p = poolAlloc(1, gEntList->n * 20);
      if (gRecords->hE == 2)
      {
        gEntList->q = poolAlloc(1, gEntList->n * 20);
        fillRandomPlacements(gEntList->p);
        fillRandomPlacements(gEntList->q);
      }
      else
      {
        gEntList->q = 0;
        fillRandomPlacements(gEntList->p);
      }
      break;
    case 4:
      {
      u32 c4 = *(u32 *) (arg0 + 0x174);
      gEntList->n = c4;
      if ((u32) (gDarkMode - 1) < 2)
        gEntList->n = c4 >> 1;
      else if (gDarkMode == 3)
        gEntList->n = c4 >> 2;
      }
      gEntList->c = *(s32 *) (arg0 + 0x1C0);
      gEntList->b6 = *(s32 *) (arg0 + 0x20C);
      gEntList->b7 = *(s32 *) (arg0 + 0x258);
#ifdef PORT
      gEntList->x = getTexturePack(arg0 + 0x260, 0);
#else
      gEntList->x = (s32) getTexturePack(arg0 + 0x260, 0);
#endif
      gEntList->cb = update_part_scroll;
      gEntList->cb2 = track_draw_visible_tris;
      gEntList->p = poolAlloc(1, gEntList->n * 8);
      if (gRecords->hE == 2)
      {
        gEntList->q = poolAlloc(1, gEntList->n * 8);
        scatterListItems(gEntList->p);
        scatterListItems(gEntList->q);
      }
      else
      {
        gEntList->q = 0;
        scatterListItems(gEntList->p);
      }
      break;
    default:
      gEntList->x = 0;
      gEntList->p = 0;
      gEntList->q = 0;
      break;
  }
}
