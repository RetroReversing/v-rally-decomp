#include "common.h"

s32 al_link_push();
s32 alUnlink();
extern u32 gAudioCacheTick;
extern u32 gAudioCacheTableIndex;
extern char gGameState[];

/* Ages the audio cache list: entries not used since gAudioCacheTick are unlinked and
 * moved to the tail, then the table index is reset and gAudioCacheTick advances. */
/* Ages the audio cache list: nodes not used since gAudioCacheTick move to the tail and the table index resets. */ void audioCacheAge(void)
{
  char pad[8];
  void *nextNode;
  void *node;
  void *tailNode;
  u32 spin;

  spin = 0;
  if (gAudioCacheTableIndex != 0)
  {
    do
    {
      spin += 1;
    } while (spin < gAudioCacheTableIndex);
  }
  node = *((void **) (gGameState + 0x4564));
  if (node != NULL)
  {
    do
    {
      nextNode = *((void **) node);
      if (((*((s32 *) ((char *) node + 0xC))) + 1) < gAudioCacheTick)
      {
        if (*((void **) (gGameState + 0x4564)) == node)
        {
          *((void **) (gGameState + 0x4564)) = nextNode;
        }
        alUnlink(node);
        tailNode = *((void **) (gGameState + 0x4564 + 4));
        if (tailNode != NULL)
        {
          al_link_push(node, tailNode);
          node = nextNode;
        }
        else
        {
          *((void **) (gGameState + 0x4564 + 4)) = node;
          *((void **) node) = NULL;
          *((s32 *) ((char *) node + 4)) = 0;
          node = nextNode;
        }
      }
      else
      {
        node = nextNode;
      }
    } while (node != NULL);
  }
  gAudioCacheTableIndex = 0;
  gAudioCacheTick += 1;
}
