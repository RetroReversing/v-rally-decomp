#include "common.h"

extern u8 *gOutPos;
extern u8 *memcpy(u8 *, u8 *, s32);

/* Appends len bytes from src to the output position gOutPos and advances it. Copies
   whole words first (in reverse when the source and destination overlap), then the
   0-3 leftover bytes through memcpy. */
/* Appends len bytes from src to the output position gOutPos and advances it; copies whole words first (backwards when the regions overlap), then the 0-3 leftover bytes through memcpy. */ s32 appendOutputBytes(u8 *src, u32 len)
{
    u32 wordCount;
    u8 **outPosPtr;
    if (len == 0)
    {
        return 0;
    }
    if (src)
    {
        wordCount = len >> 2;
    }
    else
    {
        wordCount = len >> 2;
    }
    {
        u8 *dst = gOutPos;
        u32 byteCount = wordCount << 2;
        u8 *s = src + byteCount;
        u32 copyCount;
        if ((dst < s) & (src < dst))
        {
            copyCount = byteCount >> 2;
            dst += byteCount;
            while (copyCount)
            {
                s -= 4;
                dst -= 4;
                *((u32 *) dst) = *((u32 *) s);
                copyCount--;
            }

        }
        else
        {
            copyCount = byteCount >> 2;
            s = src;
            while (copyCount)
            {
                *((u32 *) dst) = *((u32 *) s);
                s += 4;
                dst += 4;
                copyCount--;
            }

        }
    }
    outPosPtr = &gOutPos;
    *outPosPtr += wordCount << 2;
    memcpy(gOutPos, src + (wordCount << 2), len & 3);
    *outPosPtr += (len & 3) << 2;
    return 0;
}
