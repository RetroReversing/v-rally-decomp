#ifndef DECOMP_MIPS_WRITE_COMPARE
#define DECOMP_MIPS_WRITE_COMPARE
#define __builtin_mips_write_compare(value) __asm__ volatile("mtc0 %0,$11" : : "r"((unsigned int)(value)) : "memory")
#endif
#include "common.h"

/* Set the MIPS compare register to the specified value */
#ifdef PORT
/* No CP0 Compare register on a PC: the write is dropped (a stub). */
void osSetCompareRegister(unsigned int compareValue) { (void)compareValue; }
#else
void osSetCompareRegister(unsigned int compareValue) { __builtin_mips_write_compare(compareValue); }
#endif
