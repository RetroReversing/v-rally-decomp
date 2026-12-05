#include "common.h"

#ifdef PORT
extern u8 *gRecords;
#else
extern int gRecords;
#endif
s32 selectResetText();
s32 recordGlyphPack();
s32 saveRaceToPak();
extern void *gSelectState;
extern char stream_state[];
extern s32 selectSetEntryCode;
extern s32 drawSelectEntry;

/* Adds a signed byte to a base index. */
#ifdef PORT
static inline char *addSignedIndex(char *base, s8 index)
#else
static inline int addSignedIndex(int base, s8 index)
#endif
{
  return base + index;
}

/* Select setup from a stream record: if the record's type (+2) is 5, packs the glyph for the select
 * index at +0x228 and saves the race to the pak. Then resets the select text, clears the flags at
 * +0x245 and +0x24D, and installs the two select callbacks at +0x288 and +0x28C. */
s32 selectResetFromStream(s32 arg0, s32 arg1)
{
  void *select;
  void *select2;
  if ((*((s16 *) (((char *) (*((void **) (stream_state + 0x325A)))) + 2))) == 5)
  {
    recordGlyphPack(*((u8 *) (((char *) addSignedIndex(gRecords, *((s8 *) (((char *) gSelectState) + 0x228)))) + 0x32)));
    saveRaceToPak();
  }
  selectResetText(arg0, arg1);
  select = gSelectState;
  *((s8 *) (((char *) select) + 0x245)) = 0;
  select2 = gSelectState;
  *((s32 **) (((char *) select) + 0x288)) = &selectSetEntryCode;
  *((s32 **) (((char *) select) + 0x28C)) = &drawSelectEntry;
  *((s8 *) (((char *) select2) + 0x24D)) = 0;
  return 0;
}
