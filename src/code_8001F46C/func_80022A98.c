#include "common.h"

#ifdef PORT
#define ADDR unsigned long
#else
#define ADDR u32
#endif

extern s32 gMirrorListHead;

/* Walks the 11 descriptors (0x1C bytes each) at table+0xD0 and fills the output
   array out with the words they select from the per-slot data at table+0x48 and
   table+0x74. Entries with flag bit 0 use the gMirrorListHead negation rule. */
void fillCarDescriptorWords(u8 *table, s32 *out)
{
    s32 pad[3];
    s32 *outPtr;
    u8 *dstTmp;
    s32 *dst;
    u8 *slotPtr;
    u8 *srcBase;
    int negateFirst;
    s32 mirrorBase;
    s32 negFlag;
    u32 negB;
    ADDR descOfs;
    ADDR descOfs2;
    u32 descIdx;
    u32 wordIdx;
    ADDR srcOfs;
    u32 i;
    u32 n;

    descIdx = 0;
    descOfs = 0;
    outPtr = out;
    slotPtr = table;
    do
    {
        if ((*((u32 *) ((descOfs + (*((u32 *) (table + 0xD0)))) + 8))) & 1)
        {
            do
            {
                wordIdx = 0;
                if ((*((u32 *) (descOfs + (*((u32 *) (table + 0xD0)))))) != 0)
                {
                    negateFirst = (descIdx ^ 6) < 1;
                    negFlag = negateFirst;
                    mirrorBase = gMirrorListHead;
                    srcBase = slotPtr;
                    descOfs2 = descOfs;
                    dst = outPtr;
                    srcOfs = (ADDR) 0;
                    do
                    {
                        negB = (wordIdx ^ 0x54) < 1;
                        if (descOfs)
                        {
                        }
                        if (negFlag & negB)
                        {
                            *dst = mirrorBase - (*((s32 *) (srcOfs + (*((ADDR *) (srcBase + 0x48))))));
                        }
                        else
                        {
                            *dst = *((s32 *) (srcOfs + (*((ADDR *) (srcBase + 0x48)))));
                        }
                        dst++;
                        wordIdx++;
                        srcOfs += 4;
                    }
                    while (wordIdx < (*((u32 *) (descOfs2 + (*((u32 *) (table + 0xD0)))))));
                }
            }
            while (0);
            outPtr += *((u32 *) (descOfs + (*((u32 *) (table + 0xD0)))));
        }
        if ((*((u32 *) ((descOfs + (*((u32 *) (table + 0xD0)))) + 8))) & 2)
        {
            wordIdx = 0;
            dstTmp = (u8 *) ((descOfs + (*((u32 *) (table + 0xD0)))) + 4);
            if ((*((u32 *) dstTmp)) != 0)
            {
                if (dst)
                {
                    descOfs2 = (ADDR) slotPtr;
                    srcBase = (u8 *) descOfs;
                    dst = outPtr;
                }
                else
                {
                    descOfs2 = (ADDR) slotPtr;
                    srcBase = (u8 *) descOfs;
                    dst = outPtr;
                }
                do
                {
                    *dst = *((s32 *) ((*((ADDR *) (descOfs2 + 0x74))) + (wordIdx * 4)));
                    wordIdx++;
                    dst++;
                }
                while (wordIdx < (*((u32 *) ((((ADDR) srcBase) + (*((u32 *) (table + 0xD0)))) + 4))));
            }
            outPtr += *((u32 *) ((descOfs + (*((u32 *) (table + 0xD0)))) + 4));
        }
        descOfs += 0x1C;
        descIdx++;
        slotPtr += 4;
    }
    while (descIdx < 0xB);
}
