#ifndef DECOMP_MIPS_FCSR_EXCHANGE
#define DECOMP_MIPS_FCSR_EXCHANGE
#define __builtin_mips_exchange_fcsr(value) ({ unsigned int __decomp_fcsr_old; unsigned int __decomp_fcsr_new = (value); __asm__ volatile("cfc1 %0,$31\n\tctc1 %1,$31" : "=&r"(__decomp_fcsr_old) : "r"(__decomp_fcsr_new) : "memory"); __decomp_fcsr_old; })
#endif
#include "common.h"

/* Sets FPC CSR register and returns the old value */
#ifdef PORT
unsigned int __osSetFpcCsr(unsigned int value) { return value; }
#else
unsigned int __osSetFpcCsr(unsigned int value) { return __builtin_mips_exchange_fcsr(value); }
#endif
