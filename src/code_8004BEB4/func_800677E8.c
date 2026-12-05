#include "common.h"

s32 select_set_text_default();
extern void *gSelectState;
extern char gSelectFirstPageText[];
extern char stream_state[];
extern s32 select_init_screen;
extern s32 drawCurrentSelectEntry;

/* Select screen step: while the counter at gSelectState+0x282 is nonzero, decrements it and
 * writes the next byte from the 0x280 table (offset by 3, minus 0x41) to +0x281. When the counter
 * runs out, resets the stream field and installs the select init and update handlers at +0x288 and +0x28C. */
/* Select screen step: while the counter at gSelectState+0x282 is nonzero, decrements it and writes the next byte from the 0x280 table (offset 3, minus 0x41) to +0x281. When the counter runs out, resets the stream field and installs the select init and update handlers. */ s32 selectScreenStep(void)
{
    char *textTable;
    char *outByte;
    int bias;
    u8 count;
    u8 countNext;
    char *hookSlot;
    textTable = gSelectState + 0x280;
    count = *((u8 *) (((char *) gSelectState) + 0x282));
    if (count != 0)
    {
        outByte = ((char *) gSelectState) + 0x281;
        countNext = count - 1;
        bias = 0x41;
        *((u8 *) (((char *) gSelectState) + 0x282)) = countNext;
        *((s8 *) outByte) = (s8) ((*((u8 *) (((char *) (textTable + (countNext & 0xFF))) + 3))) - bias);
    }
    else
    {
        *((s16 *) (((char *) (*((void **) (stream_state + 0x325A)))) + 2)) = 0;
        select_set_text_default(&gSelectFirstPageText);
        *((s32 **) (((char *) gSelectState) + 0x288)) = &select_init_screen;
        hookSlot = ((char *) gSelectState) + 0x28C;
        *((s32 **) hookSlot) = &drawCurrentSelectEntry;
    }
    return 0;
}
