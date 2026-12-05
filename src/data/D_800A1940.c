#include "common.h"

extern void stream_callback_stub();
extern void func_8007F820();
extern void heapAllocBlock();
extern void func_80080DF8();
extern void heapMaxFreeSize();
extern void func_80080F68();
void (*D_800A1940[7])(void) = { func_80080F68, func_80080DF8, heapMaxFreeSize, func_8007F820, stream_callback_stub, stream_callback_stub, heapAllocBlock };
