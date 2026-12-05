#include "common.h"

extern char gOrderState[];
void ctxCopyObjFields(int obj, int ctx);
/* Copies the object's fields into the context block held in the current order state. */
/* Copies the object's fields into the context block held in the current order state. */ void copyObjToOrderContext(int obj) { ctxCopyObjFields(obj, *(int *)(gOrderState + 0x23D0)); }
