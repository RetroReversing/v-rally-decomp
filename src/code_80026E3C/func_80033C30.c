#include "common.h"

/* Updates the two fade counters at obj->state (+0x174, +0x178) from the sum of the two
 * words at obj->src (+0x10, +0x14). A large sum raises the counter towards 250 and
 * subtracts it from the matching byte of out (+4, +5), floored at zero; a small sum
 * lets the counter decay by 1 down to 6. */
/* Updates two fade counters from the sum of two source words: a large sum raises them towards 250 and subtracts from the out bytes; a small sum lets them decay to 6. */ void updateFadeCounters(void *obj, void *out)
{
  s32 sumWords;
  s32 fade5;
  s32 fade4;
  s32 adjusted4;
  s32 adjusted5;
  void *srcWords;
  void *fadeState;

  srcWords = *((void **) (((char *) obj) + 0x54));
  fadeState = *((void **) (((char *) obj) + 0x60));
  fade5 = *((s32 *) (((char *) fadeState) + 0x178));
  fade4 = *((s32 *) (((char *) fadeState) + 0x174));
  sumWords = *((s32 *) (((char *) srcWords) + 0x10)) + *((s32 *) (((char *) srcWords) + 0x14));
  if (sumWords >= 0x5DD)
  {
    fade4 += (fade4 < 0xFA);
    adjusted4 = *((u8 *) (((char *) out) + 4)) - fade4;
    *((u8 *) (((char *) out) + 4)) = (u8) (adjusted4 & (~adjusted4 >> 0x1F));
  }
  else
  {
    fade4 -= (fade4 >= 6);
  }
  if (sumWords < (-0x5DC))
  {
    fade5 += (fade5 < 0xFA);
    adjusted5 = *((u8 *) (((char *) out) + 5)) - fade5;
    *((u8 *) (((char *) out) + 5)) = (u8) (adjusted5 & (~adjusted5 >> 0x1F));
  }
  else
  {
    fade5 -= (fade5 >= 6);
  }
  *((s32 *) (((char *) (*((void **) (((char *) obj) + 0x60)))) + 0x178)) = fade5;
  *((s32 *) (((char *) (*((void **) (((char *) obj) + 0x60)))) + 0x174)) = fade4;
}
