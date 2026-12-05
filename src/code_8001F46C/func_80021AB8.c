#include "common.h"

#define P21 gRecords
typedef struct 
{
  s32 x[10];
} Block21;
extern u8 *gRecords;
void addCarRecordDistance(void);
void list_for_each(s32, void (*)(void));
void records_restore_from_order(void);
void recordGlyphPack(s32);
void saveRaceToPak(void);
static inline Block21 *inline_fn()
{
  return (Block21 *) (P21 + 0x6c);
}

/* Restores the four 40-byte record blocks (at +0x44, +0x6c, +0x94, +0xbc) from
 * the copies taken before the last change, then rebuilds the glyphs for the
 * first four records. Does nothing once the state is 7. */
void restoreRaceRecordBackups(s32 list)
{
  Block21 backupA;
  Block21 backupB;
  Block21 backupC;
  Block21 backupD;
  Block21 *dst;
  Block21 *src;
  Block21 *tmp;
  Block21 *savedC;
  int slot0;
  Block21 *dstC;
  int slot2;
  Block21 *t;
  if ((*((u16 *) (P21 + 0x1e))) == 7)
  {
    return;
  }
  slot2 = 2;
  if (list)
  {
    list_for_each(list, addCarRecordDistance);
  }
  if (*((u16 *) (P21 + 0x1e)))
  {
    backupA = *((Block21 *) ((0, P21 + 0x44)));
    backupB = *inline_fn();
    backupC = *((Block21 *) (P21 + 0x94));
    backupD = *((Block21 *) (P21 + 0xbc));
    slot0 = 0;
    records_restore_from_order();
    recordGlyphPack(slot0);
    recordGlyphPack(1);
    recordGlyphPack(slot2);
    recordGlyphPack(3);
    dst = (Block21 *) (P21 + 0x44);
    src = &backupA;
    tmp = src;
    t = tmp;
    *dst = *t;
    dst = inline_fn();
    src = &backupB;
    tmp = src;
    t = tmp;
    *dst = *t;
    dstC = (Block21 *) (P21 + 0x94);
    savedC = &backupC;
    dst = dstC;
    src = savedC;
    tmp = src;
    t = tmp;
    *dst = *t;
    dst = (Block21 *) (P21 + 0xbc);
    src = &backupD;
    tmp = src;
    t = tmp;
    *dst = *t;
    saveRaceToPak();
  }
}
