#ifndef DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define __builtin_mips_live_return_address() ({ register void *decomp_live_ra __asm__("$31"); __asm__ volatile("" : "=r"(decomp_live_ra) : : "memory"); decomp_live_ra; })
#endif
#include "common.h"

extern s32 gHeapBusy;
extern s32 gHeapCallerRa;
extern s32 *gHeapAllocators[];
extern s32 gHeapBlocks[];
extern void (*heapPanicFn)(s32), (*heapReentryFn)(s32);
extern void (*heapFailureFn)(s32, s32);

/* Allocates a block from the heap named by handle (a heap id or a block pointer) with
   the given size, calling the allocator's vtable slot 4 with the size from the varargs.
   Returns the new block, or 0 after reporting the failure. Guarded against reentry. */
s32 heapAllocVariadic(s32 handle, s32 size, ...)
{
  volatile s32 heapIdx;
  s32 sizeArg;
  s32 block;
  s32 base;
  s32 result = 0;
#ifdef PORT
  __builtin_va_list ap;
#endif

  if (gHeapBusy == 1) heapReentryFn(gHeapCallerRa - 4);
  gHeapBusy = 1;
#ifdef PORT
  gHeapCallerRa = 0;
  __builtin_va_start(ap, size);
  sizeArg = __builtin_va_arg(ap, s32);
  __builtin_va_end(ap);
#else
  { s32 u; do { gHeapCallerRa = (s32) __builtin_mips_live_return_address(); } while (0); }
  sizeArg = ((s32 *) (((s32) __builtin_next_arg(size) + 3) & ~3))[0];
#endif
  if (!(handle & 0xFFFF0000)) { block = gHeapBlocks[handle]; heapIdx = handle; } else { block = handle; heapIdx = 1; }
  if (block == 0) { heapPanicFn(gHeapCallerRa - 4); base = 0; } else base = block - 8;
  if (base) {
#ifdef PORT
    result = ((s32 (*)(s32, s32, s32))(unsigned long)(unsigned int)gHeapAllocators[heapIdx][4])(base + 8, size, sizeArg);
#else
    result = ((s32 (*)(s32, s32, s32))gHeapAllocators[heapIdx][4])(base + 8, size, sizeArg);
#endif
    if (result)
#ifdef PORT
      *(s32 *)(unsigned long)(unsigned int)(result - 8) = heapIdx;
#else
      *(s32 *)(result - 8) = heapIdx;
#endif
    else heapFailureFn(handle, gHeapCallerRa - 4);
  }
  gHeapBusy = 0;
  return result;
}
