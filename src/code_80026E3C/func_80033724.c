#include "common.h"

u64 osGetTime(void);
s32 rand_next15(void);
void rand_seed(s32);
extern s32 D_8009F4F0[];
extern s32 D_8009F4F4[];
extern s32 D_8009F4F8[];
extern s32 D_8009F4FC[];
extern s32 D_8009F510[];

/* Seeds the random generator from the OS clock, then randomises three entries
 * of five 0x30-byte tables: each value moves by up to +/-5% of itself. */
void randomizeTimingTables(void)
{
    s32 entry;
    s32 jitter;
    s32 offset;
    s32 ten;
    s32 five;
    s32 value;

    rand_seed((s32)osGetTime());
    entry = 0;
    ten = 10;
    five = 5;
    do {
        jitter = rand_next15() % ten;
        offset = (entry & 0xFF) * 0x30;
        value = *(s32 *)((char *)D_8009F4F0 + offset); jitter -= five; jitter *= value; jitter /= 100; value += jitter; *(s32 *)((char *)D_8009F4F0 + offset) = value;
        entry += 1;
        jitter = rand_next15() % ten;
        value = *(s32 *)((char *)D_8009F4F4 + offset); jitter -= five; jitter *= value; jitter /= 100; value += jitter; *(s32 *)((char *)D_8009F4F4 + offset) = value;
        jitter = rand_next15() % ten;
        value = *(s32 *)((char *)D_8009F4F8 + offset); jitter -= five; jitter *= value; jitter /= 100; value += jitter; *(s32 *)((char *)D_8009F4F8 + offset) = value;
        jitter = rand_next15() % ten;
        value = *(s32 *)((char *)D_8009F4FC + offset); jitter -= five; jitter *= value; jitter /= 100; value += jitter; *(s32 *)((char *)D_8009F4FC + offset) = value;
        jitter = rand_next15() % ten;
        value = *(s32 *)((char *)D_8009F510 + offset); jitter -= five; jitter *= value; jitter /= 100; value += jitter; *(s32 *)((char *)D_8009F510 + offset) = value;
    } while ((u32)(entry & 0xFF) < 3);
}
