#ifndef DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define DECOMP_MIPS_LIVE_RETURN_ADDRESS
#define __builtin_mips_live_return_address() ({ register void *decomp_live_ra __asm__("$31"); __asm__ volatile("" : "=r"(decomp_live_ra) : : "memory"); decomp_live_ra; })
#endif
#include "common.h"

extern s32 gHeapBusy;
#ifdef PORT
extern uintptr_t gHeapCallerRa;
#else
extern s32 gHeapCallerRa;
#endif
extern s32 *gHeapAllocators[];
extern s32 gHeapBlocks[];
extern void (*heapPanicFn)(s32), (*heapReentryFn)(s32);
extern void (*heapFailureFn)(s32, s32);

/* Allocator entry point. The first argument is either a pool index (below 0x10000,
   looked up in gHeapBlocks) or a pool pointer. The allocation goes through the pool's
   handler in gHeapAllocators, and the pool id is written just before the block. Sets
   gHeapBusy while it runs, to catch re-entry. Returns the block, or 0 on failure. */
#ifdef PORT
void *poolAlloc(s32 pool_arg, s32 size_arg, ...)
#else
s32 poolAlloc(s32 pool_arg, s32 size_arg, ...)
#endif
{
 volatile s32 pool_id;
 s32 extra_arg;
 s32 pool_ptr;
 s32 block;
 #ifdef PORT
 uintptr_t result = 0;
#else
 s32 result = 0;
#endif
 if (gHeapBusy == 1) heapReentryFn(gHeapCallerRa - 4);
 gHeapBusy = 1;
 #ifdef PORT
 { gHeapCallerRa = (uintptr_t)__builtin_return_address(0); }
#else
 { s32 u; do { gHeapCallerRa = (s32)__builtin_mips_live_return_address(); } while (0); }
#endif
 #ifdef PORT
 { va_list ap; va_start(ap, size_arg); extra_arg = va_arg(ap, s32); va_end(ap); }
#else
 extra_arg = ((s32 *)(((s32)__builtin_next_arg(size_arg) + 3) & ~3))[0];
#endif
 if (!(pool_arg & 0xFFFF0000)) { pool_ptr = gHeapBlocks[pool_arg]; pool_id = pool_arg; } else { pool_ptr = pool_arg; pool_id = 1; }
 if (pool_ptr == 0) { heapPanicFn(gHeapCallerRa - 4); block = 0; } else block = pool_ptr - 8;
 if (block) {
  #ifdef PORT
 result = ((uintptr_t (*)(s32, s32, s32))*(void **)gHeapAllocators[pool_id])(block + 8, size_arg, extra_arg);
#else
 result = ((s32 (*)(s32, s32, s32))*(s32 *)gHeapAllocators[pool_id])(block + 8, size_arg, extra_arg);
#endif
  if (result) *(s32 *)(result - 8) = pool_id;
  else heapFailureFn(pool_arg, gHeapCallerRa - 4);
 }
 gHeapBusy = 0;
 #ifdef PORT
 return (void *)result;
#else
 return result;
#endif
}
