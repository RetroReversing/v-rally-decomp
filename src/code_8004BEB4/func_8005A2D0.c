#include "common.h"

s32 runMenuFrame(s32);
extern char D_800BDC14[];

/* Receives the next message for the task whose pointer is stored at D_800BDC14+0x58F4. */
/* Runs one frame of the active menu, whose pointer is stored in the game state at +0x58F4. */ void runActiveMenuFrame(void)
{
    runMenuFrame(*(s32 *)(D_800BDC14 + 0x58F4));
}
