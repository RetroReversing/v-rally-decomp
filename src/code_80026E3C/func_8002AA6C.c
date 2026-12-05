#include "common.h"

typedef struct
{
  char *name;
  s32 val;
  u8 id;
  u8 pad[3];
} NameEnt;
extern NameEnt gNameLookupTable[];

/* Copies the next token from text (up to a space, tab, comma, CR, '#', or a "//" comment)
   into a 16-char buffer, then looks it up in gNameLookupTable (ended by id 0xFF).
   Returns the table index + 1 on a match, or 0 if the token is not in the table. */
s32 lookupNameToken(char *text, char *textEnd)
{
  char *lookAhead;
  char *bufEnd;
  char tokenBuf[0x11];
  char *bufChar;
  char *tableChar;
  s32 ch;
  s32 tableIdx;
  char *outPtr;
  s32 hashChar = 0x23;
  s32 slashChar = 0x2F;

  outPtr = tokenBuf;
  bufEnd = tokenBuf + 0x11;
  lookAhead = text + 1;
  for (;;)
  {
    ch = *text;
    if ((ch == 0x20) || (ch == 9))
    {
      *outPtr = 0;
      goto done;
    }
    if ((ch == 0x2C) || (ch == 0xD))
    {
      *outPtr = 0;
      goto done;
    }
    if (ch == hashChar)
    {
      *outPtr = 0;
      goto done;
    }
    if (ch == slashChar)
    {
      if ((lookAhead < textEnd) && ((*lookAhead) == ch))
      {
        *outPtr = 0;
        goto done;
      }
    }
    if (text >= textEnd)
    {
      *outPtr = 0;
      goto done;
    }
    lookAhead++;
    *outPtr = *text;
    outPtr++;
    text++;
#ifdef PORT
    if (outPtr < bufEnd)
#else
    if (((s32) outPtr) < ((s32) bufEnd))
#endif
    {
      continue;
    }
    goto done;
  }

done:
  tableIdx = 0;
  if (gNameLookupTable[0].id != 0xFF)
  {
    do
    {
      bufChar = tokenBuf;
      tableChar = gNameLookupTable[tableIdx].name;
      while ((((*bufChar) == (*tableChar)) && ((*bufChar) != 0)) && ((*tableChar) != 0))
      {
        bufChar++;
        tableChar++;
      }

      {
        s32 mismatch = 1;
        if (*bufChar == 0) mismatch = *tableChar != 0;
        if (mismatch) goto next;
      }
      {
        return tableIdx + 1;
      }
      next:
      tableIdx++;
    }
    while (gNameLookupTable[tableIdx].id != 0xFF);
  }
  return 0;
}
