#include "common.h"

void gfx_queue_sublist(s32, s32, s32);
extern s32 gSceneSlot0;
extern char gOrderState[];

/* Queues up to ten word arguments (the list ends at the first zero word) as sublists,
 * passing each one to gfx_queue_sublist in order. */
void gfxQueueSublistList(s32 firstWord, ...)
{
    s32 words[10];
#ifdef PORT
    va_list ap;
#else
    char *argPtr;
#endif
    u8 wordCount;
    u8 i;
    s32 word;

    words[0] = firstWord;
#ifdef PORT
    va_start(ap, firstWord);
    for (wordCount = 1; wordCount < 10; wordCount++)
    {
        words[wordCount] = 0;
        word = va_arg(ap, s32);
        words[wordCount] = word;
        if (word == 0)
        {
            break;
        }
    }
    va_end(ap);
#else
    argPtr = (char *)__builtin_next_arg(firstWord);
    for (wordCount = 1; wordCount < 10; wordCount++)
    {
        words[wordCount] = 0;
        word = *(s32 *)((u32)(argPtr + 3) & ~3);
        argPtr = (char *)(((u32)(argPtr + 3) & ~3) + 4);
        words[wordCount] = word;
        if (word == 0)
        {
            break;
        }
    }
#endif
    for (i = 0; i < wordCount; i++)
    {
        gfx_queue_sublist(*(s32 *)(gOrderState + 0x7400), gSceneSlot0, words[i]);
    }
}
