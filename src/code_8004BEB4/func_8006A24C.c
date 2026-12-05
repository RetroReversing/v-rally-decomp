#include "common.h"

/* Stub that always returns TRUE; the unused 24-byte local is kept to match the original stack frame. */
s32 stage_stub_return_true(void) {
    char pad[24];
    return 1;
}
