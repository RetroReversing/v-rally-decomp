#include "common.h"

void viewDrawShadedBarCmd(s32, void *, u16 *, s32, s32, s32, s32, s32, s32);
void draw_palette_sprite(void *, s16, s16, void *);
typedef struct 
{
  u8 p[6];
  u16 x;
  u16 y;
} Image;
typedef struct 
{
  Image *image;
} ImageRef;
typedef struct 
{
  s32 p;
  ImageRef *b;
} TileRef;
typedef struct Node
{
  void *next;
  u8 p[0x24];
  Image *img;
} Node;
typedef struct 
{
  u8 p[12];
  void *list;
  u8 z[0x21a];
  s8 ix;
} HudState;
typedef struct { u8 f; u8 pad[39]; } RecordEntry;
typedef struct { u8 pad[0x48]; RecordEntry e[4]; } RecordTable;
extern HudState *gSelectState;
extern u8 sHudSlotTileIndex[];
extern u8 D_800A1681;
extern u8 gOrderState[];
extern u8 stream_state[];
extern RecordTable *gRecords;
extern u8 D_800A57B4[];
/* Draws the HUD position icons: walks the node list (8 slots), drawing each slot's tile at
 * its node position. Slots 5 and 6 use a special tile when the record flag 16 is set. */
void hudDrawPositionIcons(void)
{
  u8 idx = 0;
  char slotIdx5;
  Node *node = gSelectState->list;
  u8 *slotTileIdx = sHudSlotTileIndex;
  TileRef **tileTable = (TileRef **) (gOrderState + 0x87f8);
  Image *img;
  short tileSel;
  u16 rect[4];
  TileRef **tilePick;
  short rectH;
  do
  {
    img = node->img;
    if (((idx & 255) == 6) && (gRecords->e[gSelectState->ix].f & 16))
    {
      tileSel = D_800A1681;
      goto draw;
    }
    if (((idx & 255) == 5) && (gRecords->e[gSelectState->ix].f & 16))
    {
      tileSel = slotTileIdx[0];
      rect[0] = (img->x + tileTable[slotTileIdx[slotIdx5 = 5]]->b->image->x) + 16;
      rect[1] = img->y;
      #ifdef PORT
      tilePick = tileTable + tileSel;
#else
      tilePick = (TileRef **)(tileSel * 4 + (u32)tileTable);
#endif
      rect[2] = (*tilePick)->b->image->x;
      rectH = (*tilePick)->b->image->y;
      rect[3] = rectH;
      draw_palette_sprite((void *)(((unsigned char *)node + 4)), (s16)(rect[0] - 12), (s16)(img->y + 6), (void *)(D_800A57B4));
      viewDrawShadedBarCmd(*((s32 *) (stream_state + 0x1032a)), (*tilePick)->b->image, rect, 0, 255, 255, 255, 255, 0);
      tileSel = slotTileIdx[5];
    }
    else
    {
      tileSel = sHudSlotTileIndex[idx & 255];
    }
    draw:
    rect[0] = img->x;

    rect[1] = img->y;
    rect[2] = tileTable[tileSel]->b->image->x;
    rect[3] = tileTable[tileSel]->b->image->y;
    viewDrawShadedBarCmd(*((s32 *) (stream_state + 0x1032a)), tileTable[tileSel]->b->image, rect, 0, 255, 255, 255, 255, 0);
    node = node->next;
    idx++;
  }
  while ((idx & 255) < 8);
}
