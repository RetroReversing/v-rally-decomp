#include "common.h"

extern void stream_callback_stub();
void *gPrevVideoHandler[3] = { stream_callback_stub, 0, 0 };
