#include "common.h"

s32 taskOpen();
s32 orderEntryRelease();
s32 taskRecvMsg();
extern void *gControllerInputContext;

/* Opens task 4's message queue, clears bit 0 of the controller flag byte at 0x39C,
 * then receives on the queue and closes the task handle. */
/* Opens task 4's message queue, clears bit 0 of the controller flag byte at 0x39C, then receives on the queue and closes the task handle. */ void pakBeginTransfer(void)
{
  s32 taskHandle;
  s32 msgQueue;
  int controlFlags;
  taskHandle = taskOpen(4, 0, 8);
  msgQueue = taskHandle;
  controlFlags = (*((u8 *) (((char *) gControllerInputContext) + 0x39C))) & 0xFE;
  *((u8 *) (((char *) gControllerInputContext) + 0x39C)) = controlFlags;
  taskRecvMsg(msgQueue, controlFlags);
  orderEntryRelease(taskHandle);
}
