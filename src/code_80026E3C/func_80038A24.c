#include "common.h"

s32 heapFreeBlock();
s32 voicesSetParamsByKey();

/* Tears down the six 12-byte entries of the block at obj->+0x68 (each closed via
 * voicesSetParamsByKey with flag 0), then frees the block. */
/* Tears down the six 12-byte voice entries of the block at owner+0x68 (each closed via voicesSetParamsByKey with flag 0), then frees the block. */ void freeVoiceBlock(void *owner)
{
  u8 *voices;
  u8 i;

  voices = *((u8 **) *((u8 ***) ((char *) owner + 0x68)));
  i = 0;
  do
  {
    voicesSetParamsByKey(voices + i * 12, 0);
    i++;
  }
  while (i < 6);
  heapFreeBlock(voices);
}
