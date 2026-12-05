#include "common.h"

extern char gOrderState[];
extern char stream_state[];
void *spawnGfxQuadObject(s32, s32);

/* Creates a node from src in the stream's pool, makes it the current order-state object, and sets its flag bit 0x4. */
/* Spawns a gfx quad object from srcObj in the stream pool, makes it the current order-state object, and sets its 0x4 flag. */ void orderStateSpawnFromSource(s32 srcObj)
{
  s32 i;
  void *newObj;
  void *pool;
  s32 flags;

  i = 1;
  do {
    i++;
  } while ((u8) i < 0xD);
  i++;
  pool = *((void **) (stream_state + 0x5A7A));
  newObj = spawnGfxQuadObject(*((s32 *) ((char *) pool + 0x10)), srcObj);
  flags = *((s32 *) ((char *) newObj + 0xC));
  *((void **) (gOrderState + 0x18)) = newObj;
  *((s32 *) ((char *) newObj + 0xC)) = flags | 4;
}
