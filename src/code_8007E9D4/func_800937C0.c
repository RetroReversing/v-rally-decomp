#ifndef DECOMP_MIPS_READ_STATUS
#define DECOMP_MIPS_READ_STATUS
#define __builtin_mips_read_status() ({ unsigned int __decomp_status; __asm__ volatile("mfc0 %0,$12" : "=r"(__decomp_status) : : "memory"); __decomp_status; })
#endif
#include "common.h"

/* Returns the current CP0 Status register value. */
#ifdef PORT
unsigned int cpuGetStatus(void) { return 0; }
#else
unsigned int cpuGetStatus(void) { return __builtin_mips_read_status(); }
#endif
