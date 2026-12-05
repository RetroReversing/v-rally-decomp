#include "common.h"

u64 __udivdi3(u64, u64);
extern char gOrderState[];

/* Returns the current order entry's 64-bit time at +0x48 divided by 250, offset by 40. */ /* Returns the current entry's 64-bit field at +0x48 divided by 250, plus 40. */ s32 getCurrentEntryAdjustedTime(void)
{
    char *curEntry;

    curEntry = *(char **)(gOrderState + 0x7FCC);
    curEntry += *(s32 *)curEntry * 8;
    return (s32)__udivdi3(*(u64 *)(curEntry + 0x48), 0xFA) + 0x28;
}
