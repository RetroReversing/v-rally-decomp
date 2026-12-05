#ifndef DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define __builtin_mips_live_return_address() ({ register void *decomp_live_ra __asm__("$31"); __asm__ volatile("" : "=r"(decomp_live_ra) : : "memory"); decomp_live_ra; })
#endif
#include "common.h"

extern s32 gHeapBusy, gHeapCallerRa;
extern void (*heapPanicFn)(s32), (*heapReentryFn)(s32);
extern s32 gHeapBlocks[];
typedef struct Dispatch { s32 pad[2]; s32 (*call)(s32); } Dispatch;
extern Dispatch *gHeapAllocators[];

/* Calls the handler for handle. A handle below 0x10000 is a table index into gHeapBlocks; a larger
 * value is a direct pointer. The dispatcher is flagged busy and the caller's return address is
 * recorded while the handler runs. A null target goes to heapPanicFn and returns 0. */
s32 heapCallHandler(s32 handle)
{
    volatile s32 allocIdx;
    s32 result = 0;
    s32 block;
    s32 payload;

    if (gHeapBusy == 1) heapReentryFn(gHeapCallerRa - 4);
    gHeapBusy = 1;
#ifdef PORT
    gHeapCallerRa = 0;
#else
    do { gHeapCallerRa = (s32) __builtin_mips_live_return_address(); } while (0);
#endif
    if (!(handle & 0xffff0000)) { block = gHeapBlocks[handle]; allocIdx = handle; } else { block = handle; allocIdx = 1; }
    if (block == 0) { heapPanicFn(gHeapCallerRa - 4); payload = 0; } else payload = block - 8;
    if (payload) result = gHeapAllocators[allocIdx]->call(payload + 8);
    gHeapBusy = 0; return result;
}
