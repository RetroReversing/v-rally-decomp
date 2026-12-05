#include "common.h"

void objStartOrder();
void objSwapBuffersAndFold(int a);

/* Starts the order stored in obj (via objStartOrder), then swaps and folds the buffers on obj. */
void objStepAndSwapBuffers(int unused, int obj) {
    objStartOrder();
    objSwapBuffersAndFold(obj);
}
