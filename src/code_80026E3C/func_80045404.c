#include "common.h"

#define FIELD32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define FIELD16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define FIELD8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#ifdef PORT
#define ADDR_OF(x) ((uintptr_t)(x))
#else
#define ADDR_OF(x) ((u32)(x))
#endif
void strCpy(void *, s32, s32);
extern u8 gSkipWeightScale;
extern u8 *gRecords;

/* Inserts a race record into the 16-byte entry table of the current group. The entry's
 * weight comes from the record's length field when the group flag is set, scaled by 3/2
 * unless gSkipWeightScale is set. The table is kept in weight order by sliding larger
 * entries down, using a 16-byte temporary and overlap-safe word copies. */
void insertRaceRecord(u32 weightIn, u8 *recs, s8 kind, s32 payload, u8 flags, s32 slot)
{
  u32 tmpEntry[4];
  u8 *revDst;
  u8 *segEnd;
  u8 *srcEnd;
  u8 *fwdSrc;
  u8 *revSrc;
  u8 *dstEnd;
  u8 *fwdSrc2;
  u8 *tmpEnd;
  u8 *backDst;
  u8 *fwdDst;
  u8 *fwdDst3;
  u8 *backSrc;
  u8 *group;
  u8 *cur;
  u8 *newEntry;
  u8 *tmpBase;
  s32 ofs;
  s32 ofsAgain;
  s32 left;
  s32 left2;
  s32 countRev;
  s32 countFwd;
  s32 countLast;
  u8 again = 1;
  s32 off;
  s32 pass;
  u32 idx;
  u32 word;
  u32 word2;
  u32 word3;
  u32 recLen;
  u32 recLen2;
  u32 weight;
  void *entry;
  void *hdr;
  void *rec;

  weight = weightIn;
  idx = FIELD16(gRecords, 0x22);
  ofs = idx << 6;
  hdr = recs + ((int) (ofs + 0x2C));
  entry = hdr + 0x30;
  if (FIELD16(gRecords, 0x2C) & 0x4000)
  {
    rec = recs + ofs;
    if (FIELD8(rec, 0x38) != 0)
    {
      recLen = FIELD32(rec, 0x2C);
      if (recLen > (0xBU - 1))
      {
        weight = recLen - 3;
      }
    }
    else
    {
      recLen2 = FIELD32(rec, 0x2C);
      if (recLen2 >= 0x1FU)
      {
        weight = recLen2 - 0xA;
      }
    }
  }
  if (gSkipWeightScale == 0)
  {
    if (pass)
    {
      FIELD32(entry, 0) = (u32) (((u32) (weight * 3)) >> 1);
    }
    else
    {
      FIELD32(entry, 0) = (u32) (((u32) (weight * 3)) >> 1);
    }
  }
  else
  {
    FIELD32(entry, 0) = weight;
  }
  strCpy(entry + 6, payload, ofs);
  ofsAgain = idx << 6;
  FIELD8(entry, 0xC) = 1;
  FIELD8(entry, 0x4) = kind;
  FIELD8(entry, 0x5) = flags;
  FIELD8(entry, 0xA) = (s8) slot;
  FIELD8(entry, 0xB) = (u8) FIELD8(recs + ofsAgain, 0x37);
  if (again & 0xFF)
  {
    group = recs + (ofsAgain + 0x2C);
    tmpEnd = (u8 *)(tmpEntry + 4);
    do
    {
      again = 0;
      pass = 3;
      newEntry = group + 0x30;
      off = 0x20;
      loop_15:
      cur = group + off;

      if ((((u32) FIELD32(newEntry, 0)) < ((u32) FIELD32(cur, 0))) ^ 0)
      {
        fwdDst = (u8 *) tmpEntry;
        srcEnd = cur + 0x10;
        again = 1;
        if ((ADDR_OF(fwdDst) < ADDR_OF(srcEnd)) & (ADDR_OF(cur) < ADDR_OF(fwdDst)))
        {
          revDst = (u8 *)(tmpEntry + 4);
          left = 4;
          do
          {
            do
            {
              srcEnd -= 4;
              revDst -= 4;
              left -= 1;
              FIELD32(revDst, 0) = FIELD32(srcEnd, 0);
            }
            while (left != 0);
          }
          while (0);
          segEnd = newEntry + 0x10;
        }
        else
        {
          fwdSrc2 = cur;
          left2 = 4;
          do
          {
            word = FIELD32(fwdSrc2, 0);
            fwdSrc2 += 4;
            do
            {
              left2 -= 1;
              FIELD32(fwdDst, 0) = word;
              fwdDst += 4;
            }
            while (0);
          }
          while (left2 != 0);
          segEnd = newEntry + 0x10;
        }
        if ((ADDR_OF(cur) < ADDR_OF(segEnd)) & (ADDR_OF(newEntry) < ADDR_OF(cur)))
        {
          revSrc = segEnd;
          dstEnd = cur + 0x10;
          countRev = 4;
          do
          {
            revSrc -= 4;
            dstEnd -= 4;
            countRev -= 1;
            FIELD32(dstEnd, 0) = FIELD32(revSrc, 0);
          }
          while (countRev != 0);
        }
        else
        {
          fwdSrc = newEntry;
          fwdDst3 = cur;
          countFwd = 4;
          do
          {
            word2 = FIELD32(fwdSrc, 0);
            fwdSrc += 4;
            countFwd -= 1;
            FIELD32(fwdDst3, 0) = word2;
            fwdDst3 += 4;
          }
          while (countFwd != 0);
        }
        tmpBase = (u8 *) tmpEntry;
        if ((ADDR_OF(newEntry) < ADDR_OF(tmpEnd)) & (ADDR_OF(tmpBase) < ADDR_OF(newEntry)))
        {
          backSrc = tmpEnd;
          backDst = newEntry + 0x10;
          countLast = 4;
          do
          {
            backSrc -= 4;
            backDst -= 4;
            countLast -= 1;
            FIELD32(backDst, 0) = FIELD32(backSrc, 0);
          }
          while (countLast != 0);
          newEntry -= 0x10;
        }
        else
        {
          backSrc = tmpBase;
          backDst = newEntry;
          countLast = 4;
          do
          {
            word3 = FIELD32(backSrc, 0);
            backSrc += 4;
            countLast -= 1;
            FIELD32(backDst, 0) = word3;
            backDst += 4;
          }
          while (countLast != 0);
          goto block_36;
        }
      }
      else
      {
        block_36:
        newEntry -= 0x10;

      }
      pass -= 1;
      off -= 0x10;
      if (pass != 0)
      {
        goto loop_15;
      }
    }
    while (again & 0xFF);
  }
}
