#include "common.h"

void orderStateSpawnFromSource(void);
extern s32 gSelectStepMode;

/* If selection step mode is 2, updates the order-state stream object. */
/* If the selection step (gSelectStepMode) is 2, updates the order-state stream object. */ void updateOrderStreamAtStep2(void) {
    if (gSelectStepMode == 2) {
        orderStateSpawnFromSource();
    }
}
