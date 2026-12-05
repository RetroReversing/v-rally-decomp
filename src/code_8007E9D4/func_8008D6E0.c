#ifndef DECOMP_MIPS_WRITE_STATUS_RETURN_SPACING
#define DECOMP_MIPS_WRITE_STATUS_RETURN_SPACING
#define __builtin_mips_write_status_return_spacing(value) __asm__ volatile(".set noreorder\n\tmtc0 %0,$12\n\tnop\n\t.set reorder" : : "r"((unsigned int)(value)) : "memory")
#endif
#include "common.h"

/* Writes the CP0 Status register; PORT builds ignore the value. */
void cpuSetStatus(int status) {
#ifdef PORT
    (void) status;
#else
    __builtin_mips_write_status_return_spacing(status);
#endif
}
