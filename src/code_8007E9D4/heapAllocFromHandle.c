#ifndef DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define __builtin_mips_live_return_address() ({ register void *decomp_live_ra __asm__("$31"); __asm__ volatile("" : "=r"(decomp_live_ra) : : "memory"); decomp_live_ra; })
#endif
#include "common.h"

extern s32 gHeapBusy;
extern s32 gHeapCallerRa;
extern s32 *D_800C5BB0[];
extern s32 gHeapBlocks[];
extern void (*heapPanicFn)(s32), (*heapReentryFn)(s32);
extern void (*D_800C808C)(s32, s32);

/* Allocator entry point: takes a heap handle or a raw block pointer, calls the chosen
   allocator's vtable slot 6 with the block size from the varargs, and returns the new
   block (or 0 after reporting failure). Guarded against reentry. */
s32 heapAllocFromHandle(s32 heapHandle, s32 blockSize, ...)
{
  volatile s32 heapIndex;
  s32 extraSize;
  s32 blockPtr;
  s32 headerPtr;
  s32 newBlock = 0;

  if (gHeapBusy == 1) heapReentryFn(gHeapCallerRa - 4);
  gHeapBusy = 1;
  { s32 u; do { gHeapCallerRa = (s32)__builtin_mips_live_return_address(); } while (0); }
  extraSize = ((s32 *)(((s32)__builtin_next_arg(blockSize) + 3) & ~3))[0];
  if (!(heapHandle & 0xFFFF0000)) { blockPtr = gHeapBlocks[heapHandle]; heapIndex = heapHandle; }
  else { blockPtr = heapHandle; heapIndex = 1; }
  if (blockPtr == 0) { heapPanicFn(gHeapCallerRa - 4); headerPtr = 0; }
  else headerPtr = blockPtr - 8;
  if (headerPtr) {
    newBlock = ((s32 (*)(s32, s32, s32))D_800C5BB0[heapIndex][6])(headerPtr + 8, blockSize, extraSize);
    if (newBlock)
      *(s32 *)(newBlock - 8) = heapIndex;
    else D_800C808C(heapHandle, gHeapCallerRa - 4);
  }
  gHeapBusy = 0;
  return newBlock;
}
