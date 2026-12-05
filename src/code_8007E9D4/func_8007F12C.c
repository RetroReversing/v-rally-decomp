#ifndef DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define __builtin_mips_live_return_address() ({ register void *decomp_live_ra __asm__("$31"); __asm__ volatile("" : "=r"(decomp_live_ra) : : "memory"); decomp_live_ra; })
#endif
#include "common.h"

typedef char *va_list7F;
typedef struct 
{
  s32 a;
  s32 b;
} Hdr7F12C;
typedef struct 
{
  s32 pad[3];
  s32 (*fn)(void *, s32, s32, s32);
} Cls7F12C;
extern s32 gHeapBusy;
extern void *gHeapCallerRa;
extern Cls7F12C *gHeapAllocators[];
extern void *gHeapBlocks[];
extern void (*heapPanicFn)(void *);
extern void (*heapReentryFn)(void *);

/* Allocator-style entry point, same shape as heapAllocFromHandle but with two extra
   varargs words passed to the class's fn. The handle is resolved to a block and
   class; if both exist the class fn runs on the block, and its result goes to *ret.
   Guarded against reentry. */
s32 heapAllocVariadicHandle(u32 handle, s32 *ret, s32 arg2, ...)
{
#ifdef PORT
  __builtin_va_list ap;
#else
  va_list7F ap;
#endif
  s32 arg_a;
  int defaultClass;
  s32 arg_b;
  s32 classIdx;
  s32 *pidx = &classIdx;
  Cls7F12C **allocators;
  int isNull;
  Hdr7F12C *block;
  Cls7F12C *cls;
  s32 *argPtr;
  if (gHeapBusy == 1)
  {
    heapReentryFn(((char *) gHeapCallerRa) - 4);
  }
  gHeapBusy = 1;
  {
    void *u;
    do
    {
#ifdef PORT
      gHeapCallerRa = 0;
#else
      gHeapCallerRa = __builtin_mips_live_return_address();
#endif
    }
    while (0);
  }
  do {
#ifdef PORT
    defaultClass = 1;
    __builtin_va_start(ap, arg2);
    arg_a = __builtin_va_arg(ap, s32);
    arg_b = __builtin_va_arg(ap, s32);
    __builtin_va_end(ap);
#else
    ap = (va_list7F) __builtin_next_arg(arg2); ap = (char *) ((((int) ap) + 3) & (-4)); defaultClass = 1; arg_a = *((s32 *) ap); ap += 4; ap = (char *) ((((int) ap) + 3) & (-4)); argPtr = (s32 *) ap; arg_b = *argPtr;
#endif
    if (!(handle & 0xFFFF0000)) { block = gHeapBlocks[handle]; classIdx = handle; } else {
#ifdef PORT
      block = (Hdr7F12C *) (unsigned long) handle;
#else
      block = (Hdr7F12C *) handle;
#endif
      classIdx = defaultClass; }
    if (isNull = block == 0) { heapPanicFn(((char *) gHeapCallerRa) - 4); block = 0; } else { block--; } } while (0);
  if (block != 0)
  {
    allocators = gHeapAllocators;
    cls = allocators[classIdx];
    if (cls != 0)
    {
      *ret = cls->fn(block + 1, arg2, arg_a, arg_b);
    }
  }
  gHeapBusy = 0;
  return 0;
}
