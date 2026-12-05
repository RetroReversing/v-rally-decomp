#include "common.h"

extern void stream_callback_stub();
extern void func_8007F820();
extern void heapAllocBlock();
extern void func_80080DF8();
extern void heapMaxFreeSize();
extern void func_80080F90();
void (*D_800A195C[7])(void) = { func_80080F90, func_80080DF8, heapMaxFreeSize, func_8007F820, stream_callback_stub, stream_callback_stub, heapAllocBlock };
