#ifndef DECOMP_MIPS_READ_COUNT
#define DECOMP_MIPS_READ_COUNT
#define __builtin_mips_read_count() ({ unsigned int __decomp_count; __asm__ volatile("mfc0 %0,$9" : "=r"(__decomp_count) : : "memory"); __decomp_count; })
#endif
#include "common.h"

/* Returns the CPU Count register, which ticks at half the CPU clock. */
#ifdef PORT
/* No CP0 Count register on a PC: the port reports a fixed 0 (a stub). */
unsigned int osGetCount(void) { return 0; }
#else
unsigned int osGetCount(void) { return __builtin_mips_read_count(); }
#endif
