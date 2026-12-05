#include "common.h"

extern u8 stream_state[];

/* Searches the 0x800-entry pointer table at stream_state+0x3902 for an entry
 * whose key at +4 equals key. When found, bumps that entry's byte at +2 and
 * returns it. */
/* Looks up a stream table entry by key (scanning up to 0x800 slots), bumps its use count at +2 when found, and returns that count. */ u8 streamFindAndRetain(s32 key)
{
  u8 *entry;
  u16 slot;
  u8 matched;

  matched = 0;
  slot = 0;
  do {
    entry = *(u8 **) (stream_state + 0x3902 + slot * 4);
    if (entry != NULL) {
      if (*(s32 *) (entry + 4) == key) {
        matched = 1;
      }
    }
    slot++;
  } while (matched == 0 && slot < 0x800);
  if (matched != 0) {
    entry[2] += 1;
  }
  return *(vu8 *)(entry + 2);
}
