#include "common.h"

extern void stream_callback_stub();
void *gPrevStreamHandler[4] = { stream_callback_stub, 0, 0, 0 };
