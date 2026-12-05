#include "common.h"

extern void memcpy(void *, void *, s32);
extern u8 D_8009CEE9[];
extern u8 gScriptCmdFlagMask;
extern void (*gScriptCmdTable[])(void *);
typedef struct 
{
  s8 text[68];
  s32 number;
  u8 numeric;
  u8 pad[3];
} Token;
typedef struct
{
  void (*fn)(void *);
  u8 unk4;
  u8 flags;
  u8 pad[6];
} CmdEntry;

/* Where token n is written: the console's compiler kept tokens[] right after buf[] on its stack, and the matched
 * code reaches it from buf; a port's compiler lays its stack out its own way, so it writes tokens[n] itself. */
#if defined(PORT) || defined(PORT_WASM)
#define TOKEN_AT(n) ((s8 *) &tokens[n])
#define TOKEN_AT_INT(n) ((s8 *) &tokens[n])
#else
#define TOKEN_AT(n) ((s8 *) (tokBuf + (n) * 76) + 72)
#define TOKEN_AT_INT(n) ((s8 *) (((n) * 76) + (s32) tokBuf) + 72)
#endif

/* Parses one command line of script text starting at `text` (stops at `lineEnd`):
 * splits it into up to 26 comma/space separated tokens (numbers, hex 0x.. or
 * quoted strings, stored in tokens[1..]; tokens[0].number holds the count), then
 * calls the command's handler when its flag bit is set. cmdId is the 1-based
 * command index. Always returns 1. */
s32 parseScriptCommandLine(s32 cmdId, s8 *text, s8 *lineEnd)
{
  s8 tokBuf[72];
  Token tokens[26];
  s16 tokIdx;
  s16 len;
  u8 isNeg;
  u8 isHex;
  s16 isQuoted;
  u32 sepFlag;
  s32 command;
  cmdId--;
  command = cmdId;
  while (((((((*text) != 32) & ((*text) != 9)) && (((*text) != 44) & ((*text) != 13))) && ((*text) != 35)) && (!((((*text) == 47) && ((text + 1) < lineEnd)) && (text[1] == 47)))) && (text < lineEnd))
  {
    text++;
  }

  tokIdx = 1;
  {
    register s32 comma = 44;
    register s32 quote = 34;
    do
    {
      s8 *skip = text;
      while ((((*skip) == 32) | ((*skip) == 9)) || ((*skip) == comma))
      {
        if (skip >= lineEnd)
        {
          break;
        }
        skip++;
      }

      text = skip;
      if (((*text) == 35) || ((((*text) == 47) && ((text + 1) < lineEnd)) && (text[1] == 47)))
      {
        break;
      }
      if (((*text) == 13) | (text >= lineEnd))
      {
        break;
      }
      if ((((u8) ((*text) - 48)) < 10) || ((*text) == 45))
      {
        isNeg = (*text) == 45;
        text += isNeg;
        tokens[tokIdx].number = 0;
        tokens[tokIdx].numeric = 1;
        isHex = 0;
        if (((*text) == 48) && (text[1] == 88))
        {
          tokBuf[0] = *text;
          tokBuf[1] = text[1];
          isHex = 1;
          text += 2;
        }
        len = 0;
        do
        {
          if (((((*text) == 13) || (((*text) == 32) | ((*text) == 9))) || (sepFlag = (*text) == comma)) || (!(text < lineEnd)))
          {
            if (isHex)
            {
              tokBuf[len + 2] = 0;
            }
            else
            {
              tokBuf[len] = 0;
            }
            break;
          }
          if (isHex)
          {
            if (((u8) ((*text) - 48)) >= 10)
            {
              tokens[tokIdx].number = ((tokens[tokIdx].number * 16) + (*text)) - 55;
            }
            else
            {
              tokens[tokIdx].number = ((tokens[tokIdx].number * 16) + (*text)) - 48;
            }
            tokBuf[len + 2] = *text;
          }
          else
          {
            tokens[tokIdx].number = ((tokens[tokIdx].number * 10) + (*text)) - 48;
            tokBuf[len] = *text;
          }
          len++;
          text++;
        }
        while (len < 11);
        if (isNeg)
        {
          tokens[tokIdx].text[0] = 45;
          tokens[tokIdx].number = -tokens[tokIdx].number;
          if (isHex)
          {
            #ifdef PORT
memcpy(TOKEN_AT(tokIdx), tokBuf + 1, len + 4);
#else
memcpy(TOKEN_AT_INT(tokIdx), tokBuf + 1, len + 4);
#endif
          }
          else
          {
            #ifdef PORT
memcpy(TOKEN_AT(tokIdx), tokBuf + 1, len + 2);
#else
memcpy(TOKEN_AT_INT(tokIdx), tokBuf + 1, len + 2);
#endif
          }
        }
        else
          if (isHex)
        {
          #ifdef PORT
memcpy(TOKEN_AT(tokIdx), tokBuf, len + 3);
#else
memcpy(TOKEN_AT_INT(tokIdx), tokBuf, len + 3);
#endif
        }
        else
        {
#ifdef PORT
          memcpy(TOKEN_AT(tokIdx), tokBuf, len + 1);
#else
          memcpy(TOKEN_AT_INT(tokIdx), tokBuf, len + 1);
#endif
        }
      }
      else
      {
        isQuoted = (*text) == 34;
        text += isQuoted;
        tokens[tokIdx].numeric = 0;
        for (len = 0; len < 65; len++)
        {
          if (isQuoted)
          {
            if ((*text) == 34)
            {
              tokBuf[len] = 0;
              text++;
              break;
            }
          }
          else
          {
            if (((((*text) == 13) || (((*text) == 32) | ((*text) == 9))) || (sepFlag = (*text) == comma)) || (!(text < lineEnd)))
            {
              tokBuf[len] = 0;
              break;
            }
          }
          tokBuf[len] = *(text++);
        }
#ifdef PORT
        memcpy(TOKEN_AT(tokIdx), tokBuf, len + 1);
#else
        memcpy(TOKEN_AT_INT(tokIdx), tokBuf, len + 1);
#endif
      }
      tokIdx++;
    }
    while (tokIdx < 27);
    tokens[0].number = tokIdx - 1;
    if (D_8009CEE9[cmdId * 12] & gScriptCmdFlagMask)
    {
      gScriptCmdTable[cmdId * 3](tokens);
    }
  }
  return 1;
}
