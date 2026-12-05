#include "common.h"

extern u8 gGameState[];
extern u8 gOrderState[];

/* Resets the game counters: clears four words at +0x4598 and two at +0x4590 and +0x4594 of
 * gGameState, then sets the word at gOrderState+0x1204 to 0x80. */
void gameResetCounters(void)
{
    register u8 i;
    u32 *block;

    i = 0;
    block = (u32 *) ((u8 *) gGameState + 0x4598);
    do {
        block[i] = 0;
        i++;
    } while (i < 4);
    *(u32 *) ((u8 *) gGameState + 0x4590) = 0;
    *(u32 *) ((u8 *) gGameState + 0x4594) = 0;
    *(u32 *) ((u8 *) gOrderState + 0x1204) = 0x80;
}
