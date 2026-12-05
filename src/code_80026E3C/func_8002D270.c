#include "common.h"

extern char gMirrorListHead[];
s32 noopCallback(s32);
extern s32 D_8009693C;

/* Receives the next message for the order task whose pointer is stored at D_8009693C+0x58F4. */
/* Calls the empty noopCallback slot with the first word of gMirrorListHead; it does nothing. */ void mirrorListCallNoop(void)
{
    noopCallback(*(s32 *)((u8 *)&gMirrorListHead));
}
